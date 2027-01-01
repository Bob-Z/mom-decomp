/* Overlay function reconstruction.
 *
 * Same conventions as recon_ovr.c: flat memory model, near globals through
 * NRD8/NRD16/NWR8/NWR16, far pointers as offset/segment pairs of near globals
 * resolved with seg*16+off through mom_rd8/mom_wr8.
 *
 * All callees used here are already declared in mom.h:
 *   OVR_ALT_00BD4, FUNC_00CD4, FUNC_00C89, OVR_0EB98, OVR_0E77B,
 *   OVR_0D0C3, OVR_0E2A5.
 *
 * The five indirect jump tables of this function live at CS:0x1446,
 * CS:0x143C, CS:0x142A, CS:0x140E and CS:0x13F2.  The runtime CS base
 * that makes every decoded target land in this function (and matches the
 * undecoded db regions of the listing) is 0x33CB0.
 */
#include "mom.h"

/* Far pointer stored in a pair of near globals (offset first, segment
 * second); returns the relative-linear base address. */
static unsigned ovr16_far_base(u16 off) {
    return ((unsigned)NRD16((u16)(off + 2)) << 4) + NRD16(off);
}

/* Address of the current 0x72-byte record of the far array at [0x89d2],
 * plus a byte offset. */
static unsigned ovr16_slot(u16 off) {
    return ovr16_far_base(0x89d2) + (u16)(NRD16(0x87ca) * 0x72) + off;
}

/* 0x3457F (OVR_0559F) - place up to six map starting positions with a
 * random retry search.  Each try draws a column/row pair, rejects it when
 * the map cell is occupied or when it lies too close to already placed
 * records (the 0x89DE array, the 0x89E2 and 0x89D6 arrays, and the 0x89DA
 * array), and accepts it based on 0xEB98 and the number already placed.
 * After 0x3E8 tries the two distance limits are decremented (clamped to
 * 0xA / 1) and the search restarts; after 0x1F4 "too close" hits the
 * placed counter is reset.  The 6 selected entries are then expanded into
 * 0x72-byte records at [0x89D2] (with per-record type chosen from jump
 * tables, or by 0xBD4 when wizard flags are set), each record is passed to
 * 0xD0C3, and two rendering passes feed 0xE2A5 with x positions picked
 * from two more jump tables. */
void OVR_0559F(void) {
    s16 lim14 = 0x10;          /* [bp-0x14] distance limit          */
    s16 lim16 = 8;             /* [bp-0x16] half-distance limit     */
    u16 tries;                 /* [bp-0xe]  retry counter          */
    u16 i;                     /* [bp-0x12] loop index             */
    u16 found;                 /* [bp-0x10] "too close" flag       */
    u16 row, col;              /* [bp-0xc], [bp-0xa]               */
    u16 type;                  /* [bp-8]    map record selector    */
    u16 counts[2];             /* [bp-6], [bp-4]                   */
    u16 placed;                /* [bp-2]    placed so far          */
    u16 n18;                   /* [bp-0x18] too-close hit counter  */
    u16 di = 0;                /* the default switch path uses the
                                * caller's DI in the original        */
    u16 si, v;
    unsigned q, p;

L_outer:
    lim14 = (s16)(lim14 - 1);
    lim16 = (s16)(lim16 - 1);
    if (lim16 < 1)
        lim16 = 1;
    if (lim14 < 0xa)
        lim14 = 0xa;
    tries = 0;
    counts[0] = 0;
    counts[1] = 0;
    n18 = 0;
    placed = 0;

L_retry:
    tries = (u16)(tries + 1);
    type = 0;
    if (NRD8((u16)(placed * 0x4c8 + 0x696d)) != 0)
        type = 1;
    col = (u16)(OVR_ALT_00BD4(0x36) + 2);
    row = (u16)(OVR_ALT_00BD4(0x22) + 2);
    found = 0;
    p = ovr16_far_base(0x89f2) +
        (u16)(type * 0x12c0 + row * 0x78 + col * 2);
    if (mom_rd16(p) != 0)
        found = 1;
    for (si = 0; (s16)si < (s16)placed; si++) {
        q = ovr16_far_base(0x89de) + (u16)(si * 4);
        if ((u16)(s16)(s8)mom_rd8(q + 2) == type &&
            (s16)FUNC_00CD4(col, row, mom_rd8(q), mom_rd8(q + 1), 0x3c)
                < lim14)
            found = 1;
    }
    for (si = 0; si < 0x1e; si++) {
        q = ovr16_far_base(0x89e2) + (u16)(si * 0x30);
        if ((u16)(s16)(s8)mom_rd8(q + 2) == type) {
            v = FUNC_00CD4(col, row, mom_rd8(q), mom_rd8(q + 1), 0x3c);
            if ((s16)v < (s16)(lim16 / 2))
                found = 1;
        }
    }
    for (si = 0; si < 6; si++) {
        q = ovr16_far_base(0x89da) + (u16)(si * 4);
        if ((s16)FUNC_00C89(col, row, mom_rd8(q), mom_rd8(q + 1))
            < (s16)(lim16 / 2))
            found = 1;
    }
    for (si = 0; si < 0x66; si++) {
        q = ovr16_far_base(0x89d6) + (u16)(si * 0x18);
        if ((u16)(s16)(s8)mom_rd8(q + 2) == type) {
            v = FUNC_00CD4(col, row, mom_rd8(q), mom_rd8(q + 1), 0x3c);
            if ((s16)v < (s16)(lim16 / 2))
                found = 1;
        }
    }
    if ((s16)tries < 0x3e8 && found == 1)
        goto L_retry;
    v = OVR_0EB98(col, row, type);
    if ((s16)v < (s16)(8 - (s16)((s16)placed / 3))) {
        n18 = (u16)(n18 + 1);
        if ((s16)n18 > 0x1f4) {
            placed = 0;
            goto L_check;
        }
        goto L_retry;
    }
    q = ovr16_far_base(0x89de) + (u16)(placed * 4);
    mom_wr8(q, (u8)col);
    mom_wr8(q + 1, (u8)row);
    mom_wr8(q + 2, (u8)type);
    mom_wr8(q + 3, 1);
    counts[type] = (u16)(counts[type] + 1);
    placed = (u16)(placed + 1);

L_check:
    if ((s16)placed < 6 && (s16)tries < 0x3e8)
        goto L_retry;
    if ((s16)tries >= 0x3e8)
        goto L_outer;

    NWR16(0x87ca, 0);
    for (i = 0; (s16)i < (s16)NRD16(0x87d2); i++) {
        if (i == 0) {
            mom_wr8(ovr16_slot(0xe), NRD8(0x8ea4));
            goto L_ad2;
        }
        if (NRD8((u16)(i * 0x4c8 + 0x696d)) != 0) {
            switch ((u16)(OVR_ALT_00BD4(5) - 1)) {
            case 0:  mom_wr8(ovr16_slot(0xe), 1);   break;
            case 1:  mom_wr8(ovr16_slot(0xe), 2);   break;
            case 2:  mom_wr8(ovr16_slot(0xe), 3);   break;
            case 3:  mom_wr8(ovr16_slot(0xe), 4);   break;
            case 4:  mom_wr8(ovr16_slot(0xe), 0xd); break;
            }
        } else if ((s16)NRD16(0x87cc) > 2) {
            switch ((u16)(OVR_ALT_00BD4(5) - 1)) {
            case 0:  mom_wr8(ovr16_slot(0xe), 9);   break;
            case 1:  mom_wr8(ovr16_slot(0xe), 7);   break;
            case 2:  mom_wr8(ovr16_slot(0xe), 6);   break;
            case 3:  mom_wr8(ovr16_slot(0xe), 8);   break;
            case 4:  mom_wr8(ovr16_slot(0xe), 0xb); break;
            }
        } else {
            switch ((u16)(OVR_ALT_00BD4(9) - 1)) {
            case 0:  mom_wr8(ovr16_slot(0xe), 0);   break;
            case 1:  mom_wr8(ovr16_slot(0xe), 5);   break;
            case 2:  mom_wr8(ovr16_slot(0xe), 6);   break;
            case 3:  mom_wr8(ovr16_slot(0xe), 7);   break;
            case 4:  mom_wr8(ovr16_slot(0xe), 8);   break;
            case 5:  mom_wr8(ovr16_slot(0xe), 9);   break;
            case 6:  mom_wr8(ovr16_slot(0xe), 0xa); break;
            case 7:  mom_wr8(ovr16_slot(0xe), 0xb); break;
            case 8:  mom_wr8(ovr16_slot(0xe), 0xc); break;
            }
        }
        /* 0x34AA5: all switch paths converge here */
        q = ovr16_slot(0);
        if (mom_rd8(q + 0xe) == 7 &&
            OVR_0E77B(col, row, type) == 0)
            goto L_retry;
    L_ad2:
        q = ovr16_slot(0);
        mom_wr8(q + 0xf, mom_rd8(ovr16_far_base(0x89de) + (u16)(i * 4)));
        mom_wr8(q + 0x10, mom_rd8(ovr16_far_base(0x89de) + (u16)(i * 4 + 1)));
        mom_wr8(q + 0x11, mom_rd8(ovr16_far_base(0x89de) + (u16)(i * 4 + 2)));
        mom_wr8(q + 0x12, (u8)i);
        mom_wr8(q + 0x13, 1);
        mom_wr8(q + 0x14, 4);
        mom_wr8(q + 0x1e, 0);
        mom_wr16(q + 0x5e, 0);
        mom_wr16(q + 0x18, 0);
        mom_wr16(q + 0x1c, (u16)(i == 0 ? 2 : 0xfffc));
        mom_wr8(q + 0x43, 0);
        mom_wr8(q + 0x5a, 0);
        mom_wr8(q + 0x44, 0);
        mom_wr8(q + 0x45, 0);
        mom_wr8(q + 0x46, 0);
        mom_wr8(q + 0x47, 0);
        mom_wr8(q + 0x48, 0);
        mom_wr8(q + 0x49, 0);
        mom_wr8(q + 0x5b, 0);
        mom_wr8(q + 0x4a, 0);
        mom_wr8(q + 0x4b, 0);
        mom_wr8(q + 0x50, 0);
        mom_wr8(q + 0x4e, 0);
        mom_wr8(q + 0x4f, 0);
        mom_wr8(q + 0x4d, 0);
        mom_wr8(q + 0x4c, 0);
        mom_wr8(q + 0x51, 0);
        mom_wr8(q + 0x52, 0);
        mom_wr8(q + 0x53, 0);
        mom_wr8(q + 0x54, 0);
        mom_wr8(q + 0x55, 0);
        mom_wr8(q + 0x56, 0);
        mom_wr8(q + 0x57, 0);
        mom_wr8(q + 0x58, 0);
        mom_wr8(q + 0x59, 0);
        mom_wr8(q + 0x5c, 0);
        mom_wr8(q + 0x15, 3);
        for (si = 0; si < 0x24; si++)
            mom_wr8(q + si + 0x1f, 0xff);
        mom_wr8(q + 0x1f, 0);
        mom_wr8(q + 0x27, 1);
        mom_wr8(q + 0x22, 1);
        mom_wr8(q + 0x3f, 1);
        OVR_0D0C3((u16)(s16)(s8)mom_rd8(q + 0xe),
                  (u16)(NRD16(0x89d2) + (u16)(NRD16(0x87ca) * 0x72)),
                  NRD16(0x89d4));
        NWR16(0x87ca, (u16)(NRD16(0x87ca) + 1));
    }

    for (i = 0; (s16)i < (s16)NRD16(0x87d2); i++) {
        q = ovr16_far_base(0x89d2) + (u16)(i * 0x72);
        switch ((u16)(s16)(s8)mom_rd8(q + 0xe)) {
        case 0:  di = 0x27; break;
        case 1:  di = 0x2e; break;
        case 2:  di = 0x39; break;
        case 3:  di = 0x42; break;
        case 4:  di = 0x4c; break;
        case 5:  di = 0x53; break;
        case 6:  di = 0x59; break;
        case 7:  di = 0x5f; break;
        case 8:  di = 0x68; break;
        case 9:  di = 0x72; break;
        case 10: di = 0x78; break;
        case 11: di = 0x7f; break;
        case 12: di = 0x89; break;
        case 13: di = 0x93; break;
        }
        if (mom_rd8(q + 0xe) != 4)
            OVR_0E2A5(di, i, (u16)(s16)(s8)mom_rd8(q + 0xf),
                      (u16)(s16)(s8)mom_rd8(q + 0x10),
                      (u16)(s16)(s8)mom_rd8(q + 0x11), i);
    }

    for (i = 0; (s16)i < (s16)NRD16(0x87d2); i++) {
        q = ovr16_far_base(0x89d2) + (u16)(i * 0x72);
        switch ((u16)(s16)(s8)mom_rd8(q + 0xe)) {
        case 0:  di = 0x28; break;
        case 1:  di = 0x2f; break;
        case 2:  di = 0x3a; break;
        case 3:  di = 0x43; break;
        case 4:  di = 0x4c; break;
        case 5:  di = 0x54; break;
        case 6:  di = 0x5a; break;
        case 7:  di = 0x60; break;
        case 8:  di = 0x69; break;
        case 9:  di = 0x73; break;
        case 10: di = 0x79; break;
        case 11: di = 0x80; break;
        case 12: di = 0x8a; break;
        case 13: di = 0x94; break;
        }
        if (mom_rd8(q + 0xe) == 4)
            OVR_0E2A5(di, i, (u16)(s16)(s8)mom_rd8(q + 0xf),
                      (u16)(s16)(s8)mom_rd8(q + 0x10),
                      (u16)(s16)(s8)mom_rd8(q + 0x11), i);
        OVR_0E2A5(di, i, (u16)(s16)(s8)mom_rd8(q + 0xf),
                  (u16)(s16)(s8)mom_rd8(q + 0x10),
                  (u16)(s16)(s8)mom_rd8(q + 0x11), i);
    }
}
