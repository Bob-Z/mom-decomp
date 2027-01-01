/* Overlay function reconstruction (see recon_ovr.c for the conventions).
 *
 * 0x3e52d (OVR_0F54D) - list-page driver.  It registers the 0x3530
 * resource set, building two ten-word caption arrays at 0x90EA / 0x90D6
 * (the second five entries of each are copied from the first five), sets
 * the page globals from the four arguments and measures the page through
 * OVR_10151.  The main loop then polls 0x7CDA, matches the key against the
 * ids of the entries drawn last round (0x9060) and against the two scroll
 * arrow ids ([bp-4]/[bp-6], which move 0x907A), redraws the page and every
 * visible entry through 0x5D6B, and refreshes the two arrow ids through
 * 0x5C1B.  Returns the picked entry index, 0xFFFF for the escape record,
 * or the uninitialized [bp-0xA] slot when no match ever happened.
 */
#include "mom.h"

void OVR_0FA31(void);          /* 0xfa31 - overlay-local redraw helper */

u16 OVR_0F54D(u16 a6, u16 a8, u16 aA, u16 aC) {
    u16 si, di;
    u16 done = 0;        /* [bp-2]  */
    u16 prev = 0xfc18;   /* [bp-4]  id of the "scroll back" arrow  */
    u16 next = 0xfc18;   /* [bp-6]  id of the "scroll forward" arrow */
    u16 cur = 0xfc18;    /* [bp-8]  id of the full-screen frame */
    u16 result = 0;      /* [bp-0xa]: uninitialized in the original */
    u16 menu;            /* [bp-0xc] */

    FUNC_00AB4();
    FUNC_00D75();
    FUNC_00EAC();
    OVR_11D56();
    NWR16(0x910a, FUNC_00522(0x3530, 5, NRD16(0x61ae)));
    NWR16(0x9108, FUNC_0053F(0x3530, 6, NRD16(0x61ae)));
    NWR16(0x9106, FUNC_0053F(0x3530, 7, NRD16(0x61ae)));
    NWR16(0x9104, FUNC_0053F(0x3530, 9, NRD16(0x61ae)));
    NWR16(0x9102, FUNC_0053F(0x3530, 8, NRD16(0x61ae)));
    NWR16(0x9100, FUNC_0053F(0x3530, 0xa, NRD16(0x61ae)));
    NWR16(0x90fe, FUNC_0053F(0x3530, 0xb, NRD16(0x61ae)));
    NWR16(0x90d4, FUNC_0053F(0x3530, 0x20, NRD16(0x61ae)));
    NWR16(0x90d2, FUNC_0053F(0x3530, 0x21, NRD16(0x61ae)));
    NWR16(0x90d0, FUNC_0053F(0x3530, 0x22, NRD16(0x61ae)));
    NWR16(0x90ce, FUNC_0053F(0x3530, 0x23, NRD16(0x61ae)));
    NWR16(0x90cc, FUNC_0053F(0x3530, 0x24, NRD16(0x61ae)));
    NWR16(0x90ca, FUNC_0053F(0x3530, 0x25, NRD16(0x61ae)));
    for (si = 0; si < 5; si++) {
        NWR16((u16)(0x90ea + si * 2),
              FUNC_0053F(0x3530, (u16)(si + 0xc), NRD16(0x61ae)));
        NWR16((u16)(0x90d6 + si * 2),
              FUNC_0053F(0x3530, 0x16, NRD16(0x61ae)));
    }
    for (si = 5; si < 0xa; si++) {
        NWR16((u16)(0x90ea + si * 2), NRD16((u16)(0x90e0 + si * 2)));
        NWR16((u16)(0x90d6 + si * 2), NRD16((u16)(0x90cc + si * 2)));
    }
    NWR16(0x9088, aA);
    NWR16(0x9078, a6);
    NWR16(0x9076, a8);
    NWR16(0x9074, aC);
    NWR16(0x907a, 0);
    NWR16(0x907c, 0);
    OVR_10151(a6, NRD16(0x9076), aC);
    FUNC_0A55B(0x43, 0x1a8, 1);
    done = 0;
    prev = 0xfc18;
    next = 0xfc18;
    for (si = 0; si < 0xa; si++)
        NWR16((u16)(0x9060 + si * 2), 0xfc18);
    cur = 0xfc18;
    while (!done) {
        di = FUNC_07CDA();
        if (di == cur) {
            done = 1;
            result = 0xffff;
        }
        for (si = 0;
             (s16)si < (s16)NRD16(0x9078) && (s16)si < (s16)NRD16(0x908a);
             si++) {
            if (NRD16((u16)(0x9060 + si * 2)) != di)
                continue;
            done = 1;
            result = (u16)(si + NRD16(0x907a));
        }
        if (di == prev)
            NWR16(0x907a, (u16)(NRD16(0x907a) - 1));
        if (di == next)
            NWR16(0x907a, (u16)(NRD16(0x907a) + 1));
        FUNC_00D1C();
        OVR_0FA31();
        FUNC_06A75();
        prev = 0xfc18;
        next = 0xfc18;
        for (si = 0; si < 0xa; si++)
            NWR16((u16)(0x9060 + si * 2), 0xfc18);
        for (si = 0;
             (s16)si < (s16)NRD16(0x9078) && (s16)si < (s16)NRD16(0x908a);
             si++) {
            u16 mode = NRD16(0x9088);
            u16 h, x, y, w;
            h = (u16)((s16)FUNC_01AB9(NRD16(0x90ea)) * (s16)(u16)(si + 1));
            h = (u16)(NRD16(0x9084) + FUNC_01AB9(NRD16(0x9106)) + h - 1);
            x = (u16)(NRD16(0x9082) - FUNC_01AA5(NRD16(0x9102)));
            y = (u16)(NRD16(0x9084) + FUNC_01AB9(NRD16(0x9106)));
            y = (u16)(y + (u16)((s16)FUNC_01AB9(NRD16(0x90ea)) * (s16)si));
            w = (u16)(NRD16(0x9086) + FUNC_01AA5(NRD16(0x910a)));
            if (mode == 1)
                w = (u16)(w + FUNC_01AA5(NRD16(0x90fe)));
            NWR16((u16)(0x9060 + si * 2),
                  FUNC_05D6B(w, y, x, h, 0x3538, 0xffff));
        }
        if (NRD16(0x9088) == 1) {
            if ((s16)NRD16(0x907a) > 0)
                prev = FUNC_05C1B(
                    (u16)(NRD16(0x9086) + FUNC_01AA5(NRD16(0x910a)) + 4),
                    (u16)(NRD16(0x9084) + FUNC_01AB9(NRD16(0x9106)) + 3),
                    0x3538, NRD16(0x90d4), 0x3538, 0xffff);
            if ((s16)(u16)(NRD16(0x907a) + a6) < (s16)NRD16(0x908a))
                next = FUNC_05C1B(
                    (u16)(NRD16(0x9086) + FUNC_01AA5(NRD16(0x910a)) + 4),
                    (u16)(NRD16(0x9080) - FUNC_01AB9(NRD16(0x9104)) - 2 -
                          FUNC_01AB9(NRD16(0x90d2))),
                    0x3538, NRD16(0x90d2), 0x3538, 0xffff);
        }
        menu = FUNC_05D6B(NRD16(0x9086), NRD16(0x9084), NRD16(0x9082),
                         NRD16(0x9080), 0x3538, 0xffff);
        (void)menu;
        cur = FUNC_05D6B(0, 0, 0x13f, 0xc7, 0x353d, 0xffff);
        FUNC_019D9();
    }
    FUNC_0A5B7();
    FUNC_00B22();
    OVR_11DA0();
    return result;
}
