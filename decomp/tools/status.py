#!/usr/bin/env python3
"""Progress report: how many recovered functions have a C reconstruction.

MAGIC.EXE uses the bare disassembly names (FUNC_xxxxx / OVR_xxxxx); the
WIZARDS.EXE reconstructions live in the same source tree under W-prefixed
names (WFUNC_xxxxx / WOVR_xxxxx) so both executables can be checked against
one shared test harness (see mom_select_context).
"""
import glob
import os
import re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, 'out')
SRC_GLOB = os.path.join(ROOT, 'src', '*.[ch]')

FUNC_RE = re.compile(r'^(FUNC_[0-9A-Fa-f]+|OVR_[0-9A-Fa-f]+):\s*$')
NAME = r'(?:W)?(?:FUNC|OVR)_[0-9A-Fa-f]+'
DEF_RE = re.compile(
    rf'^[ \t]*(?:void|u8|u16|u32|s16|int)\s+({NAME})\s*\([^;]{{0,2000}}?\)\s*\{{',
    re.M | re.S)
STUB_RE = re.compile(
    rf'^[ \t]*(?:void|u8|u16|u32|s16|int)\s+({NAME})\s*\([^;\n]*\)\s*\{{([^{{}}]{{0,300}})\}}',
    re.M | re.S)


def parse_disasm(path):
    funcs = []
    if not os.path.exists(path):
        return funcs
    lines = open(path, errors='ignore').readlines()
    i = 0
    while i < len(lines):
        m = FUNC_RE.match(lines[i].strip())
        if not m:
            i += 1
            continue
        name = m.group(1)
        j = i + 1
        insn = 0
        calls = []
        while j < len(lines) and not FUNC_RE.match(lines[j].strip()):
            s = lines[j]
            if re.match(r'^\s+[0-9a-f]+:\s', s):
                insn += 1
                for cm in re.finditer(rf'\b(?:call|lcall)\b.*\b({NAME})\b', s):
                    calls.append(cm.group(1))
            j += 1
        funcs.append({'name': name, 'insn': insn,
                      'calls': sorted(set(calls))})
        i = j
    return funcs


def parse_decomped():
    defined = set()
    stubbed = set()
    for path in glob.glob(SRC_GLOB):
        text = open(path, errors='ignore').read()
        for m in DEF_RE.finditer(text):
            defined.add(m.group(1))
        for m in STUB_RE.finditer(text):
            if 'TODO' in m.group(2):
                stubbed.add(m.group(1))
        if path.endswith('.h'):
            for m in re.finditer(rf'#define\s+({NAME})\b', text):
                defined.add(m.group(1))
    return defined, stubbed


def norm_name(name):
    """Compare symbol names by address, not by zero padding: the listings
    print FUNC_151F5 while the C sources may spell it WFUNC_0151F5."""
    kind, _, hexpart = name.partition('_')
    try:
        return (kind, int(hexpart, 16))
    except ValueError:
        return (name, 0)


def report(label, funcs, defined, stubbed, prefix=''):
    total = len(funcs)
    defined_n = {norm_name(n) for n in defined}
    stubbed_n = {norm_name(n) for n in stubbed}
    done = [f for f in funcs if norm_name(prefix + f['name']) in defined_n]
    missing = [f for f in funcs if norm_name(prefix + f['name']) not in defined_n]
    nstub = len([f for f in funcs if norm_name(prefix + f['name']) in stubbed_n])
    print(f'== {label} ==')
    print(f'total={total} done={len(done)} missing={len(missing)} stubbed={nstub}')
    missing_sorted = sorted(missing, key=lambda x: (x['insn'], x['name']))
    print('smallest missing:')
    for f in missing_sorted[:40]:
        print(f"  {f['name']:>12}  insn={f['insn']:<4} calls={len(f['calls']):<2}")
    return missing_sorted, nstub


def main():
    defined, stubbed = parse_decomped()
    targets = [
        ('MAGIC main', 'MAGIC.disasm.txt', ''),
        ('MAGIC overlay', 'MAGIC.overlay.disasm.txt', ''),
        ('WIZARDS main', 'WIZARDS.disasm.txt', 'W'),
        ('WIZARDS overlay', 'WIZARDS.overlay.disasm.txt', 'W'),
    ]
    lines = []
    for label, artifact, prefix in targets:
        funcs = parse_disasm(os.path.join(OUT, artifact))
        if not funcs:
            continue
        missing, nstub = report(label, funcs, defined, stubbed, prefix)
        print()
        lines.append(f'{label}: total={len(funcs)} '
                     f'done={len(funcs) - len(missing)} missing={len(missing)} '
                     f'stubbed={nstub}')
        for f in missing:
            lines.append(f'{label}\t{f["name"]}\tinsn={f["insn"]}\tcalls={len(f["calls"])}')
    out = os.path.join(OUT, 'status.txt')
    with open(out, 'w') as fp:
        fp.write('\n'.join(lines) + '\n')
    print(f'wrote {out}')


if __name__ == '__main__':
    main()
