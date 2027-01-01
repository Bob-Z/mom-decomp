/* Overlay function reconstruction, tenth batch (see recon_ovr.c for the
 * conventions). */
#include "mom.h"

/* OVR_02050's 0x54-byte stack frame, modelled as one contiguous scratch
 * block: [bp-o] == FR(o).  The scalars that are never address-taken stay C
 * locals.  The 0x12-byte flag array [bp-0x54], the string buffer [bp-0x42]
 * and the caption buffers [bp-0x26..-0x18] all live inside this block with
 * their original spacing, so the original overlaps are preserved. */
#define F_BASE 0xbf00u
#define FR(o)  ((u16)(F_BASE + (0x54 - (o))))

u16 FUNC_0237C(void);                   /* 0x237c */

/* 0x31030 (OVR_02050) - icon/resource summary page: copy the caption
 * strings into the stack frame, draw the frame and the selected name,
 * re-balance the five slot counts (0x695A/5C/5E/60/62) against the 0xB
 * budget at 0x8E94 (only for the 0x8E0C menu entry matching the current
 * selection), then draw the five icon rows, the 2x6 grid and the footer
 * list.  [0x8D50] receives the resulting page code. */
void OVR_02050(void) {
    u16 si, di, k;
    u16 w2;              /* [bp-2]  current selection */
    u16 w4;              /* [bp-4]  budget snapshot */
    u16 w8;              /* [bp-8]  number of set 0x6964 entries */
    u16 cnt;             /* [bp-0xe] adjusted budget */
    u16 icons;           /* [bp-0xc] */
    u16 icons2;          /* [bp-0xa] */
    u16 xpos;            /* [bp-6]  running icon x position */
    u16 p6964;

    FUNC_00615(0x2f84, 0x21d1, FR(0x18), 0x21d1, 0xa);
    FUNC_00615(0x2f8e, 0x21d1, FR(0x1e), 0x21d1, 5);
    FUNC_00615(0x2f93, 0x21d1, FR(0x24), 0x21d1, 5);
    NWR16(FR(0x26), NRD16(0x2f98));
    NWR16(FR(0x28), NRD16(0x2f9a));
    NWR16(FR(0x2a), NRD16(0x2f9c));
    NWR16(FR(0x2c), NRD16(0x2f9e));
    FUNC_00615(0x2fa0, 0x21d1, FR(0x54), 0x21d1, 0x12);
    p6964 = 0x6964;      /* [bp-0x2e] */
    w2 = FUNC_0237C();
    xpos = 0x24;

    FUNC_015E5(0, 0, NRD16(0x52b8));
    FUNC_015E5(0x18, 0xa,
               NRD16((u16)(0x52c6 + (u16)(s16)(s8)NRD8(0x6900) * 2)));
    FUNC_0081C(0xfb, 0xb5, 0x11a, 0xc4, 0);

    w8 = 0;
    for (si = 0; si < 0x12; si++)
        if (NRD8((u16)(p6964 + si)) == 1)
            w8++;
    cnt = w8;
    for (si = 0; si < 5; si++)
        if (NRD8((u16)(p6964 +
                       NRD16((u16)(0x2de8 +
                                   NRD16((u16)(FR(0x18) + si * 2)) * 2)))) == 1)
            cnt++;
    if (NRD8((u16)(p6964 + 9)) == 1)
        cnt = (u16)(cnt + 2);
    NWR16(0x8e94, (u16)(0xb - cnt - NRD16(0x6960) - NRD16(0x6962) -
                        NRD16(0x695e) - NRD16(0x695a) - NRD16(0x695c)));
    w4 = NRD16(0x8e94);

    for (si = 0; si < 5; si++) {
        if (NRD16((u16)(0x8e0c + si * 2)) != w2)
            continue;
        switch (si) {
        case 0:         /* CS:0x4025[0] -> 0x31193 (0x6960 / 0x8DE0) */
            NWR16(0x8e94, (u16)(NRD16(0x8e94) + NRD16(0x6960)));
            for (di = 0; (s16)di < (s16)((s16)NRD16(0x8de0) / 8); di++) {
                if (NRD16(0x6962) != 0)
                    break;
                if (NRD16(0x8e94) == 0)
                    break;
                NWR16(0x8e94, (u16)(NRD16(0x8e94) - 1));
            }
            NWR16(0x6960, di);
            if ((u16)((s16)NRD16(0x8de0) / 8) == di &&
                NRD16(0x8e94) == w4 && NRD16(0x8e94) == 0)
                NWR16(0x8e94, 0xffff);
            break;
        case 1:         /* CS:0x4025[1] -> 0x311EE (0x6962 / 0x8DDE) */
            NWR16(0x8e94, (u16)(NRD16(0x8e94) + NRD16(0x6962)));
            for (di = 0; (s16)di < (s16)((s16)NRD16(0x8dde) / 8); di++) {
                if (NRD16(0x6960) != 0)
                    break;
                if (NRD16(0x8e94) == 0)
                    break;
                NWR16(0x8e94, (u16)(NRD16(0x8e94) - 1));
            }
            NWR16(0x6962, di);
            if ((u16)((s16)NRD16(0x8dde) / 8) == di &&
                NRD16(0x8e94) == w4 && NRD16(0x8e94) == 0)
                NWR16(0x8e94, 0xffff);
            break;
        case 2:         /* CS:0x4025[2] -> 0x31249 (0x695E / 0x8DDC) */
            NWR16(0x8e94, (u16)(NRD16(0x8e94) + NRD16(0x695e)));
            for (di = 0; (s16)di < (s16)((s16)NRD16(0x8ddc) / 8); di++) {
                if (NRD16(0x8e94) == 0)
                    break;
                NWR16(0x8e94, (u16)(NRD16(0x8e94) - 1));
            }
            NWR16(0x695e, di);
            if ((u16)((s16)NRD16(0x8ddc) / 8) == di &&
                NRD16(0x8e94) == w4 && NRD16(0x8e94) == 0)
                NWR16(0x8e94, 0xffff);
            break;
        case 3:         /* CS:0x4025[3] -> 0x3129B (0x695A / 0x8DDA) */
            NWR16(0x8e94, (u16)(NRD16(0x8e94) + NRD16(0x695a)));
            for (di = 0; (s16)di < (s16)((s16)NRD16(0x8dda) / 8); di++) {
                if (NRD16(0x8e94) == 0)
                    break;
                NWR16(0x8e94, (u16)(NRD16(0x8e94) - 1));
            }
            NWR16(0x695a, di);
            if ((u16)((s16)NRD16(0x8dda) / 8) == di &&
                NRD16(0x8e94) == w4 && NRD16(0x8e94) == 0)
                NWR16(0x8e94, 0xffff);
            break;
        case 4:         /* CS:0x4025[4] -> 0x312EC (0x695C / 0x8DD8) */
            NWR16(0x8e94, (u16)(NRD16(0x8e94) + NRD16(0x695c)));
            for (di = 0; (s16)di < (s16)((s16)NRD16(0x8dd8) / 8); di++) {
                if (NRD16(0x8e94) == 0)
                    break;
                NWR16(0x8e94, (u16)(NRD16(0x8e94) - 1));
            }
            NWR16(0x695c, di);
            if ((u16)((s16)NRD16(0x8dd8) / 8) == di &&
                NRD16(0x8e94) == w4 && NRD16(0x8e94) == 0)
                NWR16(0x8e94, 0xffff);
            break;
        }
        if (NRD16(0x8e94) == 0 && w4 == NRD16(0x8e94) &&
            NRD16(0x8e98) != w2)
            NWR16(0x8d50, 5);
        if ((s16)NRD16(0x8e94) < 0)
            NWR16(0x8e94, 0);
    }
    NWR16(0x8e98, w2);

    /* Five icon rows: a fixed column at x = 0xC5 + i*8 and a running
     * column at xpos, both with y = 0x87 for the second call. */
    for (si = 0; (s16)si < (s16)NRD16(0x6960); si++) {
        FUNC_015E5((u16)(0xc5 + si * 8), 0x31,
                   NRD16((u16)(0x8de6 +
                               NRD16((u16)(0x8d7e + si * 2)) * 2)));
        FUNC_015E5(xpos, 0x87,
                   NRD16((u16)(0x8de6 +
                               NRD16((u16)(0x8d52 + si * 2)) * 2)));
        xpos = (u16)(xpos + 8);
    }
    for (si = 0; (s16)si < (s16)NRD16(0x6962); si++) {
        FUNC_015E5((u16)(0xc5 + si * 8), 0x4b,
                   NRD16((u16)(0x8df8 +
                               NRD16((u16)(0x8d68 + si * 2)) * 2)));
        FUNC_015E5(xpos, 0x87,
                   NRD16((u16)(0x8df8 +
                               NRD16((u16)(0x8d52 + si * 2)) * 2)));
        xpos = (u16)(xpos + 8);
    }
    for (si = 0; (s16)si < (s16)NRD16(0x695e); si++) {
        FUNC_015E5((u16)(0xc5 + si * 8), 0x65,
                   NRD16((u16)(0x8dfe +
                               NRD16((u16)(0x8dc0 + si * 2)) * 2)));
        FUNC_015E5(xpos, 0x87,
                   NRD16((u16)(0x8dfe +
                               NRD16((u16)(0x8d52 + si * 2)) * 2)));
        xpos = (u16)(xpos + 8);
    }
    for (si = 0; (s16)si < (s16)NRD16(0x695a); si++) {
        FUNC_015E5((u16)(0xc5 + si * 8), 0x7f,
                   NRD16((u16)(0x8df2 +
                               NRD16((u16)(0x8d94 + si * 2)) * 2)));
        FUNC_015E5(xpos, 0x87,
                   NRD16((u16)(0x8df2 +
                               NRD16((u16)(0x8d52 + si * 2)) * 2)));
        xpos = (u16)(xpos + 8);
    }
    for (si = 0; (s16)si < (s16)NRD16(0x695c); si++) {
        FUNC_015E5((u16)(0xc5 + si * 8), 0x99,
                   NRD16((u16)(0x8dec +
                               NRD16((u16)(0x8daa + si * 2)) * 2)));
        FUNC_015E5(xpos, 0x87,
                   NRD16((u16)(0x8dec +
                               NRD16((u16)(0x8d52 + si * 2)) * 2)));
        xpos = (u16)(xpos + 8);
    }

    if (NRD16(0x8eaa) != 0) {
        if (w2 == NRD16(0x8e92))
            FUNC_015E5(0xfd, 0xb7, NRD16(0x5cb0));
        else
            FUNC_015E5(0xfc, 0xb6, NRD16(0x5cb0));
    } else {
        FUNC_015E5(0xfc, 0xb6, NRD16(0x8eac));
        if (w2 == NRD16(0x8e92))
            NWR16(0x8d50, 1);
    }

    /* Flag bytes of the [bp-0x54] array. */
    if ((s16)NRD16(0x695a) > 3) {
        NWR8(FR(0x47), 1); NWR8(FR(0x51), 1); NWR8(FR(0x44), 1);
    }
    if ((s16)NRD16(0x695c) > 3) {
        NWR8(FR(0x46), 1); NWR8(FR(0x51), 1); NWR8(FR(0x44), 1);
    }
    if ((s16)NRD16(0x695e) > 3) {
        NWR8(FR(0x48), 1); NWR8(FR(0x51), 1); NWR8(FR(0x44), 1);
    }
    if ((s16)NRD16(0x6962) > 3) {
        NWR8(FR(0x45), 1); NWR8(FR(0x51), 1); NWR8(FR(0x44), 1);
    }
    if ((s16)NRD16(0x6960) > 3) {
        NWR8(FR(0x4c), 1); NWR8(FR(0x51), 1); NWR8(FR(0x44), 1);
    }

    icons = 0;
    icons2 = 0;
    for (si = 0; si < 5; si++) {
        if ((s16)NRD16((u16)(0x695a + si * 2)) > 0)
            icons++;
        if ((s16)NRD16((u16)(0x695a + si * 2)) > 1)
            icons2++;
    }
    if ((s16)icons > 1)
        NWR8(FR(0x4e), 1);
    if ((s16)icons2 > 2)
        NWR8(FR(0x4a), 1);

    for (si = 0; si < 5; si++) {
        u16 idx = NRD16((u16)(FR(0x18) + si * 2));
        if (NRD8((u16)(p6964 + NRD16((u16)(0x2de8 + idx * 2)))) == 1)
            continue;
        if ((s16)NRD16(0x8e94) >= 2)
            continue;
        NWR8((u16)(FR(0x54) + idx), 0);
    }
    if (NRD8((u16)(p6964 + 9)) != 1 && (s16)NRD16(0x8e94) < 3)
        NWR8(FR(0x4d), 0);
    if ((s16)NRD16(0x695e) > 0 && (s16)NRD16(0x695c) > 0 &&
        (s16)NRD16(0x695a) > 0)
        NWR8(FR(0x43), 1);

    /* 2x6 grid over the 0x2DE8 table and the first 0xC flag bytes. */
    FUNC_00974(0, 0xf, 0);    /* two words pushed */
    for (di = 0; (s16)di < 2; di++)
        for (si = 0; (s16)si < 6; si++) {
            k = (u16)(di * 6 + si);
            if (NRD8((u16)(p6964 + NRD16((u16)(0x2de8 + k * 2)))) == 1 &&
                NRD8((u16)(FR(0x54) + k)) == 1 &&
                (s16)NRD16(0x8e94) >= 0) {
                FUNC_009F9(0, FR(0x2c));
                FUNC_00F9F((u16)(di * 0x27 + 0xac), (u16)(si * 7 + 6),
                           NRD16((u16)(0x1f96 +
                                       NRD16((u16)(0x2de8 + k * 2)) * 2)));
                FUNC_009F9(0, FR(0x2a));
                FUNC_00F9F((u16)(di * 0x27 + 0xab), (u16)(si * 7 + 5),
                           NRD16((u16)(0x1f96 +
                                       NRD16((u16)(0x2de8 + k * 2)) * 2)));
                FUNC_015E5((u16)(di * 0x27 + 0xa5), (u16)(si * 7 + 6),
                           NRD16(0x8e96));
                continue;
            }
            if (NRD8((u16)(p6964 + NRD16((u16)(0x2de8 + k * 2)))) == 1) {
                if (NRD8((u16)(FR(0x54) + k)) == 0) {
                    NWR16(0x8d50, 3);
                    NWR16(0x8d4e, NRD16((u16)(0x2de8 + k * 2)));
                }
                NWR8((u16)(p6964 + NRD16((u16)(0x2de8 + k * 2))), 0);
            }
            if (NRD8((u16)(FR(0x54) + k)) == 1 && (s16)w8 < 6 &&
                (s16)NRD16(0x8e94) > 0) {
                FUNC_009F9(0, FR(0x2c));
                FUNC_00F9F((u16)(di * 0x27 + 0xac), (u16)(si * 7 + 6),
                           NRD16((u16)(0x1f96 +
                                       NRD16((u16)(0x2de8 + k * 2)) * 2)));
                FUNC_009F9(0, FR(0x26));
            } else {
                if (NRD8((u16)(FR(0x54) + k)) == 1)
                    NWR8((u16)(FR(0x54) + k), 0);
                FUNC_009F9(0, FR(0x2c));
                FUNC_00F9F((u16)(di * 0x27 + 0xac), (u16)(si * 7 + 6),
                           NRD16((u16)(0x1f96 +
                                       NRD16((u16)(0x2de8 + k * 2)) * 2)));
                FUNC_009F9(0, FR(0x28));
            }
            FUNC_00F9F((u16)(di * 0x27 + 0xab), (u16)(si * 7 + 5),
                       NRD16((u16)(0x1f96 +
                                   NRD16((u16)(0x2de8 + k * 2)) * 2)));
        }

    /* Second 6-entry column pass: the 0x2E00 table with the flags at
     * [bp-0x48..-0x43]; di is still 2 from the loop above, so the tile
     * index is 0xC + si. */
    for (si = 0; (s16)si < 6; si++) {
        k = (u16)(di * 6 + si);
        if (NRD8((u16)(p6964 + NRD16((u16)(0x2e00 + si * 2)))) == 1 &&
            NRD8((u16)(FR(0x48) + si)) == 1 &&
            (s16)NRD16(0x8e94) >= 0) {
            FUNC_009F9(0, FR(0x2c));
            FUNC_00F9F(0x105, (u16)(si * 7 + 6),
                       NRD16((u16)(0x1f96 +
                                   NRD16((u16)(0x2de8 + k * 2)) * 2)));
            FUNC_009F9(0, FR(0x2a));
            FUNC_00F9F(0x104, (u16)(si * 7 + 5),
                       NRD16((u16)(0x1f96 +
                                   NRD16((u16)(0x2e00 + si * 2)) * 2)));
            FUNC_015E5(0xfe, (u16)(si * 7 + 6), NRD16(0x8e96));
            continue;
        }
        if (NRD8((u16)(p6964 + NRD16((u16)(0x2e00 + si * 2)))) == 1) {
            if (NRD8((u16)(FR(0x48) + si)) == 0) {
                NWR16(0x8d50, 3);
                NWR16(0x8d4e, NRD16((u16)(0x2e00 + si * 2)));
            }
            NWR8((u16)(p6964 + NRD16((u16)(0x2e00 + si * 2))), 0);
        }
        if (NRD8((u16)(FR(0x48) + si)) == 1 && (s16)w8 < 6 &&
            (s16)NRD16(0x8e94) > 0) {
            FUNC_009F9(0, FR(0x2c));
            FUNC_00F9F(0x105, (u16)(si * 7 + 6),
                       NRD16((u16)(0x1f96 +
                                   NRD16((u16)(0x2de8 + k * 2)) * 2)));
            FUNC_009F9(0, FR(0x26));
        } else {
            if (NRD8((u16)(FR(0x48) + si)) == 1)
                NWR8((u16)(FR(0x48) + si), 0);
            FUNC_009F9(0, FR(0x2c));
            FUNC_00F9F(0x105, (u16)(si * 7 + 6),
                       NRD16((u16)(0x1f96 +
                                   NRD16((u16)(0x2de8 + k * 2)) * 2)));
            FUNC_009F9(0, FR(0x28));
        }
        FUNC_00F9F(0x104, (u16)(si * 7 + 5),
                   NRD16((u16)(0x1f96 +
                               NRD16((u16)(0x2e00 + si * 2)) * 2)));
    }

    /* Footer: the remaining budget as text, the two captions and the
     * selected name. */
    FUNC_02612((s16)NRD16(0x8e94), FR(0x42), 0xa);
    FUNC_02F40(FR(0x42), 0x3272);
    if (NRD16(0x8e94) == 0)
        NWR16(0x8eaa, 1);
    else
        NWR16(0x8eaa, 0);
    FUNC_00974(3, 0xf, 0);    /* two words pushed */
    FUNC_009F9(3, FR(0x24));
    FUNC_00D4D(0xde, 0xba, FR(0x42));
    FUNC_009F9(3, FR(0x1e));
    FUNC_00D4D(0xdd, 0xb9, FR(0x42));
    FUNC_00974(4, 0xf, 0);    /* two words pushed */
    FUNC_009F9(4, FR(0x1e));
    FUNC_00D4D(0x4e, 0x78, 0x6901);
    FUNC_00D4D(0x4d, 0x78, 0x6901);
    FUNC_009F9(4, FR(0x24));
    FUNC_00D4D(0x4d, 0x77, 0x6901);
    OVR_015CA();
}
