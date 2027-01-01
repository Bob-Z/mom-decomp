/* Overlay function reconstruction: OVR_0180D (0x307ED).
 *
 * CS base of the overlay page: 0x2DBA0.  The indirect table at CS:0x3484
 * (linear 0x31024, right after the function's retf) holds
 * 0x305B 0x306E 0x3073 0x32FE 0x3304 0x330A, so the six switch targets are
 * 0x30BFB, 0x30C0E, 0x30C13, 0x30E9E, 0x30EA4 and 0x30EAA.
 */
#include "mom.h"

/* Callees not declared in mom.h. */
void OVR_04653(void);                 /* 0x33633 - menu entry setup */
u16  FUNC_06387(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f, u16 g, u16 h,
                u16 i, u16 j, u16 k); /* 0x6387 - register text record */
void FUNC_021A6(void);                /* 0x21a6 */

/* Stack-frame buffers, modelled as synthetic near-memory slots. */
#define OVR25_ARR   0xc400u   /* [bp-0xe8] 0x32 bytes: five 0xa-byte strings */
#define OVR25_WORDS 0xc440u   /* [bp-0x1e] five words                        */
#define OVR25_STR   0xc450u   /* [bp-0xb6] assembled text buffer             */
#define OVR25_NUM   0xc500u   /* [bp-0x14] itoa buffer                       */

u16 OVR_0180D(void) {
    u16 v4 = 0;        /* [bp-4]  */
    u16 v2 = 0;        /* [bp-2]  */
    u16 key;           /* [bp-6]  */
    u16 n1;            /* [bp-8]  */
    u16 esc;           /* [bp-0x20] */
    u16 pflags;        /* [bp-0xe]: near pointer 0x6964 */
    u16 pbase;         /* [bp-0xa]: near pointer 0x2cec */
    u16 nprint;        /* [bp-0xc] */
    u16 si, di, bx, idx, off;

    FUNC_00615(0x2f48, 0x21d1, OVR25_ARR, 0x21d1, 0x32);
    FUNC_00615(0x2f7a, 0x21d1, OVR25_WORDS, 0x21d1, 0xa);

    NWR16(0x52b8, FUNC_00522(0x3090, 0x29, NRD16(0x61ae)));
    NWR16(0x5cb0, FUNC_0053F(0x3090, 0x2a, NRD16(0x61ae)));
    NWR16(0x8eac, FUNC_0053F(0x3090, 0x2b, NRD16(0x61ae)));
    for (si = 0; (s16)si < 0xf; si++)
        NWR16((u16)(0x8de6 + si * 2),
              FUNC_0053F(0x3090, (u16)(si + 0x18), NRD16(0x61ae)));
    NWR16(0x90c8, FUNC_0053F(0x3090, 0x2c, NRD16(0x61ae)));
    NWR16(0x90c6, FUNC_0053F(0x3090, 0x2d, NRD16(0x61ae)));
    NWR16(0x8e96, FUNC_0053F(0x3090, 0x34, NRD16(0x61ae)));

    OVR_ALT_010EE(1, 0x2abc);
    FUNC_06A75();
    FUNC_021A6();

    pflags = 0x6964;
    v4 = 0;
    v2 = 0;
    NWR16(0x8e48, 0);
    NWR16(0x8e94, 0xb);
    NWR16(0x8eaa, 0);
    NWR16(0x8e92, FUNC_05D6B(0xfb, 0xb5, 0x11a, 0xc4, 0x3049, 0xffff));
    NWR16(0x8de0, 0);
    NWR16(0x8dde, 0);
    NWR16(0x8ddc, 0);
    NWR16(0x8dda, 0);
    NWR16(0x8dd8, 0);
    NWR16(0x8d50, 0);
    NWR16(0x8e98, 0);
    pbase = 0x2cec;
    for (si = 0; (s16)si < 0x12; si++)
        NWR8((u16)(pflags + si), 0);

    NWR16(0x8e0c, FUNC_06387(0xbe, 0x2f, 0, 0x60, 0, 0x5f, 0x60, 0x16,
                             0x8de0, 0x3049, 0xffff));
    NWR16(0x8e0e, FUNC_06387(0xbe, 0x49, 0, 0x60, 0, 0x5f, 0x60, 0x16,
                             0x8dde, 0x3049, 0xffff));
    NWR16(0x8e10, FUNC_06387(0xbe, 0x63, 0, 0x60, 0, 0x5f, 0x60, 0x16,
                             0x8ddc, 0x3049, 0xffff));
    NWR16(0x8e12, FUNC_06387(0xbe, 0x7d, 0, 0x60, 0, 0x5f, 0x60, 0x16,
                             0x8dda, 0x3049, 0xffff));
    NWR16(0x8e14, FUNC_06387(0xbe, 0x97, 0, 0x60, 0, 0x5f, 0x60, 0x16,
                             0x8dd8, 0x3049, 0xffff));

    for (si = 0; (s16)si < 6; si++) {
        NWR16((u16)(0x8e6a + si * 2),
              FUNC_05D6B(0xa4, (u16)((u16)((s16)si * 7) + 5), 0xca,
                         (u16)((u16)((s16)si * 7) + 0xa), 0x3049, 0xffff));
        NWR16((u16)(0x8e76 + si * 2),
              FUNC_05D6B(0xcb, (u16)((u16)((s16)si * 7) + 5), 0xfc,
                         (u16)((u16)((s16)si * 7) + 0xa), 0x3049, 0xffff));
        NWR16((u16)(0x8e82 + si * 2),
              FUNC_05D6B(0xfd, (u16)((u16)((s16)si * 7) + 5), 0x13f,
                         (u16)((u16)((s16)si * 7) + 0xa), 0x3049, 0xffff));
    }

    esc = FUNC_05FF9(0x3059);
    NWR16(0x695a, 0);
    NWR16(0x695c, 0);
    NWR16(0x695e, 0);
    NWR16(0x6960, 0);
    NWR16(0x6962, 0);
    FUNC_0A55B(0x39, 0x190, 1);

    /* 0x30B64: push cs; call OVR_04653; then the [bp-4] check at 0x31004. */
    OVR_04653();

    for (;;) {
        /* 0x30B6B */
        key = FUNC_07CDA();
        FUNC_00102();
        if (key == esc)
            return 3;
        if (key == NRD16(0x8e92) && NRD16(0x8eaa) != 0)
            v4 = 1;
        n1 = 0;
        for (si = 0; (s16)si < 0x12; si++)
            if (NRD8((u16)(pflags + si)) == 1)
                n1++;
        if ((key == NRD16(0x8e0c) && NRD16(0x6962) != 0) ||
            (key == NRD16(0x8e0e) && NRD16(0x6960) != 0))
            NWR16(0x8d50, 4);

        if ((s16)NRD16(0x8d50) > 0) {
            bx = (u16)(NRD16(0x8d50) - 1);
            if (bx <= 5) {
                switch (bx) {
                case 0:   /* 0x30BFB */
                    (void)FUNC_02F79(OVR25_STR, 0x3156);
                    break;
                case 1:   /* 0x30C0E */
                    (void)FUNC_02F79(OVR25_STR, 0x318e);
                    break;
                case 2:   /* 0x30C13 */
                    (void)FUNC_02F79(OVR25_STR, 0x31bf);
                    bx = (u16)(NRD16(0x8d4e) << 1);
                    (void)FUNC_02F40(OVR25_STR, NRD16((u16)(0x1f96 + bx)));
                    (void)FUNC_02F40(OVR25_STR, 0x31ca);
                    idx = (u16)((s16)NRD16(0x8d4e) * 0xe);
                    if (NRD16((u16)(idx + 0x2cee)) == 1 &&
                        NRD16((u16)(idx + 0x2cec)) == 0) {
                        /* 0x30C71 */
                        for (si = 0; (s16)si < 5; si++) {
                            off = (u16)((u16)((u16)((s16)NRD16(0x8d4e) * 7) + si)
                                        + 2);
                            off = (u16)(off << 1);
                            bx = (u16)(pbase + off);
                            if ((s16)NRD16(bx) <= 0)
                                continue;
                            (void)FUNC_02612((s16)NRD16(bx), OVR25_NUM, 0xa);
                            (void)FUNC_02F40(OVR25_STR, OVR25_NUM);
                            (void)FUNC_02F40(OVR25_STR, 0x31d8);
                            (void)FUNC_02F40(OVR25_STR,
                                            (u16)(OVR25_ARR + si * 0xa));
                            (void)FUNC_02F40(OVR25_STR, 0x31e3);
                        }
                    } else if ((s16)NRD16((u16)(idx + 0x2cec)) > 0) {
                        /* 0x30D0B -> 0x30D1F */
                        (void)FUNC_02612((s16)NRD16((u16)(pbase + idx)),
                                        OVR25_NUM, 0xa);
                        (void)FUNC_02F40(OVR25_STR, OVR25_NUM);
                        (void)FUNC_02F40(OVR25_STR, 0x31ea);
                        (void)FUNC_02F40(OVR25_STR,
                                        (s16)NRD16((u16)(pbase + idx)) > 1
                                            ? 0x31f0 : 0x31f1);
                        off = (u16)((u16)((u16)((s16)NRD16(0x8d4e) * 7) + 1)
                                    << 1);
                        bx = (u16)(pbase + off);
                        if ((s16)NRD16(bx) > 1) {
                            (void)FUNC_02612((s16)NRD16(bx), OVR25_NUM, 0xa);
                            (void)FUNC_02F40(OVR25_STR, OVR25_NUM);
                            (void)FUNC_02F40(OVR25_STR, 0x31fa);
                        } else {
                            (void)FUNC_02F40(OVR25_STR, 0x320b);
                        }
                    } else {
                        /* 0x30DE4 */
                        nprint = 0;
                        for (di = 0; (s16)di < 5; di++) {
                            off = (u16)((u16)((u16)((s16)NRD16(0x8d4e) * 7)
                                              + di) + 2);
                            off = (u16)(off << 1);
                            bx = (u16)(pbase + off);
                            if ((s16)NRD16(bx) <= 0)
                                continue;
                            if ((s16)nprint > 0)
                                (void)FUNC_02F40(OVR25_STR, 0x321a);
                            (void)FUNC_02612((s16)NRD16(bx), OVR25_NUM, 0xa);
                            (void)FUNC_02F40(OVR25_STR, OVR25_NUM);
                            (void)FUNC_02F40(OVR25_STR, 0x321d);
                            (void)FUNC_02F40(OVR25_STR,
                                            (u16)(OVR25_ARR + di * 0xa));
                            (void)FUNC_02F40(OVR25_STR, 0x31e3);
                            nprint++;
                        }
                    }
                    break;
                case 3:   /* 0x30E9E */
                    (void)FUNC_02F79(OVR25_STR, 0x3227);
                    break;
                case 4:   /* 0x30EA4 */
                    (void)FUNC_02F79(OVR25_STR, 0x3254);
                    break;
                case 5:   /* 0x30EAA */
                    (void)FUNC_02F79(OVR25_STR, 0x3279);
                    break;
                }
            }
            /* 0x30EB2 - draw the assembled line and reset the selection. */
            FUNC_0A5B7();
            FUNC_021E9();
            (void)FUNC_01AAF(OVR25_STR);
            FUNC_0A55B(0x39, 0x190, 1);
            OVR_ALT_021D2(0x85b0, 0x19);
            NWR16(0x8d50, 0);
        }

        /* 0x30EF0 - handle the key against the 0x12 entry records. */
        for (si = 0; (s16)si < 0x12; si++) {
            if (NRD16((u16)(0x8e6a + si * 2)) != key)
                continue;
            if (NRD8((u16)(pflags + NRD16((u16)(0x2de8 + si * 2)))) == 1) {
                NWR8((u16)(pflags + NRD16((u16)(0x2de8 + si * 2))), 0);
                continue;
            }
            if ((s16)NRD16(0x8e94) <= 0) {
                NWR16(0x8d50, 5);
                continue;
            }
            if ((s16)n1 > 5) {
                NWR16(0x8d50, 2);
                continue;
            }
            v4 = 0;
            for (di = 0; (s16)di < 5; di++) {
                if (NRD16((u16)(OVR25_WORDS + di * 2)) != si)
                    continue;
                if ((s16)NRD16(0x8e94) < 2)
                    NWR16(0x8d50, 6);
                else
                    NWR8((u16)(pflags + NRD16((u16)(0x2de8 + si * 2))), 1);
                v4 = 1;
            }
            if (v4 == 0 && si == 7) {
                if ((s16)NRD16(0x8e94) < 3)
                    NWR16(0x8d50, 6);
                else
                    NWR8((u16)(pflags + 9), 1);
                v4 = 1;
            }
            if (v4 == 0)
                NWR8((u16)(pflags + NRD16((u16)(0x2de8 + si * 2))), 1);
            v4 = 0;
        }

        /* 0x30FD5 */
        if (v4 == 0) {
            OVR_02050();
            FUNC_00AB4();
            (void)FUNC_0A663();
            if (v2 == 0) {
                v2 = 1;
                FUNC_00D75();
            }
            FUNC_00128(2);
        }
        /* 0x31004 */
        if (v4 != 0)
            break;
    }

    /* 0x3100D */
    FUNC_0A5B7();
    FUNC_021E9();
    return 5;
}
