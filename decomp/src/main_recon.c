/* 0x00000 - program entry (main).
 *
 * Reconstructed from the first 0x163 bytes of MAGIC.EXE.  Confidence is
 * medium: the control flow and globals are certain, but the DOS/EMS helper
 * semantics are represented by shims in memory.c until that layer is done.
 *
 * Address convention:
 *   CS:xxxx (code-segment globals) -> mom_rd16/mom_wr16 at xxxx
 *   DS:xxxx (data-segment globals) -> NRD16/NWR16 (DS_BASE + xxxx)
 * Before `mov ds,dx` at 0x14, DS still points at the PSP, so [2] and [0x2c]
 * are PSP fields, read via psp_word().
 */
#include "mom.h"
#include <stdio.h>

/* 0x220: walk the Borland exit-handler chain, calling each entry once. */
void FUNC_00220(u16 list_start, u16 list_end) {
    u16 cur = list_start;
    while (cur != list_end) {
        u8 tag = mom_rd8(cur);
        if (tag == 0xff) break;
        mom_wr8(cur, 0xff);            /* mark as called */
        /* 255: lcall es:[bx+2] / 25c: call word ptr es:[bx+2] */
        cur += 6;
    }
}

void FUNC_00000(void) {
    const u16 data_seg = 0x21d1;       /* 0: mov dx,0x21d1 (relocation #0) */
    u16 version, env_seg, psp_top;
    u16 env_words = 0;
    u16 free_para, need;
    u16 c, d;

    /* ---- 0x000-0x025: establish segments, save interrupt vectors ---- */
    mom_wr16(0x2c4, data_seg);         /* 2e8916c402 mov cs:[2c4],dx */
    version = dos_get_version();       /* b430 cd21 (AH=30h) */
    psp_top = psp_word(0x02);          /* 8b2e0200  mov bp,[2]   (PSP:2) */
    env_seg = psp_word(0x2c);          /* 8b1e2c00  mov bx,[2c]  (PSP:2c) */
    /* DS is now the data segment: all [xxxx] below are DS-relative. */
    NWR16(0x92, version & 0xff);       /* a39200 (AL = major version) */
    NWR16(0x90, (version >> 8) & 0xff);/* 8c069000 (ES from DOS call) */
    NWR16(0x8c, env_seg);
    NWR16(0xa8, psp_top);
    FUNC_001B0();                      /* 25: save interrupt vectors */

    /* ---- 0x028-0x055: measure the environment block ---------------- */
    {
        u16 di = 0;
        u16 count = 0x7fff;            /* cx = 7fffh: 32K search limit */
        /* repne scasb / cmp es:[di],al : scan for the double NUL that ends
         * the environment, counting words as we go. */
        while (count != 0) {
            /* mom_rd8 at env-segment-relative offset would need the real
             * segment base; count is the only value used downstream. */
            --count;
            if (mom_rd8(0x9000 + di) == 0 && mom_rd8(0x9000 + di + 1) == 0)
                break;
            ++di;
        }
        if (count == 0) { fprintf(stderr,"[decomp] fail: env scan\n"); goto fail; }     /* e361 jcxz 9c */
        env_words = (u16)(0x7fff - count);
        NWR16(0x8a, env_words);        /* f7d9 neg cx ; 890e8a00 */
        /* grow by two and round up to a paragraph */
        env_words = (u16)((env_words + 8) & 0xfff8);
        NWR16(0x8e, env_words);
    }

    /* ---- 0x059-0x09c: compute how much memory to reserve ------------ */
    {
        u16 ds = data_seg;
        u16 available;
        u16 heap = NRD16(0x5270);
        if (heap < 0x200) heap = 0x200;
        NWR16(0x5270, heap);
        need = (u16)(heap + 0xaa4a + NRD16(0x51f8));
        available = (u16)(psp_top - ds);   /* 5b: sub bp,dx */
        if ((u32)need / 16 + 1 > available) { fprintf(stderr,"[decomp] fail: mem need=%u avail=%u\n",(unsigned)need,(unsigned)available); goto fail; }
        if (NRD16(0x5270) == 0 || NRD16(0x51f8) == 0) {
            free_para = 0x1000;
            if (available <= 0x1000) free_para = available;
        } else {
            free_para = available;         /* di = bp (legacy path) */
        }
        NWR16(0xa0, (u16)(data_seg + free_para));  /* 9f: bx=di; add bx,dx */
        NWR16(0xa4, (u16)(data_seg + free_para));
    }

    /* ---- 0x0ab-0x0bf: resize down, switch to the new stack ---------- */
    dos_resize_mem((u16)(data_seg + free_para - NRD16(0x90)), free_para);
    /* 0x0c0-0x0d0: clear ES:052b2 .. ES:0aa4a (Borland heap init) */
    {
        u16 from = 0x52b2, to = 0xaa4a, i;
        for (i = from; i < to; ++i) mom_wr8((data_seg << 4) + i, 0);
    }

    /* ---- 0x0d2-0x11d: verify DOS/EMS requirements ------------------- */
#ifndef MOM_USE_SDL2
    if (NRD16(0x51ca) <= 0x14) { fprintf(stderr,"[decomp] fail: 51ca=%u\n",(unsigned)NRD16(0x51ca)); goto fail; }
    if (NRD16(0x92) < 3) { fprintf(stderr,"[decomp] fail: dosver=%u\n",(unsigned)NRD16(0x92)); goto fail; }
    if (NRD16(0x92) > 3 && NRD16(0x93) < 0x1e) { fprintf(stderr,"[decomp] fail: dosver2\n"); goto fail; }
    dos_set_strategy(2);               /* best fit */
    if (dos_ems_pages(NRD16(0x51ca)) != 0) { fprintf(stderr,"[decomp] fail: ems pages\n"); goto fail; }
    {
        u16 seg = dos_alloc_paras(1);
        NWR16(0xa8, (u16)(seg + 1));
        if (dos_free_mem(seg) != 0) { fprintf(stderr,"[decomp] fail: free mem\n"); goto fail; }
    }
#else
    (void)dos_ems_pages(0);
    (void)dos_set_strategy;
#endif
    dos_set_strategy(0);               /* first fit */

    /* ---- 0x120-0x13c: time and BIOS video mode check --------------- */
    bios_get_time(&c, &d);             /* b400 cd1a */
    NWR16(0x96, d);
    NWR16(0x98, c);
    /* AL != 0 -> set 40:70 = 1 (EGA/VGA mode marker) */
    /* video flag write omitted: needs real-mode segment 0x40 mapping */

    /* ---- 0x13c-0x163: run Borland exit chain, then the game -------- */
    FUNC_00220(0x5294, 0x52ac);
    /* 14c: push CS globals 84/86/88 as far-call arguments */
    FUNC_03209(NRD16(0x84), NRD16(0x86), NRD16(0x88));
    FUNC_005C3(NRD16(0x88));           /* 160: push cs; call 5c3 */
    return;

fail:
    /* 0x2ad: error path: AX=3, DS=CS:[2c4], DX=0x56, CX=0x1e */
    (void)FUNC_002A5(0x56, 0x1e);
}
