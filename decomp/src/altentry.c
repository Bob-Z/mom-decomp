/* Alternate entries of reconstructed routines - resolved targets.
 *
 * A far call in the overlay is stored as `seg:off`.  Both words are fixed up
 * by the Borland overlay loader, so the linear value seg*16+off shown by the
 * disassembler does not identify the callee.  The offset is what survives
 * the fixup unchanged, and the call sites reveal the intended API.  Each
 * entry below was resolved by matching both:
 *
 *   stub / call target      resolved routine          evidence
 *   ---------------------------------------------------------------------
 *   0x0bd4                  random_431e (0x0cc84)     call sites use it as a
 *                                                    1..a roll; ReMoM's
 *                                                    TBL_Bookshelf_Books =
 *                                                    Random(3) - 1
 *   0x0974                  ui_init_template (0x0ab64)
 *                                                    (style, color) pairs;
 *                                                    ReMoM Set_Font_Style
 *   0x09f9                  ui_copy_template_bytes (0x09399)
 *                                                    (style, 16-color ptr);
 *                                                    ReMoM Set_Font_Colors_15
 *   0x0d4d                  ui_draw_cstr_centered (0x096ed)
 *                                                    (x, y, string); ReMoM
 *                                                    Print_Centered
 *   0x10ee                  FUNC_13F3E (0x13f3e)     (count, mouse-list ptr);
 *                                                    ReMoM Set_Mouse_List
 *
 * The two LBX entry points wrap the reconstructed loader 0x7146 with the
 * allocation mode:
 *
 *   0x0522                  FUNC_07146(mode 1)        LBX_Reload (sa_First)
 *   0x053f                  FUNC_07146(mode 2)        LBX_Reload_Next (sa_Next)
 *
 * The wrappers keep the flat-memory conventions of the callers: register or
 * caller-frame inputs that the original alternate entry would read are
 * passed as explicit arguments (or as zero when the caller never observes
 * them).
 */
#include "mom.h"

u16 OVR_ALT_00BD4(u16 a) { return FUNC_0CC84(a); }

void OVR_ALT_00974(u16 style, u16 color) {
    FUNC_0AB64(style, color, 0, 0);
}

void FUNC_009F9(u16 font_idx, u16 colors) {
    FUNC_09399(font_idx, colors);
}

void FUNC_00D4D(u16 x, u16 y, u16 str) {
    (void)FUNC_096ED(x, y, str);
}

void OVR_ALT_010EE(u16 count, u16 list) {
    FUNC_13F3E(count, list);
}

u16 FUNC_00522(u16 name, u16 entry, u16 block) {
    return FUNC_07146(name, entry, block, 1, 0, 0, 0);
}

u16 FUNC_0053F(u16 name, u16 entry, u16 block) {
    return FUNC_07146(name, entry, block, 2, 0, 0, 0);
}
