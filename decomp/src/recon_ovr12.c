/* Overlay function reconstruction - OVR_038FF (0x328df, overlay offset
 * 0x38FF).
 *
 * Prepares a caption string and draws three blocks of grid entries: the
 * 0x8E9C-selected group picks a caption table (0x8A42/0x8A5C/0x8A76/
 * 0x8A90/0x8AAA) and the three counts at 0x2C2E/0x2C42/0x2C56 decide how
 * many entries of each block are drawn in three stacked rows.  Every cell
 * is drawn with FUNC_00B9F after being looked up in the candidate array
 * (a matching entry is consumed and the cell gets the 0x8E96 resource).
 * The row blocks start at y = 0x27, 0x5A, 0x8D; each cell is 7 pixels
 * tall and 0x4A wide.
 *
 * The original frame is 0xC0 bytes; the exact stack layout matters
 * because the 0x1E-byte string buffer at [bp-0xC0] sits directly below
 * the 0x32-byte list block and the 0xA-byte itoa buffer overlaps the
 * three caption words at [bp-0x28]/[bp-0x26]/[bp-0x24].  A synthetic
 * block with the same relative offsets reproduces that behaviour.
 */
#include "mom.h"

void FUNC_00B9F(u16 a, u16 b, u16 c, u16 d);   /* 0xb9f - interior entry */

/* Synthetic stack frame of OVR_038FF (sub sp, 0xC0). */
#define OVR38_STR  0xc200u              /* [bp-0xc0] string buffer        */
#define OVR38_LIST (OVR38_STR + 0x1e)    /* [bp-0xa2] 0x32-byte list block */
#define OVR38_BLK  (OVR38_STR + 0x50)    /* [bp-0x70] 0x28-byte text block */
#define OVR38_ARR  (OVR38_STR + 0x78)    /* [bp-0x48] 10-word candidates   */
#define OVR38_B32  (OVR38_STR + 0x8e)    /* [bp-0x32] 5-byte caption       */
#define OVR38_NUM  (OVR38_STR + 0x94)    /* [bp-0x2c] itoa buffer          */
#define OVR38_W28  (OVR38_STR + 0x98)    /* [bp-0x28] caption word         */
#define OVR38_W26  (OVR38_STR + 0x9a)    /* [bp-0x26] caption word         */
#define OVR38_W24  (OVR38_STR + 0x9c)    /* [bp-0x24] caption word         */
#define OVR38_B22  (OVR38_STR + 0x9e)    /* [bp-0x22] 6-byte block         */
#define OVR38_B1C  (OVR38_STR + 0xa4)    /* [bp-0x1c] 6-byte block         */

void OVR_038FF(void) {
    u16 tbl = 0;        /* [bp-0x12] caption table pointer             */
    u16 sel = 0;        /* [bp-0xc]  selected group                   */
    u8  cap = 0;        /* [bp-0x33] caption colour byte              */
    u16 cnt;            /* [bp-6]    selected group size - 1          */
    u16 row = 0;        /* [bp-8]    row block counter                */
    u16 idx0;           /* [bp-0xa]  cnt - 1                         */
    u16 ybase = 0x27;   /* [bp-0xe]  row base y                       */
    u16 cell;           /* [bp-0x10] cell number                     */
    u16 hit = 0;        /* [bp-0x14] match counter (never read)       */
    u16 found;          /* [bp-0x16] match flag                      */
    u16 i, col, k;

    FUNC_00615(0x2fd2, 0x21d1, OVR38_B1C, 0x21d1, 6);
    FUNC_00615(0x2fd8, 0x21d1, OVR38_B22, 0x21d1, 6);
    NWR16(OVR38_W24, NRD16(0x2fde));
    NWR16(OVR38_W26, NRD16(0x2fe0));
    NWR16(OVR38_W28, NRD16(0x2fe2));
    FUNC_00615(0x2fe4, 0x21d1, OVR38_BLK, 0x21d1, 0x28);
    FUNC_00615(0x300c, 0x21d1, OVR38_LIST, 0x21d1, 0x32);

    if (NRD16(0x8e9c) == 2) { tbl = 0x8a76; cap = 0xc9; sel = 2; }
    if (NRD16(0x8e9c) == 1) { tbl = 0x8a5c; cap = 0xac; sel = 1; }
    if (NRD16(0x8e9c) == 0) { tbl = 0x8a42; cap = 0xd8; sel = 0; }
    if (NRD16(0x8e9c) == 3) { tbl = 0x8a90; cap = 0x0d; sel = 3; }
    if (NRD16(0x8e9c) == 4) { tbl = 0x8aaa; cap = 0x72; sel = 4; }
    for (i = 0; i < 5; i++)
        NWR8((u16)(OVR38_B32 + i), cap);

    FUNC_02F79(OVR38_STR, 0x331a);
    FUNC_02F40(OVR38_STR, (u16)(OVR38_LIST + sel * 0xa));
    FUNC_02F40(OVR38_STR, 0x3322);
    FUNC_009F9(4, OVR38_B32);
    FUNC_0088A(4, 0xf, 0, 0);   /* only two words are pushed */
    FUNC_00D4D(0xf1, 6, OVR38_STR);
    FUNC_015E5(0x18, 0xa,
               NRD16((u16)(0x52c6 + (u16)(s16)(s8)NRD8(0x6900) * 2)));

    cnt = (u16)(NRD16((u16)(0x695a + NRD16(0x8e9c) * 2)) - 1);
    row = 0;
    ybase = 0x27;
    NWR16(0x8e94, 0);
    if ((s16)cnt <= 0)
        return;
    idx0 = (u16)(cnt - 1);

    /* ---- first block: 0x2C2E entries, at most ten ---- */
    if ((s16)NRD16((u16)(0x2c2e + idx0 * 2)) < 0xa)
        NWR16((u16)(tbl + NRD16((u16)(0x2c2e + idx0 * 2)) * 2), 0);
    for (i = 0; i < 0xa; i++) {
        NWR16((u16)(OVR38_ARR + i * 2), NRD16((u16)(tbl + i * 2)));
        if (NRD16((u16)(OVR38_ARR + i * 2)) == 0)
            NWR16((u16)(OVR38_ARR + i * 2), 0xffff);
    }
    if ((s16)NRD16((u16)(0x2c2e + idx0 * 2)) > 0 &&
        (s16)NRD16((u16)(0x2c2e + idx0 * 2)) < 0xa) {
        NWR16(0x8e94, (u16)(NRD16(0x8e94) + NRD16((u16)(0x2c2e + idx0 * 2))));
        FUNC_02F79(OVR38_STR, OVR38_BLK);
        FUNC_02F40(OVR38_STR, 0x332a);
        (void)FUNC_02612((s16)NRD16((u16)(0x2c2e + idx0 * 2)), OVR38_NUM, 0xa);
        FUNC_02F40(OVR38_STR, OVR38_NUM);
        FUNC_009F9(3, OVR38_B32);
        FUNC_0088A(3, 0xf, 0, 0);   /* only two words are pushed */
        FUNC_00F9F(0xa7, NRD16((u16)(OVR38_B1C + row * 2)), OVR38_STR);
        FUNC_015E5(0xa7, NRD16((u16)(OVR38_B22 + row * 2)),
                   NRD16((u16)(0x8e4a + row * 2)));
        hit = 0;
        for (i = 0; i < 2; i++)
            for (col = 0; col < 5; col++) {
                cell = (u16)((u16)(sel * 0x28 + col) + i * 5 + 1);
                FUNC_009F9(0, OVR38_W28);
                FUNC_00B9F((u16)(i * 0x4a + 0xb0),
                           (u16)(ybase + col * 7 + 1),
                           (u16)(NRD16(0x662c) + cell * 0x24),
                           NRD16(0x662e));
                found = 0xffff;
                for (k = 0; (s16)k < (s16)NRD16((u16)(0x2c2e + idx0 * 2)); k++) {
                    if (NRD16((u16)(OVR38_ARR + k * 2)) != cell)
                        continue;
                    hit++;
                    found = 1;
                    NWR16((u16)(OVR38_ARR + k * 2), 0xffff);
                    k = NRD16((u16)(0x2c2e + idx0 * 2));
                }
                if (found != 0xffff) {
                    FUNC_009F9(0, OVR38_W26);
                    FUNC_015E5((u16)(i * 0x4a + 0xa9),
                               (u16)(ybase + col * 7 + 1), NRD16(0x8e96));
                    NWR16(0x8e94, (u16)(NRD16(0x8e94) - 1));
                } else {
                    FUNC_009F9(0, OVR38_W24);
                }
                FUNC_00B9F((u16)(i * 0x4a + 0xaf), (u16)(ybase + col * 7),
                           (u16)(NRD16(0x662c) + cell * 0x24),
                           NRD16(0x662e));
            }
        row++;
    }

    /* ---- second block: 0x2C42 entries, at most two ---- */
    if ((s16)NRD16((u16)(0x2c42 + idx0 * 2)) < 2)
        NWR16((u16)(tbl + (u16)((NRD16((u16)(0x2c42 + idx0 * 2)) + 0xa) * 2)), 0);
    for (i = 0; i < 2; i++) {
        NWR16((u16)(OVR38_ARR + i * 2), NRD16((u16)(tbl + (i + 0xa) * 2)));
        if (NRD16((u16)(OVR38_ARR + i * 2)) == 0)
            NWR16((u16)(OVR38_ARR + i * 2), 0xffff);
    }
    if ((s16)NRD16((u16)(0x2c42 + idx0 * 2)) > 0) {
        NWR16(0x8e94, (u16)(NRD16(0x8e94) + NRD16((u16)(0x2c42 + idx0 * 2))));
        ybase = (u16)(row * 0x33 + 0x27);
        FUNC_02F79(OVR38_STR, (u16)(OVR38_BLK + 0xa));
        FUNC_02F40(OVR38_STR, 0x332a);
        (void)FUNC_02612((s16)NRD16((u16)(0x2c42 + idx0 * 2)), OVR38_NUM, 0xa);
        FUNC_02F40(OVR38_STR, OVR38_NUM);
        FUNC_009F9(3, OVR38_B32);
        FUNC_0088A(3, 0xf, 0, 0);   /* only two words are pushed */
        FUNC_00F9F(0xa7, NRD16((u16)(OVR38_B1C + row * 2)), OVR38_STR);
        FUNC_015E5(0xa7, NRD16((u16)(OVR38_B22 + row * 2)),
                   NRD16((u16)(0x8e4a + row * 2)));
        hit = 0;
        for (i = 0; i < 2; i++)
            for (col = 0; col < 5; col++) {
                cell = (u16)((u16)(sel * 0x28 + col) + i * 5 + 0xb);
                FUNC_009F9(0, OVR38_W28);
                FUNC_00B9F((u16)(i * 0x4a + 0xb0),
                           (u16)(ybase + col * 7 + 1),
                           (u16)(NRD16(0x662c) + cell * 0x24),
                           NRD16(0x662e));
                found = 0xffff;
                for (k = 0; (s16)k < (s16)NRD16((u16)(0x2c42 + idx0 * 2)); k++) {
                    if (NRD16((u16)(OVR38_ARR + k * 2)) != cell)
                        continue;
                    hit++;
                    found = 1;
                    NWR16((u16)(OVR38_ARR + k * 2), 0xffff);
                    k = NRD16((u16)(0x2c42 + idx0 * 2));
                }
                if (found != 0xffff) {
                    FUNC_009F9(0, OVR38_W26);
                    FUNC_015E5((u16)(i * 0x4a + 0xa9),
                               (u16)(ybase + col * 7 + 1), NRD16(0x8e96));
                    NWR16(0x8e94, (u16)(NRD16(0x8e94) - 1));
                } else {
                    FUNC_009F9(0, OVR38_W24);
                }
                FUNC_00B9F((u16)(i * 0x4a + 0xaf), (u16)(ybase + col * 7),
                           (u16)(NRD16(0x662c) + cell * 0x24),
                           NRD16(0x662e));
            }
        row++;
    }

    /* ---- third block: 0x2C56 entries, at most one ---- */
    if ((s16)NRD16((u16)(0x2c56 + idx0 * 2)) < 1)
        NWR16((u16)(tbl + (u16)((NRD16((u16)(0x2c56 + idx0 * 2)) + 0xc) * 2)), 0);
    for (i = 0; i < 1; i++) {
        NWR16((u16)(OVR38_ARR + i * 2), NRD16((u16)(tbl + (i + 0xc) * 2)));
        if (NRD16((u16)(OVR38_ARR + i * 2)) == 0)
            NWR16((u16)(OVR38_ARR + i * 2), 0xffff);
    }
    if ((s16)NRD16((u16)(0x2c56 + idx0 * 2)) > 0) {
        NWR16(0x8e94, (u16)(NRD16(0x8e94) + NRD16((u16)(0x2c56 + idx0 * 2))));
        ybase = (u16)(row * 0x33 + 0x27);
        FUNC_02F79(OVR38_STR, (u16)(OVR38_BLK + 0x14));
        FUNC_02F40(OVR38_STR, 0x332a);
        (void)FUNC_02612((s16)NRD16((u16)(0x2c56 + idx0 * 2)), OVR38_NUM, 0xa);
        FUNC_02F40(OVR38_STR, OVR38_NUM);
        FUNC_009F9(3, OVR38_B32);
        FUNC_0088A(3, 0xf, 0, 0);   /* only two words are pushed */
        FUNC_00F9F(0xa7, NRD16((u16)(OVR38_B1C + row * 2)), OVR38_STR);
        FUNC_015E5(0xa7, NRD16((u16)(OVR38_B22 + row * 2)),
                   NRD16((u16)(0x8e4a + row * 2)));
        hit = 0;
        for (i = 0; i < 2; i++)
            for (col = 0; col < 5; col++) {
                cell = (u16)((u16)(sel * 0x28 + col) + i * 5 + 0x15);
                FUNC_009F9(0, OVR38_W28);
                FUNC_00B9F((u16)(i * 0x4a + 0xb0),
                           (u16)(ybase + col * 7 + 1),
                           (u16)(NRD16(0x662c) + cell * 0x24),
                           NRD16(0x662e));
                found = 0xffff;
                for (k = 0; (s16)k < (s16)NRD16((u16)(0x2c56 + idx0 * 2)); k++) {
                    if (NRD16((u16)(OVR38_ARR + k * 2)) != cell)
                        continue;
                    hit++;
                    found = 1;
                    NWR16((u16)(OVR38_ARR + k * 2), 0xffff);
                    k = NRD16((u16)(0x2c56 + idx0 * 2));
                }
                if (found != 0xffff) {
                    FUNC_009F9(0, OVR38_W26);
                    FUNC_015E5((u16)(i * 0x4a + 0xa9),
                               (u16)(ybase + col * 7 + 1), NRD16(0x8e96));
                    NWR16(0x8e94, (u16)(NRD16(0x8e94) - 1));
                } else {
                    FUNC_009F9(0, OVR38_W24);
                }
                FUNC_00B9F((u16)(i * 0x4a + 0xaf), (u16)(ybase + col * 7),
                           (u16)(NRD16(0x662c) + cell * 0x24),
                           NRD16(0x662e));
            }
        row++;   /* dead store in the original (0x3320b) */
    }
}
