/* 0x136B9 - 32-bit LFSR pseudo-random generator.
 *
 * The state lives in the code segment at CS:0x9e5 (low word) / CS:0x9e7
 * (high word), modelled through the shared `dispatch_cs` CS data area.
 *
 * Each call advances the state by 9 LFSR steps and returns
 * (state_low & 0x3ff) reduced modulo `max` (max is forced to 1 when 0).
 * One step shifts the 32-bit state right by one, feeding back
 *     bit0 of [low ^ (state>>1) ^ (state>>2) ^ (state>>4) ^ (state>>6)
 *              ^ (high >> 15)]
 * i.e. taps at bits 31, 6, 4, 2, 1 and 0.  An all-zero state would lock up,
 * so it is replaced by 0x30be.
 */
#include "mom.h"

#define RNG_CS(off) dispatch_cs[(off) / 2]

u16 FUNC_136B9(u16 max)
{
    u16 si = RNG_CS(0x9e5);
    u16 di = RNG_CS(0x9e7);
    u16 ax;
    int n;

    if (max == 0) max = 1;
    for (n = 0; n < 9; ++n) {
        u32 s = ((u32)di << 16) | si;
        u16 fb;
        /* ax = low ^ (state>>1) ^ (state>>2) ^ (state>>4) ^ (state>>6) */
        ax = (u16)(si ^ (s >> 1) ^ (s >> 2) ^ (s >> 4) ^ (s >> 6));
        ax ^= (u16)(di >> 15);          /* xor al, dh */
        fb = (u16)(ax & 1);
        /* 32-bit shift right, injecting the feedback bit at bit 31 */
        {
            u16 new_di = (u16)((di >> 1) | (fb << 15));
            u16 new_si = (u16)((si >> 1) | ((di & 1) << 15));
            di = new_di;
            si = new_si;
        }
    }
    if (si == 0 && di == 0) si = 0x30be;
    RNG_CS(0x9e5) = si;
    RNG_CS(0x9e7) = di;

    ax = (u16)(si & 0x3ff);
    while (ax >= max) ax = (u16)(ax - max);
    return ax;
}
