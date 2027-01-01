#!/usr/bin/env python3
"""Differential test: reconstructed C function vs original 16-bit machine code.

Both sides start from the same 'loaded overlay' 1 MB memory image produced by
ovl_mem.LoadedOverlay (main image + requested module + patched fixups).  The
original runs under Unicorn with DS=ES=0x26AA, SS=0xE000; the C reconstruction
runs in a generated native driver with mom_image preloaded from the same
bytes and mom_ds_base=0x26AA0.  The resulting memory images and return value
are compared.

Usage:
  tools/cdiff.py OVR_AFC80 --args '0,0,0x8000,0x8002,2;0,0,0x8000,0x8002,1'
  tools/cdiff.py OVR_98E53 --random 5 --nargs 9 --setup 'def setup(m): ...'
"""
import argparse
import glob
import os
import re
import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from ovl_mem import LoadedOverlay, DS_BASE, SS_SEG, RET_CS, RET_IP

from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE
from unicorn.x86_const import *

ROOT = Path(__file__).resolve().parent.parent.parent
SRC = ROOT / 'decomp' / 'src'
TMP = Path('/tmp/opencode/cdiff')
TMP.mkdir(parents=True, exist_ok=True)


def prototype(name):
    wname = ('WOVR_' + name.split('_')[1]) if name.startswith('OVR_') else \
            ('WFUNC_' + name.split('_')[1]) if name.startswith('FUNC_') else name
    for path in [SRC / 'mom.h'] + sorted(SRC.glob('*.c')):
        text = path.read_text(errors='ignore')
        m = re.search(rf'^\s*((?:void|u8|u16|u32|s16|int))\s+({re.escape(wname)}|{re.escape(name)})\s*\(([^)]*)\)\s*[;{{]',
                      text, re.M)
        if m:
            ret, cname, params = m.groups()
            nargs = 0 if params.strip() in ('', 'void') else len(params.split(','))
            return ret, nargs, cname
    raise SystemExit(f'prototype for {name}/{wname} not found')


def build_driver(cname, ret, nargs):
    args_decl = ', '.join(f'u16 a{i}' for i in range(nargs))
    args_call = ', '.join(f'(u16)strtoul(argv[{i+3}], 0, 0)' for i in range(nargs))
    c = f'''#include <stdio.h>
#include <stdlib.h>
#include "mom.h"
int main(int argc, char **argv) {{
    FILE *f;
    unsigned i;
    if (argc < 3 + {nargs}) return 2;
    mom_select_context(WIZ_IMAGE_SIZE, WIZ_DS_BASE);
    f = fopen(argv[1], "rb");
    if (!f) return 3;
    if (fread(mom_image, 1, MOM_IMAGE_MAX, f) != MOM_IMAGE_MAX) return 4;
    fclose(f);
    {'printf("%u\\n", (unsigned)' if ret != 'void' else ''}{cname}({args_call}){')' if ret != 'void' else ''};
    f = fopen(argv[2], "wb");
    if (!f) return 5;
    fwrite(mom_image, 1, MOM_IMAGE_MAX, f);
    fclose(f);
    return 0;
}}
'''
    cpath = TMP / f'{cname}_drv.c'
    cpath.write_text(c)
    cmd = ['gcc', '-std=c99', '-O0', '-I', str(SRC), '-o', str(TMP / 'driver'),
           str(cpath)] + sorted(str(p) for p in SRC.glob('*.o'))
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode:
        print(r.stderr, file=sys.stderr)
        raise SystemExit('driver build failed')
    return TMP / 'driver'


def run_unicorn(cs, ip, args, mem):
    uc = Uc(UC_ARCH_X86, UC_MODE_16)
    uc.mem_map(0, 0x100000)
    uc.mem_write(0, bytes(mem))
    uc.mem_write(RET_CS * 16 + RET_IP, b'\xf4')
    uc.reg_write(UC_X86_REG_CS, cs)
    uc.reg_write(UC_X86_REG_IP, ip)
    uc.reg_write(UC_X86_REG_DS, DS_BASE >> 4)
    uc.reg_write(UC_X86_REG_ES, DS_BASE >> 4)
    uc.reg_write(UC_X86_REG_SS, SS_SEG)
    sp = 0xff00
    q = lambda v: struct.pack('<H', v & 0xffff)
    for a in reversed(args):
        sp -= 2
        uc.mem_write(SS_SEG * 16 + sp, q(a))
    sp -= 2; uc.mem_write(SS_SEG * 16 + sp, q(RET_CS))
    sp -= 2; uc.mem_write(SS_SEG * 16 + sp, q(RET_IP))
    uc.reg_write(UC_X86_REG_SP, sp)
    last = [[]]
    def trace(uc_, addr, size, _):
        last[0].append(addr)
        if len(last[0]) > 30:
            last[0].pop(0)
    uc.hook_add(UC_HOOK_CODE, trace)
    try:
        uc.emu_start(cs * 16 + ip, RET_CS * 16 + RET_IP, count=2000000)
    except Exception as e:
        a = last[0][-1] if last[0] else 0
        print(f'UNICORN ERROR {e} last=0x{a:x} cs={uc.reg_read(UC_X86_REG_CS):04x} '
              f'ip={uc.reg_read(UC_X86_REG_IP):04x} bytes={bytes(uc.mem_read(a, 16)).hex()}',
              file=sys.stderr)
        print('trace: ' + ' '.join(f'{x:x}' for x in last[0]), file=sys.stderr)
        raise
    regs = {n: uc.reg_read(getattr(__import__('unicorn.x86_const', fromlist=[n]),
                                   'UC_X86_REG_' + n))
            for n in ('AX', 'DX', 'BX', 'CX', 'SI', 'DI')}
    out = bytes(uc.mem_read(0, 0x100000))
    return out, regs


def diff_ranges(a, b):
    """Return (count, first_diff_addr) excluding stack and HLT sentinel."""
    n = 0
    first = None
    # iterate over differing bytes efficiently
    for addr in range(0, 0x100000):
        if SS_SEG * 16 <= addr < (SS_SEG + 0x1000) * 16:
            continue
        if addr == RET_CS * 16 + RET_IP:
            continue
        if a[addr] != b[addr]:
            n += 1
            if first is None:
                first = addr
    return n, first


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('function')
    ap.add_argument('--args', default='', help='semicolon-separated arg vectors')
    ap.add_argument('--random', type=int, default=0)
    ap.add_argument('--nargs', type=int, default=0)
    ap.add_argument('--seed', type=int, default=1)
    ap.add_argument('--setup', default='', help='python file defining setup(mem)')
    ap.add_argument('--ignore-ds', action='store_true')
    args = ap.parse_args()

    name = args.function
    ret, nargs, cname = prototype(name)
    if args.nargs:
        nargs = args.nargs
    driver = build_driver(cname, ret, nargs)
    lo = LoadedOverlay()
    cs, ip = lo.entry_of(name)
    base = bytearray(lo.mem)
    setup_fn = None
    if args.setup:
        ns = {}
        exec(Path(args.setup).read_text(), ns)
        setup_fn = ns.get('setup')
    cases = []
    if args.args:
        for vec in args.args.split(';'):
            cases.append([int(x, 0) for x in vec.split(',') if x])
    if args.random:
        import random
        rnd = random.Random(args.seed)
        for _ in range(args.random):
            cases.append([rnd.randrange(0x10000) for _ in range(nargs)])

    ok = True
    for idx, vec in enumerate(cases):
        mem = bytearray(base)
        if setup_fn:
            setup_fn(mem)
        uc_out, regs = run_unicorn(cs, ip, vec, mem)
        init_path = TMP / 'init.bin'
        out_path = TMP / 'c_out.bin'
        init_path.write_bytes(bytes(mem))
        cmd = [str(driver), str(init_path), str(out_path)] + [str(x) for x in vec]
        r = subprocess.run(cmd, capture_output=True, text=True)
        if r.returncode:
            print(f'case {idx}: C driver failed rc={r.returncode} {r.stderr}', file=sys.stderr)
            ok = False
            continue
        c_ret = int(r.stdout.strip()) if ret != 'void' and r.stdout.strip() else None
        if c_ret is not None and (c_ret & 0xffff) != regs['AX']:
            print(f'case {idx} args={vec} RET MISMATCH orig={regs["AX"]:04x} c={c_ret:04x}')
            ok = False
        c_out = out_path.read_bytes()
        ndiff, first = diff_ranges(uc_out, c_out)
        status = 'OK' if ndiff == 0 else 'DIFF'
        extra = '' if first is None else (f' first=0x{first:x} '
                                          f'orig={uc_out[first]:02x} c={c_out[first]:02x}')
        print(f'case {idx} args={vec} AX={regs["AX"]:04x} DX={regs["DX"]:04x} '
              f'diff={ndiff}{status}{extra}')
        if ndiff:
            ok = False
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
