/* Overlay function reconstruction, batch 15 (see recon_ovr.c for the
 * conventions).  Flat memory model: the two far pointers arrive as
 * offset/segment word pairs and are resolved as seg*16+off; the 16-bit
 * offset arithmetic of the original wraps inside the segment. */
#include "mom.h"

/* 0x1B20 - alternate entry of the main image, called far with nine stack
 * words (the caller pops them with add sp,0x12).  The last three words are
 * addresses of local buffers, modelled here as byte pointers.  Not declared
 * in mom.h. */
u16 FUNC_01B20(u16 a1, u16 a2, u16 a3, u16 a4, u16 a5, u16 a6,
               u8 *a7, u8 *a8, u8 *a9);

/* Byte at (row,col) of the 0x3C-column byte map reached through far pointer
 * off:seg.  Row*0x3C is the low word of a signed 16-bit multiply and the
 * whole offset sum wraps at 16 bits, as es:bx does in the original. */
static u8 ovr15_map(u16 off, u16 seg, u16 row, u16 col) {
    return mom_rd8(((unsigned)seg << 4) +
                   (u16)(off + (u16)((s16)row * 0x3c) + col));
}

/* Byte at index `idx` of the byte array reached through far pointer
 * off:seg. */
static u8 ovr15_get(u16 off, u16 seg, u16 idx) {
    return mom_rd8(((unsigned)seg << 4) + (u16)(off + idx));
}

/* Store a byte at index `idx` of the array reached through off:seg. */
static void ovr15_set(u16 off, u16 seg, u16 idx, u8 v) {
    mom_wr8(((unsigned)seg << 4) + (u16)(off + idx), v);
}

/* 0x42670 (OVR_13690) - edge-connection pass over an 8 x 12 grid of 5 x 5
 * cells on a 0x3C-wide byte map (first far pointer).  For every cell it
 * tests the four sides (0xFF bytes = blocked) into the flag byte at
 * [bp-0x1D] (1 = top, 4 = bottom, 8 = left, 2 = right, plus the 0x10/0x40/
 * 0x80/0x20 markers), gathers a 7x5 or 5x7 stamp around the cell into a
 * local block and hands it to the alternate entry 0x1B20 together with two
 * scratch buffers until one call reports a hit; a side whose calls never
 * hit loses its bit.  Each finished flag byte is stored in the second 8x12
 * array (second far pointer).  A final pass copies the edge bits to the
 * orthogonal neighbours (top<->bottom, left<->right). */
void OVR_13690(u16 a6, u16 a8, u16 aA, u16 aC) {
    u16 si = 0;          /* row * 5                                    */
    u16 row = 0;         /* [bp-2]                                     */
    u16 col = 0;         /* [bp-4]                                     */
    u16 col5 = 0;        /* [bp-6]                                     */
    u16 e;               /* [bp-0xe] / [bp-0xc]                         */
    u16 acc;             /* [bp-0x16]                                  */
    u16 i, j;            /* [bp-0x10]/[bp-0x1a], [bp-0x12]/[bp-0x1c]    */
    u16 w18;             /* [bp-0x18]                                  */
    u8 flag;             /* [bp-0x1d]                                  */
    u8 blkA[7][5];       /* [bp-0x42] 7 rows x 5 columns                */
    u8 blkB[5][7];       /* [bp-0x66] 5 rows x 7 columns                */
    u8 buf76[0x10];      /* [bp-0x76] scratch passed to 0x1B20          */
    u8 buf86[0x10];      /* [bp-0x86] scratch passed to 0x1B20          */

    while ((s16)row < 8) {
        col5 = 0;
        for (col = 0; (s16)col < 0xc; col++) {
            flag = 0;

            /* ---- top edge: rows above the 5x5 cell ---- */
            if (row != 0) {
                if (ovr15_map(a6, a8, si, col5) != 0xff &&
                    (ovr15_map(a6, a8, (u16)(si - 1), col5) != 0xff ||
                     ovr15_map(a6, a8, (u16)(si - 1), (u16)(col5 + 1)) != 0xff))
                    flag |= 1;
                e = (u16)(col5 + 1);
                while ((s16)(u16)(col5 + 4) > (s16)e && !(flag & 1)) {
                    if (ovr15_map(a6, a8, si, e) != 0xff &&
                        (ovr15_map(a6, a8, (u16)(si - 1), (u16)(e - 1)) != 0xff ||
                         ovr15_map(a6, a8, (u16)(si - 1), e) != 0xff ||
                         ovr15_map(a6, a8, (u16)(si - 1), (u16)(e + 1)) != 0xff))
                        flag |= 1;
                    e++;
                }
                if (ovr15_map(a6, a8, si, (u16)(col5 + 4)) != 0xff &&
                    !(flag & 1) &&
                    (ovr15_map(a6, a8, (u16)(si - 1), (u16)(col5 + 4)) != 0xff ||
                     ovr15_map(a6, a8, (u16)(si - 1), (u16)(col5 + 3)) != 0xff))
                    flag |= 1;
                if (flag & 1)
                    flag |= 0x10;
                for (i = 0; i < 7; i++)
                    for (j = 0; j < 5; j++)
                        blkA[i][j] = ovr15_map(a6, a8, (u16)(si + i - 1),
                                              (u16)(col5 + j));
                if (row == 7)
                    for (j = 0; j < 5; j++)
                        blkA[6][j] = 0xff;
                acc = 0;
                for (i = 0; i < 5 && acc == 0; i++)
                    for (j = 0; j < 5 && acc == 0; j++)
                        acc = (u16)(acc + FUNC_01B20(i, 4, j, 0, 5, 7,
                                                    &blkA[0][0], buf76, buf86));
                if (acc == 0)
                    flag &= 0xfe;
            }

            /* ---- bottom edge: rows below the 5x5 cell ---- */
            if (row != 7) {
                if (ovr15_map(a6, a8, (u16)(si + 4), col5) != 0xff &&
                    (ovr15_map(a6, a8, (u16)(si + 5), col5) != 0xff ||
                     ovr15_map(a6, a8, (u16)(si + 5), (u16)(col5 + 1)) != 0xff))
                    flag |= 4;
                e = (u16)(col5 + 1);
                while ((s16)(u16)(col5 + 4) > (s16)e && !(flag & 4)) {
                    if (ovr15_map(a6, a8, (u16)(si + 4), e) != 0xff &&
                        (ovr15_map(a6, a8, (u16)(si + 5), (u16)(e - 1)) != 0xff ||
                         ovr15_map(a6, a8, (u16)(si + 5), e) != 0xff ||
                         ovr15_map(a6, a8, (u16)(si + 5), (u16)(e + 1)) != 0xff))
                        flag |= 4;
                    e++;
                }
                if (ovr15_map(a6, a8, (u16)(si + 4), (u16)(col5 + 4)) != 0xff &&
                    !(flag & 4) &&
                    (ovr15_map(a6, a8, (u16)(si + 5), (u16)(col5 + 4)) != 0xff ||
                     ovr15_map(a6, a8, (u16)(si + 5), (u16)(col5 + 3)) != 0xff))
                    flag |= 4;
                if (flag & 4)
                    flag |= 0x40;
                for (i = 0; i < 7; i++)
                    for (j = 0; j < 5; j++)
                        blkA[i][j] = ovr15_map(a6, a8, (u16)(si + i - 1),
                                              (u16)(col5 + j));
                if (row == 0)
                    for (j = 0; j < 5; j++)
                        blkA[0][j] = 0xff;
                acc = 0;
                for (i = 0; i < 5 && acc == 0; i++)
                    for (j = 0; j < 5 && acc == 0; j++)
                        acc = (u16)(acc + FUNC_01B20(i, 2, j, 6, 5, 7,
                                                    &blkA[0][0], buf76, buf86));
                if (acc == 0)
                    flag &= 0xfb;
            }

            /* ---- left edge: column to the left of the cell ---- */
            w18 = (u16)(col5 - 1);
            if ((s16)w18 < 0)
                w18 = (u16)(w18 + 0x3c);
            if (ovr15_map(a6, a8, si, col5) != 0xff &&
                (ovr15_map(a6, a8, si, w18) != 0xff ||
                 ovr15_map(a6, a8, (u16)(si + 1), w18) != 0xff))
                flag |= 8;
            e = (u16)(si + 1);
            while ((s16)(u16)(si + 4) > (s16)e && !(flag & 8)) {
                if (ovr15_map(a6, a8, e, col5) != 0xff &&
                    (ovr15_map(a6, a8, (u16)(e - 1), w18) != 0xff ||
                     ovr15_map(a6, a8, e, w18) != 0xff ||
                     ovr15_map(a6, a8, (u16)(e + 1), w18) != 0xff))
                    flag |= 8;
                e++;
            }
            if (ovr15_map(a6, a8, (u16)(si + 4), col5) != 0xff && !(flag & 8) &&
                (ovr15_map(a6, a8, (u16)(si + 4), w18) != 0xff ||
                 ovr15_map(a6, a8, (u16)(si + 3), w18) != 0xff))
                flag |= 8;
            if (flag & 8)
                flag |= 0x80;
            for (i = 0; i < 5; i++)
                for (j = 0; j < 7; j++)
                    blkB[i][j] = ovr15_map(a6, a8, (u16)(si + i),
                                          (u16)(col5 + j - 1));
            if (col == 0)
                for (i = 0; i < 5; i++)
                    blkB[i][0] = ovr15_map(a6, a8, (u16)(si + i), 0x3b);
            acc = 0;
            for (i = 0; i < 5 && acc == 0; i++)
                for (j = 0; j < 5 && acc == 0; j++)
                    acc = (u16)(acc + FUNC_01B20(4, i, 0, j, 7, 5,
                                                &blkB[0][0], buf76, buf86));
            if (acc == 0)
                flag &= 0xf7;

            /* ---- right edge: column to the right of the cell ---- */
            w18 = (u16)(col5 + 1);
            if ((s16)w18 >= 0x3c)
                w18 = (u16)(w18 - 0x3c);
            if (ovr15_map(a6, a8, si, col5) != 0xff &&
                (ovr15_map(a6, a8, si, w18) != 0xff ||
                 ovr15_map(a6, a8, (u16)(si + 1), w18) != 0xff))
                flag |= 2;
            e = (u16)(si + 1);
            while ((s16)(u16)(si + 4) > (s16)e && !(flag & 2)) {
                if (ovr15_map(a6, a8, e, col5) != 0xff &&
                    (ovr15_map(a6, a8, (u16)(e - 1), w18) != 0xff ||
                     ovr15_map(a6, a8, e, w18) != 0xff ||
                     ovr15_map(a6, a8, (u16)(e + 1), w18) != 0xff))
                    flag |= 2;
                e++;
            }
            if (ovr15_map(a6, a8, (u16)(si + 4), col5) != 0xff && !(flag & 2) &&
                (ovr15_map(a6, a8, (u16)(si + 4), w18) != 0xff ||
                 ovr15_map(a6, a8, (u16)(si + 3), w18) != 0xff))
                flag |= 2;
            if (flag & 2)
                flag |= 0x20;
            for (i = 0; i < 5; i++)
                for (j = 0; j < 7; j++)
                    blkB[i][j] = ovr15_map(a6, a8, (u16)(si + i),
                                          (u16)(col5 + j - 1));
            if (col == 0xb)
                for (i = 0; i < 5; i++)
                    blkB[i][6] = ovr15_map(a6, a8, (u16)(si + i), 0);
            acc = 0;
            for (i = 0; i < 5 && acc == 0; i++)
                for (j = 0; j < 5 && acc == 0; j++)
                    acc = (u16)(acc + FUNC_01B20(2, i, 6, j, 7, 5,
                                                &blkB[0][0], buf76, buf86));
            if (acc == 0)
                flag &= 0xfd;

            ovr15_set(aA, aC, (u16)(row * 0xc + col), flag);
            col5 = (u16)(col5 + 5);
        }
        si = (u16)(si + 5);
        row++;
    }

    /* Propagate the edge bits to the orthogonal neighbours. */
    for (row = 0; (s16)row < 8; row++)
        for (col = 0; (s16)col < 0xc; col++) {
            u16 idx = (u16)(row * 0xc + col);
            if ((ovr15_get(aA, aC, idx) & 1) && row != 0)
                ovr15_set(aA, aC, (u16)(idx - 0xc),
                          (u8)(ovr15_get(aA, aC, (u16)(idx - 0xc)) | 4));
            if ((ovr15_get(aA, aC, idx) & 4) && (s16)row < 7)
                ovr15_set(aA, aC, (u16)(idx + 0xc),
                          (u8)(ovr15_get(aA, aC, (u16)(idx + 0xc)) | 1));
            if ((ovr15_get(aA, aC, idx) & 8) && col != 0)
                ovr15_set(aA, aC, (u16)(idx - 1),
                          (u8)(ovr15_get(aA, aC, (u16)(idx - 1)) | 2));
            if ((ovr15_get(aA, aC, idx) & 2) && (s16)row < 0xb)
                ovr15_set(aA, aC, (u16)(idx + 1),
                          (u8)(ovr15_get(aA, aC, (u16)(idx + 1)) | 8));
        }
}
