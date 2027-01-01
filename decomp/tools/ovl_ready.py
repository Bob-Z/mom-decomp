#!/usr/bin/env python3
"""Readiness worklist for the WIZARDS overlay, robust to jump tables.

The stock ovl_worklist.py reads call targets from the annotated disassembly,
but the disassembler loses sync after CS jump tables, so calls inside the
`db` case bodies are invisible and functions look "ready" when they are not.

This tool re-disassembles every missing overlay function linearly from the
raw EXE bytes (capstone), collects near and far call targets, resolves each
to its containing function entry, and checks the C sources for a body (a
definition, a stub, or an interior.h alias to one).

    tools/ovl_ready.py            # summary + ready list
    tools/ovl_ready.py --all      # include blocked functions
"""
import argparse
import glob
import os
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mzparse import MZImage
from capstone import Cs, CS_ARCH_X86, CS_MODE_16

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXE = os.path.join(os.path.dirname(ROOT), 'WIZARDS.EXE')
OUT = os.path.join(ROOT, 'out')
SRC_GLOB = os.path.join(ROOT, 'src', '*.[ch]')

HDR_RE = re.compile(r'^((?:FUNC|OVR)_[0-9A-F]+):')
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


def load_entries(path):
    """address -> function name for every header in a disassembly listing."""
    entries = {}
    for line in open(path, errors='ignore'):
        m = HDR_RE.match(line.strip())
        if not m:
            continue
        name = m.group(1)
        # the first instruction line after the header carries the address
        entries.setdefault(name, None)
    # second pass with lookahead for the address
    lines = open(path, errors='ignore').read().splitlines()
    cur = None
    for line in lines:
        m = HDR_RE.match(line.strip())
        if m:
            cur = m.group(1)
            continue
        if cur is not None:
            m2 = re.match(r'^ ([0-9a-f]+):', line)
            if m2:
                entries[cur] = int(m2.group(1), 16)
                cur = None
    return {k: v for k, v in entries.items() if v is not None}


def resolve(addr, ranges):
    lo, hi = 0, len(ranges) - 1
    while lo <= hi:
        mid = (lo + hi) // 2
        start, name = ranges[mid]
        if addr < start:
            hi = mid - 1
        elif mid + 1 < len(ranges) and addr >= ranges[mid + 1][0]:
            lo = mid + 1
        else:
            return name
    return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--all', action='store_true')
    args = ap.parse_args()
    defined, stubbed = load_src()

    img = MZImage(EXE)
    raw = img.raw
    ovl_start = img.header_size + img.image_size
    ovl_base = img.image_size

    def file_off(addr):
        if addr < ovl_base:
            return img.header_size + addr
        return ovl_start + (addr - ovl_base)

    main_entries = load_entries(os.path.join(OUT, 'WIZARDS.disasm.txt'))
    ovl_entries = load_entries(os.path.join(OUT, 'WIZARDS.overlay.disasm.txt'))
    main_ranges = sorted((a, n) for n, a in main_entries.items())
    ovl_ranges = sorted((a, n) for n, a in ovl_entries.items())
    starts = [a for a, _ in ovl_ranges]

    md = Cs(CS_ARCH_X86, CS_MODE_16)
    rows = []
    for i, (start, name) in enumerate(ovl_ranges):
        if norm('W' + name) in defined:
            continue
        end = starts[i + 1] if i + 1 < len(starts) else ovl_base + len(raw) - ovl_start
        data = raw[file_off(start):file_off(end)]
        open_targets, seen = [], set()
        for ins in md.disasm(data, start):
            if ins.mnemonic in ('call', 'jmp', 'ljmp', 'lcall'):
                ops = ins.op_str
                m = re.match(r'0x([0-9a-f]+), 0x([0-9a-f]+)', ops)
                if m:  # far seg:off (segment stored relative to load)
                    tgt = int(m.group(1), 16) * 16 + int(m.group(2), 16)
                else:
                    m = re.match(r'0x([0-9a-f]+)$', ops)
                    if not m:
                        continue
                    tgt = int(m.group(1), 16)
                if tgt < ovl_base:
                    tname = resolve(tgt, main_ranges)
                    own = ('FUNC', tgt)
                else:
                    tname = resolve(tgt, ovl_ranges)
                    own = ('OVR', tgt - ovl_base)
                interior = tname is not None and norm(tname) != own
                if interior and norm(tname) == norm('W' + name):
                    continue          # jump inside the function itself
                key = own if interior else (norm(tname) if tname else own)
                if key == norm('W' + name) or key in seen:
                    continue
                seen.add(key)
                if key in defined or key in stubbed:
                    continue
                if interior and norm(tname) in stubbed:
                    # the opaque _ALT stub for the containing function takes
                    # the words the interior call site pushes
                    continue
                if interior:
                    open_targets.append(f'{tname}+0x{tgt - (int(tname.split("_")[1], 16) + (0 if tgt < ovl_base else ovl_base)):x}')
                else:
                    open_targets.append(tname or f'0x{tgt:x}')
        rows.append((len(open_targets), len(data), name, open_targets))
    rows.sort(key=lambda r: (r[0], r[1]))
    ready = [r for r in rows if r[0] == 0]
    print(f'missing={len(rows)} ready={len(ready)} blocked={len(rows) - len(ready)}')
    shown = rows if args.all else ready
    for nopen, size, name, targets in shown[:2000]:
        t = '' if not targets else '  open: ' + ' '.join(targets[:6])
        print(f'{name:12s} bytes={size:5d}{t}')


if __name__ == '__main__':
    main()
