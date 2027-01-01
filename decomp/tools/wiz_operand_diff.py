#!/usr/bin/env python3
"""Show how a WIZARDS function differs from its MAGIC twin.

Both instruction streams have the same mnemonics (see the mnemonic-only
match pass); this prints the operand pairs that differ so a reconstructed
MAGIC body can be ported by adjusting exactly those constants.

Usage: tools/wiz_operand_diff.py WFUNC_XXXXX [MFUNC_YYYYY]
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def funcs(path):
    out = {}
    cur = None
    for line in open(path, errors='ignore'):
        m = re.match(r'^((?:W)?(?:FUNC|OVR)_[0-9A-Fa-f]+):\s*$', line.strip())
        if m:
            cur = m.group(1)
            out[cur] = []
            continue
        if cur is None:
            continue
        mm = re.match(r'^[ *]([0-9a-f]{6,8}):\s+([0-9a-f]+)\s+(\S+)\s*(.*)$', line)
        if mm:
            out[cur].append((mm.group(3), mm.group(4).split(';')[0].strip()))
    return out


def main():
    wiz = funcs(ROOT / 'out' / 'WIZARDS.disasm.txt')
    magic = funcs(ROOT / 'out' / 'MAGIC.disasm.txt')
    wname = sys.argv[1]
    w = wiz[wname]
    if len(sys.argv) > 2:
        mname = sys.argv[2]
    else:
        # mnemonic-only match
        seq = tuple(x[0] for x in w)
        cands = [n for n, ins in magic.items() if tuple(x[0] for x in ins) == seq]
        if len(cands) != 1:
            sys.exit(f'ambiguous/missing MAGIC twin: {cands[:5]}')
        mname = cands[0]
    m = magic[mname]
    print(f'{wname} ({len(w)})  vs  {mname} ({len(m)})')
    for i, ((mn, mo), (wn, wo)) in enumerate(zip(m, w)):
        if mn != wn:
            print(f'  {i:3d}: MNEMONIC MISMATCH {mn} != {wn}')
        elif mo != wo:
            print(f'  {i:3d} {mn:<8} MAGIC {mo:<24} WIZ {wo}')


if __name__ == '__main__':
    main()
