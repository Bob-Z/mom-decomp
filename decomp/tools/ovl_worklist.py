#!/usr/bin/env python3
"""Worklist for the remaining WIZARDS overlay functions.

For every function in WIZARDS.overlay.disasm.txt that has no WOVR_
reconstruction yet, classify its callees:

  resolved   the target has a C reconstruction (overlay WOVR_*, main WFUNC_*)
  stub       only an opaque stub exists (declared, body just records)
  open       no C body at all

A function is "ready" when every call target is resolved or stubbed (the
port can be written today), "blocked" otherwise.  Output is sorted by
readiness, then size, so the next session can pick the cheapest work first.

    tools/ovl_worklist.py            # summary + ready list
    tools/ovl_worklist.py --all      # include blocked functions
"""
import argparse
import glob
import os
import re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, 'out')
SRC_GLOB = os.path.join(ROOT, 'src', '*.[ch]')

HDR_RE = re.compile(r'^((?:FUNC|OVR)_[0-9A-F]+):')
INSN_RE = re.compile(r'^\s+[0-9a-f]+:\s+[0-9a-f]+\s+(\S+)\s*(.*)$')
NAME = r'(?:W)?(?:FUNC|OVR)_[0-9A-Fa-f]+'
DEF_RE = re.compile(rf'^[ \t]*(?:void|u8|u16|u32|s16|int)\s+({NAME})\s*\(', re.M)
STUB_DEF_RE = re.compile(
    rf'^[ \t]*(?:void|u8|u16|u32|s16|int)\s+({NAME})\s*\([^;\n]*\)\s*\{{([^{{}}]{{0,300}})\}}',
    re.M | re.S)
HASH_RE = re.compile(rf'#define\s+({NAME})\s+({NAME})\b')


def norm(name):
    kind, _, hexpart = name.partition('_')
    try:
        return (kind.lstrip('W'), int(hexpart, 16))
    except ValueError:
        return (name, 0)


def load_src():
    defined, stubbed, aliases = set(), set(), {}
    for path in glob.glob(SRC_GLOB):
        text = open(path, errors='ignore').read()
        for m in DEF_RE.finditer(text):
            defined.add(norm(m.group(1)))
        for m in STUB_DEF_RE.finditer(text):
            if 'TODO' in m.group(2):
                stubbed.add(norm(m.group(1)))
            elif not re.search(r'\b(W|N)RD|mom_|mem_|dos_|FUNC_|W?FUNC_|WOVR_|OVR_',
                              m.group(2)):
                stubbed.add(norm(m.group(1)))
        for m in HASH_RE.finditer(text):
            aliases.setdefault(norm(m.group(1)), set()).add(norm(m.group(2)))
    for k, targets in aliases.items():
        if targets & defined:
            defined.add(k)
    return defined, stubbed


def parse_overlay():
    path = os.path.join(OUT, 'WIZARDS.overlay.disasm.txt')
    funcs, cur = {}, None
    for line in open(path, errors='ignore'):
        m = HDR_RE.match(line.strip())
        if m:
            cur = {'name': m.group(1), 'insn': 0, 'calls': []}
            funcs[cur['name']] = cur
            continue
        if cur is None:
            continue
        m = INSN_RE.match(line)
        if not m:
            continue
        cur['insn'] += 1
        mnem, ops = m.group(1), m.group(2)
        if mnem not in ('call', 'lcall'):
            continue
        ann = re.search(r'->\s*(\S+)\s*@\s*(0x[0-9a-f]+)', ops)
        if ann:
            cur['calls'].append((ann.group(1), int(ann.group(2), 16)))
        else:
            tgt = re.search(r'->\s*(\S+)', ops)
            if tgt:
                cur['calls'].append((tgt.group(1), None))
    return funcs


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--all', action='store_true')
    args = ap.parse_args()
    defined, stubbed = load_src()
    funcs = parse_overlay()
    rows = []
    for name, f in funcs.items():
        if norm('W' + name) in defined:
            continue
        open_targets = []
        for tname, addr in f['calls']:
            n = norm(tname)
            if n in defined or n in stubbed:
                continue
            open_targets.append(tname)
        rows.append((len(open_targets), f['insn'], name, open_targets))
    rows.sort(key=lambda r: (r[0], r[1]))
    ready = [r for r in rows if r[0] == 0]
    print(f'missing={len(rows)} ready={len(ready)} blocked={len(rows) - len(ready)}')
    print(f'ready instructions={sum(r[1] for r in ready)}')
    shown = rows if args.all else ready
    for nopen, insn, name, targets in shown[:400]:
        t = '' if not targets else '  open: ' + ' '.join(targets[:6])
        print(f'{name:12s} insn={insn:4d}{t}')
    with open(os.path.join(OUT, 'ovl_worklist.txt'), 'w') as fp:
        for nopen, insn, name, targets in rows:
            fp.write(f'{name}\tinsn={insn}\topen={len(targets)}\t'
                     f'{" ".join(targets)}\n')
    print(f'wrote {os.path.join(OUT, "ovl_worklist.txt")}')


if __name__ == '__main__':
    main()
