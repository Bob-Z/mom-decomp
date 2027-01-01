/* Overlay function OVR_07EF7 (0x36ED7-0x37930 in the appended overlay).
 *
 * Register one unit record and distribute its point budget: the 0x18-byte
 * record si of the far array at [0x89D6] is filled from the arguments
 * (aA -> +0, aC -> +1, a8 -> +2, +3 = 1, +4 = category from a10) and the
 * budget a12 - first scaled by ([0x87CC] + 1) / 4 - is spread over the
 * record's +0xA / +0xC / +0x12[] / +0xE fields by a random dispatch until
 * less than 0x32 points remain.
 *
 * The jump tables are at CS:0x3CBD (a10: 0,1,2,3,4), CS:0x3CB1 (six
 * entries), CS:0x3CA9 (four), CS:0x3C9F (five) and CS:0x3C81 (fifteen);
 * the overlay CS base for this page resolves to 0x33CB0.
 *
 * The original reads the local [bp-4] uninitialized on the dispatch paths
 * that set no category; the reconstruction starts it at zero.
 */
#include "mom.h"

/* Every callee is already declared in mom.h: FUNC_005FE (0x5FE),
 * FUNC_00634 (0x634), FUNC_006E2 (0x6E2) and OVR_ALT_00BD4 (0xBD4). */

/* Far pointer stored in a pair of near globals (offset first, segment
 * second); returns the relative-linear base address. */
static unsigned ovr11_far_base(u16 off) {
    return ((unsigned)NRD16((u16)(off + 2)) << 4) + NRD16(off);
}

/* Address of the 0x18-byte record si in the far array at [0x89D6]. */
static unsigned ovr11_rec(u16 si) {
    return ovr11_far_base(0x89d6) + (u16)((s16)si * (s16)0x18);
}

void OVR_07EF7(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12) {
    u16 si = a6;
    u16 v2;      /* [bp-2]  scan index 0x96..0xC5                    */
    u16 v4 = 0;  /* [bp-4]  category 0x10..0x14 (uninitialized in part
                    of the original)                                 */
    u16 v6;      /* [bp-6]  scratch                                  */
    u16 v8;      /* [bp-8]  best record index, 0xFFFF = none          */
    u16 vA;      /* [bp-0xA] best value so far                       */
    u16 vC;      /* [bp-0xC] random upper bound                      */
    u16 vE;      /* [bp-0xE] retry counter                           */
    u16 di;
    unsigned p;

    (void)aE;    /* [bp+0xE] is never read by the original */

    /* a12 = (a12 * ([0x87CC] + 1)) / 4, low word (0x5FE then 0x634). */
    a12 = (u16)FUNC_00634(
        FUNC_005FE((u32)(s32)(s16)(NRD16(0x87cc) + 1), (u32)(s32)(s16)a12),
        4);

    p = ovr11_rec(si);
    mom_wr8(p, (u8)aA);                              /* +0  = aA */
    mom_wr8((unsigned)(p + 1), (u8)aC);              /* +1  = aC */
    mom_wr8((unsigned)(p + 2), (u8)a8);              /* +2  = a8 */
    mom_wr8((unsigned)(p + 3), 1);                   /* +3  = 1  */

    switch (a10) {                                  /* CS:0x3CBD */
    case 0: mom_wr8((unsigned)(p + 4), 0); break;
    case 1: mom_wr8((unsigned)(p + 4), 3); break;
    case 2: mom_wr8((unsigned)(p + 4), 2); break;
    case 3: mom_wr8((unsigned)(p + 4), 1); break;
    case 4: mom_wr8((unsigned)(p + 4), (u8)(OVR_ALT_00BD4(7) + 3)); break;
    }

    mom_wr16((unsigned)(p + 0xa), 0);
    mom_wr16((unsigned)(p + 0xc), 0);
    mom_wr8((unsigned)(p + 0xe), 0);
    mom_wr8((unsigned)(p + 0x10), 0);
    mom_wr8((unsigned)(p + 0xf), 0);
    mom_wr8((unsigned)(p + 5), 0);
    mom_wr8((unsigned)(p + 7), 0);
    mom_wr8((unsigned)(p + 6), 0);
    mom_wr8((unsigned)(p + 8), 0);

    if (a10 == 1) {
        v4 = 0x11;
    } else if (a10 == 3) {
        v4 = 0x12;
    } else if (a10 == 2) {
        v4 = 0x10;
    } else if (a10 == 0) {
        switch ((u16)(OVR_ALT_00BD4(6) - 1)) {       /* CS:0x3CB1 */
        case 0: case 1: v4 = 0x14; break;
        case 2: v4 = 0x12; break;
        case 3: v4 = 0x13; break;
        case 4: v4 = 0x10; break;
        case 5: v4 = 0x11; break;
        }
    } else if (mom_rd8((unsigned)(p + 4)) == 6 ||        /* 0x370E7 */
               mom_rd8((unsigned)(p + 4)) == 9 ||
               mom_rd8((unsigned)(p + 4)) == 0xa) {
        switch ((u16)(OVR_ALT_00BD4(4) - 1)) {       /* CS:0x3CA9 */
        case 0: case 1: case 2: v4 = 0x14; break;
        case 3: v4 = 0x13; break;
        }
    } else {
        switch ((u16)(OVR_ALT_00BD4(5) - 1)) {       /* CS:0x3C9F */
        case 0: case 1: v4 = 0x14; break;
        case 2: case 3: v4 = 0x12; break;
        case 4: v4 = 0x10; break;
        }
    }

    /* First scan (0x37182): retry up to 0xC8 times picking a random upper
     * bound until one 0x24-byte table record matches. */
    vE = 0;
    do {
        u16 d = OVR_ALT_00BD4(4);
        vC = (u16)((s16)a12 / (s16)d);
        vA = 0;
        v8 = 0xffff;
        for (v2 = 0x96; (s16)v2 < 0xc6; v2++) {
            u16 rec = (u16)((s16)v2 * (s16)0x24);
            if ((u16)(s16)(s8)NRD8((u16)(rec + 0x219)) != v4)
                continue;
            if (NRD8((u16)(rec + 0x220)) != 0)
                continue;
            if ((s16)NRD16((u16)(rec + 0x216)) <= (s16)vA)
                continue;
            if ((s16)NRD16((u16)(rec + 0x216)) >= (s16)vC)
                continue;
            vA = NRD16((u16)(rec + 0x216));
            v8 = v2;
        }
        vE++;
    } while (v8 == 0xffff && (s16)vE < 0xc8);

    if ((s16)vE < 0xc8) {
        p = ovr11_rec(si);
        mom_wr8((unsigned)(p + 5), (u8)v8);
        {
            u16 rec = (u16)((s16)(u16)mom_rd8((unsigned)(p + 5)) * (s16)0x24);
            mom_wr8((unsigned)(p + 6),
                    (u8)((s16)a12 / (s16)NRD16((u16)(rec + 0x216))));
        }
        if (mom_rd8((unsigned)(p + 6)) > 1) {         /* unsigned */
            if (OVR_ALT_00BD4(2) == 1)
                mom_wr8((unsigned)(p + 6),
                        (u8)(mom_rd8((unsigned)(p + 6)) + 0xff));
        }
        if (mom_rd8((unsigned)(p + 6)) > 8)           /* unsigned */
            mom_wr8((unsigned)(p + 6), 8);
        {
            u16 w = NRD16((u16)((s16)(u16)mom_rd8((unsigned)(p + 5)) * (s16)0x24
                                + 0x216));
            u16 n = mom_rd8((unsigned)(p + 6));
            a12 = (u16)(a12 - (u16)((s16)w * (s16)n));
        }
    }

    /* Second scan (0x37328): only for records whose +6 is neither 9 nor 0,
     * same search but the record at +5 is excluded and the bound is
     * random(0xA - +6). */
    vE = 0;
    p = ovr11_rec(si);
    if (mom_rd8((unsigned)(p + 6)) != 9 &&
        mom_rd8((unsigned)(p + 6)) != 0) {
        do {
            u16 d = OVR_ALT_00BD4((u16)(0xa - mom_rd8((unsigned)(p + 6))));
            vC = (u16)((s16)a12 / (s16)d);
            vA = 0;
            v8 = 0xffff;
            for (v2 = 0x96; (s16)v2 < 0xc6; v2++) {
                u16 rec = (u16)((s16)v2 * (s16)0x24);
                if ((u16)(s16)(s8)NRD8((u16)(rec + 0x219)) != v4)
                    continue;
                if (NRD8((u16)(rec + 0x220)) != 0)
                    continue;
                if ((s16)NRD16((u16)(rec + 0x216)) <= (s16)vA)
                    continue;
                if ((s16)NRD16((u16)(rec + 0x216)) >= (s16)vC)
                    continue;
                if ((u16)mom_rd8((unsigned)(p + 5)) == v2)
                    continue;
                vA = NRD16((u16)(rec + 0x216));
                v8 = v2;
            }
            vE++;
        } while (v8 == 0xffff && (s16)vE < 0xc8);
        if ((s16)vE < 0xc8) {
            p = ovr11_rec(si);
            mom_wr8((unsigned)(p + 7), (u8)v8);
            {
                u16 rec = (u16)((s16)(u16)mom_rd8((unsigned)(p + 7)) *
                                (s16)0x24);
                mom_wr8((unsigned)(p + 8),
                        (u8)((s16)a12 / (s16)NRD16((u16)(rec + 0x216))));
            }
            if ((s16)(u16)(mom_rd8((unsigned)(p + 6)) +
                           mom_rd8((unsigned)(p + 8))) > 9)
                mom_wr8((unsigned)(p + 8),
                        (u8)(9 - mom_rd8((unsigned)(p + 6))));
        }
    }

    /* 0x374D8: clear the counts whose record index stayed zero. */
    p = ovr11_rec(si);
    if (mom_rd8((unsigned)(p + 5)) == 0)
        mom_wr8((unsigned)(p + 6), 0);
    if (mom_rd8((unsigned)(p + 7)) == 0)
        mom_wr8((unsigned)(p + 8), 0);

    /* 0x37524: di = w(+5)*+6 + (w(+7)*+8) / 2. */
    {
        u16 w1 = NRD16((u16)((s16)(u16)mom_rd8((unsigned)(p + 5)) *
                             (s16)0x24 + 0x216));
        u16 w2 = NRD16((u16)((s16)(u16)mom_rd8((unsigned)(p + 7)) *
                             (s16)0x24 + 0x216));
        u16 t1 = (u16)((s16)w1 * (s16)mom_rd8((unsigned)(p + 6)));
        u16 t2 = (u16)((s16)w2 * (s16)mom_rd8((unsigned)(p + 8)));
        di = (u16)(t1 + (u16)((s16)t2 / 2));
    }
    if (NRD16(0x87cc) != 4)
        di = (u16)FUNC_00634(
            FUNC_006E2((u32)(s32)(s16)di, 2),
            (u32)(s32)(s16)(NRD16(0x87cc) + 1));
    if (a8 == 0)
        di = (u16)FUNC_00634(
            FUNC_005FE((u32)(s32)(s16)(u16)(OVR_ALT_00BD4(0x4c) + 0x31),
                       (u32)(s32)(s16)di), 0x64);
    else
        di = (u16)FUNC_00634(
            FUNC_005FE((u32)(s32)(s16)(u16)(OVR_ALT_00BD4(0x64) + 0x4b),
                       (u32)(s32)(s16)di), 0x64);
    if ((s16)di < 0x32)
        di = 0x32;

    if (a10 == 0) {
        v6 = OVR_ALT_00BD4(4);
        di = (u16)(di - (u16)((u16)((s16)v6 * (s16)v6) * (s16)0x32 + 0xff9c));
        mom_wr8((unsigned)(ovr11_rec(si) + 0xe), (u8)v6);
    }

    /* 0x3764B/0x378C5: random dispatch until fewer than 0x32 points are
     * left.  CS:0x3C81 selects the case. */
    for (;;) {
        u16 r;
        if ((s16)di < 0x32)
            break;
        r = (u16)(OVR_ALT_00BD4(0xf) - 1);
        if (r > 0xe)
            continue;
        switch (r) {
        case 0: case 1:
            v6 = (u16)((s16)OVR_ALT_00BD4(0x14) * (s16)0xa);
            if ((s16)v6 > (s16)di)
                v6 = di;
            v6 = (u16)((s16)v6 / (s16)0xa);
            v6 = (u16)((s16)v6 * (s16)0xa);
            di = (u16)(di - 0xc8);
            p = ovr11_rec(si);
            mom_wr16((unsigned)(p + 0xa),
                     (u16)(mom_rd16((unsigned)(p + 0xa)) + v6));
            break;
        case 2: case 3:
            v6 = (u16)((s16)OVR_ALT_00BD4(0x14) * (s16)0xa);
            if ((s16)v6 > (s16)di)
                v6 = di;
            v6 = (u16)((s16)v6 / (s16)0xa);
            v6 = (u16)((s16)v6 * (s16)0xa);
            di = (u16)(di - 0xc8);
            p = ovr11_rec(si);
            mom_wr16((unsigned)(p + 0xc),
                     (u16)(mom_rd16((unsigned)(p + 0xc)) + v6));
            break;
        case 4: case 5: case 6: case 7: case 8:
            p = ovr11_rec(si);
            if ((s8)mom_rd8((unsigned)(p + 0x10)) >= 3)
                break;
            if ((s16)di < 0x12c)
                break;
            v6 = (u16)((s16)OVR_ALT_00BD4(0x1b) * (s16)0x64);
            v6 = (u16)(v6 + 0x12c);
            if ((s16)v6 > (s16)di)
                v6 = di;
            v6 = (u16)((s16)v6 / (s16)0xa);
            v6 = (u16)((s16)v6 * (s16)0xa);
            di = (u16)(di - v6);
            mom_wr16((unsigned)(p +
                                (u16)(s16)(s8)mom_rd8((unsigned)(p + 0x10)) * 2 +
                                0x12), v6);
            mom_wr8((unsigned)(p + 0x10),
                    (u8)(mom_rd8((unsigned)(p + 0x10)) + 1));
            break;
        case 9:
            p = ovr11_rec(si);
            if ((s16)di < 0x190)
                break;
            if (mom_rd8((unsigned)(p + 0xf)) != 0)
                break;
            mom_wr8((unsigned)(p + 0xf), 1);
            di = (u16)(di - 0x3e8);
            break;
        case 10: case 11: case 12:
            v6 = OVR_ALT_00BD4(4);
            {
                u16 t = (u16)((s16)v6 * (s16)v6);
                t = (u16)((s16)t * (s16)0x32);
                if ((s16)t > (s16)di)
                    break;
                p = ovr11_rec(si);
                if ((s8)mom_rd8((unsigned)(p + 0xe)) >= 4)
                    break;
                di = (u16)(di - t);
                mom_wr8((unsigned)(p + 0xe),
                        (u8)(mom_rd8((unsigned)(p + 0xe)) + (u8)v6));
                if ((s8)mom_rd8((unsigned)(p + 0xe)) > 4)
                    mom_wr8((unsigned)(p + 0xe), 4);
            }
            break;
        case 13: case 14:
            v6 = OVR_ALT_00BD4(4);
            p = ovr11_rec(si);
            if (v6 == 1 && (s16)di >= 0xbb8) {
                mom_wr8((unsigned)(p + 0xe), 6);
                di = (u16)(di - 0xbb8);
            } else if ((s16)di >= 0x7d0) {
                mom_wr8((unsigned)(p + 0xe), 6);
                di = (u16)(di - 0xbb8);
            } else if ((s16)di >= 0x3e8) {
                mom_wr8((unsigned)(p + 0xe), 5);
                di = (u16)(di - 0xbb8);
            }
            break;
        }
    }

    /* 0x378CD: a saturated +0xE drops the accumulated slots. */
    p = ovr11_rec(si);
    if ((s8)mom_rd8((unsigned)(p + 0xe)) > 4) {
        mom_wr16((unsigned)(p + 0xa), 0);
        mom_wr16((unsigned)(p + 0xc), 0);
        mom_wr8((unsigned)(p + 0x10), 0);
        mom_wr8((unsigned)(p + 0xf), 0);
    }
}
