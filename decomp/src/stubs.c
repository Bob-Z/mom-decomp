/* Placeholder bodies for functions that are referenced by reconstructed
 * code but not yet decompiled.  Kept separate so they are easy to find and
 * replace as work proceeds through out/MAGIC.skeletons.c. */
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "mom.h"
#include "platform_sdl.h"
#ifdef MOM_USE_SDL2
#include <SDL2/SDL.h>
#endif
#include <stdlib.h>


/* Last-call recorders: let the wrapper reconstructions be validated
 * before the output cores themselves are decompiled. */
u16 stub_9958_args[4], stub_9958_calls;
void FUNC_09958(u16 a, u16 b, u16 c, u16 d) {
    stub_9958_args[0] = a; stub_9958_args[1] = b;
    stub_9958_args[2] = c; stub_9958_args[3] = d;
    stub_9958_calls++;
}
u16 stub_56c_args[3], stub_56c_calls;
/* 0x56c is reconstructed in runtime.c; it keeps recording its arguments
 * here so the 0x5c3/0x5d2 wrapper tests stay valid. */
u32 FUNC_0056C(u16 a, u16 b, u16 c);
/* 0x45e4: the real body appends CR LF CR LF '$' to the message, prints it
 * with INT 21h/AH=09 and terminates via INT 21h/AH=4C.  The host stub records
 * the message instead of exiting so the error paths stay testable. */
char stub_fatal_message[160];
void FUNC_045E4(u16 message) {
    u16 i = 0;
    u8 c;
    while (i < 159 && (c = NRD8((u16)(message + i))) != 0) {
        stub_fatal_message[i] = (char)c;
        ++i;
    }
    stub_fatal_message[i] = 0;
}

/* Callees of the 0x43d6 missing-game-file report. */

/* ---- exec path ---- */
/* 0xd7e (resolve_program_path) is implemented in runtime.c */

/* DS:507e points at a single `retf` in this build. */
void pre_exec_hook(void) { }
void wiz_pre_exec_hook(void) { }   /* 0x85AC far hook, a retf stub in the image */
/* 0x20831 - release overlay/resource driver state (EMS/file handles). */
void FUNC_20831(void) {
    if (NRD16(0x4D7E) == 0) return;
    if (NRD16(0x4D7A) == 0 || NRD16(0x4D90) == 0) return;
    if (NRD16(0x4D7A) == 1) {
        if (NRD16(0x4D82) == 0xFFFF) return;
        return;
    }
    if (NRD16(0x4D84) != 0xFFFEu) {
        if ((u16)FUNC_1F056(NRD16(0x4D80)) == 1)
            (void)FUNC_1F04A(NRD16(0x4D80));
        (void)FUNC_1F014(NRD16(0x4D80));
        NWR16(0x4D84, 0xFFFEu);
    }
}

/* 0x7606 - free EMS/resource handles in the 12-byte record table. */
void FUNC_07606(void) {
    u16 i;
    for (i = 0; (s16)i < (s16)NRD16(0x4102); i++)
        FUNC_0629E(NRD16((u16)(0xA5FCu + (u16)(i * 12u))));
    if (NRD16(0xA5E2) != 0)
        FUNC_0629E(NRD16(0xA5E2));
}

/* Callees of the 0x3209 game-setup driver (not yet decompiled). */
void FUNC_21844(void) { }
// FUNC_07D6D reconstructed in game_init.c
void FUNC_21C30(u16 v) { (void)v; }
/* FUNC_0BE7A reconstructed in game_init.c */
void FUNC_21C60(void) { }
void FUNC_21CD5(void) { }
/* 0x203BD - overlay/resource file load path (large; mechanical reconstruction).
 * Signature in C kept as void(u16) to match the stub; original returns via
 * AX in some paths but callers here do not consume it.
 * Dispatch (FUNC_1Fxxx) calls are invoked with the index arg only, matching
 * the simplified C prototypes in this codebase. */
void FUNC_203BD(u16 v) {
    u16 si = v;
    u16 di;
    u16 w; /* bp-2 */

    if (NRD16(0x4D7E) == 0 || NRD16(0x4D90) == 0) {
fail1:
        /* original sets ax=1 then falls to epilogue */
        return;
    }

    if (NRD16(0x4D90) != 2)
        goto mode1;

    /* mode 2 */
    if (FUNC_04719(si, 0) != 0xDEAFu) {
        (void)FUNC_1EA6A(0, 0);
        FUNC_20A9F(9);
    }

    di = FUNC_04719(si, 2);
    si++;
    if (di != 1)
        goto not1;

    if ((s16)NRD16(0x4D7A) < 2)
        goto fail1;

    FUNC_20831();
    {
        u32 p = FUNC_04BFC(si);
        NWR16(0xA8FA, (u16)p);
        NWR16(0xA8FC, (u16)(p >> 16));
    }
    if ((NRD16(0xA8FA) | NRD16(0xA8FC)) == 0) {
        (void)FUNC_1EA6A(0, 0);
        FUNC_20A9F(10);
    }

    /* FUNC_1F00E originally takes 8 args (4D80, A8FA,A8FC, 0, 4D88,4D8A, 0,0). */
    NWR16(0x4D84, (u16)FUNC_1F00E(NRD16(0x4D80)));
    if (NRD16(0x4D84) == 0xFFFFu)
        FUNC_20A9F(11);

    if (NRD16(0x4D7A) == 10)
        goto after_loop;

    /* open path/name table and stream entries */
    NWR16(0xA90E, FUNC_0607D(0xA8FE, 0x4DB8));
    for (;;) {
        w = (u16)FUNC_1F026(NRD16(0x4D80));
        if (w == 0xFFFFu) break;
        {
            u32 ptrv = FUNC_1FC56(NRD16(0xA90E), (u16)(w >> 8), (u16)(w & 0xFFu));
            NWR16(0xA8E2, (u16)ptrv);
            NWR16(0xA8E4, (u16)(ptrv >> 16));
        }
        if ((NRD16(0xA8E2) | NRD16(0xA8E4)) != 0) {
            (void)FUNC_1F02C(NRD16(0x4D80)); /* original: (4D80, w>>8, w&0xff, ptr_lo, ptr_hi) */
        } else {
            (void)FUNC_1EA6A(0, 0);
            FUNC_20A9F(12);
        }
    }
    if (NRD16(0xA90E) != 0)
        FUNC_06168(); /* original passed A90E */

after_loop:
    (void)FUNC_1F044(NRD16(0x4D80)); /* original: (4D80, 4D84) */
    goto mode1;

not1:
    if (di == 2) {
        if (NRD16(0x4D7C) == 0)
            goto fail1;

        {
            u32 p = FUNC_04BFC(si);
            NWR16(0xA8F6, (u16)p);
            NWR16(0xA8F8, (u16)(p >> 16));
        }
        if ((NRD16(0xA8F6) | NRD16(0xA8F8)) == 0) {
            (void)FUNC_1EA6A(0, 0);
            FUNC_20A9F(13);
        }

        if (FUNC_04719((u16)(si - 1), 4) != 0xDEADu) {
            if (NRD16(0x4D82) != 0xFFFFu && (s16)NRD16(0x4D7C) > 0)
                (void)FUNC_1EFDE(NRD16(0x4D82));
            FUNC_04759((u16)(si - 1), 4, 0xDEADu);
            /* FUNC_1EFCC originally (4D82, A8F6,A8F8, 0xFFFF) */
            (void)FUNC_1EFCC(NRD16(0x4D82));
        }
        /* FUNC_1EFC6 originally (4D82, A8F6,A8F8, 0xFFFF) */
        (void)FUNC_1EFC6(NRD16(0x4D82));
        (void)FUNC_1EFD8(NRD16(0x4D82));
        goto mode1;
    } else {
        FUNC_20A9F(14);
        goto mode1;
    }

mode1:
    if (NRD16(0x4D90) != 1)
        return;

    if (NRD16(0x4D7C) == 0)
        goto fail1;

    if (FUNC_04719(si, 0) != 0xDEAFu) {
        (void)FUNC_1EA6A(0, 0);
        FUNC_20A9F(15);
    }

    di = FUNC_04719(si, 2);
    si++;
    if (di != 2)
        return;

    {
        u32 p = FUNC_04BFC(si);
        NWR16(0xA8F6, (u16)p);
        NWR16(0xA8F8, (u16)(p >> 16));
    }
    if ((NRD16(0xA8F6) | NRD16(0xA8F8)) == 0) {
        (void)FUNC_1EA6A(0, 0);
        FUNC_20A9F(16);
    }

    if (FUNC_04719((u16)(si - 1), 4) != 0xDEADu) {
        if (NRD16(0x4D82) != 0xFFFFu && (s16)NRD16(0x4D7C) > 0)
            (void)FUNC_1EFDE(NRD16(0x4D82));
        (void)FUNC_1EFCC(NRD16(0x4D82));
        FUNC_04759((u16)(si - 1), 4, 0xDEADu);
    }
    (void)FUNC_1EFC6(NRD16(0x4D82));
    (void)FUNC_1EFD8(NRD16(0x4D82));
    return;
}
void FUNC_21800(u16 v) { (void)v; }
u16 FUNC_0422E(void) {
#ifdef MOM_USE_SDL2
    /* Poll/wait for input while keeping the SDL window alive. */
    for (;;) {
        u16 k;
        FUNC_03FDF(); /* pumps SDL, updates mouse globals, presents */
        if (mom_sdl_should_quit()) return 0xffff;
        k = mom_sdl_poll_key();
        if (k) return k;
        if (FUNC_145B5()) return 1;           /* mouse click event */
        if (NRD16(0x43a2)) return 1;          /* mouse button held */
    }
#else
    return 0;
#endif
}

u16 FUNC_0277A(u16 dst, u16 src, u16 len) {
    (void)dst; (void)src; (void)len;
    /* 0x277a - unresolved FILE-table entry; not a standalone function prologue in disasm. */
    return 0;
}




/* The two big event loops (not reconstructed yet): record and return. */
u16 stub_event_main_calls, stub_event_alt_calls;
u16 stub_event_main_result = 0x1111, stub_event_alt_result = 0x2222;
u16 FUNC_14DAE(void) {
    stub_event_main_calls++;
#ifdef MOM_USE_SDL2
    /* Minimal SDL event-loop shim: pump, handle input, keep window alive.
     * Returns 0 on idle timeout so callers can run periodic work. */
    {
        int i;
        static u16 prev_buttons;
        for (i = 0; i < 10; i++) {
            u16 k, buttons, click;
            FUNC_03FDF();
            if (mom_sdl_should_quit()) { mom_sdl_shutdown(); exit(0); }
            k = mom_sdl_poll_key();
            if (k) { NWR16(0x43b4, k); return k; }
            buttons = NRD16(0x43a2);
            click = FUNC_145B5();
            if (click || (buttons && !prev_buttons)) { prev_buttons = buttons; return 1; }
            prev_buttons = buttons;
            SDL_Delay(10);
        }
        return 0;
    }
#else
    return stub_event_main_result;
#endif
}
u16 FUNC_16026(void) {
    stub_event_alt_calls++;
#ifdef MOM_USE_SDL2
    /* Minimal SDL event-loop shim: pump, handle input, keep window alive.
     * Returns 0 on idle timeout so callers can run periodic work. */
    {
        int i;
        static u16 prev_buttons;
        for (i = 0; i < 10; i++) {
            u16 k, buttons, click;
            FUNC_03FDF();
            if (mom_sdl_should_quit()) { mom_sdl_shutdown(); exit(0); }
            k = mom_sdl_poll_key();
            if (k) { NWR16(0x43b4, k); return k; }
            buttons = NRD16(0x43a2);
            click = FUNC_145B5();
            if (click || (buttons && !prev_buttons)) { prev_buttons = buttons; return 1; }
            prev_buttons = buttons;
            SDL_Delay(10);
        }
        return 0;
    }
#else
    return stub_event_alt_result;
#endif
}

u16 stub_a5f1_args[5];
void FUNC_0A5F1(u16 a6, u16 a8, u16 aa, u16 ac, u16 ae) {
    stub_a5f1_args[0]=a6; stub_a5f1_args[1]=a8; stub_a5f1_args[2]=aa;
    stub_a5f1_args[3]=ac; stub_a5f1_args[4]=ae;
}

/* ---- load-game menu (0x37EA / 0x3CBA) callees ---------------------- */
/* The 0x218xx/0x21cd0 entries live in a driver area that is loaded at
 * runtime (the file image holds data there), so they stay stubs. */
void FUNC_218CF(void) { }
void FUNC_218DE(void) { }
void FUNC_21CD0(void) { }

u16 stub_fa6e_args[2], stub_fa6e_calls;
void FUNC_0FA6E(u16 a6, u16 a8) {
    stub_fa6e_args[0] = a6; stub_fa6e_args[1] = a8;
    stub_fa6e_calls++;
#ifdef MOM_USE_SDL2
    {
        /* 00fa6e: set wrapped index (a6) into resource seg (a8) field +4. */
        u16 seg = a6;   /* [bp+6] = di in disasm */
        u16 val = (u16)(a8 & 0x7FFF); /* [bp+8] = si, masked */
        u16 maxv = FUNC_04719(seg, 6);
        u16 minv = FUNC_04719(seg, 8);
        u16 range = (u16)(maxv - minv);
        if (val >= maxv) {
            u16 rem = (u16)((u16)(val - maxv) % (range ? range : 1));
            val = (u16)(minv + rem);
        }
        FUNC_04759(seg, 4, val);
    }
#endif
}

u16 stub_f655_args[3], stub_f655_calls;
void FUNC_0F655(u16 a6, u16 a8, u16 aa) {
    stub_f655_args[0] = a6; stub_f655_args[1] = a8; stub_f655_args[2] = aa;
    stub_f655_calls++;
#ifdef MOM_USE_SDL2
    {
        /* 00f655: draw sprite/frame from LBX resource seg aa at (a6,a8).
         * Modeled on MAGIC.disasm.txt:00f655. Keeps test instrumentation above.
         * Original full pipeline uses 12CD8/12D1C/12DC6 for some cases; this
         * SDL path uses the already-implemented E7AC/E8AC/EA9E blitters. */
        u16 x = a6;
        u16 y = a8;
        u16 seg = aa;
        u16 w0, w4, w6, w8, wE, cur, next, pick;
        u8 fmt;
        if (seg < 0x100u) return;
        w0  = FUNC_04719(seg, 0x00); /* width */
        w4  = FUNC_04719(seg, 0x04); /* current frame */
        w6  = FUNC_04719(seg, 0x06); /* end/count */
        w8  = FUNC_04719(seg, 0x08); /* start/loop */
        fmt = FUNC_04705(seg, 0x11); /* format flag (0=E7AC, !0=E8AC) */
        wE  = FUNC_04719(seg, 0x0e); /* palette flag */
        cur = w4;
        if (w0 > 0x400u || w6 > 0x400u || w4 > 0x400u) return;
        next = (u16)(w4 + 1);
        FUNC_04759(seg, 0x04, next);
        pick = ((s16)next < (s16)w6) ? next : w8;
        FUNC_04759(seg, 0x04, pick);
        if (wE != 0) FUNC_0CB05(seg, cur);
        /* Frame table at +0x12, 4 bytes per frame. Real code: src_off=(dword&0xF)+1,
         * src_seg = seg + (dword>>4). */
        {
            u16 lo = FUNC_04719(seg, (u16)(0x12 + cur * 4));
            u16 hi = FUNC_04719(seg, (u16)(0x12 + cur * 4 + 2));
            u32 v = ((u32)hi << 16) | lo;
            u16 src_off = (u16)((v & 0xFu) + 1u);
            u16 src_seg = (u16)(seg + (u16)(v >> 4));
            u16 cols = w0;
            if (cols == 0 || cols > 0x140u) return;

            if (fmt == 0)
                FUNC_0E7AC(x, y, cols, src_off, src_seg);
            else
                FUNC_0E8AC(x, y, cols, src_off, src_seg);
        }
        (void)0;
    }
#endif
}

u16 stub_19a0b_args[6], stub_19a0b_calls, stub_19a0b_base = 0x300;
u16 FUNC_19A0B(u16 a6, u16 a8, u16 aa, u16 ac, u16 ae, u16 a10) {
    stub_19a0b_args[0]=a6; stub_19a0b_args[1]=a8; stub_19a0b_args[2]=aa;
    stub_19a0b_args[3]=ac; stub_19a0b_args[4]=ae; stub_19a0b_args[5]=a10;
    /* The real routine registers a panel record: count lives at DS:A898. */
    NWR16(0xa898, (u16)(NRD16(0xa898) + 1));
    return (u16)(stub_19a0b_base + stub_19a0b_calls++);
}

u16 stub_19c99_args[2], stub_19c99_calls, stub_19c99_base = 0x400;
u16 FUNC_19C99(u16 a6, u16 a8) {
    stub_19c99_args[0] = a6; stub_19c99_args[1] = a8;
    NWR16(0xa898, (u16)(NRD16(0xa898) + 1));
    return (u16)(stub_19c99_base + stub_19c99_calls++);
}

/* 0x17913 - panel-center cursor update: implemented in panels.c. */

/* 0x6f45 - type-1 resource loader: implemented in resource.c. */

/* 0x1cf44: panel record action dispatcher (jump table) - records calls. */
u16 stub_1cf44_log[8][2], stub_1cf44_calls;
void FUNC_1CF44(u16 index, u16 mode) {
    if (stub_1cf44_calls < 8) {
        stub_1cf44_log[stub_1cf44_calls][0] = index;
        stub_1cf44_log[stub_1cf44_calls][1] = mode;
    }
    stub_1cf44_calls++;
}

/* 0x21ca0 lives in the runtime-loaded driver area; record its argument. */
u16 stub_21ca0_arg, stub_21ca0_calls;
void FUNC_21CA0(u16 id) { stub_21ca0_arg = id; stub_21ca0_calls++; }

/* 0x267F0: the WIZARDS counterpart of 0x21CA0 is reached through a Borland
 * overlay stub record (interior of WIZ_OVR_STUB_TABLE), whose target is
 * paged in at run time.  The host model records the argument. */
u16 wiz_stub_267f0_arg, wiz_stub_267f0_calls;
void wiz_stub_267f0(u16 id) { wiz_stub_267f0_arg = id; wiz_stub_267f0_calls++; }

/* Overlay stub-table entries called from the main image (0x42CF): the
 * Borland overlay manager pages the real code in at run time, so the host
 * model only records which entry was requested. */
u32 wiz_ovr_entry_log[32];
u16 wiz_ovr_entry_calls;
void wiz_ovr_entry(u32 addr)
{
    if (wiz_ovr_entry_calls < 32)
        wiz_ovr_entry_log[wiz_ovr_entry_calls] = addr;
    wiz_ovr_entry_calls++;
}

/* 0x218ca / 0x218d4 also live in the runtime-loaded driver area (the file
 * image holds a data table there), like 0x218cf/0x218de above. */
void FUNC_218CA(u16 v) { (void)v; }
void FUNC_218D4(void) { }

/* 0x2189d is one more entry of that same driver-area table in the file
 * image (a 5-byte `int 3f; off; seg` record); the loaded driver supplies
 * the real code, which is not part of this image. */
void FUNC_2189D(void) { }

/* ---- wrappers below still have their cores in the 0x6A/0x117/0x1A0xx
 * clusters; they record arguments so the wrappers can be validated. ---- */
u16 stub_6a80_args[8], stub_6a80_calls;
u16 wiz_6a80_args[8], wiz_6a80_calls;
u16 stub_1a058_args[12], stub_1a058_calls;
u16 FUNC_1A058(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10,
               u16 a12, u16 a14, u16 a16, u16 a18, u16 a1A, u16 a1C) {
    stub_1a058_args[0]=a6; stub_1a058_args[1]=a8; stub_1a058_args[2]=aA;
    stub_1a058_args[3]=aC; stub_1a058_args[4]=aE; stub_1a058_args[5]=a10;
    stub_1a058_args[6]=a12; stub_1a058_args[7]=a14; stub_1a058_args[8]=a16;
    stub_1a058_args[9]=a18; stub_1a058_args[10]=a1A; stub_1a058_args[11]=a1C;
    stub_1a058_calls++;
    return 0;
}

/* ---- overlay cross-segment callees (overlay.c) ---- */
/* The overlay's far-call segment values are not yet mapped back to real
 * code (see the README roadmap), so these callees stay stubs.  They are
 * only needed to link overlay.o into the test binary for the
 * self-contained overlay functions, which never call them. */
u16 stub_102_calls;
u16 stub_c27_args[2], stub_c27_calls;
u16 stub_b14_args[64], stub_b14_calls;
u16 stub_128_args[16], stub_128_calls;
void FUNC_00102(void) { stub_102_calls++; }
void FUNC_00C27(u16 a, u16 b) {
    stub_c27_args[0] = a; stub_c27_args[1] = b; stub_c27_calls++;
}
void FUNC_00B14(u16 a) {
    if (stub_b14_calls < 64) stub_b14_args[stub_b14_calls] = a;
    stub_b14_calls++;
}
void FUNC_00128(u16 a) {
    if (stub_128_calls < 16) stub_128_args[stub_128_calls] = a;
    stub_128_calls++;
}

void FUNC_0A58B(void) { }
void FUNC_00AB4(void) { }

void FUNC_00D75(void) { }
void FUNC_00974(u16 a, u16 b, u16 c) { (void)a; (void)b; (void)c; }
u16  FUNC_01264(u16 a, u16 b) { (void)a; (void)b; return 0; }
void FUNC_0A55B(u16 a, u16 b, u16 c) { (void)a; (void)b; (void)c; }
void FUNC_004BA(void) { }
void FUNC_04020(void) { }
void FUNC_00B22(void) { }
void FUNC_00923(void) { }
void FUNC_0A59E(void) { }

/* ---- overlay batch-2 alternate entries (recon_ovr.c) ----
 * Targets of overlay far calls whose overlay-local segment could not be
 * resolved (the linear seg*16+off value lands in the main image).  They
 * record arguments and return settable values so the enclosing overlay
 * functions stay testable. */
u16 stub_0a663_result;
u16 FUNC_0A663(void) { return stub_0a663_result; }
u16 stub_088c_args[2], stub_088c_calls;
u16 FUNC_0088C(u16 a, u16 b) {
    stub_088c_args[0] = a; stub_088c_args[1] = b; stub_088c_calls++;
    return 0;
}
u16 stub_067a_args[2], stub_067a_calls, stub_067a_result;
u16 FUNC_0067A(u16 a, u16 b) {
    stub_067a_args[0] = a; stub_067a_args[1] = b; stub_067a_calls++;
    return stub_067a_result;
}
u16 stub_00e48_args[3], stub_00e48_calls;
void FUNC_00E48(u16 a, u16 b, u16 c) {
    stub_00e48_args[0] = a; stub_00e48_args[1] = b; stub_00e48_args[2] = c;
    stub_00e48_calls++;
}
u16 stub_01daa_result;
u16 FUNC_01DAA(void) { return stub_01daa_result; }
u16 stub_00f62_args[6], stub_00f62_calls;
void FUNC_00F62(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f) {
    stub_00f62_args[0] = a; stub_00f62_args[1] = b; stub_00f62_args[2] = c;
    stub_00f62_args[3] = d; stub_00f62_args[4] = e; stub_00f62_args[5] = f;
    stub_00f62_calls++;
}
u16 stub_00479_args[3], stub_00479_calls;
u16 FUNC_00479(u16 a, u16 b, u16 c) {
    stub_00479_args[0] = a; stub_00479_args[1] = b; stub_00479_args[2] = c;
    stub_00479_calls++;
    return 0;
}


/* Overlay batch-2 continued (recon_ovr.c). */
u16 stub_00d1c_calls;
void FUNC_00D1C(void) { stub_00d1c_calls++; }
u16 stub_0081c_args[5], stub_0081c_calls;
void FUNC_0081C(u16 a, u16 b, u16 c, u16 d, u16 e) {
    stub_0081c_args[0] = a; stub_0081c_args[1] = b; stub_0081c_args[2] = c;
    stub_0081c_args[3] = d; stub_0081c_args[4] = e;
    stub_0081c_calls++;
}

u16 stub_0180d_arg, stub_0180d_calls;
void OVR_ALT_0180D(u16 a) { stub_0180d_arg = a; stub_0180d_calls++; }
u16 stub_01c8d_calls;
void FUNC_01C8D(void) { stub_01c8d_calls++; }
u16 stub_01ba0_args[4], stub_01ba0_calls;
void FUNC_01BA0(u16 a, u16 b, u16 c, u16 d) {
    stub_01ba0_args[0] = a; stub_01ba0_args[1] = b;
    stub_01ba0_args[2] = c; stub_01ba0_args[3] = d;
    stub_01ba0_calls++;
}
u16 stub_015e5_args[3], stub_015e5_calls;
void FUNC_015E5(u16 a, u16 b, u16 c) {
    stub_015e5_args[0] = a; stub_015e5_args[1] = b; stub_015e5_args[2] = c;
    stub_015e5_calls++;
}
u16 stub_00d56_arg, stub_00d56_calls, stub_00d56_result;
u16 FUNC_00D56(u16 a) {
    stub_00d56_arg = a; stub_00d56_calls++;
    return stub_00d56_result;
}
u16 stub_01aa5_arg, stub_01aa5_calls, stub_01aa5_result;
u16 FUNC_01AA5(u16 a) {
    stub_01aa5_arg = a; stub_01aa5_calls++;
    return stub_01aa5_result;
}
u16 stub_01ab9_arg, stub_01ab9_calls, stub_01ab9_result;
u16 FUNC_01AB9(u16 a) {
    stub_01ab9_arg = a; stub_01ab9_calls++;
    return stub_01ab9_result;
}

u16 stub_008cc_args[4], stub_008cc_calls;
void FUNC_008CC(u16 a, u16 b, u16 c, u16 d) {
    stub_008cc_args[0] = a; stub_008cc_args[1] = b;
    stub_008cc_args[2] = c; stub_008cc_args[3] = d;
    stub_008cc_calls++;
}
u16 stub_016d3_args[3], stub_016d3_calls;
void FUNC_016D3(u16 a, u16 b, u16 c) {
    stub_016d3_args[0] = a; stub_016d3_args[1] = b; stub_016d3_args[2] = c;
    stub_016d3_calls++;
}
u16 stub_0098d_args[5], stub_0098d_calls;
void FUNC_0098D(u16 a, u16 b, u16 c, u16 d, u16 e) {
    stub_0098d_args[0] = a; stub_0098d_args[1] = b; stub_0098d_args[2] = c;
    stub_0098d_args[3] = d; stub_0098d_args[4] = e;
    stub_0098d_calls++;
}
u16 stub_00a3d_arg, stub_00a3d_calls;
void FUNC_00A3D(u16 a) { stub_00a3d_arg = a; stub_00a3d_calls++; }
u16 stub_00439_args[2], stub_00439_calls, stub_00439_result;
u16 FUNC_00439(u16 a, u16 b) {
    stub_00439_args[0] = a; stub_00439_args[1] = b; stub_00439_calls++;
    return stub_00439_result;
}
u16 stub_037b9_args[3], stub_037b9_calls;
void FUNC_037B9(u16 a, u16 b, u16 c) {
    stub_037b9_args[0] = a; stub_037b9_args[1] = b; stub_037b9_args[2] = c;
    stub_037b9_calls++;
}
u16 stub_00976_arg, stub_00976_calls;
void OVR_ALT_00976(u16 a) { stub_00976_arg = a; stub_00976_calls++; }
u16 stub_01c35_args[4], stub_01c35_calls;
void FUNC_01C35(u16 a, u16 b, u16 c, u16 d) {
    stub_01c35_args[0] = a; stub_01c35_args[1] = b;
    stub_01c35_args[2] = c; stub_01c35_args[3] = d;
    stub_01c35_calls++;
}
u16 stub_02fdd_args[3], stub_02fdd_calls;
void FUNC_02FDD(u16 a, u16 b, u16 c) {
    stub_02fdd_args[0] = a; stub_02fdd_args[1] = b; stub_02fdd_args[2] = c;
    stub_02fdd_calls++;
}
u16 stub_00cd4_args[5], stub_00cd4_calls, stub_00cd4_result;
u16 FUNC_00CD4(u16 a, u16 b, u16 c, u16 d, u16 e) {
    stub_00cd4_args[0] = a; stub_00cd4_args[1] = b; stub_00cd4_args[2] = c;
    stub_00cd4_args[3] = d; stub_00cd4_args[4] = e;
    stub_00cd4_calls++;
    return stub_00cd4_result;
}
u16 stub_06a75_calls;
void FUNC_06A75(void) { stub_06a75_calls++; }
u16 stub_05d6b_args[6], stub_05d6b_calls, stub_05d6b_result;
u16 FUNC_05D6B(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f) {
    stub_05d6b_args[0] = a; stub_05d6b_args[1] = b; stub_05d6b_args[2] = c;
    stub_05d6b_args[3] = d; stub_05d6b_args[4] = e; stub_05d6b_args[5] = f;
    stub_05d6b_calls++;
    return (u16)(stub_05d6b_result + stub_05d6b_calls);
}
u16 stub_05ff9_arg, stub_05ff9_calls, stub_05ff9_result;
u16 FUNC_05FF9(u16 a) {
    stub_05ff9_arg = a; stub_05ff9_calls++;
    return stub_05ff9_result;
}
u16 stub_07d24_arg, stub_07d24_calls;
void FUNC_07D24(u16 a) { stub_07d24_arg = a; stub_07d24_calls++; }
u16 stub_07cda_calls, stub_07cda_result;
u16 FUNC_07CDA(void) { stub_07cda_calls++; return stub_07cda_result; }
u16 stub_0a5b7_calls;
void FUNC_0A5B7(void) { stub_0a5b7_calls++; }
u16 stub_021e9_calls;
void FUNC_021E9(void) { stub_021e9_calls++; }
u16 stub_2ef41_calls;
void OVR_ALT_2EF41(void) { stub_2ef41_calls++; }
u16 stub_00d2e_args[3], stub_00d2e_calls;
void FUNC_00D2E(u16 a, u16 b, u16 c) {
    stub_00d2e_args[0] = a; stub_00d2e_args[1] = b; stub_00d2e_args[2] = c;
    stub_00d2e_calls++;
}
u16 stub_00eef_calls;
void FUNC_00EEF(void) { stub_00eef_calls++; }
u16 stub_012c2_args[3], stub_012c2_calls, stub_012c2_result;
u16 FUNC_012C2(u16 a, u16 b, u16 c) {
    stub_012c2_args[0] = a; stub_012c2_args[1] = b; stub_012c2_args[2] = c;
    stub_012c2_calls++;
    return stub_012c2_result;
}
u16 stub_0188d_args[2], stub_0188d_calls;
void FUNC_0188D(u16 a, u16 b) {
    stub_0188d_args[0] = a; stub_0188d_args[1] = b; stub_0188d_calls++;
}
u16 stub_02fa4_args[3], stub_02fa4_calls;
void FUNC_02FA4(u16 a, u16 b, u16 c) {
    stub_02fa4_args[0] = a; stub_02fa4_args[1] = b; stub_02fa4_args[2] = c;
    stub_02fa4_calls++;
}

u16 stub_01a4f_arg, stub_01a4f_calls;
void FUNC_01A4F(u16 a) { stub_01a4f_arg = a; stub_01a4f_calls++; }

u16 stub_0088a_args[4], stub_0088a_calls;
void FUNC_0088A(u16 a, u16 b, u16 c, u16 d) {
    stub_0088a_args[0] = a; stub_0088a_args[1] = b;
    stub_0088a_args[2] = c; stub_0088a_args[3] = d;
    stub_0088a_calls++;
}

u16 stub_048e3_args[10], stub_048e3_calls, stub_048e3_result;
u16 FUNC_048E3(u16 a1, u16 a2, u16 a3, u16 a4, u16 a5, u16 a6,
               u16 a7, u16 a8, u16 a9, u16 a10) {
    stub_048e3_args[0] = a1; stub_048e3_args[1] = a2; stub_048e3_args[2] = a3;
    stub_048e3_args[3] = a4; stub_048e3_args[4] = a5; stub_048e3_args[5] = a6;
    stub_048e3_args[6] = a7; stub_048e3_args[7] = a8; stub_048e3_args[8] = a9;
    stub_048e3_args[9] = a10;
    stub_048e3_calls++;
    return stub_048e3_result;
}
u16 stub_01bd6_arg, stub_01bd6_calls;
void FUNC_01BD6(u16 a) { stub_01bd6_arg = a; stub_01bd6_calls++; }

u16 stub_015ae_arg, stub_015ae_calls;
void FUNC_015AE(u16 a) { stub_015ae_arg = a; stub_015ae_calls++; }
u16 stub_00f19_args[5], stub_00f19_calls;
void FUNC_00F19(u16 a, u16 b, u16 c, u16 d, u16 e) {
    stub_00f19_args[0] = a; stub_00f19_args[1] = b; stub_00f19_args[2] = c;
    stub_00f19_args[3] = d; stub_00f19_args[4] = e;
    stub_00f19_calls++;
}
u16 stub_00eac_calls;
void FUNC_00EAC(void) { stub_00eac_calls++; }
u16 stub_00c4a_args[2], stub_00c4a_calls;
void FUNC_00C4A(u16 a, u16 b) {
    stub_00c4a_args[0] = a; stub_00c4a_args[1] = b; stub_00c4a_calls++;
}
u16 stub_00aec_calls;
void FUNC_00AEC(void) { stub_00aec_calls++; }

u16 stub_00d18_args[3], stub_00d18_calls;
void FUNC_00D18(u16 a, u16 b, u16 c) {
    stub_00d18_args[0] = a; stub_00d18_args[1] = b; stub_00d18_args[2] = c;
    stub_00d18_calls++;
}
u16 stub_00f9f_args[3], stub_00f9f_calls;
void FUNC_00F9F(u16 a, u16 b, u16 c) {
    stub_00f9f_args[0] = a; stub_00f9f_args[1] = b; stub_00f9f_args[2] = c;
    stub_00f9f_calls++;
}
u16 stub_00d88_args[3], stub_00d88_calls;
void FUNC_00D88(u16 a, u16 b, u16 c) {
    stub_00d88_args[0] = a; stub_00d88_args[1] = b; stub_00d88_args[2] = c;
    stub_00d88_calls++;
}
u16 stub_0096b_arg, stub_0096b_calls;
void FUNC_0096B(u16 a) { stub_0096b_arg = a; stub_0096b_calls++; }

u16 stub_0197f_calls;
void FUNC_0197F(void) { stub_0197f_calls++; }
u16 stub_00f32_calls;
void FUNC_00F32(void) { stub_00f32_calls++; }
u16 stub_0042e_arg, stub_0042e_calls, stub_0042e_result;
u16 FUNC_0042E(u16 a) { stub_0042e_arg = a; stub_0042e_calls++; return stub_0042e_result; }
u16 stub_00465_arg, stub_00465_calls, stub_00465_result;
u16 FUNC_00465(u16 a) { stub_00465_arg = a; stub_00465_calls++; return stub_00465_result; }
u16 stub_019d9_calls;
void FUNC_019D9(void) { stub_019d9_calls++; }
u16 stub_00a0a_args[2], stub_00a0a_calls;
void FUNC_00A0A(u16 a, u16 b) {
    stub_00a0a_args[0] = a; stub_00a0a_args[1] = b; stub_00a0a_calls++;
}
u16 stub_00d34_calls;
void FUNC_00D34(void) { stub_00d34_calls++; }
u16 stub_00b09_calls;
void FUNC_00B09(void) { stub_00b09_calls++; }

u16 stub_05c1b_args[6], stub_05c1b_calls, stub_05c1b_result;
u16 FUNC_05C1B(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f) {
    stub_05c1b_args[0] = a; stub_05c1b_args[1] = b; stub_05c1b_args[2] = c;
    stub_05c1b_args[3] = d; stub_05c1b_args[4] = e; stub_05c1b_args[5] = f;
    stub_05c1b_calls++;
    return (u16)(stub_05c1b_result + stub_05c1b_calls);
}

void OVR_ALT_021D2(u16 a, u16 b) { (void)a; (void)b; }

void OVR_ALT_009FB(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f) {
    (void)a; (void)b; (void)c; (void)d; (void)e; (void)f;
}

u16 stub_0055d_args[4], stub_0055d_calls;
void FUNC_0055D(u16 a, u16 b, u16 c, u16 d) {
    stub_0055d_args[0] = a; stub_0055d_args[1] = b;
    stub_0055d_args[2] = c; stub_0055d_args[3] = d;
    stub_0055d_calls++;
}

u16 stub_2d64c_args[3], stub_2d64c_calls, stub_2d64c_result;
u16 OVR_2D64C(u16 a, u16 b, u16 c) {
    stub_2d64c_args[0] = a; stub_2d64c_args[1] = b; stub_2d64c_args[2] = c;
    stub_2d64c_calls++;
    return stub_2d64c_result;
}
u16 stub_2d718_args[2], stub_2d718_calls, stub_2d718_result;
u16 OVR_2D718(u16 a, u16 b) {
    stub_2d718_args[0] = a; stub_2d718_args[1] = b; stub_2d718_calls++;
    return stub_2d718_result;
}
u16 stub_2d6bc_args[3], stub_2d6bc_calls, stub_2d6bc_result;
u16 OVR_2D6BC(u16 a, u16 b, u16 c) {
    stub_2d6bc_args[0] = a; stub_2d6bc_args[1] = b; stub_2d6bc_args[2] = c;
    stub_2d6bc_calls++;
    return stub_2d6bc_result;
}

u16 stub_03892_args[2], stub_03892_calls;
void FUNC_03892(u16 a, u16 b) {
    stub_03892_args[0] = a; stub_03892_args[1] = b; stub_03892_calls++;
}
u16 stub_03907_calls;
void FUNC_03907(void) { stub_03907_calls++; }
u16 stub_0196d_arg, stub_0196d_calls;
void FUNC_0196D(u16 a) { stub_0196d_arg = a; stub_0196d_calls++; }
u16 stub_0061e_arg, stub_0061e_calls;
void FUNC_0061E(u16 a) { stub_0061e_arg = a; stub_0061e_calls++; }
u16 stub_0064c_arg, stub_0064c_calls;
void FUNC_0064C(u16 a) { stub_0064c_arg = a; stub_0064c_calls++; }

/* ---- overlay batch 4 opaque callees ---- */
u16 stub_019d4_calls;
void FUNC_019D4(void) { stub_019d4_calls++; }
/* 0x851 is a lone retf in the image: the call is a no-op that leaves its
 * pushed arguments for the caller to discard. */
void FUNC_00851(u16 a, u16 b) { (void)a; (void)b; }
u16 stub_0778_args[2], stub_0778_calls, stub_0778_result;
u16 FUNC_00778(u16 a, u16 b) {
    stub_0778_args[0] = a; stub_0778_args[1] = b; stub_0778_calls++;
    return stub_0778_result;
}
u16 stub_110d_args[5], stub_110d_calls;
void FUNC_0110D(u16 a, u16 b, u16 c, u16 d, u16 e) {
    stub_110d_args[0] = a; stub_110d_args[1] = b; stub_110d_args[2] = c;
    stub_110d_args[3] = d; stub_110d_args[4] = e;
    stub_110d_calls++;
}
u16 stub_019cf_calls;
void FUNC_019CF(void) { stub_019cf_calls++; }
/* 0xF0D is entered through an interior label; the call sites pass two
 * pointers to stack words and rely on the pair being ordered afterwards,
 * which is modelled here. */
void FUNC_00F0D(u16 *a, u16 *b) {
    if ((s16)*a > (s16)*b) {
        u16 t = *a; *a = *b; *b = t;
    }
}
u16 stub_00b85_lo, stub_00b85_hi, stub_00b85_calls;
u32 FUNC_00B85(void) {
    stub_00b85_calls++;
    return ((u32)stub_00b85_hi << 16) | stub_00b85_lo;
}
u16 stub_00b74_args[2], stub_00b74_calls;
void FUNC_00B74(u16 a, u16 b) {
    stub_00b74_args[0] = a; stub_00b74_args[1] = b; stub_00b74_calls++;
}
u16 stub_00a63_args[5], stub_00a63_calls;
void FUNC_00A63(u16 x1, u16 y1, u16 x2, u16 y2, u16 pat) {
    stub_00a63_args[0] = x1; stub_00a63_args[1] = y1;
    stub_00a63_args[2] = x2; stub_00a63_args[3] = y2;
    stub_00a63_args[4] = pat;
    stub_00a63_calls++;
}
u16 OVR_ALT_00BD4_3(u16 a, u16 b, u16 c) {
    (void)b; (void)c;
    return OVR_ALT_00BD4(a);
}
u16 stub_00eb6_args[7], stub_00eb6_calls, stub_00eb6_result;
u16 FUNC_00EB6(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f, u16 g) {
    stub_00eb6_args[0]=a; stub_00eb6_args[1]=b; stub_00eb6_args[2]=c;
    stub_00eb6_args[3]=d; stub_00eb6_args[4]=e; stub_00eb6_args[5]=f;
    stub_00eb6_args[6]=g;
    stub_00eb6_calls++;
    return stub_00eb6_result;
}
/* WIZARDS callees of the quadrilateral outline 0x96BD8 (the MAGIC port of
 * OVR_11208 uses the twins at MAGIC 0xA63/0xF0D/0xB74/0xB85/0xBD4/0xD1C). */
u16 stub_00a67_args[5], stub_00a67_calls;
void WFUNC_00A67(u16 x1, u16 y1, u16 x2, u16 y2, u16 pat) {
    stub_00a67_args[0] = x1; stub_00a67_args[1] = y1;
    stub_00a67_args[2] = x2; stub_00a67_args[3] = y2;
    stub_00a67_args[4] = pat;
    stub_00a67_calls++;
}
/* WIZARDS 0xF11 (interior of 0xEF0) - swap two signed words when out of
 * order, the same body as MAGIC 0xF0D. */
void WFUNC_00F11(u16 *a, u16 *b) {
    if ((s16)*a > (s16)*b) {
        u16 t = *a; *a = *b; *b = t;
    }
}
u16 stub_00b78_args[2], stub_00b78_calls;
void WFUNC_00B78_ALT(u16 a, u16 b) {
    stub_00b78_args[0] = a; stub_00b78_args[1] = b;
    stub_00b78_calls++;
}
/* WIZARDS 0x35F92 callees - interior entries of other routines (see
 * interior.h): 0xBAD in the path builder 0xB86, 0x10AD in the printf engine
 * 0xF1E, 0x21B4 in the screen rectangle copy 0x2190, 0x3C20/0x3C25 in the
 * strcat 0x3BFE and 0x4025 in the configuration driver 0x3EC7.  Their real
 * inputs ride in registers or the caller's frame, which the flat C model
 * cannot express, so each stays opaque and takes the words the call site
 * pushes. */
u16 stub_010ad_result, stub_010ad_calls;
u16 WFUNC_010AD_ALT(void) {
    stub_010ad_calls++;
    return stub_010ad_result;
}
/* WIZARDS 0x67E (interior of the unsigned lmod 0x643) - the division core
 * entered after its argument setup: the dividend (DX:AX), divisor (BX:CX) and
 * sign flags (DI) arrive in registers, so the flat model records only the two
 * stack words the call site pushes (they are the core's `retf 8` arguments). */
u16 stub_0067e_args[2], stub_0067e_calls, stub_0067e_result;
u16 WFUNC_0067E_ALT(u16 a, u16 b) {
    stub_0067e_args[0] = a; stub_0067e_args[1] = b;
    stub_0067e_calls++;
    return stub_0067e_result;
}
/* WIZARDS 0x543 (interior of the drive getter 0x541) - at this call site the
 * segment word is rewritten by the overlay fixup machinery at load time: the
 * flat target has no prologue, yet ends in `pop ds; pop bp; ret`, so a
 * literal call would consume the far return address and crash.  The call
 * sites push three words (a format string, a value and a segment) and use
 * AX, i.e. they reach an overlay formatting routine.  The stub records
 * them; the real callee is unknown until the overlay manager is decoded. */
u16 stub_00543_args[3], stub_00543_calls, stub_00543_result;
u16 WFUNC_00543_ALT(u16 a, u16 b, u16 c) {
    stub_00543_args[0] = a; stub_00543_args[1] = b; stub_00543_args[2] = c;
    stub_00543_calls++;
    return stub_00543_result;
}
/* WIZARDS 0x47D (interior of a main-image runtime function) - the far call
 * `lcall 0x38,0xFD` from the overlay: the segment word is rewritten at load
 * time, so the flat 0x47D resolution is only nominal (it lands inside an
 * instruction).  The call site pushes three words (a base, 0xA and a limit)
 * and ignores AX, like MAGIC's FUNC_00479 stub.  Records them. */
u16 stub_0047d_args[3], stub_0047d_calls;
u16 WFUNC_0047D_ALT(u16 a, u16 b, u16 c) {
    stub_0047d_args[0] = a; stub_0047d_args[1] = b; stub_0047d_args[2] = c;
    stub_0047d_calls++;
    return 0;
}
u16 stub_00bad_calls;
void WFUNC_00BAD_ALT(void) { stub_00bad_calls++; }
/* WIZARDS overlay 0x9681D (twin of MAGIC OVR_10E4D) - not reconstructed
 * yet; records the thirteen forwarded words. */
u16 stub_9681d_args[13], stub_9681d_calls;
void WOVR_9681D(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12,
                u16 a14, u16 a16, u16 a18, u16 a1A, u16 a1C, u16 a1E) {
    stub_9681d_args[0]=a6;  stub_9681d_args[1]=a8;  stub_9681d_args[2]=aA;
    stub_9681d_args[3]=aC;  stub_9681d_args[4]=aE;  stub_9681d_args[5]=a10;
    stub_9681d_args[6]=a12; stub_9681d_args[7]=a14; stub_9681d_args[8]=a16;
    stub_9681d_args[9]=a18; stub_9681d_args[10]=a1A; stub_9681d_args[11]=a1C;
    stub_9681d_args[12]=a1E;
    stub_9681d_calls++;
}
u16 stub_021b4_calls;
void WFUNC_021B4_ALT(void) { stub_021b4_calls++; }
u16 stub_03c20_args[8], stub_03c20_calls;
void WFUNC_03C20_ALT(u16 a) {
    if (stub_03c20_calls < 8) stub_03c20_args[stub_03c20_calls] = a;
    stub_03c20_calls++;
}
u16 stub_03c25_calls;
void WFUNC_03C25_ALT(void) { stub_03c25_calls++; }
u16 stub_04025_args[8], stub_04025_calls;
void WFUNC_04025_ALT(u16 a) {
    if (stub_04025_calls < 8) stub_04025_args[stub_04025_calls] = a;
    stub_04025_calls++;
}
u16 stub_00b89_lo, stub_00b89_hi, stub_00b89_calls;
u32 WFUNC_00B89(void) {
    stub_00b89_calls++;
    return ((u32)stub_00b89_hi << 16) | stub_00b89_lo;
}
u16 stub_00bd8_result, stub_00bd8_calls;
u16 WFUNC_00BD8(u16 a) {
    (void)a;
    stub_00bd8_calls++;
    return stub_00bd8_result;
}
u16 WFUNC_00BD8_3(u16 a, u16 b, u16 c) {
    (void)b; (void)c;
    return WFUNC_00BD8(a);
}
/* WIZARDS 0x50C8 (interior of the two-word init 0x50C1) - called through an
 * overlay far call whose segment word the loader patches, so the flat target
 * is only a placeholder.  The call site (WOVR_8555E) hands it a map cell and
 * a value and adds the result to a running total; the recording stub lets the
 * wiring be tested until the overlay manager is decoded. */
u16 stub_050c8_args[3], stub_050c8_calls, stub_050c8_result;
u16 WFUNC_050C8_ALT(u16 a, u16 b, u16 c) {
    stub_050c8_args[0] = a; stub_050c8_args[1] = b; stub_050c8_args[2] = c;
    stub_050c8_calls++;
    return stub_050c8_result;
}
/* WIZARDS 0x9BF (interior of the itoa core 0x99D) - an overlay far call whose
 * segment word is fixed up at load time ("lcall 8, 0x93f" in WOVR_19A54); the
 * flat target lands mid-instruction, so only the call-site shape is known:
 * no arguments, no result used. */
u16 stub_009bf_calls;
void WFUNC_009BF_ALT(void) { stub_009bf_calls++; }
/* WIZARDS main-image interior entries reached by the overlay wrappers below.
 * Their flat targets are inside already-reconstructed routines, but the call
 * sites use them as separate entries with their own argument lists, so they
 * are recorded opaquely (see interior.h for the containing routines). */
u16 stub_04b20_calls;
void WFUNC_04B20_ALT(void) { stub_04b20_calls++; }
/* WIZARDS 0x4020 (an interior case body of the configuration driver 0x3EC7,
 * entered through an unrelocated far-call segment): the two pushed words are
 * consumed by the shared frame. */
u16 stub_04020_args[2], stub_04020_calls;
void WFUNC_04020_ALT(u16 a, u16 b) {
    stub_04020_args[0] = a; stub_04020_args[1] = b; stub_04020_calls++;
}
u16 stub_011ec_args[2], stub_011ec_calls;
void WFUNC_011EC_ALT(u16 a, u16 b) {
    stub_011ec_args[0] = a; stub_011ec_args[1] = b; stub_011ec_calls++;
}
u16 stub_03c5c_args[2], stub_03c5c_calls;
void WFUNC_03C5C_ALT(u16 a, u16 b) {
    stub_03c5c_args[0] = a; stub_03c5c_args[1] = b; stub_03c5c_calls++;
}
/* WIZARDS 0x1DD2 (interior of 0x1D9E) - overlay far call (WOVR_0D677 etc.):
 * 3 args, returns ax. */
u16 stub_01dd2_args[3], stub_01dd2_calls, stub_01dd2_result;
u16 WFUNC_01DD2_ALT(u16 a, u16 b, u16 c) {
    stub_01dd2_args[0] = a; stub_01dd2_args[1] = b; stub_01dd2_args[2] = c;
    stub_01dd2_calls++;
    return stub_01dd2_result;
}
/* WIZARDS 0x4AAF (interior of 0x4A83) - overlay far call (WOVR_0D677):
 * 1 arg, no result used. */
u16 stub_04aaf_args[1], stub_04aaf_calls;
void WFUNC_04AAF_ALT(u16 a) {
    stub_04aaf_args[0] = a; stub_04aaf_calls++;
}
/* WIZARDS 0x3C2F - a mid-instruction entry inside 0x3C25 reached by an
 * unrelocated overlay far call (OVR_82F5E pushes one argument and uses the
 * result as a limit).  Recorded opaquely until the overlay manager is
 * decoded. */
u16 stub_03c2f_args[2], stub_03c2f_calls, stub_03c2f_result;
u16 WFUNC_03C2F_ALT(u16 a) {
    stub_03c2f_args[0] = a; stub_03c2f_calls++;
    return stub_03c2f_result;
}
u16 stub_022d0_args[2], stub_022d0_calls;
void WFUNC_022D0_ALT(u16 a, u16 b) {
    stub_022d0_args[0] = a; stub_022d0_args[1] = b; stub_022d0_calls++;
}
u16 stub_01cc3_calls;
void WFUNC_01CC3_ALT(void) { stub_01cc3_calls++; }
u16 stub_00583_calls;
void WFUNC_00583_ALT(void) { stub_00583_calls++; }
u16 stub_00e94_calls;
void WFUNC_00E94_ALT(void) { stub_00e94_calls++; }
u16 stub_051af_calls;
void WFUNC_051AF_ALT(void) { stub_051af_calls++; }
u16 stub_04d20_args[3], stub_04d20_calls;
void WFUNC_04D20_ALT(u16 a, u16 b, u16 c) {
    stub_04d20_args[0] = a; stub_04d20_args[1] = b; stub_04d20_args[2] = c;
    stub_04d20_calls++;
}
/* WIZARDS 0x756 (interior of the packed far-pointer add 0x721) - overlay far
 * call with a load-time segment fixup; the call site (WOVR_A4348) pushes a
 * word array and its length and switches on the result. */
u16 stub_00756_args[2], stub_00756_calls, stub_00756_result;
u16 WFUNC_00756_ALT(u16 a, u16 b) {
    stub_00756_args[0] = a; stub_00756_args[1] = b;
    stub_00756_calls++;
    return stub_00756_result;
}
u16 stub_00e1a_calls;
void WFUNC_00E1A(void) { stub_00e1a_calls++; }
/* WIZARDS 0xF66 (interior of the printf flush 0xF4E) - the caller-frame
 * output helper, WIZARDS twin of MAGIC 0xF62. */
u16 stub_00f66_args[6], stub_00f66_calls;
void WFUNC_00F66(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f) {
    stub_00f66_args[0]=a; stub_00f66_args[1]=b; stub_00f66_args[2]=c;
    stub_00f66_args[3]=d; stub_00f66_args[4]=e; stub_00f66_args[5]=f;
    stub_00f66_calls++;
}
/* WIZARDS 0x4FAA (interior of 0x4F9E) - scratch-page pointer query,
 * WIZARDS twin of MAGIC 0x1DAA. */
u16 stub_04faa_result;
u16 WFUNC_04FAA(void) { return stub_04faa_result; }
/* WIZARDS 0xEAA (interior of 0xDEC) - the neighbouring-block direction
 * helper, WIZARDS twin of MAGIC 0xEB6. */
u16 stub_00eaa_args[7], stub_00eaa_calls, stub_00eaa_result;
u16 WFUNC_00EAA(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f, u16 g) {
    stub_00eaa_args[0]=a; stub_00eaa_args[1]=b; stub_00eaa_args[2]=c;
    stub_00eaa_args[3]=d; stub_00eaa_args[4]=e; stub_00eaa_args[5]=f;
    stub_00eaa_args[6]=g;
    stub_00eaa_calls++;
    return stub_00eaa_result;
}
u16 stub_019b6_args[3], stub_019b6_calls, stub_019b6_result;
u16 FUNC_019B6(u16 a, u16 b, u16 c) {
    stub_019b6_args[0]=a; stub_019b6_args[1]=b; stub_019b6_args[2]=c;
    stub_019b6_calls++;
    return stub_019b6_result;
}
u16 stub_004eb_arg, stub_004eb_calls, stub_004eb_result;
u16 FUNC_004EB(u16 a) { stub_004eb_arg=a; stub_004eb_calls++; return stub_004eb_result; }
u16 stub_0087c_arg, stub_0087c_calls, stub_0087c_lo, stub_0087c_hi;
u32 FUNC_0087C(u16 a) {
    stub_0087c_arg=a; stub_0087c_calls++;
    return ((u32)stub_0087c_hi << 16) | stub_0087c_lo;
}
u16 stub_00849_arg, stub_00849_calls, stub_00849_result;
u16 FUNC_00849(u16 a) { stub_00849_arg=a; stub_00849_calls++; return stub_00849_result; }
u16 stub_01ca0_arg, stub_01ca0_calls, stub_01ca0_result;
u16 FUNC_01CA0(u16 a) { stub_01ca0_arg=a; stub_01ca0_calls++; return stub_01ca0_result; }
u16 stub_01d4a_arg, stub_01d4a_calls, stub_01d4a_result;
u16 FUNC_01D4A(u16 a) { stub_01d4a_arg=a; stub_01d4a_calls++; return stub_01d4a_result; }
u16 stub_03e5b_calls, stub_03e5b_result;
u16 FUNC_03E5B(void) { stub_03e5b_calls++; return stub_03e5b_result; }
u16 stub_01aaf_arg, stub_01aaf_calls;
u16 FUNC_01AAF(u16 a) { stub_01aaf_arg = a; stub_01aaf_calls++; return 0; }
u16 stub_00c89_args[4], stub_00c89_calls, stub_00c89_result;
u16 FUNC_00C89(u16 a, u16 b, u16 c, u16 d) {
    stub_00c89_args[0]=a; stub_00c89_args[1]=b;
    stub_00c89_args[2]=c; stub_00c89_args[3]=d;
    stub_00c89_calls++;
    return stub_00c89_result;
}
u16 stub_0237c_calls, stub_0237c_result;
u16 FUNC_0237C(void) { stub_0237c_calls++; return stub_0237c_result; }
u16 stub_170af_args[2], stub_170af_calls, stub_170af_result;
u16 OVR_170AF(u16 a, u16 b) {
    stub_170af_args[0] = a; stub_170af_args[1] = b;
    stub_170af_calls++;
    return stub_170af_result;
}
u16 stub_019fe_args[2], stub_019fe_calls;
void FUNC_019FE(u16 a, u16 b) {
    stub_019fe_args[0] = a; stub_019fe_args[1] = b; stub_019fe_calls++;
}
u16 stub_00efb_args[6], stub_00efb_calls;
void OVR_ALT_00EFB(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f) {
    stub_00efb_args[0]=a; stub_00efb_args[1]=b; stub_00efb_args[2]=c;
    stub_00efb_args[3]=d; stub_00efb_args[4]=e; stub_00efb_args[5]=f;
    stub_00efb_calls++;
}
u16 stub_00407_calls; void FUNC_00407(void) { stub_00407_calls++; }
u16 stub_00412_calls; void FUNC_00412(void) { stub_00412_calls++; }
u16 stub_01a64_arg, stub_01a64_calls;
void FUNC_01A64(u16 a) { stub_01a64_arg = a; stub_01a64_calls++; }
u16 stub_0403a_args[5], stub_0403a_calls;
void FUNC_0403A(u16 a, u16 *b, u16 *c, u16 *d, u16 *e) {
    stub_0403a_args[0]=a;
    stub_0403a_args[1]= b ? *b : 0; stub_0403a_args[2]= c ? *c : 0;
    stub_0403a_args[3]= d ? *d : 0; stub_0403a_args[4]= e ? *e : 0;
    stub_0403a_calls++;
}
u16 stub_03ca6_arg, stub_03ca6_calls;
void FUNC_03CA6(u16 a) { stub_03ca6_arg = a; stub_03ca6_calls++; }
u16 stub_00b9f_args[4], stub_00b9f_calls;
void FUNC_00B9F(u16 a, u16 b, u16 c, u16 d) {
    stub_00b9f_args[0]=a; stub_00b9f_args[1]=b;
    stub_00b9f_args[2]=c; stub_00b9f_args[3]=d;
    stub_00b9f_calls++;
}
u16 stub_01b20_args[6], stub_01b20_calls, stub_01b20_result;
u16 FUNC_01B20(u16 a1, u16 a2, u16 a3, u16 a4, u16 a5, u16 a6,
               u8 *a7, u8 *a8, u8 *a9) {
    stub_01b20_args[0]=a1; stub_01b20_args[1]=a2; stub_01b20_args[2]=a3;
    stub_01b20_args[3]=a4; stub_01b20_args[4]=a5; stub_01b20_args[5]=a6;
    (void)a7; (void)a8; (void)a9;
    stub_01b20_calls++;
    return stub_01b20_result;
}
u16 stub_0055c_args[5], stub_0055c_calls, stub_0055c_result;
u16 FUNC_0055C(u16 a, u16 b, u16 c, u16 d, u16 e) {
    stub_0055c_args[0]=a; stub_0055c_args[1]=b; stub_0055c_args[2]=c;
    stub_0055c_args[3]=d; stub_0055c_args[4]=e;
    stub_0055c_calls++;
    return stub_0055c_result;
}
u16 stub_01c20_calls;
void FUNC_01C20(void) { stub_01c20_calls++; }
u16 stub_021a6_calls;
void FUNC_021A6(void) { stub_021a6_calls++; }
u16 stub_06387_args[11], stub_06387_calls, stub_06387_result;
u16 FUNC_06387(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f, u16 g, u16 h,
               u16 i, u16 j, u16 k) {
    stub_06387_args[0]=a; stub_06387_args[1]=b; stub_06387_args[2]=c;
    stub_06387_args[3]=d; stub_06387_args[4]=e; stub_06387_args[5]=f;
    stub_06387_args[6]=g; stub_06387_args[7]=h; stub_06387_args[8]=i;
    stub_06387_args[9]=j; stub_06387_args[10]=k;
    stub_06387_calls++;
    return (u16)(stub_06387_result + stub_06387_calls);
}

/* WIZARDS 0x75CB is reconstructed in wiz_recon.c. */
u16 stub_75cb_args[5], stub_75cb_calls, stub_75cb_result;
u16 stub_7a6a_args[7], stub_7a6a_calls, stub_7a6a_result;
u16 WFUNC_07A6A(u16 name, u16 entry, u16 block, u16 mode, u16 offset,
                u16 length, u16 elem_size) {
    /* Test recorder stub; full reconstruction pending (WIZARDS.EXE 0x7A6A). */
    stub_7a6a_args[0]=name; stub_7a6a_args[1]=entry; stub_7a6a_args[2]=block;
    stub_7a6a_args[3]=mode; stub_7a6a_args[4]=offset; stub_7a6a_args[5]=length;
    stub_7a6a_args[6]=elem_size;
    stub_7a6a_calls++;
    return stub_7a6a_result;
}

/* WIZARDS main-image bodies not reconstructed yet: the panel draw driver
 * (0x1D2FF, 327 instructions) and the driver-record setup (0x215D3, 576
 * instructions, the 0x1FD15 twin).  Callers are compiled and tested against
 * these recorded stubs. */
u16 stub_1d2ff_calls;
void WFUNC_1D2FF(void) { stub_1d2ff_calls++; }
u16 stub_215d3_calls, stub_215d3_args[11], stub_215d3_result;
u16 WFUNC_215D3(u16 a6, u16 a8, ...) {
    va_list ap;
    u16 i;
    /* Test recorder stub; full reconstruction pending (WIZARDS.EXE 0x215D3). */
    stub_215d3_args[0]=a6; stub_215d3_args[1]=a8;
    /* the original reads all eleven arguments off the stack unconditionally,
     * so the recorder does the same (callers that pass fewer leave garbage
     * in the tail, exactly as the original would) */
    va_start(ap, a8);
    for (i = 2; i < 11; ++i) stub_215d3_args[i] = (u16)va_arg(ap, int);
    va_end(ap);
    stub_215d3_calls++;
    return stub_215d3_result;
}
u16 stub_1e802_calls, stub_1e802_args[2];
void WFUNC_1E802(u16 index, u16 mode) {
    stub_1e802_args[0]=index; stub_1e802_args[1]=mode;
    stub_1e802_calls++;
}

/* WIZARDS main event loop (0x1666C, 1212 instructions - the port of MAGIC's
 * 0x14DAE, itself still a stub).  The wait wrapper 0x1D238 dispatches into
 * it; callers are compiled and tested against this recorder. */
u16 stub_1666c_calls, stub_1666c_result = 0x3333;
u16 WFUNC_1666C(void) { stub_1666c_calls++; return stub_1666c_result; }

/* WIZARDS overlay: unresolved far-call alternate entries.  As in the MAGIC
 * overlay (OVR_ALT_009FB/021D2), both words of a far call are fixed up by the
 * Borland overlay loader, so the main-image address the disassembler prints
 * does not identify the callee.  The 0x40xxx wrapper table passes a resource
 * name, an index, a work buffer, a flag, a count and a stride, then a
 * buffer/count pair; the recorders keep those arguments for the tests. */
u16 stub_w00eff_args[6], stub_w00eff_calls;
void WOVR_ALT_00EFF(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f) {
    stub_w00eff_args[0] = a; stub_w00eff_args[1] = b; stub_w00eff_args[2] = c;
    stub_w00eff_args[3] = d; stub_w00eff_args[4] = e; stub_w00eff_args[5] = f;
    stub_w00eff_calls++;
}
u16 stub_w022d0_args[2], stub_w022d0_calls;
void WOVR_ALT_022D0(u16 a, u16 b) {
    stub_w022d0_args[0] = a; stub_w022d0_args[1] = b;
    stub_w022d0_calls++;
}

/* Alternate far-call entries of the WIZARDS main image used by the 0x94xxx/
 * 0x95xxx overlay twin cluster (fixed-up segment words; their printed
 * addresses are interiors of WFUNC_02D41 / WFUNC_00F4E / WFUNC_01741):
 *   0x2D59  returns the current list index (cf. MAGIC FUNC_03E5B);
 *   0x01ED  display setup (cf. MAGIC FUNC_00EEF);
 *   0x08E1  string draw at (x, y, near offset), cf. MAGIC FUNC_016D3. */
u16 stub_w02d59_calls, stub_w02d59_result;
u16 WOVR_ALT_02D59(void) { stub_w02d59_calls++; return stub_w02d59_result; }
u16 stub_w01ed_calls;
void WOVR_ALT_001ED(void) { stub_w01ed_calls++; }
u16 stub_w01aa_calls;
void WOVR_ALT_001AA(void) { stub_w01aa_calls++; }
u16 stub_w0230_calls;
void WOVR_ALT_00230(void) { stub_w0230_calls++; }
/* Alternate main-image entries of the vertical-menu renderer 0xB0F80:
 *   0x037C  resource entry word from (base, id) -> AX;
 *   0x02F1E  no-arg UI state clear. */
u16 stub_w037c_args[2], stub_w037c_calls, stub_w037c_result;
u16 WOVR_ALT_037C(u16 a, u16 b) {
    stub_w037c_args[0] = a; stub_w037c_args[1] = b;
    stub_w037c_calls++;
    return stub_w037c_result;
}
u16 stub_w02f1e_calls;
void WOVR_ALT_02F1E(void) { stub_w02f1e_calls++; }

/* Batch 128: alternate main-image entries of the small ready leaves.
 * The printed main-image addresses are interiors of reconstructed routines;
 * their load-time segment words are fixed by the overlay loader.  Each
 * recorder keeps the argument words pushed at the call site. */
u16 stub_w00650_args[1], stub_w00650_calls;
void WOVR_ALT_00650(u16 a) { stub_w00650_args[0]=a; stub_w00650_calls++; }
u16 stub_w01d25_calls, stub_w01de6_calls, stub_w01e3e_calls;
void WOVR_ALT_01D25(void) { stub_w01d25_calls++; }
void WOVR_ALT_01DE6(void) { stub_w01de6_calls++; }
void WOVR_ALT_01E3E(void) { stub_w01e3e_calls++; }
u16 stub_w01fa5_args[6], stub_w01fa5_calls;
void WOVR_ALT_01FA5(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f) {
    stub_w01fa5_args[0]=a; stub_w01fa5_args[1]=b; stub_w01fa5_args[2]=c;
    stub_w01fa5_args[3]=d; stub_w01fa5_args[4]=e; stub_w01fa5_args[5]=f;
    stub_w01fa5_calls++;
}
u16 stub_w01faf_calls, stub_w02020_calls, stub_w02025_calls, stub_w0202a_calls;
void WOVR_ALT_01FAF(void) { stub_w01faf_calls++; }
void WOVR_ALT_02020(void) { stub_w02020_calls++; }
void WOVR_ALT_02025(void) { stub_w02025_calls++; }
void WOVR_ALT_0202A(void) { stub_w0202a_calls++; }
u16 stub_w021af_calls, stub_w021b4_calls, stub_w021d7_calls, stub_w021dc_calls;
void WOVR_ALT_021AF(void) { stub_w021af_calls++; }
void WOVR_ALT_021B4(void) { stub_w021b4_calls++; }
void WOVR_ALT_021D7(void) { stub_w021d7_calls++; }
void WOVR_ALT_021DC(void) { stub_w021dc_calls++; }
u16 stub_w021c8_args[3], stub_w021c8_calls;
void WOVR_ALT_021C8(u16 a, u16 b, u16 c) {
    stub_w021c8_args[0]=a; stub_w021c8_args[1]=b; stub_w021c8_args[2]=c;
    stub_w021c8_calls++;
}
u16 stub_w02a66_calls, stub_w02b20_calls, stub_w02dbe_calls;
void WOVR_ALT_02A66(void) { stub_w02a66_calls++; }
void WOVR_ALT_02B20(void) { stub_w02b20_calls++; }
void WOVR_ALT_02DBE(void) { stub_w02dbe_calls++; }
u16 stub_w031a0_calls, stub_w033c3_args[1], stub_w033c3_calls;
void WOVR_ALT_031A0(void) { stub_w031a0_calls++; }
void WOVR_ALT_033C3(u16 a) { stub_w033c3_args[0]=a; stub_w033c3_calls++; }
u16 stub_w03420_calls, stub_w04b20_calls, stub_w051a5_calls;
void WOVR_ALT_03420(void) { stub_w03420_calls++; }
void WOVR_ALT_04B20(void) { stub_w04b20_calls++; }
void WOVR_ALT_051A5(void) { stub_w051a5_calls++; }
u16 stub_w03ac8_args[2], stub_w03ac8_calls, stub_w03acd_args[3], stub_w03acd_calls;
void WOVR_ALT_03AC8(u16 a, u16 b) {
    stub_w03ac8_args[0]=a; stub_w03ac8_args[1]=b; stub_w03ac8_calls++;
}
void WOVR_ALT_03ACD(u16 a, u16 b, u16 c) {
    stub_w03acd_args[0]=a; stub_w03acd_args[1]=b; stub_w03acd_args[2]=c;
    stub_w03acd_calls++;
}
u16 stub_w04684_args[3], stub_w04684_calls;
void WOVR_ALT_04684(u16 a, u16 b, u16 c) {
    stub_w04684_args[0]=a; stub_w04684_args[1]=b; stub_w04684_args[2]=c;
    stub_w04684_calls++;
}
u16 stub_w04aa0_args[1], stub_w04aa0_calls, stub_w04aa0_result;
u16 WOVR_ALT_04AA0(u16 a) {
    stub_w04aa0_args[0]=a; stub_w04aa0_calls++;
    return stub_w04aa0_result;
}
u16 stub_w04aaa_args[1], stub_w04aaa_calls;
void WOVR_ALT_04AAA(u16 a) { stub_w04aaa_args[0]=a; stub_w04aaa_calls++; }

/* Batch 129: alternate main-image entries of the record/map scan leaves. */
u16 stub_w01be1_args[3], stub_w01be1_calls, stub_w01be1_result;
u16 WOVR_ALT_01BE1(u16 a, u16 b, u16 c) {
    stub_w01be1_args[0]=a; stub_w01be1_args[1]=b; stub_w01be1_args[2]=c;
    stub_w01be1_calls++; return stub_w01be1_result;
}
u16 stub_w01c04_args[1], stub_w01c04_calls, stub_w01c04_result;
u16 WOVR_ALT_01C04(u16 a) {
    stub_w01c04_args[0]=a; stub_w01c04_calls++; return stub_w01c04_result;
}
u16 stub_w01c45_args[2], stub_w01c45_calls, stub_w01c4a_args[2], stub_w01c4a_calls;
void WOVR_ALT_01C45(u16 a, u16 b) {
    stub_w01c45_args[0]=a; stub_w01c45_args[1]=b; stub_w01c45_calls++;
}
void WOVR_ALT_01C4A(u16 a, u16 b) {
    stub_w01c4a_args[0]=a; stub_w01c4a_args[1]=b; stub_w01c4a_calls++;
}
u16 stub_w01c4d_args[2], stub_w01c4d_calls, stub_w01c4d_result;
u16 WOVR_ALT_01C4D(u16 a, u16 b) {
    stub_w01c4d_args[0]=a; stub_w01c4d_args[1]=b;
    stub_w01c4d_calls++; return stub_w01c4d_result;
}
u16 stub_w01eaf_args[4], stub_w01eaf_calls, stub_w01f20_args[1], stub_w01f20_calls;
void WOVR_ALT_01EAF(u16 a, u16 b, u16 c, u16 d) {
    stub_w01eaf_args[0]=a; stub_w01eaf_args[1]=b;
    stub_w01eaf_args[2]=c; stub_w01eaf_args[3]=d; stub_w01eaf_calls++;
}
void WOVR_ALT_01F20(u16 a) { stub_w01f20_args[0]=a; stub_w01f20_calls++; }
u16 stub_w01f25_args[6], stub_w01f25_calls;
void WOVR_ALT_01F25(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f) {
    stub_w01f25_args[0]=a; stub_w01f25_args[1]=b; stub_w01f25_args[2]=c;
    stub_w01f25_args[3]=d; stub_w01f25_args[4]=e; stub_w01f25_args[5]=f;
    stub_w01f25_calls++;
}
/* Alternate entry inside the WIZARDS main-image formatted-output routine (0x0FED). */
void WOVR_ALT_00FED(void) { }
/* Alternate entry inside a WIZARDS main-image routine (0x30B2). */
void WOVR_ALT_030B2(u16 a, u16 b, u16 c) { (void)a; (void)b; (void)c; }
/* WIZARDS overlay OVR_26E7C (005edfc..005efc4): panel/setup routine (disasm available). */
void WOVR_26E7C(u16 a, u16 b, u16 c) { (void)a; (void)b; (void)c; }
u16 stub_w01fe6_calls, stub_w01fe6_result;
u16 WOVR_ALT_01FE6(void) { stub_w01fe6_calls++; return stub_w01fe6_result; }
u16 stub_w02248_args[7], stub_w02248_calls;
void WOVR_ALT_02248(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f, u16 g) {
    stub_w02248_args[0]=a; stub_w02248_args[1]=b; stub_w02248_args[2]=c;
    stub_w02248_args[3]=d; stub_w02248_args[4]=e; stub_w02248_args[5]=f;
    stub_w02248_args[6]=g; stub_w02248_calls++;
}
u16 stub_w02e34_calls, stub_w03248_args[1], stub_w03248_calls;
void WOVR_ALT_02E34(void) { stub_w02e34_calls++; }
void WOVR_ALT_03248(u16 a) { stub_w03248_args[0]=a; stub_w03248_calls++; }
u32 stub_w03a20_args[3], stub_w03a20_result;
u32 WOVR_ALT_03A20(u16 a, u16 b, u16 c) {
    stub_w03a20_args[0]=a; stub_w03a20_args[1]=b; stub_w03a20_args[2]=c;
    return stub_w03a20_result;
}
u16 stub_w03c25_calls, stub_w03c43_calls, stub_w03c43_result;
void WOVR_ALT_03C25(void) { stub_w03c25_calls++; }
u16 WOVR_ALT_03C43(u16 a) {
    (void)a; stub_w03c43_calls++; return stub_w03c43_result;
}
u16 stub_w03c52_args[1], stub_w03c52_calls, stub_w03c52_result;
u16 WOVR_ALT_03C52(u16 a) {
    stub_w03c52_args[0]=a; stub_w03c52_calls++; return stub_w03c52_result;
}
u16 stub_w03d61_args[1], stub_w03d61_calls, stub_w03d61_result;
u16 WOVR_ALT_03D61(u16 a) {
    stub_w03d61_args[0]=a; stub_w03d61_calls++; return stub_w03d61_result;
}
u16 stub_w03e2f_args[1], stub_w03e2f_calls, stub_w03e2f_result;
u16 WOVR_ALT_03E2F(u16 a) {
    stub_w03e2f_args[0]=a; stub_w03e2f_calls++; return stub_w03e2f_result;
}
u16 stub_w03e52_args[1], stub_w03e52_calls, stub_w03e52_result;
u16 WOVR_ALT_03E52(u16 a) {
    stub_w03e52_args[0]=a; stub_w03e52_calls++; return stub_w03e52_result;
}
u16 stub_w03ea6_args[2], stub_w03ea6_calls;
void WOVR_ALT_03EA6(u16 a, u16 b) {
    stub_w03ea6_args[0]=a; stub_w03ea6_args[1]=b; stub_w03ea6_calls++;
}
u16 stub_w04034_args[2], stub_w04034_calls, stub_w04034_result;
u16 WOVR_ALT_04034(u16 a, u16 b) {
    stub_w04034_args[0]=a; stub_w04034_args[1]=b;
    stub_w04034_calls++; return stub_w04034_result;
}
u16 stub_w04039_args[4], stub_w04039_calls, stub_w04039_result;
u16 WOVR_ALT_04039(u16 a, u16 b, u16 c, u16 d) {
    stub_w04039_args[0]=a; stub_w04039_args[1]=b;
    stub_w04039_args[2]=c; stub_w04039_args[3]=d;
    stub_w04039_calls++; return stub_w04039_result;
}
u16 stub_w0476b_args[1], stub_w0476b_calls, stub_w0476b_result;
u16 WOVR_ALT_0476B(u16 a) {
    stub_w0476b_args[0]=a; stub_w0476b_calls++; return stub_w0476b_result;
}
u16 stub_w047b1_args[3], stub_w047b1_calls, stub_w047b1_result;
u16 WOVR_ALT_047B1(u16 a, u16 b, u16 c) {
    stub_w047b1_args[0]=a; stub_w047b1_args[1]=b; stub_w047b1_args[2]=c;
    stub_w047b1_calls++; return stub_w047b1_result;
}
u16 stub_w051b9_args[2], stub_w051b9_calls, stub_w051b9_result;
u16 WOVR_ALT_051B9(u16 a, u16 b) {
    stub_w051b9_args[0]=a; stub_w051b9_args[2]=b; stub_w051b9_calls++; return stub_w051b9_result;
}

/* Batch 130: alternate main-image entries of the list/resource leaves. */
u16 stub_w01c3b_args[5], stub_w01c3b_calls;
void WOVR_ALT_01C3B(u16 a, u16 b, u16 c, u16 d, u16 e) {
    stub_w01c3b_args[0]=a; stub_w01c3b_args[1]=b; stub_w01c3b_args[2]=c;
    stub_w01c3b_args[3]=d; stub_w01c3b_args[4]=e; stub_w01c3b_calls++;
}
u16 stub_w01cc3_calls, stub_w034a0_calls, stub_w034a0_result = 0xffff;
void WOVR_ALT_01CC3(void) { stub_w01cc3_calls++; }
u16 WOVR_ALT_034A0(void) { stub_w034a0_calls++; return stub_w034a0_result; }
u16 stub_w01fb4_args[4], stub_w01fb4_calls;
void WOVR_ALT_01FB4(u16 a, u16 b, u16 c, u16 d) {
    stub_w01fb4_args[0]=a; stub_w01fb4_args[1]=b;
    stub_w01fb4_args[2]=c; stub_w01fb4_args[3]=d; stub_w01fb4_calls++;
}
u16 stub_w02caa_args[2], stub_w02caa_calls;
void WOVR_ALT_02CAA(u16 a, u16 b) {
    stub_w02caa_args[0]=a; stub_w02caa_args[1]=b; stub_w02caa_calls++;
}
u16 stub_w0384d_args[4], stub_w0384d_calls;
void WOVR_ALT_0384D(u16 a, u16 b, u16 c, u16 d) {
    stub_w0384d_args[0]=a; stub_w0384d_args[1]=b;
    stub_w0384d_args[2]=c; stub_w0384d_args[3]=d; stub_w0384d_calls++;
}
u16 stub_w038dc_args[2], stub_w038dc_calls;
void WOVR_ALT_038DC(u16 a, u16 b) {
    stub_w038dc_args[0]=a; stub_w038dc_args[1]=b; stub_w038dc_calls++;
}
u16 stub_w03934_args[1], stub_w03934_calls, stub_w03a15_calls;
void WOVR_ALT_03934(u16 a) { stub_w03934_args[0]=a; stub_w03934_calls++; }
void WOVR_ALT_03A15(void) { stub_w03a15_calls++; }
u16 stub_w0477f_args[1], stub_w0477f_calls, stub_w0477f_result;
u16 WOVR_ALT_0477F(u16 a) {
    stub_w0477f_args[0]=a; stub_w0477f_calls++; return stub_w0477f_result;
}
u16 stub_w047a2_args[1], stub_w047a2_calls, stub_w047a2_result;
u16 WOVR_ALT_047A2(u16 a) { stub_w047a2_args[0]=a; stub_w047a2_calls++; return stub_w047a2_result; }

/* Batch 131: alternate main-image entries of the score/reset leaves. */
u16 stub_w02048_args[5], stub_w02048_calls;
void WOVR_ALT_02048(u16 a, u16 b, u16 c, u16 d, u16 e) {
    stub_w02048_args[0]=a; stub_w02048_args[1]=b; stub_w02048_args[2]=c;
    stub_w02048_args[3]=d; stub_w02048_args[4]=e; stub_w02048_calls++;
}
u16 stub_w021be_args[2], stub_w021be_calls;
void WOVR_ALT_021BE(u16 a, u16 b) {
    stub_w021be_args[0]=a; stub_w021be_args[1]=b; stub_w021be_calls++;
}
u16 stub_w0222a_args[6], stub_w0222a_calls;
void WOVR_ALT_0222A(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f) {
    stub_w0222a_args[0]=a; stub_w0222a_args[1]=b; stub_w0222a_args[2]=c;
    stub_w0222a_args[3]=d; stub_w0222a_args[4]=e; stub_w0222a_args[5]=f;
    stub_w0222a_calls++;
}
u16 stub_w02939_args[2], stub_w02939_calls, stub_w030eb_args[3], stub_w030eb_calls;
void WOVR_ALT_02939(u16 a, u16 b) {
    stub_w02939_args[0]=a; stub_w02939_args[1]=b; stub_w02939_calls++;
}
void WOVR_ALT_030EB(u16 a, u16 b, u16 c) {
    stub_w030eb_args[0]=a; stub_w030eb_args[1]=b; stub_w030eb_args[2]=c;
    stub_w030eb_calls++;
}
u16 stub_w03c2a_args[1], stub_w03c2a_calls, stub_w03c2a_result;
u16 WOVR_ALT_03C2A(u16 a) {
    stub_w03c2a_args[0]=a; stub_w03c2a_calls++; return stub_w03c2a_result;
}
u16 stub_w03c48_args[2], stub_w03c48_calls, stub_w03c48_result;
u16 WOVR_ALT_03C48(u16 a, u16 b) {
    stub_w03c48_args[0]=a; stub_w03c48_args[1]=b;
    stub_w03c48_calls++; return stub_w03c48_result;
}

u16 stub_w03c4d_args[2], stub_w03c4d_calls, stub_w03c4d_result;
u16 WOVR_ALT_03C4D(u16 a, u16 b) {
    stub_w03c4d_args[0]=a; stub_w03c4d_args[1]=b;
    stub_w03c4d_calls++; return stub_w03c4d_result;
}

u16 stub_w02c8d_args[3], stub_w02c8d_calls;
void WOVR_ALT_02C8D(u16 a, u16 b, u16 c) {
    stub_w02c8d_args[0]=a; stub_w02c8d_args[1]=b; stub_w02c8d_args[2]=c;
    stub_w02c8d_calls++;
}
u16 stub_w043a5_args[3], stub_w043a5_calls, stub_w043a5_result;
u16 WOVR_ALT_043A5(u16 a, u16 b, u16 c) {
    stub_w043a5_args[0]=a; stub_w043a5_args[1]=b; stub_w043a5_args[2]=c;
    stub_w043a5_calls++; return stub_w043a5_result;
}
u16 stub_w04b6b_args[9], stub_w04b6b_calls;
void WOVR_ALT_04B6B(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f, u16 g, u16 h, u16 i) {
    stub_w04b6b_args[0]=a; stub_w04b6b_args[1]=b; stub_w04b6b_args[2]=c;
    stub_w04b6b_args[3]=d; stub_w04b6b_args[4]=e; stub_w04b6b_args[5]=f;
    stub_w04b6b_args[6]=g; stub_w04b6b_args[7]=h; stub_w04b6b_args[8]=i;
    stub_w04b6b_calls++;
}
u16 stub_w051d9_args[1], stub_w051d9_calls;
void WOVR_ALT_051D9(u16 a) { stub_w051d9_args[0]=a; stub_w051d9_calls++; }
u16 stub_w08e1_args[3], stub_w08e1_calls;
void WOVR_ALT_008E1(u16 x, u16 y, u16 s) {
    stub_w08e1_args[0] = x; stub_w08e1_args[1] = y;
    stub_w08e1_args[2] = s;
    stub_w08e1_calls++;
}
/* Alternate main-image entries used by the 0x95Dxx/0x963xx detail pages:
 *   0x080D  framed rectangle draw (5 args, cf. MAGIC FUNC_00F19);
 *   0x0936  measured text width returning AX (3 args, cf. FUNC_012C2). */
u16 stub_w080d_args[5], stub_w080d_calls;
void WOVR_ALT_0080D(u16 a, u16 b, u16 c, u16 d, u16 e) {
    stub_w080d_args[0] = a; stub_w080d_args[1] = b;
    stub_w080d_args[2] = c; stub_w080d_args[3] = d;
    stub_w080d_args[4] = e;
    stub_w080d_calls++;
}
u16 stub_w0936_args[3], stub_w0936_calls, stub_w0936_result;
u16 WOVR_ALT_00936(u16 a, u16 b, u16 c) {
    stub_w0936_args[0] = a; stub_w0936_args[1] = b;
    stub_w0936_args[2] = c;
    stub_w0936_calls++;
    return stub_w0936_result;
}
/* Alternate main-image entries of the detail-page renderer:
 *   0x02B2  icon-word cycle (3 args, cf. MAGIC FUNC_00D2E);
 *   0x0A9B  resource lookup by id (2 args, cf. FUNC_0188D);
 *   0x0001  framed text draw (5 args, cf. FUNC_0098D). */
u16 stub_w02b2_args[3], stub_w02b2_calls;
void WOVR_ALT_002B2(u16 a, u16 b, u16 c) {
    stub_w02b2_args[0] = a; stub_w02b2_args[1] = b;
    stub_w02b2_args[2] = c;
    stub_w02b2_calls++;
}
u16 stub_w0a9b_args[2], stub_w0a9b_calls;
void WOVR_ALT_00A9B(u16 a, u16 b) {
    stub_w0a9b_args[0] = a; stub_w0a9b_args[1] = b;
    stub_w0a9b_calls++;
}
u16 stub_w0001_args[5], stub_w0001_calls;
void WOVR_ALT_00001(u16 a, u16 b, u16 c, u16 d, u16 e) {
    stub_w0001_args[0] = a; stub_w0001_args[1] = b;
    stub_w0001_args[2] = c; stub_w0001_args[3] = d;
    stub_w0001_args[4] = e;
    stub_w0001_calls++;
}
/* 0x718AE calls the placeholder target 0x1D8:0x2A (printed as 0x1DAA, an
 * interior of the near pointer normalizer 0x1D9E, so the static target is
 * not the real callee).  The call site shows the interface: an argument word
 * plus two out pointers (count and index list) that are synthetic scratch in
 * the reconstruction.  The recorder fills them from test-set globals. */
u16 stub_w01daa_args[3], stub_w01daa_calls;
u16 stub_w01daa_count, stub_w01daa_list[16];
u16 WOVR_ALT_01DAA(u16 a, u16 cnt, u16 list) {
    u16 i;
    stub_w01daa_args[0] = a; stub_w01daa_args[1] = cnt;
    stub_w01daa_args[2] = list;
    stub_w01daa_calls++;
    WWR16(cnt, stub_w01daa_count);
    for (i = 0; i < stub_w01daa_count && i < 16; ++i)
        WWR16((u16)(list + i * 2), stub_w01daa_list[i]);
    return 0;
}

/* WIZARDS overlay alternate far entry at 0x1920 (its segment is rewritten by
 * the overlay loader; the twin of MAGIC 0x180D EMS space reservation).
 * Records its argument. */
u16 stub_w01920_arg, stub_w01920_calls;
void WOVR_ALT_01920(u16 a) { stub_w01920_arg = a; stub_w01920_calls++; }

/* Batch 132 */
u16 stub_w02da5_calls, stub_w02daf_calls, stub_w02daf_args[3];
void WOVR_ALT_02DA5(void) { stub_w02da5_calls++; }
void WOVR_ALT_02DAF(u16 a,u16 b,u16 c) { stub_w02daf_args[0]=a; stub_w02daf_args[1]=b; stub_w02daf_args[2]=c; stub_w02daf_calls++; }

/* WIZARDS overlay unresolved callees (small wrappers added) */
/* WIZARDS overlay OVR_0762E (003f5ae): UI/setup routine (disasm available). */
void WOVR_0762E(void) { }
/* WIZARDS overlay OVR_1D4B1 (0055431): UI/setup routine (disasm available). */
void WOVR_1D4B1(void) { }
u16  WOVR_27704(u16 a6, u16 a8) { (void)a6; (void)a8; return 0; }

/* WIZARDS overlay OVR_1CF30 - large setup/state function (not yet reconstructed). */
void WOVR_1CF30(void)
{
}

/* Stub for unresolved WIZARDS overlay callee (13 word args, 0x1a bytes). */
void WOVR_9D928(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12,
                u16 a14, u16 a16, u16 a18, u16 a1A, u16 a1C, u16 a1E)
{
    (void)a6; (void)a8; (void)aA; (void)aC; (void)aE; (void)a10; (void)a12;
    (void)a14; (void)a16; (void)a18; (void)a1A; (void)a1C; (void)a1E;
}

/* batch 133 alternate entries */
u16 stub_w023af_result, stub_w023af_calls, stub_w023af_args[1];
u16 WOVR_ALT_023AF(u16 a) {
    stub_w023af_args[0] = a;
    stub_w023af_calls++;
    return stub_w023af_result;
}
u16 stub_w050a0_result, stub_w050a0_calls, stub_w050a0_args[3];
u16 WOVR_ALT_050A0(u16 a, u16 b, u16 c) {
    stub_w050a0_args[0] = a;
    stub_w050a0_args[1] = b;
    stub_w050a0_args[2] = c;
    stub_w050a0_calls++;
    return stub_w050a0_result;
}

/* batch 134 alternate entries */
void stub_w02239_void(u16 a, u16 b, u16 c) { (void)a; (void)b; (void)c; }
void WOVR_ALT_02239(u16 a, u16 b, u16 c) { stub_w02239_void(a,b,c); }
u16 stub_w023d2_result, stub_w023d2_calls, stub_w023d2_args[1];
u16 WOVR_ALT_023D2(u16 a) { stub_w023d2_args[0]=a; stub_w023d2_calls++; return stub_w023d2_result; }
u16 stub_w03ca5_result, stub_w03ca5_calls, stub_w03ca5_args[1];
u16 WOVR_ALT_03CA5(u16 a) { stub_w03ca5_args[0]=a; stub_w03ca5_calls++; return stub_w03ca5_result; }
u16 stub_w0515e_result, stub_w0515e_calls, stub_w0515e_args[3];
u16 WOVR_ALT_0515E(u16 a, u16 b, u16 c) {
    stub_w0515e_args[0]=a; stub_w0515e_args[1]=b; stub_w0515e_args[2]=c;
    stub_w0515e_calls++; return stub_w0515e_result;
}

/* batch 135 alternate entries */
u16 stub_w026a0_result, stub_w026a0_calls, stub_w026a0_args[6];
u16 WOVR_ALT_026A0(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f) {
    stub_w026a0_args[0]=a; stub_w026a0_args[1]=b; stub_w026a0_args[2]=c;
    stub_w026a0_args[3]=d; stub_w026a0_args[4]=e; stub_w026a0_args[5]=f;
    stub_w026a0_calls++; return stub_w026a0_result;
}
u16 stub_w023dc_result, stub_w023dc_calls, stub_w023dc_args[1];
u16 WOVR_ALT_023DC(u16 a) { stub_w023dc_args[0]=a; stub_w023dc_calls++; return stub_w023dc_result; }

/* batch 136 alternate entries */
u16 stub_w03a2f_result, stub_w03a2f_calls, stub_w03a2f_args[1];
u16 WOVR_ALT_03A2F(u16 a) { stub_w03a2f_args[0]=a; stub_w03a2f_calls++; return stub_w03a2f_result; }
u32 stub_w03a39_result, stub_w03a39_calls, stub_w03a39_args[3];
u32 WOVR_ALT_03A39(u16 a, u16 b, u16 c) {
    stub_w03a39_args[0]=a; stub_w03a39_args[1]=b; stub_w03a39_args[2]=c;
    stub_w03a39_calls++; return stub_w03a39_result;
}

/* batch 137 alternate entries */
u16 stub_w05867_result, stub_w05867_calls, stub_w05867_args[5];
u16 WOVR_ALT_05867(u16 a, u16 b, u16 c, u16 d, u16 e) {
    stub_w05867_args[0]=a; stub_w05867_args[1]=b; stub_w05867_args[2]=c;
    stub_w05867_args[3]=d; stub_w05867_args[4]=e;
    stub_w05867_calls++; return stub_w05867_result;
}
u16 stub_w03c75_calls;
void WOVR_ALT_03C75(u16 *a, u16 *b, u16 *c, u16 d) {
    if (a) *a = 0; if (b) *b = 0; if (c) *c = 0; (void)d;
    stub_w03c75_calls++;
}

/* batch 138 alternate entries */
u16 stub_w01db9_calls;
void WOVR_ALT_01DB9(u16 *arr, u16 *count, u16 aA, u16 a8, u16 a6) {
    (void)arr; (void)aA; (void)a8; (void)a6;
    if (count) *count = 0;
    stub_w01db9_calls++;
}

/* batch 139 alternate entries */
u16 stub_w01ebe_calls;
void WOVR_ALT_01EBE(u16 count_off, u16 arr_off) {
    (void)arr_off; WWR16(count_off, 0);
    stub_w01ebe_calls++;
}
u16 stub_w01dc3_calls;
void WOVR_ALT_01DC3(u16 count, u16 arr_off) { (void)count; (void)arr_off; stub_w01dc3_calls++; }

/* batch 140 alternate entries */
u16 stub_w04d52_calls;
void WOVR_ALT_04D52(u16 a, u16 b, u16 c, u16 d, u16 *o1, u16 *o2) {
    (void)a; (void)b; (void)c; (void)d;
    if (o1) *o1 = 0; if (o2) *o2 = 0;
    stub_w04d52_calls++;
}
u16 stub_w029c8_result, stub_w029c8_calls;
u16 WOVR_ALT_029C8(u16 a) { stub_w029c8_calls++; (void)a; return stub_w029c8_result; }
u16 stub_w02b2a_result, stub_w02b2a_calls;
u16 WOVR_ALT_02B2A(void) { stub_w02b2a_calls++; return stub_w02b2a_result; }
u16 stub_w012b6_result, stub_w012b6_calls;
u16 WOVR_ALT_012B6(u16 a, u16 b, u16 c) { (void)a; (void)b; (void)c; stub_w012b6_calls++; return stub_w012b6_result; }
u16 stub_w00981_calls;
void WOVR_ALT_00981(u16 a, u16 b, u16 c, u16 d, u16 e) { (void)a;(void)b;(void)c;(void)d;(void)e; stub_w00981_calls++; }

/* batch 141 alternate entries */
u16 stub_w038e1_result, stub_w038e1_calls;
u16 WOVR_ALT_038E1(void) { stub_w038e1_calls++; return stub_w038e1_result; }

/* batch 142 alternate entries */
u16 stub_w03d57_result, stub_w03d57_calls;
u16 WOVR_ALT_03D57(u16 a, u16 b) { stub_w03d57_calls++; (void)a; (void)b; return stub_w03d57_result; }
u16 stub_w045aa_result, stub_w045aa_calls;
u16 WOVR_ALT_045AA(u16 a) { stub_w045aa_calls++; (void)a; return stub_w045aa_result; }
u16 stub_w05127_result, stub_w05127_calls;
u16 WOVR_ALT_05127(u16 a, u16 b, u16 c) { stub_w05127_calls++; (void)a;(void)b;(void)c; return stub_w05127_result; }
u16 stub_w00cc8_result, stub_w00cc8_calls;
u16 WOVR_ALT_00CC8(u16 a, u16 b, u16 c, u16 d, u16 e) { stub_w00cc8_calls++; (void)a;(void)b;(void)c;(void)d;(void)e; return stub_w00cc8_result; }
u16 stub_w01c91_result, stub_w01c91_calls;
u16 WOVR_ALT_01C91(void) { stub_w01c91_calls++; return stub_w01c91_result; }

/* batch 143 alternate entries */
u16 stub_w03c7f_result, stub_w03c7f_calls;
u16 WOVR_ALT_03C7F(u16 a) { stub_w03c7f_calls++; (void)a; return stub_w03c7f_result; }

/* batch 144 alternate entries */
u16 stub_w03cc3_result, stub_w03cc3_calls;
u16 WOVR_ALT_03CC3(u16 a) { stub_w03cc3_calls++; (void)a; return stub_w03cc3_result; }

/* batch 145 alternate entries */
u16 stub_w02af7_calls;
void WOVR_ALT_02AF7(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f) { (void)a;(void)b;(void)c;(void)d;(void)e;(void)f; stub_w02af7_calls++; }

/* WIZARDS overlay: map draw helpers used by WOVR_97BA5 (0x97BA5). */
#ifndef WFUNC_00890
#define WFUNC_00890(a,b) ((void)(a),(void)(b))
#endif
#ifndef WFUNC_030B2
#define WFUNC_030B2(a,b,c) ((void)(a),(void)(b),(void)(c))
#endif
#ifndef WFUNC_00820
#define WFUNC_00820(a,b,c,d,e) ((void)(a),(void)(b),(void)(c),(void)(d),(void)(e))
#endif
#ifndef WFUNC_048EB
#define WFUNC_048EB() ((void)0)
#endif
#ifndef WFUNC_00968
#define WFUNC_00968(a,b) ((void)(a),(void)(b))
#endif
#ifndef WFUNC_00CAB
#define WFUNC_00CAB(a,b,c) ((void)(a),(void)(b),(void)(c))
#endif
#ifndef WFUNC_008C0
#define WFUNC_008C0(a,b,c,d) ((void)(a),(void)(b),(void)(c),(void)(d))
#endif
#ifndef WFUNC_01B0C
#define WFUNC_01B0C(a,b) ((void)(a),(void)(b))
#endif
#ifndef WFUNC_030EB
#define WFUNC_030EB(a,b,c) ((void)(a),(void)(b),(void)(c))
#endif
#ifndef WFUNC_016F3
#define WFUNC_016F3(a,b,c) ((void)(a),(void)(b),(void)(c))
#endif
#ifndef WFUNC_0199B
#define WFUNC_0199B(a,b) ((void)(a),(void)(b))
#endif
#ifndef WFUNC_014D7
#define WFUNC_014D7(a,b,c) ((void)(a),(void)(b),(void)(c))
#endif

/* 0x97CEB - draw terrain tiles for the visible map window. */
void WOVR_97CEB(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12)
{
    u16 v10 = (a12 == 0) ? 0 : 0x2fa;  /* plane tile offset */
    s16 si = (s16)a8;
    s16 v06 = -1;                       /* last loaded tile index */
    s16 v0e;

    for (v0e = (s16)a10; v0e < (s16)(a10 + aC); v0e++) {
        s16 di = (s16)a6;
        s16 v0c;
        for (v0c = (s16)aE; v0c < (s16)(aE + aA); v0c++) {
            s16 v08 = (v0c >= 0x3c) ? (s16)(v0c - 0x3c) : v0c;
            unsigned map = ((unsigned)WRD16(0x9cb2) << 4)
                         + (u16)(WRD16(0x9cb0) + (u16)(a12 * 0x960u)
                         + (u16)(v0e * 0x3c) + (u16)v08);
            if (mom_rd8(map) == 0) {
                /* blank cell */
                WFUNC_08FE0(di, si, (u16)(di + 0x13), (u16)(si + 0x11), 0);
            } else {
                unsigned terr = ((unsigned)WRD16(0x9cde) << 4)
                              + (u16)(WRD16(0x9cdc) + (u16)(a12 * 0x12c0u)
                              + (u16)(v0e * 0x78) + (u16)((u16)v08 * 2));
                u16 v04 = (u16)(mom_rd16(terr) + v10);
                u16 v02;
                unsigned tptr = ((unsigned)WRD16(0xcc24) << 4)
                              + (u16)(WRD16(0xcc22) + (u16)(v04 * 2));
                v02 = (u16)mom_rd8(tptr);
                WWR16(0xcc26, (u16)mom_rd8(tptr + 1));

                if (v02 & 0x80) {
                    WWR16(0xcc26, (u16)(WRD16(0xcc26) + WRD16(0x6ff4)));
                    v02 &= 0x7f;
                } else if (WRD16(0xcb5c) == 0) {
                    goto next_cell;
                }

                {
                    u16 tile = WRD16(0xcc26);
                    u16 v0a = (u16)(tile * 24u + WRD16(0x760c));
                    if (v06 != (s16)v02) {
                        WFUNC_06D20(v02, WRD16(0xcc28));
                    }
                    WFUNC_128D2(di, si, v0a);
                    v06 = (s16)v02;
                }
            }

            if (WRD16(0x7004) != 0) {
                unsigned dbg;
                WFUNC_048EB();
                WFUNC_00968(0, 0);
                dbg = ((unsigned)WRD16(0x9cd2) << 4)
                    + (u16)(WRD16(0x9cd0) + (u16)(WRD16(0xbd86) * 0x960u)
                    + (u16)(v0e * 0x3c) + (u16)v08);
                WFUNC_09F6B(di, (u16)(si + 0x0c), (u16)mom_rd8(dbg));
                WFUNC_00968(0, 2);
                WFUNC_09F6B(di, si, (u16)v08);
            }
next_cell:
            di = (s16)(di + 0x14);
        }
        si = (s16)(si + 0x12);
    }
}

/* 0x98AD2 - draw road/shore overlay edges for visible map cells. */
void WOVR_98AD2(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12)
{
    s16 si = (s16)a8;
    s16 row;
    for (row = (s16)a10; row < (s16)(a10 + aC); row++) {
        s16 di = (s16)a6;
        s16 col;
        for (col = (s16)aE; col < (s16)(aE + aA); col++) {
            s16 vfe = (col >= 0x3c) ? (s16)(col - 0x3c) : col;
            unsigned map = ((unsigned)WRD16(0x9cb2) << 4)
                         + (u16)(WRD16(0x9cb0) + (u16)(a12 * 0x960u)
                         + (u16)(row * 0x3c) + (u16)vfe);
            unsigned cell;
            u8 flags;
            if (mom_rd8(map) == 0) goto next;

            /* cell pointer: base [9cb6]:[9cb4] + a12*0x960 + (row-1)*0x3c + vfe - 1 */
            cell = ((unsigned)WRD16(0x9cb6) << 4)
                 + (u16)(WRD16(0x9cb4) + (u16)(a12 * 0x960u)
                 + (u16)((s16)(row - 1) * 0x3c) + (u16)vfe - 1u);
            flags = mom_rd8(cell + 0x3d);
            if ((flags & 0x08) == 0) goto next;

            if ((flags & 0x10) == 0) {
                /* plain edge overlays */
                static const u16 off[8] = { 0x01, 0x02, 0x3e, 0x7a, 0x79, 0x78, 0x3c, 0x00 };
                static const u16 pic[8] = { 0xcbb2, 0xcbb4, 0xcbb6, 0xcbb8, 0xcbba, 0xcbbc, 0xcbbe, 0xcbc0 };
                int i;
                for (i = 0; i < 8; i++) {
                    if (mom_rd8(cell + off[i]) & 0x08)
                        WFUNC_10F13(di, si, WRD16(pic[i]));
                }
            } else {
                /* animated/variant edge overlays */
                static const u16 off[8] = { 0x01, 0x02, 0x3e, 0x7a, 0x79, 0x78, 0x3c, 0x00 };
                static const u16 pic[8] = { 0xcba0, 0xcba2, 0xcba4, 0xcba6, 0xcba8, 0xcbaa, 0xcbac, 0xcbae };
                int i;
                for (i = 0; i < 8; i++) {
                    if (mom_rd8(cell + off[i]) & 0x08) {
                        WFUNC_1132C(WRD16(pic[i]), WRD16(0x6ff6));
                        WFUNC_10F13(di, si, WRD16(pic[i]));
                    }
                }
            }
next:
            di = (s16)(di + 0x14);
        }
        si = (s16)(si + 0x12);
    }
}

/* 0x97FD4 - draw unit/city markers for the visible map window. */
void WOVR_97FD4(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12)
{
    s16 si;

    if (WRD16(0x9990) == 0)
        WFUNC_08850(0x00d7, 4, 0x1c6, 0x00b7);
    else
        WFUNC_08850(0x0000, 0x14, 0x00ef, 0x00c7);

    for (si = 0; si < (s16)WRD16(0xbd94); si++) {
        unsigned rec = ((unsigned)WRD16(0x9cbe) << 4)
                     + (u16)(WRD16(0x9cbc) + (u16)(si * 0x72u));
        s16 vfe, vfc, vfa, vf6, vf4;
        u16 vf8, vf2;

        if ((s16)(s8)mom_rd8(rec + 0x11) != (s16)a12) continue;
        vfe = (s16)(s8)mom_rd8(rec + 0x0f);
        vfc = (s16)(s8)mom_rd8(rec + 0x10);

        {
            unsigned map = ((unsigned)WRD16(0x9cb2) << 4)
                         + (u16)(WRD16(0x9cb0) + (u16)(a12 * 0x960u)
                         + (u16)(vfc * 0x3c) + (u16)vfe);
            if (mom_rd8(map) == 0) continue;
        }

        vfe = (s16)(vfe - (s16)aE);
        if (vfe < 0) vfe = (s16)(vfe + 0x3c);
        vfc = (s16)(vfc - (s16)a10);
        if (vfc + 1 < 0) continue;
        if (vfc - 1 >= (s16)aC) continue;
        if (vfe + 1 < 0) continue;
        if (vfe - 1 >= (s16)aA) continue;

        vfa = (s16)(s8)mom_rd8(rec + 0x12);
        vf6 = (s16)((s16)vfe * 0x14 + (s16)a6 - 6);
        vf4 = (s16)((s16)vfc * 0x12 + (s16)a8 - 6);

        if (vfa == 5) {
            /* city */
            vf8 = (mom_rd8(rec + 0x42) != 0) ? WRD16(0xcbd8) : WRD16(0xcbda);
            vf2 = (u16)(((s16)(s8)mom_rd8(rec + 0x14) - 1) / 4);
            if ((s16)vf2 > 4) vf2 = 4;
            WFUNC_1132C(vf8, vf2);
            WFUNC_0199B(vf8, WRD16(0xcb60));
            {
                s16 di;
                for (di = 0; di < 5; di++)
                    WFUNC_149E7(WRD16(0xcb60), (u8)(di + 0xd6), (u8)(di + 0x33));
            }
        } else {
            vf8 = (mom_rd8(rec + 0x42) != 0) ? WRD16(0xcbd8) : WRD16(0xcbda);
            vf2 = (u16)(((s16)(s8)mom_rd8(rec + 0x14) - 1) / 4);
            if ((s16)vf2 > 4) vf2 = 4;
            WFUNC_1132C(vf8, vf2);
            WFUNC_0199B(vf8, WRD16(0xcb60));
            {
                s16 di;
                for (di = 0; di < 5; di++) {
                    s16 v = (s16)(s8)mom_rd8((u16)((u16)(vfa * 0x4c8) + 0x9ee0u));
                    u16 idx = (u16)(mom_rd8((u16)(0x7011 + v * 5 + di)) - 1);
                    WFUNC_149E7(WRD16(0xcb60), (u8)(di + 0xd6), (u8)idx);
                }
            }
        }
        WFUNC_030EB(vf6, vf4, WRD16(0xcb60));
    }
}
#ifndef WFUNC_0199B
#define WFUNC_0199B(a,b) ((void)0)
#endif
#ifndef WFUNC_014D7
#define WFUNC_014D7(a,b,c) ((void)0)
#endif
#ifndef WFUNC_030B2
#define WFUNC_030B2(a,b,c) ((void)0)
#endif
/* 0x98243 - draw up to 6 map markers from far table 0x9CC4. */
void WOVR_98243(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12)
{
    s16 di;
    for (di = 0; di < 6; di++) {
        unsigned ent = ((unsigned)WRD16(0x9cc6) << 4) + (u16)(WRD16(0x9cc4) + (u16)(di * 4));
        s16 si = (s16)(s8)mom_rd8(ent + 0);
        s16 vfe = (s16)(s8)mom_rd8(ent + 1);
        s16 vfc = (s16)(s8)mom_rd8(ent + 2);
        u16 vf8, vf6;
        unsigned map;

        map = ((unsigned)WRD16(0x9cb2) << 4) + (u16)(WRD16(0x9cb0) + (u16)(a12 * 0x960u) + (u16)(vfe * 0x3cu) + (u16)si);
        if (mom_rd8(map) == 0)
            continue;

        si = (s16)(si - (s16)aE);
        if (si < 0) si = (s16)(si + 0x3c);
        vfe = (s16)(vfe - (s16)a10);
        if (vfe < 0 || vfe >= (s16)aC) continue;
        if (si < 0 || si >= (s16)aA) continue;

        vf8 = (u16)(si * 0x14 + (s16)a6);
        vf6 = (u16)(vfe * 0x12 + (s16)a8);

        if ((u16)vfc == 0xffffu) {
            WFUNC_0199B(WRD16(0xcbd4), WRD16(0xcb60));
        } else {
            s16 vfa;
            WFUNC_0199B(WRD16(0xcbd6), WRD16(0xcb60));
            for (vfa = 0; vfa < 5; vfa++) {
                s16 v = (s16)(s8)mom_rd8((u16)((u16)(vfc * 0x4c8) + 0x9ee0u));
                (void)v;
                WFUNC_149E7(WRD16(0xcb60), (u8)(vfa + 0xe0), (u8)(v * 5 + 0xaa));
            }
        }
        (void)vf8; (void)vf6;
        WFUNC_128D2(vf8, vf6, WRD16(0xcb60));
    }
}
#ifndef WFUNC_0132E
#define WFUNC_0132E(a,b) ((void)(a),(void)(b))
#endif
#ifndef WFUNC_011DD
#define WFUNC_011DD(a,b) ((void)(a),(void)(b))
#endif
#ifndef WFUNC_02480
#define WFUNC_02480(a,b,c,d) ((void)(a),(void)(b),(void)(c),(void)(d))
#endif

/* 0x984A1 - draw unit stack markers for the visible map window. */
void WOVR_984A1(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12)
{
    s16 vfe;
    for (vfe = 0; vfe < 0x1e; vfe++) {
        unsigned rec = ((unsigned)WRD16(0x9cce) << 4)
                     + (u16)(WRD16(0x9ccc) + (u16)(vfe * 0x30u));
        s16 vfc;
        u16 vf6, vf8;
        s16 vfa;

        if ((s16)(s8)mom_rd8(rec + 2) != (s16)a12) continue;
        vfc = (s16)(s8)mom_rd8(rec + 3);
        if (vfc == -1) continue;
        if (WRD16(0xbdbe) != 1) continue;

        /* portrait/shape handle from unit type */
        {
            s16 utype = (s16)(s8)mom_rd8((u16)((u16)(vfc * 0x4c8) + 0x9ee0u));
            vf6 = WRD16((u16)(0xcb82 + (u16)(utype * 2)));
        }
        vf8 = (u16)(s8)mom_rd8(rec + 4);

        for (vfa = 0; vfa < (s16)vf8; vfa++) {
            s16 si = (s16)(s8)mom_rd8(rec + 5 + (u16)vfa);
            s16 di = (s16)(s8)mom_rd8(rec + 0x19 + (u16)vfa);
            unsigned map = ((unsigned)WRD16(0x9cb2) << 4)
                         + (u16)(WRD16(0x9cb0) + (u16)(a12 * 0x960u)
                         + (u16)(di * 0x3c) + (u16)si);
            u16 vf2, vf0;
            s16 frame;
            if (mom_rd8(map) == 0) continue;
            si = (s16)(si - (s16)aE);
            if (si < 0) si = (s16)(si + 0x3c);
            di = (s16)(di - (s16)a10);
            if (di < 0 || di >= (s16)aC) continue;
            if (si < 0 || si >= (s16)aA) continue;
            vf2 = (u16)(si * 0x14 + (s16)a6);
            vf0 = (u16)(di * 0x12 + (s16)a8);
            frame = (s16)(((s16)WRD16(0x6ff8) + vfa) % 6);
            WFUNC_1132C(vf6, (u16)frame);
            WFUNC_10F13(vf2, vf0, vf6);
        }

        if ((mom_rd8(rec + 0x2e) & 1) != 0) {
            s16 si = (s16)(s8)mom_rd8(rec + 5);
            s16 di = (s16)(s8)mom_rd8(rec + 0x19);
            unsigned map = ((unsigned)WRD16(0x9cb2) << 4)
                         + (u16)(WRD16(0x9cb0) + (u16)(a12 * 0x960u)
                         + (u16)(di * 0x3c) + (u16)si);
            u16 vf2, vf0;
            u32 t1, t2;
            if (mom_rd8(map) == 0) continue;
            si = (s16)(si - (s16)aE);
            if (si < 0) si = (s16)(si + 0x3c);
            di = (s16)(di - (s16)a10);
            if (di < 0 || di >= (s16)aC) continue;
            if (si < 0 || si >= (s16)aA) continue;
            vf2 = (u16)(si * 0x14 + (s16)a6);
            vf0 = (u16)(di * 0x12 + (s16)a8);

            WFUNC_1132C(WRD16(0xcb5e), 0);
            WFUNC_0199B(WRD16(0xcb5e), WRD16(0xcb60));
            WFUNC_1132C(WRD16(0xcb5e), 0);
            WFUNC_0E917(vf2, vf0, (u16)(vf2 + 0x13), (u16)(vf0 + 0x11), WRD16(0xcb90));

            if ((s16)WRD16(0x6ff4) >= 0) {
                s16 i;
                t1 = WFUNC_0D559();
                WWR16(0x7048, (u16)(t1 & 0xffff));
                WWR16(0x704a, (u16)(t1 >> 16));
                for (i = 0; i < 0x14; i++) {
                    s16 v = (s16)(s8)WRD8((u16)(0x7034 + i));
                    if (WFUNC_0D5A8(4) == 1) v++;
                    if (WFUNC_0D5A8(4) == 1) v--;
                    if (v < -1) v = -1;
                    if (v > 1) v = 1;
                    WWR8((u16)(0x7034 + i), (u8)v);
                }
            }

            t2 = WFUNC_0D559();
            WFUNC_0D548(WRD16(0x7048), WRD16(0x704a));
            WFUNC_14D75(WRD16(0xcb90), 0x32);
            WFUNC_0D548((u16)(t2 & 0xffff), (u16)(t2 >> 16));
            WFUNC_0132E(0x7034, WRD16(0xcb90));
            WFUNC_011DD(0x7034, WRD16(0xcb90));
            WFUNC_02480(0, 0, WRD16(0xcb90), WRD16(0xcb60));
            WFUNC_128D2(vf2, vf0, WRD16(0xcb90));
        }
    }
}
