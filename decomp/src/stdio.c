/* Borland C RTL stdio pieces (0x2463, 0x248c, 0x24fa).
 *
 * FILE layout (16-byte entries in this codebase, table at DS:0x508a):
 *   +0x00 word  cnt      (buffered bytes remaining)
 *   +0x02 word  flags
 *   +0x04 byte  fd
 *   +0x06 word  bufsize
 *   +0x08 word  bufbase  (near pointer)
 *   +0x0a word  curptr   (near pointer)
 *
 * Confidence: medium-high for structure/flags; low for exact I/O semantics
 * because 0x2B71/0x1E16/0x1F0E remain shims.
 */
#include "mom.h"

/* 0x1f8f - flush all open FILEs in the 0x508a table. */
static u16 FUNC_01F0E_real(u16 fp);
u16 FUNC_01F8F(void) {
    u16 n = 0;
    u16 i = NRD16(0x51ca);
    u16 si = 0x508a;
    while (i--) {
        if (NRD16((u16)(si + 2)) & 0x0003) {
            (void)FUNC_01F0E_real(si);
            n++;
        }
        si = (u16)(si + 0x10);
    }
    return n;
}
/* 0x314f - low-level DOS write (INT 21h AH=40h). */
u16 FUNC_0314F(u16 handle, u16 buf, u16 count) {
    u16 w;
    if (handle >= NRD16(0x51ca)) { (void)FUNC_00781(6); return 0xffff; }
    if (NRD16((u16)(0x51cc + handle * 2)) & 0x0001) {
        (void)FUNC_00781(5);
        return 0xffff;
    }
    w = dos_handle_write(handle, buf, count);
    NWR16((u16)(0x51cc + handle * 2), (u16)(NRD16((u16)(0x51cc + handle * 2)) | 0x1000));
    return w;
}

/* 0x3041 - write() with text-mode LF->CRLF translation.
 * args: (handle, buf, count)
 */
static u16 FUNC_03041_real(u16 handle, u16 buf, u16 count) {
    if (handle >= NRD16(0x51ca)) { (void)FUNC_00781(6); return 0xffff; }
    if ((u16)(count + 1) < 2) return 0;
    if (NRD16((u16)(0x51cc + handle * 2)) & 0x0800) {
        (void)FUNC_00A10(handle, 0, 0, 2); /* seek end */
    }
    if (!(NRD16((u16)(0x51cc + handle * 2)) & 0x4000)) {
        return FUNC_0314F(handle, buf, count);
    }
    /* text mode: expand LF to CRLF into 0x80-byte temp (emulated scratch). */
    NWR16((u16)(0x51cc + handle * 2), (u16)(NRD16((u16)(0x51cc + handle * 2)) & 0xfdff));
    {
        u16 src = buf;
        u16 left = count;
        u16 tmp = 0xb600; /* scratch near buffer in emulated memory */
        u16 ti = 0;
        while (left != 0) {
            u8 ch;
            left--;
            ch = NRD8(src++);
            if (ch == 0x0a) { NWR8(tmp + ti, 0x0d); ti++; }
            NWR8(tmp + ti, ch); ti++;
            if (ti >= 0x80) {
                u16 w = FUNC_0314F(handle, tmp, ti);
                if (w != ti) {
                    if (w == 0xffff) return 0xffff;
                    return (u16)(count - left + (w < ti ? 0 : 0));
                }
                ti = 0;
            }
        }
        if (ti != 0) {
            u16 w = FUNC_0314F(handle, tmp, ti);
            if (w != ti) {
                if (w == 0xffff) return 0xffff;
            }
        }
        return count;
    }
}
u16 FUNC_03041(u16 fd, u16 buf, u16 count) { return FUNC_03041_real(fd, buf, count); }

/* 0x1f0e - flush/seek-reset one FILE (or all when fp==0). */
static u16 FUNC_01F0E_real(u16 fp) {
    if (fp == 0) {
        FUNC_01F8F();
        return 0;
    }
    if (NRD16((u16)(fp + 0x0e)) != fp) return 0xffff;
    if ((s16)NRD16(fp) >= 0) {
        /* not in read-buffered-negative mode */
        if (!(NRD16((u16)(fp + 2)) & 0x0008)) {
            if (NRD16((u16)(fp + 0x0a)) != (u16)(fp + 5)) return 0;
        }
        NWR16(fp, 0);
        if (NRD16((u16)(fp + 0x0a)) != (u16)(fp + 5)) return 0;
        NWR16((u16)(fp + 0x0a), NRD16((u16)(fp + 8)));
        return 0;
    } else {
        /* buffered dirty/read state: write back */
        u16 si = (u16)(NRD16((u16)(fp + 6)) + NRD16(fp) + 1);
        NWR16(fp, (u16)(NRD16(fp) - si));
        {
            u16 base = NRD16((u16)(fp + 8));
            u16 fd = (u16)NRD8((u16)(fp + 4));
            u16 w = FUNC_03041(fd, base, si);
            NWR16((u16)(fp + 0x0a), base);
            if (w == si) return 0;
            if (NRD16((u16)(fp + 2)) & 0x0200) return 0;
            NWR16((u16)(fp + 2), (u16)(NRD16((u16)(fp + 2)) | 0x0010));
            return 0xffff;
        }
    }
}

/* wrapper name used by 02463/024FA paths */
u16 FUNC_01F0E(u16 fp) { return FUNC_01F0E_real(fp); }
/* 0x00af3 - low-level DOS read (INT 21h AH=3F). */
u16 FUNC_00AF3(u16 handle, u16 buf, u16 count) {
    if (handle >= NRD16(0x51ca)) { (void)FUNC_00781(6); return 0xffff; }
    if (NRD16((u16)(0x51cc + handle * 2)) & 0x0002) {
        (void)FUNC_00781(5);
        return 0xffff;
    }
    return dos_handle_read(handle, buf, count);
}

/* 0x2b71 - read() with CRLF/^Z translation when handle is text-mode.
 * args: (handle, buf, count)
 * Returns bytes placed in buf (after translation), 0 on EOF/none, 0xFFFF on error.
 */
static u16 FUNC_02B71_real(u16 handle, u16 buf, u16 count) {
    u16 r;
    if (handle >= NRD16(0x51ca)) { FUNC_00781(6); return 0xffff; }
    if ((s16)(count + 1) < 2) return 0; /* count == 0 or 0xFFFF */
    if (NRD16((u16)(0x51cc + handle * 2)) & 0x0200) return 0;

    r = FUNC_00AF3(handle, buf, count);
    if ((u16)(r + 1) < 2) {
        /* 0 or 0xFFFF */
        if (!(NRD16((u16)(0x51cc + handle * 2)) & 0x4000)) return r;
        return r;
    }
    if (!(NRD16((u16)(0x51cc + handle * 2)) & 0x4000)) return r;

    /* text mode: translate CRLF -> LF, ^Z -> EOF */
    {
        u16 si = buf;
        u16 di = buf;
        u16 bx = buf;
        u16 cx = r;
        while (cx--) {
            u8 al = NRD8(si++);
            if (al == 0x1a) {
                /* ^Z: seek back and mark EOF */
                s16 back = (s16)(0 - (s16)(cx + 1));
                (void)FUNC_00A10(handle, (u16)back, (back < 0) ? 0xffff : 0, 1);
                NWR16((u16)(0x51cc + handle * 2), (u16)(NRD16((u16)(0x51cc + handle * 2)) | 0x0200));
                break;
            }
            if (al == 0x0d) {
                if (cx == 0) {
                    /* CR was last in buffer: real code reads 1 more byte into
                     * a stack temp then stores it. Shim: skip CR. */
                    continue;
                }
                /* skip CR; next char (normally LF) will be stored */
                continue;
            }
            NWR8(di++, al);
        }
        if (di == bx) {
            /* nothing produced, retry (jmp 0x2ba7) - avoid infinite loop in shim */
            return 0;
        }
        return (u16)(di - bx);
    }
}

u16 FUNC_02B71(u16 fd, u16 buf, u16 count) { return FUNC_02B71_real(fd, buf, count); }
/* 0x1e16 - EOF/seek probe for a DOS handle.
 * Returns 1 when at EOF / special flag set, 0 when not at EOF, calls
 * error handler on invalid handle / DOS error.
 * Host shim: no real INT 21h ioctl/seek, so returns 0. */
u16 FUNC_01E16(u16 fd) {
    if (fd >= NRD16(0x51ca)) { (void)FUNC_00781(6); return 0; }
    if (NRD16((u16)(0x51cc + fd * 2)) & 0x0200) return 1;
    /* Real code: ioctl 4400h; if char dev return 0; else lseek(cur), lseek(end),
     * lseek(set,cur), compare positions. */
    (void)fd;
    return 0;
}

/* 0x2463 - flush/check all FILE entries (20 entries at 0x508a). */
void FUNC_02463(void) {
    u16 i = 20;
    u16 si = 0x508a;
    while (i--) {
        u16 flags = NRD16((u16)(si + 2));
        if ((flags & 0x0300) == 0x0300) {
            FUNC_01F0E(si);
        }
        si = (u16)(si + 0x10);
    }
}

/* 0x248c - refill one FILE buffer. returns 0 on success, 0xFFFF on EOF/error. */
u16 FUNC_0248C(u16 fp) {
    u16 flags = NRD16((u16)(fp + 2));
    u16 count;
    if (flags & 0x0200) {
        FUNC_02463();
    }
    /* reset ptr to base, read bufsize bytes */
    NWR16((u16)(fp + 0x0a), NRD16((u16)(fp + 8)));
    count = FUNC_02B71((u16)NRD8((u16)(fp + 4)), NRD16((u16)(fp + 8)), NRD16((u16)(fp + 6)));
    NWR16(fp, count); /* cnt */
    if ((s16)count > 0) {
        NWR16((u16)(fp + 2), (u16)(NRD16((u16)(fp + 2)) & 0xffdf)); /* clear EOF */
        return 0;
    }
    if (count == 0) {
        u16 f = NRD16((u16)(fp + 2));
        f = (u16)((f & 0xfe7f) | 0x0020); /* clear 0x180 bits, set EOF */
        NWR16((u16)(fp + 2), f);
        return 0xffff;
    }
    /* error */
    NWR16(fp, 0);
    NWR16((u16)(fp + 2), (u16)(NRD16((u16)(fp + 2)) | 0x0010));
    return 0xffff;
}

/* 0x24fa - buffered getc. */
u16 FUNC_024FA(u16 fp) {
    u16 flags;
    if (fp == 0) return 0xffff;

    /* fast path: buffered byte available */
    if ((s16)NRD16(fp) > 0) {
        u16 ptr;
        NWR16(fp, (u16)(NRD16(fp) - 1));
        ptr = NRD16((u16)(fp + 0x0a));
        NWR16((u16)(fp + 0x0a), (u16)(ptr + 1));
        return (u16)NRD8(ptr);
    }

    flags = NRD16((u16)(fp + 2));
    if ((s16)NRD16(fp) < 0) goto unbuffered_or_err;
    if (flags & 0x0110) goto ret_eoferr;
    if (!(flags & 0x0001)) goto ret_eoferr;

    /* readable */
    NWR16((u16)(fp + 2), (u16)(flags | 0x0080));
    flags = NRD16((u16)(fp + 2));
    if (NRD16((u16)(fp + 6)) != 0) {
        /* buffered file: refill */
        if (FUNC_0248C(fp) == 0) {
            /* retry - consume one byte */
            u16 ptr;
            NWR16(fp, (u16)(NRD16(fp) - 1));
            ptr = NRD16((u16)(fp + 0x0a));
            NWR16((u16)(fp + 0x0a), (u16)(ptr + 1));
            return (u16)NRD8(ptr);
        }
        return 0xffff;
    }

unbuffered_or_err:
    /* unbuffered / special path */
    flags = NRD16((u16)(fp + 2));
    if (flags & 0x0200) {
        FUNC_02463();
    }
    {
        /* read 1 byte into scratch DS:0xaa46 */
        u16 r = FUNC_02B71((u16)NRD8((u16)(fp + 4)), 0xaa46, 1);
        if (r != 0) {
            /* got something / or error per original control flow */
            if (NRD8(0xaa46) == 0x0d && (NRD16((u16)(fp + 2)) & 0x0040))
                goto unbuffered_or_err; /* CR in text mode: skip */
            /* clear some flags, return byte */
            NWR16((u16)(fp + 2), (u16)(NRD16((u16)(fp + 2)) & 0xffdf));
            return (u16)NRD8(0xaa46);
        }
        /* r == 0: check isatty/eof */
        u16 is = FUNC_01E16((u16)NRD8((u16)(fp + 4)));
        if (is == 1) {
            u16 f = NRD16((u16)(fp + 2));
            f = (u16)((f & 0xfe7f) | 0x0020);
            NWR16((u16)(fp + 2), f);
            return 0xffff;
        } else {
            NWR16((u16)(fp + 2), (u16)(NRD16((u16)(fp + 2)) | 0x0010));
            return 0xffff;
        }
    }

ret_eoferr:
    return 0xffff;
}

/* 0x8b3 - getc from stream struct (fast path) else call FUNC_024E5. */
u16 stream_getc(u16 ptr) {
    s16 count = (s16)NRD16(ptr);
    count--;
    NWR16(ptr, (u16)count);
    if (count >= 0) {
        u16 p = NRD16((u16)(ptr + 0x0a));
        NWR16((u16)(ptr + 0x0a), (u16)(p + 1));
        return NRD8(p);
    }
    return FUNC_024E5(ptr);
}

/* ------------------------------------------------------------------ */
/* 0x1da6 - close a DOS handle (INT 21h AH=3eh) and clear its table    */
/*   entry; on error routes AX through 0x781.                           */
/* ------------------------------------------------------------------ */
u16 FUNC_01DA6(u16 fd) {
    u16 r = dos_close_shim(fd);
    if (r == 0) {
        NWR16((u16)(0x51cc + fd * 2), 0);
        return 0;
    }
    return FUNC_00781((s16)r);
}

/* ------------------------------------------------------------------ */
/* 0x1d7e - validate a FILE-table handle, clear it and close it        */
/* ------------------------------------------------------------------ */
u16 FUNC_01D7E(u16 fd) {
    if (fd >= NRD16(0x51ca))
        return FUNC_00781(6);
    NWR16((u16)(0x51cc + fd * 2), 0);
    return FUNC_01DA6(fd);
}

/* ------------------------------------------------------------------ */
/* 0x1e8d - fclose(fp): flush pending output, free the buffer, close  */
/*   the handle, clear the FILE and delete an attached temp file.      */
/*   Returns 0 on success, 0xffff for an invalid/foreign FILE.         */
/* ------------------------------------------------------------------ */
u16 file_close(u16 fp) {
    u16 result = 0xffff;
    if (fp == 0) return result;
    if (NRD16((u16)(fp + 0x0e)) != fp) return result;
    if (NRD16((u16)(fp + 6)) != 0) {
        if ((s16)NRD16(fp) < 0) {
            if (FUNC_01F0E(fp) != 0) return result;
        }
        if (NRD16((u16)(fp + 2)) & 4)
            heap_free(NRD16((u16)(fp + 8)));
    }
    if ((s8)NRD8((u16)(fp + 4)) >= 0)
        result = FUNC_01D7E((u16)(s16)(s8)NRD8((u16)(fp + 4)));
    NWR16((u16)(fp + 2), 0);
    NWR16((u16)(fp + 6), 0);
    NWR16(fp, 0);
    NWR8((u16)(fp + 4), 0xff);
    if (NRD16((u16)(fp + 0xc)) != 0) {
        u16 name = FUNC_00A39(NRD16((u16)(fp + 0xc)), 0, 0);
        (void)FUNC_00EC9(name);
        NWR16((u16)(fp + 0xc), 0);
    }
    return result;
}

/* ------------------------------------------------------------------ */
/* 0x2881 - fputc(ch, fp)                                              */
/*   Write mode is level < -1 (negative buffer count): append into     */
/*   curp and bump level.  Otherwise validate the writable flags, mark */
/*   the FILE dirty (0x100) and either start a buffered write or go    */
/*   unbuffered (seek-end when the handle is in append mode, emit CR   */
/*   before LF in text mode, write via 0x314f).  Returns the char or    */
/*   0xffff on error.                                                  */
/* ------------------------------------------------------------------ */
u16 file_putc(u16 ch, u16 fp) {
    NWR8(0xaa48, (u8)ch);

    if ((s16)NRD16(fp) < -1) {
        NWR16(fp, (u16)(NRD16(fp) + 1));
        {
            u16 p = NRD16((u16)(fp + 0x0a));
            NWR16((u16)(fp + 0x0a), (u16)(p + 1));
            NWR8(p, (u8)ch);
        }
        if (!(NRD16((u16)(fp + 2)) & 8)) goto ret_ch;
        if (NRD8(0xaa48) != 0x0a && NRD8(0xaa48) != 0x0d) goto ret_ch;
        if (FUNC_01F0E(fp) == 0) goto ret_ch;
        return 0xffff;
    }

    if ((NRD16((u16)(fp + 2)) & 0x90) || !(NRD16((u16)(fp + 2)) & 2))
        goto err_flag;
    NWR16((u16)(fp + 2), (u16)(NRD16((u16)(fp + 2)) | 0x100));

    if (NRD16((u16)(fp + 6)) != 0) {
        if (NRD16(fp) != 0) {
            if (FUNC_01F0E(fp) != 0) return 0xffff;
        }
        NWR16(fp, (u16)-(s16)NRD16((u16)(fp + 6)));   /* level = -bufsize */
        {
            u16 p = NRD16((u16)(fp + 0x0a));
            NWR16((u16)(fp + 0x0a), (u16)(p + 1));
            NWR8(p, (u8)ch);
        }
        if (!(NRD16((u16)(fp + 2)) & 8)) goto ret_ch;
        if (NRD8(0xaa48) != 0x0a && NRD8(0xaa48) != 0x0d) goto ret_ch;
        if (FUNC_01F0E(fp) == 0) goto ret_ch;
        return 0xffff;
    }

    /* unbuffered */
    {
        u16 fd = (u16)(s16)(s8)NRD8((u16)(fp + 4));
        if (NRD16((u16)(0x51cc + (u16)(fd * 2))) & 0x800)
            (void)FUNC_00A10(fd, 0, 0, 2);            /* seek end */
        if (NRD8(0xaa48) == 0x0a && !(NRD16((u16)(fp + 2)) & 0x40)) {
            if (FUNC_0314F(fd, 0x528a, 1) != 1) goto write_error;  /* CR */
        }
        if (FUNC_0314F(fd, 0xaa48, 1) == 1) goto ret_ch;
    }

write_error:
    if (NRD16((u16)(fp + 2)) & 0x200) goto ret_ch;
err_flag:
    NWR16((u16)(fp + 2), (u16)(NRD16((u16)(fp + 2)) | 0x10));
    return 0xffff;
ret_ch:
    return (u16)NRD8(0xaa48);
}

/* ------------------------------------------------------------------ */
/* 0x2868 - putc slow path: undo the optimistic level bump and call    */
/*   the full fputc.                                                   */
/* ------------------------------------------------------------------ */
u16 FUNC_02868(u16 ch, u16 fp) {
    NWR16(fp, (u16)(NRD16(fp) - 1));
    return file_putc(ch, fp);
}

/* ------------------------------------------------------------------ */
/* 0x08f3 - putc fast path for a given FILE: bump level, store the    */
/*   char directly while the write buffer has room, else slow path.    */
/* ------------------------------------------------------------------ */
u16 FUNC_008F3(u16 ch, u16 fp) {
    u16 level = (u16)(NRD16(fp) + 1);
    NWR16(fp, level);
    if ((s16)level < 0) {
        u16 p = NRD16((u16)(fp + 0x0a));
        NWR16((u16)(fp + 0x0a), (u16)(p + 1));
        NWR8(p, (u8)ch);
        return (u16)(u8)ch;
    }
    return FUNC_02868(ch, fp);
}

/* ------------------------------------------------------------------ */
/* 0x091b - putc fast path for the stdout FILE at DS:0x509a           */
/* ------------------------------------------------------------------ */
u16 FUNC_0091B(u16 ch) {
    u16 level = (u16)(NRD16(0x509a) + 1);
    NWR16(0x509a, level);
    if ((s16)level < 0) {
        u16 p = NRD16(0x50a4);
        NWR16(0x50a4, (u16)(p + 1));
        NWR8(p, (u8)ch);
        return (u16)(u8)ch;
    }
    return FUNC_02868(ch, 0x509a);
}

/* 0x2c3f - freopen: validate the FILE, flush it, release an owned buffer,
 * reset the flags/counters and attach the caller buffer (or allocate one
 * of `size` bytes) according to the mode (0 read, 1 write, 2 bare).
 * Returns 0 or 0xffff. */
u16 FUNC_02C3F(u16 fp, u16 buf, u16 mode, u16 size) {
    if (NRD16(fp + 0xe) != fp || mode > 2 || size > 0x7fff)
        return 0xffff;
    if (NRD16(0x528e) == 0 && fp == 0x509a) NWR16(0x528e, 1);
    else if (NRD16(0x528c) == 0 && fp == 0x508a) NWR16(0x528c, 1);
    if (NRD16(fp) != 0)
        (void)FUNC_022E8(fp, 0, 0, 1);
    if (NRD16(fp + 2) & 4)
        FUNC_01956(NRD16(fp + 8));
    NWR16(fp + 2, (u16)(NRD16(fp + 2) & 0xfff3));
    NWR16(fp + 6, 0);
    NWR16(fp + 8, (u16)(fp + 5));
    NWR16(fp + 0xa, (u16)(fp + 5));
    if (mode == 2) return 0;
    if (size == 0) return 0;
    NWR16(0x5080, 0);
    NWR16(0x507e, 0x31b1);
    if (buf == 0) {
        buf = FUNC_01A25(size);
        if (buf == 0) return 0xffff;
        NWR16(fp + 2, (u16)(NRD16(fp + 2) | 4));
    }
    NWR16(fp + 0xa, buf);
    NWR16(fp + 8, buf);
    NWR16(fp + 6, size);
    if (mode == 1) NWR16(fp + 2, (u16)(NRD16(fp + 2) | 8));
    return 0;
}

/* 0x2350 - ftell: current file position.  For a buffered FILE the count of
 * unread characters (0x228B) is added to or subtracted from the handle
 * position, depending on the sign of the buffer count.  A handle flagged
 * 0x800 in DS:51cc[] is handled by seeking to the end and back. */
u32 FUNC_02350(u16 fp) {
    u16 h = NRD8(fp + 4);
    u32 pos = FUNC_00A10(h, 0, 0, 1);
    if (pos == 0xffffffffUL) return pos;
    if ((s16)NRD16(fp) < 0) {
        if (NRD16((u16)(0x51cc + (h << 1))) & 0x800) {
            u32 end = FUNC_00A10(h, 0, 0, 2);
            if (end == 0xffffffffUL) return end;
            if (FUNC_00A10(h, (u16)pos, (u16)(pos >> 16), 0) == 0xffffffffUL)
                return 0xffffffffUL;
            return end;
        } else {
            s32 n = (s16)FUNC_0228B(fp);
            return (u32)((s32)pos + n);
        }
    } else {
        s32 n = (s16)FUNC_0228B(fp);
        return (u32)((s32)pos - n);
    }
}

/* 0x2169 - buffered FILE read core (returns the number of bytes left
 * unread).  Args: fp, count, buf.
 *   The outer loop tops `count` up by one, drains the FILE buffer through
 *   the buffered getc path, and switches to direct DOS reads (0xaf3) in
 *   buffer-sized chunks once the buffer is empty and more is wanted.
 *   A short read or EOF sets flag 0x20 and stops. */
u16 FUNC_02169(u16 fp, u16 count, u16 buf) {
    u16 si = 0, di, bx, ax, dx = 0;

    /* A null FILE would spin forever on the garbage in DS:0..; the model
     * reports EOF instead (the original never receives a null FILE). */
    if (fp == 0) return count;

    for (;;) {
        if (count == 0) break;
        count = (u16)(count + 1);
        bx = fp;
        ax = NRD16(bx + 6);
        if (ax <= count) ax = NRD16(fp + 6);
        else ax = count;
        di = ax;
        bx = fp;
        if ((NRD16(bx + 2) & 0x40) == 0) goto getc_dec;
        if (NRD16(bx + 6) == 0) goto getc_dec;
        if (NRD16(bx + 6) >= count) goto getc_dec;
        if (NRD16(bx) != 0) goto getc_dec;
        count = (u16)(count - 1);
        di = 0;
        for (;;) {
            bx = fp;
            ax = NRD16(bx + 6);
            if (ax > count) break;
            di = (u16)(di + ax);
            count = (u16)(count - ax);
        }
        {
            u16 r = FUNC_00AF3((u16)(s16)(s8)NRD8(bx + 4), buf, di);
            dx = r;
            buf = (u16)(buf + dx);
            if (dx != di) {
                count = (u16)(count + di - dx);
                NWR16((u16)(bx + 2), (u16)(NRD16(bx + 2) | 0x20));
                return count;
            }
        }
        continue;                      /* back to the outer condition */

    getc_dec:
        count = (u16)(count - 1);
        if (count == 0) goto check_eof;
        di = (u16)(di - 1);
        if (di == 0) goto check_eof;
        bx = fp;
        NWR16(bx, (u16)(NRD16(bx) - 1));
        if ((s16)NRD16(bx) < 0) {
            ax = FUNC_024E5(fp);
        } else {
            si = NRD16(bx + 0xa);
            NWR16((u16)(bx + 0xa), (u16)(NRD16(bx + 0xa) + 1));
            ax = NRD8(si);
        }
        dx = ax;
        if (ax == 0xffff) goto check_eof;
        NWR8(buf, (u8)dx);
        buf = (u16)(buf + 1);
        goto getc_dec;

    check_eof:
        if (dx == 0xffff) {
            NWR16((u16)(fp + 2), (u16)(NRD16(fp + 2) | 0x20));
            return count;
        }
    }
    return count;
}


/* 0x1dc4 - close every open FILE slot from index 5 up to the table
 * count DS:0x51ca (16-byte entries at 0x508a).  Returns the number of
 * closed slots, or 0xffff if a close failed (the 0xd8f1 marker).
 */
u16 FUNC_01DC4(void) {
    u16 idx = 5;
    u16 si = 0x50da;                   /* 0x508a + 5*0x10 */
    u16 di = 0;
    while (idx < NRD16(0x51ca)) {
        if ((s8)NRD8((u16)(si + 4)) >= 0) {
            if (file_close(si) != 0) di = 0xd8f1;
            else di++;
        }
        si = (u16)(si + 0x10);
        idx++;
    }
    return ((s16)di < 0) ? 0xffff : di;
}

/* 0x29c9 - fwrite(fp, count, ptr) (near function, ret 6).
 *   Line-buffered files go through 0x2881 one byte at a time.
 *   Unbuffered files with a buffer size use a direct DOS write (0x314f),
 *   flushing first when the request exceeds the buffer; short files are
 *   copied into the buffer.  Fully buffered files fill the buffer through
 *   the putc slow path (0x2868) and fall back to a text-mode write
 *   (0x3041) when there is no buffer.
 *   Returns the requested count, or 0 on error.
 */
u16 FUNC_029C9(u16 fp, u16 count, u16 ptr) {
    u16 di = fp;
    u16 result = count;

    if (NRD16(di + 2) & 8) {
        for (;;) {
            u16 ax = count;
            count--;
            if (ax == 0) return result;
            {
                u16 bx = ptr; ptr++;
                if (FUNC_02881((u16)(s16)(s8)NRD8(bx), di) == 0xffff)
                    return 0;
            }
        }
    }
    if (!(NRD16(di + 2) & 0x40)) goto buffered;
    if (NRD16(di + 6) != 0) {
        if (NRD16(di + 6) < count) {
            if (NRD16(di) != 0 && FUNC_01F0E(di) != 0) return 0;
            if (NRD16((u16)(0x51cc + (u16)(NRD8(di + 4) << 1))) & 0x800)
                (void)FUNC_00A10(NRD8(di + 4), 0, 0, 2);
            if (FUNC_0314F(NRD8(di + 4), ptr, count) == count) return result;
            return 0;
        }
        goto fits;
    }
direct:
    if (NRD16((u16)(0x51cc + (u16)(NRD8(di + 4) << 1))) & 0x800)
        (void)FUNC_00A10(NRD8(di + 4), 0, 0, 2);
    if (FUNC_0314F(NRD8(di + 4), ptr, count) == count) return result;
    return 0;
fits:
    {
        u16 ax = (u16)(NRD16(di) + count);
        if ((s16)ax < 0) goto do_copy;
        if (NRD16(di) != 0) {
            if (FUNC_01F0E(di) != 0) return 0;
        } else {
            NWR16(di, (u16)(0xffff - NRD16(di + 6)));
        }
    }
do_copy:
    (void)FUNC_02679(NRD16(di + 0xa), ptr, count);
    NWR16(di, (u16)(NRD16(di) + count));
    NWR16((u16)(di + 0xa), (u16)(NRD16(di + 0xa) + count));
    return result;
buffered:
    if (NRD16(di + 6) == 0) goto direct2;
    for (;;) {
        u16 ax = count;
        count--;
        if (ax == 0) return result;
        NWR16(di, (u16)(NRD16(di) + 1));
        if ((s16)NRD16(di) < 0) {
            u16 bx = NRD16(di + 0xa);
            NWR16((u16)(di + 0xa), (u16)(bx + 1));
            {
                u16 s = ptr; ptr++;
                NWR8(bx, NRD8(s));
            }
        } else {
            u16 s = ptr; ptr++;
            if (FUNC_02868(NRD8(s), di) == 0xffff) return 0;
        }
    }
direct2:
    if (FUNC_03041(NRD8(di + 4), ptr, count) == count) return result;
    return 0;
}

/* 0x211f - find a free FILE slot in the 0x508a table (16-byte entries,
 * count DS:0x51ca).  Returns the slot address, or 0 when the table is
 * full. */
u16 FUNC_0211F(void) {
    u16 si = 0x508a;
    for (;;) {
        u16 limit, dx;
        if ((s8)NRD8((u16)(si + 4)) < 0) break;
        limit = (u16)((u16)(NRD16(0x51ca) << 4) + 0x508a);
        dx = si;
        si = (u16)(si + 0x10);
        if (!(limit > dx)) break;
    }
    if ((s8)NRD8((u16)(si + 4)) < 0) return si;
    return 0;
}

/* 0x2083 - open a FILE slot: parse the mode string (0x1fc9) into
 *   [si+2], open the file (0x26c3) when the slot has no handle, probe it
 *   (0x965) and set up the buffer through 0x2c3f.  Returns the FILE or 0.
 *   a6 = mode string, a8 = path, aA = extra flag, aC = FILE slot. */
u16 FUNC_02083(u16 a6, u16 a8, u16 aA, u16 aC) {
    u16 si = aC;
    u16 ax;

    ax = FUNC_01FC9(0xafe4, 0xafe6, a6);   /* [bp-4] attr, [bp-2] flags */
    NWR16((u16)(si + 2), ax);
    if (ax == 0) goto fail;
    if ((s8)NRD8((u16)(si + 4)) >= 0) goto ok;
    {
        u8 r = (u8)FUNC_026C3(a8, (u16)(NRD16(0xafe6) | aA), NRD16(0xafe4));
        NWR8((u16)(si + 4), r);
        if ((s8)r < 0) goto fail;
    }
ok:
    if (FUNC_00965((u16)(s16)(s8)NRD8((u16)(si + 4))) != 0)
        NWR16((u16)(si + 2), (u16)(NRD16((u16)(si + 2)) | 0x200));
    ax = FUNC_02C3F(si, 0, (NRD16((u16)(si + 2)) & 0x200) ? 1 : 0, 0x200);
    if (ax != 0) {
        (void)file_close(si);
        goto fail;
    }
    NWR16((u16)(si + 0xc), 0);
    return si;
fail:
    NWR8((u16)(si + 4), 0xff);
    NWR16((u16)(si + 2), 0);
    return 0;
}

/* 0x2417 - fwrite in element units: write size*count bytes from dst to the
 * FILE fp (0x29c9) and return the number of complete elements written.
 * A total >= 0x10000 returns 0. */
u16 FUNC_02417(u16 dst, u16 size, u16 count, u16 fp) {
    u32 total;
    if (size == 0) return count;
    total = (u32)size * count;
    if (total >= 0x10000UL) return 0;
    return (u16)(FUNC_029C9(fp, (u16)total, dst) / size);
}

