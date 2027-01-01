/* Overlay function reconstructions, ninth batch (see recon_ovr.c for the
 * conventions).  Flat-memory model: near globals through NRD8/NRD16,
 * far pointers from near offset/segment global pairs.
 */
#include "mom.h"

/* Every callee used below (OVR_ALT_00BD4, OVR_0E1FF, OVR_0E66C,
 * OVR_0E6DC, OVR_0E7C6, OVR_0E8FE, OVR_0E949, OVR_0E9DF) is already
 * declared in mom.h. */

/* Far pointer stored in a pair of near globals (offset first, segment
 * second); returns the relative-linear base address. */
static unsigned ovr8_far_base(u16 off) {
    return ((unsigned)NRD16((u16)(off + 2)) << 4) + NRD16(off);
}

/* 0x39393 (OVR_0A3B3) - grow and stamp one random path on map record a6.
 * The start cell is (BD4(0x34)+4, BD4(0x20)+4); it and its nine neighbours
 * must be clear in the occupancy bytes at [0x89CE] and pass the 0xE66C
 * classifier, and the start must pass 0xE8FE/0xE949/0xE6DC/0xE7C6.  Up to
 * 0x1E attempts then extend the path one cell at a time: a direction from
 * the 0x3334/0x333E step tables (retried while it repeats the 0x3348
 * entry, unless BD4(2) > 1) moves from the newest cell, occupied cells and
 * cells flagged by the 0xE8FE/0xE949/0xE6DC/0xE9DF classifiers are
 * rejected, and a 0xE7C6 or neighbouring 0xE66C hit ends the walk.  When at
 * least four cells were collected and the last cell passes the five
 * 0xE1FF neighbour tests, every path cell is stamped as tile 0x3E8 in the
 * word map at [0x89F2] and 1 is returned; otherwise 0. */
u16 OVR_0A3B3(u16 a6) {
    u16 v4, v6;          /* [bp-4] start column, [bp-6] start row */
    u16 count;           /* [bp-2]  number of path cells */
    u16 flag;            /* [bp-0x10] */
    u16 tries;           /* [bp-0x12] */
    u16 dir0;            /* [bp-8]  */
    u16 last;            /* [bp-0xa] */
    u16 cand;            /* [bp-0xe] */
    u16 x, y;            /* [bp-0x14] column, [bp-0x16] row */
    u16 v18;             /* [bp-0x18] written, never read */
    u16 dirs[0x20];      /* [bp-0xd0] written, never read */
    u16 colpos[0x20];    /* [bp-0x58] path columns */
    u16 rowpos[0x20];    /* [bp-0x94] path rows */
    u16 i;

    (void)dirs;   /* only ever written, like the original's stack slot */

    v4 = (u16)(OVR_ALT_00BD4(0x34) + 4);
    v6 = (u16)(OVR_ALT_00BD4(0x20) + 4);
    if (mom_rd8(ovr8_far_base(0x89ce) +
                (u16)(a6 * 0x960 + v6 * 0x3c + v4)) != 0)
        return 0;
    if (OVR_0E66C((u16)(v4 - 1), (u16)(v6 - 1), a6) == 1)
        return 0;
    if (OVR_0E66C((u16)(v4 - 1), v6, a6) == 1)
        return 0;
    if (OVR_0E66C((u16)(v4 - 1), (u16)(v6 + 1), a6) == 1)
        return 0;
    if (OVR_0E66C(v4, (u16)(v6 - 1), a6) == 1)
        return 0;
    if (OVR_0E66C(v4, v6, a6) == 1)
        return 0;
    if (OVR_0E66C(v4, (u16)(v6 + 1), a6) == 1)
        return 0;
    if (OVR_0E66C((u16)(v4 + 1), (u16)(v6 - 1), a6) == 1)
        return 0;
    if (OVR_0E66C((u16)(v4 + 1), v6, a6) == 1)
        return 0;
    if (OVR_0E66C((u16)(v4 + 1), (u16)(v6 + 1), a6) == 1)
        return 0;
    if (OVR_0E8FE(v4, v6, a6) == 1)
        return 0;
    if (OVR_0E949(v4, v6, a6) == 1)
        return 0;
    if (OVR_0E6DC(v4, v6, a6) == 1)
        return 0;
    if (OVR_0E7C6(v4, v6, a6) == 1)
        return 0;

    /* The 0x5A/0x96 arrays sit one word below the 0x58/0x94 ones, so a read
     * at index n is the 0x58/0x94 entry at index n-1 (n is always >= 1). */
    colpos[0] = v4;
    rowpos[0] = v6;
    count = 1;
    flag = 0;
    tries = 0;
    dir0 = (u16)(OVR_ALT_00BD4(4) - 1);
    last = 0xffff;
    dirs[count] = dir0;
    for (;;) {
        u16 v1a, v1c;
        if (flag != 0) {
            if ((s16)count < 4)
                return 0;
            v1a = colpos[count - 1];
            v1c = rowpos[count - 1];
            if (OVR_0E1FF(v1a, (u16)(v1c - 1), a6) == 1)
                return 0;
            if (OVR_0E1FF((u16)(v1a - 1), v1c, a6) == 1)
                return 0;
            if (OVR_0E1FF(v1a, v1c, a6) == 1)
                return 0;
            if (OVR_0E1FF((u16)(v1a + 1), v1c, a6) == 1)
                return 0;
            if (OVR_0E1FF(v1a, (u16)(v1c + 1), a6) == 1)
                return 0;
            for (i = 0; (s16)i < (s16)count; i++)
                mom_wr16(ovr8_far_base(0x89f2) +
                         (u16)(a6 * 0x12c0 + rowpos[i] * 0x78 +
                               colpos[i] * 2), 0x3e8);
            return 1;
        }

        /* Pick the next direction. */
        if ((s16)OVR_ALT_00BD4(2) > 1 || (s16)last == -1) {
            cand = dir0;
        } else {
            do {
                cand = (u16)(OVR_ALT_00BD4(4) - 1);
            } while (NRD16((u16)(0x3348 + dir0 * 2)) == cand);
        }
        dirs[count] = cand;
        last = cand;
        x = (u16)(colpos[count - 1] + NRD16((u16)(0x3334 + cand * 2)));
        y = (u16)(rowpos[count - 1] + NRD16((u16)(0x333e + cand * 2)));
        v18 = cand;
        (void)v18;
        tries++;
        if ((s16)tries > 0x1e)
            return 0;
        if (mom_rd8(ovr8_far_base(0x89ce) +
                    (u16)(a6 * 0x960 + y * 0x3c + x)) != 0)
            continue;
        if (OVR_0E8FE(x, y, a6) == 1)
            continue;
        if (OVR_0E949(x, y, a6) == 1)
            continue;
        if (OVR_0E6DC(x, y, a6) == 1)
            continue;
        if (OVR_0E9DF(x, y, a6) == 1)
            continue;
        if (OVR_0E7C6(x, y, a6) == 1)
            flag = 1;
        colpos[count] = x;
        rowpos[count] = y;
        count++;
        if (OVR_0E66C(x, (u16)(y - 1), a6) == 1)
            flag = 1;
        if (OVR_0E66C((u16)(x - 1), y, a6) == 1)
            flag = 1;
        if (OVR_0E66C(x, y, a6) == 1)
            flag = 1;
        if (OVR_0E66C((u16)(x + 1), y, a6) == 1)
            flag = 1;
        if (OVR_0E66C(x, (u16)(y + 1), a6) == 1)
            flag = 1;
        if ((s16)count > 0x1c)
            return 0;
        last = cand;
    }
}
