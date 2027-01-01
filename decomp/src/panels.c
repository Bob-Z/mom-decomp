/* Panel / keyboard navigation (MAGIC.EXE 0x1669B).
 *
 * Given a key press, find the panel whose one-character title matches and
 * return its index through the out-pointer.  Panel records are 0x26 bytes,
 * addressed through the far pointer at DS:0xA8A2 (offset) / DS:0xA8A4
 * (segment); the panel count is DS:0xA898.  Record fields used here:
 *   +0 left, +2 top, +4 right, +6 bottom, +8 type word,
 *   +0x16 text pointer, +0x18 animation counter, +0x1A animation length,
 *   +0x24 title character.
 *
 * Key handling: the key from 0x142CD is uppercased ('a'..'z' -> 'A'..'Z'),
 * then, while scanning, panels of type 8 (titled/animated) advance the key by
 * 0xA1 and back by 0x5F to find the title letter.
 */
#include "mom.h"

#define PANEL_STRIDE 0x26u
#define SCR_TEXT 0xbd20u      /* [bp-0x28] text scratch buffer */

static unsigned panel_addr(u16 i) {
    return ((unsigned)NRD16(0xa8a4) << 4) +
           (u16)(NRD16(0xa8a2) + (u16)(i * PANEL_STRIDE));
}
static u16 panel_rd16(u16 i, unsigned off) { return mom_rd16(panel_addr(i) + off); }
static u8  panel_rd8(u16 i, unsigned off)  { return mom_rd8(panel_addr(i) + off); }
static void panel_wr16(u16 i, unsigned off, u16 v) { mom_wr16(panel_addr(i) + off, v); }
static void panel_wr8(u16 i, unsigned off, u8 v)   { mom_wr8(panel_addr(i) + off, v); }

/* The scan shared by both passes (0x16739 and 0x167c1 bodies).
 * Returns the panel index found, or the panel count when none matched. */
static u16 panel_scan(u16 si, u8 *key) {
    for (;;) {
        u8 title = panel_rd8(si, 0x24);
        if (title == *key && panel_rd16(si, 8) != 8) return si;
        if (si == NRD16(0xa898)) return si;
        if (panel_rd16(si, 8) == 8) {
            *key = (u8)(*key + 0xa1);
            if (panel_rd8(si, 0x24) == *key) {
                *key = (u8)(*key + 0x5f);
                return si;
            }
            *key = (u8)(*key + 0x5f);
        }
        si++;
    }
}

/* ------------------------------------------------------------------ */
/* 0x1669B - map a key press to a panel.                                */
/*   `out` receives the panel index.  Returns the effective key.       */
/* ------------------------------------------------------------------ */
u16 FUNC_1669B(u16 out) {
    u8 key = (u8)FUNC_142CD();
    u8 orig_key = key;
    u16 si;
    u16 sel;                  /* [bp-6] */
    u16 tmp;                  /* [bp-2] */
    u16 i;

    if ((s16)NRD16(0x4d1e) >= (s16)NRD16(0xa898)) NWR16(0x4d1e, 0);
    si = (u16)(NRD16(0x4d1e) + 1);
    if ((s8)key > 0x60 && (s8)key < 0x7b) key = (u8)(key + 0xe0);

    /* 0x166dd: a panel is already in "typing" mode */
    if (NRD16(0x4d6c) != 0) {
        si = NRD16(0x4d6c);
        key = (u8)(key + 0xa1);
        if (panel_rd8(si, 0x24) == key) {
            key = (u8)(key + 0x5f);
        } else {
            key = (u8)(key + 0x5f);
            si = NRD16(0xa898);
        }
    } else {
        si = NRD16(0xa898);
    }

    /* 0x16722: search forward, then from the start */
    if (si == NRD16(0xa898)) {
        NWR16(0x4d6c, 0);
        si = panel_scan((u16)(NRD16(0x4d1e) + 1), &key);
        if (si == NRD16(0xa898)) si = panel_scan(1, &key);
    }

    /* 0x1683b */
    NWR16(0x4d1e, si);
    sel = 1;
    if ((s16)si >= (s16)NRD16(0xa898)) goto tail;

    NWR16(out, si);
    if ((s16)panel_rd16(si, 0) < 0x140 && (s16)panel_rd16(si, 2) < 0xc8) {
        u16 cx, cy;
        FUNC_1426E();
        cx = (u16)(panel_rd16(si, 0) +
                   (u16)(((s16)panel_rd16(si, 4) - (s16)panel_rd16(si, 0)) / 2));
        cy = (u16)(panel_rd16(si, 2) +
                   (u16)(((s16)panel_rd16(si, 6) - (s16)panel_rd16(si, 2)) / 2));
        NWR16(0xa892, cx);
        NWR16(0xa890, cy);
        if ((s16)cx < 0x140 && (s16)cy < 0xc8) {
            FUNC_13F82(cx, cy);
            NWR16(0xa894, FUNC_13FE7());
            NWR16(0xa892, (u16)(cx - NRD16(0xa894)));
            NWR16(0xa890, (u16)(cy - NRD16(0xa894)));
            FUNC_14542(NRD16(0xa892), NRD16(0xa890));
            FUNC_148CB();
            FUNC_14648(NRD16(0xa892), NRD16(0xa890));
            FUNC_14A74(NRD16(0xa892), NRD16(0xa890));
        }
        FUNC_14286();
    }

    /* 0x16975: animated title */
    if (panel_rd16(si, 8) == 8) {
        (void)FUNC_02F79(SCR_TEXT, panel_rd16(si, 0x16));
        panel_wr16(si, 0x18, (u16)(panel_rd16(si, 0x18) + 1));
        if ((s16)panel_rd16(si, 0x18) >= (s16)panel_rd16(si, 0x1a)) {
            panel_wr16(si, 0x18, 0);
            panel_wr8(si, 0x24, (u8)NRD8(SCR_TEXT));
            NWR16(0x4d6c, 0);
        } else {
            panel_wr8(si, 0x24,
                      (u8)NRD8((u16)(SCR_TEXT + panel_rd16(si, 0x18))));
            NWR16(0x4d6c, si);
            NWR16(out, 0);
            key = 0;
        }
        sel = 0;
    }

tail:
    /* 0x16a4c: hotkey tail.  The eight-entry table at CS:0x1DA7 and its
     * jump table are patched at run time, so the file bytes are not the
     * live values.  The table is read from emulated memory; each hidden
     * entry calls the same helper at 0x13D1 with a literal.  That helper
     * is unresolved - the literal is kept as the result. */
    tmp = NRD16(out);
    {
        static const u16 hotkey_arg[8] = {
            0x4c, 0x52, 0x55, 0x44, 0x57, 0x58, 0x59, 0x5a
        };
        s16 k = (s16)(s8)key;
        u16 idx;
        for (idx = 0; idx < 8; ++idx) {
            if ((s16)mom_rd16((u16)(0x1da7 + idx * 2)) == k) {
                tmp = hotkey_arg[idx];
                break;
            }
        }
    }
    NWR16(out, tmp);

    /* 0x16aaa: reset every animated panel's title */
    if (sel != 0) {
        for (i = 0; i < NRD16(0xa898); ++i) {
            if (panel_rd16(i, 8) != 8) continue;
            (void)FUNC_02F79(SCR_TEXT, panel_rd16(i, 0x16));
            panel_wr16(i, 0x18, 0);
            panel_wr8(i, 0x24, (u8)NRD8(SCR_TEXT));
        }
    }

    /* 0x16b1e: keep the key only when it matches the selected panel */
    if (panel_rd8(NRD16(out), 0x24) != key) key = orig_key;
    return (u16)(s16)(s8)key;
}

/* ------------------------------------------------------------------ */
/* 0x17913 - move the mouse cursor to the center of a panel and         */
/*   refresh the saved-under area.  Does nothing while DS:0x4D20 is     */
/*   set or when the center is off-screen.                              */
/* ------------------------------------------------------------------ */
void FUNC_17913(u16 index) {
    u16 cx, cy;
    if (NRD16(0x4d20) != 0) return;
    cx = (u16)(panel_rd16(index, 0) +
               (u16)(((s16)panel_rd16(index, 4) - (s16)panel_rd16(index, 0)) / 2));
    cy = (u16)(panel_rd16(index, 2) +
               (u16)(((s16)panel_rd16(index, 6) - (s16)panel_rd16(index, 2)) / 2));
    if ((s16)cy < 0 || (s16)cy >= 0xc8) return;
    if ((s16)cx < 0 || (s16)cx >= 0x140) return;
    NWR16(0xa892, cx);
    NWR16(0xa890, cy);
    FUNC_13F82(cx, cy);
    NWR16(0xa894, FUNC_13FE7());
    NWR16(0xa892, (u16)(cx - NRD16(0xa894)));
    NWR16(0xa890, (u16)(cy - NRD16(0xa894)));
    FUNC_14542(NRD16(0xa892), NRD16(0xa890));
    FUNC_148CB();
    FUNC_14648(NRD16(0xa892), NRD16(0xa890));
    FUNC_14A74(NRD16(0xa892), NRD16(0xa890));
}

/* ------------------------------------------------------------------ */
/* 0x17AFB - resolve the panel under the mouse.                         */
/*   Runs the hit test and then, depending on the panel type:           */
/*     type 9:  *(+0x1a) = (+0x18) and the +0x16 value is returned      */
/*     type a:  returns 0 when +0x12 is clear                            */
/*     type c:  stores (mouse - origin) / size into *(+0x1c)/(+0x1e),    */
/*              skipped while another type-c panel is active            */
/*   Otherwise returns the panel index.                                */
/* ------------------------------------------------------------------ */
u16 FUNC_17AFB(void) {
    u16 mx = FUNC_1452C();
    u16 my = FUNC_14537();
    u16 si;

    FUNC_13F82(mx, my);
    NWR16(0xa894, FUNC_13FE7());
    si = FUNC_17A2B();
    if (panel_rd16(si, 8) == 9) {
        mom_wr16(panel_rd16(si, 0x1a), panel_rd16(si, 0x18));
        return panel_rd16(si, 0x16);
    }
    if (panel_rd16(si, 8) == 0xa && panel_rd16(si, 0x12) == 0) return 0;
    if (panel_rd16(si, 8) == 0xc) {
        if (NRD16(0x4d22) != 0xffff &&
            panel_rd16(NRD16(0x4d22), 8) == 0xc)
            return si;
        mom_wr16(panel_rd16(si, 0x1c),
                 (u16)((s16)(u16)(mx - panel_rd16(si, 0)) /
                       (s16)panel_rd16(si, 0x18)));
        mom_wr16(panel_rd16(si, 0x1e),
                 (u16)((s16)(u16)(my - panel_rd16(si, 2)) /
                       (s16)panel_rd16(si, 0x1a)));
    }
    return si;
}

/* 0x1907c - decrement field +6 of the 0x26-byte record at A8A2:index*0x26. */
void FUNC_1907C(u16 index) {
    u16 es = NRD16(0xa8a2);
    u16 bx = (u16)(index * 0x26);
    mom_wr16(((unsigned)es << 4) + bx + 6,
             (u16)(mom_rd16(((unsigned)es << 4) + bx + 6) - 1));
}

/* 0x1b9e3 - clear field +0x12 of the record when its type field +8 is 0xa. */
void FUNC_1B9E3(u16 index) {
    u16 es = NRD16(0xa8a2);
    u16 bx = (u16)(index * 0x26);
    if (mom_rd16(((unsigned)es << 4) + bx + 8) == 0xa)
        mom_wr16(((unsigned)es << 4) + bx + 0x12, 0);
}

/* 0x1ba12 - set field +0x12 of the record when its type field +8 is 0xa. */
void FUNC_1BA12(u16 index) {
    u16 es = NRD16(0xa8a2);
    u16 bx = (u16)(index * 0x26);
    if (mom_rd16(((unsigned)es << 4) + bx + 8) == 0xa)
        mom_wr16(((unsigned)es << 4) + bx + 0x12, 1);
}

/* ------------------------------------------------------------------ */
/* 0x198fa / 0x1994e / 0x199a2 - register a panel record of type 1/2/3. */
/*   0x19731 fills the geometry/title fields from six arguments, then   */
/*   the record's type byte +8 is stamped and extra fields stored:     */
/*     +0x1a = ae    (all three)                                        */
/*     +0x18 = a10   (type 3 only)                                      */
/*   DS:A898 is the record count; the new index is returned.           */
/* ------------------------------------------------------------------ */
static unsigned panel_new_base(u16 idx) {
    return ((unsigned)NRD16(0xa8a4) << 4) + NRD16(0xa8a2) + (u16)(idx * 0x26);
}

static u16 panel_register(u16 type, u16 a6, u16 a8, u16 aa, u16 ac,
                          u16 ae, u16 a10, u16 a12, u16 a14)
{
    u16 idx;
    if (type == 3)
        FUNC_19731(a6, a8, aa, ac, a12, a14);
    else
        FUNC_19731(a6, a8, aa, ac, a10, a12);
    idx = NRD16(0xa898);
    mom_wr16(panel_new_base(idx) + 8, type);
    mom_wr16(panel_new_base(idx) + 0x1a, ae);
    if (type == 3) mom_wr16(panel_new_base(idx) + 0x18, a10);
    NWR16(0xa898, (u16)(idx + 1));
    return idx;
}

u16 FUNC_198FA(u16 a6, u16 a8, u16 aa, u16 ac, u16 ae, u16 a10, u16 a12) {
    return panel_register(1, a6, a8, aa, ac, ae, a10, a12, 0);
}

u16 FUNC_1994E(u16 a6, u16 a8, u16 aa, u16 ac, u16 ae, u16 a10, u16 a12) {
    return panel_register(2, a6, a8, aa, ac, ae, a10, a12, 0);
}

u16 FUNC_199A2(u16 a6, u16 a8, u16 aa, u16 ac, u16 ae, u16 a10, u16 a12, u16 a14) {
    return panel_register(3, a6, a8, aa, ac, ae, a10, a12, a14);
}

/* 0x1e27d - redraw the current page (short fixed delay).  When the
 * indirect input handler DS:4D1C is active the BIOS memory counter is
 * cached, the video page is captured, the handler runs, the palette is
 * committed, the mouse/panel frame is refreshed and a 1-tick wait is
 * done; otherwise only the palette commit and frame refresh happen. */
void FUNC_1E27D(void) {
    if (NRD16(0x4d1c) != 0) {
        FUNC_03F22();
        (void)FUNC_0E4CC();
        FUNC_1E26D();
        FUNC_0C4F4();
        FUNC_1E303();
        FUNC_03F48(1);
    } else {
        FUNC_0C4F4();
        FUNC_1E303();
    }
}

/* 0x1e2b7 - same redraw as 0x1E27D but the delay comes from DS:4D2C. */
void FUNC_1E2B7(void) {
    if (NRD16(0x4d1c) != 0) {
        FUNC_03F22();
        (void)FUNC_0E4CC();
        FUNC_1E26D();
        FUNC_0C4F4();
        FUNC_1E303();
        FUNC_03F48(NRD16(0x4d2c));
    } else {
        FUNC_0C4F4();
        FUNC_1E303();
    }
}

/* 0x15ea0 - find the first entry of the 5-word record table at DS:A868
 * (count DS:4D6A) whose rectangle contains the mouse position:
 *   +0 id (0xffff skips), +2 left, +4 top, +6 right, +8 bottom.
 * On a hit the id is handed to 0x21CA0 and 0 is returned; 1 otherwise. */
u16 FUNC_15EA0(void) {
    u16 mx = FUNC_1452C();
    u16 my = FUNC_14537();
    u16 i;
    if (NRD16(0x4d6a) == 0) return 1;
    for (i = 0; i < NRD16(0x4d6a); ++i) {
        u16 rec = (u16)(NRD16(0xa868) + i * 10);
        u16 id = NRD16(rec);
        if (id == 0xffff) continue;
        if (NRD16((u16)(rec + 2)) > mx) continue;
        if (NRD16((u16)(rec + 6)) < mx) continue;
        if (NRD16((u16)(rec + 4)) > my) continue;
        if (NRD16((u16)(rec + 8)) < my) continue;
        FUNC_21CA0(id);
        return 0;
    }
    return 1;
}

/* 0x15f63 - width of panel record `index`: right - left + 1, or 0 when
 * the index is out of range.  A negative index is made positive first. */
u16 FUNC_15F63(u16 index) {
    s16 cx = (s16)index;
    unsigned p;
    if (cx < 0) cx = (s16)-cx;
    if ((u16)cx >= NRD16(0xa898)) return 0;
    p = panel_addr((u16)cx);
    return (u16)(mom_rd16(p + 4) - mom_rd16(p + 0) + 1);
}

/* 0x15fb0 - height of panel record `index`: bottom - top + 1. */
u16 FUNC_15FB0(u16 index) {
    s16 cx = (s16)index;
    unsigned p;
    if (cx < 0) cx = (s16)-cx;
    if ((u16)cx >= NRD16(0xa898)) return 0;
    p = panel_addr((u16)cx);
    return (u16)(mom_rd16(p + 6) - mom_rd16(p + 2) + 1);
}

/* 0x1a4b2 - recompute the slider value of panel `index` from the current
 * cursor position: value = left + span * (100*(cur-left)/span + 5)/100,
 * clamped to the panel maximum (+0x18), then stored through the pointer at
 * record +0x1a/+0x22. */
void FUNC_1A4B2(u16 index) {
    unsigned p = panel_addr(index);
    u16 seg = mom_rd16(p + 0x1a);
    u16 off = mom_rd16(p + 0x22);
    u16 cur = mom_rd16(((unsigned)seg << 4) + off);
    u16 left = mom_rd16(p + 0x1c);
    u16 maxv = mom_rd16(p + 0x18);
    u16 span = (u16)(mom_rd16(p + 0x1e) - left);
    u32 diff = (u32)(s32)(s16)(u16)(cur - left);
    u16 di = (u16)((u16)FUNC_00634(FUNC_005FE(0x64, diff), span) + 5);
    u16 newval;
    if ((s16)di > 0x64) {
        newval = maxv;
    } else {
        u32 q = FUNC_00634((u32)((u32)span * di), 0x64);
        newval = (u16)(left + (u16)q);
    }
    if ((s16)maxv < (s16)newval) newval = maxv;
    mom_wr16(((unsigned)seg << 4) + off, newval);
}

/* 0x1a5e4 - the minimum-clamped twin of 0x1A4B2: value =
 * left + span * (100*(cur-left)/span - 5)/100, clamped below by the panel
 * minimum (+0x16), then stored through +0x1a/+0x22. */
void FUNC_1A5E4(u16 index) {
    unsigned p = panel_addr(index);
    u16 seg = mom_rd16(p + 0x1a);
    u16 off = mom_rd16(p + 0x22);
    u16 cur = mom_rd16(((unsigned)seg << 4) + off);
    u16 left = mom_rd16(p + 0x1c);
    u16 minv = mom_rd16(p + 0x16);
    u16 span = (u16)(mom_rd16(p + 0x1e) - left);
    u32 diff = (u32)(s32)(s16)(u16)(cur - left);
    u16 di = (u16)((u16)FUNC_00634(FUNC_005FE(0x64, diff), span) - 5);
    u16 newval;
    if ((s16)di < 0) {
        newval = minv;
    } else {
        u32 q = FUNC_00634((u32)((u32)span * di), 0x64);
        newval = (u16)(left + (u16)q);
    }
    if ((s16)minv > (s16)newval) newval = minv;
    mom_wr16(((unsigned)seg << 4) + off, newval);
}

/* 0x19d8f - register a panel record (0x26 bytes at [0xa8a2] + 0x26*count):
 *   +0x00 aC, +0x02 aE, +0x04 a10, +0x06 a12, +0x08 = 9, +0x0a a16,
 *   +0x16 a6, +0x18 aA, +0x1a a8, +0x24 the title byte at a14 (bytes
 *   0x61..0x7a are shifted by 0xe0).  Returns the record index. */
u16 FUNC_19D8F(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12,
               u16 a14, u16 a16) {
    u16 rec = (u16)(NRD16(0xa8a2) + 0x26 * NRD16(0xa898));
    u8 c;

    mom_wr16(rec + 0x00, aC);
    mom_wr16(rec + 0x02, aE);
    mom_wr16(rec + 0x04, a10);
    mom_wr16(rec + 0x06, a12);
    mom_wr16(rec + 0x0a, a16);
    mom_wr16(rec + 0x08, 9);
    mom_wr16(rec + 0x18, aA);
    mom_wr16(rec + 0x16, a6);
    mom_wr16(rec + 0x1a, a8);
    c = NRD8(a14);
    if (c > 0x60 && c < 0x7b) c = (u8)(c + 0xe0);
    mom_wr8(rec + 0x24, c);
    NWR16(0xa898, (u16)(NRD16(0xa898) + 1));
    return (u16)(NRD16(0xa898) - 1);
}
