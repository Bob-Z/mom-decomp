/* 0x13B75 - planar VGA column blitter.
 *
 * Draws a column of pixels into the VGA segment (DS:0x41c4, normally 0xA000)
 * with one plane enabled at a time.  The destination byte address is
 *     di = y*80 + (x >> 2)
 * and the enabled plane for the starting column is cs:[0x4386 + (x & 3)],
 * a table of single-bit masks (one-hot per pixel position within the byte;
 * runtime CS data modelled through `dispatch_cs`).
 *
 * For every destination row (outer loop) the plane mask is programmed into
 * the VGA sequencer map-mask register and `count` pixels are read from the
 * source segment walking *down* the screen (di += 0x50 per pixel, i.e. one
 * scanline).  Non-zero source bytes are written when the destination address
 * is inside [clip_min, clip_max).  Source and destination both use 8.8
 * fractional accumulators; the four accumulators at CS:0x419/0x41b/0x41d/
 * 0x41f persist between calls just like the original statics.
 *
 * The argument block is the original stack frame ([bp+6] .. [bp+0x32]);
 * the struct fields are named by offset in BlitParams (see mom.h).
 */
#include "mom.h"

#define BCSW(off) dispatch_cs[(off) / 2]

void FUNC_13B75(const BlitParams *p)
{
    u16 es = NRD16(0x41c4);
    u16 di, si, cx, ah;
    u16 rows = p->rows;

    BCSW(0x42f) = p->clip_rows;
    BCSW(0x431) = p->clip_min;
    BCSW(0x433) = p->clip_max;
    BCSW(0x425) = p->bx_step;
    BCSW(0x427) = p->bx_carry;
    BCSW(0x429) = p->dx_step;
    BCSW(0x42b) = p->dx_carry;
    BCSW(0x42d) = p->si_step;

    vga_out(0x3c4, 0x02);                       /* sequencer: map mask index */
    di = (u16)(p->y * 80u + (p->x >> 2));
    ah = cs_rd8((u16)(0x4386 + (p->x & 3)));    /* starting plane mask */
    si = p->src;
    BCSW(0x419) = 0x80;
    BCSW(0x41d) = 0x80;
    BCSW(0x41f) = 0x80;
    BCSW(0x41b) = (u16)(p->count << 8);         /* high byte = pixel count */

    do {
        u16 saved_di = di, saved_si = si;
        if (BCSW(0x42f) & 0x8000) {             /* negative: draw this row */
            u16 bx = 0, dx = 0;
            cx = (u16)(BCSW(0x41b) >> 8);
            vga_out(0x3c5, (u8)ah);             /* map mask for this column */
            do {
                u8 al = mom_rd8(((unsigned)p->src_seg << 4) + si);
                di++;
                if (al != 0 && di >= BCSW(0x431) && di < BCSW(0x433)) {
                    di--;
                    vga_wr8(es, di, al);
                    di++;
                }
                di = (u16)(di + 0x4f);
                si = (u16)(si + BCSW(0x42d));
                dx = (u16)(dx + BCSW(0x429));
                if (dx >> 8) { dx &= 0xff; si = (u16)(si + BCSW(0x42b)); }
                bx = (u16)(bx + BCSW(0x425));
                if (bx >> 8) { bx &= 0xff; si = (u16)(si + BCSW(0x427)); }
            } while (--cx);
        }
        BCSW(0x42f)--;
        di = saved_di;
        si = saved_si;
        if (--rows == 0) break;
        /* advance to the next column */
        di = (u16)(di + p->dst_step);
        cx = (u16)(BCSW(0x419) + p->dst_frac);
        if (cx >> 8) { cx &= 0xff; di = (u16)(di + p->dst_carry); }
        BCSW(0x419) = cx;
        BCSW(0x41b) = (u16)(BCSW(0x41b) + p->count_step);
        si = (u16)(si + p->src_step);
        cx = (u16)(BCSW(0x41d) + p->src_frac2);
        if (cx >> 8) { cx &= 0xff; si = (u16)(si + p->src_carry2); }
        BCSW(0x41d) = cx;
        cx = (u16)(BCSW(0x41f) + p->src_frac1);
        if (cx >> 8) { cx &= 0xff; si = (u16)(si + p->src_carry1); }
        BCSW(0x41f) = cx;
        ah = (u16)((ah << 1) & 0xff);
        if (ah >= 9) { ah = 1; di++; }          /* next byte every 4 pixels */
    } while (1);
}

/* 0x13CF1 - the colour-remapping variant of FUNC_13B75.
 *
 * The plane mask now carries the plane index in its high nibble (used as the
 * VGA graphics-controller read-map select) and the one-hot write mask in its
 * low nibble.  Source values >= 0xE8 are not written directly: the current
 * pixel is read back from the plane and used as an index into a translation
 * block at DS:0xa7da, where each colour gets a 16-byte paragraph:
 *     segment = [0xa7da] + (value - 0xE8),  byte = [segment:current_pixel]
 * The same I/O ports and stack argument block as FUNC_13B75 are used.
 */
void FUNC_13CF1(const BlitParams *p)
{
    u16 es = NRD16(0x41c4);
    u16 di, si, cx, ah;
    u16 rows = p->rows;

    BCSW(0x42f) = p->clip_rows;
    BCSW(0x431) = p->clip_min;
    BCSW(0x433) = p->clip_max;
    BCSW(0x425) = p->bx_step;
    BCSW(0x427) = p->bx_carry;
    BCSW(0x429) = p->dx_step;
    BCSW(0x42b) = p->dx_carry;
    BCSW(0x42d) = p->si_step;

    di = (u16)(p->y * 80u + (p->x >> 2));
    ah = (u16)(cs_rd8((u16)(0x4386 + (p->x & 3))) | ((p->x & 3) << 4));
    si = p->src;
    BCSW(0x419) = 0x80;
    BCSW(0x41d) = 0x80;
    BCSW(0x41f) = 0x80;
    BCSW(0x41b) = (u16)(p->count << 8);

    do {
        u16 saved_di = di, saved_si = si;
        if (BCSW(0x42f) & 0x8000) {
            u16 bx = 0, dx = 0;
            vga_out(0x3ce, 0x04);
            vga_out(0x3cf, (u8)(ah >> 4));      /* read map select */
            vga_out(0x3c4, 0x02);
            vga_out(0x3c5, (u8)(ah & 0x0f));    /* map mask */
            cx = (u16)(BCSW(0x41b) >> 8);
            vga_out(0x3c5, (u8)ah);
            do {
                u8 al = mom_rd8(((unsigned)p->src_seg << 4) + si);
                di++;
                if (al != 0 && di >= BCSW(0x431) && di < BCSW(0x433)) {
                    di--;
                    if (al >= 0xe8) {          /* re-map through the table */
                        u16 tbl = (u16)(NRD16(0xa7da) + (al - 0xe8));
                        u8 cur = (u8)vga_rd16(es, di);
                        al = mom_rd8(((unsigned)tbl << 4) + cur);
                    }
                    vga_wr8(es, di, al);
                    di++;
                }
                di = (u16)(di + 0x4f);
                si = (u16)(si + BCSW(0x42d));
                dx = (u16)(dx + BCSW(0x429));
                if (dx >> 8) { dx &= 0xff; si = (u16)(si + BCSW(0x42b)); }
                bx = (u16)(bx + BCSW(0x425));
                if (bx >> 8) { bx &= 0xff; si = (u16)(si + BCSW(0x427)); }
            } while (--cx);
        }
        BCSW(0x42f)--;
        di = saved_di;
        si = saved_si;
        if (--rows == 0) break;
        di = (u16)(di + p->dst_step);
        cx = (u16)(BCSW(0x419) + p->dst_frac);
        if (cx >> 8) { cx &= 0xff; di = (u16)(di + p->dst_carry); }
        BCSW(0x419) = cx;
        BCSW(0x41b) = (u16)(BCSW(0x41b) + p->count_step);
        si = (u16)(si + p->src_step);
        cx = (u16)(BCSW(0x41d) + p->src_frac2);
        if (cx >> 8) { cx &= 0xff; si = (u16)(si + p->src_carry2); }
        BCSW(0x41d) = cx;
        cx = (u16)(BCSW(0x41f) + p->src_frac1);
        if (cx >> 8) { cx &= 0xff; si = (u16)(si + p->src_carry1); }
        BCSW(0x41f) = cx;
        {
            u16 cl = (u16)((ah & 0xf0) + 0x10);
            ah = (u16)((ah & 0x0f) << 1);
            if (ah >= 9) { cl = 0; ah = 1; di++; }
            ah |= cl;
        }
    } while (1);
}

/* 0x12fe1 - planar VGA column blit with transparent (0) and remapped
 * (>= 0xe8) source bytes.
 *   mask: AH = plane/map-mask state (high nibble = GC read map, low = map
 *   mask), rows: outer column count, src/dst: offsets, src_seg: source
 *   segment, vseg: VGA segment.
 *   Per pixel: a zero source byte only advances the destination; a byte
 *   >= 0xe8 is translated through the paragraph block at [0xa7da] using
 *   the current destination pixel; otherwise it is written as-is.
 *   The destination advances one scanline (0x50) per pixel; after each
 *   column the plane mask rotates and the bitmap source advances by
 *   CS:0x253.  Pixel count and source stride come from CS:0x24f/0x253.
 */
void FUNC_12FE1(u16 mask_ah, u16 rows, u16 src, u16 dst, u16 src_seg, u16 vseg)
{
    unsigned ss = (unsigned)src_seg << 4;
    u16 di = dst, si = src, bx = rows, ah = mask_ah, cx;

    for (;;) {
        u16 saved;
        vga_out(0x3ce, 4);                 /* GC read map select */
        vga_out(0x3cf, (u8)(ah >> 4));
        vga_out(0x3c4, 2);                 /* sequencer map mask */
        vga_out(0x3c5, (u8)(ah & 0xf));
        saved = di;
        cx = cs_rd16(0x24f);
        do {
            u8 al = mom_rd8(ss + si);
            si = (u16)(si + 1);
            if (al == 0) {
                di = (u16)(di + 0x50);
            } else {
                if (al >= 0xe8) {
                    u16 block = (u16)(((u16)(al - 0xe8) << 4) + NRD16(0xa7da));
                    u8 cur = vga_rd8(vseg, di);
                    al = mom_rd8(((unsigned)block << 4) + cur);
                }
                vga_wr8(vseg, di, al);
                di = (u16)(di + 0x50);
            }
        } while (--cx);
        si = (u16)(si + cs_rd16(0x253));
        di = saved;
        if (--bx == 0) return;
        {
            u16 cl = (u16)((ah & 0xf0) + 0x10);
            ah = (u16)((ah & 0x0f) << 1);
            if (ah >= 9) { cl = 0; ah = 1; di = (u16)(di + 1); }
            ah |= cl;
        }
    }
}

/* 0x12f25 - set up a planar VGA column blit.
 *   a6 = x, a8 = destination row/page index (VGA segment = [0x41c4]+5*a8),
 *   aA = source offset, aC = source segment, aE = column count,
 *   a10 = pixels per column, a12 = source stride.
 *   Programs the sequencer, derives the initial plane mask from the
 *   DS:0x4380 table, then either dispatches to 0x12fe1 (source segment
 *   byte 8 set) or runs the plain transparent blit.
 */
void FUNC_12F25(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12)
{
    u16 es, di, si, bx, cx, ah, bl;
    unsigned ss = (unsigned)aC << 4;

    vga_out(0x3c4, 2);
    es = (u16)((u16)(a8 * 5) + NRD16(0x41c4));
    di = (u16)(a6 >> 2);
    bl = (u16)((a6 & 3) << 4);
    si = (u16)(0x4380 + (a6 & 3));
    ah = (u16)(NRD8(si) | bl);             /* lodsb from DS */
    cs_wr16(0x24f, a10);
    cs_wr16(0x253, a12);
    si = aA;
    bx = aE;
    cx = aC;
    (void)cx;
    if (mom_rd8(ss + 8) != 0) {
        FUNC_12FE1(ah, bx, si, di, aC, es);
        return;
    }
    ah &= 0xf;
    do {
        u16 saved = di;
        vga_out(0x3c5, (u8)ah);
        cx = cs_rd16(0x24f);
        do {
            u8 al = mom_rd8(ss + si);
            si = (u16)(si + 1);
            if (al == 0) {
                di = (u16)(di + 0x50);
            } else {
                vga_wr8(es, di, al);
                di = (u16)(di + 1);
                di = (u16)(di + 0x4f);
            }
        } while (--cx);
        si = (u16)(si + cs_rd16(0x253));
        di = saved;
        ah = (u16)(ah << 1);
        if (ah >= 9) { ah = 1; di = (u16)(di + 1); }
    } while (--bx != 0);
}
