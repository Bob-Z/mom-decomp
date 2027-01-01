/* Overlay function reconstruction, sixth batch (see recon_ovr.c for the
 * conventions).  Same flat-memory model: NRD16/NWR16 are DS-relative
 * accesses.  OVR_157C6 is called from OVR_140A0 (recon_ovr4.c) after the
 * 13-word direction rows at 0x8A42 + dir*0x1A have been filled. */
#include "mom.h"

/* All callees of this function (0xBD4) are already declared in mom.h. */

/* 16-bit address arithmetic of the original, all modulo 0x10000:
 *   record base       rec * 0x4C8            (imul, low word kept)
 *   grid byte         rec * 0x4C8 + dir * 0x28 + k
 *   direction weight  word at rec * 0x4C8 + dir * 2 + 0x695A
 *   direction list    word at rec * 0x82 + base + i * 2          */
#define OVR157_REC(rec)       ((u16)((s16)(rec) * (s16)0x4c8))
#define OVR157_GRID(rec, d, k) \
    ((u16)((u16)(OVR157_REC(rec) + (u16)((s16)(d) * (s16)0x28)) + (k)))
#define OVR157_W(rec, d) \
    NRD16((u16)((u16)(OVR157_REC(rec) + (u16)((d) << 1)) + 0x695a))
#define OVR157_LW(rec, base, i) \
    NRD16((u16)((u16)((u16)((s16)(rec) * (s16)0x82) + (u16)((i) << 1)) + (base)))

/* Fill ten grid bytes of one direction with 2, then mark the rows derived
 * from three words of the direction list at `base` (the CS:0x23A1 cases all
 * end in the shared 0x44A66 tail: dec, idiv 0x28, add remainder). */
static void ovr157_dirfill_a(u16 rec, u16 dir, u16 base) {
    u16 i, bx, v;
    for (i = 0; i < 0xa; i++)
        NWR8((u16)(OVR157_GRID(rec, dir, i) + 0x6b64), 2);
    for (i = 0; i < 3; i++) {
        bx = OVR157_GRID(rec, dir, 0);
        v = OVR157_LW(rec, base, i);
        bx = (u16)(bx + (u16)((s16)(v - 1) % 0x28));
        NWR8((u16)(bx + 0x6b64), 2);
    }
}

/* One grid byte per direction-list entry, for weight-1 entries (the
 * CS:0x2383 cases). */
static void ovr157_dirfill_b(u16 rec, u16 dir, u16 base) {
    u16 di, bx, v;
    for (di = 0; (s16)(OVR157_W(rec, dir) - 1) > (s16)di; di++) {
        bx = OVR157_GRID(rec, dir, 0);
        v = OVR157_LW(rec, base, di);
        bx = (u16)(bx + (u16)((s16)(v - 1) % 0x28));
        NWR8((u16)(bx + 0x6b64), 2);
    }
}

/* Pick random indices until n distinct entries of the 10-word zone are
 * marked (retrying on a collision, as the original does). */
static void ovr157_pick(u16 *arr, u16 n) {
    u16 di = 0, idx;
    while ((s16)di < (s16)n) {
        idx = (u16)(OVR_ALT_00BD4(0xa) - 1);
        if (arr[idx] == 1)
            continue;
        arr[idx] = 1;
        di++;
    }
}

/* 0x447A6 (OVR_157C6) - rebuild the direction grid at DS:0x6B64 for every
 * 0x4C8-byte record: each record's six 0x28-byte direction rows are cleared,
 * then filled per direction from the weights at +0x695A and the direction
 * lists at 0x8A42 + dir*0x1A:
 *   - direction 5 is a fixed 0x6B64..0x6B6F pattern plus 2 at 0x6B71;
 *   - a zero weight is skipped;
 *   - weight 0xB fills the whole row with 1, then ten bytes plus three rows
 *     derived from the 0x8A56 words with 2;
 *   - other weights select a count through the CS:0x238D table, fill rows
 *     from the CS:0x2383 table, top the row up with random entries until
 *     that count is reached, and finally fill the 0x6B6E/0x6B78/0x6B82
 *     planes (thresholds 7/9/9, counts from CS:0x236F/0x235D/0x234B).
 * Finally +0x6C2C is set to 2 and, when +0x6975 is set, +0x6C32/+0x6C36 as
 * well.  [bp-8] is read uninitialised by the original when a weight falls
 * outside a switch; the reconstruction starts it at zero. */
void OVR_157C6(void)
{
    u16 rec = 0;     /* [bp-2] */
    u16 dir;         /* [bp-4] */
    u16 k;           /* [bp-6] */
    u16 n8 = 0;      /* [bp-8] */
    u16 nE;          /* [bp-0xE] */
    u16 arr[10];     /* [bp-0x22] */
    u16 di, bx;

    while ((s16)rec < (s16)NRD16(0x87d2)) {
        /* clear the 6 x 0x28 grid of this record */
        for (dir = 0; dir < 6; dir++)
            for (k = 0; k < 0x28; k++)
                NWR8((u16)(OVR157_GRID(rec, dir, k) + 0x6b64), 0);

        for (dir = 0; dir < 6; dir++) {
            if (dir == 5) {
                bx = OVR157_GRID(rec, 5, 0);
                NWR8((u16)(bx + 0x6b64), 1);
                NWR8((u16)(bx + 0x6b65), 1);
                NWR8((u16)(bx + 0x6b66), 1);
                NWR8((u16)(bx + 0x6b67), 1);
                NWR8((u16)(bx + 0x6b68), 1);
                NWR8((u16)(bx + 0x6b69), 1);
                NWR8((u16)(bx + 0x6b6a), 1);
                NWR8((u16)(bx + 0x6b6b), 1);
                NWR8((u16)(bx + 0x6b6c), 1);
                NWR8((u16)(bx + 0x6b6d), 1);
                NWR8((u16)(bx + 0x6b6e), 1);
                NWR8((u16)(bx + 0x6b6f), 1);
                NWR8((u16)(bx + 0x6b71), 2);
                continue;
            }
            if (OVR157_W(rec, dir) == 0)
                continue;
            if (OVR157_W(rec, dir) == 0xb) {
                for (di = 0; di < 0x28; di++)
                    NWR8((u16)(OVR157_GRID(rec, dir, di) + 0x6b64), 1);
                switch (dir) {
                case 0: ovr157_dirfill_a(rec, dir, 0x8a56); break;
                case 1: ovr157_dirfill_a(rec, dir, 0x8a70); break;
                case 2: ovr157_dirfill_a(rec, dir, 0x8a8a); break;
                case 3: ovr157_dirfill_a(rec, dir, 0x8aa4); break;
                case 4: ovr157_dirfill_a(rec, dir, 0x8abe); break;
                }
                continue;
            }

            /* weight 1..10 (any other value leaves n8 untouched) */
            for (di = 0; di < 0xa; di++)
                arr[di] = 0;
            switch ((u16)(OVR157_W(rec, dir) - 1)) {
            case 0: n8 = 3; break;
            case 1: n8 = 5; break;
            case 2: n8 = 6; break;
            case 3: n8 = 7; break;
            case 4: n8 = 8; break;
            case 5: n8 = 9; break;
            case 6: n8 = 0xa; break;
            case 7: n8 = 0xa; break;
            case 8: n8 = 0xa; break;
            case 9: n8 = 0xa; break;
            }
            switch (dir) {
            case 0: ovr157_dirfill_b(rec, dir, 0x8a42); break;
            case 1: ovr157_dirfill_b(rec, dir, 0x8a5c); break;
            case 2: ovr157_dirfill_b(rec, dir, 0x8a76); break;
            case 3: ovr157_dirfill_b(rec, dir, 0x8a90); break;
            case 4: ovr157_dirfill_b(rec, dir, 0x8aaa); break;
            }
            nE = (u16)(OVR157_W(rec, dir) - 1);
            while ((s16)nE < (s16)n8) {
                di = (u16)(OVR_ALT_00BD4(0xa) - 1);
                if (NRD8((u16)(OVR157_GRID(rec, dir, di) + 0x6b64)) == 0)
                    NWR8((u16)(OVR157_GRID(rec, dir, di) + 0x6b64), 1);
                nE = 0;
                for (di = 0; di < 0xa; di++)
                    if (NRD8((u16)(OVR157_GRID(rec, dir, di) + 0x6b64)) != 0)
                        nE++;
            }

            /* +0x6B6E plane */
            if ((s16)OVR157_W(rec, dir) > 7) {
                for (di = 0; di < 0xa; di++)
                    NWR8((u16)(OVR157_GRID(rec, dir, di) + 0x6b6e), 1);
            } else {
                for (di = 0; di < 0xa; di++)
                    arr[di] = 0;
                switch ((u16)(OVR157_W(rec, dir) - 1)) {
                case 0: n8 = 1; break;
                case 1: n8 = 2; break;
                case 2: n8 = 3; break;
                case 3: n8 = 4; break;
                case 4: n8 = 5; break;
                case 5: n8 = 6; break;
                case 6: n8 = 8; break;
                case 7: n8 = 0xa; break;
                case 8: n8 = 0xa; break;
                case 9: n8 = 0xa; break;
                }
                ovr157_pick(arr, n8);
                for (di = 0; di < 0xa; di++)
                    if (arr[di] == 1)
                        NWR8((u16)(OVR157_GRID(rec, dir, di) + 0x6b6e), 1);
            }

            /* +0x6B78 plane */
            if ((s16)OVR157_W(rec, dir) > 9) {
                for (di = 0; di < 0xa; di++)
                    NWR8((u16)(OVR157_GRID(rec, dir, di) + 0x6b78), 1);
            } else {
                for (di = 0; di < 0xa; di++)
                    arr[di] = 0;
                switch ((u16)(OVR157_W(rec, dir) - 1)) {
                case 0: n8 = 0; break;
                case 1: n8 = 1; break;
                case 2: n8 = 2; break;
                case 3: n8 = 3; break;
                case 4: n8 = 4; break;
                case 5: n8 = 5; break;
                case 6: n8 = 6; break;
                case 7: n8 = 7; break;
                case 8: n8 = 9; break;
                }
                ovr157_pick(arr, n8);
                for (di = 0; di < 0xa; di++)
                    if (arr[di] == 1)
                        NWR8((u16)(OVR157_GRID(rec, dir, di) + 0x6b78), 1);
            }

            /* +0x6B82 plane */
            if ((s16)OVR157_W(rec, dir) > 9) {
                for (di = 0; di < 0xa; di++)
                    NWR8((u16)(OVR157_GRID(rec, dir, di) + 0x6b82), 1);
            } else {
                for (di = 0; di < 0xa; di++)
                    arr[di] = 0;
                switch ((u16)(OVR157_W(rec, dir) - 1)) {
                case 0: n8 = 0; break;
                case 1: n8 = 0; break;   /* table entry jumps to case 0 */
                case 2: n8 = 1; break;
                case 3: n8 = 2; break;
                case 4: n8 = 3; break;
                case 5: n8 = 4; break;
                case 6: n8 = 5; break;
                case 7: n8 = 6; break;
                case 8: n8 = 7; break;
                }
                ovr157_pick(arr, n8);
                for (di = 0; di < 0xa; di++)
                    if (arr[di] == 1)
                        NWR8((u16)(OVR157_GRID(rec, dir, di) + 0x6b82), 1);
            }
        }

        NWR8((u16)((u16)OVR157_REC(rec) + 0x6c2c), 2);
        if (NRD8((u16)((u16)OVR157_REC(rec) + 0x6975)) != 0) {
            NWR8((u16)((u16)OVR157_REC(rec) + 0x6c32), 2);
            NWR8((u16)((u16)OVR157_REC(rec) + 0x6c36), 2);
        }
        rec++;
    }
}
