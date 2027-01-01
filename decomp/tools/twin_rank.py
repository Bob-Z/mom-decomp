#!/usr/bin/env python3
"""Rank missing WIZARDS overlay functions by their best reconstructed twin.

Combines shape_match over three candidate pools (MAGIC overlay, MAGIC main,
WIZARDS main) and drops functions that already have a WOVR_ reconstruction.
Output: one line per missing function, best twin first.
"""
import glob
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, 'src')
NAME = r'(?:W)?(?:FUNC|OVR)_[0-9A-Fa-f]+'
DEF_RE = re.compile(
    rf'^[ \t]*(?:void|u8|u16|u32|s16|int)\s+({NAME})\s*\([^;]{{0,400}}?\)\s*\{{',
    re.M | re.S)


def norm(n):
    kind, _, hexpart = n.partition('_')
    return (kind.lstrip('W'), int(hexpart, 16))


def defined():
    """Functions with a real (non-TODO, non-recording) body."""
    out = set()
    for path in glob.glob(os.path.join(SRC, '*.[ch]')):
        text = open(path, errors='ignore').read()
        for m in DEF_RE.finditer(text):
            i = m.end()
            depth = 1
            while i < len(text) and depth:
                if text[i] == '{':
                    depth += 1
                elif text[i] == '}':
                    depth -= 1
                i += 1
            body = text[m.end():i]
            if 'TODO' in body or 'not yet decompiled' in body:
                continue
            if re.fullmatch(r'\s*(\(void\)\w+;\s*)+\s*', body) and not re.search(
                    r'\b(W|N)RD|mom_|mem_|dos_', body):
                continue
            out.add(norm(m.group(1)))
        for m in re.finditer(rf'#define\s+({NAME})\([^)]*\)\s+([^\n]+)', text):
            if re.search(r'\b(W|N)RD|mom_|FUNC_|OVR_|WFUNC_|WOVR_', m.group(2)):
                out.add(norm(m.group(1)))
    return out


def main():
    minscore = sys.argv[1] if len(sys.argv) > 1 else '0.95'
    done = defined()
    pools = [('MAGIC', 'overlay'), ('MAGIC', 'main'), ('WIZARDS', 'main'),
             ('WIZARDS', 'self-overlay')]
    best = {}
    for magic, kind in pools:
        cmd = [sys.executable, os.path.join(ROOT, 'tools', 'shape_match.py'),
               '--wiz-src', 'overlay', '--min-score', minscore, '--top', '1']
        if kind == 'self-overlay':
            cmd += ['--magic-file', os.path.join(ROOT, 'out', 'WIZARDS.overlay.disasm.txt')]
        else:
            cmd += ['--magic-src', kind]
        res = subprocess.run(cmd, capture_output=True, text=True)
        for line in res.stdout.splitlines():
            m = re.match(r'(\S+)\s+insns=\s*(\d+) -> (\S+) ([0-9.]+)', line)
            if not m:
                continue
            name, insns, twin, score = m.group(1), int(m.group(2)), m.group(3), float(m.group(4))
            if norm('W' + name) in done:
                continue
            if norm(twin) not in done:
                continue
            key = name
            if key not in best or score > best[key][0]:
                best[key] = (score, insns, twin, f'{magic} {kind}')
    rows = sorted(best.items(), key=lambda kv: (-kv[1][0], kv[1][1]))
    for name, (score, insns, twin, pool) in rows:
        print(f'{name:12s} insns={insns:4d} {score:.3f} twin={twin:12s} [{pool}]')


if __name__ == '__main__':
    main()
