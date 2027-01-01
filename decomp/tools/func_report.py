#!/usr/bin/env python3
"""Print overlay function listings with far-call targets resolved.

The annotated listing shows the *unrelocated* segment word for far calls;
this tool resolves each `lcall`/`ljmp` through the FBOV fixup table (and the
module botrp dispatch for function references) so the printed target is the
function the loader actually enters.

Usage: tools/func_report.py OVR_XXXXX [OVR_YYYYY ...]
"""
import os
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from ovl_fixups import Overlay

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
HDR_RE = re.compile(r'^((?:FUNC|OVR)_[0-9A-F]+):')


def main():
    ov = Overlay(os.path.join(os.path.dirname(ROOT), 'WIZARDS.EXE'))
    fix_by_site = {}
    for m in ov.modules:
        for f in ov.fixups(m):
            fix_by_site[f['site_file']] = f
    wanted = set(sys.argv[1:])
    cur = None
    for line in open(os.path.join(ROOT, 'out', 'WIZARDS.overlay.disasm.txt'),
                     errors='ignore'):
        m = HDR_RE.match(line.strip())
        if m:
            cur = m.group(1)
            if cur in wanted:
                print(line.rstrip())
            continue
        if cur not in wanted:
            continue
        im = re.match(r'^\s+([0-9a-f]+):\s+[0-9a-f]+\s+(\S+)\s*(.*)$', line)
        if im and im.group(2) in ('lcall', 'ljmp'):
            addr = int(im.group(1), 16)
            fx = fix_by_site.get(addr + ov.hdr + 3)
            extra = ''
            if fx is not None:
                r = ov.resolve_far(fx)
                extra = f'   [fixed -> {r or "stub"}]'
            print(line.rstrip() + extra)
            continue
        print(line.rstrip())


if __name__ == '__main__':
    main()
