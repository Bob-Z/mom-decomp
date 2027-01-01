/* Overlay function reconstructions, eighth batch (see recon_ovr.c for the
 * conventions).  Staged here until OVR_07EF7 is linked in. */
#include "mom.h"

void OVR_07EF7(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12);
u16  OVR_0E66C(u16 a6, u16 a8, u16 aA);
u16  FUNC_00CD4(u16 a, u16 b, u16 c, u16 d, u16 e);

/* Arithmetic shift right by one (the `cdq; sub ax,dx; sar ax,1` idiom). */
static s16 ovr_sar1(s16 v) {
    return (s16)(v < 0 ? -(((-v) + 1) / 2) : v / 2);
}

/* 0x36b36 (OVR_07B56) - place the unit sprites of one side: the first six
 * 0x18-byte records at [0x89DA] are drawn with random pattern rows, records
 * 6..0xB are shifted down from the six just drawn, the 0x1E map records at
 * [0x89E2] are drawn with their scaled strength, then two batches of random
 * sprites are placed until they no longer collide (0xCD4 >= 2) with the
 * records, and the last three records' flags are cleared. */
void OVR_07B56(u16 a6) {
    u16 v2 = 0x19;      /* [bp-2] */
    u16 si, di;
    u16 v4, v6, v8;

    (void)a6;

    for (si = 0; si < 6; si++) {
        unsigned base = ((unsigned)NRD16(0x89dc) << 4) + NRD16(0x89da);
        OVR_07EF7(si, 0,
                  (u16)(s16)(s8)mom_rd8(base + si * 4),
                  (u16)(s16)(s8)mom_rd8(base + si * 4 + 1),
                  3, 0, (u16)(OVR_ALT_00BD4(0xb) * 0x32 + 0x28a));
    }
    for (si = 6; si < 0xc; si++) {
        FUNC_00F62((u16)(NRD16(0x89d6) + si * 0x18), NRD16(0x89d8),
                   (u16)(NRD16(0x89d6) + (u16)(si - 6) * 0x18),
                   NRD16(0x89d8), 0x18, 0);
        mom_wr8(((unsigned)NRD16(0x89d8) << 4) +
                (u16)(NRD16(0x89d6) + si * 0x18 + 2), 1);
    }
    for (si = 0; si < 0x1e; si++) {
        unsigned base = ((unsigned)NRD16(0x89e4) << 4) + NRD16(0x89e2);
        s16 t = (s16)((s16)(s8)mom_rd8(base + si * 0x30 + 4) - 1) * (s16)NRD16(0x87ce);
        t = ovr_sar1(t);
        di = (u16)(s16)((s16)(t / 6) + 1);
        if ((s16)di > 4)
            di = 4;
        if ((s16)di < 1)
            di = 1;
        {
            s16 r4 = (s16)(s8)mom_rd8(base + si * 0x30 + 4);
            s16 v = (s16)((s16)(r4 * r4) *
                          (s16)(OVR_ALT_00BD4(0xb) + 4));
            v = (s16)(v * (s16)(NRD16(0x87ce) + 1));
            v = ovr_sar1(v);
            OVR_07EF7((u16)(si + 0xc),
                      (u16)(s16)(s8)mom_rd8(base + si * 0x30 + 2),
                      (u16)(s16)(s8)mom_rd8(base + si * 0x30),
                      (u16)(s16)(s8)mom_rd8(base + si * 0x30 + 1),
                      di,
                      (u16)((s16)(s8)mom_rd8(base + si * 0x30 + 0x2d) + 1),
                      (u16)v);
        }
    }
    for (si = 0; si < v2; si++) {
        for (;;) {
            do {
                v4 = (u16)(OVR_ALT_00BD4(2) - 1);       /* [bp-4] */
                v8 = (u16)(OVR_ALT_00BD4(0x36) + 2);    /* [bp-8] */
                v6 = (u16)(OVR_ALT_00BD4(0x22) + 2);    /* [bp-0xa] */
            } while (OVR_0E66C(v8, v6, v4) == 1);
            for (di = 0; (s16)di < (s16)(si + 0x2a); di++) {
                unsigned base = ((unsigned)NRD16(0x89d8) << 4) + NRD16(0x89d6);
                if ((s16)FUNC_00CD4(v8, v6,
                                    (u16)(s16)(s8)mom_rd8(base + di * 0x18),
                                    (u16)(s16)(s8)mom_rd8(base + di * 0x18 + 1),
                                    0x3c) < 2)
                    break;
            }
            if ((s16)di < (s16)(si + 0x2a))
                continue;
            {
                u16 v = v4 == 0 ? (u16)(OVR_ALT_00BD4(0x1d) * 0x32 + 0x32)
                                : (u16)(OVR_ALT_00BD4(0x18) * 0x64 + 0x64);
                OVR_07EF7((u16)(si + 0x2a), v4, v8, v6, 4, v, v);
            }
            break;
        }
    }
    for (si = 0; si < 0x20; si++) {
        for (;;) {
            do {
                v4 = (u16)(OVR_ALT_00BD4(2) - 1);
                v8 = (u16)(OVR_ALT_00BD4(0x36) + 2);
                v6 = (u16)(OVR_ALT_00BD4(0x22) + 2);
            } while (OVR_0E66C(v8, v6, v4) == 1);
            for (di = 0; (s16)di < (s16)(v2 + si + 0x2a); di++) {
                unsigned base = ((unsigned)NRD16(0x89d8) << 4) + NRD16(0x89d6);
                if ((s16)FUNC_00CD4(v8, v6,
                                    (u16)(s16)(s8)mom_rd8(base + di * 0x18),
                                    (u16)(s16)(s8)mom_rd8(base + di * 0x18 + 1),
                                    0x3c) < 2)
                    break;
            }
            if ((s16)di < (s16)(v2 + si + 0x2a))
                continue;
            {
                u16 v = (u16)(OVR_ALT_00BD4(v4 == 0 ? 0xa : 0x14) * 0xa);
                OVR_07EF7((u16)(si + v2 + 0x2a), v4, v8, v6, 4, v, v);
            }
            break;
        }
    }
    for (si = (u16)(v2 + 0x4a); (s16)si < (s16)(v2 + 0x4d); si++)
        mom_wr8(((unsigned)NRD16(0x89d8) << 4) +
                (u16)(NRD16(0x89d6) + si * 0x18 + 3), 0);
}
