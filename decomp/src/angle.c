/* 0x13937-0x13B58 - angle / direction helpers.
 *
 * A direction is encoded as an 8-byte-independent angle in [0, 0x168)
 * (0x168 = "360 degrees", 0x5a = "90 degrees", 0xb4 = "180 degrees").
 *
 * FUNC_13990 turns a ratio into an angle index by searching monotonic
 * threshold tables in the code segment (CS base 0x13740):
 *   cs:0x08  22 bytes   ratio < 0x67
 *   cs:0x1e  23 bytes   0x67 <= ratio < 0x100 (result biased by 0x16)
 *   cs:0xe9  22 words   0x100 <= ratio < 0x25b (result biased by 0x2d)
 *   cs:0x115 23 words   ratio >= 0x25b (result biased by 0x43)
 * The code-segment data area is modelled as a byte array so both byte and
 * word tables can be represented; trig_cs_load() copies the real tables out
 * of the loaded MAGIC.EXE image.
 *
 * FUNC_13937 wraps FUNC_13990 with the four sign quadrants; FUNC_13A3D and
 * FUNC_13ACB are the cosine/sine-like component lookups (fractional values
 * multiplied by a scale, high word of the product returned).
 */
#include "mom.h"

u8 trig_cs[0x400];

#define TB(off) trig_cs[off]
#define TW(off) ((u16)(trig_cs[off] | ((u16)trig_cs[off + 1] << 8)))

/* Copy the code-segment data area of this module from the image. */
void trig_cs_load(void)
{
    unsigned i;
    for (i = 0; i < sizeof(trig_cs); ++i) trig_cs[i] = mom_rd8(0x13740u + i);
}

/* Count entries <= value in a monotonic table, starting at `start` and
 * biasing the result by `bias` (mirrors the DI/DEC DI idiom in the original). */
static u16 angle_search(u16 off, u16 count, u16 value, int wide,
                        u16 start, u16 bias)
{
    u16 i, di = start;
    for (i = 0; i < count; ++i) {
        u16 v = wide ? TW((u16)(off + 2 * i)) : TB((u16)(off + i));
        if (value < v) break;          /* cmp value,entry ; jb -> stop */
        ++di;
    }
    return (u16)(di - 1 + bias);
}

/* 0x13990 - ratio -> angle index.  AX is the numerator (callers zero DX),
 * BX the denominator; the numerator is shifted left 8 bits before dividing. */
u16 FUNC_13990(u16 num, u16 den)
{
    u16 q;
    if (den == 0) return 0x5a;
    q = (u16)(((u32)num << 8) / den);
    if (q & 0xff00) {
        if (q >= 0x25b) return angle_search(0x115, 0x17, q, 1, 0, 0x43);
        return angle_search(0xe9, 0x16, q, 1, 0, 0x2d);
    }
    if ((q & 0xff) >= 0x67)
        return angle_search(0x1e, 0x17, q & 0xff, 0, 0x16, 0);
    return angle_search(0x08, 0x16, q & 0xff, 0, 0, 0);
}

/* 0x13937 - angle of the vector (x=BX, y=AX) in [0,0x168). */
u16 FUNC_13937(s16 x, s16 y)
{
    if (x >= 0) {
        if (y >= 0) return FUNC_13990((u16)y, (u16)x);
        return (u16)(0x168 - FUNC_13990((u16)(-y), (u16)x));
    }
    if (y < 0)
        return (u16)(FUNC_13990((u16)(-y), (u16)(-x)) + 0xb4);
    return (u16)(0xb4 - FUNC_13990((u16)y, (u16)(-x)));
}

/* fractional table lookup: (u16)(entry * |scale| >> 16), with the sign of
 * scale and the table's quadrant flag applied by the caller. */
static s16 angle_component(u16 entry, s16 scale, u16 invert)
{
    s16 r = (s16)(((u32)entry * (u16)(scale < 0 ? -scale : scale)) >> 16);
    if (scale < 0) r = (s16)-r;
    if (invert) r = (s16)-r;
    return r;
}

/* 0x13A3D - cosine-like component: 0 -> +scale, 0xb4 -> -scale. */
s16 FUNC_13A3D(u16 angle, s16 scale)
{
    u16 si, invert;
    if (angle < 0x5b)        { si = angle;            invert = 0; }
    else if (angle < 0xb5)   { si = (u16)(0xb4 - angle); invert = 1; }
    else if (angle < 0x10f)  { si = (u16)(angle - 0xb4); invert = 1; }
    else                     { si = (u16)(0x168 - angle); invert = 0; }

    if (si == 0) return invert ? (s16)(-scale) : scale;
    return angle_component(TW((u16)(0x143 + 2 * (si - 1))), scale, invert);
}

/* 0x13ACB - sine-like component: 0x5a -> +scale, 0x10e -> -scale. */
s16 FUNC_13ACB(u16 angle, s16 scale)
{
    u16 si, invert;
    if (angle < 0x5b)        { si = angle;            invert = 0; }
    else if (angle < 0xb5)   { si = (u16)(0xb4 - angle); invert = 0; }
    else if (angle < 0x10f)  { si = (u16)(angle - 0xb4); invert = 1; }
    else                     { si = (u16)(0x168 - angle); invert = 1; }

    if (si == 0x5a) return invert ? (s16)(-scale) : scale;
    return angle_component(TW((u16)(0x35 + 2 * si)), scale, invert);
}
