/* 0x1309C-0x132ED - bitmap/pixel-array helpers.
 *
 * These routines operate on a far "bitmap" record addressed by a segment:
 *   seg:[0]  width
 *   seg:[2]  height
 *   seg:[0x10 ..]  width*height pixels (one byte each)
 *
 * A far address seg:off is modelled as seg*16 + off in the flat image, the
 * same model used everywhere else in this reconstruction.
 */
#include "mom.h"

static unsigned far_addr(u16 seg, u16 off)
{
    return ((unsigned)seg << 4) + off;
}

#define BCSW(off) dispatch_cs[(off) / 2]

/* 0x13221 - zero `count` bytes at ES:DI (seg:off). */
void FUNC_13221(u16 off, u16 seg, u16 count)
{
    unsigned p = far_addr(seg, off);
    while (count--) mom_wr8(p++, 0);
}

/* 0x13129 - replace every occurrence of `old_b` with `new_b` in the
 * width*height pixel area of the bitmap at `seg`. */
void FUNC_13129(u16 seg, u8 old_b, u8 new_b)
{
    unsigned base = far_addr(seg, 0);
    u16 w = mom_rd16(base), h = mom_rd16(base + 2);
    unsigned n = (unsigned)w * h, p = base + 0x10, i;
    for (i = 0; i < n; ++i, ++p)
        if (mom_rd8(p) == old_b) mom_wr8(p, new_b);
}

/* 0x130E7 - horizontally mirror the width*height pixel area: column i is
 * swapped with column (width-1-i), each column being `height` bytes. */
void FUNC_130E7(u16 seg)
{
    unsigned base = far_addr(seg, 0);
    u16 w = mom_rd16(base), h = mom_rd16(base + 2);
    unsigned half = w >> 1, col, k;
    for (col = 0; col < half; ++col) {
        unsigned a = base + 0x10 + col * h;
        unsigned b = base + 0x10 + (w - 1 - col) * h;
        for (k = 0; k < h; ++k) {
            u8 va = mom_rd8(a + k), vb = mom_rd8(b + k);
            mom_wr8(a + k, vb);
            mom_wr8(b + k, va);
        }
    }
}

/* 0x1309C - for each of `rows` rows, copy `cols` source bytes to the
 * destination, skipping bytes that are zero, then advance both pointers by
 * their strides.  The row/column counts are kept in CS:0x251 / CS:0x24f just
 * as in the original. */
void FUNC_1309C(u16 dst_off, u16 dst_seg, u16 src_off, u16 src_seg,
                u16 dst_stride, u16 src_stride, u16 rows, u16 cols)
{
    unsigned d = far_addr(dst_seg, dst_off), s = far_addr(src_seg, src_off);
    BCSW(0x24f) = cols;
    BCSW(0x251) = rows;
    while (BCSW(0x251) != 0) {
        unsigned i, n = BCSW(0x24f);
        for (i = 0; i < n; ++i) {
            u8 c = mom_rd8(s + i);
            if (c != 0) mom_wr8(d + i, c);
        }
        d += dst_stride;
        s += src_stride;
        BCSW(0x251)--;
    }
}

/* 0x131D6 - companion to FUNC_1309C: copy only the zero bytes of each row
 * (writing zero), leaving non-zero destination bytes untouched. */
void FUNC_131D6(u16 dst_off, u16 dst_seg, u16 src_off, u16 src_seg,
                u16 dst_stride, u16 src_stride, u16 rows, u16 cols)
{
    unsigned d = far_addr(dst_seg, dst_off), s = far_addr(src_seg, src_off);
    BCSW(0x24f) = cols;
    BCSW(0x251) = rows;
    while (BCSW(0x251) != 0) {
        unsigned i, n = BCSW(0x24f);
        for (i = 0; i < n; ++i) {
            if (mom_rd8(s + i) == 0) mom_wr8(d + i, 0);
        }
        d += dst_stride;
        s += src_stride;
        BCSW(0x251)--;
    }
}

/* 0x13160 - build a 256-byte intensity palette for the colours actually
 * used by a bitmap.  First the 256-byte output buffer is filled with 0xff;
 * every non-zero pixel value marks its slot with 0.  Then each marked slot
 * is replaced by r + g + (b >> 1) from the 768-byte RGB table whose segment
 * is stored in DS:0xa7de (DS = DS_BASE = 0x21d1). */
void FUNC_13160(u16 src_seg, u16 out_off, u16 out_seg)
{
    unsigned base = far_addr(src_seg, 0);
    unsigned d = far_addr(out_seg, out_off);
    unsigned rgb_base = far_addr(mom_rd16(NEAR_ADDR(0xa7de)), 0);
    u16 w = mom_rd16(base), h = mom_rd16(base + 2);
    unsigned n = (unsigned)w * h, i;

    for (i = 0; i < 0x100; ++i) mom_wr8(d + i, 0xff);
    for (i = 0; i < n; ++i) {
        u8 v = mom_rd8(base + 0x10 + i);
        if (v != 0) mom_wr8(d + v, 0);
    }
    for (i = 0; i < 0x100; ++i, ++d, rgb_base += 3) {
        u8 v = mom_rd8(d);
        if (v == 0xff) continue;             /* unused slot: skip */
        mom_wr8(d, (u8)(mom_rd8(rgb_base) + mom_rd8(rgb_base + 1) +
                        (mom_rd8(rgb_base + 2) >> 1)));
    }
}

/* 0x13243 - in-place nearest-neighbour rescale of a bitmap by percentage
 * factors, walking the source forward with 8.8 fractional accumulators.
 * The fractional step is 0x6400/pct; the integer part advances the source,
 * the fraction is kept in CS:0x56d (X) and CS:0x24f-style locals (Y).  The
 * width/height in the bitmap header are replaced by the scaled values.
 * ES is modelled as the `seg` argument. */
void FUNC_13243(u16 seg, u16 pct_w, u16 pct_h)
{
    unsigned base = far_addr(seg, 0);
    u16 w = mom_rd16(base), h = mom_rd16(base + 2);
    u16 old_h = h, new_w, new_h, step_x, step_y;
    u16 si = 0x10, di = 0x10, rows, i;
    u16 acc_x = 0;

    if (pct_w == 0 || pct_h == 0) return;    /* the original would trap */
    new_w = (u16)(((u32)w * pct_w) / 100);
    mom_wr16(base, new_w);
    step_x = (u16)(0x6400u / pct_w);
    new_h = (u16)(((u32)h * pct_h) / 100);
    mom_wr16(base + 2, new_h);
    step_y = (u16)(0x6400u / pct_h);

    rows = new_w;
    do {
        u16 saved = si, acc_y = 0;
        i = new_h;
        do {
            mom_wr8(base + di, mom_rd8(base + si));
            di++;
            acc_y = (u16)(acc_y + step_y);
            si = (u16)(si + (acc_y >> 8));
            acc_y &= 0xff;
        } while (--i);
        si = saved;
        acc_x = (u16)(acc_x + step_x);
        si = (u16)(si + (u16)(old_h * (acc_x >> 8)));
        acc_x &= 0xff;
    } while (--rows);
}

/* 0x132ED - the backwards variant of FUNC_13243: starts from the last pixel
 * of the old and new areas and walks both backwards (used for enlargement,
 * where the destination is larger than the source). */
void FUNC_132ED(u16 seg, u16 pct_w, u16 pct_h)
{
    unsigned base = far_addr(seg, 0);
    u16 w = mom_rd16(base), h = mom_rd16(base + 2);
    u16 old_h = h, new_w, new_h, step_x, step_y;
    u16 si, di, rows, i;
    u16 acc_x = 0;

    si = (u16)((u32)w * h + 0xf);            /* last old pixel */
    if (pct_w == 0 || pct_h == 0) return;
    new_w = (u16)(((u32)w * pct_w) / 100);
    mom_wr16(base, new_w);
    step_x = (u16)(0x6400u / pct_w);
    new_h = (u16)(((u32)h * pct_h) / 100);
    mom_wr16(base + 2, new_h);
    step_y = (u16)(0x6400u / pct_h);
    di = (u16)((u32)new_w * new_h + 0xf);    /* last new pixel */

    rows = new_w;
    do {
        u16 saved = si, acc_y = 0;
        i = new_h;
        do {
            mom_wr8(base + di, mom_rd8(base + si));
            di--;
            acc_y = (u16)(acc_y + step_y);
            si = (u16)(si - (acc_y >> 8));
            acc_y &= 0xff;
        } while (--i);
        si = saved;
        acc_x = (u16)(acc_x + step_x);
        if (acc_x >> 8) si = (u16)(si - old_h);
        acc_x &= 0xff;
    } while (--rows);
}

/* 0x134B7 - threshold dither of a bitmap.
 *
 * Seeds CS:0x6e5 with FUNC_136B9(0x3e8).  For every row (width iterations)
 * it advances the seed with prng_step (0x8b69) and uses the high byte as the
 * start index into a 256-byte pattern table at CS:0x6e7, which is walked
 * cyclically for each of the `height` pixels in the row.  A pixel is cleared
 * to 0 when its table value is strictly greater than the threshold (only the
 * low byte of the threshold is compared).  The destination pointer runs
 * linearly over the w*h pixel area starting at +0x10. */
void FUNC_134B7(u16 seg, u16 threshold)
{
    unsigned base = far_addr(seg, 0);
    u16 w = mom_rd16(base), h = mom_rd16(base + 2);
    u16 di = 0x10, rows, i;
    u8 limit = (u8)threshold;

    BCSW(0x6e5) = FUNC_136B9(0x3e8);
    rows = w;
    do {
        u16 bx;
        BCSW(0x6e5) = prng_step(BCSW(0x6e5));
        bx = (u16)(BCSW(0x6e5) >> 8);           /* table start index */
        i = h;
        do {
            if (cs_rd8((u16)(0x6e7 + bx)) > limit) mom_wr8(base + di, 0);
            di++;
            bx = (u16)((bx + 1) & 0xff);
        } while (--i);
    } while (--rows);
}

/* 0x12cd8 - clone a bitmap header {w,h} into dst_seg, stamp the descriptor
 * words {0xDE0A, color, 0} at +4/+6/+8 and clear the (w*h+1)/2 destination
 * words at +0x10. */
void FUNC_12CD8(u16 src_seg, u16 dst_seg, u16 color) {
    unsigned src = far_addr(src_seg, 0);
    unsigned dst = far_addr(dst_seg, 0);
    u16 w = mom_rd16(src), h = mom_rd16(src + 2);
    u16 words = (u16)((((u32)w * h) + 1) >> 1);
    u16 i;
    mom_wr16(dst + 0, w);
    mom_wr16(dst + 2, h);
    mom_wr16(dst + 4, 0xde0a);
    mom_wr16(dst + 6, color);
    mom_wr16(dst + 8, 0);
    for (i = 0; i < words; ++i) mom_wr16(dst + 0x10 + 2 * i, 0);
}

/* 0x13527 - rebuild the 256-entry palette at [DS:0xa7f0] from the RGB table
 * at [DS:0xa7de] (weighted r + g/2 + ... >> 4, plus `tint`) and remap the
 * bitmap at `seg` through it (colour 0 is left untouched). */
void FUNC_13527(u16 seg, u16 tint) {
    unsigned palette = far_addr(mom_rd16(NEAR_ADDR(0xa7f0)), 0);
    unsigned rgb = far_addr(mom_rd16(NEAR_ADDR(0xa7de)), 0);
    unsigned si = 0, di = 0;
    u16 cx, i;
    for (cx = 0x100; cx != 0; --cx) {
        u16 bx = 0;
        u8 al = mom_rd8(rgb + si++); bx = (u16)(bx + al); al >>= 1; bx = (u16)(bx + al);
        al = mom_rd8(rgb + si++); bx = (u16)(bx + al); al >>= 1; bx = (u16)(bx + al);
        al = mom_rd8(rgb + si++); bx = (u16)(bx + al);
        bx >>= 4;
        bx = (u16)(bx + tint);
        mom_wr8(palette + di++, (u8)bx);
    }
    {
        unsigned bmp = far_addr(seg, 0);
        u16 w = mom_rd16(bmp), h = mom_rd16(bmp + 2);
        unsigned n = (unsigned)w * h, p = bmp + 0x10;
        for (i = 0; i < n; ++i, ++p) {
            u8 idx = mom_rd8(p);
            if (idx != 0) mom_wr8(p, mom_rd8(palette + idx));
        }
    }
}

/* 0x135a9 - same palette rebuild/remap with one extra halving and a
 * subtractive tint: value = (u8)tint - (weight >> 5). */
void FUNC_135A9(u16 seg, u16 tint) {
    unsigned palette = far_addr(mom_rd16(NEAR_ADDR(0xa7f0)), 0);
    unsigned rgb = far_addr(mom_rd16(NEAR_ADDR(0xa7de)), 0);
    unsigned si = 0, di = 0;
    u16 cx, i;
    for (cx = 0x100; cx != 0; --cx) {
        u16 bx = 0;
        u8 al = mom_rd8(rgb + si++); bx = (u16)(bx + al); al >>= 1; bx = (u16)(bx + al);
        al = mom_rd8(rgb + si++); bx = (u16)(bx + al); al >>= 1; bx = (u16)(bx + al);
        al = mom_rd8(rgb + si++); bx = (u16)(bx + al);
        bx >>= 5;
        mom_wr8(palette + di++, (u8)((u8)tint - (u8)bx));
    }
    {
        unsigned bmp = far_addr(seg, 0);
        u16 w = mom_rd16(bmp), h = mom_rd16(bmp + 2);
        unsigned n = (unsigned)w * h, p = bmp + 0x10;
        for (i = 0; i < n; ++i, ++p) {
            u8 idx = mom_rd8(p);
            if (idx != 0) mom_wr8(p, mom_rd8(palette + idx));
        }
    }
}

/* 0x1362f - byte-for-byte second copy of 0x135a9. */
void FUNC_1362F(u16 seg, u16 tint) {
    FUNC_135A9(seg, tint);
}

/* 0xf47d - add the low byte of `delta` to every pixel of the rectangle
 * (x0..x1, y0..y1) in the bitmap at `seg`.  The original computes the
 * start as y0*h + 0x10 - h + width + x0 and then adds (h - width) & 0xff,
 * which is transcribed literally. */
void FUNC_0F47D(u16 y0, u16 x0, u16 y1, u16 x1, u16 seg, u16 delta) {
    unsigned base = far_addr(seg, 0);
    u16 w = mom_rd16(base), h = mom_rd16(base + 2);
    u16 width = (u16)(x1 - x0 + 1);
    u16 start = (u16)(y0 * h + 0x10 - h + width + x0);
    u16 skip = (u16)(h - width);
    u16 rows = (u16)(y1 - y0 + 1);
    u16 si = (u16)(start + (skip & 0xff));
    u16 di = si;
    u8 add = (u8)delta;
    u16 row;
    (void)w;
    for (row = 0; row < rows; ++row) {
        u16 n = width;
        while (n--) {
            u8 v = mom_rd8(base + si++);
            mom_wr8(base + di++, (u8)(v + add));
        }
    }
}

/* 0xf51b - replace `oldc` with `newc` in the rectangle (x0..x1, y0..y1)
 * of the bitmap at `seg`, using the same row geometry as 0xf47d. */
void FUNC_0F51B(u16 y0, u16 x0, u16 y1, u16 x1, u16 seg, u16 oldc, u16 newc) {
    unsigned base = far_addr(seg, 0);
    u16 h = mom_rd16(base + 2);
    u16 width = (u16)(x1 - x0 + 1);
    u16 start = (u16)(y0 * h + 0x10 - h + width + x0);
    u16 skip = (u16)(h - width);
    u16 rows = (u16)(y1 - y0 + 1);
    u16 si = (u16)(start + (skip & 0xff));
    u16 di = si;
    u8 oldb = (u8)oldc, newb = (u8)newc;
    u16 row;
    for (row = 0; row < rows; ++row) {
        u16 n = width;
        while (n--) {
            u8 v = mom_rd8(base + si++);
            if (v == oldb) mom_wr8(base + di, newb);
            ++di;
        }
    }
}

/* 0x12d1c - RLE sprite decompressor: expand the byte stream at
 * src_seg:src_off into the bitmap at bmp_seg.  The bitmap header supplies
 * the row count (+0) and row stride (+2); pixels start at +0x10.  A row
 * ends at 0xFF.  Command byte pairs: high bit clear = literal run
 * (skip, count, bytes), high bit set = masked run where a value >= 0xE0
 * encodes (value & 0x1F) + 1 copies of the following byte. */
void FUNC_12D1C(u16 src_off, u16 src_seg, u16 bmp_seg) {
    unsigned src = (unsigned)src_seg << 4;
    unsigned bmp = (unsigned)bmp_seg << 4;
    u16 si = src_off, di = 0x10;
    u16 rows = mom_rd16(bmp);
    cs_wr16(0x4a, rows);
    while (cs_rd16(0x4a) != 0) {
        u16 row_start = di;
        for (;;) {
            u8 al = mom_rd8(src + si++);
            u16 dx;
            if (al == 0xff) break;
            dx = (u16)(((u16)al << 8) | mom_rd8(src + si++));
            if ((al & 0x80) == 0) {
                do {
                    u16 skip = mom_rd8(src + si + 1);
                    u16 n;
                    di = (u16)(di + skip);
                    n = mom_rd8(src + si);
                    si = (u16)(si + 2);
                    dx = (u16)(dx - 2 - n);
                    while (n--) mom_wr8(bmp + di++, mom_rd8(src + si++));
                } while ((s16)dx >= 1);
            } else {
                dx &= 0x7fff;
                do {
                    u16 skip = mom_rd8(src + si + 1);
                    u16 n;
                    di = (u16)(di + skip);
                    n = mom_rd8(src + si);
                    si = (u16)(si + 2);
                    dx = (u16)(dx - 2 - n);
                    while (n != 0) {
                        u8 v = mom_rd8(src + si++);
                        if (v >= 0xe0) {
                            u16 run = (u16)((v & 0x1f) + 1);
                            u8 fill = mom_rd8(src + si++);
                            while (run--) mom_wr8(bmp + di++, fill);
                            n--;
                        } else {
                            mom_wr8(bmp + di++, v);
                            n--;
                        }
                    }
                } while ((s16)dx >= 1);
            }
        }
        di = (u16)(row_start + mom_rd16(bmp + 2));
        cs_wr16(0x4a, (u16)(cs_rd16(0x4a) - 1));
    }
}

/* 0x120aa - bounding box of the non-zero pixels of a bitmap.  The outer
 * scan is over the header width and the inner over the height; the two
 * out pointers first receive 0x3e8 and then the minimum coordinates,
 * while the last two receive the box dimensions. */
void FUNC_120AA(u16 seg, u16 p_min_outer, u16 p_min_inner, u16 p_size_outer, u16 p_size_inner) {
    u16 w = FUNC_04719(seg, 0), h = FUNC_04719(seg, 2);
    u16 min_o = 0, max_o = 0;
    u16 y, i, x = 0x10;
    NWR16(p_min_outer, 0x3e8);
    NWR16(p_min_inner, 0x3e8);
    for (y = 0; y < w; ++y) {
        for (i = 0; i < h; ++i) {
            if (mom_rd8(((unsigned)seg << 4) + x) != 0) {
                if ((s16)NRD16(p_min_outer) > (s16)y) NWR16(p_min_outer, y);
                if ((s16)NRD16(p_min_inner) > (s16)i) NWR16(p_min_inner, i);
                if ((s16)min_o < (s16)y) min_o = y;
                if ((s16)max_o < (s16)i) max_o = i;
            }
            ++x;
        }
    }
    NWR16(p_size_inner, (u16)(max_o - NRD16(p_min_inner) + 1));
    NWR16(p_size_outer, (u16)(min_o - NRD16(p_min_outer) + 1));
}

/* 0x11829 - scale a bitmap by percentage factors: when either factor is
 * non-positive (or one dimension would collapse) the bitmap is just
 * re-initialized; otherwise it is up-scaled first (0x132ED) when a factor
 * exceeds 100, then down-scaled (0x13243) when the original factor was
 * below 100.  The pair is forced to (100,100) for the second pass. */
void FUNC_11829(u16 seg, u16 pct_w, u16 pct_h) {
    u16 w = FUNC_04719(seg, 0);
    u16 h = FUNC_04719(seg, 2);
    u16 si = pct_w, di = pct_h;
    if ((s16)si <= 0 || (s16)di <= 0 ||
        (s16)(u16)(((s32)w * (s16)si) / 100) < 1 ||
        (s16)(u16)(((s32)h * (s16)di) / 100) < 1) {
        FUNC_0EEB8(w, h, seg);
        return;
    }
    {
        u16 orig_w = si, orig_h = di;
        if (si < 100 && di > 100) si = 100;
        if (si > 100 && di < 100) di = 100;
        if (si > 100 || di > 100)
            FUNC_132ED(seg, si, di);
        if (orig_w > 100) orig_w = 100;
        if (orig_h > 100) orig_h = 100;
        if (orig_w < 100 || orig_h < 100)
            FUNC_13243(seg, orig_w, orig_h);
    }
}

/* 0x115d8 - clear the rectangle (x0..x1, y0..y1) of a column-major
 * bitmap (h bytes per column).  Completely outside rectangles clear the
 * whole pixel area instead.  Returns 0. */
u16 FUNC_115D8(u16 x0, u16 y0, u16 x1, u16 y1, u16 seg) {
    u16 w = FUNC_04719(seg, 0), h = FUNC_04719(seg, 2);
    if ((s16)x0 >= (s16)w || (s16)y0 >= (s16)h ||
        (s16)x1 < 0 || (s16)y1 < 0) {
        FUNC_13221(0x10, seg, (u16)(w * h));
        return 0;
    }
    if ((s16)x0 < 0) x0 = 0;
    if ((s16)y0 < 0) y0 = 0;
    if ((s16)x1 > (s16)(w - 1)) x1 = (u16)(w - 1);
    if ((s16)y1 > (s16)(h - 1)) y1 = (u16)(h - 1);
    {
        u16 rows = (u16)(y1 - y0 + 1);
        u16 skip = (u16)(h - rows);
        u16 di = (u16)(x0 * h + y0);
        u16 bx = (u16)(x1 - x0 + 1);
        unsigned es = ((unsigned)(u16)(seg + 1)) << 4;
        do {
            u16 cx = rows;
            while (cx--) mom_wr8(es + di++, 0);
            di = (u16)(di + skip);
        } while (--bx);
    }
    return 0;
}

/* 0xf61e - if the 0x10-byte header at segment `seg` has a nonzero word at
 * +0x0e (a palette/colour-table pointer), copy its colour table through
 * 0xcb05.  The header is read into the original's stack buffer, emulated
 * at 0xb520. */
void FUNC_0F61E(u16 seg) {
    u16 buf = 0xb520;                   /* [bp-0x12] */
    FUNC_0D012(buf, 0, 0, seg, 0x10);
    if (NRD16((u16)(buf + 0xe)) != 0)
        FUNC_0CB05(seg, 0);
}

/* 0x12dc6 - expand an EMS-window RLE sprite into a RAM bitmap segment.
 *   desc = descriptor segment (+0 rows, +0xa handle, +0xb/+0xc offset
 *   adjust, +0x12 per-index pointer table), index = record index,
 *   dst_seg = destination bitmap (stride at +2, pixels from +0x10).
 *   Window page tracking lives in CS:[0xf0]/[0xf2]/[0xf4].
 *   Same command stream as 0xe0da: 0xff ends a row; the skip byte moves
 *   the destination down by `skip` bytes; a negative run byte selects the
 *   transparent path with repeat commands (>= 0xe0). */
void FUNC_12DC6(u16 desc, u16 index, u16 dst_seg) {
    unsigned db = (unsigned)desc << 4;
    u16 si, di, bx, dx, ax;
    u16 win = NRD16(0x40e4);

    cs_wr16(0xf4, mom_rd16(db + 0));
    si = 0xa;
    dx = mom_rd8(db + si); si++;
    bx = mom_rd8(db + si); si++;
    ax = mom_rd16(db + si); si += 2;
    si = ax; di = si;
    FUNC_063FC(bx, dx);
    si = (u16)(si + (u16)(index << 2) + 0x12);
    {
        unsigned wb = (unsigned)win << 4;
        u32 v;
        dx = mom_rd16(wb + si); si = (u16)(si + 2);
        ax = mom_rd16(wb + si); si = (u16)(si + 2);
        dx = (u16)(dx + 1);
        ax = (u16)(ax + (dx == 0 ? 1 : 0));
        v = ((u32)ax << 16) | dx;
        v = (u32)(v << 2);
        ax = (u16)(v >> 16);
        dx = (u16)((v & 0xffff) >> 2);
        {
            u16 sum = (u16)((u8)dx + mom_rd8(wb + 0xb));
            dx = (u16)((dx & 0xff00) | (sum & 0xff));
            ax = (u16)(ax + (sum >> 8));
            dx = (u16)(dx + mom_rd16(wb + 0xc));
        }
        if (dx >= 0xc000) { dx = (u16)(dx - 0xc000); ax = (u16)(ax + 3); }
        cs_wr16(0xf0, ax);
    }
    si = dx;
    bx = cs_rd16(0xf0);
    dx = mom_rd8(db + 0xa);
    cs_wr16(0xf2, dx);
    FUNC_063FC(bx, dx);

    di = 0x10;
    do {
        u16 saved = di;
        if (si >= 0xc000) si = FUNC_12EFA(cs_rd16(0xf2), si);
        for (;;) {
            u8 al = mom_rd8(((unsigned)win << 4) + si); si++;
            u16 dh, dl;
            if (al == 0xff) break;
            dh = al;
            al = mom_rd8(((unsigned)win << 4) + si); si++;
            dl = al;
            dx = (u16)(((u16)dh << 8) | dl);
            if (dh & 0x80) {
                dx &= 0x7fff;
                for (;;) {
                    u16 n = mom_rd8(((unsigned)win << 4) + si + 1);
                    di = (u16)(di + n);
                    n = mom_rd8(((unsigned)win << 4) + si); si++;
                    si++;
                    dx = (u16)(dx - 2 - n);
                    while (n--) {
                        u8 px = mom_rd8(((unsigned)win << 4) + si); si++;
                        if (px >= 0xe0) {
                            u16 run = (u16)((px & 0x1f) + 1);
                            u16 outer = n;
                            u8 fill = mom_rd8(((unsigned)win << 4) + si); si++;
                            while (run--) {
                                mom_wr8(((unsigned)dst_seg << 4) + di, fill);
                                di++;
                            }
                            n = outer;
                        } else {
                            mom_wr8(((unsigned)dst_seg << 4) + di, px);
                            di++;
                        }
                    }
                    if ((s16)dx < 1) break;
                }
            } else {
                for (;;) {
                    u16 n = mom_rd8(((unsigned)win << 4) + si + 1);
                    di = (u16)(di + n);
                    n = mom_rd8(((unsigned)win << 4) + si); si++;
                    si++;
                    dx = (u16)(dx - 2 - n);
                    while (n--) {
                        mom_wr8(((unsigned)dst_seg << 4) + di,
                                mom_rd8(((unsigned)win << 4) + si));
                        si++;
                        di++;
                    }
                    if ((s16)dx < 1) break;
                }
            }
        }
        di = saved;
        di = (u16)(di + mom_rd16(((unsigned)dst_seg << 4) + 2));
        cs_wr16(0xf4, (u16)(cs_rd16(0xf4) - 1));
    } while (cs_rd16(0xf4) != 0);
}

/* 0x11711 - remap a bitmap's colours through a normalised intensity map.
 *   seg = bitmap segment, table = near pointer to a 256-byte colour table,
 *   divisor = range divisor (0 returns 0), lo/hi = accepted output range.
 *   0x13160 builds the intensity palette into the original's 0x100-byte
 *   stack buffer (emulated at 0xd800).  Each entry is normalised as
 *       ((v + ((range/divisor) - (range%divisor)) / 2) - min) *
 *       (divisor-1) / range
 *   and mapped through `table` when inside [lo,hi], else set to 0xff.
 *   A zero range maps every entry to table[0].  Finally every non-0xff
 *   entry is applied with 0x13129 (byte value replace). */
u16 stub_11711_args[5], stub_11711_calls;
u16 FUNC_11711(u16 seg, u16 table, u16 divisor, u16 lo, u16 hi) {
    u16 buf = 0xd800;
    u16 i, min = 0xff, max = 0, range;

    stub_11711_args[0] = seg; stub_11711_args[1] = table;
    stub_11711_args[2] = divisor; stub_11711_args[3] = lo;
    stub_11711_args[4] = hi; stub_11711_calls++;
    if (divisor == 0) return 0;
    FUNC_13160(seg, buf, 0);
    for (i = 0; i < 0x100; i++) {
        u8 v = NRD8((u16)(buf + i));
        if (v == 0xff) continue;
        if (v < min) min = v;
        if (v > max) max = v;
    }
    range = (u16)(max - min);
    if (range != 0) {
        for (i = 0; i < 0x100; i++) {
            if (NRD8((u16)(buf + i)) == 0xff) continue;
            {
                s16 v = (s16)(s8)NRD8((u16)(buf + i));
                s16 q = (s16)((s16)range / (s16)divisor);
                s16 rem = (s16)((s16)range % (s16)divisor);
                s16 t = (s16)((s16)(q - rem) >> 1);
                s16 idx = (s16)((s16)(v + t) - (s16)min);
                idx = (s16)(((s32)idx * (s16)(divisor - 1)) / (s16)range);
                if (idx >= (s16)lo && idx <= (s16)hi)
                    NWR8((u16)(buf + i), NRD8((u16)(table + (u16)idx)));
                else
                    NWR8((u16)(buf + i), 0xff);
            }
        }
    } else {
        for (i = 0; i < 0x100; i++)
            if (NRD8((u16)(buf + i)) != 0xff)
                NWR8((u16)(buf + i), NRD8(table));
    }
    for (i = 0; i < 0x100; i++) {
        if (NRD8((u16)(buf + i)) == 0xff) continue;
        FUNC_13129(seg, (u8)i, NRD8((u16)(buf + i)));
    }
    return 0;
}

/* 0x129e6 - planar VGA sprite blit from the EMS window with clipping and
 * colour remap (the drawing core of 0x126c2).
 *   x, page: destination; rows = column count (CS:[0xa]);
 *   clip = bitmap width limit (CS:[8]); prescan = records to skip;
 *   limit = clip remaining (CS:[4]); src = source offset in the EMS window
 *   at DS:0x40e4.
 *   Command stream as in 0xe0da.  Transcribed label-by-label from the
 *   original; the 0xfc00 source fixup is dead code here (the window offset
 *   never reaches it) and is modelled as the intended normalisation. */
static u16 bmp_rows_to_bytes(u8 cl) {
    u16 cx = cl;
    cx = (u16)(cx << 1); cx = (u16)(cx << 1);
    return (u16)((u16)(cx + cl) << 4);
}

u16 FUNC_129E6(u16 x, u16 page, u16 rows, u16 clip, u16 prescan, u16 limit,
               u16 src)
{
    u16 es = (u16)((u16)(page * 5) + NRD16(0x41c4));
    u16 di = (u16)(x >> 2);
    u16 si = src;
    u16 ah = (u16)(NRD8((u16)(0x437a + (x & 3))) | (u16)((x & 3) << 4));
    u16 bx, cx, dx = 0, ax, saved_di, block, outer = 0;
    u8 al, dh, dl;

    cs_wr16(4, limit);
    cs_wr16(0xa, rows);
    cs_wr16(8, clip);
    cx = prescan;
    {
        u16 saved_ah = ah;
        if (cx != 0) {
            for (;;) {
                ax = mom_rd16(((unsigned)NRD16(0x40e4) << 4) + si);
                si = (u16)(si + 2);
                if ((ax & 0xff) == 0xff) {
                    si = (u16)(si - 1);
                    if (--cx) continue;
                    break;
                }
                ax = (u16)(((ax & 0xff) << 8) | (ax >> 8));
                ax &= 0x7fff;
                si = (u16)(si + ax);
                if (--cx) continue;
                break;
            }
            ah = saved_ah;
        }
    }

L_a67:
    saved_di = di;
    vga_out(0x3ce, 4);
    vga_out(0x3cf, (u8)(ah >> 4));
    vga_out(0x3c4, 2);
    vga_out(0x3c5, (u8)(ah & 0xf));
    if (si >= 0xfc00) si = (u16)(si - 0xfc00);    /* dead normalisation */
    vga_out(0x3c5, (u8)(ah & 0xf));

L_a9e:
    al = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
    if (al == 0xff) goto L_b20;
    dh = al;
    dl = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
    dx = (u16)(((u16)dh << 8) | dl);
    if (dh & 0x80) goto L_b92;

    /* opaque run */
L_ac3:
    bx = cs_rd16(4);
    if (bx == 0) goto L_ae2;
    cx = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si + 1);
    bx = (u16)(bx - cx);
    if (bx == 0 || (s16)bx < 0) goto L_ab0;
    al = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
    cx = al;
    bx = (u16)(bx - cx);
    if ((s16)bx < 0) goto L_b4d;
    si++;
    si = (u16)(si + cx);
    dx = (u16)(dx - 2 - cx);
    if (dx != 0) goto L_ac3;
    goto L_b20;

L_ab0:
    bx = (u16)-(s16)bx;
    cx = bx;
    bx = cs_rd16(8);
    goto L_aec;

L_ae2:
    bx = cs_rd16(8);
L_ae7:
    cx = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si + 1);
L_aec:
    bx = (u16)(bx - cx);
    cx = bmp_rows_to_bytes((u8)cx);
    di = (u16)(di + cx);
    al = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
    cx = al;
    dx = (u16)(dx - 2 - cx);
L_b0d:
    bx--;
    if ((s16)bx < 0) goto L_b44;
    al = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
    if (al >= 0xe8) goto L_b67;
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    if (--cx) goto L_b0d;
    if ((s16)dx >= 1) goto L_ae7;
    goto L_b20;

L_b44:
    si = (u16)(si + cx);
    if ((s16)dx >= 1) goto L_ae7;
    goto L_b20;

L_b4d:
    si++;
    dx = (u16)(dx - 2 - cx);
    si = (u16)(si + bx + cx);
    bx = (u16)-(s16)bx;
    cx = bx;
    bx = cs_rd16(8);
    goto L_b0d;

L_b67:
    block = (u16)(((u16)(al - 0xe8) << 4) + NRD16(0xa7da));
    al = mom_rd8(((unsigned)block << 4) + vga_rd8(es, di));
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    if (--cx) goto L_b0d;
    if ((s16)dx >= 1) goto L_ae7;
    goto L_b20;

    /* transparent run */
L_b92:
    dx &= 0x7fff;
    bx = cs_rd16(4);
L_b9d:
    if (bx == 0) goto L_c01;
    cx = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si + 1);
    bx = (u16)(bx - cx);
    if ((s16)bx < 0) goto L_be6;
    al = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
    cx = al;
    si++;
    dx = (u16)(dx - 2 - cx);
L_bb1:
    al = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
    if (al >= 0xe0) goto L_bcf;
    bx--;
    if ((s16)bx < 0) goto L_bc3;
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    if (--cx) goto L_bb1;
    if ((s16)dx >= 1) goto L_b9d;
    goto L_b20;

L_bc3:
    cx = (u16)(cx + bx);
    bx = cs_rd16(8);
    bx--;
    cx++;
    goto L_c34;

L_bcf:
    al = (u8)((al & 0x1f) + 1);
    si++;
    bx = (u16)(bx - al);
    if ((s16)bx < 0) goto L_bf2;
    if (--cx) goto L_bb1;
    if ((s16)dx >= 1) goto L_b9d;
    goto L_b20;

L_be6:
    bx = (u16)-(s16)bx;
    cx = bx;
    bx = cs_rd16(8);
    goto L_c0b;

L_bf2:
    si--;
    al = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
    outer = cx;                        /* push cx */
    bx = (u16)-(s16)bx;
    cx = bx;
    bx = cs_rd16(8);
    goto L_c51;

L_c01:
    bx = cs_rd16(8);
L_c06:
    cx = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si + 1);
L_c0b:
    bx = (u16)(bx - cx);
    cx = bmp_rows_to_bytes((u8)cx);
    di = (u16)(di + cx);
    al = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
    cx = al;
    dx = (u16)(dx - 2 - cx);
L_c2c:
    bx--;
    if ((s16)bx < 0) goto L_c6f;
    al = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
    if (al >= 0xe0) goto L_c46;
L_c34:
    if (al >= 0xe8) goto L_c79;
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    if (--cx) goto L_c2c;
    if ((s16)dx >= 1) goto L_c06;
    goto L_b20;

L_c46:
    al = (u8)((al & 0x1f) + 1);
    {
        outer = cx;                    /* push cx */
        cx = al;
        al = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
        bx++;
    L_c51:
        if (al >= 0xe8) goto L_ca4;
    L_c55:
        bx--;
        if ((s16)bx < 0) goto L_c6c;
        vga_wr8(es, di, al);
        di = (u16)(di + 0x50);
        if (--cx) goto L_c55;
    L_c5e:
        cx = outer;                    /* pop cx */
        if (--cx) goto L_c2c;
        if ((s16)dx >= 1) goto L_c06;
        goto L_b20;
    L_c6c:
        cx = outer;                    /* pop cx */
        cx--;
        cx--;
        si = (u16)(si + cx);
        if ((s16)dx >= 1) goto L_c06;
        goto L_b20;
    L_ca4:
        block = (u16)(((u16)(al - 0xe8) << 4) + NRD16(0xa7da));
        for (;;) {
            bx--;
            if ((s16)bx < 0) goto L_c6a;
            al = vga_rd8(es, di);
            al = mom_rd8(((unsigned)block << 4) + al);
            vga_wr8(es, di, al);
            di = (u16)(di + 0x50);
            if (--cx) continue;
            break;
        }
    L_c6a:
        goto L_c5e;
    }
L_c6f:
    si = (u16)(si + cx);
    if ((s16)dx >= 1) goto L_c06;
    goto L_b20;

L_c79:
    block = (u16)(((u16)(al - 0xe8) << 4) + NRD16(0xa7da));
    al = mom_rd8(((unsigned)block << 4) + vga_rd8(es, di));
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    goto L_c34_cont;
L_c34_cont:
    if (--cx) goto L_c2c;
    if ((s16)dx >= 1) goto L_c06;
    goto L_b20;

L_b20:
    di = saved_di;
    cs_wr16(0xa, (u16)(cs_rd16(0xa) - 1));
    if (cs_rd16(0xa) == 0) return 0;
    {
        u16 cl = (u16)(((ah & 0xf0) + 0x10) & 0xff);
        ah = (u16)((ah & 0x0f) << 1);
        if (ah >= 9) { cl = 0; ah = 1; di = (u16)(di + 1); }
        ah |= cl;
    }
    goto L_a67;
}

/* 0x126c2 - EMS sprite blit front end: maps the descriptor's EMS pages
 * (0x63fc), computes the source offset inside the EMS window, then either
 * calls the full drawing core 0x129e6 (when the per-index record byte is
 * nonzero) or runs the plain blit variant.
 *   x, page, rows (CS:[0xa]), clip (CS:[8]), prescan, limit (CS:[4]),
 *   desc = descriptor segment, index = record index.
 *   Window state: CS:[0xc] page counter, CS:[0xe] handle, CS:[0x10]
 *   column count.  Page bumps through 0x129ba at the 0xc000 boundary. */
u16 FUNC_126C2(u16 x, u16 page, u16 rows, u16 clip, u16 prescan, u16 limit,
               u16 desc, u16 index)
{
    unsigned db = (unsigned)desc << 4;
    u16 es, di, si, bx, dx, ax, ah, saved_di, outer = 0, cx = 0;
    u8 al, dh, dl;

    cs_wr16(0x10, mom_rd16(db + 0));
    si = 0xa;
    dx = mom_rd8(db + si); si++;
    bx = mom_rd8(db + si); si++;
    ax = mom_rd16(db + si); si += 2;
    si = ax; di = si;
    FUNC_063FC(bx, dx);
    si = (u16)(si + (u16)(index << 2) + 0x12);
    {
        unsigned wb = (unsigned)NRD16(0x40e4) << 4;
        u32 v;
        dx = mom_rd16(wb + si); si = (u16)(si + 2);
        ax = mom_rd16(wb + si); si = (u16)(si + 2);
        dx = (u16)(dx + 1);
        ax = (u16)(ax + (dx == 0 ? 1 : 0));
        v = ((u32)ax << 16) | dx;
        v = (u32)(v << 2);
        ax = (u16)(v >> 16);
        dx = (u16)((v & 0xffff) >> 2);
        {
            u16 sum = (u16)((u8)dx + mom_rd8(wb + 0xb));
            dx = (u16)((dx & 0xff00) | (sum & 0xff));
            ax = (u16)(ax + (sum >> 8));
            dx = (u16)(dx + mom_rd16(wb + 0xc));
        }
        if (dx >= 0xc000) { dx = (u16)(dx - 0xc000); ax = (u16)(ax + 3); }
        cs_wr16(0xc, ax);
    }
    di = mom_rd8(db + 0x11 + di);
    si = dx;
    bx = cs_rd16(0xc);
    dx = mom_rd8(db + 0xa);
    cs_wr16(0xe, dx);
    FUNC_063FC(bx, dx);
    if (di != 0) {
        return FUNC_129E6(x, page, rows, clip, prescan, limit, si);
    }

    /* plain variant */
    vga_out(0x3c4, 2);
    es = (u16)((u16)(page * 5) + NRD16(0x41c4));
    di = (u16)(x >> 2);
    bx = (u16)(0x437a + (x & 3));
    ah = NRD8(bx);
    cs_wr16(4, limit);
    cs_wr16(0xa, rows);
    cs_wr16(8, clip);
    {
        u16 cx = prescan;
        u16 saved_ah = ah;
        bx = NRD16(0x40e4);
        if (cx != 0) {
            dx = ah;
            for (;;) {
                ax = mom_rd16(((unsigned)bx << 4) + si);
                si = (u16)(si + 2);
                if ((ax & 0xff) == 0xff) {
                    si = (u16)(si - 2);
                } else {
                    ax = (u16)(((ax & 0xff) << 8) | (ax >> 8));
                    ax &= 0x7fff;
                    si = (u16)(si + ax);
                }
                if (si >= 0xc000) si = FUNC_129BA(si);
                if (--cx) continue;
                break;
            }
            ah = saved_ah;
        }
    }
L_12802:
    saved_di = di;
    if (si >= 0xc000) si = FUNC_129BA(si);
    vga_out(0x3c5, (u8)ah);
L_12812:
    al = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
    if (al == 0xff) goto L_12883;
    dh = al;
    dl = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
    dx = (u16)(((u16)dh << 8) | dl);
    if (dh & 0x80) goto L_128C6;
L_1282B:
    bx = cs_rd16(4);
    if (bx == 0) goto L_1284A;
    cx = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si + 1);
    bx = (u16)(bx - cx);
    if (bx == 0 || (s16)bx < 0) goto L_128A7;
    al = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
    cx = al;
    bx = (u16)(bx - cx);
    if ((s16)bx < 0) goto L_128B2;
    si++;
    si = (u16)(si + cx);
    dx = (u16)(dx - 2 - cx);
    if (dx != 0) goto L_1282B;
    goto L_12883;
L_128A7:
    bx = (u16)-(s16)bx;
    cx = bx;
    bx = cs_rd16(8);
    goto L_12854;
L_1284A:
    bx = cs_rd16(8);
L_1284F:
    cx = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si + 1);
L_12854:
    bx = (u16)(bx - cx);
    cx = bmp_rows_to_bytes((u8)cx);
    di = (u16)(di + cx);
    al = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
    cx = al;
    dx = (u16)(dx - 2 - cx);
L_12875:
    bx--;
    if ((s16)bx < 0) goto L_1289E;
    al = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    if (--cx) goto L_12875;
    if ((s16)dx >= 1) goto L_1284F;
    goto L_12883;
L_1289E:
    si = (u16)(si + cx);
    if ((s16)dx >= 1) goto L_1284F;
    goto L_12883;
L_128B2:
    si++;
    dx = (u16)(dx - 2 - cx);
    si = (u16)(si + bx + cx);
    bx = (u16)-(s16)bx;
    cx = bx;
    bx = cs_rd16(8);
    goto L_12875;
L_128C6:
    dx &= 0x7fff;
    bx = cs_rd16(4);
L_128D1:
    if (bx == 0) goto L_12934;
    cx = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si + 1);
    bx = (u16)(bx - cx);
    if ((s16)bx < 0) goto L_12919;
    al = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
    cx = al;
    si++;
    dx = (u16)(dx - 2 - cx);
L_128E5:
    al = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
    if (al >= 0xe0) goto L_12902;
    bx--;
    if ((s16)bx < 0) goto L_128F6;
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    if (--cx) goto L_128E5;
    if ((s16)dx >= 1) goto L_128D1;
    goto L_12883;
L_128F6:
    cx = (u16)(cx + bx);
    bx = cs_rd16(8);
    bx--;
    cx++;
    goto L_12967;
L_12902:
    al = (u8)((al & 0x1f) + 1);
    si++;
    bx = (u16)(bx - al);
    if ((s16)bx < 0) goto L_12925;
    if (--cx) goto L_128E5;
    if ((s16)dx >= 1) goto L_128D1;
    goto L_12883;
L_12919:
    bx = (u16)-(s16)bx;
    cx = bx;
    bx = cs_rd16(8);
    goto L_1293E;
L_12925:
    si--;
    al = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
    outer = cx;
    bx = (u16)-(s16)bx;
    cx = bx;
    bx = cs_rd16(8);
    goto L_12980;
L_12934:
    bx = cs_rd16(8);
L_12939:
    cx = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si + 1);
L_1293E:
    bx = (u16)(bx - cx);
    cx = bmp_rows_to_bytes((u8)cx);
    di = (u16)(di + cx);
    al = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
    cx = al;
    dx = (u16)(dx - 2 - cx);
L_1295F:
    bx--;
    if ((s16)bx < 0) goto L_129AD;
    al = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
    if (al >= 0xe0) goto L_12975;
L_12967:
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    if (--cx) goto L_1295F;
    if ((s16)dx >= 1) goto L_12939;
    goto L_12883;
L_12975:
    al = (u8)((al & 0x1f) + 1);
    outer = cx;
    cx = al;
    al = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
    bx++;
L_12980:
    bx--;
    if ((s16)bx < 0) goto L_129AD;
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    if (--cx) goto L_12980;
    cx = outer;
    if (--cx) goto L_1295F;
    if ((s16)dx >= 1) goto L_12939;
    goto L_12883;
L_129AD:
    cx = outer;
    cx--;
    cx--;
L_129B0:
    si = (u16)(si + cx);
    if ((s16)dx >= 1) goto L_12939;
    goto L_12883;

L_12883:
    di = saved_di;
    cs_wr16(0xa, (u16)(cs_rd16(0xa) - 1));
    if (cs_rd16(0xa) == 0) return 0;
    ah = (u16)(ah << 1);
    if (ah >= 9) { ah = 1; di = (u16)(di + 1); }
    goto L_12802;
}

/* 0x12194 - planar VGA sprite blit from a RAM segment with clipping.
 *   x, page, rows (CS:[0x12]), clip width (CS:[0x10]),
 *   prescan count, limit (CS:[0xc]), src offset, src segment.
 *   Command stream as in 0xe0da, no colour remap.  The 0xfc00 source
 *   fixup is modelled as the intended normalisation (segment += 0xfc0,
 *   offset -= 0xfc00). */
u16 FUNC_12194(u16 x, u16 page, u16 rows, u16 clip, u16 prescan, u16 limit,
               u16 src, u16 src_seg)
{
    u16 es = (u16)((u16)(page * 5) + NRD16(0x41c4));
    u16 di = (u16)(x >> 2);
    u16 si = src, ah = NRD8((u16)(0x4376 + (x & 3)));
    u16 bx, cx, dx = 0, ax, saved_di, outer = 0;
    unsigned ss = (unsigned)src_seg << 4;
    u8 al, dh, dl;

    cs_wr16(0xc, limit);
    cs_wr16(0x12, rows);
    cs_wr16(0x10, clip);
    cx = prescan;
    if (cx != 0) {
        u16 saved_ah = ah;
        dx = ah;
        for (;;) {
            ax = mom_rd16(ss + si); si = (u16)(si + 2);
            if ((ax & 0xff) == 0xff) {
                si = (u16)(si - 2);
            } else {
                ax = (u16)(((ax & 0xff) << 8) | (ax >> 8));
                ax &= 0x7fff;
                si = (u16)(si + ax);
            }
            if (--cx) continue;
            break;
        }
        ah = saved_ah;
        (void)dx;
    }
L_12208:
    saved_di = di;
    if (si >= 0xfc00) {
        ss = (unsigned)((u16)((ss >> 4) + 0xfc0)) << 4;
        si = (u16)(si - 0xfc00);
    }
    vga_out(0x3c5, (u8)ah);
L_12221:
    al = mom_rd8(ss + si); si++;
    if (al == 0xff) goto L_12292;
    dh = al;
    dl = mom_rd8(ss + si); si++;
    dx = (u16)(((u16)dh << 8) | dl);
    if (dh & 0x80) goto L_122d5;

    /* opaque */
L_12233:
    bx = cs_rd16(0xc);
    if (bx == 0) goto L_12259;
    cx = mom_rd8(ss + si + 1);
    bx = (u16)(bx - cx);
    if (bx == 0 || (s16)bx < 0) goto L_122b6;
    al = mom_rd8(ss + si); si++;
    cx = al;
    bx = (u16)(bx - cx);
    if ((s16)bx < 0) goto L_122c1;
    si++;
    si = (u16)(si + cx);
    dx = (u16)(dx - 2 - cx);
    if (dx != 0) goto L_12233;
    goto L_12292;
L_12259:
    bx = cs_rd16(0x10);
L_1225e:
    cx = mom_rd8(ss + si + 1);
L_12263:
    bx = (u16)(bx - cx);
    cx = bmp_rows_to_bytes((u8)cx);
    di = (u16)(di + cx);
    al = mom_rd8(ss + si); si++;
    cx = al;
    dx = (u16)(dx - 2 - cx);
L_12284:
    bx--;
    if ((s16)bx < 0) goto L_122ad;
    vga_wr8(es, di, mom_rd8(ss + si)); si++;
    di = (u16)(di + 0x50);
    if (--cx) goto L_12284;
    if ((s16)dx >= 1) goto L_1225e;
    goto L_12292;
L_122ad:
    si = (u16)(si + cx);
    if ((s16)dx >= 1) goto L_1225e;
    goto L_12292;
L_122b6:
    bx = (u16)-(s16)bx;
    cx = bx;
    bx = cs_rd16(0x10);
    goto L_12263;
L_122c1:
    si++;
    dx = (u16)(dx - 2 - cx);
    si = (u16)(si + bx + cx);
    bx = (u16)-(s16)bx;
    cx = bx;
    bx = cs_rd16(0x10);
    goto L_12284;

    /* transparent */
L_122d5:
    dx &= 0x7fff;
    bx = cs_rd16(0xc);
L_122e0:
    if (bx == 0) goto L_12343;
    cx = mom_rd8(ss + si + 1);
    bx = (u16)(bx - cx);
    if ((s16)bx < 0) goto L_12328;
    al = mom_rd8(ss + si); si++;
    cx = al;
    si++;
    dx = (u16)(dx - 2 - cx);
L_122f4:
    al = mom_rd8(ss + si); si++;
    if (al >= 0xe0) goto L_12311;
    bx--;
    if ((s16)bx < 0) goto L_12305;
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    if (--cx) goto L_122f4;
    if ((s16)dx >= 1) goto L_122e0;
    goto L_12292;
L_12305:
    cx = (u16)(cx + bx);
    bx = cs_rd16(0x10);
    bx--;
    cx++;
    goto L_12376;
L_12311:
    al = (u8)((al & 0x1f) + 1);
    si++;
    bx = (u16)(bx - al);
    if ((s16)bx < 0) goto L_12334;
    if (--cx) goto L_122f4;
    if ((s16)dx >= 1) goto L_122e0;
    goto L_12292;
L_12328:
    bx = (u16)-(s16)bx;
    cx = bx;
    bx = cs_rd16(0x10);
    goto L_1234d;
L_12334:
    si--;
    al = mom_rd8(ss + si); si++;
    outer = cx;
    bx = (u16)-(s16)bx;
    cx = bx;
    bx = cs_rd16(0x10);
    goto L_1238f;
L_12343:
    bx = cs_rd16(0x10);
L_12348:
    cx = mom_rd8(ss + si + 1);
L_1234d:
    bx = (u16)(bx - cx);
    cx = bmp_rows_to_bytes((u8)cx);
    di = (u16)(di + cx);
    al = mom_rd8(ss + si); si++;
    cx = al;
    dx = (u16)(dx - 2 - cx);
L_1236e:
    bx--;
    if ((s16)bx < 0) goto L_123bf;
    al = mom_rd8(ss + si); si++;
    if (al >= 0xe0) goto L_12384;
L_12376:
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    if (--cx) goto L_1236e;
    if ((s16)dx >= 1) goto L_12348;
    goto L_12292;
L_12384:
    al = (u8)((al & 0x1f) + 1);
    outer = cx;
    cx = al;
    al = mom_rd8(ss + si); si++;
    bx++;
L_1238f:
    bx--;
    if ((s16)bx < 0) goto L_123bc;
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    if (--cx) goto L_1238f;
    cx = outer;
    if (--cx) goto L_1236e;
    if ((s16)dx >= 1) goto L_12348;
    goto L_12292;
L_123bc:
    cx = outer;
    cx--;
    cx--;
L_123bf:
    si = (u16)(si + cx);
    if ((s16)dx >= 1) goto L_12348;
    goto L_12292;

L_12292:
    di = saved_di;
    cs_wr16(0x12, (u16)(cs_rd16(0x12) - 1));
    if (cs_rd16(0x12) == 0) return 0;
    ah = (u16)(ah << 1);
    if (ah >= 9) { ah = 1; di = (u16)(di + 1); }
    goto L_12208;
}


u16 FUNC_123C9(u16 x, u16 page, u16 rows, u16 clip, u16 prescan, u16 limit,
               u16 src, u16 src_seg)
{
    u16 es = (u16)((u16)(page * 5) + NRD16(0x41c4));
    u16 di = (u16)(x >> 2);
    u16 si = src, ah = (u16)(NRD8((u16)(0x4376 + (x & 3))) | (u16)((x & 3) << 4));
    u16 bx, cx, dx = 0, ax, saved_di, outer = 0;
    unsigned ss = (unsigned)src_seg << 4;
    u8 al, dh, dl;

    cs_wr16(0xc, limit);
    cs_wr16(0x12, rows);
    cs_wr16(0x10, clip);
    cx = prescan;
    if (cx != 0) {
        u16 saved_ah = ah;
        dx = ah;
        for (;;) {
            ax = mom_rd16(ss + si); si = (u16)(si + 2);
            if ((ax & 0xff) == 0xff) {
                si = (u16)(si - 2);
            } else {
                ax = (u16)(((ax & 0xff) << 8) | (ax >> 8));
                ax &= 0x7fff;
                si = (u16)(si + ax);
            }
            if (--cx) continue;
            break;
        }
        ah = saved_ah;
        (void)dx;
    }
L_12208:
    saved_di = di;
    if (si >= 0xfc00) {
        ss = (unsigned)((u16)((ss >> 4) + 0xfc0)) << 4;
        si = (u16)(si - 0xfc00);
    }
    vga_out(0x3ce, 4);
    vga_out(0x3cf, (u8)(ah >> 4));
    vga_out(0x3c4, 2);
    vga_out(0x3c5, (u8)(ah & 0xf));
L_12221:
    al = mom_rd8(ss + si); si++;
    if (al == 0xff) goto L_12292;
    dh = al;
    dl = mom_rd8(ss + si); si++;
    dx = (u16)(((u16)dh << 8) | dl);
    if (dh & 0x80) goto L_122d5;

    /* opaque */
L_12233:
    bx = cs_rd16(0xc);
    if (bx == 0) goto L_12259;
    cx = mom_rd8(ss + si + 1);
    bx = (u16)(bx - cx);
    if (bx == 0 || (s16)bx < 0) goto L_122b6;
    al = mom_rd8(ss + si); si++;
    cx = al;
    bx = (u16)(bx - cx);
    if ((s16)bx < 0) goto L_122c1;
    si++;
    si = (u16)(si + cx);
    dx = (u16)(dx - 2 - cx);
    if (dx != 0) goto L_12233;
    goto L_12292;
L_12259:
    bx = cs_rd16(0x10);
L_1225e:
    cx = mom_rd8(ss + si + 1);
L_12263:
    bx = (u16)(bx - cx);
    cx = bmp_rows_to_bytes((u8)cx);
    di = (u16)(di + cx);
    al = mom_rd8(ss + si); si++;
    cx = al;
    dx = (u16)(dx - 2 - cx);
L_12284:
    bx--;
    if ((s16)bx < 0) goto L_122ad;
    al = mom_rd8(ss + si); si++;
    if (al >= 0xe8) goto L_12543;
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    if (--cx) goto L_12284;
    if ((s16)dx >= 1) goto L_1225e;
    goto L_12292;
L_122ad:
    si = (u16)(si + cx);
    if ((s16)dx >= 1) goto L_1225e;
    goto L_12292;
L_122b6:
    bx = (u16)-(s16)bx;
    cx = bx;
    bx = cs_rd16(0x10);
    goto L_12263;
L_122c1:
    si++;
    dx = (u16)(dx - 2 - cx);
    si = (u16)(si + bx + cx);
    bx = (u16)-(s16)bx;
    cx = bx;
    bx = cs_rd16(0x10);
    goto L_12284;

    /* transparent */
L_122d5:
    dx &= 0x7fff;
    bx = cs_rd16(0xc);
L_122e0:
    if (bx == 0) goto L_12343;
    cx = mom_rd8(ss + si + 1);
    bx = (u16)(bx - cx);
    if ((s16)bx < 0) goto L_12328;
    al = mom_rd8(ss + si); si++;
    cx = al;
    si++;
    dx = (u16)(dx - 2 - cx);
L_122f4:
    al = mom_rd8(ss + si); si++;
    if (al >= 0xe0) goto L_12311;
    bx--;
    if ((s16)bx < 0) goto L_12305;
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    if (--cx) goto L_122f4;
    if ((s16)dx >= 1) goto L_122e0;
    goto L_12292;
L_12305:
    cx = (u16)(cx + bx);
    bx = cs_rd16(0x10);
    bx--;
    cx++;
    goto L_12376;
L_12311:
    al = (u8)((al & 0x1f) + 1);
    si++;
    bx = (u16)(bx - al);
    if ((s16)bx < 0) goto L_12334;
    if (--cx) goto L_122f4;
    if ((s16)dx >= 1) goto L_122e0;
    goto L_12292;
L_12328:
    bx = (u16)-(s16)bx;
    cx = bx;
    bx = cs_rd16(0x10);
    goto L_1234d;
L_12334:
    si--;
    al = mom_rd8(ss + si); si++;
    outer = cx;
    bx = (u16)-(s16)bx;
    cx = bx;
    bx = cs_rd16(0x10);
    goto L_1238f;
L_12343:
    bx = cs_rd16(0x10);
L_12348:
    cx = mom_rd8(ss + si + 1);
L_1234d:
    bx = (u16)(bx - cx);
    cx = bmp_rows_to_bytes((u8)cx);
    di = (u16)(di + cx);
    al = mom_rd8(ss + si); si++;
    cx = al;
    dx = (u16)(dx - 2 - cx);
L_1236e:
    bx--;
    if ((s16)bx < 0) goto L_123bf;
    al = mom_rd8(ss + si); si++;
    if (al >= 0xe0) goto L_12384;
L_12376:
    if (al >= 0xe8) goto L_12655;
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    if (--cx) goto L_1236e;
    if ((s16)dx >= 1) goto L_12348;
    goto L_12292;
L_12384:
    al = (u8)((al & 0x1f) + 1);
    outer = cx;
    cx = al;
    al = mom_rd8(ss + si); si++;
    bx++;
    if (al >= 0xe8) goto L_12680;
L_1238f:
    bx--;
    if ((s16)bx < 0) goto L_123bc;
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    if (--cx) goto L_1238f;
    cx = outer;
    if (--cx) goto L_1236e;
    if ((s16)dx >= 1) goto L_12348;
    goto L_12292;
L_123bc:
    cx = outer;
    cx--;
    cx--;
L_123bf:
    si = (u16)(si + cx);
    if ((s16)dx >= 1) goto L_12348;
    goto L_12292;

L_12543:
    {
        u16 block = (u16)(((u16)(al - 0xe8) << 4) + NRD16(0xa7da));
        al = mom_rd8(((unsigned)block << 4) + vga_rd8(es, di));
    }
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    if (--cx) goto L_12284;
    if ((s16)dx >= 1) goto L_1225e;
    goto L_12292;

L_12655:
    {
        u16 block = (u16)(((u16)(al - 0xe8) << 4) + NRD16(0xa7da));
        al = mom_rd8(((unsigned)block << 4) + vga_rd8(es, di));
    }
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    if (--cx) goto L_1236e;
    if ((s16)dx >= 1) goto L_12348;
    goto L_12292;

L_12680:
    {
        u16 block = (u16)(((u16)(al - 0xe8) << 4) + NRD16(0xa7da));
        for (;;) {
            bx--;
            if ((s16)bx < 0) goto L_12646;
            al = vga_rd8(es, di);
            al = mom_rd8(((unsigned)block << 4) + al);
            vga_wr8(es, di, al);
            di = (u16)(di + 0x50);
            if (--cx) continue;
            break;
        }
    }
    cx = outer;
    if (--cx) goto L_1236e;
    if ((s16)dx >= 1) goto L_12348;
    goto L_12292;

L_12646:
    cx = outer;
    cx--;
    cx--;
    si = (u16)(si + cx);
    if ((s16)dx >= 1) goto L_12348;
    goto L_12292;

L_12292:
    di = saved_di;
    cs_wr16(0x12, (u16)(cs_rd16(0x12) - 1));
    if (cs_rd16(0x12) == 0) return 0;
    {
        u16 cl = (u16)(((ah & 0xf0) + 0x10) & 0xff);
        ah = (u16)((ah & 0x0f) << 1);
        if (ah >= 9) { cl = 0; ah = 1; di = (u16)(di + 1); }
        ah |= cl;
    }
    goto L_12208;
}
