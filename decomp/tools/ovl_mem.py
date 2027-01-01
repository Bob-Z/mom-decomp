#!/usr/bin/env python3
"""Build a linear 1 MB 'loaded overlay' memory image for WIZARDS.EXE.

The SEGTABLE segment words of different Borland overlay modules overlap in the
flat rel address space (they are loaded one at a time into the same EMS window
region), so all modules cannot be placed at seg*16 simultaneously.  Instead:

  * 0 .. len(main image) holds the MZ load image (main program + data)
  * each overlay module requested is loaded once at a distinct scratch segment
    (starting at 0x4000) and its fixup sites are patched in that loaded copy:
      - lcall/ljmp -> direct far call to the resolved target (main flat address
        encoded as seg:off, or the loaded segment of another module)
      - ptr/data   -> segment word set to the resolved segment

This lets original machine code and the C reconstruction run against the
exact same memory image for differential verification.
"""
import os
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from ovl_fixups import Overlay

ROOT = Path(__file__).resolve().parent.parent.parent
EXE = ROOT / 'WIZARDS.EXE'
MEM_SIZE = 0x100000
DS_BASE = 0x26AA0
SS_SEG = 0xE000       # stack segment, above all loaded modules
RET_CS = 0xF000
RET_IP = 0x0100


class LoadedOverlay:
    def __init__(self, exe=None):
        self.ov = Overlay(str(exe or EXE))
        self.mem = bytearray(MEM_SIZE)
        self.mem[:len(self.ov.mem)] = self.ov.mem
        self.loaded = {}          # module idx -> loaded seg
        self.next_seg = 0x6000
        self.fix_by_site = {}
        for m in self.ov.modules:
            for f in self.ov.fixups(m):
                self.fix_by_site[(m['idx'], f['site_cs'])] = f

    def module_of_ovr(self, name):
        hexpart = name.split('_')[-1]
        addr = int(hexpart, 16)
        fo = self.ov.file_of_ovr(addr)
        fspace = fo - self.ov.ovl_base
        return self.ov.module_of_fileofs(fspace), fspace

    def load(self, m):
        """Load module m at a distinct scratch segment and return that seg."""
        if m['idx'] in self.loaded:
            return self.loaded[m['idx']]
        base = self.ov.ovl_base + m['fileofs']
        n = min(m['codesz'], len(self.ov.raw) - base)
        seg = self.next_seg
        self.next_seg += (n + 0x1f) // 0x10 + 1
        assert self.next_seg * 16 < SS_SEG * 16, 'out of scratch segments'
        self.loaded[m['idx']] = seg
        self.mem[seg * 16:seg * 16 + n] = self.ov.raw[base:base + n]
        # patch fixups of this module
        for f in self.ov.fixups(m):
            rel = seg * 16 + f['site_cs']
            tname = f['target']
            if tname is None:
                continue
            kind, _, hx = tname.partition('_')
            try:
                val = int(hx, 16)
            except ValueError:
                continue
            if kind == 'FUNC':
                tseg, toff = val >> 4, val & 0xf
            elif kind == 'OVR':
                try:
                    m2, fsp2 = self.module_of_ovr(tname)
                except Exception:
                    continue
                s2 = self.load(m2)
                tseg, toff = s2, fsp2 - m2['fileofs']
            else:
                continue
            if f['kind'] in ('lcall', 'ljmp'):
                if rel - 3 >= seg * 16 and self.mem[rel - 3] == 0x9a:
                    self.mem[rel - 3:rel + 2] = b'\x9a' + struct.pack('<HH', toff, tseg)
            elif f['kind'] == 'ptr':
                struct.pack_into('<H', self.mem, rel, tseg)
                if not (f['flags'] & 1):
                    struct.pack_into('<H', self.mem, rel + 2, toff)
            elif f['kind'] == 'data':
                struct.pack_into('<H', self.mem, rel, tseg)
        return seg

    def entry_of(self, name):
        """Return (cs, ip) for a FUNC_/OVR_ name in the loaded image."""
        name = name.upper()
        if name.startswith(('FUNC_', 'OVR_')):
            pass
        elif name.startswith('WOVR_'):
            name = 'OVR_' + name.split('_')[-1]
        elif name.startswith('WFUNC_'):
            name = 'FUNC_' + name.split('_')[-1]
        else:
            raise ValueError(name)
        hexpart = name.split('_')[1]
        addr = int(hexpart, 16)
        if name.startswith('FUNC_'):
            return (addr >> 4, addr & 0xf)
        m, fspace = self.module_of_ovr(name)
        seg = self.load(m)
        return (seg, fspace - m['fileofs'])


def main():
    lo = LoadedOverlay()
    print(f'loaded main={len(lo.ov.mem)} modules={len(lo.ov.modules)} '
          f'fixups={len(lo.fix_by_site)}')
    for name in sys.argv[1:]:
        cs, ip = lo.entry_of(name)
        print(f'{name}: CS=0x{cs:04x} IP=0x{ip:04x} linear=0x{cs*16+ip:x} '
              f'first={lo.mem[cs*16+ip:cs*16+ip+8].hex()}')


if __name__ == '__main__':
    main()
