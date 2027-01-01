"""Run a WIZARDS.EXE function (main image or overlay) under Unicorn 16-bit
emulation and print the register/memory result.

The overlay file is placed at linear 0 so that, for a module whose CS base in
the disassembly's flat space is `mod_base`, the emulated CS is
(mod_base - image_size) / 16 and every CS-relative reference matches the
listing.  The data segment is mapped at `ds_seg` (default 0xC000, above the overlay) with a fresh
64 KB page; `setup` fills it before the call.
"""
import struct
from pathlib import Path

from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE
from unicorn.x86_const import *

# WIZARDS.EXE geometry by default (MAGIC.EXE: HDR=0x2800, IMG=0x2efe0).
HDR = 0x2a00
IMG = 0x37f80


def load(exe):
    data = Path(exe).read_bytes()
    main = data[HDR:HDR + IMG]
    overlay = data[HDR + IMG:]
    return main, overlay


RET_CS = 0xF000
RET_IP = 0x0100


def run(main, overlay, entry, args, setup=None, ds_seg=0xC000, mod_base=None,
        max_insn=200000, ss_seg=0xD000, sp=0xff00):
    """entry: flat address in the disassembly space (e.g. 0x67be2).
    mod_base: module CS base in flat space (None -> entry is in the main
    image and CS/DS share the flat main-image segment layout)."""
    uc = Uc(UC_ARCH_X86, UC_MODE_16)
    uc.mem_map(0, 0x100000)
    uc.mem_write(0, overlay if mod_base is not None else main)
    uc.mem_write(ds_seg * 16, b'\0' * 0x10000)
    uc.mem_write(ss_seg * 16, b'\0' * 0x10000)
    uc.mem_write(RET_CS * 16 + RET_IP, b'\xf4')  # hlt sentinel
    if mod_base is None:
        cs = 0
        ip = entry
    else:
        cs = (mod_base - IMG) >> 4
        ip = entry - mod_base
    uc.reg_write(UC_X86_REG_CS, cs)
    uc.reg_write(UC_X86_REG_IP, ip)
    uc.reg_write(UC_X86_REG_DS, ds_seg)
    uc.reg_write(UC_X86_REG_ES, ds_seg)
    uc.reg_write(UC_X86_REG_SS, ss_seg)
    if setup:
        setup(uc, ds_seg)
    # push args (right to left), then the far return address on top
    q = lambda v: struct.pack('<H', v & 0xffff)
    mem = lambda a, b: uc.mem_write(a, b)
    for a in reversed(args):
        sp -= 2; mem(ss_seg * 16 + sp, q(a))
    sp -= 2; mem(ss_seg * 16 + sp, q(RET_CS))
    sp -= 2; mem(ss_seg * 16 + sp, q(RET_IP))
    uc.reg_write(UC_X86_REG_SP, sp)
    uc.emu_start(cs * 16 + ip, RET_CS * 16 + RET_IP, count=max_insn)
    regs = {n: uc.reg_read(getattr(__import__('unicorn.x86_const', fromlist=[n]),
                                  'UC_X86_REG_' + n))
            for n in ('AX', 'BX', 'CX', 'DX', 'SI', 'DI', 'BP')}
    return uc, regs


def rd16(uc, seg, off):
    return struct.unpack('<H', uc.mem_read(seg * 16 + off, 2))[0]


def rd8(uc, seg, off):
    return uc.mem_read(seg * 16 + off, 1)[0]


def wr16(uc, seg, off, v):
    uc.mem_write(seg * 16 + off, struct.pack('<H', v & 0xffff))


def wr8(uc, seg, off, v):
    uc.mem_write(seg * 16 + off, bytes([v & 0xff]))
