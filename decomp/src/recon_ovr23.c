/* Overlay function reconstructions, seventh batch (see recon_ovr.c for the
 * conventions).  Staged here until the callee OVR_038FF is linked in. */
#include "mom.h"

/* Synthetic scratch for OVR_0364B's copied captions and number buffer. */
#define OVR36_S1 0xc2a0u                /* [bp-6]  5 bytes */
#define OVR36_S2 0xc2a8u                /* [bp-0xc] 5 bytes */
#define OVR36_NUM 0xc2b0u               /* [bp-0x16] 0xa bytes */

u16 FUNC_0237C(void);                   /* 0x237c */
void OVR_038FF(void);                  /* 0x38ff */

/* 0x3262b (OVR_0364B) - draw the unit-list panel: copy two captions, draw the
 * frame, the selected name, the five resource icon rows and the count
 * caption, then the footer list and the 0x38FF continuation. */
void OVR_0364B(void) {
    u16 di, si;

    FUNC_00615(0x2fc8, 0x21d1, OVR36_S1, 0x21d1, 5);
    FUNC_00615(0x2fcd, 0x21d1, OVR36_S2, 0x21d1, 5);
    NWR16(0x52c4, FUNC_0237C());
    FUNC_015E5(0, 0, NRD16(0x52b8));
    FUNC_015E5(0xb5, 0x12, NRD16(0x8e68));
    FUNC_015E5(0xc4, 0xb4, NRD16(0x8e50));
    FUNC_0081C(0xfb, 0xb5, 0x11a, 0xc4, 0);
    FUNC_00974(4, 0xf, 0);
    FUNC_009F9(4, OVR36_S1);
    FUNC_00D4D(0x4e, 0x78, 0x6901);
    FUNC_00D4D(0x4d, 0x78, 0x6901);
    FUNC_009F9(4, OVR36_S2);
    FUNC_00D4D(0x4d, 0x77, 0x6901);

    di = 0x24;
    for (si = 0; (s16)si < (s16)NRD16(0x6960); si++) {
        FUNC_015E5(di, 0x87,
                   NRD16((u16)(0x8de6 +
                               NRD16((u16)(0x8d52 + si * 2)) * 2)));
        di = (u16)(di + 8);
    }
    for (si = 0; (s16)si < (s16)NRD16(0x6962); si++) {
        FUNC_015E5(di, 0x87,
                   NRD16((u16)(0x8df8 +
                               NRD16((u16)(0x8d52 + si * 2)) * 2)));
        di = (u16)(di + 8);
    }
    for (si = 0; (s16)si < (s16)NRD16(0x695e); si++) {
        FUNC_015E5(di, 0x87,
                   NRD16((u16)(0x8dfe +
                               NRD16((u16)(0x8d52 + si * 2)) * 2)));
        di = (u16)(di + 8);
    }
    for (si = 0; (s16)si < (s16)NRD16(0x695a); si++) {
        FUNC_015E5(di, 0x87,
                   NRD16((u16)(0x8df2 +
                               NRD16((u16)(0x8d52 + si * 2)) * 2)));
        di = (u16)(di + 8);
    }
    for (si = 0; (s16)si < (s16)NRD16(0x695c); si++) {
        FUNC_015E5(di, 0x87,
                   NRD16((u16)(0x8dec +
                               NRD16((u16)(0x8d52 + si * 2)) * 2)));
        di = (u16)(di + 8);
    }

    if (NRD16(0x8eaa) != 0) {
        if (NRD16(0x52c4) == NRD16(0x8e92))
            FUNC_015E5(0xfd, 0xb7, NRD16(0x5cb0));
        else
            FUNC_015E5(0xfc, 0xb6, NRD16(0x5cb0));
    } else {
        FUNC_015E5(0xfc, 0xb6, NRD16(0x8eac));
        if (NRD16(0x52c4) == NRD16(0x8e92))
            NWR16(0x8d50, 1);
    }
    (void)FUNC_02612((s16)NRD16(0x8e94), OVR36_NUM, 0xa);
    (void)FUNC_02F40(OVR36_NUM, 0x3272);
    if (NRD16(0x8e94) == 0)
        NWR16(0x8eaa, 1);
    else
        NWR16(0x8eaa, 0);
    FUNC_00974(3, 0xf, 0);
    FUNC_009F9(3, OVR36_S2);
    FUNC_00D4D(0xde, 0xba, OVR36_NUM);
    FUNC_009F9(3, OVR36_S1);
    FUNC_00D4D(0xdd, 0xb9, OVR36_NUM);
    OVR_015CA();
    OVR_038FF();
}
