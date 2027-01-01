#!/usr/bin/env python3
"""Recursive-descent 16-bit disassembler for Master of Magic.

Seeds:
  * the MZ entry point
  * every far CALL/JMP target recovered from relocation entries
  * every near CALL target discovered while walking code

Outputs (into decomp/out/):
  MAGIC.disasm.txt    annotated full-image disassembly (code + db gaps)
  MAGIC.functions.json function entries and call graph
  MAGIC.symbols.txt    recovered function symbol table
"""

from __future__ import annotations

import argparse
import collections
import json
import sys
from pathlib import Path

from capstone import Cs, CS_ARCH_X86, CS_MODE_16, CS_OP_IMM, CS_OPT_SYNTAX_INTEL
from capstone.x86 import X86_GRP_CALL, X86_GRP_JUMP, X86_GRP_RET, X86_GRP_IRET

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mzparse import MZImage  # noqa: E402


FUNC_LIMIT = 8192  # max instructions followed down one linear path


class Disassembler:
    def __init__(self, image: MZImage):
        self.img = image
        self.md = Cs(CS_ARCH_X86, CS_MODE_16)
        self.md.detail = True
        self.md.syntax = CS_OPT_SYNTAX_INTEL
        self.insns: dict[int, object] = {}
        self.entries: set[int] = set()
        self.calls: dict[int, set[int]] = collections.defaultdict(set)
        self.callers: dict[int, set[int]] = collections.defaultdict(set)
        self.block_starts: set[int] = set()

    COMMON = {
        "mov", "push", "pop", "xor", "or", "and", "add", "sub", "cmp", "test",
        "inc", "dec", "lea", "call", "lcall", "jmp", "ljmp", "je", "jne", "ja",
        "jae", "jb", "jbe", "jg", "jge", "jl", "jle", "jz", "jnz", "loop",
        "loope", "loopne", "ret", "retf", "nop", "cld", "std", "cli", "sti",
        "neg", "not", "shl", "shr", "sar", "rol", "ror", "mul", "imul", "div",
        "idiv", "xchg", "cbw", "cwd", "cdq", "cwde", "movsb", "movsw", "stosb",
        "stosw", "lodsb", "lodsw", "scasb", "scasw", "rep", "repne", "int",
        "in", "out", "les", "lds", "sbb", "adc", "jcxz", "pushf", "popf",
        "enter", "leave", "bound", "into", "iret", "wait", "fwait",
    }

    def _looks_like_code(self, addr: int) -> bool:
        """Accept a prologue only if a linear walk reaches a return quickly
        and most decoded opcodes look like real compiler output."""
        import re
        pc = addr
        good = 0
        total = 0
        for _ in range(96):
            insn = self.decode_one(pc)
            if insn is None or insn.id == 0:
                return False
            total += 1
            if re.match(r"^(rep|repne)\s", insn.mnemonic):
                base = insn.mnemonic.split()[1]
            else:
                base = insn.mnemonic
            if base not in self.COMMON:
                good -= 2
            else:
                good += 1
            if insn.mnemonic in ("ret", "retf", "iret"):
                return good > total // 2
            pc += insn.size
            if pc >= addr + 256:
                return False
        return False

    def decode_one(self, addr: int):
        if not self.img.in_image(addr):
            return None
        chunk = self.img.bytes_at(addr, min(16, self.img.image_size - addr))
        return next(self.md.disasm(chunk, addr, count=1), None)

    @staticmethod
    def far_target(insn) -> int | None:
        ops = insn.operands
        if len(ops) == 2 and all(o.type == CS_OP_IMM for o in ops):
            return ops[0].imm * 16 + ops[1].imm
        return None

    def walk(self, start: int, current_func: int | None = None):
        """Follow one linear code path, queueing branch targets."""
        stack = [start]
        visited: set[int] = set()
        while stack:
            pc = stack.pop()
            if pc in visited or not self.img.in_image(pc):
                continue
            visited.add(pc)
            self.block_starts.add(pc)
            for _ in range(FUNC_LIMIT):
                # Do not run a linear path across a known function entry:
                # the bytes in between are often far-call parameter data.
                if pc != start and pc in self.entries:
                    break
                if pc in self.insns:
                    insn = self.insns[pc]
                else:
                    insn = self.decode_one(pc)
                    if insn is None:
                        break
                    # Guard against an instruction that spans an entry point.
                    if any(
                        e in self.entries for e in range(pc + 1, pc + insn.size)
                    ):
                        break
                    self.insns[pc] = insn

                groups = insn.groups
                target = None
                mnem = insn.mnemonic
                is_jump = X86_GRP_JUMP in groups
                is_call = X86_GRP_CALL in groups
                is_ret = X86_GRP_RET in groups or X86_GRP_IRET in groups
                is_far = mnem in ("lcall", "ljmp", "retf", "iret")
                is_indirect = any(o.type != CS_OP_IMM for o in insn.operands)
                # jmp/ljmp are unconditional; jcc, loop*, jcxz are conditional.
                unconditional = mnem in ("jmp", "ljmp")

                if (is_jump or is_call) and not is_indirect:
                    ops = insn.operands
                    if len(ops) == 1:
                        target = ops[0].imm  # capstone resolves rel16 to absolute
                    elif len(ops) == 2 and is_far:
                        target = self.far_target(insn)
                    if target is not None and self.img.in_image(target):
                        if is_call:
                            self.entries.add(target)
                            if current_func is not None:
                                self.calls[current_func].add(target)
                                self.callers[target].add(current_func)
                            self.walk_queue(target)
                        elif unconditional:
                            stack.append(target)
                        else:
                            stack.append(target)  # conditional: also fall through

                if is_ret or unconditional:
                    break
                if is_jump and is_indirect:
                    break  # computed jump: no static successor

                pc = insn.address + insn.size
                if not self.img.in_image(pc) or pc in self.insns and self.insns[pc].mnemonic in (
                    "ret", "retf",
                ):
                    break

    def walk_queue(self, target: int):
        """Defer walking a newly found function to the main loop."""
        self._pending.add(target)

    def run(self):
        refs = self.img.far_refs()
        for r in refs:
            if r.kind in ("call", "jmp") and self.img.in_image(r.target):
                self.entries.add(r.target)
        self.entries.add(self.img.entry)

        # Prologue seeding: Borland C++ emits `55 8b ec` for framed functions.
        # Far-call relocations miss functions reached only through computed
        # calls or local jumps, which otherwise sit inside `db` gaps.
        prologue = bytes.fromhex("558bec")
        raw = bytes(self.img.image)
        pos = raw.find(prologue)
        added = 0
        while pos >= 0:
            if pos not in self.entries and self._looks_like_code(pos):
                self.entries.add(pos)
                added += 1
            pos = raw.find(prologue, pos + 1)
        print(f"  prologue seeding: +{added} candidate entries", flush=True)
        self._pending: set[int] = set()

        # First pass: walk each seed function.
        seeds = sorted(self.entries)
        for func in seeds:
            self.walk(func, current_func=func)

        # Second pass: walk functions discovered via near calls.
        processed: set[int] = set()
        while True:
            todo = sorted(self._pending - processed)
            if not todo:
                break
            for func in todo:
                processed.add(func)
                self.walk(func, current_func=func)

        # Cleanup: an earlier walk may have decoded a multi-byte instruction
        # that swallows a later-discovered function entry.  Drop such
        # instructions and re-seed only the affected entries.
        entries = self.entries
        for _ in range(2):
            swallowed: set[int] = set()
            lost_entries: set[int] = set()
            for addr, insn in list(self.insns.items()):
                for e in range(addr + 1, addr + insn.size):
                    if e in entries:
                        swallowed.add(addr)
                        lost_entries.add(e)
            if not swallowed:
                break
            for addr in swallowed:
                del self.insns[addr]
            for func in sorted(lost_entries):
                if func not in self.insns:
                    self.walk(func, current_func=func)

        return self

    # ------------------------------------------------------------------
    # Output
    # ------------------------------------------------------------------
    def symbol(self, addr: int) -> str:
        return f"FUNC_{addr:05X}"

    def annotated_operand(self, insn) -> str:
        text = insn.op_str
        # Annotate far calls/jmps with function symbol + target address.
        if insn.mnemonic in ("lcall", "ljmp"):
            tgt = self.far_target(insn)
            if tgt is not None:
                seg, off = divmod(tgt, 16)
                text = f"0x{tgt >> 4:x}, 0x{tgt & 0xf:x}    ; -> {self.symbol(tgt)} @ {tgt:#x}"
        elif insn.mnemonic in ("call", "jmp") and insn.operands:
            op = insn.operands[0]
            if op.type == CS_OP_IMM and self.img.in_image(op.imm):
                kind = "call" if insn.mnemonic == "call" else "jmp"
                text = f"{text}    ; {kind} -> {self.symbol(op.imm) if kind == 'call' else format(op.imm, '#x')}"
        elif insn.mnemonic.startswith("j") and insn.operands:
            op = insn.operands[0]
            if op.type == CS_OP_IMM and self.img.in_image(op.imm):
                text = f"{text}    ; -> {op.imm:#x}"
        return text

    def write_listing(self, path: Path, name: str = "MAGIC.EXE"):
        img = self.img
        relocs = set(img.reloc_sites)
        far_by_patch = {r.patch: r for r in img.far_refs()}
        with path.open("w", encoding="utf-8") as f:
            f.write(f"; Master of Magic - {name} - annotated 16-bit disassembly\n")
            f.write("; Addresses are relative linear (segment*16+offset) within the load image.\n")
            f.write("; FUNC_xxxxx = recovered function entry (from far-call relocations / near calls).\n")
            f.write("; 'db' lines are bytes not reached as code by recursive descent.\n\n")
            addr = 0
            while addr < img.image_size:
                if addr in self.entries:
                    f.write(f"\n{';' * 70}\n{self.symbol(addr)}:\n; far-call entry point\n")
                if addr in self.insns:
                    insn = self.insns[addr]
                    marker = "*" if addr in relocs else " "
                    ref = far_by_patch.get(addr)
                    comment = ""
                    if ref:
                        comment = f"  ; RELOC -> {self.symbol(ref.target)} @ {ref.target:#x}"
                    f.write(
                        f"{marker}{addr:06x}:  {insn.bytes.hex():<16}  "
                        f"{insn.mnemonic:<8} {self.annotated_operand(insn)}{comment}\n"
                    )
                    addr += insn.size
                else:
                    end = addr
                    while end < img.image_size and end not in self.insns and end not in self.entries:
                        end += 1
                    end = min(end, addr + 16)
                    if end <= addr:  # entry with no decoded instruction yet
                        end = addr + 1
                    chunk = img.bytes_at(addr, end - addr)
                    f.write(f" db   {addr:06x}:  {chunk.hex(' ')}\n")
                    addr = end

    def write_functions(self, path: Path):
        data = {
            "entry": self.img.entry,
            "functions": sorted(self.entries),
            "call_graph": {hex(k): sorted(hex(v) for v in vs) for k, vs in self.calls.items()},
            "callers": {hex(k): sorted(hex(v) for v in vs) for k, vs in self.callers.items()},
        }
        path.write_text(json.dumps(data, indent=2))

    def write_symbols(self, path: Path):
        with path.open("w") as f:
            f.write("; Recovered function symbols\n")
            for addr in sorted(self.entries):
                f.write(f"{self.symbol(addr):<16} {addr:#08x}\n")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("exe", nargs="?", default="MAGIC.EXE")
    ap.add_argument("-o", "--outdir", default="decomp/out")
    args = ap.parse_args()

    outdir = Path(args.outdir)
    outdir.mkdir(parents=True, exist_ok=True)
    stem = Path(args.exe).stem.upper()

    img = MZImage(args.exe)
    d = Disassembler(img).run()
    base = stem
    d.write_listing(outdir / f"{base}.disasm.txt", Path(args.exe).name.upper())
    d.write_functions(outdir / f"{base}.functions.json")
    d.write_symbols(outdir / f"{base}.symbols.txt")

    print(f"{stem}: image={img.image_size:#x} functions={len(d.entries)} "
          f"instructions={len(d.insns)} far-refs={len(img.far_refs())}")
    print(f"  wrote {outdir}/{base}.disasm.txt")


if __name__ == "__main__":
    main()
