#!/usr/bin/env python3
"""List missing WIZARDS overlay functions that are safe to port today.

"Safe" means: clean linear decode (no db lines), small enough, and every
far-call target is either a real function entry (not an interior alias in
src/interior.h) that already has a reconstruction, or an opaque stub.

Usage: tools/safe_queue.py [--max-insn N]
"""
import argparse
import glob
import os
import re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, 'out')
SRC = os.path.join(ROOT, 'src')

NAME = r'(?:W)?(?:FUNC|OVR)_[0-9A-Fa-f]+'
DEF_RE = re.compile(
    rf'^[ \t]*(?:void|u8|u16|u32|s16|int)\s+({NAME})\s*\([^;]{{0,400}}?\)\s*\{{',
    re.M | re.S)
HASH_RE = re.compile(rf'#define\s+({NAME})\b')
ALIAS_RE = re.compile(rf'#define\s+({NAME})\s+({NAME})\b')
HDR_RE = re.compile(r'^((?:FUNC|OVR)_[0-9A-F]+):')
INSN_RE = re.compile(r'^\s+[0-9a-f]+:\s+[0-9a-f]+\s+(\S+)\s*(.*)$')
STUB_DEF_RE = re.compile(
    rf'^[ \t]*(?:void|u8|u16|u32|s16|int)\s+({NAME})\s*\([^;\n]*\)\s*\{{([^{{}}]{{0,300}})\}}',
    re.M | re.S)


def norm(n):
    kind, _, hexpart = n.partition('_')
    try:
        return (kind.lstrip('W'), int(hexpart, 16))
    except ValueError:
        return (n, 0)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--max-insn', type=int, default=40)
    args = ap.parse_args()

    defined, aliased, stubbed = set(), set(), set()
    for path in glob.glob(os.path.join(SRC, '*.[ch]')):
        text = open(path, errors='ignore').read()
        for m in DEF_RE.finditer(text):
            defined.add(norm(m.group(1)))
        for m in HASH_RE.finditer(text):
            defined.add(norm(m.group(1)))
        for m in ALIAS_RE.finditer(text):
            aliased.add(norm(m.group(1)))
        for m in STUB_DEF_RE.finditer(text):
            if 'TODO' in m.group(2) or 'stub_' in m.group(2) or \
               not re.search(r'\b(W|N)RD|mom_|mem_|dos_|FUNC_|W?FUNC_|WOVR_|OVR_',
                             m.group(2)):
                stubbed.add(norm(m.group(1)))

    funcs, cur = {}, None
    for line in open(os.path.join(OUT, 'WIZARDS.overlay.disasm.txt'), errors='ignore'):
        m = HDR_RE.match(line.strip())
        if m:
            cur = m.group(1)
            funcs[cur] = {'insn': 0, 'db': 0, 'calls': []}
            continue
        if cur is None:
            continue
        if line.strip().startswith('db'):
            funcs[cur]['db'] += 1
            continue
        m = INSN_RE.match(line)
        if not m:
            continue
        funcs[cur]['insn'] += 1
        if m.group(1) in ('call', 'lcall'):
            tgt = re.search(r'->\s*(\S+)', m.group(2))
            if tgt:
                funcs[cur]['calls'].append(tgt.group(1))

    rows = []
    for name, f in funcs.items():
        if norm('W' + name) in defined:
            continue
        if f['db'] or f['insn'] > args.max_insn:
            continue
        open_t, interior_t = [], []
        for t in sorted(set(f['calls'])):
            n = norm(t)
            if n in aliased and n not in stubbed:
                interior_t.append(t)
            elif n not in defined and n not in stubbed:
                open_t.append(t)
        if open_t or interior_t:
            continue
        rows.append((f['insn'], name, f['calls']))
    rows.sort()
    for insn, name, calls in rows:
        print(f'{name:12s} insn={insn:4d} calls={len(calls):3d}  {" ".join(calls)}')


if __name__ == '__main__':
    main()
