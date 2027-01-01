/* Overlay function reconstruction (see recon_ovr.c for the conventions).
 *
 * OVR_0A85F (0x3983f, overlay CS base 0x33cb0) - terrain-variant fixup pass
 * over one map record.  For every cell the tile word is read from the map at
 * [0x89f2]; when OVR_0E7C6 classifies it as a special (coastal) tile the
 * 0x3E8 marker is substituted and a variant is picked from the table at
 * 0x3384 with a neighbourhood mask (1 up, 2 right, 4 down, 8 left) and
 * OVR_ALT_00BD4(4).  The mask is then rebuilt from OVR_0E7C6 alone and a
 * large tile-id switch rewrites the cell - and in several cases an adjacent
 * cell as well - with the matching variant.  Some blocks step the map cursor
 * back afterwards, exactly as the original does.
 */
#include "mom.h"

/* Far pointer stored in a pair of near globals (offset first, segment
 * second); returns the relative-linear base address. */
static unsigned ovr19_base(u16 off) {
    return ((unsigned)NRD16((u16)(off + 2)) << 4) + NRD16(off);
}

/* Word tile of the map at [0x89f2] (record, row, column). */
static u16 ovr19_tile(u16 rec, u16 row, u16 col) {
    return mom_rd16(ovr19_base(0x89f2) +
                    (u16)(rec * 0x12c0 + row * 0x78 + col * 2));
}

static void ovr19_set(u16 rec, u16 row, u16 col, u16 v) {
    mom_wr16(ovr19_base(0x89f2) +
             (u16)(rec * 0x12c0 + row * 0x78 + col * 2), v);
}

void OVR_0A85F(u16 a6) {
    u16 si, di;
    u16 tile;   /* [bp-4] */
    u16 mask;   /* [bp-2] */

    for (di = 0; (s16)di < 0x28; di++) {
        for (si = 0; (s16)si < 0x3c; si++) {
            tile = ovr19_tile(a6, di, si);
            if (OVR_0E7C6(si, di, a6) == 1)
                tile = 0x3e8;
            if (tile == 0x3e8) {
                mask = 0;
                if (OVR_0E66C(si, (u16)(di - 1), a6) == 1 ||
                    OVR_0E7C6(si, (u16)(di - 1), a6) == 1)
                    mask = (u16)(mask + 1);
                if (OVR_0E66C((u16)(si + 1), di, a6) == 1 ||
                    OVR_0E7C6((u16)(si + 1), di, a6) == 1)
                    mask = (u16)(mask + 2);
                if (OVR_0E66C(si, (u16)(di + 1), a6) == 1 ||
                    OVR_0E7C6(si, (u16)(di + 1), a6) == 1)
                    mask = (u16)(mask + 4);
                if (OVR_0E66C((u16)(si - 1), di, a6) == 1 ||
                    OVR_0E7C6((u16)(si - 1), di, a6) == 1)
                    mask = (u16)(mask + 8);
                ovr19_set(a6, di, si,
                          NRD16((u16)(0x3384 + mask * 8 +
                                      OVR_ALT_00BD4(4) * 2)));
            }
            mask = 0;
            if (OVR_0E7C6(si, (u16)(di - 1), a6) == 1)
                mask = (u16)(mask + 1);
            if (OVR_0E7C6((u16)(si + 1), di, a6) == 1)
                mask = (u16)(mask + 2);
            if (OVR_0E7C6(si, (u16)(di + 1), a6) == 1)
                mask = (u16)(mask + 4);
            if (OVR_0E7C6((u16)(si - 1), di, a6) == 1)
                mask = (u16)(mask + 8);

            if (tile == 0x12) {
                /* jump table at CS:0x73A2, indexed by the mask */
                switch (mask) {
                case 0:
                    ovr19_set(a6, di, si, 0x134);
                    break;
                case 1:
                    ovr19_set(a6, di, si, 0xc6);
                    break;
                case 2:
                    ovr19_set(a6, di, si, 0xc7);
                    break;
                case 3:
                    ovr19_set(a6, di, si, 0xc6);
                    ovr19_set(a6, di, (u16)(si + 1), 0xa2);
                    si = (u16)(si - 1);
                    di = (u16)(di - 1);
                    break;
                case 4:
                    ovr19_set(a6, di, si, 0xc8);
                    break;
                case 5:
                    ovr19_set(a6, di, si, 0xc6);
                    ovr19_set(a6, (u16)(di + 1), si, 0xa2);
                    si = (u16)(si - 1);
                    di = (u16)(di - 1);
                    break;
                case 6:
                    ovr19_set(a6, di, si, 0xc8);
                    ovr19_set(a6, di, (u16)(si + 1), 0xa2);
                    si = (u16)(si - 1);
                    di = (u16)(di - 1);
                    break;
                case 7:
                    ovr19_set(a6, di, si, 0xc6);
                    ovr19_set(a6, (u16)(di + 1), si, 0xa2);
                    ovr19_set(a6, di, (u16)(si + 1), 0xa2);
                    si = (u16)(si - 1);
                    di = (u16)(di - 1);
                    break;
                case 8:
                    ovr19_set(a6, di, si, 0xc5);
                    break;
                case 9:
                    ovr19_set(a6, di, si, 0xc6);
                    ovr19_set(a6, di, (u16)(si - 1), 0xa2);
                    si = (u16)(si - 2);
                    di = (u16)(di - 1);
                    break;
                case 0xa:
                    ovr19_set(a6, di, si, 0xc5);
                    ovr19_set(a6, di, (u16)(si + 1), 0xa2);
                    si = (u16)(si - 1);
                    di = (u16)(di - 1);
                    break;
                case 0xb:
                    ovr19_set(a6, di, si, 0xc6);
                    ovr19_set(a6, di, (u16)(si + 1), 0xa2);
                    ovr19_set(a6, di, (u16)(si - 1), 0xa2);
                    si = (u16)(si - 2);
                    di = (u16)(di - 1);
                    break;
                case 0xc:
                    ovr19_set(a6, di, si, 0xc5);
                    ovr19_set(a6, (u16)(di + 1), si, 0xa2);
                    si = (u16)(si - 2);
                    di = (u16)(di - 1);
                    break;
                case 0xd:
                    ovr19_set(a6, di, si, 0xc6);
                    ovr19_set(a6, di, (u16)(si - 1), 0xa2);
                    ovr19_set(a6, (u16)(di + 1), si, 0xa2);
                    si = (u16)(si - 2);
                    di = (u16)(di - 1);
                    break;
                case 0xe:
                    ovr19_set(a6, di, si, 0xc5);
                    ovr19_set(a6, di, (u16)(si - 1), 0xa2);
                    ovr19_set(a6, (u16)(di + 1), si, 0xa2);
                    si = (u16)(si - 2);
                    di = (u16)(di - 1);
                    break;
                case 0xf:
                    ovr19_set(a6, di, si, 0xc6);
                    ovr19_set(a6, di, (u16)(si - 1), 0xa2);
                    ovr19_set(a6, (u16)(di + 1), si, 0xa2);
                    ovr19_set(a6, di, (u16)(si + 1), 0xa2);
                    si = (u16)(si - 2);
                    di = (u16)(di - 1);
                    break;
                }
            } else if ((s16)tile < 0x1f) {
                /* jump table at CS:0x736A, indexed by tile - 3 */
                switch ((u16)(tile - 3)) {
                case 0:  if (mask == 4) ovr19_set(a6, di, si, 0xda); break;
                case 1:  if (mask == 4) ovr19_set(a6, di, si, 0xd9); break;
                case 2:  if (mask == 4) ovr19_set(a6, di, si, 0xdb); break;
                case 7:  if (mask == 2) ovr19_set(a6, di, si, 0xe7); break;
                case 8:  if (mask == 4) ovr19_set(a6, di, si, 0xdc); break;
                case 9:  if (mask == 8) ovr19_set(a6, di, si, 0xde); break;
                case 0xd: if (mask == 2) ovr19_set(a6, di, si, 0xe5); break;
                case 0xe: if (mask == 2) ovr19_set(a6, di, si, 0xe8); break;
                case 0x10: if (mask == 8) ovr19_set(a6, di, si, 0xe0); break;
                case 0x11: if (mask == 8) ovr19_set(a6, di, si, 0xdd); break;
                case 0x12: if (mask == 2) ovr19_set(a6, di, si, 0xe6); break;
                case 0x13: if (mask == 1) ovr19_set(a6, di, si, 0xe4); break;
                case 0x14: if (mask == 8) ovr19_set(a6, di, si, 0xdf); break;
                case 0x19: if (mask == 1) ovr19_set(a6, di, si, 0xe3); break;
                case 0x1a: if (mask == 1) ovr19_set(a6, di, si, 0xe1); break;
                case 0x1b: if (mask == 1) ovr19_set(a6, di, si, 0xe2); break;
                }
            } else if ((s16)tile <= 0x32) {
                /* jump table at CS:0x734A, indexed by tile - 0x22 */
                switch ((u16)(tile - 0x22)) {
                case 0:
                    if (mask == 1) ovr19_set(a6, di, si, 0x1e9);
                    if (mask == 8) ovr19_set(a6, di, si, 0x1d9);
                    if (mask == 9) ovr19_set(a6, di, si, 0xc9);
                    break;
                case 1:
                    if (mask == 1) ovr19_set(a6, di, si, 0x1ea);
                    if (mask == 8) ovr19_set(a6, di, si, 0x1da);
                    if (mask == 9) ovr19_set(a6, di, si, 0xca);
                    break;
                case 2:
                    if (mask == 1) ovr19_set(a6, di, si, 0x1eb);
                    if (mask == 8) ovr19_set(a6, di, si, 0x1db);
                    if (mask == 9) ovr19_set(a6, di, si, 0xcb);
                    break;
                case 3:
                    if (mask == 1) ovr19_set(a6, di, si, 0x1ec);
                    if (mask == 8) ovr19_set(a6, di, si, 0x1dc);
                    if (mask == 9) ovr19_set(a6, di, si, 0xcc);
                    break;
                case 4:
                    if (mask == 2) ovr19_set(a6, di, si, 0x1ed);
                    if (mask == 4) ovr19_set(a6, di, si, 0x1dd);
                    if (mask == 6) ovr19_set(a6, di, si, 0xcd);
                    break;
                case 5:
                    if (mask == 2) ovr19_set(a6, di, si, 0x1ee);
                    if (mask == 4) ovr19_set(a6, di, si, 0x1de);
                    if (mask == 6) ovr19_set(a6, di, si, 0xce);
                    break;
                case 6:
                    if (mask == 2) ovr19_set(a6, di, si, 0x1ef);
                    if (mask == 4) ovr19_set(a6, di, si, 0x1df);
                    if (mask == 6) ovr19_set(a6, di, si, 0xcf);
                    break;
                case 7:
                    if (mask == 2) ovr19_set(a6, di, si, 0x1f0);
                    if (mask == 4) ovr19_set(a6, di, si, 0x1e0);
                    if (mask == 6) ovr19_set(a6, di, si, 0xd0);
                    break;
                case 8:
                    if (mask == 1) ovr19_set(a6, di, si, 0x1e1);
                    if (mask == 2) ovr19_set(a6, di, si, 0x1f1);
                    if (mask == 3) ovr19_set(a6, di, si, 0xd1);
                    break;
                case 9:
                    if (mask == 1) ovr19_set(a6, di, si, 0x1e2);
                    if (mask == 2) ovr19_set(a6, di, si, 0x1f2);
                    if (mask == 3) ovr19_set(a6, di, si, 0xd2);
                    break;
                case 0xa:
                    if (mask == 1) ovr19_set(a6, di, si, 0x1e3);
                    if (mask == 2) ovr19_set(a6, di, si, 0x1f3);
                    if (mask == 3) ovr19_set(a6, di, si, 0xd3);
                    break;
                case 0xb:
                    if (mask == 1) ovr19_set(a6, di, si, 0x1e4);
                    if (mask == 2) ovr19_set(a6, di, si, 0x1f4);
                    if (mask == 3) ovr19_set(a6, di, si, 0xd4);
                    break;
                case 0xc:
                    if (mask == 4) ovr19_set(a6, di, si, 0x1e5);
                    if (mask == 8) ovr19_set(a6, di, si, 0x1f5);
                    if (mask == 0xc) ovr19_set(a6, di, si, 0xd5);
                    break;
                case 0xd:
                    if (mask == 4) ovr19_set(a6, di, si, 0x1e6);
                    if (mask == 8) ovr19_set(a6, di, si, 0x1f6);
                    if (mask == 0xc) ovr19_set(a6, di, si, 0xd6);
                    break;
                case 0xe:
                    if (mask == 4) ovr19_set(a6, di, si, 0x1e7);
                    if (mask == 8) ovr19_set(a6, di, si, 0x1f7);
                    if (mask == 0xc) ovr19_set(a6, di, si, 0xd7);
                    break;
                case 0xf:
                    if (mask == 4) ovr19_set(a6, di, si, 0x1e8);
                    if (mask == 8) ovr19_set(a6, di, si, 0x1f8);
                    if (mask == 0xc) ovr19_set(a6, di, si, 0xd8);
                    break;
                }
            } else if ((s16)tile <= 0x41) {
                if (mask == 1)
                    ovr19_set(a6, di, si, (u16)(tile + 0x1e7));
                if (mask == 4)
                    ovr19_set(a6, di, si, (u16)(tile + 0x1f7));
                if (mask == 5) {
                    ovr19_set(a6, di, si, (u16)(tile + 0x1e7));
                    ovr19_set(a6, (u16)(di + 1), si, 0xa2);
                    si = (u16)(si - 1);
                    di = (u16)(di - 1);
                }
            } else if ((s16)tile <= 0x51) {
                if (mask == 2)
                    ovr19_set(a6, di, si, (u16)(tile + 0x207));
                if (mask == 8)
                    ovr19_set(a6, di, si, (u16)(tile + 0x1f7));
                if (mask == 0xa) {
                    ovr19_set(a6, di, si, (u16)(tile + 0x1f7));
                    ovr19_set(a6, di, (u16)(si + 1), 0xa2);
                    si = (u16)(si - 1);
                    di = (u16)(di - 1);
                }
            }

            if (tile == 0x52 || tile == 0x56 || tile == 0x5a || tile == 0x5e) {
                /* jump table at CS:0x7330, indexed by mask - 2 */
                switch ((u16)(mask - 2)) {
                case 0:
                    ovr19_set(a6, di, si, (u16)(tile + 0x1b7));
                    break;
                case 2:
                    ovr19_set(a6, di, si, (u16)(tile + 0x172));
                    break;
                case 4:
                    ovr19_set(a6, di, si, (u16)(tile + 0x172));
                    ovr19_set(a6, di, (u16)(si + 1), 0xa2);
                    si = (u16)(si - 1);
                    di = (u16)(di - 1);
                    break;
                case 6:
                    ovr19_set(a6, di, si, (u16)(tile + 0x1a7));
                    break;
                case 8:
                    ovr19_set(a6, di, si, (u16)(tile + 0x1a7));
                    ovr19_set(a6, di, (u16)(si + 1), 0xa2);
                    si = (u16)(si - 1);
                    di = (u16)(di - 1);
                    break;
                case 0xa:
                    ovr19_set(a6, di, si, (u16)(tile + 0x1a7));
                    ovr19_set(a6, (u16)(di + 1), si, 0xa2);
                    si = (u16)(si - 1);
                    di = (u16)(di - 1);
                    break;
                case 0xc:
                    ovr19_set(a6, di, si, (u16)(tile + 0x172));
                    ovr19_set(a6, di, (u16)(si + 1), 0xa2);
                    ovr19_set(a6, (u16)(di + 1), si, 0xa2);
                    si = (u16)(si - 1);
                    di = (u16)(di - 1);
                    break;
                }
            }
            if (tile == 0x53 || tile == 0x57 || tile == 0x5b || tile == 0x5f) {
                /* jump table at CS:0x7316, indexed by mask - 1 */
                switch ((u16)(mask - 1)) {
                case 0:
                    ovr19_set(a6, di, si, (u16)(tile + 0x1a7));
                    break;
                case 3:
                    ovr19_set(a6, di, si, (u16)(tile + 0x1b7));
                    break;
                case 4:
                    ovr19_set(a6, di, si, (u16)(tile + 0x1a7));
                    ovr19_set(a6, (u16)(di + 1), si, 0xa2);
                    si = (u16)(si - 1);
                    di = (u16)(di - 1);
                    break;
                case 7:
                    ovr19_set(a6, di, si, (u16)(tile + 0x172));
                    break;
                case 8:
                    ovr19_set(a6, di, si, (u16)(tile + 0x1a7));
                    ovr19_set(a6, di, (u16)(si - 1), 0xa2);
                    si = (u16)(si - 2);
                    di = (u16)(di - 1);
                    break;
                case 0xb:
                    ovr19_set(a6, di, si, (u16)(tile + 0x172));
                    ovr19_set(a6, (u16)(di + 1), si, 0xa2);
                    si = (u16)(si - 1);
                    di = (u16)(di - 1);
                    break;
                case 0xc:
                    ovr19_set(a6, di, si, (u16)(tile + 0x1a7));
                    ovr19_set(a6, di, (u16)(si - 1), 0xa2);
                    ovr19_set(a6, (u16)(di + 1), si, 0xa2);
                    si = (u16)(si - 2);
                    di = (u16)(di - 1);
                    break;
                }
            }
            if (tile == 0x54 || tile == 0x58 || tile == 0x5c || tile == 0x60) {
                /* jump table at CS:0x7300, indexed by mask - 1 */
                switch ((u16)(mask - 1)) {
                case 0:
                    ovr19_set(a6, di, si, (u16)(tile + 0x172));
                    break;
                case 1:
                    ovr19_set(a6, di, si, (u16)(tile + 0x1a7));
                    break;
                case 2:
                    ovr19_set(a6, di, si, (u16)(tile + 0x172));
                    ovr19_set(a6, di, (u16)(si + 1), 0xa2);
                    si = (u16)(si - 1);
                    di = (u16)(di - 1);
                    break;
                case 7:
                    ovr19_set(a6, di, si, (u16)(tile + 0x1b7));
                    break;
                case 8:
                    ovr19_set(a6, di, si, (u16)(tile + 0x172));
                    ovr19_set(a6, di, (u16)(si - 1), 0xa2);
                    si = (u16)(si - 2);
                    di = (u16)(di - 1);
                    break;
                case 9:
                    ovr19_set(a6, di, si, (u16)(tile + 0x1b7));
                    ovr19_set(a6, di, (u16)(si + 1), 0xa2);
                    si = (u16)(si - 1);
                    di = (u16)(di - 1);
                    break;
                case 0xa:
                    ovr19_set(a6, di, si, (u16)(tile + 0x172));
                    ovr19_set(a6, di, (u16)(si - 1), 0xa2);
                    ovr19_set(a6, di, (u16)(si + 1), 0xa2);
                    si = (u16)(si - 2);
                    di = (u16)(di - 1);
                    break;
                }
            }
            if (tile == 0x55 || tile == 0x59 || tile == 0x5d || tile == 0x61) {
                /* jump table at CS:0x72F2, indexed by mask - 1 */
                switch ((u16)(mask - 1)) {
                case 0:
                    ovr19_set(a6, di, si, (u16)(tile + 0x1a7));
                    break;
                case 1:
                    ovr19_set(a6, di, si, (u16)(tile + 0x172));
                    break;
                case 2:
                    ovr19_set(a6, di, si, (u16)(tile + 0x1a7));
                    ovr19_set(a6, di, (u16)(si + 1), 0xa2);
                    si = (u16)(si - 1);
                    di = (u16)(di - 1);
                    break;
                case 3:
                    ovr19_set(a6, di, si, (u16)(tile + 0x1b7));
                    break;
                case 4:
                    ovr19_set(a6, di, si, (u16)(tile + 0x1a7));
                    ovr19_set(a6, (u16)(di + 1), si, 0xa2);
                    si = (u16)(si - 1);
                    di = (u16)(di - 1);
                    break;
                case 5:
                    ovr19_set(a6, di, si, (u16)(tile + 0x1b7));
                    ovr19_set(a6, di, (u16)(si + 1), 0xa2);
                    si = (u16)(si - 1);
                    di = (u16)(di - 1);
                    break;
                case 6:
                    ovr19_set(a6, di, si, (u16)(tile + 0x1a7));
                    ovr19_set(a6, di, (u16)(si + 1), 0xa2);
                    ovr19_set(a6, (u16)(di + 1), si, 0xa2);
                    si = (u16)(si - 1);
                    di = (u16)(di - 1);
                    break;
                }
            }
        }
    }
}
