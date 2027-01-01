/* Overlay function reconstruction, batch 4 (see recon_ovr.c for the
 * conventions).
 *
 * OVR_0C092 (0x3b072, overlay offset 0xc092) - place map features (lairs)
 * on a map record.  The function first fills the 199-word terrain table at
 * DS:0x8EB0 from the two random pickers, then retries a random map position
 * (0xBD4(0x36)+3, 0xBD4(0x22)+3) until it is free of every object family
 * (0x72-byte records at [0x89D2], 0x30-byte at [0x89E2], 0x18-byte at
 * [0x89D6], 4-byte at [0x89DA]/[0x89DE]) or the 1000-try budget runs out.
 * The chosen position then becomes a fresh 0x72-byte record at
 * [0x89D2] + [0x87CA]*0x72: its type byte, neighbour flags at +0x1F and
 * sub-records are built from the tables at 0x215 and [0x6712], up to nine
 * sub-records are registered through 0xE2A5, and the record is finally
 * handed to 0xD0C3.  Up to 15 records are placed per call.
 *
 * CS base: 0x33cb0 (resolved by brute force; the page's jump tables live at
 * 0x3c02b..0x3c0a2 in the overlay listing, i.e. CS:0x837B..CS:0x83F2).
 *
 * Return value: the original leaves AX as whatever the last callee (0xD0C3,
 * a void routine) leaves there; modelled as 0 (callers ignore it).
 */
#include "mom.h"

/* Far pointer stored in a pair of near globals (offset first, segment
 * second); returns the relative-linear base address. */
static unsigned ovr14_far_base(u16 off) {
    return ((unsigned)NRD16((u16)(off + 2)) << 4) + NRD16(off);
}

/* Offset of the 0x72-byte record currently being appended to [0x89D2]
 * (its index is [0x87CA]). */
static u16 ovr14_rec(void) {
    return (u16)(NRD16(0x87ca) * 0x72);
}

static u8 ovr14_rec_rd(u16 off) {
    return mom_rd8(ovr14_far_base(0x89d2) + (u16)(ovr14_rec() + off));
}

static void ovr14_rec_wr(u16 off, u8 v) {
    mom_wr8(ovr14_far_base(0x89d2) + (u16)(ovr14_rec() + off), v);
}

/* Word tile of the map at [0x89F2] (record, column, row). */
static u16 ovr14_tile(u16 rec, u16 col, u16 row) {
    return mom_rd16(ovr14_far_base(0x89f2) +
                    (u16)(rec * 0x12c0 + row * 0x78 + col * 2));
}

/* u16 OVR_0C092(u16 a6) */
u16 OVR_0C092(u16 a6) {
    u16 vE = 0;         /* [bp-0xe]  placement budget / retry counter */
    u16 v2 = 0, v4 = 0; /* [bp-2]/[bp-4] chosen column / row */
    u16 v6 = 0;         /* [bp-6]   position-rejected flag */
    u16 v8 = 0;         /* [bp-8]   */
    u16 vA = 0, vC = 0; /* [bp-0xa]/[bp-0xc] matching 0x215 records */
    u16 v10 = 0;        /* [bp-0x10] 0xE77B result */
    u16 si, di;

    /* Fill the terrain table at 0x8EB0[1..0xC7] with a value from the
     * record-0 picker (0xBD4(9)) or the other-records picker (0xBD4(5)). */
    for (di = 1; (s16)di < 0xc8; di++) {
        if (a6 == 0) {
            switch ((u16)(OVR_ALT_00BD4(9) - 1)) {
            case 0:  NWR16((u16)(0x8eb0 + di * 2), 0); break;
            case 1:  NWR16((u16)(0x8eb0 + di * 2), 5); break;
            case 2:  NWR16((u16)(0x8eb0 + di * 2), 6); break;
            case 3:
            case 4:  NWR16((u16)(0x8eb0 + di * 2), 8); break;
            case 5:  NWR16((u16)(0x8eb0 + di * 2), 9); break;
            case 6:  NWR16((u16)(0x8eb0 + di * 2), 0xa); break;
            case 7:  NWR16((u16)(0x8eb0 + di * 2), 0xb); break;
            case 8:  NWR16((u16)(0x8eb0 + di * 2), 0xc); break;
            case 9:  NWR16((u16)(0x8eb0 + di * 2), 0); break;
            case 10: NWR16((u16)(0x8eb0 + di * 2), 8); break;
            case 11: NWR16((u16)(0x8eb0 + di * 2), 0xb); break;
            case 12: NWR16((u16)(0x8eb0 + di * 2), 8); break;
            }
        } else {
            switch ((u16)(OVR_ALT_00BD4(5) - 1)) {
            case 0: NWR16((u16)(0x8eb0 + di * 2), 1); break;
            case 1: NWR16((u16)(0x8eb0 + di * 2), 2); break;
            case 2: NWR16((u16)(0x8eb0 + di * 2), 3); break;
            case 3: NWR16((u16)(0x8eb0 + di * 2), 4); break;
            case 4: NWR16((u16)(0x8eb0 + di * 2), 0xd); break;
            }
        }
    }

    di = 0;
    for (;;) {
        if ((s16)di >= 0xf)
            break;
        if ((s16)vE >= 0x3e8)
            break;

        /* ---- pick a random position and test it ---- */
    retry:
        vE = (u16)(vE + 1);
        v2 = (u16)(OVR_ALT_00BD4(0x36) + 3);
        v4 = (u16)(OVR_ALT_00BD4(0x22) + 3);
        v6 = 0;
        if (ovr14_tile(a6, v2, v4) == 0)
            v6 = 1;
        if (ovr14_tile(a6, v2, v4) >= 2 && ovr14_tile(a6, v2, v4) <= 0xa1)
            v6 = 1;

        for (si = 0; (s16)si < (s16)NRD16(0x87d2); si++) {
            unsigned p = ovr14_far_base(0x89de) + (u16)(si << 2);
            if ((s16)FUNC_00C89(v2, v4, (u16)(s16)(s8)mom_rd8(p),
                                (u16)(s16)(s8)mom_rd8((unsigned)(p + 1))) < 5)
                v6 = 1;
        }
        for (si = 0; (s16)si < (s16)NRD16(0x87ca); si++) {
            unsigned p = ovr14_far_base(0x89d2) + (u16)(si * 0x72);
            if ((u16)(s16)(s8)mom_rd8((unsigned)(p + 0x11)) != a6)
                continue;
            if ((s16)FUNC_00CD4(v2, v4,
                                (u16)(s16)(s8)mom_rd8((unsigned)(p + 0xf)),
                                (u16)(s16)(s8)mom_rd8((unsigned)(p + 0x10)),
                                0x3c) < 4)
                v6 = 1;
        }
        for (si = 0; si < 0x1e; si++) {
            unsigned p = ovr14_far_base(0x89e2) + (u16)(si * 0x30);
            if ((u16)(s16)(s8)mom_rd8((unsigned)(p + 2)) != a6)
                continue;
            if ((s16)FUNC_00C89(v2, v4, (u16)(s16)(s8)mom_rd8(p),
                                (u16)(s16)(s8)mom_rd8((unsigned)(p + 1))) < 4)
                v6 = 1;
        }
        for (si = 0; si < 6; si++) {
            unsigned p = ovr14_far_base(0x89da) + (u16)(si << 2);
            if ((s16)FUNC_00C89(v2, v4, (u16)(s16)(s8)mom_rd8(p),
                                (u16)(s16)(s8)mom_rd8((unsigned)(p + 1))) < 4)
                v6 = 1;
        }
        for (si = 0; si < 0x66; si++) {
            unsigned p = ovr14_far_base(0x89d6) + (u16)(si * 0x18);
            if ((u16)(s16)(s8)mom_rd8((unsigned)(p + 2)) != a6)
                continue;
            if ((s16)FUNC_00C89(v2, v4, (u16)(s16)(s8)mom_rd8(p),
                                (u16)(s16)(s8)mom_rd8((unsigned)(p + 1))) < 4)
                v6 = 1;
        }
        if ((s16)vE < 0x3e8 && v6 == 1)
            goto retry;
        if ((s16)vE >= 0x3e8)
            return 0;

        /* ---- build the new record ---- */
        v10 = OVR_0E77B(v2, v4, a6);
        if (a6 == 0) {
            switch ((u16)(OVR_ALT_00BD4(9) - 1)) {
            case 0:  ovr14_rec_wr(0xe, 0); break;
            case 1:  ovr14_rec_wr(0xe, 5); break;
            case 2:  ovr14_rec_wr(0xe, 6); break;
            case 3:
                ovr14_rec_wr(0xe, (u8)((v10 == 1) ? 7 : 8));
                break;
            case 4:  ovr14_rec_wr(0xe, 8); break;
            case 5:  ovr14_rec_wr(0xe, 9); break;
            case 6:  ovr14_rec_wr(0xe, 0xa); break;
            case 7:  ovr14_rec_wr(0xe, 0xb); break;
            case 8:  ovr14_rec_wr(0xe, 0xc); break;
            case 9:  ovr14_rec_wr(0xe, 0); break;
            case 10: ovr14_rec_wr(0xe, 8); break;
            case 11: ovr14_rec_wr(0xe, 0xb); break;
            case 12: ovr14_rec_wr(0xe, 8); break;
            }
        } else {
            switch ((u16)(OVR_ALT_00BD4(5) - 1)) {
            case 0: ovr14_rec_wr(0xe, 1); break;
            case 1: ovr14_rec_wr(0xe, 2); break;
            case 2: ovr14_rec_wr(0xe, 3); break;
            case 3: ovr14_rec_wr(0xe, 4); break;
            case 4: ovr14_rec_wr(0xe, 0xd); break;
            }
        }
        if ((s16)OVR_ALT_00BD4(4) > 1) {
            u16 t = mom_rd8(ovr14_far_base(0x89e6) +
                            (u16)(a6 * 0x960 + v4 * 0x3c + v2));
            ovr14_rec_wr(0xe, NRD8((u16)(0x8eb0 + (u16)(t << 1))));
        }

        ovr14_rec_wr(0xf, (u8)v2);
        ovr14_rec_wr(0x10, (u8)v4);
        ovr14_rec_wr(0x11, (u8)a6);
        ovr14_rec_wr(0x12, 5);
        {
            u16 rnd = OVR_ALT_00BD4(4);
            u16 q = (u16)((s16)(NRD16(0x87cc) + 1) / 3);
            ovr14_rec_wr(0x14, (u8)((u8)rnd + (u8)q + 1));
        }
        if ((s16)NRD16(0x87cc) > 2) {
            if (OVR_ALT_00BD4(5) == 1) {
                u16 rnd = OVR_ALT_00BD4(0xa);
                u16 q = (u16)((s16)(NRD16(0x87cc) + 1) / 3);
                ovr14_rec_wr(0x14, (u8)((u8)rnd + (u8)q));
            }
        }
        ovr14_rec_wr(0x13, (u8)((s16)(s8)ovr14_rec_rd(0x14) / 4));
        ovr14_rec_wr(0x1e, 0);
        ovr14_rec_wr(0x5a, 0);
        ovr14_rec_wr(0x43, 0);
        ovr14_rec_wr(0x44, 0);
        ovr14_rec_wr(0x45, 0);
        ovr14_rec_wr(0x46, 0);
        ovr14_rec_wr(0x47, 0);
        ovr14_rec_wr(0x48, 0);
        ovr14_rec_wr(0x49, 0);
        ovr14_rec_wr(0x5b, 0);
        ovr14_rec_wr(0x4a, 0);
        ovr14_rec_wr(0x4b, 0);
        ovr14_rec_wr(0x50, 0);
        ovr14_rec_wr(0x4e, 0);
        ovr14_rec_wr(0x4f, 0);
        ovr14_rec_wr(0x4d, 0);
        ovr14_rec_wr(0x4c, 0);
        ovr14_rec_wr(0x51, 0);
        ovr14_rec_wr(0x52, 0);
        ovr14_rec_wr(0x53, 0);
        ovr14_rec_wr(0x54, 0);
        ovr14_rec_wr(0x55, 0);
        ovr14_rec_wr(0x56, 0);
        ovr14_rec_wr(0x57, 0);
        ovr14_rec_wr(0x58, 0);
        ovr14_rec_wr(0x59, 0);
        ovr14_rec_wr(0x5c, 0);
        mom_wr16(ovr14_far_base(0x89d2) + (u16)(ovr14_rec() + 0x1c), 0xfffc);

        for (si = 0; si < 0x24; si++)
            ovr14_rec_wr((u16)(0x1f + si), 0xff);
        ovr14_rec_wr(0x1f, 0);

        /* The 24-way switch on +0x14-2; each case falls through to the
         * next, so a case sets every field of the cases below it. */
        {
            u16 idx = (u16)((s16)(s8)ovr14_rec_rd(0x14) - 2);
            if (idx <= 0x17) {
                if (idx >= 0xc) ovr14_rec_wr(0x35, 1);
                if (idx >= 0xb) ovr14_rec_wr(0x25, 1);
                if (idx >= 0xa) ovr14_rec_wr(0x24, 1);
                if (idx >= 8)   ovr14_rec_wr(0x42, 1);
                if (idx >= 6)   ovr14_rec_wr(0x28, 1);
                if (idx >= 5)   ovr14_rec_wr(0x3c, 1);
                if (idx >= 3)   ovr14_rec_wr(0x23, 1);
                if (idx >= 2)   ovr14_rec_wr(0x3f, 1);
                if (idx >= 1)   ovr14_rec_wr(0x27, 1);
                ovr14_rec_wr(0x22, 1);
            }
        }

        /* Mark the sub-record offsets listed for this type at 0x1DF8. */
        {
            u16 t = (u16)((s16)(s8)ovr14_rec_rd(0xe) * 0x18);
            for (v8 = 0; (s16)NRD16((u16)(0x1df8 + t)) > (s16)v8; v8++)
                ovr14_rec_wr((u16)(0x1f + NRD16((u16)(0x1dfa + t + v8 * 2))),
                             0xff);
        }

        /* Propagate neighbour-flag conflicts from the 0x34-byte records
         * at [0x6712]. */
        for (si = 1; (s16)si <= 0x23; si++) {
            unsigned t = ovr14_far_base(0x6712) + (u16)(si * 0x34);
            if (ovr14_rec_rd((u16)(0x1f + si)) != 1)
                continue;
            if ((s16)mom_rd16((unsigned)(t + 0x14)) > 0x64) {
                if (ovr14_rec_rd((u16)(0x1f +
                                      mom_rd16((unsigned)(t + 0x14)))) == 0xff)
                    ovr14_rec_wr((u16)(0x1f + si), 0xff);
            } else {
                if (ovr14_rec_rd((u16)(0x1f +
                                      mom_rd16((unsigned)(t + 0x14)))) == 0xff ||
                    ovr14_rec_rd((u16)(0x1f +
                                      mom_rd16((unsigned)(t + 0x16)))) == 0xff)
                    ovr14_rec_wr((u16)(0x1f + si), 0xff);
            }
        }
        for (si = 1; (s16)si <= 0x23; si++) {
            unsigned t = ovr14_far_base(0x6712) + (u16)(si * 0x34);
            u16 o;
            if ((s16)mom_rd16((unsigned)(t + 0x18)) <= 0)
                continue;
            if (ovr14_rec_rd((u16)(0x1f + si)) != 1)
                continue;
            o = mom_rd16((unsigned)(t + 0x18));
            if (ovr14_rec_rd((u16)(0x1f + o)) != 1)
                continue;
            ovr14_rec_wr((u16)(0x1f + o), 0);
        }

        /* Pick the 0x215 table record matching the new record's type. */
        vA = 0;
        for (si = 0x28; (s16)si < 0x9a; si++) {
            u16 u = (u16)(0x215 + si * 0x24);
            u16 f;
            if ((u16)(s16)(s8)NRD8((u16)(u + 4)) !=
                (u16)(s16)(s8)ovr14_rec_rd(0xe))
                continue;
            f = NRD8((u16)(u + 5));
            if (f != 0) {
                u8 b = ovr14_rec_rd(f);
                if (b != 1 && b != 0)
                    continue;
            }
            f = NRD8((u16)(u + 6));
            if (f != 0) {
                u8 b = ovr14_rec_rd(f);
                if (b != 1 && b != 0)
                    continue;
            }
            if ((NRD16((u16)(u + 0x16)) & 0x20) != 0)
                continue;
            if (NRD8((u16)(u + 0xd)) != 0)
                continue;
            if (NRD8((u16)(u + 0xb)) != 0)
                continue;
            {
                u8 b = NRD8((u16)(u - 5));
                if (b == 0xff || (s16)(s8)b >= 0x64)
                    vA = si;
            }
        }
        vC = 0;
        for (si = 0x28; (s16)si < 0x9a; si++) {
            u16 u = (u16)(0x215 + si * 0x24);
            u16 f;
            if ((u16)(s16)(s8)NRD8((u16)(u + 4)) !=
                (u16)(s16)(s8)ovr14_rec_rd(0xe))
                continue;
            f = NRD8((u16)(u + 5));
            if (f != 0) {
                u8 b = ovr14_rec_rd(f);
                if (b != 1 && b != 0)
                    continue;
            }
            f = NRD8((u16)(u + 6));
            if (f != 0) {
                u8 b = ovr14_rec_rd(f);
                if (b != 1 && b != 0)
                    continue;
            }
            if ((NRD16((u16)(u + 0x16)) & 0x20) != 0)
                continue;
            if (NRD8((u16)(u + 0xd)) != 0)
                continue;
            if (NRD8((u16)(u + 0xb)) != 0)
                continue;
            {
                u8 b = NRD8((u16)(u - 5));
                if ((s8)b > 0 && (s8)b < 0x64)
                    vC = si;
            }
        }

        /* Register up to nine sub-records for the matching entry. */
        {
            u16 q = (u16)((s16)(s8)ovr14_rec_rd(0x14) / 4);
            for (si = 0; (s16)si < (s16)q && (s16)si < 9; si++)
                OVR_0E2A5(vA, 5, (u16)(s16)(s8)ovr14_rec_rd(0xf),
                          (u16)(s16)(s8)ovr14_rec_rd(0x10),
                          (u16)(s16)(s8)ovr14_rec_rd(0x11), NRD16(0x87ca));
        }
        if (vC == 0) {
            u16 q = (u16)((s16)(s8)ovr14_rec_rd(0x14) / 4);
            for (si = 0; (s16)si < (s16)q && (s16)si < 9; si++)
                OVR_0E2A5(vA, 5, (u16)(s16)(s8)ovr14_rec_rd(0xf),
                          (u16)(s16)(s8)ovr14_rec_rd(0x10),
                          (u16)(s16)(s8)ovr14_rec_rd(0x11), NRD16(0x87ca));
        } else {
            u16 q = (u16)((s16)(s8)ovr14_rec_rd(0x14) / 4);
            for (si = 0; (s16)si < (s16)q && (s16)si < 9; si++)
                OVR_0E2A5(vC, 5, (u16)(s16)(s8)ovr14_rec_rd(0xf),
                          (u16)(s16)(s8)ovr14_rec_rd(0x10),
                          (u16)(s16)(s8)ovr14_rec_rd(0x11), NRD16(0x87ca));
        }

        OVR_0D0C3((u16)(s16)(s8)ovr14_rec_rd(0xe),
                  (u16)(NRD16(0x89d2) + ovr14_rec()), NRD16(0x89d4));
        NWR16(0x87ca, (u16)(NRD16(0x87ca) + 1));
        di++;
    }
    return 0;
}
