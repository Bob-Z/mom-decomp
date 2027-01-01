#!/usr/bin/env python3
"""MZ (DOS MZ) loader/parser for the Master of Magic decompilation project.

We deliberately keep all addresses in a *relative linear* space:

    rel = segment * 16 + offset

where `segment` is the value stored in the executable (the value the DOS
loader would add the load segment to).  This makes the whole load image a
single flat byte array, which is ideal for automated analysis.  A pointer to
a function at rel address 0x3209 is, at run time, (load_seg + 0x320):0009.
"""

from __future__ import annotations

import dataclasses
import struct
from pathlib import Path


@dataclasses.dataclass(frozen=True)
class FarRef:
    """A call/jmp far reference recovered from a relocation entry."""

    patch: int          # relocation patch location (relative linear)
    target: int         # far target (relative linear)
    target_seg: int
    target_off: int
    kind: str           # "call", "jmp", "ptr", "unknown"
    opcode: int | None


class MZImage:
    """Parsed MZ executable, with relocations applied analytically."""

    def __init__(self, path: str | Path):
        self.path = Path(path)
        self.raw = self.path.read_bytes()
        fields = struct.unpack_from("<14H", self.raw, 0)
        (
            self.magic,
            self.cblp,
            self.cpblp,
            self.crlc,
            self.cparhdr,
            self.minalloc,
            self.maxalloc,
            self.ss,
            self.sp,
            self.csum,
            self.ip,
            self.cs,
            self.lfarlc,
            self.ovno,
        ) = fields
        if self.magic != 0x5A4D:
            raise ValueError(f"{path}: not an MZ executable ({self.magic:#x})")

        self.header_size = self.cparhdr * 16
        self.image_size = (self.cpblp - 1) * 512 + self.cblp
        self.image = bytearray(self.raw[self.header_size : self.header_size + self.image_size])
        # Some packers/exes have a smaller actual image than declared; trim.
        self.image_size = len(self.image)
        self.overlay_size = len(self.raw) - self.header_size - self.image_size
        self.entry = self.cs * 16 + self.ip
        self.stack = self.ss * 16 + self.sp

        self.relocs: list[tuple[int, int]] = []  # (offset, segment) of patch site
        for i in range(self.crlc):
            off, seg = struct.unpack_from("<HH", self.raw, self.lfarlc + 4 * i)
            self.relocs.append((off, seg))
        self.relocs.sort(key=lambda p: p[1] * 16 + p[0])
        self.reloc_sites = {self.linear(seg, off) for off, seg in self.relocs}

    def linear(self, seg: int, off: int) -> int:
        return seg * 16 + off

    def u8(self, addr: int) -> int:
        return self.image[addr]

    def u16(self, addr: int) -> int:
        return struct.unpack_from("<H", self.image, addr)[0]

    def bytes_at(self, addr: int, n: int) -> bytes:
        return bytes(self.image[addr : addr + n])

    def in_image(self, addr: int) -> bool:
        return 0 <= addr < self.image_size

    # ------------------------------------------------------------------
    # Far-reference recovery
    # ------------------------------------------------------------------
    def far_refs(self) -> list[FarRef]:
        """Recover far call/jmp targets from relocation entries.

        For `9A offlo offhi seglo seghi` (CALL FAR ptr16:16) and
        `EA ...` (JMP FAR ptr16:16), the relocation patches the segment word.
        The target offset is the word immediately preceding it.
        """
        refs: list[FarRef] = []
        for off, seg in self.relocs:
            loc = self.linear(seg, off)
            if not self.in_image(loc + 1):
                continue
            stored_seg = self.u16(loc)
            prev = loc - 3
            if prev >= 0 and self.u8(prev) in (0x9A, 0xEA):
                tgt_off = self.u16(prev + 1)
                tgt = self.linear(stored_seg, tgt_off)
                refs.append(
                    FarRef(
                        patch=loc,
                        target=tgt,
                        target_seg=stored_seg,
                        target_off=tgt_off,
                        kind="call" if self.u8(prev) == 0x9A else "jmp",
                        opcode=self.u8(prev),
                    )
                )
            else:
                # Generic far pointer in data, or `FF 1E/FF 16` indirection.
                tgt_off = self.u16(loc - 2) if loc >= 2 else 0
                tgt = self.linear(stored_seg, tgt_off)
                refs.append(
                    FarRef(
                        patch=loc,
                        target=tgt,
                        target_seg=stored_seg,
                        target_off=tgt_off,
                        kind="ptr",
                        opcode=None,
                    )
                )
        return refs

    def summary(self) -> str:
        lines = [
            f"file:            {self.path.name}",
            f"file size:       {len(self.raw):#x} ({len(self.raw)} bytes)",
            f"header:          {self.header_size:#x} ({self.cparhdr} paragraphs)",
            f"load image:      {self.image_size:#x} ({self.image_size} bytes)",
            f"overlay/append:  {self.overlay_size:#x} ({self.overlay_size} bytes)",
            f"entry CS:IP:     {self.cs:#x}:{self.ip:#x} -> rel {self.entry:#x}",
            f"stack SS:SP:     {self.ss:#x}:{self.sp:#x} -> rel {self.stack:#x}",
            f"relocations:     {self.crlc} (table at {self.lfarlc:#x})",
            f"min/max alloc:   {self.minalloc:#x}/{self.maxalloc:#x} paragraphs",
            f"overlay number:  {self.ovno}",
        ]
        return "\n".join(lines)


if __name__ == "__main__":
    import sys

    for arg in sys.argv[1:]:
        img = MZImage(arg)
        print(img.summary())
        print()
