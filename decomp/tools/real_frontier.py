#!/usr/bin/env python3
"""Real frontier: TODO stub bodies whose dependencies are already available.

Unlike frontier.py / safe_queue.py, this tool does NOT count a `#define`
placeholder or a `/* TODO */` body as a reconstruction.  It linearly
disassembles each still-stubbed WIZARDS overlay function from the raw EXE bytes
(so calls hidden behind CS jump tables are included), resolves near calls to
containing entries and far calls through the FBOV fixup table, and reports the
stubs whose callees are all either real reconstructions or documented opaque
stubs.

Usage: tools/real_frontier.py [--max-insn N] [--all]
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
from ovl_fixups import Overlay

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXE = os.path.join(os.path.dirname(ROOT), 'WIZARDS.EXE')
OUT = os.path.join(ROOT, 'out')
SRC_GLOB = os.path.join(ROOT, 'src', '*.[ch]')

NAME = r'(?:W)?(?:FUNC|OVR)_[0-9A-Fa-f]+'
DEF_RE = re.compile(rf'^[ \t]*(?:void|u8|u16|u32|s16|int)\s+({NAME})\s*\([^;]{{0,2000}}?\)\s*\{{', re.M | re.S)
HASH_RE = re.compile(rf'#define\s+({NAME})\b')
MACRO_RE = re.compile(rf'#define\s+({NAME})\([^)]*\)\s+([^\n]+)')


def norm(n):
    kind, _, hexpart = n.partition('_')
    try:
        return (kind.lstrip('W'), int(hexpart, 16))
    except ValueError:
        return (n, 0)


def load_src():
    real, stubbed, aliases, macros = set(), set(), {}, {}
    for path in glob.glob(SRC_GLOB):
        text = open(path, errors='ignore').read()
        for m in DEF_RE.finditer(text):
            # extract body up to matching brace (simple brace balance)
            i = m.end()
            depth = 1
            while i < len(text) and depth:
                if text[i] == '{':
                    depth += 1
                elif text[i] == '}':
                    depth -= 1
                i += 1
            body = text[m.end():i]
            k = norm(m.group(1))
            if 'TODO' in body or 'not yet decompiled' in body:
                stubbed.add(k)
            elif re.fullmatch(r'\s*(\(void\)\w+;\s*)+\s*', body) and not re.search(r'\b(W|N)RD|mom_|mem_|dos_', body):
                stubbed.add(k)
            else:
                real.add(k)
        for m in MACRO_RE.finditer(text):
            k = norm(m.group(1))
            body = m.group(2)
            if '(' in body and any(x in body for x in ('_ALT', 'stub_', '(void)')):
                macros[k] = body
            elif re.search(r'\b(W|N)RD|mom_|FUNC_|OVR_|WFUNC_|WOVR_', body):
                real.add(k)
            else:
                stubbed.add(k)
        for m in HASH_RE.finditer(text):
            if m.group(1) in dict((k, v) for k, v in []):
                pass
    # interior.h / altentry.c aliases: name -> target name
    for path in glob.glob(os.path.join(ROOT, 'src', '*.h')) + glob.glob(os.path.join(ROOT, 'src', '*.c')):
        text = open(path, errors='ignore').read()
        for m in re.finditer(rf'#define\s+({NAME})\s+({NAME})\b', text):
            aliases.setdefault(norm(m.group(1)), set()).add(norm(m.group(2)))
    for k, targets in aliases.items():
        if targets & real:
            real.add(k)
        elif targets & stubbed:
            stubbed.add(k)
    return real, stubbed, macros, aliases


def load_entries():
    entries = []
    for line in open(os.path.join(OUT, 'WIZARDS.overlay.symbols.txt')):
        parts = line.split()
        if len(parts) == 2:
            entries.append((int(parts[1], 16), parts[0]))
    return sorted(entries)


def resolve(addr, entries):
    lo, hi = 0, len(entries) - 1
    while lo <= hi:
        mid = (lo + hi) // 2
        if addr < entries[mid][0]:
            hi = mid - 1
        elif mid + 1 < len(entries) and addr >= entries[mid + 1][0]:
            lo = mid + 1
        else:
            return entries[mid][1]
    return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--max-insn', type=int, default=400)
    ap.add_argument('--all', action='store_true')
    args = ap.parse_args()
    real, stubbed, macros, aliases = load_src()
    print(f'real={len(real)} stubbed={len(stubbed)} macros={len(macros)}', file=sys.stderr)

    ov = Overlay(EXE)
    img = ov.img
    ovl_start = ov.ovr_name_base
    ovl_base = img.image_size
    fix_by_site = {}
    for m in ov.modules:
        for f in ov.fixups(m):
            fix_by_site[f['site_file']] = f
    entries = load_entries()
    starts = [a for a, _ in entries]
    main_ranges = sorted((int(p.split()[1], 16), p.split()[0])
                         for p in open(os.path.join(OUT, 'WIZARDS.symbols.txt'))
                         if len(p.split()) == 2)
    ovl_ranges = sorted((a - ovl_base, n) for a, n in entries)
    md = Cs(CS_ARCH_X86, CS_MODE_16)

    rows = []
    for i, (start, name) in enumerate(entries):
        k = norm('W' + name)
        if k not in stubbed or k in real:
            continue
        end = starts[i + 1] if i + 1 < len(starts) else ovl_base + len(ov.raw) - ovl_start
        data = ov.raw[ovl_start + (start - ovl_base):ovl_start + (end - ovl_base)]
        insns, bad, deps = 0, [], []
        for ins in md.disasm(data, start - ovl_base):
            insns += 1
            if ins.mnemonic not in ('call', 'lcall', 'jmp', 'ljmp'):
                continue
            ops = ins.op_str
            fm = re.match(r'0x([0-9a-f]+),\s*0x([0-9a-f]+)', ops)
            if fm:  # far seg:off, unrelocated -> resolve via fixup table
                site_file = ovl_start + (ins.address + ovl_base - ovl_base) + len(ins.bytes) - 2
                fx = fix_by_site.get(site_file)
                if fx is None:
                    bad.append(f'{ins.mnemonic}@0x{ins.address:x}:nofixup')
                    continue
                tgt = ov.resolve_far(fx)
                if tgt is None:
                    # check if a documented stub/macro covers the fixed target
                    raw_tgt = fx['target']
                    if raw_tgt:
                        tk = norm('W' + raw_tgt) if raw_tgt.startswith(('OVR_', 'FUNC_')) else norm(raw_tgt)
                        if tk in stubbed or tk in macros:
                            deps.append(raw_tgt + '?')
                            continue
                    bad.append(f'{ins.mnemonic}@0x{ins.address:x}:{fx["target"] or "stub"}')
                    continue
                tk = norm('W' + tgt) if tgt.startswith(('OVR_', 'FUNC_')) else norm(tgt)
                if tk in real or tk in stubbed or tk in macros:
                    deps.append(tgt + ('' if tk in real else '?'))
                else:
                    bad.append(f'{ins.mnemonic}@0x{ins.address:x}:{tgt}')
                continue
            nm = re.match(r'0x([0-9a-f]+)$', ops)
            if not nm:
                continue
            tgt = int(nm.group(1), 16)
            if tgt < ovl_base:
                tname = resolve(tgt, main_ranges) or f'FUNC_{tgt:05X}'
                tk = norm('W' + tname)
                # interior of a main-image function? check if it is a known alias
                own = norm('FUNC_' + f'{tgt:05X}')
                if tname and norm('W' + tname) != own and tk not in aliases:
                    # exact target entry is a main image interior
                    bad.append(f'call@0x{ins.address:x}:{tname}+0x{tgt - int(tname.split("_")[1], 16):x}')
                    continue
            else:
                tname = resolve(tgt - ovl_base, ovl_ranges) or f'OVR_{tgt - ovl_base:05X}'
                tk = norm('W' + tname)
                if tgt - ovl_base != start and tname and tk != norm('W' + tname):
                    pass
            if tk in real or tk in stubbed or tk in macros:
                deps.append(tname + ('' if tk in real else '?'))
            elif tk == k:
                continue
            else:
                bad.append(f'call@0x{ins.address:x}:{tname}')
        if insns > args.max_insn:
            continue
        rows.append((len(bad), insns, name, bad, deps))
    rows.sort(key=lambda r: (r[0], r[1]))
    ready = [r for r in rows if r[0] == 0]
    print(f'todo={len(rows)} ready={len(ready)}', file=sys.stderr)
    for nbad, insns, name, bad, deps in (ready if not args.all else rows)[:400]:
        b = '' if not bad else '  open: ' + ' '.join(bad[:6])
        d = '  deps: ' + ' '.join(sorted(set(deps))[:6]) if deps else ''
        print(f'{name:12s} insn={insns:4d}{b}{d}')


if __name__ == '__main__':
    main()
