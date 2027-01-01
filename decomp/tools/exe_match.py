#!/usr/bin/env python3
"""Match functions between two Master of Magic executables.

Both MAGIC.EXE and WIZARDS.EXE are Borland C++ builds sharing the same
runtime library, so many functions are instruction-identical up to relocated
segments and branch distances.  Matching them lets a reconstruction of one
executable's function stand in for the other's (see src/wiz_recon.c).

The comparison is done on the annotated disassembly listings produced by
disasm.py.  Two functions match when

  * their instruction streams have the same mnemonics and operands, with
    branch/call targets and far-call operands normalized to a placeholder, and
  * the functions called at corresponding positions match recursively
    (bounded depth).

Usage:  tools/exe_match.py MAGIC.EXE WIZARDS.EXE [-o decomp/out]

Output: out/<A>-<B>.matches.txt, one `WNAME == ANAME insns=N` line per
matched function of the second executable.
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

FUNC_RE = re.compile(r'^(FUNC_[0-9A-F]+|OVR_[0-9A-F]+):\s*$')
INSN_RE = re.compile(r'^[ *]?([0-9a-f]{6}):\s+([0-9a-f]+)\s+(\S+)\s*(.*)$')
BRANCH_TARGET = re.compile(r'0x[0-9a-f]+')


def parse(path: Path) -> dict[int, list[tuple[str, str]]]:
    funcs: dict[int, list[tuple[str, str]]] = {}
    cur: int | None = None
    insns: list[tuple[str, str]] = []
    for line in path.read_text(errors='ignore').splitlines():
        m = FUNC_RE.match(line.strip())
        if m:
            if cur is not None:
                funcs[cur] = insns
            cur = int(m.group(1).split('_')[1], 16)
            insns = []
            continue
        if cur is None:
            continue
        m = INSN_RE.match(line)
        if m:
            insns.append((m.group(3), m.group(4).split(';')[0].strip()))
    if cur is not None:
        funcs[cur] = insns
    return funcs


def shape(insns: list[tuple[str, str]]) -> tuple[tuple[str, str], ...]:
    out = []
    for mnem, ops in insns:
        if (mnem in ('call', 'jmp') or mnem.startswith('j')) and BRANCH_TARGET.fullmatch(ops):
            ops = 'T'
        elif mnem in ('lcall', 'ljmp'):
            ops = 'FAR'
        out.append((mnem, ops))
    return tuple(out)


def call_targets(insns: list[tuple[str, str]]) -> list[int]:
    out = []
    for mnem, ops in insns:
        if mnem in ('call', 'jmp') and BRANCH_TARGET.fullmatch(ops):
            out.append(int(ops, 16))
    return out


class Matcher:
    def __init__(self, a: dict[int, list], b: dict[int, list]):
        self.a = a
        self.b = b
        self.a_shape = {k: shape(v) for k, v in a.items()}
        self.b_shape = {k: shape(v) for k, v in b.items()}
        self.by_shape: dict[tuple, list[int]] = {}
        for k, s in self.a_shape.items():
            self.by_shape.setdefault(s, []).append(k)
        self.memo: dict[tuple[int, int, int], bool] = {}

    def same(self, ba: int, bb: int, depth: int = 3) -> bool:
        """Shape equality plus recursive callee correspondence."""
        if self.b_shape.get(bb) != self.a_shape.get(ba):
            return False
        if depth <= 0:
            return True
        key = (ba, bb, depth)
        if key in self.memo:
            return self.memo[key]
        self.memo[key] = True            # assume while checking (cycles)
        ok = True
        ta = call_targets(self.a[ba])
        tb = call_targets(self.b[bb])
        if len(ta) != len(tb):
            ok = False
        else:
            for x, y in zip(ta, tb):
                if x in self.a and y in self.b:
                    if not self.same(x, y, depth - 1):
                        ok = False
                        break
                elif (x in self.a) != (y in self.b):
                    ok = False
                    break
        self.memo[key] = ok
        return ok

    def match(self, bb: int) -> int | None:
        cands = self.by_shape.get(self.b_shape[bb], [])
        good = [c for c in cands if self.same(c, bb)]
        if len(good) == 1:
            return good[0]
        if good:
            return good[0]              # ambiguous: report the first
        return None


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument('exe_a')
    ap.add_argument('exe_b')
    ap.add_argument('-o', '--outdir', default='decomp/out')
    args = ap.parse_args()

    root = Path(__file__).resolve().parent.parent
    outdir = Path(args.outdir)
    if not outdir.is_absolute():
        outdir = root.parent / outdir
    outdir.mkdir(parents=True, exist_ok=True)

    stem_a = Path(args.exe_a).stem.upper()
    stem_b = Path(args.exe_b).stem.upper()
    a = parse(outdir / f'{stem_a}.disasm.txt')
    b = parse(outdir / f'{stem_b}.disasm.txt')
    if not a or not b:
        sys.exit('missing disassembly artifacts; run run.py --all first')

    m = Matcher(a, b)
    lines = []
    matched = 0
    for bb in sorted(b):
        ba = m.match(bb)
        if ba is None:
            continue
        matched += 1
        n = len(b[bb])
        lines.append(f'FUNC_{bb:05X} == FUNC_{ba:05X}  insns={n}')

    out = outdir / f'{stem_a}-{stem_b}.matches.txt'
    out.write_text('\n'.join(lines) + '\n')
    print(f'{stem_b}: {matched}/{len(b)} functions match {stem_a}')
    print(f'wrote {out}')


if __name__ == '__main__':
    main()
