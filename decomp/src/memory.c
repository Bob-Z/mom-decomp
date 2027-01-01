/* Memory image and low-level accessors.
 *
 * mom_image holds the unrelocated load image of the active executable
 * (MAGIC.EXE by default, 0x2efe0 bytes; WIZARDS.EXE is 0x37f80).  A production
 * build would load the EXE at run time; the test harness fills the array from
 * the file and switches the geometry with mom_select_context.
 */
#include "mom.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#ifdef MOM_USE_SDL2
#include "platform_sdl.h"
#endif

u8 mom_image[MOM_IMAGE_MAX];
unsigned mom_ds_base = MAGIC_DS_BASE;
unsigned mom_image_size = MAGIC_IMAGE_SIZE;

/* Emulated SP for the near-heap/stack overflow checks (the host stack is
 * unrelated to the original 64K DOS data segment). */
u16 mom_stack_pointer = 0xff00;

/* Carry flag of the last reconstructed routine that returns a flag in CF. */
u16 cpu_carry;

/* 0x212f7 - free space query.
 * If the current arena block (DS:0xbc) exists, returns
 *     ES:[0x10] - DS:0xb0        with carry clear
 * when that difference does not borrow; otherwise returns
 *     DS:0xb6 - DS:0xb0          with carry set. */
u16 FUNC_212F7(void)
{
    u16 es = NRD16(0xbc);
    if (es != 0) {
        u16 size = mom_rd16(((unsigned)es << 4) + 0x10);
        u16 ax = (u16)(size - NRD16(0xb0));
        if (size >= NRD16(0xb0)) { cpu_carry = 0; return ax; }
    }
    cpu_carry = 1;
    return (u16)(NRD16(0xb6) - NRD16(0xb0));
}

/* 0x21313 - paragraphs needed for the block whose size word is at seg:[8]
 * (rounded up: (size + 0x11) >> 4).  ES is modelled as the argument. */
u16 FUNC_21313(u16 seg) {
    return (u16)((mom_rd16(((unsigned)seg << 4) + 8) + 0x11) >> 4);
}

/* 0x2131f - paragraphs for the block at seg:[8] plus the second block at
 * seg:[0xa].  The original returns the first term in AX and the sum in DX;
 * we pack that DX:AX pair into a 32-bit result (DX high). */
u32 FUNC_2131F(u16 seg) {
    unsigned base = (unsigned)seg << 4;
    u16 ax = (u16)((mom_rd16(base + 8) + 0x11) >> 4);
    u16 dx = (u16)((mom_rd16(base + 0xa) + 0xf) >> 4);
    dx = (u16)(dx + ax);
    return ((u32)dx << 16) | ax;
}

/* 0x212a7 - account ES's paragraphs in DS:0xb0 and append ES to the linked
 * list headed by segment 0x2156 (next link at +0x1c of each node). */
void FUNC_212A7(u16 es) {
    u16 p = 0x2156;
    NWR16(0xb0, (u16)(NRD16(0xb0) + FUNC_21313(es)));
    while (mom_rd16(((unsigned)p << 4) + 0x1c) != 0)
        p = mom_rd16(((unsigned)p << 4) + 0x1c);
    mom_wr16(((unsigned)p << 4) + 0x1c, es);
    mom_wr16(((unsigned)es << 4) + 0x1c, 0);
}

/* ------------------------------------------------------------------------
 * Arena block management (0x210CC-0x2145C).
 *
 * A block segment carries a 0x20-byte header followed by 5-byte far-jump
 * stubs (`EA off seg`).  The DS globals are:
 *   0xa0  current block id        0xa4/0xa6  file size (lo/hi)
 *   0xa8  arena limit             0xaa       largest block
 *   0xb0  free paragraphs         0xb2/0xb4  total/reserved paragraphs
 *   0xb6  arena top               0xb8       open file handle
 *   0xba  grow counter            0xbc       current arena segment
 * ---------------------------------------------------------------------- */

/* Near calls through DS-held function pointers: the target offsets live in
 * the runtime-loaded driver area, so the host model records them. */
u16 near_call_log[8];
unsigned near_call_count;
void near_indirect_call(u16 off) {
    if (near_call_count < 8) near_call_log[near_call_count] = off;
    near_call_count++;
}

/* 0x21223 - rewrite the jump stubs of the block at ES (5-byte entries from
 * +0x20: `EA offset segment`).  The entry keyed by ES:[0x10] is located in
 * the arena list (0x212C5) and its word +2 exchanged with the old count; the
 * count is stored back at ES:[2].  Each stub is then rebuilt as
 * `EA <old offset> <DS:0xa0>` and terminated by a zero byte.
 * BP is the arena-list offset held by the subsystem (an explicit parameter
 * here because the original keeps it in the BP register). */
void FUNC_21223(u16 es, u16 bp) {
    unsigned base = (unsigned)es << 4;
    u16 cx, di;

    if (mom_rd8(base + 0x20) == 0xcd) return;
    cx = FUNC_212C5(es, bp, es, mom_rd16(base + 0x10), 0);
    mom_wr16(base + 2, cx);
    cx = mom_rd16(base + 0xc);
    di = 0x20;
    while (cx--) {
        u16 dx = mom_rd16(base + di + 1);
        mom_wr16(base + di, NRD16(0xa0));
        mom_wr16(base + di + 2, dx);
        mom_wr8(base + di + 4, 0);
        di = (u16)(di + 5);
    }
}

/* 0x211e4 - restore the stubs of the block at ES when it is in use: if the
 * block has a size (ES:[0xc]) and is not already a plain `int` stub table
 * (ES:[0x20] != 0xEA), the entry keyed by ES:[0x10] is looked up in the
 * arena list and its +2 word exchanged with ES:[2].  Every stub is then
 * rewritten as `EA <old +2 word> <ES:[0x10]>` followed by a zero byte. */
void FUNC_211E4(u16 es, u16 bp) {
    unsigned base = (unsigned)es << 4;
    u16 bx, cx, di;

    if (mom_rd16(base + 0xc) == 0) return;
    if (mom_rd8(base + 0x20) == 0xea) return;
    cx = mom_rd16(base + 2);
    if (cx != 0)
        cx = FUNC_212C5(es, bp, mom_rd16(base + 0x10), es, cx);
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

/* 0x21256 - move ES's block into the space at DS:0xb0.  The payload
 * ES:[8] bytes is copied word-wise between the old segment ES:[0x10] and
 * the new one; the direction is chosen from the segment order.  The block's
 * stubs are then relocated (0x212D1) and their segment fields rewritten.
 * ES:[0xe] receives the block segment. */
void FUNC_21256(u16 es, u16 bp) {
    unsigned base = (unsigned)es << 4;
    u16 ax = NRD16(0xb0);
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
    /* `dec ax; mov ds,ax; mov [0xe],es; inc ax` with AX = DS:0xb0: the block
     * segment is stored at the last word before the block, not in DS:0xe. */
    mom_wr16((((unsigned)NRD16(0xb0)) << 4) - 2, es);
    if (mom_rd8(base + 0x20) == 0xcd) return;
    (void)FUNC_212D1(es, bp, ax, dx, cx);
    {
        u16 n = mom_rd16(base + 0xc);
        u16 di = 0x23;
        for (i = 0; i < n; ++i, di = (u16)(di + 3))
            mom_wr16(base + di, ax);
    }
}

/* 0x211a9 - release the arena chain starting at DS:0xbc.  Every block is
 * pushed while walking to the end; they are then freed back-to-front,
 * relinking ES:[0x1c] as it goes (0x21256) and updating the free count.
 * DS:0xb0 is finally reset from DS:0xb4. */
void FUNC_211A9(u16 bp)
{
    u16 stack[0x400];
    unsigned n = 0;
    u16 ax = NRD16(0xbc);

    do {
        if (n >= 0x400) break;
        stack[n++] = ax;
        ax = mom_rd16(((unsigned)ax << 4) + 0x1c);
    } while (ax != 0);
    NWR16(0xbc, ax);
    NWR16(0xb0, NRD16(0xb6));
    while (n) {
        u16 es = stack[--n];
        NWR16(0xbc, es);
        mom_wr16(((unsigned)es << 4) + 0x1c, NRD16(0xbc));
        NWR16(0xbc, es);
        NWR16(0xb0, (u16)(NRD16(0xb0) - FUNC_21313(es)));
        FUNC_21256(es, bp);
    }
    NWR16(0xb0, NRD16(0xb4));
}

/* 0x21191 - relocate the block at ES: rewrite its stubs (0x21223), call the
 * near handler at DS:0x10 when the block id is 0x4c8, then clear ES:[0x10].
 * BP is the arena-list offset (see 0x21223). */
void FUNC_21191(u16 es, u16 bp) {
    unsigned base = (unsigned)es << 4;
    FUNC_21223(es, bp);
    if (mom_rd16(base + 0x18) == 0x4c8)
        near_indirect_call(NRD16(0x10));
    mom_wr16(base + 0x10, 0);
}

/* 0x210cc - grow the arena until it can hold DX paragraphs, where DX is the
 * second block's paragraph count from 0x2131F(ES).  Each pass either
 * releases memory (0x211a9 when 0x212f7 borrowed) or advances DS:0xbc to the
 * next block and reclaims it (0x21191 + size, or decrement ES:[0x1b] and
 * move the block).  Finally ES:[0x10] (ES = the original argument) takes
 * the free-paragraph count.  BP is the arena-list offset. */
void FUNC_210CC(u16 es, u16 bp)
{
    u16 es0 = es;
    u16 dx = (u16)(FUNC_2131F(es) >> 16);
    u16 ax, cf;

    NWR16(0xba, (u16)(NRD16(0xba) + 1));
    for (;;) {
        ax = FUNC_212F7();
        cf = cpu_carry;
        if (!(dx > ax)) break;
        if (cf) FUNC_211A9(bp);
        es = NRD16(0xbc);
        ax = mom_rd16(((unsigned)es << 4) + 0x1c);
        NWR16(0xbc, ax);
        if (mom_rd8(((unsigned)es << 4) + 0x1b) == 0) {
            FUNC_21191(es, bp);
            (void)FUNC_21313(es);
        } else {
            unsigned base = (unsigned)es << 4;
            mom_wr8(base + 0x1b, (u8)(mom_rd8(base + 0x1b) - 1));
            FUNC_21256(es, bp);
            FUNC_212A7(es);
        }
    }
    mom_wr16(((unsigned)es0 << 4) + 0x10, NRD16(0xb0));
}

/* 0x21116 - arena driver: allocate/reclaim space for the block at ES and
 * rebuild its stubs.  DS:0xac counts the passes.  When the block is already
 * backed (ES:[0x10] != 0) its busy byte is set and ES:[0x1a] gets bit 2;
 * otherwise bit 3 is set, the arena is grown (0x210cc), DS:0xe records the
 * block and the near handler at ES:0x18 is called (carry = failure).  Then
 * 0x212a7 accounts the block, 0x211e4 rewrites its stubs and the
 * ES:[0x1a] low bits are added to ES:[0x1b].  Finally the free space is
 * compared against the next block's size and DS:0xa8 limit, calling
 * 0x21223/0x21313 for each block that needs it. */
u16 arena_callback_carry;
void FUNC_21116(u16 es, u16 bp)
{
    unsigned base = (unsigned)es << 4;
    u16 ax, cx;

    NWR16(0xac, (u16)(NRD16(0xac) + 1));
    if (mom_rd16(base + 0x10) != 0) {
        mom_wr8(base + 0x1b, 1);
        mom_wr8(base + 0x1a, (u8)(mom_rd8(base + 0x1a) | 4));
    } else {
        mom_wr8(base + 0x1a, (u8)(mom_rd8(base + 0x1a) | 8));
        FUNC_210CC(es, bp);
        /* 0x210CC leaves AX = DS:0xb0; `dec ax; mov ds,ax; mov [0xe],es`
         * stores the block segment just before the block. */
        mom_wr16((((unsigned)NRD16(0xb0)) << 4) - 2, es);
        near_indirect_call(mom_rd16(base + 0x18));
        if (arena_callback_carry) { FUNC_031EB(); return; }
        FUNC_212A7(es);
    }
    FUNC_211E4(es, bp);
    mom_wr8(base + 0x1b,
            (u8)(mom_rd8(base + 0x1b) + (mom_rd8(base + 0x1a) & 3)));
    ax = FUNC_212F7();
    for (;;) {
        es = NRD16(0xbc);
        cx = mom_rd16(((unsigned)es << 4) + 0x1c);
        if (cx == 0 || ax >= NRD16(0xa8)) break;
        if (mom_rd8(((unsigned)es << 4) + 0x1b) != 0) {
            ax = 0;
        } else {
            FUNC_21223(es, bp);
            ax = FUNC_21313(es);
        }
        ax = (u16)(ax + cx);
    }
}

/* 0x20cb2 - swap the interrupt vector [0xa1] with the handler stored at
 * DS:2/DS:4, then close the handle at DS:0xb8 or open the file named at
 * DS:0x1c with access byte DS:6. */
void FUNC_20CB2(void)
{
    u16 n = NRD8(0xa1);
    u16 old_off, old_seg;

    dos_get_vector_shim(n, &old_off, &old_seg);
    dos_set_vector_shim(n, NRD16(2), NRD16(4));
    NWR16(2, old_off);
    NWR16(4, old_seg);

    if (NRD16(0xb8) != 0) {
        (void)dos_close_shim(NRD16(0xb8));
        NWR16(0xb8, 0);
    } else {
        NWR16(0xb8, dos_open_shim(0x1c));
    }
}

/* 0x20d05 - driver teardown: close the open data file (0x20cb2 when
 * DS:0xb8 is set) and call the two near handlers at DS:0x14 / DS:0x12. */
void FUNC_20D05(void)
{
    if (NRD16(0xb8) != 0) FUNC_20CB2();
    near_indirect_call(NRD16(0x14));
    near_indirect_call(NRD16(0x12));
}

/* 0x21405 - release the block passed in ES ([bp+8]) when it is the current
 * one (DS:0xa0 == ES:[0]): if it is free or already plain stubs, run the
 * arena driver 0x21116, clear ES:[0x1a] bit 3 (saving it) and far-call the
 * handler at DS:0x16 with BX = the id argument and AX = the saved bit as a
 * signed byte; the block's ES:[0x10] is returned. */
u16 FUNC_21405(u16 id, u16 es, u16 bp)
{
    unsigned base = (unsigned)es << 4;

    if (NRD16(0xa0) != mom_rd16(base)) return es;
    if (mom_rd16(base + 0x10) == 0 || mom_rd8(base + 0x20) == 0xcd) {
        u16 al;
        FUNC_21116(es, bp);
        al = (u16)(mom_rd8(base + 0x1a) & 8);
        mom_wr8(base + 0x1a, (u8)(mom_rd8(base + 0x1a) & 0xf7));
        driver_call_ax = (u16)(s16)(s8)al;
        driver_call_bx = id;
        driver_entry_call(NRD16(0x18), NRD16(0x16));  /* DS:[0x16] far ptr */
    }
    return mom_rd16(base + 0x10);
}

u8 mom_rd8(unsigned addr) {
    if (addr >= MOM_IMAGE_MAX) return 0;
    return mom_image[addr];
}

/* Optional test clock: when nonzero, every read of the BIOS tick word
 * (0040:006C in the load image) advances it by this amount.  Busy-wait
 * loops that poll the timer (e.g. 0x486C) then terminate under the
 * deterministic harness, which has no asynchronous time. */
u16 bios_tick_advance;

u16 mom_rd16(unsigned addr) {
    if (addr == 0x46c && bios_tick_advance) {
        u16 v = (u16)(mom_rd8(addr) | ((u16)mom_rd8(addr + 1) << 8));
        mom_wr16(addr, (u16)(v + bios_tick_advance));
        return v;
    }
    return (u16)(mom_rd8(addr) | ((u16)mom_rd8(addr + 1) << 8));
}

void mom_wr8(unsigned addr, u8 v) {
    if (addr < MOM_IMAGE_MAX) mom_image[addr] = v;
}

void mom_wr16(unsigned addr, u16 v) {
    mom_wr8(addr, (u8)(v & 0xff));
    mom_wr8(addr + 1, (u8)(v >> 8));
}

/* DOS shims.  These are placeholders until the DOS-layer functions are
 * reconstructed; they keep the C buildable on a modern host. */
u16 mom_dos_write(u16 handle, u16 off, u16 len) {
    (void)handle; (void)off; (void)len;
    return len;    /* original returns AX = bytes written */
}

u16 mom_dos_ioctl(u16 handle) {
    (void)handle;
    return 0;
}

/* Placeholders for the DOS-layer functions; values mirror a typical DOS 6.x
 * environment with 2.7 MB EMS so the entry path can be exercised. */
u16 dos_get_version(void) { return 0x061e; }  /* AL=6, AH=0x1e */
u16 psp_word(u16 off) { (void)off; return 0x9f00; }
u16 dos_alloc_paras(u16 n) { (void)n; return dos_alloc_paras_result; }
u16 dos_alloc_paras_result = 0x2000;
u16 dos_unlink_path, dos_unlink_error;
u16 dos_unlink_shim(u16 path_off) {
    dos_unlink_path = path_off;
    return dos_unlink_error;             /* 0 = success, else DOS error */
}
int dos_free_mem(u16 seg) { (void)seg; return 0; }
int dos_resize_result;
int dos_resize_mem(u16 seg, u16 paras) { (void)seg; (void)paras; return dos_resize_result; }
void dos_set_strategy(u16 mode) { (void)mode; }
u16 dos_select_drive;       /* DL of the last INT 21h/0Eh */
u16 dos_current_drive;      /* modelled current drive (0 = A:) */
u16 dos_select_ax = 5;      /* AX result: AL = number of logical drives */
u16 dos_select_disk_shim(u16 drive) {
    dos_select_drive = drive;
    dos_current_drive = (u16)(drive & 0xff);
    return dos_select_ax;
}
/* INT 21h AH=44h ioctl (host model). */
u16 dos_ioctl_dx = 0x80, dos_ioctl_shim_result = 1, dos_ioctl_error;
u16 dos_ioctl_shim(u16 handle, u16 al, u16 cx, u16 *dx) {
    (void)handle; (void)al; (void)cx;
    if (dos_ioctl_error) return dos_ioctl_error;
    *dx = dos_ioctl_dx;
    return 0;
}
u16 dos_ivt[0x100][2];   /* modelled interrupt vectors: {offset, segment} */
void dos_get_vector_shim(u16 n, u16 *off, u16 *seg) {
    *off = dos_ivt[n & 0xff][0];
    *seg = dos_ivt[n & 0xff][1];
}
void dos_set_vector_shim(u16 n, u16 off, u16 seg) {
    dos_ivt[n & 0xff][0] = off;
    dos_ivt[n & 0xff][1] = seg;
}
u16 dos_disk_free_ax = 4;   /* AX from INT 21h AH=36h */
u16 dos_disk_free_drive;
u16 dos_disk_free_shim(u16 drive) {
    dos_disk_free_drive = drive;
    return dos_disk_free_ax;
}
int dos_ems_pages(u16 n) { (void)n; return 0; }
void bios_get_time(u16 *cx, u16 *dx) { *cx = 0; *dx = 0; }
static u8 vga_dac_index;
static u8 vga_dac_comp;
static u8 vga_dac_rgb[3];
u32 mom_vga_palette[256];
static u8 vga_seq_index, vga_seq_map_mask = 0x0f;
static u8 vga_gc_index, vga_gc_read_map;
static u8 vga_gc_data8;
void vga_out(u16 port, u8 val) {
    if (port == 0x3c4) { vga_seq_index = val; return; }
    if (port == 0x3c5) {
        if (vga_seq_index == 0x02) vga_seq_map_mask = val;
        return;
    }
    if (port == 0x3ce) { vga_gc_index = val; return; }
    if (port == 0x3cf) {
        if (vga_gc_index == 0x04) vga_gc_read_map = val & 3;
        if (vga_gc_index == 0x08) vga_gc_data8 = val;
        /* index 5 = mode register (not fully modeled) */
        return;
    }
    if (port == 0x3c8) { vga_dac_index = val; vga_dac_comp = 0; return; }
    if (port == 0x3c9) {
        vga_dac_rgb[vga_dac_comp++] = val;
        if (vga_dac_comp >= 3) {
            /* VGA DAC is 6-bit; scale to 8-bit */
            mom_vga_palette[vga_dac_index] = 0xFF000000u |
                ((u32)((vga_dac_rgb[0] * 255u) / 63u) << 16) |
                ((u32)((vga_dac_rgb[1] * 255u) / 63u) << 8) |
                ((u32)((vga_dac_rgb[2] * 255u) / 63u));
            vga_dac_index++;
            vga_dac_comp = 0;
        }
        return;
    }
    (void)port; (void)val;
}
/* Synthetic VGA memory (4 planes x 64K) for Mode X + linear mode 13h. */
static u8 vram_linear[0x10000];
static u8 vram_plane[4][0x10000];
const u8 *mom_vram(void) { return vram_linear; }
const u8 *mom_vram_plane(int plane) { return (plane>=0 && plane<4) ? vram_plane[plane] : vram_linear; }
static unsigned vga_addr(u16 seg, u16 off) {
    unsigned phys = ((unsigned)seg << 4) + (unsigned)off;
    if (phys >= 0xA0000u) phys -= 0xA0000u;
    return phys & 0xFFFFu;
}
u16 vga_rd16(u16 seg, u16 off) {
    unsigned a = vga_addr(seg, off);
    u8 p = vga_gc_read_map & 3;
    if (a + 1 >= 0x10000) return 0;
    /* if planar read map was explicitly used, read from plane; else linear */
    if (vga_gc_index == 0x04) {
        return (u16)(vram_plane[p][a] | ((u16)vram_plane[p][a + 1] << 8));
    }
    return (u16)(vram_linear[a] | ((u16)vram_linear[a + 1] << 8));
}
u8 vga_rd8(u16 seg, u16 off) {
    unsigned a = vga_addr(seg, off);
    u8 p = vga_gc_read_map & 3;
    if (vga_gc_index == 0x04) return vram_plane[p][a];
    return vram_linear[a];
}
void vga_wr8(u16 seg, u16 off, u8 v) {
    unsigned a = vga_addr(seg, off);
    int i;
    u8 mask = (vga_seq_index == 0x02) ? vga_seq_map_mask : 0x0f;
    if (a >= 0x10000) return;
    for (i = 0; i < 4; ++i) {
        if (mask & (1u << i)) vram_plane[i][a] = v;
    }
    vram_linear[a] = v;
}
void vga_wr16(u16 seg, u16 off, u16 v) {
    unsigned a = vga_addr(seg, off);
    int i;
    u8 mask = (vga_seq_index == 0x02) ? vga_seq_map_mask : 0x0f;
    if (a + 1 >= 0x10000) return;
    for (i = 0; i < 4; ++i) {
        if (mask & (1u << i)) {
            vram_plane[i][a] = (u8)v;
            vram_plane[i][a + 1] = (u8)(v >> 8);
        }
    }
    vram_linear[a] = (u8)v; vram_linear[a + 1] = (u8)(v >> 8);
}

static u32 bios_tick = 0;
u32 bios_tick32(void) { return bios_tick; }
void bios_tick_set(u32 v) { bios_tick = v; }

/* BIOS data area bytes (40:0000-40:00FF); the tick counter above is the
 * modelled 40:6C dword. */
u8 bios_data[0x100];
u8 bios_data_rd8(u16 off) { return bios_data[off & 0xff]; }
void bios_data_wr8(u16 off, u8 v) { bios_data[off & 0xff] = v; }

/* 0x3da bit 3 alternates so both retrace-wait loops terminate; bit 0
 * alternates too (0x09/0x00) for the VGA-word copy retrace sync. */
u8  vga_in(u16 port) {
    static unsigned phase = 0;
    if (port == 0x3c5) {
        if (vga_seq_index == 0x02) return vga_seq_map_mask;
        return 0;
    }
    if (port == 0x3cf) {
        if (vga_gc_index == 0x04) return vga_gc_read_map;
        if (vga_gc_index == 0x08) return vga_gc_data8;
        return 0;
    }
    if (port == 0x3da) return (u8)((phase++ & 1u) ? 0x00 : 0x09);
    (void)port;
    return 0;
}
void bios_get_cursor(void) { }
static u16 test_key = 0;
void bios_set_test_key(u16 k) { test_key = k; }
u16 bios_get_key_extended(void) {
#ifdef MOM_USE_SDL2
    u16 k;
    mom_sdl_pump();
    k = mom_sdl_poll_key();
    if (k) return k;
#endif
    return test_key;
}
/* Non-consuming key check (INT 16h AH=11h style). */
u16 bios_key_check(void) {
#ifdef MOM_USE_SDL2
    mom_sdl_pump();
    if (mom_sdl_key_available()) return 1;
#endif
    return (u16)(test_key != 0);
}

/* DOS-layer shims: deterministic stand-ins for the real interrupts. */
typedef struct { u8 *r; u32 rlen; u32 rpos; u8 *w; u32 wcap; u32 wpos; int owned; } DosHandle;
static DosHandle dh[16];

void dos_handle_set_buf(u16 handle, const u8 *data, u16 len) {
    if (handle >= 16) return;
    if (dh[handle].owned && dh[handle].r) { free(dh[handle].r); }
    dh[handle].r = (u8 *)(uintptr_t)data; dh[handle].rlen = len; dh[handle].rpos = 0; dh[handle].owned = 0;
}
void dos_handle_set_writable(u16 handle, u8 *out, u16 cap) {
    if (handle >= 16) return;
    dh[handle].w = out; dh[handle].wcap = cap; dh[handle].wpos = 0;
}
u32 dos_handle_tell(u16 handle) { return (handle < 16) ? dh[handle].rpos : 0; }

u16 dos_handle_read(u16 handle, u16 dst_near, u16 count) {
    DosHandle *h;
    u16 n = 0;
    if (handle >= 16) return 0xffff;
    h = &dh[handle];
    while (n < count && h->r && h->rpos < h->rlen) {
        mom_wr8(NEAR_ADDR((u16)(dst_near + n)), h->r[h->rpos++]);
        n++;
    }
    return n;
}
u16 dos_handle_write(u16 handle, u16 src_near, u16 count) {
    DosHandle *h;
    u16 n = 0;
    if (handle >= 16) return 0xffff;
    h = &dh[handle];
    while (n < count && h->w && h->wpos < h->wcap) {
        h->w[h->wpos++] = mom_rd8(NEAR_ADDR((u16)(src_near + n)));
        n++;
    }
    return n;
}

u16 dos_open_mode;   /* 0=read, 1=create, 2=read/write (host recorder) */

/* INT 21h AH=47h current directory (host shim writes "MOM"). */
u16 dos_cwd_drive, dos_cwd_buf;
u16 dos_get_cwd_shim(u16 drive, u16 buf_off) {
    const char *d = "MOM";
    u16 i;
    dos_cwd_drive = drive; dos_cwd_buf = buf_off;
    for (i = 0; d[i]; ++i) mom_wr8(NEAR_ADDR((u16)(buf_off + i)), (u8)d[i]);
    mom_wr8(NEAR_ADDR((u16)(buf_off + i)), 0);
    return 0;
}

/* INT 67h AH=43h (handle pages) / AX=5301h (set handle name). */
u16 ems_handle_pages = 0x100;
u16 ems_named_handle, ems_named_name;
u16 ems_handle_pages_shim(u16 handle) { (void)handle; return ems_handle_pages; }
u16 ems_name_handle_shim(u16 handle, u16 name_off) {
    ems_named_handle = handle; ems_named_name = name_off; return 0;
}
u8 ems_handle_name[8];
u16 ems_get_name_shim(u16 handle, u16 buf_off) {
    u16 i;
    (void)handle;
    if (ems_error_ah) return ems_error_ah;
    for (i = 0; i < 8; ++i)
        mom_wr8(NEAR_ADDR((u16)(buf_off + i)), ems_handle_name[i]);
    return 0;
}

/* INT 67h AH=4Ch (pages allocated to a handle). */
u16 ems_handle_pages_4c = 0x100;
u16 ems_handle_pages_4c_shim(u16 handle) { (void)handle; return ems_handle_pages_4c; }

/* INT 67h AH=42h/4Bh page counts (host model). */
u16 ems_total_pages = 2048, ems_free_pages = 2048, ems_error_ah;
u16 ems_total_pages_shim(u16 *pages) {
    if (ems_error_ah) return ems_error_ah;
    *pages = ems_total_pages;
    return 0;
}
u16 ems_free_pages_shim(u16 *pages) {
    if (ems_error_ah) return ems_error_ah;
    *pages = ems_free_pages;
    return 0;
}

/* INT 10h font call (host recorder). */
u16 bios_font_args[4];
void bios_font_shim(u16 ax, u16 bx, u16 cx, u16 dx) {
    bios_font_args[0] = ax; bios_font_args[1] = bx;
    bios_font_args[2] = cx; bios_font_args[3] = dx;
}

/* INT 10h video BIOS (host model).  The call's registers are recorded in
 * bios_int10_regs[AX,BX,CX,DX]; the values the BIOS leaves in the registers
 * are the test-provided bios_int10_ret[AX,BX,CX,DX]. */
u16 bios_int10_regs[4];
u16 bios_int10_ret[4];
void bios_int10_shim(u16 ax, u16 bx, u16 cx, u16 dx)
{
    bios_int10_regs[0] = ax; bios_int10_regs[1] = bx;
    bios_int10_regs[2] = cx; bios_int10_regs[3] = dx;
}

/* INT 66h BIOS extension call (host recorder). */
u16 bios_int66_ax, bios_int66_bx, bios_int66_dx;
void bios_int66_shim(u16 ax, u16 bx, u16 dx) {
    bios_int66_ax = ax; bios_int66_bx = bx; bios_int66_dx = dx;
}
u16 bios_int66_call_shim(u16 ax, u16 bx, u16 dx) {
    bios_int66_shim(ax, bx, dx);
    return bios_int66_ret;
}
u16 bios_int66_si;                 /* DS:SI parameter-block offset */
u16 bios_int66_ret;                /* host-supplied AX result of the call */

/* INT 21h AH=43h file attributes (host model: one attribute word) */
u16 dos_attr_path;      /* last path offset passed */
u16 dos_file_attr;      /* modelled attribute word */
u16 dos_attr_error;     /* nonzero = error code returned instead */
u16 dos_get_file_attr_shim(u16 path_off, u16 *attr) {
    dos_attr_path = path_off;
    if (dos_attr_error) return dos_attr_error;
    *attr = dos_file_attr;
    return 0;
}
u16 dos_set_file_attr_shim(u16 path_off, u16 attr) {
    dos_attr_path = path_off;
    if (dos_attr_error) return dos_attr_error;
    dos_file_attr = attr;
    return 0;
}

/* INT 21h AH=2Fh/4Eh/4Fh file search (host shims). */
u16 dos_find_result;          /* 0 = found, else DOS error */
u16 dos_find_pattern;
u16 dos_dta_seg = (u16)(MAGIC_DS_BASE >> 4), dos_dta_off = 0xad00;
void dos_get_dta_shim(u16 *seg, u16 *off) { *seg = dos_dta_seg; *off = dos_dta_off; }
void dos_set_dta_shim(u16 seg, u16 off) { dos_dta_seg = seg; dos_dta_off = off; }
u16 dos_findfirst_shim(u16 pattern) { dos_find_pattern = pattern; return dos_find_result; }
u16 dos_findnext_shim(void) { return dos_find_result; }
static void dos_read_name(u16 name_off, char *out, size_t cap) {
    size_t i = 0;
    while (i + 1 < cap) {
        u8 c = mom_rd8(DS_BASE + name_off + (u16)i);
        out[i++] = (char)c;
        if (c == 0) return;
    }
    out[cap - 1] = 0;
}

static FILE *dos_fopen_case(const char *name, const char *mode) {
    FILE *f = fopen(name, mode);
    char alt[128];
    size_t i;
    if (f) return f;
    for (i = 0; name[i] && i + 1 < sizeof(alt); i++) {
        unsigned char c = (unsigned char)name[i];
        if (c >= 'a' && c <= 'z') alt[i] = (char)(c - 'a' + 'A');
        else if (c >= 'A' && c <= 'Z') alt[i] = (char)(c - 'A' + 'a');
        else alt[i] = (char)c;
    }
    alt[i] = 0;
    return fopen(alt, mode);
}

u16 dos_open_shim(u16 name_off)  {
    char name[128];
    FILE *f;
    long sz;
    u8 *buf;
    int slot = -1;
    int i;
    dos_open_mode = 0;
    dos_read_name(name_off, name, sizeof(name));
    f = dos_fopen_case(name, "rb");
    if (!f) {
        /* Compat fallback for tests / missing files: keep old fake handle. */
        return 5;
    }
    for (i = 3; i < 16; i++) {
        if (!dh[i].r && !dh[i].w) { slot = i; break; }
    }
    if (slot < 0) { fclose(f); return 0; }
    fseek(f, 0, SEEK_END);
    sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (sz < 0) { fclose(f); return 0; }
    buf = (u8 *)malloc((size_t)sz ? (size_t)sz : 1);
    if (!buf) { fclose(f); return 0; }
    if (sz > 0 && fread(buf, 1, (size_t)sz, f) != (size_t)sz) {
        free(buf); fclose(f); return 0;
    }
    fclose(f);
    dh[slot].r = buf;
    dh[slot].rlen = (u32)sz;
    dh[slot].rpos = 0;
    dh[slot].w = 0; dh[slot].wcap = 0; dh[slot].wpos = 0;
    dh[slot].owned = 1;
    return (u16)slot;
}
u16 dos_create_shim(u16 name_off) { (void)name_off; dos_open_mode = 1; return 5; }
u16 dos_open_rw_shim(u16 name_off) { (void)name_off; dos_open_mode = 2; return 5; }

/* INT 21h/AH=29h parse-filename-into-FCB: the host records the calls. */
u16 dos_parse_fcb_psp, dos_parse_fcb_calls;
u16 dos_parse_fcb_fcb[2], dos_parse_fcb_str[2];
u16 dos_parse_fcb_shim(u16 psp_seg, u16 fcb_off, u16 string_off) {
    if (dos_parse_fcb_calls < 2) {
        dos_parse_fcb_fcb[dos_parse_fcb_calls] = fcb_off;
        dos_parse_fcb_str[dos_parse_fcb_calls] = string_off;
    }
    dos_parse_fcb_calls++;
    dos_parse_fcb_psp = psp_seg;
    return 0;                       /* AL: 0 = no wildcards */
}

/* INT 21h/AH=4Ah with BX=FFFFh: largest block, returned in BX. */
u16 dos_max_paras = 0x1000;
u16 dos_resize_max_shim(u16 seg) { (void)seg; return dos_max_paras; }

/* INT 21h/AH=3Fh when DS has been switched to CS: `off` is a flat offset. */
u16 dos_read_cs_shim(u16 handle, u16 off, u16 count) {
    DosHandle *h;
    u16 n = 0;
    if (handle >= 16) return 0xffff;
    h = &dh[handle];
    while (n < count && h->r && h->rpos < h->rlen) {
        mom_wr8((unsigned)off + n, h->r[h->rpos++]);
        n++;
    }
    return n;
}

/* INT 21h/AH=42h at origin 2 with a zero offset: DX:AX = file size. */
u32 dos_seek_end_shim(u16 handle) {
    if (handle >= 16) return 0;
    return dh[handle].rlen;
}

/* the final far jump into the copied loader stub (not executable on host) */
u16 exec_entered[2];
void exec_enter_child(u16 seg, u16 off) {
    exec_entered[0] = seg;
    exec_entered[1] = off;
}

/* far call into a driver entry point (host recorder) */
u16 driver_call_entered[2];
u16 driver_call_ax, driver_call_bx, driver_call_dx;
u16 driver_call_result_ax, driver_call_result_bx, driver_call_result_dx;
u16 driver_call_log[DRIVER_CALL_LOG_MAX][5];
unsigned driver_call_count;
void driver_entry_call(u16 seg, u16 off) {
    driver_call_entered[0] = seg;
    driver_call_entered[1] = off;
    if (driver_call_count < DRIVER_CALL_LOG_MAX) {
        driver_call_log[driver_call_count][0] = driver_call_ax;
        driver_call_log[driver_call_count][1] = driver_call_bx;
        driver_call_log[driver_call_count][2] = driver_call_dx;
        driver_call_log[driver_call_count][3] = seg;
        driver_call_log[driver_call_count][4] = off;
    }
    driver_call_count++;
}

/* handler invocation from the 0x264 record-table walker (host recorder) */
u16 table_call_log[TBL_CALL_MAX][3];
unsigned table_call_count;
void table_handler_call(u16 es, u16 off, u16 is_near) {
    if (table_call_count < TBL_CALL_MAX) {
        table_call_log[table_call_count][0] = es;
        table_call_log[table_call_count][1] = off;
        table_call_log[table_call_count][2] = is_near;
    }
    table_call_count++;
}
u16 dos_close_shim(u16 handle)   {
    if (handle < 16) {
        DosHandle *h = &dh[handle];
        if (h->owned && h->r) free(h->r);
        h->r = 0; h->w = 0;
        h->rlen = h->rpos = h->wcap = h->wpos = 0;
        h->owned = 0;
    }
    return 0;
}
u16 dos_read_shim(u16 handle, u16 seg, u16 count) {
    /* The destination is a real far segment (file buffer in EMS space). */
    u16 n = 0;
    if (handle < 16) {
        DosHandle *h = &dh[handle];
        unsigned dst = (unsigned)seg << 4;
        while (n < count && h->r && h->rpos < h->rlen) {
            mom_wr8(dst + n, h->r[h->rpos++]);
            n++;
        }

    }
    return 1;
}
u16 dos_seek_shim(u16 handle, u16 origin, u32 offset) {
    if (handle < 16) {
        DosHandle *h = &dh[handle];
        if (origin == 0) h->rpos = offset;
        else if (origin == 1) h->rpos = (u32)((s32)h->rpos + (s32)offset);
        else if (origin == 2) h->rpos = (u32)((s32)h->rlen + (s32)offset);
    }
    return 1;
}

/* INT 21h/AH=3Fh into seg:off (the offset matters, unlike dos_read_shim). */
u16 dos_read_far_shim(u16 handle, u16 seg, u16 off, u16 count) {
    u16 n = 0;
    if (handle < 16) {
        DosHandle *h = &dh[handle];
        unsigned dst = ((unsigned)seg << 4) + off;
        while (n < count && h->r && h->rpos < h->rlen) {
            mom_wr8(dst + n, h->r[h->rpos++]);
            n++;
        }
    }
    return n;
}
u16 dos_write_far_shim(u16 handle, u16 seg, u16 off, u16 count) {
    u16 n = 0;
    if (handle < 16) {
        DosHandle *h = &dh[handle];
        unsigned src = ((unsigned)seg << 4) + off;
        while (n < count && h->w && h->wpos < h->wcap) {
            h->w[h->wpos++] = mom_rd8(src + n);
            n++;
        }
    }
    return n;
}
u32 bios_mem_size_shim(void) { return 0x9f00u; }
u16 dos_seek2_shim(u16 handle, u16 origin, u32 offset, u16 *out_ax) {
    /* Update host-backed position and return new low word in out_ax. */
    if (handle < 16) {
        DosHandle *h = &dh[handle];
        if (origin == 0) h->rpos = (u16)offset;
        else if (origin == 1) h->rpos = (u16)(h->rpos + offset);
        else if (origin == 2) h->rpos = (u16)(h->rlen + offset);
        *out_ax = h->rpos;
        return 1;
    }
    *out_ax = 0;
    return 1;
}
u16 mouse_button_shim(void) {
#ifdef MOM_USE_SDL2
    mom_sdl_pump();
    return mom_sdl_mouse_buttons();
#endif
    return 0;
}
/* INT 33h register recorder (mouse callback helpers). */
u16 int33_log[INT33_LOG_MAX][5];
unsigned int33_calls;
void int33_call_shim(u16 ax, u16 bx, u16 cx, u16 dx, u16 es) {
    if (int33_calls < INT33_LOG_MAX) {
        int33_log[int33_calls][0] = ax;
        int33_log[int33_calls][1] = bx;
        int33_log[int33_calls][2] = cx;
        int33_log[int33_calls][3] = dx;
        int33_log[int33_calls][4] = es;
    }
    int33_calls++;
}
/* INT 67h register model: the hook emulates the EMM (or the VDSK private
 * calls); without one every call succeeds and leaves BX/DX unchanged. */
int67_hook_fn int67_hook;
u16 int67_log[INT67_LOG_MAX][6];
unsigned int67_calls;
u16 int67_out_ax, int67_out_bx, int67_out_dx;
u16 int67_call_shim(u16 ah, u16 bx, u16 dx) {
    u16 out_bx = bx, out_dx = dx, ax = 0;
    if (int67_hook) ax = int67_hook(ah, bx, dx, &out_bx, &out_dx);
    if (int67_calls < INT67_LOG_MAX) {
        int67_log[int67_calls][0] = ah;
        int67_log[int67_calls][1] = bx;
        int67_log[int67_calls][2] = dx;
        int67_log[int67_calls][3] = ax;
        int67_log[int67_calls][4] = out_bx;
        int67_log[int67_calls][5] = out_dx;
    }
    int67_calls++;
    int67_out_ax = ax;
    int67_out_bx = out_bx;
    int67_out_dx = out_dx;
    return ax;
}
void ems_map_shim(u16 handle, u16 page) { (void)handle; (void)page; }
void ems_map_multi_shim(u16 handle, u16 array_off) {
    (void)handle; (void)array_off;
}

/* INT 67h AH=44h: map logical page into physical page (host records it). */
u16 ems_mapped[4];
u16 ems_mapped_handle;
unsigned ems_map_calls;
u16 ems_map_page_shim(u16 physical, u16 logical, u16 handle) {
    if (physical < 4) ems_mapped[physical] = logical;
    ems_mapped_handle = handle;
    ems_map_calls++;
    return 0;
}

/* EMS page free (INT 67h AH=45h).  The host shim records the handles so the
 * release-all loop (0x763c) can be validated. */
static u16 ems_freed[16];
static unsigned ems_freed_n;
u16 ems_free_shim(u16 handle) {
    if (ems_freed_n < 16) ems_freed[ems_freed_n++] = handle;
    return 0;
}
u16 ems_freed_get(unsigned i) { return i < ems_freed_n ? ems_freed[i] : 0; }
void ems_freed_reset(void) { ems_freed_n = 0; }

/* INT 67h AH=46h / AH=41h (host model): EMM version and page frame. */
u16 ems_version = 0x40;
u16 ems_page_frame_seg = 0xe000;
u16 ems_status_error;
u16 ems_get_version_shim(u16 *version) {
    if (ems_status_error) return ems_status_error;
    *version = ems_version;
    return 0;
}
u16 ems_get_page_frame_shim(u16 *seg) {
    if (ems_status_error) return ems_status_error;
    *seg = ems_page_frame_seg;
    return 0;
}

/* 0x2136d - walk the arena list at SS:BP (seg modelled explicitly), bounded
 * by CX.  Nodes are {size, field+2, segment+4}: an odd size skips the node, a
 * segment >= DS:0xb4 is skipped.  Pass 1 marks the first node whose +2 field
 * is zero and whose target block's word 0 equals DS:0xa0, storing the node
 * offset into that block's +2 word.  When anything was marked, pass 2
 * continues from where pass 1 stopped and relinks blocks whose word 0 still
 * matches and whose +2 word is zero (exchange with the node's +2 field).
 * Returns the id (AX is never changed by the original). */
u16 FUNC_2136D(u16 seg, u16 bp, u16 cx)
{
    u8 found = 0;
    u16 bx = bp, ax = NRD16(0xa0), dx = NRD16(0xb4);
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

/* 0x21066 - resident arena interrupt callback (iret-tail handler).
 *   An odd BP is rejected through 0x31eb.  Otherwise the word at the
 *   saved return address is parked, the return address is stepped back,
 *   the arena driver 0x21116 runs, the saved ES:[0x1a] bit 3 is cleared
 *   and passed (sign-extended) in AX to the previously installed handler
 *   at DS:0x16 with BX = the parked word.  DS for that call is CS:[7]
 *   (the resident data segment, modelled as the game DS here). */
void FUNC_21066(u16 bp, u16 ret_cs, u16 ret_ip)
{
    unsigned base = (unsigned)ret_cs << 4;
    if (bp & 1) {
        FUNC_031EB();
        return;
    }
    {
        u16 parked = mom_rd16(base + ret_ip);
        u8 al;
        FUNC_21116(ret_cs, bp);
        al = (u8)(mom_rd8(base + 0x1a) & 8);
        mom_wr8(base + 0x1a, (u8)(mom_rd8(base + 0x1a) & 0xf7));
        driver_call_ax = (u16)(s16)(s8)al;
        driver_call_bx = parked;
        driver_entry_call(NRD16(0x18), NRD16(0x16));
    }
}

/* Select the executable whose load image is in mom_image: sets the image
 * size, the data-segment base used by all near accessors and the default DTA
 * segment.  The harness reloads mom_image itself before calling this. */
void mom_select_context(unsigned image_size, unsigned ds_base)
{
    mom_image_size = image_size;
    mom_ds_base = ds_base;
    dos_dta_seg = (u16)(ds_base >> 4);
}
