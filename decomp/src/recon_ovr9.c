/* Overlay function reconstructions, fifth batch (see recon_ovr.c for the
 * conventions).  Same flat-memory model; far pointers come from near
 * offset/segment global pairs. */
#include "mom.h"

/* Far pointer stored in a pair of near globals (offset first, segment
 * second); returns the relative-linear base address. */
static unsigned ovr9_far_base(u16 off) {
    return ((unsigned)NRD16((u16)(off + 2)) << 4) + NRD16(off);
}

/* Sign-extended byte (the original's `mov al, ...; cwde`). */
static u16 ovr9_sx8(u8 v) {
    return (u16)(s16)(s8)v;
}

/* 0x35d75 (OVR_06D95) - place 0x1E feature records in the 0x30-byte array at
 * [0x89E2].  Two passes (records 0..0xF, then 0x10..0x1D) pick a candidate
 * cell from a 5-wide grid, wrap it into the 0x3C x 0x28 map, and retry while
 * it is out of bounds, occupied (unless 0xBD4 allows it) or too close to an
 * existing record.  The record is then filled in and registered through
 * OVR_07292 (trail), OVR_0742F (collision check) and OVR_07519 (tile pick). */
void OVR_06D95(void) {
    u16 si, di;
    u16 v2, v4, v6, v8;      /* [bp-2], [bp-4], [bp-6], [bp-8] */
    s16 vx;
    unsigned rec;
    u16 off;

    si = 0;
    while ((s16)si < 0x10) {
    retry1:
        v2 = (u16)((s16)((s16)si % 5) * 0xc);
        v4 = (u16)((s16)((s16)si / 5) * 0xa);
        v6 = (u16)(OVR_ALT_00BD4(0x18) + v2 - 1);
        v8 = (u16)(OVR_ALT_00BD4(0x14) + v4 - 1);
        if ((s16)v6 >= 0x3c)
            v6 = (u16)(v6 - 0x3c);
        if ((s16)v8 >= 0x28)
            v8 = (u16)(v8 - 0x28);
        if ((s16)v6 < 0)
            v6 = (u16)(v6 + 0x3c);
        if ((s16)v8 < 0)
            v8 = (u16)(v8 + 0x28);
        if ((s16)v6 < 3)
            goto retry1;
        if ((s16)v8 < 2)
            goto retry1;
        if ((s16)v6 >= 0x39)
            goto retry1;
        if ((s16)v8 >= 0x25)
            goto retry1;
        off = (u16)((u16)((s16)v8 * 0x78) + (u16)(v6 << 1));
        if (mom_rd16(ovr9_far_base(0x89f2) + off) == 0 &&
            OVR_ALT_00BD4(0x28) != 1)
            goto retry1;
        for (di = 0; (s16)di < (s16)si; di++) {
            unsigned r = ovr9_far_base(0x89e2) + (u16)((s16)di * 0x30);
            if ((s16)FUNC_00CD4(v6, v8, ovr9_sx8(mom_rd8(r)),
                                ovr9_sx8(mom_rd8((u16)(r + 1))), 0x3c) < 3)
                goto retry1;
        }
        rec = ovr9_far_base(0x89e2) + (u16)((s16)si * 0x30);
        mom_wr8(rec, (u8)v6);
        mom_wr8((u16)(rec + 1), (u8)v8);
        mom_wr8((u16)(rec + 2), 0);
        mom_wr8((u16)(rec + 0x2e), 0);
        mom_wr8((u16)(rec + 3), 0xff);
        mom_wr8((u16)(rec + 4), (u8)(OVR_ALT_00BD4(6) + 4));
        OVR_07292(ovr9_sx8(mom_rd8((u16)(rec + 4))),
                  (u16)(NRD16(0x89e2) + (u16)((s16)si * 0x30) + 5),
                  NRD16(0x89e4),
                  (u16)(NRD16(0x89e2) + (u16)((s16)si * 0x30) + 0x19),
                  NRD16(0x89e4), v6, v8);
        if (OVR_0742F(si) == 1)
            goto retry1;
        OVR_07519(ovr9_sx8(mom_rd8((u16)(rec + 4))),
                  (u16)(NRD16(0x89e2) + (u16)((s16)si * 0x30) + 5),
                  NRD16(0x89e4),
                  (u16)(NRD16(0x89e2) + (u16)((s16)si * 0x30) + 0x19),
                  NRD16(0x89e4), ovr9_sx8(mom_rd8((u16)(rec + 2))),
                  (u16)(NRD16(0x89e2) + (u16)((s16)si * 0x30) + 0x2d),
                  NRD16(0x89e4));
        si++;
    }

    si = 0x10;
    while ((s16)si < 0x1e) {
    retry2:
        vx = (s16)(u16)(si - 0x14);
        v2 = (u16)((s16)(vx % 5) * 0xc);
        v4 = (u16)((s16)(vx / 5) * 0x14);
        v6 = (u16)(OVR_ALT_00BD4(0x18) + v2 - 1);
        v8 = (u16)(OVR_ALT_00BD4(0x28) + v4 - 1);
        if ((s16)v6 >= 0x3c)
            v6 = (u16)(v6 - 0x3c);
        if ((s16)v8 >= 0x28)
            v8 = (u16)(v8 - 0x28);
        if ((s16)v6 < 0)
            v6 = (u16)(v6 + 0x3c);
        if ((s16)v8 < 0)
            v8 = (u16)(v8 + 0x28);
        if ((s16)v6 < 3)
            goto retry2;
        if ((s16)v8 < 2)
            goto retry2;
        if ((s16)v6 >= 0x39)
            goto retry2;
        if ((s16)v8 >= 0x25)
            goto retry2;
        off = (u16)((u16)((s16)v8 * 0x78) + (u16)(v6 << 1));
        if (mom_rd16(ovr9_far_base(0x89f2) + off) == 0 &&
            OVR_ALT_00BD4(0x19) != 1)
            goto retry2;
        for (di = 0; (s16)di < (s16)si; di++) {
            unsigned r = ovr9_far_base(0x89e2) + (u16)((s16)di * 0x30);
            if (mom_rd8((u16)(r + 2)) != 1)
                continue;
            if ((s16)FUNC_00CD4(v6, v8, ovr9_sx8(mom_rd8(r)),
                                ovr9_sx8(mom_rd8((u16)(r + 1))), 0x3c) < 3)
                goto retry2;
        }
        rec = ovr9_far_base(0x89e2) + (u16)((s16)si * 0x30);
        mom_wr8(rec, (u8)v6);
        mom_wr8((u16)(rec + 1), (u8)v8);
        mom_wr8((u16)(rec + 2), 1);
        mom_wr8((u16)(rec + 0x2e), 0);
        mom_wr8((u16)(rec + 3), 0xff);
        mom_wr8((u16)(rec + 4), (u8)(OVR_ALT_00BD4(0xb) + 9));
        OVR_07292(ovr9_sx8(mom_rd8((u16)(rec + 4))),
                  (u16)(NRD16(0x89e2) + (u16)((s16)si * 0x30) + 5),
                  NRD16(0x89e4),
                  (u16)(NRD16(0x89e2) + (u16)((s16)si * 0x30) + 0x19),
                  NRD16(0x89e4), v6, v8);
        if (OVR_0742F(si) == 1)
            goto retry2;
        OVR_07519(ovr9_sx8(mom_rd8((u16)(rec + 4))),
                  (u16)(NRD16(0x89e2) + (u16)((s16)si * 0x30) + 5),
                  NRD16(0x89e4),
                  (u16)(NRD16(0x89e2) + (u16)((s16)si * 0x30) + 0x19),
                  NRD16(0x89e4), ovr9_sx8(mom_rd8((u16)(rec + 2))),
                  (u16)(NRD16(0x89e2) + (u16)((s16)si * 0x30) + 0x2d),
                  NRD16(0x89e4));
        si++;
    }
}
