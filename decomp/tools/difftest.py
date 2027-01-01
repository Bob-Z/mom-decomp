#!/usr/bin/env python3
"""Differential-test one reconstructed overlay function against the original
16-bit code under Unicorn.

Usage: difftest.py OVR_45642 --args 1,7,0x10 [--repeat N] [--seed S]

The function's instruction bytes are taken from the overlay disassembly
listing.  The main image is mapped at segment 0 (so `lcall 0, off` reaches
the original main-image helpers), the overlay code is copied to CS 0x8000 at
IP 0, DS is 0x9000 preloaded with the WIZARDS data segment contents, and SS
is 0xA000.  Arguments are pushed right to left.
"""
import argparse
import random
import re
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from emu16 import load, rd16, rd8, wr16, wr8

from unicorn import Uc, UC_ARCH_X86, UC_MODE_16
from unicorn.x86_const import *

HDR = 0x2a00
IMG = 0x37f80
DS_BASE = 0x26aa0
ROOT = Path(__file__).resolve().parent.parent.parent
MAIN = ROOT / 'WIZARDS.EXE'
LISTING = Path(__file__).resolve().parent.parent / 'out' / 'WIZARDS.overlay.disasm.txt'

CS = 0x8000
DS = 0x9000
SS = 0xa000
RET_CS = 0xf000
RET_IP = 0x0100


def func_bytes(name):
    lines = LISTING.read_text(errors='ignore').splitlines()
    on = False
    out = bytearray()
    start = None
    for line in lines:
        m = re.match(r'((?:FUNC|OVR)_[0-9A-F]+):', line)
        if m:
            if on:
                break
            on = m.group(1) == name
            continue
        if not on:
            continue
        m = re.match(r'\s+([0-9a-f]+):\s+((?:[0-9a-f]{2} ?)+)', line)
        if m:
            if start is None:
                start = int(m.group(1), 16)
            out += bytes.fromhex(m.group(2))
    if start is None:
        raise SystemExit(f'{name} not found')
    return start, bytes(out)


def run(name, args, setup=None, max_insn=200000):
    main, overlay = load(str(MAIN))
    start, code = func_bytes(name)
    uc = Uc(UC_ARCH_X86, UC_MODE_16)
    uc.mem_map(0, 0x100000)
    uc.mem_write(0, main)
    uc.mem_write(CS * 16, code.ljust(0x10000, b'\x90'))
    dsdata = bytearray(0x10000)
    n = min(0x10000, len(main) - DS_BASE)
    if n > 0:
        dsdata[:n] = main[DS_BASE:DS_BASE + n]
    if setup:
        setup(dsdata)
    uc.mem_write(DS * 16, bytes(dsdata))
    uc.mem_write(SS * 16, b'\0' * 0x10000)
    uc.mem_write(RET_CS * 16 + RET_IP, b'\xf4')
    uc.reg_write(UC_X86_REG_CS, CS)
    uc.reg_write(UC_X86_REG_IP, 0)
    uc.reg_write(UC_X86_REG_DS, DS)
    uc.reg_write(UC_X86_REG_ES, DS)
    uc.reg_write(UC_X86_REG_SS, SS)
    sp = 0xff00
    q = lambda v: struct.pack('<H', v & 0xffff)
    for a in reversed(args):
        sp -= 2
        uc.mem_write(SS * 16 + sp, q(a))
    sp -= 2
    uc.mem_write(SS * 16 + sp, q(RET_CS))
    sp -= 2
    uc.mem_write(SS * 16 + sp, q(RET_IP))
    uc.reg_write(UC_X86_REG_SP, sp)
    uc.emu_start(CS * 16, RET_CS * 16 + RET_IP, count=max_insn)
    return {
        'AX': uc.reg_read(UC_X86_REG_AX),
        'DX': uc.reg_read(UC_X86_REG_DX),
        'DS': bytes(uc.mem_read(DS * 16, 0x10000)),
    }


def parse_args(s):
    return [int(x, 0) for x in s.split(',') if x]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('function')
    ap.add_argument('--args', default='')
    ap.add_argument('--repeat', type=int, default=1)
    ap.add_argument('--argmax', type=lambda x: int(x, 0), default=0xffff)
    ap.add_argument('--seed', type=int, default=1)
    ap.add_argument('--show', default='')
    a = ap.parse_args()
    rnd = random.Random(a.seed)
    for i in range(a.repeat):
        if i == 0 and a.args:
            args = parse_args(a.args)
        else:
            args = [rnd.randrange(a.argmax + 1) for _ in range(
                len(parse_args(a.args)) if a.args else 2)]
        r = run(a.function, args)
        extra = ''
        for off in parse_args(a.show):
            extra += f' [{off:x}]={rd16_safe(r["DS"], off):x}'
        print(f'args={",".join(f"{x:x}" for x in args)} AX={r["AX"]:x} DX={r["DX"]:x}{extra}')


def rd16_safe(buf, off):
    return struct.unpack('<H', buf[off:off + 2])[0]


if __name__ == '__main__':
    main()
