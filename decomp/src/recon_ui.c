/* recon_ui.c - two main-image functions of MAGIC.EXE, hand-reconstructed.
 *
 *   FUNC_1BA41  at 0x1BA41 - panel-record draw driver
 *   FUNC_1E303  at 0x1E303 - keyboard/mouse save + draw pass wrapper
 *
 * Conventions (see mom.h and README.md sections 1-3): all addresses are
 * relative linear, rel = segment*16 + offset.  Near addresses are DS-relative
 * and go through NRD8/NRD16/NWR8/NWR16; far memory goes through mom_rd8 /
 * mom_rd16 / mom_wr8 / mom_wr16 with a relative-linear address.  Callees that
 * are already reconstructed are called through their mom.h prototypes.
 *
 * The 0x26-byte panel records live at the far pointer stored in DS:0xA8A2
 * (offset) / DS:0xA8A4 (segment); DS:0xA898 is the record count.  Record
 * fields used by FUNC_1BA41:
 *   +0x00 left     +0x02 top      +0x04 right    +0x06 bottom
 *   +0x08 type     +0x0c template colour word     +0x0e template colour word
 *   +0x10 style    +0x12 flag     +0x14 colour    +0x16 text pointer
 *   +0x18 max/size +0x1A pointer (DS offset, or segment of a far pointer)
 *   +0x1C slider 1 +0x1E slider 2 +0x20 text/colour
 *   +0x22 pointer offset (far pointer partner of +0x1A)
 *
 * Neither function has a local array: the only stack locals are scalars, so
 * no DS-relative scratch area is needed in this file.
 */
#include "mom.h"

/* FUNC_1BA41 is not declared in mom.h. */
void FUNC_1BA41(void);

/* ------------------------------------------------------------------ */
/* Panel-record access helpers (same scheme as panels.c).              */
/* ------------------------------------------------------------------ */
#define PANEL_STRIDE 0x26u

static unsigned ui_panel_addr(u16 i) {
    return ((unsigned)NRD16(0xa8a4) << 4) +
           (u16)(NRD16(0xa8a2) + (u16)(i * PANEL_STRIDE));
}

static u16 ui_prd16(u16 i, unsigned off) {
    return mom_rd16(ui_panel_addr(i) + off);
}

/* lo + (hi - lo) / 2 with signed truncating division - the original's
 * `cdq; sub ax,dx; sar ax,1` sequence. */
static u16 ui_mid(u16 lo, u16 hi) {
    return (u16)((s16)lo + (((s16)hi - (s16)lo) / 2));
}

/* Push the panel's text into the template at x/y and return the width of the
 * label divided by two (the original does this inline at each label case). */
static u16 ui_label_half(void) {
    return (u16)(((s16)FUNC_0BBF9() - 1) / 2);
}

/* Draw the panel's label centred in its rectangle, offset by dx/dy. */
static void draw_label_centered(u16 i, u16 dx, u16 dy) {
    u16 half = ui_label_half();
    u16 x = (u16)(ui_mid(ui_prd16(i, 0), ui_prd16(i, 4)) + dx);
    u16 y = (u16)(ui_mid(ui_prd16(i, 2), ui_prd16(i, 6)) + dy - half);
    FUNC_096ED(x, y, ui_prd16(i, 0x16));
}

/* F655(x=left, y=top, text).  Some call sites push a fourth word (0) that the
 * callee may read; the mom.h prototype exposes only the three arguments. */
static void ui_text_out(u16 i, u16 str) {
    FUNC_0F655(ui_prd16(i, 0), ui_prd16(i, 2), str);
}

/* ui_init_template(left, top) - several call sites push only two arguments;
 * the remaining parameters of the 4-argument prototype are stale stack
 * values in the original, so zeros are passed here. */
static void ui_init_template2(u16 i) {
    ui_init_template(ui_prd16(i, 0xc), ui_prd16(i, 0xe), 0, 0);
}

/* Outline of one panel rectangle in colour 0xE (four 1-pixel lines). */
static void draw_panel_border(u16 i) {
    u16 l = ui_prd16(i, 0), t = ui_prd16(i, 2);
    u16 r = ui_prd16(i, 4), b = ui_prd16(i, 6);
    FUNC_0805A(l, t, r, t, 0xe);
    FUNC_0805A(l, t, l, b, 0xe);
    FUNC_0805A(l, b, r, b, 0xe);
    FUNC_0805A(r, t, r, b, 0xe);
}

/* Outline every live entry of the 5-word record table at DS:A868
 * (count DS:4D6A): {id, left, top, right, bottom}, id 0xFFFF = free. */
static void draw_record_borders(void) {
    u16 i;
    for (i = 0; (s16)i < (s16)NRD16(0x4d6a); ++i) {
        u16 p = (u16)(NRD16(0xa868) + (u16)(i * 10));
        u16 w[5];
        u16 k;
        for (k = 0; k < 5; ++k) w[k] = NRD16((u16)(p + k * 2));
        if (w[0] == 0xffff) continue;
        FUNC_0805A(w[1], w[2], w[3], w[2], 0xb4);
        FUNC_0805A(w[1], w[2], w[1], w[4], 0xb4);
        FUNC_0805A(w[1], w[4], w[3], w[4], 0xb4);
        FUNC_0805A(w[3], w[2], w[3], w[4], 0xb4);
    }
}

/* ------------------------------------------------------------------ */
/* 0x1BA41 - panel-record draw driver.                                  */
/*                                                                     */
/* Arguments: none.                                                    */
/*                                                                     */
/* Saves the current clip rectangle (DS:41B2/41B4/41B6/41B8), selects the */
/* full viewport and the video page, then walks panel records 1..count-1  */
/* (record 0 is never drawn).  For each record:                         */
/*   - if it is the "active" record (DS:4D22) and its type is neither 4  */
/*     nor 0xC, hand it to FUNC_1CF44(index, 1) and skip drawing;        */
/*   - otherwise switch on the type word (+8) through the 12-entry jump  */
/*     table at CS:0x818C (rel 0x1CF2C, right after the function's retf;  */
/*     types 5,7,8,9 fall to the default) and draw it;                   */
/*   - if DS:4D5C is set and the type is not 8, outline the rectangle.   */
/* Afterwards, when DS:4D5E is set, outline the 5-word record table at   */
/* DS:A868, restore the clip rectangle and return.                       */
/*                                                                     */
/* The recovered switch targets are 0x1BACE (0), 0x1BBF4 (1), 0x1BEC4   */
/* (2), 0x1C194 (3), 0x1C65A (4), 0x1C79B (6), 0x1C473 (10), 0x1C83A    */
/* (11); 0x1CC53 is the shared default.  The listing marks most of the   */
/* case bodies as `db` because they are only reached through the table;  */
/* they were decoded linearly and confirmed to run exactly up to the     */
/* reached code at 0x1CC53 and 0x1CDB2.                                  */
/*                                                                     */
/* Confidence: high for the control flow, call sequence and record       */
/* offsets; medium for the exact argument grouping of the drawing        */
/* primitives (several callees take optional extra stack arguments).     */
/* ------------------------------------------------------------------ */
void FUNC_1BA41(void) {
    u16 clip_x0, clip_y0, clip_x1, clip_y1;   /* [bp-0xe..-0x14] */
    u16 si;

    clip_x0 = NRD16(0x41b2);
    clip_x1 = NRD16(0x41b6);
    clip_y0 = NRD16(0x41b4);
    clip_y1 = NRD16(0x41b8);

    vga_set_full_viewport();      /* 0x7F83 */
    FUNC_0E4CC();                /* select video page */

    for (si = 1; (s16)si < (s16)NRD16(0xa898); ++si) {
        u16 type;

        if (NRD16(0x4d22) == si) {
            type = ui_prd16(si, 8);
            if (type != 4 && type != 0xc) {
                FUNC_1CF44(si, 1);
                continue;        /* 0x1CDB2 */
            }
        }

        switch (ui_prd16(si, 8)) {

        case 0:                  /* 0x1BACE: plain title label */
            FUNC_0FAD4(ui_prd16(si, 0x20));
            ui_text_out(si, ui_prd16(si, 0x20));  /* original pushes 4th arg 0 */
            ui_init_template2(si);
            draw_label_centered(si, 0, 0);
            break;

        case 1:                  /* 0x1BBF4: title label with slider */
        case 2:                  /* 0x1BEC4: identical body */
            if (NRD16(ui_prd16(si, 0x1a)) != 0) {
                if (ui_prd16(si, 0x1c) == 0) {
                    FUNC_0FAD4(ui_prd16(si, 0x20));
                    ui_text_out(si, ui_prd16(si, 0x20)); /* 4th arg 0 */
                } else {
                    FUNC_0FA6E(ui_prd16(si, 0x20), 1);
                }
                ui_text_out(si, ui_prd16(si, 0x20));
                ui_init_template2(si);
                draw_label_centered(si, NRD16(0x4d24), NRD16(0x4d26));
            } else {
                FUNC_0FAD4(ui_prd16(si, 0x20));
                ui_text_out(si, ui_prd16(si, 0x20)); /* 4th arg 0 */
                ui_init_template2(si);
                draw_label_centered(si, 0, 0);
            }
            break;

        case 3:                  /* 0x1C194: animated label / slider */
            if (NRD16(ui_prd16(si, 0x1a)) == ui_prd16(si, 0x18)) {
                if (ui_prd16(si, 0x1c) == 0) {
                    FUNC_0FAD4(ui_prd16(si, 0x20));
                    ui_text_out(si, ui_prd16(si, 0x20));
                } else {
                    FUNC_0FA6E(ui_prd16(si, 0x20), 1);
                }
                ui_text_out(si, ui_prd16(si, 0x20));
                ui_init_template2(si);
                draw_label_centered(si, NRD16(0x4d24), NRD16(0x4d26));
            } else {
                FUNC_0FAD4(ui_prd16(si, 0x20));
                ui_text_out(si, ui_prd16(si, 0x20));
                ui_init_template2(si);
                draw_label_centered(si, 0, 0);
            }
            break;

        case 4:                  /* 0x1C65A: button */
            if (NRD16(0x4d22) == si) break;   /* active button: nothing to draw */
            /* original pushes P+0x14 and only 3 arguments total */
            ui_init_template(ui_prd16(si, 0xc), ui_prd16(si, 0xe), ui_prd16(si, 0x14), 0);
            if (ui_prd16(si, 0x1a) != 0)
                vga_fill_rect_planar((u16)(ui_prd16(si, 0) - 1),
                                    ui_prd16(si, 2), ui_prd16(si, 4),
                                    ui_prd16(si, 6), ui_prd16(si, 0x1a));
            if (ui_prd16(si, 0x1c) == 0)
                FUNC_0993F(ui_prd16(si, 0), ui_prd16(si, 2), ui_prd16(si, 0x16));
            else
                ui_draw_cstr_right_aligned(ui_prd16(si, 4), ui_prd16(si, 2),
                                           ui_prd16(si, 0x16));
            break;

        case 6: {                /* 0x1C79B: clamp a slider value in place */
            u16 seg = ui_prd16(si, 0x1a);
            u16 off = ui_prd16(si, 0x22);
            unsigned p = ((unsigned)seg << 4) + off;
            u16 v = mom_rd16(p);
            if ((s16)ui_prd16(si, 0x16) > (s16)v) v = ui_prd16(si, 0x16);
            if ((s16)ui_prd16(si, 0x18) < (s16)v) v = ui_prd16(si, 0x18);
            mom_wr16(p, v);
            break;
        }

        case 10: {               /* 0x1C473: slider with value text */
            u16 half, width;
            /* original pushes [4D40] as a third argument */
            ui_init_template(ui_prd16(si, 0xc), ui_prd16(si, 0xe),
                             NRD16(0x4d40), 0);
            half = (u16)((s16)FUNC_0A542() / 2);
            if (half == 0) half = 1;
            width = FUNC_0BBF9();
            if (NRD16(ui_prd16(si, 0x1a)) == ui_prd16(si, 0x18)) {
                /* draw the slider itself (argument order is that of the
                 * pushes at 0x1C56F: the last push is the first argument) */
                FUNC_08579((u16)(ui_prd16(si, 0) - 1),
                           (u16)(ui_prd16(si, 2) - half + 1),
                           ui_prd16(si, 4),
                           (u16)(ui_prd16(si, 2) + width + 1),
                           ui_prd16(si, 0x10), ui_prd16(si, 0x1c),
                           ui_prd16(si, 0x1e), ui_prd16(si, 0x20),
                           ui_prd16(si, 0x22));
                FUNC_0993F(ui_prd16(si, 0), (u16)(ui_prd16(si, 2) + 1),
                           ui_prd16(si, 0x16));
            } else {
                if (ui_prd16(si, 0x12) == 0)
                    ui_init_template(ui_prd16(si, 0xc), ui_prd16(si, 0x14),
                                     NRD16(0x4d40), 0);
                FUNC_0993F(ui_prd16(si, 0), (u16)(ui_prd16(si, 2) + 1),
                           ui_prd16(si, 0x16));
            }
            break;
        }

        case 11: {               /* 0x1C83A: text field / typing panel */
            u16 mode = ui_prd16(si, 0x22);
            int typing = (NRD16(0x4d60) == si);

            if (mode == 0xffff)
                ui_set_rect_mode1(ui_prd16(si, 0xc), ui_prd16(si, 0xe),
                                  ui_prd16(si, 0x14), 0);
            else if (mode == 1)
                ui_set_rect_mode2(ui_prd16(si, 0xc), ui_prd16(si, 0xe),
                                  ui_prd16(si, 0x14), 0);
            else
                ui_init_template(ui_prd16(si, 0xc), ui_prd16(si, 0xe),
                                 ui_prd16(si, 0x14), 0);

            if (typing) {
                u16 changed = 0;
                u16 di;
                FUNC_09D2A();
                if (ui_prd16(si, 0x1a) != 0)
                    vga_fill_rect_planar((u16)(ui_prd16(si, 0) - 1),
                                        ui_prd16(si, 2), ui_prd16(si, 4),
                                        ui_prd16(si, 6), ui_prd16(si, 0x1a));
                /* blinking cursor in the DS:A870 input buffer: DS:4D56 is
                 * the phase counter, DS:4D58 its half; a '_' marks the end */
                if ((u16)((s16)NRD16(0x4d56) / 2) != NRD16(0x4d58)) changed = 1;
                NWR16(0x4d58, (u16)((s16)NRD16(0x4d56) / 2));
                NWR16(0x4d56, (u16)(NRD16(0x4d56) + 1));
                if ((s16)NRD16(0x4d56) > 3) NWR16(0x4d56, 0);
                if (changed) {
                    if (NRD16(0x4d58) == 0) {
                        di = 0;
                        while (NRD8((u16)(0xa870 + di)) != 0x5f &&
                               (s16)ui_prd16(si, 0x20) > (s16)di)
                            ++di;
                        NWR8((u16)(0xa870 + di), 0);
                    } else {
                        di = 0;
                        while (NRD8((u16)(0xa870 + di)) != 0 &&
                               (s16)(u16)(ui_prd16(si, 0x20) - 1) > (s16)di)
                            ++di;
                        if ((s16)(u16)(ui_prd16(si, 0x20) - 1) > (s16)di)
                            (void)FUNC_02F40(0xa870, 0x4d78);
                    }
                }
                if (ui_prd16(si, 0x18) != 0)
                    ui_text_out(si, ui_prd16(si, 0x18));
                FUNC_0993F((u16)(ui_prd16(si, 0) + 0xa), ui_prd16(si, 2), 0xa870);
                FUNC_09D1C();
            } else {
                if (ui_prd16(si, 0x1a) != 0)
                    vga_fill_rect_planar((u16)(ui_prd16(si, 0) - 1),
                                        ui_prd16(si, 2), ui_prd16(si, 4),
                                        ui_prd16(si, 6), ui_prd16(si, 0x1a));
                FUNC_0993F((u16)(ui_prd16(si, 0) + 0xa), ui_prd16(si, 2),
                           ui_prd16(si, 0x16));
            }
            break;
        }

        case 5:
        case 7:
        case 8:
        case 9:
        default:                 /* 0x1CC53 */
            break;
        }

        /* 0x1CC55: optional rectangle outline around the panel */
        if (NRD16(0x4d5c) != 0 && ui_prd16(si, 8) != 8)
            draw_panel_border(si);
    }

    /* 0x1CDBC: optional outlines for the 5-word record table */
    if (NRD16(0x4d5e) != 0 && NRD16(0x4d6a) != 0)
        draw_record_borders();

    /* 0x1CF12: restore the clip rectangle */
    FUNC_07F2C(clip_x0, clip_y0, clip_x1, clip_y1);
}

/* ------------------------------------------------------------------ */
/* 0x1E303 - one full redraw pass.                                       */
/*                                                                     */
/* Arguments: none.                                                     */
/*                                                                     */
/* Saves the keyboard state, remembers the mouse position, runs the      */
/* panel draw driver, re-hit-tests the regions at the mouse position,    */
/* re-queues the cursor at that position, flips the video page, restores */
/* the VRAM command list and the keyboard state.                         */
/*                                                                     */
/* Callees (all already reconstructed or declared in mom.h):            */
/*   0x1426E kbd save, 0x1452C mouse X, 0x14537 mouse Y, 0x1BA41 panels, */
/*   0x13F82 region hit test, 0x1471B capture words into second queue,   */
/*   0x14A9A guarded cursor erase, 0x0E4F1 flip page, 0x1495B restore    */
/*   VRAM from command list, 0x148B0 queue table backup, 0x14286 kbd     */
/*   restore.                                                           */
/*                                                                     */
/* Confidence: high - it is a straight-line wrapper with no branches.   */
/* ------------------------------------------------------------------ */
void FUNC_1E303(void) {
    u16 mx, my;

    FUNC_1426E();                /* save keyboard state */
    mx = FUNC_1452C();           /* mouse X */
    my = FUNC_14537();           /* mouse Y */
    FUNC_1BA41();
    FUNC_13F82(mx, my);          /* hit test at the mouse position */
    FUNC_1471B(mx, my);
    FUNC_14A9A(mx, my);
    FUNC_0E4F1();                /* flip the video page */
    FUNC_1495B();
    FUNC_148B0();
    FUNC_14286();                /* restore keyboard state */
}
