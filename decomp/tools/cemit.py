#!/usr/bin/env python3
"""Emit C skeletons for every recovered function.

The skeletons carry the recovered calling convention (near/far, stack
arguments, frame locals) and the full instruction stream as comments.  They
are reference material for the manual translation in decomp/src/, not a
build target.
"""

from __future__ import annotations

import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mzparse import MZImage  # noqa: E402
from disasm import Disassembler  # noqa: E402

BP_MEM_RE = re.compile(r"\[bp\s*([+-])\s*(0x[0-9a-f]+|\d+)\]", re.I)


def bp_offsets(op_str: str):
    out = []
    for sign, num in BP_MEM_RE.findall(op_str):
        val = int(num, 16) if num.lower().startswith("0x") else int(num)
        out.append(val if sign == "+" else -val)
    return out


def function_body(d: Disassembler, entry: int, limit: int = 4096):
    """Collect contiguous instructions from entry until a return/gap."""
    insns = []
    pc = entry
    while pc in d.insns and pc - entry < limit:
        insn = d.insns[pc]
        insns.append(insn)
        if insn.mnemonic in ("ret", "retf", "iret"):
            break
        nxt = insn.address + insn.size
        if nxt not in d.insns:
            break
        pc = nxt
    return insns


def main():
    import argparse

    ap = argparse.ArgumentParser()
    ap.add_argument("exe", nargs="?", default="MAGIC.EXE")
    ap.add_argument("-o", "--outdir", default="decomp/out")
    args = ap.parse_args()
    outdir = Path(args.outdir)
    stem = Path(args.exe).stem.upper()

    img = MZImage(args.exe)
    d = Disassembler(img).run()
    fdata = json.loads((outdir / f"{stem}.functions.json").read_text())
    callers = fdata["callers"]

    out = [
        "/* Auto-generated C skeletons for MAGIC.EXE.",
        " * Reference only - reconstruct real bodies in decomp/src/.",
        " * argN = [bp+N] stack argument, locN = [bp-N] local (16-bit).",
        " */\n",
    ]
    for entry in sorted(d.entries):
        insns = function_body(d, entry)
        if not insns:
            continue
        rets = [i for i in insns if i.mnemonic in ("ret", "retf")]
        is_far = bool(rets) and rets[-1].mnemonic == "retf"
        params: set[int] = set()
        locals_: set[int] = set()
        uses_ax = False
        for insn in insns:
            for off in bp_offsets(insn.op_str):
                if off >= 4:
                    params.add(off)
                elif off < 0:
                    locals_.add(off)
            if re.search(r"\bax\b", insn.op_str, re.I) and insn.mnemonic not in (
                "push", "pop",
            ):
                uses_ax = True
        first_off = 6 if is_far else 4
        params = {p for p in params if p >= first_off}
        size = insns[-1].address + insns[-1].size - entry
        ncallers = len(callers.get(hex(entry), []))

        out.append(f"/* {d.symbol(entry)}  {entry:#08x}  "
                   f"{'far' if is_far else 'near'}  size={size}  callers={ncallers} */")
        args_c = ", ".join(f"u16 a{p}" for p in sorted(params)) or "void"
        ret_c = "u16" if uses_ax else "void"
        out.append(f"{ret_c} {d.symbol(entry)}({args_c}) {{")
        for loc in sorted(locals_, reverse=True):
            out.append(f"    u16 l{-loc};  /* [bp{loc:+d}] */")
        out.append(f"    /* {len(insns)} instructions:")
        for insn in insns:
            out.append(
                f"     * {insn.address:06x}: {insn.bytes.hex():<14} "
                f"{insn.mnemonic:<8} {d.annotated_operand(insn)}"
            )
        out.append("     */")
        out.append("    /* TODO: translate to C */")
        out.append(f"    return {0 if uses_ax else ''};")
        out.append("}\n")

    (outdir / f"{stem}.skeletons.c").write_text("\n".join(out) + "\n")
    print(f"wrote {outdir}/{stem}.skeletons.c ({len(d.entries)} functions)")


if __name__ == "__main__":
    main()
