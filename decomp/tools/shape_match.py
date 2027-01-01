#!/usr/bin/env python3
"""Find MAGIC twins of WIZARDS functions by instruction shape.

exe_match.py requires instruction-identical streams.  Many WIZARDS functions
are ports of MAGIC ones with different addresses and constants, so this tool
normalizes every immediate/address to '#' and keeps registers and memory
operands, then reports the best MAGIC candidate per WIZARDS function.

Usage: tools/shape_match.py [--min-score 0.8] [names...]
       tools/shape_match.py --wiz-src overlay --magic-src overlay
       tools/shape_match.py --diff WIZNAME MAGICNAME

Without names, every WIZARDS function is listed with its best MAGIC
candidates.  The MAGIC candidate is marked *done* when the MAGIC side is
reconstructed.  --wiz-src/--magic-src select the main image or the appended
overlay section of each executable, so main-vs-overlay and overlay-vs-overlay
twins can be searched too.
"""
import argparse
import difflib
import glob
import os
import re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, 'out')
SRC = os.path.join(ROOT, 'src')

FUNC_RE = re.compile(r'^((?:FUNC|OVR)_[0-9A-F]+):')
INSN_RE = re.compile(r'^\s*[0-9a-f]{5,7}:\s+[0-9a-f]+\s+(\S+)\s*(.*)$')
HEX = re.compile(r'\b0x[0-9a-f]+\b')


def parse(path):
    funcs = {}
    cur = None
    for line in open(path, errors='ignore'):
        m = FUNC_RE.match(line.strip())
        if m:
            cur = m.group(1)
            funcs[cur] = []
            continue
        if cur is None:
            continue
        m = INSN_RE.match(line)
        if m:
            mnem = m.group(1)
            ops = m.group(2).split(';')[0].strip()
            funcs[cur].append((mnem, ops))
    return funcs


def shape(insns):
    out = []
    for mnem, ops in insns:
        ops = HEX.sub('#', ops)
        out.append(mnem + ' ' + ops)
    return out


NAME = r'(?:W)?(?:FUNC|OVR)_[0-9A-Fa-f]+'
DEF_RE = re.compile(
    rf'^[ \t]*(?:void|u8|u16|u32|s16|int)\s+({NAME})\s*\([^;]{{0,400}}?\)\s*\{{',
    re.M | re.S)
HASH_RE = re.compile(rf'#define\s+({NAME})\b')


def defined():
    out = set()
    for path in glob.glob(os.path.join(SRC, '*.[ch]')):
        text = open(path, errors='ignore').read()
        for m in DEF_RE.finditer(text):
            out.add(m.group(1))
        for m in HASH_RE.finditer(text):
            out.add(m.group(1))
    return out


def fmt(insn):
    mnem, ops = insn
    return f'{mnem} {ops}'.strip()


def show_diff(magic, wiz, wname, mname):
    ws = shape(wiz[wname])
    ms = shape(magic[mname])
    sm = difflib.SequenceMatcher(None, ms, ws, autojunk=False)
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == 'equal':
            for k in range(i2 - i1):
                print(f'  {fmt(magic[mname][i1 + k]):40s} | {fmt(wiz[wname][j1 + k])}')
        else:
            print(f'--- {tag} magic[{i1}:{i2}] wiz[{j1}:{j2}]')
            for k in range(i1, i2):
                print(f'- {fmt(magic[mname][k])}')
            for k in range(j1, j2):
                print(f'+ {fmt(wiz[wname][k])}')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('names', nargs='*')
    ap.add_argument('--min-score', type=float, default=0.75)
    ap.add_argument('--top', type=int, default=3)
    ap.add_argument('--diff', nargs=2, metavar=('WIZ', 'MAGIC'))
    ap.add_argument('--wiz-src', choices=('main', 'overlay'), default='main')
    ap.add_argument('--magic-src', choices=('main', 'overlay'), default='main')
    ap.add_argument('--magic-file', help='use this disassembly as the candidate pool')
    args = ap.parse_args()

    def disasm(name, which):
        if which == 'overlay':
            return os.path.join(OUT, f'{name}.overlay.disasm.txt')
        return os.path.join(OUT, f'{name}.disasm.txt')

    magic = parse(args.magic_file or disasm('MAGIC', args.magic_src))
    wiz = parse(disasm('WIZARDS', args.wiz_src))
    if args.diff:
        show_diff(magic, wiz, *args.diff)
        return

    def norm(n):
        kind, _, hexpart = n.partition('_')
        try:
            return (kind.lstrip('W'), int(hexpart, 16))
        except ValueError:
            return (n, 0)

    done = {norm(n) for n in defined()}
    mshape = {k: shape(v) for k, v in magic.items()}

    wanted = args.names or sorted(wiz)
    for name in wanted:
        if name not in wiz:
            continue
        ws = shape(wiz[name])
        if not ws:
            continue
        scored = []
        for mk, ms in mshape.items():
            if not ms:
                continue
            if abs(len(ms) - len(ws)) > max(8, len(ws) // 3):
                continue
            sm = difflib.SequenceMatcher(None, ms, ws, autojunk=False)
            r = sm.ratio()
            if r >= args.min_score:
                scored.append((r, mk))
        scored.sort(reverse=True)
        if not scored:
            continue
        parts = []
        for r, mk in scored[:args.top]:
            mark = '*done*' if norm(mk) in done else ''
            parts.append(f'{mk} {r:.3f} {mark}')
        print(f'{name:12s} insns={len(ws):4d} -> ' + ' | '.join(parts))


if __name__ == '__main__':
    main()
