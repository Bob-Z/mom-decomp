/* Overlay function reconstruction: OVR_02BEF (0x31bcf, 692 instructions).
 *
 * Five-entry selection loop.  The five words copied from DS:0x2FB2 are
 * walked one at a time; the selected word goes to 0x8E9C.  When its 0x695A
 * count is above one the 0x1E-entry grid is rebuilt through OVR_0336A and a
 * key loop runs: the key read from 0x7CDA is matched against the registered
 * entry ids at 0x8E0C and the matching grid value is moved between the five
 * 13-word direction rows at 0x8A42/0x8A5C/0x8A76/0x8A90/0x8AAA (group sizes
 * from 0x2C2E/0x2C42/0x2C56), redrawing through 0x364B while nothing was
 * picked.  Returns 4 when the escape key is read and 6 after all five
 * entries have been handled.
 */
#include "mom.h"

/* Near call into the same overlay page (0x3262b); not reconstructed yet and
 * not declared in mom.h. */
void OVR_0364B(void);

/* Synthetic stack slots (flat-memory model): the 0xA-byte entry table
 * copied from DS:0x2FB2 ([bp-0x24]) and the 0xBA-byte scratch string buffer
 * ([bp-0xba]) handed to 0x2F79 / 0x1AAF. */
#define OVR17_ENT 0xc300u
#define OVR17_STR 0xc310u

u16 OVR_02BEF(void) {
    u16 ent_i;       /* [bp-0x0a] index over the five copied entries      */
    u16 done;        /* [bp-0x04] leave the key loop                      */
    u16 key;         /* [bp-0x06] key read from 0x7CDA                     */
    u16 flag2;       /* [bp-0x02] one-shot flag for the tail redraw        */
    u16 p16;         /* [bp-0x16] slot list being edited                   */
    u16 p1a;         /* [bp-0x1a] source table copied into it              */
    u16 sel;         /* [bp-0x12] menu entry index 0..4                    */
    u16 cntE;        /* [bp-0x0e] 0x695A count minus one                   */
    u16 p6;          /* [bp-0x10] cntE minus one, index into 0x2C2E        */
    u16 grp;         /* [bp-0x0c] group counter across the three lists     */
    u16 j;           /* [bp-0x08] slot within a group row                  */
    u16 val;         /* [bp-0x14] grid value being placed                  */
    u16 found;       /* [bp-0x18] match/placed flag                       */
    u16 si, di;

    FUNC_00615(0x2fb2, 0x21d1, OVR17_ENT, 0x21d1, 0xa);

    NWR16(0x52b8, FUNC_00522(0x3090, 0, NRD16(0x61ae)));
    NWR16(0x8e68, FUNC_0053F(0x3090, 0x2f, NRD16(0x61ae)));
    NWR16(0x8e4a, FUNC_0053F(0x3090, 0x30, NRD16(0x61ae)));
    NWR16(0x8e4c, FUNC_0053F(0x3090, 0x31, NRD16(0x61ae)));
    NWR16(0x8e4e, FUNC_0053F(0x3090, 0x32, NRD16(0x61ae)));
    NWR16(0x8e50, FUNC_0053F(0x3090, 0x33, NRD16(0x61ae)));
    NWR16(0x5cb0, FUNC_0053F(0x3090, 0x2a, NRD16(0x61ae)));
    NWR16(0x8eac, FUNC_0053F(0x3090, 0x2b, NRD16(0x61ae)));
    for (si = 0; (s16)si < 0xf; si++)
        NWR16((u16)(0x8de6 + si * 2),
              FUNC_0053F(0x3090, (u16)(si + 0x18), NRD16(0x61ae)));
    NWR16(0x90c8, FUNC_0053F(0x3090, 0x2c, NRD16(0x61ae)));
    NWR16(0x90c6, FUNC_0053F(0x3090, 0x2d, NRD16(0x61ae)));
    NWR16(0x8e96, FUNC_0053F(0x3090, 0x34, NRD16(0x61ae)));
    NWR16(0x8e94, 0);
    NWR16(0x8d50, 0);
    FUNC_0A55B(0x48, 0x190, 1);

    for (si = 0; (s16)si < 0xd; si++) {
        NWR16((u16)(0x8a76 + si * 2), 0);
        NWR16((u16)(0x8a42 + si * 2), 0);
        NWR16((u16)(0x8a5c + si * 2), 0);
        NWR16((u16)(0x8a90 + si * 2), 0);
        NWR16((u16)(0x8aaa + si * 2), 0);
    }

    /* 0x9FB is the overlay's stack-patching alternate entry of the 0xEDF
     * append-string tail (see overlay.c); the six words are its frame. */
    OVR_ALT_009FB(0x32c3, 0x24, 0x85b0, 0, 0x1e, 0xa);

    for (ent_i = 0; (s16)ent_i < 5; ent_i++) {
        done = 1;
        NWR16(0x8e9c, NRD16((u16)(OVR17_ENT + ent_i * 2)));
        NWR16(0x8eaa, 0);
        FUNC_06A75();
        NWR16(0x52c0, FUNC_05FF9(0x3059));
        NWR16(0x8e92,
              FUNC_05D6B(0xfb, 0xb5, 0x11a, 0xc4, 0x3049, 0xffff));
        for (si = 0; (s16)si < 0x1e; si++)
            NWR16((u16)(0x8e0c + si * 2), 0xfc18);
        if ((s16)NRD16((u16)(0x695a + NRD16(0x8e9c) * 2)) > 1) {
            OVR_0336A();
            done = 0;
            flag2 = 0;
            if (NRD16(0x8e9c) == 2) { p16 = 0x8a76; p1a = 0x2c9e; sel = 2; }
            if (NRD16(0x8e9c) == 1) { p16 = 0x8a5c; p1a = 0x2c84; sel = 1; }
            if (NRD16(0x8e9c) == 0) { p16 = 0x8a42; p1a = 0x2c6a; sel = 0; }
            if (NRD16(0x8e9c) == 3) { p16 = 0x8a90; p1a = 0x2cb8; sel = 3; }
            if (NRD16(0x8e9c) == 4) { p16 = 0x8aaa; p1a = 0x2cd2; sel = 4; }
            cntE = (u16)(NRD16((u16)(0x695a + NRD16(0x8e9c) * 2)) - 1);
            p6 = (u16)(cntE - 1);
            for (si = 0;
                 (s16)si < (s16)NRD16((u16)(0x2c2e + p6 * 2)); si++)
                NWR16((u16)(p16 + si * 2), NRD16((u16)(p1a + si * 2)));
            for (si = 0;
                 (s16)si < (s16)NRD16((u16)(0x2c42 + p6 * 2)); si++)
                NWR16((u16)(p16 + (u16)(si + 0xa) * 2),
                      NRD16((u16)(p1a + (u16)(si + 0xa) * 2)));
            for (si = 0;
                 (s16)si < (s16)NRD16((u16)(0x2c56 + p6 * 2)); si++)
                NWR16((u16)(p16 + (u16)(si + 0xc) * 2),
                      NRD16((u16)(p1a + (u16)(si + 0xc) * 2)));
        }
        while (!done) {
            FUNC_00102();
            key = FUNC_07CDA();
            if (key == NRD16(0x52c0))
                return 4;
            if (key == NRD16(0x8e92) && NRD16(0x8eaa) != 0)
                done = 1;
            if ((s16)cntE > 0 && flag2 != 0 && key != 0) {
                grp = 0;
                p6 = (u16)(cntE - 1);
                if ((s16)NRD16((u16)(0x2c2e + p6 * 2)) > 0) {
                    if ((s16)NRD16((u16)(0x2c2e + p6 * 2)) < 0xa) {
                        for (si = 0; (s16)si < 2; si++)
                            for (j = 0; (s16)j < 5; j++) {
                                val = (u16)((u16)((s16)sel * 0x28) + j);
                                val = (u16)(val + (u16)((s16)si * 5) + 1);
                                if (NRD16((u16)(0x8e0c +
                                        (u16)(si * 5 + j) * 2)) == key) {
                                    found = 0;
                                    for (di = 0;
                                         (s16)di < (s16)NRD16((u16)(0x2c2e + p6 * 2));
                                         di++)
                                        if (NRD16((u16)(p16 + di * 2)) == val &&
                                            found == 0) {
                                            NWR16((u16)(p16 + di * 2), 0);
                                            found = 1;
                                        }
                                    if (found == 0)
                                        for (di = 0;
                                             (s16)di < (s16)NRD16((u16)(0x2c2e + p6 * 2));
                                             di++)
                                            if ((NRD16((u16)(p16 + di * 2)) == 0 &&
                                                 found == 0) ||
                                                NRD16((u16)(0x2c2e + p6 * 2)) == 1) {
                                                NWR16((u16)(p16 + di * 2), val);
                                                found = 1;
                                            }
                                    if (found == 0)
                                        NWR16(0x8d50, 2);
                                }
                            }
                        grp++;
                    }
                }
                if ((s16)NRD16((u16)(0x2c42 + p6 * 2)) > 0) {
                    for (si = 0; (s16)si < 2; si++)
                        for (j = 0; (s16)j < 5; j++) {
                            val = (u16)((u16)((s16)sel * 0x28) + j);
                            val = (u16)(val + (u16)((s16)si * 5) + 0xb);
                            if (NRD16((u16)(0x8e0c +
                                    (u16)(si * 5 + j +
                                          (u16)((s16)grp * 0xa)) * 2)) == key) {
                                found = 0;
                                for (di = 0;
                                     (s16)di < (s16)NRD16((u16)(0x2c42 + p6 * 2));
                                     di++)
                                    if (NRD16((u16)(p16 + (u16)(di + 0xa) * 2)) ==
                                        val && found == 0) {
                                        NWR16((u16)(p16 + (u16)(di + 0xa) * 2), 0);
                                        found = 1;
                                    }
                                if (found == 0)
                                    for (di = 0;
                                         (s16)di < (s16)NRD16((u16)(0x2c42 + p6 * 2));
                                         di++)
                                        if ((NRD16((u16)(p16 + (u16)(di + 0xa) * 2)) == 0 &&
                                             found == 0) ||
                                            NRD16((u16)(0x2c42 + p6 * 2)) == 1) {
                                            NWR16((u16)(p16 + (u16)(di + 0xa) * 2), val);
                                            found = 1;
                                        }
                                if (found == 0)
                                    NWR16(0x8d50, 2);
                            }
                        }
                    grp++;
                }
                if ((s16)NRD16((u16)(0x2c56 + p6 * 2)) > 0) {
                    for (si = 0; (s16)si < 2; si++)
                        for (j = 0; (s16)j < 5; j++) {
                            val = (u16)((u16)((s16)sel * 0x28) + j);
                            val = (u16)(val + (u16)((s16)si * 5) + 0x15);
                            if (NRD16((u16)(0x8e0c +
                                    (u16)(si * 5 + j +
                                          (u16)((s16)grp * 0xa)) * 2)) == key) {
                                found = 0;
                                for (di = 0;
                                     (s16)di < (s16)NRD16((u16)(0x2c56 + p6 * 2));
                                     di++)
                                    if (NRD16((u16)(p16 + (u16)(di + 0xc) * 2)) ==
                                        val && found == 0) {
                                        NWR16((u16)(p16 + (u16)(di + 0xc) * 2), 0);
                                        found = 1;
                                    }
                                if (found == 0)
                                    for (di = 0;
                                         (s16)di < (s16)NRD16((u16)(0x2c56 + p6 * 2));
                                         di++)
                                        if ((NRD16((u16)(p16 + (u16)(di + 0xc) * 2)) == 0 &&
                                             found == 0) ||
                                            NRD16((u16)(0x2c56 + p6 * 2)) == 1) {
                                            NWR16((u16)(p16 + (u16)(di + 0xc) * 2), val);
                                            found = 1;
                                        }
                                if (found == 0)
                                    NWR16(0x8d50, 2);
                            }
                        }
                    grp++;
                }
            }
            if ((s16)NRD16(0x8d50) > 0) {
                if (NRD16(0x8d50) == 1)
                    (void)FUNC_02F79(OVR17_STR, 0x3156);
                else if (NRD16(0x8d50) == 2)
                    (void)FUNC_02F79(OVR17_STR, 0x32d0);
                FUNC_0A5B7();
                (void)FUNC_01AAF(OVR17_STR);
                FUNC_0A55B(0x48, 0x190, 1);
                NWR16(0x8d50, 0);
            }
            if (done)
                break;
            OVR_0364B();
            FUNC_00AB4();
            (void)FUNC_0A663();
            if (flag2 == 0) {
                flag2 = 1;
                FUNC_00D75();
            }
            FUNC_00128(2);
        }
    }

    FUNC_0A5B7();
    return 6;
}
