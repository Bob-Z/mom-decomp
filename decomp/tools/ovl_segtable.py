#!/usr/bin/env python3
"""Decode the Borland FBOV overlay header and _SEGTABLE_ of an EXE.

The appended overlay region starts with the 16-byte FBOV header:

    char[4] magic;   u32 ovrsize;   u32 exeinfo;   i32 segnum;

`exeinfo` is the file offset of the segment table; it has `segnum` 8-byte
entries { u16 seg, u16 maxoff, u16 flags, u16 minoff }.  A module is loaded at
relative segment `seg` and spans `minoff..maxoff` in it.

Usage: tools/ovl_segtable.py [EXE] [--map OVR_XXXXX]
"""
import argparse
import os
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mzparse import MZImage

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def parse(path):
    img = MZImage(path)
    raw = img.raw
    ovl_base = img.image_size
    hdr = raw[ovl_base:ovl_base + 16]
    assert hdr[:4] == b'FBOV', hdr[:4]
    ovrsize = int.from_bytes(hdr[4:8], 'little')
    exeinfo = int.from_bytes(hdr[8:12], 'little')
    segnum = int.from_bytes(hdr[12:16], 'little', signed=True)
    segs = []
    for i in range(segnum):
        e = raw[exeinfo + 8 * i: exeinfo + 8 * i + 8]
        seg = int.from_bytes(e[0:2], 'little')
        maxoff = int.from_bytes(e[2:4], 'little')
        flags = int.from_bytes(e[4:6], 'little')
        minoff = int.from_bytes(e[6:8], 'little')
        segs.append((seg, maxoff, flags, minoff))
    return img, ovl_base, ovrsize, exeinfo, segs


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('exe', nargs='?', default='WIZARDS.EXE')
    ap.add_argument('--map')
    ap.add_argument('--limit', type=int, default=40)
    args = ap.parse_args()

    path = args.exe
    if not os.path.isabs(path) and not os.path.exists(path):
        path = os.path.join(os.path.dirname(ROOT), path)
    img, ovl_base, ovrsize, exeinfo, segs = parse(path)
    print(f'{os.path.basename(path)}: ovl_base=0x{ovl_base:x} ovrsize=0x{ovrsize:x} '
          f'exeinfo=0x{exeinfo:x} segs={len(segs)}')
    for i, (seg, maxoff, flags, minoff) in enumerate(segs[:args.limit]):
        print(f'  [{i:3d}] seg=0x{seg:04x} min=0x{minoff:04x} max=0x{maxoff:04x} '
              f'flags=0x{flags:04x} flat=0x{seg * 16:x}-0x{seg * 16 + maxoff:x}')
    if args.map:
        off = int(args.map.split('_')[1], 16)
        flat = ovl_base + off
        for i, (seg, maxoff, flags, minoff) in enumerate(segs):
            if seg * 16 <= flat < seg * 16 + maxoff:
                print(f'{args.map}: ovl 0x{off:x} flat 0x{flat:x} -> module [{i}] '
                      f'seg 0x{seg:x} cs_off 0x{flat - seg * 16:x}')
                break


if __name__ == '__main__':
    main()
