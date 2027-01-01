#!/usr/bin/env python3
"""Disassemble the appended Borland-overlay section of MAGIC.EXE.

The bytes after the MZ load image are overlay code: they call into ordinary
main-image code segments (0x80 -> rel 0x800, 0xe0 -> rel 0xe00, ...), so we
can analyse them in the same relative-linear space.  A synthetic base equal
to the load-image size is used for the overlay's own near references.

Function entries are seeded from the `55 8b ec` (push bp; mov bp,sp)
prologue signature; 143 such prologues were found in the appended section.
"""

from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

from capstone import (
    Cs, CS_ARCH_X86, CS_MODE_16, CS_OP_IMM, CS_OPT_SYNTAX_INTEL,
)
from capstone.x86 import X86_GRP_CALL, X86_GRP_JUMP, X86_GRP_RET, X86_GRP_IRET

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mzparse import MZImage  # noqa: E402

PROLOGUE = bytes.fromhex("558bec")


class Overlay:
    def __init__(self, exe: str, outdir: Path):
        self.stem = Path(exe).stem.upper()
        self.img = MZImage(exe)
        self.data = self.img.raw[self.img.header_size + self.img.image_size :]
        self.base = self.img.image_size
        self.md = Cs(CS_ARCH_X86, CS_MODE_16)
        self.md.detail = True
        self.md.syntax = CS_OPT_SYNTAX_INTEL
        self.insns: dict[int, object] = {}
        self.entries: set[int] = set()
        self.symbols: dict[int, str] = {}

        symfile = outdir / f"{Path(exe).stem.upper()}.symbols.txt"
        if symfile.exists():
            for line in symfile.read_text().splitlines():
                parts = line.split()
                if len(parts) == 2 and parts[1].startswith("0x"):
                    self.symbols[int(parts[1], 16)] = parts[0]

        # Seed from prologue signature; first overlay function has no frame.
        pos = 0
        while True:
            pos = self.data.find(PROLOGUE, pos)
            if pos < 0:
                break
            self.entries.add(self.base + pos)
            pos += 1
        self.entries.add(self.base)  # entry code at overlay offset 0

    def decode(self, addr: int):
        off = addr - self.base
        if not (0 <= off < len(self.data)):
            return None
        return next(self.md.disasm(self.data[off : off + 16], addr, count=1), None)

    def far_target(self, insn) -> int | None:
        ops = insn.operands
        if len(ops) == 2 and all(o.type == CS_OP_IMM for o in ops):
            return ops[0].imm * 16 + ops[1].imm
        return None

    def symbol(self, addr: int) -> str:
        if addr in self.symbols:
            return self.symbols[addr]
        if self.base <= addr < self.base + len(self.data):
            return f"OVR_{addr - self.base:05X}"
        return f"FUNC_{addr:05X}"

    def walk(self, start: int):
        stack = [start]
        visited: set[int] = set()
        pending: set[int] = set()
        while stack:
            pc = stack.pop()
            if pc in visited or not (self.base <= pc < self.base + len(self.data)):
                continue
            visited.add(pc)
            for _ in range(8192):
                if pc != start and pc in self.entries:
                    break
                insn = self.insns.get(pc) or self.decode(pc)
                if insn is None:
                    break
                if any(
                    self.base <= e < self.base + len(self.data)
                    and e in self.entries
                    for e in range(pc + 1, pc + insn.size)
                ):
                    break
                self.insns[pc] = insn

                groups = insn.groups
                mnem = insn.mnemonic
                is_call = X86_GRP_CALL in groups
                is_jump = X86_GRP_JUMP in groups
                is_ret = X86_GRP_RET in groups or X86_GRP_IRET in groups
                unconditional = mnem in ("jmp", "ljmp")
                indirect = any(o.type != CS_OP_IMM for o in insn.operands)

                if (is_call or is_jump) and not indirect:
                    target = None
                    if len(insn.operands) == 1:
                        target = insn.operands[0].imm
                    elif len(insn.operands) == 2 and mnem == "lcall":
                        target = self.far_target(insn)
                    if target is not None:
                        if is_call and self.base <= target < self.base + len(self.data):
                            self.entries.add(target)
                            pending.add(target)
                        elif is_jump:
                            stack.append(target)

                if is_ret or unconditional or (is_jump and indirect):
                    break
                pc = insn.address + insn.size
                if pc >= self.base + len(self.data):
                    break
        return pending

    def run(self):
        seeds = sorted(self.entries)
        pending: set[int] = set()
        for s in seeds:
            pending |= self.walk(s)
        processed: set[int] = set()
        while True:
            todo = sorted(pending - processed - set(seeds))
            if not todo:
                break
            for f in todo:
                processed.add(f)
                pending |= self.walk(f)
        # cleanup instructions spanning entries
        for _ in range(2):
            bad = [
                a for a, i in list(self.insns.items())
                if any(e in self.entries for e in range(a + 1, a + i.size))
            ]
            if not bad:
                break
            for a in bad:
                del self.insns[a]
            for f in sorted(self.entries):
                if f not in self.insns:
                    self.walk(f)

    def annotated(self, insn) -> str:
        text = insn.op_str
        mnem = insn.mnemonic
        if mnem in ("lcall", "ljmp"):
            t = self.far_target(insn)
            if t is not None:
                text += f"    ; -> {self.symbol(t)} @ {t:#x}"
        elif insn.operands and insn.operands[0].type == CS_OP_IMM:
            t = insn.operands[0].imm
            if self.base <= t < self.base + len(self.data):
                text += f"    ; -> {self.symbol(t)}"
        return text

    def write(self, outdir: Path):
        stem = self.stem
        with (outdir / f"{stem}.overlay.disasm.txt").open("w") as f:
            f.write("; MAGIC.EXE appended overlay code - annotated 16-bit disassembly\n")
            f.write("; Synthetic base = load-image size; overlay-relative offsets = addr - base.\n")
            f.write("; Far targets are resolved against main-image symbols.\n\n")
            addr = self.base
            end = self.base + len(self.data)
            while addr < end:
                if addr in self.entries:
                    f.write(f"\n{';' * 70}\n{self.symbol(addr)}:\n")
                if addr in self.insns:
                    i = self.insns[addr]
                    f.write(
                        f" {addr:07x}: {i.bytes.hex():<16} {i.mnemonic:<8} {self.annotated(i)}\n"
                    )
                    addr += i.size
                else:
                    nxt = addr + 1
                    while nxt < end and nxt not in self.insns and nxt not in self.entries:
                        nxt += 1
                    nxt = min(nxt, addr + 16)
                    f.write(f" db   {addr:07x}: {self.data[addr - self.base:nxt - self.base].hex(' ')}\n")
                    addr = nxt
        with (outdir / f"{stem}.overlay.symbols.txt").open("w") as f:
            for e in sorted(self.entries):
                f.write(f"{self.symbol(e):<16} {e:#08x}\n")
        print(f"overlay: {len(self.entries)} functions, {len(self.insns)} instructions")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("exe", nargs="?", default="MAGIC.EXE")
    ap.add_argument("-o", "--outdir", default="decomp/out")
    args = ap.parse_args()
    outdir = Path(args.outdir)
    outdir.mkdir(parents=True, exist_ok=True)
    ov = Overlay(args.exe, outdir)
    ov.run()
    ov.write(outdir)
    print(f"  wrote {outdir}/{Path(args.exe).stem.upper()}.overlay.disasm.txt")


if __name__ == "__main__":
    main()
