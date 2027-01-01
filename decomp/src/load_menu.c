/* Load-game menu (MAGIC.EXE 0x37EA) and its draw routine (0x3CBA).
 *
 * 0x37EA scans the current directory for SAVE1.GAM .. SAVE9.GAM, registers
 * one hit-test panel per visible entry, then runs an event loop until a
 * panel is picked.  The selected index (0..4) is kept in DS:0x52C4 and
 * cached in DS:0x52FC for the next call.
 *
 * Globals (DS-relative):
 *   0x52FC cached result (-1 = none)        0x52FE number of saves found
 *   0x5300 array of save indices            0x52F2 "more than 9 saves" flag
 *   0x52E4 "at least one save" flag         0x52C4 selected entry
 *   0x206C animation counter (mod 20)       0x64AE redraw-needed flag
 *   0x52B6/0x52EE/0x52EA/0x52BC/0x52C0  panel ids (from 0x19A0B)
 *   0x52C2/0x52F0/0x52EC/0x52BE/0x52BA  sprite ids   (from 0x52E8 family)
 *   0x85B0..0x85E0  five 5-word hit-test records {id, left, top, right, bottom}
 *
 * String anchors (near offsets): 0x2859 "SAVE", 0x285E ".GAM".
 */
#include "mom.h"

/* DS-relative shortcut for the many globals written here. */
#define W(off, v) NWR16((u16)(off), (u16)(v))
#define R(off)    NRD16((u16)(off))

/* ------------------------------------------------------------------ */
/* 0x37ea - run the load-game menu, return the selected index (or -1).  */
/* ------------------------------------------------------------------ */
u16 FUNC_037EA(void) {
    u16 cached;       /* [bp-2]  also the SAVE<n> loop counter */
    u16 draw_flag;    /* [bp-4]  */
    u16 id_save;      /* [bp-6]  region id of the "more saves" title  */
    u16 id_misc;      /* [bp-8]  */
    u16 id_misc2;     /* [bp-0xa] */
    u16 redrawn;      /* [bp-0xc] animation already switched */
    u16 id_misc3;     /* [bp-0xe] */
    u16 id_misc4;     /* [bp-0x10] */
    u16 id_del;       /* [bp-0x12] */
    /* The original keeps three 0x1e-byte buffers on the stack
     * ([bp-0x30], [bp-0x4e], [bp-0x6c]).  A flat C model has no
     * DS-relative stack, so use synthetic scratch slots (as in 0x3209). */
    const u16 NAME_OFF = 0xba00;
    const u16 NUM_OFF  = 0xba20;
    const u16 FIND_OFF = 0xba40;
    u16 sel;          /* DI: event recognised this pass */

    /* 0x37f2: cached result from the previous run? */
    if (R(0x52fc) != 0xffff) {
        cached = R(0x52fc);
        W(0x52fc, 0xffff);
        return cached;
    }

    W(0x290a, 0xffff);
    redrawn = 0;
    W(0x52f2, 0);
    W(0x52c4, 0xffff);
    W(0x52e4, 0);
    W(0x206c, 0);
    sel = 0;
    W(0x64ae, 1);
    if (R(0x64ae) != 0) FUNC_218CF();          /* 0x383d - driver hook */

    /* 0x3842: clear both video pages */
    FUNC_086BC(0, 0, 0x13f, 0xc7, 0);
    (void)FUNC_0E4BA();
    FUNC_086BC(0, 0, 0x13f, 0xc7, 0);
    (void)FUNC_0E4CC();
    FUNC_0BE7A(2, 0xffff, 0);
    FUNC_21844();
    W(0x85b0, 0xffff);
    W(0x85ba, 0xffff);
    W(0x85c4, 0xffff);
    W(0x85ce, 0xffff);
    W(0x85d8, 0xffff);

    /* 0x38b6: look for SAVE1.GAM .. SAVE9.GAM */
    W(0x52fe, 0);
    for (cached = 1; cached < 0xa; ++cached) {
        (void)FUNC_02F79(NAME_OFF, 0x2859);                   /* "SAVE" */
        (void)FUNC_02612(cached, NUM_OFF, 10);                /* decimal */
        (void)FUNC_02F40(NAME_OFF, NUM_OFF);
        (void)FUNC_02F40(NAME_OFF, 0x285e);                   /* ".GAM" */
        if (FUNC_0418C(NAME_OFF, FIND_OFF) != 0) {
            if (cached < 9) {
                W((u16)(0x5300 + R(0x52fe) * 2), (u16)(cached - 1));
                W(0x52fe, (u16)(R(0x52fe) + 1));
            } else {
                W(0x52f2, 1);          /* more than 9: overflow flag */
            }
        } else {
            W((u16)(0x5300 + R(0x52fe) * 2), 0xffff);
        }
    }
    if ((s16)R(0x52fe) > 0) W(0x52e4, 1);

    FUNC_1A715();
    draw_flag = 0;

    /* 0x3962: first panel - the save list (or a placeholder) */
    if (R(0x52e4) != 0) {
        W(0x52b6, FUNC_19A0B(0x6c, 0x96, 0xd3, 0xa1, 0x2077, 0xffff));
        W(0x85b0, 0x275); W(0x85b2, 0x6c); W(0x85b4, 0x94);
        W(0x85b6, 0xd3); W(0x85b8, 0xa2);
    } else {
        W(0x52b6, 0xfc18);
        draw_flag = 1;
    }

    /* 0x39b7: "more than 9 saves" panel */
    if (R(0x52f2) != 0) {
        W(0x52ee, FUNC_19A0B(0x6c, (u16)(0x8a + 0xc * draw_flag), 0xd3,
                            (u16)(0x95 + 0xc * draw_flag), 0x2077, 0xffff));
        W(0x85ba, 0x274); W(0x85bc, 0x6c);
        W(0x85be, (u16)(0x8a + 0xc * draw_flag)); W(0x85c0, 0xd3);
        W(0x85c2, (u16)(0x95 + 0xc * draw_flag));
    } else {
        W(0x52ee, 0xfc18);
    }

    /* 0x3a27: middle panels */
    W(0x52ea, FUNC_19A0B(0x6c, 0xad, 0xd3, 0xa2, 0x2077, 0xffff));
    W(0x85c4, 0x276); W(0x85c6, 0x6c); W(0x85c8, 0xa2);
    W(0x85ca, 0xd3); W(0x85cc, 0xad);
    W(0x52bc, FUNC_19A0B(0x6c, 0xb9, 0xd3, 0xae, 0x2077, 0xffff));
    W(0x85ce, 0x31e); W(0x85d0, 0x6c); W(0x85d2, 0xae);
    W(0x85d4, 0xd3); W(0x85d6, 0xb9);
    W(0x52c0, FUNC_19A0B(0x6c, 0xc7, 0xd3, 0xba, 0x2077, 0xffff));
    W(0x85d8, 0x277); W(0x85da, 0x6c); W(0x85dc, 0xba);
    W(0x85de, 0xd3); W(0x85e0, 0xc7);

    /* 0x3aea: text region ids */
    id_save = (R(0x52f2) != 0) ? FUNC_19C99(0x28c8, 0xffff) : 0xfc18;
    id_del  = (R(0x52e4) != 0) ? FUNC_19C99(0x28ca, 0xffff) : 0xfc18;
    id_misc  = FUNC_19C99(0x28ae, 0xffff);
    id_misc4 = FUNC_19C99(0x28cc, 0xffff);
    id_misc2 = FUNC_19C99(0x28ce, 0xffff);
    id_misc3 = FUNC_19C99(0x28d0, 0xffff);

    FUNC_13F3E(1, 0x205e);                    /* hit-test table */
    FUNC_14648(FUNC_1452C(), FUNC_14537());    /* capture cursor area */
    FUNC_17913(R(0x52ea));
    FUNC_0FAD4(R(0x52e8));
    W(0x52c4, 0xffff);
    FUNC_1E1FB(0xaba, 0x320, 2);              /* input mode */
    FUNC_15E72(0x85b0, 5);                    /* register 5 regions */
    FUNC_1B9C4(4);

    /* 0x3c9d: loop test (DI = recognised) */
    {
        u16 safety = 0;
        while (sel == 0) {
            u16 event;
            FUNC_03F22();                        /* 0x3bde */
            event = FUNC_1B97A();
            if (event != 0) sel = 1;
            if (event == id_save || event == R(0x52ee)) { sel = 1; W(0x52c4, 0); }
            if (event == id_del  || event == R(0x52b6)) { sel = 1; W(0x52c4, 1); }
            if (event == id_misc || event == R(0x52ea)) { sel = 1; W(0x52c4, 2); }
            if (event == id_misc2 || event == R(0x52c0) || event == id_misc3) {
                sel = 1; W(0x52c4, 3);
            }
            if (event == id_misc4 || event == R(0x52bc)) { sel = 1; W(0x52c4, 4); }
            if (R(0x52c4) == 0xffff) sel = 0;

            if (sel == 0) {
                FUNC_03CBA();                    /* 0x3c67: redraw */
                FUNC_1E303();
                if (R(0x64ae) != 0 && redrawn == 0) {
                    FUNC_218DE();
                    FUNC_0E525();
                    redrawn = 1;
                    W(0x64ae, 0);
                }
                FUNC_03F48(2);
            }
#ifndef MOM_USE_SDL2
            /* safety: avoid infinite loop in headless/test harness */
            if (++safety > 2000) { W(0x52c4, 3); sel = 1; }
#endif
        }
    }

    FUNC_1E257();
    FUNC_15E89();
    return R(0x52c4);
}

/* ------------------------------------------------------------------ */
/* 0x3cba - draw the load-game menu (both pages already cleared).      */
/* ------------------------------------------------------------------ */
void FUNC_03CBA(void) {
    u16 hover;        /* [bp-2] region under the mouse */
    u16 row;          /* [bp-4] row offset for the overflow entry */
    u16 i;            /* [bp-6] */
    u16 width;        /* [bp-8] width of the first sprite */
    u16 si = 0x7b;    /* x base */
    u16 di = 0x8d;    /* y base */

    hover = FUNC_17AFB();
    (void)FUNC_0E4CC();
    FUNC_086BC(0, 0, 0x13f, 0xc7, 0);
    width = FUNC_0FAEB(R(0x52e8));
    FUNC_0FA6E(R(0x52e8), 0);
    for (i = 0; (s16)i <= (s16)width; ++i) {
        FUNC_0F655(0, 0, R(0x52e8));
    }
    FUNC_0F655(0, 0x29, R(0x52f4));
    if (R(0x64ae) == 0) FUNC_21CD0();

    row = 0;
    if (R(0x52e4) == 0) {
        row = 1;                              /* 0x3d91 */
    } else {
        if (hover == R(0x52b6)) FUNC_0FAD4(R(0x52c2));
        else FUNC_0FA6E(R(0x52c2), 1);
        FUNC_0F655(si, (u16)(di + 0xc), R(0x52c2));
    }
    if (R(0x52f2) != 0) {
        if (hover == R(0x52ee)) FUNC_0FAD4(R(0x52f0));
        else FUNC_0FA6E(R(0x52f0), 1);
        FUNC_0F655(si, (u16)(di + 0xc * row), R(0x52f0));
    }
    if (hover == R(0x52ea)) FUNC_0FAD4(R(0x52ec));
    else FUNC_0FA6E(R(0x52ec), 1);
    FUNC_0F655(si, (u16)(di + 0x18), R(0x52ec));

    if (hover == R(0x52bc)) FUNC_0FAD4(R(0x52be));
    else FUNC_0FA6E(R(0x52be), 1);
    FUNC_0F655(si, (u16)(di + 0x24), R(0x52be));

    if (hover == R(0x52c0)) FUNC_0FAD4(R(0x52ba));
    else FUNC_0FA6E(R(0x52ba), 1);
    FUNC_0F655(si, (u16)(di + 0x30), R(0x52ba));

    W(0x206c, (u16)((R(0x206c) + 1) % 0x14)); /* 0x3e80: animation tick */
}
