/* Overlay function reconstruction (see recon_ovr.c for the conventions). */
#include "mom.h"

u16  FUNC_0055C(u16 a, u16 b, u16 c, u16 d, u16 e);  /* 0x55c */
void FUNC_01C20(void);                               /* 0x1c20 */
void OVR_06D95(void);                                /* 0x35d75 */
void OVR_07B56(void);                                /* 0x36b36 - reconstructed signature has an unused a6 */
void OVR_0559F(void);                                /* 0x3457f */
void OVR_0C092(u16 a6);                              /* 0x3b072 */
void OVR_08D8F(void);                                /* 0x37d6f */
u16  OVR_0A3B3(u16 a6);                              /* 0x39393 */
void OVR_0A85F(u16 a6);                              /* 0x3983f */

/* 0x33cb0 (OVR_04CD0) - world generation driver: register the 0x3406
 * resource block, draw the frame/caption, then run the whole map pipeline
 * (terrain scatter, rivers, tile normalization, connected tiles, random
 * points, edge pass, sprites, map relink/remap/expand) with progress gauges
 * between the stages, and finally render both map records. */
void OVR_04CD0(void) {
    u16 si, di;
    u16 ax;
    u32 dxax;

    ax = FUNC_0055C(0x3406, 0, 0, 0x24, 0x34);
    dxax = FUNC_0087C(ax);
    NWR16(0x6714, (u16)(dxax >> 16));
    NWR16(0x6712, (u16)dxax);
    FUNC_010EE(1, 0x3364, 0);
    FUNC_00D75();
    FUNC_00D1C();
    FUNC_015E5(0x4b, 0x43, NRD16(0x8dd6));
    FUNC_00974(3, 3, 0);
    FUNC_00F9F(0x58, 0x4c, 0x340f);
    FUNC_06A75();
    FUNC_0A5B7();
    (void)FUNC_0A663();
    FUNC_00D75();
    FUNC_01C20();
    (void)OVR_0E243(5);
    OVR_06120(0);
    (void)OVR_0E243(0xa);
    OVR_06120(1);
    (void)OVR_0E243(0xf);
    OVR_06AD9(0);
    (void)OVR_0E243(0x14);
    OVR_06AD9(1);
    (void)OVR_0E243(0x19);
    OVR_06846(0);
    (void)OVR_0E243(0x1e);
    OVR_06846(1);
    (void)OVR_0E243(0x23);
    OVR_0640B(0);
    (void)OVR_0E243(0x28);
    OVR_0640B(1);
    (void)OVR_0E243(0x2d);
    OVR_06D95();
    (void)OVR_0E243(0x32);
    OVR_0615E(0);
    OVR_0615E(1);
    (void)OVR_0E243(0x37);
    OVR_053E5();
    (void)OVR_0E243(0x3c);
    OVR_05014(0);
    OVR_05014(1);
    OVR_07B56();
    (void)OVR_0E243(0x41);
    NWR16(0x87c8, 0);
    OVR_0559F();
    (void)OVR_0E243(0x46);
    OVR_0C092(0);
    OVR_0C092(1);
    (void)OVR_0E243(0x4b);
    (void)FUNC_026C3(0, 0, 0);
    OVR_0D1A3(0);
    OVR_0D1A3(1);
    (void)OVR_0E243(0x50);
    OVR_08D8F();
    (void)OVR_0E243(0x55);

    for (di = 0; (s16)di < 0xa; di++) {
        si = 0;
        while (OVR_0A3B3(0) == 0 && (s16)si < 0x7d0)
            si++;
        si = 0;
        while (OVR_0A3B3(1) == 0 && (s16)si < 0x7d0)
            si++;
    }

    OVR_0A85F(0);
    OVR_0A85F(1);
    OVR_08A17();
    (void)OVR_0E243(0x55);
    OVR_09F71();
    OVR_0DEEC(0);
    OVR_0DEEC(1);
    (void)OVR_0E243(0x5a);
    OVR_0D674(0);
    OVR_0D674(1);
    (void)OVR_0E243(0x5f);
    OVR_0DC4A();
    OVR_0E585();
    OVR_04F89();
}
