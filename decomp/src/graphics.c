/* Third batch: font metrics, mouse hit-testing, VGA page handling. */
#include "mom.h"
#include <stdio.h>

/* ------------------------------------------------------------------ */
/* 0xaf46 - text width using the font metric table at ES:0x4a          */
/*   es = [0xa816] ; cx = word es:[0x48]  (inter-character spacing)     */
/*   for each char 0x20..0x5d: dx += es:[0x4a + (c-0x20)] + cx          */
/*   control chars (0, 0xd, 0x14, 0x15, 0x19, 0x1d) terminate          */
/*   return dx - cx                                                    */
/* ------------------------------------------------------------------ */
u16 FUNC_0AF46(u16 text) {
    u16 seg = NRD16(0xa816);
    u16 spacing = mom_rd16(((unsigned)seg << 4) + 0x48);
    u16 width = 0;
    u16 p = text;
    for (;;) {
        u8 raw = NRD8(p++);
        u8 c = (u8)(raw - 0x20);
        if (c >= 0x5e) {                    /* jns after cmp al,0x5e */
            u8 restored = raw;
            if (restored == 0 || restored == 0x0d || restored == 0x14 ||
                restored == 0x15 || restored == 0x19 || restored == 0x1d)
                break;
            continue;
        }
        width = (u16)(width + mom_rd8(((unsigned)seg << 4) + 0x4a + c) + spacing);
    }
    return (u16)(width - spacing);
}

/* ------------------------------------------------------------------ */
/* 0x13f82 - hit-test (x,y) against the 12-byte region records        */
/*   old region -> DS:438c ; list = DS:43b0 ; count = DS:4398          */
/*   record: [0]=id [2]=? [4]=x1 [6]=y1 [8]=x2 [a]=y2                  */
/*   on hit: DS:439a = [+2], DS:438a = [+0]                            */
/* ------------------------------------------------------------------ */
void FUNC_13F82(u16 x, u16 y) {
    u16 bx = NRD16(0x43b0);
    u16 count = NRD16(0x4398);
    NWR16(0x438c, NRD16(0x438a));
    if (--count == 0) goto done;
    {
        u16 dx = count;
        u16 stride = (u16)(12 * dx);
        bx = (u16)(bx + stride);
    }
    while (count != 0) {
        if (x >= NRD16(bx + 4) && y >= NRD16(bx + 6) &&
            NRD16(bx + 8) >= x && NRD16(bx + 0xa) >= y) {
            NWR16(0x439a, NRD16(bx + 2));
            NWR16(0x438a, NRD16(bx));
            return;
        }
        bx = (u16)(bx - 12);
        --count;
    }
done:
    NWR16(0x439a, NRD16(bx + 2));
    NWR16(0x438a, NRD16(bx));
}

u16 FUNC_13FDC(void) { return NRD16(0x438a); }  /* a18a43 */
u16 FUNC_13FE7(void) { return NRD16(0x439a); }  /* a19a43 */

/* ------------------------------------------------------------------ */
/* 0x4787 / 0x4792 - viewport register shadow copies                  */
/* ------------------------------------------------------------------ */
void FUNC_04787(void) { NWR16(0x948e, NRD16(0x3d54)); }
void FUNC_04792(void) { NWR16(0x3d54, NRD16(0x948e)); }

/* ------------------------------------------------------------------ */
/* 0x47ae - set viewport globals from a screen offset                 */
/*   if v > 1030h: FUNC_04821(v - 1030h)                              */
/*   DS:3d54 = DS:948e = v + 100h ; returns 9590h                     */
/* ------------------------------------------------------------------ */
u16 FUNC_047AE(u16 v) {
    if (v > 0x1030)
        FUNC_04821((u16)(v - 0x1030));
    NWR16(0x3d54, (u16)(v + 0x100));
    NWR16(0x948e, (u16)(v + 0x100));
    return 0x9590;   /* 47da/47dd: mov ax,9490 ; add ax,100 */
}

/* ------------------------------------------------------------------ */
/* 0xe4cc - compute the video page segment                            */
/*   ax = (1 - DS:41c6) ; ah=al,al=0 ; shl ax,2 ; +0xa000 ; DS:41c4=ax */
/*   => page 0 = 0xa000, page 1 = 0xa400 (0x4000-byte offset)         */
/* ------------------------------------------------------------------ */
u16 FUNC_0E4CC(void) {
    u16 page = (u16)(1 - NRD16(0x41c6));
    u16 seg = (u16)((u16)(page * 0x400u) + 0xa000u);
    NWR16(0x41c4, seg);
    return seg;
}

/* ------------------------------------------------------------------ */
/* 0xe4e2 - true when the displayed page is the default one            */
/* ------------------------------------------------------------------ */
u16 FUNC_0E4E2(void) {
    return NRD16(0x41c4) == 0xa000 ? 0 : 1;
}

/* ------------------------------------------------------------------ */
/* 0xe4f1 - flip the display page and reprogram CRTC register 0x0c     */
/*   DS:41c6 = 1 - old ; ax <<= 6 -> low byte to CRTC data port         */
/* ------------------------------------------------------------------ */
void FUNC_0E4F1(void) {
    u16 page = (u16)(1 - NRD16(0x41c6));
    NWR16(0x41c6, page);
    {
        u8 offset = (u8)(page << 6);
        vga_out(0x3d4, 0x0c);
        vga_out(0x3d5, offset);
    }
    FUNC_03FDF();
    (void)FUNC_0E4CC();   /* near call at 0xe51d */
}

/* 0x13f3e - set hit-test region table and select default (zero-origin) entry */
void FUNC_13F3E(u16 count, u16 table) {
    u16 bx = table;
    u16 cx = count;
    NWR16(0x4398, count);
    NWR16(0x43b0, table);
    if (cx != 1) {
        u16 dx = (u16)(cx - 1);
        bx = (u16)(bx + (u16)(12 * dx));
        while (dx != 0) {
            if (NRD16(bx + 4) == 0 && NRD16(bx + 6) == 0) break;
            bx = (u16)(bx - 12);
            dx--;
        }
    }
    NWR16(0x439a, NRD16(bx + 2));
    NWR16(0x438a, NRD16(bx));
}

/* 0x14a74 - call cursor draw when active region != 0 */
void FUNC_14A74(u16 x, u16 y) {
    u16 sprite = NRD16(0x438a);
    if (sprite == 0) return;
    FUNC_14AC0(x, y, sprite);
}

/* 0x14a9a - call cursor erase/alt when active region != 0 */
void FUNC_14A9A(u16 x, u16 y) {
    u16 sprite = NRD16(0x438a);
    if (sprite == 0) return;
    FUNC_14B91(x, y, sprite);
}


static u8 src_byte(u16 seg, u16 off) {
    unsigned a = ((unsigned)seg << 4) + off;
    if (a < MOM_IMAGE_SIZE) return mom_rd8(a);
    return 0;
}

static void cursor_blit(u16 x, u16 y, u16 sprite, int use_alt_page) {
    u16 src_seg;
    u16 row_off;
    u16 vseg;
    u16 rows;
    u16 cols;
    u8 plane_mask;
    u16 byte_off;
    u16 si = 0;
    u8 blcount;
    u8 bhrows;
    u16 page;

    if (sprite == 0) return;
    src_seg = (u16)(NRD16(0xa81a) + (u16)((sprite - 1) * 16));
    row_off = (u16)(y * 5); /* dx=y; shl*2 + add = *5 */
    page = NRD16(0x41c6);
    if (use_alt_page) page = (u16)(1 - page);
    vseg = (u16)((u16)(page << 10) + 0xa000 + row_off);

    {
        u16 ax = (u16)(0xc8 - y);
        if (ax == 0 || ax > 0xc8) return; /* jbe */
        if (ax >= 0x11) ax = 0x10;
        rows = ax;
    }
    /* plane mask from x&3 */
    plane_mask = 1;
    {
        u8 al = (u8)(x & 3);
        while (al--) plane_mask <<= 1;
    }
    byte_off = (u16)(x >> 2);
    {
        u16 cxv = (u16)(0x140 - x);
        if (cxv == 0 || cxv > 0x140) return; /* jbe */
        if (cxv >= 0x11) cxv = 0x10;
        cols = cxv;
    }
    blcount = (u8)cols;
    bhrows = (u8)rows;

    while (blcount != 0) {
        u16 di = byte_off;
        u16 row;
        vga_out(0x3c4, 0x02);
        vga_out(0x3c5, plane_mask);
        for (row = 0; row < bhrows; ++row) {
            u8 b = src_byte(src_seg, si++);
            if (b == 0) {
                di = (u16)(di + 0x50);
            } else {
                vga_wr8(vseg, di, b);
                di = (u16)(di + 0x4f + 1);
            }
        }
        /* skip remaining rows in sprite column */
        si = (u16)(si + (u16)(0x10 - bhrows));
        blcount--;
        if (blcount == 0) break;
        plane_mask <<= 1;
        if (plane_mask == 0x09) { /* >=9 => wrap: inc byte_off, mask=1 */
            byte_off++;
            plane_mask = 1;
        }
    }
}

/* 0x14ac0 - draw sprite/cursor to current video page (planar). */
void FUNC_14AC0(u16 x, u16 y, u16 sprite) { cursor_blit(x, y, sprite, 0); }

/* 0x14b91 - draw sprite/cursor to alternate video page (planar). */
void FUNC_14B91(u16 x, u16 y, u16 sprite) { cursor_blit(x, y, sprite, 1); }

/* 0x8664 - VGA mode 13h init + unchain/clear + CRTC tweaks */
void vga_mode13h_init(void) {
    /* real: INT 10h AX=0013h */
    /* sequencer: memory mode (index 4) set bit 2 (chain4 off) */
    vga_out(0x3c4, 0x04);
    vga_out(0x3c5, (u8)((vga_in(0x3c5) & 0xf7) | 0x04));
    /* clear A000:0000.. (64K words in original via rep stosw) */
    {
        unsigned i;
        for (i = 0; i < 0x10000u; ++i) vga_wr8(0xa000, (u16)i, 0);
    }
    /* CRTC: disable dword mode / enable byte mode tweaks */
    vga_out(0x3d4, 0x14);
    vga_out(0x3d5, (u8)(vga_in(0x3d5) & 0xbf));
    vga_out(0x3d4, 0x17);
    vga_out(0x3d5, (u8)(vga_in(0x3d5) | 0x40));
    vga_out(0x3c4, 0x02);
}

/* 0x86bc - fill a planar VGA rectangle (left,top,right,bottom,color). */
void vga_fill_rect_planar(u16 left, u16 top, u16 right, u16 bottom, u16 color) {
    u16 left_col = (u16)(left >> 2);
    u16 right_col = (u16)(right >> 2);
    u16 row_base_seg = (u16)(NRD16(0x41c4) + (u16)(top * 5)); /* top*4+top */
    u16 rows = (u16)(bottom - top + 1);

    vga_out(0x3c4, 0x02);
    if (left_col == right_col) {
        u8 mask = (u8)(NRD8(0x41c8 + (left & 3)) & NRD8(0x41cc + (right & 3)));
        u16 di = left_col;
        u16 r;
        vga_out(0x3c5, mask);
        for (r = 0; r < rows; ++r) {
            vga_wr8(row_base_seg, di, (u8)color);
            di = (u16)(di + 0x50);
        }
        return;
    }

    /* left edge */
    {
        u16 di = left_col;
        u8 mask = NRD8(0x41c8 + (left & 3));
        u16 r;
        vga_out(0x3c5, mask);
        for (r = 0; r < rows; ++r) { vga_wr8(row_base_seg, di, (u8)color); di = (u16)(di + 0x50); }
    }
    /* right edge */
    {
        u16 di = right_col;
        u8 mask = NRD8(0x41cc + (right & 3));
        u16 r;
        vga_out(0x3c5, mask);
        for (r = 0; r < rows; ++r) { vga_wr8(row_base_seg, di, (u8)color); di = (u16)(di + 0x50); }
    }
    /* middle */
    {
        u16 mid = (u16)(right_col - left_col - 1);
        if (mid != 0) {
            u16 r;
            u16 di = (u16)(left_col + 1);
            vga_out(0x3c5, 0x0f);
            for (r = 0; r < rows; ++r) {
                u16 c;
                u16 d = di;
                for (c = 0; c < mid; ++c) vga_wr8(row_base_seg, d++, (u8)color);
                di = (u16)(di + 0x50);
            }
        }
    }
}

/* 0x87c0 - write one pixel in planar VGA memory. */
void vga_write_pixel_planar(u16 x, u16 y, u16 color) {
    u16 byte_off = (u16)(x >> 2);
    u8 plane_mask = NRD8(0x41d0 + (x & 3));
    u16 row_seg = (u16)(NRD16(0x41c4) + (u16)(y * 5));
    vga_out(0x3c4, 0x02);
    vga_out(0x3c5, plane_mask);
    vga_wr8(row_seg, byte_off, (u8)color);
}

/* 0x87fa - draw a line in planar VGA memory (Bresenham, fixed-point 8.8). */
void vga_draw_line_planar(u16 x0, u16 y0, u16 x1, u16 y1, u16 color) {
    int dx;
    int dy;
    int y_row_step;
    u16 step_count;
    u16 x_step_frac;
    u16 y_step_frac;
    u16 row_seg;
    u16 byte_off;
    u8 plane_mask;
    u8 color_byte;
    u16 x_accum;
    u16 y_accum;

    vga_out(0x3c4, 0x02);

    if (x1 < x0) {
        u16 t = x0; x0 = x1; x1 = t;
        t = y0; y0 = y1; y1 = t;
    }

    dx = (int)x1 - (int)x0;
    dy = (int)y1 - (int)y0;
    y_row_step = 5;
    if (dy < 0) {
        dy = -dy;
        y_row_step = -5;
    }

    if (dx >= dy) {
        /* x-major */
        step_count = (u16)(dx + 1);
        y_step_frac = 0x0100;
        x_step_frac = 0x0100;
        if (dx != 0) {
            y_step_frac = (u16)(((unsigned long)dy << 8) / (unsigned)dx);
        } else {
            y_step_frac = 0;
        }
        x_step_frac = 0x0100;
        /* x advances by 1 pixel each step */
    } else {
        /* y-major */
        step_count = (u16)(dy + 1);
        x_step_frac = 0x0100;
        y_step_frac = 0x0100;
        if (dy != 0) {
            x_step_frac = (u16)(((unsigned long)dx << 8) / (unsigned)dy);
        } else {
            x_step_frac = 0;
        }
        y_step_frac = 0x0100;
        /* y advances by 1 row each step */
    }

    row_seg = (u16)(NRD16(0x41c4) + (u16)(y0 * 5));
    byte_off = (u16)(x0 >> 2);
    plane_mask = (u8)(1u << (x0 & 3));
    color_byte = (u8)color;
    x_accum = 0x0080;
    y_accum = 0x0080;

    vga_out(0x3c4, 0x02);
    vga_out(0x3c5, plane_mask);

    for (;;) {
        /* plot */
        vga_wr8(row_seg, byte_off, color_byte);

        if (--step_count == 0) break;

        x_accum = (u16)(x_accum + x_step_frac);
        if ((x_accum & 0xff00) != 0) {
            x_accum &= 0x00ff;
            plane_mask <<= 1;
            if (plane_mask > 8) {          /* 88d0: cmp ah,9 ; js (signed) */
                plane_mask = 0x01;
                byte_off++;
            }
            vga_out(0x3c5, plane_mask);
        }

        y_accum = (u16)(y_accum + y_step_frac);
        if ((y_accum & 0xff00) != 0) {
            y_accum &= 0x00ff;
            row_seg = (u16)(row_seg + y_row_step);
        }
    }
}

/* 0x8903 - draw a patterned line in planar VGA memory (0 bytes transparent). */
void vga_draw_patterned_line_planar(u16 x0, u16 y0, u16 x1, u16 y1,
                                    u16 pattern_base, u16 pattern_length, u16 pattern_offset) {
    int dx;
    int dy;
    int y_row_step;
    u16 step_count;
    u16 x_step_frac;
    u16 y_step_frac;
    u16 row_seg;
    u16 byte_off;
    u8 plane_mask;
    u16 x_accum;
    u16 y_accum;
    u16 pattern_ptr;
    u16 pattern_limit;

    vga_out(0x3c4, 0x02);

    if (x1 < x0) {
        u16 t = x0; x0 = x1; x1 = t;
        t = y0; y0 = y1; y1 = t;
    }

    dx = (int)x1 - (int)x0;
    dy = (int)y1 - (int)y0;
    y_row_step = 5;
    if (dy < 0) {
        dy = -dy;
        y_row_step = -5;
    }

    if (dx >= dy) {
        /* x-major */
        step_count = (u16)(dx + 1);
        x_step_frac = 0x0100;
        y_step_frac = (dx != 0) ? (u16)(((unsigned long)dy << 8) / (unsigned)dx) : 0;
    } else {
        /* y-major */
        step_count = (u16)(dy + 1);
        y_step_frac = 0x0100;
        x_step_frac = (dy != 0) ? (u16)(((unsigned long)dx << 8) / (unsigned)dy) : 0;
    }

    pattern_ptr = (u16)(pattern_base + pattern_offset);
    pattern_limit = (u16)(pattern_base + pattern_length);

    row_seg = (u16)(NRD16(0x41c4) + (u16)(y0 * 5));
    byte_off = (u16)(x0 >> 2);
    plane_mask = (u8)(1u << (x0 & 3));
    x_accum = 0x0080;
    y_accum = 0x0080;

    vga_out(0x3c5, plane_mask);

    for (;;) {
        u8 color_byte = NRD8(pattern_ptr++);
        if (color_byte != 0) {
            vga_wr8(row_seg, byte_off, color_byte);
        }
        if (pattern_ptr == pattern_limit) {
            pattern_ptr = pattern_base;
        }
        if (--step_count == 0) break;

        x_accum = (u16)(x_accum + x_step_frac);
        if ((x_accum & 0xff00) != 0) {
            x_accum &= 0x00ff;
            plane_mask <<= 1;
            if (plane_mask > 8) {          /* same signed wrap as 0x87FA */
                plane_mask = 0x01;
                byte_off++;
            }
            vga_out(0x3c5, plane_mask);
        }

        y_accum = (u16)(y_accum + y_step_frac);
        if ((y_accum & 0xff00) != 0) {
            y_accum &= 0x00ff;
            row_seg = (u16)(row_seg + y_row_step);
        }
    }
}

/* 0x8a25 - build color ramp/table at DS:41D4 (count entries up then down).
 * Register-call style in original (dx=source/start, bx=count); modeled as args. */
void vga_build_color_ramp(u16 source_or_start, u16 count) {
    u16 table_off = 0x41d4;
    u16 i;
    if (source_or_start >= 0x100) {
        /* copy from source pointer, then mirror back */
        u16 src_off = source_or_start;
        for (i = 0; i < count; ++i) {
            NWR8(table_off++, NRD8(src_off++));
        }
        src_off--; /* point to last copied */
        for (i = 0; i < count; ++i) {
            NWR8(table_off++, NRD8(src_off++)); /* movsb */
            src_off = (u16)(src_off - 2);       /* sub si,2 => net -1 */
        }
    } else {
        u8 value = (u8)source_or_start;
        for (i = 0; i < count; ++i) {
            NWR8(table_off++, value++);
        }
        value--; /* back to last */
        for (i = 0; i < count; ++i) {
            NWR8(table_off++, value);
            value--; /* dec al (matches asm; si side effects omitted) */
        }
    }
}

/* 0x8a5c - dithered/shaded planar rectangle fill using ramp + dither tables. */
void vga_fill_rect_dithered_planar(u16 x0, u16 y0, u16 x1, u16 y1,
                                   u16 ramp_source, u16 ramp_count, u16 scale, u16 dither_start) {
    u16 ramp_limit = (u16)(ramp_count * 2);
    u8 dither_index = (u8)dither_start;
    u16 width = (u16)(x1 - x0 + 1);
    u16 height = (u16)(y1 - y0 + 1);
    u16 x_step;
    u16 y_step;
    u16 x_accum = 0;
    u16 row_seg;
    u16 byte_off;
    u8 plane_mask;
    u16 col;

    /* Build ramp/mirror table at DS:41D4. */
    vga_build_color_ramp(ramp_source, ramp_count);

    vga_out(0x3c4, 0x02);

    /* Fixed-point steps (8.8 scaled by ramp_count*scale/extent). */
    x_step = (u16)((((unsigned long)ramp_count * 0x80u) * (unsigned)scale) / width);
    y_step = (u16)((((unsigned long)ramp_count * 0x80u) * (unsigned)scale) / height);

    row_seg = (u16)(NRD16(0x41c4) + (u16)(y0 * 5));
    byte_off = (u16)(x0 >> 2);
    plane_mask = (u8)(1u << (x0 & 3));

    for (col = 0; col < width; ++col) {
        u16 y_accum;
        u16 row;
        u16 dst = byte_off;

        vga_out(0x3c5, plane_mask);

        x_accum = (u16)(x_accum + x_step);
        y_accum = x_accum;

        for (row = 0; row < height; ++row) {
            u8 dither_val = NRD8((u16)(0x4214 + dither_index));
            u16 idx;
            u8 color;
            dither_index++;
            y_accum = (u16)(y_accum + y_step);
            idx = (u16)((y_accum + ((u16)dither_val << 1)) >> 8);
            idx &= 0x3f;
            while (idx >= ramp_limit) idx = (u16)(idx - ramp_limit);
            color = NRD8((u16)(0x41d4 + idx));
            vga_wr8(row_seg, dst, color);
            dst = (u16)(dst + 0x50);
        }

        /* next column / plane */
        plane_mask <<= 1;
        if (plane_mask == 0x09) {
            plane_mask = 1;
            byte_off++;
        }
    }
}


/* 0x8ba2 - in-place planar colormap remap of a screen rectangle.
 * For each plane pixel: dst = colormap[src]. DS colormap is selected by colormap_page. */
void vga_colormap_remap_rect_planar(u16 x0, u16 y0, u16 x1, u16 y1, u16 colormap_page) {
    u16 plane_off[4];
    u16 plane_width[4];
    u16 x0_byte = (u16)(x0 >> 2);
    u16 x1_byte = (u16)(x1 >> 2);
    u16 base_width = (u16)(x1_byte - x0_byte + 1);
    u16 row_count = (u16)(y1 - y0 + 1);
    u16 row_seg;
    u16 colormap_seg;
    static const u8 plane_mask[4] = { 1, 2, 4, 8 };
    int plane;

    plane_width[0] = base_width;
    plane_width[1] = base_width;
    plane_width[2] = base_width;
    plane_width[3] = base_width;
    plane_off[0] = x0_byte;
    plane_off[1] = x0_byte;
    plane_off[2] = x0_byte;
    plane_off[3] = x0_byte;

    /* Left edge adjustment (x0 & 3): skip lower planes in first byte column. */
    switch (x0 & 3) {
    case 3: plane_off[2]++; plane_width[2]--; /* fallthrough */
    case 2: plane_off[1]++; plane_width[1]--; /* fallthrough */
    case 1: plane_off[0]++; plane_width[0]--; /* fallthrough */
    case 0: break;
    }

    /* Right edge adjustment (x1 & 3): skip higher planes in last byte column. */
    switch (x1 & 3) {
    case 0: plane_width[1]--; /* fallthrough */
    case 1: plane_width[2]--; /* fallthrough */
    case 2: plane_width[3]--; /* fallthrough */
    case 3: break;
    }

    row_seg = (u16)(NRD16(0x41c4) + (u16)(y0 * 5));
    colormap_seg = (u16)(NRD16(0xa7da) + (u16)(colormap_page << 4));

    for (plane = 0; plane < 4; ++plane) {
        u16 width = plane_width[plane];
        u16 off = plane_off[plane];
        u16 row;

        if (width == 0) continue;

        vga_out(0x3c4, 0x02);
        vga_out(0x3c5, plane_mask[plane]);
        vga_out(0x3ce, 0x04);
        vga_out(0x3cf, (u8)plane);

        for (row = 0; row < row_count; ++row) {
            u16 col;
            u16 dst = (u16)(off + row * 0x50);
            for (col = 0; col < width; ++col) {
                u8 src_pix = (u8)vga_rd16(row_seg, (u16)(dst + col));
                u8 mapped = mom_rd8(((unsigned)colormap_seg << 4) + src_pix);
                vga_wr8(row_seg, (u16)(dst + col), mapped);
            }
        }
    }
}

/* 0x8d9f - build brightness colormap then in-place remap a planar rect.
 * Colormap: 256 entries from DS=A7DE source (3 bytes/entry), stored to ES=A7F0. */
void vga_brightness_remap_rect_planar(u16 x0, u16 y0, u16 x1, u16 y1, u16 base_offset) {
    u16 plane_off[4];
    u16 plane_width[4];
    u16 x0_byte = (u16)(x0 >> 2);
    u16 x1_byte = (u16)(x1 >> 2);
    u16 base_width = (u16)(x1_byte - x0_byte + 1);
    u16 row_count = (u16)(y1 - y0 + 1);
    u16 row_seg;
    u16 src_seg = NRD16(0xa7de);
    u16 dst_seg = NRD16(0xa7f0);
    static const u8 plane_mask[4] = { 1, 2, 4, 8 };
    int i;
    int plane;

    /* Build 256-byte brightness remap table. */
    for (i = 0; i < 256; ++i) {
        u16 bx = 0;
        u8 v;
        v = mom_rd8(((unsigned)src_seg << 4) + (unsigned)(i * 3 + 0));
        bx = (u16)(bx + v); bx = (u16)(bx + (v >> 1));
        v = mom_rd8(((unsigned)src_seg << 4) + (unsigned)(i * 3 + 1));
        bx = (u16)(bx + v); bx = (u16)(bx + (v >> 1));
        v = mom_rd8(((unsigned)src_seg << 4) + (unsigned)(i * 3 + 2));
        bx = (u16)(bx + v);
        bx >>= 4;
        bx = (u16)(bx + base_offset);
        mom_wr8(((unsigned)dst_seg << 4) + (unsigned)i, (u8)bx);
    }

    plane_width[0] = base_width; plane_width[1] = base_width; plane_width[2] = base_width; plane_width[3] = base_width;
    plane_off[0] = x0_byte; plane_off[1] = x0_byte; plane_off[2] = x0_byte; plane_off[3] = x0_byte;

    switch (x0 & 3) {
    case 3: plane_off[2]++; plane_width[2]--; /* fallthrough */
    case 2: plane_off[1]++; plane_width[1]--; /* fallthrough */
    case 1: plane_off[0]++; plane_width[0]--; /* fallthrough */
    case 0: break;
    }
    switch (x1 & 3) {
    case 0: plane_width[1]--; /* fallthrough */
    case 1: plane_width[2]--; /* fallthrough */
    case 2: plane_width[3]--; /* fallthrough */
    case 3: break;
    }

    row_seg = (u16)(NRD16(0x41c4) + (u16)(y0 * 5));

    for (plane = 0; plane < 4; ++plane) {
        u16 width = plane_width[plane];
        u16 off = plane_off[plane];
        u16 row;
        if (width == 0) continue;
        vga_out(0x3c4, 0x02);
        vga_out(0x3c5, plane_mask[plane]);
        vga_out(0x3ce, 0x04);
        vga_out(0x3cf, (u8)plane);
        for (row = 0; row < row_count; ++row) {
            u16 col;
            u16 dst = (u16)(off + row * 0x50);
            for (col = 0; col < width; ++col) {
                u8 src_pix = (u8)vga_rd16(row_seg, (u16)(dst + col));
                u8 mapped = mom_rd8(((unsigned)dst_seg << 4) + src_pix);
                vga_wr8(row_seg, (u16)(dst + col), mapped);
            }
        }
    }
}

/* 0x8fcc - horizontal-gradient dithered planar rectangle fill. */
void vga_fill_rect_dithered_hgradient_planar(u16 x0, u16 y0, u16 x1, u16 y1,
                                              u16 ramp_source, u16 ramp_count, u16 scale, u16 dither_start) {
    u16 ramp_limit = (u16)(ramp_count * 2);
    u8 dither_index = (u8)dither_start;
    u16 width = (u16)(x1 - x0 + 1);
    u16 height = (u16)(y1 - y0 + 1);
    u16 x_step;
    u16 x_accum = 0;
    u16 row_seg;
    u16 byte_off;
    u8 plane_mask;
    u16 col;

    vga_build_color_ramp(ramp_source, ramp_count);
    vga_out(0x3c4, 0x02);

    x_step = (u16)((((unsigned long)ramp_count * 0x100u) * (unsigned)scale) / width);

    row_seg = (u16)(NRD16(0x41c4) + (u16)(y0 * 5));
    byte_off = (u16)(x0 >> 2);
    plane_mask = (u8)(1u << (x0 & 3));

    for (col = 0; col < width; ++col) {
        u16 row;
        u16 dst = byte_off;

        vga_out(0x3c5, plane_mask);
        x_accum = (u16)(x_accum + x_step);

        for (row = 0; row < height; ++row) {
            u8 dither_val = NRD8((u16)(0x4214 + dither_index));
            u16 idx;
            u8 color;
            dither_index++;
            idx = (u16)((x_accum + ((u16)dither_val << 1)) >> 8);
            idx &= 0x3f;
            while (idx >= ramp_limit) idx = (u16)(idx - ramp_limit);
            color = NRD8((u16)(0x41d4 + idx));
            vga_wr8(row_seg, dst, color);
            dst = (u16)(dst + 0x50);
        }

        plane_mask <<= 1;
        if (plane_mask == 0x09) {
            plane_mask = 1;
            byte_off++;
        }
    }
}

/* 0x90b6 - draw a dithered planar rectangle (solid+dither edge/middle pattern). */
void vga_draw_dithered_rect_planar(u16 x0, u16 y0, u16 x1, u16 y1,
                                   u16 solid_color, u16 dither_color, u16 unused, u16 prng_seed) {
    u16 seed = prng_step(prng_seed);
    u16 row_seg;
    u16 height;
    u16 left_byte = (u16)(x0 >> 2);
    u16 right_byte = (u16)(x1 >> 2);
    (void)unused;

    vga_out(0x3c4, 0x02);

    if (left_byte == right_byte) {
        /* Same byte column: combine edge masks. */
        u8 mask = (u8)(NRD8(0x41c8 + (x0 & 3)) & NRD8(0x41cc + (x1 & 3)));
        u16 row = (u16)(y1 - y0 + 1);
        u16 dst = left_byte;
        row_seg = (u16)(NRD16(0x41c4) + (u16)(y0 * 5));
        vga_out(0x3c5, mask);
        while (row--) { vga_wr8(row_seg, dst, (u8)solid_color); dst = (u16)(dst + 0x50); }
        return;
    }

    height = (u16)(y1 - y0 + 1);
    row_seg = (u16)(NRD16(0x41c4) + (u16)(y0 * 5));

    /* Left edge */
    {
        u16 dst = left_byte;
        u8 edge_mask = NRD8(0x41c8 + (x0 & 3));
        u8 dither_idx = (u8)seed;
        u16 row;
        for (row = 0; row < height; ++row) {
            vga_out(0x3c5, edge_mask);
            vga_wr8(row_seg, dst, (u8)solid_color);
            vga_out(0x3c5, (u8)(NRD8((u16)(0x4214 + dither_idx)) & edge_mask));
            vga_wr8(row_seg, dst, (u8)dither_color);
            dst = (u16)(dst + 0x50);
            dither_idx++;
        }
    }

    seed = prng_step(seed);

    /* Right edge */
    {
        u16 dst = right_byte;
        u8 edge_mask = NRD8(0x41cc + (x1 & 3));
        u8 dither_idx = (u8)seed;
        u16 row;
        for (row = 0; row < height; ++row) {
            vga_out(0x3c5, edge_mask);
            vga_wr8(row_seg, dst, (u8)solid_color);
            vga_out(0x3c5, (u8)(NRD8((u16)(0x4214 + dither_idx)) & edge_mask));
            vga_wr8(row_seg, dst, (u8)dither_color);
            dst = (u16)(dst + 0x50);
            dither_idx++;
        }
    }

    seed = prng_step(seed);

    /* Middle columns */
    {
        u16 mid_width = (u16)(right_byte - left_byte - 1);
        if (mid_width != 0) {
            u16 row;
            u8 dither_idx = (u8)seed;
            for (row = 0; row < height; ++row) {
                u16 col;
                u16 dst = (u16)(left_byte + 1 + row * 0x50);
                for (col = 0; col < mid_width; ++col) {
                    vga_out(0x3c5, 0x0f);
                    vga_wr8(row_seg, (u16)(dst + col), (u8)solid_color);
                    vga_out(0x3c5, (u8)(NRD8((u16)(0x4214 + dither_idx)) & 0x0f));
                    vga_wr8(row_seg, (u16)(dst + col), (u8)dither_color);
                    dither_idx++;
                }
                seed = prng_step(seed);
                dither_idx = (u8)seed;
            }
        }
    }
}

/* ------------------------------------------------------------------ */
/* 0xd6d9 - octagonal distance estimate between two points            */
/*   dx=|x2-x1| ; dy=|y2-y1| ; result = max(dx,dy) + min(dx,dy)/2      */
/*   (cdq/sub/sar is signed halving, i.e. truncation toward zero)      */
/* ------------------------------------------------------------------ */
u16 FUNC_0D6D9(u16 x1, u16 y1, u16 x2, u16 y2) {
    s16 dx = (s16)(u16)(x2 - x1);
    s16 dy = (s16)(u16)(y2 - y1);
    u16 bx = (u16)(dx < 0 ? -dx : dx);
    u16 cx = (u16)(dy < 0 ? -dy : dy);
    if ((s16)bx > (s16)cx)
        return (u16)(bx + (u16)(s16)((s16)cx / 2));
    return (u16)(cx + (u16)(s16)((s16)bx / 2));
}

/* ------------------------------------------------------------------ */
/* 0xd724 - clipped horizontal span estimate                           */
/*   dx=|x2-x1| ; dy=|y2-y1|                                           */
/*   bx=|<x2 (+/- off) - x1>|  (plus when x2<x1, minus otherwise)      */
/*   dx=min(dx,bx) ; result = max(dx,dy)                               */
/* ------------------------------------------------------------------ */
u16 FUNC_0D724(u16 x1, u16 y1, u16 x2, u16 y2, u16 off) {
    s16 dx = (s16)(u16)(x2 - x1);
    s16 dy = (s16)(u16)(y2 - y1);
    u16 ux = (u16)(dx < 0 ? -dx : dx);
    u16 uy = (u16)(dy < 0 ? -dy : dy);
    u16 ax = (u16)(((s16)x2 < (s16)x1) ? (u16)(x2 + off) : (u16)(x2 - off));
    s16 bx;
    ax = (u16)(ax - x1);
    bx = (s16)ax;
    if (bx < 0) bx = (s16)-bx;
    if ((s16)ux > bx) ux = (u16)bx;
    return (u16)((s16)ux > (s16)uy ? ux : uy);
}

/* ------------------------------------------------------------------ */
/* 0xe768 - copy 0x1f40 words into each of the four VGA planes         */
/*   es=[41c4] (video segment) ; ds=arg ; si=0 ; di=0                  */
/*   for plane mask 1,2,4,8: out 3c5h,mask ; rep movsw                 */
/* ------------------------------------------------------------------ */
void FUNC_0E768(u16 src_seg) {
    u16 vseg = NRD16(0x41c4);
    unsigned src = (unsigned)src_seg << 4;
    u16 plane;
    u16 i;
    for (plane = 0; plane < 4; ++plane) {
        vga_out(0x3c5, (u8)(1u << plane));
        for (i = 0; i < 0x1f40; ++i)
            vga_wr16(vseg, (u16)(i << 1), mom_rd16(src + ((unsigned)i << 1)));
    }
}

/* ------------------------------------------------------------------ */
/* 0x47e5 - reserve n bytes of viewport scratch: when the remaining   */
/*   space (0x1130 - DS:3D54) is smaller, grow the viewport by the     */
/*   shortfall via 0x4821; then bump DS:3D54 by n and return           */
/*   0x9490 + the old offset.                                           */
/* ------------------------------------------------------------------ */
u16 FUNC_047E5(u16 n) {
    if ((u16)(0x1130 - NRD16(0x3d54)) < n)
        FUNC_04821((u16)(n - 0x1130 + NRD16(0x3d54)));
    {
        u16 old = NRD16(0x3d54);
        NWR16(0x3d54, (u16)(old + n));
        return (u16)(0x9490 + old);
    }
}

/* ------------------------------------------------------------------ */
/* 0x7f2c - set and normalize the clipping rectangle                  */
/*   DS:41b2 = x0, DS:41b4 = y0, DS:41b6 = x1, DS:41b8 = y1            */
/*   negatives/overshoot are clamped to 0..0x13f / 0..0xc7, then the   */
/*   corners are ordered.                                             */
/* ------------------------------------------------------------------ */
void FUNC_07F2C(u16 x0, u16 y0, u16 x1, u16 y1) {
    if ((s16)x0 < 0) x0 = 0;
    if ((s16)y0 < 0) y0 = 0;
    if ((s16)x1 > 0x13f) x1 = 0x13f;
    if ((s16)y1 > 0xc7) y1 = 0xc7;
    if ((s16)x0 > (s16)x1) { u16 t = x1; x1 = x0; x0 = t; }
    if ((s16)y0 > (s16)y1) { u16 t = y1; y1 = y0; y0 = t; }
    NWR16(0x41b2, x0);
    NWR16(0x41b6, x1);
    NWR16(0x41b4, y0);
    NWR16(0x41b8, y1);
}

/* ------------------------------------------------------------------ */
/* 0x7fa0 - clipped planar rectangle fill; returns 0 if fully clipped */
/* ------------------------------------------------------------------ */
u16 FUNC_07FA0(u16 x0, u16 y0, u16 x1, u16 y1, u16 color) {
    if ((s16)x1 < (s16)NRD16(0x41b2)) return 0;
    if ((s16)x0 > (s16)NRD16(0x41b6)) return 0;
    if ((s16)y1 < (s16)NRD16(0x41b4)) return 0;
    if ((s16)y0 > (s16)NRD16(0x41b8)) return 0;
    if ((s16)x0 < (s16)NRD16(0x41b2)) x0 = NRD16(0x41b2);
    if ((s16)y0 < (s16)NRD16(0x41b4)) y0 = NRD16(0x41b4);
    if ((s16)x1 > (s16)NRD16(0x41b6)) x1 = NRD16(0x41b6);
    if ((s16)y1 > (s16)NRD16(0x41b8)) y1 = NRD16(0x41b8);
    vga_fill_rect_planar(x0, y0, x1, y1, color);
    return 0;
}

/* ------------------------------------------------------------------ */
/* 0x801c - clipped planar pixel write; returns 0 if outside the clip */
/* ------------------------------------------------------------------ */
u16 FUNC_0801C(u16 x, u16 y, u16 color) {
    if ((s16)x < (s16)NRD16(0x41b2)) return 0;
    if ((s16)x > (s16)NRD16(0x41b6)) return 0;
    if ((s16)y < (s16)NRD16(0x41b4)) return 0;
    if ((s16)y > (s16)NRD16(0x41b8)) return 0;
    vga_write_pixel_planar(x, y, color);
    return 0;
}

/* ------------------------------------------------------------------ */
/* 0x80ab - clipped line core                                         */
/*   Clips (x0,y0)-(x1,y1) against the rectangle DS:41b2..41b8 and     */
/*   draws it with 0x87FA (mode 0, solid) or 0x8903 (patterned).       */
/*   The slope corrections are 32-bit products divided unsigned        */
/*   through the 0x5fe / 0x634 runtime helpers, keeping the original's */
/*   16-bit truncation; pattern_offset is reversed on endpoint swaps   */
/*   and advanced by the clipped-off prefix (one 16-bit remainder of   */
/*   (pattern_offset + prefix) / pattern_length).                      */
/* ------------------------------------------------------------------ */
static u16 clip_slope(u16 mul_hi, u16 mul_lo, u16 div_hi, u16 div_lo,
                      u16 delta)
{
    u32 mul = ((u32)mul_hi << 16) | mul_lo;
    u32 div = ((u32)div_hi << 16) | div_lo;
    u32 prod = (u32)(mul * delta);          /* 0x5fe: low 32 bits */
    return (u16)FUNC_00634(prod, div);      /* 0x634: unsigned divide */
}

void FUNC_080AB(u16 x0, u16 y0, u16 x1, u16 y1, u16 mode, u16 color,
                u16 pat_base, u16 pat_len, u16 pat_off)
{
    u16 flag = 0;
    u16 pat_adj = 0;
    u16 dxh = 0, dxl = 0, dyh = 0, dyl = 0;
    u16 tmp;

    if (x0 == x1) {
        /* vertical: clip x, then order/clip y */
        if ((s16)x0 < (s16)NRD16(0x41b2) || (s16)x1 > (s16)NRD16(0x41b6)) {
            flag = 1;
            goto check_h;
        }
        if ((s16)y1 < (s16)y0) {
            tmp = y1; y1 = y0; y0 = tmp;
            pat_off = (u16)(pat_len - 1 - pat_off);
        }
        if ((s16)y1 < (s16)NRD16(0x41b4) || (s16)y0 > (s16)NRD16(0x41b8)) {
            flag = 1;
            goto check_h;
        }
        if ((s16)y0 < (s16)NRD16(0x41b4)) y0 = NRD16(0x41b4);
        if ((s16)y1 > (s16)NRD16(0x41b8)) y1 = NRD16(0x41b8);
        goto check_h;
    }

    /* order the endpoints by x */
    if ((s16)x1 < (s16)x0) {
        tmp = x1; x1 = x0; x0 = tmp;
        tmp = y1; y1 = y0; y0 = tmp;
        pat_off = (u16)(pat_len - 1 - pat_off);
    }
    {
        s32 v = (s32)(s16)x1 - (s32)(s16)x0;
        dxh = (u16)((u32)v >> 16); dxl = (u16)v;
        v = (s32)(s16)y1 - (s32)(s16)y0;
        dyh = (u16)((u32)v >> 16); dyl = (u16)v;
    }
    /* clip left */
    if ((s16)x0 < (s16)NRD16(0x41b2)) {
        pat_adj = (u16)(NRD16(0x41b2) - x0);
        y0 = (u16)(y0 + clip_slope(dyh, dyl, dxh, dxl, pat_adj));
        x0 = NRD16(0x41b2);
    }
    if ((s16)x0 > (s16)x1) { flag = 1; goto check_h; }
    /* clip right */
    if ((s16)x1 > (s16)NRD16(0x41b6)) {
        u16 delta = (u16)(NRD16(0x41b6) - x0);
        y1 = (u16)(y0 + clip_slope(dyh, dyl, dxh, dxl, delta));
        x1 = NRD16(0x41b6);
    }
    if ((s16)x1 < (s16)x0) { flag = 1; goto check_h; }

check_h:
    if (y0 == y1) {
        /* horizontal: clip y, order/clip x */
        if ((s16)y0 < (s16)NRD16(0x41b4) || (s16)y1 > (s16)NRD16(0x41b8)) {
            flag = 1;
            goto draw;
        }
        if ((s16)x1 < (s16)x0) { tmp = x1; x1 = x0; x0 = tmp; }
        if ((s16)x1 < (s16)NRD16(0x41b2) || (s16)x0 > (s16)NRD16(0x41b6)) {
            flag = 1;
            goto draw;
        }
        if ((s16)x0 < (s16)NRD16(0x41b2)) {
            pat_adj = (u16)(NRD16(0x41b2) - x0);
            x0 = NRD16(0x41b2);
        }
        if ((s16)x1 > (s16)NRD16(0x41b6)) x1 = NRD16(0x41b6);
        goto draw;
    }

    /* order the endpoints by y */
    if ((s16)y1 < (s16)y0) {
        tmp = y1; y1 = y0; y0 = tmp;
        tmp = x1; x1 = x0; x0 = tmp;
    }
    {
        s32 v = (s32)(s16)x1 - (s32)(s16)x0;
        dxh = (u16)((u32)v >> 16); dxl = (u16)v;
        v = (s32)(s16)y1 - (s32)(s16)y0;
        dyh = (u16)((u32)v >> 16); dyl = (u16)v;
    }
    /* clip top */
    if ((s16)y0 < (s16)NRD16(0x41b4)) {
        u16 delta = (u16)(NRD16(0x41b4) - y0);
        x0 = (u16)(x0 + clip_slope(dxh, dxl, dyh, dyl, delta));
        y0 = NRD16(0x41b4);
    }
    if ((s16)y0 > (s16)y1) { flag = 1; goto draw; }
    /* clip bottom */
    if ((s16)y1 > (s16)NRD16(0x41b8)) {
        u16 delta = (u16)(NRD16(0x41b8) - y0);
        x1 = (u16)(x0 + clip_slope(dxh, dxl, dyh, dyl, delta));
        y1 = NRD16(0x41b8);
    }
    if ((s16)y1 < (s16)y0) flag = 1;

draw:
    if (flag) return;
    if (mode == 0) {
        vga_draw_line_planar(x0, y0, x1, y1, color);
        return;
    }
    {
        u16 rem = 0;
        s16 len = (s16)pat_len;
        u16 v = (u16)(pat_off + pat_adj);
        if (len != 0) rem = (u16)((s32)(s16)v % len);
        vga_draw_patterned_line_planar(x0, y0, x1, y1, pat_base, pat_len, rem);
    }
}

/* ------------------------------------------------------------------ */
/* 0x805a - solid clipped line wrapper                                */
/* ------------------------------------------------------------------ */
void FUNC_0805A(u16 x0, u16 y0, u16 x1, u16 y1, u16 color)
{
    FUNC_080AB(x0, y0, x1, y1, 0, color, 0, 0, 0);
}

/* ------------------------------------------------------------------ */
/* 0x8082 - patterned clipped line wrapper                            */
/* ------------------------------------------------------------------ */
void FUNC_08082(u16 x0, u16 y0, u16 x1, u16 y1,
                u16 pat_base, u16 pat_len, u16 pat_off)
{
    FUNC_080AB(x0, y0, x1, y1, 1, 0, pat_base, pat_len, pat_off);
}

/* ------------------------------------------------------------------ */
/* 0x8371 - bevel rectangle outline: top/left in hi_color, bottom/     */
/*   right in lo_color, the bottom/right edges inset by one pixel so   */
/*   the corners are not drawn twice.                                  */
/* ------------------------------------------------------------------ */
void FUNC_08371(u16 x, u16 y, u16 x2, u16 y2, u16 hi_color, u16 lo_color)
{
    vga_draw_line_planar(x, y, x2, y, hi_color);
    vga_draw_line_planar(x, y, x, y2, hi_color);
    vga_draw_line_planar((u16)(x + 1), y2, x2, y2, lo_color);
    vga_draw_line_planar(x2, (u16)(y + 1), x2, y2, lo_color);
}

/* ------------------------------------------------------------------ */
/* 0x83d2 - rectangle outline from origin + size                      */
/* ------------------------------------------------------------------ */
void FUNC_083D2(u16 x, u16 y, u16 w, u16 h, u16 color)
{
    u16 x2 = (u16)(x + w - 1);
    u16 y2 = (u16)(y + h - 1);
    vga_draw_line_planar(x, y, x2, y, color);
    vga_draw_line_planar(x, y, x, y2, color);
    vga_draw_line_planar((u16)(x + 1), y2, x2, y2, color);
    vga_draw_line_planar(x2, (u16)(y + 1), x2, y2, color);
}

/* ------------------------------------------------------------------ */
/* 0x844a - rectangle outline via the clipped solid line 0x805a       */
/* ------------------------------------------------------------------ */
void FUNC_0844A(u16 x, u16 y, u16 w, u16 h, u16 color)
{
    u16 x2 = (u16)(x + w - 1);
    u16 y2 = (u16)(y + h - 1);
    FUNC_0805A(x, y, x2, y, color);
    FUNC_0805A(x, y, x, y2, color);
    FUNC_0805A((u16)(x + 1), y2, x2, y2, color);
    FUNC_0805A(x2, (u16)(y + 1), x2, y2, color);
}

/* ------------------------------------------------------------------ */
/* 0x84be - double bevel box between two corners: the outer edge in   */
/*   c_out_hi (top/left) and c_out_lo (bottom/right), then the same    */
/*   one pixel inside with c_in_hi / c_in_lo.                          */
/* ------------------------------------------------------------------ */
void FUNC_084BE(u16 x, u16 y, u16 x2, u16 y2,
                u16 c_out_hi, u16 c_in_hi, u16 c_out_lo, u16 c_in_lo)
{
    u16 ix, iy, ix2, iy2;

    vga_draw_line_planar(x, y, x2, y, c_out_hi);
    vga_draw_line_planar(x, y, x, y2, c_out_hi);
    vga_draw_line_planar((u16)(x + 1), y2, x2, y2, c_out_lo);
    vga_draw_line_planar(x2, (u16)(y + 1), x2, y2, c_out_lo);

    ix = (u16)(x + 1); iy = (u16)(y + 1);
    ix2 = (u16)(x2 - 1); iy2 = (u16)(y2 - 1);
    vga_draw_line_planar(ix, iy, ix2, iy, c_in_hi);
    vga_draw_line_planar(ix, iy, ix, iy2, c_in_hi);
    vga_draw_line_planar((u16)(ix + 1), iy2, ix2, iy2, c_in_lo);
    vga_draw_line_planar(ix2, (u16)(iy + 1), ix2, iy2, c_in_lo);
}

/* ------------------------------------------------------------------ */
/* 0x8579 - drawing dispatcher by type: selects one of the planar     */
/*   primitives with (x,y)-(x2,y2) as the destination rectangle.       */
/*   The original indexes a 17-entry jump table at CS:0x8d1 (this     */
/*   code segment is based at rel 0x7d60, so the table bytes sit at   */
/*   rel 0x8631 right after the function).                             */
/*     type 0: no-op                                                  */
/*     1: fill rect                 (p1 = colour)                     */
/*     3: colour-map remap rect     (colour-map page 0)               */
/*     5: dithered horizontal-gradient fill (p1..p4)                  */
/*     7: dithered fill              (p1..p4)                         */
/*     13: dithered rect            (p1..p4)                          */
/*     15: colour-map remap rect   (p1 = colour-map page)             */
/*     16: brightness remap rect   (p1 = base offset)                 */
/* ------------------------------------------------------------------ */
void FUNC_08579(u16 x, u16 y, u16 x2, u16 y2, u16 type,
                u16 p1, u16 p2, u16 p3, u16 p4)
{
    switch (type) {
    case 1:
        vga_fill_rect_planar(x, y, x2, y2, p1);
        break;
    case 3:
        vga_colormap_remap_rect_planar(x, y, x2, y2, 0);
        break;
    case 5:
        vga_fill_rect_dithered_hgradient_planar(x, y, x2, y2, p1, p2, p3, p4);
        break;
    case 7:
        vga_fill_rect_dithered_planar(x, y, x2, y2, p1, p2, p3, p4);
        break;
    case 13:
        vga_draw_dithered_rect_planar(x, y, x2, y2, p1, p2, p3, p4);
        break;
    case 15:
        vga_colormap_remap_rect_planar(x, y, x2, y2, p1);
        break;
    case 16:
        vga_brightness_remap_rect_planar(x, y, x2, y2, p1);
        break;
    default:
        break;
    }
}

/* ------------------------------------------------------------------ */
/* 0xc4f4 - commit the palette: for each of the 256 colours whose     */
/*   dirty byte at [A7DE]:0x300 is set, program the DAC (3C8h index,   */
/*   3C9h r/g/b) from the RGB table at [A7DE]:0..0x2ff.  Every 0x80    */
/*   writes it waits for a vertical retrace; the dirty table is then   */
/*   cleared with 0x80 zero words.  The DAC writes are wrapped in      */
/*   cli/sti in the original.                                           */
/* ------------------------------------------------------------------ */
void FUNC_0C4F4(void)
{
    u16 seg = NRD16(0xa7de);
    unsigned base = (unsigned)seg << 4;
    u16 si = 0, bx = 0, di = 0x300, cx = 0;
    u16 i;
#ifdef MOM_USE_SDL2
    /* SDL guard: skip obviously-corrupted uniform palette (e.g. all 1,0,0). */
    {
        u8 r0=mom_rd8(base), g0=mom_rd8(base+1), b0=mom_rd8(base+2);
        int same=1; unsigned k;
        for (k=1;k<16;k++){ if(mom_rd8(base+k*3)!=r0||mom_rd8(base+k*3+1)!=g0||mom_rd8(base+k*3+2)!=b0){ same=0; break; } }
        if (same && (r0!=0||g0!=0||b0!=0)) {
            for (i = 0; i < 0x80; ++i) mom_wr16(base + 0x300 + 2 * i, 0);
            return;
        }
    }
#endif

    do {
        if (cx == 0) {
            while ((vga_in(0x3da) & 8) != 0) ;
            while ((vga_in(0x3da) & 8) == 0) ;
            cx = 0x80;
        }
        si = (u16)(si + 3);
        if (mom_rd8(base + di) != 0) {
            si = (u16)(si - 3);
            vga_out(0x3c8, (u8)bx);
            vga_out(0x3c9, mom_rd8(base + si));
            vga_out(0x3c9, mom_rd8(base + si + 1));
            vga_out(0x3c9, mom_rd8(base + si + 2));
            si = (u16)(si + 3);
            cx--;
        }
        di++;
        bx++;
    } while ((bx & 0xff00) == 0);

    for (i = 0; i < 0x80; ++i)
        mom_wr16(base + 0x300 + 2 * i, 0);
}

/* ------------------------------------------------------------------ */
/* 0xc8d5 - build a 0x100-byte colour-remap table for block `index`.   */
/*   The palette at [A7DE] (0x300 RGB bytes + 0x100 dirty flags at    */
/*   0x300) is tinted towards (r,g,b) scaled by `intensity` (0..100),  */
/*   and every dirty entry is mapped to the closest palette colour     */
/*   (squared RGB distance, entries further than 0x14 per component   */
/*   skipped).  intensity 0 builds the identity map, >= 0x64 maps     */
/*   everything to the entry closest to the raw colour.  The maps     */
/*   live in 0x10-paragraph blocks at [A7DA] + index*0x10.             */
/* ------------------------------------------------------------------ */
void FUNC_0C8D5(u16 index, u16 r, u16 g, u16 b, u16 intensity)
{
    u16 pseg = NRD16(0xa7de);
    unsigned pb = (unsigned)pseg << 4;
    u16 mseg = NRD16(0xa7da);
    unsigned mb = (unsigned)(u16)(mseg + (u16)(index << 4)) << 4;
    u16 ax = (u16)(0x64 - intensity);

    if (ax == 0) goto full;
    if ((s16)ax >= 0x64) goto identity;

    {
        u16 scale = (u16)(((u32)ax * 0x100u) / 0x64u);      /* [cs:0x2a] */
        u16 factor = (u16)(((u32)intensity * 0x100u) / 0x64u);
        u8  base_r = (u8)(((u16)(u8)r * (u8)factor) >> 8);   /* [cs:0x2e] */
        u8  base_g = (u8)(((u16)(u8)g * (u8)factor) >> 8);
        u8  base_b = (u8)(((u16)(u8)b * (u8)factor) >> 8);
        u16 i, j;

        for (i = 0; i < 0x100; ++i) {
            u8 tr, tg, tb;
            u16 best = 0, best_d = 0x2710;
            if (mom_rd8(pb + 0x300 + i) == 0) continue;
            tr = (u8)((u8)(((u16)mom_rd8(pb + 3 * i + 0) * (u8)scale) >> 8) + base_r);
            tg = (u8)((u8)(((u16)mom_rd8(pb + 3 * i + 1) * (u8)scale) >> 8) + base_g);
            tb = (u8)((u8)(((u16)mom_rd8(pb + 3 * i + 2) * (u8)scale) >> 8) + base_b);
            for (j = 0; j < 0x100; ++j) {
                u8 dr, dg, db;
                u16 dist;
                if (mom_rd8(pb + 0x300 + j) == 0) continue;
                dr = (u8)(mom_rd8(pb + 3 * j + 0) - tr); if ((s8)dr < 0) dr = (u8)-dr;
                if ((s8)dr >= 0x15) continue;
                dg = (u8)(mom_rd8(pb + 3 * j + 1) - tg); if ((s8)dg < 0) dg = (u8)-dg;
                if ((s8)dg >= 0x15) continue;
                db = (u8)(mom_rd8(pb + 3 * j + 2) - tb); if ((s8)db < 0) db = (u8)-db;
                if ((s8)db >= 0x15) continue;
                dist = (u16)((u16)db * db);
                dist = (u16)(dist + (u16)dr * dr);
                dist = (u16)(dist + (u16)dg * dg);
                if (dist >= best_d) continue;
                best_d = dist;
                best = j;
            }
            mom_wr8(mb + i, (u8)best);
        }
        return;
    }

identity:                                   /* 0xca47 */
    {
        u16 i;
        for (i = 0; i < 0x100; ++i) mom_wr8(mb + i, (u8)i);
        return;
    }

full:                                       /* 0xca6b */
    {
        u16 best = 0, best_d = 0x2710;
        u16 j;
        for (j = 0; j < 0x100; ++j) {
            u8 dr, dg, db;
            u16 dist;
            dr = (u8)(mom_rd8(pb + 3 * j + 0) - (u8)r); if ((s8)dr < 0) dr = (u8)-dr;
            if ((s8)dr >= 0x15) continue;
            dg = (u8)(mom_rd8(pb + 3 * j + 1) - (u8)g); if ((s8)dg < 0) dg = (u8)-dg;
            if ((s8)dg >= 0x15) continue;
            db = (u8)(mom_rd8(pb + 3 * j + 2) - (u8)b); if ((s8)db < 0) db = (u8)-db;
            if ((s8)db >= 0x15) continue;
            dist = (u16)((u16)db * db);
            dist = (u16)(dist + (u16)dr * dr);
            dist = (u16)(dist + (u16)dg * dg);
            if ((s16)dist >= (s16)best_d) continue;   /* jns: signed here */
            best_d = dist;
            best = j;
        }
        for (j = 0; j < 0x100; ++j) mom_wr8(mb + j, (u8)best);
    }
}

/* ------------------------------------------------------------------ */
/* 0xbf5c / 0xbf79 / 0xbff7 - rebuild the remap tables.                */
/*   Each of the 0x18 table entries at [A7D8] is 4 bytes {r,g,b,i}:    */
/*   entry 0 is the base colour (0,0,0,50), entries 1..0x17 are keyed  */
/*   by their index.  0xbf5c only rebuilds entry 0, 0xbf79 rebuilds    */
/*   all of them, 0xbff7 rebuilds the range a6..a8 (ordered through    */
/*   0xcfbd first; a zero start becomes entry 0 and clamps to 1).      */
/* ------------------------------------------------------------------ */
static void remap_entry(u16 index)
{
    u16 di = (u16)(index << 2);
    u16 seg = NRD16(0xa7d8);
    FUNC_0C8D5(index,
               FUNC_04705(seg, di), FUNC_04705(seg, (u16)(di + 1)),
               FUNC_04705(seg, (u16)(di + 2)), FUNC_04705(seg, (u16)(di + 3)));
}

void FUNC_0BF5C(void)
{
    FUNC_0C8D5(0, 0, 0, 0, 0x32);
}

void FUNC_0BF79(void)
{
    u16 si;
    FUNC_0C8D5(0, 0, 0, 0, 0x32);
    for (si = 1; (s16)si < 0x18; ++si) remap_entry(si);
}

void FUNC_0BFF7(u16 a6, u16 a8)
{
    u16 si;
    if ((s16)a8 < (s16)a6) {          /* the original swaps through 0xcfbd */
        u16 t = a6; a6 = a8; a8 = t;
    }
    if (a6 == 0) {
        FUNC_0C8D5(0, 0, 0, 0, 0x32);
        a6 = 1;
    }
    for (si = a6; (s16)si <= (s16)a8; ++si) remap_entry(si);
}

/* ------------------------------------------------------------------ */
/* 0xc37b - step the scroll position DS:0xA854 by DS:0xA852 towards    */
/*   the target at [a8], bounded by [a6]; DS:431C is the direction     */
/*   latch, flipped when the step hits a bound.                         */
/* ------------------------------------------------------------------ */
void FUNC_0C37B(u16 a6, u16 a8)
{
    u16 si = NRD16(a6);
    u16 di = NRD16(a8);
    u16 step = NRD16(0xa852);
    if (NRD16(0x431c) == 0) {
        if ((s16)di > (s16)si) {
            NWR16(0xa854, (u16)(NRD16(0xa854) + step));
            if ((s16)di < (s16)NRD16(0xa854)) {
                NWR16(0xa854, (u16)(di - 1));
                NWR16(0x431c, 1);
            }
        } else {
            NWR16(0xa854, (u16)(NRD16(0xa854) - step));
            if ((s16)si > (s16)NRD16(0xa854)) {
                NWR16(0xa854, (u16)(si + 1));
                NWR16(0x431c, 1);
            }
        }
    } else {
        if ((s16)di > (s16)si) {
            NWR16(0xa854, (u16)(NRD16(0xa854) - step));
            if ((s16)si > (s16)NRD16(0xa854)) {
                NWR16(0xa854, (u16)(si + 1));
                NWR16(0x431c, 0);
            }
        } else {
            NWR16(0xa854, (u16)(NRD16(0xa854) + step));
            if ((s16)di < (s16)NRD16(0xa854)) {
                NWR16(0xa854, (u16)(di - 1));
                NWR16(0x431c, 0);
            }
        }
    }
}

/* ------------------------------------------------------------------ */
/* 0xc40f - build a linear RGB ramp over `count` palette entries from */
/*   `base`: entry base+si gets start + (end-start)*si/(count-1) per    */
/*   component (signed 16-bit interpolate, truncated), then the range   */
/*   is marked dirty with 0xC097.  count == 1 traps in the original     */
/*   (division by count-1); the single entry is left unset here.        */
/* ------------------------------------------------------------------ */
void FUNC_0C40F(u16 base, u16 count, u16 r0, u16 g0, u16 b0,
                u16 r1, u16 g1, u16 b1)
{
    u16 pseg = NRD16(0xa7de);
    s16 div = (s16)(count - 1);
    u16 si;
#ifdef MOM_USE_SDL2
    { static int d=0; if(d<20){ fprintf(stderr,"[C40F] base=%u count=%u r0=%u g0=%u b0=%u r1=%u g1=%u b1=%u\n",(unsigned)base,(unsigned)count,(unsigned)r0,(unsigned)g0,(unsigned)b0,(unsigned)r1,(unsigned)g1,(unsigned)b1); d++; } }
#endif

    for (si = 0; (s16)si < (s16)count; ++si) {
        if (div == 0) break;
        {
            s32 n = (s32)(s16)si;
            u16 off = (u16)((base + si) * 3);
            s16 r = (s16)(((s32)(s16)(r1 - r0) * n) / div + (s16)r0);
            s16 g = (s16)(((s32)(s16)(g1 - g0) * n) / div + (s16)g0);
            s16 b = (s16)(((s32)(s16)(b1 - b0) * n) / div + (s16)b0);
            FUNC_04744(pseg, off, (u8)r);
            FUNC_04744(pseg, (u16)(off + 1), (u8)g);
            FUNC_04744(pseg, (u16)(off + 2), (u8)b);
        }
    }
    FUNC_0C097(base, (u16)(base + count - 1));
}

/* ------------------------------------------------------------------ */
/* 0xcbe3 - clear the whole screen on both video pages.                */
/* ------------------------------------------------------------------ */
void FUNC_0CBE3(void)
{
    (void)FUNC_0E4BA();
    vga_fill_rect_planar(0, 0, 0x13f, 0xc7, 0);
    (void)FUNC_0E4CC();
    vga_fill_rect_planar(0, 0, 0x13f, 0xc7, 0);
}

/* ------------------------------------------------------------------ */
/* 0xc840 - rotate a palette range with a ping-pong (triangle) phase.  */
/*   For each colour i in [start, start+count): the source index is     */
/*   folded from (i + phase) into [0, 2*count) as a reflecting walk     */
/*   and its RGB is written to DAC entry start+i (after a retrace      */
/*   wait); the dirty table at [A7DE]:0x300 is cleared afterwards.      */
/*   phase is reduced modulo 2*count first.                             */
/* ------------------------------------------------------------------ */
void FUNC_0C840(u16 start, u16 count, u16 phase)
{
    u16 pseg = NRD16(0xa7de);
    unsigned pb = (unsigned)pseg << 4;
    u16 bx = (u16)(count << 1);
    u16 i;

    if (bx == 0) return;                /* the original traps on div by 0 */
#ifdef MOM_USE_SDL2
    { u8 r0=mom_rd8(pb), g0=mom_rd8(pb+1), b0=mom_rd8(pb+2); int same=1; unsigned k; for (k=1;k<16;k++){ if(mom_rd8(pb+k*3)!=r0||mom_rd8(pb+k*3+1)!=g0||mom_rd8(pb+k*3+2)!=b0){ same=0; break; } } if (same && (r0!=0||g0!=0||b0!=0)) { for (i = 0; i < 0x80; ++i) mom_wr16(pb + 0x300 + 2 * i, 0); return; } }
#endif
    phase = (u16)(phase % bx);
    while ((vga_in(0x3da) & 8) != 0) ;
    while ((vga_in(0x3da) & 8) == 0) ;
    for (i = 0; i < count; ++i) {
        u16 v = (u16)(i + phase);
        u16 src;
        if ((s16)v >= (s16)count) {
            v = (u16)(v - count);
            if ((s16)v >= (s16)count) v = (u16)(v - count);
            else v = (u16)(count - v - 1);
        }
        src = (u16)(start + v);
        vga_out(0x3c8, (u8)(start + i));
        vga_out(0x3c9, mom_rd8(pb + 3 * src));
        vga_out(0x3c9, mom_rd8(pb + 3 * src + 1));
        vga_out(0x3c9, mom_rd8(pb + 3 * src + 2));
    }
    for (i = 0; i < 0x80; ++i) mom_wr16(pb + 0x300 + 2 * i, 0);
}

/* ------------------------------------------------------------------ */
/* 0xe04d - copy a rectangle of the hidden VGA page into a buffer.     */
/*   args: dst_seg, x0, y0, x1, y1.  For each of the (x1-x0+1) byte    */
/*   columns it selects the GC read plane (x0+i & 3), then copies      */
/*   (y1-y0+1) bytes walking the source by 0x50 per row; every four    */
/*   columns the source byte column advances by one.  The destination  */
/*   is sequential from dst_seg:0.                                      */
/* ------------------------------------------------------------------ */
void FUNC_0E04D(u16 dst_seg, u16 x0, u16 y0, u16 x1, u16 y1)
{
    u16 w = (u16)(x1 - x0 + 1);
    u16 h = (u16)(y1 - y0 + 1);
    u16 src = (u16)(y0 * 0x50 + (u16)((s16)x0 / 4));
    u16 vseg = NRD16(0x41c4);
    u16 dst = 0;
    u8 plane = (u8)(x0 & 3);
    u16 col;

    for (col = 0; col < w; ++col) {
        u16 s = src;
        u16 row;
        vga_out(0x3ce, 4);
        vga_out(0x3cf, plane);
        for (row = 0; row < h; ++row) {
            mom_wr8(((unsigned)dst_seg << 4) + dst,
                    (u8)vga_rd16(vseg, s));
            dst++;
            s = (u16)(s + 0x50);
        }
        plane++;
        if (plane >= 4) { plane = 0; src++; }
    }
}

/* ------------------------------------------------------------------ */
/* 0xdff3 - capture the rectangle (x0,y0)-(x1,y1) of the hidden video  */
/*   page into a bitmap at dst_seg: 0xEEB8 initializes the descriptor  */
/*   with the absolute width/height, then the planar copy 0xE04D runs  */
/*   into dst_seg+1.                                                   */
/* ------------------------------------------------------------------ */
void FUNC_0DFF3(u16 x0, u16 y0, u16 x1, u16 y1, u16 dst_seg)
{
    u16 w, h;
    (void)FUNC_0E4CC();
    w = (u16)(x1 - x0 + 1);
    h = (u16)(y1 - y0 + 1);
    if ((s16)w < 0) w = (u16)-w;
    if ((s16)h < 0) h = (u16)-h;
    FUNC_0EEB8(w, h, dst_seg);
    FUNC_0E04D((u16)(dst_seg + 1), x0, y0, x1, y1);
}

/* 0xbb1b - push a 4-word record into the parallel arrays at 0xA84A/
 * 0xA842/0xA83A/0xA832 (indexed by DS:431A, capacity 4) and bump the
 * count.  DS:431A >= 4 drops the record. */
void FUNC_0BB1B(u16 a6, u16 a8, u16 aa, u16 ac) {
    u16 i = NRD16(0x431a);
    if ((s16)i >= 4) return;
    NWR16((u16)(0xa84a + 2 * i), a6);
    NWR16((u16)(0xa842 + 2 * i), a8);
    NWR16((u16)(0xa83a + 2 * i), aa);
    NWR16((u16)(0xa832 + 2 * i), ac);
    NWR16(0x431a, (u16)(i + 1));
}


/* 0x9dd1 - framed message with a number: gated by 0xDFE9, saves the
 * 0xA810/0xA80E template words, draws the string at (x,y) via 0x9F94,
 * then the decimal value at x + (width+2)/10 + 1, and restores the
 * template.  Returns 0 (also when the gate is set). */
u16 FUNC_09DD1(u16 x, u16 y, s16 value, u16 str)
{
    u16 len = 0;
    u16 saved_a810, saved_a80e;
    u16 dx;

    if (FUNC_0DFE9() == 1) return 0;
    while (NRD8((u16)(str + len)) != 0) len++;
    saved_a810 = NRD16(0xa810);
    saved_a80e = NRD16(0xa80e);
    ui_init_template(0, 0, 0, 0);
    FUNC_09F94(x, y, str);
    dx = (u16)((u16)(FUNC_0AF46(str) + 2) / 10);
    (void)FUNC_02612(value, 0x9490, 10);
    FUNC_09F94((u16)(x + dx + 1), y, 0x9490);
    ui_init_template(saved_a810, saved_a80e, 0, 0);
    return 0;
}

/* ------------------------------------------------------------------ */
/* 0xae41 / 0xaebf - blit a compressed glyph bitmap.                    */
/*   glyph: pointer into the font segment (DS:0xa816)                  */
/*   x: screen x, width: glyph width in pixels, vseg: video segment     */
/*   Command bytes: 0xRL = run of R rows with color L; 0x80 = end of    */
/*   plane column (next plane, wrapping to the next byte column);      */
/*   0x8N = skip N rows.  The opaque variant (0xaebf) skips color 0.    */
/* ------------------------------------------------------------------ */
static void glyph_blit(u16 glyph, u16 x, u16 width, u16 vseg, int opaque) {
    unsigned font = (unsigned)NRD16(0xa816) << 4;
    u16 si = glyph;
    u16 di = (u16)(x >> 2);
    u16 column = di;
    u8 mask = (u8)(1u << (x & 3));
    u16 columns = width;

    vga_out(0x3c4, 2);
    vga_out(0x3c5, mask);
    for (;;) {
        u8 cmd = mom_rd8(font + si);
        si++;
        if (!(cmd & 0x80)) {
            u32 run = (u32)(cmd >> 4);
            if (run == 0) run = 0x10000;   /* `loop` with cx=0 */
            if (opaque && (cmd & 0x0f) == 0) {
                /* original quirk: skip one row, then write the command
                 * byte itself for the remaining rows */
                di = (u16)(di + 0x50);
                while (--run) {
                    vga_wr8(vseg, di, cmd);
                    di = (u16)(di + 0x50);
                }
            } else {
                u8 color = mom_rd8(font + (cmd & 0x0f));
                do {
                    vga_wr8(vseg, di, color);
                    di = (u16)(di + 0x50);
                } while (--run);
            }
        } else {
            u16 n = (u16)(cmd & 0x7f);
            if (n != 0) {
                di = (u16)(di + n * 0x50);
            } else {
                di = column;
                mask = (u8)(mask << 1);
                if (mask >= 9) { mask = 1; di++; }
                column = di;
                vga_out(0x3c5, mask);
                if (--columns == 0) return;
            }
        }
    }
}

void FUNC_0AE41(u16 glyph, u16 x, u16 width, u16 vseg) {
    glyph_blit(glyph, x, width, vseg, 0);
}
void FUNC_0AEBF(u16 glyph, u16 x, u16 width, u16 vseg) {
    glyph_blit(glyph, x, width, vseg, 1);
}

/* ------------------------------------------------------------------ */
/* 0xacaa - draw one character at (x,y); returns the next x.           */
/*   Uses the font metrics at DS:0xa816 (spacing +0x48, widths +0x4a,  */
/*   glyph pointers +0xaa) and the video segment [0x41c4] + y*5.       */
/*   Chars outside 0x20..0x7d are not drawn.                            */
/* ------------------------------------------------------------------ */
u16 FUNC_0ACAA(u16 x, u16 y, u16 ch) {
    u16 vseg, width, next;
    u16 glyph;
    unsigned font = (unsigned)NRD16(0xa816) << 4;
    u16 idx;
    if ((s16)ch < 0x20 || (s16)ch >= 0x7e) return x;
    vseg = (u16)(NRD16(0x41c4) + (u16)(y * 5));
    idx = (u16)(ch - 0x20);
    width = mom_rd8(font + 0x4a + idx);
    next = (u16)(x + mom_rd16(font + 0x48) + width);
    glyph = mom_rd16(font + 0xaa + (u16)(idx << 1));
    FUNC_0AE41(glyph, x, width, vseg);
    return next;
}

/* 0xad1e - draw one character with the opaque glyph blitter.
 * Same font metrics as 0xACAA; chars outside 0x20..0x7d are skipped and x
 * is returned.  The scratch words CS:0x12/0x16 hold x and the next x. */
u16 FUNC_0AD1E(u16 x, u16 y, u16 ch)
{
    u16 vseg, width, next;
    u16 glyph;
    unsigned font = (unsigned)NRD16(0xa816) << 4;
    u16 idx;

    ch = (u16)(ch & 0xff);
    if ((s16)ch < 0x20 || (s16)ch >= 0x7e) return x;
    vseg = (u16)(NRD16(0x41c4) + (u16)(y * 5));
    idx = (u16)(ch - 0x20);
    width = mom_rd8(font + 0x4a + idx);
    next = (u16)(mom_rd16(font + 0x48) + width + x);
    cs_wr16(0x16, next);
    glyph = mom_rd16(font + 0xaa + (u16)(idx << 1));
    cs_wr16(0x12, x);
    FUNC_0AEBF(glyph, x, width, vseg);
    return next;
}

/* ------------------------------------------------------------------ */
/* 0xafef - clipped glyph plane blitter.                                */
/*   Builds a `height`-entry row of color indices for each plane        */
/*   column from the compressed glyph stream, then writes only the     */
/*   [yoff,height) part to VRAM, skipping 0xff (transparent).           */
/*   The original keeps the row in CS:0x24 scratch; a local array is   */
/*   used here (writes past the buffer are dropped).                    */
/* ------------------------------------------------------------------ */
void FUNC_0AFEF(u16 glyph, u16 x, u16 yoff, u16 width, u16 height, u16 vseg) {
    unsigned font = (unsigned)NRD16(0xa816) << 4;
    u16 si = glyph;
    u16 column = (u16)(x >> 2);
    u8 mask = (u8)(1u << (x & 3));
    u16 columns = width;
    u16 span = (u16)(height - yoff);
    u8 row[0x100];
    u16 j;

    vga_out(0x3c4, 2);
    vga_out(0x3c5, mask);
    do {
        u16 rp = 0;
        u16 guard = 0;
        for (j = 0; j < height && j < 0x100; ++j) row[j] = 0xff;
        for (;;) {
            u8 cmd;
            /* Host safety guard: the original trusts the glyph stream to
             * end with 0x80 before the font data runs out. */
            if (++guard > 0x400) break;
            cmd = mom_rd8(font + si);
            si++;
            if (!(cmd & 0x80)) {
                /* b043: run = cmd >> 4 and `rep stosb` writes exactly that
                 * many pixels - a zero high nibble fills nothing. */
                u16 run = (u16)(cmd >> 4);
                u8 color = mom_rd8(font + (cmd & 0x0f));
                while (run--) {
                    if (rp < 0x100) row[rp] = color;
                    rp++;
                }
            } else {
                u16 n = (u16)(cmd & 0x7f);
                if (n == 0) break;         /* 0x80: end of this column */
                rp = (u16)(rp + n);
            }
        }
        {
            u16 d = column;
            u16 r = yoff;
            for (j = 0; j < span; ++j) {
                u8 px = (r < 0x100) ? row[r] : 0xff;
                r++;
                if (px != 0xff) vga_wr8(vseg, d, px);
                d = (u16)(d + 0x50);
            }
        }
        mask = (u8)(mask << 1);
        if (mask >= 9) { mask = 1; column++; }
        vga_out(0x3c5, mask);
    } while (--columns);
}

/* ------------------------------------------------------------------ */
/* 0xaf9b - clipped glyph blit: skip xoff plane columns of the glyph,  */
/*   then draw width columns starting at (x,y); yoff/height select the */
/*   visible rows.  Returns nothing useful (the original leaves AX).    */
/* ------------------------------------------------------------------ */
void FUNC_0AF9B(u16 x, u16 y, u16 ch_index, u16 xoff, u16 width,
                u16 yoff, u16 height) {
    u16 vseg = (u16)(NRD16(0x41c4) + (u16)(y * 5));
    unsigned font = (unsigned)NRD16(0xa816) << 4;
    u16 si = mom_rd16(font + 0xaa + (u16)(ch_index << 1));
    u16 n = xoff;
    while (n) {
        u8 a;
        do { a = mom_rd8(font + si); si++; } while (a != 0x80);
        n--;
    }
    FUNC_0AFEF(si, x, yoff, width, height, vseg);
}

/* ------------------------------------------------------------------ */
/* 0xa3af - draw one character with clipping; returns the next x.     */
/*   Fully inside the clip -> 0xacaa.  Otherwise compute the visible  */
/*   sub-rectangle and call 0xaf9b.                                     */
/* ------------------------------------------------------------------ */
u16 FUNC_0A3AF(u16 x, u16 y, u16 ch) {
    unsigned font = (unsigned)NRD16(0xa816) << 4;
    u16 ci = (u16)(ch - 0x20);
    u16 height, spacing, width, next, xoff, yoff, vis_h;

    if ((s16)ci < 0 || (s16)ci > 0x5e) return x;
    height = mom_rd16(font + 0x10);
    spacing = mom_rd16(font + 0x48);
    width = mom_rd8(font + 0x4a + ci);
    if ((s16)x >= (s16)NRD16(0x41b2) &&
        (s16)(x + width) <= (s16)NRD16(0x41b6) &&
        (s16)y >= (s16)NRD16(0x41b4) &&
        (s16)(y + height) <= (s16)NRD16(0x41b8)) {
        return FUNC_0ACAA(x, y, ch);
    }
    next = (u16)(x + width + spacing);
    if ((s16)x < (s16)NRD16(0x41b2)) {
        xoff = (u16)(NRD16(0x41b2) - x);
        if ((s16)xoff >= (s16)width) return next;
        x = NRD16(0x41b2);
        width = (u16)(width - xoff);
    } else {
        xoff = 0;
    }
    if ((s16)(x + width) > (s16)NRD16(0x41b6)) {
        width = (u16)(NRD16(0x41b6) + 1 - x);
        if ((s16)width < 1) return next;
    }
    if ((s16)y < (s16)NRD16(0x41b4)) {
        yoff = (u16)(NRD16(0x41b4) - y);
        y = NRD16(0x41b4);
    } else {
        yoff = 0;
    }
    if ((s16)(y + height) > (s16)NRD16(0x41b8))
        vis_h = (u16)(NRD16(0x41b8) + 1 - y);
    else
        vis_h = height;
    FUNC_0AF9B(x, y, ci, xoff, width, yoff, vis_h);
    return next;
}

/* ------------------------------------------------------------------ */
/* 0xa296 - draw a string at (x,y) with `color`, returning the final  */
/*   x.  Control codes 1..4 dispatch to the UI helpers (only when     */
/*   color != 0); 0xd/0x14/0x15/0x19/0x1d stop.  The x/y cursor is     */
/*   kept in DS:0xa814/0xa812 like the original.                        */
/* ------------------------------------------------------------------ */
u16 FUNC_0A296(u16 x, u16 y, u16 str, u16 color) {
    u16 height = mom_rd16(((unsigned)NRD16(0xa816) << 4) + 0x10);
    u16 width, index = 0;

    NWR16(0xa814, x);
    NWR16(0xa812, y);
    if ((s16)y > (s16)NRD16(0x41b8)) return 0;
    if ((s16)(y + height) <= (s16)NRD16(0x41b4)) return 0;
    if ((s16)x > (s16)NRD16(0x41b6)) return x;
    width = FUNC_0AF46(str);
    if ((s16)(x + width) < (s16)NRD16(0x41b2)) return (u16)(x + width);
    for (;;) {
        s8 ch = (s8)NRD8((u16)(str + index));
        if (ch == 0) break;
        switch ((u8)ch) {
        case 0x01: if (color != 0) FUNC_09D1C(); break;
        case 0x02: if (color != 0) FUNC_09D2A(); break;
        case 0x03: if (color != 0) FUNC_09D51(); break;
        case 0x04: if (color != 0) FUNC_09D2A(); break;
        case 0x0d: case 0x14: case 0x15: case 0x19: case 0x1d:
            return NRD16(0xa814);
        default:
            NWR16(0xa814, FUNC_0A3AF(NRD16(0xa814), NRD16(0xa812), (u16)(s16)ch));
            break;
        }
        index++;
    }
    return NRD16(0xa814);
}

/* ------------------------------------------------------------------ */
/* 0x9b49 - justified word-wrap text drawer.                           */
/*   Draws str at (x,y); when `width` is nonzero the first text run is */
/*   measured and the leftover width is distributed over its spaces    */
/*   (quotient per space, remainder for the first ones).               */
/*   Control codes: 1..4 dispatch to the UI helpers when flag != 0,    */
/*   0xd/0x14 start a new line (y += font[0x44], x reset), 0x15 stops, */
/*   0x19/0x1d add the following byte to x.  Characters are drawn via  */
/*   0xACAA (or the opaque 0xAD1E when DS:4316 is set), keeping the    */
/*   cursor in DS:0xA814/0xA812.  Returns the final x.                  */
/* ------------------------------------------------------------------ */
u16 FUNC_09B49(u16 x, u16 y, u16 str, u16 flag, u16 width)
{
    u16 idx = 0;
    u16 spaces = 0;
    u16 spaces_done = 0;
    u16 extra_rem = 0;
    u16 extra_per = 0;
    u16 scan;

    NWR16(0xa814, x);
    NWR16(0xa812, y);
    if (width != 0) {
        for (scan = 0; ; ++scan) {
            u8 c = NRD8((u16)(str + scan));
            if (c == 0 || c == 0x0d || c == 0x14 || c == 0x19 ||
                c == 0x15 || c == 0x1d)
                break;
            if (c == ' ') spaces++;
        }
        if (spaces == 0) {
            width = 0;
        } else {
            u16 remain = (u16)(width - FUNC_0AF46(str));
            if ((s16)remain <= 0) {
                width = 0;
            } else {
                extra_rem = (u16)(remain % spaces);
                extra_per = (u16)(remain / spaces);
            }
        }
    }
    for (;;) {
        s8 ch = (s8)NRD8((u16)(str + idx));
        if (ch == 0) break;
        switch ((u8)ch) {
        case 0x01: if (flag != 0) FUNC_09D1C(); break;
        case 0x02: if (flag != 0) FUNC_09D2A(); break;
        case 0x03: if (flag != 0) FUNC_09D51(); break;
        case 0x04: if (flag != 0) FUNC_09D2A(); break;
        case 0x0d:
        case 0x14:
            NWR16(0xa812, (u16)(NRD16(0xa812) +
                                FUNC_04719(NRD16(0xa816), 0x44)));
            NWR16(0xa814, x);
            break;
        case 0x15:
            return NRD16(0xa814);
        case 0x19:
        case 0x1d:
            NWR16(0xa814, (u16)(x + NRD8((u16)(str + idx + 1))));
            idx++;
            break;
        default:
            if (NRD16(0x4316) == 0)
                NWR16(0xa814, FUNC_0ACAA(NRD16(0xa814), NRD16(0xa812),
                                        (u16)(s16)ch));
            else
                NWR16(0xa814, FUNC_0AD1E(NRD16(0xa814), NRD16(0xa812),
                                        (u16)(s16)ch));
            if (width != 0 && (u8)ch == ' ') {
                NWR16(0xa814, (u16)(NRD16(0xa814) + extra_per));
                if ((s16)spaces_done < (s16)extra_rem)
                    NWR16(0xa814, (u16)(NRD16(0xa814) + 1));
                spaces_done++;
            }
            break;
        }
        idx++;
    }
    return NRD16(0xa814);
}

/* ------------------------------------------------------------------ */
/* 0xa0dc - styled corner decoration around (x,y) plus the string.    */
/*   style = peekb(font,0x12); the 16 color entries are first set to  */
/*   DS:4314.  Depending on the style, up to 13 single-char draws are  */
/*   made around the position; then 0x9d78(peekb(font,0x13)) runs and  */
/*   the string itself is drawn at (x,y) in color 1.                    */
/* ------------------------------------------------------------------ */
u16 FUNC_0A0DC(u16 x, u16 y, u16 str) {
    u16 style = FUNC_04705(NRD16(0xa816), 0x12);
    if (style != 0) {
        u16 i;
        for (i = 0; i < 0x10; ++i)
            FUNC_04744(NRD16(0xa816), i, NRD8(0x4314));
        if (style != 2) {
            (void)FUNC_0A296((u16)(x + 1), (u16)(y + 1), str, 0);
            (void)FUNC_0A296(x, (u16)(y + 1), str, 0);
            (void)FUNC_0A296((u16)(x + 1), y, str, 0);
        }
        if (style != 1 && style != 3) {
            (void)FUNC_0A296((u16)(x - 1), y, str, 0);
            (void)FUNC_0A296((u16)(x - 1), (u16)(y - 1), str, 0);
            (void)FUNC_0A296(x, (u16)(y - 1), str, 0);
        }
        if (style == 3 || style == 5) {
            (void)FUNC_0A296((u16)(x + 2), (u16)(y + 2), str, 0);
            (void)FUNC_0A296((u16)(x + 2), (u16)(y + 1), str, 0);
            (void)FUNC_0A296((u16)(x + 1), (u16)(y + 2), str, 0);
        }
        if ((s16)style > 3) {
            (void)FUNC_0A296((u16)(x - 1), (u16)(y + 1), str, 0);
            (void)FUNC_0A296((u16)(x + 1), (u16)(y - 1), str, 0);
        }
        if (style == 5) {
            (void)FUNC_0A296(x, (u16)(y + 2), str, 0);
            (void)FUNC_0A296((u16)(x + 2), y, str, 0);
        }
        FUNC_09D78(FUNC_04705(NRD16(0xa816), 0x13));
    }
    return FUNC_0A296(x, y, str, 1);
}

/* ------------------------------------------------------------------ */
/* 0x9f94 - draw a framed message at (x*10, y*10) in color y.         */
/*   Saves video segment, clip rectangle and font fields; fills the    */
/*   box twice (drawing on both video pages, flipping in between),     */
/*   then restores everything.  The box corners are decorated by       */
/*   0xa0dc.  AB64 is called with two args; the original reads the     */
/*   remaining two from the stack, zeros are used here.                 */
/* ------------------------------------------------------------------ */
void FUNC_09F94(u16 x, u16 y, u16 str) {
    u16 saved_vseg = NRD16(0x41c4);
    u16 sx = (u16)(x * 10);
    u16 sy = (u16)(y * 10);
    u16 clip_x0 = NRD16(0x41b2), clip_y0 = NRD16(0x41b4);
    u16 clip_x1 = NRD16(0x41b6), clip_y1 = NRD16(0x41b8);
    u16 saved_a810 = NRD16(0xa810);
    u16 saved_a80e = NRD16(0xa80e);
    int pass;

    FUNC_07F2C(0, 0, 0x13f, 0xc7);
    ui_init_template(0, 0, 0, 0);
    FUNC_0E4BA();
    for (pass = 0; pass < 2; ++pass) {
        u16 h = FUNC_04705(NRD16(0xa816), 0x10);
        u16 w = FUNC_0AF46(str);
        (void)FUNC_07FA0((u16)(sx - 3), (u16)(sy - 3),
                         (u16)(sx + w + 4), (u16)(sy + h + 5), y);
        FUNC_0A0DC((u16)(sx + 1), (u16)(sy + 1), str);
        if (pass == 0) FUNC_0E4CC();      /* flip to the other page */
    }
    FUNC_07F2C(clip_x0, clip_y0, clip_x1, clip_y1);
    ui_init_template(saved_a810, saved_a80e, 0, 0);
    NWR16(0x41c4, saved_vseg);
}

/* ------------------------------------------------------------------ */
/* 0x0eeb8 - initialize a 10-byte bitmap descriptor at seg:[0..9]     */
/*   {width, height, 0xde0a, 0, 0} and clear the width*height pixel    */
/*   area starting at seg:0x10.                                       */
/* ------------------------------------------------------------------ */
void FUNC_0EEB8(u16 width, u16 height, u16 seg) {
    u16 i;
    u16 n;
    FUNC_04759(seg, 0, width);
    FUNC_04759(seg, 2, height);
    FUNC_04759(seg, 4, 0xde0a);
    FUNC_04759(seg, 6, 0);
    FUNC_04759(seg, 8, 0);
    n = (u16)(width * height);
    for (i = 0; i < n; ++i)
        mom_wr8(((unsigned)seg << 4) + 0x10 + (unsigned)i, 0);
}

/* ------------------------------------------------------------------ */
/* 0x17a2b - hit-test the mouse against the 0x26-byte panel records.   */
/*   The record array is the far pointer at DS:0xa8a2 (off) / a8a4    */
/*   (seg), count DS:0xa898.  The hovered region id from the regular   */
/*   hit test (DS:0xa894) is added to both mouse coordinates.          */
/*   Record fields: +0 x1, +2 y1, +4 x2, +6 y2.  Returns the first     */
/*   matching index (0 = none).                                        */
/* ------------------------------------------------------------------ */
u16 FUNC_17A2B(void) {
    u16 mx = FUNC_1452C();
    u16 my = FUNC_14537();
    u16 found = 0;
    u16 i;

    FUNC_13F82(mx, my);
    NWR16(0xa894, FUNC_13FE7());
    for (i = 1; i < NRD16(0xa898); ++i) {
        u16 rec_off = (u16)(NRD16(0xa8a2) + (u16)(i * 0x26));
        unsigned rec = ((unsigned)NRD16(0xa8a4) << 4) + rec_off;
        u16 x1 = mom_rd16(rec);
        u16 y1 = mom_rd16((unsigned)(rec + 2));
        u16 x2 = mom_rd16((unsigned)(rec + 4));
        u16 y2 = mom_rd16((unsigned)(rec + 6));
        u16 rx = (u16)(mx + NRD16(0xa894));
        u16 ry = (u16)(my + NRD16(0xa894));
        if ((s16)rx < (s16)x1 || (s16)rx > (s16)x2) continue;
        if ((s16)ry < (s16)y1 || (s16)ry > (s16)y2) continue;
        found = i;
        break;
    }
    return found;
}

/* ------------------------------------------------------------------ */
/* 0x19731 - fill the panel record at index DS:0xa898.                */
/*   record = far [DS:0xa8a2/a8a4] + index*0x26.  Fields:             */
/*     +0 x, +2 y, +4 x+width-1, +6 y+height-1, +a arg6, +c DS:a810,   */
/*     +e DS:a80e, +16 arg3, +1c 0x11c86(seg), +20 seg, +24 title char.*/
/*   The title char is uppercased for 'a'..'z'.                        */
/* ------------------------------------------------------------------ */
void FUNC_19731(u16 x, u16 y, u16 arg3, u16 seg, u16 title_ptr, u16 arg6) {
    unsigned rec = ((unsigned)NRD16(0xa8a4) << 4) +
                   (u16)(NRD16(0xa8a2) + (u16)(NRD16(0xa898) * 0x26));
    mom_wr16(rec, x);
    mom_wr16((unsigned)(rec + 2), y);
    mom_wr16((unsigned)(rec + 0x16), arg3);
    mom_wr16((unsigned)(rec + 4), (u16)(x + wrap_fb15(seg) - 1));
    mom_wr16((unsigned)(rec + 6), (u16)(y + wrap_fb29(seg) - 1));
    mom_wr16((unsigned)(rec + 0x0c), get_a810());
    mom_wr16((unsigned)(rec + 0x0e), get_a80e());
    mom_wr16((unsigned)(rec + 0x0a), arg6);
    mom_wr16((unsigned)(rec + 0x20), seg);
    mom_wr16((unsigned)(rec + 0x1c), FUNC_11C86(seg));
    {
        u8 ch = NRD8(title_ptr);
        if (ch > 0x60 && ch < 0x7b) ch = (u8)(ch + 0xe0);
        mom_wr8((unsigned)(rec + 0x24), ch);
    }
}

/* ------------------------------------------------------------------ */
/* 0x198bb - register a panel record: fill it, clear field +8, bump   */
/*   the count and return the new record's index.                      */
/* ------------------------------------------------------------------ */
u16 FUNC_198BB(u16 x, u16 y, u16 arg3, u16 seg, u16 title_ptr, u16 arg6) {
    u16 index;
    FUNC_19731(x, y, arg3, seg, title_ptr, arg6);
    index = NRD16(0xa898);
    {
        unsigned rec = ((unsigned)NRD16(0xa8a4) << 4) +
                       (u16)(NRD16(0xa8a2) + (u16)(index * 0x26));
        mom_wr16((unsigned)(rec + 8), 0);
    }
    NWR16(0xa898, (u16)(index + 1));
    return index;
}

/* ------------------------------------------------------------------ */
/* 0xdf5a - load an 8x8 font through the BIOS:                        */
/*   INT 10h AX=1017h, BX=block<<6, CX=0x40, DX=data offset (ES=DS).   */
/* ------------------------------------------------------------------ */
void FUNC_0DF5A(u16 block, u16 data_off) {
    bios_font_shim(0x1017, (u16)(block << 6), 0x40, data_off);
}

/* ------------------------------------------------------------------ */
/* 0xdf83 - read one 320-pixel scanline from the four VGA planes into  */
/*   a near buffer.  For each of 0x50 bytes it reads planes 0..3 while */
/*   walking SI downwards (SI is decremented after the first three).   */
/* ------------------------------------------------------------------ */
void FUNC_0DF83(u16 row, u16 dst) {
    u16 si = (u16)(row * 0x50);
    u16 di = dst;
    u16 vseg = NRD16(0x41c4);
    u16 cx = 0x50;
    while (cx--) {
        int p;
        for (p = 0; p < 4; ++p) {
            vga_out(0x3ce, 4);
            vga_out(0x3cf, (u8)p);
            NWR8(di, (u8)(vga_rd16(vseg, si) & 0xff));
            di++;
            if (p != 3) si--;
        }
    }
}

/* ------------------------------------------------------------------ */
/* 0xa5d5 - wrapper: FUNC_0A5F1(a6, a8, aa, 0, ac)                    */
/* ------------------------------------------------------------------ */
void FUNC_0A5D5(u16 a6, u16 a8, u16 aa, u16 ac) {
    FUNC_0A5F1(a6, a8, aa, 0, ac);
}

/* ------------------------------------------------------------------ */
/* 0x1495b / 0x149ef - restore VRAM words from the command list at     */
/*   DS:0x43B2.  List: {column offset, group count, row count, data...} */
/*   For each plane mask 1,2,4,8 the rows are written down one column   */
/*   with a stride of 0x4e, then the column is moved right by two for   */
/*   the next group.  0x149ef targets the off-screen 0xA800 buffer.     */
/* ------------------------------------------------------------------ */
static void vram_restore_list(u16 vseg) {
    u16 list = 0x43b2;
    u16 base, rows, groups, si = 0;
    u8 bl, bh;
    if (NRD16(0x438c) == 0) return;
    base = NRD16(list); si = 2;
    groups = NRD8((u16)(list + si)); si += 2;
    rows = NRD16((u16)(list + si)); si += 2;
    for (bl = 1; bl != 0x10; bl = (u8)(bl << 1)) {
        vga_out(0x3c4, 2);
        vga_out(0x3c5, bl);
        bh = 0;
        do {
            u16 cx = rows;
            u16 d = (u16)(base + ((u16)bh << 1));
            while (cx--) {
                vga_wr16(vseg, d, NRD16((u16)(list + si)));
                si += 2;
                d = (u16)(d + 0x4e);
            }
        } while (++bh != (u8)groups);
    }
}

void FUNC_1495B(void) {
    if (NRD16(0x438c) == 0) return;
    vram_restore_list((u16)(((u16)(1 - NRD16(0x41c6)) << 10) + 0xa000));
}

void FUNC_149EF(void) {
    if (NRD16(0x438c) == 0) return;
    vram_restore_list(0xa800);
}

/* ------------------------------------------------------------------ */
/* 0xe547 - copy the visible video page onto the other page in 16      */
/*   chunks of 0xFA0 bytes, refreshing the mouse cursor whenever the    */
/*   mouse moved.  The original uses `rep movsb` with the graphics      */
/*   controller bit mask cleared, which copies all four planes; here    */
/*   each plane is read through the read-map and written with a        */
/*   single-plane write mask.                                           */
/* ------------------------------------------------------------------ */
static void vram_copy_all_planes(u16 dst_seg, u16 dst, u16 src_seg, u16 src,
                                 u16 n) {
    u16 i;
    for (i = 0; i < n; ++i) {
        int p;
        for (p = 0; p < 4; ++p) {
            u8 b;
            vga_out(0x3ce, 4); vga_out(0x3cf, (u8)p);
            b = (u8)vga_rd16(src_seg, (u16)(src + i));
            vga_out(0x3c4, 2); vga_out(0x3c5, (u8)(1u << p));
            vga_wr8(dst_seg, (u16)(dst + i), b);
        }
    }
    vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
}

void FUNC_0E547(void) {
    u16 mx0, my0, page_seg, other_seg, si, di;
    FUNC_1426E();                              /* save keyboard state */
    mx0 = FUNC_1452C();
    my0 = FUNC_14537();
    page_seg = (u16)((NRD16(0x41c6) << 10) + 0xa000);
    other_seg = (u16)(0xa400 - page_seg + 0xa000);
    si = 0;
    di = 0;
    do {
        vram_copy_all_planes(other_seg, di, page_seg, si, 0xfa0);
        si = (u16)(si + 0xfa0);
        di = (u16)(di + 0xfa0);
        FUNC_1495B();
        {
            u16 my = FUNC_14537();
            u16 mx = FUNC_1452C();
            if (mx != mx0 || my != my0) {
                FUNC_13F82(mx, my);
                FUNC_148CB();
                FUNC_14648(mx, my);
                FUNC_13F82(mx, my);
                FUNC_14A74(mx, my);
                FUNC_14542(mx, my);
            }
        }
    } while (si < 0x3e80);
    FUNC_1495B();
    FUNC_14286();                              /* restore keyboard state */
}

/* 0x11d16 - mark byte 8 of a segment: pokeb(seg, 8, 1). */
void FUNC_11D16(u16 seg) {
    FUNC_04744(seg, 8, 1);
}

/* 0xbbf9 - word at DS:A816:0x10. */
u16 FUNC_0BBF9(void) {
    return FUNC_04719(NRD16(0xa816), 0x10);
}

/* 0xc111 - copy 0x300 bytes from [A7DE]:0 to [A7DC]:0. */
void FUNC_0C111(void) {
    FUNC_0D012(0, NRD16(0xa7dc), 0, NRD16(0xa7de), 0x300);
}

/* 0xc130 - the same copy, then fill [0..0xff] with 1 via 0xC097. */
void FUNC_0C130(void) {
    FUNC_0D012(0, NRD16(0xa7dc), 0, NRD16(0xa7de), 0x300);
    FUNC_0C097(0, 0xff);
}

/* 0xc0ba - clear the bytes a6..a8 (signed range) at [A7D6]:. */
void FUNC_0C0BA(u16 a6, u16 a8) {
    u16 si = a6;
    while ((s16)si <= (s16)a8) {
        FUNC_04744(NRD16(0xa7d6), si, 0);
        si++;
    }
}

/* 0xc0dc - clear 3*(a8-a6+1) bytes at [A7DE]:3*a6. */
void FUNC_0C0DC(u16 a6, u16 a8) {
    u16 count = (u16)(a8 - a6 + 1);
    u16 seg = NRD16(0xa7de);
    u16 di = (u16)(a6 * 3);
    u16 cx = (u16)(count * 3);
    while (cx--) FUNC_04744(seg, di++, 0);
}

/* 0xc15c - copy 3*a8 bytes from DS:aa to [A7DE]:3*a6, then mark the
 * 3-byte rows a6..a6+a8-1. */
void FUNC_0C15C(u16 a6, u16 a8, u16 aa) {
    FUNC_0D012((u16)(3 * a6), NRD16(0xa7de), aa, (u16)(DS_BASE >> 4),
               (u16)(3 * a8));
    FUNC_0C097(a6, (u16)(a6 + a8 - 1));
}

/* 0xcb05 - copy a run of 3-byte palette entries from a structure into the
 * palette buffer at [A7DE], marking the touched entries dirty.
 *   seg:[0xa] == 0: di = 0, walk the structure at seg:0xe.
 *   seg:[0xa] != 0: di = seg:[0xc], map EMS logical page seg:[0xb] into
 *   physical pages 0/1 (handle in seg:[0xa]) and walk the EMS window at
 *   DS:40e4.
 *   count == 0 or entry[6] == 0 selects the {src, dst, n} triple at the
 *   record; otherwise record (count-1) is used: {src, dst:n}.
 */
void FUNC_0CB05(u16 seg, u16 count) {
    unsigned dsb;
    u16 es = NRD16(0xa7de);
    u16 si, bx, cx, di, dx;

    dsb = (unsigned)seg << 4;
    if (mom_rd8(dsb + 0xa) == 0) {
        di = 0;
    } else {
        u16 handle = mom_rd16(dsb + 0xa);
        u16 logical = mom_rd8(dsb + 0xb);
        di = mom_rd16(dsb + 0xc);
        (void)ems_map_page_shim(0, logical, handle);
        (void)ems_map_page_shim(1, logical, handle);
        dsb = (unsigned)NRD16(0x40e4) << 4;
    }

    si = (u16)(0xe + di);
    bx = mom_rd16(dsb + si); si = (u16)(si + 2);
    si = (u16)(bx + di);
    bx = si;
    if (count == 0 || mom_rd8(dsb + bx + 6) == 0) {
        dx = mom_rd16(dsb + si); si = (u16)(si + 2);
        dx = (u16)(dx + di);
        di = mom_rd16(dsb + si); si = (u16)(si + 2);
        cx = mom_rd16(dsb + si); si = (u16)(si + 2);
        si = dx;
    } else {
        u16 ax;
        cx = (u16)((count - 1) << 2);
        si = (u16)(si + cx + 8);
        dx = mom_rd16(dsb + si); si = (u16)(si + 2);
        dx = (u16)(dx + di);
        ax = mom_rd16(dsb + si); si = (u16)(si + 2);
        if ((ax >> 8) == 0) return;
        cx = (u16)(ax >> 8);
        di = (u16)(ax & 0xff);
        si = dx;
    }

    bx = di;
    di = (u16)(di * 3);
    bx = (u16)(bx + 0x300);
    do {
        mom_wr16(((unsigned)es << 4) + di, mom_rd16(dsb + si));
        si = (u16)(si + 2); di = (u16)(di + 2);
        mom_wr8(((unsigned)es << 4) + di, mom_rd8(dsb + si));
        si = (u16)(si + 1); di = (u16)(di + 1);
        mom_wr8(((unsigned)es << 4) + bx, 1);
        bx = (u16)(bx + 1);
        cx = (u16)(cx - 1);
    } while (cx != 0);
}

/* 0xbbd3 - replace every 0x15 byte in a near C string with a space. */
void FUNC_0BBD3(u16 str) {
    u16 i = 0;
    while (NRD8((u16)(str + i)) != 0) {
        if (NRD8((u16)(str + i)) == 0x15) NWR8((u16)(str + i), 0x20);
        i++;
    }
}

/* 0xad92 - draw one compressed glyph into a bitmap.
 *   seg is a bitmap descriptor (stride at seg:[2]); y*stride+x is the start.
 *   The font segment is DS:A816: +0 is a 16-byte colour map, +0x48 a base,
 *   +0x4A per-character row counts and +0xAA glyph offset words.
 *   Opcodes: positive n = run of n>>4 pixels of colour map[n&0xf];
 *   0x81..0xff = skip (n&0x7f) pixels; 0x80 = next row (row count from the
 *   per-character entry).  Returns the computed advance. */
u16 FUNC_0AD92(u16 y, u16 x, u16 ch, u16 seg)
{
    u16 stride, di, fseg, glyph, rows;
    u8 c;

    cs_wr16(0x16, y);
    stride = mom_rd16(((unsigned)seg << 4) + 2);
    cs_wr16(0x14, stride);
    if ((ch & 0xff) < 0x20 || (ch & 0xff) >= 0x7e) return cs_rd16(0x16);
    di = (u16)(y * stride + x);
    cs_wr16(0x12, y);
    fseg = NRD16(0xa816);
    ch = (u16)((ch & 0xff) - 0x20);
    rows = mom_rd8(((unsigned)fseg << 4) + (u16)(ch + 0x4a));
    cs_wr16(0x16, (u16)(mom_rd16(((unsigned)fseg << 4) + 0x48) + rows + cs_rd16(0x12)));
    glyph = mom_rd16(((unsigned)fseg << 4) + (u16)(0xaa + 2 * ch));
    cs_wr16(0x18, di);
    for (;;) {
        c = mom_rd8(((unsigned)fseg << 4) + glyph++);
        if (c & 0x80) {
            if (c == 0x80) {
                di = (u16)(cs_rd16(0x18) + stride);
                if (--rows == 0) return cs_rd16(0x16);
                cs_wr16(0x18, di);
            } else {
                di = (u16)(di + (c & 0x7f));
            }
        } else {
            u16 n = (u16)(c >> 4);
            u8 color = mom_rd8(((unsigned)fseg << 4) + (c & 0xf));
            while (n--) mom_wr8(((unsigned)(u16)(seg + 1) << 4) + di++, color);
        }
    }
}

/* 0xaa1c - clamp the fourth argument at 0 and forward five arguments
 * to 0xA5F1. */
void FUNC_0AA1C(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE) {
    u16 si = aC;
    if ((s16)si < 0) si = 0;
    FUNC_0A5F1(a6, a8, aA, si, aE);
}

/* 0xa9a8 - right-aligned text: draw a string at x - (width - 1). */
void FUNC_0A9A8(u16 a6, u16 a8, u16 aA, u16 aC) {
    u16 w = FUNC_0AF46(aA);
    FUNC_0A5D5((u16)(a6 - (w - 1)), a8, aA, aC);
}

/* 0xa9df - centered text: draw a string at x - width/2. */
void FUNC_0A9DF(u16 a6, u16 a8, u16 aA, u16 aC) {
    u16 w = FUNC_0AF46(aA);
    FUNC_0A5D5((u16)(a6 - w / 2), a8, aA, aC);
}

/* 0xaa40 - message from a far C string via 0xA5D5. */
void FUNC_0AA40(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE) {
    FUNC_04EED(0x9490, 0, aA, aC);
    FUNC_0A5D5(a6, a8, 0x9490, aE);
}

/* 0xaa6e - same with the right-aligned drawer 0xA9A8. */
void FUNC_0AA6E(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE) {
    FUNC_04EED(0x9490, 0, aA, aC);
    FUNC_0A9A8(a6, a8, 0x9490, aE);
}

/* 0xaa9c - same with the centered drawer 0xA9DF. */
void FUNC_0AA9C(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE) {
    FUNC_04EED(0x9490, 0, aA, aC);
    FUNC_0A9DF(a6, a8, 0x9490, aE);
}

/* 0xc554 - fade the palette towards black by `percent`:
 *   0        commit the pending palette (0xC4F4)
 *   >= 100   write black for every dirty entry, then clear the dirty table
 *   1..99    scale each dirty DAC entry by (100-percent)/100, waiting for
 *            retrace once per 0x80 writes, then clear the dirty table.
 * The dirty flags and the RGB source live at [DS:0xA7DE]:0x300 / :0. */
void FUNC_0C554(u16 percent) {
    u16 ax = (u16)(0x64 - percent);
    unsigned rgb = (unsigned)mom_rd16(NEAR_ADDR(0xa7de)) << 4;
    unsigned dirty = rgb + 0x300;
    if (percent >= 0x64) {
        u16 i;
        u16 cx = 0;
        for (i = 0; i < 0x100; ++i) {
            if (cx == 0) { FUNC_03FDF(); cx = 0x80; }
            if (mom_rd8(dirty + i) != 0) {
                vga_out(0x3c8, i);
                vga_out(0x3c9, 0);
                vga_out(0x3c9, 0);
                vga_out(0x3c9, 0);
                cx--;
            }
        }
    } else if (ax >= 0x64) {
        FUNC_0C4F4();
        return;
    } else {
        u8 factor = (u8)((ax * 0x100u) / 0x64u);
        u16 si = 0, di = 0x300, cx = 0;
        u16 b;
        for (b = 0; b < 0x100; ++b) {
            if (cx == 0) { FUNC_03FDF(); cx = 0x80; }
            si = (u16)(si + 3);
            if (mom_rd8(dirty + (di - 0x300)) != 0) {
                si = (u16)(si - 3);
                vga_out(0x3c8, b);
                vga_out(0x3c9, (u8)((mom_rd8(rgb + si) * factor) >> 8));
                vga_out(0x3c9, (u8)((mom_rd8(rgb + si + 1) * factor) >> 8));
                vga_out(0x3c9, (u8)((mom_rd8(rgb + si + 2) * factor) >> 8));
                si = (u16)(si + 3);
                cx--;
            }
            di++;
        }
    }
    {
        unsigned es = rgb;
        u16 i;
        for (i = 0; i < 0x80; ++i) mom_wr16(es + 0x300 + 2 * i, 0);
    }
}

/* 0x7e64 - initialize the UI palette/template block:
 *   copy the template name to 0xa7e0, register the two UI objects
 *   (0xa816/0xa818), allocate the palette (0xa7de + dirty table 0xa7d6),
 *   shadow palette (0xa7dc), remap blocks (0xa7da/0xa7d4) and the
 *   0xa7f4/0xa7f0 buffers, then clear the palette and dirty tables. */
void FUNC_07E64(u16 template_id) {
    u16 si;
    (void)FUNC_02F79(0xa7e0, template_id);
    NWR16(0xa816, FUNC_04F26(template_id, 0));
    NWR16(0xa818, FUNC_04F26(template_id, 1));
    NWR16(0xa7f4, FUNC_0486B(0x15c));
    NWR16(0xa7de, FUNC_0486B(0x40));
    NWR16(0xa7d6, (u16)(NRD16(0xa7de) + 0x30));
    NWR16(0xa7dc, FUNC_0486B(0x30));
    NWR16(0xa7da, FUNC_0486B(0x180));
    NWR16(0xa7d4, FUNC_0486B(2));
    NWR16(0xa7f0, FUNC_0486B(0x60));
    FUNC_0BE05();
    for (si = 0; si < 0x300; ++si)
        FUNC_04744(NRD16(0xa7de), si, 0);
    for (si = 0; si < 0x100; ++si)
        FUNC_04744(NRD16(0xa7d6), si, 1);
}

/* 0x7e0a - set up the UI template and input mode:
 *   when `mode` is -1 the default template 0x41ba and input mode 1 are
 *   used, otherwise template aC and the (a8, aA) driver record.  The
 *   random seed is refreshed from the timer at the end. */
void FUNC_07E0A(u16 mode, u16 a8, u16 aA, u16 aC) {
    FUNC_04658();
    FUNC_06437();
    if (mode == 0xffff) {
        FUNC_07E64(0x41ba);
        FUNC_1FD15(2, 2);
        FUNC_1B8B1(1);
    } else {
        FUNC_07E64(aC);
        FUNC_1FD15(a8, aA);
        FUNC_1B8B1(mode);
    }
    FUNC_0CC59();
}

/* 0x11014 - blit a bitmap descriptor at a8: read width/height (words 0/2)
 * from segment aA and run the planar blit setup 0x12f25 with source
 * offset 0x10, source segment aA, width, height and stride 0. */
void FUNC_11014(u16 a6, u16 a8, u16 aA) {
    u16 height = FUNC_04719(aA, 2);
    u16 width = FUNC_04719(aA, 0);
    FUNC_12F25(a6, a8, 0x10, aA, width, height, 0);
}

/* ---- 0xe0da / 0xe2d0: EMS sprite blitters --------------------------- */
/* The source is an EMS-window RLE stream: a descriptor segment holds
 *   +0x00 word   column count (CS:[8])
 *   +0x0a byte   EMS handle (CS:[6])
 *   +0x0b/+0x0c  offset adjustment inside the window
 *   +0x0e ...    per-index record pointer table (+0x12 + 4*index)
 * and each record points at the data inside the EMS window.  CS:[4]
 * tracks the EMS logical page for 0xe2a1.
 *
 * Command stream per column: 0xff ends the column; otherwise
 *   dh = first byte (bit 7: transparent run), dl = second byte,
 *   then a skip byte (rows to skip), a run length and the pixel bytes.
 * Bytes >= 0xe0 in transparent runs are repeat commands; >= 0xe8 in
 * either run are remapped through the [a7da] paragraph blocks.
 */

/* Compute 80*cl the way the original does (5*cl then <<4). */
static u16 sprite_rows_to_bytes(u8 cl) {
    u16 cx = cl;
    u16 al = cl;
    cx = (u16)(cx << 1); cx = (u16)(cx << 1);
    cx = (u16)(cx + al);
    cx = (u16)(cx << 4);
    return cx;
}

void FUNC_0E2D0(u16 x, u16 page);

void FUNC_0E0DA(u16 x, u16 page, u16 desc, u16 index) {
    unsigned db = (unsigned)desc << 4;
    u16 si, di, bx, dx, ax, vseg, ah;
    u16 saved_di;

    cs_wr16(0x08, mom_rd16(db + 0));
    si = 0xa;
    dx = mom_rd8(db + si); si++;
    bx = mom_rd8(db + si); si++;
    ax = mom_rd16(db + si); si += 2;
    si = ax; di = si;
    (void)ems_map_page_shim(0, bx, dx);
    bx = (u16)(bx + 1);
    (void)ems_map_page_shim(1, bx, dx);

    si = (u16)(si + (u16)(index << 2) + 0x12);
    vseg = NRD16(0x40e4);
    {
        unsigned vb = (unsigned)vseg << 4;
        u32 v;
        dx = mom_rd16(vb + si); si = (u16)(si + 2);
        ax = mom_rd16(vb + si); si = (u16)(si + 2);
        dx = (u16)(dx + 1);
        ax = (u16)(ax + (dx == 0 ? 1 : 0));
        v = ((u32)ax << 16) | dx;
        v = (u32)(v << 2);
        ax = (u16)(v >> 16);
        dx = (u16)((v & 0xffff) >> 2);
        {
            u16 sum = (u16)((u8)dx + mom_rd8(vb + 0xb));
            dx = (u16)((dx & 0xff00) | (sum & 0xff));
            ax = (u16)(ax + (sum >> 8));
            dx = (u16)(dx + mom_rd16(vb + 0xc));
        }
        if (dx >= 0x4000) { dx &= 0x3fff; ax = (u16)(ax + 1); }
        cs_wr16(0x04, ax);
    }
    di = mom_rd8(db + 0x11 + di);
    si = dx;
    bx = cs_rd16(0x04);
    dx = mom_rd8(db + 0xa);
    cs_wr16(0x06, dx);
    (void)ems_map_page_shim(0, bx, dx);
    bx = (u16)(bx + 1);
    (void)ems_map_page_shim(1, bx, dx);
    if (di != 0) {
        FUNC_0E2D0(x, page);
        return;
    }

    /* VGA path */
    vga_out(0x3c4, 2);
    {
        u16 es = (u16)((u16)(page * 5) + NRD16(0x41c4));
        di = (u16)(x >> 2);
        bx = (u16)(0x436c + (x & 3));
        ah = NRD8(bx);                    /* plane mask */
        bx = cs_rd16(0x08);
        for (;;) {
            saved_di = di;
            cs_wr16(0x0a, ah);
            if (si >= 0x7c00) si = FUNC_0E2A1(si);
            vga_out(0x3c5, (u8)ah);
            for (;;) {
                u8 al = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
                u16 dh, dl;
                if (al == 0xff) goto column_done;
                dh = al;
                al = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
                dl = al;
                dx = (u16)(((u16)dh << 8) | dl);
                if (dh & 0x80) {
                    /* transparent run */
                    dx &= 0x7fff;
                    for (;;) {
                        u8 cl = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si + 1);
                        u8 n;
                        di = (u16)(di + sprite_rows_to_bytes(cl));
                        n = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
                        si++;
                        dx = (u16)(dx - 2 - n);
                        while (n--) {
                            u8 px = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
                            if (px >= 0xe0) {
                                u16 run = (u16)((px & 0x1f) + 1);
                                u8 fill = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
                                while (run--) {
                                    vga_wr8(es, di, fill);
                                    di = (u16)(di + 0x50);
                                }
                                if (n) n--; /* RLE token consumed extra source byte */
                            } else {
                                vga_wr8(es, di, px);
                                di = (u16)(di + 0x50);
                            }
                        }
                        if ((s16)dx < 1) break;
                    }
                } else {
                    /* opaque run */
                    for (;;) {
                        u8 cl = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si + 1);
                        u8 n;
                        di = (u16)(di + sprite_rows_to_bytes(cl));
                        n = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
                        si++;
                        dx = (u16)(dx - 2 - n);
                        while (n--) {
                            u8 px = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
                            vga_wr8(es, di, px);
                            di = (u16)(di + 0x50);
                        }
                        if ((s16)dx < 1) break;
                    }
                }
            }
        column_done:
            di = saved_di;
            if (--bx == 0) return;
            {
                u16 cl = (u16)(((ah & 0xf0) + 0x10) & 0xff);
                ah = (u16)((ah & 0x0f) << 1);
                if (ah >= 9) { cl = 0; ah = 1; di = (u16)(di + 1); }
                ah |= cl;
            }
        }
    }
}

void FUNC_0E2D0(u16 x, u16 page) {
    u16 es, di, bx, dx, ax, si, cx, saved_di;
    u16 vseg = NRD16(0x40e4);
    unsigned vb = (unsigned)vseg << 4;

    es = (u16)((u16)(page * 5) + NRD16(0x41c4));
    di = (u16)(x >> 2);
    bx = (u16)(0x436c + (x & 3));
    ax = NRD8(bx);
    {
        u8 cl = (u8)((x & 3) << 4);
        u8 ah = (u8)(ax | cl);
        for (;;) {
            saved_di = di;
            if (si >= 0x7c00) si = FUNC_0E2A1(si);
            vga_out(0x3ce, 4);
            vga_out(0x3cf, (u8)(ah >> 4));
            vga_out(0x3c4, 2);
            vga_out(0x3c5, (u8)(ah & 0xf));
            for (;;) {
                u8 al = mom_rd8(vb + si); si++;
                u16 dh, dl;
                if (al == 0xff) goto column_done;
                dh = al;
                al = mom_rd8(vb + si); si++;
                dl = al;
                dx = (u16)(((u16)dh << 8) | dl);
                if (dh & 0x80) {
                    dx &= 0x7fff;
                    for (;;) {
                        u8 cl = mom_rd8(vb + si + 1);
                        u8 n;
                        di = (u16)(di + sprite_rows_to_bytes(cl));
                        n = mom_rd8(vb + si); si++;
                        si++;
                        dx = (u16)(dx - 2 - n);
                        while (n--) {
                            u8 px = mom_rd8(vb + si); si++;
                            if (px >= 0xe0) {
                                u16 run = (u16)((px & 0x1f) + 1);
                                while (run--) {
                                    u8 fill = mom_rd8(vb + si); si++;
                                    if (fill >= 0xe8) {
                                        u16 block = (u16)(((u16)(fill - 0xe8) << 4) + NRD16(0xa7da));
                                        u8 cur = vga_rd8(es, di);
                                        fill = mom_rd8(((unsigned)block << 4) + cur);
                                    }
                                    vga_wr8(es, di, fill);
                                    di = (u16)(di + 0x50);
                                }
                            } else {
                                if (px >= 0xe8) {
                                    u16 block = (u16)(((u16)(px - 0xe8) << 4) + NRD16(0xa7da));
                                    u8 cur = vga_rd8(es, di);
                                    px = mom_rd8(((unsigned)block << 4) + cur);
                                }
                                vga_wr8(es, di, px);
                                di = (u16)(di + 0x50);
                            }
                        }
                        if ((s16)dx < 1) break;
                    }
                } else {
                    for (;;) {
                        u8 cl = mom_rd8(vb + si + 1);
                        u8 n;
                        di = (u16)(di + sprite_rows_to_bytes(cl));
                        n = mom_rd8(vb + si); si++;
                        si++;
                        dx = (u16)(dx - 2 - n);
                        while (n--) {
                            u8 px = mom_rd8(vb + si); si++;
                            if (px >= 0xe8) {
                                u16 block = (u16)(((u16)(px - 0xe8) << 4) + NRD16(0xa7da));
                                u8 cur = vga_rd8(es, di);
                                px = mom_rd8(((unsigned)block << 4) + cur);
                            }
                            vga_wr8(es, di, px);
                            di = (u16)(di + 0x50);
                        }
                        if ((s16)dx < 1) break;
                    }
                }
            }
        column_done:
            di = saved_di;
            if (--bx == 0) return;
            {
                u8 cl = (u8)(((ah & 0xf0) + 0x10));
                ah = (u16)((ah & 0xf) << 1);
                if (ah >= 9) { cl = 0; ah = 1; di = (u16)(di + 1); }
                ah = (u16)(ah | cl);
            }
        }
    }
}

/* 0xe7ac - sprite blit from a RAM segment (no EMS, no colour remap).
 *   a6 = x, a8 = page/row index, aA = column count, aC = source offset,
 *   aE = source segment.  Same RLE command stream as 0xe0da. */
void FUNC_0E7AC(u16 x, u16 page, u16 columns, u16 src, u16 src_seg) {
    u16 es, di, bx, dx, ah, si, saved_di;
    unsigned ss = (unsigned)src_seg << 4;
    unsigned guard = 0;

    vga_out(0x3c4, 2);
    es = (u16)((u16)(page * 5) + NRD16(0x41c4));
    di = (u16)(x >> 2);
    si = (u16)(0x4372 + (x & 3));
    ah = NRD8(si);
    si = src;
    bx = columns;
#ifdef MOM_USE_SDL2
    if (columns == 0 || columns > 400) return;
#endif
    for (;;) {
        saved_di = di;
        vga_out(0x3c5, (u8)ah);
        for (;;) {
            u8 al;
#ifdef MOM_USE_SDL2
            if (++guard > 200000u) return;
#endif
            al = mom_rd8(ss + si); si++;
            u16 dh, dl;
            if (al == 0xff) goto column_done;
            dh = al;
            al = mom_rd8(ss + si); si++;
            dl = al;
            dx = (u16)(((u16)dh << 8) | dl);
            if (dh & 0x80) {
                dx &= 0x7fff;
                for (;;) {
                    u8 n;
                    u8 skip = mom_rd8(ss + si + 1);
#ifdef MOM_USE_SDL2
                    if (++guard > 200000u) return;
#endif
                    di = (u16)(di + sprite_rows_to_bytes(skip));
                    n = mom_rd8(ss + si); si++;
                    si++;
                    dx = (u16)(dx - 2 - n);
                    while (n--) {
                        u8 px = mom_rd8(ss + si); si++;
                        if (px >= 0xe0) {
                            u16 run = (u16)((px & 0x1f) + 1);
                            u8 fill = mom_rd8(ss + si); si++;
                            while (run--) {
                                vga_wr8(es, di, fill);
                                di = (u16)(di + 0x50);
                            }
                            if (n) n--; /* RLE token consumed extra source byte */
                        } else {
                            vga_wr8(es, di, px);
                            di = (u16)(di + 0x50);
                        }
                    }
                    if ((s16)dx < 1) goto column_done;
                }
            } else {
                for (;;) {
                    u8 n;
                    u8 skip = mom_rd8(ss + si + 1);
#ifdef MOM_USE_SDL2
                    if (++guard > 200000u) return;
#endif
                    di = (u16)(di + sprite_rows_to_bytes(skip));
                    n = mom_rd8(ss + si); si++;
                    si++;
                    dx = (u16)(dx - 2 - n);
                    while (n--) {
                        u8 px = mom_rd8(ss + si); si++;
                        vga_wr8(es, di, px);
                        di = (u16)(di + 0x50);
                    }
                    if ((s16)dx < 1) goto column_done;
                }
            }
        }
    column_done:
        di = saved_di;
        if (--bx == 0) break;
        ah = (u16)(ah << 1);
        if (ah >= 9) { ah = 1; di = (u16)(di + 1); }
    }
}

/* 0xea9e - EMS sprite blit, four-page variant of 0xe0da.
 *   Same descriptor layout; EMS pages are mapped through 0x63fc and the
 *   window state lives in CS:[0x2f8]/[0x2fa]/[0x2fc].  The window offset
 *   wraps at 0xc000 (three extra logical pages).
 */
void FUNC_0EC88(u16 x, u16 page, u16 si);

void FUNC_0EA9E(u16 x, u16 page, u16 desc, u16 index) {
    unsigned db = (unsigned)desc << 4;
    u16 si, di, bx, dx, ax, vseg, ah;
    u16 saved_di;
    u16 handle;

    cs_wr16(0x2fc, mom_rd16(db + 0));
    si = 0xa;
    dx = mom_rd8(db + si); si++;
    bx = mom_rd8(db + si); si++;
    ax = mom_rd16(db + si); si += 2;
    si = ax; di = si;
    FUNC_063FC(bx, dx);

    si = (u16)(si + (u16)(index << 2) + 0x12);
    vseg = NRD16(0x40e4);
    {
        unsigned vb = (unsigned)vseg << 4;
        u32 v;
        dx = mom_rd16(vb + si); si = (u16)(si + 2);
        ax = mom_rd16(vb + si); si = (u16)(si + 2);
        dx = (u16)(dx + 1);
        ax = (u16)(ax + (dx == 0 ? 1 : 0));
        v = ((u32)ax << 16) | dx;
        v = (u32)(v << 2);
        ax = (u16)(v >> 16);
        dx = (u16)((v & 0xffff) >> 2);
        {
            u16 sum = (u16)((u8)dx + mom_rd8(vb + 0xb));
            dx = (u16)((dx & 0xff00) | (sum & 0xff));
            ax = (u16)(ax + (sum >> 8));
            dx = (u16)(dx + mom_rd16(vb + 0xc));
        }
        if (dx >= 0xc000) { dx = (u16)(dx - 0xc000); ax = (u16)(ax + 3); }
        cs_wr16(0x2f8, ax);
    }
    di = mom_rd8(db + 0x11 + di);
    si = dx;
    bx = cs_rd16(0x2f8);
    handle = mom_rd8(db + 0xa);
    cs_wr16(0x2fa, handle);
    (void)ems_map_page_shim(0, bx, handle);
    bx = (u16)(bx + 1);
    (void)ems_map_page_shim(1, bx, handle);
    if (di != 0) {
        FUNC_0EC88(x, page, si);
        return;
    }

    vga_out(0x3c4, 2);
    {
        u16 es = (u16)((u16)(page * 5) + NRD16(0x41c4));
        di = (u16)(x >> 2);
        bx = (u16)(0x4372 + (x & 3));
        ah = NRD8(bx);
        bx = cs_rd16(0x2fc);
        for (;;) {
            saved_di = di;
            if (si >= 0xc000) si = FUNC_0EC61(si);
            vga_out(0x3c5, (u8)ah);
            for (;;) {
                u8 al = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
                u16 dh, dl;
                if (al == 0xff) goto column_done;
                dh = al;
                al = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
                dl = al;
                dx = (u16)(((u16)dh << 8) | dl);
                if (dh & 0x80) {
                    dx &= 0x7fff;
                    for (;;) {
                        u8 skip = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si + 1);
                        u8 n;
                        di = (u16)(di + sprite_rows_to_bytes(skip));
                        n = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
                        si++;
                        dx = (u16)(dx - 2 - n);
                        while (n--) {
                            u8 px = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
                            if (px >= 0xe0) {
                                u16 run = (u16)((px & 0x1f) + 1);
                                u8 fill = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
                                while (run--) {
                                    vga_wr8(es, di, fill);
                                    di = (u16)(di + 0x50);
                                }
                                if (n) n--; /* RLE token consumed extra source byte */
                            } else {
                                vga_wr8(es, di, px);
                                di = (u16)(di + 0x50);
                            }
                        }
                        if ((s16)dx < 1) break;
                    }
                } else {
                    for (;;) {
                        u8 skip = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si + 1);
                        u8 n;
                        di = (u16)(di + sprite_rows_to_bytes(skip));
                        n = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
                        si++;
                        dx = (u16)(dx - 2 - n);
                        while (n--) {
                            u8 px = mom_rd8(((unsigned)NRD16(0x40e4) << 4) + si); si++;
                            vga_wr8(es, di, px);
                            di = (u16)(di + 0x50);
                        }
                        if ((s16)dx < 1) break;
                    }
                }
            }
        column_done:
            di = saved_di;
            if (--bx == 0) return;
            ah = (u16)(ah << 1);
            if (ah >= 9) { ah = 1; di = (u16)(di + 1); }
        }
    }
}

/* 0xec88 - sprite blit continuation for 0xea9e (remap variant).
 *   x = a6, page = a8; CS:[0x2fc] columns, CS:[0x2fa] EMS handle and
 *   CS:[0x2f8] window page are set by the caller.
 */
void FUNC_0EC88(u16 x, u16 page, u16 si) {
    u16 es, di, bx, dx, saved_di;
    u16 vseg = NRD16(0x40e4);
    unsigned vb = (unsigned)vseg << 4;
    u16 ah;

    es = (u16)((u16)(page * 5) + NRD16(0x41c4));
    di = (u16)(x >> 2);
    bx = (u16)(0x4372 + (x & 3));
    ah = NRD8(bx);
    {
        u8 cl = (u8)((x & 3) << 4);
        ah = (u16)(ah | cl);
    }
    bx = cs_rd16(0x2fc);              /* column count from the caller */
    for (;;) {
        saved_di = di;
        if (si >= 0xc000) si = FUNC_0EC61(si);
        vga_out(0x3ce, 4);
        vga_out(0x3cf, (u8)(ah >> 4));
        vga_out(0x3c4, 2);
        vga_out(0x3c5, (u8)(ah & 0xf));
        for (;;) {
            u8 al = mom_rd8(vb + si); si++;
            u16 dh, dl;
            if (al == 0xff) goto column_done;
            dh = al;
            al = mom_rd8(vb + si); si++;
            dl = al;
            dx = (u16)(((u16)dh << 8) | dl);
            if (dh & 0x80) {
                dx &= 0x7fff;
                for (;;) {
                    u8 skip = mom_rd8(vb + si + 1);
                    u8 n;
                    di = (u16)(di + sprite_rows_to_bytes(skip));
                    n = mom_rd8(vb + si); si++;
                    si++;
                    dx = (u16)(dx - 2 - n);
                    while (n--) {
                        u8 px = mom_rd8(vb + si); si++;
                        if (px >= 0xe0) {
                            u16 run = (u16)((px & 0x1f) + 1);
                            while (run--) {
                                u8 fill = mom_rd8(vb + si); si++;
                                if (fill >= 0xe8) {
                                    u16 block = (u16)(((u16)(fill - 0xe8) << 4) + NRD16(0xa7da));
                                    u8 cur = vga_rd8(es, di);
                                    fill = mom_rd8(((unsigned)block << 4) + cur);
                                }
                                vga_wr8(es, di, fill);
                                di = (u16)(di + 0x50);
                            }
                        } else {
                            if (px >= 0xe8) {
                                u16 block = (u16)(((u16)(px - 0xe8) << 4) + NRD16(0xa7da));
                                u8 cur = vga_rd8(es, di);
                                px = mom_rd8(((unsigned)block << 4) + cur);
                            }
                            vga_wr8(es, di, px);
                            di = (u16)(di + 0x50);
                        }
                    }
                    if ((s16)dx < 1) goto column_done;
                }
            } else {
                for (;;) {
                    u8 skip = mom_rd8(vb + si + 1);
                    u8 n;
                    di = (u16)(di + sprite_rows_to_bytes(skip));
                    n = mom_rd8(vb + si); si++;
                    si++;
                    dx = (u16)(dx - 2 - n);
                    while (n--) {
                        u8 px = mom_rd8(vb + si); si++;
                        if (px >= 0xe8) {
                            u16 block = (u16)(((u16)(px - 0xe8) << 4) + NRD16(0xa7da));
                            u8 cur = vga_rd8(es, di);
                            px = mom_rd8(((unsigned)block << 4) + cur);
                        }
                        vga_wr8(es, di, px);
                        di = (u16)(di + 0x50);
                    }
                    if ((s16)dx < 1) goto column_done;
                }
            }
        }
    column_done:
        di = saved_di;
        if (--bx == 0) return;
        {
            u8 cl = (u8)(((ah & 0xf0) + 0x10));
            ah = (u16)((ah & 0xf) << 1);
            if (ah >= 9) { cl = 0; ah = 1; di = (u16)(di + 1); }
            ah = (u16)(ah | cl);
        }
    }
}

/* 0xe8ac - sprite blit from a RAM segment with colour remap.
 *   a6 = x, a8 = page/row index, aA = column count, aC = source offset,
 *   aE = source segment.  Same command stream as 0xe7ac; bytes >= 0xe8
 *   are translated through the [a7da] paragraph blocks using the current
 *   destination pixel, and both GC read map and sequencer map mask are
 *   programmed per column.
 */
void FUNC_0E8AC(u16 x, u16 page, u16 columns, u16 src, u16 src_seg) {
    u16 es, di, bx, dx, ah, si, saved_di;
    unsigned ss = (unsigned)src_seg << 4;

    es = (u16)((u16)(page * 5) + NRD16(0x41c4));
    di = (u16)(x >> 2);
    si = (u16)(0x4372 + (x & 3));
    ah = NRD8(si);
    {
        u8 bl = (u8)((x & 3) << 4);
        ah = (u16)(ah | bl);
    }
    si = src;
    bx = columns;
    for (;;) {
        saved_di = di;
        vga_out(0x3ce, 4);
        vga_out(0x3cf, (u8)(ah >> 4));
        vga_out(0x3c4, 2);
        vga_out(0x3c5, (u8)(ah & 0xf));
        for (;;) {
            u8 al = mom_rd8(ss + si); si++;
            u16 dh, dl;
            if (al == 0xff) goto column_done;
            dh = al;
            al = mom_rd8(ss + si); si++;
            dl = al;
            dx = (u16)(((u16)dh << 8) | dl);
            if (dh & 0x80) {
                dx &= 0x7fff;
                for (;;) {
                    u8 skip = mom_rd8(ss + si + 1);
                    u8 n;
                    di = (u16)(di + sprite_rows_to_bytes(skip));
                    n = mom_rd8(ss + si); si++;
                    si++;
                    dx = (u16)(dx - 2 - n);
                    while (n--) {
                        u8 px = mom_rd8(ss + si); si++;
                        if (px >= 0xe0) {
                            u16 run = (u16)((px & 0x1f) + 1);
                            u8 fill = mom_rd8(ss + si); si++;
                            if (fill >= 0xe8) {
                                u16 block = (u16)(((u16)(fill - 0xe8) << 4) + NRD16(0xa7da));
                                u8 cur = vga_rd8(es, di);
                                fill = mom_rd8(((unsigned)block << 4) + cur);
                            }
                            while (run--) {
                                vga_wr8(es, di, fill);
                                di = (u16)(di + 0x50);
                            }
                            if (n) n--; /* RLE token consumed extra source byte */
                        } else {
                            if (px >= 0xe8) {
                                u16 block = (u16)(((u16)(px - 0xe8) << 4) + NRD16(0xa7da));
                                u8 cur = vga_rd8(es, di);
                                px = mom_rd8(((unsigned)block << 4) + cur);
                            }
                            vga_wr8(es, di, px);
                            di = (u16)(di + 0x50);
                        }
                    }
                    if ((s16)dx < 1) goto column_done;
                }
            } else {
                for (;;) {
                    u8 skip = mom_rd8(ss + si + 1);
                    u8 n;
                    di = (u16)(di + sprite_rows_to_bytes(skip));
                    n = mom_rd8(ss + si); si++;
                    si++;
                    dx = (u16)(dx - 2 - n);
                    while (n--) {
                        u8 px = mom_rd8(ss + si); si++;
                        if (px >= 0xe8) {
                            u16 block = (u16)(((u16)(px - 0xe8) << 4) + NRD16(0xa7da));
                            u8 cur = vga_rd8(es, di);
                            px = mom_rd8(((unsigned)block << 4) + cur);
                        }
                        vga_wr8(es, di, px);
                        di = (u16)(di + 0x50);
                    }
                    if ((s16)dx < 1) goto column_done;
                }
            }
        }
    column_done:
        di = saved_di;
        if (--bx == 0) break;
        {
            u16 cl = (u16)(((ah & 0xf0) + 0x10) & 0xff);
            ah = (u16)((ah & 0x0f) << 1);
            if (ah >= 9) { cl = 0; ah = 1; di = (u16)(di + 1); }
            ah |= cl;
        }
    }
}

/* 0xa7ff - draw a string with justified spacing.
 *   a6 = left margin/cursor x, a8 = cursor y, aA = string, aC = dispatch
 *   flag (control chars 1..4), aE = line width (0 = no justification),
 *   a10 = font segment for the glyph blitter 0xad92.
 *   When a width is given the text width (0xaf46) is subtracted and the
 *   leftover is distributed evenly over the spaces (remainder one pixel at
 *   a time).  Control bytes 0xd/0x14 advance a line, 0x15 sets an absolute
 *   x, 0x1d returns; the cursor lives in DS:0xa814/0xa812. */
u16 FUNC_0A7FF(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10) {
    u16 si = aA, i = 0, ch, spaces = 0, extra = 0, rem = 0, emitted = 0;
    u16 width = aE, j, ax;

    NWR16(0xa814, a6);
    NWR16(0xa812, a8);
    if (width != 0) {
        j = 0;
        for (;;) {
            u8 c = NRD8((u16)(si + j));
            if (c == 0 || c == 0xd || c == 0x14 || c == 0x19 ||
                c == 0x15 || c == 0x1d) break;
            if (c == ' ') spaces++;
            j++;
        }
        if (spaces == 0) {
            width = 0;
        } else {
            ax = FUNC_0AF46(si);
            width = (u16)(width - ax);
            if ((s16)width <= 0) {
                width = 0;
            } else {
                rem = (u16)((s16)width % (s16)spaces);
                extra = (u16)((s16)width / (s16)spaces);
            }
        }
    }
    for (;;) {
        ch = (u16)(s16)(s8)NRD8((u16)(si + i));
        if (ch == 0) return NRD16(0xa814);
        switch (ch) {
        case 1:  if (aC != 0) FUNC_09D1C(); break;
        case 2:  if (aC != 0) FUNC_09D2A(); break;
        case 3:  if (aC != 0) FUNC_09D51(); break;
        case 4:  if (aC != 0) FUNC_09D2A(); break;
        case 0xd: case 0x14:
            NWR16(0xa812, (u16)(NRD16(0xa812) +
                               FUNC_04705(NRD16(0xa816), 0x44)));
            NWR16(0xa814, a6);
            break;
        case 0x15:
            NWR16(0xa814, (u16)(a6 + NRD8((u16)(si + i + 1))));
            i++;
            break;
        case 0x1d:
            return NRD16(0xa814);
        default:
            NWR16(0xa814, FUNC_0AD92(NRD16(0xa814), NRD16(0xa812), ch, a10));
            if (width != 0 && ch == 0x20) {
                NWR16(0xa814, (u16)(NRD16(0xa814) + extra));
                if ((s16)emitted < (s16)rem)
                    NWR16(0xa814, (u16)(NRD16(0xa814) + 1));
                emitted++;
            }
            break;
        }
        i++;
    }
}

/* 0xc638 - brightness fade of the palette at [A7DE]:
 *   percent >= 100: rewrite every dirty DAC entry with the current
 *   CS:[8]/[0xc]/[0xa] base values;
 *   percent == 0: just commit the palette (0xc4f4);
 *   otherwise scale the RGB table by percent/100 into the DAC, adding the
 *   per-component base deltas (r_delta/g_delta/b_delta scaled the same
 *   way), then clear the dirty table.
 *   DAC writes are retrace-gated every 0x80 entries. */
void FUNC_0C638(u16 percent, u16 r_delta, u16 g_delta, u16 b_delta) {
    unsigned base = (unsigned)NRD16(0xa7de) << 4;
    u16 ax = (u16)(0x64 - percent);
    u16 bx, di, cx, si = 0;

    if (percent >= 0x64) {
        bx = 0; di = 0x300; cx = 0; si = 0;
        do {
            if (cx == 0) {
                while ((vga_in(0x3da) & 8) != 0) ;
                while ((vga_in(0x3da) & 8) == 0) ;
                cx = 0x80;
            }
            si = (u16)(si + 3);
            if (mom_rd8(base + di) != 0) {
                si = (u16)(si - 3);
                vga_out(0x3c8, (u8)bx);
                vga_out(0x3c9, cs_rd8(8));
                vga_out(0x3c9, cs_rd8(0xc));
                vga_out(0x3c9, cs_rd8(0xa));
                si = (u16)(si + 3);
                cx--;
            }
            di++;
            bx++;
        } while ((bx & 0xff00) == 0);
    } else if (ax >= 0x64) {
        FUNC_0C4F4();
        return;
    } else {
        u16 factor = (u16)(((u32)ax * 0x100) / 0x64);
        u8 bl = (u8)(((u32)percent * 0x100) / 0x64);
        cs_wr16(0x2a, factor);
        cs_wr8(8,  (u8)(((u16)r_delta * bl) >> 8));
        cs_wr8(0xc,(u8)(((u16)g_delta * bl) >> 8));
        cs_wr8(0xa,(u8)(((u16)b_delta * bl) >> 8));
        si = 3;
        bx = factor;
        {
            u8 bh = 1;
            di = 0x303;
            cx = 0;
            do {
                if (cx == 0) {
                    while ((vga_in(0x3da) & 8) != 0) ;
                    while ((vga_in(0x3da) & 8) == 0) ;
                    cx = 0x80;
                }
                si = (u16)(si + 3);
                if (mom_rd8(base + di) != 0) {
                    int k;
                    si = (u16)(si - 3);
                    vga_out(0x3c8, bh);
                    for (k = 0; k < 3; ++k) {
                        u8 v = mom_rd8(base + si);
                        u8 hb = (u8)(((u16)v * bl) >> 8);
                        u8 add = (k == 0) ? cs_rd8(8) : (k == 1) ? cs_rd8(0xc) : cs_rd8(0xa);
                        si++;
                        vga_out(0x3c9, (u8)(hb + add));
                    }
                    cx--;
                }
                di++;
                bh++;
            } while (bh != 0);
        }
    }
    {
        u16 i;
        for (i = 0; i < 0x80; ++i)
            mom_wr16(base + 0x300 + 2 * i, 0);
    }
}
