#!/usr/bin/env python3
"""Print the disassembly of the given functions, e.g.

    python3 tools/show_func.py WIZARDS.disasm.txt FUNC_00F1E FUNC_0FB2B

The whole body is printed verbatim, including `db` lines the linear walk did
not decode, up to the next FUNC_/OVR_ header.
"""
import re
import sys

path = sys.argv[1]
wanted = set(sys.argv[2:])
lines = open(path).read().splitlines()
cur = None
for line in lines:
    m = re.match(r'((?:FUNC|OVR)_[0-9A-F]+):', line)
    if m:
        cur = m.group(1)
        if cur in wanted:
            print(line)
        continue
    if cur in wanted:
        print(line)
