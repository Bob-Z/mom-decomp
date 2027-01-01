#!/usr/bin/env python3
"""Resolve every patched far-call segment in the Borland overlay modules.

Model (from the VROOMM loader, OVERLAY.LIB):

  * The MZ part of the EXE ends at file offset  mz_end = (cp-1)*512 + cblp.
  * The load image is file [cparhdr*16, mz_end); rel = file - cparhdr*16.
  * At mz_end sits the 16-byte FBOV header:

        char[4] magic;  u32 ovrsize;  u32 stofs;  i32 nsegs;

    `stofs` is the file offset of the _SEGTABLE_ (8-byte entries
    { u16 seg, u16 maxoff, u16 flags, u16 minoff }).
  * Overlay file base is mz_end + 16.  Each overlay module (SEGTABLE entry
    with flags & 2 and maxoff != 0) starts with a bosh_t at seg*16 in the
    load image:

        0x00 code[2] (CD 3F)  0x02 saveret   0x04 fileofs (u32)
        0x08 codesz           0x0A fixupsz   0x0C jmpcnt
        0x0E link             0x10 bufseg    0x12 retrycnt
        0x14 next             0x16 ems_page  0x18 ems_ofs  0x1A user[6]
        botrp_t dispatch[jmpcnt] at +0x20 ({ CD 3F, u16 ofs, u8 pad })

    Module code is at file ovl_file_base + fileofs; after it come fixupsz
    bytes of u16 site offsets.  The word at a site is
    (SEGTABLE index << 3) | flags; the loader writes segtable[idx].seg over
    it, and with flag 1 (function reference) rewrites the following offset
    word to the botrp entry offset (0x20 + 5*index).

The project's overlay listing names OVR_x = file offset  mz_end + header +
0x29F0 + x  (a mzparse quirk: its image_size includes the header); this tool
translates to those names for display.

Usage:
    tools/ovl_fixups.py                     # summary per module
    tools/ovl_fixups.py --func OVR_68A4E    # fixups of one function's module
    tools/ovl_fixups.py --site 0x1234 --module 126
"""
import argparse
import os
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mzparse import MZImage

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def load_entries(path):
    entries = []
    for line in open(path):
        parts = line.split()
        if len(parts) == 2:
            entries.append((int(parts[1], 16), parts[0]))
    return sorted(entries)


def resolve(addr, entries):
    lo, hi = 0, len(entries) - 1
    while lo <= hi:
        mid = (lo + hi) // 2
        start, name = entries[mid]
        if addr < start:
            hi = mid - 1
        elif mid + 1 < len(entries) and addr >= entries[mid + 1][0]:
            lo = mid + 1
        else:
            return name
    return None


class Overlay:
    def __init__(self, exe):
        img = MZImage(exe)
        self.img = img
        self.raw = img.raw
        self.hdr = img.header_size
        self.mz_end = (img.cpblp - 1) * 512 + img.cblp
        self.mem = self.raw[self.hdr:self.mz_end]
        self.ovl_base = self.mz_end + 16
        # OVR name offset used by the project listing: OVR_x is file
        # header_size + image_size + x (the listing base is image_size and
        # listing addresses are file - header_size).
        self.ovr_name_base = self.hdr + self.img.image_size
        hdr = self.raw[self.mz_end:self.mz_end + 16]
        assert hdr[:4] == b'FBOV', hdr[:4]
        self.ovrsize = int.from_bytes(hdr[4:8], 'little')
        self.stofs = int.from_bytes(hdr[8:12], 'little')
        self.nsegs = int.from_bytes(hdr[12:16], 'little', signed=True)
        self.segs = []
        for i in range(self.nsegs):
            e = self.raw[self.stofs + 8 * i:self.stofs + 8 * i + 8]
            self.segs.append({
                'seg': int.from_bytes(e[0:2], 'little'),
                'maxoff': int.from_bytes(e[2:4], 'little'),
                'flags': int.from_bytes(e[4:6], 'little'),
                'minoff': int.from_bytes(e[6:8], 'little'),
            })
        self.modules = []
        for idx, s in enumerate(self.segs):
            if not (s['flags'] & 2) or not s['maxoff']:
                continue
            p = s['seg'] * 16
            if p + 0x20 > len(self.mem):
                continue
            h = self.mem[p:p + 0x20]
            m = {
                'idx': idx, 'seg': s['seg'],
                'fileofs': int.from_bytes(h[4:8], 'little'),
                'codesz': int.from_bytes(h[8:10], 'little'),
                'fixupsz': int.from_bytes(h[0xA:0xC], 'little'),
                'jmpcnt': int.from_bytes(h[0xC:0xE], 'little'),
                'botrp': [],
            }
            for j in range(m['jmpcnt']):
                r = self.mem[p + 0x20 + 5 * j:p + 0x20 + 5 * j + 5]
                if len(r) < 5:
                    break
                m['botrp'].append(int.from_bytes(r[1:3], 'little'))
            self.modules.append(m)
        self.modules.sort(key=lambda m: m['fileofs'])
        self.by_seg = {m['seg']: m for m in self.modules}
        stem = os.path.splitext(os.path.basename(str(img.path)))[0].upper()
        self.stem = stem
        self.main_entries = load_entries(os.path.join(ROOT, 'out', stem + '.symbols.txt'))
        ovl_entries = load_entries(os.path.join(ROOT, 'out', stem + '.overlay.symbols.txt'))
        self.ovl_entries = sorted((a - self.ovr_name_base, n) for a, n in ovl_entries)

    def ovr_of_file(self, p):
        return p - self.ovr_name_base

    def file_of_ovr(self, x):
        return x + self.ovr_name_base

    def module_of_fileofs(self, fo):
        best = None
        for m in self.modules:
            if m['fileofs'] <= fo:
                best = m
            else:
                break
        return best

    def name_for_rel(self, rel):
        """Name of the function containing a rel address (main or overlay)."""
        if rel < len(self.mem):
            return resolve(rel, self.main_entries) or f'FUNC_{rel:05X}'
        # try every module's segment extent
        for m in self.modules:
            s = self.segs[m['idx']]
            if s['seg'] * 16 <= rel < s['seg'] * 16 + s['maxoff']:
                x = self.ovr_of_file(self.ovl_base + m['fileofs'] + (rel - s['seg'] * 16))
                return resolve(x, self.ovl_entries) or f'OVR_{x:05X}'
        return f'@{rel:05X}'

    def name_for_ovr(self, x):
        return resolve(x, self.ovl_entries) or f'OVR_{x:05X}'

    def resolve_far(self, fx):
        """Final target name of a fixup site, or None if it hits a stub or an
        interior (both are unsafe without the loader's stub mapping)."""
        if fx['kind'] == 'funref':
            m2 = self.by_seg.get(fx['seg'])
            if m2 is None:
                return None
            for j, o in enumerate(m2['botrp']):
                if o == fx['off']:
                    x = m2['fileofs'] + o - (self.ovr_name_base - self.ovl_base)
                    return dict(self.ovl_entries).get(x)
            return None
        flat = fx['seg'] * 16 + fx['off']
        if flat < len(self.mem):
            if self.mem[flat:flat + 2] == b'\xcd\x3f':
                return None      # overlay stub, target not statically known
            return dict(self.main_entries).get(flat)
        for m in self.modules:
            s = self.segs[m['idx']]
            if s['seg'] * 16 <= flat < s['seg'] * 16 + s['maxoff']:
                x = m['fileofs'] + (flat - s['seg'] * 16) - \
                    (self.ovr_name_base - self.ovl_base)
                return dict(self.ovl_entries).get(x)
        return None

    def fixups(self, m):
        base = self.ovl_base + m['fileofs']
        code = self.raw[base:base + m['codesz']]
        tab = self.raw[base + m['codesz']:base + m['codesz'] + m['fixupsz']]
        out = []
        for i in range(0, len(tab) - 1, 2):
            bx = int.from_bytes(tab[i:i + 2], 'little')
            if bx + 4 > len(code):
                continue
            di = int.from_bytes(code[bx:bx + 2], 'little')
            flags = di & 3
            segidx = di >> 3
            if segidx >= len(self.segs):
                continue
            seg = self.segs[segidx]['seg']
            kind = 'data'
            if bx >= 1 and (code[bx - 1] & 0xF8) == 0xB8:
                kind = 'ptr'
            if bx >= 3 and code[bx - 3] == 0x9A:
                kind = 'lcall'
            if bx >= 3 and code[bx - 3] == 0xEA:
                kind = 'ljmp'
            if flags & 1:
                kind = 'funref'
            if kind in ('lcall', 'ljmp'):
                off = int.from_bytes(code[bx - 2:bx], 'little')
            else:
                off = int.from_bytes(code[bx + 2:bx + 4], 'little')
            if kind == 'funref':
                m2 = self.by_seg.get(seg)
                j = None
                if m2 is not None:
                    for k, o in enumerate(m2['botrp']):
                        if o == off:
                            j = k
                            break
                if j is None:
                    tgt = f'?botrp({seg:04x}:{off:04x})'
                else:
                    x = self.ovr_of_file(self.ovl_base + m2['fileofs'] + off)
                    tgt = resolve(x, self.ovl_entries) or f'OVR_{x:05X}'
            else:
                tgt = self.name_for_rel(seg * 16 + off)
            out.append({
                'site_file': base + bx, 'site_ovr': self.ovr_of_file(base + bx),
                'site_cs': bx, 'segidx': segidx, 'flags': flags,
                'seg': seg, 'off': off, 'kind': kind, 'target': tgt,
            })
        return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('exe', nargs='?', default='WIZARDS.EXE')
    ap.add_argument('--func')
    ap.add_argument('--module', type=int)
    ap.add_argument('--summary', action='store_true')
    args = ap.parse_args()
    exe = args.exe
    if not os.path.isabs(exe) and not os.path.exists(exe):
        exe = os.path.join(os.path.dirname(ROOT), exe)
    ov = Overlay(exe)
    print(f'mz_end=0x{ov.mz_end:x} ovl_base=0x{ov.ovl_base:x} '
          f'name_base=0x{ov.ovr_name_base:x} segs={ov.nsegs} modules={len(ov.modules)}')
    if args.func:
        x = int(args.func.split('_')[1], 16)
        fo = ov.file_of_ovr(x) - ov.ovl_base
        m = ov.module_of_fileofs(fo)
        print(f'{args.func}: file 0x{ov.file_of_ovr(x):x} fileofs-space 0x{fo:x} '
              f'-> module [{m["idx"]}] seg 0x{m["seg"]:x} fileofs 0x{m["fileofs"]:x} '
              f'cs_off 0x{fo - m["fileofs"]:x}')
        for f in ov.fixups(m):
            print(f'  site {f["site_ovr"]:>7} (cs:0x{f["site_cs"]:04x}) '
                  f'{f["kind"]:6s} segidx={f["segidx"]:3d} -> {f["target"]}')
        return
    mods = ov.modules if args.module is None else [m for m in ov.modules if m['idx'] == args.module]
    for m in mods:
        fx = ov.fixups(m)
        kinds = {}
        for f in fx:
            kinds[f['kind']] = kinds.get(f['kind'], 0) + 1
        print(f'[{m["idx"]:3d}] seg=0x{m["seg"]:04x} fileofs=0x{m["fileofs"]:05x} '
              f'codesz=0x{m["codesz"]:x} fixupsz=0x{m["fixupsz"]:x} jmpcnt={m["jmpcnt"]} '
              f'fixups={len(fx)} {kinds}')


if __name__ == '__main__':
    main()
