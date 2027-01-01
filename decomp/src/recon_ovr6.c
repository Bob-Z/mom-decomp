/* Overlay function reconstruction (see recon_ovr.c and recon_ovr2.c for the
 * conventions).  Same flat-memory model: the map array is the far pointer
 * pair at DS:0x89F2, the tile table is a near buffer filled from the 0x34AF
 * resource. */
#include "mom.h"

static unsigned ovr6_far_base(u16 off) {
    return ((unsigned)NRD16((u16)(off + 2)) << 4) + NRD16(off);
}

/* Word tile of the map at [0x89f2] (layer, row, column).  The 16-bit
 * address arithmetic wraps exactly like the original's BX. */
static u16 ovr6_tile(u16 layer, u16 row, u16 col) {
    return mom_rd16(ovr6_far_base(0x89f2) +
                    (u16)(layer * 0x12c0 + row * 0x78 + col * 2));
}

static void ovr6_set_tile(u16 layer, u16 row, u16 col, u16 v) {
    mom_wr16(ovr6_far_base(0x89f2) +
             (u16)(layer * 0x12c0 + row * 0x78 + col * 2), v);
}

/* Pass 1 mask: neighbours in [0xA2,0xAB].  Column -1/+1 wrap around the
 * 0x3C-wide row first; the original's `cmp di,0x28` tests are kept as-is
 * (they are always true inside the 0x28-row loop). */
static u16 ovr6_mask1(u16 layer, u16 row, u16 col) {
    u16 m = 0, c, t;
    c = (u16)(col - 1);
    if ((s16)c < 0)
        c = (u16)(c + 0x3c);
    t = ovr6_tile(layer, (u16)(row - 1), c);
    if (t >= 0xa2 && t <= 0xab && (s16)(u16)(row - 1) >= 0)
        m = (u16)(m | 1);
    t = ovr6_tile(layer, (u16)(row - 1), col);
    if (t >= 0xa2 && t <= 0xab && (s16)(u16)(row - 1) >= 0)
        m = (u16)(m | 2);
    c = (u16)(col + 1);
    if ((s16)c >= 0x3c)
        c = (u16)(c - 0x3c);
    t = ovr6_tile(layer, (u16)(row - 1), c);
    if (t >= 0xa2 && t <= 0xab && (s16)(u16)(row - 1) >= 0)
        m = (u16)(m | 4);
    c = (u16)(col + 1);
    if ((s16)c >= 0x3c)
        c = (u16)(c - 0x3c);
    t = ovr6_tile(layer, row, c);
    if (t >= 0xa2 && t <= 0xab)
        m = (u16)(m | 8);
    c = (u16)(col + 1);
    if ((s16)c >= 0x3c)
        c = (u16)(c - 0x3c);
    t = ovr6_tile(layer, (u16)(row + 1), c);
    if (t >= 0xa2 && t <= 0xab && (s16)row < 0x28)
        m = (u16)(m | 0x10);
    t = ovr6_tile(layer, (u16)(row + 1), col);
    if (t >= 0xa2 && t <= 0xab && (s16)row < 0x28)
        m = (u16)(m | 0x20);
    c = (u16)(col - 1);
    if ((s16)c < 0)
        c = (u16)(c + 0x3c);
    t = ovr6_tile(layer, (u16)(row + 1), c);
    if (t >= 0xa2 && t <= 0xab && (s16)row < 0x28)
        m = (u16)(m | 0x40);
    t = ovr6_tile(layer, row, c);
    if (t >= 0xa2 && t <= 0xab)
        m = (u16)(m | 0x80);
    return m;
}

/* Pass 2 mask: neighbours that are 0xA4 or in [0x103,0x112].  Columns are
 * NOT wrapped here; a column of -1 or 0x3C reads with the 16-bit address
 * wrap of the original, and the range check happens after the read. */
static u16 ovr6_mask2(u16 layer, u16 row, u16 col) {
    u16 m = 0, t;
    t = ovr6_tile(layer, (u16)(row - 1), (u16)(col - 1));
    if ((t == 0xa4 || (t >= 0x103 && t <= 0x112)) &&
        (s16)(u16)(col - 1) >= 0 && (s16)(u16)(row - 1) >= 0)
        m = (u16)(m | 1);
    t = ovr6_tile(layer, (u16)(row - 1), col);
    if ((t == 0xa4 || (t >= 0x103 && t <= 0x112)) && (s16)(u16)(row - 1) >= 0)
        m = (u16)(m | 2);
    t = ovr6_tile(layer, (u16)(row - 1), (u16)(col + 1));
    if ((t == 0xa4 || (t >= 0x103 && t <= 0x112)) &&
        (s16)(u16)(col + 1) < 0x3c && (s16)(u16)(row - 1) >= 0)
        m = (u16)(m | 4);
    t = ovr6_tile(layer, row, (u16)(col + 1));
    if ((t == 0xa4 || (t >= 0x103 && t <= 0x112)) &&
        (s16)(u16)(col + 1) < 0x3c)
        m = (u16)(m | 8);
    t = ovr6_tile(layer, (u16)(row + 1), (u16)(col + 1));
    if ((t == 0xa4 || (t >= 0x103 && t <= 0x112)) &&
        (s16)(u16)(col + 1) < 0x3c && (s16)row < 0x28)
        m = (u16)(m | 0x10);
    t = ovr6_tile(layer, (u16)(row + 1), col);
    if ((t == 0xa4 || (t >= 0x103 && t <= 0x112)) && (s16)row < 0x28)
        m = (u16)(m | 0x20);
    t = ovr6_tile(layer, (u16)(row + 1), (u16)(col - 1));
    if ((t == 0xa4 || (t >= 0x103 && t <= 0x112)) &&
        (s16)(u16)(col - 1) >= 0 && (s16)row < 0x28)
        m = (u16)(m | 0x40);
    t = ovr6_tile(layer, row, (u16)(col - 1));
    if ((t == 0xa4 || (t >= 0x103 && t <= 0x112)) &&
        (s16)(u16)(col - 1) >= 0)
        m = (u16)(m | 0x80);
    return m;
}

/* Pass 3 mask: neighbours that are neither 0xA7 nor in [0x25A,0x2FA]
 * (the test is inverted relative to the other passes, exactly as in the
 * original).  Columns wrap around the 0x3C-wide row again. */
static u16 ovr6_mask3(u16 layer, u16 row, u16 col) {
    u16 m = 0, c, t;
    c = (u16)(col - 1);
    if ((s16)c < 0)
        c = (u16)(c + 0x3c);
    t = ovr6_tile(layer, (u16)(row - 1), c);
    if (!(t == 0xa7 || (t >= 0x25a && t <= 0x2fa)) &&
        (s16)(u16)(row - 1) >= 0)
        m = (u16)(m | 1);
    t = ovr6_tile(layer, (u16)(row - 1), col);
    if (!(t == 0xa7 || (t >= 0x25a && t <= 0x2fa)) &&
        (s16)(u16)(row - 1) >= 0)
        m = (u16)(m | 2);
    c = (u16)(col + 1);
    if ((s16)c >= 0x3c)
        c = (u16)(c - 0x3c);
    t = ovr6_tile(layer, (u16)(row - 1), c);
    if (!(t == 0xa7 || (t >= 0x25a && t <= 0x2fa)) &&
        (s16)(u16)(row - 1) >= 0)
        m = (u16)(m | 4);
    c = (u16)(col + 1);
    if ((s16)c >= 0x3c)
        c = (u16)(c - 0x3c);
    t = ovr6_tile(layer, row, c);
    if (!(t == 0xa7 || (t >= 0x25a && t <= 0x2fa)) &&
        (s16)(u16)(col + 1) < 0x3c)
        m = (u16)(m | 8);
    c = (u16)(col + 1);
    if ((s16)c >= 0x3c)
        c = (u16)(c - 0x3c);
    t = ovr6_tile(layer, (u16)(row + 1), c);
    if (!(t == 0xa7 || (t >= 0x25a && t <= 0x2fa)) && (s16)row < 0x28)
        m = (u16)(m | 0x10);
    t = ovr6_tile(layer, (u16)(row + 1), col);
    if (!(t == 0xa7 || (t >= 0x25a && t <= 0x2fa)) && (s16)row < 0x28)
        m = (u16)(m | 0x20);
    c = (u16)(col - 1);
    if ((s16)c < 0)
        c = (u16)(c + 0x3c);
    t = ovr6_tile(layer, (u16)(row + 1), c);
    if (!(t == 0xa7 || (t >= 0x25a && t <= 0x2fa)) && (s16)row < 0x28)
        m = (u16)(m | 0x40);
    t = ovr6_tile(layer, row, c);
    if (!(t == 0xa7 || (t >= 0x25a && t <= 0x2fa)))
        m = (u16)(m | 0x80);
    return m;
}

/* Pass 4 mask: neighbours that are 0xAB or in [0x113,0x123].  Columns are
 * not wrapped; the range check follows the read as in pass 2. */
static u16 ovr6_mask4(u16 layer, u16 row, u16 col) {
    u16 m = 0, t;
    t = ovr6_tile(layer, (u16)(row - 1), (u16)(col - 1));
    if ((t == 0xab || (t >= 0x113 && t <= 0x123)) &&
        (s16)(u16)(col - 1) >= 0 && (s16)(u16)(row - 1) >= 0)
        m = (u16)(m | 1);
    t = ovr6_tile(layer, (u16)(row - 1), col);
    if ((t == 0xab || (t >= 0x113 && t <= 0x123)) && (s16)(u16)(row - 1) >= 0)
        m = (u16)(m | 2);
    t = ovr6_tile(layer, (u16)(row - 1), (u16)(col + 1));
    if ((t == 0xab || (t >= 0x113 && t <= 0x123)) &&
        (s16)(u16)(col + 1) < 0x3c && (s16)(u16)(row - 1) >= 0)
        m = (u16)(m | 4);
    t = ovr6_tile(layer, row, (u16)(col + 1));
    if ((t == 0xab || (t >= 0x113 && t <= 0x123)) &&
        (s16)(u16)(col + 1) < 0x3c)
        m = (u16)(m | 8);
    t = ovr6_tile(layer, (u16)(row + 1), (u16)(col + 1));
    if ((t == 0xab || (t >= 0x113 && t <= 0x123)) &&
        (s16)(u16)(col + 1) < 0x3c && (s16)row < 0x28)
        m = (u16)(m | 0x10);
    t = ovr6_tile(layer, (u16)(row + 1), col);
    if ((t == 0xab || (t >= 0x113 && t <= 0x123)) && (s16)row < 0x28)
        m = (u16)(m | 0x20);
    t = ovr6_tile(layer, (u16)(row + 1), (u16)(col - 1));
    if ((t == 0xab || (t >= 0x113 && t <= 0x123)) &&
        (s16)(u16)(col - 1) >= 0 && (s16)row < 0x28)
        m = (u16)(m | 0x40);
    t = ovr6_tile(layer, row, (u16)(col - 1));
    if ((t == 0xab || (t >= 0x113 && t <= 0x123)) &&
        (s16)(u16)(col - 1) >= 0)
        m = (u16)(m | 0x80);
    return m;
}

/* 0x37d6f (OVR_08D8F) - relink the map tiles of both layers in four passes.
 * A 0xA00-byte table is filled from the 0x34AF resource first.  Every pass
 * walks the 0x28 x 0x3C grid and, for cells whose tile matches the pass
 * selector, builds an 8-neighbour bitmask (E=1, S=2, W=4, N=8, ...) and
 * overwrites the tile with a table entry when the mask is positive:
 *   1) tile 0        -> table[mask]
 *   2) tile 0xA4     -> table[0x100 + mask]
 *   3) tile 0xA7     -> table[mask] + 0x258
 *   4) tile 0xAB     -> table[0x100 + mask] + 0x10
 */
void OVR_08D8F(void) {
    u16 buf = FUNC_0042E(0xa00);
    u16 layer, row, col, m;

    OVR_ALT_009FB(0x34af, 0, buf, 0, 5, 0x200);

    for (layer = 0; (s16)layer < 2; layer++)
        for (row = 0; (s16)row < 0x28; row++)
            for (col = 0; (s16)col < 0x3c; col++) {
                if (ovr6_tile(layer, row, col) != 0)
                    continue;
                m = ovr6_mask1(layer, row, col);
                if ((s16)m > 0)
                    ovr6_set_tile(layer, row, col, NRD16((u16)(buf + m * 2)));
            }

    for (layer = 0; (s16)layer < 2; layer++)
        for (row = 0; (s16)row < 0x28; row++)
            for (col = 0; (s16)col < 0x3c; col++) {
                if (ovr6_tile(layer, row, col) != 0xa4)
                    continue;
                m = ovr6_mask2(layer, row, col);
                if ((s16)m > 0)
                    ovr6_set_tile(layer, row, col,
                                  NRD16((u16)(buf + 0x200 + m * 2)));
            }

    for (layer = 0; (s16)layer < 2; layer++)
        for (row = 0; (s16)row < 0x28; row++)
            for (col = 0; (s16)col < 0x3c; col++) {
                if (ovr6_tile(layer, row, col) != 0xa7)
                    continue;
                m = ovr6_mask3(layer, row, col);
                if ((s16)m > 0)
                    ovr6_set_tile(layer, row, col,
                                  (u16)(NRD16((u16)(buf + m * 2)) + 0x258));
            }

    for (layer = 0; (s16)layer < 2; layer++)
        for (row = 0; (s16)row < 0x28; row++)
            for (col = 0; (s16)col < 0x3c; col++) {
                if (ovr6_tile(layer, row, col) != 0xab)
                    continue;
                m = ovr6_mask4(layer, row, col);
                if ((s16)m > 0)
                    ovr6_set_tile(layer, row, col,
                                  (u16)(NRD16((u16)(buf + 0x200 + m * 2)) + 0x10));
            }
}
