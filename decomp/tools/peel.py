#!/usr/bin/env python3
"""Peelable clusters of missing WIZARDS overlay functions.

Builds the call graph from the annotated overlay listing (near calls and far
calls whose target resolves to an overlay entry), then reports seeds whose
whole missing-dependency closure is small, so a batch can be reconstructed
bottom-up in one go.

Usage: tools/peel.py [--max-closure N] [--seed OVR_XXXXX]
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
TGT_RE = re.compile(r'->\s*(\S+)')


def norm(n):
    kind, _, hexpart = n.partition('_')
    try:
        return (kind.lstrip('W'), int(hexpart, 16))
    except ValueError:
        return (n, 0)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--max-closure', type=int, default=4)
    ap.add_argument('--seed')
    ap.add_argument('--show-graph', action='store_true')
    args = ap.parse_args()

    defined = set()
    for path in glob.glob(os.path.join(SRC, '*.[ch]')):
        text = open(path, errors='ignore').read()
        for m in DEF_RE.finditer(text):
            defined.add(norm(m.group(1)))
        for m in HASH_RE.finditer(text):
            defined.add(norm(m.group(1)))

    funcs, cur = {}, None
    for line in open(os.path.join(OUT, 'WIZARDS.overlay.disasm.txt'), errors='ignore'):
        m = HDR_RE.match(line.strip())
        if m:
            cur = m.group(1)
            funcs[cur] = {'insn': 0, 'db': 0, 'calls': [], 'far': 0}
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
        mn, rest = m.group(1), m.group(2)
        if mn in ('lcall', 'ljmp'):
            funcs[cur]['far'] += 1
        if mn in ('call', 'lcall'):
            t = TGT_RE.search(rest)
            if t:
                funcs[cur]['calls'].append(t.group(1).partition('+')[0])

    missing = {n for n in funcs if norm('W' + n) not in defined}

    def unresolved_callees(n):
        """Call targets that are neither reconstructed nor missing overlay."""
        bad = []
        for t in funcs[n]['calls']:
            if t in funcs:
                if t in missing:
                    continue
            elif norm(t) in defined:
                continue
            bad.append(t)
        return bad

    def closure(seed, limit):
        seen, todo = set(), [seed]
        while todo:
            n = todo.pop()
            if n in seen or n not in missing:
                continue
            seen.add(n)
            if len(seen) > limit:
                return seen
            todo.extend(t for t in funcs[n]['calls'] if t in missing)
        return seen

    if args.seed:
        seen = closure(args.seed, 10 ** 6)
        for n in sorted(seen, key=lambda x: -funcs[x]['insn']):
            f = funcs[n]
            dep = sorted({t for t in f['calls'] if t in missing and t != n})
            bad = unresolved_callees(n)
            print(f'{n:12s} insn={f["insn"]:4d} db={f["db"]:3d} far={f["far"]:3d} '
                  f'missing_callees={" ".join(dep) if dep else "-"} '
                  f'unresolved={" ".join(bad) if bad else "-"}')
        return

    rows = []
    for n in missing:
        c = closure(n, args.max_closure)
        if len(c) <= args.max_closure:
            bad = [t for x in c for t in unresolved_callees(x)]
            if bad:
                continue
            total = sum(funcs[x]['insn'] for x in c)
            rows.append((total, n, c))
    rows.sort()
    for total, n, c in rows:
        print(f'{n:12s} closure={len(c)} insn_total={total:5d} {" ".join(sorted(c))}')


if __name__ == '__main__':
    main()
