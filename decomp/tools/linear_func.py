#!/usr/bin/env python3
"""Linear disassembly of one WIZARDS overlay function straight from the EXE.

Unlike the annotated listing (which loses sync after CS jump tables), this
sweeps every byte of the function's range, so jump-table case bodies are
decoded.  Addresses are printed as overlay-relative (OVR space).

Usage: tools/linear_func.py OVR_XXXXX [OVR_YYYYY ...]
"""
import os
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mzparse import MZImage
from capstone import Cs, CS_ARCH_X86, CS_MODE_16

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXE = os.path.join(os.path.dirname(ROOT), 'WIZARDS.EXE')


def load_entries():
    entries = []
    path = os.path.join(ROOT, 'out', 'WIZARDS.overlay.symbols.txt')
    for line in open(path):
        parts = line.split()
        if len(parts) == 2:
            entries.append((int(parts[1], 16), parts[0]))
    return sorted(entries)


def main():
    img = MZImage(EXE)
    raw = img.raw
    ovl_start = img.header_size + img.image_size
    ovl_base = img.image_size
    entries = load_entries()
    starts = [a for a, _ in entries]
    by_name = {n: a for a, n in entries}
    md = Cs(CS_ARCH_X86, CS_MODE_16)
    for name in sys.argv[1:]:
        start = by_name[name]
        i = starts.index(start)
        end = starts[i + 1] if i + 1 < len(starts) else ovl_base + len(raw) - ovl_start
        data = raw[ovl_start + (start - ovl_base): ovl_start + (end - ovl_base)]
        print(f'===== {name}  ovr 0x{start - ovl_base:x}-0x{end - ovl_base:x} '
              f'({len(data)} bytes) =====')
        for ins in md.disasm(data, start - ovl_base):
            print(f' {ins.address:06x}: {ins.bytes.hex():<16} {ins.mnemonic:<8} {ins.op_str}')


if __name__ == '__main__':
    main()
