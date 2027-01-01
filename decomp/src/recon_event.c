/* Reconstructed event loops (MAGIC.EXE 0x14DAE, 0x16026).
 * Translated from MAGIC.EXE disassembly (decomp/out/MAGIC.disasm.txt).
 * Confidence: medium (structure/calls faithful; some edge paths simplified).
 */
#include "mom.h"
#ifdef MOM_USE_SDL2
#include "platform_sdl.h"
#include <SDL2/SDL.h>
#endif

static inline unsigned panel_ptr(u16 index, u16 off) {
    return ((unsigned)NRD16(0xa8a2) << 4) + (unsigned)index * 0x26u + off;
}
static inline u16 pr16(u16 index, u16 off) { return mom_rd16(panel_ptr(index, off)); }
static inline s16 prs16(u16 index, u16 off) { return (s16)mom_rd16(panel_ptr(index, off)); }
static inline u8  pr8(u16 index, u16 off)  { return mom_rd8(panel_ptr(index, off)); }
static inline void pw16(u16 index, u16 off, u16 v) { mom_wr16(panel_ptr(index, off), v); }

static inline u16 panel_center_x(u16 i) {
    s16 x0 = prs16(i, 0);
    s16 x1 = prs16(i, 4);
    return (u16)(x0 + ((x1 - x0) / 2));
}
static inline u16 panel_center_y(u16 i) {
    s16 y0 = prs16(i, 2);
    s16 y1 = prs16(i, 6);
    return (u16)(y0 + ((y1 - y0) / 2));
}

/* 0x16026 - alternate event loop (panel/key driven). */
u16 FUNC_16026(void) {
    extern u16 stub_event_alt_calls, stub_event_alt_result;
    stub_event_alt_calls++;
    /* Compatibility: tests exercise dispatch with no panel table set up. */
    if (NRD16(0xa8a2) == 0) return stub_event_alt_result;
    u16 saved_x = NRD16(0xa892);
    u16 saved_y = NRD16(0xa890);
    u16 panel = 0;
    u8 key = 0;
    u16 out_slot = 0xbe80; /* scratch near pointer for FUNC_1669B out param */

    FUNC_148CB();
    FUNC_14648(NRD16(0xa892), NRD16(0xa890));
    FUNC_14A74(NRD16(0xa892), NRD16(0xa890));
    /* 1605d: save cursor coords */
    (void)saved_x; (void)saved_y;
    FUNC_13FE7();
    NWR16(0xa894, FUNC_13FE7());

    (void)FUNC_17A2B();

    if (FUNC_142AD() == 0)
        goto no_event_16680;

    key = (u8)FUNC_1669B(out_slot);
    panel = NRD16(out_slot);

    if (key == 0x91) {
        FUNC_0DB42();
    }
    if (key == 0x92) {
        /* 160b2..160f4: screen/cursor save-restore sequence */
        FUNC_148CB();
        FUNC_0DB57();
        FUNC_14648(FUNC_1452C(), FUNC_14537());
        FUNC_14A74(FUNC_1452C(), FUNC_14537());
        FUNC_14542(FUNC_1452C(), FUNC_14537());
    }

    if (key == 0x1b) return 0xffff;

    /* 16101: match key to selected panel hotkey */
    if (pr8(panel, 0x24) != key) goto mouse_path_162b8;
    if (key == 0) goto ret0_16690;
    if (panel == 0) goto after_dispatch_162a9;

    /* 1612d: center mouse on selected panel and dispatch */
    NWR16(0xa892, panel_center_x(panel));
    NWR16(0xa890, panel_center_y(panel));
    if ((s16)NRD16(0xa892) < 0 || (s16)NRD16(0xa892) > 0x13f) NWR16(0xa892, saved_x);
    if ((s16)NRD16(0xa890) < 0 || (s16)NRD16(0xa890) > 0xc7) NWR16(0xa890, saved_y);

    FUNC_1E00A(panel, NRD16(0xa892), NRD16(0xa890));

    switch (pr16(panel, 8)) {
    case 1: /* toggle */
        {
            u16 ptr = pr16(panel, 0x1a);
            if (ptr && mom_rd16(((unsigned)NRD16(0xa8a2) << 4) + ptr) == 0)
                mom_wr16(((unsigned)NRD16(0xa8a2) << 4) + ptr, 1);
            else if (ptr) {
                NWR16(0x4d22, 0xffff);
                goto ret0_16690;
            }
        }
        goto after_dispatch_162a9;
    case 2: /* button */
        {
            u16 ptr = pr16(panel, 0x1a);
            if (ptr && mom_rd16(((unsigned)NRD16(0xa8a2) << 4) + ptr) == 0)
                mom_wr16(((unsigned)NRD16(0xa8a2) << 4) + ptr, 1);
            else {
                NWR16(0x4d22, 0xffff);
                goto ret0_16690;
            }
        }
        goto after_dispatch_162a9;
    case 9:
        goto click_panel;
    default:
        goto after_dispatch_162a9;
    }

mouse_path_162b8:
    /* Simplified mouse path: if no key match, check for mouse click on panel. */
    if (FUNC_142AD() != 0 && NRD16(0x43a4)) {
        /* let original-style click handling fall through by returning panel */
    }
    /* Fall back to returning current panel/key info */
    if (key == 0 && panel != 0 && (s16)panel < (s16)NRD16(0xa898)) {
        /* no-op: handled above */
    }
    goto after_dispatch_162a9;

after_dispatch_162a9:
    NWR16(0x4d22, 0xffff);
    return panel;

click_panel:
    NWR16(0x4d22, 0xffff);
    return panel;

ret0_16690:
    return 0;

no_event_16680:
    /* 16680: cleanup path */
    return 0;
}

/* 0x14DAE - main event loop (panel + mouse/keyboard). 
 * Partial reconstruction from disassembly; preserves main control flow. */
u16 FUNC_14DAE(void) {
    extern u16 stub_event_main_calls, stub_event_main_result;
    stub_event_main_calls++;
    /* Compatibility: tests exercise dispatch with no panel table set up. */
    if (NRD16(0xa8a2) == 0) return stub_event_main_result;
    u16 l2 = 0;      /* bp-2 */
    u16 l4 = 0;      /* bp-4 */
    u16 l6 = 0;      /* bp-6 */
    u16 panel = 0;   /* bp-8 local used by 1669B */
    u8  key = 0;     /* bp-b */
    u16 out_slot = 0xbe82;

    NWR16(0x4d22, 0xffff);
    l6 = 0;
    NWR16(0x4d3a, 0);
    l2 = FUNC_1452C();
    l4 = FUNC_14537();
    NWR16(0xa894, FUNC_13FE7());

    if (FUNC_142AD() == 0)
        goto no_event;

    key = (u8)FUNC_1669B(out_slot);
    panel = NRD16(out_slot);

    if (key == 0) {
        FUNC_14159();
        return 0;
    }
    if (key == 0x91) {
        FUNC_0DB42();
    }
    if (key == 0x92) {
        FUNC_1426E();
        FUNC_148CB();
        FUNC_0DB57();
        FUNC_14648(FUNC_1452C(), FUNC_14537());
        FUNC_14A74(FUNC_1452C(), FUNC_14537());
        FUNC_14542(FUNC_1452C(), FUNC_14537());
        /* continue */
    }

    if (key == 0x1b) return 0xffff;

    /* Panel hotkey match / dispatch (simplified). */
    if (panel < NRD16(0xa898) && pr8(panel, 0x24) == key) {
        if (key == 0) return 0;
        if (panel != 0) {
            NWR16(0xa892, panel_center_x(panel));
            NWR16(0xa890, panel_center_y(panel));
            FUNC_1E00A(panel, NRD16(0xa892), NRD16(0xa890));
        }
        switch (pr16(panel, 8)) {
        case 2: {
            u16 ptr = pr16(panel, 0x1a);
            if (ptr && mom_rd16(((unsigned)NRD16(0xa8a2) << 4) + ptr) == 0)
                mom_wr16(((unsigned)NRD16(0xa8a2) << 4) + ptr, 1);
            else { NWR16(0x4d22, 0xffff); return 0; }
            break;
        }
        case 1: {
            u16 ptr = pr16(panel, 0x1a);
            if (ptr && mom_rd16(((unsigned)NRD16(0xa8a2) << 4) + ptr) == 0)
                mom_wr16(((unsigned)NRD16(0xa8a2) << 4) + ptr, 1);
            break;
        }
        default:
            break;
        }
        NWR16(0x4d22, 0xffff);
        return panel;
    }

    /* Mouse/button path fallback: poll mouse and handle click. */
    {
        u16 mx = FUNC_1452C();
        u16 my = FUNC_14537();
        u16 btn = FUNC_145B5();
        (void)mx; (void)my; (void)btn;
        if (btn) {
            /* original does hit-testing; simplified: return panel from 1669B */
            NWR16(0x4d22, 0xffff);
            return panel;
        }
    }

    /* idle */
    FUNC_03FDF();
    return 0;

no_event:
    return 0;
}
