#!/usr/bin/env python3
"""List missing WIZARDS overlay functions with a clean decode.

A function is "clean" when its body has no `db` lines (the linear walk did
not lose sync).  Prints insn count, db count, call targets and the best
shape_match twin found previously (if the name appears in the given file).

Usage: tools/clean_queue.py [--max-insn N] [--twin FILE]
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
HDR_RE = re.compile(r'^((?:FUNC|OVR)_[0-9A-F]+):')
INSN_RE = re.compile(r'^\s+[0-9a-f]+:\s+[0-9a-f]+\s+(\S+)\s*(.*)$')


def norm(n):
    kind, _, hexpart = n.partition('_')
    try:
        return (kind.lstrip('W'), int(hexpart, 16))
    except ValueError:
        return (n, 0)


def defined():
    out = set()
    for path in glob.glob(os.path.join(SRC, '*.[ch]')):
        text = open(path, errors='ignore').read()
        for m in DEF_RE.finditer(text):
            out.add(norm(m.group(1)))
        for m in HASH_RE.finditer(text):
            out.add(norm(m.group(1)))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--max-insn', type=int, default=60)
    ap.add_argument('--twin', help='file with "<name> ... twin=<name>" lines')
    args = ap.parse_args()
    done = defined()
    twins = {}
    if args.twin:
        for line in open(args.twin):
            m = re.match(r'(\S+)\s+insns=\s*\d+\s+[\d.]+\s+twin=(\S+)', line)
            if m:
                twins[m.group(1)] = m.group(2)
    funcs = {}
    cur = None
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
        if norm('W' + name) in done:
            continue
        if f['db'] or f['insn'] > args.max_insn:
            continue
        rows.append((f['insn'], name, f))
    rows.sort()
    for insn, name, f in rows:
        tw = twins.get(name, '')
        print(f'{name:12s} insn={insn:4d} calls={len(f["calls"]):3d} '
              f'{"twin=" + tw if tw else ""}'
              f'  {" ".join(sorted(set(f["calls"]))[:8])}')


if __name__ == '__main__':
    main()
