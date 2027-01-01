/* Overlay function reconstructions, second batch.
 *
 * Same conventions as overlay.c: flat-memory model, near globals through
 * NRD8/NWR16, far pointers through ovr_far_base-style offset/segment pairs.
 *
 * Many overlay far calls land (after the linear seg*16+off resolution) on
 * interior alternate entries of the main image - shared code fragments
 * entered with registers already set up, or stack-patching entries.  Their
 * true overlay-local targets are still unresolved (see README roadmap), so
 * they appear here as opaque FUNC_/OVR_ALT_ callees and are stubbed in
 * stubs.c.  The control flow and every memory access of the enclosing
 * overlay function are transcribed exactly.
 */
#include "mom.h"

/* Far pointer stored in a pair of near globals (offset first, segment
 * second); returns the relative-linear base address. */
static unsigned ovr_far_base(u16 off) {
    return ((unsigned)NRD16((u16)(off + 2)) << 4) + NRD16(off);
}

/* Word tile of the map at [0x89f2] (same helper as overlay.c). */
static u16 ovr_map_tile(u16 a6, u16 a8, u16 aA) {
    u16 bx = (u16)(aA * 0x12c0);
    bx = (u16)(bx + a8 * 0x78);
    bx = (u16)(bx + (a6 << 1));
    return mom_rd16(ovr_far_base(0x89f2) + bx);
}

/* Callees declared locally in overlay.c as well. */
u16  FUNC_00522(u16 a, u16 b, u16 c);         /* 0x522 */
void FUNC_0A55B(u16 a, u16 b, u16 c);         /* 0xa55b */
void OVR_045E1(void);                         /* 0x335c1 */
void FUNC_00102(void);                        /* 0x102 */
void FUNC_00AB4(void);                        /* 0xab4 */
void FUNC_00D75(void);                        /* 0xd75 */
void FUNC_00128(u16 a);                       /* 0x128 */

/* ---- unresolved main-image alternate entries (stubs.c) ---- */
u16  FUNC_0A663(void);                       /* 0xa663 - text core fragment */
u16  FUNC_0088C(u16 a, u16 b);               /* 0x88c  */
u16  FUNC_0067A(u16 a, u16 b);               /* 0x67a  */
void FUNC_00E48(u16 a, u16 b, u16 c);        /* 0xe48  */
u16  FUNC_01DAA(void);                       /* 0x1daa */
void FUNC_00F62(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f); /* 0xf62 */
u16  FUNC_00479(u16 a, u16 b, u16 c);         /* 0x479  */
u16  FUNC_0053F(u16 a, u16 b, u16 c);         /* 0x53f  */
u16  OVR_ALT_00BD4(u16 a);                    /* 0xbd4  - path builder interior */
void FUNC_00D1C(void);                        /* 0xd1c  */
void FUNC_0081C(u16 a, u16 b, u16 c, u16 d, u16 e); /* 0x81c */
void OVR_ALT_010EE(u16 count, u16 list);      /* 0x10ee - Set_Mouse_List */
void OVR_ALT_0180D(u16 a);                    /* 0x180d interior */
void FUNC_01C8D(void);                        /* 0x1c8d */
void FUNC_01BA0(u16 a, u16 b, u16 c, u16 d);  /* 0x1ba0 */
void FUNC_015E5(u16 a, u16 b, u16 c);         /* 0x15e5 */
u16  FUNC_00D56(u16 a);                       /* 0xd56 */
u16  FUNC_01AA5(u16 a);                       /* 0x1aa5 */
u16  FUNC_01AB9(u16 a);                       /* 0x1ab9 */
void OVR_ALT_00974(u16 a, u16 b);             /* 0x974 alt entry */
void FUNC_008CC(u16 a, u16 b, u16 c, u16 d);  /* 0x8cc */
void FUNC_016D3(u16 a, u16 b, u16 c);          /* 0x16d3 */
void FUNC_0098D(u16 a, u16 b, u16 c, u16 d, u16 e); /* 0x98d */
void FUNC_00A3D(u16 a);                       /* 0xa3d */
void FUNC_00974(u16 a, u16 b, u16 c);         /* 0x974 */
void FUNC_009F9(u16 a, u16 b);                /* 0x9f9 */
void FUNC_00923(void);                        /* 0x923 */
u16  FUNC_01264(u16 a, u16 b);                /* 0x1264 */
u16  FUNC_00439(u16 a, u16 b);                /* 0x439 */
void FUNC_037B9(u16 a, u16 b, u16 c);         /* 0x37b9 */
void OVR_ALT_00976(u16 a);                    /* 0x976 alt entry */
void FUNC_01C35(u16 a, u16 b, u16 c, u16 d);  /* 0x1c35 */
void FUNC_02FDD(u16 a, u16 b, u16 c);          /* 0x2fdd */
u16  FUNC_00CD4(u16 a, u16 b, u16 c, u16 d, u16 e); /* 0xcd4 */
void FUNC_06A75(void);                        /* 0x6a75 */
u16  FUNC_05D6B(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f); /* 0x5d6b */
u16  FUNC_05FF9(u16 a);                       /* 0x5ff9 */
void FUNC_07D24(u16 a);                       /* 0x7d24 */
u16  FUNC_07CDA(void);                        /* 0x7cda */
void FUNC_0A5B7(void);                        /* 0xa5b7 */
void FUNC_021E9(void);                        /* 0x21e9 */
void OVR_ALT_2EF41(void);                     /* 0x2ef41 alternate entry */
void FUNC_00D2E(u16 a, u16 b, u16 c);          /* 0xd2e */
void FUNC_00EEF(void);                        /* 0xeef */
u16  FUNC_012C2(u16 a, u16 b, u16 c);          /* 0x12c2 */
void FUNC_0188D(u16 a, u16 b);                /* 0x188d */
void FUNC_02FA4(u16 a, u16 b, u16 c);          /* 0x2fa4 */

/* 0x336e2 (OVR_04702) - far wrapper around the alternate entry 0xA663. */
u16 OVR_04702(void) {
    return FUNC_0A663();
}

/* 0x47130 (OVR_18150) - pass the EMS handle at [0xa5ea] to 0x88C and
 * return the cached segment [0x40e4]. */
u16 OVR_18150(void) {
    (void)FUNC_0088C(NRD16(0xa5ea), 1);
    return NRD16(0x40e4);
}

/* 0x47383 (OVR_183A3) - reset two words at 0x38d8 and draw entry 0x118
 * with the resource id from 0x67a. */
void OVR_183A3(void) {
    NWR16(0x38d8, 0);
    NWR16(0x38da, 0x5f);
    NWR16(0x948c, FUNC_0067A(NRD16(0x61ae), 0xc35));
    FUNC_00E48(0x118, 0x7a, NRD16(0x948c));
}

/* 0x40d36 (OVR_11D56) - fill two 0x800-byte display buffers at the
 * resource base [0x61ae] through 0xF62. */
void OVR_11D56(void) {
    u16 si = FUNC_01DAA();
    FUNC_00F62(0, si, 0, NRD16(0x61ae), 0x8000, 0);
    FUNC_00F62(0, (u16)(si + 0x800), 0, (u16)(NRD16(0x61ae) + 0x800),
               0x8000, 0);
}

/* 0x40d80 (OVR_11DA0) - same as OVR_11D56 with the source/destination
 * pair swapped in the argument list. */
void OVR_11DA0(void) {
    u16 si = FUNC_01DAA();
    FUNC_00F62(0, NRD16(0x61ae), 0, si, 0x8000, 0);
    FUNC_00F62(0, (u16)(NRD16(0x61ae) + 0x800), 0, (u16)(si + 0x800),
               0x8000, 0);
}

/* 0x3f244 (OVC_10264) - select one of four groups of interface resources:
 * limit the 0x479 call by the remaining 0x5dc-byte budget, fill the group's
 * three globals from 0x53f, then load the five shared entries 0x33..0x37. */
void OVR_10264(u16 a6, u16 a8) {
    u16 lim;
    u16 si;
    OVR_11D56();
    lim = (u16)(NRD16(0x61ae) + 0x5dc);
    if (lim >= a8)
        lim = 0x5dc;
    else
        lim = 1;
    (void)FUNC_00479(NRD16(0x61ae), 0xa, lim);
    switch (a6) {
    case 0:
        NWR16(0x90b6, FUNC_0053F(0x3530, 0x2e, NRD16(0x61ae)));
        NWR16(0x90ae, FUNC_0053F(0x3530, 0x2f, NRD16(0x61ae)));
        NWR16(0x90a6, FUNC_0053F(0x3530, 0x30, NRD16(0x61ae)));
        break;
    case 1:
        NWR16(0x90b8, FUNC_0053F(0x3530, 0x2b, NRD16(0x61ae)));
        NWR16(0x90b0, FUNC_0053F(0x3530, 0x2c, NRD16(0x61ae)));
        NWR16(0x90a8, FUNC_0053F(0x3530, 0x2d, NRD16(0x61ae)));
        break;
    case 2:
        NWR16(0x90ba, FUNC_0053F(0x3530, 0x28, NRD16(0x61ae)));
        NWR16(0x90b2, FUNC_0053F(0x3530, 0x29, NRD16(0x61ae)));
        NWR16(0x90aa, FUNC_0053F(0x3530, 0x2a, NRD16(0x61ae)));
        break;
    case 3:
        NWR16(0x90bc, FUNC_0053F(0x3530, 0x38, NRD16(0x61ae)));
        NWR16(0x90b4, FUNC_0053F(0x3530, 0x39, NRD16(0x61ae)));
        NWR16(0x90ac, FUNC_0053F(0x3530, 0x3a, NRD16(0x61ae)));
        break;
    }
    for (si = 0; si < 5; si++)
        NWR16((u16)(0x5c28 + si * 2),
              FUNC_0053F(0x3530, (u16)(si + 0x33), NRD16(0x61ae)));
}

/* 0x37977 (OVR_08997) - find the 0x24-byte record (table at 0x215) whose
 * +0x19 byte equals a6, whose +0x18 byte is <= a8 and whose +0x0e byte is
 * set.  Each miss counts down a8 every ten tries after the first 0x32. */
u16 OVR_08997(u16 a6, u16 a8) {
    u16 di = a8;
    u16 si;
    for (si = 0; (s16)si < 0x1f4; si++) {
        u16 v = OVR_ALT_00BD4(0xc5);
        u16 rec = (u16)(v * 0x24);
        if ((u16)(s16)(s8)NRD8((u16)(rec + 0x219)) == a6 &&
            (s16)(s8)NRD8((u16)(rec + 0x218)) <= (s16)di &&
            NRD8((u16)(rec + 0x20e)) != 0)
            return v;
        if ((s16)si > 0x32 && (s16)(si % 0xa) == 0 && (s16)di > 0)
            di--;
    }
    return 0;
}

/* 0x460b5 (OVR_170D5) - normalize a word array in place: accumulate the
 * entries; once the total reaches 0x200, halve every entry and restart.
 * With a non-zero total, look up 0xBD4(total) and subtract the entries in
 * order until the remainder is non-positive or the array ends; returns the
 * index reached. */
u16 OVR_170D5(u16 a6, u16 a8) {
    u16 si = a6;
    u16 di = 0;
    u16 i = 0, j;
    while ((s16)i < (s16)a8) {
        di = (u16)(di + mom_rd16((u16)(si + i * 2)));
        i++;
        if (di >= 0x200) {
            for (j = 0; j < a8; j++)
                mom_wr16((u16)(si + j * 2),
                         (u16)(mom_rd16((u16)(si + j * 2)) >> 1));
            di = 0;
            i = 0;
        }
    }
    if (di == 0)
        return 0;
    {
        u16 v = (u16)(OVR_ALT_00BD4(di) - mom_rd16(si));
        u16 k = 0;
        while ((s16)v > 0 && (s16)(a8 - 1) > (s16)k) {
            k++;
            v = (u16)(v - mom_rd16((u16)(si + k * 2)));
        }
        return k;
    }
}

/* 0x3caaf (OVR_0DACF) - map an index to a slot count through the 10-entry
 * jump table at CS:0x8E4D: index from 0xBD4(9) (or 0xBD4(5)+5) minus one.
 * Indices 0..5 give 5, 6..8 give 8, 9 gives 9; out of range gives 0. */
u16 OVR_0DACF(u16 a6) {
    static const u8 tbl[10] = { 5, 5, 5, 5, 5, 5, 8, 8, 8, 9 };
    u16 di = (a6 == 0) ? OVR_ALT_00BD4(9)
                      : (u16)(OVR_ALT_00BD4(5) + 5);
    u16 bx = (u16)(di - 1);
    if (bx > 9)
        return 0;
    return tbl[bx];
}

/* 0x3cb11 (OVR_0DB31) - same shape with 0x12 entries: table at CS:0x8EC5
 * (1,1,1,1,1,3,3,3,2,2,1,2,3,4,4,4,4,6,6,7). */
u16 OVR_0DB31(u16 a6) {
    static const u8 tbl[20] = {
        1, 1, 1, 1, 1, 3, 3, 3, 2, 2, 1, 2, 3, 4, 4, 4, 4, 6, 6, 7
    };
    u16 di = (a6 == 0) ? OVR_ALT_00BD4(0x12)
                      : (u16)(OVR_ALT_00BD4(0xa) + 0xa);
    u16 bx = (u16)(di - 1);
    if (bx > 0x13)
        return 0;
    return tbl[bx];
}

/* 0x3cb9d (OVR_0DBBD) - same shape, table at CS:0x8F52
 * (1,1,1,3,3,2,2,2,2,4,1,3,2,4,4,6,6,6,7,7). */
u16 OVR_0DBBD(u16 a6) {
    static const u8 tbl[20] = {
        1, 1, 1, 3, 3, 2, 2, 2, 2, 4, 1, 3, 2, 4, 4, 6, 6, 6, 7, 7
    };
    u16 di = (a6 == 0) ? OVR_ALT_00BD4(0x12)
                      : (u16)(OVR_ALT_00BD4(0xa) + 0xa);
    u16 bx = (u16)(di - 1);
    if (bx > 0x13)
        return 0;
    return tbl[bx];
}

/* 0x3d223 (OVR_0E243) - draw the unit panel bar: position from the unit
 * index (0x64 or more saturates at 0xe1, else a6*0x88/0x64 + 0x5a), five
 * fixed coordinates through 0x81C, then the text fragment 0xA663. */
u16 OVR_0E243(u16 a6) {
    FUNC_00D1C();
    if (a6 == 0)
        return 0;
    if ((s16)a6 >= 0x64) {
        FUNC_0081C(0x5a, 0x59, 0xe1, 0x5e, 0xac);
    } else {
        u16 v = (u16)(((s32)(s16)a6 * 0x88) / 0x64);
        FUNC_0081C(0x5a, 0x59, (u16)(v + 0x5a), 0x5e, 0xac);
    }
    return FUNC_0A663();
}

/* 0x3df20 (OVR_0EF40) - when [0x87c6] is a multiple of four, hand a
 * six-word parameter block {6,0,0,0,0x13f,0xc7} to the alternate 0x10EE
 * entry, reserve 8 EMS paragraphs and start a second block at 0x1F54;
 * [0x904C] is then cleared.  The value returned on that path is whatever
 * the last alternate-entry call leaves in AX (modelled as 0). */
#define OVR_EF40_MOUSE 0xbdc8u   /* [bp-0xc] six-word mouse-list record */

u16 OVR_0EF40(void) {
    if ((s16)NRD16(0x87c6) % 4 != 0)
        return 0;
    NWR16(OVR_EF40_MOUSE, 6);
    NWR16((u16)(OVR_EF40_MOUSE + 2), 0);
    NWR16((u16)(OVR_EF40_MOUSE + 4), 0);
    NWR16((u16)(OVR_EF40_MOUSE + 6), 0);
    NWR16((u16)(OVR_EF40_MOUSE + 8), 0x13f);
    NWR16((u16)(OVR_EF40_MOUSE + 0xa), 0xc7);
    OVR_ALT_010EE(1, OVR_EF40_MOUSE);
    OVR_ALT_0180D(8);
    OVR_ALT_010EE(1, 0x1f54);
    NWR16(0x904c, 0);
    return 0;
}

/* 0x3c654 (OVR_0D674) - refresh record a6: two 0x60-byte far arrays at
 * [0x89ee]/[0x89ea] are copied into the 0x3840-byte map records at [0x89c2]
 * (offsets 0x960 and 0x2ee0) through 0x1BA0. */
void OVR_0D674(u16 a6) {
    u16 si = a6;
    FUNC_01C8D();
    FUNC_01BA0((u16)(NRD16(0x89c2) + si * 0x3840 + 0x960), NRD16(0x89c4),
               (u16)(NRD16(0x89ee) + si * 0x60), NRD16(0x89f0));
    FUNC_01BA0((u16)(NRD16(0x89c2) + si * 0x3840 + 0x2ee0), NRD16(0x89c4),
               (u16)(NRD16(0x89ea) + si * 0x60), NRD16(0x89ec));
}

/* 0x3d565 (OVR_0E585) - repair two special tiles over the first two map
 * layers: a zero tile becomes 0x259 and a 0x2FA tile becomes 0x553 when
 * 0xBD4(5) returns 1.  The loops run one past the nominal 0x28x0x3c size,
 * exactly as the original does (<=). */
void OVR_0E585(void) {
    u16 si, di, k;
    for (si = 0; (s16)si < 2; si++)
        for (di = 0; (s16)di <= 0x28; di++)
            for (k = 0; (s16)k <= 0x3c; k++) {
                u16 idx = (u16)(si * 0x12c0 + di * 0x78 + k * 2);
                unsigned p = ovr_far_base(0x89f2) + idx;
                if (mom_rd16(p) == 0 && OVR_ALT_00BD4(5) == 1)
                    mom_wr16(p, 0x259);
                if (mom_rd16(p) == 0x2fa && OVR_ALT_00BD4(5) == 1)
                    mom_wr16(p, 0x553);
            }
}

/* 0x306f4 (OVR_01714) - lay out the first five words of table record a6
 * (0x2ADA + a6*0x16) as two groups: the first non-zero word starts group
 * one (sum of values, list of three table words per unit at 0x8D52/
 * 0x8DE6), the second non-zero word starts group two; each unit is drawn
 * through 0x15E5 at x = 0x24 + 8 per step. */
void OVR_01714(u16 a6) {
    u16 first = 0xffff, second = 0xffff;
    u16 sum1 = 0, sum2 = 0;
    u16 di = 0x24;
    u16 rec = (u16)(a6 * 0x16 + 0x2ada);
    u16 si;
    for (si = 0; si < 5; si++) {
        u16 v = NRD16((u16)(rec + si * 2));
        if ((s16)v <= 0)
            continue;
        if (first == 0xffff) {
            first = (u16)(si * 3);
            sum1 = (u16)(sum1 + v);
        } else {
            second = (u16)(si * 3);
            sum2 = (u16)(sum2 + v);
        }
    }
    if (first != 0xffff) {
        for (si = 0; (s16)si < (s16)sum1; si++) {
            u16 v = NRD16((u16)((u16)(first + NRD16((u16)(si * 2 + 0x8d52))) * 2 + 0x8de6));
            FUNC_015E5(di, 0x87, v);
            di = (u16)(di + 8);
        }
    }
    if (second != 0xffff) {
        for (si = 0; (s16)si < (s16)sum2; si++) {
            u16 v = NRD16((u16)((u16)(second + NRD16((u16)(si * 2 + 0x8d52))) * 2 + 0x8de6));
            FUNC_015E5(di, 0x87, v);
            di = (u16)(di + 8);
        }
    }
}

/* 0x3f131 (OVR_10151) - measure the string list at a8 (count non-empty
 * entries), find the widest string through 0xD56, add the optional 0x90fe
 * width, and derive the centered layout globals 0x9086/0x9084 with the
 * right/bottom edges 0x9082/0x9080.  a6 scales the height contribution. */
void OVR_10151(u16 a6, u16 a8, u16 aA) {
    u16 si = 0, di = 0, v;
    NWR16(0x908a, 0);
    while (NRD8(NRD16((u16)(a8 + NRD16(0x908a) * 2))) != 0)
        NWR16(0x908a, (u16)(NRD16(0x908a) + 1));
    OVR_ALT_00974(4, 0);
    for (di = 0; (s16)di < (s16)NRD16(0x908a); di++) {
        v = FUNC_00D56(NRD16((u16)(a8 + di * 2)));
        if ((s16)v > (s16)si)
            si = FUNC_00D56(NRD16((u16)(a8 + di * 2)));
    }
    if (NRD16(0x9088) != 0)
        si = (u16)(si + FUNC_01AA5(NRD16(0x90fe)));
    v = FUNC_00D56(aA);
    if ((s16)v > (s16)si)
        si = v;
    si = (u16)(si + 8);
    {
        u16 w = (u16)(si + FUNC_01AA5(NRD16(0x910a)));
        w = (u16)(w + FUNC_01AA5(NRD16(0x9102)));
        u16 h = (u16)(FUNC_01AB9(NRD16(0x90ea)) * a6);
        h = (u16)(h + FUNC_01AB9(NRD16(0x9106)));
        h = (u16)(h + FUNC_01AB9(NRD16(0x9104)));
        NWR16(0x9086, (u16)((s16)(0x140 - w) / 2));
        NWR16(0x9084, (u16)((s16)(0xc8 - h) / 2));
        NWR16(0x9082, (u16)(NRD16(0x9086) + w - 1));
        NWR16(0x9080, (u16)(NRD16(0x9084) + h - 1));
    }
}

/* 0x3e181 (OVR_0F1A1) - spell-book page header: measure the title,
 * draw the frame and the three-line caption block through the
 * 0x9F9/0x98D text helpers. */
void OVR_0F1A1(void) {
    u16 si;
    FUNC_00974(4, 4, 0xf);
    si = FUNC_01264(0xa6, NRD16(0x910e));
    FUNC_00D1C();
    FUNC_008CC(0, 0, 0x13f, (u16)(NRD16(0x9110) + si + 0xc));
    FUNC_016D3(NRD16(0x9112), NRD16(0x9110), NRD16(0x9092));
    FUNC_00923();
    FUNC_015E5(NRD16(0x9112), (u16)(NRD16(0x9110) + si + 0xa), NRD16(0x9090));
    FUNC_009F9(4, 0x34c4);
    FUNC_00974(4, 0xf, 0xf);
    FUNC_0098D((u16)(NRD16(0x9112) + 0xa), (u16)(NRD16(0x9110) + 0xa),
               0xa6, NRD16(0x910e), 0);
    FUNC_0098D((u16)(NRD16(0x9112) + 9), (u16)(NRD16(0x9110) + 0xa),
               0xa6, NRD16(0x910e), 0);
    FUNC_00A3D(0x12);
    FUNC_009F9(4, 0x34c9);
    FUNC_00974(4, 4, 0xf);
    FUNC_0098D((u16)(NRD16(0x9112) + 9), (u16)(NRD16(0x9110) + 9),
               0xa6, NRD16(0x910e), 0);
}

/* 0x3e3e2 (OVR_0F402) - spell-book page body: measure the title, draw
 * the frame, pick the page-specific captions (0x34D8/0x34DD and the
 * 0x90Cx resource words gated by 0x9114) and draw the three lines. */
void OVR_0F402(void) {
    u16 si;
    FUNC_00974(4, 4, 4);
    si = FUNC_01264(0xa6, NRD16(0x910e));
    FUNC_00D1C();
    FUNC_008CC(0, 0, 0x13f, (u16)(NRD16(0x9110) + si + 0xc));
    FUNC_016D3(NRD16(0x9112), NRD16(0x9110),
               NRD16(0x9114) != 0 ? NRD16(0x90c4) : NRD16(0x90c8));
    FUNC_00923();
    FUNC_009F9(4, NRD16(0x9114) != 0 ? 0x34dd : 0x34d8);
    FUNC_00974(4, 0xf, 0xf);
    FUNC_0098D((u16)(NRD16(0x9112) + 0xb), (u16)(NRD16(0x9110) + 0xb),
               0xa6, NRD16(0x910e), 2);
    FUNC_0098D((u16)(NRD16(0x9112) + 0xa), (u16)(NRD16(0x9110) + 0xb),
               0xa6, NRD16(0x910e), 2);
    FUNC_00A3D(0xb8);
    FUNC_00974(4, 4, 4);
    FUNC_0098D((u16)(NRD16(0x9112) + 0xa), (u16)(NRD16(0x9110) + 0xa),
               0xa6, NRD16(0x910e), 2);
    FUNC_015E5(NRD16(0x9112), (u16)(NRD16(0x9110) + si + 0xa),
               NRD16(0x9114) != 0 ? NRD16(0x90c2) : NRD16(0x90c6));
}

/* 0x40be3 (OVR_11C03) - place one of a stack of popups: width/height from
 * 0x439(aA,0)/0x439(aA,2), centered on (a6,a8), clamped into 5..0x13B.
 * DS:0x352E holds the current stack depth; the top entry uses the clamped
 * rectangle directly, deeper ones are scaled toward the center and the
 * scale factor is passed to 0x37B9(aA, v, v).  The depth is incremented. */
void OVR_11C03(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10) {
    u16 si = aC;
    u16 w = FUNC_00439(aA, 0);
    u16 h = FUNC_00439(aA, 2);
    u16 x0 = (u16)(a6 - (s16)((s16)w / 2));
    u16 y0 = (u16)(a8 - h);
    u16 x1 = (u16)(x0 + w - 1);
    u16 y1 = (u16)(y0 + h - 1);
    if ((s16)x0 < 5) {
        x0 = 5;
        x1 = (u16)((s16)w / 2 + 4);
    }
    if ((s16)y0 < 5) {
        y0 = 5;
        y1 = (u16)((s16)h / 2 + 4);
    }
    if ((s16)x1 > 0x13b) {
        x1 = 0x13b;
        x0 = (u16)(0x13b - w + 1);
    }
    if ((s16)y1 > 0x13b) {
        y1 = 0x13b;
        y0 = (u16)(0x13b - h + 1);
    }
    if ((s16)NRD16(0x352e) > (s16)si)
        NWR16(0x352e, si);
    if (NRD16(0x352e) == si) {
        NWR16(aE, x0);
        NWR16(a10, y0);
    } else {
        s32 prod;
        prod = (s32)(s16)(u16)(x0 - a6) * (s16)NRD16(0x352e);
        NWR16(aE, (u16)((u16)(prod / (s32)(u16)si) + a6));
        prod = (s32)(s16)(u16)(y0 - a8) * (s16)NRD16(0x352e);
        NWR16(a10, (u16)((u16)(prod / (s32)(u16)si) + a8));
        {
            u16 v = (u16)((s16)(NRD16(0x352e) * 0x64) / (s16)si);
            FUNC_037B9(aA, v, v);
        }
    }
    NWR16(0x352e, (u16)(NRD16(0x352e) + 1));
}

/* Synthetic slots for OVR_015CA's stack frame. */
#define OVR15_BLOCK 0xbd40u   /* [bp-0x98] 0xC-byte block copied from 0x2F3C */
#define OVR15_STR   0xbd4cu   /* [bp-0x8C] string buffer just above it     */
#define OVR15_W2    0xbda0u   /* [bp-2]  */
#define OVR15_W4    0xbda2u   /* [bp-4]  */
#define OVR15_W6    0xbda4u   /* [bp-6]  */
#define OVR15_CNT   0xbda6u   /* [bp-0xC] separator counter */

/* 0x305aa (OVR_015CA) - draw the resource list: copy 0xC bytes from
 * DS:0x2F3C (with [0x2F35/37/39] as two words and a third header), count
 * the 0x12 flags at 0x6964 equal to one, concatenate the selected names
 * through OVR_046B9 / 0x1F96, then draw two lines with 0x98D at x = 0xB2
 * or 0xB4 depending on the count. */
void OVR_015CA(void) {
    u16 si, di = 0;
    u16 w;
    NWR16(OVR15_W2, NRD16(0x2f37));
    NWR16(OVR15_W4, NRD16(0x2f35));
    NWR16(OVR15_W6, NRD16(0x2f39));
    FUNC_00615(0x2f3c, 0x21d1, OVR15_BLOCK, 0x21d1, 0xc);
    NWR16(OVR15_CNT, 0);
    NWR8(OVR15_STR, 0);
    for (si = 0; si < 0x12; si++)
        if (NRD8((u16)(0x6964 + si)) == 1)
            di++;
    (void)FUNC_02F79(OVR15_STR, 0x3049);
    NWR16(OVR15_CNT, 0);
    for (si = 0; si < 0x12; si++) {
        if (NRD8((u16)(0x6964 + si)) == 1) {
            OVR_046B9(OVR15_CNT, di, OVR15_STR);
            (void)FUNC_02F40(OVR15_STR, NRD16((u16)(0x1f96 + si * 2)));
        }
    }
    if ((s16)di > 0)
        (void)FUNC_02F40(OVR15_STR, 0x30c9);
    w = ((s16)di > 5) ? 0xb2 : 0xb4;
    OVR_ALT_00974(0, 0xf);
    FUNC_009F9(0, OVR15_W4);
    OVR_ALT_00976(1);
    FUNC_0098D(0xd, (u16)(w + 1), 0x8a, OVR15_STR, 0);
    FUNC_009F9(0, OVR15_W6);
    OVR_ALT_00976(1);
    FUNC_0098D(0xc, w, 0x8a, OVR15_STR, 0);
}

/* 0x36272 (OVR_07292) - grow a trail of up to a6 points (max 9 in the
 * first pass) between the start offsets stored in the two far arrays at
 * (a8:aA) and (aC:aE): each new point is the previous one plus a random
 * table step, retried while it collides with an earlier point or leaves
 * the 0x3B x 0x27 map.  After 9 points the step is scaled by a second
 * random value.  a10/a12 are the initial coordinates. */
void OVR_07292(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12) {
    unsigned p1 = ((unsigned)aA << 4) + a8;
    unsigned p2 = ((unsigned)aE << 4) + aC;
    u16 si, di, k1, k2, px, py, found;
    mom_wr8(p1, (u8)a10);
    mom_wr8(p2, (u8)a12);
    si = 1;
    while ((s16)si < (s16)a6 && (s16)si < 9) {
        k1 = (u16)(OVR_ALT_00BD4(4) - 1);
        k2 = (u16)(OVR_ALT_00BD4(4) - 1);
        px = (u16)(NRD16((u16)(0x3334 + k1 * 2)) + a10);
        py = (u16)(NRD16((u16)(0x333e + k2 * 2)) + a12);
        found = 0;
        for (di = 0; di < si; di++)
            if (mom_rd8(p1 + di) == (u8)px && mom_rd8(p2 + di) == (u8)py)
                found = 1;
        if ((s16)px <= 0 || (s16)py <= 0 ||
            (s16)px >= 0x3b || (s16)py >= 0x27)
            found = 1;
        if (found == 1)
            continue;
        mom_wr8(p1 + si, (u8)px);
        mom_wr8(p2 + si, (u8)py);
        si++;
    }
    si = 9;
    while ((s16)si < (s16)a6) {
        k1 = (u16)(OVR_ALT_00BD4(4) - 1);
        k2 = (u16)(OVR_ALT_00BD4(4) - 1);
        px = (u16)((u16)(OVR_ALT_00BD4(2) * NRD16((u16)(0x3334 + k1 * 2))) + a10);
        py = (u16)((u16)(OVR_ALT_00BD4(2) * NRD16((u16)(0x333e + k2 * 2))) + a12);
        found = 0;
        for (di = 0; di < si; di++)
            if (mom_rd8(p1 + di) == (u8)px && mom_rd8(p2 + di) == (u8)py)
                found = 1;
        if ((s16)px <= 0 || (s16)py <= 0 ||
            (s8)(u8)px >= 0x3b || (s8)(u8)py >= 0x27)
            found = 1;
        if (found == 1)
            continue;
        mom_wr8(p1 + si, (u8)px);
        mom_wr8(p2 + si, (u8)py);
        si++;
    }
}

/* Synthetic stack layout for OVR_181D0: [bp-0x18] 10-byte array, then the
 * [bp-0xe] 10-byte array, then the two bytes at [bp-4]/[bp-3] that are
 * passed as a pointer to 0x9F9.  Keeping the spacing identical means the
 * original's arrA[10] read lands on the [bp-4] byte, as it does on the
 * real stack. */
#define OVR18_B 0xbdb0u   /* [bp-0x18] */
#define OVR18_A 0xbdbaU  /* [bp-0xe]  */
#define OVR18_C 0xbdc4u   /* [bp-4]    */

/* 0x471b0 (OVR_181D0) - resource-flow animation frame: bump the counter at
 * 0x38DC (wrapping at 0x7530), draw the current 10-entry row with the
 * 0x9F9/0x1C35 text helpers, and advance the column at 0x38DA / row at
 * 0x38D8, resetting when the grid is exhausted. */
void OVR_181D0(void) {
    u16 i, si, di, v;
    NWR16(0x38dc, (u16)(NRD16(0x38dc) + 1));
    if ((s16)NRD16(0x38dc) > 0x7530)
        NWR16(0x38dc, 0x46);
    if ((s16)NRD16(0x38dc) < 0x46)
        return;
    NWR8(OVR18_C, 0x44);
    for (i = 0; i < 0xa; i++)
        NWR8((u16)(OVR18_A + i), (u8)(i + 0xe0));
    for (i = 0; i < 0xa; i++)
        NWR8((u16)(OVR18_B + i), (u8)(0xe9 - i));
    NWR8(OVR18_B, 0xe8);
    FUNC_00E48(0x118, 0x7a, NRD16(0x948c));
    FUNC_008CC(0, 0x28, 0x13f, 0x89);
    si = NRD16(0x38da);
    for (i = 0; i < 0xa; i++) {
        u16 ch;
        if ((s16)si >= 0x63)
            break;
        if ((s16)(u16)(NRD16(0x38d8) + i) >= 0x30)
            break;
        ch = 0xe0;
        if ((s16)si < 0xa)
            ch = NRD8((u16)(OVR18_A + (0xa - si)));
        if ((s16)si > 0x58)
            ch = NRD8((u16)(OVR18_B + (0xa - (si - 0x58))));
        NWR8((u16)(OVR18_C + 1), (u8)ch);
        FUNC_009F9(2, OVR18_C);
        FUNC_01C35(0, si, NRD16((u16)(0x38de + (NRD16(0x38d8) + i) * 4)),
                   NRD16(0x948c));
        v = FUNC_00D56(NRD16((u16)(0x38de + (NRD16(0x38d8) + i) * 4)));
        if ((s16)v > 1) {
            di = (u16)(v + 1);
            while ((s16)di < 0x66) {
                FUNC_01C35(di, si, 0x3beb, NRD16(0x948c));
                di = (u16)(di + 4);
            }
        }
        FUNC_01C35(0x69, si, NRD16((u16)(0x38e0 + (NRD16(0x38d8) + i) * 4)),
                   NRD16(0x948c));
        si = (u16)(si + 0xa);
    }
    NWR16(0x38da, (u16)(NRD16(0x38da) - 1));
    if ((s16)NRD16(0x38da) < 1) {
        NWR16(0x38d8, (u16)(NRD16(0x38d8) + 1));
        NWR16(0x38da, (u16)(NRD16(0x38da) + 0xa));
        if ((s16)NRD16(0x38d8) > 0x30) {
            NWR16(0x38dc, 0);
            NWR16(0x38d8, 0);
            NWR16(0x38da, 0x5f);
        }
    }
    FUNC_02FDD(0x55, 0x23, NRD16(0x948c));
    FUNC_00923();
}

/* 0x343c5 (OVR_053E5) - place up to six random points: retry with a
 * shrinking budget (0xA) while the candidate is too close to the already
 * placed 4-byte records at [0x89da] or the 0x30-byte records at [0x89e2],
 * or while the map cell is empty and 0xBD4(0x28) still allows it.  The
 * retry counter at [bp-8] is read uninitialized by the original; the
 * reconstruction starts it at zero. */
void OVR_053E5(void) {
    u16 budget = 0xa;
    u16 count = 0;
    u16 retry = 0;      /* [bp-8]: uninitialized in the original */
    for (;;) {
        u16 px, py, si;
        if ((s16)count >= 6)
            break;
        retry++;
        if ((s16)retry > 0x1f4) {
            retry = 0x1c2;
            budget--;
        }
        px = (u16)(OVR_ALT_00BD4(0x36) + 2);
        py = (u16)(OVR_ALT_00BD4(0x22) + 2);
        if (ovr_map_tile(px, py, 0) != 0)
            goto check;
        if (ovr_map_tile(px, py, 1) != 0)
            goto check;
        if ((s16)OVR_ALT_00BD4(0x28) > 1)
            continue;
    check:
        for (si = 0; (s16)si < (s16)count; si++) {
            u16 base = ovr_far_base(0x89da) + (u16)(si * 4);
            if ((s16)FUNC_00CD4(px, py, mom_rd8(base), mom_rd8(base + 1), 0x3c)
                < (s16)budget)
                goto next_outer;
        }
        for (si = 0; (s16)si < 0x1e; si++) {
            u16 base = ovr_far_base(0x89e2) + (u16)(si * 0x30);
            if ((s16)FUNC_00CD4(px, py, mom_rd8(base), mom_rd8(base + 1), 0x3c)
                < 4)
                goto next_outer;
        }
        {
            u16 base = ovr_far_base(0x89da) + (u16)(count * 4);
            mom_wr8(base, (u8)px);
            mom_wr8(base + 1, (u8)py);
            mom_wr8(base + 2, 0xff);
        }
        OVR_07779(0, px, py);
        OVR_07779(1, px, py);
        {
            unsigned p = ovr_far_base(0x89f2) + (u16)(py * 0x78 + px * 2);
            mom_wr16(p, 0xa2);
            mom_wr16(p + 0x12c0, 0xa2);
        }
        count++;
    next_outer:
        ;
    }
}

/* 0x2f536 (OVR_00556) - main menu loop: register the menu resources,
 * build the 7+7 entry tables, and poll 0x7CDA until the entry matches the
 * escape value ([bp-6]) or a table entry; returns 1 (escape), 3 (entry
 * picked) or 2 (fallback). */
u16 OVR_00556(void) {
    u16 si = 0, di = 0;
    u16 i, w, esc;
    NWR16(0x52b8, FUNC_00522(0x3090, 0, NRD16(0x61ae)));
    for (i = 0; i < 0xf; i++)
        NWR16((u16)(0x8e4a + i * 2),
              FUNC_0053F(0x3090, (u16)(i + 9), NRD16(0x61ae)));
    NWR16(0x8e68, FUNC_0053F(0x3090, 0x27, NRD16(0x61ae)));
    OVR_ALT_010EE(1, 0x2abc);
    FUNC_06A75();
    NWR16(0x8e48, 0);
    NWR16(0x8de2, 7);
    for (i = 0; i < 7; i++)
        NWR16((u16)(0x8e0c + i * 2),
              FUNC_05D6B(0xa8, (u16)(i * 0x16 + 0x1a), 0xed,
                         (u16)(i * 0x16 + 0x2a), 0x3049, 0xffff));
    for (i = 0; i < 7; i++)
        NWR16((u16)(0x8e1a + i * 2),
              FUNC_05D6B(0xf4, (u16)(i * 0x16 + 0x1a), 0x139,
                         (u16)(i * 0x16 + 0x2a), 0x3049, 0xffff));
    esc = FUNC_05FF9(0x3059);
    FUNC_0A55B(0x2f, 0x190, 1);
    OVR_045E1();
    FUNC_07D24(2);
    for (;;) {
        if (si)
            return 3;
        w = FUNC_07CDA();
        FUNC_00102();
        if (w == esc)
            return 1;
        for (i = 0; i < 0xe; i++) {
            if (NRD16((u16)(0x8e0c + i * 2)) == w) {
                FUNC_0A5B7();
                FUNC_021E9();
                NWR8(0x6900, (u8)i);
                (void)FUNC_02F79(0x6901, (u16)(i * 0x16 + 0x2ad0));
                si = 1;
            }
        }
        if (si)
            continue;
        OVR_ALT_2EF41();
        FUNC_00AB4();
        (void)FUNC_0A663();
        if (di == 0) {
            di = 1;
            FUNC_00D75();
        }
        FUNC_00128(2);
    }
}

/* 0x454ed (OVR_1650D) - build the 5 x 0x23 direction records: for each
 * record read the type at 0x35D2 + j*0x12 and the initial 32-bit mask at
 * 0x35D4/0x35D6, then walk a random direction process (jump table at
 * CS:0x2ACD, decoded against the table bytes) until both counters run
 * out; store the mask, the counter and four table bytes into the far
 * 0xC-byte record at [0x65AC].  The original keeps the 32-bit mask in
 * DX:AX; the C keeps the two words separately to stay bit-exact. */
#define OVR165_BITS(mhi, mlo) (((vhi & (mhi)) | (vlo & (mlo))) != 0)
void OVR_1650D(void) {
    u16 pi, pj;
    for (pi = 0; pi < 5; pi++)
        for (pj = 0; pj < 0x23; pj++) {
            unsigned base = ((unsigned)NRD16((u16)(0x65ac + pi * 4 + 2)) << 4)
                            + NRD16((u16)(0x65ac + pi * 4));
            u16 k = (u16)(pj * 0x12);
            s16 di = 0, n8 = 0, n10 = 0;
            u16 vlo, vhi, m6, t;
            mom_wr16(base + (u16)(pj * 0xc), 0);
            t = NRD16((u16)(k + 0x35d2));
            if (t == 0)
                di = (s16)NRD16((u16)(k + 0x35d0));
            else if (t == 1)
                n8 = (s16)NRD16((u16)(k + 0x35d0));
            else if (t == 2)
                n10 = (s16)NRD16((u16)(k + 0x35d0));
            vlo = NRD16((u16)(k + 0x35d6));
            vhi = NRD16((u16)(k + 0x35d4));
            m6 = NRD16((u16)(k + 0x35d8));
            if (n10 > 0) {
                di = n10;
                n8 = n10;
            }
            while (di > 0 || n8 > 0) {
                u16 sel = (u16)(OVR_ALT_00BD4(0xe) - 1);
                if (sel > 0xd)
                    continue;
                switch (sel) {
                case 0:
                    if (!OVR165_BITS(2, 0) && di > 0) {
                        if (OVR165_BITS(1, 0)) { vhi ^= 1; vhi |= 2; }
                        else vhi |= 1;
                        di--; n8--;
                    }
                    break;
                case 1:
                    if (!OVR165_BITS(0x10, 0) && di > 0) {
                        if (OVR165_BITS(8, 0)) { vhi ^= 8; vhi |= 0x10; }
                        else vhi |= 8;
                        di--; n8--;
                    }
                    break;
                case 2:
                    if (!OVR165_BITS(0x400, 0) && di > 0) {
                        if (OVR165_BITS(0x200, 0)) { vhi ^= 0x200; vhi |= 0x400; }
                        else vhi |= 0x200;
                        di--; n8--;
                    }
                    break;
                case 3:
                    if (!OVR165_BITS(0x80, 0) && di > 0) {
                        if (OVR165_BITS(0x40, 0)) { vhi ^= 0x40; vhi |= 0x80; }
                        else vhi |= 0x40;
                        di--; n8--;
                    }
                    break;
                case 4:
                    if (!OVR165_BITS(0, 1) && di > 0) {
                        if (OVR165_BITS(0x8000, 0)) { vhi ^= 0x8000; vlo |= 1; }
                        else vhi |= 0x8000;
                        di--; n8--;
                    }
                    break;
                case 5:
                    if (!OVR165_BITS(0x2000, 0) && di > 0) {
                        if (OVR165_BITS(0x1000, 0)) { vhi ^= 0x1000; vhi |= 0x2000; }
                        else vhi |= 0x1000;
                        di--; n8--;
                    }
                    break;
                case 6:
                    if (!OVR165_BITS(0, 8) && n8 > 0 && pj != 0x1f) {
                        u16 rec = (u16)(pj * 0x24);
                        if (OVR165_BITS(0, 4) &&
                            (s8)NRD8((u16)(rec + 0x210)) >= 0x1f &&
                            (s8)NRD8((u16)(rec + 0x210)) <= 0x26) {
                            vlo ^= 4;
                            vlo |= 8;
                        } else {
                            vlo |= 4;
                        }
                        di--; n8--;
                    }
                    break;
                case 7:
                    if (!OVR165_BITS(0, 0x200) && n8 > 0) {
                        if (OVR165_BITS(0, 0x100)) { vlo ^= 0x100; vlo |= 0x200; }
                        else vlo |= 0x100;
                        di--; n8--;
                    }
                    break;
                case 8:
                    if (n8 > 0) {
                        m6++;
                        di--; n8--;
                    }
                    break;
                case 9:
                    if (!OVR165_BITS(0, 0x2000) && pj != 0x22) {
                        vlo |= 0x2000;
                        di--; n8--;
                    }
                    break;
                case 10:
                    if (!OVR165_BITS(0, 0x1000) &&
                        (NRD16((u16)(pj * 0x24 + 0x226)) & 0x20) == 0) {
                        vlo |= 0x1000;
                        di--; n8--;
                    }
                    break;
                case 11:
                    if (!OVR165_BITS(0, 0x800)) {
                        vlo |= 0x800;
                        di--; n8--;
                    }
                    /* fall through */
                case 12:
                    if (!OVR165_BITS(0, 0x400) && di > 0) {
                        if (OVR165_BITS(0, 0x8000)) { vlo ^= 0x8000; vlo |= 0x400; }
                        else vlo |= 0x8000;
                        di--; n8--;
                    }
                    break;
                case 13:
                    if (!OVR165_BITS(0, 0x40) && n8 > 0) {
                        if (OVR165_BITS(0, 0x20)) { vlo ^= 0x20; vlo |= 0x40; }
                        else vlo |= 0x20;
                        di--; n8--;
                    }
                    break;
                }
            }
            mom_wr16((unsigned)(base + (u16)(pj * 0xc) + 4), vlo);
            mom_wr16((unsigned)(base + (u16)(pj * 0xc) + 2), vhi);
            mom_wr8((unsigned)(base + (u16)(pj * 0xc) + 6), (u8)m6);
            mom_wr8((unsigned)(base + (u16)(pj * 0xc) + 7), NRD8((u16)(k + 0x35da)));
            mom_wr8((unsigned)(base + (u16)(pj * 0xc) + 8), NRD8((u16)(k + 0x35dc)));
            mom_wr8((unsigned)(base + (u16)(pj * 0xc) + 9), NRD8((u16)(k + 0x35de)));
            mom_wr8((unsigned)(base + (u16)(pj * 0xc) + 0xa), NRD8((u16)(k + 0x35e0)));
        }
}

/* 0x43532 (OVR_14552) - per-record direction/weight table: find the strong
 * and weak axes among the five +0x695A words (globally for record 0 and
 * then per record), tag the axis fields, build the two local weight lists
 * from the 0x354C/0x3594 tables with the +0x6964..+0x6973 flags, and pick
 * the weighted index through 0xBD4 for each list. */
void OVR_14552(void) {
    u16 rec, si, di;
    s16 m, v;
    u16 imax, imax2;
    u16 arr6[6], arr5[5];

    imax = 0;
    m = (s16)NRD16(0x695a);
    for (si = 1; si < 5; si++) {
        v = (s16)NRD16((u16)(0x695a + si * 2));
        if (v > m) { imax = si; m = v; }
    }
    imax2 = 0;
    m = (s16)NRD16(0x695a);
    for (si = 1; si < 5; si++) {
        v = (s16)NRD16((u16)(0x695a + si * 2));
        if (v > m && imax != si) { imax2 = si; m = v; }
    }
    if (NRD16((u16)(0x695a + imax2 * 2)) == 0)
        imax2 = imax;
    NWR16(0x6dc4, imax);
    NWR16(0x6dc6, imax2);

    for (di = 1; (s16)di < (s16)NRD16(0x87d2); di++) {
        rec = (u16)(di * 0x4c8);
        imax = 0;
        m = (s16)NRD16((u16)(rec + 0x695a));
        for (si = 1; si < 5; si++) {
            v = (s16)NRD16((u16)(rec + 0x695a + si * 2));
            if (v > m) { imax = si; m = v; }
        }
        switch (imax) {
        case 0: NWR8((u16)(rec + 0x6b6c), 2); break;
        case 1: NWR8((u16)(rec + 0x6b94), 2); break;
        case 2: NWR8((u16)(rec + 0x6bb7), 2); break;
        case 3: NWR8((u16)(rec + 0x6be4), 2); break;
        case 4: NWR8((u16)(rec + 0x6c09), 2); break;
        }
        if ((s16)NRD16(0x87cc) >= 3) {
            switch (imax) {
            case 0:
                if (NRD8((u16)(rec + 0x6b77)) == 0)
                    NWR8((u16)(rec + 0x6b77), 1);
                break;
            case 1:
                if (NRD8((u16)(rec + 0x6b73)) == 0)
                    NWR8((u16)(rec + 0x6beb), 1);
                break;
            case 2:
                if (NRD8((u16)(rec + 0x6b77)) == 0)
                    NWR8((u16)(rec + 0x6c17), 1);
                break;
            case 3:
                if (NRD8((u16)(rec + 0x6b77)) == 0)
                    NWR8((u16)(rec + 0x6bc7), 1);
                break;
            case 4:
                if (NRD8((u16)(rec + 0x6b77)) == 0)
                    NWR8((u16)(rec + 0x6b9f), 1);
                break;
            }
        }
        imax2 = 0;
        m = (s16)NRD16((u16)(rec + 0x695a));
        for (si = 1; si < 5; si++) {
            v = (s16)NRD16((u16)(rec + 0x695a + si * 2));
            if (v > m && imax != si) { imax2 = si; m = v; }
        }
        if (NRD16((u16)(rec + 0x695a + imax2 * 2)) == 0)
            imax2 = imax;
        NWR16((u16)(rec + 0x6dc4), imax);
        NWR16((u16)(rec + 0x6dc6), imax2);
        for (si = 0; si < 6; si++)
            arr6[si] = NRD16((u16)(0x354c + imax * 0xc + si * 2));
        for (si = 0; si < 5; si++)
            arr5[si] = NRD16((u16)(0x3594 + imax * 0xa + si * 2));
        if (NRD8((u16)(rec + 0x6965)) == 1) {
            arr6[1] = (u16)(arr6[1] + 2); arr6[2] = (u16)(arr6[2] + 3);
            arr5[1] = (u16)(arr5[1] + 2); arr5[4] = (u16)(arr5[4] + 3);
        }
        if (NRD8((u16)(rec + 0x6966)) == 1) {
            arr6[3] = (u16)(arr6[3] + 3); arr5[2]++;
        }
        if (NRD8((u16)(rec + 0x6967)) == 1) {
            arr6[4] = (u16)(arr6[4] + 3); arr5[2]++;
        }
        if (NRD8((u16)(rec + 0x6969)) == 1)
            arr6[0] = (u16)(arr6[0] + 4);
        if (NRD8((u16)(rec + 0x696a)) == 1)
            arr6[5] = (u16)(arr6[5] + 4);
        if (NRD8((u16)(rec + 0x696c)) == 1)
            arr6[2] = (u16)(arr6[2] + 2);
        if (NRD8((u16)(rec + 0x6964)) == 1)
            arr5[3] = (u16)(arr5[3] + 2);
        if (NRD8((u16)(rec + 0x696e)) == 1)
            arr5[2] = (u16)(arr5[2] + 4);
        if (NRD8((u16)(rec + 0x696d)) == 1)
            arr5[4] = (u16)(arr5[4] + 4);
        if (NRD8((u16)(rec + 0x6973)) == 1)
            arr5[1] = (u16)(arr5[1] + 3);
        if (imax == 3)
            arr6[0] = 0;
        if (imax == 4)
            arr6[5] = 0;
        {
            u16 sum = 0;
            u16 val, idx;
            for (si = 0; si < 6; si++)
                sum = (u16)(sum + arr6[si]);
            val = OVR_ALT_00BD4(sum);
            idx = 0;
            val = (u16)(val - arr6[0]);
            while ((s16)val > 0 && (s16)idx < 5) {
                idx++;
                val = (u16)(val - arr6[idx]);
            }
            NWR16((u16)(rec + 0x6918), idx);
            sum = 0;
            for (si = 0; si < 5; si++)
                sum = (u16)(sum + arr5[si]);
            val = OVR_ALT_00BD4(sum);
            idx = 0;
            val = (u16)(val - arr5[0]);
            while ((s16)val > 0 && (s16)idx < 4) {
                idx++;
                val = (u16)(val - arr5[idx]);
            }
            NWR16((u16)(rec + 0x691a), idx);
        }
    }
}

/* 0x3fb8b (OVR_10BAB) - draw one entry of the interface list: the animated
 * icon word at 0x90C0 cycles mod 0xB, the frame and the two-line caption are
 * drawn from the 0x3510/0x351A geometry tables indexed by 0x910C, the
 * 0x90A2-selected resource strings, and the optional 0x90A0/0x909E texts. */
void OVR_10BAB(void) {
    u16 si, di;
    if (NRD16(0x90be) == 1) {
        FUNC_00D2E(0xf4, 0xb, NRD16(0x90c0));
        NWR16(0x90c0, (u16)((NRD16(0x90c0) + 1) % 0xb));
    }
    FUNC_00EEF();
    OVR_ALT_00974(4, 0);
    di = FUNC_012C2(0xaf, NRD16(0x910e), 0);
    si = (u16)(di + NRD16(0x9112) + NRD16((u16)(0x3524 + NRD16(0x910c) * 2)));
    FUNC_00D1C();
    FUNC_008CC(0, 0, si, 0xc7);
    FUNC_016D3(NRD16(0x9112), NRD16(0x9110),
               NRD16((u16)(0x90b6 + NRD16(0x90a2) * 2)));
    FUNC_015E5((u16)(NRD16(0x9112) + NRD16((u16)(0x3510 + NRD16(0x910c) * 2)) - 1),
               (u16)(NRD16(0x9110) + NRD16((u16)(0x351a + NRD16(0x910c) * 2))),
               NRD16((u16)(0x5c28 + NRD16(0x910c) * 2)));
    FUNC_00923();
    FUNC_0081C((u16)(si + 2), NRD16(0x9110), (u16)(si + 0x2f),
               (u16)(NRD16(0x9110) + 0x37), 0);
    FUNC_015E5((u16)(si + 1), NRD16(0x9110),
               NRD16((u16)((NRD16(0x909c) == 0 ? 0x90ae : 0x90a6) +
                      NRD16(0x90a2) * 2)));
    if (NRD16(0x90a0) != 0) {
        FUNC_0188D(NRD16(0x90a0), NRD16(0x61ac));
        FUNC_02FA4((u16)(si + NRD16(0x909a) + 7),
                   (u16)(NRD16(0x9110) + NRD16(0x9098)), NRD16(0x61ac));
    }
    if (NRD16(0x909e) != 0) {
        FUNC_0188D(NRD16(0x909e), NRD16(0x61ac));
        FUNC_02FA4((u16)(NRD16(0x9094) + si + 7),
                   (u16)(NRD16(0x9110) + NRD16(0x9096)), NRD16(0x61ac));
    }
    FUNC_009F9(4, (u16)(NRD16(0x90a2) * 5 + 0x34e8));
    FUNC_00974(4, 0xf, 0xf);
    FUNC_0098D((u16)(NRD16(0x9112) + NRD16((u16)(0x3524 + NRD16(0x910c) * 2)) + 1),
               (u16)(NRD16(0x9110) + 9), (u16)(di + 1), NRD16(0x910e), 0);
    FUNC_0098D((u16)(NRD16(0x9112) + NRD16((u16)(0x3524 + NRD16(0x910c) * 2))),
               (u16)(NRD16(0x9110) + 9), (u16)(di + 1), NRD16(0x910e), 0);
    FUNC_009F9(4, (u16)(NRD16(0x90a2) * 5 + 0x34fc));
    FUNC_0098D((u16)(NRD16(0x9112) + NRD16((u16)(0x3524 + NRD16(0x910c) * 2))),
               (u16)(NRD16(0x9110) + 8), (u16)(di + 1), NRD16(0x910e), 0);
    if (NRD16(0x90be) == 1) {
        FUNC_00D2E(0xf4, 0xb, NRD16(0x90c0));
        NWR16(0x90c0, (u16)((NRD16(0x90c0) + 1) % 0xb));
    }
}

/* 0x3d285 (OVR_0E2A5) - register a unit record: fill the 0x20-byte far
 * record at [0x68F8] + [0x87C8]*0x20 from the arguments and the 0x24-byte
 * unit table at 0x215, optionally raise its +0x17 flag from the 0x6964
 * byte of record a8, and (when a10 >= 0) set its +0xC/+0xE pair from the
 * 0x72-byte records at [0x89D2].  The original reads the stack slot
 * [bp-2] uninitialized; the reconstruction starts it at zero. */
void OVR_0E2A5(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10) {
    u16 idx = 0;   /* [bp-2]: uninitialized in the original */
    if (a6 == 0)
        return;
    {
        unsigned p = ovr_far_base(0x68f8) + (u16)(NRD16(0x87c8) * 0x20);
        mom_wr8(p, (u8)aA);
        mom_wr8(p + 1, (u8)aC);
        mom_wr8(p + 2, (u8)aE);
        mom_wr8(p + 3, (u8)a8);
        mom_wr8(p + 4, NRD8((u16)(0x215 + a6 * 0x24)));
        mom_wr8(p + 5, (u8)a6);
        mom_wr8(p + 6, 0xff);
        mom_wr8(p + 7, 0);
        mom_wr8(p + 8, NRD8((u16)(0x215 + a6 * 0x24)));
        mom_wr8(p + 0x16, NRD8((u16)(0x21f + a6 * 0x24)));
        mom_wr8(p + 9, 0);
        mom_wr8(p + 0xa, 0);
        mom_wr8(p + 0xb, 0);
        mom_wr8(p + 0xc, 0);
        mom_wr16(p + 0xe, 0);
        mom_wr8(p + 0x11, 0);
        mom_wr8(p + 0x12, 0);
        mom_wr16(p + 0x1a, 0);
        mom_wr16(p + 0x18, 0);
        mom_wr8(p + 0x10, 0);
        mom_wr8(p + 0x1c, 0xff);
        mom_wr8(p + 0x17, 0);
        if (NRD8((u16)(a8 * 0x4c8 + 0x6964)) != 0)
            mom_wr8(p + 0x17, 1);
    }
    if ((s16)a10 >= 0) {
        unsigned q = ovr_far_base(0x89d2) + (u16)(idx * 0x72);
        unsigned p = ovr_far_base(0x68f8) + (u16)(NRD16(0x87c8) * 0x20);
        if ((s8)mom_rd8(q + 0x24) > 0) {
            mom_wr16(p + 0xe, NRD16(0x1de6));
            mom_wr8(p + 0xc, 1);
        }
        if ((s8)mom_rd8(q + 0x26) > 0) {
            mom_wr16(p + 0xe, NRD16(0x1de8));
            mom_wr8(p + 0xc, 2);
        }
        if ((s8)mom_rd8(p + 0xc) > 3) {
            mom_wr16(p + 0xe, NRD16(0x1dea));
            mom_wr8(p + 0xc, 3);
        }
    }
    if ((s8)NRD8((u16)(a8 * 0x4c8 + 0x6965)) > 0)
        NWR8((u16)(NRD16(0x87c8) * 0x20 + 0x17),
             (u8)(NRD8((u16)(NRD16(0x87c8) * 0x20 + 0x17)) + 1));
    NWR16(0x87c8, (u16)(NRD16(0x87c8) + 1));
}

/* 0x35826 (OVR_06846) - normalize the tiles of record a6: small tile ids
 * collapse to 0xA2/0xA3 (0xA3 when the id is 2/3 or when 0xBD4(4) is 1),
 * ids 4/5 become 0xAB and the rest 0xA4.  The first map column is then
 * forced to 0xA7 (also at the 0x1248 offset) and, when 0xBD4(4) is 1, a
 * random-length run below it is set to 0xA7 as well. */
void OVR_06846(u16 a6) {
    u16 row, col;
    for (row = 0; row < 0x28; row++)
        for (col = 0; col < 0x3c; col++) {
            unsigned p = ovr_far_base(0x89f2) +
                         (u16)(a6 * 0x12c0 + row * 0x78 + col * 2);
            u16 t = mom_rd16(p);
            if (t == 0)
                continue;
            if (t <= 3) {
                if (t > 1)
                    mom_wr16(p, 0xa3);
                else if (OVR_ALT_00BD4(4) == 1)
                    mom_wr16(p, 0xa3);
                else
                    mom_wr16(p, 0xa2);
            } else if (t == 4 || t == 5) {
                mom_wr16(p, 0xab);
            } else {
                mom_wr16(p, 0xa4);
            }
        }
    for (col = 0; col < 0x3c; col++) {
        u16 base = (u16)(a6 * 0x12c0 + col * 2);
        mom_wr16(ovr_far_base(0x89f2) + base, 0xa7);
        mom_wr16(ovr_far_base(0x89f2) + (u16)(base + 0x1248), 0xa7);
        if (OVR_ALT_00BD4(4) == 1) {
            u16 n = OVR_ALT_00BD4(4);
            u16 i;
            for (i = 0; i < n && (s16)(u16)(col + i) < 0x3c; i++)
                mom_wr16(ovr_far_base(0x89f2) + (u16)(base + i * 2 + 0x78),
                         0xa7);
        }
        if (OVR_ALT_00BD4(4) == 1) {
            u16 n = OVR_ALT_00BD4(4);
            u16 i;
            for (i = 0; i < n && (s16)(u16)(col + i) < 0x3c; i++)
                mom_wr16(ovr_far_base(0x89f2) + (u16)(base + i * 2 + 0x11d0),
                         0xa7);
        }
    }
}

/* 0x3513e (OVR_0615E) - recompute the "connected" tiles of record a6:
 * count the 0x1E 0x30-byte records at [0x89E2] by their +0x2D state (0/1/2
 * for the matching +2 byte), refill the lowest two states from the surplus
 * of state 0 (limits 9/4 for record 0, 6/3 otherwise; the two refill loops
 * do NOT consume the surplus), then upgrade random state-0 records to
 * state 2 (tile 0xAA) and state 1 (tile 0xA9), merging each with 0x7779. */
void OVR_0615E(u16 a6) {
    u16 c2 = 0, c0 = 0, c1 = 0;   /* [bp-2] type2, [bp-4] type0, [bp-6] type1 */
    u16 n1 = 0, n2 = 0, lim = 0;  /* [bp-0xa], [bp-0xc], [bp-0xe] */
    u16 i;
    for (i = 0; i < 0x1e; i++) {
        unsigned p = ovr_far_base(0x89e2) + (u16)(i * 0x30);
        if ((u16)(s16)(s8)mom_rd8(p + 2) == a6) {
            u16 st = (u16)(s16)(s8)mom_rd8(p + 0x2d);
            if (st == 0) c0++;
            else if (st == 1) c1++;
            else if (st == 2) c2++;
        }
    }
    if (a6 == 0)
        lim = (c0 > 9) ? (u16)(c0 - 9) : 0;
    else
        lim = (c0 > 4) ? (u16)(c0 - 4) : 0;
    if (a6 == 0) {
        while (c2 < 6 && (s16)lim > 0) { c2++; n1++; }
        while (c1 < 6 && (s16)lim > 0) { c1++; n2++; }
    } else {
        while (c2 < 3 && (s16)lim > 0) { c2++; n1++; }
        while (c1 < 3 && (s16)lim > 0) { c1++; n2++; }
    }
    while ((s16)n1 > 0) {
        u16 idx = (u16)(OVR_ALT_00BD4(0x1e) - 1);
        unsigned p = ovr_far_base(0x89e2) + (u16)(idx * 0x30);
        u16 col, row;
        if ((u16)(s16)(s8)mom_rd8(p + 2) != a6)
            break;
        if (mom_rd8(p + 0x2d) != 0)
            break;
        mom_wr8(p + 0x2d, 2);
        col = (u16)(s16)(s8)mom_rd8(p);
        row = (u16)(s16)(s8)mom_rd8(p + 1);
        mom_wr16(ovr_far_base(0x89f2) +
                 (u16)(a6 * 0x12c0 + row * 0x78 + col * 2), 0xaa);
        OVR_07779(a6, col, row);
        n1--;
    }
    while ((s16)n2 > 0) {
        u16 idx = (u16)(OVR_ALT_00BD4(0x1e) - 1);
        unsigned p = ovr_far_base(0x89e2) + (u16)(idx * 0x30);
        u16 col, row;
        if ((u16)(s16)(s8)mom_rd8(p + 2) != a6)
            break;
        if (mom_rd8(p + 0x2d) != 0)
            break;
        mom_wr8(p + 0x2d, 1);
        col = (u16)(s16)(s8)mom_rd8(p);
        row = (u16)(s16)(s8)mom_rd8(p + 1);
        mom_wr16(ovr_far_base(0x89f2) +
                 (u16)(a6 * 0x12c0 + row * 0x78 + col * 2), 0xa9);
        OVR_07779(a6, col, row);
        n2--;
    }
}
