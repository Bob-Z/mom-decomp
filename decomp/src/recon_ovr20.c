/* Overlay function reconstruction (see recon_ovr.c for the conventions).
 *
 * 0x46bb0 (OVR_17BD0) - draw a vertical menu list and centre a panel around
 * it.  The list is a chain hung off the near record at [0x948A]
 * (+0x2E next entry, +0x1E text flag, +0x2C text length, +0x30 second text).
 * The first pass walks the chain, stores each entry's text pointer in a
 * local word array and accumulates the overall extent; the second pass sums
 * the row widths; the third pass draws every row through the 0xEFB / 0x9F9
 * / 0x98D text helpers.  The [0xA898] word is saved and restored around the
 * drawing, and the two 0x800-byte display buffers are swapped through
 * 0xF62 on entry and on exit.
 */
#include "mom.h"

/* ---- callees (declarations only) ---- */
void OVR_ALT_00EFB(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f); /* 0xefb alt entry of 0xedf */
void FUNC_00407(void);                        /* 0x407 */
void FUNC_00412(void);                        /* 0x412 */
void FUNC_01A64(u16 a);                       /* 0x1a64 */
void FUNC_0403A(u16 a, u16 *b, u16 *c, u16 *d, u16 *e); /* 0x403a */
void FUNC_03CA6(u16 a);                       /* 0x3ca6 */
void FUNC_0A58B(void);                        /* 0xa58b */
void FUNC_0A59E(void);                        /* Floor division by two (the `cdq; sub ax,dx; sar ax,1` idiom). */
static s16 ovr20_sar1(s16 v) {
    return (s16)(v < 0 ? -(((-v) + 1) / 2) : v / 2);
}

/* 0xa59e */

void OVR_17BD0(u16 a6) {
    u16 v2, v4;          /* [bp-2], [bp-4]   resource words            */
    u16 v6;              /* [bp-6]  row width                          */
    u16 v8;              /* [bp-8]  display buffer segment             */
    u16 vA;              /* [bp-0xa] loop counter                     */
    u16 vC, vE;          /* [bp-0xc], [bp-0xe]  fixed widths           */
    u16 v10;             /* [bp-0x10] left margin                     */
    u16 v12, v14;        /* [bp-0x12], [bp-0x14] panel x start/end     */
    u16 v16;             /* [bp-0x16] number of list entries          */
    u16 v18;             /* [bp-0x18] max x                           */
    u16 v1a;             /* [bp-0x1a] vertical offset                 */
    u16 v1c;             /* [bp-0x1c] row advance                     */
    u16 v1e;             /* [bp-0x1e] next chain entry                */
    u16 v20;             /* [bp-0x20] max x of first pass             */
    u16 v22;             /* [bp-0x22] max y of first pass             */
    u16 v24;             /* [bp-0x24] out param                       */
    u16 v26;             /* [bp-0x26] out param / vertical offset     */
    u16 v28;             /* [bp-0x28] constant 9                      */
    u16 v2a;             /* [bp-0x2a] resource base                   */
    u16 v2c;             /* [bp-0x2c] entry x position                */
    u16 v2e;             /* [bp-0x2e] out param                       */
    u16 v30;             /* [bp-0x30] out param                       */
    u16 v32;             /* [bp-0x32] saved [0xA898]                  */
    u16 v34;             /* [bp-0x34] out param                       */
    u16 v36;             /* [bp-0x36] resource word                   */
    u16 di;
    u16 si;
    u16 arr[9];          /* [bp-0x4a] text pointers, one per entry    */

    FUNC_00D75();
    OVR_ALT_010EE(1, 0x1f54);
    v8 = OVR_18150();
    FUNC_00F62(0, v8, 0, NRD16(0x61ae), 0x8000, 0);
    FUNC_00F62(0, (u16)(v8 + 0x800), 0, (u16)(NRD16(0x61ae) + 0x800),
               0x8000, 0);
    v32 = NRD16(0xa898);
    NWR16(0xa898, 0);
    v2a = FUNC_0067A(NRD16(0x61ae), 0xfc);
    /* the original pushes only five words here (C++ default argument);
     * the sixth parameter is modelled as 0 */
    FUNC_00F62(0, v2a, 0x9490, 0, 0xfa0, 0);
    v36 = FUNC_00778(NRD16(0x61ae), 0xfa);
    FUNC_00407();
    NWR16(0x948a, FUNC_0042E(0x418));

    /* first pass: follow the chain, collect the text pointers and the
     * maximum extent */
    v16 = 0;
    v1e = 1;
    v20 = 0;
    v22 = 0;
    di = a6;
    while (v1e != 0) {
        OVR_ALT_00EFB(0x38ce, 2, NRD16(0x948a), di, 1, 0x418);
        v1e = NRD16((u16)(NRD16(0x948a) + 0x2e));
        if (v1e == 0xffff)
            di++;
        else
            di = v1e;
        if (NRD8((u16)(NRD16(0x948a) + 0x1e)) == 0) {
            arr[v16] = 0;
        } else {
            arr[v16] = FUNC_0053F((u16)(NRD16(0x948a) + 0x1e),
                                  NRD16((u16)(NRD16(0x948a) + 0x2c)),
                                  NRD16(0x61ae));
            FUNC_01A64(arr[v16]);
            FUNC_0188D(arr[v16], v36);
            FUNC_0403A(v36, &v24, &v26, &v30, &v2e);
            if ((s16)v30 > (s16)v20)
                v20 = v30;
            if ((s16)v2e > (s16)v22)
                v22 = v2e;
        }
        v16++;
    }

    if (v20 != 0)
        v20 = (u16)(v20 + 6);
    v28 = 9;
    if ((s16)v22 > (s16)v28) {
        v1a = (u16)ovr20_sar1((s16)(v22 - v28));
        v26 = 0;
        v1c = (u16)(v22 + 2);
    } else {
        v26 = (u16)ovr20_sar1((s16)(v28 - v22));
        v1a = 0;
        v1c = (u16)(v28 + 2);
    }
    v18 = v20;
    v2 = FUNC_0053F(0x38d3, 0, NRD16(0x61ae));
    v4 = FUNC_0053F(0x38d3, 1, NRD16(0x61ae));

    /* second pass: total row width */
    si = 2;
    di = a6;
    for (vA = 0; (s16)vA < (s16)v16; vA++) {
        FUNC_009F9(1, 0x38c9);
        OVR_ALT_00EFB(0x38d3, 2, NRD16(0x948a), di, 1, 0x418);
        v1e = NRD16((u16)(NRD16(0x948a) + 0x2e));
        if (v1e == 0xffff)
            di++;
        else
            di = v1e;
        if (NRD8((u16)(NRD16(0x948a) + 0x30)) == 0)
            si = (u16)(si + v1c + 4);
        else
            si = (u16)(si + FUNC_01264(0xb4, (u16)(NRD16(0x948a) + 0x30))
                       + v1c + 6);
    }
    si = (u16)(si - 5);
    v6 = si;
    vC = 0x18;
    vE = 0x18;
    v10 = 0x32;
    v12 = (u16)(0x64 - ovr20_sar1((s16)(v6 + vC + vE)));
    v14 = (u16)(v12 + vC + v6 - 1);
    FUNC_00D1C();
    FUNC_008CC(0, 0, 0x13f, v14);
    FUNC_016D3(v10, v12, v2);
    FUNC_00923();
    FUNC_016D3(v10, (u16)(v12 + vC + v6), v4);
    FUNC_00923();

    /* third pass: draw the rows */
    si = (u16)(v12 + vC + 2);
    di = a6;
    for (vA = 0; (s16)vA < (s16)v16; vA++) {
        v2c = di;
        OVR_ALT_00EFB(0x38d3, 2, NRD16(0x948a), di, 1, 0x418);
        v1e = NRD16((u16)(NRD16(0x948a) + 0x2e));
        if (v1e == 0xffff)
            di++;
        else
            di = v1e;
        if (arr[vA] == 0)
            goto L6;
        arr[vA] = FUNC_0053F((u16)(NRD16(0x948a) + 0x1e),
                             NRD16((u16)(NRD16(0x948a) + 0x2c)),
                             NRD16(0x61ae));
        FUNC_01A64(arr[vA]);
        FUNC_0188D(arr[vA], v36);
        FUNC_0403A(v36, &v24, &v34, &v30, &v2e);
        if ((s16)v2c < 0xfa)
            FUNC_03CA6(v36);
        FUNC_02FA4((u16)(v10 + (u16)ovr20_sar1((s16)(v20 - v30 - 6)) + 0x14 - v24),
                   (u16)(si + v26 - v34), v36);
    L6:
        FUNC_009F9(4, 0x38c4);
        FUNC_00F9F((u16)(v18 + v10 + 0x12), (u16)(si + v1a), NRD16(0x948a));
        FUNC_009F9(1, 0x38c9);
        si = (u16)(si + v1c);
        FUNC_0098D((u16)(v10 + 0x14), si, 0xb4,
                   (u16)(NRD16(0x948a) + 0x30), 0);
        if (NRD8((u16)(NRD16(0x948a) + 0x30)) == 0)
            si = (u16)(si + 4);
        else
            si = (u16)(si + FUNC_01264(0xb4, (u16)(NRD16(0x948a) + 0x30))
                       + 6);
    }
    si = (u16)(si - 5);

    (void)FUNC_0A663();
    FUNC_00D75();
    FUNC_0A58B();
    FUNC_0A55B(0x25, 0x1d8, 1);
    FUNC_04020();
    FUNC_0A59E();
    /* five pushed words again (see the note above) */
    FUNC_00F62(0x9490, 0, 0, v2a, 0xfa0, 0);
    FUNC_00412();
    v8 = OVR_18150();
    FUNC_00F62(0, NRD16(0x61ae), 0, v8, 0x8000, 0);
    FUNC_00F62(0, (u16)(NRD16(0x61ae) + 0x800), 0, (u16)(v8 + 0x800),
               0x8000, 0);
    NWR16(0xa898, v32);
}
