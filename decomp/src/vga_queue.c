/* 0x14648 / 0x148CB - the graphics command queue at DS:0x43b2.
 *
 * 0x14648 captures rectangular VRAM data into the queue:
 *   queue[0] = source offset, queue[1] = plane count, queue[2] = row count,
 *   then one word per (plane, row) read from the video segment.
 * 0x148CB plays the queue back, writing words to VRAM across four planes
 *   (sequencer plane mask 1,2,4,8 via port 3c4/3c5).
 *
 * Both are guarded by DS:0x438a / 0x43a8 (capture) and DS:0x438c (restore).
 * Confidence: medium-high - the register programming and loop structure are
 * intact; only the VRAM backing store is synthetic.
 */
#include "mom.h"

#define QUEUE 0x43b2u

/* page (DS:41c6) -> VGA segment: (page << 10) + 0xa000 */
static u16 video_segment(void) {
    return (u16)(((unsigned)NRD16(0x41c6) << 10) + 0xa000u);
}

void FUNC_14648(u16 arg1, u16 arg2) {
    u16 si, bx, ax, di, start, rows;
    u8 planes, bl, bh;

    if (NRD16(0x438a) == 0) {
        if (NRD16(0x43a8) != 0) return;
        NWR16(0x43a8, 1);
    }

    {
        u16 seg = video_segment();
        si = (u16)(arg1 >> 2);               /* 8a: shr si,1 ; shr si,1 */
        bx = 3;
        ax = (u16)(si + 3);
        if (ax >= 0x50) bx = (u16)(bx - (ax - 0x50));  /* 695: sub ax,50 ; js ; sub bx,ax */
        start = si;
        si = (u16)(si + arg2 * 0x50);        /* 69f: mul cx(50) ; add si,ax */
        di = 0;
        NWR16(QUEUE + di, si); di += 2;      /* source offset */
        NWR16(QUEUE + di, bx); di += 2;      /* plane count */
        planes = (u8)bx;                     /* bp-6 */

        ax = (u16)(arg2 + 0x10);
        bx = 0x10;
        if (ax >= 0xc8) bx = (u16)(0x10 - (ax - 0xc8));
        NWR16(QUEUE + di, bx); di += 2;      /* row count */
        rows = bx;                           /* bp-4 */
        (void)start;

        for (bl = 0; bl < 4; ++bl) {
            u16 s, r;
            vga_out(0x3ce, 0x04);            /* graphics ctrl: read plane select */
            vga_out(0x3cf, bl);
            bh = 0;
            do {
                s = (u16)(start + bh * 2);
                for (r = 0; r < rows; ++r) {
                    NWR16(QUEUE + di, vga_rd16(seg, s));
                    di += 2;
                    s = (u16)(s + 0x4e);
                }
                ++bh;
            } while (bh != planes);
        }
    }
}

void FUNC_148CB(void) {
    u16 base, rows, si, di;
    u8 planes, bl;

    if (NRD16(0x438c) == 0) return;

    si = 0;
    base = NRD16(QUEUE + si); si += 2;       /* bp-2 */
    planes = (u8)NRD16(QUEUE + si); si += 2; /* bp-6 */
    rows = NRD16(QUEUE + si); si += 2;       /* bp-4 */

    {
        u16 seg = video_segment();
        for (bl = 1; bl < 0x10; bl = (u8)(bl << 1)) {
            u8 bh = 0;
            vga_out(0x3c4, 0x02);            /* sequencer: plane mask */
            vga_out(0x3c5, bl);
            do {
                u16 r, d = (u16)(base + bh * 2);
                for (r = 0; r < rows; ++r) {
                    vga_wr16(seg, d, NRD16(QUEUE + si));
                    si += 2;
                    d = (u16)(d + 0x4e);
                }
                ++bh;
            } while (bh != planes);
            (void)di;
        }
    }
}

/* 0x148b0 - copy the 0x258-word table from DS:0x4862 down to DS:0x43B2
 * (the queue's backing area), with DS = ES = the data segment. */
void FUNC_148B0(void) {
    u16 i;
    for (i = 0; i < 0x258; ++i)
        NWR16((u16)(0x43b2 + 2 * i), NRD16((u16)(0x4862 + 2 * i)));
}

/* 0xd595 - save the Mode X screen into a buffer: for each byte column
 * (0x50 of them), each plane 0..3 (GC read-map select) and each of 0xc8
 * rows, read one byte at column + row*0x50 from the video segment and store
 * it sequentially at dst_seg:0. */
void FUNC_0D595(u16 dst_seg) {
    unsigned dst = (unsigned)dst_seg << 4;
    u16 vseg = NRD16(0x41c4);
    u16 di = 0, c, p, r;
    for (c = 0; c < 0x50; ++c) {
        for (p = 0; p < 4; ++p) {
            vga_out(0x3ce, 4);
            vga_out(0x3cf, (u8)p);
            for (r = 0; r < 0xc8; ++r) {
                mom_wr8(dst + di, (u8)vga_rd16(vseg, (u16)(c + r * 0x50)));
                di++;
            }
        }
    }
}

/* 0x147f9 - capture a rectangle of Mode X VRAM into the 0x43B2 command
 * queue: the first words are the start offset and word count, followed by
 * the clipped height and then, for each of the four planes, the words read
 * at plane offsets base + 2*n + 0x50*row. */
void FUNC_147F9(u16 x, u16 y) {
    u16 seg = (u16)((u16)((NRD16(0x41c6) & 0xff) << 8) << 2);
    u16 si = (u16)(x >> 2);
    u16 ax = (u16)(si + 3 - 0x50);
    u16 bx = 3;
    u16 di = 4;
    u16 height, base, planes;
    u8 plane;
    if ((s16)ax >= 0) bx = (u16)(bx - ax);
    si = (u16)(si + y * 0x50);
    seg = (u16)(seg + 0xa000);
    NWR16(0x43b2, si);
    NWR16(0x43b4, bx);
    planes = bx;
    ax = (u16)(y + 0x10 - 0xc8);
    bx = 0x10;
    if ((s16)ax >= 0) bx = (u16)(bx - ax);
    NWR16(0x43b6, bx);
    height = bx;
    base = si;
    vga_out(0x3ce, 4);
    for (plane = 0; plane < 4; ++plane) {
        u16 row;
        vga_out(0x3cf, plane);
        for (row = 0; row < planes; ++row) {
            u16 src = (u16)(base + 2 * row);
            u16 n;
            for (n = 0; n < height; ++n) {
                NWR16((u16)(0x43b2 + di), vga_rd16(seg, src));
                di = (u16)(di + 2);
                src = (u16)(src + 0x50);
            }
        }
    }
}

/* 0x1471b - capture a rectangle of VRAM words into the second queue at
 * DS:0x4862.  Header: {source offset, column count, row count}, then one
 * word per (plane, row); each plane is read with the GC read-map select.
 * The video segment is 0xa000 + ((1 - page) << 10) (the hidden page).
 * Guarded like 0x14648 by DS:0x438a/0x43a8. */
void FUNC_1471B(u16 x, u16 y) {
    u16 si, di, bx, ax, base, rows, columns;
    u16 vseg;
    u8 bl, bh;

    if (NRD16(0x438a) == 0 && NRD16(0x438c) == 0) {
        if (NRD16(0x43a8) != 0) return;
        NWR16(0x43a8, 1);
    }
    vseg = (u16)((((unsigned)(u16)(1 - NRD16(0x41c6))) << 10) + 0xa000u);
    si = (u16)(x >> 2);
    bx = 3;
    ax = (u16)(si + 3);
    ax = (u16)(ax - 0x50);
    if ((s16)ax >= 0) bx = (u16)(3 - ax);
    ax = (u16)(y * 0x50);
    si = (u16)(si + ax);
    base = si;
    di = 0;
    NWR16(0x4862 + di, si); di += 2;
    NWR16(0x4862 + di, bx); di += 2;
    columns = bx;
    ax = (u16)(y + 0x10);
    ax = (u16)(ax - 0xc8);
    bx = 0x10;
    if ((s16)ax >= 0) bx = (u16)(0x10 - ax);
    NWR16(0x4862 + di, bx); di += 2;
    rows = bx;
    bl = 0;
    do {
        vga_out(0x3ce, 4);
        vga_out(0x3cf, bl);
        bh = 0;
        do {
            u16 cx = rows;
            si = (u16)(base + (u16)(bh << 1));
            do {
                NWR16((u16)(0x4862 + di), vga_rd16(vseg, si));
                di += 2;
                si = (u16)(si + 0x50);
            } while (--cx);
            bh++;
        } while (bh != columns);
        bl++;
    } while (bl != 4);
}
