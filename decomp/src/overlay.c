/* Overlay (appended EXE) function reconstructions.
 *
 * These live in the Borland overlay segment (linear 0x2efe0+).  The C here
 * follows the same flat-memory convention as the main image; overlay-to-main
 * calls go through the normal FUNC_ stubs/names where known.
 *
 * Confidence: medium - control flow/data refs match disassembly; many
 * callees remain stubs.
 */
#include "mom.h"

/* Overlay-local alternate entry at overlay offset 0x9fb: a stack-patching
 * entry into the overlay's own copy of the 0xEDF append-string tail.  It
 * discards its six word arguments and returns di + si.  (The main-image
 * 0xEFB byte is interior to FUNC_00EDF; see interior.h.)  The stub lives in
 * stubs.c because several overlay batches call it. */

/* main-image callees used here (declared in mom.h when reconstructed) */
/* Overlay-local alternate entry at 0x21d2 (interior of the FILE read
 * core 0x2169): reads through 0xaf3 with the caller's frame.  Its stub now
 * lives in stubs.c because several overlay batches call it. */
void FUNC_00102(void);                                 /* 0x102 */
void FUNC_00C27(u16 a,u16 b);                          /* 0xc27 */
void FUNC_00B14(u16 a);                                /* 0xb14 */
void FUNC_00128(u16 a);                                /* 0x128 */
u16  FUNC_00522(u16 a, u16 b, u16 c);   /* 0x522 */
u16  FUNC_0053F(u16 a, u16 b, u16 c);   /* 0x53f */
void FUNC_0A58B(void);                   /* 0xa58b */
void FUNC_00AB4(void);                   /* 0xab4 */
void FUNC_009F9(u16 a, u16 b);           /* 0x9f9 */
void FUNC_00D75(void);                   /* 0xd75 */
void FUNC_00974(u16 a, u16 b, u16 c);    /* 0x974 */
u16  FUNC_01264(u16 a, u16 b);           /* 0x1264 */
void FUNC_0A55B(u16 a, u16 b, u16 c);    /* 0xa55b */
void FUNC_004BA(void);                   /* 0x4ba */
void FUNC_04020(void);                   /* 0x4020 */
void FUNC_00B22(void);                   /* 0xb22 */
void FUNC_00923(void);                   /* 0x923 */
void FUNC_0A59E(void);                   /* 0xa59e */

/* 0x3e2da (OVR_0F2FA) - setup routine (large straight-line sequence).
 * arg si (bp+6) is stored to DS:0x910e and used for layout.
 */
void OVR_0F2FA(u16 arg) {
    u16 v;
    OVR_11D56();

    NWR16(0x90c8, FUNC_00522(0x3530, 0x0026, NRD16(0x61ae)));
    NWR16(0x90c6, FUNC_0053F(0x3530, 0x0027, NRD16(0x61ae)));
    NWR16(0x90c4, FUNC_0053F(0x3530, 0x0031, NRD16(0x61ae)));
    NWR16(0x90c2, FUNC_0053F(0x3530, 0x0032, NRD16(0x61ae)));

    FUNC_0A58B();
    FUNC_00AB4();
    FUNC_009F9(0, 0x34c9);
    FUNC_00D75();

    NWR16(0x910e, arg);
    FUNC_00974(4, 4, 4);

    v = FUNC_01264(0x00a6, arg);          /* returns layout value */
    /* bp-2 = v, bp-4 = v + 0x21 */
    NWR16(0x9112, 0x0044);
    {
        u16 t = (u16)(0x00c8 - (u16)(v + 0x21));
        NWR16(0x9110, (u16)((s16)t / 2)); /* cdq; sub ax,dx; sar ax,1 */
    }

    FUNC_0A55B(0x0039, 0x01a8, 1);
    /* bp-6 = 0 */
    FUNC_004BA();
    FUNC_04020();
    FUNC_00B22();
    FUNC_00923();
    FUNC_0A59E();
    OVR_11DA0();
}

/* 0x3e2b2 (OVR_0F2D2) - wrapper: set flag=1, call setup */
void OVR_0F2D2(u16 arg) {
    NWR16(0x9114, 1);
    OVR_0F2FA(arg);
}

/* 0x3e2c6 (OVR_0F2E6) - wrapper: set flag=0, call setup */
void OVR_0F2E6(u16 arg) {
    NWR16(0x9114, 0);
    OVR_0F2FA(arg);
}

/* 0x334f1 (OVR_04511) - loop: step si from 0x4b down by 0x19 while >=0 */
void OVR_04511(void) {
    s16 si = 0x4b;
    while (si >= 0) {
        FUNC_00102();
        FUNC_00C27(0x00ff, 0);
        FUNC_00B14((u16)si);
        FUNC_00128(1);
        si = (s16)(si - 0x19);
    }
}

/* 0x334b9 (OVR_044D9) - loop: step si from 0x19 while < 0x65 by 0x19 */
void OVR_044D9(void) {
    s16 si = 0x19;
    while (si < 0x65) {
        FUNC_00102();
        FUNC_00C27(0x00ff, 0);
        FUNC_00B14((u16)si);
        FUNC_00128(1);
        si = (s16)(si + 0x19);
    }
}

/* 0x46a0f (OVR_17A2F) - loop: step si from 0x32 while < 0x65 by 0x32 */
void OVR_17A2F(void) {
    s16 si = 0x32;
    while (si < 0x65) {
        FUNC_00102();
        FUNC_00C27(0x00ff, 0);
        FUNC_00B14((u16)si);
        FUNC_00128(1);
        si = (s16)(si + 0x32);
    }
}

/* 0x46a47 (OVR_17A67) - loop: step si from 0xa while < 0x65 by 0xa */
void OVR_17A67(void) {
    s16 si = 0x0a;
    while (si < 0x65) {
        FUNC_00102();
        FUNC_00C27(0x00ff, 0);
        FUNC_00B14((u16)si);
        FUNC_00128(1);
        si = (s16)(si + 0x0a);
    }
}

/* 0x46a7f (OVR_17A9F) - loop: step si from 5 while < 0x65 by 5 */
void OVR_17A9F(void) {
    s16 si = 5;
    while (si < 0x65) {
        FUNC_00102();
        FUNC_00C27(0x00ff, 0);
        FUNC_00B14((u16)si);
        FUNC_00128(1);
        si = (s16)(si + 5);
    }
}

/* 0x46ab7 (OVR_17AD7) - loop: step si from 0x64 down by 0x32 while >= 0 */
void OVR_17AD7(void) {
    s16 si = 0x64;
    while (si >= 0) {
        FUNC_00102();
        FUNC_00C27(0x00ff, 0);
        FUNC_00B14((u16)si);
        FUNC_00128(1);
        si = (s16)(si - 0x32);
    }
}

/* 0x46aee (OVR_17B0E) - loop: step si from 0x64 down by 2 while >= 0 */
void OVR_17B0E(void) {
    s16 si = 0x64;
    while (si >= 0) {
        FUNC_00102();
        FUNC_00C27(0x00ff, 0);
        FUNC_00B14((u16)si);
        FUNC_00128(1);
        si = (s16)(si - 2);
    }
}

/* 0x33699 (OVR_046B9) - separator builder: increment the counter word at
 * a6 and, when it is above one, append ", " (0x321a) to the string at aA,
 * or " and " (0x332d) when the counter has reached the limit a8. */
void OVR_046B9(u16 a6, u16 a8, u16 aA) {
    u16 v = (u16)(NRD16(a6) + 1);
    NWR16(a6, v);
    if (v != a8) {
        if ((s16)v > 1)
            (void)FUNC_02F40(aA, 0x321a);
    } else {
        if ((s16)v > 1)
            (void)FUNC_02F40(aA, 0x332d);
    }
}

/* 0x33528 (OVR_04548) */
void OVR_04548(void) {
    OVR_ALT_009FB(0x32c3, 0x001a, 0x85b0, 0, 4, 0x000a);
    OVR_ALT_021D2(0x85b0, 4);
}

/* 0x3355b (OVR_0457B) */
void OVR_0457B(void) {
    OVR_ALT_009FB(0x32c3, 0x001d, 0x85b0, 0, 6, 0x000a);
    OVR_ALT_021D2(0x85b0, 6);
}

/* 0x3358e (OVR_045AE) */
void OVR_045AE(void) {
    OVR_ALT_009FB(0x32c3, 0x001e, 0x85b0, 0, 1, 0x000a);
    OVR_ALT_021D2(0x85b0, 1);
}

/* 0x335c1 (OVR_045E1) */
void OVR_045E1(void) {
    OVR_ALT_009FB(0x32c3, 0x001f, 0x85b0, 0, 1, 0x000a);
    OVR_ALT_021D2(0x85b0, 1);
}

/* 0x335f4 (OVR_04614) - fixed-arg wrapper with conditional global set */
void OVR_04614(u16 arg) {
    OVR_ALT_009FB(0x32c3, 0x0020, 0x85b0, 0, 0x000f, 0x000a);
    if (arg != 0)
        NWR16(0x863c, 0x02a1);
    OVR_ALT_021D2(0x85b0, 0x000f);
}

/* 0x33633 (OVR_04653) */
void OVR_04653(void) {
    OVR_ALT_009FB(0x32c3, 0x0021, 0x85b0, 0, 0x0019, 0x000a);
    OVR_ALT_021D2(0x85b0, 0x0019);
}

/* 0x33666 (OVR_04686) */
void OVR_04686(void) {
    OVR_ALT_009FB(0x32c3, 0x0023, 0x85b0, 0, 0x000e, 0x000a);
    OVR_ALT_021D2(0x85b0, 0x000e);
}

/* ================================================================== */
/* Self-contained overlay functions                                   */
/*                                                                    */
/* These bodies use only near (DS-relative) data and far pointers     */
/* stored in near globals; they contain no calls into other segments, */
/* so they can be reconstructed without resolving the overlay's      */
/* cross-segment call targets (still an open problem - see README).   */
/* ================================================================== */

/* Far pointer stored in a pair of near globals: offset first, segment
 * second (the `les bx, ptr [off]` idiom).  Returns the relative-linear
 * base address. */
static unsigned ovr_far_base(u16 off) {
    return ((unsigned)NRD16((u16)(off + 2)) << 4) + NRD16(off);
}

/* Sign-extend a byte to a word (the `cwde` after a byte load). */
static u16 ovr_sx8(u8 v) {
    return (u16)(s16)(s8)v;
}

/* Common preamble of the map-tile query cluster (OVR_0E1FF..OVR_0EA3C):
 *   ax = arg3; imul 0x12c0; bx  = arg3*0x12c0 + [0x89f2] offset
 *   ax = arg2; imul 0x78;   bx += arg2*0x78
 *   ax = arg1; shl ax,1;    bx += arg1*2
 *   ax = es:[bx]                (word tile of the far array at [0x89f2])
 * Every caller then divides AX by 0x2fa and classifies the remainder. */
static u16 ovr_map_tile(u16 a6, u16 a8, u16 aA) {
    u16 bx = (u16)(aA * 0x12c0);
    bx = (u16)(bx + a8 * 0x78);
    bx = (u16)(bx + (a6 << 1));
    return mom_rd16(ovr_far_base(0x89f2) + bx);
}

static u16 ovr_map_mod(u16 a6, u16 a8, u16 aA) {
    return (u16)(ovr_map_tile(a6, a8, aA) % 0x2fa);
}

/* 0x336d8 (OVR_046F8) - empty body. */
void OVR_046F8(void) { }

/* 0x336dd (OVR_046FD) - empty body. */
void OVR_046FD(void) { }

/* 0x3dc65 (OVR_0EC85) - empty body. */
void OVR_0EC85(void) { }

/* 0x4712b (OVR_1814B) - empty body. */
void OVR_1814B(void) { }

/* 0x40d2b (OVR_11D4B) - set the DS:0x352e flag. */
void OVR_11D4B(void) {
    NWR16(0x352e, 1);
}

/* 0x45b69 (OVR_16B89) - clear ten scattered state bytes. */
void OVR_16B89(void) {
    NWR8(0x63b4, 0);
    NWR8(0x6406, 0);
    NWR8(0x6482, 0);
    NWR8(0x6497, 0);
    NWR8(0x64ac, 0);
    NWR8(0x6458, 0);
    NWR8(0x646d, 0);
    NWR8(0x6362, 0);
    NWR8(0x61e2, 0);
    NWR8(0x62fb, 0);
}

/* 0x35100 (OVR_06120) - clear the 0x28 x 0x3c byte block of the far array
 * at [0x89e6] starting at record arg*0x960 (record stride 0x960, row stride
 * 0x3c), and raise the DS:0x9040 flag. */
void OVR_06120(u16 a6) {
    u16 si, cx;
    NWR16(0x9040, 1);
    for (si = 0; si < 0x28; si++) {
        for (cx = 0; cx < 0x3c; cx++) {
            u16 idx = (u16)(a6 * 0x960);
            idx = (u16)(idx + si * 0x3c);
            idx = (u16)(idx + cx);
            FUNC_04744(NRD16(0x89e8), (u16)(NRD16(0x89e6) + idx), 0);
        }
    }
}

/* 0x3ce8e (OVR_0DEAE) - bounds-checked byte store into the 0x28 x 0x3c
 * array at [0x89c6]: record a6 (stride 0x960), row a10 (stride 0x3c),
 * column a8, value aC.  Out-of-range indices are ignored. */
void OVR_0DEAE(u16 a6, s16 a8, s16 a10, u16 aC) {
    u16 idx;
    if (a8 < 0 || a8 >= 0x3c)
        return;
    if (a10 < 0 || a10 >= 0x28)
        return;
    idx = (u16)(a6 * 0x960);
    idx = (u16)(idx + (u16)a10 * 0x3c);
    idx = (u16)(idx + (u16)a8);
    FUNC_04744(NRD16(0x89c8), (u16)(NRD16(0x89c6) + idx), (u8)aC);
}

/* 0x4340e (OVR_1442E) - clear the 0x8a records (stride 0x32, word field at
 * +0x22) of the structure at [0x64b0], then 0xfa bytes at [0x64b4]. */
void OVR_1442E(void) {
    u16 i;
    for (i = 0; i < 0x8a; i++)
        FUNC_04759(NRD16(0x64b2),
                   (u16)(NRD16(0x64b0) + i * 0x32 + 0x22), 0);
    for (i = 0; i < 0xfa; i++)
        FUNC_04744(NRD16(0x64b6), (u16)(NRD16(0x64b4) + i), 0);
}

/* 0x4542b (OVR_1644B) - initialize the structure at [0x61b8]: word 0 is
 * 0x32, the remaining fields listed below are zeroed. */
void OVR_1644B(void) {
    static const u16 zero_fields[] = {
        0x02, 0x08, 0x0e, 0x10, 0x18, 0x1e, 0x24, 0x2c, 0x32,
        0x38, 0x3e, 0x44, 0x4c, 0x50, 0x54, 0x58, 0x5c, 0x60
    };
    u16 i;
    u16 off = NRD16(0x61b8);
    u16 seg = NRD16(0x61ba);
    FUNC_04759(seg, off, 0x32);
    for (i = 0; i < (u16)(sizeof zero_fields / sizeof zero_fields[0]); i++)
        FUNC_04759(seg, (u16)(off + zero_fields[i]), 0);
}

/* 0x45ba0 (OVR_16BC0) - derive three words from the type byte at
 * DS:0x21b + arg1*0x24 and store them at arg2, arg2+2, arg2+4. */
void OVR_16BC0(u16 a6, u16 a8) {
    u16 rec = (u16)(a6 * 0x24);
    u8 type = NRD8((u16)(rec + 0x21b));
    if (type == 2) {
        NWR16(a8, 3);
        NWR16((u16)(a8 + 2), 5);
        NWR16((u16)(a8 + 4), 6);
        return;
    }
    if (type == 3) {
        NWR16(a8, 4);
        NWR16((u16)(a8 + 2), 6);
        NWR16((u16)(a8 + 4), 6);
        return;
    }
    NWR16(a8, type == 1 ? 2 : 1);
    NWR16((u16)(a8 + 2), 5);
    NWR16((u16)(a8 + 4), 6);
}

/* 0x3d6bc (OVR_0E6DC) - search the first 0x1e records (stride 0x30) of the
 * far array at [0x89e2] for one whose first three bytes equal
 * (a6, a8, aA), each byte sign-extended before the word compare. */
u16 OVR_0E6DC(u16 a6, u16 a8, u16 aA) {
    u16 i;
    for (i = 0; i < 0x1e; i++) {
        unsigned base = ovr_far_base(0x89e2) + (u16)(i * 0x30);
        if (ovr_sx8(mom_rd8(base)) == a6 &&
            ovr_sx8(mom_rd8(base + 1)) == a8 &&
            ovr_sx8(mom_rd8(base + 2)) == aA)
            return 1;
    }
    return 0;
}

/* 0x3d718 (OVR_0E738) - search the six 4-byte records of the far array at
 * [0x89da] for one whose first two bytes equal (a6, a8). */
u16 OVR_0E738(u16 a6, u16 a8) {
    u16 i;
    for (i = 0; i < 6; i++) {
        unsigned base = ovr_far_base(0x89da) + (u16)(i * 4);
        if (ovr_sx8(mom_rd8(base)) == a6 &&
            ovr_sx8(mom_rd8(base + 1)) == a8)
            return 1;
    }
    return 0;
}

/* 0x46053 (OVR_17073) - accumulate 2+4+6+... until the 32-bit sum reaches
 * the record's {high at +0x6b60, low at +0x6b5e} value (record a6, stride
 * 0x4c8).  The high words compare signed, the low words unsigned.  When the
 * record's +0x696e byte is positive, ten more steps are added. */
u16 OVR_17073(u16 a6) {
    u16 si = 0, cx = 0;
    s16 sum_hi = 0;
    u16 sum_lo = 0;
    u16 rec = (u16)(a6 * 0x4c8);
    for (;;) {
        u16 target_hi = NRD16((u16)(rec + 0x6b60));
        u16 target_lo = NRD16((u16)(rec + 0x6b5e));
        int cont;
        if ((s16)target_hi > sum_hi)
            cont = 1;
        else if ((s16)target_hi != sum_hi)
            cont = 0;
        else
            cont = target_lo > sum_lo;
        if (!cont)
            break;
        cx++;
        si = (u16)(si + 2);
        {
            u32 sum = ((u32)(u16)sum_hi << 16) | sum_lo;
            sum += (u32)(s32)(s16)si;
            sum_hi = (s16)(sum >> 16);
            sum_lo = (u16)sum;
        }
    }
    if ((s8)NRD8((u16)(rec + 0x696e)) > 0)
        cx = (u16)(cx + 0xa);
    return cx;
}

/* 0x43446 (OVR_14466) - copy four table bytes/words into each 0x4c8-byte
 * record (count at DS:0x87d2): [0x89de] bytes 2/0/1 go to record +0x6932/
 * +0x692e/+0x6930, [0x662c]:0x1e10 goes to +0x6922; the latter is reduced by
 * 0xbb8 when any of the five words at +0x695a..+0x6962 equals 0xb. */
void OVR_14466(void) {
    s16 si = 0;
    while (si < (s16)NRD16(0x87d2)) {
        u16 rec = (u16)((u16)si * 0x4c8);
        u16 off = (u16)(NRD16(0x89de) + (u16)si * 4);
        unsigned base = ((unsigned)NRD16(0x89e0) << 4) + off;
        NWR16((u16)(rec + 0x6932), ovr_sx8(mom_rd8(base + 2)));
        NWR16((u16)(rec + 0x692e), ovr_sx8(mom_rd8(base)));
        NWR16((u16)(rec + 0x6930), ovr_sx8(mom_rd8(base + 1)));
        NWR16((u16)(rec + 0x6922),
              mom_rd16(ovr_far_base(0x662c) + 0x1e10));
        if (NRD16((u16)(rec + 0x695a)) == 0xb ||
            NRD16((u16)(rec + 0x695c)) == 0xb ||
            NRD16((u16)(rec + 0x695e)) == 0xb ||
            NRD16((u16)(rec + 0x6960)) == 0xb ||
            NRD16((u16)(rec + 0x6962)) == 0xb)
            NWR16((u16)(rec + 0x6922),
                  (u16)(NRD16((u16)(rec + 0x6922)) - 0xbb8));
        si++;
    }
}

/* ------------------------------------------------------------------ */
/* Map-tile classifiers: remainder of the tile word modulo 0x2fa      */
/* ------------------------------------------------------------------ */

/* 0x3d1df (OVR_0E1FF) - 1 for remainder 0x62..0xa1. */
u16 OVR_0E1FF(u16 a6, u16 a8, u16 aA) {
    u16 r = ovr_map_mod(a6, a8, aA);
    return (r >= 0x62 && r <= 0xa1) ? 1 : 0;
}

/* 0x3d64c (OVR_0E66C) - range classifier; 1 is excluded first. */
u16 OVR_0E66C(u16 a6, u16 a8, u16 aA) {
    u16 r = ovr_map_mod(a6, a8, aA);
    if (r == 1)
        return 0;
    if (r < 0xa2)
        return 1;
    if (r <= 0xc4 || r >= 0xe9) {
        if (r <= 0x1c3 || r >= 0x1d4) {
            if (r <= 0x1d8 || r >= 0x25a)
                return 0;
        }
    }
    return 1;
}

/* 0x3d75b (OVR_0E77B) - 1 for the single tile ids 0xa3/0xb7/0xb8. */
u16 OVR_0E77B(u16 a6, u16 a8, u16 aA) {
    u16 r = ovr_map_mod(a6, a8, aA);
    return (r == 0xa3 || r == 0xb7 || r == 0xb8) ? 1 : 0;
}

/* 0x3d7a6 (OVR_0E7C6) - 1 inside 0xb8..0xc6, 0xe8..0x103, 0x1d3..0x1d9
 * (open intervals) or at 0x3e8. */
u16 OVR_0E7C6(u16 a6, u16 a8, u16 aA) {
    u16 r = ovr_map_mod(a6, a8, aA);
    if (r > 0xb8 && r < 0xc6)
        return 1;
    if (r > 0xe8 && r < 0x103)
        return 1;
    if (r > 0x1d3 && r < 0x1d9)
        return 1;
    if (r == 0x3e8)
        return 1;
    return 0;
}

/* 0x3d80f (OVR_0E82F) - 1 inside 0xc8..0xe9, 0x1c3..0x1d4, 0x1d8..0x259
 * (open intervals). */
u16 OVR_0E82F(u16 a6, u16 a8, u16 aA) {
    u16 r = ovr_map_mod(a6, a8, aA);
    if (r > 0xc8 && r < 0xe9)
        return 1;
    if (r > 0x1c3 && r < 0x1d4)
        return 1;
    if (r > 0x1d8 && r < 0x259)
        return 1;
    return 0;
}

/* 0x3d870 (OVR_0E890) - 1 inside 1..0xa2, 0xc8..0xe9, 0x1c3..0x1d4,
 * 0x1d8..0x259 (open intervals). */
u16 OVR_0E890(u16 a6, u16 a8, u16 aA) {
    u16 r = ovr_map_mod(a6, a8, aA);
    if (r > 1 && r < 0xa2)
        return 1;
    if (r > 0xc8 && r < 0xe9)
        return 1;
    if (r > 0x1c3 && r < 0x1d4)
        return 1;
    if (r > 0x1d8 && r < 0x259)
        return 1;
    return 0;
}

/* 0x3d8de (OVR_0E8FE) - 1 for 0xa4 or inside 0x102..0x113. */
u16 OVR_0E8FE(u16 a6, u16 a8, u16 aA) {
    u16 r = ovr_map_mod(a6, a8, aA);
    return (r == 0xa4 || (r > 0x102 && r < 0x113)) ? 1 : 0;
}

/* 0x3d929 (OVR_0E949) - 1 for 0xab or inside 0x112..0x124. */
u16 OVR_0E949(u16 a6, u16 a8, u16 aA) {
    u16 r = ovr_map_mod(a6, a8, aA);
    return (r == 0xab || (r > 0x112 && r < 0x124)) ? 1 : 0;
}

/* 0x3d974 (OVR_0E994) - 1 for 0xb1/0xb2/0xa6. */
u16 OVR_0E994(u16 a6, u16 a8, u16 aA) {
    u16 r = ovr_map_mod(a6, a8, aA);
    return (r == 0xb1 || r == 0xb2 || r == 0xa6) ? 1 : 0;
}

/* 0x3d9bf (OVR_0E9DF) - 1 for 0xa5/0xae/0xaf/0xb0 or inside
 * 0x123..0x1c4. */
u16 OVR_0E9DF(u16 a6, u16 a8, u16 aA) {
    u16 r = ovr_map_mod(a6, a8, aA);
    if (r == 0xa5 || r == 0xae || r == 0xaf || r == 0xb0)
        return 1;
    return (r > 0x123 && r < 0x1c4) ? 1 : 0;
}

/* 0x3da1c (OVR_0EA3C) - 1 for 0xa2/0xac/0xad/0xb4 or the tile id 1. */
u16 OVR_0EA3C(u16 a6, u16 a8, u16 aA) {
    u16 r = ovr_map_mod(a6, a8, aA);
    return (r == 0xa2 || r == 0xac || r == 0xad || r == 0xb4 ||
            r == 1) ? 1 : 0;
}

/* 0x3da72 (OVR_0EA92) - classify the raw tile word (no 0x2fa modulo) at
 * (a6,a8,aA) of the map at [0x89f2] into 0/1/3/4.  A signed threshold
 * chain narrows the value, then the 0xa2..0xb8 range goes through a
 * 23-entry jump table (CS-relative in the original). */
u16 OVR_0EA92(u16 a6, u16 a8, u16 aA) {
    static const u8 cls[0x17] = {
        3, 1, 0, 0, 0, 0, 4, 4, 0, 1, 3, 3,
        0, 0, 0, 0, 0, 0, 3, 0, 0, 1, 1
    };
    u16 si = ovr_map_tile(a6, a8, aA);
    s16 s = (s16)si;
    u16 bx;
    if (si == 0)
        return 0;
    if (s >= 0x259)
        return 0;
    if (s == 1)
        return 3;
    if (s < 0xa2)
        return 1;
    if (s > 0x1d8)
        return 1;
    if (s > 0x1d3)
        return 4;
    if (s > 0x1c3)
        return 1;
    if (s > 0x123)
        return 0;
    if (s > 0x112)
        return 1;
    if (s > 0x102)
        return 0;
    if (s > 0xb8)
        return 4;
    bx = (u16)(si - 0xa2);
    if (bx > 0x16)
        return 0;
    return cls[bx];
}

/* 0x3cc2a (OVR_0DC4A) - clear the two 0x28 x 0x3c records at [0x89c6] and
 * stamp a shaded disc: the centre (column, row, record) comes from the first
 * three bytes of the far array at [0x89de] (sign-extended), the three rings
 * are filled with 0xf and the inner/outer 5x5 cells get their shade value
 * through OVR_0DEAE (which also bounds-checks them). */
void OVR_0DC4A(void) {
    u16 rec, row, col;
    s16 i;
    unsigned base = ovr_far_base(0x89c6);
    for (rec = 0; rec < 2; rec++)
        for (row = 0; row < 0x28; row++)
            for (col = 0; col < 0x3c; col++)
                mom_wr8(base + (u16)(rec * 0x960 + row * 0x3c + col), 0);
    {
        unsigned src = ovr_far_base(0x89de);
        rec = ovr_sx8(mom_rd8(src + 2));
        col = ovr_sx8(mom_rd8(src));
        row = ovr_sx8(mom_rd8(src + 1));
    }
    for (i = -1; i <= 1; i++) {
        OVR_0DEAE(rec, (s16)(col + i), (s16)row, 0xf);
        OVR_0DEAE(rec, (s16)(col + i), (s16)(row - 1), 0xf);
        OVR_0DEAE(rec, (s16)(col + i), (s16)(row + 1), 0xf);
    }
    OVR_0DEAE(rec, (s16)(col - 1), (s16)(row - 2), 0x8);
    OVR_0DEAE(rec, (s16)col,       (s16)(row - 2), 0x9);
    OVR_0DEAE(rec, (s16)(col + 1), (s16)(row - 2), 0x1);
    OVR_0DEAE(rec, (s16)(col - 1), (s16)(row + 2), 0x4);
    OVR_0DEAE(rec, (s16)col,       (s16)(row + 2), 0x6);
    OVR_0DEAE(rec, (s16)(col + 1), (s16)(row + 2), 0x2);
    OVR_0DEAE(rec, (s16)(col - 2), (s16)(row - 1), 0x8);
    OVR_0DEAE(rec, (s16)(col - 2), (s16)row,       0xc);
    OVR_0DEAE(rec, (s16)(col - 2), (s16)(row + 1), 0x4);
    OVR_0DEAE(rec, (s16)(col + 2), (s16)(row - 1), 0x1);
    OVR_0DEAE(rec, (s16)(col + 2), (s16)row,       0x2);
    OVR_0DEAE(rec, (s16)(col + 2), (s16)(row + 1), 0x3);
    OVR_0DEAE(rec, (s16)(col - 1), (s16)(row - 1), 0xd);
    OVR_0DEAE(rec, (s16)(col + 1), (s16)(row - 1), 0xe);
    OVR_0DEAE(rec, (s16)(col + 1), (s16)(row + 1), 0x7);
    OVR_0DEAE(rec, (s16)(col - 1), (s16)(row + 1), 0xb);
}

/* 0x3db78 (OVR_0EB98) - average terrain class over the clipped
 * neighbourhood of (a6,a8): OVR_0EBF9 enumerates the cells into a column
 * and a row word array, each cell is classified by OVR_0EA92 and the
 * signed sum is halved (rounding toward zero).  The original keeps both
 * 25-word arrays on the stack; the flat model uses synthetic scratch
 * slots for them, as elsewhere in the reconstruction. */
#define OVR_NB_COL 0xba90u   /* [bp-0x34] column words */
#define OVR_NB_ROW 0xbac2u   /* [bp-0x66] row words    */
u16 OVR_0EB98(u16 a6, u16 a8, u16 aA) {
    u16 n = OVR_0EBF9(a6, a8, aA, OVR_NB_COL, OVR_NB_ROW);
    s16 sum = 0;
    u16 si;
    for (si = 0; (s16)si < (s16)n; si++)
        sum = (s16)(sum + OVR_0EA92(NRD16((u16)(OVR_NB_COL + si * 2)),
                                    NRD16((u16)(OVR_NB_ROW + si * 2)), aA));
    return (u16)(sum / 2);
}

/* Signed minimum (the `cmp ax,[bp-x]; jge` pattern). */
static u16 ovr_min16(u16 a, u16 b) {
    return (s16)a < (s16)b ? a : b;
}

/* 0x3640f (OVR_0742F) - compare record a6 against records 0..a6-1.
 * First builds the 0x14-entry arrays at [bp-0x2a]/[bp-0x52] from record
 * a6's bytes +5.. (into the first) and +0x19.. (into the second), for
 * +4 = count entries; then for every earlier record scans its +5/+0x19
 * byte pairs (bounded by its own +4 count) and returns 1 on the first
 * pair matching an array entry.  The arrays and the count word are kept
 * as one 0x29-word frame to mirror the original stack layout (the
 * original does not bound the count). */
u16 OVR_0742F(u16 a6) {
    u16 frame[0x29];
    u16 *arr_b = &frame[0];      /* [bp-0x52] */
    u16 *arr_a = &frame[0x14];   /* [bp-0x2a] */
    u16 *count = &frame[0x28];   /* [bp-2] */
    u16 cx, si, di;
    *count = ovr_sx8(mom_rd8(ovr_far_base(0x89e2) + (u16)(a6 * 0x30) + 4));
    for (cx = 0; (s16)cx < (s16)*count; cx++) {
        unsigned rec = ovr_far_base(0x89e2) + (u16)(a6 * 0x30);
        arr_a[cx] = ovr_sx8(mom_rd8(rec + 5 + cx));
        arr_b[cx] = ovr_sx8(mom_rd8(rec + 0x19 + cx));
    }
    for (cx = 0; (s16)cx < (s16)a6; cx++) {
        for (si = 0; ; si++) {
            unsigned rec = ovr_far_base(0x89e2) + (u16)(cx * 0x30);
            if ((s16)ovr_sx8(mom_rd8(rec + 4)) <= (s16)si)
                break;
            for (di = 0; (s16)di < (s16)*count; di++) {
                if ((u8)arr_a[di] == mom_rd8(rec + 5 + si) &&
                    (u8)arr_b[di] == mom_rd8(rec + 0x19 + si))
                    return 1;
            }
        }
    }
    return 0;
}

/* 0x424bf (OVR_134DF) - collect the 5 neighbours of (a6,a8) that a map
 * byte at far pointer (a12:a14) marks as non-0xff into the near word
 * arrays aE/a10; returns the count.  aA/aC select the direction: same row
 * (columns left or right, with the top-row special case) or a column
 * above/below.  The five column offsets come from the DS table at
 * 0x3540. */
u16 OVR_134DF(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10,
              u16 a12, u16 a14) {
    u16 l2 = (u16)(a6 * 5);
    u16 l4 = (u16)(a8 * 5);
    u16 cx = 0;
    u16 i;
    unsigned far = ((unsigned)a14 << 4) + a12;
    if (aC == a8) {
        if ((s16)aA < (s16)a6 || (a6 == 0 && aA == 0xb)) {
            for (i = 0; i < 5; i++) {
                u16 tbl = NRD16((u16)(i * 2 + 0x3540));
                u16 row = (u16)((u16)(tbl + l4) * 0x3c);
                if (mom_rd8(far + row + l2) != 0xff) {
                    NWR16((u16)(aE + cx * 2), l2);
                    NWR16((u16)(a10 + cx * 2), (u16)(tbl + l4));
                    cx++;
                }
            }
        } else {
            for (i = 0; i < 5; i++) {
                u16 tbl = NRD16((u16)(i * 2 + 0x3540));
                u16 row = (u16)((u16)(tbl + l4) * 0x3c);
                if (mom_rd8(far + row + l2 + 4) != 0xff) {
                    NWR16((u16)(aE + cx * 2), (u16)(l2 + 4));
                    NWR16((u16)(a10 + cx * 2), (u16)(tbl + l4));
                    cx++;
                }
            }
        }
    } else if ((s16)aC > (s16)a8) {
        for (i = 0; i < 5; i++) {
            u16 tbl = NRD16((u16)(i * 2 + 0x3540));
            u16 row = (u16)((u16)(l4 + 4) * 0x3c);
            u16 col = (u16)(tbl + l2);
            if (mom_rd8(far + row + col) != 0xff) {
                NWR16((u16)(aE + cx * 2), col);
                NWR16((u16)(a10 + cx * 2), (u16)(l4 + 4));
                cx++;
            }
        }
    } else {
        for (i = 0; i < 5; i++) {
            u16 tbl = NRD16((u16)(i * 2 + 0x3540));
            u16 row = (u16)(l4 * 0x3c);
            u16 col = (u16)(tbl + l2);
            if (mom_rd8(far + row + col) != 0xff) {
                NWR16((u16)(aE + cx * 2), col);
                NWR16((u16)(a10 + cx * 2), l4);
                cx++;
            }
        }
    }
    return cx;
}

/* 0x431ea (OVR_1420A) - pairwise metric over the first DS:0x87d2 records
 * (stride 0x4c8): for each pair (di,si), di<si, derives a signed byte from
 * the +0x695a..+0x6962 fields and writes it into the symmetric byte
 * arrays at +0x6a52 and +0x6a82 and clears +0x6db0 for both orders. */
void OVR_1420A(void) {
    u16 di, si;
    NWR16(0x6758, 0);
    for (di = 0; (s16)di < (s16)NRD16(0x87d2); di++) {
        for (si = (u16)(di + 1); (s16)si < (s16)NRD16(0x87d2); si++) {
            u16 rd = (u16)(di * 0x4c8);
            u16 rs = (u16)(si * 0x4c8);
            u16 v2 = NRD16((u16)(rd + 0x6962));
            u16 t = NRD16((u16)(rs + 0x6962));
            u16 v4, v6;
            s16 cx;
            if ((s16)t > (s16)v2)
                v2 = t;
            v4 = (u16)(NRD16((u16)(rd + 0x6960)) +
                       NRD16((u16)(rs + 0x6960)));
            v6 = NRD16((u16)(rd + 0x695e));
            t = NRD16((u16)(rs + 0x695e));
            if ((s16)t > (s16)v6)
                v6 = t;
            if ((s16)v4 > 0 && (s16)v2 > 0)
                cx = (s16)(0u - (u16)((u16)(v4 + v2) * 5));
            else
                cx = (s16)((u16)(v4 * 2) - (u16)(v2 * 3));
            cx = (s16)(cx - (u16)(v6 * 2));
            cx = (s16)(cx + (u16)(ovr_min16(NRD16((u16)(rs + 0x695c)),
                                            NRD16((u16)(rd + 0x695c))) * 2));
            cx = (s16)(cx + (u16)(ovr_min16(NRD16((u16)(rs + 0x695e)),
                                            NRD16((u16)(rd + 0x695e))) * 2));
            cx = (s16)(cx + (u16)(ovr_min16(NRD16((u16)(rs + 0x695a)),
                                            NRD16((u16)(rd + 0x695a))) * 2));
            cx = (s16)(cx + (u16)(ovr_min16(NRD16((u16)(rs + 0x6960)),
                                            NRD16((u16)(rd + 0x6960))) * 2));
            if (cx < -0x5a)
                cx = -0x5a;
            NWR8((u16)(rd + si + 0x6a52), (u8)cx);
            NWR8((u16)(rs + di + 0x6a52), (u8)cx);
            NWR8((u16)(rd + si + 0x6a82), (u8)cx);
            NWR8((u16)(rs + di + 0x6a82), (u8)cx);
            NWR8((u16)(rd + si + 0x6db0), 0);
            NWR8((u16)(rs + di + 0x6db0), 0);
        }
    }
}

/* Cell index of (row,column) in record a6 of the 0x960-byte map at
 * [0x89e6].  All arithmetic is 16-bit, as in the original. */
static u16 ovr_map_byte_addr(u16 a6, u16 row, u16 col) {
    u16 idx = (u16)(a6 * 0x960);
    idx = (u16)(idx + (u16)(row * 0x3c));
    return (u16)(idx + col);
}

/* 0x36759 (OVR_07779) - merge the non-zero values around map cell
 * (a6 record, aA row, a8 column): the cell and its eight neighbours are
 * collected; with none set, the running id at DS:0x9040 is stored and
 * incremented; otherwise the first value wins and every other distinct
 * value is replaced by it in the working array and in the whole record.
 * The cell is then written with the winning value.  All indices wrap at
 * 16 bits, as the original does (no bounds checks). */
void OVR_07779(u16 a6, u16 a8, u16 aA) {
    static const s8 nbr[9][2] = {
        {0, 0}, {-1, -1}, {-1, 0}, {-1, 1}, {0, -1},
        {0, 1}, {1, -1}, {1, 0}, {1, 1}
    };
    u16 arr[16];
    u16 cx = 0;
    u16 i, j;
    unsigned base = ovr_far_base(0x89e6);

    for (i = 0; i < 9; i++) {
        u16 idx = ovr_map_byte_addr(a6, (u16)(aA + (u16)nbr[i][0]),
                                   (u16)(a8 + (u16)nbr[i][1]));
        u8 v = mom_rd8(base + idx);
        if (v != 0)
            arr[cx++] = v;
    }
    if (cx == 0) {
        mom_wr8(base + ovr_map_byte_addr(a6, aA, a8), NRD8(0x9040));
        NWR16(0x9040, (u16)(NRD16(0x9040) + 1));
        return;
    }
    {
        u16 chosen = arr[0];
        for (i = 1; i < cx; i++) {
            u16 v;
            if (arr[i] == chosen)
                continue;
            v = arr[i];
            for (j = i; j < cx; j++)
                if (arr[j] == v)
                    arr[j] = chosen;
            for (j = 0; j < 0x28; j++) {
                u16 k;
                for (k = 0; k < 0x3c; k++) {
                    u16 idx = ovr_map_byte_addr(a6, j, k);
                    if (mom_rd8(base + idx) == v)
                        mom_wr8(base + idx, (u8)chosen);
                }
            }
        }
        mom_wr8(base + ovr_map_byte_addr(a6, aA, a8), (u8)chosen);
    }
}

/* ------------------------------------------------------------------ */
/* OVR_12E94: grid path search with per-cell direction bits           */
/*                                                                    */
/* The 12x8 grid at far pointer (a12:a14) stores a direction mask per  */
/* cell (bits 1/2/4/8 = the four neighbours; 0x10/0x20/0x40/0x80 are  */
/* aliases folded into them on the target cell).  The routine runs a   */
/* Bellman-Ford-style relaxation over the first 0x12 cells using the  */
/* distance byte array at DS:0x91e0 and the parent word array at       */
/* DS:0x92c2, then walks the parent chain from the target back to its  */
/* root and writes the reversed (column,row) steps to the byte arrays  */
/* aE/a10.  Returns the number of steps + 1, or 0 when no path was     */
/* recorded (1 when start == target).                                  */
/* ------------------------------------------------------------------ */

/* The map access with full 16-bit offset wrapping (ES:BX). */
static u8 ovr_far_rd8(u16 off, u16 seg, u16 index) {
    return mom_rd8(((unsigned)seg << 4) + (u16)(off + index));
}

#define OVR_PF_DIST   0x91e0
#define OVR_PF_PARENT 0x92c2
#define OVR_PF_PATH   0x9118

static u8 ovr_pf_dist(u16 i) {
    return NRD8((u16)(OVR_PF_DIST + i));
}

static void ovr_pf_set_dist(u16 i, u8 v) {
    NWR8((u16)(OVR_PF_DIST + i), v);
}

static u16 ovr_pf_parent(u16 i) {
    return NRD16((u16)(OVR_PF_PARENT + (u16)(i * 2)));
}

static void ovr_pf_set_parent(u16 i, u16 v) {
    NWR16((u16)(OVR_PF_PARENT + (u16)(i * 2)), v);
}

static void ovr_pf_relax(u16 cx, u16 nbr, u16 *changed) {
    u16 nd = (u16)(ovr_pf_dist(nbr) + 1);
    if (ovr_pf_dist(cx) > nd) {
        u16 old = ovr_pf_parent(cx);
        ovr_pf_set_parent(cx, nbr);
        ovr_pf_set_dist(cx, (u8)nd);
        if (ovr_pf_parent(cx) != old)
            *changed = 1;
    }
}

static void ovr_pf_cell_fwd(u16 cx, u16 a12, u16 a14, u16 *changed) {
    u16 dir = ovr_far_rd8(a12, a14, cx);
    if (dir & 1)
        ovr_pf_relax(cx, (u16)(cx - 0xc), changed);
    if (dir & 4)
        ovr_pf_relax(cx, (u16)(cx + 0xc), changed);
    if (dir & 8)
        ovr_pf_relax(cx, (u16)(cx + 0xb), changed);
    if (dir & 2)
        ovr_pf_relax(cx, (u16)(cx + 1), changed);
}

static void ovr_pf_cell_bwd(u16 cx, u16 a12, u16 a14, u16 *changed) {
    u16 dir = ovr_far_rd8(a12, a14, cx);
    if (dir & 1)
        ovr_pf_relax(cx, (u16)(cx - 0xc), changed);
    if (dir & 4)
        ovr_pf_relax(cx, (u16)(cx + 0xc), changed);
    if (dir & 8)
        ovr_pf_relax(cx, (u16)(cx - 1), changed);
    if (dir & 2)
        ovr_pf_relax(cx, (u16)(cx + 1), changed);
}

static void ovr_pf_cell_last(u16 cx, u16 a12, u16 a14, u16 *changed) {
    u16 dir = ovr_far_rd8(a12, a14, cx);
    if (dir & 1)
        ovr_pf_relax(cx, (u16)(cx - 0xc), changed);
    if (dir & 4)
        ovr_pf_relax(cx, (u16)(cx + 0xc), changed);
    if (dir & 8)
        ovr_pf_relax(cx, (u16)(cx - 1), changed);
    if (dir & 2)
        ovr_pf_relax(cx, (u16)(cx - 0xb), changed);
}

/* 0x41e74 (OVR_12E94) */
u16 OVR_12E94(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10,
              u16 a12, u16 a14) {
    u16 i, cx, count, t;
    u16 changed;
    u16 bits1, bits4, bits2, bits8;

    if (a6 == aA && a8 == aC) {
        NWR8(aE, (u8)a6);
        NWR8(a10, (u8)a8);
        return 1;
    }
    for (i = 0; i < 0x60; i++)
        NWR16((u16)(OVR_PF_PARENT + (u16)(i * 2)), i);
    for (i = 0; i < 0x60; i++)
        ovr_pf_set_dist(i, 0xff);
    ovr_pf_set_dist((u16)(a8 * 0xc + a6), 0);
    t = (u16)(aC * 0xc + aA);
    {
        u16 v = ovr_far_rd8(a12, a14, t);
        bits1 = (u16)(v & 1);
        bits4 = (u16)(v & 4);
        bits2 = (u16)(v & 2);
        bits8 = (u16)(v & 8);
        if (v & 0x10) v |= 1;
        if (v & 0x40) v |= 4;
        if (v & 0x80) v |= 8;
        if (v & 0x20) v |= 2;
        mom_wr8(((unsigned)a14 << 4) + (u16)(a12 + t), (u8)v);
    }
    changed = 1;
    while (changed) {
        u16 row;
        changed = 0;
        cx = 0;
        for (row = 0; row < 8; row++) {
            u16 k;
            ovr_pf_cell_fwd(cx, a12, a14, &changed);
            cx++;
            for (k = 0; k < 0xa; k++) {
                ovr_pf_cell_bwd(cx, a12, a14, &changed);
                cx++;
            }
            ovr_pf_cell_last(cx, a12, a14, &changed);
            cx++;
        }
    }
    {
        unsigned p = ((unsigned)a14 << 4) + (u16)(a12 + t);
        u8 v = mom_rd8(p);
        v = (u8)((v & 0xfe) + bits1); mom_wr8(p, v);
        v = mom_rd8(p);
        v = (u8)((v & 0xfb) + bits4); mom_wr8(p, v);
        v = mom_rd8(p);
        v = (u8)((v & 0xfd) + bits2); mom_wr8(p, v);
        v = mom_rd8(p);
        v = (u8)((v & 0xf7) + bits8); mom_wr8(p, v);
    }
    count = 0;
    cx = t;
    while (ovr_pf_parent(cx) != cx) {
        NWR16((u16)(OVR_PF_PATH + (u16)(count * 2)), cx);
        cx = ovr_pf_parent(cx);
        count++;
    }
    if (count == 0)
        return 0;
    NWR8(aE, (u8)a6);
    NWR8(a10, (u8)a8);
    for (i = 0; i < count; i++) {
        u16 cell = NRD16((u16)(OVR_PF_PATH +
                               (u16)((u16)(count - 1 - i) * 2)));
        s16 q = (s16)((s16)cell / 12);
        s16 r = (s16)((s16)cell % 12);
        NWR8((u16)(aE + i + 1), (u8)r);
        if (r < 0)
            NWR8((u16)(aE + i + 1), (u8)(r + 0xc));
        NWR8((u16)(a10 + i + 1), (u8)q);
    }
    return (u16)(count + 1);
}

/* 0x33f69 (OVR_04F89) - multiply bytes +6 and +8 of each 0x18-byte record
 * at [0x89d6] by 0x11: `v + (v << 4)`, stored back as a byte. */
void OVR_04F89(void) {
    u16 si;
    for (si = 0; si < 0x66; si++) {
        u16 rec = (u16)(si * 0x18);
        u16 off = NRD16(0x89d6);
        u16 seg = NRD16(0x89d8);
        unsigned p = ((unsigned)seg << 4) + (u16)(off + rec);
        u8 v6 = mom_rd8(p + 6);
        u8 v8 = mom_rd8(p + 8);
        mom_wr8(p + 6, (u8)(v6 + (u8)(v6 << 4)));
        mom_wr8(p + 8, (u8)(v8 + (u8)(v8 << 4)));
    }
}

/* 0x3dbd9 (OVR_0EBF9) - build the 3x3 or 5x5 neighbourhood of (a6,a8)
 * clipped to the 0x28 x 0x3c map: for each row offset -2..2 (rows outside
 * are skipped) the column offsets are -1..1 on the outer rows and -2..2
 * otherwise; the column is wrapped once into [0,0x3c).  Writes the column
 * words to aC and the row words to aE, returns the count.  aA is unused. */
u16 OVR_0EBF9(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE) {
    u16 count = 0;
    s16 cx;
    (void)aA;
    for (cx = -2; cx <= 2; cx++) {
        s16 row = (s16)(u16)(a8 + (u16)cx);
        s16 lo, hi, di;
        if (row < 0 || row >= 0x28)
            continue;
        lo = -2;
        hi = 2;
        if (cx == -2 || cx == 2) {
            lo = -1;
            hi = 1;
        }
        for (di = lo; di <= hi; di++) {
            s16 col = (s16)(u16)(a6 + (u16)di);
            if (col < 0)
                col = (s16)(col + 0x3c);
            if (col >= 0x3c)
                col = (s16)(col - 0x3c);
            NWR16((u16)(aC + count * 2), (u16)col);
            NWR16((u16)(aE + count * 2), (u16)row);
            count++;
        }
    }
    return count;
}

/* 0x439ed (OVR_14A0D) - reset per-record fields: three words at +0x6daa/
 * +0x6dac/+0x6dae, the first DS:0x87d2 +0x6db0 bytes to 0xff, and four
 * words at +0x6db6..+0x6dbc to 0xffff. */
void OVR_14A0D(void) {
    u16 cx, si;
    for (cx = 0; (s16)cx < (s16)NRD16(0x87d2); cx++) {
        u16 rec = (u16)(cx * 0x4c8);
        NWR16((u16)(rec + 0x6daa), 0);
        NWR16((u16)(rec + 0x6dac), 0);
        NWR16((u16)(rec + 0x6dae), 0);
        for (si = 0; (s16)si < (s16)NRD16(0x87d2); si++)
            NWR8((u16)(rec + si + 0x6db0), 0xff);
        NWR16((u16)(rec + 0x6db6), 0xffff);
        NWR16((u16)(rec + 0x6db8), 0xffff);
        NWR16((u16)(rec + 0x6dba), 0xffff);
        NWR16((u16)(rec + 0x6dbc), 0xffff);
    }
}

/* Record base of the 0x4c8-byte records used by the 0x14AA7/0x17073
 * cluster; all field offsets below are relative to it. */
#define OVR_REC6(n) ((u16)((n) * 0x4c8))

/* Copy one of the five 0xD-word lists for table index `di`: two source
 * arrays (bounds at 0x2C2C/0x2C40 indexed by di) and the special word at
 * 0x2C54/0x2C82.  Shared by OVR_04234's five identical blocks. */
static void ovr_select_list(u16 di, u16 dst_a, u16 src_a, u16 dst_b, u16 src_b,
                            u16 dst_special, u16 src_special) {
    u16 si;
    if ((s16)di <= 1)
        return;
    for (si = 0; (s16)si < (s16)NRD16((u16)(di * 2 + 0x2c2c)); si++)
        NWR16((u16)(dst_a + si * 2), NRD16((u16)(si * 2 + src_a)));
    for (si = 0; (s16)si < (s16)NRD16((u16)(di * 2 + 0x2c40)); si++)
        NWR16((u16)(dst_b + si * 2), NRD16((u16)(si * 2 + src_b)));
    if ((s16)NRD16((u16)(di * 2 + 0x2c54)) > 0)
        NWR16(dst_special, NRD16(src_special));
}

/* 0x33214 (OVR_04234) - select a 0x16-byte table record at 0x2AD0 + n*0x16:
 * copy its name to DS:0x6901, its six words to 0x695A..0x6962, flag the
 * 0x12 bytes at 0x6964 matching its last word, then rebuild the five
 * 0xD-word lists at 0x8A42.. from the 0x2C.. tables. */
void OVR_04234(u16 a6) {
    u16 rec = (u16)(a6 * 0x16);
    u16 si;
    NWR8(0x6900, (u8)a6);
    NWR16(0x695a, NRD16((u16)(rec + 0x2ade)));
    NWR16(0x695c, NRD16((u16)(rec + 0x2adc)));
    NWR16(0x695e, NRD16((u16)(rec + 0x2ae2)));
    NWR16(0x6960, NRD16((u16)(rec + 0x2ada)));
    NWR16(0x6962, NRD16((u16)(rec + 0x2ae0)));
    for (si = 0; si < 0x12; si++)
        NWR8((u16)(0x6964 + si),
             NRD16((u16)(rec + 0x2ae4)) == si ? 1 : 0);
    for (si = 0; si < 0xd; si++) {
        NWR16((u16)(0x8a42 + si * 2), 0);
        NWR16((u16)(0x8a5c + si * 2), 0);
        NWR16((u16)(0x8a76 + si * 2), 0);
        NWR16((u16)(0x8a90 + si * 2), 0);
        NWR16((u16)(0x8aaa + si * 2), 0);
    }
    ovr_select_list(NRD16(0x695a), 0x8a42, 0x2c6a, 0x8a56, 0x2c7e, 0x8a5a, 0x2c82);
    ovr_select_list(NRD16(0x695c), 0x8a5c, 0x2c84, 0x8a70, 0x2c98, 0x8a74, 0x2c9c);
    ovr_select_list(NRD16(0x695e), 0x8a76, 0x2c9e, 0x8a8a, 0x2cb2, 0x8a8e, 0x2cb6);
    ovr_select_list(NRD16(0x6960), 0x8a90, 0x2cb8, 0x8aa4, 0x2ccc, 0x8aa8, 0x2cd0);
    ovr_select_list(NRD16(0x6962), 0x8aaa, 0x2cd2, 0x8abe, 0x2ce6, 0x8ac2, 0x2cea);
    (void)FUNC_02F79(0x6901, (u16)(rec + 0x2ad0));
}

/* 0x43a87 (OVR_14AA7) - per-record re-init: movement allowance from the
 * five +0x695a..+0x6962 words (plus 5 when +0x696e is set, doubled), then
 * 32-bit steps until OVR_17073's triangular search reaches it, and a long
 * list of constant field resets. */
void OVR_14AA7(void) {
    u16 si;
    for (si = 0; (s16)si < (s16)NRD16(0x87d2); si++) {
        u16 rec = OVR_REC6(si);
        u16 di = 0;
        u16 i;
        if (NRD8((u16)(rec + 0x6971)) == 1)
            NWR16((u16)(rec + 0x6924), 0x0a);
        else
            NWR16((u16)(rec + 0x6924), 0);
        di = (u16)(di + NRD16((u16)(rec + 0x695a)));
        di = (u16)(di + NRD16((u16)(rec + 0x695c)));
        di = (u16)(di + NRD16((u16)(rec + 0x695e)));
        di = (u16)(di + NRD16((u16)(rec + 0x6960)));
        di = (u16)(di + NRD16((u16)(rec + 0x6962)));
        if (NRD8((u16)(rec + 0x696e)) != 0)
            di = (u16)(di + 5);
        di = (u16)(di + di);
        NWR16((u16)(rec + 0x6956), 0);
        NWR16((u16)(rec + 0x6b60), 0);
        NWR16((u16)(rec + 0x6b5e), 0);
        while ((s16)NRD16((u16)(rec + 0x6956)) < (s16)di) {
            u16 lo = NRD16((u16)(rec + 0x6b5e));
            NWR16((u16)(rec + 0x6b5e), (u16)(lo + 1));
            if (lo == 0xffff)
                NWR16((u16)(rec + 0x6b60), (u16)(NRD16((u16)(rec + 0x6b60)) + 1));
            NWR16((u16)(rec + 0x6956), OVR_17073(si));
        }
        NWR16((u16)(rec + 0x6b62), 0);
        NWR16((u16)(rec + 0x6b5c), 0);
        NWR16((u16)(rec + 0x6b5a), 0);
        NWR8((u16)(rec + 0x692c), 0x21);
        NWR8((u16)(rec + 0x692b), 0x21);
        NWR8((u16)(rec + 0x692a), 0x22);
        NWR8((u16)(rec + 0x6c38), 3);
        NWR16((u16)(rec + 0x6952), 0);
        NWR16((u16)(rec + 0x694e), 0);
        for (i = 0x6d82; i <= 0x6d95; i++)
            NWR8((u16)(rec + i), 0);
        NWR16((u16)(rec + 0x6928), 0);
        NWR8((u16)(rec + 0x6d98), 0);
        NWR16((u16)(rec + 0x6958), 2);
        NWR16((u16)(rec + 0x6a20), 0xffff);
        NWR16((u16)(rec + 0x6a22), 0xffff);
        NWR16((u16)(rec + 0x6a24), 0xffff);
        NWR16((u16)(rec + 0x6a26), 0xffff);
        for (i = 0; i < 6; i++)
            NWR16((u16)(rec + i * 0x1c + 0x6976), 0xffff);
    }
}
