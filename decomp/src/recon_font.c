/* Font/text layout reconstructions from the main image:
 *
 *   0xB654  FUNC_0B654 - word-wrap line layout over the UI font
 *   0xB984  FUNC_0B984 - text extent (bottom of the last line) of a string
 *
 * Both are far-call entry points (retf) in the original; like the rest of
 * this project they are modelled as ordinary C functions.
 *
 * Memory model reminder: near pointers are DS-relative (DS_BASE 0x21d10),
 * so string bytes go through NRD8/NWR8, and the UI font object is the
 * segment stored at DS:0xa816 (height +0x10, row height +0x44, spacing
 * +0x48, per-character widths +0x4a).  Line rectangles are written through
 * the far-pointer slots at DS:0xa820/0xa824/0xa828/0xa82c; the parallel
 * region array lives at DS:0xa832/0xa83a/0xa842/0xa84a with count DS:0x431a.
 *
 * Stack-frame note: neither function has an array on its stack frame (the
 * 0x20-byte and 4-byte frames hold scalars only), so there is no local
 * buffer to emulate at DS-relative scratch offsets - plain C locals stand
 * in for the BP-relative words.
 */
#include "mom.h"

/* Not declared in mom.h: reconstructed here. */
u16 FUNC_0B654(u16 x, u16 y, u16 width, u16 str);
u16 FUNC_0B984(u16 width, u16 str);

/* Store `value` at index `index` of the word array reached through the
 * far-pointer slot at DS:`slot` (offset word first, segment word second).
 * The original does `les bx, [slot]; add bx, 2*index; mov es:[bx], value`
 * fresh for every store. */
static void layout_store(u16 slot, u16 index, u16 value)
{
    u16 off = NRD16(slot);
    u16 seg = NRD16((u16)(slot + 2));
    mom_wr16(((unsigned)seg << 4) + off + (u16)(index << 1), value);
}

/* Companion load from the same kind of far-pointer slot. */
static u16 layout_load(u16 slot, u16 index)
{
    u16 off = NRD16(slot);
    u16 seg = NRD16((u16)(slot + 2));
    return mom_rd16(((unsigned)seg << 4) + off + (u16)(index << 1));
}

/* ----------------------------------------------------------------------
 * 0xb654 - lay out a text string into wrapped lines.
 *
 *   x, y   : starting position (the only caller passes 0,0)
 *   width  : right margin - a line spans x .. x+width-1
 *   str    : near C string, modified in place: a space at each wrap point
 *            becomes 0x15
 *
 * Walks str in lines.  For each line the region table at DS:0xa832.. is
 * consulted: the line's x range is clipped around the first intersecting
 * rectangle (and the y band is matched against rect top/bottom).  If the
 * rectangle covers the whole line the line is skipped (x resumes after it).
 * Otherwise characters are measured (width table at font+0x4a plus the
 * +0x48 spacing) until the line is full or a break/control byte is hit:
 *   0x20 space is a normal wrap point; 0x00, 0x0d, 0x14, 0x19, 0x1d stop
 *   the scan.  0x19/0x1d consume one extra digit byte and adjust y (and, for
 *   0x1d, the resume x).
 * Each emitted line pushes {str offset, y, x2, x1} into the arrays at
 * 0xa820/0xa824/0xa828/0xa82c and increments DS:0xa830.  A line that had a
 * space break writes 0x15 over that space and resumes after it.
 * Stops at end of string or when y+font height reaches 0xc8 (then the
 * count is reset to 0).
 *
 * Confidence: high - instruction-by-instruction transcription.  The exact
 * purpose of the region clipping (obstacle avoidance) is inferred from the
 * 0xbb5f rectangle pusher, but the arithmetic follows the listing.
 * Return value: the original leaves AX undefined on normal completion
 * (only the 0xc8 exit sets AX=0); callers ignore it, so we return 0.
 * ---------------------------------------------------------------------- */
u16 FUNC_0B654(u16 x, u16 y, u16 width, u16 str)
{
    u16 pos = 0;             /* [bp-2]  line start / string cursor        */
    u16 fheight;             /* [bp-4]  font height, peekb(font,0x10)     */
    u16 spacing;             /* [bp-6]  char spacing, peekb(font,0x48)    */
    u16 lineheight;          /* [bp-8]  row height, peekb(font,0x44)      */
    u16 breakch = 0xffff;    /* [bp-a]  break/control byte (ffff = none)  */
    u16 x1;                  /* [bp-c]  current line left edge            */
    u16 ypos;                /* [bp-e]  current line y                    */
    u16 x2;                  /* [bp-10] current line right edge           */
    u16 found;               /* [bp-12] region swallowed the line         */
    u16 lastspace;           /* [bp-14] last space index (ffff = none)    */
    s16 ch;                  /* [bp-16] current character (sign extended) */
    u16 tmp;                 /* [bp-18] colour/indent scratch             */
    s16 remain;              /* [bp-1a] remaining line width             */
    u16 resume = 0xffff;    /* [bp-1c] x to resume at (ffff = none)      */
    u32 table;               /* [bp-1e/20] far pointer font+0x4a          */
    u16 fseg, woff;
    u16 count = 0;           /* DS:0xa830                                */
    u16 si, di;

    NWR16(0xa830, 0);
    table = FUNC_04BFC(NRD16(0xa816)) + 0x4a;
    fseg = (u16)(table >> 16);
    woff = (u16)table;
    fheight = FUNC_04705(NRD16(0xa816), 0x10);
    spacing = FUNC_04705(NRD16(0xa816), 0x48);
    lineheight = FUNC_04705(NRD16(0xa816), 0x44);
    ypos = y;

    while (NRD8((u16)(str + pos)) != 0) {
        found = 0;
        if (resume == 0xffff) {
            x1 = x;
        } else {
            x1 = resume;
            resume = 0xffff;
        }
        x2 = (u16)(x + width - 1);

        /* Clip the line against the queued rectangles. */
        for (di = 0; (s16)di < (s16)NRD16(0x431a) && !found; di++) {
            u16 top = NRD16((u16)(0xa842 + 2 * di));
            u16 bottom = NRD16((u16)(0xa832 + 2 * di));
            u16 left = NRD16((u16)(0xa84a + 2 * di));
            u16 right = NRD16((u16)(0xa83a + 2 * di));

            if ((s16)top > (s16)ypos) goto check2;
            if ((s16)bottom >= (s16)ypos) goto region_hit;
        check2:
            if ((s16)top > (s16)(u16)(ypos + lineheight)) continue;
            if ((s16)bottom < (s16)(u16)(ypos + fheight)) continue;
        region_hit:
            if ((s16)right <= (s16)x1) goto skipx;
            if ((s16)left >= (s16)x2) goto skipx;
            if ((s16)left <= (s16)x1)
                x1 = (u16)(right + 1);   /* line starts inside: move past */
            else
                x2 = (u16)(left - 1);    /* clip the line before it      */
        skipx:
            if ((s16)x1 >= (s16)x2) found = 1;
        }

        if (found) goto advance;

        if ((s16)(u16)(ypos + fheight) >= (s16)0xc8) {
            NWR16(0xa830, 0);
            return 0;
        }

        remain = (s16)(u16)(x2 - x1 + 1);
        lastspace = 0xffff;
        breakch = 0xffff;
        si = pos;
        /* Measure characters while at least one spacing unit is left. */
        while ((s16)-spacing <= remain) {
            ch = (s16)(s8)NRD8((u16)(str + si));
            if (ch >= 0x20) {
                u16 w = mom_rd8(((unsigned)fseg << 4) + woff +
                                (u16)(ch - 0x20));
                remain = (s16)(u16)((u16)remain - (u16)(w + spacing));
                if (ch == 0x20) lastspace = si;
            } else if (ch == 0x14 || ch == 0x0d || ch == 0 ||
                       ch == 0x19 || ch == 0x1d) {
                remain = (s16)((u16)(0 - spacing) - 1);
                breakch = (u16)ch;
            }
            si++;
        }

        if (breakch == 0) si--;          /* leave the NUL unconsumed */
        if (breakch == 0xffff) goto emit;

        /* Line ended on a break/control byte: record it. */
        layout_store(0xa82c, count, x1);
        layout_store(0xa828, count, x2);
        layout_store(0xa824, count, ypos);
        layout_store(0xa820, count, pos);
        count++;
        NWR16(0xa830, count);

        if (breakch == 0x19) {
            s16 d = (s16)((s8)NRD8((u16)(str + si)) - 0x30);
            tmp = (u16)((u16)(d * 10) + (u16)d);
            ypos = (u16)(tmp - lineheight);
            si = (u16)(si + 2);
        }
        if (breakch == 0x1d) {
            s16 d = (s16)((s8)NRD8((u16)(str + si)) - 0x30);
            tmp = (u16)((u16)(d * 10) + (u16)d);
            ypos = (u16)(ypos - lineheight);
            resume = tmp;
            si = (u16)(si + 2);
        }
        pos = si;
        goto advance;

    emit:
        /* No break byte: the line is cut mid-word at the margin. */
        layout_store(0xa82c, count, x1);
        layout_store(0xa828, count, x2);
        layout_store(0xa824, count, ypos);
        layout_store(0xa820, count, pos);
        count++;
        NWR16(0xa830, count);
        if (lastspace != 0xffff) {
            NWR8((u16)(str + lastspace), 0x15);
            pos = (u16)(lastspace + 1);
        }

    advance:
        if ((s16)(u16)(x + width - 1) > (s16)x2)
            resume = (u16)(x2 + 1);      /* line was clipped: continue right */
        else
            ypos = (u16)(ypos + lineheight);
    }
    return 0;   /* original AX is undefined here; callers ignore it */
}

/* ----------------------------------------------------------------------
 * 0xb984 - text extent of a string.
 *
 *   width : layout width passed on to 0xb654
 *   str   : near C string (modified by 0xb654/0xbbd3)
 *
 * Runs the layout with x=y=0, then, if at least one line was recorded,
 * returns the y of the last line plus the font height (i.e. the bottom of
 * the wrapped block).  The string is then passed through 0xbbd3, which
 * turns the 0x15 wrap markers back into spaces.  Returns 0 when the layout
 * produced no lines.
 *
 * Confidence: high - direct transcription of the listing.
 * ---------------------------------------------------------------------- */
u16 FUNC_0B984(u16 width, u16 str)
{
    u16 fheight = FUNC_04705(NRD16(0xa816), 0x10);
    u16 extent;

    FUNC_0B654(0, 0, width, str);
    if ((s16)NRD16(0xa830) < 1) return 0;
    extent = (u16)(layout_load(0xa824, (u16)(NRD16(0xa830) - 1)) + fheight);
    FUNC_0BBD3(str);
    return extent;
}
