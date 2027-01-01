#!/usr/bin/env python3
"""Look up the C reconstruction name for an address of a given executable.

    tools/sym_lookup.py WIZARDS 0x4faa 0x880
    tools/sym_lookup.py MAGIC 0x88c

Prints, per address: the disassembly function header containing it, the
normalized symbol(s) defined in src/ (W-prefixed names count for both
executables, as in status.py), and any interior/alias chain from #defines.
"""
import glob
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, 'out')
SRC_GLOB = os.path.join(ROOT, 'src', '*.[ch]')

NAME = r'(?:W)?(?:FUNC|OVR)_[0-9A-Fa-f]+'
DEF_RE = re.compile(
    rf'^[ \t]*(?:void|u8|u16|u32|s16|int)\s+({NAME})\s*\(', re.M)
HASH_RE = re.compile(rf'#define\s+({NAME})\s+({NAME})\b')
HDR_RE = re.compile(r'^((?:FUNC|OVR)_[0-9A-F]+):')


def norm(name):
    kind, _, hexpart = name.partition('_')
    try:
        return (kind.lstrip('W'), int(hexpart, 16))
    except ValueError:
        return (name, 0)


def load():
    defined = {}
    aliases = {}
    for path in glob.glob(SRC_GLOB):
        text = open(path, errors='ignore').read()
        for m in DEF_RE.finditer(text):
            defined.setdefault(norm(m.group(1)), set()).add(m.group(1))
        for m in HASH_RE.finditer(text):
            aliases.setdefault(m.group(1), set()).add(m.group(2))
    return defined, aliases


def resolve(name, aliases, seen=None):
    seen = seen or set()
    if name in seen:
        return set()
    seen.add(name)
    out = {name}
    for nxt in aliases.get(name, ()):
        out |= resolve(nxt, aliases, seen)
    return out


def headers(exe):
    path = os.path.join(OUT, f'{exe}.disasm.txt')
    if not os.path.exists(path):
        return []
    out = []
    for line in open(path, errors='ignore'):
        m = HDR_RE.match(line.strip())
        if m:
            out.append((int(m.group(1).split('_')[1], 16), m.group(1)))
    return out


def main():
    exe = sys.argv[1].upper()
    addrs = [int(a, 16) for a in sys.argv[2:]]
    defined, aliases = load()
    hdrs = headers(exe)
    for addr in addrs:
        containing = None
        for a, name in hdrs:
            if a <= addr:
                containing = (a, name)
            else:
                break
        names = set()
        for n in defined.get(norm(f'FUNC_{addr:05X}'), ()):
            names |= resolve(n, aliases)
        print(f'{exe} {addr:#07x}: header={containing[1] if containing else "-"}'
              f'{"+" + hex(addr - containing[0]) if containing and addr != containing[0] else ""}'
              f'  C={", ".join(sorted(names)) or "-"}')


if __name__ == '__main__':
    main()
