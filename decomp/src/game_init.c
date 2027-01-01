/* 0x03209 - the game's main setup / scenario-menu driver.
 *
 * Span: 0x3209..0x35d8 (~1.4 KB).  Called once from the program entry with
 * three CS-global arguments: FUNC_03209([0x84], [0x86], [0x88]).
 *
 * Two switch tables live in the code segment and were decoded from the image:
 *   CS:0x40a (linear 0x360a) keys, CS:0x422 (0x3622) near jump targets
 *   CS:0x3da (linear 0x35da) keys, CS:0x3f2 (0x35f2) near jump targets
 * Both map a value read from the config block (DS:0x87a6 / DS:0x87ac) to a
 * small menu index.  The second switch also fills three result variables.
 *
 * Confidence: medium-high.  The control flow, locals and all calls are
 * recovered; callees that are not yet decompiled remain explicit stubs.
 */
#include "mom.h"
#include <stdlib.h>
#include <stdio.h>

/* --- callees not yet reconstructed (stubbed in stubs.c / elsewhere) --- */
void FUNC_21844(void);
void FUNC_07D6D(u16 a, u16 b, u16 c, u16 d, u16 e, u16 f,
                u16 g, u16 h, u16 i, u16 j, u16 k);
void FUNC_21C30(u16 v);
void FUNC_0BE7A(u16 a, u16 b, u16 c);
void FUNC_0C4F4(void);
void FUNC_21C60(void);
void FUNC_21CD5(void);
void FUNC_203BD(u16 v);
void FUNC_21800(u16 v);
u16 FUNC_0422E(void);
void FUNC_218D4(void);
void FUNC_2189D(void);

/* 0x6072 - store global. */
void FUNC_06072(u16 v) { NWR16(0xa5c4, v); }
/* 0x7d1b - store global. */
void FUNC_07D1B(u16 v) { NWR16(0xa7d2, v); }
/* 0x15e46 - set flag. */
void FUNC_15E46(void) { NWR16(0x4d44, 1); }

/* First switch: config key -> menu index (from CS:0x40a/0x422 tables). */
static u16 first_switch(u16 key) {
    static const u16 keys[] = {
        0x0000, 0x0001, 0x0010, 0x0012, 0x0018, 0x0019,
        0x0020, 0x0021, 0x0022, 0x0030, 0x0031, 0x0038
    };
    static const u16 vals[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 9, 10 };
    unsigned i;
    for (i = 0; i < 12; ++i)
        if (key == keys[i]) return vals[i];
    return 0;              /* not found: 3293 -> 32de with si unchanged */
}

/* Second switch: config key -> index; also fills *v1,*v2,*v3,*v_b,*di. */
static u16 second_switch(u16 key, u16 *v1, u16 *v2, u16 *v3,
                         u16 *v_b, u16 *di) {
    static const u16 keys[] = {
        0x0000, 0x0001, 0x0010, 0x0012, 0x0018, 0x0019,
        0x0020, 0x0021, 0x0022, 0x0030, 0x0031, 0x0038
    };
    static const u16 vals[] = { 0, 1, 0, 3, 4, 5, 6, 7, 8, 9, 9, 10 };
    unsigned i;
    u16 m = 0;             /* bp-0xc */
    for (i = 0; i < 12; ++i) {
        if (key != keys[i]) continue;
        m = vals[i];
        switch (i) {
        case 0: case 1: case 2: case 9: case 10: case 11:
            *v1 = 0xffff; *v2 = 0xffff; *v3 = 0xffff;   /* 3332 */
            break;
        case 5:
            *v_b = *v2; *di = *v3;                      /* 335f..3365 */
            break;
        case 6: case 7:
            *v1 = 0xffff;                               /* 3376 */
            break;
        default:
            break;
        }
        return m;
    }
    return 0;              /* 3327 -> 3394, no locals changed */
}

/* 0xbe7a - load palette/resource pointers and copy palette range. */
void FUNC_0BE7A(u16 a6, u16 a8, u16 a10) {
    u16 l2, l4;
    u16 src_seg, dst_seg;
    u16 di, bx, si, cx;

    NWR16(0xa7f2, FUNC_04F42(0xa7e0, (u16)(a6 + 2), NRD16(0xa7f4)));
#ifdef MOM_USE_SDL2
    /* SDL workaround: font/palette resource loads can be corrupted in host
     * no-EMS mode; load palette bytes directly from FONTS.LBX when possible. */
    {
        char name[16]; int i; FILE *fp;
        for(i=0;i<12;i++){ name[i]=(char)NRD8((u16)(0xa7e0+i)); if(!name[i]) break;} name[i]=0;

        if (name[0]=='F' && name[1]=='O' && name[2]=='N' && name[3]=='T' && name[4]=='S') {
            fp = fopen("FONTS.LBX", "rb");
            if (!fp) fp = fopen("fonts.lbx", "rb");

            if (fp) {
                unsigned char hdr[8];
                u16 count, ent = (u16)(a6 + 2);
                if (fread(hdr,1,8,fp)==8) {
                    count = (u16)(hdr[0] | (hdr[1]<<8));
                    if (ent < count) {
                        unsigned char ents[8];
                        unsigned o0,o1;
                        fseek(fp, 8 + ent*4, SEEK_SET);
                        if (fread(ents,1,8,fp)==8) {
                            o0 = (unsigned)ents[0] | ((unsigned)ents[1]<<8) | ((unsigned)ents[2]<<16) | ((unsigned)ents[3]<<24);
                            o1 = (unsigned)ents[4] | ((unsigned)ents[5]<<8) | ((unsigned)ents[6]<<16) | ((unsigned)ents[7]<<24);
                            if (o1 > o0) {
                                unsigned sz = o1-o0; unsigned j; unsigned char *buf = (unsigned char *)malloc(sz);
                                if (buf) {
                                    fseek(fp, (long)o0, SEEK_SET);
                                    if (fread(buf,1,sz,fp) == sz) {
                                        u16 seg = NRD16(0xa7f2);
                                        for (j=0;j<sz;j++) mom_wr8(((unsigned)seg<<4)+j, buf[j]);
                                        /* Also program DAC directly (host/SDL) so palette is visible
                                         * even if palette-buffer copies get corrupted.
                                         * Only for the palette entry (a6==0 => entry 2), not font entries. */
                                        if (a6 == 0 && sz >= 768) {
                                            for (j = 0; j + 2 < sz && j / 3 < 256; j += 3) {
                                                vga_out(0x3c8, (u8)(j / 3));
                                                vga_out(0x3c9, buf[j]);
                                                vga_out(0x3c9, buf[j + 1]);
                                                vga_out(0x3c9, buf[j + 2]);
                                            }
                                        }
                                    }
                                    free(buf);
                                }
                            }
                        }
                    }
                }
                fclose(fp);
            }
        }
    }
#endif
    NWR16(0xa81e, (u16)(NRD16(0xa7f2) + 0x30));
    NWR16(0xa81c, (u16)(NRD16(0xa81e) + 0x10));
    NWR16(0xa81a, (u16)(NRD16(0xa81c) + 0x10));
    NWR16(0xa7d8, (u16)(NRD16(0xa81a) + 0x100));

    if (a8 == 0xffff) { l4 = 0; l2 = 0x100; }
    else { l4 = a8; l2 = (u16)(a10 - a8 + 1); }

    di = l4;
    bx = (u16)(di + 0x300);
    si = (u16)(di * 3);
    cx = l2;
    src_seg = NRD16(0xa7f2);
    dst_seg = NRD16(0xa7de);
    while (cx--) {
        u8 v;
        v = mom_rd8(((unsigned)src_seg << 4) + si); si++;
        if (v != mom_rd8(((unsigned)dst_seg << 4) + di)) mom_wr8(((unsigned)dst_seg << 4) + bx, 1);
        mom_wr8(((unsigned)dst_seg << 4) + di, v); di++;
        v = mom_rd8(((unsigned)src_seg << 4) + si); si++;
        if (v != mom_rd8(((unsigned)dst_seg << 4) + di)) mom_wr8(((unsigned)dst_seg << 4) + bx, 1);
        mom_wr8(((unsigned)dst_seg << 4) + di, v); di++;
        v = mom_rd8(((unsigned)src_seg << 4) + si); si++;
        if (v != mom_rd8(((unsigned)dst_seg << 4) + di)) mom_wr8(((unsigned)dst_seg << 4) + bx, 1);
        mom_wr8(((unsigned)dst_seg << 4) + di, v); di++;
        bx++;
    }

    ui_init_template(0, 0, 0, 0);
    if (a8 == 0xffff) FUNC_0C097(0, 0xff);
    else FUNC_0C097(a8, a10);
}

/* 0x7d6d - init VGA/resources/config (partial). */
void FUNC_07D6D(u16 a6, u16 a8, u16 a10, u16 a12, u16 a14, u16 a16,
                u16 a18, u16 a20, u16 a22, u16 a24, u16 a26) {
    (void)a8;(void)a12;(void)a14;(void)a16;(void)a18;(void)a20;(void)a22;(void)a24;(void)a26;
    FUNC_04658();
    FUNC_06437();
    vga_mode13h_init();
    if (a6 == 0xffff) {
        FUNC_07E64(0x41ba);
        FUNC_1FD15(0, 0, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff);
        FUNC_1B8B1(1);
    } else {
        FUNC_07E64(a10);
        FUNC_1FD15(a12, a8, a14, a16, a18, a20, a22, a24, a26, 0xffff, 0xffff);
        FUNC_1B8B1(a6);
    }
    FUNC_0CC59();
    (void)FUNC_0E4CC();
}

/* 0x372a - load menu resources / sprite table. */
void FUNC_0372A(void) {
    u16 si;
    FUNC_065F8(0x28a7);
    NWR16(0x52e8, FUNC_04F26(0x28a7, 0));
    NWR16(0x52f0, FUNC_04F26(0x28b0, 1));
    NWR16(0x52be, FUNC_04F26(0x28b0, 2));
    NWR16(0x52c2, FUNC_04F26(0x28b0, 5));
    NWR16(0x52ec, FUNC_04F26(0x28b0, 4));
    NWR16(0x52ba, FUNC_04F26(0x28b0, 3));
    NWR16(0x52f4, FUNC_04F26(0x28a7, 5));
    FUNC_065F8(0x28b7);
    for (si = 0; si < 0x0e; ++si)
        NWR16((u16)(0x52c6 + si * 2), FUNC_04F26(0x28b7, si));
    FUNC_065F8(0x28bf);
}

/* 0x3e94 - build far pointer from resource (table/size). */
void FUNC_03E94(void) {
    u32 p = FUNC_04BFC(FUNC_04F7C(0x28d2, 0, 0, 0x0302, 6));
    NWR16(0x5bac, (u16)(p & 0xffff));
    NWR16(0x5bae, (u16)(p >> 16));
}

/* 0x3ec1 - build far pointer from resource (table/size). */
void FUNC_03EC1(void) {
    u32 p = FUNC_04BFC(FUNC_04F7C(0x28bf, 0, 0, 0x00d7, 0x24));
    NWR16(0x662c, (u16)(p & 0xffff));
    NWR16(0x662e, (u16)(p >> 16));
}

/* 0x363f - main menu loop. */
void FUNC_0363F(void) {
    const u16 BUF_OFF = 0xa200;
    u16 h;
    u16 res;
    u16 done = 0;

    if (FUNC_0418C(0x27ff, BUF_OFF) == 0)
        FUNC_04365(0x280a);
    h = FUNC_0214A(0x27ff, 0x2836);
    FUNC_02240(0x87a4, 0x12, 1, h);
    FUNC_01E8D(h);

    NWR16(0x64ae, 1);
    NWR16(0x52fc, 0xffff);
    FUNC_15E46();

    while (!done) {
        FUNC_0930B(0);
        FUNC_15E89();
        res = FUNC_037EA();
        FUNC_15E89();
        NWR16(0x64ae, 0);
        switch (res) {
        case 0:
            FUNC_20831();
            FUNC_218CA(8);
            NWR16(0x290a, 0xffff);
            break;
        case 1:
            FUNC_218D4();
            break;
        case 2:
            FUNC_2189D();
            NWR16(0x290a, 0xffff);
            break;
        case 3:
            done = 1;
            NWR16(0x290a, 0xffff);
            break;
        case 4:
            /* 0x21D05 is mapped as data (MOM_RT_MSG_TABLE) in interior.h; skip. */
            FUNC_21CD5();
            break;
        default:
            break;
        }
    }
    FUNC_04365(0x2880);
}

void FUNC_03209(u16 a6, u16 a8, u16 aa) {
    u8  buf[92];           /* bp-0x5c */
    u16 h;                 /* bp-4 */
    u16 v_a, v_b;          /* bp-8, bp-a */
    u16 m2 = 0;            /* bp-c */
    u16 v1, v2, v3;        /* bp-e, bp-10, bp-12 */
    u16 key1, key2;
    u16 si, di = 0xffff;
    u16 i;
    /* The original passes near stack offsets (bp-0x5c / bp-0x3e).  A flat
     * C model has no DS-relative stack, so use synthetic slot IDs. */
    const u16 BUF_OFF = 0xa100, TMP_OFF = 0xa140;

    mom_wr16(0x4100, 0x9e);                       /* CS global flag */

    /* read/setup the config block: 3217 pushes buffer then 0x27ff */
    if (FUNC_0418C(0x27ff, BUF_OFF) == 0)
        FUNC_04365(0x280a);                       /* 322a error path */

    h = FUNC_0214A(0x27ff, 0x2836);               /* open config file */
    FUNC_02240(0x87a4, 0x12, 1, h);               /* read 0x12 bytes */
    FUNC_01E8D(h);                                /* close */
    FUNC_21844();

    v_a  = NRD16(0x87a4);
    v_b  = NRD16(0x87a8);
    key1 = NRD16(0x87a6);
    si = first_switch(key1);
    if (si >= 9) {                                 /* 32de */
        FUNC_08653(0x2839);
        FUNC_03F22();                              /* already decompiled */
        FUNC_03F48(2);
    }

    v1 = NRD16(0x87aa);
    v2 = NRD16(0x87ae);
    v3 = NRD16(0x87b0);
    key2 = NRD16(0x87ac);
    m2 = second_switch(key2, &v1, &v2, &v3, &v_b, &di);
    if (si == 2) m2 = 2;                           /* 3394 */

    /* clamp [0x87f8] into 0..2 and mark [0x87fa] */
    if (NRD16(0x87f8) > 2 || NRD16(0x87f8) < 0) NWR16(0x87f8, 0);
    NWR16(0x87fa, 1);

    /* build the per-scenario name/copy list for i = 1..9 */
    for (i = 1; i <= 9; ++i) {
        u16 off = (u16)(i * 2);
        if (NRD16((u16)(0x21d10 - 0x77fe + off)) == 0)
            continue;                              /* 33cc -> 3478 */
        (void)FUNC_02612((s16)i, BUF_OFF, 10);
        FUNC_02F79(TMP_OFF, 0x2859);
        FUNC_02F40(TMP_OFF, BUF_OFF);
        FUNC_02F40(TMP_OFF, 0x285e);
        (void)FUNC_0418C(BUF_OFF, TMP_OFF);
        if (buf[0] != 0) continue;                 /* 3422 */
        NWR16((u16)(0x21d10 - 0x77fe + off), 0);   /* mark handled */
        FUNC_02F79((u16)(0x8800 + i * 20), 0x2077);
        h = FUNC_0214A(0x286d, 0x2863);
        FUNC_02417(0x87d4, 0x1d2, 1, h);
        FUNC_01E8D(h);
    }

    /* final presentation and state */
    FUNC_07D1B(0x0a8c);
    FUNC_06072(0x0247);
    NWR16(0x87fa, 1);
    NWR16(0x87f8, 2);
    FUNC_07D6D(0x87fa, 0x87f8, 0x2870, si, v_a, v_b, di,
               m2, v1, v2, v3);
    FUNC_0DFDE();                                  /* already decompiled */
    FUNC_21C30(0x17d4);
    FUNC_15E46();
    FUNC_0BE7A(0, 0xffff, 0);
    FUNC_0C4F4();

    /* 'JENNY' easter-egg check on the second argument's string at +2 */
    {
        u16 p = NRD16(a8 + 2);
        if (mom_rd8(p) != 'J' || mom_rd8(p + 1) != 'E' ||
            mom_rd8(p + 2) != 'N' || mom_rd8(p + 3) != 'N' ||
            mom_rd8(p + 4) != 'Y')
            FUNC_21C60();
    }

    FUNC_0372A();
    FUNC_03E94();
    FUNC_03EC1();
    FUNC_21CD5();
    FUNC_086BC(0, 0, 0x13f, 0xc7, 0);
    (void)FUNC_0E4BA();                            /* already decompiled */
    FUNC_086BC(0, 0, 0x13f, 0xc7, 0);
    (void)FUNC_0E4CC();                            /* already decompiled */
    FUNC_20831();
    {
        FUNC_04F26(0x287a, 0x68);                   /* already decompiled */
        u16 local2 = 0;                             /* bp-2: AX from 4f26 */
        if (NRD16(0x87d6) == 1)
            FUNC_203BD(local2);
    }
    FUNC_0BE7A(0, 0xffff, 0);
    FUNC_0C4F4();
    FUNC_0363F();
    FUNC_21800(8);
    FUNC_0422E();
    (void)a6; (void)aa;
}
