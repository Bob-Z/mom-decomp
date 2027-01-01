/* Near/far memory primitives and packed bit-array accessors.
 *
 * Reconstructed from the 0xCD80 - 0xD198 cluster of MAGIC.EXE.  This is
 * Borland's memory-helper family (memcpy / memset / "memmin") plus the
 * row-delete helpers used by the UI's list widgets and the bit-array
 * accessors used for the option/flag tables.
 *
 * Calling model: these are far functions (retf), so the first argument is at
 * [bp+6].  Near pointers are DS-relative offsets.  Far variants take an
 * explicit segment; a segment argument of 0 means "use DS".
 */
#include "mom.h"

/* DS as a paragraph, the value the functions see at entry. */
#define DS_SEG ((u16)(DS_BASE >> 4))

/* ------------------------------------------------------------------ */
/* 0xCD80 - memcpy(dst, src, count) with near (DS) pointers.           */
/*   es=ds ; di=dst ; si=src ; cx=count ; rep movsb                    */
/* ------------------------------------------------------------------ */
void near_memcpy(u16 dst, u16 src, u16 count) {
    u16 i;
    if (count == 0) return;
    for (i = 0; i < count; ++i)
        mom_wr8(NEAR_ADDR((u16)(dst + i)), mom_rd8(NEAR_ADDR((u16)(src + i))));
}

/* ------------------------------------------------------------------ */
/* 0x2679 - memcpy with near pointers, word-wise with a byte tail.    */
/*   rep movsw (cx = count/2) ; if count odd, one movsb ; returns dst. */
/* ------------------------------------------------------------------ */
u16 FUNC_02679(u16 dst, u16 src, u16 count) {
    u16 i;
    for (i = 0; (u16)(i + 1) < count; i = (u16)(i + 2))
        mom_wr16(NEAR_ADDR((u16)(dst + i)), mom_rd16(NEAR_ADDR((u16)(src + i))));
    if (count & 1)
        mom_wr8(NEAR_ADDR((u16)(dst + count - 1)),
                mom_rd8(NEAR_ADDR((u16)(src + count - 1))));
    return dst;
}

/* ------------------------------------------------------------------ */
/* 0xCDA8 - bytewise "keep the smaller": for each byte                  */
/*   b = *src++ ; if (*dst >= b) *dst = b ; dst++                      */
/* ------------------------------------------------------------------ */
void near_mem_min(u16 dst, u16 src, u16 count) {
    u16 i;
    if (count == 0) return;
    for (i = 0; i < count; ++i) {
        u8 s = mom_rd8(NEAR_ADDR((u16)(src + i)));
        u8 d = mom_rd8(NEAR_ADDR((u16)(dst + i)));
        if (d >= s) mom_wr8(NEAR_ADDR((u16)(dst + i)), s);
    }
}

/* ------------------------------------------------------------------ */
/* 0xCDD9 - memset(dst, 0, count) with near pointers.                  */
/* ------------------------------------------------------------------ */
void near_memzero(u16 dst, u16 count) {
    u16 i;
    if (count == 0) return;
    for (i = 0; i < count; ++i) mom_wr8(NEAR_ADDR((u16)(dst + i)), 0);
}

/* ------------------------------------------------------------------ */
/* 0xCE00 - memset(dst, value, count) with near pointers.              */
/* ------------------------------------------------------------------ */
void near_memset(u16 dst, u16 count, u16 value) {
    u16 i;
    if (count == 0) return;
    for (i = 0; i < count; ++i)
        mom_wr8(NEAR_ADDR((u16)(dst + i)), (u8)value);
}

/* ------------------------------------------------------------------ */
/* 0xCE28 - delete one row from an array of fixed-size rows.           */
/*   index, base, elem, count.  Rows after `index` move down by `elem` */
/*   bytes and the last row is zeroed.                                 */
/* ------------------------------------------------------------------ */
void array_delete_row(u16 index, u16 base, u16 elem, u16 count) {
    s16 off = (s16)(u16)(elem * index);
    s16 len = (s16)(u16)((u16)(count - index - 1) * elem);
    u16 i;
    if (len < 0) return;
    if (len == 0) {
        /* ax = (count-1) ; mul elem ; + base ; zero elem bytes */
        u16 p = (u16)((u16)((u16)(count - 1) * elem) + base);
        for (i = 0; i < elem; ++i) mom_wr8(NEAR_ADDR((u16)(p + i)), 0);
        return;
    }
    {
        u16 di = (u16)((u16)off + base);
        u16 si = (u16)(di + elem);
        for (i = 0; i < (u16)len; ++i)
            mom_wr8(NEAR_ADDR((u16)(di + i)), mom_rd8(NEAR_ADDR((u16)(si + i))));
        for (i = 0; i < elem; ++i)
            mom_wr8(NEAR_ADDR((u16)(di + (u16)len + i)), 0);
    }
}

/* ------------------------------------------------------------------ */
/* 0xCE9E - same row shift but with a far segment; the last row is     */
/*   left as-is.  Returns early when index+1 >= count.                 */
/* ------------------------------------------------------------------ */
void array_shift_rows_far(u16 index, u16 base, u16 seg, u16 elem, u16 count) {
    unsigned lin;
    s16 off, len;
    u16 i;
    if (seg == 0) seg = DS_SEG;
    if ((u16)(index + 1) >= count) return;
    off = (s16)(u16)(elem * index);
    len = (s16)(u16)((u16)(count - index - 1) * elem);
    if (len == 0) return;
    lin = ((unsigned)seg << 4);
    {
        u16 di = (u16)((u16)off + base);
        u16 si = (u16)(di + elem);
        for (i = 0; i < (u16)len; ++i)
            mom_wr8(lin + (u16)(di + i), mom_rd8(lin + (u16)(si + i)));
    }
}

/* ------------------------------------------------------------------ */
/* 0xCEFF - far "keep the smaller" (see 0xCDA8), explicit segments.   */
/* ------------------------------------------------------------------ */
void far_mem_min(u16 dst, u16 dst_seg, u16 src, u16 src_seg, u16 count) {
    u16 i;
    if (count == 0) return;
    if (dst_seg == 0) dst_seg = DS_SEG;
    if (src_seg == 0) src_seg = DS_SEG;
    for (i = 0; i < count; ++i) {
        u8 s = mom_rd8(((unsigned)src_seg << 4) + (u16)(src + i));
        u8 d = mom_rd8(((unsigned)dst_seg << 4) + (u16)(dst + i));
        if (d >= s) mom_wr8(((unsigned)dst_seg << 4) + (u16)(dst + i), s);
    }
}

/* ------------------------------------------------------------------ */
/* 0xCF4E - far memset(dst, 0, count).                                 */
/* ------------------------------------------------------------------ */
void far_memzero(u16 dst, u16 seg, u16 count) {
    u16 i;
    if (count == 0) return;
    if (seg == 0) seg = DS_SEG;
    for (i = 0; i < count; ++i)
        mom_wr8(((unsigned)seg << 4) + (u16)(dst + i), 0);
}

/* ------------------------------------------------------------------ */
/* 0xCF85 - far memset(dst, value, count).                             */
/* ------------------------------------------------------------------ */
void far_memset(u16 dst, u16 seg, u16 count, u16 value) {
    u16 i;
    if (count == 0) return;
    if (seg == 0) seg = DS_SEG;
    for (i = 0; i < count; ++i)
        mom_wr8(((unsigned)seg << 4) + (u16)(dst + i), (u8)value);
}

/* ------------------------------------------------------------------ */
/* 0xCFBD - swap the words at two near pointers.                       */
/* ------------------------------------------------------------------ */
void swap_words(u16 a, u16 b) {
    u16 t = NRD16(a);
    NWR16(a, NRD16(b));
    NWR16(b, t);
}

/* ------------------------------------------------------------------ */
/* 0xCFDF - exchange `count` bytes between two near buffers.           */
/* ------------------------------------------------------------------ */
void swap_bytes(u16 a, u16 b, u16 count) {
    u16 i = 0;
    if (a == b) return;
    /* the original ends the loop with `loop`, so count==0 runs 64K times */
    do {
        u8 t = NRD8((u16)(b + i));
        NWR8((u16)(b + i), NRD8((u16)(a + i)));
        NWR8((u16)(a + i), t);
        i++;
    } while (i != count);
}

/* ------------------------------------------------------------------ */
/* 0xD012 - far memcpy; odd counts copy bytes, even counts copy words. */
/* ------------------------------------------------------------------ */
void far_memcpy(u16 dst, u16 dst_seg, u16 src, u16 src_seg, u16 count) {
    u16 i;
    if (count == 0) return;
    if (dst_seg == 0) dst_seg = DS_SEG;
    if (src_seg == 0) src_seg = DS_SEG;
    if (count & 1) {
        for (i = 0; i < count; ++i)
            mom_wr8(((unsigned)dst_seg << 4) + (u16)(dst + i),
                    mom_rd8(((unsigned)src_seg << 4) + (u16)(src + i)));
    } else {
        for (i = 0; i < (u16)(count >> 1); ++i)
            mom_wr16(((unsigned)dst_seg << 4) + (u16)(dst + i * 2),
                     mom_rd16(((unsigned)src_seg << 4) + (u16)(src + i * 2)));
    }
}

/* ------------------------------------------------------------------ */
/* 0xD080 / 0xD0AD / 0xD0DA - test/set/clear a bit in a far byte      */
/*   array using the DS:0x4322 mask table {1,2,4,8,0x10,0x20,0x40,0x80}.*/
/*   The byte index is computed with an arithmetic shift (sar).        */
/* ------------------------------------------------------------------ */
static u16 sar3(u16 v) {
    return (u16)((v >> 3) | ((v & 0x8000u) ? 0xe000u : 0));
}

u16 bitarray_test_far(u16 index, u16 ptr, u16 seg) {
    unsigned a = ((unsigned)seg << 4) + (u16)(ptr + sar3(index));
    u8 b = mom_rd8(a);
    u16 ax = (u16)(s16)(s8)b;                 /* cwde */
    u16 mask = NRD16((u16)(0x4322 + ((index & 7) << 1)));
    return (u16)((mask & ax) ? 1 : 0);
}

void bitarray_set_far(u16 index, u16 ptr, u16 seg) {
    unsigned a = ((unsigned)seg << 4) + (u16)(ptr + sar3(index));
    u8 mask = NRD8((u16)(0x4322 + ((index & 7) << 1)));
    mom_wr8(a, (u8)(mom_rd8(a) | mask));
}

void bitarray_clear_far(u16 index, u16 ptr, u16 seg) {
    unsigned a = ((unsigned)seg << 4) + (u16)(ptr + sar3(index));
    u8 mask = NRD8((u16)(0x4322 + ((index & 7) << 1)));
    mom_wr8(a, (u8)(mom_rd8(a) & (u8)(0xff - mask)));
}

/* ------------------------------------------------------------------ */
/* 0xD10D / 0xD144 / 0xD16E - test/set/toggle a bit in a near array.   */
/* ------------------------------------------------------------------ */
u16 bitarray_test(u16 index, u16 ptr) {
    unsigned addr = NEAR_ADDR((u16)(ptr + (u16)(index >> 3)));
    u8 al = mom_rd8(addr);
    u16 cx = (u16)(index & 7);
    while (cx) { al >>= 1; cx--; }
    return (u16)(al & 1);
}

static u8 bit_mask(u16 index) {
    u8 al = 1;
    u16 cx = (u16)(index & 7);
    while (cx) { al <<= 1; cx--; }
    return al;
}

void bitarray_set(u16 index, u16 ptr) {
    unsigned addr = NEAR_ADDR((u16)(ptr + (u16)(index >> 3)));
    mom_wr8(addr, (u8)(mom_rd8(addr) | bit_mask(index)));
}

void bitarray_toggle(u16 index, u16 ptr) {
    unsigned addr = NEAR_ADDR((u16)(ptr + (u16)(index >> 3)));
    mom_wr8(addr, (u8)(mom_rd8(addr) ^ bit_mask(index)));
}

/* ------------------------------------------------------------------ */
/* 0xD198 - store four words into DS:4332/4334/4336/4338.              */
/* ------------------------------------------------------------------ */
void set_4332_globals(u16 v4332, u16 v4334, u16 v4336, u16 v4338) {
    NWR16(0x4332, v4332);
    NWR16(0x4334, v4334);
    NWR16(0x4336, v4336);
    NWR16(0x4338, v4338);
}

/* 0x0615 - far memcpy with the count in CX and a retf-8 argument list:
 * word-wise copy of count/2 words then the odd byte. */
void FUNC_00615(u16 src_off, u16 src_seg, u16 dst_off, u16 dst_seg, u16 count) {
    unsigned s = ((unsigned)src_seg << 4) + src_off;
    unsigned d = ((unsigned)dst_seg << 4) + dst_off;
    u16 words = (u16)(count >> 1);
    u16 i;
    for (i = 0; i < words; ++i) mom_wr16(d + i * 2, mom_rd16(s + i * 2));
    if (count & 1) mom_wr8(d + words * 2, mom_rd8(s + words * 2));
}

/* 0x212d1 - walk the linked list at seg:bp (word 0 of each block is the
 * next block offset, bit 0 a flag; word +4 is a key): rewrite every key
 * equal to dx with ax and return the first matching block (0 when none).
 * The original addresses the list through BP, i.e. SS, so the segment is
 * modelled explicitly here. */
u16 FUNC_212D1(u16 seg, u16 bp, u16 ax, u16 dx, u16 cx) {
    u16 bx = 0;
    for (;;) {
        u16 size = mom_rd16(((unsigned)seg << 4) + bp);
        cx = (u16)(size >> 1);
        if (cx == 0) break;
        if ((size & 1) == 0 &&
            dx == mom_rd16(((unsigned)seg << 4) + bp + 4)) {
            mom_wr16(((unsigned)seg << 4) + bp + 4, ax);
            if (bx == 0) bx = bp;
        }
        bp = (u16)(cx << 1);
    }
    return bx;
}

/* 0x212c5 - run 0x212D1 and, when a block matched, exchange its word +2
 * with cx (cx receives the old value).  Returns cx. */
u16 FUNC_212C5(u16 seg, u16 bp, u16 ax, u16 dx, u16 cx) {
    u16 bx = FUNC_212D1(seg, bp, ax, dx, cx);
    if (bx != 0) {
        u16 old = mom_rd16(((unsigned)seg << 4) + bx + 2);
        mom_wr16(((unsigned)seg << 4) + bx + 2, cx);
        cx = old;
    }
    return cx;
}
