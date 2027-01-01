/* Overlay function reconstructions, third batch (see recon_ovr.c for the
 * conventions).  Same flat-memory model; far pointers come from near
 * offset/segment global pairs. */
#include "mom.h"

u16 OVR_ALT_00BD4(u16 a);          /* 0xbd4 alternate entry (stub) */
void OVR_07779(u16 a6, u16 a8, u16 aA);
void FUNC_01A4F(u16 a);           /* 0x1a4f */
void OVR_1442E(void);
void OVR_1650D(void);
void OVR_14AA7(void);
void OVR_14A0D(void);
void OVR_14552(void);
void OVR_14466(void);
void OVR_16B89(void);
void OVR_1420A(void);
void FUNC_0088A(u16 a, u16 b, u16 c, u16 d);      /* 0x88a  */
void FUNC_00D4D(u16 a, u16 b, u16 c);             /* 0xd4d  */
u16  FUNC_048E3(u16 a1, u16 a2, u16 a3, u16 a4, u16 a5, u16 a6,
                u16 a7, u16 a8, u16 a9, u16 a10); /* 0x48e3 */
void FUNC_01BD6(u16 a);                           /* 0x1bd6 */

static unsigned ovr2_far_base(u16 off) {
    return ((unsigned)NRD16((u16)(off + 2)) << 4) + NRD16(off);
}

/* 0x364f9 (OVR_07519) - pick and mark one of a6 candidate map cells: the
 * candidates are far byte arrays (columns at a8:aA, rows at aC:aE); count
 * the empty (0), the 0xA4/0xA5 and the 0xA2/0xA3 tiles, then choose a tile
 * from the three random weights, write it to the map and store the kind
 * (2/0/1) through the output far pointer at a12:a14. */
void OVR_07519(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10,
               u16 a12, u16 a14) {
    u16 n0 = 0, n1 = 0, n2 = 0;
    u16 di, t, col, row;
    unsigned pcol = ((unsigned)aA << 4) + a8;
    unsigned prow = ((unsigned)aE << 4) + aC;
    unsigned pout = ((unsigned)a14 << 4) + a12;
    for (di = 0; (s16)di < (s16)a6; di++) {
        row = (u16)(s16)(s8)mom_rd8(prow + di);
        col = (u16)(s16)(s8)mom_rd8(pcol + di);
        t = mom_rd16(ovr2_far_base(0x89f2) +
                     (u16)(a10 * 0x12c0 + row * 0x78 + col * 2));
        if (t == 0) n0++;
        if (t == 0xa4 || t == 0xa5) n1++;
        if (t == 0xa2 || t == 0xa3) n2++;
    }
    n0 = OVR_ALT_00BD4(0x19);
    n1 = OVR_ALT_00BD4(0xf);
    n2 = OVR_ALT_00BD4(0xf);
    row = (u16)(s16)(s8)mom_rd8(prow);
    col = (u16)(s16)(s8)mom_rd8(pcol);
    if ((s16)n1 > (s16)n0 && (s16)n1 > (s16)n2) {
        mom_wr16(ovr2_far_base(0x89f2) +
                 (u16)(a10 * 0x12c0 + row * 0x78 + col * 2), 0xaa);
        mom_wr8(pout, 2);
        OVR_07779(a10, col, row);
    } else if ((s16)n0 > (s16)n2) {
        mom_wr16(ovr2_far_base(0x89f2) +
                 (u16)(a10 * 0x12c0 + row * 0x78 + col * 2), 0xa8);
        mom_wr8(pout, 0);
        OVR_07779(a10, col, row);
    } else {
        mom_wr16(ovr2_far_base(0x89f2) +
                 (u16)(a10 * 0x12c0 + row * 0x78 + col * 2), 0xa9);
        mom_wr8(pout, 1);
        OVR_07779(a10, col, row);
    }
}

/* 0x35ab9 (OVR_06AD9) - scatter map features on layer a6: clear the layer,
 * retry until enough cells were touched, and each round walk a random
 * direction from a random start, incrementing the tile there and merging it
 * through OVR_07779.  The 5x5 visited grid at [bp-0x56] and all counters are
 * plain locals. */
void OVR_06AD9(u16 a6) {
    u16 grid[5][5];
    u16 i, j;
    s16 v18, v1a, v1c, v1e;
    u16 v2 = 0, v4 = 0;
    u16 v14 = 0, v16 = 0, v12, v20, v0e;
    u16 v22, v24, vfa, vf8, v10, v0a, v0c, k;

    for (j = 0; j < 0x28; j++)
        for (i = 0; i < 0x3c; i++)
            mom_wr16(ovr2_far_base(0x89f2) + (u16)(a6 * 0x12c0 + j * 0x78 + i * 2), 0);
    for (j = 0; j < 5; j++)
        for (i = 0; i < 5; i++)
            grid[j][i] = 0;

    v18 = 8;
    v1a = 0x10;
    v1c = 0xb;
    switch (NRD16(0x87d0)) {
    case 0: v4 = 0x168; break;
    case 1: v4 = 0x1e0; break;
    case 2: v4 = 0x2d0; break;
    }
    do {
        v14 = 0xffff;
        v16 = 1;
        while (v18 > 0) {
            v22 = (u16)(OVR_ALT_00BD4(0x2e) + 6);
            v24 = (u16)(OVR_ALT_00BD4(0x1a) + 6);
            k = (u16)(((s16)v24 / v1c) * 0xa + ((s16)v22 / v1a) * 2);
            {
                u16 *cell = (u16 *)(void *)((u8 *)grid + k);
                if (*cell == 1)
                    continue;
                *cell = 1;
            }
            v18--;
        }
        v1e = (s16)(OVR_ALT_00BD4(3) + 2);
        for (v20 = 0; (s16)v20 < v1e; v20++) {
            switch (NRD16(0x87d0)) {
            case 0: v0e = (u16)(OVR_ALT_00BD4(0xa) + 5); break;
            case 1: v0e = (u16)(OVR_ALT_00BD4(0xa) + 0xa); break;
            case 2: v0e = (u16)(OVR_ALT_00BD4(0xa) + 0x14); break;
            }
            vfa = (u16)(v22 + NRD16((u16)(0x3350 + v20 * 2)));
            vf8 = (u16)(v24 + NRD16((u16)(0x335a + v20 * 2)));
            for (v10 = 0; (s16)v10 < (s16)v0e && (s16)v2 <= (s16)v4; v10++) {
                unsigned p = ovr2_far_base(0x89f2) +
                             (u16)(a6 * 0x12c0 + vf8 * 0x78 + vfa * 2);
                if (mom_rd16(p) == 0)
                    v2++;
                mom_wr16(p, (u16)(mom_rd16(p) + 1));
                OVR_07779(a6, vfa, vf8);
                for (;;) {
                    v12 = (u16)(OVR_ALT_00BD4(4) - 1);
                    if (v12 != v14) {
                        v16 = 1;
                    } else {
                        if (OVR_ALT_00BD4((u16)(v16 * 2)) != 1)
                            continue;
                        v16++;
                    }
                    v14 = v12;
                    v0a = (u16)(vfa + NRD16((u16)(0x3334 + v12 * 2)));
                    v0c = (u16)(vf8 + NRD16((u16)(0x333e + v12 * 2)));
                    if ((s16)v0a < 2 || (s16)v0c < 4 ||
                        (s16)v0a >= 0x3a || (s16)v0c >= 0x24) {
                        v14 = 0xffff;
                        continue;
                    }
                    vfa = v0a;
                    vf8 = v0c;
                    break;
                }
            }
        }
    } while ((s16)v2 <= (s16)v4);
}

/* 0x43143 (OVR_14163) - rebuild the whole 0x4C8 record set: run the record
 * pipeline (0x1A4F, 0x1442E, 0x1650D, 0x14AA7, 0x14A0D, 0x14552, 0x14466,
 * 0x16B89), copy the +0xE byte of each 0x72-byte entry at [0x89D2] into
 * +0x6915, compute the pairwise metrics (0x1420A) and reset the per-record
 * positions at +0x6C56 / the 0x5A1A table. */
void OVR_14163(void) {
    u16 si;
    FUNC_01A4F(0x64);
    OVR_1442E();
    OVR_1650D();
    OVR_14AA7();
    OVR_14A0D();
    OVR_14552();
    OVR_14466();
    OVR_16B89();
    for (si = 0; (s16)si < (s16)NRD16(0x87d2); si++) {
        unsigned p = ovr2_far_base(0x89d2) + (u16)(si * 0x72);
        NWR8((u16)(si * 0x4c8 + 0x6915), mom_rd8(p + 0xe));
    }
    OVR_1420A();
    NWR16(0x6c56, (u16)((u16)(5 - NRD16(0x87cc)) * 0x19));
    for (si = 1; (s16)si < (s16)NRD16(0x87d2); si++) {
        NWR16((u16)(si * 0x4c8 + 0x6c56), 0x96);
        NWR16((u16)(NRD16(0x5a1a) + si * 2),
              (u16)(OVR_ALT_00BD4(0x28) + 0x50));
    }
}

/* Scratch slots for the stack buffers of OVR_0084F / OVR_00740. */
#define OVR84_B1 0xbe20u
#define OVR84_B2 0xbe28u
#define OVR74_BUF 0xbe40u

/* 0x2f82f (OVR_0084F) - draw the current menu entry: two 8-byte captions
 * copied from DS:0x2EB5/0x2EBD, the selected name, then hand over to
 * OVR_01714/OVR_015CA when the list state (0x8DE2) is not the initial 7. */
void OVR_0084F(void) {
    FUNC_00615(0x2eb5, 0x21d1, OVR84_B1, 0x21d1, 8);
    FUNC_00615(0x2ebd, 0x21d1, OVR84_B2, 0x21d1, 8);
    FUNC_015E5(0, 0, NRD16(0x52b8));
    FUNC_015E5(0xb5, 0x11, NRD16(0x8e68));
    FUNC_0088A(5, 5, 0, 0);
    FUNC_00D4D(0xf2, 1, 0x30cb);
    FUNC_015E5(0x18, 0xa,
               NRD16((u16)(0x52c6 + (u16)(s16)(s8)NRD8(0x6900) * 2)));
    OVR_ALT_00974(4, 0xf);
    FUNC_009F9(4, OVR84_B1);
    FUNC_00D4D(0x4e, 0x78, 0x6901);
    FUNC_00D4D(0x4d, 0x78, 0x6901);
    FUNC_009F9(4, OVR84_B2);
    FUNC_00D4D(0x4d, 0x77, 0x6901);
    if (NRD16(0x8de2) != 7) {
        NWR16(0x8de2, 0);
        OVR_01714((u16)(s16)(s8)NRD8(0x6900));
        OVR_015CA();
    }
}

/* 0x2f720 (OVR_00740) - run the save-name prompt: register the resources,
 * draw the menu (OVR_0084F), build the default name from 0x6901, ask
 * 0x48E3 for the file, normalize it through 0x1BD6 and write it back to
 * 0x6901.  Returns 0xFFFF when 0x48E3 reported -1, else 0. */
u16 OVR_00740(void) {
    u16 r;
    NWR16(0x52b8, FUNC_00522(0x3090, 0, NRD16(0x61ae)));
    NWR16(0x8e68, FUNC_0053F(0x3090, 0x28, NRD16(0x61ae)));
    OVR_ALT_010EE(1, 0x2abc);
    FUNC_06A75();
    FUNC_0A55B(0x34, 0x190, 1);
    OVR_0084F();
    FUNC_00AB4();
    (void)FUNC_0A663();
    FUNC_00974(3, 8, 8);
    (void)FUNC_02F79(OVR74_BUF, 0x6901);
    r = FUNC_048E3(0xc3, 0x24, 0x50, OVR74_BUF, 0xa, 0, 0, 1, 0x2ac8,
                   0xffff);
    FUNC_01BD6(OVR74_BUF);
    if ((s16)FUNC_02FDB(OVR74_BUF) < 1)
        (void)FUNC_02F79(OVR74_BUF, 0x6901);
    (void)FUNC_02F79(0x6901, OVR74_BUF);
    FUNC_0A5B7();
    if (r == 0xffff)
        return 0xffff;
    return 0;
}

/* 0x3f5f7 (OVR_10617) - draw the detail page of the selected interface
 * entry: the icon word cycles mod 0xB (or mod 8 for mode 2), the frame and
 * caption come from the 0x3510/0x351A geometry, then either the spell-book
 * (0x90A2 == 3) or the unit page captions are drawn through 0x9F9/0x98D. */
void OVR_10617(void) {
    u16 si = (NRD16(0x90a2) == 2) ? 0x32 : 0;
    u16 di;
    if (NRD16(0x90be) == 1) {
        FUNC_00D2E(0xf4, 0xb, NRD16(0x90c0));
        NWR16(0x90c0, (u16)((NRD16(0x90c0) + 1) % 0xb));
    }
    if (NRD16(0x90be) == 2) {
        FUNC_00D2E(0xf7, 8, NRD16(0x90c0));
        NWR16(0x90c0, (u16)((NRD16(0x90c0) + 1) % 8));
    }
    FUNC_00EEF();
    OVR_ALT_00974(4, 0);
    di = FUNC_012C2(0xaf, NRD16(0x910e), 0);
    FUNC_00D1C();
    FUNC_008CC(0, 0, (u16)(di + NRD16(0x9112) + si + 0xc), 0xc7);
    FUNC_016D3(NRD16(0x9112), NRD16(0x9110),
               NRD16((u16)(0x90b6 + NRD16(0x90a2) * 2)));
    if (NRD16(0x90a2) == 2)
        FUNC_015E5((u16)(NRD16(0x9112) - 0x17), (u16)(NRD16(0x9110) - 0x13),
                   NRD16((u16)(0x5c28 + NRD16(0x910c) * 2)));
    FUNC_00923();
    FUNC_0081C((u16)(NRD16(0x9112) + di + si + 0xc), NRD16(0x9110),
               (u16)(NRD16(0x9112) + di + si + 0x3e),
               (u16)(NRD16(0x9110) + 0x37), 0);
    FUNC_015E5((u16)(NRD16(0x9112) + di + si + 0xc), NRD16(0x9110),
               NRD16((u16)((NRD16(0x909c) == 0 ? 0x90ae : 0x90a6) +
                      NRD16(0x90a2) * 2)));
    if (NRD16(0x90a0) != 0) {
        FUNC_0188D(NRD16(0x90a0), NRD16(0x61ac));
        FUNC_02FA4((u16)(NRD16(0x9112) + di + NRD16(0x909a) + si + 0x10),
                   (u16)(NRD16(0x9110) + NRD16(0x9098)), NRD16(0x61ac));
    }
    if (NRD16(0x909e) != 0) {
        FUNC_0188D(NRD16(0x909e), NRD16(0x61ac));
        FUNC_02FA4((u16)(NRD16(0x9112) + di + NRD16(0x9094) + si + 0x10),
                   (u16)(NRD16(0x9110) + NRD16(0x9096)), NRD16(0x61ac));
    }
    if (NRD16(0x90a2) == 3) {
        FUNC_009F9(4, 0x34c4);
        FUNC_00974(4, 0xf, 0xf);
        FUNC_0098D((u16)(NRD16(0x9112) + si + 0xb), (u16)(NRD16(0x9110) + 9),
                   (u16)(di + 1), NRD16(0x910e), 0);
        FUNC_0098D((u16)(NRD16(0x9112) + si + 0xa), (u16)(NRD16(0x9110) + 9),
                   (u16)(di + 1), NRD16(0x910e), 0);
        FUNC_00974(4, 4, 0xf);
        FUNC_00A3D(0x15);
    } else {
        FUNC_009F9(4, (u16)(NRD16(0x90a2) * 5 + 0x34e8));
        FUNC_00974(4, 0xf, 0xf);
        FUNC_0098D((u16)(NRD16(0x9112) + si + 0xb), (u16)(NRD16(0x9110) + 9),
                   (u16)(di + 1), NRD16(0x910e), 0);
        FUNC_0098D((u16)(NRD16(0x9112) + si + 0xa), (u16)(NRD16(0x9110) + 9),
                   (u16)(di + 1), NRD16(0x910e), 0);
        FUNC_009F9(4, (u16)(NRD16(0x90a2) * 5 + 0x34fc));
    }
    FUNC_0098D((u16)(NRD16(0x9112) + si + 0xa), (u16)(NRD16(0x9110) + 8),
               (u16)(di + 1), NRD16(0x910e), 0);
    if (NRD16(0x90be) == 1) {
        FUNC_00D2E(0xf4, 0xb, NRD16(0x90c0));
        NWR16(0x90c0, (u16)((NRD16(0x90c0) + 1) % 0xb));
    }
    if (NRD16(0x90be) == 2) {
        FUNC_00D2E(0xf7, 8, NRD16(0x90c0));
        NWR16(0x90c0, (u16)((NRD16(0x90c0) + 1) % 8));
    }
}

/* Scratch slots for OVR_00B9C's two 5-byte stack strings. */
#define OVRB1 0xbe50u
#define OVRB2 0xbe58u

/* Draw one icon row: for each of `count` entries, the 0x8D52 index selects
 * a word of the 3-entry table at `table`, drawn at x = *di, y = 0x87. */
static void ovr_b9c_icons(u16 count, u16 table, u16 *di) {
    u16 si;
    for (si = 0; (s16)si < (s16)count; si++) {
        u16 t = NRD16((u16)(0x8d52 + si * 2));
        FUNC_015E5(*di, 0x87, NRD16((u16)(table + t * 2)));
        *di = (u16)(*di + 8);
    }
}

/* 0x2fb7c (OVR_00B9C) - draw the icon-summary page: two 5-byte captions
 * from DS:0x2ECD/0x2ED2, the selected name and title, then the five icon
 * rows (counts 0x6960/0x695C/0x695A/0x6962/0x695E from tables
 * 0x8DE6/0x8DEC/0x8DF2/0x8DF8/0x8DFE) before the list footer. */
void OVR_00B9C(void) {
    u16 di;
    FUNC_00615(0x2ecd, 0x21d1, OVRB1, 0x21d1, 5);
    FUNC_00615(0x2ed2, 0x21d1, OVRB2, 0x21d1, 5);
    FUNC_015E5(0, 0, NRD16(0x52b8));
    FUNC_015E5(0x9e, 0, NRD16(0x8e68));
    FUNC_0088A(5, 5, 0, 0);
    FUNC_00D4D(0xf2, 1, 0x30d9);
    FUNC_015E5(0x18, 0xa,
               NRD16((u16)(0x52c6 + (u16)(s16)(s8)NRD8(0x6900) * 2)));
    OVR_ALT_00974(4, 0xf);
    FUNC_009F9(4, OVRB1);
    FUNC_00D4D(0x4e, 0x78, 0x6901);
    FUNC_00D4D(0x4d, 0x78, 0x6901);
    FUNC_009F9(4, OVRB2);
    FUNC_00D4D(0x4d, 0x77, 0x6901);
    di = 0x24;
    ovr_b9c_icons(NRD16(0x6960), 0x8de6, &di);
    ovr_b9c_icons(NRD16(0x695c), 0x8dec, &di);
    ovr_b9c_icons(NRD16(0x695a), 0x8df2, &di);
    ovr_b9c_icons(NRD16(0x6962), 0x8df8, &di);
    ovr_b9c_icons(NRD16(0x695e), 0x8dfe, &di);
    OVR_015CA();
}

/* Scratch slot for OVR_00968's 8-byte stack string. */
#define OVR96_B 0xbe60u

/* 0x2f948 (OVR_00968) - icon-menu loop: register the 0x3090 resource set,
 * build the five entry records at 0x8E0C from 0x5D6B, then poll 0x7CDA;
 * a matching entry selects one of the five icon pages (0x6916 = 1/0/3/2/4
 * for entries 0..4) and returns 0x63, the escape key returns 6. */
u16 OVR_00968(void) {
    u16 si, di = 0, key, esc;
    u16 flag = 0;   /* [bp-2] */
    FUNC_00615(0x2ec5, 0x21d1, OVR96_B, 0x21d1, 8);
    NWR16(0x52b8, FUNC_00522(0x3090, 0, NRD16(0x61ae)));
    NWR16(0x8e68, FUNC_0053F(0x3090, 0x2e, NRD16(0x61ae)));
    for (si = 0; si < 0xf; si++)
        NWR16((u16)(0x8de6 + si * 2),
              FUNC_0053F(0x3090, (u16)(si + 0x18), NRD16(0x61ae)));
    NWR16(0x8dd6, FUNC_0053F(0x3090, 0x35, NRD16(0x61ae)));
    OVR_ALT_010EE(1, 0x2abc);
    FUNC_06A75();
    NWR16(0x8e0c, FUNC_05D6B(0xaf, 0x15, 0x139, 0x37, 0x3049, 0xffff));
    NWR16(0x8e0e, FUNC_05D6B(0xaf, 0x38, 0x139, 0x5d, 0x3049, 0xffff));
    NWR16(0x8e10, FUNC_05D6B(0xaf, 0x5e, 0x139, 0x80, 0x3049, 0xffff));
    NWR16(0x8e12, FUNC_05D6B(0xaf, 0x81, 0x139, 0xa2, 0x3049, 0xffff));
    NWR16(0x8e14, FUNC_05D6B(0xaf, 0xa3, 0x139, 0xc7, 0x3049, 0xffff));
    esc = FUNC_05FF9(0x3059);
    FUNC_0A55B(0x43, 0x190, 1);
    OVR_045AE();
    for (;;) {
        if (di) {
            FUNC_0A5B7();
            FUNC_021E9();
            return 0x63;
        }
        FUNC_00102();
        key = FUNC_07CDA();
        if (key == esc)
            return 6;
        for (si = 0; si < 5; si++) {
            if (NRD16((u16)(0x8e0c + si * 2)) != key)
                continue;
            switch (si) {
            case 0: NWR8(0x6916, 1); break;
            case 1: NWR8(0x6916, 0); break;
            case 2: NWR8(0x6916, 3); break;
            case 3: NWR8(0x6916, 2); break;
            case 4: NWR8(0x6916, 4); break;
            }
            di = 1;
        }
        if (di)
            continue;
        OVR_00B9C();
        FUNC_00AB4();
        (void)FUNC_0A663();
        if (flag == 0) {
            flag = 1;
            FUNC_00D75();
        }
        FUNC_00128(2);
    }
}

/* 0x3f3d4 (OVR_103F4) - open a detail page: select the resource group by
     * aA/a10 through OVR_10264, choose the 0x910C geometry slot from the five
     * 0x695A weights, store the page parameters in the 0x90xx globals, draw
     * the frame and either OVR_10617 (mode 1) or 0x4020, then the icon line
     * OVR_11DA0. */
void OVR_103F4(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12,
               u16 a14, u16 a16, u16 a18, u16 a1A, u16 a1C, u16 a1E) {
    u16 di = aA;
    u16 si = a10;
    u16 v;
    OVR_10264(di, si);
    NWR16(0x910c, 3);
    if ((s16)NRD16(0x695a + NRD16(0x910c) * 2) < (s16)NRD16(0x695e))
        NWR16(0x910c, 2);
    if ((s16)NRD16(0x695a + NRD16(0x910c) * 2) < (s16)NRD16(0x6962))
        NWR16(0x910c, 4);
    if ((s16)NRD16(0x695a + NRD16(0x910c) * 2) < (s16)NRD16(0x695a))
        NWR16(0x910c, 0);
    if ((s16)NRD16(0x695a + NRD16(0x910c) * 2) < (s16)NRD16(0x695c))
        NWR16(0x910c, 1);
    switch (NRD16(0x910c)) {
    case 0: NWR16(0x910c, 0); break;
    case 1: NWR16(0x910c, 1); break;
    case 2: NWR16(0x910c, 2); break;
    case 3: NWR16(0x910c, 3); break;
    case 4: NWR16(0x910c, 4); break;
    }
    NWR16(0x90be, a1C);
    NWR16(0x90c0, 0);
    FUNC_00AB4();
    if (NRD16(0x34e6) == 2)
        FUNC_00D75();
    if (a1E == 1) {
        FUNC_00D1C();
        FUNC_00F19(0, 0, 0x13f, 0xc7, 3);
    }
    FUNC_00EAC();
    NWR16(0x910e, aC);
    NWR16(0x90a0, si);
    NWR16(0x909e, a16);
    NWR16(0x90a2, di);
    NWR16(0x909c, aE);
    NWR16(0x909a, a12);
    NWR16(0x9098, a14);
    NWR16(0x9094, a18);
    NWR16(0x9096, a1A);
    NWR16(0x90c0, 0);
    OVR_ALT_00974(4, 0);
    v = FUNC_012C2(0xaf, aC, 0);
    NWR16(0x9112, (u16)(a6 - (s16)((s16)(v + 0x60) / 2)));
    NWR16(0x9110, a8);
    FUNC_0A55B(0x57, 0x1a8, 1);
    FUNC_015AE(NRD16((u16)(0x90b6 + NRD16(0x90a2) * 2)));
    if (si != 0)
        FUNC_015AE(si);
    FUNC_00C27(0xe0, 0xff);
    FUNC_00C4A(0xc6, 0xc6);
    FUNC_00AEC();
    FUNC_00AB4();
    if (NRD16(0x34e6) == 1) {
        FUNC_00D1C();
        OVR_10617();
    } else {
        FUNC_04020();
    }
    FUNC_00C27(0, 0xdf);
    FUNC_00C4A(0xc6, 0xc6);
    FUNC_00AEC();
    FUNC_0A5B7();
    FUNC_00B22();
    FUNC_00923();
    OVR_11DA0();
}

/* 0x3f954 (OVR_10974) - twin of OVR_103F4 with the 0x910C-dependent x
   * position: the argument at [bp+0x1E] is overwritten with zero, so the
   * framed-rectangle branch is dead.  Draws the frame at 0x61 and the same
   * detail page / icon line. */
void OVR_10974(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12,
               u16 a14, u16 a16, u16 a18, u16 a1A, u16 a1C, u16 a1E) {
    u16 di = aA;
    u16 si = a10;
    u16 v;
    (void)a6;
    OVR_10264(di, si);
    a1E = 0;
    NWR16(0x910c, 3);
    if ((s16)NRD16(0x695a + NRD16(0x910c) * 2) < (s16)NRD16(0x695e))
        NWR16(0x910c, 2);
    if ((s16)NRD16(0x695a + NRD16(0x910c) * 2) < (s16)NRD16(0x6962))
        NWR16(0x910c, 4);
    if ((s16)NRD16(0x695a + NRD16(0x910c) * 2) < (s16)NRD16(0x695a))
        NWR16(0x910c, 0);
    if ((s16)NRD16(0x695a + NRD16(0x910c) * 2) < (s16)NRD16(0x695c))
        NWR16(0x910c, 1);
    switch (NRD16(0x910c)) {
    case 0: NWR16(0x910c, 0); break;
    case 1: NWR16(0x910c, 1); break;
    case 2: NWR16(0x910c, 2); break;
    case 3: NWR16(0x910c, 3); break;
    case 4: NWR16(0x910c, 4); break;
    }
    NWR16(0x90be, a1C);
    NWR16(0x90c0, 0);
    FUNC_00AB4();
    if (NRD16(0x34e6) == 2)
        FUNC_00D75();
    if (a1E == 1) {
        FUNC_00D1C();
        FUNC_00F19(0, 0, 0x13f, 0xc7, 3);
    }
    FUNC_00EAC();
    NWR16(0x910e, aC);
    NWR16(0x90a0, si);
    NWR16(0x909e, a16);
    NWR16(0x90a2, di);
    NWR16(0x909c, aE);
    NWR16(0x909a, a12);
    NWR16(0x9098, a14);
    NWR16(0x9094, a18);
    NWR16(0x9096, a1A);
    NWR16(0x90c0, 0);
    OVR_ALT_00974(4, 0);
    v = FUNC_012C2(0xaf, aC, 0);
    (void)v;
    if ((s16)NRD16((u16)(0x3510 + NRD16(0x910c) * 2)) < 0)
        NWR16(0x9112, (u16)(6 - NRD16((u16)(0x3510 + NRD16(0x910c) * 2))));
    else
        NWR16(0x9112, 6);
    NWR16(0x9110, a8);
    FUNC_0A55B(0x61, 0x1a8, 1);
    FUNC_015AE(NRD16((u16)(0x90b6 + NRD16(0x90a2) * 2)));
    if (si != 0)
        FUNC_015AE(si);
    FUNC_00AB4();
    FUNC_00C27(0, 0xf3);
    FUNC_00C4A(0xc6, 0xc6);
    FUNC_00AEC();
    if (NRD16(0x34e6) == 1) {
        FUNC_00D1C();
        OVR_10617();
    } else {
        FUNC_04020();
    }
    FUNC_00C27(0, 0xdf);
    FUNC_00C4A(0xc6, 0xc6);
    FUNC_00AEC();
    FUNC_0A5B7();
    FUNC_00B22();
    FUNC_00923();
    OVR_11DA0();
}

/* Scratch slots for OVR_18592's stack string and 16-byte caption. */
#define OVR185_STR 0xbe70u
#define OVR185_BUF 0xbea0u

/* 0x47572 (OVR_18592) - draw the item-detail table: build the caption
 * array, assemble the title string at [0x52B4] from the 0x3C91..0x3C9B
 * literals, then for the first ten entries with a positive count at 0x897E
 * draw the row name (0x88B6 + i*0x14), its 0x3BEE-indexed label and the
 * count scaled by 100/0x1F40 through the 0x5FE/0x634 helpers. */
void OVR_18592(void) {
    static const u8 caption[0x10] = {
        0xf6, 0x31, 0xb0, 0xa2, 0xb2, 0xb3, 0x33, 0xb4,
        0xb8, 0xb9, 0xd5, 0xba, 0xf6, 0xf6, 0xf6, 0xf6
    };
    u16 si, di, n;
    (void)FUNC_02F79(OVR185_STR, 0x3c91);
    for (si = 0; si < 0x10; si++)
        NWR8((u16)(OVR185_BUF + si), caption[si]);
    FUNC_00D1C();
    FUNC_00923();
    FUNC_00EEF();
    FUNC_009F9(2, OVR185_BUF);
    FUNC_0088A(5, 0xf, 0, 0);
    FUNC_0096B(0xfa);
    (void)FUNC_02F79(NRD16(0x52b4), 0x3c93);
    (void)FUNC_02F40(NRD16(0x52b4), OVR185_STR);
    (void)FUNC_02F40(NRD16(0x52b4), 0x3c98);
    (void)FUNC_02F40(NRD16(0x52b4), OVR185_STR);
    (void)FUNC_02F40(NRD16(0x52b4), 0x3c9b);
    FUNC_00D4D(0xa0, 7, 0x52b4);
    for (si = 0; si < 0x10; si++)
        NWR8((u16)(OVR185_BUF + si), 0xb3);
    NWR8(OVR185_BUF, 0xf6);
    FUNC_009F9(2, OVR185_BUF);
    FUNC_0088A(2, 0xf, 0, 0);
    FUNC_0096B(0xfa);
    n = 0x48;
    di = 0x2a;
    for (si = 0; si < 0xa; si++) {
        u16 count = NRD16((u16)(0x897e + si * 2));
        if ((s16)count <= 0)
            continue;
        if (si == 0) {
            FUNC_00D18(n, di, 0x3ca0);
        } else {
            (void)FUNC_02612((u16)(si + 1), NRD16(0x52b2), 0xa);
            (void)FUNC_02F79(NRD16(0x52b4), NRD16(0x52b2));
            (void)FUNC_02F40(NRD16(0x52b4), 0x3ca7);
            FUNC_00D18(n, di, NRD16(0x52b4));
        }
        (void)FUNC_02F79(NRD16(0x52b4), (u16)(si * 0x14 + 0x88b6));
        (void)FUNC_02F40(NRD16(0x52b4), 0x3ca9);
        (void)FUNC_02F40(NRD16(0x52b4),
                        NRD16((u16)(0x3bee + NRD16((u16)(0x8992 + si * 2)) * 2)));
        FUNC_00F9F((u16)(n + 9), di, NRD16(0x52b4));
        FUNC_00D88((u16)(n + 0xaa), di, count);
        {
            u16 pc = (u16)FUNC_00634(
                FUNC_005FE(0x64, (u32)(s32)(s16)count), 0x1f40);
            (void)FUNC_02612(pc, NRD16(0x52b2), 0xa);
        }
        (void)FUNC_02F79(NRD16(0x52b4), 0x3cb2);
        (void)FUNC_02F40(NRD16(0x52b4), NRD16(0x52b2));
        (void)FUNC_02F40(NRD16(0x52b4), 0x3cb4);
        FUNC_00D18((u16)(n + 0xc6), di, NRD16(0x52b4));
        di = (u16)(di + 0xd);
    }
}

/* 0x473d0 (OVR_183F0) - item list screen: register the 0x3C87 resource,
 * set up the two 0x64-entry tables at 0x52B4/0x52B2, then loop drawing
 * OVR_18592 until the key matches the 0x5D6B escape record. */
void OVR_183F0(void) {
    s16 si = 0;
    u16 v6, v4;
    FUNC_0A5B7();
    OVR_ALT_010EE(1, 0x1f60);
    FUNC_06A75();
    FUNC_0197F();
    FUNC_00D1C();
    FUNC_0081C(0, 0, 0x13f, 0xc7, 0);
    (void)FUNC_0A663();
    FUNC_00D1C();
    {
        u16 r = FUNC_00522(0x3c87, 0, NRD16(0x61ae));
        FUNC_015E5(0, 0, r);
    }
    FUNC_00AB4();
    FUNC_00EAC();
    FUNC_00F32();
    NWR16(0x52b4, FUNC_0042E(0x64));
    NWR16(0x52b2, FUNC_00465(0x64));
    FUNC_021E9();
    FUNC_0A55B(0x20, 0x1e8, 2);
    while (si == 0) {
        FUNC_00102();
        FUNC_06A75();
        v6 = FUNC_05D6B(0, 0, 0x13f, 0xc7, 0x3c8f, 0xffff);
        v4 = FUNC_07CDA();
        if (v4 == v6)
            si = (s16)0xffff;
        if (si != 0)
            break;
        OVR_18592();
        FUNC_019D9();
        FUNC_00128(2);
    }
    FUNC_06A75();
    FUNC_00923();
    FUNC_06A75();
    FUNC_0A5B7();
    FUNC_021E9();
    FUNC_0197F();
    FUNC_00A0A(0, 0xffff);
    FUNC_00D34();
    FUNC_00C4A(0, 0xff);
    FUNC_00C27(0, 0xdf);
    FUNC_00B09();
    FUNC_00D1C();
    FUNC_0081C(0, 0, 0x13f, 0xc7, 0);
    (void)FUNC_0A663();
    FUNC_00AB4();
    OVR_ALT_010EE(1, 0x1f54);
}

/* 0x3df90 (OVR_0EFB0) - spell-book page: register the 0x3530 resources,
 * lay out the text origin from the 0x34E2/0x34E4 offsets and the measured
 * title width, draw the frame and the two text blocks, then wait for a key
 * (abs()'d through 0x2C8) matching one of the two records; returns 1 for
 * the second record, 0 otherwise. */
u16 OVR_0EFB0(u16 a6) {
    u16 si, di = 0, key = 0;
    u16 v2, v6, v8, vC, vA;
    u16 vE = 0;
    FUNC_00AB4();
    FUNC_009F9(0, 0x34c9);
    OVR_11D56();
    NWR16(0x9092, FUNC_00522(0x3530, 0, NRD16(0x61ae)));
    NWR16(0x9090, FUNC_0053F(0x3530, 1, NRD16(0x61ae)));
    NWR16(0x908e, FUNC_0053F(0x3530, 3, NRD16(0x61ae)));
    NWR16(0x908c, FUNC_0053F(0x3530, 4, NRD16(0x61ae)));
    FUNC_00D75();
    NWR16(0x910e, a6);
    FUNC_00974(4, 4, 0xf);
    si = FUNC_01264(0xa6, a6);
    v2 = (u16)(si + 0x22);
    NWR16(0x9112, (u16)(NRD16(0x34e2) + 0x44));
    NWR16(0x9110, (u16)((u16)((s16)(0xc8 - v2) / 2) + NRD16(0x34e4)));
    FUNC_06A75();
    v6 = FUNC_05C1B((u16)(NRD16(0x9112) + 0x65),
                   (u16)(NRD16(0x9110) + si + 0xf), 0x3538,
                   NRD16(0x908e), 0x3539, 0xffff);
    v8 = FUNC_05C1B((u16)(NRD16(0x9112) + 0x12),
                   (u16)(NRD16(0x9110) + si + 0xf), 0x3538,
                   NRD16(0x908c), 0x353b, 0xffff);
    vC = FUNC_05D6B(NRD16(0x9112), NRD16(0x9110),
                   (u16)(NRD16(0x9112) + 0xb9), (u16)(NRD16(0x9110) + 0x3f),
                   0x3538, 0xffff);
    vA = FUNC_05D6B(0, 0, 0x13f, 0xc7, 0x353d, 0xffff);
    (void)vC; (void)vA;
    FUNC_0A55B(0x25, 0x1a8, 1);
    while (di == 0) {
        key = FUNC_002C8(FUNC_07CDA());
        if (key == 0xffff || key == v8) { di = 1; vE = 0; }
        if (key == v6) { di = 1; vE = 1; }
        OVR_0F1A1();
        FUNC_019D9();
    }
    FUNC_0A5B7();
    FUNC_06A75();
    FUNC_00B22();
    FUNC_00923();
    OVR_11DA0();
    return vE;
}

/* 0x3cecc (OVR_0DEEC) - expand one map record: for every cell copy the
 * six bytes of the 6-byte tile descriptor at [0x5BAC] + tile*6 into the six
 * planes at [0x89C2] (+0, +0x960, +0x12C0, +0x1C20, +0x2580, +0x2EE0), then
 * when the flag byte at [0x89CA] has bit 8 set force the five plane bytes to
 * 1 (record 0) or 0 and mark +0x2EE0 as 0xFF. */
void OVR_0DEEC(u16 a6) {
    u16 row, col;
    for (row = 0; row < 0x28; row++)
        for (col = 0; col < 0x3c; col++) {
            unsigned dst = ovr2_far_base(0x89c2) +
                           (u16)(a6 * 0x3840 + row * 0x3c + col);
            u16 tile = mom_rd16(ovr2_far_base(0x89f2) +
                                (u16)(a6 * 0x12c0 + row * 0x78 + col * 2));
            {
                unsigned s = ovr2_far_base(0x5bac) + (u16)(tile * 6);
                mom_wr8(dst + 0x960, mom_rd8(s + 1));
                mom_wr8(dst, mom_rd8(s));
                mom_wr8(dst + 0x12c0, mom_rd8(s + 2));
                mom_wr8(dst + 0x1c20, mom_rd8(s + 3));
                mom_wr8(dst + 0x2580, mom_rd8(s + 4));
                mom_wr8(dst + 0x2ee0, mom_rd8(s + 5));
            }
            {
                unsigned p2 = ovr2_far_base(0x89ca) +
                              (u16)(a6 * 0x960 + row * 0x3c + col);
                if ((mom_rd8(p2) & 8) == 0)
                    continue;
                if (a6 == 0) {
                    mom_wr8(dst + 0x960, 1);
                    mom_wr8(dst, 1);
                    mom_wr8(dst + 0x12c0, 1);
                    mom_wr8(dst + 0x1c20, 1);
                    mom_wr8(dst + 0x2580, 1);
                } else {
                    mom_wr8(dst + 0x960, 0);
                    mom_wr8(dst, 0);
                    mom_wr8(dst + 0x12c0, 0);
                    mom_wr8(dst + 0x1c20, 0);
                    mom_wr8(dst + 0x2580, 0);
                }
                mom_wr8(dst + 0x2ee0, 0xff);
            }
        }
}

/* Scratch slots for OVR_0336A's two 6-byte stack blocks (they sit just
 * above the last pushed argument and are read by the 0x21D2 alternate
 * entry as its extended frame). */
#define OVR336_A 0xbec0u   /* [bp-0x12], copied from DS:0x2FBC */
#define OVR336_B 0xbec6u   /* [bp-0x18], copied from DS:0x2FC2 */

/* Register ten menu entries through 0x5D6B into 0x8E0C[]. */
static void ovr336_regs(u16 base, u16 *pc) {
    u16 si, di;
    for (si = 0; si < 2; si++)
        for (di = 0; di < 5; di++) {
            NWR16((u16)(0x8e0c + *pc * 2),
                  FUNC_05D6B((u16)(si * 0x4a + 0xaa),
                             (u16)(base + di * 7),
                             (u16)(si * 0x4e + 0xf0),
                             (u16)(base + di * 7 + 5),
                             0x3049, 0xffff));
            (*pc)++;
        }
}

/* Fill the 0x1E-slot grid at 0x85B0 for one row group. */
static void ovr336_grid(u16 sel, u16 group, u16 add) {
    u16 si;
    for (si = 0; si < 0xa; si++)
        NWR16((u16)(0x85b0 + (u16)((si + group * 0xa) * 0xa)),
              (u16)(sel * 0x28 + si + add));
}

/* 0x3234a (OVR_0336A) - build the 0x1E-entry menu grid: copy two 6-byte
 * records from DS:0x2FBC/0x2FC2 into the extended call frame, pick the
 * selected 0x695A slot, register up to three groups of ten entries at
 * 0x8E0C (geometry from the 0x2C2E/0x2C42/0x2C56 counts) and fill the grid
 * at 0x85B0, then read 0x1E bytes through the 0x21D2 alternate entry. */
void OVR_0336A(void) {
    u16 sel = 0, p2, p4 = 0, p6, pC = 0, pA = 0x27, si;
    FUNC_00615(0x2fbc, 0x21d1, OVR336_A, 0x21d1, 6);
    FUNC_00615(0x2fc2, 0x21d1, OVR336_B, 0x21d1, 6);
    if (NRD16(0x8e9c) == 2) sel = 2;
    if (NRD16(0x8e9c) == 1) sel = 1;
    if (NRD16(0x8e9c) == 0) sel = 0;
    if (NRD16(0x8e9c) == 3) sel = 3;
    if (NRD16(0x8e9c) == 4) sel = 4;
    p2 = (u16)(NRD16((u16)(0x695a + NRD16(0x8e9c) * 2)) - 1);
    for (si = 0; si < 0x1e; si++)
        NWR16((u16)(0x85b0 + si * 0xa), 0xffff);
    if ((s16)p2 > 0) {
        p6 = (u16)(p2 - 1);
        if ((s16)NRD16((u16)(0x2c2e + p6 * 2)) > 0 &&
            (s16)NRD16((u16)(0x2c2e + p6 * 2)) < 0xa) {
            ovr336_regs(pA, &pC);
            ovr336_grid(sel, p4, 1);
            p4++;
        }
        if ((s16)NRD16((u16)(0x2c42 + p6 * 2)) > 0) {
            pA = (u16)(p4 * 0x33 + 0x27);
            ovr336_regs(pA, &pC);
            ovr336_grid(sel, p4, 0xb);
            p4++;
        }
        if ((s16)NRD16((u16)(0x2c56 + p6 * 2)) > 0) {
            pA = (u16)(p4 * 0x33 + 0x27);
            ovr336_regs(pA, &pC);
            ovr336_grid(sel, p4, 0x15);
            p4++;
        }
    }
    OVR_ALT_021D2(0x85b0, 0x1e);
}

/* 0x38f51 (OVR_09F71) - tile remap pass over the two map layers: each
 * special tile id is replaced according to a random direction value
 * (0xA2/A3/A5/A6/A7 through the two jump tables at CS:0x56DB/0x56D3),
 * after the 0x34AF caption block was handed to the 0xEFB alternate entry. */
void OVR_09F71(void) {
    u16 buf = FUNC_0042E(0xa00);
    u16 layer, row, col, v;
    OVR_ALT_009FB(0x34af, 0, buf, 0, 5, 0x200);
    for (layer = 0; layer < 2; layer++)
        for (row = 0; row < 0x28; row++)
            for (col = 0; col < 0x3c; col++) {
                unsigned p = ovr2_far_base(0x89f2) +
                             (u16)(layer * 0x12c0 + row * 0x78 + col * 2);
                u16 t = mom_rd16(p);
                if (t == 0xa2) {
                    v = OVR_ALT_00BD4(4);
                    if (v == 1) t = 0xa2;
                    else if (v == 2) t = 0xb4;
                    else if (v == 3) t = 0xac;
                    else if (v == 4) t = 0xad;
                } else if (t == 0xa3) {
                    v = OVR_ALT_00BD4(3);
                    if (v == 1) t = 0xa3;
                    else if (v == 2) t = 0xb7;
                    else if (v == 3) t = 0xb8;
                } else if (t == 0xa5) {
                    v = OVR_ALT_00BD4(4);
                    if (v == 1) t = 0xa5;
                    else if (v == 2) t = 0xae;
                    else if (v == 3) t = 0xaf;
                    else if (v == 4) t = 0xb0;
                } else if (t == 0xa6) {
                    v = OVR_ALT_00BD4(3);
                    if (v == 1) t = 0xa6;
                    else if (v == 2) t = 0xb1;
                    else if (v == 3) t = 0xb2;
                } else if (t == 0xa7) {
                    v = OVR_ALT_00BD4(3);
                    if (v == 1) t = 0xa7;
                    else if (v == 3) t = 0xb5;
                    else if (v == 4) t = 0xb6;
                }
                mom_wr16(p, t);
            }
}

static u16 ovr2_sx8(u8 v) { return (u16)(s16)(s8)v; }

/* 0x3c6c3 (OVR_0D6E3) - procedural map fill for record a6: clear the
 * 0x960-byte arrays at [0x89CE]/[0x89CA], then walk the grid in steps of 4
 * (record 0) or 3, placing a random feature tile at each free cell whose
 * neighbourhood classifiers agree. */
void OVR_0D6E3(u16 a6) {
    u16 row, col, i, di, si, v8, vA;
    u16 step = (a6 == 0) ? 4 : 3;
    unsigned base2 = ovr2_far_base(0x89ce);
    unsigned baseF = ovr2_far_base(0x89ca);
    for (row = 0; row < 0x28; row++)
        for (col = 0; col < 0x3c; col++) {
            u16 idx = (u16)(a6 * 0x960 + row * 0x3c + col);
            mom_wr8(base2 + idx, 0);
            mom_wr8(baseF + idx, 0);
        }
    for (row = 0; (s16)row < 0x28; row = (u16)(row + step))
        for (col = 0; (s16)col < 0x3c; col = (u16)(col + step)) {
            u16 ridx;
            di = (u16)(row + OVR_ALT_00BD4((u16)(step * 2)));
            si = (u16)(col + OVR_ALT_00BD4((u16)(step * 2)));
            vA = 0;
            v8 = 0;
            for (i = 0; i < 0x66; i++) {
                unsigned p = ovr2_far_base(0x89d6) + (u16)(i * 0x18);
                if (ovr2_sx8(mom_rd8(p + 2)) == a6 &&
                    ovr2_sx8(mom_rd8(p)) == si &&
                    ovr2_sx8(mom_rd8(p + 1)) == di)
                    v8 = 1;
            }
            for (i = 0; i < 6; i++) {
                unsigned p = ovr2_far_base(0x89da) + (u16)(i * 4);
                if (ovr2_sx8(mom_rd8(p)) == si &&
                    ovr2_sx8(mom_rd8(p + 1)) == di)
                    v8 = 1;
            }
            for (i = 0; (s16)i < (s16)NRD16(0x87ca); i++) {
                unsigned p = ovr2_far_base(0x89d2) + (u16)(i * 0x72);
                if (ovr2_sx8(mom_rd8(p + 0x11)) == a6 &&
                    ovr2_sx8(mom_rd8(p + 0xf)) == si &&
                    ovr2_sx8(mom_rd8(p + 0x10)) == di)
                    vA = 1;
            }
            ridx = (u16)(di * 0x3c + si);
            if (mom_rd8(base2 + ridx) != 0)
                continue;
            if (vA)
                continue;
            if (v8)
                continue;
            /* the original's 2..0x26 / 2..0x3A bounds test cannot fail */
            if (OVR_0EA3C(si, di, a6) == 1 ||
                (OVR_0E77B(si, di, a6) == 1 && OVR_ALT_00BD4(2) == 1)) {
                unsigned p = ovr2_far_base(0x89f2) +
                             (u16)(a6 * 0x12c0 + di * 0x78 + si * 2);
                switch ((u16)(OVR_ALT_00BD4(7) - 1)) {
                case 0: case 1: case 2: mom_wr16(p, 0xa4); break;
                case 3: case 4: case 5: mom_wr16(p, 0xab); break;
                case 6: mom_wr16(p, 0xa6); break;
                }
            }
            if (OVR_0E77B(si, di, a6) == 1)
                mom_wr8(base2 + ridx, 0x40);
            if (OVR_0E8FE(si, di, a6) == 1)
                mom_wr8(base2 + ridx, (u8)OVR_0DBBD(a6));
            if (OVR_0E949(si, di, a6) == 1)
                mom_wr8(base2 + ridx, (u8)OVR_0DB31(a6));
            if (OVR_0E994(si, di, a6) == 1)
                mom_wr8(base2 + ridx, 0x80);
            if (OVR_0E9DF(si, di, a6) == 1)
                mom_wr8(base2 + ridx, (u8)OVR_0DACF(a6));
        }
}

/* Scratch slot for OVR_0D0C3's 0x18-byte stack buffer. */
#define OVR_D0C3_BUF 0xbed0u

/* 0x3c0a3 (OVC_0D0C3) - draw a framed block: resource 0x118 through 0x42E,
 * the 0x34B8 caption through the 0xEFB alternate entry, then up to 0xC8
 * random table entries scanned against the 0x72-byte records at [0x89D2]
 * until one matches (each record copied into the stack buffer by 0x55D).
 * The matching record's name is finally copied to a8:aA. */
void OVR_0D0C3(u16 a6, u16 a8, u16 aA) {
    u16 di = FUNC_0042E(0x118);
    u16 si, n = 0, sel = 0;
    OVR_ALT_009FB(0x34b8, 0, di, a6, 1, 0x118);
    for (;;) {
        n++;
        sel = (u16)(OVR_ALT_00BD4(0x14) - 1);
        for (si = 0; (s16)si < (s16)NRD16(0x87ca); si++) {
            FUNC_0055D(OVR_D0C3_BUF, 0,
                       (u16)(NRD16(0x89d2) + si * 0x72), NRD16(0x89d4));
            if (FUNC_02F9B(OVR_D0C3_BUF, (u16)(di + sel * 0xe)) != 0)
                continue;
            if ((s16)n < 0xc8)
                goto next;
            OVR_ALT_009FB(0x34b8, 0, di,
                          (u16)(OVR_ALT_00BD4(0xe) - 1), 1, 0x118);
        }
        break;
    next: ;
    }
    FUNC_0055D(a8, aA, (u16)(di + sel * 0xe), 0);
}

/* Tile word of the map at [0x89f2] (record, column, row). */
static u16 ovr2_tile(u16 rec, u16 col, u16 row) {
    return mom_rd16(ovr2_far_base(0x89f2) +
                    (u16)(rec * 0x12c0 + row * 0x78 + col * 2));
}
static void ovr2_set_tile(u16 rec, u16 col, u16 row, u16 v) {
    mom_wr16(ovr2_far_base(0x89f2) +
             (u16)(rec * 0x12c0 + row * 0x78 + col * 2), v);
}

/* 0x33ff4 (OVR_05014) - edge pass over record a6: every cell 1..0x3A x
 * 1..0x26 whose tile is 0xA8/0xA9/0xAA or listed in the six 4-byte records
 * at [0x89da], and whose four orthogonal neighbours pass 0x2D64C, spawns
 * up to 0xBD4(8)+1 random 3x3-neighbourhood marks: a mark whose 0x2D718
 * and 0x2D6BC checks pass and whose 9-way neighbour table (CS:0x703)
 * decides a flag is merged with OVR_07779 and stored as tile 0xA2. */
void OVR_05014(u16 a6) {
    u16 di, si, i;
    for (di = 1; (s16)di < 0x27; di++)
        for (si = 1; (s16)si < 0x3b; si++) {
            u16 t = ovr2_tile(a6, si, di);
            u16 hit = 0;
            for (i = 0; i < 6; i++) {
                unsigned r = ovr2_far_base(0x89da) + (u16)(i * 4);
                if (ovr2_sx8(mom_rd8(r + 1)) != di)
                    continue;
                if (ovr2_sx8(mom_rd8(r)) != si)
                    continue;
                hit = 1;
            }
            if (!(t == 0xa8 || t == 0xa9 || t == 0xaa || hit == 1))
                continue;
            if (OVR_2D64C(si, (u16)(di - 1), a6) != 1)
                continue;
            if (OVR_2D64C((u16)(si - 1), di, a6) != 1)
                continue;
            if (OVR_2D64C((u16)(si + 1), di, a6) != 1)
                continue;
            if (OVR_2D64C(si, (u16)(di + 1), a6) != 1)
                continue;
            if ((s16)OVR_ALT_00BD4(3) <= 1)
                continue;
            {
                u16 n = (u16)(OVR_ALT_00BD4(8) + 1);
                for (i = 0; (s16)i < (s16)n; i++) {
                    u16 a = (u16)(OVR_ALT_00BD4(3) - 2);
                    u16 b = (u16)(OVR_ALT_00BD4(3) - 2);
                    u16 flag = 0;
                    u16 rr, cc;
                    if (a == 0 && b == 0)
                        continue;
                    if (OVR_2D718((u16)(si + a), (u16)(di + b)) != 0)
                        continue;
                    if (OVR_2D6BC((u16)(si + a), (u16)(di + b), a6) != 0)
                        continue;
                    rr = (u16)(di + b);
                    cc = (u16)(si + a);
                    switch ((u16)(b * 3 + a)) {
                    case 0:
                        flag = (ovr2_tile(a6, cc, (u16)(rr + 1)) != 0 ||
                                ovr2_tile(a6, (u16)(cc + 1), rr) != 0);
                        break;
                    case 1:
                        flag = 1;
                        break;
                    case 2:
                        flag = (ovr2_tile(a6, cc, (u16)(rr + 1)) != 0 ||
                                ovr2_tile(a6, (u16)(cc - 1), rr) != 0);
                        break;
                    case 3:
                        flag = 1;
                        break;
                    case 4:
                        flag = 0;
                        break;
                    case 5:
                        flag = 1;
                        break;
                    case 6:
                        flag = (ovr2_tile(a6, cc, (u16)(rr - 1)) != 0 ||
                                ovr2_tile(a6, (u16)(cc + 1), rr) != 0);
                        break;
                    case 7:
                        flag = 1;
                        break;
                    case 8:
                        flag = (ovr2_tile(a6, cc, (u16)(rr - 1)) != 0 ||
                                ovr2_tile(a6, (u16)(cc - 1), rr) != 0);
                        break;
                    }
                    if (flag == 1) {
                        OVR_07779(a6, cc, rr);
                        ovr2_set_tile(a6, cc, rr, 0xa2);
                    }
                }
            }
        }
}

/* Scratch slot for OVR_17690's two-byte caption (plus terminator). */
#define OVR176_B 0xbee0u

/* 0x46670 (OVR_17690) - menu screen driver: register the 0x3878/0x3882
 * resources, then walk the 0xD menu entries (0x385E counts), running the
 * key loop of each entry.  The entry steppers OVR_17A2F/17A67/17A9F/17AD7/
 * 17B0E animate the selection; 0x196D loads an entry when 0x87D4 is set. */
void OVR_17690(void) {
    u16 v8, vC, v2, v6, vA = 0, vE = 0, vEsc, key, di, si;
    NWR8(OVR176_B, 0x4f);
    NWR8((u16)(OVR176_B + 1), 0xa3);
    NWR8((u16)(OVR176_B + 2), 0);
    v8 = FUNC_00522(0x3878, 0x70, NRD16(0x61ae));
    FUNC_0061E(NRD16(0x61ae));
    vC = FUNC_0053F(0x3882, 0x73, NRD16(0x61ae));
    if (NRD16(0x87d6) == 1)
        FUNC_0196D(v8);
    OVR_ALT_010EE(1, 0x1f60);
    FUNC_06A75();
    v2 = FUNC_05D6B(0, 0, 0x13f, 0xc7, 0x3881, 0xffff);
    vEsc = FUNC_05FF9(0x388e);
    for (si = 0; si < 0xd; si++) {
        FUNC_03892(0x3890, si);
        v6 = 0;
        if (si == 0 || si > 3) OVR_17A2F();
        else {
            if (si == 3) OVR_17A9F();
            if (si == 1) OVR_17A9F();
            if (si == 2) OVR_17A67();
        }
        for (di = 0; (s16)NRD16((u16)(0x385e + si * 2)) > (s16)di; di++) {
            FUNC_00102();
            key = FUNC_07CDA();
            if (key == v2 || key == vEsc)
                v6 = 1;
            FUNC_00D1C();
            if (di == 0)
                FUNC_0081C(0, 0, 0x13f, 0xc7, 0);
            FUNC_03907();
            if (si == 2 && di > 6) {
                FUNC_009F9(0, OVR176_B);
                FUNC_00D4D(0xa0, 0xc0, 0x389a);
            }
            if (si == 4 && di == 0 && NRD16(0x87d4) == 1)
                FUNC_0196D(vC);
            if (si == 5 && di == 0xa) {
                FUNC_0064C(NRD16(0x61ae));
                FUNC_0061E(NRD16(0x61ae));
                vC = FUNC_0053F(0x3882, 4, NRD16(0x61ae));
                vE = FUNC_0053F(0x3882, 0x74, NRD16(0x61ae));
                if (NRD16(0x87d4) == 1)
                    FUNC_0196D(vC);
            }
            if (si == 6 && di == 0 && NRD16(0x87d4) == 1)
                FUNC_0196D(vE);
            if (si == 7 && di == 2) {
                FUNC_0064C(NRD16(0x61ae));
                FUNC_0061E(NRD16(0x61ae));
                vC = FUNC_0053F(0x3882, 1, NRD16(0x61ae));
                vA = FUNC_0053F(0x3882, 0x1b, NRD16(0x61ae));
                if (NRD16(0x87d4) == 1)
                    FUNC_0196D(vC);
            }
            if (si == 9 && di == 0) {
                FUNC_0064C(NRD16(0x61ae));
                FUNC_0061E(NRD16(0x61ae));
                vC = FUNC_0053F(0x3882, 0x76, NRD16(0x61ae));
                vA = FUNC_0053F(0x3882, 0x1b, NRD16(0x61ae));
                if (NRD16(0x87d4) == 1)
                    FUNC_0196D(vC);
            }
            if (si == 0xb && di == 2) {
                FUNC_0064C(NRD16(0x61ae));
                FUNC_0061E(NRD16(0x61ae));
                vC = FUNC_0053F(0x3882, 3, NRD16(0x61ae));
                if (NRD16(0x87d4) == 1)
                    FUNC_0196D(vC);
            }
            if (si == 8 && di == 3 && NRD16(0x87d4) == 1)
                FUNC_0196D(vA);
            if (si == 8 && di == 9 && NRD16(0x87d4) == 1)
                FUNC_0196D(vA);
            if (si == 0xa && di == 2 && NRD16(0x87d4) == 1)
                FUNC_0196D(vA);
            (void)FUNC_0A663();
            if (di == 0 && si > 2) OVR_17AD7();
            else if (di == 0 && (si == 2 || si == 0 || si == 1)) OVR_17B0E();
            FUNC_00D75();
            FUNC_00128(3);
            if (v6 == 1)
                di = NRD16((u16)(0x385e + si * 2));
            /* di incremented by the loop */
        }
        if (v6 == 1)
            si = 0xd;
    }
}

/* 0x379f7 (OVR_08A17) - two map cleanup passes on records a6 (0 and 1):
 * first the 0x89E6 byte array around each tile 0x134 is bled into the tile's
 * own cell (3x3 window, first non-zero source wins), then every shore-like
 * tile (0xA5/0xAE/0xAF/0xB0/0x134) gets an 8-direction bitmask from the
 * 0xE9DF classifier, its bits bounds-checked, and is replaced by
 * 0x122 + table[mask] (or 0xA5 for mask 0) where the table is the 0x200-byte
 * block from 0x42E(0xA00). */
void OVR_08A17(void) {
    u16 buf = FUNC_0042E(0xa00);
    u16 layer, row, col, i8, i6, v;
    OVR_ALT_009FB(0x34af, 0, buf, 0, 5, 0x200);
    for (layer = 0; layer < 2; layer++)
        for (row = 0; row < 0x28; row++)
            for (col = 0; col < 0x3c; col++) {
                if (ovr2_tile(layer, col, row) != 0x134)
                    continue;
                for (i8 = 0xffff; (s16)i8 < 2; i8++)
                    for (i6 = 0xffff; (s16)i6 < 2; i6++) {
                        unsigned src = ovr2_far_base(0x89e6) +
                            (u16)(layer * 0x960 + (row + i8) * 0x3c + i6 + col);
                        unsigned dst = ovr2_far_base(0x89e6) +
                            (u16)(layer * 0x960 + row * 0x3c + col);
                        u8 b = mom_rd8(src);
                        if (b == 0)
                            continue;
                        mom_wr8(dst, b);
                    }
            }
    for (layer = 0; layer < 2; layer++)
        for (row = 0; row < 0x28; row++)
            for (col = 0; col < 0x3c; col++) {
                u16 t = ovr2_tile(layer, col, row);
                if (!(t == 0xa5 || t == 0xae || t == 0xaf || t == 0xb0 ||
                      t == 0x134))
                    continue;
                v = 0;
                if (OVR_0E9DF((u16)(col - 1), (u16)(row - 1), layer) == 0 &&
                    (s16)(u16)(col - 1) >= 0 && (s16)(u16)(row - 1) >= 0)
                    v |= 1;
                if (OVR_0E9DF(col, (u16)(row - 1), layer) == 0 &&
                    (s16)(u16)(row - 1) >= 0)
                    v |= 2;
                if (OVR_0E9DF((u16)(col + 1), (u16)(row - 1), layer) == 0 &&
                    (s16)(u16)(col + 1) < 0x3c && (s16)(u16)(row - 1) >= 0)
                    v |= 4;
                if (OVR_0E9DF((u16)(col + 1), row, layer) == 0 &&
                    (s16)(u16)(col + 1) < 0x3c)
                    v |= 8;
                if (OVR_0E9DF((u16)(col + 1), (u16)(row + 1), layer) == 0 &&
                    (s16)(u16)(col + 1) < 0x3c && (s16)(u16)(row + 1) < 0x28)
                    v |= 0x10;
                if (OVR_0E9DF(col, (u16)(row + 1), layer) == 0 &&
                    (s16)(u16)(row + 1) < 0x28)
                    v |= 0x20;
                if (OVR_0E9DF((u16)(col - 1), (u16)(row + 1), layer) == 0 &&
                    (s16)(u16)(col - 1) >= 0 && (s16)(u16)(row + 1) < 0x28)
                    v |= 0x40;
                if (OVR_0E9DF((u16)(col - 1), row, layer) == 0 &&
                    (s16)(u16)(col - 1) >= 0)
                    v |= 0x80;
                if ((s16)v > 0)
                    ovr2_set_tile(layer, col, row,
                                  (u16)(NRD16((u16)(buf + v * 2)) + 0x122));
                else
                    ovr2_set_tile(layer, col, row, 0xa5);
            }
}

/* Wrap a coordinate pair into the 0x3C x 0x28 map. */
static void ovr2_wrap(u16 *x, u16 *y) {
    if ((s16)*x >= 0x3c) *x = (u16)(*x - 0x3c);
    if ((s16)*y >= 0x28) *y = (u16)(*y - 0x28);
    if ((s16)*x < 0) *x = (u16)(*x + 0x3c);
    if ((s16)*y < 0) *y = (u16)(*y + 0x28);
}

/* 0x353eb (OVR_0640B) - river carving on record a6: the mirrored shore
 * tiles are normalized to 0xA7 near the top rows, then two passes of eight
 * random walks (length 0xBD4(6)+4 and 0xBD4(3)+2) step through the 0x3350/
 * 0x335A direction tables and convert the tiles they touch to 0xA5 / 0xA6,
 * avoiding the middle rows 0x23..0x2D on the second pass. */
void OVR_0640B(u16 a6) {
    u16 si, di, i, j, k;
    u16 px, py, ex, ey, n, d;
    for (si = 2; si < 8; si++)
        for (di = 0; di < 0x3c; di++) {
            u16 t = ovr2_tile(a6, di, si);
            if ((t == 0xa2 || t == 0xa3) &&
                (s16)(OVR_ALT_00BD4(8) + 2) >= (s16)si)
                ovr2_set_tile(a6, di, si, 0xa7);
            t = ovr2_tile(a6, di, (u16)(0x27 - si));
            if ((t == 0xa2 || t == 0xa3) &&
                (s16)(OVR_ALT_00BD4(8) + 2) >= (s16)si)
                ovr2_set_tile(a6, di, (u16)(0x27 - si), 0xa7);
        }
    for (k = 0; k < 8; k++) {
        px = (u16)(OVR_ALT_00BD4(0x36) + 2);
        py = (u16)(OVR_ALT_00BD4(0x18) + 8);
        if (ovr2_tile(a6, px, py) == 0xa3)
            ovr2_set_tile(a6, px, py, 0xa5);
        for (j = 0; j < 5; j++) {
            ex = (u16)(px + NRD16((u16)(0x3350 + j * 2)));
            ey = (u16)(py + NRD16((u16)(0x335a + j * 2)));
            n = (u16)(OVR_ALT_00BD4(6) + 4);
            for (i = 0; (s16)i < (s16)n; i++) {
                d = (u16)(OVR_ALT_00BD4(4) - 1);
                ex = (u16)(ex + NRD16((u16)(0x3350 + d * 2)));
                ey = (u16)(ey + NRD16((u16)(0x335a + d * 2)));
                ovr2_wrap(&ex, &ey);
                if (ovr2_tile(a6, ex, ey) != 0)
                    ovr2_set_tile(a6, ex, ey, 0xa5);
            }
        }
    }
    for (k = 0; k < 8; ) {
        px = (u16)(OVR_ALT_00BD4(0x38) + 1);
        py = (u16)(OVR_ALT_00BD4(0x14) + 0xa);
        if ((s16)py >= 0x23 && (s16)py <= 0x2d)
            continue;
        if (ovr2_tile(a6, px, py) == 0xa3)
            ovr2_set_tile(a6, px, py, 0xa6);
        for (j = 0; j < 5; j++) {
            ex = (u16)(px + NRD16((u16)(0x3350 + j * 2)));
            ey = (u16)(py + NRD16((u16)(0x335a + j * 2)));
            n = (u16)(OVR_ALT_00BD4(3) + 2);
            for (i = 0; (s16)i < (s16)n; i++) {
                d = (u16)(OVR_ALT_00BD4(4) - 1);
                ex = (u16)(ex + NRD16((u16)(0x3350 + d * 2)));
                ey = (u16)(ey + NRD16((u16)(0x335a + d * 2)));
                ovr2_wrap(&ex, &ey);
                if (ovr2_tile(a6, ex, ey) == 0xa3)
                    ovr2_set_tile(a6, ex, ey, 0xa6);
            }
        }
        k++;
    }
}

/* Merge two record fields when both are set, in a random direction. */
static void ovr16c_merge(u16 rec, u16 f1, u16 f2) {
    if (NRD16((u16)(rec + f1)) == 0 || NRD16((u16)(rec + f2)) == 0)
        return;
    if (OVR_ALT_00BD4(2) == 1) {
        NWR16((u16)(rec + f1),
              (u16)(NRD16((u16)(rec + f1)) + NRD16((u16)(rec + f2))));
        NWR16((u16)(rec + f2), 0);
    } else {
        NWR16((u16)(rec + f2),
              (u16)(NRD16((u16)(rec + f2)) + NRD16((u16)(rec + f1))));
        NWR16((u16)(rec + f1), 0);
    }
}

/* 0x45c11 (OVR_16C31) - pairwise merge of the eight direction weights
 * +0x695A..+0x6962 of record a6 (0x4C8 stride), each pair in a random
 * direction chosen by 0xBD4(2). */
void OVR_16C31(u16 a6) {
    u16 rec = (u16)(a6 * 0x4c8);
    ovr16c_merge(rec, 0x6962, 0x695e);
    ovr16c_merge(rec, 0x6962, 0x695a);
    ovr16c_merge(rec, 0x6962, 0x695c);
    ovr16c_merge(rec, 0x6960, 0x695e);
    ovr16c_merge(rec, 0x6960, 0x695a);
    ovr16c_merge(rec, 0x6960, 0x695c);
    ovr16c_merge(rec, 0x695c, 0x695e);
    ovr16c_merge(rec, 0x695c, 0x695a);
}
