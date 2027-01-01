/* Second batch of hand-decompiled helpers.
 *
 * Families:
 *   far-pointer peek/poke (Borland runtime, ~20 caller sites each)
 *   32-bit shifts on DX:AX
 *   mouse position / keyboard state (the 0x14xxx overlay code)
 *   itoa/ultoa wrappers around FUNC_00976
 */
#include "mom.h"

/* ------------------------------------------------------------------ */
/* 0x4705 - peekb(seg,off)                                            */
/*   8b7608 si,[bp+8] ; 8b4606 ax,[bp+6] ; 8ed8 ds,ax ; ac lodsb       */
/* ------------------------------------------------------------------ */
u8 FUNC_04705(u16 seg, u16 off) {
    return mom_rd8(((unsigned)seg << 4) + off);
}

/* ------------------------------------------------------------------ */
/* 0x4719 - peekw(seg,off)                                            */
/*   ad lodsw                                                         */
/* ------------------------------------------------------------------ */
u16 FUNC_04719(u16 seg, u16 off) {
    return mom_rd16(((unsigned)seg << 4) + off);
}

/* ------------------------------------------------------------------ */
/* 0x472b - peekdw(seg,off) -> DX:AX                                  */
/*   ad lodsw -> bx ; ad lodsw -> dx ; ax = bx                        */
/* ------------------------------------------------------------------ */
u32 FUNC_0472B(u16 seg, u16 off) {
    unsigned p = ((unsigned)seg << 4) + off;
    u16 lo = mom_rd16(p);
    u16 hi = mom_rd16(p + 2);
    return ((u32)hi << 16) | lo;
}

/* ------------------------------------------------------------------ */
/* 0x4744 - pokeb(seg,off,val)                                        */
/*   8ec0 es,ax ; 8b7e08 di,[bp+8] ; 8b460a ax,[bp+a] ; aa stosb       */
/* ------------------------------------------------------------------ */
void FUNC_04744(u16 seg, u16 off, u8 val) {
    mom_wr8(((unsigned)seg << 4) + off, val);
}

/* ------------------------------------------------------------------ */
/* 0x4759 - pokew(seg,off,val)                                        */
/*   ab stosw                                                         */
/* ------------------------------------------------------------------ */
void FUNC_04759(u16 seg, u16 off, u16 val) {
    mom_wr16(((unsigned)seg << 4) + off, val);
}

/* ------------------------------------------------------------------ */
/* 0x476e - pokedw(seg,off,val)                                       */
/*   ab stosw ; 8b460c ax,[bp+c] ; ab stosw                           */
/* ------------------------------------------------------------------ */
void FUNC_0476E(u16 seg, u16 off, u32 val) {
    unsigned p = ((unsigned)seg << 4) + off;
    mom_wr16(p, (u16)val);
    mom_wr16(p + 2, (u16)(val >> 16));
}

/* ------------------------------------------------------------------ */
/* 0x05fe - 32x32 multiply, low 32 bits                               */
/*   DX:AX = a, CX:BX = b.  Three partial products, each keeping only  */
/*   the low word (the high words contribute only to bits >= 32).     */
/*   Verified by instruction-level emulation against C for random     */
/*   inputs: result == (u32)((u64)a * b).                             */
/* ------------------------------------------------------------------ */
u32 FUNC_005FE(u32 a, u32 b) {
    return (u32)(a * b);   /* mod 2^32, matching DX:AX return */
}

/* ------------------------------------------------------------------ */
/* 0x0abb - 32x32 multiply, low 32 bits (a second copy of the helper)  */
/*   DX:AX = a, CX:BX = b.  Same partial-product scheme as 0x5fe but   */
/*   accumulating into SI for the high word:                           */
/*     si = (a_hi ? lo(a_hi*b_lo) : 0)                                 */
/*     if b_hi: si += lo(b_hi*a_lo)                                    */
/*     DX:AX = a_lo*b_lo ; dx += si                                    */
/* ------------------------------------------------------------------ */
u32 FUNC_00ABB(u32 a, u32 b) {
    u16 a_lo = (u16)a, a_hi = (u16)(a >> 16);
    u16 b_lo = (u16)b, b_hi = (u16)(b >> 16);
    u16 si = 0;
    if (a_hi != 0) si = (u16)((u32)a_hi * b_lo);        /* mul bx */
    if (b_hi != 0) si = (u16)(si + (u16)((u32)b_hi * a_lo)); /* mul si; add */
    {
        u32 p = (u32)a_lo * b_lo;                       /* final mul bx */
        return ((u32)((u16)(p >> 16) + si) << 16) | (u16)p;
    }
}

/* ------------------------------------------------------------------ */
/* 0x64e - 32-bit divide/modify (Borland ldiv/lmod runtime)            */
/*   stack: +a dividend.lo, +c dividend.hi, +e divisor.lo, +10 hi     */
/*   DI = flags from CX register (set by the thunks):                 */
/*     bit0 = UNSIGNED (clear = signed: negate negative operands),    */
/*     bit1 = return remainder, bit2 = negate result                  */
/*   Fast path when both dividend and divisor fit in 16 bits.         */
/*   Otherwise 32-iteration restoring division on DI:SI:DX:AX.        */
/* ------------------------------------------------------------------ */
u32 FUNC_0064E(u32 dividend, u32 divisor, u16 flags) {
    u16 ax = (u16)dividend;
    u16 dx = (u16)(dividend >> 16);
    u16 bx = (u16)divisor;
    u16 bp = (u16)(divisor >> 16);
    u16 si = 0, di = flags, saved, carry;
    int i;

    /* fast path: DX=0, divisor high = 0 */
    if (bp == 0 && dx == 0 && bx != 0) {
        u32 full = dividend;
        u16 r = (u16)(full % bx);
        u16 q = (u16)(full / bx);
        (void)ax;
        return (di & 2) ? r : q;   /* 6da: xchg dx,ax ; 6db: xor dx,dx */
    }

    /* signed mode (bit0 clear): negate negative operands and remember
     * to negate the result (0x66d: test di,1 / jne skips this block). */
    if ((di & 1) == 0) {
        if (dx & 0x8000) {              /* dividend < 0 */
            ax = (u16)(~ax + 1);
            dx = (u16)(~dx + (ax == 0 ? 1 : 0));
            di = (u16)(di | 0x0c);
        }
        if (bp & 0x8000) {              /* divisor < 0 */
            bx = (u16)(~bx + 1);
            bp = (u16)(~bp + (bx == 0 ? 1 : 0));
            di = (u16)(di ^ 4);
        }
    }

    saved = di;
    di = 0;
    si = 0;
    for (i = 0; i < 32; ++i) {          /* cx = 32 */
        carry = (u16)(ax >> 15);
        ax = (u16)(ax << 1);             /* 699 shl ax,1 */
        {
            u16 c2 = (u16)(dx >> 15);
            dx = (u16)((dx << 1) | carry); carry = c2;      /* rcl dx,1 */
            c2 = (u16)(si >> 15);
            si = (u16)((si << 1) | carry); carry = c2;      /* rcl si,1 */
            di = (u16)((di << 1) | carry);                  /* rcl di,1 */
        }
        if ((u32)di > bp || (di == bp && si >= bx)) {
            /* 6ab/6ad: sub si,bx ; sbb di,bp ; inc ax */
            u32 rem = ((u32)di << 16) | si;
            rem -= ((u32)bp << 16) | bx;
            si = (u16)rem;
            di = (u16)(rem >> 16);
            ax = (u16)(ax + 1);
        }
    }

    {
        u16 f = saved;
        if (f & 2) {                    /* return remainder SI:DI */
            ax = si;
            dx = di;
            f = (u16)(f >> 1);
        }
        if (f & 4) {                    /* negate DX:AX */
            ax = (u16)(~ax + 1);
            dx = (u16)(~dx + (ax == 0 ? 1 : 0));
        }
    }
    return ((u32)dx << 16) | ax;
}

u32 FUNC_00634(u32 dividend, u32 divisor) { return FUNC_0064E(dividend, divisor, 0); }
u32 FUNC_00643(u32 dividend, u32 divisor) { return FUNC_0064E(dividend, divisor, 2); }

/* ------------------------------------------------------------------ */
/* 0x06e2 - long shift left, value in DX:AX, count in CL              */
/*   cl<16: ax<<cl ; dx<<cl ; bx(old ax)>>(16-cl) ; dx |= bx           */
/*   cl>=16: xchg dx,ax ; ax=0 ; dx <<= cl-16                         */
/* ------------------------------------------------------------------ */
u32 FUNC_006E2(u32 v, u8 cl) {
    u16 lo = (u16)v, hi = (u16)(v >> 16);
    if (cl < 16) {
        u16 newhi = (u16)((hi << cl) | (lo >> (16 - cl)));
        return ((u32)newhi << 16) | (u16)(lo << cl);
    }
    /* after xchg dx,ax / xor ax,ax / shl dx,(cl-16) */
    return ((u32)(lo << (cl - 16)) << 16);
}

/* ------------------------------------------------------------------ */
/* 0x06df - near-call adapter for the far shift helper at 0x6e2       */
/*   5b pop bx ; 0e push cs ; 53 push bx                               */
/*   Turns the near return address into a far one, then falls through */
/*   into 0x6e2, whose epilogue is `retf`.                             */
/* ------------------------------------------------------------------ */
u32 FUNC_006DF(u32 v, u8 cl) {
    return FUNC_006E2(v, cl);
}

/* ------------------------------------------------------------------ */
/* 0x0703 - long shift right (logical)                                */
/*   cl<16: bx=old dx ; ax>>cl ; dx>>cl ; bx<<(16-cl) ; ax|=bx         */
/*   cl>=16: xchg dx,ax ; dx=0 ; ax>>=cl-16                           */
/* ------------------------------------------------------------------ */
u32 FUNC_00703(u32 v, u8 cl) {
    u16 lo = (u16)v, hi = (u16)(v >> 16);
    if (cl < 16) {
        u16 newlo = (u16)((lo >> cl) | (hi << (16 - cl)));
        return ((u32)(hi >> cl) << 16) | newlo;
    }
    return (u16)(hi >> (cl - 16));
}

/* ------------------------------------------------------------------ */
/* mouse / keyboard state (all use DS = 0x21d1, i.e. DS_BASE)          */
/* ------------------------------------------------------------------ */
u16 FUNC_1452C(void) { return NRD16(0x4394); }   /* a19443 */
u16 FUNC_14537(void) { return NRD16(0x4396); }   /* a19643 */

/* 0x1456d: int 33h/AX=4, CX=x*2, DX=y (mouse driver set position).
 * The host mouse model keeps the logical position in DS:4394/4396. */
void FUNC_1456D(u16 x, u16 y) {
    NWR16(0x4394, x);
    NWR16(0x4396, y);
}

/* 0x14542: set logical position, then update hardware when enabled */
void FUNC_14542(u16 x, u16 y) {
    NWR16(0x4394, x);
    NWR16(0x4396, y);
    if (NRD16(0x4390) != 0)
        FUNC_1456D(x, y);
}

/* 0x1426e / 0x14286: save/restore the keyboard shift-flag shadow */
void FUNC_1426E(void) {
    NWR16(0x43ae, NRD16(0x438e));
    NWR16(0x438e, 0);
}
void FUNC_14286(void) {
    NWR16(0x438e, NRD16(0x43ae));
}

/* 0x142ad: int 16h/AH=11h (check for keystroke) -> 1 if available */
u16 FUNC_142AD(void) {
    FUNC_1426E();
    {
        u16 result = 0;  /* ZF set => no key */
        FUNC_14286();
        return result;
    }
}

/* ------------------------------------------------------------------ */
/* 0x2612 - itoa(value, dst, radix)                                   */
/*   base 10: sign-extend value into DX:AX, else DX=0                 */
/*   then FUNC_00976(0x61, sign_flag, radix, dst, lo, hi)             */
/* ------------------------------------------------------------------ */
u16 FUNC_02612(s16 value, u16 dst, u16 radix) {
    u16 lo = (u16)value;
    u16 hi = (radix == 10) ? ((value < 0) ? 0xffff : 0) : 0;
    return FUNC_00976(0x61, 1, radix, dst, lo, hi);
}

/* ------------------------------------------------------------------ */
/* 0x263a - ultoa(lo,hi,dst,radix): unsigned, flags = 0               */
/* ------------------------------------------------------------------ */
u16 FUNC_0263A(u16 lo, u16 hi, u16 dst, u16 radix) {
    return FUNC_00976(0x61, 0, radix, dst, lo, hi);
}

/* ------------------------------------------------------------------ */
/* 0x2654 - ltoa(lo,hi,dst,radix): signed only for decimal            */
/* ------------------------------------------------------------------ */
u16 FUNC_02654(u16 lo, u16 hi, u16 dst, u16 radix) {
    return FUNC_00976(0x61, (u16)(radix == 10 ? 1 : 0), radix, dst, lo, hi);
}

/* 0x8b69 - 16-bit PRNG/LFSR-style scramble step (8 iterations). */
u16 prng_step(u16 state) {
    u16 ax = state;
    u16 dx;
    u16 bx;
    int i;

    if (ax == 0) ax = 0x35c8;
    for (i = 0; i < 8; ++i) {
        u16 carry;
        dx = ax;
        bx = ax;
        bx >>= 1; ax ^= bx;
        bx >>= 1; ax ^= bx;
        bx >>= 1; bx >>= 1; ax ^= bx;
        bx >>= 1; bx >>= 1; ax ^= bx;
        bx >>= 1;
        ax = (u16)((ax & 0xff00u) | ((ax ^ (bx >> 8)) & 0x00ffu)); /* xor al,bh */
        carry = ax & 1;
        ax >>= 1;
        dx = (u16)((dx >> 1) | (carry << 15)); /* rcr dx,1 */
        ax = dx;
    }
    return ax;
}

/* ------------------------------------------------------------------ */
/* 0xcd14 / 0xcd4a - in-place upper/lower case of an ASCII string.     */
/*   Only a-z (resp. A-Z) change; the comparisons are signed, so bytes */
/*   >= 0x80 are left alone.                                           */
/* ------------------------------------------------------------------ */
void str_upper_0cd14(u16 s) {
    u16 i = 0;
    while (NRD8((u16)(s + i)) != 0) {
        s8 ch = (s8)NRD8((u16)(s + i));
        if (ch >= 'a' && ch <= 'z')
            NWR8((u16)(s + i), (u8)(ch + 0xe0));
        ++i;
    }
}

void str_lower_0cd4a(u16 s) {
    u16 i = 0;
    while (NRD8((u16)(s + i)) != 0) {
        s8 ch = (s8)NRD8((u16)(s + i));
        if (ch >= 'A' && ch <= 'Z')
            NWR8((u16)(s + i), (u8)(ch + 0x20));
        ++i;
    }
}

/* ------------------------------------------------------------------ */
/* 0xcc35 - read the 32-bit seed at DS:4320:431e back into DX:AX.      */
/*   (The add/adc pair just loads the two words.)                      */
/* ------------------------------------------------------------------ */
u32 get_seed_431e(void) {
    return ((u32)NRD16(0x4320) << 16) | NRD16(0x431e);
}

/* ------------------------------------------------------------------ */
/* 0xcc59 - seed the 32-bit value from the BIOS tick counter 0:46c.    */
/* ------------------------------------------------------------------ */
void seed_431e_from_timer(void) {
    u32 t = bios_tick32();
    NWR16(0x431e, (u16)t);
    NWR16(0x4320, (u16)(t >> 16));
}

/* ------------------------------------------------------------------ */
/* 0xcc84 - 9-step 32-bit LFSR on the seed at DS:4320:431e.            */
/*   Each step folds a shifted copy of the seed with xors (after       */
/*   shifts 1,2,4,6), mixes in the last shifted high byte, then        */
/*   shifts the seed right, rotating the collected bit into a 9-bit    */
/*   accumulator.  A zero seed is replaced by 0x30be in the low word.  */
/*   Returns (accumulator % max) + 1.                                  */
/* ------------------------------------------------------------------ */
u16 random_431e(u16 max) {
    u16 acc = 0;
    u16 si = NRD16(0x431e), di = NRD16(0x4320);
    int n;

    if (max == 0) {
        FUNC_04365(0x433a);
        return 0;   /* the original then faults on the idiv */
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
        ax = (u16)((ax & 0xff00) | ((ax ^ (dx >> 8)) & 0xff));  /* xor al,dh */
        acc = (u16)((acc << 1) | (ax & 1));                     /* rcl acc   */
        cf = (u16)(ax & 1);
        ax >>= 1;
        {
            u16 ndi = (u16)((di >> 1) | (cf << 15));            /* rcr di,1  */
            u16 nsi = (u16)((si >> 1) | ((di & 1) << 15));      /* rcr si,1  */
            di = ndi; si = nsi;
        }
    }
    if (si == 0 && di == 0) si = 0x30be;
    NWR16(0x431e, si);
    NWR16(0x4320, di);
    return (u16)((s16)((s16)acc % (s16)max) + 1);
}

/* 0x7f1-0x8a1 - character class tests from DS:4F7D table. */
u16 charclass_mask_0c(u16 ch) { return (u16)(NRD8((u16)(0x4f7d + ch)) & 0x0c); }
u16 charclass_mask_20(u16 ch) { return (u16)(NRD8((u16)(0x4f7d + ch)) & 0x20); }
u16 charclass_mask_02(u16 ch) { return (u16)(NRD8((u16)(0x4f7d + ch)) & 0x02); }
u16 charclass_mask_08(u16 ch) { return (u16)(NRD8((u16)(0x4f7d + ch)) & 0x08); }
u16 charclass_mask_40(u16 ch) { return (u16)(NRD8((u16)(0x4f7d + ch)) & 0x40); }
u16 charclass_mask_01(u16 ch) { return (u16)(NRD8((u16)(0x4f7d + ch)) & 0x01); }
u16 charclass_mask_04(u16 ch) { return (u16)(NRD8((u16)(0x4f7d + ch)) & 0x04); }
u16 charclass_mask_12(u16 ch) { return (u16)(NRD8((u16)(0x4f7d + ch)) & 0x12); }

/* 0x827 - printable ASCII range test (0x21..0x7E). */
u16 is_printable_ascii(u16 ch) { return (ch >= 0x21 && ch <= 0x7e) ? 1 : 0; }

/* 0x4c1f - pack two words into DX:AX: returns (arg6 << 16) | arg8.
 * The original computes 0:arg6 + arg8 in DX:AX and then swaps the halves. */
u32 FUNC_04C1F(u16 a6, u16 a8) {
    return ((u32)a6 << 16) | a8;
}

/* 0xe9d - character case helper: -1 stays -1; characters flagged 8 in the
 * DS:4F7D class table are moved to upper case (low byte - 0x20). */
u16 FUNC_00E9D(u16 ch) {
    u16 bx;
    if (ch == 0xffff) return 0xffff;
    bx = (u16)(ch & 0xff);
    if (NRD8((u16)(0x4f7d + bx)) & 8)
        return (u16)(bx - 0x20);
    return bx;
}

/* 0x499e - copy the word at seg:0xa to seg:0xe. */
void FUNC_0499E(u16 seg) {
    FUNC_04759(seg, 0xe, FUNC_04719(seg, 0xa));
}

/* 0x49cc - copy the word at seg:0xe to seg:0xa. */
void FUNC_049CC(u16 seg) {
    FUNC_04759(seg, 0xa, FUNC_04719(seg, 0xe));
}
