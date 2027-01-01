#!/usr/bin/env python3
"""Strict frontier for WIZARDS overlay reconstruction.

Lists missing overlay functions that are statically safe:

  * clean linear decode (no `db` lines in the annotated listing),
  * every near call target resolves to a reconstructed function entry,
  * every far call/ljmp segment is *not* redirected by the Borland loader's
    fixup table (or, if it is, the final segment equals the statically
    annotated one and no function-reference fixup applies), so the listing's
    target is genuine.

Usage: tools/frontier.py [--max-insn N] [--all]
"""
import argparse
import glob
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from ovl_fixups import Overlay  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, 'out')
SRC = os.path.join(ROOT, 'src')

NAME = r'(?:W)?(?:FUNC|OVR)_[0-9A-Fa-f]+'
DEF_RE = re.compile(
    rf'^[ \t]*(?:void|u8|u16|u32|s16|int)\s+({NAME})\s*\([^;]{{0,400}}?\)\s*\{{',
    re.M | re.S)
HASH_RE = re.compile(rf'#define\s+({NAME})\b')
HDR_RE = re.compile(r'^((?:FUNC|OVR)_[0-9A-F]+):')
INSN_RE = re.compile(r'^\s+([0-9a-f]+):\s+[0-9a-f]+\s+(\S+)\s*(.*)$')
TGT_RE = re.compile(r'->\s*(\S+)')
FAR_OP_RE = re.compile(r'0x([0-9a-f]+),\s*0x([0-9a-f]+)')


def norm(n):
    kind, _, hexpart = n.partition('_')
    try:
        return (kind.lstrip('W'), int(hexpart, 16))
    except ValueError:
        return (n, 0)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('exe', nargs='?', default='WIZARDS.EXE')
    ap.add_argument('--max-insn', type=int, default=100)
    ap.add_argument('--all', action='store_true')
    args = ap.parse_args()

    defined = set()
    for path in glob.glob(os.path.join(SRC, '*.[ch]')):
        text = open(path, errors='ignore').read()
        for m in DEF_RE.finditer(text):
            defined.add(norm(m.group(1)))
        for m in HASH_RE.finditer(text):
            defined.add(norm(m.group(1)))

    exe = args.exe
    if not os.path.isabs(exe) and not os.path.exists(exe):
        exe = os.path.join(os.path.dirname(ROOT), exe)
    ov = Overlay(exe)
    fix_by_site = {}
    for m in ov.modules:
        for f in ov.fixups(m):
            fix_by_site[f['site_file']] = f

    funcs, cur = {}, None
    for line in open(os.path.join(OUT, ov.stem + '.overlay.disasm.txt'), errors='ignore'):
        m = HDR_RE.match(line.strip())
        if m:
            cur = m.group(1)
            funcs[cur] = {'insn': 0, 'db': 0, 'calls': [], 'far': []}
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
        addr, mn, rest = int(m.group(1), 16), m.group(2), m.group(3)
        t = TGT_RE.search(rest)
        tgt = t.group(1) if t else None
        if mn == 'call' and tgt:
            funcs[cur]['calls'].append(tgt)
        elif mn in ('lcall', 'ljmp'):
            fo = FAR_OP_RE.match(rest)
            seg = int(fo.group(1), 16) if fo else None
            off = int(fo.group(2), 16) if fo else None
            funcs[cur]['far'].append((addr, mn, seg, off, tgt))

    rows = []
    for name, f in funcs.items():
        if norm('W' + name) in defined:
            continue
        if f['db'] or f['insn'] > args.max_insn:
            continue
        bad = []
        for t in sorted(set(f['calls'])):
            base, plus, _ = t.partition('+')
            if plus:
                if norm(base + '_ALT') not in defined:
                    bad.append(t)
            elif norm(t) != norm(name) and norm(t) not in defined:
                bad.append(t)
        for addr, mn, seg, off, tgt in f['far']:
            file_site = addr + ov.hdr + 3
            fx = fix_by_site.get(file_site)
            if fx is not None:
                final = ov.resolve_far(fx)
                if final is None or norm(final) not in defined:
                    bad.append(f'{mn}@0x{addr:x}:{final or "stub"}')
                continue
            if tgt is None or norm(tgt) not in defined:
                bad.append(f'{mn}@0x{addr:x}:{tgt or "?"}')
        if bad and not args.all:
            continue
        rows.append((f['insn'], name, bad))
    rows.sort()
    for insn, name, bad in rows:
        b = '' if not bad else '  open: ' + ' '.join(bad[:6])
        print(f'{name:12s} insn={insn:4d}{b}')


if __name__ == '__main__':
    main()
