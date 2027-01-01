/* Resource/LBX entry access (MAGIC.EXE 0x7146).
 *
 * The game keeps every open resource file in EMS.  A resource record table
 * at DS:0xA5F2 (12-byte records: name[9], type, handle) is searched by name;
 * the LBX directory (entry count, 4-byte start/end per entry) is then read
 * from EMS through 0x62B8.  An entry starts with {length, stride} words
 * followed by the payload.
 *
 * 0x7146 loads entry `entry` of the named file into a destination block:
 *   mode 0: allocate EMS pages
 *   mode 1: register into an EMS block (signature-checked)
 *   mode 2: register into a structure whose payload follows its size field
 *
 * The original keeps everything in bp-relative stack slots; the flat C model
 * has no DS-relative stack, so the small buffers are synthetic scratch slots
 * in emulated memory (like 0x3209 and 0x37EA do).
 */
#include "mom.h"
#include <stdio.h>

/* scratch slots for the stack words read out of EMS */
#define SCR_COUNT  0xba60u   /* [bp-4]  entry count from the directory    */
#define SCR_STRIDE 0xba62u   /* [bp-c]  entry stride                       */
#define SCR_LEN    0xba64u   /* [bp-e]  entry length                       */
#define SCR_START  0xba66u   /* [bp-12] entry start offset (lo, hi)        */
#define SCR_DELTA  0xba6au   /* [bp-16] end - start (lo, hi)               */
#define SCR_TMP    0xba6eu   /* [bp-1a] scratch 32-bit (lo, hi)            */

static u32 rd32(u16 off) {
    return ((u32)NRD16((u16)(off + 2)) << 16) | NRD16(off);
}

/* ------------------------------------------------------------------ */
/* 0x7146 - load entry `entry` of resource `name` into `block`.         */
/*   Args: name, entry, block, mode, offset, length, elem_size.         */
/*   Returns the destination address or 0 on error.                     */
/* ------------------------------------------------------------------ */
u16 FUNC_07146(u16 name, u16 entry, u16 block, u16 mode, u16 offset,
               u16 length, u16 elem_size) {
    u16 result = 0;         /* [bp-2] */
    u16 handle = block;     /* si */
    u16 rec;
    u16 pages;              /* [bp-a] */
    u32 start, delta;

    rec = FUNC_075B1(name);
    if (rec == 0) return result;                    /* 0x7165 */

    FUNC_062B8(SCR_COUNT, 0, 0, 0, 2, rec);         /* 0x7182: entry count */
    if ((s16)entry >= (s16)NRD16(SCR_COUNT)) return result;  /* 0x718a */

    /* 0x718f: directory entry at 8 + entry*4: start, end */
    {
        u32 off = (((u32)(s16)entry << 2) + 8);
        FUNC_062B8(SCR_START, 0, (u16)off, (u16)(off >> 16), 4, rec);
        off += 4;
        FUNC_062B8(SCR_DELTA, 0, (u16)off, (u16)(off >> 16), 4, rec);
    }
    start = rd32(SCR_START);
    delta = rd32(SCR_DELTA) - start;
    NWR16(SCR_DELTA, (u16)delta);
    NWR16((u16)(SCR_DELTA + 2), (u16)(delta >> 16));
    if ((s32)delta <= 0) return result;             /* 0x71f4 / 0x71ff */

    /* 0x7202: entry header {length, stride} at the entry start */
    FUNC_062B8(SCR_LEN, 0, (u16)start, (u16)(start >> 16), 2, rec);
    FUNC_062B8(SCR_STRIDE, 0, (u16)(start + 2), (u16)((start + 2) >> 16), 2, rec);
    if (NRD16(SCR_STRIDE) != 0 && elem_size != NRD16(SCR_STRIDE))
        return result;                             /* 0x7258 */
    if ((u16)(offset + length) > NRD16(SCR_LEN))
        return result;                             /* 0x7266 */

    /* 0x7269: skip to the requested element; pages for the byte count.
     * The product overwrites the delta slot in the original, and the copy
     * loop below counts down that product (not the entry delta). */
    start += 4 + (u32)NRD16(SCR_STRIDE) * offset;
    {
        u32 count32 = (u32)NRD16(SCR_STRIDE) * length;
        pages = (u16)((count32 / 0x10) + 1);
        NWR16(SCR_DELTA, (u16)count32);
        NWR16((u16)(SCR_DELTA + 2), (u16)(count32 >> 16));
    }

    switch (mode) {                                /* 0x72b5 */
    case 0:
        result = FUNC_04954(pages);
        if (result == 0) return 0;                  /* 0x72db */
        break;
    case 1:
        if (FUNC_046DE(handle) == 0) return 0;      /* 0x72ec */
        if ((u16)(FUNC_04719(handle, 8) - 1) < pages) {
            lbx_error(name, 4, handle,
                      (u16)(pages - (FUNC_04719(handle, 8) - 1)));
        }
        result = (u16)(handle + 1);                 /* 0x7307 */
        FUNC_04759(handle, 0xa, (u16)(pages + 1));
        break;
    case 2:
        /* 0x731e: the signature check is done on segment 1 when block is 0 */
        if (FUNC_046DE((u16)(handle == 0 ? 1 : 0)) != 0) return 0;
        if (FUNC_04BC9(handle) < pages) {
            lbx_error(name, 5, handle, (u16)(pages - FUNC_04BC9(handle)));
        }
        result = (u16)(handle + FUNC_04719(handle, 0xa));
        FUNC_04759(handle, 0xa,
                   (u16)(pages + FUNC_04719(handle, 0xa)));
        break;
    default:
        break;
    }

    /* 0x736d: copy the payload from EMS to the destination, 0x8000 at a
     * time, then the final partial chunk.  The count is the product left in
     * the delta slot above. */
    if (result == 0) return result;
    {
        u16 dst = result;
        u16 chunk = 0x8000;
        u32 remaining = ((u32)NRD16((u16)(SCR_DELTA + 2)) << 16) | NRD16(SCR_DELTA);
        while ((s16)(remaining >> 16) > 0 ||
               ((remaining >> 16) == 0 && (u16)remaining > 0x8000)) {
            remaining -= 0x8000;
            FUNC_062B8(dst, 0, (u16)start, (u16)(start >> 16), chunk, rec);
            start += 0x8000;
            dst = (u16)(dst + 0x800);
        }
        if ((s32)remaining < 0) return result;
        if (remaining != 0) {
            chunk = (u16)(remaining % 0x8000);
            FUNC_062B8(dst, 0, (u16)start, (u16)(start >> 16), chunk, rec);
        }
    }
    return result;
}

/* ------------------------------------------------------------------ */
/* 0x5453 - load entry `entry` of resource file `name` from disk.      */
/*   Opens the file (cached in DS:3E68, header in DS:A5CA), parses the   */
/*   LBX directory, then fills the EMS destination like 0x7146.        */
/*   Args: name, entry, block, mode, offset, length, elem_size.        */
/* ------------------------------------------------------------------ */
#define SCR_LEN2    0xba72u  /* [bp-8]    entry length read from the file */
#define SCR_STRIDE2 0xba74u  /* [bp-10]   entry stride                    */
#define SCR_PATH1   0xbc00u  /* [bp-34]   file name buffer                */
#define SCR_PATH2   0xbb00u  /* [bp-84]   prefixed path buffer            */
#define SCR_EXT     0xbd00u  /* test: empty extension string              */

u16 FUNC_05453(u16 name, u16 entry, u16 block, u16 mode, u16 offset,
               u16 length, u16 elem_size) {
    u16 result = 0;          /* [bp-2] */
    u16 entry_off;           /* [bp-4] */
    u16 pages;               /* [bp-a] */
    u16 dst, chunk;          /* [bp-c], [bp-e] */
    u32 start;
    u32 count32;

    if ((s16)entry < 0) lbx_error(name, 1, entry, 0);

    /* one-time header buffer allocation (0x20 paragraphs = 0x200 bytes) */
    if (NRD16(0x3e66) == 0) {
        NWR16(0x3e66, 1);
        NWR16(0xa5ca, FUNC_0490A(0x20));
    }

    (void)FUNC_06035(name);                        /* uppercase */
    result = FUNC_07146(name, entry, block, mode, offset, length, elem_size);
    if (result != 0) goto done;

    /* reuse the open file when the name matches and no reload is pending */
    if (NRD16(0x3e68) != 0xffff && FUNC_02F9B(name, 0xa5cc) == 0 &&
        NRD16(0xa5c8) == 0)
        goto have_file;

    NWR16(0xa5c8, 0);
    if (NRD16(0x3e68) != 0xffff) (void)FUNC_04E32(NRD16(0x3e68));
    (void)FUNC_02F79(0xa5cc, name);
    (void)FUNC_02F79(SCR_PATH1, name);
    (void)FUNC_02F40(SCR_PATH1, 0x3e9e);
    NWR16(0x3e68, FUNC_04E12(SCR_PATH1));
    if (NRD16(0x3e68) == 0) {
        if (NRD8(0x3e6c) == 0) lbx_error(name, 1, entry, 0);
        (void)FUNC_02F79(SCR_PATH2, 0x3e6c);
        (void)FUNC_02F40(SCR_PATH2, SCR_PATH1);
        NWR16(0x3e68, FUNC_04E12(SCR_PATH2));
        if (NRD16(0x3e68) == 0) lbx_error(name, 1, entry, 0);
    }
    if (NRD16(0x3e68) == 0) lbx_error(name, 1, entry, 0);

    /* read the 0x200-byte LBX header */
    if (FUNC_04E46(0, 0, NRD16(0x3e68)) == 0) {
        lbx_error(name, 2, entry, 0);
    } else {
        (void)FUNC_04E98(NRD16(0xa5ca), 0x200, NRD16(0x3e68));
    }
    if (FUNC_04719(NRD16(0xa5ca), 2) != 0xfead) lbx_error(name, 7, entry, 0);
    NWR16(0xa5c6, FUNC_04719(NRD16(0xa5ca), 0));

have_file:
    if ((s16)entry >= (s16)NRD16(0xa5c6)) lbx_error(name, 8, entry, 0);

    entry_off = (u16)((entry << 2) + 8);
    /* The original also computes end - start here, but the value is
     * overwritten by the stride*length product before it is ever used. */
    start = FUNC_0472B(NRD16(0xa5ca), entry_off);

    if (FUNC_04E46((u16)start, (u16)(start >> 16), NRD16(0x3e68)) == 0)
        lbx_error(0xa5cc, 2, entry, 0);
    (void)FUNC_04EC5(SCR_LEN2, 2, NRD16(0x3e68));
    (void)FUNC_04EC5(SCR_STRIDE2, 2, NRD16(0x3e68));
    if (NRD16(SCR_STRIDE2) != 0 && elem_size != NRD16(SCR_STRIDE2))
        lbx_error(0xa5cc, 9, entry, 0);
    if ((u16)(offset + length) > NRD16(SCR_LEN2))
        lbx_error(0xa5cc, 0xa, entry, 0);

    start += 4 + (u32)NRD16(SCR_STRIDE2) * offset;
    if (FUNC_04E46((u16)start, (u16)(start >> 16), NRD16(0x3e68)) == 0)
        lbx_error(0xa5cc, 2, entry, 0);
    count32 = (u32)NRD16(SCR_STRIDE2) * length;
    pages = (u16)(count32 / 0x10 + 1);

    switch (mode) {                                /* 0x5769 */
    case 0:
        result = FUNC_04954(pages);
        if (result == 0) lbx_error(name, 3, entry, 0);
        break;
    case 1:
#ifdef MOM_USE_SDL2
        if (FUNC_046DE(block) == 0) {
            /* Host fallback: heap block header may not be initialized. */
            FUNC_04759(block, 4, 0x12fa);
            FUNC_04759(block, 6, 0x4ecf);
            if (FUNC_04719(block, 8) < (u16)(pages + 1))
                FUNC_04759(block, 8, (u16)(pages + 1));
        }
#endif
        if (FUNC_046DE(block) == 0) lbx_error(name, 2, entry, 0);
        if ((u16)(FUNC_04719(block, 8) - 1) < pages) {
#ifdef MOM_USE_SDL2
            FUNC_04759(block, 8, (u16)(pages + 1));
#else
            lbx_error(name, 4, entry,
                      (u16)(pages - (FUNC_04719(block, 8) - 1)));
#endif
        }
        result = (u16)(block + 1);
        FUNC_04759(block, 0xa, (u16)(pages + 1));
        break;
    case 2:
#ifdef MOM_USE_SDL2
        if (block < 0x5000u) {
            result = FUNC_04954(pages);
            if (result == 0) lbx_error(name, 3, entry, 0);
            break;
        }
        if (FUNC_046DE(block) == 0) {
            FUNC_04759(block, 4, 0x12fa);
            FUNC_04759(block, 6, 0x4ecf);
            if (FUNC_04719(block, 8) < (u16)(pages + 1))
                FUNC_04759(block, 8, (u16)(pages + 1));
        }
#endif
        if (FUNC_046DE(block) == 0) lbx_error(name, 2, entry, 0);
        if (FUNC_04BC9(block) < pages) {
#ifdef MOM_USE_SDL2
            FUNC_04759(block, 8, (u16)(FUNC_04719(block, 10) + pages));
#else
            lbx_error(name, 5, entry, (u16)(pages - FUNC_04BC9(block)));
#endif
        }
        result = (u16)(block + FUNC_04719(block, 0xa));
        FUNC_04759(block, 0xa, (u16)(pages + FUNC_04719(block, 0xa)));
        break;
    default:
        break;
    }

    /* 0x5885: copy from the file into the EMS destination, 0x8000 at a
     * time, then the final partial chunk (count = stride * length). */
    if (result != 0) {
        dst = result;
        chunk = 0x8000;
        while ((s16)(count32 >> 16) > 0 ||
               ((count32 >> 16) == 0 && (u16)count32 > 0x8000)) {
            count32 -= 0x8000;
            (void)FUNC_04E98(dst, chunk, NRD16(0x3e68));
            dst = (u16)(dst + 0x800);
        }
        if (!((s32)count32 < 0) && count32 != 0) {
            chunk = (u16)(count32 % 0x8000);
            (void)FUNC_04E98(dst, chunk, NRD16(0x3e68));
        }
    }

done:
    FUNC_04471();
    return result;
}

/* ------------------------------------------------------------------ */
/* 0x503D - load a whole LBX entry into an EMS destination.           */
/*   Same file/header layer as 0x5453, but no offset/length: it loads    */
/*   the entry between the directory start and end words.  The first    */
/*   thing it does is ask 0x6CA7 whether the resource is already in EMS. */
/*   Args: name, entry, block, mode, reload.                            */
/* ------------------------------------------------------------------ */
u16 FUNC_0503D(u16 name, u16 entry, u16 block, u16 mode, u16 reload) {
    u16 result = 0;          /* [bp-2] */
    u16 flag;                /* [bp-6] */
    u16 entry_off;           /* [bp-4] */
    u16 pages;               /* [bp-8] */
    u16 dst, chunk;          /* [bp-a], [bp-c] */
    u32 start, delta;        /* [bp-14/12], [bp-1c/1a] */

    if ((s16)entry < 0) lbx_error(name, 1, entry, 0);

    if (NRD16(0x3e66) == 0) {
        NWR16(0x3e66, 1);
        NWR16(0xa5ca, FUNC_0490A(0x20));
    }
    (void)FUNC_06035(name);

    /* 0x507e: reload flag, cleared when the file is opened read-only */
    flag = (reload != 0 && NRD16(0x3e6a) != 2) ? 1 : 0;
    result = FUNC_06CA7(name, entry, block, mode, flag);
    if (result != 0) goto done;

    if (NRD16(0x3e68) != 0xffff && FUNC_02F9B(name, 0xa5cc) == 0 &&
        NRD16(0xa5c8) == flag)
        goto have_file;

    NWR16(0xa5c8, flag);
    if (NRD16(0x3e68) != 0xffff) (void)FUNC_04E32(NRD16(0x3e68));
    (void)FUNC_02F79(0xa5cc, name);
    (void)FUNC_02F79(SCR_PATH1, name);
    (void)FUNC_02F40(SCR_PATH1, 0x3e9e);
    NWR16(0x3e68, FUNC_04E12(SCR_PATH1));
    if (NRD16(0x3e68) == 0) {
        if (NRD8(0x3e6c) == 0) lbx_error(name, 1, entry, 0);
        (void)FUNC_02F79(SCR_PATH2, 0x3e6c);
        (void)FUNC_02F40(SCR_PATH2, SCR_PATH1);
        NWR16(0x3e68, FUNC_04E12(SCR_PATH2));
        if (NRD16(0x3e68) == 0) lbx_error(name, 1, entry, 0);
    }
    if (NRD16(0x3e68) == 0) lbx_error(name, 1, entry, 0);

    /* header at offset 0x200 when the file was reopened for update */
    {
        u16 off = (NRD16(0xa5c8) != 0) ? 0x200 : 0;
        if (FUNC_04E46(off, 0, NRD16(0x3e68)) == 0) {
            lbx_error(name, 2, entry, 0);
        } else {
            (void)FUNC_04E98(NRD16(0xa5ca), 0x200, NRD16(0x3e68));
        }
    }
    if (FUNC_04719(NRD16(0xa5ca), 2) != 0xfead) lbx_error(name, 7, entry, 0);
    NWR16(0xa5c6, FUNC_04719(NRD16(0xa5ca), 0));

have_file:
    if ((s16)entry >= (s16)NRD16(0xa5c6)) lbx_error(name, 8, entry, 0);
    entry_off = (u16)((entry << 2) + 8);
    start = FUNC_0472B(NRD16(0xa5ca), entry_off);
    delta = FUNC_0472B(NRD16(0xa5ca), (u16)(entry_off + 4)) - start;
    if (FUNC_04E46((u16)start, (u16)(start >> 16), NRD16(0x3e68)) == 0)
        lbx_error(0xa5cc, 2, entry, 0);
    pages = (u16)((delta / 0x10) + 1);


    switch (mode) {                                /* 0x52a1 */
    case 0:
        result = FUNC_04954(pages);
        if (result == 0) lbx_error(name, 3, entry, 0);
        break;
    case 1:
#ifdef MOM_USE_SDL2
        /* SDL/no-EMS: avoid loading into EXE/low-memory blocks. */
        if (block < 0x5000u) {
            result = FUNC_04954(pages);
            if (result == 0) lbx_error(name, 3, entry, 0);
            break;
        }
        if (FUNC_046DE(block) == 0) {
            /* Host fallback: heap block header may not be initialized. */
            FUNC_04759(block, 4, 0x12fa);
            FUNC_04759(block, 6, 0x4ecf);
            if (FUNC_04719(block, 8) < (u16)(pages + 1))
                FUNC_04759(block, 8, (u16)(pages + 1));
        }
#endif
        if (FUNC_046DE(block) == 0) lbx_error(name, 2, entry, 0);
        if ((u16)(FUNC_04719(block, 8) - 1) < pages) {
#ifdef MOM_USE_SDL2
            FUNC_04759(block, 8, (u16)(pages + 1));
#else
            lbx_error(name, 4, entry,
                      (u16)(pages - (FUNC_04719(block, 8) - 1)));
#endif
        }
        result = (u16)(block + 1);
        FUNC_04759(block, 0xa, (u16)(pages + 1));
        break;
    case 2:
#ifdef MOM_USE_SDL2
        if (block < 0x5000u) {
            result = FUNC_04954(pages);
            if (result == 0) lbx_error(name, 3, entry, 0);
            break;
        }
        if (FUNC_046DE(block) == 0) {
            FUNC_04759(block, 4, 0x12fa);
            FUNC_04759(block, 6, 0x4ecf);
            if (FUNC_04719(block, 8) < (u16)(pages + 1))
                FUNC_04759(block, 8, (u16)(pages + 1));
        }
#endif
        if (FUNC_046DE(block) == 0) lbx_error(name, 2, entry, 0);
        if (FUNC_04BC9(block) < pages) {
#ifdef MOM_USE_SDL2
            FUNC_04759(block, 8, (u16)(FUNC_04719(block, 10) + pages));
#else
            lbx_error(name, 5, entry, (u16)(pages - FUNC_04BC9(block)));
#endif
        }
        result = (u16)(block + FUNC_04719(block, 0xa));
        FUNC_04759(block, 0xa, (u16)(pages + FUNC_04719(block, 0xa)));
        break;
    default:
        break;
    }

    /* 0x53bd: copy the entry from the file, 0x8000 at a time */
    if (result != 0) {
        dst = result;
        chunk = 0x8000;
        while ((s16)(delta >> 16) > 0 ||
               ((delta >> 16) == 0 && (u16)delta > 0x8000)) {
            delta -= 0x8000;
            (void)FUNC_04E98(dst, chunk, NRD16(0x3e68));
            dst = (u16)(dst + 0x800);
        }
        if ((s32)delta >= 0 && delta != 0) {
            chunk = (u16)(delta % 0x8000);
            (void)FUNC_04E98(dst, chunk, NRD16(0x3e68));
        }
    }


done:
    FUNC_04471();
    return result;
}

/* ------------------------------------------------------------------ */
/* 0x591B - read part of an LBX entry into a caller buffer.            */
/*   Like 0x5453 but the payload goes to a DS buffer at arg3 via        */
/*   0x4EC5, and the read count is (stride*length) mod 0xEA60.          */
/*   Args: name, entry, buf, offset, length, elem_size.                 */
/*   The original leaves AX from 0x4471 at the end; the lookup result   */
/*   is returned here so callers can observe it.                        */
/* ------------------------------------------------------------------ */
u16 FUNC_0591B(u16 name, u16 entry, u16 buf, u16 offset, u16 length,
               u16 elem_size) {
    u16 result = 0;          /* [bp-2] */
    u16 entry_off;           /* [bp-4] */
    u32 start;

    if ((s16)entry < 0) lbx_error(name, 1, entry, 0);

    if (NRD16(0x3e66) == 0) {
        NWR16(0x3e66, 1);
        NWR16(0xa5ca, FUNC_0490A(0x20));
    }
    (void)FUNC_06035(name);
    result = FUNC_07408(name, entry, buf, offset, length, elem_size);
    if (result != 0) goto done;

    if (NRD16(0x3e68) != 0xffff && FUNC_02F9B(name, 0xa5cc) == 0 &&
        NRD16(0xa5c8) == 0)
        goto have_file;

    NWR16(0xa5c8, 0);
    if (NRD16(0x3e68) != 0xffff) (void)FUNC_04E32(NRD16(0x3e68));
    (void)FUNC_02F79(0xa5cc, name);
    (void)FUNC_02F79(SCR_PATH1, name);
    (void)FUNC_02F40(SCR_PATH1, 0x3e9e);
    NWR16(0x3e68, FUNC_04E12(SCR_PATH1));
    if (NRD16(0x3e68) == 0) {
        if (NRD8(0x3e6c) == 0) lbx_error(name, 1, entry, 0);
        (void)FUNC_02F79(SCR_PATH2, 0x3e6c);
        (void)FUNC_02F40(SCR_PATH2, SCR_PATH1);
        NWR16(0x3e68, FUNC_04E12(SCR_PATH2));
        if (NRD16(0x3e68) == 0) lbx_error(name, 1, entry, 0);
    }

    if (FUNC_04E46(0, 0, NRD16(0x3e68)) == 0) {
        lbx_error(name, 2, entry, 0);
    } else {
        (void)FUNC_04E98(NRD16(0xa5ca), 0x200, NRD16(0x3e68));
    }
    if (FUNC_04719(NRD16(0xa5ca), 2) != 0xfead) lbx_error(name, 7, entry, 0);
    NWR16(0xa5c6, FUNC_04719(NRD16(0xa5ca), 0));

have_file:
    if ((s16)entry >= (s16)NRD16(0xa5c6)) lbx_error(name, 8, entry, 0);
    entry_off = (u16)((entry << 2) + 8);
    start = FUNC_0472B(NRD16(0xa5ca), entry_off);
    if (FUNC_04E46((u16)start, (u16)(start >> 16), NRD16(0x3e68)) == 0)
        lbx_error(0xa5cc, 2, entry, 0);
    (void)FUNC_04EC5(SCR_LEN2, 2, NRD16(0x3e68));
    (void)FUNC_04EC5(SCR_STRIDE2, 2, NRD16(0x3e68));
    /* unlike 0x5453, a zero stride is an error here too */
    if (NRD16(SCR_STRIDE2) == 0 || elem_size != NRD16(SCR_STRIDE2))
        lbx_error(0xa5cc, 9, entry, 0);
    if ((u16)(offset + length) > NRD16(SCR_LEN2))
        lbx_error(0xa5cc, 0xa, entry, 0);

    start += 4 + (u32)NRD16(SCR_STRIDE2) * offset;
    if (FUNC_04E46((u16)start, (u16)(start >> 16), NRD16(0x3e68)) == 0)
        lbx_error(0xa5cc, 2, entry, 0);
    {
        u32 product = (u32)NRD16(SCR_STRIDE2) * length;
        u16 chunk = (u16)(product % 0xea60);
        (void)FUNC_04EC5(buf, chunk, NRD16(0x3e68));
    }

done:
    FUNC_04471();
    return result;
}

/* ------------------------------------------------------------------ */
/* 0x7408 - copy part of an LBX entry from EMS into a DS buffer.      */
/*   Args: name, entry, buf, offset, length, elem_size.                */
/*   Returns 0xffff on success, 0 on any validation failure.           */
/* ------------------------------------------------------------------ */
u16 FUNC_07408(u16 name, u16 entry, u16 buf, u16 offset, u16 length,
               u16 elem_size) {
    u16 result = 0;          /* [bp-2] */
    u16 handle;              /* si */
    u16 start_lo, start_hi;   /* [bp-18], [bp-16] */
    u16 delta_lo, delta_hi;   /* [bp-14], [bp-12] */

    handle = FUNC_075B1(name);
    if (handle == 0) return result;                 /* 0x7427 */

    FUNC_062B8(SCR_COUNT, 0, 0, 0, 2, handle);      /* 0x7444 */
    if ((s16)entry >= (s16)NRD16(SCR_COUNT)) return result;  /* 0x7449 */

    /* 0x744e: directory entry at 8 + entry*4 */
    {
        u32 off = (((u32)(s16)entry << 2) + 8);
        FUNC_062B8(SCR_START, 0, (u16)off, (u16)(off >> 16), 4, handle);
        off += 4;
        FUNC_062B8(SCR_DELTA, 0, (u16)off, (u16)(off >> 16), 4, handle);
    }
    start_lo = NRD16(SCR_START);
    start_hi = NRD16((u16)(SCR_START + 2));
    delta_lo = NRD16(SCR_DELTA);
    delta_hi = NRD16((u16)(SCR_DELTA + 2));
    {
        u32 d = ((u32)delta_hi << 16 | delta_lo) -
                ((u32)start_hi << 16 | start_lo);
        delta_lo = (u16)d; delta_hi = (u16)(d >> 16);
    }
    if ((s16)delta_hi < 0 || (delta_hi == 0 && delta_lo == 0))
        return result;                             /* 0x74b2 / 0x74bd */

    /* 0x74cc: entry header {length, stride} at the entry start */
    {
        u32 start = (u32)start_hi << 16 | start_lo;
        FUNC_062B8(SCR_LEN, 0, (u16)start, (u16)(start >> 16), 2, handle);
        FUNC_062B8(SCR_STRIDE, 0, (u16)(start + 2),
                   (u16)((start + 2) >> 16), 2, handle);
        if (NRD16(SCR_STRIDE) != 0 && elem_size != NRD16(SCR_STRIDE))
            return result;                         /* 0x7516 */
        if ((u16)(offset + length) > NRD16(SCR_LEN))
            return result;                         /* 0x7524 */

        /* 0x7527: skip to the element, then copy stride*length bytes */
        start += 4 + (u32)NRD16(SCR_STRIDE) * offset;
        {
            u32 product = (u32)NRD16(SCR_STRIDE) * length;
            u16 chunk = (u16)(product % 0x8000);
            FUNC_062B8(buf, 0, (u16)start, (u16)(start >> 16), chunk, handle);
        }
    }
    return 0xffff;                                 /* 0x75a5 */
}

/* ------------------------------------------------------------------ */
/* 0x6CA7 - load an entry that may already be in EMS.                  */
/*   Args: name, entry, block, mode, flag (flag selects the directory  */
/*   base 8 or 0x208).  Type-1 resources are handed to 0x6F45.          */
/*   Returns the destination address or 0.                              */
/* ------------------------------------------------------------------ */
u16 FUNC_06CA7(u16 name, u16 entry, u16 block, u16 mode, u16 flag) {
    u16 result = 0;          /* di */
    u16 handle;              /* [bp-2] */
    u16 pages;               /* [bp-c] */
    u16 dst, chunk;          /* [bp-a], [bp-8] */
    u16 start_lo, start_hi;   /* [bp-10], [bp-e] */
    u16 rem_lo, rem_hi;       /* [bp-14], [bp-12] */

#ifdef MOM_USE_SDL2
    /* SDL/no-EMS host path: EMS-backed resource cache is not reliable here.
     * Force DOS-file load path (FUNC_0503D) instead of reading EMS garbage. */
    (void)name; (void)entry; (void)block; (void)mode; (void)flag;
    return 0;
#endif

    handle = FUNC_075B1(name);
    if (handle == 0) return result;                 /* 0x6cc6 */

    if (NRD16(0xa5ec) == 1) {                       /* 0x6cc9: special type */
        FUNC_062B8(SCR_COUNT, 0, 0, 0, 2, handle);
        if (NRD16(SCR_COUNT) != 0) {
            lbx_error(name, 0xd, entry, 0);
        } else {
            result = FUNC_06F45(handle, name, entry, block, mode, flag);
        }
        return result;
    }

    FUNC_062B8(SCR_COUNT, 0, 0, 0, 2, handle);      /* 0x6d38 */
    if ((s16)entry >= (s16)NRD16(SCR_COUNT)) return 0;   /* 0x6d48 */

    {
        u32 off = ((u32)(s16)entry << 2) + (flag != 0 ? 0x208 : 8);
        FUNC_062B8(SCR_START, 0, (u16)off, (u16)(off >> 16), 4, handle);
        off += 4;
        FUNC_062B8(SCR_DELTA, 0, (u16)off, (u16)(off >> 16), 4, handle);
    }
    start_lo = NRD16(SCR_START);
    start_hi = NRD16((u16)(SCR_START + 2));
    rem_lo = NRD16(SCR_DELTA);
    rem_hi = NRD16((u16)(SCR_DELTA + 2));
    {
        u32 d = ((u32)rem_hi << 16 | rem_lo) -
                ((u32)start_hi << 16 | start_lo);
        rem_lo = (u16)d; rem_hi = (u16)(d >> 16);
    }
    if ((s16)rem_hi < 0 || (rem_hi == 0 && rem_lo == 0)) return 0;  /* 0x6dcc/0x6dd7 */

    /* 0x6dda: pages = delta / 0x10, rounded up when the low nibble is set */
    pages = (u16)((((u32)rem_hi << 16) | rem_lo) / 0x10);
    if (pages & 0xf) pages++;

    switch (mode) {                                /* 0x6df9 */
    case 0:
        result = FUNC_04954(pages);
        if (result == 0) return 0;                  /* 0x6e1c */
        break;
    case 1:
        if (FUNC_046DE(block) == 0) return 0;       /* 0x6e2d */
        if ((u16)(FUNC_04719(block, 8) - 1) < pages) return 0;  /* 0x6e42 */
        result = (u16)(block + 1);                  /* 0x6e48 */
        FUNC_04759(block, 0xa, (u16)(pages + 1));
        break;
    case 2:
        if (FUNC_046DE((u16)(block == 0 ? 1 : 0)) != 0) return 0; /* 0x6e74 */
        if (FUNC_04BC9(block) < pages) return 0;    /* 0x6e83 */
        result = (u16)(block + FUNC_04719(block, 0xa));
        FUNC_04759(block, 0xa,
                   (u16)(pages + FUNC_04719(block, 0xa)));
        break;
    default:
        break;
    }

    /* 0x6eac: copy the entry from EMS to the destination */
    if (result == 0) return result;
    dst = result;
    chunk = 0x8000;
    while ((s16)rem_hi > 0 || (rem_hi == 0 && rem_lo > 0x8000)) {
        u32 r = ((u32)rem_hi << 16 | rem_lo) - 0x8000;
        u32 s;
        rem_lo = (u16)r; rem_hi = (u16)(r >> 16);
        FUNC_062B8(dst, 0, start_lo, start_hi, chunk, handle);
        s = ((u32)start_hi << 16 | start_lo) + 0x8000;
        start_lo = (u16)s; start_hi = (u16)(s >> 16);
        dst = (u16)(dst + 0x800);
    }
    if ((s16)rem_hi < 0) return result;
    if (rem_hi != 0 || rem_lo != 0) {
        chunk = (u16)(((u32)rem_hi << 16 | rem_lo) % 0x8000);
        FUNC_062B8(dst, 0, start_lo, start_hi, chunk, handle);
    }
    return result;
}

/* ------------------------------------------------------------------ */
/* 0x6F45 - type-1 resource loader (called by 0x6CA7).                */
/*   Copies a 0x10-byte descriptor from EMS and stores {handle, page,  */
/*   page offset} at +0xa/+0xb/+0xc of the destination.                */
/*   Args: handle, name, entry, block, mode, flag.                     */
/* ------------------------------------------------------------------ */
u16 FUNC_06F45(u16 handle, u16 name, u16 entry, u16 block, u16 mode,
               u16 flag) {
    u16 result = 0;          /* di */
    u16 need = 1;            /* [bp-4] */
    u16 page, in_page;       /* [bp-8], [bp-6] */
    u32 start;               /* [bp-c] lo, [bp-a] hi */

    (void)flag;
    FUNC_062B8(SCR_COUNT, 0, 0, 0, 2, handle);      /* 0x6f66 */
    if ((s16)entry >= (s16)NRD16(SCR_COUNT)) lbx_error(name, 8, entry, 0);

    {
        u32 off = ((u32)(s16)entry << 2) + 8;       /* 0x6f88 */
        FUNC_062B8(SCR_START, 0, (u16)off, (u16)(off >> 16), 4, handle);
    }
    start = rd32(SCR_START);

    switch (mode) {                                /* 0x6fc0 */
    case 0:
        result = FUNC_04954(need);
        if (result == 0) lbx_error(name, 3, entry, 0);
        break;
    case 1:
        if (FUNC_046DE(block) == 0) lbx_error(name, 4, entry, 0);
        if ((u16)(FUNC_04719(block, 8) - 1) < need) lbx_error(name, 5, entry, 1);
        result = (u16)(block + 1);
        FUNC_04759(block, 0xa, (u16)(need + 1));
        break;
    case 2:
        if (FUNC_046DE((u16)(block == 0 ? 1 : 0)) != 0)
            lbx_error(name, 4, entry, 0);
        if (FUNC_04BC9(block) < need) lbx_error(name, 5, entry, 1);
        result = (u16)(block + FUNC_04719(block, 0xa));
        FUNC_04759(block, 0xa, (u16)(need + FUNC_04719(block, 0xa)));
        break;
    default:
        break;
    }

    /* 0x70c9: descriptor copy + metadata */
    page = (u16)(start / 0x4000);
    in_page = (u16)(start % 0x4000);
    FUNC_062B8(result, 0, (u16)start, (u16)(start >> 16), 0x10, handle);
    FUNC_04744(result, 0xa, (u8)handle);
    FUNC_04744(result, 0xb, (u8)page);
    FUNC_04759(result, 0xc, in_page);
    return result;
}

/* ------------------------------------------------------------------ */
/* 0x5C4A - open a resource file and return an entry's start and delta. */
/*   Args: name, entry, out_start, out_delta, reload.                   */
/*   Stores the 32-bit start offset and (end - start) through the       */
/*   pointers and returns the file handle.                              */
/* ------------------------------------------------------------------ */
u16 FUNC_05C4A(u16 name, u16 entry, u16 out_start, u16 out_delta, u16 reload) {
    u16 flag;                /* [bp-2] */
    u16 entry_off;           /* [bp-4] */
    u32 start, end, delta;

    if ((s16)entry < 0) lbx_error(name, 1, entry, 0);

    if (NRD16(0x3e66) == 0) {
        NWR16(0x3e66, 1);
        NWR16(0xa5ca, FUNC_0490A(0x20));
    }
    (void)FUNC_06035(name);

    flag = (reload != 0 && NRD16(0x3e6a) != 2) ? 1 : 0;
    if (NRD16(0x3e68) != 0xffff && FUNC_02F9B(name, 0xa5cc) == 0 &&
        NRD16(0xa5c8) == flag)
        goto have_file;

    NWR16(0xa5c8, flag);
    if (NRD16(0x3e68) != 0xffff) (void)FUNC_04E32(NRD16(0x3e68));
    (void)FUNC_02F79(0xa5cc, name);
    (void)FUNC_02F79(SCR_PATH1, name);
    (void)FUNC_02F40(SCR_PATH1, 0x3e9e);
    NWR16(0x3e68, FUNC_04E12(SCR_PATH1));
    if (NRD16(0x3e68) == 0) {
        if (NRD8(0x3e6c) == 0) lbx_error(name, 1, entry, 0);
        (void)FUNC_02F79(SCR_PATH2, 0x3e6c);
        (void)FUNC_02F40(SCR_PATH2, SCR_PATH1);
        NWR16(0x3e68, FUNC_04E12(SCR_PATH2));
        if (NRD16(0x3e68) == 0) lbx_error(name, 1, entry, 0);
    }

    {
        u16 off = (NRD16(0xa5c8) != 0) ? 0x200 : 0;
        if (FUNC_04E46(off, 0, NRD16(0x3e68)) == 0) {
            lbx_error(name, 2, entry, 0);
        } else {
            (void)FUNC_04E98(NRD16(0xa5ca), 0x200, NRD16(0x3e68));
        }
    }
    if (FUNC_04719(NRD16(0xa5ca), 2) != 0xfead) lbx_error(name, 7, entry, 0);
    NWR16(0xa5c6, FUNC_04719(NRD16(0xa5ca), 0));

have_file:
    if ((s16)entry >= (s16)NRD16(0xa5c6)) lbx_error(name, 8, entry, 0);
    entry_off = (u16)((entry << 2) + 8);
    start = FUNC_0472B(NRD16(0xa5ca), entry_off);
    end = FUNC_0472B(NRD16(0xa5ca), (u16)(entry_off + 4));
    delta = end - start;
    FUNC_04759(out_start, 0, (u16)start);
    FUNC_04759(out_start, 2, (u16)(start >> 16));
    FUNC_04759(out_delta, 0, (u16)delta);
    FUNC_04759(out_delta, 2, (u16)(delta >> 16));
    return NRD16(0x3e68);
}

/* 0x79c5 - read 0x4000 bytes from the EMS handle at DS:0xA5EA into the
 * far buffer a6:0. */
void FUNC_079C5(u16 a6) {
    FUNC_062B8(0, a6, 0, 1, 0x4000, NRD16(0xa5ea));
}

/* 0x6337 - a second copy of the EMS read core 0x62B8 (identical behaviour;
 * only the register scheduling differs). */
void FUNC_06337(u16 src_off, u16 src_seg, u16 ems_off_lo, u16 ems_off_hi,
                u16 count, u16 handle) {
    FUNC_062B8(src_off, src_seg, ems_off_lo, ems_off_hi, count, handle);
}

/* 0x79a3 - read 0x4000 bytes from the EMS handle at DS:0xA5EA at EMS
 * offset 0:1 (page 0, in-page 4) into DS:a6, via 0x6337. */
void FUNC_079A3(u16 a6) {
    FUNC_06337(a6, 0, 1, 0, 0x4000, NRD16(0xa5ea));
}

/* 0x79e7 - read a8 bytes from the EMS handle at DS:0xA5EA at EMS offset
 * 0:1 into DS:a6, via 0x6337. */
void FUNC_079E7(u16 a6, u16 a8) {
    FUNC_06337(a6, (u16)(DS_BASE >> 4), 1, 0, a8, NRD16(0xa5ea));
}

/* 0x7a12 - same as 0x79e7 but calling the 0x62B8 copy of the core. */
void FUNC_07A12(u16 a6, u16 a8) {
    FUNC_062B8(a6, (u16)(DS_BASE >> 4), 1, 0, a8, NRD16(0xa5ea));
}

/* 0x7a50 - allocate a block in the EMS-window arena at DS:0x40e4:
 * reset the cursor DS:0xa5e4, map the page, bound the request against
 * the 0xffa window, stamp the block header (+4:0x12fa, +6:0x4ecf,
 * +8:size, +a:1, +e:1) and advance the cursor by size+2.
 * Returns the payload position + 1. */
u16 FUNC_07A50(u16 size)
{
    u16 si = (u16)(size + 1);
    u16 di;
    NWR16(0xa5e4, 0);
    di = (u16)(NRD16(0x40e4) + NRD16(0xa5e4));
    FUNC_07A3D();
    {
        u16 avail = (u16)(0xffa - NRD16(0xa5e4));
        if ((s16)avail < (s16)si)
            FUNC_04C6F(4, (u16)(si - avail));
    }
    FUNC_04759(di, 4, 0x12fa);
    FUNC_04759(di, 6, 0x4ecf);
    FUNC_04759(di, 8, (u16)(si - 1));
    FUNC_04759(di, 0xa, 1);
    FUNC_04759(di, 0xe, 1);
    NWR16(0xa5e4, (u16)(NRD16(0xa5e4) + si + 1));
    return (u16)(di + 1);
}

/* 0x7afa - the same arena allocation without resetting the cursor
 * (maps the page first and again after computing the destination). */
u16 FUNC_07AFA(u16 size)
{
    u16 si = (u16)(size + 1);
    u16 di;
    FUNC_07A3D();
    di = (u16)(NRD16(0x40e4) + NRD16(0xa5e4));
    FUNC_07A3D();
    {
        u16 avail = (u16)(0xffa - NRD16(0xa5e4));
        if ((s16)avail < (s16)si)
            FUNC_04C6F(4, (u16)(si - avail));
    }
    FUNC_04759(di, 4, 0x12fa);
    FUNC_04759(di, 6, 0x4ecf);
    FUNC_04759(di, 8, (u16)(si - 1));
    FUNC_04759(di, 0xa, 1);
    FUNC_04759(di, 0xe, 1);
    NWR16(0xa5e4, (u16)(NRD16(0xa5e4) + si + 1));
    return (u16)(di + 1);
}

/* ------------------------------------------------------------------ */
/* 0xbe05 - initialize the four far-pointer slots at DS:0xA820..      */
/*   0xA82E: each is a fresh 8-paragraph resource block (0x486B)      */
/*   turned into a far pointer by 0x4BFC.  DS:4318 marks the table    */
/*   as ready.                                                         */
/* ------------------------------------------------------------------ */
void FUNC_0BE05(void) {
    u16 k;
    NWR16(0x4318, 1);
    for (k = 0; k < 4; ++k) {
        u16 s = FUNC_0486B(8);
        u32 p = FUNC_04BFC(s);
        NWR16((u16)(0xa82c - 4 * k), (u16)p);
        NWR16((u16)(0xa82e - 4 * k), (u16)(p >> 16));
    }
}

/* ------------------------------------------------------------------ */
/* 0x15dab - read the resource directory into the block at DS:4D18:   */
/*   open DS:4D6E with `mode`, read 4*DS:4D1A bytes to 0:DS:4D18, close */
/*   the file, clear DS:4D62 and rescan the table (0x14CB0).  Does     */
/*   nothing when no resource block is active (DS:4D66 == 0).          */
/* ------------------------------------------------------------------ */
u16 FUNC_15DAB(u16 mode) {
    if (NRD16(0x4d66) == 0) return 0;
    (void)open_data_file(0x4d6e, mode);
    (void)FUNC_060F4(0, NRD16(0x4d18), (u16)(NRD16(0x4d1a) << 2), 1);
    FUNC_06168();
    NWR16(0x4d62, 0);
    return FUNC_14CB0();
}

/* ------------------------------------------------------------------ */
/* 0x14ce7 - append one entry to the resource directory:               */
/*   ES = DS:4D18 (table), SI = DS:4D12 (cursor), CX = 2*DS:4D1A.      */
/*   When the cursor reached the end, close the table (0x14C92); else  */
/*   store the id word at ES:SI, the type byte at ES:(SI/2 + CX), the  */
/*   second byte at +DS:4D1A, and advance the cursor by two.           */
/* ------------------------------------------------------------------ */
void FUNC_14CE7(u16 id, u16 type, u16 value) {
    u16 es = NRD16(0x4d18);
    u16 si = NRD16(0x4d12);
    u16 cx = (u16)(NRD16(0x4d1a) << 1);
    u16 di;
    if (si == cx) { FUNC_14C92(); return; }
    di = (u16)((si >> 1) + cx);
    mom_wr16(((unsigned)es << 4) + si, id);
    mom_wr8(((unsigned)es << 4) + di, (u8)type);
    di = (u16)(di + NRD16(0x4d1a));
    mom_wr8(((unsigned)es << 4) + di, (u8)value);
    si = (u16)(si + 2);
    NWR16(0x4d12, si);
}

/* ------------------------------------------------------------------ */
/* 0x49fa - initialize the block header at `base` for `index` blocks: */
/*   verify the arena signature (0x46DE), report a shortage, stamp the */
/*   block count at +0xa and the {0x12fa,0x4ecf,count-1,1,...} header  */
/*   at base+1.  Returns base+2 (the block body).                       */
/* ------------------------------------------------------------------ */
u16 FUNC_049FA(u16 base, u16 index) {
    u16 si = (u16)(index + 1);
    u16 di = (u16)(base + 1);
    u16 avail = FUNC_04719(base, 8);
    if (FUNC_046DE(base) == 0)
        FUNC_04C6F(3, si);
    if (avail < si)
        FUNC_04C6F(2, (u16)(si - avail));
    FUNC_04759(base, 0xa, (u16)(si + 1));
    FUNC_04759(di, 4, 0x12fa);
    FUNC_04759(di, 6, 0x4ecf);
    FUNC_04759(di, 8, (u16)(si - 1));
    FUNC_04759(di, 0xa, 1);
    FUNC_04759(di, 0xe, 1);
    return (u16)(di + 1);
}

/* 0x6437 - EMS/sound-driver resource init.
 *   Probes the EMS driver (0x6178), finds the driver handle by matching
 *   the name of each EMS handle against the expected name at 0x4104
 *   (or registers the default name at 0x410c), then records every named
 *   handle 1..0x31 into the 12-byte resource table at 0xa5f2
 *   (name[9], type byte, handle word) up to 0x28 entries.
 *   Errors are reported through 0x7d26 (path string) + fatal_error.
 *   The original's 0x66-byte stack buffer is emulated at 0xbd00.
 */
void FUNC_06437(void) {
    u16 buf = 0xbd00;                  /* [bp-0x66] */
    u16 free_pages, si, ax, dx;

    if (FUNC_06178() == 0) goto error;
    free_pages = FUNC_061D0();
    NWR16(0xa5ee, 0);
    si = 1;
    while (si < free_pages && NRD16(0xa5ee) == 0) {
        if (FUNC_06268(buf, si) != 0 && FUNC_02F9B(buf, 0x4104) == 0)
            NWR16(0xa5ee, si);
        si++;
    }
    NWR16(0x4102, 0);
    if (NRD16(0xa5ee) == 0) {
        NWR16(0xa5ee, FUNC_07766(1, 0x410c, 0));
    } else {
        ax = (u16)(NRD16(0x4102) * 12);
        (void)FUNC_02F79((u16)(0xa5f2 + ax), 0x4104);
        ax = (u16)(NRD16(0x4102) * 12);
        NWR8((u16)(0xa5fb + ax), 0);
        NWR16((u16)(0xa5fc + ax), NRD16(0xa5ee));
        NWR16(0x4102, 1);
    }
    if ((s16)NRD16(0xa5ee) <= 0) goto error;
    NWR16(0xa5f0, 1);
    si = (u16)(NRD16(0xa5ee) + 1);
    while (si < 0x32 && NRD16(0x4102) < 0x28) {
        if (FUNC_06268(buf, si) != 0 && NRD8(buf) != 0) {
            ax = (u16)(NRD16(0x4102) * 12);
            NWR8((u16)(0xa5fb + ax), 0);
            (void)FUNC_02F79((u16)(0xa5f2 + ax), buf);
            NWR16((u16)(0xa5fc + ax), si);
            NWR16(0x4102, (u16)(NRD16(0x4102) + 1));
        }
        si++;
    }
    if (FUNC_061EC() < NRD16(0x4100)) goto error;
    NWR16(0xa5ea, FUNC_07766(5, 0x4116, 1));
    NWR16(0xa5e6, FUNC_07766(4, 0x411f, 1));
    NWR16(0xa5e4, 0);
    return;
error:
#ifdef MOM_USE_SDL2
    /* Host fallback: EMS manager is not fully emulated. Leave resource
     * table/handles empty so lookups miss cleanly instead of using garbage. */
    NWR16(0xa5f0, 0);
    NWR16(0x4102, 0);
    NWR16(0xa5ee, 0);
    NWR16(0xa5ea, 0);
    NWR16(0xa5e6, 0);
    NWR16(0xa5ec, 0);
    return;
#else
    FUNC_07D26(buf);
    fatal_error(buf);
#endif
}

/* 0x11ae5 - read part of a named resource into the EMS window.
 *   a6:a8 = 32-bit byte offset, aA:aC = 32-bit length, aE = first logical
 *   page.  Opens the entry with 0x5c4a, clamps the length to the entry,
 *   seeks and reads 0x4000-byte chunks through consecutive EMS pages. */
#define RES_SCRATCH 0xafeeu   /* [bp-0x12]: 32-bit start (start_lo/hi) */
#define RES_DELTA   0xaff2u   /* [bp-0xe]:  32-bit delta (delta_lo/hi) */
#define RES_ERRBUF  0xb0b4u   /* [bp-0x26]: error message buffer */

void FUNC_11AE5(u16 a6, u16 a8, u16 aA, u16 aC, u16 aE) {
    u16 handle, delta_lo, delta_hi, start_lo, start_hi;
    u16 page, pages, win, chunk, cur_lo, cur_hi;

    if (NRD16(0xa5ea) == 0)
        lbx_error(0xa856, 0xc, 0, 0);
    handle = FUNC_05C4A(0xa856, NRD16(0xa866), RES_SCRATCH, RES_DELTA, 0);
    start_lo = NRD16(RES_SCRATCH);
    start_hi = NRD16(RES_SCRATCH + 2);
    delta_lo = NRD16(RES_DELTA);
    delta_hi = NRD16(RES_DELTA + 2);
    start_lo = (u16)(start_lo + a6);
    start_hi = (u16)(start_hi + a8 + (start_lo < a6 ? 1 : 0));
    {
        u16 old = delta_lo;
        delta_lo = (u16)(delta_lo - a6);
        delta_hi = (u16)(delta_hi - a8 - (old < a6 ? 1 : 0));
    }
    if ((s16)delta_hi <= 0 && !((s16)delta_hi == 0 && delta_lo > 0))
        lbx_error(RES_ERRBUF, 2, NRD16(0xa866), 0);
    if ((s16)aC < (s16)delta_hi || (aC == delta_hi && aA < delta_lo)) {
        delta_hi = aC;
        delta_lo = aA;
    }
    if (FUNC_04E46(start_lo, start_hi, handle) != 0)
        lbx_error(RES_ERRBUF, 2, NRD16(0xa866), 0);
    pages = (u16)(delta_lo / 0x4000);
    if ((u16)(delta_lo % 0x4000) != 0 || delta_hi != 0) pages++;
    win = FUNC_063B6();
    page = aE;
    cur_lo = delta_lo;
    cur_hi = delta_hi;
    chunk = 0x4000;
    while ((s16)cur_hi > 0 || ((s16)cur_hi == 0 && cur_lo >= 0x4000)) {
        u16 old = cur_lo;
        cur_lo = (u16)(cur_lo - 0x4000);
        cur_hi = (u16)(cur_hi - (old < 0x4000 ? 1 : 0));
        FUNC_063C1(NRD16(0xa5ea), page);
        (void)FUNC_04E98(win, chunk, handle);
        page++;
    }
    if ((s16)cur_hi > 0 || ((s16)cur_hi == 0 && cur_lo > 0)) {
        chunk = cur_lo;
        FUNC_063C1(NRD16(0xa5ea), page);
        (void)FUNC_04E98(win, chunk, handle);
    }
}

/* 0x11902 - load the first 0x10 bytes of a named resource into the
 * 0xa7d4 block: register the name at 0xa856 and the entry at 0xa866,
 * read through the EMS window, then store the length words at +0xa/+0xc. */
void FUNC_11902(u16 name, u16 entry) {
    (void)FUNC_02F79(0xa856, name);
    NWR16(0xa866, entry);
    FUNC_11AE5(0, 0, 0x3fac, 0, 0);
    FUNC_062B8(0, NRD16(0xa7d4), 0, 0, 0x10, NRD16(0xa5ea));
    FUNC_04759(NRD16(0xa7d4), 0xa, NRD16(0xa5ea));
    FUNC_04759(NRD16(0xa7d4), 0xc, 0);
}

/* 0x11c86 - read one byte from a resource's EMS payload.
 *   seg describes the resource: +0xa EMS handle, +0xb page base,
 *   +0xc 32-bit offset delta.  The byte address is
 *   (byte[+0xb] << 0xe) + word[+0xc] + 0x10, read through 0x62b8.
 *   Without a handle (byte[+0xa] == 0) the word at +0x10 is returned. */
u16 FUNC_11C86(u16 seg) {
    u16 result;
    u16 di = FUNC_04705(seg, 0xa);
    if (di == 0) {
        result = FUNC_04705(seg, 0x10);
    } else {
        u32 v = FUNC_006E2(FUNC_04705(seg, 0xb), 0xe);
        u16 lo = (u16)v, hi = (u16)(v >> 16);
        u16 ax = FUNC_04719(seg, 0xc);
        u16 bx = (u16)(ax + lo);
        hi = (u16)(hi + (bx < ax ? 1 : 0));
        NWR16(0xafec, 0);              /* [bp-2] scratch byte */
        FUNC_062B8(0xafec, 0, (u16)(bx + 0x10), hi, 1, di);
        result = NRD16(0xafec);
    }
    return result;
}

/* 0x660b - load a named resource file into EMS:
 *   uppercase the name (0x6035), truncate it to 9 characters, reject it
 *   when already registered in the 0xa5f2 table, build "<name>.LBX"
 *   (suffix at 0x4128), size it with 0x4072 and load it in 0x4000-byte
 *   chunks through consecutive EMS pages.  mode 1 reports load errors
 *   through 0x5e76.  Returns the registered EMS handle (0 on failure).
 *   The original's 0x3e/0x1a-byte stack buffers are emulated at
 *   0xc400/0xc440. */
u16 FUNC_0660B(u16 name, u16 mode) {
    u16 nbuf = 0xc400;                 /* [bp-0x3e] */
    u16 pbuf = 0xc440;                 /* [bp-0x2a] */
    u16 found = 0, handle = 0, i;
    u16 fsize_lo, fsize_hi, pages, chunk, page, win, fd;
    u16 cur_lo, cur_hi, acc_lo, acc_hi;

    FUNC_06035(name);
    (void)FUNC_02F79(nbuf, name);
    i = 0;
    while (NRD8((u16)(nbuf + i)) != 0) i++;
    while (i < 9) { NWR8((u16)(nbuf + i), 0); i++; }
    for (i = 0; i < NRD16(0x4102); i++) {
        if (FUNC_02F9B(nbuf, (u16)(0xa5f2 + 12 * i)) == 0) found = 1;
    }
    if (found) lbx_error(nbuf, 0xb, 0, 0);
    if (NRD16(0xa5f0) == 0) return handle;
    if (NRD16(0x4102) >= 0x28) return handle;
    (void)FUNC_02F79(pbuf, nbuf);
    (void)FUNC_02F40(pbuf, 0x4128);
    {
        u32 size = FUNC_04072(pbuf);
        fsize_lo = (u16)size;
        fsize_hi = (u16)(size >> 16);
        if ((fsize_lo | fsize_hi) == 0) return handle;
        pages = (u16)(fsize_lo / 0x4000);
        if ((u16)(fsize_lo % 0x4000) != 0 || fsize_hi != 0) pages++;
        if (mode == 0) {
            if (FUNC_061EC() < (u16)(NRD16(0x4100) + pages)) return 0;
        }
        handle = FUNC_07766(pages, nbuf, mode);
        if (handle == 0) goto tail;
        win = FUNC_063B6();
        page = 0;
        if (win == 0) goto tail;
        fd = FUNC_04E12(pbuf);
        if (fd == 0) goto tail;
        acc_lo = 0; acc_hi = 0; chunk = 0x4000;
        cur_lo = fsize_lo; cur_hi = fsize_hi;
        for (;;) {
            if ((s16)cur_hi > 0 ||
                ((s16)cur_hi == 0 && cur_lo >= 0x4000)) {
                {
                    u16 old = cur_lo;
                    cur_lo = (u16)(cur_lo - 0x4000);
                    cur_hi = (u16)(cur_hi - (old < 0x4000 ? 1 : 0));
                }
                FUNC_063C1(handle, page);
                (void)FUNC_04E98(win, chunk, fd);
                page++;
                acc_lo = (u16)(acc_lo + 0x4000);
                acc_hi = (u16)(acc_hi + (acc_lo < 0x4000 ? 1 : 0));
                continue;
            }
            break;
        }
        if ((s16)cur_hi > 0 || ((s16)cur_hi == 0 && cur_lo > 0)) {
            chunk = cur_lo;
            FUNC_063C1(handle, page);
            (void)FUNC_04E98(win, chunk, fd);
        }
        (void)FUNC_04E32(fd);
    }
tail:
    if (mode == 1) lbx_error(name, 0xf, 0, 0);
    return handle;
}

/* 0x6852 - load a resource entry into EMS by entry index:
 *   name (0x2e buffer) is "<resource>", the second name at [bp+0xc] is the
 *   registration name.  Opens the entry with 0x5c4a, seeks to its start,
 *   allocates ceil(length/0x4000) pages with 0x7766 and reads the data in
 *   0x4000-byte chunks; the last partial chunk is (remaining mod 0x10)
 *   bytes, matching the original's 16-byte record padding.
 *   Returns AX of the last operation (0 on the early exits).
 *   Stack buffers: 0xc480 (0x2e) and 0xc4b0 (0x42). */
u16 FUNC_06852(u16 name, u16 entry, u16 reload, u16 reg_name) {
    u16 nbuf = 0xc480, rbuf = 0xc4b0;
    u16 found = 0, handle = 0, i, fd, pages, win, page;
    u16 start_lo, start_hi, delta_lo, delta_hi;
    u16 rem_lo, rem_hi, cur_lo, cur_hi, chunk, last;
    u16 ax = 0;

    FUNC_06035(name);
    (void)FUNC_02F79(nbuf, name);
    (void)FUNC_02F79(rbuf, reg_name);
    i = 0;
    while (NRD8((u16)(rbuf + i)) != 0) i++;
    while (i < 9) { NWR8((u16)(rbuf + i), 0); i++; }
    for (i = 0; i < NRD16(0x4102); i++) {
        if (FUNC_02F9B(rbuf, (u16)(0xa5f2 + 12 * i)) == 0) found = 1;
    }
    if (found) lbx_error(nbuf, 0xb, 0, 0);
    if (NRD16(0xa5f0) == 0) return ax;
    if (NRD16(0x4102) >= 0x28) return ax;
    fd = FUNC_05C4A(nbuf, entry, 0xc4c0, 0xc4c4, reload);
    start_lo = NRD16(0xc4c0);           /* [bp-0x1a] */
    start_hi = NRD16(0xc4c2);           /* [bp-0x18] */
    delta_lo = NRD16(0xc4c4);           /* [bp-0x16] */
    delta_hi = NRD16(0xc4c6);           /* [bp-0x14] */
    ax = FUNC_04E46(start_lo, start_hi, fd);
    if (ax != 0) lbx_error(nbuf, 2, 0, 0);
    pages = (u16)(delta_lo / 0x4000);
    if ((u16)(delta_lo % 0x4000) != 0 || delta_hi != 0) pages++;
    handle = FUNC_07766(pages, rbuf, 0);
    ax = handle;
    if (handle == 0) goto tail;
    win = FUNC_063B6();
    page = 0;
    if (win == 0) goto tail;
    fd = FUNC_04E12(nbuf);
    if (fd == 0) goto tail;
    cur_lo = delta_lo; cur_hi = delta_hi; chunk = 0x4000;
    for (;;) {
        if ((s16)cur_hi > 0 || ((s16)cur_hi == 0 && cur_lo >= 0x4000)) {
            u16 old = cur_lo;
            cur_lo = (u16)(cur_lo - 0x4000);
            cur_hi = (u16)(cur_hi - (old < 0x4000 ? 1 : 0));
            FUNC_063C1(handle, page);
            ax = FUNC_04E98(win, chunk, fd);
            page++;
            rem_lo = cur_lo; rem_hi = cur_hi;
            continue;
        }
        break;
    }
    if ((s16)cur_hi > 0 || ((s16)cur_hi == 0 && cur_lo > 0)) {
        last = FUNC_00643((u16)(((u32)cur_hi << 16) | cur_lo), 0x10);
        FUNC_063C1(handle, page);
        ax = FUNC_04E98(win, last, fd);
    }
    (void)FUNC_04E32(fd);
tail:
    return ax;
}

/* 0x6a80 - load part of a resource entry into EMS with an offset and a
 *   length limit:
 *   a6 = resource name, a8 = entry, aA = reload, aC = registration name,
 *   aE:a10 = byte offset, a12:a14 = maximum length.
 *   After 0x5c4a the offset is added to the entry start and subtracted
 *   from the entry length, which is clamped to the maximum; then the data
 *   is read in 0x4000-byte chunks (last chunk = remaining mod 0x10).
 *   The registration call's third argument is stale in the original
 *   (only two words are pushed); it is modelled as 0 here.
 *   Stack buffers: 0xc500 (0x2e) and 0xc530 (0x42); start/delta at
 *   0xc560/0xc564. */
u16 FUNC_06A80(u16 name, u16 entry, u16 reload, u16 reg_name,
               u16 off_lo, u16 off_hi, u16 len_lo, u16 len_hi) {
    u16 nbuf = 0xc500, rbuf = 0xc530;
    u16 found = 0, handle = 0, i, fd, pages, win, page;
    u16 start_lo, start_hi, delta_lo, delta_hi;
    u16 cur_lo, cur_hi, chunk, last;
    u16 ax = 0;

    /* argument recorder kept for the 0x6a35/0x6a5a shuffle tests */
    stub_6a80_args[0] = name; stub_6a80_args[1] = entry;
    stub_6a80_args[2] = reload; stub_6a80_args[3] = reg_name;
    stub_6a80_args[4] = off_lo; stub_6a80_args[5] = off_hi;
    stub_6a80_args[6] = len_lo; stub_6a80_args[7] = len_hi;
    stub_6a80_calls++;

    FUNC_06035(name);
    (void)FUNC_02F79(nbuf, name);
    (void)FUNC_02F79(rbuf, reg_name);
    i = 0;
    while (NRD8((u16)(rbuf + i)) != 0) i++;
    while (i < 9) { NWR8((u16)(rbuf + i), 0); i++; }
    for (i = 0; i < NRD16(0x4102); i++) {
        if (FUNC_02F9B(rbuf, (u16)(0xa5f2 + 12 * i)) == 0) found = 1;
    }
    if (found) lbx_error(nbuf, 0xb, 0, 0);
    if (NRD16(0xa5f0) == 0) return ax;
    if (NRD16(0x4102) >= 0x28) return ax;
    fd = FUNC_05C4A(nbuf, entry, 0xc560, 0xc564, reload);
    start_lo = NRD16(0xc560);
    start_hi = NRD16(0xc562);
    delta_lo = NRD16(0xc564);
    delta_hi = NRD16(0xc566);
    {
        u16 old = start_lo;
        start_lo = (u16)(start_lo + off_lo);
        start_hi = (u16)(start_hi + off_hi + (start_lo < old ? 1 : 0));
        old = delta_lo;
        delta_lo = (u16)(delta_lo - off_lo);
        delta_hi = (u16)(delta_hi - off_hi - (old < off_lo ? 1 : 0));
    }
    if ((s16)delta_hi <= 0 && !((s16)delta_hi == 0 && delta_lo > 0))
        lbx_error(nbuf, 2, entry, 0);
    if ((s16)len_hi < (s16)delta_hi ||
        (len_hi == delta_hi && len_lo < delta_lo)) {
        delta_hi = len_hi;
        delta_lo = len_lo;
    }
    ax = FUNC_04E46(start_lo, start_hi, fd);
    if (ax != 0) lbx_error(nbuf, 2, entry, 0);
    pages = (u16)(delta_lo / 0x4000);
    if ((u16)(delta_lo % 0x4000) != 0 || delta_hi != 0) pages++;
    handle = FUNC_07766(pages, rbuf, 0);
    ax = handle;
    if (handle == 0) {
        lbx_error(nbuf, 0xc, 0, 0);
        return ax;
    }
    win = FUNC_063B6();
    page = 0;
    if (win == 0) return ax;
    fd = FUNC_04E12(nbuf);
    if (fd == 0) return ax;
    cur_lo = delta_lo; cur_hi = delta_hi; chunk = 0x4000;
    for (;;) {
        if ((s16)cur_hi > 0 || ((s16)cur_hi == 0 && cur_lo >= 0x4000)) {
            u16 old = cur_lo;
            cur_lo = (u16)(cur_lo - 0x4000);
            cur_hi = (u16)(cur_hi - (old < 0x4000 ? 1 : 0));
            FUNC_063C1(handle, page);
            ax = FUNC_04E98(win, chunk, fd);
            page++;
            continue;
        }
        break;
    }
    if ((s16)cur_hi > 0 || ((s16)cur_hi == 0 && cur_lo > 0)) {
        last = FUNC_00643((u16)(((u32)cur_hi << 16) | cur_lo), 0x10);
        FUNC_063C1(handle, page);
        ax = FUNC_04E98(win, last, fd);
    }
    (void)FUNC_04E32(fd);
    return ax;
}
