/* Fifth batch: DOS file wrappers and small data helpers. */
#include "mom.h"

/* ------------------------------------------------------------------ */
/* 0x4e12 - open file read-only (AX=3d00h, DS:DX = name)              */
/*   returns handle on success, 0 when carry set                      */
/* ------------------------------------------------------------------ */
u16 FUNC_04E12(u16 name_off) {
    return dos_open_shim(name_off);
}

/* ------------------------------------------------------------------ */
/* 0x4e32 - close handle (AH=3eh)                                     */
/* ------------------------------------------------------------------ */
u16 FUNC_04E32(u16 handle) {
    return dos_close_shim(handle);
}

/* ------------------------------------------------------------------ */
/* 0x4e46 - seek from start (AX=4200h, CX:DX = offset, BX = handle)   */
/*   returns FFFF on success, 0 on error                              */
/* ------------------------------------------------------------------ */
u16 FUNC_04E46(u16 off_lo, u16 off_hi, u16 handle) {
    u32 offset = ((u32)off_hi << 16) | off_lo;
    return dos_seek_shim(handle, 0, offset) ? 0xffff : 0;
}

/* ------------------------------------------------------------------ */
/* 0x4e98 - read (AH=3fh, DS:DX = buffer, CX = count, BX = handle)    */
/*   returns FFFF on success, 0 on error                              */
/* ------------------------------------------------------------------ */
u16 FUNC_04E98(u16 buf_seg, u16 count, u16 handle) {
    return dos_read_shim(handle, buf_seg, count) ? 0xffff : 0;
}

/* ------------------------------------------------------------------ */
/* 0x4ec5 - DOS read wrapper (INT 21h AH=3F)
 * args: (buf_off, count, handle) -> 0xFFFF success, 0 error.
 * The buffer is DS-relative, so the host-backed handle read is used. */
u16 FUNC_04EC5(u16 buf_off, u16 count, u16 handle) {
    return dos_handle_read(handle, buf_off, count) ? 0xffff : 0;
}

/* 0x4eed - far strcpy; zero segment means the current DS             */
/*   [bp+6] dst off, [bp+8] dst seg, [bp+a] src off, [bp+c] src seg    */
/* ------------------------------------------------------------------ */
u16 FUNC_04EED(u16 dst_off, u16 dst_seg, u16 src_off, u16 src_seg) {
    unsigned d = (((unsigned)(dst_seg ? dst_seg : (u16)(DS_BASE >> 4))) << 4) + dst_off;
    unsigned s = (((unsigned)(src_seg ? src_seg : (u16)(DS_BASE >> 4))) << 4) + src_off;
    u8 c;
    do {
        c = mom_rd8(s++);
        mom_wr8(d++, c);
    } while (c != 0);
    return 0;      /* AX is zero at the return (last lodsb read NUL) */
}

/* ------------------------------------------------------------------ */
/* 0x46de - check a far structure signature at seg:4 / seg:6          */
/* ------------------------------------------------------------------ */
u16 FUNC_046DE(u16 seg) {
    unsigned p = ((unsigned)seg << 4) + 4;
    if (mom_rd16(p) == 0x12fa && mom_rd16(p + 2) == 0x4ecf)
        return 0xffff;
    return 0;
}

/* ------------------------------------------------------------------ */
/* 0x3f22 - cache conventional-memory size from the BIOS data area    */
/*   26a16c04 -> DS:3cb8 ; 26a16e04 -> DS:3cba                       */
/* ------------------------------------------------------------------ */
void FUNC_03F22(void) {
    u32 kb = bios_mem_size_shim();  /* value of 40:6c in paragraphs-ish */
    NWR16(0x3cb8, (u16)kb);
    NWR16(0x3cba, (u16)(kb >> 16));
}

/* ------------------------------------------------------------------ */
/* 0x6168 - close the handle stored at DS:a5de                        */
/* ------------------------------------------------------------------ */
void FUNC_06168(void) {
    (void)FUNC_04E32(NRD16(0xa5de));
}

/* ------------------------------------------------------------------ */
/* 0xa10 - DOS seek with a per-handle status bit cleared              */
/*   [bp+6] handle, +8 off.lo, +a off.hi, +c origin                */
/*   clears bit 9 (0x200) in DS:51cc[handle*2]                      */
/*   on error: FUNC_00781(status), then sign-extend AX via cdq      */
/* ------------------------------------------------------------------ */
u32 FUNC_00A10(u16 handle, u16 off_lo, u16 off_hi, u16 origin) {
    u16 index = (u16)(handle * 2);
    NWR16(0x51cc + index, (u16)(NRD16(0x51cc + index) & ~0x0200u));
    {
        u32 offset = ((u32)off_hi << 16) | off_lo;
        u16 ax = 0;
        if (!dos_seek2_shim(handle, origin, offset, &ax)) {
            (void)FUNC_00781((s16)ax);
            return (u32)(s32)(s16)ax;   /* cdq */
        }
        return ((u32)off_lo << 16) | ax;  /* DX:AX on success */
    }
}

/* ------------------------------------------------------------------ */
/* 0xc097 - fill a far range with byte 1                             */
/*   for si = [bp+6] .. [bp+8]: pokeb(DS:a7d6, si, 1)                */
/* ------------------------------------------------------------------ */
void FUNC_0C097(u16 start, u16 end) {
    u16 seg = NRD16(0xa7d6);
    u16 si;
    for (si = start; si <= end; ++si)
        FUNC_04744(seg, si, 1);
}

/* ------------------------------------------------------------------ */
/* 0xf08 - check a word against the stack limit                      */
/*   AX >= SP-200h -> DS:94=8, return FFFF ; else DS:9c=AX, return 0  */
/* ------------------------------------------------------------------ */
u16 FUNC_00F08(u16 v) {
    if (v >= (u16)(mom_stack_pointer - 0x200)) {
        NWR16(0x94, 8);
        return 0xffff;
    }
    NWR16(0x9c, v);
    return 0;
}

/* ------------------------------------------------------------------ */
/* 0xedf - append src to dst, return pointer to the terminating NUL  */
/* ------------------------------------------------------------------ */
u16 FUNC_00EDF(u16 dst, u16 src) {
    u16 len = FUNC_02FDB(src);
    (void)FUNC_02679(dst, src, (u16)(len + 1));   /* push cs; call 0x2679 */
    return (u16)(dst + len);
}


/* ------------------------------------------------------------------ */
/* thin wrappers around not-yet-decompiled callees                    */
/* ------------------------------------------------------------------ */
u16 FUNC_0214A(u16 a6, u16 a8) {
    u16 handle = FUNC_0211F();
    if (handle == 0) return 0;
    return (u16)FUNC_02083(0, a8, a6, handle);
}

/* 0x4f26-0x501f: fixed-argument wrappers around the output cores.
 * The variants select a mode (3rd..5th argument of 0x503d / 4th of
 * 0x5453).  Argument order is the original stack order. */
u16 FUNC_04F26(u16 a6, u16 a8) {
    return FUNC_0503D(a6, a8, 0, 0, 0);
}
u16 FUNC_04F42(u16 a6, u16 a8, u16 aa) {
    return FUNC_0503D(a6, a8, aa, 1, 0);
}
u16 FUNC_04F5F(u16 a6, u16 a8, u16 aa) {
    return FUNC_0503D(a6, a8, aa, 2, 0);
}
u16 FUNC_04FE4(u16 a6, u16 a8) {
    return FUNC_0503D(a6, a8, 0, 0, 1);
}
u16 FUNC_05001(u16 a6, u16 a8, u16 aa) {
    return FUNC_0503D(a6, a8, aa, 1, 1);
}
u16 FUNC_0501F(u16 a6, u16 a8, u16 aa) {
    return FUNC_0503D(a6, a8, aa, 2, 1);
}
u16 FUNC_04F7C(u16 a6, u16 a8, u16 aa, u16 ac, u16 ae) {
    return FUNC_05453(a6, a8, 0, 0, aa, ac, ae);
}
u16 FUNC_04F9E(u16 a6, u16 a8, u16 aa, u16 ac, u16 ae, u16 a10) {
    return FUNC_05453(a6, a8, aa, 1, ac, ae, a10);
}
u16 FUNC_04FC1(u16 a6, u16 a8, u16 aa, u16 ac, u16 ae, u16 a10) {
    return FUNC_05453(a6, a8, aa, 2, ac, ae, a10);
}

u16 FUNC_0993F(u16 a6, u16 a8, u16 a) {
    FUNC_09958(a6, a8, a, 0);
    return 0;
}

/* ------------------------------------------------------------------ */
/* 0x4bfc - empty wrapper (locals copied, no effect)                  */
/* ------------------------------------------------------------------ */
/* 0x4bfc - far pointer 0:v (DX = v, AX = 0). */
u32 FUNC_04BFC(u16 v) { return (u32)v << 16; }

/* ------------------------------------------------------------------ */
/* 0x24e5 - increment word at ptr, then call 0x24fa (getc-like)      */
/* ------------------------------------------------------------------ */
u16 FUNC_024E5(u16 ptr) {
    NWR16(ptr, (u16)(NRD16(ptr) + 1));
    return FUNC_024FA(ptr);
}



/* 0x8653 - DOS print '$'-terminated string (AH=09h INT 21h). */
void dos_print_dollar_string(u16 str_off) {
    (void)str_off; /* host shim: no DOS console */
}

/* ------------------------------------------------------------------ */
/* 0x4611 - append CR LF CR LF '$' at the end of the string and print  */
/*   it with INT 21h/AH=09h (the terminator is overwritten).           */
/* ------------------------------------------------------------------ */
void FUNC_04611(u16 str) {
    u16 si = str;
    while (NRD8(si) != 0) si++;
    NWR8(si, 0x0d); si++;
    NWR8(si, 0x0a); si++;
    NWR8(si, 0x0d); si++;
    NWR8(si, 0x0a); si++;
    NWR8(si, 0x24); si++;
    dos_print_dollar_string(str);
}

/* ------------------------------------------------------------------ */
/* 0x4bc9 - width helper: peekw(seg,8) - peekw(seg,0xa)               */
/* ------------------------------------------------------------------ */
u16 FUNC_04BC9(u16 seg) {
    u16 right = FUNC_04719(seg, 8);
    u16 left  = FUNC_04719(seg, 0x0a);
    return (u16)(right - left);
}

/* ------------------------------------------------------------------ */
/* 0x607d - open a data file by mode string.                          */
/*   "r"/"rb" -> read-only, "w"/"wb" -> create, anything else -> rw.  */
/*   The handle is stored at DS:0xa5de and returned.                  */
/* ------------------------------------------------------------------ */
u16 open_data_file(u16 path_off, u16 mode) {
    u16 handle;
    if (FUNC_02F9B(mode, 0x40da) == 0 || FUNC_02F9B(mode, 0x40dc) == 0)
        handle = dos_open_shim(path_off);
    else if (FUNC_02F9B(mode, 0x40df) == 0 || FUNC_02F9B(mode, 0x40e1) == 0)
        handle = dos_create_shim(path_off);
    else
        handle = dos_open_rw_shim(path_off);
    NWR16(0xa5de, handle);
    return handle;
}

/* ------------------------------------------------------------------ */
/* 0x281b - _open(name, flags): INT 21h AH=3Dh.                       */
/*   Mode AL = 1 (write) when flags & 2, 2 (read/write) when flags & 4,*/
/*   0 (read) otherwise, plus flags & 0xf0.  The FILE-table entry gets */
/*   (flags & 0xb8ff) | 0x8000.  Returns the handle or 0xffff.         */
/* ------------------------------------------------------------------ */
u16 FUNC_0281B(u16 name_off, u16 flags) {
    u8 mode;
    u16 handle;
    if (flags & 2) mode = 1;
    else if (flags & 4) mode = 2;
    else mode = 0;
    mode = (u8)(mode | (flags & 0xf0));
    (void)mode;                   /* host open shim ignores the access mode */
    handle = dos_open_shim(name_off);
    if (handle == 0xffff) return FUNC_00781(2);
    NWR16((u16)(0x51cc + handle * 2), (u16)((flags & 0xb8ff) | 0x8000));
    return handle;
}

/* ------------------------------------------------------------------ */
/* 0x2698 - _creat(name, attrib): INT 21h AH=3Ch.                     */
/* ------------------------------------------------------------------ */
u16 FUNC_02698(u16 name_off, u16 attrib) {
    u16 handle;
    (void)attrib;                 /* host create shim ignores the attribute */
    handle = dos_create_shim(name_off);
    if (handle == 0xffff) return FUNC_00781(2);
    return handle;
}

/* ------------------------------------------------------------------ */
/* 0x418c - search for a file and copy the found name to out_name.    */
/*   A non-empty pattern starts a new search (AH=4Eh), an empty one    */
/*   continues it (AH=4Fh).  The DTA file name at +0x1e is copied      */
/*   NUL-terminated.  Returns 0xffff when found, 0 when no more files   */
/*   (out_name is then an empty string).                                */
/* ------------------------------------------------------------------ */
u16 FUNC_0418C(u16 pattern, u16 out_name) {
    u16 result;
    FUNC_1426E();                         /* save keyboard state */
    {
        u16 dta_seg, dta_off;
        u16 name_off, name_seg;
        dos_get_dta_shim(&dta_seg, &dta_off);
        name_off = (u16)(dta_off + 0x1e);
        name_seg = dta_seg;
        if (NRD8(pattern) != 0) {
            if (dos_findfirst_shim(pattern) != 0) goto not_found;
        } else {
            if (dos_findnext_shim() != 0) goto not_found;
        }
        {
            unsigned src = ((unsigned)name_seg << 4) + name_off;
            u16 dst = out_name;
            u8 c;
            do {
                c = mom_rd8(src++);
                NWR8(dst++, c);
            } while (c != 0);
        }
        result = 0xffff;
        goto done;
    }
not_found:
    NWR8(out_name, 0);
    result = 0;
done:
    FUNC_14286();                         /* restore keyboard state */
    return result;
}

/* ------------------------------------------------------------------ */
/* 0xb46 - get the current directory of a drive into a near buffer    */
/*   (INT 21h AH=47h, DL=drive, DS:SI=buffer).                         */
/* ------------------------------------------------------------------ */
u16 FUNC_00B46(u16 buf_off, u16 drive) {
    return dos_get_cwd_shim(drive, buf_off);
}

/* ------------------------------------------------------------------ */
/* 0x04e1 - find first file with a temporary DTA.                      */
/*   Saves the DTA (AH=2Fh), points it at DS:dta_off (AH=1Ah), runs    */
/*   find-first (AH=4Eh, CX=attr, DX=pattern), restores the DTA and    */
/*   returns 0 when found or the mapped error from 0x7BA.              */
/* ------------------------------------------------------------------ */
u16 FUNC_004E1(u16 pattern, u16 attr, u16 dta_off) {
    u16 old_seg, old_off;
    u16 find;
    dos_get_dta_shim(&old_seg, &old_off);
    dos_set_dta_shim((u16)(DS_BASE >> 4), dta_off);
    (void)attr;                      /* host find shim takes only the pattern */
    find = dos_findfirst_shim(pattern);
    dos_set_dta_shim(old_seg, old_off);
    if (find != 0) return (u16)FUNC_007BA((s16)find);
    return 0;
}

/* ------------------------------------------------------------------ */
/* 0x0b5f - build a full path "X:\cwd\path\name\..." into `out`.       */
/*   args: flags, name, ext, path, drive_str, out.  The drive comes    */
/*   from drive_str[0]&0x1f or the current drive; when `path` has no   */
/*   leading slash the current directory is inserted.  The pattern is  */
/*   then searched with 0x4e1 using a local DTA (attribute 0x27 when    */
/*   flags bit 1 is set, else 0x37).                                    */
/* ------------------------------------------------------------------ */
u16 FUNC_00B5F(u16 flags, u16 name, u16 ext, u16 path, u16 drive_str, u16 out) {
    u16 si = out;
    u16 drive;

    if (NRD8(drive_str) == 0) {
        dos_get_current_drive_00541(0xce00);
        drive = NRD16(0xce00);
    } else {
        drive = (u16)(NRD8(drive_str) & 0x1f);
    }
    NWR8(si, (u8)(drive + 0x40)); si++;
    NWR8(si, ':'); si++;
    if (NRD8(path) != '\\' && NRD8(path) != '/') {
        u16 n;
        NWR8(si, '\\'); si++;
        if (FUNC_00B46(si, drive) != 0) return 3;
        n = FUNC_02FDB(si);
        if (n != 0) { si = (u16)(si + n); NWR8(si, '\\'); si++; }
    }
    si = FUNC_00B20(si, path);
    if (NRD8((u16)(si - 1)) != '\\' && NRD8((u16)(si - 1)) != '/') {
        NWR8(si, '\\'); si++;
    }
    si = FUNC_00B20(si, ext);
    if (name != 0) (void)FUNC_00B20(si, name);
    return FUNC_004E1(out, (u16)((flags & 2) ? 0x27 : 0x37), 0xce20);
}

/* ------------------------------------------------------------------ */
/* 0x04a9 - DOS get file attributes (INT 21h AH=43h, AL=0).           */
/*   On success CX is stored through the out pointer and 0 returned;   */
/*   on error the DOS code goes through FUNC_007BA.                    */
/* ------------------------------------------------------------------ */
u16 FUNC_004A9(u16 path_off, u16 out_off) {
    u16 attr = 0;
    u16 err = dos_get_file_attr_shim(path_off, &attr);
    if (err) return (u16)FUNC_007BA((s16)err);
    NWR16(out_off, attr);
    return 0;
}

/* ------------------------------------------------------------------ */
/* 0x04c6 - DOS set file attributes (INT 21h AH=43h, AL=1).           */
/* ------------------------------------------------------------------ */
u16 FUNC_004C6(u16 path_off, u16 attr) {
    u16 err = dos_set_file_attr_shim(path_off, attr);
    if (err) return (u16)FUNC_007BA((s16)err);
    return 0;
}

/* ------------------------------------------------------------------ */
/* 0x060f4 - DOS read into a far buffer.                               */
/*   count = arg_a * arg_c, stored at DS:A5DC; a zero segment means the */
/*   current DS; the handle is the global DS:A5DE.  Returns bytes read. */
/* ------------------------------------------------------------------ */
u16 FUNC_060F4(u16 buf_off, u16 buf_seg, u16 count_a, u16 count_c) {
    u16 count = (u16)(count_a * count_c);
    NWR16(0xa5dc, count);
    if (buf_seg == 0) buf_seg = (u16)(DS_BASE >> 4);
    return dos_read_far_shim(NRD16(0xa5de), buf_seg, buf_off, count);
}

/* ------------------------------------------------------------------ */
/* 0x0f5b - far wrapper for the stack-limit check 0xF08.               */
/* ------------------------------------------------------------------ */
u16 FUNC_00F5B(u16 v) {
    return FUNC_00F08(v);
}

/* ------------------------------------------------------------------ */
/* 0x1d63 - generic DOS file attribute call (INT 21h AH=43h).         */
/*   AL = mode byte, DX = path, CX = attribute.  On success returns CX  */
/*   (the attribute read or written); on error goes through 0x781.     */
/* ------------------------------------------------------------------ */
u16 FUNC_01D63(u16 path_off, u16 mode, u16 attr) {
    u16 cx = attr, err;
    if ((mode & 0xff) == 0) {
        u16 got = 0;
        err = dos_get_file_attr_shim(path_off, &got);
        cx = got;
    } else {
        err = dos_set_file_attr_shim(path_off, cx);
    }
    if (err) return FUNC_00781((s16)err);
    return cx;
}

/* ------------------------------------------------------------------ */
/* 0x1fc9 - parse a fopen mode string ("r", "w", "a" with optional     */
/*   '+' and 'b'/'t').  Writes the DOS open flags through flags_out,    */
/*   the extra attribute word through attr_out, sets DS:5084 = 0 and   */
/*   DS:5082 = 0x3189 and returns 1 (r), 2 (w/a) or 3 (update), with    */
/*   0x40 added for binary mode; 0 when the first character is bad.    */
/* ------------------------------------------------------------------ */
u16 FUNC_01FC9(u16 attr_out, u16 flags_out, u16 mode_str) {
    u16 si = mode_str;
    u16 dx = 0, di = 0, extra = 0;
    u8 cl = NRD8(si);
    si++;
    if (cl == 'r') { dx = 1; di = 1; }
    else if (cl == 'w') { dx = 0x302; extra = 0x80; di = 2; }
    else if (cl == 'a') { dx = 0x902; extra = 0x80; di = 2; }
    else return 0;
    cl = NRD8(si); si++;
    if (cl == '+' || (NRD8(si) == '+' && (cl == 't' || cl == 'b'))) {
        if (cl == '+') cl = NRD8(si);
        dx = (u16)((dx & 0xfffc) | 4);
        extra = 0x180;
        di = 3;
    }
    if (cl == 't') {
        dx |= 0x4000;
    } else {
        if (cl == 'b') dx |= 0x8000;
        else dx |= (u16)(NRD16(0x51f4) & 0xc000);
        if (dx & 0x8000) di |= 0x40;
    }
    NWR16(0x5084, 0);
    NWR16(0x5082, 0x3189);
    NWR16(flags_out, dx);
    NWR16(attr_out, extra);
    return di;
}

/* ------------------------------------------------------------------ */
/* 0x1898 - generic DOS I/O control call (INT 21h AH=44h).            */
/*   BX = handle, AL = subfunction, CX/DX as required.  On success it   */
/*   returns DX when the subfunction word is 0, else the AX result;    */
/*   errors go through 0x781.                                           */
/* ------------------------------------------------------------------ */
u16 FUNC_01898(u16 handle, u16 mode, u16 cx, u16 dx) {
    u16 out_dx = dx;
    u16 err = dos_ioctl_shim(handle, (u16)(mode & 0xff), cx, &out_dx);
    if (err) return FUNC_00781((s16)err);
    if (mode == 0) return out_dx;
    return dos_ioctl_shim_result;
}

/* ------------------------------------------------------------------ */
/* 0x0514 - find-next with a temporary DTA at DS:[bp+6]: saves the      */
/*   current DTA, runs INT 21h AH=4Fh, restores it.  Returns 0 or the   */
/*   error through 0x7BA.                                               */
/* ------------------------------------------------------------------ */
u16 FUNC_00514(u16 dta_off) {
    u16 old_seg = 0, old_off = 0, err;
    dos_get_dta_shim(&old_seg, &old_off);
    dos_set_dta_shim((u16)(DS_BASE >> 4), dta_off);
    err = dos_findnext_shim();
    dos_set_dta_shim(old_seg, old_off);
    if (err == 0) return 0;
    return (u16)FUNC_007BA((s16)err);
}

/* ------------------------------------------------------------------ */
/* 0x466a - allocate paras+1 paragraphs and stamp the block header     */
/*   {0x12fa, 0x4ecf, paras+1, 1}; returns the segment or 0.            */
/* ------------------------------------------------------------------ */
u16 FUNC_0466A(u16 paras) {
    u16 seg = dos_alloc_paras((u16)(paras + 1));
    if (seg == 0) return 0;
    mom_wr16(((unsigned)seg << 4) + 0, 0x12fa);
    mom_wr16(((unsigned)seg << 4) + 2, 0x4ecf);
    mom_wr16(((unsigned)seg << 4) + 4, (u16)(paras + 1));
    mom_wr16(((unsigned)seg << 4) + 6, 1);
    return seg;
}

/* ------------------------------------------------------------------ */
/* 0x6123 - DOS write from a far buffer (INT 21h AH=40h).              */
/*   count = arg_a * arg_c stored at DS:A5DC, zero segment means DS,    */
/*   handle from DS:A5DE.  Returns bytes written.                       */
/* ------------------------------------------------------------------ */
u16 FUNC_06123(u16 buf_off, u16 buf_seg, u16 count_a, u16 count_c) {
    u16 count = (u16)(count_a * count_c);
    NWR16(0xa5dc, count);
    if (buf_seg == 0) buf_seg = (u16)(DS_BASE >> 4);
    return dos_write_far_shim(NRD16(0xa5de), buf_seg, buf_off, count);
}

/* ------------------------------------------------------------------ */
/* 0x415f - build "X:\" at out_off from the current drive, then append */
/*   the current directory (INT 21h AH=19h/47h).                       */
/* ------------------------------------------------------------------ */
void FUNC_0415F(u16 out_off) {
    NWR8(out_off, (u8)('A' + dos_current_drive));
    NWR8((u16)(out_off + 1), ':');
    NWR8((u16)(out_off + 2), '\\');
    (void)dos_get_cwd_shim(0, (u16)(out_off + 3));
}

/* ------------------------------------------------------------------ */
/* 0x6178 - probe for an EMS driver: open the file named at DS:0x40e6, */
/*   require it to be a block device, close it, then ask the EMM for   */
/*   its version (INT 67h AH=46h, at least 4.0) and page-frame segment */
/*   (AH=41h, stored at DS:0x40e4).  Returns 0xffff on success, 0 when */
/*   any step fails.                                                    */
/* ------------------------------------------------------------------ */
u16 FUNC_06178(void)
{
#ifdef MOM_USE_SDL2
    /* Host SDL: no real EMS driver; report unavailable so game uses
     * non-EMM/resource paths instead of fake EMM handles. */
    return 0;
#else
    u16 handle = dos_open_shim(0x40e6);
    u16 dx = 0, ax, version, seg;

    if (handle == 0xffff) return 0;                  /* jb */
    if (dos_ioctl_shim(handle, 0, 0, &dx) != 0) return 0;
    if ((dx & 0x80) == 0) return 0;
    if (dos_ioctl_shim(handle, 7, 0, &dx) != 0) return 0;   /* jb */
    ax = dos_ioctl_shim_result;      /* AX of the 4407h call */
    if ((u8)ax == 0) return 0;
    if (dos_close_shim(handle) != 0) return 0;
    if (ems_get_version_shim(&version) != 0) return 0;
    if (version < 0x40) return 0;
    if (ems_get_page_frame_shim(&seg) != 0) return 0;
    NWR16(0x40e4, seg);
    return 0xffff;
#endif
}

/* 0xbd4 - alternate entry into the 0xb5f tail, sharing the caller's
 * frame: [bp+4]=flags, [bp+6]=second string/destination, [bp+8]=first
 * string/destination, [bp+0xe]=find-first DTA; SI is the current write
 * cursor.  Ensures the path ends in a backslash, uppercases both strings,
 * then runs find-first (attribute 0x27 when flags bit 1 is set).
 * (See interior.h: 0xbd4 is 2 bytes inside a 0xb5f instruction.) */
u16 path_tail_0bd4(u16 si, u16 a4, u16 a6, u16 a8, u16 aE) {
    if (NRD8((u16)(si - 1)) != '\\' && NRD8((u16)(si - 1)) != '/') {
        NWR8(si, '\\');
        si++;
    }
    si = FUNC_00B20(a8, si);
    if (a6 != 0)
        (void)FUNC_00B20(a6, si);
    return FUNC_004E1(aE, (u16)((a4 & 2) ? 0x27 : 0x37), 0xce20);
}

/* 0x2ec42 - city-screen layout: scale a screen-size seed and fill six
 * parallel UI position arrays (DS:0x8dc0/0x8daa/0x8d94/0x8d68/0x8d7e/
 * 0x8d52) with the find-first result minus one for 11 entries.
 * The 0xbd4 alternate entry reads the caller's frame arguments; they are
 * modelled as parameters here (dead-code path: no direct caller).
 * Only the low word of the scaled seed survives (the original's cdq
 * discards the 32-bit high half). */
void FUNC_2EC42(u16 si, u16 a4, u16 a6, u16 a8, u16 aE) {
    u16 lo;
    u32 i;

    lo = (u16)((u16)(NRD16(0x8802) * NRD16(0x87fe)) *
               (u16)(NRD16(0x87fc) * NRD16(0x8800)) * 0x7b + 0x4d2);
    (void)lo;                          /* stored at [bp-4], never read */
    for (i = 0; i < 0xb; ++i) {
        u16 bx = (u16)(i << 1);
        NWR16((u16)(0x8dc0 + bx), (u16)(path_tail_0bd4(si, a4, a6, a8, aE) - 1));
        NWR16((u16)(0x8daa + bx), (u16)(path_tail_0bd4(si, a4, a6, a8, aE) - 1));
        NWR16((u16)(0x8d94 + bx), (u16)(path_tail_0bd4(si, a4, a6, a8, aE) - 1));
        NWR16((u16)(0x8d68 + bx), (u16)(path_tail_0bd4(si, a4, a6, a8, aE) - 1));
        NWR16((u16)(0x8d7e + bx), (u16)(path_tail_0bd4(si, a4, a6, a8, aE) - 1));
        NWR16((u16)(0x8d52 + bx), (u16)(path_tail_0bd4(si, a4, a6, a8, aE) - 1));
    }
}

/* 0x26c3 - open/create front end used by fopen:
 *   path, flags (inherits the top bits of DS:0x51f4), mode/attribute.
 *   Queries the attribute with 0x1d63, handles the "file missing" /
 *   "exists" / read-only cases through 0x781, creates the file with
 *   0x2698 when requested, opens it with 0x281b, probes it with 0x1898
 *   (setting 0x2000 for devices / 0x200 for delete-on-close), applies
 *   the attribute, and records the per-handle flags in DS:0x51cc.
 *   Returns the handle or the DOS error code.
 */
u16 FUNC_026C3(u16 path, u16 flags, u16 mode) {
    u16 si = flags, di = mode, ax;
    u16 attr;

    if ((si & 0xc000) == 0)
        si = (u16)(si | (NRD16(0x51f4) & 0xc000));
    attr = FUNC_01D63(path, 0, 0);
    NWR16(0xafea, attr);               /* [bp-2] */
    if (si & 0x100) {
        di = (u16)(di & NRD16(0x51f6));
        ax = di;
        if ((ax & 0x180) == 0)
            (void)FUNC_00781(1);
        if (attr == 0xffff) {
            if (NRD16(0x51fa) == 2) {
                ax = (di & 0x80) ? 0 : 1;
                NWR16(0xafea, ax);
            } else {
                return FUNC_00781(NRD16(0x51fa));
            }
        } else if (si & 0x400) {
            return FUNC_00781(0x50);
        }
        if (si & 0xf0) {
            di = FUNC_02698(path, 0);
            if ((s16)di < 0) return di;
            (void)FUNC_01DA6(di);
        } else {
            di = FUNC_02698(path, NRD16(0xafea));
            if ((s16)di < 0) return di;
            goto record;
        }
    }
    di = FUNC_0281B(path, si);
    if ((s16)di < 0) goto record;
    ax = FUNC_01898(di, 0, 0, 0);
    NWR16(0xafe8, ax);                 /* [bp-4] */
    if (ax & 0x80) {
        si = (u16)(si | 0x2000);
        if (si & 0x8000)
            (void)FUNC_01898(di, 1, 0, (u16)((ax & 0xff) | 0x20));
    } else if (si & 0x200) {
        (void)FUNC_026B1(di);
    }
    if ((NRD16(0xafea) & 1) && (si & 0x100) && (si & 0xf0))
        (void)FUNC_01D63(path, 1, 1);
record:
    if ((s16)di < 0) return di;
    ax = (si & 0x300) ? 0x1000 : 0;
    {
        u16 dx = (u16)((si & 0xf8ff) | ax);
        ax = (NRD16(0xafea) & 1) ? 0 : 0x100;
        dx |= ax;
        NWR16((u16)(0x51cc + (di << 1)), dx);
    }
    return di;
}
