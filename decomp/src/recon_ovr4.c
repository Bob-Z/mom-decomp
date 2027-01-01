/* Overlay function reconstructions, fifth batch (see recon_ovr.c for the
 * conventions).  Same flat-memory model: NRD16/NWR16 are DS-relative
 * accesses, unresolved cross-segment callees are only declared here. */
#include "mom.h"

void OVR_14DDE(void);            /* 0x43dbe */
void OVR_157C6(void);            /* 0x447a6 */

/* 0x43080 (OVR_140A0) - for every record index di in 1..[0x87D2)-1 and every
 * column si in 0..12, copy five words: the source rows at 0x2C6A/0x2C84/
 * 0x2C9E/0x2CB8/0x2CD2 (stride 0x1A between rows, si*2 within a row) go to
 * the destination rows at 0x8A42/0x8A5C/0x8A76/0x8A90/0x8AAA offset by
 * di*0x82 + si*2.  Then run the 0x157C6 pipeline and clear the byte at
 * 0x843C and the word at 0x8130. */
void OVR_140A0(void) {
    u16 di;
    u16 si;
    u16 idx;
    u16 src;

    OVR_14DDE();
    for (di = 1; (s16)di < (s16)NRD16(0x87d2); di++) {
        for (si = 0; (s16)si < 0xd; si++) {
            src = (u16)(si << 1);
            idx = (u16)((u16)((s16)di * (s16)0x82) + src);
            NWR16((u16)(idx - 0x75be), NRD16((u16)(0x2c6a + src)));
            NWR16((u16)(idx - 0x75a4), NRD16((u16)(0x2c84 + src)));
            NWR16((u16)(idx - 0x758a), NRD16((u16)(0x2c9e + src)));
            NWR16((u16)(idx - 0x7570), NRD16((u16)(0x2cb8 + src)));
            NWR16((u16)(idx - 0x7556), NRD16((u16)(0x2cd2 + src)));
        }
    }
    OVR_157C6();
    NWR8(0x843c, 0);
    NWR16(0x8130, 0);
}
