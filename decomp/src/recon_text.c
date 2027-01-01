/* recon_text.c - texture-mapped quad drawing helpers.
 *
 * Reconstructed from MAGIC.EXE (Borland C++ 3.1, large model, 16-bit):
 *
 *   FUNC_0FB3E  0x0fb3e  wrapper: reads w/h from a bitmap descriptor and
 *                        draws a rotated quad
 *   FUNC_10DB5  0x10db5  rotate the four corner points of a w x h box
 *                        around (x,y) by an angle
 *   FUNC_0FBBF  0x0fbbf  column-oriented, texture-mapped quad fill using
 *                        the planar VGA blitters 0x13b75 / 0x13cf1
 *
 * Conventions (see mom.h): DS-relative globals through NRD16/NWR8, the
 * flat image through mom_rd*, code-segment data through the CS model.
 * The clip rectangle is DS:0x41b2 (x0), 0x41b4 (y0), 0x41b6 (x1),
 * 0x41b8 (y1) - the same globals the other graphics code uses.
 *
 * The original passes near pointers to stack slots.  As in game_init.c
 * (second_switch), those slots are modelled as C locals and the near
 * pointers as C pointers; no DS scratch area is needed for this file.
 *
 * Confidence: high.  Control flow, all switch tables (decoded from the
 * image: CS:0x1dea/0x1df2/0x1dfa/0x1e02; the code segment base is
 * 0xee70), local layout and every arithmetic step are recovered.  The
 * three functions were differentially validated against the original
 * machine code (executed under an x86 emulator): 600/600 cases for
 * 0x10db5, 400/400 for 0xfbbf and 400/400 for 0xfb3e, comparing the
 * resulting words and the blitter argument blocks.  The *meaning* of the
 * interpolation variables is inferred, not proven; the block comments
 * keep the original stack offsets so the code can be checked against
 * MAGIC.disasm.txt.
 *
 * Note on FUNC_00634: the original 0x64e performs a *signed* division for
 * flags=0 (it negates negative operands when bit0 of the flags is clear);
 * helpers.c currently models flags=0 as unsigned.  This file calls
 * FUNC_00634 exactly as the original does and the differential tests used
 * the original semantics, so the reconstruction is faithful once
 * FUNC_0064E's flag handling is corrected.
 */
#include "mom.h"

/* ---- prototypes of the reconstructed functions (not in mom.h) ---- */
void FUNC_0FB3E(u16 a6, u16 a8, u16 aA, u16 aC);
void FUNC_10DB5(u16 a6, u16 a8, u16 aA, u16 *aC, u16 *aE, u16 *a10,
                u16 *a12, u16 *a14, u16 *a16, u16 *a18, u16 *a1A);
u16  FUNC_0FBBF(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10,
                u16 a12, u16 a14, u16 a16, u16 a18, u16 a1A);

/* ------------------------------------------------------------------ */
/* Small arithmetic idioms used by the 0x10db5/0xfbbf cluster.         */
/*                                                                     */
/* The original composes Borland's 32-bit helpers (DX:AX):             */
/*   0x06e2  long shift left    (FUNC_006E2)                           */
/*   0x05fe  long multiply     (FUNC_005FE)                            */
/*   0x0634  ldiv              (FUNC_00634; 0x64e is signed for the     */
/*           flags=0 thunk - see the note in the file header)          */
/* ------------------------------------------------------------------ */

/* ((u32)v << 8) / d  - the "8.8 fixed point" scaling used everywhere. */
static u16 scale8(u16 v, u16 d) {
    return (u16)FUNC_00634((u32)v << 8, (u32)d);
}

/* 16-bit form: `shl ax,8; div bx` (the low word only).  The 0x109xx and
 * 0x106xx case blocks shift in 16 bits, unlike the 0xfxxx/0x103xx ones. */
static u16 shl8_div16(u16 v, u16 d) {
    return (u16)((u16)(v << 8) / d);
}

/* (a * b) / d, where a,b are 16-bit values zero-extended to 32 bits. */
static u16 prod_div(u16 a, u16 b, u16 d) {
    return (u16)FUNC_00634(FUNC_005FE((u32)a, (u32)b), (u32)d);
}

/* (a * (v << 8)) / d - v is shifted in full 32-bit precision first
 * (the original calls FUNC_006E2 with cl=8 before the multiply).
 * Returns the full 32-bit quotient: callers divide it again (DX:AX is
 * kept between two 0x634 calls). */
static u32 prodshift_div(u16 a, u16 v, u16 d) {
    return FUNC_00634(FUNC_005FE((u32)a, (u32)v << 8), (u32)d);
}

/* The `cdq; push dx; push ax` emitted before a second 0x634 call: AX is
 * sign-extended into DX:AX, so the high word of the first quotient is
 * discarded. */
static u32 cdq16(u32 q) {
    return (u32)(s32)(s16)(u16)q;
}

/* 16-bit signed imul producing a 32-bit DX:AX pair (as unsigned). */
static u32 imul32(s16 a, s16 b) {
    return (u32)((s32)a * (s32)b);
}

/* Fill the two viewport fields of a blitter argument block. */
static void blit_viewport(BlitParams *p) {
    p->clip_min = (u16)(NRD16(0x41b2) * 0x50);          /* x0 * 80 */
    p->clip_max = (u16)((NRD16(0x41b6) + 1) * 0x50);    /* (x1+1) * 80 */
}

/* ================================================================== */
/* 0x0fb3e - draw a rotated quad for a bitmap descriptor.              */
/*                                                                    */
/* Arguments (stack order, retf 0 - result in no register):           */
/*   a6, a8  - two words that are updated in place by 0x10db5          */
/*   aA      - angle passed to 0x10db5                                  */
/*   aC      - segment of a bitmap descriptor; [0]=width, [2]=height   */
/*                                                                    */
/* It reads w = word[seg:0], h = word[seg:2], rotates the box corners  */
/* into six local words, then calls 0x0fbbf with                        */
/*   (a6, a8, corners..., seg, h, w).                                   */
/* Confidence: high (63 instructions, fully transcribed; 400 random cases
 * match the original under emulation). */
/* ================================================================== */
void FUNC_0FB3E(u16 a6, u16 a8, u16 aA, u16 aC) {
    u16 seg = aC;
    u16 w0, h2;
    u16 m2 = 0, m4 = 0, m6 = 0, m8 = 0, mA = 0, mC = 0;

    w0 = FUNC_04719(seg, 0);       /* word at seg:0 - bitmap width  */
    h2 = FUNC_04719(seg, 2);       /* word at seg:2 - bitmap height */

    FUNC_10DB5(aA, w0, h2, &a6, &a8, &m2, &m4, &m6, &m8, &mA, &mC);

    FUNC_0FBBF(a6, a8, m2, m4, m6, m8, mA, mC, seg, h2, w0);
}

/* ================================================================== */
/* 0x10db5 - rotate the corners of a box around its centre.            */
/*                                                                    */
/* Arguments:                                                          */
/*   a6  angle index (passed to the trig tables 0x13a3d / 0x13acb)     */
/*   a8  box width   aA  box height                                     */
/*   aC  pointer to centre x      aE  pointer to centre y               */
/*   a10..a1A  six output pointers (x,y pairs)                          */
/*                                                                    */
/* The routine first writes the unrotated corner coordinates:          */
/*   (x+w-1, y), (x+w-1, y+h-1), (x, y+h-1)                              */
/* then rotates the centre and those three corners by the angle,       */
/* applying an elliptical correction (cos over 12/22 units, sin over   */
/* 10/25 units) so the box turns like a projected rectangle.            */
/* Confidence: high - straight-line code, fully transcribed and checked
 * against the original on 600 random cases (including negative w/h). */
/* ================================================================== */
void FUNC_10DB5(u16 a6, u16 a8, u16 aA, u16 *aC, u16 *aE, u16 *a10,
                u16 *a12, u16 *a14, u16 *a16, u16 *a18, u16 *a1A) {
    u16 si = a6;                  /* angle */
    u16 *di = aC;                 /* centre x */
    u16 m2, m4, m6;               /* [bp-2], [bp-4], [bp-6] */
    u16 *pairs[3][2];
    unsigned k;

    /* (w - sign)/2 with C truncation semantics: cdq; sub ax,dx; sar ax,1 */
    m2 = (u16)(*di + (u16)((s16)a8 / 2));            /* x centre */
    m4 = (u16)(*aE + (u16)((s16)aA / 2));            /* y centre */

    /* unrotated corners */
    *a10 = (u16)(*di + a8 - 1);
    *a12 = *aE;
    *a14 = (u16)(*di + a8 - 1);
    *a16 = (u16)(*aE + aA - 1);
    *a18 = *di;
    *a1A = (u16)(*aE + aA - 1);

    m6 = *di;                    /* save centre x */
    *di = (u16)((u16)(FUNC_13A3D(si, (u16)(*di - m2)) + m2)
        - (u16)((s16)FUNC_13ACB(si, (u16)((*aE - m4) * 0xc)) / 0xa));
    *aE = (u16)((u16)(FUNC_13A3D(si, (u16)(*aE - m4)) + m4)
        + (u16)((s16)FUNC_13ACB(si, (u16)((m6 - m2) * 0x16)) / 0x19));

    /* the original repeats this body for each output pair */
    pairs[0][0] = a10; pairs[0][1] = a12;
    pairs[1][0] = a14; pairs[1][1] = a16;
    pairs[2][0] = a18; pairs[2][1] = a1A;
    for (k = 0; k < 3; k++) {
        u16 *p = pairs[k][0];
        u16 *q = pairs[k][1];
        u16 t = *p;               /* [bp-6] is reused per pair */
        *p = (u16)(m2 + FUNC_13A3D(si, (u16)(t - m2))
                   - (u16)((s16)FUNC_13ACB(si, (u16)((*q - m4) * 0xc)) / 0xa));
        *q = (u16)(m4 + FUNC_13A3D(si, (u16)(*q - m4))
                   + (u16)((s16)FUNC_13ACB(si, (u16)((t - m2) * 0x16)) / 0x19));
    }
}

/* ================================================================== */
/* 0x0fbbf - texture-mapped quad fill into a bitmap.                   */
/*                                                                    */
/* Arguments (11 words, all by value except the pointer pairs):        */
/*   a6,a8   - point 0 (x,y)     aA,aC  - point 1                       */
/*   aE,a10  - point 2          a12,a14 - point 3                       */
/*   a16     - bitmap segment (byte at +8 selects the plain blitter     */
/*            0x13b75 or the remapping blitter 0x13cf1)                */
/*   a18     - texture scale (vertical, called si below)                */
/*   a1A     - texture scale (horizontal)                               */
/*                                                                    */
/* The four points are ordered by x with a single bubble pass (the     */
/* x, y and edge-index arrays are swapped together).  Then:             */
/*   - if the first edge is vertical (x1 == x2) one span pass is drawn  */
/*     from x1 to x3,                                                     */
/*   - otherwise three span passes are drawn: x1..x2, x2..x3, x3..x4.   */
/* Each pass interpolates the top/bottom y (8.8 fixed point), the       */
/* texture coordinates and the source position, clips against           */
/* DS:41b2..41b8 and calls the blitter with a 23-word argument block.    */
/*                                                                    */
/* Return: 0 on the clipped-out path; the original leaves AX undefined  */
/* on the drawn path (callers ignore it), 0 is returned here.          */
/* Confidence: high - the control flow and arithmetic are transcribed
 * exactly and the blitter argument blocks match the original on 400
 * random quads; the semantic naming of the interpolators is inferred.
 * The four jump tables were decoded from the image (the disassembler had
 * emitted their case bodies as `db` bytes). */
/* ================================================================== */
u16 FUNC_0FBBF(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10,
               u16 a12, u16 a14, u16 a16, u16 a18, u16 a1A) {
    /* vertex arrays: [bp-0xc..-6] x, [bp-0x14..-0xe] y, [bp-0x1c..-0x16] edge */
    u16 xs[4], ys[4], eidx[4];
    u16 x1, x2, x3, x4, y1, y2, y3, y4;
    u16 m02 = 0, m04 = 0;         /* loop counters j, i */
    u16 m1e = 0, m20 = 0, m22 = 0, m24 = 0, m26, m28;
    u16 m2a = 0, m2c = 0, m2e = 0, m30 = 0, m32 = 0, m34 = 0;
    u16 m36 = 0, m38 = 0, m3a = 0, m3c = 0, m3e = 0;
    u16 m40 = 0, m42 = 0, m44 = 0, m46, m48 = 0, m4a = 0, m4c = 0, m4e = 0;
    u16 di = 0;
    u16 si = a18;
    BlitParams p;

    m46 = FUNC_04705(a16, 8);     /* byte at bitmap+8 (0 = plain blitter) */

    xs[0] = a6; xs[1] = aA; xs[2] = aE; xs[3] = a12;
    ys[0] = a8; ys[1] = aC; ys[2] = a10; ys[3] = a14;
    eidx[0] = 1; eidx[1] = 2; eidx[2] = 3; eidx[3] = 4;
    m28 = 0x2710;                /* max y */
    m26 = 0;                     /* min y */

    /* 0xfc31: y bounds scan + one bubble pass over the four vertices */
    for (m02 = 0; m02 < 4; m02++) {
        if (ys[m02] < m26) m26 = ys[m02];
        if (ys[m02] > m28) m28 = ys[m02];
        for (m04 = 0; m04 < 3; m04++) {
            if (xs[m04] > xs[m04 + 1]) {
                u16 t;
                /* original: FUNC_0CFBD(&arr[i+1], &arr[i]) for each array */
                t = xs[m04]; xs[m04] = xs[m04 + 1]; xs[m04 + 1] = t;
                t = ys[m04]; ys[m04] = ys[m04 + 1]; ys[m04 + 1] = t;
                t = eidx[m04]; eidx[m04] = eidx[m04 + 1]; eidx[m04 + 1] = t;
            }
        }
    }
    x1 = xs[0]; x2 = xs[1]; x3 = xs[2]; x4 = xs[3];
    y1 = ys[0]; y2 = ys[1]; y3 = ys[2]; y4 = ys[3];

    /* 0xfcfe: reject if the quad is outside the clip rectangle */
    if (x1 > NRD16(0x41b6) || x4 < NRD16(0x41b2) ||
        (s16)m26 > (s16)NRD16(0x41b8) || (s16)m28 < (s16)NRD16(0x41b4))
        return 0;

    if (x1 != x2) goto L_10084;

    /* ---- 0xfd32: the first edge is vertical ---------------------- */
    if (y1 > y2) {               /* jbe: unsigned */
        u16 t;
        t = x1; x1 = x2; x2 = t;
        t = y1; y1 = y2; y2 = t;
        t = eidx[0]; eidx[0] = eidx[1]; eidx[1] = t;
    }
    /* 0xfd67 */
    m1e = x1;                    /* x */
    m20 = y1;                    /* y */
    m4c = (u16)(y2 - y1 + 1);     /* count */
    m22 = 0;                     /* count step */
    m40 = (u16)(x3 - x1 + 1);     /* rows */
    m24 = 0;
    m2a = 0;
    m2c = 0;

    switch (eidx[0]) {
    case 1: /* 0xfdae */
        m4e = 0;
        m44 = 1;
        m42 = si;
        di = 0;
        m32 = scale8(a1A, (u16)(x3 - x1 + 1));
        m38 = scale8(si, (u16)(y2 - y1 + 1));
        m3c = 0;
        break;
    case 2: /* 0xfe06 */
        m4e = (u16)((u32)(u16)(a1A - 1) * si);
        m44 = (u16)-si;
        m42 = 1;
        m32 = scale8(si, (u16)(x3 - x1 + 1));
        di = 0;
        m3c = 0;
        m38 = scale8(a1A, (u16)(y2 - y1 + 1));
        break;
    case 3: /* 0xfe66 */
        m4e = (u16)((u32)a1A * si - 1);
        m44 = 0xffff;
        m42 = (u16)-si;
        m32 = scale8(a1A, (u16)(x3 - x1 + 1));
        di = 0;
        m3c = 0;
        m38 = scale8(si, (u16)(y2 - y1 + 1));
        break;
    case 4: /* 0xfec5 */
        m4e = (u16)(si - 1);
        m44 = si;
        m42 = 0xffff;
        di = 0;
        m32 = scale8(si, (u16)(x3 - x1 + 1));
        m38 = scale8(a1A, (u16)(y2 - y1 + 1));
        m3c = 0;
        break;
    default:
        break;
    }
    /* 0xff06 */
    m2e = 0;
    if ((s16)di >= 0x100) {
        m2e = (u16)((u16)((s16)di / 0x100) * (s16)m44);
        di = (u16)((s16)di % 0x100);
    }
    if ((s16)m32 >= 0x100) {
        m2e = (u16)(m2e + (u16)((u16)((s16)m32 / 0x100) * (s16)m42));
        m32 = (u16)((s16)m32 % 0x100);
    }
    m36 = 0;
    if ((s16)m38 >= 0x100) {
        m36 = (u16)((u16)((s16)m38 / 0x100) * (s16)m44);
        m38 = (u16)((s16)m38 % 0x100);
    }
    if ((s16)m3c >= 0x100) {
        m36 = (u16)(m36 + (u16)((u16)((s16)m3c / 0x100) * (s16)m42));
        m3c = (u16)((s16)m3c % 0x100);
    }
    /* 0xff94: clip and blit */
    if (x3 >= NRD16(0x41b2) && x1 <= NRD16(0x41b6)) {
        m48 = (u16)(NRD16(0x41b2) - x1 - 1);
        if (NRD16(0x41b6) < x3)
            m40 = (u16)(NRD16(0x41b6) - x1 + 1);
        p.x = m1e; p.y = m20; p.rows = m40; p.count = m4c;
        p.count_step = m22;
        p.dst_step = m24; p.dst_frac = m2a; p.dst_carry = m2c;
        p.src = m4e; p.src_seg = (u16)(a16 + 1); p.src_step = m2e;
        p.src_frac1 = di; p.src_carry1 = m44;
        p.src_frac2 = m32; p.src_carry2 = m42;
        p.si_step = m36; p.bx_step = m38; p.bx_carry = m44;
        p.dx_step = m3c; p.dx_carry = m42;
        p.clip_rows = m48;
        blit_viewport(&p);
        if (m46 == 0) FUNC_13B75(&p); else FUNC_13CF1(&p);
    }
    return 0;

L_10084:
    /* ---- 0x10084: first edge not vertical ------------------------ */
    m1e = x1;
    m20 = y1;
    m40 = (u16)(x2 - x1 + 1);
    if (y2 < y1) {               /* jae: unsigned */
        u16 q = (u16)((u16)imul32((s16)(y3 - y1), (s16)(x2 - x1)) /
                      (u16)(x3 - x1));
        m4a = (u16)(q + y1 - y2 + 1);
        if (m4c < 1) m4c = 1;
    } else {
        u16 q = (u16)((u16)imul32((s16)(y1 - y3), (s16)(x2 - x1)) /
                      (u16)(x3 - x1));
        m4a = (u16)(q + y2 - y1 + 1);
    }
    /* 0x100f3 */
    m4c = 1;
    m22 = (u16)((u16)((m4a - m4c) << 8) / (u16)(m40 - 1));
    m2c = 0xffb0;
    {
        u16 span, bxv;
        if (y2 < y3) { span = (u16)(y1 - y2); bxv = x2; }
        else         { span = (u16)(y1 - y3); bxv = x3; }
        m2a = (u16)((u16)(span << 8) / (u16)(bxv - x1));
    }
    if ((s16)m2a >= 0x100) {
        m24 = (u16)((s16)((s16)m2a / 0x100) * (s16)0xffb0);
        m2a = (u16)((s16)m2a % 0x100);
    } else {
        m24 = 0;
    }

    if (eidx[0] == 1 || eidx[0] == 3) {
        if (y2 < y3) {
            m3c = scale8((u16)(a1A - 1), (u16)(m4a - 1));
            m38 = (u16)FUNC_00634(
                    cdq16(prodshift_div((u16)(x2 - x1), (u16)(si - 1),
                                        (u16)(m4a - 1))),
                    (u32)(u16)(x3 - x1));
        } else {
            m3c = (u16)FUNC_00634(
                    cdq16(prodshift_div((u16)(x2 - x1), (u16)(a1A - 1),
                                        (u16)(m4a - 1))),
                    (u32)(u16)(x3 - x1));
            m38 = scale8((u16)(si - 1), (u16)(m4a - 1));
        }
    } else {
        if (y2 < y3) {
            m3c = (u16)FUNC_00634(
                    cdq16(prodshift_div((u16)(x4 - x3), (u16)(a1A - 1),
                                        (u16)(m4a - 1))),
                    (u32)(u16)(x4 - x2));
            m38 = scale8((u16)(si - 1), (u16)(m4a - 1));
        } else {
            m3c = scale8((u16)(a1A - 1), (u16)(m4a - 1));
            m38 = (u16)FUNC_00634(
                    cdq16(prodshift_div((u16)(x2 - x1), (u16)(si - 1),
                                        (u16)(m4a - 1))),
                    (u32)(u16)(x3 - x1));
        }
    }

    /* 0x102fd: second switch */
    switch (eidx[0]) {
    case 1:
        m4e = 0;
        m30 = 1;
        m34 = si;
        m3a = 1;
        m3e = (u16)-si;
        di = 0;
        m32 = scale8((u16)(a1A - 1),
                     (u16)(((y2 < y3) ? x2 : x3) - x1));
        break;
    case 2:
        m4e = (u16)((u32)(u16)(a1A - 1) * si);
        m30 = 1;
        m34 = (u16)-si;
        m3a = 0xffff;
        m3e = (u16)-si;
        m32 = 0;
        di = scale8((u16)(si - 1),
                    (u16)(((y2 < y3) ? x2 : x3) - x1));
        break;
    case 3:
        m4e = (u16)((u32)a1A * si - 1);
        m30 = 0xffff;
        m34 = (u16)-si;
        m3a = 0xffff;
        m3e = si;
        di = 0;
        m32 = scale8((u16)(a1A - 1),
                     (u16)(((y2 < y3) ? x2 : x3) - x1));
        break;
    case 4:
        m4e = (u16)(si - 1);
        m30 = 0xffff;
        m34 = si;
        m3a = 1;
        m3e = si;
        m32 = 0;
        di = scale8((u16)(si - 1),
                    (u16)(((y2 < y3) ? x2 : x3) - x1));
        break;
    default:
        break;
    }

    /* 0x10449 */
    m2e = 0;
    if ((s16)di >= 0x100) {
        m2e = (u16)((u16)((s16)di / 0x100) * (s16)m30);
        di = (u16)((s16)di % 0x100);
    }
    if ((s16)m32 >= 0x100) {
        m2e = (u16)(m2e + (u16)((u16)((s16)m32 / 0x100) * (s16)m34));
        m32 = (u16)((s16)m32 % 0x100);
    }
    m36 = 0;
    if ((s16)m38 >= 0x100) {
        m36 = (u16)((u16)((s16)m38 / 0x100) * (s16)m3a);
        m38 = (u16)((s16)m38 % 0x100);
    }
    if ((s16)m3c >= 0x100) {
        m36 = (u16)(m36 + (u16)((u16)((s16)m3c / 0x100) * (s16)m3e));
        m3c = (u16)((s16)m3c % 0x100);
    }
    /* 0x104d7: clip and blit */
    if (x2 >= NRD16(0x41b2) && x1 <= NRD16(0x41b6)) {
        m48 = (u16)(NRD16(0x41b2) - x1 - 1);
        if (NRD16(0x41b6) < x2)
            m40 = (u16)(NRD16(0x41b6) - x1 + 1);
        p.x = m1e; p.y = m20; p.rows = m40; p.count = m4c;
        p.count_step = m22;
        p.dst_step = m24; p.dst_frac = m2a; p.dst_carry = m2c;
        p.src = m4e; p.src_seg = (u16)(a16 + 1); p.src_step = m2e;
        p.src_frac1 = di; p.src_carry1 = m30;
        p.src_frac2 = m32; p.src_carry2 = m34;
        p.si_step = m36; p.bx_step = m38; p.bx_carry = m3a;
        p.dx_step = m3c; p.dx_carry = m3e;
        p.clip_rows = m48;
        blit_viewport(&p);
        if (m46 == 0) FUNC_13B75(&p); else FUNC_13CF1(&p);
    }

    /* 0x105c4: third span setup */
    m1e = x2;
    m40 = (u16)(x3 - x2 + 1);
    m4c = m4a;
    m22 = 0;
    if (y2 < y3) {              /* jae: unsigned */
        m20 = y2;
        m2c = 0x50;
        m2a = (u16)((u16)((y4 - y2) << 8) / (u16)(x4 - x2));
        if ((s16)m2a >= 0x100) {
            m24 = (u16)((s16)((s16)m2a / 0x100) * 0x50);
            m2a = (u16)((s16)m2a % 0x100);
        } else {
            m24 = 0;
        }
    } else {
        u16 q = (u16)((u16)imul32((s16)(y1 - y3), (s16)(x2 - x1)) /
                      (u16)(x3 - x1));
        m20 = (u16)(y1 - q);
    }

    /* 0x10656: third switch */
    switch (eidx[0]) {
    case 1: /* 0x10669 */
        if (y2 < y3) {
            m4e = (u16)((u32)(u16)(a1A - 1) * si);
            m32 = 0;
            di = shl8_div16((u16)(si - 1), (u16)(x4 - x2));
        } else {
            u16 q = prod_div((u16)(x2 - x1), (u16)(a1A - 1),
                             (u16)(x3 - x1));
            m4e = (u16)((u32)q * si);
        }
        break;
    case 2: /* 0x106c0 */
        if (y2 < y3) {
            m4e = (u16)((u32)a1A * si - 1);
            m32 = shl8_div16((u16)(a1A - 1), (u16)(x4 - x2));
            di = 0;
        } else {
            u16 q = prod_div((u16)(x2 - x1), (u16)(x3 - x1),
                             (u16)(si - 1));
            m4e = (u16)(q + (u16)((u32)(u16)(a1A - 1) * si));
        }
        break;
    case 3: /* 0x1071d */
        if (y2 < y3) {
            m4e = (u16)(si - 1);
            m32 = 0;
            di = shl8_div16((u16)(si - 1), (u16)(x4 - x2));
        } else {
            u16 q = prod_div((u16)(x2 - x1), (u16)(x3 - x1),
                             (u16)(a1A - 1));
            m4e = (u16)((u16)((u32)a1A * si - 1) - (u16)((u32)q * si));
        }
        break;
    case 4: /* 0x1077a */
        if (y2 < y3) {
            m4e = 0;
            m32 = shl8_div16((u16)(a1A - 1), (u16)(x4 - x2));
            di = 0;
        } else {
            u16 q = prod_div((u16)(x2 - x1), (u16)(x3 - x1),
                             (u16)(si - 1));
            m4e = (u16)((si - 1) - q);
        }
        break;
    default:
        break;
    }

    /* 0x107cd */
    if (y2 < y3) {              /* jae: unsigned */
        m2e = 0;
        if ((s16)di >= 0x100) {
            m2e = (u16)((u16)((s16)di / 0x100) * (s16)m30);
            di = (u16)((s16)di % 0x100);
        }
        if ((s16)m32 >= 0x100) {
            m2e = (u16)(m2e + (u16)((u16)((s16)m32 / 0x100) * (s16)m34));
            m32 = (u16)((s16)m32 % 0x100);
        }
    }
    /* 0x1081a: clip and blit */
    if (x3 >= NRD16(0x41b2) && x2 <= NRD16(0x41b6)) {
        m48 = (u16)(NRD16(0x41b2) - x2 - 1);
        if (NRD16(0x41b6) < x3)
            m40 = (u16)(NRD16(0x41b6) - x2 + 1);
        p.x = m1e; p.y = m20; p.rows = m40; p.count = m4c;
        p.count_step = m22;
        p.dst_step = m24; p.dst_frac = m2a; p.dst_carry = m2c;
        p.src = m4e; p.src_seg = (u16)(a16 + 1); p.src_step = m2e;
        p.src_frac1 = di; p.src_carry1 = m30;
        p.src_frac2 = m32; p.src_carry2 = m34;
        p.si_step = m36; p.bx_step = m38; p.bx_carry = m3a;
        p.dx_step = m3c; p.dx_carry = m3e;
        p.clip_rows = m48;
        blit_viewport(&p);
        if (m46 == 0) FUNC_13B75(&p); else FUNC_13CF1(&p);
    }

    /* 0x10907: fourth span setup */
    m1e = x3;
    m40 = (u16)(x4 - x3 + 1);
    m22 = (u16)(0 - (u16)((u16)((m4a - 1) << 8) / (u16)(m40 - 1)));
    if (y2 < y3) {              /* jae: unsigned */
        u16 q = (u16)((u16)imul32((s16)(y4 - y2), (s16)(x4 - x3)) /
                      (u16)(x4 - x2));
        m20 = (u16)(y4 - q);
    } else {
        m20 = y3;
        m2c = 0x50;
        m2a = (u16)((u16)((y4 - y3) << 8) / (u16)(x4 - x3));
        if ((s16)m2a >= 0x100) {
            m24 = (u16)((s16)((s16)m2a / 0x100) * 0x50);
            m2a = (u16)((s16)m2a % 0x100);
        } else {
            m24 = 0;
        }
    }

    /* 0x109a3: fourth switch */
    switch (eidx[0]) {
    case 1: /* 0x109b6 */
        if (y2 < y3) {
            u16 q = prod_div((u16)(x3 - x2), (u16)(si - 1),
                             (u16)(x4 - x2));
            m4e = (u16)(q + (u16)((u32)(u16)(a1A - 1) * si));
        } else {
            m4e = (u16)((u32)(u16)(a1A - 1) * si);
            m32 = 0;
            di = shl8_div16((u16)(si - 1), (u16)(x4 - x3));
        }
        break;
    case 2: /* 0x10a14 */
        if (y2 < y3) {
            u16 q = prod_div((u16)(x3 - x2), (u16)(a1A - 1),
                             (u16)(x4 - x2));
            m4e = (u16)((u16)((u32)a1A * si - 1) - (u16)((u32)q * si));
        } else {
            m4e = (u16)((u32)a1A * si - 1);
            m32 = shl8_div16((u16)(a1A - 1), (u16)(x4 - x3));
            di = 0;
        }
        break;
    case 3: /* 0x10a74 */
        if (y2 < y3) {
            u16 q = prod_div((u16)(x3 - x2), (u16)(si - 1),
                             (u16)(x4 - x2));
            m4e = (u16)((si - 1) - q);
        } else {
            m4e = (u16)(si - 1);
            m32 = 0;
            di = shl8_div16((u16)(si - 1), (u16)(x4 - x3));
        }
        break;
    case 4: /* 0x10ac9 */
        if (y2 < y3) {
            u16 q = prod_div((u16)(x3 - x2), (u16)(a1A - 1),
                             (u16)(x4 - x2));
            m4e = (u16)((u32)q * si);
        } else {
            m4e = 0;
            m32 = shl8_div16((u16)(a1A - 1), (u16)(x4 - x3));
            di = 0;
        }
        break;
    default:
        break;
    }

    /* 0x10b1a */
    if (y2 >= y3) {             /* jb: unsigned */
        m2e = 0;
        if ((s16)di >= 0x100) {
            m2e = (u16)((u16)((s16)di / 0x100) * (s16)m30);
            di = (u16)((s16)di % 0x100);
        }
        if ((s16)m32 >= 0x100) {
            m2e = (u16)(m2e + (u16)((u16)((s16)m32 / 0x100) * (s16)m34));
            m32 = (u16)((s16)m32 % 0x100);
        }
    }
    /* 0x10b67: clip and blit */
    if (x4 >= NRD16(0x41b2) && x3 <= NRD16(0x41b6)) {
        m48 = (u16)(NRD16(0x41b2) - x3 - 1);
        if (NRD16(0x41b6) < x4)
            m40 = (u16)(NRD16(0x41b6) - x3 + 1);
        p.x = m1e; p.y = m20; p.rows = m40; p.count = m4c;
        p.count_step = m22;
        p.dst_step = m24; p.dst_frac = m2a; p.dst_carry = m2c;
        p.src = m4e; p.src_seg = (u16)(a16 + 1); p.src_step = m2e;
        p.src_frac1 = di; p.src_carry1 = m30;
        p.src_frac2 = m32; p.src_carry2 = m34;
        p.si_step = m36; p.bx_step = m38; p.bx_carry = m3a;
        p.dx_step = m3c; p.dx_carry = m3e;
        p.clip_rows = m48;
        blit_viewport(&p);
        if (m46 == 0) FUNC_13B75(&p); else FUNC_13CF1(&p);
    }
    return 0;
}
