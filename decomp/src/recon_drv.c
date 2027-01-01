/* Resident sound-driver initialization and the stdio read front end.
 *
 * Two functions from the main image:
 *   0x1FD15  sound/MIDI/digi driver configuration and initialization
 *   0x02240  fread front end
 *
 * Both are far-call entry points in the original (retf epilogue).  Local
 * variables are scalars only, so no DS-relative scratch buffer is needed.
 */
#include "mom.h"
#include <stdarg.h>

/* Callee not declared in mom.h (it is still a stub in stubs.c). */
void FUNC_203BD(u16 v);

/* Physical address of the far pointer stored at DS:off (offset word first,
 * segment word second), i.e. the model of `les bx, [off]`. */
static unsigned fp_base(u16 off)
{
    return ((unsigned)NRD16((u16)(off + 2)) << 4) + NRD16(off);
}

/* ------------------------------------------------------------------------
 * 0x1FD15 - sound/MIDI/digi driver configuration and initialization.
 *
 * Arguments (far call, [bp+6] .. [bp+0x16]):
 *   a6   music/sound driver selector, stored in DS:0x4D7A (1..10; 9 and 10
 *        take the special resource path at the end)
 *   a8   driver mode word (from DS:0x87F8), 1 and 2 select driver states
 *   aA   music driver I/O base      \
 *   aC   music driver IRQ            > 0xffff keeps the driver default
 *   aE   music driver DMA           /
 *   a10  digi driver selector, stored in DS:0x4D7C
 *   a12  digi driver I/O base       \
 *   a14  digi driver IRQ            > 0xffff keeps the driver default
 *   a16  digi driver DMA           /
 *
 * Returns 1 on every path (the original's only exit sets AX = 1).
 *
 * The function loads the driver modules from SNDDRV.LBX through 0x4F26,
 * registers them with 0x1ED73, fetches their descriptors with 0x1EE9D,
 * applies the I/O overrides (descriptor words +0xC..+0x12), configures the
 * handlers 0x1EEC3 (key 0x65), opens them with 0x1EEC9 (key 0x66), then
 * allocates the driver buffers with 0x486B and starts the driver through
 * 0x203BD.
 *
 * Confidence: medium-high.  The control flow, all comparisons, stores and
 * call arguments are exact; the meanings of the individual descriptor
 * fields and of the driver keys are inferred from the surrounding code.
 *
 * The original reads nine stack words.  The two-argument call at 0x7E0A
 * passes only two and relies on the caller's stack frame above them (the
 * original has no prototype enforcing the count).  The variadic prototype
 * keeps that caller compiling; arguments the caller did not pass are
 * indeterminate, exactly as in the original.
 * --------------------------------------------------------------------- */
u16 FUNC_1FD15(u16 a6, u16 a8, ...)
{
    va_list ap;
    u16 aA, aC, aE, a10, a12, a14, a16;

    u16 si = a6;                 /* driver selector, later the table index */
    u16 di;                      /* digi buffer size */
    u16 flag_music = 0;          /* [bp-8]  : music overrides supplied */
    u16 flag_digi = 0;           /* [bp-0x12]: digi overrides supplied */
    u16 saved_music[3];          /* [bp-0x1C/-0x1E/-0x20] = aA, aC, aE */
    u16 saved_digi[3];           /* [bp-0x2E/-0x30/-0x32] = a12, a14, a16 */
    u16 old_f2_c = 0, old_f2_e = 0, old_f2_10 = 0;   /* [bp-0x22/-0x24/-0x26] */
    u16 old_ee_c = 0, old_ee_e = 0, old_ee_10 = 0;   /* [bp-0x28/-0x2A/-0x2C] */
    u16 parse;                   /* [bp-2]: result of 0x2095D */
    u16 drv_entry;               /* [bp-4] / [bp-6]: SNDDRV entries 0x14/0x15 */

    va_start(ap, a8);
    aA  = (u16)va_arg(ap, int);
    aC  = (u16)va_arg(ap, int);
    aE  = (u16)va_arg(ap, int);
    a10 = (u16)va_arg(ap, int);
    a12 = (u16)va_arg(ap, int);
    a14 = (u16)va_arg(ap, int);
    a16 = (u16)va_arg(ap, int);
    va_end(ap);

    NWR16(0x4d7a, si);
    NWR16(0x4d7c, a10);
    if (NRD16(0x4d7e) != 0) return 1;          /* already initialized */

    /* Capture the I/O overrides (0xffff = keep the driver default). */
    if (!(aA == 0xffff && aC == 0xffff && aE == 0xffff)) {
        flag_music = 1;
        saved_music[0] = aA;
        saved_music[1] = aC;
        saved_music[2] = aE;
    }
    if (!(a12 == 0xffff && a14 == 0xffff && a16 == 0xffff)) {
        flag_digi = 1;
        saved_digi[0] = a12;
        saved_digi[1] = a14;
        saved_digi[2] = a16;
    }

    /* Pick the driver state word DS:0x4D90. */
    if (si == 0 && a10 == 0) {
        NWR16(0x4d90, 0);
        return 1;
    }
    if (si == 1) {
        NWR16(0x4d90, 1);
        goto drivers;
    }
    if (a8 == 1 && a10 == 0) {
        NWR16(0x4d90, 0);
        return 1;
    }
    NWR16(0x4d90, 1);
    if (a8 == 2 && (s16)NRD16(0x4d7a) > 1) {
        NWR16(0x4d90, 2);
    } else if (a10 == 0) {
        NWR16(0x4d90, 0);
        return 1;
    } else {
        NWR16(0x4d90, 1);
    }

drivers:
    /* Driver selectors 4 and 5 are resolved from the BLASTER environment
     * string (0x2095D); it maps to one of drivers 3/4/5. */
    if (NRD16(0x4d7a) == 4 || NRD16(0x4d7a) == 5) {
        parse = FUNC_2095D();
        if (parse == 0) FUNC_20A9F(0);
        /* CS:0x765 jump table (CS base 0x1fc50 -> table at 0x203b5):
         *   {0x1d4, 0x1e1, 0x1df, 0x1ec} -> 0x1fe24, 0x1fe31, 0x1fe2f,
         *   0x1fe3c ; 0x1fe2f is a jump to 0x1fe24. */
        switch (parse - 1) {
        case 0:                       /* 0x1fe24 */
        case 2:                       /* 0x1fe2f -> 0x1fe24 */
            NWR16(0x4d7a, 3); si = 3; break;
        case 1:                       /* 0x1fe31 */
            NWR16(0x4d7a, 4); si = 4; break;
        case 3:                       /* 0x1fe3c */
            NWR16(0x4d7a, 5); si = 5; break;
        }
    }

    /* Load the driver modules from SNDDRV.LBX (even entries = music,
     * odd entries = digi) and keep their far pointers. */
    if ((s16)NRD16(0x4d7a) > 1) {
        u32 p = FUNC_04BFC(FUNC_04F26(0x4da8, (u16)((si - 1) * 2)));
        NWR16(0xa8ec, (u16)(p >> 16));
        NWR16(0xa8ea, (u16)p);
    }
    if ((s16)NRD16(0x4d7c) > 0) {
        u32 p = FUNC_04BFC(FUNC_04F26(0x4da8,
                                     (u16)((NRD16(0x4d7c) - 1) * 2 + 1)));
        NWR16(0xa8e8, (u16)(p >> 16));
        NWR16(0xa8e6, (u16)p);
    }

    FUNC_1EA1F();                     /* reset the dispatch tables */

    /* Register both driver images; the slot numbers land in 0x4D80/0x4D82. */
    if ((s16)NRD16(0x4d7a) > 1)
        NWR16(0x4d80, FUNC_1ED73(NRD16(0xa8ea), NRD16(0xa8ec)));
    if ((s16)NRD16(0x4d7c) > 0)
        NWR16(0x4d82, FUNC_1ED73(NRD16(0xa8e6), NRD16(0xa8e8)));

    if (NRD16(0x4d80) == 0xffff && (s16)NRD16(0x4d7a) > 1) {
        FUNC_1EA6A(0, 0);
        NWR16(0x4d90, 0);
        FUNC_20A9F(1);
    }
    if (NRD16(0x4d82) == 0xffff && (s16)NRD16(0x4d7c) > 0) {
        FUNC_1EA6A(0, 0);
        NWR16(0x4d90, 0);
        FUNC_20A9F(2);
    }

    /* Fetch the key-0x64 descriptor of each registered driver. */
    if ((s16)NRD16(0x4d7a) > 1) {
        u32 p = FUNC_1EE9D(NRD16(0x4d80));
        NWR16(0xa8f4, (u16)(p >> 16));
        NWR16(0xa8f2, (u16)p);
    }
    if ((s16)NRD16(0x4d7c) > 0) {
        u32 p = FUNC_1EE9D(NRD16(0x4d82));
        NWR16(0xa8f0, (u16)(p >> 16));
        NWR16(0xa8ee, (u16)p);
    }

    /* Descriptor type checks: music must be type 3, digi type 2. */
    if (mom_rd16(fp_base(0xa8f2) + 2) != 3 && (s16)NRD16(0x4d7a) > 1) {
        FUNC_1EA6A(0, 0);
        NWR16(0x4d90, 0);
        FUNC_20A9F(3);
    }
    if (mom_rd16(fp_base(0xa8ee) + 2) != 2 && (s16)NRD16(0x4d7c) > 0) {
        FUNC_1EA6A(0, 0);
        NWR16(0x4d90, 0);
        FUNC_20A9F(4);
    }

    /* Patch the I/O overrides into the music descriptor, remembering the
     * old values so they can be restored if configuration fails. */
    if (flag_music) {
        if (aE != 0xffff) {
            old_f2_10 = mom_rd16(fp_base(0xa8f2) + 0x10);
            mom_wr16(fp_base(0xa8f2) + 0x10, saved_music[2]);
        }
        if (aA != 0xffff) {
            old_f2_c = mom_rd16(fp_base(0xa8f2) + 0xc);
            mom_wr16(fp_base(0xa8f2) + 0xc, saved_music[0]);
        }
        if (aC != 0xffff) {
            old_f2_e = mom_rd16(fp_base(0xa8f2) + 0xe);
            mom_wr16(fp_base(0xa8f2) + 0xe, saved_music[1]);
        }
    }
    if (flag_digi) {
        if (a16 != 0xffff) {
            old_ee_10 = mom_rd16(fp_base(0xa8ee) + 0x10);
            mom_wr16(fp_base(0xa8ee) + 0x10, saved_digi[2]);
        }
        if (a12 != 0xffff) {
            old_ee_c = mom_rd16(fp_base(0xa8ee) + 0xc);
            mom_wr16(fp_base(0xa8ee) + 0xc, saved_digi[0]);
        }
        if (a14 != 0xffff) {
            old_ee_e = mom_rd16(fp_base(0xa8ee) + 0xe);
            mom_wr16(fp_base(0xa8ee) + 0xe, saved_digi[1]);
        }
    }

    /* Configure the music driver (key 0x65).  The original passes the four
     * descriptor words +0xC..+0x12 as extra handler arguments; the dispatch
     * model carries only the slot index.  Nonzero AX means configured. */
    if ((s16)NRD16(0x4d7a) > 1) {
        if ((u16)FUNC_1EEC3(NRD16(0x4d80)) == 0) {
            if (flag_music) {
                mom_wr16(fp_base(0xa8f2) + 0x10, old_f2_10);
                mom_wr16(fp_base(0xa8f2) + 0xc, old_f2_c);
                mom_wr16(fp_base(0xa8f2) + 0xe, old_f2_e);
                if ((u16)FUNC_1EEC3(NRD16(0x4d80)) == 0) {
                    FUNC_1EA6A(0, 0);
                    NWR16(0x4d90, 0);
                    FUNC_20A9F(5);
                }
            } else {
                FUNC_1EA6A(0, 0);
                NWR16(0x4d90, 0);
                FUNC_20A9F(6);
            }
        }
    }

    /* Configure the digi driver (same scheme, errors 7/8). */
    if ((s16)NRD16(0x4d7c) > 0) {
        if ((u16)FUNC_1EEC3(NRD16(0x4d82)) == 0) {
            if (flag_digi) {
                mom_wr16(fp_base(0xa8ee) + 0x10, old_ee_10);
                mom_wr16(fp_base(0xa8ee) + 0xc, old_ee_c);
                mom_wr16(fp_base(0xa8ee) + 0xe, old_ee_e);
                if ((u16)FUNC_1EEC3(NRD16(0x4d82)) == 0) {
                    FUNC_1EA6A(0, 0);
                    NWR16(0x4d90, 0);
                    FUNC_20A9F(7);
                }
            } else {
                FUNC_1EA6A(0, 0);
                NWR16(0x4d90, 0);
                FUNC_20A9F(8);
            }
        }
    }

    /* Open the drivers (key 0x66) with the final descriptor words. */
    if ((s16)NRD16(0x4d7c) > 0)
        FUNC_1EEC9(NRD16(0x4d82),
                   mom_rd16(fp_base(0xa8ee) + 0xc),
                   mom_rd16(fp_base(0xa8ee) + 0xe),
                   mom_rd16(fp_base(0xa8ee) + 0x10),
                   mom_rd16(fp_base(0xa8ee) + 0x12));
    if ((s16)NRD16(0x4d7a) > 1)
        FUNC_1EEC9(NRD16(0x4d80),
                   mom_rd16(fp_base(0xa8f2) + 0xc),
                   mom_rd16(fp_base(0xa8f2) + 0xe),
                   mom_rd16(fp_base(0xa8f2) + 0x10),
                   mom_rd16(fp_base(0xa8f2) + 0x12));

    /* Allocate the music driver's work buffer: size = key-0x96 value / 16
     * (+1 paragraph), kept as a far pointer at DS:0x4D88/0x4D8A. */
    {
        u16 lo = (u16)FUNC_1F008(NRD16(0x4d80));
        u16 h = FUNC_0486B((u16)(FUNC_00703((u32)lo, 4) + 1));
        u32 p = FUNC_04BFC(h);
        NWR16(0x4d8a, (u16)(p >> 16));
        NWR16(0x4d88, (u16)p);
    }

    /* Build "FAT.<driver name>" at DS:0xA8FE (the driver name lives at
     * descriptor +4). */
    (void)FUNC_02F79(0xa8fe, 0x4db3);
    (void)FUNC_04EED(0xa8c8, 0, (u16)(NRD16(0xa8f2) + 4), NRD16(0xa8f4));
    (void)FUNC_02F40(0xa8fe, 0xa8c8);

    /* Digi driver buffer: size = key-0x99 value clamped to 0x7D0. */
    di = (u16)FUNC_1F01A(NRD16(0x4d80));
    if (di > 0x7d0) di = 0x7d0;
    if (di != 0) {
        /* FUNC_04BFC(h) is the buffer far pointer (offset 0, segment h); the
         * original passes (slot, offset, segment, size) to the key-0x9A
         * handler, but the dispatch model carries only the slot index. */
        (void)FUNC_0486B((u16)(FUNC_00703((u32)di, 4) + 1));
        FUNC_1F020(NRD16(0x4d80));
    }

    NWR16(0x4d7e, 1);                  /* driver initialized */

    /* 0x14-paragraph block, kept at DS:0xA8DE/0xA8E0. */
    {
        u16 h = FUNC_0486B(0x14);
        u32 p = FUNC_04BFC(h);
        NWR16(0xa8e0, (u16)(p >> 16));
        NWR16(0xa8de, (u16)p);
    }

    if (NRD16(0x4d7a) == 9) {
        drv_entry = FUNC_04F26(0x4da8, 0x14);
        FUNC_203BD(drv_entry);
        while (FUNC_207FD() != 2) { }  /* wait for the driver to go idle */
    }
    if (NRD16(0x4d7a) == 10) {
        drv_entry = FUNC_04F26(0x4da8, 0x15);
        FUNC_203BD(drv_entry);
        while (FUNC_207FD() != 2) { }
    }
    return 1;
}

/* ------------------------------------------------------------------------
 * 0x02240 - fread front end.
 *
 * Arguments: buf (destination near pointer), elem_size, elem_count,
 *            fp (near FILE pointer).
 * Returns the number of complete elements read.
 *
 * size = elem_count * elem_size (32-bit multiply 0x0ABB).  When the product
 * does not fit in 16 bits the original returns 0 (DX <> 0: the DX = 1 path
 * ends in an `or ax,ax; jae` that is always taken).  Otherwise 0x2169 reads
 * `size` bytes into buf and returns the number of bytes left unread, so the
 * element count is (size - left) / elem_size.
 *
 * Confidence: high (short function; the read core 0x2169 is reconstructed
 * in stdio.c and the arithmetic matches fread exactly).
 *
 * Deliberate safety deviation: a null FILE is rejected with 0.  The
 * game-setup path can pass one (0x3209 calls this with a possibly failed
 * file handle) and the original would read through DS:0 and could spin
 * forever; the guard keeps the reconstruction terminating.
 * --------------------------------------------------------------------- */
u16 FUNC_02240(u16 buf, u16 elem_size, u16 elem_count, u16 fp)
{
    u32 total;
    u16 left;

    if (elem_size == 0) return 0;      /* the original checks this first */
    total = FUNC_00ABB(elem_count, elem_size);
    if ((total >> 16) != 0) return 0;
    if (fp == 0) return 0;             /* documented deviation, see above */
    left = FUNC_02169(fp, (u16)total, buf);
    return (u16)((u16)((u16)total - left) / elem_size);
}
