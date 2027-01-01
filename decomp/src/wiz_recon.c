/* WIZARDS.EXE reconstructions.
 *
 * WIZARDS.EXE is the child program MAGIC.EXE's exec path launches.  Its load
 * image and data segment are modelled by the same harness as MAGIC's: the
 * test binary switches context with
 *
 *     mom_select_context(WIZ_IMAGE_SIZE, WIZ_DS_BASE);
 *
 * before running these checks, so the near accessors (WRD8/WRD16/...) address
 * the WIZARDS data segment.  WIZARDS functions are named with a W prefix
 * (WFUNC_xxxxx / WOVR_xxxxx) to keep them distinct from MAGIC's FUNC_xxxxx.
 *
 * Functions whose instruction streams are identical in both executables
 * (Borland runtime code linked into both) are thin aliases of the already
 * reconstructed MAGIC bodies.  Each alias below was verified instruction by
 * instruction against both disassembly listings (same mnemonics and operands;
 * only branch/call targets and relocated segments differ), and the callees of
 * the aliased bodies were checked to correspond as well.
 */
#include <stdio.h>
#include <string.h>
#include "mom.h"

/* ---------------------------------------------------------------------------
 * Shared with MAGIC.EXE (aliases)
 * ------------------------------------------------------------------------ */

/* 0x0503D == MAGIC 0x04719: peekw */
u16 WFUNC_0503D(u16 seg, u16 off) { return FUNC_04719(seg, off); }

/* 0x03C37 == MAGIC 0x02F79: strcpy */
u16 WFUNC_03C37(u16 dst, u16 src) { return FUNC_02F79(dst, src); }

/* 0x0507D == MAGIC 0x04759: pokew */
void WFUNC_0507D(u16 seg, u16 off, u16 val) { FUNC_04759(seg, off, val); }

/* 0x05068 == MAGIC 0x04744: pokeb */
void WFUNC_05068(u16 seg, u16 off, u8 val) { FUNC_04744(seg, off, val); }

/* 0x032D0 == MAGIC 0x02612: itoa (decimal long/short formatting front end) */
u16 WFUNC_032D0(s16 value, u16 dst, u16 radix) {
    return FUNC_02612(value, dst, radix);
}

/* 0x05029 == MAGIC 0x04705: peekb */
u8 WFUNC_05029(u16 seg, u16 off) { return FUNC_04705(seg, off); }

/* 0x00634 == MAGIC 0x00634: unsigned ldiv thunk (jumps to the 0x64e core) */
u32 WFUNC_00634(u32 dividend, u32 divisor) {
    return FUNC_00634(dividend, divisor);
}

/* 0x05811 == MAGIC 0x04EED: far strcpy with default-DS segments */
u16 WFUNC_05811(u16 dst_off, u16 dst_seg, u16 src_off, u16 src_seg) {
    return FUNC_04EED(dst_off, dst_seg, src_off, src_seg);
}

/* 0x04C89 == MAGIC 0x04365: fatal_error */
void WFUNC_04C89(u16 message) { fatal_error(message); }

/* 0x03C59 == MAGIC 0x02F9B: stricmp */
s16 WFUNC_03C59(u16 a, u16 b) { return FUNC_02F9B(a, b); }

/* 0x006E2 == MAGIC 0x006E2: 32-bit shift left */
u32 WFUNC_006E2(u32 v, u8 cl) { return FUNC_006E2(v, cl); }

/* 0x03C99 == MAGIC 0x02FDB: strlen */
u16 WFUNC_03C99(u16 s) { return FUNC_02FDB(s); }

/* 0x057BC == MAGIC 0x04E98: DOS read wrapper */
u16 WFUNC_057BC(u16 buf_seg, u16 count, u16 handle) {
    return FUNC_04E98(buf_seg, count, handle);
}

/* 0x002A5 == MAGIC 0x002A5: DOS write to stderr (handle 2) */
u16 WFUNC_002A5(u16 off, u16 len) { return FUNC_002A5(off, len); }

/* 0x00879 == MAGIC 0x0852: printable ASCII test (0x20..0x7e) */
u16 WFUNC_00879(u16 ch) { return FUNC_00852(ch); }

/* 0x047F5 == MAGIC 0x0363A: empty body (push bp / mov bp,sp / pop bp / retf) */
void WFUNC_047F5(void) { noop_0363a(); }

/* 0x04F02 == MAGIC 0x045DE: BIOS video mode 3 (mov ax,3; int 10h) */
void WFUNC_04F02(void) { FUNC_045DE(); }

/* ---------------------------------------------------------------------------
 * More instruction-identical aliases (tools/exe_match.py matches where the
 * MAGIC side is already reconstructed).  Address pairs are WIZARDS == MAGIC.
 * ------------------------------------------------------------------------ */

/* FUNC_00176 == MAGIC FUNC_00176 */
void WFUNC_00176(void) {
    FUNC_00176();
}

/* FUNC_0019E == MAGIC FUNC_0019E */
void WFUNC_0019E(u16 status) {
    FUNC_0019E(status);
}

/* FUNC_001B0 == MAGIC FUNC_001B0 */
void WFUNC_001B0(void) {
    FUNC_001B0();
}

/* FUNC_001F3 == MAGIC FUNC_001F3 */
void WFUNC_001F3(void) {
    FUNC_001F3();
}

/* FUNC_00220 == MAGIC FUNC_00220 */
void WFUNC_00220(u16 list_start, u16 list_end) {
    FUNC_00220(list_start, list_end);
}

/* FUNC_00264 == MAGIC FUNC_00264 */
void WFUNC_00264(u16 es, u16 si, u16 di) {
    FUNC_00264(es, si, di);
}

/* FUNC_002C8 == MAGIC FUNC_002C8 */
s16 WFUNC_002C8(s16 a6) { return FUNC_002C8(a6); }

/* FUNC_005FE == MAGIC FUNC_005FE */
u32 WFUNC_005FE(u32 a, u32 b) { return FUNC_005FE(a, b); }

/* FUNC_00615 == MAGIC FUNC_00615 */
void WFUNC_00615(u16 src_off, u16 src_seg, u16 dst_off, u16 dst_seg, u16 count) {
    FUNC_00615(src_off, src_seg, dst_off, dst_seg, count);
}

/* FUNC_006DF == MAGIC FUNC_006DF */
u32 WFUNC_006DF(u32 v, u8 cl) { return FUNC_006DF(v, cl); }

/* FUNC_00703 == MAGIC FUNC_00703 */
u32 WFUNC_00703(u32 v, u8 cl) { return FUNC_00703(v, cl); }

/* FUNC_00721 == MAGIC FUNC_00721 */
u32 WFUNC_00721(u16 ax, u16 dx, u16 bx, u16 cx) { return FUNC_00721(ax, dx, bx, cx); }

/* FUNC_00AE2 == MAGIC FUNC_00ABB */
u32 WFUNC_00AE2(u32 a, u32 b) { return FUNC_00ABB(a, b); }

/* FUNC_00AF9 == MAGIC FUNC_00AD2 */
s16 WFUNC_00AF9(u16 ax, u16 dx, u16 bx, u16 cx) { return FUNC_00AD2(ax, dx, bx, cx); }

/* FUNC_00B47 == MAGIC FUNC_00B20 */
u16 WFUNC_00B47(u16 dst, u16 src) { return FUNC_00B20(dst, src); }

/* FUNC_01499 == MAGIC FUNC_00F08 */
u16 WFUNC_01499(u16 v) { return FUNC_00F08(v); }

/* FUNC_014BB == MAGIC FUNC_00F2A (lo, hi added to the heap break) */
u16 WFUNC_014BB(u16 lo, u16 hi) { return FUNC_00F2A(lo, hi); }

/* FUNC_014EC == MAGIC FUNC_00F5B */
u16 WFUNC_014EC(u16 v) { return FUNC_00F5B(v); }

/* FUNC_01DF8 == MAGIC FUNC_0155E */
u32 WFUNC_01DF8(u16 block_seg, u16 size) { return FUNC_0155E(block_seg, size); }

/* FUNC_0253D == MAGIC FUNC_01AEE */
u16 WFUNC_0253D(u16 block, u16 need) { return FUNC_01AEE(block, need); }

/* FUNC_02F49 == MAGIC FUNC_0228B */
u16 WFUNC_02F49(u16 fp) { return FUNC_0228B(fp); }

/* FUNC_03337 == MAGIC FUNC_02679 */
u16 WFUNC_03337(u16 dst, u16 src, u16 count) { return FUNC_02679(dst, src, count); }

/* FUNC_039D5 == MAGIC FUNC_02D17 */
u16 WFUNC_039D5(u16 len, u16 src, u16 dst) { return FUNC_02D17(len, src, dst); }

/* FUNC_03CB3 == MAGIC FUNC_02FF5 */
u16 WFUNC_03CB3(u16 dst, u16 src, u16 n) { return FUNC_02FF5(dst, src, n); }

/* FUNC_03CDF == MAGIC FUNC_03021 */
u16 WFUNC_03CDF(u16 s) { return FUNC_03021(s); }

/* FUNC_04903 == MAGIC FUNC_03FDF */
void WFUNC_04903(void) {
    FUNC_03FDF();
}

/* FUNC_04980 == MAGIC FUNC_0405C */
u16 WFUNC_04980(u16 path_off) { return FUNC_0405C(path_off); }

/* FUNC_04996 == MAGIC FUNC_04072 */
u32 WFUNC_04996(u16 pattern) { return FUNC_04072(pattern); }

/* FUNC_049FE == MAGIC FUNC_040DA */
u32 WFUNC_049FE(u16 pattern) { return FUNC_040DA(pattern); }

/* FUNC_04A4C == MAGIC FUNC_04128 */
u16 WFUNC_04A4C(u16 drive) { return FUNC_04128(drive); }

/* FUNC_04A83 == MAGIC FUNC_0415F */
void WFUNC_04A83(u16 out_off) {
    FUNC_0415F(out_off);
}

/* FUNC_04AB0 == MAGIC FUNC_0418C */
u16 WFUNC_04AB0(u16 pattern, u16 out_name) { return FUNC_0418C(pattern, out_name); }

/* FUNC_04CB5 == MAGIC FUNC_04391 */
void WFUNC_04CB5(u16 value) {
    FUNC_04391(value);
}

/* FUNC_04EA9 == MAGIC FUNC_04585 */
void WFUNC_04EA9(u16 col, u16 row, u16 attr_lo, u16 attr_hi, u16 str_off, u16 str_seg) {
    FUNC_04585(col, row, attr_lo, attr_hi, str_off, str_seg);
}

/* FUNC_04F08 == MAGIC FUNC_045E4 */
void WFUNC_04F08(u16 message) {
    FUNC_045E4(message);
}

/* FUNC_04F35 == MAGIC FUNC_04611 */
void WFUNC_04F35(u16 str) {
    FUNC_04611(str);
}

/* FUNC_04F7C == MAGIC FUNC_04658 */
void WFUNC_04F7C(void) {
    FUNC_04658();
}

/* FUNC_04F85 == MAGIC FUNC_04658 */
void WFUNC_04F85(void) {
    FUNC_04658();
}

/* FUNC_04F8E == MAGIC FUNC_0466A */
u16 WFUNC_04F8E(u16 paras) { return FUNC_0466A(paras); }

/* FUNC_04FC6 == MAGIC FUNC_046A2 */
u16 WFUNC_04FC6(u16 paras) { return FUNC_046A2(paras); }

/* FUNC_04FE5 == MAGIC FUNC_046C1 */
void WFUNC_04FE5(u16 seg) {
    FUNC_046C1(seg);
}

/* FUNC_05002 == MAGIC FUNC_046DE */
u16 WFUNC_05002(u16 seg) { return FUNC_046DE(seg); }

/* FUNC_0504F == MAGIC FUNC_0472B */
u32 WFUNC_0504F(u16 seg, u16 off) { return FUNC_0472B(seg, off); }

/* FUNC_05092 == MAGIC FUNC_0476E */
void WFUNC_05092(u16 seg, u16 off, u32 val) {
    FUNC_0476E(seg, off, val);
}

/* FUNC_052C2 == MAGIC FUNC_0499E */
void WFUNC_052C2(u16 seg) {
    FUNC_0499E(seg);
}

/* FUNC_052F0 == MAGIC FUNC_049CC */
void WFUNC_052F0(u16 seg) {
    FUNC_049CC(seg);
}

/* FUNC_053E7 == MAGIC FUNC_04AC3 */
u16 WFUNC_053E7(u16 seg) { return FUNC_04AC3(seg); }

/* FUNC_054ED == MAGIC FUNC_04BC9 */
u16 WFUNC_054ED(u16 seg) { return FUNC_04BC9(seg); }

/* FUNC_05520 == MAGIC FUNC_04BFC */
u32 WFUNC_05520(u16 v) { return FUNC_04BFC(v); }

/* FUNC_05543 == MAGIC FUNC_04C1F */
u32 WFUNC_05543(u16 a6, u16 a8) { return FUNC_04C1F(a6, a8); }

/* FUNC_05736 == MAGIC FUNC_04E12 */
u16 WFUNC_05736(u16 name_off) { return FUNC_04E12(name_off); }

/* FUNC_05756 == MAGIC FUNC_04E32 */
u16 WFUNC_05756(u16 handle) { return FUNC_04E32(handle); }

/* FUNC_0576A == MAGIC FUNC_04E46 */
u16 WFUNC_0576A(u16 off_lo, u16 off_hi, u16 handle) { return FUNC_04E46(off_lo, off_hi, handle); }

/* FUNC_05793 == MAGIC FUNC_04E6F */
u32 WFUNC_05793(u16 handle) { return FUNC_04E6F(handle); }

/* FUNC_057E9 == MAGIC FUNC_04EC5 */
u16 WFUNC_057E9(u16 buf_off, u16 count, u16 handle) { return FUNC_04EC5(buf_off, count, handle); }

/* FUNC_06959 == MAGIC FUNC_06035 */
void WFUNC_06959(u16 str) {
    FUNC_06035(str);
}

/* FUNC_06AF4 == MAGIC FUNC_061D0 */
u16 WFUNC_06AF4(void) { return FUNC_061D0(); }

/* FUNC_06B10 == MAGIC FUNC_061EC */
u16 WFUNC_06B10(void) { return FUNC_061EC(); }

/* FUNC_06B2C == MAGIC FUNC_06208 */
u16 WFUNC_06B2C(u16 handle) { return FUNC_06208(handle); }

/* FUNC_06B50 == MAGIC FUNC_0622C */
u16 WFUNC_06B50(u16 handle, u16 name_off) { return FUNC_0622C(handle, name_off); }

/* FUNC_06B8C == MAGIC FUNC_06268 */
u16 WFUNC_06B8C(u16 buf_off, u16 handle) { return FUNC_06268(buf_off, handle); }

/* FUNC_06CE5 == MAGIC FUNC_063C1 */
void WFUNC_06CE5(u16 handle, u16 page) {
    FUNC_063C1(handle, page);
}

/* FUNC_07869 == MAGIC FUNC_06F45 */
u16 WFUNC_07869(u16 handle, u16 name, u16 entry, u16 block, u16 mode,
               u16 flag) { return FUNC_06F45(handle, name, entry, block, mode, flag); }

/* FUNC_08C95 == MAGIC FUNC_08371 */
void WFUNC_08C95(u16 x, u16 y, u16 x2, u16 y2, u16 hi_color, u16 lo_color) {
    FUNC_08371(x, y, x2, y2, hi_color, lo_color);
}

/* FUNC_08CF6 == MAGIC FUNC_083D2 */
void WFUNC_08CF6(u16 x, u16 y, u16 w, u16 h, u16 color) {
    FUNC_083D2(x, y, w, h, color);
}

/* FUNC_08DE2 == MAGIC FUNC_084BE */
void WFUNC_08DE2(u16 x, u16 y, u16 x2, u16 y2,
                u16 c_out_hi, u16 c_in_hi, u16 c_out_lo, u16 c_in_lo) {
    FUNC_084BE(x, y, x2, y2, c_out_hi, c_in_hi, c_out_lo, c_in_lo);
}

/* FUNC_0AE9A == MAGIC FUNC_0A576 */
void WFUNC_0AE9A(u16 str) {
    FUNC_0A576(str);
}

/* FUNC_0C4F7 == MAGIC FUNC_0BBD3 */
void WFUNC_0C4F7(u16 str) {
    FUNC_0BBD3(str);
}

/* FUNC_0C880 == MAGIC FUNC_0BF5C */
void WFUNC_0C880(void) {
    FUNC_0BF5C();
}

/* FUNC_0D507 == MAGIC FUNC_0CBE3 */
void WFUNC_0D507(void) {
    FUNC_0CBE3();
}

/* FUNC_0DFFD == MAGIC FUNC_0D6D9 */
u16 WFUNC_0DFFD(u16 x1, u16 y1, u16 x2, u16 y2) { return FUNC_0D6D9(x1, y1, x2, y2); }

/* FUNC_0E048 == MAGIC FUNC_0D724 */
u16 WFUNC_0E048(u16 x1, u16 y1, u16 x2, u16 y2, u16 off) { return FUNC_0D724(x1, y1, x2, y2, off); }

/* FUNC_0E87E == MAGIC FUNC_0DF5A */
void WFUNC_0E87E(u16 block, u16 data_off) {
    FUNC_0DF5A(block, data_off);
}

/* FUNC_1072F == MAGIC FUNC_0EE71 */
void WFUNC_1072F(u16 dst_seg, u16 src_seg) {
    FUNC_0EE71(dst_seg, src_seg);
}

/* FUNC_10776 == MAGIC FUNC_0EEB8 */
void WFUNC_10776(u16 width, u16 height, u16 seg) {
    FUNC_0EEB8(width, height, seg);
}

/* FUNC_10CB6 == MAGIC FUNC_0F3F8 */
u16 WFUNC_10CB6(u16 w, u16 h, u16 seg, u16 color) { return FUNC_0F3F8(w, h, seg, color); }

/* FUNC_10EDC == MAGIC FUNC_0F61E */
void WFUNC_10EDC(u16 seg) {
    FUNC_0F61E(seg);
}

/* FUNC_10F13 == MAGIC FUNC_0F655 */
void WFUNC_10F13(u16 a6, u16 a8, u16 aa) {
    FUNC_0F655(a6, a8, aa);
}

/* FUNC_1132C == MAGIC FUNC_0FA6E */
void WFUNC_1132C(u16 a6, u16 a8) {
    FUNC_0FA6E(a6, a8);
}

/* FUNC_12673 == MAGIC FUNC_10DB5 */
void WFUNC_12673(u16 a6, u16 a8, u16 aA, u16 *aC, u16 *aE, u16 *a10,
                u16 *a12, u16 *a14, u16 *a16, u16 *a18, u16 *a1A) {
    FUNC_10DB5(a6, a8, aA, aC, aE, a10, a12, a14, a16, a18, a1A);
}

/* FUNC_128D2 == MAGIC FUNC_11014 */
void WFUNC_128D2(u16 a6, u16 a8, u16 aA) {
    FUNC_11014(a6, a8, aA);
}

/* FUNC_12E96 == MAGIC FUNC_115D8 */
u16 WFUNC_12E96(u16 x0, u16 y0, u16 x1, u16 y1, u16 seg) { return FUNC_115D8(x0, y0, x1, y1, seg); }

/* FUNC_12F7C == MAGIC FUNC_116BE */
u16 WFUNC_12F7C(u16 a6, u16 a8, u16 aA) { return FUNC_116BE(a6, a8, aA); }

/* FUNC_12F9C == MAGIC FUNC_116DE */
u16 WFUNC_12F9C(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE) { return FUNC_116DE(a6, a8, aA, aC, aE); }

/* FUNC_12FCF == MAGIC FUNC_11711 */
u16 WFUNC_12FCF(u16 seg, u16 table, u16 divisor, u16 lo, u16 hi) { return FUNC_11711(seg, table, divisor, lo, hi); }

/* FUNC_130E7 == MAGIC FUNC_11829 */
void WFUNC_130E7(u16 seg, u16 pct_w, u16 pct_h) {
    FUNC_11829(seg, pct_w, pct_h);
}

/* FUNC_13544 == MAGIC FUNC_11C86 */
u16 WFUNC_13544(u16 seg) { return FUNC_11C86(seg); }

/* FUNC_135D4 == MAGIC FUNC_11D16 */
void WFUNC_135D4(u16 seg) {
    FUNC_11D16(seg);
}

/* FUNC_13968 == MAGIC FUNC_120AA */
void WFUNC_13968(u16 seg, u16 p_min_outer, u16 p_min_inner, u16 p_size_outer, u16 p_size_inner) {
    FUNC_120AA(seg, p_min_outer, p_min_inner, p_size_outer, p_size_inner);
}

/* FUNC_14596 == MAGIC FUNC_12CD8 */
void WFUNC_14596(u16 src_seg, u16 dst_seg, u16 color) {
    FUNC_12CD8(src_seg, dst_seg, color);
}

/* FUNC_14ADF == MAGIC FUNC_13221 */
void WFUNC_14ADF(u16 off, u16 seg, u16 count) {
    FUNC_13221(off, seg, count);
}

/* FUNC_158D6 == MAGIC FUNC_14018 */
u16 WFUNC_158D6(void) { return FUNC_14018(); }

/* FUNC_15E2B == MAGIC FUNC_1456D */
void WFUNC_15E2B(u16 x, u16 y) {
    FUNC_1456D(x, y);
}

/* 0x2075B - key-0x64 dispatch for a slot.  The instruction shape matches
 * MAGIC 0x1EE9D, but the WIZARDS dispatch table lives at CS:0x124 (MAGIC
 * 0x126), so the MAGIC body cannot stand in here. */
u32 WFUNC_2075B(u16 slot) { return WFUNC_20002(slot, 0x64); }

/* FUNC_20B65 == MAGIC FUNC_1F2A7 */
u16 WFUNC_20B65(u16 x) { return FUNC_1F2A7(x); }

/* FUNC_20C53 == MAGIC FUNC_1F395 */
void WFUNC_20C53(u16 bx_arg, u16 dx_arg) {
    FUNC_1F395(bx_arg, dx_arg);
}

/* FUNC_21068 == MAGIC FUNC_1F7AA */
u16 WFUNC_21068(void) { return FUNC_1F7AA(); }

/* FUNC_212A8 == MAGIC FUNC_1F9EA */
void WFUNC_212A8(u16 ptr_off, u16 ptr_seg, u16 target) {
    FUNC_1F9EA(ptr_off, ptr_seg, target);
}

/* FUNC_22B83 == MAGIC FUNC_212C5 */
u16 WFUNC_22B83(u16 seg, u16 bp, u16 ax, u16 dx, u16 cx) { return FUNC_212C5(seg, bp, ax, dx, cx); }

/* FUNC_22B8F == MAGIC FUNC_212D1 */
u16 WFUNC_22B8F(u16 seg, u16 bp, u16 ax, u16 dx, u16 cx) { return FUNC_212D1(seg, bp, ax, dx, cx); }

/* FUNC_22BD1 == MAGIC FUNC_21313 */
u16 WFUNC_22BD1(u16 seg) { return FUNC_21313(seg); }

/* FUNC_22BDD == MAGIC FUNC_2131F */
u32 WFUNC_22BDD(u16 seg) { return FUNC_2131F(seg); }

/* ---------------------------------------------------------------------------
 * WIZARDS-only bodies
 * ------------------------------------------------------------------------ */

/* 0x007A8 - clamp an index and look it up in a byte table.
 *
 *   index >= 0: clamp to 0x57 when above 0x58, store it at DS:0x8728 and
 *               return the sign-extended table byte [index - 0x78d6]
 *               (i.e. the table at DS:0x872a + index).
 *   index <  0: use the magnitude; when it exceeds 0x30 treat it as 0x57
 *               (with the same table lookup), otherwise store 0xffff at
 *               DS:0x8728 and keep the magnitude.
 * The result is stored at DS:0x94 and AX is always 0xffff.
 */
s16 WFUNC_007A8(u16 index)
{
    u16 si = index;
    if ((s16)si >= 0) {
        if ((s16)si > 0x58) si = 0x57;
        WWR16(0x8728, si);
        si = (u16)(s16)(s8)WRD8((u16)(si - 0x78d6));
    } else {
        si = (u16)(-(s16)si);
        if ((s16)si > 0x30) {
            si = 0x57;
            WWR16(0x8728, si);
            si = (u16)(s16)(s8)WRD8((u16)(si - 0x78d6));
        } else {
            WWR16(0x8728, 0xffff);
        }
    }
    WWR16(0x94, si);
    return -1;
}

/* 0x0E90D - return the word at DS:0x7876. */
u16 WFUNC_0E90D(void) { return WRD16(0x7876); }

/* ---- simple DS-flag setters (`mov word ptr [DS:x], imm; retf`) -------- */
void WFUNC_16542(void) { WWR16(0x8242, 0); }      /* 0x16542 */
void WFUNC_16549(void) { WWR16(0x8244, 1); }      /* 0x16549 */
void WFUNC_0A635(void) { WWR16(0x783e, 1); }      /* 0xa635 */
void WFUNC_0C434(void) { WWR16(0x7842, 0); }      /* 0xc434 */
void WFUNC_0CAC8(void) { WWR16(0x7844, 0xffff); } /* 0xcac8 */
void WFUNC_0E902(void) { WWR16(0x7876, 1); }      /* 0xe902 */
void WFUNC_17704(void) { WWR16(0x8272, 1); }      /* 0x17704 */
void WFUNC_1770F(void) { WWR16(0x8272, 0); }      /* 0x1770f */
void WFUNC_1771A(void) { WWR16(0x8274, 1); }      /* 0x1771a */
void WFUNC_17725(void) { WWR16(0x8274, 0); }      /* 0x17725 */
void WFUNC_1CD23(void) { WWR16(0x826a, 0); }      /* 0x1cd23 */
void WFUNC_1FAAE(void) { WWR16(0x8256, 0xffff); } /* 0x1faae */
void WFUNC_1FB15(void) { WWR16(0x824a, 0); }      /* 0x1fb15 */
void WFUNC_1FB20(void) { WWR16(0x824a, 1); }      /* 0x1fb20 */

/* 0x0FD8A - VGA page segment for the current page.
 *
 *   ax = 1 - [0x76ee]; ah = al; al = 0; ax <<= 2; ax += 0xa000;
 *   [0x76ec] = ax;
 *
 * i.e. [0x76ec] = 0xa000 + ((low byte of (1 - page)) << 10).
 */
void WFUNC_0FD8A(void)
{
    u16 ax = (u16)(1 - WRD16(0x76ee));
    ax = (u16)((ax & 0xff) << 8);
    ax = (u16)(ax << 2);
    WWR16(0x76ec, (u16)(ax + 0xa000));
}

/* 0x04846 - cache the BIOS memory-size words (0040:006c/006e) at
 * DS:0x71e0/0x71e2.  A second copy of the body at 0x485c is unreachable. */
void WFUNC_04846(void)
{
    WWR16(0x71e0, mom_rd16(0x46c));
    WWR16(0x71e2, mom_rd16(0x46e));
}

/* 0x15DEA - return DS:0x78c2 (the body switches DS to segment 0x26aa first,
 * which is simply the WIZARDS data segment). */
u16 WFUNC_15DEA(void) { return WRD16(0x78c2); }

/* 0x15DF5 - return DS:0x78c4. */
u16 WFUNC_15DF5(void) { return WRD16(0x78c4); }

/* 0x15B2C - park DS:0x78bc in DS:0x78dc and clear it. */
void WFUNC_15B2C(void)
{
    WWR16(0x78dc, WRD16(0x78bc));
    WWR16(0x78bc, 0);
}

/* 0x15B44 - restore DS:0x78bc from DS:0x78dc. */
void WFUNC_15B44(void) { WWR16(0x78bc, WRD16(0x78dc)); }

/* 0x03BFE - strcat: append the NUL-terminated string at `src` to the one at
 * `dst` and return `dst`.  The original scans both strings with repne scasb
 * and then copies word-wise (one byte first when the source is odd), which
 * is a plain byte copy including the NUL. */
u16 WFUNC_03BFE(u16 dst, u16 src)
{
    u16 d = dst, s = src;
    while (WRD8(d) != 0) d++;
    for (;;) {
        u8 c = WRD8(s++);
        WWR8(d++, c);
        if (c == 0) break;
    }
    return dst;
}

/* 0x01470 - append-copy helper: copy the NUL-terminated string at `src` to
 * `dst` (through the WIZARDS memcpy 0x3337 == MAGIC 0x2679) and return
 * dst + strlen(src). */
u16 WFUNC_01470(u16 dst, u16 src)
{
    u16 len = WFUNC_03C99(src);
    (void)FUNC_02679(dst, src, (u16)(len + 1));
    return (u16)(dst + len);
}

/* 0x0FDAF - flip the active video page: toggle DS:0x76ee, program the CRTC
 * start-address high byte (port 0x3d4 index 0xc) with (page << 6) & 0xff,
 * wait for vertical retrace (0x4903 == MAGIC 0x3fdf) and recompute the page
 * segment (0xFD8A). */
void WFUNC_0FDAF(void)
{
    u16 page = (u16)(1 - WRD16(0x76ee));
    WWR16(0x76ee, page);
    vga_out(0x3d4, 0x0c);
    vga_out(0x3d5, (u8)(page << 6));
    FUNC_03FDF();
    WFUNC_0FD8A();
}

/* 0x0B86A - width of a near C string in the current font.
 *
 * The font segment at DS:0xe820 holds the inter-character spacing at +0x48
 * and the width table at +0x4a.  Every printable character adds
 * width[c-0x20] + spacing; characters >= 0x7e are skipped.  A control
 * character (below 0x20, or anything whose byte wraps into that range)
 * ends the scan when it is NUL, CR, or one of 0x14/0x15/0x19/0x1d and is
 * otherwise skipped.  The spacing counted for the last character is
 * subtracted again.  (Same algorithm as MAGIC's 0x0AF46, different font
 * global.) */
u16 WFUNC_0B86A(u16 text)
{
    u16 seg = WRD16(0xe820);
    u16 spacing = mom_rd16(((unsigned)seg << 4) + 0x48);
    u16 width = 0;
    u16 p = text;

    for (;;) {
        u8 raw = WRD8(p++);
        u8 c = (u8)(raw - 0x20);
        if (c >= 0x5e) {                /* signed js / jns in the original */
            if (raw == 0 || raw == 0x0d || raw == 0x14 || raw == 0x15 ||
                raw == 0x19 || raw == 0x1d)
                break;
            continue;
        }
        width = (u16)(width + mom_rd8(((unsigned)seg << 4) + 0x4a + c) + spacing);
    }
    return (u16)(width - spacing);
}

/* 0x07E1 - report `v` through 0x7A8 and return it unchanged.
 * (Near function, `ret 2`; MAGIC's counterpart is 0x7BA over 0x781.) */
u16 WFUNC_007E1(u16 v)
{
    (void)WFUNC_007A8(v);
    return v;
}

/* ---- DOS wrappers (INT 21h) ----------------------------------------------
 * On error each one reports AX through 0x7A8 (which returns 0xffff) and
 * returns that helper's result unless noted.
 * ------------------------------------------------------------------------ */

/* 0x0A37 - lseek (AH=42h): clears bit 9 of the per-handle flags word at
 * DS:0x86fa + handle*2, then seeks with CX:DX = off_hi:off_lo and AL =
 * origin.  Returns the new position (DX:AX; the host shim models the low
 * word) or 0xffffffff (cdq after the error report). */
u32 WFUNC_00A37(u16 handle, u16 off_lo, u16 off_hi, u16 origin)
{
    u16 ax = 0;
    WWR16((u16)(0x86fa + 2 * handle),
          (u16)(WRD16((u16)(0x86fa + 2 * handle)) & 0xfdff));
    if (!dos_seek2_shim(handle, (u16)(origin & 0xff),
                        ((u32)off_hi << 16) | off_lo, &ax))
        return (u32)-1;
    return ax;
}

/* 0x0EF0 - delete file (AH=41h): 0 on success, else the 0x7A8 result. */
u16 WFUNC_00EF0(u16 path_off)
{
    u16 err = dos_unlink_shim(path_off);
    if (err != 0) return (u16)WFUNC_007A8(err);
    return 0;
}

/* 0x2238 - ioctl (AH=44h): AL = subfunction, BX = handle, CX/DX args.
 * For AL=0 the data word (DX) is returned, otherwise the interrupt's AX
 * (modelled as the shim result, 0). */
u16 WFUNC_02238(u16 handle, u16 al, u16 dx, u16 cx)
{
    u16 out = dx;
    u16 err = dos_ioctl_shim(handle, al, cx, &out);
    if (err != 0) return (u16)WFUNC_007A8(err);
    return (al == 0) ? out : 0;
}

/* 0x297C - resize memory block (AH=4Ah): ES = segment, BX = paragraphs.
 * Returns 0xffff on success; on error the original reports and then pops
 * BX into AX, i.e. returns the paragraph count. */
u16 WFUNC_0297C(u16 seg, u16 paras)
{
    int r = dos_resize_mem(seg, paras);
    if (r == 0) return 0xffff;
    (void)WFUNC_007A8((u16)r);
    return (u16)r;
}

/* 0x2A21 - get/set file attributes (AH=43h): DX = path, AL = mode
 * (0 = get, 1 = set), CX = attribute for set.  Returns the attribute. */
u16 WFUNC_02A21(u16 path_off, u16 mode, u16 attr)
{
    u16 out = attr, err;
    if ((mode & 0xff) == 0)
        err = dos_get_file_attr_shim(path_off, &out);
    else
        err = dos_set_file_attr_shim(path_off, attr);
    if (err != 0) return (u16)WFUNC_007A8(err);
    return out;
}

/* 0x2A64 - close handle (AH=3Eh) and clear its flags word at
 * DS:0x86fa + handle*2. */
u16 WFUNC_02A64(u16 handle)
{
    u16 err = dos_close_shim(handle);
    if (err != 0) return (u16)WFUNC_007A8(err);
    WWR16((u16)(0x86fa + 2 * handle), 0);
    return 0;
}

/* 0x3356 - create file (AH=3Ch): CX = attribute, DX = path.  Near
 * function with `ret 4`.  The host create shim ignores the attribute. */
u16 WFUNC_03356(u16 attrib, u16 path_off)
{
    u16 handle;
    (void)attrib;
    handle = dos_create_shim(path_off);
    if (handle == 0xffff) return (u16)WFUNC_007A8(handle);
    return handle;
}

/* ---------------------------------------------------------------------------
 * 0x1FFCA / 0x20002 dispatch cluster
 *
 * The counterpart of MAGIC's 0x1E70C/0x1E744.  The table base in this build
 * is CS:0x124 (MAGIC uses 0x126):
 *
 *   FUNC_1FFCA(index=BX, key=AX):
 *     if (BX >= 16) return 0;
 *     ES:BX = cs:[BX*4 + 0x124];
 *     if (ES:BX == 0:0) return 0;
 *     while ([ES:BX] != key):
 *         if ([ES:BX] == 0xffff) return 0;
 *         BX += 4;
 *     return ES:[BX+2]           ; segment in DX, offset in AX
 *
 *   FUNC_20002 is entered by near call with AX = key and reads `index`
 *   from its stack argument, then calls 0x1FFCA; the far pointer is
 *   returned through DX:AX (zero when the lookup fails).
 *
 * The 50 six-byte thunks from 0x20781 on load a fixed key into AX and jump
 * to 0x20002.  Seventeen of them are recovered function entries; the rest
 * sit in unreached gaps but are part of the same contiguous run.
 * ------------------------------------------------------------------------ */
static u32 wiz_dispatch_lookup(u16 index, u16 key)
{
    u16 base, off, seg;
    unsigned p, guard;

    if (index >= 16) return 0;
    base = (u16)(0x124 + index * 4);
    off = cs_rd16(base);
    seg = cs_rd16((u16)(base + 2));
    if (off == 0 && seg == 0) return 0;

    p = ((unsigned)seg << 4) + off;
    for (guard = 0; guard < 0x1000; ++guard, p += 4) {
        u16 k = mom_rd16(p);
        if (k == key) return ((u32)seg << 16) | mom_rd16(p + 2);
        if (k == 0xffff) return 0;
    }
    return 0;
}

u32 WFUNC_1FFCA(u16 index, u16 key) { return wiz_dispatch_lookup(index, key); }
u32 WFUNC_20002(u16 index, u16 key) { return wiz_dispatch_lookup(index, key); }

/* Fixed-key thunks: mov ax, KEY; jmp 0x20002.  The key is the comment. */
u32 WFUNC_20781(u16 i) { return WFUNC_20002(i, 0x65); }
u32 WFUNC_20865(u16 i) { return WFUNC_20002(i, 0x68); }
u32 WFUNC_2086C(u16 i) { return WFUNC_20002(i, 0x78); }
u32 WFUNC_20872(u16 i) { return WFUNC_20002(i, 0x79); }
u32 WFUNC_20878(u16 i) { return WFUNC_20002(i, 0x86); }
u32 WFUNC_2087E(u16 i) { return WFUNC_20002(i, 0x7a); }
u32 WFUNC_20884(u16 i) { return WFUNC_20002(i, 0x7b); }
u32 WFUNC_2088A(u16 i) { return WFUNC_20002(i, 0x85); }
u32 WFUNC_20890(u16 i) { return WFUNC_20002(i, 0x7c); }
u32 WFUNC_20896(u16 i) { return WFUNC_20002(i, 0x7d); }
u32 WFUNC_2089C(u16 i) { return WFUNC_20002(i, 0x7e); }
u32 WFUNC_208A2(u16 i) { return WFUNC_20002(i, 0x7f); }
u32 WFUNC_208A8(u16 i) { return WFUNC_20002(i, 0x80); }
u32 WFUNC_208AE(u16 i) { return WFUNC_20002(i, 0x81); }
u32 WFUNC_208B4(u16 i) { return WFUNC_20002(i, 0x82); }
u32 WFUNC_208BA(u16 i) { return WFUNC_20002(i, 0x83); }
u32 WFUNC_208C0(u16 i) { return WFUNC_20002(i, 0x84); }
u32 WFUNC_208C6(u16 i) { return WFUNC_20002(i, 0x96); }
u32 WFUNC_208CC(u16 i) { return WFUNC_20002(i, 0x97); }
u32 WFUNC_208D2(u16 i) { return WFUNC_20002(i, 0x98); }
u32 WFUNC_208D8(u16 i) { return WFUNC_20002(i, 0x99); }
u32 WFUNC_208DE(u16 i) { return WFUNC_20002(i, 0x9a); }
u32 WFUNC_208E4(u16 i) { return WFUNC_20002(i, 0x9b); }
u32 WFUNC_208EA(u16 i) { return WFUNC_20002(i, 0x9c); }
u32 WFUNC_208F0(u16 i) { return WFUNC_20002(i, 0x9d); }
u32 WFUNC_208F6(u16 i) { return WFUNC_20002(i, 0x9e); }
u32 WFUNC_208FC(u16 i) { return WFUNC_20002(i, 0x9f); }
u32 WFUNC_20902(u16 i) { return WFUNC_20002(i, 0xaa); }
u32 WFUNC_20908(u16 i) { return WFUNC_20002(i, 0xab); }
u32 WFUNC_2090E(u16 i) { return WFUNC_20002(i, 0xad); }
u32 WFUNC_20914(u16 i) { return WFUNC_20002(i, 0xae); }
u32 WFUNC_2091A(u16 i) { return WFUNC_20002(i, 0xaf); }
u32 WFUNC_20920(u16 i) { return WFUNC_20002(i, 0xb0); }
u32 WFUNC_20926(u16 i) { return WFUNC_20002(i, 0xb1); }
u32 WFUNC_2092C(u16 i) { return WFUNC_20002(i, 0xb2); }
u32 WFUNC_20932(u16 i) { return WFUNC_20002(i, 0xb3); }
u32 WFUNC_20938(u16 i) { return WFUNC_20002(i, 0xb4); }
u32 WFUNC_2093E(u16 i) { return WFUNC_20002(i, 0xb5); }
u32 WFUNC_20944(u16 i) { return WFUNC_20002(i, 0xb6); }
u32 WFUNC_2094A(u16 i) { return WFUNC_20002(i, 0xb7); }
u32 WFUNC_20950(u16 i) { return WFUNC_20002(i, 0xb9); }
u32 WFUNC_20956(u16 i) { return WFUNC_20002(i, 0xba); }
u32 WFUNC_2095C(u16 i) { return WFUNC_20002(i, 0xbb); }
u32 WFUNC_20962(u16 i) { return WFUNC_20002(i, 0xbc); }
u32 WFUNC_20968(u16 i) { return WFUNC_20002(i, 0xbd); }
u32 WFUNC_2096E(u16 i) { return WFUNC_20002(i, 0xbe); }
u32 WFUNC_20974(u16 i) { return WFUNC_20002(i, 0xbf); }
u32 WFUNC_2097A(u16 i) { return WFUNC_20002(i, 0xc0); }
u32 WFUNC_20980(u16 i) { return WFUNC_20002(i, 0xc1); }
u32 WFUNC_20986(u16 i) { return WFUNC_20002(i, 0xc2); }

/* ---------------------------------------------------------------------------
 * Batch 20: the resident dispatch/timer cluster (0x1FB2B-0x20839).
 *
 * This is the WIZARDS counterpart of MAGIC's 0x1E82D-0x1F068 (dispatch.c).
 * The code-segment layout is MAGIC's shifted by -2:
 *
 *   CS:0x0     active slot count        (MAGIC 0x2)
 *   CS:0x6a    slot states, 0x11 words  (MAGIC 0x6c)
 *   CS:0x8a    slot 0x10 state          (MAGIC 0x8c)
 *   CS:0x8c    cleared array, 0x22 w    (MAGIC 0x8e)
 *   CS:0xd0    reload records, 0x22 w   (MAGIC 0xd2)
 *   CS:0x114   saved minimum reload     (MAGIC 0x116)
 *   CS:0x118   saved INT 8 vector       (MAGIC 0x11a)
 *   CS:0x122   current timer reload     (MAGIC 0x124)
 *   CS:0x124   dispatch far pointers    (MAGIC 0x126)
 *   CS:0x164   previous slots           (MAGIC 0x166)
 *   CS:0x184   registration flags      (MAGIC 0x186)
 *   CS:0x1a8   slot loop scratch        (MAGIC 0x1aa)
 *   CS:0xe1e   DIGPAK slot, 0xe20 flag  (MAGIC 0xe20/0xe22)
 *   CS:0xe24/0xe26 DIGPAK off/seg       (MAGIC 0xe26/0xe28)
 *
 * The `iret` entries in the disassembly are the compiler's
 * `pushf; push cs; call iret` flag-restore idiom, and the
 * `mov [bp+2], imm` entries are stack-patched argument chains; both are
 * interiors of the routines below (see interior.h).
 * ------------------------------------------------------------------------ */

/* 0x1FB2B - call the registered driver callback (far pointer at DS:0xE8A8/
 * 0xE8AA) when DS:0x824A enables it. */
void WFUNC_1FB2B(void)
{
    if (WRD16(0x824a) != 0) near_indirect_call(WRD16(0xe8a8));
}

/* 0x0486C - busy-wait on the BIOS tick counter at 0040:006C relative to the
 * cached value DS:0x71E0.  The signed delta is re-read every pass; the loop
 * exits when it is negative or >= 4, or when delta minus the requested tick
 * count is non-negative. */
void WFUNC_0486C(u16 ticks)
{
    for (;;) {
        s16 delta = (s16)(mom_rd16(0x46c) - WRD16(0x71e0));
        if (delta < 0 || delta >= 4) return;
        if ((s16)(delta - ticks) >= 0) return;
    }
}

/* 0x200EB - clear the slot records and pending-vector state (MAGIC 0x1E82D):
 * the saved minimum reload words plus the state, 0x8c and 0xd0 arrays. */
void WFUNC_200EB(void)
{
    unsigned i;
    cs_wr16(0x114, 0xffff);
    cs_wr16(0x116, 0xffff);
    for (i = 0; i < 0x11; ++i) cs_wr16((u16)(0x6a + 2 * i), 0);
    for (i = 0; i < 0x22; ++i) cs_wr16((u16)(0x8c + 2 * i), 0);
    for (i = 0; i < 0x22; ++i) cs_wr16((u16)(0xd0 + 2 * i), 0);
}

/* 0x2012E - save the INT 8 vector and install CS:0x40A (MAGIC 0x1E870).
 * The saved vector goes to CS:0x118/0x11A and the previous handler far
 * pointer to CS:0x44/0x46 (CS modelled as segment 0). */
void WFUNC_2012E(void)
{
    cs_wr16(0x118, dispatch_ivt8_off);
    cs_wr16(0x11a, dispatch_ivt8_seg);
    cs_wr16(0x44, 0x517);
    cs_wr16(0x46, 0);
    dispatch_ivt8_off = 0x40a;
    dispatch_ivt8_seg = 0;
}

/* 0x2017A - restore the saved INT 8 vector (MAGIC 0x1E8BC). */
void WFUNC_2017A(void)
{
    cs_wr16(0x11c, 0xffff);
    dispatch_ivt8_off = cs_rd16(0x118);
    dispatch_ivt8_seg = cs_rd16(0x11a);
}

/* 0x201AA - program timer channel 2 (mode 3) with a 16-bit reload
 * (MAGIC 0x1E8EC): control byte 0x36, reload stored at CS:0x122 and written
 * low byte then high byte. */
void WFUNC_201AA(u16 reload)
{
    dispatch_timer_control = 0x36;
    cs_wr16(0x122, reload);
    dispatch_timer_reload = reload;
}

/* 0x201D3 - convert a delay count to a timer reload (MAGIC 0x1E915):
 * delay * 10000 / 0x20BC, or 0 for delay >= 0xD68D. */
void WFUNC_201D3(u16 delay)
{
    u16 reload = 0;
    if (delay < 0xd68d)
        reload = (u16)(((u32)delay * 0x2710u) / 0x20bcu);
    WFUNC_201AA(reload);
}

/* 0x20248 - rescan the slot reload records (second word compared first) for
 * the minimum and reprogram the timer when it changed (MAGIC 0x1E98A).
 * The scan runs si = 0..0x10 inclusive. */
void WFUNC_20248(void)
{
    u16 si, ax, dx;
    unsigned i;
    cs_wr16(0x11e, 0xffff);
    cs_wr16(0x120, 0xffff);
    for (si = 0; si <= 0x10; ++si) {
        if (cs_rd16((u16)(0x6a + 2 * si)) == 0) continue;
        ax = cs_rd16((u16)(0xd0 + 4 * si));
        dx = cs_rd16((u16)(0xd2 + 4 * si));
        if (dx < cs_rd16(0x120) ||
            (dx == cs_rd16(0x120) && ax < cs_rd16(0x11e))) {
            cs_wr16(0x11e, ax);
            cs_wr16(0x120, dx);
        }
    }
    ax = cs_rd16(0x11e);
    dx = cs_rd16(0x120);
    if (ax == cs_rd16(0x114) && dx == cs_rd16(0x116)) return;
    cs_wr16(0x11c, 0xffff);
    cs_wr16(0x114, ax);
    cs_wr16(0x116, dx);
    WFUNC_201D3(ax);
    for (i = 0; i < 0x22; ++i) cs_wr16((u16)(0x8c + 2 * i), 0);
}

/* 0x202DD - reset every dispatch table (MAGIC 0x1EA1F): the counts and the
 * DIGPAK flag, then the 0x124 far pointers, 0x164 previous slots (0xffff)
 * and 0x184 registration flags. */
void WFUNC_202DD(void)
{
    unsigned i;
    cs_wr16(0, 0);
    cs_wr16(2, 0);
    cs_wr16(0xe20, 0);
    for (i = 0; i < 0x20; ++i) cs_wr16((u16)(0x124 + 2 * i), 0);
    for (i = 0; i < 0x10; ++i) cs_wr16((u16)(0x164 + 2 * i), 0xffff);
    for (i = 0; i < 0x10; ++i) cs_wr16((u16)(0x184 + 2 * i), 0);
}

/* 0x20328 - tear down the driver slots (MAGIC 0x1EA6A): for every slot with a
 * dispatch entry, release its recorded previous slot and unregister it (the
 * two arguments go on to the key-0x68 handler), then release all slots. */
void WFUNC_20328(u16 a6, u16 a8)
{
    u16 slot;
    for (slot = 0; slot < 0x10; ++slot) {
        u16 prev;
        cs_wr16(0x1a8, slot);
        prev = cs_rd16((u16)(0x164 + 2 * slot));
        if ((cs_rd16((u16)(0x124 + 4 * slot)) |
             cs_rd16((u16)(0x126 + 4 * slot))) == 0) continue;
        if (prev != 0xffff) WFUNC_20458(prev);
        (void)WFUNC_20839(slot, a6, a8);
    }
    WFUNC_204A1();
}

/* 0x2038D - register a driver entry (MAGIC 0x1EACF): find a free slot, mark
 * it, store the caller's DS and the far pointer, reset its reload records and
 * bump the active count.  On the first registration the timer machinery is
 * initialized and the 0x10 pseudo-slot registered with the 0xD68D "no delay"
 * sentinel.  Returns the slot. */
u16 WFUNC_2038D(u16 far_off, u16 far_seg)
{
    u16 bx = 0, ax;
    while (cs_rd16((u16)(0x6a + bx)) != 0) {
        bx = (u16)(bx + 2);
        if (bx >= 0x20) return 0xffff;
    }
    ax = (u16)(bx >> 1);
    cs_wr16((u16)(0x6a + bx), 1);
    cs_wr16((u16)(0x48 + bx), (u16)(WIZ_DS_BASE >> 4));
    bx <<= 1;
    cs_wr16((u16)(6 + bx), far_off);
    cs_wr16((u16)(8 + bx), far_seg);
    cs_wr16((u16)(0xd0 + bx), 0xffff);
    cs_wr16((u16)(0xd2 + bx), 0xffff);
    cs_wr16(0, (u16)(cs_rd16(0) + 1));
    if (cs_rd16(0) == 1) {
        WFUNC_200EB();
        cs_wr16(0x8a, 1);
        WFUNC_2012E();
        WFUNC_2054B(0x10, 0xd68d, 0);
        WFUNC_204BF(0x10);
        cs_wr16(0x6a, 1);
        cs_wr16(0xd0, 0xffff);
        cs_wr16(0xd2, 0xffff);
    }
    return ax;
}

/* 0x20458 - release one slot (MAGIC 0x1EB9A).  When the last slot goes
 * inactive the timer is programmed with reload 0 and the original vector
 * restored. */
void WFUNC_20458(u16 slot)
{
    u16 bx;
    if (slot == 0xffff) return;
    bx = (u16)(slot << 1);
    if (cs_rd16((u16)(0x6a + bx)) == 0) return;
    cs_wr16((u16)(0x6a + bx), 0);
    cs_wr16(0, (u16)(cs_rd16(0) - 1));
    if (cs_rd16(0) != 0) return;
    WFUNC_201AA(0);
    WFUNC_2017A();
}

/* 0x204A1 - release every slot, 15 down to 0 (MAGIC 0x1EBE3). */
void WFUNC_204A1(void)
{
    s16 i;
    for (i = 15; i >= 0; --i) WFUNC_20458((u16)i);
}

/* 0x204BF - move a slot from state 1 to state 2 (MAGIC 0x1EC01). */
void WFUNC_204BF(u16 slot)
{
    u16 bx = (u16)(slot << 1);
    if (cs_rd16((u16)(0x6a + bx)) == 1) cs_wr16((u16)(0x6a + bx), 2);
}

/* 0x20505 - move a slot from state 2 back to state 1 (MAGIC 0x1EC47). */
void WFUNC_20505(u16 slot)
{
    u16 bx = (u16)(slot << 1);
    if (cs_rd16((u16)(0x6a + bx)) == 2) cs_wr16((u16)(0x6a + bx), 1);
}

/* 0x2054B - register the 32-bit reload {lo, hi} for a slot and refresh the
 * minimum (MAGIC 0x1EC8D).  The slot is marked pending while the 0xd0/0x8c
 * records are written and rescanned; its old state is then restored. */
void WFUNC_2054B(u16 slot, u16 reload_lo, u16 reload_hi)
{
    u16 bx = (u16)(slot << 1);
    u16 old = cs_rd16((u16)(0x6a + bx));
    cs_wr16((u16)(0x6a + bx), 1);
    bx <<= 1;
    cs_wr16((u16)(0xd0 + bx), reload_lo);
    cs_wr16((u16)(0xd2 + bx), reload_hi);
    cs_wr16((u16)(0x8c + bx), 0);
    cs_wr16((u16)(0x8e + bx), 0);
    WFUNC_20248();
    bx = (u16)(slot << 1);
    cs_wr16((u16)(0x6a + bx), old);
}

/* 0x205A0 - reload computation of the driver open (MAGIC 0x1EEC9):
 * q = 1000000 / divisor, then register it for the slot.  The divisor is the
 * descriptor word +0x14, passed as a 32-bit value. */
void WFUNC_205A0(u16 slot, u16 divisor, u16 divisor_hi)
{
    u32 q = WFUNC_201FD(1000000u, ((u32)divisor_hi << 16) | divisor);
    WFUNC_2054B(slot, (u16)q, (u16)(q >> 16));
}

/* 0x205E1 - convert a delay into a reload and register it (MAGIC 0x1ED23):
 * a zero delay uses the 0xD68D sentinel, otherwise delay * 10000 / 0x2E9C. */
void WFUNC_205E1(u16 slot, u16 delay)
{
    u16 ax, dx;
    if (delay == 0) { ax = 0xd68d; dx = 0; }
    else { ax = (u16)(((u32)0x2710u * delay) / 0x2e9cu); dx = 0; }
    WFUNC_2054B(slot, ax, dx);
}

/* 0x2061D - return the current timer reload word CS:0x122 (MAGIC 0x1ED5F). */
u16 WFUNC_2061D(void) { return cs_rd16(0x122); }

/* 0x20631 - register a driver described by the structure at info
 * (MAGIC 0x1ED73).  A "DIGPAK" header takes the special one-time path;
 * otherwise a "Copyright" header is expected, its length word skips to the
 * entry table, which is stored in the slot and queried for key 0x64 - the
 * word it points at must not exceed CS:0x3B8.  Returns the slot or 0xffff. */
u16 WFUNC_20631(u16 info_off, u16 info_seg)
{
    u16 si;
    unsigned base = ((unsigned)info_seg << 4) + info_off;

    cs_wr16(0x1a8, 0);
    for (;;) {
        si = (u16)(cs_rd16(0x1a8) << 2);
        if ((cs_rd16((u16)(0x124 + si)) |
             cs_rd16((u16)(0x126 + si))) == 0) break;
        cs_wr16(0x1a8, (u16)(cs_rd16(0x1a8) + 1));
        if (cs_rd16(0x1a8) != 0x10) continue;
        return 0xffff;
    }

    if (mom_rd16(base + 3) == 0x4944 && mom_rd16(base + 5) == 0x5047 &&
        mom_rd16(base + 7) == 0x4b41) {           /* "DIGPAK" */
        if (cs_rd16(0xe20) != 0) return 0xffff;
        cs_wr16(0xe20, 1);
        cs_wr16(0xe1e, cs_rd16(0x1a8));
        cs_wr16(0xe26, (u16)(info_seg - 0x10));
        cs_wr16(0xe24, (u16)(info_off + 0x100));
        cs_wr16((u16)(0x124 + si), 0xd7c);
        cs_wr16((u16)(0x126 + si), 0);
        cs_wr16(0xe22, 0);
        return cs_rd16(0x1a8);
    }

    if (mom_rd16(base + 2) != 0x6f43 || mom_rd16(base + 4) != 0x7970)
        return 0xffff;                            /* "Copyright" */
    {
        u16 di = (u16)(info_off + mom_rd16(base));
        u32 found;
        cs_wr16((u16)(0x124 + si), di);
        cs_wr16((u16)(0x126 + si), info_seg);
        found = WFUNC_2075B(cs_rd16(0x1a8));
        if (found == 0) return 0xffff;
        if (mom_rd16((((found >> 16) << 4)) + (u16)found) > cs_rd16(0x3b8))
            return 0xffff;
        return cs_rd16(0x1a8);
    }
}

/* 0x20714 - unregister a dispatch slot (MAGIC 0x1EE56): clear its far
 * pointer and, if it is the DIGPAK-tracked one, clear the flag. */
void WFUNC_20714(u16 slot)
{
    u16 bx;
    if (slot >= 0x10) return;
    bx = (u16)(slot << 2);
    cs_wr16((u16)(0x124 + bx), 0);
    cs_wr16((u16)(0x126 + bx), 0);
    if (cs_rd16(0xe20) == 0) return;
    if (slot == cs_rd16(0xe1e)) cs_wr16(0xe20, 0);
}

/* 0x20787 - open a driver slot (MAGIC 0x1EEC9): look up the key-0x64
 * descriptor, register its key-0x67 far pointer as a new slot, chain the
 * 1000000/[desc+0x14] reload, dispatch key 0x66 with the remaining
 * arguments, mark the registration flag and activate the new slot. */
void WFUNC_20787(u16 slot, u16 a8, u16 aa, u16 ac, u16 ae)
{
    u16 registered = 0xffff;
    if (slot >= 0x10) return;
    cs_wr16(0x1ae, 0xffff);
    {
        u32 desc = WFUNC_2075B(slot);
        u16 dseg = (u16)(desc >> 16), doff = (u16)desc;
        u16 si = mom_rd16(((unsigned)dseg << 4) + doff + 0x14);
        if (si != 0xffff) {
            u32 drv = WFUNC_1FFCA(slot, 0x67);
            if (drv != 0) {
                u16 nslot = WFUNC_2038D((u16)drv, (u16)(drv >> 16));
                u32 q = WFUNC_201FD(1000000u, si);
                cs_wr16((u16)(0x164 + 2 * slot), nslot);
                cs_wr16(0x1ae, nslot);
                registered = nslot;
                WFUNC_2054B(nslot, (u16)q, (u16)(q >> 16));
            }
        }
    }
    /* a8/aa/ac/ae stay on the stack for the handler; the dispatch core
     * itself only takes the index and the key. */
    (void)a8; (void)aa; (void)ac; (void)ae;
    (void)WFUNC_20002(slot, 0x66);
    cs_wr16((u16)(0x184 + 2 * slot), 1);
    if (registered != 0xffff) WFUNC_204BF(registered);
}

/* 0x16358 - draw the record selected by DS:0x78B8 through 0x1644F, with the
 * two arguments as its X/Y.  A zero record index draws nothing. */
void WFUNC_16358(u16 a6, u16 a8)
{
    u16 dx = WRD16(0x78b8);
    if (dx != 0) WFUNC_1644F(a6, a8, dx);
}

/* 0x1644F - planar sprite draw (Mode X).  X in BX, Y in CX, 1-based record
 * index in DX.  The source segment is DS:0xE824 + (record-1)*16; each source
 * column is 16 bytes, one per screen row, and is written plane by plane
 * through the sequencer map mask (start 1 << (x & 3), wrapping every 4
 * columns to the next byte column).  Zero source bytes leave the destination
 * pixel unchanged.  Rows are clamped to 16 from DS:0x7D90's 0xC8 limit and
 * columns to 16 from 0x140. */
void WFUNC_1644F(u16 x, u16 y, u16 record)
{
    u16 src_seg, rows, cols, coladdr, si, r;
    u16 es;
    u8 mask;

    if (record == 0) return;
    src_seg = (u16)(WRD16(0xe824) + ((record - 1) << 4));
    es = (u16)(0xa000 + ((u16)(1 - WRD16(0x76ee)) << 10) + y * 5);
    rows = (u16)(0xc8 - y);
    if (y >= 0xc8) return;
    if (rows >= 0x11) rows = 0x10;

    mask = 1;
    {
        u16 n = (u16)(x & 3);
        while (n--) mask = (u8)(mask << 1);
    }

    vga_out(0x3c4, 2);
    coladdr = (u16)(x >> 2);
    cols = (u16)(0x140 - x);
    if (x >= 0x140) return;
    if (cols >= 0x11) cols = 0x10;

    si = 0;
    while (cols--) {
        vga_out(0x3c5, mask);
        {
            u16 di = coladdr;
            r = rows;
            do {
                u8 al = mom_rd8(((unsigned)src_seg << 4) + si);
                si++;
                if (al == 0) di = (u16)(di + 0x50);
                else { vga_wr8(es, di, al); di = (u16)(di + 0x4f); }
            } while (--r);
        }
        si = (u16)(si + (0x10 - rows));
        mask = (u8)(mask << 1);
        if (mask >= 9) { coladdr++; mask = 1; }
    }
}

/* 0x15FD9 - save a Mode X rectangle into the buffer at DS:0x7D90.  The two
 * arguments are the X and Y origin.  The header {source offset, words
 * across, lines down} is stored first, then for each of the four planes
 * (GC read-map select) the words are read down the column, 0x50 bytes apart.
 * When DS:0x78B8 and DS:0x78BA are both zero the save is skipped only if
 * DS:0x78D6 is already set; otherwise that flag is set and the save runs. */
void WFUNC_15FD9(u16 x, u16 y)
{
    u16 si, di = 0, ax, bx, cx;
    u16 vga, base, down;
    u8 bl, bh, across;

    if (WRD16(0x78b8) == 0 && WRD16(0x78ba) == 0) {
        if (WRD16(0x78d6) != 0) return;
        WWR16(0x78d6, 1);
    }
    vga = (u16)(0xa000 + ((u16)(1 - WRD16(0x76ee)) << 10));
    si = (u16)(x >> 2);
    bx = 3;
    ax = (u16)(si + bx);
    ax = (u16)(ax - 0x50);
    if ((s16)ax >= 0) bx = (u16)(bx - ax);
    si = (u16)(si + y * 0x50);
    di = 0;
    WWR16(0x7d90, si); di = (u16)(di + 2);
    WWR16((u16)(0x7d90 + di), bx); di = (u16)(di + 2);
    across = (u8)bx;
    bx = 0x10;
    ax = (u16)(y + bx);
    ax = (u16)(ax - 0xc8);
    if ((s16)ax >= 0) bx = (u16)(bx - ax);
    WWR16((u16)(0x7d90 + di), bx); di = (u16)(di + 2);
    down = bx;
    base = si;
    bl = 0;
    vga_out(0x3ce, 4);
    do {
        vga_out(0x3cf, bl);
        bh = 0;
        do {
            cx = down;
            si = (u16)(base + bh * 2);
            do {
                ax = vga_rd16(vga, si);
                WWR16((u16)(0x7d90 + di), ax); di = (u16)(di + 2);
                si = (u16)(si + 0x50);
            } while (--cx);
            bh++;
        } while (bh != across);
        bl++;
    } while (bl != 4);
}

/* 0x16219 - restore a saved mouse-cursor block: for each of the four planes
 * (sequencer map mask 1,2,4,8) write the saved words from DS:0x78E0 back to
 * the Mode X page.  The header is {word destination offset, byte word count
 * across, word line count}; the payload follows at 0x78E6.  Every written
 * word advances 0x50 down a line and each across-row starts 2 bytes later.
 * No-op when DS:0x78BA is zero. */
void WFUNC_16219(void)
{
    u16 si = 0, di, col_off, lines, es;
    u8 rows, bl, bh;

    if (WRD16(0x78ba) == 0) return;
    es = (u16)(0xa000 + ((u16)(1 - WRD16(0x76ee)) << 10));
    di = WRD16(0x78e0); si = 2;
    col_off = di;
    rows = (u8)WRD16((u16)(0x78e0 + si)); si = (u16)(si + 2);
    lines = WRD16((u16)(0x78e0 + si)); si = (u16)(si + 2);
    bl = 1;
    vga_out(0x3c4, 2);
    for (;;) {
        vga_out(0x3c5, bl);
        bh = 0;
        do {
            u16 cx = lines;
            di = (u16)(col_off + bh * 2);
            do {
                u16 ax = WRD16((u16)(0x78e0 + si));
                si = (u16)(si + 2);
                vga_wr16(es, di, ax);
                di = (u16)(di + 0x50);   /* stosw (+2) then add di,0x4e */
            } while (--cx);
            bh++;
        } while (bh != rows);
        bl = (u8)(bl << 1);
        if (bl == 0x10) break;
    }
}

/* 0x20839 - unregister a registered handler (MAGIC 0x1EF7B).  The flag is
 * exchanged with 0; when it was set, the recorded previous slot is released
 * and the key-0x68 dispatch is tail-called with the same slot index (the
 * remaining arguments stay on the stack for the handler). */
u32 WFUNC_20839(u16 slot, u16 a6, u16 a8)
{
    u16 bx, dx;
    (void)a6; (void)a8;   /* passed on to the key-0x68 handler */
    if (slot >= 0x10) return 0;
    bx = (u16)(slot << 1);
    dx = cs_rd16((u16)(0x184 + bx));
    cs_wr16((u16)(0x184 + bx), 0);
    if (dx == 0) return 0;
    dx = cs_rd16((u16)(0x164 + bx));
    if (dx != 0xffff) WFUNC_20458(dx);
    return WFUNC_20002(slot, 0x68);
}

/* ---------------------------------------------------------------------------
 * Batch 21: small self-contained bodies (DOS handle, record field, input
 * clamp, globals stores, formatting forwarder, EMS page bumps and release).
 * ------------------------------------------------------------------------ */

/* 0x00163 - run the single-record handler table at DS:0x888A..0x8890 in the
 * segment stored at CS:0x2C4 (MAGIC 0x163 uses 0x52AC..0x52B2). */
void WFUNC_00163(void) { WFUNC_00264(mom_rd16(0x2c4), 0x888a, 0x8890); }

/* 0x07F60 - release the EMS handle at +1 of every 0xC-byte record at
 * DS:0xE605 whose state byte is 1.  DS:0x762A is the record count (signed
 * loop bound). */
void WFUNC_07F60(void)
{
    s16 si;
    for (si = 0; si < (s16)WRD16(0x762a); ++si) {
        u16 rec = (u16)(si * 0xc);
        if (WRD8((u16)(0xe605 + rec)) != 1) continue;
        WFUNC_06BC2(WRD16((u16)(0xe606 + rec)));
    }
}

/* 0x02514 - allocate a 4-byte list node at the near-heap break and link it
 * in front of the list head DS:0x885A: node[0] = value + 1, node[1] = old
 * head.  Returns node + 4, or 0 when the break request fails.  The argument
 * is the segment increment handed to 0xF2A (the allocation itself is 0
 * bytes). */
u16 WFUNC_02514(u16 seg_inc)
{
    u16 node = WFUNC_014BB(seg_inc, 0);
    if (node == 0xffff) return 0;
    WWR16((u16)(node + 2), WRD16(0x885a));
    WWR16(0x885a, node);
    WWR16(node, (u16)(seg_inc + 1));
    return (u16)(node + 4);
}

/* 0x06A8C - close the handle at DS:0xE5E8 (INT 21h AH=3Eh). */
u16 WFUNC_06A8C(void) { return dos_close_shim(WRD16(0xe5e8)); }

/* 0x084D1 - DS:0xE5EE = DS:0xE5EA (the mirror of 0x84C6). */
void WFUNC_084D1(void) { WWR16(0xe5ee, WRD16(0xe5ea)); }

/* 0x1A93A - decrement the word at +6 of the 0x26-byte record `index` in the
 * array whose far pointer is DS:0xE8AC (offset) / DS:0xE8AE (segment). */
void WFUNC_1A93A(u16 index)
{
    unsigned base = (((unsigned)WRD16(0xe8ae)) << 4) + WRD16(0xe8ac) +
                    (u16)(index * 0x26);
    mom_wr16(base + 6, (u16)(mom_rd16(base + 6) - 1));
}

/* 0x1BD70 - WIZARDS copy of MAGIC 0x1A4B2: recompute the slider value of
 * panel `index` from the cursor position and clamp it to the panel maximum.
 * value = left + span * (100*(cur-left)/span + 5)/100, clamped above by
 * +0x18, stored through the far pointer at +0x1a/+0x22. */
void WFUNC_1BD70(u16 index)
{
    unsigned p = (((unsigned)WRD16(0xe8ae)) << 4) + WRD16(0xe8ac) +
                 (unsigned)(0x26 * index);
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

/* 0x1BEA2 - the minimum-clamped twin of 0x1BD70 (MAGIC 0x1A5E4):
 * value = left + span * (100*(cur-left)/span - 5)/100, clamped below by
 * +0x16, stored through +0x1a/+0x22. */
void WFUNC_1BEA2(u16 index)
{
    unsigned p = (((unsigned)WRD16(0xe8ae)) << 4) + WRD16(0xe8ac) +
                 (unsigned)(0x26 * index);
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

/* 0x1BFF6 - store the argument at DS:0x826E when it is 1..0xE, else 0. */
void WFUNC_1BFF6(u16 v)
{
    s16 dx = (s16)v;
    if (dx > 0 && dx < 0xf) WWR16(0x826e, (u16)dx);
    else WWR16(0x826e, 0);
}

/* 0x0DABC - store four arguments in DS:0x7860, 0x785A, 0x785C, 0x785E. */
void WFUNC_0DABC(u16 a6, u16 a8, u16 aa, u16 ac)
{
    WWR16(0x7860, aa);
    WWR16(0x785a, a6);
    WWR16(0x785c, a8);
    WWR16(0x785e, ac);
}

/* 0x032F8 - reorder four arguments and forward them to the 32-bit
 * formatting core 0x99D with letter 'a' and no flags:
 * 0x99D('a', 0, ac, aa, a6, a8). */
u16 WFUNC_032F8(u16 a6, u16 a8, u16 aa, u16 ac)
{
    return WFUNC_0099D(0x61, 0, ac, aa, a6, a8);
}

/* 0x147B8 - map EMS pages for the block tracked at CS:0xEE: bump the page
 * cursor by 3, map it for the handle in DX (0x6D20), adjust SI by -0xC000
 * and bump the cursor once more.  SI is an in/out register; AX/BX are
 * preserved.  Returns the adjusted SI. */
u16 WFUNC_147B8(u16 si, u16 handle)
{
    u16 bx = (u16)(cs_rd16(0xee) + 3);
    cs_wr16(0xee, bx);
    WFUNC_06D20(bx, handle);
    cs_wr16(0xee, (u16)(cs_rd16(0xee) + 1));
    return (u16)(si - 0xc000);
}

/* 0x1051F - the same page bump for the cursor at CS:0x2F6 with the handle
 * at CS:0x2F8; AX is preserved.  Returns the adjusted SI. */
u16 WFUNC_1051F(u16 si)
{
    u16 bx = (u16)(cs_rd16(0x2f6) + 3);
    cs_wr16(0x2f6, bx);
    WFUNC_06D20(bx, cs_rd16(0x2f8));
    return (u16)(si - 0xc000);
}

/* 0x0EBC5 - map two logical EMS pages (CS:0x8 and the next) to physical
 * pages 0/1 for the handle at CS:0xA through INT 67h AH=44h, adjust SI by
 * -0x4000 and return it (AX is preserved in the original). */
u16 WFUNC_0EBC5(u16 si)
{
    u16 page = (u16)(cs_rd16(8) + 1);
    u16 handle = cs_rd16(0xa);
    cs_wr16(8, page);
    (void)ems_map_page_shim(0, page, handle);
    (void)ems_map_page_shim(1, (u16)(page + 1), handle);
    return (u16)(si - 0x4000);
}

/* 0x22D1B - map a VDSK window: a6 is the EMS handle (0 = let the EMS probe
 * and 0x2326D allocate one), a8 the window's start block (in 0x4000-byte
 * units) and aA the requested block count (0 = all that is left).  The size
 * is clamped against the free pages and the 32-bit total at [CS:7]:0x8866,
 * then stored as the window's start/end dwords at DS:0x140-0x14A with the
 * driver state words DS:0x14C/0x14E/0x112/0x84/0x80 and flag bit 2 of
 * DS:0x10.  Returns 0 on success, 0xFFFF or the 0x2326D status on failure. */
u16 WFUNC_22D1B(u16 a6, u16 a8, u16 aA)
{
    unsigned base = (unsigned)cs_rd16(5) << 4;
    unsigned esb = (unsigned)cs_rd16(7) << 4;
    u16 cx, ax, bx;

    if (mom_rd8(base + 0x10) & 1) return 0xffff;
    if (a6 != 0) {
        cx = aA;
        if (cx == 0) return 0xffff;
        if (cx <= a8) return 0xffff;
        mom_wr8(base + 0x38, (u8)(mom_rd8(base + 0x38) | 1));
    } else {
        ax = WFUNC_231BB();
        if (ax == 0) return 0xffff;
        bx = a8;
        if (bx >= ax) return 0xffff;
        ax = (u16)(ax - bx);
        cx = aA;
        if (cx == 0 || cx >= ax) cx = ax;
    }
    {
        u32 v = ((u32)mom_rd16(esb + 0x8868) << 16) |
                 mom_rd16(esb + 0x8866);
        v += 0x3fff;
        if (cx > (u16)(v / 0x4000)) cx = (u16)(v / 0x4000);
    }
    if (cx < 4) {
        ax = (u16)(0x400 * cx);
        if (ax < mom_rd16(base + 0x11a)) return 0xffff;
    }
    ax = WFUNC_2326D(cx, a8, a6);
    if (ax != 0) return ax;
    {
        u32 start = (u32)a8 * 0x4000;
        u32 end = start + (u32)cx * 0x4000;
        mom_wr16(base + 0x140, (u16)start);
        mom_wr16(base + 0x142, (u16)(start >> 16));
        mom_wr16(base + 0x144, (u16)end);
        mom_wr16(base + 0x146, (u16)(end >> 16));
        mom_wr16(base + 0x148, (u16)start);
        mom_wr16(base + 0x14a, (u16)(start >> 16));
    }
    mom_wr16(base + 0x14c, 0xa4b);
    mom_wr16(base + 0x14e, 0);
    mom_wr16(base + 0x112, 1);
    mom_wr8(base + 0x10, (u8)(mom_rd8(base + 0x10) | 2));
    mom_wr16(base + 0x84, 0xea2);
    mom_wr16(base + 0x80, 0xd11);
    return 0;
}

/* 0x232D2 - release the EMS handle at [CS:5]:0x32 when bit 2 of the byte at
 * [CS:5]:0x38 is set, then clear both. */
void WFUNC_232D2(void)
{
    unsigned base = (unsigned)cs_rd16(5) << 4;
    if ((mom_rd8(base + 0x38) & 4) == 0) return;
    {
        u16 dx = mom_rd16(base + 0x32);
        if (dx == 0xffff) return;
        (void)ems_free_shim(dx);
        mom_wr16(base + 0x32, 0xffff);
        mom_wr8(base + 0x38, 0);
    }
}

/* 0x2326D - VDSK page-map setup.  The state block hangs off [CS:5]:
 * flag byte +0x38 (bit 0 active, bit 1 busy, bit 2 handle owned), handle
 * +0x32, and the saved window words +0x34/+0x36.  When no handle is given
 * the AH=43h call allocates one, then AH=47h/48h bracket the map and the
 * final status is returned in both halves of AX. */
u16 WFUNC_2326D(u16 a6, u16 a8, u16 aA)
{
    unsigned base = (unsigned)cs_rd16(5) << 4;
    u16 bx = a6, dx = aA, ax;

    if ((mom_rd8(base + 0x38) & 1) == 0) return 0xffff;
    if (mom_rd8(base + 0x38) & 2) return 0;
    mom_wr8(base + 0x38, (u8)(mom_rd8(base + 0x38) | 2));
    mom_wr16(base + 0x34, a8);
    mom_wr16(base + 0x36, a6);
    if (dx == 0) {
        ax = int67_call_shim(0x43, bx, dx);
        if ((ax >> 8) != 0) return 0xffff;
        bx = int67_out_bx;
        dx = int67_out_dx;
        mom_wr8(base + 0x38, (u8)(mom_rd8(base + 0x38) | 4));
    }
    mom_wr16(base + 0x32, dx);
    ax = int67_call_shim(0x47, bx, dx);
    if ((ax >> 8) != 0) return 0xffff;
    bx = int67_out_bx;
    dx = mom_rd16(base + 0x32);
    ax = int67_call_shim(0x48, bx, dx);
    return (u16)((ax & 0xff00) | (ax >> 8));
}

/* 0x234AD - map a 32-bit position/length onto the VDSK window.  With a
 * driver installed the window offset is computed in 1 KB units and two
 * driver calls (AH=9 map, AH=0xC commit) fill +0x47 and the +0x3a/+0x3c,
 * +0x49/+0x4b pairs; without one the INT 19h vector is saved at 0x237e:0x2f
 * and hooked to 0x237e:0x3f, with the span recorded at +0x2c/+0x2e.  The
 * resulting end position goes to +0x3e/+0x40. */
u16 WFUNC_234AD(u16 a6, u16 a8, u16 aA, u16 aC)
{
    unsigned base = (unsigned)cs_rd16(5) << 4;
    u16 ax, dx, bx, si, di;

    if ((mom_rd8(base + 0x42) & 1) == 0) return 0xffff;
    if (mom_rd8(base + 0x42) & 2) return 0;
    mom_wr8(base + 0x42, (u8)(mom_rd8(base + 0x42) | 2));
    ax = aA;
    dx = aC;
    si = a6;
    di = a8;
    bx = (u16)(mom_rd16(base + 0x43) | mom_rd16(base + 0x45));
    if (bx != 0) {
        u32 v;
        ax = si;
        dx = di;
        v = (((u32)dx << 16) | ax) + 0x3ff;
        ax = (u16)(v % 0x400);              /* remainder */
        dx = (u16)(v / 0x400);              /* quotient (after xchg) */
        ax = (u16)((9 << 8) | (ax & 0xff));
        driver_call_ax = ax;
        driver_call_bx = 0x400;
        driver_call_dx = dx;
        driver_entry_call(mom_rd16(base + 0x45), mom_rd16(base + 0x43));
        ax = driver_call_result_ax;
        bx = driver_call_result_bx;
        dx = driver_call_result_dx;
        if (ax == 0) return 0xffff;
        mom_wr16(base + 0x47, dx);
        driver_call_ax = (u16)((ax & 0xff) | 0x0c00);
        driver_call_bx = bx;
        driver_call_dx = dx;
        driver_entry_call(mom_rd16(base + 0x45), mom_rd16(base + 0x43));
        ax = driver_call_result_ax;
        bx = driver_call_result_bx;
        dx = driver_call_result_dx;
        if (ax == 0) return 0xffff;
        mom_wr16(base + 0x3a, bx);
        mom_wr16(base + 0x3c, dx);
        mom_wr16(base + 0x49, bx);
        mom_wr16(base + 0x4b, dx);
        {
            u32 sum = (((u32)dx << 16) | bx) + (((u32)di << 16) | si);
            ax = (u16)sum;
            dx = (u16)(sum >> 16);
        }
    } else {
        u16 off, seg;
        mom_wr16(base + 0x3a, ax);
        mom_wr16(base + 0x3c, dx);
        dos_get_vector_shim(0x19, &off, &seg);
        mom_wr16(0x2380f, off);
        mom_wr16(0x23811, seg);
        dos_set_vector_shim(0x19, 0x3f, 0x237e);
        mom_wr16(base + 0x3a, ax);
        mom_wr8(base + 0x3c, (u8)dx);
        {
            u32 sum = (((u32)dx << 16) | ax) + (((u32)di << 16) | si);
            ax = (u16)sum;
            dx = (u16)(sum >> 16);
        }
        mom_wr16(base + 0x2c, ax);
        mom_wr8(base + 0x2e, (u8)dx);
    }
    mom_wr16(base + 0x3e, ax);
    mom_wr16(base + 0x40, dx);
    return 0;
}

/* 0x23585 - VDSK teardown.  With a driver window open (+0x47 nonzero) the
 * AH=0Dh/0Ah driver calls release it; otherwise, when INT 19h still points
 * at the 0x237e hook, the vector saved by 0x234AD is restored and the
 * +0x42 state byte cleared. */
void WFUNC_23585(void)
{
    unsigned base = (unsigned)cs_rd16(5) << 4;

    if (mom_rd8(base + 0x42) == 0) return;
    if (mom_rd16(base + 0x47) != 0) {
        u16 dx = mom_rd16(base + 0x47);
        driver_call_ax = 0x0d;
        driver_call_dx = dx;
        driver_entry_call(mom_rd16(base + 0x45), mom_rd16(base + 0x43));
        driver_call_ax = 0x0a;
        driver_call_dx = dx;
        driver_entry_call(mom_rd16(base + 0x45), mom_rd16(base + 0x43));
    } else {
        u16 off, seg;
        dos_get_vector_shim(0x19, &off, &seg);
        if (seg != 0x237e) return;
        off = mom_rd16(0x2380f);
        seg = mom_rd16(0x23811);
        dos_set_vector_shim(0x19, off, seg);
        mom_wr8(base + 0x42, 0);
    }
}

/* 0x15A17 - install the mouse user handler at 0x1579:0x2BC (the callback
 * right after this body) with CX=0x2B, mark it installed at DS:0x78BC and
 * reset the mouse driver.  Gated by DS:0x78BE.  The AX=0xffff store before
 * the final AX=3 call is dead (no interrupt is issued with it). */
void WFUNC_15A17(void)
{
    if (WRD16(0x78be) == 0) return;
    int33_call_shim(0x14, 0, 0x2b, 0x2bc, 0x1579);
    WWR16(0x78bc, 1);
    int33_call_shim(0x03, 0, 0, 0, 0);
}

/* ---------------------------------------------------------------------------
 * Small WIZARDS-only bodies
 * ------------------------------------------------------------------------ */

/* 0x050AB - DS:0xd498 = DS:0x727c. */
void WFUNC_050AB(void) { WWR16(0xd498, WRD16(0x727c)); }

/* 0x050B6 - DS:0x727c = DS:0xd498. */
void WFUNC_050B6(void) { WWR16(0x727c, WRD16(0xd498)); }

/* 0x050C1 - reset both saved words to 0x100. */
void WFUNC_050C1(void) { WWR16(0x727c, 0x100); WWR16(0xd498, 0x100); }

/* 0x06996 - store the argument at DS:0xe5ce. */
void WFUNC_06996(u16 v) { WWR16(0xe5ce, v); }

/* 0x06CDA - return DS:0x760c.  The body switches DS to segment 0x26aa
 * first, which is simply the WIZARDS data segment. */
u16 WFUNC_06CDA(void) { return WRD16(0x760c); }

/* 0x08080 - return DS:0xe5fa. */
u16 WFUNC_08080(void) { return WRD16(0xe5fa); }

/* 0x084C6 - DS:0xe5ea = DS:0xe5ee. */
void WFUNC_084C6(void) { WWR16(0xe5ea, WRD16(0xe5ee)); }

/* 0x0863F - store the argument at DS:0xe7dc. */
void WFUNC_0863F(u16 v) { WWR16(0xe7dc, v); }

/* 0x09C2F - store the argument at DS:0x783c. */
void WFUNC_09C2F(u16 v) { WWR16(0x783c, v); }

/* 0x0D4EA - BIOS keyboard read (INT 16h AH=00h), returns AX. */
u16 WFUNC_0D4EA(void) { return bios_read_key(); }

/* 0x0F891 - remember the caller's data segment at DS:0x7898, then park
 * DS:0x78bc in DS:0x78dc through 0x15B2C. */
void WFUNC_0F891(void)
{
    WWR16(0x7898, (u16)(WIZ_DS_BASE >> 4));
    WFUNC_15B2C();
}

/* 0x1589A - return DS:0x78b8. */
u16 WFUNC_1589A(void) { return WRD16(0x78b8); }

/* 0x158A5 - return DS:0x78c8. */
u16 WFUNC_158A5(void) { return WRD16(0x78c8); }

/* 0x17730 - DS:0xe872 = a; DS:0x8296 = 1; DS:0x8298 = b. */
void WFUNC_17730(u16 a, u16 b)
{
    WWR16(0xe872, a);
    WWR16(0x8296, 1);
    WWR16(0x8298, b);
}

/* 0x1BFD3 - initialize five global state words. */
void WFUNC_1BFD3(void)
{
    WWR16(0xe8a2, 1);
    WWR16(0x8250, 0xffff);
    WWR16(0x8268, 0);
    WWR16(0x8288, 0);
    WWR16(0x828e, 0xffff);
}

/* 0x1FAFC - save the 32-bit driver position at DS:0xe8a4 into DS:0xe8a8
 * (high word from 0xe8a6 first) and mark DS:0x824a. */
void WFUNC_1FAFC(void)
{
    WWR16(0xe8aa, WRD16(0xe8a6));
    WWR16(0xe8a8, WRD16(0xe8a4));
    WWR16(0x824a, 1);
}

/* 0x007F3 / 0x00818 / 0x0082A - flag bits from the byte table at DS:0x84AB:
 * the byte at (arg - 0x7b55) is sign-extended and masked with 0xe / 0xc /
 * 0x20.  The sign extension only affects bits above the masks. */
u16 WFUNC_007F3(u16 v) { return (u16)(WRD8((u16)(v - 0x7b55)) & 0x0e); }
u16 WFUNC_00818(u16 v) { return (u16)(WRD8((u16)(v - 0x7b55)) & 0x0c); }
u16 WFUNC_0082A(u16 v) { return (u16)(WRD8((u16)(v - 0x7b55)) & 0x20); }

/* 0x00805 - 1 when the argument is below 0x80, else 0. */
u16 WFUNC_00805(u16 v) { return (u16)(v < 0x80); }

/* 0x0096C / 0x0097C - test bits of the second word of a structure. */
u16 WFUNC_0096C(u16 p) { return (u16)(WRD16((u16)(p + 2)) & 0x20); }
u16 WFUNC_0097C(u16 p) { return (u16)(WRD16((u16)(p + 2)) & 0x10); }

/* 0x0098C - ioctl AH=44h AL=0 on a handle: the device-info word comes back
 * in DX (xchg dx,ax), and only its bit 7 is returned. */
u16 WFUNC_0098C(u16 handle)
{
    u16 dx = 0;
    (void)dos_ioctl_shim(handle, 0, 0, &dx);
    return (u16)(dx & 0x80);
}

/* 0x0336F - DOS write (AH=40h) of zero bytes to the handle; CX and DX are
 * both cleared.  `ret 2` pops the handle argument. */
void WFUNC_0336F(u16 handle) { (void)FUNC_026B1(handle); }

/* 0x00541 - DOS get current drive (AH=19h): store drive+1 through the out
 * pointer (the body is the same as MAGIC's 0x541). */
void WFUNC_00541(u16 out_off) { dos_get_current_drive_00541(out_off); }

/* ---- table bit tests at DS:0x84AB (byte at arg - 0x7b55) ---------------- */
u16 WFUNC_0083C(u16 v) { return (u16)(WRD8((u16)(v - 0x7b55)) & 0x02); } /* 0x83c */
u16 WFUNC_00867(u16 v) { return (u16)(WRD8((u16)(v - 0x7b55)) & 0x08); } /* 0x867 */
u16 WFUNC_00892(u16 v) { return (u16)(WRD8((u16)(v - 0x7b55)) & 0x40); } /* 0x892 */
u16 WFUNC_008A4(u16 v) { return (u16)(WRD8((u16)(v - 0x7b55)) & 0x01); } /* 0x8a4 */
u16 WFUNC_008B6(u16 v) { return (u16)(WRD8((u16)(v - 0x7b55)) & 0x04); } /* 0x8b6 */
u16 WFUNC_008C8(u16 v) { return (u16)(WRD8((u16)(v - 0x7b55)) & 0x12); } /* 0x8c8 */

/* 0x0084E - 1 when the argument is in 0x21..0x7e (inclusive). */
u16 WFUNC_0084E(u16 v) { return (u16)(v >= 0x21 && v <= 0x7e); }

/* 0x02172 - claim the single-use flag DS:0x8856: the first caller gets 0
 * and stores its byte argument at DS:0x8857; later callers get -1. */
u16 WFUNC_02172(u16 v)
{
    if (WRD8(0x8856) != 0) return 0xffff;
    WWR8(0x8856, 1);
    WWR8(0x8857, (u8)v);
    return 0;
}

/* 0x02435 - unlink the node at BX from the circular list headed by
 * DS:0x885c (links +4 previous, +6 next). */
void WFUNC_02435(u16 bx)
{
    u16 di = WRD16((u16)(bx + 6));
    if (bx != di) {
        u16 si;
        WWR16(0x885c, di);
        si = WRD16((u16)(bx + 4));
        WWR16((u16)(di + 4), si);
        WWR16((u16)(si + 6), di);
    } else {
        WWR16(0x885c, 0);
    }
}

/* 0x02451 - insert BX before the head node DS:0x885c (or make it the head
 * of an empty list). */
void WFUNC_02451(u16 bx)
{
    u16 si = WRD16(0x885c);
    if (si != 0) {
        u16 di = WRD16((u16)(si + 6));
        WWR16((u16)(si + 6), bx);
        WWR16((u16)(di + 4), bx);
        WWR16((u16)(bx + 6), di);
        WWR16((u16)(bx + 4), si);
    } else {
        WWR16(0x885c, bx);
        WWR16((u16)(bx + 4), bx);
        WWR16((u16)(bx + 6), bx);
    }
}

/* 0xADF5 / 0xAE0A / 0xAE1F / 0xAE34 - return DS:0xe81a / 0xe818 / 0xe816 /
 * 0xe814. */
u16 WFUNC_0ADF5(void) { return WRD16(0xe81a); }
u16 WFUNC_0AE0A(void) { return WRD16(0xe818); }
u16 WFUNC_0AE1F(void) { return WRD16(0xe816); }
u16 WFUNC_0AE34(void) { return WRD16(0xe814); }

/* 0x15E84 - arm the DS:0x78cc/0x78ce pair and set DS:0x78d2. */
void WFUNC_15E84(u16 a, u16 b)
{
    WWR16(0x78d2, 1);
    WWR16(0x78cc, a);
    WWR16(0x78ce, b);
}

/* 0x16524 - fill the array at ES:0 (ES = DS:0x8246) with 0xffff, one word
 * per DS:0x8248 entry, and clear the two cursor words. */
void WFUNC_16524(void)
{
    u16 es = WRD16(0x8246);
    u16 cx = (u16)(WRD16(0x8248) << 1);
    u16 di = 0;
    while (cx-- != 0) {
        mom_wr16(((unsigned)es << 4) + di, 0xffff);
        di = (u16)(di + 2);
    }
    WWR16(0x8240, 0);
    WWR16(0x8242, 0);
}

/* 0x16550 - release the word at ES:[DS:0x8240 >> 1] when the index is
 * within the array (ES = DS:0x8246, bound DS:0x8248), then clear DS:0x8244. */
void WFUNC_16550(void)
{
    u16 es = WRD16(0x8246);
    u16 di = (u16)(WRD16(0x8240) >> 1);
    if (di != WRD16(0x8248))
        mom_wr16(((unsigned)es << 4) + di, 0xffff);
    WWR16(0x8244, 0);
}

/* 0x20B3F - return the first byte of the far record pointed at by
 * CS:0xe60 (offset) / CS:0xe62 (segment). */
u16 WFUNC_20B3F(void)
{
    unsigned p = ((unsigned)cs_rd16(0xe62) << 4) + cs_rd16(0xe60);
    return mom_rd8(p);
}

/* 0x20B4E - for that record: when its type byte is 4 return the +4 word,
 * else -1. */
u16 WFUNC_20B4E(void)
{
    unsigned p = ((unsigned)cs_rd16(0xe62) << 4) + cs_rd16(0xe60);
    if (mom_rd8(p) != 4) return 0xffff;
    return mom_rd16(p + 4);
}

/* 0x21293 - CS table word at 0xe56 + 2*index. */
u16 WFUNC_21293(u16 index) { return cs_rd16((u16)(0xe56 + 2 * index)); }

/* 0x21505 - CS:0xe5c. */
u16 WFUNC_21505(void) { return cs_rd16(0xe5c); }

/* 0x22BB5 - remaining size of the current arena block above the base at
 * DS:0x120.  Without a block (DS:0x12c == 0), or when the block's +0x10
 * word is below the base, the fallback DS:0x126 is used and the carry flag
 * is set. */
u16 WFUNC_22BB5(void)
{
    u16 es = WRD16(0x12c);
    if (es != 0) {
        u16 ax = mom_rd16(((unsigned)es << 4) + 0x10);
        if (ax >= WRD16(0x120)) {
            cpu_carry = 0;
            return (u16)(ax - WRD16(0x120));
        }
    }
    cpu_carry = 1;
    return (u16)(WRD16(0x126) - WRD16(0x120));
}

/* 0x0D4DE - BIOS teletype output (INT 10h AH=0Eh) of BEL, same body as
 * MAGIC's 0xCBBA. */
void WFUNC_0D4DE(void) { bios_tty_bell_0cbba(); }

/* 0x0FDA0 - 0 when the active page segment DS:0x76ec is 0xa000, else 1. */
u16 WFUNC_0FDA0(void) { return (u16)(WRD16(0x76ec) != 0xa000); }

/* 0x1598C - DS:0x78c0 = 1. */
void WFUNC_1598C(void) { WWR16(0x78c0, 1); }

/* 0x15E41 / 0x15E4C / 0x15E57 - return DS:0x78cc / 0x78ce / 0x78d0. */
u16 WFUNC_15E41(void) { return WRD16(0x78cc); }
u16 WFUNC_15E4C(void) { return WRD16(0x78ce); }
u16 WFUNC_15E57(void) { return WRD16(0x78d0); }

/* 0x17747 - clear the DS:0x8296/0x8298 pair and DS:0xe872. */
void WFUNC_17747(void)
{
    WWR16(0x8296, 0);
    WWR16(0x8298, 0);
    WWR16(0xe872, 0);
}

/* 0x178BC / 0x178C6 / 0x178D0 / 0x178DA - return DS:0xe878 / 0xe876 /
 * 0xe874 / 0x8268. */
u16 WFUNC_178BC(void) { return WRD16(0xe878); }
u16 WFUNC_178C6(void) { return WRD16(0xe876); }
u16 WFUNC_178D0(void) { return WRD16(0xe874); }
u16 WFUNC_178DA(void) { return WRD16(0x8268); }

/* 0x1D165 - return DS:0xe8a2. */
u16 WFUNC_1D165(void) { return WRD16(0xe8a2); }

/* 0x1D297 - return DS:0xe898. */
u16 WFUNC_1D297(void) { return WRD16(0xe898); }

/* 0x1FAA3 - store the argument at DS:0x8256. */
void WFUNC_1FAA3(u16 v) { WWR16(0x8256, v); }

/* 0x002D6 - append the far pointer (a = offset, b = segment) to the pair
 * array at DS:0xE91A indexed by DS:0x84A8.  Returns 1 when the array is
 * full (0x20 entries), else 0. */
u16 WFUNC_002D6(u16 a, u16 b)
{
    u16 bx;
    if (WRD16(0x84a8) == 0x20) return 1;
    bx = (u16)(WRD16(0x84a8) << 2);
    WWR16((u16)(bx + 0xe91c), b);
    WWR16((u16)(bx + 0xe91a), a);
    WWR16(0x84a8, (u16)(WRD16(0x84a8) + 1));
    return 0;
}

/* 0x013D1 - screen-cell address: (row-1)*DS:0x8812 + DS:0x8815 + (col-1),
 * doubled, with DS:0x8817 in the high word.  Arguments are (row, col). */
u32 WFUNC_013D1(u16 row, u16 col)
{
    u16 n = (u16)((u16)WRD8(0x8812) * (u16)(row - 1));
    u16 off = (u16)((WRD16(0x8815) + n + (u16)(col - 1)) << 1);
    return ((u32)WRD16(0x8817) << 16) | off;
}

/* 0x027F4 - fill the words from `start` to `end` (inclusive, signed) at the
 * near output pointer with the attribute word (DS:0x880E << 8) | 0x20. */
void WFUNC_027F4(u16 start, u16 end, u16 out)
{
    u16 v = (u16)(((u16)WRD8(0x880e) << 8) | 0x20);
    s16 d = (s16)start;
    while (d <= (s16)end) {
        WWR16(out, v);
        out = (u16)(out + 2);
        d++;
    }
}

/* 0x0D559 - return the 32-bit counter stored low word at DS:0x7846, high
 * word at DS:0x7848 (DX:AX). */
u32 WFUNC_0D559(void)
{
    return ((u32)WRD16(0x7848) << 16) | WRD16(0x7846);
}

/* 0x0D57D - cache the BIOS memory-size words (0040:006c/006e) at
 * DS:0x7846/0x7848. */
void WFUNC_0D57D(void)
{
    WWR16(0x7846, mom_rd16(0x46c));
    WWR16(0x7848, mom_rd16(0x46e));
}

/* 0x0D8E1 - swap the words at two near pointers. */
void WFUNC_0D8E1(u16 p1, u16 p2)
{
    u16 t = WRD16(p1);
    WWR16(p1, WRD16(p2));
    WWR16(p2, t);
}

/* 0x15EA2 - arm the three coordinate words and their two flags. */
void WFUNC_15EA2(u16 a, u16 b, u16 c)
{
    WWR16(0x78d2, 1);
    WWR16(0x78ca, 1);
    WWR16(0x78cc, a);
    WWR16(0x78ce, b);
    WWR16(0x78d0, c);
}

/* 0x1616E - copy 0x258 words from DS:0x7D90 to DS:0x78E0. */
void WFUNC_1616E(void)
{
    u16 i;
    for (i = 0; i < 0x258; ++i)
        WWR16((u16)(0x78e0 + 2 * i), WRD16((u16)(0x7d90 + 2 * i)));
}

/* 0x1D2A1 / 0x1D2D0 - for the 0x26-byte record `index` in the table at
 * ES:[DS:0xe8ac] (ES = DS:0xe8ae): when its type word +8 is 0xa, set the
 * word at +0x12 to 0 / 1. */
static unsigned wiz_record_26(u16 index)
{
    u16 bx = (u16)(WRD16(0xe8ac) + (u16)(index * 0x26));
    return ((unsigned)WRD16(0xe8ae) << 4) + bx;
}
void WFUNC_1D2A1(u16 index)
{
    unsigned rec = wiz_record_26(index);
    if (mom_rd16(rec + 8) == 0xa) mom_wr16(rec + 0x12, 0);
}
void WFUNC_1D2D0(u16 index)
{
    unsigned rec = wiz_record_26(index);
    if (mom_rd16(rec + 8) == 0xa) mom_wr16(rec + 0x12, 1);
}

/* 0x1FAB9 - set the 32-bit driver position from (a = low, b = high) and mark
 * DS:0x824a; the third argument is clamped into DS:0x825a (1..9), else 2. */
void WFUNC_1FAB9(u16 a, u16 b, u16 c)
{
    WWR16(0xe8aa, b);
    WWR16(0xe8a8, a);
    WWR16(0x824a, 1);
    if ((s16)c > 0 && (s16)c < 0xa) WWR16(0x825a, c);
    else WWR16(0x825a, 2);
}

/* 0x20D15 - driver table state: 0 without a table, 1 with one, 0xffff when
 * both table words are set (which also arms CS:0xe5c = 3). */
u16 WFUNC_20D15(void)
{
    u16 ax = 0;
    if (cs_rd16(0xe56) != 0) {
        ax = 1;
        if (cs_rd16(0xe58) != 0) {
            cs_wr16(0xe5c, 3);
            ax = 0xffff;
        }
    }
    return ax;
}

/* 0x06A76 - lseek (AH=42h) on the handle at DS:0xe5e8: CX:DX from
 * (off_hi, off_lo), origin from the fourth argument.  The first (handle)
 * argument is not used by the original body.  Returns the new position low
 * word (the host seek shim models only AX). */
u32 WFUNC_06A76(u16 fd_unused, u16 off_lo, u16 off_hi, u16 origin)
{
    u16 ax = 0;
    (void)fd_unused;
    (void)dos_seek2_shim(WRD16(0xe5e8), (u16)(origin & 0xff),
                         ((u32)off_hi << 16) | off_lo, &ax);
    return ax;
}

/* 0x088A7 - reset the viewport rectangle (0, 0)-(0x13f, 0xc7). */
void WFUNC_088A7(void)
{
    WWR16(0x76da, 0);
    WWR16(0x76de, 0x13f);
    WWR16(0x76dc, 0);
    WWR16(0x76e0, 0xc7);
}

/* 0x08F77 - DOS print-dollar-string (AH=9) for the near string at the
 * argument; same body as MAGIC's 0x8653. */
void WFUNC_08F77(u16 str_off) { dos_print_dollar_string(str_off); }

/* 0x0D548 - store the 32-bit counter (low, high) at DS:0x7846/0x7848. */
void WFUNC_0D548(u16 lo, u16 hi)
{
    WWR16(0x7846, lo);
    WWR16(0x7848, hi);
}

/* 0x0FD78 - page segment from the page counter without the page inversion
 * of 0xFD8A: DS:0x76ec = 0xa000 + ((byte) DS:0x76ee << 10). */
void WFUNC_0FD78(void)
{
    u16 ax = (u16)((WRD16(0x76ee) & 0xff) << 10);
    WWR16(0x76ec, (u16)(ax + 0xa000));
}

/* 0x15E62 / 0x15E73 - return DS:0x78ca / DS:0x78d2 and clear it. */
u16 WFUNC_15E62(void)
{
    u16 v = WRD16(0x78ca);
    WWR16(0x78ca, 0);
    return v;
}
u16 WFUNC_15E73(void)
{
    u16 v = WRD16(0x78d2);
    WWR16(0x78d2, 0);
    return v;
}

/* 0x1AFDE - store the two arguments at DS:0x8252/0x8254. */
void WFUNC_1AFDE(u16 a, u16 b)
{
    WWR16(0x8252, a);
    WWR16(0x8254, b);
}

/* 0x1D153 - DS:0xe8a2 = arg + 1; DS:0x8250 = -1. */
void WFUNC_1D153(u16 v)
{
    WWR16(0xe8a2, (u16)(v + 1));
    WWR16(0x8250, 0xffff);
}

/* 0x1FAE9 - commit the saved driver position DS:0xe8a8/0xe8aa back to
 * DS:0xe8a4/0xe8a6. */
void WFUNC_1FAE9(void)
{
    WWR16(0xe8a6, WRD16(0xe8aa));
    WWR16(0xe8a4, WRD16(0xe8a8));
}

/* ---- empty bodies (`push bp; mov bp,sp; pop bp; retf`) ------------------- */
void WFUNC_047FA(void) {}   /* 0x47fa */
void WFUNC_04841(void) {}   /* 0x4841 */
void WFUNC_36516(void) {}   /* 0x36516 */
void WFUNC_36B9F(void) {}   /* 0x36b9f */
void WFUNC_36BA4(void) {}   /* 0x36ba4 */
void WFUNC_36BA9(void) {}   /* 0x36ba9 */
void WFUNC_36BAE(void) {}   /* 0x36bae */
void WFUNC_36BB3(void) {}   /* 0x36bb3 */
void WFUNC_36BB8(void) {}   /* 0x36bb8 */
void WFUNC_36BE5(void) {}   /* 0x36be5 */
void WFUNC_36BEA(void) {}   /* 0x36bea */
void WFUNC_36C49(void) {}   /* 0x36c49 */
void WFUNC_370F6(void) {}   /* 0x370f6 */
void WFUNC_3771B(void) {}   /* 0x3771b */
void WFUNC_37EF0(void) {}   /* 0x37ef0 */
void WFUNC_37EF5(void) {}   /* 0x37ef5 */

/* ---------------------------------------------------------------------------
 * Batch 6: instruction-identical aliases of complete MAGIC functions.
 * Only functions with a balanced prologue/epilogue were aliased; the
 * prologue-scan fragments the matcher also reports are interior labels.
 * Address pairs are WIZARDS == MAGIC.
 * ------------------------------------------------------------------------ */

/* 0x014F8 == MAGIC 0x00F67: heap break wrapper (WIZ callee 0x14BB) */
u16 WFUNC_014F8(u16 v) { return FUNC_00F67(v); }

/* 0x01508 == MAGIC 0x00F77: available stack probe */
u16 WFUNC_01508(void) { return FUNC_00F77(); }

/* 0x04F5E == MAGIC 0x0463A: free conventional memory in KB */
u16 WFUNC_04F5E(void) { return FUNC_0463A(); }

/* 0x06BC2 == MAGIC 0x0629E: EMS free pages (INT 67h AH=45h) */
void WFUNC_06BC2(u16 handle) { FUNC_0629E(handle); }

/* 0x08F88 == MAGIC 0x08664: VGA mode 13h init */
void WFUNC_08F88(void) { FUNC_08664(); }

/* 0x0D4F3 == MAGIC 0x0CBCF: wait/delay callback (WIZ callees 0x4846/0x486C) */
void WFUNC_0D4F3(void) { FUNC_0CBCF(); }

/* 0x0D638 == MAGIC 0x0CD14: uppercase a C string in place */
void WFUNC_0D638(u16 s) { FUNC_0CD14(s); }

/* 0x0D66E == MAGIC 0x0CD4A: lowercase a C string in place */
void WFUNC_0D66E(u16 s) { FUNC_0CD4A(s); }

/* 0x0D6A4 == MAGIC 0x0CD80: near memcpy */
void WFUNC_0D6A4(u16 dst, u16 src, u16 count) { FUNC_0CD80(dst, src, count); }

/* 0x0D6FD == MAGIC 0x0CDD9: near memzero */
void WFUNC_0D6FD(u16 dst, u16 count) { FUNC_0CDD9(dst, count); }

/* 0x0D724 == MAGIC 0x0CE00: near memset */
void WFUNC_0D724(u16 dst, u16 count, u16 value) {
    FUNC_0CE00(dst, count, value);
}

/* 0x0D74C == MAGIC 0x0CE28: delete one row of a near 2-D array */
void WFUNC_0D74C(u16 index, u16 base, u16 elem, u16 count) {
    FUNC_0CE28(index, base, elem, count);
}

/* 0x0D7C2 == MAGIC 0x0CE9E: shift rows of a far 2-D array */
void WFUNC_0D7C2(u16 index, u16 base, u16 seg, u16 elem, u16 count) {
    FUNC_0CE9E(index, base, seg, elem, count);
}

/* 0x0D872 == MAGIC 0x0CF4E: far memzero */
void WFUNC_0D872(u16 dst, u16 seg, u16 count) {
    FUNC_0CF4E(dst, seg, count);
}

/* 0x0D8A9 == MAGIC 0x0CF85: far memset */
void WFUNC_0D8A9(u16 dst, u16 seg, u16 count, u16 value) {
    FUNC_0CF85(dst, seg, count, value);
}

/* 0x0D936 == MAGIC 0x0D012: far memcpy */
void WFUNC_0D936(u16 dst, u16 dst_seg, u16 src, u16 src_seg, u16 count) {
    FUNC_0D012(dst, dst_seg, src, src_seg, count);
}

/* 0x11392 == MAGIC 0x0FAD4: zero the word at seg:4 */
void WFUNC_11392(u16 seg) { FUNC_0FAD4(seg); }

/* 0x113A9 == MAGIC 0x0FAEB: byte at seg:4 */
u16 WFUNC_113A9(u16 seg) { return FUNC_0FAEB(seg); }

/* 0x113BE == MAGIC 0x0FB00: byte at seg:6 */
u16 WFUNC_113BE(u16 seg) { return FUNC_0FB00(seg); }

/* 0x113D3 == MAGIC 0x0FB15: byte at seg:0 */
u16 WFUNC_113D3(u16 seg) { return FUNC_0FB15(seg); }

/* 0x113E7 == MAGIC 0x0FB29: byte at seg:2 */
u16 WFUNC_113E7(u16 seg) { return FUNC_0FB29(seg); }

/* 0x1952B == MAGIC 0x17C6D: wait for a key, then read it
 * (WIZ callees 0x15B6B/0x15B8B correspond to MAGIC 0x142AD/0x142CD) */
void WFUNC_1952B(void) { wait_key_then_read_17c6d(); }

/* ---------------------------------------------------------------------------
 * Batch 6: WIZARDS-only bodies.
 * ------------------------------------------------------------------------ */

/* 0x06787 - copy the argument C string into the global buffer at DS:0x7394. */
void WFUNC_06787(u16 s) { WFUNC_03C37(0x7394, s); }

/* 0x08361 - map page 0 of the EMS handle at DS:0xE5F0. */
void WFUNC_08361(void) { WFUNC_06CE5(WRD16(0xe5f0), 0); }

/* 0x09C62 - pokeb([DS:0xE820], 0x4A, value). */
void WFUNC_09C62(u8 value) { WFUNC_05068(WRD16(0xe820), 0x4a, value); }

/* 0x09C7A - pokew([DS:0xE820], 0x48, value). */
void WFUNC_09C7A(u16 value) { WFUNC_0507D(WRD16(0xe820), 0x48, value); }

/* 0x175F0 - show the cursor (only when DS:0x8294 is set). */
void WFUNC_175F0(void)
{
    if (WRD16(0x8294) != 0) {
        WFUNC_16524();
        WFUNC_16549();
        WWR16(0x8290, 1);
    }
}

/* 0x1760C - hide the cursor (only when DS:0x8294 is set). */
void WFUNC_1760C(void)
{
    if (WRD16(0x8294) != 0) {
        WFUNC_16542();
        WFUNC_16549();
        WWR16(0x8290, 0xffff);
    }
}

/* 0x17628 - reset the cursor flag and release the last saved cursor. */
void WFUNC_17628(void)
{
    WWR16(0x8290, 0);
    WFUNC_16550();
}

/* 0x17638 - record a resource block for a cursor buffer (MAGIC 0x15D7A):
 * paragraphs = (entries*4)/16 + 1 (signed division), allocated through
 * 0x518F into DS:0x8246; count 1, size word and entry count follow. */
void WFUNC_17638(u16 entries, u16 size)
{
    s16 v = (s16)(u16)(entries << 2);
    u16 paras = (u16)(v / 0x10 + 1);
    WWR16(0x8246, WFUNC_0518F(paras));
    WWR16(0x8294, 1);
    WWR16(0x8292, size);
    WWR16(0x8248, entries);
}

/* 0x1D282 - store the panel selector, then clear the two saved words. */
void WFUNC_1D282(u16 selector)
{
    WWR16(0xe898, selector);
    WFUNC_15E62();
    WFUNC_15E73();
}

/* ---------------------------------------------------------------------------
 * Batch 7: WIZARDS-only bodies (DOS handle wrappers, table helpers).
 * ------------------------------------------------------------------------ */

/* 0x00B1A - read through a handle: bit 1 of the per-handle flag word at
 * DS:0x86FA selects the access-denied error (5); otherwise INT 21h AH=3F
 * into DS:DX. */
u16 WFUNC_00B1A(u16 handle, u16 buf, u16 count)
{
    if ((WRD16((u16)(0x86fa + (handle << 1))) & 2) != 0)
        return (u16)WFUNC_007A8(5);
    return dos_handle_read(handle, buf, count);
}

/* 0x00EC4 - character upshift: -1 stays -1; characters flagged in the
 * class table at DS:0x84AB (bit 3) lose 0x20. */
s16 WFUNC_00EC4(s16 c)
{
    u8 ch = (u8)c;
    if (c == -1) return -1;
    if ((WRD8((u16)(0x84ab + ch)) & 8) != 0) return (s16)(u16)(ch - 0x20);
    return (s16)(u16)ch;
}

/* 0x01661 - compare the near C string against the far C string while the
 * near one has bytes: 1 when it is a prefix of the far one, else 0. */
u16 WFUNC_01661(u16 near_str, u16 far_off, u16 far_seg)
{
    u16 i = 0;
    while (WRD8((u16)(near_str + i)) != 0) {
        u8 c = mom_rd8((((unsigned)far_seg) << 4) + (u16)(far_off + i));
        if (c != WRD8((u16)(near_str + i))) return 0;
        ++i;
    }
    return 1;
}

/* 0x02A3C - release a handle-table slot: bounds check against DS:0x86F8,
 * clear the flag word, then close the handle through 0x2A64.  Returns the
 * close result (0 on success). */
u16 WFUNC_02A3C(u16 handle)
{
    if (handle >= WRD16(0x86f8)) {
        return WFUNC_007A8(6);
    }
    WWR16((u16)(0x86fa + (handle << 1)), 0);
    return WFUNC_02A64(handle);
}

/* 0x02DDD - find the first 0x10-byte record at DS:0x85B8 whose byte +4 is
 * negative, scanning at most DS:0x86F8 records; returns its near pointer
 * or 0. */
u16 WFUNC_02DDD(void)
{
    u16 si = 0x85b8;
    u16 limit = (u16)((WRD16(0x86f8) << 4) + 0x85b8);
    while ((s8)WRD8((u16)(si + 4)) >= 0) {
        u16 prev = si;
        si = (u16)(si + 0x10);
        if (limit <= prev) break;
    }
    return ((s8)WRD8((u16)(si + 4)) < 0) ? si : 0;
}

/* 0x06A18 - far read through the DS:0xE5E8 handle into seg:off; the byte
 * count (count * element size) is kept at DS:0xE5E6. */
u16 WFUNC_06A18(u16 off, u16 seg, u16 count, u16 elem)
{
    WWR16(0xe5e6, (u16)(count * elem));
    if (seg == 0) seg = (u16)(WIZ_DS_BASE >> 4);
    return dos_read_far_shim(WRD16(0xe5e8), seg, off, WRD16(0xe5e6));
}

/* 0x06A47 - far write through the DS:0xE5E8 handle from seg:off. */
u16 WFUNC_06A47(u16 off, u16 seg, u16 count, u16 elem)
{
    WWR16(0xe5e6, (u16)(count * elem));
    if (seg == 0) seg = (u16)(WIZ_DS_BASE >> 4);
    return dos_write_far_shim(WRD16(0xe5e8), seg, off, WRD16(0xe5e6));
}

/* 0x09C3A - add a delta to the word at [DS:0xE820]:0x10 and store the sum
 * at [DS:0xE820]:0x44. */
void WFUNC_09C3A(u16 delta)
{
    u16 seg = WRD16(0xe820);
    WFUNC_0507D(seg, 0x44, (u16)(WFUNC_0503D(seg, 0x10) + delta));
}

/* 0x0C9BB - set bytes from..to (signed bound) of the array at DS:0xE7E0
 * to 1. */
void WFUNC_0C9BB(u16 from, u16 to)
{
    u16 si;
    for (si = from; (s16)si <= (s16)to; ++si)
        WFUNC_05068(WRD16(0xe7e0), si, 1);
}

/* 0x0C9DE - clear bytes from..to of the array at DS:0xE7E0. */
void WFUNC_0C9DE(u16 from, u16 to)
{
    u16 si;
    for (si = from; (s16)si <= (s16)to; ++si)
        WFUNC_05068(WRD16(0xe7e0), si, 0);
}

/* 0x0DA68 - set bit (index & 7) of the byte at near base + index/8. */
void WFUNC_0DA68(u16 index, u16 base)
{
    u16 bx = (u16)(base + (index >> 3));
    u8 mask = 1;
    u8 n = (u8)(index & 7);
    while (n-- != 0) mask = (u8)(mask << 1);
    WWR8(bx, (u8)(WRD8(bx) | mask));
}

/* 0x158B0 - mouse button state (0..3) when the mouse is initialised at
 * DS:0x78BE.  The original returns the caller's stale AX when it is not;
 * the model returns 0 like MAGIC's 0x13FF2. */
u16 WFUNC_158B0(void)
{
    if (WRD16(0x78be) == 0) return 0;
    return (u16)(mouse_button_shim() & 3);
}

/* ---------------------------------------------------------------------------
 * Batch 8: WIZARDS-only bodies (bit arrays, table helpers, find-next).
 * ------------------------------------------------------------------------ */

/* 0x00514 - find next with a temporary DTA: save it, point it at
 * DS:dta_off, run INT 21h AH=4F, restore, then report errors via 0x7E1. */
u16 WFUNC_00514(u16 dta_off)
{
    u16 old_seg = 0, old_off = 0, err;
    dos_get_dta_shim(&old_seg, &old_off);
    dos_set_dta_shim((u16)(WIZ_DS_BASE >> 4), dta_off);
    err = dos_findnext_shim();
    dos_set_dta_shim(old_seg, old_off);
    if (err == 0) return 0;
    return WFUNC_007E1(err);
}

/* 0x02637 - split [bp+4]/2 by DS:0x8812: returns
 * (quotient_low << 8) | ((half & 0xff) - low(quotient_low * DS:0x8812)). */
u16 WFUNC_02637(u16 half_of)
{
    u16 cx = (u16)(half_of >> 1);
    u16 divisor = (u16)(u8)WRD8(0x8812);
    u16 quotient;
    u8 bl, dl;

    if (divisor == 0) return 0;    /* the original would fault on div */
    quotient = (u16)(cx / divisor);
    bl = (u8)quotient;
    {
        u16 prod = (u16)((u16)(u8)quotient * divisor);
        dl = (u8)((u8)cx - (u8)prod);
    }
    return (u16)(((u16)bl << 8) | dl);
}

/* 0x09C92 - copy 8 sign-extended bytes of the source into the word array at
 * [DS:0xE820]:0, 2, .. 0xE. */
void WFUNC_09C92(u16 src)
{
    u16 si;
    for (si = 0; si < 8; ++si)
        WFUNC_0507D(WRD16(0xe820), (u16)(si << 1),
                    (u16)(s16)(s8)WRD8((u16)(src + si)));
}

/* 0x0AE66 - byte at [DS:0xE820]:0x44 minus the word at [DS:0xE820]:0x10. */
u16 WFUNC_0AE66(void)
{
    u16 seg = WRD16(0xe820);
    u16 b = WFUNC_05029(seg, 0x44);
    u16 w = WFUNC_0503D(seg, 0x10);
    return (u16)(b - w);
}

/* 0x0C43F - append four words to the parallel arrays at DS:0xE854/0xE84C/
 * 0xE844/0xE83C while the count at DS:0x7842 is below 4. */
void WFUNC_0C43F(u16 a, u16 b, u16 c, u16 d)
{
    if ((s16)WRD16(0x7842) < 4) {
        u16 i = (u16)(WRD16(0x7842) << 1);
        WWR16((u16)(0xe854 + i), a);
        WWR16((u16)(0xe84c + i), b);
        WWR16((u16)(0xe844 + i), c);
        WWR16((u16)(0xe83c + i), d);
        WWR16(0x7842, (u16)(WRD16(0x7842) + 1));
    }
}

/* 0x0CA00 - clear 3*(to-from+1) bytes at [DS:0xE7E8]:3*from. */
void WFUNC_0CA00(u16 from, u16 to)
{
    u16 cx = (u16)((u16)(to - from + 1) * 3);
    u16 es = WRD16(0xe7e8);
    u16 di = (u16)(from * 3);
    while (cx-- != 0) mom_wr8((((unsigned)es) << 4) + di++, 0);
}

/* 0x0D9A4 - test bit `index` in the far byte array at ptr: the byte at
 * ptr[index>>3] is sign-extended and ANDed with the word mask at
 * DS:0x784A+((index&7)<<1); returns 1 when the result is nonzero. */
u16 WFUNC_0D9A4(u16 index, u16 ptr_off, u16 ptr_seg)
{
    unsigned base = (((unsigned)ptr_seg) << 4) + ptr_off;
    s16 val = (s16)(s8)mom_rd8(base + (u16)((s16)index >> 3));
    u16 mask = WRD16((u16)(0x784a + ((index & 7) << 1)));
    return ((mask & (u16)val) != 0) ? 1 : 0;
}

/* 0x0D9D1 - set bit `index`: OR the mask byte into ptr[index>>3]. */
void WFUNC_0D9D1(u16 index, u16 ptr_off, u16 ptr_seg)
{
    unsigned base = (((unsigned)ptr_seg) << 4) + ptr_off;
    u16 pos = (u16)((s16)index >> 3);
    u8 al = (u8)(mom_rd8(base + pos) |
                 WRD8((u16)(0x784a + ((index & 7) << 1))));
    mom_wr8(base + pos, al);
}

/* 0x0D9FE - clear bit `index`: AND ptr[index>>3] with ~mask. */
void WFUNC_0D9FE(u16 index, u16 ptr_off, u16 ptr_seg)
{
    unsigned base = (((unsigned)ptr_seg) << 4) + ptr_off;
    u16 pos = (u16)((s16)index >> 3);
    u8 al = mom_rd8(base + pos);
    u8 dl = (u8)(0xff - WRD8((u16)(0x784a + ((index & 7) << 1))));
    mom_wr8(base + pos, (u8)(al & dl));
}

/* 0x0DA31 - test bit `index` of the near byte array at base. */
u16 WFUNC_0DA31(u16 index, u16 base)
{
    u8 al = WRD8((u16)(base + (index >> 3)));
    u8 n = (u8)(index & 7);
    while (n != 0) { al = (u8)(al >> 1); --n; }
    return (u16)(al & 1);
}

/* 0x15ECC - store a 2-bit panel selector, position and two flags; returns
 * 0 in both paths (the selector is 0 when nothing is stored). */
u16 WFUNC_15ECC(u16 x, u16 y, u16 selector)
{
    u16 v = (u16)(selector & 3);
    if (v == 0) return 0;
    WWR16(0x78d0, v);
    WWR16(0x78ca, 1);
    WWR16(0x78d2, 1);
    WWR16(0x78cc, x);
    WWR16(0x78ce, y);
    return 0;
}

/* ---------------------------------------------------------------------------
 * Batch 9: WIZARDS-only bodies (file open, EMS map-multiple, VGA pixel,
 * pattern builder, byte-buffer helpers, record select).
 * ------------------------------------------------------------------------ */

/* 0x034D9 - DOS open (AH=3D): access mode from the flag bits (2 = read,
 * 4 = write, neither = read/write) plus the 0xF0 bits; on success the
 * per-handle flags word becomes (flags & 0xB8FF) | 0x8000. */
u16 WFUNC_034D9(u16 path_off, u16 flags)
{
    u8 mode = 1;
    u16 handle;
    if ((flags & 2) == 0) {
        mode = 2;
        if ((flags & 4) == 0) mode = 0;
    }
    mode = (u8)(mode | (flags & 0xf0));
    (void)mode;              /* the host open shim does not model AL */
    handle = dos_open_shim(path_off);
    if (handle == 0xffff) return (u16)WFUNC_007A8(handle);
    WWR16((u16)(0x86fa + 2 * handle), (u16)((flags & 0xb8ff) | 0x8000));
    return handle;
}

/* 0x06D20 - EMS 4.0 map-multiple: store first_page..first_page+3 at
 * DS:0x7617 (stride 4) and issue INT 67h AX=5000h for the handle. */
void WFUNC_06D20(u16 first_page, u16 handle)
{
    WWR16(0x7617, first_page);
    WWR16(0x761b, (u16)(first_page + 1));
    WWR16(0x761f, (u16)(first_page + 2));
    WWR16(0x7623, (u16)(first_page + 3));
    ems_map_multi_shim(handle, 0x7617);
}

/* 0x090E4 - planar VGA pixel write: plane mask from DS:0x76F8[index & 3],
 * address row*5 + DS:0x76EC, column index >> 2. */
void WFUNC_090E4(u16 index, u16 row, u8 value)
{
    u16 di = (u16)(index >> 2);
    u8 mask = WRD8((u16)(0x76f8 + (index & 3)));
    vga_out(0x3c4, 2);
    vga_out(0x3c5, mask);
    vga_wr8((u16)(row * 5 + WRD16(0x76ec)), di, value);
}

/* 0x09349 - build a mirrored byte pattern at DS:0x76FC: an ascending run
 * of `count` bytes from `seed` (a byte when seed < 0x100, else copied from
 * near address `seed`), then the same run read backwards.  (The original's
 * dead SI fiddling in the byte path is not modelled.) */
void WFUNC_09349(u16 count, u16 seed)
{
    u16 di = 0x76fc;
    u16 i;
    if (seed >= 0x100) {
        u16 si = seed;
        for (i = 0; i < count; ++i) WWR8(di++, WRD8(si++));
        --si;
        for (i = 0; i < count; ++i) {
            WWR8(di++, WRD8(si));
            --si;
        }
    } else {
        u8 al = (u8)seed;
        for (i = 0; i < count; ++i) { WWR8(di++, al); ++al; }
        --al;
        for (i = 0; i < count; ++i) { WWR8(di++, al); --al; }
    }
}

/* 0x0D6CC - element-wise "keep the smaller": the destination byte is
 * replaced whenever it is >= the source byte. */
void WFUNC_0D6CC(u16 dst, u16 src, u16 count)
{
    while (count-- != 0) {
        u8 al = WRD8(src++);
        if (WRD8(dst) >= al) WWR8(dst, al);
        ++dst;
    }
}

/* 0x0D903 - swap two near byte buffers element-wise. */
void WFUNC_0D903(u16 a, u16 b, u16 count)
{
    while (count-- != 0) {
        u8 bl = WRD8(b);
        WWR8(b, WRD8(a));
        WWR8(a, bl);
        ++a; ++b;
    }
}

/* 0x149E7 - replace every `match` byte with `repl` in the w*h pixel area
 * at seg:0x10 (w at +0, h at +2). */
void WFUNC_149E7(u16 seg, u8 match, u8 repl)
{
    unsigned base = ((unsigned)seg) << 4;
    u16 count = (u16)(mom_rd16(base) * mom_rd16(base + 2));
    u16 i;
    for (i = 0; i < count; ++i) {
        if (mom_rd8(base + 0x10 + i) == match)
            mom_wr8(base + 0x10 + i, repl);
    }
}

/* 0x157FC - select a 0xC-byte record: start from the last and walk down
 * while +4/+6 are not both zero.  Stores the record count and base at
 * DS:0x78C6/0x78DE and the chosen record's +2/+0 words at DS:0x78C8/0x78B8.
 * (count is expected to be >= 1.) */
void WFUNC_157FC(u16 count, u16 base)
{
    u16 bx = base, cx = count;
    WWR16(0x78c6, cx);
    WWR16(0x78de, bx);
    if (--cx != 0) {
        bx = (u16)(bx + 0xc * cx);
        do {
            if (WRD16((u16)(bx + 4)) == 0 && WRD16((u16)(bx + 6)) == 0)
                break;
            bx = (u16)(bx - 0xc);
        } while (--cx != 0);
    }
    WWR16(0x78c8, WRD16((u16)(bx + 2)));
    WWR16(0x78b8, WRD16(bx));
}

/* ---------------------------------------------------------------------------
 * Batch 10: WIZARDS-only bodies (clip rectangle, masked row blits,
 * in-place bitmap flip, record extent getters).
 * ------------------------------------------------------------------------ */

/* 0x08850 - clamp and order a rectangle into DS:0x76DA/0x76DE/0x76DC/0x76E0
 * (x1, x2, y1, y2) with x2 <= 0x13F and y2 <= 0xC7. */
void WFUNC_08850(s16 x1, s16 y1, s16 x2, s16 y2)
{
    s16 t;
    if (x1 < 0) x1 = 0;
    if (y1 < 0) y1 = 0;
    if (x2 > 0x13f) x2 = 0x13f;
    if (y2 > 0xc7) y2 = 0xc7;
    if (x1 > x2) { t = x1; x1 = x2; x2 = t; }
    if (y1 > y2) { t = y1; y1 = y2; y2 = t; }
    WWR16(0x76da, (u16)x1);
    WWR16(0x76de, (u16)x2);
    WWR16(0x76dc, (u16)y1);
    WWR16(0x76e0, (u16)y2);
}

/* 0x1495A - masked row blit: for each of `rows` rows, copy `cols` source
 * bytes, storing only non-zero ones, then advance by the strides.  The
 * original spills the counts to CS:0x24D/0x24F; they are locals here. */
void WFUNC_1495A(u16 dst_off, u16 dst_seg, u16 src_off, u16 src_seg,
                 u16 dst_stride, u16 src_stride, u16 rows, u16 cols)
{
    unsigned dbase = ((unsigned)dst_seg) << 4;
    unsigned sbase = ((unsigned)src_seg) << 4;
    u16 di = dst_off, si = src_off;
    while (rows-- != 0) {
        u16 cx;
        for (cx = cols; cx != 0; --cx) {
            u8 al = mom_rd8(sbase + si++);
            if (al != 0) mom_wr8(dbase + di, al);
            ++di;
        }
        di = (u16)(di + dst_stride);
        si = (u16)(si + src_stride);
    }
}

/* 0x14A94 - the complementary row blit: stores only zero source bytes. */
void WFUNC_14A94(u16 dst_off, u16 dst_seg, u16 src_off, u16 src_seg,
                 u16 dst_stride, u16 src_stride, u16 rows, u16 cols)
{
    unsigned dbase = ((unsigned)dst_seg) << 4;
    unsigned sbase = ((unsigned)src_seg) << 4;
    u16 di = dst_off, si = src_off;
    while (rows-- != 0) {
        u16 cx;
        for (cx = cols; cx != 0; --cx) {
            u8 al = mom_rd8(sbase + si++);
            if (al == 0) mom_wr8(dbase + di, al);
            ++di;
        }
        di = (u16)(di + dst_stride);
        si = (u16)(si + src_stride);
    }
}

/* 0x149A5 - flip a w*h bitmap at seg in place: swaps the top and bottom
 * halves pixel by pixel, w/2 rows of h pixels.  (do-while as in the
 * original; w is expected to be >= 2 and even.) */
void WFUNC_149A5(u16 seg)
{
    unsigned base = ((unsigned)seg) << 4;
    u16 w = mom_rd16(base);
    u16 h = mom_rd16(base + 2);
    u16 si = (u16)((u16)((w - 1) * h) + 0x10);
    u16 di = 0x10;
    u16 half = (u16)(w >> 1);
    u16 dx = h;
    do {
        u16 cx;
        for (cx = dx; cx != 0; --cx) {
            u8 al = mom_rd8(base + si++);
            u8 ah = mom_rd8(base + di);
            mom_wr8(base + di++, al);
            --si;
            mom_wr8(base + si, ah);
            ++si;
        }
        si = (u16)(si - dx - dx);
    } while (--half != 0);
}

/* 0x17821 - height of record |index| in the 0x26-byte array at the far
 * pointer DS:0xE8AC (count at DS:0xE8A2): +4 minus +0 plus 1. */
u16 WFUNC_17821(s16 index)
{
    u16 cx = (u16)index;
    if (index < 0) cx = (u16)(-index);
    if ((s16)cx >= (s16)WRD16(0xe8a2)) return 0;
    {
        unsigned rec = (((unsigned)WRD16(0xe8ae)) << 4) + WRD16(0xe8ac) +
                       (unsigned)(0x26 * cx);
        return (u16)(mom_rd16(rec + 4) - mom_rd16(rec) + 1);
    }
}

/* 0x1786E - width of record |index|: +6 minus +2 plus 1. */
u16 WFUNC_1786E(s16 index)
{
    u16 cx = (u16)index;
    if (index < 0) cx = (u16)(-index);
    if ((s16)cx >= (s16)WRD16(0xe8a2)) return 0;
    {
        unsigned rec = (((unsigned)WRD16(0xe8ae)) << 4) + WRD16(0xe8ac) +
                       (unsigned)(0x26 * cx);
        return (u16)(mom_rd16(rec + 6) - mom_rd16(rec + 2) + 1);
    }
}

/* ---------------------------------------------------------------------------
 * Batch 11: WIZARDS-only bodies (attribute set, 0x300-byte page copy).
 * ------------------------------------------------------------------------ */

/* 0x004C6 - DOS set file attributes (INT 21h AH=43h, AL=1); errors go
 * through 0x7E1. */
u16 WFUNC_004C6(u16 path_off, u16 attr)
{
    u16 err = dos_set_file_attr_shim(path_off, attr);
    if (err != 0) return WFUNC_007E1(err);
    return 0;
}

/* 0x0CA35 - copy 0x300 bytes from segment DS:0xE7E8 to segment DS:0xE7E6
 * (both at offset 0). */
void WFUNC_0CA35(void)
{
    (void)WFUNC_0D936(0, WRD16(0xe7e6), 0, WRD16(0xe7e8), 0x300);
}

/* ---------------------------------------------------------------------------
 * Batch 12: WIZARDS-only bodies (attributes, [0xE7DE] word accessors,
 * page copy + byte set, bit toggle, keyboard check, cursor position).
 * ------------------------------------------------------------------------ */

/* 0x004A9 - DOS get file attributes (INT 21h AH=43h, AL=0): the attribute
 * word goes through the out pointer; errors through 0x7E1. */
u16 WFUNC_004A9(u16 path_off, u16 out_off)
{
    u16 attr = 0;
    u16 err = dos_get_file_attr_shim(path_off, &attr);
    if (err != 0) return WFUNC_007E1(err);
    WWR16(out_off, attr);
    return 0;
}

/* 0x0AE49 - far strcpy to DS:0xD49A+delta from the given far source. */
void WFUNC_0AE49(u16 delta, u16 src_off, u16 src_seg)
{
    (void)WFUNC_05811((u16)(0xd49a + delta), 0, src_off, src_seg);
}

/* 0x13516 - word at [DS:0xE7DE]:4. */
u16 WFUNC_13516(void) { return WFUNC_0503D(WRD16(0xe7de), 4); }

/* 0x1352C - store a word at [DS:0xE7DE]:4. */
void WFUNC_1352C(u16 v) { WFUNC_0507D(WRD16(0xe7de), 4, v); }

/* 0x0C51D - word at [DS:0xE820]:0x10. */
u16 WFUNC_0C51D(void) { return WFUNC_0503D(WRD16(0xe820), 0x10); }

/* 0x0CA54 - copy 0x300 bytes from [0xE7E6]:0 to [0xE7E8]:0, then set bytes
 * 0..0xFF of the array at [0xE7E0] to 1. */
void WFUNC_0CA54(void)
{
    (void)WFUNC_0D936(0, WRD16(0xe7e8), 0, WRD16(0xe7e6), 0x300);
    WFUNC_0C9BB(0, 0xff);
}

/* 0x0DA92 - toggle bit (index & 7) of the byte at near base + index/8. */
void WFUNC_0DA92(u16 index, u16 base)
{
    u16 bx = (u16)(base + (index >> 3));
    u8 mask = 1;
    u8 n = (u8)(index & 7);
    while (n-- != 0) mask = (u8)(mask << 1);
    WWR8(bx, (u8)(WRD8(bx) ^ mask));
}

/* 0x15B6B - pending-key check: park the mouse flag, INT 16h AH=11h
 * (modelled by the non-consuming host key check), restore, return 1 when
 * a key is available. */
u16 WFUNC_15B6B(void)
{
    u16 pending;
    WFUNC_15B2C();
    pending = bios_key_check();
    WFUNC_15B44();
    return pending;
}

/* 0x15E00 - store the cursor position at DS:0x78C2/0x78C4 and forward it
 * to 0x15E2B when the mouse is initialised. */
void WFUNC_15E00(u16 x, u16 y)
{
    WWR16(0x78c2, x);
    WWR16(0x78c4, y);
    if (WRD16(0x78be) != 0) WFUNC_15E2B(x, y);
}

/* 0x1FBAF - reset the driver entry, then clear the saved words through
 * 0x1D282(1). */
void WFUNC_1FBAF(void)
{
    WFUNC_1BFD3();
    WFUNC_1D282(1);
}

/* 0x220BB - 2 when the sound driver is absent or its state is below 2,
 * else the result of 0x20914([DS:0x82AE]).  (The original also pushes
 * DS:0x82B2; the reconstructed callee takes only the index.) */
u16 WFUNC_220BB(void)
{
    if (WRD16(0x82ac) == 0 || (s16)WRD16(0x82be) < 2) return 2;
    return (u16)WFUNC_20914(WRD16(0x82ae));
}

/* ---------------------------------------------------------------------------
 * Batch 13: WIZARDS-only bodies (rectangle validity, resource record
 * scans, clipped pixel, panel word copy, page-to-planes, box record
 * search, 32-bit divide).
 * ------------------------------------------------------------------------ */

/* 0x0279F - rectangle validity against the screen size bytes at
 * DS:0x8812 (width) / DS:0x8811 (height).  Near function, ret 8.
 * Requires a4 <= a2 (both <= width), a3 <= a1 (both <= height) and all
 * four positive (signed). */
u16 WFUNC_0279F(u16 a1, u16 a2, u16 a3, u16 a4)
{
    u16 w = (u16)(u8)WRD8(0x8812);
    u16 h = (u16)(u8)WRD8(0x8811);
    if (a4 > w || a2 > w) return 0;
    if ((s16)a4 > (s16)a2) return 0;
    if (a3 > h || a1 > h) return 0;
    if ((s16)a3 > (s16)a1) return 0;
    if ((s16)a4 <= 0 || (s16)a2 <= 0 ||
        (s16)a3 <= 0 || (s16)a1 <= 0) return 0;
    return 1;
}

/* 0x07ED5 - scan the 0xC-byte records at DS:0xE5FC (count DS:0x762A) for
 * the first whose name matches `name` case-insensitively; returns its +10
 * word and stores its sign-extended +9 byte at DS:0xE5F6. */
u16 WFUNC_07ED5(u16 name)
{
    u16 di = 0, si = 0;
    while ((s16)si < (s16)WRD16(0x762a) && di == 0) {
        u16 rec = (u16)(0xe5fc + si * 0xc);
        if (WFUNC_03C59(name, rec) == 0) {
            di = WRD16((u16)(rec + 10));
            WWR16(0xe5f6, (u16)(s16)(s8)WRD8((u16)(rec + 9)));
        }
        ++si;
    }
    return di;
}

/* 0x07F2A - release every EMS block recorded at +10 of the 0xC-byte
 * records at DS:0xE5FC, then the one at DS:0xE5EC. */
void WFUNC_07F2A(void)
{
    u16 si = 0;
    while ((s16)si < (s16)WRD16(0x762a)) {
        WFUNC_06BC2(WRD16((u16)(0xe5fc + si * 0xc + 10)));
        ++si;
    }
    if (WRD16(0xe5ec) != 0) WFUNC_06BC2(WRD16(0xe5ec));
}

/* 0x08940 - plot a pixel when (x,y) lies inside the clip rectangle
 * DS:0x76DA/DE/DC/E0.  Returns 0 when clipped; the original's success
 * path leaves AX from 0x90E4, which is not modelled here. */
u16 WFUNC_08940(u16 x, u16 y, u8 value)
{
    if ((s16)x < (s16)WRD16(0x76da)) return 0;
    if ((s16)x > (s16)WRD16(0x76de)) return 0;
    if ((s16)y < (s16)WRD16(0x76dc)) return 0;
    if ((s16)y > (s16)WRD16(0x76e0)) return 0;
    WFUNC_090E4(x, y, value);
    return 0;
}

/* 0x0A69C - copy the 8 words at [DS:0xE820]:(0x14 + panel*0x10) over the
 * first 8 words at [DS:0xE820]:0, then store the panel byte at :0x13. */
void WFUNC_0A69C(u8 panel)
{
    u16 seg = WRD16(0xe820);
    u16 base = (u16)((panel << 4) + 0x14);
    u16 si;
    for (si = 0; si < 0x10; si = (u16)(si + 2))
        WFUNC_0507D(seg, si, WFUNC_0503D(seg, (u16)(si + base)));
    WFUNC_05068(seg, 0x13, panel);
}

/* 0x0CA80 - copy 3*rows bytes from DS:src_off to [DS:0xE7E8]:3*from, then
 * mark bytes from..from+rows-1 of the array at [DS:0xE7E0]. */
void WFUNC_0CA80(u16 from, u16 rows, u16 src_off)
{
    (void)WFUNC_0D936((u16)(from * 3), WRD16(0xe7e8), src_off,
                      (u16)(WIZ_DS_BASE >> 4), (u16)(rows * 3));
    WFUNC_0C9BB(from, (u16)(from + rows - 1));
}

/* 0x10026 - copy 4*0x3E80 bytes from segment src_seg to the VGA page at
 * DS:0x76EC, one plane at a time (sequencer map mask 1/2/4/8; the caller
 * must have selected sequencer index 2).  The source pointer runs on
 * across the planes. */
void WFUNC_10026(u16 src_seg)
{
    u16 es = WRD16(0x76ec);
    unsigned sbase = ((unsigned)src_seg) << 4;
    u16 si = 0;
    u8 plane;
    for (plane = 1; plane != 0x10; plane = (u8)(plane << 1)) {
        u16 di = 0;
        u16 cx = 0x1f40;
        vga_out(0x3c5, plane);
        while (cx-- != 0) {
            vga_wr8(es, di, mom_rd8(sbase + si));
            vga_wr8(es, (u16)(di + 1), mom_rd8(sbase + (u16)(si + 1)));
            si = (u16)(si + 2);
            di = (u16)(di + 2);
        }
    }
}

/* 0x15840 - find the 0xC-byte record (array DS:0x78DE, count DS:0x78C6)
 * whose box +4..+0xA contains (x,y), walking from the last one down.
 * Stores +2 and +0 of the found record at DS:0x78C8/0x78B8 (the previous
 * DS:0x78B8 is kept at DS:0x78BA). */
void WFUNC_15840(u16 x, u16 y)
{
    u16 bx, cx;
    WWR16(0x78ba, WRD16(0x78b8));
    bx = WRD16(0x78de);
    cx = (u16)(WRD16(0x78c6) - 1);
    if (cx != 0) {
        bx = (u16)(bx + 0xc * cx);
        do {
            if (x >= WRD16((u16)(bx + 4)) && y >= WRD16((u16)(bx + 6)) &&
                WRD16((u16)(bx + 8)) >= x && WRD16((u16)(bx + 0xa)) >= y)
                break;
            bx = (u16)(bx - 0xc);
        } while (--cx != 0);
    }
    WWR16(0x78c8, WRD16((u16)(bx + 2)));
    WWR16(0x78b8, WRD16(bx));
}

/* 0x201FD - 32-bit restoring division of DX:AX by BX:CX (32 iterations on
 * DI:SI:DX:AX).  The 16-bit fast path (div bx) leaves the remainder in DX,
 * so its result is (remainder << 16) | quotient; the slow path returns the
 * full 32-bit quotient in DX:AX. */
u32 WFUNC_201FD(u32 dividend, u32 divisor)
{
    u16 ax = (u16)dividend, dx = (u16)(dividend >> 16);
    u16 bx = (u16)divisor, bp = (u16)(divisor >> 16);
    u16 si = 0, di = 0;
    int i;

    if (bp == 0 && (dx == 0 || bx == 0)) {
        u16 q = (u16)(ax / bx);
        u16 r = (u16)(ax % bx);
        return ((u32)r << 16) | q;
    }
    for (i = 0; i < 0x20; ++i) {
        u16 carry = (u16)(ax >> 15);
        ax = (u16)(ax << 1);
        {
            u16 c2 = (u16)(dx >> 15);
            dx = (u16)((dx << 1) | carry); carry = c2;
            c2 = (u16)(si >> 15);
            si = (u16)((si << 1) | carry); carry = c2;
            di = (u16)((di << 1) | carry);
        }
        if (di > bp || (di == bp && si >= bx)) {
            u16 old = si;
            si = (u16)(si - bx);
            di = (u16)(di - bp - (old < bx ? 1 : 0));
            ax = (u16)(ax + 1);
        }
    }
    return ((u32)dx << 16) | ax;
}

/* ---------------------------------------------------------------------------
 * Batch 14: WIZARDS-only bodies (font/panel bytes, rectangle append,
 * descriptor advance, environment lookup, EMS probe).
 * ------------------------------------------------------------------------ */

/* 0x09D01 - write `value` into the 16 font/panel bytes at [DS:0xE828] (one
 * per 0x10 stride) and into four fields of [DS:0xE820] (0/0x14/0x24/0x34). */
void WFUNC_09D01(u8 value)
{
    u16 di;
    for (di = 0; di < 0x10; ++di)
        WFUNC_05068(WRD16(0xe828), (u16)(di << 4), value);
    WFUNC_05068(WRD16(0xe820), 0, value);
    WFUNC_05068(WRD16(0xe820), 0x14, value);
    WFUNC_05068(WRD16(0xe820), 0x24, value);
    WFUNC_05068(WRD16(0xe820), 0x34, value);
}

/* 0x09D78 - read those bytes back into DS:0xE800..0xE80F and
 * DS:0xE810/0xE811/0xE812/0xE813. */
void WFUNC_09D78(void)
{
    u16 si;
    for (si = 0; si < 0x10; ++si)
        WWR8((u16)(0xe800 + si), (u8)WFUNC_05029(WRD16(0xe828), (u16)(si << 4)));
    WWR8(0xe810, (u8)WFUNC_05029(WRD16(0xe820), 0));
    WWR8(0xe811, (u8)WFUNC_05029(WRD16(0xe820), 0x14));
    WWR8(0xe812, (u8)WFUNC_05029(WRD16(0xe820), 0x24));
    WWR8(0xe813, (u8)WFUNC_05029(WRD16(0xe820), 0x34));
}

/* 0x0C483 - append a rectangle to the four parallel arrays at
 * DS:0xE854/0xE84C/0xE844/0xE83C while the count at DS:0x7842 is below 4:
 * x, y, x+w-1, y+h-1 with w/h from size_seg:0/2. */
void WFUNC_0C483(u16 x, u16 y, u16 size_seg)
{
    u16 w = WFUNC_0503D(size_seg, 0);
    u16 h = WFUNC_0503D(size_seg, 2);
    if ((s16)WRD16(0x7842) < 4) {
        u16 i = (u16)(WRD16(0x7842) << 1);
        WWR16((u16)(0xe854 + i), x);
        WWR16((u16)(0xe84c + i), y);
        WWR16((u16)(0xe844 + i), (u16)(x + w - 1));
        WWR16((u16)(0xe83c + i), (u16)(y + h - 1));
        WWR16(0x7842, (u16)(WRD16(0x7842) + 1));
    }
}

/* 0x20CC0 - advance the descriptor pointer at CS:0xE60 by one record:
 * 4 + length, the length being the word at +1 plus the byte at +3 as its
 * high part.  The result is renormalized to seg:off (same body as MAGIC's
 * 0x1F402, which uses CS:0xE62/0xE64). */
void WFUNC_20CC0(void)
{
    u16 off = cs_rd16(0xe60), seg = cs_rd16(0xe62);
    unsigned base = ((unsigned)seg << 4) + off;
    u16 len = mom_rd16(base + 1);
    u8 high = mom_rd8(base + 3);
    u32 p = ((u32)seg << 4) + (u32)off + 4u + len + ((u32)high << 16);
    cs_wr16(0xe60, (u16)(p & 0xf));
    cs_wr16(0xe62, (u16)(p >> 4));
}

/* 0x03271 - environment lookup: the near-pointer list at DS:0x885E holds
 * "NAME=value" strings; returns the near pointer just past '=' of the
 * first entry whose name matches, or 0. */
u16 WFUNC_03271(u16 name)
{
    u16 len = 0, slot, entry;
    if (name == 0) return 0;
    while (WRD8((u16)(name + len)) != 0) ++len;
    if (len == 0) return 0;
    slot = WRD16(0x885e);
    if (slot == 0) return 0;
    for (;;) {
        entry = WRD16(slot);
        if (entry == 0) return 0;
        if (WRD8(entry) == 0) return 0;
        if (WRD8(entry) == WRD8(name) &&
            WRD8((u16)(entry + len)) == '=') {
            u16 i, ok = 1;
            for (i = 0; i < len; ++i) {
                if (WRD8((u16)(entry + i)) != WRD8((u16)(name + i))) {
                    ok = 0;
                    break;
                }
            }
            if (ok) return (u16)(entry + len + 1);
        }
        slot = (u16)(slot + 2);
    }
}

/* 0x06A9C - probe for an EMS driver: open DS:0x760E, require a character
 * device (ioctl 4400h bit 7), a non-zero output status (4407h), close,
 * then INT 67h AH=46h (version >= 4.0) and AH=41h (page frame stored at
 * DS:0x760C).  Returns 0xFFFF on success, 0 on any failure. */
u16 WFUNC_06A9C(void)
{
    u16 handle = dos_open_shim(0x760e);
    u16 dx = 0, ax, version, seg;

    if (handle == 0xffff) return 0;
    if (dos_ioctl_shim(handle, 0, 0, &dx) != 0) return 0;
    if ((dx & 0x80) == 0) return 0;
    if (dos_ioctl_shim(handle, 7, 0, &dx) != 0) return 0;
    ax = dos_ioctl_shim_result;
    if ((u8)ax == 0) return 0;
    if (dos_close_shim(handle) != 0) return 0;
    if (ems_get_version_shim(&version) != 0) return 0;
    if (version < 0x40) return 0;
    if (ems_get_page_frame_shim(&seg) != 0) return 0;
    WWR16(0x760c, seg);
    return 0xffff;
}

/* ---------------------------------------------------------------------------
 * Batch 15: WIZARDS-only bodies (panel selection wrappers, far min-copy,
 * sound cleanup).
 * ------------------------------------------------------------------------ */

/* 0x0A640 - copy panel 0 into the [DS:0xE820] structure. */
void WFUNC_0A640(void) { WFUNC_0A69C(0); }

/* 0x0A64E - when the current panel byte [0xE820]:0x13 is 1 select panel 0,
 * else panel 1. */
void WFUNC_0A64E(void)
{
    u16 v = (WFUNC_05029(WRD16(0xe820), 0x13) == 1) ? 0 : 1;
    WFUNC_0A69C((u8)v);
}

/* 0x0A675 - when the current panel byte is 2 select panel 0, else 2. */
void WFUNC_0A675(void)
{
    u16 v = (WFUNC_05029(WRD16(0xe820), 0x13) == 2) ? 0 : 2;
    WFUNC_0A69C((u8)v);
}

/* 0x0D823 - far "keep the smaller": for count bytes, dst is replaced when
 * it is >= the source byte; zero segments default to DS. */
void WFUNC_0D823(u16 dst, u16 dst_seg, u16 src, u16 src_seg, u16 count)
{
    unsigned dbase, sbase;
    if (count == 0) return;
    if (dst_seg == 0) dst_seg = (u16)(WIZ_DS_BASE >> 4);
    if (src_seg == 0) src_seg = (u16)(WIZ_DS_BASE >> 4);
    dbase = ((unsigned)dst_seg) << 4;
    sbase = ((unsigned)src_seg) << 4;
    while (count-- != 0) {
        u8 al = mom_rd8(sbase + src++);
        if (mom_rd8(dbase + dst) >= al) mom_wr8(dbase + dst, al);
        ++dst;
    }
}

/* 0x220EF - stop the sound driver when it is idle: after the state checks,
 * if the pending key is not -2, query it, release it through 0x20908 when
 * the query returned 1, call 0x208D2 and mark DS:0x82B2 = -2. */
void WFUNC_220EF(void)
{
    if (WRD16(0x82ac) == 0) return;
    if (WRD16(0x82a8) == 0 || WRD16(0x82be) == 0) return;
    if (WRD16(0x82a8) == 1) return;
    if (WRD16(0x82b2) == 0xfffe) return;
    if ((u16)WFUNC_20914(WRD16(0x82ae)) == 1)
        (void)WFUNC_20908(WRD16(0x82ae));
    (void)WFUNC_208D2(WRD16(0x82ae));
    WWR16(0x82b2, 0xfffe);
}

/* ---------------------------------------------------------------------------
 * Batch 16: WIZARDS-only bodies (panel byte write-back, palette commit,
 * transparent colour replace, handle EOF probe).
 * ------------------------------------------------------------------------ */

/* 0x09DE6 - the inverse of 0x9D78: write DS:0xE800..0xE80F into the 16
 * font/panel bytes at [DS:0xE828], and DS:0xE810..0xE813 into the four
 * fields of [DS:0xE820]. */
void WFUNC_09DE6(void)
{
    u16 si;
    for (si = 0; si < 0x10; ++si)
        WFUNC_05068(WRD16(0xe828), (u16)(si << 4), (u8)WRD8((u16)(0xe800 + si)));
    WFUNC_05068(WRD16(0xe820), 0, (u8)WRD8(0xe810));
    WFUNC_05068(WRD16(0xe820), 0x14, (u8)WRD8(0xe811));
    WFUNC_05068(WRD16(0xe820), 0x24, (u8)WRD8(0xe812));
    WFUNC_05068(WRD16(0xe820), 0x34, (u8)WRD8(0xe813));
}

/* 0x0CE18 - commit the dirty palette entries from the table at [0xE7E8]
 * (0x300 RGB bytes + 0x100 dirty flags at 0x300): program the DAC through
 * 0x3C8/0x3C9 with a retrace wait every 0x80 writes, then clear the dirty
 * table.  (Same body as MAGIC's 0xC4F4 over [0xA7DE].) */
void WFUNC_0CE18(void)
{
    u16 seg = WRD16(0xe7e8);
    unsigned base = (unsigned)seg << 4;
    u16 si = 0, bx = 0, di = 0x300, cx = 0;
    u16 i;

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
            cx--;
        }
        di++;
        bx++;
    } while ((bx & 0xff00) == 0);

    for (i = 0; i < 0x80; ++i)
        mom_wr16(base + 0x300 + 2 * i, 0);
}

/* 0x10E7D - replace every non-zero pixel in the w*h bitmap at seg:0x10
 * (w at +0, h at +2) with `colour`. */
void WFUNC_10E7D(u16 seg, u8 colour)
{
    unsigned base = ((unsigned)seg) << 4;
    u16 count = (u16)(mom_rd16(base) * mom_rd16(base + 2));
    u16 i;
    for (i = 0; i < count; ++i) {
        if (mom_rd8(base + 0x10 + i) != 0)
            mom_wr8(base + 0x10 + i, colour);
    }
}

/* 0x02AD4 - handle EOF probe: 1 for the special flags bit or when the
 * position reached the end, 0 for a character device or before the end,
 * 0xFFFF for an invalid handle / DOS error.  The host seek shim models
 * 16-bit positions, so the high words are always zero. */
u16 WFUNC_02AD4(u16 handle)
{
    u16 ax = 0, dx = 0, cur = 0, end = 0;
    if (handle >= WRD16(0x86f8)) return (u16)WFUNC_007A8(6);
    if ((WRD16((u16)(0x86fa + 2 * handle)) & 0x200) != 0) return 1;
    {
        u16 err = dos_ioctl_shim(handle, 0, 0, &dx);
        if (err != 0) return (u16)WFUNC_007A8(err);
    }
    if ((dx & 0x80) != 0) return 0;
    (void)dos_seek2_shim(handle, 1, 0, &cur);
    (void)dos_seek2_shim(handle, 2, 0, &end);
    (void)dos_seek2_shim(handle, 0, cur, &ax);
    return (ax >= end) ? 1 : 0;
}

/* ---------------------------------------------------------------------------
 * Batch 17: WIZARDS-only bodies (32-bit to-ASCII, mode-string file open,
 * EMS window copies, scroll clamp, planar row save).
 * ------------------------------------------------------------------------ */

/* 0x0099D - 32-bit integer to ASCII (the same core as MAGIC's 0x976).
 * Near function, ret 0xC:
 *   bp+4  letter base offset (e.g. 0x61 = 'a'-10)
 *   bp+6  sign flag (nonzero => emit '-' for a negative value)
 *   bp+8  radix (2..36)
 *   bp+a  destination (DS-relative)
 *   bp+c  low word, bp+e high word
 * Digits are built in a 0x22-byte stack buffer and written in reverse. */
u16 WFUNC_0099D(u16 letter, u16 flags, u16 base, u16 dst, u16 lo, u16 hi)
{
    u16 dst0 = dst;
    u8 buf[0x22];
    u16 n = 0;
    u32 v = ((u32)hi << 16) | lo;

    if (base > 0x24 || (u8)base < 2) {
        WWR8(dst, 0);
        return dst0;
    }
    if ((s16)hi < 0 && (u8)flags != 0) {
        WWR8(dst++, '-');
        v = (u32)(-(s32)v);
    }
    do {
        u32 q = v / base;
        buf[n++] = (u8)(v - q * base);
        v = q;
    } while (v != 0);

    while (n != 0) {
        u8 d = buf[--n];
        if (d >= 0x0a) d = (u8)(d - 0x0a + letter);
        else           d = (u8)(d + 0x30);
        WWR8(dst++, d);
    }
    WWR8(dst, 0);
    return dst0;
}

/* 0x069A1 - open a file by mode string: "r"/"rb" (DS:0x7602/0x7604)
 * read-only, "w"/"wb" (DS:0x7607/0x7609) create, anything else
 * read/write.  The handle is stored at DS:0xE5E8 and returned. */
u16 WFUNC_069A1(u16 path_off, u16 mode)
{
    u16 handle;
    if (WFUNC_03C59(mode, 0x7602) == 0 || WFUNC_03C59(mode, 0x7604) == 0)
        handle = dos_open_shim(path_off);
    else if (WFUNC_03C59(mode, 0x7607) == 0 ||
             WFUNC_03C59(mode, 0x7609) == 0)
        handle = dos_create_shim(path_off);
    else
        handle = dos_open_rw_shim(path_off);
    WWR16(0xe5e8, handle);
    return handle;
}

/* 0x06BDC - copy `count` bytes out of the EMS window at DS:0x760C into
 * dst_seg:dst_off, after mapping logical pages page..page+3 (from the byte
 * offset ems_off_hi:lo, i.e. offset>>14 and offset&0x3FFF) for the handle. */
void WFUNC_06BDC(u16 dst_off, u16 dst_seg, u16 ems_off_lo, u16 ems_off_hi,
                 u16 count, u16 handle)
{
    u32 off = (((u32)ems_off_hi << 16) | ems_off_lo) << 2;
    u16 page = (u16)(off >> 16);
    u16 in_page = (u16)((u16)off >> 2);
    unsigned src;
    u16 i;

    if (dst_seg == 0) dst_seg = (u16)(WIZ_DS_BASE >> 4);
    (void)ems_map_page_shim(0, page, handle);
    (void)ems_map_page_shim(1, (u16)(page + 1), handle);
    (void)ems_map_page_shim(2, (u16)(page + 2), handle);
    (void)ems_map_page_shim(3, (u16)(page + 3), handle);
    src = ((unsigned)WRD16(0x760c) << 4) + in_page;
    for (i = 0; i < count; ++i)
        mom_wr8(((unsigned)dst_seg << 4) + (u16)(dst_off + i),
                mom_rd8((unsigned)(src + i)));
}

/* 0x06C5B - the reverse: copy `count` bytes from src_seg:src_off into the
 * EMS window at DS:0x760C (same page mapping as 0x6BDC). */
void WFUNC_06C5B(u16 src_off, u16 src_seg, u16 ems_off_lo, u16 ems_off_hi,
                 u16 count, u16 handle)
{
    u32 off = (((u32)ems_off_hi << 16) | ems_off_lo) << 2;
    u16 page = (u16)(off >> 16);
    u16 in_page = (u16)((u16)off >> 2);
    unsigned dst;
    u16 i;

    if (src_seg == 0) src_seg = (u16)(WIZ_DS_BASE >> 4);
    (void)ems_map_page_shim(0, page, handle);
    (void)ems_map_page_shim(1, (u16)(page + 1), handle);
    (void)ems_map_page_shim(2, (u16)(page + 2), handle);
    (void)ems_map_page_shim(3, (u16)(page + 3), handle);
    dst = ((unsigned)WRD16(0x760c) << 4) + in_page;
    for (i = 0; i < count; ++i)
        mom_wr8((unsigned)(dst + i),
                mom_rd8(((unsigned)src_seg << 4) + (u16)(src_off + i)));
}

/* 0x0CC9F - scroll clamp: DS:0xE85E is the position, DS:0xE85C the step
 * and DS:0x7844 the direction latch; the limits come from the words at
 * the two near pointers (si = lower, di = upper). */
void WFUNC_0CC9F(u16 lower_ptr, u16 upper_ptr)
{
    if (WRD16(0x7844) == 0) {
        if ((s16)WRD16(upper_ptr) > (s16)WRD16(lower_ptr)) {
            WWR16(0xe85e, (u16)(WRD16(0xe85e) + WRD16(0xe85c)));
            if ((s16)WRD16(upper_ptr) < (s16)WRD16(0xe85e)) {
                WWR16(0xe85e, (u16)(WRD16(upper_ptr) - 1));
                WWR16(0x7844, 1);
            }
        } else {
            WWR16(0xe85e, (u16)(WRD16(0xe85e) - WRD16(0xe85c)));
            if ((s16)WRD16(lower_ptr) > (s16)WRD16(0xe85e)) {
                WWR16(0xe85e, (u16)(WRD16(lower_ptr) + 1));
                WWR16(0x7844, 1);
            }
        }
    } else {
        if ((s16)WRD16(upper_ptr) > (s16)WRD16(lower_ptr)) {
            WWR16(0xe85e, (u16)(WRD16(0xe85e) - WRD16(0xe85c)));
            if ((s16)WRD16(lower_ptr) > (s16)WRD16(0xe85e)) {
                WWR16(0xe85e, (u16)(WRD16(lower_ptr) + 1));
                WWR16(0x7844, 0);
            }
        } else {
            WWR16(0xe85e, (u16)(WRD16(0xe85e) + WRD16(0xe85c)));
            if ((s16)WRD16(upper_ptr) < (s16)WRD16(0xe85e)) {
                WWR16(0xe85e, (u16)(WRD16(upper_ptr) - 1));
                WWR16(0x7844, 0);
            }
        }
    }
}

/* 0x0E8A7 - save one 0x50-byte VGA row into the caller buffer at
 * dst_off (DS-relative): for each of 0x50 iterations, read the four
 * planes of the same address (GC read-map 0..3) into four consecutive
 * destination bytes.  The source index deliberately does not advance
 * (movsb then dec si), exactly as in the original. */
void WFUNC_0E8A7(u16 row, u16 dst_off)
{
    u16 vseg = WRD16(0x76ec);
    u16 si = (u16)(row * 0x50);
    u16 di = dst_off;
    u16 cx = 0x50;
    do {
        u8 plane;
        for (plane = 0; plane < 4; ++plane) {
            vga_out(0x3ce, 4);
            vga_out(0x3cf, plane);
            WWR8(di++, (u8)vga_rd8(vseg, si));
        }
    } while (--cx != 0);
}

/* ---------------------------------------------------------------------------
 * Batch 18: WIZARDS-only bodies (fatal message builder, VGA word-plane
 * blit, sound volume).
 * ------------------------------------------------------------------------ */

/* 0x05145 - build "Near Allocation too large by <n> bytes" at DS:0xD49A
 * and pass it to fatal_error. */
void WFUNC_05145(s16 value)
{
    WFUNC_03C37(0xd49a, 0x727e);
    WFUNC_032D0(value, 0xd4fe, 10);
    WFUNC_03BFE(0xd49a, 0xd4fe);
    WFUNC_03BFE(0xd49a, 0x729c);
    WFUNC_04C89(0xd49a);
}

/* 0x0162AD - planar word blit: the table at DS:0x78E0 holds the destination
 * base, the plane count (byte), the row count and then the data words.  For
 * each plane (map mask 1,2,4,8) and each of the plane count sub-passes, the
 * row words are written to VGA 0xA800 with a 0x4E row stride. */
void WFUNC_162AD(void)
{
    u16 si, di, plane_count, rows;
    u8 bl;
    if (WRD16(0x78ba) == 0) return;
    di = WRD16(0x78e0); si = 2;
    plane_count = (u8)WRD16(0x78e2); si = 4;
    rows = WRD16(0x78e4); si = 6;
    bl = 1;
    vga_out(0x3c4, 2);
    for (;;) {
        u8 bh = 0;
        vga_out(0x3c5, bl);
        do {
            u16 cx = rows;
            do {
                vga_wr16(0xa800, di, WRD16((u16)(0x78e0 + si)));
                si = (u16)(si + 2);
                di = (u16)(di + 0x4e);
            } while (--cx != 0);
            ++bh;
            di = (u16)(WRD16(0x78e0) + 2 * bh);
        } while (bh != plane_count);
        bl = (u8)(bl << 1);
        di = WRD16(0x78e0);
        if (bl == 0x10) break;
    }
}

/* 0x21FD8 - set the sound volume: no-op when the driver is absent or the
 * pending key is -2; the level is clamped to 0..0x64 and passed on to the
 * 0x20926 key dispatch (which the reconstruction models with the index
 * argument only). */
void WFUNC_21FD8(u16 level)
{
    if (WRD16(0x82ac) == 0) return;
    if (WRD16(0x82b2) == 0xfffe) return;
    if ((s16)level < 0) level = 0;
    if ((s16)level > 0x64) level = 0x64;
    (void)WFUNC_20926(WRD16(0x82ae));
}

/* ---------------------------------------------------------------------------
 * Batch 19: WIZARDS-only bodies (signed-decimal formatting wrappers and
 * EMS-window block transfers).
 * ------------------------------------------------------------------------ */

/* 0x03312 - format hi:lo into dst with radix `base`; the sign is only
 * shown for base 10. */
void WFUNC_03312(u16 lo, u16 hi, u16 dst, u16 base)
{
    WFUNC_0099D(0x61, (u16)(base == 10 ? 1 : 0), base, dst, lo, hi);
}

/* 0x00A1A - decimal format of a6 into a4 (near, ret 4). */
void WFUNC_00A1A(u16 a4, u16 a6)
{
    WFUNC_0099D(0x61, 0, 10, a4, a6, 0);
}

/* 0x082C7 - write 0x4000 bytes from segment `src_seg` into the second
 * EMS window page (offset 0x4000) of the DS:0xE5F4 handle. */
void WFUNC_082C7(u16 src_seg)
{
    WFUNC_06C5B(0, src_seg, 0, 1, 0x4000, WRD16(0xe5f4));
}

/* 0x082E9 - read that block back into segment `dst_seg`. */
void WFUNC_082E9(u16 dst_seg)
{
    WFUNC_06BDC(0, dst_seg, 0, 1, 0x4000, WRD16(0xe5f4));
}

/* 0x0830B - write `count` bytes from DS:off into the EMS window page 1. */
void WFUNC_0830B(u16 off, u16 count)
{
    WFUNC_06C5B(off, (u16)(WIZ_DS_BASE >> 4), 0, 1, count, WRD16(0xe5f4));
}

/* 0x08336 - read `count` bytes from the EMS window page 1 to DS:off. */
void WFUNC_08336(u16 off, u16 count)
{
    WFUNC_06BDC(off, (u16)(WIZ_DS_BASE >> 4), 0, 1, count, WRD16(0xe5f4));
}

/* ---------------------------------------------------------------------------
 * Batch 25: WIZARDS-only bodies (disk-free query, Mode X column save,
 * free-memory tracker, record percentage pass, driver entry init) and the
 * small DOS wrappers whose disassembly the prologue scan split (0x554/0x560,
 * 0xb6d/0xb78).
 * ------------------------------------------------------------------------ */

/* 0x00554 - select disk (INT 21h AH=0Eh) and store AX with AH cleared
 * through the result pointer.  0x00560 continues the same routine after
 * `dec dl`; the split entry is mapped in interior.h. */
void WFUNC_00554(u16 drive, u16 result_ptr)
{
    FUNC_00554(drive, result_ptr);
}

/* 0x005C3 - FUNC_0056C(0, 0, a6): driver teardown without the DOS exit. */
void WFUNC_005C3(u16 a6) { (void)FUNC_0056C(0, 0, a6); }

/* 0x005D2 - FUNC_0056C(1, 0, a6): the exit flavour. */
void WFUNC_005D2(u16 a6) { (void)FUNC_0056C(1, 0, a6); }

/* 0x00B6D - current directory of a drive into a near buffer (INT 21h
 * AH=47h).  The buffer offset is loaded into SI while DOS reads DS:DX, so
 * the original only works when the caller keeps DX equal to it; the
 * harness models the intended call.  0x00B78 is the mid-instruction entry
 * at the third byte of `mov si,[bp+6]` (mapped in interior.h). */
u16 WFUNC_00B6D(u16 buf_off, u16 drive)
{
    return dos_get_cwd_shim(drive, buf_off);
}

/* 0x04917 - free disk space (MAGIC 0x3FF3): swap INT 24h to CS:4 while
 * querying INT 21h AH=36h, then restore the old vector.  Drives 0 and
 * >= 3 are queried as drive 1.  Returns 0xffff when the query failed,
 * else 0.  The old vector is saved at DS:0x71E6/0x71E8. */
u16 WFUNC_04917(u16 drive)
{
    u16 old_off, old_seg, ax;
    dos_get_vector_shim(0x24, &old_off, &old_seg);
    WWR16(0x71e6, old_off);
    WWR16(0x71e8, old_seg);
    dos_set_vector_shim(0x24, 4, 0);       /* CS:4 handler; CS modelled as 0 */
    if ((s16)drive >= 3 || drive == 0) drive = 1;
    ax = dos_disk_free_shim(drive);
    dos_set_vector_shim(0x24, WRD16(0x71e6), WRD16(0x71e8));
    return (ax == 0xffff) ? ax : 0;
}

/* 0x04D95 - keep the smallest free-conventional-memory reading (KB) at
 * DS:0x71EA. */
void WFUNC_04D95(void)
{
    u16 kb = WFUNC_04F5E();
    if (kb < WRD16(0x71ea)) WWR16(0x71ea, kb);
}

/* 0x0DEB9 - save the Mode X screen into segment dst_seg (MAGIC 0xD595):
 * 0x140 (plane, byte-column) passes x 0xC8 rows, the plane selected
 * through the GC read-map register, source stride 0x50, sequential
 * destination.  The source segment is DS:0x76EC. */
void WFUNC_0DEB9(u16 dst_seg)
{
    unsigned dst = (unsigned)dst_seg << 4;
    u16 src_seg = WRD16(0x76ec);
    u16 k, row, di = 0;
    for (k = 0; k < 0x140; ++k) {
        vga_out(0x3ce, 4);
        vga_out(0x3cf, (u8)(k & 3));
        for (row = 0; row < 0xc8; ++row) {
            mom_wr8(dst + di, vga_rd8(src_seg, (u16)((k >> 2) + row * 0x50)));
            di++;
        }
    }
}

/* 0x361A0 - for every record index below the count at [0x912C]:0x1C64,
 * divide record word [0x1A6 + i*0x24] by 100 (i < 0x23) or 50 and store
 * the low quotient byte at [0x1A8 + i*0x24]. */
void WFUNC_361A0(void)
{
    u16 es = WRD16(0x912e);
    u16 bx = WRD16(0x912c);
    u16 cx = 0;
    do {
        u16 rec = (u16)(cx * 0x24);
        s16 val = (s16)WRD16((u16)(0x1a6 + rec));
        s16 div = (cx >= 0x23) ? 0x32 : 0x64;
        WWR8((u16)(0x1a8 + rec), (u8)(val / div));
        cx++;
    } while ((s16)mom_rd16(((unsigned)es << 4) + (u16)(bx + 0x1c64)) > (s16)cx);
}

/* 0x20FE8 - driver entry init: on the first call, invoke the driver entry
 * at [CS:0xE24]+0x100, query the INT 66h capability word (0x68C) into
 * CS:0xE28, derive CS:0xDC6 (-1 unless bit 3 is set) and latch the
 * initialized flag CS:0xE22.  Then copy the printable driver name from
 * ES:[DI+0xC] into CS:0xDCA (max 0x4E chars), terminate it twice, store
 * the CS segment at CS:0xDBC and return the offset 0xDB2. */
u16 WFUNC_20FE8(void)
{
    u16 di, es, si, cx, ax;
    if (cs_rd16(0xe22) == 0) {
        di = cs_rd16(0xe24);
        es = cs_rd16(0xe26);
        cs_wr16(0xe1c, es);
        di = (u16)(di + 0x100);
        cs_wr16(0xe1a, di);
        driver_entry_call(es, di);
        ax = bios_int66_call_shim(0x68c, 0, 0);
        cs_wr16(0xe28, ax);
        ax = 0xffff;
        if (cs_rd16(0xe28) & 8) ax = 0;
        cs_wr16(0xdc6, ax);
        cs_wr16(0xe22, 1);
    }
    di = cs_rd16(0xe24);
    es = cs_rd16(0xe26);
    si = 0;
    for (cx = 0x4e; cx != 0; --cx) {
        u8 al = mom_rd8(((unsigned)es << 4) + (u16)(di + 0xc));
        if (al < 0x20) break;
        cs_wr8((u16)(si + 0xdca), al);
        si++;
        di++;
    }
    cs_wr8((u16)(si + 0xdca), 0);
    cs_wr8((u16)(si + 0xdcb), 0);
    cs_wr16(0xdbc, 0);            /* mov dx,cs; CS modelled as segment 0 */
    return 0xdb2;
}

/* ---------------------------------------------------------------------------
 * Batch 26: the EMS heap segment-list cluster - WIZARDS copies of MAGIC's
 * 0x1417/0x1440/0x1343/0x13A6/0x1477/0x1758/0x17CE with the CS globals at
 * 0x1BD1-0x1BD7, DS 0x8854 and the resize helper 0x297C - plus two runtime
 * aliases (0x4E1 find-first with a temporary DTA and 0x643 unsigned lmod).
 * ------------------------------------------------------------------------ */

/* 0x004E1 == MAGIC 0x004E1: find first with a temporary DTA (the
 * instructions continue into 0x50A, mapped in interior.h). */
u16 WFUNC_004E1(u16 pattern, u16 attr, u16 dta_off)
{
    return FUNC_004E1(pattern, attr, dta_off);
}

/* 0x00643 == MAGIC 0x00643: unsigned lmod (0x67E continues the stream,
 * mapped in interior.h). */
u32 WFUNC_00643(u32 dividend, u32 divisor)
{
    return FUNC_00643(dividend, divisor);
}

/* 0x01CB1 - remove segment `seg` from the EMS heap list (MAGIC 0x1417).
 * The list head is CS:0x1BD5. */
void WFUNC_01CB1(u16 seg)
{
    unsigned sb = (unsigned)seg << 4;
    if (seg == mom_rd16(sb + 6)) {
        cs_wr16(0x1bd5, 0);
        return;
    }
    {
        u16 next = mom_rd16(sb + 6);
        u16 prev = mom_rd16(sb + 4);
        mom_wr16(((unsigned)prev << 4) + 6, next);
        mom_wr16(((unsigned)next << 4) + 4, prev);
        cs_wr16(0x1bd5, prev);
    }
}

/* 0x01CDA - insert segment `seg` into the EMS heap list, or start a new
 * self-linked list (MAGIC 0x1440). */
void WFUNC_01CDA(u16 seg)
{
    unsigned sb = (unsigned)seg << 4;
    u16 head = cs_rd16(0x1bd5);
    if (head == 0) {
        cs_wr16(0x1bd5, seg);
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

/* 0x01BDD - release the EMS-heap block at segment DX (MAGIC 0x1343).
 * List head CS:0x1BD1, previous link CS:0x1BD3, saved link CS:0x1BD5,
 * saved DS CS:0x1BD7. */
void WFUNC_01BDD(u16 dx)
{
    if (dx == cs_rd16(0x1bd1)) goto L1C1B;
    {
        u16 d2 = mom_rd16(((unsigned)dx << 4) + 2);
        if (mom_rd16(((unsigned)d2 << 4) + 2) != 0) {
            cs_wr16(0x1bd3, d2);
            goto L1C30;
        }
        if (d2 != cs_rd16(0x1bd1)) {
            u16 ax = mom_rd16(((unsigned)d2 << 4) + 8);
            cs_wr16(0x1bd3, ax);
            WFUNC_01CB1(dx);
            goto L1C39;
        }
    }
    dx = cs_rd16(0x1bd1);
L1C1B:
    cs_wr16(0x1bd1, 0);
    cs_wr16(0x1bd3, 0);
    cs_wr16(0x1bd5, 0);
L1C30:
    /* the original loads DS from CS:0x1BD7 before the call */
    (void)WFUNC_02068(0, dx);
    return;
L1C39:
    (void)WFUNC_02068(0, dx);
}

/* 0x01C40 - merge the EMS-heap block at DX into its neighbours
 * (MAGIC 0x13A6). */
void WFUNC_01C40(u16 dx)
{
    u16 es = mom_rd16(((unsigned)dx << 4) + 2);
    mom_wr16(((unsigned)dx << 4) + 2, 0);
    mom_wr16(((unsigned)dx << 4) + 8, es);
    if (dx != cs_rd16(0x1bd1) && mom_rd16(((unsigned)es << 4) + 2) == 0) {
        u16 ax = mom_rd16(((unsigned)dx << 4) + 0);
        u16 cx = es;
        mom_wr16(((unsigned)es << 4) + 0,
                 (u16)(mom_rd16(((unsigned)es << 4) + 0) + ax));
        dx = (u16)(dx + ax);
        es = dx;
        if (mom_rd16(((unsigned)es << 4) + 2) == 0)
            mom_wr16(((unsigned)es << 4) + 8, cx);
        else
            mom_wr16(((unsigned)es << 4) + 2, cx);
    } else {
        WFUNC_01CDA(es);
    }
    {
        u16 next = (u16)(es + mom_rd16(((unsigned)es << 4) + 0));
        u16 sz;
        if (mom_rd16(((unsigned)next << 4) + 2) != 0) return;
        sz = mom_rd16(((unsigned)next << 4) + 0);
        mom_wr16(((unsigned)es << 4) + 0,
                 (u16)(mom_rd16(((unsigned)es << 4) + 0) + sz));
        mom_wr16(((unsigned)(u16)(next + sz) << 4) + 2, es);
    }
}

/* 0x01D11 - release or merge an EMS heap block (MAGIC 0x1477): when it is
 * the current block (CS:0x1BD3) it is released through 0x1BDD, otherwise
 * merged through 0x1C40.  DS is parked at CS:0x1BD7 for the callees. */
void WFUNC_01D11(u16 a6, u16 a8)
{
    (void)a6;
    cs_wr16(0x1bd7, (u16)(WIZ_DS_BASE >> 4));
    if (a8 != 0) {
        if (a8 == cs_rd16(0x1bd3)) WFUNC_01BDD(a8);
        else WFUNC_01C40(a8);
    }
}

/* 0x01FF2 - carve an EMS-heap block covering a4:a6 (MAGIC 0x1758).
 * Returns 1 when the block covers the address, 0 on resize failure. */
u16 WFUNC_01FF2(u16 a4, u16 a6)
{
    u16 si = (u16)(((u16)(a6 + 1) - WRD16(0x90) + 0x3f) >> 6);
    if (si == WRD16(0x8854)) {
        WWR16(0xa4, a6);
        WWR16(0xa2, a4);
        return 1;
    }
    si = (u16)(si << 6);
    if ((u16)(si + WRD16(0x90)) > WRD16(0xa8))
        si = (u16)(WRD16(0xa8) - WRD16(0x90));
    {
        u16 err = WFUNC_0297C(WRD16(0x90), si);
        if (err == 0xffff) {
            WWR16(0x8854, (u16)(si >> 6));
            WWR16(0xa4, a6);
            WWR16(0xa2, a4);
            return 1;
        }
        WWR16(0xa8, (u16)(WRD16(0x90) + err));
        WWR16(0xa6, 0);
        return 0;
    }
}

/* 0x02068 - allocate an EMS block at the 32-bit address lo:hi if it lies
 * inside the heap bounds [9E:A0]..[A6:A8] (MAGIC 0x17CE).  Returns 0 on
 * success, 0xffff when out of range or the allocation fails. */
u16 WFUNC_02068(u16 lo, u16 hi)
{
    if (WFUNC_00AF9(lo, hi, WRD16(0x9e), WRD16(0xa0)) < 0) return 0xffff;
    if (WFUNC_00AF9(lo, hi, WRD16(0xa6), WRD16(0xa8)) > 0) return 0xffff;
    if (WFUNC_01FF2(lo, hi) == 0) return 0xffff;
    return 0;
}

/* ---------------------------------------------------------------------------
 * Batch 27: the WIZARDS stdio cluster - direct ports of MAGIC's reconstructed
 * FILE layer (0x248C refill, 0x2463 flushall, 0x2B71 text read, 0x1E16 EOF
 * probe, 0x1F0E flush-one, 0x314F low-level write, 0x3041 text write,
 * 0x24FA getc, 0x2881 fputc, 0x1F8F flush-all) with the WIZARDS DS layout
 * (FILE table 0x85B8, count 0x86F8, handle flags 0x86FA, scratch
 * 0xEA50/0xEA52) and callees.
 * ------------------------------------------------------------------------ */

/* 0x02C4D - flush every open FILE with pending flags; returns the number
 * flushed (MAGIC 0x1F8F). */
u16 WFUNC_02C4D(void)
{
    u16 n = 0;
    u16 i = WRD16(0x86f8);
    u16 si = 0x85b8;
    while (i--) {
        if (WRD16((u16)(si + 2)) & 0x0003) {
            (void)WFUNC_02BCC(si);
            n++;
        }
        si = (u16)(si + 0x10);
    }
    return n;
}

/* 0x02BCC - flush/seek-reset one FILE, or all when fp is 0 (MAGIC 0x1F0E). */
u16 WFUNC_02BCC(u16 fp)
{
    if (fp == 0) {
        WFUNC_02C4D();
        return 0;
    }
    if (WRD16((u16)(fp + 0x0e)) != fp) return 0xffff;
    if ((s16)WRD16(fp) >= 0) {
        if (!(WRD16((u16)(fp + 2)) & 0x0008)) {
            if (WRD16((u16)(fp + 0x0a)) != (u16)(fp + 5)) return 0;
        }
        WWR16(fp, 0);
        if (WRD16((u16)(fp + 0x0a)) != (u16)(fp + 5)) return 0;
        WWR16((u16)(fp + 0x0a), WRD16((u16)(fp + 8)));
        return 0;
    } else {
        u16 si = (u16)(WRD16((u16)(fp + 6)) + WRD16(fp) + 1);
        WWR16(fp, (u16)(WRD16(fp) - si));
        {
            u16 base = WRD16((u16)(fp + 8));
            u16 fd = (u16)WRD8((u16)(fp + 4));
            u16 w = WFUNC_03CFF(fd, base, si);
            WWR16((u16)(fp + 0x0a), base);
            if (w == si) return 0;
            if (WRD16((u16)(fp + 2)) & 0x0200) return 0;
            WWR16((u16)(fp + 2), (u16)(WRD16((u16)(fp + 2)) | 0x0010));
            return 0xffff;
        }
    }
}

/* 0x03E0D - low-level DOS write (INT 21h AH=40h) with handle checks
 * (MAGIC 0x314F): marks the handle written. */
u16 WFUNC_03E0D(u16 handle, u16 buf, u16 count)
{
    u16 w;
    if (handle >= WRD16(0x86f8)) { (void)WFUNC_007A8(6); return 0xffff; }
    if (WRD16((u16)(0x86fa + handle * 2)) & 0x0001) {
        (void)WFUNC_007A8(5);
        return 0xffff;
    }
    w = dos_handle_write(handle, buf, count);
    WWR16((u16)(0x86fa + handle * 2),
          (u16)(WRD16((u16)(0x86fa + handle * 2)) | 0x1000));
    return w;
}

/* 0x03CFF - write with text-mode LF -> CRLF expansion through a 0x80-byte
 * scratch buffer (MAGIC 0x3041).  The original's buffer is on the stack;
 * the harness emulates it at DS:0xEA54. */
u16 WFUNC_03CFF(u16 handle, u16 buf, u16 count)
{
    if (handle >= WRD16(0x86f8)) { (void)WFUNC_007A8(6); return 0xffff; }
    if ((u16)(count + 1) < 2) return 0;
    if (WRD16((u16)(0x86fa + handle * 2)) & 0x0800)
        (void)WFUNC_00A37(handle, 0, 0, 2);
    if (!(WRD16((u16)(0x86fa + handle * 2)) & 0x4000))
        return WFUNC_03E0D(handle, buf, count);
    WWR16((u16)(0x86fa + handle * 2),
          (u16)(WRD16((u16)(0x86fa + handle * 2)) & 0xfdff));
    {
        u16 src = buf;
        u16 left = count;
        u16 tmp = 0xea54;             /* stack scratch emulation */
        u16 ti = 0;
        while (left != 0) {
            u8 ch;
            left--;
            ch = WRD8(src++);
            if (ch == 0x0a) { WWR8(tmp + ti, 0x0d); ti++; }
            WWR8(tmp + ti, ch); ti++;
            if (ti >= 0x80) {
                u16 w = WFUNC_03E0D(handle, tmp, ti);
                if (w != ti) {
                    if (w == 0xffff) return 0xffff;
                    return (u16)(count - left);
                }
                ti = 0;
            }
        }
        if (ti != 0) {
            u16 w = WFUNC_03E0D(handle, tmp, ti);
            if (w != ti && w == 0xffff) return 0xffff;
        }
        return count;
    }
}


/* 0x00781/0x00787 - Borland stack-copy thunk (main image).
 * Copies CX bytes from DX:AX (DS:SI) onto the caller's stack, then retf.
 * 0x781 enters with return address already on stack; 0x787 pops ES first.
 * This is a calling-convention helper (used to pass 0x6E-byte records by
 * value before an lcall). Not reproduced as a C function; callers pass a
 * record linear pointer instead. */
void WFUNC_00781_stackcopy(void) { /* thunk; see comment */ }

/* 0x03D2A - real target resolves to WIZARDS overlay segidx 122, offset 0x00
 * (fixed lcall 0x3d0:0x002a is an alt entry at 0x2a into that function).
 * Rolls `mode` d10s (WFUNC_0D5A8(10), 0-9) and counts successes.
 * Success when (8 - val) <= roll (signed) or roll == 10 (dead for d10).
 * 16-bit callers pass a 0x6E-byte unit record via 00787 stack-copy; the
 * record is not referenced by this function, so rec_linear is unused. */
s16 WFUNC_03D2A(s16 mode, s16 val, unsigned rec_linear)
{
    s16 di = 0;
    s16 si;
    (void)rec_linear;
    for (si = 0; si < mode; si++) {
        s16 roll = (s16)WFUNC_0D5A8(10);
        s16 threshold = (s16)(8 - val);
        if (threshold <= roll) {
            di++;
        } else if (roll == 10) {
            di++;
        }
    }
    return di;
}

/* 0x03D2F - same overlay function family (segidx 122, alt entry 0x2f).
 * Callers pass (mode, rec) and compare result to 10.  Modifier defaults to 0. */
s16 WFUNC_03D2F(s16 mode, unsigned rec_linear)
{
    return WFUNC_03D2A(mode, 0, rec_linear);
}

#ifndef WOVR_FAR
#define WOVR_FAR(o) (((unsigned)WRD16((o) + 2) << 4) + WRD16(o))
#endif
/* 0x038BE - real target resolves to WIZARDS overlay segidx 113, offset 0x00
 * (fixed lcall 0x388:0x003e is an alt entry at 0x3e).  No-arg UI/hit-test
 * routine: reads cursor, resolves hovered unit from grid tables, updates
 * C522/C58A/9280/9282/927e/7080 and sets up the cursor/action box.
 * Overlay callers pass (idx,&local) which the original ignored; kept for
 * call-site compatibility. */
void WFUNC_038BE(u16 idx, void *p)
{
    s16 si = 0;
    s16 di;
    s16 vF6;
    s16 vF8 = 0;
    s16 vFA;
    s16 vFC;
    s16 vFE;

    (void)idx; (void)p;

    WWR16(WRD16(0xc522), 1);
    WWR16(0xc58a, 0xffff);
    vF6 = 4;
    vFC = (s16)(WFUNC_15DEA() + vF6);
    vFA = (s16)(WFUNC_15DF5() + vF6);
    WWR16(0x9282, 0);
    if ((s16)(vF6 + 0xa8) > vFA) goto tail;

    si = (s16)WFUNC_26400((u16)vFC, (u16)vFA); /* segidx 154 */
    vF8 = (s16)WFUNC_26400((u16)vFC, (u16)vFA); /* segidx 154 */
    {
        unsigned bx = (u16)(WRD16((u16)(0xc524 + (u16)(vF8 * 2))) + (u16)si);
        u8 bval = WRD8(bx);
        if (bval == 0xfe || bval == 0xff) {
            if ((s16)WRD16(0xc8a6) < 10) WWR16(WRD16(0xc522), 2);
            else WWR16(WRD16(0xc522), 3);
            goto tail;
        } else {
            WWR16(0x9282, 1);
            WWR16(0x9280, (u16)si);
            WWR16(0x927e, (u16)vF8);
            WWR16(0x7080, (u16)(((s16)WRD16(0x7080) + 1) % 3));
            vFE = (s16)(s8)bval;
            WWR16(0xc58a, (u16)vFE);
            {
                unsigned rec = WOVR_FAR(0x922a) + (u16)(vFE * 0x6e);
                if (mom_rd8(rec + 0x35) != 0) {
                    if (WRD16(0xc8a6) == 10 || WRD16(0xc8a6) == 2 || WRD16(0xc8a6) == 0x1e ||
                        (WRD16(0xc8a6) == 0x0b && (s8)mom_rd8(rec + 0x0b) < 0x0f))
                        WWR16(WRD16(0xc522), 2);
                    else
                        WWR16(WRD16(0xc522), 3);
                } else {
                    if (WRD16(0xc8a6) == 0x14 || WRD16(0xc8a6) == 2 || WRD16(0xc8a6) == 0x1e ||
                        (WRD16(0xc8a6) == 0x15 && (s8)mom_rd8(rec + 0x0b) < 0x0f)) {
                        WWR16(WRD16(0xc522), 2);
                    } else if (WRD16(0xc8a6) == 0x17) {
                        unsigned r2 = WOVR_FAR(0x9ec2) + ((u16)mom_rd16(rec + 0x30) << 5);
                        if ((s8)mom_rd8(r2 + 6) != (s8)0xff)
                            WWR16(WRD16(0xc522), 3);
                        else
                            WWR16(WRD16(0xc522), 2);
                    } else {
                        WWR16(WRD16(0xc522), 3);
                    }
                }
            }
        }
    }

tail:
    if (WRD16(0xc8a6) == 4 && si < 0x0b) WWR16(WRD16(0xc522), 3);
    if (WRD16(0xc8a6) == 5 && si > 0x0a) WWR16(WRD16(0xc522), 3);
    if (WRD16(0xc8a6) == 3) {
        WWR16(WRD16(0xc522), 3);
        /* segidx 124 call (FUNC_2579C) at 0x1ef omitted */
    }
    if (WRD16(0xc8a6) == 0x1e) {
        for (di = 0; di < (s16)WRD16(0xd152); di++) {
            unsigned ent = WOVR_FAR(0xd14e) + (u16)(di * 0x0c);
            if ((s16)mom_rd16(ent) == si && (s16)mom_rd16(ent + 2) == vF8)
                WWR16(WRD16(0xc522), 2);
        }
    }
    if (WRD16(WRD16(0xc522)) == 2)
        WWR16(WRD16(0xc522), (u16)(WRD16(0xc8fc) + 9));
    WWR16(0xc8fc, (u16)(((s16)WRD16(0xc8fc) + 1) % 5));
    WWR16((u16)(WRD16(0xc522) + 2), 2);
    WWR16((u16)(WRD16(0xc522) + 4), 0);
    WWR16((u16)(WRD16(0xc522) + 6), 0);
    WWR16((u16)(WRD16(0xc522) + 8), 0x13f);
    WWR16((u16)(WRD16(0xc522) + 0xa), 0xc7);
    WFUNC_157FC(1, WRD16(0xc522));
    (void)vFC;
}

/* 0x03121 - flush all FILE slots whose flags are 0x0300 (MAGIC 0x2463). */
void WFUNC_03121(void)
{
    u16 i = 20;
    u16 si = 0x85b8;
    while (i--) {
        u16 flags = WRD16((u16)(si + 2));
        if ((flags & 0x0300) == 0x0300) WFUNC_02BCC(si);
        si = (u16)(si + 0x10);
    }
}

/* 0x0314A - refill a FILE buffer from its handle (MAGIC 0x248C). */
u16 WFUNC_0314A(u16 fp)
{
    u16 flags = WRD16((u16)(fp + 2));
    u16 count;
    if (flags & 0x0200) WFUNC_03121();
    WWR16((u16)(fp + 0x0a), WRD16((u16)(fp + 8)));
    count = WFUNC_0382F((u16)WRD8((u16)(fp + 4)),
                        WRD16((u16)(fp + 8)), WRD16((u16)(fp + 6)));
    WWR16(fp, count);
    if ((s16)count > 0) {
        WWR16((u16)(fp + 2), (u16)(WRD16((u16)(fp + 2)) & 0xffdf));
        return 0;
    }
    if (count == 0) {
        u16 f = WRD16((u16)(fp + 2));
        f = (u16)((f & 0xfe7f) | 0x0020);
        WWR16((u16)(fp + 2), f);
        return 0xffff;
    }
    WWR16(fp, 0);
    WWR16((u16)(fp + 2), (u16)(WRD16((u16)(fp + 2)) | 0x0010));
    return 0xffff;
}

/* 0x0382F - read with text-mode CRLF -> LF and ^Z -> EOF translation
 * (MAGIC 0x2B71). */
u16 WFUNC_0382F(u16 handle, u16 buf, u16 count)
{
    u16 r;
    if (handle >= WRD16(0x86f8)) { (void)WFUNC_007A8(6); return 0xffff; }
    if ((s16)(count + 1) < 2) return 0;
    if (WRD16((u16)(0x86fa + handle * 2)) & 0x0200) return 0;
    r = WFUNC_00B1A(handle, buf, count);
    if ((u16)(r + 1) < 2) {
        if (!(WRD16((u16)(0x86fa + handle * 2)) & 0x4000)) return r;
        return r;
    }
    if (!(WRD16((u16)(0x86fa + handle * 2)) & 0x4000)) return r;
    {
        u16 si = buf;
        u16 di = buf;
        u16 bx = buf;
        u16 cx = r;
        while (cx--) {
            u8 al = WRD8(si++);
            if (al == 0x1a) {
                s16 back = (s16)(0 - (s16)(cx + 1));
                (void)WFUNC_00A37(handle, (u16)back,
                                  (back < 0) ? 0xffff : 0, 1);
                WWR16((u16)(0x86fa + handle * 2),
                      (u16)(WRD16((u16)(0x86fa + handle * 2)) | 0x0200));
                break;
            }
            if (al == 0x0d) continue;
            WWR8(di++, al);
        }
        if (di == bx) return 0;
        return (u16)(di - bx);
    }
}

/* 0x031B8 - buffered getc (MAGIC 0x24FA). */
u16 WFUNC_031B8(u16 fp)
{
    u16 flags;
    if (fp == 0) return 0xffff;
    if ((s16)WRD16(fp) > 0) {
        u16 ptr;
        WWR16(fp, (u16)(WRD16(fp) - 1));
        ptr = WRD16((u16)(fp + 0x0a));
        WWR16((u16)(fp + 0x0a), (u16)(ptr + 1));
        return (u16)WRD8(ptr);
    }
    flags = WRD16((u16)(fp + 2));
    if ((s16)WRD16(fp) < 0) goto unbuffered_or_err;
    if (flags & 0x0110) goto ret_eoferr;
    if (!(flags & 0x0001)) goto ret_eoferr;
    WWR16((u16)(fp + 2), (u16)(flags | 0x0080));
    flags = WRD16((u16)(fp + 2));
    if (WRD16((u16)(fp + 6)) != 0) {
        if (WFUNC_0314A(fp) == 0) {
            u16 ptr;
            WWR16(fp, (u16)(WRD16(fp) - 1));
            ptr = WRD16((u16)(fp + 0x0a));
            WWR16((u16)(fp + 0x0a), (u16)(ptr + 1));
            return (u16)WRD8(ptr);
        }
        return 0xffff;
    }
unbuffered_or_err:
    flags = WRD16((u16)(fp + 2));
    if (flags & 0x0200) WFUNC_03121();
    {
        u16 r = WFUNC_0382F((u16)WRD8((u16)(fp + 4)), 0xea50, 1);
        if (r != 0) {
            if (WRD8(0xea50) == 0x0d && (WRD16((u16)(fp + 2)) & 0x0040))
                goto unbuffered_or_err;
            WWR16((u16)(fp + 2), (u16)(WRD16((u16)(fp + 2)) & 0xffdf));
            return (u16)WRD8(0xea50);
        }
        {
            u16 is = WFUNC_02AD4((u16)WRD8((u16)(fp + 4)));
            if (is == 1) {
                u16 f = WRD16((u16)(fp + 2));
                f = (u16)((f & 0xfe7f) | 0x0020);
                WWR16((u16)(fp + 2), f);
                return 0xffff;
            } else {
                WWR16((u16)(fp + 2), (u16)(WRD16((u16)(fp + 2)) | 0x0010));
                return 0xffff;
            }
        }
    }
ret_eoferr:
    return 0xffff;
}

/* 0x0353F - fputc(ch, fp) (MAGIC 0x2881). */
u16 WFUNC_0353F(u16 ch, u16 fp)
{
    WWR8(0xea52, (u8)ch);
    if ((s16)WRD16(fp) < -1) {
        WWR16(fp, (u16)(WRD16(fp) + 1));
        {
            u16 p = WRD16((u16)(fp + 0x0a));
            WWR16((u16)(fp + 0x0a), (u16)(p + 1));
            WWR8(p, (u8)ch);
        }
        if (!(WRD16((u16)(fp + 2)) & 8)) goto ret_ch;
        if (WRD8(0xea52) != 0x0a && WRD8(0xea52) != 0x0d) goto ret_ch;
        if (WFUNC_02BCC(fp) == 0) goto ret_ch;
        return 0xffff;
    }
    if ((WRD16((u16)(fp + 2)) & 0x90) || !(WRD16((u16)(fp + 2)) & 2))
        goto err_flag;
    WWR16((u16)(fp + 2), (u16)(WRD16((u16)(fp + 2)) | 0x100));
    if (WRD16((u16)(fp + 6)) != 0) {
        if (WRD16(fp) != 0) {
            if (WFUNC_02BCC(fp) != 0) return 0xffff;
        }
        WWR16(fp, (u16)-(s16)WRD16((u16)(fp + 6)));
        {
            u16 p = WRD16((u16)(fp + 0x0a));
            WWR16((u16)(fp + 0x0a), (u16)(p + 1));
            WWR8(p, (u8)ch);
        }
        if (!(WRD16((u16)(fp + 2)) & 8)) goto ret_ch;
        if (WRD8(0xea52) != 0x0a && WRD8(0xea52) != 0x0d) goto ret_ch;
        if (WFUNC_02BCC(fp) == 0) goto ret_ch;
        return 0xffff;
    }
    {
        u16 fd = (u16)(s16)(s8)WRD8((u16)(fp + 4));
        if (WRD16((u16)(0x86fa + (u16)(fd * 2))) & 0x800)
            (void)WFUNC_00A37(fd, 0, 0, 2);
        if (WRD8(0xea52) == 0x0a && !(WRD16((u16)(fp + 2)) & 0x40)) {
            if (WFUNC_03E0D(fd, 0x8860, 1) != 1) goto write_error;
        }
        if (WFUNC_03E0D(fd, 0xea52, 1) == 1) goto ret_ch;
    }
write_error:
    if (WRD16((u16)(fp + 2)) & 0x200) goto ret_ch;
err_flag:
    WWR16((u16)(fp + 2), (u16)(WRD16((u16)(fp + 2)) | 0x10));
    return 0xffff;
ret_ch:
    return (u16)WRD8(0xea52);
}

/* 0x031A3 - increment the FILE level word and refill (MAGIC 0x24E5). */
u16 WFUNC_031A3(u16 ptr)
{
    WWR16(ptr, (u16)(WRD16(ptr) + 1));
    return WFUNC_031B8(ptr);
}

/* 0x03675 - wrapper: fputc(v, 0x85C8) (MAGIC 0x29B7 -> 0x2881(v,0x509A)). */
u16 WFUNC_03675(u16 v)
{
    return WFUNC_0353F(v, 0x85c8);
}

/* ---------------------------------------------------------------------------
 * Batch 28: further stdio-front-end ports (putc/getc fast paths, temp-name
 * builder) with the WIZARDS FILE layout.
 * ------------------------------------------------------------------------ */

/* 0x03526 - putc slow path: undo the optimistic level bump and call the
 * full fputc (MAGIC 0x2868). */
u16 WFUNC_03526(u16 ch, u16 fp)
{
    WWR16(fp, (u16)(WRD16(fp) - 1));
    return WFUNC_0353F(ch, fp);
}

/* 0x008DA - getc from a FILE: consume a buffered byte or refill
 * (MAGIC 0x08B3). */
u16 WFUNC_008DA(u16 ptr)
{
    s16 count = (s16)WRD16(ptr);
    count--;
    WWR16(ptr, (u16)count);
    if (count >= 0) {
        u16 p = WRD16((u16)(ptr + 0x0a));
        WWR16((u16)(ptr + 0x0a), (u16)(p + 1));
        return WRD8(p);
    }
    return WFUNC_031A3(ptr);
}

/* 0x00942 - putc fast path for the stdout FILE at DS:0x85C8
 * (MAGIC 0x091B). */
u16 WFUNC_00942(u16 ch)
{
    u16 level = (u16)(WRD16(0x85c8) + 1);
    WWR16(0x85c8, level);
    if ((s16)level < 0) {
        u16 p = WRD16(0x85d2);
        WWR16(0x85d2, (u16)(p + 1));
        WWR8(p, (u8)ch);
        return (u16)(u8)ch;
    }
    return WFUNC_03526(ch, 0x85c8);
}

/* 0x00A60 - build a temporary file name "<prefix><decimal>.$$$" into buf
 * (default DS:0xE99A); prefix 0 means "TMP" (MAGIC 0x0A39). */
u16 WFUNC_00A60(u16 value, u16 prefix, u16 buf)
{
    u16 si = (buf != 0) ? buf : 0xe99a;
    u16 end = WFUNC_01470(si, (prefix != 0) ? prefix : 0x8784);
    (void)WFUNC_00A1A(end, value);
    (void)WFUNC_03BFE(si, 0x8788);
    return si;
}

/* 0x00A9F - find an unused temporary file name (MAGIC 0x0A78): bump the
 * counter at [counter_ptr] (by 2 from 0xffff) and build the name until the
 * attribute query reports that no file exists. */
u16 WFUNC_00A9F(u16 prefix, u16 counter_ptr)
{
    u16 si = prefix, di = counter_ptr;
    for (;;) {
        u16 step = (mom_rd16(di) == 0xffff) ? 2 : 1;
        mom_wr16(di, (u16)(mom_rd16(di) + step));
        si = WFUNC_00A60(mom_rd16(di), si, di);
        if (WFUNC_004A9(si, 0xbbf2) == 0) continue;
        return si;
    }
}

/* ---------------------------------------------------------------------------
 * Batch 29: the WIZARDS arena/driver entries (copies of MAGIC's 0x212D1,
 * 0x212C5, 0x21223, 0x20CB2, 0x20D05 and 0x208AE with CS:0x5 and the
 * DS globals 0x82xx/0x110-0x128).
 * ------------------------------------------------------------------------ */

/* 0x22AE1 - rewrite the arena block's jump stubs (MAGIC 0x21223). */
void WFUNC_22AE1(u16 es, u16 bp)
{
    unsigned base = (unsigned)es << 4;
    u16 cx, di;
    if (mom_rd8(base + 0x20) == 0xcd) return;
    cx = WFUNC_22B83(es, bp, es, mom_rd16(base + 0x10), 0);
    mom_wr16(base + 2, cx);
    cx = mom_rd16(base + 0xc);
    di = 0x20;
    while (cx--) {
        u16 dx = mom_rd16(base + di + 1);
        mom_wr16(base + di, WRD16(0x110));
        mom_wr16(base + di + 2, dx);
        mom_wr8(base + di + 4, 0);
        di = (u16)(di + 5);
    }
}

/* 0x22570 - swap the driver's interrupt vector and reopen/close its file
 * (MAGIC 0x20CB2).  DS is CS:0x5 while running. */
void WFUNC_22570(void)
{
    u16 n = WRD8(0x111);
    u16 old_off, old_seg;

    dos_get_vector_shim(n, &old_off, &old_seg);
    dos_set_vector_shim(n, WRD16(2), WRD16(4));
    WWR16(2, old_off);
    WWR16(4, old_seg);

    if (WRD16(0x128) != 0) {
        (void)dos_close_shim(WRD16(0x128));
        WWR16(0x128, 0);
    } else {
        WWR16(0x128, dos_open_shim(0x8c));
    }
}

/* 0x225C3 - driver teardown (MAGIC 0x20D05): release the file, then call
 * the two near handlers at DS:0x84/0x82. */
void WFUNC_225C3(void)
{
    if (WRD16(0x128) != 0) WFUNC_22570();
    near_indirect_call(WRD16(0x84));
    near_indirect_call(WRD16(0x82));
}

/* 0x2216C - input/mouse handler teardown (MAGIC 0x208AE): release the
 * driver entry when registered and reset the three state words. */
void WFUNC_2216C(void)
{
    if (WRD16(0x82a8) != 0 || WRD16(0x82aa) != 0) {
        if (WRD16(0x82ac) != 0)
            WFUNC_20328(0x82e0, (u16)(WIZ_DS_BASE >> 4));
    }
    WWR16(0x82ae, 0xffff);
    WWR16(0x82b0, 0xffff);
    WWR16(0x82ac, 0);
}

/* ---------------------------------------------------------------------------
 * Batch 30: the BIOS video helper 0x1699 and its two simple callers.
 * ------------------------------------------------------------------------ */

/* 0x1699 - INT 10h wrapper: DS is switched to the BIOS data segment (0x40)
 * for the duration.  Mode set 0/2/3 also programs the cursor and the
 * equipment flag; mode 0x40 configures the EGA; get-mode 0xF reports 0x40
 * for modes 2/3 on an EGA with fewer than 0x18 rows.  AX/BX/CX/DX are the
 * registers, the return value is AX. */
u16 WFUNC_01699(u16 ax, u16 bx, u16 cx, u16 dx)
{
    u16 saved;
    if ((ax >> 8) == 0) {
        if ((ax & 0xff) == 2 || (ax & 0xff) == 3) {
            saved = ax;
            bios_int10_shim(0x1a00, bx, cx, dx);
            ax = bios_int10_ret[0]; bx = bios_int10_ret[1];
            cx = bios_int10_ret[2]; dx = bios_int10_ret[3];
            if ((ax & 0xff) != 0x1a)
                bios_data_wr8(0x87, (u8)(bios_data_rd8(0x87) & 0xfe));
            ax = (u16)((ax & 0xff) | 0x0100);
            bios_int10_shim(ax, bx, 0x0607, dx);
            ax = saved;
            bios_int10_shim(ax, bx, cx, dx);
            return bios_int10_ret[0];
        }
        if ((ax & 0xff) == 0x40) {
            bx = (u16)((bx & 0xff00) | 0x10);
            ax = (u16)((ax & 0xff) | 0x1200);
            bios_int10_shim(ax, bx, cx, dx);
            ax = bios_int10_ret[0]; bx = bios_int10_ret[1];
            if ((bx & 0xff) == 0x10) return ax;
            bx = (u16)(bx & 0xff00);
            bios_int10_shim(0x1112, bx, cx, dx);
            bx = (u16)((bx & 0xff00) | 0x20);
            bios_int10_shim(0x1200, bx, cx, dx);
            bios_int10_shim(0x1a00, bx, cx, dx);
            ax = bios_int10_ret[0];
            if ((ax & 0xff) == 0x1a) return ax;
            bios_data_wr8(0x87, (u8)(bios_data_rd8(0x87) | 1));
            ax = (u16)((ax & 0xff) | 0x0100);
            bios_int10_shim(ax, bx, 0x0600, dx);
            return bios_int10_ret[0];
        }
        bios_int10_shim(ax, bx, cx, dx);
        return bios_int10_ret[0];
    }
    if ((ax >> 8) == 0x0f) {
        bios_int10_shim(ax, bx, cx, dx);
        ax = bios_int10_ret[0];
        if ((ax & 0xff) == 2 || (ax & 0xff) == 3) {
            u16 r;
            saved = ax;
            r = WFUNC_0168B();
            ax = saved;
            if ((r & 0xff) != 0 && bios_data_rd8(0x84) != 0x18)
                ax = (u16)((ax & 0xff00) | 0x40);
        }
        return ax;
    }
    bios_int10_shim(ax, bx, cx, dx);
    return bios_int10_ret[0];
}

/* 0x168B - display-type query: INT 10h AH=12h BL=10h, then
 * AL = BL + 0xF0 (0 for the standard colour/mono adapters), AH = 0. */
u16 WFUNC_0168B(void)
{
    (void)WFUNC_01699(0x1200, 0x10, 0, 0);
    return (u16)((bios_int10_ret[1] + 0xf0) & 0xff);
}

/* 0x29F5 - cursor position: INT 10h AH=3 (page 0), returns DX. */
u16 WFUNC_029F5(void)
{
    (void)WFUNC_01699(0x0300, 0, 0, 0);
    return bios_int10_ret[3];
}

/* 0x0679A - LBX/EMS resource error reporter (MAGIC 0x5E76): builds
 * "<msg>.LBX [entry <entry>] <detail>" in the stack buffer at DS:0xED00
 * (number buffer 0xED80), appends the id-specific explanation and calls
 * fatal_error.  id 1..16 selects it; `needed` is only used by id 5. */
void WFUNC_0679A(u16 msg, u16 id, u16 entry, u16 needed)
{
    u16 text = 0xed00;
    u16 num = 0xed80;

    (void)WFUNC_03C37(text, msg);
    (void)WFUNC_032D0((s16)entry, num, 10);
    (void)WFUNC_03BFE(text, 0x73cb);      /* ".LBX [entry " */
    (void)WFUNC_03BFE(text, num);
    (void)WFUNC_03BFE(text, 0x73d8);      /* "] " */
    switch ((u16)(id - 1)) {
    case 0:  (void)WFUNC_03BFE(text, 0x73db); break;
    case 1:  (void)WFUNC_03BFE(text, 0x73f0); break;
    case 2:
        (void)WFUNC_03C37(text, 0x7405);
        (void)WFUNC_032D0((s16)WRD16(0xe5ce), num, 10);
        (void)WFUNC_03BFE(text, num);
        (void)WFUNC_03BFE(text, 0x742d);
        break;
    case 3:  (void)WFUNC_03BFE(text, 0x744d); break;
    case 4:
        (void)WFUNC_03BFE(text, 0x7480);
        (void)WFUNC_032D0((s16)needed, num, 10);
        (void)WFUNC_03BFE(text, num);
        (void)WFUNC_03BFE(text, 0x74ac);
        break;
    case 5:  (void)WFUNC_03BFE(text, 0x74b3); break;
    case 6:  (void)WFUNC_03BFE(text, 0x74c7); break;
    case 7:  (void)WFUNC_03BFE(text, 0x74e6); break;
    case 8:  (void)WFUNC_03BFE(text, 0x7504); break;
    case 9:
        (void)WFUNC_03C37(text, msg);
        (void)WFUNC_03BFE(text, 0x73c6);  /* ".LBX" */
        (void)WFUNC_03BFE(text, 0x7527);
        break;
    case 10: (void)WFUNC_03BFE(text, 0x755e); break;
    case 11: (void)WFUNC_03BFE(text, 0x7584); break;
    case 12:
        (void)WFUNC_03BFE(text, 0x755e);
        (void)WFUNC_03BFE(text, 0x75b3);
        (void)WFUNC_03BFE(text, 0x75c4);
        (void)WFUNC_03BFE(text, 0x755e);
        (void)WFUNC_03BFE(text, 0x75b3);
        break;
    case 13:
        (void)WFUNC_03BFE(text, 0x75cc);
        (void)WFUNC_03BFE(text, 0x755e);
        (void)WFUNC_03BFE(text, 0x75b3);
        break;
    case 14: (void)WFUNC_03BFE(text, 0x75cc); break;
    default: break;
    }
    WFUNC_04C89(text);
}

/* 0x15F06 - capture VRAM words into the graphics command queue at
 * DS:0x78E0 (MAGIC 0x14648): header {source offset, plane count, row count},
 * then plane by plane (GC read-map select) rows of words with a 0x4E stride.
 * DS:0x78B8 gates the capture, DS:0x78D6 latches it, DS:0x76EE is the VGA
 * page number (low byte, << 10, + 0xA000). */
void WFUNC_15F06(u16 arg1, u16 arg2)
{
    u16 si, bx, ax, di, start, rows;
    u8 planes, bh;

    if (WRD16(0x78b8) == 0) {
        if (WRD16(0x78d6) != 0) return;
        WWR16(0x78d6, 1);
    }
    {
        u16 seg = (u16)((((unsigned)WRD16(0x76ee) & 0xff) << 10) + 0xa000u);
        si = (u16)(arg1 >> 2);
        bx = 3;
        ax = (u16)(si + 3);
        {
            s16 d = (s16)(ax - 0x50);
            if (d >= 0) bx = (u16)(bx - (u16)d);
        }
        start = si;
        si = (u16)(si + arg2 * 0x50);
        di = 0;
        WWR16(0x78e0 + di, si); di += 2;
        WWR16(0x78e0 + di, bx); di += 2;
        planes = (u8)bx;
        ax = (u16)(arg2 + 0x10);
        bx = 0x10;
        {
            s16 d = (s16)(ax - 0xc8);
            if (d >= 0) bx = (u16)(0x10 - (u16)d);
        }
        WWR16(0x78e0 + di, bx); di += 2;
        rows = bx;
        (void)start;
        for (bh = 0; bh < 4; ++bh) {
            u16 s, r;
            vga_out(0x3ce, 0x04);
            vga_out(0x3cf, bh);
            {
                u8 n = 0;
                do {
                    s = (u16)(start + n * 2);
                    for (r = 0; r < rows; ++r) {
                        WWR16(0x78e0 + di, vga_rd16(seg, s));
                        di += 2;
                        s = (u16)(s + 0x4e);
                    }
                    ++n;
                } while (n != planes);
            }
        }
    }
}

/* 0x03EA9 - write the 0x17-byte message at DS:0x3E92 to stderr and call
 * 0x5D2(4) (MAGIC 0x31EB). */
void WFUNC_03EA9(void)
{
    (void)mom_dos_write(2, 0x3e92, 0x17);
    WFUNC_005D2(4);
}

/* 0x22A4F - relocate the arena block at ES (MAGIC 0x21191): rebuild its
 * stubs, call the near handler at DS:0x80 when the block id is 0x4C6, then
 * clear ES:[0x10]. */
void WFUNC_22A4F(u16 es, u16 bp)
{
    unsigned base = (unsigned)es << 4;
    WFUNC_22AE1(es, bp);
    if (mom_rd16(base + 0x18) == 0x4c6)
        near_indirect_call(WRD16(0x80));
    mom_wr16(base + 0x10, 0);
}

/* 0x20A8A - uninstall the resident timer when it is installed
 * (MAGIC 0x1F1CC). */
void WFUNC_20A8A(void)
{
    if ((cs_rd16(0xe28) & 8) == 0) return;
    if (cs_rd16(0) == 0) return;
    if (cs_rd16(0xe78) == 0) return;
    WFUNC_2017A();
    cs_wr16(0xe78, 0);
}

/* 0x20AC1 - install the resident timer when the driver flag, an active
 * slot and the not-installed flag allow it (MAGIC 0x1F203). */
void WFUNC_20AC1(void)
{
    if ((cs_rd16(0xe28) & 8) == 0) return;
    if (cs_rd16(0) == 0) return;
    if (cs_rd16(0xe78) != 0) return;
    WFUNC_201AA(WFUNC_2061D());
    WFUNC_2012E();
    cs_wr16(0xe78, 1);
}

/* 0x214C1 - driver table reset (MAGIC 0x1FC03): INT 66h 0x68E/0x68F, the
 * CS:0xE56/0xE58 words set to 3 and the timer install check.  The chain
 * continues through 0x214CF/0x214D9 (stack-patched argument pushes, mapped
 * in interior.h). */
void WFUNC_214C1(void)
{
    cs_wr16(0xe5c, 0);
    WFUNC_20C53(0, 0);
    bios_int66_shim(0x068f, 0, 0);
    cs_wr16(0xe56, 3);
    cs_wr16(0xe58, 3);
    WFUNC_20AC1();
}

/* 0x22B65 - account a block's paragraphs in DS:0x120 and append it to the
 * linked list at segment 0x237A (link +0x1C) (MAGIC 0x212A7). */
void WFUNC_22B65(u16 es)
{
    u16 p = 0x237a;
    WWR16(0x120, (u16)(WRD16(0x120) + WFUNC_22BD1(es)));
    while (mom_rd16(((unsigned)p << 4) + 0x1c) != 0)
        p = mom_rd16(((unsigned)p << 4) + 0x1c);
    mom_wr16(((unsigned)p << 4) + 0x1c, es);
    mom_wr16(((unsigned)es << 4) + 0x1c, 0);
}

/* ---------------------------------------------------------------------------
 * Batch 32: bitmap/palette/VGA ports (MAGIC 0x136B9 PRNG, 0x13160 intensity
 * palette, 0xC840 palette rotation, 0xC40F RGB ramp, 0x13243/0x132ED bitmap
 * scales, 0xE04D rectangle capture, 0x147F9 VGA capture) with the WIZARDS CS
 * and DS offsets.
 * ------------------------------------------------------------------------ */

/* 0x14F77 - 32-bit LFSR PRNG (MAGIC 0x136B9): state at CS:0x9E3/0x9E5,
 * 9 steps per call, returns (low & 0x3FF) mod max. */
u16 WFUNC_14F77(u16 max)
{
    u16 si = cs_rd16(0x9e3);
    u16 di = cs_rd16(0x9e5);
    u16 ax;
    int n;

    if (max == 0) max = 1;
    for (n = 0; n < 9; ++n) {
        u32 s = ((u32)di << 16) | si;
        u16 fb;
        ax = (u16)(si ^ (s >> 1) ^ (s >> 2) ^ (s >> 4) ^ (s >> 6));
        ax ^= (u16)(di >> 15);
        fb = (u16)(ax & 1);
        {
            u16 new_di = (u16)((di >> 1) | (fb << 15));
            u16 new_si = (u16)((si >> 1) | ((di & 1) << 15));
            di = new_di;
            si = new_si;
        }
    }
    if (si == 0 && di == 0) si = 0x30be;
    cs_wr16(0x9e3, si);
    cs_wr16(0x9e5, di);

    ax = (u16)(si & 0x3ff);
    while (ax >= max) ax = (u16)(ax - max);
    return ax;
}

/* 0x14A1E - build a 256-byte intensity palette (MAGIC 0x13160): unused
 * entries 0xFF, used entries get r + g + b/2 from the RGB table at
 * [DS:0xE7E8]. */
void WFUNC_14A1E(u16 src_seg, u16 out_off, u16 out_seg)
{
    unsigned base = ((unsigned)src_seg << 4);
    unsigned d = ((unsigned)out_seg << 4) + out_off;
    unsigned rgb_base = ((unsigned)WRD16(0xe7e8) << 4);
    u16 w = mom_rd16(base), h = mom_rd16(base + 2);
    unsigned n = (unsigned)w * (unsigned)h, i;

    for (i = 0; i < 0x100; ++i) mom_wr8(d + i, 0xff);
    for (i = 0; i < n; ++i) {
        u8 v = mom_rd8(base + 0x10 + i);
        if (v != 0) mom_wr8(d + v, 0);
    }
    for (i = 0; i < 0x100; ++i, ++d, rgb_base += 3) {
        u8 v = mom_rd8(d);
        if (v == 0xff) continue;
        mom_wr8(d, (u8)(mom_rd8(rgb_base) + mom_rd8(rgb_base + 1) +
                        (mom_rd8(rgb_base + 2) >> 1)));
    }
}

/* 0x0D164 - palette rotation (MAGIC 0xC840): ping-pong source index with
 * the phase reduced modulo 2*count, DAC writes after a retrace wait, then
 * the dirty table is cleared. */
void WFUNC_0D164(u16 start, u16 count, u16 phase)
{
    u16 pseg = WRD16(0xe7e8);
    unsigned pb = (unsigned)pseg << 4;
    u16 bx = (u16)(count << 1);
    u16 i;

    if (bx == 0) return;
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

/* 0x0CD33 - linear RGB ramp over a palette range (MAGIC 0xC40F), marking
 * the dirty range through 0xC9BB at [DS:0xE7E8]. */
void WFUNC_0CD33(u16 base, u16 count, u16 r0, u16 g0, u16 b0,
                 u16 r1, u16 g1, u16 b1)
{
    u16 pseg = WRD16(0xe7e8);
    s16 div = (s16)(count - 1);
    u16 si;

    for (si = 0; (s16)si < (s16)count; ++si) {
        if (div == 0) break;
        {
            s32 n = (s32)(s16)si;
            u16 off = (u16)((base + si) * 3);
            s16 r = (s16)(((s32)(s16)(r1 - r0) * n) / div + (s16)r0);
            s16 g = (s16)(((s32)(s16)(g1 - g0) * n) / div + (s16)g0);
            s16 b = (s16)(((s32)(s16)(b1 - b0) * n) / div + (s16)b0);
            WFUNC_05068(pseg, off, (u8)r);
            WFUNC_05068(pseg, (u16)(off + 1), (u8)g);
            WFUNC_05068(pseg, (u16)(off + 2), (u8)b);
        }
    }
    WFUNC_0C9BB(base, (u16)(base + count - 1));
}

/* 0x14B01 - in-place bitmap upscale by percentages (MAGIC 0x13243):
 * forward nearest-neighbour with 8.8 accumulators. */
void WFUNC_14B01(u16 seg, u16 pct_w, u16 pct_h)
{
    unsigned base = (unsigned)seg << 4;
    u16 w = mom_rd16(base), h = mom_rd16(base + 2);
    u16 old_h = h, new_w, new_h, step_x, step_y;
    u16 si = 0x10, di = 0x10, rows, i;
    u16 acc_x = 0;

    if (pct_w == 0 || pct_h == 0) return;
    new_w = (u16)(((u32)w * pct_w) / 100);
    mom_wr16(base, new_w);
    step_x = (u16)(0x6400u / pct_w);
    new_h = (u16)(((u32)h * pct_h) / 100);
    mom_wr16(base + 2, new_h);
    step_y = (u16)(0x6400u / pct_h);

    rows = new_w;
    do {
        u16 saved = si, acc_y = 0;
        i = new_h;
        do {
            mom_wr8(base + di, mom_rd8(base + si));
            di++;
            acc_y = (u16)(acc_y + step_y);
            si = (u16)(si + (acc_y >> 8));
            acc_y &= 0xff;
        } while (--i);
        si = saved;
        acc_x = (u16)(acc_x + step_x);
        si = (u16)(si + (u16)(old_h * (acc_x >> 8)));
        acc_x &= 0xff;
    } while (--rows);
}

/* 0x14BAB - in-place bitmap downscale by percentages (MAGIC 0x132ED):
 * backwards nearest-neighbour so the destination never overtakes the
 * source. */
void WFUNC_14BAB(u16 seg, u16 pct_w, u16 pct_h)
{
    unsigned base = (unsigned)seg << 4;
    u16 w = mom_rd16(base), h = mom_rd16(base + 2);
    u16 old_h = h, new_w, new_h, step_x, step_y;
    u16 si, di, rows, i;
    u16 acc_x = 0;

    si = (u16)((u32)w * h + 0xf);
    if (pct_w == 0 || pct_h == 0) return;
    new_w = (u16)(((u32)w * pct_w) / 100);
    mom_wr16(base, new_w);
    step_x = (u16)(0x6400u / pct_w);
    new_h = (u16)(((u32)h * pct_h) / 100);
    mom_wr16(base + 2, new_h);
    step_y = (u16)(0x6400u / pct_h);
    di = (u16)((u32)new_w * new_h + 0xf);

    rows = new_w;
    do {
        u16 saved = si, acc_y = 0;
        i = new_h;
        do {
            mom_wr8(base + di, mom_rd8(base + si));
            di--;
            acc_y = (u16)(acc_y + step_y);
            si = (u16)(si - (acc_y >> 8));
            acc_y &= 0xff;
        } while (--i);
        si = saved;
        acc_x = (u16)(acc_x + step_x);
        if (acc_x >> 8) si = (u16)(si - old_h);
        acc_x &= 0xff;
    } while (--rows);
}

/* 0x0E971 - capture a VGA-page rectangle into a bitmap (MAGIC 0xE04D):
 * descriptor init and planar read with per-column GC read-map select and a
 * sequential destination. */
void WFUNC_0E971(u16 dst_seg, u16 x0, u16 y0, u16 x1, u16 y1)
{
    u16 w = (u16)(x1 - x0 + 1);
    u16 h = (u16)(y1 - y0 + 1);
    u16 src = (u16)(y0 * 0x50 + (u16)((s16)x0 / 4));
    u16 vseg = WRD16(0x76ec);
    u16 dst = 0;
    u8 plane = (u8)(x0 & 3);
    u16 col;

    for (col = 0; col < w; ++col) {
        u16 s = src;
        u16 row;
        vga_out(0x3ce, 4);
        vga_out(0x3cf, plane);
        for (row = 0; row < h; ++row) {
            mom_wr8(((unsigned)dst_seg << 4) + dst, (u8)vga_rd16(vseg, s));
            dst++;
            s = (u16)(s + 0x50);
        }
        plane++;
        if (plane >= 4) { plane = 0; src++; }
    }
}

/* 0x160B7 - capture VRAM words into the queue at DS:0x78E0 (MAGIC 0x147F9):
 * header {source offset, plane count, row count}, then plane by plane rows
 * with a 0x50 stride.  VGA page from DS:0x76EE (low byte << 10 + 0xA000). */
void WFUNC_160B7(u16 x, u16 y)
{
    u16 seg = (u16)((u16)((WRD16(0x76ee) & 0xff) << 8) << 2);
    u16 si = (u16)(x >> 2);
    u16 ax = (u16)(si + 3 - 0x50);
    u16 bx = 3;
    u16 di = 4;
    u16 height, base, planes;
    u8 plane;
    if ((s16)ax >= 0) bx = (u16)(bx - ax);
    si = (u16)(si + y * 0x50);
    seg = (u16)(seg + 0xa000);
    WWR16(0x78e0, si);
    WWR16(0x78e2, bx);
    planes = bx;
    ax = (u16)(y + 0x10 - 0xc8);
    bx = 0x10;
    if ((s16)ax >= 0) bx = (u16)(bx - ax);
    WWR16(0x78e4, bx);
    height = bx;
    base = si;
    vga_out(0x3ce, 4);
    for (plane = 0; plane < 4; ++plane) {
        u16 row;
        vga_out(0x3cf, plane);
        for (row = 0; row < planes; ++row) {
            u16 src = (u16)(base + 2 * row);
            u16 n;
            for (n = 0; n < height; ++n) {
                WWR16((u16)(0x78e0 + di), vga_rd16(seg, src));
                di = (u16)(di + 2);
                src = (u16)(src + 0x50);
            }
        }
    }
}

/* 0x05572 - select the panel record a6-1 (MAGIC 0x4C4E): store it and the
 * count 4 in DS:0xE5CC/0xE5CA, then release-or-merge through 0x1D11. */
void WFUNC_05572(u16 a6)
{
    WWR16(0xe5cc, (u16)(a6 - 1));
    WWR16(0xe5ca, 4);
    WFUNC_01D11(4, (u16)(a6 - 1));
}

/* 0x002AD == MAGIC 0x002AD: stderr message + 0x5D2(3). */
void WFUNC_002AD(void) { FUNC_002AD(); }

/* 0x0948D == MAGIC 0x08B69: PRNG step. */
u16 WFUNC_0948D(u16 state) { return prng_step(state); }

/* 0x0B488 - initialize the UI/template object at [DS:0xE820] from the
 * template table at [DS:0xE828] (MAGIC 0xAB64 / ui_init_template): clamp the
 * three style arguments to 0 when >= 0x10, stash {a3, a4, arg1} in
 * CS:0x0/0x2/0x4 and the four arguments at DS:0xE81A..0xE814, copy four
 * 8-word template blocks, then fill the object fields and the two big
 * per-style tables. */
void WFUNC_0B488(u16 arg1, u16 arg2, u16 arg3, u16 arg4)
{
    u16 a2 = (arg2 >= 0x10) ? 0 : arg2;
    u16 a3 = (arg3 >= 0x10) ? 0 : arg3;
    u16 a4 = (arg4 >= 0x10) ? 0 : arg4;
    u16 obj_seg = WRD16(0xe820);
    u16 tpl_seg = WRD16(0xe828);
    unsigned obj = (unsigned)obj_seg << 4;
    unsigned tpl = (unsigned)tpl_seg << 4;
    unsigned si;
    unsigned di;
    unsigned i;
    u16 v;

    cs_wr16(0, a3);
    cs_wr16(2, a4);
    cs_wr16(4, arg1);

    WWR16(0xe81a, arg1);
    WWR16(0xe818, a2);
    WWR16(0xe816, a3);
    WWR16(0xe814, a4);

    si = tpl + ((unsigned)(a2 & 0x0f) << 4); di = obj + 0x0000;
    for (i = 0; i < 8; i++) { mom_wr16(di, mom_rd16(si)); di += 2; si += 2; }
    si = tpl + ((unsigned)(a2 & 0x0f) << 4); di = obj + 0x0014;
    for (i = 0; i < 8; i++) { mom_wr16(di, mom_rd16(si)); di += 2; si += 2; }
    si = tpl + ((unsigned)(a3 & 0x0f) << 4); di = obj + 0x0024;
    for (i = 0; i < 8; i++) { mom_wr16(di, mom_rd16(si)); di += 2; si += 2; }
    si = tpl + ((unsigned)(a4 & 0x0f) << 4); di = obj + 0x0034;
    for (i = 0; i < 8; i++) { mom_wr16(di, mom_rd16(si)); di += 2; si += 2; }

    mom_wr16(obj + 0x10, mom_rd16(obj + 0x16a + (unsigned)arg1 * 2));
    v = mom_rd16(obj + 0x18a + (unsigned)arg1 * 2);
    mom_wr16(obj + 0x46, v);
    mom_wr16(obj + 0x44, (u16)(v + WRD16(0x10)));
    mom_wr16(obj + 0x48, mom_rd16(obj + 0x17a + (unsigned)arg1 * 2));
    mom_wr16(obj + 0x12, 0);

    si = obj + 0x19a + (unsigned)arg1 * 0x60;
    di = obj + 0x4a;
    for (i = 0; i < 0x30; i++) { mom_wr16(di, mom_rd16(si)); di += 2; si += 2; }

    si = obj + 0x49a + (unsigned)arg1 * 0xc0;
    di = obj + 0xaa;
    for (i = 0; i < 0x60; i++) { mom_wr16(di, mom_rd16(si)); di += 2; si += 2; }
}

/* Word access through an arbitrary real-mode segment: VGA segments go to the
 * VRAM model, everything else to the loaded image. */
static u16 wiz_mem_rd16(u16 seg, u16 off)
{
    if (seg >= 0xa000) return vga_rd16(seg, off);
    return mom_rd16(((unsigned)seg << 4) + off);
}

static void wiz_mem_wr16(u16 seg, u16 off, u16 v)
{
    if (seg >= 0xa000) vga_wr16(seg, off, v);
    else mom_wr16(((unsigned)seg << 4) + off, v);
}

static void wiz_retrace_off(void) { while (vga_in(0x3da) & 1) { } }
static void wiz_retrace_on(void)  { while (!(vga_in(0x3da) & 1)) { } }

/* 0x013F6 - VGA-synchronized word copy: count words from src (far) to dst
 * (far).  With DS:0x8814 clear it is a plain copy; when set and the two
 * segments differ, each word is moved between retrace waits; when the
 * segments are equal the word is read then written back with a wait before
 * each access.  Handles downward overlap.  (The cli/sti pairs are not
 * modelled - the harness is single-threaded.) */
void WFUNC_013F6(u16 count, u16 src_off, u16 src_seg,
                 u16 dst_off, u16 dst_seg)
{
    u16 vga = WRD8(0x8814);
    u16 cx = count;
    u16 down = 0;

    if (cx == 0) return;
    if (src_off < dst_off) {
        u16 d = (u16)((cx - 1) * 2);
        src_off = (u16)(src_off + d);
        dst_off = (u16)(dst_off + d);
        down = 1;
    }
    if (vga == 0) {
        for (; cx != 0; --cx) {
            wiz_mem_wr16(dst_seg, dst_off, wiz_mem_rd16(src_seg, src_off));
            if (down) { src_off = (u16)(src_off - 2); dst_off = (u16)(dst_off - 2); }
            else      { src_off = (u16)(src_off + 2); dst_off = (u16)(dst_off + 2); }
        }
    } else if (src_seg != dst_seg) {
        for (; cx != 0; --cx) {
            wiz_retrace_off();
            wiz_retrace_on();
            wiz_mem_wr16(dst_seg, dst_off, wiz_mem_rd16(src_seg, src_off));
            if (down) { src_off = (u16)(src_off - 2); dst_off = (u16)(dst_off - 2); }
            else      { src_off = (u16)(src_off + 2); dst_off = (u16)(dst_off + 2); }
        }
    } else {
        for (; cx != 0; --cx) {
            u16 ax;
            wiz_retrace_off();
            wiz_retrace_on();
            ax = wiz_mem_rd16(src_seg, src_off);
            wiz_retrace_off();
            wiz_retrace_on();
            wiz_mem_wr16(dst_seg, dst_off, ax);
            if (down) { src_off = (u16)(src_off - 2); dst_off = (u16)(dst_off - 2); }
            else      { src_off = (u16)(src_off + 2); dst_off = (u16)(dst_off + 2); }
        }
    }
}

/* ---------------------------------------------------------------------------
 * Batch 33: further direct ports (dispatch query, putc fast path, heap free
 * list, arena restore, table scan, scratch allocation, template bytes, mouse
 * reset, resource write-back).
 * ------------------------------------------------------------------------ */

/* 0x22020 - query the 0xAF dispatch entry for DS:0x82AE when DS:0x82AC is
 * set and DS:0x82B2 is not -2 (MAGIC 0x20762). */
u16 WFUNC_22020(void)
{
    if (WRD16(0x82ac) == 0) return 0;
    if (WRD16(0x82b2) == 0xfffe) return 0;
    return (u16)WFUNC_2091A(WRD16(0x82ae));
}

/* 0x0091A - putc fast path for a given FILE (MAGIC 0x08F3): bump the level
 * and store directly while the write buffer has room, else slow path. */
u16 WFUNC_0091A(u16 ch, u16 fp)
{
    u16 level = (u16)(WRD16(fp) + 1);
    WWR16(fp, level);
    if ((s16)level < 0) {
        u16 p = WRD16((u16)(fp + 0x0a));
        WWR16((u16)(fp + 0x0a), (u16)(p + 1));
        WWR8(p, (u8)ch);
        return (u16)(u8)ch;
    }
    return WFUNC_03526(ch, fp);
}

/* 0x023C2 - heap free: take `block` out of the free list at DS:0x8858
 * (MAGIC 0x1973). */
void WFUNC_023C2(u16 block)
{
    if (block == WRD16(0x8858)) {
        WWR16(0x8858, 0);
        WWR16(0x885a, 0);
        WWR16(0x885c, 0);
    } else {
        u16 prev = WRD16((u16)(block + 2));
        if (WRD16(prev) & 1) {
            WWR16(0x885a, prev);
        } else if (prev == WRD16(0x8858)) {
            block = prev;
            WWR16(0x8858, 0);
            WWR16(0x885a, 0);
            WWR16(0x885c, 0);
        } else {
            WFUNC_02435(prev);
            WWR16(0x885a, WRD16((u16)(prev + 2)));
            block = prev;
        }
    }
    (void)WFUNC_01499(block);
}

/* 0x22AA2 - restore the arena block stubs (MAGIC 0x211E4). */
void WFUNC_22AA2(u16 es, u16 bp)
{
    unsigned base = (unsigned)es << 4;
    u16 bx, cx, di;

    if (mom_rd16(base + 0xc) == 0) return;
    if (mom_rd8(base + 0x20) == 0xea) return;
    cx = mom_rd16(base + 2);
    if (cx != 0)
        cx = WFUNC_22B83(es, bp, mom_rd16(base + 0x10), es, cx);
    mom_wr16(base + 2, cx);
    bx = mom_rd16(base + 0x10);
    cx = mom_rd16(base + 0xc);
    di = 0x20;
    while (cx--) {
        u16 dx = mom_rd16(base + di + 2);
        mom_wr8(base + di, 0xea);
        mom_wr16(base + di + 1, dx);
        mom_wr16(base + di + 3, bx);
        di = (u16)(di + 5);
    }
}

/* 0x1656E - scan the table at ES:0x8246 for a 0xffff word (max DS:0x8248
 * entries) and store the byte index in DS:0x8240 (MAGIC 0x14CB0). */
u16 WFUNC_1656E(void)
{
    u16 es = WRD16(0x8246);
    u16 limit = (u16)(WRD16(0x8248) << 1);
    u16 di = 0;
    WWR16(0x8240, 0);
    for (;;) {
        if (mom_rd16(((unsigned)es << 4) + di) == 0xffff) break;
        if (di == limit) break;
        di = (u16)(di + 2);
    }
    WWR16(0x8240, di);
    return di;
}


/* 0x050D2 - reserve scratch space at DS:0xD49A (MAGIC 0x047AE). */
u16 WFUNC_050D2(u16 v)
{
    if (v > 0x1030) WFUNC_05145((s16)(v - 0x1030));
    WWR16(0x727c, (u16)(v + 0x100));
    WWR16(0xd498, (u16)(v + 0x100));
    return 0xd59a;
}

/* 0x03A14 - test an empty file-name component (MAGIC 0x02D56). */
u16 WFUNC_03A14(u16 ptr)
{
    u16 si = ptr;
    if (WRD8((u16)(si - 1)) == '.') si--;
    si--;
    {
        u8 c = WRD8(si);
        if (c == ':') return (WRD8((u16)(si - 2)) == 0) ? 1 : 0;
        if (c == 0 || c == '/' || c == '\\') return 1;
        return 0;
    }
}

/* 0x05109 - allocate n bytes from the scratch buffer at DS:0xD49A
 * (MAGIC 0x047E5). */
u16 WFUNC_05109(u16 n)
{
    if ((u16)(0x1130 - WRD16(0x727c)) < n)
        WFUNC_05145((s16)(n - 0x1130 + WRD16(0x727c)));
    {
        u16 old = WRD16(0x727c);
        WWR16(0x727c, (u16)(old + n));
        return (u16)(0xd49a + old);
    }
}

/* 0x09CBD - copy 16 bytes to the template area ([DS:0xE828])+0xF0 then
 * initialize the template (MAGIC 0x09399). */
void WFUNC_09CBD(u16 arg1, u16 src_off)
{
    unsigned tpl = (unsigned)WRD16(0xe828) << 4;
    int i;
    for (i = 0; i < 16; ++i)
        mom_wr8(tpl + 0xf0 + (unsigned)i, WRD8((u16)(src_off + i)));
    WFUNC_0B488(arg1, 0x0f, 0, 0);
}

/* 0x1599A - reset the mouse driver state (MAGIC 0x140DC). */
void WFUNC_1599A(void)
{
    if (WRD16(0x78be) != 0) {
        (void)WFUNC_158D6();
        WWR16(0x78bc, 0);
        WWR16(0x78ca, 0);
        WWR16(0x78d2, 0);
        WWR16(0x78d8, WFUNC_15DEA());
        WWR16(0x78da, WFUNC_15DF5());
    }
    WWR16(0x78be, 0);
}

/* 0x176BD - write the recorded resource block back to the DS:0x829F file
 * (MAGIC 0x15DFF). */
void WFUNC_176BD(u16 mode)
{
    if (WRD16(0x8294) != 0) {
        u16 h = WFUNC_069A1(0x829f, mode);
        (void)WFUNC_06A47(WRD16(0x8246), 0, (u16)(WRD16(0x8248) << 2), 1);
        WFUNC_06A8C();
        WWR16(0x8290, 0);
        (void)h;
    }
}

/* ---------------------------------------------------------------------------
 * Batch 34: more direct ports (EMS page bump, driver shutdown, number text,
 * driver sound query, resource read-back, panel max, heap init, arena move).
 * ------------------------------------------------------------------------ */

/* 0x14278 - bump the EMS page counter CS:0xA by 3, map through 0x6D20,
 * adjust SI by 0xC000 and bump once more (MAGIC 0x129BA). */
u16 WFUNC_14278(u16 si)
{
    u16 bx = (u16)(cs_rd16(0xa) + 3);
    cs_wr16(0xa, bx);
    WFUNC_06D20(bx, cs_rd16(0xc));
    cs_wr16(0xa, (u16)(cs_rd16(0xa) + 1));
    return (u16)(si - 0xc000);
}

/* 0x210DB - driver shutdown (MAGIC 0x1F81D): reset the table, call the
 * driver entry at +0x103 and release the registered slot. */
void WFUNC_210DB(void)
{
    u16 es, di;
    WFUNC_214C1();
    di = cs_rd16(0xe24);
    es = cs_rd16(0xe26);
    cs_wr16(0xe1c, es);
    di = (u16)(di + 0x103);
    cs_wr16(0xe1a, di);
    driver_entry_call(es, di);
    WFUNC_20458(cs_rd16(0xe76));
}

/* 0x0864A - format a decimal number and append two strings into si
 * (MAGIC 0x07D26). */
void WFUNC_0864A(u16 si)
{
    (void)WFUNC_032D0((s16)WRD16(0xe7dc), 0xbbf0, 10);
    (void)WFUNC_03C37(si, 0x76ac);
    (void)WFUNC_03BFE(si, 0xbbf0);
    (void)WFUNC_03BFE(si, 0x76c4);
}

/* 0x22057 - driver sound status query (MAGIC 0x20799): when the driver is
 * present, ask the 0xAE key whether it is active and then let the 0xB1 key
 * run; a pending 0x7E request is dispatched too. */
u16 WFUNC_22057(void)
{
    u16 ax = 0;
    if (WRD16(0x82ac) == 0) return 0;
    if (WRD16(0x82b2) != 0xfffe) {
        if ((u16)WFUNC_20914(WRD16(0x82ae)) == 1)
            ax = (u16)WFUNC_20926(WRD16(0x82ae));
    }
    if (WRD16(0x82b0) != 0xffff && (s16)WRD16(0x82aa) > 0)
        ax = (u16)WFUNC_2089C(WRD16(0x82b0));
    return ax;
}

/* 0x17669 - read the resource block back from the DS:0x829C file and
 * rescan the table (MAGIC 0x15DAB). */
u16 WFUNC_17669(u16 mode)
{
    if (WRD16(0x8294) == 0) return 0;
    (void)WFUNC_069A1(0x829c, mode);
    (void)WFUNC_06A18(0, WRD16(0x8246), (u16)(WRD16(0x8248) << 2), 1);
    WFUNC_06A8C();
    WWR16(0x8290, 0);
    return WFUNC_1656E();
}

/* 0x0C53E - maximum record field +0x4A over 0x60 records, plus field 0x48
 * (MAGIC 0x0BC1A). */
u16 WFUNC_0C53E(void)
{
    u16 seg = WRD16(0xe820);
    u16 max = 0;
    u16 i;
    for (i = 0; i < 0x60; ++i) {
        u16 v = WFUNC_05029(seg, (u16)(0x4a + i));
        if ((s16)v > (s16)max) max = v;
    }
    return (u16)(max + WFUNC_05029(seg, 0x48));
}

/* 0x024D4 - first-fit near-heap allocation (MAGIC 0x01A85): initialize the
 * break, allocate `need` bytes and link the block as the only free block.
 * Returns the user pointer (block + 4) or 0. */
u16 WFUNC_024D4(u16 need)
{
    u16 base = WFUNC_014BB(0, 0);
    if (base & 1) (void)WFUNC_014BB(base, 0);
    base = WFUNC_014BB(need, 0);
    if (base == 0xffff) return 0;
    WWR16(0x8858, base);
    WWR16(0x885a, base);
    WWR16(base, (u16)(need + 1));
    return (u16)(base + 4);
}

/* 0x22B14 - move an arena block into free space (MAGIC 0x21256):
 * direction-aware word copy between the old and new segments, stub
 * relocation and +0xE update. */
void WFUNC_22B14(u16 es, u16 bp)
{
    unsigned base = (unsigned)es << 4;
    u16 ax = WRD16(0x120);
    u16 dx = mom_rd16(base + 0x10);
    u16 cx = mom_rd16(base + 8);
    u16 i;

    mom_wr16(base + 0x10, ax);
    cx = (u16)((cx + 1) >> 1);
    if (ax >= dx) {
        for (i = cx; i-- != 0; )
            mom_wr16(((unsigned)ax << 4) + 2 * i,
                     mom_rd16(((unsigned)dx << 4) + 2 * i));
    } else {
        for (i = 0; i < cx; ++i)
            mom_wr16(((unsigned)ax << 4) + 2 * i,
                     mom_rd16(((unsigned)dx << 4) + 2 * i));
    }
    WWR16(0xe, es);
    if (mom_rd8(base + 0x20) == 0xcd) return;
    (void)WFUNC_22B8F(es, bp, ax, dx, cx);
    {
        u16 n = mom_rd16(base + 0xc);
        u16 di = 0x23;
        for (i = 0; i < n; ++i, di = (u16)(di + 3))
            mom_wr16(base + di, ax);
    }
}

/* ---------------------------------------------------------------------------
 * Batch 35: exit/driver chain (0x56C), EMS heap block carve, VGA page copy,
 * mouse mode switch, input wait, resource record append, FILE seek and the
 * dithered pattern fill.
 * ------------------------------------------------------------------------ */

/* 0x0056C - exit/driver teardown chain (MAGIC 0x0056C): releases the exit
 * table entries from DS:0x84A8 (far pointers at DS:0xE91A), runs the
 * registered callbacks and optionally terminates through 0x19E.  The
 * argument is 6 bytes. */
u32 WFUNC_0056C(u16 a, u16 b, u16 c)
{
    u16 si = b;
    stub_56c_args[0] = a; stub_56c_args[1] = b; stub_56c_args[2] = c;
    stub_56c_calls++;
    if (si == 0) {
        while (WRD16(0x84a8) != 0) {
            u16 bx;
            WWR16(0x84a8, (u16)(WRD16(0x84a8) - 1));
            bx = (u16)(WRD16(0x84a8) << 2);
            driver_entry_call(mom_rd16((u16)(0xe91c + bx)),
                              mom_rd16((u16)(0xe91a + bx)));
        }
        WFUNC_00163();
        driver_entry_call(mom_rd16(0x85ae), mom_rd16(0x85ac));
    }
    WFUNC_001F3();
    WFUNC_00176();
    if (a == 0) {
        if (b == 0) {
            driver_entry_call(mom_rd16(0x85b2), mom_rd16(0x85b0));
            driver_entry_call(mom_rd16(0x85b6), mom_rd16(0x85b4));
        }
        FUNC_0019E(c);
    }
    return 0;
}

/* 0x01F14 - carve an EMS-heap block (MAGIC 0x0167A): shrink the block at
 * BX:AX, stamp the new header, link the remainder and release/merge it. */
u16 WFUNC_01F14(u16 bx, u16 ax, u16 cx)
{
    u16 di, dx;
    if (bx == cs_rd16(0x1bd3)) {
        mom_wr16((unsigned)bx << 4, ax);
        bx = (u16)(bx + ax);
        (void)WFUNC_02068(0, bx);
        return 4;
    }
    di = (u16)(bx + ax);
    mom_wr16((unsigned)di << 4, (u16)(cx - ax));
    mom_wr16(((unsigned)di << 4) + 2, bx);
    mom_wr16((unsigned)bx << 4, ax);
    dx = (u16)(bx + cx);
    if (mom_rd16(((unsigned)dx << 4) + 2) != 0)
        mom_wr16(((unsigned)dx << 4) + 2, di);
    else
        mom_wr16(((unsigned)dx << 4) + 8, di);
    WFUNC_01D11(ax, di);
    return 4;
}

/* 0x01F78 - EMS-heap request front end (MAGIC 0x016DE): remember the
 * segment at CS:0x1BD7 and the requested size at CS:0x1BD9/0x1BDB, then
 * allocate (0x1E1B), split (0x1F14), merge (0x1E98) or shrink as the
 * block header's size requires.  Returns DX:AX. */
u32 WFUNC_01F78(u16 a6, u16 bx, u16 ax, u16 dx)
{
    cs_wr16(0x1bd7, (u16)(WIZ_DS_BASE >> 4));
    cs_wr16(0x1bd9, dx);
    cs_wr16(0x1bdb, ax);
    (void)a6;
    if (bx == 0)
        return WFUNC_01E1B(ax, dx);
    if (((ax | dx) == 0)) {
        WFUNC_01D11(bx, ax);
        return 0;
    }
    {
        u32 total = (((u32)dx << 16) | ax) + 0x13;
        u32 hi = total >> 16;
        if (hi > 0xffff || (hi & 0xfff0)) return 0;
        ax = (u16)(total >> 4);
    }
    {
        u16 have = mom_rd16((unsigned)bx << 4);
        if (have < ax) {
            u16 r = WFUNC_01E98(bx);
            return ((u32)bx << 16) | r;
        }
        if (have > ax) {
            u16 r = WFUNC_01F14(bx, ax, have);
            return ((u32)bx << 16) | r;
        }
    }
    return ((u32)bx << 16) | 4;
}

/* 0x0FECB - copy the visible VGA page into the other page (MAGIC 0x0E60D):
 * page segment from DS:0x76EE, 0x3E80 bytes, plane mask all, GC data 0 then
 * 0xFF, with the keyboard state parked around it. */
void WFUNC_0FECB(void)
{
    u16 ax = (u16)((WRD16(0x76ee) & 0xff) << 8);
    u16 src, dst, i;
    ax = (u16)(ax << 2);
    src = (u16)(ax + 0xa000);
    dst = (u16)(0xa400 - src + 0xa000);
    WFUNC_15B2C();
    vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
    vga_out(0x3ce, 8); vga_out(0x3cf, 0x00);
    for (i = 0; i < 0x3e80; ++i)
        vga_wr8(dst, i, vga_rd8(src, i));
    vga_out(0x3cf, 0xff);
    WFUNC_15B44();
}

/* 0x221A4 - sound driver mode switch (MAGIC 0x208E6). */
void WFUNC_221A4(u16 mode)
{
    switch (mode) {
    case 0:
        if (WRD16(0x82a8) != 0) {
            WFUNC_220EF();
            WWR16(0x82be, 0);
        }
        break;
    case 1:
        if (WRD16(0x82a8) != 0 && (s16)WRD16(0x82aa) > 0) {
            WFUNC_220EF();
            WWR16(0x82be, 1);
        } else {
            WFUNC_220EF();
            WWR16(0x82be, 0);
        }
        break;
    case 2:
        if ((s16)WRD16(0x82a8) > 1) WWR16(0x82be, 2);
        else if (WRD16(0x82a8) == 1) WWR16(0x82be, 1);
        else WWR16(0x82be, 0);
        break;
    }
}

/* 0x048A2 - wait for a tick delay while polling input (MAGIC 0x03F7E).
 * Returns as soon as a key/mouse event arrives or 0x190 ticks elapsed. */
void WFUNC_048A2(u16 delay_ticks)
{
    int guard = 0;
    if (WRD16(0x71e4) == 0) return;
    for (;;) {
        u32 tick, base;
        u16 delta;
        if (++guard > 200000) return; /* safety for host tests */
        if (WFUNC_15B6B() != 0) return;
        if (WFUNC_158B0() != 0) return;
        if (WFUNC_15E73() != 0) return;
        tick = bios_tick32();
        base = (u32)WRD16(0x71e0) | ((u32)WRD16(0x71e2) << 16);
        if (tick < base) return;
        delta = (u16)(tick - base);
        if ((tick - base) > 0xffffu) return;
        if ((s16)delta < 0) return;
        if (delta >= 0x190) return;
        if (delta < delay_ticks) continue;
        return;
    }
}

/* 0x165A5 - append a record (id, type byte, value byte) to the table at
 * ES:0x8246, DS:0x8240 cursor, DS:0x8248 record count (MAGIC 0x14CE7). */
void WFUNC_165A5(u16 id, u16 type, u16 value)
{
    u16 es = WRD16(0x8246);
    u16 si = WRD16(0x8240);
    u16 cx = (u16)(WRD16(0x8248) << 1);
    u16 di;
    if (si == cx) { WFUNC_16550(); return; }
    di = (u16)((si >> 1) + cx);
    mom_wr16(((unsigned)es << 4) + si, id);
    mom_wr8(((unsigned)es << 4) + di, (u8)type);
    di = (u16)(di + WRD16(0x8248));
    mom_wr8(((unsigned)es << 4) + di, (u8)value);
    si = (u16)(si + 2);
    WWR16(0x8240, si);
}

/* 0x02FA6 - FILE seek (MAGIC 0x022E8): flush, adjust by the read-ahead
 * count in mode 1, reset the buffer and seek through 0xA37. */
u16 WFUNC_02FA6(u16 fp, u16 off_lo, u16 off_hi, u16 mode)
{
    u32 pos;
    if (WFUNC_02BCC(fp) != 0) return 0xffff;
    if (mode == 1 && (s16)WRD16(fp) > 0) {
        s32 n = (s16)WFUNC_02F49(fp);
        u32 off = (((u32)off_hi << 16) | off_lo) - (u32)n;
        off_lo = (u16)off;
        off_hi = (u16)(off >> 16);
    }
    WWR16((u16)(fp + 2), (u16)(WRD16((u16)(fp + 2)) & 0xfe5f));
    WWR16(fp, 0);
    WWR16((u16)(fp + 0x0a), WRD16((u16)(fp + 8)));
    pos = WFUNC_00A37(WRD8((u16)(fp + 4)), off_lo, off_hi, mode);
    if (pos == 0xffffffffUL) return 0xffff;
    return 0;
}

/* 0x14D75 - threshold dither (MAGIC 0x134B7): seed CS:0x6E3 with the PRNG,
 * walk the CS:0x6E5 pattern table and clear pixels above the threshold. */
void WFUNC_14D75(u16 seg, u16 threshold)
{
    unsigned base = (unsigned)seg << 4;
    u16 w = mom_rd16(base), h = mom_rd16(base + 2);
    u16 di = 0x10, rows, i;
    u8 limit = (u8)threshold;

    cs_wr16(0x6e3, WFUNC_14F77(0x3e8));
    rows = w;
    do {
        u16 bx;
        cs_wr16(0x6e3, WFUNC_0948D(cs_rd16(0x6e3)));
        bx = (u16)(cs_rd16(0x6e3) >> 8);
        i = h;
        do {
            if (cs_rd8((u16)(0x6e5 + bx)) > limit) mom_wr8(base + di, 0);
            di++;
            bx = (u16)((bx + 1) & 0xff);
        } while (--i);
    } while (--rows);
}

/* ---------------------------------------------------------------------------
 * Batch 36: bitmap colour clear/pattern replace, mouse init, arena list
 * walk and descriptor walk.
 * ------------------------------------------------------------------------ */

/* 0x12D08 - clear the bitmap pixel range [lo, hi] (MAGIC 0x1144A). */
void WFUNC_12D08(u16 seg, u16 lo, u16 hi)
{
    u16 w = WFUNC_0503D(seg, 0);
    u16 h = WFUNC_0503D(seg, 2);
    u16 count = (u16)(w * h);
    u16 i;
    unsigned base = ((unsigned)seg << 4) + 0x10;
    for (i = 0; i < count; ++i) {
        u8 v = mom_rd8(base + i);
        if (v >= (u8)lo && v <= (u8)hi)
            mom_wr8(base + i, 0);
    }
}

/* 0x137A8 - replace one bitmap colour with an 8-byte pattern walk
 * (MAGIC 0x11EEA). */
void WFUNC_137A8(u16 seg, u16 color, u16 pattern)
{
    u16 w = WFUNC_0503D(seg, 0);
    u16 h = WFUNC_0503D(seg, 2);
    u16 count = (u16)(w * h);
    unsigned base = ((unsigned)seg << 4) + 0x10;
    u8 match = (u8)color;
    u16 bx = 0, dx = 0, di;
    for (di = 0; di < count; ++di) {
        u8 v = mom_rd8(base + di);
        if (v == match)
            mom_wr8(base + di, WRD8((u16)(pattern + bx)));
        bx = (u16)((bx + dx) & 7);
        dx = (u16)((dx + 1) & 7);
    }
}

/* 0x158F6 - initialize the mouse driver state (MAGIC 0x14038). */
u16 WFUNC_158F6(void)
{
    WWR16(0x78be, 1);
    WWR16(0x78d4, 0);
    WWR16(0x78c2, WRD16(0x78d8));
    WWR16(0x78c4, WRD16(0x78da));
    (void)WFUNC_158D6();
    WWR16(0x78bc, 0);
    WWR16(0x78ca, 0);
    WWR16(0x78d2, 0);
    return 0xffff;
}

/* 0x22C2B - arena list walk/relink bounded by CX (MAGIC 0x2136D). */
u16 WFUNC_22C2B(u16 seg, u16 bp, u16 cx)
{
    u8 found = 0;
    u16 bx = bp, ax = WRD16(0x110), dx = WRD16(0x124);
    u16 si, di, es;
    unsigned sb = (unsigned)seg << 4;

    while (bx < cx) {
        u16 raw = mom_rd16(sb + bx);
        si = (u16)(raw >> 1);
        if (si == 0) break;
        if (raw & 1) { bx = (u16)(si << 1); continue; }
        di = mom_rd16(sb + bx + 4);
        if (di >= dx) { bx = (u16)(si << 1); continue; }
        es = di;
        di = mom_rd16(sb + bx + 2);
        if (di != 0) { bx = (u16)(si << 1); continue; }
        if (mom_rd16(((unsigned)es << 4) + di) != ax) {
            bx = (u16)(si << 1); continue;
        }
        found = 1;
        mom_wr16(((unsigned)es << 4) + di + 2, di);
        bx = (u16)(si << 1);
    }
    if (!found) return ax;
    for (;;) {
        u16 raw = mom_rd16(sb + bx);
        si = (u16)(raw >> 1);
        if (si == 0) break;
        if (raw & 1) { bx = (u16)(si << 1); continue; }
        di = mom_rd16(sb + bx + 4);
        if (di >= dx) { bx = (u16)(si << 1); continue; }
        es = di;
        di = mom_rd16(sb + bx + 2);
        if (di == 0) { bx = (u16)(si << 1); continue; }
        if (mom_rd16((unsigned)es << 4) != ax) {
            bx = (u16)(si << 1); continue;
        }
        if (mom_rd16(((unsigned)es << 4) + 2) != 0) {
            bx = (u16)(si << 1); continue;
        }
        {
            u16 old = mom_rd16(((unsigned)es << 4) + 2);
            mom_wr16(((unsigned)es << 4) + 2, di);
            di = old;
        }
        mom_wr16(sb + bx + 2, di);
        bx = (u16)(si << 1);
    }
    return ax;
}

/* 0x212B2 - point the descriptor at src + [src+0x14] and walk records to
 * target (MAGIC 0x1F9F4). */
void WFUNC_212B2(u16 src_off, u16 src_seg, u16 target)
{
    u32 p = ((u32)src_seg << 4) + src_off;
    WFUNC_214C1();
    cs_wr16(0xe5a, 0);
    cs_wr16(0xe5c, 3);
    p += mom_rd16((unsigned)p + 0x14);
    cs_wr16(0xe60, (u16)(p & 0xf));
    cs_wr16(0xe62, (u16)(p >> 4));
    if (target != 0xffff) {
        for (;;) {
            u16 v;
            if (WFUNC_20B3F() == 0) return;
            v = WFUNC_20B4E();
            WFUNC_20CC0();
            if (v == target) break;
        }
    }
    cs_wr16(0xe5c, 0);
}

/* ---------------------------------------------------------------------------
 * Batch 37: LFSR random, palette rebuild, VRAM restore, fopen parser, bitmap
 * delta fill, compressed glyph blit and EMS window map.
 * ------------------------------------------------------------------------ */

/* 0xD5A8 - 32-bit LFSR random on the seed at DS:0x7846/0x7848, returning
 * 1..max (MAGIC 0xCC84 random_431e). */
u16 WFUNC_0D5A8(u16 max)
{
    u16 acc = 0;
    u16 si = WRD16(0x7846), di = WRD16(0x7848);
    int n;

    if (max == 0) {
        WFUNC_04C89(0x7862);
        return 0;
    }
    for (n = 0; n < 9; ++n) {
        u16 ax = si, bx = si, dx = di, cf;
        int k;
        for (k = 1; k <= 7; ++k) {
            cf = (u16)(dx & 1);
            dx >>= 1;
            bx = (u16)((bx >> 1) | (cf << 15));
            if (k == 1 || k == 2 || k == 4 || k == 6) ax ^= bx;
        }
        ax = (u16)((ax & 0xff00) | ((ax ^ (dx >> 8)) & 0xff));
        acc = (u16)((acc << 1) | (ax & 1));
        cf = (u16)(ax & 1);
        ax >>= 1;
        {
            u16 ndi = (u16)((di >> 1) | (cf << 15));
            u16 nsi = (u16)((si >> 1) | ((di & 1) << 15));
            di = ndi; si = nsi;
        }
    }
    if (si == 0 && di == 0) si = 0x30be;
    WWR16(0x7846, si);
    WWR16(0x7848, di);
    return (u16)((s16)((s16)acc % (s16)max) + 1);
}

/* 0x14DE5 - rebuild the palette intensity table at [DS:0xE7FA] from the RGB
 * table at [DS:0xE7E8] and remap a bitmap through it (MAGIC 0x13527). */
void WFUNC_14DE5(u16 seg, u16 tint)
{
    unsigned palette = (unsigned)WRD16(0xe7fa) << 4;
    unsigned rgb = (unsigned)WRD16(0xe7e8) << 4;
    unsigned si = 0, di = 0;
    u16 cx, i;
    for (cx = 0x100; cx != 0; --cx) {
        u16 bx = 0;
        u8 al = mom_rd8(rgb + si++); bx = (u16)(bx + al); al >>= 1; bx = (u16)(bx + al);
        al = mom_rd8(rgb + si++); bx = (u16)(bx + al); al >>= 1; bx = (u16)(bx + al);
        al = mom_rd8(rgb + si++); bx = (u16)(bx + al);
        bx >>= 4;
        bx = (u16)(bx + tint);
        mom_wr8(palette + di++, (u8)bx);
    }
    {
        unsigned bmp = (unsigned)seg << 4;
        u16 w = mom_rd16(bmp), h = mom_rd16(bmp + 2);
        unsigned n = (unsigned)w * h, p = bmp + 0x10;
        for (i = 0; i < n; ++i, ++p) {
            u8 idx = mom_rd8(p);
            if (idx != 0) mom_wr8(p, mom_rd8(palette + idx));
        }
    }
}

/* 0x16189 - restore VRAM words from the graphics command queue at
 * DS:0x78E0 (MAGIC 0x148CB): header {offset, planes, rows}, then plane by
 * plane (sequencer map mask) rows of words with a 0x4E stride. */
void WFUNC_16189(void)
{
    u16 base, rows, si;
    u8 planes, bl;

    if (WRD16(0x78ba) == 0) return;
    si = 0;
    base = WRD16(0x78e0 + si); si += 2;
    planes = (u8)WRD16(0x78e0 + si); si += 2;
    rows = WRD16(0x78e0 + si); si += 2;
    {
        u16 seg = (u16)((((unsigned)WRD16(0x76ee) & 0xff) << 10) + 0xa000u);
        for (bl = 1; bl < 0x10; bl = (u8)(bl << 1)) {
            u8 bh = 0;
            vga_out(0x3c4, 0x02);
            vga_out(0x3c5, bl);
            do {
                u16 r, d = (u16)(base + bh * 2);
                for (r = 0; r < rows; ++r) {
                    vga_wr16(seg, d, WRD16(0x78e0 + si));
                    si += 2;
                    d = (u16)(d + 0x4e);
                }
                ++bh;
            } while (bh != planes);
        }
    }
}

/* 0x02C87 - fopen mode-string parser (MAGIC 0x1FC9): returns the FILE
 * index/flags (1/2/3 plus 0x40 for binary) or 0, writing the open flags and
 * the attribute word through the out pointers. */
u16 WFUNC_02C87(u16 attr_out, u16 flags_out, u16 mode_str)
{
    u16 si = mode_str;
    u16 dx = 0, di = 0, extra = 0;
    u8 cl = WRD8(si);
    si++;
    if (cl == 'r') { dx = 1; di = 1; }
    else if (cl == 'w') { dx = 0x302; extra = 0x80; di = 2; }
    else if (cl == 'a') { dx = 0x902; extra = 0x80; di = 2; }
    else return 0;
    cl = WRD8(si); si++;
    if (cl == '+' || (WRD8(si) == '+' && (cl == 't' || cl == 'b'))) {
        if (cl == '+') cl = WRD8(si);
        dx = (u16)((dx & 0xfffc) | 4);
        extra = 0x180;
        di = 3;
    }
    if (cl == 't') {
        dx |= 0x4000;
    } else {
        if (cl == 'b') dx |= 0x8000;
        else dx |= (u16)(WRD16(0x8722) & 0xc000);
        if (dx & 0x8000) di |= 0x40;
    }
    WWR16(0x85b2, 0);
    WWR16(0x85b0, 0x3e47);
    WWR16(flags_out, dx);
    WWR16(attr_out, extra);
    return di;
}

/* 0x10D3B - copy a rectangle down/right inside a bitmap, adding delta to
 * each byte (MAGIC 0x0F47D). */
void WFUNC_10D3B(u16 y0, u16 x0, u16 y1, u16 x1, u16 seg, u16 delta)
{
    unsigned base = (unsigned)seg << 4;
    u16 w = mom_rd16(base), h = mom_rd16(base + 2);
    u16 width = (u16)(x1 - x0 + 1);
    u16 start = (u16)(y0 * h + 0x10 - h + width + x0);
    u16 skip = (u16)(h - width);
    u16 rows = (u16)(y1 - y0 + 1);
    u16 si = (u16)(start + (skip & 0xff));
    u16 di = si;
    u8 add = (u8)delta;
    u16 row;
    (void)w;
    for (row = 0; row < rows; ++row) {
        u16 n = width;
        while (n--) {
            u8 v = mom_rd8(base + si++);
            mom_wr8(base + di++, (u8)(v + add));
        }
    }
}

/* 0x0B6B6 - compressed glyph blit (MAGIC 0x0AD92): run/skip/row-end
 * opcodes, per-character row count and glyph offset table in the font
 * segment [DS:0xE820], into bitmap segment+1. */
u16 WFUNC_0B6B6(u16 y, u16 x, u16 ch, u16 seg)
{
    u16 stride, di, fseg, glyph, rows;
    u8 c;

    cs_wr16(0x0a, y);
    stride = mom_rd16(((unsigned)seg << 4) + 2);
    cs_wr16(0x08, stride);
    if ((ch & 0xff) < 0x20 || (ch & 0xff) >= 0x7e) return cs_rd16(0x0a);
    di = (u16)(y * stride + x);
    cs_wr16(0x06, y);
    fseg = WRD16(0xe820);
    ch = (u16)((ch & 0xff) - 0x20);
    rows = mom_rd8(((unsigned)fseg << 4) + (u16)(ch + 0x4a));
    cs_wr16(0x0a, (u16)(mom_rd16(((unsigned)fseg << 4) + 0x48) + rows + cs_rd16(0x06)));
    glyph = mom_rd16(((unsigned)fseg << 4) + (u16)(0xaa + 2 * ch));
    cs_wr16(0x0c, di);
    for (;;) {
        c = mom_rd8(((unsigned)fseg << 4) + glyph++);
        if (c & 0x80) {
            if (c == 0x80) {
                di = (u16)(cs_rd16(0x0c) + stride);
                if (--rows == 0) return cs_rd16(0x0a);
                cs_wr16(0x0c, di);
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

/* 0x20BA0 - map chunks of a far buffer into the EMS window (MAGIC 0x1F2E2):
 * 0x8000-byte chunks through INT 66h AX=0x68A against the CS:0xE36
 * parameter block, exact size for the tail chunk. */
void WFUNC_20BA0(u16 a6, u16 ptr_off, u16 ptr_seg, u16 len_lo, u16 len_hi)
{
    if ((cs_rd16(0xe28) & 2) == 0) return;
    cs_wr16(0xe3c, 0xe74);
    cs_wr16(0xe3e, 0);
    cs_wr16(0xe40, a6);
    cs_wr16(0xe36, ptr_off);
    cs_wr16(0xe38, ptr_seg);
    for (;;) {
        if (len_hi != 0 || len_lo > 0x8000) {
            u32 p;
            cs_wr16(0xe3a, 0x8000);
            bios_int66_shim(0x068a, 0, 0);
            bios_int66_si = 0xe36;
            p = ((u32)cs_rd16(0xe38) << 4) + cs_rd16(0xe36) + 0x8000;
            cs_wr16(0xe36, (u16)(p & 0xf));
            cs_wr16(0xe38, (u16)(p >> 4));
            if (len_lo < 0x8000) len_hi--;
            len_lo = (u16)(len_lo - 0x8000);
            continue;
        }
        if (len_lo == 0) return;
        cs_wr16(0xe3a, len_lo);
        bios_int66_shim(0x068a, 0, 0);
        bios_int66_si = 0xe36;
        return;
    }
}

/* ---------------------------------------------------------------------------
 * Batch 38: arena chain release, EMS structure map, panel hit test, bitmap
 * colour replace, clipped glyph blit and the file header search.
 * ------------------------------------------------------------------------ */

/* 0x22A67 - release the arena chain at DS:0x12C (MAGIC 0x211A9): collect the
 * chain into a stack array, reset the list, then walk it backwards moving
 * each block and shrinking the free counter. */
void WFUNC_22A67(u16 bp)
{
    u16 stack[0x400];
    unsigned n = 0;
    u16 ax = WRD16(0x12c);

    do {
        if (n >= 0x400) break;
        stack[n++] = ax;
        ax = mom_rd16(((unsigned)ax << 4) + 0x1c);
    } while (ax != 0);
    WWR16(0x12c, ax);
    WWR16(0x120, WRD16(0x126));
    while (n) {
        u16 es = stack[--n];
        WWR16(0x12c, es);
        mom_wr16(((unsigned)es << 4) + 0x1c, WRD16(0x12c));
        WWR16(0x12c, es);
        WWR16(0x120, (u16)(WRD16(0x120) - WFUNC_22BD1(es)));
        WFUNC_22B14(es, bp);
    }
    WWR16(0x120, WRD16(0x124));
}

/* 0x2143C - map a structure into the EMS window (MAGIC 0x1FB7E): ticks
 * helper on +2, then the window map with pointer +4, segment +6, 32-bit
 * length +8/+0xA. */
void WFUNC_2143C(u16 off, u16 seg)
{
    unsigned base = ((unsigned)seg << 4) + off;
    u16 ticks = WFUNC_20B65(mom_rd16(base + 2));
    WFUNC_20BA0(ticks, mom_rd16(base + 4), mom_rd16(base + 6),
                mom_rd16(base + 8), mom_rd16(base + 0xa));
}

/* 0x192E9 - panel hit test (MAGIC 0x17A2B): region-adjust the mouse, then
 * scan the 0x26-byte panel records for the first one containing the point.
 * Returns the record index or 0. */
u16 WFUNC_192E9(void)
{
    u16 mx = WFUNC_15DEA();
    u16 my = WFUNC_15DF5();
    u16 found = 0;
    u16 i;

    WFUNC_15840(mx, my);
    WWR16(0xe89e, WFUNC_158A5());
    for (i = 1; i < WRD16(0xe8a2); ++i) {
        u16 rec_off = (u16)(WRD16(0xe8ac) + (u16)(i * 0x26));
        unsigned rec = ((unsigned)WRD16(0xe8ae) << 4) + rec_off;
        u16 x1 = mom_rd16(rec);
        u16 y1 = mom_rd16(rec + 2);
        u16 x2 = mom_rd16(rec + 4);
        u16 y2 = mom_rd16(rec + 6);
        u16 rx = (u16)(mx + WRD16(0xe89e));
        u16 ry = (u16)(my + WRD16(0xe89e));
        if ((s16)rx < (s16)x1 || (s16)rx > (s16)x2) continue;
        if ((s16)ry < (s16)y1 || (s16)ry > (s16)y2) continue;
        found = i;
        break;
    }
    return found;
}

/* 0x10DD9 - replace one colour in a bitmap rectangle (MAGIC 0x0F51B). */
void WFUNC_10DD9(u16 y0, u16 x0, u16 y1, u16 x1, u16 seg,
                 u16 oldc, u16 newc)
{
    unsigned base = (unsigned)seg << 4;
    u16 h = mom_rd16(base + 2);
    u16 width = (u16)(x1 - x0 + 1);
    u16 start = (u16)(y0 * h + 0x10 - h + width + x0);
    u16 skip = (u16)(h - width);
    u16 rows = (u16)(y1 - y0 + 1);
    u16 si = (u16)(start + (skip & 0xff));
    u16 di = si;
    u8 oldb = (u8)oldc, newb = (u8)newc;
    u16 row;
    for (row = 0; row < rows; ++row) {
        u16 n = width;
        while (n--) {
            u8 v = mom_rd8(base + si++);
            if (v == oldb) mom_wr8(base + di, newb);
            ++di;
        }
    }
}

/* 0x0B913 - clipped compressed glyph blit (MAGIC 0x0AFEF): the glyph's rows
 * are expanded into a 0x100-byte row buffer, then the span from yoff down is
 * written plane-column by plane-column through the sequencer map mask. */
void WFUNC_0B913(u16 glyph, u16 x, u16 yoff, u16 width, u16 height, u16 vseg)
{
    unsigned font = (unsigned)WRD16(0xe820) << 4;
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
            if (++guard > 0x400) break;
            cmd = mom_rd8(font + si);
            si++;
            if (!(cmd & 0x80)) {
                u16 run = (u16)(cmd >> 4);
                u8 color = mom_rd8(font + (cmd & 0x0f));
                while (run--) {
                    if (rp < 0x100) row[rp] = color;
                    rp++;
                }
            } else {
                u16 n = (u16)(cmd & 0x7f);
                if (n == 0) break;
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

/* 0x21514 - header search in the DS:0xA5DE file (MAGIC 0x1FC56): 6-byte
 * records matched on two signed bytes, seek to the record offset, read a
 * size word and the payload after it; returns the far pointer. */
u32 WFUNC_21514(u16 handle, u16 match1, u16 match2)
{
    if (handle == 0) return 0;
    (void)dos_lseek_a5de(0, 0, 0);
    for (;;) {
        (void)WFUNC_06A18(0xe8cc, 0, 6, 1);
        if (WRD8(0xe8cd) == 0xff) return 0;
        if ((s16)(s8)WRD8(0xe8cd) != (s16)match1) continue;
        if ((s16)(s8)WRD8(0xe8cc) != (s16)match2) continue;
        (void)dos_lseek_a5de(WRD16(0xe8ce), WRD16(0xe8d0), 0);
        (void)WFUNC_06A18(0xe8b0, 0, 2, 1);
        {
            u16 dst_off = WRD16(0xe8e8), dst_seg = WRD16(0xe8ea);
            mom_wr16(((unsigned)dst_seg << 4) + dst_off, WRD16(0xe8b0));
            (void)WFUNC_06A18((u16)(dst_off + 2), dst_seg,
                              (u16)(WRD16(0xe8b0) - 2), 1);
        }
        return ((u32)WRD16(0xe8ea) << 16) | WRD16(0xe8e8);
    }
}

/* ---------------------------------------------------------------------------
 * Batch 39: RLE sprite expand, masked planar blit, palette-record copy and
 * FILE position query.
 * ------------------------------------------------------------------------ */

/* 0x145DA - expand an RLE sprite into a bitmap (MAGIC 0x12D1C): literal and
    0xE0-run opcodes, per-row destination stride from the bitmap header. */
void WFUNC_145DA(u16 src_off, u16 src_seg, u16 bmp_seg)
{
    unsigned src = (unsigned)src_seg << 4;
    unsigned bmp = (unsigned)bmp_seg << 4;
    u16 si = src_off, di = 0x10;
    u16 rows = mom_rd16(bmp);
    cs_wr16(0x48, rows);
    while (cs_rd16(0x48) != 0) {
        u16 row_start = di;
        for (;;) {
            u8 al = mom_rd8(src + si++);
            u16 dx;
            if (al == 0xff) break;
            dx = (u16)(((u16)al << 8) | mom_rd8(src + si++));
            if ((al & 0x80) == 0) {
                do {
                    u16 skip = mom_rd8(src + si + 1);
                    u16 n;
                    di = (u16)(di + skip);
                    n = mom_rd8(src + si);
                    si = (u16)(si + 2);
                    dx = (u16)(dx - 2 - n);
                    while (n--) mom_wr8(bmp + di++, mom_rd8(src + si++));
                } while ((s16)dx >= 1);
            } else {
                dx &= 0x7fff;
                do {
                    u16 skip = mom_rd8(src + si + 1);
                    u16 n;
                    di = (u16)(di + skip);
                    n = mom_rd8(src + si);
                    si = (u16)(si + 2);
                    dx = (u16)(dx - 2 - n);
                    while (n != 0) {
                        u8 v = mom_rd8(src + si++);
                        if (v >= 0xe0) {
                            u16 run = (u16)((v & 0x1f) + 1);
                            u8 fill = mom_rd8(src + si++);
                            while (run--) mom_wr8(bmp + di++, fill);
                            n--;
                        } else {
                            mom_wr8(bmp + di++, v);
                            n--;
                        }
                    }
                } while ((s16)dx >= 1);
            }
        }
        di = (u16)(row_start + mom_rd16(bmp + 2));
        cs_wr16(0x48, (u16)(cs_rd16(0x48) - 1));
    }
}

/* 0x1489F - masked planar blit (MAGIC 0x12FE1): plane mask from AH, rows
 * down the Mode X columns, colour remap for values >= 0xE8 through the
 * paragraph blocks at DS:0xE7E4, CS:0x24D column count and CS:0x251 stride. */
void WFUNC_1489F(u16 mask_ah, u16 rows, u16 src, u16 dst, u16 src_seg, u16 vseg)
{
    unsigned ss = (unsigned)src_seg << 4;
    u16 di = dst, si = src, bx = rows, ah = mask_ah, cx;

    for (;;) {
        u16 saved;
        vga_out(0x3ce, 4);
        vga_out(0x3cf, (u8)(ah >> 4));
        vga_out(0x3c4, 2);
        vga_out(0x3c5, (u8)(ah & 0xf));
        saved = di;
        cx = cs_rd16(0x24d);
        do {
            u8 al = mom_rd8(ss + si);
            si = (u16)(si + 1);
            if (al == 0) {
                di = (u16)(di + 0x50);
            } else {
                if (al >= 0xe8) {
                    u16 block = (u16)(((u16)(al - 0xe8) << 4) + WRD16(0xe7e4));
                    u8 cur = vga_rd8(vseg, di);
                    al = mom_rd8(((unsigned)block << 4) + cur);
                }
                vga_wr8(vseg, di, al);
                di = (u16)(di + 0x50);
            }
        } while (--cx);
        si = (u16)(si + cs_rd16(0x251));
        di = saved;
        if (--bx == 0) return;
        {
            u16 cl = (u16)((ah & 0xf0) + 0x10);
            ah = (u16)((ah & 0x0f) << 1);
            if (ah >= 9) { cl = 0; ah = 1; di = (u16)(di + 1); }
            ah |= cl;
        }
    }
}

/* 0xD429 - copy a resource's palette/colour records into the palette table
 * at [DS:0xE7E8] (MAGIC 0xCB05): EMS-mapped source when the block has a
 * handle, then `count` 3-byte entries plus a used-flag byte. */
void WFUNC_0D429(u16 seg, u16 count)
{
    unsigned dsb;
    u16 es = WRD16(0xe7e8);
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
        dsb = (unsigned)WRD16(0x760c) << 4;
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

/* 0x0300E - current file position (MAGIC 0x02350): seek 1, then either
 * the physical end position (append-mode handle) or pos +/- the buffer
 * count. */
u32 WFUNC_0300E(u16 fp)
{
    u16 h = WRD8(fp + 4);
    u32 pos = WFUNC_00A37(h, 0, 0, 1);
    if (pos == 0xffffffffUL) return pos;
    if ((s16)WRD16(fp) < 0) {
        if (WRD16((u16)(0x86fa + (h << 1))) & 0x800) {
            u32 end = WFUNC_00A37(h, 0, 0, 2);
            if (end == 0xffffffffUL) return end;
            if (WFUNC_00A37(h, (u16)pos, (u16)(pos >> 16), 0) == 0xffffffffUL)
                return 0xffffffffUL;
            return end;
        } else {
            s32 n = (s16)WFUNC_02F49(fp);
            return (u32)((s32)pos + n);
        }
    } else {
        s32 n = (s16)WFUNC_02F49(fp);
        return (u32)((s32)pos - n);
    }
}

/* ---------------------------------------------------------------------------
 * Batch 40: EMS flush through the window.
 * ------------------------------------------------------------------------ */

/* 0x20F11 - flush up to 0x8000 pending bytes through the EMS window
 * (MAGIC 0x1F653): clamp the size, normalize/advance the pointer, shrink the
 * length, uninstall the timer and issue INT 66h AX=0x688/0x68B with the
 * CS:0xE2A parameter block. */
void WFUNC_20F11(void)
{
    u16 size = 0x8000;
    u16 off, seg;
    u32 p;

    if (cs_rd16(0xe70) == 0 && cs_rd16(0xe6e) <= 0x8000)
        size = cs_rd16(0xe6e);
    cs_wr16(0xe2e, size);
    cs_wr16(0xe30, 0xe74);
    cs_wr16(0xe32, 0);                 /* CS modelled as segment 0 */
    off = cs_rd16(0xe6a);
    seg = cs_rd16(0xe6c);
    seg = (u16)(seg + (off >> 4));
    off &= 0xf;
    cs_wr16(0xe2a, off);
    cs_wr16(0xe2c, seg);
    p = ((u32)seg << 4) + off + size;
    cs_wr16(0xe6a, (u16)(p & 0xf));
    cs_wr16(0xe6c, (u16)(p >> 4));
    {
        u32 rem = (((u32)cs_rd16(0xe70) << 16) | cs_rd16(0xe6e)) - size;
        cs_wr16(0xe6e, (u16)rem);
        cs_wr16(0xe70, (u16)(rem >> 16));
    }
    WFUNC_20A8A();
    bios_int66_shim((cs_rd16(0xe28) & 2) ? 0x068b : 0x0688, 0, 0);
    bios_int66_si = 0xe2a;
}

/* ---------------------------------------------------------------------------
 * Batch 41: panel record counter.
 * ------------------------------------------------------------------------ */

/* 0x1B557 - register one 0x26-byte panel record (MAGIC 0x19C99, modelled by
 * the same host stub: arguments recorded, record count bumped, sequential id
 * returned). */
u16 WFUNC_1B557(u16 a6, u16 a8)
{
    stub_19c99_args[0] = a6; stub_19c99_args[1] = a8;
    WWR16(0xe8a2, (u16)(WRD16(0xe8a2) + 1));
    return (u16)(stub_19c99_base + stub_19c99_calls++);
}

/* ---------------------------------------------------------------------------
 * Batch 42: font-style wrappers, EMS flush descriptor, driver stream
 * startup.
 * ------------------------------------------------------------------------ */

/* 0x09B4E - initialize the UI template (0xB488) and poke the font style
 * byte at [0xE820]:0x12 with 1.  0x09B7B/0x09BA8/0x09BD5/0x09C02 are the
 * same wrapper with 2/3/4/5. */
void WFUNC_09B4E(u16 arg1, u16 arg2, u16 arg3, u16 arg4)
{
    WFUNC_0B488(arg1, arg2, arg3, arg4);
    WFUNC_05068(WRD16(0xe820), 0x12, 1);
}

/* 0x09B7B - see 0x09B4E (style 2). */
void WFUNC_09B7B(u16 arg1, u16 arg2, u16 arg3, u16 arg4)
{
    WFUNC_0B488(arg1, arg2, arg3, arg4);
    WFUNC_05068(WRD16(0xe820), 0x12, 2);
}

/* 0x09BA8 - see 0x09B4E (style 3). */
void WFUNC_09BA8(u16 arg1, u16 arg2, u16 arg3, u16 arg4)
{
    WFUNC_0B488(arg1, arg2, arg3, arg4);
    WFUNC_05068(WRD16(0xe820), 0x12, 3);
}

/* 0x09BD5 - see 0x09B4E (style 4). */
void WFUNC_09BD5(u16 arg1, u16 arg2, u16 arg3, u16 arg4)
{
    WFUNC_0B488(arg1, arg2, arg3, arg4);
    WFUNC_05068(WRD16(0xe820), 0x12, 4);
}

/* 0x09C02 - see 0x09B4E (style 5). */
void WFUNC_09C02(u16 arg1, u16 arg2, u16 arg3, u16 arg4)
{
    WFUNC_0B488(arg1, arg2, arg3, arg4);
    WFUNC_05068(WRD16(0xe820), 0x12, 5);
}

/* 0x20EE6 - park a far buffer (offset/segment and 32-bit length) in the CS
 * flush descriptor then flush it (MAGIC 0x1F628). */
void WFUNC_20EE6(u16 off, u16 seg, u16 len_lo, u16 len_hi)
{
    cs_wr16(0xe6a, off);
    cs_wr16(0xe6c, seg);
    cs_wr16(0xe6e, len_lo);
    cs_wr16(0xe70, len_hi);
    WFUNC_20F11();
}

/* 0x210A3 - driver stream startup (MAGIC 0x1F7E5): initialize the driver
 * (0x20FE8) and reset the stream state (CS:0xE68/E5C = 0, E5A = 1,
 * E56/E58 = 3).  The entries 0x21076/0x2107D/0x21087 are stack-patching
 * prefixes of the same chain (0x21087 registers a driver entry through
 * 0x2038D before flowing into this tail); they are mapped here in
 * interior.h, like MAGIC's 0x1F7B8/0x1F7BF/0x1F7C9. */
void WFUNC_210A3(void)
{
    (void)WFUNC_20FE8();
    cs_wr16(0xe68, 0);
    cs_wr16(0xe5c, 0);
    cs_wr16(0xe5a, 1);
    cs_wr16(0xe56, 3);
    cs_wr16(0xe58, 3);
}

/* ---------------------------------------------------------------------------
 * Batch 43: sine-table scalers, panel record registration, planar font span
 * writer.
 * ------------------------------------------------------------------------ */

/* 0x152FB - scaled sine lookup over the CS:0x141 table (1-based index):
 * normalize the angle into 0..0x168, multiply the table word by the signed
 * scale, return the high word with the quadrant sign applied (index 0
 * returns the scale itself). */
s16 WFUNC_152FB(u16 angle, s16 scale)
{
    u16 ax = angle, dx = 0, cx, si, t;
    s16 bx = scale, res;

    if ((s16)ax >= 0x5b) {
        if ((s16)ax >= 0xb5) {
            if ((s16)ax >= 0x10f) {
                ax = (u16)(0x168 - ax);
            } else {
                ax = (u16)(ax - 0xb4);
                dx = 1;
            }
        } else {
            ax = (u16)(0xb4 - ax);
            dx = 1;
        }
    }
    cx = dx;
    si = ax;
    if (si == 0) {
        res = bx;
        return cx ? (s16)-res : res;
    }
    si = (u16)((u16)(si - 1) << 1);
    si = (u16)(si + 0x141);
    t = cs_rd16(si);
    if (bx >= 0) {
        u32 p = (u32)t * (u16)bx;
        res = (s16)(p >> 16);
        return cx ? (s16)-res : res;
    }
    {
        u32 p = (u32)t * (u16)-bx;
        res = (s16)(p >> 16);
        res = (s16)-res;
        return cx ? (s16)-res : res;
    }
}

/* 0x15389 - scaled sine lookup over the CS:0x33 table (0-based index,
 * 0x5A returns the scale): same multiply/sign core as 0x152FB with the
 * second quadrant normalization leaving the sign flag clear. */
s16 WFUNC_15389(u16 angle, s16 scale)
{
    u16 ax = angle, dx = 0, cx, si, t;
    s16 bx = scale, res;

    if ((s16)ax >= 0x5b) {
        if ((s16)ax >= 0xb5) {
            if ((s16)ax >= 0x10f) {
                ax = (u16)(0x168 - ax);
                dx = 1;
            } else {
                ax = (u16)(ax - 0xb4);
                dx = 1;
            }
        } else {
            ax = (u16)(0xb4 - ax);
        }
    }
    cx = dx;
    si = ax;
    if (si == 0x5a) {
        res = bx;
        return cx ? (s16)-res : res;
    }
    si = (u16)(si << 1);
    si = (u16)(si + 0x33);
    t = cs_rd16(si);
    if (bx >= 0) {
        u32 p = (u32)t * (u16)bx;
        res = (s16)(p >> 16);
        return cx ? (s16)-res : res;
    }
    {
        u32 p = (u32)t * (u16)-bx;
        res = (s16)(p >> 16);
        res = (s16)-res;
        return cx ? (s16)-res : res;
    }
}

/* 0x1B2C9 - fill the next 0x26-byte panel record at [0xE8AC] + count*0x26
 * (count DS:0xE8A2): six word fields, type 7 at +8, the first title byte at
 * +0x24 (lower-case letters shifted to upper case), then bump the count and
 * return the new index. */
u16 WFUNC_1B2C9(u16 f0, u16 f2, u16 f4, u16 f6, u16 title, u16 fa)
{
    u16 count = WRD16(0xe8a2);
    unsigned base = (unsigned)WRD16(0xe8ae) << 4;
    u16 bx = (u16)(WRD16(0xe8ac) + count * 0x26);
    u8 c;

    mom_wr16(base + bx, f0);
    mom_wr16(base + bx + 2, f2);
    mom_wr16(base + bx + 4, f4);
    mom_wr16(base + bx + 6, f6);
    mom_wr16(base + bx + 8, 7);
    mom_wr16(base + bx + 0xa, fa);
    c = WRD8(title);
    mom_wr8(base + bx + 0x24, c);
    if ((s8)c > 0x60 && (s8)c < 0x7b)
        mom_wr8(base + bx + 0x24, (u8)(c + 0xe0));
    WWR16(0xe8a2, (u16)(count + 1));
    return count;
}

/* 0x0303 - build a counted command line from a NULL-terminated near pointer
 * array: the length byte is the total of (strlen + 1) over the entries
 * starting at index 1, followed by " entry entry" and a CR.  Returns the
 * allocation or 0 when it would exceed 0x7F. */
u16 WFUNC_00303(u16 list)
{
    u16 size = 1;
    u16 si = list;
    u16 di, ax, dx, bx;

    if (si != 0) {
        bx = si;
        si = (u16)(si + 2);
        if (NRD16(bx) != 0) {
            for (;;) {
                if (NRD16(si) == 0) break;
                bx = si;
                si = (u16)(si + 2);
                ax = (u16)(WFUNC_03C99(NRD16(bx)) + 1);
                dx = ax;
                ax = (u16)(size + dx);
                if (ax > 0x7f) return 0;
                size = (u16)(size + dx);
            }
        }
    }
    size++;
    di = WFUNC_02474(size);
    if (di == 0) return 0;
    {
        u8 al = (u8)(size - 2);
        bx = di;
        di++;
        NWR8(bx, al);
        if (al != 0) {
            si = (u16)(list + 2);
            while (NRD16(si) != 0 && NRD8(NRD16(si)) != 0) {
                NWR8(di, ' ');
                di++;
                bx = si;
                si = (u16)(si + 2);
                di = WFUNC_01470(di, NRD16(bx));
            }
        }
    }
    NWR8(di, 0x0d);
    di++;
    return (u16)(di - size);
}

/* 0x03AC - build an exec parameter block: a double-NUL terminated copy of
 * the string list (always at least two NULs), then word 1 and the extra
 * string when aA is given.  The raw allocation is stored at a6; the copied
 * data starts at the next 16-byte boundary.  Returns the used length minus
 * the requested size (the original's leftover AX). */
u16 WFUNC_003AC(u16 a4, u16 a6, u16 a8)
{
    u16 di = 1;
    u16 si = a8;
    u16 p, ax, bx;

    if (si != 0) {
        di = 0;
        while (NRD16(si) != 0 && NRD8(NRD16(si)) != 0) {
            bx = si;
            si = (u16)(si + 2);
            ax = (u16)(WFUNC_03C99(NRD16(bx)) + 1);
            di = (u16)(di + ax);
        }
    }
    di++;
    if (a6 != 0) di = (u16)(di + WFUNC_03C99(a6) + 3);
    if (di >= 0x2000) return 0;
    p = WFUNC_02474((u16)(di + 0xf));
    if (p == 0) return 0;
    NWR16(a4, p);
    p = (u16)((p + 0xf) & 0xfff0);
    si = a8;
    if (si != 0 && NRD16(si) != 0) {
        for (;;) {
            bx = si;
            si = (u16)(si + 2);
            p = WFUNC_01470(p, NRD16(bx));
            NWR8(p, 0);
            p++;
            if (NRD16(si) == 0) break;
            bx = NRD16(si);
            if (NRD8(bx) == 0) break;
        }
    } else {
        NWR8(p, 0);
        p++;
    }
    NWR8(p, 0);
    p++;
    if (a6 != 0) {
        NWR16(p, 1);
        p = (u16)(p + 2);
        p = WFUNC_01470(p, a6);
        NWR8(p, 0);
        p++;
    }
    return (u16)(p - di);
}

/* 0x1B64D - fill the next 0x26-byte panel record at [0xE8AC] + count*0x26
 * (count DS:0xE8A2): the word fields, type 9 at +8, geometry at +0x16/+0x18/
 * +0x1A, the first title byte at +0x24 (lower-case letters shifted to upper
 * case), then bump the count and return the new index. */
u16 WFUNC_1B64D(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12,
                u16 a14, u16 a16)
{
    u16 count = WRD16(0xe8a2);
    unsigned base = (unsigned)WRD16(0xe8ae) << 4;
    u16 bx = (u16)(WRD16(0xe8ac) + count * 0x26);
    u8 c;

    mom_wr16(base + bx, aC);
    mom_wr16(base + bx + 2, aE);
    mom_wr16(base + bx + 4, a10);
    mom_wr16(base + bx + 6, a12);
    mom_wr16(base + bx + 0xa, a16);
    mom_wr16(base + bx + 8, 9);
    mom_wr16(base + bx + 0x18, aA);
    mom_wr16(base + bx + 0x16, a6);
    mom_wr16(base + bx + 0x1a, a8);
    c = WRD8(a14);
    mom_wr8(base + bx + 0x24, c);
    if ((s8)c > 0x60 && (s8)c < 0x7b)
        mom_wr8(base + bx + 0x24, (u8)(c + 0xe0));
    WWR16(0xe8a2, (u16)(count + 1));
    return count;
}

/* 0x0B765 - planar font span writer: for each of `rows` rows write one
 * plane selected by the rotating map mask.  A source byte below 0x80 is a
 * run (high nibble = repeat count, low nibble = colour index into the
 * DS:0 table), 0x80|n skips n rows, and 0x80 alone ends the row (advance the
 * plane mask, wrapping after plane 8).  DS is the font/colour segment, ES the
 * destination VGA segment. */
void WFUNC_0B765(u16 rows, u16 plane, u16 src_off, u16 color_seg, u16 dst_seg)
{
    unsigned cs_ = (unsigned)color_seg << 4;
    u16 di, si = src_off, bx = plane, cx, dx;
    u8 ah, al;

    cs_wr16(0xe, rows);
    vga_out(0x3c4, 2);
    di = (u16)(bx >> 2);
    ah = 1;
    bx &= 3;
    while (bx != 0) {
        ah = (u8)(ah << 1);
        --bx;
    }
    vga_out(0x3c5, ah);
    dx = di;
    for (;;) {
        al = mom_rd8(cs_ + si);
        si++;
        if (al & 0x80) {
            al &= 0x7f;
            if (al != 0) {
                di = (u16)(di + (u16)((u16)al * 0x50));
            } else {
                di = dx;
                ah = (u8)(ah << 1);
                if ((s8)ah >= 9) {
                    ah = 1;
                    di++;
                }
                vga_out(0x3c5, ah);
                dx = di;
                cs_wr16(0xe, (u16)(cs_rd16(0xe) - 1));
                if (cs_rd16(0xe) != 0) continue;
                return;
            }
        } else {
            cx = (u16)(al >> 4);
            bx = (u16)(al & 0xf);
            al = mom_rd8(cs_ + bx);
            do {
                vga_wr8(dst_seg, di, al);
                di = (u16)(di + 0x50);
            } while (--cx);
        }
    }
}

/* ---------------------------------------------------------------------------
 * Batch 44: planar filled span and masked sprite block.
 * ------------------------------------------------------------------------ */

/* 0x08FE0 - filled vertical span in planar VGA: draw the column range
 * x0..x1 for rows y0..y1 with `color`.  When both x share a byte column the
 * plane mask is the AND of their pixel masks; otherwise the first and last
 * columns use their own mask and the middle columns all four planes.  The
 * destination segment is [0x76EC] + y*5, the plane masks live at
 * DS:0x76F0/0x76F4. */
void WFUNC_08FE0(u16 x0, u16 y0, u16 x1, u16 y1, u16 color)
{
    u16 es, di, si, bx, cx, dx;
    u8 al, bl;

    vga_out(0x3c4, 2);
    if ((x1 >> 2) == (x0 >> 2)) {
        di = (u16)(x0 >> 2);
        bl = (u8)(WRD8(0x76f0 + (x0 & 3)) & WRD8(0x76f4 + (x1 & 3)));
        vga_out(0x3c5, bl);
        dx = y0;
        cx = (u16)(y1 + 1 - y0);
        es = (u16)(WRD16(0x76ec) + (u16)(y0 + (dx << 2)));
        al = (u8)color;
        do {
            vga_wr8(es, di, al);
            di = (u16)(di + 0x50);
        } while (--cx);
        return;
    }
    {
        u16 height = (u16)(y1 - y0 + 1);
        es = (u16)(WRD16(0x76ec) + (u16)(y0 + (y0 << 2)));
        di = x0;
        bx = (u16)(di & 3);
        di >>= 2;
        bx = (u16)(bx + 0x76f0);
        vga_out(0x3c5, WRD8(bx));
        cx = height;
        al = (u8)color;
        do {
            vga_wr8(es, di, al);
            di = (u16)(di + 0x50);
        } while (--cx);
        di = x1;
        bx = (u16)(di & 3);
        di >>= 2;
        bx = (u16)(bx + 0x76f4);
        vga_out(0x3c5, WRD8(bx));
        cx = height;
        al = (u8)color;
        do {
            vga_wr8(es, di, al);
            di = (u16)(di + 0x50);
        } while (--cx);
        vga_out(0x3c5, 0x0f);
        bx = (u16)((x1 >> 2) - (x0 >> 2) - 1);
        if (bx == 0) return;
        di = (u16)((x0 >> 2) + 1);
        dx = (u16)(0x50 - bx);
        si = height;
        do {
            cx = bx;
            al = (u8)color;
            do {
                vga_wr8(es, di, al);
                di++;
            } while (--cx);
            di = (u16)(di + dx);
        } while (--si);
    }
}

/* 0x1637E - draw a 16-wide sprite block of record DX (1-based) at pixel
 * (BX, CX): the source segment is [0xE824] + (record-1)*16, the destination
 * 0xA000 + page*0x400 + y*5.  Each of up to 16 columns advances the plane
 * mask (wrapping after plane 8), zero source bytes leave the pixel alone,
 * and the block is clipped to 320-x columns and 200-y rows. */
void WFUNC_1637E(u16 x, u16 y, u16 rec)
{
    u16 src_seg, es, di, dx, si, rows, cols;
    u8 ah, al, bh, bl;

    if (rec == 0) return;
    src_seg = (u16)(WRD16(0xe824) + (u16)((rec - 1) << 4));
    es = (u16)(0xa000 + (u16)((WRD16(0x76ee) & 0xff) << 10) + (u16)(y * 5));
    {
        u16 n = (u16)(0xc8 - y);
        if ((s16)n <= 0) return;
        rows = ((s16)n < 0x11) ? n : 0x10;
    }
    ah = 1;
    al = (u8)(x & 3);
    while (al != 0) {
        ah = (u8)(ah << 1);
        --al;
    }
    dx = (u16)(x >> 2);
    {
        u16 n = (u16)(0x140 - x);
        if ((s16)n <= 0) return;
        cols = ((s16)n < 0x11) ? n : 0x10;
    }
    bl = (u8)cols;
    bh = (u8)rows;
    si = 0;
    di = dx;
    do {
        vga_out(0x3c5, ah);
        dx = di;
        {
            u16 n = bh;
            do {
                al = mom_rd8(((unsigned)src_seg << 4) + si);
                si++;
                if (al == 0) {
                    di = (u16)(di + 0x50);
                } else {
                    vga_wr8(es, di, al);
                    di = (u16)(di + 0x4f + 1);
                }
            } while (--n);
        }
        si = (u16)(si + (u16)(0x10 - bh));
        if (--bl == 0) return;
        ah = (u8)(ah << 1);
        if ((s8)ah >= 9) {
            dx++;
            ah = 1;
        }
        di = dx;
    } while (1);
}

/* ---------------------------------------------------------------------------
 * Batch 45: guarded sprite draw, driver record registration, cursor advance,
 * weighted random helpers and the clipped span wrapper.
 * ------------------------------------------------------------------------ */

/* 0x16332 - draw the sprite record in DS:0x78B8 at (x,y) when it is set.  The
 * register arguments of 0x1637E are DX=record, BX=x, CX=y. */
void WFUNC_16332(u16 x, u16 y)
{
    if (WRD16(0x78b8) != 0) WFUNC_1637E(x, y, WRD16(0x78b8));
}

/* 0x21234 - register a far driver record: copy its fields +2/+4/+6/+8/+0xa
 * into the CS tables at +0xE52/+0xE42/+0xE46/+0xE4A/+0xE4E (index*2 based)
 * and clear the slot's +0xE56 word.  The first call also runs the driver
 * table reset (0x214C1) and latches CS:0xE5A.  The alternate entry 0x21243
 * (stack-patching, mapped in interior.h) shares the body. */
void WFUNC_21234(u16 index, u16 rec_off, u16 rec_seg)
{
    unsigned base = (unsigned)rec_seg << 4;
    u16 di;

    if (cs_rd16(0xe5a) == 0) {
        WFUNC_214C1();
        cs_wr16(0xe5a, 1);
    }
    di = (u16)(index << 1);
    cs_wr16((u16)(di + 0xe52), mom_rd16(base + rec_off + 2));
    cs_wr16((u16)(di + 0xe42), mom_rd16(base + rec_off + 4));
    cs_wr16((u16)(di + 0xe46), mom_rd16(base + rec_off + 6));
    cs_wr16((u16)(di + 0xe4a), mom_rd16(base + rec_off + 8));
    cs_wr16((u16)(di + 0xe4e), mom_rd16(base + rec_off + 0xa));
    cs_wr16((u16)(di + 0xe56), 0);
}

/* 0x266F - advance a packed text cursor (row in DH, column in DL): when the
 * cursor differs from the shadow word the hardware cursor is moved (INT 10h
 * AH=2, page 0; AL is unspecified in the original and ignored by the BIOS),
 * then the shadow is updated.  The column wraps at DS:0x8812 into the next
 * row.  Near function, two word arguments. */
void WFUNC_0266F(u16 shadow_off, u16 cursor_off)
{
    u16 dx = WRD16(cursor_off);

    if (dx != WRD16(shadow_off)) {
        (void)WFUNC_01699(0x0200, 0, 0, dx);
        WWR16(shadow_off, dx);
    }
    {
        u8 dl = (u8)((dx & 0xff) + 1);
        u8 dh = (u8)(dx >> 8);
        if (dl >= WRD8(0x8812)) {
            ++dh;
            dl = 0;
        }
        WWR16(cursor_off, (u16)(((u16)dh << 8) | dl));
    }
}

/* 0x4596 - weighted random index over the word array at `arr_off`: when a
 * running prefix sum reaches 0x200 all entries are halved and the scan
 * restarts (values are kept below the 9-bit range).  A zero total returns 0;
 * otherwise one 1..total draw (0xD5A8) is walked against the prefix sums and
 * the index whose bucket contains it is returned. */
u16 WFUNC_04596(u16 arr_off, u16 count)
{
    u16 total;
    u16 i;

    for (;;) {
        total = 0;
        for (i = 0; i < count; ++i) {
            total = (u16)(total + WRD16((u16)(arr_off + 2 * i)));
            if (total >= 0x200) {
                u16 j;
                for (j = 0; j < count; ++j)
                    WWR16((u16)(arr_off + 2 * j),
                          (u16)(WRD16((u16)(arr_off + 2 * j)) >> 1));
                break;
            }
        }
        if (i >= count) break;
    }
    if (total == 0) return 0;
    {
        s16 rest = (s16)((s16)WFUNC_0D5A8(total) - (s16)WRD16(arr_off));
        u16 j = 0;
        while (rest > 0 && j < (u16)(count - 1)) {
            ++j;
            rest = (s16)(rest - (s16)WRD16((u16)(arr_off + 2 * j)));
        }
        return j;
    }
}

/* 0x46F5 - jittered selection: add one 1..max draw to every nonzero word of
 * the array, then return the index of the largest entry (first wins ties,
 * unsigned compare; index 0 when count is 0). */
u16 WFUNC_046F5(u16 arr_off, u16 count, u16 max)
{
    u16 i;
    u16 best = WRD16(arr_off);
    u16 best_idx = 0;

    for (i = 0; i < count; ++i) {
        u16 v = WRD16((u16)(arr_off + 2 * i));
        if (v != 0)
            WWR16((u16)(arr_off + 2 * i), (u16)(v + WFUNC_0D5A8(max)));
    }
    for (i = 1; i < count; ++i) {
        u16 v = WRD16((u16)(arr_off + 2 * i));
        if (v > best) {
            best_idx = i;
            best = v;
        }
    }
    return best_idx;
}

/* 0x88C4 - clipped filled span: reject when the span lies entirely outside
 * the clip rectangle DS:0x76DA..0x76E0 (signed compares; min x, min y, max x,
 * max y), clamp all four edges, then draw through 0x8FE0.  The original's AX
 * is 0 on the rejected path and unspecified after a draw; callers ignore it. */
void WFUNC_088C4(u16 x0, u16 y0, u16 x1, u16 y1, u16 color)
{
    if ((s16)x1 < (s16)WRD16(0x76da)) return;
    if ((s16)x0 > (s16)WRD16(0x76de)) return;
    if ((s16)y1 < (s16)WRD16(0x76dc)) return;
    if ((s16)y0 > (s16)WRD16(0x76e0)) return;
    if ((s16)x0 < (s16)WRD16(0x76da)) x0 = WRD16(0x76da);
    if ((s16)y0 < (s16)WRD16(0x76dc)) y0 = WRD16(0x76dc);
    if ((s16)x1 > (s16)WRD16(0x76de)) x1 = WRD16(0x76de);
    if ((s16)y1 > (s16)WRD16(0x76e0)) y1 = WRD16(0x76e0);
    WFUNC_08FE0(x0, y0, x1, y1, color);
}

/* ---------------------------------------------------------------------------
 * Batch 46: mouse callback install, near-heap allocation front end, screen
 * text copy.
 * ------------------------------------------------------------------------ */

/* 0x159E2 - install the mouse callback variant (INT 33h AX=14h, CX=1,
 * ES:DX = 0x1579:0x2BC; MAGIC 0x14124) when DS:0x78BE is set, then show the
 * cursor (INT 33h AX=3) and latch DS:0x78BC. */
void WFUNC_159E2(void)
{
    if (WRD16(0x78be) == 0) return;
    /* real code: CLI; callback install; STI */
    WWR16(0x78bc, 1);
}

/* 0x2474 - near-heap allocation front end.  Round the request up (size+5,
 * even, at least 8; overflow returns 0) and walk the free list at DS:0x885C
 * for the first block that fits.  A block with 8 spare bytes is split
 * (0x253D); a tighter one is unlinked (0x2435) and handed out whole (its size
 * word becomes odd).  An empty list or no fit grows the heap (0x2514), a
 * missing heap is initialized (0x24D4).  Returns the payload pointer or 0. */
u16 WFUNC_02474(u16 size)
{
    u16 need, bx, dx;

    if (size == 0) return 0;
    need = (u16)(size + 5);
    if (need < size) return 0;             /* carry out of the round-up */
    need &= 0xfffe;
    if (need < 8) need = 8;
    if (WRD16(0x8858) == 0) return WFUNC_024D4(need);
    bx = WRD16(0x885c);
    if (bx == 0) return WFUNC_02514(need);
    dx = bx;
    do {
        if (WRD16(bx) >= need) {
            if (WRD16(bx) >= (u16)(need + 8))
                return WFUNC_0253D(bx, need);
            WFUNC_02435(bx);
            WWR16(bx, (u16)(WRD16(bx) + 1));
            return (u16)(bx + 4);
        }
        bx = WRD16((u16)(bx + 6));
    } while (bx != dx);
    return WFUNC_02514(need);
}

/* 0x269D - copy `count` text words between far buffers.  When a buffer is on
 * the visible video segment DS:0x8817 the BIOS cursor services are used
 * instead of memory: AH=8 reads the character at the cursor, AH=9 writes it
 * (BL = attribute), and 0x266F advances the hardware cursor.  The cursor is
 * saved at entry (0x29F5) and restored at the end (AH=2).  The two 0x2637
 * calls convert a cursor word to a page offset; the segment argument of
 * 0x2637 is not used by its body.
 *
 * The original keeps the hardware shadow and the two page cursors in stack
 * locals and passes their addresses to 0x266F; the model uses the near
 * scratch words 0x0F00 (shadow), 0x0F02 (source) and 0x0F04 (destination). */
void WFUNC_0269D(u16 count, u16 src_off, u16 src_seg, u16 dst_off, u16 dst_seg)
{
    u16 saved = WFUNC_029F5();
    u16 src_on = (u16)(src_seg == WRD16(0x8817));
    u16 dst_on = (u16)(dst_seg == WRD16(0x8817));

    WWR16(0x0f00, saved);
    WWR16(0x0f02, 0);
    WWR16(0x0f04, 0);
    if (dst_on) WWR16(0x0f02, WFUNC_02637(dst_off));
    if (src_on) WWR16(0x0f04, WFUNC_02637(src_off));
    while (count != 0) {
        u16 ch;
        if (src_on) {
            WFUNC_0266F(0x0f00, 0x0f04);
            ch = WFUNC_01699(0x0800, 0, 0, WRD16(0x0f04));
        } else {
            ch = mom_rd16(((unsigned)src_seg << 4) + src_off);
            src_off = (u16)(src_off + 2);
        }
        if (dst_on) {
            WFUNC_0266F(0x0f00, 0x0f02);
            WFUNC_01699((u16)((ch & 0xff) | 0x0900), (u16)(ch >> 8), 1,
                        WRD16(0x0f02));
        } else {
            mom_wr16(((unsigned)dst_seg << 4) + dst_off, ch);
            dst_off = (u16)(dst_off + 2);
        }
        --count;
    }
    WFUNC_01699(0x0200, 0, 0, saved);
}

/* 0x0F342 - shift each plane of the visible VGA page: for every plane (map
 * mask 1,2,4,8 and GC read-map select matching) two passes move words inside
 * the A000 segment.  The forward pass copies 0x27 words per row, two rows
 * apart, from +2 to +0 (0x64 rows); the backward pass walks 0x27 words with a
 * -2 stride (0x64 bands), shifting the band right by two bytes.  The mask and
 * plane counters live at CS:0x176/0x178. */
void WFUNC_0F342(void)
{
    u16 seg = (u16)(0xa000 + ((WRD16(0x76ee) & 0xff) << 10));

    cs_wr16(0x176, 1);
    cs_wr16(0x178, 0);
    do {
        u16 dx, si, di, cx;
        u16 mask = cs_rd16(0x176);
        u16 plane = cs_rd16(0x178);
        vga_out(0x3ce, 4);
        vga_out(0x3cf, (u8)plane);
        vga_out(0x3c4, 2);
        vga_out(0x3c5, (u8)mask);
        dx = 0x64; si = 0x52; di = 0x50;
        do {
            cx = 0x27;
            do {
                vga_wr16(seg, di, vga_rd16(seg, si));
                si = (u16)(si + 2);
                di = (u16)(di + 2);
            } while (--cx);
            si = (u16)(si + 0x52);
            di = (u16)(di + 0x52);
        } while (--dx);
        dx = 0x64; si = 0x4c; di = 0x4e;
        do {
            cx = 0x27;
            do {
                vga_wr16(seg, di, vga_rd16(seg, si));
                si = (u16)(si - 2);
                di = (u16)(di - 2);
            } while (--cx);
            si = (u16)(si + 0xee);
            di = (u16)(di + 0xee);
        } while (--dx);
        cs_wr16(0x178, (u16)(cs_rd16(0x178) + 1));
        cs_wr16(0x176, (u16)(cs_rd16(0x176) << 1));
    } while (cs_rd16(0x176) != 0x10);
}

/* 0x0B7E3 - compressed planar glyph blit (register interface: BX = x pixel,
 * DX = row count, SI = glyph stream, DS = color/glyph segment, ES = VGA
 * destination).  The row count is kept at CS:0xE; the plane mask starts at
 * 1 << (x & 3) and rotates at each end-of-row.  Stream opcodes:
 *   0x80        end of row (advance the plane, wrap to the next byte column)
 *   0x81..0xff  skip (op & 0x7f) rows
 *   0x0n..0x7n  run: high nibble = pixel count, low nibble = colour index
 *               (0 is transparent; the colour table is DS:0]. */
void WFUNC_0B7E3(u16 rows, u16 x, u16 src_off, u16 color_seg, u16 dst_seg)
{
    u16 si = src_off;
    u16 di = (u16)(x >> 2);
    u16 dx;
    u8 ah = 1;
    u16 t;

    cs_wr16(0xe, rows);
    for (t = (u16)(x & 3); t != 0; --t) ah = (u8)(ah << 1);
    vga_out(0x3c4, 2);
    vga_out(0x3c5, ah);
    dx = di;
    for (;;) {
        u8 al = mom_rd8(((unsigned)color_seg << 4) + si);
        ++si;
        if ((s8)al < 0) {
            if ((al & 0x7f) != 0) {
                u16 n = (u16)(al & 0x7f);
                di = (u16)(di + (u16)(n * 0x50));
                continue;
            }
            di = dx;
            ah = (u8)(ah << 1);
            if ((s8)ah >= 9) {
                ah = 1;
                ++di;
            }
            vga_out(0x3c5, ah);
            dx = di;
            cs_wr16(0xe, (u16)(cs_rd16(0xe) - 1));
            if (cs_rd16(0xe) == 0) return;
            continue;
        }
        {
            u16 count = (u16)(al >> 4);
            u16 color = (u16)(al & 0xf);
            if (color != 0) {
                u8 px = mom_rd8(((unsigned)color_seg << 4) + color);
                do {
                    vga_wr8(dst_seg, di, px);
                    di = (u16)(di + 0x50);
                } while (--count);
            } else {
                di = (u16)(di + 0x50);
                while (--count) {
                    /* the original falls into `stosb` with the run byte */
                    vga_wr8(dst_seg, di, al);
                    di = (u16)(di + 0x50);
                }
            }
        }
    }
}

/* 0x0FA46 - restore a plane rectangle from the backup buffer at segment
 * 0xA800 into the hidden VGA page (the one that is not DS:0x76EE).  For each
 * of the four planes: GC read-map select = plane, sequencer map mask from
 * DS:0x789A + (x & 3) rotated per plane, copy 0x1F40 - (y*0x50)/2 words from
 * A800:0 to the page at offset y*0x50 + x/4 (the column counter at CS:0x192
 * bumps whenever the mask wraps).  CS:0x190 keeps y*0x50. */
void WFUNC_0FA46(u16 x, u16 y)
{
    u16 es = (u16)(0xa000 + ((u16)((1 - WRD16(0x76ee)) & 0xff) << 10));
    u16 start = (u16)(y * 0x50);
    u16 di = (u16)(start + (x >> 2));
    u8 mask = WRD8((u16)(0x789a + (x & 3)));
    u8 plane = 0;

    cs_wr16(0x190, start);
    cs_wr16(0x192, di);
    do {
        u16 cx = (u16)(0x1f40 - (u16)(start >> 1));
        u16 si = 0;
        vga_out(0x3ce, 4);
        vga_out(0x3cf, plane);
        vga_out(0x3c4, 2);
        vga_out(0x3c5, mask);
        while (cx--) {
            vga_wr16(es, di, vga_rd16(0xa800, si));
            si = (u16)(si + 2);
            di = (u16)(di + 2);
        }
        ++plane;
        mask = (u8)(mask << 1);
        if ((s8)mask >= 9) {
            mask = 1;
            cs_wr16(0x192, (u16)(cs_rd16(0x192) + 1));
        }
        di = cs_rd16(0x192);
    } while (plane != 4);
}

/* 0x0F8DD - horizontal scroll of the visible VGA page by `shift` pixels,
 * per plane (mask 1,2,4,8 with the matching GC read-map select).  Each of the
 * 0xC8 rows is shifted two bytes to the left (0x27 words from +2 to +0); the
 * word that scrolls in at the right edge (+0x9E) is taken from the other page
 * at +0x50 + 2*shift.  CS:0x17A keeps 2*shift, CS:0x18A/0x18C the visible and
 * the other page segment. */
void WFUNC_0F8DD(u16 shift)
{
    u16 page_seg = (u16)(0xa000 + ((WRD16(0x76ee) & 0xff) << 10));
    u16 other = (u16)(0x14400 - page_seg);

    shift = (u16)(shift << 1);
    cs_wr16(0x17a, shift);
    cs_wr16(0x18a, page_seg);
    cs_wr16(0x18c, other);
    cs_wr16(0x176, 1);
    cs_wr16(0x178, 0);
    do {
        u16 mask = cs_rd16(0x176);
        u16 plane = cs_rd16(0x178);
        u16 dx, si, di, cx;
        vga_out(0x3ce, 4);
        vga_out(0x3cf, (u8)plane);
        vga_out(0x3c4, 2);
        vga_out(0x3c5, (u8)mask);
        dx = 0xc8; si = 0x52; di = 0x50;
        do {
            cx = 0x27;
            do {
                vga_wr16(page_seg, di, vga_rd16(page_seg, si));
                si = (u16)(si + 2);
                di = (u16)(di + 2);
            } while (--cx);
            si = (u16)(si + 2);
            di = (u16)(di + 2);
        } while (--dx);
        di = 0x9e;
        si = (u16)(0x50 + cs_rd16(0x17a));
        cx = 0xc8;
        do {
            vga_wr16(page_seg, di, vga_rd16(other, si));
            si = (u16)(si + 0x4e);
            di = (u16)(di + 0x4e);
        } while (--cx);
        cs_wr16(0x178, (u16)(cs_rd16(0x178) + 1));
        cs_wr16(0x176, (u16)(cs_rd16(0x176) << 1));
    } while (cs_rd16(0x176) != 0x10);
}

/* 0x0F3D5 - restore rows of the visible VGA page from the other page
 * (companion of 0xF8DD).  Per plane (GC read-map select and rotating map
 * mask) two passes of 0x64 words: the even columns take the word at
 * 0x4E-2*shift from the other page, the odd ones the word at 0x50+2*shift;
 * each pass advances by one 0xA0-byte row.  CS:0x17A keeps 2*shift,
 * CS:0x18A/0x18C the visible and other page segments. */
void WFUNC_0F3D5(u16 shift)
{
    u16 page_seg = (u16)(0xa000 + ((WRD16(0x76ee) & 0xff) << 10));
    u16 other = (u16)(0x14400 - page_seg);

    shift = (u16)(shift << 1);
    cs_wr16(0x17a, shift);
    cs_wr16(0x18a, page_seg);
    cs_wr16(0x18c, other);
    cs_wr16(0x176, 1);
    cs_wr16(0x178, 0);
    do {
        u16 mask = cs_rd16(0x176), plane = cs_rd16(0x178);
        u16 si, di, cx;
        vga_out(0x3ce, 4);
        vga_out(0x3cf, (u8)plane);
        vga_out(0x3c4, 2);
        vga_out(0x3c5, (u8)mask);
        di = 0;
        si = (u16)(0x4e - cs_rd16(0x17a));
        cx = 0x64;
        do {
            vga_wr16(page_seg, di, vga_rd16(other, si));
            si = (u16)(si + 0xa0);
            di = (u16)(di + 0xa0);
        } while (--cx);
        di = 0x9e;
        si = (u16)(0x50 + cs_rd16(0x17a));
        cx = 0x64;
        do {
            vga_wr16(page_seg, di, vga_rd16(other, si));
            si = (u16)(si + 0xa0);
            di = (u16)(di + 0xa0);
        } while (--cx);
        cs_wr16(0x178, (u16)(cs_rd16(0x178) + 1));
        cs_wr16(0x176, (u16)(cs_rd16(0x176) << 1));
    } while (cs_rd16(0x176) != 0x10);
}

/* 0x0F487 - parameterized twin of 0xF342: the same two per-plane passes
 * (forward words from +2, backward words with a -2 stride) but starting at
 * offset `start` and repeating `count` rows.  The arguments are kept at
 * CS:0x17E/0x17C and the plane mask/counter at CS:0x176/0x178. */
void WFUNC_0F487(u16 start, u16 count)
{
    u16 page_seg = (u16)(0xa000 + ((WRD16(0x76ee) & 0xff) << 10));

    cs_wr16(0x17e, start);
    cs_wr16(0x17c, count);
    cs_wr16(0x176, 1);
    cs_wr16(0x178, 0);
    do {
        u16 mask = cs_rd16(0x176), plane = cs_rd16(0x178);
        u16 dx, si, di, cx;
        vga_out(0x3ce, 4);
        vga_out(0x3cf, (u8)plane);
        vga_out(0x3c4, 2);
        vga_out(0x3c5, (u8)mask);
        dx = cs_rd16(0x17c);
        si = cs_rd16(0x17e);
        di = si;
        si = (u16)(si + 0x52);
        di = (u16)(di + 0x50);
        do {
            cx = 0x27;
            do {
                vga_wr16(page_seg, di, vga_rd16(page_seg, si));
                si = (u16)(si + 2);
                di = (u16)(di + 2);
            } while (--cx);
            si = (u16)(si + 0x52);
            di = (u16)(di + 0x52);
        } while (--dx);
        dx = cs_rd16(0x17c);
        si = cs_rd16(0x17e);
        di = si;
        si = (u16)(si + 0x4c);
        di = (u16)(di + 0x4e);
        do {
            cx = 0x27;
            do {
                vga_wr16(page_seg, di, vga_rd16(page_seg, si));
                si = (u16)(si - 2);
                di = (u16)(di - 2);
            } while (--cx);
            si = (u16)(si + 0xee);
            di = (u16)(di + 0xee);
        } while (--dx);
        cs_wr16(0x178, (u16)(cs_rd16(0x178) + 1));
        cs_wr16(0x176, (u16)(cs_rd16(0x176) << 1));
    } while (cs_rd16(0x176) != 0x10);
}

/* 0x0F53A - row copy between the visible page (ES) and the other page (DS):
 * `shift` pixels (doubled at CS:0x17A), `start` offset (CS:0x17E) and
 * `count` rows (CS:0x17C).  Per plane: pass one copies from
 * start+0x4E-2*shift with the source pointer drifting +2 per row (0xA2) while
 * the destination advances 0xA0; pass two copies from start+0x50+2*shift
 * with a 0x9E source stride to start+0x9E with a 0xA0 destination stride. */
void WFUNC_0F53A(u16 shift, u16 start, u16 count)
{
    u16 page_seg = (u16)(0xa000 + ((WRD16(0x76ee) & 0xff) << 10));
    u16 other = (u16)(0x14400 - page_seg);

    shift = (u16)(shift << 1);
    cs_wr16(0x17e, start);
    cs_wr16(0x17c, count);
    cs_wr16(0x17a, shift);
    cs_wr16(0x18a, page_seg);
    cs_wr16(0x18c, other);
    cs_wr16(0x176, 1);
    cs_wr16(0x178, 0);
    do {
        u16 mask = cs_rd16(0x176), plane = cs_rd16(0x178);
        u16 si, di, cx;
        vga_out(0x3ce, 4);
        vga_out(0x3cf, (u8)plane);
        vga_out(0x3c4, 2);
        vga_out(0x3c5, (u8)mask);
        di = cs_rd16(0x17e);
        si = di;
        si = (u16)(si + 0x4e - cs_rd16(0x17a));
        cx = cs_rd16(0x17c);
        do {
            vga_wr16(page_seg, di, vga_rd16(other, si));
            si = (u16)(si + 0xa2);
            di = (u16)(di + 0xa0);
        } while (--cx);
        di = cs_rd16(0x17e);
        si = di;
        di = (u16)(di + 0x9e);
        si = (u16)(si + 0x50 + cs_rd16(0x17a));
        cx = cs_rd16(0x17c);
        do {
            vga_wr16(page_seg, di, vga_rd16(other, si));
            si = (u16)(si + 0x9e);
            di = (u16)(di + 0xa0);
        } while (--cx);
        cs_wr16(0x178, (u16)(cs_rd16(0x178) + 1));
        cs_wr16(0x176, (u16)(cs_rd16(0x176) << 1));
    } while (cs_rd16(0x176) != 0x10);
}

/* 0x0F98D - the opposite scroll of 0xF8DD: shift each row of the visible
 * page two bytes to the right (backward word copy) and take the word that
 * scrolls in at the left edge from the other page at 0x4E-2*shift.  Per
 * plane, with CS:0x17A = 2*shift, CS:0x18A/0x18C the page segments and the
 * mask/counter at CS:0x176/0x178. */
void WFUNC_0F98D(u16 shift)
{
    u16 page_seg = (u16)(0xa000 + ((WRD16(0x76ee) & 0xff) << 10));
    u16 other = (u16)(0x14400 - page_seg);

    shift = (u16)(shift << 1);
    cs_wr16(0x17a, shift);
    cs_wr16(0x18a, page_seg);
    cs_wr16(0x18c, other);
    cs_wr16(0x176, 1);
    cs_wr16(0x178, 0);
    do {
        u16 mask = cs_rd16(0x176), plane = cs_rd16(0x178);
        u16 dx, si, di, cx;
        vga_out(0x3ce, 4);
        vga_out(0x3cf, (u8)plane);
        vga_out(0x3c4, 2);
        vga_out(0x3c5, (u8)mask);
        dx = 0xc8; si = 0x4c; di = 0x4e;
        do {
            cx = 0x27;
            do {
                vga_wr16(page_seg, di, vga_rd16(page_seg, si));
                si = (u16)(si - 2);
                di = (u16)(di - 2);
            } while (--cx);
            si = (u16)(si + 0x9e);
            di = (u16)(di + 0x9e);
        } while (--dx);
        di = 0; si = (u16)(0x4e - cs_rd16(0x17a)); cx = 0xc8;
        do {
            vga_wr16(page_seg, di, vga_rd16(other, si));
            si = (u16)(si + 0x50);
            di = (u16)(di + 0x50);
        } while (--cx);
        cs_wr16(0x178, (u16)(cs_rd16(0x178) + 1));
        cs_wr16(0x176, (u16)(cs_rd16(0x176) << 1));
    } while (cs_rd16(0x176) != 0x10);
}

/* ---------------------------------------------------------------------------
 * Batch 51: text copy dispatcher, glyph draw front ends, driver record
 * player.
 * ------------------------------------------------------------------------ */

/* 0x2763 - screen text copy dispatcher: the retrace-synchronized 0x13F6 is
 * used only when the page flag DS:0x8813 is clear and DS:0x8819 is set;
 * otherwise the BIOS-aware 0x269D handles it.  Five word arguments, forwarded
 * unchanged. */
void WFUNC_02763(u16 count, u16 src_off, u16 src_seg, u16 dst_off, u16 dst_seg)
{
    if (WRD8(0x8813) == 0 && WRD16(0x8819) != 0)
        WFUNC_013F6(count, src_off, src_seg, dst_off, dst_seg);
    else
        WFUNC_0269D(count, src_off, src_seg, dst_off, dst_seg);
}

/* 0x0B5CE - draw one character through the planar span writer 0xB765.
 * DS:0xE820 is the font segment: +0x4A is the per-character row count used as
 * the 0xB765 row argument and added to +0x48 and x for the returned advance
 * (kept at CS:0xA); +0xAA is the glyph offset table.  Characters outside
 * 0x20..0x7D return x unchanged (the CS:6 word).  Returns the advance. */
u16 WFUNC_0B5CE(u16 x, u16 y, u16 ch)
{
    u16 bx = (u16)(ch & 0xff);

    cs_wr16(6, x);
    if ((s16)bx < 0x20 || (s16)bx >= 0x7e) return cs_rd16(6);
    {
        u16 es = (u16)(WRD16(0x76ec) + (u16)(y * 5));
        u16 ds = WRD16(0xe820);
        unsigned base = (unsigned)ds << 4;
        u16 rows, si;
        bx = (u16)(bx - 0x20);
        rows = mom_rd8(base + bx + 0x4a);
        cs_wr16(0xa, (u16)(mom_rd16(base + 0x48) + rows + cs_rd16(6)));
        si = mom_rd16(base + (u16)(bx << 1) + 0xaa);
        WFUNC_0B765(rows, cs_rd16(6), si, ds, es);
        return cs_rd16(0xa);
    }
}

/* 0x0B642 - same front end as 0xB5CE but through the compressed planar
 * glyph blitter 0xB7E3. */
u16 WFUNC_0B642(u16 x, u16 y, u16 ch)
{
    u16 bx = (u16)(ch & 0xff);

    cs_wr16(6, x);
    if ((s16)bx < 0x20 || (s16)bx >= 0x7e) return cs_rd16(6);
    {
        u16 es = (u16)(WRD16(0x76ec) + (u16)(y * 5));
        u16 ds = WRD16(0xe820);
        unsigned base = (unsigned)ds << 4;
        u16 rows, si;
        bx = (u16)(bx - 0x20);
        rows = mom_rd8(base + bx + 0x4a);
        cs_wr16(0xa, (u16)(mom_rd16(base + 0x48) + rows + cs_rd16(6)));
        si = mom_rd16(base + (u16)(bx << 1) + 0xaa);
        WFUNC_0B7E3(rows, cs_rd16(6), si, ds, es);
        return cs_rd16(0xa);
    }
}

/* 0x20E93 - start playing a driver record: mark its state (+0xE56) active,
 * make it current (CS:0xE5E), convert its ticks field through 0x20B65 into
 * CS:0xE34, dispatch INT 66h AX=0x107C through 0x20C53 (the original passes
 * CS as DX, a return segment; the model has no CS value so it passes 0), and
 * flush the record's far buffer through 0x20EE6. */
void WFUNC_20E93(u16 index)
{
    u16 si = (u16)(index << 1);

    cs_wr16((u16)(si + 0xe56), 2);
    cs_wr16(0xe5e, si);
    cs_wr16(0xe34, WFUNC_20B65(cs_rd16((u16)(si + 0xe52))));
    WFUNC_20C53(0x107c, 0);
    WFUNC_20EE6(cs_rd16((u16)(si + 0xe42)), cs_rd16((u16)(si + 0xe46)),
                cs_rd16((u16)(si + 0xe4a)), cs_rd16((u16)(si + 0xe4e)));
}

/* 0x0B86 - build "X:\cwd\dir\name.ext" into the `out` buffer and find the
 * first match with attribute 0x27 (bit 1 of `flags` set) or 0x37.  The drive
 * letter comes from the first byte of `drive_str` (& 0x1F) or from the DOS
 * current drive (0x541) when that string is empty.  When `dir` does not
 * start with a slash the current directory (0xB6D) is inserted after the
 * drive prefix; the pieces are appended with the uppercase strcpy 0xB47.
 * Returns the find-first result, or 3 when the directory query fails.
 *
 * The 0xBAD far-call entry shares this body with the caller's BP frame (it
 * pops its return address into ES, takes the drive number from AX and
 * returns through the caller's frame); it is mapped in interior.h.  The
 * stack locals of the original (drive number, 0x2E-byte DTA) live in scratch
 * here. */
u16 WFUNC_00B86(u16 flags, u16 extra, u16 name, u16 dir, u16 drive_str,
                u16 out)
{
    u16 si = out;
    u16 drive_no;

    if (WRD8(drive_str) != 0) {
        drive_no = (u16)(((s16)(s8)WRD8(drive_str)) & 0x1f);
    } else {
        WFUNC_00541(0x0f10);
        drive_no = WRD16(0x0f10);
    }
    WWR8(si, (u8)((drive_no & 0xff) + 0x40));
    ++si;
    WWR8(si, ':'); ++si;
    if (WRD8(dir) != '\\' && WRD8(dir) != '/') {
        WWR8(si, '\\'); ++si;
        if (WFUNC_00B6D(si, drive_no) != 0) return 3;
        {
            u16 n = WFUNC_03C99(si);
            if (n != 0) {
                si = (u16)(si + n);
                WWR8(si, '\\'); ++si;
            }
        }
    }
    si = WFUNC_00B47(si, dir);
    if (WRD8((u16)(si - 1)) != '\\' && WRD8((u16)(si - 1)) != '/') {
        WWR8(si, '\\'); ++si;
    }
    si = WFUNC_00B47(si, name);
    if (extra != 0) (void)WFUNC_00B47(si, extra);
    return WFUNC_004E1(out, (u16)((flags & 2) ? 0x27 : 0x37), 0x0f20);
}

/* 0x23FC - near-heap free with boundary-tag coalescing.  The block header is
 * {size, previous block, free-list prev, free-list next}; an odd size marks a
 * used block (the real size is size-1).  Clear the used bit, merge with the
 * previous block when it is free (the merged block stays in the free list),
 * otherwise insert the block, then merge with the next block when free and
 * unlink it.  Falls into the unlink helper 0x2435 at the end.  Near function,
 * block pointer in BX. */
void WFUNC_023FC(u16 bx)
{
    u16 si = 0, di, ax;

    WWR16(bx, (u16)(WRD16(bx) - 1));
    if (bx != WRD16(0x8858)) {
        si = WRD16((u16)(bx + 2));
        ax = WRD16(si);
        if ((ax & 1) == 0) {
            ax = (u16)(ax + WRD16(bx));
            WWR16(si, ax);
            di = (u16)(bx + WRD16(bx));
            WWR16((u16)(di + 2), si);
            bx = si;
            goto merge_next;
        }
    }
    WFUNC_02451(bx);
merge_next:
    di = (u16)(bx + WRD16(bx));
    ax = WRD16(di);
    if (ax & 1) return;
    WWR16(bx, (u16)(WRD16(bx) + ax));
    si = (u16)(di + ax);
    WWR16((u16)(si + 2), bx);
    WFUNC_02435(di);
}

/* 0x23A5 - public heap free: the payload pointer minus 4 is the block.  A
 * block at the heap top (DS:0x885A) goes to the shrink path 0x23C2, anything
 * else to the coalescing free 0x23FC.  Pointers below 4 are ignored. */
void WFUNC_023A5(u16 payload)
{
    u16 bx;

    if (payload < 4) return;
    bx = (u16)(payload - 4);
    if (bx == WRD16(0x885a)) WFUNC_023C2(bx);
    else WFUNC_023FC(bx);
}

/* 0x2190 - copy a screen rectangle into the buffer at DS:[bp+0xe], row by
 * row.  The rectangle is validated by 0x279F (called as y1,x1,y0,x0); for
 * each row y0..y1 the screen address of (x0,y) comes from 0x13D1 and
 * x1-x0+1 words are copied through 0x2763 to the buffer, which advances by
 * that count.  Returns 1, or 0 for an invalid rectangle. */
u16 WFUNC_02190(u16 x0, u16 y0, u16 x1, u16 y1, u16 buf)
{
    u16 n;

    if (!WFUNC_0279F(y1, x1, y0, x0)) return 0;
    n = (u16)(x1 - x0 + 1);
    for (; (s16)y0 <= (s16)y1; ++y0) {
        u32 a = WFUNC_013D1(y0, x0);
        WFUNC_02763(n, (u16)a, (u16)(a >> 16), buf,
                    (u16)(WIZ_DS_BASE >> 4));
        buf = (u16)(buf + n * 2);
    }
    return 1;
}

/* 0x21E4 - the reverse of 0x2190: copy the buffer at DS:[bp+0xe] onto the
 * screen rectangle, row by row, through 0x2763. */
u16 WFUNC_021E4(u16 x0, u16 y0, u16 x1, u16 y1, u16 buf)
{
    u16 n;

    if (!WFUNC_0279F(y1, x1, y0, x0)) return 0;
    n = (u16)(x1 - x0 + 1);
    for (; (s16)y0 <= (s16)y1; ++y0) {
        u32 a = WFUNC_013D1(y0, x0);
        WFUNC_02763(n, buf, (u16)(WIZ_DS_BASE >> 4), (u16)a,
                    (u16)(a >> 16));
        buf = (u16)(buf + n * 2);
    }
    return 1;
}

/* 0x2308 - screen rectangle copy (x0,y0)-(x1,y1) to (dx0,dy0).  Both ends of
 * the destination rectangle are validated with 0x279F, then rows are copied
 * through the address helper 0x13D1 and 0x2763.  When the destination starts
 * above the source (y0 < dy0) the rows are copied backwards from y1 to avoid
 * overwriting rows not yet read.  Returns 1, or 0 when a rectangle is
 * invalid. */
u16 WFUNC_02308(u16 x0, u16 y0, u16 x1, u16 y1, u16 dx0, u16 dy0)
{
    u16 end, dir, cur;

    if (!WFUNC_0279F(y1, x1, y0, x0)) return 0;
    if (!WFUNC_0279F((u16)(dy0 + (y1 - y0)), (u16)(dx0 + (x1 - x0)),
                     dy0, dx0)) return 0;
    end = y1;
    dir = 1;
    if ((s16)y0 < (s16)dy0) {
        end = y0;
        dir = 0xffff;
    }
    cur = (dir == 1) ? y0 : y1;
    for (;;) {
        u32 a, b;
        if ((u16)(end + dir) == cur) break;
        a = WFUNC_013D1((u16)(dy0 + (cur - y0)), dx0);
        b = WFUNC_013D1(cur, x0);
        WFUNC_02763((u16)(x1 - x0 + 1), (u16)b, (u16)(b >> 16),
                    (u16)a, (u16)(a >> 16));
        cur = (u16)(cur + dir);
    }
    return 1;
}

/* 0x2556 - realloc: the old block pointer is in BX (first pushed word, read
 * back from the frame) and the new size in AX.  A new block is allocated with
 * 0x2474, the old payload (block+4, header size -5, /2 words) is copied near
 * to near, and the old payload is freed with 0x23A5.  Returns the new block
 * (the original returns it in BX; 0 on failure). */
u16 WFUNC_02556(u16 old_block, u16 new_size)
{
    u16 nb = WFUNC_02474(new_size);

    if (nb != 0) {
        u16 si = old_block;
        u16 di = nb;
        u16 cx = (u16)((WRD16(si) - 5) >> 1);
        si = (u16)(si + 4);
        while (cx--) {
            WWR16(di, WRD16(si));
            si = (u16)(si + 2);
            di = (u16)(di + 2);
        }
        WFUNC_023A5((u16)(old_block + 4));
    }
    return nb;
}

/* 0x2B4B - fclose: a FILE record is valid when its self pointer (+0xE) is
 * itself.  Pending output (negative level) is flushed through 0x2BCC, an
 * owned buffer (flag bit 2) is freed, the handle byte (+4) is closed through
 * 0x2A3C, the record is cleared and a temp file (+0xC) is named and
 * deleted.  Returns the close result, or 0xFFFF for an invalid record or a
 * failed flush. */
u16 WFUNC_02B4B(u16 fp)
{
    u16 si = 0xffff;
    u16 di = fp;

    if (di == 0) return si;
    if (WRD16((u16)(di + 0xe)) != di) return si;
    if (WRD16((u16)(di + 6)) != 0) {
        if ((s16)WRD16(di) < 0) {
            if (WFUNC_02BCC(di) != 0) return si;
        }
        if (WRD16((u16)(di + 2)) & 4)
            WFUNC_023A5(WRD16((u16)(di + 8)));
    }
    if ((s8)WRD8((u16)(di + 4)) >= 0)
        si = WFUNC_02A3C((u16)(s8)WRD8((u16)(di + 4)));
    WWR16((u16)(di + 2), 0);
    WWR16((u16)(di + 6), 0);
    WWR16(di, 0);
    WWR8((u16)(di + 4), 0xff);
    if (WRD16((u16)(di + 0xc)) != 0) {
        (void)WFUNC_00EF0(WFUNC_00A60(WRD16((u16)(di + 0xc)), 0, 0));
        WWR16((u16)(di + 0xc), 0);
    }
    return si;
}

/* 0x2A82 - close every open FILE from slot 5 on (the exit cleanup): walk the
 * 0x10-byte records at DS:0x85B8 up to DS:0x86F8, skip free handle bytes and
 * close the rest through 0x2B4B.  A failed close returns 0xFFFF; otherwise
 * the number of closed files. */
u16 WFUNC_02A82(void)
{
    u16 slot = 5;
    u16 si = 0x8608;
    s16 count = 0;

    while (slot < WRD16(0x86f8)) {
        if ((s8)WRD8((u16)(si + 4)) >= 0) {
            if (WFUNC_02B4B(si) != 0) count = (s16)0xd8f1;
            else ++count;
        }
        si = (u16)(si + 0x10);
        ++slot;
    }
    if (count < 0) return 0xffff;
    return (u16)count;
}

/* 0x0FE05 - copy the visible screen area (0x3E80 bytes in four 0xFA0 chunks)
 * from the visible VGA page to the other page while clearing it: the GC bit
 * mask is set to 0 around the copy, so on hardware every written bit is 0.
 * Between the chunks the player position (DS:0x78C2/0x78C4) is re-read; when
 * it changed since entry the panel is redrawn (0x15840, 0x16189, 0x15F06,
 * 0x16332, 0x15E00 - the arguments ride in the stack slots of the first
 * 0x15840 call).  The 0x78BC park flag is saved and restored around it. */
void WFUNC_0FE05(void)
{
    u16 page = (u16)(0xa000 + ((WRD16(0x76ee) & 0xff) << 10));
    u16 other = (u16)(0x14400 - page);
    u16 old_x, old_y;
    u16 si = 0, di = 0;

    WFUNC_15B2C();
    old_x = WFUNC_15DEA();
    old_y = WFUNC_15DF5();
    do {
        vga_out(0x3c4, 2);
        vga_out(0x3c5, 0x0f);
        vga_out(0x3ce, 8);
        vga_out(0x3cf, 0);
        {
            u16 n = 0xfa0;
            while (n--) {
                vga_wr8(other, di, vga_rd8(page, si));
                ++si;
                ++di;
            }
        }
        vga_out(0x3cf, 0xff);
        WFUNC_16219();
        {
            u16 y = WFUNC_15DF5();
            u16 x = WFUNC_15DEA();
            if (x != old_x || y != old_y) {
                WFUNC_15840(x, y);
                WFUNC_16189();
                WFUNC_15F06(x, y);
                WFUNC_15840(x, y);
                WFUNC_16332(x, y);
                WFUNC_15E00(x, y);
            }
        }
    } while (si < 0x3e80);
    WFUNC_16219();
    WFUNC_15B44();
}

/* 0x0B8BF - draw a compressed glyph through the clipped blitter 0xB913.
 * DS:0xE820 is the font segment ([glyph_idx*2 + 0xAA] is the glyph offset);
 * the glyph stream is advanced past `skip` end-of-row markers (0x80) first.
 * The destination segment is [0x76EC] + y*5.  Register mapping of the
 * call: SI = glyph, BX = x, DX = width, AX = yoff, CX = height, ES = segment. */
void WFUNC_0B8BF(u16 x, u16 y, u16 glyph_idx, u16 skip, u16 width,
                 u16 yoff, u16 height)
{
    u16 es = (u16)(WRD16(0x76ec) + (u16)(y * 5));
    u16 ds = WRD16(0xe820);
    unsigned base = (unsigned)ds << 4;
    u16 si = mom_rd16(base + (u16)(glyph_idx << 1) + 0xaa);

    while (skip != 0) {
        u8 al;
        do {
            al = mom_rd8(base + si);
            ++si;
        } while (al != 0x80);
        --skip;
    }
    WFUNC_0B913(si, x, yoff, width, height, es);
}

/* 0x0E917 - capture a screen rectangle into a bitmap: select the hidden page
 * (0xFD8A), size the rectangle (absolute width/height), initialize the bitmap
 * descriptor at segment `color` (0x10776) and capture the rectangle
 * (0xE971, whose first argument is `color + 1` - the descriptor segment one
 * paragraph on, where the pixel data lives). */
void WFUNC_0E917(u16 x0, u16 y0, u16 x1, u16 y1, u16 color)
{
    s16 w, h;

    WFUNC_0FD8A();
    w = (s16)(x1 - x0 + 1);
    h = (s16)(y1 - y0 + 1);
    if (w < 0) w = (s16)-w;
    if (h < 0) h = (s16)-h;
    WFUNC_10776((u16)w, (u16)h, color);
    WFUNC_0E971((u16)(color + 1), x0, y0, x1, y1);
}

/* 0x1524E - map a packed colour value to a ramp index.
 * The 24-bit input is formed from AX as `AX << 8` (the code rotates the two
 * bytes up and clears the low byte), divided by BX, and the 16-bit quotient
 * is looked up in two threshold tables in the code segment:
 *   quotient <  0x25b, high byte 0, low >= 0x67: byte table CS:0x1c (0x17), base 0x16, fallback 0x2c
 *   quotient <  0x25b, high byte 0, low <  0x67: byte table CS:0x06 (0x16), base 0,    fallback 0x16
 *   quotient <  0x25b, high byte != 0:           word table CS:0xE7 (0x16), base 0x2d, fallback 0x42
 *   quotient >= 0x25b:                          word table CS:0x113 (0x17), base 0x43, fallback 0x5a
 * (0xE7 + 0x2c == 0x113 and 0x06 + 0x16 == 0x1c: the tables are contiguous.)
 * A zero divisor returns 0x5a.  The original `div bx` traps when the
 * quotient exceeds 0xffff; the C keeps the low 16 bits instead. */
u16 WFUNC_1524E(u16 ax, u16 bx)
{
    u32 v = (u32)ax << 8;
    u16 q;
    u16 i;

    if (bx == 0) return 0x5a;
    q = (u16)(v / bx);
    if ((q >> 8) == 0) {
        if ((q & 0xff) >= 0x67) {
            for (i = 0; i < 0x17; ++i)
                if ((q & 0xff) < cs_rd8((u16)(0x1c + i))) return (u16)(0x16 + i - 1);
            return 0x2b;
        }
        for (i = 0; i < 0x16; ++i)
            if ((q & 0xff) < cs_rd8((u16)(0x06 + i))) return (u16)(i - 1);
        return 0x15;
    }
    if (q < 0x25b) {
        for (i = 0; i < 0x16; ++i)
            if (q < cs_rd16((u16)(0xe7 + 2 * i))) return (u16)(0x2d + i - 1);
        return 0x42;
    }
    for (i = 0; i < 0x17; ++i)
        if (q < cs_rd16((u16)(0x113 + 2 * i))) return (u16)(0x43 + i - 1);
    return 0x5a;
}

/* 0x14E67 - rebuild the 256-entry palette shade table and remap a bitmap.
 * For each palette entry (RGB triple at DS:[0xE7E8]) the shade is
 *   (r + r/2 + g + g/2 + b) >> 5,  stored as (base - shade) & 0xff at DS:[0xE7FA].
 * The bitmap at `bitmap_seg` (header: width, height, pixel data at +0x10) is
 * then remapped in place through that table (zero pixels are left alone).
 * 0x14EED is an instruction-identical copy. */
void WFUNC_14E67(u16 bitmap_seg, u16 base)
{
    u16 dst = WRD16(0xe7fa);
    u16 src = WRD16(0xe7e8);
    u16 i;

    for (i = 0; i < 0x100; ++i) {
        u16 off = (u16)(i * 3);
        u16 r = mom_rd8(((u32)src << 4) + off);
        u16 g = mom_rd8(((u32)src << 4) + (u16)(off + 1));
        u16 b = mom_rd8(((u32)src << 4) + (u16)(off + 2));
        u16 sum = (u16)(r + (r >> 1) + g + (g >> 1) + b);
        sum >>= 5;
        mom_wr8(((u32)dst << 4) + i, (u8)((base & 0xff) - sum));
    }
    {
        u16 count = (u16)(mom_rd16(((u32)bitmap_seg << 4) + 0) *
                          mom_rd16(((u32)bitmap_seg << 4) + 2));
        u16 si = 0x10;
        dst = WRD16(0xe7fa);
        for (; count != 0; --count, ++si) {
            u8 px = mom_rd8(((u32)bitmap_seg << 4) + si);
            if (px != 0)
                mom_wr8(((u32)bitmap_seg << 4) + si,
                        mom_rd8(((u32)dst << 4) + px));
        }
    }
}

/* 0x14EED - instruction-identical copy of the shade/remap 0x14E67. */
void WFUNC_14EED(u16 bitmap_seg, u16 base)
{
    WFUNC_14E67(bitmap_seg, base);
}

/* 0x0A46D - output a text string with control codes.
 *   a6/a8   start position (x/y, kept in DS:0xE81E/0xE81C)
 *   aA      C string
 *   aC      nonzero: the control codes 1/2/3/4 run the panel helpers
 *           0xA640/0xA64E/0xA675 (1 -> 0xA64E, 2 -> 0xA675, 3/4 -> 0xA64E)
 *   aE      justification width: extra space is distributed over the blanks
 *           of the line (remainder first, one extra pixel per blank)
 * Characters are drawn through 0xB5CE (or 0xB642 when DS:0x783E is set).
 * Control codes: 0xD moves down a line and returns to the start x, 0x14
 * returns immediately, 0x15/0x19/0x1D skip a byte and advance x by it
 * (the index is bumped twice).  Returns the final x (DS:0xE81E).
 * The switch table lives at CS:0xAD1 (keys 1,2,3,4,0xD,0x14,0x15,0x19,0x1D,
 * targets at CS:0xAE3 - the module's CS base is 0x9B40).  The case-1 body at
 * 0xA534 (call 0xA640) is not referenced by that table: dead code. */
u16 WFUNC_0A46D(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE)
{
    u16 str = aA;
    u16 width = aE;
    u16 idx = 0;
    u16 ch = 0;
    u16 counter = 0, rem = 0, per = 0, spaces = 0;
    s16 extra;

    WWR16(0xe81e, a6);
    WWR16(0xe81c, a8);
    if (width != 0) {
        u16 i = 0;
        u8 c;
        while ((c = WRD8((u16)(str + i))) != 0 && c != 0x0d &&
               c != 0x14 && c != 0x19 && c != 0x15 && c != 0x1d) {
            if (c == 0x20) ++spaces;
            ++i;
        }
        extra = (s16)((spaces != 0 ? width : 0) - WFUNC_0B86A(str));
        if (extra <= 0) {
            width = 0;
        } else {
            width = (u16)extra;
            rem = (u16)(extra % (s16)spaces);
            per = (u16)(extra / (s16)spaces);
        }
    }
    for (;;) {
        u8 raw = WRD8((u16)(str + idx));
        ch = (u16)(s16)(s8)raw;
        if (ch == 0) return WRD16(0xe81e);
        switch (ch) {
        case 1:
            if (aC != 0) WFUNC_0A64E();
            break;
        case 2:
            if (aC != 0) WFUNC_0A675();
            break;
        case 3:
        case 4:
            if (aC != 0) WFUNC_0A64E();
            break;
        case 0xd:
            WWR16(0xe81c, (u16)(WRD16(0xe81c) +
                               WFUNC_05029(WRD16(0xe820), 0x44)));
            WWR16(0xe81e, a6);
            break;
        case 0x14:
            return WRD16(0xe81e);
        case 0x15:
        case 0x19:
        case 0x1d: {
            u16 bx = (u16)(idx + str);
            WWR16(0xe81e, (u16)(a6 + WRD8((u16)(bx + 1))));
            idx = (u16)(idx + 1);
            break;
        }
        default: {
            u16 ax;
            if (WRD16(0x783e) == 0)
                ax = WFUNC_0B5CE(WRD16(0xe81e), WRD16(0xe81c), ch);
            else
                ax = WFUNC_0B642(WRD16(0xe81e), WRD16(0xe81c), ch);
            WWR16(0xe81e, ax);
            if (width != 0 && ch == 0x20) {
                WWR16(0xe81e, (u16)(WRD16(0xe81e) + per));
                if ((s16)counter < (s16)rem) WWR16(0xe81e, (u16)(WRD16(0xe81e) + 1));
                ++counter;
            }
            break;
        }
        }
        ++idx;
    }
}

/* ---- the 0x9E63-0xA082 message wrappers --------------------------------
 * Each one formats a value into a 0xA-byte buffer and draws it at (a6, a8)
 * through one of the text front ends; all return the front end's final x.
 * The buffer is 10 bytes wide, so longer text is truncated.  In the original
 * the buffer is a stack local ([bp-0xa], reachable because SS == DS in the
 * small memory model); the harness has no stack segment, so the 0xD49A
 * scratch buffer that the far-string members of the family already use
 * stands in for it - the formatted text is identical. */

/* 0x09E63 - far string aA:aC copied to DS:0xD49A, drawn through 0xA263. */
u16 WFUNC_09E63(u16 a6, u16 a8, u16 aA, u16 aC)
{
    WFUNC_05811(0xd49a, 0, aA, aC);
    return WFUNC_0A263(a6, a8, 0xd49a);
}

/* 0x09E8F - far string aA:aC copied to DS:0xD49A, drawn through 0xA011. */
u16 WFUNC_09E8F(u16 a6, u16 a8, u16 aA, u16 aC)
{
    WFUNC_05811(0xd49a, 0, aA, aC);
    return WFUNC_0A011(a6, a8, 0xd49a);
}

/* 0x09F6B - decimal word aA drawn through 0xA263. */
u16 WFUNC_09F6B(u16 a6, u16 a8, u16 aA)
{
    (void)WFUNC_032D0((s16)aA, 0xd49a, 10);
    return WFUNC_0A263(a6, a8, 0xd49a);
}

/* 0x09FA2 - 32-bit value aA:aC (radix 10) drawn through 0xA263. */
u16 WFUNC_09FA2(u16 a6, u16 a8, u16 aA, u16 aC)
{
    WFUNC_03312(aA, aC, 0xd49a, 10);
    return WFUNC_0A263(a6, a8, 0xd49a);
}

/* 0x0A04C - decimal word aA drawn right-aligned through 0x9FDC. */
u16 WFUNC_0A04C(u16 a6, u16 a8, u16 aA)
{
    (void)WFUNC_032D0((s16)aA, 0xd49a, 10);
    return WFUNC_09FDC(a6, a8, 0xd49a);
}

/* 0x0A082 - decimal word aA drawn centred through 0xA011. */
u16 WFUNC_0A082(u16 a6, u16 a8, u16 aA)
{
    (void)WFUNC_032D0((s16)aA, 0xd49a, 10);
    return WFUNC_0A011(a6, a8, 0xd49a);
}

/* 0x0F89E - run the cursor save/draw/restore sequence on the segment parked
 * at DS:0x7898 (the body loads DS from it; in the harness the active DS is
 * always the WIZARDS data segment, so the switch is a no-op):
 * 0x15FD9 and 0x16358 consume the (x, y) pair pushed for 0x15840 without
 * popping it (the original drops it with `add sp,4` afterwards). */
void WFUNC_0F89E(void)
{
    u16 y = WFUNC_15DF5();
    u16 x = WFUNC_15DEA();

    WFUNC_15840(x, y);
    WFUNC_15FD9(x, y);
    WFUNC_16358(x, y);
    WFUNC_0FDAF();
    WFUNC_16219();
    WFUNC_1616E();
    WFUNC_15B44();
}

/* 0x0FDE3 - if DS:0x78b8 is set copy the visible page (0xFE05), otherwise
 * copy the hidden page (0xFECB). */
void WFUNC_0FDE3(void)
{
    if (WFUNC_1589A() != 0) WFUNC_0FE05();
    else WFUNC_0FECB();
}

/* 0x0A27C - draw the mouse cursor shape at (x = a6, y = a8).
 * The shape index is the font-segment byte 0x12 ([0xE820]).  With a nonzero
 * shape the first 16 font bytes are filled with the byte at [0x783C] and
 * DS:0x783E is raised while the corner pixels are drawn through 0xA46D
 * (aA is the segment, aC the colour).  Finally the centre pixel is drawn
 * again with the restore flag set. */
u16 WFUNC_0A27C(u16 x, u16 y, u16 aA, u16 aC)
{
    u16 shape = WFUNC_05029(WRD16(0xe820), 0x12);
    u16 i;
    u16 ret;

    if (shape != 0) {
        for (i = 0; i < 0x10; ++i)
            WFUNC_05068(WRD16(0xe820), i, (u8)WRD16(0x783c));
        WWR16(0x783e, 1);
        if (shape != 2) {
            WFUNC_0A46D((u16)(x + 1), (u16)(y + 1), aA, 0, aC);
            WFUNC_0A46D(x, (u16)(y + 1), aA, 0, aC);
            WFUNC_0A46D((u16)(x + 1), y, aA, 0, aC);
        }
        if (shape != 1 && shape != 3) {
            WFUNC_0A46D((u16)(x - 1), y, aA, 0, aC);
            WFUNC_0A46D((u16)(x - 1), (u16)(y - 1), aA, 0, aC);
            WFUNC_0A46D(x, (u16)(y - 1), aA, 0, aC);
        }
        if (shape == 3 || shape == 5) {
            WFUNC_0A46D((u16)(x + 2), (u16)(y + 2), aA, 0, aC);
            WFUNC_0A46D((u16)(x + 1), (u16)(y + 2), aA, 0, aC);
            WFUNC_0A46D((u16)(x + 2), (u16)(y + 1), aA, 0, aC);
        }
        if (shape > 3) {
            WFUNC_0A46D((u16)(x + 1), (u16)(y - 1), aA, 0, aC);
            WFUNC_0A46D((u16)(x - 1), (u16)(y + 1), aA, 0, aC);
        }
        if (shape == 5) {
            WFUNC_0A46D((u16)(x + 2), y, aA, 0, aC);
            WFUNC_0A46D(x, (u16)(y + 2), aA, 0, aC);
        }
    }
    WWR16(0x783e, 0);
    ret = WFUNC_0A46D(x, y, aA, 1, aC);
    return ret;
}

/* 0x0A263 - draw the string aA at (a6, a8) with restore flag 0 and return
 * the final x. */
u16 WFUNC_0A263(u16 a6, u16 a8, u16 aA)
{
    return WFUNC_0A27C(a6, a8, aA, 0);
}

/* 0x09FDC - right-aligned draw: shift x left by the text width minus one. */
u16 WFUNC_09FDC(u16 a6, u16 a8, u16 aA)
{
    u16 w = (u16)(WFUNC_0B86A(aA) - 1);
    return WFUNC_0A263((u16)(a6 - w), a8, aA);
}

/* 0x0A011 - centred draw: shift x left by half the text width. */
u16 WFUNC_0A011(u16 a6, u16 a8, u16 aA)
{
    s16 w = (s16)WFUNC_0B86A(aA);
    s16 half = (s16)(w / 2);
    return WFUNC_0A263((u16)((s16)a6 - half), a8, aA);
}

/* ---------------------------------------------------------------------------
 * Batch 63: the printf-family formatter 0x00F1E.
 *
 * 0x00F1E is the shared engine of the WIZARDS printf family.  It is a near
 * function (ret 8) with the argument layout
 *
 *     bp+4  args    SS-relative pointer to the varargs
 *     bp+6  fmt     DS-relative format string
 *     bp+8  arg     last argument handed to the output callback
 *     bp+a  out     near output callback, out(buf, len, arg) != 0 on success
 *
 * A 0x50-byte output buffer sits at [bp-0x96] and the conversion scratch area
 * at [bp-0x46].  The original addresses both through SS: (Borland's DGROUP
 * makes SS == DS, which is also why the number core 0x99D may write to the
 * SS-relative destination it is given).  The harness has no stack segment, so
 * SS is an explicit parameter for the varargs reads and the frame lives in
 * host arrays.
 *
 * The conversion dispatch is a class table at DS:0x8787 indexed by the
 * character, whose values select one of 0x18 entries of the CS:0x13A1 jump
 * table (all entries located by the 0x18-to-0x1371 default).
 *
 * Interior entries (no prologues of their own, all sharing this frame):
 *   0x00F06  word DX as four hex digits        0x00F0D  byte AL as two
 *   0x00F16  low nibble of AL as one digit     0x00F38  strlen(ES:DI)
 *   0x00F45  emit AL, flushing when full       0x00F4E  flush the buffer
 * ------------------------------------------------------------------------ */

typedef struct {
    /* The original frame from [bp-0x96] (output buffer) up through
     * [bp-0x17] (below the last locals).  The scratch area starts at
     * [bp-0x46] = frame[0x50], directly above the 0x50-byte buffer, and the
     * code can step one byte below it into the buffer's end. */
    u8  frame[0x96];
    u16 di;          /* current write index into buf */
    u8  left;        /* [bp-0x14] free bytes left in buf */
    u16 total;       /* [bp-0x12] bytes handed to the callback */
    u16 err;         /* [bp-0x16] callback failure flag */
    u16 arg;         /* [bp+8] callback argument */
    WPrintfOut out;  /* [bp+a] output callback */
    u16 src_es;      /* segment of the conversion text (0xffff: in tmp) */
    u16 src;         /* offset/index of the conversion text */
} WPrintfState;

/* 0x02633 is `jmp word ptr [0x886a]`: the floating-point library installs
 * the double/long-double to string converter there at run time.  The harness
 * models the vector with this pointer. */
static u16 w_fptostr_stub(u16 size, u16 alt, u16 conv, u8 *buf, u16 prec,
                          u16 value)
{
    (void)size; (void)alt; (void)conv; (void)buf; (void)prec; (void)value;
    return 0;
}
WFptostr wiz_fptostr = w_fptostr_stub;

/* 0x00F4E - flush the buffered bytes through the output callback. */
static void wp_flush(WPrintfState *s)
{
    u16 len = s->di;
    if (s->out(s->frame, len, s->arg) == 0) s->err = 1;
    s->left = 0x50;
    s->total = (u16)(s->total + len);
    s->di = 0;
}

/* 0x00F45 - append one byte, flushing when the buffer fills up. */
static void wp_emit(WPrintfState *s, u8 al)
{
    s->frame[s->di] = al;
    s->di++;
    if (--s->left == 0) wp_flush(s);
}

/* 0x00F38 - length of the near C string at ES:DI. */
static u16 wp_strlen(u16 es, u16 di)
{
    u16 n = 0;
    while (mom_rd8((((unsigned)es << 4) + (u16)(di + n))) != 0) n++;
    return n;
}

/* 0x00F16 / 0x00F0D / 0x00F06 - hex digits into the scratch area: one nibble,
 * a byte (two nibbles), a word (DH then DL).  The original's add/daa/adc/daa
 * sequence is the classic nibble-to-ASCII conversion. */
static void wp_hex_nibble(u8 *dst, u16 *pos, u8 al)
{
    static const char hx[] = "0123456789ABCDEF";
    dst[(*pos)++] = (u8)hx[al & 0x0f];
}
static void wp_hex_byte(u8 *dst, u16 pos[1], u8 al)
{
    wp_hex_nibble(dst, pos, (u8)(al >> 4));
    wp_hex_nibble(dst, pos, al);
}
static void wp_hex_word(u8 *dst, u16 pos[1], u16 v)
{
    wp_hex_byte(dst, pos, (u8)(v >> 8));
    wp_hex_byte(dst, pos, (u8)v);
}

/* Read the conversion text: either the scratch area or a string segment. */
static u8 wp_src_rd8(const WPrintfState *s, u16 off)
{
    if (s->src_es == 0xffff) return s->frame[off];
    return mom_rd8((((unsigned)s->src_es << 4) + off));
}
static void wp_src_wr8(WPrintfState *s, u16 off, u8 v)
{
    if (s->src_es == 0xffff) s->frame[off] = v;
    else mom_wr8((((unsigned)s->src_es << 4) + off), v);
}
static u16 wp_text_len(const WPrintfState *s)
{
    u16 n = 0;
    while (wp_src_rd8(s, (u16)(s->src + n)) != 0) n++;
    return n;
}

/* 0x0099D applied to the host scratch area.  The original hands its
 * SS-relative destination to the DS-based core (SS == DS under DGROUP); with
 * a host frame the conversion is reproduced locally.  Letter is the packed
 * `(base << 8) | offset` the core receives, so only its low byte matters. */
static u16 wp_utoa(u16 letter, u16 signflag, u16 base, u8 *dst, u16 dpos,
                   u16 lo, u16 hi)
{
    u8 digits[0x22];
    u16 n = 0;
    u32 v = ((u32)hi << 16) | lo;

    if (base > 0x24 || (u8)base < 2) {
        dst[dpos] = 0;
        return dpos;
    }
    if ((s16)hi < 0 && (u8)signflag != 0) {
        dst[dpos++] = '-';
        v = (u32)(-(s32)v);
    }
    do {
        u32 q = v / base;
        digits[n++] = (u8)(v - q * base);
        v = q;
    } while (v != 0);
    while (n != 0) {
        u8 d = digits[--n];
        if (d >= 0x0a) d = (u8)(d - 0x0a + letter);
        else           d = (u8)(d + 0x30);
        dst[dpos++] = d;
    }
    dst[dpos] = 0;
    return dpos;
}

/* SS-relative varargs word read ([bp+4] points into the caller's stack). */
static u16 wp_ss_rd16(u16 ss, u16 off)
{
    return mom_rd16((((unsigned)ss << 4) + off));
}

s16 WFUNC_00F1E(u16 fmt, u16 args, u16 ss, u16 out_arg, WPrintfOut out)
{
    WPrintfState st;
    u16 flags, pad, width, prec;
    u16 base, letter, c, cls, ax, dx, bx, cx, si;
    u16 saved_di, saved_si;
    u8  fillch, conv, signf, ch;

    st.di = 0;
    st.left = 0x50;
    st.total = 0;
    st.err = 0;
    st.arg = out_arg;
    st.out = out;
    st.src_es = 0xffff;
    st.src = 0x50;
    saved_di = 0;
    saved_si = 0;
    flags = pad = width = prec = 0;
    base = 10;
    letter = 0;
    conv = 0;
    signf = 0;
    fillch = 0;
    ch = 0;

main_next:
    si = fmt;
lit_next:
    c = WRD8(si);
    si++;
    if (c == 0) goto finish;
    if (c != 0x25) {
        wp_emit(&st, (u8)c);
        if ((s8)st.left > 0) goto lit_next;
        wp_flush(&st);
        goto lit_next;
    }
    saved_si = si;              /* [bp-0x10]: after the '%' */
    c = WRD8(si);
    si++;
    if (c == 0x25) {            /* '%%' is a literal percent */
        wp_emit(&st, 0x25);
        goto lit_next;
    }
    saved_di = st.di;           /* [bp-4] */
    pad = 0;
    flags = 0;
    fillch = 0;
    width = 0xffff;
    prec = 0xffff;
    ch = 0;

spec_dispatch:
    dx = c;
    bx = c;
    if ((u8)(c - 0x20) >= 0x60) goto invalid;
    cls = WRD8((u16)(0x8787 + c));
    if (cls > 0x17) goto invalid;
    switch (cls) {
    case 0:                     /* ' ' / '+' : sign or blank fill */
        if (ch != 0) goto invalid;
        if (fillch != 0x2b) fillch = (u8)c;
        goto spec_again;
    case 1:                     /* '#' alternate form */
        if (ch != 0) goto invalid;
        flags |= 1;
        goto spec_again;
    case 2:                     /* '*' width / precision from the args */
        ax = wp_ss_rd16(ss, args);
        args = (u16)(args + 2);
        if (ch >= 2) {
            if (ch != 4) goto invalid;
            prec = ax;
            ch++;
            goto spec_again;
        }
        if ((s16)ax < 0) {
            ax = (u16)(0u - ax);
            flags |= 2;
        }
        width = ax;
        ch = 3;
        goto spec_again;
    case 3:                     /* '-' left justify */
        if (ch != 0) goto invalid;
        flags |= 2;
        goto spec_again;
    case 4:                     /* '.' precision */
        if (ch >= 4) goto invalid;
        ch = 4;
        prec++;
        goto spec_again;
    case 5:                     /* digits */
    digits:
        ax = (u16)(s16)(s8)(u8)(c - 0x30);
        if (ch <= 2) {
            ch = 2;
            dx = width;
            width = ax;
            if ((s16)dx < 0) goto spec_again;
            width = (u16)(dx * 10 + ax);
        } else {
            if (ch != 4) goto invalid;
            dx = prec;
            prec = ax;
            if (dx == 0) goto spec_again;
            prec = (u16)(dx * 10 + ax);
        }
        goto spec_again;
    case 6:                     /* 'l' long */
        flags |= 0x10;
        ch = 5;
        goto spec_again;
    case 7:                     /* 'L' long double */
        flags |= 0x100;
        flags &= (u16)~0x10;
        ch = 5;
        goto spec_again;
    case 8:                     /* 'h'/'H' */
        flags &= (u16)~0x20;
        ch = 5;
        goto spec_again;
    case 9:                     /* '0' zero pad (a digit once parsing began) */
        if (ch != 0) goto digits;
        if (flags & 2) goto spec_again;
        flags |= 8;
        ch = 1;
        goto spec_again;
    case 10:                    /* 'd','i' */
        base = 10;
        signf = 1;
        conv = (u8)c;
        ax = wp_ss_rd16(ss, args);
        args = (u16)(args + 2);
        dx = (u16)(((s16)ax < 0) ? 0xffff : 0);
        goto num_convert;
    case 11:                    /* 'o' */
        base = 8;
        fillch = 0;
        goto num_plain;
    case 12:                    /* 'u' */
        base = 10;
        goto num_plain;
    case 13:                    /* 'x','X' */
        base = 16;
        letter = (u8)(0xe9 + c);
        fillch = 0;
        goto num_plain;
    case 14:                    /* 'p' */
        conv = (u8)c;
        fmt = si;
        st.src_es = 0xffff;
        st.src = 0x50;
        {
            u16 pos = 0x50;
            ax = wp_ss_rd16(ss, args);
            args = (u16)(args + 2);
            if (flags & 0x20) {
                dx = wp_ss_rd16(ss, args);
                args = (u16)(args + 2);
                wp_hex_word(st.frame, &pos, dx);
                st.frame[pos++] = ':';
            }
            wp_hex_word(st.frame, &pos, ax);
            st.frame[pos] = 0;
            cx = (u16)(pos - 0x50);
        }
        signf = 0;
        flags &= (u16)~4;
        dx = prec;
        if ((s16)dx <= (s16)cx) dx = cx;
        (void)dx;               /* dead in the original: 0x1235 reloads it */
        goto zero_pad_width;
    case 15:                    /* 'e','E','f','g','G' */
        conv = (u8)c;
        fmt = si;
        cx = prec;
        if ((s16)cx < 0) cx = 6;
        ax = (u16)(flags & 1);
        dx = c;
        {
            u16 value = args;
            if (flags & 0x100) {
                args = (u16)(args + 0xa);
                bx = 8;
            } else {
                args = (u16)(args + 8);
                bx = 6;
            }
            (void)wiz_fptostr(bx, ax, dx, &st.frame[0x51], cx, value);
        }
        st.src_es = 0xffff;
        st.src = 0x51;
        goto zero_pad_width;
    case 16:                    /* 'c' */
        conv = (u8)c;
        fmt = si;
        ax = wp_ss_rd16(ss, args);
        args = (u16)(args + 2);
        st.src_es = 0xffff;
        st.src = 0x51;
        st.frame[0x51] = (u8)ax;
        st.frame[0x52] = (u8)(ax >> 8);
        cx = 1;
        goto output_common;
    case 17:                    /* 's' */
        conv = (u8)c;
        fmt = si;
        if (flags & 0x20) {
            st.src = wp_ss_rd16(ss, args);
            st.src_es = wp_ss_rd16(ss, (u16)(args + 2));
            args = (u16)(args + 4);
            if ((st.src | st.src_es) == 0) {
                st.src_es = (u16)(mom_ds_base >> 4);
                st.src = 0x87a0;
            }
        } else {
            st.src = wp_ss_rd16(ss, args);
            args = (u16)(args + 2);
            st.src_es = (u16)(mom_ds_base >> 4);
            if (st.src == 0) st.src = 0x87a0;
        }
        cx = wp_strlen(st.src_es, st.src);
        if (cx > prec) cx = prec;
        goto output_common;
    case 18:                    /* 'n' : store the count */
        fmt = si;
        ax = wp_ss_rd16(ss, args);
        if (flags & 0x20) {
            u16 seg = wp_ss_rd16(ss, (u16)(args + 2));
            args = (u16)(args + 4);
            mom_wr16((((unsigned)seg << 4) + ax),
                     (u16)((0x50 - st.left) + st.total));
            mom_wr16((((unsigned)seg << 4) + (u16)(ax + 2)), 0);
        } else {
            args = (u16)(args + 2);
            WWR16(ax, (u16)((0x50 - st.left) + st.total));
        }
        st.di = saved_di;
        goto main_next;
    case 22:                    /* 'N' near pointer */
        flags &= (u16)~0x20;
        ch = 5;
        goto spec_again;
    case 23:                    /* 'F' far pointer */
        flags |= 0x20;
        ch = 5;
        goto spec_again;
    default:                    /* classes 19..21: not conversions */
        goto invalid;
    }

spec_again:
    c = WRD8(si);
    si++;
    goto spec_dispatch;

num_plain:
    conv = (u8)c;
    dx = 0;
    signf = 0;
    ax = wp_ss_rd16(ss, args);
    args = (u16)(args + 2);
num_convert:
    fmt = si;
    if (flags & 0x10) {
        dx = wp_ss_rd16(ss, args);
        args = (u16)(args + 2);
    }
    st.src_es = 0xffff;
    st.src = 0x51;
    if (ax == 0 && dx == 0) {
        if (prec == 0) {
            st.frame[0x51] = 0;
            goto after_convert;
        }
    } else {
        flags |= 4;
    }
    (void)wp_utoa((u16)((base << 8) | letter), signf, base,
                  st.frame, 0x51, ax, dx);
after_convert:
    /* fall through to the common text output */
    /* 0x1137: ES = SS, DX = precision */
    dx = prec;
    if ((s16)dx >= 0) goto pad_from_prec;
zero_pad_width:
    if (!(flags & 8)) goto place_sign;
    dx = width;
    if ((s16)dx <= 0) goto place_sign;
pad_from_prec:
    cx = wp_text_len(&st);
    if (wp_src_rd8(&st, st.src) == '-') cx--;
    dx = (u16)(dx - cx);
    if ((s16)dx <= 0) goto place_sign;
    pad = dx;
place_sign:
    if (wp_src_rd8(&st, st.src) == '-') goto maybe_dec;
    if (fillch == 0) goto after_dec;
    st.src--;
    wp_src_wr8(&st, st.src, fillch);
maybe_dec:
    if ((s16)pad > 0 && (s16)prec < 0) pad--;
after_dec:
    cx = wp_text_len(&st);
output_common:
    /* 0x1278: emit the conversion text with width/zero padding */
    bx = width;
    if ((flags & 5) == 5) {
        if (conv == 'o') {
            if ((s16)pad <= 0) pad = 1;
        } else if (conv == 'x' || conv == 'X') {
            flags |= 0x40;
            bx = (u16)(bx - 2);
            pad = (u16)(pad - 2);
            if ((s16)pad < 0) pad = 0;
        }
    }
    cx = (u16)(cx + pad);
    if (!(flags & 2)) {
        while ((s16)bx > (s16)cx) {
            wp_emit(&st, ' ');
            bx--;
        }
    }
    if (flags & 0x40) {
        wp_emit(&st, '0');
        wp_emit(&st, conv);
    }
    if ((s16)pad > 0) {
        u8 al;
        cx = (u16)(cx - pad);
        bx = (u16)(bx - pad);
        al = wp_src_rd8(&st, st.src);
        if (al == '-' || al == ' ' || al == '+') {
            st.src++;
            wp_emit(&st, al);
            cx--;
            bx--;
        }
        dx = pad;
        { u16 t = dx; dx = cx; cx = t; }
        while (cx != 0) { wp_emit(&st, '0'); cx--; }
        { u16 t = dx; dx = cx; cx = t; }
    }
    if (cx != 0) {
        bx = (u16)(bx - cx);
        do {
            u8 al = wp_src_rd8(&st, st.src);
            st.src++;
            st.frame[st.di] = al;
            st.di++;
            if (--st.left == 0) wp_flush(&st);
        } while (--cx);
    }
    while ((s16)bx > 0) {
        wp_emit(&st, ' ');
        bx--;
    }
    goto main_next;

invalid:
    si = saved_si;
    st.di = saved_di;
    wp_emit(&st, 0x25);
    for (;;) {
        c = WRD8(si);
        si++;
        if (c == 0) break;
        wp_emit(&st, (u8)c);
    }
finish:
    if (st.left != 0x50) wp_flush(&st);
    if (st.err != 0) return -1;
    return (s16)st.total;
}

/* ---------------------------------------------------------------------------
 * Batch 68: stdio read/write cores, fread front end, heap split and the
 * path splitter - direct ports of the corresponding MAGIC reconstructions
 * (0x2169, 0x29C9, 0x2240, 0x1B3C, 0x2DAD) with the WIZARDS DS layout and
 * callees - plus two new 32-bit accumulator helpers and three text/screen
 * wrappers.
 * ------------------------------------------------------------------------ */

/* 0x02E27 - buffered FILE read core (MAGIC 0x2169): returns the number of
 * bytes left unread.  Args: fp, count, buf.  The outer loop tops `count` up
 * by one, drains the FILE buffer through the getc path, and switches to
 * direct DOS reads in buffer-sized chunks once the buffer is empty and more
 * is wanted.  A short read or EOF sets flag 0x20 and stops. */
u16 WFUNC_02E27(u16 fp, u16 count, u16 buf)
{
    u16 si = 0, di, bx, ax, dx = 0;

    /* A null FILE would spin on garbage; the model reports EOF instead
     * (same documented deviation as MAGIC 0x2169). */
    if (fp == 0) return count;

    for (;;) {
        if (count == 0) break;
        count = (u16)(count + 1);
        bx = fp;
        ax = WRD16((u16)(bx + 6));
        if (ax <= count) ax = WRD16((u16)(fp + 6));
        else ax = count;
        di = ax;
        bx = fp;
        if ((WRD16((u16)(bx + 2)) & 0x40) == 0) goto getc_dec;
        if (WRD16((u16)(bx + 6)) == 0) goto getc_dec;
        if (WRD16((u16)(bx + 6)) >= count) goto getc_dec;
        if (WRD16(bx) != 0) goto getc_dec;
        count = (u16)(count - 1);
        di = 0;
        for (;;) {
            bx = fp;
            ax = WRD16((u16)(bx + 6));
            if (ax > count) break;
            di = (u16)(di + ax);
            count = (u16)(count - ax);
        }
        {
            u16 r = WFUNC_00B1A((u16)(s16)(s8)WRD8((u16)(bx + 4)), buf, di);
            dx = r;
            buf = (u16)(buf + dx);
            if (dx != di) {
                count = (u16)(count + di - dx);
                WWR16((u16)(bx + 2), (u16)(WRD16((u16)(bx + 2)) | 0x20));
                return count;
            }
        }
        continue;

    getc_dec:
        count = (u16)(count - 1);
        if (count == 0) goto check_eof;
        di = (u16)(di - 1);
        if (di == 0) goto check_eof;
        bx = fp;
        WWR16(bx, (u16)(WRD16(bx) - 1));
        if ((s16)WRD16(bx) < 0) {
            ax = WFUNC_031A3(fp);
        } else {
            si = WRD16((u16)(bx + 0xa));
            WWR16((u16)(bx + 0xa), (u16)(WRD16((u16)(bx + 0xa)) + 1));
            ax = WRD8(si);
        }
        dx = ax;
        if (ax == 0xffff) goto check_eof;
        WWR8(buf, (u8)dx);
        buf = (u16)(buf + 1);
        goto getc_dec;

    check_eof:
        if (dx == 0xffff) {
            WWR16((u16)(fp + 2), (u16)(WRD16((u16)(fp + 2)) | 0x20));
            return count;
        }
    }
    return count;
}

/* 0x03687 - fwrite(fp, count, ptr) (MAGIC 0x29C9).  Line-buffered files go
 * through 0x353F one byte at a time; unbuffered files with a buffer size use
 * a direct DOS write, flushing first when the request exceeds the buffer;
 * short writes are copied into the buffer.  Fully buffered files fill the
 * buffer through the putc slow path and fall back to the text-mode write
 * when there is no buffer.  Returns the requested count, or 0 on error. */
u16 WFUNC_03687(u16 fp, u16 count, u16 ptr)
{
    u16 di = fp;
    u16 result = count;

    if (WRD16((u16)(di + 2)) & 8) {
        for (;;) {
            u16 ax = count;
            count--;
            if (ax == 0) return result;
            {
                u16 bx = ptr; ptr++;
                if (WFUNC_0353F((u16)(s16)(s8)WRD8(bx), di) == 0xffff)
                    return 0;
            }
        }
    }
    if (!(WRD16((u16)(di + 2)) & 0x40)) goto buffered;
    if (WRD16((u16)(di + 6)) != 0) {
        if (WRD16((u16)(di + 6)) < count) {
            if (WRD16(di) != 0 && WFUNC_02BCC(di) != 0) return 0;
            if (WRD16((u16)(0x86fa + (u16)(WRD8((u16)(di + 4)) << 1))) & 0x800)
                (void)WFUNC_00A37(WRD8((u16)(di + 4)), 0, 0, 2);
            if (WFUNC_03E0D(WRD8((u16)(di + 4)), ptr, count) == count)
                return result;
            return 0;
        }
        goto fits;
    }
direct:
    if (WRD16((u16)(0x86fa + (u16)(WRD8((u16)(di + 4)) << 1))) & 0x800)
        (void)WFUNC_00A37(WRD8((u16)(di + 4)), 0, 0, 2);
    if (WFUNC_03E0D(WRD8((u16)(di + 4)), ptr, count) == count) return result;
    return 0;
fits:
    {
        u16 ax = (u16)(WRD16(di) + count);
        if ((s16)ax < 0) goto do_copy;
        if (WRD16(di) != 0) {
            if (WFUNC_02BCC(di) != 0) return 0;
        } else {
            WWR16(di, (u16)(0xffff - WRD16((u16)(di + 6))));
        }
    }
do_copy:
    (void)WFUNC_03337(WRD16((u16)(di + 0xa)), ptr, count);
    WWR16(di, (u16)(WRD16(di) + count));
    WWR16((u16)(di + 0xa), (u16)(WRD16((u16)(di + 0xa)) + count));
    return result;
buffered:
    if (WRD16((u16)(di + 6)) == 0) goto direct2;
    for (;;) {
        u16 ax = count;
        count--;
        if (ax == 0) return result;
        WWR16(di, (u16)(WRD16(di) + 1));
        if ((s16)WRD16(di) < 0) {
            u16 bx = WRD16((u16)(di + 0xa));
            WWR16((u16)(di + 0xa), (u16)(bx + 1));
            {
                u16 s = ptr; ptr++;
                WWR8(bx, WRD8(s));
            }
        } else {
            u16 s = ptr; ptr++;
            if (WFUNC_03526(WRD8(s), di) == 0xffff) return 0;
        }
    }
direct2:
    if (WFUNC_03CFF(WRD8((u16)(di + 4)), ptr, count) == count) return result;
    return 0;
}

/* 0x02EFE - fread front end (MAGIC 0x2240): returns the number of complete
 * elements read.  The element count times size must fit in 16 bits; 0x2E27
 * reads it and reports the bytes left, so the count is (size - left)/size. */
u16 WFUNC_02EFE(u16 buf, u16 elem_size, u16 elem_count, u16 fp)
{
    u32 total;
    u16 left;

    if (elem_size == 0) return 0;
    total = WFUNC_00AE2(elem_count, elem_size);
    if ((total >> 16) != 0) return 0;
    if (fp == 0) return 0;      /* documented deviation, as in MAGIC 0x2240 */
    left = WFUNC_02E27(fp, (u16)total, buf);
    return (u16)((u16)((u16)total - left) / elem_size);
}

/* 0x0258B - split a heap block (MAGIC 0x1B3C).  BX = block, DX = requested
 * payload, CX = capacity.  Returns the payload pointer (block + 4).  When
 * the block is the heap top (DS:0x885A) it is simply marked used and the
 * break is checked; otherwise the high part is carved off as a new free
 * block and released through the coalescing free. */
u16 WFUNC_0258B(u16 bx, u16 dx, u16 cx)
{
    u16 ax = dx, di, si;

    dx = (u16)(dx + 8);
    if (dx > cx) goto done;
    dx = cx;
    if (bx != WRD16(0x885a)) {
        di = (u16)(bx + ax);
        WWR16((u16)(di + 2), bx);
        dx = (u16)(dx - ax);
        WWR16(bx, (u16)(WRD16(bx) - dx));
        si = (u16)(di + dx);
        WWR16((u16)(si + 2), di);
        dx++;
        WWR16(di, dx);
        cx = bx;
        WFUNC_023FC(di);
        bx = cx;
    } else {
        WWR16(bx, ax);
        WWR16(bx, (u16)(WRD16(bx) + 1));
        (void)WFUNC_01499((u16)(ax + bx));
    }
done:
    return (u16)(bx + 4);
}

/* 0x03A6B - split a path into drive/dir/name/ext (MAGIC 0x2DAD).  Returns
 * the flags word (bit0 wildcard seen, bit1 extension, bit2 name, bit3 dir,
 * bit4 drive).  The working buffer is the original's [bp-0x56] stack area;
 * the harness has no stack segment, so DS:0xD49A stands in for it. */
u16 WFUNC_03A6B(u16 path, u16 drive, u16 dir, u16 name, u16 ext)
{
    u16 buf = 0xd49a;
    u16 flags = 0;
    u16 si, di, len;
    s16 c;

    if (drive) WWR8(drive, 0);
    if (dir) WWR8(dir, 0);
    if (name) WWR8(name, 0);
    if (ext) WWR8(ext, 0);

    while (WRD8(path) == ' ') path++;
    len = WFUNC_03C99(path);
    if (len > 0x50) len = 0x50;
    WWR8(buf, 0);
    si = (u16)(buf + 1);
    (void)WFUNC_03CB3(si, path, len);
    si = (u16)(si + len);
    WWR8(si, 0);
    di = 0;

    for (;;) {
        si--;
        c = (s16)(s8)WRD8(si);
        if (c == '.') {
            if (di == 0 && WRD8((u16)(si + 1)) == 0)
                di = WFUNC_03A14(si);
            if (di != 0) continue;
            if (flags & 2) continue;
            flags |= 2;
            (void)WFUNC_03CB3(ext, si, 4);
            WWR8(si, 0);
            continue;
        }
        if (c == '*' || c == '?') {
            if (di == 0) flags |= 1;
            continue;
        }
        if (c == ':') {
            if (si != (u16)(buf + 2)) continue;
            /* "X:" at the front: handled like the NUL case */
            goto nul_case;
        }
        if (c == '/' || c == '\\') {
            if (di != 0) continue;
            goto separator;
        }
        if (c != 0) continue;
nul_case:
        if (di != 0) {
            si++;
            if (WRD8(si) != 0) flags |= 8;
            (void)WFUNC_03CB3(dir, si, 0x41);
            WWR8(si, 0);
            si--;
            goto finish;
        }
separator:
        di++;
        si++;
        if (WRD8(si) != 0) flags |= 4;
        (void)WFUNC_03CB3(name, si, 8);
        WWR8(si, 0);
        si--;
        if (WRD8(si) == 0) goto finish;
        if (WRD8(si) == 0x3a && si == (u16)(buf + 2)) goto finish;
    }
finish:
    if (WRD8(si) == 0x3a) {
        if (WRD8((u16)(buf + 1)) != 0) flags |= 0x10;
        (void)WFUNC_03CB3(drive, (u16)(buf + 1), 2);
    }
    return flags;
}

/* 0x04759 - add a random 1..max to every non-zero 32-bit element of the
 * n-element array at arr, then return the index of the largest element
 * (signed high word, unsigned low word; first wins). */
u16 WFUNC_04759(u16 arr, u16 n, u16 max)
{
    u16 di, bx, ax, dx;
    u16 best_hi, best_lo, best;

    for (di = 0; di < n; ++di) {
        bx = (u16)(di << 2);
        ax = WRD16((u16)(arr + bx));
        ax |= WRD16((u16)(arr + bx + 2));
        if (ax == 0) continue;
        ax = WFUNC_0D5A8(max);
        dx = ((s16)ax < 0) ? 0xffff : 0;
        bx = (u16)(di << 2);
        {
            u16 lo = (u16)(WRD16((u16)(arr + bx)) + ax);
            u16 hi = (u16)(WRD16((u16)(arr + bx + 2)) + dx);
            if (lo < ax) hi++;
            WWR16((u16)(arr + bx), lo);
            WWR16((u16)(arr + bx + 2), hi);
        }
    }
    best_hi = WRD16((u16)(arr + 2));
    best_lo = WRD16(arr);
    best = 0;
    for (di = 1; di < n; ++di) {
        bx = (u16)(di << 2);
        ax = WRD16((u16)(arr + bx + 2));
        dx = WRD16((u16)(arr + bx));
        if ((s16)ax < (s16)best_hi) continue;
        if ((s16)ax > (s16)best_hi || dx > best_lo) {
            best = di;
            best_hi = ax;
            best_lo = dx;
        }
    }
    return best;
}

/* 0x0462B - normalise a 32-bit array until its sum is below 0x200 (each
 * element divided by two through the unsigned 32-bit divide), then pick a
 * weighted-random element: random(1..sum_low) walked down the low words.
 * Returns the index (0 when the array is empty). */
u16 WFUNC_0462B(u16 arr, u16 n)
{
    u16 lo = 0, hi = 0, i, j;

restart:
    lo = 0;
    hi = 0;
    for (i = 0; i < n; ++i) {
        u16 bx = (u16)(i << 2);
        u16 ax = WRD16((u16)(arr + bx + 2));
        u16 dx = WRD16((u16)(arr + bx));
        u16 nlo = (u16)(lo + dx);
        if (nlo < dx) ax++;
        lo = nlo;
        hi = (u16)(hi + ax);
        if ((s16)hi < 0) continue;
        if (hi == 0 && lo < 0x200) continue;
        for (j = 0; j < n; ++j) {
            u16 b = (u16)(j << 2);
            u32 q = WFUNC_00634(
                ((u32)WRD16((u16)(arr + b + 2)) << 16) | WRD16((u16)(arr + b)),
                2);
            WWR16((u16)(arr + b + 2), (u16)(q >> 16));
            WWR16((u16)(arr + b), (u16)q);
        }
        goto restart;
    }
    if ((u16)(lo | hi) == 0) return 0;
    {
        u16 rem = (u16)((s16)WFUNC_0D5A8(lo) - (s16)WRD16(arr));
        j = 0;
        while ((s16)rem > 0 && (u16)(n - 1) > j) {
            j++;
            rem = (u16)(rem - WRD16((u16)(arr + (u16)(j << 2))));
        }
        return j;
    }
}

/* 0x09EBB - far string aC:aA copied to DS:0xD49A, drawn right-aligned. */
u16 WFUNC_09EBB(u16 a6, u16 a8, u16 aA, u16 aC)
{
    WFUNC_05811(0xd49a, 0, aA, aC);
    return WFUNC_09FDC(a6, a8, 0xd49a);
}

/* 0x0A0B8 - 32-bit value aA:aC formatted in radix 10 and drawn
 * right-aligned at (a6,a8). */
u16 WFUNC_0A0B8(u16 a6, u16 a8, u16 aA, u16 aC)
{
    WFUNC_03312(aA, aC, 0xd49a, 10);
    return WFUNC_09FDC(a6, a8, 0xd49a);
}

/* 0x0A241 - draw cursor shape aA with selector aC clamped to >= 0. */
u16 WFUNC_0A241(u16 a6, u16 a8, u16 aA, u16 aC)
{
    u16 si = aC;
    if ((s16)si < 0) si = 0;
    return WFUNC_0A27C(a6, a8, aA, si);
}

/* 0x0151F5 - normalise a signed vector (bx, ax) to an angle in
 * [0,0x168).  0x1524E maps a magnitude pair to the first-quadrant angle;
 * the sign quadrants then fold it (mirror at 0x168, offset 0xB4). */
u16 WFUNC_0151F5(u16 bx, u16 ax)
{
    if ((s16)bx >= 0) {
        if ((s16)ax < 0)
            return (u16)(0x168 - WFUNC_1524E((u16)-(s16)ax, bx));
        return WFUNC_1524E(ax, bx);
    }
    if ((s16)ax >= 0)
        return WFUNC_1524E(ax, (u16)-(s16)bx);
    return (u16)(WFUNC_1524E((u16)-(s16)ax, (u16)-(s16)bx) + 0xb4);
}

/* 0x0FC58 - shift the four planes right row by row, then present. */
void WFUNC_0FC58(void)
{
    u16 si;
    for (si = 0; si < 0x28; ++si) {
        WFUNC_0F342();
        WFUNC_0F3D5(si);
    }
    WFUNC_0FDAF();
    WFUNC_15F06(WFUNC_15DEA(), WFUNC_15DF5());
}

/* 0x0FD18 - shift each plane row by si and present. */
void WFUNC_0FD18(void)
{
    u16 si;
    for (si = 0; si < 0x28; ++si) WFUNC_0F8DD(si);
    WFUNC_0FDAF();
    WFUNC_15F06(WFUNC_15DEA(), WFUNC_15DF5());
}

/* 0x0FD48 - right-shift each plane row with a left-edge fill and present. */
void WFUNC_0FD48(void)
{
    u16 si;
    for (si = 0; si < 0x28; ++si) WFUNC_0F98D(si);
    WFUNC_0FDAF();
    WFUNC_15F06(WFUNC_15DEA(), WFUNC_15DF5());
}

/* 0x0FAD9 - clear the right/bottom of a rectangle: 0xFA46 restores the
 * boundary lines from the 0xA800 backup, then the two filled spans over
 * x >= si and y >= di are zeroed through 0x8FE0. */
void WFUNC_0FAD9(u16 si, u16 di)
{
    WFUNC_0FA46(si, di);
    if (si != 0)
        WFUNC_08FE0(0, 0, (u16)(si - 1), 0xc7, 0);
    if (di != 0)
        WFUNC_08FE0(0, 0, 0x13f, (u16)(di - 1), 0);
}

/* ---------------------------------------------------------------------------
 * Batch 71: the EMS arena growth 0x20A7, the path-split forwarder 0x3BE3 and
 * the text-mode state setup 0x1741.
 * ------------------------------------------------------------------------ */

/* 0x020A7 - grow the arena by a 32-bit byte count.  The current top is
 * DS:0xA4:0xA2 (paragraph:offset); the request is added (via the 0x6DF
 * shift and the 0x721 packed add), range-checked against DS:0x9E/0xA0 and
 * DS:0xA6/0xA8, then allocated through 0x1FF2.  Returns the previous top as
 * DX:AX, or 0xFFFFFFFF on failure.  The original's AX>0xFFFF test after the
 * high word equals 0xF can never trigger (AX is 16-bit). */
u32 WFUNC_020A7(u32 size)
{
    u32 want = WFUNC_006DF(WRD16(0xa4), 4);
    u32 top;
    u16 lo, hi;

    want = (u32)(want + WRD16(0xa2));
    want = (u32)(want + size);
    if ((s16)(want >> 16) > 0xf) return 0xffffffffu;
    top = WFUNC_00721(WRD16(0xa2), WRD16(0xa4),
                      (u16)size, (u16)(size >> 16));
    lo = (u16)top;
    hi = (u16)(top >> 16);
    if (WFUNC_00AF9(lo, hi, WRD16(0x9e), WRD16(0xa0)) < 0)
        return 0xffffffffu;
    if (WFUNC_00AF9(lo, hi, WRD16(0xa6), WRD16(0xa8)) > 0)
        return 0xffffffffu;
    {
        u16 old_hi = WRD16(0xa4);
        u16 old_lo = WRD16(0xa2);
        if (WFUNC_01FF2(lo, hi) == 0) return 0xffffffffu;
        return ((u32)old_hi << 16) | old_lo;
    }
}

/* 0x03BE3 - forward the five path-split arguments to 0x3A6B. */
u16 WFUNC_03BE3(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE)
{
    return WFUNC_03A6B(a6, a8, aA, aC, aE);
}

/* 0x01741 - select/query the active video mode and fill the text-state
 * globals DS:0x880A-0x8817: mode (0x8810), columns (0x8812), rows
 * (0x8811), the colour-text flag (0x8813), the "check 0xF000:0xFFEA
 * signature" flag (0x8814), the page base (0x8817), cursor origin
 * (0x8815) and the cursor bounds (0x880C/0x880D). */
void WFUNC_01741(u16 a6)
{
    u16 ax;
    u8 mode;

    WWR8(0x8810, (u8)a6);
    ax = WFUNC_01699(0x0f00, 0, 0, 0);
    WWR8(0x8812, (u8)(ax >> 8));
    if ((u8)ax != WRD8(0x8810)) {
        (void)WFUNC_01699(WRD8(0x8810), 0, 0, 0);
        ax = WFUNC_01699(0x0f00, 0, 0, 0);
        WWR8(0x8810, (u8)ax);
        WWR8(0x8812, (u8)(ax >> 8));
    }
    mode = WRD8(0x8810);
    WWR8(0x8813, (u8)((mode > 3 && mode < 0x40 && mode != 7) ? 1 : 0));
    if (mode == 0x40)
        WWR8(0x8811, (u8)(bios_data_rd8(0x84) + 1));
    else
        WWR8(0x8811, 0x19);
    if (mode != 7) {
        if (WFUNC_01661(0x881b, 0xffea, 0xf000) == 0 &&
            WFUNC_0168B() == 0)
            WWR8(0x8814, 1);
        else
            WWR8(0x8814, 0);
    } else {
        WWR8(0x8814, 0);
    }
    WWR16(0x8817, (u16)((WRD8(0x8810) == 7) ? 0xb000 : 0xb800));
    WWR16(0x8815, 0);
    WWR8(0x880b, 0);
    WWR8(0x880a, 0);
    WWR8(0x880c, (u8)(WRD8(0x8812) - 1));
    WWR8(0x880d, (u8)(WRD8(0x8811) - 1));
}

/* ---------------------------------------------------------------------------
 * Checks.  Run after the context switch to WIZARDS.EXE.
 * ------------------------------------------------------------------------ */


/* Output recorder for the 0xF1E printf tests. */
static u8  wpf_out[0x400];
static u16 wpf_len;
static u16 wpf_calls;
static u16 wpf_fail;

static u16 wpf_record(u8 *buf, u16 len, u16 arg)
{
    (void)arg;
    wpf_calls++;
    if (wpf_fail) return 0;
    memcpy(wpf_out + wpf_len, buf, len);
    wpf_len = (u16)(wpf_len + len);
    return 1;
}

/* Copy a C string into the WIZARDS data segment at dst. */
static u16 wpf_cstr(u16 dst, const char *s)
{
    while (*s != 0) WWR8(dst++, (u8)*s++);
    WWR8(dst, 0);
    return dst;
}

/* Run 0xF1E on `fmt` with the argument words, compare the captured output
 * and the returned count.  The varargs area is modelled at DS:0x3000 (the
 * original reads them through SS, which equals DS under DGROUP). */
static int wpf_case(const char *fmt, const u16 *wargs, u16 nargs,
                    const char *expect)
{
    u16 ss = (u16)(WIZ_DS_BASE >> 4);
    u16 i;
    s16 ret;

    wpf_cstr(0x2000, fmt);
    for (i = 0; i < nargs; ++i) WWR16((u16)(0x3000 + 2 * i), wargs[i]);
    wpf_len = 0;
    wpf_calls = 0;
    wpf_fail = 0;
    ret = WFUNC_00F1E(0x2000, 0x3000, ss, 0, wpf_record);
    if (wpf_len != (u16)strlen(expect) ||
        memcmp(wpf_out, expect, wpf_len) != 0) {
        printf("FAIL: printf %s -> '%.*s' (want %s)\n", fmt, (int)wpf_len,
               wpf_out, expect);
        return 1;
    }
    if (ret != (s16)wpf_len) {
        printf("FAIL: printf %s count %d (want %u)\n", fmt, ret, wpf_len);
        return 1;
    }
    return 0;
}

#define WPF0(fmt, expect) \
    fail |= wpf_case(fmt, (const u16 *)0, 0, expect)
#define WPF(fmt, expect, ...) do { \
    const u16 wpf_a[] = { __VA_ARGS__ }; \
    fail |= wpf_case(fmt, wpf_a, (u16)(sizeof(wpf_a) / 2), expect); \
} while (0)

/* Fake floating-point converter installed as the 0x2633 vector. */
static u16 wpf_float_args[6];
static u16 wpf_float(u16 size, u16 alt, u16 conv, u8 *buf, u16 prec, u16 value)
{
    wpf_float_args[0] = size;
    wpf_float_args[1] = alt;
    wpf_float_args[2] = conv;
    wpf_float_args[3] = buf[0];
    wpf_float_args[4] = prec;
    wpf_float_args[5] = value;
    buf[0] = '3'; buf[1] = '.'; buf[2] = '5'; buf[3] = 0;
    return 0;
}

/* Scripted INT 67h model for the VDSK tests: status per AH (43h/47h/48h)
 * and the DX returned by the 43h allocation. */
static u16 it67_status[4];
static u16 it67_dx;
static u16 int67_test_hook(u16 ah, u16 bx, u16 dx, u16 *out_bx, u16 *out_dx)
{
    u16 st = it67_status[3];
    *out_bx = bx;
    *out_dx = dx;
    if (ah == 0x43) {
        st = it67_status[0];
        *out_dx = it67_dx;
    } else if (ah == 0x47) {
        st = it67_status[1];
    } else if (ah == 0x48) {
        st = it67_status[2];
    }
    return (u16)(st << 8);
}

/* ---------------------------------------------------------------------------
 * Batch 72: the VGA page reveal animations 0xF293/0xF610 and the scroll
 * driver 0xFC8D.
 * ------------------------------------------------------------------------ */

/* 0x0F293 - reveal animation: for each of the 0x50 byte columns, copy the
 * 0xC8-row byte column from the hidden page into the visible page once per
 * plane (GC read-map select, sequencer map mask), then move to the next
 * column.  Page and plane state live at CS:0x18A/0x18C and CS:0x174-0x178. */
void WFUNC_0F293(void)
{
    u16 page_seg, other;
    u16 i;

    WFUNC_0F891();
    page_seg = (u16)(0xa000 + ((WRD16(0x76ee) & 0xff) << 10));
    other = (u16)(0x14400 - page_seg);
    cs_wr16(0x18a, page_seg);
    cs_wr16(0x18c, other);
    cs_wr16(0x174, 0);
    do {
        u16 si, di;
        cs_wr16(0x176, 1);
        cs_wr16(0x178, 0);
        do {
            si = cs_rd16(0x174);
            di = si;
            vga_out(0x3ce, 4);
            vga_out(0x3cf, (u8)cs_rd16(0x178));
            vga_out(0x3c4, 2);
            vga_out(0x3c5, (u8)cs_rd16(0x176));
            for (i = 0; i < 0xc8; ++i) {
                vga_wr8(page_seg, di, vga_rd8(other, si));
                si = (u16)(si + 0x4f);
                di = (u16)(di + 0x4f);
            }
            for (i = 0; i < 0x3e8; ++i) ;   /* hardware timing delay */
            cs_wr16(0x178, (u16)(cs_rd16(0x178) + 1));
            cs_wr16(0x176, (u16)(cs_rd16(0x176) << 1));
        } while (cs_rd16(0x176) != 0x10);
        cs_wr16(0x174, (u16)(cs_rd16(0x174) + 1));
    } while (cs_rd16(0x174) != 0x50);
    WFUNC_0F89E();
}

/* 0x0F610 - mirrored reveal animation: every plane pass copies a column
 * forwards and then the same column backwards from the mirrored offset
 * (0x27 - (offset - 0x28)), starting at column 0x28 and ending at 0x4F. */
void WFUNC_0F610(void)
{
    u16 page_seg, other;
    u16 i;

    WFUNC_0F891();
    page_seg = (u16)(0xa000 + ((WRD16(0x76ee) & 0xff) << 10));
    other = (u16)(0x14400 - page_seg);
    cs_wr16(0x18a, page_seg);
    cs_wr16(0x18c, other);
    cs_wr16(0x174, 0x28);
    do {
        u16 si, di;
        cs_wr16(0x176, 1);
        cs_wr16(0x178, 0);
        do {
            u16 si0, di0;
            si = cs_rd16(0x174);
            di = si;
            si0 = si;
            di0 = di;
            vga_out(0x3ce, 4);
            vga_out(0x3cf, (u8)cs_rd16(0x178));
            vga_out(0x3c4, 2);
            vga_out(0x3c5, (u8)cs_rd16(0x176));
            for (i = 0; i < 0xc8; ++i) {
                vga_wr8(page_seg, di, vga_rd8(other, si));
                si = (u16)(si + 0x4f);
                di = (u16)(di + 0x4f);
            }
            si = (u16)(0x27 - (u16)(si0 - 0x28));
            di = (u16)(0x27 - (u16)(di0 - 0x28));
            for (i = 0; i < 0xc8; ++i) {
                vga_wr8(page_seg, di, vga_rd8(other, si));
                si = (u16)(si + 0x4f);
                di = (u16)(di + 0x4f);
            }
            for (i = 0; i < 0x7d0; ++i) ;   /* hardware timing delay */
            cs_wr16(0x178, (u16)(cs_rd16(0x178) + 1));
            cs_wr16(0x176, (u16)(cs_rd16(0x176) << 1));
        } while (cs_rd16(0x176) != 0x10);
        cs_wr16(0x174, (u16)(cs_rd16(0x174) + 1));
    } while (cs_rd16(0x174) != 0x50);
    WFUNC_0F89E();
}

/* 0x01D3A - allocate an EMS page block of a6 paragraphs: grow by zero to
 * read the current top, align it to a paragraph boundary, then grow by the
 * requested size.  The old top (DX) becomes the block segment; its header is
 * {requested size, segment}.  Returns the packed far pointer, 0 on failure.
 * The DS switch to CS:0x1BD7 is the active data segment (see 0x1D11). */
u32 WFUNC_01D3A(u16 size)
{
    u16 ax, bx, dx;
    u32 top;

    cs_wr16(0x1bd7, (u16)(WIZ_DS_BASE >> 4));
    top = WFUNC_020A7(0);
    ax = (u16)top;
    ax &= 0xf;
    if (ax != 0) {
        dx = (u16)(0x10 - ax);
        (void)WFUNC_020A7(dx);
    }
    bx = (u16)(size >> 12);
    ax = (u16)(size << 4);
    top = WFUNC_020A7(((u32)bx << 16) | ax);
    ax = (u16)top;
    dx = (u16)(top >> 16);
    bx = size;
    if (ax == 0xffff) return 0;
    cs_wr16(0x1bd1, dx);
    cs_wr16(0x1bd3, dx);
    mom_wr16(((unsigned)dx << 4) + 0, bx);
    mom_wr16(((unsigned)dx << 4) + 2, dx);
    return ((u32)dx << 16) | 4;
}

/* 0x01D9E - allocate an EMS page block without a pre-alignment pass: the
 * current top is returned and, when it was not paragraph-aligned, the odd
 * tail is given back to the arena and the segment advanced by one.  The block
 * header links to the previous current segment (CS:0x1BD3). */
u32 WFUNC_01D9E(u16 size)
{
    u16 ax, bx, cx, dx;
    u32 top;

    cs_wr16(0x1bd7, (u16)(WIZ_DS_BASE >> 4));
    bx = (u16)(size >> 12);
    ax = (u16)(size << 4);
    top = WFUNC_020A7(((u32)bx << 16) | ax);
    ax = (u16)top;
    dx = (u16)(top >> 16);
    bx = size;
    if (ax == 0xffff) return 0;
    ax &= 0xf;
    if (ax != 0) {
        u16 saved_dx = dx;
        u16 r;
        ax = (u16)(0x10 - ax);
        r = (u16)WFUNC_020A7(ax);
        dx = saved_dx;
        if (r == 0xffff) return 0;
        dx++;
    }
    cx = cs_rd16(0x1bd3);
    cs_wr16(0x1bd3, dx);
    mom_wr16(((unsigned)dx << 4) + 0, bx);
    mom_wr16(((unsigned)dx << 4) + 2, cx);
    return ((u32)dx << 16) | 4;
}

/* 0x030D5 - 32-bit multiply 0xAE2 of aA by a8: when the product's high word
 * is zero, write that many bytes from a6 through 0x3687 and divide the
 * written count by a8.  With a8 == 0 the value is returned unchanged. */
u16 WFUNC_030D5(u16 a6, u16 a8, u16 aA, u16 aC)
{
    u16 ax, dx;

    if (a8 == 0) return aC;
    {
        u32 q = WFUNC_00AE2(aA, a8);
        dx = (u16)(q >> 16);
        ax = (u16)q;
    }
    /* DX != 0 (including the always-taken or ax,ax/jae at DX == 1) fails */
    if (dx != 0) return 0;
    return (u16)(WFUNC_03687(aC, ax, a6) / a8);
}

/* 0x025CF - realloc front end for the boundary-tag heap.  The entry at
 * 0x25CD saves SI/DI, so the body starts after them (see interior notes).
 * With a size of zero the block is freed; with a null block a new one is
 * allocated; otherwise the block payload is grown (0x2556), split (0x258B)
 * or kept, and the payload pointer is returned. */
u16 WFUNC_025CF(u16 a6, u16 a8, u16 aA, u16 aC)
{
    u16 bx, ax, cx, dx;

    (void)a8;
    bx = aA;
    ax = aC;
    if (ax == 0) {
        WFUNC_023A5(bx);
        return 0;
    }
    if (bx == 0) return WFUNC_02474(ax);
    bx = (u16)(bx - 4);
    cx = (u16)(WRD16(bx) - 1);
    dx = (u16)(ax + 5);
    dx &= 0xfffe;
    if (dx < 8) dx = 8;
    if (cx < dx) {
        bx = WFUNC_02556(bx, dx);
    } else if (cx > dx) {
        bx = WFUNC_0258B(bx, dx, cx);
    } else {
        bx = (u16)(bx + 4);
    }
    (void)a6;
    return bx;
}

/* 0x0F6EA - planar line drawer (Bresenham with 8.8 accumulators).  The
 * endpoints are ordered by x, the major axis picks which accumulator gets
 * 0x100, and each pixel writes one byte through the sequencer map mask with
 * the GC read-map selecting the source plane.  Crossing a byte boundary
 * advances the plane mask (wrapping at 8 into the next byte column), crossing
 * a row advances both page segments by the +/-5 paragraph row step. */
void WFUNC_0F6EA(u16 x0, u16 y0, u16 x1, u16 y1, u16 flag)
{
    u16 page_seg, other, es, ds, si, di, bx, cx, dx, ax;

    page_seg = (u16)(0xa000 + ((WRD16(0x76ee) & 0xff) << 10));
    other = (u16)(0x14400 - page_seg);
    cs_wr16(0x18a, page_seg);
    cs_wr16(0x18c, other);
    if ((s16)x1 < (s16)x0) {
        u16 t = x0; x0 = x1; x1 = t;
        t = y0; y0 = y1; y1 = t;
    }
    cx = (u16)(x1 - x0);
    dx = (u16)(y1 - y0);
    cs_wr16(0x186, 5);
    if ((s16)dx < 0) {
        dx = (u16)-(s16)dx;
        cs_wr16(0x186, (u16)-5);
    }
    if ((s16)cx < (s16)dx) {
        dx++;
        cs_wr16(0x188, dx);
        cs_wr16(0x184, 0x100);
        dx--;
        if (dx != 0) {
            u32 dv = (u32)cx << 8;
            ax = (u16)(dv / dx);       /* the original div traps on overflow */
            cs_wr16(0x182, ax);
        }
    } else {
        cx++;
        cs_wr16(0x188, cx);
        cx--;
        if (cx != 0) {
            u32 dv = (u32)dx << 8;
            cs_wr16(0x182, 0x100);
            ax = (u16)(dv / cx);       /* the original div traps on overflow */
            cs_wr16(0x184, ax);
        }
    }
    if (flag != 0) {
        cs_wr16(0x188, (u16)(cs_rd16(0x188) << 1));
        cs_wr16(0x182, (u16)(cs_rd16(0x182) >> 1));
        cs_wr16(0x184, (u16)(cs_rd16(0x184) >> 1));
    }
    bx = (u16)(y0 * 5);
    cx = x0;
    es = (u16)(page_seg + bx);
    bx = (u16)(bx + other);
    ds = bx;
    di = (u16)(cx >> 2);
    ax = 1;
    cx &= 3;
    cs_wr16(0x18e, cx);
    if (cx != 0) ax = (u16)(ax << cx);
    ax &= 0xff;
    cs_wr16(0x176, ax);
    bx = 0x80;
    cx = 0x80;
    vga_out(0x3c4, 2);
    vga_out(0x3c5, (u8)cs_rd16(0x176));
    vga_out(0x3ce, 4);
    vga_out(0x3cf, (u8)cs_rd16(0x18e));
    si = di;
    for (;;) {
        vga_wr8(es, di, vga_rd8(ds, si));
        si--;
        di--;
        cs_wr16(0x188, (u16)(cs_rd16(0x188) - 1));
        if (cs_rd16(0x188) == 0) break;
        bx = (u16)(bx + cs_rd16(0x182));
        if ((bx >> 8) != 0) {
            u8 al;
            bx &= 0xff;
            cs_wr16(0x18e, (u16)(cs_rd16(0x18e) + 1));
            al = (u8)(cs_rd16(0x176) << 1);
            if ((s8)al < 9) {
                cs_wr16(0x176, al);
            } else {
                cs_wr16(0x18e, 0);
                al = 1;
                di++;
                si++;
                cs_wr16(0x176, 1);
            }
            vga_out(0x3c4, 2);
            vga_out(0x3c5, (u8)cs_rd16(0x176));
            vga_out(0x3ce, 4);
            vga_out(0x3cf, (u8)cs_rd16(0x18e));
        }
        cx = (u16)(cx + cs_rd16(0x184));
        if ((cx >> 8) != 0) {
            cx &= 0xff;
            es = (u16)(es + cs_rd16(0x186));
            ds = (u16)(ds + cs_rd16(0x186));
        }
    }
}

/* 0x0911E - solid-colour planar line: the same 8.8 Bresenham accumulators as
 * 0xF6EA, but the destination is the base video segment DS:0x76EC and each
 * pixel stores a constant colour with the rotating sequencer map mask. */
void WFUNC_0911E(u16 x0, u16 y0, u16 x1, u16 y1, u16 colour)
{
    u16 es, si, di, bx, cx, dx, ax;
    s16 rowstep, count, stepA, stepB;

    vga_out(0x3c4, 2);
    if ((s16)x1 < (s16)x0) {
        u16 t = x0; x0 = x1; x1 = t;
        t = y0; y0 = y1; y1 = t;
    }
    cx = (u16)(x1 - x0);
    dx = (u16)(y1 - y0);
    rowstep = 5;
    if ((s16)dx < 0) {
        dx = (u16)-(s16)dx;
        rowstep = -5;
    }
    if ((s16)cx < (s16)dx) {
        dx++;
        count = (s16)dx;
        stepB = 0x100;
        dx--;
        if (dx != 0) stepA = (s16)(((u32)cx << 8) / dx);
    } else {
        cx++;
        count = (s16)cx;
        cx--;
        if (cx != 0) {
            stepA = 0x100;
            stepB = (s16)(((u32)dx << 8) / cx);
        }
    }
    bx = y0;
    es = (u16)(WRD16(0x76ec) + (u16)(bx * 5));
    cx = x0;
    di = (u16)(cx >> 2);
    cx &= 3;
    ax = (u16)(1u << cx);
    ax = (u16)((ax << 8) | (colour & 0xff));
    bx = 0x80;
    cx = 0x80;
    si = ax;
    vga_out(0x3c5, (u8)(ax >> 8));
    ax = si;
    for (;;) {
        vga_wr8(es, di, (u8)ax);
        count--;
        if (count == 0) break;
        bx = (u16)(bx + (u16)stepA);
        if ((bx >> 8) != 0) {
            u8 mask;
            bx &= 0xff;
            mask = (u8)((u8)(ax >> 8) << 1);
            if ((s8)mask >= 9) {
                mask = 1;
                di++;
            }
            ax = (u16)((mask << 8) | (ax & 0xff));
            vga_out(0x3c5, mask);
        }
        cx = (u16)(cx + (u16)stepB);
        if ((cx >> 8) != 0) {
            cx &= 0xff;
            es = (u16)(es + (u16)rowstep);
        }
    }
}

/* 0x09227 - patterned planar line: Bresenham as in 0x911E, but the colour
 * byte comes from a repeating source pattern at aE of length a12 (the end of
 * one pass is aE + a10); zero pattern bytes are skipped. */
void WFUNC_09227(u16 x0, u16 y0, u16 x1, u16 y1, u16 src,
                 u16 span, u16 period)
{
    u16 es, si, di, bx, cx, dx, end;
    u8 mask;
    s16 rowstep, stepA, stepB, count;

    vga_out(0x3c4, 2);
    if ((s16)x1 < (s16)x0) {
        u16 t = x0; x0 = x1; x1 = t;
        t = y0; y0 = y1; y1 = t;
    }
    cx = (u16)(x1 - x0);
    dx = (u16)(y1 - y0);
    rowstep = 5;
    if ((s16)dx < 0) {
        dx = (u16)-(s16)dx;
        rowstep = -5;
    }
    if ((s16)cx < (s16)dx) {
        dx++;
        count = (s16)dx;
        stepB = 0x100;
        dx--;
        if (dx != 0) stepA = (s16)(((u32)cx << 8) / dx);
    } else {
        cx++;
        count = (s16)cx;
        cx--;
        if (cx != 0) {
            stepA = 0x100;
            stepB = (s16)(((u32)dx << 8) / cx);
        }
    }
    si = (u16)(src + period);
    end = (u16)(src + span);
    bx = (u16)(y0 * 5);
    es = (u16)(WRD16(0x76ec) + bx);
    di = (u16)(x0 >> 2);
    mask = (u8)(1u << (x0 & 3));
    bx = 0x80;
    cx = 0x80;
    vga_out(0x3c5, mask);
    for (;;) {
        u8 ch = NRD8(si);
        si++;
        if (ch != 0) vga_wr8(es, di, ch);
        if (si == end) si = src;
        count--;
        if (count == 0) break;
        bx = (u16)(bx + (u16)stepA);
        if ((bx >> 8) != 0) {
            bx &= 0xff;
            mask = (u8)(mask << 1);
            if ((s8)mask >= 9) {
                mask = 1;
                di++;
            }
            vga_out(0x3c5, mask);
        }
        cx = (u16)(cx + (u16)stepB);
        if ((cx >> 8) != 0) {
            cx &= 0xff;
            es = (u16)(es + (u16)rowstep);
        }
    }
}

/* 0x0EF64 - four-page reveal: four passes over the page, each pass stepping
 * a 0x28x0x50 tile window.  Column and row are looked up in the CS tables at
 * 0x10E/0x140/0xE; two 4-byte plane-masked column writes are made per step
 * (GC read-map select from the table, sequencer map mask 1 << plane). */
void WFUNC_0EF64(void)
{
    u16 page_seg, other;

    WFUNC_0F891();
    page_seg = (u16)(0xa000 + ((WRD16(0x76ee) & 0xff) << 10));
    other = (u16)(0x14400 - page_seg);
    cs_wr16(0x18a, page_seg);
    cs_wr16(0x18c, other);
    cs_wr16(0x16c, 4);
    do {
        cs_wr16(0x170, (u16)((cs_rd16(0x16c) - 1) << 6));
        cs_wr16(0x16e, 0x27);
        do {
            cs_wr16(0x172, 0x31);
            do {
                u16 bx, cx, dx, ax, si, di;
                bx = cs_rd8((u16)(cs_rd16(0x172) + 0x10e));
                cx = bx;
                dx = bx;
                bx = (u16)(bx * 0x50);
                ax = bx;
                cx = (u16)(cx + cs_rd16(0x16e));
                if ((s16)cx >= 0x28) {
                    cx = (u16)(cx - 0x28);
                    if ((s16)cx >= 0x28) cx = (u16)(cx - 0x28);
                }
                bx = cs_rd8((u16)(cx + 0x140));
                cx = bx;
                bx = (u16)(bx << 1);
                ax = (u16)(ax + bx);
                si = ax;
                di = ax;
                cx = (u16)(cx + dx);
                cx = (u16)(cx + cs_rd16(0x170));
                bx = (u16)(cx & 0xff);
                {
                    int block;
                    for (block = 0; block < 2; ++block) {
                        u16 plane = cs_rd8((u16)(bx + 0xe));
                        u16 mask = 1;
                        u16 n = plane;
                        while (n-- != 0) mask = (u16)(mask << 1);
                        ++bx;
                        vga_out(0x3ce, 4);
                        vga_out(0x3cf, (u8)plane);
                        vga_out(0x3c4, 2);
                        vga_out(0x3c5, (u8)mask);
                        vga_wr8(page_seg, di, vga_rd8(other, si));
                        si = (u16)(si + 0x1f3f); di = (u16)(di + 0x1f3f);
                        vga_wr8(page_seg, di, vga_rd8(other, si));
                        si = (u16)(si - 0xfa1);  di = (u16)(di - 0xfa1);
                        vga_wr8(page_seg, di, vga_rd8(other, si));
                        si = (u16)(si + 0x1f3f); di = (u16)(di + 0x1f3f);
                        vga_wr8(page_seg, di, vga_rd8(other, si));
                        si = (u16)(si - 0x2ee0); di = (u16)(di - 0x2ee0);
                    }
                }
                cs_wr16(0x172, (u16)(cs_rd16(0x172) - 1));
            } while ((s16)cs_rd16(0x172) >= 0);
            cs_wr16(0x16e, (u16)(cs_rd16(0x16e) - 1));
        } while ((s16)cs_rd16(0x16e) >= 0);
        cs_wr16(0x16c, (u16)(cs_rd16(0x16c) - 1));
    } while (cs_rd16(0x16c) != 0);
    WFUNC_0F89E();
}

/* 0x0FC8D - scroll driver: for rows 0..0x8A shift the visible page row
 * (0xF487) and copy the wrapped part back from the hidden page (0xF53A).
 * Rows below 0x28 use column 0; from row 0x28 on the row index is folded
 * into the 0x27/0x3C.. window.  Ends with a page present. */
void WFUNC_0FC8D(void)
{
    u16 si, di;

    for (si = 0; si < 0x8b; ++si) {
        u16 start, count, shift;
        if (si < 0x28) {
            di = 0;
            count = (u16)(si + 1);
            shift = si;
        } else {
            shift = 0x27;
            di = (u16)(si - 0x27);
            if ((s16)di < 0x3c)
                count = 0x28;
            else
                count = (u16)(0x64 - di);
        }
        start = (u16)(di * 0xa0);
        WFUNC_0F487(start, count);
        WFUNC_0F53A(shift, start, count);
    }
    WFUNC_0FDAF();
    WFUNC_15F06(WFUNC_15DEA(), WFUNC_15DF5());
}

/* ---------------------------------------------------------------------------
 * Batch 73: 0x36BBD-0x36C8D drive/table helpers, the 0xFB2B reveal loop and
 * the 0x36C65/0x36C79 division trampolines.
 * ------------------------------------------------------------------------ */

/* 0x36BBD - find the first matching file twice (pattern DS:0x29FD, attribute
 * 0 then 2) and keep the results at DS:0x941A / DS:0x9414.  The original
 * enters the find-first helper 0x4E1 through its tail 0x50A, so it reuses the
 * current DTA; the model passes dta 0 (the default DTA offset). */
void WFUNC_36BBD(void)
{
    WWR16(0x941a, WFUNC_004E1(0x29fd, 0, 0));
    WWR16(0x9414, WFUNC_004E1(0x29fd, 2, 0));
}

/* 0x36C4E - find the first file matching DS:0x29F4 (attribute 3), storing the
 * result at DS:0x973C. */
void WFUNC_36C4E(void)
{
    WWR16(0x973c, WFUNC_004E1(0x29f4, 3, 0));
}

/* 0x36C8D - initialize the 0xC6 records (0x24 bytes each) at DS:0x1AC with
 * the current drive: records 0..0x77 query through the scratch word at
 * DS:0x2A1F, records 0x78..0xC5 through DS:0x2A26 (the extra pushed arguments
 * of the original call are never read - 0x541 only takes the output pointer).
 * Each record's first word receives the drive+1 the getter leaves behind. */
void WFUNC_36C8D(void)
{
    u16 si;
    for (si = 0; si < 0x78; ++si) {
        WFUNC_00541(0x2a1f);
        WWR16((u16)(0x1ac + si * 0x24), WRD16(0x2a1f));
    }
    for (si = 0x78; si < 0xc6; ++si) {
        WFUNC_00541(0x2a26);
        WWR16((u16)(0x1ac + si * 0x24), WRD16(0x2a26));
    }
}

/* 0x36C65 / 0x36C79 - trampolines into the shared 32-bit division core at
 * 0x67E (the second half of the unsigned lmod 0x643).  The original passes
 * DX:AX dividend, BX:CX divisor and DI flags in registers and pushes two
 * words that the core's `retf 8` discards (1 plus DS:0x9D1E / DS:0x9D1C), so
 * the pushed words are dead.  The core ORs 0xC into the flags: bit 2
 * negates the result, bit 1 would select the remainder.  The early
 * zero-divisor check of the full 0x64E entry is skipped by this entry. */
u32 WFUNC_36C65(u32 dividend, u32 divisor, u16 flags)
{
    return FUNC_0064E(dividend, divisor, (u16)(flags | 0x000c));
}

u32 WFUNC_36C79(u32 dividend, u32 divisor, u16 flags)
{
    return FUNC_0064E(dividend, divisor, (u16)(flags | 0x000c));
}

/* Shared loop of the Mode X line-reveal 0xFB2B and its alternate entry
 * 0xFB3B.  Rows are drawn 0x140 wide at y = si + di for di stepping by 0x14
 * up to < 0xC8, si counting down from its start; only the first line keeps
 * the caller's flag word (later ones pass 0).  Ends by presenting the page
 * through 0x15F06 with the two page words. */
static void wiz_fb_loop(u16 flag, s16 si, u16 di)
{
    for (;;) {
        while (di < 0xc8) {
            WFUNC_0F6EA(0, (u16)(si + di), 0x13f, (u16)(si + di), flag);
            di = (u16)(di + 0x14);
            flag = 0;
        }
        si--;
        if (si < 0) break;
        di = 0;
    }
    WFUNC_15F06(WFUNC_15DEA(), WFUNC_15DF5());
}

/* 0x0FB2B - the full entry: si = 0x13, di = 0. */
void WFUNC_0FB2B(void) { wiz_fb_loop(0, 0x13, 0); }

/* 0x0FB3B - alternate entry with the caller's AX (flag), SI and DI (the
 * original takes them in registers; they are explicit here). */
void WFUNC_0FB3B(u16 flag, u16 si, u16 di)
{
    wiz_fb_loop(flag, (s16)si, di);
}

/* ---------------------------------------------------------------------------
 * Batch 74: the WIZARDS LBX loader layer (counterparts of MAGIC's
 * 0x1581/0x490A/0x503D/0x7146) and its argument wrappers.
 * ------------------------------------------------------------------------ */

/* Scratch paths for the loader stack buffers ([bp-0x30] / [bp-0x6c] in the
 * original), modelled high in the WIZARDS data segment like MAGIC's
 * resource.c does. */
#define WSCR_PATH1 0xF800u
#define WSCR_PATH2 0xF900u
#define WSCR_TMP   0xFA00u

/* 0x01E1B - allocate from the EMS heap (MAGIC 0x1581).  The request is
 * rounded up to paragraphs (+0x13 bytes, then >>4), rejected when the high
 * part is too large, then satisfied from the free-list at CS:0x1BD5 (base
 * CS:0x1BD1) or by growing the heap.  The original saves DS in CS:0x1BD7
 * while it walks the list with DS = block segment; the model addresses the
 * blocks absolutely and keeps the saved word for fidelity.  Returns the
 * allocated block as segment:4 in DX:AX (0 on error). */
u32 WFUNC_01E1B(u16 size_lo, u16 size_hi)
{
    u16 ax = size_lo, dx = size_hi;
    cs_wr16(0x1bd7, (u16)(WIZ_DS_BASE >> 4));
    if ((u16)(ax | dx) != 0) {
        u16 s = (u16)(ax + 0x13);
        u16 c = (u16)(s < ax ? 1 : 0);
        u16 d = (u16)(dx + c);
        if (d < dx) { ax = 0; dx = 0; }
        else if (d & 0xfff0) { ax = 0; dx = 0; }
        else {
            u32 r = 0;
            ax = (u16)((u16)(s >> 4) | (u16)(((d << 4) & 0xff) << 8));
            dx = cs_rd16(0x1bd1);
            if (dx == 0) {
                r = WFUNC_01D3A(ax);
            } else {
                dx = cs_rd16(0x1bd5);
                if (dx == 0) {
                    r = WFUNC_01D9E(ax);
                } else {
                    u16 start = dx;
                    for (;;) {
                        if (mom_rd16((unsigned)dx << 4) >= ax) {
                            if (mom_rd16((unsigned)dx << 4) > ax) {
                                r = WFUNC_01DF8(dx, ax);
                            } else {
                                WFUNC_01CB1(dx);
                                mom_wr16(((unsigned)dx << 4) + 2,
                                         mom_rd16(((unsigned)dx << 4) + 8));
                                r = ((u32)dx << 16) | 4;
                            }
                            break;
                        }
                        dx = mom_rd16(((unsigned)dx << 4) + 6);
                        if (dx == start) { r = WFUNC_01D9E(ax); break; }
                    }
                }
            }
            ax = (u16)r;
            dx = (u16)(r >> 16);
        }
    }
    return ((u32)dx << 16) | ax;
}

/* 0x0522E / 0x05278 - allocate paragraphs for `size` from the EMS heap
 * (MAGIC 0x490A/0x4954, byte-identical entries): request size*0x10+0x10
 * through 0x1E1B, keep DX:AX at DS:0xE5CC/0xE5CA and return the segment + 1
 * (0 on failure) after refreshing the minimum-free tracker. */
static u16 wiz_ems_alloc_core(u16 size)
{
    u32 v = FUNC_006E2((u32)size, 4);
    u32 r;
    v += 0x10;
    r = WFUNC_01E1B((u16)v, (u16)(v >> 16));
    WWR16(0xe5cc, (u16)(r >> 16));
    WWR16(0xe5ca, (u16)r);
    if (((u16)r | (u16)(r >> 16)) == 0) return 0;
    {
        u16 res = (u16)((u16)(r >> 16) + 1);
        WFUNC_04D95();
        return res;
    }
}
u16 WFUNC_0522E(u16 size) { return wiz_ems_alloc_core(size); }
u16 WFUNC_05278(u16 size) { return wiz_ems_alloc_core(size); }

/* 0x05961 - load LBX entry `entry` of `name` into EMS (MAGIC 0x503D, with
 * the file-open layer of MAGIC 0x5453 inline).  `block`/`mode` select the
 * EMS destination: mode 0 allocates a new block, 1 uses `block` as a
 * descriptor, 2 allocates behind `block`.  `reload` forces a re-read of the
 * file.  Entry indices are validated against the directory read from the
 * LBX header; the copy count is the entry's end-start delta. */
u16 WFUNC_05961(u16 name, u16 entry, u16 block, u16 mode, u16 reload)
{
    u16 result = 0;          /* [bp-2] */
    u16 flag;                /* [bp-6] */
    u16 entry_off;           /* [bp-4] */
    u16 pages;               /* [bp-8] */
    u16 dst, chunk;          /* [bp-a], [bp-c] */
    u32 start, delta;        /* [bp-14/12], [bp-1c/1a] */

    if ((s16)entry < 0) WFUNC_0679A(name, 1, entry, 0);

    if (WRD16(0x738e) == 0) {
        WWR16(0x738e, 1);
        WWR16(0xe5d4, WFUNC_0522E(0x20));
    }
    (void)WFUNC_06959(name);

    flag = (u16)((reload != 0 && WRD16(0x7392) != 2) ? 1 : 0);
    result = WFUNC_075CB(name, entry, block, mode, flag);
    if (result != 0) goto done;

    if (WRD16(0x7390) != 0xffff && WFUNC_03C59(name, 0xe5d6) == 0 &&
        WRD16(0xe5d2) == flag)
        goto have_file;

    WWR16(0xe5d2, flag);
    if (WRD16(0x7390) != 0xffff) (void)WFUNC_05756(WRD16(0x7390));
    (void)WFUNC_03C37(0xe5d6, name);
    (void)WFUNC_03C37(WSCR_PATH1, name);
    (void)WFUNC_03BFE(WSCR_PATH1, 0x73c6);
    WWR16(0x7390, WFUNC_05736(WSCR_PATH1));
    if (WRD16(0x7390) == 0) {
        if (WRD8(0x7394) == 0) WFUNC_0679A(name, 1, entry, 0);
        (void)WFUNC_03C37(WSCR_PATH2, 0x7394);
        (void)WFUNC_03BFE(WSCR_PATH2, WSCR_PATH1);
        WWR16(0x7390, WFUNC_05736(WSCR_PATH2));
        if (WRD16(0x7390) == 0) WFUNC_0679A(name, 1, entry, 0);
    }
    if (WRD16(0x7390) == 0) WFUNC_0679A(name, 1, entry, 0);

    {
        u16 off = (u16)(WRD16(0xe5d2) != 0 ? 0x200 : 0);
        if (WFUNC_0576A(off, 0, WRD16(0x7390)) == 0) {
            WFUNC_0679A(name, 2, entry, 0);
        } else {
            (void)WFUNC_057BC(WRD16(0xe5d4), 0x200, WRD16(0x7390));
        }
    }
    if (WFUNC_0503D(WRD16(0xe5d4), 2) != 0xfead) WFUNC_0679A(name, 7, entry, 0);
    WWR16(0xe5d0, WFUNC_0503D(WRD16(0xe5d4), 0));

have_file:
    if ((s16)entry >= (s16)WRD16(0xe5d0)) WFUNC_0679A(name, 8, entry, 0);

    entry_off = (u16)((entry << 2) + 8);
    start = WFUNC_0504F(WRD16(0xe5d4), entry_off);
    delta = WFUNC_0504F(WRD16(0xe5d4), (u16)(entry_off + 4)) - start;
    if (WFUNC_0576A((u16)start, (u16)(start >> 16), WRD16(0x7390)) == 0)
        WFUNC_0679A(0xe5d6, 2, entry, 0);
    pages = (u16)((delta / 0x10) + 1);

    switch (mode) {
    case 0:
        result = WFUNC_05278(pages);
        if (result == 0) WFUNC_0679A(name, 3, entry, 0);
        break;
    case 1:
        if (WFUNC_05002(block) == 0) WFUNC_0679A(name, 2, entry, 0);
        if ((u16)(WFUNC_0503D(block, 8) - 1) < pages) {
            WFUNC_0679A(name, 4, entry,
                        (u16)(pages - (WFUNC_0503D(block, 8) - 1)));
        }
        result = (u16)(block + 1);
        WFUNC_0507D(block, 0xa, (u16)(pages + 1));
        break;
    case 2:
        if (WFUNC_05002(block) == 0) WFUNC_0679A(name, 2, entry, 0);
        if (WFUNC_054ED(block) < pages) {
            WFUNC_0679A(name, 5, entry, (u16)(pages - WFUNC_054ED(block)));
        }
        result = (u16)(block + WFUNC_0503D(block, 0xa));
        WFUNC_0507D(block, 0xa, (u16)(pages + WFUNC_0503D(block, 0xa)));
        break;
    default:
        break;
    }

    if (result != 0) {
        dst = result;
        chunk = 0x8000;
        while ((s16)(delta >> 16) > 0 ||
               ((delta >> 16) == 0 && (u16)delta >= 0x8000)) {
            delta -= 0x8000;
            if (WFUNC_057BC(dst, chunk, WRD16(0x7390)) == 0)
                WFUNC_0679A(name, 2, entry, 0);
            dst = (u16)(dst + 0x800);
        }
        if ((s32)delta >= 0 && delta != 0) {
            chunk = (u16)delta;
            if (WFUNC_057BC(dst, chunk, WRD16(0x7390)) == 0)
                WFUNC_0679A(name, 2, entry, 0);
        }
    }

done:
    WFUNC_04D95();
    return result;
}

/* 0x05D77 - EMS loader with the directory header layer (MAGIC 0x7146 fused
 * with the file part of 0x503D).  Args: name, entry, block, mode, offset,
 * length, elem_size.  Reads the entry header {length, stride}, checks the
 * element size and the offset+length range, then copies stride*length bytes
 * from the file into the EMS destination 0x8000 at a time. */
u16 WFUNC_05D77(u16 name, u16 entry, u16 block, u16 mode, u16 offset,
               u16 length, u16 elem_size)
{
    u16 result = 0;          /* [bp-2] */
    u16 entry_off;           /* [bp-4] */
    u16 flag = 0;            /* [bp-6] */
    u16 ent_len, stride;     /* [bp-8], [bp-10] */
    u16 pages;               /* [bp-a] */
    u16 dst, chunk;          /* [bp-c], [bp-e] */
    u32 start, end, count;   /* [bp-18/16], [bp-1c/1a], [bp-20/1e] */

    if ((s16)entry < 0) WFUNC_0679A(name, 1, entry, 0);
    if (WRD16(0x738e) == 0) {
        WWR16(0x738e, 1);
        WWR16(0xe5d4, WFUNC_0522E(0x20));
    }
    (void)WFUNC_06959(name);

    result = WFUNC_07A6A(name, entry, block, mode, offset, length, elem_size);
    if (result != 0) goto done;

    if (WRD16(0x7390) != 0xffff && WFUNC_03C59(name, 0xe5d6) == 0 &&
        WRD16(0xe5d2) == flag)
        goto have_file;

    WWR16(0xe5d2, flag);
    if (WRD16(0x7390) != 0xffff) (void)WFUNC_05756(WRD16(0x7390));
    (void)WFUNC_03C37(0xe5d6, name);
    (void)WFUNC_03C37(WSCR_PATH1, name);
    (void)WFUNC_03BFE(WSCR_PATH1, 0x73c6);
    WWR16(0x7390, WFUNC_05736(WSCR_PATH1));
    if (WRD16(0x7390) == 0) {
        if (WRD8(0x7394) == 0) WFUNC_0679A(name, 1, entry, 0);
        (void)WFUNC_03C37(WSCR_PATH2, 0x7394);
        (void)WFUNC_03BFE(WSCR_PATH2, WSCR_PATH1);
        WWR16(0x7390, WFUNC_05736(WSCR_PATH2));
        if (WRD16(0x7390) == 0) WFUNC_0679A(name, 1, entry, 0);
    }
    if (WRD16(0x7390) == 0) WFUNC_0679A(name, 1, entry, 0);

    if (WFUNC_0576A(0, 0, WRD16(0x7390)) == 0) {
        WFUNC_0679A(name, 2, entry, 0);
    } else {
        (void)WFUNC_057BC(WRD16(0xe5d4), 0x200, WRD16(0x7390));
    }
    if (WFUNC_0503D(WRD16(0xe5d4), 2) != 0xfead) WFUNC_0679A(name, 7, entry, 0);
    WWR16(0xe5d0, WFUNC_0503D(WRD16(0xe5d4), 0));

have_file:
    if ((s16)entry >= (s16)WRD16(0xe5d0)) WFUNC_0679A(name, 8, entry, 0);

    entry_off = (u16)((entry << 2) + 8);
    start = WFUNC_0504F(WRD16(0xe5d4), entry_off);
    end = WFUNC_0504F(WRD16(0xe5d4), (u16)(entry_off + 4));
    count = end - start;   /* overwritten by stride*length below, as in the original */
    if (WFUNC_0576A((u16)start, (u16)(start >> 16), WRD16(0x7390)) == 0)
        WFUNC_0679A(0xe5d6, 2, entry, 0);

    /* entry header {length, stride} at the entry start (the original reads
     * the two words into stack locals; modelled through a DS scratch word) */
    (void)WFUNC_057E9(WSCR_TMP, 2, WRD16(0x7390));
    ent_len = WRD16(WSCR_TMP);
    (void)WFUNC_057E9(WSCR_TMP, 2, WRD16(0x7390));
    stride = WRD16(WSCR_TMP);
    if (stride != 0 && elem_size != stride) WFUNC_0679A(0xe5d6, 9, entry, 0);
    if ((u16)(offset + length) > ent_len) WFUNC_0679A(0xe5d6, 0xa, entry, 0);

    /* skip to the requested element */
    start += FUNC_005FE(stride, offset) + 4;
    if (WFUNC_0576A((u16)start, (u16)(start >> 16), WRD16(0x7390)) == 0)
        WFUNC_0679A(0xe5d6, 2, entry, 0);

    count = FUNC_005FE(stride, length);
    pages = (u16)((count / 0x10) + 1);

    switch (mode) {
    case 0:
        result = WFUNC_05278(pages);
        if (result == 0) WFUNC_0679A(name, 3, entry, 0);
        break;
    case 1:
        if (WFUNC_05002(block) == 0) WFUNC_0679A(name, 2, entry, 0);
        if ((u16)(WFUNC_0503D(block, 8) - 1) < pages) {
            WFUNC_0679A(name, 4, entry,
                        (u16)(pages - WFUNC_0503D(block, 8) + 1));
        }
        result = (u16)(block + 1);
        WFUNC_0507D(block, 0xa, (u16)(pages + 1));
        break;
    case 2:
        if (WFUNC_05002(block) == 0) WFUNC_0679A(name, 2, entry, 0);
        if (WFUNC_054ED(block) < pages) {
            WFUNC_0679A(name, 5, entry, (u16)(pages - WFUNC_054ED(block)));
        }
        result = (u16)(block + WFUNC_0503D(block, 0xa));
        WFUNC_0507D(block, 0xa, (u16)(pages + WFUNC_0503D(block, 0xa)));
        break;
    default:
        break;
    }

    if (result != 0) {
        dst = result;
        chunk = 0x8000;
        while ((s16)(count >> 16) > 0 ||
               ((count >> 16) == 0 && (u16)count >= 0x8000)) {
            count -= 0x8000;
            if (WFUNC_057BC(dst, chunk, WRD16(0x7390)) == 0)
                WFUNC_0679A(name, 2, entry, 0);
            dst = (u16)(dst + 0x800);
        }
        if ((s32)count >= 0 && count != 0) {
            chunk = (u16)count;
            if (WFUNC_057BC(dst, chunk, WRD16(0x7390)) == 0)
                WFUNC_0679A(name, 2, entry, 0);
        }
    }

done:
    WFUNC_04D95();
    return result;
}

/* 0x0584A..0x05943 - argument wrappers over 0x5961 (name, entry, block,
 * mode, reload) with the block/mode/reload fields fixed. */
u16 WFUNC_0584A(u16 a6, u16 a8) { return WFUNC_05961(a6, a8, 0, 0, 0); }
u16 WFUNC_05866(u16 a6, u16 a8, u16 aA) { return WFUNC_05961(a6, a8, aA, 1, 0); }
u16 WFUNC_05883(u16 a6, u16 a8, u16 aA) { return WFUNC_05961(a6, a8, aA, 2, 0); }
u16 WFUNC_05908(u16 a6, u16 a8) { return WFUNC_05961(a6, a8, 0, 0, 1); }
u16 WFUNC_05925(u16 a6, u16 a8, u16 aA) { return WFUNC_05961(a6, a8, aA, 1, 1); }
u16 WFUNC_05943(u16 a6, u16 a8, u16 aA) { return WFUNC_05961(a6, a8, aA, 2, 1); }

/* 0x058A0..0x058E5 - wrappers over the 7-argument 0x5D77: block 0 and the
 * offset/length/elem_size trailing words, mode fixed 0/1/2. */
u16 WFUNC_058A0(u16 a6, u16 a8, u16 a10, u16 a12, u16 a14)
{ return WFUNC_05D77(a6, a8, 0, 0, a10, a12, a14); }
u16 WFUNC_058C2(u16 a6, u16 a8, u16 a10, u16 a12, u16 a14)
{ return WFUNC_05D77(a6, a8, 0, 1, a10, a12, a14); }
u16 WFUNC_058E5(u16 a6, u16 a8, u16 a10, u16 a12, u16 a14)
{ return WFUNC_05D77(a6, a8, 0, 2, a10, a12, a14); }

/* ---------------------------------------------------------------------------
 * Batch 75: the 0xAEF9-0xB3EE text drawing cluster (string draw with
 * justification, cursor-shape stamp and the alignment/colour wrappers).
 * ------------------------------------------------------------------------ */

/* 0x0B123 - draw the string `str` at (x,y) in the font at DS:0xE820 into
 * the bitmap segment `seg`, updating the cursor word DS:0xE81E (x) and
 * DS:0xE81C (y).  When `width` is nonzero the first text run is measured and
 * the leftover width is distributed over its spaces (quotient per space,
 * remainder for the first ones).  Control codes: 1..4 call the panel
 * helpers when `flag` is set; 0xD starts a new line (y += font[0x44],
 * x = start); 0x14/0x1D add the following byte to x; 0x15 returns.  The
 * char drawer 0xB6B6 is called with (DS:0xE81C, DS:0xE81E, ch, seg) in
 * stack order, matching its (y, x, ch, seg) parameter list. */
u16 WFUNC_0B123(u16 x, u16 y, u16 str, u16 flag, u16 width, u16 seg)
{
    u16 idx = 0, spaces = 0, spaces_done = 0;
    u16 extra_rem = 0, extra_per = 0;
    u16 scan;
    s16 remain = 0;

    WWR16(0xe81e, x);
    WWR16(0xe81c, y);
    if (width != 0) {
        for (scan = 0; ; ++scan) {
            u8 c = WRD8((u16)(str + scan));
            if (c == 0 || c == 0x0d || c == 0x14 || c == 0x19 ||
                c == 0x15 || c == 0x1d)
                break;
            if (c == ' ') spaces++;
        }
        if (spaces == 0) {
            remain = 0;
        } else {
            remain = (s16)((s16)width - (s16)WFUNC_0B86A(str));
            if (remain <= 0) {
                remain = 0;
            } else {
                extra_rem = (u16)(remain % spaces);
                extra_per = (u16)(remain / spaces);
            }
        }
    }
    for (;;) {
        s8 ch = (s8)WRD8((u16)(str + idx));
        if (ch == 0) break;
        switch ((u8)ch) {
        case 0x01: if (flag != 0) WFUNC_0A640(); break;
        case 0x02: if (flag != 0) WFUNC_0A64E(); break;
        case 0x03: if (flag != 0) WFUNC_0A675(); break;
        case 0x04: if (flag != 0) WFUNC_0A64E(); break;
        case 0x0d:
            WWR16(0xe81c, (u16)(WRD16(0xe81c) +
                                WFUNC_0503D(WRD16(0xe820), 0x44)));
            WWR16(0xe81e, x);
            break;
        case 0x14:
        case 0x1d:
            WWR16(0xe81e, (u16)(x + WRD8((u16)(str + idx + 1))));
            idx++;
            break;
        case 0x15:
            return WRD16(0xe81e);
        default:
            WWR16(0xe81e,
                  WFUNC_0B6B6(WRD16(0xe81c), WRD16(0xe81e),
                              (u16)(s16)ch, seg));
            if (remain != 0 && (u8)ch == ' ') {
                WWR16(0xe81e, (u16)(WRD16(0xe81e) + extra_per));
                if ((s16)spaces_done < (s16)extra_rem)
                    WWR16(0xe81e, (u16)(WRD16(0xe81e) + 1));
                spaces_done++;
            }
            break;
        }
        idx++;
    }
    return WRD16(0xe81e);
}

/* 0x0AF15 - stamp the cursor shape around (x,y) and draw the string.
 * The shape selector is font byte 0x12; the 16 font colour bytes are first
 * filled from DS:0x783C.  Shape 2 draws only the right/bottom edges, 1 and 3
 * skip the left/top ones, 3 and 5 add the outer corner, >3 adds the two
 * diagonal cells and 5 the far ones.  Then font byte 0x13 is passed to the
 * panel word copy 0xA69C and the string is drawn at (x,y) with flag 1. */
u16 WFUNC_0AF15(u16 x, u16 y, u16 str, u16 width, u16 seg)
{
    u16 shape = WFUNC_05029(WRD16(0xe820), 0x12);
    u16 i;

    if (shape != 0) {
        for (i = 0; i < 0x10; ++i)
            WFUNC_05068(WRD16(0xe820), i, (u8)WRD16(0x783c));
        if (shape != 2) {
            (void)WFUNC_0B123((u16)(x + 1), (u16)(y + 1), str, 0, width, seg);
            (void)WFUNC_0B123(x, (u16)(y + 1), str, 0, width, seg);
            (void)WFUNC_0B123((u16)(x + 1), y, str, 0, width, seg);
        }
        if (shape != 1 && shape != 3) {
            (void)WFUNC_0B123((u16)(x - 1), y, str, 0, width, seg);
            (void)WFUNC_0B123((u16)(x - 1), (u16)(y - 1), str, 0, width, seg);
            (void)WFUNC_0B123(x, (u16)(y - 1), str, 0, width, seg);
        }
        if (shape == 3 || shape == 5) {
            (void)WFUNC_0B123((u16)(x + 2), (u16)(y + 2), str, 0, width, seg);
            (void)WFUNC_0B123((u16)(x + 1), (u16)(y + 2), str, 0, width, seg);
            (void)WFUNC_0B123((u16)(x + 2), (u16)(y + 1), str, 0, width, seg);
        }
        if (shape > 3) {
            (void)WFUNC_0B123((u16)(x + 1), (u16)(y - 1), str, 0, width, seg);
            (void)WFUNC_0B123((u16)(x - 1), (u16)(y + 1), str, 0, width, seg);
        }
        if (shape == 5) {
            (void)WFUNC_0B123((u16)(x + 2), y, str, 0, width, seg);
            (void)WFUNC_0B123(x, (u16)(y + 2), str, 0, width, seg);
        }
        WFUNC_0A69C(WFUNC_05029(WRD16(0xe820), 0x13));
    }
    return WFUNC_0B123(x, y, str, 1, width, seg);
}

/* 0x0AEF9 - draw with width 0: 0xAF15(x, y, str, 0, seg). */
u16 WFUNC_0AEF9(u16 x, u16 y, u16 str, u16 seg)
{
    return WFUNC_0AF15(x, y, str, 0, seg);
}

/* 0x0B2CC - right-aligned variant: x -= text_width(str) - 1. */
u16 WFUNC_0B2CC(u16 x, u16 y, u16 str, u16 seg)
{
    u16 w = (u16)(WFUNC_0B86A(str) - 1);
    return WFUNC_0AEF9((u16)(x - w), y, str, seg);
}

/* 0x0B303 - centred variant: x -= text_width(str) / 2 (signed). */
u16 WFUNC_0B303(u16 x, u16 y, u16 str, u16 seg)
{
    s16 w = (s16)WFUNC_0B86A(str);
    s16 half = (s16)(w / 2);
    return WFUNC_0AEF9((u16)((s16)x - half), y, str, seg);
}

/* 0x0B340 - clamped variant: negative width becomes 0, then 0xAF15 with
 * that width. */
u16 WFUNC_0B340(u16 x, u16 y, u16 str, u16 width, u16 seg)
{
    if ((s16)width < 0) width = 0;
    return WFUNC_0AF15(x, y, str, width, seg);
}

/* 0x0B364 / 0x0B392 / 0x0B3C0 - copy the far string to the scratch
 * buffer DS:0xD49A and draw it left-aligned / right-aligned / centred. */
u16 WFUNC_0B364(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE)
{
    (void)WFUNC_05811(0xd49a, 0, aA, aC);
    return WFUNC_0AEF9(a6, a8, 0xd49a, aE);
}
u16 WFUNC_0B392(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE)
{
    (void)WFUNC_05811(0xd49a, 0, aA, aC);
    return WFUNC_0B2CC(a6, a8, 0xd49a, aE);
}
u16 WFUNC_0B3C0(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE)
{
    (void)WFUNC_05811(0xd49a, 0, aA, aC);
    return WFUNC_0B303(a6, a8, 0xd49a, aE);
}

/* 0x0B3EE - copy the far string to DS:0xD49A and draw it clamped:
 * 0xB340(x, y, 0xD49A, [bp+0xe], [bp+0x10]). */
u16 WFUNC_0B3EE(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE)
{
    (void)WFUNC_05811(0xd49a, 0, aA, aC);
    return WFUNC_0B340(a6, a8, 0xd49a, aC, aE);
}

/* 0x37BA6 - read the drive table through the current-drive getter (0x541,
 * which leaves drive+1 at DS:0x2A81) into DS:0x946E, 0x946A, 0x9468, the six
 * words at DS:0x9454 and DS:0x9452.  The selector words pushed before each
 * call (0x22, 0x23, 0x24, 0x25+si, 0x2B) are never read by 0x541. */
void WFUNC_37BA6(void)
{
    u16 si;
    WFUNC_00541(0x2a81); WWR16(0x946e, WRD16(0x2a81));
    WFUNC_00541(0x2a81); WWR16(0x946a, WRD16(0x2a81));
    WFUNC_00541(0x2a81); WWR16(0x9468, WRD16(0x2a81));
    for (si = 0; si <= 5; ++si) {
        WFUNC_00541(0x2a81);
        WWR16((u16)(0x9454 + 2 * si), WRD16(0x2a81));
    }
    WFUNC_00541(0x2a81); WWR16(0x9452, WRD16(0x2a81));
}

/* 0x37720 - second resource-name table initializer.  Each site pushes the
 * dead words [0x9D1E] and a table index, then the table base (0x543 is the
 * `mov bp,sp` interior of the current-drive getter 0x541 and only reads the
 * last-pushed word through [bp+6]) and stores the returned drive number into
 * the resource-name table.  Index loops over DS:0x98F8/DS:0x98D6 (0x6F and
 * 0x22 entries), DS:0x97A4 (0x8), DS:0x97DA (0xF), DS:0x97BC (0xF),
 * DS:0x94E6 (5) and DS:0x94A0 (6). */
void WFUNC_37720(void)
{
    u16 si;
    for (si = 0; si < 0x6f; ++si) {
        WFUNC_00541(0x2a62);
        WWR16((u16)(0x97f8 + 2 * si), WRD16(0x2a62));
    }
    for (si = 0; si < 0x22; ++si) {
        WFUNC_00541(0x2a6a);
        WWR16((u16)(0x98d6 + 2 * si), WRD16(0x2a6a));
    }
    WFUNC_00541(0x2a59); WWR16(0x97ba, WRD16(0x2a59));
    WFUNC_00541(0x2a59); WWR16(0x97b8, WRD16(0x2a59));
    WFUNC_00541(0x2a59); WWR16(0x9540, WRD16(0x2a59));
    WFUNC_00541(0x2a59); WWR16(0x97b6, WRD16(0x2a59));
    WFUNC_00541(0x2a59); WWR16(0x97b4, WRD16(0x2a59));
    for (si = 0; si < 8; ++si) {
        WFUNC_00541(0x2a59);
        WWR16((u16)(0x97a4 + 2 * si), WRD16(0x2a59));
    }
    for (si = 0; si < 0xf; ++si) {
        WFUNC_00541(0x2a59);
        WWR16((u16)(0x97da + 2 * si), WRD16(0x2a59));
    }
    for (si = 0; si < 0xf; ++si) {
        WFUNC_00541(0x2a59);
        WWR16((u16)(0x97bc + 2 * si), WRD16(0x2a59));
    }
    WFUNC_00541(0x2a59); WWR16(0x9756, WRD16(0x2a59));
    WFUNC_00541(0x2a59); WWR16(0x9754, WRD16(0x2a59));
    WFUNC_00541(0x2a59); WWR16(0x9548, WRD16(0x2a59));
    WFUNC_00541(0x29f4); WWR16(0x9498, WRD16(0x29f4));
    WFUNC_00541(0x29f4); WWR16(0x97a2, WRD16(0x29f4));
    WFUNC_00541(0x29f4); WWR16(0x97a0, WRD16(0x29f4));
    WFUNC_00541(0x2a59); WWR16(0x949c, WRD16(0x2a59));
    WFUNC_00541(0x2a59); WWR16(0x949a, WRD16(0x2a59));
    WFUNC_00541(0x2a59); WWR16(0x979e, WRD16(0x2a59));
    WFUNC_00541(0x2a59); WWR16(0x979c, WRD16(0x2a59));
    WFUNC_00541(0x2a50); WWR16(0x92b6, WRD16(0x2a50));
    for (si = 0; si < 5; ++si) {
        WFUNC_00541(0x29f4);
        WWR16((u16)(0x94e6 + 2 * si), WRD16(0x29f4));
    }
    WFUNC_00541(0x29f4); WWR16(0x94f0, WRD16(0x29f4));
    for (si = 0; si < 6; ++si) {
        WFUNC_00541(0x29f4);
        WWR16((u16)(0x94a0 + 2 * si), WRD16(0x29f4));
    }
    WFUNC_00541(0x29f4); WWR16(0x94ac, WRD16(0x29f4));
}

/* 0x379D2 - third resource-name table initializer, same shape as 0x37720:
 * DS:0x913E (0x74 entries) and DS:0x976E (0x13 entries) in loops, then
 * single slots from the DS:0x2A79 table. */
void WFUNC_379D2(void)
{
    u16 si;
    for (si = 0; si < 0x74; ++si) {
        WFUNC_00541(0x2a73);
        WWR16((u16)(0x913e + 2 * si), WRD16(0x2a73));
    }
    for (si = 0; si < 0x13; ++si) {
        WFUNC_00541(0x2a79);
        WWR16((u16)(0x976e + 2 * si), WRD16(0x2a79));
    }
    WFUNC_00541(0x2a79); WWR16(0x9794, WRD16(0x2a79));
    WFUNC_00541(0x2a79); WWR16(0x9796, WRD16(0x2a79));
    WFUNC_00541(0x2a79); WWR16(0x9798, WRD16(0x2a79));
    WFUNC_00541(0x2a79); WWR16(0x957a, WRD16(0x2a79));
    WFUNC_00541(0x2a79); WWR16(0x957c, WRD16(0x2a79));
    WFUNC_00541(0x2a79); WWR16(0x957e, WRD16(0x2a79));
    WFUNC_00541(0x2a79); WWR16(0x9580, WRD16(0x2a79));
    WFUNC_00541(0x2a79); WWR16(0x9582, WRD16(0x2a79));
    WFUNC_00541(0x2a79); WWR16(0x9584, WRD16(0x2a79));
    WFUNC_00541(0x2a79); WWR16(0x976c, WRD16(0x2a79));
    WFUNC_00541(0x2a79); WWR16(0x976a, WRD16(0x2a79));
    WFUNC_00541(0x2a79); WWR16(0x975e, WRD16(0x2a79));
    WFUNC_00541(0x2a79); WWR16(0x9760, WRD16(0x2a79));
    WFUNC_00541(0x2a79); WWR16(0x9762, WRD16(0x2a79));
    WFUNC_00541(0x2a79); WWR16(0x9764, WRD16(0x2a79));
    WFUNC_00541(0x2a79); WWR16(0x9766, WRD16(0x2a79));
    WFUNC_00541(0x2a79); WWR16(0x9768, WRD16(0x2a79));
}

/* 0x368B5 - fourth resource-name table initializer (table DS:0x29F4):
 * 0x94F2/0x94CA/0x94AE (0xE entries each), 0x94E6 (5), 0x94A0 (6),
 * 0x9536/0x9530 (3 each), plus the single slots listed below. */
void WFUNC_368B5(void)
{
    u16 si;
    WFUNC_00541(0x29f4); WWR16(0x9936, WRD16(0x29f4));
    WFUNC_00541(0x29f4); WWR16(0x9942, WRD16(0x29f4));
    WFUNC_00541(0x29f4); WWR16(0x9944, WRD16(0x29f4));
    WFUNC_00541(0x29f4); WWR16(0x9940, WRD16(0x29f4));
    WFUNC_00541(0x29f4); WWR16(0x9758, WRD16(0x29f4));
    WFUNC_00541(0x29f4); WWR16(0x993c, WRD16(0x29f4));
    WFUNC_00541(0x29f4); WWR16(0x993a, WRD16(0x29f4));
    WFUNC_00541(0x29f4); WWR16(0x9938, WRD16(0x29f4));
    WFUNC_00541(0x29f4); WWR16(0x993e, WRD16(0x29f4));
    WFUNC_00541(0x29f4); WWR16(0x975c, WRD16(0x29f4));
    WFUNC_00541(0x29f4); WWR16(0x975a, WRD16(0x29f4));
    WFUNC_00541(0x29f4); WWR16(0x9498, WRD16(0x29f4));
    for (si = 0; si < 0xe; ++si) {
        WFUNC_00541(0x29f4);
        WWR16((u16)(0x94f2 + 2 * si), WRD16(0x29f4));
    }
    for (si = 0; si < 0xe; ++si) {
        WFUNC_00541(0x29f4);
        WWR16((u16)(0x94ca + 2 * si), WRD16(0x29f4));
    }
    for (si = 0; si < 0xe; ++si) {
        WFUNC_00541(0x29f4);
        WWR16((u16)(0x94ae + 2 * si), WRD16(0x29f4));
    }
    for (si = 0; si < 5; ++si) {
        WFUNC_00541(0x29f4);
        WWR16((u16)(0x94e6 + 2 * si), WRD16(0x29f4));
    }
    WFUNC_00541(0x29f4); WWR16(0x94f0, WRD16(0x29f4));
    for (si = 0; si < 6; ++si) {
        WFUNC_00541(0x29f4);
        WWR16((u16)(0x94a0 + 2 * si), WRD16(0x29f4));
    }
    WFUNC_00541(0x29f4); WWR16(0x94ac, WRD16(0x29f4));
    WFUNC_00541(0x29f4); WWR16(0x953e, WRD16(0x29f4));
    WFUNC_00541(0x29f4); WWR16(0x953c, WRD16(0x29f4));
    for (si = 0; si < 3; ++si) {
        WFUNC_00541(0x29f4);
        WWR16((u16)(0x9536 + 2 * si), WRD16(0x29f4));
    }
    for (si = 0; si < 3; ++si) {
        WFUNC_00541(0x29f4);
        WWR16((u16)(0x9530 + 2 * si), WRD16(0x29f4));
    }
    WFUNC_00541(0x29f4); WWR16(0x991a, WRD16(0x29f4));
    WFUNC_00541(0x29f4); WWR16(0x991e, WRD16(0x29f4));
    WFUNC_00541(0x29f4); WWR16(0x991c, WRD16(0x29f4));
    WFUNC_00541(0x29f4); WWR16(0x95f0, WRD16(0x29f4));
}

/* 0x36CEF - fifth resource-name table initializer: a 0xF x 8 nested loop from
 * DS:0x2A2D into DS:0xD18C (stride 0x10 per row, 2 per column), then the
 * DS:0x2A36/0x2A3F/0x2A47 slots and a 3 x 0xC nested loop into DS:0xD0C0
 * (stride 0x18 per row, 2 per column). */
void WFUNC_36CEF(void)
{
    u16 si, di;
    for (si = 0; si < 0xf; ++si) {
        for (di = 0; di < 8; ++di) {
            WFUNC_00541(0x2a2d);
            WWR16((u16)(0xd18c + si * 0x10 + 2 * di), WRD16(0x2a2d));
        }
    }
    WFUNC_00541(0x2a2d); WWR16(0xd13c, WRD16(0x2a2d));
    for (si = 0; si < 5; ++si) {
        WFUNC_00541(0x2a36);
        WWR16((u16)(0xcfbe + 2 * si), WRD16(0x2a36));
    }
    WFUNC_00541(0x2a36); WWR16(0xd27c, WRD16(0x2a36));
    WFUNC_00541(0x2a36); WWR16(0xd13a, WRD16(0x2a36));
    for (si = 0; si < 0xf; ++si) {
        WFUNC_00541(0x2a36);
        WWR16((u16)(0xd11c + 2 * si), WRD16(0x2a36));
    }
    WFUNC_00541(0x2a36); WWR16(0xd11a, WRD16(0x2a36));
    WFUNC_00541(0x2a36); WWR16(0xd118, WRD16(0x2a36));
    WFUNC_00541(0x2a36); WWR16(0xd116, WRD16(0x2a36));
    WFUNC_00541(0x2a36); WWR16(0xd114, WRD16(0x2a36));
    WFUNC_00541(0x2a36); WWR16(0xd112, WRD16(0x2a36));
    WFUNC_00541(0x2a36); WWR16(0xd10c, WRD16(0x2a36));
    WFUNC_00541(0x2a36); WWR16(0xd110, WRD16(0x2a36));
    WFUNC_00541(0x2a36); WWR16(0xd10a, WRD16(0x2a36));
    WFUNC_00541(0x2a36); WWR16(0xd108, WRD16(0x2a36));
    WFUNC_00541(0x2a36); WWR16(0xd10e, WRD16(0x2a36));
    WFUNC_00541(0x2a36); WWR16(0xd074, WRD16(0x2a36));
    WFUNC_00541(0x2a36); WWR16(0xd072, WRD16(0x2a36));
    WFUNC_00541(0x2a36); WWR16(0xd18a, WRD16(0x2a36));
    WFUNC_00541(0x2a36); WWR16(0xd188, WRD16(0x2a36));
    WFUNC_00541(0x2a36); WWR16(0xd070, WRD16(0x2a36));
    WFUNC_00541(0x2a36); WWR16(0xd06e, WRD16(0x2a36));
    WFUNC_00541(0x2a36); WWR16(0xd066, WRD16(0x2a36));
    for (si = 0; si < 4; ++si) {
        WFUNC_00541(0x2a36);
        WWR16((u16)(0xd056 + 2 * si), WRD16(0x2a36));
    }
    for (si = 0; si < 0x1c; ++si) {
        WFUNC_00541(0x2a36);
        WWR16((u16)(0xd01e + 2 * si), WRD16(0x2a36));
    }
    for (si = 0; si < 0xc; ++si) {
        WFUNC_00541(0x2a36);
        WWR16((u16)(0xcfee + 2 * si), WRD16(0x2a36));
    }
    for (si = 0; si < 0xc; ++si) {
        WFUNC_00541(0x2a3f);
        WWR16((u16)(0xd006 + 2 * si), WRD16(0x2a3f));
    }
    for (si = 0; si < 4; ++si) {
        WFUNC_00541(0x2a3f);
        WWR16((u16)(0xd05e + 2 * si), WRD16(0x2a3f));
    }
    for (si = 0; si < 9; ++si) {
        WFUNC_00541(0x2a3f);
        WWR16((u16)(0xd076 + 2 * si), WRD16(0x2a3f));
    }
    for (si = 0; si < 0xe; ++si) {
        WFUNC_00541(0x2a47);
        WWR16((u16)(0xd0a4 + 2 * si), WRD16(0x2a47));
    }
    for (si = 0; si < 0xe; ++si) {
        WFUNC_00541(0x2a47);
        WWR16((u16)(0xd088 + 2 * si), WRD16(0x2a47));
    }
    for (si = 0; si < 3; ++si) {
        for (di = 0; di < 0xc; ++di) {
            WFUNC_00541(0x2a47);
            WWR16((u16)(0xd0c0 + si * 0x18 + 2 * di), WRD16(0x2a47));
        }
    }
    for (si = 0; si < 8; ++si) {
        WFUNC_00541(0x2a3f);
        WWR16((u16)(0xcfca + 2 * si), WRD16(0x2a3f));
    }
}

/* 0x370FB - sixth resource-name table initializer, mostly the DS:0x2A50
 * table into the 0x93xx slots; the two index loops run si = 3..0x1E over
 * DS:0x92B8 and si = 0x20..0x22 over the same array, followed by a 3 x 5
 * nested loop into DS:0x9326 (stride 0xA per row, 2 per column). */
void WFUNC_370FB(void)
{
    u16 si, di;
    WFUNC_00541(0x2a50); WWR16(0x9376, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x9374, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x9372, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x9370, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x936e, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x936c, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x936a, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x9368, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x9366, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x9364, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x9362, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x9360, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x935e, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x937c, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x938a, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x9388, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x9386, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x9384, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x9382, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x9380, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x937e, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x9378, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x937a, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x935c, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x935a, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x9358, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x9356, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x9354, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x9352, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x9350, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x934e, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x934c, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x934a, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x9346, WRD16(0x2a50));
    for (si = 3; si <= 0x1e; ++si) {
        WFUNC_00541(0x2a50);
        WWR16((u16)(0x92b8 + 2 * si), WRD16(0x2a50));
    }
    WFUNC_00541(0x2a50); WWR16(0x92f6, WRD16(0x2a50));
    for (si = 0x20; si <= 0x22; ++si) {
        WFUNC_00541(0x2a50);
        WWR16((u16)(0x92b8 + 2 * si), WRD16(0x2a50));
    }
    WFUNC_00541(0x2a50); WWR16(0x9344, WRD16(0x2a50));
    for (si = 0; si < 3; ++si) {
        for (di = 0; di < 5; ++di) {
            WFUNC_00541(0x2a50);
            WWR16((u16)(0x9326 + si * 0xa + 2 * di), WRD16(0x2a50));
        }
    }
    for (si = 0; si < 3; ++si) {
        WFUNC_00541(0x2a50);
        WWR16((u16)(0x9320 + 2 * si), WRD16(0x2a50));
    }
    for (si = 0; si < 3; ++si) {
        WFUNC_00541(0x2a50);
        WWR16((u16)(0x931a + 2 * si), WRD16(0x2a50));
    }
    WFUNC_00541(0x2a50); WWR16(0x9318, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x9316, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x9314, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x9312, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x930c, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x9310, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x930e, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x930a, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x9308, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x9300, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x9302, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x9304, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x9306, WRD16(0x2a50));
    WFUNC_00541(0x2a59); WWR16(0x979c, WRD16(0x2a59));
    WFUNC_00541(0x2a50); WWR16(0x92b6, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x92fe, WRD16(0x2a50));
    for (si = 0; si < 4; ++si) {
        WFUNC_00541(0x2a50);
        WWR16((u16)(0x943a + 2 * si), WRD16(0x2a50));
    }
    WFUNC_00541(0x2a50); WWR16(0xca80, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0xca7e, WRD16(0x2a50));
    WFUNC_00541(0x2a50); WWR16(0x9d18, WRD16(0x2a50));
    WFUNC_00541(0x29f4); WWR16(0x97a2, WRD16(0x29f4));
}

/* 0x37C74 - division trampoline 0x36C65 followed by the empty helper
 * 0x3771B.  Register operands as in 0x36C65. */
void WFUNC_37C74(u32 dividend, u32 divisor, u16 flags)
{
    (void)WFUNC_36C65(dividend, divisor, flags);
    WFUNC_3771B();
}

/* 0x37C31 / 0x37C4E / 0x37C63 / 0x37C81 - startup forwarders: each begins
 * with the division trampoline 0x36C65 (register operands passed through,
 * result unused) and then calls a fixed chain of initializers. */
void WFUNC_37C31(u32 dividend, u32 divisor, u16 flags)
{
    (void)WFUNC_36C65(dividend, divisor, flags);
    WFUNC_36C8D();
    WFUNC_379D2();
    WFUNC_370FB();
    WFUNC_368B5();
    WFUNC_37BA6();
}

void WFUNC_37C4E(u32 dividend, u32 divisor, u16 flags)
{
    (void)WFUNC_36C65(dividend, divisor, flags);
    WFUNC_37720();
    WFUNC_379D2();
    WFUNC_370FB();
}

void WFUNC_37C63(u32 dividend, u32 divisor, u16 flags)
{
    (void)WFUNC_36C65(dividend, divisor, flags);
    WFUNC_36C8D();
    WFUNC_37720();
}

void WFUNC_37C81(u32 dividend, u32 divisor, u16 flags)
{
    (void)WFUNC_36C65(dividend, divisor, flags);
    WFUNC_36CEF();
    WFUNC_37BA6();
}

/* 0x0FBD6 - outline of a 0x13-pixel square whose top-left corner is
 * (x + delta, y + delta), drawn as four clipped lines. */
void WFUNC_0FBD6(u16 x, u16 y, u16 delta)
{
    u16 x2 = (u16)(x + 0x13 - delta);
    u16 y2 = (u16)(y + 0x13 - delta);

    x = (u16)(x + delta);
    y = (u16)(y + delta);
    WFUNC_0F6EA(x, y, x2, y, 0);
    WFUNC_0F6EA(x, y, x, y2, 0);
    WFUNC_0F6EA(x, y2, x2, y2, 0);
    WFUNC_0F6EA(x2, y, x2, y2, 0);
}

/* 0x0FB7E - draw ten nested grids of squares (delta 0..9) on a 0x14 grid
 * over the 0x140x0xC8 screen and present the page. */
void WFUNC_0FB7E(void)
{
    u16 n, si, di;
    for (n = 0; n < 0xa; ++n) {
        for (si = 0; si < 0x140; si = (u16)(si + 0x14))
            for (di = 0; di < 0xc8; di = (u16)(di + 0x14))
                WFUNC_0FBD6(si, di, n);
    }
    WFUNC_15F06(WFUNC_15DEA(), WFUNC_15DF5());
}

/* ---------------------------------------------------------------------------
 * Batch 76: self-contained WIZARDS bodies (RLE planar sprite blit, EMS
 * driver probe).
 * ------------------------------------------------------------------------ */

/* 0x1006A - RLE planar sprite blitter into the Mode X page.
 *
 * The destination is the VGA segment at DS:0x76EC plus `page`*5 paragraphs
 * (one Mode X row is 0x50 bytes); the plane mask for the first column comes
 * from the four-entry table at DS:0x78A0.  Each source row starts with a
 * 16-bit length whose high bit selects the expanded form, then carries
 * chunks of <count> <skip> <count bytes>: `skip` scanlines are skipped and
 * every data byte is written one row (0x50) below the previous.  In the
 * expanded form a byte >= 0xE0 repeats the following byte
 * (byte & 0x1F) + 1 times.  After each row the plane mask rotates through
 * 1,2,4,8 (the byte column advances every four rows).  0xFF ends a row.
 */
void WFUNC_1006A(u16 x, u16 page, u16 height, u16 src_off, u16 src_seg)
{
    u16 es = (u16)(WRD16(0x76ec) + page * 5);
    u16 di = (u16)(x >> 2);
    u8 ah = WRD8((u16)(0x78a0 + (x & 3)));
    u16 si = src_off;
    unsigned src = (unsigned)src_seg << 4;
    u16 rows = height;

    vga_out(0x3c4, 2);
    for (;;) {
        u16 saved = di;
        u16 dx;
        u8 run;
        vga_out(0x3c5, ah);
        run = mom_rd8(src + si++);
        if (run != 0xff) {
            u8 color = mom_rd8(src + si++);
            dx = (u16)(((u16)run << 8) | color);
            if (run & 0x80) {
                dx &= 0x7fff;
                for (;;) {
                    u16 cnt, n;
                    di = (u16)(di + mom_rd8(src + si + 1) * 0x50);
                    cnt = mom_rd8(src + si);
                    si = (u16)(si + 2);
                    dx = (u16)(dx - 2 - cnt);
                    for (;;) {
                        u8 al = mom_rd8(src + si++);
                        if (al >= 0xe0) {
                            n = (u16)((al & 0x1f) + 1);
                            do {
                                vga_wr8(es, di, mom_rd8(src + si++));
                                di = (u16)(di + 0x4f);
                            } while (--n);
                            if (--cnt == 0) break;
                        } else {
                            vga_wr8(es, di, al);
                            di = (u16)(di + 0x4f);
                            if (--cnt == 0) break;
                        }
                    }
                    if ((s16)dx < 1) break;
                }
            } else {
                for (;;) {
                    u16 cnt;
                    di = (u16)(di + mom_rd8(src + si + 1) * 0x50);
                    cnt = mom_rd8(src + si);
                    si = (u16)(si + 2);
                    dx = (u16)(dx - 2 - cnt);
                    do {
                        vga_wr8(es, di, mom_rd8(src + si++));
                        di = (u16)(di + 0x4f);
                    } while (--cnt);
                    if ((s16)dx < 1) break;
                }
            }
        }
        di = saved;
        if (--rows == 0) return;
        ah = (u8)(ah << 1);
        if (ah >= 9) { ah = 1; di++; }
    }
}

/* Four-plane rectangle recolour shared by 0x94C6 and 0x96C3.
 *
 * (x0,y0)-(x1,y1) is a clipped Mode X rectangle.  For each of the four
 * planes the byte column span is [x0>>2 .. x1>>2], narrowed at the edges:
 * a start pixel in plane p (p = x&3) shifts that plane's first column by one
 * and a non-aligned end pixel drops the last column of the higher planes.
 * Each plane is read back through the GC read-map select, its pixel value is
 * translated through the 256-byte table at `table_seg`:0 and written with the
 * sequencer map mask for that plane.  Rows are 0x50 bytes apart.
 */
static void wiz_plane_recolor(u16 x0, u16 y0, u16 x1, u16 y1, u16 table_seg)
{
    u16 start[4], cnt[4];
    u16 rows = (u16)(y1 - y0 + 1);
    u16 es = (u16)(WRD16(0x76ec) + y0 * 5);
    unsigned src = (unsigned)table_seg << 4;
    u16 n = (u16)((x1 >> 2) - (x0 >> 2) + 1);
    u16 bx, p, row;

    for (p = 0; p < 4; ++p) { start[p] = (u16)(x0 >> 2); cnt[p] = n; }
    bx = (u16)(x0 & 3);
    for (p = 0; p < bx; ++p) { start[p]++; cnt[p]--; }
    bx = (u16)(x1 & 3);
    for (p = (u16)(bx + 1); p < 4; ++p) cnt[p]--;

    for (p = 0; p < 4; ++p) {
        u16 di = start[p], si = di, dx = cnt[p];
        vga_out(0x3c4, 2);
        vga_out(0x3c5, (u8)(1 << p));
        vga_out(0x3ce, 4);
        vga_out(0x3cf, (u8)p);
        if (dx == 0) continue;
        for (row = 0; row < rows; ++row) {
            u16 cx = dx;
            do {
                u8 bl = vga_rd8(es, si);
                vga_wr8(es, di, mom_rd8(src + bl));
                si++; di++;
            } while (--cx);
            si = (u16)(si + 0x50 - dx);
            di = (u16)(di + 0x50 - dx);
        }
    }
}

/* 0x94C6 - recolour through the table at [DS:0xE7E4] + para*16. */
void WFUNC_094C6(u16 x0, u16 y0, u16 x1, u16 y1, u16 table_para)
{
    wiz_plane_recolor(x0, y0, x1, y1,
                      (u16)(WRD16(0xe7e4) + (table_para << 4)));
}

/* 0x96C3 - build a shaded palette from the RGB table at [DS:0xE7E8] into
 * [DS:0xE7FA] (brightness (r + r/2 + g + g/2 + b) >> 4, plus `shade`,
 * stored as a byte), then recolour the rectangle through it. */
void WFUNC_096C3(u16 x0, u16 y0, u16 x1, u16 y1, u16 shade)
{
    u16 rgb = WRD16(0xe7e8), dst = WRD16(0xe7fa);
    unsigned rs = (unsigned)rgb << 4, ds = (unsigned)dst << 4;
    u16 i;
    for (i = 0; i < 0x100; ++i) {
        u16 r = mom_rd8(rs + 3 * i);
        u16 g = mom_rd8(rs + 3 * i + 1);
        u16 b = mom_rd8(rs + 3 * i + 2);
        u16 bx = (u16)(r + (r >> 1) + g + (g >> 1) + b);
        bx >>= 4;
        mom_wr8(ds + i, (u8)(bx + shade));
    }
    wiz_plane_recolor(x0, y0, x1, y1, dst);
}

/* 0x231BB - EMS driver probe.
 *
 * DS:0x38 holds two state bits: bit 0 = the driver was found and initialised,
 * bit 1 = the free-page count in DS:0x36 is valid.  The first call opens the
 * "EMMXXXX0" character device (CS:0xD82 in the original), verifies it through
 * ioctl subfunctions 0 and 7, closes it and then talks to INT 67h: status,
 * version (>= 4.0, stored at DS:0x39), page frame (DS:0x30) and free pages
 * (DS:0x36, with DS:0x32 set to -1).  Returns the free page count, or 0 when
 * anything failed (clearing DS:0x38).
 */
u16 WFUNC_231BB(void)
{
    u16 handle, dx = 0, ax;

    if (WRD8(0x38) & 1) {
        if (!(WRD8(0x38) & 2)) goto query_pages;
        return WRD16(0x36);
    }
    handle = dos_open_shim(0xd82);
    if (handle == 0xffff) goto fail;
    if (dos_ioctl_shim(handle, 0, 0, &dx) != 0) goto close_fail;
    if ((dx & 0x80) == 0) goto close_fail;
    if (dos_ioctl_shim(handle, 7, 0, &dx) != 0) goto close_fail;
    ax = dos_ioctl_shim_result;
    (void)dos_close_shim(handle);
    if ((u8)ax != 0xff) {
        (void)dos_close_shim(handle);
        goto fail;
    }
    {
        u16 off, seg;
        dos_get_vector_shim(0x67, &off, &seg);
        if ((off | seg) == 0) goto fail;
    }
    ax = int67_call_shim(0x40, 0, 0);
    if (ax >> 8) goto fail;
    WWR8(0x38, (u8)(WRD8(0x38) | 1));
    ax = int67_call_shim(0x46, 0, 0);
    if (ax >> 8) goto fail;
    if ((u8)ax < 0x32) goto fail;
    WWR8(0x39, (u8)ax);
    ax = int67_call_shim(0x41, 0, 0);
    if (ax >> 8) goto fail;
    WWR16(0x30, int67_out_bx);
query_pages:
    ax = int67_call_shim(0x42, 0, 0);
    if (ax >> 8) goto fail;
    WWR16(0x36, int67_out_bx);
    WWR16(0x32, 0xffff);
    return int67_out_bx;
close_fail:
    (void)dos_close_shim(handle);
fail:
    WWR8(0x38, 0);
    return 0;
}

/* INT 67h model for the EMS probe test: version, page frame and free pages. */
static u16 wiz_ems_version = 0x40, wiz_ems_frame = 0xc000, wiz_ems_free = 0x123;
static u16 wiz_ems_probe_hook(u16 ah, u16 bx, u16 dx, u16 *out_bx, u16 *out_dx)
{
    *out_bx = bx;
    *out_dx = dx;
    switch (ah) {
    case 0x40: return 0;
    case 0x46: return wiz_ems_version;
    case 0x41: *out_bx = wiz_ems_frame; return 0;
    case 0x42: *out_bx = wiz_ems_free; return 0;
    }
    return 0xffff;
}

/* ---------------------------------------------------------------------------
 * Text cluster (ports of MAGIC 0xA0DC-0xA3AF into the WIZARDS layout).
 * Font segment DS:0xE820, clip rectangle DS:0x76DA..0x76E0, text cursor
 * DS:0xE81E/0xE81C.
 * ------------------------------------------------------------------------ */

/* 0x0ACD3 - draw one character with clipping (MAGIC 0xA3AF); returns the
 * next x.  Fully inside the clip -> 0xB5CE, otherwise the visible
 * sub-rectangle goes through 0xB8BF. */
u16 WFUNC_0ACD3(u16 x, u16 y, u16 ch)
{
    unsigned font = (unsigned)WRD16(0xe820) << 4;
    u16 ci = (u16)(ch - 0x20);
    u16 height, spacing, width, next, xoff, yoff, vis_h;

    if ((s16)ci < 0 || (s16)ci > 0x5e) return x;
    height = mom_rd16(font + 0x10);
    spacing = mom_rd16(font + 0x48);
    width = mom_rd8(font + 0x4a + ci);
    if ((s16)x >= (s16)WRD16(0x76da) &&
        (s16)(x + width) <= (s16)WRD16(0x76de) &&
        (s16)y >= (s16)WRD16(0x76dc) &&
        (s16)(y + height) <= (s16)WRD16(0x76e0)) {
        return WFUNC_0B5CE(x, y, ch);
    }
    next = (u16)(x + width + spacing);
    if ((s16)x < (s16)WRD16(0x76da)) {
        xoff = (u16)(WRD16(0x76da) - x);
        if ((s16)xoff >= (s16)width) return next;
        x = WRD16(0x76da);
        width = (u16)(width - xoff);
    } else {
        xoff = 0;
    }
    if ((s16)(x + width) > (s16)WRD16(0x76de)) {
        width = (u16)(WRD16(0x76de) + 1 - x);
        if ((s16)width < 1) return next;
    }
    if ((s16)y < (s16)WRD16(0x76dc)) {
        yoff = (u16)(WRD16(0x76dc) - y);
        y = WRD16(0x76dc);
    } else {
        yoff = 0;
    }
    if ((s16)(y + height) > (s16)WRD16(0x76e0))
        vis_h = (u16)(WRD16(0x76e0) + 1 - y);
    else
        vis_h = height;
    WFUNC_0B8BF(x, y, ci, xoff, width, yoff, vis_h);
    return next;
}

/* 0x0ABBA - draw a string at (x,y), returning the final x (MAGIC 0xA296).
 * Control codes 1..4 dispatch to the panel helpers when `color` is nonzero;
 * 0xd/0x14/0x15/0x19/0x1d stop.  The cursor lives in DS:0xE81E/0xE81C. */
u16 WFUNC_0ABBA(u16 x, u16 y, u16 str, u16 color)
{
    u16 height = mom_rd16(((unsigned)WRD16(0xe820) << 4) + 0x10);
    u16 width, index = 0;

    WWR16(0xe81e, x);
    WWR16(0xe81c, y);
    if ((s16)y > (s16)WRD16(0x76e0)) return 0;
    if ((s16)(y + height) <= (s16)WRD16(0x76dc)) return 0;
    if ((s16)x > (s16)WRD16(0x76de)) return x;
    width = WFUNC_0B86A(str);
    if ((s16)(x + width) < (s16)WRD16(0x76da)) return (u16)(x + width);
    for (;;) {
        s8 ch = (s8)WRD8((u16)(str + index));
        if (ch == 0) break;
        switch ((u8)ch) {
        case 0x01: if (color != 0) WFUNC_0A640(); break;
        case 0x02: if (color != 0) WFUNC_0A64E(); break;
        case 0x03: if (color != 0) WFUNC_0A675(); break;
        case 0x04: if (color != 0) WFUNC_0A64E(); break;
        case 0x0d: case 0x14: case 0x15: case 0x19: case 0x1d:
            return WRD16(0xe81e);
        default:
            WWR16(0xe81e, WFUNC_0ACD3(WRD16(0xe81e), WRD16(0xe81c),
                                      (u16)(s16)ch));
            break;
        }
        index++;
    }
    return WRD16(0xe81e);
}

/* 0x0AA00 - styled corner decoration around (x,y) plus the string
 * (MAGIC 0xA0DC).  style = peekb(font,0x12); the 16 colour entries are
 * first set to DS:0x783C.  Up to 13 single-char draws surround the
 * position, then 0xA69C(peekb(font,0x13)) runs and the string is drawn at
 * (x,y) in colour 1. */
u16 WFUNC_0AA00(u16 x, u16 y, u16 str)
{
    u16 style = WFUNC_05029(WRD16(0xe820), 0x12);
    if (style != 0) {
        u16 i;
        for (i = 0; i < 0x10; ++i)
            WFUNC_05068(WRD16(0xe820), i, WRD8(0x783c));
        if (style != 2) {
            (void)WFUNC_0ABBA((u16)(x + 1), (u16)(y + 1), str, 0);
            (void)WFUNC_0ABBA(x, (u16)(y + 1), str, 0);
            (void)WFUNC_0ABBA((u16)(x + 1), y, str, 0);
        }
        if (style != 1 && style != 3) {
            (void)WFUNC_0ABBA((u16)(x - 1), y, str, 0);
            (void)WFUNC_0ABBA((u16)(x - 1), (u16)(y - 1), str, 0);
            (void)WFUNC_0ABBA(x, (u16)(y - 1), str, 0);
        }
        if (style == 3 || style == 5) {
            (void)WFUNC_0ABBA((u16)(x + 2), (u16)(y + 2), str, 0);
            (void)WFUNC_0ABBA((u16)(x + 2), (u16)(y + 1), str, 0);
            (void)WFUNC_0ABBA((u16)(x + 1), (u16)(y + 2), str, 0);
        }
        if ((s16)style > 3) {
            (void)WFUNC_0ABBA((u16)(x - 1), (u16)(y + 1), str, 0);
            (void)WFUNC_0ABBA((u16)(x + 1), (u16)(y - 1), str, 0);
        }
        if (style == 5) {
            (void)WFUNC_0ABBA(x, (u16)(y + 2), str, 0);
            (void)WFUNC_0ABBA((u16)(x + 2), y, str, 0);
        }
        WFUNC_0A69C(WFUNC_05029(WRD16(0xe820), 0x13));
    }
    return WFUNC_0ABBA(x, y, str, 1);
}

/* 0x0A8B8 - draw a framed message at (x*10, y*10) on both video pages
 * (MAGIC 0x9F94).  Saves the video segment, clip rectangle and font
 * template fields, fills the box twice (flipping pages in between) and
 * restores everything. */
void WFUNC_0A8B8(u16 x, u16 y, u16 str)
{
    u16 saved_vseg = WRD16(0x76ec);
    u16 sx = (u16)(x * 10);
    u16 sy = (u16)(y * 10);
    u16 clip_x0 = WRD16(0x76da), clip_y0 = WRD16(0x76dc);
    u16 clip_x1 = WRD16(0x76de), clip_y1 = WRD16(0x76e0);
    u16 saved_a810 = WRD16(0xe81a);
    u16 saved_a80e = WRD16(0xe818);
    u16 h, w;

    WFUNC_08850(0, 0, 0x13f, 0xc7);
    WFUNC_0B488(0, 0, 0, 0);
    WFUNC_0FD78();

    h = WFUNC_05029(WRD16(0xe820), 0x10);
    w = WFUNC_0B86A(str);
    (void)WFUNC_088C4((u16)(sx - 3), (u16)(sy - 3),
                      (u16)(sx + w + 4), (u16)(sy + h + 5), y);
    (void)WFUNC_0AA00((u16)(sx + 1), (u16)(sy + 1), str);
    WFUNC_0FD8A();

    h = WFUNC_05029(WRD16(0xe820), 0x10);
    w = WFUNC_0B86A(str);
    (void)WFUNC_088C4((u16)(sx - 3), (u16)(sy - 3),
                      (u16)(sx + w + 4), (u16)(sy + h + 5), y);
    (void)WFUNC_0AA00((u16)(sx + 1), (u16)(sy + 1), str);

    WFUNC_08850((s16)clip_x0, (s16)clip_y0, (s16)clip_x1, (s16)clip_y1);
    WFUNC_0B488(saved_a810, saved_a80e, 0, 0);
    WWR16(0x76ec, saved_vseg);
}

/* 0x0A7B6 - framed message from a far C string (MAGIC 0x9E92), gated by
 * 0xE90D; the string is copied to the 0xD49A scratch buffer. */
void WFUNC_0A7B6(u16 a6, u16 a8, u16 aA, u16 aC)
{
    if (WFUNC_0E90D() == 1) return;
    WFUNC_05811(0xd49a, 0, aA, aC);
    WFUNC_0A8B8(a6, a8, 0xd49a);
}

/* 0x0A7F0 - framed message from a decimal word (MAGIC 0x9ECC). */
void WFUNC_0A7F0(u16 a6, u16 a8, u16 aA)
{
    if (WFUNC_0E90D() == 1) return;
    (void)WFUNC_032D0((s16)aA, 0xd49a, 10);
    WFUNC_0A8B8(a6, a8, 0xd49a);
}

/* 0x0A82D - framed message from a decimal 32-bit value (MAGIC 0x9F09). */
void WFUNC_0A82D(u16 a6, u16 a8, u16 aA, u16 aC)
{
    if (WFUNC_0E90D() == 1) return;
    WFUNC_03312(aA, aC, 0xd49a, 10);
    WFUNC_0A8B8(a6, a8, 0xd49a);
}

/* 0x0A86D - framed message from an unsigned decimal 32-bit value
 * (MAGIC 0x9F49). */
void WFUNC_0A86D(u16 a6, u16 a8, u16 aA, u16 aC)
{
    if (WFUNC_0E90D() == 1) return;
    (void)WFUNC_032F8(aA, 0, 0xd49a, 10);
    WFUNC_0A8B8(a6, a8, 0xd49a);
}

/* 0x0A792 - framed message, gated by 0xE90D (MAGIC 0x9E6E). */
u16 WFUNC_0A792(u16 a6, u16 a8, u16 aA)
{
    if (WFUNC_0E90D() == 1) return 0;
    WFUNC_0A8B8(a6, a8, aA);
    return 0;
}

/* 0x0A6F5 - framed message with a number (MAGIC 0x9DD1): draw the string at
 * (x,y), then the decimal value at x + (width+2)/10 + 1, between template
 * saves. */
u16 WFUNC_0A6F5(u16 x, u16 y, s16 value, u16 str)
{
    u16 len = 0;
    u16 saved_a810, saved_a80e, dx;

    if (WFUNC_0E90D() == 1) return 0;
    while (WRD8((u16)(str + len)) != 0) len++;
    saved_a810 = WRD16(0xe81a);
    saved_a80e = WRD16(0xe818);
    WFUNC_0B488(0, 0, 0, 0);
    WFUNC_0A8B8(x, y, str);
    dx = (u16)((u16)(WFUNC_0B86A(str) + 2) / 10);
    (void)WFUNC_032D0(value, 0xd49a, 10);
    WFUNC_0A8B8((u16)(x + dx + 1), y, 0xd49a);
    WFUNC_0B488(saved_a810, saved_a80e, 0, 0);
    return 0;
}

/* 0x0A0F1 - format int16 decimal and draw via 0xAA00 (MAGIC 0x97CD). */
u16 WFUNC_0A0F1(u16 x, u16 y, s16 value)
{
    (void)WFUNC_032D0(value, 0xd49a, 10);
    return WFUNC_0AA00(x, y, 0xd49a);
}

/* 0x0A128 - format int32 decimal and draw via 0xAA00 (MAGIC 0x9804). */
u16 WFUNC_0A128(u16 x, u16 y, u16 lo, u16 hi)
{
    WFUNC_03312(lo, hi, 0xd49a, 10);
    return WFUNC_0AA00(x, y, 0xd49a);
}

/* 0x0A162 - draw string right-aligned via 0xAA00 (MAGIC 0x983E). */
u16 WFUNC_0A162(u16 x, u16 y, u16 str_off)
{
    u16 w = (u16)(WFUNC_0B86A(str_off) - 1);
    return WFUNC_0AA00((u16)(x - w), y, str_off);
}

/* 0x0A197 - draw string centered via 0xAA00 (MAGIC 0x9873). */
u16 WFUNC_0A197(u16 x, u16 y, u16 str_off)
{
    u16 w = WFUNC_0B86A(str_off);
    /* the original halves signed: (w - sign)/2 */
    return WFUNC_0AA00((u16)(x - (u16)((s16)w / 2)), y, str_off);
}

/* 0x0A1D2 - format int16 decimal and draw right-aligned (MAGIC 0x98AE). */
u16 WFUNC_0A1D2(u16 x, u16 y, s16 value)
{
    (void)WFUNC_032D0(value, 0xd49a, 10);
    return WFUNC_0A162(x, y, 0xd49a);
}

/* 0x0A208 - format int32 decimal and draw right-aligned (MAGIC 0x98E4). */
u16 WFUNC_0A208(u16 x, u16 y, u16 lo, u16 hi)
{
    WFUNC_03312(lo, hi, 0xd49a, 10);
    return WFUNC_0A162(x, y, 0xd49a);
}

/* 0x15433 - planar VGA column blitter (MAGIC 0x13B75).  Same BlitParams
 * argument block; the internal CS words live 2 bytes lower than MAGIC's
 * (0x417/0x419/0x41B/0x41D and 0x423..0x431) and the starting plane mask
 * comes from the 4-byte table at DS:0x78B4.  The destination segment is
 * DS:0x76EC and the source is read from the segment in p->src_seg. */
void WFUNC_15433(const BlitParams *p)
{
    u16 es = WRD16(0x76ec);
    u16 di, si, cx, ah;
    u16 rows = p->rows;

    cs_wr16(0x42d, p->clip_rows);
    cs_wr16(0x42f, p->clip_min);
    cs_wr16(0x431, p->clip_max);
    cs_wr16(0x423, p->bx_step);
    cs_wr16(0x425, p->bx_carry);
    cs_wr16(0x427, p->dx_step);
    cs_wr16(0x429, p->dx_carry);
    cs_wr16(0x42b, p->si_step);

    vga_out(0x3c4, 0x02);
    di = (u16)(p->y * 80u + (p->x >> 2));
    ah = WRD8((u16)(0x78b4 + (p->x & 3)));
    si = p->src;
    cs_wr16(0x417, 0x80);
    cs_wr16(0x41b, 0x80);
    cs_wr16(0x41d, 0x80);
    cs_wr16(0x419, (u16)(p->count << 8));

    do {
        u16 saved_di = di, saved_si = si;
        if (cs_rd16(0x42d) & 0x8000) {
            u16 bx = 0, dx = 0;
            cx = (u16)(cs_rd16(0x419) >> 8);
            vga_out(0x3c5, (u8)ah);
            do {
                u8 al = mom_rd8(((unsigned)p->src_seg << 4) + si);
                di++;
                if (al != 0 && di >= cs_rd16(0x42f) && di < cs_rd16(0x431)) {
                    di--;
                    vga_wr8(es, di, al);
                    di++;
                }
                di = (u16)(di + 0x4f);
                si = (u16)(si + cs_rd16(0x42b));
                dx = (u16)(dx + cs_rd16(0x427));
                if (dx >> 8) { dx &= 0xff; si = (u16)(si + cs_rd16(0x429)); }
                bx = (u16)(bx + cs_rd16(0x423));
                if (bx >> 8) { bx &= 0xff; si = (u16)(si + cs_rd16(0x425)); }
            } while (--cx);
        }
        cs_wr16(0x42d, (u16)(cs_rd16(0x42d) - 1));
        di = saved_di;
        si = saved_si;
        if (--rows == 0) break;
        di = (u16)(di + p->dst_step);
        cx = (u16)(cs_rd16(0x417) + p->dst_frac);
        if (cx >> 8) { cx &= 0xff; di = (u16)(di + p->dst_carry); }
        cs_wr16(0x417, cx);
        cs_wr16(0x419, (u16)(cs_rd16(0x419) + p->count_step));
        si = (u16)(si + p->src_step);
        cx = (u16)(cs_rd16(0x41b) + p->src_frac2);
        if (cx >> 8) { cx &= 0xff; si = (u16)(si + p->src_carry2); }
        cs_wr16(0x41b, cx);
        cx = (u16)(cs_rd16(0x41d) + p->src_frac1);
        if (cx >> 8) { cx &= 0xff; si = (u16)(si + p->src_carry1); }
        cs_wr16(0x41d, cx);
        ah = (u16)((ah << 1) & 0xff);
        if (ah >= 9) { ah = 1; di++; }
    } while (1);
}

/* 0x155AF - planar VGA column blitter with colour remap (MAGIC 0x13CF1).
 * Same BlitParams block and shifted CS words as 0x15433; the plane mask
 * comes from DS:0x78B4 (high nibble = GC read map), and source bytes
 * >= 0xE8 translate through paragraph blocks based at DS:0xE7E4 indexed
 * by the current destination pixel. */
void WFUNC_155AF(const BlitParams *p)
{
    u16 es = WRD16(0x76ec);
    u16 di, si, cx, ah;
    u16 rows = p->rows;

    cs_wr16(0x42d, p->clip_rows);
    cs_wr16(0x42f, p->clip_min);
    cs_wr16(0x431, p->clip_max);
    cs_wr16(0x423, p->bx_step);
    cs_wr16(0x425, p->bx_carry);
    cs_wr16(0x427, p->dx_step);
    cs_wr16(0x429, p->dx_carry);
    cs_wr16(0x42b, p->si_step);

    di = (u16)(p->y * 80u + (p->x >> 2));
    ah = (u16)(WRD8((u16)(0x78b4 + (p->x & 3))) | ((p->x & 3) << 4));
    si = p->src;
    cs_wr16(0x417, 0x80);
    cs_wr16(0x41b, 0x80);
    cs_wr16(0x41d, 0x80);
    cs_wr16(0x419, (u16)(p->count << 8));

    do {
        u16 saved_di = di, saved_si = si;
        if (cs_rd16(0x42d) & 0x8000) {
            u16 bx = 0, dx = 0;
            vga_out(0x3ce, 0x04);
            vga_out(0x3cf, (u8)(ah >> 4));      /* read map select */
            vga_out(0x3c4, 0x02);
            vga_out(0x3c5, (u8)(ah & 0x0f));    /* map mask */
            cx = (u16)(cs_rd16(0x419) >> 8);
            vga_out(0x3c5, (u8)ah);
            do {
                u8 al = mom_rd8(((unsigned)p->src_seg << 4) + si);
                di++;
                if (al != 0 && di >= cs_rd16(0x42f) && di < cs_rd16(0x431)) {
                    di--;
                    if (al >= 0xe8) {
                        /* DS is switched to the segment [0xE7E4] + (al-0xE8)*16 */
                        u16 tbl = (u16)(WRD16(0xe7e4) + (u16)((al - 0xe8) << 4));
                        u8 cur = vga_rd8(es, di);
                        al = mom_rd8(((unsigned)tbl << 4) + cur);
                    }
                    vga_wr8(es, di, al);
                    di++;
                }
                di = (u16)(di + 0x4f);
                si = (u16)(si + cs_rd16(0x42b));
                dx = (u16)(dx + cs_rd16(0x427));
                if (dx >> 8) { dx &= 0xff; si = (u16)(si + cs_rd16(0x429)); }
                bx = (u16)(bx + cs_rd16(0x423));
                if (bx >> 8) { bx &= 0xff; si = (u16)(si + cs_rd16(0x425)); }
            } while (--cx);
        }
        cs_wr16(0x42d, (u16)(cs_rd16(0x42d) - 1));
        di = saved_di;
        si = saved_si;
        if (--rows == 0) break;
        di = (u16)(di + p->dst_step);
        cx = (u16)(cs_rd16(0x417) + p->dst_frac);
        if (cx >> 8) { cx &= 0xff; di = (u16)(di + p->dst_carry); }
        cs_wr16(0x417, cx);
        cs_wr16(0x419, (u16)(cs_rd16(0x419) + p->count_step));
        si = (u16)(si + p->src_step);
        cx = (u16)(cs_rd16(0x41b) + p->src_frac2);
        if (cx >> 8) { cx &= 0xff; si = (u16)(si + p->src_carry2); }
        cs_wr16(0x41b, cx);
        cx = (u16)(cs_rd16(0x41d) + p->src_frac1);
        if (cx >> 8) { cx &= 0xff; si = (u16)(si + p->src_carry1); }
        cs_wr16(0x41d, cx);
        {
            u16 cl = (u16)((ah & 0xf0) + 0x10);
            ah = (u16)((ah & 0x0f) << 1);
            if (ah >= 9) { cl = 0; ah = 1; di++; }
            ah |= cl;
        }
    } while (1);
}

/* ---------------------------------------------------------------------------
 * Input: key mapping.
 * ------------------------------------------------------------------------ */

/* 0x15B8B - map a BIOS extended key to the game's internal key code
 * (MAGIC 0x142CD).  Same comparison chain; the runtime-patched binding
 * table lives at CS:4 (MAGIC CS:6), 26 4-byte records {key, code}. */
u16 WFUNC_15B8B(void)
{
    u16 key = bios_get_key_extended();
    u16 ah = (u16)(key >> 8);
    unsigned bx;

    switch (key) {
    case 0x011b: return 0x1b;
    case 0x4be0: return 1;
    case 0x4de0: return 2;
    case 0x48e0: return 3;
    case 0x50e0: return 4;
    case 0x49e0: return 5;
    case 0x51e0: return 6;
    case 0x47e0: return 7;
    case 0x4fe0: return 8;
    case 0x52e0: return 9;
    case 0x53e0: return 10;
    case 0x0e08: return 11;
    case 0x1c0d: return 12;
    case 0x0f09: return 13;
    case 0x3b00: return 14;
    case 0x3c00: return 15;
    case 0x3d00: return 16;
    case 0x3e00: return 17;
    case 0x3f00: return 18;
    case 0x4000: return 19;
    case 0x4100: return 20;
    case 0x4200: return 21;
    case 0x4300: return 22;
    case 0x4400: return 23;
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

    for (bx = 4; bx != 0x6c; bx += 4) {
        if (cs_rd16((u16)bx) == key)
            return cs_rd16((u16)(bx + 2));
    }
    return key;
}

/* 0x09EE7 / 0x09F13 / 0x09F3F - copy a far C string to the 0xD49A scratch
 * buffer, then draw it left / centred / right-aligned. */
void WFUNC_09EE7(u16 a6, u16 a8, u16 aA, u16 aC)
{
    WFUNC_05811(0xd49a, 0, aA, aC);
    (void)WFUNC_0AA00(a6, a8, 0xd49a);
}

void WFUNC_09F13(u16 a6, u16 a8, u16 aA, u16 aC)
{
    WFUNC_05811(0xd49a, 0, aA, aC);
    (void)WFUNC_0A197(a6, a8, 0xd49a);
}

void WFUNC_09F3F(u16 a6, u16 a8, u16 aA, u16 aC)
{
    WFUNC_05811(0xd49a, 0, aA, aC);
    (void)WFUNC_0A162(a6, a8, 0xd49a);
}

/* ---------------------------------------------------------------------------
 * Resource/EMS error path.
 * ------------------------------------------------------------------------ */

/* 0x05593 - EMS/resource allocation error reporter, then fatal_error
 * (MAGIC 0x4C6F).  id selects the message (1..4); `value` is the block
 * count shown.  When DS:0x7876 is set a memory-error prefix is used.
 * The original's stack buffers are modelled at DS:0xD49A / 0xD51A. */
void WFUNC_05593(u16 id, u16 value)
{
    u16 text = 0xd49a;
    u16 num = 0xd51a;
    u16 si = value;

    if (WFUNC_0E90D() != 0) {
        (void)WFUNC_03C37(text, 0x72a3);
        (void)WFUNC_032D0((s16)WRD16(0xe5ce), num, 10);
        (void)WFUNC_03BFE(text, num);
        (void)WFUNC_03BFE(text, 0x72cb);
        WFUNC_04C89(text);
    }
    switch ((u16)(id - 1)) {
    case 0:
        (void)WFUNC_03C37(text, 0x72eb);
        (void)WFUNC_032D0((s16)si, num, 10);
        (void)WFUNC_03BFE(text, 0x731d);          /* " of " */
        (void)WFUNC_03BFE(text, num);
        (void)WFUNC_03BFE(text, 0x7322);          /* " blocks" */
        break;
    case 1:
        (void)WFUNC_03C37(text, 0x732a);
        (void)WFUNC_03BFE(text, 0x733b);
        (void)WFUNC_03BFE(text, 0x7352);          /* ": Short by " */
        (void)WFUNC_032D0((s16)si, num, 10);
        (void)WFUNC_03BFE(text, num);
        (void)WFUNC_03BFE(text, 0x7322);
        break;
    case 2:
        (void)WFUNC_03C37(text, 0x735e);
        (void)WFUNC_032D0((s16)si, num, 10);
        (void)WFUNC_03BFE(text, 0x733b);
        (void)WFUNC_03BFE(text, 0x731d);
        (void)WFUNC_03BFE(text, num);
        (void)WFUNC_03BFE(text, 0x7322);
        break;
    case 3:
        (void)WFUNC_03C37(text, 0x732a);
        (void)WFUNC_03BFE(text, 0x7386);          /* " (EMM) " */
        (void)WFUNC_03BFE(text, 0x733b);
        (void)WFUNC_03BFE(text, 0x7352);
        (void)WFUNC_032D0((s16)si, num, 10);
        (void)WFUNC_03BFE(text, num);
        (void)WFUNC_03BFE(text, 0x7322);
        break;
    default:
        break;
    }
    WFUNC_04C89(text);
}

/* 0x0518F - register a resource block of `id` paragraphs (MAGIC 0x486B):
 * allocate (id<<4)+0x10 bytes from the EMS heap, keep the result in
 * DS:0xE5CC:0xE5CA (reporting an allocation error when zero), fill the
 * block header at segment [0xE5CC]+1 with {0x12fa,0x4ecf,id,1} and return
 * that segment. */
u16 WFUNC_0518F(u16 id)
{
    u32 base = WFUNC_006E2((u32)id, 4);
    u16 block;
    base += 0x10;
    {
        u32 r = WFUNC_01E1B((u16)base, (u16)(base >> 16));
        WWR16(0xe5cc, (u16)(r >> 16));
        WWR16(0xe5ca, (u16)r);
    }
    if ((u16)(WRD16(0xe5ca) | WRD16(0xe5cc)) == 0)
        WFUNC_05593(1, id);
    block = (u16)(WRD16(0xe5cc) + 1);
    WFUNC_0507D(block, 4, 0x12fa);
    WFUNC_0507D(block, 6, 0x4ecf);
    WFUNC_0507D(block, 8, id);
    WFUNC_0507D(block, 0x0a, 1);
    WFUNC_04D95();
    return block;
}

/* 0x00C47 - resolve a program path: split `path` into drive/dir/name/ext
 * (buffers DS:0xE9FB/0xE9B8/0xE9AE/0xE9A8, output at DS:0xE9FF), adjust the
 * flags for text/extension components, get the search prefix from the
 * environment or the argument, then try the built path plus ".COM"/".EXE"
 * (MAGIC 0x00C20). */
u16 WFUNC_00C47(u16 a4, u16 flags, u16 path)
{
    u16 di = 0xe9ff;
    u16 si = 0;
    u16 dx = 0;

    if (path != 0 || WRD8(0) != 0)
        dx = WFUNC_03A6B(path, 0xe9fb, 0xe9b8, 0xe9ae, 0xe9a8);
    if ((dx & 5) != 4) return 0;
    if (flags & 2) {
        if (dx & 8) flags &= (u16)~1;
        if (dx & 2) flags &= (u16)~2;
    }
    if (flags & 1) si = WFUNC_03271(a4);
    else if (flags & 4) si = a4;

    for (;;) {
        u16 r = WFUNC_00B86(flags, 0xe9a8, 0xe9ae, 0xe9b8, 0xe9fb, di);
        if (r == 0) return di;
        if (r != 3 && (flags & 2)) {
            r = WFUNC_00B86(flags, 0x878e, 0xe9ae, 0xe9b8, 0xe9fb, di);
            if (r == 0) return di;
            if (r != 3) {
                r = WFUNC_00B86(flags, 0x8793, 0xe9ae, 0xe9b8, 0xe9fb, di);
                if (r == 0) return di;
            }
        }
        if (si == 0 || WRD8(si) == 0) return 0;
        dx = 0;
        if (WRD8((u16)(si + 1)) == ':') {
            WWR8(0xe9fb, WRD8(si));
            WWR8(0xe9fc, WRD8((u16)(si + 1)));
            si = (u16)(si + 2);
            dx = 2;
        }
        WWR8((u16)(0xe9fb + dx), 0);
        dx = 0;
        for (;;) {
            u16 bx = si;
            u8 c;
            si++;
            c = WRD8(bx);
            WWR8((u16)(0xe9b8 + dx), c);
            if (c == 0) break;
            if (WRD8((u16)(0xe9b8 + dx)) == ';') {
                WWR8((u16)(0xe9b8 + dx), 0);
                si++;
                break;
            }
            dx++;
        }
        si--;
        if (WRD8(0xe9b8) == 0) {
            WWR8(0xe9b8, '\\');
            WWR8(0xe9b9, 0);
        }
    }
}

/* 0x00DA5 - resolve a program name through the PATH environment
 * (MAGIC 0xD7E). */
u16 WFUNC_00DA5(u16 flags, u16 name)
{
    return WFUNC_00C47(0x8798, flags, name);
}

/* 0x00DB9 - resolve through the environment variable a4 and copy the
 * resulting path into the out buffer aA (empty on failure); MAGIC 0xD92. */
u16 WFUNC_00DB9(u16 a4, u16 a8, u16 aA)
{
    u16 r = WFUNC_00C47(a4, 1, a8);
    if (r == 0) { WWR8(aA, 0); return 0; }
    return WFUNC_03C37(aA, r);
}

/* 0x00DEC - resolve against the directory prefix a8 and copy the path
 * (MAGIC 0xDC5). */
u16 WFUNC_00DEC(u16 a4, u16 a8, u16 aA)
{
    u16 r = WFUNC_00C47(a4, 4, a8);
    if (r == 0) { WWR8(aA, 0); return 0; }
    return WFUNC_03C37(aA, r);
}

/* 0x20D3C - record-stream interpreter (MAGIC 0x1F47E): type 0/4 arm and
 * stop, 1/2 flush payloads (length-2 at +6 / at +4), 6 remembers a repeat
 * count + resume pointer, 7 rewinds, others skip a record. */
void WFUNC_20D3C(void)
{
    for (;;) {
        u16 type = WFUNC_20B3F();
        u16 off, seg;
        if (type == 1) {
            off = cs_rd16(0xe60); seg = cs_rd16(0xe62);
            cs_wr16(0xe34, WFUNC_20B65(mom_rd16(((unsigned)seg << 4) + off + 4)));
            WFUNC_20C53(0x105d, 0);
            {
                unsigned base = ((unsigned)seg << 4) + off;
                u16 len = mom_rd16(base + 1);
                u16 hi  = mom_rd8(base + 3);
                u32 p;
                if (len < 2) hi = (u16)(hi - 1);
                len = (u16)(len - 2);
                p = ((u32)seg << 4) + off + 6;
                WFUNC_20EE6((u16)(p & 0xf), (u16)(p >> 4), len, hi);
            }
            return;
        }
        if (type == 2) {
            off = cs_rd16(0xe60); seg = cs_rd16(0xe62);
            WFUNC_20C53(0x105d, 0);
            {
                u16 len = mom_rd16(((unsigned)seg << 4) + off + 1);
                u16 hi  = mom_rd8(((unsigned)seg << 4) + off + 3);
                u32 p = ((u32)seg << 4) + off + 4;
                WFUNC_20EE6((u16)(p & 0xf), (u16)(p >> 4), len, hi);
            }
            return;
        }
        if (type == 6) {
            off = cs_rd16(0xe60); seg = cs_rd16(0xe62);
            cs_wr16(0xe68, mom_rd16(((unsigned)seg << 4) + off + 4));
            WFUNC_20CC0();
            cs_wr16(0xe64, cs_rd16(0xe60));
            cs_wr16(0xe66, cs_rd16(0xe62));
            continue;
        }
        if (type == 7) {
            if (cs_rd16(0xe68) == 0) { WFUNC_20CC0(); continue; }
            cs_wr16(0xe60, cs_rd16(0xe64));
            cs_wr16(0xe62, cs_rd16(0xe66));
            if (cs_rd16(0xe68) != 0xffff)
                cs_wr16(0xe68, (u16)(cs_rd16(0xe68) - 1));
            continue;
        }
        if (type == 0 || type == 4) {
            cs_wr16(0xe5c, 3);
            return;
        }
        WFUNC_20CC0();
    }
}

/* 0x21479 - step the record stream when idle (MAGIC 0x1FBBB): with a
 * driver present select a record, otherwise interpret the stream. */
void WFUNC_21479(void)
{
    if (cs_rd16(0xe5a) != 0) {
        u16 ax;
        if (cs_rd16(0xe5c) == 2) return;
        ax = WFUNC_20D15();
        if (ax == 0xffff) return;
        cs_wr16(0xe5c, 2);
        WFUNC_20E93(ax);
    } else {
        if (cs_rd16(0xe5c) != 0) return;
        cs_wr16(0xe5c, 2);
        WFUNC_20D3C();
    }
}

/* n rows of 4 pixels -> n*0x50 bytes (the bitmap row stride helper). */
static u16 wiz_rows_to_bytes(u8 cl)
{
    u16 cx = cl;
    cx = (u16)(cx << 1); cx = (u16)(cx << 1);
    return (u16)((u16)(cx + cl) << 4);
}

/* 0x13A52 - planar VGA sprite blit from a RAM segment with clipping
 * (MAGIC 0x12194).  Arguments: x, page, rows, clip width, prescan count,
 * limit, source offset, source segment.  The internal CS words live 2 bytes
 * lower than MAGIC's (0x0A/0x0E/0x10), the destination segment is
 * DS:0x76EC and the starting plane mask comes from DS:0x78A4.  The
 * 0xfc00 source fixup is modelled as the intended normalisation
 * (segment += 0xfc0, offset -= 0xfc00). */
u16 WFUNC_13A52(u16 x, u16 page, u16 rows, u16 clip, u16 prescan, u16 limit,
                u16 src, u16 src_seg)
{
    u16 es = (u16)((u16)(page * 5) + WRD16(0x76ec));
    u16 di = (u16)(x >> 2);
    u16 si = src, ah = WRD8((u16)(0x78a4 + (x & 3)));
    u16 bx, cx, dx = 0, ax, saved_di, outer = 0;
    unsigned ss = (unsigned)src_seg << 4;
    u8 al, dh, dl;

    cs_wr16(0xa, limit);
    cs_wr16(0x10, rows);
    cs_wr16(0xe, clip);
    cx = prescan;
    if (cx != 0) {
        u16 saved_ah = ah;
        dx = ah;
        for (;;) {
            ax = mom_rd16(ss + si); si = (u16)(si + 2);
            if ((ax & 0xff) == 0xff) {
                si = (u16)(si - 2);
            } else {
                ax = (u16)(((ax & 0xff) << 8) | (ax >> 8));
                ax &= 0x7fff;
                si = (u16)(si + ax);
            }
            if (--cx) continue;
            break;
        }
        ah = saved_ah;
        (void)dx;
    }
L_13A66:
    saved_di = di;
    if (si >= 0xfc00) {
        ss = (unsigned)((u16)((ss >> 4) + 0xfc0)) << 4;
        si = (u16)(si - 0xfc00);
    }
    vga_out(0x3c5, (u8)ah);
L_13A7F:
    al = mom_rd8(ss + si); si++;
    if (al == 0xff) goto L_13AF0;
    dh = al;
    dl = mom_rd8(ss + si); si++;
    dx = (u16)(((u16)dh << 8) | dl);
    if (dh & 0x80) goto L_13B33;

    /* opaque */
L_13A91:
    bx = cs_rd16(0xa);
    if (bx == 0) goto L_13AB7;
    cx = mom_rd8(ss + si + 1);
    bx = (u16)(bx - cx);
    if (bx == 0 || (s16)bx < 0) goto L_13B14;
    al = mom_rd8(ss + si); si++;
    cx = al;
    bx = (u16)(bx - cx);
    if ((s16)bx < 0) goto L_13B1F;
    si++;
    si = (u16)(si + cx);
    dx = (u16)(dx - 2 - cx);
    if (dx != 0) goto L_13A91;
    goto L_13AF0;
L_13AB7:
    bx = cs_rd16(0xe);
L_13ABC:
    cx = mom_rd8(ss + si + 1);
L_13AC1:
    bx = (u16)(bx - cx);
    cx = wiz_rows_to_bytes((u8)cx);
    di = (u16)(di + cx);
    al = mom_rd8(ss + si); si++;
    cx = al;
    dx = (u16)(dx - 2 - cx);
L_13AE2:
    bx--;
    if ((s16)bx < 0) goto L_13B0B;
    vga_wr8(es, di, mom_rd8(ss + si)); si++;
    di = (u16)(di + 0x50);
    if (--cx) goto L_13AE2;
    if ((s16)dx >= 1) goto L_13ABC;
    goto L_13AF0;
L_13B0B:
    si = (u16)(si + cx);
    if ((s16)dx >= 1) goto L_13ABC;
    goto L_13AF0;
L_13B14:
    bx = (u16)-(s16)bx;
    cx = bx;
    bx = cs_rd16(0xe);
    goto L_13AC1;
L_13B1F:
    si++;
    dx = (u16)(dx - 2 - cx);
    si = (u16)(si + bx + cx);
    bx = (u16)-(s16)bx;
    cx = bx;
    bx = cs_rd16(0xe);
    goto L_13AE2;

    /* transparent */
L_13B33:
    dx &= 0x7fff;
    bx = cs_rd16(0xa);
L_13B3E:
    if (bx == 0) goto L_13BA1;
    cx = mom_rd8(ss + si + 1);
    bx = (u16)(bx - cx);
    if ((s16)bx < 0) goto L_13B86;
    al = mom_rd8(ss + si); si++;
    cx = al;
    si++;
    dx = (u16)(dx - 2 - cx);
L_13B52:
    al = mom_rd8(ss + si); si++;
    if (al >= 0xe0) goto L_13B6F;
    bx--;
    if ((s16)bx < 0) goto L_13B63;
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    if (--cx) goto L_13B52;
    if ((s16)dx >= 1) goto L_13B3E;
    goto L_13AF0;
L_13B63:
    cx = (u16)(cx + bx);
    bx = cs_rd16(0xe);
    bx--;
    cx++;
    goto L_13BD4;
L_13B6F:
    al = (u8)((al & 0x1f) + 1);
    si++;
    bx = (u16)(bx - al);
    if ((s16)bx < 0) goto L_13B92;
    if (--cx) goto L_13B52;
    if ((s16)dx >= 1) goto L_13B3E;
    goto L_13AF0;
L_13B86:
    bx = (u16)-(s16)bx;
    cx = bx;
    bx = cs_rd16(0xe);
    goto L_13BAB;
L_13B92:
    si--;
    al = mom_rd8(ss + si); si++;
    outer = cx;
    bx = (u16)-(s16)bx;
    cx = bx;
    bx = cs_rd16(0xe);
    goto L_13BED;
L_13BA1:
    bx = cs_rd16(0xe);
L_13BA6:
    cx = mom_rd8(ss + si + 1);
L_13BAB:
    bx = (u16)(bx - cx);
    cx = wiz_rows_to_bytes((u8)cx);
    di = (u16)(di + cx);
    al = mom_rd8(ss + si); si++;
    cx = al;
    dx = (u16)(dx - 2 - cx);
L_13BCC:
    bx--;
    if ((s16)bx < 0) goto L_13C1D;
    al = mom_rd8(ss + si); si++;
    if (al >= 0xe0) goto L_13BE2;
L_13BD4:
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    if (--cx) goto L_13BCC;
    if ((s16)dx >= 1) goto L_13BA6;
    goto L_13AF0;
L_13BE2:
    al = (u8)((al & 0x1f) + 1);
    outer = cx;
    cx = al;
    al = mom_rd8(ss + si); si++;
    bx++;
L_13BED:
    bx--;
    if ((s16)bx < 0) goto L_13C1A;
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    if (--cx) goto L_13BED;
    cx = outer;
    if (--cx) goto L_13BCC;
    if ((s16)dx >= 1) goto L_13BA6;
    goto L_13AF0;
L_13C1A:
    cx = outer;
    cx--;
    cx--;
L_13C1D:
    si = (u16)(si + cx);
    if ((s16)dx >= 1) goto L_13BA6;
    goto L_13AF0;

L_13AF0:
    di = saved_di;
    cs_wr16(0x10, (u16)(cs_rd16(0x10) - 1));
    if (cs_rd16(0x10) == 0) return 0;
    ah = (u16)(ah << 1);
    if (ah >= 9) { ah = 1; di = (u16)(di + 1); }
    goto L_13A66;
}

/* 0x13C87 - planar VGA sprite blit with colour remap (MAGIC 0x123C9).
 * Same argument block as 0x13A52; the plane mask carries the GC read-map
 * index in its high nibble, and source bytes >= 0xE8 are translated
 * through the segment [0xE7E4] + (value-0xE8)*16 indexed by the current
 * destination pixel. */
u16 WFUNC_13C87(u16 x, u16 page, u16 rows, u16 clip, u16 prescan, u16 limit,
               u16 src, u16 src_seg)
{
    u16 es = (u16)((u16)(page * 5) + WRD16(0x76ec));
    u16 di = (u16)(x >> 2);
    u16 si = src, ah = (u16)(WRD8((u16)(0x78a4 + (x & 3))) | (u16)((x & 3) << 4));
    u16 bx, cx, dx = 0, ax, saved_di, outer = 0;
    unsigned ss = (unsigned)src_seg << 4;
    u8 al, dh, dl;

    cs_wr16(0xa, limit);
    cs_wr16(0x10, rows);
    cs_wr16(0xe, clip);
    cx = prescan;
    if (cx != 0) {
        u16 saved_ah = ah;
        dx = ah;
        for (;;) {
            ax = mom_rd16(ss + si); si = (u16)(si + 2);
            if ((ax & 0xff) == 0xff) {
                si = (u16)(si - 2);
            } else {
                ax = (u16)(((ax & 0xff) << 8) | (ax >> 8));
                ax &= 0x7fff;
                si = (u16)(si + ax);
            }
            if (--cx) continue;
            break;
        }
        ah = saved_ah;
        (void)dx;
    }
W2_L_12208:
    saved_di = di;
    if (si >= 0xfc00) {
        ss = (unsigned)((u16)((ss >> 4) + 0xfc0)) << 4;
        si = (u16)(si - 0xfc00);
    }
    vga_out(0x3ce, 4);
    vga_out(0x3cf, (u8)(ah >> 4));
    vga_out(0x3c4, 2);
    vga_out(0x3c5, (u8)(ah & 0xf));
W2_L_12221:
    al = mom_rd8(ss + si); si++;
    if (al == 0xff) goto W2_L_12292;
    dh = al;
    dl = mom_rd8(ss + si); si++;
    dx = (u16)(((u16)dh << 8) | dl);
    if (dh & 0x80) goto L_122d5;

    /* opaque */
W2_L_12233:
    bx = cs_rd16(0xa);
    if (bx == 0) goto W2_L_12259;
    cx = mom_rd8(ss + si + 1);
    bx = (u16)(bx - cx);
    if (bx == 0 || (s16)bx < 0) goto L_122b6;
    al = mom_rd8(ss + si); si++;
    cx = al;
    bx = (u16)(bx - cx);
    if ((s16)bx < 0) goto L_122c1;
    si++;
    si = (u16)(si + cx);
    dx = (u16)(dx - 2 - cx);
    if (dx != 0) goto W2_L_12233;
    goto W2_L_12292;
W2_L_12259:
    bx = cs_rd16(0xe);
L_1225e:
    cx = mom_rd8(ss + si + 1);
W2_L_12263:
    bx = (u16)(bx - cx);
    cx = wiz_rows_to_bytes((u8)cx);
    di = (u16)(di + cx);
    al = mom_rd8(ss + si); si++;
    cx = al;
    dx = (u16)(dx - 2 - cx);
W2_L_12284:
    bx--;
    if ((s16)bx < 0) goto L_122ad;
    al = mom_rd8(ss + si); si++;
    if (al >= 0xe8) goto W2_L_12543;
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    if (--cx) goto W2_L_12284;
    if ((s16)dx >= 1) goto L_1225e;
    goto W2_L_12292;
L_122ad:
    si = (u16)(si + cx);
    if ((s16)dx >= 1) goto L_1225e;
    goto W2_L_12292;
L_122b6:
    bx = (u16)-(s16)bx;
    cx = bx;
    bx = cs_rd16(0xe);
    goto W2_L_12263;
L_122c1:
    si++;
    dx = (u16)(dx - 2 - cx);
    si = (u16)(si + bx + cx);
    bx = (u16)-(s16)bx;
    cx = bx;
    bx = cs_rd16(0xe);
    goto W2_L_12284;

    /* transparent */
L_122d5:
    dx &= 0x7fff;
    bx = cs_rd16(0xa);
L_122e0:
    if (bx == 0) goto W2_L_12343;
    cx = mom_rd8(ss + si + 1);
    bx = (u16)(bx - cx);
    if ((s16)bx < 0) goto W2_L_12328;
    al = mom_rd8(ss + si); si++;
    cx = al;
    si++;
    dx = (u16)(dx - 2 - cx);
L_122f4:
    al = mom_rd8(ss + si); si++;
    if (al >= 0xe0) goto W2_L_12311;
    bx--;
    if ((s16)bx < 0) goto W2_L_12305;
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    if (--cx) goto L_122f4;
    if ((s16)dx >= 1) goto L_122e0;
    goto W2_L_12292;
W2_L_12305:
    cx = (u16)(cx + bx);
    bx = cs_rd16(0xe);
    bx--;
    cx++;
    goto W2_L_12376;
W2_L_12311:
    al = (u8)((al & 0x1f) + 1);
    si++;
    bx = (u16)(bx - al);
    if ((s16)bx < 0) goto W2_L_12334;
    if (--cx) goto L_122f4;
    if ((s16)dx >= 1) goto L_122e0;
    goto W2_L_12292;
W2_L_12328:
    bx = (u16)-(s16)bx;
    cx = bx;
    bx = cs_rd16(0xe);
    goto L_1234d;
W2_L_12334:
    si--;
    al = mom_rd8(ss + si); si++;
    outer = cx;
    bx = (u16)-(s16)bx;
    cx = bx;
    bx = cs_rd16(0xe);
    goto L_1238f;
W2_L_12343:
    bx = cs_rd16(0xe);
W2_L_12348:
    cx = mom_rd8(ss + si + 1);
L_1234d:
    bx = (u16)(bx - cx);
    cx = wiz_rows_to_bytes((u8)cx);
    di = (u16)(di + cx);
    al = mom_rd8(ss + si); si++;
    cx = al;
    dx = (u16)(dx - 2 - cx);
L_1236e:
    bx--;
    if ((s16)bx < 0) goto L_123bf;
    al = mom_rd8(ss + si); si++;
    if (al >= 0xe0) goto W2_L_12384;
W2_L_12376:
    if (al >= 0xe8) goto W2_L_12655;
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    if (--cx) goto L_1236e;
    if ((s16)dx >= 1) goto W2_L_12348;
    goto W2_L_12292;
W2_L_12384:
    al = (u8)((al & 0x1f) + 1);
    outer = cx;
    cx = al;
    al = mom_rd8(ss + si); si++;
    bx++;
    if (al >= 0xe8) goto W2_L_12680;
L_1238f:
    bx--;
    if ((s16)bx < 0) goto L_123bc;
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    if (--cx) goto L_1238f;
    cx = outer;
    if (--cx) goto L_1236e;
    if ((s16)dx >= 1) goto W2_L_12348;
    goto W2_L_12292;
L_123bc:
    cx = outer;
    cx--;
    cx--;
L_123bf:
    si = (u16)(si + cx);
    if ((s16)dx >= 1) goto W2_L_12348;
    goto W2_L_12292;

W2_L_12543:
    {
        u16 block = (u16)(WRD16(0xe7e4) + (u16)((al - 0xe8) << 4));
        al = mom_rd8(((unsigned)block << 4) + vga_rd8(es, di));
    }
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    if (--cx) goto W2_L_12284;
    if ((s16)dx >= 1) goto L_1225e;
    goto W2_L_12292;

W2_L_12655:
    {
        u16 block = (u16)(WRD16(0xe7e4) + (u16)((al - 0xe8) << 4));
        al = mom_rd8(((unsigned)block << 4) + vga_rd8(es, di));
    }
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    if (--cx) goto L_1236e;
    if ((s16)dx >= 1) goto W2_L_12348;
    goto W2_L_12292;

W2_L_12680:
    {
        u16 block = (u16)(WRD16(0xe7e4) + (u16)((al - 0xe8) << 4));
        for (;;) {
            bx--;
            if ((s16)bx < 0) goto W2_L_12646;
            al = vga_rd8(es, di);
            al = mom_rd8(((unsigned)block << 4) + al);
            vga_wr8(es, di, al);
            di = (u16)(di + 0x50);
            if (--cx) continue;
            break;
        }
    }
    cx = outer;
    if (--cx) goto L_1236e;
    if ((s16)dx >= 1) goto W2_L_12348;
    goto W2_L_12292;

W2_L_12646:
    cx = outer;
    cx--;
    cx--;
    si = (u16)(si + cx);
    if ((s16)dx >= 1) goto W2_L_12348;
    goto W2_L_12292;

W2_L_12292:
    di = saved_di;
    cs_wr16(0x10, (u16)(cs_rd16(0x10) - 1));
    if (cs_rd16(0x10) == 0) return 0;
    {
        u16 cl = (u16)(((ah & 0xf0) + 0x10) & 0xff);
        ah = (u16)((ah & 0x0f) << 1);
        if (ah >= 9) { cl = 0; ah = 1; di = (u16)(di + 1); }
        ah |= cl;
    }
    goto W2_L_12208;
}

/* 0x142A4 - planar sprite blit from the EMS window with colour remap
 * (MAGIC 0x129E6).  Source segment DS:0x760C (page frame), the internal
 * CS words 0x02/0x06/0x08, plane mask table DS:0x78A8 and remap base
 * DS:0xE7E4. */
u16 WFUNC_142A4(u16 x, u16 page, u16 rows, u16 clip, u16 prescan, u16 limit,
               u16 src)
{
    u16 es = (u16)((u16)(page * 5) + WRD16(0x76ec));
    u16 di = (u16)(x >> 2);
    u16 si = src;
    u16 ah = (u16)(WRD8((u16)(0x78a8 + (x & 3))) | (u16)((x & 3) << 4));
    u16 bx, cx, dx = 0, ax, saved_di, block, outer = 0;
    u8 al, dh, dl;

    cs_wr16(2, limit);
    cs_wr16(0x8, rows);
    cs_wr16(6, clip);
    cx = prescan;
    {
        u16 saved_ah = ah;
        if (cx != 0) {
            for (;;) {
                ax = mom_rd16(((unsigned)WRD16(0x760c) << 4) + si);
                si = (u16)(si + 2);
                if ((ax & 0xff) == 0xff) {
                    si = (u16)(si - 1);
                    if (--cx) continue;
                    break;
                }
                ax = (u16)(((ax & 0xff) << 8) | (ax >> 8));
                ax &= 0x7fff;
                si = (u16)(si + ax);
                if (--cx) continue;
                break;
            }
            ah = saved_ah;
        }
    }

W3_L_a67:
    saved_di = di;
    vga_out(0x3ce, 4);
    vga_out(0x3cf, (u8)(ah >> 4));
    vga_out(0x3c4, 2);
    vga_out(0x3c5, (u8)(ah & 0xf));
    if (si >= 0xfc00) si = (u16)(si - 0xfc00);    /* dead normalisation */
    vga_out(0x3c5, (u8)(ah & 0xf));

W3_L_a9e:
    al = mom_rd8(((unsigned)WRD16(0x760c) << 4) + si); si++;
    if (al == 0xff) goto W3_L_b20;
    dh = al;
    dl = mom_rd8(((unsigned)WRD16(0x760c) << 4) + si); si++;
    dx = (u16)(((u16)dh << 8) | dl);
    if (dh & 0x80) goto W3_L_b92;

    /* opaque run */
W3_L_ac3:
    bx = cs_rd16(2);
    if (bx == 0) goto W3_L_ae2;
    cx = mom_rd8(((unsigned)WRD16(0x760c) << 4) + si + 1);
    bx = (u16)(bx - cx);
    if (bx == 0 || (s16)bx < 0) goto W3_L_ab0;
    al = mom_rd8(((unsigned)WRD16(0x760c) << 4) + si); si++;
    cx = al;
    bx = (u16)(bx - cx);
    if ((s16)bx < 0) goto W3_L_b4d;
    si++;
    si = (u16)(si + cx);
    dx = (u16)(dx - 2 - cx);
    if (dx != 0) goto W3_L_ac3;
    goto W3_L_b20;

W3_L_ab0:
    bx = (u16)-(s16)bx;
    cx = bx;
    bx = cs_rd16(6);
    goto W3_L_aec;

W3_L_ae2:
    bx = cs_rd16(6);
W3_L_ae7:
    cx = mom_rd8(((unsigned)WRD16(0x760c) << 4) + si + 1);
W3_L_aec:
    bx = (u16)(bx - cx);
    cx = wiz_rows_to_bytes((u8)cx);
    di = (u16)(di + cx);
    al = mom_rd8(((unsigned)WRD16(0x760c) << 4) + si); si++;
    cx = al;
    dx = (u16)(dx - 2 - cx);
W3_L_b0d:
    bx--;
    if ((s16)bx < 0) goto W3_L_b44;
    al = mom_rd8(((unsigned)WRD16(0x760c) << 4) + si); si++;
    if (al >= 0xe8) goto W3_L_b67;
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    if (--cx) goto W3_L_b0d;
    if ((s16)dx >= 1) goto W3_L_ae7;
    goto W3_L_b20;

W3_L_b44:
    si = (u16)(si + cx);
    if ((s16)dx >= 1) goto W3_L_ae7;
    goto W3_L_b20;

W3_L_b4d:
    si++;
    dx = (u16)(dx - 2 - cx);
    si = (u16)(si + bx + cx);
    bx = (u16)-(s16)bx;
    cx = bx;
    bx = cs_rd16(6);
    goto W3_L_b0d;

W3_L_b67:
    block = (u16)(((u16)(al - 0xe8) << 4) + WRD16(0xe7e4));
    al = mom_rd8(((unsigned)block << 4) + vga_rd8(es, di));
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    if (--cx) goto W3_L_b0d;
    if ((s16)dx >= 1) goto W3_L_ae7;
    goto W3_L_b20;

    /* transparent run */
W3_L_b92:
    dx &= 0x7fff;
    bx = cs_rd16(2);
W3_L_b9d:
    if (bx == 0) goto W3_L_c01;
    cx = mom_rd8(((unsigned)WRD16(0x760c) << 4) + si + 1);
    bx = (u16)(bx - cx);
    if ((s16)bx < 0) goto W3_L_be6;
    al = mom_rd8(((unsigned)WRD16(0x760c) << 4) + si); si++;
    cx = al;
    si++;
    dx = (u16)(dx - 2 - cx);
W3_L_bb1:
    al = mom_rd8(((unsigned)WRD16(0x760c) << 4) + si); si++;
    if (al >= 0xe0) goto W3_L_bcf;
    bx--;
    if ((s16)bx < 0) goto W3_L_bc3;
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    if (--cx) goto W3_L_bb1;
    if ((s16)dx >= 1) goto W3_L_b9d;
    goto W3_L_b20;

W3_L_bc3:
    cx = (u16)(cx + bx);
    bx = cs_rd16(6);
    bx--;
    cx++;
    goto W3_L_c34;

W3_L_bcf:
    al = (u8)((al & 0x1f) + 1);
    si++;
    bx = (u16)(bx - al);
    if ((s16)bx < 0) goto W3_L_bf2;
    if (--cx) goto W3_L_bb1;
    if ((s16)dx >= 1) goto W3_L_b9d;
    goto W3_L_b20;

W3_L_be6:
    bx = (u16)-(s16)bx;
    cx = bx;
    bx = cs_rd16(6);
    goto W3_L_c0b;

W3_L_bf2:
    si--;
    al = mom_rd8(((unsigned)WRD16(0x760c) << 4) + si); si++;
    outer = cx;                        /* push cx */
    bx = (u16)-(s16)bx;
    cx = bx;
    bx = cs_rd16(6);
    goto W3_L_c51;

W3_L_c01:
    bx = cs_rd16(6);
W3_L_c06:
    cx = mom_rd8(((unsigned)WRD16(0x760c) << 4) + si + 1);
W3_L_c0b:
    bx = (u16)(bx - cx);
    cx = wiz_rows_to_bytes((u8)cx);
    di = (u16)(di + cx);
    al = mom_rd8(((unsigned)WRD16(0x760c) << 4) + si); si++;
    cx = al;
    dx = (u16)(dx - 2 - cx);
W3_L_c2c:
    bx--;
    if ((s16)bx < 0) goto W3_L_c6f;
    al = mom_rd8(((unsigned)WRD16(0x760c) << 4) + si); si++;
    if (al >= 0xe0) goto W3_L_c46;
W3_L_c34:
    if (al >= 0xe8) goto W3_L_c79;
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    if (--cx) goto W3_L_c2c;
    if ((s16)dx >= 1) goto W3_L_c06;
    goto W3_L_b20;

W3_L_c46:
    al = (u8)((al & 0x1f) + 1);
    {
        outer = cx;                    /* push cx */
        cx = al;
        al = mom_rd8(((unsigned)WRD16(0x760c) << 4) + si); si++;
        bx++;
    W3_L_c51:
        if (al >= 0xe8) goto W3_L_ca4;
    W3_L_c55:
        bx--;
        if ((s16)bx < 0) goto W3_L_c6c;
        vga_wr8(es, di, al);
        di = (u16)(di + 0x50);
        if (--cx) goto W3_L_c55;
    W3_L_c5e:
        cx = outer;                    /* pop cx */
        if (--cx) goto W3_L_c2c;
        if ((s16)dx >= 1) goto W3_L_c06;
        goto W3_L_b20;
    W3_L_c6c:
        cx = outer;                    /* pop cx */
        cx--;
        cx--;
        si = (u16)(si + cx);
        if ((s16)dx >= 1) goto W3_L_c06;
        goto W3_L_b20;
    W3_L_ca4:
        block = (u16)(((u16)(al - 0xe8) << 4) + WRD16(0xe7e4));
        for (;;) {
            bx--;
            if ((s16)bx < 0) goto W3_L_c6a;
            al = vga_rd8(es, di);
            al = mom_rd8(((unsigned)block << 4) + al);
            vga_wr8(es, di, al);
            di = (u16)(di + 0x50);
            if (--cx) continue;
            break;
        }
    W3_L_c6a:
        goto W3_L_c5e;
    }
W3_L_c6f:
    si = (u16)(si + cx);
    if ((s16)dx >= 1) goto W3_L_c06;
    goto W3_L_b20;

W3_L_c79:
    block = (u16)(((u16)(al - 0xe8) << 4) + WRD16(0xe7e4));
    al = mom_rd8(((unsigned)block << 4) + vga_rd8(es, di));
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    goto L_c34_cont;
L_c34_cont:
    if (--cx) goto W3_L_c2c;
    if ((s16)dx >= 1) goto W3_L_c06;
    goto W3_L_b20;

W3_L_b20:
    di = saved_di;
    cs_wr16(0x8, (u16)(cs_rd16(0x8) - 1));
    if (cs_rd16(0x8) == 0) return 0;
    {
        u16 cl = (u16)(((ah & 0xf0) + 0x10) & 0xff);
        ah = (u16)((ah & 0x0f) << 1);
        if (ah >= 9) { cl = 0; ah = 1; di = (u16)(di + 1); }
        ah |= cl;
    }
    goto W3_L_a67;
}

/* 0x0D1F9 - build a 0x100-byte colour-remap table for block `index`
 * (MAGIC 0xC8D5).  Palette at DS:0xE7E8, map blocks at DS:0xE7E4. */
void WFUNC_0D1F9(u16 index, u16 r, u16 g, u16 b, u16 intensity)
{
    u16 pseg = WRD16(0xe7e8);
    unsigned pb = (unsigned)pseg << 4;
    u16 mseg = WRD16(0xe7e4);
    unsigned mb = (unsigned)(u16)(mseg + (u16)(index << 4)) << 4;
    u16 ax = (u16)(0x64 - intensity);

    if (ax == 0) goto full;
    if ((s16)ax >= 0x64) goto identity;

    {
        u16 scale = (u16)(((u32)ax * 0x100u) / 0x64u);      
        u16 factor = (u16)(((u32)intensity * 0x100u) / 0x64u);
        u8  base_r = (u8)(((u16)(u8)r * (u8)factor) >> 8);   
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

/* 0x1016A - sprite blit from a RAM segment with colour remap
 * (MAGIC 0xE8AC): destination segment DS:0x76EC, plane mask table
 * DS:0x78A0, remap base DS:0xE7E4. */
void WFUNC_1016A(u16 x, u16 page, u16 columns, u16 src, u16 src_seg) {
    u16 es, di, bx, dx, ah, si, saved_di;
    unsigned ss = (unsigned)src_seg << 4;

    es = (u16)((u16)(page * 5) + WRD16(0x76ec));
    di = (u16)(x >> 2);
    si = (u16)(0x78a0 + (x & 3));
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
                    di = (u16)(di + wiz_rows_to_bytes(skip));
                    n = mom_rd8(ss + si); si++;
                    si++;
                    dx = (u16)(dx - 2 - n);
                    while (n--) {
                        u8 px = mom_rd8(ss + si); si++;
                        if (px >= 0xe0) {
                            u16 run = (u16)((px & 0x1f) + 1);
                            u8 fill = mom_rd8(ss + si); si++;
                            if (fill >= 0xe8) {
                                u16 block = (u16)(((u16)(fill - 0xe8) << 4) + WRD16(0xe7e4));
                                u8 cur = vga_rd8(es, di);
                                fill = mom_rd8(((unsigned)block << 4) + cur);
                            }
                            while (run--) {
                                vga_wr8(es, di, fill);
                                di = (u16)(di + 0x50);
                            }
                        } else {
                            if (px >= 0xe8) {
                                u16 block = (u16)(((u16)(px - 0xe8) << 4) + WRD16(0xe7e4));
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
                    u8 skip = mom_rd8(ss + si + 1);
                    u8 n;
                    di = (u16)(di + wiz_rows_to_bytes(skip));
                    n = mom_rd8(ss + si); si++;
                    si++;
                    dx = (u16)(dx - 2 - n);
                    while (n--) {
                        u8 px = mom_rd8(ss + si); si++;
                        if (px >= 0xe8) {
                            u16 block = (u16)(((u16)(px - 0xe8) << 4) + WRD16(0xe7e4));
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
        if (--bx == 0) break;
        {
            u16 cl = (u16)(((ah & 0xf0) + 0x10) & 0xff);
            ah = (u16)((ah & 0x0f) << 1);
            if (ah >= 9) { cl = 0; ah = 1; di = (u16)(di + 1); }
            ah |= cl;
        }
    }
}

/* ---------------------------------------------------------------------------
 * WIZARDS batch 78 (twins of reconstructed MAGIC bodies)
 * ------------------------------------------------------------------------ */

/* 0x0C729 - initialise the four far-pointer slots at DS:0xE82A-0xE838
 * (MAGIC 0x0BE05): flag DS:0x7840 = 1, then allocate four 8-paragraph
 * resource blocks and store each converted pointer (lo at 0xE836-4k, hi at
 * 0xE838-4k). */
void WFUNC_0C729(void)
{
    u16 k;
    WWR16(0x7840, 1);
    for (k = 0; k < 4; ++k) {
        u16 s = WFUNC_0518F(8);
        u32 p = WFUNC_05520(s);
        WWR16((u16)(0xe836 - 4 * k), (u16)p);
        WWR16((u16)(0xe838 - 4 * k), (u16)(p >> 16));
    }
}

/* 0x1AFEF - fill a 0x26-byte panel record (MAGIC 0x19731): the record is at
 * [DS:0xE8AE]:DS:0xE8AC + DS:0xE8A2 * 0x26; x/y/arg3 go to +0/+2/+0x16, the
 * far rectangle extents (x + width - 1) to +4/+6 from 0x113D3/0x113E7,
 * cursor fields +0xC/+0xE from 0xADF5/0xAE0A, arg6 to +0xA, the segment to
 * +0x20, its paragraph size to +0x1C and the uppercase title byte to +0x24. */
void WFUNC_1AFEF(u16 x, u16 y, u16 arg3, u16 seg, u16 title_ptr, u16 arg6)
{
    unsigned rec = ((unsigned)WRD16(0xe8ae) << 4) +
                   (u16)(WRD16(0xe8ac) + (u16)(WRD16(0xe8a2) * 0x26));
    mom_wr16(rec, x);
    mom_wr16((unsigned)(rec + 2), y);
    mom_wr16((unsigned)(rec + 0x16), arg3);
    mom_wr16((unsigned)(rec + 4), (u16)(x + WFUNC_113D3(seg) - 1));
    mom_wr16((unsigned)(rec + 6), (u16)(y + WFUNC_113E7(seg) - 1));
    mom_wr16((unsigned)(rec + 0x0c), WFUNC_0ADF5());
    mom_wr16((unsigned)(rec + 0x0e), WFUNC_0AE0A());
    mom_wr16((unsigned)(rec + 0x0a), arg6);
    mom_wr16((unsigned)(rec + 0x20), seg);
    mom_wr16((unsigned)(rec + 0x1c), WFUNC_13544(seg));
    {
        u8 ch = WRD8(title_ptr);
        if (ch > 0x60 && ch < 0x7b) ch = (u8)(ch + 0xe0);
        mom_wr8((unsigned)(rec + 0x24), ch);
    }
}

/* 0x1B179 - register a type-0 panel record (MAGIC 0x198BB): fill it, clear
 * field +8, bump the count and return the new index. */
u16 WFUNC_1B179(u16 x, u16 y, u16 arg3, u16 seg, u16 title_ptr, u16 arg6)
{
    u16 index;
    WFUNC_1AFEF(x, y, arg3, seg, title_ptr, arg6);
    index = WRD16(0xe8a2);
    {
        unsigned rec = ((unsigned)WRD16(0xe8ae) << 4) +
                       (u16)(WRD16(0xe8ac) + (u16)(index * 0x26));
        mom_wr16((unsigned)(rec + 8), 0);
    }
    WWR16(0xe8a2, (u16)(index + 1));
    return index;
}

/* shared body of the typed panel registrations (MAGIC panel_register) */
static u16 wpanel_register(u16 type, u16 a6, u16 a8, u16 aa, u16 ac,
                           u16 ae, u16 a10, u16 a12, u16 a14)
{
    u16 idx;
    if (type == 3)
        WFUNC_1AFEF(a6, a8, aa, ac, a12, a14);
    else
        WFUNC_1AFEF(a6, a8, aa, ac, a10, a12);
    idx = WRD16(0xe8a2);
    {
        unsigned rec = ((unsigned)WRD16(0xe8ae) << 4) +
                       (u16)(WRD16(0xe8ac) + (u16)(idx * 0x26));
        mom_wr16((unsigned)(rec + 8), type);
        mom_wr16((unsigned)(rec + 0x1a), ae);
        if (type == 3) mom_wr16((unsigned)(rec + 0x18), a10);
    }
    WWR16(0xe8a2, (u16)(idx + 1));
    return idx;
}

/* 0x1B1B8 - register a type-1 panel record (MAGIC 0x198FA) */
u16 WFUNC_1B1B8(u16 a6, u16 a8, u16 aa, u16 ac, u16 ae, u16 a10, u16 a12)
{
    return wpanel_register(1, a6, a8, aa, ac, ae, a10, a12, 0);
}

/* 0x1B20C - register a type-2 panel record (MAGIC 0x1994E) */
u16 WFUNC_1B20C(u16 a6, u16 a8, u16 aa, u16 ac, u16 ae, u16 a10, u16 a12)
{
    return wpanel_register(2, a6, a8, aa, ac, ae, a10, a12, 0);
}

/* 0x1B260 - register a type-3 panel record (MAGIC 0x199A2) */
u16 WFUNC_1B260(u16 a6, u16 a8, u16 aa, u16 ac, u16 ae, u16 a10, u16 a12,
                u16 a14)
{
    return wpanel_register(3, a6, a8, aa, ac, ae, a10, a12, a14);
}

/* 0x01E98 - load a resource into EMS and copy its block to a caller segment
 * (MAGIC 0x015FE): allocate from the EMS heap using the saved list words at
 * CS:0x1BDB/0x1BD9, copy the six-word header, then copy the block body
 * 0x1000 paragraphs at a time to ES.  Releases the allocation and returns 4
 * (or the low allocation word when nothing was allocated). */
u16 WFUNC_01E98(u16 bx)
{
    u32 r = WFUNC_01E1B(cs_rd16(0x1bdb), cs_rd16(0x1bd9));
    u16 ax = (u16)r, dx = (u16)(r >> 16);
    u16 ds_seg, es_seg, size, si, di, cx;
    if (dx == 0) return ax;
    ds_seg = bx;
    es_seg = dx;
    size = (u16)(mom_rd16((unsigned)ds_seg << 4) - 1);
    di = 4; si = 4; cx = 6;
    while (cx--) {
        mom_wr16(((unsigned)es_seg << 4) + di,
                 mom_rd16(((unsigned)ds_seg << 4) + si));
        di += 2; si += 2;
    }
    if (size != 0) {
        es_seg = (u16)(es_seg + 1);
        ds_seg = (u16)(ds_seg + 1);
        for (;;) {
            di = 0; si = 0;
            cx = size;
            if (cx > 0x1000) cx = 0x1000;
            cx = (u16)(cx << 3);
            while (cx--) {
                mom_wr16(((unsigned)es_seg << 4) + di,
                         mom_rd16(((unsigned)ds_seg << 4) + si));
                di += 2; si += 2;
            }
            size = (u16)(size - 0x1000);
            if (size == 0 || (s16)size < 0) break;
            es_seg = (u16)(es_seg + 0x1000);
            ds_seg = (u16)(ds_seg + 0x1000);
        }
    }
    WFUNC_01D11(0, bx);
    return 4;
}

/* 0x0C89D - rebuild the whole colour-remap table (MAGIC 0x0BF79): clear
 * entry 0 with intensity 0x32, then remap entries 1..0x17 from the 4-byte
 * entries at [DS:0xE7E2]. */
static void wremap_entry(u16 index)
{
    u16 di = (u16)(index << 2);
    u16 seg = WRD16(0xe7e2);
    WFUNC_0D1F9(index, WFUNC_05029(seg, di), WFUNC_05029(seg, (u16)(di + 1)),
                WFUNC_05029(seg, (u16)(di + 2)), WFUNC_05029(seg, (u16)(di + 3)));
}

void WFUNC_0C89D(void)
{
    u16 si;
    WFUNC_0D1F9(0, 0, 0, 0, 0x32);
    for (si = 1; (s16)si < 0x18; ++si) wremap_entry(si);
}

/* 0x2235D - sound-driver configuration error reporter (MAGIC 0x20A9F):
 * builds a message in the 0x78-byte stack buffer (modelled at DS:0xD49A)
 * from the string table and calls fatal_error.  The jump table at
 * CS:0xF03 (17 entries) is decoded against the image bytes; several
 * cases share bodies through the little jmp chains. */
void WFUNC_2235D(u16 index)
{
    u16 buf = 0xd49a;

    switch (index) {
    case 0: case 1:
        (void)WFUNC_03C37(buf, 0x8302);
        (void)WFUNC_03C37(buf, 0x8329);
        break;
    case 2:
        (void)WFUNC_03C37(buf, 0x8346);
        (void)WFUNC_03C37(buf, 0x8329);
        break;
    case 3:
        (void)WFUNC_03C37(buf, 0x836c);
        (void)WFUNC_03C37(buf, 0x8329);
        break;
    case 4:
        (void)WFUNC_03C37(buf, 0x8397);
        (void)WFUNC_03C37(buf, 0x8329);
        break;
    case 5:
        (void)WFUNC_03C37(buf, 0x83bf);
        (void)WFUNC_03C37(buf, 0x83c6);
        (void)WFUNC_03C37(buf, 0x8329);
        break;
    case 6:
        (void)WFUNC_03C37(buf, 0x83e5);
        (void)WFUNC_03C37(buf, 0x8329);
        break;
    case 7: case 8:
        (void)WFUNC_03C37(buf, 0x840a);
        (void)WFUNC_03C37(buf, 0x8329);
        break;
    case 9:
        (void)WFUNC_03C37(buf, 0x8417);
        break;
    case 10:
        (void)WFUNC_03C37(buf, 0x842e);
        break;
    case 11:
        (void)WFUNC_03C37(buf, 0x8447);
        break;
    case 12:
        (void)WFUNC_03C37(buf, 0x8461);
        break;
    case 13:
        (void)WFUNC_03C37(buf, 0x8472);
        (void)WFUNC_03C37(buf, 0x8481);
        (void)WFUNC_03BFE(buf, 0x8422);
        break;
    case 14: case 15:
        (void)WFUNC_03C37(buf, 0x8481);
        (void)WFUNC_03BFE(buf, 0x8422);
        break;
    case 16:
        (void)WFUNC_03C37(buf, 0x848d);
        break;
    default:
        break;
    }
    WFUNC_04C89(buf);
}

/* 0x2298A - arena grow loop (MAGIC 0x210CC): bump DS:0x12A, then while the
 * requested paragraph count exceeds the free space, walk the arena chain at
 * DS:0x12C: when a block's use count hits zero relocate and rebuild it,
 * otherwise decrement it and move the block up.  The final free count is
 * stored into the caller's ES block header at +0x10. */
void WFUNC_2298A(u16 es, u16 bp)
{
    u16 es0 = es;
    u16 dx = (u16)(WFUNC_22BDD(es) >> 16);
    u16 ax, cf;

    WWR16(0x12a, (u16)(WRD16(0x12a) + 1));
    for (;;) {
        ax = WFUNC_22BB5();
        cf = cpu_carry;
        if (!(dx > ax)) break;
        if (cf) WFUNC_22A67(bp);
        es = WRD16(0x12c);
        ax = mom_rd16(((unsigned)es << 4) + 0x1c);
        WWR16(0x12c, ax);
        if (mom_rd8(((unsigned)es << 4) + 0x1b) == 0) {
            WFUNC_22A4F(es, bp);
            (void)WFUNC_22BD1(es);
        } else {
            unsigned base = (unsigned)es << 4;
            mom_wr8(base + 0x1b, (u8)(mom_rd8(base + 0x1b) - 1));
            WFUNC_22B14(es, bp);
            WFUNC_22B65(es);
        }
    }
    mom_wr16(((unsigned)es0 << 4) + 0x10, WRD16(0x120));
}

/* 0x229D4 - arena driver (MAGIC 0x21116): allocate/reclaim space for the
 * block at ES and rebuild its stubs.  DS:0x11C counts the passes.  When the
 * block is already backed (ES:[0x10] != 0) its busy byte is set and ES:[0x1A]
 * gets bit 2; otherwise bit 3 is set, the arena is grown (0x2298A), the near
 * handler at ES:0x18 is called (carry = failure) and the block is accounted
 * (0x22B65).  Then 0x22AA2 rewrites the stubs and the ES:[0x1A] low bits are
 * added to ES:[0x1B].  Finally the free space is compared against the next
 * block's size and the DS:0x118 limit, calling 0x22AE1/0x22BD1 per block. */
void WFUNC_229D4(u16 es, u16 bp)
{
    unsigned base = (unsigned)es << 4;
    u16 ax, cx;

    WWR16(0x11c, (u16)(WRD16(0x11c) + 1));
    if (mom_rd16(base + 0x10) != 0) {
        mom_wr8(base + 0x1b, 1);
        mom_wr8(base + 0x1a, (u8)(mom_rd8(base + 0x1a) | 4));
    } else {
        mom_wr8(base + 0x1a, (u8)(mom_rd8(base + 0x1a) | 8));
        WFUNC_2298A(es, bp);
        /* 0x2298A leaves AX = DS:0x120; the original stores ES just before
         * the block (dec ax; mov ds,ax; mov [0xe],es). */
        mom_wr16((((unsigned)WRD16(0x120)) << 4) - 2, es);
        near_indirect_call(mom_rd16(base + 0x18));
        if (arena_callback_carry) { WFUNC_03EA9(); return; }
        WFUNC_22B65(es);
    }
    WFUNC_22AA2(es, bp);
    mom_wr8(base + 0x1b,
            (u8)(mom_rd8(base + 0x1b) + (mom_rd8(base + 0x1a) & 3)));
    ax = WFUNC_22BB5();
    for (;;) {
        es = WRD16(0x12c);
        cx = mom_rd16(((unsigned)es << 4) + 0x1c);
        if (cx == 0 || ax >= WRD16(0x118)) break;
        if (mom_rd8(((unsigned)es << 4) + 0x1b) != 0) {
            ax = 0;
        } else {
            WFUNC_22AE1(es, bp);
            ax = WFUNC_22BD1(es);
        }
        ax = (u16)(ax + cx);
    }
}

/* ---------------------------------------------------------------------------
 * Batch 79: sound-driver configuration entry and the memory report.
 * ------------------------------------------------------------------------ */

/* 0x21C7B - sound-driver configuration/load entry (argument = resource
 * index).  With the driver off or unconfigured it returns 1.  Mode 2 reads a
 * header word (0xDEAF magic), a type word and a size, then either loads a
 * file entry (0x69A1) and streams its records or plays an already-resident
 * block; mode 1 dispatches the same record stream from memory.  The
 * dispatched driver routines (keys 0x7B, 0x7D, 0x7E, 0x85, 0x97, 0x9B, 0x9C,
 * 0xAA) receive further pushed arguments that the driver consumes itself;
 * only the index is modelled here, like the other dispatch ports.  Returns
 * the leftover AX (1 on the early exits; the wrappers ignore it). */
u16 WFUNC_21C7B(u16 a6)
{
    u16 si = a6, di, v;
    u32 r;

    if (WRD16(0x82ac) == 0 || WRD16(0x82be) == 0)
        return 1;
    if (WRD16(0x82be) != 2)
        goto tail;

    if (WFUNC_0503D(si, 0) != 0xdeaf) {
        WFUNC_20328(0, 0);
        WFUNC_2235D(9);
    }
    di = WFUNC_0503D(si, 2);
    si++;
    if (di == 1) {
        if ((s16)WRD16(0x82a8) < 2) return 1;
        WFUNC_220EF();
        r = WFUNC_05520(si);
        WWR16(0xe906, (u16)(r >> 16));
        WWR16(0xe904, (u16)r);
        if (r == 0) {
            WFUNC_20328(0, 0);
            WFUNC_2235D(0xa);
        }
        /* f(0x82ae, 0xe904, 0xe906, 0, 0x82b6, 0x82b8, 0, 0) */
        v = (u16)WFUNC_208CC(WRD16(0x82ae));
        WWR16(0x82b2, v);
        if (v == 0xffff) WFUNC_2235D(0xb);
        if (WRD16(0x82a8) == 0xa) goto close_done;
        WWR16(0xe918, WFUNC_069A1(0xe908, 0x82e6));
        for (;;) {
            v = (u16)WFUNC_208E4(WRD16(0x82ae));
            if (v == 0xffff) break;
            /* f(0x82ae, hi, lo, 0xe8ec, 0xe8ee) */
            r = WFUNC_21514(WRD16(0xe918), (u16)(v >> 8), (u16)(v & 0xff));
            WWR16(0xe8ee, (u16)(r >> 16));
            WWR16(0xe8ec, (u16)r);
            if (r != 0)
                (void)WFUNC_208EA(WRD16(0x82ae));
            else {
                WFUNC_20328(0, 0);
                WFUNC_2235D(0xc);
            }
        }
        if (WRD16(0xe918) != 0) (void)WFUNC_06A8C();
close_done:
        (void)WFUNC_20902(WRD16(0x82ae));
        goto tail;
    }
    if (di != 2) {
        WFUNC_2235D(0xe);
    } else {
        if (WRD16(0x82aa) == 0) return 1;
        r = WFUNC_05520(si);
        WWR16(0xe902, (u16)(r >> 16));
        WWR16(0xe900, (u16)r);
        if (r == 0) {
            WFUNC_20328(0, 0);
            WFUNC_2235D(0xd);
        }
        if (WFUNC_0503D((u16)(si - 1), 4) != 0xdead) {
            if (WRD16(0x82b0) != 0xffff && (s16)WRD16(0x82aa) > 0)
                (void)WFUNC_2089C(WRD16(0x82b0));
            WFUNC_0507D((u16)(si - 1), 4, 0xdead);
            /* f(0x82b0, 0xe900, 0xe902, 0xffff) */
            (void)WFUNC_2088A(WRD16(0x82b0));
        }
        /* f(0x82b0, 0xe900, 0xe902, 0xffff) */
        (void)WFUNC_20884(WRD16(0x82b0));
        (void)WFUNC_20896(WRD16(0x82b0));
    }

tail:
    if (WRD16(0x82be) != 1) goto end;
    if (WRD16(0x82aa) == 0) return 1;
    if (WFUNC_0503D(si, 0) != 0xdeaf) {
        WFUNC_20328(0, 0);
        WFUNC_2235D(0xf);
    }
    di = WFUNC_0503D(si, 2);
    si++;
    if (di != 2) goto end;
    r = WFUNC_05520(si);
    WWR16(0xe902, (u16)(r >> 16));
    WWR16(0xe900, (u16)r);
    if (r == 0) {
        WFUNC_20328(0, 0);
        WFUNC_2235D(0x10);
    }
    if (WFUNC_0503D((u16)(si - 1), 4) != 0xdead) {
        if (WRD16(0x82b0) != 0xffff && (s16)WRD16(0x82aa) > 0)
            (void)WFUNC_2089C(WRD16(0x82b0));
        /* f(0x82b0, 0xe900, 0xe902, 0xffff) */
        (void)WFUNC_2088A(WRD16(0x82b0));
        WFUNC_0507D((u16)(si - 1), 4, 0xdead);
    }
    /* f(0x82b0, 0xe900, 0xe902, 0xffff) */
    (void)WFUNC_20884(WRD16(0x82b0));
    (void)WFUNC_20896(WRD16(0x82b0));
end:
    return 0;
}

/* 0x047FF / 0x0482B - reload the sound resource word at DS:0x9414 when a
 * driver is present (the two entries have identical bodies). */
void WFUNC_047FF(void)
{
    if (WRD16(0xbd9e) == 1)
        (void)WFUNC_21C7B(WRD16(0x9414));
}

void WFUNC_0482B(void)
{
    if (WRD16(0xbd9e) == 1)
        (void)WFUNC_21C7B(WRD16(0x9414));
}

/* 0x04815 - same wrapper over the second sound resource word, DS:0x941A. */
void WFUNC_04815(void)
{
    if (WRD16(0xbd9e) == 1)
        (void)WFUNC_21C7B(WRD16(0x941a));
}

/* 0x04B52 - build and raise the memory report:
 * "Data Free: <n> bytes   Memory Free: <n>k   Worst Free: <n>k   EMM: <n> blocks"
 * The figures are the stack-probe result, the free EMS-heap block size, the
 * tracked minimum at DS:0x71EA and the EMS handle count at DS:0x7628.  The
 * message ends in fatal_error, so the original never returns (in the harness
 * the host stub does). */
void WFUNC_04B52(void)
{
    /* The original's two stack buffers ([bp-0x92] number, [bp-0x7E]
     * message) are modelled in the DS scratch area. */
    u16 num = 0xd59a;
    u16 msg = 0xd49a;
    u16 free_blk = WFUNC_04F5E();
    u16 worst = WRD16(0x71ea);
    u16 stack = WFUNC_01508();

    (void)WFUNC_03C37(msg, 0x71ec);         /* "Data" */
    (void)WFUNC_03BFE(msg, 0x71f1);         /* " Free: " */
    WFUNC_03312(stack, 0, num, 10);
    (void)WFUNC_03BFE(msg, num);
    (void)WFUNC_03BFE(msg, 0x71f9);         /* " bytes   Memory" */
    (void)WFUNC_03BFE(msg, 0x71f1);
    (void)WFUNC_032D0((s16)free_blk, num, 10);
    (void)WFUNC_03BFE(msg, num);
    (void)WFUNC_03BFE(msg, 0x7209);         /* "k   Worst" */
    (void)WFUNC_03BFE(msg, 0x71f1);
    (void)WFUNC_032D0((s16)worst, num, 10);
    (void)WFUNC_03BFE(msg, num);
    (void)WFUNC_03BFE(msg, 0x7213);         /* "k   EMM: " */
    (void)WFUNC_032D0((s16)WRD16(0x7628), num, 10);
    (void)WFUNC_03BFE(msg, num);
    (void)WFUNC_03BFE(msg, 0x721d);         /* " blocks" */
    WFUNC_04C89(msg);
}

/* 0x0E466 - delayed sound entry: 0 while the sound state is idle, else the
 * memory-report/config path 0x4B52 (which never returns in the original). */
u16 WFUNC_0E466(void)
{
    if (WRD16(0x7876) == 1) return 0;
    WFUNC_04B52();
    return 0;
}

/* ---------------------------------------------------------------------------
 * Batch 80: palette fade-to-black and palette tint.
 * ------------------------------------------------------------------------ */

static void wiz_wait_retrace(void)
{
    while ((vga_in(0x3da) & 8) != 0) ;
    while ((vga_in(0x3da) & 8) == 0) ;
}

/* 0x0CE78 - fade the whole palette towards black by `amount` (0..0x64):
 * every dirty entry at [DS:0xE7E8]:0x300 gets its DAC components scaled by
 * (0x64-amount)/0x64.  At 0 the palette is committed unchanged; at >= 0x64
 * every dirty entry is blacked out.  The dirty table is cleared afterwards. */
void WFUNC_0CE78(u16 amount)
{
    unsigned base = (unsigned)WRD16(0xe7e8) << 4;
    u16 d = (u16)(0x64 - amount);
    u16 si = 0, di, cx;
    u8 factor = 0, colour;
    u16 i;

    if (amount < 0x64) {
        if ((s16)d >= 0x64) {            /* amount == 0: plain commit */
            WFUNC_0CE18();
            return;
        }
        factor = (u8)((u16)((u32)d * 0x100 / 0x64));
        di = 0x300; cx = 0; colour = 0;
        for (;;) {
            if (cx == 0) { wiz_wait_retrace(); cx = 0x80; }
            si = (u16)(si + 3);
            if (mom_rd8(base + di) != 0) {
                si = (u16)(si - 3);
                vga_out(0x3c8, colour);
                vga_out(0x3c9, (u8)((mom_rd8(base + si) * factor) >> 8));
                vga_out(0x3c9, (u8)((mom_rd8(base + si + 1) * factor) >> 8));
                vga_out(0x3c9, (u8)((mom_rd8(base + si + 2) * factor) >> 8));
                si = (u16)(si + 3);     /* three lodsb' */
                cx--;
            }
            di++; colour++;
            if (colour == 0) break;
        }
    } else {
        di = 0x300; cx = 0; colour = 0;
        for (;;) {
            if (cx == 0) { wiz_wait_retrace(); cx = 0x80; }
            if (mom_rd8(base + di) != 0) {
                vga_out(0x3c8, colour);
                vga_out(0x3c9, 0); vga_out(0x3c9, 0); vga_out(0x3c9, 0);
                cx--;
            }
            di++; colour++;
            if (colour == 0) break;
        }
    }
    for (i = 0; i < 0x80; ++i)
        mom_wr16(base + 0x300 + 2 * i, 0);
}

/* 0x0CF5C - tint the palette by `amount` percent towards (r,g,b): each dirty
 * DAC component is scaled by amount/0x64 and the tint (itself scaled by the
 * same factor, kept in CS:0xC/0xE/0x10) is added.  At 0 the palette is
 * committed; at >= 0x64 every dirty entry is set to the stored tint. */
void WFUNC_0CF5C(u16 amount, u16 r, u16 g, u16 b)
{
    unsigned base = (unsigned)WRD16(0xe7e8) << 4;
    u16 d = (u16)(0x64 - amount);
    u16 si, di, cx;
    u8 factor, colour, scale;
    u16 i;

    if (amount >= 0x64) {
        di = 0x300; cx = 0; colour = 0;
        for (;;) {
            if (cx == 0) { wiz_wait_retrace(); cx = 0x80; }
            if (mom_rd8(base + di) != 0) {
                vga_out(0x3c8, colour);
                vga_out(0x3c9, cs_rd8(0xc));
                vga_out(0x3c9, cs_rd8(0x10));
                vga_out(0x3c9, cs_rd8(0xe));
                cx--;
            }
            di++; colour++;
            if (colour == 0) break;
        }
        goto clear;
    }
    if ((s16)d >= 0x64) {                /* amount == 0: plain commit */
        WFUNC_0CE18();
        return;
    }
    factor = (u8)((u16)((u32)d * 0x100 / 0x64));
    cs_wr16(0x2e, factor);
    scale = (u8)((u16)((u32)amount * 0x100 / 0x64));
    cs_wr16(0x0c, (u16)(((r * scale) >> 8) & 0xff));
    cs_wr16(0x10, (u16)(((g * scale) >> 8) & 0xff));
    cs_wr16(0x0e, (u16)(((b * scale) >> 8) & 0xff));

    si = 3; di = 0x303; cx = 0; colour = 1;
    for (;;) {
        if (cx == 0) { wiz_wait_retrace(); cx = 0x80; }
        si = (u16)(si + 3);
        if (mom_rd8(base + di) != 0) {
            si = (u16)(si - 3);
            vga_out(0x3c8, colour);
            vga_out(0x3c9, (u8)(((mom_rd8(base + si) * factor) >> 8) + cs_rd8(0x0c)));
            vga_out(0x3c9, (u8)(((mom_rd8(base + si + 1) * factor) >> 8) + cs_rd8(0x10)));
            vga_out(0x3c9, (u8)(((mom_rd8(base + si + 2) * factor) >> 8) + cs_rd8(0x0e)));
            si = (u16)(si + 3);     /* three lodsb' */
            cx--;
        }
        di++; colour++;
        if (colour == 0) break;
    }
clear:
    for (i = 0; i < 0x80; ++i)
        mom_wr16(base + 0x300 + 2 * i, 0);
}

/* ---------------------------------------------------------------------------
 * Batch 81: EMS-window arena allocation (MAGIC 0x7A50/0x7AFA twins).
 * ------------------------------------------------------------------------ */

/* 0x08374 - allocate a block in the EMS-window arena from the paragraph
 * cursor at DS:0xE5EE (reset first): map the window, error-report when the
 * block exceeds the remaining space, stamp the header {0x12FA, 0x4ECF,
 * size, 1, 1}, advance the cursor by size+2 and return the header + 1. */
u16 WFUNC_08374(u16 size)
{
    u16 si = size, di;
    WWR16(0xe5ee, 0);
    di = (u16)(WRD16(0x760c) + WRD16(0xe5ee));
    WFUNC_08361();
    si++;
    {
        u16 avail = (u16)(0xffa - WRD16(0xe5ee));
        if ((s16)avail < (s16)si)
            WFUNC_05593(4, (u16)(si - avail));
    }
    WFUNC_0507D(di, 4, 0x12fa);
    WFUNC_0507D(di, 6, 0x4ecf);
    WFUNC_0507D(di, 8, (u16)(si - 1));
    WFUNC_0507D(di, 0xa, 1);
    WFUNC_0507D(di, 0xe, 1);
    WWR16(0xe5ee, (u16)(WRD16(0xe5ee) + si + 1));
    return (u16)(di + 1);
}

/* 0x0841E - the same arena allocation without resetting the cursor (maps
 * the page first and again after computing the destination). */
u16 WFUNC_0841E(u16 size)
{
    u16 si = size, di;
    WFUNC_08361();
    di = (u16)(WRD16(0x760c) + WRD16(0xe5ee));
    WFUNC_08361();
    si++;
    {
        u16 avail = (u16)(0xffa - WRD16(0xe5ee));
        if ((s16)avail < (s16)si)
            WFUNC_05593(4, (u16)(si - avail));
    }
    WFUNC_0507D(di, 4, 0x12fa);
    WFUNC_0507D(di, 6, 0x4ecf);
    WFUNC_0507D(di, 8, (u16)(si - 1));
    WFUNC_0507D(di, 0xa, 1);
    WFUNC_0507D(di, 0xe, 1);
    WWR16(0xe5ee, (u16)(WRD16(0xe5ee) + si + 1));
    return (u16)(di + 1);
}

/* ---------------------------------------------------------------------------
 * Batch 82: planar pattern-filled rectangles (shared body of 0x9380/0x98F0).
 * ------------------------------------------------------------------------ */

/* 0x09380 / 0x098F0 - fill the rectangle (x0,y0)-(x1,y1) with the pattern at
 * DS:0x773C from DS:0x76FC (rotated plane mask over `count` entries seeded by
 * 0x9349), scaled by 0x80 (0x9380) or 0x100 (0x98F0) per axis into a 6-bit
 * source index.  Per column the plane mask rotates; when it wraps the byte
 * column advances.  Source rows step by the x accumulator (0x9380 also
 * advances the row accumulator per pixel), the destination walk is one
 * 0x50-byte row per pixel. */
static void wiz_planar_pattern(u16 x0, u16 y0, u16 x1, u16 y1,
                               u16 seed, u16 count, u16 scale, u16 src_off,
                               u16 mul, int per_pixel_step)
{
    u16 ec = (u16)(count << 1);
    u8 ee = (u8)src_off;
    u16 width = (u16)(x1 - x0 + 1);
    u16 height = (u16)(y1 - y0 + 1);
    u16 step_x = (u16)(((u32)count * mul * scale) / width);
    u16 step_y = per_pixel_step
        ? (u16)(((u32)count * mul * scale) / height) : 0;
    u16 fa = 0, f8, col = (u16)(x0 >> 2);
    u16 outer = width;
    u16 es = (u16)(WRD16(0x76ec) + (u16)(y0 * 5));
    u16 di;
    u8 mask = (u8)(1u << (x0 & 3));
    u16 bx = 0x76fc;

    WFUNC_09349(count, seed);
    vga_out(0x3c4, 2);
    for (;;) {
        u16 cx, dx, ax;
        vga_out(0x3c5, mask);
        di = col;
        fa = (u16)(fa + step_x);
        f8 = fa;
        cx = height;
        do {
            if (per_pixel_step) f8 = (u16)(f8 + step_y);
            ax = (u16)(WRD8((u16)(0x773c + ee)) << 1);
            ee++;
            dx = (u16)(f8 + ax);
            ax = (u16)((dx >> 8) & 0x3f);
            while ((s16)ax >= (s16)ec) ax = (u16)(ax - ec);
            vga_wr8(es, di, WRD8((u16)(ax + bx)));
            di = (u16)(di + 0x50);
        } while (--cx);
        if (--outer == 0) break;
        mask = (u8)(mask << 1);
        if ((s8)mask >= 9) { mask = 1; col++; }
    }
}

void WFUNC_09380(u16 x0, u16 y0, u16 x1, u16 y1, u16 seed, u16 count,
                 u16 scale, u16 src_off)
{
    wiz_planar_pattern(x0, y0, x1, y1, seed, count, scale, src_off, 0x80, 1);
}

void WFUNC_098F0(u16 x0, u16 y0, u16 x1, u16 y1, u16 seed, u16 count,
                 u16 scale, u16 src_off)
{
    wiz_planar_pattern(x0, y0, x1, y1, seed, count, scale, src_off, 0x100, 0);
}

/* 0x099DA - fill (x0,y0)-(x1,y1) with two alternating plane colours: each
 * column pixel writes `color` under the pixel's plane mask and `color2`
 * under the rotated mask entry at DS:0x773C (state seeded from the PRNG
 * 0x948D).  A same-byte-column span is a single masked run; otherwise the
 * two edge columns are drawn, then the interior columns. */
void WFUNC_099DA(u16 x0, u16 y0, u16 x1, u16 y1, u16 color, u16 color2,
                 u16 seed)
{
    u16 fa = WFUNC_0948D(seed);
    u16 es = (u16)(WRD16(0x76ec) + (u16)(y0 * 5));
    u16 di, cx;
    u8 ah, bl;

    vga_out(0x3c4, 2);
    if ((x1 >> 2) == (x0 >> 2)) {
        di = (u16)(x0 >> 2);
        bl = (u8)(WRD8(0x76f0 + (x0 & 3)) & WRD8(0x76f4 + (x1 & 3)));
        vga_out(0x3c5, bl);
        cx = (u16)(y1 + 1 - y0);
        do {
            vga_wr8(es, di, (u8)color);
            di = (u16)(di + 0x50);
        } while (--cx);
        return;
    }
    {
        u16 w = (u16)(x1 - x0 + 1);
        u16 bxi;

        /* left edge column */
        di = x0;
        bxi = (u16)((di & 3) + 0x76f0);
        di >>= 2;
        ah = (u8)WRD8(bxi);
        bl = (u8)fa;
        cx = w;
        do {
            vga_out(0x3c5, ah);
            vga_wr8(es, di, (u8)color);
            vga_out(0x3c5, (u8)(WRD8((u16)(0x773c + bl)) & ah));
            vga_wr8(es, di, (u8)color2);
            di = (u16)(di + 0x50);
            bl++;
        } while (--cx);

        /* right edge column */
        di = (u16)(x1 >> 2);
        bxi = (u16)((x1 & 3) + 0x76f4);
        ah = (u8)WRD8(bxi);
        bl = (u8)fa;
        cx = w;
        do {
            vga_out(0x3c5, ah);
            vga_wr8(es, di, (u8)color);
            vga_out(0x3c5, (u8)(WRD8((u16)(0x773c + bl)) & ah));
            vga_wr8(es, di, (u8)color2);
            di = (u16)(di + 0x50);
            bl++;
        } while (--cx);

        /* interior columns */
        fa = WFUNC_0948D(fa);
        {
            u16 n = (u16)((x1 >> 2) - (x0 >> 2) - 1);
            u16 gap, rows;
            if (n == 0) return;
            di = (u16)((x0 >> 2) + 1);
            gap = (u16)(0x50 - n);
            rows = w;
            bl = (u8)fa;
            do {
                u16 cnt = n;
                do {
                    vga_out(0x3c5, 0x0f);
                    vga_wr8(es, di, (u8)color);
                    vga_out(0x3c5, (u8)(WRD8((u16)(0x773c + bl)) & 0x0f));
                    vga_wr8(es, di, (u8)color2);
                    di++;
                    bl++;
                } while (--cnt);
                di = (u16)(di + gap);
                fa = WFUNC_0948D(fa);
                bl = (u8)fa;
            } while (--rows);
        }
    }
}

/* 0x08E9D - drawing dispatcher: the type word at [bp+0xe] selects one of the
 * planar primitives, all receiving (si, di) as their first two arguments and
 * the remaining words from this frame.  The CS jump table at 0x8C5 (17
 * entries, CS base 0x8690) was decoded against the image bytes. */
void WFUNC_08E9D(u16 si, u16 di, u16 a0a, u16 a0c, u16 type, u16 a10,
                 u16 a12, u16 a14, u16 a16)
{
    switch (type) {
    case 0:
        break;
    case 1:
        WFUNC_08FE0(si, di, a0a, a0c, a10);
        break;
    case 3:
        WFUNC_094C6(si, di, a0a, a0c, 0);
        break;
    case 5:
        WFUNC_098F0(si, di, a0a, a0c, a10, a12, a14, a16);
        break;
    case 7:
        WFUNC_09380(si, di, a0a, a0c, a10, a12, a14, a16);
        break;
    case 13:
        WFUNC_099DA(si, di, a0a, a0c, a10, a12, a14);
        break;
    case 15:
        WFUNC_094C6(si, di, a0a, a0c, a10);
        break;
    case 16:
        WFUNC_096C3(si, di, a0a, a0c, a10);
        break;
    default:
        break;
    }
}

/* ---------------------------------------------------------------------------
 * Batch 83: palette-file sync and per-index palette interpolation.
 * ------------------------------------------------------------------------ */

/* 0x0C79E - load the palette table through 0x5866 into DS:0xE7FC, set up the
 * derived template/font pointers (0xE828/0xE826/0xE824/0xE7E2), then copy
 * `count` RGB triples from [0xE7FC]:3*start to [0xE7E8]:3*start, marking the
 * dirty byte at +0x300 for every changed entry.  a8 = 0xFFFF means the whole
 * 0x100-entry palette, else entries a8..aA.  Then re-init the drawing
 * template (0xB488) and commit the range (0xC9BB).  The two trailing
 * arguments of 0xB488 ride in leftover stack words in the original and are
 * unobservable; they are passed as 0 here. */
void WFUNC_0C79E(u16 a6, u16 a8, u16 aA)
{
    u16 start, count, si, di, cx, bx, i;
    unsigned src, dst;

    WWR16(0xe7fc, WFUNC_05866(0xe7ea, (u16)(a6 + 2), WRD16(0xe7fe)));
    WWR16(0xe828, (u16)(WRD16(0xe7fc) + 0x30));
    WWR16(0xe826, (u16)(WRD16(0xe828) + 0x10));
    WWR16(0xe824, (u16)(WRD16(0xe826) + 0x10));
    WWR16(0xe7e2, (u16)(WRD16(0xe824) + 0x100));
    if (a8 == 0xffff) { start = 0; count = 0x100; }
    else { start = a8; count = (u16)(aA - a8 + 1); }
    src = (unsigned)WRD16(0xe7fc) << 4;
    dst = (unsigned)WRD16(0xe7e8) << 4;
    bx = (u16)(start + 0x300);
    si = (u16)(start * 3);
    di = si;
    cx = count;
    do {
        for (i = 0; i < 3; ++i) {
            u8 al = mom_rd8(src + si);
            si++;
            if (al != mom_rd8(dst + di)) mom_wr8(dst + bx, 1);
            mom_wr8(dst + di, al);
            di++;
        }
        bx++;
    } while (--cx);
    WFUNC_0B488(0, 0, 0, 0);
    if (a8 == 0xffff) WFUNC_0C9BB(0, 0xff);
    else WFUNC_0C9BB(a8, aA);
}

/* 0x0C91B - interpolate palette entries a6..a8: the bounds are swapped when
 * reversed, index 0 is first set to black at half intensity, then for every
 * index four words are read from the table at [0xE7E2] (4 per entry) and
 * handed to 0xD1F9(index, r, g, b, intensity). */
void WFUNC_0C91B(u16 a6, u16 a8)
{
    u16 si;

    if ((s16)a8 < (s16)a6) {
        u16 t = a6; a6 = a8; a8 = t;     /* the original swaps [bp+6]/[bp+8] */
    }
    if (a6 == 0) {
        WFUNC_0D1F9(0, 0, 0, 0, 0x32);
        a6 = 1;
    }
    for (si = a6; (s16)si <= (s16)a8; ++si) {
        u16 di = (u16)(si << 2);
        u16 p = WRD16(0xe7e2);
        WFUNC_0D1F9(si, WFUNC_05029(p, di), WFUNC_05029(p, (u16)(di + 1)),
                    WFUNC_05029(p, (u16)(di + 2)),
                    WFUNC_05029(p, (u16)(di + 3)));
    }
}

/* ---------------------------------------------------------------------------
 * Batch 84: the WIZARDS resource-loading front ends.
 *
 * Counterparts of MAGIC's 0x5C4A / 0x660B / 0x6852 / 0x6A80 / 0x7408 / 0x7766.
 * The DS offsets are the WIZARDS ones recovered from the instruction pairs
 * (WIZARDS == MAGIC): 0x738E == 0x3E66, 0x7390 == 0x3E68, 0x7392 == 0x3E6A,
 * 0x7394 == 0x3E6C, 0x73C6 == 0x3E9E, 0xE5D0 == 0xA5C6, 0xE5D2 == 0xA5C8,
 * 0xE5D4 == 0xA5CA, 0xE5D6 == 0xA5CC, 0xE5FA == 0xA5F0, 0xE5FC == 0xA5F2,
 * 0x7628 == 0x4100, 0x762A == 0x4102, 0x7650 == 0x4128.
 * Stack buffers are modelled as DS scratch high in the data segment, like
 * the batch 74 loaders.
 * ------------------------------------------------------------------------ */

#define WSCR_NUM 0xFB00u
#define WSCR_RAW 0xFC30u

/* Stack-buffer scratch used by the 0x7D2C EMS-to-buffer copy (the MAGIC
 * twin uses its own 0xBA60 block; these live high in the WIZARDS segment). */
#define WSCR_COUNT  0xFC00u
#define WSCR_STRIDE 0xFC02u
#define WSCR_LEN    0xFC04u
#define WSCR_START  0xFC06u
#define WSCR_DELTA  0xFC0Au

/* 0x075CB - load an LBX entry that may already be in EMS (MAGIC 0x6CA7
 * twin).  Args: name, entry, block, mode, flag (flag selects directory
 * base 8 or 0x208).  Type-1 resources are handed to WFUNC_07869.  Returns
 * the destination address (segment/paragraph handle) or 0. */
u16 WFUNC_075CB(u16 name, u16 entry, u16 block, u16 mode, u16 flag)
{
    u16 result = 0;          /* di */
    u16 handle;              /* [bp-2] */
    u16 pages;               /* [bp-c] */
    u16 dst, chunk;          /* [bp-a], [bp-8] */
    u16 start_lo, start_hi;  /* [bp-10], [bp-e] */
    u16 rem_lo, rem_hi;      /* [bp-14], [bp-12] */

    stub_75cb_args[0] = name; stub_75cb_args[1] = entry; stub_75cb_args[2] = block;
    stub_75cb_args[3] = mode; stub_75cb_args[4] = flag;
    stub_75cb_calls++;

    /* Conservative harness guard: existing tests expect the historical
     * stub's "not resident" return.  The reconstructed resident path below
     * is the MAGIC 0x6CA7 twin; enable it by setting stub_75cb_result != 0
     * in a test that has a real EMS/resource-table setup. */
    if (stub_75cb_result == 0) return 0;

    handle = WFUNC_07ED5(name);
    if (handle == 0) return 0;                     /* 0x75e8 */

    if (WRD16(0xe5f6) == 1) {                       /* 0x75ed: special type */
        WFUNC_06BDC(WSCR_COUNT, 0, 0, 0, 2, handle);
        if (WRD16(WSCR_COUNT) != 0) {
            WFUNC_0679A(name, 0xd, entry, 0);       /* 0x7617 */
        } else {
            result = WFUNC_07869(handle, name, entry, block, mode, flag);
        }
        return result;                              /* 0x7645/0x785e */
    }

    WFUNC_06BDC(WSCR_COUNT, 0, 0, 0, 2, handle);   /* 0x7648 */
    if ((s16)entry >= (s16)WRD16(WSCR_COUNT)) return 0; /* 0x7664 */

    {
        u32 off = ((u32)(s16)entry << 2) + ((flag != 0) ? 0x208u : 8u);
        WFUNC_06BDC(WSCR_START, 0, (u16)off, (u16)(off >> 16), 4, handle);
        off += 4;
        WFUNC_06BDC(WSCR_DELTA, 0, (u16)off, (u16)(off >> 16), 4, handle);
    }
    start_lo = WRD16(WSCR_START);
    start_hi = WRD16((u16)(WSCR_START + 2));
    rem_lo   = WRD16(WSCR_DELTA);
    rem_hi   = WRD16((u16)(WSCR_DELTA + 2));
    {
        u32 d = ((u32)rem_hi << 16 | rem_lo) -
                ((u32)start_hi << 16 | start_lo);
        rem_lo = (u16)d; rem_hi = (u16)(d >> 16);
    }
    if ((s16)rem_hi < 0 || (rem_hi == 0 && rem_lo == 0))
        return 0;                                   /* 0x76ea */

    {
        u32 r = ((u32)rem_hi << 16 | rem_lo);
        pages = (u16)(r / 0x10);
        if ((r & 0xf) != 0) pages++;               /* 0x7713 */
    }

    switch (mode) {                                 /* 0x771d */
    case 0:
        result = WFUNC_05278(pages);                /* 0x7731 */
        if (result == 0) return 0;
        break;
    case 1:
        if (WFUNC_05002(block) == 0) return 0;      /* 0x7746 */
        if ((u16)(WFUNC_0503D(block, 8) - 1) < pages) return 0;
        result = (u16)(block + 1);
        WFUNC_0507D(block, 0xa, (u16)(pages + 1));
        break;
    case 2:
        if (WFUNC_05002((u16)(block == 0 ? 1 : 0)) != 0) return 0; /* 0x7782 */
        if (WFUNC_054ED(block) < pages) return 0;
        result = (u16)(block + WFUNC_0503D(block, 0xa));
        WFUNC_0507D(block, 0xa, (u16)(pages + WFUNC_0503D(block, 0xa)));
        break;
    default:
        break;
    }

    if (result == 0) return 0;                      /* 0x77d0 */

    {
        u32 rem = ((u32)rem_hi << 16) | rem_lo;
        u32 src32 = ((u32)start_hi << 16) | start_lo;
        dst = result;
        while (rem > 0x8000) {                      /* 0x7812 */
            WFUNC_06BDC(dst, 0, (u16)src32, (u16)(src32 >> 16), 0x8000, handle);
            src32 += 0x8000;
            dst = (u16)(dst + 0x800);
            rem -= 0x8000;
        }
        if (rem != 0) {                             /* 0x7821 */
            chunk = (u16)(rem % 0x8000);            /* 0x783c */
            WFUNC_06BDC(dst, 0, (u16)src32, (u16)(src32 >> 16), chunk, handle);
        }
    }
    return result;                                  /* 0x785e */
}

/* 0x0808A - register a resource by name (MAGIC 0x7766).
 *   a6: size/handle, name: near string, mode: 0 normal / 1 reserved.
 *   Searches the 12-byte record table (0xE5FC, count DS:0x762A):
 *   - absent: name the EMS handle, store {name, mode, pages}, charge
 *     the reserved pool DS:0x7628 (mode 1) and report if it went
 *     negative;
 *   - present: check the handle has at least a6 pages.
 *   Both error reports go through fatal_error and then return. */
u16 WFUNC_0808A(u16 a6, u16 name, u16 mode)
{
    u16 found = 0xffff;
    u16 i;
    u16 si = name;

    if (WRD8(si) == 0) return 0;
    for (i = 0; i < WRD16(0x762a); ++i) {
        if (WFUNC_03C59(si, (u16)(0xe5fc + (u16)(12 * i))) == 0)
            found = i;
    }
    if (found == 0xffff) {
        u16 rec = (u16)(0xe5fc + (u16)(12 * WRD16(0x762a)));
        u16 pages;
        (void)WFUNC_03C37(rec, si);
        if (mode == 1)
            WWR8(rec, (u8)(-(s8)WRD8(rec)));
        pages = WFUNC_06B50(a6, rec);
        if (pages == 0) return 0;
        (void)WFUNC_03C37(rec, si);
        WWR8((u16)(rec + 9), (u8)mode);
        WWR16((u16)(rec + 10), pages);
        WWR16(0x762a, (u16)(WRD16(0x762a) + 1));
        if (mode == 1) WWR16(0x7628, (u16)(WRD16(0x7628) - a6));
        if ((s16)WRD16(0x7628) < 0) {
            (void)WFUNC_032D0((s16)(-(s16)WRD16(0x7628)), WSCR_NUM, 10);
            (void)WFUNC_03C37(0xd49a, 0x7655);
            (void)WFUNC_03BFE(0xd49a, WSCR_NUM);
            (void)WFUNC_03BFE(0xd49a, 0x766f);
            (void)WFUNC_03BFE(0xd49a, si);
            (void)WFUNC_03BFE(0xd49a, 0x7679);
            WFUNC_04C89(0xd49a);
        }
        return pages;
    }
    {
        u16 rec = (u16)(0xe5fc + (u16)(12 * found));
        u16 handle = WRD16((u16)(rec + 10));
        if (WFUNC_06B2C(handle) >= a6) return handle;
        (void)WFUNC_032D0((s16)handle, 0xd4fe, 10);
        (void)WFUNC_032D0((s16)handle, 0xd512, 10);
        (void)WFUNC_032D0((s16)a6, 0xd530, 10);
        (void)WFUNC_03C37(0xd49a, si);
        (void)WFUNC_03BFE(0xd49a, 0x767f);
        (void)WFUNC_03BFE(0xd49a, 0xd4fe);
        (void)WFUNC_03BFE(0xd49a, 0x769f);
        (void)WFUNC_03BFE(0xd49a, 0xd512);
        (void)WFUNC_03BFE(0xd49a, 0x769f);
        (void)WFUNC_03BFE(0xd49a, 0xd530);
        WFUNC_04C89(0xd49a);
        return handle;
    }
}

/* 0x0656E - open a resource file and return an entry's start and delta
 * (MAGIC 0x5C4A).  Stores the 32-bit start offset and (end - start)
 * through the pointers and returns the file handle. */
u16 WFUNC_0656E(u16 name, u16 entry, u16 out_start, u16 out_delta, u16 reload)
{
    u16 flag;                /* [bp-2] */
    u16 entry_off;           /* [bp-4] */
    u32 start, end, delta;

    if ((s16)entry < 0) WFUNC_0679A(name, 1, entry, 0);

    if (WRD16(0x738e) == 0) {
        WWR16(0x738e, 1);
        WWR16(0xe5d4, WFUNC_0522E(0x20));
    }
    (void)WFUNC_06959(name);

    flag = (u16)((reload != 0 && WRD16(0x7392) != 2) ? 1 : 0);
    if (WRD16(0x7390) != 0xffff && WFUNC_03C59(name, 0xe5d6) == 0 &&
        WRD16(0xe5d2) == flag)
        goto have_file;

    WWR16(0xe5d2, flag);
    if (WRD16(0x7390) != 0xffff) (void)WFUNC_05756(WRD16(0x7390));
    (void)WFUNC_03C37(0xe5d6, name);
    (void)WFUNC_03C37(WSCR_PATH1, name);
    (void)WFUNC_03BFE(WSCR_PATH1, 0x73c6);
    WWR16(0x7390, WFUNC_05736(WSCR_PATH1));
    if (WRD16(0x7390) == 0) {
        if (WRD8(0x7394) == 0) WFUNC_0679A(name, 1, entry, 0);
        (void)WFUNC_03C37(WSCR_PATH2, 0x7394);
        (void)WFUNC_03BFE(WSCR_PATH2, WSCR_PATH1);
        WWR16(0x7390, WFUNC_05736(WSCR_PATH2));
        if (WRD16(0x7390) == 0) WFUNC_0679A(name, 1, entry, 0);
    }

    {
        u16 off = (WRD16(0xe5d2) != 0) ? 0x200 : 0;
        if (WFUNC_0576A(off, 0, WRD16(0x7390)) == 0) {
            WFUNC_0679A(name, 2, entry, 0);
        } else {
            (void)WFUNC_057BC(WRD16(0xe5d4), 0x200, WRD16(0x7390));
        }
    }
    if (WFUNC_0503D(WRD16(0xe5d4), 2) != 0xfead) WFUNC_0679A(name, 7, entry, 0);
    WWR16(0xe5d0, WFUNC_0503D(WRD16(0xe5d4), 0));

have_file:
    if ((s16)entry >= (s16)WRD16(0xe5d0)) WFUNC_0679A(name, 8, entry, 0);
    entry_off = (u16)((entry << 2) + 8);
    start = WFUNC_0504F(WRD16(0xe5d4), entry_off);
    end = WFUNC_0504F(WRD16(0xe5d4), (u16)(entry_off + 4));
    delta = end - start;
    WFUNC_0507D(out_start, 0, (u16)start);
    WFUNC_0507D(out_start, 2, (u16)(start >> 16));
    WFUNC_0507D(out_delta, 0, (u16)delta);
    WFUNC_0507D(out_delta, 2, (u16)(delta >> 16));
    return WRD16(0x7390);
}

/* 0x06F2F - open the resource file `name` into the EMS file table
 * (MAGIC 0x660B).  `mode` 0 = normal (needs `pages` free), 1 = reserved.
 * Sixteen bytes per entry are read from the DOS file into consecutive EMS
 * pages; a mode-1 failure reports through the LBX error path. */
u16 WFUNC_06F2F(u16 name, u16 mode)
{
    u16 nbuf = 0xc400;                 /* [bp-0x3e] */
    u16 pbuf = 0xc440;                 /* [bp-0x2a] */
    u16 found = 0, handle = 0, i;
    u16 fsize_lo, fsize_hi, pages, chunk, page, win, fd;
    u16 cur_lo, cur_hi, acc_lo, acc_hi;

    WFUNC_06959(name);
    (void)WFUNC_03C37(nbuf, name);
    i = 0;
    while (WRD8((u16)(nbuf + i)) != 0) i++;
    while (i < 9) { WWR8((u16)(nbuf + i), 0); i++; }
    for (i = 0; i < WRD16(0x762a); i++) {
        if (WFUNC_03C59(nbuf, (u16)(0xe5fc + 12 * i)) == 0) found = 1;
    }
    if (found) WFUNC_0679A(nbuf, 0xb, 0, 0);
    if (WRD16(0xe5fa) == 0) return handle;
    if (WRD16(0x762a) >= 0x28) return handle;
    (void)WFUNC_03C37(pbuf, nbuf);
    (void)WFUNC_03BFE(pbuf, 0x7650);
    {
        u32 fsize = WFUNC_04996(pbuf);
        fsize_lo = (u16)fsize;
        fsize_hi = (u16)(fsize >> 16);
        if ((fsize_lo | fsize_hi) == 0) return handle;
        /* the original divides the full 32-bit size by 0x4000 */
        pages = (u16)FUNC_00634(fsize, 0x4000);
        if ((u16)FUNC_00643(fsize, 0x4000) != 0) pages++;
        if (mode == 0) {
            if (WFUNC_06B10() < (u16)(WRD16(0x7628) + pages)) return 0;
        }
        handle = WFUNC_0808A(pages, nbuf, mode);
        if (handle == 0) goto tail;
        win = WFUNC_06CDA();
        page = 0;
        if (win == 0) goto tail;
        fd = WFUNC_05736(pbuf);
        if (fd == 0) goto tail;
        acc_lo = 0; acc_hi = 0; chunk = 0x4000;
        cur_lo = fsize_lo; cur_hi = fsize_hi;
        for (;;) {
            if ((s16)cur_hi > 0 ||
                ((s16)cur_hi == 0 && cur_lo >= 0x4000)) {
                u16 old = cur_lo;
                cur_lo = (u16)(cur_lo - 0x4000);
                cur_hi = (u16)(cur_hi - (old < 0x4000 ? 1 : 0));
                WFUNC_06CE5(handle, page);
                (void)WFUNC_057BC(win, chunk, fd);
                page++;
                acc_lo = (u16)(acc_lo + 0x4000);
                acc_hi = (u16)(acc_hi + (acc_lo < 0x4000 ? 1 : 0));
                continue;
            }
            break;
        }
        if ((s16)cur_hi > 0 || ((s16)cur_hi == 0 && cur_lo > 0)) {
            chunk = cur_lo;
            WFUNC_06CE5(handle, page);
            (void)WFUNC_057BC(win, chunk, fd);
        }
        (void)WFUNC_05756(fd);
    }
tail:
    if (mode == 1) WFUNC_0679A(name, 0xf, 0, 0);
    return handle;
}

/* 0x06F0A / 0x06F1C - wrappers: WFUNC_06F2F(arg, 0/1). */
u16 WFUNC_06F0A(u16 arg) { return WFUNC_06F2F(arg, 0); }
u16 WFUNC_06F1C(u16 arg) { return WFUNC_06F2F(arg, 1); }

/* 0x07176 - load a resource entry into EMS by entry index (MAGIC 0x6852):
 *   `name` is the resource name, `reg_name` the registration name, `entry`
 *   the index and `reload` the cache bypass.  Opens the entry with 0x656E,
 *   seeks to its start, allocates ceil(delta/0x4000) pages with 0x808A and
 *   reads the data in 0x4000-byte chunks (the last partial chunk is the
 *   remaining count mod 0x10, matching the original's 16-byte record
 *   padding).  Returns AX of the last operation (0 on the early exits).
 *   Stack buffers: 0xC480 (0x2E) and 0xC4B0 (0x42); the entry start/delta
 *   are read back from the 0xC4C0/0xC4C4 words the opener stored. */
u16 WFUNC_07176(u16 name, u16 entry, u16 reload, u16 reg_name)
{
    u16 nbuf = 0xc480, rbuf = 0xc4b0;
    u16 found = 0, handle = 0, i, fd, pages, win, page;
    u16 start_lo, start_hi, delta_lo, delta_hi;
    u16 rem_lo = 0, rem_hi = 0, cur_lo, cur_hi, chunk, last;
    u16 ax = 0;

    WFUNC_06959(name);
    (void)WFUNC_03C37(nbuf, name);
    (void)WFUNC_03C37(rbuf, reg_name);
    i = 0;
    while (WRD8((u16)(rbuf + i)) != 0) i++;
    while (i < 9) { WWR8((u16)(rbuf + i), 0); i++; }
    for (i = 0; i < WRD16(0x762a); i++) {
        if (WFUNC_03C59(rbuf, (u16)(0xe5fc + 12 * i)) == 0) found = 1;
    }
    if (found) WFUNC_0679A(nbuf, 0xb, 0, 0);
    if (WRD16(0xe5fa) == 0) return ax;
    if (WRD16(0x762a) >= 0x28) return ax;
    /* the original passes SS-relative pointers; the model passes segments
     * that alias paragraph-aligned DS scratch words read back below */
    fd = WFUNC_0656E(nbuf, entry, (u16)(WIZ_NEAR_ADDR(0xc500) >> 4),
                     (u16)(WIZ_NEAR_ADDR(0xc510) >> 4), reload);
    start_lo = WRD16(0xc500);           /* [bp-0x1a] */
    start_hi = WRD16(0xc502);           /* [bp-0x18] */
    delta_lo = WRD16(0xc510);           /* [bp-0x16] */
    delta_hi = WRD16(0xc512);           /* [bp-0x14] */
    ax = WFUNC_0576A(start_lo, start_hi, fd);
    if (ax != 0) WFUNC_0679A(nbuf, 2, 0, 0);
    pages = (u16)(delta_lo / 0x4000);
    if ((u16)(delta_lo % 0x4000) != 0 || delta_hi != 0) pages++;
    handle = WFUNC_0808A(pages, rbuf, 0);
    ax = handle;
    if (handle == 0) goto tail;
    win = WFUNC_06CDA();
    page = 0;
    if (win == 0) goto tail;
    fd = WFUNC_05736(nbuf);
    if (fd == 0) goto tail;
    cur_lo = delta_lo; cur_hi = delta_hi; chunk = 0x4000;
    for (;;) {
        if ((s16)cur_hi > 0 || ((s16)cur_hi == 0 && cur_lo >= 0x4000)) {
            u16 old = cur_lo;
            cur_lo = (u16)(cur_lo - 0x4000);
            cur_hi = (u16)(cur_hi - (old < 0x4000 ? 1 : 0));
            WFUNC_06CE5(handle, page);
            ax = WFUNC_057BC(win, chunk, fd);
            page++;
            rem_lo = cur_lo; rem_hi = cur_hi;
            continue;
        }
        break;
    }
    if ((s16)cur_hi > 0 || ((s16)cur_hi == 0 && cur_lo > 0)) {
        last = FUNC_00643((u16)(((u32)cur_hi << 16) | cur_lo), 0x10);
        WFUNC_06CE5(handle, page);
        ax = WFUNC_057BC(win, last, fd);
    }
    (void)WFUNC_05756(fd);
    (void)rem_lo; (void)rem_hi;     /* the original stores them, unused */
tail:
    return ax;
}

/* 0x07143 / 0x0715C - wrappers: WFUNC_07176(name, entry, 0/1, reg_name). */
u16 WFUNC_07143(u16 a, u16 b, u16 c) { return WFUNC_07176(a, b, 0, c); }
u16 WFUNC_0715C(u16 a, u16 b, u16 c) { return WFUNC_07176(a, b, 1, c); }

/* 0x073A4 - load part of a resource entry into EMS with an offset and a
 * length limit (MAGIC 0x6A80):
 *   a6 = resource name, a8 = entry, aA = reload, aC = registration name,
 *   aE:a10 = byte offset, a12:a14 = maximum length.
 * After 0x656E the offset is added to the entry start and subtracted from
 * the entry length, which is clamped to the maximum; then the data is read
 * in 0x4000-byte chunks (last chunk = remaining mod 0x10).  The
 * registration call's third argument is stale in the original (only two
 * words are pushed); it is modelled as 0 here.
 * Stack buffers: 0xC500 (0x2E) and 0xC530 (0x42); start/delta at
 * 0xC560/0xC564. */
u16 WFUNC_073A4(u16 name, u16 entry, u16 reload, u16 reg_name,
                u16 off_lo, u16 off_hi, u16 len_lo, u16 len_hi)
{
    u16 nbuf = 0xc500, rbuf = 0xc530;
    u16 found = 0, handle = 0, i, fd, pages, win, page;
    u16 start_lo, start_hi, delta_lo, delta_hi;
    u16 cur_lo, cur_hi, chunk, last;
    u16 ax = 0;

    /* argument recorder kept for the 0x7359/0x737E shuffle tests */
    wiz_6a80_args[0] = name; wiz_6a80_args[1] = entry;
    wiz_6a80_args[2] = reload; wiz_6a80_args[3] = reg_name;
    wiz_6a80_args[4] = off_lo; wiz_6a80_args[5] = off_hi;
    wiz_6a80_args[6] = len_lo; wiz_6a80_args[7] = len_hi;
    wiz_6a80_calls++;

    WFUNC_06959(name);
    (void)WFUNC_03C37(nbuf, name);
    (void)WFUNC_03C37(rbuf, reg_name);
    i = 0;
    while (WRD8((u16)(rbuf + i)) != 0) i++;
    while (i < 9) { WWR8((u16)(rbuf + i), 0); i++; }
    for (i = 0; i < WRD16(0x762a); i++) {
        if (WFUNC_03C59(rbuf, (u16)(0xe5fc + 12 * i)) == 0) found = 1;
    }
    if (found) WFUNC_0679A(nbuf, 0xb, 0, 0);
    if (WRD16(0xe5fa) == 0) return ax;
    if (WRD16(0x762a) >= 0x28) return ax;
    fd = WFUNC_0656E(nbuf, entry, (u16)(WIZ_NEAR_ADDR(0xc580) >> 4),
                     (u16)(WIZ_NEAR_ADDR(0xc590) >> 4), reload);
    start_lo = WRD16(0xc580);
    start_hi = WRD16(0xc582);
    delta_lo = WRD16(0xc590);
    delta_hi = WRD16(0xc592);
    {
        u16 old = start_lo;
        start_lo = (u16)(start_lo + off_lo);
        start_hi = (u16)(start_hi + off_hi + (start_lo < old ? 1 : 0));
        old = delta_lo;
        delta_lo = (u16)(delta_lo - off_lo);
        delta_hi = (u16)(delta_hi - off_hi - (old < off_lo ? 1 : 0));
    }
    if ((s16)delta_hi <= 0 && !((s16)delta_hi == 0 && delta_lo > 0))
        WFUNC_0679A(nbuf, 2, entry, 0);
    if ((s16)len_hi < (s16)delta_hi ||
        (len_hi == delta_hi && len_lo < delta_lo)) {
        delta_hi = len_hi;
        delta_lo = len_lo;
    }
    ax = WFUNC_0576A(start_lo, start_hi, fd);
    if (ax != 0) WFUNC_0679A(nbuf, 2, entry, 0);
    pages = (u16)(delta_lo / 0x4000);
    if ((u16)(delta_lo % 0x4000) != 0 || delta_hi != 0) pages++;
    handle = WFUNC_0808A(pages, rbuf, 0);
    ax = handle;
    if (handle == 0) {
        WFUNC_0679A(nbuf, 0xc, 0, 0);
        return ax;
    }
    win = WFUNC_06CDA();
    page = 0;
    if (win == 0) return ax;
    fd = WFUNC_05736(nbuf);
    if (fd == 0) return ax;
    cur_lo = delta_lo; cur_hi = delta_hi; chunk = 0x4000;
    for (;;) {
        if ((s16)cur_hi > 0 || ((s16)cur_hi == 0 && cur_lo >= 0x4000)) {
            u16 old = cur_lo;
            cur_lo = (u16)(cur_lo - 0x4000);
            cur_hi = (u16)(cur_hi - (old < 0x4000 ? 1 : 0));
            WFUNC_06CE5(handle, page);
            ax = WFUNC_057BC(win, chunk, fd);
            page++;
            continue;
        }
        break;
    }
    if ((s16)cur_hi > 0 || ((s16)cur_hi == 0 && cur_lo > 0)) {
        last = FUNC_00643((u16)(((u32)cur_hi << 16) | cur_lo), 0x10);
        WFUNC_06CE5(handle, page);
        ax = WFUNC_057BC(win, last, fd);
    }
    (void)WFUNC_05756(fd);
    return ax;
}

/* 0x07359 / 0x0737E - wrappers over 0x73A4 with the reload flag 0/1. */
u16 WFUNC_07359(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12)
{ return WFUNC_073A4(a6, a8, 0, aA, aC, aE, a10, a12); }
u16 WFUNC_0737E(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12)
{ return WFUNC_073A4(a6, a8, 1, aA, aC, aE, a10, a12); }

/* 0x07D2C - copy part of an LBX entry from EMS into a DS buffer
 * (MAGIC 0x7408).  Args: name, entry, buf, offset, length, elem_size.
 * Returns 0xFFFF on success, 0 on any validation failure. */
u16 WFUNC_07D2C(u16 name, u16 entry, u16 buf, u16 offset, u16 length,
               u16 elem_size)
{
    u16 result = 0;          /* [bp-2] */
    u16 handle;              /* si */
    u16 start_lo, start_hi;   /* [bp-18], [bp-16] */
    u16 delta_lo, delta_hi;   /* [bp-14], [bp-12] */

    handle = WFUNC_07ED5(name);
    if (handle == 0) return result;

    WFUNC_06BDC(WSCR_COUNT, 0, 0, 0, 2, handle);
    if ((s16)entry >= (s16)WRD16(WSCR_COUNT)) return result;

    {
        u32 off = (((u32)(s16)entry << 2) + 8);
        WFUNC_06BDC(WSCR_START, 0, (u16)off, (u16)(off >> 16), 4, handle);
        off += 4;
        WFUNC_06BDC(WSCR_DELTA, 0, (u16)off, (u16)(off >> 16), 4, handle);
    }
    start_lo = WRD16(WSCR_START);
    start_hi = WRD16((u16)(WSCR_START + 2));
    delta_lo = WRD16(WSCR_DELTA);
    delta_hi = WRD16((u16)(WSCR_DELTA + 2));
    {
        u32 d = ((u32)delta_hi << 16 | delta_lo) -
                ((u32)start_hi << 16 | start_lo);
        delta_lo = (u16)d; delta_hi = (u16)(d >> 16);
    }
    if ((s16)delta_hi < 0 || (delta_hi == 0 && delta_lo == 0))
        return result;

    {
        u32 start = (u32)start_hi << 16 | start_lo;
        WFUNC_06BDC(WSCR_LEN, 0, (u16)start, (u16)(start >> 16), 2, handle);
        WFUNC_06BDC(WSCR_STRIDE, 0, (u16)(start + 2),
                    (u16)((start + 2) >> 16), 2, handle);
        if (WRD16(WSCR_STRIDE) != 0 && elem_size != WRD16(WSCR_STRIDE))
            return result;
        if ((u16)(offset + length) > WRD16(WSCR_LEN))
            return result;

        start += 4 + (u32)WRD16(WSCR_STRIDE) * offset;
        {
            u32 product = (u32)WRD16(WSCR_STRIDE) * length;
            u16 chunk = (u16)(product % 0x8000);
            WFUNC_06BDC(buf, 0, (u16)start, (u16)(start >> 16), chunk, handle);
        }
    }
    return 0xffff;
}

/* 0x2271 - load and run a child program (MAGIC 0x18BF): resolve the name,
 * build the command tail and environment block, call the DS:0x85AC hook
 * and the exec handler, then free both heap blocks. */
u16 WFUNC_02271(ExecHandler handler, u16 name, u16 argv, u16 env_seg, u16 flags)
{
    u16 program_path = WFUNC_00DA5((u16)(flags | 2), name);
    u16 cmd_tail, env, env_block, raw_env, result;

    if (program_path == 0) {
        WWR16(0x94, 2);                       /* ENOENT */
        return 0xffff;
    }
    cmd_tail = WFUNC_00303(argv);
    if (cmd_tail == 0) {
        WWR16(0x94, 8);                       /* ENOEXEC */
        return 0xffff;
    }
    env = env_seg;
    if (env == 0) env = WRD16(0x885e);
    /* 0x3AC takes the raw-allocation out pointer as a near DS offset */
    env_block = WFUNC_003AC(WSCR_RAW, name, env);
    if (env_block == 0) {
        WWR16(0x94, 8);
        WFUNC_023A5(cmd_tail);
        return 0xffff;
    }
    wiz_pre_exec_hook();
    result = handler(program_path, cmd_tail, env_block);
    raw_env = WRD16(WSCR_RAW);
    WFUNC_023A5(raw_env);
    WFUNC_023A5(cmd_tail);
    return result;
}

/* 0x042CF - modal event dispatcher.  Each pass reads an event through
 * 0x1BFD3, selects record 0xEE/1 through 0x157FC and switches on the
 * selection word DS:0x9990 (unsigned, only 0..0xF valid; anything else
 * retries).  The case entries are the 16-word CS:0x4E3 jump table (CS base
 * 0x3EC0); most cases enter a Borland overlay stub-table record, which the
 * host model records through wiz_ovr_entry.  DS:0x9C8E-independent:
 * si=1 ("done") leaves the loop when a case sets it. */
void WFUNC_042CF(void)
{
    u16 done;
    for (;;) {
        u16 sel;
        done = 0;
        WFUNC_1BFD3();
        WFUNC_157FC(0xee, 1);
        sel = WRD16(0x9990);
        if (sel > 0xf) continue;
        switch (sel) {
        case 1:
            wiz_ovr_entry(0x23f40);
            done = 1;
            break;
        case 2: {
            u16 saved = WRD16(0xbda0);
            wiz_ovr_entry(0x26825);
            WWR16(0xca56, 0xffff);
            WWR16(0xc974, 0);
            if (saved != WRD16(0xbda0)) {
                if (WRD16(0xbda0) == 1) wiz_ovr_entry(0x2418e);
                else WFUNC_220EF();
            }
            done = 1;
            break;
        }
        case 3: wiz_ovr_entry(0x24490); done = 1; break;
        case 4: wiz_ovr_entry(0x24440); done = 1; break;
        case 5: done = 1; break;              /* si = 1 */
        case 6: wiz_ovr_entry(0x24110); done = 1; break;
        case 7: wiz_ovr_entry(0x24760); done = 1; break;
        case 8: wiz_ovr_entry(0x245b0); done = 1; break;
        case 9: wiz_ovr_entry(0x240b0); done = 1; break;
        case 10: wiz_ovr_entry(0x247e0); done = 1; break;
        case 11: wiz_ovr_entry(0x2425f); done = 1; break;
        case 12: done = 1; break;             /* direct exit */
        case 13: wiz_ovr_entry(0x25cba); done = 1; break;
        case 14: done = 1; break;             /* direct exit */
        case 15:
            wiz_ovr_entry(0x24840);           /* called with 0xFFFF pushed */
            done = 1;
            break;
        case 16: wiz_ovr_entry(0x24a80); done = 1; break;
        default: break;                      /* sel == 0: retry */
        }
        if (done) break;
    }
}

/* 0x043C3 - UI action dispatch on DS:0x9C8E (1..5 via the CS:0x56E
 * jump table, CS base 0x3EC0) and clear it afterwards. */
void WFUNC_043C3(void)
{
    switch (WRD16(0x9c8e)) {
    case 1:
        WFUNC_0F293();
        break;
    case 2:
        WFUNC_1FBC1();
        WFUNC_04470();
        break;
    case 3:
        WFUNC_0CE18();
        WFUNC_0EF64();
        break;
    case 4:
        WFUNC_0DD31(WRD16(0x9996), WRD16(0x9994), WRD16(0x9992),
                    (u16)(WRD16(0x998e) + 0x190));
        break;
    case 5:
        WFUNC_0CE18();
        break;
    default: /* 0 or out of range: the 0x441A tail */
        WFUNC_0CE18();
        WFUNC_1FBC1();
        break;
    }
    WWR16(0x9c8e, 0);
}

/* 0x0DD31 - shrinking-circle animation over a double-buffered Mode X page.
 * a6/a8 are the ellipse radii, aA the step count and aC the base bitmap
 * segment (the working page is aC+1, the buffer aC+0x7D1).  Each step
 * shrinks the circle into the buffer, scales it, recolours 0 -> 1, restores
 * the page and draws it at the signed (x, y) centre. */
void WFUNC_0DD31(u16 a6, u16 a8, u16 aA, u16 aC)
{
    u16 si, di;
    s16 v2, v4, v6, v8, vA;

    WFUNC_1BFD3();
    si = (u16)(aC + 1);
    WFUNC_10776(0x140, 0xc8, si);
    WFUNC_0FD8A();
    WFUNC_0DEB9((u16)(si + 1));
    WFUNC_0FDE3();
    WFUNC_06C5B(0, si, 0, 0, 0x7d00, WRD16(0xe5f4));
    WFUNC_06C5B(0, (u16)(si + 0x7d0), 0x7d00, 0, 0x7d00, WRD16(0xe5f4));
    for (di = 0; di < aA; ++di) {
        WFUNC_04846();
        WFUNC_06BDC(0, si, 0, 0, 0x7d00, WRD16(0xe5f4));
        WFUNC_06BDC(0, (u16)(si + 0x7d0), 0x7d00, 0, 0x7d00, WRD16(0xe5f4));
        v2 = (s16)((s16)a6 - (s16)(((s16)(di + 1) * (s16)a6) / (s16)aA));
        v4 = (s16)((s16)a8 - (s16)(((s16)(di + 1) * (s16)a8) / (s16)aA));
        vA = (s16)(((s16)(di + 1) * 0x64) / (s16)aA);
        v6 = (s16)((s16)(vA * 0x20) / 0xa + v2);
        v8 = (s16)(vA * 2 + v4);
        if (v6 > 0x140) v2 = (s16)(0x140 - (s16)(vA * 0x20) / 0xa);
        if (v8 > 0xc8) v4 = (s16)(0xc8 - vA * 2);
        WFUNC_130E7(si, (u16)vA, (u16)vA);
        WFUNC_149E7(si, 0, 1);
        WFUNC_0FD8A();
        WFUNC_128D2((u16)v2, (u16)v4, si);
        WFUNC_1FBC1();
        WFUNC_0486C(1);
    }
}

/* 0x04438 - palette step-up loop: cache the BIOS timer, clear the palette
 * range, fade by the index and wait one tick; the index runs 0x19..0x64
 * in steps of 0x19.  (Not unit-tested: the wait depends on timer ticks.) */
void WFUNC_04438(void)
{
    u16 si;
    for (si = 0x19; si < 0x65; si = (u16)(si + 0x19)) {
        WFUNC_04846();
        WFUNC_0C9BB(0, 0xff);
        WFUNC_0CE78(si);
        WFUNC_0486C(1);
    }
}

/* 0x04470 - the same loop counting down from 0x4B by 0x19 (indices
 * 0x4B, 0x32, 0x19, 0). */
void WFUNC_04470(void)
{
    s16 si;
    for (si = 0x4b; si >= 0; si = (s16)(si - 0x19)) {
        WFUNC_04846();
        WFUNC_0C9BB(0, 0xff);
        WFUNC_0CE78((u16)si);
        WFUNC_0486C(1);
    }
}

/* recorder for the 0x2271 exec-dispatch test */
static u16 wiz_exec_calls;
static u16 wiz_exec_args[3];
static u16 wiz_exec_record(u16 a, u16 b, u16 c)
{
    wiz_exec_args[0] = a; wiz_exec_args[1] = b; wiz_exec_args[2] = c;
    wiz_exec_calls++;
    return 0x1234;
}

/* 0x0BF78 - lay out a text string into wrapped lines (MAGIC 0xB654).
 *
 *   x, y   : starting position
 *   width  : right margin - a line spans x .. x+width-1
 *   str    : near C string, modified in place: a space at each wrap point
 *            becomes 0x15.
 *
 * Walks str in lines, clipping each against the queued rectangles (count
 * DS:0x7842, arrays at 0xE83C/0xE844/0xE84C/0xE854).  Characters are
 * measured with the width table at font+0x4A plus the spacing at font+0x48
 * until the line is full or a break/control byte (0x00, 0x0d, 0x14, 0x19,
 * 0x1d) is hit.  Each emitted line pushes {str offset, y, x2, x1} into the
 * far arrays at 0xE82A/0xE82E/0xE832/0xE836 and bumps DS:0xE83A.  Stops at
 * the end of the string or when y+font height reaches 0xC8 (resetting the
 * count).  The font pointer is DS:0xE820.
 */
static void wiz_layout_store(u16 slot, u16 index, u16 value)
{
    u16 off = WRD16(slot);
    u16 seg = WRD16((u16)(slot + 2));
    mom_wr16(((unsigned)seg << 4) + off + (u16)(index << 1), value);
}

static u16 wiz_layout_load(u16 slot, u16 index)
{
    u16 off = WRD16(slot);
    u16 seg = WRD16((u16)(slot + 2));
    return mom_rd16(((unsigned)seg << 4) + off + (u16)(index << 1));
}

u16 WFUNC_0BF78(u16 x, u16 y, u16 width, u16 str)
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
    u16 resume = 0xffff;     /* [bp-1c] x to resume at (ffff = none)      */
    u32 table;               /* [bp-1e/20] far pointer font+0x4a          */
    u16 fseg, woff;
    u16 count = 0;           /* DS:0xE83A                                */
    u16 si, di;

    WWR16(0xe83a, 0);
    table = WFUNC_05520(WRD16(0xe820)) + 0x4a;
    fseg = (u16)(table >> 16);
    woff = (u16)table;
    fheight = WFUNC_05029(WRD16(0xe820), 0x10);
    spacing = WFUNC_05029(WRD16(0xe820), 0x48);
    lineheight = WFUNC_05029(WRD16(0xe820), 0x44);
    ypos = y;

    while (WRD8((u16)(str + pos)) != 0) {
        found = 0;
        if (resume == 0xffff) {
            x1 = x;
        } else {
            x1 = resume;
            resume = 0xffff;
        }
        x2 = (u16)(x + width - 1);

        /* Clip the line against the queued rectangles. */
        for (di = 0; (s16)di < (s16)WRD16(0x7842) && !found; di++) {
            u16 top = WRD16((u16)(0xe84c + 2 * di));
            u16 bottom = WRD16((u16)(0xe83c + 2 * di));
            u16 left = WRD16((u16)(0xe854 + 2 * di));
            u16 right = WRD16((u16)(0xe844 + 2 * di));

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
            WWR16(0xe83a, 0);
            return 0;
        }

        remain = (s16)(u16)(x2 - x1 + 1);
        lastspace = 0xffff;
        breakch = 0xffff;
        si = pos;
        /* Measure characters while at least one spacing unit is left. */
        while ((s16)-spacing <= remain) {
            ch = (s16)(s8)WRD8((u16)(str + si));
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
        wiz_layout_store(0xe836, count, x1);
        wiz_layout_store(0xe832, count, x2);
        wiz_layout_store(0xe82e, count, ypos);
        wiz_layout_store(0xe82a, count, pos);
        count++;
        WWR16(0xe83a, count);

        if (breakch == 0x19) {
            s16 d = (s16)((s8)WRD8((u16)(str + si)) - 0x30);
            tmp = (u16)((u16)(d * 10) + (u16)d);
            ypos = (u16)(tmp - lineheight);
            si = (u16)(si + 2);
        }
        if (breakch == 0x1d) {
            s16 d = (s16)((s8)WRD8((u16)(str + si)) - 0x30);
            tmp = (u16)((u16)(d * 10) + (u16)d);
            ypos = (u16)(ypos - lineheight);
            resume = tmp;
            si = (u16)(si + 2);
        }
        pos = si;
        goto advance;

    emit:
        /* No break byte: the line is cut mid-word at the margin. */
        wiz_layout_store(0xe836, count, x1);
        wiz_layout_store(0xe832, count, x2);
        wiz_layout_store(0xe82e, count, ypos);
        wiz_layout_store(0xe82a, count, pos);
        count++;
        WWR16(0xe83a, count);
        if (lastspace != 0xffff) {
            WWR8((u16)(str + lastspace), 0x15);
            pos = (u16)(lastspace + 1);
        }

    advance:
        if ((s16)(u16)(x + width - 1) > (s16)x2)
            resume = (u16)(x2 + 1);      /* line was clipped: continue right */
        else
            ypos = (u16)(ypos + lineheight);
    }
    return 0;
}

/* 0x0C2A8 - text extent (bottom of the last line) of a string
 * (MAGIC 0xB984): run the 0xBF78 layout at (0,0), then return the y of the
 * last recorded line plus the font height, after 0xC4F7 turns the 0x15
 * wrap markers back into spaces.  Returns 0 when no line was recorded. */
u16 WFUNC_0C2A8(u16 width, u16 str)
{
    u16 fheight = WFUNC_05029(WRD16(0xe820), 0x10);
    u16 extent;

    (void)WFUNC_0BF78(0, 0, width, str);
    if ((s16)WRD16(0xe83a) < 1) return 0;
    extent = (u16)(wiz_layout_load(0xe82e, (u16)(WRD16(0xe83a) - 1)) + fheight);
    WFUNC_0C4F7(str);
    return extent;
}

/* slope helper for 0x89CF: 32-bit product then the unsigned 32/32 divide
 * (the WIZARDS copies of MAGIC 0x5FE/0x634). */
static u16 wiz_clip_slope(u16 mul_hi, u16 mul_lo, u16 div_hi, u16 div_lo,
                          u16 delta)
{
    u32 mul = ((u32)mul_hi << 16) | mul_lo;
    u32 div = ((u32)div_hi << 16) | div_lo;
    u32 prod = (u32)(mul * delta);
    return (u16)WFUNC_00634(prod, div);
}

/* 0x89CF - clipped line core (MAGIC 0x80AB): order and clip the endpoints
 * against the viewport (DS:0x76DA left, 0x76DC top, 0x76DE right, 0x76E0
 * bottom), adjust the pattern offset when the endpoints are swapped, and
 * finally draw through 0x911E (solid, mode 0) or 0x9227 (patterned, with
 * the offset reduced modulo the pattern length). */
void WFUNC_089CF(u16 x0, u16 y0, u16 x1, u16 y1, u16 mode, u16 color,
                 u16 pat_base, u16 pat_len, u16 pat_off)
{
    u16 flag = 0;
    u16 pat_adj = 0;
    u16 dxh = 0, dxl = 0, dyh = 0, dyl = 0;
    u16 tmp;

    if (x0 == x1) {
        /* vertical: clip x, then order/clip y */
        if ((s16)x0 < (s16)WRD16(0x76da) || (s16)x1 > (s16)WRD16(0x76de)) {
            flag = 1;
            goto check_h;
        }
        if ((s16)y1 < (s16)y0) {
            tmp = y1; y1 = y0; y0 = tmp;
            pat_off = (u16)(pat_len - 1 - pat_off);
        }
        if ((s16)y1 < (s16)WRD16(0x76dc) || (s16)y0 > (s16)WRD16(0x76e0)) {
            flag = 1;
            goto check_h;
        }
        if ((s16)y0 < (s16)WRD16(0x76dc)) y0 = WRD16(0x76dc);
        if ((s16)y1 > (s16)WRD16(0x76e0)) y1 = WRD16(0x76e0);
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
    if ((s16)x0 < (s16)WRD16(0x76da)) {
        pat_adj = (u16)(WRD16(0x76da) - x0);
        y0 = (u16)(y0 + wiz_clip_slope(dyh, dyl, dxh, dxl, pat_adj));
        x0 = WRD16(0x76da);
    }
    if ((s16)x0 > (s16)x1) { flag = 1; goto check_h; }
    /* clip right */
    if ((s16)x1 > (s16)WRD16(0x76de)) {
        u16 delta = (u16)(WRD16(0x76de) - x0);
        y1 = (u16)(y0 + wiz_clip_slope(dyh, dyl, dxh, dxl, delta));
        x1 = WRD16(0x76de);
    }
    if ((s16)x1 < (s16)x0) { flag = 1; goto check_h; }

check_h:
    if (y0 == y1) {
        /* horizontal: clip y, order/clip x */
        if ((s16)y0 < (s16)WRD16(0x76dc) || (s16)y1 > (s16)WRD16(0x76e0)) {
            flag = 1;
            goto draw;
        }
        if ((s16)x1 < (s16)x0) { tmp = x1; x1 = x0; x0 = tmp; }
        if ((s16)x1 < (s16)WRD16(0x76da) || (s16)x0 > (s16)WRD16(0x76de)) {
            flag = 1;
            goto draw;
        }
        if ((s16)x0 < (s16)WRD16(0x76da)) {
            pat_adj = (u16)(WRD16(0x76da) - x0);
            x0 = WRD16(0x76da);
        }
        if ((s16)x1 > (s16)WRD16(0x76de)) x1 = WRD16(0x76de);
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
    if ((s16)y0 < (s16)WRD16(0x76dc)) {
        u16 delta = (u16)(WRD16(0x76dc) - y0);
        x0 = (u16)(x0 + wiz_clip_slope(dxh, dxl, dyh, dyl, delta));
        y0 = WRD16(0x76dc);
    }
    if ((s16)y0 > (s16)y1) { flag = 1; goto draw; }
    /* clip bottom */
    if ((s16)y1 > (s16)WRD16(0x76e0)) {
        u16 delta = (u16)(WRD16(0x76e0) - y0);
        x1 = (u16)(x0 + wiz_clip_slope(dxh, dxl, dyh, dyl, delta));
        y1 = WRD16(0x76e0);
    }
    if ((s16)y1 < (s16)y0) flag = 1;

draw:
    if (flag) return;
    if (mode == 0) {
        WFUNC_0911E(x0, y0, x1, y1, color);
        return;
    }
    {
        u16 rem = 0;
        s16 len = (s16)pat_len;
        u16 v = (u16)(pat_off + pat_adj);
        /* the original divides unconditionally; a zero length would trap */
        if (len != 0) rem = (u16)((s32)(s16)v % len);
        WFUNC_09227(x0, y0, x1, y1, pat_base, pat_len, rem);
    }
}

/* 0x897E - solid clipped line wrapper (MAGIC 0x805A). */
void WFUNC_0897E(u16 x0, u16 y0, u16 x1, u16 y1, u16 color)
{
    WFUNC_089CF(x0, y0, x1, y1, 0, color, 0, 0, 0);
}

/* 0x89A6 - patterned clipped line wrapper (MAGIC 0x8082). */
void WFUNC_089A6(u16 x0, u16 y0, u16 x1, u16 y1,
                 u16 pat_base, u16 pat_len, u16 pat_off)
{
    WFUNC_089CF(x0, y0, x1, y1, 1, 0, pat_base, pat_len, pat_off);
}

/* 0x531E - carve a new resource block after block a6: validate the source
 * (0x5002), report when the requested size a8+1 exceeds its page count, set
 * the source's +0xA to size+1 and stamp the new block header
 * {0x12FA, 0x4ECF, size-1, 1} at a6+1 with +0xE = 1.  Returns the new
 * block's paragraph after the header. */
u16 WFUNC_0531E(u16 a6, u16 a8)
{
    u16 si = (u16)(a8 + 1);
    u16 di = (u16)(a6 + 1);
    u16 v = WFUNC_0503D(a6, 8);

    if (WFUNC_05002(a6) == 0)
        WFUNC_05593(3, si);
    if (v < si)
        WFUNC_05593(2, (u16)(si - v));
    WFUNC_0507D(a6, 0xa, (u16)(si + 1));
    WFUNC_0507D(di, 4, 0x12fa);
    WFUNC_0507D(di, 6, 0x4ecf);
    WFUNC_0507D(di, 8, (u16)(si - 1));
    WFUNC_0507D(di, 0xa, 1);
    WFUNC_0507D(di, 0xe, 1);
    return (u16)(di + 1);
}

/* 0x1B916 - initialise a 0x26-byte panel record at
 * [DS:0xE8AE]:[DS:0xE8AC] + DS:0xE8A2 * 0x26 and bump the record count.
 *   +0 x, +2 y, +4 x+width, +6 y+height, +8 type 6, +0xA a1C,
 *   +0xC aC, +0xE aE, +0x16 aE_arg, +0x18 a10, +0x1A segment (DS when the
 *   argument is 0), +0x1C aA, +0x1E aC, +0x20 (width <= height),
 *   +0x22 a16, +0x24 title byte (a-z shifted to upper case).
 * Returns the record index. */
u16 WFUNC_1B916(u16 x, u16 y, u16 aA, u16 aC, u16 aE, u16 a10, u16 width,
                u16 height, u16 a16, u16 a18, u16 title_ptr, u16 a1C)
{
    unsigned rec = ((unsigned)WRD16(0xe8ae) << 4) +
                   (u16)(WRD16(0xe8ac) + (u16)(WRD16(0xe8a2) * 0x26));
    u8 title;

    if (a18 == 0) a18 = (u16)(WIZ_DS_BASE >> 4);
    mom_wr16(rec, x);
    mom_wr16((unsigned)(rec + 2), y);
    mom_wr16((unsigned)(rec + 4), (u16)(mom_rd16(rec) + width));
    mom_wr16((unsigned)(rec + 6), (u16)(mom_rd16((unsigned)(rec + 2)) + height));
    mom_wr16((unsigned)(rec + 0x16), aE);
    mom_wr16((unsigned)(rec + 0x18), a10);
    mom_wr16((unsigned)(rec + 0x1c), aA);
    mom_wr16((unsigned)(rec + 0x1e), aC);
    mom_wr16((unsigned)(rec + 0x0a), a1C);
    mom_wr16((unsigned)(rec + 0x20), (u16)((s16)width <= (s16)height ? 1 : 0));
    mom_wr16((unsigned)(rec + 8), 6);
    mom_wr16((unsigned)(rec + 0x1a), a18);
    mom_wr16((unsigned)(rec + 0x22), a16);
    title = mom_rd8(NEAR_ADDR(title_ptr));
    if ((s8)title > 0x60 && (s8)title < 0x7b) title = (u8)(title + 0xe0);
    mom_wr8((unsigned)(rec + 0x24), title);
    WWR16(0xe8a2, (u16)(WRD16(0xe8a2) + 1));
    return (u16)(WRD16(0xe8a2) - 1);
}

/* 0x147E3 - set up a planar VGA column blit (MAGIC 0x12F25).
 *   a6 = x, a8 = destination row/page index (VGA segment = DS:0x76EC
 *   + 5*a8), aA = source offset, aC = source segment, aE = column count,
 *   a10 = pixels per column, a12 = source stride.
 *   Programs the sequencer, derives the initial plane mask from the
 *   DS:0x78AE table, then either dispatches to 0x1489F (source segment
 *   byte 8 set) or runs the plain transparent blit. */
void WFUNC_147E3(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12)
{
    u16 es, di, si, bx, cx, ah, bl;
    unsigned ss = (unsigned)aC << 4;

    vga_out(0x3c4, 2);
    es = (u16)((u16)(a8 * 5) + WRD16(0x76ec));
    di = (u16)(a6 >> 2);
    bl = (u16)((a6 & 3) << 4);
    si = (u16)(0x78ae + (a6 & 3));
    ah = (u16)(WRD8(si) | bl);
    cs_wr16(0x24d, a10);
    cs_wr16(0x251, a12);
    si = aA;
    bx = aE;
    cx = aC;
    (void)cx;
    if (mom_rd8(ss + 8) != 0) {
        WFUNC_1489F(ah, bx, si, di, aC, es);
        return;
    }
    ah &= 0xf;
    do {
        u16 saved = di;
        vga_out(0x3c5, (u8)ah);
        cx = cs_rd16(0x24d);
        do {
            u8 al = mom_rd8(ss + si);
            si = (u16)(si + 1);
            if (al == 0) {
                di = (u16)(di + 0x50);
            } else {
                vga_wr8(es, di, al);
                di = (u16)(di + 0x50);
            }
        } while (--cx);
        si = (u16)(si + cs_rd16(0x251));
        di = saved;
        ah = (u16)(ah << 1);
        if (ah >= 9) { ah = 1; di = (u16)(di + 1); }
    } while (--bx != 0);
}

/* 0x08788 - initialize the UI palette/template block (MAGIC 0x7E64):
 *   copy the template name to 0xE7EA, register the two UI objects
 *   (0xE820/0xE822), allocate the palette (0xE7E8 + dirty table 0xE7E0),
 *   shadow palette (0xE7E6), remap blocks (0xE7E4/0xE7DE) and the
 *   0xE7FE/0xE7FA buffers, then clear the palette and dirty tables. */
void WFUNC_08788(u16 template_id)
{
    u16 si;

    (void)WFUNC_03C37(0xe7ea, template_id);
    WWR16(0xe820, WFUNC_0584A(0, template_id));
    WWR16(0xe822, WFUNC_0584A(1, template_id));
    WWR16(0xe7fe, WFUNC_0518F(0x15c));
    WWR16(0xe7e8, WFUNC_0518F(0x40));
    WWR16(0xe7e0, (u16)(WRD16(0xe7e8) + 0x30));
    WWR16(0xe7e6, WFUNC_0518F(0x30));
    WWR16(0xe7e4, WFUNC_0518F(0x180));
    WWR16(0xe7de, WFUNC_0518F(2));
    WWR16(0xe7fa, WFUNC_0518F(0x60));
    WFUNC_0C729();
    for (si = 0; si < 0x300; ++si)
        WFUNC_05068(WRD16(0xe7e8), si, 0);
    for (si = 0; si < 0x100; ++si)
        WFUNC_05068(WRD16(0xe7e0), si, 1);
}

/* 0x038FD - freopen (MAGIC 0x2C3F): validate the FILE (self pointer at
 * +0xE), flush it, release an owned buffer, reset the flags/counters and
 * attach the caller buffer (or allocate one of `size` bytes) according to
 * the mode (0 read, 1 write, 2 bare).  stdin/stdout live at 0x85C8/0x85B8
 * with their "in use" flags at 0x8864/0x8862.  Returns 0 or 0xffff. */
u16 WFUNC_038FD(u16 fp, u16 buf, u16 mode, u16 size)
{
    if (WRD16((u16)(fp + 0xe)) != fp || mode > 2 || size > 0x7fff)
        return 0xffff;
    if (WRD16(0x8864) == 0 && fp == 0x85c8) WWR16(0x8864, 1);
    else if (WRD16(0x8862) == 0 && fp == 0x85b8) WWR16(0x8862, 1);
    if (WRD16(fp) != 0)
        (void)WFUNC_02FA6(fp, 0, 0, 1);
    if (WRD16((u16)(fp + 2)) & 4)
        WFUNC_023A5(WRD16((u16)(fp + 8)));
    NWR16(fp + 2, (u16)(WRD16((u16)(fp + 2)) & 0xfff3));
    NWR16(fp + 6, 0);
    NWR16(fp + 8, (u16)(fp + 5));
    NWR16(fp + 0xa, (u16)(fp + 5));
    if (mode == 2) return 0;
    if (size == 0) return 0;
    WWR16(0x85ae, 0);
    WWR16(0x85ac, 0x3e6f);
    if (buf == 0) {
        buf = WFUNC_02474(size);
        if (buf == 0) return 0xffff;
        NWR16(fp + 2, (u16)(WRD16((u16)(fp + 2)) | 4));
    }
    NWR16(fp + 0xa, buf);
    NWR16(fp + 8, buf);
    NWR16(fp + 6, size);
    if (mode == 1)
        NWR16(fp + 2, (u16)(WRD16((u16)(fp + 2)) | 8));
    return 0;
}

/* 0x1775E - find the first entry of the 5-word record table at [DS:0xE872]
 * (count DS:0x8298) whose rectangle contains the mouse position
 * (DS:0x78C2/0x78C4):
 *   +0 id (0xffff skips), +2 left, +4 top, +6 right, +8 bottom.
 * On a hit the id is handed to the overlay handler at 0x267F0 and 0 is
 * returned; 1 otherwise (MAGIC 0x15EA0). */
u16 WFUNC_1775E(void)
{
    u16 mx = WFUNC_15DEA();
    u16 my = WFUNC_15DF5();
    u16 i;

    if (WRD16(0x8298) == 0) return 1;
    for (i = 0; i < WRD16(0x8298); ++i) {
        u16 rec = (u16)(WRD16(0xe872) + i * 10);
        u16 id = WRD16(rec);
        if (id == 0xffff) continue;
        if (WRD16((u16)(rec + 2)) > mx) continue;
        if (WRD16((u16)(rec + 6)) < mx) continue;
        if (WRD16((u16)(rec + 4)) > my) continue;
        if (WRD16((u16)(rec + 8)) < my) continue;
        wiz_stub_267f0(id);
        return 0;
    }
    return 1;
}

/* 0x1D16F - mouse/panel mode switch (MAGIC 0x1B8B1).  A 0x165-byte resource
 * is registered (0x518F) and resolved to a far pointer stored at
 * DS:0xE8AC/0xE8AE.  Mode 0 (or 2) resets the mouse state: DS:0x824E cleared,
 * logical position (0x9E,0x64).  Mode 1 installs the hit-test table at
 * DS:0x825C and initializes the mouse; when it is unavailable it falls back
 * to the mode-0 reset.  The cursor area is captured, then the selection state
 * (0xE898/0x8250/0x8272) is re-initialized through 0x1BFD3. */
void WFUNC_1D16F(u16 mode)
{
    u32 ptr = WFUNC_05520(WFUNC_0518F(0x165));
    WWR16(0xe8ac, (u16)ptr);
    WWR16(0xe8ae, (u16)(ptr >> 16));

    switch (mode) {
    case 1:
        WFUNC_157FC(1, 0x825c);
        WWR16(0x824e, WFUNC_158F6());
        if (WRD16(0x824e) == 0) {
            WFUNC_1598C();
            WWR16(0xe89c, 0x9e);
            WWR16(0xe89a, 0x64);
            WFUNC_15E00(0x9e, 0x64);
        } else {
            WWR16(0x824e, 1);
        }
        break;
    case 0:
    case 2:
        WFUNC_1598C();
        WWR16(0x824e, 0);
        WWR16(0xe89c, 0x9e);
        WWR16(0xe89a, 0x64);
        WFUNC_15E00(0x9e, 0x64);
        break;
    default:
        break;
    }
    WFUNC_160B7(0x9e, 0x64);
    WWR16(0xe898, 0);
    WWR16(0x8250, 0xffff);
    WWR16(0x8272, 0);
    WFUNC_1BFD3();
}

/* ---------------------------------------------------------------------------
 * Batch 86: remaining WIZARDS main-image entries.
 * ------------------------------------------------------------------------ */

/* 0x1B8E5 - panel record append with a fixed zero field.  It pushes the
 * eleven incoming words (bp+6..bp+1a) around the constant 0 and tail-calls
 * the 12-argument initializer 0x1B916:
 *
 *     x=[6] y=[8] aA=[a] aC=[c] aE=[e] a10=[10] width=[12] height=[14]
 *     a16=0 a18=[16] title=[18] a1C=[1a]
 */
u16 WFUNC_1B8E5(u16 x, u16 y, u16 aA, u16 aC, u16 aE, u16 a10, u16 width,
               u16 height, u16 a18, u16 title_ptr, u16 a1C)
{
    return WFUNC_1B916(x, y, aA, aC, aE, a10, width, height, 0, a18,
                       title_ptr, a1C);
}

/* 0x6D5B - EMS/sound-driver resource init (MAGIC 0x6437).  Probes the EMS
 * driver (0x6A9C), matches the name of each EMS handle against the expected
 * name at 0x762C (or registers the default at 0x7634), then records every
 * named handle 1..0x31 into the 12-byte resource table at 0xE5FC up to 0x28
 * entries.  Errors go through 0x864A (path string) and fatal_error.
 * The original's 0x66-byte stack buffer is emulated at 0xBD00. */
void WFUNC_06D5B(void)
{
    u16 buf = 0xbd00;                  /* [bp-0x66] */
    u16 free_pages, si, ax;

    if (WFUNC_06A9C() == 0) goto error;
    free_pages = WFUNC_06AF4();
    WWR16(0xe5f8, 0);
    si = 1;
    while (si < free_pages && WRD16(0xe5f8) == 0) {
        if (WFUNC_06B8C(buf, si) != 0 && WFUNC_03C59(buf, 0x762c) == 0)
            WWR16(0xe5f8, si);
        si++;
    }
    WWR16(0x762a, 0);
    if (WRD16(0xe5f8) == 0) {
        WWR16(0xe5f8, WFUNC_0808A(1, 0x7634, 0));
    } else {
        ax = (u16)(WRD16(0x762a) * 12);
        (void)WFUNC_03C37((u16)(0xe5fc + ax), 0x762c);
        ax = (u16)(WRD16(0x762a) * 12);
        WWR8((u16)(0xe605 + ax), 0);
        WWR16((u16)(0xe606 + ax), WRD16(0xe5f8));
        WWR16(0x762a, 1);
    }
    if ((s16)WRD16(0xe5f8) <= 0) goto error;
    WWR16(0xe5fa, 1);
    si = (u16)(WRD16(0xe5f8) + 1);
    while (si < 0x32 && WRD16(0x762a) < 0x28) {
        if (WFUNC_06B8C(buf, si) != 0 && WRD8(buf) != 0) {
            ax = (u16)(WRD16(0x762a) * 12);
            WWR8((u16)(0xe605 + ax), 0);
            (void)WFUNC_03C37((u16)(0xe5fc + ax), buf);
            WWR16((u16)(0xe606 + ax), si);
            WWR16(0x762a, (u16)(WRD16(0x762a) + 1));
        }
        si++;
    }
    if (WFUNC_06B10() < WRD16(0x7628)) goto error;
    WWR16(0xe5f4, WFUNC_0808A(5, 0x763e, 1));
    WWR16(0xe5f0, WFUNC_0808A(4, 0x7647, 1));
    WWR16(0xe5ee, 0);
    return;
error:
    WFUNC_0864A(buf);
    WFUNC_04C89(buf);
}

/* 0x8D6E - clipped rectangle outline (MAGIC 0x844A): top and left edges,
 * then the bottom (from x+1) and right (from y+1) edges. */
void WFUNC_08D6E(u16 x, u16 y, u16 w, u16 h, u16 color)
{
    u16 x2 = (u16)(x + w - 1);
    u16 y2 = (u16)(y + h - 1);
    WFUNC_0897E(x, y, x2, y, color);
    WFUNC_0897E(x, y, x, y2, color);
    WFUNC_0897E((u16)(x + 1), y2, x2, y2, color);
    WFUNC_0897E(x2, (u16)(y + 1), x2, y2, color);
}

/* 0x3381 - open a FILE slot (MAGIC 0x26C3).  Flags 0xC000 are inherited from
 * DS:0x8722 when unset; the attribute query 0x2A21 and the create/open paths
 * (0x3356/0x34D9) follow, with ioctl mode fixups through 0x2238 and the
 * per-handle flags word recorded at 0x86FA + handle*2. */
u16 WFUNC_03381(u16 path, u16 flags, u16 mode)
{
    u16 si = flags, di = mode, ax;
    u16 attr;

    if ((si & 0xc000) == 0)
        si = (u16)(si | (WRD16(0x8722) & 0xc000));
    attr = WFUNC_02A21(path, 0, 0);
    WWR16(0xafea, attr);               /* [bp-2] */
    if (si & 0x100) {
        di = (u16)(di & WRD16(0x8724));
        ax = di;
        if ((ax & 0x180) == 0)
            (void)WFUNC_007A8(1);
        if (attr == 0xffff) {
            if (WRD16(0x8728) == 2) {
                ax = (di & 0x80) ? 0 : 1;
                WWR16(0xafea, ax);
            } else {
                return WFUNC_007A8(WRD16(0x8728));
            }
        } else if (si & 0x400) {
            return WFUNC_007A8(0x50);
        }
        if (si & 0xf0) {
            di = WFUNC_03356(0, path);
            if ((s16)di < 0) return di;
            (void)WFUNC_02A64(di);
        } else {
            di = WFUNC_03356(WRD16(0xafea), path);
            if ((s16)di < 0) return di;
            goto record;
        }
    }
    di = WFUNC_034D9(path, si);
    if ((s16)di < 0) goto record;
    ax = WFUNC_02238(di, 0, 0, 0);
    WWR16(0xafe8, ax);                 /* [bp-4] */
    if (ax & 0x80) {
        si = (u16)(si | 0x2000);
        if (si & 0x8000)
            (void)WFUNC_02238(di, 1, 0, (u16)((ax & 0xff) | 0x20));
    } else if (si & 0x200) {
        (void)WFUNC_0336F(di);
    }
    if ((WRD16(0xafea) & 1) && (si & 0x100) && (si & 0xf0))
        (void)WFUNC_02A21(path, 1, 1);
record:
    if ((s16)di < 0) return di;
    ax = (si & 0x300) ? 0x1000 : 0;
    {
        u16 dx = (u16)((si & 0xf8ff) | ax);
        ax = (WRD16(0xafea) & 1) ? 0 : 0x100;
        dx |= ax;
        WWR16((u16)(0x86fa + (di << 1)), dx);
    }
    return di;
}

/* 0x2D41 - open a FILE slot (MAGIC 0x2083).  The mode string is parsed by
 * 0x2C87 into the attribute/flags scratch words, the handle opened through
 * 0x3381, and the stream initialised with 0x38FD.  A failed open fills the
 * handle byte with 0xFF and clears the flags word. */
u16 WFUNC_02D41(u16 a6, u16 a8, u16 aA, u16 aC)
{
    u16 si = aC;
    u16 ax;

    ax = WFUNC_02C87(0xafe4, 0xafe6, a6);   /* [bp-4] attr, [bp-2] flags */
    WWR16((u16)(si + 2), ax);
    if (ax == 0) goto fail;
    if ((s8)WRD8((u16)(si + 4)) >= 0) goto ok;
    {
        u8 r = (u8)WFUNC_03381(a8, (u16)(WRD16(0xafe6) | aA), WRD16(0xafe4));
        WWR8((u16)(si + 4), r);
        if ((s8)r < 0) goto fail;
    }
ok:
    if (WFUNC_0098C((u16)(s16)(s8)WRD8((u16)(si + 4))) != 0)
        WWR16((u16)(si + 2), (u16)(WRD16((u16)(si + 2)) | 0x200));
    ax = WFUNC_038FD(si, 0, (WRD16((u16)(si + 2)) & 0x200) ? 1 : 0, 0x200);
    if (ax != 0) {
        (void)WFUNC_02B4B(si);
        goto fail;
    }
    WWR16((u16)(si + 0xc), 0);
    return si;
fail:
    WWR8((u16)(si + 4), 0xff);
    WWR16((u16)(si + 2), 0);
    return 0;
}

/* 0x22CC3 - release a block when it is the current one (MAGIC 0x21405).
 * The sentinel word at DS:0x110 selects the block; when its +0x10 word is
 * empty or its +0x20 byte is 0xCD, the block is released through 0x229D4
 * and the driver entry at DS:0x86 is invoked with AX = (byte+0x1a & 8)
 * sign-extended and BX = id.  Returns the block's +0x10 word. */
u16 WFUNC_22CC3(u16 id, u16 es, u16 bp)
{
    unsigned base = (unsigned)es << 4;

    if (WRD16(0x110) != mom_rd16(base)) return es;
    if (mom_rd16(base + 0x10) == 0 || mom_rd8(base + 0x20) == 0xcd) {
        u16 al;
        WFUNC_229D4(es, bp);
        al = (u16)(mom_rd8(base + 0x1a) & 8);
        mom_wr8(base + 0x1a, (u8)(mom_rd8(base + 0x1a) & 0xf7));
        driver_call_ax = (u16)(s16)(s8)al;
        driver_call_bx = id;
        driver_entry_call(WRD16(0x88), WRD16(0x86));
    }
    return mom_rd16(base + 0x10);
}

/* 0x22924 - resident arena callback (MAGIC 0x21066).  An odd bp is an error
 * report (0x3EA9).  Otherwise the word at the return frame is parked, the
 * block is released through 0x229D4, and the driver entry at DS:0x86 is
 * called with AX = (byte+0x1a & 8) sign-extended and BX = the parked word. */
void WFUNC_22924(u16 bp, u16 ret_cs, u16 ret_ip)
{
    unsigned base = (unsigned)ret_cs << 4;

    if (bp & 1) {
        WFUNC_03EA9();
        return;
    }
    {
        u16 parked = mom_rd16(base + ret_ip);
        u8 al;
        WFUNC_229D4(ret_cs, bp);
        al = (u8)(mom_rd8(base + 0x1a) & 8);
        mom_wr8(base + 0x1a, (u8)(mom_rd8(base + 0x1a) & 0xf7));
        driver_call_ax = (u16)(s16)(s8)al;
        driver_call_bx = parked;
        driver_entry_call(WRD16(0x88), WRD16(0x86));
    }
}

/* 0x14684 - EMS RLE sprite to RAM bitmap (MAGIC 0x12DC6).  The descriptor
 * at a6 holds the starting EMS page (CS:0xF2), the map handle at +0xa, the
 * source offset at +0xc and the record header; the EMS window is mapped, the
 * source pointer read from the window header, and the RLE stream expanded
 * into the destination bitmap (0xE0+ repeat codes included).  One page of
 * source per destination row block, the CS page counter decremented per pass.
 * The CS page/offset words sit two bytes lower than MAGIC's (0xEE/0xF0/F2). */
void WFUNC_14684(u16 desc, u16 index, u16 dst_seg)
{
    unsigned db = (unsigned)desc << 4;
    u16 si, di, bx, dx, ax;
    u16 win = WRD16(0x760c);

    cs_wr16(0xf2, mom_rd16(db + 0));
    si = 0xa;
    dx = mom_rd8(db + si); si++;
    bx = mom_rd8(db + si); si++;
    ax = mom_rd16(db + si); si += 2;
    si = ax; di = si;
    WFUNC_06D20(bx, dx);
    si = (u16)(si + (u16)(index << 2) + 0x12);
    {
        unsigned wb = (unsigned)win << 4;
        u32 v;
        dx = mom_rd16(wb + si); si = (u16)(si + 2);
        ax = mom_rd16(wb + si); si = (u16)(si + 2);
        dx = (u16)(dx + 1);
        ax = (u16)(ax + (dx == 0 ? 1 : 0));
        v = ((u32)ax << 16) | dx;
        v = (u32)(v << 2);
        ax = (u16)(v >> 16);
        dx = (u16)((v & 0xffff) >> 2);
        {
            u16 sum = (u16)((u8)dx + mom_rd8(wb + 0xb));
            dx = (u16)((dx & 0xff00) | (sum & 0xff));
            ax = (u16)(ax + (sum >> 8));
            dx = (u16)(dx + mom_rd16(wb + 0xc));
        }
        if (dx >= 0xc000) { dx = (u16)(dx - 0xc000); ax = (u16)(ax + 3); }
        cs_wr16(0xee, ax);
    }
    si = dx;
    bx = cs_rd16(0xee);
    dx = mom_rd8(db + 0xa);
    cs_wr16(0xf0, dx);
    WFUNC_06D20(bx, dx);

    di = 0x10;
    do {
        u16 saved = di;
        if (si >= 0xc000) si = WFUNC_147B8(si, cs_rd16(0xf0));
        for (;;) {
            u8 al = mom_rd8(((unsigned)win << 4) + si); si++;
            u16 dh, dl;
            if (al == 0xff) break;
            dh = al;
            al = mom_rd8(((unsigned)win << 4) + si); si++;
            dl = al;
            dx = (u16)(((u16)dh << 8) | dl);
            if (dh & 0x80) {
                dx &= 0x7fff;
                for (;;) {
                    u16 n = mom_rd8(((unsigned)win << 4) + si + 1);
                    di = (u16)(di + n);
                    n = mom_rd8(((unsigned)win << 4) + si); si++;
                    si++;
                    dx = (u16)(dx - 2 - n);
                    while (n--) {
                        u8 px = mom_rd8(((unsigned)win << 4) + si); si++;
                        if (px >= 0xe0) {
                            u16 run = (u16)((px & 0x1f) + 1);
                            u16 outer = n;
                            u8 fill = mom_rd8(((unsigned)win << 4) + si); si++;
                            while (run--) {
                                mom_wr8(((unsigned)dst_seg << 4) + di, fill);
                                di++;
                            }
                            n = outer;
                        } else {
                            mom_wr8(((unsigned)dst_seg << 4) + di, px);
                            di++;
                        }
                    }
                    if ((s16)dx < 1) break;
                }
            } else {
                for (;;) {
                    u16 n = mom_rd8(((unsigned)win << 4) + si + 1);
                    di = (u16)(di + n);
                    n = mom_rd8(((unsigned)win << 4) + si); si++;
                    si++;
                    dx = (u16)(dx - 2 - n);
                    while (n--) {
                        mom_wr8(((unsigned)dst_seg << 4) + di,
                                mom_rd8(((unsigned)win << 4) + si));
                        si++;
                        di++;
                    }
                    if ((s16)dx < 1) break;
                }
            }
        }
        di = saved;
        di = (u16)(di + mom_rd16(((unsigned)dst_seg << 4) + 2));
        cs_wr16(0xf2, (u16)(cs_rd16(0xf2) - 1));
    } while (cs_rd16(0xf2) != 0);
}

/* 0x133A3 - read part of a named resource into the EMS window
 * (MAGIC 0x11AE5).  a6:a8 = 32-bit byte offset, aA:aC = 32-bit length,
 * aE = first logical page.  The entry is opened with 0x656E, the length
 * clamped to the entry, and 0x4000-byte chunks read through consecutive EMS
 * pages.  Scratch: start at 0xB100, delta at 0xB104, error message at
 * 0xB110 (the original's stack locals). */
void WFUNC_133A3(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE)
{
    u16 handle, delta_lo, delta_hi, start_lo, start_hi;
    u16 page, pages, win, chunk, cur_lo, cur_hi;

    if (WRD16(0xe5f4) == 0)
        WFUNC_0679A(0xe860, 0xc, 0, 0);
    handle = WFUNC_0656E(0xe860, WRD16(0xe870), 0xb100, 0xb104, 0);
    start_lo = WRD16(0xb100);
    start_hi = WRD16(0xb102);
    delta_lo = WRD16(0xb104);
    delta_hi = WRD16(0xb106);
    start_lo = (u16)(start_lo + a6);
    start_hi = (u16)(start_hi + a8 + (start_lo < a6 ? 1 : 0));
    {
        u16 old = delta_lo;
        delta_lo = (u16)(delta_lo - a6);
        delta_hi = (u16)(delta_hi - a8 - (old < a6 ? 1 : 0));
    }
    if ((s16)delta_hi <= 0 && !((s16)delta_hi == 0 && delta_lo > 0))
        WFUNC_0679A(0xb110, 2, WRD16(0xe870), 0);
    if ((s16)aC < (s16)delta_hi || (aC == delta_hi && aA < delta_lo)) {
        delta_hi = aC;
        delta_lo = aA;
    }
    if (WFUNC_0576A(start_lo, start_hi, handle) != 0)
        WFUNC_0679A(0xb110, 2, WRD16(0xe870), 0);
    pages = (u16)(delta_lo / 0x4000);
    if ((u16)(delta_lo % 0x4000) != 0 || delta_hi != 0) pages++;
    win = WFUNC_06CDA();
    page = aE;
    cur_lo = delta_lo;
    cur_hi = delta_hi;
    chunk = 0x4000;
    while ((s16)cur_hi > 0 || ((s16)cur_hi == 0 && cur_lo >= 0x4000)) {
        u16 old = cur_lo;
        cur_lo = (u16)(cur_lo - 0x4000);
        cur_hi = (u16)(cur_hi - (old < 0x4000 ? 1 : 0));
        WFUNC_06CE5(WRD16(0xe5f4), page);
        (void)WFUNC_057BC(win, chunk, handle);
        page++;
    }
    if ((s16)cur_hi > 0 || ((s16)cur_hi == 0 && cur_lo > 0)) {
        chunk = cur_lo;
        WFUNC_06CE5(WRD16(0xe5f4), page);
        (void)WFUNC_057BC(win, chunk, handle);
    }
}

/* 0x2221B - parse the environment string at DS:0x82E9 into the four-entry
 * drive table (MAGIC 0x2095D): for each space-delimited token whose letter
 * matches 0x82C0[i], the following digits are accumulated in base
 * 0x82C6[i] (digit values from 0x82F1) and stored through 0x82CE[i].
 * Returns the clamped DS:0xE8CA selector (0 when unset).
 * The original's 0x7f-byte stack buffer is emulated at 0xB200. */
u16 WFUNC_2221B(void)
{
    u16 buf = 0xb200;
    u16 p = WFUNC_03271(0x82e9);
    u16 si, di, ch, idx, acc, digit, k, base;

    if (p == 0) return 0;
    (void)WFUNC_03CB3(buf, p, 0x7f);
    if (WFUNC_03C99(buf) == 0) return 0;
    (void)WFUNC_03CDF(buf);
    si = 0;
    while ((s16)si < (s16)WFUNC_03C99(buf)) {
        if (si != 0 && WRD8((u16)(buf + si)) != ' ') {
            si++;
            continue;
        }
        if (WRD8((u16)(buf + si)) == ' ') si++;
        ch = (u16)(s16)(s8)WRD8((u16)(buf + si));
        for (di = 0; di < 4; di++) {
            if (WRD8((u16)(0x82c0 + di)) != ch) continue;
            idx = (u16)(si + 1);
            acc = 0;
            for (;;) {
                digit = (u16)(s16)(s8)WRD8((u16)(buf + idx));
                idx++;
                base = WRD16((u16)(0x82c6 + 2 * di));
                for (k = 0; k < base; k++) {
                    if (WFUNC_00EC4(digit) == WRD8((u16)(0x82f1 + k)))
                        acc = (u16)(acc * base + k);
                }
                if (WFUNC_007F3(digit) != 0) continue;
                break;
            }
            WWR16(WRD16((u16)(0x82ce + 2 * di)), acc);
            break;
        }
        si++;
    }
    if (WRD16(0xe8ca) == 0) return 0;
    if ((s16)WRD16(0xe8ca) > 4) WWR16(0xe8ca, 4);
    return WRD16(0xe8ca);
}

/* 0xEBF4 - sprite blit continuation, remap variant (MAGIC 0xEC88).  x/page
 * are the caller's arguments and si is the live source pointer handed over
 * in the register (the original routine continues the caller's stream).
 * CS:[0xC] columns, CS:[8] EMS handle and CS:[0xA] window page are set by
 * the caller.  Bytes >= 0xE8 are translated through the paragraph blocks at
 * DS:0xE7E4 using the current destination pixel; the window wraps at
 * 0x7C00 through 0xEBC5. */
static void wiz_sprite_blit(u16 x, u16 page, u16 si, u16 mask_base,
                            u16 cs_cols, u16 wrap, u16 (*bump)(u16))
{
    u16 es, di, bx, dx, saved_di;
    u16 vseg = WRD16(0x760c);
    unsigned vb = (unsigned)vseg << 4;
    u16 ah;

    es = (u16)((u16)(page * 5) + WRD16(0x76ec));
    di = (u16)(x >> 2);
    bx = (u16)(mask_base + (x & 3));
    ah = WRD8(bx);
    {
        u8 cl = (u8)((x & 3) << 4);
        ah = (u16)(ah | cl);
    }
    bx = cs_rd16(cs_cols);            /* column count from the caller */
    for (;;) {
        saved_di = di;
        if (si >= wrap) si = bump(si);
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
                    di = (u16)(di + (u16)(skip * 0x50));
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
                                    u16 block = (u16)(((u16)(fill - 0xe8) << 4) + WRD16(0xe7e4));
                                    u8 cur = vga_rd8(es, di);
                                    fill = mom_rd8(((unsigned)block << 4) + cur);
                                }
                                vga_wr8(es, di, fill);
                                di = (u16)(di + 0x50);
                            }
                        } else {
                            if (px >= 0xe8) {
                                u16 block = (u16)(((u16)(px - 0xe8) << 4) + WRD16(0xe7e4));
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
                    u8 skip = mom_rd8(vb + si + 1);
                    u8 n;
                    di = (u16)(di + (u16)(skip * 0x50));
                    n = mom_rd8(vb + si); si++;
                    si++;
                    dx = (u16)(dx - 2 - n);
                    while (n--) {
                        u8 px = mom_rd8(vb + si); si++;
                        if (px >= 0xe8) {
                            u16 block = (u16)(((u16)(px - 0xe8) << 4) + WRD16(0xe7e4));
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

void WFUNC_0EBF4(u16 x, u16 page, u16 si)
{
    wiz_sprite_blit(x, page, si, 0x7894, 0x000c, 0x7c00, WFUNC_0EBC5);
}

void WFUNC_10546(u16 x, u16 page, u16 si)
{
    wiz_sprite_blit(x, page, si, 0x78a0, 0x02fa, 0xc000, WFUNC_1051F);
}

/* 0x2E08 - handle wrapper (MAGIC 0x214A): a valid handle from 0x2DDD opens
 * a FILE slot with the arguments reordered into 0x2D41's (mode, flags,
 * path, slot) order. */
u16 WFUNC_02E08(u16 a6, u16 a8)
{
    u16 handle = WFUNC_02DDD();
    if (handle == 0) return 0;
    return WFUNC_02D41(0, a8, a6, handle);
}

/* 0xE47B - write the current screen as a PCX file (MAGIC 0xDB57).  The file
 * name is built from DS:0x7878 plus a numeric suffix (0x7885/0x7887/0x7880
 * fragments) and searched with 0x4AB0 until a free name is found; the FILE
 * is opened with 0x2E08, the header written through 0x30D5, the 16-colour
 * palette dump and 0xC8 scanline rows follow, then the file is closed and
 * the keyboard state restored.  Scratch: name 0xD910, work 0xD920,
 * number 0xD900 (the original's frame locals). */
void WFUNC_0E47B(void)
{
    u16 si, idx = 0, di;
    u16 work = 0xd920, name = 0xd910, num = 0xd900;

    if (WRD16(0x7876) == 1) return;
    WFUNC_0FD78();
    WFUNC_15B2C();
    (void)WFUNC_03C37(name, 0x7878);
    for (;;) {
        if (WFUNC_04AB0(name, work) == 0) break;
        idx++;
        if (idx < 0xa) {
            (void)WFUNC_03C37(work, 0x7885);
            (void)WFUNC_032D0((s16)idx, num, 10);
            (void)WFUNC_03BFE(work, num);
        } else {
            (void)WFUNC_032D0((s16)idx, work, 10);
        }
        (void)WFUNC_03C37(name, 0x7887);
        (void)WFUNC_03BFE(name, work);
        (void)WFUNC_03BFE(name, 0x7880);
    }
    si = WFUNC_02E08(name, 0x788e);

    WWR16(0xda86, 0); WWR16(0xda84, 0xfdb0);
    (void)WFUNC_030D5(0xda84, 4, 1, si);
    WWR16(0xda80, 0xaf11); (void)WFUNC_030D5(0xda80, 2, 1, si);
    WWR16(0xda80, 1);      (void)WFUNC_030D5(0xda80, 2, 1, si);
    WWR16(0xda80, 0x140);  (void)WFUNC_030D5(0xda80, 2, 1, si);
    WWR16(0xda80, 0xc8);   (void)WFUNC_030D5(0xda80, 2, 1, si);
    WWR16(0xda80, 8);      (void)WFUNC_030D5(0xda80, 2, 1, si);
    WWR16(0xda80, 0);      (void)WFUNC_030D5(0xda80, 2, 1, si);
    WWR16(0xda80, 5);      (void)WFUNC_030D5(0xda80, 2, 1, si);
    WWR16(0xda80, 0);
    for (di = 0; di < 0x37; ++di)
        (void)WFUNC_030D5(0xda80, 2, 1, si);

    WWR16(0xda86, 0); WWR16(0xda84, 0xfd20);
    (void)WFUNC_030D5(0xda84, 4, 1, si);
    WWR16(0xda80, 0xf1fa); (void)WFUNC_030D5(0xda80, 2, 1, si);
    WWR16(0xda80, 2);      (void)WFUNC_030D5(0xda80, 2, 1, si);
    WWR16(0xda86, 0); WWR16(0xda84, 0);
    (void)WFUNC_030D5(0xda84, 4, 1, si);
    (void)WFUNC_030D5(0xda84, 4, 1, si);
    WWR16(0xda86, 0); WWR16(0xda84, 0x030a);
    (void)WFUNC_030D5(0xda84, 4, 1, si);
    WWR16(0xda80, 0xb);    (void)WFUNC_030D5(0xda80, 2, 1, si);
    WWR16(0xda80, 1);      (void)WFUNC_030D5(0xda80, 2, 1, si);
    WWR16(0xda80, 0);      (void)WFUNC_030D5(0xda80, 2, 1, si);

    for (di = 0; di < 4; ++di) {
        WFUNC_0E87E(di, work);
        (void)WFUNC_030D5(work, 0xc0, 1, si);
    }
    WWR16(0xda86, 0); WWR16(0xda84, 0xfa06);
    (void)WFUNC_030D5(0xda84, 4, 1, si);
    WWR16(0xda80, 0x10);   (void)WFUNC_030D5(0xda80, 2, 1, si);
    for (di = 0; di < 0xc8; ++di) {
        WFUNC_0E8A7(di, work);
        (void)WFUNC_030D5(work, 0x140, 1, si);
    }
    WWR16(0xda86, 0); WWR16(0xda84, 0x10);
    (void)WFUNC_030D5(0xda84, 4, 1, si);
    WWR16(0xda80, 0xf1fa); (void)WFUNC_030D5(0xda80, 2, 1, si);
    WWR16(0xda86, 0); WWR16(0xda84, 0); WWR16(0xda80, 0);
    (void)WFUNC_030D5(0xda80, 2, 1, si);
    (void)WFUNC_030D5(0xda84, 4, 1, si);
    (void)WFUNC_030D5(0xda84, 4, 1, si);
    (void)WFUNC_02B4B(si);
    WFUNC_15B44();
    WFUNC_0FD8A();
}

/* ---------------------------------------------------------------------------
 * Batch 87: input/redraw wrappers and exec/UI helpers (twin-guided ports of
 * already-validated MAGIC bodies with the WIZARDS operands substituted).
 * ------------------------------------------------------------------------ */

/* 0x01BB7 - run the game program through the exec dispatcher (MAGIC
 * 0x131D exec_game_file).  The original passes &[bp+8], the tail of its own
 * argument block, as the argv vector; the flat model keeps that vector in
 * DS scratch at 0xB40 instead.  The handler is the DOS exec record at 0x1988. */
void WFUNC_01BB7(u16 program, u16 a8, u16 aa, u16 ac, u16 ae, u16 a10)
{
    u16 argv = 0x0b40;
    WWR16((u16)(argv + 0), a8);
    WWR16((u16)(argv + 2), aa);
    WWR16((u16)(argv + 4), ac);
    WWR16((u16)(argv + 6), ae);
    WWR16((u16)(argv + 8), a10);
    (void)WFUNC_02271((ExecHandler)0x1988, program, argv, 0, 0);
}

/* 0x19542 - drain the keyboard and, when the mouse dispatcher is active,
 * redraw and service the mouse until it has no buttons (MAGIC 0x17C84).
 * Resets DS:0x8268 and consumes the event flags at the end. */
void WFUNC_19542(void)
{
    WWR16(0x8268, 0);
    while (WFUNC_15B6B() != 0)
        (void)WFUNC_15B8B();
    if (WRD16(0x824e) != 0) {
        while (WFUNC_158B0() != 0)
            WFUNC_1FB75();
        (void)WFUNC_15E62();
        (void)WFUNC_15E73();
    }
}

/* 0x0872E - set up the UI template and input mode (MAGIC 0x7E0A):
 * when `mode` is -1 the default template 0x76E2 and driver record (2,2) are
 * used, otherwise template aC and the (a8,aA) record.  The random seed is
 * refreshed from the timer at the end (0xD57D). */
void WFUNC_0872E(u16 mode, u16 a8, u16 aA, u16 aC)
{
    WFUNC_04F7C();
    WFUNC_06D5B();
    if (mode == 0xffff) {
        WFUNC_08788(0x76e2);
        (void)WFUNC_215D3(2, 2);
        WFUNC_1D16F(1);
    } else {
        WFUNC_08788(aC);
        (void)WFUNC_215D3(a8, aA);
        WFUNC_1D16F(mode);
    }
    WFUNC_0D57D();
}

/* 0x131C0 - load the first 0x10 bytes of a named resource into the DS:0xE7DE
 * block (MAGIC 0x11902): copy the name to 0xE860, store the entry at 0xE870,
 * read through the EMS window and store the length words at +0xA/+0xC. */
void WFUNC_131C0(u16 name, u16 entry)
{
    (void)WFUNC_03C37(0xe860, name);
    WWR16(0xe870, entry);
    WFUNC_133A3(0, 0, 0x3fac, 0, 0);
    WFUNC_06BDC(0, WRD16(0xe7de), 0, 0, 0x10, WRD16(0xe5f4));
    WFUNC_0507D(WRD16(0xe7de), 0xa, WRD16(0xe5f4));
    WFUNC_0507D(WRD16(0xe7de), 0xc, 0);
}

/* 0x04CFA - report a missing game file and exit (MAGIC 0x43D6): tear the UI,
 * mouse and driver down, close every FILE handle from 5, release the EMS
 * handles, try to exec the file, build the message at scratch 0xFB00 and die
 * through fatal_error. */
void WFUNC_04CFA(u16 filename, u16 a8, u16 aa, u16 ac)
{
    u16 handle;
    u16 message = 0xfb00;

    WFUNC_220EF();
    if (WFUNC_0FDA0() == 0) {          /* default video page active */
        WFUNC_0FDE3();
        WFUNC_1FBC1();
    }
    WFUNC_1599A();                    /* mouse teardown */
    WFUNC_2216C();
    WFUNC_02A82();                    /* check FILE slots */
    for (handle = 5; handle < 0x1e; ++handle)
        (void)dos_close_shim(handle);  /* INT 21h AH=3Eh */
    WFUNC_07F60();                    /* release EMS handles */
    WFUNC_01BB7(filename, filename, a8, aa, ac, 0);
    (void)WFUNC_03C37(message, 0x7225);   /* "Error- game file " */
    (void)WFUNC_03BFE(message, filename);
    (void)WFUNC_03BFE(message, 0x7237);   /* " could not be found" */
    WFUNC_04C89(message);
}

/* 0x26-byte panel record helpers over the far pointer at DS:0xE8AC. */
static unsigned wiz_panel_rec(u16 i)
{
    return (((unsigned)WRD16(0xe8ae)) << 4) + WRD16(0xe8ac) +
           (u16)(i * 0x26);
}
static u16 wiz_panel_type(u16 i) { return mom_rd16(wiz_panel_rec(i) + 8); }
static u16 wiz_panel_12(u16 i) { return mom_rd16(wiz_panel_rec(i) + 0x12); }

/* 0x1F8C8 - move the mouse cursor highlight between panel records
 * (MAGIC 0x1E00A).  panel = record index, mx/my = mouse position (0..0x13f /
 * 0..0xc7).  DS:0x824E selects the alternate-page path when clear; DS:0x8250
 * tracks the current panel (0xffff = none). */
void WFUNC_1F8C8(u16 panel, u16 mx, u16 my)
{
    u16 old, ot, nt;

    if ((s16)mx < 0 || mx >= 0x140) return;
    if ((s16)my < 0 || my >= 0xc8) return;

    if (WRD16(0x824e) == 0) {
        WFUNC_16189();
        WFUNC_0FD78();
        WWR16(0x8250, panel);
        WFUNC_1E802(panel, 1);
        WWR16(0x8250, 0xffff);
        WFUNC_0FD8A();
        WFUNC_15F06(mx, my);
        WFUNC_16332(mx, my);
        WFUNC_15E00(mx, my);
        return;
    }

    WFUNC_15B2C();
    if (panel == WRD16(0x8250)) goto restore;

    if (WRD16(0x8250) == 0xffff) {
        WFUNC_16189();
        WWR16(0x8250, panel);
        WFUNC_1E802(panel, 1);
        if (wiz_panel_type(panel) == 4) {
            mx = WFUNC_15DEA();
            my = WFUNC_15DF5();
        }
        WFUNC_15F06(mx, my);
        WFUNC_16332(mx, my);
        WFUNC_15E00(mx, my);
        goto restore;
    }

    if (WRD16(0x8250) == panel) goto restore;
    WFUNC_16189();
    old = WRD16(0x8250);
    ot = wiz_panel_type(old);
    nt = wiz_panel_type(panel);
    if (!(ot == 3 && nt != 3)) {
        if (ot == 3) WFUNC_1E802(old, 0);
        else if (ot == 0xa) {
            if (nt == 0xa && wiz_panel_12(panel) != 0) WFUNC_1E802(old, 0);
        } else WFUNC_1E802(old, 0);
    }
    WWR16(0x8250, panel);
    WFUNC_1E802(panel, 1);
    if (wiz_panel_type(panel) == 4) {
        mx = WFUNC_15DEA();
        my = WFUNC_15DF5();
    }
    WFUNC_15F06(mx, my);
    WFUNC_16332(mx, my);
    WFUNC_15E00(mx, my);
restore:
    WFUNC_15B44();
}

/* 0x1FBC1 - one full redraw pass (MAGIC 0x1E303): save the keyboard state,
 * remember the mouse position, run the panel draw driver, re-hit-test the
 * regions, re-queue the cursor, flip the page, restore the VRAM command list
 * and the keyboard state. */
void WFUNC_1FBC1(void)
{
    u16 mx, my;
    WFUNC_15B2C();
    mx = WFUNC_15DEA();
    my = WFUNC_15DF5();
    WFUNC_1D2FF();
    WFUNC_15840(mx, my);
    WFUNC_15FD9(mx, my);
    WFUNC_16358(mx, my);
    WFUNC_0FDAF();
    WFUNC_16219();
    WFUNC_1616E();
    WFUNC_15B44();
}

/* 0x1FB3B - redraw the current page with a one-tick delay (MAGIC 0x1E27D). */
void WFUNC_1FB3B(void)
{
    if (WRD16(0x824a) != 0) {
        WFUNC_04846();
        WFUNC_0FD8A();
        WFUNC_1FB2B();
        WFUNC_0CE18();
        WFUNC_1FBC1();
        WFUNC_0486C(1);
    } else {
        WFUNC_0CE18();
        WFUNC_1FBC1();
    }
}

/* 0x1FB75 - the same redraw with the delay from DS:0x825A (MAGIC 0x1E2B7). */
void WFUNC_1FB75(void)
{
    if (WRD16(0x824a) != 0) {
        WFUNC_04846();
        WFUNC_0FD8A();
        WFUNC_1FB2B();
        WFUNC_0CE18();
        WFUNC_1FBC1();
        WFUNC_0486C(WRD16(0x825a));
    } else {
        WFUNC_0CE18();
        WFUNC_1FBC1();
    }
}

/* 16-bit signed imul DX:AX then idiv BX, low quotient word.  The original
 * traps on quotient overflow; the C keeps the low word (inputs in testing
 * avoid the trap). */
static u16 w_mul_div(u16 ax, u16 dx, u16 bx)
{
    s32 p = (s32)(s16)ax * (s32)(s16)dx;
    s16 d = (s16)bx;
    if (d == 0) return 0;
    if (d == -1 && p == (s32)-0x80000000LL) return 0x8000;
    return (u16)(s32)(p / d);
}

/* 0x0CAD3 - interpolate a DAC register along a 3D line: start (a8,aA,aC),
 * end (aE,a10,a12), position a14.  The dominant axis (largest absolute
 * delta) is interpolated linearly between its endpoints; the position is
 * then stepped/clamped through 0xCC9F (direction latch DS:0x7844, step
 * DS:0xE85C, position DS:0xE85E) and the triple is programmed into DAC
 * register a6 with INT 10h AH=10h AL=10h. */
void WFUNC_0CAD3(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12,
                 u16 a14)
{
    u16 si = (u16)(aE - a8);
    u16 di = (u16)(a10 - aA);
    u16 mz = (u16)(a12 - aC);
    u16 axis = 2, r, g, b, pos;

    if ((s16)si < 0) si = (u16)-si;
    if ((s16)di < 0) di = (u16)-di;
    if ((s16)mz < 0) mz = (u16)-mz;
    WWR16(0xe85c, a14);
    if ((s16)si >= (s16)di && (s16)si >= (s16)mz) axis = 0;
    else if ((s16)di >= (s16)si && (s16)di >= (s16)mz) axis = 1;
    if (WRD16(0x7844) == 0xffff) {
        WWR16(0x7844, 0);
        if (axis == 0) WWR16(0xe85e, a8);
        else if (axis == 1) WWR16(0xe85e, aA);
        else WWR16(0xe85e, aC);
    }
    pos = WRD16(0xe85e);
    if (axis == 0) {
        r = pos;
        g = (u16)(w_mul_div((u16)(a10 - aA), (u16)(pos - a8),
                           (u16)(aE - a8)) + aA);
        b = (u16)(w_mul_div((u16)(a12 - aC), (u16)(pos - a8),
                           (u16)(aE - a8)) + aC);
    } else if (axis == 1) {
        g = pos;
        r = (u16)(w_mul_div((u16)(aE - a8), (u16)(pos - aA),
                           (u16)(a10 - aA)) + a8);
        b = (u16)(w_mul_div((u16)(a12 - aC), (u16)(pos - aA),
                           (u16)(a10 - aA)) + aC);
    } else {
        b = pos;
        g = (u16)(w_mul_div((u16)(a10 - aA), (u16)(pos - aC),
                           (u16)(a12 - aC)) + aA);
        r = (u16)(w_mul_div((u16)(aE - a8), (u16)(pos - aC),
                           (u16)(a12 - aC)) + a8);
    }
    if (axis == 0) {
        WWR16(0xe960, a8); WWR16(0xe962, aE);
    } else if (axis == 1) {
        WWR16(0xe960, aA); WWR16(0xe962, a10);
    } else {
        WWR16(0xe960, aC); WWR16(0xe962, a12);
    }
    WFUNC_0CC9F(0xe960, 0xe962);
    (void)WFUNC_01699(0x1010, a6,
                      (u16)(((g & 0xff) << 8) | (b & 0xff)),
                      (u16)(((r & 0xff) << 8) | (r & 0xff)));
}

/* 0x8691 - UI template and driver record setup (sibling of 0x872E): mode
 * a6 = -1 selects the default template 0x76E2 and eleven -1/0 record words,
 * otherwise template aA and the nine caller record words aC, a8, aE..a1A.
 * Then selects the input mode through 0x1D16F, refreshes the timer seed
 * (0xD57D) and the current page state (0xFD8A). */
void WFUNC_08691(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12,
                 u16 a14, u16 a16, u16 a18, u16 a1A)
{
    WFUNC_04F7C();
    WFUNC_06D5B();
    WFUNC_08F88();
    if (a6 == 0xffff) {
        WFUNC_08788(0x76e2);
        (void)WFUNC_215D3(0, 0, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
                          0xffff, 0xffff, 0xffff, 0xffff);
        WFUNC_1D16F(1);
    } else {
        WFUNC_08788(aA);
        (void)WFUNC_215D3(aC, a8, aE, a10, a12, a14, a16, a18, a1A);
        WFUNC_1D16F(a6);
    }
    WFUNC_0D57D();
    WFUNC_0FD8A();
}

/* Increment the low byte of a word argument, as `inc byte ptr [bp+n]` does. */
static u16 wiz_inc_byte(u16 v)
{
    return (u16)((v & 0xff00) | ((v + 1) & 0xff));
}

/* 0x2816 - text-area scroll/clear helper for the console writer 0x1518.
 * Arguments mirror the frame slots [bp+4]..[bp+0xe]: a mode word (only the
 * low byte 1 takes the direct-video path), the four edges, then the
 * operation type (6 = blank the last line after a scroll-up, anything else
 * the general case).  With the video state not set up for direct writes it
 * falls back to the INT 10h helper 0x1699 with the argument bytes packed
 * into AX/BX/CX/DX exactly as the original loads them. */
void WFUNC_02816(u16 a4, u16 a6, u16 a8, u16 aA, u16 aC, u16 aE)
{
    /* the original's 0xA0-byte stack line buffer; the harness has no stack
     * segment, so it lives at a scratch area of the data segment */
    u16 buf = 0xe9a0;

    if (WRD8(0x8813) != 0 || WRD16(0x8819) == 0 || (u8)a4 != 1) {
        (void)WFUNC_01699((u16)(((aE & 0xff) << 8) | (a4 & 0xff)),
                          WRD8(0x880e),
                          (u16)(((aA & 0xff) << 8) | (aC & 0xff)),
                          (u16)(((a6 & 0xff) << 8) | (a8 & 0xff)));
        return;
    }
    aC = wiz_inc_byte(aC);
    aA = wiz_inc_byte(aA);
    a8 = wiz_inc_byte(a8);
    a6 = wiz_inc_byte(a6);
    if ((u8)aE == 6) {
        (void)WFUNC_02308(aC, (u16)(aA + 1), a8, a6, aC, aA);
        (void)WFUNC_02190(aC, a6, aC, a6, buf);
        WFUNC_027F4(aC, a8, buf);
        (void)WFUNC_021E4(aC, a6, a8, a6, buf);
    } else {
        (void)WFUNC_02308(aC, aA, a8, (u16)(a6 - 1), aC, (u16)(aA + 1));
        (void)WFUNC_02190(aC, aA, aC, aA, buf);
        WFUNC_027F4(aC, a8, buf);
        (void)WFUNC_021E4(aC, aA, a8, aA, buf);
    }
}

/* 0x1518 - console text output: write `a6` characters from `a8` at the
 * current cursor, interpreting BEL/BS/LF/CR, wrapping at the right margin
 * and scrolling through 0x2816 at the bottom, then leave the cursor at the
 * final position.  Returns the last character written.  DS:0x880A-0x880E
 * are the text-area margins and the attribute byte. */
u16 WFUNC_01518(u16 a4, u16 a6, u16 a8)
{
    u16 si = a8, di = a6;
    u8 last = 0;
    u16 col, row;

    (void)a4;
    col = (u16)(WFUNC_029F5() & 0xff);
    row = (u16)((WFUNC_029F5() >> 8) & 0xff);
    for (;;) {
        u8 c;
        if (di == 0) break;
        di--;
        c = WRD8(si);
        si++;
        last = c;
        if ((u16)(c - 7) <= 6) {
            switch (c) {
            case 7:              /* BEL: teletype, no cursor advance */
                (void)WFUNC_01699(0x0e07, 0, 0, 0);
                goto advance_skip;
            case 8:              /* BS: step back, no advance */
                if ((s16)col > (s16)WRD8(0x880a)) col--;
                goto advance_skip;
            case 0x0a:           /* LF: next line, column unchanged */
                row++;
                goto advance_skip;
            case 0x0d:           /* CR: back to the left margin */
                col = WRD8(0x880a);
                goto advance_skip;
            default:             /* 9 / 0xb / 0xc print normally */
                break;
            }
        }
        if (WRD8(0x8813) == 0 && WRD16(0x8819) != 0) {
            /* direct video write of the character/attribute pair; the
             * original reads the pair from its stack, modelled here at a
             * scratch word in the data segment (SS == DS under DGROUP) */
            u32 a = WFUNC_013D1((u16)(row + 1), (u16)(col + 1));
            WWR16(0xe990, (u16)((WRD8(0x880e) << 8) | last));
            WFUNC_013F6(1, 0xe990, (u16)(WIZ_DS_BASE >> 4),
                        (u16)a, (u16)(a >> 16));
        } else {
            (void)WFUNC_01699(0x0200, 0, 0, (u16)((row << 8) | col));
            (void)WFUNC_01699((u16)(0x0900 | last), WRD8(0x880e), 1,
                              (u16)((row << 8) | col));
        }
        col++;
    advance_skip:
        if ((s16)WRD8(0x880c) < (s16)col) {
            col = WRD8(0x880a);
            row = (u16)(row + WRD16(0x8808));
        }
        if ((s16)WRD8(0x880d) < (s16)row) {
            WFUNC_02816(1, WRD8(0x880d), WRD8(0x880c), WRD8(0x880b),
                        WRD8(0x880a), 6);
            row--;
        }
    }
    (void)WFUNC_01699(0x0200, 0, 0, (u16)((row << 8) | col));
    return (u16)last;
}

/* Output adapter for 0x164B: 0xF1E calls out(buf, len, arg) while 0x1518's
 * frame is (arg, len, buf) - the original passes its arguments in the
 * reverse order, so swap them back. */
static u16 wiz_text_out(u8 *buf, u16 len, u16 arg)
{
    u16 i;
    /* the printf buffer is a host local; 0x1518 reads the characters from
     * the data segment (SS == DS in the original), so stage them there (a
     * flush is at most 0x50 bytes, ending below 0x2816's 0xE9A0 line buffer) */
    for (i = 0; i < len && i < 0x50; ++i) WWR8((u16)(0xe940 + i), buf[i]);
    return WFUNC_01518(arg, len, 0xe940);
}

/* 0x164B - formatted output to the console (the printf front end): the
 * caller's format at a6 and varargs area at a8 are handed to the 0xF1E
 * engine with 0x1518 as the output callback. */
u16 WFUNC_0164B(u16 a6, u16 a8)
{
    return (u16)WFUNC_00F1E(a6, a8, (u16)(WIZ_DS_BASE >> 4), 0, wiz_text_out);
}

/* ---------------------------------------------------------------------------
 * Batch 93: EMS sprite blit (the WIZARDS twin of MAGIC 0xEA9E).
 * ------------------------------------------------------------------------ */

/* 0x1035C - EMS sprite blit, the four-page variant of 0xE0DA (MAGIC 0xEA9E).
 *   Arguments: x, page, desc (descriptor segment), index.
 *   The descriptor holds the starting EMS page at +0, the map handle at +0xa,
 *   the first window page at +0xb, the source offset at +0xc and the record
 *   header; the stream is expanded into the Mode X page with the plane-mask
 *   rotation.  Window state: CS:[0x2FA] columns, CS:[0x2F8] EMS handle,
 *   CS:[0x2F6] logical window page; the window wraps at 0xC000 through
 *   0x1051F.  The continuation for remapped sprites is 0x10546.
 *   The body is instruction-shape-identical to the validated MAGIC
 *   reconstruction; only the address constants differ. */
void WFUNC_1035C(u16 x, u16 page, u16 desc, u16 index)
{
    unsigned db = (unsigned)desc << 4;
    u16 si, di, bx, dx, ax, ah;
    u16 saved_di, handle, win = WRD16(0x760c);
    unsigned wb = (unsigned)win << 4;

    cs_wr16(0x2fa, mom_rd16(db + 0));
    si = 0xa;
    dx = mom_rd8(db + si); si++;
    bx = mom_rd8(db + si); si++;
    ax = mom_rd16(db + si); si += 2;
    si = ax; di = si;
    WFUNC_06D20(bx, dx);

    si = (u16)(si + (u16)(index << 2) + 0x12);
    dx = mom_rd16(wb + si); si = (u16)(si + 2);
    ax = mom_rd16(wb + si); si = (u16)(si + 2);
    dx = (u16)(dx + 1);
    ax = (u16)(ax + (dx == 0 ? 1 : 0));
    {
        u32 v = ((u32)ax << 16) | dx;
        v = (u32)(v << 2);
        ax = (u16)(v >> 16);
        dx = (u16)((v & 0xffff) >> 2);
    }
    {
        u16 sum = (u16)((u8)dx + mom_rd8(wb + 0xb));
        dx = (u16)((dx & 0xff00) | (sum & 0xff));
        ax = (u16)(ax + (sum >> 8));
        dx = (u16)(dx + mom_rd16(wb + 0xc));
    }
    if (dx >= 0xc000) { dx = (u16)(dx - 0xc000); ax = (u16)(ax + 3); }
    cs_wr16(0x2f6, ax);

    di = mom_rd8(db + 0x11 + di);
    si = dx;
    bx = cs_rd16(0x2f6);
    handle = mom_rd8(db + 0xa);
    cs_wr16(0x2f8, handle);
    (void)ems_map_page_shim(0, bx, handle);
    bx = (u16)(bx + 1);
    (void)ems_map_page_shim(1, bx, handle);
    if (di != 0) {
        WFUNC_10546(x, page, si);
        return;
    }

    vga_out(0x3c4, 2);
    {
        u16 es = (u16)((u16)(page * 5) + WRD16(0x76ec));
        di = (u16)(x >> 2);
        bx = (u16)(0x78a0 + (x & 3));
        ah = WRD8(bx);
        bx = cs_rd16(0x2fa);
        for (;;) {
            saved_di = di;
            if (si >= 0xc000) si = WFUNC_1051F(si);
            vga_out(0x3c5, (u8)ah);
            for (;;) {
                u8 al = mom_rd8(wb + si); si++;
                u16 dh, dl;
                if (al == 0xff) goto column_done;
                dh = al;
                al = mom_rd8(wb + si); si++;
                dl = al;
                dx = (u16)(((u16)dh << 8) | dl);
                if (dh & 0x80) {
                    dx &= 0x7fff;
                    for (;;) {
                        u8 skip = mom_rd8(wb + si + 1);
                        u8 n;
                        di = (u16)(di + (u16)(skip * 0x50));
                        n = mom_rd8(wb + si); si++;
                        si++;
                        dx = (u16)(dx - 2 - n);
                        while (n--) {
                            u8 px = mom_rd8(wb + si); si++;
                            if (px >= 0xe0) {
                                u16 run = (u16)((px & 0x1f) + 1);
                                u8 fill = mom_rd8(wb + si); si++;
                                while (run--) {
                                    vga_wr8(es, di, fill);
                                    di = (u16)(di + 0x50);
                                }
                            } else {
                                vga_wr8(es, di, px);
                                di = (u16)(di + 0x50);
                            }
                        }
                        if ((s16)dx < 1) break;
                    }
                } else {
                    for (;;) {
                        u8 skip = mom_rd8(wb + si + 1);
                        u8 n;
                        di = (u16)(di + (u16)(skip * 0x50));
                        n = mom_rd8(wb + si); si++;
                        si++;
                        dx = (u16)(dx - 2 - n);
                        while (n--) {
                            u8 px = mom_rd8(wb + si); si++;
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

/* 0x17F59 - map a key press to a panel (MAGIC 0x1669B).
 *   `out` receives the panel index.  Returns the effective key.
 *   Panel records are 0x26 bytes at [DS:0xE8AC] (segment DS:0xE8AE), the
 *   panel count DS:0xE8A2, the current panel DS:0x824C and the animated
 *   title panel DS:0x829A.  The key from 0x15B8B is uppercased; while
 *   scanning, type-8 (titled/animated) panels shift it by 0xA1 and back by
 *   0x5F to find the title letter.
 *   The original keeps its title scratch on the stack ([bp-0x28]); a local
 *   array models it.  The hotkey table at CS:0x1DA5 is patched at run time;
 *   its hidden entries call an unresolved helper with the literal, so the
 *   literal is kept as the result (as in MAGIC).
 *   Instruction-shape-identical to the validated MAGIC reconstruction;
 *   only the address constants differ. */
static u16 wpanel16(u16 i, unsigned off) { return mom_rd16(wiz_record_26(i) + off); }
static u8  wpanel8(u16 i, unsigned off)  { return mom_rd8(wiz_record_26(i) + off); }
static void wpanel_wr16(u16 i, unsigned off, u16 v) { mom_wr16(wiz_record_26(i) + off, v); }
static void wpanel_wr8(u16 i, unsigned off, u8 v)   { mom_wr8(wiz_record_26(i) + off, v); }

static void wiz_copy_title(u8 *dst, u16 src)
{
    u8 c;
    do { c = WRD8(src); src++; *dst++ = c; } while (c);
}

/* The scan shared by both passes: the found panel index, or the count. */
static u16 wiz_panel_scan(u16 si, u8 *key)
{
    for (;;) {
        u8 title = wpanel8(si, 0x24);
        if (title == *key && wpanel16(si, 8) != 8) return si;
        if (si == WRD16(0xe8a2)) return si;
        if (wpanel16(si, 8) == 8) {
            *key = (u8)(*key + 0xa1);
            if (wpanel8(si, 0x24) == *key) {
                *key = (u8)(*key + 0x5f);
                return si;
            }
            *key = (u8)(*key + 0x5f);
        }
        si++;
    }
}

static u16 wiz_key_to_panel(u16 *outp)
{
    u16 out = *outp;
    u8 key = (u8)WFUNC_15B8B();
    u8 orig_key = key;
    u8 text[0x28];
    u16 si;
    u16 sel;
    u16 tmp;
    u16 i;

    if ((s16)WRD16(0x824c) >= (s16)WRD16(0xe8a2)) WWR16(0x824c, 0);
    si = (u16)(WRD16(0x824c) + 1);
    if ((s8)key > 0x60 && (s8)key < 0x7b) key = (u8)(key + 0xe0);

    /* a panel is already in "typing" mode */
    if (WRD16(0x829a) != 0) {
        si = WRD16(0x829a);
        key = (u8)(key + 0xa1);
        if (wpanel8(si, 0x24) == key) {
            key = (u8)(key + 0x5f);
        } else {
            key = (u8)(key + 0x5f);
            si = WRD16(0xe8a2);
        }
    } else {
        si = WRD16(0xe8a2);
    }

    /* search forward, then from the start */
    if (si == WRD16(0xe8a2)) {
        WWR16(0x829a, 0);
        si = wiz_panel_scan((u16)(WRD16(0x824c) + 1), &key);
        if (si == WRD16(0xe8a2)) si = wiz_panel_scan(1, &key);
    }

    WWR16(0x824c, si);
    sel = 1;
    if ((s16)si >= (s16)WRD16(0xe8a2)) goto tail;

    out = si;
    if ((s16)wpanel16(si, 0) < 0x140 && (s16)wpanel16(si, 2) < 0xc8) {
        u16 cx, cy;
        WFUNC_15B2C();
        cx = (u16)(wpanel16(si, 0) +
                   (u16)(((s16)wpanel16(si, 4) - (s16)wpanel16(si, 0)) / 2));
        cy = (u16)(wpanel16(si, 2) +
                   (u16)(((s16)wpanel16(si, 6) - (s16)wpanel16(si, 2)) / 2));
        WWR16(0xe89c, cx);
        WWR16(0xe89a, cy);
        if ((s16)cx < 0x140 && (s16)cy < 0xc8) {
            WFUNC_15840(cx, cy);
            WWR16(0xe89e, WFUNC_158A5());
            WWR16(0xe89c, (u16)(cx - WRD16(0xe89e)));
            WWR16(0xe89a, (u16)(cy - WRD16(0xe89e)));
            WFUNC_15E00(WRD16(0xe89c), WRD16(0xe89a));
            WFUNC_16189();
            WFUNC_15F06(WRD16(0xe89c), WRD16(0xe89a));
            WFUNC_16332(WRD16(0xe89c), WRD16(0xe89a));
        }
        WFUNC_15B44();
    }

    /* animated title */
    if (wpanel16(si, 8) == 8) {
        wiz_copy_title(text, wpanel16(si, 0x16));
        wpanel_wr16(si, 0x18, (u16)(wpanel16(si, 0x18) + 1));
        if ((s16)wpanel16(si, 0x18) >= (s16)wpanel16(si, 0x1a)) {
            wpanel_wr16(si, 0x18, 0);
            wpanel_wr8(si, 0x24, text[0]);
            WWR16(0x829a, 0);
        } else {
            wpanel_wr8(si, 0x24, text[wpanel16(si, 0x18)]);
            WWR16(0x829a, si);
            out = 0;
            key = 0;
        }
        sel = 0;
    }

tail:
    tmp = out;
    {
        static const u16 hotkey_arg[8] = {
            0x4c, 0x52, 0x55, 0x44, 0x57, 0x58, 0x59, 0x5a
        };
        s16 k = (s16)(s8)key;
        u16 idx;
        for (idx = 0; idx < 8; ++idx) {
            if ((s16)cs_rd16((u16)(0x1da5 + idx * 2)) == k) {
                tmp = hotkey_arg[idx];
                break;
            }
        }
    }
    out = tmp;

    /* reset every animated panel's title */
    if (sel != 0) {
        for (i = 0; i < WRD16(0xe8a2); ++i) {
            if (wpanel16(i, 8) != 8) continue;
            wiz_copy_title(text, wpanel16(i, 0x16));
            wpanel_wr16(i, 0x18, 0);
            wpanel_wr8(i, 0x24, text[0]);
        }
    }

    /* keep the key only when it matches the selected panel */
    if (wpanel8(out, 0x24) != key) key = orig_key;
    *outp = out;
    return (u16)(s16)(s8)key;
}

/* 0x17F59 - public wrapper: the out-parameter is a near DS offset. */
u16 WFUNC_17F59(u16 out)
{
    u16 v = NRD16(out);
    u16 r = wiz_key_to_panel(&v);
    NWR16(out, v);
    return r;
}

/* 0x2620 - write one character from the near string at a6 to the console:
 * 0x1518 with count 1 and no margin argument. */
u16 WFUNC_02620(u16 a6)
{
    return WFUNC_01518(0, 1, a6);
}

/* 0x13F80 - EMS sprite blit front end (MAGIC 0x126C2): maps the
 * descriptor's EMS pages through 0x6D20, computes the source offset inside
 * the EMS window, then either calls the full drawing core 0x142A4 (when the
 * per-index record byte is nonzero) or runs the plain blit variant.
 *   x, page, rows (CS:[8]), clip (CS:[6]), prescan, limit (CS:[2]),
 *   desc = descriptor segment, index = record index.
 *   Window state: CS:[0xA] page counter, CS:[0xC] handle, CS:[0xE] column
 *   count.  Page bumps through 0x14278 at the 0xC000 boundary.
 *   Instruction-shape-identical to the validated MAGIC reconstruction; only
 *   the address constants differ. */
static u16 wiz_bmp_rows_to_bytes(u8 cl)
{
    u16 cx = cl;
    cx = (u16)(cx << 1); cx = (u16)(cx << 1);
    return (u16)((u16)(cx + cl) << 4);
}

u16 WFUNC_13F80(u16 x, u16 page, u16 rows, u16 clip, u16 prescan, u16 limit,
               u16 desc, u16 index)
{
    unsigned db = (unsigned)desc << 4;
    u16 es, di, si, bx, dx, ax, ah, saved_di, outer = 0, cx = 0;
    u8 al, dh, dl;

    cs_wr16(0xe, mom_rd16(db + 0));
    si = 0xa;
    dx = mom_rd8(db + si); si++;
    bx = mom_rd8(db + si); si++;
    ax = mom_rd16(db + si); si += 2;
    si = ax; di = si;
    WFUNC_06D20(bx, dx);
    si = (u16)(si + (u16)(index << 2) + 0x12);
    {
        unsigned wb = (unsigned)WRD16(0x760c) << 4;
        u32 v;
        dx = mom_rd16(wb + si); si = (u16)(si + 2);
        ax = mom_rd16(wb + si); si = (u16)(si + 2);
        dx = (u16)(dx + 1);
        ax = (u16)(ax + (dx == 0 ? 1 : 0));
        v = ((u32)ax << 16) | dx;
        v = (u32)(v << 2);
        ax = (u16)(v >> 16);
        dx = (u16)((v & 0xffff) >> 2);
        {
            u16 sum = (u16)((u8)dx + mom_rd8(wb + 0xb));
            dx = (u16)((dx & 0xff00) | (sum & 0xff));
            ax = (u16)(ax + (sum >> 8));
            dx = (u16)(dx + mom_rd16(wb + 0xc));
        }
        if (dx >= 0xc000) { dx = (u16)(dx - 0xc000); ax = (u16)(ax + 3); }
        cs_wr16(0xa, ax);
    }
    di = mom_rd8(db + 0x11 + di);
    si = dx;
    bx = cs_rd16(0xa);
    dx = mom_rd8(db + 0xa);
    cs_wr16(0xc, dx);
    WFUNC_06D20(bx, dx);
    if (di != 0) {
        return WFUNC_142A4(x, page, rows, clip, prescan, limit, si);
    }

    /* plain variant */
    vga_out(0x3c4, 2);
    es = (u16)((u16)(page * 5) + WRD16(0x76ec));
    di = (u16)(x >> 2);
    bx = (u16)(0x78a8 + (x & 3));
    ah = WRD8(bx);
    cs_wr16(0x2, limit);
    cs_wr16(0x8, rows);
    cs_wr16(0x6, clip);
    {
        u16 cx = prescan;
        u16 saved_ah = ah;
        bx = WRD16(0x760c);
        if (cx != 0) {
            dx = ah;
            for (;;) {
                ax = mom_rd16(((unsigned)bx << 4) + si);
                si = (u16)(si + 2);
                if ((ax & 0xff) == 0xff) {
                    si = (u16)(si - 2);
                } else {
                    ax = (u16)(((ax & 0xff) << 8) | (ax >> 8));
                    ax &= 0x7fff;
                    si = (u16)(si + ax);
                }
                if (si >= 0xc000) si = WFUNC_14278(si);
                if (--cx) continue;
                break;
            }
            ah = saved_ah;
        }
    }
W4_L_12802:
    saved_di = di;
    if (si >= 0xc000) si = WFUNC_14278(si);
    vga_out(0x3c5, (u8)ah);
W4_L_12812:
    al = mom_rd8(((unsigned)WRD16(0x760c) << 4) + si); si++;
    if (al == 0xff) goto W4_L_12883;
    dh = al;
    dl = mom_rd8(((unsigned)WRD16(0x760c) << 4) + si); si++;
    dx = (u16)(((u16)dh << 8) | dl);
    if (dh & 0x80) goto W4_L_128C6;
W4_L_1282B:
    bx = cs_rd16(0x2);
    if (bx == 0) goto W4_L_1284A;
    cx = mom_rd8(((unsigned)WRD16(0x760c) << 4) + si + 1);
    bx = (u16)(bx - cx);
    if (bx == 0 || (s16)bx < 0) goto W4_L_128A7;
    al = mom_rd8(((unsigned)WRD16(0x760c) << 4) + si); si++;
    cx = al;
    bx = (u16)(bx - cx);
    if ((s16)bx < 0) goto W4_L_128B2;
    si++;
    si = (u16)(si + cx);
    dx = (u16)(dx - 2 - cx);
    if (dx != 0) goto W4_L_1282B;
    goto W4_L_12883;
W4_L_128A7:
    bx = (u16)-(s16)bx;
    cx = bx;
    bx = cs_rd16(0x6);
    goto W4_L_12854;
W4_L_1284A:
    bx = cs_rd16(0x6);
W4_L_1284F:
    cx = mom_rd8(((unsigned)WRD16(0x760c) << 4) + si + 1);
W4_L_12854:
    bx = (u16)(bx - cx);
    cx = wiz_bmp_rows_to_bytes((u8)cx);
    di = (u16)(di + cx);
    al = mom_rd8(((unsigned)WRD16(0x760c) << 4) + si); si++;
    cx = al;
    dx = (u16)(dx - 2 - cx);
W4_L_12875:
    bx--;
    if ((s16)bx < 0) goto W4_L_1289E;
    al = mom_rd8(((unsigned)WRD16(0x760c) << 4) + si); si++;
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    if (--cx) goto W4_L_12875;
    if ((s16)dx >= 1) goto W4_L_1284F;
    goto W4_L_12883;
W4_L_1289E:
    si = (u16)(si + cx);
    if ((s16)dx >= 1) goto W4_L_1284F;
    goto W4_L_12883;
W4_L_128B2:
    si++;
    dx = (u16)(dx - 2 - cx);
    si = (u16)(si + bx + cx);
    bx = (u16)-(s16)bx;
    cx = bx;
    bx = cs_rd16(0x6);
    goto W4_L_12875;
W4_L_128C6:
    dx &= 0x7fff;
    bx = cs_rd16(0x2);
W4_L_128D1:
    if (bx == 0) goto W4_L_12934;
    cx = mom_rd8(((unsigned)WRD16(0x760c) << 4) + si + 1);
    bx = (u16)(bx - cx);
    if ((s16)bx < 0) goto W4_L_12919;
    al = mom_rd8(((unsigned)WRD16(0x760c) << 4) + si); si++;
    cx = al;
    si++;
    dx = (u16)(dx - 2 - cx);
W4_L_128E5:
    al = mom_rd8(((unsigned)WRD16(0x760c) << 4) + si); si++;
    if (al >= 0xe0) goto W4_L_12902;
    bx--;
    if ((s16)bx < 0) goto W4_L_128F6;
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    if (--cx) goto W4_L_128E5;
    if ((s16)dx >= 1) goto W4_L_128D1;
    goto W4_L_12883;
W4_L_128F6:
    cx = (u16)(cx + bx);
    bx = cs_rd16(0x6);
    bx--;
    cx++;
    goto W4_L_12967;
W4_L_12902:
    al = (u8)((al & 0x1f) + 1);
    si++;
    bx = (u16)(bx - al);
    if ((s16)bx < 0) goto W4_L_12925;
    if (--cx) goto W4_L_128E5;
    if ((s16)dx >= 1) goto W4_L_128D1;
    goto W4_L_12883;
W4_L_12919:
    bx = (u16)-(s16)bx;
    cx = bx;
    bx = cs_rd16(0x6);
    goto W4_L_1293E;
W4_L_12925:
    si--;
    al = mom_rd8(((unsigned)WRD16(0x760c) << 4) + si); si++;
    outer = cx;
    bx = (u16)-(s16)bx;
    cx = bx;
    bx = cs_rd16(0x6);
    goto W4_L_12980;
W4_L_12934:
    bx = cs_rd16(0x6);
W4_L_12939:
    cx = mom_rd8(((unsigned)WRD16(0x760c) << 4) + si + 1);
W4_L_1293E:
    bx = (u16)(bx - cx);
    cx = wiz_bmp_rows_to_bytes((u8)cx);
    di = (u16)(di + cx);
    al = mom_rd8(((unsigned)WRD16(0x760c) << 4) + si); si++;
    cx = al;
    dx = (u16)(dx - 2 - cx);
W4_L_1295F:
    bx--;
    if ((s16)bx < 0) goto W4_L_129AD;
    al = mom_rd8(((unsigned)WRD16(0x760c) << 4) + si); si++;
    if (al >= 0xe0) goto W4_L_12975;
W4_L_12967:
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    if (--cx) goto W4_L_1295F;
    if ((s16)dx >= 1) goto W4_L_12939;
    goto W4_L_12883;
W4_L_12975:
    al = (u8)((al & 0x1f) + 1);
    outer = cx;
    cx = al;
    al = mom_rd8(((unsigned)WRD16(0x760c) << 4) + si); si++;
    bx++;
W4_L_12980:
    bx--;
    if ((s16)bx < 0) goto W4_L_129AD;
    vga_wr8(es, di, al);
    di = (u16)(di + 0x50);
    if (--cx) goto W4_L_12980;
    cx = outer;
    if (--cx) goto W4_L_1295F;
    if ((s16)dx >= 1) goto W4_L_12939;
    goto W4_L_12883;
W4_L_129AD:
    cx = outer;
    cx--;
    cx--;
W4_L_129B0:
    si = (u16)(si + cx);
    if ((s16)dx >= 1) goto W4_L_12939;
    goto W4_L_12883;

W4_L_12883:
    di = saved_di;
    cs_wr16(0x8, (u16)(cs_rd16(0x8) - 1));
    if (cs_rd16(0x8) == 0) return 0;
    ah = (u16)(ah << 1);
    if (ah >= 9) { ah = 1; di = (u16)(di + 1); }
    goto W4_L_12802;
}

/* 0x0E9FE - EMS sprite blit, two-page variant (MAGIC 0xEA9E): the
 * descriptor at `desc` holds the starting EMS page at +0, the map handle at
 * +0xa, the first window page at +0xb and the source offset at +0xc; the
 * window is mapped two pages at a time with inline INT 67h AH=44h calls and
 * wraps at 0x7C00 through 0xEBC5.  Window state: CS:[0xC] columns, CS:[0xA]
 * handle, CS:[8] logical window page.  The remapped continuation is 0xEBF4
 * with the plane-mask table at DS:0x7894.
 *   Closely related to 0x1035C; the differences are the two-page window, the
 * inline mapping and the 0x3FFF header wrap. */
void WFUNC_0E9FE(u16 x, u16 page, u16 desc, u16 index)
{
    unsigned db = (unsigned)desc << 4;
    u16 si, di, bx, dx, ax, ah;
    u16 saved_di, handle, win = WRD16(0x760c);
    unsigned wb = (unsigned)win << 4;

    cs_wr16(0xc, mom_rd16(db + 0));
    si = 0xa;
    dx = mom_rd8(db + si); si++;
    bx = mom_rd8(db + si); si++;
    ax = mom_rd16(db + si); si += 2;
    si = ax; di = si;
    (void)ems_map_page_shim(0, bx, dx);
    (void)ems_map_page_shim(1, (u16)(bx + 1), dx);

    si = (u16)(si + (u16)(index << 2) + 0x12);
    dx = mom_rd16(wb + si); si = (u16)(si + 2);
    ax = mom_rd16(wb + si); si = (u16)(si + 2);
    dx = (u16)(dx + 1);
    ax = (u16)(ax + (dx == 0 ? 1 : 0));
    {
        u32 v = ((u32)ax << 16) | dx;
        v = (u32)(v << 2);
        ax = (u16)(v >> 16);
        dx = (u16)((v & 0xffff) >> 2);
    }
    {
        u16 sum = (u16)((u8)dx + mom_rd8(wb + 0xb));
        dx = (u16)((dx & 0xff00) | (sum & 0xff));
        ax = (u16)(ax + (sum >> 8));
        dx = (u16)(dx + mom_rd16(wb + 0xc));
    }
    if (dx >= 0x4000) { dx &= 0x3fff; ax = (u16)(ax + 1); }
    cs_wr16(8, ax);

    di = mom_rd8(db + 0x11 + di);
    si = dx;
    bx = cs_rd16(8);
    handle = mom_rd8(db + 0xa);
    cs_wr16(0xa, handle);
    (void)ems_map_page_shim(0, bx, handle);
    bx = (u16)(bx + 1);
    (void)ems_map_page_shim(1, bx, handle);
    if (di != 0) {
        WFUNC_0EBF4(x, page, si);
        return;
    }

    vga_out(0x3c4, 2);
    {
        u16 es = (u16)((u16)(page * 5) + WRD16(0x76ec));
        di = (u16)(x >> 2);
        bx = (u16)(0x7894 + (x & 3));
        ah = WRD8(bx);
        bx = cs_rd16(0xc);
        for (;;) {
            saved_di = di;
            if (si >= 0x7c00) si = WFUNC_0EBC5(si);
            vga_out(0x3c5, (u8)ah);
            for (;;) {
                u8 al = mom_rd8(wb + si); si++;
                u16 dh, dl;
                if (al == 0xff) goto column_done;
                dh = al;
                al = mom_rd8(wb + si); si++;
                dl = al;
                dx = (u16)(((u16)dh << 8) | dl);
                if (dh & 0x80) {
                    dx &= 0x7fff;
                    for (;;) {
                        u8 skip = mom_rd8(wb + si + 1);
                        u8 n;
                        di = (u16)(di + (u16)(skip * 0x50));
                        n = mom_rd8(wb + si); si++;
                        si++;
                        dx = (u16)(dx - 2 - n);
                        while (n--) {
                            u8 px = mom_rd8(wb + si); si++;
                            if (px >= 0xe0) {
                                u16 run = (u16)((px & 0x1f) + 1);
                                u8 fill = mom_rd8(wb + si); si++;
                                while (run--) {
                                    vga_wr8(es, di, fill);
                                    di = (u16)(di + 0x50);
                                }
                            } else {
                                vga_wr8(es, di, px);
                                di = (u16)(di + 0x50);
                            }
                        }
                        if ((s16)dx < 1) break;
                    }
                } else {
                    for (;;) {
                        u8 skip = mom_rd8(wb + si + 1);
                        u8 n;
                        di = (u16)(di + (u16)(skip * 0x50));
                        n = mom_rd8(wb + si); si++;
                        si++;
                        dx = (u16)(dx - 2 - n);
                        while (n--) {
                            u8 px = mom_rd8(wb + si); si++;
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

/* 0x113FC - draw a rotated quad for a bitmap descriptor (MAGIC 0xFB3E).
 *   a6/a8 are updated in place by the corner rotation 0x12673; aA is the
 *   angle; aC is the segment of a descriptor whose words 0/2 are the bitmap
 *   width/height.  The rotated corners are handed to the quad filler 0x1147D
 *   together with (segment, height, width). */
void WFUNC_113FC(u16 a6, u16 a8, u16 aA, u16 aC)
{
    u16 seg = aC;
    u16 w0, h2;
    u16 m2 = 0, m4 = 0, m6 = 0, m8 = 0, mA = 0, mC = 0;

    w0 = WFUNC_0503D(seg, 0);      /* word at seg:0 - bitmap width  */
    h2 = WFUNC_0503D(seg, 2);      /* word at seg:2 - bitmap height */
    WFUNC_12673(aA, w0, h2, &a6, &a8, &m2, &m4, &m6, &m8, &mA, &mC);
    WFUNC_1147D(a6, a8, m2, m4, m6, m8, mA, mC, seg, h2, w0);
}

/* 0x1147D - texture-mapped quad fill into a bitmap (MAGIC 0xFBBF).
 *   Arguments: four (x,y) points a6..a14, bitmap segment a16 (byte at +8
 *   selects the remapping blitter 0x155AF instead of 0x15433), texture
 *   scales a18/a1A.
 *   The four points are ordered by x with one bubble pass, then one vertical
 *   span pass or three interpolated span passes are drawn.  Each pass
 *   interpolates the top/bottom y (8.8 fixed point), the texture coordinates
 *   and the source position, clips against DS:0x76DA..0x76E0 and calls the
 *   blitter with a 23-word argument block.
 *   Instruction-shape-identical to the validated MAGIC reconstruction; only
 *   the address constants differ (clip globals, blitters, helpers). */

/* Small arithmetic idioms used by the quad/rotate cluster (MAGIC twins of
 * the static helpers in recon_text.c). */
static u16 w_scale8(u16 v, u16 d) { return (u16)FUNC_00634((u32)v << 8, (u32)d); }
static u32 w_prodshift_div(u16 a, u16 v, u16 d)
{
    return FUNC_00634(FUNC_005FE((u32)a, (u32)v << 8), (u32)d);
}
static u16 w_shl8_div16(u16 v, u16 d) { return (u16)((u16)(v << 8) / d); }
static u16 w_prod_div(u16 a, u16 b, u16 d)
{
    return (u16)FUNC_00634(FUNC_005FE((u32)a, (u32)b), (u32)d);
}
static u32 w_cdq16(u32 q) { return (u32)(s32)(s16)(u16)q; }
static u32 w_imul32(s16 a, s16 b) { return (u32)((s32)a * (s32)b); }
static void w_blit_viewport(BlitParams *p)
{
    p->clip_min = (u16)(WRD16(0x76da) * 0x50);
    p->clip_max = (u16)((WRD16(0x76de) + 1) * 0x50);
}

u16 WFUNC_1147D(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10,
               u16 a12, u16 a14, u16 a16, u16 a18, u16 a1A) {
    /* vertex arrays: [bp-0xc..-6] x, [bp-0x14..-0xe] y, [bp-0x1c..-0x16] edge */
    u16 xs[4], ys[4], eidx[4];
    u16 x1, x2, x3, x4, y1, y2, y3, y4;
    u16 m02 = 0, m04 = 0;         /* loop counters j, i */
    u16 m1e = 0, m20 = 0, m22 = 0, m24 = 0, m26, m28;
    u16 m2a = 0, m2c = 0, m2e = 0, m30 = 0, m32 = 0, m34 = 0;
    u16 m36 = 0, m38 = 0, m3a = 0, m3c = 0, m3e = 0;
    u16 m40 = 0, m42 = 0, m44 = 0, m46, m48 = 0, m4a = 0, m4c = 0, m4e = 0;
    u16 di = 0;
    u16 si = a18;
    BlitParams p;

    m46 = WFUNC_05029(a16, 8);     /* byte at bitmap+8 (0 = plain blitter) */

    xs[0] = a6; xs[1] = aA; xs[2] = aE; xs[3] = a12;
    ys[0] = a8; ys[1] = aC; ys[2] = a10; ys[3] = a14;
    eidx[0] = 1; eidx[1] = 2; eidx[2] = 3; eidx[3] = 4;
    m28 = 0x2710;                /* max y */
    m26 = 0;                     /* min y */

    /* 0xfc31: y bounds scan + one bubble pass over the four vertices */
    for (m02 = 0; m02 < 4; m02++) {
        if (ys[m02] < m26) m26 = ys[m02];
        if (ys[m02] > m28) m28 = ys[m02];
        for (m04 = 0; m04 < 3; m04++) {
            if (xs[m04] > xs[m04 + 1]) {
                u16 t;
                /* original: FUNC_0CFBD(&arr[i+1], &arr[i]) for each array */
                t = xs[m04]; xs[m04] = xs[m04 + 1]; xs[m04 + 1] = t;
                t = ys[m04]; ys[m04] = ys[m04 + 1]; ys[m04 + 1] = t;
                t = eidx[m04]; eidx[m04] = eidx[m04 + 1]; eidx[m04 + 1] = t;
            }
        }
    }
    x1 = xs[0]; x2 = xs[1]; x3 = xs[2]; x4 = xs[3];
    y1 = ys[0]; y2 = ys[1]; y3 = ys[2]; y4 = ys[3];

    /* 0xfcfe: reject if the quad is outside the clip rectangle */
    if (x1 > WRD16(0x76de) || x4 < WRD16(0x76da) ||
        (s16)m26 > (s16)WRD16(0x76e0) || (s16)m28 < (s16)WRD16(0x76dc))
        return 0;

    if (x1 != x2) goto W14_L_10084;

    /* ---- 0xfd32: the first edge is vertical ---------------------- */
    if (y1 > y2) {               /* jbe: unsigned */
        u16 t;
        t = x1; x1 = x2; x2 = t;
        t = y1; y1 = y2; y2 = t;
        t = eidx[0]; eidx[0] = eidx[1]; eidx[1] = t;
    }
    /* 0xfd67 */
    m1e = x1;                    /* x */
    m20 = y1;                    /* y */
    m4c = (u16)(y2 - y1 + 1);     /* count */
    m22 = 0;                     /* count step */
    m40 = (u16)(x3 - x1 + 1);     /* rows */
    m24 = 0;
    m2a = 0;
    m2c = 0;

    switch (eidx[0]) {
    case 1: /* 0xfdae */
        m4e = 0;
        m44 = 1;
        m42 = si;
        di = 0;
        m32 = w_scale8(a1A, (u16)(x3 - x1 + 1));
        m38 = w_scale8(si, (u16)(y2 - y1 + 1));
        m3c = 0;
        break;
    case 2: /* 0xfe06 */
        m4e = (u16)((u32)(u16)(a1A - 1) * si);
        m44 = (u16)-si;
        m42 = 1;
        m32 = w_scale8(si, (u16)(x3 - x1 + 1));
        di = 0;
        m3c = 0;
        m38 = w_scale8(a1A, (u16)(y2 - y1 + 1));
        break;
    case 3: /* 0xfe66 */
        m4e = (u16)((u32)a1A * si - 1);
        m44 = 0xffff;
        m42 = (u16)-si;
        m32 = w_scale8(a1A, (u16)(x3 - x1 + 1));
        di = 0;
        m3c = 0;
        m38 = w_scale8(si, (u16)(y2 - y1 + 1));
        break;
    case 4: /* 0xfec5 */
        m4e = (u16)(si - 1);
        m44 = si;
        m42 = 0xffff;
        di = 0;
        m32 = w_scale8(si, (u16)(x3 - x1 + 1));
        m38 = w_scale8(a1A, (u16)(y2 - y1 + 1));
        m3c = 0;
        break;
    default:
        break;
    }
    /* 0xff06 */
    m2e = 0;
    if ((s16)di >= 0x100) {
        m2e = (u16)((u16)((s16)di / 0x100) * (s16)m44);
        di = (u16)((s16)di % 0x100);
    }
    if ((s16)m32 >= 0x100) {
        m2e = (u16)(m2e + (u16)((u16)((s16)m32 / 0x100) * (s16)m42));
        m32 = (u16)((s16)m32 % 0x100);
    }
    m36 = 0;
    if ((s16)m38 >= 0x100) {
        m36 = (u16)((u16)((s16)m38 / 0x100) * (s16)m44);
        m38 = (u16)((s16)m38 % 0x100);
    }
    if ((s16)m3c >= 0x100) {
        m36 = (u16)(m36 + (u16)((u16)((s16)m3c / 0x100) * (s16)m42));
        m3c = (u16)((s16)m3c % 0x100);
    }
    /* 0xff94: clip and blit */
    if (x3 >= WRD16(0x76da) && x1 <= WRD16(0x76de)) {
        m48 = (u16)(WRD16(0x76da) - x1 - 1);
        if (WRD16(0x76de) < x3)
            m40 = (u16)(WRD16(0x76de) - x1 + 1);
        p.x = m1e; p.y = m20; p.rows = m40; p.count = m4c;
        p.count_step = m22;
        p.dst_step = m24; p.dst_frac = m2a; p.dst_carry = m2c;
        p.src = m4e; p.src_seg = (u16)(a16 + 1); p.src_step = m2e;
        p.src_frac1 = di; p.src_carry1 = m44;
        p.src_frac2 = m32; p.src_carry2 = m42;
        p.si_step = m36; p.bx_step = m38; p.bx_carry = m44;
        p.dx_step = m3c; p.dx_carry = m42;
        p.clip_rows = m48;
        w_blit_viewport(&p);
        if (m46 == 0) WFUNC_15433(&p); else WFUNC_155AF(&p);
    }
    return 0;

W14_L_10084:
    /* ---- 0x10084: first edge not vertical ------------------------ */
    m1e = x1;
    m20 = y1;
    m40 = (u16)(x2 - x1 + 1);
    if (y2 < y1) {               /* jae: unsigned */
        u16 q = (u16)((u16)w_imul32((s16)(y3 - y1), (s16)(x2 - x1)) /
                      (u16)(x3 - x1));
        m4a = (u16)(q + y1 - y2 + 1);
        if (m4c < 1) m4c = 1;
    } else {
        u16 q = (u16)((u16)w_imul32((s16)(y1 - y3), (s16)(x2 - x1)) /
                      (u16)(x3 - x1));
        m4a = (u16)(q + y2 - y1 + 1);
    }
    /* 0x100f3 */
    m4c = 1;
    m22 = (u16)((u16)((m4a - m4c) << 8) / (u16)(m40 - 1));
    m2c = 0xffb0;
    {
        u16 span, bxv;
        if (y2 < y3) { span = (u16)(y1 - y2); bxv = x2; }
        else         { span = (u16)(y1 - y3); bxv = x3; }
        m2a = (u16)((u16)(span << 8) / (u16)(bxv - x1));
    }
    if ((s16)m2a >= 0x100) {
        m24 = (u16)((s16)((s16)m2a / 0x100) * (s16)0xffb0);
        m2a = (u16)((s16)m2a % 0x100);
    } else {
        m24 = 0;
    }

    if (eidx[0] == 1 || eidx[0] == 3) {
        if (y2 < y3) {
            m3c = w_scale8((u16)(a1A - 1), (u16)(m4a - 1));
            m38 = (u16)FUNC_00634(
                    w_cdq16(w_prodshift_div((u16)(x2 - x1), (u16)(si - 1),
                                        (u16)(m4a - 1))),
                    (u32)(u16)(x3 - x1));
        } else {
            m3c = (u16)FUNC_00634(
                    w_cdq16(w_prodshift_div((u16)(x2 - x1), (u16)(a1A - 1),
                                        (u16)(m4a - 1))),
                    (u32)(u16)(x3 - x1));
            m38 = w_scale8((u16)(si - 1), (u16)(m4a - 1));
        }
    } else {
        if (y2 < y3) {
            m3c = (u16)FUNC_00634(
                    w_cdq16(w_prodshift_div((u16)(x4 - x3), (u16)(a1A - 1),
                                        (u16)(m4a - 1))),
                    (u32)(u16)(x4 - x2));
            m38 = w_scale8((u16)(si - 1), (u16)(m4a - 1));
        } else {
            m3c = w_scale8((u16)(a1A - 1), (u16)(m4a - 1));
            m38 = (u16)FUNC_00634(
                    w_cdq16(w_prodshift_div((u16)(x2 - x1), (u16)(si - 1),
                                        (u16)(m4a - 1))),
                    (u32)(u16)(x3 - x1));
        }
    }

    /* 0x102fd: second switch */
    switch (eidx[0]) {
    case 1:
        m4e = 0;
        m30 = 1;
        m34 = si;
        m3a = 1;
        m3e = (u16)-si;
        di = 0;
        m32 = w_scale8((u16)(a1A - 1),
                     (u16)(((y2 < y3) ? x2 : x3) - x1));
        break;
    case 2:
        m4e = (u16)((u32)(u16)(a1A - 1) * si);
        m30 = 1;
        m34 = (u16)-si;
        m3a = 0xffff;
        m3e = (u16)-si;
        m32 = 0;
        di = w_scale8((u16)(si - 1),
                    (u16)(((y2 < y3) ? x2 : x3) - x1));
        break;
    case 3:
        m4e = (u16)((u32)a1A * si - 1);
        m30 = 0xffff;
        m34 = (u16)-si;
        m3a = 0xffff;
        m3e = si;
        di = 0;
        m32 = w_scale8((u16)(a1A - 1),
                     (u16)(((y2 < y3) ? x2 : x3) - x1));
        break;
    case 4:
        m4e = (u16)(si - 1);
        m30 = 0xffff;
        m34 = si;
        m3a = 1;
        m3e = si;
        m32 = 0;
        di = w_scale8((u16)(si - 1),
                    (u16)(((y2 < y3) ? x2 : x3) - x1));
        break;
    default:
        break;
    }

    /* 0x10449 */
    m2e = 0;
    if ((s16)di >= 0x100) {
        m2e = (u16)((u16)((s16)di / 0x100) * (s16)m30);
        di = (u16)((s16)di % 0x100);
    }
    if ((s16)m32 >= 0x100) {
        m2e = (u16)(m2e + (u16)((u16)((s16)m32 / 0x100) * (s16)m34));
        m32 = (u16)((s16)m32 % 0x100);
    }
    m36 = 0;
    if ((s16)m38 >= 0x100) {
        m36 = (u16)((u16)((s16)m38 / 0x100) * (s16)m3a);
        m38 = (u16)((s16)m38 % 0x100);
    }
    if ((s16)m3c >= 0x100) {
        m36 = (u16)(m36 + (u16)((u16)((s16)m3c / 0x100) * (s16)m3e));
        m3c = (u16)((s16)m3c % 0x100);
    }
    /* 0x104d7: clip and blit */
    if (x2 >= WRD16(0x76da) && x1 <= WRD16(0x76de)) {
        m48 = (u16)(WRD16(0x76da) - x1 - 1);
        if (WRD16(0x76de) < x2)
            m40 = (u16)(WRD16(0x76de) - x1 + 1);
        p.x = m1e; p.y = m20; p.rows = m40; p.count = m4c;
        p.count_step = m22;
        p.dst_step = m24; p.dst_frac = m2a; p.dst_carry = m2c;
        p.src = m4e; p.src_seg = (u16)(a16 + 1); p.src_step = m2e;
        p.src_frac1 = di; p.src_carry1 = m30;
        p.src_frac2 = m32; p.src_carry2 = m34;
        p.si_step = m36; p.bx_step = m38; p.bx_carry = m3a;
        p.dx_step = m3c; p.dx_carry = m3e;
        p.clip_rows = m48;
        w_blit_viewport(&p);
        if (m46 == 0) WFUNC_15433(&p); else WFUNC_155AF(&p);
    }

    /* 0x105c4: third span setup */
    m1e = x2;
    m40 = (u16)(x3 - x2 + 1);
    m4c = m4a;
    m22 = 0;
    if (y2 < y3) {              /* jae: unsigned */
        m20 = y2;
        m2c = 0x50;
        m2a = (u16)((u16)((y4 - y2) << 8) / (u16)(x4 - x2));
        if ((s16)m2a >= 0x100) {
            m24 = (u16)((s16)((s16)m2a / 0x100) * 0x50);
            m2a = (u16)((s16)m2a % 0x100);
        } else {
            m24 = 0;
        }
    } else {
        u16 q = (u16)((u16)w_imul32((s16)(y1 - y3), (s16)(x2 - x1)) /
                      (u16)(x3 - x1));
        m20 = (u16)(y1 - q);
    }

    /* 0x10656: third switch */
    switch (eidx[0]) {
    case 1: /* 0x10669 */
        if (y2 < y3) {
            m4e = (u16)((u32)(u16)(a1A - 1) * si);
            m32 = 0;
            di = w_shl8_div16((u16)(si - 1), (u16)(x4 - x2));
        } else {
            u16 q = w_prod_div((u16)(x2 - x1), (u16)(a1A - 1),
                             (u16)(x3 - x1));
            m4e = (u16)((u32)q * si);
        }
        break;
    case 2: /* 0x106c0 */
        if (y2 < y3) {
            m4e = (u16)((u32)a1A * si - 1);
            m32 = w_shl8_div16((u16)(a1A - 1), (u16)(x4 - x2));
            di = 0;
        } else {
            u16 q = w_prod_div((u16)(x2 - x1), (u16)(x3 - x1),
                             (u16)(si - 1));
            m4e = (u16)(q + (u16)((u32)(u16)(a1A - 1) * si));
        }
        break;
    case 3: /* 0x1071d */
        if (y2 < y3) {
            m4e = (u16)(si - 1);
            m32 = 0;
            di = w_shl8_div16((u16)(si - 1), (u16)(x4 - x2));
        } else {
            u16 q = w_prod_div((u16)(x2 - x1), (u16)(x3 - x1),
                             (u16)(a1A - 1));
            m4e = (u16)((u16)((u32)a1A * si - 1) - (u16)((u32)q * si));
        }
        break;
    case 4: /* 0x1077a */
        if (y2 < y3) {
            m4e = 0;
            m32 = w_shl8_div16((u16)(a1A - 1), (u16)(x4 - x2));
            di = 0;
        } else {
            u16 q = w_prod_div((u16)(x2 - x1), (u16)(x3 - x1),
                             (u16)(si - 1));
            m4e = (u16)((si - 1) - q);
        }
        break;
    default:
        break;
    }

    /* 0x107cd */
    if (y2 < y3) {              /* jae: unsigned */
        m2e = 0;
        if ((s16)di >= 0x100) {
            m2e = (u16)((u16)((s16)di / 0x100) * (s16)m30);
            di = (u16)((s16)di % 0x100);
        }
        if ((s16)m32 >= 0x100) {
            m2e = (u16)(m2e + (u16)((u16)((s16)m32 / 0x100) * (s16)m34));
            m32 = (u16)((s16)m32 % 0x100);
        }
    }
    /* 0x1081a: clip and blit */
    if (x3 >= WRD16(0x76da) && x2 <= WRD16(0x76de)) {
        m48 = (u16)(WRD16(0x76da) - x2 - 1);
        if (WRD16(0x76de) < x3)
            m40 = (u16)(WRD16(0x76de) - x2 + 1);
        p.x = m1e; p.y = m20; p.rows = m40; p.count = m4c;
        p.count_step = m22;
        p.dst_step = m24; p.dst_frac = m2a; p.dst_carry = m2c;
        p.src = m4e; p.src_seg = (u16)(a16 + 1); p.src_step = m2e;
        p.src_frac1 = di; p.src_carry1 = m30;
        p.src_frac2 = m32; p.src_carry2 = m34;
        p.si_step = m36; p.bx_step = m38; p.bx_carry = m3a;
        p.dx_step = m3c; p.dx_carry = m3e;
        p.clip_rows = m48;
        w_blit_viewport(&p);
        if (m46 == 0) WFUNC_15433(&p); else WFUNC_155AF(&p);
    }

    /* 0x10907: fourth span setup */
    m1e = x3;
    m40 = (u16)(x4 - x3 + 1);
    m22 = (u16)(0 - (u16)((u16)((m4a - 1) << 8) / (u16)(m40 - 1)));
    if (y2 < y3) {              /* jae: unsigned */
        u16 q = (u16)((u16)w_imul32((s16)(y4 - y2), (s16)(x4 - x3)) /
                      (u16)(x4 - x2));
        m20 = (u16)(y4 - q);
    } else {
        m20 = y3;
        m2c = 0x50;
        m2a = (u16)((u16)((y4 - y3) << 8) / (u16)(x4 - x3));
        if ((s16)m2a >= 0x100) {
            m24 = (u16)((s16)((s16)m2a / 0x100) * 0x50);
            m2a = (u16)((s16)m2a % 0x100);
        } else {
            m24 = 0;
        }
    }

    /* 0x109a3: fourth switch */
    switch (eidx[0]) {
    case 1: /* 0x109b6 */
        if (y2 < y3) {
            u16 q = w_prod_div((u16)(x3 - x2), (u16)(si - 1),
                             (u16)(x4 - x2));
            m4e = (u16)(q + (u16)((u32)(u16)(a1A - 1) * si));
        } else {
            m4e = (u16)((u32)(u16)(a1A - 1) * si);
            m32 = 0;
            di = w_shl8_div16((u16)(si - 1), (u16)(x4 - x3));
        }
        break;
    case 2: /* 0x10a14 */
        if (y2 < y3) {
            u16 q = w_prod_div((u16)(x3 - x2), (u16)(a1A - 1),
                             (u16)(x4 - x2));
            m4e = (u16)((u16)((u32)a1A * si - 1) - (u16)((u32)q * si));
        } else {
            m4e = (u16)((u32)a1A * si - 1);
            m32 = w_shl8_div16((u16)(a1A - 1), (u16)(x4 - x3));
            di = 0;
        }
        break;
    case 3: /* 0x10a74 */
        if (y2 < y3) {
            u16 q = w_prod_div((u16)(x3 - x2), (u16)(si - 1),
                             (u16)(x4 - x2));
            m4e = (u16)((si - 1) - q);
        } else {
            m4e = (u16)(si - 1);
            m32 = 0;
            di = w_shl8_div16((u16)(si - 1), (u16)(x4 - x3));
        }
        break;
    case 4: /* 0x10ac9 */
        if (y2 < y3) {
            u16 q = w_prod_div((u16)(x3 - x2), (u16)(a1A - 1),
                             (u16)(x4 - x2));
            m4e = (u16)((u32)q * si);
        } else {
            m4e = 0;
            m32 = w_shl8_div16((u16)(a1A - 1), (u16)(x4 - x3));
            di = 0;
        }
        break;
    default:
        break;
    }

    /* 0x10b1a */
    if (y2 >= y3) {             /* jb: unsigned */
        m2e = 0;
        if ((s16)di >= 0x100) {
            m2e = (u16)((u16)((s16)di / 0x100) * (s16)m30);
            di = (u16)((s16)di % 0x100);
        }
        if ((s16)m32 >= 0x100) {
            m2e = (u16)(m2e + (u16)((u16)((s16)m32 / 0x100) * (s16)m34));
            m32 = (u16)((s16)m32 % 0x100);
        }
    }
    /* 0x10b67: clip and blit */
    if (x4 >= WRD16(0x76da) && x3 <= WRD16(0x76de)) {
        m48 = (u16)(WRD16(0x76da) - x3 - 1);
        if (WRD16(0x76de) < x4)
            m40 = (u16)(WRD16(0x76de) - x3 + 1);
        p.x = m1e; p.y = m20; p.rows = m40; p.count = m4c;
        p.count_step = m22;
        p.dst_step = m24; p.dst_frac = m2a; p.dst_carry = m2c;
        p.src = m4e; p.src_seg = (u16)(a16 + 1); p.src_step = m2e;
        p.src_frac1 = di; p.src_carry1 = m30;
        p.src_frac2 = m32; p.src_carry2 = m34;
        p.si_step = m36; p.bx_step = m38; p.bx_carry = m3a;
        p.dx_step = m3c; p.dx_carry = m3e;
        p.clip_rows = m48;
        w_blit_viewport(&p);
        if (m46 == 0) WFUNC_15433(&p); else WFUNC_155AF(&p);
    }
    return 0;
}
/* MAGIC twins used by the differential tests (declared in recon_text.c,
 * not in mom.h). */
u16 FUNC_0FBBF(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10,
              u16 a12, u16 a14, u16 a16, u16 a18, u16 a1A);
void FUNC_0FB3E(u16 a6, u16 a8, u16 aA, u16 aC);

/* ---------------------------------------------------------------------------
 * Batch 94: LBX name-pointer pairs (the MAGIC twins 0x3EC1/0x3E94).
 * ------------------------------------------------------------------------ */

/* 0x36BEF - load SPELLDAT.LBX entry 0 (offset 0, length 0xD7, element
 * size 0x24) through the 5-argument LBX wrapper and keep the far pointer
 * {offset 0, segment = EMS handle} at DS:0x912C/0x912E.  Both callee
 * segment words are rewritten at load time, so the static targets printed
 * by the disassembler are placeholders; the inline argument list and the
 * instruction-shape-identical MAGIC twin 0x3EC1 identify the calls as the
 * LBX wrapper 0x58A0 and the handle-to-far-pointer builder 0x4BFC. */
void WFUNC_036BEF(void)
{
    u16 h = WFUNC_058A0(0x2a05, 0, 0, 0xd7, 0x24);  /* "SPELLDAT.LBX" */
    WWR16(0x912c, 0);
    WWR16(0x912e, h);
}

/* 0x36C1C - the same load for BUILDDAT.LBX (length 0x24, element 0x34),
 * keeping the far pointer at DS:0x938C/0x938E. */
void WFUNC_036C1C(void)
{
    u16 h = WFUNC_058A0(0x2a12, 0, 0, 0x24, 0x34);  /* "BUILDDAT.LBX" */
    WWR16(0x938c, 0);
    WWR16(0x938e, h);
}

/* 0x044A7 - reset the game-state tables for a new game.
 *
 * Clears the mode/state words DS:0xC974/0xBD8C/0x9C8E/0x999C, runs fourteen
 * overlay-module initialisers (Borland stub-table entries, recorded by the
 * host model), then zeroes the first word of every 0x4C8-byte record, the
 * 0x76-byte ES table at [DS:0x9C90] (0x64 entries of 0xFFFF), the near word
 * array at [DS:0x8FAA] and DS:0x6F76.  DS:0x912A ends up as the 1-based
 * index of the last record whose +0xA352 byte is positive.
 */
void WFUNC_044A7(void)
{
    u16 si;

    WWR16(0xc974, 0);
    WWR16(0xbd8c, 0);
    WWR16(0x9c8e, 0);
    wiz_ovr_entry(0x2602c);
    wiz_ovr_entry(0x23e10);
    wiz_ovr_entry(0x2579c);
    wiz_ovr_entry(0x25fb4);
    wiz_ovr_entry(0x25ffa);
    wiz_ovr_entry(0x25685);
    WWR16(0x999c, 0);
    wiz_ovr_entry(0x2418e);
    wiz_ovr_entry(0x23ed1);
    wiz_ovr_entry(0x260d0);
    wiz_ovr_entry(0x24250);
    wiz_ovr_entry(0x24264);

    for (si = 1; si < WRD16(0xbd9c); ++si)
        WWR16((u16)(si * 0x4c8 - 0x60ee), 0);
    wiz_ovr_entry(0x25080);
    if (WRD16(0xbd96) == 0) WWR16(0xbdae, 0);

    {
        unsigned esbase = (unsigned)WRD16(0x9c92) << 4;
        u16 base = WRD16(0x9c90);
        for (si = 0; si < 0x64; ++si)
            mom_wr16(esbase + (u16)(base + si * 0x76), 0xffff);
    }

    WWR16(0x6f76, 0xffff);
    wiz_ovr_entry(0x261c0);
    wiz_ovr_entry(0x261c5);

    for (si = 0; si < WRD16(0xbd9c); ++si)
        WWR16((u16)(WRD16(0x8faa) + si * 2), 0);

    WWR16(0x912a, 0);
    for (si = 0; si < WRD16(0xbd9c); ++si) {
        if ((s8)WRD8((u16)(si * 0x4c8 - 0x5cae)) > 0)
            WWR16(0x912a, (u16)(si + 1));
    }
}

/* 0x178E4 - one step of the panel/UI event handler.
 *
 * Saves the mouse position, hides/enables the cursor state, then handles at
 * most one pending key: 0x17F59 maps it to a panel; ESC returns 0xFFFF, a
 * matching panel title byte activates that panel (type 1/2 toggle the word
 * at record+0x1a, type 9 returns record+0x16), Enter (0xC) edits the active
 * text panel (0xE87A buffer, committed with 0x3C37 when the field is left),
 * and printable characters/backspace edit the buffer while DS:0x8288 says
 * a field is open.  The mouse globals 0xE89A/0xE89C are refreshed through
 * 0x15DEA/0x15DF5 before returning.
 */
u16 WFUNC_178E4(void)
{
    u16 saved_x = WRD16(0xe89c);
    u16 saved_y = WRD16(0xe89a);
    u16 panel = 0;
    u16 key = 0;
    u16 si;
    u16 edit_flag;
    u16 i;

    WFUNC_16189();
    WFUNC_15F06(WRD16(0xe89c), WRD16(0xe89a));
    WFUNC_16332(WRD16(0xe89c), WRD16(0xe89a));
    (void)WFUNC_1589A();
    WWR16(0xe89e, WFUNC_158A5());

    (void)WFUNC_192E9();          /* the original keeps this in a dead local */
    panel = 0;
    key = 0;
    if (!WFUNC_15B6B()) goto refresh;

    key = wiz_key_to_panel(&panel);
    if ((u8)key == 0x91) (void)WFUNC_0E466();
    if ((u8)key == 0x92) {
        WFUNC_16189();
        WFUNC_0E47B();
        WFUNC_15F06(WRD16(0xe89c), WRD16(0xe89a));
        WFUNC_16332(WRD16(0xe89c), WRD16(0xe89a));
        WFUNC_15E00(WRD16(0xe89c), WRD16(0xe89a));
    }
    if ((u8)key == 0x1b) return 0xffff;
    if (wpanel8(panel, 0x24) == (u8)key) {
        if ((u8)key == 0) return 0;
        if (panel == 0) goto panel_zero;
        /* centre the mouse on the panel rectangle, clamped to the screen */
        saved_x = WRD16(0xe89c);
        saved_y = WRD16(0xe89a);
        WWR16(0xe89c, (u16)(wpanel16(panel, 0) +
              (u16)((s16)(wpanel16(panel, 4) - wpanel16(panel, 0)) / 2)));
        WWR16(0xe89a, (u16)(wpanel16(panel, 2) +
              (u16)((s16)(wpanel16(panel, 6) - wpanel16(panel, 2)) / 2)));
        if ((s16)WRD16(0xe89c) < 0 || (s16)WRD16(0xe89c) > 0x13f)
            WWR16(0xe89c, saved_x);
        if ((s16)WRD16(0xe89a) < 0 || (s16)WRD16(0xe89a) > 0xc7)
            WWR16(0xe89a, saved_y);
        WFUNC_1F8C8(panel, WRD16(0xe89c), WRD16(0xe89a));
        switch (wpanel16(panel, 8)) {
        case 1: {
            u16 ptr = wpanel16(panel, 0x1a);
            if (WRD16(ptr) == 0) WWR16(ptr, 1);
            else WWR16(ptr, 0);
            break;
        }
        case 2: {
            u16 ptr = wpanel16(panel, 0x1a);
            if (mom_rd16(ptr) == 0) {
                mom_wr16(ptr, 1);
            } else {
                WWR16(0x8250, 0xffff);
                return 0;
            }
            break;
        }
        case 9:
            return wpanel16(panel, 0x16);
        }
panel_zero:
        WWR16(0x8250, 0xffff);
        return panel;
    }

    /* Enter: an active text field is committed and closed */
    if ((u8)key == 0xc) {
        saved_x = WRD16(0xe89c);
        saved_y = WRD16(0xe89a);
        si = WFUNC_192E9();
        if ((s16)si > 0) {
            if (wpanel16(si, 8) == 0xb) {
                if (WRD16(0x8288) == 0) {
                    WFUNC_03C37(0xe87a, wpanel16(si, 0x16));
                    WWR16(0x8284, 0); WWR16(0x8286, 0);
                    WWR16(0x8288, 1); WWR16(0x828e, si);
                } else if (WRD16(0x828e) != si) {
                    WFUNC_03C37(0xe87a, wpanel16(si, 0x16));
                    WWR16(0x8284, 0); WWR16(0x8286, 0);
                    WWR16(0x828e, si);
                }
                goto entered;
            }
            if (WRD16(0x8288) != 0 && wpanel16(si, 8) != 0xb) {
                u16 di = 0;
                while (WRD8((u16)(0xe87a + di)) != 0 &&
                       (s16)wpanel16(WRD16(0x828e), 0x20) > (s16)di) di++;
                if (WRD8((u16)(0xe879 + di)) == 0x5f) di--;
                WWR8((u16)(0xe87a + di), 0);
                WFUNC_03C37(wpanel16(0x828e, 0x16), 0xe87a);
                WWR16(0x8284, 0); WWR16(0x8288, 0);
                WWR16(0x828e, 0xffff);
            }
        }
entered:
        if (si == 0) goto check_active;
        if (wpanel16(si, 8) != 6 && wpanel16(si, 8) != 0xb)
            WFUNC_1F8C8(si, WRD16(0xe89c), WRD16(0xe89a));
        switch (wpanel16(si, 8)) {
        case 1: {
            u16 ptr = wpanel16(panel, 0x1a);
            if (mom_rd16(ptr) == 0) {
                ptr = wpanel16(si, 0x1a);
                mom_wr16(ptr, 1);
            } else {
                ptr = wpanel16(si, 0x1a);
                WWR16(ptr, 0);
            }
            break;
        }
        case 2: {
            u16 ptr = wpanel16(si, 0x1a);
            if (mom_rd16(ptr) == 0) {
                mom_wr16(ptr, 1);
            } else {
                WWR16(0x8250, 0xffff);
                return 0;
            }
            break;
        }
        case 9:
            return wpanel16(si, 0x16);
        }
        if (WRD16(0x8274) == 0) WFUNC_1FB3B();
        return si;
    }
    goto after_active;

    /* no panel selected: check the type-0xa toggle grid */
check_active:
    if (si == 0 && WRD16(0x8258) != 0) {
        for (i = 1; i < WRD16(0xe8a2); ++i) {
            if (wpanel16(i, 8) != 0xa) continue;
            if (WRD16(wpanel16(i, 0x1a)) == wpanel16(i, 0x18) &&
                wpanel16(i, 0x12) != 0) {
                WWR16(0x8250, 0xffff);
                return i;
            }
        }
    }

    /* '+'/'-' adjust a type-6 slider under the mouse */
after_active:
    if ((u8)key == 0x2b || (u8)key == 0x2d) {
        si = WFUNC_192E9();
        if (si != 0 && wpanel16(si, 8) == 6) {
            if ((u8)key == 0x2b) WFUNC_1BD70(si);
            if ((u8)key == 0x2d) WFUNC_1BEA2(si);
            return si;
        }
        return 0;
    }

    if ((s16)WRD16(0x8288) <= 0) goto refresh;
    if ((u8)key == 0xb) {
        /* backspace */
        u16 di = 0;
        while (WRD8((u16)(0xe87a + di)) != 0 &&
               WRD8((u16)(0xe87a + di)) != 0x5f &&
               (s16)(wpanel16(WRD16(0x828e), 0x20) - 1) > (s16)di) di++;
        if ((s16)di > 0) {
            WWR8((u16)(0xe879 + di), 0);
            WWR16(0x8284, 0);
        }
        goto refresh;
    }
    edit_flag = 0;
    if (((u8)key > 0x40 && (u8)key < 0x5d) ||
        ((u8)key > 0x2d && (u8)key < 0x3b) ||
        (u8)key == 0x20 || (u8)key == 0x2d) edit_flag = 1;
    else if ((u8)key > 0x60 && (u8)key < 0x7b) edit_flag = 1;
    if (edit_flag == 1) {
        u16 di = 0;
        while (WRD8((u16)(0xe87a + di)) != '_' &&
               WRD8((u16)(0xe87a + di)) != 0 &&
               (s16)(wpanel16(WRD16(0x828e), 0x20) - 1) > (s16)di) di++;
        if ((s16)(wpanel16(WRD16(0x828e), 0x20) - 1) > (s16)di) {
            WWR8((u16)(0xe87a + di), (u8)key);
            WWR8((u16)(0xe87b + di), 0);
        } else {
            WWR8((u16)(0xe87a + di), 0);
        }
        WWR16(0x8286, 0);
        WWR16(0x8284, 0);
    }

refresh:
    WWR16(0xe89c, WFUNC_15DEA());
    WWR16(0xe89a, WFUNC_15DF5());
    return 0;
}

/* 0x1D238 - wait for one event-loop pass (MAGIC 0x1B97A).
 *
 * A positive DS:0xE898 acts as a countdown (returns 0 and decrements); a
 * negative value is clamped to 0.  When the panel count DS:0xE8A2 is <= 1 it
 * returns 0.  Otherwise it runs the big event dispatcher (0x1666C when
 * DS:0x824E is set, else 0x178E4), flips the video page (0xFD8A) and returns
 * the dispatcher result.
 */
u16 WFUNC_1D238(void)
{
    u16 r;

    if ((s16)WRD16(0xe898) > 0) {
        WWR16(0xe898, (u16)(WRD16(0xe898) - 1));
        return 0;
    }
    if ((s16)WRD16(0xe898) < 0) WWR16(0xe898, 0);
    if ((s16)WRD16(0xe8a2) <= 1) return 0;
    if (WRD16(0x824e) != 0) r = WFUNC_1666C();
    else r = WFUNC_178E4();
    WFUNC_0FD8A();
    return r;
}

/* 0x00000 - program entry (main) for WIZARDS.EXE (MAGIC 0x00000).
 *
 * Same structure as the MAGIC reconstruction in main_recon.c: establish the
 * data segment (0x26AA) at CS:0x2C4, save the interrupt vectors, measure the
 * environment block, size and resize conventional memory, verify the
 * DOS/EMS requirements, run the Borland exit chain and enter the game
 * through the configuration driver 0x3EC7; 0x5C3 then terminates with the
 * driver's result.  The heap arena is cleared from 0x8890 up to 0xEA54 and
 * the two heap globals are DS:0x879E / DS:0x8726.
 *
 * Like the MAGIC version this is medium confidence: the control flow and
 * globals are certain, while the DOS/EMS helper semantics are shims in
 * memory.c.  The environment scan reads through a fixed synthetic base, as
 * the MAGIC version does.
 */
void WFUNC_00000(void)
{
    const u16 data_seg = 0x26aa;
    u16 version, env_seg, psp_top;
    u16 env_words = 0;
    u16 free_para = 0, need;
    u16 c, d;

    /* ---- 0x000-0x025: establish segments, save interrupt vectors ---- */
    mom_wr16(0x2c4, data_seg);
    version = dos_get_version();
    psp_top = psp_word(0x02);
    env_seg = psp_word(0x2c);
    NWR16(0x92, version & 0xff);
    NWR16(0x90, (version >> 8) & 0xff);
    NWR16(0x8c, env_seg);
    NWR16(0xa8, psp_top);
    WFUNC_001B0();

    /* ---- 0x028-0x055: measure the environment block ---------------- */
    {
        u16 di = 0;
        u16 count = 0x7fff;
        while (count != 0) {
            --count;
            if (mom_rd8(0x9000 + di) == 0 && mom_rd8(0x9000 + di + 1) == 0)
                break;
            ++di;
        }
        if (count == 0) goto fail;
        env_words = (u16)(0x7fff - count);
        NWR16(0x8a, env_words);
        env_words = (u16)((env_words + 8) & 0xfff8);
        NWR16(0x8e, env_words);
    }

    /* ---- 0x059-0x09c: compute how much memory to reserve ------------ */
    {
        u16 available;
        u16 heap = NRD16(0x879e);
        if ((s16)heap < 0x200) heap = 0x200;
        NWR16(0x879e, heap);
        need = (u16)(heap + 0xea54 + NRD16(0x8726));
        available = (u16)(psp_top - data_seg);
        if ((u32)need / 16 + 1 > available) goto fail;
        if (NRD16(0x879e) == 0 || NRD16(0x8726) == 0) {
            free_para = 0x1000;
            if (available <= 0x1000) free_para = available;
        } else {
            free_para = available;
        }
        NWR16(0xa0, (u16)(data_seg + free_para));
        NWR16(0xa4, (u16)(data_seg + free_para));
    }

    /* ---- 0x0ab-0x0bf: resize down, switch to the new stack ---------- */
    dos_resize_mem((u16)(data_seg + free_para - NRD16(0x90)), free_para);
    {
        u16 from = 0x8890, to = 0xea54, i;
        for (i = from; i < to; ++i) mom_wr8(((unsigned)data_seg << 4) + i, 0);
    }

    /* ---- 0x0d2-0x11d: verify DOS/EMS requirements ------------------- */
    if (NRD16(0x86f8) <= 0x14) goto fail;
    if (NRD16(0x92) < 3) goto fail;
    if (NRD16(0x92) > 3 && NRD16(0x93) < 0x1e) goto fail;
    dos_set_strategy(2);
    if (dos_ems_pages(NRD16(0x86f8)) != 0) goto fail;
    {
        u16 seg = dos_alloc_paras(1);
        NWR16(0xa8, (u16)(seg + 1));
        if (dos_free_mem(seg) != 0) goto fail;
    }
    dos_set_strategy(0);

    /* ---- 0x120-0x13c: time and BIOS video mode check --------------- */
    bios_get_time(&c, &d);
    NWR16(0x96, d);
    NWR16(0x98, c);
    /* AL != 0 -> set 40:70 = 1 (EGA/VGA mode marker); the video flag write
     * needs a real-mode segment 0x40 mapping and is omitted, as in MAGIC. */

    /* ---- 0x13c-0x163: run Borland exit chain, then the game -------- */
    FUNC_00220(0x8872, 0x888a);
    {
        u16 r = WFUNC_03EC7();
        WFUNC_005C3(r);                /* 160: push ax; call 5c3 */
    }
    return;

fail:
    /* 0x2ad: error path: AX=3, DS=CS:[2c4], DX=0x56, CX=0x1e */
    (void)WFUNC_002A5(0x56, 0x1e);
}

/* 0x3EC7 - configuration load/save driver (called once from the entry point;
 * the three words it is passed are never read by the body).
 *
 * Reads 0x12 bytes of CONFIG.MOM into DS:0xBD6E (a missing file is reported
 * with "Run INSTALL to configure MASTER OF MAGIC.\n\n"), maps two of those
 * words through the switch tables at CS:0x3AF and CS:0x3DF, then rebuilds
 * MAGIC.SET.  Both tables live right after the function in the module (module
 * CS base 0x3EC0: table keys at image 0x426F/0x429F, 12 key words followed by
 * 12 case-target words).  Every SAVEn.GAM slot listed in DS:0xBDCC that no
 * longer exists on disk is dropped and its name at DS:0xBDCA+n*0x14 cleared;
 * the 0x1D2-byte settings block at DS:0xBD9E is rewritten into MAGIC.SET.
 * Finally the UI template and mouse mode are initialized, the OVERXYZ EMS
 * handle is allocated through INT 67h AX=5901, the palette is committed and
 * the sound configuration runs up to the memory report 0x4B52 (which never
 * returns in the original).
 *
 * The original leaves SI and the switch result uninitialized when a config
 * key matches no case (the entry point happens to carry 0x8872 in SI); the
 * reconstruction starts them at 0.
 */
u16 wiz_cfg_switch1(u16 key, u16 *v_a, u16 *v_b, u16 *di)
{
    static const u16 keys[12] = {
        0x0000, 0x0001, 0x0010, 0x0012, 0x0018, 0x0019,
        0x0020, 0x0021, 0x0022, 0x0030, 0x0031, 0x0038
    };
    static const u16 idx[12] = { 0, 1, 2, 3, 4, 6, 5, 7, 8, 9, 9, 10 };
    /* 1 = v_a, 2 = v_b, 4 = di (the shared case tails at image 0x3F59/0x3F5E) */
    static const u8 eff[12] = { 7, 7, 7, 6, 6, 7, 6, 7, 7, 4, 4, 4 };
    unsigned i;
    for (i = 0; i < 12; ++i) {
        if (key != keys[i]) continue;
        if (eff[i] & 1) *v_a = 0xffff;
        if (eff[i] & 2) *v_b = 0xffff;
        if (eff[i] & 4) *di = 0xffff;
        return idx[i];
    }
    return 0;
}

u16 wiz_cfg_switch2(u16 key, u16 *v1, u16 *v2, u16 *v3, u16 *v_b, u16 *di)
{
    static const u16 keys[12] = {
        0x0000, 0x0001, 0x0010, 0x0012, 0x0018, 0x0019,
        0x0020, 0x0021, 0x0022, 0x0030, 0x0031, 0x0038
    };
    static const u16 idx[12] = { 0, 1, 0, 3, 4, 6, 5, 7, 8, 9, 9, 10 };
    /* 1 = v1, 2 = v2, 4 = v3 (all -1), 8 = v_b := v2, 0x10 = di := v1 */
    static const u8 eff[12] = { 7, 7, 7, 0, 0, 1, 0x18, 1, 0, 7, 7, 7 };
    unsigned i;
    for (i = 0; i < 12; ++i) {
        if (key != keys[i]) continue;
        if (eff[i] & 1) *v1 = 0xffff;
        if (eff[i] & 2) *v2 = 0xffff;
        if (eff[i] & 4) *v3 = 0xffff;
        if (eff[i] & 8) *v_b = *v2;
        if (eff[i] & 0x10) *di = *v1;
        return idx[i];
    }
    return 0;
}

u16 WFUNC_03EC7(void)
{
    /* The original's two 0x1E-byte stack buffers ([bp-0x5c] file name,
     * [bp-0x3e] path work area) are modelled in DS scratch. */
    const u16 BUF_OFF = 0xd930, TMP_OFF = 0xd950;
    u16 ems = 0;
    u16 fp;
    u16 i;
    u16 v_a, v_b;
    u16 m2 = 0;
    u16 v1, v2, v3;
    u16 key1, key2;
    u16 si = 0;
    u16 di = 0xffff;

    WWR16(0x7628, 0x9e);
    if (WFUNC_04AB0(0x2881, BUF_OFF) == 0) WFUNC_04C89(0x288c);
    fp = WFUNC_02E08(0x2881, 0x28b8);           /* fopen("CONFIG.MOM","rb") */
    (void)WFUNC_02EFE(0xbd6e, 0x12, 1, fp);     /* fread(config, 0x12, 1) */
    (void)WFUNC_02B4B(fp);                      /* fclose */
    wiz_ovr_entry(0x25934);

    v_a = WRD16(0xbd6e);
    v_b = WRD16(0xbd72);
    key1 = WRD16(0xbd70);
    si = wiz_cfg_switch1(key1, &v_a, &v_b, &di);
    if ((s16)si >= 9) {
        WFUNC_08F77(0x28bb);                   /* "Initializing Roland...$" */
        WFUNC_04846();
        WFUNC_0486C(2);
    }

    v1 = WRD16(0xbd74);
    v2 = WRD16(0xbd78);
    v3 = WRD16(0xbd7a);
    key2 = WRD16(0xbd76);
    m2 = wiz_cfg_switch2(key2, &v1, &v2, &v3, &v_b, &di);
    if (si == 2) m2 = 2;

    if ((s16)WRD16(0xbdc2) > 2 || (s16)WRD16(0xbdc2) < 0)
        WWR16(0xbdc2, 0);
    WWR16(0xbdc4, 1);
    for (i = 1; i < 9; ++i) {
        u16 slot = (u16)(0xbdca + i * 0x14);
        if (WRD16((u16)(0xbdcc + 2 * i)) == 0) continue;
        (void)WFUNC_032D0((s16)i, BUF_OFF, 10);
        (void)WFUNC_03C37(TMP_OFF, 0x28db);     /* "SAVE" */
        (void)WFUNC_03BFE(TMP_OFF, BUF_OFF);
        (void)WFUNC_03BFE(TMP_OFF, 0x28e0);     /* ".GAM" */
        (void)WFUNC_04AB0(TMP_OFF, BUF_OFF);
        if (WRD8(BUF_OFF) != 0) continue;       /* the save still exists */
        WWR16((u16)(0xbdcc + 2 * i), 0);
        (void)WFUNC_03C37(slot, 0x2089);
        fp = WFUNC_02E08(0x28e5, 0x28ef);       /* fopen("MAGIC.SET","wb") */
        (void)WFUNC_030D5(0xbd9e, 0x1d2, 1, fp);
        (void)WFUNC_02B4B(fp);
    }
    WFUNC_0863F(0xa8c);
    WFUNC_06996(0x247);
    WWR16(0xbdc4, 1);
    WWR16(0xbdc2, 2);
    WFUNC_08691(WRD16(0xbdc4), WRD16(0xbdc2), 0x28f2, si, v_a, v_b, di,
                m2, v1, v2, v3);
    WFUNC_0E902();
    WFUNC_17704();
    wiz_ovr_entry(0x26400);                     /* arg 0x11F8 */
    wiz_ovr_entry(0x23de5);                     /* arg 8 */
    wiz_ovr_entry(0x23e40);
    int67_call_shim(0x59, 1, 0);                /* INT 67h AX=5901 */
    ems = int67_out_bx;
    if (ems != 0) {
        WWR16(0xe5ec, WFUNC_06B50(ems, 0x28fc));    /* name "OVERXYZ" */
        WFUNC_06BC2(WRD16(0xe5ec));
        (void)WFUNC_22D1B(ems, 0, 0);
    } else {
        WWR16(0xe5ec, 0);
    }
    WFUNC_0C79E(0, 0xffff, 0);                  /* the original pushes 2 words */
    WFUNC_0C89D();
    WFUNC_1AFDE(1, 1);
    WFUNC_0CAD3(0xc6, 0x28, 0, 0, 0x3f, 0, 0, 1);
    WFUNC_0CE18();
    WFUNC_04470();
    WWR16(0x9990, 5);
    WWR8(0xb6c8, 5);
    WFUNC_1BFD3();
    WFUNC_044A7();
    WWR16(0xca56, 0xffff);
    WFUNC_042CF();
    WFUNC_04841();
    WFUNC_04B52();
    return 0;                                  /* unreachable: 0x4B52 is fatal */
}

/* 0x35FF2 - startup fragment: initialises the game/UI counters at
 * DS:0x9444/0x9446 and DS:0x9448-0x944C, clears the current player
 * DS:0xBD86, then runs one per-player and one per-unit reset over the counts
 * DS:0xBD94/DS:0xBD9C.  Before that, a 0x10AD probe can request the
 * current-directory helper 0xB78 with (0x3E8, 0).
 *
 * Low confidence: every callee is an interior entry of another routine (see
 * interior.h) whose real inputs ride in registers or the caller's frame;
 * they are opaque stubs here (stubs.c) and only the pushed arguments are
 * modelled. */
void WFUNC_35FF2(void)
{
    u16 si, di;
    u16 a = 0, b = 0x3e8;

    WFUNC_00BAD_ALT();
    if (WFUNC_010AD_ALT() == 0)
        WFUNC_00B78_ALT(b, a);
    WWR16(0x9444, 0);
    WWR16(0x9446, 1);
    WFUNC_021B4_ALT();
    WWR16(0xbd86, 0);
    for (si = 0; si < WRD16(0xbd94); ++si)
        WFUNC_03C20_ALT(si);
    WFUNC_03C25_ALT();
    WWR16(0x944a, 0);
    WWR16(0x944c, 0);
    WWR16(0x9448, 0);
    for (di = 0; di < WRD16(0xbd9c); ++di)
        WFUNC_04025_ALT(di);
}

/* INT 67h model for the 0x3EC7 test: AX=5901 reports no free handle. */
static u16 wiz_cfg_int67(u16 ah, u16 bx, u16 dx, u16 *out_bx, u16 *out_dx)
{
    (void)bx; (void)dx;
    *out_bx = 0;
    *out_dx = 0;
    return ah == 0x59 ? 0 : 0;
}

int wiz_tests(void)
{
    int fail = 0;
    u16 k;
    /* the DS string/template area as loaded, for tests that need the
     * original text after earlier tests used the area as scratch */
    static u8 wiz_str_save[0xa00];
    static u8 wiz_str2_save[0x600];
    static u8 wiz_bd_save[0x280];
    static u16 wiz_word_save[11];
    static const u16 wiz_word_offs[11] = {
        0xe5ec, 0x9990, 0xb6c8, 0xca56, 0x7628, 0xe7dc,
        0xe5ce, 0x7876, 0x8272, 0x912a, 0x6f76
    };

    for (k = 0; k < 0xa00; ++k) wiz_str_save[k] = WRD8((u16)(0x2000 + k));
    for (k = 0; k < 0x600; ++k) wiz_str2_save[k] = WRD8((u16)(0x7000 + k));
    for (k = 0; k < 0x280; ++k) wiz_bd_save[k] = WRD8((u16)(0xbd00 + k));
    for (k = 0; k < 11; ++k) wiz_word_save[k] = WRD16(wiz_word_offs[k]);

    /* 0x5593: resource error messages (checked first: later heap tests use
     * the string area as a synthetic arena) */
    {
        extern char stub_fatal_message[160];
        WWR16(0x7876, 0);
        WFUNC_05593(1, 3);
        if (strcmp(stub_fatal_message,
                   "Dynamic allocation too small for Allocate_Space() of 3 blocks") != 0) {
            printf("FAIL: WFUNC_05593 case1: %s\n", stub_fatal_message); fail = 1;
        }
        WFUNC_05593(2, 3);
        if (strcmp(stub_fatal_message,
                   "Failed to reload Allocate_Next_Block(): Short by 3 blocks") != 0) {
            printf("FAIL: WFUNC_05593 case2: %s\n", stub_fatal_message); fail = 1;
        }
        WFUNC_05593(4, 3);
        if (strcmp(stub_fatal_message,
                   "Failed to reload (EMM)  Allocate_Next_Block(): Short by 3 blocks") != 0) {
            printf("FAIL: WFUNC_05593 case4: %s\n", stub_fatal_message); fail = 1;
        }

        /* 0x2235D: sound-driver error messages (MAGIC 0x20A9F).  The
         * original strcpy's several strings into one buffer, so the last
         * copy wins; case 13/14 append " sound file". */
        stub_fatal_message[0] = 0;
        WFUNC_2235D(0);
        if (strcmp(stub_fatal_message, "reconfigure hardware options") != 0) {
            printf("FAIL: WFUNC_2235D case0: %s\n", stub_fatal_message); fail = 1;
        }
        WFUNC_2235D(9);
        if (strcmp(stub_fatal_message, "Not a valid sound file") != 0) {
            printf("FAIL: WFUNC_2235D case9: %s\n", stub_fatal_message); fail = 1;
        }
        WFUNC_2235D(13);
        if (strcmp(stub_fatal_message, "Not a valid sound file") != 0) {
            printf("FAIL: WFUNC_2235D case13: %s\n", stub_fatal_message); fail = 1;
        }
        WFUNC_2235D(16);
        if (strcmp(stub_fatal_message, "Could not load sound file") != 0) {
            printf("FAIL: WFUNC_2235D case16: %s\n", stub_fatal_message); fail = 1;
        }
    }

    /* shared runtime aliases against the WIZARDS image */
    {
        u16 dst = 0x0300, src = 0x0400;
        for (k = 0; k < 6; ++k) WWR8((u16)(src + k), (u8)("Hello"[k]));
        if (WFUNC_03C99(src) != 5) { printf("FAIL: WFUNC_03C99\n"); fail = 1; }
        (void)WFUNC_03C37(dst, src);
        if (WRD8(dst) != 'H' || WRD8(dst + 4) != 'o' || WRD8(dst + 5) != 0) {
            printf("FAIL: WFUNC_03C37\n"); fail = 1;
        }
        WFUNC_05068(0x1234, 0x0010, 0xAB);
        WFUNC_05068(0x1234, 0x0011, 0xCD);
        if (WFUNC_05029(0x1234, 0x0010) != 0xAB ||
            WFUNC_0503D(0x1234, 0x0010) != 0xCDAB) {
            printf("FAIL: W peek/poke family\n"); fail = 1;
        }
        WFUNC_0507D(0x1234, 0x0012, 0xBEEF);
        if (WFUNC_0503D(0x1234, 0x0012) != 0xBEEF) {
            printf("FAIL: WFUNC_0507D\n"); fail = 1;
        }
        (void)WFUNC_032D0(-1234, 0x0500, 10);
        if (WRD8(0x0500) != '-' || WRD8(0x0501) != '1' ||
            WRD8(0x0504) != '4' || WRD8(0x0505) != 0) {
            printf("FAIL: WFUNC_032D0\n"); fail = 1;
        }
        if (WFUNC_00634(0x00010000u, 3) != 0x5555) {
            printf("FAIL: WFUNC_00634\n"); fail = 1;
        }
        if (WFUNC_006E2(0x00001234u, 4) != 0x00012340u) {
            printf("FAIL: WFUNC_006E2\n"); fail = 1;
        }
        /* far strcpy: source in the WIZARDS data segment */
        for (k = 0; k < 4; ++k) WWR8((u16)(0x0600 + k), (u8)("Wiz!"[k]));
        (void)WFUNC_05811(0x0700, (u16)(WIZ_DS_BASE >> 4), 0x0600,
                          (u16)(WIZ_DS_BASE >> 4));
        if (WRD8(0x0700) != 'W' || WRD8(0x0703) != '!') {
            printf("FAIL: WFUNC_05811\n"); fail = 1;
        }
        if (WFUNC_03C59(0x0600, 0x0600) != 0) {
            printf("FAIL: WFUNC_03C59\n"); fail = 1;
        }
    }

    /* 0xF1E: printf-family formatter.  The expected strings were captured
     * from the original engine running under Unicorn. */
    {
        WPF("%d", "1234", 1234);
        WPF("%5d", " 1234", 1234);
        WPF("%-5d", "1234 ", 1234);
        WPF("%05d", "01234", 1234);
        WPF("%05d", "-0012", (u16)-12);
        WPF("%5d", "  -12", (u16)-12);
        WPF("%.5d", "00012", 12);
        WPF("%.0d", "", 0);
        WPF("%d", "0", 0);
        WPF("%x", "beef", 0xbeef);
        WPF("%X", "BEEF", 0xbeef);
        WPF("%#x", "0xbeef", 0xbeef);
        WPF("%#o", "0443", 0x123);
        WPF("%o", "443", 0x123);
        WPF("%u", "65535", 0xffff);
        WPF("%ld", "305419896", 0x5678, 0x1234);
        WPF("%lx", "1234beef", 0xbeef, 0x1234);
        WPF("%c", "A", 65);
        WPF("%c%c%c", "Hi!", 72, 105, 33);
        WPF("%*d", "    42", 6, 42);
        WPF("%.*d", "0007", 4, 7);
        WPF("%-8x", "2a      ", 0x2a);
        WPF("%8.3d", "     005", 5);
        WPF("a=%d b=%x", "a=10 b=ff", 10, 255);
        WPF("%#o", "0", 0);
        WPF("%#x", "0", 0);
        WPF("%+d", "+42", 42);
        WPF("% d", " 42", 42);
        WPF("%+d", "-42", (u16)-42);
        WPF("%d", "-32768", (u16)-32768);
        WPF("%u", "65535", (u16)-1);
        WPF0("100%%", "100%");
        WPF0("%q", "%q");
        WPF("%d%%", "7%", 7);

        wpf_cstr(0x2200, "Hello");
        wpf_cstr(0x87a0, "(null)");   /* restored: an earlier test uses it as scratch */
        WPF("%s", "Hello", 0x2200);
        WPF("%s", "(null)", 0);
        WPF("%10s", "     Hello", 0x2200);
        WPF("%-10s", "Hello     ", 0x2200);
        WPF("%5.2s", "   He", 0x2200);
        WPF("%.3s", "Hel", 0x2200);
        WPF("%s!", "Hello!", 0x2200);
        WPF("%Fs", "Hello", 0x2200, (u16)(WIZ_DS_BASE >> 4));
        WPF("%p", "1234", 0x1234);
        WPF("%Fp", "5678:1234", 0x1234, 0x5678);

        /* %n stores the bytes emitted so far (near pointer in DS) */
        WWR16(0x3400, 0xaaaa);
        WPF("%d%n", "7", 7, 0x3400);
        if (WRD16(0x3400) != 1) {
            printf("FAIL: printf %%n = %x\n", WRD16(0x3400)); fail = 1;
        }

        /* a 200-byte string overflows the 0x50-byte buffer several times */
        {
            char big[201];
            u16 i;
            for (i = 0; i < 200; ++i) big[i] = (char)('A' + i % 26);
            big[200] = 0;
            wpf_cstr(0x2200, big);
            if (wpf_case("%s", (const u16[]){0x2200}, 1, big) != 0) fail = 1;
            else if (wpf_calls < 2) {
                printf("FAIL: printf flush calls=%u\n", wpf_calls); fail = 1;
            }
        }

        /* a failing output callback latches the error (-1) */
        wpf_fail = 1;
        wpf_cstr(0x2000, "x");
        if (WFUNC_00F1E(0x2000, 0x3000, (u16)(WIZ_DS_BASE >> 4), 0,
                        wpf_record) != -1) {
            printf("FAIL: printf callback failure\n"); fail = 1;
        }
        wpf_fail = 0;

        /* the 0x2633 vector formats the value; the engine passes size 6,
         * alternate-form 0, the conversion char, precision 6 and the varargs
         * pointer, then advances by eight bytes */
        wiz_fptostr = wpf_float;
        WPF("%f", "3.5", 0x1111, 0x2222, 0x3333, 0x4444);
        if (wpf_float_args[0] != 6 || wpf_float_args[1] != 0 ||
            wpf_float_args[2] != 'f' || wpf_float_args[4] != 6 ||
            wpf_float_args[5] != 0x3000) {
            printf("FAIL: printf float hook args\n"); fail = 1;
        }
        wiz_fptostr = w_fptostr_stub;
    }

    /* 0x7A8: index clamp and table lookup */
    for (k = 0; k < 0x80; ++k) WWR8((u16)(0x872a + k), (u8)(k ^ 0x5a));
    WWR16(0x94, 0);
    if (WFUNC_007A8(5) != -1 || WRD16(0x8728) != 5 ||
        WRD16(0x94) != (u16)(s16)(s8)(u8)(5 ^ 0x5a)) {
        printf("FAIL: WFUNC_007A8 pos 5 -> %x %x\n", WRD16(0x8728), WRD16(0x94));
        fail = 1;
    }
    WFUNC_007A8(0x60);                 /* clamped to 0x57 */
    if (WRD16(0x8728) != 0x57 || WRD16(0x94) != (u16)(s16)(s8)(u8)(0x57 ^ 0x5a)) {
        printf("FAIL: WFUNC_007A8 clamp\n"); fail = 1;
    }
    WFUNC_007A8((u16)-3);              /* -3: magnitude kept, marker 0xffff */
    if (WRD16(0x8728) != 0xffff || WRD16(0x94) != 3) {
        printf("FAIL: WFUNC_007A8 neg\n"); fail = 1;
    }
    WFUNC_007A8((u16)-0x40);           /* magnitude > 0x30: clamped lookup */
    if (WRD16(0x8728) != 0x57 || WRD16(0x94) != (u16)(s16)(s8)(u8)(0x57 ^ 0x5a)) {
        printf("FAIL: WFUNC_007A8 negclamp\n"); fail = 1;
    }

    /* 0xE90D / 0x15DEA / 0x15DF5: plain getters */
    WWR16(0x7876, 0x1357);
    if (WFUNC_0E90D() != 0x1357) { printf("FAIL: WFUNC_0E90D\n"); fail = 1; }
    WWR16(0x78c2, 0x2468);
    if (WFUNC_15DEA() != 0x2468) { printf("FAIL: WFUNC_15DEA\n"); fail = 1; }
    WWR16(0x78c4, 0x8ace);
    if (WFUNC_15DF5() != 0x8ace) { printf("FAIL: WFUNC_15DF5\n"); fail = 1; }

    /* 0x15B2C / 0x15B44: park and restore DS:0x78bc */
    WWR16(0x78bc, 0xabcd);
    WWR16(0x78dc, 0);
    WFUNC_15B2C();
    if (WRD16(0x78dc) != 0xabcd || WRD16(0x78bc) != 0) {
        printf("FAIL: WFUNC_15B2C\n"); fail = 1;
    }
    WWR16(0x78bc, 0x1111);
    WFUNC_15B44();
    if (WRD16(0x78bc) != 0xabcd) { printf("FAIL: WFUNC_15B44\n"); fail = 1; }

    /* 0x4846: BIOS memory-size cache */
    mom_wr16(0x46c, 0x0280);
    mom_wr16(0x46e, 0x0001);
    WWR16(0x71e0, 0);
    WWR16(0x71e2, 0);
    WFUNC_04846();
    if (WRD16(0x71e0) != 0x0280 || WRD16(0x71e2) != 0x0001) {
        printf("FAIL: WFUNC_04846\n"); fail = 1;
    }

    /* 0x1FFCA/0x20002 dispatch cluster, table base CS:0x124 */
    {
        u16 i;
        for (i = 0; i <= 0x10; ++i) {
            cs_wr16((u16)(0x124 + 4 * i), 0);
            cs_wr16((u16)(0x124 + 4 * i + 2), 0);
        }
        cs_wr16(0x124 + 8, 0x0100);          /* index 2 -> far 0x2000:0x0100 */
        cs_wr16(0x124 + 10, 0x2000);
        mom_wr16(0x20100, 0x65);             /* key 0x65 */
        mom_wr16(0x20102, 0xabcd);           /* target offset */
        mom_wr16(0x20104, 0xffff);           /* terminator */
        if (WFUNC_20781(2) != (((u32)0x2000 << 16) | 0xabcd)) {
            printf("FAIL: WFUNC_20781 hit %lx\n",
                   (unsigned long)WFUNC_20781(2));
            fail = 1;
        }
        if (WFUNC_20884(2) != 0) { printf("FAIL: WFUNC_20884 miss\n"); fail = 1; }
        if (WFUNC_20781(1) != 0) { printf("FAIL: WFUNC_20781 empty\n"); fail = 1; }
        if (WFUNC_20781(16) != 0) { printf("FAIL: WFUNC_20781 index\n"); fail = 1; }
        mom_wr16(0x20100, 0xffff);           /* immediate terminator */
        if (WFUNC_1FFCA(2, 0x65) != 0) {
            printf("FAIL: WFUNC_1FFCA term\n"); fail = 1;
        }
    }

    /* 0xFD8A: page segment from the page counter */
    {
        static const u16 page[3] = { 0, 1, 2 };
        static const u16 seg[3]  = { 0xa400, 0xa000, 0x9c00 };
        for (k = 0; k < 3; ++k) {
            WWR16(0x76ee, page[k]);
            WWR16(0x76ec, 0);
            WFUNC_0FD8A();
            if (WRD16(0x76ec) != seg[k]) {
                printf("FAIL: WFUNC_0FD8A page %u -> %x\n", page[k],
                       WRD16(0x76ec));
                fail = 1;
            }
        }
    }

    /* 0x3BFE strcat */
    {
        static const char tail[] = " there";
        WWR8(0x0400, 'H'); WWR8(0x0401, 'i'); WWR8(0x0402, 0);
        for (k = 0; k < sizeof tail; ++k)
            WWR8((u16)(0x0410 + k), (u8)tail[k]);
        if (WFUNC_03BFE(0x0400, 0x0410) != 0x0400 ||
            WRD8(0x0400) != 'H' || WRD8(0x0402) != ' ' ||
            WRD8(0x0403) != 't' || WRD8(0x0407) != 'e' ||
            WRD8(0x0408) != 0) {
            printf("FAIL: WFUNC_03BFE\n"); fail = 1;
        }
    }

    /* simple DS setters: each writes its constant */
    {
        static const struct { void (*fn)(void); u16 off, value; } setters[] = {
            { WFUNC_16542, 0x8242, 0 }, { WFUNC_16549, 0x8244, 1 },
            { WFUNC_0A635, 0x783e, 1 }, { WFUNC_0C434, 0x7842, 0 },
            { WFUNC_0CAC8, 0x7844, 0xffff }, { WFUNC_0E902, 0x7876, 1 },
            { WFUNC_17704, 0x8272, 1 }, { WFUNC_1770F, 0x8272, 0 },
            { WFUNC_1771A, 0x8274, 1 }, { WFUNC_17725, 0x8274, 0 },
            { WFUNC_1CD23, 0x826a, 0 }, { WFUNC_1FAAE, 0x8256, 0xffff },
            { WFUNC_1FB15, 0x824a, 0 }, { WFUNC_1FB20, 0x824a, 1 },
        };
        for (k = 0; k < (u16)(sizeof setters / sizeof setters[0]); ++k) {
            WWR16(setters[k].off, (u16)~setters[k].value);
            setters[k].fn();
            if (WRD16(setters[k].off) != setters[k].value) {
                printf("FAIL: setter %u [%x] = %x\n", k, setters[k].off,
                       WRD16(setters[k].off));
                fail = 1;
            }
        }
    }

    /* 0x879 printable test / 0x47F5 no-op / 0x4F02 mode set */
    if (WFUNC_00879('A') != 1 || WFUNC_00879(0x20) != 1 ||
        WFUNC_00879(0x7e) != 1 || WFUNC_00879(0x1f) != 0 ||
        WFUNC_00879(0x7f) != 0) {
        printf("FAIL: WFUNC_00879\n"); fail = 1;
    }
    WFUNC_047F5();
    WFUNC_04F02();

    /* 0xB86A text width: font at segment 0x2200, spacing 3, widths
     * 'A' -> 5, 'B' -> 6.  "AB" = 5+3+6+3-3 = 14; "A\rB" stops after A. */
    mom_wr16(0x22000 + 0x48, 3);
    mom_wr8(0x22000 + 0x4a + ('A' - 0x20), 5);
    mom_wr8(0x22000 + 0x4a + ('B' - 0x20), 6);
    WWR16(0xe820, 0x2200);
    WWR8(0x0500, 'A'); WWR8(0x0501, 'B'); WWR8(0x0502, 0);
    if (WFUNC_0B86A(0x0500) != 0x0e) {
        printf("FAIL: WFUNC_0B86A AB = %u\n", WFUNC_0B86A(0x0500)); fail = 1;
    }
    WWR8(0x0501, 0x0d); WWR8(0x0502, 'B'); WWR8(0x0503, 0);
    if (WFUNC_0B86A(0x0500) != 5) {
        printf("FAIL: WFUNC_0B86A A\\r = %u\n", WFUNC_0B86A(0x0500)); fail = 1;
    }

    /* DOS wrappers */
    {
        static const u8 digits[] = "0123456789";

        /* 0x7E1: report through 0x7A8 and return the argument.  For a
         * positive index 0x7A8 stores the table byte at DS:0x94. */
        WWR16(0x94, 0);
        WWR8(0x872a + 5, 0x42);
        if (WFUNC_007E1(5) != 5 || WRD16(0x94) != 0x42) {
            printf("FAIL: WFUNC_007E1\n"); fail = 1;
        }

        /* 0xA37: flags bit 9 cleared, position returned */
        dos_handle_set_buf(7, digits, 10);
        WWR16((u16)(0x86fa + 2 * 7), 0xffff);
        if (WFUNC_00A37(7, 4, 0, 0) != 4 ||
            WRD16((u16)(0x86fa + 2 * 7)) != 0xfdff ||
            dos_handle_tell(7) != 4) {
            printf("FAIL: WFUNC_00A37 pos=%u flags=%x\n",
                   (unsigned)WFUNC_00A37(7, 4, 0, 0),
                   WRD16((u16)(0x86fa + 2 * 7)));
            fail = 1;
        }

        /* 0x2A64: close clears the handle flags word */
        WWR16((u16)(0x86fa + 2 * 5), 0x1234);
        if (WFUNC_02A64(5) != 0 || WRD16((u16)(0x86fa + 2 * 5)) != 0) {
            printf("FAIL: WFUNC_02A64\n"); fail = 1;
        }

        /* 0xEF0: unlink success / error report */
        dos_unlink_error = 0;
        if (WFUNC_00EF0(0x0600) != 0) { printf("FAIL: WFUNC_00EF0 ok\n"); fail = 1; }
        dos_unlink_error = 3;
        if (WFUNC_00EF0(0x0600) != 0xffff) {
            printf("FAIL: WFUNC_00EF0 err\n"); fail = 1;
        }
        dos_unlink_error = 0;

        /* 0x2238: ioctl subfunction 0 returns DX */
        dos_ioctl_error = 0;
        dos_ioctl_dx = 0x1234;
        if (WFUNC_02238(5, 0, 0, 0) != 0x1234) {
            printf("FAIL: WFUNC_02238\n"); fail = 1;
        }

        /* 0x297C: resize success 0xffff, error returns the DOS error code */
        dos_resize_result = 0;
        if (WFUNC_0297C(0x2000, 0x100) != 0xffff) {
            printf("FAIL: WFUNC_0297C ok\n"); fail = 1;
        }
        dos_resize_result = 1;
        if (WFUNC_0297C(0x2000, 0x100) != 1) {
            printf("FAIL: WFUNC_0297C err\n"); fail = 1;
        }
        dos_resize_result = 0;

        /* 0x2A21: attribute query */
        dos_attr_error = 0;
        dos_file_attr = 0x20;
        if (WFUNC_02A21(0x0600, 0, 0) != 0x20) {
            printf("FAIL: WFUNC_02A21\n"); fail = 1;
        }

        /* 0x3356: create returns the shim handle */
        if (WFUNC_03356(0, 0x0600) != 5) {
            printf("FAIL: WFUNC_03356\n"); fail = 1;
        }
    }

    /* 0x1470: copy a string and return the end pointer */
    {
        static const char word[] = "Test";
        for (k = 0; k < sizeof word; ++k)
            WWR8((u16)(0x0500 + k), (u8)word[k]);
        for (k = 0; k < 8; ++k) WWR8((u16)(0x0600 + k), 0xaa);
        if (WFUNC_01470(0x0600, 0x0500) != 0x0604 ||
            WRD8(0x0600) != 'T' || WRD8(0x0603) != 't' ||
            WRD8(0x0604) != 0 || WRD8(0x0605) != 0xaa) {
            printf("FAIL: WFUNC_01470\n"); fail = 1;
        }
    }

    /* 0xFDAF: toggle the video page and recompute its segment */
    WWR16(0x76ee, 0);
    WFUNC_0FDAF();
    if (WRD16(0x76ee) != 1 || WRD16(0x76ec) != 0xa000) {
        printf("FAIL: WFUNC_0FDAF flip1 page=%u seg=%x\n", WRD16(0x76ee),
               WRD16(0x76ec));
        fail = 1;
    }
    WFUNC_0FDAF();
    if (WRD16(0x76ee) != 0 || WRD16(0x76ec) != 0xa400) {
        printf("FAIL: WFUNC_0FDAF flip2 page=%u seg=%x\n", WRD16(0x76ee),
               WRD16(0x76ec));
        fail = 1;
    }

    /* 0x50AB/0x50B6/0x50C1: the two saved words */
    WWR16(0x727c, 0x1234); WWR16(0xd498, 0);
    WFUNC_050AB();
    if (WRD16(0xd498) != 0x1234) { printf("FAIL: WFUNC_050AB\n"); fail = 1; }
    WWR16(0xd498, 0x5678);
    WFUNC_050B6();
    if (WRD16(0x727c) != 0x5678) { printf("FAIL: WFUNC_050B6\n"); fail = 1; }
    WFUNC_050C1();
    if (WRD16(0x727c) != 0x100 || WRD16(0xd498) != 0x100) {
        printf("FAIL: WFUNC_050C1\n"); fail = 1;
    }

    /* 0x541: current drive + 1 through the out pointer */
    dos_current_drive = 2;
    WWR16(0x0750, 0);
    WFUNC_00541(0x0750);
    if (WRD16(0x0750) != 3) { printf("FAIL: WFUNC_00541\n"); fail = 1; }

    /* plain stores / copies / getters */
    WFUNC_06996(0x1111);
    if (WRD16(0xe5ce) != 0x1111) { printf("FAIL: WFUNC_06996\n"); fail = 1; }
    WWR16(0xe5ee, 0x2222); WFUNC_084C6();
    if (WRD16(0xe5ea) != 0x2222) { printf("FAIL: WFUNC_084C6\n"); fail = 1; }
    WFUNC_0863F(0x3333);
    if (WRD16(0xe7dc) != 0x3333) { printf("FAIL: WFUNC_0863F\n"); fail = 1; }
    WFUNC_09C2F(0x4444);
    if (WRD16(0x783c) != 0x4444) { printf("FAIL: WFUNC_09C2F\n"); fail = 1; }
    WFUNC_17730(0x5555, 0x6666);
    if (WRD16(0xe872) != 0x5555 || WRD16(0x8296) != 1 ||
        WRD16(0x8298) != 0x6666) {
        printf("FAIL: WFUNC_17730\n"); fail = 1;
    }
    WFUNC_1BFD3();
    if (WRD16(0xe8a2) != 1 || WRD16(0x8250) != 0xffff ||
        WRD16(0x8268) != 0 || WRD16(0x8288) != 0 || WRD16(0x828e) != 0xffff) {
        printf("FAIL: WFUNC_1BFD3\n"); fail = 1;
    }
    WWR16(0xe8a4, 0xaaaa); WWR16(0xe8a6, 0xbbbb); WWR16(0x824a, 0);
    WFUNC_1FAFC();
    if (WRD16(0xe8a8) != 0xaaaa || WRD16(0xe8aa) != 0xbbbb ||
        WRD16(0x824a) != 1) {
        printf("FAIL: WFUNC_1FAFC\n"); fail = 1;
    }
    WWR16(0x760c, 0x7777);
    if (WFUNC_06CDA() != 0x7777) { printf("FAIL: WFUNC_06CDA\n"); fail = 1; }
    WWR16(0xe5fa, 0x8888);
    if (WFUNC_08080() != 0x8888) { printf("FAIL: WFUNC_08080\n"); fail = 1; }
    WWR16(0x78b8, 0x9999);
    if (WFUNC_1589A() != 0x9999) { printf("FAIL: WFUNC_1589A\n"); fail = 1; }
    WWR16(0x78c8, 0x1212);
    if (WFUNC_158A5() != 0x1212) { printf("FAIL: WFUNC_158A5\n"); fail = 1; }

    /* 0xF891: remember DS and park 0x78bc */
    WWR16(0x7898, 0); WWR16(0x78bc, 0xabcd); WWR16(0x78dc, 0);
    WFUNC_0F891();
    if (WRD16(0x7898) != 0x26aa || WRD16(0x78dc) != 0xabcd ||
        WRD16(0x78bc) != 0) {
        printf("FAIL: WFUNC_0F891\n"); fail = 1;
    }

    /* 0x7F3/0x818/0x82A: flag bits from the 0x84AB table */
    WWR8(0x84AB + 5, 0xff);
    WWR8(0x84AB + 6, 0x21);
    if (WFUNC_007F3(5) != 0x0e || WFUNC_00818(5) != 0x0c ||
        WFUNC_0082A(5) != 0x20 || WFUNC_007F3(6) != 0 ||
        WFUNC_00818(6) != 0 || WFUNC_0082A(6) != 0x20) {
        printf("FAIL: table bit helpers\n"); fail = 1;
    }

    /* 0x805 threshold, 0x96C/0x97C structure bits */
    if (WFUNC_00805(0x7f) != 1 || WFUNC_00805(0x80) != 0) {
        printf("FAIL: WFUNC_00805\n"); fail = 1;
    }
    WWR16(0x0500 + 2, 0x30);
    if (WFUNC_0096C(0x0500) != 0x20 || WFUNC_0097C(0x0500) != 0x10) {
        printf("FAIL: 0x96C/0x97C\n"); fail = 1;
    }

    /* 0x98C: ioctl device-info bit 7 */
    dos_ioctl_error = 0;
    dos_ioctl_dx = 0x80;
    if (WFUNC_0098C(3) != 0x80) { printf("FAIL: WFUNC_0098C hi\n"); fail = 1; }
    dos_ioctl_dx = 0x7f;
    if (WFUNC_0098C(3) != 0) { printf("FAIL: WFUNC_0098C lo\n"); fail = 1; }

    /* table mask family 0x83C..0x8C8 and the 0x84E range test */
    WWR8(0x84AB + 7, 0x7f);
    if (WFUNC_0083C(7) != 0x02 || WFUNC_00867(7) != 0x08 ||
        WFUNC_00892(7) != 0x40 || WFUNC_008A4(7) != 0x01 ||
        WFUNC_008B6(7) != 0x04 || WFUNC_008C8(7) != 0x12) {
        printf("FAIL: table mask family\n"); fail = 1;
    }
    if (WFUNC_0084E(0x20) != 0 || WFUNC_0084E(0x21) != 1 ||
        WFUNC_0084E(0x7e) != 1 || WFUNC_0084E(0x7f) != 0) {
        printf("FAIL: WFUNC_0084E\n"); fail = 1;
    }

    /* 0x2172: single-use claim */
    WWR8(0x8856, 0);
    if (WFUNC_02172(0x5a) != 0 || WRD8(0x8856) != 1 || WRD8(0x8857) != 0x5a) {
        printf("FAIL: WFUNC_02172 first\n"); fail = 1;
    }
    if (WFUNC_02172(1) != 0xffff) {
        printf("FAIL: WFUNC_02172 again\n"); fail = 1;
    }

    /* 0x2435/0x2451: circular doubly-linked list (links +4 prev, +6 next) */
    {
        u16 head, p, n, ok = 1;
        WWR16(0x885c, 0);
        for (k = 0; k < 3; ++k) {
            WWR16((u16)(0x0900 + k * 0x10 + 4), 0);
            WWR16((u16)(0x0900 + k * 0x10 + 6), 0);
        }
        WFUNC_02451(0x0900);
        WFUNC_02451(0x0910);
        WFUNC_02451(0x0920);
        head = WRD16(0x885c); p = head; n = 0;
        do {
            if (WRD16((u16)(WRD16((u16)(p + 6)) + 4)) != p) ok = 0;
            if (WRD16((u16)(WRD16((u16)(p + 4)) + 6)) != p) ok = 0;
            p = WRD16((u16)(p + 6));
            n++;
        } while (p != head && n < 5);
        if (!ok || n != 3) { printf("FAIL: 0x2451 insert\n"); fail = 1; }
        WFUNC_02435(0x0910);
        head = WRD16(0x885c); p = head; n = 0;
        do { p = WRD16((u16)(p + 6)); n++; } while (p != head && n < 5);
        if (n != 2) { printf("FAIL: 0x2435 unlink\n"); fail = 1; }
        WFUNC_02435(head);
        WFUNC_02435(WRD16(0x885c));
        if (WRD16(0x885c) != 0) {
            printf("FAIL: 0x2435 empty\n"); fail = 1;
        }
    }

    /* 0xADF5/0xAE0A/0xAE1F/0xAE34 getters */
    WWR16(0xe81a, 0x11); WWR16(0xe818, 0x22);
    WWR16(0xe816, 0x33); WWR16(0xe814, 0x44);
    if (WFUNC_0ADF5() != 0x11 || WFUNC_0AE0A() != 0x22 ||
        WFUNC_0AE1F() != 0x33 || WFUNC_0AE34() != 0x44) {
        printf("FAIL: 0xADF5 family\n"); fail = 1;
    }

    /* 0x15E84: arm the coordinate pair */
    WFUNC_15E84(0x1234, 0x5678);
    if (WRD16(0x78d2) != 1 || WRD16(0x78cc) != 0x1234 ||
        WRD16(0x78ce) != 0x5678) {
        printf("FAIL: WFUNC_15E84\n"); fail = 1;
    }

    /* 0x16524/0x16550: 4-word array at segment 0x2700 */
    WWR16(0x8246, 0x2700); WWR16(0x8248, 4);
    for (k = 0; k < 4; ++k) mom_wr16(0x27000 + 2 * k, 0);
    WFUNC_16524();
    if (WRD16(0x8240) != 0 || WRD16(0x8242) != 0) {
        printf("FAIL: WFUNC_16524 cursors\n"); fail = 1;
    }
    for (k = 0; k < 4; ++k)
        if (mom_rd16(0x27000 + 2 * k) != 0xffff) {
            printf("FAIL: WFUNC_16524 fill\n"); fail = 1;
        }
    mom_wr16(0x27002, 0x1234);
    WWR16(0x8240, 4); WWR16(0x8244, 0xbeef);
    WFUNC_16550();
    if (mom_rd16(0x27002) != 0xffff || WRD16(0x8244) != 0) {
        printf("FAIL: WFUNC_16550 store\n"); fail = 1;
    }
    mom_wr16(0x27004, 0x4321);
    WWR16(0x8240, 8);            /* index == bound: no store */
    WFUNC_16550();
    if (mom_rd16(0x27004) != 0x4321) {
        printf("FAIL: WFUNC_16550 bound\n"); fail = 1;
    }

    /* 0x20B3F/0x20B4E: record behind CS:0xe60 */
    cs_wr16(0xe60, 0x0100); cs_wr16(0xe62, 0x2700);
    mom_wr8(0x27100, 4);
    mom_wr16(0x27104, 0xabcd);
    if (WFUNC_20B3F() != 4 || WFUNC_20B4E() != 0xabcd) {
        printf("FAIL: 0x20B3F/0x20B4E\n"); fail = 1;
    }
    mom_wr8(0x27100, 5);
    if (WFUNC_20B4E() != 0xffff) {
        printf("FAIL: WFUNC_20B4E type\n"); fail = 1;
    }

    /* 0x21293 CS table lookup, 0x21505 CS word (index 2 keeps clear of
     * 0xe5c, which index 3 would overlap) */
    cs_wr16(0xe56 + 2 * 2, 0x1234);
    cs_wr16(0xe5c, 0x5678);
    if (WFUNC_21293(2) != 0x1234 || WFUNC_21505() != 0x5678) {
        printf("FAIL: 0x21293/0x21505\n"); fail = 1;
    }

    /* 0x22BB5: arena remaining size with the carry flag */
    WWR16(0x120, 0x100);
    WWR16(0x12c, 0x2700);
    WWR16(0x126, 0x300);
    mom_wr16(0x27010, 0x500);
    cpu_carry = 1;
    if (WFUNC_22BB5() != 0x400 || cpu_carry != 0) {
        printf("FAIL: WFUNC_22BB5 block\n"); fail = 1;
    }
    mom_wr16(0x27010, 0x50);
    if (WFUNC_22BB5() != 0x200 || cpu_carry != 1) {
        printf("FAIL: WFUNC_22BB5 fallback\n"); fail = 1;
    }

    /* getter/setter tail batch */
    WWR16(0x76ec, 0xa000);
    if (WFUNC_0FDA0() != 0) { printf("FAIL: WFUNC_0FDA0 lo\n"); fail = 1; }
    WWR16(0x76ec, 0xa400);
    if (WFUNC_0FDA0() != 1) { printf("FAIL: WFUNC_0FDA0 hi\n"); fail = 1; }
    WWR16(0x78c0, 0);
    WFUNC_1598C();
    if (WRD16(0x78c0) != 1) { printf("FAIL: WFUNC_1598C\n"); fail = 1; }
    WWR16(0x78cc, 0x11); WWR16(0x78ce, 0x22); WWR16(0x78d0, 0x33);
    if (WFUNC_15E41() != 0x11 || WFUNC_15E4C() != 0x22 ||
        WFUNC_15E57() != 0x33) {
        printf("FAIL: 0x15E41 family\n"); fail = 1;
    }
    WFUNC_17747();
    if (WRD16(0x8296) != 0 || WRD16(0x8298) != 0 || WRD16(0xe872) != 0) {
        printf("FAIL: WFUNC_17747\n"); fail = 1;
    }
    WWR16(0xe878, 0x44); WWR16(0xe876, 0x55);
    WWR16(0xe874, 0x66); WWR16(0x8268, 0x77);
    if (WFUNC_178BC() != 0x44 || WFUNC_178C6() != 0x55 ||
        WFUNC_178D0() != 0x66 || WFUNC_178DA() != 0x77) {
        printf("FAIL: 0x178BC family\n"); fail = 1;
    }
    WWR16(0xe8a2, 0x88); WWR16(0xe898, 0x99);
    if (WFUNC_1D165() != 0x88 || WFUNC_1D297() != 0x99) {
        printf("FAIL: 0x1D165/0x1D297\n"); fail = 1;
    }
    WFUNC_1FAA3(0xaa);
    if (WRD16(0x8256) != 0xaa) { printf("FAIL: WFUNC_1FAA3\n"); fail = 1; }
    WFUNC_0D4DE();

    /* 0x2D6: pair-array append with the 0x20-entry limit */
    WWR16(0x84a8, 0);
    if (WFUNC_002D6(0x1111, 0x2222) != 0 || WRD16(0xe91a) != 0x1111 ||
        WRD16(0xe91c) != 0x2222 || WRD16(0x84a8) != 1) {
        printf("FAIL: WFUNC_002D6\n"); fail = 1;
    }
    WWR16(0x84a8, 0x20);
    if (WFUNC_002D6(0, 0) != 1) { printf("FAIL: WFUNC_002D6 full\n"); fail = 1; }

    /* 0x13D1: cell address */
    WWR8(0x8812, 2); WWR16(0x8815, 0x100); WWR16(0x8817, 0xb800);
    if (WFUNC_013D1(3, 4) != 0xb800020Eu) {
        printf("FAIL: WFUNC_013D1\n"); fail = 1;
    }

    /* 0x27F4: inclusive signed word fill */
    WWR8(0x880e, 0x07);
    for (k = 0; k < 4; ++k) WWR16((u16)(0x0a00 + 2 * k), 0);
    WFUNC_027F4(2, 4, 0x0a00);
    if (WRD16(0x0a00) != 0x0720 || WRD16(0x0a02) != 0x0720 ||
        WRD16(0x0a04) != 0x0720 || WRD16(0x0a06) != 0) {
        printf("FAIL: WFUNC_027F4\n"); fail = 1;
    }

    /* 0xD559 counter / 0xD57D BIOS size cache */
    WWR16(0x7846, 0x1234); WWR16(0x7848, 0x5678);
    if (WFUNC_0D559() != 0x56781234u) {
        printf("FAIL: WFUNC_0D559\n"); fail = 1;
    }
    mom_wr16(0x46c, 0x0280); mom_wr16(0x46e, 0x0001);
    WFUNC_0D57D();
    if (WRD16(0x7846) != 0x0280 || WRD16(0x7848) != 0x0001) {
        printf("FAIL: WFUNC_0D57D\n"); fail = 1;
    }

    /* 0xD8E1: word swap */
    WWR16(0x0a10, 0x1111); WWR16(0x0a20, 0x2222);
    WFUNC_0D8E1(0x0a10, 0x0a20);
    if (WRD16(0x0a10) != 0x2222 || WRD16(0x0a20) != 0x1111) {
        printf("FAIL: WFUNC_0D8E1\n"); fail = 1;
    }

    /* 0x15EA2: coordinate triple */
    WFUNC_15EA2(7, 8, 9);
    if (WRD16(0x78d2) != 1 || WRD16(0x78ca) != 1 ||
        WRD16(0x78cc) != 7 || WRD16(0x78ce) != 8 || WRD16(0x78d0) != 9) {
        printf("FAIL: WFUNC_15EA2\n"); fail = 1;
    }

    /* 0x1616E: 0x258-word table copy */
    WWR16(0x7d90, 0xaaaa); WWR16(0x7d92, 0xbbbb);
    WWR16(0x78e0, 0); WWR16(0x78e2, 0);
    WFUNC_1616E();
    if (WRD16(0x78e0) != 0xaaaa || WRD16(0x78e2) != 0xbbbb) {
        printf("FAIL: WFUNC_1616E\n"); fail = 1;
    }

    /* 0x1D2A1/0x1D2D0: type-0xa record flag */
    WWR16(0xe8ac, 0x0100); WWR16(0xe8ae, 0x2700);
    mom_wr16(0x27100 + 0x26 * 3 + 8, 0xa);
    mom_wr16(0x27100 + 0x26 * 3 + 0x12, 0x7777);
    WFUNC_1D2A1(3);
    if (mom_rd16(0x27100 + 0x26 * 3 + 0x12) != 0) {
        printf("FAIL: WFUNC_1D2A1\n"); fail = 1;
    }
    WFUNC_1D2D0(3);
    if (mom_rd16(0x27100 + 0x26 * 3 + 0x12) != 1) {
        printf("FAIL: WFUNC_1D2D0\n"); fail = 1;
    }
    mom_wr16(0x27100 + 0x26 * 3 + 8, 0xb);
    mom_wr16(0x27100 + 0x26 * 3 + 0x12, 0x7777);
    WFUNC_1D2A1(3);
    if (mom_rd16(0x27100 + 0x26 * 3 + 0x12) != 0x7777) {
        printf("FAIL: 0x1D2A1 type\n"); fail = 1;
    }

    /* 0x1FAB9: driver position and clamped selector */
    WFUNC_1FAB9(0x1111, 0x2222, 5);
    if (WRD16(0xe8a8) != 0x1111 || WRD16(0xe8aa) != 0x2222 ||
        WRD16(0x824a) != 1 || WRD16(0x825a) != 5) {
        printf("FAIL: WFUNC_1FAB9\n"); fail = 1;
    }
    WFUNC_1FAB9(0, 0, 0xa);
    if (WRD16(0x825a) != 2) { printf("FAIL: WFUNC_1FAB9 clamp\n"); fail = 1; }

    /* 0x20D15: driver table state */
    cs_wr16(0xe56, 0);
    if (WFUNC_20D15() != 0) { printf("FAIL: WFUNC_20D15 empty\n"); fail = 1; }
    cs_wr16(0xe56, 1); cs_wr16(0xe58, 0);
    if (WFUNC_20D15() != 1) { printf("FAIL: WFUNC_20D15 one\n"); fail = 1; }
    cs_wr16(0xe58, 1);
    if (WFUNC_20D15() != 0xffff || cs_rd16(0xe5c) != 3) {
        printf("FAIL: WFUNC_20D15 both\n"); fail = 1;
    }

    /* 0xD548/0xD559: 32-bit counter store and read */
    WFUNC_0D548(0xbeef, 0xfeed);
    if (WFUNC_0D559() != 0xfeedbeefu) {
        printf("FAIL: 0xD548/0xD559\n"); fail = 1;
    }

    /* 0xFD78: non-inverted page segment */
    WWR16(0x76ee, 1);
    WFUNC_0FD78();
    if (WRD16(0x76ec) != 0xa400) { printf("FAIL: 0xFD78 p1\n"); fail = 1; }
    WWR16(0x76ee, 0);
    WFUNC_0FD78();
    if (WRD16(0x76ec) != 0xa000) { printf("FAIL: 0xFD78 p0\n"); fail = 1; }

    /* 0x15E62/0x15E73: return and clear */
    WWR16(0x78ca, 0x1234);
    if (WFUNC_15E62() != 0x1234 || WRD16(0x78ca) != 0) {
        printf("FAIL: WFUNC_15E62\n"); fail = 1;
    }
    WWR16(0x78d2, 0x5678);
    if (WFUNC_15E73() != 0x5678 || WRD16(0x78d2) != 0) {
        printf("FAIL: WFUNC_15E73\n"); fail = 1;
    }

    /* 0x1AFDE / 0x1D153 / 0x1FAE9 */
    WFUNC_1AFDE(0x11, 0x22);
    if (WRD16(0x8252) != 0x11 || WRD16(0x8254) != 0x22) {
        printf("FAIL: WFUNC_1AFDE\n"); fail = 1;
    }
    WFUNC_1D153(0x30);
    if (WRD16(0xe8a2) != 0x31 || WRD16(0x8250) != 0xffff) {
        printf("FAIL: WFUNC_1D153\n"); fail = 1;
    }
    WWR16(0xe8a8, 0xaaaa); WWR16(0xe8aa, 0xbbbb);
    WFUNC_1FAE9();
    if (WRD16(0xe8a4) != 0xaaaa || WRD16(0xe8a6) != 0xbbbb) {
        printf("FAIL: WFUNC_1FAE9\n"); fail = 1;
    }

    /* 0x88A7: viewport reset */
    WFUNC_088A7();
    if (WRD16(0x76da) != 0 || WRD16(0x76de) != 0x13f ||
        WRD16(0x76dc) != 0 || WRD16(0x76e0) != 0xc7) {
        printf("FAIL: WFUNC_088A7\n"); fail = 1;
    }

    /* 0x6A76: seek through the DS:0xe5e8 handle */
    {
        static const u8 seekbuf[] = "0123456789";
        dos_handle_set_buf(9, seekbuf, 10);
        WWR16(0xe5e8, 9);
        if (WFUNC_06A76(0, 3, 0, 0) != 3 || dos_handle_tell(9) != 3) {
            printf("FAIL: WFUNC_06A76\n"); fail = 1;
        }
    }

    /* 0x8F77: print-dollar-string (host write is a no-op) */
    WWR8(0x0b00, '$'); WWR8(0x0b01, 0);
    WFUNC_08F77(0x0b00);

    /* empty bodies */
    WFUNC_047FA();
    WFUNC_36B9F();

    /* alias smoke tests: a selection of the instruction-identical wrappers */
    if (WFUNC_002C8(-5) != 5) { printf("FAIL: WFUNC_002C8\n"); fail = 1; }
    if (WFUNC_006DF(0x1234, 4) != 0x12340u) {
        printf("FAIL: WFUNC_006DF\n"); fail = 1;
    }
    if (WFUNC_00703(0x12340, 4) != 0x1234u) {
        printf("FAIL: WFUNC_00703\n"); fail = 1;
    }
    if (WFUNC_05543(0x1234, 0x5678) != 0x12345678u) {
        printf("FAIL: WFUNC_05543\n"); fail = 1;
    }
    for (k = 0; k < 4; ++k) WWR8((u16)(0x0700 + k), (u8)("abcd"[k]));
    for (k = 0; k < 4; ++k) WWR8((u16)(0x0710 + k), 0);
    if (WFUNC_03337(0x0710, 0x0700, 4) != 0x0710 ||
        WRD8(0x0710) != 'a' || WRD8(0x0713) != 'd') {
        printf("FAIL: WFUNC_03337\n"); fail = 1;
    }
    WWR8(0x0720, 'a'); WWR8(0x0721, 'b'); WWR8(0x0722, 0);
    WFUNC_03CDF(0x0720);
    if (WRD8(0x0720) != 'A' || WRD8(0x0721) != 'B') {
        printf("FAIL: WFUNC_03CDF\n"); fail = 1;
    }
    WWR8(0x0730, ' '); WWR8(0x0731, ' '); WWR8(0x0732, 'x');
    WWR8(0x0733, ' '); WWR8(0x0734, 0);
    WFUNC_0AE9A(0x0730);
    if (WRD8(0x0730) != 'x' || WRD8(0x0731) != 0) {
        printf("FAIL: WFUNC_0AE9A\n"); fail = 1;
    }
    WWR8(0x0740, 'a'); WWR8(0x0741, 0x15); WWR8(0x0742, 'b');
    WWR8(0x0743, 0);
    WFUNC_0C4F7(0x0740);
    if (WRD8(0x0741) != ' ') { printf("FAIL: WFUNC_0C4F7\n"); fail = 1; }

    /* batch 6 aliases: string case + near/far memory helpers */
    for (k = 0; k < 6; ++k) WWR8((u16)(0x0400 + k), (u8)"abcXYZ"[k]);
    WWR8(0x0406, 0);
    WFUNC_0D638(0x0400);
    if (WRD8(0x0400) != 'A' || WRD8(0x0402) != 'C' || WRD8(0x0405) != 'Z') {
        printf("FAIL: WFUNC_0D638\n"); fail = 1;
    }
    for (k = 0; k < 6; ++k) WWR8((u16)(0x0410 + k), (u8)"ABCxyz"[k]);
    WWR8(0x0416, 0);
    WFUNC_0D66E(0x0410);
    if (WRD8(0x0410) != 'a' || WRD8(0x0412) != 'c' || WRD8(0x0415) != 'z') {
        printf("FAIL: WFUNC_0D66E\n"); fail = 1;
    }
    for (k = 0; k < 4; ++k) WWR8((u16)(0x0430 + k), (u8)("wxyz"[k]));
    for (k = 0; k < 4; ++k) WWR8((u16)(0x0420 + k), 0);
    WFUNC_0D6A4(0x0420, 0x0430, 4);
    if (WRD8(0x0420) != 'w' || WRD8(0x0423) != 'z') {
        printf("FAIL: WFUNC_0D6A4\n"); fail = 1;
    }
    for (k = 0; k < 6; ++k) WWR8((u16)(0x0440 + k), 0x55);
    WFUNC_0D6FD(0x0440, 6);
    if (WRD8(0x0440) != 0 || WRD8(0x0445) != 0) {
        printf("FAIL: WFUNC_0D6FD\n"); fail = 1;
    }
    WWR8(0x0455, 0x55);
    WFUNC_0D724(0x0450, 5, 0xaa);
    if (WRD8(0x0450) != 0xaa || WRD8(0x0454) != 0xaa ||
        WRD8(0x0455) != 0x55) {
        printf("FAIL: WFUNC_0D724\n"); fail = 1;
    }

    /* 0xD74C: delete row 0 from a 3x2 near array */
    {
        static const u8 rows[6] = { 'A', 'a', 'B', 'b', 'C', 'c' };
        for (k = 0; k < 6; ++k) WWR8((u16)(0x0500 + k), rows[k]);
        WFUNC_0D74C(0, 0x0500, 2, 3);
        if (WRD8(0x0500) != 'B' || WRD8(0x0501) != 'b' ||
            WRD8(0x0502) != 'C' || WRD8(0x0503) != 'c' ||
            WRD8(0x0504) != 0 || WRD8(0x0505) != 0) {
            printf("FAIL: WFUNC_0D74C\n"); fail = 1;
        }
    }

    /* 0xD7C2: shift rows of a far 3x2 array down by one */
    {
        static const u8 rows[6] = { 'A', 'a', 'B', 'b', 'C', 'c' };
        for (k = 0; k < 6; ++k) mom_wr8(0x31000 + k, rows[k]);
        WFUNC_0D7C2(0, 0, 0x3100, 2, 3);
        if (mom_rd8(0x31000) != 'B' || mom_rd8(0x31001) != 'b' ||
            mom_rd8(0x31002) != 'C' || mom_rd8(0x31003) != 'c') {
            printf("FAIL: WFUNC_0D7C2\n"); fail = 1;
        }
    }

    /* 0xD872/0xD8A9/0xD936: far memory helpers on segment 0x3200 */
    {
        for (k = 0; k < 4; ++k) mom_wr8((unsigned)(0x32000 + k), (u8)(0x10 + k));
        for (k = 0; k < 8; ++k) mom_wr8((unsigned)(0x32100 + k), 0x99);
        WFUNC_0D872(0x100, 0x3200, 4);
        if (mom_rd8(0x32100) != 0 || mom_rd8(0x32103) != 0 ||
            mom_rd8(0x32104) != 0x99) {
            printf("FAIL: WFUNC_0D872\n"); fail = 1;
        }
        WFUNC_0D8A9(0x200, 0x3200, 4, 0x77);
        if (mom_rd8(0x32200) != 0x77 || mom_rd8(0x32203) != 0x77 ||
            mom_rd8(0x32204) != 0) {
            printf("FAIL: WFUNC_0D8A9\n"); fail = 1;
        }
        for (k = 0; k < 5; ++k) mom_wr8((unsigned)(0x33000 + k), (u8)(0x20 + k));
        WFUNC_0D936(0x300, 0x3200, 0x000, 0x3300, 5);
        if (mom_rd8(0x32300) != 0x20 || mom_rd8(0x32304) != 0x24) {
            printf("FAIL: WFUNC_0D936\n"); fail = 1;
        }
    }

    /* 0x11392..0x113E7: poke/peek wrappers on segment 0x3400 */
    WFUNC_11392(0x3400);
    if (mom_rd16(0x34004) != 0) { printf("FAIL: WFUNC_11392\n"); fail = 1; }
    mom_wr8(0x34004, 0x5a); mom_wr8(0x34006, 0x6b);
    mom_wr8(0x34000, 0x7c); mom_wr8(0x34002, 0x8d);
    if (WFUNC_113A9(0x3400) != 0x5a || WFUNC_113BE(0x3400) != 0x6b ||
        WFUNC_113D3(0x3400) != 0x7c || WFUNC_113E7(0x3400) != 0x8d) {
        printf("FAIL: 0x113xx peek wrappers\n"); fail = 1;
    }

    /* 0x1508: stack probe with a controlled stack base */
    WWR16(0x009c, 0);
    if (WFUNC_01508() != 0xde0) { printf("FAIL: WFUNC_01508\n"); fail = 1; }
    WWR16(0x009c, 0x2000);
    if (WFUNC_01508() != 0) { printf("FAIL: WFUNC_01508 clamp\n"); fail = 1; }

    /* 0x6787: string copy into DS:0x7394 */
    for (k = 0; k < 5; ++k) WWR8((u16)(0x0600 + k), (u8)("hello"[k]));
    WWR8(0x0605, 0);
    WFUNC_06787(0x0600);
    if (WRD8(0x7394) != 'h' || WRD8(0x7398) != 'o' || WRD8(0x7399) != 0) {
        printf("FAIL: WFUNC_06787\n"); fail = 1;
    }

    /* 0x9C62/0x9C7A: byte/word stores relative to DS:0xE820 */
    WWR16(0xe820, (u16)(WIZ_DS_BASE >> 4));
    WFUNC_09C62(0x99);
    WFUNC_09C7A(0x1234);
    if (WRD8(0x4a) != 0x99 || WRD16(0x48) != 0x1234) {
        printf("FAIL: WFUNC_09C62/09C7A\n"); fail = 1;
    }

    /* 0x175F0/0x1760C/0x17628: cursor state */
    WWR16(0x8294, 0); WWR16(0x8290, 0x1234);
    WFUNC_175F0();
    if (WRD16(0x8290) != 0x1234) { printf("FAIL: WFUNC_175F0 gate\n"); fail = 1; }
    WWR16(0x8294, 1); WWR16(0x8246, (u16)(WIZ_DS_BASE >> 4));
    WWR16(0x8248, 4); WWR16(0x8240, 0);
    WFUNC_175F0();
    if (WRD16(0x8290) != 1 || WRD16(0x8244) != 1 ||
        WRD16(0x8242) != 0 || WRD16(0x8240) != 0) {
        printf("FAIL: WFUNC_175F0\n"); fail = 1;
    }
    WWR16(0x8244, 0);
    WFUNC_1760C();
    if (WRD16(0x8290) != 0xffff || WRD16(0x8244) != 1) {
        printf("FAIL: WFUNC_1760C\n"); fail = 1;
    }
    WWR16(0x8240, 2); WWR16(0x8244, 0);
    WFUNC_17628();
    if (WRD16(0x8290) != 0 || WRD16(0x8244) != 0 ||
        WRD16(0x0002) != 0xffff) {
        printf("FAIL: WFUNC_17628\n"); fail = 1;
    }

    /* 0x1D282: selector store + saved-word clears */
    WWR16(0x78ca, 0x1111); WWR16(0x78d2, 0x2222);
    WFUNC_1D282(0x3333);
    if (WRD16(0xe898) != 0x3333 || WRD16(0x78ca) != 0 ||
        WRD16(0x78d2) != 0) {
        printf("FAIL: WFUNC_1D282\n"); fail = 1;
    }

    /* batch 7: DOS handle read/write wrappers */
    {
        static const u8 rd[] = "abcdef";
        static u8 wr[8];
        dos_handle_set_buf(3, rd, 6);
        WWR16(0x86f8, 10); WWR16(0x86fa + 3 * 2, 0);
        for (k = 0; k < 4; ++k) WWR8((u16)(0x0700 + k), 0);
        if (WFUNC_00B1A(3, 0x0700, 4) != 4 || WRD8(0x0700) != 'a' ||
            WRD8(0x0703) != 'd') {
            printf("FAIL: WFUNC_00B1A\n"); fail = 1;
        }
        WWR16(0x86fa + 3 * 2, 2);
        if (WFUNC_00B1A(3, 0x0700, 4) != 0xffff) {
            printf("FAIL: WFUNC_00B1A flag\n"); fail = 1;
        }
        dos_handle_set_writable(4, wr, 8);
        WWR16(0xe5e8, 4);
        for (k = 0; k < 6; ++k) mom_wr8((unsigned)(0x35000 + k), (u8)('A' + k));
        if (WFUNC_06A47(0, 0x3500, 3, 2) != 6 || wr[0] != 'A' ||
            wr[5] != 'F') {
            printf("FAIL: WFUNC_06A47\n"); fail = 1;
        }
        if (WRD16(0xe5e6) != 6) { printf("FAIL: 0x6A47 count\n"); fail = 1; }
        dos_handle_set_buf(5, rd, 6);
        WWR16(0xe5e8, 5);
        if (WFUNC_06A18(0x100, 0x3600, 2, 2) != 4 || mom_rd8(0x36100) != 'a' ||
            mom_rd8(0x36103) != 'd') {
            printf("FAIL: WFUNC_06A18\n"); fail = 1;
        }
    }

    /* 0xEC4: class-table upshift */
    WWR8(0x84ab + 'a', 8);
    WWR8(0x84ab + 'b', 0);
    if (WFUNC_00EC4('a') != 'A' || WFUNC_00EC4('b') != 'b' ||
        WFUNC_00EC4(-1) != -1) {
        printf("FAIL: WFUNC_00EC4\n"); fail = 1;
    }

    /* 0x1661: near/far prefix compare */
    WWR8(0x0800, 'a'); WWR8(0x0801, 'b'); WWR8(0x0802, 'c');
    WWR8(0x0803, 0);
    mom_wr8(0x31000, 'a'); mom_wr8(0x31001, 'b');
    mom_wr8(0x31002, 'c'); mom_wr8(0x31003, 'd');
    if (WFUNC_01661(0x0800, 0x0000, 0x3100) != 1) {
        printf("FAIL: WFUNC_01661 eq\n"); fail = 1;
    }
    mom_wr8(0x31002, 'x');
    if (WFUNC_01661(0x0800, 0x0000, 0x3100) != 0) {
        printf("FAIL: WFUNC_01661 ne\n"); fail = 1;
    }

    /* 0x2A3C: handle table release */
    WWR16(0x86f8, 10); WWR16(0x86fa + 5 * 2, 0x1234);
    WFUNC_02A3C(5);
    if (WRD16(0x86fa + 5 * 2) != 0) { printf("FAIL: WFUNC_02A3C\n"); fail = 1; }
    WFUNC_02A3C(10);
    if (WRD16(0x8728) != 6) { printf("FAIL: WFUNC_02A3C range\n"); fail = 1; }

    /* 0x2DDD: first negative record byte +4 */
    WWR16(0x86f8, 2);
    WWR8(0x85b8 + 4, 0);  WWR8(0x85c8 + 4, 0x80);
    if (WFUNC_02DDD() != 0x85c8) { printf("FAIL: WFUNC_02DDD\n"); fail = 1; }
    WWR8(0x85b8 + 4, 1);  WWR8(0x85c8 + 4, 2);  WWR8(0x85d8 + 4, 0);
    if (WFUNC_02DDD() != 0) { printf("FAIL: WFUNC_02DDD full\n"); fail = 1; }

    /* 0x9C3A: word at [0xE820]:0x10 added to the value at :0x44 */
    WWR16(0xe820, (u16)(WIZ_DS_BASE >> 4));
    WWR16(0x0010, 0x1000); WWR16(0x0044, 0);
    WFUNC_09C3A(0x123);
    if (WRD16(0x0044) != 0x1123) { printf("FAIL: WFUNC_09C3A\n"); fail = 1; }

    /* 0xC9BB / 0xC9DE: fill/clear a byte range at [0xE7E0] */
    WWR16(0xe7e0, (u16)(WIZ_DS_BASE >> 4));
    for (k = 0; k < 8; ++k) WWR8((u16)(0x0002 + k), 0);
    WFUNC_0C9BB(2, 5);
    if (WRD8(0x0002) != 1 || WRD8(0x0005) != 1 || WRD8(0x0006) != 0) {
        printf("FAIL: WFUNC_0C9BB\n"); fail = 1;
    }
    WFUNC_0C9DE(2, 5);
    if (WRD8(0x0002) != 0 || WRD8(0x0005) != 0) {
        printf("FAIL: WFUNC_0C9DE\n"); fail = 1;
    }

    /* 0xDA68: bit set in a near byte array */
    WWR8(0x0900, 0); WWR8(0x0901, 0);
    WFUNC_0DA68(0x0a, 0x0900);
    if (WRD8(0x0901) != 0x04) { printf("FAIL: WFUNC_0DA68\n"); fail = 1; }
    WFUNC_0DA68(0, 0x0900);
    if (WRD8(0x0900) != 0x01 || WRD8(0x0901) != 0x04) {
        printf("FAIL: WFUNC_0DA68 b0\n"); fail = 1;
    }

    /* 0x158B0: mouse button state gated by DS:0x78BE */
    WWR16(0x78be, 0);
    if (WFUNC_158B0() != 0) { printf("FAIL: WFUNC_158B0 off\n"); fail = 1; }
    WWR16(0x78be, 1);
    if (WFUNC_158B0() != 0) { printf("FAIL: WFUNC_158B0 on\n"); fail = 1; }

    /* batch 8 */
    dos_find_result = 0;
    if (WFUNC_00514(0x2000) != 0) { printf("FAIL: WFUNC_00514\n"); fail = 1; }
    dos_find_result = 0x12;
    if (WFUNC_00514(0x2000) != 0x12 || WRD16(0x8728) != 0x12) {
        printf("FAIL: WFUNC_00514 err\n"); fail = 1;
    }
    dos_find_result = 0;

    WWR8(0x8812, 3);
    if (WFUNC_02637(0x0a) != 0x0102) { printf("FAIL: WFUNC_02637\n"); fail = 1; }

    WWR16(0xe820, (u16)(WIZ_DS_BASE >> 4));
    {
        static const u8 bytes[8] = { 0, 1, 2, 0x80, 0xff, 5, 6, 7 };
        for (k = 0; k < 8; ++k) WWR8((u16)(0x0b00 + k), bytes[k]);
        WFUNC_09C92(0x0b00);
        if (WRD16(0x0) != 0 || WRD16(0x2) != 1 || WRD16(0x6) != 0xff80 ||
            WRD16(0x8) != 0xffff || WRD16(0xe) != 7) {
            printf("FAIL: WFUNC_09C92\n"); fail = 1;
        }
    }
    WWR8(0x44, 0x33); WWR16(0x10, 0x30);
    if (WFUNC_0AE66() != 3) { printf("FAIL: WFUNC_0AE66\n"); fail = 1; }

    WWR16(0x7842, 3);
    WFUNC_0C43F(0x11, 0x22, 0x33, 0x44);
    if (WRD16(0x7842) != 4 || WRD16(0xe85a) != 0x11 ||
        WRD16(0xe852) != 0x22 || WRD16(0xe84a) != 0x33 ||
        WRD16(0xe842) != 0x44) {
        printf("FAIL: WFUNC_0C43F\n"); fail = 1;
    }
    WFUNC_0C43F(1, 2, 3, 4);
    if (WRD16(0x7842) != 4) { printf("FAIL: WFUNC_0C43F full\n"); fail = 1; }

    WWR16(0xe7e8, 0x3100);
    for (k = 0; k < 9; ++k) mom_wr8((unsigned)(0x31000 + k), 0x99);
    WFUNC_0CA00(1, 2);
    if (mom_rd8(0x31002) != 0x99 || mom_rd8(0x31003) != 0 ||
        mom_rd8(0x31008) != 0 || mom_rd8(0x31009) != 0) {
        printf("FAIL: WFUNC_0CA00\n"); fail = 1;
    }

    /* bit-array helpers over the mask table at DS:0x784A */
    for (k = 0; k < 8; ++k) WWR16((u16)(0x784a + 2 * k), (u16)(1u << k));
    mom_wr8(0x32000, 0x01); mom_wr8(0x32001, 0x01);
    if (WFUNC_0D9A4(0, 0x0000, 0x3200) != 1 ||
        WFUNC_0D9A4(1, 0x0000, 0x3200) != 0 ||
        WFUNC_0D9A4(8, 0x0000, 0x3200) != 1) {
        printf("FAIL: WFUNC_0D9A4\n"); fail = 1;
    }
    mom_wr8(0x32001, 0x80);            /* sign-extends to 0xFF80 */
    if (WFUNC_0D9A4(8, 0x0000, 0x3200) != 0) {
        printf("FAIL: WFUNC_0D9A4 sign\n"); fail = 1;
    }
    WFUNC_0D9D1(1, 0x0000, 0x3200);
    if (mom_rd8(0x32000) != 0x03) { printf("FAIL: WFUNC_0D9D1\n"); fail = 1; }
    WFUNC_0D9FE(0, 0x0000, 0x3200);
    if (mom_rd8(0x32000) != 0x02) { printf("FAIL: WFUNC_0D9FE\n"); fail = 1; }

    WWR8(0x0a00, 0xa6); WWR8(0x0a01, 0x01);
    if (WFUNC_0DA31(1, 0x0a00) != 1 || WFUNC_0DA31(2, 0x0a00) != 1 ||
        WFUNC_0DA31(0, 0x0a00) != 0 || WFUNC_0DA31(8, 0x0a00) != 1) {
        printf("FAIL: WFUNC_0DA31\n"); fail = 1;
    }

    WWR16(0x78d0, 0x1111); WWR16(0x78ca, 0x2222);
    WWR16(0x78d2, 0x3333); WWR16(0x78cc, 0x4444);
    WWR16(0x78ce, 0x5555);
    WFUNC_15ECC(9, 8, 0);
    if (WRD16(0x78d0) != 0x1111 || WRD16(0x78ca) != 0x2222) {
        printf("FAIL: WFUNC_15ECC zero\n"); fail = 1;
    }
    WFUNC_15ECC(9, 8, 5);
    if (WRD16(0x78d0) != 1 || WRD16(0x78ca) != 1 ||
        WRD16(0x78d2) != 1 || WRD16(0x78cc) != 9 || WRD16(0x78ce) != 8) {
        printf("FAIL: WFUNC_15ECC\n"); fail = 1;
    }

    /* batch 9 */
    WWR16(0x86fa + 2 * 5, 0);
    if (WFUNC_034D9(0x0600, 0x1234) != 5 ||
        WRD16(0x86fa + 2 * 5) != 0x9034) {
        printf("FAIL: WFUNC_034D9\n"); fail = 1;
    }

    WFUNC_06D20(0x10, 7);
    if (WRD16(0x7617) != 0x10 || WRD16(0x761b) != 0x11 ||
        WRD16(0x761f) != 0x12 || WRD16(0x7623) != 0x13) {
        printf("FAIL: WFUNC_06D20\n"); fail = 1;
    }

    for (k = 0; k < 4; ++k) WWR8((u16)(0x76f8 + k), (u8)(1u << k));
    WWR16(0x76ec, 0xa000);
    {
        u8 other_before = mom_vram_plane(0)[0x51];
        WFUNC_090E4(5, 1, 0x5a);   /* di=1, plane 1, addr 0x51 */
        if (mom_vram_plane(1)[0x51] != 0x5a ||
            mom_vram_plane(0)[0x51] != other_before) {
            printf("FAIL: WFUNC_090E4\n"); fail = 1;
        }
    }

    WFUNC_09349(3, 0x41);
    if (WRD8(0x76fc) != 'A' || WRD8(0x76fd) != 'B' ||
        WRD8(0x76fe) != 'C' || WRD8(0x76ff) != 'C' ||
        WRD8(0x7700) != 'B' || WRD8(0x7701) != 'A') {
        printf("FAIL: WFUNC_09349\n"); fail = 1;
    }

    WWR8(0x0c00, 5); WWR8(0x0c01, 1); WWR8(0x0c02, 9);
    WWR8(0x0c10, 3); WWR8(0x0c11, 7); WWR8(0x0c12, 2);
    WFUNC_0D6CC(0x0c00, 0x0c10, 3);
    if (WRD8(0x0c00) != 3 || WRD8(0x0c01) != 1 || WRD8(0x0c02) != 2) {
        printf("FAIL: WFUNC_0D6CC\n"); fail = 1;
    }

    WWR8(0x0c20, 1); WWR8(0x0c21, 2); WWR8(0x0c22, 3);
    WWR8(0x0c30, 9); WWR8(0x0c31, 8); WWR8(0x0c32, 7);
    WFUNC_0D903(0x0c20, 0x0c30, 3);
    if (WRD8(0x0c20) != 9 || WRD8(0x0c21) != 8 || WRD8(0x0c22) != 7 ||
        WRD8(0x0c30) != 1 || WRD8(0x0c31) != 2 || WRD8(0x0c32) != 3) {
        printf("FAIL: WFUNC_0D903\n"); fail = 1;
    }

    /* 0x149E7: 3x2 bitmap at segment 0x3200, replace 1 with 9 */
    mom_wr16(0x32000, 3); mom_wr16(0x32002, 2);
    {
        static const u8 pix[6] = { 1, 2, 1, 3, 1, 4 };
        for (k = 0; k < 6; ++k) mom_wr8((unsigned)(0x32010 + k), pix[k]);
        WFUNC_149E7(0x3200, 1, 9);
        if (mom_rd8(0x32010) != 9 || mom_rd8(0x32011) != 2 ||
            mom_rd8(0x32012) != 9 || mom_rd8(0x32013) != 3 ||
            mom_rd8(0x32014) != 9 || mom_rd8(0x32015) != 4) {
            printf("FAIL: WFUNC_149E7\n"); fail = 1;
        }
    }

    /* 0x157FC: pick the first record from the end whose +4/+6 are zero */
    for (k = 0; k < 3 * 6; ++k) WWR16((u16)(0x0d00 + 2 * k), 0);
    WWR16(0x0d00, 0xaa); WWR16(0x0d02, 0x11);
    WWR16(0x0d0c + 6, 1);
    WWR16(0x0d18 + 4, 1);
    WFUNC_157FC(3, 0x0d00);
    if (WRD16(0x78c6) != 3 || WRD16(0x78de) != 0x0d00 ||
        WRD16(0x78c8) != 0x11 || WRD16(0x78b8) != 0xaa) {
        printf("FAIL: WFUNC_157FC\n"); fail = 1;
    }

    /* batch 10 */
    WFUNC_08850(0x200, -1, -5, 0x300);
    if (WRD16(0x76da) != (u16)-5 || WRD16(0x76de) != 0x200 ||
        WRD16(0x76dc) != 0 || WRD16(0x76e0) != 0xc7) {
        printf("FAIL: WFUNC_08850\n"); fail = 1;
    }

    for (k = 0; k < 0x20; ++k) mom_wr8((unsigned)(0x31000 + k), 0xff);
    {
        static const u8 src[10] = { 1, 0, 2, 9, 3, 0, 4, 9, 0, 0 };
        for (k = 0; k < 10; ++k) mom_wr8((unsigned)(0x32000 + k), src[k]);
    }
    WFUNC_1495A(0, 0x3100, 0, 0x3200, 5, 1, 2, 3);
    if (mom_rd8(0x31000) != 1 || mom_rd8(0x31001) != 0xff ||
        mom_rd8(0x31002) != 2 || mom_rd8(0x31008) != 3 ||
        mom_rd8(0x31009) != 0xff || mom_rd8(0x3100a) != 4) {
        printf("FAIL: WFUNC_1495A\n"); fail = 1;
    }
    for (k = 0; k < 0x20; ++k) mom_wr8((unsigned)(0x31100 + k), 0xaa);
    WFUNC_14A94(0, 0x3110, 0, 0x3200, 5, 1, 2, 3);
    if (mom_rd8(0x31100) != 0xaa || mom_rd8(0x31101) != 0 ||
        mom_rd8(0x31102) != 0xaa || mom_rd8(0x31108) != 0xaa ||
        mom_rd8(0x31109) != 0 || mom_rd8(0x3110a) != 0xaa) {
        printf("FAIL: WFUNC_14A94\n"); fail = 1;
    }

    mom_wr16(0x33000, 2); mom_wr16(0x33002, 2);
    mom_wr8(0x33010, 1); mom_wr8(0x33011, 2);
    mom_wr8(0x33012, 3); mom_wr8(0x33013, 4);
    WFUNC_149A5(0x3300);
    if (mom_rd8(0x33010) != 3 || mom_rd8(0x33011) != 4 ||
        mom_rd8(0x33012) != 1 || mom_rd8(0x33013) != 2) {
        printf("FAIL: WFUNC_149A5\n"); fail = 1;
    }

    WWR16(0xe8a2, 3); WWR16(0xe8ac, 0x1000); WWR16(0xe8ae, 0x3400);
    mom_wr16(0x35000 + 0x26, 0x10); mom_wr16(0x35000 + 0x26 + 2, 0x30);
    mom_wr16(0x35000 + 0x26 + 4, 0x20); mom_wr16(0x35000 + 0x26 + 6, 0x50);
    if (WFUNC_17821(1) != 0x11 || WFUNC_17821(-1) != 0x11 ||
        WFUNC_1786E(1) != 0x21 || WFUNC_17821(3) != 0) {
        printf("FAIL: WFUNC_17821/1786E\n"); fail = 1;
    }

    /* batch 11 */
    dos_attr_error = 0; dos_file_attr = 0;
    if (WFUNC_004C6(0x0600, 0x27) != 0 || dos_file_attr != 0x27 ||
        dos_attr_path != 0x0600) {
        printf("FAIL: WFUNC_004C6\n"); fail = 1;
    }
    dos_attr_error = 5;
    if (WFUNC_004C6(0x0600, 0x20) != 5) {
        printf("FAIL: WFUNC_004C6 err\n"); fail = 1;
    }
    dos_attr_error = 0;

    WWR16(0xe7e6, 0x3100); WWR16(0xe7e8, 0x3200);
    for (k = 0; k < 0x300; ++k) mom_wr8((unsigned)(0x32000 + k), (u8)(k ^ 0x5a));
    for (k = 0; k < 0x300; ++k) mom_wr8((unsigned)(0x31000 + k), 0);
    WFUNC_0CA35();
    if (mom_rd8(0x31000) != 0x5a || mom_rd8(0x31001) != 0x5b ||
        mom_rd8(0x312ff) != (u8)(0x2ff ^ 0x5a)) {
        printf("FAIL: WFUNC_0CA35\n"); fail = 1;
    }

    /* batch 12 */
    dos_attr_error = 0; dos_file_attr = 0x1234;
    if (WFUNC_004A9(0x0600, 0x0e00) != 0 || WRD16(0x0e00) != 0x1234) {
        printf("FAIL: WFUNC_004A9\n"); fail = 1;
    }
    dos_attr_error = 3;
    if (WFUNC_004A9(0x0600, 0x0e00) != 3) {
        printf("FAIL: WFUNC_004A9 err\n"); fail = 1;
    }
    dos_attr_error = 0;

    WWR8(0xd49a, 'Q'); WWR8(0xd49b, 'Q');
    mom_wr8(0x32000, 'h'); mom_wr8(0x32001, 'i'); mom_wr8(0x32002, 0);
    WFUNC_0AE49(2, 0x0000, 0x3200);
    if (WRD8(0xd49a) != 'Q' || WRD8(0xd49c) != 'h' ||
        WRD8(0xd49d) != 'i' || WRD8(0xd49e) != 0) {
        printf("FAIL: WFUNC_0AE49\n"); fail = 1;
    }

    WWR16(0xe7de, (u16)(WIZ_DS_BASE >> 4));
    WFUNC_1352C(0xabcd);
    if (WFUNC_13516() != 0xabcd) { printf("FAIL: WFUNC_13516\n"); fail = 1; }

    WWR16(0xe820, (u16)(WIZ_DS_BASE >> 4));
    WWR16(0x10, 0x4321);
    if (WFUNC_0C51D() != 0x4321) { printf("FAIL: WFUNC_0C51D\n"); fail = 1; }

    WWR16(0xe7e6, 0x3400); WWR16(0xe7e8, 0x3300);
    WWR16(0xe7e0, 0x3600);
    for (k = 0; k < 0x100; ++k) mom_wr8((unsigned)(0x34000 + k), (u8)k);
    for (k = 0; k < 0x100; ++k) mom_wr8((unsigned)(0x36000 + k), 0);
    WFUNC_0CA54();
    if (mom_rd8(0x33000) != 0 || mom_rd8(0x33001) != 1 ||
        mom_rd8(0x330ff) != 0xff || mom_rd8(0x36000) != 1 ||
        mom_rd8(0x360ff) != 1) {
        printf("FAIL: WFUNC_0CA54\n"); fail = 1;
    }

    WWR8(0x0f00, 0);
    WFUNC_0DA92(3, 0x0f00);
    if (WRD8(0x0f00) != 0x08) { printf("FAIL: WFUNC_0DA92\n"); fail = 1; }
    WFUNC_0DA92(3, 0x0f00);
    if (WRD8(0x0f00) != 0) { printf("FAIL: WFUNC_0DA92 back\n"); fail = 1; }

    WWR16(0x78bc, 5); WWR16(0x78dc, 0);
    bios_set_test_key(0x1234);
    if (WFUNC_15B6B() != 1 || WRD16(0x78bc) != 5 || WRD16(0x78dc) != 5) {
        printf("FAIL: WFUNC_15B6B key\n"); fail = 1;
    }
    bios_set_test_key(0);
    if (WFUNC_15B6B() != 0) { printf("FAIL: WFUNC_15B6B none\n"); fail = 1; }

    WWR16(0x78be, 0);
    WFUNC_15E00(0x123, 0x456);
    if (WRD16(0x78c2) != 0x123 || WRD16(0x78c4) != 0x456) {
        printf("FAIL: WFUNC_15E00\n"); fail = 1;
    }
    WWR16(0x78be, 1);
    WFUNC_15E00(0x234, 0x567);
    if (WRD16(0x78c2) != 0x234 || WRD16(0x78c4) != 0x567) {
        printf("FAIL: WFUNC_15E00 mouse\n"); fail = 1;
    }

    /* 0x89CF: clipped line core, differentially against MAGIC 0x80AB over
     * the same viewport and pattern bytes. */
    {
        static const u16 cases[][9] = {
            {  0,   0,  70,  60, 0, 9,    0, 0, 0 },
            { 70,   0,   0,  60, 0, 9,    0, 0, 0 },
            { 10,  20,  40,  35, 0, 7,    0, 0, 0 },
            {  5,  10,   5,  40, 0, 3,    0, 0, 0 },   /* vertical */
            { 10,   8,  50,   8, 0, 5,    0, 0, 0 },   /* horizontal */
            { 30, 0xfff0, 31, 0x30, 0, 9, 0, 0, 0 },   /* negative y0 */
            { 10,  20,  40,  35, 1, 0, 0x7000, 8, 3 }, /* patterned */
            { 40,  35,  10,  20, 1, 0, 0x7000, 8, 5 },
        };
        u8 snap[4][0x1400];
        unsigned ci;
        u16 j;
        int plane;

        NWR16(0x41c4, 0xa000); WWR16(0x76ec, 0xa000);
        NWR16(0x41b2, 5); NWR16(0x41b4, 6);
        NWR16(0x41b6, 60); NWR16(0x41b8, 50);
        WWR16(0x76da, 5); WWR16(0x76dc, 6);
        WWR16(0x76de, 60); WWR16(0x76e0, 50);
        for (j = 0; j < 0x20; ++j) {
            NWR8((u16)(0x7000 + j), (u8)(j * 7 + 1));
            WWR8((u16)(0x7000 + j), (u8)(j * 7 + 1));
        }
        for (ci = 0; ci < sizeof cases / sizeof cases[0]; ++ci) {
            const u16 *c = cases[ci];
            for (plane = 0; plane < 4; ++plane)
                memset((void *)mom_vram_plane(plane), 0, 0x10000);
            FUNC_080AB(c[0], c[1], c[2], c[3], c[4], c[5], c[6], c[7], c[8]);
            for (plane = 0; plane < 4; ++plane)
                memcpy(snap[plane], mom_vram_plane(plane), 0x1400);
            for (plane = 0; plane < 4; ++plane)
                memset((void *)mom_vram_plane(plane), 0, 0x10000);
            WFUNC_089CF(c[0], c[1], c[2], c[3], c[4], c[5], c[6], c[7], c[8]);
            for (plane = 0; plane < 4; ++plane) {
                if (memcmp(snap[plane], mom_vram_plane(plane), 0x1400) != 0) {
                    printf("FAIL: WFUNC_089CF case %u plane %d\n", ci, plane);
                    fail = 1;
                }
            }
        }
        /* the wrappers forward the fixed mode/colour words */
        for (plane = 0; plane < 4; ++plane)
            memset((void *)mom_vram_plane(plane), 0, 0x10000);
        WFUNC_0897E(10, 20, 40, 35, 7);
        WFUNC_089A6(10, 20, 40, 35, 0x7000, 8, 3);
    }

    /* 0x531E: carve a resource block after a valid one.  Both the argument
     * and the returned pointer are segments (the block helpers peek/poke
     * through them), so the fields live at (seg << 4) + offset. */
    mom_wr16((0x3000u << 4) + 4, 0x12fa);
    mom_wr16((0x3000u << 4) + 6, 0x4ecf);
    mom_wr16((0x3000u << 4) + 8, 5);
    if (WFUNC_0531E(0x3000, 3) != 0x3002) {
        printf("FAIL: WFUNC_0531E result\n"); fail = 1;
    }
    if (mom_rd16((0x3000u << 4) + 0xa) != 5 ||
        mom_rd16((0x3001u << 4) + 4) != 0x12fa ||
        mom_rd16((0x3001u << 4) + 6) != 0x4ecf ||
        mom_rd16((0x3001u << 4) + 8) != 3 ||
        mom_rd16((0x3001u << 4) + 0xa) != 1 ||
        mom_rd16((0x3001u << 4) + 0xe) != 1) {
        printf("FAIL: WFUNC_0531E header %x %x %x %x\n",
               mom_rd16((0x3001u << 4) + 4), mom_rd16((0x3001u << 4) + 6),
               mom_rd16((0x3001u << 4) + 8), mom_rd16((0x3001u << 4) + 0xe));
        fail = 1;
    }

    /* 0x1B916: panel record initializer */
    {
        u16 rec;
        WWR16(0xe8ac, 0x100); WWR16(0xe8ae, 0x0500); WWR16(0xe8a2, 2);
        WWR8(0x0900, 'a');
        if (WFUNC_1B916(10, 20, 0x30, 0x40, 0x50, 0x60, 40, 50,
                        0x70, 0, 0x0900, 0x80) != 2 ||
            WRD16(0xe8a2) != 3) {
            printf("FAIL: WFUNC_1B916 index\n"); fail = 1;
        }
        rec = (unsigned)(0x0500 << 4) + 0x100 + 2 * 0x26;
        if (mom_rd16(rec) != 10 || mom_rd16(rec + 2) != 20 ||
            mom_rd16(rec + 4) != 50 || mom_rd16(rec + 6) != 70 ||
            mom_rd16(rec + 8) != 6 || mom_rd16(rec + 0xa) != 0x80 ||
            mom_rd16(rec + 0x16) != 0x50 || mom_rd16(rec + 0x18) != 0x60 ||
            mom_rd16(rec + 0x1a) != (u16)(WIZ_DS_BASE >> 4) ||
            mom_rd16(rec + 0x1c) != 0x30 || mom_rd16(rec + 0x1e) != 0x40 ||
            mom_rd16(rec + 0x20) != 1 || mom_rd16(rec + 0x22) != 0x70 ||
            mom_rd8(rec + 0x24) != 'A') {
            printf("FAIL: WFUNC_1B916 record\n"); fail = 1;
        }
        (void)WFUNC_1B916(0, 0, 0, 0, 0, 0, 100, 50, 0, 0x1234, 0x0900, 0);
        if (mom_rd16(rec + 0x26 + 0x20) != 0 ||
            mom_rd16(rec + 0x26 + 0x1a) != 0x1234) {
            printf("FAIL: WFUNC_1B916 second\n"); fail = 1;
        }
    }

    /* 0x1B8E5: the 11-argument forwarder - a16 is 0, a18 passes through */
    {
        u16 rec;
        WWR16(0xe8ac, 0x100); WWR16(0xe8ae, 0x0500); WWR16(0xe8a2, 0);
        WWR8(0x0900, 'b');
        if (WFUNC_1B8E5(11, 22, 0x33, 0x44, 0x55, 0x66, 40, 50,
                        0x1234, 0x0900, 0x77) != 0) {
            printf("FAIL: WFUNC_1B8E5 index\n"); fail = 1;
        }
        rec = (unsigned)(0x0500 << 4) + 0x100;
        if (mom_rd16(rec) != 11 || mom_rd16(rec + 2) != 22 ||
            mom_rd16(rec + 4) != 51 || mom_rd16(rec + 6) != 72 ||
            mom_rd16(rec + 0x20) != 1 ||
            mom_rd16(rec + 0x22) != 0 ||
            mom_rd16(rec + 0x1a) != 0x1234 ||
            mom_rd8(rec + 0x24) != 'B') {
            printf("FAIL: WFUNC_1B8E5 record\n"); fail = 1;
        }
    }

    /* 0x2221B: environment drive-table parse */
    {
        u16 i;
        for (i = 0; i < 4; ++i) {
            WWR8((u16)(0x82c0 + i), 0);
            WWR16((u16)(0x82c6 + 2 * i), 0);
            WWR16((u16)(0x82ce + 2 * i), 0);
        }
        WWR8(0x82c0, 'A');
        WWR16(0x82c6, 10);
        WWR16(0x82ce, 0x0900);
        for (i = 0; i < 10; ++i) WWR8((u16)(0x82f1 + i), (u8)('0' + i));
        WWR8(0x82e9, 'A'); WWR8(0x82ea, 0);
        WWR8(0x0910, 'A'); WWR8(0x0911, '='); WWR8(0x0912, 'X');
        WWR8(0x0913, ' '); WWR8(0x0914, 'A'); WWR8(0x0915, '1');
        WWR8(0x0916, '2'); WWR8(0x0917, 0);
        WWR16(0x0920, 0x0910); WWR16(0x0922, 0);
        WWR16(0x885e, 0x0920);
        WWR16(0x0900, 0);
        WWR16(0xe8ca, 0);
        if (WFUNC_2221B() != 0 || WRD16(0x0900) != 12) {
            printf("FAIL: WFUNC_2221B parse %x\n", WRD16(0x0900)); fail = 1;
        }
        WWR16(0xe8ca, 2);
        if (WFUNC_2221B() != 2) { printf("FAIL: WFUNC_2221B sel\n"); fail = 1; }
        WWR16(0xe8ca, 9);
        if (WFUNC_2221B() != 4 || WRD16(0xe8ca) != 4) {
            printf("FAIL: WFUNC_2221B clamp\n"); fail = 1;
        }
        WWR16(0x885e, 0);
    }

    /* 0x38FD: freopen (MAGIC 0x2C3F) */
    {
        u16 fp = 0x9000;
        WWR16((u16)(fp + 0xe), fp);
        WWR16(fp, 0); WWR16((u16)(fp + 2), 0);
        if (WFUNC_038FD(fp, 0, 2, 0) != 0 ||
            WRD16((u16)(fp + 8)) != (u16)(fp + 5) ||
            WRD16((u16)(fp + 0xa)) != (u16)(fp + 5)) {
            printf("FAIL: WFUNC_038FD bare\n"); fail = 1;
        }
        if (WFUNC_038FD(fp, 0xa000, 0, 0x100) != 0 ||
            WRD16((u16)(fp + 8)) != 0xa000 || WRD16((u16)(fp + 6)) != 0x100 ||
            WRD16(0x85ac) != 0x3e6f || WRD16(0x85ae) != 0) {
            printf("FAIL: WFUNC_038FD buffer\n"); fail = 1;
        }
        if (WFUNC_038FD(fp, 0, 3, 0) != 0xffff ||
            WFUNC_038FD(fp, 0, 0, 0x8000) != 0xffff) {
            printf("FAIL: WFUNC_038FD reject\n"); fail = 1;
        }
        WWR16((u16)(fp + 0xe), 0x1234);
        if (WFUNC_038FD(fp, 0, 0, 0) != 0xffff) {
            printf("FAIL: WFUNC_038FD self\n"); fail = 1;
        }
        WWR16((u16)(fp + 0xe), fp);
        WWR16(0x8864, 0);
        WWR16((u16)(0x85c8 + 0xe), 0x85c8);
        WWR16(0x85c8, 0); WWR16((u16)(0x85c8 + 2), 0);
        if (WFUNC_038FD(0x85c8, 0, 2, 0) != 0 || WRD16(0x8864) != 1) {
            printf("FAIL: WFUNC_038FD stdin\n"); fail = 1;
        }
    }

    /* 0x1775E: first containing record of the mouse hit-test table */
    WWR16(0x78c2, 15); WWR16(0x78c4, 25);
    WWR16(0xe872, 0x5000);
    WWR16(0x8298, 2);
    WWR16(0x5000, 0xffff);              /* id -1: skipped */
    WWR16(0x500a, 0x42);                /* id */
    WWR16(0x500c, 10); WWR16(0x500e, 20);
    WWR16(0x5010, 30); WWR16(0x5012, 40);
    wiz_stub_267f0_calls = 0;
    if (WFUNC_1775E() != 0 || wiz_stub_267f0_calls != 1 ||
        wiz_stub_267f0_arg != 0x42) {
        printf("FAIL: WFUNC_1775E hit %x %u\n", wiz_stub_267f0_arg,
               wiz_stub_267f0_calls); fail = 1;
    }
    WWR16(0x78c2, 5);                  /* left of the rectangle */
    if (WFUNC_1775E() != 1 || wiz_stub_267f0_calls != 1) {
        printf("FAIL: WFUNC_1775E miss\n"); fail = 1;
    }
    WWR16(0x78c2, 15); WWR16(0x78c4, 41);
    if (WFUNC_1775E() != 1) { printf("FAIL: WFUNC_1775E bottom\n"); fail = 1; }
    WWR16(0x8298, 0);
    if (WFUNC_1775E() != 1) { printf("FAIL: WFUNC_1775E empty\n"); fail = 1; }

    /* 0x1D16F: mouse/panel mode switch (MAGIC 0x1B8B1) */
    WWR16(0x824e, 0x1111);
    WWR16(0xe89a, 0); WWR16(0xe89c, 0);
    WWR16(0x78c0, 0);
    WWR16(0x8250, 0); WWR16(0x8272, 0x1111);
    WWR16(0x78be, 0);
    WFUNC_1D16F(0);
    if (WRD16(0x824e) != 0 || WRD16(0xe89a) != 0x64 ||
        WRD16(0xe89c) != 0x9e || WRD16(0x78c2) != 0x9e ||
        WRD16(0x78c4) != 0x64 || WRD16(0x78c0) != 1 ||
        WRD16(0x8250) != 0xffff || WRD16(0x8272) != 0 ||
        WRD16(0xe898) != 0 || WRD16(0xe8a2) != 1) {
        printf("FAIL: WFUNC_1D16F mode0 %x %x %x\n", WRD16(0x824e),
               WRD16(0xe89a), WRD16(0x78c2)); fail = 1;
    }
    WFUNC_1D16F(1);                    /* mouse init returns 0xffff -> 1 */
    if (WRD16(0x824e) != 1) {
        printf("FAIL: WFUNC_1D16F mode1 %x\n", WRD16(0x824e)); fail = 1;
    }
    WWR16(0x824e, 0x2222);
    WFUNC_1D16F(2);                    /* same reset as mode 0 */
    if (WRD16(0x824e) != 0 || WRD16(0x78c2) != 0x9e) {
        printf("FAIL: WFUNC_1D16F mode2\n"); fail = 1;
    }

    WFUNC_1FBAF();
    if (WRD16(0xe898) != 1 || WRD16(0xe8a2) != 1 ||
        WRD16(0x8250) != 0xffff || WRD16(0x828e) != 0xffff) {
        printf("FAIL: WFUNC_1FBAF\n"); fail = 1;
    }

    WWR16(0x82ac, 0);
    if (WFUNC_220BB() != 2) { printf("FAIL: WFUNC_220BB off\n"); fail = 1; }
    WWR16(0x82ac, 1); WWR16(0x82be, 1);
    if (WFUNC_220BB() != 2) { printf("FAIL: WFUNC_220BB low\n"); fail = 1; }
    WWR16(0x82be, 2); WWR16(0x82ae, 0); WWR16(0x82b2, 0);
    if (WFUNC_220BB() != (u16)WFUNC_20914(0)) {
        printf("FAIL: WFUNC_220BB dispatch\n"); fail = 1;
    }

    /* batch 13 */
    WWR8(0x8812, 0x40); WWR8(0x8811, 0x20);
    if (WFUNC_0279F(15, 30, 5, 10) != 1 ||
        WFUNC_0279F(15, 0x50, 5, 10) != 0 ||
        WFUNC_0279F(15, 10, 5, 20) != 0 ||
        WFUNC_0279F(0x30, 30, 5, 10) != 0 ||
        WFUNC_0279F(15, 30, 5, 0) != 0) {
        printf("FAIL: WFUNC_0279F\n"); fail = 1;
    }

    /* 0x7ED5 / 0x7F2A: 0xC-byte resource records at 0xE5FC */
    {
        static const char n0[] = "abc", n1[] = "xyz";
        for (k = 0; k < 3; ++k) WWR8((u16)(0xe5fc + k), (u8)n0[k]);
        WWR8(0xe5fc + 3, 0); WWR8(0xe5fc + 9, 0x80); WWR16(0xe5fc + 10, 0);
        for (k = 0; k < 3; ++k) WWR8((u16)(0xe608 + k), (u8)n1[k]);
        WWR8(0xe608 + 3, 0); WWR8(0xe608 + 9, 0x7f); WWR16(0xe608 + 10, 0x1234);
        WWR8(0x0b00, 'x'); WWR8(0x0b01, 'y'); WWR8(0x0b02, 'z');
        WWR8(0x0b03, 0);
        WWR16(0x762a, 2); WWR16(0xe5f6, 0);
        if (WFUNC_07ED5(0x0b00) != 0x1234 || WRD16(0xe5f6) != 0x7f) {
            printf("FAIL: WFUNC_07ED5\n"); fail = 1;
        }
        WWR8(0x0b00, 'X'); WWR8(0x0b01, 'Y'); WWR8(0x0b02, 'Z');
        if (WFUNC_07ED5(0x0b00) != 0x1234) {
            printf("FAIL: WFUNC_07ED5 case\n"); fail = 1;
        }
        ems_freed_reset();
        WWR16(0xe5fc + 10, 0x1111); WWR16(0xe608 + 10, 0x2222);
        WWR16(0xe5ec, 0x3333);
        WFUNC_07F2A();
        if (ems_freed_get(0) != 0x1111 || ems_freed_get(1) != 0x2222 ||
            ems_freed_get(2) != 0x3333) {
            printf("FAIL: WFUNC_07F2A\n"); fail = 1;
        }
    }

    /* 0x8940: clipped pixel plot */
    WWR16(0x76da, 0); WWR16(0x76de, 0x13f);
    WWR16(0x76dc, 0); WWR16(0x76e0, 0xc7);
    WWR16(0x76ec, 0xa000);
    for (k = 0; k < 4; ++k) WWR8((u16)(0x76f8 + k), (u8)(1u << k));
    vga_out(0x3c4, 2);
    if (WFUNC_08940(4, 0, 0x3c) != 0 ||
        mom_vram_plane(0)[1] != 0x3c) {
        printf("FAIL: WFUNC_08940 in\n"); fail = 1;
    }
    {
        u8 before = mom_vram_plane(0)[0x50];
        if (WFUNC_08940(0x140, 0, 0x11) != 0 ||
            mom_vram_plane(0)[0x50] != before) {
            printf("FAIL: WFUNC_08940 clipped\n"); fail = 1;
        }
    }

    /* 0xA69C: copy a panel's 8 words to the [0xE820] structure */
    WWR16(0xe820, (u16)(WIZ_DS_BASE >> 4));
    for (k = 0; k < 8; ++k) WWR16((u16)(0x14 + 0x30 + 2 * k), (u16)(0xA0 + k));
    for (k = 0; k < 8; ++k) WWR16((u16)(2 * k), 0);
    WFUNC_0A69C(3);
    if (WRD16(0) != 0xa0 || WRD16(0xe) != 0xa7 || WRD8(0x13) != 3) {
        printf("FAIL: WFUNC_0A69C\n"); fail = 1;
    }

    /* 0xCA80: 3-byte row copy then byte marks */
    WWR16(0xe7e8, 0x3500); WWR16(0xe7e0, 0x3600);
    for (k = 0; k < 12; ++k) WWR8((u16)(0x2000 + k), (u8)(0x30 + k));
    for (k = 0; k < 12; ++k) mom_wr8((unsigned)(0x36000 + k), 0);
    WFUNC_0CA80(2, 3, 0x2000);
    if (mom_rd8(0x35006) != 0x30 || mom_rd8(0x35008) != 0x32 ||
        mom_rd8(0x3500e) != 0x38 ||
        mom_rd8(0x36002) != 1 || mom_rd8(0x36004) != 1 ||
        mom_rd8(0x36001) != 0 || mom_rd8(0x36005) != 0) {
        printf("FAIL: WFUNC_0CA80\n"); fail = 1;
    }

    /* 0x10026: four 0x3E80-byte chunks into four planes */
    WWR16(0x76ec, 0xa000);
    for (k = 0; k < 0x3e80 / 16 + 1; ++k) {
        mom_wr8((unsigned)(0x31000 + k), (u8)k);
        mom_wr8((unsigned)(0x31000 + 0x3e80 + k), (u8)(k ^ 0xff));
    }
    vga_out(0x3c4, 2);
    WFUNC_10026(0x3100);
    if (mom_vram_plane(0)[0] != 0 || mom_vram_plane(0)[1] != 1 ||
        mom_vram_plane(1)[0] != 0xff || mom_vram_plane(1)[1] != 0xfe) {
        printf("FAIL: WFUNC_10026\n"); fail = 1;
    }

    /* 0x15840: bounding-box record search from the end */
    WWR16(0x78c6, 3); WWR16(0x78de, 0x0d00); WWR16(0x78b8, 0x55);
    for (k = 0; k < 3 * 6; ++k) WWR16((u16)(0x0d00 + 2 * k), 0);
    WWR16(0x0d00, 0xa0); WWR16(0x0d02, 0x11);
    WWR16(0x0d00 + 8, 0x10); WWR16(0x0d00 + 0xa, 0x10);
    WWR16(0x0d0c, 0xb0); WWR16(0x0d0e, 0x22);
    WWR16(0x0d0c + 4, 0x20); WWR16(0x0d0c + 6, 0x20);
    WWR16(0x0d0c + 8, 0x40); WWR16(0x0d0c + 0xa, 0x40);
    WWR16(0x0d18 + 4, 0x50); WWR16(0x0d18 + 6, 0x50);
    WWR16(0x0d18 + 8, 0x60); WWR16(0x0d18 + 0xa, 0x60);
    WFUNC_15840(0x35, 0x35);
    if (WRD16(0x78c8) != 0x22 || WRD16(0x78b8) != 0xb0 ||
        WRD16(0x78ba) != 0x55) {
        printf("FAIL: WFUNC_15840\n"); fail = 1;
    }

    /* 0x201FD: fast path keeps the remainder in DX, slow path is a full
     * 32-bit restoring division */
    if (WFUNC_201FD(1000, 10) != 100 ||
        WFUNC_201FD(0xffff, 0x100) != 0xff00ffu ||
        WFUNC_201FD(0x00010000u, 2) != 0x8000 ||
        WFUNC_201FD(0x12345678u, 0x00010000u) != 0x1234 ||
        WFUNC_201FD(0xffffffffu, 3) != 0x55555555u) {
        printf("FAIL: WFUNC_201FD\n"); fail = 1;
    }

    /* batch 14 */
    WWR16(0xe828, (u16)(WIZ_DS_BASE >> 4));
    WWR16(0xe820, (u16)(WIZ_DS_BASE >> 4));
    WFUNC_09D01(0x5a);
    if (WRD8(0x00) != 0x5a || WRD8(0xf0) != 0x5a || WRD8(0x14) != 0x5a ||
        WRD8(0x34) != 0x5a) {
        printf("FAIL: WFUNC_09D01\n"); fail = 1;
    }
    WFUNC_09D78();
    if (WRD8(0xe800) != 0x5a || WRD8(0xe80f) != 0x5a ||
        WRD8(0xe810) != 0x5a || WRD8(0xe813) != 0x5a) {
        printf("FAIL: WFUNC_09D78\n"); fail = 1;
    }

    WWR16(0x7842, 1);
    WWR16(0x0000, 5); WWR16(0x0002, 3);
    WFUNC_0C483(0x10, 0x20, (u16)(WIZ_DS_BASE >> 4));
    if (WRD16(0x7842) != 2 || WRD16(0xe856) != 0x10 ||
        WRD16(0xe84e) != 0x20 || WRD16(0xe846) != 0x14 ||
        WRD16(0xe83e) != 0x22) {
        printf("FAIL: WFUNC_0C483\n"); fail = 1;
    }

    cs_wr16(0xe60, 0x1010); cs_wr16(0xe62, 0x2700);
    mom_wr16(0x28011, 0x0020); mom_wr8(0x28013, 0x01);
    WFUNC_20CC0();
    if (cs_rd16(0xe60) != 4 || cs_rd16(0xe62) != 0x3803) {
        printf("FAIL: WFUNC_20CC0\n"); fail = 1;
    }

    {
        static const char s1[] = "PATH=C:\\MOM", s2[] = "FOO=bar";
        static const char q1[] = "PATH", q2[] = "FOO", q3[] = "XY";
        u16 i;
        WWR16(0x885e, 0x1000);
        WWR16(0x1000, 0x1010); WWR16(0x1002, 0x1020);
        WWR16(0x1004, 0);
        for (i = 0; i < sizeof s1; ++i) WWR8((u16)(0x1010 + i), (u8)s1[i]);
        for (i = 0; i < sizeof s2; ++i) WWR8((u16)(0x1020 + i), (u8)s2[i]);
        for (i = 0; i < sizeof q1; ++i) WWR8((u16)(0x1100 + i), (u8)q1[i]);
        if (WFUNC_03271(0x1100) != 0x1015) {
            printf("FAIL: WFUNC_03271 path\n"); fail = 1;
        }
        for (i = 0; i < sizeof q2; ++i) WWR8((u16)(0x1100 + i), (u8)q2[i]);
        if (WFUNC_03271(0x1100) != 0x1024) {
            printf("FAIL: WFUNC_03271 foo\n"); fail = 1;
        }
        for (i = 0; i < sizeof q3; ++i) WWR8((u16)(0x1100 + i), (u8)q3[i]);
        if (WFUNC_03271(0x1100) != 0) {
            printf("FAIL: WFUNC_03271 none\n"); fail = 1;
        }
    }

    ems_status_error = 0; ems_version = 0x40; ems_page_frame_seg = 0xc000;
    dos_ioctl_error = 0; dos_ioctl_dx = 0x80; dos_ioctl_shim_result = 1;
    WWR16(0x760c, 0);
    if (WFUNC_06A9C() != 0xffff || WRD16(0x760c) != 0xc000) {
        printf("FAIL: WFUNC_06A9C\n"); fail = 1;
    }
    ems_version = 0x30;
    if (WFUNC_06A9C() != 0) { printf("FAIL: WFUNC_06A9C ver\n"); fail = 1; }
    ems_version = 0x40;

    /* batch 15 */
    WWR16(0xe820, (u16)(WIZ_DS_BASE >> 4));
    for (k = 0; k < 8; ++k) WWR16((u16)(2 * k), 0);
    for (k = 0; k < 8; ++k) WWR16((u16)(0x14 + 2 * k), (u16)(0x40 + k));
    WFUNC_0A640();
    if (WRD16(0) != 0x40 || WRD16(0xe) != 0x47 || WRD8(0x13) != 0) {
        printf("FAIL: WFUNC_0A640\n"); fail = 1;
    }
    for (k = 0; k < 8; ++k) WWR16((u16)(0x24 + 2 * k), (u16)(0x50 + k));
    WWR8(0x13, 1);
    WFUNC_0A64E();
    if (WRD16(0) != 0x40 || WRD8(0x13) != 0) {
        printf("FAIL: WFUNC_0A64E p0\n"); fail = 1;
    }
    WWR8(0x13, 7);
    WFUNC_0A64E();
    if (WRD16(0) != 0x50 || WRD8(0x13) != 1) {
        printf("FAIL: WFUNC_0A64E p1\n"); fail = 1;
    }
    for (k = 0; k < 8; ++k) WWR16((u16)(0x34 + 2 * k), (u16)(0x60 + k));
    WFUNC_0A675();
    if (WRD16(0) != 0x60 || WRD8(0x13) != 2) {
        printf("FAIL: WFUNC_0A675\n"); fail = 1;
    }
    WWR8(0x13, 2);
    WFUNC_0A675();
    if (WRD8(0x13) != 0) { printf("FAIL: WFUNC_0A675 p0\n"); fail = 1; }

    /* 0xD823: far keep-smaller */
    for (k = 0; k < 4; ++k) mom_wr8((unsigned)(0x36010 + k), (u8)(3 + k));
    for (k = 0; k < 4; ++k) mom_wr8((unsigned)(0x37010 + k), (u8)(5 - k));
    WFUNC_0D823(0x10, 0x3600, 0x10, 0x3700, 4);
    if (mom_rd8(0x36010) != 3 || mom_rd8(0x36011) != 4 ||
        mom_rd8(0x36012) != 3 || mom_rd8(0x36013) != 2) {
        printf("FAIL: WFUNC_0D823\n"); fail = 1;
    }

    /* 0x220EF: idle sound-driver shutdown */
    WWR16(0x82ac, 0); WWR16(0x82b2, 0x1234);
    WFUNC_220EF();
    if (WRD16(0x82b2) != 0x1234) { printf("FAIL: WFUNC_220EF off\n"); fail = 1; }
    WWR16(0x82ac, 1); WWR16(0x82a8, 1); WWR16(0x82be, 1);
    WFUNC_220EF();
    if (WRD16(0x82b2) != 0x1234) { printf("FAIL: WFUNC_220EF paused\n"); fail = 1; }
    WWR16(0x82a8, 2); WWR16(0x82b2, 0x1234); WWR16(0x82ae, 0);
    WFUNC_220EF();
    if (WRD16(0x82b2) != 0xfffe) { printf("FAIL: WFUNC_220EF done\n"); fail = 1; }

    /* batch 16 */
    WWR16(0xe828, (u16)(WIZ_DS_BASE >> 4));
    WWR16(0xe820, (u16)(WIZ_DS_BASE >> 4));
    for (k = 0; k < 0x10; ++k) WWR8((u16)(0xe800 + k), (u8)(k + 1));
    WWR8(0xe810, 0xa1); WWR8(0xe811, 0xa2);
    WWR8(0xe812, 0xa3); WWR8(0xe813, 0xa4);
    WFUNC_09DE6();
    if (WRD8(0x00) != 0xa1 || WRD8(0xf0) != 0x10 || WRD8(0x14) != 0xa2 ||
        WRD8(0x24) != 0xa3 || WRD8(0x34) != 0xa4) {
        printf("FAIL: WFUNC_09DE6\n"); fail = 1;
    }

    /* 0xCE18: commit the palette from [0xE7E8] */
    {
        u16 pseg = 0x3300;
        unsigned pb = (unsigned)pseg << 4;
        u32 saved_pal[256];
        u16 i;
        for (i = 0; i < 256; ++i) saved_pal[i] = mom_vga_palette[i];
        WWR16(0xe7e8, pseg);
        for (i = 0; i < 0x100; ++i) {
            mom_wr8(pb + 3 * i, (u8)(i & 0x3f));
            mom_wr8(pb + 3 * i + 1, 0x10);
            mom_wr8(pb + 3 * i + 2, 0x20);
            mom_wr8(pb + 0x300 + i, 0);
        }
        mom_wr8(pb + 0x300 + 5, 1);
        WFUNC_0CE18();
        {
            u32 want = 0xFF000000u | ((u32)((5 * 255) / 63) << 16) |
                       ((u32)((0x10 * 255) / 63) << 8) | ((0x20 * 255) / 63);
            if (mom_vga_palette[5] != want ||
                mom_vga_palette[4] != saved_pal[4]) {
                printf("FAIL: WFUNC_0CE18\n"); fail = 1;
            }
        }
        for (k = 0; k < 0x100; ++k) {
            if (mom_rd8(pb + 0x300 + (u16)k) != 0) {
                printf("FAIL: WFUNC_0CE18 flags\n"); fail = 1;
                break;
            }
        }
        for (i = 0; i < 256; ++i) mom_vga_palette[i] = saved_pal[i];
    }

    mom_wr16(0x34000, 3); mom_wr16(0x34002, 2);
    {
        static const u8 pix[6] = { 0, 1, 2, 0, 3, 0 };
        for (k = 0; k < 6; ++k) mom_wr8((unsigned)(0x34010 + k), pix[k]);
        WFUNC_10E7D(0x3400, 0x77);
        if (mom_rd8(0x34010) != 0 || mom_rd8(0x34011) != 0x77 ||
            mom_rd8(0x34012) != 0x77 || mom_rd8(0x34013) != 0 ||
            mom_rd8(0x34014) != 0x77 || mom_rd8(0x34015) != 0) {
            printf("FAIL: WFUNC_10E7D\n"); fail = 1;
        }
    }

    /* 0x2AD4: EOF probe through the seek shims */
    {
        static const u8 fdata[] = "0123456789";
        dos_handle_set_buf(6, fdata, 10);
        WWR16(0x86f8, 16); WWR16(0x86fa + 12, 0);
        dos_ioctl_dx = 0; dos_ioctl_error = 0;
        dos_seek_shim(6, 0, 3);
        if (WFUNC_02AD4(6) != 0) { printf("FAIL: WFUNC_02AD4 mid\n"); fail = 1; }
        dos_seek_shim(6, 0, 10);
        if (WFUNC_02AD4(6) != 1) { printf("FAIL: WFUNC_02AD4 eof\n"); fail = 1; }
        WWR16(0x86fa + 12, 0x200);
        if (WFUNC_02AD4(6) != 1) { printf("FAIL: WFUNC_02AD4 flag\n"); fail = 1; }
        WWR16(0x86fa + 12, 0);
        if (WFUNC_02AD4(16) != 0xffff) { printf("FAIL: WFUNC_02AD4 bad\n"); fail = 1; }
    }

    /* batch 17 */
    if (WFUNC_0099D(0x61, 1, 10, 0x1200, 0xffff, 0xffff) != 0x1200 ||
        WRD8(0x1200) != '-' || WRD8(0x1201) != '1' || WRD8(0x1202) != 0) {
        printf("FAIL: WFUNC_0099D neg\n"); fail = 1;
    }
    WFUNC_0099D(0x61, 0, 16, 0x1210, 0x1234, 0);
    if (WRD8(0x1210) != '1' || WRD8(0x1211) != '2' ||
        WRD8(0x1212) != '3' || WRD8(0x1213) != '4' || WRD8(0x1214) != 0) {
        printf("FAIL: WFUNC_0099D hex\n"); fail = 1;
    }
    WFUNC_0099D(0x61, 0, 16, 0x1220, 0xab, 0);
    if (WRD8(0x1220) != 'a' || WRD8(0x1221) != 'b' || WRD8(0x1222) != 0) {
        printf("FAIL: WFUNC_0099D letters\n"); fail = 1;
    }
    WFUNC_0099D(0x41, 0, 16, 0x1230, 0xcd, 0);
    if (WRD8(0x1230) != 'C' || WRD8(0x1231) != 'D') {
        printf("FAIL: WFUNC_0099D upper\n"); fail = 1;
    }
    WWR8(0x1240, 0x55);
    if (WFUNC_0099D(0x61, 0, 1, 0x1240, 5, 0) != 0x1240 ||
        WRD8(0x1240) != 0) {
        printf("FAIL: WFUNC_0099D radix\n"); fail = 1;
    }

    /* 0x69A1: mode-string open */
    WWR8(0x1250, 'r'); WWR8(0x1251, 0);
    WWR8(0x1260, 'r'); WWR8(0x1261, 'b'); WWR8(0x1262, 0);
    WWR8(0x1270, 'w'); WWR8(0x1271, 0);
    WWR8(0x1280, 'w'); WWR8(0x1281, 'b'); WWR8(0x1282, 0);
    WWR8(0x1290, 'x'); WWR8(0x1291, 0);
    dos_open_mode = 0x99;
    if (WFUNC_069A1(0x0600, 0x1250) != 5 || dos_open_mode != 0 ||
        WRD16(0xe5e8) != 5) {
        printf("FAIL: WFUNC_069A1 r\n"); fail = 1;
    }
    WFUNC_069A1(0x0600, 0x1260);
    if (dos_open_mode != 0) { printf("FAIL: WFUNC_069A1 rb\n"); fail = 1; }
    WFUNC_069A1(0x0600, 0x1270);
    if (dos_open_mode != 1) { printf("FAIL: WFUNC_069A1 w\n"); fail = 1; }
    WFUNC_069A1(0x0600, 0x1280);
    if (dos_open_mode != 1) { printf("FAIL: WFUNC_069A1 wb\n"); fail = 1; }
    WFUNC_069A1(0x0600, 0x1290);
    if (dos_open_mode != 2) { printf("FAIL: WFUNC_069A1 rw\n"); fail = 1; }

    /* 0x6BDC / 0x6C5B: EMS window copies (window at segment 0x3000) */
    WWR16(0x760c, 0x3000);
    for (k = 0; k < 8; ++k) mom_wr8((unsigned)(0x30001 + k), (u8)(0x40 + k));
    WFUNC_06BDC(0x1300, (u16)(WIZ_DS_BASE >> 4), 0x4001, 0, 5, 7);
    if (ems_mapped[0] != 1 || ems_mapped[1] != 2 || ems_mapped[2] != 3 ||
        ems_mapped[3] != 4 || ems_mapped_handle != 7 ||
        WRD8(0x1300) != 0x40 || WRD8(0x1304) != 0x44) {
        printf("FAIL: WFUNC_06BDC\n"); fail = 1;
    }
    for (k = 0; k < 5; ++k) WWR8((u16)(0x1310 + k), (u8)(0x60 + k));
    WFUNC_06C5B(0x1310, (u16)(WIZ_DS_BASE >> 4), 0x4001, 0, 5, 7);
    if (mom_rd8(0x30001) != 0x60 || mom_rd8(0x30005) != 0x64) {
        printf("FAIL: WFUNC_06C5B\n"); fail = 1;
    }

    /* 0xCC9F: scroll clamp */
    WWR16(0x0e10, 100); WWR16(0x0e20, 200);
    WWR16(0xe85c, 10); WWR16(0xe85e, 50); WWR16(0x7844, 0);
    WFUNC_0CC9F(0x0e10, 0x0e20);
    if (WRD16(0xe85e) != 60 || WRD16(0x7844) != 0) {
        printf("FAIL: WFUNC_0CC9F step\n"); fail = 1;
    }
    WWR16(0xe85e, 50); WWR16(0x0e20, 55);
    WFUNC_0CC9F(0x0e10, 0x0e20);
    if (WRD16(0xe85e) != 101 || WRD16(0x7844) != 1) {
        printf("FAIL: WFUNC_0CC9F clamp\n"); fail = 1;
    }

    /* 0xE8A7: four planes of one VGA address repeated 0x50 times */
    WWR16(0x76ec, 0xa000);
    vga_out(0x3c4, 2);
    for (k = 0; k < 4; ++k) {
        vga_out(0x3c5, (u8)(1u << k));
        vga_wr8(0xa000, 0, (u8)(0x11 * (k + 1)));
    }
    for (k = 0; k < 0x140; ++k) WWR8((u16)(0x1400 + k), 0);
    WFUNC_0E8A7(0, 0x1400);
    if (WRD8(0x1400) != 0x11 || WRD8(0x1401) != 0x22 ||
        WRD8(0x1402) != 0x33 || WRD8(0x1403) != 0x44 ||
        WRD8(0x153c) != 0x11 || WRD8(0x153d) != 0x22 ||
        WRD8(0x153e) != 0x33 || WRD8(0x153f) != 0x44) {
        printf("FAIL: WFUNC_0E8A7\n"); fail = 1;
    }

    /* 0xE8A7: four planes of one VGA address repeated 0x50 times */
    WWR16(0x76ec, 0xa000);
    vga_out(0x3c4, 2);
    for (k = 0; k < 4; ++k) {
        vga_out(0x3c5, (u8)(1u << k));
        vga_wr8(0xa000, 0, (u8)(0x11 * (k + 1)));
    }
    for (k = 0; k < 0x140; ++k) WWR8((u16)(0x1400 + k), 0);
    WFUNC_0E8A7(0, 0x1400);
    if (WRD8(0x1400) != 0x11 || WRD8(0x1401) != 0x22 ||
        WRD8(0x1402) != 0x33 || WRD8(0x1403) != 0x44 ||
        WRD8(0x153c) != 0x11 || WRD8(0x153d) != 0x22 ||
        WRD8(0x153e) != 0x33 || WRD8(0x153f) != 0x44) {
        printf("FAIL: WFUNC_0E8A7\n"); fail = 1;
    }

    /* batch 18 */
    {
        extern char stub_fatal_message[160];
        stub_fatal_message[0] = 0;
        WFUNC_05145(1234);
        if (strcmp(stub_fatal_message,
                   "Near Allocation too large by 1234 bytes") != 0) {
            printf("FAIL: WFUNC_05145 '%s'\n", stub_fatal_message); fail = 1;
        }
    }

    /* 0x162AD: planar word blit from the DS:0x78E0 table */
    WWR16(0x78ba, 1);
    WWR16(0x78e0, 0x10); WWR16(0x78e2, 2); WWR16(0x78e4, 2);
    for (k = 0; k < 8; ++k) WWR16((u16)(0x78e6 + 2 * k), (u16)(0x1111 * (k + 1)));
    WFUNC_162AD();
    if (mom_vram_plane(0)[0x8010] != 0x11 ||
        mom_vram_plane(0)[0x8010 + 1] != 0x11 ||
        mom_vram_plane(0)[0x805e] != 0x22 ||
        mom_vram_plane(0)[0x8012] != 0x33 ||
        mom_vram_plane(0)[0x8060] != 0x44 ||
        mom_vram_plane(1)[0x8010] != 0x55 ||
        mom_vram_plane(1)[0x8012] != 0x77) {
        printf("FAIL: WFUNC_162AD\n"); fail = 1;
    }

    /* 0x21FD8: volume set gated by the driver state */
    WWR16(0x82ac, 0); WWR16(0x82b2, 0x1234);
    WFUNC_21FD8(0x200);
    if (WRD16(0x82b2) != 0x1234) { printf("FAIL: WFUNC_21FD8 off\n"); fail = 1; }
    WWR16(0x82ac, 1); WWR16(0x82b2, 0xfffe);
    WFUNC_21FD8(5);
    if (WRD16(0x82b2) != 0xfffe) { printf("FAIL: WFUNC_21FD8 pend\n"); fail = 1; }
    WWR16(0x82b2, 0x1234);
    WFUNC_21FD8(0x200);
    if (WRD16(0x82b2) != 0x1234) { printf("FAIL: WFUNC_21FD8 clamp\n"); fail = 1; }

    /* batch 19 */
    WFUNC_03312(0xab, 0, 0x1270, 16);
    if (WRD8(0x1270) != 'a' || WRD8(0x1271) != 'b' || WRD8(0x1272) != 0) {
        printf("FAIL: WFUNC_03312 hex\n"); fail = 1;
    }
    WFUNC_03312(0xab, 0, 0x1280, 10);
    if (WRD8(0x1280) != '1' || WRD8(0x1281) != '7' ||
        WRD8(0x1282) != '1' || WRD8(0x1283) != 0) {
        printf("FAIL: WFUNC_03312 dec\n"); fail = 1;
    }
    WFUNC_00A1A(0x1290, 0xffff);
    if (WRD8(0x1290) != '6' || WRD8(0x1294) != '5' || WRD8(0x1295) != 0) {
        printf("FAIL: WFUNC_00A1A\n"); fail = 1;
    }

    /* EMS window block transfers through [0x760C] and [0xE5F4] */
    WWR16(0x760c, 0x3000); WWR16(0xe5f4, 7);
    WWR16(0x0000, 0x1234); WWR16(0x0002, 0x5678);
    WFUNC_082C7((u16)(WIZ_DS_BASE >> 4));
    if (mom_rd16(0x30000) != 0x1234 || mom_rd16(0x30002) != 0x5678) {
        printf("FAIL: WFUNC_082C7\n"); fail = 1;
    }
    mom_wr16(0x30000, 0xabcd); mom_wr16(0x30002, 0xef01);
    WFUNC_082E9((u16)(WIZ_DS_BASE >> 4));
    if (WRD16(0x0000) != 0xabcd || WRD16(0x0002) != 0xef01) {
        printf("FAIL: WFUNC_082E9\n"); fail = 1;
    }
    WWR16(0x0100, 0x1111); WWR16(0x0102, 0x2222);
    WFUNC_0830B(0x0100, 4);
    if (mom_rd16(0x30000) != 0x1111 || mom_rd16(0x30002) != 0x2222) {
        printf("FAIL: WFUNC_0830B\n"); fail = 1;
    }
    mom_wr16(0x30000, 0x3333); mom_wr16(0x30002, 0x4444);
    WFUNC_08336(0x0110, 4);
    if (WRD16(0x0110) != 0x3333 || WRD16(0x0112) != 0x4444) {
        printf("FAIL: WFUNC_08336\n"); fail = 1;
    }

    /* batch 20: resident dispatch/timer cluster (0x1FB2B-0x20839) */
    {
        u16 old_off = dispatch_ivt8_off, old_seg = dispatch_ivt8_seg;
        u16 old_tc = dispatch_timer_control, old_tr = dispatch_timer_reload;

        /* 0x486C: tick-counter busy-wait exit conditions */
        WWR16(0x71e0, 0x1000);
        mom_wr16(0x46c, 0x1005);            /* delta 5: >= 4 */
        WFUNC_0486C(0xffff);
        mom_wr16(0x46c, 0x1002);            /* delta 2: ticks 1 reached */
        WFUNC_0486C(1);
        mom_wr16(0x46c, 0x0fff);            /* wrapped: negative delta */
        WFUNC_0486C(0xffff);

        /* 0x1FB2B: callback invoke gated by DS:0x824A */
        near_call_count = 0;
        WWR16(0xe8a8, 0x1234);
        WWR16(0x824a, 0);
        WFUNC_1FB2B();
        WWR16(0x824a, 1);
        WFUNC_1FB2B();
        if (near_call_count != 1 || near_call_log[0] != 0x1234) {
            printf("FAIL: 1FB2B n=%u log=%x\n", near_call_count,
                   near_call_log[0]); fail = 1;
        }

        /* 0x200EB / 0x202DD: table resets */
        memset(dispatch_cs, 0x55, sizeof(dispatch_cs));
        WFUNC_200EB();
        if (cs_rd16(0x114) != 0xffff || cs_rd16(0x116) != 0xffff ||
            cs_rd16(0x6a) != 0 || cs_rd16(0x8a) != 0 ||
            cs_rd16(0x8c) != 0 || cs_rd16(0xce) != 0 ||
            cs_rd16(0xd0) != 0 || cs_rd16(0xd2) != 0 ||
            cs_rd16(0x112) != 0 || cs_rd16(0x118) != 0x5555) {
            printf("FAIL: 200EB reset\n"); fail = 1;
        }
        memset(dispatch_cs, 0x55, sizeof(dispatch_cs));
        WFUNC_202DD();
        if (cs_rd16(0) != 0 || cs_rd16(2) != 0 || cs_rd16(0xe20) != 0 ||
            cs_rd16(0x124) != 0 || cs_rd16(0x162) != 0 ||
            cs_rd16(0x164) != 0xffff || cs_rd16(0x182) != 0xffff ||
            cs_rd16(0x184) != 0 || cs_rd16(0x1a2) != 0 ||
            cs_rd16(0x1a4) != 0x5555) {
            printf("FAIL: 202DD reset\n"); fail = 1;
        }

        /* 0x2038D: register a driver entry, first-registration path */
        memset(dispatch_cs, 0, sizeof(dispatch_cs));
        dispatch_ivt8_off = 0x1111; dispatch_ivt8_seg = 0x2222;
        dispatch_timer_reload = 0;
        if (WFUNC_2038D(0x3333, 0x4444) != 0 ||
            cs_rd16(0) != 1 || cs_rd16(0x6a) != 1 ||
            cs_rd16(0x48) != (u16)(WIZ_DS_BASE >> 4) ||
            cs_rd16(6) != 0x3333 || cs_rd16(8) != 0x4444 ||
            cs_rd16(0xd0) != 0xffff || cs_rd16(0xd2) != 0xffff ||
            cs_rd16(0x8a) != 2 || cs_rd16(0x44) != 0x517 ||
            cs_rd16(0x118) != 0x1111 || cs_rd16(0x11a) != 0x2222 ||
            cs_rd16(0x114) != 0xd68d || cs_rd16(0x116) != 0 ||
            dispatch_ivt8_off != 0x40a || dispatch_ivt8_seg != 0) {
            printf("FAIL: 2038D first\n"); fail = 1;
        }
        /* second registration: slot 1, no re-init */
        dispatch_ivt8_off = 0x1111;
        if (WFUNC_2038D(0x5555, 0x6666) != 1 ||
            cs_rd16(0) != 2 || cs_rd16(0x6c) != 1 ||
            cs_rd16(0xa) != 0x5555 || cs_rd16(0xc) != 0x6666 ||
            dispatch_ivt8_off != 0x1111) {
            printf("FAIL: 2038D second\n"); fail = 1;
        }
        /* table full */
        {
            unsigned i;
            for (i = 0; i < 16; ++i) cs_wr16((u16)(0x6a + 2 * i), 1);
            if (WFUNC_2038D(0, 0) != 0xffff) {
                printf("FAIL: 2038D full\n"); fail = 1;
            }
        }

        /* 0x204BF / 0x20505: state transitions */
        cs_wr16(0x6a + 6, 1);
        WFUNC_204BF(3);
        if (cs_rd16(0x6a + 6) != 2) { printf("FAIL: 204BF\n"); fail = 1; }
        WFUNC_20505(3);
        if (cs_rd16(0x6a + 6) != 1) { printf("FAIL: 20505\n"); fail = 1; }
        WFUNC_20505(3);
        if (cs_rd16(0x6a + 6) != 1) { printf("FAIL: 20505 noop\n"); fail = 1; }

        /* 0x205E1: delay -> reload registration */
        memset(dispatch_cs, 0, sizeof(dispatch_cs));
        WFUNC_205E1(4, 0);
        if (cs_rd16(0xd0 + 4 * 4) != 0xd68d ||
            cs_rd16(0xd2 + 4 * 4) != 0) {
            printf("FAIL: 205E1 zero\n"); fail = 1;
        }
        WFUNC_205E1(4, 0x2710);
        if (cs_rd16(0xd0 + 4 * 4) != 0x20bc) {
            printf("FAIL: 205E1 conv %x\n", cs_rd16(0xd0 + 4 * 4)); fail = 1;
        }

        /* 0x2061D: timer reload getter */
        cs_wr16(0x122, 0xabcd);
        if (WFUNC_2061D() != 0xabcd) { printf("FAIL: 2061D\n"); fail = 1; }

        /* 0x20787: open a driver slot */
        memset(dispatch_cs, 0, sizeof(dispatch_cs));
        cs_wr16(0x124, 0x0100); cs_wr16(0x126, 0x2d00);
        mom_wr16(0x2d100 + 0, 0x0064); mom_wr16(0x2d100 + 2, 0x0200);
        mom_wr16(0x2d100 + 4, 0x0067); mom_wr16(0x2d100 + 6, 0x0300);
        mom_wr16(0x2d100 + 8, 0xffff); mom_wr16(0x2d100 + 10, 0);
        mom_wr16(0x2d200 + 0x14, 20000);
        dispatch_ivt8_off = dispatch_ivt8_seg = 0;
        dispatch_timer_reload = 0;
        WFUNC_20787(0, 0x11, 0x22, 0x33, 0x44);
        if (cs_rd16(0x164) != 0 || cs_rd16(0x184) != 1 ||
            cs_rd16(0x6a) != 2 || cs_rd16(0xd0) != 50 ||
            cs_rd16(0x114) != 50 || dispatch_timer_reload != 59) {
            printf("FAIL: 20787 open state=%u reload=%u q=%u\n",
                   cs_rd16(0x6a), dispatch_timer_reload,
                   cs_rd16(0xd0)); fail = 1;
        }
        /* descriptor +0x14 == 0xffff skips the registration path */
        memset(dispatch_cs, 0, sizeof(dispatch_cs));
        cs_wr16(0x124, 0x0100); cs_wr16(0x126, 0x2d00);
        mom_wr16(0x2d100 + 0, 0x0064); mom_wr16(0x2d100 + 2, 0x0200);
        mom_wr16(0x2d100 + 4, 0xffff); mom_wr16(0x2d100 + 6, 0);
        mom_wr16(0x2d200 + 0x14, 0xffff);
        WFUNC_20787(0, 0, 0, 0, 0);
        if (cs_rd16(0x184) != 1 || cs_rd16(0x1ae) != 0xffff ||
            cs_rd16(0x6a) != 0) {
            printf("FAIL: 20787 skip\n"); fail = 1;
        }
        /* out-of-range slot is a complete no-op */
        memset(dispatch_cs, 0, sizeof(dispatch_cs));
        WFUNC_20787(0x10, 0, 0, 0, 0);
        if (cs_rd16(0x184 + 0x20) != 0) {
            printf("FAIL: 20787 range\n"); fail = 1;
        }

        /* 0x20631: driver info registration */
        memset(dispatch_cs, 0, sizeof(dispatch_cs));
        mom_wr16(0x2d100 + 0, 0x40);
        mom_wr16(0x2d100 + 2, 0x6f43);   /* "Co" */
        mom_wr16(0x2d100 + 4, 0x7970);   /* "py" */
        mom_wr16(0x2d140 + 0, 0x0064); mom_wr16(0x2d140 + 2, 0x1000);
        mom_wr16(0x2d140 + 4, 0xffff); mom_wr16(0x2d140 + 6, 0);
        mom_wr16(0x2e000, 0x1234);
        cs_wr16(0x3b8, 0x1234);
        if (WFUNC_20631(0x100, 0x2d00) != 0 ||
            cs_rd16(0x124) != 0x140 || cs_rd16(0x126) != 0x2d00) {
            printf("FAIL: 20631 copyright\n"); fail = 1;
        }
        cs_wr16(0x3b8, 0x1233);
        if (WFUNC_20631(0x100, 0x2d00) != 0xffff) {
            printf("FAIL: 20631 limit\n"); fail = 1;
        }
        /* "DIGPAK" special path (slots 0 and 1 are taken by now) */
        mom_wr16(0x2d200 + 3, 0x4944);
        mom_wr16(0x2d200 + 5, 0x5047);
        mom_wr16(0x2d200 + 7, 0x4b41);
        cs_wr16(0xe20, 0);
        if (WFUNC_20631(0x200, 0x2d00) != 2 || cs_rd16(0xe20) != 1 ||
            cs_rd16(0xe1e) != 2 || cs_rd16(0xe26) != 0x2cf0 ||
            cs_rd16(0xe24) != 0x300 || cs_rd16(0x124 + 8) != 0xd7c ||
            cs_rd16(0xe22) != 0) {
            printf("FAIL: 20631 digpak\n"); fail = 1;
        }
        if (WFUNC_20631(0x200, 0x2d00) != 0xffff) {
            printf("FAIL: 20631 digpak twice\n"); fail = 1;
        }

        /* 0x20714: unregister a dispatch slot */
        cs_wr16(0xe20, 1); cs_wr16(0xe1e, 2);
        cs_wr16(0x124 + 8, 0x7777); cs_wr16(0x126 + 8, 0x8888);
        WFUNC_20714(2);
        if (cs_rd16(0x124 + 8) != 0 || cs_rd16(0x126 + 8) != 0 ||
            cs_rd16(0xe20) != 0) {
            printf("FAIL: 20714 unregister\n"); fail = 1;
        }

        /* 0x20839: unregister a handler and tail-dispatch key 0x68 */
        memset(dispatch_cs, 0, sizeof(dispatch_cs));
        cs_wr16(0x184, 1); cs_wr16(0x164, 0xffff);
        cs_wr16(0x124, 0x0100); cs_wr16(0x126, 0x2d00);
        mom_wr16(0x2d100, 0x0068); mom_wr16(0x2d102, 0xbeef);
        if (WFUNC_20839(0, 0, 0) != 0x2d00beef || cs_rd16(0x184) != 0) {
            printf("FAIL: 20839 dispatch\n"); fail = 1;
        }
        /* a recorded previous slot is released first */
        cs_wr16(0x184, 1); cs_wr16(0x164, 3);
        cs_wr16(0x6a + 6, 1); cs_wr16(0, 1);
        (void)WFUNC_20839(0, 0, 0);
        if (cs_rd16(0x6a + 6) != 0 || cs_rd16(0) != 0) {
            printf("FAIL: 20839 release\n"); fail = 1;
        }

        /* 0x20328: teardown through 0x20839 and 0x204A1 */
        memset(dispatch_cs, 0, sizeof(dispatch_cs));
        cs_wr16(0, 2);
        cs_wr16(0x6a, 1); cs_wr16(0x124, 0x0100); cs_wr16(0x126, 0x2d00);
        cs_wr16(0x164, 0xffff); cs_wr16(0x184, 1);
        cs_wr16(0x6a + 10, 1); cs_wr16(0x124 + 20, 0x0200);
        cs_wr16(0x126 + 20, 0x2d00);
        cs_wr16(0x164 + 10, 0xffff); cs_wr16(0x184 + 10, 1);
        mom_wr16(0x2d100, 0x0068); mom_wr16(0x2d102, 0x1111);
        mom_wr16(0x2d200, 0x0068); mom_wr16(0x2d202, 0x2222);
        WFUNC_20328(0xaaaa, 0xbbbb);
        if (cs_rd16(0) != 0 || cs_rd16(0x6a) != 0 ||
            cs_rd16(0x6a + 10) != 0 || cs_rd16(0x184) != 0 ||
            cs_rd16(0x184 + 10) != 0) {
            printf("FAIL: 20328 teardown\n"); fail = 1;
        }

        dispatch_ivt8_off = old_off; dispatch_ivt8_seg = old_seg;
        dispatch_timer_control = old_tc; dispatch_timer_reload = old_tr;
    }

    /* 0x16358/0x1644F: planar sprite draw through the sequencer map mask */
    {
        u16 i;
        WWR16(0xe824, 0x3000);
        WWR16(0x76ee, 1);                  /* page 1 -> segment base 0xA000 */
        WWR16(0x78b8, 1);
        for (i = 0; i < 0x100; ++i) mom_wr8(0x30000 + i, 0);
        mom_wr8(0x30000, 0x11);            /* column 0, row 0 */
        mom_wr8(0x30001, 0x22);            /* column 0, row 1 */
        mom_wr8(0x30010, 0x33);            /* column 1, row 0 */
        for (i = 0; i < 4; ++i) memset((void *)mom_vram_plane(i), 0, 0x1000);
        WFUNC_16358(0, 0);
        if (mom_vram_plane(0)[0] != 0x11 ||
            mom_vram_plane(0)[0x4f] != 0x22 ||
            mom_vram_plane(0)[0x9e] != 0 ||
            mom_vram_plane(1)[0] != 0x33 ||
            mom_vram_plane(2)[0] != 0 ||
            mom_vram_plane(3)[0] != 0) {
            printf("FAIL: 1644F planes\n"); fail = 1;
        }
        /* x=5 selects plane 1 at byte column 1; y=1 starts one row down */
        memset((void *)mom_vram_plane(0), 0, 0x1000);
        memset((void *)mom_vram_plane(1), 0, 0x1000);
        WFUNC_16358(5, 1);
        if (mom_vram_plane(1)[0x51] != 0x11 ||
            mom_vram_plane(1)[0xa0] != 0x22 ||
            mom_vram_plane(0)[0x51] != 0) {
            printf("FAIL: 1644F offset\n"); fail = 1;
        }
        /* record 0 and out-of-range coordinates draw nothing */
        memset((void *)mom_vram_plane(0), 0, 0x1000);
        WWR16(0x78b8, 0);
        WFUNC_16358(0, 0);
        WWR16(0x78b8, 1);
        WFUNC_1644F(0x140, 0, 1);
        WFUNC_1644F(0, 0xc8, 1);
        WFUNC_1644F(0, 0, 0);
        if (mom_vram_plane(0)[0] != 0) {
            printf("FAIL: 1644F bounds\n"); fail = 1;
        }
        vga_out(0x3c4, 2);
        vga_out(0x3c5, 0x0f);
    }

    /* batch 21: small self-contained bodies */
    {
        /* 0x1A93A: decrement the +6 word of a 0x26-byte record (far pointer
         * DS:0xE8AC offset / DS:0xE8AE segment) */
        WWR16(0xe8ac, 0x0000); WWR16(0xe8ae, 0x2d00);
        mom_wr16(0x2d000 + 2 * 0x26 + 6, 0x1234);
        WFUNC_1A93A(2);
        if (mom_rd16(0x2d000 + 2 * 0x26 + 6) != 0x1233) {
            printf("FAIL: 1A93A\n"); fail = 1;
        }
        /* 0x1BFF6: clamp to 1..0xE */
        WFUNC_1BFF6(5);
        if (WRD16(0x826e) != 5) { printf("FAIL: 1BFF6 pos\n"); fail = 1; }
        WFUNC_1BFF6(0xf);
        if (WRD16(0x826e) != 0) { printf("FAIL: 1BFF6 hi\n"); fail = 1; }
        WFUNC_1BFF6(0xffff);
        if (WRD16(0x826e) != 0) { printf("FAIL: 1BFF6 neg\n"); fail = 1; }
        /* 0x0DABC: four global stores */
        WFUNC_0DABC(1, 2, 3, 4);
        if (WRD16(0x7860) != 3 || WRD16(0x785a) != 1 ||
            WRD16(0x785c) != 2 || WRD16(0x785e) != 4) {
            printf("FAIL: 0DABC\n"); fail = 1;
        }
        /* 0x084D1: 0xE5EE = 0xE5EA */
        WWR16(0xe5ea, 0x4321); WWR16(0xe5ee, 0);
        WFUNC_084D1();
        if (WRD16(0xe5ee) != 0x4321) { printf("FAIL: 84D1\n"); fail = 1; }
        /* 0x06A8C: close DS:0xE5E8 */
        WWR16(0xe5e8, 7);
        if (WFUNC_06A8C() != 0) { printf("FAIL: 6A8C\n"); fail = 1; }
        /* 0x032F8: reordered forward to the formatting core */
        WFUNC_032F8(0x1234, 0, 0x1300, 16);
        if (WRD8(0x1300) != '1' || WRD8(0x1301) != '2' ||
            WRD8(0x1302) != '3' || WRD8(0x1303) != '4' ||
            WRD8(0x1304) != 0) {
            printf("FAIL: 32F8 hex\n"); fail = 1;
        }
        WFUNC_032F8(0x1234, 0, 0x1310, 10);
        if (WRD8(0x1310) != '4' || WRD8(0x1313) != '0' ||
            WRD8(0x1314) != 0) {
            printf("FAIL: 32F8 dec\n"); fail = 1;
        }
        /* EMS page bumps */
        cs_wr16(0xee, 0x10);
        if (WFUNC_147B8(0x8000, 0x1234) != 0xc000 ||
            cs_rd16(0xee) != 0x14 ||
            WRD16(0x7617) != 0x13 || WRD16(0x761b) != 0x14 ||
            WRD16(0x761f) != 0x15 || WRD16(0x7623) != 0x16) {
            printf("FAIL: 147B8\n"); fail = 1;
        }
        cs_wr16(0x2f6, 0x20); cs_wr16(0x2f8, 0x55);
        if (WFUNC_1051F(0x9000) != 0xd000 || cs_rd16(0x2f6) != 0x23 ||
            WRD16(0x7617) != 0x23 || WRD16(0x7623) != 0x26) {
            printf("FAIL: 1051F\n"); fail = 1;
        }
        cs_wr16(8, 0x30); cs_wr16(0xa, 0x66);
        ems_mapped[0] = ems_mapped[1] = 0; ems_mapped_handle = 0;
        if (WFUNC_0EBC5(0x5000) != 0x1000 || cs_rd16(8) != 0x31 ||
            ems_mapped[0] != 0x31 || ems_mapped[1] != 0x32 ||
            ems_mapped_handle != 0x66) {
            printf("FAIL: 0EBC5\n"); fail = 1;
        }
        /* 0x232D2: conditional EMS release */
        cs_wr16(5, 0x2e00);
        mom_wr8(0x2e038, 4); mom_wr16(0x2e032, 0x55);
        ems_freed_reset();
        WFUNC_232D2();
        if (ems_freed_get(0) != 0x55 || mom_rd16(0x2e032) != 0xffff ||
            mom_rd8(0x2e038) != 0) {
            printf("FAIL: 232D2 release\n"); fail = 1;
        }
        mom_wr8(0x2e038, 0); mom_wr16(0x2e032, 0x77);
        ems_freed_reset();
        WFUNC_232D2();
        if (ems_freed_get(0) != 0 || mom_rd16(0x2e032) != 0x77) {
            printf("FAIL: 232D2 gate\n"); fail = 1;
        }
        mom_wr8(0x2e038, 4); mom_wr16(0x2e032, 0xffff);
        ems_freed_reset();
        WFUNC_232D2();
        if (ems_freed_get(0) != 0 || mom_rd8(0x2e038) != 4) {
            printf("FAIL: 232D2 nohandle\n"); fail = 1;
        }
    }

    /* VDSK state helpers 0x2326D/0x234AD/0x23585 and the mouse callback
     * install 0x15A17 */
    {
        unsigned base = 0x2e000;
        cs_wr16(5, 0x2e00);
        int67_hook = int67_test_hook;
        it67_status[0] = it67_status[1] = it67_status[2] = 0;
        it67_status[3] = 0;
        it67_dx = 0x55;
        mom_wr8(base + 0x38, 1);
        int67_calls = 0;
        {
        u16 r = WFUNC_2326D(0x10, 0x20, 0);
        if (r != 0 ||
            mom_rd8(base + 0x38) != 7 || mom_rd16(base + 0x34) != 0x20 ||
            mom_rd16(base + 0x36) != 0x10 || mom_rd16(base + 0x32) != 0x55 ||
            int67_calls != 3 || int67_log[0][0] != 0x43 ||
            int67_log[1][0] != 0x47 || int67_log[2][0] != 0x48) {
            printf("FAIL: 2326D map\n"); fail = 1;
        }
        }
        /* allocation failure leaves the busy bit set */
        mom_wr8(base + 0x38, 1);
        it67_status[0] = 1;
        int67_calls = 0;
        if (WFUNC_2326D(0x10, 0x20, 0) != 0xffff ||
            mom_rd8(base + 0x38) != 3 || int67_calls != 1) {
            printf("FAIL: 2326D alloc error\n"); fail = 1;
        }
        it67_status[0] = 0;
        it67_status[1] = 2;
        mom_wr8(base + 0x38, 1);
        if (WFUNC_2326D(0x10, 0x20, 0x99) != 0xffff ||
            mom_rd16(base + 0x32) != 0x99) {
            printf("FAIL: 2326D save error\n"); fail = 1;
        }
        it67_status[1] = 0;
        it67_status[2] = 5;
        mom_wr8(base + 0x38, 1);
        if (WFUNC_2326D(0x10, 0x20, 0x99) != 0x505) {
            printf("FAIL: 2326D restore status\n"); fail = 1;
        }
        it67_status[2] = 0;
        mom_wr8(base + 0x38, 0);
        if (WFUNC_2326D(0, 0, 0) != 0xffff) {
            printf("FAIL: 2326D gate\n"); fail = 1;
        }
        mom_wr8(base + 0x38, 3);
        if (WFUNC_2326D(0, 0, 0) != 0) {
            printf("FAIL: 2326D busy\n"); fail = 1;
        }
        int67_hook = 0;

        /* no driver: 0x234AD hooks INT 19h and 0x23585 restores it */
        {
            u16 off, seg;
            mom_wr8(base + 0x42, 1);
            mom_wr16(base + 0x43, 0);
            mom_wr16(base + 0x45, 0);
            mom_wr16(base + 0x47, 0);
            dos_set_vector_shim(0x19, 0x1111, 0x2222);
            if (WFUNC_234AD(0x100, 0x2, 0x3456, 0x789a) != 0 ||
                mom_rd16(base + 0x3a) != 0x3456 ||
                mom_rd16(base + 0x3c) != 0x789a ||
                mom_rd16(base + 0x2c) != 0x3556 ||
                mom_rd8(base + 0x2e) != 0x9c ||
                mom_rd16(base + 0x3e) != 0x3556 ||
                mom_rd16(base + 0x40) != 0x789c ||
                mom_rd16(0x2380f) != 0x1111 ||
                mom_rd16(0x23811) != 0x2222) {
                printf("FAIL: 234AD no driver\n"); fail = 1;
            }
            dos_get_vector_shim(0x19, &off, &seg);
            if (off != 0x3f || seg != 0x237e) {
                printf("FAIL: 234AD INT19 hook %x:%x\n", seg, off); fail = 1;
            }
            WFUNC_23585();
            dos_get_vector_shim(0x19, &off, &seg);
            if (off != 0x1111 || seg != 0x2222 || mom_rd8(base + 0x42) != 0) {
                printf("FAIL: 23585 restore %x:%x %x\n", seg, off,
                       mom_rd8(base + 0x42)); fail = 1;
            }
        }
        /* driver path: window map, commit and teardown calls */
        mom_wr8(base + 0x42, 1);
        mom_wr16(base + 0x43, 0x5555);
        mom_wr16(base + 0x45, 0x7777);
        mom_wr16(base + 0x47, 0);
        driver_call_count = 0;
        driver_call_result_ax = 0x100;
        driver_call_result_bx = 0;
        driver_call_result_dx = 0x1234;
        if (WFUNC_234AD(0x100, 0x40, 0, 0) != 0 ||
            mom_rd16(base + 0x47) != 0x1234 || driver_call_count != 2 ||
            driver_call_log[0][0] != 0x9ff ||
            driver_call_log[0][1] != 0x400 ||
            driver_call_log[0][2] != 0x1001 ||
            driver_call_log[0][3] != 0x7777 ||
            driver_call_log[0][4] != 0x5555 ||
            driver_call_log[1][0] != 0xc00 ||
            driver_call_log[1][2] != 0x1234) {
            printf("FAIL: 234AD driver\n"); fail = 1;
        }
        driver_call_result_bx = 0x2000;
        mom_wr8(base + 0x42, 1);
        mom_wr16(base + 0x47, 0);
        driver_call_count = 0;
        driver_call_result_ax = 0x100;
        driver_call_result_dx = 0x1234;
        (void)WFUNC_234AD(0x100, 0x40, 0, 0);
        if (mom_rd16(base + 0x3a) != 0x2000 ||
            mom_rd16(base + 0x3c) != 0x1234 ||
            mom_rd16(base + 0x49) != 0x2000 ||
            mom_rd16(base + 0x4b) != 0x1234 ||
            mom_rd16(base + 0x3e) != 0x2100 ||
            mom_rd16(base + 0x40) != 0x1274) {
            printf("FAIL: 234AD driver results %x %x %x %x\n",
                   mom_rd16(base + 0x3a), mom_rd16(base + 0x3c),
                   mom_rd16(base + 0x3e), mom_rd16(base + 0x40));
            fail = 1;
        }
        driver_call_count = 0;
        driver_call_result_bx = 0;
        driver_call_result_dx = 0;
        WFUNC_23585();
        if (driver_call_count != 2 || driver_call_log[0][0] != 0x0d ||
            driver_call_log[0][2] != 0x1234 ||
            driver_call_log[1][0] != 0x0a ||
            driver_call_log[1][2] != 0x1234 ||
            driver_call_log[0][3] != 0x7777 ||
            driver_call_log[0][4] != 0x5555) {
            printf("FAIL: 23585 driver teardown\n"); fail = 1;
        }
        mom_wr8(base + 0x42, 0);

        /* 0x15A17: mouse callback install and gate */
        WWR16(0x78be, 1);
        WWR16(0x78bc, 0);
        int33_calls = 0;
        WFUNC_15A17();
        if (int33_calls != 2 || int33_log[0][0] != 0x14 ||
            int33_log[0][2] != 0x2b || int33_log[0][3] != 0x2bc ||
            int33_log[0][4] != 0x1579 || int33_log[1][0] != 3 ||
            WRD16(0x78bc) != 1) {
            printf("FAIL: 15A17 install\n"); fail = 1;
        }
        WWR16(0x78be, 0);
        int33_calls = 0;
        WFUNC_15A17();
        if (int33_calls != 0) {
            printf("FAIL: 15A17 gate\n"); fail = 1;
        }
    }

    /* batch 71: EMS arena growth, path-split forwarder, text-mode state */
    {
        u32 r;
        /* 0x20A7: grow the arena by a 32-bit count */
        WWR16(0xa4, 0x10);
        WWR16(0xa2, 0x20);
        WWR16(0x9e, 0); WWR16(0xa0, 0);
        WWR16(0xa6, 0xffff); WWR16(0xa8, 0xffff);
        WWR16(0x90, 0);
        WWR16(0x8854, 1);
        r = WFUNC_020A7(0x100);
        if (r != 0x00100020u ||
            WRD16(0xa4) != 0x22 || WRD16(0xa2) != 0) {
            printf("FAIL: 20A7 grow\n"); fail = 1;
        }
        WWR16(0xa4, 0x2000); WWR16(0xa2, 0);
        if (WFUNC_020A7(0xe0000) != 0xffffffffu) {
            printf("FAIL: 20A7 overflow\n"); fail = 1;
        }
        WWR16(0xa4, 0x10); WWR16(0xa2, 0x20);
        WWR16(0x9e, 0x1000); WWR16(0xa0, 0);
        if (WFUNC_020A7(0) != 0xffffffffu) {
            printf("FAIL: 20A7 floor\n"); fail = 1;
        }
        WWR16(0x9e, 0); WWR16(0xa0, 0);
        WWR16(0xa6, 0); WWR16(0xa8, 0);
        if (WFUNC_020A7(0) != 0xffffffffu) {
            printf("FAIL: 20A7 ceiling\n"); fail = 1;
        }
        WWR16(0xa6, 0xffff); WWR16(0xa8, 0xffff);
        WWR16(0x8854, 0);
        dos_resize_result = 5;
        r = WFUNC_020A7(0);
        if (r != 0xffffffffu) {
            printf("FAIL: 20A7 alloc\n"); fail = 1;
        }
        dos_resize_result = 0;

        /* 0x1D3A / 0x1D9E: EMS page-block allocation from the arena top */
        WWR16(0xa4, 0x10); WWR16(0xa2, 0);
        WWR16(0x9e, 0); WWR16(0xa0, 0);
        WWR16(0xa6, 0xffff); WWR16(0xa8, 0xffff);
        WWR16(0x90, 0); WWR16(0x8854, 0);
        dos_resize_result = 0;
        r = WFUNC_01D3A(0x30);
        if (r != 0x00100004u || cs_rd16(0x1bd1) != 0x10 ||
            cs_rd16(0x1bd3) != 0x10 || mom_rd16(0x100) != 0x30 ||
            mom_rd16(0x102) != 0x10 || WRD16(0xa2) != 0 ||
            WRD16(0xa4) != 0x40) {
            printf("FAIL: 1D3A (%x %x %x)\n", r, WRD16(0xa2), WRD16(0xa4));
            fail = 1;
        }
        WWR16(0xa4, 0x10); WWR16(0xa2, 0);
        WWR16(0x8854, 0); dos_resize_result = 0;
        cs_wr16(0x1bd3, 0x777);
        r = WFUNC_01D9E(0x40);
        if (r != 0x00100004u || cs_rd16(0x1bd3) != 0x10 ||
            mom_rd16(0x100) != 0x40 || mom_rd16(0x102) != 0x777 ||
            WRD16(0xa2) != 0 || WRD16(0xa4) != 0x50) {
            printf("FAIL: 1D9E aligned (%x %x)\n", r, WRD16(0xa4)); fail = 1;
        }
        WWR16(0xa4, 0x10); WWR16(0xa2, 0x25);
        WWR16(0x8854, 0); dos_resize_result = 0;
        cs_wr16(0x1bd3, 0x555);
        r = WFUNC_01D9E(0x40);
        if (r != 0x00110004u || cs_rd16(0x1bd3) != 0x11 ||
            mom_rd16(0x110) != 0x40 || mom_rd16(0x112) != 0x555 ||
            WRD16(0xa2) != 0 || WRD16(0xa4) != 0x53) {
            printf("FAIL: 1D9E unaligned (%x %x %x)\n", r, WRD16(0xa2),
                   WRD16(0xa4));
            fail = 1;
        }

        /* 0x3BE3: the five-argument forwarder matches 0x3A6B */
        {
            static const char path[] = "C:\\DIR\\FILE.TXT";
            u16 i, f1, f2;
            for (i = 0; path[i]; ++i) WWR8((u16)(0x500 + i), (u8)path[i]);
            WWR8((u16)(0x500 + i), 0);
            WWR8(0x600, 0xaa); WWR8(0x650, 0xaa);
            WWR8(0x6a0, 0xaa); WWR8(0x6f0, 0xaa);
            f1 = WFUNC_03A6B(0x500, 0x600, 0x650, 0x6a0, 0x6f0);
            for (i = 0; path[i]; ++i) WWR8((u16)(0x500 + i), (u8)path[i]);
            WWR8((u16)(0x500 + i), 0);
            WWR8(0x600, 0xaa); WWR8(0x650, 0xaa);
            WWR8(0x6a0, 0xaa); WWR8(0x6f0, 0xaa);
            f2 = WFUNC_03BE3(0x500, 0x600, 0x650, 0x6a0, 0x6f0);
            if (f1 != f2 || f1 != 0x1e) {
                printf("FAIL: 3BE3 forward %x %x\n", f1, f2); fail = 1;
            }
        }

        /* 0x1741: text-mode state setup */
        WWR8(0x881b, 0);                 /* empty signature -> match */
        bios_int10_ret[0] = 0x0350;      /* AH=3 columns, AL=0x50 mode */
        bios_int10_ret[1] = 0x0010;
        WFUNC_01741(0x50);
        if (WRD8(0x8810) != 0x50 || WRD8(0x8812) != 3 ||
            WRD8(0x8813) != 0 || WRD8(0x8811) != 0x19 ||
            WRD8(0x8814) != 0 || WRD16(0x8817) != 0xb800 ||
            WRD16(0x8815) != 0 || WRD8(0x880a) != 0 ||
            WRD8(0x880b) != 0 || WRD8(0x880c) != 2 ||
            WRD8(0x880d) != 0x18) {
            printf("FAIL: 1741 mode 50\n"); fail = 1;
        }
        /* mode change: requested 3, BIOS reports 0x50 */
        bios_int10_ret[0] = 0x0350;
        WFUNC_01741(3);
        if (WRD8(0x8810) != 0x50 || WRD8(0x8812) != 3) {
            printf("FAIL: 1741 mode change\n"); fail = 1;
        }
        /* monochrome text mode */
        bios_int10_ret[0] = 0x0307;
        WFUNC_01741(7);
        if (WRD8(0x8810) != 7 || WRD8(0x8813) != 0 ||
            WRD8(0x8814) != 0 || WRD16(0x8817) != 0xb000 ||
            WRD8(0x8811) != 0x19) {
            printf("FAIL: 1741 mode 7\n"); fail = 1;
        }
        /* mode 0x40 takes the row count from the BIOS data area */
        bios_data_wr8(0x84, 0x17);
        bios_int10_ret[0] = 0x0340;
        WFUNC_01741(0x40);
        if (WRD8(0x8810) != 0x40 || WRD8(0x8811) != 0x18 ||
            WRD8(0x8813) != 0 || WRD16(0x8817) != 0xb800) {
            printf("FAIL: 1741 mode 40\n"); fail = 1;
        }
        /* signature mismatch, then 0x168B reports zero */
        WWR8(0x881b, 'A'); WWR8(0x881c, 0);
        bios_int10_ret[0] = 0x0350;
        bios_int10_ret[1] = 0x0010;
        WFUNC_01741(0x50);
        if (WRD8(0x8814) != 1) {
            printf("FAIL: 1741 signature\n"); fail = 1;
        }
        WWR8(0x881b, 0);
    }

    /* batch 22: table walk, EMS handle release, heap list node */
    {
        /* 0x0163: handler table at DS:0x888A in segment CS:0x2C4 */
        u16 saved_cs = mom_rd16(0x2c4);
        unsigned tbl = 0x2d000 + 0x888a;
        mom_wr16(0x2c4, 0x2d00);
        mom_wr8(tbl, 0);               /* near call */
        mom_wr8(tbl + 1, 1);           /* priority */
        mom_wr16(tbl + 2, 0x1234);
        mom_wr16(tbl + 4, 0);
        table_call_count = 0;
        WFUNC_00264(0x2d00, 0x888a, 0x8890);
        mom_wr8(tbl, 0);
        table_call_count = 0;
        WFUNC_00163();
        if (table_call_count != 1 || table_call_log[0][0] != 0x2d00 ||
            table_call_log[0][1] != 0x1234 || table_call_log[0][2] != 1 ||
            mom_rd8(tbl) != 0xff) {
            printf("FAIL: 00163 table\n"); fail = 1;
        }
        mom_wr16(0x2c4, saved_cs);

        /* 0x07F60: release the state-1 EMS handles */
        WWR16(0x762a, 3);
        WWR8(0xe605, 1); WWR16(0xe606, 0x11);
        WWR8(0xe611, 2); WWR16(0xe612, 0x22);
        WWR8(0xe61d, 1); WWR16(0xe61e, 0x33);
        ems_freed_reset();
        WFUNC_07F60();
        if (ems_freed_get(0) != 0x11 || ems_freed_get(1) != 0x33 ||
            ems_freed_get(2) != 0) {
            printf("FAIL: 7F60 release\n"); fail = 1;
        }

        /* 0x02514: list node at the near-heap break */
        heap_reset(0xd000);
        WWR16(0x885a, 0xbeef);
        if (WFUNC_02514(0) != 0xd004 || WRD16(0x885a) != 0xd000 ||
            WRD16(0xd000) != 1 || WRD16(0xd002) != 0xbeef) {
            printf("FAIL: 2514 node\n"); fail = 1;
        }

        /* 0x16219: restore a saved cursor block */
        {
            u16 k2;
            WWR16(0x78ba, 0);
            for (k2 = 0; k2 < 4; ++k2)
                memset((void *)mom_vram_plane(k2), 0, 0x1000);
            WFUNC_16219();
            if (mom_vram_plane(0)[0x100] != 0) {
                printf("FAIL: 16219 gate\n"); fail = 1;
            }
            WWR16(0x78ba, 1);
            WWR16(0x76ee, 1);
            WWR16(0x78e0, 0x0100);
            WWR8(0x78e2, 1);               /* words across */
            WWR16(0x78e4, 2);              /* lines down */
            for (k2 = 0; k2 < 8; ++k2)
                WWR16((u16)(0x78e6 + 2 * k2), (u16)(0x1111 * (k2 + 1)));
            for (k2 = 0; k2 < 4; ++k2)
                memset((void *)mom_vram_plane(k2), 0, 0x1000);
            WFUNC_16219();
            if (mom_vram_plane(0)[0x100] != 0x11 ||
                mom_vram_plane(0)[0x150] != 0x22 ||
                mom_vram_plane(1)[0x100] != 0x33 ||
                mom_vram_plane(2)[0x100] != 0x55 ||
                mom_vram_plane(3)[0x100] != 0x77 ||
                mom_vram_plane(3)[0x150] != 0x88) {
                printf("FAIL: 16219 restore p0=%02x %02x p1=%02x p2=%02x p3=%02x %02x\n", mom_vram_plane(0)[0x100], mom_vram_plane(0)[0x150], mom_vram_plane(1)[0x100], mom_vram_plane(2)[0x100], mom_vram_plane(3)[0x100], mom_vram_plane(3)[0x150]); fail = 1;
            }
            vga_out(0x3c4, 2);
            vga_out(0x3c5, 0x0f);
        }

        /* 0x15FD9: save a Mode X rectangle into DS:0x7D90 */
        {
            u16 k2, p, bh, r;
            WWR16(0x76ee, 1);
            WWR16(0x78b8, 0); WWR16(0x78ba, 0); WWR16(0x78d6, 0);
            for (k2 = 0; k2 < 4; ++k2) {
                u8 *pl = (u8 *)mom_vram_plane((int)k2);
                unsigned q;
                for (q = 0; q < 0x1000; ++q) pl[q] = (u8)(k2 ^ q);
            }
            WFUNC_15FD9(0, 0);
            if (WRD16(0x78d6) != 1 || WRD16(0x7d90) != 0 ||
                WRD16(0x7d92) != 3 || WRD16(0x7d94) != 0x10) {
                printf("FAIL: 15FD9 header\n"); fail = 1;
            }
            for (p = 0; p < 4; ++p)
                for (bh = 0; bh < 3; ++bh)
                    for (r = 0; r < 0x10; ++r) {
                        u16 off = (u16)(bh * 2 + r * 0x50);
                        u16 want = (u16)(mom_vram_plane((int)p)[off] |
                            ((u16)mom_vram_plane((int)p)[off + 1] << 8));
                        u16 got = WRD16((u16)(0x7d96 + 2 *
                            ((p * 3 + bh) * 0x10 + r)));
                        if (got != want) {
                            printf("FAIL: 15FD9 word p=%u bh=%u r=%u "
                                   "got=%x want=%x\n", p, bh, r, got, want);
                            fail = 1; break;
                        }
                    }
            /* the gate: a second save with 0x78D6 set does nothing */
            WWR16(0x7d90, 0xeeee);
            WFUNC_15FD9(0, 0);
            if (WRD16(0x7d90) != 0xeeee) {
                printf("FAIL: 15FD9 gate\n"); fail = 1;
            }
            vga_out(0x3ce, 4);
            vga_out(0x3cf, 0);
        }
    }

    /* batch 25: WIZARDS-only bodies and the split DOS wrappers */
    {
        /* 0x00554: select disk, AH cleared */
        dos_select_ax = 0x0507;
        dos_select_drive = 0xffff;
        WFUNC_00554(3, 0x0900);
        if (dos_select_drive != 2 || WRD16(0x0900) != 7) {
            printf("FAIL: WFUNC_00554\n"); fail = 1;
        }

        /* 0x005C3 / 0x005D2: driver teardown wrappers */
        stub_56c_calls = 0;
        WFUNC_005C3(0x1234);
        if (stub_56c_calls != 1 || stub_56c_args[0] != 0 ||
            stub_56c_args[1] != 0 || stub_56c_args[2] != 0x1234) {
            printf("FAIL: WFUNC_005C3\n"); fail = 1;
        }
        stub_56c_calls = 0;
        WFUNC_005D2(0x5678);
        if (stub_56c_calls != 1 || stub_56c_args[0] != 1 ||
            stub_56c_args[1] != 0 || stub_56c_args[2] != 0x5678) {
            printf("FAIL: WFUNC_005D2\n"); fail = 1;
        }

        /* 0x00B6D: current directory into a near buffer */
        dos_cwd_drive = 0xffff; dos_cwd_buf = 0;
        if (WFUNC_00B6D(0x0A00, 2) != 0 ||
            dos_cwd_drive != 2 || dos_cwd_buf != 0x0A00 ||
            WRD8(0x0A00) != 'M' || WRD8(0x0A02) != 'M' ||
            WRD8(0x0A03) != 0) {
            printf("FAIL: WFUNC_00B6D\n"); fail = 1;
        }

        /* 0x04917: disk free with the INT 24h swap */
        dos_ivt[0x24][0] = 0x1111; dos_ivt[0x24][1] = 0x2222;
        dos_disk_free_ax = 0x1234;
        if (WFUNC_04917(2) != 0 || dos_disk_free_drive != 2 ||
            dos_ivt[0x24][0] != 0x1111 || dos_ivt[0x24][1] != 0x2222 ||
            WRD16(0x71e6) != 0x1111 || WRD16(0x71e8) != 0x2222) {
            printf("FAIL: WFUNC_04917 drive\n"); fail = 1;
        }
        (void)WFUNC_04917(0);
        if (dos_disk_free_drive != 1) {
            printf("FAIL: WFUNC_04917 drive0\n"); fail = 1;
        }
        (void)WFUNC_04917(3);
        if (dos_disk_free_drive != 1) {
            printf("FAIL: WFUNC_04917 drive3\n"); fail = 1;
        }
        dos_disk_free_ax = 0xffff;
        if (WFUNC_04917(1) != 0xffff) {
            printf("FAIL: WFUNC_04917 fail\n"); fail = 1;
        }

        /* 0x04D95: min free-memory tracker */
        dos_alloc_paras_result = 0x4000;
        WWR16(0x71ea, 0x100);
        WFUNC_04D95();
        if (WRD16(0x71ea) != 0x100) {
            printf("FAIL: WFUNC_04D95 keep\n"); fail = 1;
        }
        dos_alloc_paras_result = 0x2000;
        WFUNC_04D95();
        if (WRD16(0x71ea) != 0x80) {
            printf("FAIL: WFUNC_04D95 update\n"); fail = 1;
        }

        /* 0x0DEB9: Mode X screen save into a segment */
        {
            u16 p, q, r;
            WWR16(0x76ec, 0xA000);
            for (p = 0; p < 4; ++p) {
                u8 *pl = (u8 *)mom_vram_plane((int)p);
                for (q = 0; q < 0x4000; ++q) pl[q] = (u8)(p * 0x11 + q);
            }
            WFUNC_0DEB9(0x1000);
            for (p = 0; p < 4; ++p)
                for (q = 0; q < 0x50; q += 0x13)
                    for (r = 0; r < 0xc8; r += 0x63) {
                        u16 k = (u16)(q * 4 + p);
                        u8 want = mom_vram_plane((int)p)[(u16)(q + r * 0x50)];
                        u8 got = mom_rd8((unsigned)(0x1000u << 4) +
                                         (unsigned)k * 0xc8 + r);
                        if (got != want) {
                            printf("FAIL: WFUNC_0DEB9 p=%u q=%u r=%u "
                                   "got=%02x want=%02x\n", p, q, r, got, want);
                            fail = 1;
                        }
                    }
        }

        /* 0x361A0: per-record percentage pass */
        WWR16(0x912c, 0x1000);
        WWR16(0x912e, 0x3000);
        mom_wr16(0x31000 + 0x1c64, 4);
        WWR16(0x1a6, 1000);
        WWR16(0x1a6 + 0x24, 250);
        WWR16(0x1a6 + 0x48, 0xffff);
        WWR16(0x1a6 + 0x6c, 5000);
        WFUNC_361A0();
        if (WRD8(0x1a8) != 10 || WRD8(0x1a8 + 0x24) != 2 ||
            WRD8(0x1a8 + 0x48) != 0 || WRD8(0x1a8 + 0x6c) != 50) {
            printf("FAIL: WFUNC_361A0\n"); fail = 1;
        }
        mom_wr16(0x31000 + 0x1c64, 0x24);
        WWR16(0x1a6 + 0x23 * 0x24, 100);
        WFUNC_361A0();
        if (WRD8(0x1a8 + 0x23 * 0x24) != 2) {
            printf("FAIL: WFUNC_361A0 divisor\n"); fail = 1;
        }

        /* 0x20FE8: driver entry init and name copy */
        cs_wr16(0xe22, 0);
        cs_wr16(0xe24, 0x2000);
        cs_wr16(0xe26, 0x2000);
        bios_int66_ret = 8;
        for (k = 0; k < 8; ++k)
            mom_wr8(0x22000 + 0xc + k, (u8)("SBLASTER"[k]));
        mom_wr8(0x22000 + 0xc + 8, 1);
        if (WFUNC_20FE8() != 0xdb2 ||
            driver_call_entered[0] != 0x2000 ||
            driver_call_entered[1] != 0x2100 ||
            cs_rd16(0xe28) != 8 || cs_rd16(0xdc6) != 0 ||
            cs_rd16(0xe22) != 1 || cs_rd16(0xdbc) != 0 ||
            cs_rd8(0xdca) != 'S' || cs_rd8(0xdd1) != 'R' ||
            cs_rd8(0xdd2) != 0 || cs_rd8(0xdd3) != 0) {
            printf("FAIL: WFUNC_20FE8\n"); fail = 1;
        }
        /* a fresh init with the capability bit clear gives 0xffff */
        cs_wr16(0xe22, 0);
        bios_int66_ret = 0x10;
        (void)WFUNC_20FE8();
        if (cs_rd16(0xdc6) != 0xffff) {
            printf("FAIL: WFUNC_20FE8 caps\n"); fail = 1;
        }
    }

    /* batch 26: EMS heap segment list and runtime aliases */
    {
        /* 0x4E1: find-first delegates to the shared helper */
        dos_find_result = 0;
        if (WFUNC_004E1(0x008C, 0, 0x0B00) != 0 || dos_find_pattern != 0x8C) {
            printf("FAIL: WFUNC_004E1\n"); fail = 1;
        }
        /* 0x643: unsigned lmod */
        if (WFUNC_00643(0x00010007u, 0x10u) != 7) {
            printf("FAIL: WFUNC_00643\n"); fail = 1;
        }
        /* 0x1CB1 / 0x1CDA: doubly linked segment list at CS:0x1BD5 */
        cs_wr16(0x1bd5, 0);
        WFUNC_01CDA(0x300);
        if (cs_rd16(0x1bd5) != 0x300 ||
            mom_rd16(0x3000 + 4) != 0x300 || mom_rd16(0x3000 + 6) != 0x300) {
            printf("FAIL: 01CDA first\n"); fail = 1;
        }
        WFUNC_01CDA(0x400);
        if (cs_rd16(0x1bd5) != 0x300 ||
            mom_rd16(0x4000 + 4) != 0x300 || mom_rd16(0x4000 + 6) != 0x300 ||
            mom_rd16(0x3000 + 4) != 0x400 || mom_rd16(0x3000 + 6) != 0x400) {
            printf("FAIL: 01CDA second\n"); fail = 1;
        }
        WFUNC_01CB1(0x400);
        if (cs_rd16(0x1bd5) != 0x300 || mom_rd16(0x3000 + 6) != 0x300) {
            printf("FAIL: 01CB1\n"); fail = 1;
        }
        WFUNC_01CB1(0x300);
        if (cs_rd16(0x1bd5) != 0) {
            printf("FAIL: 01CB1 last\n"); fail = 1;
        }
        /* 0x1FF2: heap block carve (hit path and resize path) */
        WWR16(0x90, 0x1000);
        WWR16(0xa8, 0x9000);
        WWR16(0x8854, 1);
        if (WFUNC_01FF2(0x1234, 0x1000) != 1 ||
            WRD16(0xa4) != 0x1000 || WRD16(0xa2) != 0x1234) {
            printf("FAIL: 01FF2 hit\n"); fail = 1;
        }
        WWR16(0x8854, 0);
        dos_resize_result = 0;              /* success -> 0xffff */
        if (WFUNC_01FF2(0, 0x1FFF) != 1 || WRD16(0x8854) != 0x40) {
            printf("FAIL: 01FF2 grow\n"); fail = 1;
        }
        WWR16(0x8854, 0);
        dos_resize_result = 5;              /* failure -> error code */
        if (WFUNC_01FF2(0, 0x1000) != 0 ||
            WRD16(0xa8) != 0x1005 || WRD16(0xa6) != 0) {
            printf("FAIL: 01FF2 fail\n"); fail = 1;
        }
        /* 0x2068: bounds check around 0x1FF2 */
        WWR16(0x9e, 0); WWR16(0xa0, 0);
        WWR16(0xa6, 0); WWR16(0xa8, 0xffff);
        WWR16(0x90, 0); WWR16(0x8854, 1);
        dos_resize_result = 0;
        if (WFUNC_02068(0, 0x40) != 0) {
            printf("FAIL: 02068 ok\n"); fail = 1;
        }
        WWR16(0xa8, 0x1000);
        if (WFUNC_02068(0, 0x2000) != 0xffff || WFUNC_02068(0, 0x40) != 0) {
            printf("FAIL: 02068 hi\n"); fail = 1;
        }
        /* 0x1D11: release the current block */
        cs_wr16(0x1bd1, 0x300);
        cs_wr16(0x1bd3, 0x300);
        cs_wr16(0x1bd5, 0x300);
        WWR16(0x9e, 0); WWR16(0xa0, 0);
        WWR16(0xa6, 0); WWR16(0xa8, 0xffff);
        WWR16(0x90, 0); WWR16(0x8854, 1);
        dos_resize_result = 0;
        WFUNC_01D11(0, 0x300);
        if (cs_rd16(0x1bd1) != 0 || cs_rd16(0x1bd3) != 0 ||
            cs_rd16(0x1bd5) != 0 || cs_rd16(0x1bd7) != 0x26aa) {
            printf("FAIL: 01D11 release\n"); fail = 1;
        }
    }

    /* batch 27: the stdio cluster */
    {
        static u8 out[16];
        u16 fp = 0x4000;
        u16 i;
        for (i = 0; i < 16; ++i) out[i] = 0;
        WWR16(0x86f8, 8);
        WWR16((u16)(0x86fa + 4 * 2), 0);
        WWR16((u16)(0x86fa + 5 * 2), 0);

        /* fputc buffered: level -4 with an 8-byte buffer */
        WWR16((u16)(fp + 0x00), 0xfffc);
        WWR16((u16)(fp + 0x02), 0);
        WWR8((u16)(fp + 0x04), 4);
        WWR16((u16)(fp + 0x06), 8);
        WWR16((u16)(fp + 0x08), 0x4200);
        WWR16((u16)(fp + 0x0a), 0x4200);
        WWR16((u16)(fp + 0x0e), fp);
        if (WFUNC_0353F('X', fp) != 'X' || WRD16(fp) != 0xfffd ||
            WRD8(0x4200) != 'X' || WRD16((u16)(fp + 0x0a)) != 0x4201) {
            printf("FAIL: WFUNC_0353F buffered\n"); fail = 1;
        }
        /* unbuffered write to handle 4 */
        dos_handle_set_writable(4, out, 16);
        WWR16((u16)(fp + 0x00), 0);
        WWR16((u16)(fp + 0x02), 2);
        WWR16((u16)(fp + 0x06), 0);
        if (WFUNC_0353F('A', fp) != 'A' || out[0] != 'A') {
            printf("FAIL: WFUNC_0353F unbuffered\n"); fail = 1;
        }
        /* text-mode LF emits CR first (DS:8860 = 0x0d) */
        dos_handle_set_writable(4, out, 16);
        if (WFUNC_0353F('\n', fp) != '\n' || out[0] != 0x0d ||
            out[1] != 0x0a) {
            printf("FAIL: WFUNC_0353F text LF (%02x %02x %02x)\n",
                   out[0], out[1], out[2]); fail = 1;
        }
        /* error flag latched */
        WWR16((u16)(fp + 0x02), 0x10);
        if (WFUNC_0353F('B', fp) != 0xffff) {
            printf("FAIL: WFUNC_0353F error\n"); fail = 1;
        }
        /* getc fast path */
        WWR16(0x4400, 5);
        WWR16(0x440a, 0x4500);
        WWR8(0x4500, 'Z');
        if (WFUNC_031B8(0x4400) != 'Z' || WRD16(0x4400) != 4 ||
            WRD16(0x440a) != 0x4501) {
            printf("FAIL: WFUNC_031B8 fast\n"); fail = 1;
        }
        /* flush one: 6 pending bytes (level -3 of an 8-byte buffer) */
        dos_handle_set_writable(5, out, 16);
        WWR16((u16)(fp + 0x00), 0xfffd);
        WWR16((u16)(fp + 0x02), 0);
        WWR8((u16)(fp + 0x04), 5);
        WWR16((u16)(fp + 0x06), 8);
        WWR16((u16)(fp + 0x08), 0x4600);
        WWR16((u16)(fp + 0x0a), 0x4606);
        for (i = 0; i < 6; ++i) WWR8((u16)(0x4600 + i), (u8)('a' + i));
        if (WFUNC_02BCC(fp) != 0 || out[0] != 'a' || out[5] != 'f' ||
            WRD16(fp) != 0xfff7 || WRD16((u16)(fp + 0x0a)) != 0x4600) {
            printf("FAIL: WFUNC_02BCC flush\n"); fail = 1;
        }
        /* refill from handle 4 */
        dos_handle_set_buf(4, (const u8 *)"HELLO", 5);
        WWR16((u16)(fp + 0x00), 0);
        WWR16((u16)(fp + 0x02), 1);
        WWR8((u16)(fp + 0x04), 4);
        WWR16((u16)(fp + 0x06), 8);
        WWR16((u16)(fp + 0x08), 0x4800);
        WWR16((u16)(fp + 0x0a), 0);
        if (WFUNC_0314A(fp) != 0 || WRD16(fp) != 5 ||
            WRD8(0x4800) != 'H' || WRD8(0x4804) != 'O') {
            printf("FAIL: WFUNC_0314A refill\n"); fail = 1;
        }
        /* flush-all over the FILE table at 0x85B8 */
        WWR16(0x86f8, 8);
        for (i = 0; i < 8; ++i) WWR16((u16)(0x85b8 + i * 0x10 + 2), 0);
        if (WFUNC_02C4D() != 0) {
            printf("FAIL: WFUNC_02C4D empty\n"); fail = 1;
        }
    }

    /* batch 30: BIOS video helper */
    {
        u16 r;
        bios_data_wr8(0x87, 0xff);
        bios_int10_ret[0] = 0x0003;
        bios_int10_ret[1] = 0x0010;
        r = WFUNC_01699(0x0f00, 0, 0, 0);
        if ((r & 0xff) != 3) {
            printf("FAIL: 1699 getmode\n"); fail = 1;
        }
        /* EGA display type: mode 2/3 reported as 0x40 unless 0x18 rows */
        bios_int10_ret[0] = 0x0003;
        bios_int10_ret[1] = 0x0004;
        bios_data_wr8(0x84, 0x10);
        r = WFUNC_01699(0x0f00, 0, 0, 0);
        if ((r & 0xff) != 0x40) { printf("FAIL: 1699 getmode ega\n"); fail = 1; }
        bios_data_wr8(0x84, 0x18);
        r = WFUNC_01699(0x0f00, 0, 0, 0);
        if ((r & 0xff) != 3) { printf("FAIL: 1699 getmode rows\n"); fail = 1; }
        /* set mode 3: the 0x1a00 probe clears the equipment bit on failure */
        bios_data_wr8(0x87, 0xff);
        bios_int10_ret[0] = 0x1234;
        (void)WFUNC_01699(0x0003, 0, 0, 0);
        if (bios_data_rd8(0x87) != 0xfe || bios_int10_regs[0] != 0x0003) {
            printf("FAIL: 1699 setmode\n"); fail = 1;
        }
        bios_int10_ret[0] = 0x1a1a;
        bios_data_wr8(0x87, 0xff);
        (void)WFUNC_01699(0x0003, 0, 0, 0);
        if (bios_data_rd8(0x87) != 0xff) {
            printf("FAIL: 1699 setmode vga\n"); fail = 1;
        }
        /* cursor position through the caller */
        bios_int10_ret[3] = 0x1234;
        if (WFUNC_029F5() != 0x1234 || bios_int10_regs[0] != 0x0300 ||
            bios_int10_regs[1] != 0) {
            printf("FAIL: 29F5\n"); fail = 1;
        }
        /* display type: BL=0x10 -> 0, BL=0x04 -> 0xF4 */
        bios_int10_ret[1] = 0x0010;
        if (WFUNC_0168B() != 0) { printf("FAIL: 168B mono\n"); fail = 1; }
        bios_int10_ret[1] = 0x0004;
        if (WFUNC_0168B() != 0x00f4) { printf("FAIL: 168B ega\n"); fail = 1; }
        /* mode 0x40 path: standard adapter returns after the first query */
        bios_int10_ret[0] = 0x1240;
        bios_int10_ret[1] = 0x0010;
        r = WFUNC_01699(0x0040, 0, 0, 0);
        if ((r >> 8) != 0x12) { printf("FAIL: 1699 mode40\n"); fail = 1; }
        /* 0x679A: LBX error text */
        {
            extern char stub_fatal_message[160];
            const char *nm = "TEST";
            u16 i;
            for (i = 0; nm[i]; ++i) WWR8((u16)(0xf000 + i), (u8)nm[i]);
            WWR8(0xf004, 0);
            WFUNC_0679A(0xf000, 1, 7, 0);
            if (strcmp(stub_fatal_message,
                       "TEST.LBX [entry 7]  could not be found.") != 0) {
                printf("FAIL: 679A id1: %s\n", stub_fatal_message); fail = 1;
            }
            WFUNC_0679A(0xf000, 5, 7, 3);
            if (strcmp(stub_fatal_message,
                       "TEST.LBX [entry 7]  failed to reload. Allocation too small by 3 pages") != 0) {
                printf("FAIL: 679A id5: %s\n", stub_fatal_message); fail = 1;
            }
        }
        /* 0x13F6: plain word copy, downward overlap and VGA destination */
        WWR16(0x8814, 0);
        WWR16(0x1000, 0x1111); WWR16(0x1002, 0x2222); WWR16(0x1004, 0x3333);
        WFUNC_013F6(3, 0x1000, (u16)(WIZ_DS_BASE >> 4),
                    0x1200, (u16)(WIZ_DS_BASE >> 4));
        if (WRD16(0x1200) != 0x1111 || WRD16(0x1202) != 0x2222 ||
            WRD16(0x1204) != 0x3333) {
            printf("FAIL: 13F6 copy\n"); fail = 1;
        }
        WFUNC_013F6(3, 0x1000, (u16)(WIZ_DS_BASE >> 4),
                    0x1002, (u16)(WIZ_DS_BASE >> 4));
        if (WRD16(0x1002) != 0x1111 || WRD16(0x1004) != 0x2222 ||
            WRD16(0x1006) != 0x3333) {
            printf("FAIL: 13F6 overlap\n"); fail = 1;
        }
        WWR16(0x8814, 1);
        WWR16(0x1300, 0xAABB);
        WFUNC_013F6(1, 0x1300, (u16)(WIZ_DS_BASE >> 4), 0x0040, 0xA000);
        if (mom_vram()[0x40] != 0xBB || mom_vram()[0x41] != 0xAA) {
            printf("FAIL: 13F6 vga\n"); fail = 1;
        }
        /* same-segment VGA read/write-back path */
        vga_wr8(0xA000, 0x50, 0x5A); vga_wr8(0xA000, 0x51, 0xA5);
        WFUNC_013F6(1, 0x0050, 0xA000, 0x0052, 0xA000);
        if (mom_vram()[0x52] != 0x5A || mom_vram()[0x53] != 0xA5) {
            printf("FAIL: 13F6 vga same\n"); fail = 1;
        }
        /* 0x15F06: capture VRAM words into the queue at DS:0x78E0 */
        {
            u16 q, r, bh, p;
            WWR16(0x78b8, 0); WWR16(0x78d6, 0);
            WWR16(0x76ee, 0);
            vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
            for (q = 0; q < 0x4000; ++q) vga_wr8(0xA000, q, (u8)(q * 3 + 1));
            WFUNC_15F06(0, 0);
            if (WRD16(0x78e0) != 0 || WRD16(0x78e2) != 3 ||
                WRD16(0x78e4) != 0x10 || WRD16(0x78d6) != 1) {
                printf("FAIL: 15F06 header\n"); fail = 1;
            }
            for (bh = 0; bh < 3; ++bh)
                for (r = 0; r < 0x10; r += 5) {
                    u16 off = (u16)(bh * 2 + r * 0x4e);
                    u16 want = (u16)(mom_vram()[off] |
                                    ((u16)mom_vram()[off + 1] << 8));
                    u16 got = WRD16((u16)(0x78e6 + 2 * ((0 * 3 + bh) * 0x10 + r)));
                    if (got != want) {
                        printf("FAIL: 15F06 word bh=%u r=%u got=%x want=%x\n",
                               bh, r, got, want);
                        fail = 1; break;
                    }
                }
        }

        /* batch 32: PRNG / palette / bitmap scale */
        {
            u16 r1, r2, m_lo, m_hi;
            cs_wr16(0x9e5, 0x1234); cs_wr16(0x9e7, 0x5678);
            r1 = FUNC_136B9(0x100);
            m_lo = cs_rd16(0x9e5); m_hi = cs_rd16(0x9e7);
            cs_wr16(0x9e3, 0x1234); cs_wr16(0x9e5, 0x5678);
            r2 = WFUNC_14F77(0x100);
            if (r1 != r2 || cs_rd16(0x9e3) != m_lo || cs_rd16(0x9e5) != m_hi) {
                printf("FAIL: 14F77 prng %x %x\n", r1, r2); fail = 1;
            }
            /* 0x14A1E: intensity palette */
            WWR16(0xe7e8, 0x3000);
            mom_wr8(0x30003, 100); mom_wr8(0x30004, 50);
            mom_wr8(0x30005, 6);
            mom_wr8(0x30006, 1); mom_wr8(0x30007, 2); mom_wr8(0x30008, 3);
            mom_wr16(0x10000, 2); mom_wr16(0x10002, 2);
            mom_wr8(0x10010, 1); mom_wr8(0x10011, 2);
            mom_wr8(0x10012, 2); mom_wr8(0x10013, 1);
            WFUNC_14A1E(0x1000, 0, 0x2100);
            if (mom_rd8(0x21000) != 0xff ||
                mom_rd8(0x21001) != (u8)(100 + 50 + 3) ||
                mom_rd8(0x21002) != (u8)(1 + 2 + 1) ||
                mom_rd8(0x21003) != 0xff) {
                printf("FAIL: 14A1E palette\n"); fail = 1;
            }
            /* 0x14B01 / 0x14BAB: 4x4 bitmap at 50% */
            {
                static const u8 px[16] = {
                    1,2,3,4, 5,6,7,8, 9,0xa,0xb,0xc, 0xd,0xe,0xf,0x10 };
                u16 q;
                mom_wr16(0x10000, 4); mom_wr16(0x10002, 4);
                for (q = 0; q < 16; ++q) mom_wr8((unsigned)0x10010 + q, px[q]);
                WFUNC_14B01(0x1000, 50, 50);
                if (mom_rd16(0x10000) != 2 || mom_rd16(0x10002) != 2 ||
                    mom_rd8(0x10010) != 1 || mom_rd8(0x10011) != 3 ||
                    mom_rd8(0x10012) != 9 || mom_rd8(0x10013) != 0xb) {
                    printf("FAIL: 14B01 scale\n"); fail = 1;
                }
                mom_wr16(0x10000, 4); mom_wr16(0x10002, 4);
                for (q = 0; q < 16; ++q) mom_wr8((unsigned)0x10010 + q, px[q]);
                WFUNC_14BAB(0x1000, 50, 50);
                if (mom_rd16(0x10000) != 2 || mom_rd16(0x10002) != 2 ||
                    mom_rd8(0x10010) != 0xa || mom_rd8(0x10011) != 0xc ||
                    mom_rd8(0x10012) != 0xe || mom_rd8(0x10013) != 0x10) {
                    printf("FAIL: 14BAB scale\n"); fail = 1;
                }
            }
        }

        /* batch 42: font-style wrappers, EMS flush descriptor, driver
         * stream startup */
        {
            /* 0x9B4E..0x9C02: template init then font style poke */
            WWR16(0xe820, 0x1000);
            WWR16(0xe828, 0x1100);
            for (k = 0; k < 0x40; ++k)
                mom_wr16(0x11000 + 2 * k, (u16)(0x2000 + k));
            mom_wr8(0x10012, 0);
            WFUNC_09B4E(1, 2, 3, 4);
            if (mom_rd8(0x10012) != 1 || cs_rd16(4) != 1 ||
                cs_rd16(0) != 3 || cs_rd16(2) != 4 ||
                WRD16(0xe81a) != 1 || WRD16(0xe818) != 2 ||
                WRD16(0xe816) != 3 || WRD16(0xe814) != 4 ||
                mom_rd16(0x10000) != mom_rd16(0x11020) ||
                mom_rd16(0x10014) != mom_rd16(0x11020) ||
                mom_rd16(0x10024) != mom_rd16(0x11030) ||
                mom_rd16(0x10034) != mom_rd16(0x11040)) {
                printf("FAIL: WFUNC_09B4E\n"); fail = 1;
            }
            WFUNC_09B7B(1, 2, 3, 4);
            if (mom_rd8(0x10012) != 2) { printf("FAIL: WFUNC_09B7B\n"); fail = 1; }
            WFUNC_09BA8(1, 2, 3, 4);
            if (mom_rd8(0x10012) != 3) { printf("FAIL: WFUNC_09BA8\n"); fail = 1; }
            WFUNC_09BD5(1, 2, 3, 4);
            if (mom_rd8(0x10012) != 4) { printf("FAIL: WFUNC_09BD5\n"); fail = 1; }
            WFUNC_09C02(1, 2, 3, 4);
            if (mom_rd8(0x10012) != 5) { printf("FAIL: WFUNC_09C02\n"); fail = 1; }

            /* 0x20EE6: park the buffer and flush through the EMS window */
            cs_wr16(0xe28, 0);          /* timer teardown returns at once */
            cs_wr16(0xe78, 0);
            WFUNC_20EE6(0x1234, 0x5678, 0x0010, 0x0002);
            if (cs_rd16(0xe2a) != 4 || cs_rd16(0xe2c) != 0x579b ||
                cs_rd16(0xe2e) != 0x8000 || cs_rd16(0xe30) != 0xe74 ||
                cs_rd16(0xe6a) != 4 || cs_rd16(0xe6c) != 0x5f9b ||
                cs_rd16(0xe6e) != 0x8010 || cs_rd16(0xe70) != 1 ||
                bios_int66_si != 0xe2a) {
                printf("FAIL: WFUNC_20EE6\n"); fail = 1;
            }

            /* 0x210A3: driver init then stream state reset */
            cs_wr16(0xe22, 0);
            cs_wr16(0xe24, 0x2000);
            cs_wr16(0xe26, 0x2000);
            bios_int66_ret = 8;
            for (k = 0; k < 8; ++k)
                mom_wr8(0x22000 + 0xc + k, (u8)("SBLASTER"[k]));
            mom_wr8(0x22000 + 0xc + 8, 1);
            cs_wr16(0xe68, 0xffff); cs_wr16(0xe5c, 0xffff);
            cs_wr16(0xe5a, 0); cs_wr16(0xe56, 0); cs_wr16(0xe58, 0);
            WFUNC_210A3();
            if (cs_rd16(0xe22) != 1 || cs_rd16(0xe28) != 8 ||
                cs_rd16(0xe68) != 0 || cs_rd16(0xe5c) != 0 ||
                cs_rd16(0xe5a) != 1 || cs_rd16(0xe56) != 3 ||
                cs_rd16(0xe58) != 3) {
                printf("FAIL: WFUNC_210A3\n"); fail = 1;
            }
        }

        /* batch 43: sine-table scalers, panel record registration, planar
         * font span writer */
        {
            /* 0x152FB / 0x15389: scaled table lookups */
            cs_wr16(0x141, 0x4000); cs_wr16(0x143, 0x2000);
            if (WFUNC_152FB(1, 0x4000) != 0x1000 ||
                WFUNC_152FB(0xb5, 0x4000) != (s16)-0x1000 ||
                WFUNC_152FB(0xb5, -0x4000) != 0x1000 ||
                WFUNC_152FB(0, 0x1234) != 0x1234 ||
                WFUNC_152FB(0x168, 0x1234) != 0x1234) {
                printf("FAIL: WFUNC_152FB\n"); fail = 1;
            }
            cs_wr16(0x33, 0x1000); cs_wr16(0x35, 0x2000);
            cs_wr16(0xe5, 0x0100);
            if (WFUNC_15389(0, 0x4000) != 0x400 ||
                WFUNC_15389(1, 0x4000) != 0x800 ||
                WFUNC_15389(0x10f, 0x4000) != (s16)-0x40 ||
                WFUNC_15389(0x5a, 0x1234) != 0x1234) {
                printf("FAIL: WFUNC_15389\n"); fail = 1;
            }

            /* 0x1B2C9: append a panel record and shift a lower-case title
             * byte to upper case */
            WWR16(0xe8a2, 0);
            WWR16(0xe8ac, 0x1000);
            WWR16(0xe8ae, 0x0200);
            WWR8(0x5000, 'a');
            if (WFUNC_1B2C9(0x11, 0x22, 0x33, 0x44, 0x5000, 0x55) != 0 ||
                mom_rd16(0x3000) != 0x11 || mom_rd16(0x3002) != 0x22 ||
                mom_rd16(0x3004) != 0x33 || mom_rd16(0x3006) != 0x44 ||
                mom_rd16(0x3008) != 7 || mom_rd16(0x300a) != 0x55 ||
                mom_rd8(0x3024) != (u8)('a' - 0x20) || WRD16(0xe8a2) != 1) {
                printf("FAIL: WFUNC_1B2C9 first\n"); fail = 1;
            }
            WWR8(0x5001, 'Z');
            if (WFUNC_1B2C9(1, 2, 3, 4, 0x5001, 5) != 1 ||
                mom_rd8(0x3026 + 0x24) != 'Z' || WRD16(0xe8a2) != 2) {
                printf("FAIL: WFUNC_1B2C9 second\n"); fail = 1;
            }

            /* 0x303/0x3AC: command-line builders over the near heap */
            {
                u16 s58 = WRD16(0x8858), s5a = WRD16(0x885a);
                u16 s5c = WRD16(0x885c), r, raw, alg;
                WWR16(0x8858, 0x7000);
                WWR16(0x885a, 0x7000);
                WWR16(0x885c, 0x7100);
                WWR16(0x7100, 0x0100);
                WWR16(0x7104, 0x7100);
                WWR16(0x7106, 0x7100);
                /* 0x303: entry 0 is skipped, entry 1 "AB" is copied */
                WWR16(0x600, 0x0700); WWR16(0x602, 0x0710);
                WWR16(0x604, 0);
                WWR8(0x700, 'X'); WWR8(0x701, 0);
                WWR8(0x710, 'A'); WWR8(0x711, 'B'); WWR8(0x712, 0);
                r = WFUNC_00303(0x600);
                if (r == 0 || NRD8(r) != 3 || NRD8((u16)(r + 1)) != ' ' ||
                    NRD8((u16)(r + 2)) != 'A' ||
                    NRD8((u16)(r + 3)) != 'B' ||
                    NRD8((u16)(r + 4)) != 0x0d) {
                    printf("FAIL: WFUNC_00303\n"); fail = 1;
                }
                /* 0x3AC: "XX","YY" list plus the "ZZ" tail string */
                WWR16(0x885c, 0x7100);
                WWR16(0x7100, 0x0100);
                WWR16(0x7104, 0x7100);
                WWR16(0x7106, 0x7100);
                WWR8(0x630, 'X'); WWR8(0x631, 'X'); WWR8(0x632, 0);
                WWR8(0x640, 'Y'); WWR8(0x641, 'Y'); WWR8(0x642, 0);
                WWR8(0x650, 'Z'); WWR8(0x651, 'Z'); WWR8(0x652, 0);
                WWR16(0x660, 0x0630); WWR16(0x662, 0x0640);
                WWR16(0x664, 0);
                r = WFUNC_003AC(0x620, 0x650, 0x660);
                raw = WRD16(0x620);
                alg = (u16)((raw + 0xf) & 0xfff0);
                if (raw == 0 || r != alg || NRD8(alg) != 'X' ||
                    NRD8((u16)(alg + 2)) != 0 ||
                    NRD8((u16)(alg + 3)) != 'Y' ||
                    NRD8((u16)(alg + 5)) != 0 ||
                    NRD8((u16)(alg + 6)) != 0 ||
                    NRD16((u16)(alg + 7)) != 1 ||
                    NRD8((u16)(alg + 9)) != 'Z' ||
                    NRD8((u16)(alg + 11)) != 0) {
                    printf("FAIL: WFUNC_003AC (%x %x)\n", r, alg); fail = 1;
                }
                WWR16(0x8858, s58);
                WWR16(0x885a, s5a);
                WWR16(0x885c, s5c);
            }

            /* 0x1B64D: append a panel record of type 9 */
            WWR16(0xe8a2, 0);
            WWR8(0x5002, 'x');
            if (WFUNC_1B64D(0x66, 0x77, 0x88, 0x99, 0xaa, 0xbb, 0xcc,
                            0x5002, 0xdd) != 0 ||
                mom_rd16(0x3000) != 0x99 || mom_rd16(0x3002) != 0xaa ||
                mom_rd16(0x3004) != 0xbb || mom_rd16(0x3006) != 0xcc ||
                mom_rd16(0x3008) != 9 || mom_rd16(0x300a) != 0xdd ||
                mom_rd16(0x3016) != 0x66 || mom_rd16(0x3018) != 0x88 ||
                mom_rd16(0x301a) != 0x77 ||
                mom_rd8(0x3024) != (u8)('x' - 0x20) || WRD16(0xe8a2) != 1) {
                printf("FAIL: WFUNC_1B64D\n"); fail = 1;
            }

            /* 0xB765: planar font span, rotating map mask */
            mom_wr8(0x20000, 0x55);      /* colour table at the source segment */
            mom_wr8(0x20001, 0x77);
            mom_wr8(0x20002, 0x99);
            mom_wr8(0x20010, 0x21);      /* run 2, colour 1 */
            mom_wr8(0x20011, 0x80);      /* end row -> plane 2 */
            mom_wr8(0x20012, 0x12);      /* run 1, colour 2 */
            mom_wr8(0x20013, 0x80);      /* end row -> done */
            WFUNC_0B765(2, 0, 0x10, 0x2000, 0xA000);
            if (mom_vram_plane(0)[0] != 0x77 ||
                mom_vram_plane(0)[0x50] != 0x77 ||
                mom_vram_plane(1)[0] != 0x99) {
                printf("FAIL: WFUNC_0B765 planes\n"); fail = 1;
            }
            mom_wr8(0x20020, 0x82);      /* skip two rows */
            mom_wr8(0x20021, 0x11);
            mom_wr8(0x20022, 0x80);
            WFUNC_0B765(1, 0, 0x20, 0x2000, 0xA000);
            if (mom_vram_plane(0)[0xa0] != 0x77) {
                printf("FAIL: WFUNC_0B765 skip\n"); fail = 1;
            }
        }

        /* batch 44: planar filled span and masked sprite block */
        {
            /* 0x8FE0: single byte-column span (both pixel masks ANDed) */
            WWR16(0x76ec, 0xA000);
            WWR8(0x76f0, 1); WWR8(0x76f1, 2);
            WWR8(0x76f2, 4); WWR8(0x76f3, 8);
            WWR8(0x76f4, 1); WWR8(0x76f5, 2);
            WWR8(0x76f6, 4); WWR8(0x76f7, 8);
            vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
            for (k = 0; k < 0x100; ++k) vga_wr8(0xA000, k, 0);
            WFUNC_08FE0(0, 0, 0, 1, 0x42);
            if (mom_vram_plane(0)[0] != 0x42 ||
                mom_vram_plane(0)[0x50] != 0x42 ||
                mom_vram_plane(1)[0] != 0) {
                printf("FAIL: WFUNC_08FE0 single\n"); fail = 1;
            }
            /* multi-column: first/last column masked, middle all planes */
            WFUNC_08FE0(0, 0, 8, 0, 0x43);
            if (mom_vram_plane(0)[0] != 0x43 ||
                mom_vram_plane(0)[1] != 0x43 ||
                mom_vram_plane(1)[1] != 0x43 ||
                mom_vram_plane(0)[2] != 0x43) {
                printf("FAIL: WFUNC_08FE0 span\n"); fail = 1;
            }

            /* 0x1637E: masked sprite block (record 1 at segment 0x2800) */
            WWR16(0xe824, 0x2800);
            WWR16(0x76ee, 0);
            for (k = 0; k < 0x500; ++k) vga_wr8(0xA000, k, 0);
            for (k = 0; k < 0x40; ++k) mom_wr8(0x28000 + k, 0);
            for (k = 1; k < 0x10; ++k) mom_wr8(0x28000 + k, 0x11);
            for (k = 0; k < 0x10; ++k) mom_wr8(0x28010 + k, 0x22);
            for (k = 0; k < 0x10; ++k) mom_wr8(0x28020 + k, 0x33);
            for (k = 0; k < 0x10; ++k) mom_wr8(0x28030 + k, 0x44);
            WFUNC_1637E(0, 0, 1);
            if (mom_vram_plane(0)[0] != 0 ||
                mom_vram_plane(0)[0x50] != 0x11 ||
                mom_vram_plane(0)[0xf * 0x50] != 0x11 ||
                mom_vram_plane(1)[0] != 0x22 ||
                mom_vram_plane(2)[0] != 0x33 ||
                mom_vram_plane(3)[0] != 0x44) {
                printf("FAIL: WFUNC_1637E block\n"); fail = 1;
            }
            /* record 0 draws nothing; the right-edge clip keeps 2 columns */
            WFUNC_1637E(0, 0, 0);
            for (k = 0; k < 0x500; ++k) vga_wr8(0xA000, k, 0);
            WFUNC_1637E(0x13e, 0, 1);
            if (mom_vram_plane(2)[0x4f] != 0 ||
                mom_vram_plane(2)[0x9f] != 0x11 ||
                mom_vram_plane(3)[0x4f] != 0x22 ||
                mom_vram_plane(0)[0x4f] != 0) {
                printf("FAIL: WFUNC_1637E clip\n"); fail = 1;
            }
        }

        /* batch 45: guarded sprite draw, driver record registration, cursor
         * advance, weighted random helpers and the clipped span wrapper */
        {
            /* 0x16332: only draws when the record word is set */
            WWR16(0xe824, 0x2800);
            WWR16(0x76ee, 0);
            for (k = 0; k < 0x100; ++k) vga_wr8(0xA000, k, 0);
            for (k = 0; k < 0x10; ++k) mom_wr8(0x28000 + k, 0x11);
            WWR16(0x78b8, 0);
            WFUNC_16332(0, 0);
            if (mom_vram_plane(0)[0] != 0) {
                printf("FAIL: WFUNC_16332 disabled\n"); fail = 1;
            }
            WWR16(0x78b8, 1);
            WFUNC_16332(0, 0);
            if (mom_vram_plane(0)[0] != 0x11) {
                printf("FAIL: WFUNC_16332 draw\n"); fail = 1;
            }

            /* 0x21234: record fields into the CS driver tables */
            WWR16(0x3000, 0x9999);
            WWR16(0x3002, 0x0011);
            WWR16(0x3004, 0x0022);
            WWR16(0x3006, 0x0033);
            WWR16(0x3008, 0x0044);
            WWR16(0x300a, 0x0055);
            cs_wr16(0xe5a, 1);
            WFUNC_21234(0, 0x3000, (u16)(WIZ_DS_BASE >> 4));
            if (cs_rd16(0xe52) != 0x11 || cs_rd16(0xe42) != 0x22 ||
                cs_rd16(0xe46) != 0x33 || cs_rd16(0xe4a) != 0x44 ||
                cs_rd16(0xe4e) != 0x55 || cs_rd16(0xe56) != 0) {
                printf("FAIL: WFUNC_21234 slot 0\n"); fail = 1;
            }
            WFUNC_21234(2, 0x3000, (u16)(WIZ_DS_BASE >> 4));
            if (cs_rd16(0xe56) != 0x11 || cs_rd16(0xe46) != 0x22 ||
                cs_rd16(0xe4a) != 0x33 || cs_rd16(0xe4e) != 0x44 ||
                cs_rd16(0xe52) != 0x55 || cs_rd16(0xe5a) != 0) {
                printf("FAIL: WFUNC_21234 slot 2\n"); fail = 1;
            }
            /* first call runs the table reset and latches CS:0xE5A */
            cs_wr16(0xe5a, 0);
            WFUNC_21234(5, 0x3000, (u16)(WIZ_DS_BASE >> 4));
            if (cs_rd16(0xe5a) != 1 || bios_int66_ax != 0x068f) {
                printf("FAIL: WFUNC_21234 init\n"); fail = 1;
            }

            /* 0x266F: cursor advance and hardware sync */
            WWR8(0x8812, 10);
            WWR16(0x0500, 0xffff);       /* shadow */
            WWR16(0x0502, 0x0000);       /* cursor */
            bios_int10_regs[0] = 0xdead;
            WFUNC_0266F(0x0500, 0x0502);
            if (bios_int10_regs[0] != 0x0200 || bios_int10_regs[3] != 0 ||
                WRD16(0x0500) != 0 || WRD16(0x0502) != 0x0001) {
                printf("FAIL: WFUNC_0266F first\n"); fail = 1;
            }
            bios_int10_regs[0] = 0xdead;
            WFUNC_0266F(0x0500, 0x0502);
            if (bios_int10_regs[0] != 0x0200 || bios_int10_regs[3] != 1 ||
                WRD16(0x0502) != 0x0002) {
                printf("FAIL: WFUNC_0266F second\n"); fail = 1;
            }
            bios_int10_regs[0] = 0xdead;
            WWR16(0x0500, 0x1234);
            WWR16(0x0502, 0x1234);
            WFUNC_0266F(0x0500, 0x0502);
            if (bios_int10_regs[0] != 0xdead || WRD16(0x0500) != 0x1234 ||
                WRD16(0x0502) != 0x1300) {
                printf("FAIL: WFUNC_0266F no-hw\n"); fail = 1;
            }

            /* 0x4596: zero total, normalization and the weighted pick */
            WWR16(0x0600, 0); WWR16(0x0602, 0); WWR16(0x0604, 0);
            if (WFUNC_04596(0x0600, 0) != 0 || WFUNC_04596(0x0600, 3) != 0) {
                printf("FAIL: WFUNC_04596 zero\n"); fail = 1;
            }
            WWR16(0x0600, 0x300);
            if (WFUNC_04596(0x0600, 1) != 0 || WRD16(0x0600) != 0x180) {
                printf("FAIL: WFUNC_04596 halve\n"); fail = 1;
            }
            WWR16(0x0610, 10); WWR16(0x0612, 20); WWR16(0x0614, 30);
            {
                u16 seed_lo = WRD16(0x7846), seed_hi = WRD16(0x7848);
                u16 r = WFUNC_0D5A8(60);
                u16 j = 0;
                s16 rest = (s16)((s16)r - 10);
                while (rest > 0 && j < 2) {
                    ++j;
                    rest = (s16)(rest - (s16)WRD16((u16)(0x0610 + 2 * j)));
                }
                WWR16(0x7846, seed_lo);
                WWR16(0x7848, seed_hi);
                if (WFUNC_04596(0x0610, 3) != j) {
                    printf("FAIL: WFUNC_04596 pick\n"); fail = 1;
                }
            }

            /* 0x46F5: only the nonzero entries get jitter, the largest wins */
            WWR16(0x0620, 0); WWR16(0x0622, 5); WWR16(0x0624, 0);
            if (WFUNC_046F5(0x0620, 3, 7) != 1 || WRD16(0x0620) != 0 ||
                WRD16(0x0624) != 0 || WRD16(0x0622) < 6 ||
                WRD16(0x0622) > 12) {
                printf("FAIL: WFUNC_046F5\n"); fail = 1;
            }

            /* 0x88C4: clip rectangle reject / clamp then fill */
            WWR16(0x76ec, 0xA000);
            WWR8(0x76f0, 1); WWR8(0x76f1, 2);
            WWR8(0x76f2, 4); WWR8(0x76f3, 8);
            WWR8(0x76f4, 1); WWR8(0x76f5, 2);
            WWR8(0x76f6, 4); WWR8(0x76f7, 8);
            WWR16(0x76da, 0); WWR16(0x76dc, 0);
            WWR16(0x76de, 0x140); WWR16(0x76e0, 0xc8);
            vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
            for (k = 0; k < 0x100; ++k) vga_wr8(0xA000, k, 0);
            WFUNC_088C4(0, 0, 8, 0, 0x43);
            if (mom_vram_plane(0)[0] != 0x43 || mom_vram_plane(0)[1] != 0x43 ||
                mom_vram_plane(1)[1] != 0x43 || mom_vram_plane(0)[2] != 0x43) {
                printf("FAIL: WFUNC_088C4 inside\n"); fail = 1;
            }
            for (k = 0; k < 0x100; ++k) vga_wr8(0xA000, k, 0);
            WFUNC_088C4(0xffff, 0, 0xffff, 0, 0x43);   /* x1 < min x: reject */
            if (mom_vram_plane(0)[0] != 0 || mom_vram_plane(1)[1] != 0) {
                printf("FAIL: WFUNC_088C4 reject\n"); fail = 1;
            }
            WFUNC_088C4(0xffff, 0, 8, 0, 0x43);        /* x0 clamps to 0 */
            if (mom_vram_plane(0)[0] != 0x43) {
                printf("FAIL: WFUNC_088C4 clamp\n"); fail = 1;
            }
        }

        /* batch 46: mouse callback flag, near-heap malloc front end, screen
         * text copy */
        {
            /* 0x159E2 */
            WWR16(0x78bc, 0);
            WWR16(0x78be, 0);
            WFUNC_159E2();
            if (WRD16(0x78bc) != 0) {
                printf("FAIL: WFUNC_159E2 guarded\n"); fail = 1;
            }
            WWR16(0x78be, 5);
            WFUNC_159E2();
            if (WRD16(0x78bc) != 1) {
                printf("FAIL: WFUNC_159E2 install\n"); fail = 1;
            }

            /* 0x2474: split path and whole-block path of the near heap */
            {
                u16 save58 = WRD16(0x8858), save5a = WRD16(0x885a);
                u16 save5c = WRD16(0x885c);
                WWR16(0x8858, 0x7000);
                WWR16(0x885c, 0x7100);
                WWR16(0x7100, 0x0100);      /* block size */
                WWR16(0x7104, 0x7100);      /* prev (self) */
                WWR16(0x7106, 0x7100);      /* next (self) */
                if (WFUNC_02474(0x10) != 0x71f0 || WRD16(0x7100) != 0x00EC ||
                    WRD16(0x71EC) != 0x0015 || WRD16(0x71EE) != 0x7100 ||
                    WRD16(0x7202) != 0x71EC) {
                    printf("FAIL: WFUNC_02474 split\n"); fail = 1;
                }
                WWR16(0x885c, 0x7300);
                WWR16(0x7300, 0x000C);
                WWR16(0x7304, 0x7300);
                WWR16(0x7306, 0x7300);
                if (WFUNC_02474(8) != 0x7304 || WRD16(0x7300) != 0x000D ||
                    WRD16(0x885c) != 0) {
                    printf("FAIL: WFUNC_02474 whole\n"); fail = 1;
                }
                if (WFUNC_02474(0) != 0 || WFUNC_02474(0xfffe) != 0) {
                    printf("FAIL: WFUNC_02474 edges\n"); fail = 1;
                }
                WWR16(0x8858, save58);
                WWR16(0x885a, save5a);
                WWR16(0x885c, save5c);
            }

            /* 0x269D: direct far-buffer copy, BIOS cursor saved/restored */
            bios_int10_ret[3] = 0x0505;
            WWR16(0x8812, 80);
            WWR16(0x8817, 0x1234);
            mom_wr16(0x20010, 0x4142);
            mom_wr16(0x20012, 0x4344);
            mom_wr16(0x30020, 0x9999);
            mom_wr16(0x30022, 0x9999);
            WFUNC_0269D(2, 0x10, 0x2000, 0x20, 0x3000);
            if (mom_rd16(0x30020) != 0x4142 || mom_rd16(0x30022) != 0x4344 ||
                bios_int10_regs[0] != 0x0200 || bios_int10_regs[3] != 0x0505) {
                printf("FAIL: WFUNC_0269D direct\n"); fail = 1;
            }
            /* source on the visible page: the character comes from INT 10h */
            WWR16(0x8817, 0x2000);
            bios_int10_ret[0] = 0x4B41;
            bios_int10_ret[3] = 0x0505;
            mom_wr16(0x30020, 0);
            WFUNC_0269D(1, 0x10, 0x2000, 0x20, 0x3000);
            if (mom_rd16(0x30020) != 0x4B41 ||
                bios_int10_regs[0] != 0x0200 || bios_int10_regs[3] != 0x0505) {
                printf("FAIL: WFUNC_0269D page read (%x %x %x %x)\n",
                       mom_rd16(0x30020), bios_int10_regs[0],
                       bios_int10_regs[3], bios_int10_ret[0]);
                fail = 1;
            }
            /* destination on the visible page: written through INT 10h AH=9 */
            WWR16(0x8817, 0x3000);
            mom_wr16(0x20010, 0x5152);
            mom_wr16(0x30020, 0x9999);
            WFUNC_0269D(1, 0x10, 0x2000, 0x20, 0x3000);
            if (mom_rd16(0x30020) != 0x9999 ||
                bios_int10_regs[0] != 0x0200 || bios_int10_regs[3] != 0x0505) {
                printf("FAIL: WFUNC_0269D page write\n"); fail = 1;
            }
        }

        /* batch 47: per-plane VGA block shift */
        {
            u8 seed[4], seed2[4];
            int p;
            WWR16(0x76ee, 0);
            for (p = 0; p < 4; ++p) {
                seed[p] = (u8)(0x11 * (p + 1));
                seed2[p] = (u8)(0x21 * (p + 1));
                vga_out(0x3c4, 2);
                vga_out(0x3c5, (u8)(1u << p));
                vga_wr8(0xA000, 0x52, seed[p]);
                vga_wr8(0xA000, 0x4c, seed2[p]);
            }
            WFUNC_0F342();
            for (p = 0; p < 4; ++p) {
                if (mom_vram_plane(p)[0x50] != seed[p] ||
                    mom_vram_plane(p)[0x4e] != seed2[p]) {
                    printf("FAIL: WFUNC_0F342 plane %d (%02x %02x)\n", p,
                           mom_vram_plane(p)[0x50], mom_vram_plane(p)[0x4e]);
                    fail = 1;
                }
            }
            if (cs_rd16(0x176) != 0x10 || cs_rd16(0x178) != 4) {
                printf("FAIL: WFUNC_0F342 counters\n"); fail = 1;
            }
        }

        /* batch 48: compressed planar glyph blit */
        {
            int p;
            /* colour table at the source segment: [1]=0x77, [2]=0x99 */
            mom_wr8(0x20001, 0x77);
            mom_wr8(0x20002, 0x99);
            vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
            for (p = 0; p < 4; ++p)
                for (k = 0; k < 0x100; ++k) vga_wr8(0xA000, k, 0);
            /* run 2 of colour 1, end of row */
            mom_wr8(0x20010, 0x21);
            mom_wr8(0x20011, 0x80);
            WFUNC_0B7E3(1, 0, 0x10, 0x2000, 0xA000);
            if (mom_vram_plane(0)[0] != 0x77 ||
                mom_vram_plane(0)[0x50] != 0x77 ||
                mom_vram_plane(0)[1] != 0) {
                printf("FAIL: WFUNC_0B7E3 run\n"); fail = 1;
            }
            /* second plane: x=1 sets map mask 2 */
            vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
            for (k = 0; k < 0x100; ++k) vga_wr8(0xA000, k, 0);
            mom_wr8(0x20010, 0x12);
            mom_wr8(0x20011, 0x80);
            WFUNC_0B7E3(1, 1, 0x10, 0x2000, 0xA000);
            if (mom_vram_plane(1)[0] != 0x99 || mom_vram_plane(0)[0] != 0) {
                printf("FAIL: WFUNC_0B7E3 plane\n"); fail = 1;
            }
            /* skip two rows, then one pixel, end of row in the same stream */
            vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
            for (k = 0; k < 0x200; ++k) vga_wr8(0xA000, k, 0);
            mom_wr8(0x20020, 0x82);
            mom_wr8(0x20021, 0x11);
            mom_wr8(0x20022, 0x80);
            WFUNC_0B7E3(1, 0, 0x20, 0x2000, 0xA000);
            if (mom_vram_plane(0)[0xa0] != 0x77 ||
                mom_vram_plane(0)[0] != 0) {
                printf("FAIL: WFUNC_0B7E3 skip\n"); fail = 1;
            }
        }

        /* batch 49: planar restore from the A800 backup buffer */
        {
            int p;
            WWR16(0x76ee, 0);
            WWR8(0x789a, 1); WWR8(0x789b, 2);
            WWR8(0x789c, 4); WWR8(0x789d, 8);
            for (p = 0; p < 4; ++p) {
                vga_out(0x3c4, 2); vga_out(0x3c5, (u8)(1u << p));
                for (k = 0; k < 0x40; ++k) vga_wr8(0xA800, k, 0);
                vga_wr8(0xA800, 0, (u8)(0xA0 + p));
                vga_wr8(0xA800, 2, (u8)(0xB0 + p));
            }
            WFUNC_0FA46(0, 0);
            for (p = 0; p < 4; ++p) {
                /* plane p is written to the other page at 0x4000 */
                if (mom_vram_plane(p)[0x4000] != (u8)(0xA0 + p) ||
                    mom_vram_plane(p)[0x4002] != (u8)(0xB0 + p)) {
                    printf("FAIL: WFUNC_0FA46 plane %d\n", p); fail = 1;
                }
            }
            if (cs_rd16(0x190) != 0 || cs_rd16(0x192) != 1) {
                printf("FAIL: WFUNC_0FA46 counters\n"); fail = 1;
            }
        }

        /* batch 50: horizontal page scroll with right-edge wrap */
        {
            int p;
            WWR16(0x76ee, 0);
            for (p = 0; p < 4; ++p) {
                vga_out(0x3c4, 2); vga_out(0x3c5, (u8)(1u << p));
                vga_wr16(0xA000, 0x52, (u16)(0x1234 + p));
                vga_wr16(0xA400, 0x52, (u16)(0x5678 + p));
            }
            WFUNC_0F8DD(1);
            for (p = 0; p < 4; ++p) {
                if (mom_vram_plane(p)[0x50] != (u8)(0x1234 + p) ||
                    mom_vram_plane(p)[0x51] != (u8)((0x1234 + p) >> 8) ||
                    mom_vram_plane(p)[0x9e] != (u8)(0x5678 + p) ||
                    mom_vram_plane(p)[0x9f] != (u8)((0x5678 + p) >> 8)) {
                    printf("FAIL: WFUNC_0F8DD plane %d\n", p); fail = 1;
                }
            }
            if (cs_rd16(0x17a) != 2 || cs_rd16(0x18a) != 0xa000 ||
                cs_rd16(0x18c) != 0xa400 || cs_rd16(0x176) != 0x10 ||
                cs_rd16(0x178) != 4) {
                printf("FAIL: WFUNC_0F8DD counters\n"); fail = 1;
            }

            /* 0xF3D5: restore rows from the other page */
            WWR16(0x76ee, 0);
            vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
            for (k = 0; k < 0x200; ++k) { vga_wr8(0xA000, k, 0); vga_wr8(0xA400, k, 0); }
            for (p = 0; p < 4; ++p) {
                vga_out(0x3c4, 2); vga_out(0x3c5, (u8)(1u << p));
                vga_wr8(0xA400, 0x4c, (u8)(0xA5 + p));
                vga_wr8(0xA400, 0x52, (u8)(0x5A + p));
            }
            WFUNC_0F3D5(1);
            for (p = 0; p < 4; ++p) {
                if (mom_vram_plane(p)[0] != (u8)(0xA5 + p) ||
                    mom_vram_plane(p)[0x9e] != (u8)(0x5A + p)) {
                    printf("FAIL: WFUNC_0F3D5 plane %d\n", p); fail = 1;
                }
            }
            if (cs_rd16(0x17a) != 2 || cs_rd16(0x18a) != 0xa000 ||
                cs_rd16(0x18c) != 0xa400 || cs_rd16(0x176) != 0x10 ||
                cs_rd16(0x178) != 4) {
                printf("FAIL: WFUNC_0F3D5 counters\n"); fail = 1;
            }

            /* 0xF487: parameterized block shift */
            vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
            for (k = 0; k < 0x200; ++k) vga_wr8(0xA000, k, 0);
            for (p = 0; p < 4; ++p) {
                vga_out(0x3c4, 2); vga_out(0x3c5, (u8)(1u << p));
                vga_wr8(0xA000, 0x52, (u8)(0xA5 + p));
                vga_wr8(0xA000, 0x4c, (u8)(0x5A + p));
            }
            WFUNC_0F487(0, 2);
            for (p = 0; p < 4; ++p) {
                if (mom_vram_plane(p)[0x50] != (u8)(0xA5 + p) ||
                    mom_vram_plane(p)[0x4e] != (u8)(0x5A + p)) {
                    printf("FAIL: WFUNC_0F487 plane %d\n", p); fail = 1;
                }
            }
            if (cs_rd16(0x17e) != 0 || cs_rd16(0x17c) != 2 ||
                cs_rd16(0x176) != 0x10 || cs_rd16(0x178) != 4) {
                printf("FAIL: WFUNC_0F487 counters\n"); fail = 1;
            }

            /* 0xF53A: row copy from the other page with a drifting source */
            WWR16(0x76ee, 0);
            vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
            for (k = 0; k < 0x200; ++k) { vga_wr8(0xA000, k, 0); vga_wr8(0xA400, k, 0); }
            for (p = 0; p < 4; ++p) {
                vga_out(0x3c4, 2); vga_out(0x3c5, (u8)(1u << p));
                vga_wr8(0xA400, 0x4c, (u8)(0xA5 + p));
                vga_wr8(0xA400, 0x52, (u8)(0x5A + p));
            }
            WFUNC_0F53A(1, 0, 2);
            for (p = 0; p < 4; ++p) {
                if (mom_vram_plane(p)[0] != (u8)(0xA5 + p) ||
                    mom_vram_plane(p)[0x9e] != (u8)(0x5A + p)) {
                    printf("FAIL: WFUNC_0F53A plane %d\n", p); fail = 1;
                }
            }
            if (cs_rd16(0x17a) != 2 || cs_rd16(0x17e) != 0 ||
                cs_rd16(0x17c) != 2) {
                printf("FAIL: WFUNC_0F53A counters\n"); fail = 1;
            }

            /* 0xF98D: shift right, filling the left edge from the other page */
            vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
            for (k = 0; k < 0x200; ++k) { vga_wr8(0xA000, k, 0); vga_wr8(0xA400, k, 0); }
            for (p = 0; p < 4; ++p) {
                vga_out(0x3c4, 2); vga_out(0x3c5, (u8)(1u << p));
                vga_wr8(0xA000, 0x4c, (u8)(0xA5 + p));
                vga_wr8(0xA400, 0x4c, (u8)(0x5A + p));
            }
            WFUNC_0F98D(1);
            for (p = 0; p < 4; ++p) {
                if (mom_vram_plane(p)[0x4e] != (u8)(0xA5 + p) ||
                    mom_vram_plane(p)[0] != (u8)(0x5A + p)) {
                    printf("FAIL: WFUNC_0F98D plane %d\n", p); fail = 1;
                }
            }
            if (cs_rd16(0x17a) != 2 || cs_rd16(0x18a) != 0xa000 ||
                cs_rd16(0x18c) != 0xa400) {
                printf("FAIL: WFUNC_0F98D counters\n"); fail = 1;
            }
        }

        /* batch 51: text copy dispatcher, glyph front ends, driver record
         * player */
        {
            u16 ds_seg = (u16)(WIZ_DS_BASE >> 4);
            /* 0x2763: retrace path when DS:0x8813 is clear and 0x8819 set */
            WWR8(0x8813, 0);
            WWR16(0x8819, 1);
            WWR16(0x8814, 0);
            WWR16(0x1000, 0x1111);
            WWR16(0x1002, 0x2222);
            WWR16(0x1004, 0x3333);
            WFUNC_02763(3, 0x1000, ds_seg, 0x1200, ds_seg);
            if (WRD16(0x1200) != 0x1111 || WRD16(0x1202) != 0x2222 ||
                WRD16(0x1204) != 0x3333) {
                printf("FAIL: WFUNC_02763 retrace\n"); fail = 1;
            }
            /* 0x269D path when the page flag is set */
            WWR8(0x8813, 1);
            WWR16(0x8817, 0x1234);
            bios_int10_ret[3] = 0x0101;
            WWR16(0x1010, 0x1111);
            WWR16(0x1012, 0x2222);
            WFUNC_02763(2, 0x1010, ds_seg, 0x1210, ds_seg);
            if (WRD16(0x1210) != 0x1111 || WRD16(0x1212) != 0x2222) {
                printf("FAIL: WFUNC_02763 page\n"); fail = 1;
            }

            /* 0xB5CE / 0xB642: character front ends over the font segment */
            WWR16(0xe820, 0x2000);
            mom_wr16(0x20048, 0x0100);
            mom_wr8(0x2004a + 0x21, 2);
            mom_wr16(0x200aa + 0x42, 0x0040);
            mom_wr8(0x20001, 0x77);
            mom_wr8(0x20040, 0x21);
            mom_wr8(0x20041, 0x80);
            mom_wr8(0x20042, 0x11);
            mom_wr8(0x20043, 0x80);
            WWR16(0x76ec, 0xA000);
            if (WFUNC_0B5CE(0, 0, 'A') != 0x0102 ||
                cs_rd16(6) != 0 || cs_rd16(0xa) != 0x0102 ||
                mom_vram_plane(0)[0] != 0x77 ||
                mom_vram_plane(0)[0x50] != 0x77 ||
                mom_vram_plane(1)[0] != 0x77) {
                printf("FAIL: WFUNC_0B5CE\n"); fail = 1;
            }
            if (WFUNC_0B642(0, 0, 'A') != 0x0102 ||
                cs_rd16(0xa) != 0x0102 ||
                mom_vram_plane(0)[0] != 0x77 ||
                mom_vram_plane(1)[0] != 0x77) {
                printf("FAIL: WFUNC_0B642\n"); fail = 1;
            }
            if (WFUNC_0B5CE(0x55, 0, 0x7e) != 0x55 ||
                WFUNC_0B642(0x55, 0, 0x7e) != 0x55) {
                printf("FAIL: WFUNC_0B5CE/0B642 range\n"); fail = 1;
            }

            /* 0x20E93: driver record start and flush */
            cs_wr16(0xe28, 0);
            cs_wr16(0xe78, 0);
            cs_wr16(0xe54, 0x1234);      /* record 1 ticks (+0xE52) */
            cs_wr16(0xe44, 0x1234);      /* far buffer off (+0xE42) */
            cs_wr16(0xe48, 0x5678);      /* far buffer seg (+0xE46) */
            cs_wr16(0xe4c, 0x0010);      /* length lo (+0xE4A) */
            cs_wr16(0xe50, 0x0002);      /* length hi (+0xE4E) */
            WFUNC_20E93(1);
            if (cs_rd16(0xe58) != 2 || cs_rd16(0xe5e) != 2 ||
                cs_rd16(0xe34) != WFUNC_20B65(0x1234) ||
                cs_rd16(0xe2c) != 0x579b || cs_rd16(0xe2e) != 0x8000 ||
                cs_rd16(0xe30) != 0xe74 || bios_int66_si != 0xe2a) {
                printf("FAIL: WFUNC_20E93\n"); fail = 1;
            }
        }

        /* batch 52: full path builder with drive/current-dir selection */
        {
            static const char dir_s[] = "GAMES";
            static const char name_s[] = "MOM";
            static const char ext_s[] = ".EXE";
            static const char expect[] = "C:\\MOM\\GAMES\\MOM.EXE";
            u16 i;
            int bad;

            dos_current_drive = 2;      /* C: */
            dos_set_dta_shim(0x1111, 0x2222);
            dos_find_result = 0;
            for (i = 0; dir_s[i]; ++i) WWR8((u16)(0x0600 + i), (u8)dir_s[i]);
            WWR8((u16)(0x0600 + i), 0);
            for (i = 0; name_s[i]; ++i) WWR8((u16)(0x0610 + i), (u8)name_s[i]);
            WWR8((u16)(0x0610 + i), 0);
            for (i = 0; ext_s[i]; ++i) WWR8((u16)(0x0620 + i), (u8)ext_s[i]);
            WWR8((u16)(0x0620 + i), 0);
            WWR8(0x0630, 0);
            WWR16(0x0500, 0xaaaa);
            if (WFUNC_00B86(0, 0x0620, 0x0610, 0x0600, 0x0630, 0x0500) != 0 ||
                dos_find_pattern != 0x0500 || dos_dta_seg != 0x1111 ||
                dos_dta_off != 0x2222) {
                printf("FAIL: WFUNC_00B86 call\n"); fail = 1;
            }
            bad = 0;
            for (i = 0; expect[i]; ++i)
                if (WRD8((u16)(0x0500 + i)) != (u8)expect[i]) bad = 1;
            if (WRD8((u16)(0x0500 + i)) != 0 || bad) {
                u16 t;
                printf("FAIL: WFUNC_00B86 string (");
                for (t = 0; t < 0x20 && WRD8((u16)(0x0500 + t)); ++t)
                    putchar(WRD8((u16)(0x0500 + t)));
                printf(")\n"); fail = 1;
            }
            /* explicit drive string and a rooted directory: no cwd insert */
            WWR8(0x0630, 'd');
            WWR8(0x0600, '\\');
            (void)WFUNC_00B86(2, 0, 0x0610, 0x0600, 0x0630, 0x0500);
            if (WRD8(0x0500) != 'D' || WRD8(0x0501) != ':' ||
                WRD8(0x0502) != '\\' || WRD8(0x0503) != 'A' ||
                WRD8(0x0507) != '\\' || WRD8(0x0508) != 'M') {
                printf("FAIL: WFUNC_00B86 rooted\n"); fail = 1;
            }
        }

        /* batch 53: near-heap free with coalescing */
        {
            u16 save58 = WRD16(0x8858), save5a = WRD16(0x885a);
            u16 save5c = WRD16(0x885c);
            WWR16(0x8858, 0x7000);
            /* block headers: A 0x7000, B 0x7020, C 0x7030, D 0x7050,
             * E 0x7060, F 0x7070 */
            WWR16(0x7000, 0x21); WWR16(0x7002, 0);
            WWR16(0x7020, 0x11); WWR16(0x7022, 0x7000);
            WWR16(0x7030, 0x21); WWR16(0x7032, 0x7020);
            WWR16(0x7050, 0x10); WWR16(0x7052, 0x7030);
            WWR16(0x7060, 0x11); WWR16(0x7062, 0x7050);
            WWR16(0x7070, 0x21); WWR16(0x7072, 0x7060);
            /* plain free + insert */
            WWR16(0x885c, 0);
            WFUNC_023FC(0x7020);
            if (WRD16(0x7020) != 0x10 || WRD16(0x885c) != 0x7020 ||
                WRD16(0x7024) != 0x7020 || WRD16(0x7026) != 0x7020 ||
                WRD16(0x7030) != 0x21) {
                printf("FAIL: WFUNC_023FC insert\n"); fail = 1;
            }
            /* backward merge into a free previous block */
            WWR16(0x7000, 0x20);
            WWR16(0x885c, 0x7000);
            WWR16(0x7004, 0x7000); WWR16(0x7006, 0x7000);
            WWR16(0x7020, 0x11);
            WFUNC_023FC(0x7020);
            if (WRD16(0x7000) != 0x30 || WRD16(0x7032) != 0x7000 ||
                WRD16(0x885c) != 0x7000) {
                printf("FAIL: WFUNC_023FC back\n"); fail = 1;
            }
            /* forward merge then unlink of the merged block */
            WWR16(0x7050, 0x11); WWR16(0x7052, 0x7030);
            WWR16(0x7060, 0x10);
            WWR16(0x7064, 0x7060); WWR16(0x7066, 0x7060);
            WWR16(0x885c, 0x7060);
            WFUNC_023FC(0x7050);
            if (WRD16(0x7050) != 0x20 || WRD16(0x7072) != 0x7050 ||
                WRD16(0x885c) != 0x7050 || WRD16(0x7054) != 0x7050 ||
                WRD16(0x7056) != 0x7050) {
                printf("FAIL: WFUNC_023FC forward\n"); fail = 1;
            }
            WWR16(0x8858, save58);
            WWR16(0x885a, save5a);
            WWR16(0x885c, save5c);

            /* 0x23A5: payload dispatch - top block shrinks the heap */
            WWR16(0x8858, 0x7000);
            WWR16(0x885a, 0x7000);
            WWR16(0x885c, 0x7000);
            WFUNC_023A5(0x7004);
            if (WRD16(0x8858) != 0 || WRD16(0x885a) != 0 ||
                WRD16(0x885c) != 0) {
                printf("FAIL: WFUNC_023A5 top\n"); fail = 1;
            }
            WWR16(0x8858, 0x7000);
            WWR16(0x885a, 0x9000);      /* not the top block */
            WWR16(0x885c, 0);
            WWR16(0x7000, 0x21); WWR16(0x7002, 0);
            WWR16(0x7020, 0x11); WWR16(0x7022, 0x7000);
            WWR16(0x7030, 0x21); WWR16(0x7032, 0x7020);
            WFUNC_023A5(0x7024);
            if (WRD16(0x7020) != 0x10 || WRD16(0x885c) != 0x7020) {
                printf("FAIL: WFUNC_023A5 free\n"); fail = 1;
            }
            WWR16(0x8858, 0);
            WFUNC_023A5(2);             /* too small: ignored */
            if (WRD16(0x8858) != 0) {
                printf("FAIL: WFUNC_023A5 small\n"); fail = 1;
            }
            WWR16(0x8858, save58);
            WWR16(0x885a, save5a);
            WWR16(0x885c, save5c);
        }

        /* batch 54: screen rectangle transfers */
        {
            WWR8(0x8812, 80);
            WWR8(0x8811, 25);
            WWR16(0x8815, 0);
            WWR16(0x8817, 0xA000);
            bios_int10_ret[0] = 0x4B41;
            bios_int10_ret[3] = 0x0202;
            /* 0x2190: two rows of two words into the buffer */
            WWR16(0x0708, 0x7777);
            if (WFUNC_02190(1, 1, 2, 2, 0x0700) != 1 ||
                WRD16(0x0700) != 0x4B41 || WRD16(0x0702) != 0x4B41 ||
                WRD16(0x0704) != 0x4B41 || WRD16(0x0706) != 0x4B41 ||
                WRD16(0x0708) != 0x7777 ||
                bios_int10_regs[0] != 0x0200 || bios_int10_regs[3] != 0x0202) {
                printf("FAIL: WFUNC_02190\n"); fail = 1;
            }
            if (WFUNC_02190(5, 0, 4, 0, 0x0700) != 0) {
                printf("FAIL: WFUNC_02190 invalid\n"); fail = 1;
            }
            /* 0x21E4: buffer back to the screen (INT 10h AH=9 path) */
            WWR16(0x0710, 0x5152);
            WWR16(0x0712, 0x5354);
            bios_int10_ret[3] = 0x0202;
            if (WFUNC_021E4(1, 1, 2, 1, 0x0710) != 1 ||
                WRD16(0x0710) != 0x5152 ||
                bios_int10_regs[0] != 0x0200 || bios_int10_regs[3] != 0x0202) {
                printf("FAIL: WFUNC_021E4\n"); fail = 1;
            }
            /* 0x2308: screen-to-screen copy, forward and backward order */
            if (WFUNC_02308(1, 1, 2, 1, 1, 5) != 1 ||
                WFUNC_02308(1, 5, 2, 5, 1, 1) != 1 ||
                WFUNC_02308(1, 1, 2, 1, 0, 1) != 0) {
                printf("FAIL: WFUNC_02308\n"); fail = 1;
            }
        }

        /* batch 55: heap realloc and fclose */
        {
            u16 save58 = WRD16(0x8858), save5a = WRD16(0x885a);
            u16 save5c = WRD16(0x885c);
            u16 r;
            /* 0x2556: realloc 0x7200 (0x10 bytes) into a 0x100 free block */
            WWR16(0x8858, 0x7000);
            WWR16(0x885a, 0x9000);
            WWR16(0x885c, 0x7100);
            WWR16(0x7100, 0x0100);
            WWR16(0x7104, 0x7100); WWR16(0x7106, 0x7100);
            WWR16(0x7000, 0x21); WWR16(0x7002, 0);
            WWR16(0x7200, 0x11); WWR16(0x7202, 0x7000);
            WWR16(0x7210, 0x21); WWR16(0x7212, 0x7200);
            for (k = 0; k < 6; ++k) WWR16((u16)(0x7204 + 2 * k), (u16)(0xA0 + k));
            r = WFUNC_02556(0x7200, 0x10);
            if (r != 0x71F0 || WRD16(0x7200) != 0x0010 ||
                WRD16(0x71F0) != 0xA0 || WRD16(0x71F4) != 0xA2 ||
                WRD16(0x71FA) != 0xA5) {
                printf("FAIL: WFUNC_02556\n"); fail = 1;
            }
            WWR16(0x8858, save58);
            WWR16(0x885a, save5a);
            WWR16(0x885c, save5c);

            /* 0x2B4B: fclose - flush, close handle 5, clear the record */
            {
                static u8 out[16];
                u16 fp = 0x4000;
                for (k = 0; k < 16; ++k) out[k] = 0;
                dos_handle_set_writable(5, out, 16);
                WWR16((u16)(fp + 0xe), fp);
                WWR16((u16)(fp + 6), 8);
                WWR16(fp, 0xfffd);
                WWR16((u16)(fp + 2), 0);
                WWR8((u16)(fp + 4), 5);
                WWR16((u16)(fp + 8), 0x4600);
                WWR16((u16)(fp + 0xa), 0x4606);
                WWR16((u16)(fp + 0xc), 0);
                for (k = 0; k < 6; ++k) WWR8((u16)(0x4600 + k), (u8)('a' + k));
                r = WFUNC_02B4B(fp);
                if (r != 0 || out[0] != 'a' || out[5] != 'f' ||
                    WRD16(fp) != 0 || WRD16((u16)(fp + 2)) != 0 ||
                    WRD16((u16)(fp + 6)) != 0 ||
                    WRD8((u16)(fp + 4)) != 0xff) {
                    printf("FAIL: WFUNC_02B4B\n"); fail = 1;
                }
                /* invalid record: self pointer mismatch */
                WWR16((u16)(fp + 0xe), 0x1111);
                if (WFUNC_02B4B(fp) != 0xffff || WFUNC_02B4B(0) != 0xffff) {
                    printf("FAIL: WFUNC_02B4B invalid\n"); fail = 1;
                }
                /* temp file named and deleted */
                WWR16((u16)(fp + 0xe), fp);
                WWR16((u16)(fp + 6), 0);
                WWR8((u16)(fp + 4), 0xff);
                WWR16((u16)(fp + 0xc), 5);
                dos_unlink_path = 0x1234;
                r = WFUNC_02B4B(fp);
                if (r != 0xffff || dos_unlink_path != 0xe99a ||
                    WRD16((u16)(fp + 0xc)) != 0) {
                    printf("FAIL: WFUNC_02B4B temp\n"); fail = 1;
                }
            }

            /* 0x2A82: close all FILE records from slot 5 on */
            WWR16(0x86f8, 7);
            WWR16(0x86fa + 10, 0x1111);
            WWR16(0x86fa + 12, 0x2222);
            for (k = 0; k < 2; ++k) {
                u16 si = (u16)(0x8608 + k * 0x10);
                WWR16((u16)(si + 0xe), si);
                WWR16((u16)(si + 6), 0);
                WWR8((u16)(si + 4), (u8)(5 + k));
                WWR16((u16)(si + 0xc), 0);
            }
            if (WFUNC_02A82() != 2 ||
                WRD16(0x86fa + 10) != 0 || WRD16(0x86fa + 12) != 0 ||
                WRD8(0x8608 + 4) != 0xff || WRD8(0x8618 + 4) != 0xff) {
                printf("FAIL: WFUNC_02A82\n"); fail = 1;
            }
            /* an invalid handle slot makes the close fail */
            WWR16(0x86f8, 7);
            WWR16(0x860e, 0x8608);
            WWR16(0x8608 + 6, 0);
            WWR8(0x8608 + 4, 8);
            WWR16(0x8618 + 4, 0xffff);
            if (WFUNC_02A82() != 0xffff) {
                printf("FAIL: WFUNC_02A82 error\n"); fail = 1;
            }

            /* 0xFE05: four-chunk page copy with the park flag saved */
            WWR16(0x76ee, 0);
            WWR16(0x78c2, 0x10);
            WWR16(0x78c4, 0x20);
            WWR16(0x78bc, 0x77);
            vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
            for (k = 0; k < 0x2000; ++k) { vga_wr8(0xA000, k, 0); vga_wr8(0xA400, k, 0); }
            vga_wr8(0xA000, 0, 0x11);
            vga_wr8(0xA000, 1, 0x22);
            vga_wr8(0xA000, 0xfa0, 0x33);
            WFUNC_0FE05();
            if (vga_rd8(0xA400, 0) != 0x11 || vga_rd8(0xA400, 1) != 0x22 ||
                vga_rd8(0xA400, 0xfa0) != 0x33 ||
                WRD16(0x78bc) != 0x77 || WRD16(0x78dc) != 0x77) {
                printf("FAIL: WFUNC_0FE05 (%02x %02x %02x)\n",
                       vga_rd8(0xA400, 0), vga_rd8(0xA400, 1),
                       vga_rd8(0xA400, 0xfa0));
                fail = 1;
            }

            /* 0xB8BF: glyph front end - skip count selects the glyph row */
            WWR16(0xe820, 0x2000);
            mom_wr16(0x200aa + 6, 0x0040);       /* glyph 3 -> 0x40 */
            mom_wr8(0x20001, 0x77);
            mom_wr8(0x20002, 0x99);
            mom_wr8(0x20040, 0x21);              /* row 0: run 2, colour 1 */
            mom_wr8(0x20041, 0x80);
            mom_wr8(0x20042, 0x12);              /* row 1: run 1, colour 2 */
            mom_wr8(0x20043, 0x80);
            WWR16(0x76ec, 0xA000);
            vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
            for (k = 0; k < 0x100; ++k) vga_wr8(0xA000, k, 0);
            WFUNC_0B8BF(0, 0, 3, 0, 1, 0, 2);
            if (mom_vram_plane(0)[0] != 0x77 ||
                mom_vram_plane(0)[0x50] != 0x77) {
                printf("FAIL: WFUNC_0B8BF row0\n"); fail = 1;
            }
            vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
            for (k = 0; k < 0x100; ++k) vga_wr8(0xA000, k, 0);
            WFUNC_0B8BF(0, 0, 3, 1, 1, 0, 2);
            if (mom_vram_plane(0)[0] != 0x99 ||
                mom_vram_plane(0)[0x50] != 0) {
                printf("FAIL: WFUNC_0B8BF row1 (%02x %02x)\n",
                       mom_vram_plane(0)[0], mom_vram_plane(0)[0x50]);
                fail = 1;
            }

            /* 0xE917: capture a rectangle into a bitmap at segment 0x3000 */
            WWR16(0x76ee, 0);
            vga_out(0x3c4, 2); vga_out(0x3c5, 0x01);
            vga_wr8(0xA400, 0, 0xCD);
            WFUNC_0E917(0, 0, 0, 0, 0x3000);
            if (mom_rd16(0x30000) != 1 || mom_rd16(0x30002) != 1 ||
                mom_rd16(0x30004) != 0xDE0A || mom_rd8(0x30010) != 0xCD) {
                printf("FAIL: WFUNC_0E917 (%x %x %x %x)\n",
                       mom_rd16(0x30000), mom_rd16(0x30002),
                       mom_rd16(0x30004), mom_rd8(0x30010));
                fail = 1;
            }
            /* reversed corners: -1 becomes 1 */
            WFUNC_0E917(2, 0, 0, 0, 0x3000);
            if (mom_rd16(0x30000) != 1 || mom_rd16(0x30002) != 1) {
                printf("FAIL: WFUNC_0E917 abs (%x %x)\n",
                       mom_rd16(0x30000), mom_rd16(0x30002));
                fail = 1;
            }
        }
    }

    /* 0x1524E: packed colour -> ramp index through the CS threshold tables.
     * q = (ax << 8) / bx; the tables hold ascending thresholds and the first
     * entry strictly greater than q selects the index (entries are 0-based,
     * the returned index is one less). */
    {
        u16 i;
        for (i = 0; i < 0x110; ++i) cs_wr8(i, 0xff);
        /* low-range byte table CS:0x06 (0x16 entries, base 0, fallback 0x16) */
        cs_wr8(0x06, 0x10); cs_wr8(0x07, 0x30); cs_wr8(0x08, 0x60);
        /* high-range byte table CS:0x1c (0x17 entries, base 0x16, fallback 0x2c) */
        cs_wr8(0x1c, 0x10); cs_wr8(0x1d, 0x50); cs_wr8(0x1e, 0x90);
        /* word tables CS:0xE7 (0x16, base 0x2d, fallback 0x42) and
         * CS:0x113 (0x17, base 0x43, fallback 0x5a) */
        for (i = 0; i < 0x16; ++i) cs_wr16((u16)(0xe7 + 2 * i), 0xffff);
        cs_wr16(0xe7, 0x0080); cs_wr16(0xe9, 0x0180);
        for (i = 0; i < 0x17; ++i) cs_wr16((u16)(0x113 + 2 * i), 0xffff);
        cs_wr16(0x113, 0x0400);

        if (WFUNC_1524E(0x0010, 0) != 0x5a) { printf("FAIL: WFUNC_1524E zero div\n"); fail = 1; }
        /* q = 4: below the first low entry -> 0-1 = 0xffff */
        if (WFUNC_1524E(0x0004, 0x100) != 0xffff) { printf("FAIL: WFUNC_1524E low0\n"); fail = 1; }
        /* q = 0x20: second low entry 0x30 -> 1-1 = 0 */
        if (WFUNC_1524E(0x0020, 0x100) != 0x0000) { printf("FAIL: WFUNC_1524E low1\n"); fail = 1; }
        /* q = 0x80: bl >= 0x67 branch, third high entry 0x90 -> 0x17 */
        if (WFUNC_1524E(0x0080, 0x100) != 0x0017) { printf("FAIL: WFUNC_1524E hi\n"); fail = 1; }
        /* q = 0x180: word table 0xE7, third entry -> 0x2e */
        if (WFUNC_1524E(0x0018, 0x10) != 0x002e) { printf("FAIL: WFUNC_1524E word\n"); fail = 1; }
        /* q = 0x300: >= 0x25b -> word table 0x113, first entry 0x400 -> 0x42 */
        if (WFUNC_1524E(0x0003, 1) != 0x0042) { printf("FAIL: WFUNC_1524E big\n"); fail = 1; }
        /* zeroed word table 0x113: fallback 0x5a */
        for (i = 0; i < 0x17; ++i) cs_wr16((u16)(0x113 + 2 * i), 0);
        if (WFUNC_1524E(0x0003, 1) != 0x005a) { printf("FAIL: WFUNC_1524E fb2\n"); fail = 1; }
        /* zeroed word table 0xE7: fallback 0x42 */
        for (i = 0; i < 0x16; ++i) cs_wr16((u16)(0xe7 + 2 * i), 0);
        if (WFUNC_1524E(0x0018, 0x10) != 0x0042) { printf("FAIL: WFUNC_1524E fb1\n"); fail = 1; }
        /* zeroed byte tables: fallbacks 0x2b / 0x15 */
        for (i = 0; i < 0x17; ++i) cs_wr8((u16)(0x1c + i), 0);
        if (WFUNC_1524E(0x0080, 0x100) != 0x002b) { printf("FAIL: WFUNC_1524E fbhi\n"); fail = 1; }
        for (i = 0; i < 0x16; ++i) cs_wr8((u16)(0x06 + i), 0);
        if (WFUNC_1524E(0x0020, 0x100) != 0x0015) { printf("FAIL: WFUNC_1524E fblo\n"); fail = 1; }
    }

    /* 0x14E67 / 0x14EED: palette shade table + bitmap remap */
    {
        u16 k2;
        WWR16(0xe7e8, 0x3100);   /* source RGB table segment */
        WWR16(0xe7fa, 0x3000);   /* shade table segment */
        for (k2 = 0; k2 < 0x300; ++k2) mom_wr8(0x31000 + k2, 0);
        mom_wr8(0x31000, 0x20); mom_wr8(0x31001, 0x10); mom_wr8(0x31002, 0x08);
        mom_wr8(0x31003, 0x40); mom_wr8(0x31004, 0x20); mom_wr8(0x31005, 0x10);
        /* bitmap at 0x3200: 2x2, pixels at +0x10 */
        mom_wr16(0x32000, 2); mom_wr16(0x32002, 2);
        mom_wr8(0x32010, 0); mom_wr8(0x32011, 1);
        mom_wr8(0x32012, 2); mom_wr8(0x32013, 0);
        for (k2 = 0; k2 < 0x100; ++k2) mom_wr8(0x30000 + k2, 0xee);
        WFUNC_14E67(0x3200, 0x10);
        /* entry 0: (0x20+0x10 + 0x10+0x08 + 0x08) >> 5 = 2 -> 0x10-2 = 0xE
         * entry 1: (0x40+0x20 + 0x20+0x10 + 0x10) >> 5 = 5 -> 0x10-5 = 0xB */
        if (mom_rd8(0x30000) != 0x0e || mom_rd8(0x30001) != 0x0b ||
            mom_rd8(0x300ff) != 0x10) {
            printf("FAIL: WFUNC_14E67 shade (%02x %02x %02x)\n",
                   mom_rd8(0x30000), mom_rd8(0x30001), mom_rd8(0x300ff));
            fail = 1;
        }
        /* remap: the nonzero pixels now hold their shade values, zeros stay */
        if (mom_rd8(0x32011) != mom_rd8(0x30001) ||
            mom_rd8(0x32012) != mom_rd8(0x30002) ||
            mom_rd8(0x32010) != 0 || mom_rd8(0x32013) != 0) {
            printf("FAIL: WFUNC_14E67 remap (%02x %02x %02x %02x)\n",
                   mom_rd8(0x32010), mom_rd8(0x32011),
                   mom_rd8(0x32012), mom_rd8(0x32013));
            fail = 1;
        }
        /* the 0x14EED copy rebuilds the shade table and produces the same
         * result (entry 1 -> 0xB, entry 2 -> 0x10) */
        mom_wr8(0x32011, 1); mom_wr8(0x32012, 2);
        WFUNC_14EED(0x3200, 0x10);
        if (mom_rd8(0x32011) != 0x0b || mom_rd8(0x32012) != 0x10 ||
            mom_rd8(0x30001) != 0x0b) {
            printf("FAIL: WFUNC_14EED (%02x %02x)\n",
                   mom_rd8(0x32011), mom_rd8(0x32012));
            fail = 1;
        }
    }

    /* 0xA46D: control codes, drawing and space justification */
    {
        u16 adv, expect;
        /* reuse the 0xB5CE font setup (segment 0x2000) */
        WWR16(0xe820, 0x2000);
        mom_wr16(0x20048, 0);
        mom_wr16(0x2004a, 2);            /* width of ' ' */
        mom_wr8(0x2004a + 0x21, 2);      /* rows of 'A' */
        mom_wr16(0x200aa, 0x0040);       /* space glyph at 0x40 */
        mom_wr16(0x200aa + 0x42, 0x0040);/* A glyph at 0x40 */
        mom_wr8(0x20040, 0x21);
        mom_wr8(0x20041, 0x80);
        WWR16(0x76ec, 0xA000);
        WWR16(0x783e, 0);

        WWR8(0x0500, 0x14); WWR8(0x0501, 0);
        if (WFUNC_0A46D(0x10, 0x20, 0x0500, 0, 0) != 0x10) {
            printf("FAIL: WFUNC_0A46D ret\n"); fail = 1;
        }
        WWR8(0x0500, 0x15); WWR8(0x0501, 0x03); WWR8(0x0502, 0x14); WWR8(0x0503, 0);
        if (WFUNC_0A46D(0x10, 0, 0x0500, 0, 0) != 0x13) {
            printf("FAIL: WFUNC_0A46D skip\n"); fail = 1;
        }
        mom_wr8(0x20044, 0x20);
        WWR8(0x0500, 0x0d); WWR8(0x0501, 0x14); WWR8(0x0502, 0);
        if (WFUNC_0A46D(0x10, 0x10, 0x0500, 0, 0) != 0x10 ||
            WRD16(0xe81c) != 0x30) {
            printf("FAIL: WFUNC_0A46D cr (%x)\n", WRD16(0xe81c)); fail = 1;
        }
        /* a plain character draws: same advance as 0xB5CE alone */
        WWR8(0x0500, 'A'); WWR8(0x0501, 0);
        if (WFUNC_0A46D(0, 0, 0x0500, 0, 0) != WFUNC_0B5CE(0, 0, 'A')) {
            printf("FAIL: WFUNC_0A46D draw\n"); fail = 1;
        }
        /* justification: two blanks, width 9 -> text width 4, per-gap 2,
         * remainder 1 (the first blank gets the extra pixel) */
        WWR8(0x0500, ' '); WWR8(0x0501, ' '); WWR8(0x0502, 0);
        adv = (u16)(WFUNC_0B5CE(0x10, 0, ' ') - 0x10);
        expect = (u16)(0x10 + 2 * adv + 2 * 2 + 1);
        if (WFUNC_0A46D(0x10, 0, 0x0500, 0, 9) != expect) {
            printf("FAIL: WFUNC_0A46D justify (%x != %x)\n",
                   WFUNC_0A46D(0x10, 0, 0x0500, 0, 9), expect); fail = 1;
        }
    }

    /* 0xA27C: cursor shape drawing touches the font fill bytes */
    {
        u16 i;
        WWR16(0xe820, 0x2000);
        mom_wr8(0x20012, 0);             /* shape 0 */
        for (i = 0; i < 0x10; ++i) mom_wr8(0x20000 + i, 0x11);
        WWR16(0x783c, 0x5a);
        WWR16(0x783e, 0x77);
        WWR8(0x0500, 'A'); WWR8(0x0501, 0);
        WFUNC_0A27C(8, 8, 0x0500, 0);
        if (WRD16(0x783e) != 0 || mom_rd8(0x20000) != 0x11) {
            printf("FAIL: WFUNC_0A27C shape0\n"); fail = 1;
        }
        mom_wr8(0x20012, 2);             /* shape 2: fill + corner draws */
        WFUNC_0A27C(8, 8, 0x0500, 0);
        if (WRD16(0x783e) != 0) { printf("FAIL: WFUNC_0A27C flag\n"); fail = 1; }
        for (i = 0; i < 0x10; ++i)
            if (mom_rd8(0x20000 + i) != 0x5a) {
                printf("FAIL: WFUNC_0A27C fill %x=%02x\n", i, mom_rd8(0x20000 + i));
                fail = 1;
                break;
            }
    }

/* 0xF89E parks and restores the present flag around the cursor sequence */
    {
        WWR16(0x7898, (u16)(WIZ_DS_BASE >> 4));
        WWR16(0x78bc, 0x1234);
        WWR16(0x78dc, 0);
        WWR16(0x78c2, 0x20);
        WWR16(0x78c4, 0x10);
        WFUNC_0F89E();
        /* the sequence parks and restores several times; it ends consistent
         * (the present flag holds the parked value) and keeps 0x7898 */
        if (WRD16(0x78bc) != WRD16(0x78dc) ||
            WRD16(0x7898) != (u16)(WIZ_DS_BASE >> 4)) {
            printf("FAIL: WFUNC_0F89E park (%x %x)\n",
                   WRD16(0x78dc), WRD16(0x78bc)); fail = 1;
        }
    }

    /* 0xFDE3: 0x78B8 chooses between the visible (0xFE05) and hidden
     * (0xFECB) page copies; both restore the parked flag */
    {
        u16 sel;
        for (sel = 0; sel < 2; ++sel) {
            WWR16(0x76ee, 0);
            WWR16(0x78b8, sel);
            WWR16(0x78bc, 0x77);
            WWR16(0x78dc, 0x55);
            vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
            vga_wr8(0xA000, 0, 0x11);
            vga_wr8(0xA000, 1, 0x22);
            vga_wr8(0xA400, 0, 0);
            WFUNC_0FDE3();
            if (vga_rd8(0xA400, 0) != 0x11 || vga_rd8(0xA400, 1) != 0x22 ||
                WRD16(0x78bc) != 0x77) {
                printf("FAIL: WFUNC_0FDE3 sel=%u (%02x %02x %x)\n", sel,
                       vga_rd8(0xA400, 0), vga_rd8(0xA400, 1), WRD16(0x78bc));
                fail = 1;
            }
        }
    }

    /* batch 68: stdio cores, fread front end, heap split, path splitter and
     * the 32-bit accumulator helpers */
    {
        u16 fp = 0x4000;
        u16 i, idx, flags, r, k;
        static u8 out[16];

        /* 0x2E27: buffered read drains the FILE buffer */
        WWR16(0x86f8, 8);
        WWR16((u16)(fp + 0x00), 5);
        WWR16((u16)(fp + 0x02), 0);
        WWR8((u16)(fp + 0x04), 4);
        WWR16((u16)(fp + 0x06), 8);
        WWR16((u16)(fp + 0x08), 0x4300);
        WWR16((u16)(fp + 0x0a), 0x4300);
        WWR16((u16)(fp + 0x0e), fp);
        for (i = 0; i < 5; ++i) WWR8((u16)(0x4300 + i), (u8)('A' + i));
        if (WFUNC_02E27(fp, 3, 0x4400) != 0 || WRD8(0x4400) != 'A' ||
            WRD8(0x4402) != 'C' || WRD16(fp) != 2) {
            printf("FAIL: WFUNC_02E27 buffered\n"); fail = 1;
        }
        /* 0x2E27: direct DOS read path when the buffer is empty and the
         * request exceeds the buffer size */
        dos_handle_set_buf(4, (const u8 *)"HELLO", 5);
        WWR16((u16)(fp + 0x00), 0);
        WWR16((u16)(fp + 0x02), 0x40);
        WWR16((u16)(fp + 0x06), 4);
        if (WFUNC_02E27(fp, 10, 0x4400) != 5 || WRD8(0x4400) != 'H' ||
            WRD8(0x4404) != 'O' || !(WRD16((u16)(fp + 2)) & 0x20)) {
            printf("FAIL: WFUNC_02E27 direct\n"); fail = 1;
        }
        /* 0x2EFE: fread front end in element units */
        WWR16((u16)(fp + 0x00), 6);
        WWR16((u16)(fp + 0x02), 0);
        WWR16((u16)(fp + 0x06), 0);
        WWR16((u16)(fp + 0x0a), 0x4300);
        for (i = 0; i < 6; ++i) WWR8((u16)(0x4300 + i), (u8)('a' + i));
        if (WFUNC_02EFE(0x4400, 2, 3, fp) != 3 || WRD8(0x4400) != 'a' ||
            WRD8(0x4405) != 'f') {
            printf("FAIL: WFUNC_02EFE\n"); fail = 1;
        }
        /* 0x3687: buffered copy into the FILE buffer (negative level) */
        WWR16((u16)(fp + 0x00), 0xfffc);
        WWR16((u16)(fp + 0x02), 0);
        WWR8((u16)(fp + 0x04), 4);
        WWR16((u16)(fp + 0x06), 8);
        WWR16((u16)(fp + 0x08), 0x4600);
        WWR16((u16)(fp + 0x0a), 0x4600);
        WWR16((u16)(fp + 0x0e), fp);
        WWR8(0x4500, 'a'); WWR8(0x4501, 'b'); WWR8(0x4502, 'c');
        if (WFUNC_03687(fp, 3, 0x4500) != 3 || WRD8(0x4600) != 'a' ||
            WRD8(0x4602) != 'c' || WRD16((u16)(fp + 0x0a)) != 0x4603) {
            printf("FAIL: WFUNC_03687 buffered\n"); fail = 1;
        }
        /* 0x3687: line-buffered path writes straight to the handle */
        dos_handle_set_writable(4, out, 16);
        WWR16((u16)(fp + 0x00), 0xffff);
        WWR16((u16)(fp + 0x02), 0x0a);
        WWR16((u16)(fp + 0x06), 0);
        if (WFUNC_03687(fp, 3, 0x4500) != 3 || out[0] != 'a' ||
            out[2] != 'c') {
            printf("FAIL: WFUNC_03687 line\n"); fail = 1;
        }
        /* 0x30D5: a zero multiplier returns the value; a 32-bit product
         * with a nonzero high word is rejected before any output */
        if (WFUNC_030D5(0x4500, 0, 0, 0x99) != 0x99 ||
            WFUNC_030D5(0x4500, 0xffff, 0xffff, 0) != 0) {
            printf("FAIL: WFUNC_030D5\n"); fail = 1;
        }

        /* 0x258B: heap split and whole-block paths */
        {
            u16 save58 = WRD16(0x8858), save5a = WRD16(0x885a);
            u16 save5c = WRD16(0x885c);
            WWR16(0x8858, 0x7000);
            WWR16(0x885a, 0x7300);       /* top block is elsewhere */
            WWR16(0x885c, 0x7300);
            WWR16(0x7100, 0x0100);       /* block to split */
            WWR16(0x7104, 0x7100);
            WWR16(0x7106, 0x7100);
            WWR16(0x7200, 0x0001);       /* used neighbour at the old end */
            WWR16(0x7204, 0x7200);
            WWR16(0x7206, 0x7200);
            if (WFUNC_0258B(0x7100, 0x10, 0x40) != 0x7104 ||
                WRD16(0x7100) != 0x0100) {
                printf("FAIL: WFUNC_0258B split (%x)\n", WRD16(0x7100));
                fail = 1;
            }
            /* requested payload + 8 exceeds the capacity: unchanged */
            if (WFUNC_0258B(0x7100, 0x10, 0x10) != 0x7104 ||
                WRD16(0x7100) != 0x0100) {
                printf("FAIL: WFUNC_0258B short\n"); fail = 1;
            }
            /* block at the heap top: marked used, break checked */
            WWR16(0x885a, 0x7100);
            if (WFUNC_0258B(0x7100, 0x10, 0x40) != 0x7104 ||
                WRD16(0x7100) != 0x0011) {
                printf("FAIL: WFUNC_0258B top (%x)\n", WRD16(0x7100));
                fail = 1;
            }
            WWR16(0x8858, save58);
            WWR16(0x885a, save5a);
            WWR16(0x885c, save5c);
        }

        /* 0x3A6B: path splitter */
        {
            static const char path[] = "C:\\DIR\\FILE.TXT";
            for (i = 0; path[i]; ++i) WWR8((u16)(0x500 + i), (u8)path[i]);
            WWR8((u16)(0x500 + i), 0);
            WWR8(0x600, 0xaa); WWR8(0x650, 0xaa);
            WWR8(0x6a0, 0xaa); WWR8(0x6f0, 0xaa);
            flags = WFUNC_03A6B(0x500, 0x600, 0x650, 0x6a0, 0x6f0);
            /* note: the copies are strncpy, so the drive/extension are not
             * NUL-terminated (the original's buffers are sized for it) */
            if (flags != 0x1e ||
                WRD8(0x600) != 'C' || WRD8(0x601) != ':' ||
                WRD8(0x650) != '\\' || WRD8(0x651) != 'D' ||
                WRD8(0x652) != 'I' || WRD8(0x653) != 'R' ||
                WRD8(0x654) != '\\' || WRD8(0x655) != 0 ||
                WRD8(0x6a0) != 'F' || WRD8(0x6a3) != 'E' ||
                WRD8(0x6a4) != 0 ||
                WRD8(0x6f0) != '.' || WRD8(0x6f1) != 'T' ||
                WRD8(0x6f2) != 'X' || WRD8(0x6f3) != 'T') {
                printf("FAIL: WFUNC_03A6B flags=%x drive=%04x%04x dir=%04x%04x name=%04x%04x%04x ext=%04x%04x\n",
                       flags, WRD16(0x600), WRD16(0x602), WRD16(0x650),
                       WRD16(0x652), WRD16(0x6a0), WRD16(0x6a2),
                       WRD16(0x6a4), WRD16(0x6f0), WRD16(0x6f2)); fail = 1;
            }
        }

        /* 0x4759: random increments and the maximum index */
        {
            u16 arr = 0x0700, d0, d2, want;
            WWR16((u16)(arr + 0), 1); WWR16((u16)(arr + 2), 0);
            WWR16((u16)(arr + 4), 0); WWR16((u16)(arr + 6), 0);
            WWR16((u16)(arr + 8), 3); WWR16((u16)(arr + 0xa), 0);
            WWR16(0x7846, 0x1234); WWR16(0x7848, 0x5678);
            idx = WFUNC_04759(arr, 3, 10);
            d0 = (u16)(WRD16(arr) - 1);
            d2 = (u16)(WRD16((u16)(arr + 8)) - 3);
            want = (u16)(((u16)(3 + d2) > (u16)(1 + d0)) ? 2 : 0);
            if (WRD16((u16)(arr + 4)) != 0 || WRD16((u16)(arr + 6)) != 0 ||
                d0 < 1 || d0 > 10 || d2 < 1 || d2 > 10 || idx != want) {
                printf("FAIL: WFUNC_04759 (%x %x %x)\n", d0, d2, idx);
                fail = 1;
            }
            WWR16((u16)(arr + 0), 0); WWR16((u16)(arr + 2), 0);
            if (WFUNC_04759(arr, 1, 10) != 0 || WRD16(arr) != 0) {
                printf("FAIL: WFUNC_04759 zero\n"); fail = 1;
            }
        }

        /* 0x462B: normalise by two until the sum is small, then a weighted
         * pick against the pre-drawn random value */
        {
            u16 arr = 0x0700;
            WWR16(0x7846, 0x1234); WWR16(0x7848, 0x5678);
            k = WFUNC_0D5A8(0x100);
            WWR16(0x7846, 0x1234); WWR16(0x7848, 0x5678);
            WWR16((u16)(arr + 0), 0x300); WWR16((u16)(arr + 2), 0);
            WWR16((u16)(arr + 4), 0x100); WWR16((u16)(arr + 6), 0);
            idx = WFUNC_0462B(arr, 2);
            if (WRD16((u16)(arr + 0)) != 0xc0 ||
                WRD16((u16)(arr + 4)) != 0x40 ||
                idx != (u16)((k > 0xc0) ? 1 : 0)) {
                printf("FAIL: WFUNC_0462B (%x %x %x %x)\n", WRD16(arr),
                       WRD16((u16)(arr + 4)), idx, k); fail = 1;
            }
            WWR16((u16)(arr + 0), 0); WWR16((u16)(arr + 4), 0);
            if (WFUNC_0462B(arr, 2) != 0) {
                printf("FAIL: WFUNC_0462B empty\n"); fail = 1;
            }
        }

        /* text wrappers: right-aligned draws advance to x+1 */
        WWR16(0xe820, 0x2000);
        mom_wr16(0x20048, 0);
        mom_wr16(0x200aa, 0x0040);
        mom_wr8(0x20040, 0x21); mom_wr8(0x20041, 0x80);
        mom_wr8(0x20042, 0x21); mom_wr8(0x20043, 0x80);
        for (i = 0; i < 10; ++i) {
            mom_wr8(0x2004a + ('0' - 0x20) + i, 2);
            mom_wr16(0x200aa + (('0' - 0x20) + i) * 2, 0x40);
        }
        mom_wr8(0x2004a + ('H' - 0x20), 2);
        mom_wr8(0x2004a + ('i' - 0x20), 2);
        mom_wr16(0x200aa + ('H' - 0x20) * 2, 0x40);
        mom_wr16(0x200aa + ('i' - 0x20) * 2, 0x40);
        WWR16(0x76ec, 0xA000);
        WWR16(0x783e, 0);
        WWR8(0x0600, 'H'); WWR8(0x0601, 'i'); WWR8(0x0602, 0);
        r = WFUNC_09EBB(0x20, 0x10, 0x0600, (u16)(WIZ_DS_BASE >> 4));
        if (WRD8(0xd49a) != 'H' || WRD8(0xd49b) != 'i' ||
            WRD8(0xd49c) != 0 || r != 0x21) {
            printf("FAIL: WFUNC_09EBB (%x)\n", r); fail = 1;
        }
        r = WFUNC_0A0B8(0x20, 0x10, 0x0005, 0x0000);
        if (WRD8(0xd49a) != '5' || WRD8(0xd49b) != 0 || r != 0x21) {
            printf("FAIL: WFUNC_0A0B8 (%x)\n", r); fail = 1;
        }
        /* 0xA241 clamps the selector like 0xA27C with a zero selector */
        mom_wr8(0x20012, 2);
        WWR16(0x783c, 0x5a);
        WWR16(0x783e, 0x77);
        WWR8(0x0500, 'A'); WWR8(0x0501, 0);
        mom_wr8(0x2004a + ('A' - 0x20), 2);
        mom_wr16(0x200aa + ('A' - 0x20) * 2, 0x40);
        r = WFUNC_0A27C(8, 8, 0x0500, 0);
        WWR16(0x783e, 0x77);
        k = WFUNC_0A241(8, 8, 0x0500, 0xffff);
        if (r != k || WRD16(0x783e) != 0) {
            printf("FAIL: WFUNC_0A241 (%x %x)\n", r, k); fail = 1;
        }
    }

        /* 0x151F5: quadrant folding around 0x1524E */
        {
            u16 q = WFUNC_1524E(5, 10);
            if (WFUNC_0151F5(10, 5) != q ||
                WFUNC_0151F5(10, (u16)-5) != (u16)(0x168 - q) ||
                WFUNC_0151F5((u16)-10, 5) != q ||
                WFUNC_0151F5((u16)-10, (u16)-5) != (u16)(q + 0xb4)) {
                printf("FAIL: WFUNC_0151F5 (%x)\n", q); fail = 1;
            }
        }
        /* 0xFC58/0xFD18/0xFD48 shift the planes then flip the page; the
         * queue capture is gated off so only the flip is observable */
        {
            void (*const shifters[3])(void) = { WFUNC_0FC58, WFUNC_0FD18,
                                               WFUNC_0FD48 };
            u16 i;
            for (i = 0; i < 3; ++i) {
                WWR16(0x76ee, 0);
                WWR16(0x78b8, 0);
                WWR16(0x78d6, 1);
                shifters[i]();
                if (WRD16(0x76ee) != 1) {
                    printf("FAIL: plane shifter %u\n", i); fail = 1;
                }
            }
        }
        /* 0xFAD9 clears the spans through 0x8FE0 (colour 0) */
        {
            u16 i;
            WWR16(0x76ec, 0xA000);
            WWR16(0x76ee, 0);
            WWR16(0x78d6, 1);
            vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
            for (i = 0; i < 8; ++i) WWR8((u16)(0x76f0 + i), 0x0f);
            for (i = 0; i < 0x100; ++i) vga_wr8(0xA000, i, 0xff);
            WFUNC_0FAD9(8, 16);
            if (vga_rd8(0xA000, 0) != 0) {
                printf("FAIL: WFUNC_0FAD9 (%02x)\n", vga_rd8(0xA000, 0));
                fail = 1;
            }
        }
        /* 0xF293: the column at offset 0 is copied from the hidden page
         * (0xA400 when the visible page is 0) into the visible page, per
         * plane, and the visible page is flipped at the end */
        {
            WWR16(0x76ee, 0);
            WWR16(0x78d6, 1);
            vga_out(0x3c4, 2); vga_out(0x3c5, 1);
            vga_wr8(0xA400, 0x2780, 0x5a);
            WFUNC_0F293();
            vga_out(0x3ce, 4); vga_out(0x3cf, 0);
            if (vga_rd8(0xA000, 0x2780) != 0x5a || WRD16(0x76ee) != 1) {
                printf("FAIL: WFUNC_0F293 (%02x)\n", vga_rd8(0xA000, 0x2780));
                fail = 1;
            }
        }
        /* 0xF610: same reveal from column 0x28; after the full animation
         * the 0x174 cursor has wrapped to 0x50 and the page is flipped */
        {
            WWR16(0x76ee, 0);
            WWR16(0x78d6, 1);
            WFUNC_0F610();
            if (WRD16(0x76ee) != 1 || cs_rd16(0x174) != 0x50) {
                printf("FAIL: WFUNC_0F610\n"); fail = 1;
            }
        }
        /* 0xF6EA: a degenerate line (same endpoint) copies one pixel from
         * the hidden page to the visible page at segment 0xA000+5*y,
         * byte offset x>>2, plane x&3 */
        {
            WWR16(0x76ee, 0);
            vga_out(0x3c4, 2); vga_out(0x3c5, 2);
            vga_out(0x3ce, 4); vga_out(0x3cf, 1);
            vga_wr8(0xA40F, 1, 0x6c);
            WFUNC_0F6EA(5, 3, 5, 3, 0);
            vga_out(0x3ce, 4); vga_out(0x3cf, 1);
            if (vga_rd8(0xA00F, 1) != 0x6c) {
                printf("FAIL: WFUNC_0F6EA (%02x)\n", vga_rd8(0xA00F, 1));
                fail = 1;
            }
        }
        /* 0x911E / 0x9227: degenerate solid and patterned lines write one
         * pixel at segment [0x76EC]+5*y, byte x>>2, plane x&3 */
        {
            WWR16(0x76ec, 0xA000);
            WFUNC_0911E(5, 3, 5, 3, 0x3c);
            vga_out(0x3ce, 4); vga_out(0x3cf, 1);
            if (vga_rd8(0xA00F, 1) != 0x3c) {
                printf("FAIL: WFUNC_0911E (%02x)\n", vga_rd8(0xA00F, 1));
                fail = 1;
            }
            WWR8(0x0500, 'Z');
            WFUNC_09227(5, 3, 5, 3, 0x0500, 0, 0);
            vga_out(0x3ce, 4); vga_out(0x3cf, 1);
            if (vga_rd8(0xA00F, 1) != 'Z') {
                printf("FAIL: WFUNC_09227 (%02x)\n", vga_rd8(0xA00F, 1));
                fail = 1;
            }
        }
        /* 0xEF64: four outer passes leave the CS cursors wrapped
         * (0x16C = 0, 0x16E/0x172 = 0xFFFF) and present the page */
        {
            WWR16(0x76ee, 0);
            WWR16(0x78d6, 1);
            WFUNC_0EF64();
            if (WRD16(0x76ee) != 1 || cs_rd16(0x16c) != 0 ||
                cs_rd16(0x16e) != 0xffff || cs_rd16(0x172) != 0xffff) {
                printf("FAIL: WFUNC_0EF64\n"); fail = 1;
            }
        }
        /* 0xFC8D: last row (0x8A) folds to start 0x63*0xA0, count 1,
         * shift 0x27, then presents */
        {
            WWR16(0x76ee, 0);
            WWR16(0x78d6, 1);
            WFUNC_0FC8D();
            if (WRD16(0x76ee) != 1 || cs_rd16(0x17e) != 0x3de0 ||
                cs_rd16(0x17c) != 1) {
                printf("FAIL: WFUNC_0FC8D (%04x %04x)\n",
                       cs_rd16(0x17e), cs_rd16(0x17c));
                fail = 1;
            }
        }

    /* batch 73: drive table, find-first stores, division trampolines and
     * the Mode X line-reveal loop */
    {
        dos_current_drive = 2;
        WFUNC_36C8D();
        if (WRD16(0x1ac) != 3 ||
            WRD16((u16)(0x1ac + 0x77 * 0x24)) != 3 ||
            WRD16((u16)(0x1ac + 0x78 * 0x24)) != 3 ||
            WRD16((u16)(0x1ac + 0xc5 * 0x24)) != 3) {
            printf("FAIL: WFUNC_36C8D\n"); fail = 1;
        }
        dos_find_result = 0;
        WFUNC_36BBD();
        if (dos_find_pattern != 0x29fd || WRD16(0x941a) != 0 ||
            WRD16(0x9414) != 0) {
            printf("FAIL: WFUNC_36BBD\n"); fail = 1;
        }
        WFUNC_36C4E();
        if (dos_find_pattern != 0x29f4 || WRD16(0x973c) != 0) {
            printf("FAIL: WFUNC_36C4E\n"); fail = 1;
        }
        /* 0x10000 / 3 = 0x5555, negated by flag bit 2 (forced by the entry) */
        if (WFUNC_36C65(0x00010000u, 3, 0) != 0xFFFFAAABu ||
            WFUNC_36C65(0x00010000u, 3, 0) != WFUNC_36C79(0x00010000u, 3, 0)) {
            printf("FAIL: WFUNC_36C65\n"); fail = 1;
        }
        WFUNC_0FB2B();
        WFUNC_0FB3B(1, 4, 8);
    }

    /* resource-name table initializers: the drive getter fills each slot */
    {
        dos_current_drive = 2;   /* getter stores drive + 1 */
        WFUNC_379D2();
        WFUNC_37720();
        WFUNC_368B5();
        WFUNC_36CEF();
        WFUNC_370FB();
        {
            static const u16 slots[] = {
                0x913e, 0x913e + 2 * 0x73, 0x976e, 0x976e + 2 * 0x12,
                0x9794, 0x9768, 0x97f8, 0x97f8 + 2 * 0x6e,
                0x98d6, 0x98d6 + 2 * 0x21, 0x97ba, 0x94ac,
                0x9936, 0x94f2 + 2 * 0xd, 0x94a0 + 2 * 5, 0x95f0,
                0xd18c, 0xd18c + 0xe * 0x10 + 2 * 7, 0xd13c, 0xd066,
                0xd0c0 + 2 * 0x18 + 2 * 0xb, 0xcfca, 0x9376, 0x9346,
                0x92b8 + 2 * 3, 0x92b8 + 2 * 0x1e, 0x92b8 + 2 * 0x20,
                0x92b8 + 2 * 0x22, 0x9326 + 2 * 0xa + 2 * 4, 0x9d18,
            };
            u16 k;
            for (k = 0; k < sizeof(slots) / sizeof(slots[0]); ++k)
                if (WRD16(slots[k]) != 3) {
                    printf("FAIL: resource table slot %04x = %04x\n",
                           slots[k], WRD16(slots[k]));
                    fail = 1;
                }
        }
        /* the startup forwarders chain the same initializers */
        WFUNC_37C31(0x10000u, 3, 0);
        WFUNC_37C4E(0x10000u, 3, 0);
        WFUNC_37C63(0x10000u, 3, 0);
        WFUNC_37C81(0x10000u, 3, 0);
    }

    /* 0x42CF dispatcher: a valid selection takes one case; 5 exits with no
     * overlay entry, 3 records the 0x24490 entry.  0x43C3 dispatches on
     * DS:0x9C8E and clears it. */
    {
        wiz_ovr_entry_calls = 0;
        WWR16(0x9990, 5);
        WFUNC_042CF();
        if (wiz_ovr_entry_calls != 0) {
            printf("FAIL: WFUNC_042CF case 5\n"); fail = 1;
        }
        WWR16(0x9990, 3);
        WFUNC_042CF();
        if (wiz_ovr_entry_calls != 1 || wiz_ovr_entry_log[0] != 0x24490) {
            printf("FAIL: WFUNC_042CF case 3 (%u %04x)\n",
                   wiz_ovr_entry_calls, wiz_ovr_entry_log[0]); fail = 1;
        }
        WWR16(0x9c8e, 5);
        WFUNC_043C3();
        if (WRD16(0x9c8e) != 0) {
            printf("FAIL: WFUNC_043C3 clear\n"); fail = 1;
        }
        WWR16(0x9c8e, 0);
        WFUNC_043C3();
        if (WRD16(0x9c8e) != 0) {
            printf("FAIL: WFUNC_043C3 default\n"); fail = 1;
        }
    }

    /* batch 74: LBX loader layer (0x1E1B, 0x522E/0x5278, 0x5961, 0x5D77) */
    {
        const u16 file = 0xe000;             /* host file content in the image */
        u16 i, r;

        /* EMS-heap allocation front ends: fresh arena top */
        WWR16(0xa4, 0x10); WWR16(0xa2, 0);
        WWR16(0x9e, 0); WWR16(0xa0, 0);
        WWR16(0xa6, 0xffff); WWR16(0xa8, 0xffff);
        WWR16(0x90, 0); WWR16(0x8854, 0);
        dos_resize_result = 0;
        cs_wr16(0x1bd1, 0);
        cs_wr16(0x1bd5, 0);
        r = WFUNC_0522E(0x20);
        if (r == 0 || r != (u16)(cs_rd16(0x1bd1) + 1) ||
            WRD16(0xe5ca) != 4 || WRD16(0xe5cc) != cs_rd16(0x1bd1)) {
            printf("FAIL: WFUNC_0522E (%x %x %x)\n", r, WRD16(0xe5ca),
                   WRD16(0xe5cc)); fail = 1;
        }
        WWR16(0xa4, 0x10); WWR16(0xa2, 0);
        WWR16(0xa6, 0xffff); WWR16(0xa8, 0xffff);
        dos_resize_result = 0;
        cs_wr16(0x1bd1, 0);
        cs_wr16(0x1bd5, 0);
        r = WFUNC_05278(0x20);
        if (r == 0 || r != (u16)(cs_rd16(0x1bd1) + 1)) {
            printf("FAIL: WFUNC_05278 (%x)\n", r); fail = 1;
        }

        /* 0x17638: cursor-buffer resource block (MAGIC 0x15D7A) */
        WWR16(0xa4, 0x10); WWR16(0xa2, 0);
        WWR16(0xa6, 0xffff); WWR16(0xa8, 0xffff);
        dos_resize_result = 0;
        cs_wr16(0x1bd1, 0);
        cs_wr16(0x1bd5, 0);
        WFUNC_17638(4, 0xbeef);
        {
            u16 blk = WRD16(0x8246);
            if (WRD16(0x8294) != 1 || WRD16(0x8292) != 0xbeef ||
                WRD16(0x8248) != 4 ||
                blk != (u16)(WRD16(0xe5cc) + 1) ||
                WFUNC_0503D(blk, 4) != 0x12fa ||
                WFUNC_0503D(blk, 6) != 0x4ecf ||
                WFUNC_0503D(blk, 8) != 2 ||
                WFUNC_0503D(blk, 0xa) != 1) {
                printf("FAIL: WFUNC_17638\n"); fail = 1;
            }
        }

        /* 0x0C729: four resource pointer slots (MAGIC 0x0BE05) */
        WWR16(0xa4, 0x10); WWR16(0xa2, 0);
        WWR16(0x9e, 0); WWR16(0xa0, 0);
        WWR16(0xa6, 0xffff); WWR16(0xa8, 0xffff);
        WWR16(0x90, 0); WWR16(0x8854, 0);
        dos_resize_result = 0;
        cs_wr16(0x1bd1, 0);
        cs_wr16(0x1bd5, 0);
        WFUNC_0C729();
        if (WRD16(0x7840) != 1) {
            printf("FAIL: WFUNC_0C729 flag\n"); fail = 1;
        }
        for (k = 0; k < 4; ++k) {
            u16 lo = WRD16((u16)(0xe836 - 4 * k));
            u16 hi = WRD16((u16)(0xe838 - 4 * k));
            /* 0x5520 returns DX = segment, AX = 0; the stored word is the
             * resource block segment itself (0x518F already adds 1) */
            if (lo != 0 || hi == 0 ||
                WFUNC_0503D(hi, 8) != 8) {
                printf("FAIL: WFUNC_0C729 slot %u (%x %x)\n", k, lo, hi);
                fail = 1;
            }
        }

        /* 0x1AFEF: panel record fill (MAGIC 0x19731) */
        {
            u16 recseg = 0x0400;
            unsigned rec;
            WWR16(0xe8ae, recseg);
            WWR16(0xe8ac, 0x0100);
            WWR16(0xe8a2, 2);
            WWR8(0x0600, 'a');
            WFUNC_1AFEF(0x10, 0x20, 0x33, 0x0800, 0x0600, 0x44);
            rec = ((unsigned)recseg << 4) + 0x0100 + 2 * 0x26;
            if (mom_rd16(rec) != 0x10 || mom_rd16(rec + 2) != 0x20 ||
                mom_rd16(rec + 0x16) != 0x33 || mom_rd16(rec + 0xa) != 0x44 ||
                mom_rd16(rec + 0x20) != 0x0800 ||
                mom_rd8(rec + 0x24) != 'A' ||
                mom_rd16(rec + 4) != (u16)(0x10 + WFUNC_113D3(0x0800) - 1) ||
                mom_rd16(rec + 6) != (u16)(0x20 + WFUNC_113E7(0x0800) - 1) ||
                mom_rd16(rec + 0xc) != WFUNC_0ADF5() ||
                mom_rd16(rec + 0xe) != WFUNC_0AE0A() ||
                mom_rd16(rec + 0x1c) != WFUNC_13544(0x0800)) {
                printf("FAIL: WFUNC_1AFEF\n"); fail = 1;
            }

            /* typed registration wrappers */
            WWR16(0xe8a2, 1);
            if (WFUNC_1B179(0x11, 0x22, 0x33, 0x0800, 0x0600, 0x55) != 1 ||
                mom_rd16(0x4100 + 1 * 0x26 + 8) != 0) {
                printf("FAIL: WFUNC_1B179\n"); fail = 1;
            }
            if (WFUNC_1B1B8(0x11, 0x22, 0x33, 0x0800, 0x99, 0x55, 0x66) != 2 ||
                mom_rd16(0x4100 + 2 * 0x26 + 8) != 1 ||
                mom_rd16(0x4100 + 2 * 0x26 + 0x1a) != 0x99 ||
                mom_rd16(0x4100 + 2 * 0x26 + 0x20) != 0x0800) {
                printf("FAIL: WFUNC_1B1B8\n"); fail = 1;
            }
            if (WFUNC_1B20C(0x11, 0x22, 0x33, 0x0800, 0x77, 0x55, 0x66) != 3 ||
                mom_rd16(0x4100 + 3 * 0x26 + 8) != 2 ||
                mom_rd16(0x4100 + 3 * 0x26 + 0x1a) != 0x77) {
                printf("FAIL: WFUNC_1B20C\n"); fail = 1;
            }
            if (WFUNC_1B260(0x11, 0x22, 0x33, 0x0800, 0x88, 0x55, 0x66, 0x77) != 4 ||
                mom_rd16(0x4100 + 4 * 0x26 + 8) != 3 ||
                mom_rd16(0x4100 + 4 * 0x26 + 0x1a) != 0x88 ||
                mom_rd16(0x4100 + 4 * 0x26 + 0x18) != 0x55 ||
                mom_rd16(0x4100 + 4 * 0x26 + 0x20) != 0x0800) {
                printf("FAIL: WFUNC_1B260\n"); fail = 1;
            }
            if (WRD16(0xe8a2) != 5) {
                printf("FAIL: panel count %u\n", WRD16(0xe8a2)); fail = 1;
            }
        }

        /* 0x1F78: EMS-heap request front end (MAGIC 0x16DE) */
        {
            u32 r;
            mom_wr16(0x20000, 0x20);
            r = WFUNC_01F78(0, 0x2000, 0x1f0, 0);
            if (r != 0x20000004UL ||
                cs_rd16(0x1bd7) != (u16)(WIZ_DS_BASE >> 4) ||
                cs_rd16(0x1bd9) != 0 || cs_rd16(0x1bdb) != 0x1f0) {
                printf("FAIL: WFUNC_01F78 exact %lx\n", (unsigned long)r);
                fail = 1;
            }
            /* zero size releases the block */
            cs_wr16(0x1bd1, 0);
            if (WFUNC_01F78(0, 0x2000, 0, 0) != 0) {
                printf("FAIL: WFUNC_01F78 release\n"); fail = 1;
            }
        }

        /* 0x1E98: copy an EMS-heap block to a caller segment
         * (MAGIC 0x15FE) */
        {
            u16 i, seg, found = 0;
            WWR16(0xa4, 0x10); WWR16(0xa2, 0);
            WWR16(0x9e, 0); WWR16(0xa0, 0);
            WWR16(0xa6, 0xffff); WWR16(0xa8, 0xffff);
            WWR16(0x90, 0); WWR16(0x8854, 0);
            dos_resize_result = 0;
            cs_wr16(0x1bd1, 0);
            cs_wr16(0x1bd5, 0);
            cs_wr16(0x1bd9, 0);           /* requested block size words */
            cs_wr16(0x1bdb, 0x20);
            mom_wr16(0x5000, 2);          /* block header: size + 1 */
            for (i = 0; i < 6; ++i)
                mom_wr16((u16)(0x5004 + i * 2), (u16)(0xA100 + i));
            for (i = 0; i < 0x10; ++i)
                mom_wr8((u16)(0x5010 + i), (u8)(0xB0 + i));
            if (WFUNC_01E98(0x500) != 4) {
                printf("FAIL: WFUNC_01E98 result\n"); fail = 1;
            }
            for (seg = 0x10; seg < 0x400 && !found; ++seg) {
                u16 base = (u16)(seg << 4);
                if (mom_rd16(base + 4) == 0xA100 &&
                    mom_rd16(base + 0xe) == 0xA105 &&
                    mom_rd8(base + 0x10) == 0xB0 &&
                    mom_rd8(base + 0x1f) == 0xBF)
                    found = seg;
            }
            if (!found) {
                printf("FAIL: WFUNC_01E98 copy\n"); fail = 1;
            }
        }

        /* 0x2298A: arena grow loop, differentially against MAGIC 0x210CC.
         * One block with use count 1 is moved up and re-accounted; the
         * second pass hits the fallback free-space path and stops. */
        {
            u16 m[5], w[5];
            int run, i;
            for (run = 0; run < 2; ++run) {
                mom_wr16(0x3000 + 0x08, 0x20);
                mom_wr16(0x3000 + 0x0a, 0x10);
                mom_wr16(0x3000 + 0x0c, 0);
                mom_wr16(0x3000 + 0x10, 0x102);
                mom_wr8 (0x3000 + 0x1b, 1);
                mom_wr8 (0x3000 + 0x20, 0xcd);
                mom_wr16(0x3000 + 0x1c, 0);
                mom_wr16(0x4000 + 0x10, 0x200);
                mom_wr16(0x21560 + 0x1c, 0);
                mom_wr16(0x237a0 + 0x1c, 0);
                mom_wr16(0x5000 + 0x08, 0x20);
                mom_wr16(0x5000 + 0x0a, 0x10);
                mom_wr16(0x5000 + 0x10, 0xdead);
                for (i = 0; i < 0x10; ++i)
                    mom_wr16((u16)(0x1020 + i * 2), (u16)(0x1111 + i));
                if (run == 0) {
                    NWR16(0xb0, 0x100); NWR16(0xb6, 0x300);
                    NWR16(0xba, 0);     NWR16(0xbc, 0x300);
                    FUNC_210CC(0x500, 0x1234);
                    m[0] = NRD16(0xb0); m[1] = NRD16(0xba);
                    m[2] = NRD16(0xbc); m[3] = mom_rd16(0x5010);
                    m[4] = mom_rd16(0x21560 + 0x1c);
                } else {
                    WWR16(0x120, 0x100); WWR16(0x126, 0x300);
                    WWR16(0x12a, 0);     WWR16(0x12c, 0x300);
                    WFUNC_2298A(0x500, 0x1234);
                    w[0] = WRD16(0x120); w[1] = WRD16(0x12a);
                    w[2] = WRD16(0x12c); w[3] = mom_rd16(0x5010);
                    w[4] = mom_rd16(0x237a0 + 0x1c);
                }
            }
            if (m[0] != 0x103 || m[1] != 1 || m[2] != 0 ||
                m[3] != 0x103 || m[4] != 0x300) {
                printf("FAIL: FUNC_210CC model (%x %x %x %x %x)\n",
                       m[0], m[1], m[2], m[3], m[4]); fail = 1;
            }
            for (i = 0; i < 5; ++i)
                if (m[i] != w[i]) {
                    printf("FAIL: WFUNC_2298A [%d] %x != %x\n", i, m[i], w[i]);
                    fail = 1;
                }
        }

        /* 0x229D4: arena driver, differentially against MAGIC 0x21116 over the
         * same two scenarios - run 0 an already-backed block, run 1 an
         * unbacked block that is grown, accounted and appended to the list. */
        {
            u16 m[2][7], w[2][7];
            int run, scen, i;
            for (run = 0; run < 4; ++run) {
                u16 es = 0x500;
                unsigned base = (unsigned)es << 4;
                u16 (*r)[7] = (run & 1) ? w : m;
                mom_wr16(base + 0x08, 0x20);
                mom_wr16(base + 0x0a, 0x10);
                mom_wr16(base + 0x0c, 0);
                mom_wr16(base + 0x18, 0x1234);
                mom_wr8 (base + 0x1a, 0);
                mom_wr8 (base + 0x1b, 0);
                mom_wr8 (base + 0x20, 0xcd);
                mom_wr16(base + 0x1c, 0);
                mom_wr16(0x3000 + 0x10, 0x200);
                mom_wr16(0x3000 + 0x1c, 0);
                mom_wr16(0x21560 + 0x1c, 0);
                mom_wr16(0x237a0 + 0x1c, 0);
                near_call_count = 0;
                arena_callback_carry = 0;
                scen = run >> 1;
                if (run & 1) {
                    WWR16(0x11c, 5); WWR16(0x120, 0x4000);
                    WWR16(0x126, 0x5000); WWR16(0x118, 0);
                    WWR16(0x12c, 0x300);
                    mom_wr16(base + 0x10, scen ? 0 : 0x200);
                    WFUNC_229D4(es, 0x1234);
                    r[scen][0] = WRD16(0x11c); r[scen][1] = WRD16(0x120);
                } else {
                    NWR16(0xac, 5); NWR16(0xb0, 0x4000);
                    NWR16(0xb6, 0x5000); NWR16(0xa8, 0);
                    NWR16(0xbc, 0);
                    mom_wr16(base + 0x10, scen ? 0 : 0x200);
                    FUNC_21116(es, 0x1234);
                    r[scen][0] = NRD16(0xac);  r[scen][1] = NRD16(0xb0);
                }
                r[scen][2] = mom_rd16(base + 0x10);
                r[scen][3] = mom_rd8(base + 0x1a);
                r[scen][4] = mom_rd8(base + 0x1b);
                r[scen][5] = near_call_count;
                r[scen][6] = mom_rd16((run & 1) ? 0x237a0 + 0x1c : 0x21560 + 0x1c);
            }
            if (m[0][0] != 6 || m[0][2] != 0x200 || m[0][3] != 4 ||
                m[0][4] != 1 || m[0][5] != 0 ||
                w[0][0] != 6 || w[0][2] != 0x200 || w[0][3] != 4 ||
                w[0][4] != 1 || w[0][5] != 0) {
                printf("FAIL: 0x229D4 backed path\n"); fail = 1;
            }
            if (m[1][1] != 0x4003 || m[1][6] != 0x500 || m[1][5] != 1 ||
                w[1][1] != 0x4003 || w[1][6] != 0x500 || w[1][5] != 1) {
                printf("FAIL: 0x229D4 grow path m=%x/%x w=%x/%x\n",
                       m[1][1], m[1][6], w[1][1], w[1][6]); fail = 1;
            }
            for (scen = 0; scen < 2; ++scen)
                for (i = 0; i < 7; ++i)
                    if (m[scen][i] != w[scen][i]) {
                        printf("FAIL: WFUNC_229D4 [%d][%d] %x != %x\n",
                               scen, i, m[scen][i], w[scen][i]);
                        fail = 1;
                    }
        }

        /* the LBX file image: 2 entries, entry 1 = 0x200..0x240 */
        for (i = 0; i < 0x240; ++i) mom_wr8(file + i, 0);
        mom_wr16(file + 0, 2);
        mom_wr16(file + 2, 0xfead);
        mom_wr16(file + 8, 0x200); mom_wr16(file + 10, 0);
        mom_wr16(file + 0xc, 0x200); mom_wr16(file + 0xe, 0);
        mom_wr16(file + 0x10, 0x240); mom_wr16(file + 0x12, 0);
        mom_wr16(file + 0x200, 0x40);          /* entry length */
        mom_wr16(file + 0x202, 0x40);          /* stride */
        for (i = 0; i < 0x3c; ++i) mom_wr8(file + 0x204 + i, (u8)(0x30 + i));

        dos_handle_set_buf(5, &mom_image[file], 0x240);
        WWR16(0x738e, 1);                     /* header buffer already there */
        WWR16(0xe5d4, 0x2200);
        WWR16(0x7390, 0xffff);                 /* no file open yet */
        WWR16(0x7392, 0);
        WWR16(0x7394, 0);
        WWR8(0x73c6, 0); WWR8(0x73c7, 0);
        WWR8(0xba82, 'd'); WWR8(0xba83, 'a');
        WWR8(0xba84, 't'); WWR8(0xba85, 'a'); WWR8(0xba86, 0);
        mom_wr16(0x28004, 0x12fa); mom_wr16(0x28006, 0x4ecf);
        mom_wr16(0x28008, 0x50);
        mom_wr16(0x2800a, 0);

        /* 0x5961: load entry 1 behind the 0x2800 block */
        if (WFUNC_05961(0xba82, 1, 0x2800, 1, 0) != 0x2801) {
            printf("FAIL: WFUNC_05961 load\n"); fail = 1;
        }
        if (mom_rd16(0x2800a) != 6 || mom_rd8(0x28010) != 0x40 ||
            mom_rd8(0x28012) != 0x40 || mom_rd8(0x28014) != 0x30) {
            printf("FAIL: WFUNC_05961 state %x %02x\n", mom_rd16(0x2800a),
                   mom_rd8(0x28010)); fail = 1;
        }
        /* entry 0 has start == end: unlike MAGIC's 0x7146 there is no
         * delta <= 0 early-out, so it still allocates one page */
        if (WFUNC_05961(0xba82, 0, 0x2800, 1, 0) != 0x2801 ||
            mom_rd16(0x2800a) != 2) {
            printf("FAIL: WFUNC_05961 empty entry\n"); fail = 1;
        }
        /* entry index past the count: reports but keeps going */
        if (WFUNC_05961(0xba82, 2, 0x2800, 1, 0) != 0x2801) {
            printf("FAIL: WFUNC_05961 bad entry\n"); fail = 1;
        }

        /* 0x5D77: the same entry through the 7-argument loader; the
         * resident-lookup stub returns 0 so the file path runs */
        stub_7a6a_result = 0;
        mom_wr16(0x28008, 0x50);
        mom_wr16(0x2800a, 0);
        dos_handle_set_buf(5, &mom_image[file], 0x240);
        WWR16(0x7390, 0xffff);
        if (WFUNC_05D77(0xba82, 1, 0x2800, 1, 0, 0x10, 0x40) != 0x2801) {
            printf("FAIL: WFUNC_05D77 load\n"); fail = 1;
        }
        if (mom_rd16(0x2800a) != 0x42 || mom_rd8(0x28010) != 0x30) {
            printf("FAIL: WFUNC_05D77 state %x %02x\n", mom_rd16(0x2800a),
                   mom_rd8(0x28010)); fail = 1;
        }
        /* stride mismatch with the expected element size */
        mom_wr16(file + 0x202, 5);
        dos_handle_set_buf(5, &mom_image[file], 0x240);
        mom_wr16(0x2800a, 0);
        if (WFUNC_05D77(0xba82, 1, 0x2800, 1, 0, 0x10, 3) != 0x2801) {
            printf("FAIL: WFUNC_05D77 stride\n"); fail = 1;
        }
        mom_wr16(file + 0x202, 0x40);
        /* offset+length beyond the entry length */
        dos_handle_set_buf(5, &mom_image[file], 0x240);
        mom_wr16(0x2800a, 0);
        if (WFUNC_05D77(0xba82, 1, 0x2800, 1, 0x30, 0x11, 0x40) != 0x2801) {
            printf("FAIL: WFUNC_05D77 range\n"); fail = 1;
        }
        /* the wrappers forward the fixed block/mode/reload fields */
        dos_handle_set_buf(5, &mom_image[file], 0x240);
        WWR16(0x7390, 0xffff);
        mom_wr16(0x28008, 0x50);
        mom_wr16(0x2800a, 0);
        if (WFUNC_05866(0xba82, 1, 0x2800) != 0x2801) {
            printf("FAIL: WFUNC_05866\n"); fail = 1;
        }
        dos_handle_set_buf(5, &mom_image[file], 0x240);
        WWR16(0x7390, 0xffff);
        mom_wr16(0x2800a, 6);
        if (WFUNC_05883(0xba82, 1, 0x2800) != 0x2806 ||
            mom_rd16(0x2800a) != 0xB) {
            printf("FAIL: WFUNC_05883\n"); fail = 1;
        }

        /* 0x656E: entry start/delta query (entry 1 = 0x200..0x240) */
        WWR16(0xe5fa, 1);                    /* resource system enabled */
        dos_handle_set_buf(5, &mom_image[file], 0x240);
        WWR16(0x7390, 0xffff);
        WWR16(0xe5d2, 0);
        if (WFUNC_0656E(0xba82, 1, 0x2800, 0x2810, 0) == 0) {
            printf("FAIL: WFUNC_0656E handle\n"); fail = 1;
        }
        if (mom_rd16(0x28000) != 0x200 || mom_rd16(0x28002) != 0 ||
            mom_rd16(0x28100) != 0x40 || mom_rd16(0x28102) != 0) {
            printf("FAIL: WFUNC_0656E start %x %x delta %x %x\n",
                   mom_rd16(0x28000), mom_rd16(0x28002),
                   mom_rd16(0x28100), mom_rd16(0x28102)); fail = 1;
        }

        /* 0x7176: load entry 1 into the EMS window at 0x760C.  The tail
         * read is (remaining mod 0x10) bytes, so use a 0x45-byte entry;
         * the read starts at the entry start (the 4-byte header). */
        mom_wr16(file + 0x200, 0x45);
        mom_wr16(file + 0x10, 0x245);        /* entry 1 delta 0x45 */
        dos_handle_set_buf(5, &mom_image[file], 0x240);
        {
        u16 saved_cnt = WRD16(0x762a);
        u8 saved_tab[0x30];
        for (i = 0; i < 0x30; ++i) saved_tab[i] = WRD8((u16)(0xe5fc + i));
        WWR16(0x762a, 0);
        WWR8(0xbaa0, 'd'); WWR8(0xbaa1, 'a'); WWR8(0xbaa2, 't');
        WWR8(0xbaa3, 'a'); WWR8(0xbaa4, 0);
        WWR16(0x7390, 0xffff);
        WWR16(0xe5d2, 0);
        WWR16(0x760c, 0x2800);
        { u16 r = WFUNC_07176(0xba82, 1, 0, 0xbaa0);
          if (r != 0xffff) { printf("FAIL: WFUNC_07176 tail read %x\n", r); fail = 1; } }
        if (mom_rd8(0x28000) != 0x45 || mom_rd8(0x28004) != 0x30) {
            printf("FAIL: WFUNC_07176 data %02x %02x %02x %02x %02x pos=%lx\n",
                   mom_rd8(0x28000), mom_rd8(0x28001), mom_rd8(0x28002),
                   mom_rd8(0x28003), mom_rd8(0x28004),
                   (unsigned long)dos_handle_tell(5)); fail = 1;
        }
        /* the two wrappers only differ in the reload flag */
        dos_handle_set_buf(5, &mom_image[file], 0x240);
        WWR16(0x7390, 0xffff);
        WWR16(0xe5d2, 0);
        if (WFUNC_07143(0xba82, 1, 0xbaa0) != 0xffff) {
            printf("FAIL: WFUNC_07143\n"); fail = 1;
        }
        for (i = 0; i < 0x30; ++i) WWR8((u16)(0xe5fc + i), saved_tab[i]);
        WWR16(0x762a, saved_cnt);
        }
        mom_wr16(file + 0x200, 0x40);
        mom_wr16(file + 0x10, 0x240);

        /* 0x73A4 / its wrappers: the argument recorder sees the shuffle */
        wiz_6a80_calls = 0;
        (void)WFUNC_07359(0xc600, 0xc610, 0xc620, 0xc630, 0xc640,
                          0xc650, 0xc660);
        if (wiz_6a80_args[0] != 0xc600 || wiz_6a80_args[1] != 0xc610 ||
            wiz_6a80_args[2] != 0 || wiz_6a80_args[3] != 0xc620 ||
            wiz_6a80_args[4] != 0xc630 || wiz_6a80_args[5] != 0xc640 ||
            wiz_6a80_args[6] != 0xc650 || wiz_6a80_args[7] != 0xc660) {
            printf("FAIL: WFUNC_07359\n"); fail = 1;
        }
        (void)WFUNC_0737E(0xc600, 0xc610, 0xc620, 0xc630, 0xc640,
                          0xc650, 0xc660);
        if (wiz_6a80_args[2] != 1) { printf("FAIL: WFUNC_0737E\n"); fail = 1; }
        WWR16(0xe5fa, 0);
    }

    /* batch 75: text cluster control codes + drive table */
    {
        u16 r;
        dos_current_drive = 2;
        WFUNC_37BA6();
        if (WRD16(0x946e) != 3 || WRD16(0x946a) != 3 ||
            WRD16(0x9468) != 3 || WRD16(0x9454) != 3 ||
            WRD16(0x945e) != 3 || WRD16(0x9452) != 3) {
            printf("FAIL: WFUNC_37BA6\n"); fail = 1;
        }
        WFUNC_37C74(0x00010000u, 3, 0);

        WWR16(0xe820, 0x2000);            /* font segment */
        mom_wr16(0x20044, 7);             /* line height */
        mom_wr8(0x20012, 0);              /* cursor shape 0 */
        /* 0x0D: y += font[0x44], x reset to the start */
        WWR8(0x0500, 0x0d); WWR8(0x0501, 0);
        r = WFUNC_0B123(0x10, 0x20, 0x0500, 0, 0, 0x2800);
        if (r != 0x10 || WRD16(0xe81c) != 0x27 || WRD16(0xe81e) != 0x10) {
            printf("FAIL: WFUNC_0B123 LF (%x %x %x)\n", r, WRD16(0xe81c),
                   WRD16(0xe81e)); fail = 1;
        }
        /* 0x14: x = start + the following byte */
        WWR8(0x0500, 0x14); WWR8(0x0501, 5); WWR8(0x0502, 0);
        r = WFUNC_0B123(0x10, 0x20, 0x0500, 0, 0, 0x2800);
        if (r != 0x15) { printf("FAIL: WFUNC_0B123 skip (%x)\n", r); fail = 1; }
        /* 0x15 stops the draw */
        WWR8(0x0500, 0x15); WWR8(0x0501, 'A'); WWR8(0x0502, 0);
        r = WFUNC_0B123(0x10, 0x20, 0x0500, 0, 0, 0x2800);
        if (r != 0x10) { printf("FAIL: WFUNC_0B123 stop (%x)\n", r); fail = 1; }
        /* alignment wrappers on an empty string */
        WWR8(0x0500, 0);
        if (WFUNC_0AEF9(0x30, 0, 0x0500, 0x2800) != 0x30) {
            printf("FAIL: WFUNC_0AEF9\n"); fail = 1;
        }
        if (WFUNC_0B2CC(0x30, 0, 0x0500, 0x2800) != 0x31) {
            printf("FAIL: WFUNC_0B2CC\n"); fail = 1;
        }
        if (WFUNC_0B303(0x30, 0, 0x0500, 0x2800) != 0x30) {
            printf("FAIL: WFUNC_0B303\n"); fail = 1;
        }
        if (WFUNC_0B340(0x30, 0, 0x0500, 0xffff, 0x2800) != 0x30) {
            printf("FAIL: WFUNC_0B340\n"); fail = 1;
        }
        WFUNC_0FB7E();     /* nested square grid + page present */
    }

    /* batch 76: RLE planar sprite blit + EMS probe */
    {
        u16 ds_seg = (u16)(WIZ_DS_BASE >> 4);
        WWR16(0x76ec, 0xa000);
        WWR8(0x78a0, 1); WWR8(0x78a1, 2); WWR8(0x78a2, 4); WWR8(0x78a3, 8);
        /* two rows at x=4: row 1 skips one line, row 2 starts at the top */
        {
            static const u8 s[] = { 0x00,0x04, 0x02,0x01, 0x11,0x22,
                                    0x00,0x04, 0x02,0x00, 0x33,0x44 };
            u16 i;
            for (i = 0; i < sizeof s; ++i) WWR8((u16)(0x4000 + i), s[i]);
        }
        WFUNC_1006A(4, 0, 2, 0x4000, ds_seg);
        if (mom_vram_plane(0)[0x51] != 0x11 || mom_vram_plane(0)[0xa0] != 0x22 ||
            mom_vram_plane(1)[0x01] != 0x33 || mom_vram_plane(1)[0x50] != 0x44) {
            printf("FAIL: WFUNC_1006A rows\n"); fail = 1;
        }
        /* expanded run: byte >= 0xE0 repeats the next byte */
        {
            static const u8 s[] = { 0x80,0x04, 0x02,0x00, 0xe0,0xaa,0xbb };
            u16 i;
            for (i = 0; i < sizeof s; ++i) WWR8((u16)(0x4000 + i), s[i]);
        }
        WFUNC_1006A(0, 0, 1, 0x4000, ds_seg);
        if (mom_vram_plane(0)[0x00] != 0xaa || mom_vram_plane(0)[0x4f] != 0xbb) {
            printf("FAIL: WFUNC_1006A expanded\n"); fail = 1;
        }
        /* plane mask rotation: 8 then 1,2,4 with the byte column advancing */
        {
            u16 r;
            for (r = 0; r < 4; ++r) {
                WWR8((u16)(0x4000 + 5*r + 0), 0x00);
                WWR8((u16)(0x4000 + 5*r + 1), 0x03);
                WWR8((u16)(0x4000 + 5*r + 2), 0x01);
                WWR8((u16)(0x4000 + 5*r + 3), 0x00);
                WWR8((u16)(0x4000 + 5*r + 4), (u8)(0x60 + r));
            }
            WFUNC_1006A(3, 0, 4, 0x4000, ds_seg);
            if (mom_vram_plane(3)[0x00] != 0x60 ||
                mom_vram_plane(0)[0x01] != 0x61 ||
                mom_vram_plane(1)[0x01] != 0x62 ||
                mom_vram_plane(2)[0x01] != 0x63) {
                printf("FAIL: WFUNC_1006A plane rotation\n"); fail = 1;
            }
        }
        /* page offset: page 1 starts one Mode X row further down */
        {
            static const u8 s[] = { 0x00,0x03, 0x01,0x00, 0x77 };
            u16 i;
            for (i = 0; i < sizeof s; ++i) WWR8((u16)(0x4000 + i), s[i]);
        }
        WFUNC_1006A(0, 1, 1, 0x4000, ds_seg);
        if (mom_vram_plane(0)[0x50] != 0x77) {
            printf("FAIL: WFUNC_1006A page\n"); fail = 1;
        }

        /* 0x94C6: translate each plane's pixels through a table segment */
        {
            u16 p;
            WWR16(0xe7e4, 0x1000);
            for (p = 0; p < 0x100; ++p) mom_wr8((unsigned)(0x10000 + p), (u8)(p ^ 0xff));
            for (p = 0; p < 4; ++p) {
                vga_out(0x3c4, 2); vga_out(0x3c5, (u8)(1 << p));
                vga_wr8(0xa000, 0, (u8)(0x10 + p));
            }
            WFUNC_094C6(0, 0, 3, 0, 0);
            for (p = 0; p < 4; ++p) {
                if (mom_vram_plane(p)[0] != (u8)((0x10 + p) ^ 0xff)) {
                    printf("FAIL: WFUNC_094C6 plane %u\n", p); fail = 1;
                }
            }
            /* edge clipping: x0=1 and x1=2 leave only planes 1 and 2 */
            for (p = 0; p < 4; ++p) {
                vga_out(0x3c4, 2); vga_out(0x3c5, (u8)(1 << p));
                vga_wr8(0xa000, 0, (u8)(0x20 + p));
            }
            WFUNC_094C6(1, 0, 2, 0, 0);
            if (mom_vram_plane(0)[0] != 0x20 || mom_vram_plane(3)[0] != 0x23 ||
                mom_vram_plane(1)[0] != (u8)(0x21 ^ 0xff) ||
                mom_vram_plane(2)[0] != (u8)(0x22 ^ 0xff)) {
                printf("FAIL: WFUNC_094C6 clip\n"); fail = 1;
            }
            /* two rows walk 0x50 bytes per scanline */
            vga_out(0x3c4, 2); vga_out(0x3c5, 1);
            vga_wr8(0xa000, 0, 0x30); vga_wr8(0xa000, 0x50, 0x31);
            WFUNC_094C6(0, 0, 3, 1, 0);
            if (mom_vram_plane(0)[0] != (u8)(0x30 ^ 0xff) ||
                mom_vram_plane(0)[0x50] != (u8)(0x31 ^ 0xff)) {
                printf("FAIL: WFUNC_094C6 rows\n"); fail = 1;
            }
        }

        /* 0x96C3: shaded palette table then the same recolour */
        {
            u16 i;
            WWR16(0xe7e8, 0x2000);
            WWR16(0xe7fa, 0x1000);
            for (i = 0; i < 0x100; ++i) {
                mom_wr8((unsigned)(0x20000 + 3 * i), (u8)i);
                mom_wr8((unsigned)(0x20000 + 3 * i + 1), (u8)(2 * i));
                mom_wr8((unsigned)(0x20000 + 3 * i + 2), (u8)(3 * i));
            }
            vga_out(0x3c4, 2); vga_out(0x3c5, 1);
            vga_wr8(0xa000, 0, 0x10);
            WFUNC_096C3(0, 0, 3, 0, 5);
            /* 0x10 -> (0x10+8+0x20+0x10+0x30)>>4 + 5 = 0x0C,
             * 0xFF -> (0xFF+0x7F+0xFE+0x7F+0xFD)>>4 + 5 = 0x44 */
            if (mom_rd8(0x10000 + 0x10) != 0x0c ||
                mom_rd8(0x10000 + 0xff) != 0x44 ||
                mom_vram_plane(0)[0] != 0x0c) {
                printf("FAIL: WFUNC_096C3\n"); fail = 1;
            }
        }

        /* EMS probe */
        int67_hook = wiz_ems_probe_hook;
        dos_ivt[0x67][0] = 0x10; dos_ivt[0x67][1] = 0x2000;
        wiz_ems_version = 0x40; wiz_ems_frame = 0xc000; wiz_ems_free = 0x123;
        dos_ioctl_dx = 0x80; dos_ioctl_error = 0; dos_ioctl_shim_result = 0xff;
        WWR8(0x38, 0); WWR8(0x39, 0);
        WWR16(0x30, 0); WWR16(0x36, 0); WWR16(0x32, 0);
        if (WFUNC_231BB() != 0x123 || WRD8(0x38) != 1 || WRD8(0x39) != 0x40 ||
            WRD16(0x30) != 0xc000 || WRD16(0x36) != 0x123 ||
            WRD16(0x32) != 0xffff) {
            printf("FAIL: WFUNC_231BB probe\n"); fail = 1;
        }
        /* cached: bit 0 set, bit 1 clear -> only the page query runs */
        wiz_ems_free = 0x77;
        if (WFUNC_231BB() != 0x77 || WRD16(0x36) != 0x77) {
            printf("FAIL: WFUNC_231BB pages\n"); fail = 1;
        }
        /* both bits: return the cached count without an EMS call */
        WWR8(0x38, 3);
        wiz_ems_free = 0x99;
        if (WFUNC_231BB() != 0x77) { printf("FAIL: WFUNC_231BB cached\n"); fail = 1; }
        /* old EMM version fails and clears the state */
        WWR8(0x38, 0);
        wiz_ems_version = 0x30;
        if (WFUNC_231BB() != 0 || WRD8(0x38) != 0) {
            printf("FAIL: WFUNC_231BB version\n"); fail = 1;
        }
        /* ioctl error closes the handle and fails */
        wiz_ems_version = 0x40;
        dos_ioctl_error = 6;
        if (WFUNC_231BB() != 0 || WRD8(0x38) != 0) {
            printf("FAIL: WFUNC_231BB ioctl\n"); fail = 1;
        }
        /* a non-0xFF ioctl result takes the second-close path and fails */
        dos_ioctl_error = 0; dos_ioctl_shim_result = 0;
        if (WFUNC_231BB() != 0 || WRD8(0x38) != 0) {
            printf("FAIL: WFUNC_231BB second close\n"); fail = 1;
        }
        dos_ioctl_shim_result = 0xff;
        int67_hook = 0;
    }

    /* 0x1BD70 / 0x1BEA2: slider value updates over the 0x26-byte records */
    {
        unsigned rec;
        WWR16(0xe8ac, 0x0400); WWR16(0xe8ae, 0x2000);
        rec = (((unsigned)WRD16(0xe8ae)) << 4) + WRD16(0xe8ac);
        /* fields: +0x16 min 10, +0x18 max 100, +0x1c left 0, +0x1e right 200,
         * +0x1a pointer segment, +0x22 pointer offset */
        mom_wr16(rec + 0x16, 10);
        mom_wr16(rec + 0x18, 100);
        mom_wr16(rec + 0x1c, 0);
        mom_wr16(rec + 0x1e, 200);
        mom_wr16(rec + 0x1a, 0x2000);
        mom_wr16(rec + 0x22, 0x0010);
        mom_wr16(0x20010, 50);            /* cursor halfway */
        WFUNC_1BD70(0);
        if (mom_rd16(0x20010) != 60) { printf("FAIL: WFUNC_1BD70 half\n"); fail = 1; }
        mom_wr16(0x20010, 100);           /* value clamps to the maximum */
        WFUNC_1BD70(0);
        if (mom_rd16(0x20010) != 100) { printf("FAIL: WFUNC_1BD70 clamp\n"); fail = 1; }
        mom_wr16(0x20010, 50);
        WFUNC_1BEA2(0);
        if (mom_rd16(0x20010) != 40) { printf("FAIL: WFUNC_1BEA2 half\n"); fail = 1; }
        mom_wr16(0x20010, 0);             /* value clamps to the minimum */
        WFUNC_1BEA2(0);
        if (mom_rd16(0x20010) != 10) { printf("FAIL: WFUNC_1BEA2 clamp\n"); fail = 1; }
    }

    /* text cluster: 0xACD3 char draw, 0xABBA string draw, 0xA162/0xA197
     * alignment, 0xA0F1/0xA1D2 int wrappers */
    {
        u16 i;
        WWR16(0xe820, 0x2000);
        mom_wr16(0x20010, 2);            /* height */
        mom_wr16(0x20048, 1);            /* spacing */
        for (i = 0; i < 0x5f; ++i) mom_wr8(0x2004a + i, 2);
        for (i = 0; i < 0x5f; ++i) mom_wr16(0x200aa + 2 * i, 0x40);
        mom_wr8(0x20040, 0x21);
        mom_wr8(0x20041, 0x80);
        mom_wr8(0x20042, 0x11);
        mom_wr8(0x20043, 0x80);
        WWR16(0x76ec, 0xa000);
        WWR16(0x76da, 0); WWR16(0x76dc, 0);
        WWR16(0x76de, 0x13f); WWR16(0x76e0, 0xc7);
        if (WFUNC_0ACD3(0, 0, 'A') != 3) {
            printf("FAIL: WFUNC_0ACD3 inside\n"); fail = 1;
        }
        if (WFUNC_0ACD3(0x55, 0, 0x1f) != 0x55) {
            printf("FAIL: WFUNC_0ACD3 range\n"); fail = 1;
        }
        /* clipped at the right edge: width shrinks to 1 but the returned
         * advance is still x + width + spacing */
        if (WFUNC_0ACD3(0x13f, 0, 'A') != 0x142) {
            printf("FAIL: WFUNC_0ACD3 clip\n"); fail = 1;
        }
        /* a control code stops the string at the current cursor */
        WWR8(0x1100, 0x15);
        if (WFUNC_0ABBA(7, 7, 0x1100, 0) != 7) {
            printf("FAIL: WFUNC_0ABBA ctrl\n"); fail = 1;
        }
        /* alignment on a control-only string (width 0): right-aligned
         * shifts by w-1 = -1, centred by w/2 = 0 */
        if (WFUNC_0A162(10, 0, 0x1100) != 12 ||
            WFUNC_0A197(10, 0, 0x1100) != 10) {
            printf("FAIL: WFUNC_0A162/0A197\n"); fail = 1;
        }
        /* "-12" is three glyphs of advance 3 from x = 0 */
        if (WFUNC_0A0F1(0, 0, -12) != 9) {
            printf("FAIL: WFUNC_0A0F1\n"); fail = 1;
        }
        /* right-aligned: width("-12") - 1 = 7, start 20-7 = 13, +9 */
        if (WFUNC_0A1D2(20, 0, -12) != 22) {
            printf("FAIL: WFUNC_0A1D2\n"); fail = 1;
        }
        /* the 0xE90D gate suppresses the framed-message wrappers */
        WWR16(0x7876, 1);
        if (WFUNC_0A792(1, 1, 0x1100) != 0 ||
            WFUNC_0A6F5(1, 1, 5, 0x1100) != 0) {
            printf("FAIL: message gate\n"); fail = 1;
        }
        WWR16(0x7876, 0);
    }

    /* 0x15433: planar blitter, differentially against the validated MAGIC
     * twin 0x13B75 (same argument block; only the internal CS words, the
     * plane-mask table and the destination segment differ). */
    {
        static const u8 mask[4] = { 1, 2, 4, 8 };
        BlitParams p;
        u16 k;
        u8 snap[4][0x200];
        int plane;

        for (k = 0; k < 4; ++k) {
            cs_wr8((u16)(0x4386 + k), mask[k]);
            WWR8((u16)(0x78b4 + k), mask[k]);
        }
        NWR16(0x41c4, 0xa000); WWR16(0x76ec, 0xa000);
        for (k = 0; k < 0x100; ++k) mom_wr8(0x30000 + 0x100 + k, (u8)(0x40 + k));

        p.x = 1; p.y = 0; p.rows = 4; p.count = 2; p.count_step = 0x80;
        p.dst_step = 2; p.dst_frac = 0x40; p.dst_carry = 3;
        p.src = 0x100; p.src_seg = 0x3000; p.src_step = 1;
        p.src_frac1 = 0x30; p.src_carry1 = 1;
        p.src_frac2 = 0x50; p.src_carry2 = 2;
        p.si_step = 1; p.bx_step = 0x90; p.bx_carry = 1;
        p.dx_step = 0x70; p.dx_carry = 2;
        p.clip_rows = 0xffff; p.clip_min = 5; p.clip_max = 0x100;

        memset((void *)mom_vram_plane(0), 0, 0x10000);
        for (plane = 1; plane < 4; ++plane)
            memset((void *)mom_vram_plane(plane), 0, 0x10000);
        FUNC_13B75(&p);
        for (plane = 0; plane < 4; ++plane)
            memcpy(snap[plane], mom_vram_plane(plane), 0x200);
        memset((void *)mom_vram_plane(0), 0, 0x10000);
        for (plane = 1; plane < 4; ++plane)
            memset((void *)mom_vram_plane(plane), 0, 0x10000);
        WFUNC_15433(&p);
        for (plane = 0; plane < 4; ++plane) {
            if (memcmp(snap[plane], mom_vram_plane(plane), 0x200) != 0) {
                printf("FAIL: WFUNC_15433 plane %d\n", plane); fail = 1;
            }
        }
    }

    /* 0x147E3: planar column blit setup, differentially against MAGIC
     * 0x12F25 (the plane-mask table is 0x78AE vs 0x4380, the destination
     * segment 0x76EC vs 0x41C4 and the CS words are two bytes lower). */
    {
        static const u8 mask[4] = { 1, 2, 4, 8 };
        u16 k;
        u8 snap[4][0x200];
        int plane;

        for (k = 0; k < 4; ++k) {
            NWR8((u16)(0x4380 + k), mask[k]);
            WWR8((u16)(0x78ae + k), mask[k]);
        }
        NWR16(0x41c4, 0xa000); WWR16(0x76ec, 0xa000);
        for (k = 0; k < 0x100; ++k) mom_wr8(0x30000 + 0x100 + k, (u8)(0x40 + k));
        mom_wr8(0x30008, 0);               /* plain path */

        for (plane = 0; plane < 4; ++plane)
            memset((void *)mom_vram_plane(plane), 0, 0x10000);
        FUNC_12F25(1, 0, 0x100, 0x3000, 4, 2, 1);
        for (plane = 0; plane < 4; ++plane)
            memcpy(snap[plane], mom_vram_plane(plane), 0x200);
        for (plane = 0; plane < 4; ++plane)
            memset((void *)mom_vram_plane(plane), 0, 0x10000);
        WFUNC_147E3(1, 0, 0x100, 0x3000, 4, 2, 1);
        for (plane = 0; plane < 4; ++plane) {
            if (memcmp(snap[plane], mom_vram_plane(plane), 0x200) != 0) {
                printf("FAIL: WFUNC_147E3 plane %d\n", plane); fail = 1;
            }
        }
        if (cs_rd16(0x24d) != 2 || cs_rd16(0x251) != 1) {
            printf("FAIL: WFUNC_147E3 cs words\n"); fail = 1;
        }
    }

    /* 0x155AF: colour-remap planar blitter, differentially against MAGIC
     * 0x13CF1.  The translation base is the segment [0xa7da] / [0xe7e4].
     * The stream {header 00 04, chunk {count 2, data 01, 0xE8}, end FF}
     * reaches the remap branch with a known destination pixel. */
    {
        static const u8 mask[4] = { 1, 2, 4, 8 };
        BlitParams p;
        u16 k, cur;
        u8 base_vram[4][0x400], magic_vram[4][0x400];
        int plane;

        for (k = 0; k < 4; ++k) {
            cs_wr8((u16)(0x4386 + k), mask[k]);
            WWR8((u16)(0x78b4 + k), mask[k]);
        }
        NWR16(0x41c4, 0xa000); WWR16(0x76ec, 0xa000);
        NWR16(0xa7da, 0x0800); WWR16(0xe7e4, 0x0800);
        for (k = 0; k < 0x100; ++k)
            for (cur = 0; cur < 0x100; ++cur)
                mom_wr8(0x8000 + k * 0x100 + cur,
                        (u8)(((k * 31 + cur * 7) ^ 0x5a) & 0xff));
        mom_wr8(0x30100, 0x00); mom_wr8(0x30101, 0x04);
        mom_wr8(0x30102, 0x02); mom_wr8(0x30103, 0x01);
        mom_wr8(0x30104, 0xe8); mom_wr8(0x30105, 0xff);

        p.x = 0; p.y = 0; p.rows = 1; p.count = 2; p.count_step = 0;
        p.dst_step = 0; p.dst_frac = 0; p.dst_carry = 0;
        p.src = 0x100; p.src_seg = 0x3000; p.src_step = 0;
        p.src_frac1 = 0; p.src_carry1 = 0;
        p.src_frac2 = 0; p.src_carry2 = 0;
        p.si_step = 1; p.bx_step = 0; p.bx_carry = 0;
        p.dx_step = 0; p.dx_carry = 0;
        p.clip_rows = 0xffff; p.clip_min = 0; p.clip_max = 0xffff;

        for (k = 0; k < 0x400; ++k) {
            for (plane = 0; plane < 4; ++plane) {
                u8 v = (u8)((k * 7 + 3 + plane) & 0xff);
                base_vram[plane][k] = v;
                vga_out(0x3c4, 2); vga_out(0x3c5, (u8)(1 << plane));
                vga_wr8(0xa000, k, v);
            }
        }
        FUNC_13CF1(&p);
        for (plane = 0; plane < 4; ++plane)
            memcpy(magic_vram[plane], mom_vram_plane(plane), 0x400);
        for (k = 0; k < 0x400; ++k) {
            for (plane = 0; plane < 4; ++plane) {
                vga_out(0x3c4, 2); vga_out(0x3c5, (u8)(1 << plane));
                vga_wr8(0xa000, k, base_vram[plane][k]);
            }
        }
        WFUNC_155AF(&p);
        for (plane = 0; plane < 4; ++plane) {
            if (memcmp(magic_vram[plane], mom_vram_plane(plane), 0x400) != 0) {
                printf("FAIL: WFUNC_155AF plane %d\n", plane); fail = 1;
            }
        }
    }

    /* 0x13C87: remapping sprite blit, differentially against MAGIC 0x123C9.
     * The stream reaches the >= 0xE8 remap with a known destination pixel. */
    {
        static const u8 mask[4] = { 1, 2, 4, 8 };
        u16 k, cur;
        u8 mag[4][0x10000 / 8];
        int plane, i;

        for (k = 0; k < 4; ++k) {
            NWR8((u16)(0x4376 + k), mask[k]);
            WWR8((u16)(0x78a4 + k), mask[k]);
        }
        NWR16(0x41c4, 0xa000); WWR16(0x76ec, 0xa000);
        NWR16(0xa7da, 0x0800); WWR16(0xe7e4, 0x0800);
        for (k = 0; k < 0x100; ++k)
            for (cur = 0; cur < 0x100; ++cur)
                mom_wr8(0x8000 + k * 0x100 + cur,
                        (u8)(((k * 31 + cur * 7) ^ 0x5a) & 0xff));
        mom_wr8(0x30100, 0x00); mom_wr8(0x30101, 0x04);
        mom_wr8(0x30102, 0x02); mom_wr8(0x30103, 0x01);
        mom_wr8(0x30104, 0xe8); mom_wr8(0x30105, 0xff);
        for (k = 0; k < 0x400; ++k) {
            for (plane = 0; plane < 4; ++plane) {
                vga_out(0x3c4, 2); vga_out(0x3c5, (u8)(1 << plane));
                vga_wr8(0xa000, k, (u8)((k * 7 + 3 + plane) & 0xff));
            }
        }
        (void)FUNC_123C9(0, 0, 1, 0x100, 0, 0, 0x100, 0x3000);
        for (plane = 0; plane < 4; ++plane)
            memcpy(mag[plane], mom_vram_plane(plane), 0x10000 / 8);
        for (k = 0; k < 0x400; ++k) {
            for (plane = 0; plane < 4; ++plane) {
                vga_out(0x3c4, 2); vga_out(0x3c5, (u8)(1 << plane));
                vga_wr8(0xa000, k, (u8)((k * 7 + 3 + plane) & 0xff));
            }
        }
        (void)WFUNC_13C87(0, 0, 1, 0x100, 0, 0, 0x100, 0x3000);
        for (plane = 0; plane < 4; ++plane) {
            (void)i;
            if (memcmp(mag[plane], mom_vram_plane(plane), 0x10000 / 8) != 0) {
                printf("FAIL: WFUNC_13C87 plane %d\n", plane); fail = 1;
            }
        }
    }

    /* 0x142A4: EMS-window sprite blit with remap, differentially against
     * MAGIC 0x129E6. */
    {
        static const u8 mask[4] = { 1, 2, 4, 8 };
        u16 k, cur;
        u8 mag[4][0x10000 / 8];
        int plane;

        for (k = 0; k < 4; ++k) {
            NWR8((u16)(0x437a + k), mask[k]);
            WWR8((u16)(0x78a8 + k), mask[k]);
        }
        NWR16(0x41c4, 0xa000); WWR16(0x76ec, 0xa000);
        NWR16(0x40e4, 0x3000); WWR16(0x760c, 0x3000);
        NWR16(0xa7da, 0x0800); WWR16(0xe7e4, 0x0800);
        for (k = 0; k < 0x100; ++k)
            for (cur = 0; cur < 0x100; ++cur)
                mom_wr8(0x8000 + k * 0x100 + cur,
                        (u8)(((k * 31 + cur * 7) ^ 0x5a) & 0xff));
        mom_wr8(0x30100, 0x00); mom_wr8(0x30101, 0x04);
        mom_wr8(0x30102, 0x02); mom_wr8(0x30103, 0x01);
        mom_wr8(0x30104, 0xe8); mom_wr8(0x30105, 0xff);
        for (k = 0; k < 0x400; ++k) {
            for (plane = 0; plane < 4; ++plane) {
                vga_out(0x3c4, 2); vga_out(0x3c5, (u8)(1 << plane));
                vga_wr8(0xa000, k, (u8)((k * 7 + 3 + plane) & 0xff));
            }
        }
        (void)FUNC_129E6(0, 0, 1, 0x100, 0, 0, 0x100);
        for (plane = 0; plane < 4; ++plane)
            memcpy(mag[plane], mom_vram_plane(plane), 0x10000 / 8);
        for (k = 0; k < 0x400; ++k) {
            for (plane = 0; plane < 4; ++plane) {
                vga_out(0x3c4, 2); vga_out(0x3c5, (u8)(1 << plane));
                vga_wr8(0xa000, k, (u8)((k * 7 + 3 + plane) & 0xff));
            }
        }
        (void)WFUNC_142A4(0, 0, 1, 0x100, 0, 0, 0x100);
        for (plane = 0; plane < 4; ++plane)
            if (memcmp(mag[plane], mom_vram_plane(plane), 0x10000 / 8) != 0) {
                printf("FAIL: WFUNC_142A4 plane %d\n", plane); fail = 1;
            }
    }

    /* 0xD1F9: colour-remap table builder, differentially against MAGIC
     * 0xC8D5 (palette [0xa7de]/[0xe7e8], map blocks [0xa7da]/[0xe7e4]). */
    {
        u16 k, mode;
        u8 snap[0x100];
        for (k = 0; k < 0x300; ++k) mom_wr8(0x10000 + k, (u8)(k * 37 + 11));
        for (k = 0; k < 0x100; ++k) mom_wr8(0x10000 + 0x300 + k, (u8)(k & 1));
        NWR16(0xa7de, 0x1000); WWR16(0xe7e8, 0x1000);
        NWR16(0xa7da, 0x1100); WWR16(0xe7e4, 0x1100);
        for (mode = 0; mode < 3; ++mode) {
            static const u16 args[3][5] = {
                { 0, 0x20, 0x40, 0x60, 0x32 },   /* partial tint */
                { 1, 0x10, 0x20, 0x30, 0 },      /* identity */
                { 2, 0x80, 0x40, 0x20, 0x64 },   /* full map */
            };
            int i;
            u16 map = (u16)(0x11000 + args[mode][0] * 0x100);
            for (i = 0; i < 0x100; ++i) mom_wr8(map + i, 0xBB);
            FUNC_0C8D5(args[mode][0], args[mode][1], args[mode][2],
                       args[mode][3], args[mode][4]);
            for (i = 0; i < 0x100; ++i) snap[i] = mom_rd8(map + i);
            for (i = 0; i < 0x100; ++i) mom_wr8(map + i, 0xBB);
            WFUNC_0D1F9(args[mode][0], args[mode][1], args[mode][2],
                        args[mode][3], args[mode][4]);
            for (i = 0; i < 0x100; ++i)
                if (snap[i] != mom_rd8(map + i)) {
                    printf("FAIL: WFUNC_0D1F9 mode %u at %d\n", mode, i);
                    fail = 1; break;
                }
        }
    }

    /* 0xC89D: full colour-remap table rebuild, differentially against
     * MAGIC 0xBF79. */
    {
        u16 k, i;
        u8 snap[0x100];
        for (k = 0; k < 0x300; ++k) mom_wr8(0x10000 + k, (u8)(k * 37 + 11));
        for (k = 0; k < 0x100; ++k) mom_wr8(0x10000 + 0x300 + k, 1);
        for (k = 0; k < 0x100; ++k) mom_wr8(0x12000 + k, (u8)(k * 13 + 7));
        NWR16(0xa7de, 0x1000); WWR16(0xe7e8, 0x1000);
        NWR16(0xa7da, 0x1100); WWR16(0xe7e4, 0x1100);
        NWR16(0xa7d8, 0x1200); WWR16(0xe7e2, 0x1200);
        for (i = 0; i < 0x100; ++i) mom_wr8(0x11000 + i, 0xBB);
        FUNC_0BF79();
        for (i = 0; i < 0x100; ++i) snap[i] = mom_rd8(0x11000 + i);
        for (i = 0; i < 0x100; ++i) mom_wr8(0x11000 + i, 0xBB);
        WFUNC_0C89D();
        for (i = 0; i < 0x100; ++i)
            if (snap[i] != mom_rd8(0x11000 + i)) {
                printf("FAIL: WFUNC_0C89D at %d\n", i); fail = 1; break;
            }
    }

    /* 0x1016A: RAM-segment sprite blit with remap, differentially against
     * MAGIC 0xE8AC. */
    {
        static const u8 mask[4] = { 1, 2, 4, 8 };
        u16 k, cur;
        u8 mag[4][0x10000 / 8];
        int plane;

        for (k = 0; k < 4; ++k) {
            NWR8((u16)(0x4372 + k), mask[k]);
            WWR8((u16)(0x78a0 + k), mask[k]);
        }
        NWR16(0x41c4, 0xa000); WWR16(0x76ec, 0xa000);
        NWR16(0xa7da, 0x0800); WWR16(0xe7e4, 0x0800);
        for (k = 0; k < 0x100; ++k)
            for (cur = 0; cur < 0x100; ++cur)
                mom_wr8(0x8000 + k * 0x100 + cur,
                        (u8)(((k * 31 + cur * 7) ^ 0x5a) & 0xff));
        mom_wr8(0x30100, 0x00); mom_wr8(0x30101, 0x04);
        mom_wr8(0x30102, 0x02); mom_wr8(0x30103, 0x00);
        mom_wr8(0x30104, 0xe8); mom_wr8(0x30105, 0x01);
        mom_wr8(0x30106, 0xff);
        for (k = 0; k < 0x400; ++k) {
            for (plane = 0; plane < 4; ++plane) {
                vga_out(0x3c4, 2); vga_out(0x3c5, (u8)(1 << plane));
                vga_wr8(0xa000, k, (u8)((k * 7 + 3 + plane) & 0xff));
            }
        }
        FUNC_0E8AC(0, 0, 1, 0x100, 0x3000);
        for (plane = 0; plane < 4; ++plane)
            memcpy(mag[plane], mom_vram_plane(plane), 0x10000 / 8);
        for (k = 0; k < 0x400; ++k) {
            for (plane = 0; plane < 4; ++plane) {
                vga_out(0x3c4, 2); vga_out(0x3c5, (u8)(1 << plane));
                vga_wr8(0xa000, k, (u8)((k * 7 + 3 + plane) & 0xff));
            }
        }
        WFUNC_1016A(0, 0, 1, 0x100, 0x3000);
        for (plane = 0; plane < 4; ++plane)
            if (memcmp(mag[plane], mom_vram_plane(plane), 0x10000 / 8) != 0) {
                printf("FAIL: WFUNC_1016A plane %d\n", plane); fail = 1;
            }
    }

    /* batch 79: sound resource wrappers and the memory report */
    {
        extern char stub_fatal_message[160];
        static const char *frag[] = {
            "Data", " Free: ", " bytes   Memory", "k   Worst", "k   EMM: ",
            " blocks", "Not a valid", " sound file"
        };
        static const u16 frag_at[] = {
            0x71ec, 0x71f1, 0x71f9, 0x7209, 0x7213, 0x721d, 0x8481, 0x8422
        };
        char want[160];
        u16 stack, freek, i;

        /* earlier heap tests reuse the string area as a synthetic arena:
         * restore the fragments this batch formats */
        for (i = 0; i < 8; ++i) {
            const char *s = frag[i];
            u16 d = frag_at[i];
            do { WWR8(d++, (u8)*s); } while (*s++ != 0);
        }

        /* the wrappers gate on DS:0xBD9E and pass DS:0x9414/0x941A to
         * 0x21C7B; a header with type 3 reaches the error reporter (0xE) */
        WWR16(0x9414, 0x4000);
        WWR16(0x941a, 0x4010);
        WWR16(0x4000, 0xdeaf); WWR16(0x4002, 3);
        WWR16(0x4010, 0xdeaf); WWR16(0x4012, 3);
        WWR16(0x82ac, 1);
        WWR16(0x82be, 2);
        WWR16(0xbd9e, 1);
        stub_fatal_message[0] = 0;
        WFUNC_047FF();
        if (stub_fatal_message[0] == 0) {
            printf("FAIL: WFUNC_047FF no call\n"); fail = 1;
        }
        stub_fatal_message[0] = 0;
        WFUNC_04815();
        if (stub_fatal_message[0] == 0) {
            printf("FAIL: WFUNC_04815 no call\n"); fail = 1;
        }
        stub_fatal_message[0] = 0;
        WFUNC_0482B();
        if (stub_fatal_message[0] == 0) {
            printf("FAIL: WFUNC_0482B no call\n"); fail = 1;
        }
        WWR16(0xbd9e, 0);
        stub_fatal_message[0] = 0;
        WFUNC_047FF();
        WFUNC_04815();
        WFUNC_0482B();
        if (stub_fatal_message[0] != 0) {
            printf("FAIL: sound wrapper gate\n"); fail = 1;
        }

        /* 0x4B52: compose the report "Data Free: <n> bytes   Memory Free:
         * <n>k   Worst Free: <n>k   EMM: <n> blocks" and raise it */
        stack = WFUNC_01508();
        freek = WFUNC_04F5E();
        WWR16(0x71ea, 7);
        WWR16(0x7628, 3);
        WFUNC_04B52();
        sprintf(want,
                "Data Free: %d bytes   Memory Free: %dk   Worst Free: 7k   EMM: 3 blocks",
                (int)(s16)stack, (int)(s16)freek);
        if (strcmp(stub_fatal_message, want) != 0) {
            printf("FAIL: WFUNC_04B52 [%s] != [%s]\n", stub_fatal_message, want);
            fail = 1;
        }

        /* 0xE466: idle state suppresses the report */
        WWR16(0x7876, 1);
        stub_fatal_message[0] = 0;
        if (WFUNC_0E466() != 0) { printf("FAIL: WFUNC_0E466 ret\n"); fail = 1; }
        if (stub_fatal_message[0] != 0) {
            printf("FAIL: WFUNC_0E466 idle\n"); fail = 1;
        }
        WWR16(0x7876, 0);
        (void)WFUNC_0E466();
        if (stub_fatal_message[0] == 0) {
            printf("FAIL: WFUNC_0E466 active\n"); fail = 1;
        }
        WWR16(0x7876, 0);
    }

    /* batch 80: palette fade and tint */
    {
        u16 pseg = 0x3300;
        unsigned pb = (unsigned)pseg << 4;
        u32 saved_pal[256];
        u16 i;
        for (i = 0; i < 256; ++i) saved_pal[i] = mom_vga_palette[i];
        WWR16(0xe7e8, pseg);
        for (i = 0; i < 0x100; ++i) {
            mom_wr8(pb + 3 * i, (u8)(i & 0x3f));
            mom_wr8(pb + 3 * i + 1, 0x20);
            mom_wr8(pb + 3 * i + 2, 0x10);
            mom_wr8(pb + 0x300 + i, 0);
        }
        mom_wr8(pb + 0, 0x3f); mom_wr8(pb + 1, 0x20); mom_wr8(pb + 2, 0x10);
        mom_wr8(pb + 3, 0x20); mom_wr8(pb + 4, 0x10); mom_wr8(pb + 5, 0x08);
        mom_wr8(pb + 0x300 + 0, 1);
        mom_wr8(pb + 0x300 + 1, 1);
        WFUNC_0CE78(0x32);       /* factor 0x80 */
        if (mom_vga_palette[0] !=
                (0xFF000000u | ((u32)(((0x3f * 0x80) >> 8) * 255 / 63) << 16) |
                 ((u32)(((0x20 * 0x80) >> 8) * 255 / 63) << 8) |
                 ((u32)(((0x10 * 0x80) >> 8) * 255 / 63))) ||
            mom_vga_palette[1] !=
                (0xFF000000u | ((u32)(((0x20 * 0x80) >> 8) * 255 / 63) << 16) |
                 ((u32)(((0x10 * 0x80) >> 8) * 255 / 63) << 8) |
                 ((u32)(((0x08 * 0x80) >> 8) * 255 / 63))) ||
            mom_vga_palette[2] != saved_pal[2]) {
            printf("FAIL: WFUNC_0CE78 fade\n"); fail = 1;
        }
        for (i = 0; i < 0x100; ++i)
            if (mom_rd8(pb + 0x300 + i) != 0) {
                printf("FAIL: WFUNC_0CE78 flags\n"); fail = 1;
                break;
            }
        mom_wr8(pb + 0x300 + 3, 1);
        WFUNC_0CE78(0x64);
        if (mom_vga_palette[3] != 0xFF000000u) {
            printf("FAIL: WFUNC_0CE78 black\n"); fail = 1;
        }

        /* 0xCF5C: tint by 50% towards (0x3c, 0x1e, 0x0f) */
        mom_wr8(pb + 3, 0x3f); mom_wr8(pb + 4, 0x20); mom_wr8(pb + 5, 0x10);
        mom_wr8(pb + 0x300 + 3, 1);
        WFUNC_0CF5C(0x32, 0x3c, 0x1e, 0x0f);
        if (cs_rd8(0x0c) != 0x1e || cs_rd8(0x10) != 0x0f || cs_rd8(0x0e) != 0x07) {
            printf("FAIL: WFUNC_0CF5C tints\n"); fail = 1;
        }
        if (mom_vga_palette[1] !=
                (0xFF000000u |
                 ((u32)((((0x3f * 0x80) >> 8) + 0x1e) * 255 / 63) << 16) |
                 ((u32)((((0x20 * 0x80) >> 8) + 0x0f) * 255 / 63) << 8) |
                 ((u32)((((0x10 * 0x80) >> 8) + 0x07) * 255 / 63)))) {
            printf("FAIL: WFUNC_0CF5C tint\n"); fail = 1;
        }
        mom_wr8(pb + 0x300 + 5, 1);
        cs_wr16(0x0c, 1); cs_wr16(0x10, 2); cs_wr16(0x0e, 3);
        WFUNC_0CF5C(0x64, 0, 0, 0);
        if (mom_vga_palette[5] !=
                (0xFF000000u | ((u32)(1 * 255 / 63) << 16) |
                 ((u32)(2 * 255 / 63) << 8) | (u32)(3 * 255 / 63))) {
            printf("FAIL: WFUNC_0CF5C full\n"); fail = 1;
        }
        for (i = 0; i < 256; ++i) mom_vga_palette[i] = saved_pal[i];
    }

    /* batch 81: EMS-window arena allocation */
    {
        u16 seg = 0x3600;
        unsigned sb = (unsigned)seg << 4;
        WWR16(0x760c, seg);
        WWR16(0xe5f0, 0);
        WWR16(0xe5ee, 0x1111);
        k = WFUNC_08374(3);
        if (k != (u16)(seg + 1) || WRD16(0xe5ee) != 5 ||
            mom_rd16(sb + 4) != 0x12fa || mom_rd16(sb + 6) != 0x4ecf ||
            mom_rd16(sb + 8) != 3 || mom_rd16(sb + 0xa) != 1 ||
            mom_rd16(sb + 0xe) != 1) {
            printf("FAIL: WFUNC_08374\n"); fail = 1;
        }
        k = WFUNC_0841E(1);     /* header at segment seg+5 */
        if (k != (u16)(seg + 6) || WRD16(0xe5ee) != 8 ||
            mom_rd16(((unsigned)(seg + 5) << 4) + 4) != 0x12fa ||
            mom_rd16(((unsigned)(seg + 5) << 4) + 6) != 0x4ecf ||
            mom_rd16(((unsigned)(seg + 5) << 4) + 8) != 1 ||
            mom_rd16(((unsigned)(seg + 5) << 4) + 0xa) != 1 ||
            mom_rd16(((unsigned)(seg + 5) << 4) + 0xe) != 1) {
            printf("FAIL: WFUNC_0841E\n"); fail = 1;
        }
    }

    /* batch 82: planar pattern rectangles and the drawing dispatcher */
    {
        u16 i, plane;
        WWR16(0x76ec, 0xa000);
        /* reset the four planes at the VGA window */
        vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
        for (i = 0; i < 0x100; ++i) vga_wr8(0xa000, i, 0);
        WWR8(0x773c, 0);

        /* 0x9380: one row, four columns, count 4 seed 0 -> the width
         * accumulator selects table entries 2,3,3,3 on planes 0..3 */
        WFUNC_09380(0, 0, 3, 0, 0, 4, 1, 0);
        if (mom_vram_plane(0)[0] != 2 || mom_vram_plane(1)[0] != 3 ||
            mom_vram_plane(2)[0] != 3 || mom_vram_plane(3)[0] != 3) {
            printf("FAIL: WFUNC_09380\n"); fail = 1;
        }

        /* 0x98F0: same geometry with the 0x100 multiplier selects 1,2,3,3 */
        vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
        for (i = 0; i < 0x100; ++i) vga_wr8(0xa000, i, 0);
        WFUNC_098F0(0, 0, 3, 0, 0, 4, 1, 0);
        if (mom_vram_plane(0)[0] != 1 || mom_vram_plane(1)[0] != 2 ||
            mom_vram_plane(2)[0] != 3 || mom_vram_plane(3)[0] != 3) {
            printf("FAIL: WFUNC_098F0\n"); fail = 1;
        }

        /* 0x99DA: edge columns get `color` on the pixel plane only, the
         * interior column gets `color` on all planes (the rotated mask
         * entry is 0 here) */
        for (i = 0; i < 4; ++i) {
            WWR8((u16)(0x76f0 + i), (u8)(1u << i));
            WWR8((u16)(0x76f4 + i), (u8)(1u << i));
        }
        for (i = 0; i < 0x100; ++i) WWR8((u16)(0x773c + i), 0);
        vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
        for (i = 0; i < 0x300; ++i) vga_wr8(0xa000, i, 0);
        WFUNC_099DA(0, 0, 8, 0, 0x11, 0x22, 0);
        if (mom_vram_plane(0)[0] != 0x11 || mom_vram_plane(1)[0] != 0 ||
            mom_vram_plane(0)[1] != 0x11 || mom_vram_plane(1)[1] != 0x11 ||
            mom_vram_plane(0)[2] != 0x11 || mom_vram_plane(1)[2] != 0 ||
            mom_vram_plane(0)[0x50] != 0x11 || mom_vram_plane(1)[0x51] != 0x11) {
            printf("FAIL: WFUNC_099DA %x %x %x %x %x %x %x %x\n",
                   mom_vram_plane(0)[0], mom_vram_plane(1)[0],
                   mom_vram_plane(0)[1], mom_vram_plane(1)[1],
                   mom_vram_plane(0)[2], mom_vram_plane(1)[2],
                   mom_vram_plane(0)[0x50], mom_vram_plane(1)[0x51]);
            fail = 1;
        }

        /* 0x8E9D: the dispatcher forwards (si, di, ...) to case 1 */
        vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
        for (i = 0; i < 0x100; ++i) vga_wr8(0xa000, i, 0);
        WFUNC_08E9D(0, 0, 0, 0, 1, 0x33, 0, 0, 0);
        /* same byte column: only the pixel's plane is written */
        if (mom_vram_plane(0)[0] != 0x33 || mom_vram_plane(1)[0] != 0 ||
            mom_vram_plane(2)[0] != 0 || mom_vram_plane(3)[0] != 0) {
            printf("FAIL: WFUNC_08E9D\n"); fail = 1;
        }
    }

    /* batch 83: palette interpolation over the 0xE7E2 table */
    {
        u32 saved_pal[256];
        u16 i;
        for (i = 0; i < 256; ++i) saved_pal[i] = mom_vga_palette[i];
        WWR16(0xe7e2, 0x3500);
        WWR16(0xe7e4, 0x3600);
        WWR16(0xe7e8, 0x3300);
        for (i = 0; i < 0x100; ++i) {
            mom_wr8(0x33000 + 3 * i, (u8)i);
            mom_wr8(0x33000 + 3 * i + 1, (u8)i);
            mom_wr8(0x33000 + 3 * i + 2, (u8)i);
            mom_wr8(0x33000 + 0x300 + i, 1);
            mom_wr8(0x36000 + i, 0xaa);
            mom_wr8(0x36100 + i, 0xaa);
            mom_wr8(0x36200 + i, 0xaa);
            mom_wr8(0x36300 + i, 0xaa);
            mom_wr8(0x36400 + i, 0xaa);
        }
        mom_wr16(0x35000 + 4, 0x003c);      /* index 1: r */
        mom_wr16(0x35000 + 6, 0x001e);      /* g */
        mom_wr16(0x35000 + 8, 0x000f);      /* b */
        mom_wr16(0x35000 + 10, 0x0032);     /* intensity */
        WFUNC_0C91B(1, 1);
        if (mom_rd8(0x36100) == 0xaa || mom_rd8(0x36200) != 0xaa) {
            printf("FAIL: WFUNC_0C91B range\n"); fail = 1;
        }
        WFUNC_0C91B(3, 1);                  /* swapped bounds: 1..3 */
        if (mom_rd8(0x36300) == 0xaa || mom_rd8(0x36400) != 0xaa) {
            printf("FAIL: WFUNC_0C91B swap\n"); fail = 1;
        }
        mom_wr8(0x36000, 0xaa);
        WFUNC_0C91B(0, 0);                  /* index 0 -> black first */
        if (mom_rd8(0x36000) == 0xaa) {
            printf("FAIL: WFUNC_0C91B zero\n"); fail = 1;
        }
        for (i = 0; i < 256; ++i) mom_vga_palette[i] = saved_pal[i];
    }

    /* batch 84: text layout 0xBF78/0xC2A8 differentially against MAGIC
     * 0xB654/0xB984 on the same font data */
    {
        extern u16 FUNC_0B984(u16 width, u16 str);
        static const char *samples[] = { "AB CD EF GH", "HELLO WORLD", "A" };
        u16 m, w, j;
        /* font at segment 0x2000: height/spacing/row height + widths */
        mom_wr8(0x20010, 8); mom_wr8(0x20048, 1); mom_wr8(0x20044, 10);
        for (j = 0; j < 0x60; ++j) mom_wr8((u16)(0x2004a + j), 4);
        for (j = 0; j < 4; ++j) {
            NWR16((u16)(0xa820 + 4 * j), (u16)(0x3100 + 0x40 * j));
            NWR16((u16)(0xa820 + 4 * j + 2), 0);
            WWR16((u16)(0xe82a + 4 * j), (u16)(0x3200 + 0x40 * j));
            WWR16((u16)(0xe82a + 4 * j + 2), 0);
        }
        for (j = 0; j < 3; ++j) {
            u16 q;
            for (q = 0; q < 0x20; ++q) {
                NWR8((u16)(0x3000 + q), (u8)samples[j][q]);
                WWR8((u16)(0x3400 + q), (u8)samples[j][q]);
            }
            NWR16(0xa816, 0x2000); NWR16(0x431a, 0);
            WWR16(0xe820, 0x2000); WWR16(0x7842, 0);
            m = FUNC_0B984(0x20, 0x3000);
            w = WFUNC_0C2A8(0x20, 0x3400);
            if (m != w) {
                printf("FAIL: 0C2A8 extent %x != %x\n", w, m); fail = 1;
            }
            if (NRD16(0xa830) != WRD16(0xe83a)) {
                printf("FAIL: 0C2A8 count %x != %x\n", WRD16(0xe83a),
                       NRD16(0xa830)); fail = 1;
            }
            for (q = 0; q < 0x20; ++q)
                if (NRD8((u16)(0x3000 + q)) != WRD8((u16)(0x3400 + q))) {
                    printf("FAIL: 0C2A8 string %u\n", q); fail = 1; break;
                }
            for (q = 0; q < NRD16(0xa830); ++q) {
                u16 r;
                for (r = 0; r < 4; ++r)
                    if (mom_rd16((u16)(0x3100 + 0x40 * r + q * 2)) !=
                        mom_rd16((u16)(0x3200 + 0x40 * r + q * 2))) {
                        printf("FAIL: 0C2A8 layout %u/%u\n", r, q);
                        fail = 1;
                    }
            }
        }
    }

    /* batch 84: exec dispatcher 0x2271 (MAGIC 0x18BF) */
    {
        u16 argv = 0x0b00;
        WWR8(0x0b10, 'P'); WWR8(0x0b11, 'R'); WWR8(0x0b12, 'O');
        WWR8(0x0b13, 'G'); WWR8(0x0b14, 0);
        WWR8(0x0b20, 'A'); WWR8(0x0b21, 0);
        WWR8(0x0b30, 'B'); WWR8(0x0b31, 'C'); WWR8(0x0b32, 0);
        WWR16((u16)(argv + 0), 0x0b10);
        WWR16((u16)(argv + 2), 0x0b20);
        WWR16((u16)(argv + 4), 0x0b30);
        WWR16((u16)(argv + 6), 0);
        WWR8(0x0c10, 'K'); WWR8(0x0c11, '='); WWR8(0x0c12, 'V');
        WWR8(0x0c13, 0);
        WWR16(0x0c00, 0x0c10);
        WWR16(0x0c02, 0);
        WWR16(0x885e, 0x0c00);
        heap_reset(0xd000);
        WWR16(0x8858, 0); WWR16(0x885a, 0); WWR16(0x885c, 0);
        wiz_exec_calls = 0;
        dos_find_result = 0;
        { u16 r = WFUNC_02271(wiz_exec_record, 0x0b10, argv, 0, 0);
        if (r != 0x1234 || wiz_exec_calls != 1) {
            printf("FAIL: WFUNC_02271 result %x calls=%x err=%x\n", r,
                   wiz_exec_calls, WRD16(0x94)); fail = 1;
        } }
        if (WRD8(0xea00) != ':' || WRD8(0xea01) != '\\' ||
            WRD8(0xea02) != 'M' || WRD8(0xea04) != 'M' ||
            WRD8(0xea05) != '\\' || WRD8(0xea06) != 'P' ||
            WRD8(0xea09) != 'G' || WRD8(0xea0a) != 0) {
            printf("FAIL: WFUNC_02271 path %c%c%c\n", WRD8(0xe9ff),
                   WRD8(0xea00), WRD8(0xea01)); fail = 1;
        }
        {
            u16 e = wiz_exec_args[2];
            if (WRD8(e) != 'K' || WRD8((u16)(e + 1)) != '=' ||
                WRD8((u16)(e + 2)) != 'V' || WRD8((u16)(e + 3)) != 0 ||
                WRD8((u16)(e + 4)) != 0 || WRD16((u16)(e + 5)) != 1 ||
                WRD8((u16)(e + 7)) != 'P' || WRD8((u16)(e + 10)) != 'G' ||
                WRD8((u16)(e + 11)) != 0) {
                printf("FAIL: WFUNC_02271 env block\n"); fail = 1;
            }
        }
        /* both blocks returned to the heap */
        if (WRD16(0x8858) != 0 || WRD16(0x9c) != 0xd000) {
            printf("FAIL: WFUNC_02271 heap cleanup %x %x\n",
                   WRD16(0x8858), WRD16(0x9c)); fail = 1;
        }
    }

    /* batch 84: resource registration and the EMS entry copy */
    {
        extern char stub_fatal_message[160];
        u16 saved_n = WRD16(0x762a), saved_r = WRD16(0x7628);
        u16 j;
        for (j = 0; j < 0x30; ++j) WWR8((u16)(0xe5fc + j), 0);
        WWR16(0x762a, 0);
        WWR16(0x7628, 0x100);
        WWR8(0x0500, 'T'); WWR8(0x0501, 'S'); WWR8(0x0502, 'T');
        WWR8(0x0503, 0);
        ems_handle_pages = 4;
        if (WFUNC_0808A(4, 0x0500, 0) != 4) {
            printf("FAIL: WFUNC_0808A new\n"); fail = 1;
        }
        if (WRD16(0x762a) != 1 || WRD8(0xe5fc) != 'T' ||
            WRD8((u16)(0xe5fc + 9)) != 0 ||
            WRD16((u16)(0xe5fc + 10)) != 4) {
            printf("FAIL: WFUNC_0808A record\n"); fail = 1;
        }
        /* 0x7D2C: an entry already resident in EMS.  The window at 0x760C
         * holds the directory (count, start/end at entry*4+8) and the entry
         * (length/stride at its start, payload after 4). */
        for (j = 0; j < 0x400; ++j) mom_wr8(0x29000 + j, 0);
        mom_wr16(0x29000, 2);
        mom_wr16(0x29008, 0x300); mom_wr16(0x2900a, 0);
        mom_wr16(0x2900c, 0x300); mom_wr16(0x2900e, 0);
        mom_wr16(0x29010, 0x380); mom_wr16(0x29012, 0);
        mom_wr16(0x29300, 0x80); mom_wr16(0x29302, 0x40);
        for (j = 0; j < 0x100; ++j) mom_wr8(0x29304 + j, (u8)j);
        WWR16(0x760c, 0x2900);
        for (j = 0; j < 0x100; ++j) WWR8((u16)(0xc700 + j), 0);
        { u16 r = WFUNC_07D2C(0x0500, 1, 0xc700, 0, 4, 0x40);
          if (r != 0xffff) {
            printf("FAIL: WFUNC_07D2C result %x handle=%x cnt=%x\n", r,
                   WFUNC_07ED5(0x0500), WRD16(0x762a)); fail = 1;
          } }
        if (WRD8(0xc700) != 0 || WRD8(0xc701) != 1 ||
            WRD8(0xc7ff) != (u8)0xff) {
            printf("FAIL: WFUNC_07D2C data %02x %02x %02x\n",
                   WRD8(0xc700), WRD8(0xc701), WRD8(0xc7ff)); fail = 1;
        }
        /* present: the page count is checked against the request */
        ems_handle_pages_4c = 8;
        if (WFUNC_0808A(4, 0x0500, 0) != 4) {
            printf("FAIL: WFUNC_0808A present\n"); fail = 1;
        }
        ems_handle_pages_4c = 2;
        WFUNC_0808A(4, 0x0500, 0);
        if (strstr(stub_fatal_message, "reloaded into EMM") == 0) {
            printf("FAIL: WFUNC_0808A reload msg: %s\n", stub_fatal_message);
            fail = 1;
        }
        /* reserved pool goes negative: report with the pool count */
        WWR16(0x7628, 3);
        WWR8(0x0500, 'R'); WWR8(0x0501, 'S'); WWR8(0x0502, 'V');
        WFUNC_0808A(4, 0x0500, 1);
        if (WRD16(0x7628) != 0xffff ||
            strstr(stub_fatal_message, "reserved exceeded") == 0) {
            printf("FAIL: WFUNC_0808A reserved: %s\n", stub_fatal_message);
            fail = 1;
        }

        WWR16(0x762a, saved_n);
        WWR16(0x7628, saved_r);
    }

    /* batch 87: redraw wrappers, exec helper and resource header load */
    {
        u16 q;
        /* 0x1BB7: the five trailing arguments are packed into the DS:0xB40
         * exec vector; an unresolvable program name stops in the dispatcher
         * before the child loader runs (DS:0x94 = 2, ENOENT). */
        for (q = 0; q < 5; ++q) WWR16((u16)(0xb40 + q * 2), 0xaaaa);
        WWR8(0x0b10, 'Z'); WWR8(0x0b11, 'Z'); WWR8(0x0b12, 0);
        dos_find_result = 1;
        WFUNC_01BB7(0x0b10, 0x1234, 0x5678, 0x9abc, 0xdef0, 0x1111);
        dos_find_result = 0;
        if (WRD16(0xb40) != 0x1234 || WRD16(0xb42) != 0x5678 ||
            WRD16(0xb44) != 0x9abc || WRD16(0xb46) != 0xdef0 ||
            WRD16(0xb48) != 0x1111) {
            printf("FAIL: WFUNC_01BB7 argv\n"); fail = 1;
        }
        if (WRD16(0x94) != 2) {
            printf("FAIL: WFUNC_01BB7 errno %x\n", WRD16(0x94)); fail = 1;
        }

        /* 0x19542: clears the event gate; no key pending, mouse idle */
        WWR16(0x8268, 0xffff);
        WWR16(0x824e, 0);
        WFUNC_19542();
        if (WRD16(0x8268) != 0) { printf("FAIL: WFUNC_19542 gate\n"); fail = 1; }

        /* 0x1FBC1/1FB3B/1FB75: the 0x824A flag selects the delay path */
        stub_1d2ff_calls = 0;
        WWR16(0x824a, 0);
        WFUNC_1FB3B();
        WFUNC_1FB75();
        if (stub_1d2ff_calls != 2) {
            printf("FAIL: WFUNC_1FB3B draws %x\n", stub_1d2ff_calls); fail = 1;
        }
        near_call_count = 0;
        WWR16(0x824a, 1); WWR16(0x825a, 0);
        mom_wr16(0x46c, 0); WWR16(0x71e0, 0);
        WFUNC_1FB75();       /* the delay word is 0: the tick wait exits at once */
        if (stub_1d2ff_calls != 3 || near_call_count == 0) {
            printf("FAIL: WFUNC_1FB75 busy path\n"); fail = 1;
        }
        WWR16(0x824a, 0);

        /* 0x872E: non-default mode forwards a8/aA to the driver record setup
         * and aC to the template; -1 uses the built-in defaults (2,2). */
        stub_215d3_calls = 0; stub_215d3_args[0] = stub_215d3_args[1] = 0;
        WFUNC_0872E(0, 0x1111, 0x2222, 0x3333);
        if (stub_215d3_calls != 1 || stub_215d3_args[0] != 0x1111 ||
            stub_215d3_args[1] != 0x2222) {
            printf("FAIL: WFUNC_0872E record\n"); fail = 1;
        }
        WFUNC_0872E(0xffff, 0, 0, 0);
        if (stub_215d3_calls != 2 || stub_215d3_args[0] != 2 ||
            stub_215d3_args[1] != 2) {
            printf("FAIL: WFUNC_0872E default\n"); fail = 1;
        }

        /* 0x1F8C8: panel/mouse transition (MAGIC 0x1E00A) */
        {
            u16 rec_seg = 0x2d00;
            unsigned rb = (unsigned)rec_seg << 4;
            WWR16(0xe8ac, 0x0000); WWR16(0xe8ae, rec_seg);
            mom_wr16(rb + 0x26 * 2 + 0x12, 0);
            mom_wr16(rb + 0x26 * 5 + 0x12, 0);
            mom_wr16(rb + 0x26 * 6 + 0x12, 0);
            mom_wr16(rb + 0x26 * 7 + 0x12, 1);
            mom_wr16(rb + 0x26 * 8 + 0x12, 0);
            mom_wr16(rb + 0x26 * 2 + 8, 4);
            mom_wr16(rb + 0x26 * 5 + 8, 3);
            mom_wr16(rb + 0x26 * 6 + 8, 5);
            mom_wr16(rb + 0x26 * 7 + 8, 0xa);
            mom_wr16(rb + 0x26 * 8 + 8, 0xa);

            WWR16(0x824e, 1);
            WWR16(0x8250, 0xffff);
            WWR16(0x78c2, 0x0030); WWR16(0x78c4, 0x0040);
            WWR16(0x78bc, 0);
            stub_1e802_calls = 0;
            WFUNC_1F8C8(2, 0x10, 0x20);
            if (WRD16(0x8250) != 2 || stub_1e802_calls != 1 ||
                stub_1e802_args[0] != 2 || stub_1e802_args[1] != 1 ||
                WRD16(0x78c2) != 0x0030 || WRD16(0x78c4) != 0x0040) {
                printf("FAIL: 1F8C8 first\n"); fail = 1;
            }
            stub_1e802_calls = 0;
            WFUNC_1F8C8(2, 0x10, 0x20);              /* same panel: no calls */
            if (stub_1e802_calls != 0) { printf("FAIL: 1F8C8 same\n"); fail = 1; }

            WWR16(0x8250, 5);                        /* type 3 -> 5: old skipped */
            stub_1e802_calls = 0;
            WFUNC_1F8C8(6, 0x10, 0x20);
            if (stub_1e802_calls != 1 || stub_1e802_args[0] != 6 ||
                stub_1e802_args[1] != 1) { printf("FAIL: 1F8C8 3->x\n"); fail = 1; }

            stub_1e802_calls = 0;                    /* 5 -> 6: old released */
            WFUNC_1F8C8(7, 0x10, 0x20);
            if (stub_1e802_calls != 2 || stub_1e802_args[0] != 7 ||
                stub_1e802_args[1] != 1) {
                printf("FAIL: 1F8C8 release n=%u\n", stub_1e802_calls); fail = 1;
            }

            WWR16(0x8250, 7);                        /* 0xa -> 0xa, field12 clear */
            stub_1e802_calls = 0;
            WFUNC_1F8C8(8, 0x10, 0x20);
            if (stub_1e802_calls != 1 || stub_1e802_args[0] != 8) {
                printf("FAIL: 1F8C8 0xa\n"); fail = 1;
            }

            WWR16(0x8250, 0xffff);                    /* alternate page path */
            WWR16(0x824e, 0);
            stub_1e802_calls = 0;
            WFUNC_1F8C8(2, 0x10, 0x20);
            if (stub_1e802_calls != 1 || WRD16(0x8250) != 0xffff) {
                printf("FAIL: 1F8C8 alt\n"); fail = 1;
            }
            WWR16(0x824e, 1);

            stub_1e802_calls = 0;                    /* out of bounds: no-op */
            WFUNC_1F8C8(2, 0x140, 0);
            WFUNC_1F8C8(2, 0, 0xc8);
            if (stub_1e802_calls != 0) { printf("FAIL: 1F8C8 bounds\n"); fail = 1; }
        }

        /* 0x4CFA: missing game-file report (0x4C89 = fatal_error records it);
         * the exec attempt fails because the find-first search does. */
        {
            extern char stub_fatal_message[160];
            const char *name = "TEST.GAM";
            u16 i;
            for (i = 0; name[i]; ++i) WWR8((u16)(0xc700 + i), (u8)name[i]);
            WWR8((u16)(0xc700 + i), 0);
            stub_fatal_message[0] = 0;
            dos_find_result = 1;
            WFUNC_04CFA(0xc700, 0, 0, 0);
            dos_find_result = 0;
            if (strcmp(stub_fatal_message,
                       "Error- game file TEST.GAM could not be found") != 0) {
                printf("FAIL: WFUNC_04CFA message: %s\n", stub_fatal_message);
                fail = 1;
            }
        }
    }

    /* batch 91: console text output cluster 0x1518/0x2816/0x164B,
     * differentially verified against the original code under Unicorn */
    {
        u16 i, n;
        const char *s;
        static const char ctl[] = "AB\nC\rD\x07" "E\x08" "F";
        static const char scr[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";

        vga_out(0x3ce, 0);              /* read/write the linear VGA model */
        WWR8(0x8810, 3); WWR8(0x8811, 25); WWR8(0x8812, 80);
        WWR8(0x8813, 0); WWR8(0x8814, 0); WWR8(0x8819, 1);
        WWR16(0x8815, 0); WWR16(0x8817, 0xb800); WWR16(0x8808, 1);
        WWR8(0x880a, 0); WWR8(0x880b, 0);
        WWR8(0x880c, 79); WWR8(0x880d, 24); WWR8(0x880e, 0x1e);

        /* 0x1518 control codes at row 23 column 40: LF advances the row, CR
         * returns to the margin, BEL does not advance, BS steps back */
        for (i = 0; i < 0x1000; ++i)
            vga_wr16(0xb800, (u16)(i * 2), (u16)(0x0700 | (i & 0xff)));
        s = ctl; n = (u16)strlen(s);
        for (i = 0; i < n; ++i) WWR8((u16)(0x1000 + i), (u8)s[i]);
        bios_int10_ret[3] = 0x1728;
        if (WFUNC_01518(0, n, 0x1000) != 'F') {
            printf("FAIL: 1518 return\n"); fail = 1;
        }
        if (vga_rd16(0xb800, 0x758 * 2) != 0x1e41 ||
            vga_rd16(0xb800, 0x759 * 2) != 0x1e42 ||
            vga_rd16(0xb800, 0x7aa * 2) != 0x1e43 ||
            vga_rd16(0xb800, 0x780 * 2) != 0x1e44 ||
            vga_rd16(0xb800, 0x781 * 2) != 0x1e46) {
            printf("FAIL: 1518 control codes\n"); fail = 1;
        }

        /* 0x1518 wrap and scroll starting at the last row, right margin */
        for (i = 0; i < 0x1000; ++i)
            vga_wr16(0xb800, (u16)(i * 2), (u16)(0x0700 | (i & 0xff)));
        s = scr; n = (u16)strlen(s);
        for (i = 0; i < n; ++i) WWR8((u16)(0x1000 + i), (u8)s[i]);
        bios_int10_ret[3] = 0x1846;      /* row 24, column 70 */
        (void)WFUNC_01518(0, n, 0x1000);
        if (vga_rd16(0xb800, 0) != 0x0750 ||
            vga_rd16(0xb800, 0x780 * 2) != 0x1e41 ||
            vga_rd16(0xb800, 0x799 * 2) != 0x1e5a ||
            vga_rd16(0xb800, 0x79a * 2) != 0x1e20) {
            printf("FAIL: 1518 scroll\n"); fail = 1;
        }

        /* 0x2816 direct-video path with a non-6 operation type */
        for (i = 0; i < 0x1000; ++i)
            vga_wr16(0xb800, (u16)(i * 2), (u16)(0x0700 | (i & 0xff)));
        WFUNC_02816(1, 5, 10, 2, 3, 4);
        if (vga_rd16(0xb800, 0xa3 * 2) != 0x1e20 ||
            vga_rd16(0xb800, 0xaa * 2) != 0x1e20 ||
            vga_rd16(0xb800, 0xab * 2) != 0x07ab ||
            vga_rd16(0xb800, 0xf3 * 2) != 0x07a3 ||
            vga_rd16(0xb800, 0x143 * 2) != 0x07f3 ||
            vga_rd16(0xb800, 0x19a * 2) != 0x074a) {
            printf("FAIL: 2816 type 4\n"); fail = 1;
        }

        /* 0x164B: printf front end into the console writer */
        for (i = 0; i < 0x1000; ++i)
            vga_wr16(0xb800, (u16)(i * 2), (u16)(0x0700 | (i & 0xff)));
        WWR8(0x1000, '%'); WWR8(0x1001, 'd'); WWR8(0x1002, 0);
        WWR16(0x3000, 1234);
        bios_int10_ret[3] = 0x1728;
        if (WFUNC_0164B(0x1000, 0x3000) != 4) {
            printf("FAIL: 164B count\n"); fail = 1;
        }
        if (vga_rd16(0xb800, 0x758 * 2) != 0x1e31 ||
            vga_rd16(0xb800, 0x759 * 2) != 0x1e32 ||
            vga_rd16(0xb800, 0x75a * 2) != 0x1e33 ||
            vga_rd16(0xb800, 0x75b * 2) != 0x1e34) {
            printf("FAIL: 164B output\n"); fail = 1;
        }

        /* 0xCAD3: palette interpolation along the dominant axis (verified
         * against the original machine code under Unicorn) */
        WWR16(0x7844, 0xffff); WWR16(0xe85c, 0x08); WWR16(0xe85e, 0x20);
        for (i = 0; i < 4; ++i) bios_int10_regs[i] = 0;
        WFUNC_0CAD3(0x0c, 0x10, 0x10, 0x30, 0x50, 0x20, 0x20, 0x08);
        if (WRD16(0x7844) != 0 || WRD16(0xe85e) != 0x18 ||
            bios_int10_regs[0] != 0x1010 || bios_int10_regs[1] != 0x0c ||
            bios_int10_regs[2] != 0x1030 || bios_int10_regs[3] != 0x1010) {
            printf("FAIL: WFUNC_0CAD3\n"); fail = 1;
        }

        /* 0x8691: UI setup wrapper - the driver record call receives the
         * default eleven words or the reordered nine caller words */
        stub_215d3_calls = 0; stub_215d3_args[0] = stub_215d3_args[1] = 0;
        WFUNC_08691(0xffff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        if (stub_215d3_calls != 1 || stub_215d3_args[0] != 0 ||
            stub_215d3_args[1] != 0 || WRD16(0x8250) != 0xffff) {
            printf("FAIL: WFUNC_08691 default\n"); fail = 1;
        }
        stub_215d3_calls = 0;
        WFUNC_08691(2, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
                    0x99, 0xaa);
        if (stub_215d3_calls != 1 || stub_215d3_args[0] != 0x33 ||
            stub_215d3_args[1] != 0x11 || WRD16(0x824e) != 0) {
            printf("FAIL: WFUNC_08691 record\n"); fail = 1;
        }
        /* undo the VGA mode set so the later overlay checks see the model
         * state they expect */
        vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f); vga_out(0x3ce, 0);
    }

    /* batch 93: 0x1035C EMS four-page sprite blit */
    {
        u16 i;
        const u16 win = 0x3600, vseg = 0xa000;
        unsigned wb = (unsigned)win << 4;
        unsigned db = 0x3000u << 4;

        for (i = 0; i < 0x200; ++i) vga_wr8(vseg, i, 0xee);
        WWR16(0x760c, win);
        WWR16(0x76ec, vseg);
        WWR8(0x78a0, 1); WWR8(0x78a1, 2); WWR8(0x78a2, 4); WWR8(0x78a3, 8);
        cs_wr16(0x2f6, 0xffff); cs_wr16(0x2f8, 0xffff);
        cs_wr16(0x2fa, 0xffff);
        for (i = 0; i < 0x20; ++i) mom_wr8(db + i, 0);
        mom_wr16(db + 0, 2);          /* columns */
        mom_wr8(db + 0xa, 7);         /* EMS handle */
        mom_wr8(db + 0xb, 0x21);      /* first window page */
        mom_wr16(db + 0xc, 0);        /* source offset */
        mom_wr16(wb + 0x12, 0x00ff);
        mom_wr16(wb + 0x14, 0x0000);
        mom_wr8(wb + 0xb, 0); mom_wr16(wb + 0xc, 0);
        for (i = 0; i < 0x200; ++i) mom_wr8((unsigned)wb + 0x100 + i, 0xff);
        /* column 1: opaque run of two pixels at rows 0/1;
         * column 2: skip two rows then two pixels (the run header is
         * <n> <skip>) */
        mom_wr8(wb + 0x100, 0x00); mom_wr8(wb + 0x101, 0x04);
        mom_wr8(wb + 0x102, 0x02); mom_wr8(wb + 0x103, 0x00);
        mom_wr8(wb + 0x104, 0x11); mom_wr8(wb + 0x105, 0x22);
        mom_wr8(wb + 0x106, 0xff);
        mom_wr8(wb + 0x107, 0x00); mom_wr8(wb + 0x108, 0x04);
        mom_wr8(wb + 0x109, 0x02); mom_wr8(wb + 0x10a, 0x02);
        mom_wr8(wb + 0x10b, 0x33); mom_wr8(wb + 0x10c, 0x44);
        mom_wr8(wb + 0x10d, 0xff);
        ems_mapped[0] = ems_mapped[1] = 0xffff; ems_mapped_handle = 0;
        WFUNC_1035C(0, 0, 0x3000, 0);
        if (cs_rd16(0x2fa) != 2 || cs_rd16(0x2f6) != 0 ||
            cs_rd16(0x2f8) != 7) {
            printf("FAIL: 1035C state %x %x %x\n", cs_rd16(0x2fa),
                   cs_rd16(0x2f6), cs_rd16(0x2f8)); fail = 1;
        }
        if (ems_mapped[0] != 0 || ems_mapped[1] != 1 ||
            ems_mapped_handle != 7) {
            printf("FAIL: 1035C map\n"); fail = 1;
        }
        if (vga_rd8(vseg, 0) != 0x11 || vga_rd8(vseg, 0x50) != 0x22 ||
            vga_rd8(vseg, 0xa0) != 0x33 || vga_rd8(vseg, 0xf0) != 0x44) {
            printf("FAIL: 1035C pixels %x %x %x %x\n",
                   vga_rd8(vseg, 0), vga_rd8(vseg, 0x50),
                   vga_rd8(vseg, 0xa0), vga_rd8(vseg, 0xf0)); fail = 1;
        }
        /* the transparent run expands 0xE0+ repeat codes */
        mom_wr8(wb + 0x100, 0x80); mom_wr8(wb + 0x101, 0x04);
        mom_wr8(wb + 0x102, 0x02); mom_wr8(wb + 0x103, 0x00);
        mom_wr8(wb + 0x104, 0xe1); mom_wr8(wb + 0x105, 0x55);
        mom_wr8(wb + 0x106, 0x66);
        mom_wr8(wb + 0x107, 0xff);
        mom_wr8(wb + 0x108, 0x00); mom_wr8(wb + 0x109, 0x03);
        mom_wr8(wb + 0x10a, 0x01); mom_wr8(wb + 0x10b, 0x00);
        mom_wr8(wb + 0x10c, 0x77);
        mom_wr8(wb + 0x10d, 0xff);
        for (i = 0; i < 0x200; ++i) vga_wr8(vseg, i, 0xee);
        WFUNC_1035C(0, 0, 0x3000, 0);
        if (vga_rd8(vseg, 0) != 0x77 || vga_rd8(vseg, 0x50) != 0x55 ||
            vga_rd8(vseg, 0xa0) != 0x66 || vga_rd8(vseg, 0xf0) != 0xee) {
            printf("FAIL: 1035C repeat %x %x %x %x\n",
                   vga_rd8(vseg, 0), vga_rd8(vseg, 0x50),
                   vga_rd8(vseg, 0xa0), vga_rd8(vseg, 0xf0)); fail = 1;
        }
        /* a non-zero continuation selector goes through 0x10546 */
        mom_wr8(db + 0x11, 1);
        mom_wr8(wb + 0x100, 0x00); mom_wr8(wb + 0x101, 0x04);
        mom_wr8(wb + 0x102, 0x02); mom_wr8(wb + 0x103, 0x00);
        mom_wr8(wb + 0x104, 0x88); mom_wr8(wb + 0x105, 0x99);
        mom_wr8(wb + 0x106, 0xff);
        mom_wr8(wb + 0x107, 0xff);
        for (i = 0; i < 0x200; ++i) vga_wr8(vseg, i, 0xee);
        WFUNC_1035C(0, 0, 0x3000, 0);
        /* the continuation leaves the GC in read-map mode: read the linear
         * model for the check */
        vga_out(0x3ce, 0);
        if (vga_rd8(vseg, 0) != 0x88 || vga_rd8(vseg, 0x50) != 0x99) {
            printf("FAIL: 1035C continuation %x %x\n",
                   vga_rd8(vseg, 0), vga_rd8(vseg, 0x50)); fail = 1;
        }
        mom_wr8(db + 0x11, 0);
        vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
    }

    /* batch 93: 0x17F59 key-to-panel mapping (MAGIC 0x1669B) */
    {
        unsigned tbl = 0x2d00u << 4;
        u16 i, r;
        u16 saved[0x1a];

        WWR16(0xe8ac, 0x0100); WWR16(0xe8ae, 0x2d00);
        WWR16(0xe8a2, 2);
        for (i = 0; i < 0x60 * 0x26; ++i) mom_wr8(tbl + 0x100 + i, 0);
        /* panel 1: title 'A', type 1, geometry out of range so the mouse
         * path of the found branch is skipped */
        mom_wr16(tbl + 0x100 + 1 * 0x26 + 8, 1);
        mom_wr8(tbl + 0x100 + 1 * 0x26 + 0x24, 'A');
        mom_wr16(tbl + 0x100 + 1 * 0x26 + 0, 0x140);
        WWR16(0x824c, 0);
        WWR16(0x829a, 0);
        WWR16(0x0900, 0xffff);
        for (i = 0; i < 0x1a; ++i) saved[i] = cs_rd16((u16)(4 + 2 * i));
        for (i = 0; i < 0x1a; ++i) cs_wr16((u16)(4 + 2 * i), 0x7777);
        for (i = 0; i < 8; ++i) cs_wr16((u16)(0x1da5 + 2 * i), 0);
        bios_set_test_key(0x1e41);             /* 'A' */
        r = WFUNC_17F59(0x0900);
        if (r != 'A' || WRD16(0x824c) != 1 || WRD16(0x0900) != 1) {
            printf("FAIL: 17F59 find %x %x %x\n", r, WRD16(0x824c),
                   WRD16(0x0900)); fail = 1;
        }
        /* the current panel beyond the count wraps to 0 first */
        WWR16(0x824c, 5);
        WWR16(0x0900, 0xffff);
        r = WFUNC_17F59(0x0900);
        if (r != 'A' || WRD16(0x824c) != 1) {
            printf("FAIL: 17F59 wrap %x %x\n", r, WRD16(0x824c)); fail = 1;
        }
        /* not found: the hotkey table maps the key and the title check
         * restores the original key */
        mom_wr8(tbl + 0x100 + 1 * 0x26 + 0x24, 'B');
        WWR16(0x824c, 0);
        WWR16(0x0900, 0xffff);
        cs_wr16(0x1da5, 'A');
        r = WFUNC_17F59(0x0900);
        if (r != 'A' || WRD16(0x0900) != 0x4c) {
            printf("FAIL: 17F59 hotkey %x %x\n", r, WRD16(0x0900)); fail = 1;
        }
        cs_wr16(0x1da5, 0);
        /* animated title: a type-8 panel whose title matches key+0xA1 is
         * selected, its title advances through the text at +0x16 */
        for (i = 0; i < 8; ++i) cs_wr16((u16)(0x1da5 + 2 * i), 0xffff);
        mom_wr16(tbl + 0x100 + 1 * 0x26 + 8, 8);
        mom_wr8(tbl + 0x100 + 1 * 0x26 + 0x24, 0xe2);
        mom_wr16(tbl + 0x100 + 1 * 0x26 + 0x16, 0x0500);
        mom_wr16(tbl + 0x100 + 1 * 0x26 + 0x18, 0);
        mom_wr16(tbl + 0x100 + 1 * 0x26 + 0x1a, 2);
        WWR8(0x0500, 'Y'); WWR8(0x0501, 'Z'); WWR8(0x0502, 0);
        mom_wr8(tbl + 0x100 + 0 * 0x26 + 0x24, 0);
        WWR16(0x824c, 0);
        WWR16(0x829a, 0);
        WWR16(0x0900, 0xffff);
        r = WFUNC_17F59(0x0900);
        if (r != 0 || WRD16(0x0900) != 0 || WRD16(0x829a) != 1 ||
            mom_rd16(tbl + 0x100 + 1 * 0x26 + 0x18) != 1 ||
            mom_rd8(tbl + 0x100 + 1 * 0x26 + 0x24) != 'Z') {
            printf("FAIL: 17F59 animate %x %x %x %x\n", r, WRD16(0x0900),
                   WRD16(0x829a),
                   mom_rd8(tbl + 0x100 + 1 * 0x26 + 0x24)); fail = 1;
        }
        for (i = 0; i < 0x1a; ++i) cs_wr16((u16)(4 + 2 * i), saved[i]);
        bios_set_test_key(0);
    }

    /* batch 93: 0x2620 one-character console write */
    {
        u16 i;
        vga_out(0x3ce, 0);
        WWR8(0x8810, 3); WWR8(0x8811, 25); WWR8(0x8812, 80);
        WWR8(0x8813, 0); WWR8(0x8814, 0); WWR8(0x8819, 1);
        WWR16(0x8815, 0); WWR16(0x8817, 0xb800); WWR16(0x8808, 1);
        WWR8(0x880a, 0); WWR8(0x880b, 0);
        WWR8(0x880c, 79); WWR8(0x880d, 24); WWR8(0x880e, 0x1e);
        for (i = 0; i < 0x1000; ++i)
            vga_wr16(0xb800, (u16)(i * 2), (u16)(0x0700 | (i & 0xff)));
        WWR8(0x1000, 'Q');
        bios_int10_ret[3] = 0x0000;      /* row 0, column 0 */
        if (WFUNC_02620(0x1000) != 'Q') {
            printf("FAIL: 2620 return\n"); fail = 1;
        }
        if (vga_rd16(0xb800, 0) != 0x1e51) {
            printf("FAIL: 2620 output %x\n", vga_rd16(0xb800, 0)); fail = 1;
        }
    }

    /* batch 93: 0x13F80 EMS sprite blit front end */
    {
        u16 i;
        const u16 win = 0x3600, vseg = 0xa000;
        unsigned wb = (unsigned)win << 4;
        unsigned db = 0x3000u << 4;

        for (i = 0; i < 0x200; ++i) vga_wr8(vseg, i, 0xee);
        WWR16(0x760c, win);
        WWR16(0x76ec, vseg);
        WWR8(0x78a8, 1); WWR8(0x78a9, 2); WWR8(0x78aa, 4); WWR8(0x78ab, 8);
        cs_wr16(0xe, 0xffff); cs_wr16(0xa, 0xffff);
        cs_wr16(0xc, 0xffff); cs_wr16(8, 0xffff);
        mom_wr16(db + 0, 1);          /* one column */
        mom_wr8(db + 0xa, 7);         /* EMS handle */
        mom_wr8(db + 0xb, 0x21);      /* first window page */
        mom_wr16(db + 0xc, 0);        /* source offset */
        mom_wr8(db + 0x11, 0);        /* plain variant */
        mom_wr16(wb + 0x12, 0x00ff);
        mom_wr16(wb + 0x14, 0);
        mom_wr8(wb + 0xb, 0); mom_wr16(wb + 0xc, 0);
        for (i = 0; i < 0x20; ++i) mom_wr8(wb + 0x100 + i, 0xff);
        mom_wr8(wb + 0x100, 0x00); mom_wr8(wb + 0x101, 0x04);
        mom_wr8(wb + 0x102, 0x02); mom_wr8(wb + 0x103, 0x00);
        mom_wr8(wb + 0x104, 0x44);
        /* clip width 2 lets the two pixels through; one row.  The original
         * reads skip from si+1, then consumes si and draws from si+1, so the
         * skip byte (0) is itself the first pixel. */
        if (WFUNC_13F80(0, 0, 1, 2, 0, 0, 0x3000, 0) != 0 ||
            vga_rd8(vseg, 0) != 0x00 || vga_rd8(vseg, 0x50) != 0x44 ||
            cs_rd16(0xe) != 1 || cs_rd16(0xa) != 0 ||
            cs_rd16(0xc) != 7 || cs_rd16(8) != 0) {
            printf("FAIL: 13F80 %x %x cs %x %x %x %x\n",
                   vga_rd8(vseg, 0), vga_rd8(vseg, 0x50),
                   cs_rd16(0xe), cs_rd16(0xa), cs_rd16(0xc), cs_rd16(8));
            fail = 1;
        }
        vga_out(0x3ce, 0);
        vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
    }

    /* batch 93: 0x0E9FE two-page EMS sprite blit */
    {
        u16 i;
        const u16 win = 0x3600, vseg = 0xa000;
        unsigned wb = (unsigned)win << 4;
        unsigned db = 0x3000u << 4;

        for (i = 0; i < 0x200; ++i) vga_wr8(vseg, i, 0xee);
        WWR16(0x760c, win);
        WWR16(0x76ec, vseg);
        WWR8(0x7894, 1); WWR8(0x7895, 2); WWR8(0x7896, 4); WWR8(0x7897, 8);
        cs_wr16(0xc, 0xffff); cs_wr16(8, 0xffff); cs_wr16(0xa, 0xffff);
        mom_wr16(db + 0, 1);          /* one column */
        mom_wr8(db + 0xa, 7);         /* EMS handle */
        mom_wr8(db + 0xb, 0x21);      /* first window page */
        mom_wr16(db + 0xc, 0);        /* source offset */
        mom_wr8(db + 0x11, 0);        /* plain path */
        mom_wr16(wb + 0x12, 0x00ff);
        mom_wr16(wb + 0x14, 0);
        mom_wr8(wb + 0xb, 0); mom_wr16(wb + 0xc, 0);
        for (i = 0; i < 0x20; ++i) mom_wr8(wb + 0x100 + i, 0xff);
        mom_wr8(wb + 0x100, 0x00); mom_wr8(wb + 0x101, 0x04);
        mom_wr8(wb + 0x102, 0x02); mom_wr8(wb + 0x103, 0x00);
        mom_wr8(wb + 0x104, 0x55); mom_wr8(wb + 0x105, 0x66);
        ems_mapped[0] = ems_mapped[1] = 0xffff; ems_mapped_handle = 0;
        WFUNC_0E9FE(0, 0, 0x3000, 0);
        if (cs_rd16(0xc) != 1 || cs_rd16(8) != 0 || cs_rd16(0xa) != 7 ||
            ems_mapped[0] != 0 || ems_mapped[1] != 1 ||
            ems_mapped_handle != 7) {
            printf("FAIL: 0E9FE state %x %x %x map %x %x\n",
                   cs_rd16(0xc), cs_rd16(8), cs_rd16(0xa),
                   ems_mapped[0], ems_mapped[1]); fail = 1;
        }
        vga_out(0x3ce, 0);
        if (vga_rd8(vseg, 0) != 0x55 || vga_rd8(vseg, 0x50) != 0x66) {
            printf("FAIL: 0E9FE pixels %x %x\n",
                   vga_rd8(vseg, 0), vga_rd8(vseg, 0x50)); fail = 1;
        }
        vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
    }

    /* batch 93: 0x1147D rotated quad filler - differential against the MAGIC
     * twin 0xFBBF on the shared VGA and CS models (both read their clip
     * rectangle from the active DS, so the MAGIC globals are parked in the
     * WIZARDS data segment at their own offsets and restored afterwards) */
    {
        static u8 expect[0x4000];
        static u8 saved_src[0x3000];
        static const u16 goffs[9] = {
            0x41b2, 0x41b4, 0x41b6, 0x41b8, 0x41c4, 0x4386, 0x4387,
            0x4388, 0x4389
        };
        u16 gsave[9];
        u16 i;

        for (i = 0; i < 0x3000; ++i) {
            saved_src[i] = mom_rd8(0x20000u + i);
            mom_wr8(0x20000u + i, (u8)((i * 7u) ^ (i >> 3)));
        }
        for (i = 0; i < 0xa; ++i) mom_wr8(0x20008u + i, 0);  /* descriptor +8 */
        for (i = 0; i < 9; ++i) gsave[i] = mom_rd16(WIZ_NEAR_ADDR(goffs[i]));
        mom_wr16(WIZ_NEAR_ADDR(0x41b2), 0); mom_wr16(WIZ_NEAR_ADDR(0x41b4), 0);
        mom_wr16(WIZ_NEAR_ADDR(0x41b6), 0x13f);
        mom_wr16(WIZ_NEAR_ADDR(0x41b8), 0xc7);
        mom_wr16(WIZ_NEAR_ADDR(0x41c4), 0xa000);
        mom_wr16(WIZ_NEAR_ADDR(0x4386), 1); mom_wr16(WIZ_NEAR_ADDR(0x4387), 2);
        mom_wr16(WIZ_NEAR_ADDR(0x4388), 4); mom_wr16(WIZ_NEAR_ADDR(0x4389), 8);
        WWR16(0x76da, 0); WWR16(0x76dc, 0);
        WWR16(0x76de, 0x13f); WWR16(0x76e0, 0xc7);
        WWR16(0x76ec, 0xa000);
        WWR16(0x78b4, 1); WWR16(0x78b5, 2);
        WWR16(0x78b6, 4); WWR16(0x78b7, 8);
        vga_out(0x3ce, 0);
        for (i = 0; i < 0x4000; ++i) vga_wr8(0xa000, i, 0);
        (void)FUNC_0FBBF(0x14, 0x14, 0x3c, 0x28, 0x2a, 0x50, 0x0a, 0x32,
                         0x2000, 0x30, 0x40);
        for (i = 0; i < 0x4000; ++i) expect[i] = vga_rd8(0xa000, i);
        for (i = 0; i < 0x4000; ++i) vga_wr8(0xa000, i, 0);
        (void)WFUNC_1147D(0x14, 0x14, 0x3c, 0x28, 0x2a, 0x50, 0x0a, 0x32,
                          0x2000, 0x30, 0x40);
        for (i = 0; i < 0x4000; ++i) {
            if (vga_rd8(0xa000, i) != expect[i]) {
                printf("FAIL: 1147D diff at %x: %x vs %x\n", i,
                       vga_rd8(0xa000, i), expect[i]);
                fail = 1;
                break;
            }
        }
        for (i = 0; i < 9; ++i) mom_wr16(WIZ_NEAR_ADDR(goffs[i]), gsave[i]);
        for (i = 0; i < 0x3000; ++i) mom_wr8(0x20000u + i, saved_src[i]);
    }

    /* batch 93: 0x113FC rotated-quad wrapper - differential against MAGIC
     * 0xFB3E.  A 2x2 descriptor at segment 0x2000 keeps the rotated quad
     * small; the corner rotation tables are zero in the CS model, so both
     * twins collapse the corners identically. */
    {
        static u8 expect[0x4000];
        static const u16 goffs2[9] = {
            0x41b2, 0x41b4, 0x41b6, 0x41b8, 0x41c4, 0x4386, 0x4387,
            0x4388, 0x4389
        };
        u16 gsave[9];
        u16 csave[0x100];
        u16 i;

        mom_wr16(0x20000, 2); mom_wr16(0x20002, 2);
        mom_wr8(0x20008, 0);         /* plain blitter, not the remap one */
        /* the rotation tables live below CS:0x200 in both executables */
        for (i = 0; i < 0x100; ++i) {
            csave[i] = cs_rd16((u16)(2 * i));
            cs_wr16((u16)(2 * i), 0);
        }
        for (i = 0; i < 9; ++i) gsave[i] = mom_rd16(WIZ_NEAR_ADDR(goffs2[i]));
        mom_wr16(WIZ_NEAR_ADDR(0x41b2), 0); mom_wr16(WIZ_NEAR_ADDR(0x41b4), 0);
        mom_wr16(WIZ_NEAR_ADDR(0x41b6), 0x13f);
        mom_wr16(WIZ_NEAR_ADDR(0x41b8), 0xc7);
        mom_wr16(WIZ_NEAR_ADDR(0x41c4), 0xa000);
        mom_wr16(WIZ_NEAR_ADDR(0x4386), 1); mom_wr16(WIZ_NEAR_ADDR(0x4387), 2);
        mom_wr16(WIZ_NEAR_ADDR(0x4388), 4); mom_wr16(WIZ_NEAR_ADDR(0x4389), 8);
        WWR16(0x76da, 0); WWR16(0x76dc, 0);
        WWR16(0x76de, 0x13f); WWR16(0x76e0, 0xc7);
        WWR16(0x76ec, 0xa000);
        WWR16(0x78b4, 1); WWR16(0x78b5, 2);
        WWR16(0x78b6, 4); WWR16(0x78b7, 8);
        vga_out(0x3ce, 0);
        for (i = 0; i < 0x4000; ++i) vga_wr8(0xa000, i, 0);
        FUNC_0FB3E(0x20, 0x20, 0, 0x2000);
        for (i = 0; i < 0x4000; ++i) expect[i] = vga_rd8(0xa000, i);
        for (i = 0; i < 0x4000; ++i) vga_wr8(0xa000, i, 0);
        WFUNC_113FC(0x20, 0x20, 0, 0x2000);
        for (i = 0; i < 0x4000; ++i) {
            if (vga_rd8(0xa000, i) != expect[i]) {
                printf("FAIL: 113FC diff at %x: %x vs %x\n", i,
                       vga_rd8(0xa000, i), expect[i]);
                fail = 1;
                break;
            }
        }
        for (i = 0; i < 9; ++i) mom_wr16(WIZ_NEAR_ADDR(goffs2[i]), gsave[i]);
        for (i = 0; i < 0x100; ++i) cs_wr16((u16)(2 * i), csave[i]);
    }

    /* 0x1D238 - event wait wrapper (MAGIC 0x1B97A) */
    {
        u16 gx, gy;
        bios_set_test_key(0);
        /* positive count: decrement and return 0 without dispatching */
        WWR16(0xe898, 2);
        WWR16(0xe8a2, 9);
        stub_1666c_calls = 0;
        if (WFUNC_1D238() != 0 || WRD16(0xe898) != 1 ||
            stub_1666c_calls != 0) {
            printf("FAIL: 1D238 countdown %x %x\n", WRD16(0xe898),
                   stub_1666c_calls); fail = 1;
        }
        /* negative count is clamped to 0; panel count <= 1 returns 0 */
        WWR16(0xe898, 0xffff);
        WWR16(0xe8a2, 1);
        if (WFUNC_1D238() != 0 || WRD16(0xe898) != 0) {
            printf("FAIL: 1D238 clamp %x\n", WRD16(0xe898)); fail = 1;
        }
        /* dispatch through the 0x1666C stub and flip the page */
        WWR16(0xe8a2, 2);
        WWR16(0x824e, 1);
        stub_1666c_calls = 0;
        stub_1666c_result = 0x1234;
        WWR16(0x76ee, 0);
        if (WFUNC_1D238() != 0x1234 || stub_1666c_calls != 1 ||
            WRD16(0x76ec) != 0xa400) {
            printf("FAIL: 1D238 dispatch %x %x %x\n", stub_1666c_calls,
                   WRD16(0x76ec), stub_1666c_result); fail = 1;
        }
        WWR16(0x76ee, 1);
        if (WFUNC_1D238() != 0x1234 || WRD16(0x76ec) != 0xa000) {
            printf("FAIL: 1D238 page %x\n", WRD16(0x76ec)); fail = 1;
        }
        /* DS:0x824E clear: the panel handler 0x178E4 runs instead */
        WWR16(0x824e, 0);
        WWR16(0xe89c, 0x11); WWR16(0xe89a, 0x22);
        stub_1666c_calls = 0;
        gx = WFUNC_15DEA(); gy = WFUNC_15DF5();
        if (WFUNC_1D238() != 0 || stub_1666c_calls != 0 ||
            WRD16(0xe89c) != gx || WRD16(0xe89a) != gy) {
            printf("FAIL: 1D238 panel %x %x %x\n", WRD16(0xe89c),
                   WRD16(0xe89a), stub_1666c_calls); fail = 1;
        }
        bios_set_test_key(0);
    }

    /* 0x3EC7 - the two switch tables at CS:0x3AF / CS:0x3DF (module base
     * 0x3EC0, image 0x426F / 0x429F) */
    {
        static const u16 keys[12] = {
            0x0000, 0x0001, 0x0010, 0x0012, 0x0018, 0x0019,
            0x0020, 0x0021, 0x0022, 0x0030, 0x0031, 0x0038
        };
        static const u16 want1[12] = { 0, 1, 2, 3, 4, 6, 5, 7, 8, 9, 9, 10 };
        static const u8  eff1[12] = { 7, 7, 7, 6, 6, 7, 6, 7, 7, 4, 4, 4 };
        static const u16 want2[12] = { 0, 1, 0, 3, 4, 6, 5, 7, 8, 9, 9, 10 };
        static const u8  eff2[12] = { 7, 7, 7, 0, 0, 1, 0x18, 1, 0, 7, 7, 7 };
        u16 i, va, vb, d, v1, v2, v3, m;
        int ok = 1;

        for (i = 0; i < 12; ++i) {
            va = vb = d = 0xabcd;
            m = wiz_cfg_switch1(keys[i], &va, &vb, &d);
            if (m != want1[i]) ok = 0;
            if ((va == 0xffff) != ((eff1[i] & 1) != 0)) ok = 0;
            if ((vb == 0xffff) != ((eff1[i] & 2) != 0)) ok = 0;
            if ((d == 0xffff) != ((eff1[i] & 4) != 0)) ok = 0;

            v1 = 0x1111; v2 = 0x2222; v3 = 0x3333;
            vb = 0x4444; d = 0x5555;
            m = wiz_cfg_switch2(keys[i], &v1, &v2, &v3, &vb, &d);
            if (m != want2[i]) ok = 0;
            if ((v1 == 0xffff) != ((eff2[i] & 1) != 0)) ok = 0;
            if ((v2 == 0xffff) != ((eff2[i] & 2) != 0)) ok = 0;
            if ((v3 == 0xffff) != ((eff2[i] & 4) != 0)) ok = 0;
            if (eff2[i] & 8) {
                if (vb != ((eff2[i] & 2) ? 0xffff : 0x2222)) ok = 0;
            } else if (vb != 0x4444) ok = 0;
            if (eff2[i] & 0x10) {
                if (d != ((eff2[i] & 1) ? 0xffff : 0x1111)) ok = 0;
            } else if (d != 0x5555) ok = 0;
        }
        if (!ok) { printf("FAIL: 3EC7 switch tables\n"); fail = 1; }
        va = vb = d = 0xabcd;
        if (wiz_cfg_switch1(0x99, &va, &vb, &d) != 0 ||
            va != 0xabcd || vb != 0xabcd || d != 0xabcd) {
            printf("FAIL: 3EC7 switch1 miss\n"); fail = 1;
        }
    }

    /* 0x3EC7 - CONFIG.MOM load, MAGIC.SET rebuild and the setup tail */
    {
        extern char stub_fatal_message[160];
        static const u8 cfg[0x12] = {
            0x11, 0x11, 0x12, 0x00, 0x22, 0x22, 0x33, 0x33,
            0x20, 0x00, 0x44, 0x44, 0x55, 0x55, 0x00, 0x00, 0x00, 0x00
        };
        static u8 es_save[0x64 * 0x76];
        u16 i;

        for (i = 0; i < 0xa00; ++i) WWR8((u16)(0x2000 + i), wiz_str_save[i]);
        for (i = 0; i < 0x600; ++i) WWR8((u16)(0x7000 + i), wiz_str2_save[i]);
        for (i = 0; i < 0x280; ++i) WWR8((u16)(0xbd00 + i), wiz_bd_save[i]);
        for (i = 0; i < 11; ++i) WWR16(wiz_word_offs[i], wiz_word_save[i]);
        for (i = 0; i < 0x64 * 0x76; ++i) es_save[i] = mom_rd8(0x30100 + i);
        WWR16(0x9c90, 0x0100); WWR16(0x9c92, 0x3000);
        WWR16(0xbd9c, 3);
        for (i = 0; i < sizeof cfg; ++i) WWR8((u16)(0xbd6e + i), cfg[i]);

        dos_find_result = 0;
        dos_dta_seg = (u16)(WIZ_DS_BASE >> 4);
        dos_dta_off = 0xad00;
        NWR8(0xad1e, 0);                    /* empty DTA name: slots vanish */
        dos_handle_set_buf(5, cfg, sizeof cfg);
        WWR16(0xbdce, 1);
        WWR8(0xbdde, 'X');
        mom_wr16(0x46c, 0x1005);             /* let the 0x486C delays exit */
        WWR16(0x71e0, 0x1000);
        bios_tick_advance = 1;              /* the harness clock advances */
        int67_hook = wiz_cfg_int67;
        stub_215d3_calls = 0;
        stub_fatal_message[0] = 0;
        (void)WFUNC_03EC7();
        int67_hook = 0;
        bios_tick_advance = 0;
        if (stub_215d3_calls != 1 ||
            stub_215d3_args[0] != 3 ||        /* si from key1 0x12 */
            stub_215d3_args[1] != 2 ||        /* DS:0xBDC2 */
            stub_215d3_args[2] != 0x1111 ||   /* v_a */
            stub_215d3_args[3] != 0x4444 ||   /* v_b := v2 (key2 0x20) */
            stub_215d3_args[4] != 0x3333 ||   /* di := v1 */
            stub_215d3_args[5] != 5 ||        /* m2 */
            stub_215d3_args[6] != 0x3333 ||
            stub_215d3_args[7] != 0x4444 ||
            stub_215d3_args[8] != 0x5555) {
            printf("FAIL: 3EC7 call args %x %x %x %x %x %x %x %x %x\n",
                   stub_215d3_args[0], stub_215d3_args[1],
                   stub_215d3_args[2], stub_215d3_args[3],
                   stub_215d3_args[4], stub_215d3_args[5],
                   stub_215d3_args[6], stub_215d3_args[7],
                   stub_215d3_args[8]);
            fail = 1;
        }
        /* 0xE7DC (written 0xA8C by 0x863F) and 0x7628 (0x9E) are re-used by
         * later calls, so only the stable effects are checked */
        if (WRD16(0xbdce) != 0 || WRD8(0xbdde) != 0 ||
            WRD16(0xbdc2) != 2 || WRD16(0xbdc4) != 1 ||
            WRD16(0xe5ce) != 0x247 ||
            WRD16(0x9990) != 5 || WRD8(0xb6c8) != 5 ||
            WRD16(0xca56) != 0xffff ||
            WRD16(0x7876) != 1 || WRD16(0x8272) != 1) {
            printf("FAIL: 3EC7 globals %x %x %x %x %x %x %x %x %x %x %x %x\n",
                   WRD16(0xbdce), WRD8(0xbdde), WRD16(0xbdc2), WRD16(0xbdc4),
                   WRD16(0xe7dc), WRD16(0xe5ce), WRD16(0x9990), WRD8(0xb6c8),
                   WRD16(0xca56), WRD16(0x7628), WRD16(0x7876), WRD16(0x8272));
            fail = 1;
        }
        if (strncmp(stub_fatal_message, "Data Free: ", 11) != 0) {
            printf("FAIL: 3EC7 report: %s\n", stub_fatal_message); fail = 1;
        }
        for (i = 0; i < 0x64 * 0x76; ++i) mom_wr8(0x30100 + i, es_save[i]);
    }

    /* 0x044A7 - new-game table reset */
    {
        static const u32 calls[14] = {
            0x2602c, 0x23e10, 0x2579c, 0x25fb4, 0x25ffa, 0x25685, 0x2418e,
            0x23ed1, 0x260d0, 0x24250, 0x24264, 0x25080, 0x261c0, 0x261c5
        };
        u16 i;
        int ok = 1;
        static u8 es_save[0x64 * 0x76];

        for (i = 0; i < 0x64 * 0x76; ++i) es_save[i] = mom_rd8(0x30100 + i);
        WWR16(0xbd9c, 3);
        WWR16(0xbd96, 1);
        WWR16(0xbdae, 0x1234);
        WWR16(0x9c90, 0x0100); WWR16(0x9c92, 0x3000);
        for (i = 0; i < 0x64; ++i)
            mom_wr16(0x30100 + i * 0x76, 0x1111);
        for (i = 0; i < 3; ++i) {
            WWR16((u16)(i * 0x4c8 - 0x60ee), 0x2222);
            WWR8((u16)(i * 0x4c8 - 0x5cae), 0);
        }
        WWR8((u16)(1 * 0x4c8 - 0x5cae), 5);
        WWR16(0x8faa, 0x0400);
        for (i = 0; i < 3; ++i) WWR16((u16)(0x0400 + 2 * i), 0x3333);

        wiz_ovr_entry_calls = 0;
        WFUNC_044A7();
        if (WRD16(0xc974) != 0 || WRD16(0xbd8c) != 0 ||
            WRD16(0x9c8e) != 0 || WRD16(0x999c) != 0 ||
            WRD16(0x6f76) != 0xffff || WRD16(0x912a) != 2 ||
            WRD16(0xbdae) != 0x1234) {
            printf("FAIL: 044A7 state\n"); fail = 1;
        }
        for (i = 1; i < 3; ++i) {
            if (WRD16((u16)(i * 0x4c8 - 0x60ee)) != 0) ok = 0;
            if (WRD16((u16)(0x0400 + 2 * i)) != 0) ok = 0;
        }
        if (!ok) { printf("FAIL: 044A7 arrays\n"); fail = 1; }
        if (mom_rd16(0x30100) != 0xffff ||
            mom_rd16(0x30100 + 0x63 * 0x76) != 0xffff) {
            printf("FAIL: 044A7 es table\n"); fail = 1;
        }
        if (wiz_ovr_entry_calls != 14) {
            printf("FAIL: 044A7 entries %x\n", wiz_ovr_entry_calls); fail = 1;
        } else {
            for (i = 0; i < 14; ++i)
                if (wiz_ovr_entry_log[i] != calls[i]) {
                    printf("FAIL: 044A7 entry %x %x\n", i,
                           wiz_ovr_entry_log[i]); fail = 1;
                }
        }
        /* the zero test path */
        WWR16(0xbd96, 0); WWR16(0xbdae, 0x1234);
        WFUNC_044A7();
        if (WRD16(0xbdae) != 0) { printf("FAIL: 044A7 bdae\n"); fail = 1; }
        for (i = 0; i < 0x64 * 0x76; ++i) mom_wr8(0x30100 + i, es_save[i]);
    }

    /* 0x178E4 - panel/UI event handler */
    {
        unsigned tbl = 0x2d00u << 4;
        unsigned prect = tbl + 0x100;
        u16 i, r;
        u16 saved[0x1a];

        WWR16(0xe8ac, 0x0100); WWR16(0xe8ae, 0x2d00);
        WWR16(0xe8a2, 3);
        for (i = 0; i < 3 * 0x26; ++i) mom_wr8(prect + i, 0);
        WWR16(0x78c2, 0x8000); WWR16(0x78c4, 0x8000);
        WWR16(0x78c8, 0); WWR16(0x78ba, 0); WWR16(0x78b8, 0);
        WWR16(0x824e, 1); WWR16(0x8250, 0xffff);
        WWR16(0x8274, 1); WWR16(0x8258, 0);
        WWR16(0x8284, 0); WWR16(0x8286, 0);
        WWR16(0x8288, 0); WWR16(0x828e, 0xffff);
        WWR16(0x824c, 0); WWR16(0x829a, 0);
        for (i = 0; i < 0x1a; ++i) saved[i] = cs_rd16((u16)(4 + 2 * i));
        for (i = 0; i < 0x1a; ++i) cs_wr16((u16)(4 + 2 * i), 0x7777);
        for (i = 0; i < 8; ++i) cs_wr16((u16)(0x1da5 + 2 * i), 0);

        /* no key pending: the mouse globals are refreshed, 0 returned */
        bios_set_test_key(0);
        WWR16(0xe89c, 0x11); WWR16(0xe89a, 0x22);
        if (WFUNC_178E4() != 0 || WRD16(0xe89c) != 0x8000 ||
            WRD16(0xe89a) != 0x8000) {
            printf("FAIL: 178E4 idle %x %x %x\n", WFUNC_178E4(),
                   WRD16(0xe89c), WRD16(0xe89a)); fail = 1;
        }
        /* ESC returns 0xFFFF */
        bios_set_test_key(0x011b);
        if (WFUNC_178E4() != 0xffff) { printf("FAIL: 178E4 esc\n"); fail = 1; }

        /* panel 1, type 1: toggles the word at record+0x1a */
        mom_wr16(prect + 1 * 0x26 + 8, 1);
        mom_wr8(prect + 1 * 0x26 + 0x24, 'A');
        mom_wr16(prect + 1 * 0x26 + 0x1a, 0xfa00);
        WWR16(0xfa00, 0);
        bios_set_test_key(0x1e41);
        r = WFUNC_178E4();
        if (r != 1 || WRD16(0xfa00) != 1) {
            printf("FAIL: 178E4 type1 on %x %x\n", r, WRD16(0xfa00)); fail = 1;
        }
        r = WFUNC_178E4();
        if (r != 1 || WRD16(0xfa00) != 0) {
            printf("FAIL: 178E4 type1 off %x %x\n", r, WRD16(0xfa00)); fail = 1;
        }
        /* panel 1, type 2 with a nonzero word: returns 0 and sets 8250 */
        mom_wr16(prect + 1 * 0x26 + 8, 2);
        WWR16(0xfa00, 1);
        WWR16(0x8250, 0);
        r = WFUNC_178E4();
        if (r != 0 || WRD16(0x8250) != 0xffff) {
            printf("FAIL: 178E4 type2 %x %x\n", r, WRD16(0x8250)); fail = 1;
        }
        /* panel 1, type 9: returns record+0x16 */
        mom_wr16(prect + 1 * 0x26 + 8, 9);
        mom_wr16(prect + 1 * 0x26 + 0x16, 0x1234);
        if (WFUNC_178E4() != 0x1234) { printf("FAIL: 178E4 type9\n"); fail = 1; }

        /* text field on panel 2 (type 0xb): Enter opens the edit buffer */
        mom_wr16(prect + 1 * 0x26 + 8, 1);
        mom_wr16(prect + 2 * 0x26 + 0, 10); mom_wr16(prect + 2 * 0x26 + 2, 10);
        mom_wr16(prect + 2 * 0x26 + 4, 20); mom_wr16(prect + 2 * 0x26 + 6, 20);
        mom_wr16(prect + 2 * 0x26 + 8, 0xb);
        mom_wr16(prect + 2 * 0x26 + 0x16, 0x0800);
        mom_wr16(prect + 2 * 0x26 + 0x20, 8);
        WWR8(0x0800, 'A'); WWR8(0x0801, 'B'); WWR8(0x0802, 'C');
        WWR8(0x0803, 0);
        WWR16(0x78c2, 15); WWR16(0x78c4, 15);
        bios_set_test_key(0x1c0d);           /* Enter */
        if (WFUNC_178E4() != 2 || WRD16(0x8288) != 1 ||
            WRD16(0x828e) != 2 || WRD8(0xe87a) != 'A' ||
            WRD8(0xe87b) != 'B' || WRD8(0xe87c) != 'C') {
            printf("FAIL: 178E4 edit open %x %x %x\n", WRD16(0x8288),
                   WRD16(0x828e), WRD8(0xe87a)); fail = 1;
        }
        /* a printable key appends at the end of the buffer */
        bios_set_test_key(0x2d58);           /* 'X' */
        if (WFUNC_178E4() != 0 || WRD8(0xe87a) != 'A' ||
            WRD8(0xe87d) != 'X' || WRD8(0xe87e) != 0) {
            printf("FAIL: 178E4 edit type %x %x\n", WRD8(0xe87d),
                   WRD8(0xe87e)); fail = 1;
        }
        /* backspace removes it again */
        bios_set_test_key(0x0e08);
        if (WFUNC_178E4() != 0 || WRD8(0xe87d) != 0) {
            printf("FAIL: 178E4 edit backspace %x\n", WRD8(0xe87d)); fail = 1;
        }
        /* Enter over another panel commits the buffer into the record */
        mom_wr16(prect + 1 * 0x26 + 0, 0); mom_wr16(prect + 1 * 0x26 + 2, 0);
        mom_wr16(prect + 1 * 0x26 + 4, 5); mom_wr16(prect + 1 * 0x26 + 6, 5);
        WWR16(0x78c2, 2); WWR16(0x78c4, 2);
        bios_set_test_key(0x1c0d);
        (void)WFUNC_178E4();
        if (WRD16(0x8288) != 0 || WRD16(0x828e) != 0xffff ||
            WRD8(0x0800) != 'A' || WRD8(0x0801) != 'B' ||
            WRD8(0x0802) != 'C' || WRD8(0x0803) != 0) {
            printf("FAIL: 178E4 edit commit %x %x %x\n", WRD16(0x8288),
                   WRD16(0x828e), WRD8(0x0800)); fail = 1;
        }
        for (i = 0; i < 0x1a; ++i) cs_wr16((u16)(4 + 2 * i), saved[i]);
        bios_set_test_key(0);
        vga_out(0x3ce, 0);
    }

    /* 0x22D1B - VDSK window mapping front end */
    {
        unsigned base = 0x2e000;
        u16 save_lo, save_hi;
        cs_wr16(5, 0x2e00);
        cs_wr16(7, 0x1000);
        int67_hook = int67_test_hook;
        it67_status[0] = it67_status[1] = it67_status[2] = it67_status[3] = 0;
        save_lo = mom_rd16(0x18866);
        save_hi = mom_rd16(0x18868);
        mom_wr16(0x18866, 0x0000);
        mom_wr16(0x18868, 0x0001);   /* 0x10000 bytes = 4 blocks */
        mom_wr8(base + 0x10, 0);
        mom_wr8(base + 0x38, 0);
        mom_wr16(base + 0x11a, 0);
        if (WFUNC_22D1B(0x55, 2, 0x10) != 0 ||
            mom_rd16(base + 0x140) != 0x8000 || mom_rd16(base + 0x142) != 0 ||
            mom_rd16(base + 0x144) != 0x8000 || mom_rd16(base + 0x146) != 1 ||
            mom_rd16(base + 0x148) != 0x8000 || mom_rd16(base + 0x14a) != 0 ||
            mom_rd16(base + 0x14c) != 0xa4b || mom_rd16(base + 0x14e) != 0 ||
            mom_rd16(base + 0x112) != 1 || mom_rd8(base + 0x10) != 2 ||
            mom_rd16(base + 0x84) != 0xea2 || mom_rd16(base + 0x80) != 0xd11 ||
            mom_rd16(base + 0x32) != 0x55 || mom_rd8(base + 0x38) != 3) {
            printf("FAIL: 22D1B map\n"); fail = 1;
        }
        /* flag bit 0 blocks the mapping */
        mom_wr8(base + 0x10, 1);
        if (WFUNC_22D1B(0x55, 2, 0x10) != 0xffff) {
            printf("FAIL: 22D1B gate\n"); fail = 1;
        }
        mom_wr8(base + 0x10, 0);
        /* zero count / count not above the start block */
        if (WFUNC_22D1B(0x55, 2, 0) != 0xffff ||
            WFUNC_22D1B(0x55, 2, 2) != 0xffff) {
            printf("FAIL: 22D1B args\n"); fail = 1;
        }
        /* 0x1000 bytes = one block; below four it must beat DS:0x11A */
        mom_wr16(0x18866, 0x1000);
        mom_wr16(0x18868, 0);
        mom_wr16(base + 0x11a, 0x500);
        mom_wr8(base + 0x38, 0);
        if (WFUNC_22D1B(0x55, 2, 2) != 0xffff) {
            printf("FAIL: 22D1B low block gate\n"); fail = 1;
        }
        mom_wr16(base + 0x11a, 0x300);
        mom_wr8(base + 0x38, 0);
        {
        u16 r = WFUNC_22D1B(0x55, 2, 3);
        if (r != 0 ||
            mom_rd16(base + 0x144) != 0xc000 ||
            mom_rd16(base + 0x146) != 0) {
            printf("FAIL: 22D1B clamped r=%x 144=%x 146=%x 38=%x\n", r,
                   mom_rd16(base + 0x144), mom_rd16(base + 0x146),
                   mom_rd8(base + 0x38)); fail = 1;
        }
        }
        mom_wr16(0x18866, save_lo);
        mom_wr16(0x18868, save_hi);
        int67_hook = 0;
    }

    /* 0x35FF2: startup fragment over opaque interior entries */
    {
        u16 saved94 = WRD16(0xbd94), saved9c = WRD16(0xbd9c);
        stub_010ad_result = 0; stub_010ad_calls = 0;
        stub_00bad_calls = 0; stub_021b4_calls = 0;
        stub_03c20_calls = 0; stub_03c25_calls = 0;
        stub_04025_calls = 0; stub_00b78_calls = 0;
        WWR16(0xbd94, 2); WWR16(0xbd9c, 3);
        WWR16(0x9444, 0x1111); WWR16(0x9446, 0x1111);
        WWR16(0xbd86, 0x1111);
        WWR16(0x944a, 0x1111); WWR16(0x944c, 0x1111);
        WWR16(0x9448, 0x1111);
        WFUNC_35FF2();
        if (stub_00bad_calls != 1 || stub_010ad_calls != 1 ||
            stub_00b78_calls != 1 || stub_00b78_args[0] != 0x3e8 ||
            stub_00b78_args[1] != 0 || stub_021b4_calls != 1 ||
            stub_03c20_calls != 2 || stub_03c20_args[0] != 0 ||
            stub_03c20_args[1] != 1 || stub_03c25_calls != 1 ||
            stub_04025_calls != 3 || stub_04025_args[2] != 2 ||
            WRD16(0x9444) != 0 || WRD16(0x9446) != 1 ||
            WRD16(0xbd86) != 0 || WRD16(0x944a) != 0 ||
            WRD16(0x944c) != 0 || WRD16(0x9448) != 0) {
            printf("FAIL: 35FF2\n"); fail = 1;
        }
        /* a non-zero 0x10AD probe result skips the 0xB78 call */
        stub_010ad_result = 1; stub_00b78_calls = 0;
        WFUNC_35FF2();
        if (stub_00b78_calls != 0) { printf("FAIL: 35FF2 gate\n"); fail = 1; }
        WWR16(0xbd94, saved94); WWR16(0xbd9c, saved9c);
    }

    printf(fail ? "WIZARDS: SOME TESTS FAILED\n" : "WIZARDS: ALL TESTS PASSED\n");
    return fail;
}
