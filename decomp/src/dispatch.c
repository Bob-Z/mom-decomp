/* 0x1E70C-0x1F068 - the resident far-pointer dispatch table.
 *
 * Recovered from the far-call entry stubs in the 0x1E7xx-0x1F0xx range.
 *
 * FUNC_1E70C(index=BX, key=AX) is a 16-entry lookup:
 *
 *   if (index >= 16) return 0:0;
 *   ES:BX = cs:[0x126 + index*4]        ; 16 far pointers in the code segment
 *   if (ES:BX == 0:0) return 0:0;
 *   while ([ES:BX] != key):
 *       if ([ES:BX] == 0xffff) return 0:0   ; end-of-list marker
 *       BX += 4;
 *   return ES:[BX+2]                    ; far pointer, DX=ES, AX=offset
 *
 * Each sub-table is an array of { u16 key, u16 offset } pairs terminated by a
 * key of 0xffff.  The returned value is a far pointer (segment in DX, offset
 * in AX); we pack it as (segment << 16) | offset.
 *
 * FUNC_1E744 reads `index` from the first stack argument and is entered by the
 * tail-jumping stubs with `key` already in AX, i.e. FUNC_1E744(index, key) is
 * just FUNC_1E70C(index, key).  The 17 clean thunks below all have the shape
 * `mov ax, CONST; jmp 0x1e744`, so they resolve a single fixed key.
 *
 * (FUNC_1EF7B is the `key=0x68` registration counterpart and is a separate,
 * larger routine; it is not part of these simple thunks.)
 */
#include "mom.h"

/* Words of the code-segment data area (CS:0x0000-0x43FF) addressed by
 * CS-relative operands in the reconstructed modules.  Indexed by the raw CS
 * offset divided by two so that the offsets in the disassembly can be used
 * directly. */
u16 dispatch_cs[0x2200];

#define CSW(off) dispatch_cs[(off) / 2]

/* test hook: arguments of the last FUNC_1EA6A call (see the 0x208AE test) */
u16 stub_1ea6a_args[2];

/* byte access into the code-segment data area (little-endian like x86) */
u8 cs_rd8(u16 off)
{
    u16 w = CSW(off & 0xfffe);
    return (off & 1) ? (u8)(w >> 8) : (u8)w;
}

u16 cs_rd16(u16 off)
{
    return CSW(off);
}

void cs_wr8(u16 off, u8 v)
{
    u16 i = (u16)((off & 0xfffe) / 2);
    if (off & 1) dispatch_cs[i] = (u16)((dispatch_cs[i] & 0x00ff) | ((u16)v << 8));
    else         dispatch_cs[i] = (u16)((dispatch_cs[i] & 0xff00) | v);
}

void cs_wr16(u16 off, u16 v)
{
    CSW(off) = v;
}

static u32 dispatch_lookup(u16 index, u16 key)
{
    u16 base, off, seg;
    unsigned p;
    unsigned guard;

    if (index >= 16) return 0;
    base = (u16)(0x126 + index * 4);
    off = CSW(base);
    seg = CSW((u16)(base + 2));
    if (off == 0 && seg == 0) return 0;

    p = ((unsigned)seg << 4) + off;
    for (guard = 0; guard < 0x1000; ++guard, p += 4) {
        u16 k = mom_rd16(p);
        if (k == key) return ((u32)seg << 16) | mom_rd16(p + 2);
        if (k == 0xffff) return 0;
    }
    return 0;
}

u32 FUNC_1E70C(u16 index, u16 key)
{
    return dispatch_lookup(index, key);
}

u32 FUNC_1E744(u16 index, u16 key)
{
    return dispatch_lookup(index, key);
}

/* Fixed-key far-call stubs: mov ax,CONST ; jmp 0x1e744. */
u32 FUNC_1EEC3(u16 index) { return FUNC_1E744(index, 0x65); }
u32 FUNC_1EFC6(u16 index) { return FUNC_1E744(index, 0x7b); }
u32 FUNC_1EFCC(u16 index) { return FUNC_1E744(index, 0x85); }
u32 FUNC_1EFD8(u16 index) { return FUNC_1E744(index, 0x7d); }
u32 FUNC_1EFDE(u16 index) { return FUNC_1E744(index, 0x7e); }
u32 FUNC_1F008(u16 index) { return FUNC_1E744(index, 0x96); }
u32 FUNC_1F00E(u16 index) { return FUNC_1E744(index, 0x97); }
u32 FUNC_1F014(u16 index) { return FUNC_1E744(index, 0x98); }
u32 FUNC_1F01A(u16 index) { return FUNC_1E744(index, 0x99); }
u32 FUNC_1F020(u16 index) { return FUNC_1E744(index, 0x9a); }
u32 FUNC_1F026(u16 index) { return FUNC_1E744(index, 0x9b); }
u32 FUNC_1F02C(u16 index) { return FUNC_1E744(index, 0x9c); }
u32 FUNC_1F044(u16 index) { return FUNC_1E744(index, 0xaa); }
u32 FUNC_1F04A(u16 index) { return FUNC_1E744(index, 0xab); }
u32 FUNC_1F056(u16 index) { return FUNC_1E744(index, 0xae); }
u32 FUNC_1F05C(u16 index) { return FUNC_1E744(index, 0xaf); }
u32 FUNC_1F068(u16 index) { return FUNC_1E744(index, 0xb1); }

/* ------------------------------------------------------------------------
 * 0x1E82D-0x1EBE3 - timer/vector registration state machine.
 *
 * The 16 dispatch slots above are backed by an array of per-slot records in
 * the code segment:
 *   CS:[0x6c + 2*i]   slot state (0 = free, 1/2 = in use)
 *   CS:[0x126 + 4*i]  dispatch far pointer (also used by FUNC_1E70C)
 *   CS:[0x166 + 2*i]  previous slot index (0xffff = none)
 *   CS:[0x186 + 2*i]  registration flag
 *   CS:[0x2]          number of active slots
 *
 * On the first registration the original INT 8 vector (IVT 0:0x20/0x22) is
 * saved to CS:[0x11a]/[0x11c] and replaced by CS:0x40c; on the last release
 * it is restored and the timer is reprogrammed.  We model the IVT vector and
 * the timer-port writes as host globals so the state machine can be tested.
 */
#define DISPATCH_CS_SEG 0u          /* model value for CS in far pointers */

u16 dispatch_ivt8_off, dispatch_ivt8_seg;   /* IVT INT 8 vector (0:0x20/0x22) */
u8  dispatch_timer_control;                 /* value written to port 0x43 */
u16 dispatch_timer_reload;                  /* reload written to port 0x40 */

/* 0x1e82d - clear all slot records and pending vector state. */
void FUNC_1E82D(void)
{
    unsigned i;
    CSW(0x116) = 0xffff;
    CSW(0x118) = 0xffff;
    for (i = 0; i < 0x11; ++i) CSW(0x6c + 2 * i) = 0;
    for (i = 0; i < 0x22; ++i) CSW(0x8e + 2 * i) = 0;
    for (i = 0; i < 0x22; ++i) CSW(0xd2 + 2 * i) = 0;
}

/* 0x1e870 - save the old INT 8 vector and install CS:0x40c in its place. */
void FUNC_1E870(void)
{
    CSW(0x11a) = dispatch_ivt8_off;
    CSW(0x11c) = dispatch_ivt8_seg;
    CSW(0x46)  = 0x519;
    CSW(0x48)  = DISPATCH_CS_SEG;
    dispatch_ivt8_off = 0x40c;
    dispatch_ivt8_seg = DISPATCH_CS_SEG;
}

/* 0x1e8ec - program timer channel 2 (mode 3) with a 16-bit reload. */
void FUNC_1E8EC(u16 reload)
{
    dispatch_timer_control = 0x36;          /* out 0x43, al */
    CSW(0x124) = reload;
    dispatch_timer_reload = reload;         /* low byte then high byte to 0x40 */
}

/* 0x1e8bc - restore the saved INT 8 vector and mark it dirty. */
void FUNC_1E8BC(void)
{
    CSW(0x11e) = 0xffff;
    dispatch_ivt8_off = CSW(0x11a);
    dispatch_ivt8_seg = CSW(0x11c);
}

/* 0x1ebc3 - shared tail: reprogram the timer then restore the vector. */
void FUNC_1EBC3(u16 reload)
{
    FUNC_1E8EC(reload);
    FUNC_1E8BC();
}

/* 0x1eb9a - release one slot.  When the last slot goes inactive the timer
 * is reprogrammed with the current reload and the original vector restored. */
void FUNC_1EB9A(u16 slot)
{
    if (slot == 0xffff) return;
    if (CSW(0x6c + 2 * slot) == 0) return;
    CSW(0x6c + 2 * slot) = 0;
    CSW(0x2)--;
    if (CSW(0x2) != 0) return;
    FUNC_1EBC3(CSW(0x124));
}

/* 0x1ebe3 - release every slot, 15 down to 0. */
void FUNC_1EBE3(void)
{
    s16 i;
    for (i = 15; i >= 0; --i) FUNC_1EB9A((u16)i);
}

/* 0x1e915 - convert a delay count into a timer reload and program it.
 * reload = delay * 10000 / 0x20bc (=8380), clamped to 0 for delay >= 0xd68d. */
void FUNC_1E915(u16 delay)
{
    u16 reload = 0;
    if (delay < 0xd68d)
        reload = (u16)(((u32)delay * 10000u) / 0x20bcu);
    FUNC_1E8EC(reload);
}

/* 0x1ec01 - move a slot from state 1 to state 2 (pending -> active). */
void FUNC_1EC01(u16 slot)
{
    if (CSW(0x6c + 2 * slot) == 1) CSW(0x6c + 2 * slot) = 2;
}

/* 0x1ea1f - reset every dispatch table: counts and the 0xe22 flag cleared,
 * 0x126 far pointers zeroed (0x20 words), 0x166 previous-slot words set to
 * 0xffff and 0x186 registration flags cleared (0x10 words each). */
void FUNC_1EA1F(void)
{
    unsigned i;
    CSW(2) = 0;
    CSW(4) = 0;
    CSW(0xe22) = 0;
    for (i = 0; i < 0x20; ++i) CSW(0x126 + 2 * i) = 0;
    for (i = 0; i < 0x10; ++i) CSW(0x166 + 2 * i) = 0xffff;
    for (i = 0; i < 0x10; ++i) CSW(0x186 + 2 * i) = 0;
}

/* 0x1f203 - install the resident timer when the driver flag is set, a slot
 * is active and it has not been installed yet. */
void FUNC_1F203(void)
{
    if ((cs_rd16(0xe2a) & 8) == 0) return;
    if (cs_rd16(2) == 0) return;
    if (cs_rd16(0xe7a) != 0) return;
    FUNC_1E8EC(FUNC_1ED5F());
    FUNC_1E870();
    cs_wr16(0xe7a, 1);
}

/* ------------------------------------------------------------------------
 * 0x1EACF-0x1ED73 - driver slot registration.
 */

/* 0x1eacf - register a driver entry: find a free slot, mark it, store the
 * caller's DS and the far pointer in the 0x4a / 0x6 tables, reset its timer
 * record and bump the active count.  On the first registration the timer
 * machinery is initialized and the 0x10 pseudo-slot registered with the
 * 0xd68d "no delay" sentinel; slot 0's record is reset.  Returns the slot.
 * (The original's trampoline leaves AX = 0 on the first-registration path.) */
u16 FUNC_1EACF(u16 far_off, u16 far_seg)
{
    u16 bx = 0, ax;
    while (CSW(0x6c + bx) != 0) {
        bx = (u16)(bx + 2);
        if (bx >= 0x20) return 0xffff;
    }
    ax = (u16)(bx >> 1);
    CSW(0x6c + bx) = 1;
    CSW(0x4a + bx) = (u16)(DS_BASE >> 4);      /* cx = caller's DS */
    bx <<= 1;
    CSW(6 + bx) = far_off;
    CSW(8 + bx) = far_seg;
    CSW(0xd2 + bx) = 0xffff;
    CSW(0xd4 + bx) = 0xffff;
    CSW(2)++;
    if (CSW(2) == 1) {
        FUNC_1E82D();
        CSW(0x8c) = 1;                        /* slot 0x10 state */
        FUNC_1E870();
        FUNC_1EC8D(0x10, 0xd68d, 0);
        FUNC_1EC01(0x10);
        CSW(0x6c) = 1;
        CSW(0xd2) = 0xffff;
        CSW(0xd4) = 0xffff;
        ax = 0;
    }
    return ax;
}

/* 0x1ea6a - tear down the driver slots: for every slot with a dispatch
 * entry, release its recorded previous slot and unregister it (the two
 * arguments are passed on to the key-0x68 handler), then release all slots.
 * stub_1ea6a_args keeps the incoming arguments as a test hook. */
void FUNC_1EA6A(u16 a6, u16 a8)
{
    u16 slot;
    stub_1ea6a_args[0] = a6;
    stub_1ea6a_args[1] = a8;
    for (slot = 0; slot < 0x10; ++slot) {
        u16 prev = CSW(0x166 + 2 * slot);
        if ((CSW(0x126 + 4 * slot) | CSW(0x128 + 4 * slot)) == 0) continue;
        if (prev != 0xffff) FUNC_1EB9A(prev);
        (void)FUNC_1EF7B(slot);
    }
    FUNC_1EBE3();
}

/* 0x1ee9d - dispatch key 0x64 for a slot.  The 0x1EE9D -> 0x1EEA1 ->
 * 0x1EEAB chain overwrites three stack words with 0x1e35/0xa0f and then
 * calls 0x1E744; only the constant 0xa0f survives as a dead word and the
 * slot argument (at [bp+6] after the pops) is the index. */
u32 FUNC_1EE9D(u16 slot)
{
    return FUNC_1E744(slot, 0x64);
}

/* 0x1ed73 - register a driver described by the structure at info.
 * A free dispatch slot is required.  A "DIGPAK" header takes the special
 * path (one-time registration of the info block at CS:0xe26/0xe28 and a
 * fixed 0xd7e dispatch entry); otherwise a "Copyright" header is expected,
 * the structure's own length word skips to the entry table, which is
 * stored in the slot and queried for key 0x64 - the word it points at must
 * not exceed CS:0x3ba.  Returns the slot or 0xffff. */
u16 FUNC_1ED73(u16 info_off, u16 info_seg)
{
    u16 slot, si;
    unsigned base = ((unsigned)info_seg << 4) + info_off;

    for (slot = 0; slot < 0x10; ++slot) {
        si = (u16)(slot << 2);
        if ((CSW(0x126 + si) | CSW(0x128 + si)) == 0) break;
    }
    if (slot == 0x10) return 0xffff;

    if (mom_rd16(base + 3) == 0x4944 && mom_rd16(base + 5) == 0x5047 &&
        mom_rd16(base + 7) == 0x4b41) {           /* "DIGPAK" */
        if (CSW(0xe22) != 0) return 0xffff;
        CSW(0xe22) = 1;
        CSW(0xe20) = slot;
        CSW(0xe28) = (u16)(info_seg - 0x10);
        CSW(0xe26) = (u16)(info_off + 0x100);
        CSW(0x126 + si) = 0xd7e;
        CSW(0x128 + si) = 0;
        CSW(0xe24) = 0;
        return slot;
    }

    if (mom_rd16(base + 2) != 0x6f43 || mom_rd16(base + 4) != 0x7970)
        return 0xffff;                            /* "Copyright" */
    {
        u16 di = (u16)(info_off + mom_rd16(base));
        u32 found;
        CSW(0x126 + si) = di;
        CSW(0x128 + si) = info_seg;
        found = FUNC_1EE9D(slot);
        if (found == 0) return 0xffff;
        if (mom_rd16((((found >> 16) << 4)) + (u16)found) > CSW(0x3ba))
            return 0xffff;
        return slot;
    }
}

/* 0x1eec9 - open a driver slot: look up its key-0x64 entry, register the
 * key-0x67 far pointer as a new slot, chain the 1000000/[desc+0x14] reload
 * into 0x1EC8D, dispatch key 0x66 with the five arguments, mark the 0x186
 * registration flag and activate the new slot. */
void FUNC_1EEC9(u16 slot, u16 a8, u16 aa, u16 ac, u16 ae)
{
    u16 registered = 0xffff;
    if (slot >= 0x10) return;
    CSW(0x1b0) = 0xffff;
    {
        u32 desc = FUNC_1EE9D(slot);
        u16 dseg = (u16)(desc >> 16), doff = (u16)desc;
        u16 si = mom_rd16(((unsigned)dseg << 4) + doff + 0x14);
        if (si != 0xffff) {
            u32 drv = FUNC_1E70C(slot, 0x67);
            if (drv != 0) {
                u16 nslot = FUNC_1EACF((u16)drv, (u16)(drv >> 16));
                u32 q = FUNC_1E93F(0x4240, 0xf, si, 0);
                CSW(0x166 + 2 * slot) = nslot;
                CSW(0x1b0) = nslot;
                registered = nslot;
                FUNC_1EC8D(nslot, (u16)q, (u16)(q >> 16));
            }
        }
    }
    (void)FUNC_1E744(slot, 0x66);   /* a8/aa/ac/ae go to the handler */
    CSW(0x186 + 2 * slot) = 1;
    if (registered != 0xffff) FUNC_1EC01(registered);
}

/* 0x1ec47 - move a slot from state 2 back to state 1 (active -> pending). */
void FUNC_1EC47(u16 slot)
{
    if (CSW(0x6c + 2 * slot) == 2) CSW(0x6c + 2 * slot) = 1;
}

/* 0x1ec8d - register the 32-bit reload {lo, hi} for a slot and refresh the
 * minimum.  The old slot state is saved, the slot is marked pending (1) while
 * the 0xd2 record is written and the 0x8e record cleared, FUNC_1E98A rescans,
 * and the old state is then restored. */
void FUNC_1EC8D(u16 slot, u16 reload_lo, u16 reload_hi)
{
    u16 old = CSW(0x6c + 2 * slot);
    CSW(0x6c + 2 * slot) = 1;
    CSW(0xd2 + 4 * slot)     = reload_lo;
    CSW(0xd2 + 4 * slot + 2) = reload_hi;
    CSW(0x8e + 4 * slot)     = 0;
    CSW(0x8e + 4 * slot + 2) = 0;
    FUNC_1E98A();
    CSW(0x6c + 2 * slot) = old;
}

/* 0x1ed23 - convert a delay into a reload and register it: a zero delay uses
 * the 0xd68d sentinel, otherwise reload = delay * 10000 / 0x2e9c. */
void FUNC_1ED23(u16 slot, u16 delay)
{
    u16 ax, dx;
    if (delay == 0) {
        ax = 0xd68d;
        dx = 0;
    } else {
        u32 prod = (u32)0x2710 * delay;
        ax = (u16)(prod / 0x2e9c);
        dx = 0;
    }
    FUNC_1EC8D(slot, ax, dx);
}

/* 0x1ee56 - unregister a dispatch slot: clear its far pointer in the 0x126
 * table and, if it is the specially tracked one, clear CS:0xe22. */
void FUNC_1EE56(u16 slot)
{
    if (slot >= 0x10) return;
    CSW(0x126 + 4 * slot)     = 0;
    CSW(0x126 + 4 * slot + 2) = 0;
    if (CSW(0xe22) == 0) return;
    if (slot == CSW(0xe20)) CSW(0xe22) = 0;
}

/* 0x1ef7b - unregister a registered handler.  The 0x186 flag is cleared
 * atomically; when it was set, the slot recorded at 0x166 is released and the
 * key 0x68 dispatch is tail-called with the same index (argument read straight
 * from the far-call stack, hence no frame here). */
u32 FUNC_1EF7B(u16 slot)
{
    u16 prev;
    if (slot >= 0x10) return 0;
    prev = CSW(0x186 + 2 * slot);
    CSW(0x186 + 2 * slot) = 0;
    if (prev == 0) return 0;
    prev = CSW(0x166 + 2 * slot);
    if (prev != 0xffff) FUNC_1EB9A(prev);
    return FUNC_1E744(slot, 0x68);
}

/* 0x1e93f - restoring division of DX:AX by BX:CX, 16-bit quotient in AX.
 * (The x86 `div` fast path is taken when the divisor's high word is zero and
 * either the dividend's high word or the divisor's low word is zero.) */
u32 FUNC_1E93F(u16 lo, u16 hi, u16 div_lo, u16 div_hi)
{
    u32 dividend = ((u32)hi << 16) | lo;
    u32 divisor  = ((u32)div_hi << 16) | div_lo;
    u32 rem = 0, quot = 0;
    unsigned i;

    if (div_hi == 0 && (hi == 0 || div_lo == 0)) {
        if (div_lo == 0) return 0;          /* host guard for the #DE trap */
        return dividend / div_lo;
    }
    for (i = 32; i-- != 0; ) {
        rem = (rem << 1) | ((dividend >> i) & 1u);
        if (rem >= divisor) { rem -= divisor; quot |= 1u << i; }
    }
    return (u16)quot;                        /* DX ends zero in the original */
}

/* 0x1ed5f - return the current timer reload word (CS:0x124).
 * The original saves its registers and restores flags through the
 * `push cs; call iret` idiom, so it is callable from an interrupt. */
u16 FUNC_1ED5F(void)
{
    return CSW(0x124);
}

/* 0x1e98a - scan the slot records for the smallest {0xd4,0xd2} pair.
 * The scan runs si = 0..0x10 inclusive (the original reads one word past
 * the 16-entry state array), comparing the 4-byte {word,word} records at
 * CS:0xd2+4*si as (dx, ax) against the running minimum in CS:0x122/0x120,
 * comparing the second word first.  When the minimum differs from the one
 * at CS:0x118/0x116 it is stored, CS:0x11e is invalidated, the timer is
 * reprogrammed from the new value and the 0x8e array is cleared. */
void FUNC_1E98A(void)
{
    u16 si, ax, dx, i;

    CSW(0x120) = 0xffff;
    CSW(0x122) = 0xffff;
    for (si = 0; si <= 0x10; ++si) {
        if (CSW(0x6c + 2 * si) == 0) continue;
        ax = CSW(0xd2 + 4 * si);
        dx = CSW(0xd4 + 4 * si);
        if (dx < CSW(0x122) || (dx == CSW(0x122) && ax < CSW(0x120))) {
            CSW(0x120) = ax;
            CSW(0x122) = dx;
        }
    }
    ax = CSW(0x120);
    dx = CSW(0x122);
    if (ax != CSW(0x116) || dx != CSW(0x118)) {
        CSW(0x11e) = 0xffff;
        CSW(0x116) = ax;
        CSW(0x118) = dx;
        FUNC_1E915(ax);
        for (i = 0; i < 0x22; ++i) CSW(0x8e + 2 * i) = 0;
    }
}
