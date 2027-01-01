/* Hand-decompiled Borland C++ runtime routines and small game helpers.
 *
 * Each function is annotated with its original relative-linear address and
 * the distinctive instructions that pin down the translation.  These are
 * high-confidence reconstructions: the instruction sequences are short and
 * map 1:1 onto C constructs.
 */
#include "mom.h"

/* ------------------------------------------------------------------ */
/* 0x002c8 - abs()                                                     */
/*   8b4606  mov ax,[bp+6] ; 0bc0 or ax,ax ; 7d02 jge ; f7d8 neg ax     */
/* ------------------------------------------------------------------ */
s16 FUNC_002C8(s16 a6) {
    return a6 < 0 ? -a6 : a6;
}

/* ------------------------------------------------------------------ */
/* 0x002a5 - write to standard error                                   */
/*   b440 mov ah,40h ; bb0200 mov bx,2 ; cd21 int 21h                  */
/*   DS:DX = message, CX = length, returns AX = bytes written.         */
/* ------------------------------------------------------------------ */
u16 FUNC_002A5(u16 off, u16 len) {
    return mom_dos_write(2, off, len);
}

/* ------------------------------------------------------------------ */
/* 0x0019e - _exit: terminate with the status byte from the far-call   */
/*   argument (INT 21h AH=4Ch).  The original never returns; the host  */
/*   model records the status so the exit paths stay testable.        */
/*   8bec mov bp,sp ; b44c mov ah,4ch ; 8a4604 mov al,[bp+4] ; cd21     */
/* ------------------------------------------------------------------ */
u16 exit_status_recorded;
void FUNC_0019E(u16 status) {
    exit_status_recorded = status;
}

/* ------------------------------------------------------------------ */
/* 0x002ad - write the 0x1e-byte message at DS:0x56 to stderr, then     */
/*   run the shared callback 0x5d2 with 3.                             */
/*   b91e00 mov cx,1eh ; ba5600 mov dx,56h ; 2e8e1ec402 mov ds,cs:[2c4] */
/*   e8ea.. call 2a5 ; b80300 push 3 ; call 5d2                        */
/* The DS switch is a no-op in the flat model: DS is already the data  */
/* segment.                                                           */
/* ------------------------------------------------------------------ */
void FUNC_002AD(void) {
    (void)FUNC_002A5(0x56, 0x1e);
    FUNC_005D2(3);
}

/* ------------------------------------------------------------------ */
/* 0x00554 - DOS "select disk" (INT 21h AH=0Eh)                        */
/*   8b7608 mov si,[bp+8] ; 8a5606 mov dl,[bp+6] ; feca dec dl          */
/*   b40e mov ah,0eh ; cd21 int 21h ; b400 mov ah,0 ; 8904 mov [si],ax  */
/* DL is the zero-based drive (the caller passes 1-based); the returned */
/* AL is the number of logical drives, stored through the pointer.     */
/* ------------------------------------------------------------------ */
void FUNC_00554(u16 drive, u16 result_ptr) {
    u8 dl = (u8)drive;
    dl--;
    /* int 21h/0Eh, then `mov ah,0` before storing AX */
    NWR16(result_ptr, (u16)(dos_select_disk_shim(dl) & 0xff));
}

/* ------------------------------------------------------------------ */
/* 0x00176 - verify the Borland runtime error-message table            */
/*   2e8e06c402  mov es,cs:[02c4]  -> ES = 0x21d1 (relative segment)    */
/*   sum 0x2f bytes at ES:0..0x2e ; expected 0xd5c                     */
/*   on mismatch: FUNC_002A5(DS:0x2f, 0x19) -> "Null pointer assignment"*/
/* ------------------------------------------------------------------ */
void FUNC_00176(void) {
    unsigned base = (unsigned)mom_rd16(0x2c4) << 4;  /* cs:[0x2c4] */
    unsigned sum = 0;
    unsigned i;
    for (i = 0; i < 0x2f; ++i)
        sum += mom_rd8(base + i);
    if (sum != 0xd5cu)
        (void)FUNC_002A5(0x2f, 0x19);
}

/* ------------------------------------------------------------------ */
/* 0x02fdb - strlen                                                    */
/*   f2ae repne scasb ; 91 xchg cx,ax ; f7d0 not ax ; 48 dec ax         */
/* ------------------------------------------------------------------ */
u16 FUNC_02FDB(u16 s) {
    u16 n = 0;
    while (NRD8(s + n) != 0) ++n;
    return n;
}

/* ------------------------------------------------------------------ */
/* 0x02f79 - strcpy                                                    */
/*   rep movsb with CX = strlen(src)+1 ; returns original destination  */
/* ------------------------------------------------------------------ */
u16 FUNC_02F79(u16 dst, u16 src) {
    u16 i = 0;
    do {
        NWR8(dst + i, NRD8(src + i));
    } while (NRD8(src + i++) != 0);
    return dst;
}

/* ------------------------------------------------------------------ */
/* 0x02f40 - strcat                                                    */
/*   computes strlen(dst), then rep movsw/movsb appends src            */
/* ------------------------------------------------------------------ */
u16 FUNC_02F40(u16 dst, u16 src) {
    u16 dlen = FUNC_02FDB(dst);
    u16 i = 0;
    do {
        NWR8(dst + dlen + i, NRD8(src + i));
        if (i >= 4096) { NWR8(dst + dlen + i, 0); break; }
    } while (NRD8(src + i++) != 0);
    return dst;
}

/* ------------------------------------------------------------------ */
/* 0x02ff5 - strncpy                                                   */
/*   f2ae repne scasb (bounded by [bp+a]) ; rep movsb ; rep stosb(0)   */
/*   Copies at most n bytes, zero-padding when src is shorter.         */
/* ------------------------------------------------------------------ */
u16 FUNC_02FF5(u16 dst, u16 src, u16 n) {
    u16 len = FUNC_02FDB(src);
    u16 i;
    if (len > n) len = n;
    for (i = 0; i < len; ++i) NWR8(dst + i, NRD8(src + i));
    for (; i < n; ++i) NWR8(dst + i, 0);
    return dst;
}

/* ------------------------------------------------------------------ */
/* 0x03021 - strupr (uppercase in place)                              */
/*   ac lodsb ; 2c61 sub al,61 ; 3c19 cmp al,19 ; ja ; 0441 add al,41  */
/* ------------------------------------------------------------------ */
u16 FUNC_03021(u16 s) {
    u16 p = s;
    while (NRD8(p) != 0) {
        u8 c = NRD8(p++);
        if (c >= 0x61 && c <= 0x7a) NWR8(p - 1, (u8)(c - 0x20));
    }
    return s;
}

/* ------------------------------------------------------------------ */
/* 0x02f9b - stricmp (case-insensitive compare)                        */
/*   cl=0x7a ('z'), ch=0x61 ('a'); fold both sides with sub 0x20        */
/* ------------------------------------------------------------------ */
s16 FUNC_02F9B(u16 a, u16 b) {
    for (;;) {
        u8 ca = NRD8(a++);
        u8 cb = NRD8(b++);
        if (ca >= 0x61 && ca <= 0x7a) ca = (u8)(ca - 0x20);
        if (cb >= 0x61 && cb <= 0x7a) cb = (u8)(cb - 0x20);
        if (ca == 0 || ca != cb) return (s16)ca - (s16)cb;
    }
}

/* ------------------------------------------------------------------ */
/* 0x00976 - ltoa / long-to-ASCII                                      */
/*   args (near, ret 0xc):                                             */
/*     bp+4  letter base offset (0x57: 'a'-10)                         */
/*     bp+6  sign flag (nonzero => emit '-' for negative values)        */
/*     bp+8  radix (2..36)                                             */
/*     bp+a  destination (DS-relative offset)                          */
/*     bp+c  low word, bp+e high word of the 32-bit value              */
/*   Divides with two 16-bit `div` instructions, builds digits in a    */
/*   17-byte stack buffer, then writes them out in reverse.            */
/* ------------------------------------------------------------------ */
u16 FUNC_00976(u16 letter, u16 flags, u16 base, u16 dst, u16 lo, u16 hi) {
    u16 dst0 = dst;
    u8 buf[17];
    int n = 0;
    u32 v = ((u32)hi << 16) | lo;

    if (base < 2 || base > 36) {
        NWR8(dst, 0);
        return dst;
    }
    if ((s32)v < 0 && (u8)flags != 0) {
        NWR8(dst++, '-');
        v = (u32)(-(s32)v);
    }
    do {
        u32 q = v / base;
        buf[n++] = (u8)(v - q * base);
        v = q;
    } while (v != 0);

    {
        int i;
        for (i = 0; i < n; ++i) {
            u8 d = buf[n - 1 - i];
            /* 9d6: sub al,0xa ; jae 9de ; 9da: add al,0x3a ; 9de: add al,[bp+4] */
            if (d >= 10) d = (u8)(d - 10 + letter); /* letter = char for 10 */
            else         d = (u8)(d + 0x30);        /* (d-10)+0x3a == '0'+digit */
            NWR8(dst++, d);
        }
    }
    NWR8(dst, 0);
    return dst0;   /* 9e8: mov ax,[bp+0xa] */
}

/* ------------------------------------------------------------------ */
/* 0x007cc - bit field lookup: return terrain flags & 0x0e             */
/*   8a847d4f mov al,[si+4f7d] ; 98 cwde ; 250e00 and ax,0xe          */
/* ------------------------------------------------------------------ */
u16 FUNC_007CC(u16 idx) {
    return (u16)(NRD8(0x4f7d + idx) & 0x0e);
}

/* ------------------------------------------------------------------ */
/* 0x00781 - table lookup / direction helper                          */
/*   8b7604 mov si,[bp+4] ; or si,si ; js 7a1                          */
/*   positive: clamp to 0x57, DS:051fa = si, si = zero-ext DS:051fc[si] */
/*   negative: -si, clamp: >0x30 -> 0x57, else DS:051fa = 0xffff       */
/*   DS:0094 = si ; AX = 0xffff                                        */
/* ------------------------------------------------------------------ */
u16 FUNC_00781(s16 v) {
    s16 si = v;
    if (si < 0) {
        si = (s16)-si;
        if (si > 0x30) {
            si = 0x57;
        } else {
            NWR16(0x51fa, 0xffff);
            NWR16(0x94, si);
            return 0xffff;
        }
    } else if (si > 0x58) {
        si = 0x57;
    }
    NWR16(0x51fa, si);
    si = (s16)NRD8(0x51fc + (u16)si);   /* 98 cwde: zero-extend byte */
    NWR16(0x94, si);
    return 0xffff;
}

/* ------------------------------------------------------------------ */
/* 0x007ba - wrapper around 0x00781, returns its argument              */
/*   8b7604 mov si,[bp+4] ; push si ; call 781 ; mov ax,si ; ret 2     */
/* ------------------------------------------------------------------ */
s16 FUNC_007BA(s16 v) {
    (void)FUNC_00781(v);
    return v;
}

/* ------------------------------------------------------------------ */
/* 0x0303 - build the DOS command tail from an argv vector             */
/*   total=1 ; for argv[1..] (until NULL or empty string):             */
/*     total += strlen(arg)+1 ; if total > 0x7f -> return 0            */
/*   buf = malloc(total+1) ; buf[0] = total-1 ;                        */
/*   append argv[1..] separated by ' ' ; append CR ; return buf        */
/* ------------------------------------------------------------------ */
u16 build_command_tail(u16 argv) {
    u16 total = 1;
    u16 p;
    u16 buf, out;

    if (argv != 0 && NRD16(argv) != 0) {
        p = (u16)(argv + 2);
        while (NRD16(p) != 0 && NRD8(NRD16(p)) != 0) {
            u16 n = (u16)(FUNC_02FDB(NRD16(p)) + 1);
            p = (u16)(p + 2);
            if ((u16)(total + n) > 0x7f) return 0;
            total = (u16)(total + n);
        }
    }
    total++;
    buf = heap_alloc(total);
    if (buf == 0) return 0;
    NWR8(buf, (u8)(total - 2));
    out = (u16)(buf + 1);
    if ((u16)(total - 2) != 0) {
        p = (u16)(argv + 2);
        while (NRD16(p) != 0 && NRD8(NRD16(p)) != 0) {
            u16 s = NRD16(p);
            p = (u16)(p + 2);
            NWR8(out, ' ');
            out++;
            out = FUNC_00EDF(out, s);
        }
    }
    NWR8(out, 0x0d);
    out++;
    return (u16)(out - total);
}

/* ------------------------------------------------------------------ */
/* 0x03ac - build a double-NUL terminated environment block            */
/*   env_seg: environment vector (may be 0) ; program: extra string   */
/*   raw_out receives the malloc pointer; returns the paragraph-      */
/*   aligned block pointer (0 on failure).                             */
/*   Layout: env strings, NUL, NUL, word 1, program, NUL.              */
/* ------------------------------------------------------------------ */
u16 build_environment_block(u16 env_seg, u16 program, u16 *raw_out) {
    u16 total = 1;
    u16 p = env_seg;
    u16 raw, out;

    if (p != 0) {
        total = 0;
        while (NRD16(p) != 0 && NRD8(NRD16(p)) != 0) {
            total = (u16)(total + FUNC_02FDB(NRD16(p)) + 1);
            p = (u16)(p + 2);
        }
    }
    total++;
    if (program != 0) total = (u16)(total + FUNC_02FDB(program) + 3);
    if (total >= 0x2000) return 0;
    raw = heap_alloc((u16)(total + 0x0f));
    if (raw == 0) return 0;
    *raw_out = raw;
    out = (u16)((raw + 0x0f) & 0xfff0);
    p = env_seg;
    if (p != 0 && NRD16(p) != 0) {
        for (;;) {
            u16 s;
            if (NRD16(p) == 0) break;
            s = NRD16(p);
            if (NRD8(s) == 0) break;
            p = (u16)(p + 2);
            out = FUNC_00EDF(out, s);
            NWR8(out, 0);
            out++;
        }
    } else {
        NWR8(out, 0);
        out++;
    }
    NWR8(out, 0);
    out++;
    if (program != 0) {
        NWR16(out, 1);
        out = (u16)(out + 2);
        out = FUNC_00EDF(out, program);
        NWR8(out, 0);
        out++;
    }
    return (u16)(out - total);
}

/* ------------------------------------------------------------------ */
/* 0x18bf - exec a program: resolve its path, build the command tail  */
/*   and environment block, run the pre-exec hook, call the handler   */
/*   (the DOS EXEC loader), then free both blocks.                     */
/*   Returns the handler result, or 0xffff with DS:94 = 2/8 on error.  */
/* ------------------------------------------------------------------ */
u16 exec_program(ExecHandler handler, u16 name, u16 argv, u16 env_seg,
                 u16 flags) {
    u16 program_path = resolve_program_path((u16)(flags | 2), name);
    u16 cmd_tail, env, env_block, raw_env, result;

    if (program_path == 0) {
        NWR16(0x94, 2);                       /* ENOENT */
        return 0xffff;
    }
    cmd_tail = build_command_tail(argv);
    if (cmd_tail == 0) {
        NWR16(0x94, 8);                       /* ENOEXEC */
        return 0xffff;
    }
    env = env_seg;
    if (env == 0) env = NRD16(0x5288);
    env_block = build_environment_block(env, name, &raw_env);
    if (env_block == 0) {
        NWR16(0x94, 8);
        heap_free(cmd_tail);
        return 0xffff;
    }
    pre_exec_hook();
    result = handler(program_path, cmd_tail, env_block);
    heap_free(raw_env);
    heap_free(cmd_tail);
    return result;
}

/* ------------------------------------------------------------------ */
/* 0x0c20 - resolve a program name to a full path.                     */
/*   a4:    environment variable name (flags bit 0) or a directory     */
/*          prefix string (flags bit 2)                                */
/*   flags: bit0 search the environment, bit1 try extensions and drop  */
/*          the wildcard/extension bits, bit2 use a4 directly          */
/*   path:  the program name (near string)                             */
/*   Splits the name into drive/dir/name/ext buffers at 0xa9f1/0xa9ae/  */
/*   0xa9a4/0xa99e and builds "drive:\dir\name.ext" into 0xa9f5 with    */
/*   0x0B5F (find-first).  On failure it retries with ".COM" then      */
/*   ".EXE" (when flags bit 1) and otherwise walks the ';'-separated    */
/*   entries of the environment value, retrying the build for each.    */
/*   Returns the 0xa9f5 buffer on success, else 0.                      */
/* ------------------------------------------------------------------ */
u16 FUNC_00C20(u16 a4, u16 flags, u16 path)
{
    u16 di = 0xa9f5;
    u16 si = 0;
    u16 dx = 0;

    if (path != 0 || NRD8(0) != 0)
        dx = FUNC_02DAD(path, 0xa9f1, 0xa9ae, 0xa9a4, 0xa99e);
    if ((dx & 5) != 4) return 0;                 /* need a name, no wildcard */
    if (flags & 2) {
        if (dx & 8) flags &= (u16)~1;            /* directory text: drop bit 0 */
        if (dx & 2) flags &= (u16)~2;            /* extension: drop bit 1 */
    }
    if (flags & 1) si = FUNC_025B3(a4);          /* getenv(a4) */
    else if (flags & 4) si = a4;

    for (;;) {
        u16 r = FUNC_00B5F(flags, 0xa99e, 0xa9a4, 0xa9ae, 0xa9f1, di);
        if (r == 0) return di;
        if (r != 3 && (flags & 2)) {
            r = FUNC_00B5F(flags, 0x5260, 0xa9a4, 0xa9ae, 0xa9f1, di);  /* ".COM" */
            if (r == 0) return di;
            if (r != 3) {
                r = FUNC_00B5F(flags, 0x5265, 0xa9a4, 0xa9ae, 0xa9f1, di); /* ".EXE" */
                if (r == 0) return di;
            }
        }
        /* move to the next ';'-separated entry of the environment value */
        if (si == 0 || NRD8(si) == 0) return 0;
        dx = 0;
        if (NRD8((u16)(si + 1)) == ':') {
            NWR8(0xa9f1, NRD8(si));
            NWR8(0xa9f2, NRD8((u16)(si + 1)));
            si = (u16)(si + 2);
            dx = 2;
        }
        NWR8((u16)(0xa9f1 + dx), 0);
        dx = 0;
        for (;;) {
            u16 bx = si;
            u8 c;
            si++;
            c = NRD8(bx);
            NWR8((u16)(0xa9ae + dx), c);
            if (c == 0) break;
            if (NRD8((u16)(0xa9ae + dx)) == ';') {
                NWR8((u16)(0xa9ae + dx), 0);
                si++;
                break;
            }
            dx++;
        }
        si--;
        if (NRD8(0xa9ae) == 0) {                 /* empty entry: use root */
            NWR8(0xa9ae, '\\');
            NWR8(0xa9af, 0);
        }
    }
}

/* 0x0d7e - resolve a program name through the PATH environment. */
u16 FUNC_00D7E(u16 flags, u16 name)
{
    return FUNC_00C20(0x526a, flags, name);
}

/* 0x0d92 - resolve through the environment variable a4 and copy the
 * resulting path into the out buffer aa (empty on failure). */
u16 FUNC_00D92(u16 a4, u16 a8, u16 aa)
{
    u16 r = FUNC_00C20(a4, 1, a8);
    if (r != 0) return FUNC_02F79(aa, r);
    NWR8(aa, 0);
    return 0;
}

/* 0x0dc5 - resolve against the directory prefix a4 and copy the path. */
u16 FUNC_00DC5(u16 a4, u16 a8, u16 aa)
{
    u16 r = FUNC_00C20(a4, 4, a8);
    if (r != 0) return FUNC_02F79(aa, r);
    NWR8(aa, 0);
    return 0;
}

/* ------------------------------------------------------------------ */
/* 0x131d - exec the game file.  The argv vector is the caller's       */
/*   stack tail: {a8, aa, ac, ae, a10} (the last word must be 0).      */
/* ------------------------------------------------------------------ */
/* 0x5e4 - far wrapper: shared callback with (0, 1, 0). */
void FUNC_005E4(void) {
    (void)FUNC_0056C(0, 1, 0);
}

/* ------------------------------------------------------------------ */
/* 0x10ee - load and enter a child program (the handler passed by      */
/*   0x18bf).  This is the resident-loader half of the EXEC path:     */
/*     open the program, copy the command tail into the PSP, parse     */
/*     both PSP FCBs, size the image from the MZ header (or the raw     */
/*     file size for .COM), position the loader stub at the top of     */
/*     the child block and jump into it.  Only errors return here.     */
/*                                                                     */
/*   DS:0x8c = environment segment, DS:0x90 = PSP segment.  The        */
/*   original patches immediates of a stub template at CS:0xf87; in    */
/*   the flat model those are ordinary image words.  After 0x11e3 DS   */
/*   is CS, so the template offsets are literal (CS base is 0).        */
/* ------------------------------------------------------------------ */
u16 dos_exec(u16 program_path, u16 command_tail, u16 env_block) {
    u16 env_seg = NRD16(0x8c);
    u16 psp_seg = NRD16(0x90);
    u16 handle, env_from_psp, max_paras;
    u16 env_off, env_fseg, env_ptr, env_ptr_seg, env_paras;
    u16 ax, bx, dx, si, di, es;
    u16 err = 0;
    int i;

    mom_wr16(0x10eb, env_seg);                  /* stub template operand */
    handle = dos_open_shim(program_path);       /* INT 21h AH=3Dh */
    if (handle == 0xffff) { err = 2; goto error; }
    mom_wr16(0x1016, psp_seg);                  /* stub template operand */
    env_from_psp = mom_rd16(((unsigned)psp_seg << 4) + 0x2c);  /* [bp-0xc] */
    (void)env_from_psp;      /* kept for fidelity: unused after 0x12dc */
    es = psp_seg;

    /* command tail -> PSP:0x80 (length byte + len+1 bytes, CR included) */
    {
        unsigned pd = (unsigned)psp_seg << 4;
        u16 len = mom_rd8(NEAR_ADDR(command_tail));
        mom_wr8(pd + 0x80, (u8)len);
        for (i = 0; i <= (int)len; ++i)
            mom_wr8(pd + 0x81 + (u16)i,
                    mom_rd8(NEAR_ADDR((u16)(command_tail + 1 + (u16)i))));
    }

    /* parse the command tail into both PSP FCBs (INT 21h AH=29h) */
    mom_wr8(0x1068, (u8)dos_parse_fcb_shim(psp_seg, 0x5c, (u16)(command_tail + 1)));
    si = (u16)(command_tail + 1);
    while (NRD8(si) != 0x20 && NRD8(si) != 0x09 && NRD8(si) != 0x0d)
        si++;
    mom_wr8(0x1069, (u8)dos_parse_fcb_shim(psp_seg, 0x6c, si));

    /* resize the PSP block to the maximum (INT 21h AH=4Ah BX=FFFFh) */
    bx = dos_resize_max_shim(psp_seg);
    if (NRD8(0x92) < 3) bx = (u16)(bx - 0x280);
    max_paras = bx;

    /* measure the environment block */
    if (env_block == 0) {
        env_fseg = 0;
        env_off = 0;
    } else {
        env_fseg = (u16)(DS_BASE >> 4);
        env_off = env_block;
    }
    if (env_off == 0 && env_fseg == 0) {
        ax = 0;
        di = 0;
    } else {
        unsigned eb = (unsigned)env_fseg << 4;
        u16 c = 0xffff;
        di = env_off;
        es = env_fseg;
        do {
            do {
                u8 b = mom_rd8(eb + di);
                di++; c--;
                if (b == 0) break;
            } while (c != 0);
        } while (mom_rd8(eb + di) != 0);
        c--;
        di = (u16)(di + 3);
        do {
            u8 b = mom_rd8(eb + di);
            di++; c--;
            if (b == 0) break;
        } while (c != 0);
        c--;
        ax = (u16)(-c);
        di = env_off;                     /* pop di: keep the block start */
    }
    env_ptr = di;
    env_ptr_seg = es;
    env_paras = (u16)((ax + 0x0f) >> 4);

    /* does the existing environment block already have the room? */
    if (env_paras > mom_rd16(((unsigned)(env_seg - 1) << 4) + 3)) {
        mom_wr8(0x10ed, (u8)(mom_rd8(0x10ed) - 1));
        env_paras++;
        max_paras = (u16)(max_paras - env_paras);
    }

    /* program path -> CS:0x1018 (stub template) */
    si = program_path;
    di = 0x1018;
    for (;;) {
        u8 al = NRD8(si);
        si++;
        mom_wr8(di, al);
        di++;
        if (al == 0) break;
    }

    bx = handle;
    ax = mom_rd16((u16)(si - 5));
    ax |= 0x2000;                              /* or ah,20h: fold case */
    di = 0xf87;
    if (ax == 0x632e) goto com_path;            /* ".COM" */

    /* ---- MZ image ---- */
    if (dos_read_cs_shim(handle, 0x106a, 0x18) != 0x18) { err = ax; goto close_error; }
    if (mom_rd16(0x106a) != 0x5a4d) { err = 0x0b; goto close_error; }
    ax = mom_rd16(0x106e);                      /* e_cp */
    dx = 0;
    dx = (u16)(ax >> 8);                        /* mov dl,ah */
    ax = (u16)(ax << 8);                        /* mov ah,al ; xor al,al */
    {
        u32 v = (((u32)dx << 16) | ax) << 1;    /* shl ax,1 ; rcl dx,1 */
        dx = (u16)(v >> 16);
        ax = (u16)v;
    }
    {
        u16 t = mom_rd16(0x106c);               /* + e_cblp */
        u16 sum = (u16)(ax + t);
        dx = (u16)(dx + (sum < ax ? 1 : 0));
        ax = sum;
    }
    for (i = 0; i < 4; ++i) {                   /* /16 */
        u16 c = (u16)(dx & 1);
        dx >>= 1;
        ax = (u16)((ax >> 1) | (c << 15));
    }
    ax++;
    ax = (u16)(ax - mom_rd16(0x1072));          /* - e_cparhdr */
    ax = (u16)(ax + mom_rd16(0x1074));          /* + e_minalloc */
    {
        u16 paragraphs = ax;                   /* xchg bx,ax ; ... ; xchg */
        ax = mom_rd16(0x1016);                  /* PSP */
        ax = (u16)(ax + 0x10);
        mom_wr16(0x1080, (u16)(mom_rd16(0x1080) + ax));
        mom_wr16(0x1078, (u16)(mom_rd16(0x1078) + ax));
        ax = paragraphs;
    }
    goto place_stub;

com_path:
    /* AX=4202h seek to end: DX:AX = file size */
    {
        u32 sz = dos_seek_end_shim(handle);
        ax = (u16)sz;
        dx = (u16)(sz >> 16);
    }
    for (i = 0; i < 4; ++i) {
        u16 c = (u16)(dx & 1);
        dx >>= 1;
        ax = (u16)((ax >> 1) | (c << 15));
    }
    ax++;
    bx = ax;
    ax = mom_rd16(0x1016);
    mom_wr16(0x1080, ax);
    mom_wr16(0x107e, 0x0100);
    mom_wr16(0x1078, ax);
    ax = (u16)(ax + 0x10);
    { u16 t = bx; bx = ax; ax = t; }            /* xchg bx,ax */

place_stub:
    mom_wr16(0x1082, bx);
    mom_wr16(0x1084, bx);
    ax = (u16)(ax + 0x16);
    if (ax > max_paras) { err = 8; goto close_error; }
    (void)dos_close_shim(handle);               /* INT 21h AH=3Eh */
    {
        int r = dos_resize_mem(psp_seg, max_paras);  /* INT 21h AH=4Ah */
        if (r != 0) { err = (u16)r; goto close_error; }
    }

    /* copy the loader stub to the top of the child block */
    {
        u16 stub_seg = (u16)(max_paras + psp_seg - 0x17);
        mom_wr16(0x10e9, stub_seg);
        for (i = 0; i < 0xb0; ++i)
            mom_wr16(((unsigned)stub_seg << 4) + (u16)(i * 2),
                     mom_rd16((u16)(0xf87 + i * 2)));
    }

    /* environment block: reuse or allocate, then copy */
    {
        u16 dest_seg;
        if (mom_rd8(0x10ed) != 0) {
            dest_seg = mom_rd16(0x10eb);
        } else {
            dest_seg = dos_alloc_paras(env_paras);   /* INT 21h AH=48h */
            if (dest_seg == 0xffff) { err = 8; goto error; }
        }
        for (i = 0; i < (int)(env_paras * 8); ++i)
            mom_wr16(((unsigned)dest_seg << 4) + (u16)(i * 2),
                     mom_rd16(((unsigned)env_ptr_seg << 4) + (u16)(env_ptr + (u16)(i * 2))));
    }
    FUNC_005E4();
    if (mom_rd8(0x10ed) == 0)
        (void)dos_free_mem(mom_rd16(0x10eb));   /* INT 21h AH=49h */
    exec_enter_child(mom_rd16(0x10e9), mom_rd16(0x10e7));
    return 0;

close_error:
    (void)dos_close_shim(handle);
error:
    (void)FUNC_00781((s16)err);
    return 0xffff;
}

void exec_game_file(u16 program, u16 a8, u16 aa, u16 ac, u16 ae, u16 a10) {
    /* the original passes &[bp+8], i.e. its own stack tail; in the flat
     * model the vector lives in emulated scratch memory */
    u16 argv = 0xb760;
    NWR16((u16)(argv + 0), a8);
    NWR16((u16)(argv + 2), aa);
    NWR16((u16)(argv + 4), ac);
    NWR16((u16)(argv + 6), ae);
    NWR16((u16)(argv + 8), a10);
    (void)exec_program(dos_exec, program, argv, 0, 0);
}

/* ------------------------------------------------------------------ */
/* 0x463a - free conventional memory in KB                            */
/*   INT 21h AH=48h BX=FFFFh returns the largest block in BX ;        */
/*   result = BX >> 6 (paragraphs / 64 = KB)                           */
/* ------------------------------------------------------------------ */
u16 get_free_memory_kb(void) {
    return (u16)(dos_alloc_paras(0xffff) >> 6);
}

/* ------------------------------------------------------------------ */
/* 0x4471 - keep the smallest free-memory reading at DS:3cc2          */
/* ------------------------------------------------------------------ */
void update_min_free_memory(void) {
    u16 kb = get_free_memory_kb();
    if (kb < NRD16(0x3cc2)) NWR16(0x3cc2, kb);
}

/* ------------------------------------------------------------------ */
/* 0x09f3 - decimal itoa into dst: FUNC_00976('a', 0, 10, dst, value, 0) */
/* ------------------------------------------------------------------ */
u16 FUNC_009F3(u16 dst, u16 value) {
    return FUNC_00976(0x61, 0, 10, dst, value, 0);
}

/* ------------------------------------------------------------------ */
/* 0x0a39 - build a temporary file name "<prefix><decimal>.$$$"        */
/*   into buf (default DS:0xa990); prefix 0 means "TMP".  Returns buf.  */
/* ------------------------------------------------------------------ */
u16 FUNC_00A39(u16 value, u16 prefix, u16 buf) {
    u16 si = (buf != 0) ? buf : 0xa990;
    u16 end = FUNC_00EDF(si, (prefix != 0) ? prefix : 0x5256);
    (void)FUNC_009F3(end, value);
    (void)FUNC_02F40(si, 0x525a);
    return si;
}

/* ------------------------------------------------------------------ */
/* 0x1cea - resize a DOS memory block (INT 21h AH=4Ah).               */
/*   Returns 0xffff on success, else the DOS error code (after 0x781). */
/* ------------------------------------------------------------------ */
u16 FUNC_01CEA(u16 seg, u16 paras) {
    int r = dos_resize_mem(seg, paras);
    if (r == 0) return 0xffff;
    (void)FUNC_00781((s16)r);
    return (u16)r;
}

/* ------------------------------------------------------------------ */
/* 0x0721 - add two packed far pointers (register args, far return).   */
/*   DX:AX + CX:BX with the low nibble kept in AX; the result is       */
/*   normalized so AX < 0x10 and DX carries the rest.                  */
/* ------------------------------------------------------------------ */
u32 FUNC_00721(u16 ax, u16 dx, u16 bx, u16 cx) {
    if ((s16)cx < 0) {
        /* negate CX:BX */
        bx = (u16)~bx;
        cx = (u16)~cx;
        {
            u16 s = (u16)(bx + 1);
            cx = (u16)(cx + (s == 0 ? 1 : 0));      /* adc cx,0 */
            bx = s;
        }
        {
            u16 s = (u16)(ax - bx);
            if (ax < bx) dx = (u16)(dx - 0x1000);
            ax = s;
        }
        {
            u16 bh = (u16)((cx & 0xff) << 4);
            dx = (u16)(dx - (u16)(bh << 8));
        }
    } else {
        u16 s = (u16)(ax + bx);
        if (s < ax) dx = (u16)(dx + 0x1000);
        ax = s;
        {
            u16 ch = (u16)((cx & 0xff) << 4);
            dx = (u16)(dx + (u16)(ch << 8));
        }
    }
    {
        u16 ch = ax;
        ax = (u16)(ax >> 4);
        dx = (u16)(dx + ax);
        ax = (u16)(ch & 0x0f);
    }
    return ((u32)dx << 16) | ax;
}

/* ------------------------------------------------------------------ */
/* 0x1f395 - INT 66h BIOS-extension call (AX=0x68e, BX/DX arguments).  */
/* ------------------------------------------------------------------ */
void FUNC_1F395(u16 bx_arg, u16 dx_arg) {
    bios_int66_shim(0x068e, bx_arg, dx_arg);
}

/* ------------------------------------------------------------------ */
/* 0x0b20 - copy a near string to dst, uppercasing a-z; returns a     */
/*   pointer to the terminating NUL.                                    */
/* ------------------------------------------------------------------ */
u16 FUNC_00B20(u16 dst, u16 src) {
    u16 d = dst;
    for (;;) {
        u8 c = NRD8(src++);
        if (c >= 'a' && c <= 'z') c = (u8)(c - 0x20);
        NWR8(d++, c);
        if (c == 0) break;
    }
    return (u16)(d - 1);
}

/* ------------------------------------------------------------------ */
/* 0x2d17 - bounded string copy: copies src into dst when src is       */
/*   shorter than len, otherwise strncpy(len) plus a NUL.              */
/* ------------------------------------------------------------------ */
u16 FUNC_02D17(u16 len, u16 src, u16 dst) {
    u16 r = 0;
    if (dst != 0) {
        if (FUNC_02FDB(src) < len) {
            r = FUNC_02F79(dst, src);
        } else {
            r = FUNC_02FF5(dst, src, len);
            NWR8((u16)(dst + len), 0);
        }
    }
    return r;
}

/* ------------------------------------------------------------------ */
/* 0x2d56 - is the file-name component empty?  Looks at the character */
/*   before the extension (or before the final '.') and returns 1 for  */
/*   NUL, '/' or '\\', 1 for ':' when nothing precedes it, else 0.      */
/* ------------------------------------------------------------------ */
u16 FUNC_02D56(u16 ptr) {
    u16 si = ptr;
    if (NRD8((u16)(si - 1)) == '.') si--;
    si--;
    {
        u8 c = NRD8(si);
        if (c == ':') return (NRD8((u16)(si - 2)) == 0) ? 1 : 0;
        if (c == 0 || c == '/' || c == '\\') return 1;
        return 0;
    }
}

/* ------------------------------------------------------------------ */
/* 0x2dad - split a path into drive/dir/name/ext.                      */
/*   args: path, drive, dir, name, ext (each output may be NULL).      */
/*   Returns flags: 1 wildcard, 2 extension seen, 4 name seen,         */
/*   8 directory text, 0x10 drive text.  The string is copied into a   */
/*   0x50-byte local buffer and scanned backwards, splitting on the    */
/*   '.', '/', '\\', ':' and wildcard characters.                       */
/* ------------------------------------------------------------------ */
u16 FUNC_02DAD(u16 path, u16 drive, u16 dir, u16 name, u16 ext) {
    u16 flags = 0;
    u16 buf = 0xce80;              /* [bp-0x56]: leading NUL + copy */
    u16 si, di, len;

    if (drive) NWR8(drive, 0);
    if (dir) NWR8(dir, 0);
    if (name) NWR8(name, 0);
    if (ext) NWR8(ext, 0);

    while (NRD8(path) == ' ') path++;
    len = FUNC_02FDB(path);
    if (len > 0x50) len = 0x50;
    NWR8(buf, 0);
    si = (u16)(buf + 1);
    (void)FUNC_02FF5(si, path, len);
    si = (u16)(si + len);
    NWR8(si, 0);
    di = 0;

    for (;;) {
        u8 c;
        si--;
        c = NRD8(si);
        if (c == '.') {
            if (di == 0 && NRD8((u16)(si + 1)) == 0)
                di = FUNC_02D56(si);
            if (di != 0) continue;
            if (flags & 2) continue;
            flags |= 2;
            (void)FUNC_02D17(4, si, ext);
            NWR8(si, 0);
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
            if (NRD8(si) != 0) flags |= 8;
            (void)FUNC_02D17(0x41, si, dir);
            NWR8(si, 0);
            si--;
            goto finish;
        }
separator:
        di++;
        si++;
        if (NRD8(si) != 0) flags |= 4;
        (void)FUNC_02D17(8, si, name);
        NWR8(si, 0);
        si--;
        if (NRD8(si) == 0) goto finish;
        if (NRD8(si) == 0x3a && si == (u16)(buf + 2)) goto finish;
    }
finish:
    if (NRD8(si) == 0x3a) {
        if (NRD8((u16)(buf + 1)) != 0) flags |= 0x10;
        (void)FUNC_02D17(2, (u16)(buf + 1), drive);
    }
    return flags;
}

/* ------------------------------------------------------------------ */
/* 0x02d6 - register a callback in the 0x20-entry table at DS:0xa910. */
/*   Each entry is {arg1, arg2}; the count is DS:0x4f7a.  Returns 1   */
/*   when the table is full, else 0.                                    */
/* ------------------------------------------------------------------ */
u16 FUNC_002D6(u16 arg1, u16 arg2) {
    u16 count = NRD16(0x4f7a);
    if (count == 0x20) return 1;
    NWR16((u16)(0xa910 + count * 4), arg1);
    NWR16((u16)(0xa912 + count * 4), arg2);
    NWR16(0x4f7a, (u16)(count + 1));
    return 0;
}

/* ------------------------------------------------------------------ */
/* 0x0264 - run handlers from a 6-byte record table ES:SI..ES:DI.     */
/*   Record: [0] state (0 = near call, else far call, 0xFF = dead),    */
/*           [1] priority, [2..3] handler offset, [4..5] handler seg.  */
/*   Each pass picks the highest-priority live record (the last one    */
/*   wins ties), marks it 0xFF and invokes it; stops when none is      */
/*   left.  The invocation itself is a host shim.                      */
/* ------------------------------------------------------------------ */
void FUNC_00264(u16 es, u16 si, u16 di) {
    unsigned base = (unsigned)es << 4;
    for (;;) {
        u16 bx = si, dx = di;
        u8 ah = 0;
        while (bx != di) {
            u8 state = mom_rd8(base + bx);
            u8 prio = mom_rd8(base + bx + 1);
            if (state != 0xff && prio >= ah) {
                ah = prio;
                dx = bx;
            }
            bx = (u16)(bx + 6);
        }
        if (dx == di) return;
        {
            u16 is_near = (mom_rd8(base + dx) == 0);
            u16 handler = mom_rd16(base + dx + 2);
            mom_wr8(base + dx, 0xff);
            table_handler_call(es, handler, is_near);
        }
    }
}

/* 0x0163 - process the single-record table at DS:0x52AC..0x52B2 in the
 * segment stored at CS:0x2C4. */
void FUNC_00163(void) {
    FUNC_00264(mom_rd16(0x2c4), 0x52ac, 0x52b2);
}

/* 0x031eb - write the 0x17-byte message at CS:0x31d4 to stderr and call
 * the 0x5d2 callback with 4. */
void FUNC_031EB(void) {
    (void)mom_dos_write(2, 0x31d4, 0x17);
    FUNC_005D2(4);
}

/* 0x0405c - DOS delete file (INT 21h AH=41h): returns the error code with
 * AH cleared (0 on success). */
u16 FUNC_0405C(u16 path_off) {
    return (u16)(dos_unlink_shim(path_off) & 0xff);
}

/* 0x046a2 - DOS allocate memory (INT 21h AH=48h): the new segment, or 0. */
u16 FUNC_046A2(u16 paras) {
    return dos_alloc_paras(paras);
}

/* 0x046c1 - DOS free memory (INT 21h AH=49h) for the block whose MCB is at
 * seg-1, whose first word is cleared first. */
void FUNC_046C1(u16 seg) {
    mom_wr16(((unsigned)(u16)(seg - 1)) << 4, 0);
    (void)dos_free_mem((u16)(seg - 1));
}

/* 0x04e6f - file size by seeking to the end (INT 21h AH=42h, origin 2):
 * DX:AX size, or 0 on error. */
u32 FUNC_04E6F(u16 handle) {
    return dos_seek_end_shim(handle);
}

/* 0x01b0 - save the INT 0/4/5/6 vectors at DS:0x74..0x82 and install the
 * handler at CS:0x1A7 for INT 0. */
void FUNC_001B0(void) {
    static const u16 vecs[4] = { 0, 4, 5, 6 };
    u16 i;
    for (i = 0; i < 4; ++i) {
        u16 off, seg;
        dos_get_vector_shim(vecs[i], &off, &seg);
        NWR16((u16)(0x74 + 4 * i), off);
        NWR16((u16)(0x76 + 4 * i), seg);
    }
    dos_set_vector_shim(0, 0x1a7, 0);     /* CS modelled as segment 0 */
}

/* 0x01f3 - restore the INT 0/4/5/6 vectors from DS:0x74..0x82. */
void FUNC_001F3(void) {
    static const u16 vecs[4] = { 0, 4, 5, 6 };
    u16 i;
    for (i = 0; i < 4; ++i)
        dos_set_vector_shim(vecs[i], NRD16((u16)(0x74 + 4 * i)),
                            NRD16((u16)(0x76 + 4 * i)));
}

/* 0x3ff3 - swap the INT 24h vector, query free disk space for a drive
 * (0 and >= 3 map to 1, negatives pass through) and return 0xffff when DOS
 * reports an invalid drive (AX=0xffff), else 0. */
u16 FUNC_03FF3(u16 drive) {
    u16 old_off, old_seg, ax;
    dos_get_vector_shim(0x24, &old_off, &old_seg);
    NWR16(0x3cbe, old_off);
    NWR16(0x3cc0, old_seg);
    dos_set_vector_shim(0x24, 0, 0);       /* CS:0 handler; CS modelled as 0 */
    if ((s16)drive >= 3 || drive == 0) drive = 1;
    ax = dos_disk_free_shim(drive);
    dos_set_vector_shim(0x24, NRD16(0x3cbe), NRD16(0x3cc0));
    if (ax == 0xffff) return ax;
    return 0;
}

/* ------------------------------------------------------------------ */
/* 0x4072 - find the first file matching `pattern` and return its size */
/*   as DX:AX.  The keyboard state is saved around the search and the  */
/*   current DTA's size field (+0x1a) is read when the search succeeds.*/
/*   Returns 0 when nothing matched.                                   */
/* ------------------------------------------------------------------ */
u32 FUNC_04072(u16 pattern) {
    u16 dta_seg, dta_off;
    u16 res;
    FUNC_1426E();
    dos_get_dta_shim(&dta_seg, &dta_off);
    dta_off = (u16)(dta_off + 0x1a);
    res = dos_findfirst_shim(pattern);
    if (res == 0) {
        u16 lo = FUNC_04719(dta_seg, dta_off);
        u16 hi = FUNC_04719(dta_seg, (u16)(dta_off + 2));
        FUNC_14286();
        return ((u32)hi << 16) | lo;
    }
    FUNC_14286();
    return 0;
}

/* [bp-0xa] 10-byte decimal scratch in 0x4391 */
#define SCR_DECIMAL 0xbbf0u

/* ------------------------------------------------------------------ */
/* 0x4391 - format a number in decimal, tear the UI down and report it */
/*   through the fatal-message path (0x45E4 after 0x45DE).             */
/* ------------------------------------------------------------------ */
void FUNC_04391(u16 value) {
    (void)FUNC_02612((s16)value, SCR_DECIMAL, 10);
    FUNC_20831();
    FUNC_140DC();
    FUNC_208AE();
    FUNC_07606();
    FUNC_04661();
    FUNC_045DE();
    FUNC_045E4(SCR_DECIMAL);
}

/* ------------------------------------------------------------------ */
/* 0x228b - character count for one FILE record (pascal, one arg):     */
/*   base = |size| (or size + next + 1 when negative); when the 0x40   */
/*   flag is clear, scan `base` bytes of the buffer at +0xa, counting   */
/*   newlines as one extra character.                                  */
/* ------------------------------------------------------------------ */
u16 FUNC_0228B(u16 fp) {
    s16 size = (s16)NRD16(fp);
    u16 dx, di, cx;
    if (size < 0) {
        dx = (u16)(NRD16(fp + 6) + NRD16(fp) + 1);
        di = dx;
    } else {
        dx = (u16)(size < 0 ? -size : size);
        di = dx;
    }
    if (NRD16(fp + 2) & 0x40) return di;
    cx = NRD16(fp + 0xa);
    if (size < 0) {
        do {
            cx--;
            if (NRD8(cx) == 0x0a) di++;
            dx--;
        } while (dx != 0);
    } else {
        do {
            u16 bx = cx++;
            if (NRD8(bx) == 0x0a) di++;
            dx--;
        } while (dx != 0);
    }
    return di;
}

/* ------------------------------------------------------------------ */
/* 0x22e8 - reposition a FILE: flush it (0x1F0E), account for the      */
/*   unread characters when seeking with mode 1, clear the error/eof    */
/*   flags and the buffer count, refill from the stored position, then */
/*   seek through 0xA10.  Returns 0 or 0xffff on failure.              */
/* ------------------------------------------------------------------ */
u16 FUNC_022E8(u16 fp, u16 off_lo, u16 off_hi, u16 mode) {
    u32 pos;
    if (FUNC_01F0E(fp) != 0) return 0xffff;
    if (mode == 1 && (s16)NRD16(fp) > 0) {
        s32 n = (s16)FUNC_0228B(fp);
        u32 off = (((u32)off_hi << 16) | off_lo) - (u32)n;
        off_lo = (u16)off;
        off_hi = (u16)(off >> 16);
    }
    mom_wr16(fp + 2, (u16)(NRD16(fp + 2) & 0xfe5f));
    mom_wr16(fp, 0);
    mom_wr16(fp + 0xa, NRD16(fp + 8));
    pos = FUNC_00A10(NRD8(fp + 4), off_lo, off_hi, mode);
    if (pos == 0xffffffffUL) return 0xffff;
    return 0;
}

/* ------------------------------------------------------------------ */
/* 0x4585 - write a NUL-terminated string to text-mode video:          */
/*   ES = 0xB800 + row*10 paragraphs, DI = column*2, attribute byte    */
/*   from the low byte of (aC << 4) + aA.  The string segment defaults */
/*   to DS.                                                           */
/* ------------------------------------------------------------------ */
void FUNC_04585(u16 col, u16 row, u16 attr_lo, u16 attr_hi, u16 str_off, u16 str_seg) {
    u16 es, di, si, attr;
    if (str_seg == 0) str_seg = (u16)(DS_BASE >> 4);
    attr = (u16)((attr_hi << 4) + attr_lo);
    es = (u16)(row * 10 + 0xb800);
    di = (u16)(col << 1);
    si = str_off;
    for (;;) {
        u8 al = mom_rd8(((unsigned)str_seg << 4) + si++);
        if (al == 0) break;
        vga_wr8(es, di++, al);
        vga_wr8(es, di++, (u8)attr);
    }
}

/* ------------------------------------------------------------------ */
/* 0x7d26 - build a path string at SI: append the 0x4184 separator,   */
/*   the decimal value DS:A7D2 and the 0x419C suffix.                  */
/* ------------------------------------------------------------------ */
void FUNC_07D26(u16 si) {
    (void)FUNC_02612(NRD16(0xa7d2), SCR_DECIMAL, 10);
    (void)FUNC_02F79(si, 0x4184);
    (void)FUNC_02F40(si, SCR_DECIMAL);
    (void)FUNC_02F40(si, 0x419c);
}

/* ------------------------------------------------------------------ */
/* 0x1343 - release the EMS-heap block at segment DX: unlink it from   */
/*   the segment list and give it back through 0x17CE.  The list head  */
/*   is CS:0x1337, the previous link CS:0x1339 and the saved link      */
/*   CS:0x133B.  Reads/writes go through DS = the block segment, as in  */
/*   the original.                                                     */
/* ------------------------------------------------------------------ */
void FUNC_01343(u16 dx) {
    if (dx == cs_rd16(0x1337)) goto L1381;
    {
        u16 d2 = mom_rd16(((unsigned)dx << 4) + 2);
        if (mom_rd16(((unsigned)d2 << 4) + 2) != 0) {
            cs_wr16(0x1339, d2);
            goto L1396;
        }
        if (d2 != cs_rd16(0x1337)) {
            u16 ax = mom_rd16(((unsigned)d2 << 4) + 8);
            cs_wr16(0x1339, ax);
            FUNC_01417(dx);
            goto L139F;
        }
    }
    dx = cs_rd16(0x1337);
L1381:
    cs_wr16(0x1337, 0);
    cs_wr16(0x1339, 0);
    cs_wr16(0x133b, 0);
L1396:
    /* the original loads DS from CS:0x133d before the call */
    (void)FUNC_017CE(0, dx);
    return;
L139F:
    (void)FUNC_017CE(0, dx);
}

/* ------------------------------------------------------------------ */
/* 0x13a6 - merge the EMS-heap block at DX into its neighbours:       */
/*   detach its link, fold it into the following free block (or the    */
/*   previous one) and repair the boundary links.                      */
/* ------------------------------------------------------------------ */
void FUNC_013A6(u16 dx) {
    u16 es = mom_rd16(((unsigned)dx << 4) + 2);
    mom_wr16(((unsigned)dx << 4) + 2, 0);
    mom_wr16(((unsigned)dx << 4) + 8, es);
    if (dx != cs_rd16(0x1337) && mom_rd16(((unsigned)es << 4) + 2) == 0) {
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
        FUNC_01440(es);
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

/* ------------------------------------------------------------------ */
/* 0x40da - find the first file matching `pattern` and return the     */
/*   DTA date/time words (+0x16/+0x18) as DX:AX.  Unlike 0x4072 it     */
/*   does not test the search result.                                   */
/* ------------------------------------------------------------------ */
u32 FUNC_040DA(u16 pattern) {
    u16 dta_seg, dta_off;
    u16 lo, hi;
    FUNC_1426E();
    dos_get_dta_shim(&dta_seg, &dta_off);
    dta_off = (u16)(dta_off + 0x16);
    (void)dos_findfirst_shim(pattern);
    lo = FUNC_04719(dta_seg, dta_off);
    hi = FUNC_04719(dta_seg, (u16)(dta_off + 2));
    FUNC_14286();
    return ((u32)hi << 16) | lo;
}

/* ------------------------------------------------------------------ */
/* 0x4ac3 - mark a structure busy: read the word at seg:8 (dead) and   */
/*   set the word at seg:0xa to 1.  Returns 1 (AX left by the poke).   */
/* ------------------------------------------------------------------ */
u16 FUNC_04AC3(u16 seg) {
    (void)FUNC_04719(seg, 8);
    FUNC_04759(seg, 0xa, 1);
    return 1;
}

/* ------------------------------------------------------------------ */
/* 0x3eee - load resource entry 0x19 into 0x85b0 (4 elements of 10
 *   bytes) and register four regions from it.                         */
/* ------------------------------------------------------------------ */
void FUNC_03EEE(void) {
    (void)FUNC_0591B(0x28db, 0x19, 0x85b0, 0, 4, 0xa);
    FUNC_15E72(0x85b0, 4);
}

/* ------------------------------------------------------------------ */
/* 0x167a - split the EMS block at BX: the tail block at BX+AX gets    */
/*   size CX-AX and links back to BX; when BX is the last block the    */
/*   whole size is handed back instead.  Register arguments, AX=4 on   */
/*   return (DX carries the block).                                    */
/* ------------------------------------------------------------------ */
u16 FUNC_0167A(u16 bx, u16 ax, u16 cx) {
    u16 di, dx;
    if (bx == cs_rd16(0x1339)) {
        mom_wr16((unsigned)bx << 4, ax);
        bx = (u16)(bx + ax);
        (void)FUNC_017CE(0, bx);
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
    FUNC_01477(ax, di);
    return 4;
}

/* ------------------------------------------------------------------ */
/* 0x15fe - finish a split EMS block: allocate CX:AX paragraphs through */
/*   0x1581, then move the block at BX (header included) to the new     */
/*   segment in 0x1000-paragraph chunks and release the old one via     */
/*   0x1477.  Register interface; returns AX (block) or 4.             */
/* ------------------------------------------------------------------ */
u16 FUNC_015FE(u16 bx) {
    u32 r = FUNC_01581(cs_rd16(0x1341), cs_rd16(0x133f));
    u16 ax = (u16)r, dx = (u16)(r >> 16);
    u16 ds_seg, es_seg, size, si, di, cx;
    if (dx == 0) return ax;
    ds_seg = bx;
    es_seg = dx;
    size = (u16)(mom_rd16((unsigned)ds_seg << 4) - 1);
    di = 4; si = 4; cx = 6;
    while (cx--) {
        mom_wr16(((unsigned)es_seg << 4) + di, mom_rd16(((unsigned)ds_seg << 4) + si));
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
                mom_wr16(((unsigned)es_seg << 4) + di, mom_rd16(((unsigned)ds_seg << 4) + si));
                di += 2; si += 2;
            }
            size = (u16)(size - 0x1000);
            if (size == 0 || (s16)size < 0) break;
            es_seg = (u16)(es_seg + 0x1000);
            ds_seg = (u16)(ds_seg + 0x1000);
        }
    }
    FUNC_01477(0, bx);
    return 4;
}

/* ------------------------------------------------------------------ */
/* 0x16de - EMS-heap request front end: remember the segment at        */
/*   CS:0x133D and the requested size at CS:0x133F/0x1341, then        */
/*   allocate (0x1581), split (0x167A), merge (0x15FE) or shrink as     */
/*   the block header's size requires.  Returns DX:AX.                  */
/* ------------------------------------------------------------------ */
u32 FUNC_016DE(u16 a6, u16 bx, u16 ax, u16 dx) {
    cs_wr16(0x133d, (u16)(DS_BASE >> 4));
    cs_wr16(0x133f, dx);
    cs_wr16(0x1341, ax);
    (void)a6;
    if (bx == 0)
        return FUNC_01581(ax, dx);
    if (((ax | dx) == 0)) {
        FUNC_01477(bx, ax);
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
            u16 r = FUNC_015FE(bx);
            return ((u32)bx << 16) | r;
        }
        if (have > ax) {
            u16 r = FUNC_0167A(bx, ax, have);
            return ((u32)bx << 16) | r;
        }
    }
    return ((u32)bx << 16) | 4;
}

/* ------------------------------------------------------------------ */
/* 0x6a35 - wrapper: 0x6A80 with an extra zero argument at position 3.  */
/* ------------------------------------------------------------------ */
u16 FUNC_06A35(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12) {
    return FUNC_06A80(a6, a8, 0, aA, aC, aE, a10, a12);
}

/* 0x6a5a - wrapper: 0x6A80 with an extra one argument at position 3. */
u16 FUNC_06A5A(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10, u16 a12) {
    return FUNC_06A80(a6, a8, 1, aA, aC, aE, a10, a12);
}

/* ------------------------------------------------------------------ */
/* 0x116be - wrapper: draw with 0x11711 (first arg 0, last si-1).       */
/* ------------------------------------------------------------------ */
u16 FUNC_116BE(u16 a6, u16 a8, u16 aA) {
    return FUNC_11711(a6, a8, aA, 0, (u16)(aA - 1));
}

/* ------------------------------------------------------------------ */
/* 0x116de - wrapper: clamp the negative aC and the too-large aE, then  */
/*   forward to 0x11711.                                               */
/* ------------------------------------------------------------------ */
u16 FUNC_116DE(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE) {
    u16 si = aA, di = aC;
    if ((s16)di < 0) di = 0;
    if ((s16)aE >= (s16)si) aE = (u16)(si - 1);
    return FUNC_11711(a6, a8, si, di, aE);
}

/* ------------------------------------------------------------------ */
/* 0x1a027 - wrapper: 0x1A058 with a zero in the tenth argument slot.   */
/* ------------------------------------------------------------------ */
u16 FUNC_1A027(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE, u16 a10,
               u16 a12, u16 a14, u16 a16, u16 a18, u16 a1A) {
    return FUNC_1A058(a6, a8, aA, aC, aE, a10, a12, a14, a16, 0, a18, a1A);
}

/* [bp-2] attribute word in 0xa78 */
#define SCR_ATTR 0xbbf2u

/* ------------------------------------------------------------------ */
/* 0xa78 - find the first unused temporary file name: bump the counter */
/*   (by 2 at 0xffff), build "<prefix><n>.$$$" at the counter address  */
/*   and retry while the file exists.  Returns the name pointer.        */
/* ------------------------------------------------------------------ */
u16 FUNC_00A78(u16 prefix, u16 counter_ptr) {
    u16 si = prefix, di = counter_ptr;
    for (;;) {
        u16 step = (mom_rd16(di) == 0xffff) ? 2 : 1;
        mom_wr16(di, (u16)(mom_rd16(di) + step));
        si = FUNC_00A39(mom_rd16(di), si, di);
        if (FUNC_004A9(si, SCR_ATTR) == 0) continue;
        return si;
    }
}

/* ------------------------------------------------------------------ */
/* 0x2dab3 - read 0x15 bytes into 0x85b0.  The original first calls a  */
/*   stack-patching entry at 0xefb (inside 0xedf, see interior.h) that */
/*   restores registers, then falls into the 0xaf3 read with the      */
/*   caller's first argument as the handle.                             */
/* ------------------------------------------------------------------ */
void FUNC_2DAB3(u16 handle) {
    (void)FUNC_00AF3(handle, 0x85b0, 0x15);
}

/* ------------------------------------------------------------------ */
/* 0x2dccf - prepare and run the WIZARDS.EXE child:                    */
/*   0x2dcd7 enters the overlay panel loop OVR_044D9 (near call with a  */
/*   pushed CS; the overlay is mapped after the main image and is not   */
/*   part of the main-image reconstruction), then the FILE slots are    */
/*   closed (0x1dc4), the handle is probed for EOF (0x1e16 shared        */
/*   entry), the EMS reservation is adjusted when the value is not 8    */
/*   (0x180d shared tail), and the environment block for the child is   */
/*   built from the strings at 0x303e ("WIZARDS.EXE") / 0x304a           */
/*   ("JENNY") / 0x3049 ("").                                           */
/* ------------------------------------------------------------------ */
void FUNC_2DCCF(u16 si) {
    FUNC_01DC4();
    (void)FUNC_01E16(NRD16(0xa5de));
    if (si != 8)
        (void)FUNC_0180D(si, 8);
    {
        u16 raw = 0;
        (void)build_environment_block(0x303e, 0x304a, &raw);
    }
}

/* ------------------------------------------------------------------ */
/* 0x56c - exit chain: run the registered far callbacks (table at     */
/*   DS:0xa910, count DS:0x4f7a) in reverse, process the 0x52ac record  */
/*   table, call the pre-exit hook at DS:0x507e, restore the interrupt  */
/*   vectors (0x1f3) and verify the data-segment checksum (0x176).     */
/*   When a == 0: flush stdio (DS:0x5082/0x5086) when b == 0 and        */
/*   terminate with the status through 0x19e.                          */
/*   The original returns AX of the last call; the model returns 0.    */
/* ------------------------------------------------------------------ */
u32 FUNC_0056C(u16 a, u16 b, u16 c) {
    stub_56c_args[0] = a; stub_56c_args[1] = b; stub_56c_args[2] = c;
    stub_56c_calls++;
    if (b == 0) {
        while (NRD16(0x4f7a) != 0) {
            u16 n = (u16)(NRD16(0x4f7a) - 1);
            NWR16(0x4f7a, n);
            driver_entry_call(NRD16((u16)(0xa912 + 4 * n)),
                              NRD16((u16)(0xa910 + 4 * n)));
        }
        FUNC_00163();
        driver_entry_call(NRD16(0x5080), NRD16(0x507e));
    }
    FUNC_001F3();
    FUNC_00176();
    if (a == 0) {
        if (b == 0) {
            driver_entry_call(NRD16(0x5084), NRD16(0x5082));
            driver_entry_call(NRD16(0x5088), NRD16(0x5086));
        }
        FUNC_0019E(c);
    }
    return 0;
}

/* ------------------------------------------------------------------ */
/* 0x4821 - fatal error with a numeric detail: copy the prefix string  */
/*   0x3d56, format the value in decimal at 0x94f4, append it and the  */
/*   suffix 0x3d74, then abort through 0x4365.                          */
/* ------------------------------------------------------------------ */
u16 stub_4821_arg, stub_4821_calls;
void FUNC_04821(u16 v) {
    stub_4821_arg = v;
    stub_4821_calls++;
    (void)FUNC_02F79(0x9490, 0x3d56);
    (void)FUNC_02612((s16)v, 0x94f4, 10);
    (void)FUNC_02F40(0x9490, 0x94f4);
    (void)FUNC_02F40(0x9490, 0x3d74);
    fatal_error(0x9490);
}

/* ------------------------------------------------------------------ */
/* 0xe525 - redraw the current video page: with an active region       */
/*   (0x13fdc != 0) copy the page with cursor refresh (0xe547),         */
/*   otherwise plain page copy (0xe60d).                                */
/* ------------------------------------------------------------------ */
void FUNC_0E525(void) {
    if (FUNC_13FDC() != 0) FUNC_0E547();
    else FUNC_0E60D();
}
