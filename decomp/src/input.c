/* Fourth batch: BIOS/video shims, keyboard translation, small state flags. */
#include "mom.h"
#ifdef MOM_USE_SDL2
#include "platform_sdl.h"
#include <SDL2/SDL.h>
#endif
#include <stdio.h>

/* ------------------------------------------------------------------ */
/* 0x45de - read cursor position (int 10h/AH=3)                        */
/*   b80300 mov ax,3 ; cd10 int 10h ; cb retf                          */
/* ------------------------------------------------------------------ */
void FUNC_045DE(void) { bios_get_cursor(); }

/* ------------------------------------------------------------------ */
/* 0x4658 / 0x4661 - empty wrappers (push/pop preserved regs)          */
/* ------------------------------------------------------------------ */
void FUNC_04658(void) { }
void FUNC_04661(void) { }

/* ------------------------------------------------------------------ */
/* 0xdfe9 / 0xdfde - one-bit state flag at DS:434e                     */
/* ------------------------------------------------------------------ */
u16 FUNC_0DFE9(void) { return NRD16(0x434e); }
void FUNC_0DFDE(void) { NWR16(0x434e, 1); }

/* ------------------------------------------------------------------ */
/* 0x14583 / 0x1458e / 0x14599 - mouse-button / key state getters     */
/* ------------------------------------------------------------------ */
u16 FUNC_14583(void) { return NRD16(0x439e); }
u16 FUNC_1458E(void) { return NRD16(0x43a0); }
u16 FUNC_14599(void) { return NRD16(0x43a2); }

/* ------------------------------------------------------------------ */
/* 0x145a4 / 0x145b5 - read and clear pending-event counters          */
/*   a19c43 ; sub bx,bx ; 891e9c43                                    */
/* ------------------------------------------------------------------ */
u16 FUNC_145A4(void) {
    u16 v = NRD16(0x439c);
    NWR16(0x439c, 0);
    return v;
}
u16 FUNC_145B5(void) {
    u16 v = NRD16(0x43a4);
    NWR16(0x43a4, 0);
    return v;
}

/* ------------------------------------------------------------------ */
/* 0x3fdf - wait for vertical retrace                                 */
/*   port 3da bit 3: wait 0, then wait 1                               */
/* SDL build: also pumps events and presents so the window stays live. */
/* ------------------------------------------------------------------ */
void FUNC_03FDF(void) {
#ifdef MOM_USE_SDL2
    static Uint32 last_ms;
    static u16 cursor_drawn;
    static u16 cursor_x, cursor_y;
    Uint32 now;
    if (cursor_drawn) { FUNC_148CB(); cursor_drawn = 0; }
    mom_sdl_pump();
    /* Keep emulated mouse state in sync for reconstructed code. */
    cursor_x = mom_sdl_mouse_x();
    cursor_y = mom_sdl_mouse_y();
    NWR16(0x439e, cursor_x);
    NWR16(0x43a0, cursor_y);
    NWR16(0x43a2, mom_sdl_mouse_buttons());
    if (mom_sdl_mouse_buttons()) NWR16(0x43a4, 1);
    if (NRD16(0x438a) != 0) {
        FUNC_14648(cursor_x, cursor_y);
        FUNC_14A74(cursor_x, cursor_y);
        cursor_drawn = 1;
    }
    now = SDL_GetTicks();
    if (now - last_ms >= 16) {
        mom_sdl_present_vram(mom_vram(), 0x10000);
        last_ms = now;
    }
    SDL_Delay(1); /* avoid pegging a CPU when game code polls retrace */
#endif
    while (vga_in(0x3da) & 8) { }   /* 3fe3: in al,dx ; and al,8 ; jne */
    while (!(vga_in(0x3da) & 8)) { }/* 3fe8: ... ; je */
}

/* ------------------------------------------------------------------ */
/* 0xe4ba - alternate page->segment mapping                           */
/*   ax=[41c6] ; ah=al ; al=0 ; shl ax,1 ; shl ax,1 ; += a000          */
/*   => seg = (page << 10) + 0xa000                                    */
/* ------------------------------------------------------------------ */
u16 FUNC_0E4BA(void) {
    u16 page = NRD16(0x41c6);
    u16 seg = (u16)((page << 10) + 0xa000);
    NWR16(0x41c4, seg);
    return seg;
}

/* ------------------------------------------------------------------ */
/* 0x142cd - map BIOS extended key to the game's internal key code     */
/*   Long comparison chain, then a runtime-patched table at CS:6..6e   */
/*   (4-byte records: key word, result word).                          */
/* ------------------------------------------------------------------ */
u16 FUNC_142CD(void) {
    u16 key = bios_get_key_extended();
    u16 ah = (u16)(key >> 8);
    unsigned bx;

    /* full AX comparisons */
    switch (key) {
    case 0x011b: return 0x1b;   /* Esc */
    case 0x4be0: return 1;      /* Left */
    case 0x4de0: return 2;      /* Right */
    case 0x48e0: return 3;      /* Up */
    case 0x50e0: return 4;      /* Down */
    case 0x49e0: return 5;      /* PgUp */
    case 0x51e0: return 6;      /* PgDn */
    case 0x47e0: return 7;      /* Home */
    case 0x4fe0: return 8;      /* End */
    case 0x52e0: return 9;      /* Ins */
    case 0x53e0: return 10;     /* Del */
    case 0x0e08: return 11;     /* Backspace */
    case 0x1c0d: return 12;     /* Enter */
    case 0x0f09: return 13;     /* Tab */
    case 0x3b00: return 14;     /* F1 */
    case 0x3c00: return 15;     /* F2 */
    case 0x3d00: return 16;     /* F3 */
    case 0x3e00: return 17;     /* F4 */
    case 0x3f00: return 18;     /* F5 */
    case 0x4000: return 19;     /* F6 */
    case 0x4100: return 20;     /* F7 */
    case 0x4200: return 21;     /* F8 */
    case 0x4300: return 22;     /* F9 */
    case 0x4400: return 23;     /* F10 */
    case 0x74e0: return 0x80;
    case 0x73e0: return 0x81;
    case 0x8de0: return 0x82;
    case 0x91e0: return 0x83;
    case 0x7400: return 0x80;
    case 0x7300: return 0x81;
    case 0x8d00: return 0x82;
    case 0x9100: return 0x83;
    case 0x7700: return 0x84;
    case 0x8400: return 0x85;
    case 0x7500: return 0x86;
    case 0x7600: return 0x87;
    case 0x092a: return 0;
    case 0xe00d: return 12;
    case 0x1f13: return 0x90;
    case 0x8500: return 0x91;
    case 0x8600: return 0x92;
    default: break;
    }

    /* AH-only comparisons (extended keys reported without E0 prefix) */
    switch (ah) {
    case 0x47: return 0x1a;
    case 0x49: return 0x19;
    case 0x4f: return 0x1c;
    case 0x51: return 0x1d;
    case 0x48: return 3;
    case 0x50: return 4;
    case 0x4b: return 1;
    case 0x4d: return 2;
    case 0x4e: return 0x2b;
    case 0x4a: return 0x2d;
    case 0x4c: return 0x1e;
    default: break;
    }

    /* runtime-patched binding table at CS:6, 26 records of 4 bytes */
    for (bx = 6; bx != 0x6e; bx += 4) {
        if (mom_rd16(bx) == key)
            return mom_rd16(bx + 2);
    }
    return key;
}

/* 0x145c6 - store mouse/event state */
void FUNC_145C6(u16 a, u16 b) {
    NWR16(0x43a4, 1);
    NWR16(0x439e, a);
    NWR16(0x43a0, b);
}

/* 0x145e4 - store mouse/event state (3 args) */
void FUNC_145E4(u16 a, u16 b, u16 c) {
    NWR16(0x43a4, 1);
    NWR16(0x439c, 1);
    NWR16(0x439e, a);
    NWR16(0x43a0, b);
    NWR16(0x43a2, c);
}

/* 0x140ce - set DS:4392 = 1 */
void FUNC_140CE(void) { NWR16(0x4392, 1); }

/* 0x14018 - wait for mouse buttons released (INT 33h AX=3) */
u16 FUNC_14018(void) {
    /* Real code loops on INT 33h until buttons==0. Host shim: just return. */
    (void)mouse_button_shim();
    return 0;
}

/* 0x140dc - mouse teardown/reset */
void FUNC_140DC(void) {
    if (NRD16(0x4390) != 0) {
        (void)FUNC_14018();
        NWR16(0x438e, 0);
        NWR16(0x439c, 0);
        NWR16(0x43a4, 0);
        NWR16(0x43aa, FUNC_1452C());
        NWR16(0x43ac, FUNC_14537());
        /* real code: CLI; INT 33h AX=21h; STI */
    }
    NWR16(0x4390, 0);
}

/* 0x14038 - mouse init/setup (INT 33h). Shims INT 33h; preserves state layout. */
u16 FUNC_14038(void) {
    /* Real code: INT 33h AX=0 detect; if none return. */
    /* Host/SDL path: assume available. */
    NWR16(0x4390, 1);
    NWR16(0x43a6, 0);
    NWR16(0x4394, NRD16(0x43aa));
    NWR16(0x4396, NRD16(0x43ac));
    /* real code: set ranges AX=7/8, wait release, install callback AX=0C */
    (void)FUNC_14018();
    NWR16(0x438e, 0);
    NWR16(0x439c, 0);
    NWR16(0x43a4, 0);
    return 0xffff;
}

/* 0x14124 - install mouse callback variant (INT 33h AX=14h, CX=1) */
void FUNC_14124(void) {
    if (NRD16(0x4390) == 0) return;
    /* real code: install callback ES:DX with CX=1 */
    NWR16(0x438e, 1);
    /* real code: INT 33h AX=3 */
}

/* 0x14159 - install mouse callback variant (INT 33h AX=14h, CX=0x2b) */
void FUNC_14159(void) {
    if (NRD16(0x4390) == 0) return;
    /* real code: install callback ES:DX with CX=0x2b */
    NWR16(0x438e, 1);
    /* real code: INT 33h AX=3 */
}

/* 0x1460e - mouse event: store button/pos state */
void FUNC_1460E(u16 cx_x, u16 dx_y, u16 bx_buttons) {
    u16 b = (u16)(bx_buttons & 3);
    if (b == 0) return;
    NWR16(0x43a2, b);
    NWR16(0x439c, 1);
    NWR16(0x43a4, 1);
    NWR16(0x439e, cx_x);
    NWR16(0x43a0, dx_y);
}

/* 0x1418e - mouse callback handler (INT 33h user callback).
 * bx=buttons, cx=x*2 (raw), dx=y. Saves/restores VGA regs around UI update.
 */
void FUNC_1418E(u16 bx, u16 cx, u16 dx) {
    u16 saved_seq2, saved_gc4, saved_gc8, saved_gc_idx;
    u16 x = (u16)(cx >> 1);
    (void)x;
    NWR16(0x4394, (u16)(cx >> 1));
    NWR16(0x4396, dx);
    if (NRD16(0x43a6) != 0) return; /* reentrancy */
    NWR16(0x43a6, 1);
    FUNC_1460E(cx, dx, bx);
    if (NRD16(0x438e) == 0) {
        NWR16(0x43a6, 0);
        return;
    }
    NWR16(0x438e, 0);

    /* save VGA regs */
    vga_out(0x3c4, 0x02); saved_seq2 = vga_in(0x3c5);
    /* read GC index (port 3ce) / data */
    saved_gc_idx = 0; /* not directly readable in shim; preserve symbolically */
    vga_out(0x3ce, 0x04); saved_gc4 = vga_in(0x3cf);
    vga_out(0x3ce, 0x08); saved_gc8 = vga_in(0x3cf);
    vga_out(0x3cf, 0xff);

    if (NRD16(0x4398) >= 2) FUNC_13F82((u16)(cx >> 1), dx);
    FUNC_148CB();
    FUNC_14648((u16)(cx >> 1), dx);
    FUNC_14A74((u16)(cx >> 1), dx);

    /* restore VGA regs */
    vga_out(0x3c4, 0x02); vga_out(0x3c5, (u8)saved_seq2);
    vga_out(0x3ce, 0x04); vga_out(0x3cf, (u8)saved_gc4);
    vga_out(0x3ce, 0x08); vga_out(0x3cf, (u8)saved_gc8);
    vga_out(0x3ce, (u8)saved_gc_idx);

    NWR16(0x438e, 1);
    NWR16(0x43a6, 0);
}

/* ------------------------------------------------------------------ */
/* 0x1e1fb - set the active input/event mode:                          */
/*   DS:0xa8a0 = arg2, DS:0xa89e = arg1, DS:0x4d1c = 1 and             */
/*   DS:0x4d2c = arg3 when 0 < arg3 < 0xa, else 2.                      */
/* ------------------------------------------------------------------ */
void FUNC_1E1FB(u16 a6, u16 a8, u16 aa) {
    NWR16(0xa8a0, a8);
    NWR16(0xa89e, a6);
    NWR16(0x4d1c, 1);
    if ((s16)aa > 0 && (s16)aa < 0xa) NWR16(0x4d2c, aa);
    else NWR16(0x4d2c, 2);
}

/* ------------------------------------------------------------------ */
/* 0x1b97a - wait for one event-loop pass.                             */
/*   A positive DS:0xa88e actos as a countdown (returns 0 and         */
/*   decrements); a negative value is clamped to 0.  When the panel    */
/*   count DS:0xa898 is <= 1 it returns 0.  Otherwise it runs the big  */
/*   event dispatcher (0x14dae when DS:0x4d20 is set, else 0x16026),   */
/*   flips the video page and returns the dispatcher result.           */
/* ------------------------------------------------------------------ */
u16 FUNC_1B97A(void) {
    u16 r;
    if ((s16)NRD16(0xa88e) > 0) {
        NWR16(0xa88e, (u16)(NRD16(0xa88e) - 1));
        return 0;
    }
    if ((s16)NRD16(0xa88e) < 0) NWR16(0xa88e, 0);
    if ((s16)NRD16(0xa898) <= 1) return 0;
    if (NRD16(0x4d20) != 0) r = FUNC_14DAE();
    else r = FUNC_16026();
    (void)FUNC_0E4CC();
    return r;
}

/* 0x1e00a - move the mouse cursor highlight between panel records.
 *   panel = record index, mx/my = mouse position (0..0x13f / 0..0xc7).
 *   DS:4D20 selects the alternate-page path when clear; DS:4D22 tracks the
 *   current panel (0xffff = none).  Records are 0x26 bytes at A8A2: type
 *   word at +8, word at +0x12. */
static u16 panel_rec_type(u16 index) {
    u16 es = NRD16(0xa8a2);
    return mom_rd16(((unsigned)es << 4) + (u16)(index * 0x26) + 8);
}
static u16 panel_rec_12(u16 index) {
    u16 es = NRD16(0xa8a2);
    return mom_rd16(((unsigned)es << 4) + (u16)(index * 0x26) + 0x12);
}

void FUNC_1E00A(u16 panel, u16 mx, u16 my)
{
    u16 old, ot, nt;

    if ((s16)mx < 0 || mx >= 0x140) return;
    if ((s16)my < 0 || my >= 0xc8) return;

    if (NRD16(0x4d20) == 0) {
        FUNC_148CB();
        FUNC_0E4BA();
        NWR16(0x4d22, panel);
        FUNC_1CF44(panel, 1);
        NWR16(0x4d22, 0xffff);
        FUNC_0E4CC();
        FUNC_14648(mx, my);
        FUNC_14A74(mx, my);
        FUNC_14542(mx, my);
        return;
    }

    FUNC_1426E();
    if (panel == NRD16(0x4d22)) goto restore;

    if (NRD16(0x4d22) == 0xffff) {
        FUNC_148CB();
        NWR16(0x4d22, panel);
        FUNC_1CF44(panel, 1);
        if (panel_rec_type(panel) == 4) {
            mx = FUNC_1452C();
            my = FUNC_14537();
        }
        FUNC_14648(mx, my);
        FUNC_14A74(mx, my);
        FUNC_14542(mx, my);
        goto restore;
    }

    if (NRD16(0x4d22) == panel) goto restore;
    FUNC_148CB();
    old = NRD16(0x4d22);
    ot = panel_rec_type(old);
    nt = panel_rec_type(panel);
    if (!(ot == 3 && nt != 3)) {
        if (ot == 3) FUNC_1CF44(old, 0);
        else if (ot == 0xa) {
            if (nt == 0xa && panel_rec_12(panel) != 0) FUNC_1CF44(old, 0);
        } else FUNC_1CF44(old, 0);
    }
    NWR16(0x4d22, panel);
    FUNC_1CF44(panel, 1);
    if (panel_rec_type(panel) == 4) {
        mx = FUNC_1452C();
        my = FUNC_14537();
    }
    FUNC_14648(mx, my);
    FUNC_14A74(mx, my);
    FUNC_14542(mx, my);
restore:
    FUNC_14286();
}

/* 0x1b8b1 - mouse/panel mode switch.
 * A 0x165-byte resource is registered (0x486b) and resolved to a far pointer
 * stored at DS:0xa8a2/0xa8a4.  Mode 0 (or 2) resets the mouse state: region
 * table reset, DS:4d20 cleared, logical position (0x9e,0x64).  Mode 1
 * installs the hit-test table at DS:4d2e and initializes the mouse; when the
 * mouse is unavailable it falls back to the mode-0 reset.  The cursor area
 * (0x9e,0x64) is captured and the selection state re-initialized. */
void FUNC_1B8B1(u16 mode)
{
    u32 ptr = FUNC_04BFC(FUNC_0486B(0x165));
    NWR16(0xa8a2, (u16)ptr);
    NWR16(0xa8a4, (u16)(ptr >> 16));

    switch (mode) {
    case 1:
        FUNC_13F3E(1, 0x4d2e);
        NWR16(0x4d20, FUNC_14038());
        if (NRD16(0x4d20) == 0) {
            FUNC_140CE();
            NWR16(0xa892, 0x9e);
            NWR16(0xa890, 0x64);
            FUNC_14542(0x9e, 0x64);
        } else {
            NWR16(0x4d20, 1);
        }
        break;
    case 0:
    case 2:
        FUNC_140CE();
        NWR16(0x4d20, 0);
        NWR16(0xa892, 0x9e);
        NWR16(0xa890, 0x64);
        FUNC_14542(0x9e, 0x64);
        break;
    default:
        break;
    }
    FUNC_147F9(0x9e, 0x64);
    NWR16(0xa88e, 0);
    NWR16(0x4d22, 0xffff);
    NWR16(0x4d44, 0);
    FUNC_1A715();
}
