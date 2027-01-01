/* Master of Magic - decompilation support header.
 *
 * Memory model
 * ------------
 * The original is a Borland C++ 3.1 large-model 16-bit DOS program.  We keep
 * all addresses in a "relative linear" space: rel = segment * 16 + offset,
 * i.e. the value the DOS loader would add the load segment to.
 *
 * Two address kinds appear in the disassembly:
 *   - far pointers: segment:offset -> rel = seg*16 + off  (code + far data)
 *   - near pointers: DS:offset     -> rel = DS_BASE + off
 *
 * DS_BASE was recovered from the program entry (MAGIC.EXE rel 0x0):
 *     mov dx, 0x21d1 ; ... ; mov ds, dx
 * The immediate 0x21d1 is a relocation whose stored value is a *relative*
 * segment.  Cross-check: near pointer 0x2880 passed to fatal_error resolves to
 * image offset 0x21d10 + 0x2880 = 0x24590, the "Thank you for playing..."
 * string.  Hence DS_BASE == 0x21d10 for MAGIC.EXE.
 */
#ifndef MOM_H
#define MOM_H

#include <stdint.h>

typedef uint8_t  u8;
typedef int8_t   s8;
typedef uint16_t u16;
typedef int16_t  s16;
typedef uint32_t u32;
typedef int32_t  s32;

/* Load-image geometry.  One image buffer is kept and the active executable's
 * geometry is switched, so the same reconstructions can be validated against
 * MAGIC.EXE and WIZARDS.EXE (see mom_select_context). */
#define MOM_IMAGE_MAX    0x100000u  /* 1MB flat image + scratch (WIZARDS load is 0x37f80) */
#define MAGIC_IMAGE_SIZE 0x2efe0u
#define MAGIC_DS_BASE    0x21d10u   /* MAGIC.EXE data segment (rel) */
#define WIZ_IMAGE_SIZE   0x37f80u
#define WIZ_DS_BASE      0x26aa0u   /* WIZARDS.EXE data segment (rel) */
extern unsigned mom_ds_base;        /* active DS base (a flat address) */
extern unsigned mom_image_size;     /* active load-image size */
#define MOM_IMAGE_SIZE mom_image_size
#define DS_BASE         mom_ds_base
#define NEAR_ADDR(off) ((unsigned)(DS_BASE + (u16)(off)))

/* The loaded image, in relative-linear address space. */
extern u8 mom_image[MOM_IMAGE_MAX];
void mom_select_context(unsigned image_size, unsigned ds_base);

u8  mom_rd8(unsigned addr);
u16 mom_rd16(unsigned addr);
void mom_wr8(unsigned addr, u8 v);
void mom_wr16(unsigned addr, u16 v);

/* Near (DS-relative) helpers */
#define NRD8(off)  mom_rd8(NEAR_ADDR(off))
#define NWR8(off,v) mom_wr8(NEAR_ADDR(off), (u8)(v))
#define NRD16(off) mom_rd16(NEAR_ADDR(off))
#define NWR16(off,v) mom_wr16(NEAR_ADDR(off), (u16)(v))

/* DOS service shims (placeholders until the DOS layer is reconstructed) */
u16 mom_dos_write(u16 handle, u16 off, u16 len);
u16 mom_dos_ioctl(u16 handle);
u16 dos_get_version(void);        /* int 21h/30h -> AX */
u16 psp_word(u16 off);            /* word from the PSP segment */
u16 dos_alloc_paras(u16 n);       /* int 21h/48h */
extern u16 dos_alloc_paras_result;          /* host shim result (0 = fail) */
u16 dos_unlink_shim(u16 path_off);          /* int 21h/41h: 0 or error code */
extern u16 dos_unlink_path, dos_unlink_error;
int  dos_free_mem(u16 seg);       /* int 21h/49h */
int  dos_resize_mem(u16 seg, u16 paras); /* int 21h/4ah */
extern int dos_resize_result;               /* host shim result */
void dos_set_strategy(u16 mode);  /* int 21h/5801h */
int  dos_ems_pages(u16 n);        /* int 21h/67h */
void bios_get_time(u16 *cx, u16 *dx);    /* int 1ah/00h */

/* --- far pointer peek/poke family --- */
u8  FUNC_04705(u16 seg, u16 off);             /* 0x4705 - peekb */
u16 FUNC_04719(u16 seg, u16 off);             /* 0x4719 - peekw */
u32 FUNC_0472B(u16 seg, u16 off);             /* 0x472b - peekdw */
void FUNC_04744(u16 seg, u16 off, u8 val);    /* 0x4744 - pokeb */
void FUNC_04759(u16 seg, u16 off, u16 val);   /* 0x4759 - pokew */
void FUNC_0476E(u16 seg, u16 off, u32 val);   /* 0x476e - pokedw */

/* --- 32-bit (DX:AX) arithmetic --- */
u32 FUNC_005FE(u32 a, u32 b);                 /* 0x05fe - long multiply (low 32 bits) */
u32 FUNC_00ABB(u32 a, u32 b);                 /* 0x0abb - long multiply (low 32 bits, alt) */
u32 FUNC_006DF(u32 v, u8 cl);                 /* 0x06df - near-call adapter for 0x6e2 */
u32 FUNC_00721(u16 ax, u16 dx, u16 bx, u16 cx); /* 0x721 - packed far-pointer add */
/* 0x64e: flags = 0 unsigned div, 1 signed div, 2 unsigned mod, 3 signed mod;
 * thunks: 0x634 sets flags=0, 0x643 sets flags=2, 0x648 sets flags=3. */
u32 FUNC_0064E(u32 dividend, u32 divisor, u16 flags);
u32 FUNC_00634(u32 dividend, u32 divisor);    /* 0x634 - unsigned ldiv */
u32 FUNC_00643(u32 dividend, u32 divisor);    /* 0x643 - unsigned lmod */
u32 FUNC_006E2(u32 v, u8 cl);                 /* 0x06e2 - long << */
u32 FUNC_00703(u32 v, u8 cl);                 /* 0x0703 - long >> */

/* --- mouse / keyboard state --- */
u16 FUNC_1452C(void);                         /* 0x1452c - get mouse X */
u16 FUNC_14537(void);                         /* 0x14537 - get mouse Y */
void FUNC_14542(u16 x, u16 y);                /* 0x14542 - set mouse position */
void FUNC_1456D(u16 x, u16 y);                /* 0x1456d - BIOS mouse set */
void FUNC_1426E(void);                        /* 0x1426e - kbd state save */
void FUNC_14286(void);                        /* 0x14286 - kbd state restore */
u16 FUNC_142AD(void);                         /* 0x142ad - check for key */

/* --- graphics / UI helpers --- */
u16 FUNC_0AF46(u16 text);                     /* 0xaf46 - text width in font */
void FUNC_13F3E(u16 count, u16 table);        /* 0x13f3e - set hit-test table */
void FUNC_13F82(u16 x, u16 y);                /* 0x13f82 - region hit test */
u16 FUNC_13FDC(void);                         /* 0x13fdc - current region */
u16 FUNC_13FE7(void);                         /* 0x13fe7 - hovered region id */
u16 FUNC_0E4CC(void);                         /* 0xe4cc - video page segment */
u16 FUNC_0E4E2(void);                         /* 0xe4e2 - is default page? */
void FUNC_0E4F1(void);                        /* 0xe4f1 - flip video page */

/* VGA I/O shims */
void vga_out(u16 port, u8 val);
u8  vga_in(u16 port);
void FUNC_03FDF(void);                        /* 0x3fdf - vertical retrace wait */

/* BIOS shims */
void bios_get_cursor(void);                   /* int 10h/AH=3 */
u16  bios_get_key_extended(void);             /* int 16h/AH=10h */
u16  bios_key_check(void);                   /* int 16h/AH=11h (non-consuming) */
void bios_set_test_key(u16 k);                /* test-hook for the shim */

/* more recovered helpers */
void FUNC_045DE(void);                        /* 0x45de - read cursor */
void FUNC_04658(void);                        /* 0x4658 - no-op */
void FUNC_04611(u16 str);                      /* 0x4611 - append CRLFCRLF$ + print */
void FUNC_04661(void);                        /* 0x4661 - no-op */
u16  FUNC_0DFE9(void);                        /* 0xdfe9 - get flag */
void FUNC_0DFDE(void);                        /* 0xdfde - set flag */
u16  FUNC_14583(void);                        /* 0x14583 - DS:439e */
u16  FUNC_1458E(void);                        /* 0x1458e - DS:43a0 */
u16  FUNC_14599(void);                        /* 0x14599 - DS:43a2 */
u16  FUNC_145A4(void);                        /* 0x145a4 - get/clear DS:439c */
u16  FUNC_145B5(void);                        /* 0x145b5 - get/clear DS:43a4 */
void FUNC_145C6(u16 a, u16 b);                 /* 0x145c6 - set mouse/event state */
void FUNC_145E4(u16 a, u16 b, u16 c);          /* 0x145e4 - set mouse/event state */
void FUNC_140CE(void);                         /* 0x140ce - set DS:4392 */
u16  FUNC_142CD(void);                        /* 0x142cd - scancode mapper */
u16  FUNC_0E4BA(void);                        /* 0xe4ba - video page seg (alt) */
void FUNC_04787(void);                        /* 0x4787 - copy 3d54 -> 948e */
void FUNC_04792(void);                        /* 0x4792 - copy 948e -> 3d54 */
u16  FUNC_047AE(u16 v);                       /* 0x47ae - set viewport globals */
u16  FUNC_047E5(u16 n);                       /* 0x47e5 - reserve viewport scratch */
void FUNC_04821(u16 v);                       /* 0x4821 - viewport setup */
extern u16 stub_4821_arg, stub_4821_calls;

/* DOS layer shims for the file wrappers */
u16 dos_open_shim(u16 name_off);              /* AX=3d00h -> handle or 0 */
u16 dos_create_shim(u16 name_off);            /* AH=3c00h */
u16 dos_open_rw_shim(u16 name_off);           /* AX=3d02h */
extern u16 dos_open_mode;
u16 dos_get_cwd_shim(u16 drive, u16 buf_off);  /* AH=47h */
void bios_font_shim(u16 ax, u16 bx, u16 cx, u16 dx); /* INT 10h */
extern u16 bios_int10_regs[4];       /* INT 10h register model */
extern u16 bios_int10_ret[4];
void bios_int10_shim(u16 ax, u16 bx, u16 cx, u16 dx); /* INT 10h */
extern u16 bios_font_args[4];
extern u16 dos_cwd_drive, dos_cwd_buf;
u16 dos_findfirst_shim(u16 pattern);          /* INT 21h AH=4eh */
u16 dos_findnext_shim(void);                  /* INT 21h AH=4fh */
/* INT 21h AH=43h file attributes (host model) */
extern u16 dos_attr_path, dos_file_attr, dos_attr_error;
u16 dos_get_file_attr_shim(u16 path_off, u16 *attr);
u16 dos_set_file_attr_shim(u16 path_off, u16 attr);
void dos_get_dta_shim(u16 *seg, u16 *off);    /* INT 21h AH=2fh */
void dos_set_dta_shim(u16 seg, u16 off);      /* INT 21h AH=1ah */
extern u16 dos_dta_seg, dos_dta_off;
extern u16 dos_find_result;
extern u16 bios_tick_advance;                  /* test clock for tick waits */
u16 ems_handle_pages_shim(u16 handle);        /* INT 67h AH=43h */
u16 ems_name_handle_shim(u16 handle, u16 name_off); /* INT 67h AX=5301h */
extern u8 ems_handle_name[8];                       /* AX=5300h name result */
u16 ems_get_name_shim(u16 handle, u16 buf_off);
extern u16 ems_handle_pages;
extern u16 ems_named_handle, ems_named_name;
u16 ems_handle_pages_4c_shim(u16 handle);      /* INT 67h AH=4ch */
extern u16 ems_handle_pages_4c;
/* INT 67h AH=42h/4Bh page counts: AH status (0 = ok), pages through ptr */
u16 ems_total_pages_shim(u16 *pages);
u16 ems_free_pages_shim(u16 *pages);
extern u16 ems_total_pages, ems_free_pages, ems_error_ah;
u16 FUNC_061D0(void);                         /* 0x61d0 - EMS free pages */
u16 FUNC_061EC(void);                         /* 0x61ec - EMS total pages */
u16 FUNC_14CB0(void);                         /* 0x14cb0 - table scan for 0xffff */
u16 FUNC_01D63(u16 path_off, u16 mode, u16 attr); /* 0x1d63 - DOS attribute call */
void FUNC_148B0(void);                        /* 0x148b0 - queue table backup */
void FUNC_0D595(u16 dst_seg);                  /* 0xd595 - save Mode X screen */
void bios_int66_shim(u16 ax, u16 bx, u16 dx); /* INT 66h */
extern u16 bios_int66_ax, bios_int66_bx, bios_int66_dx;
extern u16 bios_int66_si;                     /* DS:SI parameter block */
extern u16 bios_int66_ret;                    /* host-supplied AX result */
u16 bios_int66_call_shim(u16 ax, u16 bx, u16 dx);
extern u16 dos_find_pattern;
u16 dos_close_shim(u16 handle);               /* AH=3eh */
u16 dos_read_shim(u16 handle, u16 seg, u16 count); /* AH=3fh: nonzero = ok */
u16 dos_read_far_shim(u16 handle, u16 seg, u16 off, u16 count); /* AH=3fh into seg:off */
u16 dos_seek_shim(u16 handle, u16 origin, u32 offset); /* AX=4200h: ok */
u32 bios_mem_size_shim(void);                 /* words at 40:6c / 40:6e */
u32 bios_tick32(void);                        /* BDA tick counter */
void bios_tick_set(u32 v);
u8 bios_data_rd8(u16 off);                    /* BDA byte at 40:off */
void bios_data_wr8(u16 off, u8 v);

/* Host-side DOS handle backing for stdio tests */
void dos_handle_set_buf(u16 handle, const u8 *data, u16 len);
void dos_handle_set_writable(u16 handle, u8 *out, u16 cap);
u16  dos_handle_read(u16 handle, u16 dst_near, u16 count);
u16  dos_handle_write(u16 handle, u16 src_near, u16 count);
u32  dos_handle_tell(u16 handle);

/* file I/O wrappers (0x4exx cluster) */
u16 FUNC_004A9(u16 path_off, u16 out_off);     /* 0x4a9 - get file attributes */
u16 FUNC_004C6(u16 path_off, u16 attr);        /* 0x4c6 - set file attributes */
u16 FUNC_04E12(u16 name_off);                 /* 0x4e12 - open read-only */
u16 FUNC_04E32(u16 handle);                   /* 0x4e32 - close */
u16 FUNC_04E46(u16 off_lo, u16 off_hi, u16 handle); /* 0x4e46 - seek from start */
u16 FUNC_04E98(u16 buf_seg, u16 count, u16 handle); /* 0x4e98 - read */
u16 FUNC_04EC5(u16 buf_off, u16 count, u16 handle); /* 0x4ec5 - DOS read */
u16 FUNC_04EED(u16 dst_off, u16 dst_seg, u16 src_off, u16 src_seg);
                                              /* 0x4eed - far strcpy */
u16 FUNC_046DE(u16 seg);                      /* 0x46de - signature check */
void FUNC_03F22(void);                        /* 0x3f22 - cache BIOS mem size */
void FUNC_06168(void);                        /* 0x6168 - close global handle */
u32 FUNC_04BFC(u16 v);                        /* 0x4bfc - far pointer 0:v */
void FUNC_14A74(u16 x, u16 y);                /* 0x14a74 - guarded cursor draw */
void FUNC_14A9A(u16 x, u16 y);                /* 0x14a9a - guarded cursor alt */
void FUNC_14AC0(u16 x, u16 y, u16 sprite);    /* 0x14ac0 - cursor draw */
void FUNC_14B91(u16 x, u16 y, u16 sprite);    /* 0x14b91 - cursor draw (alt page) */
u16  FUNC_024FA(u16 fp);                      /* 0x24fa - buffered getc */
u16  FUNC_02417(u16 dst, u16 size, u16 count, u16 fp); /* 0x2417 - fwrite elements */
u16  FUNC_01E16(u16 fd);                      /* 0x1e16 - EOF/seek probe */
u16  FUNC_01F8F(void);                        /* 0x1f8f - flush all FILEs */
u16  FUNC_01F0E(u16 fp);                      /* 0x1f0e - flush one FILE */
u16  FUNC_00AF3(u16 handle, u16 buf, u16 count); /* 0xaf3 - low-level DOS read */
u16  FUNC_02B71(u16 fd, u16 buf, u16 count);  /* 0x2b71 - read with text translation */
void FUNC_02463(void);                        /* 0x2463 - flushall */
u16  FUNC_0248C(u16 fp);                      /* 0x248c - refill file buffer */
u16  FUNC_024E5(u16 ptr);                     /* 0x24e5 - inc+getc */
u16  FUNC_02169(u16 fp, u16 count, u16 buf);   /* 0x2169 - buffered FILE read core */
u16  FUNC_02240(u16 a6, u16 a8, u16 aA, u16 aC); /* 0x2240 - fread front end */
u16  FUNC_03041(u16 handle, u16 buf, u16 count); /* 0x3041 - write (text translate) */
u16  FUNC_0314F(u16 handle, u16 buf, u16 count); /* 0x314f - low-level DOS write */
void vga_mode13h_init(void);                  /* 0x8664 */
#define FUNC_08664 vga_mode13h_init

void vga_fill_rect_planar(u16 left, u16 top, u16 right, u16 bottom, u16 color); /* 0x86bc */
#define FUNC_086BC vga_fill_rect_planar

u16 FUNC_04BC9(u16 seg);                                /* 0x4bc9 - width helper */
u32 FUNC_0155E(u16 block_seg, u16 size);            /* 0x155e - EMS heap split */
u16 FUNC_01758(u16 a4, u16 a6);                        /* 0x1758 - allocate EMS block */
u16 FUNC_017CE(u16 lo, u16 hi);                         /* 0x17ce - bounded EMS block allocate */
u32 FUNC_0180D(u16 a4, u16 a6);                        /* 0x180d - reserve EMS space */
u32 FUNC_014A0(u16 size);                             /* 0x14a0 - EMS heap init */
u32 FUNC_01504(u16 size);                             /* 0x1504 - EMS heap alloc */
u32 FUNC_01581(u16 size_lo, u16 size_hi);              /* 0x1581 - EMS heap malloc */
u16 FUNC_0490A(u16 size);                             /* 0x490a - EMS alloc wrapper */
u16 FUNC_04954(u16 size);                             /* 0x4954 - EMS alloc wrapper (dup) */
extern u16 ems_heap_base;
extern u16 ems_heap_cur;
u16 FUNC_01CEA(u16 seg, u16 paras);                    /* 0x1cea - DOS resize */
void FUNC_01417(u16 seg);                              /* 0x1417 - heap list unlink */
void FUNC_01440(u16 seg);                              /* 0x1440 - heap list insert */
extern u16 ems_heap_head;                             /* heap list head (CS:133b) */
u16 FUNC_17A2B(void);                                  /* 0x17a2b - panel hit test */
void FUNC_19731(u16 x, u16 y, u16 arg3, u16 seg, u16 title_ptr, u16 arg6); /* 0x19731 */
u16 FUNC_198BB(u16 x, u16 y, u16 arg3, u16 seg, u16 title_ptr, u16 arg6);  /* 0x198bb */
u16 FUNC_198FA(u16 a6, u16 a8, u16 aa, u16 ac, u16 ae, u16 a10, u16 a12); /* 0x198fa - panel type 1 */
u16 FUNC_1994E(u16 a6, u16 a8, u16 aa, u16 ac, u16 ae, u16 a10, u16 a12); /* 0x1994e - panel type 2 */
u16 FUNC_199A2(u16 a6, u16 a8, u16 aa, u16 ac, u16 ae, u16 a10, u16 a12, u16 a14); /* 0x199a2 - panel type 3 */
u16 FUNC_11C86(u16 seg);                               /* 0x11c86 */
void FUNC_11D16(u16 seg);                              /* 0x11d16 - pokeb(seg,8,1) */
void FUNC_0A5D5(u16 a6, u16 a8, u16 aa, u16 ac);       /* 0xa5d5 */
u16 FUNC_0A525(u16 a6, u16 a8, u16 aa);                /* 0xa525 - scratch far strcpy */
u16 FUNC_0A542(void);                                  /* 0xa542 - byte 0x44 minus word 0x10 */
void FUNC_0A5F1(u16 a6, u16 a8, u16 aa, u16 ac, u16 ae);  /* 0xa5f1 */
u16 FUNC_037EA(void);                                  /* 0x37ea - load-game menu */
void FUNC_03CBA(void);                                 /* 0x3cba - load-game menu draw */
void FUNC_218CF(void);                                 /* 0x218cf - driver hook */
void FUNC_218DE(void);                                 /* 0x218de - driver hook */
void FUNC_218CA(u16 v);                               /* 0x218ca - driver area entry */
void FUNC_218D4(void);                                 /* 0x218d4 - driver area entry */
void FUNC_21844(void);                                 /* 0x21844 - driver hook */
void FUNC_21CD0(void);                                 /* 0x21cd0 - driver hook */
u16 FUNC_1669B(u16 out);                                /* 0x1669b - key to panel mapping */
void FUNC_0BE7A(u16 a6, u16 a8, u16 a10);              /* 0xbe7a */
u16 FUNC_17AFB(void);                                 /* 0x17afb - region under mouse */
void FUNC_0FA6E(u16 a6, u16 a8);                       /* 0xfa6e */
void FUNC_0F655(u16 a6, u16 a8, u16 aa);               /* 0xf655 */
u16 FUNC_19A0B(u16 a6, u16 a8, u16 aa, u16 ac, u16 ae, u16 a10); /* 0x19a0b */
u16 FUNC_19D8F(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12, u16 a14, u16 a16); /* 0x19d8f - panel record */
u16 FUNC_19C99(u16 a6, u16 a8);                        /* 0x19c99 */
void FUNC_17913(u16 a6);                               /* 0x17913 */
extern u16 stub_a5f1_args[5];
/* load-game menu callee recorders (stubs.c) */
extern u16 stub_fa6e_args[2], stub_fa6e_calls;
extern u16 stub_f655_args[3], stub_f655_calls;
extern u16 stub_19a0b_args[6], stub_19a0b_calls, stub_19a0b_base;
extern u16 stub_19c99_args[2], stub_19c99_calls, stub_19c99_base;
u16 FUNC_0622C(u16 handle, u16 name_off);             /* 0x622c - name EMS handle */
u16 FUNC_06208(u16 handle);                          /* 0x6208 - EMS handle pages */
u16 FUNC_07766(u16 a6, u16 name, u16 mode);           /* 0x7766 - register resource */
void FUNC_06437(void);                                 /* 0x6437 - EMS driver resource init */
void FUNC_07E64(u16 template_id);                      /* 0x7e64 - UI palette/template init */
void FUNC_07E0A(u16 mode, u16 a8, u16 aA, u16 aC);     /* 0x7e0a - set up UI + input mode */
u16 FUNC_1FD15(u16 a6, u16 a8, ...);                   /* 0x1fd15 - driver record setup */
u16 FUNC_07146(u16 name, u16 entry, u16 block, u16 mode, u16 offset,
               u16 length, u16 elem_size);             /* 0x7146 - load LBX entry */
void FUNC_1F395(u16 bx_arg, u16 dx_arg);               /* 0x1f395 - INT 66h */
void FUNC_0EEB8(u16 width, u16 height, u16 seg);       /* 0xeeb8 - init bitmap */
u16 open_data_file(u16 path_off, u16 mode);            /* 0x607d - open by mode string */
#define FUNC_0607D open_data_file
u16 FUNC_0281B(u16 name_off, u16 flags);             /* 0x281b - _open */
u16 FUNC_02698(u16 name_off, u16 attrib);            /* 0x2698 - _creat */
u16 FUNC_026C3(u16 path, u16 flags, u16 mode);        /* 0x26c3 - open/create front end */
u16 FUNC_0418C(u16 pattern, u16 out_name);           /* 0x418c - file search */
u16 FUNC_00B20(u16 dst, u16 src);                     /* 0xb20 - uppercase copy */
u16 FUNC_002D6(u16 arg1, u16 arg2);                  /* 0x2d6 - register callback */
u16 FUNC_02D17(u16 len, u16 src, u16 dst);            /* 0x2d17 - bounded copy */
u16 FUNC_02D56(u16 ptr);                              /* 0x2d56 - empty name test */
u16 FUNC_02DAD(u16 path, u16 drive, u16 dir, u16 name, u16 ext); /* 0x2dad - split path */
u16 FUNC_00B46(u16 buf_off, u16 drive);                /* 0xb46 - get current dir */
u16 FUNC_004E1(u16 pattern, u16 attr, u16 dta_off);      /* 0x4e1 - find first with DTA */
u16 FUNC_00B5F(u16 flags, u16 name, u16 ext, u16 path, u16 drive_str, u16 out); /* 0xb5f - full path */
void FUNC_062B8(u16 dst_off, u16 dst_seg, u16 ems_off_lo, u16 ems_off_hi,
                u16 count, u16 handle);                 /* 0x62b8 - EMS read */
u16 FUNC_0D6D9(u16 x1, u16 y1, u16 x2, u16 y2);        /* 0xd6d9 - octagonal distance */
u16 FUNC_0D724(u16 x1, u16 y1, u16 x2, u16 y2, u16 off); /* 0xd724 - clipped span */
void FUNC_0E768(u16 src_seg);                           /* 0xe768 - fill 4 planes */
void FUNC_0C4F4(void);                                   /* 0xc4f4 - commit palette */
void FUNC_0C8D5(u16 index, u16 r, u16 g, u16 b, u16 intensity); /* 0xc8d5 - build remap table */
void FUNC_0C840(u16 start, u16 count, u16 phase);         /* 0xc840 - ping-pong palette rotate */
void FUNC_0C37B(u16 a6, u16 a8);                          /* 0xc37b - scroll step with clamp */
void FUNC_0CBE3(void);                                    /* 0xcbe3 - clear both video pages */
void FUNC_0C638(u16 percent, u16 r_delta, u16 g_delta, u16 b_delta); /* 0xc638 - palette fade */
void FUNC_0C40F(u16 base, u16 count, u16 r0, u16 g0, u16 b0,
                u16 r1, u16 g1, u16 b1);                  /* 0xc40f - RGB ramp over palette */
void FUNC_0E04D(u16 dst_seg, u16 x0, u16 y0, u16 x1, u16 y1); /* 0xe04d - planar rect copy */
void FUNC_0DFF3(u16 x0, u16 y0, u16 x1, u16 y1, u16 dst_seg); /* 0xdff3 - capture rect to bitmap */
void FUNC_0BF5C(void);                                   /* 0xbf5c - rebuild base remap entry */void FUNC_0BF79(void);                                   /* 0xbf79 - rebuild all remap entries */
void FUNC_0BFF7(u16 a6, u16 a8);                         /* 0xbff7 - rebuild remap range */
void FUNC_0DF5A(u16 block, u16 data_off);               /* 0xdf5a - BIOS font load */
void FUNC_0DF83(u16 row, u16 dst);                     /* 0xdf83 - read scanline */
void FUNC_0AE41(u16 glyph, u16 x, u16 width, u16 vseg); /* 0xae41 - glyph blit */
void FUNC_0AEBF(u16 glyph, u16 x, u16 width, u16 vseg); /* 0xaebf - glyph blit opaque */
u16  FUNC_0ACAA(u16 x, u16 y, u16 ch);                  /* 0xacaa - draw char */
void FUNC_0AFEF(u16 glyph, u16 x, u16 yoff, u16 width, u16 height, u16 vseg); /* 0xafef */
void FUNC_0AF9B(u16 x, u16 y, u16 ch_index, u16 xoff, u16 width, u16 yoff, u16 height); /* 0xaf9b */
u16  FUNC_0A3AF(u16 x, u16 y, u16 ch);                  /* 0xa3af - clipped char */
u16  FUNC_0A296(u16 x, u16 y, u16 str, u16 color);      /* 0xa296 - draw string */
u16  FUNC_09B49(u16 x, u16 y, u16 str, u16 flag, u16 width); /* 0x9b49 - justified word wrap */
u16  FUNC_0A7FF(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10); /* 0xa7ff - justified string draw */
u16  FUNC_0AD1E(u16 x, u16 y, u16 ch);                   /* 0xad1e - draw char (opaque) */
u16  FUNC_0A0DC(u16 x, u16 y, u16 str);                 /* 0xa0dc - styled decoration */
void FUNC_09F94(u16 x, u16 y, u16 str);                 /* 0x9f94 - framed message */
u16 FUNC_09DD1(u16 x, u16 y, s16 value, u16 str);       /* 0x9dd1 - framed message + number */
void FUNC_07F2C(u16 x0, u16 y0, u16 x1, u16 y1);        /* 0x7f2c - set clip rect */
u16 FUNC_07FA0(u16 x0, u16 y0, u16 x1, u16 y1, u16 color); /* 0x7fa0 - clipped fill */
u16 FUNC_0801C(u16 x, u16 y, u16 color);                /* 0x801c - clipped pixel */
void FUNC_080AB(u16 x0, u16 y0, u16 x1, u16 y1, u16 mode, u16 color,
                u16 pat_base, u16 pat_len, u16 pat_off); /* 0x80ab - clipped line core */
void FUNC_0805A(u16 x0, u16 y0, u16 x1, u16 y1, u16 color); /* 0x805a - solid clipped line */
void FUNC_08082(u16 x0, u16 y0, u16 x1, u16 y1,
                u16 pat_base, u16 pat_len, u16 pat_off); /* 0x8082 - patterned clipped line */
void FUNC_08371(u16 x, u16 y, u16 x2, u16 y2, u16 hi_color, u16 lo_color); /* 0x8371 - bevel outline */
void FUNC_083D2(u16 x, u16 y, u16 w, u16 h, u16 color); /* 0x83d2 - rectangle outline */
void FUNC_0844A(u16 x, u16 y, u16 w, u16 h, u16 color); /* 0x844a - rectangle outline (clipped) */
void FUNC_084BE(u16 x, u16 y, u16 x2, u16 y2,
                u16 c_out_hi, u16 c_in_hi, u16 c_out_lo, u16 c_in_lo); /* 0x84be - double bevel */
void FUNC_08579(u16 x, u16 y, u16 x2, u16 y2, u16 type,
                u16 p1, u16 p2, u16 p3, u16 p4); /* 0x8579 - draw dispatcher */
u16 FUNC_0BBF9(void);                                    /* 0xbbf9 - word at A816:0x10 */
void FUNC_0C111(void);                                   /* 0xc111 - 0x300-byte table copy */
void FUNC_0C130(void);                                   /* 0xc130 - table copy + fill 0xff */
void FUNC_0C0BA(u16 a6, u16 a8);                         /* 0xc0ba - clear byte range */
void FUNC_0C0DC(u16 a6, u16 a8);                         /* 0xc0dc - clear 3-byte rows */
void FUNC_0C15C(u16 a6, u16 a8, u16 aa);                 /* 0xc15c - copy rows + mark */
u16 FUNC_01FC9(u16 attr_out, u16 flags_out, u16 mode_str); /* 0x1fc9 - parse fopen mode */
void FUNC_0991D(u16 a6, u16 a8, u16 aa, u16 ac);         /* 0x991d - clamped 0x9958 */
void FUNC_09E6E(u16 a6, u16 a8, u16 aa);                 /* 0x9e6e - framed message gate */
void FUNC_09E92(u16 a6, u16 a8, u16 aA, u16 aC);         /* 0x9e92 - message from far string */
void FUNC_09ECC(u16 a6, u16 a8, u16 aA);                 /* 0x9ecc - message from word */
void FUNC_09F09(u16 a6, u16 a8, u16 aA, u16 aC);         /* 0x9f09 - message from long */
void FUNC_09F49(u16 a6, u16 a8, u16 aA, u16 aC);         /* 0x9f49 - message from ulong */
void FUNC_0BBD3(u16 str);                                /* 0xbbd3 - 0x15 -> space */
void FUNC_0A576(u16 str);                                /* 0xa576 - trim spaces */
void FUNC_0AACA(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10); /* 0xaaca - string message */
u16 FUNC_0AD92(u16 y, u16 x, u16 ch, u16 seg);            /* 0xad92 - glyph blit */
void FUNC_079C5(u16 a6);                                 /* 0x79c5 - EMS read 0x4000 */
void FUNC_0AA1C(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);  /* 0xaa1c - clamped forwarder */
void FUNC_0A9A8(u16 a6, u16 a8, u16 aA, u16 aC);          /* 0xa9a8 - right-aligned text */
void FUNC_0A9DF(u16 a6, u16 a8, u16 aA, u16 aC);          /* 0xa9df - centered text */
void FUNC_0AA40(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);  /* 0xaa40 - string message */
void FUNC_0AA6E(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);  /* 0xaa6e - right-aligned */
void FUNC_0AA9C(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);  /* 0xaa9c - centered */
void FUNC_0499E(u16 seg);                                /* 0x499e - copy word a -> e */
void FUNC_049CC(u16 seg);                                /* 0x49cc - copy word e -> a */
void FUNC_1907C(u16 index);                              /* 0x1907c - record field +6-- */
void FUNC_1B9E3(u16 index);                              /* 0x1b9e3 - clear +0x12 */
void FUNC_1BA12(u16 index);                              /* 0x1ba12 - set +0x12 */
u16 FUNC_129BA(u16 si);                                  /* 0x129ba - EMS page bump */
u32 FUNC_04072(u16 pattern);                             /* 0x4072 - first file size */
u32 FUNC_040DA(u16 pattern);                             /* 0x40da - first file date/time */
void FUNC_0E60D(void);                                   /* 0xe60d - copy VGA page */
void FUNC_04391(u16 value);                              /* 0x4391 - fatal with number */
u16 FUNC_0228B(u16 fp);                                  /* 0x228b - FILE character count */
void FUNC_07D26(u16 si);                                 /* 0x7d26 - build path string */
u16 FUNC_0BC1A(void);                                    /* 0xbc1a - sprite layout metric */
u16 FUNC_00A78(u16 prefix, u16 counter_ptr);              /* 0xa78 - unused temp name */
void FUNC_0EE71(u16 dst_seg, u16 src_seg);               /* 0xee71 - copy bitmap record */
void FUNC_01343(u16 dx);                                 /* 0x1343 - release EMS block */
void FUNC_013A6(u16 dx);                                 /* 0x13a6 - merge EMS block */
u16 FUNC_0167A(u16 bx, u16 ax, u16 cx);                  /* 0x167a - split EMS block */
u16 FUNC_015FE(u16 bx);                                  /* 0x15fe - finish split EMS block */
u32 FUNC_016DE(u16 a6, u16 bx, u16 ax, u16 dx);           /* 0x16de - EMS heap front end */
u16 FUNC_06A35(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12); /* 0x6a35 */
u16 FUNC_06A5A(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12); /* 0x6a5a */
u16 FUNC_06A80(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12, u16 a14); /* 0x6a80 */
u16 FUNC_116BE(u16 a6, u16 a8, u16 aA);                   /* 0x116be */
u16 FUNC_116DE(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);   /* 0x116de */
u16 FUNC_11711(u16 seg, u16 table, u16 divisor, u16 lo, u16 hi); /* 0x11711 - normalised colour remap */
u16 FUNC_1A027(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12, u16 a14, u16 a16, u16 a18, u16 a1A); /* 0x1a027 */
u16 FUNC_1A058(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12, u16 a14, u16 a16, u16 a18, u16 a1A, u16 a1C); /* 0x1a058 */
extern u16 stub_6a80_args[8], stub_6a80_calls;
extern u16 wiz_6a80_args[8], wiz_6a80_calls;
extern u16 stub_11711_args[5], stub_11711_calls;
extern u16 stub_1a058_args[12], stub_1a058_calls;
u16 FUNC_04AC3(u16 seg);                                 /* 0x4ac3 - mark structure busy */
void FUNC_03EEE(void);                                   /* 0x3eee - load + register regions */
u16 FUNC_022E8(u16 fp, u16 off_lo, u16 off_hi, u16 mode); /* 0x22e8 - FILE reposition */
u16 FUNC_02C3F(u16 fp, u16 buf, u16 mode, u16 size);      /* 0x2c3f - freopen */
u32 FUNC_02350(u16 fp);                                  /* 0x2350 - ftell */
void FUNC_04585(u16 col, u16 row, u16 attr_lo, u16 attr_hi, u16 str_off, u16 str_seg); /* 0x4585 - text out */
u16 FUNC_12EFA(u16 handle, u16 si);                       /* 0x12efa - EMS page bump (CS:0xf0) */
u16 FUNC_0EC61(u16 si);                                   /* 0xec61 - EMS page bump (CS:0x2f8) */
u16 FUNC_20762(void);                                    /* 0x20762 - 0xaf dispatch query */
u16 FUNC_207FD(void);                                    /* 0x207fd - 0xae dispatch query */
u16 FUNC_2071A(u16 v);                                   /* 0x2071a - set driver percent */
u16 FUNC_20799(void);                                    /* 0x20799 - driver update */
u16 FUNC_2095D(void);                                    /* 0x2095d - parse drive table */
u16 FUNC_0F3F8(u16 w, u16 h, u16 seg, u16 color);          /* 0xf3f8 - init+fill bitmap */
void FUNC_0F5BF(u16 seg, u16 color);                      /* 0xf5bf - colour replace */
void FUNC_0CB05(u16 seg, u16 count);                      /* 0xcb05 - copy palette run from structure */
void FUNC_0F61E(u16 seg);                                 /* 0xf61e - bitmap palette setup */
void FUNC_1144A(u16 seg, u16 lo, u16 hi);                  /* 0x1144a - clear range */
void FUNC_11EEA(u16 seg, u16 color, u16 pattern);          /* 0x11eea - pattern replace */
void FUNC_0BB5F(u16 x, u16 y, u16 seg);                    /* 0xbb5f - push clip rect */
void FUNC_0BE05(void);                                     /* 0xbe05 - init resource table */
u16 FUNC_15DAB(u16 mode);                                  /* 0x15dab - read resource directory */
void FUNC_14CE7(u16 id, u16 type, u16 value);               /* 0x14ce7 - append directory entry */
u16 FUNC_049FA(u16 base, u16 index);                        /* 0x49fa - init arena header */
void FUNC_2D9CE(void);                                    /* 0x2d9ce - globals init */
u16 FUNC_00514(u16 dta_off);                             /* 0x514 - find next, temp DTA */
u16 FUNC_0466A(u16 paras);                              /* 0x466a - alloc + header */
u16 FUNC_06123(u16 buf_off, u16 buf_seg, u16 count_a, u16 count_c); /* 0x6123 - far write */
void FUNC_0415F(u16 out_off);                           /* 0x415f - drive path */
void FUNC_001F3(void);                                  /* 0x1f3 - restore vectors */
u16 FUNC_03FF3(u16 drive);                               /* 0x3ff3 - disk free query */
u16 FUNC_00E9D(u16 ch);                                  /* 0xe9d - case helper */
u16 FUNC_01898(u16 handle, u16 mode, u16 cx, u16 dx);    /* 0x1898 - DOS ioctl */
u16 FUNC_06268(u16 buf_off, u16 handle);                 /* 0x6268 - EMS handle name */
u16 FUNC_04128(u16 drive);                               /* 0x4128 - drive switch */
void FUNC_031EB(void);                                  /* 0x31eb - stderr message + 0x5d2 */
u16 FUNC_0405C(u16 path_off);                            /* 0x405c - DOS unlink */
u16 FUNC_046A2(u16 paras);                               /* 0x46a2 - DOS allocate */
void FUNC_046C1(u16 seg);                                /* 0x46c1 - DOS free */
u32 FUNC_04E6F(u16 handle);                              /* 0x4e6f - file size */

void dos_print_dollar_string(u16 str_off);     /* 0x8653 */
#define FUNC_08653 dos_print_dollar_string
void vga_write_pixel_planar(u16 x, u16 y, u16 color); /* 0x87c0 */
#define FUNC_087C0 vga_write_pixel_planar

void vga_draw_line_planar(u16 x0, u16 y0, u16 x1, u16 y1, u16 color); /* 0x87fa */
#define FUNC_087FA vga_draw_line_planar

void vga_draw_patterned_line_planar(u16 x0, u16 y0, u16 x1, u16 y1,
                                    u16 pattern_base, u16 pattern_length, u16 pattern_offset); /* 0x8903 */
#define FUNC_08903 vga_draw_patterned_line_planar

void vga_build_color_ramp(u16 source_or_start, u16 count); /* 0x8a25 */
#define FUNC_08A25 vga_build_color_ramp

void vga_fill_rect_dithered_planar(u16 x0, u16 y0, u16 x1, u16 y1,
                                   u16 ramp_source, u16 ramp_count, u16 scale, u16 dither_start); /* 0x8a5c */
#define FUNC_08A5C vga_fill_rect_dithered_planar

u16 prng_step(u16 state); /* 0x8b69 - 16-bit LFSR-style scramble */
#define FUNC_08B69 prng_step

void str_upper_0cd14(u16 s);    /* 0xcd14 */
#define FUNC_0CD14 str_upper_0cd14
void str_lower_0cd4a(u16 s);    /* 0xcd4a */
#define FUNC_0CD4A str_lower_0cd4a

/* 0xccxx seed/random cluster (32-bit seed at DS:4320:431e) */
u32 get_seed_431e(void);        /* 0xcc35 */
#define FUNC_0CC35 get_seed_431e
void seed_431e_from_timer(void);/* 0xcc59 */
#define FUNC_0CC59 seed_431e_from_timer
u16 random_431e(u16 max);       /* 0xcc84 */
#define FUNC_0CC84 random_431e

void vga_colormap_remap_rect_planar(u16 x0, u16 y0, u16 x1, u16 y1, u16 colormap_page); /* 0x8ba2 */
#define FUNC_08BA2 vga_colormap_remap_rect_planar

void vga_brightness_remap_rect_planar(u16 x0, u16 y0, u16 x1, u16 y1, u16 base_offset); /* 0x8d9f */
#define FUNC_08D9F vga_brightness_remap_rect_planar

void vga_fill_rect_dithered_hgradient_planar(u16 x0, u16 y0, u16 x1, u16 y1,
                                              u16 ramp_source, u16 ramp_count, u16 scale, u16 dither_start); /* 0x8fcc */
#define FUNC_08FCC vga_fill_rect_dithered_hgradient_planar

void vga_draw_dithered_rect_planar(u16 x0, u16 y0, u16 x1, u16 y1,
                                   u16 solid_color, u16 dither_color, u16 unused, u16 prng_seed); /* 0x90b6 */
#define FUNC_090B6 vga_draw_dithered_rect_planar

void set_near_word_4314(u16 value); /* 0x930b */
#define FUNC_0930B set_near_word_4314
void ui_add_field10_to_field44(u16 delta); /* 0x9316 */
#define FUNC_09316 ui_add_field10_to_field44
void ui_set_field4a(u16 value); /* 0x933e */
#define FUNC_0933E ui_set_field4a
void ui_set_field48(u16 value); /* 0x9356 */
#define FUNC_09356 ui_set_field48
void ui_store_8_bytes_as_words(u16 src_off); /* 0x936e */
#define FUNC_0936E ui_store_8_bytes_as_words

void ui_init_template(u16 arg1, u16 arg2, u16 arg3, u16 arg4); /* 0xab64 */
#define FUNC_0AB64 ui_init_template

void ui_set_rect_mode1(u16 x0,u16 y0,u16 x1,u16 y1); /* 0x922a */
#define FUNC_0922A ui_set_rect_mode1
void ui_set_rect_mode2(u16 x0,u16 y0,u16 x1,u16 y1); /* 0x9257 */
#define FUNC_09257 ui_set_rect_mode2
void ui_set_rect_mode3(u16 x0,u16 y0,u16 x1,u16 y1); /* 0x9284 */
#define FUNC_09284 ui_set_rect_mode3
void ui_set_rect_mode4(u16 x0,u16 y0,u16 x1,u16 y1); /* 0x92b1 */
#define FUNC_092B1 ui_set_rect_mode4
void ui_set_rect_mode5(u16 x0,u16 y0,u16 x1,u16 y1); /* 0x92de */
#define FUNC_092DE ui_set_rect_mode5

void ui_copy_template_bytes(u16 arg1, u16 src_off); /* 0x9399 */
#define FUNC_09399 ui_copy_template_bytes
void ui_fill_template_color_slots(u16 value); /* 0x93dd */
#define FUNC_093DD ui_fill_template_color_slots
void ui_save_template_color_slots(void); /* 0x9454 */
#define FUNC_09454 ui_save_template_color_slots
void ui_restore_template_color_slots(void); /* 0x94c2 */
#define FUNC_094C2 ui_restore_template_color_slots

u16  FUNC_0993F(u16 a, u16 b, u16 c); /* 0x993f */

void ui_draw_cstr_0993f(u16 dst_x, u16 dst_y, u16 src_off, u16 src_seg); /* 0x953f */
#define FUNC_0953F ui_draw_cstr_0993f
void ui_draw_cstr_096ed(u16 dst_x, u16 dst_y, u16 src_off, u16 src_seg); /* 0x956b */
#define FUNC_0956B ui_draw_cstr_096ed
void ui_draw_cstr_096b8(u16 dst_x, u16 dst_y, u16 src_off, u16 src_seg); /* 0x9597 */
#define FUNC_09597 ui_draw_cstr_096b8
void ui_draw_cstr_0a0dc(u16 dst_x, u16 dst_y, u16 src_off, u16 src_seg); /* 0x95c3 */
#define FUNC_095C3 ui_draw_cstr_0a0dc
void ui_draw_cstr_09873(u16 dst_x, u16 dst_y, u16 src_off, u16 src_seg); /* 0x95ef */
#define FUNC_095EF ui_draw_cstr_09873
void ui_draw_cstr_0983e(u16 dst_x, u16 dst_y, u16 src_off, u16 src_seg); /* 0x961b */
#define FUNC_0961B ui_draw_cstr_0983e

u16 ui_draw_int16(u16 x, u16 y, s16 value); /* 0x9647 */
#define FUNC_09647 ui_draw_int16
u16 ui_draw_int32(u16 x, u16 y, u16 lo, u16 hi); /* 0x967e */
#define FUNC_0967E ui_draw_int32
u16 ui_draw_cstr_right_aligned(u16 x, u16 y, u16 str_off); /* 0x96b8 */
#define FUNC_096B8 ui_draw_cstr_right_aligned
u16 ui_draw_cstr_centered(u16 x, u16 y, u16 str_off); /* 0x96ed */
#define FUNC_096ED ui_draw_cstr_centered
u16 ui_draw_int16_right_aligned(u16 x, u16 y, s16 value); /* 0x9728 */
#define FUNC_09728 ui_draw_int16_right_aligned
u16 ui_draw_int16_centered(u16 x, u16 y, s16 value); /* 0x975e */
#define FUNC_0975E ui_draw_int16_centered
u16 ui_draw_int32_right_aligned(u16 x, u16 y, u16 lo, u16 hi); /* 0x9794 */
#define FUNC_09794 ui_draw_int32_right_aligned
u16 ui_draw_int16_via_a0dc(u16 x, u16 y, s16 value); /* 0x97cd */
#define FUNC_097CD ui_draw_int16_via_a0dc
u16 ui_draw_int32_via_a0dc(u16 x, u16 y, u16 lo, u16 hi); /* 0x9804 */
#define FUNC_09804 ui_draw_int32_via_a0dc
u16 ui_draw_cstr_right_aligned_a0dc(u16 x, u16 y, u16 str_off); /* 0x983e */
#define FUNC_0983E ui_draw_cstr_right_aligned_a0dc
u16 ui_draw_cstr_centered_a0dc(u16 x, u16 y, u16 str_off); /* 0x9873 */
#define FUNC_09873 ui_draw_cstr_centered_a0dc
u16 FUNC_098AE(u16 x, u16 y, s16 value); /* 0x98ae - int16 right-aligned via a0dc */
u16 FUNC_098E4(u16 x, u16 y, u16 lo, u16 hi); /* 0x98e4 - int32 right-aligned via a0dc */

void noop_0363a(void); /* 0x363a */
#define FUNC_0363A noop_0363a
void set_flag_4316(void); /* 0x9d11 */
#define FUNC_09D11 set_flag_4316
void clear_flag_431a(void); /* 0xbb10 */
void FUNC_0BB1B(u16 a6, u16 a8, u16 aa, u16 ac); /* 0xbb1b - push 4-word record */
#define FUNC_0BB10 clear_flag_431a
void clear_word_4d14(void); /* 0x14c84 */
#define FUNC_14C84 clear_word_4d14
void set_word_4d16(void); /* 0x14c8b */
#define FUNC_14C8B set_word_4d16

void init_scale_100(void); /* 0x479d */
#define FUNC_0479D init_scale_100
void copy_a5e4_to_a5e0(void); /* 0x7ba2 */
#define FUNC_07BA2 copy_a5e4_to_a5e0
void vga_set_full_viewport(void); /* 0x7f83 */
#define FUNC_07F83 vga_set_full_viewport
void set_cursor_pos_431e(u16 x, u16 y); /* 0xcc24 */
#define FUNC_0CC24 set_cursor_pos_431e
void clear_4d44(void); /* 0x15e51 */
#define FUNC_15E51 clear_4d44
void set_4d46(void); /* 0x15e5c */
#define FUNC_15E5C set_4d46
void clear_4d46(void); /* 0x15e67 */
#define FUNC_15E67 clear_4d46
void clear_mouse_state_15e89(void); /* 0x15e89 */
#define FUNC_15E89 clear_mouse_state_15e89
void set_4d24_4d26(u16 a, u16 b); /* 0x19720 */
#define FUNC_19720 set_4d24_4d26
void FUNC_1A738(u16 v); /* 0x1a738 - clamp param into DS:4d40 */
void set_a898_and_mark_4d22(u16 v); /* 0x1b895 */
#define FUNC_1B895 set_a898_and_mark_4d22
void set_4d28(u16 v); /* 0x1e1e5 */
#define FUNC_1E1E5 set_4d28
void set_4d28_ffff(void); /* 0x1e1f0 */
#define FUNC_1E1F0 set_4d28_ffff
void copy_a89e_a8a0_to_a89a_a89c(void); /* 0x1e22b */
#define FUNC_1E22B copy_a89e_a8a0_to_a89a_a89c
void clear_4d1c(void); /* 0x1e257 */
#define FUNC_1E257 clear_4d1c
void set_4d1c(void); /* 0x1e262 */
#define FUNC_1E262 set_4d1c

u16 is_below_80(u16 v); /* 0x7de */
#define FUNC_007DE is_below_80
u16 test_flag_20(u16 ptr); /* 0x945 */
#define FUNC_00945 test_flag_20
u16 test_flag_10(u16 ptr); /* 0x955 */
#define FUNC_00955 test_flag_10
u16 get_40e4(void); /* 0x63b6 */
#define FUNC_063B6 get_40e4
u16 get_a5f0(void); /* 0x775c */
#define FUNC_0775C get_a5f0
u16 get_a86e(void); /* 0x15ffe */
#define FUNC_15FFE get_a86e
u16 get_a86c(void); /* 0x16008 */
#define FUNC_16008 get_a86c
u16 get_a86a(void); /* 0x16012 */
#define FUNC_16012 get_a86a
u16 get_4d3a(void); /* 0x1601c */
#define FUNC_1601C get_4d3a
void set_a868_and_4d68(u16 a, u16 b); /* 0x15e72 */
#define FUNC_15E72 set_a868_and_4d68
void init_1a715(void); /* 0x1a715 */
#define FUNC_1A715 init_1a715
u16 get_a898(void); /* 0x1b8a7 */
#define FUNC_1B8A7 get_a898
u16 get_a88e(void); /* 0x1b9d9 */
#define FUNC_1B9D9 get_a88e
void copy_a89a_a89c_to_a89e_a8a0(void); /* 0x1e23e */
#define FUNC_1E23E copy_a89a_a89c_to_a89e_a8a0

u16 charclass_mask_0c(u16 ch); /* 0x7f1 */
#define FUNC_007F1 charclass_mask_0c
u16 charclass_mask_20(u16 ch); /* 0x803 */
#define FUNC_00803 charclass_mask_20
u16 charclass_mask_02(u16 ch); /* 0x815 */
#define FUNC_00815 charclass_mask_02
u16 is_printable_ascii(u16 ch); /* 0x827 */
#define FUNC_00827 is_printable_ascii
u16 charclass_mask_08(u16 ch); /* 0x840 */
#define FUNC_00840 charclass_mask_08
u16 charclass_mask_40(u16 ch); /* 0x86b */
#define FUNC_0086B charclass_mask_40
u16 charclass_mask_01(u16 ch); /* 0x87d */
#define FUNC_0087D charclass_mask_01
u16 charclass_mask_04(u16 ch); /* 0x88f */
#define FUNC_0088F charclass_mask_04
u16 charclass_mask_12(u16 ch); /* 0x8a1 */
#define FUNC_008A1 charclass_mask_12
u16 stream_getc(u16 ptr); /* 0x8b3 */
#define FUNC_008B3 stream_getc

u16 get_a810(void); /* 0xa4d1 */
#define FUNC_0A4D1 get_a810
u16 get_a80e(void); /* 0xa4e6 */
#define FUNC_0A4E6 get_a80e
u16 get_a80c(void); /* 0xa4fb */
#define FUNC_0A4FB get_a80c
u16 get_a80a(void); /* 0xa510 */
#define FUNC_0A510 get_a80a

void set_431c_ffff(void); /* 0xc1a4 */
#define FUNC_0C1A4 set_431c_ffff
void clear_4d3c(void); /* 0x1b465 */
#define FUNC_1B465 clear_4d3c
void copy_a5e0_to_a5e4(void); /* 0x7bad */
#define FUNC_07BAD copy_a5e0_to_a5e4
u16 FUNC_0DFE9(void); /* 0xdfe9 */
#define get_434e FUNC_0DFE9
u16 bios_read_key(void); /* 0xcbc6 */
#define FUNC_0CBC6 bios_read_key
void FUNC_14C92(void); /* 0x14c92 */
void clear_4d62_and_call_14c92(void); /* 0x15d6a */
#define FUNC_15D6A clear_4d62_and_call_14c92

void bios_tty_bell_0cbba(void); /* 0xcbba */
#define FUNC_0CBBA bios_tty_bell_0cbba
u16 dos_ioctl_devinfo_00965(u16 handle); /* 0x965 */
#define FUNC_00965 dos_ioctl_devinfo_00965
u16 dos_write_zero_026b1(u16 handle); /* 0x26b1 */
#define FUNC_026B1 dos_write_zero_026b1
u16 dos_lseek_a5de(u16 lo, u16 hi, u16 origin); /* 0x6152 */
#define FUNC_06152 dos_lseek_a5de
u16 stack_avail_00f77(void); /* 0xf77 */
#define FUNC_00F77 stack_avail_00f77
void call_if_4d1c_indirect_1e26d(void); /* 0x1e26d */
#define FUNC_1E26D call_if_4d1c_indirect_1e26d
void FUNC_1E00A(u16 panel, u16 mx, u16 my); /* 0x1e00a - panel/mouse transition */
void FUNC_1CF44(u16 index, u16 mode);        /* 0x1cf44 - record action dispatcher */
extern u16 stub_1cf44_log[8][2], stub_1cf44_calls;
void FUNC_1E1FB(u16 a6, u16 a8, u16 aa); /* 0x1e1fb - set input mode */
u16 FUNC_1B97A(void);                          /* 0x1b97a - wait for event pass */
u16 FUNC_14DAE(void);                          /* 0x14dae - main event loop */
u16 FUNC_16026(void);                          /* 0x16026 - alternate event loop */
extern u16 stub_event_main_calls, stub_event_alt_calls;
extern u16 stub_event_main_result, stub_event_alt_result;

void ui_wait_or_delay_cb(void); /* 0xcbcf */
#define FUNC_0CBCF ui_wait_or_delay_cb
u16 input_poll_or_zero_db42(void); /* 0xdb42 */
#define FUNC_0DB42 input_poll_or_zero_db42
void vga_clear_and_mark_15d32(void); /* 0x15d32 */
#define FUNC_15D32 vga_clear_and_mark_15d32
void vga_reset_and_mark_15d4e(void); /* 0x15d4e */
#define FUNC_15D4E vga_reset_and_mark_15d4e
void ui_dispatch_09d1c(void); /* 0x9d1c */
#define FUNC_09D1C ui_dispatch_09d1c
void ui_dispatch_09d2a(void); /* 0x9d2a */
#define FUNC_09D2A ui_dispatch_09d2a
void ui_dispatch_09d51(void); /* 0x9d51 */
#define FUNC_09D51 ui_dispatch_09d51
void call_063c1_with_a5e6_zero(void); /* 0x7a3d */
#define FUNC_07A3D call_063c1_with_a5e6_zero
void printf_like_05e63(u16 arg); /* 0x5e63 */
#define FUNC_05E63 printf_like_05e63
void FUNC_14C66(void); /* 0x14c66 */
void FUNC_09D78(u16 a); /* 0x9d78 */
u16 FUNC_0422E(void);  /* 0x422e - declared also in game_init.c */
u16 set_a88e_and_clear_input_1b9c4(u16 v); /* 0x1b9c4 */
#define FUNC_1B9C4 set_a88e_and_clear_input_1b9c4
u16 FUNC_1E2F1(void); /* 0x1e2f1 - re-init input state, mode 1 */
void FUNC_1E27D(void); /* 0x1e27d - redraw page, fixed delay */
u16 FUNC_15EA0(void);  /* 0x15ea0 - mouse region hit test */
void FUNC_17C84(void);  /* 0x17c84 - input drain / redraw loop */
u16 FUNC_15F63(u16 index); /* 0x15f63 - panel width */
u16 FUNC_15FB0(u16 index); /* 0x15fb0 - panel height */
void FUNC_1A4B2(u16 index); /* 0x1a4b2 - panel slider update */
void FUNC_1A5E4(u16 index); /* 0x1a5e4 - panel slider update (min clamp) */
void FUNC_21CA0(u16 id); /* 0x21ca0 - driver-area callback */
extern u16 stub_21ca0_arg, stub_21ca0_calls;
extern u16 wiz_stub_267f0_arg, wiz_stub_267f0_calls;
void wiz_stub_267f0(u16 id);
extern u32 wiz_ovr_entry_log[32];
extern u16 wiz_ovr_entry_calls;
void wiz_ovr_entry(u32 addr);
void FUNC_1E2B7(void); /* 0x1e2b7 - redraw page, DS:4D2C delay */

u16 wrap_f67(u16 v); /* 0x0f67 */
#define FUNC_00F67 wrap_f67
u16 wrap_29b7(u16 v); /* 0x29b7 */
#define FUNC_029B7 wrap_29b7
void wrap_fad4(u16 arg); /* 0xfad4 */
#define FUNC_0FAD4 wrap_fad4
u16 wrap_faeb(u16 arg); /* 0xfaeb */
#define FUNC_0FAEB wrap_faeb
u16 wrap_fb00(u16 arg); /* 0xfb00 */
#define FUNC_0FB00 wrap_fb00
u16 wrap_fb15(u16 arg); /* 0xfb15 */
#define FUNC_0FB15 wrap_fb15
u16 wrap_fb29(u16 arg); /* 0xfb29 */
#define FUNC_0FB29 wrap_fb29
void wrap_11c58(void); /* 0x11c58 */
#define FUNC_11C58 wrap_11c58
void wrap_11c6e(u16 arg); /* 0x11c6e */
#define FUNC_11C6E wrap_11c6e
void wait_key_then_read_17c6d(void); /* 0x17c6d */
#define FUNC_17C6D wait_key_then_read_17c6d
u16 FUNC_00F2A(u16 lo, u16 hi); /* 0x0f2a - move the heap break */
u16 file_putc(u16 ch, u16 fp); /* 0x2881 - fputc */
#define FUNC_02881 file_putc
u16 FUNC_02868(u16 ch, u16 fp); /* 0x2868 - putc slow path */
u16 FUNC_008F3(u16 ch, u16 fp); /* 0x8f3 - putc fast path */
u16 FUNC_0091B(u16 ch);         /* 0x91b - stdout putc fast path */

u16 dos_unlink_00ec9(u16 path_off); /* 0xec9 */
#define FUNC_00EC9 dos_unlink_00ec9
u16 wrap_02f25(u16 a, u16 b, u16 c, u16 d, u16 e); /* 0x2f25 */
#define FUNC_02F25 wrap_02f25
u16 wrap_065e6(u16 arg); /* 0x65e6 */
#define FUNC_065E6 wrap_065e6
u16 wrap_065f8(u16 arg); /* 0x65f8 */
#define FUNC_065F8 wrap_065f8
void set_a5c0_a5c2_and_call_04c4e(u16 arg); /* 0x4c4e */
#define FUNC_04C4E set_a5c0_a5c2_and_call_04c4e
u16 wrap_0681f(u16 a, u16 b, u16 c); /* 0x681f */
#define FUNC_0681F wrap_0681f
u16 wrap_06838(u16 a, u16 b, u16 c); /* 0x6838 */
#define FUNC_06838 wrap_06838
u16 FUNC_02DAD(u16 a, u16 b, u16 c, u16 d, u16 e); /* 0x2dad - split path */
u16 FUNC_0660B(u16 a, u16 b); /* 0x660b */
void FUNC_01477(u16 a, u16 b); /* 0x1477 */
u16 FUNC_06852(u16 a, u16 b, u16 c, u16 d); /* 0x6852 */

void dos_get_current_drive_00541(u16 out_off); /* 0x541 */
#define FUNC_00541 dos_get_current_drive_00541
u16 is_printable_ascii_20_7e(u16 ch); /* 0x852 */
#define FUNC_00852 is_printable_ascii_20_7e

u16 FUNC_009F3(u16 dst, u16 value);           /* 0x9f3 - decimal itoa */
u16 FUNC_00A39(u16 value, u16 prefix, u16 buf); /* 0xa39 - temp name builder */
u16 FUNC_01D7E(u16 fd);                        /* 0x1d7e - close table handle */
u16 FUNC_01DA6(u16 fd);                        /* 0x1da6 - DOS close */
u16 file_close(u16 fp);                       /* 0x1e8d - fclose */
#define FUNC_01E8D file_close
u32 FUNC_00A10(u16 handle, u16 off_lo, u16 off_hi, u16 origin);
                                              /* 0xa10 - seek + status clear */
void FUNC_0C097(u16 start, u16 end);          /* 0xc097 - fill far range with 1 */
u16  FUNC_00F08(u16 v);                       /* 0xf08 - stack-limit check */
u16  FUNC_00EDF(u16 dst, u16 src);            /* 0xedf - append string */
void FUNC_2DAB3(u16 handle);                  /* 0x2dab3 - read 0x15 bytes into 0x85b0 */
u16 path_tail_0bd4(u16 si, u16 a4, u16 a6, u16 a8, u16 aE); /* 0xbd4 - 0xb5f tail entry */
void FUNC_2EC42(u16 si, u16 a4, u16 a6, u16 a8, u16 aE); /* 0x2ec42 - city screen layout */
void FUNC_2DCCF(u16 si);                      /* 0x2dccf - prepare WIZARDS.EXE child */
u16  FUNC_0214A(u16 a6, u16 a8);              /* 0x214a - handle wrapper */
u16 FUNC_04F26(u16 a6, u16 a8);              /* 0x4f26 - thin wrapper */
u32 FUNC_04C1F(u16 a6, u16 a8);              /* 0x4c1f - pack words as (a6<<16)|a8 */

u16  FUNC_0211F(void);                        /* 0x211f - handle provider */
u16  FUNC_02083(u16 a6, u16 a8, u16 aA, u16 aC); /* 0x2083 - open FILE slot */
u16 FUNC_0503D(u16 name, u16 entry, u16 block, u16 mode, u16 reload); /* 0x503d - load whole entry */
u16 FUNC_06CA7(u16 a6, u16 a8, u16 aa, u16 ac, u16 ae); /* 0x6ca7 - resource in EMS lookup */
u16 FUNC_06F45(u16 handle, u16 name, u16 entry, u16 block, u16 mode, u16 flag); /* 0x6f45 */
u16 FUNC_07408(u16 a6, u16 a8, u16 aa, u16 ac, u16 ae, u16 a10); /* 0x7408 - EMS to buffer */
u16 FUNC_0591B(u16 name, u16 entry, u16 buf, u16 offset, u16 length, u16 elem_size); /* 0x591b */
u16 FUNC_05C4A(u16 name, u16 entry, u16 out_start, u16 out_delta, u16 reload); /* 0x5c4a */
u16 FUNC_05453(u16 name, u16 entry, u16 block, u16 mode, u16 offset,
               u16 length, u16 elem_size);           /* 0x5453 - load resource entry */

/* 0x4f42-0x501f fixed-argument wrappers (stack-order arguments) */
/* ---- 0x1E70C dispatch table: 16 far-pointer entries in CS:0x126 ---- */
extern u16 dispatch_cs[0x2200];   /* model of CS:0x0000-0x43FF (word-indexed) */
u8   cs_rd8(u16 off);            /* byte read from the CS data model */
u16  cs_rd16(u16 off);           /* word read from the CS data model */
void cs_wr8(u16 off, u8 v);      /* byte write to the CS data model */
void cs_wr16(u16 off, u16 v);    /* word write to the CS data model */
u32 FUNC_1E70C(u16 index, u16 key);              /* 0x1e70c - table lookup */
u32 FUNC_1E744(u16 index, u16 key);              /* 0x1e744 - lookup wrapper */
u32 FUNC_1EEC3(u16 index);      /* 0x1eec3 - key 0x65 */
u32 FUNC_1EFC6(u16 index);      /* 0x1efc6 - key 0x7b */
u32 FUNC_1EFCC(u16 index);      /* 0x1efcc - key 0x85 */
u32 FUNC_1EFD8(u16 index);      /* 0x1efd8 - key 0x7d */
u32 FUNC_1EFDE(u16 index);      /* 0x1efde - key 0x7e */
u32 FUNC_1F008(u16 index);      /* 0x1f008 - key 0x96 */
u32 FUNC_1F00E(u16 index);      /* 0x1f00e - key 0x97 */
u32 FUNC_1F014(u16 index);      /* 0x1f014 - key 0x98 */
u32 FUNC_1F01A(u16 index);      /* 0x1f01a - key 0x99 */
u32 FUNC_1F020(u16 index);      /* 0x1f020 - key 0x9a */
u32 FUNC_1F026(u16 index);      /* 0x1f026 - key 0x9b */
u32 FUNC_1F02C(u16 index);      /* 0x1f02c - key 0x9c */
u32 FUNC_1F044(u16 index);      /* 0x1f044 - key 0xaa */
u32 FUNC_1F04A(u16 index);      /* 0x1f04a - key 0xab */
u32 FUNC_1F056(u16 index);      /* 0x1f056 - key 0xae */
u32 FUNC_1F05C(u16 index);      /* 0x1f05c - key 0xaf */
u32 FUNC_1F068(u16 index);      /* 0x1f068 - key 0xb1 */

/* ---- 0x1E82D-0x1EBE3 timer/vector registration state machine ---- */
extern u16 dispatch_ivt8_off, dispatch_ivt8_seg;
extern u8  dispatch_timer_control;
extern u16 dispatch_timer_reload;
u16 FUNC_1EACF(u16 far_off, u16 far_seg); /* 0x1eacf - register driver slot */
void FUNC_1EA6A(u16 a6, u16 a8);          /* 0x1ea6a - tear down driver slots */
u32 FUNC_1EE9D(u16 slot);                 /* 0x1ee9d - dispatch key 0x64 */
u16 FUNC_1ED73(u16 info_off, u16 info_seg); /* 0x1ed73 - register driver info */
void FUNC_1EEC9(u16 slot, u16 a8, u16 aa, u16 ac, u16 ae); /* 0x1eec9 - open driver slot */
void FUNC_1E82D(void);          /* 0x1e82d - clear slot records */
void FUNC_1E870(void);          /* 0x1e870 - save IVT vector, install CS:0x40c */
void FUNC_1E8EC(u16 reload);    /* 0x1e8ec - program timer channel 2 */
void FUNC_1E8BC(void);          /* 0x1e8bc - restore original INT 8 vector */
void FUNC_1EBC3(u16 reload);    /* 0x1ebc3 - reprogram timer + restore vector */
void FUNC_1EB9A(u16 slot);      /* 0x1eb9a - release one slot */
void FUNC_1EBE3(void);          /* 0x1ebe3 - release all slots */
void FUNC_1EA1F(void);          /* 0x1ea1f - reset all dispatch tables */
void FUNC_1EC47(u16 slot);      /* 0x1ec47 - slot state 2 -> 1 */
void FUNC_1EC8D(u16 slot, u16 reload_lo, u16 reload_hi); /* 0x1ec8d - register reload */
void FUNC_1ED23(u16 slot, u16 delay); /* 0x1ed23 - delay -> reload, register */
void FUNC_1EE56(u16 slot);      /* 0x1ee56 - unregister dispatch slot */
u32 FUNC_1EF7B(u16 slot);       /* 0x1ef7b - unregister handler + key 0x68 */
u16 FUNC_1F281(void);           /* 0x1f281 - descriptor type tag */
u16 FUNC_1F290(void);           /* 0x1f290 - descriptor word (type 4) */
u16 FUNC_1F7AA(void);           /* 0x1f7aa - constant 1 */
u16 FUNC_1F9D5(u16 index);      /* 0x1f9d5 - CS:0xe58 table lookup */
u16 FUNC_1FC47(void);           /* 0x1fc47 - CS:0xe5e flag */
void FUNC_1FC03(void);          /* 0x1fc03 - reset driver tables */
void FUNC_1FC1B(void);          /* 0x1fc1b - shared reset body */
void FUNC_1FC11(void);          /* 0x1fc11 - alt entry into 0x1FC1B */
void FUNC_1F7E5(void);          /* 0x1f7e5 - driver stream startup */
void FUNC_1F1CC(void);          /* 0x1f1cc - uninstall resident timer */
u16 FUNC_1F2A7(u16 x);          /* 0x1f2a7 - 1000000/(256-low(x)) */
u16 FUNC_1F457(void);           /* 0x1f457 - driver table state */
void FUNC_1F628(u16 off, u16 seg, u16 len_lo, u16 len_hi); /* 0x1f628 - EMS flush */
void FUNC_1F653(void);          /* 0x1f653 - flush pending bytes */
void FUNC_1F2E2(u16 a6, u16 ptr_off, u16 ptr_seg, u16 len_lo, u16 len_hi); /* 0x1f2e2 */
void FUNC_1F47E(void);          /* 0x1f47e - interpret record stream */
void FUNC_1F5D5(u16 index);     /* 0x1f5d5 - make record current */
void FUNC_1FBBB(void);          /* 0x1fbbb - step the record stream */
u32 FUNC_1F72A(void);           /* 0x1f72a - driver init, returns CS:0xdb4 */
void FUNC_1F81D(void);          /* 0x1f81d - driver shutdown */
void FUNC_1F976(u16 index, u16 src_off, u16 src_seg); /* 0x1f976 - fill record */
void FUNC_1F985(u16 index, u16 src_off, u16 src_seg); /* 0x1f985 - alt entry */
void FUNC_1F9F4(u16 src_off, u16 src_seg, u16 target); /* 0x1f9f4 - descriptor walk */
void FUNC_208E6(u16 mode);                              /* 0x208e6 - driver state */
void FUNC_1F402(void);          /* 0x1f402 - advance descriptor pointer */
void FUNC_1F9EA(u16 ptr_off, u16 ptr_seg, u16 target); /* 0x1f9ea - walk records */
void FUNC_1FB7E(u16 off, u16 seg); /* 0x1fb7e - map structure into EMS window */
u32 FUNC_1FC56(u16 handle, u16 match1, u16 match2); /* 0x1fc56 - find header + read entry */
u16 FUNC_060F4(u16 buf_off, u16 buf_seg, u16 count_a, u16 count_c); /* 0x60f4 - far read */
void FUNC_06337(u16 src_off, u16 src_seg, u16 ems_off_lo, u16 ems_off_hi,
                u16 count, u16 handle);                /* 0x6337 - EMS read (dup of 0x62b8) */
void FUNC_079A3(u16 a6);                               /* 0x79a3 - EMS read 0x4000 via 0x6337 */
void FUNC_079E7(u16 a6, u16 a8);                       /* 0x79e7 - EMS read via 0x6337 */
void FUNC_07A12(u16 a6, u16 a8);                       /* 0x7a12 - EMS read via 0x62b8 */
u16 FUNC_07A50(u16 size);                               /* 0x7a50 - descriptor append (reset) */
u16 FUNC_07AFA(u16 size);                               /* 0x7afa - descriptor append */
void FUNC_1F203(void);          /* 0x1f203 - install resident timer if needed */
void FUNC_1E915(u16 delay);     /* 0x1e915 - delay -> timer reload */
void FUNC_1EC01(u16 slot);      /* 0x1ec01 - mark slot pending->active */
u32  FUNC_1E93F(u16 lo, u16 hi, u16 div_lo, u16 div_hi); /* 0x1e93f - 32/32 div */
u16  FUNC_1ED5F(void);          /* 0x1ed5f - current timer reload */
void FUNC_1E98A(void);          /* 0x1e98a - slot minimum scan + timer update */
extern u16 cpu_carry;          /* CF result of the last flagged routine */
u16  FUNC_212F7(void);          /* 0x212f7 - arena free space (CF = fallback) */
void FUNC_212A7(u16 es);        /* 0x212a7 - account block, append to 0x2156 list */
u16  FUNC_21313(u16 seg);       /* 0x21313 - paragraphs for seg:[8] block */
u32  FUNC_2131F(u16 seg);       /* 0x2131f - paragraphs for two blocks (DX:AX) */
u16  FUNC_212D1(u16 seg, u16 bp, u16 ax, u16 dx, u16 cx); /* 0x212d1 - heap list search */
u16  FUNC_212C5(u16 seg, u16 bp, u16 ax, u16 dx, u16 cx); /* 0x212c5 - search + exchange */
/* arena block management (0x210cc-0x2145c) */
extern u16 near_call_log[8];
extern unsigned near_call_count;
void near_indirect_call(u16 off);
void FUNC_21223(u16 es, u16 bp);       /* 0x21223 - rebuild block stubs */
void FUNC_211E4(u16 es, u16 bp);       /* 0x211e4 - restore block stubs */
void FUNC_21256(u16 es, u16 bp);       /* 0x21256 - move block into free space */
void FUNC_211A9(u16 bp);               /* 0x211a9 - release arena chain */
void FUNC_21191(u16 es, u16 bp);       /* 0x21191 - relocate block */
void FUNC_210CC(u16 es, u16 bp);       /* 0x210cc - grow arena */
void FUNC_21116(u16 es, u16 bp);       /* 0x21116 - arena driver */
void FUNC_20CB2(void);                 /* 0x20cb2 - swap vector + file handle */
void FUNC_21066(u16 bp, u16 ret_cs, u16 ret_ip); /* 0x21066 - resident arena callback */
void FUNC_20D05(void);                 /* 0x20d05 - driver teardown */
u16  FUNC_21405(u16 id, u16 es, u16 bp); /* 0x21405 - release block if current */
extern u16 arena_callback_carry;      /* carry result of ES:[0x18] handler */
u16 FUNC_0E2A1(u16 si);                /* 0xe2a1 - map two EMS pages */
u16 FUNC_2136D(u16 seg, u16 bp, u16 cx); /* 0x2136d - arena list relink */
u16 FUNC_06178(void);                  /* 0x6178 - EMS driver probe */
void FUNC_1B8B1(u16 mode);             /* 0x1b8b1 - mouse/panel mode switch */
/* INT 67h AH=46h / AH=41h host model */
extern u16 ems_version, ems_page_frame_seg, ems_status_error;
u16 ems_get_version_shim(u16 *version);
u16 ems_get_page_frame_shim(u16 *seg);

/* ---- 0x1309C-0x13160 bitmap helpers (far bitmap at seg:[0]=w,[2]=h, pixels +0x10) ---- */
void FUNC_13221(u16 off, u16 seg, u16 count);            /* 0x13221 - far memset 0 */
void FUNC_13129(u16 seg, u8 old_b, u8 new_b);            /* 0x13129 - replace byte value */
void FUNC_130E7(u16 seg);                                /* 0x130e7 - horizontal mirror */
void FUNC_1309C(u16 dst_off, u16 dst_seg, u16 src_off, u16 src_seg,
                u16 dst_stride, u16 src_stride, u16 rows, u16 cols); /* 0x1309c - row copy, skip NUL */
void FUNC_131D6(u16 dst_off, u16 dst_seg, u16 src_off, u16 src_seg,
                u16 dst_stride, u16 src_stride, u16 rows, u16 cols); /* 0x131d6 - row copy, only NUL */
void FUNC_13160(u16 src_seg, u16 out_off, u16 out_seg);  /* 0x13160 - intensity palette build */
void FUNC_13243(u16 seg, u16 pct_w, u16 pct_h);          /* 0x13243 - in-place rescale forward */
void FUNC_12CD8(u16 src_seg, u16 dst_seg, u16 color);     /* 0x12cd8 - bitmap header clone + clear */
void FUNC_12D1C(u16 src_off, u16 src_seg, u16 bmp_seg);    /* 0x12d1c - RLE sprite expand */
void FUNC_12DC6(u16 desc, u16 index, u16 dst_seg);         /* 0x12dc6 - EMS RLE sprite to RAM bitmap */
void FUNC_120AA(u16 seg, u16 p1, u16 p2, u16 p3, u16 p4);  /* 0x120aa - bitmap bounding box */
void FUNC_11829(u16 seg, u16 pct_w, u16 pct_h);            /* 0x11829 - scale bitmap */
u16 FUNC_115D8(u16 x0, u16 y0, u16 x1, u16 y1, u16 seg);    /* 0x115d8 - clear bitmap rect */
void FUNC_0F47D(u16 y0, u16 x0, u16 y1, u16 x1, u16 seg, u16 delta); /* 0xf47d - rect add */
void FUNC_0F51B(u16 y0, u16 x0, u16 y1, u16 x1, u16 seg, u16 oldc, u16 newc); /* 0xf51b - rect replace */
void FUNC_13527(u16 seg, u16 tint);                        /* 0x13527 - palette rebuild + remap */
void FUNC_135A9(u16 seg, u16 tint);                        /* 0x135a9 - palette rebuild + remap (sub) */
void FUNC_1362F(u16 seg, u16 tint);                        /* 0x1362f - second copy of 0x135a9 */
void FUNC_132ED(u16 seg, u16 pct_w, u16 pct_h);          /* 0x132ed - in-place rescale backwards */
u16 FUNC_136B9(u16 max);                                 /* 0x136b9 - 32-bit LFSR PRNG */
void FUNC_134B7(u16 seg, u16 threshold);                 /* 0x134b7 - threshold dither */

/* ---- 0x13B75 planar VGA blitter argument block (stack offsets in names) ---- */
typedef struct {
    u16 x, y;          /* 0x06, 0x08  destination pixel */
    u16 rows;          /* 0x0a  outer (column) count */
    u16 count;         /* 0x0c  pixels per column (high byte of CS:0x41b) */
    u16 count_step;    /* 0x0e  added to CS:0x41b each column */
    u16 dst_step;      /* 0x10  destination byte step per column */
    u16 dst_frac;      /* 0x12  destination fraction step */
    u16 dst_carry;     /* 0x14  destination carry step */
    u16 src;           /* 0x16  source offset */
    u16 src_seg;       /* 0x18  source segment */
    u16 src_step;      /* 0x1a  source step per column */
    u16 src_frac1;     /* 0x1c  source fraction (CS:0x41f) */
    u16 src_carry1;    /* 0x1e  source carry  (CS:0x41f) */
    u16 src_frac2;     /* 0x20  source fraction (CS:0x41d) */
    u16 src_carry2;    /* 0x22  source carry  (CS:0x41d) */
    u16 si_step;       /* 0x24  source step per pixel (CS:0x42d) */
    u16 bx_step;       /* 0x26  accumulator step (CS:0x425) */
    u16 bx_carry;      /* 0x28  accumulator carry (CS:0x427) */
    u16 dx_step;       /* 0x2a  accumulator step (CS:0x429) */
    u16 dx_carry;      /* 0x2c  accumulator carry (CS:0x42b) */
    s16 clip_rows;     /* 0x2e  row counter; negative = draw (CS:0x42f) */
    u16 clip_min;      /* 0x30  lower destination bound */
    u16 clip_max;      /* 0x32  upper destination bound */
} BlitParams;

void FUNC_13B75(const BlitParams *p);                    /* 0x13b75 - planar VGA blit */
u16  FUNC_12194(u16 x, u16 page, u16 rows, u16 clip, u16 prescan, u16 limit,
                u16 src, u16 src_seg); 
u16  FUNC_123C9(u16 x, u16 page, u16 rows, u16 clip, u16 prescan, u16 limit,
                u16 src, u16 src_seg);                    /* 0x123c9 - remap blit */
u16  FUNC_129E6(u16 x, u16 page, u16 rows, u16 clip, u16 prescan, u16 limit,
                u16 src);                                 /* 0x129e6 - EMS sprite blit */
void FUNC_0E7AC(u16 x, u16 page, u16 columns, u16 src, u16 src_seg); /* 0xe7ac - sprite blit */
void FUNC_0E8AC(u16 x, u16 page, u16 columns, u16 src, u16 src_seg); /* 0xe8ac - remap blit */                   /* 0x12194 - sprite blit */
void FUNC_0EA9E(u16 x, u16 page, u16 desc, u16 index); /* 0xea9e - EMS sprite blit */
void FUNC_13CF1(const BlitParams *p);                    /* 0x13cf1 - planar VGA blit with colour remap */
void FUNC_12FE1(u16 mask_ah, u16 rows, u16 src, u16 dst, u16 src_seg, u16 vseg); /* 0x12fe1 - planar column blit */
void FUNC_12F25(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12); /* 0x12f25 - planar blit setup */
void FUNC_11014(u16 a6, u16 a8, u16 aA);                   /* 0x11014 - blit bitmap descriptor */

/* ---- 0x13937-0x13ACB angle helpers (CS data area at 0x13740) ---- */
extern u8 trig_cs[0x400];
void trig_cs_load(void);                          /* copy CS tables from the image */
u16 FUNC_13990(u16 num, u16 den);                 /* 0x13990 - ratio -> angle index */
u16 FUNC_13937(s16 x, s16 y);                     /* 0x13937 - angle of vector (x,y) */
s16 FUNC_13A3D(u16 angle, s16 scale);             /* 0x13a3d - cosine-like component */
s16 FUNC_13ACB(u16 angle, s16 scale);             /* 0x13acb - sine-like component */

u16 FUNC_04F42(u16 a6, u16 a8, u16 aa);
u16 FUNC_04F5F(u16 a6, u16 a8, u16 aa);
u16 FUNC_04F7C(u16 a6, u16 a8, u16 aa, u16 ac, u16 ae);
u16 FUNC_04F9E(u16 a6, u16 a8, u16 aa, u16 ac, u16 ae, u16 a10);
u16 FUNC_04FC1(u16 a6, u16 a8, u16 aa, u16 ac, u16 ae, u16 a10);
u16 FUNC_04FE4(u16 a6, u16 a8);
u16 FUNC_05001(u16 a6, u16 a8, u16 aa);
u16 FUNC_0501F(u16 a6, u16 a8, u16 aa);
void FUNC_09958(u16 a, u16 b, u16 c, u16 d);  /* 0x9958 */
extern u16 stub_9958_args[4], stub_9958_calls;
u16  FUNC_02679(u16 dst, u16 src, u16 count); /* 0x2679 - memcpy (word-wise) */
u16  FUNC_0277A(u16 dst, u16 src, u16 len);   /* 0x277a - unresolved FILE-table entry */

u16 dos_seek2_shim(u16 handle, u16 origin, u32 offset, u16 *out_ax);
u16 dos_parse_fcb_shim(u16 psp_seg, u16 fcb_off, u16 string_off); /* AH=29h */
u16 dos_resize_max_shim(u16 seg);            /* AH=4Ah/BX=FFFFh -> BX */
u16 dos_read_cs_shim(u16 handle, u16 off, u16 count); /* AH=3Fh, DS=CS */
u32 dos_seek_end_shim(u16 handle);            /* AH=42h, origin 2 */
void exec_enter_child(u16 seg, u16 off);      /* far jump into the loader stub */
extern u16 dos_max_paras;
extern u16 dos_parse_fcb_psp, dos_parse_fcb_calls;
extern u16 dos_parse_fcb_fcb[2], dos_parse_fcb_str[2];
extern u16 exec_entered[2];
/* far call into a driver entry point (host recorder) */
extern u16 driver_call_entered[2];
extern u16 driver_call_ax, driver_call_bx, driver_call_dx;
extern u16 driver_call_result_ax, driver_call_result_bx, driver_call_result_dx;
#define DRIVER_CALL_LOG_MAX 8
extern u16 driver_call_log[DRIVER_CALL_LOG_MAX][5];  /* ax, bx, dx, seg, off */
extern unsigned driver_call_count;
void driver_entry_call(u16 seg, u16 off);
/* 0x264 record-table handler invocation (host recorder) */
#define TBL_CALL_MAX 32
extern u16 table_call_log[TBL_CALL_MAX][3];   /* {es, off, is_near} */
extern unsigned table_call_count;
void table_handler_call(u16 es, u16 off, u16 is_near);
u16 mouse_button_shim(void);                  /* int 33h/AX=3 -> BX & 3 */
/* INT 33h register recorder (mouse callback install/reset helpers). */
#define INT33_LOG_MAX 8
extern u16 int33_log[INT33_LOG_MAX][5];       /* ax, bx, cx, dx, es */
extern unsigned int33_calls;
void int33_call_shim(u16 ax, u16 bx, u16 cx, u16 dx, u16 es);
/* INT 67h register model (the VDSK page-map sequence uses AH=43h/47h/48h).
 * The hook receives AH/BX/DX, returns AX and updates BX/DX through the
 * out pointers; every call is logged. */
typedef u16 (*int67_hook_fn)(u16 ah, u16 bx, u16 dx, u16 *out_bx, u16 *out_dx);
extern int67_hook_fn int67_hook;
#define INT67_LOG_MAX 8
extern u16 int67_log[INT67_LOG_MAX][6];       /* ah, bx, dx -> ax, bx, dx */
extern unsigned int67_calls;
extern u16 int67_out_ax, int67_out_bx, int67_out_dx;
u16 int67_call_shim(u16 ah, u16 bx, u16 dx);
void ems_map_shim(u16 handle, u16 page);      /* int 67h/AX=4400..03 */
void ems_map_multi_shim(u16 handle, u16 array_off); /* AX=5000, CX=4 */
u16 ems_map_page_shim(u16 physical, u16 logical, u16 handle); /* AH=44h */
extern u16 ems_mapped[4];
extern u16 ems_mapped_handle;
extern unsigned ems_map_calls;
u16 ems_free_shim(u16 handle);                /* int 67h/AH=45 */
/* host-side recorder used by the EMS release test */
u16 ems_freed_get(unsigned i);
void ems_freed_reset(void);

/* 0x4365 - tear down subsystems, print the message and terminate.
 * 0x45e4 appends CR LF CR LF '$', prints with INT 21h/AH=09 and exits
 * through INT 21h/AH=4C.  Callers pass near strings such as
 * "Error- game file ..." (0x43d6), "RND no 0's" (0xcc84) or the
 * "Thank you for playing Master of Magic!" farewell (0x3710). */
void fatal_error(u16 message);
#define FUNC_04365 fatal_error
void FUNC_005C3(u16 a6);                      /* 0x5c3 - call 56c(0,0,a6) */
void FUNC_005D2(u16 a6);                      /* 0x5d2 - call 56c(1,0,a6) */
u32 FUNC_0056C(u16 a, u16 b, u16 c);          /* 0x56c - shared callback */
extern u16 stub_56c_args[3], stub_56c_calls;
u16 FUNC_13FF2(void);                         /* 0x13ff2 - mouse buttons */
void FUNC_06035(u16 str);                     /* 0x6035 - uppercase to '.' */
void FUNC_063FC(u16 handle, u16 page);        /* 0x63fc - EMS map 4 pages */
void FUNC_063C1(u16 handle, u16 page);        /* 0x63c1 - EMS map consecutive */
void FUNC_045E4(u16 message);                 /* 0x45e4 - print message + exit (host stub records) */

/* Error/cleanup path helpers */
void ems_free_page(u16 handle);               /* 0x629e - INT 67h AH=45h */
#define FUNC_0629E ems_free_page
void release_ems_handles(void);               /* 0x763c - free active EMS handles */
#define FUNC_0763C release_ems_handles
u16 FUNC_075B1(u16 name);                     /* 0x75b1 - find resource record */
void FUNC_04C6F(u16 id, u16 value);           /* 0x4c6f - resource error */
u16 FUNC_0486B(u16 id);                        /* 0x486b - register resource block */
void FUNC_15D7A(u16 a6, u16 a8);               /* 0x15d7a - allocate + record resource block */
void FUNC_15DFF(u16 mode);                     /* 0x15dff - write back recorded block */
void report_missing_game_file(u16 filename, u16 a8, u16 aa, u16 ac); /* 0x43d6 */
#define FUNC_043D6 report_missing_game_file
u16  FUNC_01DC4(void);                        /* 0x1dc4 - close FILE slots */
void FUNC_0E525(void);                        /* 0xe525 */
void FUNC_1E303(void);                        /* 0x1e303 */

/* ---- DOS exec path (0x303 / 0x3ac / 0x131d / 0x18bf / 0x10ee) ---- */
typedef u16 (*ExecHandler)(u16 program_path, u16 cmd_tail, u16 env_block);
u16 build_command_tail(u16 argv);             /* 0x303 */
#define FUNC_00303 build_command_tail
u16 build_environment_block(u16 env_seg, u16 program, u16 *raw_out); /* 0x3ac */
#define FUNC_003AC build_environment_block
u16 exec_program(ExecHandler handler, u16 name, u16 argv, u16 env_seg,
                 u16 flags);                 /* 0x18bf */
#define FUNC_018BF exec_program
void exec_game_file(u16 program, u16 a8, u16 aa, u16 ac, u16 ae, u16 a10); /* 0x131d */
#define FUNC_0131D exec_game_file
u16 resolve_program_path(u16 flags, u16 name);/* 0xd7e */
#define FUNC_00D7E resolve_program_path
u16 FUNC_00C20(u16 a4, u16 flags, u16 path);   /* 0xc20 - program path resolution */
u16 FUNC_00D92(u16 a4, u16 a8, u16 aa);        /* 0xd92 - resolve via env var, copy out */
u16 FUNC_00DC5(u16 a4, u16 a8, u16 aa);        /* 0xdc5 - resolve via dir prefix, copy out */
u16 heap_alloc(u16 size);                     /* 0x1a25 */
#define FUNC_01A25 heap_alloc
void FUNC_019E6(u16 block);                    /* 0x19e6 - free-list unlink */
void FUNC_01A02(u16 block);                    /* 0x1a02 - free-list insert */
void heap_free(u16 ptr);                      /* 0x1956 */
#define FUNC_01956 heap_free
u16 heap_realloc(u16 ptr, u16 size);           /* 0x1b7e */
#define FUNC_01B80 heap_realloc
u16 FUNC_01AEE(u16 block, u16 need);           /* 0x1aee - split a heap block */
u16 FUNC_01B3C(u16 bx, u16 dx, u16 cx);        /* 0x1b3c - heap split helper */
u16 FUNC_00F2A(u16 lo, u16 hi);                /* 0xf2a - move the heap break */
void heap_reset(u16 break_base);               /* test helper */
extern u16 mom_stack_pointer;                 /* emulated SP for limit checks */
u16 dos_exec(u16 program_path, u16 cmd_tail, u16 env_block); /* 0x10ee */
#define FUNC_010EE dos_exec
void pre_exec_hook(void);                     /* 0x507e -> retf stub in this build */
void wiz_pre_exec_hook(void);                 /* 0x85ac -> retf stub in this build */
void FUNC_005E4(void);                         /* 0x5e4 - far wrapper cb(0,1,0) */
u16 get_free_memory_kb(void);                  /* 0x463a */
#define FUNC_0463A get_free_memory_kb
void update_min_free_memory(void);             /* 0x4471 */
#define FUNC_04471 update_min_free_memory
void lbx_error(u16 msg, u16 id, u16 entry, u16 needed); /* 0x5e76 */
#define FUNC_05E76 lbx_error
void FUNC_20A9F(u16 index);                   /* 0x20a9f - sound driver error message */
void FUNC_20831(void);                        /* 0x20831 */
void FUNC_0DB57(void);                        /* 0xdb57 - write animation data file */
void FUNC_1EA6A(u16 off, u16 seg);             /* 0x1ea6a */
extern u16 stub_1ea6a_args[2];
void FUNC_140DC(void);                        /* 0x140dc - mouse teardown/reset */
u16  FUNC_14018(void);                        /* 0x14018 - wait for mouse release */
u16  FUNC_14038(void);                        /* 0x14038 - mouse init/setup */
void FUNC_14124(void);                        /* 0x14124 - mouse callback setup */
void FUNC_14159(void);                        /* 0x14159 - mouse callback setup */
void FUNC_1460E(u16 cx_x, u16 dx_y, u16 bx_buttons); /* 0x1460e - mouse event */
void FUNC_1418E(u16 bx, u16 cx, u16 dx); /* 0x1418e - mouse callback handler */
void FUNC_208AE(void);                        /* 0x208ae */
void FUNC_07606(void);                        /* 0x7606 */
s16 FUNC_00AD2(u16 ax, u16 dx, u16 bx, u16 cx); /* 0xad2 - packed 20-bit compare */

void FUNC_03F48(u16 v);                  /* 0x3f48 - timing wait */
void FUNC_03F7E(u16 delay_ticks);       /* 0x3f7e - tick wait / input gate */

/* VGA plane memory shim + graphics command queue (0x14xxx) */
u16 vga_rd16(u16 seg, u16 off);
void vga_wr16(u16 seg, u16 off, u16 v);
void vga_wr8(u16 seg, u16 off, u8 v);
u8 vga_rd8(u16 seg, u16 off);
extern u32 mom_vga_palette[256];
const u8 *mom_vram(void);
const u8 *mom_vram_plane(int plane);
void FUNC_14648(u16 arg1, u16 arg2);     /* 0x14648 - capture VRAM into queue */
void FUNC_147F9(u16 x, u16 y);           /* 0x147f9 - capture rect into queue */
void FUNC_1471B(u16 x, u16 y);           /* 0x1471b - capture words into second queue */
void FUNC_148CB(void);                   /* 0x148cb - restore VRAM from queue */
void FUNC_1495B(void);                   /* 0x1495b - restore VRAM from command list */
void FUNC_149EF(void);                   /* 0x149ef - same into the 0xA800 buffer */
void FUNC_0E547(void);                   /* 0xe547 - copy page + refresh cursor */

/* --- numeric formatting wrappers --- */
u16 FUNC_02612(s16 value, u16 dst, u16 radix);        /* 0x2612 - itoa */
u16 FUNC_025B3(u16 name_off);                          /* 0x25b3 - getenv */
u16 FUNC_0263A(u16 lo, u16 hi, u16 dst, u16 radix);   /* 0x263a - ultoa */
u16 FUNC_02654(u16 lo, u16 hi, u16 dst, u16 radix);   /* 0x2654 - ltoa */

/* Borland exit-chain walker (0x220) */
void FUNC_00220(u16 list_start, u16 list_end);
void FUNC_00264(u16 es, u16 si, u16 di); /* 0x0264 - record-table handler walk */
void FUNC_00163(void);                  /* 0x0163 - process DS:0x52AC table */
void FUNC_001B0(void);                  /* 0x001b0 - save interrupt vectors */
void FUNC_005C3(u16 a6);                /* 0x005c3 */
void FUNC_03209(u16 a6, u16 a8, u16 aa);/* 0x03209 - game setup driver */
void FUNC_00000(void);                  /* 0x00000 - program entry */
void FUNC_00554(u16 drive, u16 result_ptr);     /* 0x00554 - DOS select disk (INT 21h/0Eh) */
u16 dos_select_disk_shim(u16 drive);           /* host shim: records DL, returns AX */
extern u16 dos_select_drive, dos_select_ax;
extern u16 dos_current_drive;
/* INT 21h AH=44h ioctl (host model) */
extern u16 dos_ioctl_dx, dos_ioctl_shim_result, dos_ioctl_error;
u16 dos_ioctl_shim(u16 handle, u16 al, u16 cx, u16 *dx);
/* INT 21h AH=25h/35h interrupt vectors (host model, vectors 0..7) */
extern u16 dos_ivt[0x100][2];
void dos_get_vector_shim(u16 n, u16 *off, u16 *seg);
void dos_set_vector_shim(u16 n, u16 off, u16 seg);
u16 dos_write_far_shim(u16 handle, u16 seg, u16 off, u16 count);
/* INT 21h AH=36h free disk space (host model: AX result) */
extern u16 dos_disk_free_ax, dos_disk_free_drive;
u16 dos_disk_free_shim(u16 drive);

/* ---- Recovered functions (address = original relative-linear entry) ---- */
/* 0x2c8 - abs() */
s16 FUNC_002C8(s16 a6);                 /* 0x002c8 - abs() */
u16 FUNC_002A5(u16 off, u16 len);       /* 0x002a5 - DOS write to stderr */
void FUNC_0019E(u16 status);            /* 0x0019e - terminate (INT 21h/4Ch) */
extern u16 exit_status_recorded;       /* status of the last 0x19e */
void FUNC_002AD(void);                  /* 0x002ad - stderr message + 0x5d2(3) */
void FUNC_00176(void);                  /* 0x00176 - data-segment checksum */
u16 FUNC_02FDB(u16 s);                  /* 0x02fdb - strlen */
u16 FUNC_02F79(u16 dst, u16 src);       /* 0x02f79 - strcpy */
u16 FUNC_02F40(u16 dst, u16 src);       /* 0x02f40 - strcat */
u16 FUNC_02FF5(u16 dst, u16 src, u16 n);/* 0x02ff5 - strncpy */
u16 FUNC_03021(u16 s);                  /* 0x03021 - strupr */
s16 FUNC_02F9B(u16 a, u16 b);           /* 0x02f9b - stricmp */
u16 FUNC_00976(u16 letter, u16 flags, u16 base, u16 dst, u16 lo, u16 hi);
                                        /* 0x00976 - long-to-ascii (near, ret 12) */

u16 FUNC_00781(s16 v);                  /* 0x00781 - direction/terrain lookup */
s16 FUNC_007BA(s16 v);                  /* 0x007ba */
u16 FUNC_007CC(u16 idx);                /* 0x007cc */

/* ---- 0xCD80-0xD198: memory primitives + bit arrays ---- */
void near_memcpy(u16 dst, u16 src, u16 count);           /* 0xcd80 */
#define FUNC_0CD80 near_memcpy
void near_mem_min(u16 dst, u16 src, u16 count);          /* 0xcda8 */
#define FUNC_0CDA8 near_mem_min
void near_memzero(u16 dst, u16 count);                   /* 0xcdd9 */
#define FUNC_0CDD9 near_memzero
void near_memset(u16 dst, u16 count, u16 value);         /* 0xce00 */
#define FUNC_0CE00 near_memset
void array_delete_row(u16 index, u16 base, u16 elem, u16 count); /* 0xce28 */
#define FUNC_0CE28 array_delete_row
void array_shift_rows_far(u16 index, u16 base, u16 seg, u16 elem, u16 count); /* 0xce9e */
#define FUNC_0CE9E array_shift_rows_far
void far_mem_min(u16 dst, u16 dst_seg, u16 src, u16 src_seg, u16 count); /* 0xceff */
#define FUNC_0CEFF far_mem_min
void far_memzero(u16 dst, u16 seg, u16 count);           /* 0xcf4e */
#define FUNC_0CF4E far_memzero
void far_memset(u16 dst, u16 seg, u16 count, u16 value); /* 0xcf85 */
#define FUNC_0CF85 far_memset
void swap_words(u16 a, u16 b);                           /* 0xcfbd */
#define FUNC_0CFBD swap_words
void swap_bytes(u16 a, u16 b, u16 count);                /* 0xcfdf */
#define FUNC_0CFDF swap_bytes
void far_memcpy(u16 dst, u16 dst_seg, u16 src, u16 src_seg, u16 count); /* 0xd012 */
#define FUNC_0D012 far_memcpy
void FUNC_00615(u16 src_off, u16 src_seg, u16 dst_off, u16 dst_seg, u16 count); /* 0x615 */
u16 bitarray_test_far(u16 index, u16 ptr, u16 seg);      /* 0xd080 */
#define FUNC_0D080 bitarray_test_far
void bitarray_set_far(u16 index, u16 ptr, u16 seg);      /* 0xd0ad */
#define FUNC_0D0AD bitarray_set_far
void bitarray_clear_far(u16 index, u16 ptr, u16 seg);    /* 0xd0da */
#define FUNC_0D0DA bitarray_clear_far
u16 bitarray_test(u16 index, u16 ptr);                   /* 0xd10d */
#define FUNC_0D10D bitarray_test
void bitarray_set(u16 index, u16 ptr);                   /* 0xd144 */
#define FUNC_0D144 bitarray_set
void bitarray_toggle(u16 index, u16 ptr);                /* 0xd16e */
#define FUNC_0D16E bitarray_toggle
void set_4332_globals(u16 v4332, u16 v4334, u16 v4336, u16 v4338); /* 0xd198 */
#define FUNC_0D198 set_4332_globals

/* Borland C++ runtime message/far-pointer table (data at 0x21d05). */
#define MOM_RT_MSG_TABLE 0x21d05

/* Borland overlay stub/manager table in the WIZARDS main image: the
 * `int 3Fh; dw index` stub records and their metadata (segment table,
 * file offsets, sizes).  Data, not code; the FUNC entries seeded inside it
 * are mapped here in interior.h. */
#define WIZ_OVR_STUB_TABLE 0x24110

/* ---- appended overlay section (overlay.c), self-contained batch ---- */
void OVR_046F8(void);
void OVR_046FD(void);
void OVR_0EC85(void);
void OVR_1814B(void);
void OVR_11D4B(void);
void OVR_16B89(void);
void OVR_06120(u16 a6);
void OVR_0DEAE(u16 a6, s16 a8, s16 a10, u16 aC);
void OVR_1442E(void);
void OVR_1644B(void);
void OVR_16BC0(u16 a6, u16 a8);
u16  OVR_0E6DC(u16 a6, u16 a8, u16 aA);
u16  OVR_0E738(u16 a6, u16 a8);
u16  OVR_17073(u16 a6);
void OVR_14466(void);
u16  OVR_0E1FF(u16 a6, u16 a8, u16 aA);
u16  OVR_0E66C(u16 a6, u16 a8, u16 aA);
u16  OVR_0E77B(u16 a6, u16 a8, u16 aA);
u16  OVR_0E7C6(u16 a6, u16 a8, u16 aA);
u16  OVR_0E82F(u16 a6, u16 a8, u16 aA);
u16  OVR_0E890(u16 a6, u16 a8, u16 aA);
u16  OVR_0E8FE(u16 a6, u16 a8, u16 aA);
u16  OVR_0E949(u16 a6, u16 a8, u16 aA);
u16  OVR_0E994(u16 a6, u16 a8, u16 aA);
u16  OVR_0E9DF(u16 a6, u16 a8, u16 aA);
u16  OVR_0EA3C(u16 a6, u16 a8, u16 aA);
u16  OVR_0742F(u16 a6);
u16  OVR_134DF(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10,
              u16 a12, u16 a14);
void OVR_1420A(void);
void OVR_07779(u16 a6, u16 a8, u16 aA);
u16  OVR_12E94(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10,
               u16 a12, u16 a14);
void OVR_04F89(void);
u16  OVR_0EBF9(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);
void OVR_14A0D(void);
void OVR_14AA7(void);
void OVR_04234(u16 a6);
u16  OVR_0EA92(u16 a6, u16 a8, u16 aA);
u16  OVR_0EB98(u16 a6, u16 a8, u16 aA);
void OVR_0DC4A(void);
void OVR_044D9(void);
void OVR_17A2F(void);
void OVR_17A67(void);
void OVR_17A9F(void);
void OVR_17AD7(void);
void OVR_17B0E(void);
void OVR_046B9(u16 a6, u16 a8, u16 aA);
extern u16 stub_102_calls;
extern u16 stub_c27_args[2], stub_c27_calls;
extern u16 stub_b14_args[64], stub_b14_calls;
extern u16 stub_128_args[16], stub_128_calls;

/* ---- second overlay batch (recon_ovr.c) ---- */
u16  OVR_04702(void);
u16  OVR_18150(void);
void OVR_183A3(void);
void OVR_11D56(void);
void OVR_11DA0(void);
void OVR_10264(u16 a6, u16 a8);
void OVR_10974(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12,
               u16 a14, u16 a16, u16 a18, u16 a1A, u16 a1C, u16 a1E);
void OVR_103F4(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12,
               u16 a14, u16 a16, u16 a18, u16 a1A, u16 a1C, u16 a1E);
void FUNC_00C27(u16 a, u16 b);
void FUNC_00B22(void);
u16  OVR_08997(u16 a6, u16 a8);
u16  OVR_170D5(u16 a6, u16 a8);
extern u16 stub_0a663_result;
extern u16 stub_088c_args[2], stub_088c_calls;
extern u16 stub_067a_args[2], stub_067a_calls, stub_067a_result;
extern u16 stub_00e48_args[3], stub_00e48_calls;
extern u16 stub_01daa_result;
extern u16 stub_00f62_args[6], stub_00f62_calls;
extern u16 stub_00479_args[3], stub_00479_calls;
u16  OVR_0DACF(u16 a6);
u16  OVR_0DB31(u16 a6);
u16  OVR_0DBBD(u16 a6);
u16  OVR_0E243(u16 a6);
u16  OVR_0EF40(void);
extern u16 stub_00d1c_calls;
extern u16 stub_0081c_args[5], stub_0081c_calls;
extern u16 stub_0180d_arg, stub_0180d_calls;
void OVR_0D674(u16 a6);
void OVR_0E585(void);
void OVR_01714(u16 a6);
extern u16 stub_01c8d_calls;
extern u16 stub_01ba0_args[4], stub_01ba0_calls;
extern u16 stub_015e5_args[3], stub_015e5_calls;
void OVR_10151(u16 a6, u16 a8, u16 aA);
void OVR_0F1A1(void);
void OVR_0F402(void);
void OVR_11C03(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10);
void OVR_015CA(void);
void OVR_07292(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12);
void OVR_181D0(void);
void OVR_1650D(void);
void OVR_14552(void);
void OVR_10BAB(void);
void OVR_0E2A5(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10);
void OVR_06846(u16 a6);
void OVR_0615E(u16 a6);
void OVR_07519(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10,
               u16 a12, u16 a14);
void OVR_06AD9(u16 a6);
void OVR_14163(void);
void OVR_0084F(void);
u16  OVR_00740(void);
void OVR_10617(void);
void OVR_00B9C(void);
u16  OVR_00968(void);
extern u16 stub_01c35_args[4], stub_01c35_calls;
extern u16 stub_02fdd_args[3], stub_02fdd_calls;
u16  OVR_00556(void);
void OVR_053E5(void);
extern u16 stub_00cd4_args[5], stub_00cd4_calls, stub_00cd4_result;
extern u16 stub_00d56_arg, stub_00d56_calls, stub_00d56_result;
extern u16 stub_01aa5_arg, stub_01aa5_calls, stub_01aa5_result;
extern u16 stub_01ab9_arg, stub_01ab9_calls, stub_01ab9_result;
extern u16 stub_008cc_args[4], stub_008cc_calls;
extern u16 stub_016d3_args[3], stub_016d3_calls;
extern u16 stub_0098d_args[5], stub_0098d_calls;
extern u16 stub_00a3d_arg, stub_00a3d_calls;

/* Interior labels of reconstructed routines (see interior.h). */
#include "interior.h"

/* ---- shared declarations for the overlay reconstruction batches ---- */
void FUNC_015E5(u16 a, u16 b, u16 c);
void OVR_ALT_00974(u16 a, u16 b);
void FUNC_009F9(u16 a, u16 b);
u16  FUNC_00522(u16 a, u16 b, u16 c);
u16  FUNC_0053F(u16 a, u16 b, u16 c);
void OVR_ALT_010EE(u16 count, u16 list);      /* 0x10ee - Set_Mouse_List */
void FUNC_06A75(void);
void FUNC_0A55B(u16 a, u16 b, u16 c);
void FUNC_0A58B(void);
void FUNC_0A59E(void);
void FUNC_004BA(void);
void FUNC_00AB4(void);
u16  FUNC_0A663(void);
void FUNC_00974(u16 a, u16 b, u16 c);
void FUNC_0A5B7(void);
void OVR_045E1(void);
void FUNC_0081C(u16 a, u16 b, u16 c, u16 d, u16 e);
void FUNC_00D1C(void);
u16  FUNC_00479(u16 a, u16 b, u16 c);
void FUNC_00F62(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f);
u16  FUNC_01DAA(void);
u16  FUNC_0088C(u16 a, u16 b);
u16  FUNC_0067A(u16 a, u16 b);
void FUNC_00E48(u16 a, u16 b, u16 c);
u16  FUNC_00CD4(u16 a, u16 b, u16 c, u16 d, u16 e);
u16  FUNC_05D6B(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f);
u16  FUNC_05FF9(u16 a);
void FUNC_07D24(u16 a);
u16  FUNC_07CDA(void);
void FUNC_021E9(void);
void OVR_ALT_2EF41(void);
void FUNC_00D2E(u16 a, u16 b, u16 c);
void FUNC_00EEF(void);
u16  FUNC_012C2(u16 a, u16 b, u16 c);
void FUNC_0188D(u16 a, u16 b);
void FUNC_02FA4(u16 a, u16 b, u16 c);
void FUNC_0088A(u16 a, u16 b, u16 c, u16 d);
void FUNC_00D4D(u16 a, u16 b, u16 c);
u16  FUNC_048E3(u16 a1, u16 a2, u16 a3, u16 a4, u16 a5, u16 a6,
                u16 a7, u16 a8, u16 a9, u16 a10);
void FUNC_01BD6(u16 a);
void FUNC_01A4F(u16 a);
void FUNC_01C8D(void);
void FUNC_01BA0(u16 a, u16 b, u16 c, u16 d);
u16  FUNC_01AA5(u16 a);
u16  FUNC_01AB9(u16 a);
void FUNC_008CC(u16 a, u16 b, u16 c, u16 d);
void FUNC_016D3(u16 a, u16 b, u16 c);
void FUNC_0098D(u16 a, u16 b, u16 c, u16 d, u16 e);
void FUNC_00A3D(u16 a);
u16  FUNC_00D56(u16 a);
u16  FUNC_00439(u16 a, u16 b);
void FUNC_037B9(u16 a, u16 b, u16 c);
void OVR_ALT_00976(u16 a);
void FUNC_01C35(u16 a, u16 b, u16 c, u16 d);
void FUNC_02FDD(u16 a, u16 b, u16 c);
void FUNC_00923(void);
void FUNC_015AE(u16 a);
void FUNC_00F19(u16 a, u16 b, u16 c, u16 d, u16 e);
void FUNC_00EAC(void);
void FUNC_00C4A(u16 a, u16 b);
void FUNC_00AEC(void);
void FUNC_04020(void);
void FUNC_00D18(u16 a, u16 b, u16 c);
void FUNC_00F9F(u16 a, u16 b, u16 c);
void FUNC_00D88(u16 a, u16 b, u16 c);
void FUNC_0096B(u16 a);
void FUNC_0197F(void);
void FUNC_00F32(void);
u16  FUNC_0042E(u16 a);
u16  FUNC_00465(u16 a);
void FUNC_019D9(void);
void FUNC_00A0A(u16 a, u16 b);
void FUNC_00D34(void);
void FUNC_00B09(void);
void OVR_183F0(void);
u16  OVR_0EFB0(u16 a6);
u16  FUNC_05C1B(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f);
u16  FUNC_01264(u16 a, u16 b);
void OVR_0DEEC(u16 a6);
void OVR_0336A(void);
void OVR_ALT_021D2(u16 a, u16 b);
void OVR_ALT_009FB(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f);
void OVR_09F71(void);
void OVR_0D6E3(u16 a6);
void OVR_0D0C3(u16 a6, u16 a8, u16 aA);
void FUNC_0055D(u16 a, u16 b, u16 c, u16 d);
void OVR_05014(u16 a6);
u16  OVR_2D64C(u16 a, u16 b, u16 c);
u16  OVR_2D718(u16 a, u16 b);
u16  OVR_2D6BC(u16 a, u16 b, u16 c);
void OVR_17690(void);
void FUNC_03892(u16 a, u16 b);
void FUNC_03907(void);
void FUNC_0196D(u16 a);
void FUNC_0061E(u16 a);
void FUNC_0064C(u16 a);
void OVR_08A17(void);
void OVR_0640B(u16 a6);
void OVR_16C31(u16 a6);
void OVR_18592(void);
void OVR_11DA0(void);
void OVR_10264(u16 a6, u16 a8);
void OVR_10974(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12,
               u16 a14, u16 a16, u16 a18, u16 a1A, u16 a1C, u16 a1E);
void OVR_103F4(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12,
               u16 a14, u16 a16, u16 a18, u16 a1A, u16 a1C, u16 a1E);
void FUNC_00C27(u16 a, u16 b);
void FUNC_00B22(void);
void OVR_045AE(void);
void FUNC_00102(void);
void FUNC_00D75(void);
void FUNC_00128(u16 a);

void OVR_10E17(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10,
               u16 a12, u16 a14, u16 a16);              /* 0x3fdf7 */
void OVR_10E4D(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10,
               u16 a12, u16 a14, u16 a16, u16 a18, u16 a1A, u16 a1C,
               u16 a1E);                               /* 0x3fe2d */
void OVR_11208(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12,
               u16 a14, u16 a16, u16 a18, u16 a1A, u16 a1C, u16 a1E,
               u16 a20);                               /* 0x401e8 */

/* Opaque main-image alternate entries used by the overlay batch 4. */
void FUNC_019D4(void);                                  /* 0x19d4 */
void FUNC_00851(u16 a, u16 b);                          /* 0x851 - retf */
u16  FUNC_00778(u16 a, u16 b);                          /* 0x778 */
void FUNC_0110D(u16 a, u16 b, u16 c, u16 d, u16 e);     /* 0x110d */
void FUNC_019CF(void);                                  /* 0x19cf */
void FUNC_00F0D(u16 *a, u16 *b);                        /* 0xf0d - order a pair */
u32  FUNC_00B85(void);                                  /* 0xb85 - context get */
void FUNC_00B74(u16 a, u16 b);                          /* 0xb74 - context set */
void FUNC_00A63(u16 x1, u16 y1, u16 x2, u16 y2, u16 pat); /* 0xa63 - patterned line */
u16  OVR_ALT_00BD4(u16 a);                              /* 0xbd4 - random 1..a */
u16  OVR_ALT_00BD4_3(u16 a, u16 b, u16 c);              /* 0xbd4 - three-arg entry */
void OVR_111B3(void);                                   /* 0x40193 */
u16  FUNC_00EB6(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f, u16 g); /* 0xeb6 */
void OVR_171D0(u16 a6);                                 /* 0x461b0 */
void OVR_011C7(void);                                   /* 0x301a7 */
u16  OVR_00D70(void);                                   /* 0x2fd50 */
u16  FUNC_01AAF(u16 a);                                 /* 0x1aaf */
void OVR_04686(void);                                   /* 0x33666 */
void OVR_0D1A3(u16 a6);                                 /* 0x3c183 */
u16  FUNC_0237C(void);                                  /* 0x237c */
void OVR_02050(void);                                   /* 0x31030 */
void OVR_0FA31(void);                                   /* 0x3ea11 */
void FUNC_019FE(u16 a, u16 b);                          /* 0x19fe */
void OVR_17BD0(u16 a6);                                 /* 0x46bb0 */
void OVR_00000(void);                                   /* 0x2ef41 */
u16  OVR_0180D(void);                                   /* 0x307ed */
void FUNC_021A6(void);                                  /* 0x21a6 */
u16  FUNC_06387(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f, u16 g, u16 h,
                u16 i, u16 j, u16 k);                   /* 0x6387 */
void OVR_ALT_00EFB(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f); /* 0xefb */
void FUNC_00407(void);                                  /* 0x407 */
void FUNC_00412(void);                                  /* 0x412 */
void FUNC_01A64(u16 a);                                 /* 0x1a64 */
void FUNC_0403A(u16 a, u16 *b, u16 *c, u16 *d, u16 *e); /* 0x403a */
void FUNC_03CA6(u16 a);                                 /* 0x3ca6 */
void OVR_038FF(void);                                   /* 0x38ff */
void OVR_0364B(void);                                   /* 0x3262b */
u16  OVR_02BEF(void);                                   /* 0x31bcf */
void FUNC_00B9F(u16 a, u16 b, u16 c, u16 d);             /* 0xb9f */
u16  FUNC_01B20(u16 a1, u16 a2, u16 a3, u16 a4, u16 a5, u16 a6,
                u8 *a7, u8 *a8, u8 *a9);                /* 0x1b20 */
u16  FUNC_0055C(u16 a, u16 b, u16 c, u16 d, u16 e);      /* 0x55c */
void FUNC_01C20(void);                                  /* 0x1c20 */
u16  FUNC_00C89(u16 a, u16 b, u16 c, u16 d);            /* 0xc89 */
u16  FUNC_03E5B(void);                                  /* 0x3e5b */
u16  FUNC_019B6(u16 a, u16 b, u16 c);                   /* 0x19b6 */
u16  FUNC_004EB(u16 a);                                 /* 0x4eb */
u32  FUNC_0087C(u16 a);                                 /* 0x87c */
u16  FUNC_00849(u16 a);                                 /* 0x849 */
u16  FUNC_01CA0(u16 a);                                 /* 0x1ca0 */
u16  FUNC_01D4A(u16 a);                                 /* 0x1d4a */
u16  OVR_12190(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12,
               u16 a14, u16 a16);                      /* 0x41170 */

/* ---- WIZARDS.EXE (src/wiz_recon*.c) ---------------------------------
 * W-prefixed names keep the child program's functions distinct from
 * MAGIC's.  Near accessors WRD8/WRD16/... use WIZ_DS_BASE once the test
 * harness switched the context. */
#define WIZ_NEAR_ADDR(off) ((unsigned)(WIZ_DS_BASE + (u16)(off)))
#define WRD8(off)   mom_rd8(WIZ_NEAR_ADDR(off))
#define WRD16(off)  mom_rd16(WIZ_NEAR_ADDR(off))
#define WWR8(off,v) mom_wr8(WIZ_NEAR_ADDR(off), (u8)(v))
#define WWR16(off,v) mom_wr16(WIZ_NEAR_ADDR(off), (u16)(v))

/* shared with MAGIC.EXE (instruction-identical aliases) */
u16  WFUNC_0503D(u16 seg, u16 off);                     /* == 0x4719 peekw */
u16  WFUNC_03C37(u16 dst, u16 src);                     /* == 0x2f79 strcpy */
void WFUNC_0507D(u16 seg, u16 off, u16 val);            /* == 0x4759 pokew */
void WFUNC_05068(u16 seg, u16 off, u8 val);             /* == 0x4744 pokeb */
u16  WFUNC_032D0(s16 value, u16 dst, u16 radix);        /* == 0x2612 itoa */
u8   WFUNC_05029(u16 seg, u16 off);                     /* == 0x4705 peekb */
u32  WFUNC_00634(u32 dividend, u32 divisor);            /* == 0x634 ldiv */
u16  WFUNC_05811(u16 dst_off, u16 dst_seg, u16 src_off, u16 src_seg);
                                                       /* == 0x4eed far strcpy */
void WFUNC_04C89(u16 message);                          /* == 0x4365 fatal_error */
s16  WFUNC_03C59(u16 a, u16 b);                         /* == 0x2f9b stricmp */
u32  WFUNC_006E2(u32 v, u8 cl);                         /* == 0x6e2 long << */
u16  WFUNC_03C99(u16 s);                                /* == 0x2fdb strlen */
u16  WFUNC_057BC(u16 buf_seg, u16 count, u16 handle);   /* == 0x4e98 read */
u16  WFUNC_002A5(u16 off, u16 len);                     /* == 0x2a5 stderr write */
u16  WFUNC_00879(u16 ch);                               /* == 0x852 printable test */
void WFUNC_047F5(void);                                 /* == 0x363a empty body */
void WFUNC_04F02(void);                                 /* == 0x45de video mode 3 */

/* WIZARDS-only bodies */
s16  WFUNC_007A8(u16 index);                            /* 0x7a8 - index clamp + table */
u16  WFUNC_0E90D(void);                                 /* 0xe90d - DS:0x7876 */
void WFUNC_0FD8A(void);                                 /* 0xfd8a - page segment */
void WFUNC_04846(void);                                 /* 0x4846 - BIOS mem size cache */
void WFUNC_04438(void);                                 /* 0x4438 */
void WFUNC_042CF(void);                                 /* 0x42cf */
void WFUNC_043C3(void);                                 /* 0x43c3 */
void WFUNC_044A7(void);                                 /* 0x44a7 */
void WFUNC_0DD31(u16 a6, u16 a8, u16 aA, u16 aC);        /* 0xdd31 */
u16  WFUNC_02271(ExecHandler handler, u16 name, u16 argv, u16 env_seg, u16 flags); /* 0x2271 */
u16  WFUNC_0BF78(u16 x, u16 y, u16 width, u16 str);                      /* 0xbf78 */
u16  WFUNC_0C2A8(u16 width, u16 str);                                    /* 0xc2a8 */
void WFUNC_04470(void);                                 /* 0x4470 */
u16  WFUNC_15DEA(void);                                 /* 0x15dea - DS:0x78c2 */
u16  WFUNC_15DF5(void);                                 /* 0x15df5 - DS:0x78c4 */
void WFUNC_15B2C(void);                                 /* 0x15b2c - park 0x78bc */
void WFUNC_15B44(void);                                 /* 0x15b44 - restore 0x78bc */
u16  WFUNC_03BFE(u16 dst, u16 src);                     /* 0x3bfe - strcat */
u16  WFUNC_0B86A(u16 text);                             /* 0xb86a - text width */
u16  WFUNC_01470(u16 dst, u16 src);                     /* 0x1470 - copy, return end */
void WFUNC_0FDAF(void);                                /* 0xfdaf - flip video page */
/* DOS wrappers */
u16  WFUNC_007E1(u16 v);                                /* 0x7e1 - report + return */
u32  WFUNC_00A37(u16 handle, u16 off_lo, u16 off_hi, u16 origin); /* 0xa37 - lseek */
u16  WFUNC_00EF0(u16 path_off);                         /* 0xef0 - delete file */
u16  WFUNC_02238(u16 handle, u16 al, u16 dx, u16 cx);   /* 0x2238 - ioctl */
u16  WFUNC_0297C(u16 seg, u16 paras);                   /* 0x297c - resize memory */
u16  WFUNC_02A21(u16 path_off, u16 mode, u16 attr);     /* 0x2a21 - file attributes */
u16  WFUNC_02A64(u16 handle);                           /* 0x2a64 - close handle */
u16  WFUNC_03356(u16 attrib, u16 path_off);             /* 0x3356 - create file */
/* simple DS setters */
void WFUNC_16542(void);                                /* 0x16542 - [0x8242]=0 */
void WFUNC_16549(void);                                /* 0x16549 - [0x8244]=1 */
void WFUNC_0A635(void);                                /* 0xa635 - [0x783e]=1 */
void WFUNC_0C434(void);                                /* 0xc434 - [0x7842]=0 */
void WFUNC_0CAC8(void);                                /* 0xcac8 - [0x7844]=-1 */
void WFUNC_0E902(void);                                /* 0xe902 - [0x7876]=1 */
void WFUNC_17704(void);                                /* 0x17704 - [0x8272]=1 */
void WFUNC_1770F(void);                                /* 0x1770f - [0x8272]=0 */
void WFUNC_1771A(void);                                /* 0x1771a - [0x8274]=1 */
void WFUNC_17725(void);                                /* 0x17725 - [0x8274]=0 */
void WFUNC_1CD23(void);                                /* 0x1cd23 - [0x826a]=0 */
void WFUNC_1FAAE(void);                                /* 0x1faae - [0x8256]=-1 */
void WFUNC_1FB15(void);                                /* 0x1fb15 - [0x824a]=0 */
void WFUNC_1FB20(void);                                /* 0x1fb20 - [0x824a]=1 */

/* 0x1FFCA/0x20002 dispatch cluster (counterpart of MAGIC's 0x1E70C/0x1E744);
 * the fixed-key thunk run 0x20781-0x2098B is in wiz_recon.c - these are its
 * recovered entries. */
u32 WFUNC_1FFCA(u16 index, u16 key);         /* 0x1ffca - dispatch lookup */
u32 WFUNC_20002(u16 index, u16 key);         /* 0x20002 - lookup wrapper */
u32 WFUNC_20781(u16 index);                 /* 0x20781 - key 0x65 */
u32 WFUNC_20884(u16 index);                 /* 0x20884 - key 0x7b */
u32 WFUNC_2088A(u16 index);                 /* 0x2088a - key 0x85 */
u32 WFUNC_20896(u16 index);                 /* 0x20896 - key 0x7d */
u32 WFUNC_2089C(u16 index);                 /* 0x2089c - key 0x7e */
u32 WFUNC_208C6(u16 index);                 /* 0x208c6 - key 0x96 */
u32 WFUNC_208CC(u16 index);                 /* 0x208cc - key 0x97 */
u32 WFUNC_208D2(u16 index);                 /* 0x208d2 - key 0x98 */
u32 WFUNC_208D8(u16 index);                 /* 0x208d8 - key 0x99 */
u32 WFUNC_208DE(u16 index);                 /* 0x208de - key 0x9a */
u32 WFUNC_208E4(u16 index);                 /* 0x208e4 - key 0x9b */
u32 WFUNC_208EA(u16 index);                 /* 0x208ea - key 0x9c */
u32 WFUNC_20902(u16 index);                 /* 0x20902 - key 0xaa */
u32 WFUNC_20908(u16 index);                 /* 0x20908 - key 0xab */
u32 WFUNC_20914(u16 index);                 /* 0x20914 - key 0xae */
u32 WFUNC_2091A(u16 index);                 /* 0x2091a - key 0xaf */
u32 WFUNC_20926(u16 index);                 /* 0x20926 - key 0xb1 */


/* ---- MAGIC-side helpers referenced from wiz_recon.c ---------------------- */
u16  FUNC_00F5B(u16 v);                                  /* 0xf5b - stack limit wrapper */
void FUNC_10DB5(u16 a6, u16 a8, u16 aA, u16 *aC, u16 *aE, u16 *a10,
                u16 *a12, u16 *a14, u16 *a16, u16 *a18, u16 *a1A); /* 0x10db5 */

/* further WIZARDS reconstructions (src/wiz_recon.c) */
void WFUNC_00541(u16 out_off);                                           /* 0x541 */
void WFUNC_00176(void);                                                  /* 0x176 */
void WFUNC_0019E(u16 status);                                            /* 0x19e */
void WFUNC_001B0(void);                                                  /* 0x1b0 */
void WFUNC_001F3(void);                                                  /* 0x1f3 */
void WFUNC_00220(u16 list_start, u16 list_end);                          /* 0x220 */
void WFUNC_00264(u16 es, u16 si, u16 di);                                /* 0x264 */
s16  WFUNC_002C8(s16 a6);                                                /* 0x2c8 */
u32  WFUNC_005FE(u32 a, u32 b);                                          /* 0x5fe */
void WFUNC_00615(u16 src_off, u16 src_seg, u16 dst_off, u16 dst_seg, u16 count);
u32  WFUNC_006DF(u32 v, u8 cl);                                          /* 0x6df */
u32  WFUNC_00703(u32 v, u8 cl);                                          /* 0x703 */
u32  WFUNC_00721(u16 ax, u16 dx, u16 bx, u16 cx);                        /* 0x721 */
u32  WFUNC_00AE2(u32 a, u32 b);                                          /* 0xae2 */
s16  WFUNC_00AF9(u16 ax, u16 dx, u16 bx, u16 cx);                        /* 0xaf9 */
u16  WFUNC_00B47(u16 dst, u16 src);                                      /* 0xb47 */
u16  WFUNC_01499(u16 v);                                                 /* 0x1499 */
u16  WFUNC_014BB(u16 seg, u16 bytes);                                    /* 0x14bb */
u16  WFUNC_014EC(u16 v);                                                 /* 0x14ec */
u32  WFUNC_01DF8(u16 block_seg, u16 size);                               /* 0x1df8 */
u16  WFUNC_0253D(u16 block, u16 need);                                   /* 0x253d */
u16  WFUNC_02F49(u16 fp);                                                /* 0x2f49 */
u16  WFUNC_03337(u16 dst, u16 src, u16 count);                           /* 0x3337 */
u16  WFUNC_039D5(u16 len, u16 src, u16 dst);                             /* 0x39d5 */
u16  WFUNC_03CB3(u16 dst, u16 src, u16 n);                               /* 0x3cb3 */
u16  WFUNC_03CDF(u16 s);                                                 /* 0x3cdf */
void WFUNC_04903(void);                                                  /* 0x4903 */
u16  WFUNC_04980(u16 path_off);                                          /* 0x4980 */
u32  WFUNC_04996(u16 pattern);                                           /* 0x4996 */
u32  WFUNC_049FE(u16 pattern);                                           /* 0x49fe */
u16  WFUNC_04A4C(u16 drive);                                             /* 0x4a4c */
void WFUNC_04A83(u16 out_off);                                           /* 0x4a83 */
u16  WFUNC_04AB0(u16 pattern, u16 out_name);                             /* 0x4ab0 */
void WFUNC_04CB5(u16 value);                                             /* 0x4cb5 */
void WFUNC_04EA9(u16 col, u16 row, u16 attr_lo, u16 attr_hi, u16 str_off, u16 str_seg);
void WFUNC_04F08(u16 message);                                           /* 0x4f08 */
void WFUNC_04F35(u16 str);                                               /* 0x4f35 */
void WFUNC_04F7C(void);                                                  /* 0x4f7c */
void WFUNC_04F85(void);                                                  /* 0x4f85 */
u16  WFUNC_04F8E(u16 paras);                                             /* 0x4f8e */
u16  WFUNC_04FC6(u16 paras);                                             /* 0x4fc6 */
void WFUNC_04FE5(u16 seg);                                               /* 0x4fe5 */
u16  WFUNC_05002(u16 seg);                                               /* 0x5002 */
u32  WFUNC_0504F(u16 seg, u16 off);                                      /* 0x504f */
void WFUNC_05092(u16 seg, u16 off, u32 val);                             /* 0x5092 */
void WFUNC_052C2(u16 seg);                                               /* 0x52c2 */
void WFUNC_052F0(u16 seg);                                               /* 0x52f0 */
u16  WFUNC_053E7(u16 seg);                                               /* 0x53e7 */
u16  WFUNC_054ED(u16 seg);                                               /* 0x54ed */
u32  WFUNC_05520(u16 v);                                                 /* 0x5520 */
u32  WFUNC_05543(u16 a6, u16 a8);                                        /* 0x5543 */
u16  WFUNC_05736(u16 name_off);                                          /* 0x5736 */
u16  WFUNC_05756(u16 handle);                                            /* 0x5756 */
u16  WFUNC_0576A(u16 off_lo, u16 off_hi, u16 handle);                    /* 0x576a */
u32  WFUNC_05793(u16 handle);                                            /* 0x5793 */
u16  WFUNC_057E9(u16 buf_off, u16 count, u16 handle);                    /* 0x57e9 */
void WFUNC_06959(u16 str);                                               /* 0x6959 */
u16  WFUNC_06AF4(void);                                                  /* 0x6af4 */
u16  WFUNC_06B10(void);                                                  /* 0x6b10 */
u16  WFUNC_06B2C(u16 handle);                                            /* 0x6b2c */
u16  WFUNC_06B50(u16 handle, u16 name_off);                              /* 0x6b50 */
u16  WFUNC_06B8C(u16 buf_off, u16 handle);                               /* 0x6b8c */
void WFUNC_06CE5(u16 handle, u16 page);                                  /* 0x6ce5 */
u16  WFUNC_06F0A(u16 arg);                                               /* 0x6f0a */
u16  WFUNC_06F1C(u16 arg);                                               /* 0x6f1c */
u16  WFUNC_06F2F(u16 name, u16 mode);                                    /* 0x6f2f */
u16  WFUNC_07143(u16 a, u16 b, u16 c);                                   /* 0x7143 */
u16  WFUNC_0715C(u16 a, u16 b, u16 c);                                   /* 0x715c */
u16  WFUNC_07176(u16 name, u16 entry, u16 reload, u16 reg_name);         /* 0x7176 */
u16  WFUNC_07359(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12); /* 0x7359 */
u16  WFUNC_0737E(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12); /* 0x737e */
u16  WFUNC_073A4(u16 name, u16 entry, u16 reload, u16 reg_name,
                 u16 off_lo, u16 off_hi, u16 len_lo, u16 len_hi);         /* 0x73a4 */
u16  WFUNC_07D2C(u16 name, u16 entry, u16 buf, u16 offset, u16 length,
                 u16 elem_size);                                        /* 0x7d2c */
u16  WFUNC_0808A(u16 a6, u16 name, u16 mode);                            /* 0x808a */
u16  WFUNC_07869(u16 handle, u16 name, u16 entry, u16 block, u16 mode, u16 flag);
void WFUNC_08C95(u16 x, u16 y, u16 x2, u16 y2, u16 hi_color, u16 lo_color);
void WFUNC_08CF6(u16 x, u16 y, u16 w, u16 h, u16 color);                 /* 0x8cf6 */
void WFUNC_08DE2(u16 x, u16 y, u16 x2, u16 y2, u16 c_out_hi, u16 c_in_hi, u16 c_out_lo, u16 c_in_lo);
void WFUNC_0AE9A(u16 str);                                               /* 0xae9a */
void WFUNC_0C4F7(u16 str);                                               /* 0xc4f7 */
void WFUNC_0C880(void);                                                  /* 0xc880 */
void WFUNC_0D507(void);                                                  /* 0xd507 */
u16  WFUNC_0DFFD(u16 x1, u16 y1, u16 x2, u16 y2);                        /* 0xdffd */
u16  WFUNC_0E048(u16 x1, u16 y1, u16 x2, u16 y2, u16 off);               /* 0xe048 */
void WFUNC_0E87E(u16 block, u16 data_off);                               /* 0xe87e */
void WFUNC_1072F(u16 dst_seg, u16 src_seg);                              /* 0x1072f */
void WFUNC_10776(u16 width, u16 height, u16 seg);                        /* 0x10776 */
u16  WFUNC_10CB6(u16 w, u16 h, u16 seg, u16 color);                      /* 0x10cb6 */
void WFUNC_10EDC(u16 seg);                                               /* 0x10edc */
void WFUNC_10F13(u16 a6, u16 a8, u16 aa);                                /* 0x10f13 */
void WFUNC_1132C(u16 a6, u16 a8);                                        /* 0x1132c */
void WFUNC_12673(u16 a6, u16 a8, u16 aA, u16 *aC, u16 *aE, u16 *a10, u16 *a12, u16 *a14, u16 *a16, u16 *a18, u16 *a1A);
void WFUNC_128D2(u16 a6, u16 a8, u16 aA);                                /* 0x128d2 */
u16  WFUNC_12E96(u16 x0, u16 y0, u16 x1, u16 y1, u16 seg);               /* 0x12e96 */
u16  WFUNC_12F7C(u16 a6, u16 a8, u16 aA);                                /* 0x12f7c */
u16  WFUNC_12F9C(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);                /* 0x12f9c */
u16  WFUNC_12FCF(u16 seg, u16 table, u16 divisor, u16 lo, u16 hi);       /* 0x12fcf */
void WFUNC_130E7(u16 seg, u16 pct_w, u16 pct_h);                         /* 0x130e7 */
u16  WFUNC_13544(u16 seg);                                               /* 0x13544 */
void WFUNC_135D4(u16 seg);                                               /* 0x135d4 */
void WFUNC_13968(u16 seg, u16 p_min_outer, u16 p_min_inner, u16 p_size_outer, u16 p_size_inner);
void WFUNC_14596(u16 src_seg, u16 dst_seg, u16 color);                   /* 0x14596 */
void WFUNC_14ADF(u16 off, u16 seg, u16 count);                           /* 0x14adf */
u16  WFUNC_158D6(void);                                                  /* 0x158d6 */
void WFUNC_15E2B(u16 x, u16 y);                                          /* 0x15e2b */
u32  WFUNC_2075B(u16 slot);                                              /* 0x2075b */
u16  WFUNC_20B65(u16 x);                                                 /* 0x20b65 */
void WFUNC_20C53(u16 bx_arg, u16 dx_arg);                                /* 0x20c53 */
u16  WFUNC_21068(void);                                                  /* 0x21068 */
void WFUNC_212A8(u16 ptr_off, u16 ptr_seg, u16 target);                  /* 0x212a8 */
u16  WFUNC_22B83(u16 seg, u16 bp, u16 ax, u16 dx, u16 cx);               /* 0x22b83 */
u16  WFUNC_22B8F(u16 seg, u16 bp, u16 ax, u16 dx, u16 cx);               /* 0x22b8f */
u16  WFUNC_22BD1(u16 seg);                                               /* 0x22bd1 */
u32  WFUNC_22BDD(u16 seg);                                               /* 0x22bdd */
u32  WFUNC_20865(u16 i);                                                 /* 0x20865 */
u32  WFUNC_2086C(u16 i);                                                 /* 0x2086c */
u32  WFUNC_20872(u16 i);                                                 /* 0x20872 */
u32  WFUNC_20878(u16 i);                                                 /* 0x20878 */
u32  WFUNC_2087E(u16 i);                                                 /* 0x2087e */
u32  WFUNC_20890(u16 i);                                                 /* 0x20890 */
u32  WFUNC_208A2(u16 i);                                                 /* 0x208a2 */
u32  WFUNC_208A8(u16 i);                                                 /* 0x208a8 */
u32  WFUNC_208AE(u16 i);                                                 /* 0x208ae */
u32  WFUNC_208B4(u16 i);                                                 /* 0x208b4 */
u32  WFUNC_208BA(u16 i);                                                 /* 0x208ba */
u32  WFUNC_208C0(u16 i);                                                 /* 0x208c0 */
u32  WFUNC_208F0(u16 i);                                                 /* 0x208f0 */
u32  WFUNC_208F6(u16 i);                                                 /* 0x208f6 */
u32  WFUNC_208FC(u16 i);                                                 /* 0x208fc */
u32  WFUNC_2090E(u16 i);                                                 /* 0x2090e */
u32  WFUNC_20920(u16 i);                                                 /* 0x20920 */
u32  WFUNC_2092C(u16 i);                                                 /* 0x2092c */
u32  WFUNC_20932(u16 i);                                                 /* 0x20932 */
u32  WFUNC_20938(u16 i);                                                 /* 0x20938 */
u32  WFUNC_2093E(u16 i);                                                 /* 0x2093e */
u32  WFUNC_20944(u16 i);                                                 /* 0x20944 */
u32  WFUNC_2094A(u16 i);                                                 /* 0x2094a */
u32  WFUNC_20950(u16 i);                                                 /* 0x20950 */
u32  WFUNC_20956(u16 i);                                                 /* 0x20956 */
u32  WFUNC_2095C(u16 i);                                                 /* 0x2095c */
u32  WFUNC_20962(u16 i);                                                 /* 0x20962 */
u32  WFUNC_20968(u16 i);                                                 /* 0x20968 */
u32  WFUNC_2096E(u16 i);                                                 /* 0x2096e */
u32  WFUNC_20974(u16 i);                                                 /* 0x20974 */
u32  WFUNC_2097A(u16 i);                                                 /* 0x2097a */
u32  WFUNC_20980(u16 i);                                                 /* 0x20980 */
u32  WFUNC_20986(u16 i);                                                 /* 0x20986 */
void WFUNC_050AB(void);                                                  /* 0x50ab */
void WFUNC_050B6(void);                                                  /* 0x50b6 */
void WFUNC_050C1(void);                                                  /* 0x50c1 */
void WFUNC_06996(u16 v);                                                 /* 0x6996 */
u16  WFUNC_06CDA(void);                                                  /* 0x6cda */
u16  WFUNC_08080(void);                                                  /* 0x8080 */
void WFUNC_084C6(void);                                                  /* 0x84c6 */
void WFUNC_0863F(u16 v);                                                 /* 0x863f */
void WFUNC_09C2F(u16 v);                                                 /* 0x9c2f */
u16  WFUNC_0D4EA(void);                                                  /* 0xd4ea */
void WFUNC_0F891(void);                                                  /* 0xf891 */
u16  WFUNC_1589A(void);                                                  /* 0x1589a */
u16  WFUNC_158A5(void);                                                  /* 0x158a5 */
void WFUNC_17730(u16 a, u16 b);                                          /* 0x17730 */
void WFUNC_1BFD3(void);                                                  /* 0x1bfd3 */
void WFUNC_1FAFC(void);                                                  /* 0x1fafc */
u16  WFUNC_007F3(u16 v);                                                 /* 0x7f3 */
u16  WFUNC_00818(u16 v);                                                 /* 0x818 */
u16  WFUNC_0082A(u16 v);                                                 /* 0x82a */
u16  WFUNC_00805(u16 v);                                                 /* 0x805 */
u16  WFUNC_0096C(u16 p);                                                 /* 0x96c */
u16  WFUNC_0097C(u16 p);                                                 /* 0x97c */
u16  WFUNC_0098C(u16 handle);                                            /* 0x98c */
void WFUNC_0336F(u16 handle);                                            /* 0x336f */
void WFUNC_047FA(void);                                                  /* 0x47fa */
void WFUNC_04841(void);                                                  /* 0x4841 */
void WFUNC_36516(void);                                                  /* 0x36516 */
void WFUNC_36B9F(void);                                                  /* 0x36b9f */
void WFUNC_36BA4(void);                                                  /* 0x36ba4 */
void WFUNC_36BA9(void);                                                  /* 0x36ba9 */
void WFUNC_36BAE(void);                                                  /* 0x36bae */
void WFUNC_36BB3(void);                                                  /* 0x36bb3 */
void WFUNC_36BB8(void);                                                  /* 0x36bb8 */
void WFUNC_36BE5(void);                                                  /* 0x36be5 */
void WFUNC_36BEA(void);                                                  /* 0x36bea */
void WFUNC_36C49(void);                                                  /* 0x36c49 */
void WFUNC_370F6(void);                                                  /* 0x370f6 */
void WFUNC_3771B(void);                                                  /* 0x3771b */
void WFUNC_37720(void);                                                  /* 0x37720 */
void WFUNC_379D2(void);                                                  /* 0x379d2 */
void WFUNC_368B5(void);                                                  /* 0x368b5 */
void WFUNC_36CEF(void);                                                  /* 0x36cef */
void WFUNC_370FB(void);                                                  /* 0x370fb */
void WFUNC_37C31(u32 dividend, u32 divisor, u16 flags);                   /* 0x37c31 */
void WFUNC_37C4E(u32 dividend, u32 divisor, u16 flags);                   /* 0x37c4e */
void WFUNC_37C63(u32 dividend, u32 divisor, u16 flags);                   /* 0x37c63 */
void WFUNC_37C81(u32 dividend, u32 divisor, u16 flags);                   /* 0x37c81 */
void WFUNC_37EF0(void);                                                  /* 0x37ef0 */
void WFUNC_37EF5(void);                                                  /* 0x37ef5 */

/* WIZARDS batch 2 (src/wiz_recon.c) */
u16  WFUNC_0083C(u16 v);                                                 /* 0x83c */
u16  WFUNC_00867(u16 v);                                                 /* 0x867 */
u16  WFUNC_00892(u16 v);                                                 /* 0x892 */
u16  WFUNC_008A4(u16 v);                                                 /* 0x8a4 */
u16  WFUNC_008B6(u16 v);                                                 /* 0x8b6 */
u16  WFUNC_008C8(u16 v);                                                 /* 0x8c8 */
u16  WFUNC_0084E(u16 v);                                                 /* 0x84e */
u16  WFUNC_02172(u16 v);                                                 /* 0x2172 */
void WFUNC_02435(u16 bx);                                                /* 0x2435 */
void WFUNC_02451(u16 bx);                                                /* 0x2451 */
u16  WFUNC_0ADF5(void);                                                  /* 0xadf5 */
u16  WFUNC_0AE0A(void);                                                  /* 0xae0a */
u16  WFUNC_0AE1F(void);                                                  /* 0xae1f */
u16  WFUNC_0AE34(void);                                                  /* 0xae34 */
void WFUNC_15E84(u16 a, u16 b);                                          /* 0x15e84 */
void WFUNC_16524(void);                                                  /* 0x16524 */
void WFUNC_16550(void);                                                  /* 0x16550 */
u16  WFUNC_20B3F(void);                                                  /* 0x20b3f */
u16  WFUNC_20B4E(void);                                                  /* 0x20b4e */
u16  WFUNC_21293(u16 index);                                             /* 0x21293 */
u16  WFUNC_21505(void);                                                  /* 0x21505 */
u16  WFUNC_22BB5(void);                                                  /* 0x22bb5 */

/* WIZARDS batch 3 (src/wiz_recon.c) */
void WFUNC_0D4DE(void);                                                  /* 0xd4de */
u16  WFUNC_0FDA0(void);                                                  /* 0xfda0 */
void WFUNC_1598C(void);                                                  /* 0x1598c */
u16  WFUNC_15E41(void);                                                  /* 0x15e41 */
u16  WFUNC_15E4C(void);                                                  /* 0x15e4c */
u16  WFUNC_15E57(void);                                                  /* 0x15e57 */
void WFUNC_17747(void);                                                  /* 0x17747 */
u16  WFUNC_178BC(void);                                                  /* 0x178bc */
u16  WFUNC_178C6(void);                                                  /* 0x178c6 */
u16  WFUNC_178D0(void);                                                  /* 0x178d0 */
u16  WFUNC_178DA(void);                                                  /* 0x178da */
u16  WFUNC_1D165(void);                                                  /* 0x1d165 */
u16  WFUNC_1D297(void);                                                  /* 0x1d297 */
void WFUNC_1FAA3(u16 v);                                                 /* 0x1faa3 */

/* WIZARDS batch 4 (src/wiz_recon.c) */
u16  WFUNC_002D6(u16 a, u16 b);                                          /* 0x2d6 */
u32  WFUNC_013D1(u16 row, u16 col);                                      /* 0x13d1 */
void WFUNC_027F4(u16 start, u16 end, u16 out);                           /* 0x27f4 */
u32  WFUNC_0D559(void);                                                  /* 0xd559 */
void WFUNC_0D57D(void);                                                  /* 0xd57d */
void WFUNC_0D8E1(u16 p1, u16 p2);                                        /* 0xd8e1 */
void WFUNC_15EA2(u16 a, u16 b, u16 c);                                   /* 0x15ea2 */
void WFUNC_1616E(void);                                                  /* 0x1616e */
void WFUNC_1D2A1(u16 index);                                             /* 0x1d2a1 */
void WFUNC_1D2D0(u16 index);                                             /* 0x1d2d0 */
void WFUNC_1FAB9(u16 a, u16 b, u16 c);                                   /* 0x1fab9 */
u16  WFUNC_20D15(void);                                                  /* 0x20d15 */

/* WIZARDS batch 5 (src/wiz_recon.c) */
u32  WFUNC_06A76(u16 fd_unused, u16 off_lo, u16 off_hi, u16 origin);     /* 0x6a76 */
void WFUNC_088A7(void);                                                  /* 0x88a7 */
void WFUNC_08F77(u16 str_off);                                           /* 0x8f77 */
void WFUNC_0D548(u16 lo, u16 hi);                                        /* 0xd548 */
void WFUNC_0FD78(void);                                                  /* 0xfd78 */
u16  WFUNC_15E62(void);                                                  /* 0x15e62 */
u16  WFUNC_15E73(void);                                                  /* 0x15e73 */
void WFUNC_1AFDE(u16 a, u16 b);                                          /* 0x1afde */
void WFUNC_1D153(u16 v);                                                 /* 0x1d153 */
void WFUNC_1FAE9(void);                                                  /* 0x1fae9 */

/* WIZARDS batch 6 (src/wiz_recon.c) */
u16  WFUNC_014F8(u16 v);                                                 /* 0x14f8 */
u16  WFUNC_01508(void);                                                  /* 0x1508 */
u16  WFUNC_04F5E(void);                                                  /* 0x4f5e */
void WFUNC_06BC2(u16 handle);                                            /* 0x6bc2 */
void WFUNC_08F88(void);                                                  /* 0x8f88 */
void WFUNC_0D4F3(void);                                                  /* 0xd4f3 */
void WFUNC_0D638(u16 s);                                                 /* 0xd638 */
void WFUNC_0D66E(u16 s);                                                 /* 0xd66e */
void WFUNC_0D6A4(u16 dst, u16 src, u16 count);                           /* 0xd6a4 */
void WFUNC_0D6FD(u16 dst, u16 count);                                    /* 0xd6fd */
void WFUNC_0D724(u16 dst, u16 count, u16 value);                         /* 0xd724 */
void WFUNC_0D74C(u16 index, u16 base, u16 elem, u16 count);              /* 0xd74c */
void WFUNC_0D7C2(u16 index, u16 base, u16 seg, u16 elem, u16 count);     /* 0xd7c2 */
void WFUNC_0D872(u16 dst, u16 seg, u16 count);                           /* 0xd872 */
void WFUNC_0D8A9(u16 dst, u16 seg, u16 count, u16 value);                /* 0xd8a9 */
void WFUNC_0D936(u16 dst, u16 dst_seg, u16 src, u16 src_seg, u16 count); /* 0xd936 */
void WFUNC_11392(u16 seg);                                               /* 0x11392 */
u16  WFUNC_113A9(u16 seg);                                               /* 0x113a9 */
u16  WFUNC_113BE(u16 seg);                                               /* 0x113be */
u16  WFUNC_113D3(u16 seg);                                               /* 0x113d3 */
u16  WFUNC_113E7(u16 seg);                                               /* 0x113e7 */
void WFUNC_1952B(void);                                                  /* 0x1952b */
void WFUNC_06787(u16 s);                                                 /* 0x6787 */
void WFUNC_08361(void);                                                  /* 0x8361 */
void WFUNC_09C62(u8 value);                                              /* 0x9c62 */
void WFUNC_09C7A(u16 value);                                             /* 0x9c7a */
void WFUNC_175F0(void);                                                  /* 0x175f0 */
void WFUNC_1760C(void);                                                  /* 0x1760c */
void WFUNC_17628(void);                                                  /* 0x17628 */
void WFUNC_1D282(u16 selector);                                          /* 0x1d282 */

/* WIZARDS batch 7 (src/wiz_recon.c) */
u16  WFUNC_00B1A(u16 handle, u16 buf, u16 count);                        /* 0xb1a */
s16  WFUNC_00EC4(s16 c);                                                 /* 0xec4 */
u16  WFUNC_01661(u16 near_str, u16 far_off, u16 far_seg);                /* 0x1661 */
u16  WFUNC_02A3C(u16 handle);                                            /* 0x2a3c */
u16  WFUNC_02DDD(void);                                                  /* 0x2ddd */
u16  WFUNC_06A18(u16 off, u16 seg, u16 count, u16 elem);                 /* 0x6a18 */
u16  WFUNC_06A47(u16 off, u16 seg, u16 count, u16 elem);                 /* 0x6a47 */
void WFUNC_09C3A(u16 delta);                                             /* 0x9c3a */
void WFUNC_0C9BB(u16 from, u16 to);                                      /* 0xc9bb */
void WFUNC_0C9DE(u16 from, u16 to);                                      /* 0xc9de */
void WFUNC_0DA68(u16 index, u16 base);                                   /* 0xda68 */
u16  WFUNC_158B0(void);                                                  /* 0x158b0 */

/* WIZARDS batch 8 (src/wiz_recon.c) */
u16  WFUNC_00514(u16 dta_off);                                           /* 0x514 */
u16  WFUNC_02637(u16 half_of);                                           /* 0x2637 */
void WFUNC_09C92(u16 src);                                               /* 0x9c92 */
u16  WFUNC_0AE66(void);                                                  /* 0xae66 */
void WFUNC_0C43F(u16 a, u16 b, u16 c, u16 d);                            /* 0xc43f */
void WFUNC_0CA00(u16 from, u16 to);                                      /* 0xca00 */
u16  WFUNC_0D9A4(u16 index, u16 ptr_off, u16 ptr_seg);                   /* 0xd9a4 */
void WFUNC_0D9D1(u16 index, u16 ptr_off, u16 ptr_seg);                   /* 0xd9d1 */
void WFUNC_0D9FE(u16 index, u16 ptr_off, u16 ptr_seg);                   /* 0xd9fe */
u16  WFUNC_0DA31(u16 index, u16 base);                                   /* 0xda31 */
u16  WFUNC_15ECC(u16 x, u16 y, u16 selector);                            /* 0x15ecc */

/* WIZARDS batch 9 (src/wiz_recon.c) */
u16  WFUNC_034D9(u16 path_off, u16 flags);                               /* 0x34d9 */
void WFUNC_06D20(u16 first_page, u16 handle);                            /* 0x6d20 */
void WFUNC_090E4(u16 index, u16 row, u8 value);                          /* 0x90e4 */
void WFUNC_09349(u16 count, u16 seed);                                   /* 0x9349 */
void WFUNC_0D6CC(u16 dst, u16 src, u16 count);                           /* 0xd6cc */
void WFUNC_0D903(u16 a, u16 b, u16 count);                               /* 0xd903 */
void WFUNC_149E7(u16 seg, u8 match, u8 repl);                            /* 0x149e7 */
void WFUNC_157FC(u16 count, u16 base);                                   /* 0x157fc */

/* WIZARDS batch 10 (src/wiz_recon.c) */
void WFUNC_08850(s16 x1, s16 y1, s16 x2, s16 y2);                        /* 0x8850 */
void WFUNC_1495A(u16 dst_off, u16 dst_seg, u16 src_off, u16 src_seg,
                 u16 dst_stride, u16 src_stride, u16 rows, u16 cols);    /* 0x1495a */
void WFUNC_14A94(u16 dst_off, u16 dst_seg, u16 src_off, u16 src_seg,
                 u16 dst_stride, u16 src_stride, u16 rows, u16 cols);    /* 0x14a94 */
void WFUNC_149A5(u16 seg);                                               /* 0x149a5 */
u16  WFUNC_17821(s16 index);                                             /* 0x17821 */
u16  WFUNC_1786E(s16 index);                                             /* 0x1786e */

/* WIZARDS batch 11 (src/wiz_recon.c) */
u16  WFUNC_004C6(u16 path_off, u16 attr);                                /* 0x4c6 */
void WFUNC_0CA35(void);                                                 /* 0xca35 */

/* WIZARDS batch 12 (src/wiz_recon.c) */
u16  WFUNC_004A9(u16 path_off, u16 out_off);                             /* 0x4a9 */
void WFUNC_0AE49(u16 delta, u16 src_off, u16 src_seg);                   /* 0xae49 */
u16  WFUNC_13516(void);                                                  /* 0x13516 */
void WFUNC_1352C(u16 v);                                                 /* 0x1352c */
u16  WFUNC_0C51D(void);                                                  /* 0xc51d */
void WFUNC_0CA54(void);                                                 /* 0xca54 */
void WFUNC_0DA92(u16 index, u16 base);                                   /* 0xda92 */
u16  WFUNC_15B6B(void);                                                  /* 0x15b6b */
void WFUNC_15E00(u16 x, u16 y);                                          /* 0x15e00 */
void WFUNC_1FBAF(void);                                                  /* 0x1fbaf */
u16  WFUNC_220BB(void);                                                  /* 0x220bb */

/* WIZARDS batch 13 (src/wiz_recon.c) */
u16  WFUNC_0279F(u16 a1, u16 a2, u16 a3, u16 a4);                         /* 0x279f */
u16  WFUNC_07ED5(u16 name);                                              /* 0x7ed5 */
void WFUNC_07F2A(void);                                                 /* 0x7f2a */
u16  WFUNC_08940(u16 x, u16 y, u8 value);                                 /* 0x8940 */
void WFUNC_0A69C(u8 panel);                                             /* 0xa69c */
void WFUNC_0CA80(u16 from, u16 rows, u16 src_off);                        /* 0xca80 */
void WFUNC_10026(u16 src_seg);                                          /* 0x10026 */
void WFUNC_15840(u16 x, u16 y);                                          /* 0x15840 */
u32  WFUNC_201FD(u32 dividend, u32 divisor);                             /* 0x201fd */

/* WIZARDS batch 14 (src/wiz_recon.c) */
void WFUNC_09D01(u8 value);                                             /* 0x9d01 */
void WFUNC_09D78(void);                                                 /* 0x9d78 */
void WFUNC_0C483(u16 x, u16 y, u16 size_seg);                            /* 0xc483 */
void WFUNC_20CC0(void);                                                 /* 0x20cc0 */
u16  WFUNC_03271(u16 name);                                              /* 0x3271 */
u16  WFUNC_06A9C(void);                                                  /* 0x6a9c */

/* WIZARDS batch 15 (src/wiz_recon.c) */
void WFUNC_0A640(void);                                                 /* 0xa640 */
void WFUNC_0A64E(void);                                                 /* 0xa64e */
void WFUNC_0A675(void);                                                 /* 0xa675 */
void WFUNC_0D823(u16 dst, u16 dst_seg, u16 src, u16 src_seg, u16 count); /* 0xd823 */
void WFUNC_220EF(void);                                                 /* 0x220ef */

/* WIZARDS batch 16 (src/wiz_recon.c) */
void WFUNC_09DE6(void);                                                 /* 0x9de6 */
void WFUNC_0CE18(void);                                                 /* 0xce18 */
void WFUNC_10E7D(u16 seg, u8 colour);                                    /* 0x10e7d */
u16  WFUNC_02AD4(u16 handle);                                            /* 0x2ad4 */

/* WIZARDS batch 17 (src/wiz_recon.c) */
u16  WFUNC_0099D(u16 letter, u16 flags, u16 base, u16 dst, u16 lo, u16 hi); /* 0x99d */
u16  WFUNC_069A1(u16 path_off, u16 mode);                                 /* 0x69a1 */
void WFUNC_06BDC(u16 dst_off, u16 dst_seg, u16 ems_off_lo, u16 ems_off_hi,
                 u16 count, u16 handle);                                 /* 0x6bdc */
void WFUNC_06C5B(u16 src_off, u16 src_seg, u16 ems_off_lo, u16 ems_off_hi,
                 u16 count, u16 handle);                                 /* 0x6c5b */
void WFUNC_0CC9F(u16 lower_ptr, u16 upper_ptr);                          /* 0xcc9f */
void WFUNC_0E8A7(u16 row, u16 dst_off);                                  /* 0xe8a7 */

/* WIZARDS batch 18 (src/wiz_recon.c) */
void WFUNC_05145(s16 value);                                            /* 0x5145 */
void WFUNC_162AD(void);                                                 /* 0x162ad */
void WFUNC_21FD8(u16 level);                                            /* 0x21fd8 */

/* WIZARDS batch 19 (src/wiz_recon.c) */
void WFUNC_03312(u16 lo, u16 hi, u16 dst, u16 base);                     /* 0x3312 */
void WFUNC_00A1A(u16 a4, u16 a6);                                        /* 0xa1a */
void WFUNC_082C7(u16 src_seg);                                           /* 0x82c7 */
void WFUNC_082E9(u16 dst_seg);                                           /* 0x82e9 */
void WFUNC_0830B(u16 off, u16 count);                                    /* 0x830b */
void WFUNC_08336(u16 off, u16 count);                                    /* 0x8336 */

/* WIZARDS batch 20 (src/wiz_recon.c): resident dispatch/timer cluster */
void WFUNC_0486C(u16 ticks);                                            /* 0x486c */
void WFUNC_1FB2B(void);                                                 /* 0x1fb2b */
void WFUNC_200EB(void);                                                 /* 0x200eb */
void WFUNC_2012E(void);                                                 /* 0x2012e */
void WFUNC_2017A(void);                                                 /* 0x2017a */
void WFUNC_201AA(u16 reload);                                           /* 0x201aa */
void WFUNC_201D3(u16 delay);                                            /* 0x201d3 */
void WFUNC_20248(void);                                                 /* 0x20248 */
void WFUNC_202DD(void);                                                 /* 0x202dd */
void WFUNC_20328(u16 a6, u16 a8);                                       /* 0x20328 */
u16  WFUNC_2038D(u16 far_off, u16 far_seg);                              /* 0x2038d */
void WFUNC_20458(u16 slot);                                             /* 0x20458 */
void WFUNC_204A1(void);                                                 /* 0x204a1 */
void WFUNC_204BF(u16 slot);                                             /* 0x204bf */
void WFUNC_20505(u16 slot);                                             /* 0x20505 */
void WFUNC_2054B(u16 slot, u16 reload_lo, u16 reload_hi);               /* 0x2054b */
void WFUNC_205A0(u16 slot, u16 divisor, u16 divisor_hi);                /* 0x205a0 */
void WFUNC_205E1(u16 slot, u16 delay);                                  /* 0x205e1 */
u16  WFUNC_2061D(void);                                                 /* 0x2061d */
u16  WFUNC_20631(u16 info_off, u16 info_seg);                            /* 0x20631 */
void WFUNC_20714(u16 slot);                                             /* 0x20714 */
u32  WFUNC_2075B(u16 slot);                                             /* 0x2075b */
void WFUNC_20787(u16 slot, u16 a8, u16 aa, u16 ac, u16 ae);             /* 0x20787 */
u32  WFUNC_20839(u16 slot, u16 a6, u16 a8);                              /* 0x20839 */
void WFUNC_16358(u16 a6, u16 a8);                                       /* 0x16358 */
void WFUNC_1644F(u16 x, u16 y, u16 record);                             /* 0x1644f */
void WFUNC_16219(void);                                                 /* 0x16219 */
void WFUNC_15FD9(u16 x, u16 y);                                         /* 0x15fd9 */

/* WIZARDS batch 21 (src/wiz_recon.c) */
void WFUNC_00163(void);                                                 /* 0x163 */
void WFUNC_07F60(void);                                                 /* 0x7f60 */
u16  WFUNC_02514(u16 seg_inc);                                           /* 0x2514 */
u16  WFUNC_06A8C(void);                                                 /* 0x6a8c */
void WFUNC_084D1(void);                                                 /* 0x84d1 */
void WFUNC_1A93A(u16 index);                                            /* 0x1a93a */
void WFUNC_1BD70(u16 index);                                            /* 0x1bd70 */
void WFUNC_1BEA2(u16 index);                                            /* 0x1bea2 */
void WFUNC_1BFF6(u16 v);                                                /* 0x1bff6 */
void WFUNC_0DABC(u16 a6, u16 a8, u16 aa, u16 ac);                       /* 0xdabc */
u16  WFUNC_032F8(u16 a6, u16 a8, u16 aa, u16 ac);                        /* 0x32f8 */
u16  WFUNC_147B8(u16 si, u16 handle);                                    /* 0x147b8 */
void WFUNC_1035C(u16 x, u16 page, u16 desc, u16 index);                  /* 0x1035c */
u16  WFUNC_17F59(u16 out);                                              /* 0x17f59 */
u16  WFUNC_178E4(void);                                                 /* 0x178e4 */
u16  WFUNC_02620(u16 a6);                                               /* 0x2620 */
u16  WFUNC_13F80(u16 x, u16 page, u16 rows, u16 clip, u16 prescan,
                 u16 limit, u16 desc, u16 index);                       /* 0x13f80 */
void WFUNC_0E9FE(u16 x, u16 page, u16 desc, u16 index);                  /* 0xe9fe */
void WFUNC_113FC(u16 a6, u16 a8, u16 aA, u16 aC);                        /* 0x113fc */
u16  WFUNC_1147D(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10,
                 u16 a12, u16 a14, u16 a16, u16 a18, u16 a1A);           /* 0x1147d */
u16  WFUNC_1051F(u16 si);                                                /* 0x1051f */
u16  WFUNC_0EBC5(u16 si);                                                /* 0xebc5 */
void WFUNC_232D2(void);                                                 /* 0x232d2 */
u16  WFUNC_22D1B(u16 a6, u16 a8, u16 aA);                               /* 0x22d1b */
u16  WFUNC_2326D(u16 a6, u16 a8, u16 aA);                               /* 0x2326d */
u16  WFUNC_234AD(u16 a6, u16 a8, u16 aA, u16 aC);                       /* 0x234ad */
void WFUNC_23585(void);                                                 /* 0x23585 */
void WFUNC_15A17(void);                                                 /* 0x15a17 */
u32  WFUNC_020A7(u32 size);                                             /* 0x20a7 */
u16  WFUNC_03BE3(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);               /* 0x3be3 */
void WFUNC_01741(u16 a6);                                               /* 0x1741 */

/* WIZARDS batch 25 (src/wiz_recon.c) */
void WFUNC_00554(u16 drive, u16 result_ptr);                           /* 0x554 */
void WFUNC_005C3(u16 a6);                                               /* 0x5c3 */
void WFUNC_005D2(u16 a6);                                               /* 0x5d2 */
u16  WFUNC_00B6D(u16 buf_off, u16 drive);                               /* 0xb6d */
u16  WFUNC_04917(u16 drive);                                            /* 0x4917 */
void WFUNC_04D95(void);                                                 /* 0x4d95 */
void WFUNC_0DEB9(u16 dst_seg);                                          /* 0xdeb9 */
void WFUNC_361A0(void);                                                 /* 0x361a0 */
u16  WFUNC_20FE8(void);                                                 /* 0x20fe8 */

/* WIZARDS batch 26 (src/wiz_recon.c) */
u16  WFUNC_004E1(u16 pattern, u16 attr, u16 dta_off);                   /* 0x4e1 */
u32  WFUNC_00643(u32 dividend, u32 divisor);                           /* 0x643 */
void WFUNC_01CB1(u16 seg);                                             /* 0x1cb1 */
void WFUNC_01CDA(u16 seg);                                             /* 0x1cda */
void WFUNC_01BDD(u16 dx);                                              /* 0x1bdd */
void WFUNC_01C40(u16 dx);                                              /* 0x1c40 */
void WFUNC_01D11(u16 a6, u16 a8);                                      /* 0x1d11 */
u16  WFUNC_01FF2(u16 a4, u16 a6);                                       /* 0x1ff2 */
u16  WFUNC_02068(u16 lo, u16 hi);                                       /* 0x2068 */

/* WIZARDS batch 27 (src/wiz_recon.c): the stdio cluster */
u16  WFUNC_02C4D(void);                                                 /* 0x2c4d */
u16  WFUNC_02BCC(u16 fp);                                               /* 0x2bcc */
u16  WFUNC_03E0D(u16 handle, u16 buf, u16 count);                        /* 0x3e0d */
u16  WFUNC_03CFF(u16 handle, u16 buf, u16 count);                        /* 0x3cff */
void WFUNC_00781_stackcopy(void);                                      /* 0x781/0x787 stack-copy thunk */
s16  WFUNC_03D2A(s16 mode, s16 val, unsigned rec_linear);              /* 0x3d2a alt (00787 stack-copy folded to ptr) */
s16  WFUNC_03D2F(s16 mode, unsigned rec_linear);                       /* 0x3d2f alt (00787 stack-copy folded to ptr) */
void WFUNC_03121(void);                                                 /* 0x3121 */
u16  WFUNC_0314A(u16 fp);                                               /* 0x314a */
u16  WFUNC_0382F(u16 handle, u16 buf, u16 count);                        /* 0x382f */
void WFUNC_038BE(u16 idx, void *p);                                   /* 0x38be alt entry (unit/record helper) */
u16  WFUNC_031B8(u16 fp);                                               /* 0x31b8 */
u16  WFUNC_0353F(u16 ch, u16 fp);                                       /* 0x353f */
u16  WFUNC_031A3(u16 ptr);                                              /* 0x31a3 */
u16  WFUNC_03675(u16 v);                                                /* 0x3675 */

/* WIZARDS batch 28 (src/wiz_recon.c) */
u16  WFUNC_03526(u16 ch, u16 fp);                                       /* 0x3526 */
u16  WFUNC_008DA(u16 ptr);                                              /* 0x8da */
u16  WFUNC_00942(u16 ch);                                               /* 0x942 */
u16  WFUNC_00A60(u16 value, u16 prefix, u16 buf);                        /* 0xa60 */
u16  WFUNC_00A9F(u16 prefix, u16 counter_ptr);                           /* 0xa9f */

/* WIZARDS batch 29 (src/wiz_recon.c): arena/driver entries */
void WFUNC_22AE1(u16 es, u16 bp);                                       /* 0x22ae1 */
void WFUNC_22570(void);                                                 /* 0x22570 */
void WFUNC_225C3(void);                                                 /* 0x225c3 */
void WFUNC_2216C(void);                                                 /* 0x2216c */

/* WIZARDS batch 30 (src/wiz_recon.c): BIOS video */
u16  WFUNC_01699(u16 ax, u16 bx, u16 cx, u16 dx);                        /* 0x1699 */
u16  WFUNC_0168B(void);                                                 /* 0x168b */
u16  WFUNC_029F5(void);                                                 /* 0x29f5 */
void WFUNC_0679A(u16 msg, u16 id, u16 entry, u16 needed);               /* 0x679a */
void WFUNC_013F6(u16 count, u16 src_off, u16 src_seg,
                 u16 dst_off, u16 dst_seg);                             /* 0x13f6 */
void WFUNC_0B488(u16 arg1, u16 arg2, u16 arg3, u16 arg4);               /* 0xb488 */
void WFUNC_15F06(u16 arg1, u16 arg2);                                   /* 0x15f06 */
void WFUNC_03EA9(void);                                                 /* 0x3ea9 */
void WFUNC_22A4F(u16 es, u16 bp);                                       /* 0x22a4f */
void WFUNC_20A8A(void);                                                 /* 0x20a8a */
void WFUNC_20AC1(void);                                                 /* 0x20ac1 */
void WFUNC_214C1(void);                                                 /* 0x214c1 */
void WFUNC_22B65(u16 es);                                               /* 0x22b65 */
void WFUNC_05572(u16 a6);                                               /* 0x5572 */
void WFUNC_002AD(void);                                                 /* 0x2ad */
u16  WFUNC_0948D(u16 state);                                               /* 0x948d */
u16  WFUNC_14F77(u16 max);                                                 /* 0x14f77 */
void WFUNC_14A1E(u16 src_seg, u16 out_off, u16 out_seg);                    /* 0x14a1e */
void WFUNC_0D164(u16 start, u16 count, u16 phase);                          /* 0xd164 */
void WFUNC_0CD33(u16 base, u16 count, u16 r0, u16 g0, u16 b0,
                 u16 r1, u16 g1, u16 b1);                                   /* 0xcd33 */
void WFUNC_14B01(u16 seg, u16 pct_w, u16 pct_h);                            /* 0x14b01 */
void WFUNC_14BAB(u16 seg, u16 pct_w, u16 pct_h);                            /* 0x14bab */
void WFUNC_0E971(u16 dst_seg, u16 x0, u16 y0, u16 x1, u16 y1);              /* 0xe971 */
void WFUNC_160B7(u16 x, u16 y);                                             /* 0x160b7 */
u16  WFUNC_22020(void);                                                     /* 0x22020 */
u16  WFUNC_0091A(u16 ch, u16 fp);                                            /* 0x91a */
void WFUNC_023C2(u16 block);                                                /* 0x23c2 */
void WFUNC_22AA2(u16 es, u16 bp);                                            /* 0x22aa2 */
u16  WFUNC_1656E(void);                                                     /* 0x1656e */
u16  WFUNC_050D2(u16 v);                                                     /* 0x50d2 */
u16  WFUNC_03A14(u16 ptr);                                                   /* 0x3a14 */
u16  WFUNC_05109(u16 n);                                                     /* 0x5109 */
void WFUNC_09CBD(u16 arg1, u16 src_off);                                     /* 0x9cbd */
void WFUNC_1599A(void);                                                      /* 0x1599a */
void WFUNC_176BD(u16 mode);                                                  /* 0x176bd */
u16  WFUNC_14278(u16 si);                                                    /* 0x14278 */
void WFUNC_210DB(void);                                                      /* 0x210db */
void WFUNC_0864A(u16 si);                                                    /* 0x864a */
u16  WFUNC_22057(void);                                                      /* 0x22057 */
u16  WFUNC_17669(u16 mode);                                                  /* 0x17669 */
u16  WFUNC_0C53E(void);                                                      /* 0xc53e */
u16  WFUNC_024D4(u16 need);                                                  /* 0x24d4 */
void WFUNC_22B14(u16 es, u16 bp);                                            /* 0x22b14 */
u32  WFUNC_0056C(u16 a, u16 b, u16 c);                                       /* 0x56c */
u16  WFUNC_01F14(u16 bx, u16 ax, u16 cx);                                    /* 0x1f14 */
u32  WFUNC_01F78(u16 a6, u16 bx, u16 ax, u16 dx);                            /* 0x1f78 */
void WFUNC_0FECB(void);                                                      /* 0xfecb */
void WFUNC_221A4(u16 mode);                                                  /* 0x221a4 */
void WFUNC_048A2(u16 delay_ticks);                                           /* 0x48a2 */
void WFUNC_165A5(u16 id, u16 type, u16 value);                               /* 0x165a5 */
u16  WFUNC_02FA6(u16 fp, u16 off_lo, u16 off_hi, u16 mode);                  /* 0x2fa6 */
void WFUNC_14D75(u16 seg, u16 threshold);                                    /* 0x14d75 */
void WFUNC_12D08(u16 seg, u16 lo, u16 hi);                                   /* 0x12d08 */
void WFUNC_137A8(u16 seg, u16 color, u16 pattern);                           /* 0x137a8 */
u16  WFUNC_158F6(void);                                                      /* 0x158f6 */
u16  WFUNC_22C2B(u16 seg, u16 bp, u16 cx);                                   /* 0x22c2b */
void WFUNC_212B2(u16 src_off, u16 src_seg, u16 target);                      /* 0x212b2 */
u16  WFUNC_0D5A8(u16 max);                                                   /* 0xd5a8 */
void WFUNC_14DE5(u16 seg, u16 tint);                                         /* 0x14de5 */
void WFUNC_16189(void);                                                      /* 0x16189 */
u16  WFUNC_02C87(u16 attr_out, u16 flags_out, u16 mode_str);                 /* 0x2c87 */
void WFUNC_10D3B(u16 y0, u16 x0, u16 y1, u16 x1, u16 seg, u16 delta);        /* 0x10d3b */
u16  WFUNC_0B6B6(u16 y, u16 x, u16 ch, u16 seg);                             /* 0xb6b6 */
void WFUNC_20BA0(u16 a6, u16 ptr_off, u16 ptr_seg, u16 len_lo, u16 len_hi);  /* 0x20ba0 */
void WFUNC_22A67(u16 bp);                                                   /* 0x22a67 */
void WFUNC_2143C(u16 off, u16 seg);                                          /* 0x2143c */
u16  WFUNC_192E9(void);                                                      /* 0x192e9 */
void WFUNC_10DD9(u16 y0, u16 x0, u16 y1, u16 x1, u16 seg, u16 oldc, u16 newc); /* 0x10dd9 */
void WFUNC_0B913(u16 glyph, u16 x, u16 yoff, u16 width, u16 height, u16 vseg); /* 0xb913 */
u32  WFUNC_21514(u16 handle, u16 match1, u16 match2);                        /* 0x21514 */
void WFUNC_145DA(u16 src_off, u16 src_seg, u16 bmp_seg);                     /* 0x145da */
void WFUNC_1489F(u16 mask_ah, u16 rows, u16 src, u16 dst, u16 src_seg, u16 vseg); /* 0x1489f */
void WFUNC_0D429(u16 seg, u16 count);                                        /* 0xd429 */
u32  WFUNC_0300E(u16 fp);                                                    /* 0x300e */
void WFUNC_20F11(void);                                                      /* 0x20f11 */
u16  WFUNC_1B557(u16 a6, u16 a8);                                            /* 0x1b557 */

/* WIZARDS batch 42 (src/wiz_recon.c) */
void WFUNC_09B4E(u16 arg1, u16 arg2, u16 arg3, u16 arg4);                    /* 0x9b4e */
void WFUNC_09B7B(u16 arg1, u16 arg2, u16 arg3, u16 arg4);                    /* 0x9b7b */
void WFUNC_09BA8(u16 arg1, u16 arg2, u16 arg3, u16 arg4);                    /* 0x9ba8 */
void WFUNC_09BD5(u16 arg1, u16 arg2, u16 arg3, u16 arg4);                    /* 0x9bd5 */
void WFUNC_09C02(u16 arg1, u16 arg2, u16 arg3, u16 arg4);                    /* 0x9c02 */
void WFUNC_20EE6(u16 off, u16 seg, u16 len_lo, u16 len_hi);                  /* 0x20ee6 */
void WFUNC_210A3(void);                                                      /* 0x210a3 */

/* WIZARDS batch 43 (src/wiz_recon.c) */
s16  WFUNC_152FB(u16 angle, s16 scale);                                       /* 0x152fb */
s16  WFUNC_15389(u16 angle, s16 scale);                                       /* 0x15389 */
u16  WFUNC_1B2C9(u16 f0, u16 f2, u16 f4, u16 f6, u16 title, u16 fa);          /* 0x1b2c9 */
void WFUNC_0B765(u16 rows, u16 plane, u16 src_off, u16 color_seg, u16 dst_seg); /* 0xb765 */

/* WIZARDS batch 44 (src/wiz_recon.c) */
void WFUNC_08FE0(u16 x0, u16 y0, u16 x1, u16 y1, u16 color);                  /* 0x8fe0 */
void WFUNC_1637E(u16 x, u16 y, u16 rec);                                      /* 0x1637e */

/* WIZARDS batch 45 (src/wiz_recon.c) */
void WFUNC_16332(u16 x, u16 y);                                               /* 0x16332 */
void WFUNC_21234(u16 index, u16 rec_off, u16 rec_seg);                        /* 0x21234 */
void WFUNC_0266F(u16 shadow_off, u16 cursor_off);                             /* 0x266f */
u16  WFUNC_04596(u16 arr_off, u16 count);                                     /* 0x4596 */
u16  WFUNC_046F5(u16 arr_off, u16 count, u16 max);                            /* 0x46f5 */
void WFUNC_088C4(u16 x0, u16 y0, u16 x1, u16 y1, u16 color);                  /* 0x88c4 */

/* WIZARDS batch 46 (src/wiz_recon.c) */
void WFUNC_159E2(void);                                                       /* 0x159e2 */
u16  WFUNC_02474(u16 size);                                                   /* 0x2474 */
void WFUNC_0269D(u16 count, u16 src_off, u16 src_seg, u16 dst_off, u16 dst_seg); /* 0x269d */

/* WIZARDS batch 47 (src/wiz_recon.c) */
void WFUNC_0F342(void);                                                       /* 0xf342 */

/* WIZARDS batch 48 (src/wiz_recon.c) */
void WFUNC_0B7E3(u16 rows, u16 x, u16 src_off, u16 color_seg, u16 dst_seg);    /* 0xb7e3 */

/* WIZARDS batch 49 (src/wiz_recon.c) */
void WFUNC_0FA46(u16 x, u16 y);                                               /* 0xfa46 */

/* WIZARDS batch 50 (src/wiz_recon.c) */
void WFUNC_0F8DD(u16 shift);                                                  /* 0xf8dd */

/* WIZARDS batch 51 (src/wiz_recon.c) */
void WFUNC_02763(u16 count, u16 src_off, u16 src_seg, u16 dst_off, u16 dst_seg); /* 0x2763 */
u16  WFUNC_0B5CE(u16 x, u16 y, u16 ch);                                       /* 0xb5ce */
u16  WFUNC_0ACD3(u16 x, u16 y, u16 ch);                                       /* 0xacd3 */
u16  WFUNC_0ABBA(u16 x, u16 y, u16 str, u16 color);                           /* 0xabba */
u16  WFUNC_0AA00(u16 x, u16 y, u16 str);                                      /* 0xaa00 */
void WFUNC_0A8B8(u16 x, u16 y, u16 str);                                      /* 0xa8b8 */
void WFUNC_0A7B6(u16 a6, u16 a8, u16 aA, u16 aC);                             /* 0xa7b6 */
void WFUNC_0A7F0(u16 a6, u16 a8, u16 aA);                                     /* 0xa7f0 */
void WFUNC_0A82D(u16 a6, u16 a8, u16 aA, u16 aC);                             /* 0xa82d */
void WFUNC_0A86D(u16 a6, u16 a8, u16 aA, u16 aC);                             /* 0xa86d */
u16  WFUNC_0A792(u16 a6, u16 a8, u16 aA);                                     /* 0xa792 */
u16  WFUNC_0A6F5(u16 x, u16 y, s16 value, u16 str);                            /* 0xa6f5 */
u16  WFUNC_0A0F1(u16 x, u16 y, s16 value);                                    /* 0xa0f1 */
u16  WFUNC_0A128(u16 x, u16 y, u16 lo, u16 hi);                               /* 0xa128 */
u16  WFUNC_0A162(u16 x, u16 y, u16 str_off);                                  /* 0xa162 */
u16  WFUNC_0A197(u16 x, u16 y, u16 str_off);                                  /* 0xa197 */
u16  WFUNC_0A1D2(u16 x, u16 y, s16 value);                                    /* 0xa1d2 */
u16  WFUNC_0A208(u16 x, u16 y, u16 lo, u16 hi);                               /* 0xa208 */
void WFUNC_15433(const BlitParams *p);                                        /* 0x15433 */
void WFUNC_155AF(const BlitParams *p);                                        /* 0x155af */
u16  WFUNC_15B8B(void);                                                       /* 0x15b8b */
void WFUNC_09EE7(u16 a6, u16 a8, u16 aA, u16 aC);                             /* 0x09ee7 */
void WFUNC_09F13(u16 a6, u16 a8, u16 aA, u16 aC);                             /* 0x09f13 */
void WFUNC_09F3F(u16 a6, u16 a8, u16 aA, u16 aC);                             /* 0x09f3f */
void WFUNC_05593(u16 id, u16 value);                                          /* 0x05593 */
u16  WFUNC_0518F(u16 id);                                                     /* 0x0518f */
u16  WFUNC_00C47(u16 a4, u16 flags, u16 path);                                /* 0x00c47 */
u16  WFUNC_00DA5(u16 flags, u16 name);                                        /* 0x00da5 */
void WFUNC_20D3C(void);
void WFUNC_21479(void);
u16  WFUNC_13A52(u16 x, u16 page, u16 rows, u16 clip, u16 prescan, u16 limit, u16 src, u16 src_seg);
u16  WFUNC_13C87(u16 x, u16 page, u16 rows, u16 clip, u16 prescan, u16 limit, u16 src, u16 src_seg);
u16  WFUNC_142A4(u16 x, u16 page, u16 rows, u16 clip, u16 prescan, u16 limit, u16 src);
void WFUNC_0D1F9(u16 index, u16 r, u16 g, u16 b, u16 intensity);
void WFUNC_1016A(u16 x, u16 page, u16 columns, u16 src, u16 src_seg);
u16  WFUNC_00DB9(u16 a4, u16 a8, u16 aA);                                     /* 0x00db9 */
u16  WFUNC_00DEC(u16 a4, u16 a8, u16 aA);                                     /* 0x00dec */
u16  WFUNC_0B642(u16 x, u16 y, u16 ch);                                       /* 0xb642 */
void WFUNC_20E93(u16 index);                                                  /* 0x20e93 */

/* WIZARDS batch 52 (src/wiz_recon.c) */
u16  WFUNC_00B86(u16 flags, u16 extra, u16 name, u16 dir, u16 drive_str,
                 u16 out);                                                   /* 0xb86 */

/* WIZARDS batch 53 (src/wiz_recon.c) */
void WFUNC_023FC(u16 bx);                                                     /* 0x23fc */
void WFUNC_023A5(u16 payload);                                                /* 0x23a5 */

/* WIZARDS batch 54 (src/wiz_recon.c) */
u16  WFUNC_02190(u16 x0, u16 y0, u16 x1, u16 y1, u16 buf);                     /* 0x2190 */
u16  WFUNC_021E4(u16 x0, u16 y0, u16 x1, u16 y1, u16 buf);                     /* 0x21e4 */
u16  WFUNC_02308(u16 x0, u16 y0, u16 x1, u16 y1, u16 dx0, u16 dy0);            /* 0x2308 */

/* WIZARDS batch 55 (src/wiz_recon.c) */
u16  WFUNC_02556(u16 old_block, u16 new_size);                                /* 0x2556 */
u16  WFUNC_02B4B(u16 fp);                                                     /* 0x2b4b */

/* WIZARDS batch 56 (src/wiz_recon.c) */
void WFUNC_0F3D5(u16 shift);                                                  /* 0xf3d5 */

/* WIZARDS batch 57 (src/wiz_recon.c) */
void WFUNC_0F487(u16 start, u16 count);                                       /* 0xf487 */

/* WIZARDS batch 58 (src/wiz_recon.c) */
void WFUNC_0F53A(u16 shift, u16 start, u16 count);                            /* 0xf53a */

/* WIZARDS batch 59 (src/wiz_recon.c) */
void WFUNC_0F98D(u16 shift);                                                  /* 0xf98d */

/* WIZARDS batch 60 (src/wiz_recon.c) */
u16  WFUNC_02A82(void);                                                       /* 0x2a82 */
void WFUNC_0FE05(void);                                                      /* 0xfe05 */
void WFUNC_0B8BF(u16 x, u16 y, u16 glyph_idx, u16 skip, u16 width,
                 u16 yoff, u16 height);                                       /* 0xb8bf */
void WFUNC_0E917(u16 x0, u16 y0, u16 x1, u16 y1, u16 color);                  /* 0xe917 */

/* WIZARDS batch 61 (src/wiz_recon.c) */
u16  WFUNC_1524E(u16 ax, u16 bx);                                              /* 0x1524e */
void WFUNC_14E67(u16 bitmap_seg, u16 base);                                    /* 0x14e67 */
void WFUNC_14EED(u16 bitmap_seg, u16 base);                                    /* 0x14eed */

/* WIZARDS batch 62 (src/wiz_recon.c) */
u16  WFUNC_0A46D(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);                      /* 0xa46d */
u16  WFUNC_0A27C(u16 x, u16 y, u16 aA, u16 aC);                                /* 0xa27c */
u16  WFUNC_0A263(u16 a6, u16 a8, u16 aA);                                      /* 0xa263 */
u16  WFUNC_09FDC(u16 a6, u16 a8, u16 aA);                                      /* 0x9fdc */
u16  WFUNC_0A011(u16 a6, u16 a8, u16 aA);                                      /* 0xa011 */
u16  WFUNC_09E63(u16 a6, u16 a8, u16 aA, u16 aC);                              /* 0x9e63 */
u16  WFUNC_09E8F(u16 a6, u16 a8, u16 aA, u16 aC);                              /* 0x9e8f */
u16  WFUNC_09F6B(u16 a6, u16 a8, u16 aA);                                      /* 0x9f6b */
u16  WFUNC_09FA2(u16 a6, u16 a8, u16 aA, u16 aC);                              /* 0x9fa2 */
u16  WFUNC_0A04C(u16 a6, u16 a8, u16 aA);                                      /* 0xa04c */
u16  WFUNC_0A082(u16 a6, u16 a8, u16 aA);                                      /* 0xa082 */
void WFUNC_0F89E(void);                                                        /* 0xf89e */
void WFUNC_0FDE3(void);                                                        /* 0xfde3 */

/* WIZARDS batch 63 (src/wiz_recon.c): printf-family formatter */
typedef u16 (*WPrintfOut)(u8 *buf, u16 len, u16 arg);
typedef u16 (*WFptostr)(u16 size, u16 alt, u16 conv, u8 *buf, u16 prec, u16 value);
extern WFptostr wiz_fptostr;   /* the vector behind the 0x2633 thunk */
s16  WFUNC_00F1E(u16 fmt, u16 args, u16 ss, u16 out_arg, WPrintfOut out);       /* 0xf1e */

/* WIZARDS batch 68 (src/wiz_recon.c): stdio cores, heap split, path split */
u16  WFUNC_02E27(u16 fp, u16 count, u16 buf);                                  /* 0x2e27 */
u16  WFUNC_03687(u16 fp, u16 count, u16 ptr);                                  /* 0x3687 */
u16  WFUNC_02EFE(u16 buf, u16 elem_size, u16 elem_count, u16 fp);              /* 0x2efe */
u16  WFUNC_0258B(u16 bx, u16 dx, u16 cx);                                      /* 0x258b */
u16  WFUNC_03A6B(u16 path, u16 drive, u16 dir, u16 name, u16 ext);             /* 0x3a6b */
u16  WFUNC_04759(u16 arr, u16 n, u16 max);                                     /* 0x4759 */
u16  WFUNC_0462B(u16 arr, u16 n);                                              /* 0x462b */
u16  WFUNC_09EBB(u16 a6, u16 a8, u16 aA, u16 aC);                              /* 0x9ebb */
u16  WFUNC_0A0B8(u16 a6, u16 a8, u16 aA, u16 aC);                              /* 0xa0b8 */
u16  WFUNC_0A241(u16 a6, u16 a8, u16 aA, u16 aC);                              /* 0xa241 */
u16  WFUNC_0151F5(u16 bx, u16 ax);                                             /* 0x151f5 */
void WFUNC_0FC58(void);                                                       /* 0xfc58 */
void WFUNC_0FD18(void);                                                       /* 0xfd18 */
void WFUNC_0FD48(void);                                                       /* 0xfd48 */
void WFUNC_0FAD9(u16 si, u16 di);                                              /* 0xfad9 */

/* WIZARDS batch 72 (src/wiz_recon.c): page reveal animations + scroll driver */
void WFUNC_0F293(void);                                                        /* 0xf293 */
void WFUNC_0F610(void);                                                        /* 0xf610 */
void WFUNC_0EF64(void);                                                        /* 0xef64 */
void WFUNC_0F6EA(u16 x0, u16 y0, u16 x1, u16 y1, u16 flag);                    /* 0xf6ea */
void WFUNC_0911E(u16 x0, u16 y0, u16 x1, u16 y1, u16 colour);                  /* 0x911e */
void WFUNC_09227(u16 x0, u16 y0, u16 x1, u16 y1, u16 src, u16 span,
                 u16 period);                                                  /* 0x9227 */
u32  WFUNC_01D3A(u16 size);                                                    /* 0x1d3a */
u32  WFUNC_01D9E(u16 size);                                                    /* 0x1d9e */
u16  WFUNC_030D5(u16 a6, u16 a8, u16 aA, u16 aC);                              /* 0x30d5 */
u16  WFUNC_025CF(u16 a6, u16 a8, u16 aA, u16 aC);                              /* 0x25cf */
u16  WFUNC_1B64D(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12,
                 u16 a14, u16 a16);                                           /* 0x1b64d */
u16  WFUNC_00303(u16 list);                                                    /* 0x303 */
u16  WFUNC_003AC(u16 a4, u16 a6, u16 a8);                                      /* 0x3ac */
void WFUNC_0FC8D(void);                                                        /* 0xfc8d */

/* WIZARDS batch 73 (src/wiz_recon.c) */
void WFUNC_36BBD(void);                                                       /* 0x36bbd */
void WFUNC_36C4E(void);                                                       /* 0x36c4e */
void WFUNC_36C8D(void);                                                       /* 0x36c8d */
u32  WFUNC_36C65(u32 dividend, u32 divisor, u16 flags);                        /* 0x36c65 */
u32  WFUNC_36C79(u32 dividend, u32 divisor, u16 flags);                        /* 0x36c79 */
void WFUNC_0FB2B(void);                                                       /* 0xfb2b */
void WFUNC_0FB3B(u16 flag, u16 si, u16 di);                                    /* 0xfb3b */
void WFUNC_37BA6(void);                                                        /* 0x37ba6 */
void WFUNC_37C74(u32 dividend, u32 divisor, u16 flags);                        /* 0x37c74 */
void WFUNC_0FBD6(u16 x, u16 y, u16 delta);                                      /* 0xfbd6 */
void WFUNC_0FB7E(void);                                                        /* 0xfb7e */

/* WIZARDS batch 74 (src/wiz_recon.c): LBX loader layer */
u32  WFUNC_01E1B(u16 size_lo, u16 size_hi);                                    /* 0x1e1b */
u16  WFUNC_0522E(u16 size);                                                    /* 0x522e */
u16  WFUNC_05278(u16 size);                                                    /* 0x5278 */
u16  WFUNC_05961(u16 name, u16 entry, u16 block, u16 mode, u16 reload);         /* 0x5961 */
u16  WFUNC_05D77(u16 name, u16 entry, u16 block, u16 mode, u16 offset,
                u16 length, u16 elem_size);                                    /* 0x5d77 */
u16  WFUNC_0584A(u16 a6, u16 a8);                                              /* 0x584a */
u16  WFUNC_05866(u16 a6, u16 a8, u16 aA);                                      /* 0x5866 */
u16  WFUNC_05883(u16 a6, u16 a8, u16 aA);                                      /* 0x5883 */
u16  WFUNC_058A0(u16 a6, u16 a8, u16 a10, u16 a12, u16 a14);                   /* 0x58a0 */
u16  WFUNC_058C2(u16 a6, u16 a8, u16 a10, u16 a12, u16 a14);                   /* 0x58c2 */
u16  WFUNC_058E5(u16 a6, u16 a8, u16 a10, u16 a12, u16 a14);                   /* 0x58e5 */
u16  WFUNC_05908(u16 a6, u16 a8);                                              /* 0x5908 */
u16  WFUNC_05925(u16 a6, u16 a8, u16 aA);                                      /* 0x5925 */
u16  WFUNC_05943(u16 a6, u16 a8, u16 aA);                                      /* 0x5943 */
u16  WFUNC_075CB(u16 name, u16 entry, u16 block, u16 mode, u16 flag);          /* 0x75cb (stub) */
u16  WFUNC_07A6A(u16 name, u16 entry, u16 block, u16 mode, u16 offset,
                u16 length, u16 elem_size);                                    /* 0x7a6a (stub) */
extern u16 stub_75cb_args[5], stub_75cb_calls, stub_75cb_result;
extern u16 stub_7a6a_args[7], stub_7a6a_calls, stub_7a6a_result;

/* WIZARDS batch 75 (src/wiz_recon.c): 0xAEF9 text drawing cluster */
u16  WFUNC_0B123(u16 x, u16 y, u16 str, u16 flag, u16 width, u16 seg);          /* 0xb123 */
u16  WFUNC_0AF15(u16 x, u16 y, u16 str, u16 width, u16 seg);                    /* 0xaf15 */
u16  WFUNC_0AEF9(u16 x, u16 y, u16 str, u16 seg);                              /* 0xaef9 */
u16  WFUNC_0B2CC(u16 x, u16 y, u16 str, u16 seg);                              /* 0xb2cc */
u16  WFUNC_0B303(u16 x, u16 y, u16 str, u16 seg);                              /* 0xb303 */
u16  WFUNC_0B340(u16 x, u16 y, u16 str, u16 width, u16 seg);                    /* 0xb340 */
u16  WFUNC_0B364(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);                       /* 0xb364 */
u16  WFUNC_0B392(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);                       /* 0xb392 */
u16  WFUNC_0B3C0(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);                       /* 0xb3c0 */
u16  WFUNC_0B3EE(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);                       /* 0xb3ee */

/* WIZARDS batch 76 (src/wiz_recon.c): self-contained bodies */
void WFUNC_1006A(u16 x, u16 page, u16 height, u16 src_off, u16 src_seg);        /* 0x1006a */
void WFUNC_094C6(u16 x0, u16 y0, u16 x1, u16 y1, u16 table_para);               /* 0x94c6 */
void WFUNC_096C3(u16 x0, u16 y0, u16 x1, u16 y1, u16 shade);                    /* 0x96c3 */
u16  WFUNC_231BB(void);                                                        /* 0x231bb */

/* WIZARDS batch 78 (src/wiz_recon.c): twins of reconstructed MAGIC bodies */
void WFUNC_17638(u16 entries, u16 size);                                       /* 0x17638 */
void WFUNC_2298A(u16 es, u16 bp);                                              /* 0x2298a */
void WFUNC_2235D(u16 index);                                                   /* 0x2235d */
void WFUNC_0C729(void);                                                        /* 0xc729 */
void WFUNC_1AFEF(u16 x, u16 y, u16 arg3, u16 seg, u16 title_ptr, u16 arg6);     /* 0x1afef */
u16  WFUNC_1B179(u16 x, u16 y, u16 arg3, u16 seg, u16 title_ptr, u16 arg6);     /* 0x1b179 */
u16  WFUNC_1B1B8(u16 a6, u16 a8, u16 aa, u16 ac, u16 ae, u16 a10, u16 a12);     /* 0x1b1b8 */
u16  WFUNC_1B20C(u16 a6, u16 a8, u16 aa, u16 ac, u16 ae, u16 a10, u16 a12);     /* 0x1b20c */
u16  WFUNC_1B260(u16 a6, u16 a8, u16 aa, u16 ac, u16 ae, u16 a10, u16 a12,
                u16 a14);                                                     /* 0x1b260 */
void WFUNC_0C89D(void);                                                        /* 0xc89d */
u16  WFUNC_01E98(u16 bx);                                                      /* 0x1e98 */

/* WIZARDS batch 79 (src/wiz_recon.c): sound-driver config + memory report */
u16  WFUNC_21C7B(u16 a6);                                                      /* 0x21c7b */
void WFUNC_047FF(void);                                                        /* 0x47ff */
void WFUNC_04815(void);                                                        /* 0x4815 */
void WFUNC_0482B(void);                                                        /* 0x482b */
void WFUNC_04B52(void);                                                        /* 0x4b52 */
u16  WFUNC_0E466(void);                                                        /* 0xe466 */

/* WIZARDS batch 80 (src/wiz_recon.c): palette fade/tint */
void WFUNC_0CE78(u16 amount);                                                  /* 0xce78 */
void WFUNC_0CF5C(u16 amount, u16 r, u16 g, u16 b);                              /* 0xcf5c */

/* WIZARDS batch 81 (src/wiz_recon.c): EMS-window arena allocation */
u16  WFUNC_08374(u16 size);                                                     /* 0x8374 */
u16  WFUNC_0841E(u16 size);                                                     /* 0x841e */

/* WIZARDS batch 82 (src/wiz_recon.c): planar pattern rectangles + dispatcher */
void WFUNC_09380(u16 x0, u16 y0, u16 x1, u16 y1, u16 seed, u16 count,
                 u16 scale, u16 src_off);                                       /* 0x9380 */
void WFUNC_098F0(u16 x0, u16 y0, u16 x1, u16 y1, u16 seed, u16 count,
                 u16 scale, u16 src_off);                                       /* 0x98f0 */
void WFUNC_099DA(u16 x0, u16 y0, u16 x1, u16 y1, u16 color, u16 color2,
                 u16 seed);                                                    /* 0x99da */
void WFUNC_08E9D(u16 si, u16 di, u16 a0a, u16 a0c, u16 type, u16 a10,
                 u16 a12, u16 a14, u16 a16);                                    /* 0x8e9d */

/* WIZARDS batch 83 (src/wiz_recon.c): palette sync + interpolation */
void WFUNC_0C79E(u16 a6, u16 a8, u16 aA);                                       /* 0xc79e */
void WFUNC_0C91B(u16 a6, u16 a8);                                               /* 0xc91b */

/* WIZARDS batch 85 (src/wiz_recon.c): arena driver, mouse hit test/mode
 * switch and freopen */
void WFUNC_229D4(u16 es, u16 bp);                                               /* 0x229d4 */
u16  WFUNC_1775E(void);                                                         /* 0x1775e */
void WFUNC_1D16F(u16 mode);                                                     /* 0x1d16f */
u16  WFUNC_038FD(u16 fp, u16 buf, u16 mode, u16 size);                           /* 0x38fd */
void WFUNC_08788(u16 template_id);                                              /* 0x8788 */
u16  WFUNC_1B916(u16 x, u16 y, u16 aA, u16 aC, u16 aE, u16 a10, u16 width,
                 u16 height, u16 a16, u16 a18, u16 title_ptr, u16 a1C);          /* 0x1b916 */
u16  WFUNC_0531E(u16 a6, u16 a8);                                                /* 0x531e */
void WFUNC_147E3(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12);      /* 0x147e3 */
void WFUNC_089CF(u16 x0, u16 y0, u16 x1, u16 y1, u16 mode, u16 color,
                 u16 pat_base, u16 pat_len, u16 pat_off);                        /* 0x89cf */
void WFUNC_0897E(u16 x0, u16 y0, u16 x1, u16 y1, u16 color);                     /* 0x897e */
void WFUNC_089A6(u16 x0, u16 y0, u16 x1, u16 y1, u16 pat_base, u16 pat_len,
                 u16 pat_off);                                                  /* 0x89a6 */

/* WIZARDS batch 86 (src/wiz_recon.c): panel record append forwarder and
 * the EMS/driver resource init */
u16  WFUNC_1B8E5(u16 x, u16 y, u16 aA, u16 aC, u16 aE, u16 a10, u16 width,
                 u16 height, u16 a18, u16 title_ptr, u16 a1C);                  /* 0x1b8e5 */
void WFUNC_06D5B(void);                                                        /* 0x6d5b */
void WFUNC_08D6E(u16 x, u16 y, u16 w, u16 h, u16 color);                        /* 0x8d6e */
u16  WFUNC_03381(u16 path, u16 flags, u16 mode);                                /* 0x3381 */
u16  WFUNC_02D41(u16 a6, u16 a8, u16 aA, u16 aC);                               /* 0x2d41 */
u16  WFUNC_22CC3(u16 id, u16 es, u16 bp);                                       /* 0x22cc3 */
void WFUNC_22924(u16 bp, u16 ret_cs, u16 ret_ip);                               /* 0x22924 */
void WFUNC_14684(u16 desc, u16 index, u16 dst_seg);                             /* 0x14684 */
u16  WFUNC_02E08(u16 a6, u16 a8);                                               /* 0x2e08 */
void WFUNC_0E47B(void);                                                        /* 0xe47b */
void WFUNC_0EBF4(u16 x, u16 page, u16 si);                                      /* 0xebf4 */
void WFUNC_10546(u16 x, u16 page, u16 si);                                      /* 0x10546 */
void WFUNC_133A3(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);                        /* 0x133a3 */
u16  WFUNC_2221B(void);                                                         /* 0x2221b */

/* batch 87: input/redraw wrappers and exec/UI helpers */
void WFUNC_01BB7(u16 program, u16 a8, u16 aa, u16 ac, u16 ae, u16 a10);   /* 0x1bb7 */
void WFUNC_19542(void);                                                   /* 0x19542 */
void WFUNC_0872E(u16 mode, u16 a8, u16 aA, u16 aC);                       /* 0x872e */
void WFUNC_131C0(u16 name, u16 entry);                                    /* 0x131c0 */
void WFUNC_1FBC1(void);                                                   /* 0x1fbc1 */
void WFUNC_1FB3B(void);                                                   /* 0x1fb3b */
void WFUNC_1FB75(void);                                                   /* 0x1fb75 */
void WFUNC_1F8C8(u16 panel, u16 mx, u16 my);                              /* 0x1f8c8 */
/* documented stubs (stubs.c) until their bodies are reconstructed */
void WFUNC_1D2FF(void);                                                   /* 0x1d2ff */
u16  WFUNC_215D3(u16 a6, u16 a8, ...);                                    /* 0x215d3 */
void WFUNC_1E802(u16 index, u16 mode);                                    /* 0x1e802 */
extern u16 stub_1d2ff_calls;
extern u16 stub_215d3_calls, stub_215d3_args[11], stub_215d3_result;
extern u16 stub_1e802_calls, stub_1e802_args[2];
u16  WFUNC_1D238(void);                                                   /* 0x1d238 */
u16  WFUNC_1666C(void);                                                   /* 0x1666c */
extern u16 stub_1666c_calls, stub_1666c_result;
u16  WFUNC_03EC7(void);                                                   /* 0x3ec7 */
void WFUNC_00000(void);                                                  /* 0x00000 */
u16  wiz_cfg_switch1(u16 key, u16 *v_a, u16 *v_b, u16 *di);              /* CS:0x3DF */
u16  wiz_cfg_switch2(u16 key, u16 *v1, u16 *v2, u16 *v3, u16 *v_b, u16 *di); /* CS:0x3AF */

/* WIZARDS overlay (src/wiz_overlay.c) - WOVR_xxxxx after the overlay-relative
 * address in out/WIZARDS.overlay.disasm.txt. */
void WOVR_0A5AE(void); void WOVR_0AE18(void); void WOVR_0AE1D(void);
void WOVR_0B19A(void); void WOVR_0B884(void); void WOVR_2A72D(void);
void WOVR_43150(void); void WOVR_43155(void); void WOVR_4315A(void);
void WOVR_85452(void); void WOVR_932B0(void); void WOVR_932B5(void);
void WOVR_932BA(void); void WOVR_932BF(void); void WOVR_932C4(void);
void WOVR_932C9(void); void WOVR_9DC70(void); void WOVR_9DEFC(void);
void WOVR_B14FB(void);
void WOVR_0A5B3(void); void WOVR_10209(void); void WOVR_10214(void);
void WOVR_13047(u16 a6); void WOVR_13057(void); void WOVR_13062(void);
void WOVR_1320C(u16 a6, u16 a8);
void WOVR_16468(void); void WOVR_1647F(u16 a6); void WOVR_16496(u16 a6);
void WOVR_164AD(u16 a6); void WOVR_164C4(u16 a6);
void WOVR_8B760(void); void WOVR_9771B(void); void WOVR_97B60(void);
void WOVR_19CA6(u16 a6); void WOVR_3280C(u16 a6); void WOVR_431E4(u16 a6);
void WOVR_81B39(void); void WOVR_946B6(void);
u16  WOVR_946DD(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12, u16 a14, u16 a16);
void WOVR_97B71(void); void WOVR_97B8E(void);
void WOVR_11566(void); void WOVR_129A7(void); u16 WOVR_0E1F2(u16 a6);
void WOVR_04080(u16 a6, u16 a8); void WOVR_301F4(u16 a6, u16 a8, u16 a10);
u16  WOVR_3CFB0(u16 a6);
void WOVR_3D095(u16 a6);
void WOVR_3D15B(u16 a6);
void WOVR_3D35A(u16 a6);
void WOVR_3D944(u16 a6);
void WOVR_3DA33(u16 a6);
void WOVR_64635(u16 a6); void WOVR_A10B2(u16 a6, u16 a8, u16 a10, u16 a12);
void WOVR_2B5A8(u16 a6, u16 a8);
void WOVR_A0F4E(u16 a6, u16 a8, u16 a10, u16 a12, u16 a14, u16 a16);
void WOVR_A10E8(u16 a6, u16 a8, u16 a10, u16 a12);
void WOVR_8ACDF(u16 a6, u16 a8, u16 a10, u16 a12);
void WOVR_8AD2E(u16 a6, u16 a8, u16 a10);
void WOVR_B1E90(u16 a6, u16 a8, u16 a10);
void WOVR_059F5(u16 a6, u16 a8, u16 a10, u16 a12, u16 a14);
void WOVR_102C7(u16 a6, u16 a8, u16 a10, u16 a12, u16 a14);
/* WIZARDS overlay batch 2: constant leaves and the 0x72-byte record search
 * family (field differs) */
u16 WOVR_0DC60(void); u16 WOVR_1742F(void); u16 WOVR_2F62F(void);
u16 WOVR_93AF0(void);
u16 WOVR_0FB7B(void); void WOVR_13A72(void);
s16 WOVR_A1085(u16 a6, u16 a8); u16 WOVR_B55BA(u16 a6);
u16 WOVR_174E9(u16 a6); u16 WOVR_17584(u16 a6); u16 WOVR_33631(u16 a6, u16 a8, u16 aA);
u16 WOVR_39CA1(void); u16 WOVR_90170(u16 a6, u16 a8);
s16 WOVR_A105C(u16 a6, u16 a8);
u16 WOVR_A52C6(void); u16 WOVR_A5365(void);
u16 WOVR_A52EF(void); u16 WOVR_A532A(void);
u16 WOVR_A49DC(u16 a6);
void WOVR_942FF(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12);
u16 WOVR_B3176(u16 a6, u16 a8, u16 aA); u16 WOVR_B31A7(u16 a6, u16 a8, u16 aA);
void WOVR_0EF17(void); void WOVR_274DC(void);
u16 WOVR_A538E(u16 a6); u16 WOVR_A53BD(u16 a6);
u16 WOVR_5D969(u16 a6); u16 WOVR_61183(u16 a6);
void WOVR_874B2(void);
u16 WOVR_8781F(u16 a6); void WOVR_9D4A7(void);
void WOVR_12FF0(void); u16 WOVR_5CBF5(u16 a6);
void WOVR_AD3D5(u16 a6, u16 a8, u16 aA, u16 aC); u16 WOVR_0A920(u16 a6);
void WOVR_19B39(u16 a6, u16 a8); u16 WOVR_2B27A(void); void WOVR_97EB7(void);
u16 WOVR_045A3(u16 a6); void WOVR_05CA4(u16 a6);
void WOVR_1CF30(void); void WOVR_1E3ED(u16 a6, u16 a8);
u16  WOVR_04687(u16 a6); void WOVR_04631(u16 a6, u16 a8);
u16 WOVR_040AF(u16 a6, u16 a8); void WOVR_0CAC1(u16 a6, u16 a8);
void WOVR_0D651(void);
void WOVR_0D677(u16 a6, u16 a8);
void WOVR_32FE0(u16 a6); u16 WOVR_AF9BD(u16 a6, u16 a8, u16 a10);
u16 WOVR_B2D9B(u16 a6, u16 a8, u16 aA); u16 WOVR_B3131(u16 a6, u16 a8, u16 aA);
void WOVR_16433(u16 a6, u16 a8, u16 aA, u16 aC);
u16 WOVR_17391(u16 a6); u16 WOVR_32F34(u16 a6);
u16 WOVR_B280D(u16 a6, u16 a8, u16 aA); u16 WOVR_B284C(u16 a6, u16 a8, u16 aA);
u16 WOVR_AF8D9(u16 a6, u16 a8, u16 a10);
u16 WOVR_AFA0C(u16 a6, u16 a8, u16 a10);
u16 WOVR_A53EC(u16 a6, u16 a8); u16 WOVR_A58F9(u16 a6, u16 a8);
u16 WOVR_A597A(u16 a6, u16 a8); u16 WOVR_A59FB(u16 a6, u16 a8);
u16 WOVR_A5A7C(u16 a6, u16 a8); u16 WOVR_A5AFD(u16 a6, u16 a8);
u16 WOVR_A5B7E(u16 a6, u16 a8); u16 WOVR_A5BFF(u16 a6, u16 a8);
u16 WOVR_A5C80(u16 a6, u16 a8); u16 WOVR_A5D01(u16 a6, u16 a8);
u16 WOVR_A5D82(u16 a6, u16 a8); u16 WOVR_A5EAC(u16 a6, u16 a8);
void WOVR_12C50(u16 a6, u16 a8, u16 a10, u16 a12, u16 a14);
/* batch 100 */
u16 WOVR_9AA0F(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12, u16 a14);
u16 WOVR_9A3C4(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12, u16 a14);
u16 WOVR_996C0(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12,
               u16 a14, u16 a16);
u16 WOVR_9A116(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12,
               u16 a14);
u16 WOVR_99DE6(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12,
               u16 a14, u16 a16, u16 a18, u16 a1A, u16 a1C, u16 a1E);
u16  WFUNC_00EAA(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f, u16 g);
void WOVR_97726(void); void WOVR_97770(void);
void WOVR_95C34(u16 a6, u16 a8);
u16  WOVR_8A989(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);
u16  WFUNC_0047D_ALT(u16 a, u16 b, u16 c);
extern u16 stub_0047d_args[3], stub_0047d_calls;
void WOVR_96BD8(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12,
                u16 a14, u16 a16, u16 a18, u16 a1A, u16 a1C, u16 a1E,
                u16 a20);
void WOVR_81B20(void); void WOVR_96B83(void); u16 WOVR_28C48(u16 a6);
void WOVR_2AB10(void); void WOVR_56421(void);
void WOVR_536B9(u16 a6, u16 a8, u16 aA);
void WOVR_0FC50(void); void WOVR_0FC67(void);
void WOVR_19C0B(u16 a6, u16 a8);
void WOVR_773A9(u16 a6); u16 WOVR_642B0(u16 a6);
u16 WOVR_2F955(u16 a6, u16 a8);
u16 WOVR_8A7C6(u16 a6, u16 a8, u16 aA);
u16  WOVR_06BF7(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);
void WOVR_24CB7(u16 a6);
void WOVR_5BB16(u16 a6, u16 a8, u16 aA, u16 aC);
void WOVR_94CA2(u16 a6); void WOVR_94CB6(u16 a6); void WOVR_94CCA(u16 a6);
void WOVR_63BC4(u16 a6);
void WOVR_967E7(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10,
                u16 a12, u16 a14, u16 a16);
void WOVR_9681D(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12,
                u16 a14, u16 a16, u16 a18, u16 a1A, u16 a1C, u16 a1E);
extern u16 stub_9681d_args[13], stub_9681d_calls;
extern u16 stub_00a67_args[5], stub_00a67_calls;
extern u16 stub_00b78_args[2], stub_00b78_calls;
extern u16 stub_00b89_lo, stub_00b89_hi, stub_00b89_calls;
extern u16 stub_00bd8_result, stub_00bd8_calls, stub_00e1a_calls;
extern u16 stub_019b6_result, stub_004eb_result, stub_0087c_lo;
extern u16 stub_0087c_hi, stub_00849_result, stub_01ca0_result;
extern u16 stub_01d4a_result;

void WFUNC_00A67(u16 x1, u16 y1, u16 x2, u16 y2, u16 pat);
void WFUNC_00F11(u16 *a, u16 *b);
void WFUNC_00B78_ALT(u16 a, u16 b);
extern u16 stub_010ad_result, stub_010ad_calls, stub_00bad_calls;
extern u16 stub_021b4_calls, stub_03c20_calls, stub_03c25_calls;
extern u16 stub_03c20_args[8], stub_04025_args[8], stub_04025_calls;
u16  WFUNC_010AD_ALT(void);
u16  WFUNC_0067E_ALT(u16 a, u16 b);
extern u16 stub_0067e_args[2], stub_0067e_calls, stub_0067e_result;
u16  WFUNC_00543_ALT(u16 a, u16 b, u16 c);
extern u16 stub_00543_args[3], stub_00543_calls, stub_00543_result;
void WFUNC_00BAD_ALT(void);
void WFUNC_021B4_ALT(void);
void WFUNC_03C20_ALT(u16 a);
void WFUNC_03C25_ALT(void);
void WFUNC_04025_ALT(u16 a);
void WFUNC_35FF2(void);
u32  WFUNC_00B89(void);
u16  WFUNC_00BD8(u16 a);
u16  WFUNC_00BD8_3(u16 a, u16 b, u16 c);
void WFUNC_00E1A(void);
extern u16 stub_00f66_args[6], stub_00f66_calls, stub_04faa_result;
void WFUNC_00F66(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f);
u16  WFUNC_04FAA(void);
/* batch 88 */
u16 WOVR_B2FDD(u16 a6, u16 a8, u16 aA); u16 WOVR_B303C(u16 a6, u16 a8, u16 aA);
u16 WOVR_B30DA(u16 a6, u16 a8, u16 aA);
void WOVR_2FC62(u16 a6, u16 a8, u16 aA, u16 aC);
void WOVR_9D70B(u16 a6, u16 a8, u16 aA, u16 aC);
u16 WOVR_455C3(u16 a6, u16 a8);
s16 WOVR_5FE1E(u16 a6, u16 a8);
/* batch 89 */
void WOVR_19482(u16 a6, u16 a8);
u16 WOVR_39603(u16 a6, u16 a8, u16 aA); u16 WOVR_3642A(u16 a6, u16 a8, u16 aA);
u16 WOVR_646C6(u16 a6, u16 a8); u16 WOVR_64732(u16 a6);
u16 WOVR_995A4(u16 a6, u16 a8, u16 aA); u16 WOVR_B33D7(u16 a6, u16 a8, u16 aA);
void WOVR_05AF8(u16 a6, u16 a8); void WOVR_05B6C(u16 a6, u16 a8);
void WOVR_2EAAA(void);
u16 WOVR_4186E(u16 a6); u16 WOVR_77690(u16 a6);
u16 WOVR_B7CB2(u16 a6); u16 WOVR_B01D5(u16 a6, u16 a8, u16 aA);
/* batch 91: console text output cluster (0x164B -> 0xF1E -> 0x1518 -> 0x2816) */
void WFUNC_08691(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12,
                 u16 a14, u16 a16, u16 a18, u16 a1A);                     /* 0x8691 */
void WFUNC_0CAD3(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12,
                 u16 a14);                                              /* 0xcad3 */
void WFUNC_02816(u16 a4, u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);        /* 0x2816 */
u16  WFUNC_01518(u16 a4, u16 a6, u16 a8);                                /* 0x1518 */
u16  WFUNC_0164B(u16 fmt, u16 args);                                     /* 0x164b */
/* batch 90 */
u16 WOVR_B2D25(u16 a6, u16 a8, u16 aA); u16 WOVR_B2DDE(u16 a6, u16 a8, u16 aA);
u16 WOVR_B2C2E(u16 a6, u16 a8, u16 aA); u16 WOVR_A8EE1(u16 a6, u16 a8, u16 aA);
u16 WOVR_B2CAB(u16 a6, u16 a8, u16 aA); u16 WOVR_0DB5F(void);
u16 WOVR_1731B(u16 a6); u16 WOVR_3B1D8(u16 a6); void WOVR_6E2D3(u16 a6);
void WOVR_87088(void); u16 WOVR_0429F(u16 a6, u16 a8);
u16 WOVR_154E9(void); u16 WOVR_275A0(u16 a6, u16 a8, u16 aA);
void WOVR_2B2C7(void); u16 WOVR_5BA00(u16 a6);

/* self-contained overlay batch 92 */
void WOVR_0AA7B(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10);
void WOVR_0ABB4(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);
u16 WOVR_AF917(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);
void WOVR_12649(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);
u16 WOVR_0E14F(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10);
void WOVR_27617(u16 a6);
u16 WOVR_A5839(u16 a6, u16 a8);
u16 WOVR_B4E14(u16 a6, u16 a8, u16 aA);
u16 WOVR_AF81B(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);
u16 WOVR_0D43A(u16 a6, u16 a8);
u16 WOVR_0A860(u16 a6);
void WOVR_A0F92(u16 a6, u16 a8);
void WOVR_0A9BA(u16 a6, u16 a8, u16 aA);
void WOVR_B3703(u16 a6);
u16 WOVR_041CF(u16 a6, u16 a8, u16 aA);
void WOVR_6E491(u16 a6);
u16 WOVR_8570C(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);
void WOVR_A0061(void);
void WOVR_A0A48(u16 a6, u16 a8);
void WOVR_6853F(u16 a6, u16 a8);
u16 WOVR_AFA99(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);
u16 WOVR_86005(u16 a6);
void WOVR_B3610(u16 a6);
void WOVR_B38B6(u16 a6);
u16 WOVR_5BF86(u16 a6, u16 a8);
/* self-contained overlay batch 94 */
void WOVR_281DC(u16 a6, u16 a8, u16 aA);
u16 WOVR_2FA10(u16 a6, u16 a8, u16 aA);
void WOVR_4EAC8(u16 a6, u16 a8);
u16 WOVR_5CC2B(u16 a6);
void WOVR_65E5E(void);
void WOVR_39B20(void);
void WOVR_940F8(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10,
                u16 a12, u16 a14);
void WOVR_127CB(void);
u16 WOVR_516C5(u16 a6);
u16 WOVR_A573D(u16 a6, u16 a8);
u16 WOVR_0A5F1(void);
u16 WOVR_5CEA2(u16 a6);
u16 WOVR_3B97B(u16 a6);
u16 WOVR_3B9D0(u16 a6);
void WOVR_B45F2(u16 a6, u16 a8, u16 aA);
u16 WOVR_3F9EB(void);
u16 WOVR_3FF47(u16 a6);
void WOVR_16C78(u16 a6, u16 *arr, u16 count);
u16 WOVR_7F29D(u16 a6, u16 a8, u16 aA);
void WOVR_81849(u16 a6, u16 *arr, u16 aA);
void WOVR_8134C(u16 a6,u16 a8);
u16 WOVR_7F1E0(u16 a6);
void WOVR_AC6F4(u16 a6,u16 a8,u16 aA,u16 aC,u16 aE,u16 a10,u16 a12);
void WOVR_AE742(u16 a6,u16 a8,u16 aA);
void WOVR_1781F(u16 a6,u16 a8,u16 aA,u16 aC,u16 aE,u16 a10,u16 a12,u16 a14);
void WOVR_18139(u16 a6,u16 a8,u16 aA,u16 aC,u16 aE,u16 a10,u16 a12);
void WOVR_1F893(void);
void WOVR_1F124(void);
void WOVR_0F4C7(void);
void WOVR_0F5EC(u16 a6,u16 a8,u16 aA);
void WOVR_5A121(u16 a6,u16 a8,u16 aA);
void WOVR_7525C(u16 a6,u16 a8,u16 aA);
void WOVR_71936(u16 a6,u16 a8,u16 aA,u16 aC);
void WOVR_54139(u16 a6,u16 a8,u16 aA);
void WOVR_682F0(u16 a6);
void WOVR_199F5(void);
void WOVR_19994(u16 a6, u16 a8);

u16 WOVR_69F22(u16 a6);
u16 WOVR_6A16A(u16 a6,u16 a8,u16 aA,u16 aC);
void WOVR_7E172(void);
void WOVR_1C4CC(void);
void WOVR_1CD4B(void);
void WOVR_B03D1(u16 a6,u16 a8,u16 aA);
void WOVR_7BFE0(u16 a6,u16 a8);
void WOVR_7C17F(void);
void WOVR_83DE5(u16 a6,u16 a8,u16 aA);
void WOVR_354A1(void);
void WOVR_1658A(void);
void WOVR_16955(void);
void WOVR_4AF30(void);
void WOVR_2A141(void);
void WOVR_AA0A8(u16 a6,u16 a8);
void WOVR_69840(u16 a6,u16 a8,u16* aA,u16* aC,u16 aE);
void WOVR_33F8E(void);
void WOVR_3406A(void);
void WOVR_34241(u16 a6);
void WOVR_A9668(u16 a6,u16 a8);
void WOVR_A9DDC(u16 a6);
void WOVR_01B87(void);
void WOVR_01C26(void);
u16 WOVR_64663(u16 a6);
void WOVR_A3348(u16 a6);
u16 WOVR_45642(u16 a6, u16 a8, u16 aA);
u16 WOVR_46A43(u16 a6);
void WOVR_19859(u16 a6, u16 a8, u16 aA);
void WOVR_562A0(u16 a6, u16 a8, u16 aA);
u16 WOVR_5CACE(u16 a6);
void WOVR_1378C(u16 a6, u16 a8, u16 aA);
u16 WOVR_41640(u16 a6);
void WOVR_417AF(u16 a6);
void WOVR_0B044(void);
void WOVR_0B106(void);
void WOVR_13B40(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);
void WOVR_13BFD(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);
void WOVR_40158(u16 a6);
void WOVR_98DA4(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10);
u16 WOVR_B206A(u16 a6, u16 a8, u16 aA, u16 aC);
u16 WOVR_687AE(u16 a6, u16 a8);
u16 WOVR_77F2D(u16 a6, u16 a8, u16 aA);
u16 WOVR_5B873(u16 a6);
void WOVR_0DEF6(u16 a6, u16 a8, u16 aA, u16 aC);
u16 WOVR_5E7D0(u16 a6, u16 a8);
void WOVR_5E0B0(void);
u16 WOVR_3AFAD(u16 a6, u16 a8);
u16 WOVR_5D809(u16 a6, u16 a8);
u16 WOVR_5BD98(u16 a6);
u16 WOVR_62BB5(u16 a6);
void WOVR_A0136(u16 a6);
u16 WOVR_A546D(u16 a6, u16 a8, u16 aA, u16 aC);
void WOVR_8F8C7(u16 a6, u16 a8, u16 aA, u16 aC);

/* batch 98: record scoring and dispatch helpers */
u16 WOVR_040EC(u16 a6, u16 a8);
void WOVR_05AF8(u16 a6, u16 a8);
u16 WOVR_5BEFA(u16 a6, u16 a8);
u16 WOVR_5BF4A(u16 a6);
u16 WOVR_04190(u16 a6, u16 a8, u16 aA);
u16 WOVR_3BADF(u16 a6, u16 a8);
u16 WOVR_5B9AE(u16 a6);
u16 WOVR_5BD22(u16 a6);
u16 WOVR_60B8C(u16 a6, u16 a8);
u16 WOVR_0F858(void);
u16 WOVR_A8144(u16 a6, u16 a8, u16 aA, u16 aC);
u16 WOVR_A82DF(u16 a6, u16 a8, u16 aA, u16 aC);
u16 WOVR_3442F(void);
u16 WOVR_418D6(u16 a6);

/* batch 99: fully self-contained bodies with no calls */
void WOVR_B4D0C(u16 a6, u16 a8, u16 aA);
u16  WOVR_AFB65(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10);
u16  WOVR_B023F(u16 a6, u16 a8, u16 aA, u16 aC);
void WOVR_53B44(u16 a6, u16 a8, u16 aA);
u16  WOVR_B5F89(u16 a6, u16 a8, u16 aA, u16 aC);
u16  WOVR_5258D(u16 a6, u16 a8);
u16  WOVR_5CC9F(u16 a6);
u16  WOVR_5E68D(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12,
                u16 a14, u16 a16, u16 a18, u16 a1A, u16 a1C, u16 a1E,
                u16 a20, u16 a22, u16 a24, u16 a26, u16 a28, u16 a2A,
                u16 a2C, u16 a2E, u16 a30, u16 a32, u16 a34, u16 a36,
                u16 a38, u16 a3A, u16 a3C, u16 a3E, u16 a40, u16 a42,
                u16 a44, u16 a46, u16 a48, u16 a4A, u16 a4C, u16 a4E,
                u16 a50, u16 a52, u16 a54, u16 a56, u16 a58, u16 a5A,
                u16 a5C, u16 a5E, u16 a60, u16 a62, u16 a64, u16 a66,
                u16 a68, u16 a6A, u16 a6C, u16 a6E, u16 a70, u16 a72,
                u16 a74);

/* batch 102: random-driven fills and the B5F89 unit-placement family */
void WOVR_9BC26(void);
void WOVR_9BC4A(void);
void WOVR_9BCBD(void);
void WOVR_9D555(void);
void WOVR_9D928(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12, u16 a14, u16 a16, u16 a18, u16 a1A, u16 a1C, u16 a1E);
u16  WOVR_5E61D(u16 a6, u16 a8);
u16  WOVR_5E5E0(u16 a6, u16 a8);
u16  WOVR_B37BE(u16 a6);
u16  WOVR_B3D45(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);
u16  WOVR_B44CF(u16 a6, u16 a8, u16 aA);
u16  WOVR_B4A93(u16 a6, u16 a8, u16 aA);
u16  WOVR_6C43A(u16 a6);
void WOVR_2F890(u16 a6, u16 a8, u16 aA);
u16  WOVR_52D8B(u16 a6);
void WOVR_2E6BC(u16 a6);
void WOVR_38E2A(u16 a6, u16 a8);
u16  WOVR_B5EEF(u16 a6, u16 a8, u16 aA);
u16  WOVR_A61D1(u16 a6, u16 a8);
void WOVR_6A46F(u16 a6);

/* batch 104: neighbourhood stamp, path-state reset, record matching */
void WOVR_85457(void);
void WOVR_5DD86(void);
void WOVR_128D6(void);
u16  WOVR_B213C(u16 a6, u16 a8, u16 aA);
void WOVR_736A0(u16 a6);
u16  WOVR_A716B(u16 a6, u16 a8);
void WOVR_718AE(u16 a6);
u16  WOVR_53CE8(u16 a6);
u16  WOVR_5FC07(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);
void WOVR_64505(u16 a6, u16 a8);
void WOVR_A0E55(u16 a6, u16 a8, u16 aA, u16 aC);
u16  WOVR_5D6FC(u16 a6, u16 a8, u16 aA);
u16  WOVR_63618(u16 a6);
u16  WOVR_26AF5(u16 a6);
void WOVR_B4BDF(u16 a6, u16 a8, u16 aA, u16 aC);
u16  WOVR_8AB38(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);
void WOVR_B46FA(u16 a6, u16 a8, u16 aA);
void WOVR_B4152(u16 a6, u16 a8, u16 aA, u16 aC);
void WOVR_B42E9(u16 a6, u16 a8, u16 aA, u16 aC);
void WOVR_B3FAF(u16 a6, u16 a8, u16 aA);
u16  WOVR_ALT_01DAA(u16 a, u16 cnt, u16 list);

/* batch 105: self-contained bodies (no calls) */
void WOVR_4D49D(void);
u16  WOVR_5DB14(u16 a6);
u16  WOVR_39779(u16 a6, u16 a8, u16 aA);
void WOVR_54F01(u16 a6, u16 a8, u16 aA);
u16  WOVR_53ED0(u16 a6, u16 a8);
void WOVR_ADB81(u16 a6, u16 a8);
void WOVR_A6348(u16 a6);
u16  WOVR_0AD50(u16 a6, u16 a8);
u16  WOVR_12767(u16 a6);
u16  WOVR_39716(u16 a6, u16 a8, u16 aA);
u16  WOVR_647AD(u16 a6);
u16  WOVR_B3B48(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);
u16  WOVR_037E5(void);
void WOVR_0531A(u16 a6, u16 a8, u16 aA, u16 aC);
u16  WOVR_688D2(u16 a6, u16 a8, u16 aA, u16 aC);
u16  WOVR_68609(u16 a6, u16 a8);
u16  WOVR_A7F84(u16 a6, u16 a8, u16 aA, u16 aC);
void WOVR_9F403(u16 a6, u16 a8);
void WOVR_9FE73(u16 a6);
void WOVR_1430E(u16 a6, u16 a8, u16 aA);
void WOVR_58408(u16 a6, u16 a8, u16 aA, u16 aC);
u16  WOVR_B4876(u16 a6, u16 a8, u16 aA);
void WOVR_AF270(u16 a6, u16 a8);
void WOVR_05428(void);
u16  WOVR_8555E(u16 a6);
u16  WFUNC_050C8_ALT(u16 a, u16 b, u16 c);
extern u16 stub_050c8_args[3], stub_050c8_calls, stub_050c8_result;
void WFUNC_009BF_ALT(void);
extern u16 stub_009bf_calls;
void WOVR_19A54(u16 a6, u16 a8);
u16  WFUNC_00756_ALT(u16 a, u16 b);
extern u16 stub_00756_args[2], stub_00756_calls, stub_00756_result;
u16  WOVR_A4348(u16 a6);
void WOVR_0431C(u16 a6);
u16  WOVR_B1500(void);
void WFUNC_04B20_ALT(void);
void WFUNC_011EC_ALT(u16 a, u16 b);
void WFUNC_03C5C_ALT(u16 a, u16 b);
/* WIZARDS 0x1DD2 (interior of 0x1D9E) - overlay far call, 3 args, returns ax. */
u16 WFUNC_01DD2_ALT(u16 a, u16 b, u16 c);
extern u16 stub_01dd2_args[3], stub_01dd2_calls, stub_01dd2_result;
/* WIZARDS 0x4AAF (interior of 0x4A83) - overlay far call, 1 arg. */
void WFUNC_04AAF_ALT(u16 a);
extern u16 stub_04aaf_args[1], stub_04aaf_calls;
u16  WFUNC_03C2F_ALT(u16 a);
extern u16 stub_03c2f_args[2], stub_03c2f_calls, stub_03c2f_result;
void WFUNC_022D0_ALT(u16 a, u16 b);
void WFUNC_01CC3_ALT(void);
void WFUNC_00583_ALT(void);
void WFUNC_00E94_ALT(void);
void WFUNC_051AF_ALT(void);
void WFUNC_04D20_ALT(u16 a, u16 b, u16 c);
extern u16 stub_04b20_calls, stub_011ec_args[2], stub_011ec_calls;
extern u16 stub_03c5c_args[2], stub_03c5c_calls;
extern u16 stub_022d0_args[2], stub_022d0_calls;
extern u16 stub_01cc3_calls, stub_00583_calls, stub_00e94_calls;
extern u16 stub_051af_calls, stub_04d20_args[3], stub_04d20_calls;
void WOVR_1306D(void);
void WOVR_0A59A(void);
void WOVR_0B0F3(u16 a6);
void WOVR_40BB7(void);
void WOVR_76D33(void);
void WOVR_76D4C(void);
void WOVR_9B080(u16 a6, u16 a8, u16 aA);
void WOVR_3F78C(void);

/* batch 109: cost clamp, option-slot placement, record percentage breakdown */
u16  WOVR_5E64B(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12,
                u16 a14, u16 a16, u16 a18, u16 a1A, u16 a1C, u16 a1E,
                u16 a20, u16 a22, u16 a24, u16 a26, u16 a28, u16 a2A,
                u16 a2C, u16 a2E, u16 a30, u16 a32, u16 a34, u16 a36,
                u16 a38, u16 a3A, u16 a3C, u16 a3E, u16 a40, u16 a42,
                u16 a44, u16 a46, u16 a48, u16 a4A, u16 a4C, u16 a4E,
                u16 a50, u16 a52, u16 a54, u16 a56, u16 a58, u16 a5A,
                u16 a5C, u16 a5E, u16 a60, u16 a62, u16 a64, u16 a66,
                u16 a68, u16 a6A, u16 a6C, u16 a6E, u16 a70, u16 a72,
                u16 a74, u16 a76);
void WOVR_3F5FB(void);
void WOVR_5C604(u16 a6, u16 a8, u16 aA, u16 aC);
u16  WOVR_4A601(u16 a6, u16 a8, u16 aA);
void WOVR_84F31(void);
void WOVR_289CB(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);
u16  WOVR_A5F2D(u16 a6, u16 a8, u16 aA);
u16  WOVR_A8E3E(u16 a6, u16 a8, u16 aA);
u16  WOVR_5C928(u16 a6, u16 a8);
void WOVR_5C863(u16 a6, u16 a8, u16 aA, u16 aC);
void WOVR_2F368(void);
void WOVR_92BAA(void);
u16  WOVR_82F5E(void);
u16  WOVR_B56C6(u16 a6, u16 a8);
u16  WOVR_B55E9(u16 a6, u16 a8);
void WOVR_A17AF(u16 a6, u16 a8, u16 aA);
void WOVR_5860D(u16 a6);
void WOVR_4106A(u16 a6);
void WOVR_551C2(u16 a6, u16 a8, u16 aA);
u16  WOVR_2A732(u16 a6, u16 a8, u16 aA, u16 aC);
void WFUNC_04020_ALT(u16 a, u16 b);
extern u16 stub_04020_args[2], stub_04020_calls;
extern u16 stub_w01daa_args[3], stub_w01daa_calls;
extern u16 stub_w01daa_count, stub_w01daa_list[16];

/* self-contained overlay batch 111 (fixup-verified far calls) */
void WOVR_40F6D(u16 a6);
void WOVR_40F8E(u16 a6);
void WOVR_59097(void);
void WOVR_16349(void);
void WOVR_3308F(u16 a6, u16 a8, u16 aA);
void WOVR_330C4(u16 a6, u16 a8, u16 aA);void WOVR_364EB(void);
void WOVR_66030(void);
void WOVR_0A6E4(void);
u16 WOVR_885A4(u16 a6, u16 a8, u16 aA);
u16 WOVR_A6971(u16 a6);
u16 WOVR_A69B0(u16 a6, u16 a8, u16 aA, u16 aC);
u16 WOVR_2A0FC(u16 a6);
u16 WOVR_A62FA(u16 a6);
u16 WOVR_A8D7C(u16 a6, u16 a8, u16 aA);
void WOVR_B981C(u16 a6);
void WOVR_2BDB6(u16 a6, u16 a8);
void WOVR_2B363(void);
void WOVR_42112(void);
void WOVR_9ABC0(u16 a6);
void WOVR_94DD2(void);
void WOVR_94B71(void);
u16 WOVR_6514E(u16 a6);
void WOVR_6533F(void);
/* batch 112 */
void WOVR_1021F(void);
void WOVR_10BEE(void);
void WOVR_2A686(void);
void WOVR_33473(u16 a6, u16 a8, u16 aA, u16 aC);
void WOVR_7E99A(void);
void WOVR_7ED8E(u16 a6);
void WOVR_9DB71(u16 a6);
void WOVR_B94F0(void);
void WOVR_01CAE(void);
void WOVR_09E54(void);
void WOVR_13CEF(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12);
void WOVR_97EF7(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12);
void WOVR_97BA5(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12);
void WOVR_97CEB(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12);
void WOVR_98AD2(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12);
void WOVR_97FD4(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12);
void WOVR_98243(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12);
void WOVR_984A1(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12);
void WOVR_05576(u16 a6, u16 a8);
void WOVR_0EA30(void);
void WOVR_76F84(u16 a6, u16 a8);
u16 WOVR_89373(u16 a6, u16 a8);
void WOVR_0B6F0(void);
/* batch 113 */
void WOVR_09D5A(void);
void WOVR_1F6A7(u16 a6, u16 a8, u16 aA);
u16 WOVR_ADA75(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);
void WOVR_85347(u16 a6, u16 a8, u16 aA);
u16 WOVR_8561C(u16 a6);
/* batch 114 */
void WOVR_09A51(void);
void WOVR_98384(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12);
/* batch 115 */
void WOVR_0545D(u16 a6, u16 a8);
void WOVR_95B21(u16 a6, u16 a8, u16 aA);
/* batch 116 */
void WOVR_885E7(u16 a6, u16 a8, u16 aA);
void WOVR_8D54F(u16 a6, u16 a8, u16 aA);
/* batch 117 */
u16 WOVR_B21EF(u16 a6);
/* batch 118 */
void WOVR_1523F(void);
void WOVR_65D37(void);
/* batch 123 */
void WOVR_0DD7D(void);
void WOVR_2A4BC(void);
/* batch 124 */
u16 WOVR_851A0(void);
extern u16 stub_w01920_arg, stub_w01920_calls;
void WOVR_ALT_01920(u16 a);
void WOVR_8A8A9(u16 a6, u16 a8, u16 aA);
/* batch 119 */
void WOVR_1D8E6(void);
void WOVR_9898B(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12);
/* batch 120 */
void WOVR_03F4B(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);
void WOVR_975D3(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10);
/* batch 121 */
void WOVR_98802(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12);
void WOVR_05087(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10);
/* batch 122 */
void WOVR_88419(void);
u16 WOVR_B59CB(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12);
/* batch 125 */
void WOVR_92C0D(void);
u16 WOVR_A7D44(u16 a6, u16 a8, u16 aA, u16 aC);
void WOVR_1B86E(void);
void WOVR_8728B(void);
void WOVR_1E1BD(void);
u16  WOVR_0C7ED(u16 a6, u16 a8);
/* batch 126 */
void WOVR_92E18(void);
u16 WOVR_2BBAC(u16 a6, u16 a8);
int wiz_overlay_tests(void);
int wiz_overlay2_tests(void);

int wiz_tests(void);

/* WIZARDS overlay alternate far-call entries (offset fixed up by the
 * overlay loader; the annotated main-image address does not identify the
 * callee - see stubs.c). */
void WOVR_ALT_00EFF(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f);
void WOVR_ALT_022D0(u16 a, u16 b);
extern u16 stub_w00eff_args[6], stub_w00eff_calls;
extern u16 stub_w022d0_args[2], stub_w022d0_calls;
/* batch 127: alternate main-image entries of the 0x94xxx twin cluster */
u16 WOVR_ALT_02D59(void);
void WOVR_ALT_001ED(void);
void WOVR_ALT_001AA(void);
void WOVR_ALT_00230(void);
u16 WOVR_ALT_037C(u16 a, u16 b);
void WOVR_ALT_02F1E(void);
/* batch 128 alternate entries */
void WOVR_ALT_00650(u16 a);
void WOVR_ALT_01D25(void);
void WOVR_ALT_01DE6(void);
void WOVR_ALT_01E3E(void);
void WOVR_ALT_01FA5(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f);
void WOVR_ALT_01FAF(void);
void WOVR_ALT_02020(void);
void WOVR_ALT_02025(void);
void WOVR_ALT_0202A(void);
void WOVR_ALT_021AF(void);
void WOVR_ALT_021B4(void);
void WOVR_ALT_021D7(void);
void WOVR_ALT_021DC(void);
void WOVR_ALT_021C8(u16 a, u16 b, u16 c);
void WOVR_ALT_02A66(void);
void WOVR_ALT_02B20(void);
void WOVR_ALT_02DBE(void);
void WOVR_ALT_031A0(void);
void WOVR_ALT_033C3(u16 a);
void WOVR_ALT_03420(void);
void WOVR_ALT_03AC8(u16 a, u16 b);
void WOVR_ALT_03ACD(u16 a, u16 b, u16 c);
void WOVR_ALT_04684(u16 a, u16 b, u16 c);
u16 WOVR_ALT_04AA0(u16 a);
void WOVR_ALT_04AAA(u16 a);
void WOVR_ALT_04B20(void);
void WOVR_ALT_051A5(void);
extern u16 stub_w04aa0_result, stub_w04aa0_calls, stub_w04aa0_args[1];
/* batch 129 alternate entries */
u16 WOVR_ALT_01BE1(u16 a, u16 b, u16 c);
u16 WOVR_ALT_01C04(u16 a);
void WOVR_ALT_01C45(u16 a, u16 b);
void WOVR_ALT_01C4A(u16 a, u16 b);
u16 WOVR_ALT_01C4D(u16 a, u16 b);
void WOVR_ALT_01EAF(u16 a, u16 b, u16 c, u16 d);
void WOVR_ALT_01F20(u16 a);
void WOVR_ALT_01F25(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f);
void WOVR_ALT_00FED(void);
void WOVR_ALT_030B2(u16 a, u16 b, u16 c);
void WOVR_26E7C(u16 a, u16 b, u16 c);
void WOVR_27119(void);
u16 WOVR_ALT_01FE6(void);
void WOVR_ALT_02248(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f, u16 g);
void WOVR_ALT_02E34(void);
void WOVR_ALT_03248(u16 a);
u32 WOVR_ALT_03A20(u16 a, u16 b, u16 c);
void WOVR_ALT_03C25(void);
u16 WOVR_ALT_03C43(u16 a);
u16 WOVR_ALT_03C52(u16 a);
u16 WOVR_ALT_03D61(u16 a);
u16 WOVR_ALT_03E2F(u16 a);
u16 WOVR_ALT_03E52(u16 a);
void WOVR_ALT_03EA6(u16 a, u16 b);
u16 WOVR_ALT_04034(u16 a, u16 b);
u16 WOVR_ALT_04039(u16 a, u16 b, u16 c, u16 d);
u16 WOVR_ALT_0476B(u16 a);
u16 WOVR_ALT_047B1(u16 a, u16 b, u16 c);
u16 WOVR_ALT_051B9(u16 a, u16 b);
extern u16 stub_w01be1_result, stub_w01c04_result, stub_w01c4d_result;
extern u16 stub_w01fe6_result, stub_w03c43_result, stub_w03c52_result;
extern u16 stub_w03d61_result, stub_w03e2f_result, stub_w03e52_result;
extern u16 stub_w04034_result, stub_w04039_result, stub_w0476b_result;
extern u16 stub_w047b1_result, stub_w051b9_result;
extern u32 stub_w03a20_result;
/* batch 130 alternate entries */
void WOVR_ALT_01C3B(u16 a, u16 b, u16 c, u16 d, u16 e);
void WOVR_ALT_01CC3(void);
u16 WOVR_ALT_034A0(void);
void WOVR_ALT_01FB4(u16 a, u16 b, u16 c, u16 d);
void WOVR_ALT_02CAA(u16 a, u16 b);
void WOVR_ALT_0384D(u16 a, u16 b, u16 c, u16 d);
void WOVR_ALT_038DC(u16 a, u16 b);
void WOVR_ALT_03934(u16 a);
void WOVR_ALT_03A15(void);
u16 WOVR_ALT_0477F(u16 a);
u16 WOVR_ALT_047A2(u16 a);
extern u16 stub_w047a2_result, stub_w047a2_calls;
extern u16 stub_w034a0_result, stub_w0477f_result;
void WOVR_ALT_02DA5(void);
void WOVR_ALT_02DAF(u16 a,u16 b,u16 c);
/* batch 131 alternate entries */
void WOVR_ALT_02048(u16 a, u16 b, u16 c, u16 d, u16 e);
void WOVR_ALT_021BE(u16 a, u16 b);
void WOVR_ALT_0222A(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f);
void WOVR_ALT_02939(u16 a, u16 b);
void WOVR_ALT_030EB(u16 a, u16 b, u16 c);
u16 WOVR_ALT_03C2A(u16 a);
u16 WOVR_ALT_03C48(u16 a, u16 b);
u16 WOVR_ALT_03C4D(u16 a, u16 b);
void WOVR_ALT_02C8D(u16 a, u16 b, u16 c);
u16 WOVR_ALT_043A5(u16 a, u16 b, u16 c);
void WOVR_ALT_04B6B(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f, u16 g, u16 h, u16 i);
void WOVR_ALT_051D9(u16 a);
extern u16 stub_w03c2a_result, stub_w03c48_result, stub_w03c4d_result, stub_w043a5_result;
/* batch 133 alternate entries */
u16 WOVR_ALT_023AF(u16 a);
u16 WOVR_ALT_050A0(u16 a, u16 b, u16 c);
extern u16 stub_w023af_result, stub_w023af_calls, stub_w023af_args[1];
extern u16 stub_w050a0_result, stub_w050a0_calls, stub_w050a0_args[3];
/* batch 134 alternate entries */
void WOVR_ALT_02239(u16 a, u16 b, u16 c);
u16 WOVR_ALT_023D2(u16 a);
u16 WOVR_ALT_03CA5(u16 a);
u16 WOVR_ALT_0515E(u16 a, u16 b, u16 c);
extern u16 stub_w023d2_result, stub_w023d2_calls, stub_w023d2_args[1];
extern u16 stub_w03ca5_result, stub_w03ca5_calls, stub_w03ca5_args[1];
extern u16 stub_w0515e_result, stub_w0515e_calls, stub_w0515e_args[3];
/* batch 135 alternate entries */
u16 WOVR_ALT_026A0(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f);
u16 WOVR_ALT_023DC(u16 a);
extern u16 stub_w026a0_result, stub_w026a0_calls, stub_w026a0_args[6];
extern u16 stub_w023dc_result, stub_w023dc_calls, stub_w023dc_args[1];
/* batch 136 alternate entries */
u16 WOVR_ALT_03A2F(u16 a);
u32 WOVR_ALT_03A39(u16 a, u16 b, u16 c);
u16 WOVR_ALT_038E1(void);
extern u16 stub_w038e1_result, stub_w038e1_calls;
void WOVR_3B2E9(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);
void WOVR_3B264(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);
void WOVR_0BDD5(void);
u16 WOVR_32DCC(u16 a6);
u16 WOVR_4AB79(u16 a6);
void WOVR_2CB63(u16 a6, u16 a8);
void WOVR_2B462(u16 a6, u16 a8);
u16 WOVR_941EB(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12, u16 a14);
s16 WOVR_5D9E9(u16 a6, s16 a8, u16 aA);
extern u16 stub_w03a2f_result, stub_w03a2f_calls, stub_w03a2f_args[1];
extern u32 stub_w03a39_result, stub_w03a39_calls, stub_w03a39_args[3];
/* batch 137 alternate entries */
u16 WOVR_ALT_05867(u16 a, u16 b, u16 c, u16 d, u16 e);
void WOVR_ALT_03C75(u16 *a, u16 *b, u16 *c, u16 d);
extern u16 stub_w05867_result, stub_w05867_calls, stub_w05867_args[5];
extern u16 stub_w03c75_calls;
/* batch 138 alternate entries */
void WOVR_ALT_01DB9(u16 *arr, u16 *count, u16 aA, u16 a8, u16 a6);
extern u16 stub_w01db9_calls;
/* batch 139 alternate entries */
void WOVR_ALT_01EBE(u16 count_off, u16 arr_off);
void WOVR_ALT_01DC3(u16 count, u16 arr_off);
extern u16 stub_w01ebe_calls, stub_w01dc3_calls;
/* batch 140 alternate entries */
void WOVR_ALT_04D52(u16 a, u16 b, u16 c, u16 d, u16 *o1, u16 *o2);
u16 WOVR_ALT_029C8(u16 a);
u16 WOVR_ALT_02B2A(void);
u16 WOVR_ALT_012B6(u16 a, u16 b, u16 c);
void WOVR_ALT_00981(u16 a, u16 b, u16 c, u16 d, u16 e);
extern u16 stub_w04d52_calls;
extern u16 stub_w029c8_result, stub_w029c8_calls;
extern u16 stub_w02b2a_result, stub_w02b2a_calls;
extern u16 stub_w012b6_result, stub_w012b6_calls;
extern u16 stub_w00981_calls;
/* batch 142 alternate entries */
u16 WOVR_ALT_03D57(u16 a, u16 b);
u16 WOVR_ALT_045AA(u16 a);
u16 WOVR_ALT_05127(u16 a, u16 b, u16 c);
u16 WOVR_ALT_00CC8(u16 a, u16 b, u16 c, u16 d, u16 e);
u16 WOVR_ALT_01C91(void);
extern u16 stub_w03d57_result, stub_w03d57_calls;
extern u16 stub_w045aa_result, stub_w045aa_calls;
extern u16 stub_w05127_result, stub_w05127_calls;
extern u16 stub_w00cc8_result, stub_w00cc8_calls;
extern u16 stub_w01c91_result, stub_w01c91_calls;
/* batch 143 alternate entries */
u16 WOVR_ALT_03C7F(u16 a);
extern u16 stub_w03c7f_result, stub_w03c7f_calls;
/* batch 144 alternate entries */
u16 WOVR_ALT_03CC3(u16 a);
extern u16 stub_w03cc3_result, stub_w03cc3_calls;
/* batch 145 */
void WOVR_ALT_02AF7(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f);
extern u16 stub_w02af7_calls;
/* batch 146 */
u16 WOVR_B34E8(u16 a6, u16 a8, u16 aA);
void WOVR_68A4E(u16 a6, u16 a8, u16 aA);
void WOVR_0BB89(void);
void WOVR_0BCBC(void);
u16 WOVR_153A4(u16 a6, u16 a8);
u16 WOVR_6412F(u16 a6);
u16 WOVR_64E38(u16 a6);
void WOVR_ALT_008E1(u16 x, u16 y, u16 s);
void WOVR_ALT_0080D(u16 a, u16 b, u16 c, u16 d, u16 e);
u16 WOVR_ALT_00936(u16 a, u16 b, u16 c);
void WOVR_ALT_002B2(u16 a, u16 b, u16 c);
void WOVR_ALT_00A9B(u16 a, u16 b);
void WOVR_ALT_00001(u16 a, u16 b, u16 c, u16 d, u16 e);
extern u16 stub_w02d59_calls, stub_w02d59_result;
extern u16 stub_w01ed_calls, stub_w01aa_calls, stub_w0230_calls;
extern u16 stub_w037c_args[2], stub_w037c_calls, stub_w037c_result;
extern u16 stub_w02f1e_calls;
extern u16 stub_w08e1_args[3], stub_w08e1_calls;
extern u16 stub_w080d_args[5], stub_w080d_calls;
extern u16 stub_w0936_args[3], stub_w0936_calls, stub_w0936_result;
extern u16 stub_w02b2_args[3], stub_w02b2_calls;
extern u16 stub_w0a9b_args[2], stub_w0a9b_calls;
extern u16 stub_w0001_args[5], stub_w0001_calls;
/* batch 127 */
void WOVR_95401(void);
u16 WOVR_94F1D(u16 a6, u16 a8, u16 aA, u16 aC);
u16 WOVR_94980(u16 a6);
void WOVR_95DC4(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12,
                u16 a14, u16 a16, u16 a18, u16 a1A, u16 a1C, u16 a1E);
void WOVR_96344(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12,
                u16 a14, u16 a16, u16 a18, u16 a1A, u16 a1C, u16 a1E);
void WOVR_95FE7(void);
void WOVR_9657B(void);
void WOVR_41F70(void);
void WOVR_B0F80(u16 a6);
/* batch 128 */
void WOVR_A119E(void);
void WOVR_0215B(void);
void WOVR_2F924(void);
void WOVR_6937C(u16 a6);
void WOVR_2B33F(u16 a6, u16 a8);
void WOVR_3BB85(void);
void WOVR_6E54E(u16 a6);
void WOVR_20720(void);
void WOVR_4012E(u16 a6);
void WOVR_101B6(void);
void WOVR_2E75F(void);
void WOVR_75DAF(void);
void WOVR_4882D(void);
void WOVR_48800(void);
void WOVR_09FA7(void);
void WOVR_343E7(void);
void WOVR_09FD6(void);
/* batch 129 */
void WOVR_3DF40(void);
u16 WOVR_3BB45(u16 a6);
void WOVR_66077(void);
void WOVR_2819B(u16 a6, u16 a8);
void WOVR_31C00(u16 a6);
void WOVR_413DE(u16 a6);
u16 WOVR_82FCA(void);
void WOVR_021B0(u16 a6);
void WOVR_02613(void);
u16 WOVR_045E0(u16 a6, u16 a8);
u16 WOVR_08231(u16 a6, u16 a8);
void WOVR_10B63(void);
void WOVR_126E0(void);
u16 WOVR_13AA6(u16 a6, u16 a8);
u16 WOVR_0B19F(u16 a6, u16 a8, u16 aA, u16 aC);
void WOVR_0CA6A(void);
u16 WOVR_0D386(u16 a6, u16 a8);
u16 WOVR_0D4FA(u16 a6, u16 a8);
u16 WOVR_0F74E(void);
u16 WOVR_0F8F8(void);
u16 WOVR_0F9D6(void);
void WOVR_13990(void);
u16 WOVR_17438(u16 a6);
u16 WOVR_17491(u16 a6);
u16 WOVR_175B2(u16 a6);
u16 WOVR_1760A(u16 a6);
u16 WOVR_39668(u16 a6, u16 a8);
void WOVR_3B101(void);
void WOVR_3D221(void);
u16 WOVR_3D24A(u16 a6, u16 a8);
u16 WOVR_3D537(u16 a6, u16 a8, u16 aA, u16 aC);
u16 WOVR_63F40(u16 a6, u16 a8, u16 aA, u16 aC);
u16 WOVR_63FF9(u16 a6);
u16 WOVR_69690(u16 a6);
void WOVR_823A7(void);
u16 WOVR_83556(u16 a6);
void WOVR_84023(u16 a6, u16 a8, u16 aA);
u16 WOVR_B5036(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10);
void WOVR_9D3FF(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10);
void WOVR_12B89(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10);
void WOVR_1637A(u16 a6, u16 a8);
u16 WOVR_2AFBA(void);
u16 WOVR_B514C(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);
u16 WOVR_2C0C9(u16 a6, u16 a8, u16 aA, u16 aC);
u16 WOVR_32EDB(void);
void WOVR_5CFA1(u16 a6);
u16 WOVR_63B60(u16 a6);
u16 WOVR_82A44(u16 a6, u16 a8);
u16 WOVR_82B29(u16 a6, u16 a8);
u16 WOVR_82CBC(u16 a6, u16 a8);
u16 WOVR_82D93(u16 a6, u16 a8);
u16 WOVR_82E13(u16 a6, u16 a8);
u16 WOVR_B264D(u16 a6, u16 a8, u16 aA, u16 aC);
u16 WOVR_B26BD(u16 a6, u16 a8, u16 aA, u16 aC);
u16 WOVR_B272D(u16 a6, u16 a8, u16 aA, u16 aC);
u16 WOVR_B279D(u16 a6, u16 a8, u16 aA, u16 aC);
/* batch 130 */
void WOVR_02210(void);
void WOVR_022F8(void);
void WOVR_0741F(void);
void WOVR_34396(void);
void WOVR_39CCF(u16 a6);
void WOVR_40B04(u16 a6);
void WOVR_59033(void);
void WOVR_5B0DC(void);
void WOVR_67250(void);
void WOVR_74156(u16 a6, u16 a8, u16 aA);
/* batch 132 */
void WOVR_39D19(void);
u16 WOVR_B239F(u16 a6,u16 a8,u16 aA,u16 aC,u16 aE);
u16 WOVR_B242C(u16 a6,u16 a8,u16 aA,u16 aC,u16 aE);
u16 WOVR_B24B0(u16 a6,u16 a8,u16 aA,u16 aC,u16 aE);
u16 WOVR_B2534(u16 a6,u16 a8,u16 aA,u16 aC,u16 aE);
u16 WOVR_B25B8(u16 a6,u16 a8,u16 aA,u16 aC,u16 aE);
u16 WOVR_B288B(u16 a6,u16 a8,u16 aA,u16 aC,u16 aE);
/* batch 131 */
void WOVR_09F47(void);
void WOVR_0FC7E(void);
void WOVR_1DBE7(u16 a6, u16 a8, u16 aA);
void WOVR_2B3EB(u16 a6, u16 a8, u8 aA);
u16 WOVR_33022(u16 a6, u16 a8, u16 aA);
void WOVR_3351D(u16 a6, u16 a8);
u16 WOVR_52D1B(u16 a6);
u16 WOVR_740F6(u16 a6, u16 a8, u16 aA, u16 aC);
void WOVR_75D40(void);
void WOVR_7A35D(void);
u16 WOVR_87841(u16 a6);
u16 WOVR_A6285(u16 a6);
u16 WOVR_A6D88(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12, u16 a14, u16 a16);
u16 WOVR_A69B0(u16 a6, u16 a8, u16 aA, u16 aC);

/* small WIZARDS overlay wrappers / leaves */
void WOVR_0761F(void);
u16  WOVR_082A8(u16 a6, u16 a8);
void WOVR_1D4A7(void);
void WOVR_2680C(void);
u16  WOVR_276D0(u16 a6, u16 a8, u16 aA, u16 aC);
/* stubs for unresolved WIZARDS overlay callees */
void WOVR_0762E(void);
void WOVR_1D4B1(void);
u16  WOVR_27704(u16 a6, u16 a8);

/* batch 133 */
u16 WOVR_2F74A(u16 a6, u16 a8);

/* batch 134 */
void WOVR_5A783(void);
void WOVR_5AADB(u16 a6);
void WOVR_98E53(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10,
                u16 a12, u16 a14, u16 a16);
u16 WOVR_AFC80(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE);

/* batch 135 */
void WOVR_7EF8D(u16 a6);
void WOVR_AEBEF(u16 a6);

/* batch 136 */
void WOVR_5B4BB(void);

#endif /* MOM_H */
