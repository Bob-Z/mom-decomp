#!/usr/bin/env python3
"""Extract ASCII strings from the load image and cross-reference code that
loads their addresses as immediates.  Strings are the best anchors for
naming otherwise anonymous functions and globals."""

from __future__ import annotations

import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mzparse import MZImage  # noqa: E402


def extract_strings(img: MZImage, minlen: int = 4):
    out = []
    i = 0
    n = img.image_size
    while i < n:
        if 0x20 <= img.u8(i) <= 0x7E:
            j = i
            buf = bytearray()
            while j < n and 0x20 <= img.u8(j) <= 0x7E:
                buf.append(img.u8(j))
                j += 1
            if len(buf) >= minlen and (j < n and img.u8(j) == 0 or j == n):
                out.append((i, bytes(buf).decode("ascii")))
            i = j
        else:
            i += 1
    return out


def main():
    import argparse
    from capstone import Cs, CS_ARCH_X86, CS_MODE_16, CS_OP_IMM

    ap = argparse.ArgumentParser()
    ap.add_argument("exe", nargs="?", default="MAGIC.EXE")
    ap.add_argument("-o", "--outdir", default="decomp/out")
    args = ap.parse_args()
    outdir = Path(args.outdir)
    outdir.mkdir(parents=True, exist_ok=True)
    stem = Path(args.exe).stem.upper()

    img = MZImage(args.exe)
    strs = extract_strings(img)
    by_addr = {a: s for a, s in strs}

    md = Cs(CS_ARCH_X86, CS_MODE_16)
    md.detail = True
    xrefs: dict[int, list[int]] = {}
    # Scan every byte offset as a potential instruction start; collect immediate
    # operands that point at string addresses.
    for addr in range(img.image_size - 1):
        chunk = img.bytes_at(addr, 16)
        for insn in md.disasm(chunk, addr, count=1):
            for op in insn.operands:
                if op.type == CS_OP_IMM and op.imm in by_addr:
                    xrefs.setdefault(op.imm, []).append(insn.address)
            break

    lines = [f"; Strings recovered from {Path(args.exe).name.upper()} load image", ""]
    for addr, s in strs:
        refs = sorted(set(xrefs.get(addr, [])))
        refstr = " ".join(f"{r:#x}" for r in refs[:8])
        if len(refs) > 8:
            refstr += f" (+{len(refs) - 8})"
        lines.append(f"{addr:#08x}  {s!r:50} refs: {refstr}")
    (outdir / f"{stem}.strings.txt").write_text("\n".join(lines) + "\n")

    (outdir / f"{stem}.strings.json").write_text(
        json.dumps(
            {
                "strings": [{"addr": hex(a), "text": s} for a, s in strs],
                "xrefs": {hex(a): [hex(x) for x in sorted(set(v))] for a, v in xrefs.items()},
            },
            indent=2,
        )
    )
    print(f"{stem}: {len(strs)} strings, {sum(len(v) for v in xrefs.values())} xrefs")
    print(f"  wrote {outdir}/{stem}.strings.txt")


if __name__ == "__main__":
    main()
