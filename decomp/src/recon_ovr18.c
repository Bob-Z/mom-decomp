/* OVR_00000 - overlay entry 0: the 7 + 7 entry menu/list screen.
 *
 * The OVR_00000 symbol points at 0x2EFE0, but that address is one byte into
 * the instruction `add sp, 6` at 0x2EFDE - the overlay disassembler started
 * decoding mid-instruction, which is where the leading `push es` of the
 * published extract comes from.  The real function entry is 0x2EF41 in the
 * main image (the project's OVR_ALT_2EF41): its prologue allocates the
 * 0x32-byte frame, and the body continues across the load-image boundary
 * into the appended overlay data up to the `retf` at 0x2F535.  This file
 * reconstructs that whole function.
 *
 * Frame slots: the 0x20-byte string at [bp-0x32] overlaps the word at
 * [bp-0x14]; the 8-byte text-style records at [bp-0x12] and [bp-0xa] sit
 * above it.  They are modelled as one synthetic scratch block with exactly
 * the same offsets so the overlap is preserved.
 */
#include "mom.h"

/* Both interior entries (FUNC_0237C = 0x110:0x127c, FUNC_03E5B = 0x110:0x2d5b)
 * are already declared in mom.h.  0x237c takes its input in AX (the original
 * leaves [0x2eb3] there) and returns DX:AX with only AX kept; 0x3e5b is a
 * stack-patching fragment that pops one word and then uses the caller's BP
 * frame.  Register-only inputs are not representable in the flat C model. */

/* Synthetic image block for the bp-relative frame:
 *   [bp-0x32] 0x20-byte string  -> OVR0_STR
 *   [bp-0x14] word             -> OVR0_W14 (last word of the string)
 *   [bp-0x12] 8-byte record     -> OVR0_B12
 *   [bp-0xa]  8-byte record     -> OVR0_B0A
 */
#define OVR0_STR 0xbf80u
#define OVR0_W14 0xbf9eu
#define OVR0_B12 0xbfa0u
#define OVR0_B0A 0xbfa8u

void OVR_00000(void) {
    u16 si, di, v2;

    /* ---- 0x2ef41 prologue half, in the main image ---- */
    FUNC_00615(0x2ea3, 0x21d1, OVR0_B0A, 0x21d1, 8);
    FUNC_00615(0x2eab, 0x21d1, OVR0_B12, 0x21d1, 8);
    NWR16(OVR0_W14, NRD16(0x2eb3));
    di = FUNC_0237C();               /* AX = [0x2eb3] on entry, AX -> DI */
    if (FUNC_03E5B() != 0)
        NWR16(0x8e48, (u16)(FUNC_03E5B() - 1));
    FUNC_015E5(0, 0, NRD16(0x52b8));
    FUNC_015E5(0xa5, 0x11, NRD16(0x8e68));
    FUNC_0088A(5, 5, 0, 0);           /* only two words are pushed */
    FUNC_00D4D(0xf2, 1, NRD16(0x8de2) == 8 ? 0x30ac : 0x30ba);

    /* ---- 0x2efe1: two columns of seven framed rows ---- */
    FUNC_0081C(0xa8, 0x1b, 0xed, 0x2a, 0);
    FUNC_0081C(0xa8, 0x30, 0xed, 0x40, 0);
    FUNC_0081C(0xa8, 0x46, 0xed, 0x56, 0);
    FUNC_0081C(0xa8, 0x5c, 0xed, 0x6c, 0);
    FUNC_0081C(0xa8, 0x72, 0xed, 0x82, 0);
    FUNC_0081C(0xa8, 0x88, 0xed, 0x98, 0);
    FUNC_0081C(0xa8, 0x9e, 0xed, 0xae, 0);
    FUNC_0081C(0xf4, 0x1a, 0x139, 0x2a, 0);
    FUNC_0081C(0xf4, 0x30, 0x139, 0x40, 0);
    FUNC_0081C(0xf4, 0x46, 0x139, 0x56, 0);
    FUNC_0081C(0xf4, 0x5c, 0x139, 0x6c, 0);
    FUNC_0081C(0xf4, 0x72, 0x139, 0x82, 0);
    FUNC_0081C(0xf4, 0x88, 0x139, 0x98, 0);
    FUNC_0081C(0xf4, 0x9e, 0x139, 0xae, 0);

    /* ---- 0x2f15b ---- */
    if (NRD16(0x8de2) == 8 && (s16)NRD16(0x87fc) > 0)
        FUNC_0081C(0xf4, 0xb4, 0x139, 0xc4, 0);
    if ((s16)NRD16(0x8e48) < 0xe)
        FUNC_015E5(0x18, 0xa, NRD16((u16)(0x52c6 + NRD16(0x8e48) * 2)));
    FUNC_00974(3, 0xf, 0);            /* two words pushed */

    /* ---- 0x2f1b9: left column, seven rows ---- */
    for (si = 0; si < 7; si++) {
        if (NRD16((u16)(0x8e0c + si * 2)) != di) {
            FUNC_015E5(0xa9, (u16)(si * 0x16 + 0x1b),
                       NRD16((u16)(0x8e4a + si * 2)));
            FUNC_009F9(3, OVR0_B0A);
            FUNC_00D4D(0xcb, (u16)(si * 0x16 + 0x1f),
                       (u16)(si * 0x16 + 0x2ad0));
            FUNC_009F9(3, OVR0_B12);
            FUNC_00D4D(0xca, (u16)(si * 0x16 + 0x1e),
                       (u16)(si * 0x16 + 0x2ad0));
        } else {
            FUNC_015E5(0xaa, (u16)(si * 0x16 + 0x1c),
                       NRD16((u16)(0x8e4a + si * 2)));
            FUNC_009F9(3, OVR0_B0A);
            FUNC_00D4D(0xcc, (u16)(si * 0x16 + 0x20),
                       (u16)(si * 0x16 + 0x2ad0));
            FUNC_009F9(3, OVR0_B12);
            FUNC_00D4D(0xcb, (u16)(si * 0x16 + 0x1f),
                       (u16)(si * 0x16 + 0x2ad0));
        }
    }

    /* ---- 0x2f2c7: right column, [bp-2] rows ---- */
    v2 = NRD16(0x8de2);
    if ((s16)NRD16(0x87fc) < 1)
        v2 = 7;
    for (si = 0; (s16)si < (s16)v2; si++) {
        if (NRD16((u16)(0x8e1a + si * 2)) != di) {
            FUNC_015E5(0xf5, (u16)(si * 0x16 + 0x1b),
                       NRD16((u16)(0x8e58 + si * 2)));
            FUNC_009F9(3, OVR0_B0A);
            FUNC_00D4D(0x117, (u16)(si * 0x16 + 0x1f),
                       (u16)(si * 0x16 + 0x2b6a));
            FUNC_009F9(3, OVR0_B12);
            FUNC_00D4D(0x116, (u16)(si * 0x16 + 0x1e),
                       (u16)(si * 0x16 + 0x2b6a));
        } else {
            FUNC_015E5(0xf6, (u16)(si * 0x16 + 0x1c),
                       NRD16((u16)(0x8e58 + si * 2)));
            FUNC_009F9(3, OVR0_B0A);
            FUNC_00D4D(0x118, (u16)(si * 0x16 + 0x20),
                       (u16)(si * 0x16 + 0x2b6a));
            FUNC_009F9(3, OVR0_B12);
            FUNC_00D4D(0x117, (u16)(si * 0x16 + 0x1f),
                       (u16)(si * 0x16 + 0x2b6a));
        }
    }

    /* ---- 0x2f3ec: description of the selected entry ---- */
    {
        u16 idx = (u16)(NRD16(0x8e48) * 0x16);
        u16 sel;
        if (NRD16((u16)(idx + 0x2ae4)) != 0xffff &&
            NRD16(0x8de2) == 8 &&
            (s16)NRD16(0x8e48) < 0xe) {
            FUNC_00974(0, 0xf, 0);    /* two words pushed */
            FUNC_009F9(0, OVR0_B12);
            idx = (u16)(NRD16(0x8e48) * 0x16);
            sel = NRD16((u16)(idx + 0x2ae4));
            FUNC_02F79(OVR0_STR, NRD16((u16)(0x1f96 + sel * 2)));
            FUNC_02F40(OVR0_STR, 0x30c9);
            FUNC_00F9F(0xd, 0xb5, OVR0_STR);
            FUNC_009F9(0, OVR0_W14);
            FUNC_00F9F(0xc, 0xb4, OVR0_STR);
        }
    }

    /* ---- 0x2f494 ---- */
    if (NRD16(0x8de2) == 8)
        OVR_01714(NRD16(0x8e48));
    if ((s16)NRD16(0x8e48) >= 0xe)
        return;
    FUNC_00974(4, 0xf, 0);            /* two words pushed */
    FUNC_009F9(4, OVR0_B0A);
    FUNC_00D4D(0x4e, 0x78, (u16)(NRD16(0x8e48) * 0x16 + 0x2ad0));
    FUNC_00D4D(0x4d, 0x78, (u16)(NRD16(0x8e48) * 0x16 + 0x2ad0));
    FUNC_009F9(4, OVR0_B12);
    FUNC_00D4D(0x4d, 0x77, (u16)(NRD16(0x8e48) * 0x16 + 0x2ad0));
}
