/* Overlay function reconstructions, fourth batch (see recon_ovr.c for the
 * conventions).  Same flat-memory model; far pointers come from near
 * offset/segment global pairs, unresolved cross-segment callees are stubs in
 * stubs.c. */
#include "mom.h"

/* Signed division by five that mirrors the original `imul si; cdq; idiv 5`
 * sequence: the 16-bit product is truncated first, then divided. */
static s16 ovr_div5(s16 v, u16 i) {
    return (s16)((s16)((s16)v * (s16)i) / 5);
}

/* 0x3fdf7 (OVR_10E17) - forward thirteen words to OVR_10E4D: the eight
 * arguments plus a second copy of the first four. */
void OVR_10E17(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10,
               u16 a12, u16 a14, u16 a16) {
    OVR_10E4D(a6, a8, aA, aC, a6, a8, aA, aC, aE, a10, a12, a14, a16);
}

/* 0x3fe2d (OVR_10E4D) - draw five interpolated animation frames of the
 * rectangle (a6,a8)-(aA,aC) toward (a16,a18)-(a1A,a1C), scaled against the
 * start rectangle (aE,a10)-(a12,a14) stored in the 0x905x globals.  When
 * the DS:0x87F6 switch is off the routine only calls 0x19D4; otherwise it
 * captures the screen, saves the rectangle, and for each of the five steps
 * redraws both the interpolated source and the progressively shrunk
 * destination rectangle (the latter through OVR_11208 when enabled),
 * restoring the saved area between steps. */
void OVR_10E4D(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12,
               u16 a14, u16 a16, u16 a18, u16 a1A, u16 a1C, u16 a1E) {
    u16 v2, v4, v6, v8, va, vc, ve, v10, v12, v14, v16, v18;
    u16 di;
    u16 i;

    NWR16(0x904e, a1E);
    NWR16(0x905e, a6);
    NWR16(0x905c, a8);
    NWR16(0x905a, aA);
    NWR16(0x9058, aC);
    NWR16(0x9056, aE);
    NWR16(0x9054, a10);
    NWR16(0x9052, a12);
    NWR16(0x9050, a14);

    if (NRD16(0x87f6) == 0) {
        FUNC_019D4();
        return;
    }
    FUNC_06A75();

    if ((s16)aE > (s16)a12)
        FUNC_00F0D(&aE, &a12);
    if ((s16)a10 > (s16)a14)
        FUNC_00F0D(&a10, &a14);
    if ((s16)a16 > (s16)a1A)
        FUNC_00F0D(&a16, &a1A);
    if ((s16)a18 > (s16)a1C)
        FUNC_00F0D(&a18, &a1C);

    FUNC_00851(0, NRD16(0xa5ea));
    v6 = NRD16(0x40e4);
    FUNC_0061E(NRD16(0x61ae));
    di = FUNC_00778(NRD16(0x61ae), 0xc35);
    v14 = (u16)((s16)(a14 - a10) * (s16)(a12 - aE));
    v14 = (u16)(v14 + 0x20);
    v4 = (u16)(a12 - aE + 1);
    v2 = (u16)(a14 - a10 + 1);
    FUNC_00E48(v4, v2, di);
    v16 = (u16)(a12 - aE + 1);
    v18 = (u16)(a14 - a10 + 1);
    FUNC_00D1C();
    FUNC_0110D((u16)(v6 + 1), aE, a10, a12, a14);
    FUNC_00F62(0, v6, 0, di, v14, 0);
    FUNC_00D75();
    FUNC_00EAC();
    FUNC_019CF();

    for (i = 0; i < 5; i++) {
        FUNC_00102();
        FUNC_00EEF();
        vc  = (u16)(ovr_div5((s16)(aE - a16), i) + (s16)a16);
        ve  = (u16)(ovr_div5((s16)(a10 - a18), i) + (s16)a18);
        v10 = (u16)(ovr_div5((s16)(a12 - a1A), i) + (s16)a1A);
        v12 = (u16)(ovr_div5((s16)(a14 - a1C), i) + (s16)a1C);
        if ((s16)vc > (s16)v10)
            FUNC_00F0D(&vc, &v10);
        if ((s16)ve > (s16)v12)
            FUNC_00F0D(&ve, &v12);
        v4 = (u16)(v10 - vc + 1);
        v2 = (u16)(v12 - ve + 1);
        v8 = (u16)((u16)(v4 * 0x64) / v16);
        va = (u16)((u16)(v2 * 0x64) / v18);
        FUNC_037B9(di, v8, va);
        FUNC_00D1C();

        vc  = (u16)(ovr_div5((s16)(a6 - a16), i) + (s16)a16);
        ve  = (u16)(ovr_div5((s16)(a8 - a18), i) + (s16)a18);
        v10 = (u16)(ovr_div5((s16)(aA - a1A), i) + (s16)a1A);
        v12 = (u16)(ovr_div5((s16)(aC - a1C), i) + (s16)a1C);
        if ((s16)vc > (s16)v10)
            FUNC_00F0D(&vc, &v10);
        if ((s16)ve > (s16)v12)
            FUNC_00F0D(&ve, &v12);
        v4 = (u16)(v10 - vc + 1);
        v2 = (u16)(v12 - ve + 1);
        if (i != 0 && NRD16(0x904e) != 0)
            OVR_11208(a16, a18, a1A, a1C, vc, ve, v10, v12,
                      0xb4, 0xb5, 0xb9, 0xba, 0xbb, 0xba);
        FUNC_02FA4(vc, ve, di);
        FUNC_0A663();
        if (i != 4)
            FUNC_00F62(0, di, 0, v6, v14, 0);
        FUNC_00128(1);
    }
    FUNC_0064C(NRD16(0x61ae));
}

/* ---- OVR_11208: patterned quadrilateral outline ---------------------- */

/* Signed 16-bit interpolation matching the original
 * `imul dx; cdq; idiv bx; add ax, add` sequence: the low word of the
 * product is sign-extended and divided, then the base is added. */
static u16 ovr_lerp(u16 num_a, u16 num_b, u16 den, u16 add) {
    s16 p = (s16)(u16)((s16)num_a * (s16)num_b);
    return (u16)((u16)(p / (s16)den) + add);
}

/* One patterned segment: pick a random pattern row (1..4) from the
 * array whose 0xC-byte pad starts at `abase`, then draw with 0xA63. */
static void ovr_seg(u8 *abase, u16 x1, u16 y1, u16 x2, u16 y2) {
    u16 pat = abase[(u16)(OVR_ALT_00BD4_3(4, 0xc, 0) * 0xc)];
    FUNC_00A63(x1, y1, x2, y2, pat);
}

/* 0x401e8 (OVR_11208) - draw the four edges of the quadrilateral
 * (a6,a8)-(aA,aC)-(aE,a10)-(a12,a14) as patterned lines.  Three 4x0xC
 * pattern rows are first filled from the two corner pairs (a16,a18) and
 * (a1A,a1C) plus (a1E,a20), randomly choosing between each pair; the edge
 * loops then walk every other pixel, interpolating both the along-edge
 * position and the opposite edge, and draw the two connecting segments per
 * edge point (each with a fresh random pattern row). */
void OVR_11208(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12,
               u16 a14, u16 a16, u16 a18, u16 a1A, u16 a1C, u16 a1E,
               u16 a20) {
    u8 pbuf[3][0x3c];
    u8 *ba = pbuf[0], *bb = pbuf[1], *bc = pbuf[2];
    u8 *pa = ba + 0xc, *pb = bb + 0xc, *pc = bc + 0xc;
    u16 di = a6;
    u16 v2, v4, v6, v8;
    u16 row, col, si;
    u32 ctx;

    FUNC_00D1C();
    ctx = FUNC_00B85();
    FUNC_00B74(0x88ed, 1);

    for (row = 0; row < 4; row++)
        for (col = 0; col < 0xc; col++) {
            if (OVR_ALT_00BD4(2) == 1) {
                FUNC_00F0D(&a18, &a16);
                FUNC_00F0D(&a1C, &a1A);
                FUNC_00F0D(&a20, &a1E);
            }
            if (OVR_ALT_00BD4(4) == 1)
                pa[(u16)(row * 0xc + col)] = (u8)a18;
            else
                pa[(u16)(row * 0xc + col)] = (u8)a16;
            if (OVR_ALT_00BD4(4) == 1)
                pb[(u16)(row * 0xc + col)] = (u8)a1C;
            else
                pb[(u16)(row * 0xc + col)] = (u8)a1A;
            if (OVR_ALT_00BD4(4) == 1)
                pc[(u16)(row * 0xc + col)] = (u8)a20;
            else
                pc[(u16)(row * 0xc + col)] = (u8)a1E;
        }

    if ((s16)a8 < (s16)a10) {
        if ((s16)di < (s16)aE) {
            /* left edge, top shorter than bottom */
            for (si = di; (s16)si < (s16)aE; si = (u16)(si + 2)) {
                v4 = ovr_lerp((u16)(si - di), (u16)(a10 - a8), (u16)(aE - di), a8);
                v8 = ovr_lerp((u16)(si - di), (u16)(a14 - aC), (u16)(aE - di), aC);
                v6 = ovr_lerp((u16)(a12 - aA), (u16)(si - di), (u16)(aE - di), aA);
                ovr_seg(bc, v6, v4, v6, v8);
                ovr_seg(bc, si, v8, v6, v8);
                ovr_seg(ba, si, v4, si, v8);
                ovr_seg(ba, si, v4, v6, v4);
            }
        }
        else if ((s16)aA > (s16)a12) {
            /* top edge */
            for (si = (u16)(aA - 2); (s16)si > (s16)a12; si = (u16)(si - 2)) {
                v4 = ovr_lerp((u16)(si - aA), (u16)(a10 - a8), (u16)(a12 - aA), a8);
                v8 = ovr_lerp((u16)(si - aA), (u16)(a14 - aC), (u16)(a12 - aA), aC);
                v2 = ovr_lerp((u16)(aE - di), (u16)(si - aA), (u16)(a12 - aA), di);
                ovr_seg(bc, v2, v4, v2, v8);
                ovr_seg(bc, v2, v8, si, v8);
                ovr_seg(ba, v2, v4, v2, v8);
                ovr_seg(ba, v2, v8, si, v8);
            }
        }
        else {
            /* bottom edge */
            for (si = a8; (s16)si < (s16)a10; si = (u16)(si + 2)) {
                v2 = ovr_lerp((u16)(si - a8), (u16)(aE - di), (u16)(a10 - a8), di);
                v6 = ovr_lerp((u16)(si - a8), (u16)(a12 - aA), (u16)(a10 - a8), aA);
                v8 = ovr_lerp((u16)(a14 - aC), (u16)(si - a8), (u16)(a10 - a8), aC);
                ovr_seg(bc, v2, si, v2, v8);
                ovr_seg(bc, v6, si, v6, v8);
                ovr_seg(ba, v2, si, v6, si);
            }
        }
    } else {
        if ((s16)aC > (s16)a14) {
            if ((s16)di < (s16)aE) {
                /* right edge */
                for (si = di; (s16)si < (s16)aE; si = (u16)(si + 2)) {
                    v4 = ovr_lerp((u16)(si - di), (u16)(a10 - a8), (u16)(aE - di), a8);
                    v8 = ovr_lerp((u16)(si - di), (u16)(a14 - aC), (u16)(aE - di), aC);
                    v6 = ovr_lerp((u16)(a12 - aA), (u16)(si - di), (u16)(aE - di), aA);
                    ovr_seg(bc, v6, v4, v6, v8);
                    ovr_seg(bc, si, v4, v6, v4);
                    ovr_seg(ba, si, v4, si, v8);
                    ovr_seg(ba, si, v8, v6, v8);
                }
            }
            else if ((s16)aA > (s16)a12) {
                /* top edge */
                for (si = (u16)(aA - 2); (s16)si > (s16)a12; si = (u16)(si - 2)) {
                    v4 = ovr_lerp((u16)(si - di), (u16)(a10 - a8), (u16)(aE - di), a8);
                    v8 = ovr_lerp((u16)(si - di), (u16)(a14 - aC), (u16)(aE - di), aC);
                    v2 = ovr_lerp((u16)(aE - di), (u16)(si - aA), (u16)(a12 - aA), di);
                    ovr_seg(bc, v2, v4, v2, v8);
                    ovr_seg(bc, v2, v4, si, v4);
                    ovr_seg(ba, si, v4, si, v4);
                    ovr_seg(ba, si, v4, si, v8);
                }
            }
            else {
                /* bottom edge */
                for (si = (u16)(aC - 2); (s16)si > (s16)a14; si = (u16)(si - 2)) {
                    v2 = ovr_lerp((u16)(si - aC), (u16)(aE - di), (u16)(a14 - aC), di);
                    v6 = ovr_lerp((u16)(si - aC), (u16)(a12 - aA), (u16)(a14 - aC), aA);
                    v4 = ovr_lerp((u16)(a10 - a8), (u16)(si - aC), (u16)(a14 - aC), a8);
                    ovr_seg(bc, v2, v4, v2, si);
                    ovr_seg(bc, v6, v4, v6, si);
                    ovr_seg(ba, v2, si, v6, si);
                }
            }
        } else {
            if ((s16)di < (s16)aE) {
                /* right edge */
                for (si = di; (s16)si < (s16)aE; si = (u16)(si + 2)) {
                    v4 = ovr_lerp((u16)(si - di), (u16)(a10 - a8), (u16)(aE - di), a8);
                    v8 = ovr_lerp((u16)(si - di), (u16)(a14 - aC), (u16)(aE - di), aC);
                    v6 = ovr_lerp((u16)(a12 - aA), (u16)(si - di), (u16)(aE - di), aA);
                    ovr_seg(bc, si, v4, v6, v4);
                    ovr_seg(bc, si, v8, v6, v8);
                    ovr_seg(ba, si, v4, si, v8);
                }
            }
            else {
                /* top edge */
                for (si = (u16)(aA - 2); (s16)si > (s16)a12; si = (u16)(si - 2)) {
                    v4 = ovr_lerp((u16)(si - aA), (u16)(a10 - a8), (u16)(a12 - aA), a8);
                    v8 = ovr_lerp((u16)(si - aA), (u16)(a14 - aC), (u16)(a12 - aA), aC);
                    v6 = ovr_lerp((u16)(a12 - aA), (u16)(si - aA), (u16)(a12 - aA), aA);
                    ovr_seg(bc, si, v4, v6, v4);
                    ovr_seg(bc, si, v8, v6, v8);
                    ovr_seg(ba, v6, v4, v6, v8);
                }
            }
        }
    }
    FUNC_00B74((u16)ctx, (u16)(ctx >> 16));
}

/* 0x40193 (OVR_111B3) - redraw the quadrilateral stored in the 0x905x
 * globals (see OVR_10E4D), unless the visible switch at DS:0x904E is off.
 * The AX returned by the original (0 when skipped) is not used by any
 * caller in the image. */
void OVR_111B3(void) {
    if (NRD16(0x904e) == 0)
        return;
    FUNC_00D1C();
    OVR_11208(NRD16(0x9056), NRD16(0x9054), NRD16(0x9052), NRD16(0x9050),
              0xb4, 0xb5, 0xb9, 0xba, 0xbb, 0xba,
              NRD16(0x9058), NRD16(0x905a), NRD16(0x905c), NRD16(0x905e));
}

/* ---- OVR_12190: grid path search with per-cell relaxation ------------- */

/* Relax one cell: for every neighbour entry, take the neighbour's distance
 * plus the cell cost (8-bit wrap), and keep the smallest parent.  The
 * distance byte at the cell is re-read before each comparison, exactly as
 * the original does. */
static void ovr_pf12190_cell(u16 si, u16 cost, const s16 *tab, u16 n,
                             u16 *changed) {
    u16 old = NRD16((u16)(0x92c2 + si * 2));
    u16 cx;
    if (cost == 0xff)
        return;
    for (cx = 0; cx < n; cx++) {
        u16 nb = (u16)(si + (u16)tab[cx]);
        u16 d = NRD8((u16)(0x91e0 + nb));
        u16 nd;
        if (d == 0xff)
            continue;
        nd = (u16)((d + cost) & 0xff);
        if (NRD8((u16)(0x91e0 + si)) <= nd)
            continue;
        NWR16((u16)(0x92c2 + si * 2), nb);
        NWR8((u16)(0x91e0 + si), (u8)nd);
        if (NRD16((u16)(0x92c2 + si * 2)) != old)
            *changed = 1;
    }
}

/* 0x41170 (OVR_12190) - find the cheapest path from (a6,a8) to (aA,aC) on
 * the a10-row by aE-column grid whose per-cell movement costs are the byte
 * array at a12 (0xFF = impassable).  The parent word array lives at
 * DS:0x92C2 and the distance bytes at DS:0x91E0; the traversal relaxes the
 * border cells with their 3/5 neighbours and the interior with all 8, row
 * by row, repeating until nothing changes.  The parent chain of the target
 * is then walked back to the start and written to the byte arrays a14
 * (column) and a16 (row), target first.  Returns the path length, or 0 when
 * either endpoint is impassable or the chain does not reach the start. */
u16 OVR_12190(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12,
              u16 a14, u16 a16) {
    s16 di = (s16)aE;
    s16 w = di, h = (s16)a10;
    s16 t1[3], t2[3], t3[5], t4[5], t5[8], t6[3], t7[3], t8[5], t9[5];
    s16 k, r;
    u16 cells, i, si, count, changed;

    t1[0] = 1;        t1[1] = di;        t1[2] = (s16)(di + 1);
    t2[0] = -1;       t2[1] = di;        t2[2] = (s16)(di - 1);
    t3[0] = (s16)-di; t3[1] = (s16)(-di + 1); t3[2] = 1; t3[3] = di; t3[4] = (s16)(di + 1);
    t4[0] = (s16)(-di - 1); t4[1] = (s16)-di; t4[2] = -1; t4[3] = (s16)(di - 1); t4[4] = di;
    t5[0] = (s16)(-di - 1); t5[1] = (s16)-di; t5[2] = (s16)(-di + 1); t5[3] = -1;
    t5[4] = 1; t5[5] = (s16)(di - 1); t5[6] = di; t5[7] = (s16)(di + 1);
    t6[0] = 1;        t6[1] = (s16)-di;  t6[2] = (s16)(-di + 1);
    t7[0] = -1;       t7[1] = (s16)-di;  t7[2] = (s16)(-di - 1);
    t8[0] = -1;       t8[1] = 1;         t8[2] = di; t8[3] = (s16)(di - 1); t8[4] = (s16)(di + 1);
    t9[0] = -1;       t9[1] = 1;         t9[2] = (s16)-di;
    t9[3] = (s16)(-di - 1); t9[4] = (s16)(-di + 1);

    if (NRD8((u16)(a12 + (u16)((s16)aC * di + (s16)aA))) == 0xff)
        return 0;
    if (NRD8((u16)(a12 + (u16)((s16)a8 * di + (s16)a6))) == 0xff)
        return 0;

    cells = (u16)(di * h);
    for (i = 0; (s16)i < (s16)cells; i++)
        NWR16((u16)(0x92c2 + i * 2), i);
    for (i = 0; (s16)i < (s16)cells; i++)
        NWR8((u16)(0x91e0 + i), 0xff);
    NWR8((u16)(0x91e0 + (u16)((s16)a8 * di + (s16)a6)), 0);

    changed = 1;
    while (changed) {
        changed = 0;
        si = 0;
        ovr_pf12190_cell(si, NRD8((u16)(a12 + si)), t1, 3, &changed);
        si++;
        for (k = 0; k < (s16)(w - 2); k++, si++)
            ovr_pf12190_cell(si, NRD8((u16)(a12 + si)), t8, 5, &changed);
        ovr_pf12190_cell(si, NRD8((u16)(a12 + si)), t2, 3, &changed);
        si++;
        for (r = 0; r < (s16)(h - 2); r++) {
            ovr_pf12190_cell(si, NRD8((u16)(a12 + si)), t3, 5, &changed);
            si++;
            for (k = 0; k < (s16)(w - 2); k++, si++)
                ovr_pf12190_cell(si, NRD8((u16)(a12 + si)), t5, 8, &changed);
            ovr_pf12190_cell(si, NRD8((u16)(a12 + si)), t4, 5, &changed);
            si++;
        }
        ovr_pf12190_cell(si, NRD8((u16)(a12 + si)), t6, 3, &changed);
        si++;
        for (k = 0; k < (s16)(w - 2); k++, si++)
            ovr_pf12190_cell(si, NRD8((u16)(a12 + si)), t9, 5, &changed);
        ovr_pf12190_cell(si, NRD8((u16)(a12 + si)), t7, 3, &changed);
    }

    count = 0;
    si = (u16)((s16)aC * di + (s16)aA);
    while (NRD16((u16)(0x92c2 + si * 2)) != si) {
        NWR16((u16)(0x9118 + count * 2), si);
        si = NRD16((u16)(0x92c2 + si * 2));
        count++;
    }
    if ((u16)((s16)a8 * di + (s16)a6) != si)
        return 0;
    for (i = 0; i < count; i++) {
        s16 cell = (s16)NRD16((u16)(0x9118 + (u16)((count - 1 - i) * 2)));
        NWR8((u16)(a14 + i), (u8)(cell % di));
        NWR8((u16)(a16 + i), (u8)(cell / di));
    }
    return count;
}

/* Synthetic scratch for OVR_12BE6's 0xF8-byte stack frame:
 * [bp-0xF8] buffer A (15x15), [bp-0xEE] buffer B (A + 0xA),
 * [bp-0x62] buffer C (A + 0x96). */
#define OVR12_A 0xc000u
#define OVR12_B (u16)(0xc000u + 0x0a)
#define OVR12_C (u16)(0xc000u + 0x96)

/* 0x41bc6 (OVR_12BE6) - pathfind on the 0x3C x 0x28 map at far pointer
 * (a12:a14) around (a6,a8): copy the 15x15 window at the 5-aligned base into
 * a cost buffer (with the extra 15x5 strips from the row above/below when
 * the window sits on the first/last row block), mask the first/last column
 * blocks, run the OVR_12190 search to (aA,aC), then unwrap the returned
 * (column,row) path back into map coordinates in the caller's byte arrays
 * aE/a10.  Returns the path length. */
u16 OVR_12BE6(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12,
              u16 a14) {
    s16 w = 0xf;                /* [bp-2] */
    s16 v4, v6, v8, va, v10, v12, v14, v16;
    unsigned far = ((unsigned)a14 << 4) + a12;
    u16 di, si, n, i;

    v4  = (s16)((s16)a6 / 5);                    /* [bp-4] */
    v6  = (s16)((s16)a8 / 5);                    /* [bp-6] */
    v8  = (s16)((s16)(v4 - 1) * 5);              /* [bp-8] */
    va  = (s16)((s16)(v6 - 1) * 5);              /* [bp-0xa] */
    v10 = (s16)((s16)a6 - v8);                   /* [bp-0x10] */
    v14 = (s16)((s16)a8 - va);                   /* [bp-0x14] */
    v12 = (s16)((s16)aA - v8);                   /* [bp-0x12] */
    v16 = (s16)((s16)aC - va);                   /* [bp-0x16] */
    if (v10 > 0xf)
        v10 = (s16)((s16)((s16)a6 - 0x3c) - v8);
    if (v12 > 0xf)
        v12 = (s16)((s16)((s16)aA - 0x3c) - v8);
    if (v10 < 0)
        v10 = (s16)((s16)((s16)a6 + 0x3c) - v8);
    if (v12 < 0)
        v12 = (s16)((s16)((s16)aA + 0x3c) - v8);

    for (di = 0; (s16)di < w; di++)
        for (si = 0; (s16)si < w; si++)
            NWR8((u16)(OVR12_A + (u16)((s16)di * 0xf + (s16)si)),
                 mom_rd8(far + (u16)((di + (u16)va) * 0x3c + si + (u16)v8)));

    if (v4 == 0)
        for (di = 0; (s16)di < w; di++)
            for (si = 0; si < 5; si++)
                NWR8((u16)(OVR12_A + (u16)((s16)di * 0xf + (s16)si)),
                     mom_rd8(far + (u16)((di + (u16)va) * 0x3c + si +
                                        (u16)v8 + 0x37)));

    if (v4 == 0xb)
        for (di = 0; (s16)di < w; di++)
            for (si = 0; si < 5; si++)
                NWR8((u16)(OVR12_B + (u16)((s16)di * 0xf + (s16)si)),
                     mom_rd8(far + (u16)((di + (u16)va) * 0x3c + si +
                                        (u16)v8)));

    if (v6 == 0)
        for (di = 0; di < 5; di++)
            for (si = 0; (s16)si < w; si++)
                NWR8((u16)(OVR12_A + (u16)((s16)di * 0xf + (s16)si)), 0xff);

    if (v6 == 7)
        for (di = 0; di < 5; di++)
            for (si = 0; (s16)si < w; si++)
                NWR8((u16)(OVR12_C + (u16)((s16)di * 0xf + (s16)si)), 0xff);

    n = OVR_12190((u16)v10, (u16)v14, (u16)v12, (u16)v16, (u16)w, (u16)w,
                  OVR12_A, aE, a10);
    for (i = 0; i < n; i++) {
        u8 c = NRD8((u16)(aE + i));
        u8 r = NRD8((u16)(a10 + i));
        c = (u8)(c + (u8)v8);
        if ((s8)c < 0)
            c = (u8)(c + 0x3c);
        if ((s8)c >= 0x3c)
            c = (u8)(c - 0x3c);
        NWR8((u16)(aE + i), c);
        r = (u8)(r + (u8)va);
        if ((s8)r < 0)
            r = (u8)(r + 0x28);
        if ((s8)r >= 0x28)
            r = (u8)(r - 0x28);
        NWR8((u16)(a10 + i), r);
    }
    return n;
}

/* Synthetic scratch for OVR_128B6's frame: the two 0xC-byte direction
 * arrays at [bp-0x72]/[bp-0x4e] (0x24 apart) and the two word arrays at
 * [bp-0x1e]/[bp-0x28] filled by OVR_134DF. */
#define OVR128_B 0xc100u
#define OVR128_A (u16)(0xc100u + 0x24)
#define OVR128_W1 0xc140u
#define OVR128_W2 0xc160u

/* 0x41896 (OVR_128B6) - greedy map walk from (a6,a8) towards (aA,aC) with a
 * movement budget a1C (+6): when both points share the same 5x5 block the
 * OVR_12BE6 path search fills the a1A cost list directly; otherwise the
 * neighbouring block directions are computed (FUNC_00EB6 or OVR_12E94 into
 * the two arrays at OVR128_A/OVR128_B) and OVR_12BE6 is retried per
 * direction until it returns a path.  The walked cells' map costs are
 * stored in a1A and subtracted from the budget.  Returns the number of
 * steps taken.  The map is the far array at a10:aE; a16/a18 are the
 * column/row path arrays. */
u16 OVR_128B6(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12,
              u16 a14, u16 a16, u16 a18, u16 a1A, u16 a1C, u16 a1E) {
    s16 v4, v6, v8, va;
    s16 v0c, v0e, v10, v12, vac, vn, vcnt;
    unsigned far = ((unsigned)a10 << 4) + aE;
    u16 di, i;

    a1C = (u16)(a1C + 6);
    if (mom_rd8(far + (u16)((s16)aC * 0x3c + (s16)aA)) == 0xff)
        return 0;

    v4 = (s16)((s16)a6 / 5);
    v6 = (s16)((s16)a8 / 5);
    v8 = (s16)((s16)aA / 5);
    va = (s16)((s16)aC / 5);

    if (v4 == v8 && v6 == va) {
        vn = (s16)OVR_12BE6(a6, a8, aA, aC, a12, a14, a16, a18);
        if (vn != 0) {
            for (i = 0; (s16)i < vn; i++) {
                u16 col = (u16)(s16)(s8)NRD8((u16)(a18 + i));
                u16 row = (u16)(s16)(s8)NRD8((u16)(a16 + i));
                u8 v = mom_rd8(far + (u16)(col * 0x3c + row));
                NWR8((u16)(a1A + i), v);
                a1C = (u16)(a1C - (u16)(s16)(s8)v);
            }
            return (u16)vn;
        }
    }

    if (a1E == 1)
        vn = (s16)FUNC_00EB6((u16)v4, (u16)v6, (u16)v8, (u16)va, OVR128_A,
                            OVR128_B, 0xc);
    else
        vn = (s16)OVR_12E94((u16)v4, (u16)v6, (u16)v8, (u16)va, OVR128_A,
                           OVR128_B, a12, a14);
    if (vn == 0)
        return 0;

    v0c = (s16)a6;
    v0e = (s16)a8;
    v10 = 0;
    vac = 0;
    while ((s16)a1C > 0 && vac <= vn &&
           !(v0c == (s16)aA && v0e == (s16)aC)) {
        if ((s16)(vn - 2) > vac) {
            NWR16(OVR128_W1, aA);
            NWR16(OVR128_W2, aC);
            vcnt = 1;
        } else {
            vcnt = (s16)OVR_134DF(NRD8((u16)(OVR128_A + 1 + (u16)vac)),
                                 NRD8((u16)(OVR128_B + 1 + (u16)vac)),
                                 NRD8((u16)(OVR128_A + 2 + (u16)vac)),
                                 NRD8((u16)(OVR128_B + 2 + (u16)vac)),
                                 OVR128_W1, OVR128_W2, aE, a10);
        }
        if (vcnt == 0)
            return 0;
        v12 = 0;
        for (di = 0; (s16)di < vcnt && v12 == 0; di++)
            v12 = (s16)OVR_12BE6((u16)v0c, (u16)v0e,
                                NRD16((u16)(OVR128_W1 + di * 2)),
                                NRD16((u16)(OVR128_W2 + di * 2)),
                                a16, a18, aE, a10);
        if (v12 == 0)
            return 0;
        for (di = 0; (s16)di < v12; di++) {
            u16 col = (u16)(s16)(s8)NRD8((u16)(a18 + (u16)(v10 + di)));
            u16 row = (u16)(s16)(s8)NRD8((u16)(a16 + (u16)(v10 + di)));
            u8 v = mom_rd8(far + (u16)(col * 0x3c + row));
            NWR8((u16)(a1A + (u16)(v10 + di)), v);
            a1C = (u16)(a1C - (u16)(s16)(s8)v);
        }
        if ((s16)(vn - 2) <= vac) {
            v0c = (s16)(s8)NRD8((u16)(a16 + (u16)(v10 + v12 - 1)));
            v0e = (s16)(s8)NRD8((u16)(a18 + (u16)(v10 + v12 - 1)));
            v10 = (s16)(v10 + v12);
        } else {
            v0c = (s16)(s8)NRD8((u16)(a16 + (u16)v10));
            v0e = (s16)(s8)NRD8((u16)(a18 + (u16)v10));
            v10++;
            for (di = 0; (s16)di < v12; di++) {
                if (NRD8((u16)(OVR128_A + 1 + (u16)vac)) ==
                        (u16)(v0c / 5) &&
                    NRD8((u16)(OVR128_B + 1 + (u16)vac)) ==
                        (u16)(v0e / 5))
                    break;
                v0c = (s16)(s8)NRD8((u16)(a16 + (u16)v10));
                v0e = (s16)(s8)NRD8((u16)(a18 + (u16)v10));
                v10++;
            }
        }
        vac++;
    }
    return (u16)v10;
}

/* Pair store of the 0x87C result: AX to the base global, DX to the next. */
#define OVR171_PAIR(off, expr) \
    do { u32 r_ = (expr); \
         NWR16((off), (u16)r_); \
         NWR16((u16)((off) + 2), (u16)(r_ >> 16)); } while (0)

/* 0x461b0 (OVR_171D0) - register the whole map/interface resource set: the
   two 0x19B6 tables, the file id 0x203+a6, then each resource block through
   0x4EB/0x67A/0x778 and 0x87C, storing the offset/segment pairs in the
   DS global table, plus the fixed 0x5A1A pointer block. */
void OVR_171D0(u16 a6) {
    u16 si;

    NWR16(0x9486, FUNC_019B6(0x1c, 0x3846, 1));
    NWR16(0x9484, FUNC_019B6(3, 0x384e, 1));
    NWR16(0x6750, 0xdbf);
    NWR16(0x61ae, FUNC_004EB((u16)(a6 + 0x203)));
    NWR16(0x61ac, FUNC_004EB(0x96));
    NWR16(0x6754, FUNC_004EB(0x27b));
    si = FUNC_004EB(NRD16(0x6750));
    NWR16(0x6756, si);

    OVR171_PAIR(0x89d2, FUNC_0087C(FUNC_0067A(si, 0x2ca)));
    OVR171_PAIR(0x89f2, FUNC_0087C(FUNC_00778(si, 0x25a)));
    OVR171_PAIR(0x89ee, FUNC_0087C(FUNC_00778(si, 0xe)));
    OVR171_PAIR(0x89ea, FUNC_0087C(FUNC_00778(si, 0xe)));
    OVR171_PAIR(0x89e6, FUNC_0087C(FUNC_00778(si, 0x12e)));
    OVR171_PAIR(0x89ce, FUNC_0087C(FUNC_00778(si, 0x12e)));
    OVR171_PAIR(0x89ca, FUNC_0087C(FUNC_00778(si, 0x12e)));
    OVR171_PAIR(0x89c6, FUNC_0087C(FUNC_00778(si, 0x12e)));
    OVR171_PAIR(0x5bb6, FUNC_0087C(FUNC_00778(si, 0x13)));
    OVR171_PAIR(0x5bb2, FUNC_0087C(FUNC_00778(si, 0x13)));
    NWR16(0x6752, FUNC_00778(si, (u16)(FUNC_00849(si) - 1)));
    OVR171_PAIR(0x89ba, FUNC_0087C(FUNC_01CA0(0x278)));
    OVR171_PAIR(0x89c2, FUNC_0087C(FUNC_01D4A(0x70a)));
    OVR171_PAIR(0x89b6, FUNC_0087C(FUNC_01D4A(0x12d)));
    OVR171_PAIR(0x89b2, FUNC_0087C(FUNC_01D4A(0x12d)));
    OVR171_PAIR(0x89a6, FUNC_0087C(FUNC_01D4A(0x409)));
    OVR171_PAIR(0x65ac, FUNC_0087C(FUNC_004EB(0x1c)));
    OVR171_PAIR(0x65b0, FUNC_0087C(FUNC_004EB(0x1b)));
    OVR171_PAIR(0x65b4, FUNC_0087C(FUNC_004EB(0x1b)));
    OVR171_PAIR(0x65b8, FUNC_0087C(FUNC_004EB(0x1b)));
    OVR171_PAIR(0x65bc, FUNC_0087C(FUNC_004EB(0x1b)));
    OVR171_PAIR(0x65c0, FUNC_0087C(FUNC_004EB(0x1b)));
    OVR171_PAIR(0x68f8, FUNC_0087C(FUNC_004EB(0x7ec)));
    OVR171_PAIR(0x65a0, FUNC_0087C(FUNC_004EB(8)));
    OVR171_PAIR(0x89e2, FUNC_0087C(FUNC_004EB(0x5c)));
    OVR171_PAIR(0x89de, FUNC_0087C(FUNC_004EB(3)));
    OVR171_PAIR(0x89da, FUNC_0087C(FUNC_004EB(3)));
    OVR171_PAIR(0x89d6, FUNC_0087C(FUNC_004EB(0x15f)));
    OVR171_PAIR(0x61b8, FUNC_0087C(FUNC_004EB(7)));
    OVR171_PAIR(0x68fc, FUNC_0087C(FUNC_004EB(0x25)));
    OVR171_PAIR(0x64b0, FUNC_0087C(FUNC_004EB(0x1b1)));
    OVR171_PAIR(0x64b4, FUNC_0087C(FUNC_004EB(0x11)));
    OVR171_PAIR(0x662c, FUNC_0087C(FUNC_004EB(0x1e5)));
    NWR16(0x5e68, FUNC_004EB(0x3c));
    NWR16(0x5bb0, FUNC_004EB(0x15e));

    NWR16(0x5a32, 0x834c); NWR16(0x5a34, 0x8358);
    NWR16(0x5a2c, 0x8364); NWR16(0x5a28, 0x8374);
    NWR16(0x5a2a, 0x8388); NWR16(0x5a24, 0x839c);
    NWR16(0x5a26, 0x83b0); NWR16(0x5a2e, 0x83c4);
    NWR16(0x5a30, 0x83d8); NWR16(0x5a20, 0x83ec);
    NWR16(0x5a22, 0x8400); NWR16(0x5a1c, 0x8414);
    NWR16(0x5a1e, 0x8420); NWR16(0x5a1a, 0x842c);

    NWR16(0x68f6, FUNC_019B6(4, 0x3856, 1));
}

/* Synthetic scratch for OVR_011C7's stack frame. */
#define OVR11_T1 0xc180u                 /* [bp-0x3c] 0x12 bytes */
#define OVR11_T2 0xc1a0u                 /* [bp-0xe]  0xa bytes  */
#define OVR11_S1 0xc1b0u                 /* [bp-0x14] 5 bytes    */
#define OVR11_S2 0xc1b8u                 /* [bp-0x1a] 5 bytes    */
#define OVR11_S3 0xc1c0u                 /* [bp-0x20] 5 bytes    */
#define OVR11_W1 0xc1c8u                 /* [bp-0x22] */
#define OVR11_W2 0xc1cau                 /* [bp-0x24] */
#define OVR11_W3 0xc1ccu                 /* [bp-0x26] */
#define OVR11_W4 0xc1ceu                 /* [bp-0x28] */

/* Draw the icons of one resource row: count from DS:COUNT, each entry's
 * index comes from the 0x8D52 list and selects a word of TABLE, drawn at
 * x = *px, y = 0x87, and the x position advances by 8. */
static void ovr11c7_icons(u16 count, u16 table, u16 *px) {
    u16 si;
    for (si = 0; (s16)si < (s16)count; si++) {
        u16 t = NRD16((u16)(0x8d52 + si * 2));
        FUNC_015E5(*px, 0x87, NRD16((u16)(table + t * 2)));
        *px = (u16)(*px + 8);
    }
}

/* 0x301a7 (OVR_011C7) - draw the army/hero summary panel: copy four caption
 * blocks from DS:0x2F02.. and the four attribute strings, draw the title and
 * name, the five resource icon rows, the unit list caption, the nine-entry
 * and five-entry unit lists (selected entry picked by the FUNC_03E5B value
 * against the 0x8E0C / 0x8E1E tables, with the 0x696D availability byte) and
 * the OVR_015CA footer list. */
void OVR_011C7(void) {
    u16 px;
    u16 v4;
    u16 di, idx;

    FUNC_00615(0x2f02, 0x21d1, OVR11_T1, 0x21d1, 0x12);
    FUNC_00615(0x2f14, 0x21d1, OVR11_T2, 0x21d1, 0xa);
    FUNC_00615(0x2f1e, 0x21d1, OVR11_S1, 0x21d1, 5);
    FUNC_00615(0x2f23, 0x21d1, OVR11_S2, 0x21d1, 5);
    FUNC_00615(0x2f28, 0x21d1, OVR11_S3, 0x21d1, 5);
    NWR16(OVR11_W1, NRD16(0x2f2d));
    NWR16(OVR11_W2, NRD16(0x2f2f));
    NWR16(OVR11_W3, NRD16(0x2f31));
    NWR16(OVR11_W4, NRD16(0x2f33));

    FUNC_015E5(0, 0, NRD16(0x52b8));
    FUNC_015E5(0xa4, 0x12, NRD16(0x8e68));
    FUNC_015E5(0xd0, 0x22, NRD16(0x8e4a));
    FUNC_0088A(5, 5, 0, 0);   /* two words pushed */
    FUNC_00D4D(0xf2, 1, 0x312c);
    FUNC_015E5(0x18, 0xa,
               NRD16((u16)(0x52c6 + (u16)(s16)(s8)NRD8(0x6900) * 2)));
    FUNC_00974(4, 0xf, 0);    /* two words pushed */
    FUNC_009F9(4, OVR11_S1);
    FUNC_00D4D(0x4e, 0x78, 0x6901);
    FUNC_00D4D(0x4d, 0x78, 0x6901);
    FUNC_009F9(4, OVR11_S2);
    FUNC_00D4D(0x4d, 0x77, 0x6901);

    v4 = FUNC_03E5B();
    px = 0x24;
    ovr11c7_icons(NRD16(0x6960), 0x8de6, &px);
    ovr11c7_icons(NRD16(0x695c), 0x8dec, &px);
    ovr11c7_icons(NRD16(0x695a), 0x8df2, &px);
    ovr11c7_icons(NRD16(0x6962), 0x8df8, &px);
    ovr11c7_icons(NRD16(0x695e), 0x8dfe, &px);
    OVR_015CA();

    FUNC_009F9(3, OVR11_S3);
    FUNC_0088A(3, 0xf, 0, 0);
    FUNC_00F9F(0xc6, 0x19, 0x3138);
    for (di = 0; di < 9; di++) {
        FUNC_009F9(2, OVR11_W4);
        idx = (u16)(NRD16((u16)(OVR11_T1 + di * 2)) * 0x18);
        FUNC_00F9F(0xdd, (u16)(di * 0xa + 0x27), NRD16((u16)(0x1df6 + idx)));
        FUNC_009F9(2, NRD16((u16)(0x8e0c + di * 2)) == v4 ? OVR11_W1
                                                          : OVR11_W2);
        FUNC_00F9F(0xdc, (u16)(di * 0xa + 0x26), NRD16((u16)(0x1df6 + idx)));
    }
    FUNC_009F9(3, OVR11_S3);
    FUNC_0088A(3, 0xf, 0, 0);
    FUNC_00F9F(0xca, 0x86, 0x3148);
    for (di = 0; di < 5; di++) {
        FUNC_009F9(2, OVR11_W4);
        idx = (u16)(NRD16((u16)(OVR11_T2 + di * 2)) * 0x18);
        FUNC_00F9F(0xdd, (u16)(di * 0xa + 0x94), NRD16((u16)(0x1df6 + idx)));
        if (NRD8(0x696d) == 1)
            FUNC_009F9(2, NRD16((u16)(0x8e1e + di * 2)) == v4 ? OVR11_W1
                                                              : OVR11_W2);
        else
            FUNC_009F9(2, OVR11_W3);
        FUNC_00F9F(0xdc, (u16)(di * 0xa + 0x93), NRD16((u16)(0x1df6 + idx)));
    }
}

/* Synthetic scratch for OVR_00D70's copied caption blocks and words. */
#define OVR0D_T1 0xc1e0u                 /* [bp-0x34] 0x12 bytes */
#define OVR0D_T2 0xc200u                 /* [bp-0x10] 0xa bytes  */
#define OVR0D_T3 0xc210u                 /* [bp-0x18] 8 bytes    */
#define OVR0D_W1A 0xc220u                /* [bp-0x1a] */
#define OVR0D_W1C 0xc222u                /* [bp-0x1c] */
#define OVR0D_W1E 0xc224u                /* [bp-0x1e] */

/* 0x2fd50 (OVR_00D70) - summary list driver: register the resource set,
 * build the nine- and five-entry list records, then poll the key loop
 * (escape returns 0xFFFF; a list entry stores its table value at 0x8EA4;
 * the second block is only selectable while the 0x696D byte is set,
 * otherwise it buzzes).  The selected entry is then highlighted four times
 * and the routine returns 7. */
u16 OVR_00D70(void) {
    u16 sel = 0;        /* [bp-4] */
    u16 flag = 0;       /* [bp-2] */
    u16 key, esc;
    u16 si, di;

    FUNC_00615(0x2ed8, 0x21d1, OVR0D_T1, 0x21d1, 0x12);
    FUNC_00615(0x2eea, 0x21d1, OVR0D_T2, 0x21d1, 0xa);
    FUNC_00615(0x2ef4, 0x21d1, OVR0D_T3, 0x21d1, 8);
    NWR16(OVR0D_W1A, NRD16(0x2efc));
    NWR16(OVR0D_W1C, NRD16(0x2efe));
    NWR16(OVR0D_W1E, NRD16(0x2f00));

    NWR16(0x52b8, FUNC_00522(0x3090, 0, NRD16(0x61ae)));
    NWR16(0x8e68, FUNC_0053F(0x3090, 0x36, NRD16(0x61ae)));
    NWR16(0x8e4a, FUNC_0053F(0x3090, 0x37, NRD16(0x61ae)));
    NWR16(0x90c8, FUNC_0053F(0x3090, 0x2c, NRD16(0x61ae)));
    NWR16(0x90c6, FUNC_0053F(0x3090, 0x2d, NRD16(0x61ae)));
    for (si = 0; si < 0xf; si++)
        NWR16((u16)(0x8de6 + si * 2),
              FUNC_0053F(0x3090, (u16)(si + 0x18), NRD16(0x61ae)));
    OVR_ALT_010EE(1, 0x2abc);
    FUNC_06A75();

    for (si = 0; si < 9; si++)
        NWR16((u16)(0x8e0c + si * 2),
              FUNC_05D6B(0xd3, (u16)(si * 0xa + 0x26), 0x10e,
                         (u16)(si * 0xa + 0x2d), 0x3049, 0xffff));
    for (si = 0; si < 5; si++)
        NWR16((u16)(0x8e1e + si * 2),
              FUNC_05D6B(0xd3, (u16)(si * 0xa + 0x93), 0x10e,
                         (u16)(si * 0xa + 0x9a), 0x3049, 0xffff));
    esc = FUNC_05FF9(0x3059);
    FUNC_0A55B(0x3e, 0x190, 1);
    OVR_04686();

    while (sel == 0) {
        FUNC_00102();
        key = FUNC_07CDA();
        if (key == esc)
            return 0xffff;
        for (si = 0; si < 9; si++) {
            if (NRD16((u16)(0x8e0c + si * 2)) == key) {
                NWR16(0x8ea4, NRD16((u16)(OVR0D_T1 + si * 2)));
                sel = 1;
            }
        }
        for (si = 9; si < 0xe; si++) {
            if (NRD16((u16)(0x8e0c + si * 2)) == key) {
                if (NRD8(0x696d) == 1) {
                    NWR16(0x8ea4,
                          NRD16((u16)(OVR0D_T2 + (u16)(si - 9) * 2)));
                    sel = 1;
                } else {
                    FUNC_0A5B7();
                    FUNC_021E9();
                    FUNC_01AAF(0x30e7);
                    FUNC_0A55B(0x3e, 0x190, 1);
                    /* alternate interior entry: only two words pushed */
                    FUNC_02169(0x85b0, 0xe, 0);
                }
            }
        }
        if (sel == 0) {
            OVR_011C7();
            FUNC_00AB4();
            (void)FUNC_0A663();
            if (flag == 0) {
                flag = 1;
                FUNC_00D75();
            }
            FUNC_00128(2);
        }
    }

    for (si = 0; si < 4; si++) {
        FUNC_00102();
        for (di = 0; di < 9; di++) {
            if (NRD16((u16)(OVR0D_T1 + di * 2)) == NRD16(0x8ea4)) {
                u16 idx = (u16)(NRD16((u16)(OVR0D_T1 + di * 2)) * 0x18);
                FUNC_009F9(2, OVR0D_W1E);
                FUNC_00F9F(0xdd, (u16)(di * 0xa + 0x27),
                           NRD16((u16)(0x1df6 + idx)));
                FUNC_009F9(2, (si == 0 || si == 2) ? OVR0D_W1C : OVR0D_W1A);
                FUNC_00F9F(0xdc, (u16)(di * 0xa + 0x26),
                           NRD16((u16)(0x1df6 + idx)));
                di = 9;
            }
        }
        for (di = 9; di < 0xe; di++) {
            if (NRD16((u16)(OVR0D_T2 + (u16)(di - 9) * 2)) ==
                    NRD16(0x8ea4)) {
                u16 idx = (u16)(NRD16((u16)(OVR0D_T2 + (u16)(di - 9) * 2)) * 0x18);
                FUNC_009F9(2, OVR0D_W1E);
                FUNC_00F9F(0xdd, (u16)((di - 9) * 0xa + 0x94),
                           NRD16((u16)(0x1df6 + idx)));
                FUNC_009F9(2, (si == 0 || si == 2) ? OVR0D_W1A : OVR0D_W1C);
                FUNC_00F9F(0xdc, (u16)((di - 9) * 0xa + 0x93),
                           NRD16((u16)(0x1df6 + idx)));
                di = 0xe;
            }
        }
        FUNC_00AB4();
        (void)FUNC_0A663();
        if (flag == 0) {
            flag = 1;
            FUNC_00D75();
        }
        FUNC_00128(1);
    }
    FUNC_0A5B7();
    FUNC_021E9();
    return 7;
}

/* Synthetic scratch for OVR_0D1A3's two 0x3C-byte direction buffers. */
#define OVRD1_B 0xc240u                 /* [bp-0x5e] */
#define OVRD1_A 0xc280u                 /* [bp-0xa4] */

/* 0x3c183 (OVR_0D1A3) - mark the unit positions of record a6 on its
 * 0x28 x 0x3C byte map at [0x89CA].  Clears the record first, then for every
 * pair of 0x72-byte unit records at [0x89D2] that both belong to a6, are
 * type 5, sit on equal 0x89E6 map bytes and are closer than 0xB through
 * 0xC89, walks the direction list from 0xEB6: when none of the stepped
 * cells holds a wall/water tile the whole step list is marked (bit 8, plus
 * bit 0x10 for record 1).  Finally every unit record marks its own cell. */
void OVR_0D1A3(u16 a6) {
    u16 i, j, k, n, found, vc, ve;
    u16 col1, row1, col2, row2;

    for (i = 0; i < 0x28; i++)
        for (j = 0; j < 0x3c; j++)
            mom_wr8(((unsigned)NRD16(0x89cc) << 4) +
                    (u16)(NRD16(0x89ca) + a6 * 0x960 + i * 0x3c + j), 0);

    for (i = 0; (s16)i < (s16)NRD16(0x87ca); i++) {
        unsigned pi = ((unsigned)NRD16(0x89d4) << 4) + NRD16(0x89d2) + i * 0x72;
        col1 = (u16)(s16)(s8)mom_rd8(pi + 0xf);
        row1 = (u16)(s16)(s8)mom_rd8(pi + 0x10);
        for (j = (u16)(i + 1); (s16)j < (s16)NRD16(0x87ca); j++) {
            unsigned pj = ((unsigned)NRD16(0x89d4) << 4) + NRD16(0x89d2) + j * 0x72;
            col2 = (u16)(s16)(s8)mom_rd8(pj + 0xf);
            row2 = (u16)(s16)(s8)mom_rd8(pj + 0x10);
            if ((s16)(s8)mom_rd8(pi + 0x11) != (s16)a6)
                continue;
            if ((s16)(s8)mom_rd8(pj + 0x11) != (s16)a6)
                continue;
            if (mom_rd8(pi + 0x12) != 5)
                continue;
            if (mom_rd8(pj + 0x12) != 5)
                continue;
            if (mom_rd8(((unsigned)NRD16(0x89e8) << 4) + (u16)(NRD16(0x89e6) + a6 * 0x960 + row1 * 0x3c + col1)) !=
                mom_rd8(((unsigned)NRD16(0x89e8) << 4) + (u16)(NRD16(0x89e6) + a6 * 0x960 + row2 * 0x3c + col2)))
                continue;
            if ((s16)FUNC_00C89(col1, row1, col2, row2) >= 0xb)
                continue;

            n = FUNC_00EB6(col1, row1, col2, row2, OVRD1_B, OVRD1_A, 0x3c);
            found = 0;
            for (k = 0; (s16)k < (s16)(n - 1) && found == 0; k++) {
                u16 tile;
                vc = (u16)(s16)(s8)NRD8((u16)(OVRD1_B + k));
                ve = (u16)(s16)(s8)NRD8((u16)(OVRD1_A + k));
                tile = mom_rd16(((unsigned)NRD16(0x89f4) << 4) +
                                (u16)(NRD16(0x89f2) + a6 * 0x12c0 +
                                      ve * 0x78 + vc * 2));
                if (tile >= 2 && tile <= 0xa1) found = 1;
                if (tile >= 0xd9 && tile <= 0xe8) found = 1;
                if (tile >= 0x1c4 && tile <= 0x259) found = 1;
                if (tile == 0) found = 1;
            }
            if (found == 0) {
                for (k = 0; (s16)k < (s16)(n - 1); k++) {
                    unsigned p;
                    u8 v;
                    vc = (u16)(s16)(s8)NRD8((u16)(OVRD1_B + k));
                    ve = (u16)(s16)(s8)NRD8((u16)(OVRD1_A + k));
                    p = ((unsigned)NRD16(0x89cc) << 4) +
                        (u16)(NRD16(0x89ca) + a6 * 0x960 + ve * 0x3c + vc);
                    v = (u8)(mom_rd8(p) | 8);
                    mom_wr8(p, v);
                    if (a6 == 1) {
                        p = ((unsigned)NRD16(0x89cc) << 4) +
                            (u16)(NRD16(0x89ca) + a6 * 0x960 +
                                  ve * 0x3c + vc);
                        mom_wr8(p, (u8)(mom_rd8(p) | 0x10));
                    }
                }
            }
        }
    }

    for (i = 0; (s16)i < (s16)NRD16(0x87ca); i++) {
        unsigned pr = ((unsigned)NRD16(0x89d4) << 4) + NRD16(0x89d2) + i * 0x72;
        unsigned p = ((unsigned)NRD16(0x89cc) << 4) +
                     (u16)(NRD16(0x89ca) +
                           (u16)((s8)mom_rd8(pr + 0x11) * 0x960) +
                           (u16)((s8)mom_rd8(pr + 0x10) * 0x3c) +
                           (u16)(s8)mom_rd8(pr + 0xf));
        mom_wr8(p, (u8)(mom_rd8(p) | 8));
        if (a6 == 1) {
            p = ((unsigned)NRD16(0x89cc) << 4) +
                (u16)(NRD16(0x89ca) + a6 * 0x960 + ve * 0x3c + vc);
            mom_wr8(p, (u8)(mom_rd8(p) | 0x10));
        }
    }
}
