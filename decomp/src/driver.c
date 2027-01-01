/* 0x1F2xx / 0x1FCxx - resident driver-interface accessors.
 *
 * The 0x1F4xx-0x1FCxx code talks to a resident driver through a descriptor:
 *
 *   CS:0xe62  far pointer to the current descriptor structure
 *   CS:0xe58  small word table (set to 3 by the 0x1FC11 reset path)
 *   CS:0xe5e  flag word (cleared by 0x1FC03)
 *
 * The descriptor's first byte is a type tag; type 4 carries a word value at
 * +4.  These getters are the small leaf routines of that interface.
 */
#include "mom.h"

/* 0x1f281 - first byte of the descriptor (the type tag), zero-extended. */
u16 FUNC_1F281(void)
{
    u16 off = cs_rd16(0xe62), seg = cs_rd16(0xe64);
    return mom_rd8(((unsigned)seg << 4) + off);
}

/* 0x1f290 - the word at descriptor +4 when the type tag is 4, else 0xffff. */
u16 FUNC_1F290(void)
{
    u16 off = cs_rd16(0xe62), seg = cs_rd16(0xe64);
    unsigned p = ((unsigned)seg << 4) + off;
    if (mom_rd8(p) != 4) return 0xffff;
    return mom_rd16(p + 4);
}

/* 0x1f7aa - constant predicate: always returns 1. */
u16 FUNC_1F7AA(void)
{
    return 1;
}

/* 0x1f9d5 - word from the CS:0xe58 table indexed by the stack argument. */
u16 FUNC_1F9D5(u16 index)
{
    return cs_rd16((u16)(0xe58 + 2 * index));
}

/* 0x1f1cc - uninstall the resident timer when it is installed. */
void FUNC_1F1CC(void)
{
    if ((cs_rd16(0xe2a) & 8) == 0) return;
    if (cs_rd16(2) == 0) return;
    if (cs_rd16(0xe7a) == 0) return;
    FUNC_1E8BC();
    cs_wr16(0xe7a, 0);
}

/* 0x1f2a7 - ticks-per-unit helper: 1000000 / (256 - low byte of x). */
u16 FUNC_1F2A7(u16 x)
{
    return (u16)FUNC_1E93F(0x4240, 0xf, (u16)(0x100 - (x & 0xff)), 0);
}

/* 0x1f457 - driver table state: 0 when the first table word is clear,
 * 1 when only the second is, else 0xffff with CS:0xe5e armed to 3. */
u16 FUNC_1F457(void)
{
    if (cs_rd16(0xe58) == 0) return 0;
    if (cs_rd16(0xe5a) == 0) return 1;
    cs_wr16(0xe5e, 3);
    return 0xffff;
}

/* 0x1f628 - store the far buffer pointer and its length in the CS globals
 * and hand them to the EMS flush. */
void FUNC_1F628(u16 off, u16 seg, u16 len_lo, u16 len_hi)
{
    cs_wr16(0xe6c, off);
    cs_wr16(0xe6e, seg);
    cs_wr16(0xe70, len_lo);
    cs_wr16(0xe72, len_hi);
    FUNC_1F653();
}

/* 0x1f653 - flush up to 0x8000 pending bytes through the EMS window.
 * The chunk is clamped to the remaining length, the source far pointer is
 * paragraph-normalized and advanced by the chunk, the remaining length is
 * reduced, the timer is uninstalled (0x1F1CC) and the window remap is
 * requested with INT 66h AX=0x688 (0x68b when CS:0xe2a bit 1 is set)
 * against the parameter block at CS:0xe2c. */
void FUNC_1F653(void)
{
    u16 size = 0x8000;
    u16 off, seg;
    u32 p;

    if (cs_rd16(0xe72) == 0 && cs_rd16(0xe70) <= 0x8000)
        size = cs_rd16(0xe70);
    cs_wr16(0xe30, size);
    cs_wr16(0xe32, 0xe76);
    cs_wr16(0xe34, 0);                 /* CS modelled as segment 0 */
    off = cs_rd16(0xe6c);
    seg = cs_rd16(0xe6e);
    seg = (u16)(seg + (off >> 4));     /* paragraph-normalize */
    off &= 0xf;
    cs_wr16(0xe2c, off);
    cs_wr16(0xe2e, seg);
    p = ((u32)seg << 4) + off + size;
    cs_wr16(0xe6c, (u16)(p & 0xf));
    cs_wr16(0xe6e, (u16)(p >> 4));
    {
        u32 rem = (((u32)cs_rd16(0xe72) << 16) | cs_rd16(0xe70)) - size;
        cs_wr16(0xe70, (u16)rem);
        cs_wr16(0xe72, (u16)(rem >> 16));
    }
    FUNC_1F1CC();
    bios_int66_shim((cs_rd16(0xe2a) & 2) ? 0x068b : 0x0688, 0, 0);
    bios_int66_si = 0xe2c;
}

/* 0x1f47e - interpret the descriptor record stream:
 *   type 0/4: arm CS:0xe5e = 3 and stop
 *   type 1:   flush a length-bearing record (length - 2, payload at +6)
 *   type 2:   flush a plain record (payload at +4)
 *   type 6:   remember the repeat count at +4 and the resume pointer
 *   type 7:   rewind to the resume pointer while the count allows
 *   other:    skip the record (advance via 0x1F402). */
void FUNC_1F47E(void)
{
    for (;;) {
        u16 type = FUNC_1F281();
        u16 off, seg;
        if (type == 1) {
            off = cs_rd16(0xe62); seg = cs_rd16(0xe64);
            cs_wr16(0xe36, FUNC_1F2A7(mom_rd16(((unsigned)seg << 4) + off + 4)));
            FUNC_1F395(0x105f, 0);
            {
                unsigned base = ((unsigned)seg << 4) + off;
                u16 len = mom_rd16(base + 1);
                u16 hi  = mom_rd8(base + 3);
                u32 p;
                if (len < 2) hi = (u16)(hi - 1);   /* sbb dx, 0 */
                len = (u16)(len - 2);
                p = ((u32)seg << 4) + off + 6;
                FUNC_1F628((u16)(p & 0xf), (u16)(p >> 4), len, hi);
            }
            return;
        }
        if (type == 2) {
            off = cs_rd16(0xe62); seg = cs_rd16(0xe64);
            FUNC_1F395(0x105f, 0);
            {
                u16 len = mom_rd16(((unsigned)seg << 4) + off + 1);
                u16 hi  = mom_rd8(((unsigned)seg << 4) + off + 3);
                u32 p = ((u32)seg << 4) + off + 4;
                FUNC_1F628((u16)(p & 0xf), (u16)(p >> 4), len, hi);
            }
            return;
        }
        if (type == 6) {
            off = cs_rd16(0xe62); seg = cs_rd16(0xe64);
            cs_wr16(0xe6a, mom_rd16(((unsigned)seg << 4) + off + 4));
            FUNC_1F402();
            cs_wr16(0xe66, cs_rd16(0xe62));
            cs_wr16(0xe68, cs_rd16(0xe64));
            continue;
        }
        if (type == 7) {
            if (cs_rd16(0xe6a) == 0) { FUNC_1F402(); continue; }
            cs_wr16(0xe62, cs_rd16(0xe66));
            cs_wr16(0xe64, cs_rd16(0xe68));
            if (cs_rd16(0xe6a) != 0xffff) cs_wr16(0xe6a, (u16)(cs_rd16(0xe6a) - 1));
            continue;
        }
        if (type == 0 || type == 4) {
            cs_wr16(0xe5e, 3);
            return;
        }
        FUNC_1F402();
    }
}

/* 0x1f2e2 - map a far buffer of len bytes into the EMS window in
 * 0x8000-byte chunks.  The parameter block at CS:0xe38 holds the buffer far
 * pointer, the chunk size, the callback pointer CS:0xe76 and the first
 * argument; each chunk is requested with INT 66h AX=0x68a.  Only active when
 * CS:0xe2a bit 1 is set. */
void FUNC_1F2E2(u16 a6, u16 ptr_off, u16 ptr_seg, u16 len_lo, u16 len_hi)
{
    if ((cs_rd16(0xe2a) & 2) == 0) return;
    cs_wr16(0xe3e, 0xe76);
    cs_wr16(0xe40, 0);
    cs_wr16(0xe42, a6);
    cs_wr16(0xe38, ptr_off);
    cs_wr16(0xe3a, ptr_seg);
    for (;;) {
        if (len_hi != 0 || len_lo > 0x8000) {
            u32 p;
            cs_wr16(0xe3c, 0x8000);
            bios_int66_shim(0x068a, 0, 0);
            bios_int66_si = 0xe38;
            p = ((u32)cs_rd16(0xe3a) << 4) + cs_rd16(0xe38) + 0x8000;
            cs_wr16(0xe38, (u16)(p & 0xf));
            cs_wr16(0xe3a, (u16)(p >> 4));
            if (len_lo < 0x8000) len_hi--;      /* sbb */
            len_lo = (u16)(len_lo - 0x8000);
            continue;
        }
        if (len_lo == 0) return;
        cs_wr16(0xe3c, len_lo);
        bios_int66_shim(0x068a, 0, 0);
        bios_int66_si = 0xe38;
        return;
    }
}

/* 0x1f5d5 - make record `index` current: mark its table word 2, remember the
 * index, convert its 0xe54 field, request INT 66h AX=0x107e and flush the
 * 0xe44/0xe48 pointer with the 0xe4c/0xe50 length. */
void FUNC_1F5D5(u16 index)
{
    u16 si = (u16)(index << 1);
    cs_wr16((u16)(si + 0xe58), 2);
    cs_wr16(0xe60, si);
    cs_wr16(0xe36, FUNC_1F2A7(cs_rd16((u16)(si + 0xe54))));
    FUNC_1F395(0x107e, 0);
    FUNC_1F628(cs_rd16((u16)(si + 0xe44)), cs_rd16((u16)(si + 0xe48)),
               cs_rd16((u16)(si + 0xe4c)), cs_rd16((u16)(si + 0xe50)));
}

/* 0x1fbbb - step the record stream when the driver is idle. */
void FUNC_1FBBB(void)
{
    if (cs_rd16(0xe5c) != 0) {
        u16 ax;
        if (cs_rd16(0xe5e) == 2) return;
        ax = FUNC_1F457();
        if (ax == 0xffff) return;
        cs_wr16(0xe5e, 2);
        FUNC_1F5D5(ax);
    } else {
        if (cs_rd16(0xe5e) != 0) return;
        cs_wr16(0xe5e, 2);
        FUNC_1F47E();
    }
}

/* 0x1f72a - initialize the driver on first use and copy its name field
 * (max 0x4e bytes) from descriptor +0xc into CS:0xdcc.  Returns the far
 * pointer CS:0xdb4 (DX:AX in the original). */
u32 FUNC_1F72A(void)
{
    if (cs_rd16(0xe24) == 0) {
        cs_wr16(0xe1e, cs_rd16(0xe28));
        cs_wr16(0xe1c, (u16)(cs_rd16(0xe26) + 0x100));
        driver_entry_call(cs_rd16(0xe1e), cs_rd16(0xe1c));
        cs_wr16(0xe2a, bios_int66_call_shim(0x068c, 0, 0));
        cs_wr16(0xdc8, (cs_rd16(0xe2a) & 8) ? 0 : 0xffff);
        cs_wr16(0xe24, 1);
    }
    {
        u16 off = cs_rd16(0xe26), seg = cs_rd16(0xe28);
        unsigned p = ((unsigned)seg << 4) + off;
        u16 si = 0, cx;
        for (cx = 0x4e; cx != 0; --cx, ++p) {
            u8 al = mom_rd8(p + 0xc);
            if (al < 0x20) break;
            cs_wr8((u16)(0xdcc + si), al);
            si++;
        }
        cs_wr8((u16)(0xdcc + si), 0);
        cs_wr8((u16)(0xdcd + si), 0);
        cs_wr16(0xdbe, 0);            /* DX = CS, modelled as 0 */
    }
    return 0xdb4;                     /* DX:AX = CS:0xdb4 */
}

/* 0x1f81d - driver shutdown: reset the tables, call entry +0x103 and
 * release the registered slot. */
void FUNC_1F81D(void)
{
    FUNC_1FC03();
    cs_wr16(0xe1e, cs_rd16(0xe28));
    cs_wr16(0xe1c, (u16)(cs_rd16(0xe26) + 0x103));
    driver_entry_call(cs_rd16(0xe1e), cs_rd16(0xe1c));
    FUNC_1EB9A(cs_rd16(0xe78));
}

/* 0x1fb7e - map the structure at off:seg into the EMS window: the ticks
 * helper converts field +2, then 0x1F2E2 is called with the pointer at +4,
 * the segment at +6 and the 32-bit length at +8/+0xa. */
void FUNC_1FB7E(u16 off, u16 seg)
{
    unsigned base = ((unsigned)seg << 4) + off;
    u16 ticks = FUNC_1F2A7(mom_rd16(base + 2));
    FUNC_1F2E2(ticks, mom_rd16(base + 4), mom_rd16(base + 6),
               mom_rd16(base + 8), mom_rd16(base + 0xa));
}

/* 0x1fc47 - current value of the CS:0xe5e flag word. */
u16 FUNC_1FC47(void)
{
    return cs_rd16(0xe5e);
}


/* 0x1fc03 - reset the driver tables: INT 66h calls 0x68e/0x68f, the
 * CS:0xe58/0xe5a words set to 3 and the resident timer installed.
 * (0x1FC03 -> 0x1FC11 -> 0x1FC1B is one routine; the stack argument is
 * padding from the trampoline and never read.) */
void FUNC_1FC03(void)
{
    FUNC_1F395(0, 0);                /* INT 66h AX=0x68e */
    bios_int66_shim(0x068f, 0, 0);   /* mov ax,0x68f; int 66h */
    cs_wr16(0xe58, 3);
    cs_wr16(0xe5a, 3);
    FUNC_1F203();
}

/* 0x1f7e5 - driver stream startup: initialize the driver (0x1F72A) and
 * reset the stream state (CS:0xe6a/e5e = 0, e5c = 1, e58/e5a = 3). */
void FUNC_1F7E5(void)
{
    (void)FUNC_1F72A();
    cs_wr16(0xe6a, 0);
    cs_wr16(0xe5e, 0);
    cs_wr16(0xe5c, 1);
    cs_wr16(0xe58, 3);
    cs_wr16(0xe5a, 3);
}

/* 0x1fc1b - the body shared by the 0x1FC03/0x1FC11/0x1FC1B entry
 * points: INT 66h AX=0x68e (through 0x1F395) and AX=0x68f, the
 * CS:0xe58/0xe5a table words set to 3, then the resident timer
 * install check. */
void FUNC_1FC1B(void)
{
    FUNC_1F395(0, 0);
    bios_int66_shim(0x068f, 0, 0);
    cs_wr16(0xe58, 3);
    cs_wr16(0xe5a, 3);
    FUNC_1F203();
}

/* 0x1fc11 - alternate entry into the shared reset body (0x1FC1B): the
 * trampoline prefix only discards its patched return word and a padding
 * argument, so the observable effect is exactly that body. */
void FUNC_1FC11(void)
{
    FUNC_1FC1B();
}

/* 0x1f985 - alternate entry into the record fill below: it always resets
 * the driver table (0x1FC03) and marks it initialized (CS:0xe5c = 1)
 * before copying the structure fields.  Entering 0x1F976 with the table
 * already initialized is the same observable effect. */
void FUNC_1F985(u16 index, u16 src_off, u16 src_seg)
{
    FUNC_1FC03();
    cs_wr16(0xe5c, 1);
    FUNC_1F976(index, src_off, src_seg);
}

/* 0x1f976 - fill the driver record table at index from the structure at
 * src (fields +2, +4 (far), +8, +0xa), initializing the driver first. */
void FUNC_1F976(u16 index, u16 src_off, u16 src_seg)
{
    u16 di;
    unsigned p;
    if (cs_rd16(0xe5c) == 0) {
        FUNC_1FC03();
        cs_wr16(0xe5c, 1);
    }
    di = (u16)(index << 1);
    p = ((unsigned)src_seg << 4) + src_off;
    cs_wr16((u16)(di + 0xe54), mom_rd16(p + 2));
    cs_wr16((u16)(di + 0xe44), mom_rd16(p + 4));
    cs_wr16((u16)(di + 0xe48), mom_rd16(p + 6));
    cs_wr16((u16)(di + 0xe4c), mom_rd16(p + 8));
    cs_wr16((u16)(di + 0xe50), mom_rd16(p + 0xa));
    cs_wr16((u16)(di + 0xe58), 0);
}

/* 0x1f402 - advance the descriptor pointer at CS:0xe62 by one record:
 * 4 + length, where the length is ax (low word at +1) plus the byte at +3
 * as its high part.  The 20-bit result is renormalized to seg:off. */
void FUNC_1F402(void)
{
    u16 off = cs_rd16(0xe62), seg = cs_rd16(0xe64);
    unsigned base = ((unsigned)seg << 4) + off;
    u16 len = mom_rd16(base + 1);
    u8 high = mom_rd8(base + 3);
    u32 p = ((u32)seg << 4) + (u32)off + 4u + len + ((u32)high << 16);
    cs_wr16(0xe62, (u16)(p & 0xf));
    cs_wr16(0xe64, (u16)(p >> 4));
}

/* 0x1f9ea - point the descriptor at ptr + [ptr+0x14] and walk records
 * (FUNC_1F402 advances) until the type tag is 0 or the word at +4 equals
 * target.  A target of 0xffff skips the walk.  CS:0xe5e is 3 while
 * walking and cleared afterwards - except on the type-0 exit. */
void FUNC_1F9EA(u16 ptr_off, u16 ptr_seg, u16 target)
{
    u32 p;
    FUNC_1FC03();
    cs_wr16(0xe5c, 0);
    cs_wr16(0xe5e, 3);
    p = ((u32)ptr_seg << 4) + ptr_off +
        mom_rd16(((unsigned)ptr_seg << 4) + ptr_off + 0x14);
    cs_wr16(0xe62, (u16)(p & 0xf));
    cs_wr16(0xe64, (u16)(p >> 4));
    if (target != 0xffff) {
        for (;;) {
            u16 val;
            if (FUNC_1F281() == 0) return;
            val = FUNC_1F290();
            FUNC_1F402();
            if (val == target) break;
        }
    }
    cs_wr16(0xe5e, 0);
}

/* 0x1fc56 - find a 6-byte header record whose second byte is match1 and
 * first byte match2 in the file at DS:0xa5de, then read the resource it
 * points at.  The record's words +2/+4 are the seek offset; at that point
 * a size word is read and stored through DS:0xa8de/0xa8e0, followed by
 * size-2 payload bytes.  Returns the far pointer (DX:AX).  The handle
 * argument is only passed on as a dead fifth argument by the original. */
u32 FUNC_1FC56(u16 handle, u16 match1, u16 match2)
{
    if (handle == 0) return 0;
    (void)dos_lseek_a5de(0, 0, 0);
    for (;;) {
        (void)FUNC_060F4(0xa8c2, 0, 6, 1);
        if (mom_rd8(NEAR_ADDR(0xa8c3)) == 0xff) return 0;
        if ((s16)(s8)mom_rd8(NEAR_ADDR(0xa8c3)) != (s16)match1) continue;
        if ((s16)(s8)mom_rd8(NEAR_ADDR(0xa8c2)) != (s16)match2) continue;
        (void)dos_lseek_a5de(NRD16(0xa8c4), NRD16(0xa8c6), 0);
        (void)FUNC_060F4(0xa8a6, 0, 2, 1);
        {
            u16 dst_off = NRD16(0xa8de), dst_seg = NRD16(0xa8e0);
            mom_wr16(((unsigned)dst_seg << 4) + dst_off, NRD16(0xa8a6));
            (void)FUNC_060F4((u16)(dst_off + 2), dst_seg,
                             (u16)(NRD16(0xa8a6) - 2), 1);
        }
        return ((u32)NRD16(0xa8e0) << 16) | NRD16(0xa8de);
    }
}

/* 0x1f9f4 - descriptor walk from a structure: reset the driver, point the
 * descriptor at ptr + [ptr+0x14] (normalized to seg:off) and, unless the
 * target is 0xffff, follow records (0x1F402) until the word at +4 matches.
 * A type-0 record exits with CS:0xe5e still armed at 3. */
void FUNC_1F9F4(u16 src_off, u16 src_seg, u16 target)
{
    u32 p = ((u32)src_seg << 4) + src_off;
    FUNC_1FC03();
    cs_wr16(0xe5c, 0);
    cs_wr16(0xe5e, 3);
    p += mom_rd16((unsigned)p + 0x14);
    cs_wr16(0xe62, (u16)(p & 0xf));
    cs_wr16(0xe64, (u16)(p >> 4));
    if (target != 0xffff) {
        for (;;) {
            u16 v;
            if (FUNC_1F281() == 0) return;
            v = FUNC_1F290();
            FUNC_1F402();
            if (v == target) break;
        }
    }
    cs_wr16(0xe5e, 0);
}
