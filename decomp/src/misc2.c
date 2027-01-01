/* Sixth batch: fatal-error path, wrappers, string normalization, EMS. */
#include "mom.h"
#include "platform_sdl.h"
#ifdef MOM_USE_SDL2
#include <SDL2/SDL.h>
#endif
#include <stdio.h>

/* ------------------------------------------------------------------ */
/* 0x4365 - fatal error path: tear down subsystems, then print the     */
/*   message and terminate.  0x45e4 appends CR LF CR LF '$', prints   */
/*   with INT 21h/AH=09 and exits via INT 21h/AH=4C.  Callers pass    */
/*   near strings like "Error- game file ..." or "RND no 0's".        */
/* ------------------------------------------------------------------ */
void fatal_error(u16 message) {
    FUNC_20831();
    FUNC_140DC();
    FUNC_208AE();
    FUNC_07606();
    FUNC_04661();
    FUNC_045DE();
    FUNC_045E4(message);
    {
        u16 i = 0; u8 c;
        fprintf(stderr, "[decomp] fatal_error: ");
        while (i < 200 && (c = NRD8((u16)(message + i))) != 0) { fputc((char)c, stderr); ++i; }
        fputc('\n', stderr);
    }
}

/* ------------------------------------------------------------------ */
/* 0x629e - free an EMS page handle (INT 67h AH=45h)                   */
/* ------------------------------------------------------------------ */
void ems_free_page(u16 handle) {
    if (handle == 0) return;
    (void)ems_free_shim(handle);
}

/* ------------------------------------------------------------------ */
/* 0x763c - release every active EMS handle in the record table.       */
/*   records: 12 bytes each, base DS:0xa5fb, count DS:0x4102.           */
/*   record[0]==1 -> free the handle stored at record[1].              */
/* ------------------------------------------------------------------ */
void release_ems_handles(void) {
    s16 i;
    for (i = 0; i < (s16)NRD16(0x4102); ++i) {
        u16 record = (u16)(0xa5fb + (u16)(12 * i));
        if (NRD8(record) == 1)
            ems_free_page(NRD16((u16)(record + 1)));
    }
}

/* ------------------------------------------------------------------ */
/* 0x43d6 - report that a game file could not be found, then abort.    */
/*   filename: near string; a8/aa/ac are forwarded to 0x131d, which    */
/*   wraps the 0x18bf path-search / 0x10ee game-file loader with a     */
/*   variadic-style tail.  The message is built in the original's      */
/*   0x52-byte stack buffer; here it lives in emulated scratch.        */
/* ------------------------------------------------------------------ */
void report_missing_game_file(u16 filename, u16 a8, u16 aa, u16 ac) {
    u16 handle;
    u16 message = 0xb700;   /* [bp-0x52] scratch buffer */

    FUNC_20831();
    if (FUNC_0E4E2() == 0) {          /* default video page active */
        FUNC_0E525();
        FUNC_1E303();
    }
    FUNC_140DC();                    /* mouse teardown */
    FUNC_208AE();
    FUNC_01DC4();                    /* check FILE slots */
    for (handle = 5; handle < 0x1e; ++handle)
        (void)dos_close_shim(handle); /* INT 21h AH=3eh for handles 5..0x1d */
    release_ems_handles();
    /* stack order: a6=filename a8=filename aa=a8 ac=aa ae=ac a10=0 */
    FUNC_0131D(filename, filename, a8, aa, ac, 0);

    (void)FUNC_02F79(message, 0x3cfd);   /* "Error- game file " */
    (void)FUNC_02F40(message, filename);
    (void)FUNC_02F40(message, 0x3d0f);   /* " could not be found" */
    fatal_error(message);
}

/* ------------------------------------------------------------------ */
/* 0x5c3 / 0x5d2 - wrappers around the shared 0x56c callback          */
/* ------------------------------------------------------------------ */
void FUNC_005C3(u16 a6) { (void)FUNC_0056C(0, 0, a6); }
void FUNC_005D2(u16 a6) { (void)FUNC_0056C(1, 0, a6); }

/* ------------------------------------------------------------------ */
/* 0x13ff2 - mouse button state (only when tracking enabled)          */
/*   int 33h/AX=3 ; BX &= 3                                           */
/* ------------------------------------------------------------------ */
u16 FUNC_13FF2(void) {
    if (NRD16(0x4390) == 0) return 0;
    return mouse_button_shim() & 3;
}

/* ------------------------------------------------------------------ */
/* 0x6035 - uppercase a near string in place, terminating at '.'      */
/*   cmp [bx],60h ; jle ; add al,0e0h  ('a'->'A')                      */
/*   cmp [bx],2eh ; je  mov byte [bx],0                               */
/* ------------------------------------------------------------------ */
void FUNC_06035(u16 str) {
    u16 i = 0;
    for (;;) {
        u8 c = NRD8(str + i);
        if (c == 0) break;
        if (c > 0x60) NWR8(str + i, (u8)(c + 0xe0));
        if (NRD8(str + i) == 0x2e) { NWR8(str + i, 0); break; }
        ++i;
    }
}

/* ------------------------------------------------------------------ */
/* 0x63fc - map four EMS pages around [bp+8] for handle [bp+6]         */
/*   writes page addresses into DS:40ef...40fb, then AX=5000h int 67h  */
/* ------------------------------------------------------------------ */
void FUNC_063FC(u16 array_base, u16 handle) {
    /* The four array words are array_base..array_base+3; DX carries the
     * handle into the INT 67h AX=5000h call. */
    NWR16(0x40ef, array_base);
    NWR16(0x40f3, (u16)(array_base + 1));
    NWR16(0x40f7, (u16)(array_base + 2));
    NWR16(0x40fb, (u16)(array_base + 3));
    (void)handle;
    ems_map_multi_shim(handle, 0x40ef);   /* AX=5000h, CX=4, DS:SI=40efh */
}

/* ------------------------------------------------------------------ */
/* 0x3f48 - short timing wait on the BIOS memory counter              */
/*   loops while (counter - cached) is negative or >= argument        */
/* ------------------------------------------------------------------ */
void FUNC_03F48(u16 v) {
#ifdef MOM_USE_SDL2
    mom_sdl_pump();
    NWR16(0x439e, mom_sdl_mouse_x());
    NWR16(0x43a0, mom_sdl_mouse_y());
    NWR16(0x43a2, mom_sdl_mouse_buttons());
    if (mom_sdl_mouse_buttons()) NWR16(0x43a4, 1);
    FUNC_0C4F4(); /* commit dirty palette to VGA DAC */
    mom_sdl_present_vram(mom_vram(), 0x10000);
    SDL_Delay(v ? (unsigned)v * 16u : 1u);
#else
    int guard = 0;
    for (;;) {
        u16 delta = (u16)(bios_mem_size_shim() - NRD16(0x3cb8));
        if ((s16)delta < 0 || delta >= v || ++guard > 1000)
            return;
    }
#endif
}

/* ------------------------------------------------------------------ */
/* 0x3f7e - wait for BIOS tick delay or bail on input / timeout       */
/*   polls input (142AD/13FF2/145B5), reads BDA tick at phys 0x46c,  */
/*   exits when elapsed >= arg, or when elapsed <0 / >=0x190 / input. */
/* ------------------------------------------------------------------ */
void FUNC_03F7E(u16 delay_ticks) {
#ifdef MOM_USE_SDL2
    mom_sdl_pump();
    NWR16(0x439e, mom_sdl_mouse_x());
    NWR16(0x43a0, mom_sdl_mouse_y());
    NWR16(0x43a2, mom_sdl_mouse_buttons());
    if (mom_sdl_mouse_buttons()) NWR16(0x43a4, 1);
    FUNC_0C4F4(); /* commit dirty palette to VGA DAC */
    mom_sdl_present_vram(mom_vram(), 0x10000);
    SDL_Delay(delay_ticks ? (unsigned)delay_ticks * 55u / 3u : 1u); /* ~18.2Hz ticks */
#else
    int guard = 0;
    if (NRD16(0x3cbc) == 0) return;
    for (;;) {
        u32 tick, base;
        u16 delta;
        if (++guard > 200000) return; /* safety for host tests */
        if (FUNC_142AD() != 0) return;
        if (FUNC_13FF2() != 0) return;
        if (FUNC_145B5() != 0) return;
        tick = bios_tick32();          /* BDA 40:6C == physical 0x46c */
        base = (u32)NRD16(0x3cb8) | ((u32)NRD16(0x3cba) << 16);
        if (tick < base) return;       /* negative delta */
        delta = (u16)(tick - base);
        if ((tick - base) > 0xffffu) return;
        if ((s16)delta < 0) return;
        if (delta >= 0x190) return;    /* timeout / too large */
        if (delta < delay_ticks) continue; /* not elapsed: loop */
        return;                        /* elapsed */
    }
#endif
}

/* ------------------------------------------------------------------ */
/* 0xad2 - compare two packed 20-bit values                           */
/*   A = (DX + (AX>>4)) : (AL & 0xf)                                  */
/*   B = (CX + (BX>>4)) : (BL & 0xf)                                  */
/*   original leaves flags from cmp dx,cx / cmp ax,bx                 */
/* ------------------------------------------------------------------ */
s16 FUNC_00AD2(u16 ax, u16 dx, u16 bx, u16 cx) {
    u16 ahi = (u16)(dx + (ax >> 4));
    u16 bhi = (u16)(cx + (bx >> 4));
    u16 alo = (u16)(ax & 0x0f);
    u16 blo = (u16)(bx & 0x0f);
    /* the original returns with flags from an unsigned cmp */
    if (ahi != bhi) return (s16)(ahi < bhi ? -1 : 1);
    if (alo != blo) return (s16)(alo < blo ? -1 : 1);
    return 0;
}

/* ------------------------------------------------------------------ */
/* 0x63c1 - map four consecutive EMS pages (AX=4400..4403, int 67h)   */
/* ------------------------------------------------------------------ */
void FUNC_063C1(u16 handle, u16 page) {
    u16 i;
    for (i = 0; i < 4; ++i)
        ems_map_shim(handle, (u16)(page + i));
}

/* 0x930b - set near word DS:4314. */
void set_near_word_4314(u16 value) { NWR16(0x4314, value); }

/* 0x9316 - add delta to UI object field 0x10 and store to field 0x44. */
void ui_add_field10_to_field44(u16 delta) {
    u16 base = NRD16(0xa816);
    u16 v = (u16)(FUNC_04719(base, 0x10) + delta);
    FUNC_04759(base, 0x44, v);
}

/* 0x933e - set UI object byte field 0x4A. */
void ui_set_field4a(u16 value) {
    FUNC_04744(NRD16(0xa816), 0x4a, (u8)value);
}

/* 0x9356 - set UI object word field 0x48. */
void ui_set_field48(u16 value) {
    FUNC_04759(NRD16(0xa816), 0x48, value);
}

/* 0x936e - copy 8 signed bytes to 8 words in UI object (offsets 0,2,...,14). */
void ui_store_8_bytes_as_words(u16 src_off) {
    u16 base = NRD16(0xa816);
    int i;
    for (i = 0; i < 8; ++i) {
        s16 v = (s8)NRD8((u16)(src_off + i));
        FUNC_04759(base, (u16)(i * 2), (u16)v);
    }
}

/* 0x922a-0x92de - set UI rect via 0xAB64 then poke mode flag at (*A816)+0x12. */
void ui_set_rect_mode1(u16 x0,u16 y0,u16 x1,u16 y1) { FUNC_0AB64(x0,y0,x1,y1); FUNC_04744(NRD16(0xa816), 0x12, 1); }
void ui_set_rect_mode2(u16 x0,u16 y0,u16 x1,u16 y1) { FUNC_0AB64(x0,y0,x1,y1); FUNC_04744(NRD16(0xa816), 0x12, 2); }
void ui_set_rect_mode3(u16 x0,u16 y0,u16 x1,u16 y1) { FUNC_0AB64(x0,y0,x1,y1); FUNC_04744(NRD16(0xa816), 0x12, 3); }
void ui_set_rect_mode4(u16 x0,u16 y0,u16 x1,u16 y1) { FUNC_0AB64(x0,y0,x1,y1); FUNC_04744(NRD16(0xa816), 0x12, 4); }
void ui_set_rect_mode5(u16 x0,u16 y0,u16 x1,u16 y1) { FUNC_0AB64(x0,y0,x1,y1); FUNC_04744(NRD16(0xa816), 0x12, 5); }

/* 0xab64 - initialize UI/template object fields in *A816 from templates in *A81E. */
void ui_init_template(u16 arg1, u16 arg2, u16 arg3, u16 arg4) {
    u16 a2 = (arg2 >= 0x10) ? 0 : arg2;
    u16 a3 = (arg3 >= 0x10) ? 0 : arg3;
    u16 a4 = (arg4 >= 0x10) ? 0 : arg4;
    u16 obj_seg = NRD16(0xa816);
    u16 tpl_seg = NRD16(0xa81e);
    unsigned obj = (unsigned)obj_seg << 4;
    unsigned tpl = (unsigned)tpl_seg << 4;
    unsigned si;
    unsigned di;
    unsigned i;
    u16 v;

    NWR16(0xa810, arg1);
    NWR16(0xa80e, a2);
    NWR16(0xa80c, a3);
    NWR16(0xa80a, a4);

    /* Copy 4 template blocks (8 words each) from template table. */
    si = tpl + ((unsigned)(a2 & 0x0f) << 4); di = obj + 0x0000; for (i = 0; i < 8; i++) { mom_wr16(di, mom_rd16(si)); di += 2; si += 2; }
    si = tpl + ((unsigned)(a2 & 0x0f) << 4); di = obj + 0x0014; for (i = 0; i < 8; i++) { mom_wr16(di, mom_rd16(si)); di += 2; si += 2; }
    si = tpl + ((unsigned)(a3 & 0x0f) << 4); di = obj + 0x0024; for (i = 0; i < 8; i++) { mom_wr16(di, mom_rd16(si)); di += 2; si += 2; }
    si = tpl + ((unsigned)(a4 & 0x0f) << 4); di = obj + 0x0034; for (i = 0; i < 8; i++) { mom_wr16(di, mom_rd16(si)); di += 2; si += 2; }

    /* Fill fields from tables in the object segment. */
    mom_wr16(obj + 0x10, mom_rd16(obj + 0x16a + (unsigned)arg1 * 2));
    v = mom_rd16(obj + 0x18a + (unsigned)arg1 * 2);
    mom_wr16(obj + 0x46, v);
    mom_wr16(obj + 0x44, (u16)(v + NRD16(0x10)));
    mom_wr16(obj + 0x48, mom_rd16(obj + 0x17a + (unsigned)arg1 * 2));
    mom_wr16(obj + 0x12, 0);

    si = obj + 0x19a + (unsigned)arg1 * 0x60;
    di = obj + 0x4a;
    for (i = 0; i < 0x30; i++) { mom_wr16(di, mom_rd16(si)); di += 2; si += 2; }

    si = obj + 0x49a + (unsigned)arg1 * 0xc0;
    di = obj + 0xaa;
    for (i = 0; i < 0x60; i++) { mom_wr16(di, mom_rd16(si)); di += 2; si += 2; }
}

/* 0x9399 - copy 16 bytes to template area (*A81E)+0xF0 then init template. */
void ui_copy_template_bytes(u16 arg1, u16 src_off) {
    unsigned tpl = (unsigned)NRD16(0xa81e) << 4;
    int i;
    for (i = 0; i < 16; ++i) {
        u8 v = NRD8((u16)(src_off + i));
        mom_wr8(tpl + 0xf0 + (unsigned)i, v);
    }
    /* Original called FUNC_0AB64 with only 2 args; pass zeros for clamped args. */
    ui_init_template(arg1, 0x0f, 0, 0);
}

/* 0x93dd - fill 16 template color slots and 4 UI object bytes with value. */
void ui_fill_template_color_slots(u16 value) {
    unsigned tpl = (unsigned)NRD16(0xa81e) << 4;
    u16 obj_seg = NRD16(0xa816);
    int i;
    for (i = 0; i < 16; ++i) {
        mom_wr8(tpl + (unsigned)(i << 4), (u8)value);
    }
    FUNC_04744(obj_seg, 0x00, (u8)value);
    FUNC_04744(obj_seg, 0x14, (u8)value);
    FUNC_04744(obj_seg, 0x24, (u8)value);
    FUNC_04744(obj_seg, 0x34, (u8)value);
}

/* 0x9454 - save template/UI color slots into near globals. */
void ui_save_template_color_slots(void) {
    u16 tpl_seg = NRD16(0xa81e);
    u16 obj_seg = NRD16(0xa816);
    int i;
    for (i = 0; i < 16; ++i) {
        u8 v = FUNC_04705(tpl_seg, (u16)(i << 4));
        NWR8((u16)(0xa7f6 + i), v);
    }
    NWR8(0xa806, FUNC_04705(obj_seg, 0x00));
    NWR8(0xa807, FUNC_04705(obj_seg, 0x14));
    NWR8(0xa808, FUNC_04705(obj_seg, 0x24));
    NWR8(0xa809, FUNC_04705(obj_seg, 0x34));
}

/* 0x94c2 - restore template/UI color slots from near globals. */
void ui_restore_template_color_slots(void) {
    u16 tpl_seg = NRD16(0xa81e);
    u16 obj_seg = NRD16(0xa816);
    int i;
    for (i = 0; i < 16; ++i) {
        FUNC_04744(tpl_seg, (u16)(i << 4), NRD8((u16)(0xa7f6 + i)));
    }
    FUNC_04744(obj_seg, 0x00, NRD8(0xa806));
    FUNC_04744(obj_seg, 0x14, NRD8(0xa807));
    FUNC_04744(obj_seg, 0x24, NRD8(0xa808));
    FUNC_04744(obj_seg, 0x34, NRD8(0xa809));
}

/* 0x953f-0x961b - copy C string to scratch buffer (DS:9490) then render via helper. */
void ui_draw_cstr_0993f(u16 dst_x, u16 dst_y, u16 src_off, u16 src_seg) {
    FUNC_04EED(0x9490, 0, src_off, src_seg);
    (void)FUNC_0993F(dst_x, dst_y, 0x9490);
}
void ui_draw_cstr_096ed(u16 dst_x, u16 dst_y, u16 src_off, u16 src_seg) {
    FUNC_04EED(0x9490, 0, src_off, src_seg);
    FUNC_096ED(dst_x, dst_y, 0x9490);
}
void ui_draw_cstr_096b8(u16 dst_x, u16 dst_y, u16 src_off, u16 src_seg) {
    FUNC_04EED(0x9490, 0, src_off, src_seg);
    FUNC_096B8(dst_x, dst_y, 0x9490);
}
void ui_draw_cstr_0a0dc(u16 dst_x, u16 dst_y, u16 src_off, u16 src_seg) {
    FUNC_04EED(0x9490, 0, src_off, src_seg);
    FUNC_0A0DC(dst_x, dst_y, 0x9490);
}
void ui_draw_cstr_09873(u16 dst_x, u16 dst_y, u16 src_off, u16 src_seg) {
    FUNC_04EED(0x9490, 0, src_off, src_seg);
    FUNC_09873(dst_x, dst_y, 0x9490);
}
void ui_draw_cstr_0983e(u16 dst_x, u16 dst_y, u16 src_off, u16 src_seg) {
    FUNC_04EED(0x9490, 0, src_off, src_seg);
    FUNC_0983E(dst_x, dst_y, 0x9490);
}

/* 0xa525 - copy arg8:argA into the scratch buffer at 0x9490+arg6 and return
 * the far strcpy's result. */
u16 FUNC_0A525(u16 a6, u16 a8, u16 aa) {
    return FUNC_04EED((u16)(0x9490 + a6), 0, a8, aa);
}

/* 0xa542 - byte at DS:A816:0x44 minus the word at DS:A816:0x10. */
u16 FUNC_0A542(void) {
    u16 seg = NRD16(0xa816);
    return (u16)(FUNC_04705(seg, 0x44) - FUNC_04719(seg, 0x10));
}

/* 0x9647 - format int16 decimal and draw via FUNC_0993F. */
u16 ui_draw_int16(u16 x, u16 y, s16 value) {
    (void)FUNC_02612(value, 0x9490, 10);
    return FUNC_0993F(x, y, 0x9490);
}

/* 0x967e - format int32 decimal and draw via FUNC_0993F. */
u16 ui_draw_int32(u16 x, u16 y, u16 lo, u16 hi) {
    (void)FUNC_02654(lo, hi, 0x9490, 10);
    return FUNC_0993F(x, y, 0x9490);
}

/* 0x96b8 - draw string right-aligned (x adjusted by text width-1). */
u16 ui_draw_cstr_right_aligned(u16 x, u16 y, u16 str_off) {
    u16 w = (u16)(FUNC_0AF46(str_off) - 1);
    return FUNC_0993F((u16)(x - w), y, str_off);
}

/* 0x96ed - draw string centered (x adjusted by half width). */
u16 ui_draw_cstr_centered(u16 x, u16 y, u16 str_off) {
    u16 w = FUNC_0AF46(str_off);
    return FUNC_0993F((u16)(x - (w / 2)), y, str_off);
}

/* 0x9728 - format int16 decimal and draw right-aligned. */
u16 ui_draw_int16_right_aligned(u16 x, u16 y, s16 value) {
    (void)FUNC_02612(value, 0x9490, 10);
    return ui_draw_cstr_right_aligned(x, y, 0x9490);
}

/* 0x975e - format int16 decimal and draw centered. */
u16 ui_draw_int16_centered(u16 x, u16 y, s16 value) {
    (void)FUNC_02612(value, 0x9490, 10);
    return ui_draw_cstr_centered(x, y, 0x9490);
}

/* 0x9794 - format int32 decimal and draw right-aligned. */
u16 ui_draw_int32_right_aligned(u16 x, u16 y, u16 lo, u16 hi) {
    (void)FUNC_02654(lo, hi, 0x9490, 10);
    return ui_draw_cstr_right_aligned(x, y, 0x9490);
}

/* 0x97cd - format int16 decimal and draw via FUNC_0A0DC. */
u16 ui_draw_int16_via_a0dc(u16 x, u16 y, s16 value) {
    (void)FUNC_02612(value, 0x9490, 10);
    return FUNC_0A0DC(x, y, 0x9490);
}

/* 0x9804 - format int32 decimal and draw via FUNC_0A0DC. */
u16 ui_draw_int32_via_a0dc(u16 x, u16 y, u16 lo, u16 hi) {
    (void)FUNC_02654(lo, hi, 0x9490, 10);
    return FUNC_0A0DC(x, y, 0x9490);
}

/* 0x983e - draw string right-aligned via FUNC_0A0DC. */
u16 ui_draw_cstr_right_aligned_a0dc(u16 x, u16 y, u16 str_off) {
    u16 w = (u16)(FUNC_0AF46(str_off) - 1);
    return FUNC_0A0DC((u16)(x - w), y, str_off);
}

/* 0x98ae - format int16 decimal and draw right-aligned via FUNC_0A0DC. */
u16 FUNC_098AE(u16 x, u16 y, s16 value) {
    (void)FUNC_02612(value, 0x9490, 10);
    return FUNC_0983E(x, y, 0x9490);
}

/* 0x98e4 - format int32 decimal and draw right-aligned via FUNC_0A0DC. */
u16 FUNC_098E4(u16 x, u16 y, u16 lo, u16 hi) {
    (void)FUNC_02654(lo, hi, 0x9490, 10);
    return FUNC_0983E(x, y, 0x9490);
}

/* 0x9873 - draw string centered via FUNC_0A0DC. */
u16 ui_draw_cstr_centered_a0dc(u16 x, u16 y, u16 str_off) {
    u16 w = FUNC_0AF46(str_off);
    return FUNC_0A0DC((u16)(x - (w / 2)), y, str_off);
}

/* 0x363a - empty/no-op far function. */
void noop_0363a(void) {}

/* 0x9d11 - set DS:4316 = 1. */
void set_flag_4316(void) { NWR16(0x4316, 1); }

/* 0xbb10 - clear DS:431A. */
void clear_flag_431a(void) { NWR16(0x431a, 0); }

/* 0x14c84 - clear DS:4D14. */
void clear_word_4d14(void) { NWR16(0x4d14, 0); }

/* 0x14c8b - set DS:4D16 = 1. */
void set_word_4d16(void) { NWR16(0x4d16, 1); }

/* 0x479d - initialize scale/default values. */
void init_scale_100(void) { NWR16(0x3d54, 0x0100); NWR16(0x948e, 0x0100); }

/* 0x7ba2 - copy A5E4 -> A5E0. */
void copy_a5e4_to_a5e0(void) { NWR16(0xa5e0, NRD16(0xa5e4)); }

/* 0x7f83 - set full VGA viewport (0,0)-(319,199). */
void vga_set_full_viewport(void) {
    NWR16(0x41b2, 0);
    NWR16(0x41b6, 0x13f);
    NWR16(0x41b4, 0);
    NWR16(0x41b8, 0xc7);
}

/* 0xcc24 - set cursor position globals. */
void set_cursor_pos_431e(u16 x, u16 y) { NWR16(0x431e, x); NWR16(0x4320, y); }

/* 0x15e51 - clear DS:4D44. */
void clear_4d44(void) { NWR16(0x4d44, 0); }
/* 0x15e5c - set DS:4D46 = 1. */
void set_4d46(void) { NWR16(0x4d46, 1); }
/* 0x15e67 - clear DS:4D46. */
void clear_4d46(void) { NWR16(0x4d46, 0); }
/* 0x15e89 - clear mouse/state globals. */
void clear_mouse_state_15e89(void) { NWR16(0x4d68, 0); NWR16(0x4d6a, 0); NWR16(0xa868, 0); }

/* 0x19720 - set DS:4D24/4D26. */
void set_4d24_4d26(u16 a, u16 b) { NWR16(0x4d24, a); NWR16(0x4d26, b); }

/* 0x1a738 - store a small parameter (1..0xe) in DS:4D40, else clear it. */
void FUNC_1A738(u16 v) {
    if ((s16)v > 0 && (s16)v < 0xf) NWR16(0x4d40, v);
    else NWR16(0x4d40, 0);
}

/* 0x1b895 - set A898 = v+1 and mark 4D22 as 0xFFFF. */
void set_a898_and_mark_4d22(u16 v) { NWR16(0xa898, (u16)(v + 1)); NWR16(0x4d22, 0xffff); }

/* 0x1e1e5 - set DS:4D28. */
void set_4d28(u16 v) { NWR16(0x4d28, v); }
/* 0x1e1f0 - set DS:4D28 = 0xFFFF. */
void set_4d28_ffff(void) { NWR16(0x4d28, 0xffff); }

/* 0x1e22b - copy 32-bit value A89E:A8A0 -> A89A:A89C. */
void copy_a89e_a8a0_to_a89a_a89c(void) {
    NWR16(0xa89c, NRD16(0xa8a0));
    NWR16(0xa89a, NRD16(0xa89e));
}

/* 0x1e257 - clear DS:4D1C. */
void clear_4d1c(void) { NWR16(0x4d1c, 0); }
/* 0x1e262 - set DS:4D1C = 1. */
void set_4d1c(void) { NWR16(0x4d1c, 1); }

/* 0x7de - return 1 if value < 0x80 else 0. */
u16 is_below_80(u16 v) { return (v < 0x80) ? 1 : 0; }

/* 0x945 - test flag bit 0x20 in word at ptr+2. */
u16 test_flag_20(u16 ptr) { return (u16)(NRD16((u16)(ptr + 2)) & 0x20); }
/* 0x955 - test flag bit 0x10 in word at ptr+2. */
u16 test_flag_10(u16 ptr) { return (u16)(NRD16((u16)(ptr + 2)) & 0x10); }

/* 0x63b6 - get DS:40E4. */
u16 get_40e4(void) { return NRD16(0x40e4); }
/* 0x775c - get DS:A5F0. */
u16 get_a5f0(void) { return NRD16(0xa5f0); }
/* 0x15ffe - get DS:A86E. */
u16 get_a86e(void) { return NRD16(0xa86e); }
/* 0x16008 - get DS:A86C. */
u16 get_a86c(void) { return NRD16(0xa86c); }
/* 0x16012 - get DS:A86A. */
u16 get_a86a(void) { return NRD16(0xa86a); }
/* 0x1601c - get DS:4D3A. */
u16 get_4d3a(void) { return NRD16(0x4d3a); }
/* 0x1b8a7 - get DS:A898. */
u16 get_a898(void) { return NRD16(0xa898); }
/* 0x1b9d9 - get DS:A88E. */
u16 get_a88e(void) { return NRD16(0xa88e); }

/* 0x15e72 - set A868/4D68/A86A. */
void set_a868_and_4d68(u16 a, u16 b) { NWR16(0xa868, a); NWR16(0x4d68, 1); NWR16(0xa86a, b); }

/* 0x1a715 - init selection state. */
void init_1a715(void) { NWR16(0xa898, 1); NWR16(0x4d22, 0xffff); NWR16(0x4d3a, 0); NWR16(0x4d5a, 0); }

/* 0x1e23e - copy 32-bit value A89A:A89C -> A89E:A8A0. */
void copy_a89a_a89c_to_a89e_a8a0(void) {
    NWR16(0xa8a0, NRD16(0xa89c));
    NWR16(0xa89e, NRD16(0xa89a));
}

/* 0xa4d1-0xa510 - getters for UI template globals. */
u16 get_a810(void) { return NRD16(0xa810); }
u16 get_a80e(void) { return NRD16(0xa80e); }
u16 get_a80c(void) { return NRD16(0xa80c); }
u16 get_a80a(void) { return NRD16(0xa80a); }

/* 0xc1a4 - set DS:431C = 0xFFFF. */
void set_431c_ffff(void) { NWR16(0x431c, 0xffff); }

/* 0x1b465 - clear DS:4D3C. */
void clear_4d3c(void) { NWR16(0x4d3c, 0); }

/* 0x7bad - copy A5E0 -> A5E4. */
void copy_a5e0_to_a5e4(void) { NWR16(0xa5e4, NRD16(0xa5e0)); }

/* 0xcbc6 - BIOS INT 16h AH=00h read key (stubbed). */
u16 bios_read_key(void) {
    /* Original: mov ah,0; int 16h; retf */
    return 0;
}

/* 0x15d6a - clear DS:4D62 and call FUNC_14C92. */
void clear_4d62_and_call_14c92(void) {
    NWR16(0x4d62, 0);
    FUNC_14C92();
}

/* 0xcbba - BIOS INT 10h AH=0Eh teletype output (bell/char), stubbed. */
void bios_tty_bell_0cbba(void) {
    /* Original: xor bx,bx; mov ax,0x0E07; int 10h; retf */
    (void)0;
}

/* 0x965 - DOS INT 21h AH=44 AL=00 ioctl get device info; returns bit 0x80. */
u16 dos_ioctl_devinfo_00965(u16 handle) {
    /* Original: mov ax,4400h; mov bx,handle; int 21h; xchg dx,ax; and ax,0080h */
    (void)handle;
    return 0; /* conservative stub: treat as not character device special */
}

/* 0x26b1 - DOS INT 21h AH=40h with CX=0 (truncate/write zero). */
u16 dos_write_zero_026b1(u16 handle) {
    /* Original: mov bx,[bp+4]; sub cx,cx; sub dx,dx; mov ah,40h; int 21h; ret 2 */
    return mom_dos_write(handle, 0, 0);
}

/* 0x6152 - DOS INT 21h AH=42h lseek using handle in DS:A5DE. */
u16 dos_lseek_a5de(u16 lo, u16 hi, u16 origin) {
    /* Original: ax=origin; ah=42h; bx=[A5DE]; dx=lo; cx=hi; int 21h */
    return dos_seek_shim(NRD16(0xa5de), origin, ((u32)hi << 16) | lo);
}

/* 0xf77 - stack available probe (approximate). */
u16 stack_avail_00f77(void) {
    /* Original computes SP - [009C] - 0x220, clamps to 0, aligns to 0x10. */
    u16 base = NRD16(0x009c);
    u32 avail = (u32)0x1000; /* nominal stack window in flat model */
    if (avail > base + 0x220u) avail = avail - base - 0x220u;
    else avail = 0;
    return (u16)(avail & 0xfff0u);
}

/* 0x1e26d - call indirect far handler if DS:4D1C != 0. */
void call_if_4d1c_indirect_1e26d(void) {
    if (NRD16(0x4d1c) != 0) {
        /* Original: lcall [A89E] (far pointer at DS:A89E) */
        /* Indirect far-call not modeled; keep guard/side-effect boundary explicit. */
    }
}

/* 0xcbcf - wait/delay via timer helpers (0x3F22 then 0x3F48(0x1e)). */
void ui_wait_or_delay_cb(void) {
    FUNC_03F22();
    FUNC_03F48(0x1e);
}

/* 0xdb42 - return 0 if DS:434E==1 else poll input (FUNC_0422E). */
u16 input_poll_or_zero_db42(void) {
    if (NRD16(0x434e) == 1) return 0;
    return FUNC_0422E();
}

/* 0x14c66 - clear/fill buffer at seg DS:4D18, reset DS:4D12/4D14. */
void FUNC_14C66(void) {
    /* Original: ES=[4D18]; DI=0; AX=FFFF; CX=[4D1A]*2; rep stosw; [4D12]=0; [4D14]=0 */
    /* Flat model: cannot directly address real-mode segment; preserve globals. */
    NWR16(0x4d12, 0);
    NWR16(0x4d14, 0);
}

/* 0x15d32 - if DS:4D66!=0: clear buffer, set 4D16, mark 4D62=1. */
void vga_clear_and_mark_15d32(void) {
    if (NRD16(0x4d66) != 0) {
        FUNC_14C66();
        FUNC_14C8B();
        NWR16(0x4d62, 1);
    }
}

/* 0x15d4e - if DS:4D66!=0: reset 4D14/4D16, mark 4D62=0xFFFF. */
void vga_reset_and_mark_15d4e(void) {
    if (NRD16(0x4d66) != 0) {
        FUNC_14C84();
        FUNC_14C8B();
        NWR16(0x4d62, 0xffff);
    }
}

/* 0x9d1c - UI dispatch wrapper: FUNC_09D78(0). */
void ui_dispatch_09d1c(void) {
    FUNC_09D78(0);
}

/* 0x9d2a - toggle dispatch: if the font byte at +0x13 is 1 pass 0 else 1. */
void ui_dispatch_09d2a(void) {
    u16 v = (FUNC_04705(NRD16(0xa816), 0x13) == 1) ? 0 : 1;
    FUNC_09D78(v);
}

/* 0x9d51 - same for value 2. */
void ui_dispatch_09d51(void) {
    u16 v = (FUNC_04705(NRD16(0xa816), 0x13) == 2) ? 0 : 2;
    FUNC_09D78(v);
}

/* 0x9d78 - select a font colour set: copy the eight words at
 * font:[style*0x10+0x14] over the colour table at font:[0] and store the
 * style in font:[0x13]. */
void FUNC_09D78(u16 style) {
    u16 seg = NRD16(0xa816);
    u16 src = (u16)((style << 4) + 0x14);
    u16 si;
    for (si = 0; (s16)si < 0x10; si = (u16)(si + 2))
        FUNC_04759(seg, si, FUNC_04719(seg, (u16)(src + si)));
    FUNC_04744(seg, 0x13, (u8)style);
}

/* 0x7a3d - call FUNC_063C1([A5E6], 0). */
void call_063c1_with_a5e6_zero(void) {
    FUNC_063C1(NRD16(0xa5e6), 0);
}

/* 0x5e63 - printf-like wrapper: FUNC_02F79(0x3E6C, arg). */
void printf_like_05e63(u16 arg) {
    FUNC_02F79(0x3e6c, arg);
}

/* 0x1b9c4 - set DS:A88E and drain/clear input counters; returns the old
 * DS:43A4 value left in AX by the second call. */
u16 set_a88e_and_clear_input_1b9c4(u16 v) {
    NWR16(0xa88e, v);
    (void)FUNC_145A4();
    return FUNC_145B5();
}

/* 0x1e2f1 - re-init the UI input state and select input mode 1. */
u16 FUNC_1E2F1(void) {
    FUNC_1A715();
    return FUNC_1B9C4(1);
}

/* 0x0f67 - sign-extend arg and call FUNC_00F2A. */
u16 wrap_f67(u16 v) {
    s16 sv = (s16)v;
    u16 hi = (sv < 0) ? 0xffff : 0x0000;
    return FUNC_00F2A(v, hi);
}

/* 0x29b7 - wrapper: FUNC_02881(arg, 0x509A). */
u16 wrap_29b7(u16 v) {
    return FUNC_02881(v, 0x509a);
}

/* 0xfad4 - wrapper: FUNC_04759(arg, 4, 0). */
void wrap_fad4(u16 arg) { FUNC_04759(arg, 4, 0); }

/* 0xfaeb - wrapper: FUNC_04719(arg, 4). */
u16 wrap_faeb(u16 arg) { return FUNC_04719(arg, 4); }

/* 0xfb00 - wrapper: FUNC_04719(arg, 6). */
u16 wrap_fb00(u16 arg) { return FUNC_04719(arg, 6); }

/* 0xfb15 - wrapper: FUNC_04719(arg, 0). */
u16 wrap_fb15(u16 arg) { return FUNC_04719(arg, 0); }

/* 0xfb29 - wrapper: FUNC_04719(arg, 2). */
u16 wrap_fb29(u16 arg) { return FUNC_04719(arg, 2); }

/* 0x11c58 - wrapper: FUNC_04719(DS:A7D4, 4). */
void wrap_11c58(void) { (void)FUNC_04719(NRD16(0xa7d4), 4); }

/* 0x11c6e - wrapper: FUNC_04759(DS:A7D4, 4, arg). */
void wrap_11c6e(u16 arg) { FUNC_04759(NRD16(0xa7d4), 4, arg); }

/* 0x17c6d - wait for key (FUNC_142AD) then read map (FUNC_142CD). */
void wait_key_then_read_17c6d(void) {
    while (FUNC_142AD() == 0) {
        /* busy wait */
    }
    (void)FUNC_142CD();
}

/* 0x00ec9 - DOS unlink (AH=41h). Returns 0 on success, else FUNC_00781(error). */
u16 dos_unlink_00ec9(u16 path_off) {
    /* Original: mov ah,41h; mov dx,[bp+6]; int 21h; jb err; xor ax,ax; jmp done; err: push ax; call FUNC_00781 */
    (void)path_off;
    return 0; /* stub: pretend success */
}

/* 0x2f25 - 5-arg forwarder to FUNC_02DAD. */
u16 wrap_02f25(u16 a, u16 b, u16 c, u16 d, u16 e) {
    return FUNC_02DAD(a, b, c, d, e);
}

/* 0x65e6 - wrapper: FUNC_0660B(arg, 0). */
u16 wrap_065e6(u16 arg) { return FUNC_0660B(arg, 0); }

/* 0x65f8 - wrapper: FUNC_0660B(arg, 1). */
u16 wrap_065f8(u16 arg) { return FUNC_0660B(arg, 1); }

/* 0x4c4e - set DS:A5C2/A5C0 and call FUNC_01477. */
void set_a5c0_a5c2_and_call_04c4e(u16 arg) {
    NWR16(0xa5c2, (u16)(arg - 1));
    NWR16(0xa5c0, 4);
    FUNC_01477(NRD16(0xa5c0), NRD16(0xa5c2));
}

/* 0x681f - wrapper: FUNC_06852(a,b,0,c). */
u16 wrap_0681f(u16 a, u16 b, u16 c) { return FUNC_06852(a, b, 0, c); }

/* 0x6838 - wrapper: FUNC_06852(a,b,1,c). */
u16 wrap_06838(u16 a, u16 b, u16 c) { return FUNC_06852(a, b, 1, c); }

/* 0x00541 - DOS get current drive (AH=19h), store drive+1 to *out. */
void dos_get_current_drive_00541(u16 out_off) {
    /* Original: mov ah,19h; int 21h; inc ax (al+1, ah=0); mov [si],ax */
    NWR16(out_off, (u16)(dos_current_drive + 1));
}

/* 0x00852 - printable ASCII test (0x20..0x7E). */
u16 is_printable_ascii_20_7e(u16 ch) {
    if (ch >= 0x20 && ch <= 0x7e) return 1;
    return 0;
}

/* ------------------------------------------------------------------ */
/* 0x5e76 - LBX/EMS resource error reporter.                            */
/*   Builds  "<msg>.LBX [entry <entry>] <detail>"  in a stack buffer,  */
/*   appends an id-specific explanation and calls fatal_error.         */
/*   id 1..16 selects the explanation; `needed` is only used by id 5.   */
/*   The original uses [bp-0x78]/[bp-0x8c] stack buffers; they are      */
/*   emulated at 0xb800/0xb880 here.                                    */
/* ------------------------------------------------------------------ */
void lbx_error(u16 msg, u16 id, u16 entry, u16 needed) {
    u16 text = 0xb800;
    u16 num = 0xb880;

    (void)FUNC_02F79(text, msg);
    (void)FUNC_02612((s16)entry, num, 10);
    (void)FUNC_02F40(text, 0x3ea3);      /* ".LBX [entry " */
    (void)FUNC_02F40(text, num);
    (void)FUNC_02F40(text, 0x3eb0);      /* "] " */
    switch ((u16)(id - 1)) {
    case 0:  (void)FUNC_02F40(text, 0x3eb3); break;  /* " could not be found." */
    case 1:  (void)FUNC_02F40(text, 0x3ec8); break;  /* " has been corrupted." */
    case 2:
        (void)FUNC_02F79(text, 0x3edd);  /* "Insufficient memory. You need at least " */
        (void)FUNC_02612((s16)NRD16(0xa5c4), num, 10);
        (void)FUNC_02F40(text, num);
        (void)FUNC_02F40(text, 0x3f05);  /* "K free. Try removing all TSR's." */
        break;
    case 3:  (void)FUNC_02F40(text, 0x3f25); break;  /* " was not properly allocated..." */
    case 4:
        (void)FUNC_02F40(text, 0x3f58);  /* " failed to reload. Allocation too small by " */
        (void)FUNC_02612((s16)needed, num, 10);
        (void)FUNC_02F40(text, num);
        (void)FUNC_02F40(text, 0x3f84);  /* " pages" */
        break;
    case 5:  break;                     /* 0x6006: no extra text */
    case 6:  (void)FUNC_02F40(text, 0x3f8b); break;  /* " is not an LBX file" */
    case 7:  (void)FUNC_02F40(text, 0x3f9f); break;  /* " exceeds number of LBX entries" */
    case 8:  (void)FUNC_02F40(text, 0x3fbe); break;  /* " has an incorrect record size" */
    case 9:  (void)FUNC_02F40(text, 0x3fdc); break;  /* " exceeds number of defined records" */
    case 10:
        (void)FUNC_02F79(text, msg);
        (void)FUNC_02F40(text, 0x3e9e);  /* ".LBX" */
        (void)FUNC_02F40(text, 0x3fff);  /* " cannot be reloaded into EMS..." */
        break;
    case 11: (void)FUNC_02F40(text, 0x4036); break;  /* " EMM loading error..." */
    case 12: (void)FUNC_02F40(text, 0x405c); break;  /* " Only pictures..." */
    case 13:
        (void)FUNC_02F40(text, 0x4036);
        (void)FUNC_02F40(text, 0x408b);  /* " (Reserved EMM) " */
        (void)FUNC_02F40(text, 0x409c);  /* " LBX to" */
        (void)FUNC_02F40(text, 0x4036);
        (void)FUNC_02F40(text, 0x408b);
        break;
    case 14:
        (void)FUNC_02F40(text, 0x409c);
        (void)FUNC_02F40(text, 0x4036);
        (void)FUNC_02F40(text, 0x408b);
        break;
    case 15: (void)FUNC_02F40(text, 0x40a4); break;  /* " Vga file animation..." */
    default: break;
    }
    fatal_error(text);
}

/* ------------------------------------------------------------------ */
/* 0x20a9f - sound-driver error message selector.                      */
/*   17-entry switch (CS:0xf05 jump table, code segment base 0x1fc50). */
/*   Each case copies one or more message fragments into the 0x78-byte  */
/*   stack buffer and then calls fatal_error.  The original's buffer is  */
/*   emulated at 0xb500.                                                */
/* ------------------------------------------------------------------ */
void FUNC_20A9F(u16 index) {
    u16 buf = 0xb500;                   /* [bp-0x78] */

    switch (index) {
    case 0: case 1:
        (void)FUNC_02F79(buf, 0x4dd4);   /* "You selected an invalid sound driver, " */
        (void)FUNC_02F79(buf, 0x4dfb);   /* "reconfigure hardware options" */
        break;
    case 2:
        (void)FUNC_02F79(buf, 0x4e18);   /* "You selected an invalid digi driver, " */
        (void)FUNC_02F79(buf, 0x4dfb);
        break;
    case 3:
        (void)FUNC_02F79(buf, 0x4e3e);   /* "Sound driver is not a valid XMIDI driver, " */
        (void)FUNC_02F79(buf, 0x4dfb);
        break;
    case 4:
        (void)FUNC_02F79(buf, 0x4e69);   /* "Digi driver is not a valid DSP driver, " */
        (void)FUNC_02F79(buf, 0x4dfb);
        break;
    case 5:
        (void)FUNC_02F79(buf, 0x4e91);   /* "Music " */
        (void)FUNC_02F79(buf, 0x4e98);   /* "I/O parameters are incorrect, " */
        (void)FUNC_02F79(buf, 0x4dfb);
        break;
    case 6:
        (void)FUNC_02F79(buf, 0x4eb7);   /* "Music I/O parameters are incorrect, " */
        (void)FUNC_02F79(buf, 0x4dfb);
        break;
    case 7: case 8:
        (void)FUNC_02F79(buf, 0x4edc);   /* "Digi Driver " */
        (void)FUNC_02F79(buf, 0x4dfb);
        break;
    case 9:
        (void)FUNC_02F79(buf, 0x4ee9);   /* "Not a valid sound file" */
        break;
    case 10:
        (void)FUNC_02F79(buf, 0x4f00);   /* "Couldn't load XMIDI file" */
        break;
    case 11:
        (void)FUNC_02F79(buf, 0x4f19);   /* "Sequence did not register" */
        break;
    case 12:
        (void)FUNC_02F79(buf, 0x4f33);   /* "Timbre not found" */
        break;
    case 13:
        (void)FUNC_02F79(buf, 0x4f44);   /* "Could not load" */
        (void)FUNC_02F79(buf, 0x4f53);   /* "Not a valid" */
        (void)FUNC_02F40(buf, 0x4ef4);   /* " sound file" */
        break;
    case 14: case 15:
        (void)FUNC_02F79(buf, 0x4f53);
        (void)FUNC_02F40(buf, 0x4ef4);
        break;
    case 16:
        (void)FUNC_02F79(buf, 0x4f5f);   /* "Could not load sound file" */
        break;
    default:
        break;
    }
    fatal_error(buf);
}

/* ------------------------------------------------------------------ */
/* 0x62b8 - read `count` bytes from an EMS handle at a 32-bit offset    */
/*   into a far destination.                                           */
/*   args: dst_off, dst_seg, ems_off_lo, ems_off_hi, count, handle     */
/*   The offset is shifted left twice: the high word becomes the first  */
/*   logical page, the low word >> 2 the offset inside the 16K page.   */
/*   Four logical pages are mapped to physical pages 0..3, then the    */
/*   bytes are copied from the EMS window at DS:40e4.                  */
/* ------------------------------------------------------------------ */
void FUNC_062B8(u16 dst_off, u16 dst_seg, u16 ems_off_lo, u16 ems_off_hi,
                u16 count, u16 handle) {
    u32 off = (((u32)ems_off_hi << 16) | ems_off_lo) << 2;
    u16 page = (u16)(off >> 16);
    u16 in_page = (u16)((u16)off >> 2);
    unsigned src;
    u16 i;

    if (dst_seg == 0) dst_seg = (u16)(DS_BASE >> 4);
    (void)ems_map_page_shim(0, page, handle);
    (void)ems_map_page_shim(1, (u16)(page + 1), handle);
    (void)ems_map_page_shim(2, (u16)(page + 2), handle);
    (void)ems_map_page_shim(3, (u16)(page + 3), handle);
    src = ((unsigned)NRD16(0x40e4) << 4) + in_page;
    for (i = 0; i < count; ++i)
        mom_wr8(((unsigned)dst_seg << 4) + (u16)(dst_off + i),
                mom_rd8((unsigned)(src + i)));
}

/* ------------------------------------------------------------------ */
/* 0x75b1 - find a resource record by name (case-insensitive).          */
/*   Records are 12 bytes at DS:0xa5f2: name[9] at +0, type byte at +9, */
/*   handle word at +10; count is DS:0x4102.  Returns the handle (0     */
/*   when not found) and stores the sign-extended type in DS:0xa5ec.    */
/* ------------------------------------------------------------------ */
u16 FUNC_075B1(u16 name) {
    u16 handle = 0;
    s16 i;
    for (i = 0; i < (s16)NRD16(0x4102) && handle == 0; ++i) {
        u16 rec = (u16)(0xa5f2 + (u16)(12 * i));
        if (FUNC_02F9B(name, rec) == 0) {
            handle = NRD16((u16)(rec + 10));
            NWR16(0xa5ec, (u16)(s16)(s8)NRD8((u16)(rec + 9)));
        }
    }
    return handle;
}

/* ------------------------------------------------------------------ */
/* 0x155e - split an EMS-heap block: shrink `block_seg` by `size`      */
/*   and make a used block of `size` at the high end.  Block header:   */
/*   [0]=size, [2]=previous block segment.  Returns 4.                 */
/* ------------------------------------------------------------------ */
u32 FUNC_0155E(u16 block_seg, u16 size) {
    unsigned hb = (unsigned)block_seg << 4;
    u16 remaining = (u16)(mom_rd16(hb) - size);
    u16 new_seg = (u16)(block_seg + remaining);
    unsigned hn = (unsigned)new_seg << 4;
    mom_wr16(hb, remaining);
    mom_wr16(hn, size);
    mom_wr16((unsigned)(hn + 2), block_seg);
    mom_wr16(((unsigned)(u16)(new_seg + size) << 4) + 2, new_seg);
    return ((u32)new_seg << 16) | 4;
}

/* head of the EMS heap segment list (originally CS:0x133b) */
u16 ems_heap_head;

/* ------------------------------------------------------------------ */
/* 0x1417 - remove segment `seg` from the EMS heap segment list.       */
/*   A = seg:[6] (next), B = seg:[4] (prev); link B<->A and make B the  */
/*   list head.  When the segment is alone the head is cleared.        */
/* ------------------------------------------------------------------ */
void FUNC_01417(u16 seg) {
    unsigned sb = (unsigned)seg << 4;
    if (seg == mom_rd16(sb + 6)) {
        ems_heap_head = 0;
        return;
    }
    {
        u16 next = mom_rd16(sb + 6);
        u16 prev = mom_rd16(sb + 4);
        mom_wr16(((unsigned)prev << 4) + 6, next);
        mom_wr16(((unsigned)next << 4) + 4, prev);
        ems_heap_head = prev;
    }
}

/* ------------------------------------------------------------------ */
/* 0x1440 - insert segment `seg` into the EMS heap segment list, or    */
/*   start a new self-linked list.                                      */
/* ------------------------------------------------------------------ */
void FUNC_01440(u16 seg) {
    unsigned sb = (unsigned)seg << 4;
    u16 head = ems_heap_head;
    if (head == 0) {
        ems_heap_head = seg;
        mom_wr16(sb + 4, seg);
        mom_wr16(sb + 6, seg);
        return;
    }
    {
        unsigned hb = (unsigned)head << 4;
        u16 next = mom_rd16(hb + 6);
        mom_wr16(hb + 6, seg);
        mom_wr16(sb + 4, head);
        mom_wr16(((unsigned)next << 4) + 4, seg);
        mom_wr16(sb + 6, next);
    }
}

/* ------------------------------------------------------------------ */
/* 0x1758 - carve an EMS-heap block covering address a6:a4.           */
/*   Computes the paragraph count for a6 relative to DS:0x90, clamps   */
/*   it to DS:0xa8, resizes the DOS block and records the new limit    */
/*   in DS:0xa8/0xa6 and the cached size in DS:0x5272.  Returns 1 when */
/*   the block covers the address, 0 on resize failure.                */
/* ------------------------------------------------------------------ */
u16 FUNC_01758(u16 a4, u16 a6) {
    u16 si = (u16)(((u16)(a6 + 1) - NRD16(0x90) + 0x3f) >> 6);
    if (si == NRD16(0x5272)) {
        NWR16(0xa4, a6);
        NWR16(0xa2, a4);
        return 1;
    }
    si = (u16)(si << 6);
    if ((u16)(si + NRD16(0x90)) > NRD16(0xa8))
        si = (u16)(NRD16(0xa8) - NRD16(0x90));
    {
        u16 err = FUNC_01CEA(NRD16(0x90), si);
        if (err == 0xffff) {
            NWR16(0x5272, (u16)(si >> 6));
            return 1;
        }
        NWR16(0xa8, (u16)(NRD16(0x90) + err));
        NWR16(0xa6, 0);
        return 0;
    }
}

/* ------------------------------------------------------------------ */
/* 0x180d - reserve EMS-heap space for a4:a6.                          */
/*   Adds the request to the current top DS:0xa4:0xa2, rejects it when */
/*   the high word exceeds 0xf, checks the packed sum against the heap */
/*   bounds DS:0x9e/0xa0 and DS:0xa6/0xa8, then commits it through     */
/*   0x1758.  Returns the previous top in DX:AX or 0xffff:0xffff.      */
/* ------------------------------------------------------------------ */
u32 FUNC_0180D(u16 a4, u16 a6) {
    u32 v = ((u32)NRD16(0xa4) << 4) + NRD16(0xa2);
    v += ((u32)a6 << 16) + a4;
    if ((v >> 16) > 0x0f) return 0xffffffffu;
    {
        u16 ax = NRD16(0xa2);
        u16 dx = NRD16(0xa4);
        u32 sum = FUNC_00721(ax, dx, a4, a6);
        u16 s_ax = (u16)sum;
        u16 s_dx = (u16)(sum >> 16);
        u16 old_a4 = NRD16(0xa4);
        u16 old_a2 = NRD16(0xa2);
        if (FUNC_00AD2(s_ax, s_dx, NRD16(0x9e), NRD16(0xa0)) < 0)
            return 0xffffffffu;
        if (FUNC_00AD2(s_ax, s_dx, NRD16(0xa6), NRD16(0xa8)) > 0)
            return 0xffffffffu;
        if (FUNC_01758(s_ax, s_dx) == 0)
            return 0xffffffffu;
        return ((u32)old_a4 << 16) | old_a2;
    }
}

/* base / current segment of the EMS heap (originally CS:0x1337 / :0x1339) */
u16 ems_heap_base;
u16 ems_heap_cur;

/* ------------------------------------------------------------------ */
/* 0x14a0 - initialize the EMS heap with a first block of `size`       */
/*   paragraphs.  Aligns the top to a paragraph, reserves the space     */
/*   through 0x180d and sets up the first block header.  Returns 4 or  */
/*   0 on failure.                                                     */
/* ------------------------------------------------------------------ */
u32 FUNC_014A0(u16 size) {
    u32 r = FUNC_0180D(0, 0);
    if ((u16)r & 0x0f)
        (void)FUNC_0180D((u16)(0x10 - ((u16)r & 0x0f)), 0);
    r = FUNC_0180D((u16)(size << 4), (u16)(size >> 12));
    if ((u16)r == 0xffff) return 0;
    ems_heap_base = (u16)(r >> 16);
    ems_heap_cur = (u16)(r >> 16);
    mom_wr16((unsigned)ems_heap_cur << 4, size);
    mom_wr16(((unsigned)ems_heap_cur << 4) + 2, ems_heap_cur);
    return ((u32)ems_heap_cur << 16) | 4;
}

/* ------------------------------------------------------------------ */
/* 0x1504 - allocate `size` paragraphs from the EMS heap.             */
/*   Like 0x14a0 but links the new block to the previous current one   */
/*   in its header.  Returns 4 or 0.                                    */
/* ------------------------------------------------------------------ */
u32 FUNC_01504(u16 size) {
    u32 r = FUNC_0180D((u16)(size << 4), (u16)(size >> 12));
    u16 seg;
    if ((u16)r == 0xffff) return 0;
    seg = (u16)(r >> 16);
    if ((u16)r & 0x0f) {
        u32 r2 = FUNC_0180D((u16)(0x10 - ((u16)r & 0x0f)), 0);
        if ((u16)r2 == 0xffff) return 0;
        seg = (u16)(seg + 1);
    }
    {
        u16 prev = ems_heap_cur;
        ems_heap_cur = seg;
        mom_wr16((unsigned)seg << 4, size);
        mom_wr16(((unsigned)seg << 4) + 2, prev);
    }
    return ((u32)seg << 16) | 4;
}

/* ------------------------------------------------------------------ */
/* 0x1581 - allocate from the EMS heap (the far-heap malloc).         */
/*   size = size_hi:size_lo in bytes.  The request is rounded up to    */
/*   paragraphs (+0x13 bytes, then >>4), rejected when the high part   */
/*   is too large, then satisfied from the free list (exact fit is     */
/*   unlinked, a larger block is split) or by growing the heap.        */
/*   Returns the allocated block as segment:4 in DX:AX (0 on error).   */
/* ------------------------------------------------------------------ */
u32 FUNC_01581(u16 size_lo, u16 size_hi) {
    u16 ax = size_lo, dx = size_hi;
    if ((u16)(ax | dx) == 0) return ((u32)dx << 16) | ax;
    {
        u16 s = (u16)(ax + 0x13);
        u16 c = (u16)(s < ax ? 1 : 0);
        u16 d = (u16)(dx + c);
        if (d < dx) return 0;                 /* carry out of the high add */
        ax = s;
        dx = d;
    }
    if (dx & 0xfff0) return 0;
    ax = (u16)(ax >> 4);
    dx = (u16)(dx << 4);
    ax = (u16)(ax | ((dx & 0xff) << 8));
    dx = ems_heap_base;
    if (dx == 0) return FUNC_014A0(ax);
    dx = ems_heap_head;
    if (dx == 0) return FUNC_01504(ax);
    {
        u16 start = dx;
        for (;;) {
            if (mom_rd16((unsigned)dx << 4) >= ax) break;
            dx = mom_rd16(((unsigned)dx << 4) + 6);
            if (dx == start) return FUNC_01504(ax);
        }
        if (mom_rd16((unsigned)dx << 4) > ax)
            return FUNC_0155E(dx, ax);
        FUNC_01417(dx);
        mom_wr16(((unsigned)dx << 4) + 2, mom_rd16(((unsigned)dx << 4) + 8));
        return ((u32)dx << 16) | 4;
    }
}

/* ------------------------------------------------------------------ */
/* 0x490a / 0x4954 - allocate `size` paragraphs (+0x10 bytes) from    */
/*   the EMS heap.  Both entries are byte-identical in the original.   */
/*   Stores DX:AX in DS:0xa5c2/0xa5c0 and returns the segment + 1,     */
/*   or 0 on failure.                                                  */
/* ------------------------------------------------------------------ */
static u16 ems_alloc_core(u16 size) {
    u32 v = FUNC_006E2((u32)size, 4);
    u32 r;
    v += 0x10;
#ifdef MOM_USE_SDL2
    /* SDL host: use monotonic bump allocator to avoid broken/overlapping
     * heap state when EMS/heap init is incomplete. */
    {
        static u32 bump = 0x50000;
        static int dbg = 0;
        u32 need_bytes = ((u32)size + 1u) * 16u + 0x20u;
        u32 seg;
        if (bump + need_bytes < 0xE0000u) {
            seg = (bump + 15u) & ~15u;
            bump = seg + ((u32)size + 1u) * 16u;
            seg >>= 4;
            mom_wr16((unsigned)seg * 16u + 4, 0x12fa);
            mom_wr16((unsigned)seg * 16u + 6, 0x4ecf);
            mom_wr16((unsigned)seg * 16u + 8, (u16)(size + 1u));
            mom_wr16((unsigned)seg * 16u + 10, (u16)(size + 1u));
            NWR16(0xa5c2, (u16)seg);
            NWR16(0xa5c0, 4);

            return (u16)(seg + 1u);
        }
    }
#endif
    r = FUNC_01581((u16)v, (u16)(v >> 16));
    NWR16(0xa5c2, (u16)(r >> 16));
    NWR16(0xa5c0, (u16)r);
    if (((u16)r | (u16)(r >> 16)) == 0) {
        /* Host fallback for SDL/uninitialized-heap runs: bump-allocate a valid
         * block from high mom image memory so resource loading can proceed. */
        static u32 bump = 0x70000;
        u32 need_bytes = ((u32)size + 1u) * 16u + 0x20u;
        u32 seg;
        if (bump + need_bytes < 0xF0000u) {
            seg = (bump + 15u) & ~15u;
            bump = seg + ((u32)size + 1u) * 16u;
            seg >>= 4;
            mom_wr16((unsigned)seg * 16u + 4, 0x12fa);
            mom_wr16((unsigned)seg * 16u + 6, 0x4ecf);
            mom_wr16((unsigned)seg * 16u + 8, (u16)(size + 1u));
            mom_wr16((unsigned)seg * 16u + 10, (u16)(size + 1u));
            NWR16(0xa5c2, (u16)seg);
            NWR16(0xa5c0, 4);
            return (u16)(seg + 1u);
        }
        return 0;
    }
    {
        u16 res = (u16)((u16)(r >> 16) + 1);
        update_min_free_memory();
        return res;
    }
}

u16 FUNC_0490A(u16 size) { return ems_alloc_core(size); }
u16 FUNC_04954(u16 size) { return ems_alloc_core(size); }

/* ------------------------------------------------------------------ */
/* 0x4c6f - EMS/resource allocation error reporter, then fatal_error. */
/*   id selects the message (1..4); `value` is the block count shown.  */
/*   When DS:434e is set a memory-error prefix is used instead.        */
/*   Stack buffers are emulated at 0xb900/0xb980.                     */
/* ------------------------------------------------------------------ */
void FUNC_04C6F(u16 id, u16 value) {
    u16 text = 0xb900;
    u16 num = 0xb980;
    u16 si = value;

    if (FUNC_0DFE9() != 0) {           /* DS:434e */
        (void)FUNC_02F79(text, 0x3d7b);   /* "Insufficient memory..." */
        (void)FUNC_02612((s16)NRD16(0xa5c4), num, 10);
        (void)FUNC_02F40(text, num);
        (void)FUNC_02F40(text, 0x3da3);
        fatal_error(text);
    }
    switch ((u16)(id - 1)) {
    case 0:
        (void)FUNC_02F79(text, 0x3dc3);
        (void)FUNC_02612((s16)si, num, 10);
        (void)FUNC_02F40(text, 0x3df5);   /* " of " */
        (void)FUNC_02F40(text, num);
        (void)FUNC_02F40(text, 0x3dfa);   /* " blocks" */
        break;
    case 1:
        (void)FUNC_02F79(text, 0x3e02);
        (void)FUNC_02F40(text, 0x3e13);
        (void)FUNC_02F40(text, 0x3e2a);   /* ": Short by " */
        (void)FUNC_02612((s16)si, num, 10);
        (void)FUNC_02F40(text, num);
        (void)FUNC_02F40(text, 0x3dfa);
        break;
    case 2:
        (void)FUNC_02F79(text, 0x3e36);
        (void)FUNC_02612((s16)si, num, 10);
        (void)FUNC_02F40(text, 0x3df5);
        (void)FUNC_02F40(text, num);
        (void)FUNC_02F40(text, 0x3dfa);
        break;
    case 3:
        (void)FUNC_02F79(text, 0x3e02);
        (void)FUNC_02F40(text, 0x3e5e);   /* " (EMM) " */
        (void)FUNC_02F40(text, 0x3e13);
        (void)FUNC_02F40(text, 0x3e2a);
        (void)FUNC_02612((s16)si, num, 10);
        (void)FUNC_02F40(text, num);
        (void)FUNC_02F40(text, 0x3dfa);
        break;
    default:
        break;
    }
    fatal_error(text);
}

/* ------------------------------------------------------------------ */
/* 0x486b - register a resource block of `id` paragraphs.             */
/*   Allocates (id<<4)+0x10 bytes from the EMS heap, stores DX:AX in   */
/*   DS:0xa5c2/0xa5c0 (reporting an allocation error when zero), then  */
/*   fills the block header at segment [a5c2]+1 with the signature    */
/*   {0x12fa,0x4ecf,id,1} and returns that segment.                    */
/* ------------------------------------------------------------------ */
u16 FUNC_0486B(u16 id) {
    u32 base = FUNC_006E2((u32)id, 4);
    u16 block;
    base += 0x10;
    {
        u32 r = FUNC_01581((u16)base, (u16)(base >> 16));
        NWR16(0xa5c2, (u16)(r >> 16));
        NWR16(0xa5c0, (u16)r);
    }
    if ((u16)(NRD16(0xa5c0) | NRD16(0xa5c2)) == 0)
        FUNC_04C6F(1, id);
    block = (u16)(NRD16(0xa5c2) + 1);
    FUNC_04759(block, 4, 0x12fa);
    FUNC_04759(block, 6, 0x4ecf);
    FUNC_04759(block, 8, id);
    FUNC_04759(block, 0x0a, 1);
    update_min_free_memory();
    return block;
}

/* 0x15d7a - allocate a resource block for a6*4 bytes (paragraphs:
 * (a6*4)/16 + 1, signed division) through 0x486B and record it at
 * DS:4d18 with the size a8 (DS:4d64), the a6 value (DS:4d1a) and the
 * active flag DS:4d66 = 1. */
void FUNC_15D7A(u16 a6, u16 a8) {
    s16 v = (s16)(u16)(a6 << 2);
    u16 paras = (u16)(v / 0x10 + 1);
    NWR16(0x4d18, FUNC_0486B(paras));
    NWR16(0x4d66, 1);
    NWR16(0x4d64, a8);
    NWR16(0x4d1a, a6);
}

/* 0x17ce - allocate an EMS block at the 32-bit address a4:a6 if it lies
 * inside the heap bounds [9e:a0]..[a6:a8], returning 0 on success and
 * 0xffff when out of range or the allocation fails. */
u16 FUNC_017CE(u16 lo, u16 hi) {
    if (FUNC_00AD2(lo, hi, NRD16(0x9e), NRD16(0xa0)) < 0) return 0xffff;
    if (FUNC_00AD2(lo, hi, NRD16(0xa6), NRD16(0xa8)) > 0) return 0xffff;
    if (FUNC_01758(lo, hi) == 0) return 0xffff;
    return 0;
}

/* 0x15dff - write the recorded resource block back to the 0x4d71 file
 * (mode argument) when DS:4d66 is set: 4*[4d1a] bytes from segment
 * [4d18], then close the handle and clear DS:4d62. */
void FUNC_15DFF(u16 mode) {
    if (NRD16(0x4d66) != 0) {
        u16 h = open_data_file(0x4d71, mode);
        (void)FUNC_06123(NRD16(0x4d18), 0, (u16)(NRD16(0x4d1a) << 2), 1);
        FUNC_06168();
        NWR16(0x4d62, 0);
        (void)h;
    }
}

/* ------------------------------------------------------------------ */
/* 0x622c - give an EMS handle a name and return its page count.      */
/*   INT 67h AH=43h (BX=handle -> DX pages) then AX=5301h with         */
/*   SI=name offset.  Returns 0 when either call reports an error.    */
/* ------------------------------------------------------------------ */
u16 FUNC_0622C(u16 handle, u16 name_off) {
    u16 pages = ems_handle_pages_shim(handle);
    if (pages == 0xffff) return 0;
    if (ems_name_handle_shim(handle, name_off) != 0) return 0;
    return pages;
}

/* ------------------------------------------------------------------ */
/* 0x6208 - pages allocated to an EMS handle (INT 67h AH=4Ch), 0 on   */
/*   error.                                                            */
/* ------------------------------------------------------------------ */
u16 FUNC_06208(u16 handle) {
    u16 pages = ems_handle_pages_4c_shim(handle);
    return (pages == 0xffff) ? 0 : pages;
}

/* ------------------------------------------------------------------ */
/* 0x7766 - register a resource by name.                               */
/*   a6: size/handle, name: near string, mode: 0 normal / 1 reserved.  */
/*   Searches the 12-byte record table (0xa5f2, count DS:0x4102):      */
/*   - absent: name the EMS handle, store {name, mode, pages}, charge  */
/*     the reserved pool DS:0x4100 (mode 1) and report if it went      */
/*     negative;                                                      */
/*   - present: check the handle has at least a6 pages.                */
/*   Both error reports go through fatal_error and then return.        */
/* ------------------------------------------------------------------ */
u16 FUNC_07766(u16 a6, u16 name, u16 mode) {
    u16 found = 0xffff;
    u16 i;
    u16 si = name;

    if (NRD8(si) == 0) return 0;
    for (i = 0; i < NRD16(0x4102); ++i) {
        if (FUNC_02F9B(si, (u16)(0xa5f2 + (u16)(12 * i))) == 0)
            found = i;
    }
    if (found == 0xffff) {
        u16 rec = (u16)(0xa5f2 + (u16)(12 * NRD16(0x4102)));
        u16 pages;
        (void)FUNC_02F79(rec, si);
        if (mode == 1)
            NWR8(rec, (u8)(-(s8)NRD8(rec)));
        pages = FUNC_0622C(a6, rec);
        if (pages == 0) return 0;
        (void)FUNC_02F79(rec, si);
        NWR8((u16)(rec + 9), (u8)mode);
        NWR16((u16)(rec + 10), pages);
        NWR16(0x4102, (u16)(NRD16(0x4102) + 1));
        if (mode == 1) NWR16(0x4100, (u16)(NRD16(0x4100) - a6));
        if ((s16)NRD16(0x4100) < 0) {
            u16 num = 0xce60;
            (void)FUNC_02612((s16)(-(s16)NRD16(0x4100)), num, 10);
            (void)FUNC_02F79(0x9490, 0x412d);
            (void)FUNC_02F40(0x9490, num);
            (void)FUNC_02F40(0x9490, 0x4147);
            (void)FUNC_02F40(0x9490, si);
            (void)FUNC_02F40(0x9490, 0x4151);
            fatal_error(0x9490);
        }
        return pages;
    }
    {
        u16 rec = (u16)(0xa5f2 + (u16)(12 * found));
        u16 handle = NRD16((u16)(rec + 10));
        if (FUNC_06208(handle) >= a6) return handle;
        (void)FUNC_02612((s16)handle, 0x94f4, 10);
        (void)FUNC_02612((s16)handle, 0x9508, 10);
        (void)FUNC_02612((s16)a6, 0x9526, 10);
        (void)FUNC_02F79(0x9490, si);
        (void)FUNC_02F40(0x9490, 0x4157);
        (void)FUNC_02F40(0x9490, 0x94f4);
        (void)FUNC_02F40(0x9490, 0x4177);
        (void)FUNC_02F40(0x9490, 0x9508);
        (void)FUNC_02F40(0x9490, 0x4177);
        (void)FUNC_02F40(0x9490, 0x9526);
        fatal_error(0x9490);
        return handle;
    }
}

/* ------------------------------------------------------------------ */
/* 0x208ae - tear down the current input/mouse handler.                */
/*   When a handler is active (DS:4d7a or 4d7c set) and installed     */
/*   (DS:4d7e), release it via 0x1ea6a(DS:4db2, ds).  Then reset      */
/*   DS:4d80/4d82 to -1 and clear DS:4d7e.                             */
/* ------------------------------------------------------------------ */
void FUNC_208AE(void) {
    if (NRD16(0x4d7a) != 0 || NRD16(0x4d7c) != 0) {
        if (NRD16(0x4d7e) != 0)
            FUNC_1EA6A(0x4db2, (u16)(DS_BASE >> 4));
    }
    NWR16(0x4d80, 0xffff);
    NWR16(0x4d82, 0xffff);
    NWR16(0x4d7e, 0);
}

/* 0x61d0 - EMS free page count (INT 67h AH=4Bh): BX on success, 0 on error. */
u16 FUNC_061D0(void) {
    u16 pages = 0;
    if (ems_free_pages_shim(&pages) != 0) return 0;
    return pages;
}

/* 0x61ec - EMS total page count (INT 67h AH=42h): BX on success, 0 on error. */
u16 FUNC_061EC(void) {
    u16 pages = 0;
    if (ems_total_pages_shim(&pages) != 0) return 0;
    return pages;
}

/* 0x14cb0 - scan the table at ES:[0x4d18] for a 0xffff word, at most
 * DS:0x4d1a entries; the byte index found (0 if none) is DS:0x4d12. */
u16 FUNC_14CB0(void) {
    u16 es = NRD16(0x4d18);
    u16 limit = (u16)(NRD16(0x4d1a) << 1);
    u16 di = 0;
    NWR16(0x4d12, 0);
    for (;;) {
        if (mom_rd16(((unsigned)es << 4) + di) == 0xffff) break;
        if (di == limit) break;
        di = (u16)(di + 2);
    }
    NWR16(0x4d12, di);
    return di;
}

/* 0x991d - clamp the fourth argument at 0 and forward to 0x9958. */
void FUNC_0991D(u16 a6, u16 a8, u16 aa, u16 ac) {
    u16 si = ac;
    if ((s16)si < 0) si = 0;
    FUNC_09958(a6, a8, aa, si);
}

/* 0x9e6e - draw a framed message unless the 0xDFE9 flag is 1. */
void FUNC_09E6E(u16 a6, u16 a8, u16 aa) {
    if (FUNC_0DFE9() == 1) return;
    FUNC_09F94(a6, a8, aa);
}

/* 0x9e92 - framed message from a far C string (copied to the 0x9490
 * scratch buffer), gated by the 0xDFE9 flag. */
void FUNC_09E92(u16 a6, u16 a8, u16 aA, u16 aC) {
    if (FUNC_0DFE9() == 1) return;
    FUNC_04EED(0x9490, 0, aA, aC);
    FUNC_09F94(a6, a8, 0x9490);
}

/* 0x9ecc - framed message from a decimal word, gated by 0xDFE9. */
void FUNC_09ECC(u16 a6, u16 a8, u16 aA) {
    if (FUNC_0DFE9() == 1) return;
    (void)FUNC_02612((s16)aA, 0x9490, 10);
    FUNC_09F94(a6, a8, 0x9490);
}

/* 0x9f09 - framed message from a decimal 32-bit value, gated by 0xDFE9. */
void FUNC_09F09(u16 a6, u16 a8, u16 aA, u16 aC) {
    if (FUNC_0DFE9() == 1) return;
    (void)FUNC_02654(aA, aC, 0x9490, 10);
    FUNC_09F94(a6, a8, 0x9490);
}

/* 0x9f49 - framed message from an unsigned decimal 32-bit value. */
void FUNC_09F49(u16 a6, u16 a8, u16 aA, u16 aC) {
    if (FUNC_0DFE9() == 1) return;
    (void)FUNC_0263A(aA, 0, 0x9490, 10);
    FUNC_09F94(a6, a8, 0x9490);
}

/* 0x6268 - EMS get handle name (INT 67h AX=5300) into DS:[bp+6],
 * NUL-terminated after 8 characters; 0xffff on success, 0 on error. */
u16 FUNC_06268(u16 buf_off, u16 handle) {
    if (ems_get_name_shim(handle, buf_off) != 0) return 0;
    NWR8((u16)(buf_off + 8), 0);
    return 0xffff;
}

/* 0x4128 - switch to a drive and back: returns 0xffff when the requested
 * drive became current, else 0; the original drive is restored. */
u16 FUNC_04128(u16 drive) {
    u16 old = dos_current_drive;
    u16 ok;
    (void)dos_select_disk_shim(drive);
    ok = (dos_current_drive == (u16)(drive & 0xff)) ? 0xffff : 0;
    (void)dos_select_disk_shim(old);
    return ok;
}

/* 0x129ba - bump the EMS page counter CS:0xC by 3, map it through
 * 0x63FC with the handle at CS:0xE, subtract 0xC000 from SI (an in/out
 * register in the original) and bump the counter once more.
 * Returns the adjusted SI. */
u16 FUNC_129BA(u16 si) {
    u16 bx = (u16)(cs_rd16(0xc) + 3);
    cs_wr16(0xc, bx);
    FUNC_063FC(bx, cs_rd16(0xe));
    cs_wr16(0xc, (u16)(cs_rd16(0xc) + 1));
    return (u16)(si - 0xc000);
}

/* 0x20762 - query the 0xAF dispatch entry for the index at DS:4D80 when
 * DS:4D7E is set and DS:4D84 is not -2; returns the offset (0 otherwise). */
u16 FUNC_20762(void) {
    if (NRD16(0x4d7e) == 0) return 0;
    if (NRD16(0x4d84) == 0xfffe) return 0;
    return (u16)FUNC_1F05C(NRD16(0x4d80));
}

/* 0xa576 - trim a near C string in place: drop leading spaces by copying
 * down, then terminate after the last character when it is a space. */
void FUNC_0A576(u16 str) {
    u16 lead = 0;
    u16 i;
    s16 last = -1;
    while (NRD8((u16)(str + lead)) == 0x20) lead++;
    FUNC_02F79(str, (u16)(str + lead));
    for (i = 0; NRD8((u16)(str + i)) != 0; ++i) {
        if (NRD8((u16)(str + i)) == 0x20) last = (s16)i;
        else last = -1;
    }
    if (last != -1) NWR8((u16)(str + (u16)last), 0);
}

/* 0xaaca - far C string to the 0x9490 scratch buffer, then draw via the
 * five-argument 0xAA1C. */
void FUNC_0AACA(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10) {
    FUNC_04EED(0x9490, 0, aA, aC);
    FUNC_0AA1C(a6, a8, 0x9490, aE, a10);
}

/* ------------------------------------------------------------------ */
/* 0x12efa - map EMS pages for a blitter: bump the page counter at     */
/*   CS:0xF0 by 3, map those four pages for the handle in DX through   */
/*   0x63FC, adjust SI by -0xC000 (in/out register) and bump the       */
/*   counter once more.  AX and BX are preserved.                      */
/* ------------------------------------------------------------------ */
u16 FUNC_12EFA(u16 handle, u16 si) {
    u16 page = (u16)(cs_rd16(0xf0) + 3);
    cs_wr16(0xf0, page);
    FUNC_063FC(page, handle);
    cs_wr16(0xf0, (u16)(cs_rd16(0xf0) + 1));
    return (u16)(si - 0xc000);
}

/* ------------------------------------------------------------------ */
/* 0xec61 - same page-map adjustment with the counter at CS:0x2F8 and  */
/*   the handle at CS:0x2FA.  AX is saved/restored (returned              */
/*   unchanged); the adjusted SI is the useful result.                 */
/* ------------------------------------------------------------------ */
u16 FUNC_0EC61(u16 si) {
    u16 page = (u16)(cs_rd16(0x2f8) + 3);
    cs_wr16(0x2f8, page);
    FUNC_063FC(page, cs_rd16(0x2fa));
    return (u16)(si - 0xc000);
}

/* ------------------------------------------------------------------ */
/* 0xe2a1 - map the next 16 KB EMS window: bump the page counter at    */
/*   CS:0x4, map logical pages CS:[4] and CS:[4]+1 to physical pages 0 */
/*   and 1 for the handle at CS:0x6 (INT 67h AH=44h), then adjust SI   */
/*   by -0x4000 (an in/out register).  Returns the adjusted SI; the    */
/*   original also passes AX back unchanged.                            */
/*   53 push bx ; 8bc8 mov cx,ax ; 2eff060400 inc cs:[4]               */
/*   b80044/b80144 mov ax,4400h/4401h ; cd67 int 67h ; 81ee0040 sub si */
/* ------------------------------------------------------------------ */
u16 FUNC_0E2A1(u16 si) {
    cs_wr16(4, (u16)(cs_rd16(4) + 1));
    (void)ems_map_page_shim(0, cs_rd16(4), cs_rd16(6));
    (void)ems_map_page_shim(1, (u16)(cs_rd16(4) + 1), cs_rd16(6));
    return (u16)(si - 0x4000);
}

/* ------------------------------------------------------------------ */
/* 0xf3f8 - initialize a bitmap descriptor and fill its pixel area:   */
/*   header {w, h, 0xDE0A, 0, 0} at seg:0, then w*h bytes of `color`    */
/*   at seg:0x10.  Returns the colour argument (AX at the end).        */
/* ------------------------------------------------------------------ */
u16 FUNC_0F3F8(u16 w, u16 h, u16 seg, u16 color) {
    u16 count = (u16)(w * h);
    u16 i;
    unsigned base = (unsigned)seg << 4;
    FUNC_04759(seg, 0, w);
    FUNC_04759(seg, 2, h);
    FUNC_04759(seg, 4, 0xde0a);
    FUNC_04759(seg, 6, 0);
    FUNC_04759(seg, 8, 0);
    for (i = 0; i < count; ++i)
        mom_wr8(base + 0x10 + i, (u8)color);
    return color;
}

/* ------------------------------------------------------------------ */
/* 0xf5bf - replace every non-zero pixel of a bitmap with a colour:    */
/*   w/h from the header, then w*h bytes at seg:0x10.                  */
/* ------------------------------------------------------------------ */
void FUNC_0F5BF(u16 seg, u16 color) {
    u16 w = FUNC_04719(seg, 0);
    u16 h = FUNC_04719(seg, 2);
    u16 count = (u16)(w * h);
    u16 i;
    unsigned base = ((unsigned)seg << 4) + 0x10;
    for (i = 0; i < count; ++i) {
        if (mom_rd8(base + i) != 0)
            mom_wr8(base + i, (u8)color);
    }
}

/* ------------------------------------------------------------------ */
/* 0x1144a - clear the pixels of a bitmap whose value lies in the      */
/*   inclusive byte range [lo, hi].  The bitmap is scanned in place.   */
/* ------------------------------------------------------------------ */
void FUNC_1144A(u16 seg, u16 lo, u16 hi) {
    u16 w = FUNC_04719(seg, 0);
    u16 h = FUNC_04719(seg, 2);
    u16 count = (u16)(w * h);
    u16 i;
    unsigned base = ((unsigned)seg << 4) + 0x10;
    for (i = 0; i < count; ++i) {
        u8 v = mom_rd8(base + i);
        if (v >= (u8)lo && v <= (u8)hi)
            mom_wr8(base + i, 0);
    }
}

/* ------------------------------------------------------------------ */
/* 0x11eea - replace a colour in a bitmap with an 8-byte repeating     */
/*   pattern: pixels equal to `color` get pattern[bx], where bx walks   */
/*   (bx += dx) & 7 and dx runs 1..7 cyclically.                        */
/* ------------------------------------------------------------------ */
void FUNC_11EEA(u16 seg, u16 color, u16 pattern) {
    u16 w = FUNC_04719(seg, 0);
    u16 h = FUNC_04719(seg, 2);
    u16 count = (u16)(w * h);
    unsigned base = ((unsigned)seg << 4) + 0x10;
    u8 match = (u8)color;
    u16 bx = 0, dx = 0, di;
    for (di = 0; di < count; ++di) {
        u8 v = mom_rd8(base + di);
        if (v == match)
            mom_wr8(base + di, mom_rd8(NEAR_ADDR((u16)(pattern + bx))));
        bx = (u16)((bx + dx) & 7);
        dx = (u16)((dx + 1) & 7);
    }
}

/* ------------------------------------------------------------------ */
/* 0xbb5f - push a bitmap rectangle (x, y, x+w-1, y+h-1) onto the      */
/*   four parallel 4-entry clip arrays at DS:0xA832/0xA83A/0xA842/      */
/*   0xA84A; the count is DS:0x431A.  Ignored once four are queued.    */
/* ------------------------------------------------------------------ */
void FUNC_0BB5F(u16 x, u16 y, u16 seg) {
    u16 w = FUNC_04719(seg, 0);
    u16 h = FUNC_04719(seg, 2);
    u16 idx = NRD16(0x431a);
    if ((s16)idx >= 4) return;
    NWR16((u16)(0xa84a + 2 * idx), x);
    NWR16((u16)(0xa842 + 2 * idx), y);
    NWR16((u16)(0xa83a + 2 * idx), (u16)(x + w - 1));
    NWR16((u16)(0xa832 + 2 * idx), (u16)(y + h - 1));
    NWR16(0x431a, (u16)(idx + 1));
}

/* ------------------------------------------------------------------ */
/* 0x2d9ce - initialize the global word tables used by the map/wizard */
/*   screen and copy ten 20-byte strings from 0x2932 into 0x88B6.      */
/* ------------------------------------------------------------------ */
void FUNC_2D9CE(void) {
    static const struct { u16 off, val; } init[] = {
        {0x87d4,1},{0x87d6,1},{0x87d8,1},{0x87ec,1},{0x87ee,1},
        {0x87e4,1},{0x87e6,1},{0x87e0,1},{0x87e2,1},{0x87f0,1},
        {0x87e8,0},{0x87f2,1},{0x87da,1},{0x87dc,1},{0x87de,1},
        {0x87ea,1},{0x87f4,1},{0x87f6,1},{0x88b4,1},{0x87fc,0},
        {0x87fe,4},{0x8802,1},{0x8800,1},{0x87fa,1},{0x87f8,2}
    };
    u16 i;
    for (i = 0; i < (u16)(sizeof(init) / sizeof(init[0])); ++i)
        NWR16(init[i].off, init[i].val);
    for (i = 0; i < 8; ++i)
        NWR16((u16)(0x8804 + 2 * i), 0);
    for (i = 0; i < 10; ++i) {
        NWR16((u16)(0x897e + 2 * i), 0);
        NWR16((u16)(0x8992 + 2 * i), 0);
        (void)FUNC_02F79((u16)(0x88b6 + 0x14 * i), 0x2932);
    }
}

/* ------------------------------------------------------------------ */
/* 0x207fd - query the 0xAE dispatch entry for DS:4D80: returns          */
/*   2 when the driver index is unset or below 2, else the handler     */
/*   result.                                                           */
/* ------------------------------------------------------------------ */
u16 FUNC_207FD(void) {
    if (NRD16(0x4d7e) == 0) return 2;
    if ((s16)NRD16(0x4d90) < 2) return 2;
    return (u16)FUNC_1F056(NRD16(0x4d80));
}

/* ------------------------------------------------------------------ */
/* 0x2071a - set the driver volume/percent: clamp to 0..100 and hand   */
/*   it to the 0xB1 dispatch entry.  The original pushes the clamped   */
/*   value (and 0) as extra handler arguments; the dispatch model used */
/*   here only carries the slot index.  Returns 0 when the driver is   */
/*   not active.                                                       */
/* ------------------------------------------------------------------ */
u16 FUNC_2071A(u16 v) {
    if (NRD16(0x4d7e) == 0) return 0;
    if (NRD16(0x4d84) == 0xfffe) return 0;
    if ((s16)v < 0) v = 0;
    if ((s16)v > 0x64) v = 0x64;
    return (u16)FUNC_1F068(NRD16(0x4d80));
}

/* ------------------------------------------------------------------ */
/* 0x20799 - driver update: if the 0xAE handler reports 1, call the   */
/*   0xB1 entry (the original passes 1000 as an extra handler         */
/*   argument; the dispatch model only carries the slot index); then  */
/*   poke the 0x7E entry for DS:4D82 when it is valid and the pending  */
/*   count DS:4D7C is positive.                                        */
/* ------------------------------------------------------------------ */
u16 FUNC_20799(void) {
    u16 ax = 0;
    if (NRD16(0x4d7e) == 0) return 0;
    if (NRD16(0x4d84) != 0xfffe) {
        if ((u16)FUNC_1F056(NRD16(0x4d80)) == 1)
            ax = (u16)FUNC_1F068(NRD16(0x4d80));
    }
    if (NRD16(0x4d82) != 0xffff && (s16)NRD16(0x4d7c) > 0)
        ax = (u16)FUNC_1EFDE(NRD16(0x4d82));
    return ax;
}

/* ------------------------------------------------------------------ */
/* 0xbc1a - scan the 0x60 bytes at [DS:A816]+0x4A for the maximum and  */
/*   add the byte at +0x48; the result drives the sprite/page layout.  */
u16 FUNC_0BC1A(void) {
    u16 seg = NRD16(0xa816);
    u16 max = 0;
    u16 i;
    for (i = 0; i < 0x60; ++i) {
        u16 v = FUNC_04705(seg, (u16)(0x4a + i));
        if ((s16)v > (s16)max) max = v;
    }
    return (u16)(max + FUNC_04705(seg, 0x48));
}

/* ------------------------------------------------------------------ */
/* 0xee71 - copy a whole bitmap record (0x10-byte header + w*h pixels) */
/*   from segment a8 to segment a6.                                    */
/* ------------------------------------------------------------------ */
void FUNC_0EE71(u16 dst_seg, u16 src_seg) {
    u16 w = FUNC_04719(src_seg, 0);
    u16 h = FUNC_04719(src_seg, 2);
    u16 count = (u16)((u16)(w * h) + 0x10);
    far_memcpy(0, dst_seg, 0, src_seg, count);
}

/* ------------------------------------------------------------------ */
/* 0xe60d - copy 0x3e80 bytes from the VGA page at A000:[41C6]-derived  */
/*   segment to the A400 page, with all planes enabled and read map 0. */
/* ------------------------------------------------------------------ */
void FUNC_0E60D(void) {
    u16 ax = (u16)((NRD16(0x41c6) & 0xff) << 8);
    u16 src, dst, i;
    ax = (u16)(ax << 2);
    src = (u16)(ax + 0xa000);
    dst = (u16)(0xa400 - src + 0xa000);
    FUNC_1426E();
    vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
    vga_out(0x3ce, 8); vga_out(0x3cf, 0x00);
    for (i = 0; i < 0x3e80; ++i)
        vga_wr8(dst, i, vga_rd8(src, i));
    vga_out(0x3cf, 0xff);
    FUNC_14286();
}

/* ------------------------------------------------------------------ */
/* 0x208e6 - update the driver state word DS:4D90 from a mode:
 *   0: clear it when a driver is registered (after 0x20831)
 *   1: 1 when a driver with pending work exists, else 0
 *   2: 2/1/0 from the driver count DS:4D7A (no 0x20831 call)
 */
void FUNC_208E6(u16 mode) {
    switch (mode) {
    case 0:
        if (NRD16(0x4d7a) != 0) {
            FUNC_20831();
            NWR16(0x4d90, 0);
        }
        break;
    case 1:
        if (NRD16(0x4d7a) != 0 && (s16)NRD16(0x4d7c) > 0) {
            FUNC_20831();
            NWR16(0x4d90, 1);
        } else {
            FUNC_20831();
            NWR16(0x4d90, 0);
        }
        break;
    case 2:
        if ((s16)NRD16(0x4d7a) > 1) NWR16(0x4d90, 2);
        else if (NRD16(0x4d7a) == 1) NWR16(0x4d90, 1);
        else NWR16(0x4d90, 0);
        break;
    }
}

/* ------------------------------------------------------------------ */
/* 0x17c84 - drain the keyboard and, when the dispatcher is busy,      */
/*   redraw and service the mouse until it has no buttons.  Resets     */
/*   DS:4D3A and consumes the event flags at the end.                  */
/* ------------------------------------------------------------------ */
void FUNC_17C84(void) {
    NWR16(0x4d3a, 0);
    while (FUNC_142AD() != 0)
        (void)FUNC_142CD();
    if (NRD16(0x4d20) != 0) {
        while (FUNC_13FF2() != 0)
            FUNC_1E2B7();
        (void)FUNC_145A4();
        (void)FUNC_145B5();
    }
}

/* 0x2095d - parse the environment string at 0x4dbb into the four-entry
 * drive table: for each space-delimited token whose letter matches
 * 0x4d92[i], the following digits are accumulated in base 0x4d98[i]
 * (digit values from 0x4dc3) and stored through 0x4da0[i].
 * Returns the clamped DS:0xa8c0 selector (0 when unset).
 * The original's 0x7f-byte stack buffer is emulated at 0xb300. */
u16 FUNC_2095D(void) {
    u16 buf = 0xb300;
    u16 p = FUNC_025B3(0x4dbb);
    u16 si, di, ch, idx, acc, digit, k, base;

    if (p == 0) return 0;
    (void)FUNC_02FF5(buf, p, 0x7f);
    if (FUNC_02FDB(buf) == 0) return 0;
    (void)FUNC_03021(buf);
    si = 0;
    while ((s16)si < (s16)FUNC_02FDB(buf)) {
        if (si != 0 && NRD8((u16)(buf + si)) != ' ') {
            si++;
            continue;
        }
        if (NRD8((u16)(buf + si)) == ' ') si++;
        ch = (u16)(s16)(s8)NRD8((u16)(buf + si));
        for (di = 0; di < 4; di++) {
            if (NRD8((u16)(0x4d92 + di)) != ch) continue;
            idx = (u16)(si + 1);
            acc = 0;
            for (;;) {
                digit = (u16)(s16)(s8)NRD8((u16)(buf + idx));
                idx++;
                base = NRD16((u16)(0x4d98 + 2 * di));
                for (k = 0; k < base; k++) {
                    if (FUNC_00E9D(digit) == NRD8((u16)(0x4dc3 + k)))
                        acc = (u16)(acc * base + k);
                }
                if (FUNC_007CC(digit) != 0) continue;
                break;
            }
            NWR16(NRD16((u16)(0x4da0 + 2 * di)), acc);
            break;
        }
        si++;
    }
    if (NRD16(0xa8c0) == 0) return 0;
    if ((s16)NRD16(0xa8c0) > 4) NWR16(0xa8c0, 4);
    return NRD16(0xa8c0);
}

/* 0x14c92 - release the current entry in the DS:4d18 table: store 0xffff
 * at index DS:4d12/2 (unless it already equals the count DS:4d1a) and
 * clear DS:4d16. */
void FUNC_14C92(void) {
    u16 es = NRD16(0x4d18);
    u16 di = (u16)(NRD16(0x4d12) >> 1);
    if (di != NRD16(0x4d1a))
        mom_wr16(((unsigned)es << 4) + (u16)(di * 2), 0xffff);
    NWR16(0x4d16, 0);
}

/* 0x1477 - release or merge an EMS heap block (a8): when it is the current
 * block (CS:0x1339) it is released through 0x1343, otherwise merged
 * through 0x13a6.  The original saves/restores DS around the call. */
void FUNC_01477(u16 a6, u16 a8) {
    (void)a6;
    if (a8 != 0) {
        if (a8 == cs_rd16(0x1339)) FUNC_01343(a8);
        else FUNC_013A6(a8);
    }
}

/* 0xdb57 - write the animation/intro data file.
 *   Returns immediately when DS:0x434e is 1.  Otherwise it searches for an
 *   unused file name built from the templates at 0x4350 ("base"),
 *   0x435d (prefix), 0x435f (name prefix), 0x4358 (suffix), opens it with
 *   mode string 0x4366 and writes a long fixed header (magic words
 *   0xfdb0/0xaf11/0xfd20/0xf1fa/0xfa06, screen geometry 0x140 x 0xc8,
 *   zero padding, palette blocks gathered by 0xdf5a/0xdf83), then closes
 *   the file and restores the video/keyboard state.
 *   Stack buffers (0x186-byte frame in the original) are emulated at
 *   0xd900 (0x10), 0xd910 (0x10), 0xd920 (0x140); the word and dword
 *   temporaries at 0xda80/0xda84. */
void FUNC_0DB57(void) {
    u16 si, idx = 0, di;
    u16 work = 0xd920, name = 0xd910, num = 0xd900;

    if (NRD16(0x434e) == 1) return;
    FUNC_0E4BA();
    FUNC_1426E();
    (void)FUNC_02F79(name, 0x4350);
    for (;;) {
        if (FUNC_0418C(name, work) == 0) break;
        idx++;
        if (idx < 0xa) {
            (void)FUNC_02F79(work, 0x435d);
            (void)FUNC_02612((s16)idx, num, 10);
            (void)FUNC_02F40(work, num);
        } else {
            (void)FUNC_02612((s16)idx, work, 10);
        }
        (void)FUNC_02F79(name, 0x435f);
        (void)FUNC_02F40(name, work);
        (void)FUNC_02F40(name, 0x4358);
    }
    si = FUNC_0214A(name, 0x4366);

    NWR16(0xda86, 0); NWR16(0xda84, 0xfdb0);
    (void)FUNC_02417(0xda84, 4, 1, si);
    NWR16(0xda80, 0xaf11); (void)FUNC_02417(0xda80, 2, 1, si);
    NWR16(0xda80, 1);      (void)FUNC_02417(0xda80, 2, 1, si);
    NWR16(0xda80, 0x140);  (void)FUNC_02417(0xda80, 2, 1, si);
    NWR16(0xda80, 0xc8);   (void)FUNC_02417(0xda80, 2, 1, si);
    NWR16(0xda80, 8);      (void)FUNC_02417(0xda80, 2, 1, si);
    NWR16(0xda80, 0);      (void)FUNC_02417(0xda80, 2, 1, si);
    NWR16(0xda80, 5);      (void)FUNC_02417(0xda80, 2, 1, si);
    NWR16(0xda80, 0);
    for (di = 0; di < 0x37; ++di)
        (void)FUNC_02417(0xda80, 2, 1, si);

    NWR16(0xda86, 0); NWR16(0xda84, 0xfd20);
    (void)FUNC_02417(0xda84, 4, 1, si);
    NWR16(0xda80, 0xf1fa); (void)FUNC_02417(0xda80, 2, 1, si);
    NWR16(0xda80, 2);      (void)FUNC_02417(0xda80, 2, 1, si);
    NWR16(0xda86, 0); NWR16(0xda84, 0);
    (void)FUNC_02417(0xda84, 4, 1, si);
    (void)FUNC_02417(0xda84, 4, 1, si);
    NWR16(0xda86, 0); NWR16(0xda84, 0x030a);
    (void)FUNC_02417(0xda84, 4, 1, si);
    NWR16(0xda80, 0xb);    (void)FUNC_02417(0xda80, 2, 1, si);
    NWR16(0xda80, 1);      (void)FUNC_02417(0xda80, 2, 1, si);
    NWR16(0xda80, 0);      (void)FUNC_02417(0xda80, 2, 1, si);

    for (di = 0; di < 4; ++di) {
        FUNC_0DF5A(di, work);
        (void)FUNC_02417(work, 0xc0, 1, si);
    }
    NWR16(0xda86, 0); NWR16(0xda84, 0xfa06);
    (void)FUNC_02417(0xda84, 4, 1, si);
    NWR16(0xda80, 0x10);   (void)FUNC_02417(0xda80, 2, 1, si);
    for (di = 0; di < 0xc8; ++di) {
        FUNC_0DF83(di, work);
        (void)FUNC_02417(work, 0x140, 1, si);
    }
    NWR16(0xda86, 0); NWR16(0xda84, 0x10);
    (void)FUNC_02417(0xda84, 4, 1, si);
    NWR16(0xda80, 0xf1fa); (void)FUNC_02417(0xda80, 2, 1, si);
    NWR16(0xda86, 0); NWR16(0xda84, 0); NWR16(0xda80, 0);
    (void)FUNC_02417(0xda80, 2, 1, si);
    (void)FUNC_02417(0xda84, 4, 1, si);
    (void)FUNC_02417(0xda84, 4, 1, si);
    (void)FUNC_01E8D(si);
    FUNC_14286();
    FUNC_0E4CC();
}
