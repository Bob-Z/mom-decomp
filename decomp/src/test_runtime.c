/* Loads MAGIC.EXE and checks the hand-decompiled routines against data
 * taken from the real binary.  Run with: make check */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "mom.h"

static int load_image(const char *path, unsigned size) {
    FILE *f = fopen(path, "rb");
    unsigned hdr = 0;
    size_t n;
    if (!f) { perror(path); return -1; }
    if (fseek(f, 8, SEEK_SET) != 0) { fclose(f); return -1; }
    if (fread(&hdr, 2, 1, f) != 1) { fclose(f); return -1; }
    hdr *= 16;                         /* e_cparhdr is in paragraphs */
    if (fseek(f, (long)hdr, SEEK_SET) != 0) { fclose(f); return -1; }
    n = fread(mom_image, 1, size, f);
    fclose(f);
    printf("loaded %zu bytes of %s image (header %#x)\n", n, path, hdr);
    return n == size ? 0 : -1;
}

/* callback used to observe exec_program's dispatch */
static u16 recorded_handler_args[3];
static u16 recorded_handler_calls;
static u16 record_handler(u16 program_path, u16 cmd_tail, u16 env_block) {
    recorded_handler_args[0] = program_path;
    recorded_handler_args[1] = cmd_tail;
    recorded_handler_args[2] = env_block;
    recorded_handler_calls++;
    return 0x1234;
}

/* literal transcription of the 0x136B9 assembly: shr dx,1/rcr bx,1 pairs,
 * xors after shifts 1,2,4,6, xor al,dh, then the rcl/rcr state update.
 * Used as an independent model for the factored C implementation. */
static void naive_lfsr(u16 *lo, u16 *hi, u16 max, u16 *out) {
    u16 si = *lo, di = *hi, ax, bx, dx, carry, acc;
    int n, i;
    if (max == 0) max = 1;
    acc = 0;
    for (n = 0; n < 9; ++n) {
        ax = si; bx = si; dx = di;
        for (i = 0; i < 7; ++i) {
            carry = dx & 1; dx >>= 1;
            bx = (u16)((bx >> 1) | (carry << 15));
            if (i == 0 || i == 1 || i == 3 || i == 5) ax ^= bx;
        }
        ax = (u16)((ax & 0xff00) | ((ax & 0xff) ^ ((dx >> 8) & 0xff)));
        dx = ax;
        carry = dx & 1; dx >>= 1;          /* rcl [bp-2] (result unused) */
        acc = (u16)((acc << 1) | carry);
        carry = ax & 1; ax >>= 1;          /* shr ax,1 */
        {
            u16 ndi = (u16)((di >> 1) | (carry << 15));    /* rcr di */
            u16 nsi = (u16)((si >> 1) | ((di & 1) << 15)); /* rcr si */
            di = ndi; si = nsi;
        }
    }
    if (si == 0 && di == 0) si = 0x30be;
    *lo = si; *hi = di;
    ax = (u16)(si & 0x3ff);
    while (ax >= max) ax = (u16)(ax - max);
    *out = ax;
}

int main(void) {
    int fail = 0;
    u16 s = 0x2880;   /* near pointer to "Thank you for playing..." */
    u16 n;
    char buf[64];
    int i;

    if (load_image("../../MAGIC.EXE", MAGIC_IMAGE_SIZE) != 0 &&
        load_image("../../original/MAGIC.EXE", MAGIC_IMAGE_SIZE) != 0) return 1;

    n = FUNC_02FDB(s);
    printf("strlen(0x2880) = %u\n", n);
    if (n != (u16)strlen("Thank you for playing Master of Magic!")) {
        printf("FAIL: strlen\n"); fail = 1;
    }

    /* strcpy into a scratch part of the image */
    {
        u16 dst = 0x0100;
        (void)FUNC_02F79(dst, s);
        for (i = 0; i < (int)n; ++i) buf[i] = (char)NRD8(dst + i);
        buf[n] = 0;
        printf("strcpy -> %s\n", buf);
        if (strcmp(buf, "Thank you for playing Master of Magic!")) {
            printf("FAIL: strcpy\n"); fail = 1;
        }
        /* strcat */
        (void)FUNC_02F40(dst, 0x28a7);   /* "MAINSCRN" */
        for (i = 0; i < (int)n + 8; ++i) buf[i] = (char)NRD8(dst + i);
        buf[n + 8] = 0;
        printf("strcat -> %s\n", buf);
    }

    /* strncpy: 8 bytes of "MAINSCRN" */
    {
        u16 dst = 0x400;
        (void)FUNC_02FF5(dst, 0x28a7, 8);
        for (i = 0; i < 8; ++i) buf[i] = (char)NRD8(dst + i);
        buf[8] = 0;
        printf("strncpy(8) -> %s\n", buf);
        if (strcmp(buf, "MAINSCRN")) { printf("FAIL: strncpy\n"); fail = 1; }
    }
    /* strupr in place: copy "abc" then uppercase */
    {
        NWR8(0x600, 'a'); NWR8(0x601, 'b'); NWR8(0x602, 'c'); NWR8(0x603, 0);
        (void)FUNC_03021(0x600);
        printf("strupr -> %c%c%c\n", (char)NRD8(0x600), (char)NRD8(0x601), (char)NRD8(0x602));
        if (NRD8(0x600) != 'A') { printf("FAIL: strupr\n"); fail = 1; }
    }

    printf("stricmp(0x2880, 0x2880) = %d\n", FUNC_02F9B(s, s));
    if (FUNC_02F9B(s, s) != 0) { printf("FAIL: stricmp\n"); fail = 1; }

    /* ltoa(letter=0x57, flags=1, base=10, dst=0x200, lo=12345, hi=0) */
    {
        u16 dst = 0x200;
        (void)FUNC_00976(0x57, 1, 10, dst, 12345, 0);
        for (i = 0; i < 6; ++i) buf[i] = (char)NRD8(dst + i);
        buf[6] = 0;
        printf("ltoa(12345) = %s\n", buf);
        if (strcmp(buf, "12345")) { printf("FAIL: ltoa\n"); fail = 1; }
    }

    /* ltoa hex letters: the letter argument is the char for digit 10 */
    {
        u16 dst = 0x210;
        (void)FUNC_00976(0x61, 0, 16, dst, 0xab, 0);
        for (i = 0; i < 3; ++i) buf[i] = (char)NRD8(dst + i);
        buf[3] = 0;
        printf("ltoa(0xab) = %s\n", buf);
        if (strcmp(buf, "ab")) { printf("FAIL: ltoa hex\n"); fail = 1; }
    }

    /* checksum: set CS:0x2c4 to the value the real loader stores */
    mom_wr16(0x2c4, 0x21d1);
    FUNC_00176();
    printf("checksum routine executed\n");

    /* peek/poke family: use DS segment 0x21d1 */
    {
        u16 seg = 0x21d1, off = 0x1000;
        if (FUNC_04705(seg, 0x2880) != 'T') { printf("FAIL: peekb string\n"); fail = 1; }
        FUNC_04744(seg, off, 0x5a);
        if (FUNC_04705(seg, off) != 0x5a) { printf("FAIL: pokeb\n"); fail = 1; }
        FUNC_04759(seg, off, 0x1234);
        if (FUNC_04719(seg, off) != 0x1234) { printf("FAIL: pokew\n"); fail = 1; }
        FUNC_0476E(seg, off, 0x89abcdefu);
        if (FUNC_0472B(seg, off) != 0x89abcdefu) { printf("FAIL: peekdw\n"); fail = 1; }
        printf("peek/poke family OK\n");
    }

    /* 32x32 multiply (low 32 bits) */
    if (FUNC_005FE(0x9c733bd4u, 0x4b8e676cu) != 0xa9478970u) {
        printf("FAIL: long multiply\n"); fail = 1;
    } else printf("long multiply OK\n");

    /* 32-bit division helpers */
    {
        u32 q = FUNC_00634(1000, 7);
        u32 r = FUNC_00643(1000, 7);
        /* flags bit0 clear = signed (the thunks 0x634/0x643 pass 0/2);
         * bit0 set = unsigned. */
        u32 sq = FUNC_0064E((u32)(-1000), 7, 0);
        u32 sr = FUNC_0064E((u32)(-1000), 7, 2);
        u32 uq = FUNC_0064E((u32)(-1000), 7, 1);
        printf("ldiv(1000,7)=%u lmod=%u signed=%u/%u\n", q, r, sq, sr);
        if (q != 142 || r != 6) { printf("FAIL: ldiv/lmod\n"); fail = 1; }
        if (sq != (u32)(-142) || sr != (u32)(-6)) { printf("FAIL: signed div\n"); fail = 1; }
        if (uq != ((u32)(-1000) / 7)) { printf("FAIL: unsigned div\n"); fail = 1; }
        if (FUNC_00634((u32)(-1000), (u32)(-7)) != 142) {
            printf("FAIL: signed div neg\n"); fail = 1;
        }
        if (FUNC_00634(0x12345678u, 0x100u) != 0x123456u ||
            FUNC_00643(0x12345678u, 0x100u) != 0x78u) {
            printf("FAIL: 32-bit divide loop\n"); fail = 1;
        }
    }

    /* 32-bit shifts on DX:AX */
    {
        u32 v = 0x00123450u;
        if (FUNC_006E2(0x00012345u, 4) != v) { printf("FAIL: lsl\n"); fail = 1; }
        if (FUNC_00703(v, 4) != 0x00012345u) { printf("FAIL: lsr\n"); fail = 1; }
        if (FUNC_006E2(0x12345u, 20) != (u32)(0x12345u << 20)) { printf("FAIL: lsl>=16\n"); fail = 1; }
        if (FUNC_00703(0x12345000u, 20) != (0x12345000u >> 20)) { printf("FAIL: lsr>=16\n"); fail = 1; }
        printf("32-bit shifts OK\n");
    }

    /* itoa wrappers */
    {
        u16 dst = 0x700;
        (void)FUNC_02612(-123, dst, 10);
        for (i = 0; i < 4; ++i) buf[i] = (char)NRD8(dst + i);
        buf[4] = 0;
        printf("itoa(-123) = %s\n", buf);
        if (strcmp(buf, "-123")) { printf("FAIL: itoa\n"); fail = 1; }
    }

    /* mouse position globals */
    FUNC_14542(10, 20);
    if (FUNC_1452C() != 10 || FUNC_14537() != 20) { printf("FAIL: mouse\n"); fail = 1; }
    else printf("mouse position OK\n");

    /* font text width: fake font table in the data segment */
    {
        u16 seg = 0x21d1;
        int j;
        NWR16(0xa816, seg);
        mom_wr16((seg << 4) + 0x48, 1);          /* spacing = 1 */
        for (j = 0; j < 0x5e; ++j)
            mom_wr8((seg << 4) + 0x4a + j, 5);   /* every glyph width 5 */
        NWR8(0x800, 'A'); NWR8(0x801, 'B'); NWR8(0x802, 0);
        printf("text width \"AB\" = %u\n", FUNC_0AF46(0x800));
        if (FUNC_0AF46(0x800) != 11) { printf("FAIL: text width\n"); fail = 1; }
    }

    /* mouse hit-test: one record at DS:0x9000 covering (10,20)-(30,40) */
    {
        u16 rec = 0x9000;
        NWR16(0x43b0, rec);
        NWR16(0x4398, 1);
        NWR16(rec + 0, 7); NWR16(rec + 2, 9);
        NWR16(rec + 4, 10); NWR16(rec + 6, 20);
        NWR16(rec + 8, 30); NWR16(rec + 0xa, 40);
        FUNC_13F82(15, 25);
        printf("hit region = %u id = %u\n", FUNC_13FDC(), FUNC_13FE7());
        if (FUNC_13FDC() != 7 || FUNC_13FE7() != 9) { printf("FAIL: hit test\n"); fail = 1; }
    }

    /* video page helpers */
    {
        NWR16(0x41c6, 0);
        printf("video page segment = %#x\n", FUNC_0E4CC());
        if (NRD16(0x41c4) != 0xa400) { printf("FAIL: video page\n"); fail = 1; }
        FUNC_0E4F1();
        if (NRD16(0x41c6) != 1) { printf("FAIL: video flip\n"); fail = 1; }
    }

    /* flag getters/setters and event counters */
    FUNC_0DFDE();
    if (FUNC_0DFE9() != 1) { printf("FAIL: flag\n"); fail = 1; }
    NWR16(0x439e, 11); NWR16(0x43a0, 12); NWR16(0x43a2, 13);
    if (FUNC_14583() != 11 || FUNC_1458E() != 12 || FUNC_14599() != 13) {
        printf("FAIL: mouse getters\n"); fail = 1;
    }
    NWR16(0x439c, 3); NWR16(0x43a4, 4);
    if (FUNC_145A4() != 3 || NRD16(0x439c) != 0 ||
        FUNC_145B5() != 4 || NRD16(0x43a4) != 0) {
        printf("FAIL: get/clear\n"); fail = 1;
    }

    /* viewport shadow globals */
    NWR16(0x3d54, 0x1234);
    FUNC_04787();
    if (NRD16(0x948e) != 0x1234) { printf("FAIL: 4787\n"); fail = 1; }
    NWR16(0x948e, 0x5678);
    FUNC_04792();
    if (NRD16(0x3d54) != 0x5678) { printf("FAIL: 4792\n"); fail = 1; }
    if (FUNC_047AE(0x1000) != 0x9590 || NRD16(0x3d54) != 0x1100) {
        printf("FAIL: 47ae\n"); fail = 1;
    }

    /* keyboard scancode mapper */
    bios_set_test_key(0x011b);
    if (FUNC_142CD() != 0x1b) { printf("FAIL: key ESC\n"); fail = 1; }
    bios_set_test_key(0x4be0);
    if (FUNC_142CD() != 1) { printf("FAIL: key Left\n"); fail = 1; }
    bios_set_test_key(0x3b00);
    if (FUNC_142CD() != 14) { printf("FAIL: key F1\n"); fail = 1; }
    bios_set_test_key(0x4700);   /* AH=0x47 */
    if (FUNC_142CD() != 0x1a) { printf("FAIL: key Home\n"); fail = 1; }
    bios_set_test_key(0x1234);
    if (FUNC_142CD() != 0x1234) { printf("FAIL: key passthrough\n"); fail = 1; }
    printf("keyboard mapper OK\n");

    /* alternate video page mapping */
    NWR16(0x41c6, 1);
    if (FUNC_0E4BA() != 0xa400) { printf("FAIL: alt video page\n"); fail = 1; }
    NWR16(0x41c6, 0);

    /* DOS file wrappers */
    if (FUNC_04E12(0x900) != 5 || FUNC_04E32(5) != 0 ||
        FUNC_04E46(0x34, 0x12, 5) != 0xffff ||
        FUNC_04E98(0x21d1, 10, 5) != 0xffff) {
        printf("FAIL: DOS wrappers\n"); fail = 1;
    }
    /* far strcpy with default DS segments */
    NWR8(0x950, 'O'); NWR8(0x951, 'K'); NWR8(0x952, 0);
    (void)FUNC_04EED(0x960, 0, 0x950, 0);
    if (NRD8(0x960) != 'O' || NRD8(0x961) != 'K' || NRD8(0x962) != 0) {
        printf("FAIL: far strcpy\n"); fail = 1;
    }
    /* far structure signature check */
    mom_wr16((0x1000 << 4) + 4, 0x12fa);
    mom_wr16((0x1000 << 4) + 6, 0x4ecf);
    if (FUNC_046DE(0x1000) != 0xffff || FUNC_046DE(0x1001) != 0) {
        printf("FAIL: signature check\n"); fail = 1;
    }
    /* BIOS memory cache + global handle close */
    FUNC_03F22();
    if (NRD16(0x3cb8) != 0x9f00) { printf("FAIL: mem cache\n"); fail = 1; }
    NWR16(0xa5de, 7);
    FUNC_06168();
    {
        /* buffered getc (0x24fa): synthetic FILE at 0xb300 */
        u16 fp = 0xb300;
        NWR16(fp + 0x00, 2);      /* cnt */
        NWR16(fp + 0x02, 0x0001); /* flags: readable */
        NWR8 (fp + 0x04, 3);      /* fd */
        NWR16(fp + 0x06, 16);     /* bufsize */
        NWR16(fp + 0x08, 0xb320); /* bufbase */
        NWR16(fp + 0x0a, 0xb320); /* curptr */
        NWR8(0xb320, 0x41); NWR8(0xb321, 0x42);
        if (FUNC_024FA(fp) != 0x41 || FUNC_024FA(fp) != 0x42) {
            printf("FAIL: getc buffered\n"); fail = 1;
        }
        if (NRD16(fp + 0x00) != 0) { printf("FAIL: getc cnt\n"); fail = 1; }
    }
    printf("file I/O helpers OK\n");

    /* seek status bit + error path */
    NWR16(0x51cc + 10, 0xffff);
    (void)FUNC_00A10(5, 0x34, 0x12, 0);
    if (NRD16(0x51cc + 10) & 0x0200) { printf("FAIL: seek status\n"); fail = 1; }

    /* far range fill + stack limit + strcat */
    NWR16(0xa7d6, 0x21d1);
    FUNC_0C097(0x990, 0x992);
    if (NRD8(0x990) != 1 || NRD8(0x992) != 1) { printf("FAIL: range fill\n"); fail = 1; }
    if (FUNC_00F08(0x100) != 0 || FUNC_00F08(0xffff) != 0xffff) {
        printf("FAIL: stack check\n"); fail = 1;
    }
    NWR8(0x970, 'X'); NWR8(0x971, 0); NWR8(0x980, 'Y'); NWR8(0x981, 0);
    if (FUNC_00EDF(0x970, 0x980) != 0x971) {
        printf("FAIL: string wrapper\n"); fail = 1;
    }
    printf("misc helpers OK\n");

    /* string normalization */
    NWR8(0x9a0, 'a'); NWR8(0x9a1, 'B'); NWR8(0x9a2, '.'); NWR8(0x9a3, 'z');
    FUNC_06035(0x9a0);
    if (NRD8(0x9a0) != 'A' || NRD8(0x9a1) != 'B' || NRD8(0x9a2) != 0) {
        printf("FAIL: string normalize\n"); fail = 1;
    }
    /* EMS page table */
    FUNC_063FC(0x40, 0x10);
    if (NRD16(0x40ef) != 0x40 || NRD16(0x40fb) != 0x43) {
        printf("FAIL: EMS table\n"); fail = 1;
    }
    FUNC_063C1(0x40, 0x10);
    /* dispatcher + wrappers */
    FUNC_04365(0);
    FUNC_005C3(0x1234);
    FUNC_005D2(0x1234);
    NWR16(0x4390, 0);
    if (FUNC_13FF2() != 0) { printf("FAIL: mouse guard\n"); fail = 1; }
    printf("misc2 helpers OK\n");

    /* packed 20-bit comparison */
    if (FUNC_00AD2(0x0003, 0x100, 0x0003, 0x100) != 0 ||
        FUNC_00AD2(0x0004, 0x100, 0x0003, 0x100) <= 0) {
        printf("FAIL: packed compare\n"); fail = 1;
    }

    /* full 0x3209 game-setup driver: exercise both switch paths */
    {
        u16 cast[3] = { 0x1000, 0x2000, 0x2000 };
        NWR16(0x87a6, 0x0012);          /* first switch -> si=3 */
        NWR16(0x87ac, 0x0019);          /* second switch -> m2=5 */
        NWR16(0x87f8, 5);               /* must be clamped to 0 */
        NWR16(0x87d6, 0);
        /* a8+2 points to a near string; make it "JENNY" */
        NWR16(cast[1] + 2, 0xa500);
        {
            int j; const char *s = "JENNY";
            for (j = 0; j < 5; ++j) NWR8(0xa500 + j, (u8)s[j]);
            NWR8(0xa505, 0);
        }
        FUNC_03209(cast[0], cast[1], cast[2]);
        if (NRD16(0x87f8) != 2 || NRD16(0x87fa) != 1) {
            printf("FAIL: 3209 state\n"); fail = 1;
        }
    }
    printf("game setup driver OK\n");

    /* VRAM save/restore command queue */
    {
        u16 seg = 0xa000, addr = 0x40;
        u16 R = 0x10, P = 3, bh, r;
        u16 saved[3][16];
        NWR16(0x41c6, 0);            /* page 0 -> segment a000 */
        NWR16(0x438a, 0); NWR16(0x43a8, 0); NWR16(0x438c, 1);
        for (bh = 0; bh < P; ++bh) {
            u16 s = (u16)(0x40 + bh * 2);
            for (r = 0; r < R; ++r) {
                saved[bh][r] = (u16)(0x1000 + bh * 100 + r);
                vga_wr16(seg, s, saved[bh][r]);
                s = (u16)(s + 0x4e);
            }
        }
        FUNC_14648(0x100, 0);        /* capture VRAM into the queue */
        /* wipe the captured VRAM, then restore */
        for (bh = 0; bh < P; ++bh) {
            u16 s = (u16)(0x40 + bh * 2);
            for (r = 0; r < R; ++r) { vga_wr16(seg, s, 0); s = (u16)(s + 0x4e); }
        }
        FUNC_148CB();
        for (bh = 0; bh < P; ++bh) {
            u16 s = (u16)(0x40 + bh * 2);
            for (r = 0; r < R; ++r) {
                if (vga_rd16(seg, s) != saved[bh][r]) {
                    printf("FAIL: VRAM restore plane %u row %u\n", bh, r);
                    fail = 1; goto vram_done;
                }
                s = (u16)(s + 0x4e);
            }
        }
vram_done:
        printf("VRAM queue save/restore OK\n");
        (void)addr;
    }

    /* getenv lookup (0x25b3) */
    {
        /* table at 0xb000: pointers to strings */
        u16 table = 0xb000;
        u16 s1 = 0xb100, s2 = 0xb120, s3 = 0xb140;
        const char *e1 = "PATH=C:\\DOS";
        const char *e2 = "SOUND=ON";
        int i;
        for (i = 0; e1[i]; ++i) { NWR8(s1 + i, (u8)e1[i]); } NWR8(s1 + i, 0);
        for (i = 0; e2[i]; ++i) { NWR8(s2 + i, (u8)e2[i]); } NWR8(s2 + i, 0);
        NWR8(s3, 0);
        NWR16(table + 0, s1);
        NWR16(table + 2, s2);
        NWR16(table + 4, s3);
        NWR16(table + 6, 0);
        NWR16(0x5288, table);
        /* query name at 0xb200 */
        {
            const char *q = "SOUND";
            u16 qoff = 0xb200; u16 r;
            for (i = 0; q[i]; ++i) { NWR8(qoff + i, (u8)q[i]); }
            NWR8(qoff + i, 0);
            r = FUNC_025B3(qoff);
            if (r != s2 + 6 || NRD8(r) != 'O') { printf("FAIL: getenv SOUND\n"); fail = 1; }
        }
        {
            const char *q = "PATH";
            u16 qoff = 0xb210; u16 r;
            for (i = 0; q[i]; ++i) { NWR8(qoff + i, (u8)q[i]); }
            NWR8(qoff + i, 0);
            r = FUNC_025B3(qoff);
            if (r != s1 + 5) { printf("FAIL: getenv PATH\n"); fail = 1; }
        }
        {
            const char *q = "NOPE";
            u16 qoff = 0xb220; u16 r;
            for (i = 0; q[i]; ++i) { NWR8(qoff + i, (u8)q[i]); }
            NWR8(qoff + i, 0);
            r = FUNC_025B3(qoff);
            if (r != 0) { printf("FAIL: getenv NOPE\n"); fail = 1; }
        }
        printf("getenv OK\n");
    }

    /* tick wait / input gate (0x3f7e) */
    {
        NWR16(0x3cbc, 1);
        NWR16(0x3cb8, 100); NWR16(0x3cba, 0);
        bios_tick_set(106);
        NWR16(0x43a4, 0);
        FUNC_03F7E(5);  /* should return because elapsed 6 >= 5 */
        /* disabled: returns immediately */
        NWR16(0x3cbc, 0);
        bios_tick_set(0);
        FUNC_03F7E(50);
        NWR16(0x3cbc, 1);
        printf("tick wait OK\n");
    }

    /* stdio low-level backing: refill/getc from host-backed DOS handle */
    {
        static const u8 data[] = { 'A', 'B', 'C' };
        u16 fp = 0xb300;
        u16 h = 3;
        NWR16(0x51ca, 8);
        NWR16((u16)(0x51cc + h*2), 0);
        dos_handle_set_buf(h, data, 3);
        NWR16(fp + 0x00, 0);
        NWR16(fp + 0x02, 0x0001);
        NWR8 (fp + 0x04, (u8)h);
        NWR16(fp + 0x06, 4);
        NWR16(fp + 0x08, 0xb320);
        NWR16(fp + 0x0a, 0xb320);
        {
            u16 a = FUNC_024FA(fp);
            u16 b = FUNC_024FA(fp);
            u16 c = FUNC_024FA(fp);
            u16 e = FUNC_024FA(fp);
            if (a != 'A' || b != 'B' || c != 'C' || e != 0xffff) {
                printf("FAIL: stdio refill/getc %x %x %x %x\n", a,b,c,e); fail = 1;
            }
        }
        printf("stdio backing OK\n");
    }

    /* stdio write backing */
    {
        static u8 outbuf[16];
        u16 h = 4;
        u16 i;
        for (i=0;i<16;i++) outbuf[i]=0;
        NWR16(0x51ca, 8);
        NWR16((u16)(0x51cc + h*2), 0);
        dos_handle_set_writable(h, outbuf, 16);
        /* write raw bytes */
        NWR8(0xb400, 'X'); NWR8(0xb401, 'Y');
        if (FUNC_0314F(h, 0xb400, 2) != 2 || outbuf[0] != 'X' || outbuf[1] != 'Y') {
            printf("FAIL: raw write\n"); fail = 1;
        }
        /* text-mode LF->CRLF via 03041 */
        for (i=0;i<16;i++) outbuf[i]=0;
        dos_handle_set_writable(h, outbuf, 16);
        NWR16((u16)(0x51cc + h*2), 0x4000); /* text mode */
        NWR8(0xb410, 'A'); NWR8(0xb411, '\n'); NWR8(0xb412, 'B');
        if (FUNC_03041(h, 0xb410, 3) != 3 || outbuf[0]!='A' || outbuf[1]!='\r' || outbuf[2]!='\n' || outbuf[3]!='B') {
            printf("FAIL: text write %c %02x %02x %c\n", outbuf[0], outbuf[1], outbuf[2], outbuf[3]); fail=1;
        }
        printf("stdio write backing OK\n");
    }

    /* 0x1E8D fclose, 0x1D7E/0x1DA6 handle close, 0x9F3/0xA39 temp names */
    {
        u16 fp = 0xb300;
        NWR16(0x51ca, 8);
        NWR16((u16)(0x51cc + 3 * 2), 0x1234);
        NWR16((u16)(fp + 0x0e), fp);
        NWR16((u16)(fp + 6), 0);
        NWR16((u16)(fp + 2), 0);
        NWR8((u16)(fp + 4), 3);
        NWR16((u16)(fp + 0x0c), 5);
        if (file_close(fp) != 0) { printf("FAIL: fclose ret\n"); fail = 1; }
        if (NRD16(fp) != 0 || NRD16((u16)(fp + 2)) != 0 || NRD16((u16)(fp + 6)) != 0 ||
            NRD8((u16)(fp + 4)) != 0xff || NRD16((u16)(fp + 0x0c)) != 0 ||
            NRD16((u16)(0x51cc + 3 * 2)) != 0) {
            printf("FAIL: fclose state\n"); fail = 1;
        }
        {
            const char *t = "TMP5.$$$";
            u16 i;
            for (i = 0; t[i]; ++i)
                if (NRD8((u16)(0xa990 + i)) != (u8)t[i]) {
                    printf("FAIL: temp name\n"); fail = 1; break;
                }
        }
        if (file_close(0) != 0xffff) { printf("FAIL: fclose null\n"); fail = 1; }
        NWR16((u16)(fp + 0x0e), 0x9999);
        if (file_close(fp) != 0xffff) { printf("FAIL: fclose foreign\n"); fail = 1; }

        (void)FUNC_009F3(0xc970, 4321);
        if (NRD8(0xc970) != '4' || NRD8(0xc971) != '3' || NRD8(0xc972) != '2' ||
            NRD8(0xc973) != '1' || NRD8(0xc974) != 0) {
            printf("FAIL: 9F3 itoa\n"); fail = 1;
        }
        NWR8(0xc950, 'A'); NWR8(0xc951, 'B'); NWR8(0xc952, 'C'); NWR8(0xc953, 0);
        if (FUNC_00A39(7, 0xc950, 0xc960) != 0xc960 ||
            NRD8(0xc960) != 'A' || NRD8(0xc961) != 'B' || NRD8(0xc962) != 'C' ||
            NRD8(0xc963) != '7' || NRD8(0xc964) != '.' || NRD8(0xc967) != '$' ||
            NRD8(0xc968) != 0) {
            printf("FAIL: A39 temp\n"); fail = 1;
        }
        printf("fclose + temp names OK\n");
    }

    /* 0x2881: fputc (buffered, unbuffered, text mode, error) */
    {
        static u8 out[16];
        u16 fp = 0xb340;
        u16 i;
        for (i = 0; i < 16; ++i) out[i] = 0;
        NWR16(0x51ca, 8);
        NWR16((u16)(0x51cc + 4 * 2), 0);

        /* buffered write: level -4, 8-byte buffer at 0xb360 */
        NWR16((u16)(fp + 0x00), 0xfffc);
        NWR16((u16)(fp + 0x02), 0);
        NWR8((u16)(fp + 0x04), 4);
        NWR16((u16)(fp + 0x06), 8);
        NWR16((u16)(fp + 0x08), 0xb360);
        NWR16((u16)(fp + 0x0a), 0xb360);
        NWR16((u16)(fp + 0x0e), fp);
        if (file_putc('X', fp) != 'X' || NRD16(fp) != 0xfffd ||
            NRD8(0xb360) != 'X' || NRD16((u16)(fp + 0x0a)) != 0xb361) {
            printf("FAIL: fputc buffered\n"); fail = 1;
        }

        /* unbuffered write to handle 4 */
        dos_handle_set_writable(4, out, 16);
        NWR16((u16)(fp + 0x00), 0);
        NWR16((u16)(fp + 0x02), 2);
        NWR16((u16)(fp + 0x06), 0);
        if (file_putc('A', fp) != 'A' || out[0] != 'A') {
            printf("FAIL: fputc unbuffered\n"); fail = 1;
        }

        /* text-mode LF emits CR first (DS:528a = 0x0d) */
        dos_handle_set_writable(4, out, 16);
        if (file_putc('\n', fp) != '\n' || out[0] != 0x0d || out[1] != 0x0a) {
            printf("FAIL: fputc text LF\n"); fail = 1;
        }

        /* error flag is latched and 0xffff returned */
        NWR16((u16)(fp + 0x02), 0x10);
        if (file_putc('B', fp) != 0xffff) { printf("FAIL: fputc error\n"); fail = 1; }
        NWR16((u16)(fp + 0x02), 0);
        if (file_putc('B', fp) != 0xffff || !(NRD16((u16)(fp + 2)) & 0x10)) {
            printf("FAIL: fputc flag\n"); fail = 1;
        }

        /* putc macro: fast path writes directly into the buffer */
        NWR16((u16)(fp + 0x00), 0xfffc);
        NWR16((u16)(fp + 0x02), 0);
        NWR16((u16)(fp + 0x0a), 0xb380);
        if (FUNC_008F3('Q', fp) != 'Q' || NRD16(fp) != 0xfffd ||
            NRD8(0xb380) != 'Q' || NRD16((u16)(fp + 0x0a)) != 0xb381) {
            printf("FAIL: 8F3 fast\n"); fail = 1;
        }
        /* level 0 -> slow path (bump undone), unbuffered write */
        dos_handle_set_writable(4, out, 16);
        NWR16((u16)(fp + 0x00), 0);
        NWR16((u16)(fp + 0x02), 2);
        NWR16((u16)(fp + 0x06), 0);
        if (FUNC_008F3('R', fp) != 'R' || out[0] != 'R' || NRD16(fp) != 0) {
            printf("FAIL: 8F3 slow\n"); fail = 1;
        }
        /* stdout fast path at DS:509a */
        NWR16(0x509a, 0xfffc);
        NWR16(0x50a4, 0xb390);
        if (FUNC_0091B('S') != 'S' || NRD16(0x509a) != 0xfffd || NRD8(0xb390) != 'S') {
            printf("FAIL: 91B fast\n"); fail = 1;
        }
        printf("fputc OK\n");
    }

    /* cursor blit 14AC0/14B91 */
    {
        u16 seg = 0x2000; /* linear 0x20000 inside image */
        unsigned base = (unsigned)seg << 4;
        int i;
        /* sprite: 16 rows * 1 col worth, but our blit reads 16 bytes per column */
        for (i=0;i<64;i++) mom_wr8(base+i, 0);
        mom_wr8(base+0, 7);  /* row0 pixel */
        mom_wr8(base+1, 0);  /* row1 transparent */
        mom_wr8(base+2, 9);  /* row2 pixel */
        NWR16(0xa81a, seg);  /* sprite table base */
        NWR16(0x41c6, 0);    /* page 0 */
        /* clear target VRAM bytes */
        vga_out(0x3c4,0x02); vga_out(0x3c5,0x0f);
        for (i=0;i<0x200;i++) vga_wr8(0xa000, (u16)i, 0);
        FUNC_14AC0(0, 0, 1); /* x=0,y=0,sprite=1 => plane 0, offset 0 */
        /* row0: byte 7 at offset 0 (plane0 selected). row1 transparent. row2 byte 9 at offset 0xA0. */
        vga_out(0x3ce, 0x04); vga_out(0x3cf, 0); /* read map plane 0 */
        if ((vga_rd16(0xa000, 0) & 0xff) != 0x07) {
            printf("FAIL: cursor blit row0 got %04x\n", vga_rd16(0xa000,0)); fail=1;
        }
        printf("cursor blit OK\n");
    }

    /* planar line draw 0x87FA */
    {
        int i;
        NWR16(0x41c4, 0xA000);
        /* clear */
        vga_out(0x3c4,0x02); vga_out(0x3c5,0x0f);
        for (i=0;i<0x4000;i++) vga_wr8(0xA000,(u16)i,0);
        /* horizontal line: (0,0)-(3,0) color 7 */
        vga_draw_line_planar(0,0,3,0,7);
        vga_out(0x3ce,0x04); vga_out(0x3cf,0);
        if ((vga_rd16(0xA000,0) & 0xff) != 7) { printf("FAIL: hline p0\n"); fail=1; }
        vga_out(0x3cf,1);
        if ((vga_rd16(0xA000,0) & 0xff) != 7) { printf("FAIL: hline p1\n"); fail=1; }
        vga_out(0x3cf,2);
        if ((vga_rd16(0xA000,0) & 0xff) != 7) { printf("FAIL: hline p2\n"); fail=1; }
        vga_out(0x3cf,3);
        if ((vga_rd16(0xA000,0) & 0xff) != 7) { printf("FAIL: hline p3\n"); fail=1; }

        /* vertical line: (10,2)-(10,4) color 9 (x=10 => byte 2, plane 2) */
        vga_draw_line_planar(10,2,10,4,9);
        vga_out(0x3ce,0x04); vga_out(0x3cf,2);
        if ((vga_rd16(0xA000,(u16)(2*80+2)) & 0xff) != 9) { printf("FAIL: vline y2\n"); fail=1; }
        if ((vga_rd16(0xA000,(u16)(3*80+2)) & 0xff) != 9) { printf("FAIL: vline y3\n"); fail=1; }
        if ((vga_rd16(0xA000,(u16)(4*80+2)) & 0xff) != 9) { printf("FAIL: vline y4\n"); fail=1; }
        printf("planar line draw OK\n");
    }

    /* clipped line core 0x80AB + rectangle/bevel helpers */
    {
        int i;
        u16 pat = 0x8000;
        NWR16(0x41c4, 0xA000);
        FUNC_07F2C(0, 0, 0x13f, 0xc7);

        /* clear all planes */
        vga_out(0x3c4,0x02); vga_out(0x3c5,0x0f);
        for (i=0;i<0x4000;i++) vga_wr8(0xA000,(u16)i,0);

        /* fully inside: 0x80AB must equal a direct line draw */
        FUNC_080AB(10, 20, 40, 35, 0, 7, 0, 0, 0);
        {
            u8 clipped[4][0x4000];
            int p;
            for (p=0;p<4;p++) {
                vga_out(0x3ce,0x04); vga_out(0x3cf,(u8)p);
                for (i=0;i<0x4000;i++) clipped[p][i] = (u8)vga_rd16(0xA000,(u16)i);
            }
            vga_out(0x3c4,0x02); vga_out(0x3c5,0x0f);
            for (i=0;i<0x4000;i++) vga_wr8(0xA000,(u16)i,0);
            vga_draw_line_planar(10, 20, 40, 35, 7);
            for (p=0;p<4;p++) {
                vga_out(0x3ce,0x04); vga_out(0x3cf,(u8)p);
                for (i=0;i<0x4000;i++) {
                    if ((u8)vga_rd16(0xA000,(u16)i) != clipped[p][i]) {
                        printf("FAIL: 80AB inside line differs p%d at %d\n", p, i);
                        fail = 1; break;
                    }
                }
            }
        }

        /* clipping: nothing may be drawn outside the box */
        {
            u16 xmin = 5, ymin = 6, xmax = 60, ymax = 50;
            int p;
            FUNC_07F2C(xmin, ymin, xmax, ymax);
            vga_out(0x3c4,0x02); vga_out(0x3c5,0x0f);
            for (i=0;i<0x4000;i++) vga_wr8(0xA000,(u16)i,0);
            /* several lines crossing the box edges */
            FUNC_080AB(0, 0, 70, 60, 0, 9, 0, 0, 0);
            FUNC_080AB(70, 0, 0, 60, 0, 9, 0, 0, 0);
            FUNC_080AB(30, 0xfff0, 31, 0x30, 0, 9, 0, 0, 0);
            FUNC_080AB(0xfff0, 30, 0x60, 31, 0, 9, 0, 0, 0);
            for (p=0;p<4;p++) {
                vga_out(0x3ce,0x04); vga_out(0x3cf,(u8)p);
                for (i=0;i<0x4000;i++) {
                    u16 row = (u16)(i / 80), col = (u16)(i % 80);
                    u8 v = (u8)vga_rd16(0xA000,(u16)i);
                    if (v == 0) continue;
                    /* the byte serves pixels col*4 .. col*4+3 */
                    if ((s16)row < (s16)ymin || (s16)row > (s16)ymax ||
                        col*4 + 3 < xmin || col*4 > xmax) {
                        printf("FAIL: 80AB drew outside box p%d row %u col %u\n", p, row, col);
                        fail = 1; break;
                    }
                }
            }
        }

        /* exact endpoints of a clipped diagonal: (0,0)-(20,20), x >= 10 */
        FUNC_07F2C(10, 0, 100, 100);
        vga_out(0x3c4,0x02); vga_out(0x3c5,0x0f);
        for (i=0;i<0x4000;i++) vga_wr8(0xA000,(u16)i,0);
        FUNC_080AB(0, 0, 20, 20, 0, 3, 0, 0, 0);
        vga_out(0x3ce,0x04); vga_out(0x3cf,(u8)(10 & 3));
        if ((vga_rd16(0xA000,(u16)(10*80 + (10>>2))) & 0xff) != 3) {
            printf("FAIL: 80AB diagonal start\n"); fail = 1;
        }
        vga_out(0x3cf,(u8)(20 & 3));
        if ((vga_rd16(0xA000,(u16)(20*80 + (20>>2))) & 0xff) != 3) {
            printf("FAIL: 80AB diagonal end\n"); fail = 1;
        }

        /* horizontal clipping: (-10,50)-(20,50) with xmin 0 draws 0..20 */
        FUNC_07F2C(0, 0, 100, 100);
        vga_out(0x3c4,0x02); vga_out(0x3c5,0x0f);
        for (i=0;i<0x4000;i++) vga_wr8(0xA000,(u16)i,0);
        FUNC_0805A(0xfff6, 50, 20, 50, 4);
        vga_out(0x3ce,0x04); vga_out(0x3cf,0);
        if ((vga_rd16(0xA000,(u16)(50*80 + 0)) & 0xff) != 4) { printf("FAIL: 805A hstart\n"); fail=1; }
        vga_out(0x3cf,0);
        if ((vga_rd16(0xA000,(u16)(50*80 + 5)) & 0xff) != 4) { printf("FAIL: 805A hmid\n"); fail=1; }
        vga_out(0x3cf,0);
        if ((vga_rd16(0xA000,(u16)(50*80 + 5)) & 0xff) != 4) { printf("FAIL: 805A hend\n"); fail=1; }
        if ((vga_rd16(0xA000,(u16)(49*80 + 1)) & 0xff) != 0) { printf("FAIL: 805A row above\n"); fail=1; }

        /* patterned line with a clipped prefix: offset advances by 3 */
        NWR8(pat+0, 1); NWR8(pat+1, 2); NWR8(pat+2, 3); NWR8(pat+3, 4);
        NWR8(pat+4, 5); NWR8(pat+5, 6); NWR8(pat+6, 7); NWR8(pat+7, 8);
        FUNC_07F2C(3, 0, 100, 100);
        vga_out(0x3c4,0x02); vga_out(0x3c5,0x0f);
        for (i=0;i<0x4000;i++) vga_wr8(0xA000,(u16)i,0);
        FUNC_08082(0, 10, 7, 10, pat, 8, 1);
        for (i=3;i<=7;i++) {
            u16 expected = (u16)(((1 + 3) + (i - 3)) % 8);
            vga_out(0x3ce,0x04); vga_out(0x3cf,(u8)(i & 3));
            if ((vga_rd16(0xA000,(u16)(10*80 + (i>>2))) & 0xff) != expected + 1) {
                printf("FAIL: 8082 x=%d got %u want %u\n", i,
                       vga_rd16(0xA000,(u16)(10*80 + (i>>2))) & 0xff, expected + 1);
                fail = 1;
            }
        }

        /* rectangle outline 0x83D2: border set, interior clean */
        FUNC_07F2C(0, 0, 0x13f, 0xc7);
        vga_out(0x3c4,0x02); vga_out(0x3c5,0x0f);
        for (i=0;i<0x4000;i++) vga_wr8(0xA000,(u16)i,0);
        FUNC_083D2(10, 10, 5, 4, 7);
        {
            struct { u16 x, y; u8 want; } probe[] = {
                {10,10,7},{14,10,7},{10,13,7},{14,13,7},{12,10,7},
                {10,11,7},{14,12,7},{12,11,0},{12,12,0},
            };
            unsigned k;
            for (k=0;k<sizeof(probe)/sizeof(probe[0]);k++) {
                u8 got;
                vga_out(0x3ce,0x04); vga_out(0x3cf,(u8)(probe[k].x & 3));
                got = (u8)(vga_rd16(0xA000,(u16)(probe[k].y*80 + (probe[k].x>>2))) & 0xff);
                if (got != probe[k].want) {
                    printf("FAIL: 83D2 (%u,%u) got %u want %u\n", probe[k].x, probe[k].y, got, probe[k].want);
                    fail = 1;
                }
            }
        }

        /* 0x844A (clipped variant) must match 0x83D2 on a full-screen clip */
        {
            u8 a[4][0x4000];
            int p;
            for (p=0;p<4;p++) { vga_out(0x3ce,0x04); vga_out(0x3cf,(u8)p);
                for (i=0;i<0x4000;i++) a[p][i] = (u8)vga_rd16(0xA000,(u16)i); }
            vga_out(0x3c4,0x02); vga_out(0x3c5,0x0f);
            for (i=0;i<0x4000;i++) vga_wr8(0xA000,(u16)i,0);
            FUNC_0844A(10, 10, 5, 4, 7);
            for (p=0;p<4;p++) { vga_out(0x3ce,0x04); vga_out(0x3cf,(u8)p);
                for (i=0;i<0x4000;i++) if ((u8)vga_rd16(0xA000,(u16)i) != a[p][i]) {
                    printf("FAIL: 844A differs from 83D2 p%d at %d\n", p, i); fail=1; break; } }
        }

        /* bevel outline 0x8371: hi colour top/left, lo colour bottom/right */
        vga_out(0x3c4,0x02); vga_out(0x3c5,0x0f);
        for (i=0;i<0x4000;i++) vga_wr8(0xA000,(u16)i,0);
        FUNC_08371(10, 10, 14, 13, 5, 6);
        {
            struct { u16 x, y; u8 want; } probe[] = {
                {10,10,5},{12,10,5},{10,12,5},
                {11,13,6},{14,13,6},{14,11,6},
                {12,12,0},{11,11,0},
            };
            unsigned k;
            for (k=0;k<sizeof(probe)/sizeof(probe[0]);k++) {
                u8 got;
                vga_out(0x3ce,0x04); vga_out(0x3cf,(u8)(probe[k].x & 3));
                got = (u8)(vga_rd16(0xA000,(u16)(probe[k].y*80 + (probe[k].x>>2))) & 0xff);
                if (got != probe[k].want) {
                    printf("FAIL: 8371 (%u,%u) got %u want %u\n", probe[k].x, probe[k].y, got, probe[k].want);
                    fail = 1;
                }
            }
        }

        /* double bevel 0x84BE: four distinct colours on the two rings */
        vga_out(0x3c4,0x02); vga_out(0x3c5,0x0f);
        for (i=0;i<0x4000;i++) vga_wr8(0xA000,(u16)i,0);
        FUNC_084BE(10, 10, 14, 13, 1, 2, 3, 4);
        {
            struct { u16 x, y; u8 want; } probe[] = {
                {11,10,1},{10,12,1},
                {13,13,3},{14,11,3},
                {12,11,2},{11,12,2},
                {13,12,4},{12,12,4},{13,11,2},
            };
            unsigned k;
            for (k=0;k<sizeof(probe)/sizeof(probe[0]);k++) {
                u8 got;
                vga_out(0x3ce,0x04); vga_out(0x3cf,(u8)(probe[k].x & 3));
                got = (u8)(vga_rd16(0xA000,(u16)(probe[k].y*80 + (probe[k].x>>2))) & 0xff);
                if (got != probe[k].want) {
                    printf("FAIL: 84BE (%u,%u) got %u want %u\n", probe[k].x, probe[k].y, got, probe[k].want);
                    fail = 1;
                }
            }
        }
        /* 0x8579 dispatcher: type 1 fills the rect, 0/2 draw nothing */
        vga_out(0x3c4,0x02); vga_out(0x3c5,0x0f);
        for (i=0;i<0x4000;i++) vga_wr8(0xA000,(u16)i,0);
        FUNC_08579(4, 3, 7, 6, 1, 9, 0, 0, 0);
        FUNC_08579(20, 20, 30, 30, 0, 9, 0, 0, 0);
        FUNC_08579(20, 20, 30, 30, 2, 9, 0, 0, 0);
        vga_out(0x3ce,0x04); vga_out(0x3cf,0);
        if ((vga_rd16(0xA000,(u16)(3*80+1)) & 0xff) != 9) { printf("FAIL: 8579 fill\n"); fail=1; }
        if ((vga_rd16(0xA000,(u16)(20*80+5)) & 0xff) != 0) { printf("FAIL: 8579 default drew\n"); fail=1; }
        printf("clipped line + rect helpers OK\n");
    }

    /* patterned line 0x8903 */
    {
        int i;
        u16 pat = 0x8000;
        NWR16(0x41c4, 0xA000);
        NWR8(pat+0, 1); NWR8(pat+1, 0); NWR8(pat+2, 2); NWR8(pat+3, 0);
        vga_out(0x3c4,0x02); vga_out(0x3c5,0x0f);
        for (i=0;i<0x4000;i++) vga_wr8(0xA000,(u16)i,0);
        vga_draw_patterned_line_planar(0,10,3,10, pat, 4, 0);
        vga_out(0x3ce,0x04); vga_out(0x3cf,0);
        if ((vga_rd16(0xA000,(u16)(10*80+0)) & 0xff) != 1) { printf("FAIL: pat x0\n"); fail=1; }
        vga_out(0x3cf,1);
        if ((vga_rd16(0xA000,(u16)(10*80+0)) & 0xff) != 0) { printf("FAIL: pat x1 transparent\n"); fail=1; }
        vga_out(0x3cf,2);
        if ((vga_rd16(0xA000,(u16)(10*80+0)) & 0xff) != 2) { printf("FAIL: pat x2\n"); fail=1; }
        vga_out(0x3cf,3);
        if ((vga_rd16(0xA000,(u16)(10*80+0)) & 0xff) != 0) { printf("FAIL: pat x3 transparent\n"); fail=1; }
        printf("patterned line OK\n");
    }

    /* 0xC4F4: commit the palette from the [A7DE] table */
    {
        u16 pseg = 0x2500;
        unsigned pb = (unsigned)pseg << 4;
        u32 saved_pal[256];
        u16 i;
        int k;
        for (i = 0; i < 256; ++i) saved_pal[i] = mom_vga_palette[i];
        NWR16(0xa7de, pseg);
        for (i = 0; i < 0x100; ++i) {
            mom_wr8(pb + 3 * i, (u8)(i & 0x3f));
            mom_wr8(pb + 3 * i + 1, 0x10);
            mom_wr8(pb + 3 * i + 2, 0x20);
            mom_wr8(pb + 0x300 + i, 0);
        }
        mom_wr8(pb + 0x300 + 5, 1);     /* only colour 5 dirty */
        FUNC_0C4F4();
        {
            u32 want = 0xFF000000u | ((u32)((5 * 255) / 63) << 16) |
                       ((u32)((0x10 * 255) / 63) << 8) | ((0x20 * 255) / 63);
            if (mom_vga_palette[5] != want) {
                printf("FAIL: C4F4 palette %08x\n", mom_vga_palette[5]); fail = 1;
            }
        }
        if (mom_vga_palette[4] != saved_pal[4]) { printf("FAIL: C4F4 untouched\n"); fail = 1; }
        for (k = 0; k < 0x100; ++k) {
            if (mom_rd8(pb + 0x300 + (u16)k) != 0) {
                printf("FAIL: C4F4 dirty clear\n"); fail = 1; break;
            }
        }
        for (i = 0; i < 256; ++i) mom_vga_palette[i] = saved_pal[i];
        printf("palette commit OK\n");
    }

    /* 0xC8D5 + 0xBF5C/0xBF79/0xBFF7: colour remap tables */
    {
        u16 pseg = 0x2600, mseg = 0x1000, rseg = 0x2800;
        unsigned pb = (unsigned)pseg << 4;
        unsigned mb = (unsigned)mseg << 4;
        unsigned rb = (unsigned)rseg << 4;
        static u8 saved_pal[0x400], saved_map[0x1800], saved_rec[0x80];
        u16 i;
        for (i = 0; i < 0x400; ++i) saved_pal[i] = mom_rd8(pb + i);
        for (i = 0; i < 0x1800; ++i) saved_map[i] = mom_rd8(mb + i);
        for (i = 0; i < 0x80; ++i) saved_rec[i] = mom_rd8(rb + i);

        NWR16(0xa7de, pseg);
        NWR16(0xa7da, mseg);
        NWR16(0xa7d8, rseg);
        /* palette: 0 = black, 1 = white; only those two dirty */
        for (i = 0; i < 0x300; ++i) mom_wr8(pb + i, 0);
        mom_wr8(pb + 3, 0x3f); mom_wr8(pb + 4, 0x3f); mom_wr8(pb + 5, 0x3f);
        for (i = 0; i < 0x100; ++i) mom_wr8(pb + 0x300 + i, 0);
        mom_wr8(pb + 0x300, 1); mom_wr8(pb + 0x301, 1);

        /* intensity 0: identity map (block 1 at +0x100) */
        for (i = 0; i < 0x100; ++i) mom_wr8(mb + 0x100 + i, 0xee);
        FUNC_0C8D5(1, 0x3f, 0x3f, 0x3f, 0);
        for (i = 0; i < 0x100; ++i)
            if (mom_rd8(mb + 0x100 + i) != (u8)i) { printf("FAIL: C8D5 identity\n"); fail = 1; break; }

        /* intensity 0x64: everything maps to the closest colour (black) */
        FUNC_0C8D5(1, 0, 0, 0, 0x64);
        for (i = 0; i < 0x100; ++i)
            if (mom_rd8(mb + 0x100 + i) != 0) { printf("FAIL: C8D5 full\n"); fail = 1; break; }

        /* intensity 0x32: black stays 0, white maps to 1, clean entries
         * keep their old byte */
        for (i = 0; i < 0x100; ++i) mom_wr8(mb + 0x100 + i, 0xee);
        FUNC_0C8D5(1, 0x3f, 0x3f, 0x3f, 0x32);
        if (mom_rd8(mb + 0x100) != 0 || mom_rd8(mb + 0x101) != 1 ||
            mom_rd8(mb + 0x102) != 0xee) {
            printf("FAIL: C8D5 mid %02x %02x %02x\n", mom_rd8(mb + 0x100),
                   mom_rd8(mb + 0x101), mom_rd8(mb + 0x102)); fail = 1;
        }

        /* wrappers: base entry 0 darkens at 50%, entry 5 is full black,
         * entry 1 is the identity */
        for (i = 0; i < 4 * 0x18; ++i) mom_wr8(rb + i, 0);
        mom_wr8(rb + 4 * 5 + 3, 0x64);
        for (i = 0; i < 0x100; ++i) mom_wr8(mb + i, 0xee);
        FUNC_0BF5C();
        if (mom_rd8(mb) != 0 || mom_rd8(mb + 1) != 0 || mom_rd8(mb + 2) != 0xee) {
            printf("FAIL: BF5C\n"); fail = 1;
        }
        FUNC_0BF79();
        for (i = 0; i < 0x100; ++i)
            if (mom_rd8(mb + 0x500 + i) != 0) { printf("FAIL: BF79 entry5\n"); fail = 1; break; }
        if (mom_rd8(mb + 0x155) != 0x55) { printf("FAIL: BF79 entry1\n"); fail = 1; }

        /* 0xBFF7 orders the range: (0x10,5) -> rebuild 5..0x10 */
        for (i = 0; i < 0x100; ++i) { mom_wr8(mb + 0x500 + i, 0xee); mom_wr8(mb + 0x1100 + i, 0xee); }
        FUNC_0BFF7(0x10, 5);
        for (i = 0; i < 0x100; ++i)
            if (mom_rd8(mb + 0x500 + i) != 0) { printf("FAIL: BFF7 order\n"); fail = 1; break; }
        if (mom_rd8(mb + 0x1055) != 0x55 || mom_rd8(mb + 0x1100) != 0xee) {
            printf("FAIL: BFF7 bounds\n"); fail = 1;
        }

        for (i = 0; i < 0x400; ++i) mom_wr8(pb + i, saved_pal[i]);
        for (i = 0; i < 0x1800; ++i) mom_wr8(mb + i, saved_map[i]);
        for (i = 0; i < 0x80; ++i) mom_wr8(rb + i, saved_rec[i]);
        printf("colour remap tables OK\n");
    }

    /* 0xC840: ping-pong palette rotation */
    {
        u16 pseg = 0x2600;
        unsigned pb = (unsigned)pseg << 4;
        u32 saved[16];
        static u8 saved_tab[0x400];
        u16 i;
        #define PACKDAC(r,g,b) (0xFF000000u | ((u32)((r)*255/63)<<16) | \
                                ((u32)((g)*255/63)<<8) | ((u32)((b)*255/63)))
        NWR16(0xa7de, pseg);
        for (i = 0; i < 0x400; ++i) saved_tab[i] = mom_rd8(pb + i);
        for (i = 0; i < 16; ++i) saved[i] = mom_vga_palette[i];
        for (i = 0; i < 0x300; ++i) mom_wr8(pb + i, (u8)(i & 0x3f));
        for (i = 0; i < 16; ++i) {
            mom_wr8(pb + 3 * i, (u8)i);
            mom_wr8(pb + 3 * i + 1, (u8)(i + 1));
            mom_wr8(pb + 3 * i + 2, (u8)(i + 2));
        }
        for (i = 0; i < 0x100; ++i) mom_wr8(pb + 0x300 + i, 0xff);
        FUNC_0C840(3, 4, 1);
        if (mom_vga_palette[3] != PACKDAC(4,5,6) ||
            mom_vga_palette[4] != PACKDAC(5,6,7) ||
            mom_vga_palette[5] != PACKDAC(6,7,8) ||
            mom_vga_palette[6] != PACKDAC(6,7,8)) {
            printf("FAIL: C840 rotate %08x %08x %08x %08x\n",
                   mom_vga_palette[3], mom_vga_palette[4],
                   mom_vga_palette[5], mom_vga_palette[6]); fail = 1;
        }
        if (mom_vga_palette[7] != saved[7]) { printf("FAIL: C840 untouched\n"); fail = 1; }
        for (i = 0; i < 0x100; ++i)
            if (mom_rd8(pb + 0x300 + i) != 0) { printf("FAIL: C840 dirty clear\n"); fail = 1; break; }
        for (i = 0; i < 16; ++i) mom_vga_palette[i] = saved[i];
        for (i = 0; i < 0x400; ++i) mom_wr8(pb + i, saved_tab[i]);
        #undef PACKDAC
        printf("palette rotate OK\n");
    }

    /* 0xC37B: scroll step with clamping and direction latch */
    {
        struct { u16 latch, lo, hi, pos, step, want_pos, want_latch; } c[] = {
            { 0, 0x10, 0x50, 0x20, 0x10, 0x30, 0 },
            { 0, 0x10, 0x50, 0x45, 0x10, 0x4f, 1 },
            { 0, 0x50, 0x10, 0x60, 0x10, 0x50, 0 },
            { 0, 0x50, 0x10, 0x45, 0x10, 0x51, 1 },
            { 1, 0x10, 0x50, 0x30, 0x10, 0x20, 1 },
            { 1, 0x10, 0x50, 0x15, 0x10, 0x11, 0 },
            { 1, 0x50, 0x10, 0x00, 0x10, 0x10, 1 },
            { 1, 0x50, 0x10, 0x40, 0x10, 0x0f, 0 },
        };
        unsigned k;
        for (k = 0; k < sizeof(c) / sizeof(c[0]); ++k) {
            NWR16(0xc600, c[k].lo);
            NWR16(0xc602, c[k].hi);
            NWR16(0xa852, c[k].step);
            NWR16(0xa854, c[k].pos);
            NWR16(0x431c, c[k].latch);
            FUNC_0C37B(0xc600, 0xc602);
            if (NRD16(0xa854) != c[k].want_pos || NRD16(0x431c) != c[k].want_latch) {
                printf("FAIL: C37B case %u got %04x/%u want %04x/%u\n", k,
                       NRD16(0xa854), NRD16(0x431c), c[k].want_pos, c[k].want_latch);
                fail = 1;
            }
        }
        printf("scroll step OK\n");
    }

    /* 0xC40F: linear RGB ramp over a palette range */
    {
        u16 pseg = 0x2600;
        unsigned pb = (unsigned)pseg << 4;
        static u8 saved_tab[0x400];
        u16 i;
        NWR16(0xa7de, pseg);
        {
            u16 old_dirty_seg = NRD16(0xa7d6);
            NWR16(0xa7d6, pseg);
            for (i = 0; i < 0x400; ++i) saved_tab[i] = mom_rd8(pb + i);
            for (i = 0; i < 0x400; ++i) mom_wr8(pb + i, 0);
            FUNC_0C40F(16, 3, 0, 0, 0, 30, 60, 90);
            if (mom_rd8(pb + 48) != 0 || mom_rd8(pb + 49) != 0 || mom_rd8(pb + 50) != 0 ||
                mom_rd8(pb + 51) != 15 || mom_rd8(pb + 52) != 30 || mom_rd8(pb + 53) != 45 ||
                mom_rd8(pb + 54) != 30 || mom_rd8(pb + 55) != 60 || mom_rd8(pb + 56) != 90) {
                printf("FAIL: C40F ramp %02x %02x %02x / %02x %02x %02x / %02x %02x %02x\n",
                       mom_rd8(pb+48), mom_rd8(pb+49), mom_rd8(pb+50),
                       mom_rd8(pb+51), mom_rd8(pb+52), mom_rd8(pb+53),
                       mom_rd8(pb+54), mom_rd8(pb+55), mom_rd8(pb+56)); fail = 1;
            }
            if (mom_rd8(pb + 16) != 1 || mom_rd8(pb + 18) != 1 ||
                mom_rd8(pb + 19) != 0 || mom_rd8(pb + 15) != 0) {
                printf("FAIL: C40F dirty\n"); fail = 1;
            }
            for (i = 0; i < 0x400; ++i) mom_wr8(pb + i, saved_tab[i]);
            NWR16(0xa7d6, old_dirty_seg);
        }
        printf("colour ramp OK\n");
    }

    /* dithered rect 0x8A5C smoke */
    {
        int i;
        NWR16(0x41c4, 0xA000);
        for (i=0;i<8;i++) NWR8((u16)(0x4214+i), 0); /* dither table zeros */
        vga_out(0x3c4,0x02); vga_out(0x3c5,0x0f);
        for (i=0;i<0x4000;i++) vga_wr8(0xA000,(u16)i,0);
        vga_fill_rect_dithered_planar(0,0,1,1, 50, 2, 1, 0);
        vga_out(0x3ce,0x04); vga_out(0x3cf,0);
        if ((vga_rd16(0xA000,0) & 0xff) != 51) { printf("FAIL: dither rect x0y0 got %02x\n", vga_rd16(0xA000,0)&0xff); fail=1; }
        vga_out(0x3cf,1);
        if ((vga_rd16(0xA000,0) & 0xff) != 51) { printf("FAIL: dither rect x1y0 got %02x\n", vga_rd16(0xA000,0)&0xff); fail=1; }
        vga_out(0x3cf,0);
        if ((vga_rd16(0xA000,80) & 0xff) != 51) { printf("FAIL: dither rect x0y1 got %02x\n", vga_rd16(0xA000,80)&0xff); fail=1; }
        printf("dithered rect OK\n");
    }

    /* prng 0x8B69 */
    {
        if (prng_step(0) != 0xB335) { printf("FAIL: prng(0)=%04x\n", prng_step(0)); fail=1; }
        if (prng_step(0x35c8) != 0xB335) { printf("FAIL: prng(35c8)=%04x\n", prng_step(0x35c8)); fail=1; }
        if (prng_step(1) != 0xFF00) { printf("FAIL: prng(1)=%04x\n", prng_step(1)); fail=1; }
        if (prng_step(0x1234) != 0xB812) { printf("FAIL: prng(1234)=%04x\n", prng_step(0x1234)); fail=1; }
        printf("prng OK\n");
    }

    /* colormap remap rect 0x8BA2 smoke */
    {
        unsigned cmap = 0x20000u;
        NWR16(0x41c4, 0xA000);
        NWR16(0xa7da, 0x2000);
        mom_wr8(cmap + 5, 99);
        mom_wr8(cmap + 0, 0);
        vga_out(0x3c4,0x02); vga_out(0x3c5,0x0f);
        vga_wr8(0xA000,0,0);
        /* set pixel x=0,y=0 plane 0 to 5 */
        vga_out(0x3c4,0x02); vga_out(0x3c5,1);
        vga_wr8(0xA000,0,5);
        vga_colormap_remap_rect_planar(0,0,0,0, 0);
        vga_out(0x3ce,0x04); vga_out(0x3cf,0);
        if ((vga_rd16(0xA000,0) & 0xff) != 99) { printf("FAIL: colormap remap got %02x\n", vga_rd16(0xA000,0)&0xff); fail=1; }
        printf("colormap remap OK\n");
    }

    /* brightness remap 0x8D9F smoke */
    {
        unsigned src = 0x10000u;
        unsigned dstc = 0x11000u;
        NWR16(0x41c4, 0xA000);
        NWR16(0xa7de, 0x1000);
        NWR16(0xa7f0, 0x1100);
        /* entry 5: 16,16,16 => (16+8 + 16+8 + 16)>>4 = 64>>4 = 4; +10 = 14 */
        mom_wr8(src + 5*3+0, 16); mom_wr8(src + 5*3+1, 16); mom_wr8(src + 5*3+2, 16);
        vga_out(0x3c4,0x02); vga_out(0x3c5,1);
        vga_wr8(0xA000,0,5);
        vga_brightness_remap_rect_planar(0,0,0,0, 10);
        vga_out(0x3ce,0x04); vga_out(0x3cf,0);
        if ((vga_rd16(0xA000,0) & 0xff) != 14) { printf("FAIL: brightness remap got %02x\n", vga_rd16(0xA000,0)&0xff); fail=1; }
        (void)dstc;
        printf("brightness remap OK\n");
    }

    /* hgradient dithered rect 0x8FCC smoke */
    {
        int i;
        NWR16(0x41c4, 0xA000);
        for (i=0;i<8;i++) NWR8((u16)(0x4214+i), 0);
        vga_out(0x3c4,0x02); vga_out(0x3c5,0x0f);
        for (i=0;i<0x4000;i++) vga_wr8(0xA000,(u16)i,0);
        vga_fill_rect_dithered_hgradient_planar(0,0,1,0, 50, 2, 1, 0);
        vga_out(0x3ce,0x04); vga_out(0x3cf,0);
        if ((vga_rd16(0xA000,0) & 0xff) != 51) { printf("FAIL: hgrad x0 got %02x\n", vga_rd16(0xA000,0)&0xff); fail=1; }
        vga_out(0x3cf,1);
        if ((vga_rd16(0xA000,0) & 0xff) != 51) { printf("FAIL: hgrad x1 got %02x\n", vga_rd16(0xA000,0)&0xff); fail=1; }
        printf("hgradient dithered rect OK\n");
    }

    /* 0x4F42-0x501F: fixed-argument output wrappers.
     * The 0x503D/0x5453-forwarding variants are checked against the real
     * loaders at the end of the suite, where the LBX environment is set. */
    printf("output wrappers OK\n");

    /* 0xD6D9 / 0xD724: geometry estimates */
    {
        if (FUNC_0D6D9(10, 10, 16, 13) != 7 ||
            FUNC_0D6D9(16, 13, 10, 10) != 7 ||
            FUNC_0D6D9(0, 0, 5, 0) != 5 ||
            FUNC_0D6D9(0, 0, 0, 7) != 7 ||
            FUNC_0D6D9(0, 0, 8, 0xfffc) != 10) {
            printf("FAIL: FUNC_0D6D9\n"); fail = 1;
        }
        if (FUNC_0D724(10, 10, 20, 25, 3) != 15 ||
            FUNC_0D724(20, 25, 10, 10, 3) != 15 ||
            FUNC_0D724(0, 0, 4, 2, 10) != 4 ||
            FUNC_0D724(0, 0, 4, 2, 1) != 3) {
            printf("FAIL: FUNC_0D724\n"); fail = 1;
        }
        printf("geometry estimates OK\n");
    }

    /* 0x4BC9: structure width helper */
    {
        mom_wr16((0x2200u << 4) + 8, 30);
        mom_wr16((0x2200u << 4) + 0x0a, 10);
        if (FUNC_04BC9(0x2200) != 20) { printf("FAIL: 4BC9 width\n"); fail = 1; }
        else printf("width helper OK\n");
    }

    /* 0xE768: fill all four VGA planes from a source segment */
    {
        u16 seg = 0x2100;
        unsigned base = (unsigned)seg << 4;
        u16 i;
        int p;
        for (i = 0; i < 0x40; ++i) mom_wr16(base + ((unsigned)i << 1), (u16)(0x1000 + i));
        NWR16(0x41c4, 0xA000);
        vga_out(0x3c4, 2);            /* select the map-mask register */
        FUNC_0E768(seg);
        for (p = 0; p < 4; ++p) {
            vga_out(0x3ce, 4); vga_out(0x3cf, (u8)p);
            for (i = 0; i < 0x40; ++i) {
                if (vga_rd16(0xA000, (u16)(i << 1)) != (u16)(0x1000 + i)) {
                    printf("FAIL: FUNC_0E768 plane %d word %u\n", p, i); fail = 1; break;
                }
            }
        }
        vga_out(0x3c5, 0x0f);         /* restore defaults */
        vga_out(0x3ce, 4); vga_out(0x3cf, 0);
        printf("plane fill OK\n");
    }

    /* 0x7F2C / 0x7FA0 / 0x801C: clipping rectangle */
    {
        int i;
        NWR16(0x41c4, 0xA000);
        vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
        for (i = 0; i < 0x4000; ++i) vga_wr8(0xA000, (u16)i, 0);
        vga_out(0x3ce, 4); vga_out(0x3cf, 0);

        FUNC_07F2C(10, 20, 5, 15);      /* corners are ordered */
        if (NRD16(0x41b2) != 5 || NRD16(0x41b4) != 15 ||
            NRD16(0x41b6) != 10 || NRD16(0x41b8) != 20) {
            printf("FAIL: clip swap\n"); fail = 1;
        }
        FUNC_07F2C(0xffff, 0xfffe, 0x200, 0x100);   /* clamped to the screen */
        if (NRD16(0x41b2) != 0 || NRD16(0x41b4) != 0 ||
            NRD16(0x41b6) != 0x13f || NRD16(0x41b8) != 0xc7) {
            printf("FAIL: clip clamp\n"); fail = 1;
        }

        FUNC_07F2C(0, 0, 99, 99);
        (void)FUNC_07FA0(10, 10, 20, 20, 5);          /* inside */
        if (vga_rd16(0xA000, (u16)(10 * 80 + 2)) == 0) { printf("FAIL: clipped fill inside\n"); fail = 1; }
        (void)FUNC_07FA0(90, 90, 200, 200, 7);        /* clamped to 99 */
        if (vga_rd16(0xA000, (u16)(99 * 80 + 24)) == 0 ||
            vga_rd16(0xA000, (u16)(99 * 80 + 25)) != 0) {
            printf("FAIL: clipped fill clamp\n"); fail = 1;
        }
        (void)FUNC_07FA0(0xfff6, 10, 0xfffb, 20, 9);  /* fully left of the clip */
        if (vga_rd16(0xA000, (u16)(10 * 80)) != 0) { printf("FAIL: clipped fill outside\n"); fail = 1; }

        vga_out(0x3ce, 4); vga_out(0x3cf, 2);   /* x&3 == 2 -> plane 2 */
        (void)FUNC_0801C(50, 50, 9);
        if (vga_rd16(0xA000, (u16)(50 * 80 + 12)) == 0) { printf("FAIL: clipped pixel inside\n"); fail = 1; }
        (void)FUNC_0801C(150, 50, 9);
        if (vga_rd16(0xA000, (u16)(50 * 80 + 37)) != 0) { printf("FAIL: clipped pixel outside\n"); fail = 1; }

        vga_out(0x3c5, 0x0f);
        printf("clipping OK\n");
    }

    /* 0xACAA / 0xAE41 / 0xAEBF: glyph blitting */
    {
        u16 font_seg = 0x2100;
        unsigned fb = (unsigned)font_seg << 4;
        u16 i;
        NWR16(0xa816, font_seg);
        NWR16(0x41c4, 0xA000);
        for (i = 0; i < 16; ++i) mom_wr8(fb + i, (u8)(0xa0 + i));   /* color table */
        mom_wr16(fb + 0x48, 2);                                    /* spacing */
        for (i = 0; i < 0x5e; ++i) mom_wr8(fb + 0x4a + i, 3);      /* widths */
        mom_wr16(fb + 0xaa + (('A' - 0x20) * 2), 0x400);
        mom_wr8(fb + 0x400, 0x21); mom_wr8(fb + 0x401, 0x80);
        mom_wr8(fb + 0x402, 0x21); mom_wr8(fb + 0x403, 0x80);
        mom_wr8(fb + 0x404, 0x21); mom_wr8(fb + 0x405, 0x80);

        vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
        for (i = 0; i < 0x4000; ++i) vga_wr8(0xA000, (u16)i, 0);

        if (FUNC_0ACAA(1, 2, 'A') != 6 || FUNC_0ACAA(5, 0, 0x7e) != 5) {
            printf("FAIL: ACAA next x\n"); fail = 1;
        }
        /* x=1 -> plane 1: rows 2,3 ; planes 2 and 3: row 2 */
        vga_out(0x3ce, 4); vga_out(0x3cf, 1);
        if ((vga_rd16(0xA000, 0xa0) & 0xff) != 0xa1 ||
            (vga_rd16(0xA000, 0xf0) & 0xff) != 0xa1) {
            printf("FAIL: glyph plane1\n"); fail = 1;
        }
        vga_out(0x3cf, 2);
        if ((vga_rd16(0xA000, 0xa0) & 0xff) != 0xa1) { printf("FAIL: glyph plane2\n"); fail = 1; }
        vga_out(0x3cf, 3);
        if ((vga_rd16(0xA000, 0xa0) & 0xff) != 0xa1) { printf("FAIL: glyph plane3\n"); fail = 1; }

        /* opaque blit: transparent run skips a row, then writes the cmd byte */
        mom_wr8(fb + 0x410, 0x20); mom_wr8(fb + 0x411, 0x80);
        mom_wr8(fb + 0x412, 0x80); mom_wr8(fb + 0x413, 0x80);
        vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
        for (i = 0; i < 0x4000; ++i) vga_wr8(0xA000, (u16)i, 0);
        FUNC_0AEBF(0x410, 0, 3, 0xA000);
        vga_out(0x3ce, 4); vga_out(0x3cf, 0);
        if ((vga_rd16(0xA000, 0) & 0xff) != 0 ||
            (vga_rd16(0xA000, 0x50) & 0xff) != 0x20) {
            printf("FAIL: opaque glyph\n"); fail = 1;
        }

        /* clipped char draw: x=1 while the clip starts at x=2 */
        mom_wr16(fb + 0x10, 8);                       /* font height */
        FUNC_07F2C(2, 0, 99, 99);
        vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
        for (i = 0; i < 0x4000; ++i) vga_wr8(0xA000, (u16)i, 0);
        if (FUNC_0A3AF(1, 2, 'A') != 6) { printf("FAIL: A3AF next\n"); fail = 1; }
        vga_out(0x3ce, 4); vga_out(0x3cf, 2);
        if ((vga_rd16(0xA000, 0xa0) & 0xff) != 0xa1) { printf("FAIL: A3AF plane2\n"); fail = 1; }
        vga_out(0x3cf, 3);
        if ((vga_rd16(0xA000, 0xa0) & 0xff) != 0xa1) { printf("FAIL: A3AF plane3\n"); fail = 1; }

        /* string draw: "AB" advances 5 per char */
        FUNC_07F2C(0, 0, 99, 99);
        mom_wr16(fb + 0xaa + (('B' - 0x20) * 2), 0x420);
        mom_wr8(fb + 0x420, 0x11); mom_wr8(fb + 0x421, 0x80);
        mom_wr8(fb + 0x422, 0x80); mom_wr8(fb + 0x423, 0x80);
        NWR8(0xc900, 'A'); NWR8(0xc901, 'B'); NWR8(0xc902, 0);
        if (FUNC_0A296(0, 0, 0xc900, 0) != 10) { printf("FAIL: A296 string\n"); fail = 1; }
        NWR8(0xc910, 'A'); NWR8(0xc911, 0x0d); NWR8(0xc912, 'B'); NWR8(0xc913, 0);
        if (FUNC_0A296(0, 0, 0xc910, 0) != 5) { printf("FAIL: A296 stop\n"); fail = 1; }
        printf("glyph blit OK\n");
    }

    /* 0xA0DC / 0x9F94: styled decoration and framed message */
    {
        u16 i, nonzero;
        NWR16(0xa816, 0x2100);
        NWR16(0x41c4, 0xA000);
        NWR16(0x4314, 0x33);
        mom_wr8(0x21000 + 0x12, 0);          /* style 0 */
        FUNC_07F2C(0, 0, 99, 99);
        vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
        for (i = 0; i < 0x4000; ++i) vga_wr8(0xA000, (u16)i, 0);
        NWR8(0xc930, 'A'); NWR8(0xc931, 0);
        FUNC_0A0DC(1, 1, 0xc930);
        vga_out(0x3ce, 4); vga_out(0x3cf, 1);
        if ((vga_rd16(0xA000, 0x50) & 0xff) == 0) { printf("FAIL: A0DC text\n"); fail = 1; }

        /* style 2 fills the font color table from DS:4314, then 0x9D78
         * replaces it with the palette of the font's current style byte */
        mom_wr8(0x21000 + 0x12, 2);
        mom_wr8(0x21000 + 0x13, 1);
        mom_wr16(0x21024, 0x1234);
        mom_wr16(0x21032, 0x5678);
        FUNC_0A0DC(1, 1, 0xc930);
        if (mom_rd16(0x21000) != 0x1234 || mom_rd16(0x2100e) != 0x5678) {
            printf("FAIL: A0DC colors\n"); fail = 1;
        }
        mom_wr8(0x21000 + 0x12, 0);

        /* 0x9F94: framed message; clip/video/font state must be restored */
        NWR16(0x41c6, 0);
        NWR16(0x41c4, 0xA000);
        {
            u16 cx0 = NRD16(0x41b2), cy0 = NRD16(0x41b4);
            u16 cx1 = NRD16(0x41b6), cy1 = NRD16(0x41b8);
            u16 a10 = NRD16(0xa810), a0e = NRD16(0xa80e);
            FUNC_09F94(1, 2, 0xc930);
            if (NRD16(0x41c4) != 0xa000 || NRD16(0x41b2) != cx0 ||
                NRD16(0x41b4) != cy0 || NRD16(0x41b6) != cx1 ||
                NRD16(0x41b8) != cy1 || NRD16(0xa810) != a10 ||
                NRD16(0xa80e) != a0e) {
                printf("FAIL: 9F94 restore\n"); fail = 1;
            }
        }
        nonzero = 0;
        vga_out(0x3ce, 4); vga_out(0x3cf, 0);
        for (i = (u16)(17 * 80); i < (u16)(34 * 80); ++i)
            if ((vga_rd16(0xA000, i) & 0xff) != 0) { nonzero = 1; break; }
        if (!nonzero) { printf("FAIL: 9F94 box\n"); fail = 1; }
        printf("window draw OK\n");
    }

    /* 0x9DD1: gated framed message with a number */
    {
        u16 font_seg = 0x2100;
        unsigned fb = (unsigned)font_seg << 4;
        u16 i;
        NWR16(0xa816, font_seg);
        NWR16(0x41c4, 0xA000);
        NWR16(0x4314, 0x33);
        NWR16(0x434e, 0);
        mom_wr8(fb + 0x12, 0);
        mom_wr16(fb + 0x48, 2);
        for (i = 0; i < 0x5e; ++i) mom_wr8(fb + 0x4a + i, 1);
        for (i = 0; i < 0x5e; ++i) mom_wr16(fb + 0xaa + i * 2, 0x500);
        mom_wr8(fb + 0x500, 0x11); mom_wr8(fb + 0x501, 0x80);
        mom_wr16(fb + 0x10, 8);
        FUNC_07F2C(0, 0, 0x13f, 0xc7);
        NWR8(0xce60, 'A'); NWR8(0xce61, 'B'); NWR8(0xce62, 0);
        (void)FUNC_09DD1(2, 2, 42, 0xce60);
        if (NRD8(0x9490) != '4' || NRD8(0x9491) != '2' || NRD8(0x9492) != 0) {
            printf("FAIL: 9DD1 number\n"); fail = 1;
        }
        NWR16(0x434e, 1);
        if (FUNC_09DD1(2, 2, 42, 0xce60) != 0) { printf("FAIL: 9DD1 gate\n"); fail = 1; }
        NWR16(0x434e, 0);
        printf("boxed number message OK\n");
    }

    /* memory primitives + bit arrays (0xCD80-0xD198) */
    {
        u16 i;
        /* near memcpy */
        for (i = 0; i < 8; ++i) NWR8((u16)(0xc000 + i), (u8)(0x10 + i));
        near_memcpy(0xc100, 0xc000, 8);
        for (i = 0; i < 8; ++i)
            if (NRD8((u16)(0xc100 + i)) != (u8)(0x10 + i)) { printf("FAIL: near_memcpy\n"); fail = 1; break; }

        /* near "keep smaller" */
        NWR8(0xc200, 5); NWR8(0xc201, 1); NWR8(0xc202, 9);
        NWR8(0xc210, 3); NWR8(0xc211, 7); NWR8(0xc212, 2);
        near_mem_min(0xc200, 0xc210, 3);
        if (NRD8(0xc200) != 3 || NRD8(0xc201) != 1 || NRD8(0xc202) != 2) {
            printf("FAIL: near_mem_min\n"); fail = 1;
        }

        /* near memzero / memset */
        for (i = 0; i < 6; ++i) NWR8((u16)(0xc220 + i), 0xaa);
        near_memzero(0xc220, 4);
        if (NRD8(0xc220) || NRD8(0xc221) || NRD8(0xc222) || NRD8(0xc223) || NRD8(0xc224) != 0xaa) {
            printf("FAIL: near_memzero\n"); fail = 1;
        }
        near_memset(0xc230, 5, 0x5a);
        for (i = 0; i < 5; ++i)
            if (NRD8((u16)(0xc230 + i)) != 0x5a) { printf("FAIL: near_memset\n"); fail = 1; break; }

        /* delete row 1 of a 4x3 array */
        for (i = 0; i < 12; ++i) NWR8((u16)(0xc240 + i), (u8)(i + 1));
        array_delete_row(1, 0xc240, 3, 4);
        if (NRD8(0xc240) != 1 || NRD8(0xc243) != 7 || NRD8(0xc246) != 10 ||
            NRD8(0xc249) != 0) { printf("FAIL: array_delete_row\n"); fail = 1; }
        /* deleting the last row only zeroes it */
        array_delete_row(3, 0xc240, 3, 4);
        if (NRD8(0xc240) != 1 || NRD8(0xc249) != 0) { printf("FAIL: array_delete_row last\n"); fail = 1; }

        /* far row shift: 4 rows x 2 at 21d1:c300, last row is not zeroed */
        for (i = 0; i < 8; ++i) NWR8((u16)(0xc300 + i), (u8)((i >> 1) + 1));
        array_shift_rows_far(1, 0xc300, 0x21d1, 2, 4);
        if (NRD8(0xc300) != 1 || NRD8(0xc302) != 3 || NRD8(0xc304) != 4 ||
            NRD8(0xc306) != 4) { printf("FAIL: array_shift_rows_far\n"); fail = 1; }
        array_shift_rows_far(3, 0xc300, 0x21d1, 2, 4);   /* index+1 >= count: no-op */
        if (NRD8(0xc306) != 4) { printf("FAIL: array_shift_rows_far guard\n"); fail = 1; }

        /* far "keep smaller", segment 0 means DS */
        NWR8(0xc400, 5); NWR8(0xc410, 2);
        far_mem_min(0xc400, 0, 0xc410, 0, 1);
        if (NRD8(0xc400) != 2) { printf("FAIL: far_mem_min\n"); fail = 1; }

        /* far memzero / memset with an explicit segment */
        for (i = 0; i < 4; ++i) NWR8((u16)(0xc420 + i), 0xff);
        far_memzero(0xc420, 0x21d1, 3);
        if (NRD8(0xc420) || NRD8(0xc422) || NRD8(0xc423) != 0xff) { printf("FAIL: far_memzero\n"); fail = 1; }
        far_memset(0xc430, 0x21d1, 4, 0x77);
        for (i = 0; i < 4; ++i)
            if (NRD8((u16)(0xc430 + i)) != 0x77) { printf("FAIL: far_memset\n"); fail = 1; break; }

        /* word / byte exchange */
        NWR16(0xc440, 0x1234); NWR16(0xc442, 0xabcd);
        swap_words(0xc440, 0xc442);
        if (NRD16(0xc440) != 0xabcd || NRD16(0xc442) != 0x1234) { printf("FAIL: swap_words\n"); fail = 1; }
        NWR8(0xc450, 1); NWR8(0xc451, 2); NWR8(0xc460, 9); NWR8(0xc461, 8);
        swap_bytes(0xc450, 0xc460, 2);
        if (NRD8(0xc450) != 9 || NRD8(0xc451) != 8 ||
            NRD8(0xc460) != 1 || NRD8(0xc461) != 2) { printf("FAIL: swap_bytes\n"); fail = 1; }

        /* far memcpy: odd count (bytes) and even count (words) */
        for (i = 0; i < 5; ++i) NWR8((u16)(0xc470 + i), (u8)(0x30 + i));
        far_memcpy(0xc480, 0x21d1, 0xc470, 0x21d1, 5);
        for (i = 0; i < 5; ++i)
            if (NRD8((u16)(0xc480 + i)) != (u8)(0x30 + i)) { printf("FAIL: far_memcpy odd\n"); fail = 1; break; }
        for (i = 0; i < 6; ++i) NWR8((u16)(0xc490 + i), (u8)(0x40 + i));
        far_memcpy(0xc4a0, 0x21d1, 0xc490, 0x21d1, 6);
        for (i = 0; i < 6; ++i)
            if (NRD8((u16)(0xc4a0 + i)) != (u8)(0x40 + i)) { printf("FAIL: far_memcpy even\n"); fail = 1; break; }

        /* far bit array (mask table comes from the real binary at DS:4322) */
        for (i = 0; i < 4; ++i) NWR8((u16)(0xc500 + i), 0);
        bitarray_set_far(0, 0xc500, 0x21d1);
        bitarray_set_far(3, 0xc500, 0x21d1);
        bitarray_set_far(9, 0xc500, 0x21d1);
        if (NRD8(0xc500) != 0x09 || NRD8(0xc501) != 0x02) { printf("FAIL: bitarray_set_far\n"); fail = 1; }
        if (bitarray_test_far(3, 0xc500, 0x21d1) != 1 ||
            bitarray_test_far(2, 0xc500, 0x21d1) != 0) { printf("FAIL: bitarray_test_far\n"); fail = 1; }
        bitarray_clear_far(3, 0xc500, 0x21d1);
        if (NRD8(0xc500) != 0x01) { printf("FAIL: bitarray_clear_far\n"); fail = 1; }

        /* near bit array */
        for (i = 0; i < 3; ++i) NWR8((u16)(0xc520 + i), 0);
        bitarray_set(0, 0xc520); bitarray_set(7, 0xc520); bitarray_set(15, 0xc520);
        if (NRD8(0xc520) != 0x81 || NRD8(0xc521) != 0x80) { printf("FAIL: bitarray_set\n"); fail = 1; }
        if (bitarray_test(7, 0xc520) != 1 || bitarray_test(6, 0xc520) != 0) {
            printf("FAIL: bitarray_test\n"); fail = 1;
        }
        bitarray_toggle(7, 0xc520);
        if (NRD8(0xc520) != 0x01) { printf("FAIL: bitarray_toggle\n"); fail = 1; }

        /* four-word global setter */
        set_4332_globals(0x1111, 0x2222, 0x3333, 0x4444);
        if (NRD16(0x4332) != 0x1111 || NRD16(0x4334) != 0x2222 ||
            NRD16(0x4336) != 0x3333 || NRD16(0x4338) != 0x4444) {
            printf("FAIL: set_4332_globals\n"); fail = 1;
        }
        printf("memory + bit-array helpers OK\n");
    }

    /* 0xCD14 / 0xCD4A: in-place ASCII case conversion */
    {
        const char *mixed = "aBc. z" "\x82" "Z";
        u16 i;
        char buf[16];
        for (i = 0; mixed[i]; ++i) NWR8((u16)(0xc600 + i), (u8)mixed[i]);
        NWR8((u16)(0xc600 + i), 0);
        str_upper_0cd14(0xc600);
        for (i = 0; i < 9; ++i) buf[i] = (char)NRD8((u16)(0xc600 + i));
        buf[9] = 0;
        if (strcmp(buf, "ABC. Z" "\x82" "Z") != 0) { printf("FAIL: str_upper\n"); fail = 1; }
        str_lower_0cd4a(0xc600);
        for (i = 0; i < 9; ++i) buf[i] = (char)NRD8((u16)(0xc600 + i));
        buf[9] = 0;
        if (strcmp(buf, "abc. z" "\x82" "z") != 0) { printf("FAIL: str_lower\n"); fail = 1; }
        printf("case conversion OK\n");
    }

    /* 0xCC35 / 0xCC59 / 0xCC84: 32-bit seed and LFSR random */
    {
        NWR16(0x431e, 0x1234); NWR16(0x4320, 0x5678);
        if (get_seed_431e() != 0x56781234u) { printf("FAIL: get_seed_431e\n"); fail = 1; }
        bios_tick_set(0x89abcdefu);
        seed_431e_from_timer();
        if (NRD16(0x431e) != 0xcdef || NRD16(0x4320) != 0x89ab) {
            printf("FAIL: seed from timer\n"); fail = 1;
        }
        NWR16(0x431e, 0x1234); NWR16(0x4320, 0x5678);
        if (random_431e(10) != 10 || NRD16(0x431e) != 0x3c09 || NRD16(0x4320) != 0xdc2b) {
            printf("FAIL: random(10)\n"); fail = 1;
        }
        NWR16(0x431e, 0); NWR16(0x4320, 0);
        if (random_431e(100) != 1 || NRD16(0x431e) != 0x30be || NRD16(0x4320) != 0) {
            printf("FAIL: random zero seed\n"); fail = 1;
        }
        NWR16(0x431e, 0xffff); NWR16(0x4320, 0xffff);
        if (random_431e(0x7fff) != 171) { printf("FAIL: random(0x7fff)\n"); fail = 1; }
        printf("seed/random OK\n");
    }

    /* 0x763C / 0x629E: release active EMS handles from the record table */
    {
        extern u16 ems_freed_get(unsigned i);
        extern void ems_freed_reset(void);
        NWR16(0x4102, 3);
        NWR8(0xa5fb, 1);             NWR16(0xa5fc, 0x1234);
        NWR8((u16)(0xa5fb + 12), 0); NWR16((u16)(0xa5fc + 12), 0x9999);
        NWR8((u16)(0xa5fb + 24), 1); NWR16((u16)(0xa5fc + 24), 0x5678);
        ems_freed_reset();
        release_ems_handles();
        if (ems_freed_get(0) != 0x1234 || ems_freed_get(1) != 0x5678 ||
            ems_freed_get(2) != 0) {
            printf("FAIL: release_ems_handles\n"); fail = 1;
        }
        printf("EMS release OK\n");
    }

    /* 0x62B8: EMS read into a far buffer */
    {
        u16 i;
        NWR16(0x40e4, 0x2300);          /* EMS window segment */
        for (i = 0; i < 0x20; ++i) mom_wr8(0x23000u + i, (u8)(0x40 + i));
        ems_map_calls = 0;
        ems_mapped[0] = ems_mapped[1] = ems_mapped[2] = ems_mapped[3] = 0xffff;
        FUNC_062B8(0x0100, 0x2200, 0x4001, 0, 8, 0x0055);
        if (ems_mapped_handle != 0x55 || ems_mapped[0] != 1 || ems_mapped[1] != 2 ||
            ems_mapped[2] != 3 || ems_mapped[3] != 4 || ems_map_calls != 4) {
            printf("FAIL: 62B8 mapping\n"); fail = 1;
        }
        for (i = 0; i < 8; ++i)
            if (mom_rd8((0x2200u << 4) + 0x100 + i) != (u8)(0x41 + i)) {
                printf("FAIL: 62B8 copy\n"); fail = 1; break;
            }
        printf("EMS read OK\n");
    }

    /* 0x6337 / 0x79E7 / 0x7A12 / 0x79A3: the duplicate EMS read and wrappers */
    {
        u16 i;
        static u8 saved[0x4000];
        NWR16(0x40e4, 0x2300);
        for (i = 0; i < 0x20; ++i) mom_wr8(0x23000u + 1 + i, (u8)(0x60 + i));
        NWR16(0xa5ea, 0x77);

        FUNC_079E7(0xbd00, 4);
        if (ems_mapped_handle != 0x77 || ems_mapped[0] != 0) { printf("FAIL: 79E7 map\n"); fail = 1; }
        for (i = 0; i < 4; ++i)
            if (NRD8((u16)(0xbd00 + i)) != (u8)(0x60 + i)) { printf("FAIL: 79E7 copy\n"); fail = 1; break; }

        FUNC_07A12(0xbd10, 4);
        for (i = 0; i < 4; ++i)
            if (NRD8((u16)(0xbd10 + i)) != (u8)(0x60 + i)) { printf("FAIL: 7A12 copy\n"); fail = 1; break; }

        for (i = 0; i < 0x4000; ++i) saved[i] = NRD8((u16)(0x9000 + i));
        FUNC_079A3(0x9000);
        for (i = 0; i < 8; ++i)
            if (NRD8((u16)(0x9000 + i)) != (u8)(0x60 + i)) { printf("FAIL: 79A3 copy\n"); fail = 1; break; }
        for (i = 0; i < 0x4000; ++i) NWR8((u16)(0x9000 + i), saved[i]);
        printf("EMS read duplicates OK\n");
    }

    /* 0x7A50 / 0x7AFA: block allocation in the EMS-window arena */
    {
        u16 win = 0x2400;
        unsigned wb = (unsigned)win << 4;
        NWR16(0x40e4, win);
        NWR16(0xa5e4, 0);
        NWR16(0xa5e6, 0x1234);
        if (FUNC_07A50(0x10) != (u16)(win + 1)) { printf("FAIL: 7A50 ret\n"); fail = 1; }
        if (mom_rd16(wb + 4) != 0x12fa || mom_rd16(wb + 6) != 0x4ecf ||
            mom_rd16(wb + 8) != 0x10 || mom_rd16(wb + 0xa) != 1 ||
            mom_rd16(wb + 0xe) != 1) {
            printf("FAIL: 7A50 header\n"); fail = 1;
        }
        if (NRD16(0xa5e4) != 0x12) {
            printf("FAIL: 7A50 cursor %04x\n", NRD16(0xa5e4)); fail = 1;
        }
        if (FUNC_07AFA(0x10) != (u16)(win + 0x13)) { printf("FAIL: 7AFA ret\n"); fail = 1; }
        {
            unsigned wb2 = (unsigned)(win + 0x12) << 4;
            if (mom_rd16(wb2 + 4) != 0x12fa || mom_rd16(wb2 + 6) != 0x4ecf ||
                mom_rd16(wb2 + 8) != 0x10) {
                printf("FAIL: 7AFA header\n"); fail = 1;
            }
        }
        if (NRD16(0xa5e4) != 0x24) { printf("FAIL: 7AFA cursor\n"); fail = 1; }
        printf("EMS arena alloc OK\n");
    }

    /* 0x75B1: resource record lookup */
    {
        NWR16(0x4102, 2);
        NWR8(0xa5f2, 'F'); NWR8(0xa5f3, 'O'); NWR8(0xa5f4, 'O'); NWR8(0xa5f5, 0);
        NWR8(0xa5fb, 2); NWR16(0xa5fc, 0x1234);
        NWR8(0xa5fe, 'B'); NWR8(0xa5ff, 'A'); NWR8(0xa600, 'R'); NWR8(0xa601, 0);
        NWR8(0xa607, 0x80); NWR16(0xa608, 0x5678);

        NWR8(0xcd00, 'b'); NWR8(0xcd01, 'a'); NWR8(0xcd02, 'r'); NWR8(0xcd03, 0);
        NWR16(0xa5ec, 0xffff);
        if (FUNC_075B1(0xcd00) != 0x5678 || NRD16(0xa5ec) != 0xff80) {
            printf("FAIL: 75B1 BAR\n"); fail = 1;
        }
        NWR8(0xcd00, 'F'); NWR8(0xcd01, 'O'); NWR8(0xcd02, 'O'); NWR8(0xcd03, 0);
        if (FUNC_075B1(0xcd00) != 0x1234 || NRD16(0xa5ec) != 2) {
            printf("FAIL: 75B1 FOO\n"); fail = 1;
        }
        NWR8(0xcd00, 'X'); NWR8(0xcd01, 0);
        if (FUNC_075B1(0xcd00) != 0) { printf("FAIL: 75B1 miss\n"); fail = 1; }
        printf("resource lookup OK\n");
    }

    /* 0x43D6: missing game-file report (0x45E4 stub records the message) */
    {
        extern char stub_fatal_message[160];
        const char *name = "TEST.GAM";
        u16 i;
        for (i = 0; name[i]; ++i) NWR8((u16)(0xc700 + i), (u8)name[i]);
        NWR8((u16)(0xc700 + i), 0);
        NWR16(0x4102, 0);           /* no EMS handles */
        NWR16(0x41c4, 0xa000);      /* default video page */
        NWR16(0x4390, 0);           /* mouse disabled for teardown */
        stub_fatal_message[0] = 0;
        report_missing_game_file(0xc700, 0, 0, 0);
        if (strcmp(stub_fatal_message,
                   "Error- game file TEST.GAM could not be found") != 0) {
            printf("FAIL: 43D6 message: %s\n", stub_fatal_message); fail = 1;
        }
        printf("game file error report OK\n");
    }

    /* exec path: 0x303 command tail, 0x3AC environment block, 0x18BF / 0x131D */
    {
        u16 argv = 0xca00;
        u16 i;

        NWR8(0xca20, 'P'); NWR8(0xca21, 'R'); NWR8(0xca22, 'O');
        NWR8(0xca23, 'G'); NWR8(0xca24, 0);
        NWR8(0xca30, 'A'); NWR8(0xca31, 0);
        NWR8(0xca40, 'B'); NWR8(0xca41, 'C'); NWR8(0xca42, 0);
        NWR16((u16)(argv + 0), 0xca20);
        NWR16((u16)(argv + 2), 0xca30);
        NWR16((u16)(argv + 4), 0xca40);
        NWR16((u16)(argv + 6), 0);

        /* command tail: length byte + args (skipping argv[0]) + CR */
        heap_reset(0xd000);
        {
            u16 tail = build_command_tail(argv);
            if (tail != 0xd004 || NRD8(tail) != 5 ||
                NRD8((u16)(tail + 1)) != ' ' || NRD8((u16)(tail + 2)) != 'A' ||
                NRD8((u16)(tail + 3)) != ' ' || NRD8((u16)(tail + 4)) != 'B' ||
                NRD8((u16)(tail + 5)) != 'C' || NRD8((u16)(tail + 6)) != 0x0d) {
                printf("FAIL: build_command_tail\n"); fail = 1;
            }
        }
        /* over the 0x7f DOS limit -> failure */
        for (i = 0; i < 0x7f; ++i) NWR8((u16)(0xcb00 + i), 'X');
        NWR8((u16)(0xcb00 + 0x7f), 0);
        NWR16((u16)(argv + 2), 0xcb00);
        heap_reset(0xd000);
        if (build_command_tail(argv) != 0) { printf("FAIL: cmd tail overflow\n"); fail = 1; }
        NWR16((u16)(argv + 2), 0xca30);

        /* environment vector: one "K=V" entry */
        NWR8(0xcc10, 'K'); NWR8(0xcc11, '='); NWR8(0xcc12, 'V'); NWR8(0xcc13, 0);
        NWR16(0xcc00, 0xcc10);
        NWR16(0xcc02, 0);
        NWR16(0x5288, 0xcc00);

        /* exec_program dispatch */
        NWR16((u16)(argv + 4), 0);
        heap_reset(0xd000);
        recorded_handler_calls = 0;
        dos_find_result = 0;
        if (exec_program(record_handler, 0xca20, argv, 0, 0) != 0x1234 ||
            recorded_handler_calls != 1) {
            printf("FAIL: exec_program result\n"); fail = 1;
        }
        /* the program name was resolved to a full path in the 0xa9f5 buffer */
        if (recorded_handler_args[0] != 0xa9f5 ||
            NRD8(0xa9f6) != ':' || NRD8(0xa9f7) != '\\' ||
            NRD8(0xa9f8) != 'M' || NRD8(0xa9fa) != 'M' ||
            NRD8(0xa9fb) != '\\' || NRD8(0xa9fc) != 'P' ||
            NRD8(0xa9ff) != 'G' || NRD8(0xaa00) != 0) {
            printf("FAIL: exec_program args\n"); fail = 1;
        }
        {
            u16 e = recorded_handler_args[2];
            if (NRD8(e) != 'K' || NRD8((u16)(e + 1)) != '=' || NRD8((u16)(e + 2)) != 'V' ||
                NRD8((u16)(e + 3)) != 0 || NRD8((u16)(e + 4)) != 0 ||
                NRD16((u16)(e + 5)) != 1 || NRD8((u16)(e + 7)) != 'P' ||
                NRD8((u16)(e + 10)) != 'G' || NRD8((u16)(e + 11)) != 0) {
                printf("FAIL: environment block\n"); fail = 1;
            }
        }
        /* both blocks were returned: the heap is empty again */
        if (NRD16(0x5274) != 0 || NRD16(0x5276) != 0 ||
            NRD16(0x5278) != 0 || NRD16(0x9c) != 0xd000) {
            printf("FAIL: exec heap cleanup\n"); fail = 1;
        }

        printf("exec path OK\n");
    }

    /* 0x10EE: load and enter a child program */
    {
        static const u8 mz[0x18] = {
            0x4d, 0x5a, 0x00, 0x01, 0x01, 0x00, 0x00, 0x00,
            0x10, 0x00, 0x00, 0x00, 0xff, 0xff, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
        };
        const char *prog = "PROG.EXE";
        const char *env  = "K=V";
        u16 i;
        u16 stub_seg = 0x19e9;   /* 0x1000 max + 0xa00 psp - 0x17 */

        for (i = 0; prog[i]; ++i) NWR8((u16)(0xca80 + i), (u8)prog[i]);
        NWR8((u16)(0xca80 + i), 0);
        NWR8((u16)(0xca80 + i + 1), 0x0d);      /* stops the second FCB scan */
        NWR8(0xca90, 2); NWR8(0xca91, ' '); NWR8(0xca92, 'A'); NWR8(0xca93, 0x0d);
        for (i = 0; env[i]; ++i) NWR8((u16)(0xcaa0 + i), (u8)env[i]);
        NWR8((u16)(0xcaa0 + i), 0); i++;        /* end of the env string */
        NWR8((u16)(0xcaa0 + i), 0); i++;        /* double NUL terminator */
        NWR16((u16)(0xcaa0 + i), 1); i = (u16)(i + 2);
        NWR8((u16)(0xcaa0 + i), 'P'); NWR8((u16)(0xcaa1 + i), 'R');
        NWR8((u16)(0xcaa2 + i), 'O'); NWR8((u16)(0xcaa3 + i), 'G');
        NWR8((u16)(0xcaa4 + i), 0);

        NWR16(0x8c, 0x0900);        /* environment segment */
        NWR16(0x90, 0x0a00);        /* PSP segment */
        NWR8(0x92, 6);             /* DOS >= 3 */
        NWR16(0x5288, 0xcaa0);
        mom_wr16(((unsigned)0x0900 - 1) << 4, 0);   /* unused */
        mom_wr16((((unsigned)0x0900 - 1) << 4) + 3, 0xffff); /* MCB size */
        mom_wr16(((unsigned)0x0a00 << 4) + 0x2c, 0x0900);    /* PSP env ptr */
        dos_handle_set_buf(5, mz, 0x18);
        dos_max_paras = 0x1000;
        dos_parse_fcb_calls = 0;
        NWR16(0x1080, 0); NWR16(0x1078, 0);
        NWR16(0x1082, 0); NWR16(0x1084, 0);
        exec_entered[0] = exec_entered[1] = 0;

        if (dos_exec(0xca80, 0xca90, 0xcaa0) != 0) {
            printf("FAIL: dos_exec returned error\n"); fail = 1;
        }
        /* command tail in the PSP */
        if (mom_rd8(0xa080) != 2 || mom_rd8(0xa081) != ' ' || mom_rd8(0xa082) != 'A' ||
            mom_rd8(0xa083) != 0x0d) {
            printf("FAIL: dos_exec PSP tail\n"); fail = 1;
        }
        /* FCB parses: both on the tail (FCB1 at 0x5c, FCB2 at 0x6c) */
        if (dos_parse_fcb_psp != 0x0a00 || dos_parse_fcb_calls != 2 ||
            dos_parse_fcb_fcb[0] != 0x5c || dos_parse_fcb_str[0] != 0xca91 ||
            dos_parse_fcb_fcb[1] != 0x6c || dos_parse_fcb_str[1] != 0xca91) {
            printf("FAIL: dos_exec FCB parses %u %04x %04x\n", dos_parse_fcb_calls,
                   dos_parse_fcb_fcb[0], dos_parse_fcb_str[0]); fail = 1;
        }
        /* template patches */
        if (mom_rd16(0x1016) != 0x0a00 || mom_rd16(0x10eb) != 0x0900 ||
            mom_rd8(0x10ed) != 1 || mom_rd16(0x1080) != 0x0a10 ||
            mom_rd16(0x1078) != 0x0a10 || mom_rd16(0x1082) != 5 ||
            mom_rd16(0x1084) != 5) {
            printf("FAIL: dos_exec template %04x %04x %04x %04x %04x %04x\n",
                   mom_rd16(0x1016), mom_rd16(0x10eb), mom_rd16(0x1080),
                   mom_rd16(0x1078), mom_rd16(0x1082), mom_rd16(0x1084)); fail = 1;
        }
        /* stub copied and patched */
        if (mom_rd16((unsigned)stub_seg << 4) != mom_rd16(0xf87) ||
            mom_rd16(((unsigned)stub_seg << 4) + 0x8f) != 0x0a00 ||
            mom_rd16(((unsigned)stub_seg << 4) + 0xe3) != 0x5a4d) {
            printf("FAIL: dos_exec stub\n"); fail = 1;
        }
        /* environment copied into the existing env segment */
        if (mom_rd8(0x9000) != 'K' || mom_rd8(0x9001) != '=' || mom_rd8(0x9002) != 'V' ||
            mom_rd8(0x9003) != 0) {
            printf("FAIL: dos_exec env copy\n"); fail = 1;
        }
        if (exec_entered[0] != stub_seg || exec_entered[1] != 0x00ff) {
            printf("FAIL: dos_exec enter %04x:%04x\n", exec_entered[0],
                   exec_entered[1]); fail = 1;
        }

        /* exec_game_file: argv {program, "A", 0} -> tail " A\r" */
        NWR16(0x8c, 0x0900);
        NWR16(0x90, 0x0a00);
        dos_handle_set_buf(5, mz, 0x18);
        exec_entered[0] = exec_entered[1] = 0;
        heap_reset(0xd000);
        exec_game_file(0xca20, 0xca20, 0xca30, 0, 0, 0);
        if (mom_rd8(0xa080) != 2 || mom_rd8(0xa081) != ' ' || mom_rd8(0xa082) != 'A' ||
            mom_rd8(0xa083) != 0x0d) {
            printf("FAIL: exec_game_file PSP tail\n"); fail = 1;
        }
        if (exec_entered[0] != stub_seg || exec_entered[1] != 0x00ff) {
            printf("FAIL: exec_game_file enter\n"); fail = 1;
        }
        printf("EXEC loader OK\n");
    }

    /* near heap allocator: 0x1A25 malloc / 0x1956 free / 0x19AD coalesce */
    {
        u16 a, b, c, brk;
        heap_reset(0xd000);

        /* plain allocate/free in reverse order returns everything */
        a = heap_alloc(0x20);
        b = heap_alloc(0x10);
        c = heap_alloc(0x30);
        if (!a || !b || !c || a == b || b == c || a == c) {
            printf("FAIL: heap alloc\n"); fail = 1;
        }
        NWR16(a, 0x1111); NWR16(b, 0x2222); NWR16(c, 0x3333);
        if (NRD16(a) != 0x1111 || NRD16(b) != 0x2222 || NRD16(c) != 0x3333) {
            printf("FAIL: heap overlap\n"); fail = 1;
        }
        heap_free(c); heap_free(b); heap_free(a);
        if (NRD16(0x5274) != 0 || NRD16(0x5276) != 0 ||
            NRD16(0x5278) != 0 || NRD16(0x9c) != 0xd000) {
            printf("FAIL: heap release\n"); fail = 1;
        }

        /* coalescing: two adjacent freed blocks must satisfy a larger one */
        heap_reset(0xd000);
        a = heap_alloc(0x20);
        b = heap_alloc(0x20);
        c = heap_alloc(0x20);
        brk = NRD16(0x9c);
        heap_free(b);
        heap_free(a);
        if (heap_alloc(0x30) == 0 || NRD16(0x9c) != brk) {
            printf("FAIL: heap coalesce\n"); fail = 1;
        }

        /* realloc: grow moves and copies, shrink stays in place */
        heap_reset(0xd000);
        a = heap_alloc(0x20);
        NWR8(a, 0x5a); NWR8((u16)(a + 1), 0xa5); NWR16((u16)(a + 2), 0x1234);
        b = heap_realloc(a, 0x40);
        if (!b || b == a || NRD8(b) != 0x5a || NRD8((u16)(b + 1)) != 0xa5 ||
            NRD16((u16)(b + 2)) != 0x1234) {
            printf("FAIL: realloc grow\n"); fail = 1;
        }
        c = heap_realloc(b, 0x10);
        if (c != b || NRD16((u16)(c + 2)) != 0x1234) { printf("FAIL: realloc shrink\n"); fail = 1; }
        if (heap_realloc(c, 0) != 0 || NRD16(0x5274) != 0 || NRD16(0x5278) != 0) {
            printf("FAIL: realloc free\n"); fail = 1;
        }
        if (heap_realloc(0, 0x10) == 0) { printf("FAIL: realloc from null\n"); fail = 1; }

        /* out of room: the break cannot cross the emulated stack */
        heap_reset(0xfd00);
        if (heap_alloc(0x200) != 0) { printf("FAIL: heap limit\n"); fail = 1; }
        printf("heap allocator OK\n");
    }

    /* 0x463A / 0x4471: free-memory tracking */
    {
        NWR16(0x3cc2, 0x200);
        update_min_free_memory();          /* 0x2000 paragraphs >> 6 = 0x80 KB */
        if (NRD16(0x3cc2) != 0x80) { printf("FAIL: min free mem 1 %04x\n", NRD16(0x3cc2)); fail = 1; }
        NWR16(0x3cc2, 0x40);
        update_min_free_memory();
        if (NRD16(0x3cc2) != 0x40) { printf("FAIL: min free mem 2\n"); fail = 1; }
        printf("free memory tracking OK\n");
    }

    /* 0x5E76: LBX error messages (checked via the fatal-message recorder) */
    {
        extern char stub_fatal_message[160];
        NWR16(0xa5c4, 77);
        lbx_error(0x28a7, 1, 42, 0);        /* 0x28a7 = "MAINSCRN" */
        if (strcmp(stub_fatal_message,
                   "MAINSCRN.LBX [entry 42]  could not be found.") != 0) {
            printf("FAIL: lbx id1: %s\n", stub_fatal_message); fail = 1;
        }
        lbx_error(0x28a7, 11, 42, 0);
        if (strcmp(stub_fatal_message,
                   "MAINSCRN.LBX cannot be reloaded into EMS w/o being first released.") != 0) {
            printf("FAIL: lbx id11: %s\n", stub_fatal_message); fail = 1;
        }
        lbx_error(0x28a7, 16, 42, 0);
        if (strcmp(stub_fatal_message,
                   "MAINSCRN.LBX [entry 42]  Vga file animation frames cannot exceed 65536 bytes") != 0) {
            printf("FAIL: lbx id16: %s\n", stub_fatal_message); fail = 1;
        }
        printf("LBX error messages OK\n");
    }

    /* 0x607D: open data file by mode string */
    {
        const char *modes[5] = { "r", "rb", "w", "wb", "r+" };
        u16 want[5] = { 0, 0, 1, 1, 2 };
        u16 i;
        for (i = 0; i < 5; ++i) {
            u16 j;
            for (j = 0; modes[i][j]; ++j) NWR8((u16)(0xcd20 + j), (u8)modes[i][j]);
            NWR8((u16)(0xcd20 + j), 0);
            NWR16(0xa5de, 0xffff);
            if (open_data_file(0xc700, 0xcd20) != 5 || dos_open_mode != want[i] ||
                NRD16(0xa5de) != 5) {
                printf("FAIL: 607D mode %s\n", modes[i]); fail = 1;
            }
        }
        printf("open data file OK\n");
    }

    /* 0xEEB8: bitmap descriptor init */
    {
        u16 seg = 0x2200;
        unsigned base = (unsigned)seg << 4;
        u16 i;
        for (i = 0; i < 0x20; ++i) mom_wr8(base + i, 0xff);
        FUNC_0EEB8(3, 4, seg);
        if (mom_rd16(base) != 3 || mom_rd16(base + 2) != 4 ||
            mom_rd16(base + 4) != 0xde0a || mom_rd16(base + 6) != 0 ||
            mom_rd16(base + 8) != 0) { printf("FAIL: EEB8 fields\n"); fail = 1; }
        for (i = 0; i < 12; ++i)
            if (mom_rd8(base + 0x10 + i) != 0) { printf("FAIL: EEB8 clear\n"); fail = 1; break; }
        if (mom_rd8(base + 0x10 + 12) != 0xff) { printf("FAIL: EEB8 bound\n"); fail = 1; }
        printf("bitmap init OK\n");
    }

    /* 0x155E: EMS heap block split */
    {
        u16 seg = 0x2600;
        unsigned base = (unsigned)seg << 4;
        mom_wr16(base, 100);
        if ((u16)FUNC_0155E(seg, 30) != 4) { printf("FAIL: 155E ret\n"); fail = 1; }
        if (mom_rd16(base) != 70 ||
            mom_rd16(base + (70u << 4)) != 30 ||
            mom_rd16(base + (70u << 4) + 2) != seg ||
            mom_rd16(base + ((70u + 30u) << 4) + 2) != (u16)(seg + 70)) {
            printf("FAIL: 155E fields\n"); fail = 1;
        }
        printf("EMS heap split OK\n");
    }

    /* 0x17A2B: panel record hit test */
    {
        u16 recseg = 0x2400;
        unsigned rb = (unsigned)recseg << 4;
        NWR16(0xa8a2, 0x0000);
        NWR16(0xa8a4, recseg);
        NWR16(0xa898, 3);
        mom_wr16(rb + 0x26 + 0, 10); mom_wr16(rb + 0x26 + 2, 10);
        mom_wr16(rb + 0x26 + 4, 30); mom_wr16(rb + 0x26 + 6, 30);
        mom_wr16(rb + 0x4c + 0, 40); mom_wr16(rb + 0x4c + 2, 40);
        mom_wr16(rb + 0x4c + 4, 60); mom_wr16(rb + 0x4c + 6, 60);
        NWR16(0x4398, 1);
        NWR16(0x43b0, 0x2460);
        NWR16(0x2460 + 0, 7); NWR16(0x2460 + 2, 0);
        FUNC_14542(15, 15);
        if (FUNC_17A2B() != 1) { printf("FAIL: 17A2B rec1\n"); fail = 1; }
        FUNC_14542(45, 45);
        if (FUNC_17A2B() != 2) { printf("FAIL: 17A2B rec2\n"); fail = 1; }
        FUNC_14542(100, 100);
        if (FUNC_17A2B() != 0) { printf("FAIL: 17A2B none\n"); fail = 1; }
        printf("panel hit test OK\n");
    }

    /* 0x1417 / 0x1440: EMS heap segment list */
    {
        u16 s = 0x2600, a = 0x2620, b = 0x2640;
        ems_heap_head = 0;
        FUNC_01440(s);
        if (ems_heap_head != s || mom_rd16((s << 4) + 4) != s ||
            mom_rd16((s << 4) + 6) != s) { printf("FAIL: 1440 first\n"); fail = 1; }
        FUNC_01440(a);
        FUNC_01440(b);
        if (mom_rd16((s << 4) + 6) != b || mom_rd16((b << 4) + 6) != a ||
            mom_rd16((a << 4) + 6) != s || mom_rd16((b << 4) + 4) != s ||
            mom_rd16((a << 4) + 4) != b) { printf("FAIL: 1440 chain\n"); fail = 1; }
        FUNC_01417(b);
        if (ems_heap_head != s || mom_rd16((s << 4) + 6) != a ||
            mom_rd16((a << 4) + 4) != s) { printf("FAIL: 1417 unlink\n"); fail = 1; }
        FUNC_01417(s);
        if (ems_heap_head != a || mom_rd16((a << 4) + 6) != a) {
            printf("FAIL: 1417 relink\n"); fail = 1;
        }
        FUNC_01417(a);
        if (ems_heap_head != 0) { printf("FAIL: 1417 clear\n"); fail = 1; }
        printf("EMS heap list OK\n");
    }

    /* 0x1758 / 0x1CEA: EMS block allocation at an address */
    {
        NWR16(0x90, 0x0900);
        NWR16(0xa8, 0x1000);
        NWR16(0xa6, 0x1234);
        NWR16(0x5272, 0);
        /* fast path: the cached size already covers the address */
        if (FUNC_01758(0x4321, 0x08ff) != 1 || NRD16(0xa4) != 0x08ff ||
            NRD16(0xa2) != 0x4321) { printf("FAIL: 1758 fast\n"); fail = 1; }
        /* grow path: resize succeeds */
        NWR16(0x5272, 0);
        dos_resize_result = 0;
        if (FUNC_01758(0x5678, 0x093f) != 1 || NRD16(0x5272) != 1) {
            printf("FAIL: 1758 grow\n"); fail = 1;
        }
        /* clamp to DS:a8 */
        NWR16(0x5272, 0);
        NWR16(0xa8, 0x0910);
        if (FUNC_01758(0, 0x093f) != 1 || NRD16(0x5272) != 0) {
            printf("FAIL: 1758 clamp\n"); fail = 1;
        }
        /* resize failure */
        dos_resize_result = 5;
        if (FUNC_01758(0, 0x093f) != 0 || NRD16(0xa8) != 0x0905 ||
            NRD16(0xa6) != 0) { printf("FAIL: 1758 fail\n"); fail = 1; }
        dos_resize_result = 0;
        if (FUNC_01CEA(0x0900, 0x10) != 0xffff) { printf("FAIL: 1CEA\n"); fail = 1; }
        printf("EMS block alloc OK\n");
    }

    /* 0x721 / 0x180D: far-pointer add and EMS space reservation */
    {
        /* a few packed-add vectors (checked against an instruction model) */
        if (FUNC_00721(0x1234, 0x0000, 0x0045, 0x0000) != 0x01270009u ||
            FUNC_00721(0xffff, 0x0000, 0x0001, 0x0000) != 0x10000000u ||
            FUNC_00721(0, 0, 0, 0) != 0) {
            printf("FAIL: 721 packed add\n"); fail = 1;
        }

        NWR16(0x90, 0);
        NWR16(0xa8, 0x1000);
        NWR16(0xa6, 0);
        NWR16(0x9e, 0);
        NWR16(0xa0, 0);
        NWR16(0x5272, 0);
        NWR16(0xa2, 0);
        NWR16(0xa4, 0);

        if (FUNC_0180D(0, 0x10) != 0xffffffffu) { printf("FAIL: 180D range\n"); fail = 1; }
        if (FUNC_0180D(0, 0) != 0 || NRD16(0x5272) != 1) {
            printf("FAIL: 180D commit\n"); fail = 1;
        }
        NWR16(0xa2, 0x3333); NWR16(0xa4, 0x4444);
        NWR16(0xa6, 0x000f); NWR16(0xa8, 0xffff);   /* normalized maximum */
        if (FUNC_0180D(0, 0) != 0x44443333u || NRD16(0x5272) != 0x11e) {
            printf("FAIL: 180D previous top\n"); fail = 1;
        }
        printf("far pointer add / EMS reserve OK\n");
    }

    /* 0x14A0 / 0x1504: EMS heap init and allocate */
    {
        NWR16(0x90, 0);
        NWR16(0xa2, 0); NWR16(0xa4, 0x1000);
        NWR16(0x9e, 0); NWR16(0xa0, 0);
        NWR16(0xa6, 0x000f); NWR16(0xa8, 0xffff);
        NWR16(0x5272, 0);
        ems_heap_base = 0; ems_heap_cur = 0;
        if ((u16)FUNC_014A0(4) != 4 || ems_heap_base != 0x1000 ||
            ems_heap_cur != 0x1000 || mom_rd16(0x10000) != 4 ||
            mom_rd16(0x10002) != 0x1000) {
            printf("FAIL: 14A0 init %04x %04x\n", ems_heap_base, ems_heap_cur); fail = 1;
        }
        if ((u16)FUNC_01504(2) != 4 || ems_heap_cur == 0x1000 ||
            mom_rd16((unsigned)ems_heap_cur << 4) != 2 ||
            mom_rd16(((unsigned)ems_heap_cur << 4) + 2) != 0x1000) {
            printf("FAIL: 1504 alloc %04x\n", ems_heap_cur); fail = 1;
        }
        printf("EMS heap allocator OK\n");
    }

    /* 0x1581: EMS heap malloc front-end */
    {
        u32 r;
        NWR16(0x90, 0);
        NWR16(0xa2, 0); NWR16(0xa4, 0x1000);
        NWR16(0x9e, 0); NWR16(0xa0, 0);
        NWR16(0xa6, 0x000f); NWR16(0xa8, 0xffff);
        NWR16(0x5272, 0);
        ems_heap_base = 0; ems_heap_cur = 0; ems_heap_head = 0;
        if (FUNC_01581(0, 0) != 0) { printf("FAIL: 1581 zero\n"); fail = 1; }
        if (FUNC_01581(0xffff, 0xffff) != 0) { printf("FAIL: 1581 overflow\n"); fail = 1; }
        r = FUNC_01581(0x20, 0);
        if ((u16)r != 4 || (r >> 16) != ems_heap_base || ems_heap_base == 0 ||
            ems_heap_head != 0 ||
            mom_rd16((unsigned)ems_heap_base << 4) != 3 ||
            mom_rd16(((unsigned)ems_heap_base << 4) + 2) != ems_heap_base) {
            printf("FAIL: 1581 init %08x base=%04x\n", r, ems_heap_base); fail = 1;
        }
        printf("EMS heap malloc OK\n");
    }

    /* 0x490A / 0x4954: EMS allocation wrappers (identical duplicates) */
    {
        NWR16(0x90, 0);
        NWR16(0xa2, 0); NWR16(0xa4, 0x1000);
        NWR16(0x9e, 0); NWR16(0xa0, 0);
        NWR16(0xa6, 0x000f); NWR16(0xa8, 0xffff);
        NWR16(0x5272, 0);
        ems_heap_base = 0; ems_heap_cur = 0; ems_heap_head = 0;
        if (FUNC_04954(0x20) != 0x1001 || NRD16(0xa5c2) != 0x1000 ||
            NRD16(0xa5c0) != 4) {
            printf("FAIL: 4954 alloc %04x %04x\n", NRD16(0xa5c2), NRD16(0xa5c0)); fail = 1;
        }
        NWR16(0xa2, 0); NWR16(0xa4, 0x1000); NWR16(0x5272, 0);
        ems_heap_base = 0; ems_heap_cur = 0; ems_heap_head = 0;
        if (FUNC_0490A(0x20) != 0x1001) { printf("FAIL: 490A alloc\n"); fail = 1; }
        printf("EMS alloc wrappers OK\n");
    }

    /* 0x281B / 0x2698: DOS open/create wrappers */
    {
        NWR16(0x51ca, 8);
        NWR16((u16)(0x51cc + 5 * 2), 0);
        if (FUNC_0281B(0xc700, 0x0102) != 5 ||
            NRD16((u16)(0x51cc + 5 * 2)) != 0x8002) {
            printf("FAIL: 281B open %04x\n", NRD16((u16)(0x51cc + 5 * 2))); fail = 1;
        }
        if (FUNC_02698(0xc700, 0) != 5) { printf("FAIL: 2698 creat\n"); fail = 1; }
        printf("DOS open/create OK\n");
    }

    /* 0x418C: file search */
    {
        u16 i;
        const char *nm = "GAME.LBX";
        for (i = 0; nm[i]; ++i) NWR8((u16)(0xad1e + i), (u8)nm[i]);
        NWR8((u16)(0xad1e + i), 0);
        NWR8(0xce00, '*'); NWR8(0xce01, 0);
        NWR8(0xce10, 0xff);
        dos_find_result = 0;
        if (FUNC_0418C(0xce00, 0xce10) != 0xffff || NRD8(0xce10) != 'G' ||
            NRD8((u16)(0xce14)) != '.') {
            printf("FAIL: 418C found\n"); fail = 1;
        }
        NWR8(0xce00, 0);           /* empty pattern -> find next */
        if (FUNC_0418C(0xce00, 0xce10) != 0xffff) { printf("FAIL: 418C next\n"); fail = 1; }
        dos_find_result = 0x12;    /* no more files */
        if (FUNC_0418C(0xce00, 0xce10) != 0 || NRD8(0xce10) != 0) {
            printf("FAIL: 418C none\n"); fail = 1;
        }
        dos_find_result = 0;
        printf("file search OK\n");
    }

    /* 0x4C6F / 0x486B: resource block registration and error messages */
    {
        extern char stub_fatal_message[160];
        NWR16(0x434e, 0);
        FUNC_04C6F(1, 3);
        if (strcmp(stub_fatal_message,
                   "Dynamic allocation too small for Allocate_Space() of 3 blocks") != 0) {
            printf("FAIL: 4C6F case1: %s\n", stub_fatal_message); fail = 1;
        }
        FUNC_04C6F(2, 3);
        if (strcmp(stub_fatal_message,
                   "Failed to reload Allocate_Next_Block(): Short by 3 blocks") != 0) {
            printf("FAIL: 4C6F case2: %s\n", stub_fatal_message); fail = 1;
        }
        FUNC_04C6F(4, 3);
        if (strcmp(stub_fatal_message,
                   "Failed to reload (EMM)  Allocate_Next_Block(): Short by 3 blocks") != 0) {
            printf("FAIL: 4C6F case4: %s\n", stub_fatal_message); fail = 1;
        }

        NWR16(0x90, 0); NWR16(0xa2, 0); NWR16(0xa4, 0x1000);
        NWR16(0x9e, 0); NWR16(0xa0, 0);
        NWR16(0xa6, 0x000f); NWR16(0xa8, 0xffff);
        NWR16(0x5272, 0);
        ems_heap_base = 0; ems_heap_cur = 0; ems_heap_head = 0;
        if (FUNC_0486B(2) != 0x1001 || mom_rd16(0x10014) != 0x12fa ||
            mom_rd16(0x10016) != 0x4ecf || mom_rd16(0x10018) != 2 ||
            mom_rd16(0x1001a) != 1) {
            printf("FAIL: 486B register\n"); fail = 1;
        }

        /* 0x15D7A: allocate (a6*4)/16+1 paragraphs and record the block */
        NWR16(0x90, 0); NWR16(0xa2, 0); NWR16(0xa4, 0x1000);
        NWR16(0x9e, 0); NWR16(0xa0, 0);
        NWR16(0xa6, 0x000f); NWR16(0xa8, 0xffff);
        NWR16(0x5272, 0);
        ems_heap_base = 0; ems_heap_cur = 0; ems_heap_head = 0;
        NWR16(0x4d18, 0); NWR16(0x4d66, 0); NWR16(0x4d64, 0); NWR16(0x4d1a, 0);
        FUNC_15D7A(2, 0x55);
        {
            u16 blk = NRD16(0x4d18);
            if (blk == 0 || NRD16(0x4d66) != 1 || NRD16(0x4d64) != 0x55 ||
                NRD16(0x4d1a) != 2) {
                printf("FAIL: 15D7A globals\n"); fail = 1;
            } else if (mom_rd16(((unsigned)blk << 4) + 4) != 0x12fa ||
                       mom_rd16(((unsigned)blk << 4) + 6) != 0x4ecf ||
                       mom_rd16(((unsigned)blk << 4) + 8) != 1 ||
                       mom_rd16(((unsigned)blk << 4) + 0xa) != 1) {
                printf("FAIL: 15D7A header\n"); fail = 1;
            }
        }
        printf("resource blocks OK\n");
    }

    /* 0xFBxx structure accessors + 0xA8xx field getters */
    {
        u16 seg = 0x2200;
        mom_wr16((seg << 4) + 0, 0x1111);
        mom_wr16((seg << 4) + 2, 0x2222);
        mom_wr16((seg << 4) + 4, 0x3333);
        mom_wr16((seg << 4) + 6, 0x4444);
        if (wrap_fb15(seg) != 0x1111 || wrap_fb29(seg) != 0x2222 ||
            wrap_faeb(seg) != 0x3333 || wrap_fb00(seg) != 0x4444) {
            printf("FAIL: FBxx accessors\n"); fail = 1;
        }
        wrap_fad4(seg);
        if (mom_rd16((seg << 4) + 4) != 0) { printf("FAIL: FAD4 clear\n"); fail = 1; }
        NWR16(0xa810, 0x1010); NWR16(0xa80e, 0x0e0e);
        NWR16(0xa80c, 0x0c0c); NWR16(0xa80a, 0x0a0a);
        if (get_a810() != 0x1010 || get_a80e() != 0x0e0e ||
            get_a80c() != 0x0c0c || get_a80a() != 0x0a0a) {
            printf("FAIL: A8xx getters\n"); fail = 1;
        }
        printf("structure accessors OK\n");
    }

    /* 0x19731 / 0x198BB: panel record registration */
    {
        u16 recseg = 0x2400;
        u16 tmplseg = 0x2300;
        unsigned rb = (unsigned)recseg << 4;
        NWR16(0xa8a2, 0x0000);
        NWR16(0xa8a4, recseg);
        NWR16(0xa898, 0);
        NWR16(0xa810, 0x1111);
        NWR16(0xa80e, 0x2222);
        mom_wr16((unsigned)tmplseg << 4, 100);
        mom_wr16(((unsigned)tmplseg << 4) + 2, 50);
        NWR8(0xce40, 'a');
        if (FUNC_198BB(10, 20, 0x33, tmplseg, 0xce40, 0x55) != 0) {
            printf("FAIL: 198BB index0\n"); fail = 1;
        }
        if (mom_rd16(rb + 0) != 10 || mom_rd16(rb + 2) != 20 ||
            mom_rd16(rb + 4) != 109 || mom_rd16(rb + 6) != 69 ||
            mom_rd16(rb + 8) != 0 || mom_rd16(rb + 0xa) != 0x55 ||
            mom_rd16(rb + 0xc) != 0x1111 || mom_rd16(rb + 0xe) != 0x2222 ||
            mom_rd16(rb + 0x16) != 0x33 || mom_rd16(rb + 0x20) != tmplseg ||
            mom_rd8(rb + 0x24) != 'A') {
            printf("FAIL: 19731 fields\n"); fail = 1;
        }
        NWR8(0xce40, 'z');
        if (FUNC_198BB(1, 2, 3, tmplseg, 0xce40, 4) != 1 ||
            mom_rd16(rb + 0x26) != 1 || mom_rd8(rb + 0x26 + 0x24) != 'Z' ||
            NRD16(0xa898) != 2) {
            printf("FAIL: 198BB index1\n"); fail = 1;
        }
        NWR8(0xce40, 0x60);
        (void)FUNC_198BB(0, 0, 0, tmplseg, 0xce40, 0);
        if (mom_rd8(rb + 2 * 0x26 + 0x24) != 0x60) { printf("FAIL: 19731 char low\n"); fail = 1; }
        NWR8(0xce40, 0x7b);
        (void)FUNC_198BB(0, 0, 0, tmplseg, 0xce40, 0);
        if (mom_rd8(rb + 3 * 0x26 + 0x24) != 0x7b) { printf("FAIL: 19731 char high\n"); fail = 1; }

        /* type-1/2/3 registration variants */
        if (FUNC_198FA(1, 2, 3, tmplseg, 0x77, 4, 5) != 4) { printf("FAIL: 198FA idx\n"); fail = 1; }
        if (mom_rd16(rb + 4 * 0x26 + 8) != 1 || mom_rd16(rb + 4 * 0x26 + 0x1a) != 0x77) {
            printf("FAIL: 198FA fields\n"); fail = 1;
        }
        if (FUNC_1994E(1, 2, 3, tmplseg, 0x88, 4, 5) != 5) { printf("FAIL: 1994E idx\n"); fail = 1; }
        if (mom_rd16(rb + 5 * 0x26 + 8) != 2 || mom_rd16(rb + 5 * 0x26 + 0x1a) != 0x88) {
            printf("FAIL: 1994E fields\n"); fail = 1;
        }
        if (FUNC_199A2(1, 2, 3, tmplseg, 0x99, 0xaa, 4, 5) != 6) { printf("FAIL: 199A2 idx\n"); fail = 1; }
        if (mom_rd16(rb + 6 * 0x26 + 8) != 3 || mom_rd16(rb + 6 * 0x26 + 0x1a) != 0x99 ||
            mom_rd16(rb + 6 * 0x26 + 0x18) != 0xaa) {
            printf("FAIL: 199A2 fields\n"); fail = 1;
        }
        NWR16(0xa898, 0);
        printf("panel records OK\n");
    }

    /* 0x622C / 0x1F395: EMS handle naming and INT 66h */
    {
        ems_handle_pages = 0x100;
        ems_named_handle = ems_named_name = 0;
        if (FUNC_0622C(0x40, 0xcd00) != 0x100 || ems_named_handle != 0x40 ||
            ems_named_name != 0xcd00) { printf("FAIL: 622C\n"); fail = 1; }
        ems_handle_pages = 0xffff;
        if (FUNC_0622C(0x40, 0xcd00) != 0) { printf("FAIL: 622C error\n"); fail = 1; }
        ems_handle_pages = 0x100;
        bios_int66_ax = bios_int66_bx = bios_int66_dx = 0;
        FUNC_1F395(0x1234, 0x5678);
        if (bios_int66_ax != 0x68e || bios_int66_bx != 0x1234 ||
            bios_int66_dx != 0x5678) { printf("FAIL: 1F395\n"); fail = 1; }
        printf("EMS/BIOS call helpers OK\n");
    }

    /* 0x7766: register resources by name */
    {
        extern char stub_fatal_message[160];
        NWR16(0x4102, 0);
        NWR16(0x4100, 0x100);
        ems_handle_pages = 0x100;
        ems_handle_pages_4c = 0x100;
        NWR8(0xce70, 'F'); NWR8(0xce71, 'O'); NWR8(0xce72, 'O'); NWR8(0xce73, 0);
        if (FUNC_07766(0x40, 0xce70, 0) != 0x100 || NRD16(0x4102) != 1 ||
            NRD16(0xa5fc) != 0x100 || NRD8(0xa5fb) != 0 || NRD8(0xa5f2) != 'F') {
            printf("FAIL: 7766 add\n"); fail = 1;
        }
        /* reserved pool goes negative */
        NWR16(0x4100, 1);
        NWR8(0xce70, 'B'); NWR8(0xce71, 'A'); NWR8(0xce72, 'R'); NWR8(0xce73, 0);
        stub_fatal_message[0] = 0;
        (void)FUNC_07766(0x10, 0xce70, 1);
        if (strcmp(stub_fatal_message, "EMM reserved exceeded by 15 blocks [BAR.LBX]") != 0) {
            printf("FAIL: 7766 reserve: %s\n", stub_fatal_message); fail = 1;
        }
        if (NRD8(0xa5fe) != 'B' || NRD8(0xa607) != 1) {
            printf("FAIL: 7766 reserved record\n"); fail = 1;
        }
        /* existing record whose handle is too small */
        ems_handle_pages_4c = 0x10;
        NWR8(0xce70, 'F'); NWR8(0xce71, 'O'); NWR8(0xce72, 'O'); NWR8(0xce73, 0);
        stub_fatal_message[0] = 0;
        (void)FUNC_07766(0x20, 0xce70, 0);
        if (strcmp(stub_fatal_message, "FOO reloaded into EMM, diff size =256  256  32") != 0) {
            printf("FAIL: 7766 reload: %s\n", stub_fatal_message); fail = 1;
        }
        /* existing record that is large enough */
        ems_handle_pages_4c = 0x100;
        if (FUNC_07766(0x20, 0xce70, 0) != 0x100) { printf("FAIL: 7766 ok\n"); fail = 1; }
        NWR16(0x4102, 0);
        NWR16(0x4100, 0);
        printf("resource registration OK\n");
    }

    /* 0xB20 / 0xB46: uppercase copy and current directory */
    {
        u16 i;
        const char *src = "aBc.d";
        for (i = 0; src[i]; ++i) NWR8((u16)(0xce90 + i), (u8)src[i]);
        NWR8((u16)(0xce90 + i), 0);
        if (FUNC_00B20(0xcea0, 0xce90) != 0xcea5) { printf("FAIL: B20 end\n"); fail = 1; }
        {
            const char *want = "ABC.D";
            for (i = 0; want[i]; ++i)
                if (NRD8((u16)(0xcea0 + i)) != (u8)want[i]) {
                    printf("FAIL: B20 copy\n"); fail = 1; break;
                }
        }
        dos_cwd_drive = 0; dos_cwd_buf = 0;
        if (FUNC_00B46(0xce80, 3) != 0 || dos_cwd_drive != 3 ||
            dos_cwd_buf != 0xce80 || NRD8(0xce80) != 'M' ||
            NRD8(0xce82) != 'M' || NRD8(0xce83) != 0) {
            printf("FAIL: B46 cwd\n"); fail = 1;
        }
        printf("path helpers OK\n");
    }

    /* 0x4E1 / 0xB5F: find-first with a temporary DTA and full path build */
    {
        u16 i;
        const char *want = "C:\\MOM\\GAME.LBX\\PAL";
        dos_find_result = 0;
        dos_set_dta_shim(0x21d1, 0xad00);
        if (FUNC_004E1(0xc700, 0x37, 0xce20) != 0 || dos_dta_off != 0xad00 ||
            dos_dta_seg != 0x21d1) { printf("FAIL: 4E1 ok\n"); fail = 1; }
        dos_find_result = 2;
        if (FUNC_004E1(0xc700, 0x37, 0xce20) != 2) { printf("FAIL: 4E1 err\n"); fail = 1; }
        dos_find_result = 0;

        NWR8(0xcd20, 'C'); NWR8(0xcd21, 0);
        NWR8(0xcd30, 'G'); NWR8(0xcd31, 'A'); NWR8(0xcd32, 'M'); NWR8(0xcd33, 'E');
        NWR8(0xcd34, '.'); NWR8(0xcd35, 'L'); NWR8(0xcd36, 'B'); NWR8(0xcd37, 'X');
        NWR8(0xcd38, 0);
        NWR8(0xcd40, 'P'); NWR8(0xcd41, 'A'); NWR8(0xcd42, 'L'); NWR8(0xcd43, 0);
        if (FUNC_00B5F(0, 0, 0xcd40, 0xcd30, 0xcd20, 0xcf00) != 0) {
            printf("FAIL: B5F ret\n"); fail = 1;
        }
        for (i = 0; want[i]; ++i)
            if (NRD8((u16)(0xcf00 + i)) != (u8)want[i]) {
                printf("FAIL: B5F path at %u: %c\n", i, NRD8((u16)(0xcf00 + i)));
                fail = 1; break;
            }
        printf("path build OK\n");
    }

    /* 0xC20/0xD7E/0xD92/0xDC5: program path resolution */
    {
        u16 i;
        u16 table = 0xb000, s1 = 0xb100, qoff = 0xb200;
        const char *env = "PATH=C:\\DOS";
        const char *name = "PROG";
        const char *want;
        dos_current_drive = 0;      /* A: so the built prefix is deterministic */
        for (i = 0; env[i]; ++i) NWR8((u16)(s1 + i), (u8)env[i]);
        NWR8((u16)(s1 + i), 0);
        NWR16(table + 0, s1);
        NWR16(table + 2, 0);
        NWR16(0x5288, table);
        for (i = 0; name[i]; ++i) NWR8((u16)(0xcf80 + i), (u8)name[i]);
        NWR8((u16)(0xcf80 + i), 0);
        NWR8(qoff, 'P'); NWR8((u16)(qoff + 1), 'A');
        NWR8((u16)(qoff + 2), 'T'); NWR8((u16)(qoff + 3), 'H');
        NWR8((u16)(qoff + 4), 0);

        /* success on the first build: current drive + cwd + name */
        dos_find_result = 0;
        if (FUNC_00DC5(0xcd20, 0xcf80, 0xcf00) != 0xcf00) {
            printf("FAIL: DC5 ret\n"); fail = 1;
        }
        if (NRD8(0xcf01) != ':' || NRD8(0xcf02) != '\\' || NRD8(0xcf03) != 'M' ||
            NRD8(0xcf05) != 'M' || NRD8(0xcf06) != '\\' || NRD8(0xcf07) != 'P' ||
            NRD8(0xcf0a) != 'G' || NRD8(0xcf0b) != 0) {
            printf("FAIL: DC5 path\n"); fail = 1;
        }

        /* failure everywhere: the prefix/environment entries are still
         * tried in order (flags 4 = no extension retries) */
        NWR8(0xcd20, 'C'); NWR8(0xcd21, ':'); NWR8(0xcd22, 0);
        dos_find_result = 2;
        NWR8(0xcf00, 'Z'); NWR8(0xcf01, 0);
        if (FUNC_00DC5(0xcd20, 0xcf80, 0xcf00) != 0 || NRD8(0xcf00) != 0) {
            printf("FAIL: DC5 miss\n"); fail = 1;
        }
        want = "C:\\PROG";
        for (i = 0; want[i]; ++i)
            if (NRD8((u16)(dos_find_pattern + i)) != (u8)want[i]) {
                printf("FAIL: DC5 pattern at %u: %c\n", i, NRD8((u16)(dos_find_pattern + i)));
                fail = 1; break;
            }

        if (FUNC_00D92(qoff, 0xcf80, 0xcf00) != 0) { printf("FAIL: D92 miss\n"); fail = 1; }
        want = "C:\\DOS\\PROG";
        for (i = 0; want[i]; ++i)
            if (NRD8((u16)(dos_find_pattern + i)) != (u8)want[i]) {
                printf("FAIL: D92 pattern at %u: %c\n", i, NRD8((u16)(dos_find_pattern + i)));
                fail = 1; break;
            }

        /* 0xD7E forwards to 0xC20 with the PATH name; flags 3 selects the
         * environment search and the .COM/.EXE retries */
        if (FUNC_00D7E(3, 0xcf80) != 0) { printf("FAIL: D7E miss\n"); fail = 1; }
        want = "C:\\DOS\\PROG.EXE";
        for (i = 0; want[i]; ++i)
            if (NRD8((u16)(dos_find_pattern + i)) != (u8)want[i]) {
                printf("FAIL: D7E pattern at %u: %c\n", i, NRD8((u16)(dos_find_pattern + i)));
                fail = 1; break;
            }
        dos_find_result = 0;
        printf("program path OK\n");
    }

    /* 0x4611 / 0x17CE / 0x47E5: small runtime helpers */
    {
        u16 i;
        u16 saved_3d54 = NRD16(0x3d54);
        const char *msg = "HI";
        for (i = 0; msg[i]; ++i) NWR8((u16)(0xcd80 + i), (u8)msg[i]);
        NWR8((u16)(0xcd80 + i), 0);
        for (i = 0; i < 8; ++i) NWR8((u16)(0xcd87 + i), 0x55);
        FUNC_04611(0xcd80);
        if (NRD8(0xcd80) != 'H' || NRD8(0xcd81) != 'I' || NRD8(0xcd82) != 0x0d ||
            NRD8(0xcd83) != 0x0a || NRD8(0xcd84) != 0x0d || NRD8(0xcd85) != 0x0a ||
            NRD8(0xcd86) != 0x24) {
            printf("FAIL: 4611 append\n"); fail = 1;
        }

        /* 0x17CE: out of the heap bounds -> 0xffff without allocating */
        NWR16(0x9e, 0x0000); NWR16(0xa0, 0x1000);
        NWR16(0xa6, 0x0000); NWR16(0xa8, 0x2000);
        if (FUNC_017CE(0x0000, 0x0fff) != 0xffff) { printf("FAIL: 17CE low\n"); fail = 1; }
        if (FUNC_017CE(0x0000, 0x2001) != 0xffff) { printf("FAIL: 17CE high\n"); fail = 1; }

        /* 0x47E5: viewport scratch reservation */
        NWR16(0x3d54, 0x1000);
        stub_4821_calls = 0;
        if (FUNC_047E5(0x50) != 0xa490 || NRD16(0x3d54) != 0x1050 || stub_4821_calls != 0) {
            printf("FAIL: 47E5 small\n"); fail = 1;
        }
        if (FUNC_047E5(0x200) != 0xa4e0 || NRD16(0x3d54) != 0x1250 ||
            stub_4821_calls != 1 || stub_4821_arg != 0x120) {
            printf("FAIL: 47E5 grow %u %u\n", stub_4821_arg, NRD16(0x3d54)); fail = 1;
        }
        NWR16(0x3d54, saved_3d54);
        printf("small runtime helpers OK\n");
    }

    /* 0x2D17 / 0x2D56: bounded copy and empty-name test */
    {
        u16 i;
        const char *src = "ABCDE";
        for (i = 0; src[i]; ++i) NWR8((u16)(0xcf20 + i), (u8)src[i]);
        NWR8((u16)(0xcf20 + i), 0);
        (void)FUNC_02D17(5, 0xcf20, 0xcf30);   /* strlen >= len: strncpy + NUL */
        if (NRD8(0xcf30) != 'A' || NRD8(0xcf34) != 'E' || NRD8(0xcf35) != 0) {
            printf("FAIL: 2D17 bounded\n"); fail = 1;
        }
        for (i = 0; i < 8; ++i) NWR8((u16)(0xcf40 + i), 0xaa);
        (void)FUNC_02D17(8, 0xcf20, 0xcf40);   /* strlen < len: strcpy */
        if (NRD8(0xcf40) != 'A' || NRD8(0xcf45) != 0) {
            printf("FAIL: 2D17 copy\n"); fail = 1;
        }

        NWR8(0xcf50, 'A'); NWR8(0xcf51, 'B'); NWR8(0xcf52, ':');
        if (FUNC_02D56(0xcf53) != 0) { printf("FAIL: 2D56 colon\n"); fail = 1; }
        NWR8(0xcf50, 0); NWR8(0xcf51, 'A'); NWR8(0xcf52, ':');
        if (FUNC_02D56(0xcf53) != 1) { printf("FAIL: 2D56 colon empty\n"); fail = 1; }
        NWR8(0xcf60, '\\');
        if (FUNC_02D56(0xcf61) != 1) { printf("FAIL: 2D56 slash\n"); fail = 1; }
        NWR8(0xcf70, 'X');
        if (FUNC_02D56(0xcf71) != 0) { printf("FAIL: 2D56 name\n"); fail = 1; }
        printf("name helpers OK\n");
    }

    /* 0x2DAD: split a path into drive/dir/name/ext */
    {
        const char *p = "C:\\MOM\\GAME.LBX";
        u16 i;
        for (i = 0; p[i]; ++i) NWR8((u16)(0xcf80 + i), (u8)p[i]);
        NWR8((u16)(0xcf80 + i), 0);
        if (FUNC_02DAD(0xcf80, 0xd000, 0xd020, 0xd080, 0xd090) != 0x1e) {
            printf("FAIL: 2DAD flags\n"); fail = 1;
        }
        if (NRD8(0xd000) != 'C' || NRD8(0xd001) != ':' || NRD8(0xd002) != 0) {
            printf("FAIL: 2DAD drive\n"); fail = 1;
        }
        if (NRD8(0xd020) != '\\' || NRD8(0xd021) != 'M' || NRD8(0xd023) != 'M' ||
            NRD8(0xd024) != '\\' || NRD8(0xd025) != 0) { printf("FAIL: 2DAD dir\n"); fail = 1; }
        if (NRD8(0xd080) != 'G' || NRD8(0xd083) != 'E' || NRD8(0xd084) != 0) {
            printf("FAIL: 2DAD name\n"); fail = 1;
        }
        if (NRD8(0xd090) != '.' || NRD8(0xd091) != 'L' || NRD8(0xd094) != 0) {
            printf("FAIL: 2DAD ext\n"); fail = 1;
        }
        printf("path split OK\n");
    }

    /* 0xDF5A / 0xDF83: BIOS font load and scanline read */
    {
        u16 i;
        unsigned j;
        int p;
        bios_font_args[0] = bios_font_args[1] = bios_font_args[2] = bios_font_args[3] = 0;
        FUNC_0DF5A(2, 0x1234);
        if (bios_font_args[0] != 0x1017 || bios_font_args[1] != 0x80 ||
            bios_font_args[2] != 0x40 || bios_font_args[3] != 0x1234) {
            printf("FAIL: DF5A args\n"); fail = 1;
        }
        NWR16(0x41c4, 0xA000);
        for (p = 0; p < 4; ++p) {
            vga_out(0x3c4, 2); vga_out(0x3c5, (u8)(1 << p));
            for (j = 0; j < 0x10000u; ++j) vga_wr8(0xA000, (u16)j, (u8)(0xA0 + p));
        }
        FUNC_0DF83(2, 0xd100);
        for (i = 0; i < 8; ++i)
            if (NRD8((u16)(0xd100 + i)) != (u8)(0xA0 + (i & 3))) {
                printf("FAIL: DF83 byte %u = %02x\n", i, NRD8((u16)(0xd100 + i)));
                fail = 1; break;
            }
        printf("video helpers OK\n");
    }

    /* 0x1E1FB: input/event mode setter */
    {
        NWR16(0x4d1c, 0); NWR16(0x4d2c, 0);
        FUNC_1E1FB(0x1234, 0x5678, 5);
        if (NRD16(0xa8a0) != 0x5678 || NRD16(0xa89e) != 0x1234 ||
            NRD16(0x4d1c) != 1 || NRD16(0x4d2c) != 5) {
            printf("FAIL: 1E1FB set\n"); fail = 1;
        }
        FUNC_1E1FB(0, 0, 0);
        if (NRD16(0x4d2c) != 2) { printf("FAIL: 1E1FB clamp low\n"); fail = 1; }
        FUNC_1E1FB(0, 0, 0xa);
        if (NRD16(0x4d2c) != 2) { printf("FAIL: 1E1FB clamp high\n"); fail = 1; }
        printf("input mode OK\n");
    }

    /* 0x1B97A: event-loop wait wrapper */
    {
        NWR16(0xa88e, 2);
        stub_event_main_calls = stub_event_alt_calls = 0;
        if (FUNC_1B97A() != 0 || NRD16(0xa88e) != 1) {
            printf("FAIL: 1B97A countdown\n"); fail = 1;
        }
        NWR16(0xa88e, 0);
        NWR16(0xa898, 1);
        if (FUNC_1B97A() != 0 || stub_event_main_calls || stub_event_alt_calls) {
            printf("FAIL: 1B97A short-circuit\n"); fail = 1;
        }
        NWR16(0xa898, 5);
        NWR16(0x4d20, 1);
        NWR16(0x41c6, 0);
        if (FUNC_1B97A() != 0x1111 || stub_event_main_calls != 1 ||
            NRD16(0x41c4) != 0xA400) {
            printf("FAIL: 1B97A main dispatch\n"); fail = 1;
        }
        NWR16(0x4d20, 0);
        if (FUNC_1B97A() != 0x2222 || stub_event_alt_calls != 1) {
            printf("FAIL: 1B97A alt dispatch\n"); fail = 1;
        }
        NWR16(0xa88e, 0xffff);
        NWR16(0xa898, 1);
        if (FUNC_1B97A() != 0 || NRD16(0xa88e) != 0) {
            printf("FAIL: 1B97A clamp\n"); fail = 1;
        }
        printf("event wait OK\n");
    }

    /* 0x208AE: input/mouse handler teardown */
    {
        stub_1ea6a_args[0] = stub_1ea6a_args[1] = 0;
        NWR16(0x4d7a, 1); NWR16(0x4d7c, 0); NWR16(0x4d7e, 1);
        NWR16(0x4d80, 0); NWR16(0x4d82, 0);
        FUNC_208AE();
        if (stub_1ea6a_args[0] != 0x4db2 ||
            stub_1ea6a_args[1] != (u16)(DS_BASE >> 4) ||
            NRD16(0x4d80) != 0xffff || NRD16(0x4d82) != 0xffff ||
            NRD16(0x4d7e) != 0) { printf("FAIL: 208AE active\n"); fail = 1; }
        stub_1ea6a_args[0] = 0xdead;
        NWR16(0x4d7a, 0); NWR16(0x4d7c, 0); NWR16(0x4d7e, 1);
        FUNC_208AE();
        if (stub_1ea6a_args[0] != 0xdead || NRD16(0x4d7e) != 0) {
            printf("FAIL: 208AE idle\n"); fail = 1;
        }
        printf("handler teardown OK\n");
    }

    /* 0xA5D5: argument-forwarding wrapper */
    {
        stub_a5f1_args[0] = stub_a5f1_args[1] = stub_a5f1_args[2] =
            stub_a5f1_args[3] = stub_a5f1_args[4] = 0xdead;
        FUNC_0A5D5(0x11, 0x22, 0x33, 0x44);
        if (stub_a5f1_args[0] != 0x11 || stub_a5f1_args[1] != 0x22 ||
            stub_a5f1_args[2] != 0x33 || stub_a5f1_args[3] != 0 ||
            stub_a5f1_args[4] != 0x44) { printf("FAIL: A5D5 forward\n"); fail = 1; }
        printf("draw wrapper OK\n");
    }

    /* 0x2D6: callback registration */
    {
        NWR16(0x4f7a, 0x1e);
        if (FUNC_002D6(0x1111, 0x2222) != 0 ||
            NRD16((u16)(0xa910 + 0x1e * 4)) != 0x1111 ||
            NRD16((u16)(0xa912 + 0x1e * 4)) != 0x2222 ||
            NRD16(0x4f7a) != 0x1f) { printf("FAIL: 2D6 store\n"); fail = 1; }
        if (FUNC_002D6(0, 0) != 0 || NRD16(0x4f7a) != 0x20) {
            printf("FAIL: 2D6 last\n"); fail = 1;
        }
        if (FUNC_002D6(0, 0) != 1) { printf("FAIL: 2D6 full\n"); fail = 1; }
        NWR16(0x4f7a, 0);
        printf("callback register OK\n");
    }

    /* 0x554: DOS select disk + 0xabb long multiply + 0x6df adapter */
    {
        dos_select_ax = 7;
        NWR16(0x800, 0xdead);
        FUNC_00554(3, 0x800);
        if (dos_select_drive != 2 || NRD16(0x800) != 7) {
            printf("FAIL: 554 select disk drive=%u ax=%u\n",
                   dos_select_drive, NRD16(0x800)); fail = 1;
        }
        printf("select disk OK\n");
    }
    {
        static const u32 pairs[][2] = {
            { 0x00000000u, 0x00000000u }, { 0x00010000u, 0x00020000u },
            { 0x9c733bd4u, 0x4b8e676cu }, { 0xffffffffu, 0xffffffffu },
            { 0x0000ffffu, 0x00010001u }, { 0x12345678u, 0x9abcdef0u },
        };
        unsigned k;
        for (k = 0; k < sizeof(pairs) / sizeof(pairs[0]); ++k) {
            u32 expect = (u32)((unsigned long long)pairs[k][0] * pairs[k][1]);
            u32 got = FUNC_00ABB(pairs[k][0], pairs[k][1]);
            if (got != expect) {
                printf("FAIL: ABB(%08x,%08x)=%08x want %08x\n",
                       pairs[k][0], pairs[k][1], got, expect); fail = 1;
            }
            if (FUNC_006DF(pairs[k][0], (u8)(k * 5)) !=
                FUNC_006E2(pairs[k][0], (u8)(k * 5))) {
                printf("FAIL: 6DF adapter k=%u\n", k); fail = 1;
            }
        }
        printf("long multiply (alt) OK\n");
    }

    /* 0x37EA / 0x3CBA: load-game menu */
    {
        const char *nm = "SAVE1.GAM";
        u16 i;
        for (i = 0; nm[i]; ++i) NWR8((u16)(0xad1e + i), (u8)nm[i]);
        NWR8((u16)(0xad1e + i), 0);

        /* cached result path */
        NWR16(0x52fc, 0x1234);
        if (FUNC_037EA() != 0x1234 || NRD16(0x52fc) != 0xffff) {
            printf("FAIL: 37EA cached\n"); fail = 1;
        }

        /* nine saves -> overflow panel; event picks the second panel */
        dos_find_result = 0;
        NWR16(0xa898, 5); NWR16(0xa88e, 0); NWR16(0x4d20, 1);
        NWR16(0x41c6, 0);
        NWR16(0xa868, 0xdead); NWR16(0x4d68, 0); NWR16(0xa86a, 0);
        stub_event_main_result = 0x301;      /* id of the overflow panel */
        stub_19a0b_calls = stub_19c99_calls = 0;
        if (FUNC_037EA() != 0) { printf("FAIL: 37EA select %u\n", NRD16(0x52c4)); fail = 1; }
        if (stub_19a0b_calls != 5 || stub_19c99_calls != 6) {
            printf("FAIL: 37EA panel count %u/%u\n", stub_19a0b_calls, stub_19c99_calls); fail = 1;
        }
        if (NRD16(0x52fe) != 8 || NRD16(0x52f2) != 1 || NRD16(0x52e4) != 1) {
            printf("FAIL: 37EA scan %u/%u/%u\n",
                   NRD16(0x52fe), NRD16(0x52f2), NRD16(0x52e4)); fail = 1;
        }
        if (NRD16(0x85b0) != 0x275 || NRD16(0x85b8) != 0xa2 ||
            NRD16(0x85ba) != 0x274 || NRD16(0x85e0) != 0xc7) {
            printf("FAIL: 37EA rect table\n"); fail = 1;
        }

        /* draw routine: the 0xfaeb width comes from emulated memory */
        NWR16(0xa8a4, 0x2000); NWR16(0xa8a2, 0); NWR16(0xa898, 1);
        for (i = 0; i < 0x26; ++i) mom_wr8(0x20000 + i, 0);
        NWR16(0x4398, 1); NWR16(0x43b0, 0x43b0); NWR16(0x43b2, 0);   /* hit test yields region 0 */
        NWR16(0x4394, 100); NWR16(0x4396, 100);
        NWR16(0x52e8, 0x1000);
        NWR16(0x52be, 0x1000);
        mom_wr16(0x10004, 3);
        stub_f655_calls = 0; stub_fa6e_calls = 0;
        NWR16(0x206c, 0);
        FUNC_03CBA();
        if (stub_f655_calls != 10 || stub_fa6e_calls != 6 ||
            mom_rd16(0x10004) != 3 || NRD16(0x206c) != 1) {
            printf("FAIL: 3CBA draw %u/%u tick=%u\n", stub_f655_calls,
                   stub_fa6e_calls, NRD16(0x206c)); fail = 1;
        }
        /* hovering the 4th panel highlights instead of dimming it:
         * panel 4 covers the mouse and DS:52BC holds that index */
        mom_wr16(0x20000 + 4 * 0x26 + 0, 90);
        mom_wr16(0x20000 + 4 * 0x26 + 2, 90);
        mom_wr16(0x20000 + 4 * 0x26 + 4, 110);
        mom_wr16(0x20000 + 4 * 0x26 + 6, 110);
        NWR16(0xa898, 6);
        NWR16(0x52bc, 4);
        stub_f655_calls = 0; stub_fa6e_calls = 0;
        FUNC_03CBA();
        if (stub_fa6e_calls != 5 || mom_rd16(0x10004) != 0 ||
            stub_f655_args[0] != 0x7b || stub_f655_args[1] != 0xbd) {
            printf("FAIL: 3CBA hover %u %04x\n", stub_fa6e_calls, mom_rd16(0x10004)); fail = 1;
        }
        printf("load menu OK\n");

        /* no saves: placeholder rows, event picks index 2 */
        dos_find_result = 0x12;
        NWR16(0x52fc, 0xffff);
        stub_event_main_result = 0x400;      /* first text region id */
        stub_19a0b_calls = stub_19c99_calls = 0;
        if (FUNC_037EA() != 2) { printf("FAIL: 37EA empty select %u\n", NRD16(0x52c4)); fail = 1; }
        if (stub_19a0b_calls != 3 || stub_19c99_calls != 4) {
            printf("FAIL: 37EA empty panels %u/%u\n", stub_19a0b_calls, stub_19c99_calls); fail = 1;
        }
        if (NRD16(0x52e4) != 0 || NRD16(0x52f2) != 0 || NRD16(0x52b6) != 0xfc18) {
            printf("FAIL: 37EA empty state\n"); fail = 1;
        }
        printf("load menu (empty) OK\n");
        dos_find_result = 0;
    }

    /* 0x7146: LBX entry lookup/registration from EMS */
    {
        const char *rn = "TEST.LBX";
        u16 i;
        u16 win = 0x2000;
        unsigned w = (unsigned)win << 4;
        NWR16(0x40e4, win);
        NWR16(0x4102, 1);
        for (i = 0; rn[i]; ++i) NWR8((u16)(0xa5f2 + i), (u8)rn[i]);
        NWR8((u16)(0xa5f2 + i), 0);
        NWR16(0xa5fc, 1);                /* handle field of the record */

        mom_wr16(w + 0, 2);               /* two directory entries */
        mom_wr16(w + 8, 0x200); mom_wr16(w + 10, 0);   /* entry 0: empty */
        mom_wr16(w + 12, 0x200); mom_wr16(w + 14, 0);  /* entry 1: 0x200..0x240 */
        mom_wr16(w + 0x10, 0x240); mom_wr16(w + 0x12, 0);
        mom_wr16(w + 0x200, 0x40);        /* entry length */
        mom_wr16(w + 0x202, 0x40);        /* stride (element size) */
        for (i = 0; i < 0x40; ++i) mom_wr8(w + 0x204 + i, (u8)(0xa0 + i));
        mom_wr16(0x28004, 0x12fa); mom_wr16(0x28006, 0x4ecf);
        mom_wr16(0x28008, 0x50);          /* block capacity */

        if (FUNC_07146(0xa5f2, 1, 0x2800, 1, 0, 0x10, 0x40) != 0x2801) {
            printf("FAIL: 7146 load\n"); fail = 1;
        }
        if (mom_rd16(0x2800a) != 0x42) {
            printf("FAIL: 7146 size field %u\n", mom_rd16(0x2800a)); fail = 1;
        }
        if (NRD8(0x2801) != 0xa0 || NRD8(0x2802) != 0xa1) {
            printf("FAIL: 7146 copy %02x\n", NRD8(0x2801)); fail = 1;
        }
        /* entry 0 has start == end -> rejected */
        if (FUNC_07146(0xa5f2, 0, 0x2800, 1, 0, 0x10, 0) != 0) {
            printf("FAIL: 7146 empty entry\n"); fail = 1;
        }
        /* entry index past the count */
        if (FUNC_07146(0xa5f2, 2, 0x2800, 1, 0, 0x10, 0) != 0) {
            printf("FAIL: 7146 bad entry\n"); fail = 1;
        }
        /* offset+length beyond the entry length */
        if (FUNC_07146(0xa5f2, 1, 0x2800, 1, 0x30, 0x11, 0x40) != 0) {
            printf("FAIL: 7146 range\n"); fail = 1;
        }
        /* stride mismatch with the expected element size */
        mom_wr16(w + 0x202, 5);
        if (FUNC_07146(0xa5f2, 1, 0x2800, 1, 0, 0x10, 3) != 0) {
            printf("FAIL: 7146 stride\n"); fail = 1;
        }
        mom_wr16(w + 0x202, 0x40);
        /* unknown resource name */
        NWR8(0xcd00, 'X'); NWR8(0xcd01, 0);
        if (FUNC_07146(0xcd00, 0, 0x2800, 1, 0, 0x10, 0) != 0) {
            printf("FAIL: 7146 missing\n"); fail = 1;
        }
        /* mode 2: destination follows the size field of the block */
        mom_wr16(0x28008, 0x50);
        mom_wr16(0x2800a, 6);
        {
            u16 r = FUNC_07146(0xa5f2, 1, 0x2800, 2, 0, 0x10, 0x40);
            if (r != 0x2806 || mom_rd16(0x2800a) != 0x47) {
                printf("FAIL: 7146 mode2 %04x/%u\n", r, mom_rd16(0x2800a)); fail = 1;
            }
        }
        printf("LBX entry load OK\n");
    }

    /* 0x5453: resource load from the file layer */
    {
        extern char stub_fatal_message[160];
        const u16 file = 0xe000;             /* host file content in the image */
        u16 i;
        for (i = 0; i < 0x240; ++i) mom_wr8(file + i, 0);
        mom_wr16(file + 0, 2);                 /* directory entries */
        mom_wr16(file + 2, 0xfead);            /* LBX signature */
        mom_wr16(file + 8, 0x200); mom_wr16(file + 10, 0);
        mom_wr16(file + 0xc, 0x200); mom_wr16(file + 0xe, 0);
        mom_wr16(file + 0x10, 0x240); mom_wr16(file + 0x12, 0);
        mom_wr16(file + 0x200, 0x40);          /* entry length */
        mom_wr16(file + 0x202, 0x40);          /* stride */
        for (i = 0; i < 0x3c; ++i) mom_wr8(file + 0x204 + i, (u8)(0x30 + i));

        dos_handle_set_buf(5, &mom_image[file], 0x240);
        NWR16(0x3e66, 1);                     /* header buffer already allocated */
        NWR16(0xa5ca, 0x2200);                 /* header segment */
        NWR16(0x3e68, 0xffff);                 /* no file open yet */
        NWR16(0x3e6c, 0);                      /* no path prefix */
        NWR8(0x3e9e, 0); NWR8(0x3e9f, 0);      /* empty extension */
        NWR8(0xba82, 'd'); NWR8(0xba83, 'a');  /* "data" -> uppercased */
        NWR8(0xba84, 't'); NWR8(0xba85, 'a'); NWR8(0xba86, 0);
        mom_wr16(0x28004, 0x12fa); mom_wr16(0x28006, 0x4ecf);
        mom_wr16(0x28008, 0x50);
        mom_wr16(0x2800a, 0);

        if (FUNC_05453(0xba82, 1, 0x2800, 1, 0, 0x10, 0x40) != 0x2801) {
            printf("FAIL: 5453 load\n"); fail = 1;
        }
        if (mom_rd16(0x2800a) != 0x42 || mom_rd8(0x28010) != 0x30 ||
            mom_rd8(0x28011) != 0x31) {
            printf("FAIL: 5453 state %x %02x\n", mom_rd16(0x2800a),
                   mom_rd8(0x28010)); fail = 1;
        }
        if (NRD8(0xba82) != 'D' || NRD16(0x3e68) != 5) {
            printf("FAIL: 5453 name/handle\n"); fail = 1;
        }

        /* the output wrappers forward to the real loader:
         * 0x4f9e injects mode 1, 0x4fc1 mode 2 */
        mom_wr16(0x2800a, 0);
        if (FUNC_04F9E(0xba82, 1, 0x2800, 0, 0x10, 0x40) != 0x2801 ||
            mom_rd16(0x2800a) != 0x42) {
            printf("FAIL: 4F9E %04x\n", mom_rd16(0x2800a)); fail = 1;
        }
        mom_wr16(0x2800a, 6);
        if (FUNC_04FC1(0xba82, 1, 0x2800, 0, 0x10, 0x40) != 0x2806 ||
            mom_rd16(0x2800a) != 0x47) {
            printf("FAIL: 4FC1 %04x\n", mom_rd16(0x2800a)); fail = 1;
        }
        /* 0x4f7c is mode 0: it allocates from the EMS heap */
        ems_heap_base = 0; ems_heap_cur = 0; ems_heap_head = 0;
        (void)FUNC_014A0(0x800);
        if (FUNC_04F7C(0xba82, 1, 0, 0x10, 0x40) == 0) {
            printf("FAIL: 4F7C\n"); fail = 1;
        }

        /* 0x6CA7: the EMS-resident lookup core */
        NWR8(0xa5f2, 'D'); NWR8(0xa5f3, 'A'); NWR8(0xa5f4, 'T');
        NWR8(0xa5f5, 'A'); NWR8(0xa5f6, 0);   /* record matches the name */
        NWR8(0xa5fb, 0);                     /* type 0 (not the special 1) */
        NWR16(0xa5fc, 1);
        mom_wr16(0x2800a, 0);
        if (FUNC_06CA7(0xba82, 1, 0x2800, 1, 0) != 0x2801 ||
            mom_rd16(0x2800a) != 6 || NRD8(0x2801) != 0x40) {
            printf("FAIL: 6CA7 load %04x\n", mom_rd16(0x2800a)); fail = 1;
        }
        if (FUNC_06CA7(0xba82, 0, 0x2800, 1, 0) != 0) {
            printf("FAIL: 6CA7 empty\n"); fail = 1;
        }

        /* 0x503D-forwarding wrappers; entry 0 has an empty delta so the
         * 0x6CA7 lookup fails and the file path runs (pages = 0/0x10+1) */
        NWR16(0x3e6a, 2);
        mom_wr16(0x2800a, 0);
        if (FUNC_04F42(0xba82, 0, 0x2800) != 0x2801 ||
            mom_rd16(0x2800a) != 2) {
            printf("FAIL: 4F42 load %04x\n", mom_rd16(0x2800a)); fail = 1;
        }
        if (FUNC_04F5F(0xba82, 0, 0x2800) != 0x2802 ||
            mom_rd16(0x2800a) != 3) {
            printf("FAIL: 4F5F load %04x\n", mom_rd16(0x2800a)); fail = 1;
        }
        if (FUNC_04FE4(0xba82, 0) == 0) {
            printf("FAIL: 4FE4 mode0\n"); fail = 1;
        }
        mom_wr16(0x2800a, 0);
        if (FUNC_05001(0xba82, 0, 0x2800) != 0x2801 ||
            mom_rd16(0x2800a) != 2) {
            printf("FAIL: 5001 load %04x\n", mom_rd16(0x2800a)); fail = 1;
        }
        if (FUNC_0501F(0xba82, 0, 0x2800) != 0x2802 ||
            mom_rd16(0x2800a) != 3) {
            printf("FAIL: 501F load %04x\n", mom_rd16(0x2800a)); fail = 1;
        }

        /* 0x591B: entry 1 is served from EMS by the real 0x7408 */
        if (FUNC_0591B(0xba82, 1, 0xc000, 0, 0x10, 0x40) != 0xffff ||
            NRD8(0xc000) != 0xa0 || NRD8(0xc001) != 0xa1) {
            printf("FAIL: 591B ems %02x\n", NRD8(0xc000)); fail = 1;
        }
        /* entry 0 is empty, so 0x7408 fails and 0x591B reads the file */
        if (FUNC_0591B(0xba82, 0, 0xc000, 0, 0x10, 0x40) != 0 ||
            NRD8(0xc000) != 0x30 || NRD8(0xc001) != 0x31) {
            printf("FAIL: 591B file %02x\n", NRD8(0xc000)); fail = 1;
        }

        /* 0x5C4A: open the resource and hand back an entry's start/delta */
        {
            u16 h = FUNC_05C4A(0xba82, 1, 0x2600, 0x2610, 0);
            if (h != 5 || mom_rd16(0x26000) != 0x200 || mom_rd16(0x26002) != 0 ||
                mom_rd16(0x26100) != 0x40 || mom_rd16(0x26102) != 0) {
                printf("FAIL: 5C4A h=%u start=%04x delta=%04x\n",
                       h, mom_rd16(0x26000), mom_rd16(0x26100)); fail = 1;
            }
        }

        /* a negative entry index reports through the LBX error path; the
         * host error stub keeps running, so the last message is the
         * corrupted-entry report for entry -1 */
        stub_fatal_message[0] = 0;
        (void)FUNC_05453(0xba82, 0xffff, 0x2800, 1, 0, 0x10, 0x40);
        if (strstr(stub_fatal_message, "[entry -1]") == 0) {
            printf("FAIL: 5453 entry error: %s\n", stub_fatal_message); fail = 1;
        }

        /* type-1 resource: 0x6CA7 hands off to 0x6F45, which copies a
         * descriptor and stores {handle, page, offset} at +0xa/+0xb/+0xc */
        NWR8(0xa5fb, 1);                     /* record type 1 */
        mom_wr16(0x20000, 0);                 /* empty directory */
        mom_wr16(0x2800a, 0);
        if (FUNC_06CA7(0xba82, 1, 0x2800, 1, 0) != 0x2801 ||
            mom_rd8(0x2801a) != 1 || mom_rd8(0x2801b) != 0 ||
            mom_rd16(0x2801c) != 0x200) {
            printf("FAIL: 6F45 descriptor %02x/%02x/%04x\n", mom_rd8(0x2801a),
                   mom_rd8(0x2801b), mom_rd16(0x2801c)); fail = 1;
        }
        printf("resource load OK\n");
    }

    /* 0x1495B / 0x149EF: VRAM command-list restore */
    {
        u16 i;
        NWR16(0x41c6, 0);                  /* visible page 0 -> target 0xA400 */
        NWR16(0x438c, 1);
        NWR16(0x43b2, 0x0010);             /* column offset */
        NWR16(0x43b4, 0x0001);             /* groups */
        NWR16(0x43b6, 0x0002);             /* rows */
        for (i = 0; i < 8; ++i)
            NWR16((u16)(0x43b8 + i * 2), (u16)(0x1111 * (i + 1)));
        vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
        FUNC_1495B();
        for (i = 0; i < 4; ++i) {
            vga_out(0x3ce, 4); vga_out(0x3cf, (u8)i);
            if (vga_rd16(0xA400, 0x10) != (u16)(0x1111 * (2 * i + 1)) ||
                vga_rd16(0xA400, 0x5e) != (u16)(0x1111 * (2 * i + 2))) {
                printf("FAIL: 1495B plane %u %04x %04x\n", i,
                       vga_rd16(0xA400, 0x10), vga_rd16(0xA400, 0x5e)); fail = 1;
            }
        }
        vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
        FUNC_149EF();
        vga_out(0x3ce, 4); vga_out(0x3cf, 0);
        if (vga_rd16(0xA800, 0x10) != 0x1111 ||
            vga_rd16(0xA800, 0x5e) != 0x2222) {
            printf("FAIL: 149EF\n"); fail = 1;
        }
        NWR16(0x438c, 0);                  /* disabled: no writes */
        vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
        vga_wr16(0xA400, 0x10, 0xdead);
        FUNC_1495B();
        vga_out(0x3ce, 4); vga_out(0x3cf, 0);
        if (vga_rd16(0xA400, 0x10) != 0xdead) { printf("FAIL: 1495B off\n"); fail = 1; }
        printf("VRAM list restore OK\n");
    }

    /* 0xE547: copy the visible page and refresh the cursor */
    {
        u16 i;
        NWR16(0x438c, 0);                  /* no cursor-queue restore */
        NWR16(0x41c6, 1);                  /* page 1: 0xA400 -> 0xA000 */
        NWR16(0x4394, 5); NWR16(0x4396, 6);
        vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
        for (i = 0; i < 0x400; ++i) vga_wr16(0xA400, (u16)(i * 2), (u16)(0x1000 + i));
        vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
        for (i = 0; i < 0x400; ++i) vga_wr16(0xA000, (u16)(i * 2), 0);
        FUNC_0E547();
        vga_out(0x3ce, 4); vga_out(0x3cf, 0);
        for (i = 0; i < 0x400; ++i) {
            if (vga_rd16(0xA000, (u16)(i * 2)) != (u16)(0x1000 + i)) {
                printf("FAIL: E547 copy %u = %04x\n", i, vga_rd16(0xA000, (u16)(i * 2)));
                fail = 1; break;
            }
        }
        printf("page copy OK\n");
    }

    /* 0x1669B: key press -> panel index */
    {
        u16 i;
        /* the out slot is DS:0xcb00 */
        NWR16(0xa8a4, 0x2000);            /* panel record segment */
        NWR16(0xa8a2, 0);
        NWR16(0xa898, 0x45);              /* panel count */
        NWR16(0x4d1e, 0);
        NWR16(0x4d6c, 0);
        for (i = 0; i < (u16)(0x45 * 0x26); ++i) mom_wr8(0x20000 + i, 0);
        mom_wr8(0x20000 + 0x26 + 0x24, 'A');   /* panel 1 titled 'A' */

        bios_set_test_key(0x41);          /* 'A' */
        if (FUNC_1669B(0xcb00) != 0x41 || NRD16(0xcb00) != 1 ||
            NRD16(0x4d1e) != 1) {
            printf("FAIL: 1669B match ret=%02x panel=%u\n",
                   FUNC_1669B(0xcb00), NRD16(0xcb00)); fail = 1;
        }
        /* a key that matches no panel title goes through the hotkey table:
         * table slot 3 maps to literal 0x44, which is written to the output
         * and then rejected (panel 0x44 has no title), restoring the key */
        mom_wr16(0x1da7 + 3 * 2, 0x51);   /* 'Q' */
        NWR16(0xcb00, 0xffff);
        bios_set_test_key(0x51);
        if (FUNC_1669B(0xcb00) != 0x51 || NRD16(0xcb00) != 0x44) {
            printf("FAIL: 1669B hotkey ret=%02x out=%u\n",
                   FUNC_1669B(0xcb00), NRD16(0xcb00)); fail = 1;
        }
        mom_wr16(0x1da7 + 3 * 2, 0x0000);
        printf("panel key mapping OK\n");

        /* 0x17913: move the cursor to the panel center */
        NWR16(0x4d20, 0);
        mom_wr16(0x20000 + 0x26 + 0, 10);   /* panel 1: 10,20 - 30,40 */
        mom_wr16(0x20000 + 0x26 + 2, 20);
        mom_wr16(0x20000 + 0x26 + 4, 30);
        mom_wr16(0x20000 + 0x26 + 6, 40);
        NWR16(0xa890, 0xdead); NWR16(0xa892, 0xdead);
        FUNC_17913(1);
        if ((u16)(NRD16(0xa892) + NRD16(0xa894)) != 20 ||
            (u16)(NRD16(0xa890) + NRD16(0xa894)) != 30 ||
            NRD16(0x4394) != NRD16(0xa892) ||
            NRD16(0x4396) != NRD16(0xa890)) {
            printf("FAIL: 17913 center %u,%u\n", NRD16(0xa892), NRD16(0xa890));
            fail = 1;
        }
        NWR16(0xa890, 0xdead);
        NWR16(0x4d20, 1);                  /* dispatcher busy: no-op */
        FUNC_17913(1);
        if (NRD16(0xa890) != 0xdead) { printf("FAIL: 17913 gate\n"); fail = 1; }
        NWR16(0x4d20, 0);
        mom_wr16(0x20000 + 0x26 + 4, 0x300);  /* center off-screen */
        NWR16(0xa890, 0xdead);
        FUNC_17913(1);
        if (NRD16(0xa890) != 0xdead) { printf("FAIL: 17913 bounds\n"); fail = 1; }
        mom_wr16(0x20000 + 0x26 + 4, 30);
        printf("panel center OK\n");
    }

    /* 0x1E70C/0x1E744 far-pointer dispatch table + fixed-key thunks */
    {
        u16 seg = 0x2e00, off = 0x20;
        unsigned p = ((unsigned)seg << 4) + off;   /* 0x2e020 - image scratch */
        memset(dispatch_cs, 0, sizeof(dispatch_cs));
        /* table entry 3 -> far pointer seg:off; entry 4 left null */
        dispatch_cs[0x126 / 2 + 3 * 2]     = off;
        dispatch_cs[0x126 / 2 + 3 * 2 + 1] = seg;
        /* sub-table: {key, offset} pairs, 0xffff terminates */
        mom_wr16(p + 0,  0x0065); mom_wr16(p + 2,  0xabcd);
        mom_wr16(p + 4,  0x007b); mom_wr16(p + 6,  0xbeef);
        mom_wr16(p + 8,  0x0085); mom_wr16(p + 10, 0xcafe);
        mom_wr16(p + 12, 0xffff); mom_wr16(p + 14, 0x0000);
        if (FUNC_1E70C(3, 0x65) != 0x2e00abcdUL ||
            FUNC_1E70C(3, 0x7b) != 0x2e00beefUL ||
            FUNC_1E744(3, 0x85) != 0x2e00cafeUL) {
            printf("FAIL: 1E70C/1E744 hits\n"); fail = 1;
        }
        if (FUNC_1E70C(3, 0x66) != 0 ||   /* key not in list */
            FUNC_1E70C(4, 0x65) != 0 ||   /* null table entry */
            FUNC_1E70C(16, 0x65) != 0) {  /* index out of range */
            printf("FAIL: 1E70C misses\n"); fail = 1;
        }
        if (FUNC_1EEC3(3) != 0x2e00abcdUL ||  /* key 0x65 */
            FUNC_1EFC6(3) != 0x2e00beefUL ||  /* key 0x7b */
            FUNC_1EFCC(3) != 0x2e00cafeUL) {  /* key 0x85 */
            printf("FAIL: dispatch thunks\n"); fail = 1;
        }
        printf("dispatch table OK\n");
    }

    /* 0x1E82D-0x1EBE3 timer/vector registration state machine */
    {
#define TCSW(off) dispatch_cs[(off) / 2]
        u16 old_off = 0x1234, old_seg = 0x0000;
        memset(dispatch_cs, 0, sizeof(dispatch_cs));
        dispatch_ivt8_off = old_off; dispatch_ivt8_seg = old_seg;
        dispatch_timer_control = 0; dispatch_timer_reload = 0;

        FUNC_1E82D();
        if (TCSW(0x116) != 0xffff || TCSW(0x118) != 0xffff ||
            TCSW(0x6c) != 0 || TCSW(0x8e) != 0 || TCSW(0xd2) != 0) {
            printf("FAIL: 1E82D init\n"); fail = 1;
        }
        FUNC_1E870();
        if (TCSW(0x11a) != old_off || TCSW(0x11c) != old_seg ||
            dispatch_ivt8_off != 0x40c || TCSW(0x46) != 0x519) {
            printf("FAIL: 1E870 install\n"); fail = 1;
        }
        FUNC_1E915(1000);                       /* 1000*10000/0x20bc = 1193 */
        if (TCSW(0x124) != 1193 || dispatch_timer_reload != 1193 ||
            dispatch_timer_control != 0x36) {
            printf("FAIL: 1E915 reload=%u\n", TCSW(0x124)); fail = 1;
        }
        FUNC_1E915(0xd68d);                     /* clamped to 0 */
        if (TCSW(0x124) != 0) { printf("FAIL: 1E915 clamp\n"); fail = 1; }

        /* two live slots; releasing the first is not the last one */
        TCSW(0x6c + 0) = 1; TCSW(0x6c + 2) = 1; TCSW(0x2) = 2;
        TCSW(0x124) = 0x777;
        FUNC_1EB9A(0);
        if (TCSW(0x6c + 0) != 0 || TCSW(0x2) != 1 ||
            dispatch_ivt8_off != 0x40c) {
            printf("FAIL: 1EB9A first release\n"); fail = 1;
        }
        FUNC_1EC01(1);                          /* 1 -> 2 */
        if (TCSW(0x6c + 2) != 2) { printf("FAIL: 1EC01\n"); fail = 1; }
        FUNC_1EB9A(1);                          /* last: timer + vector restored */
        if (TCSW(0x6c + 2) != 0 || TCSW(0x2) != 0 ||
            dispatch_ivt8_off != old_off || TCSW(0x11e) != 0xffff ||
            dispatch_timer_reload != 0x777) {
            printf("FAIL: 1EB9A last release\n"); fail = 1;
        }
        /* 1EBE3 walks every slot */
        TCSW(0x6c + 0) = TCSW(0x6c + 2) = TCSW(0x6c + 4) = 1;
        TCSW(0x2) = 3;
        FUNC_1EBE3();
        if (TCSW(0x2) != 0 || TCSW(0x6c) || TCSW(0x6c + 2) || TCSW(0x6c + 4)) {
            printf("FAIL: 1EBE3 release all\n"); fail = 1;
        }
        /* 1E93F: fast path and restoring-division path */
        if (FUNC_1E93F(1000, 0, 10, 0) != 100 || FUNC_1E93F(0, 1, 0, 1) != 1) {
            printf("FAIL: 1E93F divide\n"); fail = 1;
        }

        /* 1EC47: active (2) -> pending (1), others untouched */
        TCSW(0x6c + 4) = 2; TCSW(0x6c + 6) = 1;
        FUNC_1EC47(2);
        FUNC_1EC47(3);
        if (TCSW(0x6c + 4) != 1 || TCSW(0x6c + 6) != 1) {
            printf("FAIL: 1EC47\n"); fail = 1;
        }

        /* 1EC8D: reload record stored, rescan runs, old state restored */
        FUNC_1E82D();
        TCSW(0x6c + 2 * 5) = 7;
        FUNC_1EC8D(5, 0x1234, 0x5678);
        if (TCSW(0x6c + 2 * 5) != 7 ||
            TCSW(0xd2 + 4 * 5) != 0x1234 || TCSW(0xd4 + 4 * 5) != 0x5678 ||
            TCSW(0x8e + 4 * 5) != 0 || TCSW(0x90 + 4 * 5) != 0 ||
            TCSW(0x120) != 0x1234 || TCSW(0x122) != 0x5678 ||
            TCSW(0x116) != 0x1234 || TCSW(0x118) != 0x5678) {
            printf("FAIL: 1EC8D register\n"); fail = 1;
        }

        /* 1ED23: zero delay -> 0xd68d sentinel, else 10000*delay/0x2e9c */
        FUNC_1ED23(6, 0);
        if (TCSW(0xd2 + 4 * 6) != 0xd68d || TCSW(0xd4 + 4 * 6) != 0) {
            printf("FAIL: 1ED23 zero\n"); fail = 1;
        }
        FUNC_1ED23(6, 0x2e9c);
        if (TCSW(0xd2 + 4 * 6) != 10000 || TCSW(0xd4 + 4 * 6) != 0) {
            printf("FAIL: 1ED23 convert\n"); fail = 1;
        }

        /* 1EE56: clear the dispatch far pointer; tracked slot clears 0xe22 */
        TCSW(0x126 + 4 * 2) = 0x1111; TCSW(0x128 + 4 * 2) = 0x2222;
        TCSW(0xe20) = 2; TCSW(0xe22) = 1;
        FUNC_1EE56(2);
        if (TCSW(0x126 + 4 * 2) || TCSW(0x128 + 4 * 2) || TCSW(0xe22)) {
            printf("FAIL: 1EE56 tracked\n"); fail = 1;
        }
        TCSW(0x126 + 4 * 2) = 0x3333; TCSW(0xe20) = 1; TCSW(0xe22) = 1;
        FUNC_1EE56(2);
        if (TCSW(0x126 + 4 * 2) != 0 || TCSW(0xe22) != 1) {
            printf("FAIL: 1EE56 untracked\n"); fail = 1;
        }

        /* 1EA1F: full dispatch-table reset */
        TCSW(2) = 3; TCSW(4) = 4; TCSW(0xe22) = 1;
        TCSW(0x126) = 0x5555; TCSW(0x166) = 0x1234; TCSW(0x186) = 1;
        FUNC_1EA1F();
        if (TCSW(2) || TCSW(4) || TCSW(0xe22) || TCSW(0x126) ||
            TCSW(0x166) != 0xffff || TCSW(0x186)) {
            printf("FAIL: 1EA1F reset\n"); fail = 1;
        }

        /* 1EF7B: clear flag, release recorded slot, tail-dispatch key 0x68 */
        TCSW(0x126 + 4 * 7) = 0x40; TCSW(0x128 + 4 * 7) = 0x2e00;
        mom_wr16(0x2e040 + 0, 0x0068); mom_wr16(0x2e040 + 2, 0xbeef);
        mom_wr16(0x2e040 + 4, 0xffff); mom_wr16(0x2e040 + 6, 0);
        TCSW(0x186 + 2 * 7) = 1;
        TCSW(0x166 + 2 * 7) = 4;
        TCSW(0x6c + 2 * 4) = 1; TCSW(0x2) = 1;
        if (FUNC_1EF7B(7) != 0x2e00beefUL || TCSW(0x186 + 2 * 7) != 0 ||
            TCSW(0x6c + 2 * 4) != 0 || TCSW(0x2) != 0) {
            printf("FAIL: 1EF7B\n"); fail = 1;
        }
        if (FUNC_1EF7B(7) != 0) {          /* flag already clear: no-op */
            printf("FAIL: 1EF7B no-op\n"); fail = 1;
        }
#undef TCSW
        printf("timer/vector registration OK\n");
    }

    /* 0x1309C-0x13160 bitmap helpers */
    {
        u16 bs = 0x2d00, os = 0x2e00;
        unsigned b = (unsigned)bs << 4;      /* 0x2d000 */
        unsigned o = (unsigned)os << 4;      /* 0x2e000 */
        static const u8 pix[8] = { 1, 2, 3, 4, 2, 3, 4, 5 };
        static const u8 mirrored[8] = { 4, 5, 2, 3, 3, 4, 1, 2 };
        unsigned i;

        for (i = 0; i < 8; ++i) mom_wr8(0x2d020 + i, 0xaa);
        FUNC_13221(0x20, bs, 8);
        for (i = 0; i < 8; ++i) if (mom_rd8(0x2d020 + i)) break;
        if (i != 8) { printf("FAIL: 13221 zero\n"); fail = 1; }

        mom_wr16(b + 0, 4); mom_wr16(b + 2, 2);      /* 4x2 bitmap */
        for (i = 0; i < 8; ++i) mom_wr8(b + 0x10 + i, pix[i]);
        FUNC_13129(bs, 2, 0xaa);                     /* replace value 2 */
        if (mom_rd8(b + 0x11) != 0xaa || mom_rd8(b + 0x14) != 0xaa ||
            mom_rd8(b + 0x12) != 3) {
            printf("FAIL: 13129 replace\n"); fail = 1;
        }
        for (i = 0; i < 8; ++i) mom_wr8(b + 0x10 + i, pix[i]);

        FUNC_130E7(bs);                              /* horizontal mirror */
        for (i = 0; i < 8; ++i)
            if (mom_rd8(b + 0x10 + i) != mirrored[i]) break;
        if (i != 8) { printf("FAIL: 130E7 mirror\n"); fail = 1; }

        /* row-copy pair: source {0,'A','B',0} */
        mom_wr8(0x2d020 + 0, 0); mom_wr8(0x2d020 + 1, 'A');
        mom_wr8(0x2d020 + 2, 'B'); mom_wr8(0x2d020 + 3, 0);
        for (i = 0; i < 4; ++i) mom_wr8(o + i, 0x11);
        FUNC_1309C(0, os, 0x20, bs, 4, 4, 1, 4);     /* skip NULs */
        if (mom_rd8(o) != 0x11 || mom_rd8(o + 1) != 'A' ||
            mom_rd8(o + 2) != 'B' || mom_rd8(o + 3) != 0x11) {
            printf("FAIL: 1309C row copy\n"); fail = 1;
        }
        for (i = 0; i < 4; ++i) mom_wr8(o + i, 0xcc);
        FUNC_131D6(0, os, 0x20, bs, 4, 4, 1, 4);     /* only NULs */
        if (mom_rd8(o) != 0 || mom_rd8(o + 1) != 0xcc ||
            mom_rd8(o + 2) != 0xcc || mom_rd8(o + 3) != 0) {
            printf("FAIL: 131D6 row copy\n"); fail = 1;
        }

        /* 13160: build an intensity palette for used colours {1,2,3} */
        mom_wr16(b + 0, 2); mom_wr16(b + 2, 2);      /* 2x2 bitmap */
        mom_wr8(b + 0x10 + 0, 1); mom_wr8(b + 0x10 + 1, 2);
        mom_wr8(b + 0x10 + 2, 3); mom_wr8(b + 0x10 + 3, 0);
        mom_wr16(NEAR_ADDR(0xa7de), 0x2d80);         /* RGB table segment */
        mom_wr8(0x2d800 + 3 + 0, 10); mom_wr8(0x2d800 + 3 + 1, 20);
        mom_wr8(0x2d800 + 3 + 2, 30);                /* slot 1 -> 45 */
        mom_wr8(0x2d800 + 6 + 0, 100); mom_wr8(0x2d800 + 6 + 1, 1);
        mom_wr8(0x2d800 + 6 + 2, 1);                 /* slot 2 -> 101 */
        mom_wr8(0x2d800 + 9 + 0, 0); mom_wr8(0x2d800 + 9 + 1, 0);
        mom_wr8(0x2d800 + 9 + 2, 0);                 /* slot 3 -> 0 */
        FUNC_13160(bs, 0, os);
        if (mom_rd8(o + 0) != 0xff || mom_rd8(o + 1) != 45 ||
            mom_rd8(o + 2) != 101 || mom_rd8(o + 3) != 0 ||
            mom_rd8(o + 4) != 0xff) {
            printf("FAIL: 13160 palette %u,%u,%u,%u\n",
                   mom_rd8(o + 1), mom_rd8(o + 2), mom_rd8(o + 3), mom_rd8(o + 4));
            fail = 1;
        }
        printf("bitmap helpers OK\n");
    }

    /* 0x13937-0x13ACB angle helpers - synthetic CS threshold tables */
    {
        unsigned i;
        /* verify the recovered CS base (0x13740) against two anchors used by
         * the code itself: 0x67 in the byte table, 0x25b in the word table */
        trig_cs_load();
        if (trig_cs[0x1e] != 0x67 ||
            (trig_cs[0x115] | ((unsigned)trig_cs[0x116] << 8)) != 0x25b) {
            printf("FAIL: trig CS table anchors\n"); fail = 1;
        }
        for (i = 0; i < sizeof(trig_cs); ++i) trig_cs[i] = 0;
        for (i = 0; i < 0x16; ++i) trig_cs[0x08 + i] = (u8)(10 * (i + 1));
        trig_cs[0x1e] = 0x67; trig_cs[0x1f] = 0x70;
        trig_cs[0x20] = 0x80; trig_cs[0x21] = 0x90;
        trig_cs[0xe9] = 0x00; trig_cs[0xea] = 0x01;   /* 0x100 */
        trig_cs[0xeb] = 0x80; trig_cs[0xec] = 0x01;   /* 0x180 */
        trig_cs[0xed] = 0x00; trig_cs[0xee] = 0x02;   /* 0x200 */
        trig_cs[0xef] = 0x80; trig_cs[0xf0] = 0x02;   /* 0x280 */
        trig_cs[0x115] = 0x5b; trig_cs[0x116] = 0x02; /* 0x25b */
        trig_cs[0x117] = 0x00; trig_cs[0x118] = 0x03; /* 0x300 */
        trig_cs[0x119] = 0x00; trig_cs[0x11a] = 0x04; /* 0x400 */
        trig_cs[0x143] = 0x00; trig_cs[0x144] = 0x40; /* 0x4000 */
        trig_cs[0x35] = 0;     trig_cs[0x36] = 0;     /* 0 */
        trig_cs[0x37] = 0x00;  trig_cs[0x38] = 0x40;  /* 0x4000 */

        if (FUNC_13990(1, 0) != 0x5a || FUNC_13990(1, 2) != 24 ||
            FUNC_13990(1, 4) != 5 || FUNC_13990(2, 1) != 0x2f ||
            FUNC_13990(3, 1) != 0x44) {
            printf("FAIL: 13990 index %u,%u,%u,%u\n", FUNC_13990(1, 2),
                   FUNC_13990(1, 4), FUNC_13990(2, 1), FUNC_13990(3, 1));
            fail = 1;
        }
        if (FUNC_13937(4, 1) != 5 || FUNC_13937(4, -1) != 0x163 ||
            FUNC_13937(-4, 1) != 0xaf || FUNC_13937(-4, -1) != 0xb9) {
            printf("FAIL: 13937 quadrants\n"); fail = 1;
        }
        if (FUNC_13A3D(0, 1000) != 1000 || FUNC_13A3D(1, 1000) != 250 ||
            FUNC_13A3D(0xb4, 1000) != -1000 || FUNC_13A3D(0xb5, 1000) != -250 ||
            FUNC_13ACB(0, 1000) != 0 || FUNC_13ACB(1, 1000) != 250 ||
            FUNC_13ACB(0x5a, 1000) != 1000 || FUNC_13ACB(0xb5, 1000) != -250) {
            printf("FAIL: 13A3D/13ACB components\n"); fail = 1;
        }
        printf("angle helpers OK\n");
    }

    /* 0x13243 / 0x132ED in-place bitmap scalers */
    {
        u16 bs = 0x2d00;
        unsigned b = (unsigned)bs << 4;
        static const u8 src8[8] = { 1, 2, 3, 4, 5, 6, 7, 8 };
        static const u8 up2x[16] = { 1, 1, 2, 2, 1, 1, 2, 2,
                                    3, 3, 4, 4, 3, 3, 4, 4 };
        unsigned i;

        /* 100% is the identity for both directions */
        mom_wr16(b + 0, 4); mom_wr16(b + 2, 2);
        for (i = 0; i < 8; ++i) mom_wr8(b + 0x10 + i, src8[i]);
        FUNC_13243(bs, 100, 100);
        if (mom_rd16(b) != 4 || mom_rd16(b + 2) != 2) {
            printf("FAIL: 13243 identity header\n"); fail = 1;
        }
        for (i = 0; i < 8; ++i) if (mom_rd8(b + 0x10 + i) != src8[i]) break;
        if (i != 8) { printf("FAIL: 13243 identity\n"); fail = 1; }

        mom_wr16(b + 0, 4); mom_wr16(b + 2, 2);
        for (i = 0; i < 8; ++i) mom_wr8(b + 0x10 + i, src8[i]);
        FUNC_132ED(bs, 100, 100);
        for (i = 0; i < 8; ++i) if (mom_rd8(b + 0x10 + i) != src8[i]) break;
        if (i != 8) { printf("FAIL: 132ED identity\n"); fail = 1; }

        /* 50% forward: 4x2 -> 2x1.  step = 0x6400/50 = 0x200, so each row
         * samples two pixels apart: 0x10 -> 1 and 0x14 -> 5. */
        mom_wr16(b + 0, 4); mom_wr16(b + 2, 2);
        for (i = 0; i < 8; ++i) mom_wr8(b + 0x10 + i, src8[i]);
        FUNC_13243(bs, 50, 50);
        if (mom_rd16(b) != 2 || mom_rd16(b + 2) != 1 ||
            mom_rd8(b + 0x10) != 1 || mom_rd8(b + 0x11) != 5) {
            printf("FAIL: 13243 downscale %u,%u %u,%u\n", mom_rd16(b),
                   mom_rd16(b + 2), mom_rd8(b + 0x10), mom_rd8(b + 0x11));
            fail = 1;
        }

        /* 200% backwards: 2x2 -> 4x4 nearest-neighbour */
        mom_wr16(b + 0, 2); mom_wr16(b + 2, 2);
        mom_wr8(b + 0x10, 1); mom_wr8(b + 0x11, 2);
        mom_wr8(b + 0x12, 3); mom_wr8(b + 0x13, 4);
        FUNC_132ED(bs, 200, 200);
        if (mom_rd16(b) != 4 || mom_rd16(b + 2) != 4) {
            printf("FAIL: 132ED upscale header\n"); fail = 1;
        }
        for (i = 0; i < 16; ++i)
            if (mom_rd8(b + 0x10 + i) != up2x[i]) break;
        if (i != 16) { printf("FAIL: 132ED upscale\n"); fail = 1; }
        printf("bitmap scalers OK\n");
    }

    /* 0x136B9 LFSR PRNG - compare with a naive op-by-op transcription */
    {
        u16 seeds[3][2] = { { 0x1234, 0x5678 }, { 0, 0 }, { 1, 0 } };
        u16 maxes[3] = { 1000, 1, 0x400 };
        int s, m, k;
        for (s = 0; s < 3; ++s) {
            for (m = 0; m < 3; ++m) {
                u16 lo, hi, out, nlo, nhi, nout;
                lo = nlo = seeds[s][0];
                hi = nhi = seeds[s][1];
                for (k = 0; k < 50; ++k) {
                    u16 got_lo, got_hi;
                    dispatch_cs[0x9e5 / 2] = lo;
                    dispatch_cs[0x9e7 / 2] = hi;
                    out = FUNC_136B9(maxes[m]);
                    got_lo = dispatch_cs[0x9e5 / 2];
                    got_hi = dispatch_cs[0x9e7 / 2];
                    naive_lfsr(&nlo, &nhi, maxes[m], &nout);
                    if (out != nout || got_lo != nlo || got_hi != nhi) {
                        printf("FAIL: 136B9 seed %d max %u step %d: %u/%04x:%04x vs %u/%04x:%04x\n",
                               s, maxes[m], k, out, got_hi, got_lo, nout, nhi, nlo);
                        fail = 1; break;
                    }
                    lo = got_lo; hi = got_hi;
                }
            }
        }
        /* range and all-zero handling */
        dispatch_cs[0x9e5 / 2] = 0; dispatch_cs[0x9e7 / 2] = 0;
        if (FUNC_136B9(1) != 0) { printf("FAIL: 136B9 lockup\n"); fail = 1; }
        printf("LFSR random OK\n");
    }

    /* 0x134B7 threshold dither (uses the validated PRNG + prng_step) */
    {
        u16 bs = 0x2d00;
        unsigned b = (unsigned)bs << 4;
        u16 seed, s0, s1, k;
        unsigned i;

        dispatch_cs[0x9e5 / 2] = 0x1234;    /* fixed LFSR state */
        dispatch_cs[0x9e7 / 2] = 0x5678;
        seed = FUNC_136B9(0x3e8);           /* expected initial seed */
        dispatch_cs[0x9e5 / 2] = 0x1234;    /* reset so the dither sees it too */
        dispatch_cs[0x9e7 / 2] = 0x5678;

        for (i = 0; i < 0x100; ++i) cs_wr8((u16)(0x6e7 + i), (u8)i);

        mom_wr16(b + 0, 2); mom_wr16(b + 2, 3);   /* 2x3 bitmap */
        for (i = 0; i < 6; ++i) mom_wr8(b + 0x10 + i, 0xff);
        mom_wr8(b + 0x16, 0xee);                  /* guard pixel */

        FUNC_134B7(bs, 100);

        s0 = prng_step(seed);
        s1 = prng_step(s0);
        for (k = 0; k < 3; ++k) {
            u8 v0 = (u8)((s0 >> 8) + k);
            u8 v1 = (u8)((s1 >> 8) + k);
            u8 e0 = v0 > 100 ? 0 : 0xff;
            u8 e1 = v1 > 100 ? 0 : 0xff;
            if (mom_rd8(b + 0x10 + k) != e0 || mom_rd8(b + 0x13 + k) != e1) {
                printf("FAIL: 134B7 pixel %u: %02x/%02x vs %02x/%02x\n", k,
                       mom_rd8(b + 0x10 + k), mom_rd8(b + 0x13 + k), e0, e1);
                fail = 1;
            }
        }
        if (mom_rd8(b + 0x16) != 0xee) { printf("FAIL: 134B7 guard\n"); fail = 1; }

        /* threshold 0xff clears nothing (table values are bytes) */
        for (i = 0; i < 6; ++i) mom_wr8(b + 0x10 + i, 0xff);
        FUNC_134B7(bs, 0xff);
        for (i = 0; i < 6; ++i) if (mom_rd8(b + 0x10 + i) != 0xff) break;
        if (i != 6) { printf("FAIL: 134B7 threshold ff\n"); fail = 1; }
        printf("dither OK\n");
    }

    /* 0x13B75 planar VGA column blitter */
    {
        BlitParams p;
        unsigned src_seg = 0x2d00;
        unsigned i;

        NWR16(0x41c4, 0xa000);                       /* VGA segment */
        /* CS:0x4386 plane-mask table: one-hot mask per x&3 (Mode X order) */
        for (i = 0; i < 4; ++i) cs_wr8((u16)(0x4386 + i), (u8)(1u << i));
        mom_wr8((src_seg << 4) + 0, 0x11); mom_wr8((src_seg << 4) + 1, 0x00);
        mom_wr8((src_seg << 4) + 2, 0x22); mom_wr8((src_seg << 4) + 3, 0x33);
        /* zero the planes at the offsets we check */
        vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
        for (i = 0; i < 0x200; ++i) vga_wr8(0xa000, (u16)i, 0);

        memset(&p, 0, sizeof(p));
        p.x = 3; p.y = 2;            /* di = 0xa0, plane mask table[3] = 8 */
        p.rows = 1; p.count = 4; p.si_step = 1;
        p.src_seg = (u16)src_seg;
        p.clip_rows = -1; p.clip_min = 0; p.clip_max = 0xffff;
        FUNC_13B75(&p);
        if (mom_vram_plane(3)[0xa0] != 0x11 || mom_vram_plane(3)[0xf0] != 0 ||
            mom_vram_plane(3)[0x140] != 0x22 || mom_vram_plane(3)[0x190] != 0x33) {
            printf("FAIL: 13B75 blit %02x %02x %02x %02x\n",
                   mom_vram_plane(3)[0xa0], mom_vram_plane(3)[0xf0],
                   mom_vram_plane(3)[0x140], mom_vram_plane(3)[0x190]);
            fail = 1;
        }

        /* clipping: only 0x140 is inside [0x100, 0x180) */
        for (i = 0; i < 0x200; ++i) vga_wr8(0xa000, (u16)i, 0);
        p.clip_min = 0x100; p.clip_max = 0x180;
        FUNC_13B75(&p);
        if (mom_vram_plane(3)[0xa0] != 0 || mom_vram_plane(3)[0xf0] != 0 ||
            mom_vram_plane(3)[0x140] != 0x22 || mom_vram_plane(3)[0x190] != 0) {
            printf("FAIL: 13B75 clip\n"); fail = 1;
        }

        /* two columns: the plane mask rotates 8 -> 1 and di advances a byte */
        for (i = 0; i < 0x200; ++i) vga_wr8(0xa000, (u16)i, 0);
        mom_wr8((src_seg << 4) + 1, 0x22);           /* second row's source */
        memset(&p, 0, sizeof(p));
        p.x = 3; p.y = 2;
        p.rows = 2; p.count = 1; p.si_step = 1; p.src_step = 1;
        p.src_seg = (u16)src_seg;
        p.clip_rows = -2; p.clip_min = 0; p.clip_max = 0xffff;
        FUNC_13B75(&p);
        if (mom_vram_plane(3)[0xa0] != 0x11 || mom_vram_plane(0)[0xa1] != 0x22) {
            printf("FAIL: 13B75 rotate %02x %02x\n",
                   mom_vram_plane(3)[0xa0], mom_vram_plane(0)[0xa1]);
            fail = 1;
        }
        /* 0x13CF1: same geometry, plane index in the high nibble */
        for (i = 0; i < 0x200; ++i) vga_wr8(0xa000, (u16)i, 0);
        mom_wr8((src_seg << 4) + 0, 0x11);
        memset(&p, 0, sizeof(p));
        p.x = 3; p.y = 2; p.rows = 1; p.count = 1; p.si_step = 1;
        p.src_seg = (u16)src_seg;
        p.clip_rows = -1; p.clip_min = 0; p.clip_max = 0xffff;
        FUNC_13CF1(&p);
        if (mom_vram_plane(3)[0xa0] != 0x11) {
            printf("FAIL: 13CF1 blit %02x\n", mom_vram_plane(3)[0xa0]); fail = 1;
        }

        /* 0x13CF1 remap path: source 0xE9, current pixel 0x05 -> table[0x2e015] */
        vga_out(0x3c4, 2); vga_out(0x3c5, 0x08);
        vga_wr8(0xa000, 0xa0, 0x05);                /* current pixel in plane 3 */
        mom_wr8((src_seg << 4) + 0, 0xe9);
        NWR16(0xa7da, 0x2e00);                      /* remap table segment */
        mom_wr8(0x2e015, 0x77);                     /* [segment+1 : 0x05] */
        FUNC_13CF1(&p);
        if (mom_vram_plane(3)[0xa0] != 0x77) {
            printf("FAIL: 13CF1 remap %02x\n", mom_vram_plane(3)[0xa0]); fail = 1;
        }
        printf("VGA blitter OK\n");
    }

    /* 0x1ED5F / 0x1E98A timer reload getter and slot minimum scan */
    {
#define TCSW(off) dispatch_cs[(off) / 2]
        unsigned i;
        memset(dispatch_cs, 0, sizeof(dispatch_cs));
        TCSW(0x124) = 0x1234;
        if (FUNC_1ED5F() != 0x1234) { printf("FAIL: 1ED5F\n"); fail = 1; }

        TCSW(0x6c + 2 * 1) = 1; TCSW(0xd2 + 4 * 1) = 0x10; TCSW(0xd4 + 4 * 1) = 0x500;
        TCSW(0x6c + 2 * 2) = 1; TCSW(0xd2 + 4 * 2) = 0x20; TCSW(0xd4 + 4 * 2) = 0x400;
        for (i = 0; i < 0x22; ++i) TCSW(0x8e + 2 * i) = 0xaaaa;
        FUNC_1E98A();
        if (TCSW(0x116) != 0x20 || TCSW(0x118) != 0x400 || TCSW(0x11e) != 0xffff ||
            TCSW(0x8e) != 0 || TCSW(0x124) != (u16)((0x20u * 10000u) / 0x20bcu)) {
            printf("FAIL: 1E98A scan %04x %04x\n", TCSW(0x116), TCSW(0x118)); fail = 1;
        }
        /* unchanged minimum: nothing is touched */
        TCSW(0x11e) = 0x1234; TCSW(0x8e) = 0x5678; TCSW(0x124) = 0x999;
        FUNC_1E98A();
        if (TCSW(0x11e) != 0x1234 || TCSW(0x8e) != 0x5678 || TCSW(0x124) != 0x999) {
            printf("FAIL: 1E98A stable\n"); fail = 1;
        }
#undef TCSW
        printf("timer reload + slot scan OK\n");
    }

    /* 0x21313 / 0x2131F arena size helpers */
    {
        u16 seg = 0x2c00;
        unsigned base = (unsigned)seg << 4;
        /* 0x212f7: current block has room -> difference, carry clear */
        NWR16(0xbc, 0x2c00); NWR16(0xb0, 0x100); NWR16(0xb6, 0x900);
        mom_wr16(base + 0x10, 0x180);
        if (FUNC_212F7() != 0x80 || cpu_carry) {
            printf("FAIL: 212F7 arena %u cf=%u\n", FUNC_212F7(), cpu_carry); fail = 1;
        }
        /* too small -> fallback difference, carry set */
        mom_wr16(base + 0x10, 0x50);
        if (FUNC_212F7() != 0x800 || !cpu_carry) {
            printf("FAIL: 212F7 fallback\n"); fail = 1;
        }
        /* no current block -> fallback directly */
        NWR16(0xbc, 0);
        if (FUNC_212F7() != 0x800 || !cpu_carry) {
            printf("FAIL: 212F7 no block\n"); fail = 1;
        }
        mom_wr16(base + 8, 0x2f);           /* (0x2f+0x11)>>4 = 4 */
        mom_wr16(base + 0xa, 0x21);         /* (0x21+0xf)>>4 = 3 */
        if (FUNC_21313(seg) != 4) {
            printf("FAIL: 21313 %u\n", FUNC_21313(seg)); fail = 1;
        }
        if (FUNC_2131F(seg) != 0x00070004UL) {
            printf("FAIL: 2131F %08x\n", FUNC_2131F(seg)); fail = 1;
        }
        printf("arena size helpers OK\n");
    }

    /* 0x1F281/0x1F290/0x1F7AA/0x1F9D5/0x1FC47 driver-interface accessors */
    {
        u16 seg = 0x2e00, off = 0x80;
        unsigned p = ((unsigned)seg << 4) + off;   /* 0x2e080 */
        memset(dispatch_cs, 0, sizeof(dispatch_cs));
        cs_wr16(0xe62, off); cs_wr16(0xe64, seg);
        mom_wr8(p, 4); mom_wr16(p + 4, 0x1234);
        if (FUNC_1F281() != 4 || FUNC_1F290() != 0x1234) {
            printf("FAIL: 1F281/1F290 type 4\n"); fail = 1;
        }
        mom_wr8(p, 7);
        if (FUNC_1F281() != 7 || FUNC_1F290() != 0xffff) {
            printf("FAIL: 1F281/1F290 type 7\n"); fail = 1;
        }
        if (FUNC_1F7AA() != 1) { printf("FAIL: 1F7AA\n"); fail = 1; }
        cs_wr16(0xe58 + 2 * 2, 0xabcd);
        if (FUNC_1F9D5(2) != 0xabcd) { printf("FAIL: 1F9D5\n"); fail = 1; }
        cs_wr16(0xe5e, 0x55aa);
        if (FUNC_1FC47() != 0x55aa) { printf("FAIL: 1FC47\n"); fail = 1; }
        printf("driver accessors OK\n");
    }

    /* 0x1A738: clamp a parameter into DS:4D40 */
    {
        NWR16(0x4d40, 0xdead);
        FUNC_1A738(5);
        if (NRD16(0x4d40) != 5) { printf("FAIL: 1A738 store\n"); fail = 1; }
        FUNC_1A738(0xf);
        if (NRD16(0x4d40) != 0) { printf("FAIL: 1A738 high\n"); fail = 1; }
        FUNC_1A738(0);
        if (NRD16(0x4d40) != 0) { printf("FAIL: 1A738 zero\n"); fail = 1; }
        NWR16(0x4d40, 0xbeef);
        FUNC_1A738(0xffff);
        if (NRD16(0x4d40) != 0) { printf("FAIL: 1A738 negative\n"); fail = 1; }
        printf("1A738 clamp OK\n");
    }

    /* 0x1AEE: carve the high end off a free heap block */
    {
        u16 b = 0x100;
        NWR16(b, 0x20);
        if (FUNC_01AEE(b, 0x10) != 0x114 ||
            NRD16(b) != 0x10 || NRD16(b + 0x10) != 0x11 ||
            NRD16(b + 0x12) != b || NRD16(b + 0x22) != (u16)(b + 0x10)) {
            printf("FAIL: 1AEE split\n"); fail = 1;
        } else printf("1AEE split OK\n");
    }

    /* 0x4C1F / 0x11D16 / 0xA542 / 0xA525 / 0x1E2F1 small helpers */
    {
        if (FUNC_04C1F(0x1234, 0x5678) != 0x12345678UL) {
            printf("FAIL: 4C1F pack\n"); fail = 1;
        }
        mom_wr8(0x2e000 + 8, 0);
        FUNC_11D16(0x2e00);
        if (mom_rd8(0x2e008) != 1) { printf("FAIL: 11D16\n"); fail = 1; }
        NWR16(0xa816, 0x2e00);
        mom_wr8(0x2e000 + 0x44, 0x30);
        mom_wr16(0x2e000 + 0x10, 0x20);
        if (FUNC_0A542() != 0x10) {
            printf("FAIL: A542 %u\n", FUNC_0A542()); fail = 1;
        }
        mom_wr8(0x2d000, 'H'); mom_wr8(0x2d001, 'i'); mom_wr8(0x2d002, 0);
        FUNC_0A525(0x20, 0x0000, 0x2d00);      /* dst DS:0x94B0 */
        if (NRD8(0x94b0) != 'H' || NRD8(0x94b1) != 'i' || NRD8(0x94b2) != 0) {
            printf("FAIL: A525 copy\n"); fail = 1;
        }
        NWR16(0x43a4, 0x77);
        if (FUNC_1E2F1() != 0x77 || NRD16(0xa88e) != 1 ||
            NRD16(0xa898) != 1 || NRD16(0x43a4) != 0) {
            printf("FAIL: 1E2F1\n"); fail = 1;
        }
        printf("small helper batch OK\n");
    }

    /* 0x1F203: install the resident timer only when needed */
    {
        memset(dispatch_cs, 0, sizeof(dispatch_cs));
        dispatch_ivt8_off = 0; dispatch_ivt8_seg = 0;
        FUNC_1F203();                          /* driver flag clear: no-op */
        if (cs_rd16(0xe7a) != 0) { printf("FAIL: 1F203 flag\n"); fail = 1; }
        cs_wr16(0xe2a, 8);
        FUNC_1F203();                          /* no active slot: no-op */
        if (cs_rd16(0xe7a) != 0) { printf("FAIL: 1F203 slots\n"); fail = 1; }
        cs_wr16(2, 1);
        cs_wr16(0x124, 0x456);
        dispatch_timer_reload = 0;
        FUNC_1F203();
        if (cs_rd16(0xe7a) != 1 || dispatch_timer_reload != 0x456 ||
            dispatch_ivt8_off != 0x40c) {
            printf("FAIL: 1F203 install\n"); fail = 1;
        }
        dispatch_timer_reload = 0;
        FUNC_1F203();                          /* already installed: no-op */
        if (dispatch_timer_reload != 0) { printf("FAIL: 1F203 twice\n"); fail = 1; }
        printf("1F203 timer install OK\n");
    }

    /* 0x212A7: account the block and append it to the 0x2156 list */
    {
        u16 es = 0x2e00, es2 = 0x2e10;
        NWR16(0xb0, 0x100);
        mom_wr16(((unsigned)es << 4) + 8, 0x2f);    /* (0x2f+0x11)>>4 = 4 */
        mom_wr16(0x21560 + 0x1c, 0);                /* head: empty */
        FUNC_212A7(es);
        if (NRD16(0xb0) != 0x104 ||
            mom_rd16(0x21560 + 0x1c) != es ||
            mom_rd16(((unsigned)es << 4) + 0x1c) != 0) {
            printf("FAIL: 212A7 first\n"); fail = 1;
        }
        mom_wr16(((unsigned)es2 << 4) + 8, 0x1f);   /* (0x1f+0x11)>>4 = 3 */
        FUNC_212A7(es2);
        if (NRD16(0xb0) != 0x107 ||
            mom_rd16(((unsigned)es << 4) + 0x1c) != es2 ||
            mom_rd16(((unsigned)es2 << 4) + 0x1c) != 0) {
            printf("FAIL: 212A7 append\n"); fail = 1;
        }
        printf("212A7 arena list OK\n");
    }

    /* 0x264/0x163: 6-byte record table handler walk */
    {
        u16 es = 0x2e00;
        unsigned base = (unsigned)es << 4;
        mom_wr16(0x2c4, es);
        mom_wr8(base + 0x100, 0); mom_wr8(base + 0x101, 5);
        mom_wr16(base + 0x102, 0x1111); mom_wr16(base + 0x104, 0x2222);
        mom_wr8(base + 0x106, 1); mom_wr8(base + 0x107, 5);
        mom_wr16(base + 0x108, 0x3333); mom_wr16(base + 0x10a, 0x4444);
        mom_wr8(base + 0x10c, 0xff); mom_wr8(base + 0x10d, 9);   /* dead */
        mom_wr16(base + 0x10e, 0x5555); mom_wr16(base + 0x110, 0x6666);
        table_call_count = 0;
        FUNC_00264(es, 0x100, 0x112);
        if (table_call_count != 2 ||
            table_call_log[0][0] != es || table_call_log[0][1] != 0x3333 ||
            table_call_log[0][2] != 0 ||
            table_call_log[1][0] != es || table_call_log[1][1] != 0x1111 ||
            table_call_log[1][2] != 1 ||
            mom_rd8(base + 0x100) != 0xff || mom_rd8(base + 0x106) != 0xff) {
            printf("FAIL: 264 walk (%u calls)\n", table_call_count); fail = 1;
        }
        /* 0x163 uses the table at DS:0x52AC in the segment CS:0x2C4 */
        mom_wr16(0x2c4, 0x21d1);
        mom_wr8(0x21d10 + 0x52ac, 0); mom_wr8(0x21d10 + 0x52ad, 3);
        mom_wr16(0x21d10 + 0x52ae, 0x7777); mom_wr16(0x21d10 + 0x52b0, 0x8888);
        table_call_count = 0;
        FUNC_00163();
        if (table_call_count != 1 || table_call_log[0][0] != 0x21d1 ||
            table_call_log[0][1] != 0x7777 || table_call_log[0][2] != 1) {
            printf("FAIL: 163 table\n"); fail = 1;
        }
        printf("264 handler table OK\n");
    }

    /* 0x1FC03/0x1F976/0x1F402/0x1F9EA driver descriptor functions */
    {
        u16 seg = 0x2e00;
        unsigned base = (unsigned)seg << 4;

        /* 0x1FC03: INT 66h AX=0x68f, table words set, timer installed */
        cs_wr16(0xe2a, 8); cs_wr16(2, 1); cs_wr16(0xe7a, 0);
        cs_wr16(0x124, 0x99);
        dispatch_timer_reload = 0;
        FUNC_1FC03();
        if (bios_int66_ax != 0x68f || cs_rd16(0xe58) != 3 ||
            cs_rd16(0xe5a) != 3 || cs_rd16(0xe7a) != 1 ||
            dispatch_timer_reload != 0x99) {
            printf("FAIL: 1FC03 reset\n"); fail = 1;
        }

        /* 0x1F976: record fill at index 1, driver initialized once */
        cs_wr16(0xe5c, 0);
        mom_wr16(base + 0x40 + 2, 0x0101);
        mom_wr16(base + 0x40 + 4, 0x0202);
        mom_wr16(base + 0x40 + 6, 0x0303);
        mom_wr16(base + 0x40 + 8, 0x0404);
        mom_wr16(base + 0x40 + 0xa, 0x0505);
        FUNC_1F976(1, 0x40, seg);
        if (cs_rd16(0xe5c) != 1 ||
            cs_rd16(0xe56) != 0x0101 || cs_rd16(0xe46) != 0x0202 ||
            cs_rd16(0xe4a) != 0x0303 || cs_rd16(0xe4e) != 0x0404 ||
            cs_rd16(0xe52) != 0x0505 || cs_rd16(0xe5a) != 0) {
            printf("FAIL: 1F976 fill\n"); fail = 1;
        }

        /* 0x1F402: advance by 4 + length */
        cs_wr16(0xe62, 0x200); cs_wr16(0xe64, seg);
        mom_wr8(base + 0x200, 4);
        mom_wr16(base + 0x201, 0x10);
        mom_wr8(base + 0x203, 0);
        FUNC_1F402();
        if (cs_rd16(0xe62) != 4 || cs_rd16(0xe64) != 0x2e21) {
            printf("FAIL: 1F402 advance %04x:%04x\n",
                   cs_rd16(0xe64), cs_rd16(0xe62)); fail = 1;
        }

        /* 0x1F9EA: descriptor base + [base+0x14], walk to the target */
        mom_wr16(base + 0x300 + 0x14, 0x20);
        mom_wr8(base + 0x320, 4);  mom_wr16(base + 0x321, 0x10);
        mom_wr8(base + 0x323, 0);  mom_wr16(base + 0x324, 0x1234);
        mom_wr8(base + 0x334, 4);  mom_wr16(base + 0x335, 0x10);
        mom_wr8(base + 0x337, 0);  mom_wr16(base + 0x338, 0x5678);
        FUNC_1F9EA(0x300, seg, 0x5678);
        if (cs_rd16(0xe5e) != 0 || cs_rd16(0xe62) != 8 ||
            cs_rd16(0xe64) != 0x2e34) {
            printf("FAIL: 1F9EA walk %04x:%04x\n",
                   cs_rd16(0xe64), cs_rd16(0xe62)); fail = 1;
        }
        /* type 0 stops the walk and leaves 0xe5e = 3 */
        mom_wr16(base + 0x300 + 0x14, 0x20);
        mom_wr8(base + 0x320, 0);
        FUNC_1F9EA(0x300, seg, 0x5678);
        if (cs_rd16(0xe5e) != 3) { printf("FAIL: 1F9EA type0\n"); fail = 1; }
        printf("driver descriptor batch OK\n");
    }

    /* 0x1F1CC/0x1F2A7/0x1F457/0x1F628/0x1F653/0x1F47E driver + EMS functions */
    {
        u16 seg = 0x2e00;
        unsigned base = (unsigned)seg << 4;

        /* 1F457: table state machine */
        cs_wr16(0xe58, 0); cs_wr16(0xe5a, 5);
        if (FUNC_1F457() != 0) { printf("FAIL: 1F457 first\n"); fail = 1; }
        cs_wr16(0xe58, 5); cs_wr16(0xe5a, 0);
        if (FUNC_1F457() != 1) { printf("FAIL: 1F457 second\n"); fail = 1; }
        cs_wr16(0xe5a, 5); cs_wr16(0xe5e, 0);
        if (FUNC_1F457() != 0xffff || cs_rd16(0xe5e) != 3) {
            printf("FAIL: 1F457 both\n"); fail = 1;
        }

        /* 1F2A7: 1000000/(256-low(x)) */
        if (FUNC_1F2A7(0x00) != 1000000 / 256 ||
            FUNC_1F2A7(0x100) != 1000000 / 256 ||
            FUNC_1F2A7(0x56) != 1000000 / 0xaa) {
            printf("FAIL: 1F2A7\n"); fail = 1;
        }

        /* 1F1CC: uninstall the resident timer */
        cs_wr16(0xe2a, 8); cs_wr16(2, 1); cs_wr16(0xe7a, 1);
        dispatch_ivt8_off = 0x40c;
        cs_wr16(0x11a, 0x1234); cs_wr16(0x11c, 0x5678);
        FUNC_1F1CC();
        if (cs_rd16(0xe7a) != 0 || dispatch_ivt8_off != 0x1234 ||
            dispatch_ivt8_seg != 0x5678) {
            printf("FAIL: 1F1CC\n"); fail = 1;
        }

        /* 1F653: flush 0x40 bytes from an unaligned far pointer */
        cs_wr16(0xe6c, 0x123); cs_wr16(0xe6e, seg);
        cs_wr16(0xe70, 0x40); cs_wr16(0xe72, 0);
        cs_wr16(0xe2a, 0); cs_wr16(0xe7a, 0);
        FUNC_1F653();
        if (cs_rd16(0xe2c) != 3 || cs_rd16(0xe2e) != 0x2e12 ||
            cs_rd16(0xe6c) != 3 || cs_rd16(0xe6e) != 0x2e16 ||
            cs_rd16(0xe70) != 0 || cs_rd16(0xe72) != 0 ||
            cs_rd16(0xe30) != 0x40 || bios_int66_ax != 0x688 ||
            bios_int66_si != 0xe2c) {
            printf("FAIL: 1F653 flush %04x:%04x\n",
                   cs_rd16(0xe6e), cs_rd16(0xe6c)); fail = 1;
        }
        /* clamp to 0x8000 and the 0x68b window request */
        cs_wr16(0xe6c, 0); cs_wr16(0xe6e, seg);
        cs_wr16(0xe70, 0xffff); cs_wr16(0xe72, 0);
        cs_wr16(0xe2a, 2);
        FUNC_1F653();
        if (cs_rd16(0xe30) != 0x8000 || bios_int66_ax != 0x68b ||
            cs_rd16(0xe70) != 0x7fff) {
            printf("FAIL: 1F653 clamp\n"); fail = 1;
        }

        /* 1F628: descriptor stored and handed to the flush */
        cs_wr16(0xe2a, 0);
        FUNC_1F628(0x20, seg, 0x10, 0);
        if (cs_rd16(0xe6c) != 0 || cs_rd16(0xe6e) != 0x2e03 ||
            cs_rd16(0xe70) != 0 || cs_rd16(0xe72) != 0 ||
            bios_int66_ax != 0x688) {
            printf("FAIL: 1F628\n"); fail = 1;
        }

        /* 1F47E: record interpreter */
        cs_wr16(0xe2a, 0); cs_wr16(0xe5e, 0);
        cs_wr16(0xe62, 0x300); cs_wr16(0xe64, seg);
        mom_wr8(base + 0x300, 4);              /* type 4: arm and stop */
        FUNC_1F47E();
        if (cs_rd16(0xe5e) != 3) { printf("FAIL: 1F47E type4\n"); fail = 1; }

        cs_wr16(0xe62, 0x300); cs_wr16(0xe64, seg);
        mom_wr8(base + 0x300, 2);              /* type 2: flush payload */
        mom_wr16(base + 0x301, 0x20);
        mom_wr8(base + 0x303, 0);
        mom_wr16(base + 0x304, 0xa5a5);
        cs_wr16(0xe5e, 0);
        FUNC_1F47E();
        if (cs_rd16(0xe6c) != 4 || cs_rd16(0xe6e) != 0x2e32 ||
            cs_rd16(0xe30) != 0x20 || cs_rd16(0xe5e) != 0) {
            printf("FAIL: 1F47E type2 %04x:%04x\n",
                   cs_rd16(0xe6e), cs_rd16(0xe6c)); fail = 1;
        }

        cs_wr16(0xe62, 0x340); cs_wr16(0xe64, seg);
        mom_wr8(base + 0x340, 1);              /* type 1: length - 2 at +6 */
        mom_wr16(base + 0x341, 0x12);
        mom_wr8(base + 0x343, 0);
        mom_wr16(base + 0x344, 0x56);
        FUNC_1F47E();
        if (cs_rd16(0xe36) != 1000000 / 0xaa ||
            cs_rd16(0xe6c) != 6 || cs_rd16(0xe6e) != 0x2e35 ||
            cs_rd16(0xe30) != 0x10) {
            printf("FAIL: 1F47E type1\n"); fail = 1;
        }

        /* type 6 repeat counter with a type 7 rewind */
        cs_wr16(0xe62, 0x320); cs_wr16(0xe64, seg);
        mom_wr8(base + 0x320, 6);
        mom_wr16(base + 0x321, 4);             /* length: next record at 0x328 */
        mom_wr16(base + 0x324, 1);             /* repeat count */
        mom_wr8(base + 0x328, 7);
        mom_wr16(base + 0x329, 0);
        mom_wr8(base + 0x32c, 4);              /* terminator after the rewind */
        cs_wr16(0xe5e, 0);
        FUNC_1F47E();
        if (cs_rd16(0xe5e) != 3 || cs_rd16(0xe6a) != 0) {
            printf("FAIL: 1F47E repeat\n"); fail = 1;
        }

        printf("driver EMS batch OK\n");
    }

    /* 0x1F5D5/0x1FBBB/0x1F72A/0x1F81D driver control */
    {
        u16 seg = 0x2e00;
        unsigned base = (unsigned)seg << 4;

        /* 1F5D5 index 0: table word, index store, ticks and flush */
        cs_wr16(0xe54, 0x56);
        cs_wr16(0xe44, 0x0020); cs_wr16(0xe48, seg);
        cs_wr16(0xe4c, 0x0010); cs_wr16(0xe50, 0);
        cs_wr16(0xe2a, 0);
        FUNC_1F5D5(0);
        if (cs_rd16(0xe58) != 2 || cs_rd16(0xe60) != 0 ||
            cs_rd16(0xe36) != 1000000 / 0xaa ||
            bios_int66_ax != 0x688 || bios_int66_si != 0xe2c ||
            cs_rd16(0xe6c) != 0 || cs_rd16(0xe6e) != 0x2e03) {
            printf("FAIL: 1F5D5\n"); fail = 1;
        }

        /* 1FBBB: driver present -> select the current record */
        cs_wr16(0xe5c, 1); cs_wr16(0xe5e, 0);
        cs_wr16(0xe58, 5); cs_wr16(0xe5a, 0);   /* 1F457 -> 1 */
        cs_wr16(0xe54 + 2, 0x56);
        cs_wr16(0xe46, 0x40); cs_wr16(0xe4a, seg);
        cs_wr16(0xe4e, 0x10); cs_wr16(0xe52, 0);
        FUNC_1FBBB();
        if (cs_rd16(0xe5e) != 2 || cs_rd16(0xe5a) != 2 ||
            cs_rd16(0xe60) != 2 || cs_rd16(0xe6e) != 0x2e05) {
            printf("FAIL: 1FBBB step\n"); fail = 1;
        }
        /* already mid-record: no-op */
        cs_wr16(0xe5e, 2);
        cs_wr16(0xe60, 0xbeef);
        FUNC_1FBBB();
        if (cs_rd16(0xe60) != 0xbeef) { printf("FAIL: 1FBBB busy\n"); fail = 1; }
        /* driver absent -> interpret the record stream */
        cs_wr16(0xe5c, 0); cs_wr16(0xe5e, 0);
        cs_wr16(0xe62, 0x300); cs_wr16(0xe64, seg);
        mom_wr8(base + 0x300, 4);
        FUNC_1FBBB();
        if (cs_rd16(0xe5e) != 3) { printf("FAIL: 1FBBB stream\n"); fail = 1; }

        /* 1F72A: first-time init, driver entry at +0x100, name copy */
        cs_wr16(0xe26, 0x0000); cs_wr16(0xe28, seg);
        cs_wr16(0xe24, 0);
        bios_int66_ret = 8;
        driver_call_entered[0] = driver_call_entered[1] = 0;
        mom_wr8(base + 0xc + 0, 'A'); mom_wr8(base + 0xc + 1, 'B');
        mom_wr8(base + 0xc + 2, 'C'); mom_wr8(base + 0xc + 3, 0);
        if (FUNC_1F72A() != 0xdb4 || driver_call_entered[0] != seg ||
            driver_call_entered[1] != 0x100 || bios_int66_ax != 0x68c ||
            cs_rd16(0xe24) != 1 || cs_rd16(0xe2a) != 8 ||
            cs_rd16(0xdc8) != 0 || cs_rd16(0xdbe) != 0 ||
            cs_rd8(0xdcc) != 'A' || cs_rd8(0xdcd) != 'B' ||
            cs_rd8(0xdce) != 'C' || cs_rd8(0xdcf) != 0) {
            printf("FAIL: 1F72A init\n"); fail = 1;
        }
        /* second call: no driver call, but the name copy repeats */
        driver_call_entered[0] = driver_call_entered[1] = 0;
        mom_wr8(base + 0xc, 'Z');
        (void)FUNC_1F72A();
        if (driver_call_entered[0] != 0 || cs_rd8(0xdcc) != 'Z') {
            printf("FAIL: 1F72A repeat\n"); fail = 1;
        }

        /* 1F81D: shutdown path, entry +0x103, slot release */
        cs_wr16(0xe26, 0x0000); cs_wr16(0xe28, seg);
        cs_wr16(0xe78, 4);
        cs_wr16(0x6c + 8, 1);              /* slot 4 active */
        cs_wr16(2, 1);
        cs_wr16(0xe2a, 0); cs_wr16(0xe7a, 0);
        driver_call_entered[0] = driver_call_entered[1] = 0;
        FUNC_1F81D();
        if (driver_call_entered[0] != seg || driver_call_entered[1] != 0x103 ||
            cs_rd16(0x6c + 8) != 0 || cs_rd16(2) != 0) {
            printf("FAIL: 1F81D\n"); fail = 1;
        }

        printf("driver control batch OK\n");
    }

    /* 0x1F2E2: chunked EMS window mapping */
    {
        u16 seg = 0x2e00;
        cs_wr16(0xe2a, 2);
        FUNC_1F2E2(0x77, 0x1234, seg, 0x0000, 0x0001);
        if (cs_rd16(0xe38) != 4 || cs_rd16(0xe3a) != 0x3723 ||
            cs_rd16(0xe3c) != 0x8000 || cs_rd16(0xe3e) != 0xe76 ||
            cs_rd16(0xe40) != 0 || cs_rd16(0xe42) != 0x77 ||
            bios_int66_ax != 0x68a || bios_int66_si != 0xe38) {
            printf("FAIL: 1F2E2 chunks %04x:%04x\n",
                   cs_rd16(0xe3a), cs_rd16(0xe38)); fail = 1;
        }
        /* inactive when the driver flag bit is clear */
        cs_wr16(0xe2a, 0); cs_wr16(0xe38, 0xbeef);
        FUNC_1F2E2(0, 0, 0, 0x10, 0);
        if (cs_rd16(0xe38) != 0xbeef) { printf("FAIL: 1F2E2 gate\n"); fail = 1; }
        /* small tail chunk uses the exact remaining size */
        cs_wr16(0xe2a, 2);
        FUNC_1F2E2(0, 0x0000, seg, 0x0010, 0);
        if (cs_rd16(0xe3c) != 0x0010) { printf("FAIL: 1F2E2 tail\n"); fail = 1; }
        printf("1F2E2 EMS map OK\n");
    }

    /* 0x4A9/0x4C6 file attribute wrappers */
    {
        dos_attr_error = 0; dos_file_attr = 0x21;
        if (FUNC_004A9(0x1234, 0x100) != 0 || NRD16(0x100) != 0x21 ||
            dos_attr_path != 0x1234) {
            printf("FAIL: 4A9 get\n"); fail = 1;
        }
        if (FUNC_004C6(0x1234, 0x27) != 0 || dos_file_attr != 0x27) {
            printf("FAIL: 4C6 set\n"); fail = 1;
        }
        dos_attr_error = 5;
        NWR16(0x100, 0xbeef);
        if (FUNC_004A9(0x1234, 0x100) != 5 || NRD16(0x100) != 0xbeef) {
            printf("FAIL: 4A9 error\n"); fail = 1;
        }
        if (FUNC_004C6(0x1234, 0x11) != 5 || dos_file_attr != 0x27) {
            printf("FAIL: 4C6 error\n"); fail = 1;
        }
        dos_attr_error = 0;
        printf("file attributes OK\n");
    }

    /* 0x1FB7E: map a structure into the EMS window */
    {
        u16 seg = 0x2e00;
        unsigned base = (unsigned)seg << 4;
        cs_wr16(0xe2a, 2);
        mom_wr16(base + 0x500 + 2, 0x56);       /* ticks input */
        mom_wr16(base + 0x500 + 4, 0x1234);     /* pointer offset */
        mom_wr16(base + 0x500 + 6, seg);        /* pointer segment */
        mom_wr16(base + 0x500 + 8, 0x40);       /* length low */
        mom_wr16(base + 0x500 + 0xa, 0);        /* length high */
        FUNC_1FB7E(0x500, seg);
        if (cs_rd16(0xe42) != 1000000 / 0xaa ||
            cs_rd16(0xe38) != 0x1234 || cs_rd16(0xe3a) != seg ||
            cs_rd16(0xe3c) != 0x40) {
            printf("FAIL: 1FB7E %04x:%04x size=%04x\n",
                   cs_rd16(0xe3a), cs_rd16(0xe38), cs_rd16(0xe3c)); fail = 1;
        }
        printf("1FB7E map OK\n");
    }

    /* 0x60F4/0x1FC56 far-buffer read and header search */
    {
        static const u8 stream[] = {
            0x34, 0x12, 0x10, 0x00, 0x00, 0x00,   /* header: match1=0x12, match2=0x34, off=0x10 */
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x06, 0x00, 0xaa, 0xbb, 0xcc, 0xdd    /* at 0x10: size 6 + payload */
        };
        NWR16(0xa5de, 3);
        NWR16(0xa8de, 0x200);
        NWR16(0xa8e0, 0x2d00);
        dos_handle_set_buf(3, stream, (u16)sizeof(stream));
        if (FUNC_1FC56(3, 0x12, 0x34) != 0x2d000200UL ||
            NRD16(0xa5dc) != 4 ||                 /* last read: size-2 */
            mom_rd16(0x2d200) != 6 ||
            mom_rd8(0x2d202) != 0xaa || mom_rd8(0x2d205) != 0xdd) {
            printf("FAIL: 1FC56 find\n"); fail = 1;
        }
        /* terminator record -> zero */
        {
            static const u8 term[] = { 0x00, 0xff };
            dos_handle_set_buf(3, term, (u16)sizeof(term));
            if (FUNC_1FC56(3, 0x12, 0x34) != 0) {
                printf("FAIL: 1FC56 terminator\n"); fail = 1;
            }
        }
        if (FUNC_1FC56(0, 0, 0) != 0) { printf("FAIL: 1FC56 null\n"); fail = 1; }

        /* 0x60F4 count multiply + zero segment means DS */
        {
            static const u8 two[] = { 0x5a, 0xa5 };
            dos_handle_set_buf(5, two, 2);
            NWR16(0xa5de, 5);
            if (FUNC_060F4(0x300, 0, 1, 2) != 2 || NRD16(0xa5dc) != 2 ||
                NRD8(0x300) != 0x5a || NRD8(0x301) != 0xa5) {
                printf("FAIL: 60F4 read\n"); fail = 1;
            }
        }
        printf("far read + header search OK\n");
    }

    /* 0x1EACF/0x1EA6A driver slot registration/teardown */
    {
#define DCSW(off) dispatch_cs[(off) / 2]
        memset(dispatch_cs, 0, sizeof(dispatch_cs));
        dispatch_ivt8_off = dispatch_ivt8_seg = 0;
        /* first registration: slot 0, timer pseudo-slot 0x10 armed */
        if (FUNC_1EACF(0x1234, 0x5678) != 0 || DCSW(2) != 1 ||
            DCSW(0x6c) != 1 || DCSW(0x4a) != 0x21d1 ||
            DCSW(6) != 0x1234 || DCSW(8) != 0x5678 ||
            DCSW(0x8c) != 2 || DCSW(0x112) != 0xd68d ||
            DCSW(0x116) != 0xd68d || DCSW(0x118) != 0 ||
            DCSW(0xd2) != 0xffff || DCSW(0xd4) != 0xffff ||
            dispatch_ivt8_off != 0x40c) {
            printf("FAIL: 1EACF first\n"); fail = 1;
        }
        /* second registration: slot 1, no re-init */
        if (FUNC_1EACF(0x1111, 0x2222) != 1 || DCSW(2) != 2 ||
            DCSW(0x6e) != 1 || DCSW(0x4c) != 0x21d1 ||
            DCSW(0xa) != 0x1111 || DCSW(0xc) != 0x2222) {
            printf("FAIL: 1EACF second\n"); fail = 1;
        }
        /* table full */
        {
            unsigned i;
            for (i = 0; i < 16; ++i) DCSW(0x6c + 2 * i) = 1;
            if (FUNC_1EACF(0, 0) != 0xffff) { printf("FAIL: 1EACF full\n"); fail = 1; }
        }

        /* teardown: release recorded slots, unregister entries, clear all */
        memset(dispatch_cs, 0, sizeof(dispatch_cs));
        DCSW(2) = 3;                       /* slots 0, 2 and 5 are active */
        DCSW(0x6c + 0) = 1; DCSW(0x6c + 2 * 2) = 1; DCSW(0x6c + 2 * 5) = 1;
        DCSW(0x126 + 0) = 0x10; DCSW(0x128 + 0) = 0x2e00;
        DCSW(0x126 + 8) = 0x20; DCSW(0x128 + 8) = 0x2e00;
        DCSW(0x166 + 0) = 5;
        DCSW(0x166 + 4) = 0xffff;           /* slot 2: no previous slot */
        DCSW(0x186 + 4) = 1;                /* slot 2 registration flag */
        FUNC_1EA6A(0xaaaa, 0xbbbb);
        if (stub_1ea6a_args[0] != 0xaaaa || stub_1ea6a_args[1] != 0xbbbb ||
            DCSW(0x6c + 10) != 0 || DCSW(0x186 + 4) != 0 ||
            DCSW(2) != 0) {
            printf("FAIL: 1EA6A teardown\n"); fail = 1;
        }
#undef DCSW
        printf("driver slot batch OK\n");
    }

    /* 0x1ED73/0x1EE9D driver registration */
    {
#define DCSW(off) dispatch_cs[(off) / 2]
        memset(dispatch_cs, 0, sizeof(dispatch_cs));
        /* "Copyright" path: header length 0x40, entry table at +0x40 */
        mom_wr16(0x2d100 + 0, 0x40);
        mom_wr16(0x2d100 + 2, 0x6f43);   /* "Co" */
        mom_wr16(0x2d100 + 4, 0x7970);   /* "py" */
        mom_wr16(0x2d140 + 0, 0x0064); mom_wr16(0x2d140 + 2, 0x1000);
        mom_wr16(0x2d140 + 4, 0xffff); mom_wr16(0x2d140 + 6, 0);
        mom_wr16(0x2e000, 0x1234);
        DCSW(0x3ba) = 0x1234;
        if (FUNC_1ED73(0x100, 0x2d00) != 0 ||
            DCSW(0x126) != 0x140 || DCSW(0x128) != 0x2d00) {
            printf("FAIL: 1ED73 copyright\n"); fail = 1;
        }
        /* again: next slot, but the word now exceeds the limit */
        DCSW(0x3ba) = 0x1233;
        if (FUNC_1ED73(0x100, 0x2d00) != 0xffff) {
            printf("FAIL: 1ED73 limit\n"); fail = 1;
        }
        /* "DIGPAK" special path (slots 0 and 1 are taken by now) */
        mom_wr16(0x2d200 + 3, 0x4944);
        mom_wr16(0x2d200 + 5, 0x5047);
        mom_wr16(0x2d200 + 7, 0x4b41);
        DCSW(0xe22) = 0;
        if (FUNC_1ED73(0x200, 0x2d00) != 2 || DCSW(0xe22) != 1 ||
            DCSW(0xe20) != 2 || DCSW(0xe26) != 0x300 ||
            DCSW(0xe28) != 0x2cf0 || DCSW(0x126 + 8) != 0xd7e ||
            DCSW(0xe24) != 0) {
            printf("FAIL: 1ED73 digpak\n"); fail = 1;
        }
        if (FUNC_1ED73(0x200, 0x2d00) != 0xffff) {  /* already registered */
            printf("FAIL: 1ED73 digpak twice\n"); fail = 1;
        }
        /* no free slot */
        {
            unsigned i;
            for (i = 0; i < 16; ++i) { DCSW(0x126 + 4 * i) = 1; }
            if (FUNC_1ED73(0x100, 0x2d00) != 0xffff) {
                printf("FAIL: 1ED73 full\n"); fail = 1;
            }
        }
#undef DCSW
        printf("driver registration batch OK\n");
    }

    /* 0x1EEC9: open a driver slot */
    {
#define DCSW(off) dispatch_cs[(off) / 2]
        memset(dispatch_cs, 0, sizeof(dispatch_cs));
        dispatch_ivt8_off = dispatch_ivt8_seg = 0;
        /* slot 0's sub-table: key 0x64 -> descriptor, 0x67 -> driver entry */
        DCSW(0x126) = 0x100; DCSW(0x128) = 0x2d00;
        mom_wr16(0x2d100 + 0, 0x0064); mom_wr16(0x2d100 + 2, 0x0200);
        mom_wr16(0x2d100 + 4, 0x0067); mom_wr16(0x2d100 + 6, 0x0300);
        mom_wr16(0x2d100 + 8, 0xffff); mom_wr16(0x2d100 + 10, 0);
        mom_wr16(0x2d200 + 0x14, 20000);        /* reload divisor */
        FUNC_1EEC9(0, 0x11, 0x22, 0x33, 0x44);
        if (DCSW(0x166) != 0 || DCSW(0x186) != 1 ||
            DCSW(0x6c) != 2 || DCSW(0xd2) != 50 ||
            DCSW(0x116) != 50 || dispatch_timer_reload != 59) {
            printf("FAIL: 1EEC9 open state=%u reload=%u q=%u\n",
                   DCSW(0x6c), dispatch_timer_reload, DCSW(0xd2)); fail = 1;
        }
        /* the descriptor's +0x14 == 0xffff skips the registration path */
        memset(dispatch_cs, 0, sizeof(dispatch_cs));
        DCSW(0x126) = 0x100; DCSW(0x128) = 0x2d00;
        mom_wr16(0x2d100 + 0, 0x0064); mom_wr16(0x2d100 + 2, 0x0200);
        mom_wr16(0x2d100 + 4, 0xffff); mom_wr16(0x2d100 + 6, 0);
        mom_wr16(0x2d200 + 0x14, 0xffff);
        FUNC_1EEC9(0, 0, 0, 0, 0);
        if (DCSW(0x186) != 1 || DCSW(0x166) != 0 ||
            DCSW(0x6c + 0) != 0) {              /* no slot registered */
            printf("FAIL: 1EEC9 skip\n"); fail = 1;
        }
        /* out-of-range slot is a complete no-op */
        memset(dispatch_cs, 0, sizeof(dispatch_cs));
        FUNC_1EEC9(0x10, 0, 0, 0, 0);
        if (DCSW(0x186) != 0) { printf("FAIL: 1EEC9 range\n"); fail = 1; }
#undef DCSW
        printf("driver open OK\n");
    }

    /* 0x61D0/0x61EC EMS page counts + 0x148B0 queue table backup */
    {
        ems_error_ah = 0; ems_free_pages = 0x123; ems_total_pages = 0x456;
        if (FUNC_061D0() != 0x123 || FUNC_061EC() != 0x456) {
            printf("FAIL: 61D0/61EC counts\n"); fail = 1;
        }
        ems_error_ah = 0x84;
        if (FUNC_061D0() != 0 || FUNC_061EC() != 0) {
            printf("FAIL: 61D0/61EC error\n"); fail = 1;
        }
        ems_error_ah = 0;
        {
            u16 i;
            for (i = 0; i < 0x258; ++i) NWR16((u16)(0x4862 + 2 * i), (u16)(0x1000 + i));
            for (i = 0; i < 0x258; ++i) NWR16((u16)(0x43b2 + 2 * i), 0);
            FUNC_148B0();
            for (i = 0; i < 0x258; ++i)
                if (NRD16((u16)(0x43b2 + 2 * i)) != (u16)(0x1000 + i)) break;
            if (i != 0x258) { printf("FAIL: 148B0 backup\n"); fail = 1; }
        }
        printf("EMS counts + queue backup OK\n");
    }

    /* 0x615 far memcpy, 0x14CB0 table scan, 0x1D63 attribute call */
    {
        u16 i;
        /* far memcpy: 5 bytes (2 words + 1) */
        for (i = 0; i < 6; ++i) mom_wr8(0x2d000 + i, (u8)(0x10 + i));
        for (i = 0; i < 6; ++i) mom_wr8(0x2e000 + i, 0);
        FUNC_00615(0x0000, 0x2d00, 0x0000, 0x2e00, 5);
        for (i = 0; i < 5; ++i)
            if (mom_rd8(0x2e000 + i) != (u8)(0x10 + i)) break;
        if (i != 5 || mom_rd8(0x2e005) != 0) {
            printf("FAIL: 615 memcpy\n"); fail = 1;
        }

        /* table scan: first 0xffff wins */
        NWR16(0x4d18, 0x2d00); NWR16(0x4d1a, 8); NWR16(0x4d12, 0xdead);
        mom_wr16(0x2d000 + 0, 0x1111);
        mom_wr16(0x2d000 + 2, 0x2222);
        mom_wr16(0x2d000 + 4, 0xffff);
        if (FUNC_14CB0() != 4 || NRD16(0x4d12) != 4) {
            printf("FAIL: 14CB0 sentinel\n"); fail = 1;
        }
        /* no sentinel inside the limit */
        mom_wr16(0x2d000 + 4, 0x3333);
        NWR16(0x4d1a, 2);
        if (FUNC_14CB0() != 4) { printf("FAIL: 14CB0 limit\n"); fail = 1; }

        /* generic attribute call: get, set, error */
        dos_attr_error = 0; dos_file_attr = 0x21;
        if (FUNC_01D63(0x1234, 0, 0) != 0x21 || dos_attr_path != 0x1234) {
            printf("FAIL: 1D63 get\n"); fail = 1;
        }
        if (FUNC_01D63(0x1234, 1, 0x27) != 0x27 || dos_file_attr != 0x27) {
            printf("FAIL: 1D63 set\n"); fail = 1;
        }
        dos_attr_error = 5;
        if (FUNC_01D63(0x1234, 0, 0) != 0xffff) {
            printf("FAIL: 1D63 error\n"); fail = 1;
        }
        dos_attr_error = 0;
        printf("misc batch OK\n");
    }

    /* 0xBBF9/0xC111/0xC130/0xC0BA/0x79C5/0x991D wrapper batch */
    {
        u16 i;
        /* BBF9: word at A816:0x10 */
        NWR16(0xa816, 0x2d00);
        mom_wr16(0x2d010, 0x1357);
        if (FUNC_0BBF9() != 0x1357) { printf("FAIL: BBF9\n"); fail = 1; }

        /* C111: 0x300-byte copy from A7DE:0 to A7DC:0 */
        NWR16(0xa7dc, 0x2d00); NWR16(0xa7de, 0x2e00);
        for (i = 0; i < 0x300; ++i) mom_wr8(0x2e000 + i, (u8)(i ^ 0x5a));
        for (i = 0; i < 0x300; ++i) mom_wr8(0x2d000 + i, 0);
        FUNC_0C111();
        for (i = 0; i < 0x300; ++i)
            if (mom_rd8(0x2d000 + i) != (u8)(i ^ 0x5a)) break;
        if (i != 0x300) { printf("FAIL: C111 copy\n"); fail = 1; }

        /* C130: same copy + [A7D6:0..0xff] = 1 */
        NWR16(0xa7d6, 0x2d00);
        for (i = 0; i < 0x300; ++i) mom_wr8(0x2d000 + i, 0);
        FUNC_0C130();
        for (i = 0; i < 0x100; ++i)
            if (mom_rd8(0x2d000 + i) != 1) break;
        if (i != 0x100 || mom_rd8(0x2d100) != (u8)(0x100 ^ 0x5a)) {
            printf("FAIL: C130 copy+fill\n"); fail = 1;
        }

        /* C0BA: clear the signed byte range [2..5] at A7D6: */
        NWR16(0xa7d6, 0x2d00);
        for (i = 0; i < 8; ++i) mom_wr8(0x2d000 + i, 0xee);
        FUNC_0C0BA(2, 5);
        if (mom_rd8(0x2d000) != 0xee || mom_rd8(0x2d002) != 0 ||
            mom_rd8(0x2d005) != 0 || mom_rd8(0x2d006) != 0xee) {
            printf("FAIL: C0BA clear\n"); fail = 1;
        }
        FUNC_0C0BA(6, 5);                 /* reversed: nothing */
        if (mom_rd8(0x2d006) != 0xee) { printf("FAIL: C0BA range\n"); fail = 1; }

        /* 79C5: read 0x4000 bytes from EMS handle A5EA into a6:0 */
        for (i = 0; i < 0x4000; ++i) mom_wr8(0x23000u + i, (u8)(i * 7));
        for (i = 0; i < 0x4000; ++i) mom_wr8(0x19000u + i, 0);
        NWR16(0x40e4, 0x2300);           /* after the fill: it lives at 0x25DF4 */
        NWR16(0xa5ea, 0x0055);
        ems_map_calls = 0;
        ems_mapped[0] = ems_mapped[1] = ems_mapped[2] = ems_mapped[3] = 0xffff;
        FUNC_079C5(0x1900);
        if (ems_mapped[0] != 4 || ems_mapped[1] != 5 ||
            mom_rd8(0x19001u) != 7 ||
            mom_rd8(0x19000u + 0x3fff) != (u8)(0x3fff * 7)) {
            printf("FAIL: 79C5 EMS read\n"); fail = 1;
        }

        /* 991D: negative fourth argument clamps to 0 */
        stub_9958_calls = 0;
        FUNC_0991D(1, 2, 3, 0xffff);
        if (stub_9958_calls != 1 || stub_9958_args[0] != 1 ||
            stub_9958_args[1] != 2 || stub_9958_args[2] != 3 ||
            stub_9958_args[3] != 0) {
            printf("FAIL: 991D clamp\n"); fail = 1;
        }
        FUNC_0991D(1, 2, 3, 7);
        if (stub_9958_args[3] != 7) { printf("FAIL: 991D pass\n"); fail = 1; }

        /* 09E6E / 031EB smoke: gated draw and the stderr message path */
        NWR16(0x434e, 1);
        FUNC_09E6E(1, 2, 0xc930);
        FUNC_031EB();
        printf("wrapper batch OK\n");
    }

    /* 0xC0DC/C15C row helpers + 0x1FC9 fopen mode parser */
    {
        u16 i;
        /* C0DC: clear 3 rows (2..3) at [A7DE]: */
        NWR16(0xa7de, 0x2d00);
        for (i = 0; i < 16; ++i) mom_wr8(0x2d000 + i, 0xaa);
        FUNC_0C0DC(2, 3);
        if (mom_rd8(0x2d005) != 0xaa || mom_rd8(0x2d006) != 0 ||
            mom_rd8(0x2d00b) != 0 || mom_rd8(0x2d00c) != 0xaa) {
            printf("FAIL: C0DC rows\n"); fail = 1;
        }

        /* C15C: copy 3*2 bytes from DS:src to [A7DE]:3*1 and mark rows */
        NWR16(0xa7de, 0x2d00);
        NWR16(0xa7d6, 0x2d00);
        for (i = 0; i < 16; ++i) mom_wr8(0x2d000 + i, 0);
        NWR8(0x2000, 0x11); NWR8(0x2001, 0x22); NWR8(0x2002, 0x33);
        NWR8(0x2003, 0x44); NWR8(0x2004, 0x55); NWR8(0x2005, 0x66);
        FUNC_0C15C(1, 2, 0x2000);
        if (mom_rd8(0x2d003) != 0x11 || mom_rd8(0x2d008) != 0x66 ||
            mom_rd8(0x2d000) != 0 || mom_rd8(0x2d009) != 0) {
            printf("FAIL: C15C copy\n"); fail = 1;
        }
        /* rows 1..2 marked with 1 after the copy */
        if (mom_rd8(0x2d001) != 1 || mom_rd8(0x2d002) != 1) {
            printf("FAIL: C15C mark\n"); fail = 1;
        }

        /* 1FC9: mode-string parsing */
        {
            u16 flags = 0, extra = 0;
            NWR16(0x51f4, 0);
            NWR8(0xcd00, 'r'); NWR8(0xcd01, 0); NWR8(0xcd02, 0);
            if (FUNC_01FC9(0x100, 0x102, 0xcd00 /* "r" */) != 1 ||
                NRD16(0x102) != 1 || NRD16(0x100) != 0) {
                printf("FAIL: 1FC9 r\n"); fail = 1;
            }
            NWR8(0xcd00, 'w'); NWR8(0xcd01, 0);
            if (FUNC_01FC9(0x100, 0x102, 0xcd00) != 2 ||
                NRD16(0x102) != 0x302 || NRD16(0x100) != 0x80) {
                printf("FAIL: 1FC9 w\n"); fail = 1;
            }
            NWR8(0xcd00, 'r'); NWR8(0xcd01, '+'); NWR8(0xcd02, 0);
            if (FUNC_01FC9(0x100, 0x102, 0xcd00) != 3 ||
                NRD16(0x102) != 4 || NRD16(0x100) != 0x180) {
                printf("FAIL: 1FC9 r+\n"); fail = 1;
            }
            NWR8(0xcd00, 'r'); NWR8(0xcd01, 'b'); NWR8(0xcd02, 0);
            if (FUNC_01FC9(0x100, 0x102, 0xcd00) != 0x41 ||
                NRD16(0x102) != 0x8001) {
                printf("FAIL: 1FC9 rb\n"); fail = 1;
            }
            NWR8(0xcd00, 'w'); NWR8(0xcd01, 't'); NWR8(0xcd02, 0);
            if (FUNC_01FC9(0x100, 0x102, 0xcd00) != 2 ||
                NRD16(0x102) != 0x4302) {
                printf("FAIL: 1FC9 wt\n"); fail = 1;
            }
            NWR8(0xcd00, 'a'); NWR8(0xcd01, 0);
            if (FUNC_01FC9(0x100, 0x102, 0xcd00) != 2 ||
                NRD16(0x102) != 0x902 || NRD16(0x100) != 0x80 ||
                NRD16(0x5084) != 0 || NRD16(0x5082) != 0x3189) {
                printf("FAIL: 1FC9 a flags=%04x extra=%04x 5082=%04x\n",
                       NRD16(0x102), NRD16(0x100), NRD16(0x5082)); fail = 1;
            }
            NWR8(0xcd00, 'x');
            if (FUNC_01FC9(0x100, 0x102, 0xcd00) != 0) {
                printf("FAIL: 1FC9 bad\n"); fail = 1;
            }
            (void)flags; (void)extra;
        }
        printf("row helpers + fopen mode OK\n");
    }

    /* 0x9E92/9ECC/9F09/9F49 formatted message wrappers + 0xBBD3 */
    {
        u16 i;
        NWR16(0x434e, 0);                     /* gate open */
        FUNC_09ECC(0, 0, 123);
        if (NRD8(0x9490) != '1' || NRD8(0x9491) != '2' ||
            NRD8(0x9492) != '3' || NRD8(0x9493) != 0) {
            printf("FAIL: 9ECC int\n"); fail = 1;
        }
        FUNC_09F09(0, 0, 0x1234, 0);
        if (NRD8(0x9490) != '4' || NRD8(0x9493) != '0' || NRD8(0x9494) != 0) {
            printf("FAIL: 9F09 long\n"); fail = 1;
        }
        FUNC_09F49(0, 0, 0xffff, 0);
        if (NRD8(0x9490) != '6' || NRD8(0x9494) != '5' || NRD8(0x9495) != 0) {
            printf("FAIL: 9F49 ulong\n"); fail = 1;
        }
        NWR8(0xcd20, 'H'); NWR8(0xcd21, 'i'); NWR8(0xcd22, 0);
        FUNC_09E92(0, 0, 0xcd20, (u16)(DS_BASE >> 4));
        if (NRD8(0x9490) != 'H' || NRD8(0x9491) != 'i' || NRD8(0x9492) != 0) {
            printf("FAIL: 9E92 string\n"); fail = 1;
        }
        /* gate closed: the scratch buffer is untouched */
        NWR16(0x434e, 1);
        NWR8(0x9490, 'X'); NWR8(0x9491, 0);
        FUNC_09ECC(0, 0, 55);
        if (NRD8(0x9490) != 'X' || NRD8(0x9491) != 0) {
            printf("FAIL: 9ECC gate\n"); fail = 1;
        }
        NWR16(0x434e, 0);

        /* BBD3: 0x15 -> space */
        for (i = 0; i < 6; ++i) NWR8((u16)(0xcd30 + i), 0);
        NWR8(0xcd30, 'A'); NWR8(0xcd31, 0x15); NWR8(0xcd32, 'B');
        NWR8(0xcd33, 0x15);
        FUNC_0BBD3(0xcd30);
        if (NRD8(0xcd30) != 'A' || NRD8(0xcd31) != ' ' ||
            NRD8(0xcd32) != 'B' || NRD8(0xcd33) != ' ') {
            printf("FAIL: BBD3 replace\n"); fail = 1;
        }
        printf("formatted message wrappers OK\n");
    }

    /* 0x98AE / 0x98E4: decimal formatting + right-aligned draw via 0x983E */
    {
        u16 font_seg = 0x2100;
        unsigned fb = (unsigned)font_seg << 4;
        u16 i;
        char tmp[16];
        int k;
        NWR16(0xa816, font_seg);
        NWR16(0x41c4, 0xA000);
        NWR16(0x4314, 0x33);
        mom_wr8(fb + 0x12, 0);                /* style 0 */
        mom_wr16(fb + 0x48, 2);
        for (i = 0; i < 0x5e; ++i) mom_wr8(fb + 0x4a + i, 1);
        for (i = 0; i < 0x5e; ++i) mom_wr16(fb + 0xaa + i * 2, 0x500);
        mom_wr8(fb + 0x500, 0x11); mom_wr8(fb + 0x501, 0x80);
        FUNC_07F2C(0, 0, 99, 99);
        vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
        for (i = 0; i < 0x4000; ++i) vga_wr8(0xA000, (u16)i, 0);

        (void)FUNC_098AE(50, 5, -123);
        for (k = 0; k < 15 && (tmp[k] = (char)NRD8((u16)(0x9490 + k))) != 0; ++k) ;
        tmp[k] = 0;
        if (strcmp(tmp, "-123")) { printf("FAIL: 98AE fmt '%s'\n", tmp); fail = 1; }

        (void)FUNC_098E4(50, 20, 0x1dc0, 0xfffe);
        for (k = 0; k < 15 && (tmp[k] = (char)NRD8((u16)(0x9490 + k))) != 0; ++k) ;
        tmp[k] = 0;
        if (strcmp(tmp, "-123456")) { printf("FAIL: 98E4 fmt '%s'\n", tmp); fail = 1; }
        printf("int draw wrappers OK\n");
    }

    /* 0x9D78 / 0xAD1E / 0x9B49: font palette, opaque char draw, word wrap */
    {
        u16 font_seg = 0x2100;
        unsigned fb = (unsigned)font_seg << 4;
        u16 i, x0 = 20;
        NWR16(0xa816, font_seg);
        NWR16(0x41c4, 0xA000);
        NWR16(0x4316, 0);
        mom_wr8(fb + 0x12, 0);
        mom_wr16(fb + 0x48, 2);
        for (i = 0; i < 0x5e; ++i) mom_wr8(fb + 0x4a + i, 1);
        for (i = 0; i < 0x5e; ++i) mom_wr16(fb + 0xaa + i * 2, 0x500);
        mom_wr8(fb + 0x500, 0x11); mom_wr8(fb + 0x501, 0x80);
        mom_wr16(fb + 0x44, 7);                  /* line height */
        FUNC_07F2C(0, 0, 0x13f, 0xc7);
        vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
        for (i = 0; i < 0x4000; ++i) vga_wr8(0xA000, (u16)i, 0);

        /* 9D78: copy style 1's eight colour words over the table */
        for (i = 0; i < 0x10; i += 2) mom_wr16(fb + 0x24 + i, (u16)(0x70 + i));
        mom_wr16(fb + 0, 0xffff);
        FUNC_09D78(1);
        if (mom_rd16(fb + 0) != 0x70 || mom_rd16(fb + 0xe) != 0x7e ||
            mom_rd8(fb + 0x13) != 1) {
            printf("FAIL: 9D78 palette\n"); fail = 1;
        }
        mom_wr16(fb + 0x14, 1);                  /* restore colour 1 */
        FUNC_09D78(0);
        mom_wr16(fb + 0x14, 0);

        /* AD1E: opaque draw advances x by spacing + width */
        if (FUNC_0AD1E(0, 0, 'A') != 3 || FUNC_0AD1E(5, 0, 0x10) != 5) {
            printf("FAIL: AD1E advance\n"); fail = 1;
        }

        /* 9B49: plain advance over "A B" = 3 chars * (1+2) */
        NWR8(0xc950, 'A'); NWR8(0xc951, ' '); NWR8(0xc952, 'B'); NWR8(0xc953, 0);
        if (FUNC_09B49(x0, 0, 0xc950, 0, 0) != (u16)(x0 + 9)) {
            printf("FAIL: 9B49 plain %u\n", FUNC_09B49(x0, 0, 0xc950, 0, 0)); fail = 1;
        }
        /* justified: leftover 20-7 = 13 goes to the single space */
        if (FUNC_09B49(x0, 0, 0xc950, 0, 20) != (u16)(x0 + 22)) {
            printf("FAIL: 9B49 justify %u\n", FUNC_09B49(x0, 0, 0xc950, 0, 20)); fail = 1;
        }
        /* 0x15 stops, 0x19+count skips by the count */
        NWR8(0xc960, 'A'); NWR8(0xc961, 0x15); NWR8(0xc962, 'B'); NWR8(0xc963, 0);
        if (FUNC_09B49(x0, 0, 0xc960, 0, 0) != (u16)(x0 + 3)) {
            printf("FAIL: 9B49 stop\n"); fail = 1;
        }
        NWR8(0xc970, 'A'); NWR8(0xc971, 0x19); NWR8(0xc972, 5);
        NWR8(0xc973, 'B'); NWR8(0xc974, 0);
        if (FUNC_09B49(x0, 0, 0xc970, 0, 0) != (u16)(x0 + 8)) {
            printf("FAIL: 9B49 skip\n"); fail = 1;
        }
        /* newline: y += font[0x44], x reset */
        NWR8(0xc980, 'A'); NWR8(0xc981, 0x0d); NWR8(0xc982, 0);
        if (FUNC_09B49(x0, 10, 0xc980, 0, 0) != x0 || NRD16(0xa812) != 17) {
            printf("FAIL: 9B49 newline\n"); fail = 1;
        }
        printf("text wrap + font palette OK\n");
    }

    /* 0x405C/0x46A2/0x46C1/0x4E6F DOS wrappers */
    {
        dos_unlink_error = 0;
        if (FUNC_0405C(0x1234) != 0 || dos_unlink_path != 0x1234) {
            printf("FAIL: 405C ok\n"); fail = 1;
        }
        dos_unlink_error = 5;
        if (FUNC_0405C(0x1234) != 5) { printf("FAIL: 405C error\n"); fail = 1; }
        dos_unlink_error = 0;

        dos_alloc_paras_result = 0x2d00;
        if (FUNC_046A2(0x40) != 0x2d00) { printf("FAIL: 46A2 ok\n"); fail = 1; }
        dos_alloc_paras_result = 0;
        if (FUNC_046A2(0x40) != 0) { printf("FAIL: 46A2 fail\n"); fail = 1; }
        dos_alloc_paras_result = 0x2000;

        mom_wr16(0x2d000, 0xbeef);
        FUNC_046C1(0x2d01);
        if (mom_rd16(0x2d000) != 0) { printf("FAIL: 46C1 free\n"); fail = 1; }

        {
            static const u8 data[0x123] = { 1 };
            dos_handle_set_buf(9, data, 0x123);
            if (FUNC_04E6F(9) != 0x123) { printf("FAIL: 4E6F size\n"); fail = 1; }
            if (FUNC_04E6F(20) != 0) { printf("FAIL: 4E6F bad handle\n"); fail = 1; }
        }
        printf("DOS wrapper batch OK\n");
    }

    /* 0xD595: save the Mode X screen plane by plane */
    {
        u16 i;
        NWR16(0x41c4, 0xa000);
        vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
        for (i = 0; i < 0x20; ++i) vga_wr8(0xa000, i, 0);
        vga_out(0x3c4, 2); vga_out(0x3c5, 0x01);
        vga_wr8(0xa000, 0x10, 0xaa);          /* plane 0 */
        vga_out(0x3c4, 2); vga_out(0x3c5, 0x02);
        vga_wr8(0xa000, 0x10, 0xbb);          /* plane 1 */
        for (i = 0; i < 0x100; ++i) mom_wr8(0x10000 + i, 0);
        FUNC_0D595(0x1000);
        /* column 0x10: group base 0x10*800 = 0x3200; plane 1 at +0xc8 */
        if (mom_rd8(0x10000 + 0x3200) != 0xaa ||
            mom_rd8(0x10000 + 0x32c8) != 0xbb) {
            printf("FAIL: D595 save %02x %02x\n",
                   mom_rd8(0x10000 + 0x3200), mom_rd8(0x10000 + 0x32c8)); fail = 1;
        }
        printf("D595 plane save OK\n");
    }

    /* 0xE04D / 0xDFF3: planar rectangle capture */
    {
        u16 i, j;
        NWR16(0x41c4, 0xa000);
        NWR16(0x41c6, 1);                    /* 0xE4CC keeps 0xA000 */
        vga_out(0x3c4, 2); vga_out(0x3c5, 0x0f);
        for (i = 0; i < 0x2000; ++i) vga_wr8(0xa000, i, 0);
        /* byte column 1, rows 2..4 in planes 1 and 2 */
        for (j = 0; j < 3; ++j) {
            u16 off = (u16)(0xa0 + j * 0x50 + 1);
            vga_out(0x3c4, 2); vga_out(0x3c5, 0x02);
            vga_wr8(0xa000, off, (u8)(0x10 + j));
            vga_out(0x3c4, 2); vga_out(0x3c5, 0x04);
            vga_wr8(0xa000, off, (u8)(0x20 + j));
        }
        for (i = 0; i < 0x40; ++i) mom_wr8(0x20000 + i, 0xee);
        FUNC_0E04D(0x2000, 5, 2, 6, 4);
        {
            u8 want[6] = { 0x10, 0x11, 0x12, 0x20, 0x21, 0x22 };
            for (i = 0; i < 6; ++i)
                if (mom_rd8(0x20000 + i) != want[i]) {
                    printf("FAIL: E04D [%u]=%02x want %02x\n", i, mom_rd8(0x20000 + i), want[i]);
                    fail = 1;
                }
        }
        /* 0xDFF3: descriptor {w,h} at the segment, pixels at +0x10.
         * Region (4,2)-(5,3) reads byte column 1, planes 0 and 1. */
        for (j = 0; j < 2; ++j) {
            u16 off = (u16)(0xa0 + j * 0x50 + 1);
            vga_out(0x3c4, 2); vga_out(0x3c5, 0x01);
            vga_wr8(0xa000, off, (u8)(0x30 + j));
            vga_out(0x3c4, 2); vga_out(0x3c5, 0x02);
            vga_wr8(0xa000, off, (u8)(0x40 + j));
        }
        for (i = 0; i < 0x40; ++i) mom_wr8(0x21000 + i, 0xee);
        FUNC_0DFF3(4, 2, 5, 3, 0x2100);
        if (mom_rd16(0x21000) != 2 || mom_rd16(0x21002) != 2 ||
            mom_rd8(0x21010) != 0x30 || mom_rd8(0x21011) != 0x31 ||
            mom_rd8(0x21012) != 0x40 || mom_rd8(0x21013) != 0x41) {
            printf("FAIL: DFF3 %04x %04x %02x %02x %02x %02x\n",
                   mom_rd16(0x21000), mom_rd16(0x21002), mom_rd8(0x21010),
                   mom_rd8(0x21011), mom_rd8(0x21012), mom_rd8(0x21013)); fail = 1;
        }
        printf("planar rect capture OK\n");
    }

    /* 0xAD92: compressed glyph blit */
    {
        u16 fseg = 0x2d00;
        unsigned fbase = (unsigned)fseg << 4;   /* 0x2d000 */
        u16 i;
        NWR16(0xa816, fseg);
        mom_wr16(fbase + 0x48, 0);
        mom_wr8(fbase + 0, 0);                   /* colour map */
        mom_wr8(fbase + 1, 0xbb);
        mom_wr8(fbase + 0x4a + 0x21, 2);         /* char 'A': 2 rows */
        mom_wr16(fbase + 0xaa + 2 * 0x21, 0x100);/* glyph at +0x100 */
        mom_wr8(fbase + 0x100, 0x21);            /* run 2 of colour 1 */
        mom_wr8(fbase + 0x101, 0x82);            /* skip 2 */
        mom_wr8(fbase + 0x102, 0x80);            /* end of row */
        mom_wr8(fbase + 0x103, 0x11);            /* run 1 of colour 1 */
        mom_wr8(fbase + 0x104, 0x80);            /* end of row -> done */
        mom_wr16(0x2e002, 8);                    /* bitmap stride */
        for (i = 0; i < 0x40; ++i) mom_wr8(0x2e010 + i, 0);
        if (FUNC_0AD92(1, 2, 'A', 0x2e00) != 3 ||
            mom_rd8(0x2e010 + 10) != 0xbb || mom_rd8(0x2e010 + 11) != 0xbb ||
            mom_rd8(0x2e010 + 12) != 0 || mom_rd8(0x2e010 + 18) != 0xbb) {
            printf("FAIL: AD92 glyph\n"); fail = 1;
        }
        /* character outside 0x20..0x7d: nothing drawn, returns the argument */
        mom_wr8(0x2e010 + 10, 0x77);
        if (FUNC_0AD92(1, 2, 0x10, 0x2e00) != 1 || mom_rd8(0x2e010 + 10) != 0x77) {
            printf("FAIL: AD92 range\n"); fail = 1;
        }
        printf("AD92 glyph blit OK\n");
    }

    /* 0xAA1C forwarder, 0xE9D case, 0x1898 ioctl, 0x6268 EMS name, 0x4128 drive */
    {
        u16 i;
        /* AA1C: fourth argument clamped at 0 */
        stub_a5f1_args[3] = 0xdead;
        FUNC_0AA1C(1, 2, 3, 0xffff, 5);
        if (stub_a5f1_args[0] != 1 || stub_a5f1_args[3] != 0 ||
            stub_a5f1_args[4] != 5) { printf("FAIL: AA1C clamp\n"); fail = 1; }
        FUNC_0AA1C(1, 2, 3, 9, 5);
        if (stub_a5f1_args[3] != 9) { printf("FAIL: AA1C pass\n"); fail = 1; }

        /* E9D: case conversion from the class table */
        NWR8(0x4f7d + 'a', 8); NWR8(0x4f7d + 'A', 0);
        if (FUNC_00E9D('a') != 'A' || FUNC_00E9D('A') != 'A' ||
            FUNC_00E9D(0xffff) != 0xffff) { printf("FAIL: E9D\n"); fail = 1; }

        /* 1898: ioctl get returns DX, other subfunctions return AX */
        dos_ioctl_error = 0; dos_ioctl_dx = 0x1234; dos_ioctl_shim_result = 0x5678;
        if (FUNC_01898(3, 0, 0, 0) != 0x1234 ||
            FUNC_01898(3, 1, 0, 0) != 0x5678) { printf("FAIL: 1898\n"); fail = 1; }
        dos_ioctl_error = 5;
        if (FUNC_01898(3, 0, 0, 0) != 0xffff) { printf("FAIL: 1898 err\n"); fail = 1; }
        dos_ioctl_error = 0;

        /* 6268: EMS handle name, NUL after 8 chars */
        for (i = 0; i < 8; ++i) ems_handle_name[i] = (u8)('A' + i);
        ems_error_ah = 0;
        NWR8(0x808, 0xee);
        if (FUNC_06268(0x800, 7) != 0xffff || NRD8(0x800) != 'A' ||
            NRD8(0x807) != 'H' || NRD8(0x808) != 0) { printf("FAIL: 6268\n"); fail = 1; }
        ems_error_ah = 0x84;
        NWR8(0x808, 0xee);
        if (FUNC_06268(0x800, 7) != 0 || NRD8(0x808) != 0xee) {
            printf("FAIL: 6268 err\n"); fail = 1;
        }
        ems_error_ah = 0;

        /* 4128: drive switch succeeds and restores the old drive */
        dos_current_drive = 2;
        if (FUNC_04128(5) != 0xffff || dos_current_drive != 2 ||
            dos_select_drive != 2) { printf("FAIL: 4128\n"); fail = 1; }
        printf("ioctl/EMS/drive batch OK\n");
    }

    /* 0xA9A8/A9DF alignment, 0xAA40/6E/9C far-string messages, 0x499E/49CC */
    {
        NWR16(0xa816, 0x2d00);
        mom_wr16(0x2d048, 0);
        mom_wr8(0x2d04a + 0x21, 3);           /* 'A' width = 3 */
        NWR8(0xcd00, 'A'); NWR8(0xcd01, 0);
        stub_a5f1_args[0] = 0;
        FUNC_0A9A8(10, 0, 0xcd00, 0);
        if (stub_a5f1_args[0] != 8) { printf("FAIL: A9A8 right\n"); fail = 1; }
        FUNC_0A9DF(10, 0, 0xcd00, 0);
        if (stub_a5f1_args[0] != 9) { printf("FAIL: A9DF center\n"); fail = 1; }

        NWR8(0xcd10, 'A'); NWR8(0xcd11, 0);
        FUNC_0AA40(7, 0, 0xcd10, (u16)(DS_BASE >> 4), 0x44);
        if (stub_a5f1_args[0] != 7 || stub_a5f1_args[2] != 0x9490 ||
            stub_a5f1_args[4] != 0x44 || NRD8(0x9490) != 'A') {
            printf("FAIL: AA40\n"); fail = 1;
        }
        FUNC_0AA6E(10, 0, 0xcd10, (u16)(DS_BASE >> 4), 0);
        if (stub_a5f1_args[0] != 8) { printf("FAIL: AA6E\n"); fail = 1; }
        FUNC_0AA9C(10, 0, 0xcd10, (u16)(DS_BASE >> 4), 0);
        if (stub_a5f1_args[0] != 9) { printf("FAIL: AA9C\n"); fail = 1; }

        mom_wr16(0x2d000 + 0xa, 0x1234);
        mom_wr16(0x2d000 + 0xe, 0x5678);
        FUNC_0499E(0x2d00);
        if (mom_rd16(0x2d000 + 0xe) != 0x1234) { printf("FAIL: 499E\n"); fail = 1; }
        mom_wr16(0x2d000 + 0xa, 0x9999);
        FUNC_049CC(0x2d00);
        if (mom_rd16(0x2d000 + 0xa) != 0x1234) { printf("FAIL: 49CC\n"); fail = 1; }
        printf("text align + word copy OK\n");
    }

    /* 0x1907C/1B9E3/1BA12 record field helpers + 0x514 find-next */
    {
        u16 rec_seg = 0x2d00;
        unsigned rb = (unsigned)rec_seg << 4;
        NWR16(0xa8a2, rec_seg);
        mom_wr16(rb + 0x26 * 1 + 6, 5);
        FUNC_1907C(1);
        if (mom_rd16(rb + 0x26 * 1 + 6) != 4) { printf("FAIL: 1907C\n"); fail = 1; }
        mom_wr16(rb + 0x26 * 2 + 8, 0xa);
        mom_wr16(rb + 0x26 * 2 + 0x12, 0x77);
        FUNC_1B9E3(2);
        if (mom_rd16(rb + 0x26 * 2 + 0x12) != 0) { printf("FAIL: 1B9E3\n"); fail = 1; }
        FUNC_1BA12(2);
        if (mom_rd16(rb + 0x26 * 2 + 0x12) != 1) { printf("FAIL: 1BA12\n"); fail = 1; }
        mom_wr16(rb + 0x26 * 3 + 8, 0xb);
        mom_wr16(rb + 0x26 * 3 + 0x12, 0x55);
        FUNC_1B9E3(3);
        if (mom_rd16(rb + 0x26 * 3 + 0x12) != 0x55) { printf("FAIL: 1B9E3 type\n"); fail = 1; }

        /* 0x514: temporary DTA around find-next */
        dos_set_dta_shim(0x21d1, 0xad00);
        dos_find_result = 0;
        if (FUNC_00514(0xce20) != 0 || dos_dta_off != 0xad00) {
            printf("FAIL: 514 ok\n"); fail = 1;
        }
        dos_find_result = 3;
        if (FUNC_00514(0xce20) != 3 || dos_dta_off != 0xad00) {
            printf("FAIL: 514 err\n"); fail = 1;
        }
        dos_find_result = 0;
        printf("record helpers + temp DTA OK\n");
    }

    /* 0x466A/6123/415F/1B0/1F3 batch */
    {
        u16 i;
        /* 466A: allocate and stamp the header */
        dos_alloc_paras_result = 0x2d00;
        if (FUNC_0466A(0x1f) != 0x2d00 ||
            mom_rd16(0x2d000) != 0x12fa || mom_rd16(0x2d002) != 0x4ecf ||
            mom_rd16(0x2d004) != 0x20 || mom_rd16(0x2d006) != 1) {
            printf("FAIL: 466A header\n"); fail = 1;
        }
        dos_alloc_paras_result = 0;
        if (FUNC_0466A(0x1f) != 0) { printf("FAIL: 466A fail\n"); fail = 1; }
        dos_alloc_paras_result = 0x2000;

        /* 6123: far-buffer write */
        {
            static u8 out[8];
            static const u8 msg[5] = { 'H', 'E', 'L', 'L', 'O' };
            for (i = 0; i < 5; ++i) mom_wr8(0x2d100 + i, msg[i]);
            for (i = 0; i < 8; ++i) out[i] = 0;
            dos_handle_set_writable(4, out, 8);
            NWR16(0xa5de, 4);
            if (FUNC_06123(0x100, 0x2d00, 5, 1) != 5 ||
                NRD16(0xa5dc) != 5 || out[0] != 'H' || out[4] != 'O' ||
                out[5] != 0) {
                printf("FAIL: 6123 write\n"); fail = 1;
            }
        }

        /* 415F: "X:\" + current directory */
        dos_current_drive = 2;
        for (i = 0; i < 8; ++i) NWR8((u16)(0xcd40 + i), 0);
        FUNC_0415F(0xcd40);
        if (NRD8(0xcd40) != 'C' || NRD8(0xcd41) != ':' ||
            NRD8(0xcd42) != '\\' || NRD8(0xcd43) != 'M' ||
            NRD8(0xcd44) != 'O' || NRD8(0xcd45) != 'M' ||
            NRD8(0xcd46) != 0) { printf("FAIL: 415F path\n"); fail = 1; }

        /* 1B0/1F3: save and restore the vectors */
        for (i = 0; i < 8; ++i) {
            dos_ivt[i][0] = (u16)(0x1000 + i);
            dos_ivt[i][1] = (u16)(0x2000 + i);
        }
        FUNC_001B0();
        if (NRD16(0x74) != 0x1000 || NRD16(0x76) != 0x2000 ||
            NRD16(0x7c) != 0x1005 || NRD16(0x82) != 0x2006 ||
            dos_ivt[0][0] != 0x1a7 || dos_ivt[0][1] != 0) {
            printf("FAIL: 1B0 save\n"); fail = 1;
        }
        NWR16(0x74, 0x3333); NWR16(0x76, 0x4444);
        FUNC_001F3();
        if (dos_ivt[0][0] != 0x3333 || dos_ivt[0][1] != 0x4444 ||
            dos_ivt[6][0] != 0x1006) { printf("FAIL: 1F3 restore\n"); fail = 1; }

        printf("DOS/IVT batch OK\n");
    }

    /* 0x1E00A: panel/mouse transition */
    {
        u16 rec_seg = 0x2d00;
        unsigned rb = (unsigned)rec_seg << 4;
        NWR16(0xa8a2, rec_seg);
        mom_wr16(rb + 0x26 * 2 + 0x12, 0);
        mom_wr16(rb + 0x26 * 5 + 0x12, 0);
        mom_wr16(rb + 0x26 * 6 + 0x12, 0);
        mom_wr16(rb + 0x26 * 8 + 0x12, 0);
        mom_wr16(rb + 0x26 * 2 + 8, 4);
        mom_wr16(rb + 0x26 * 5 + 8, 3);
        mom_wr16(rb + 0x26 * 6 + 8, 5);
        mom_wr16(rb + 0x26 * 7 + 8, 0xa);
        mom_wr16(rb + 0x26 * 7 + 0x12, 1);
        mom_wr16(rb + 0x26 * 8 + 8, 0xa);

        NWR16(0x4d20, 1);
        NWR16(0x4d22, 0xffff);
        NWR16(0x4394, 0x0030); NWR16(0x4396, 0x0040);
        NWR16(0x4390, 0);
        stub_1cf44_calls = 0;
        FUNC_1E00A(2, 0x10, 0x20);
        if (NRD16(0x4d22) != 2 || stub_1cf44_calls != 1 ||
            stub_1cf44_log[0][0] != 2 || stub_1cf44_log[0][1] != 1 ||
            NRD16(0x4394) != 0x0030 || NRD16(0x4396) != 0x0040) {
            printf("FAIL: 1E00A first\n"); fail = 1;
        }
        stub_1cf44_calls = 0;
        FUNC_1E00A(2, 0x10, 0x20);                 /* same panel: no calls */
        if (stub_1cf44_calls != 0) { printf("FAIL: 1E00A same\n"); fail = 1; }

        NWR16(0x4d22, 5);                         /* type 3 -> 5: old skipped */
        stub_1cf44_calls = 0;
        FUNC_1E00A(6, 0x10, 0x20);
        if (stub_1cf44_calls != 1 || stub_1cf44_log[0][0] != 6 ||
            stub_1cf44_log[0][1] != 1) { printf("FAIL: 1E00A 3->x\n"); fail = 1; }

        stub_1cf44_calls = 0;                     /* 5 -> 6: old released */
        FUNC_1E00A(7, 0x10, 0x20);
        if (stub_1cf44_calls != 2 || stub_1cf44_log[0][0] != 6 ||
            stub_1cf44_log[0][1] != 0 || stub_1cf44_log[1][0] != 7 ||
            stub_1cf44_log[1][1] != 1) {
            printf("FAIL: 1E00A release n=%u %u/%u %u/%u\n",
                   stub_1cf44_calls, stub_1cf44_log[0][0], stub_1cf44_log[0][1],
                   stub_1cf44_log[1][0], stub_1cf44_log[1][1]); fail = 1;
        }

        NWR16(0x4d22, 7);                         /* 0xa -> 0xa, field12 set */
        stub_1cf44_calls = 0;
        FUNC_1E00A(8, 0x10, 0x20);
        if (stub_1cf44_calls != 1 || stub_1cf44_log[0][0] != 8) {
            printf("FAIL: 1E00A 0xa\n"); fail = 1;
        }

        NWR16(0x4d22, 0xffff);                     /* alternate page path */
        NWR16(0x4d20, 0);
        stub_1cf44_calls = 0;
        FUNC_1E00A(2, 0x10, 0x20);
        if (stub_1cf44_calls != 1 || NRD16(0x4d22) != 0xffff ||
            stub_1cf44_log[0][0] != 2) { printf("FAIL: 1E00A alt\n"); fail = 1; }
        NWR16(0x4d20, 1);

        stub_1cf44_calls = 0;                     /* out of bounds: no-op */
        FUNC_1E00A(2, 0x140, 0);
        FUNC_1E00A(2, 0, 0xc8);
        if (stub_1cf44_calls != 0) { printf("FAIL: 1E00A bounds\n"); fail = 1; }
        printf("1E00A panel transition OK\n");
    }

    /* 0x129BA EMS page bump + 0x20762 dispatch query */
    {
        cs_wr16(0xc, 10); cs_wr16(0xe, 0x700);
        {
            u16 r = FUNC_129BA(0x2000);
            if (r != 0x6000 || cs_rd16(0xc) != 14 ||
                NRD16(0x40ef) != 13 || NRD16(0x40f3) != 14 ||
                NRD16(0x40f7) != 15 || NRD16(0x40fb) != 16) {
                printf("FAIL: 129BA r=%04x c=%u a=%u,%u,%u,%u\n", r,
                       cs_rd16(0xc), NRD16(0x40ef), NRD16(0x40f3),
                       NRD16(0x40f7), NRD16(0x40fb));
                fail = 1;
            }
        }
        memset(dispatch_cs, 0, sizeof(dispatch_cs));
        NWR16(0x4d7e, 0);
        if (FUNC_20762() != 0) { printf("FAIL: 20762 gate\n"); fail = 1; }
        NWR16(0x4d7e, 1); NWR16(0x4d84, 0xfffe);
        if (FUNC_20762() != 0) { printf("FAIL: 20762 -2\n"); fail = 1; }
        NWR16(0x4d84, 0); NWR16(0x4d80, 1);
        cs_wr16(0x126 + 4, 0x0100); cs_wr16(0x128 + 4, 0x2e00);
        mom_wr16(0x2e100, 0x00af); mom_wr16(0x2e102, 0xbeef);
        mom_wr16(0x2e104, 0xffff); mom_wr16(0x2e106, 0);
        if (FUNC_20762() != 0xbeef) { printf("FAIL: 20762 hit\n"); fail = 1; }
        printf("EMS bump + dispatch query OK\n");
    }

    /* 0x3FF3: disk-free query with INT 24h swap */
    {
        dos_ivt[0x24][0] = 0x1111; dos_ivt[0x24][1] = 0x2222;
        dos_disk_free_ax = 0x1234;
        if (FUNC_03FF3(0) != 0 || dos_disk_free_drive != 1 ||
            dos_ivt[0x24][0] != 0x1111 || dos_ivt[0x24][1] != 0x2222 ||
            NRD16(0x3cbe) != 0x1111 || NRD16(0x3cc0) != 0x2222) {
            printf("FAIL: 3FF3 ok\n"); fail = 1;
        }
        if (FUNC_03FF3(3) != 0 || dos_disk_free_drive != 1) {
            printf("FAIL: 3FF3 map\n"); fail = 1;
        }
        if (FUNC_03FF3(2) != 0 || dos_disk_free_drive != 2) {
            printf("FAIL: 3FF3 keep\n"); fail = 1;
        }
        dos_disk_free_ax = 0xffff;
        if (FUNC_03FF3(1) != 0xffff) { printf("FAIL: 3FF3 bad\n"); fail = 1; }
        printf("3FF3 disk free OK\n");
    }

    /* 0xA576 string trim + 0xAACA string message */
    {
        static const char in1[] = "  AB C  ";
        u16 i;
        for (i = 0; i < 9; ++i) NWR8((u16)(0xcd50 + i), (u8)in1[i]);
        FUNC_0A576(0xcd50);
        if (NRD8(0xcd50) != 'A' || NRD8(0xcd51) != 'B' ||
            NRD8(0xcd52) != ' ' || NRD8(0xcd53) != 'C' ||
            NRD8(0xcd54) != ' ' || NRD8(0xcd55) != 0) {
            printf("FAIL: A576 trim\n"); fail = 1;
        }
        NWR8(0xcd60, 'X'); NWR8(0xcd61, 'Y'); NWR8(0xcd62, 0);
        FUNC_0A576(0xcd60);
        if (NRD8(0xcd60) != 'X' || NRD8(0xcd61) != 'Y' || NRD8(0xcd62) != 0) {
            printf("FAIL: A576 keep\n"); fail = 1;
        }
        NWR8(0xcd70, ' '); NWR8(0xcd71, ' '); NWR8(0xcd72, 0);
        FUNC_0A576(0xcd70);
        if (NRD8(0xcd70) != 0) { printf("FAIL: A576 empty\n"); fail = 1; }

        NWR8(0xcd20, 'H'); NWR8(0xcd21, 'i'); NWR8(0xcd22, 0);
        FUNC_0AACA(1, 2, 0xcd20, (u16)(DS_BASE >> 4), 7, 8);
        if (stub_a5f1_args[0] != 1 || stub_a5f1_args[1] != 2 ||
            stub_a5f1_args[2] != 0x9490 || stub_a5f1_args[3] != 7 ||
            stub_a5f1_args[4] != 8 || NRD8(0x9490) != 'H') {
            printf("FAIL: AACA message\n"); fail = 1;
        }
        printf("string trim + message OK\n");
    }

    /* ---- batch: EMS page bumps, bitmap helpers, clip stack ---- */
    {
        /* 0x12EFA / 0xEC61: EMS page counter bump + map through 0x63FC */
        cs_wr16(0xf0, 0x10);
        NWR16(0x40ef, 0); NWR16(0x40f3, 0);
        NWR16(0x40f7, 0); NWR16(0x40fb, 0);
        if (FUNC_12EFA(0x1234, 0xc000) != 0 || cs_rd16(0xf0) != 0x14 ||
            NRD16(0x40ef) != 0x13 || NRD16(0x40f3) != 0x14 ||
            NRD16(0x40f7) != 0x15 || NRD16(0x40fb) != 0x16) {
            printf("FAIL: 12EFA\n"); fail = 1;
        }
        cs_wr16(0x2f8, 0x20); cs_wr16(0x2fa, 0x55);
        if (FUNC_0EC61(0xc123) != 0x123 || cs_rd16(0x2f8) != 0x23 ||
            NRD16(0x40ef) != 0x23) {
            printf("FAIL: EC61\n"); fail = 1;
        }

        /* 0xF3F8: bitmap descriptor init + pixel fill */
        if (FUNC_0F3F8(3, 2, 0x2b00, 0x5a) != 0x5a ||
            mom_rd16(0x2b000) != 3 || mom_rd16(0x2b002) != 2 ||
            mom_rd16(0x2b004) != 0xde0a || mom_rd16(0x2b006) != 0 ||
            mom_rd16(0x2b008) != 0 || mom_rd8(0x2b010) != 0x5a ||
            mom_rd8(0x2b015) != 0x5a) {
            printf("FAIL: F3F8\n"); fail = 1;
        }

        /* 0xF5BF: replace every non-zero pixel */
        FUNC_04759(0x2b00, 0, 4); FUNC_04759(0x2b00, 2, 1);
        mom_wr8(0x2b010, 0); mom_wr8(0x2b011, 1);
        mom_wr8(0x2b012, 0); mom_wr8(0x2b013, 2);
        FUNC_0F5BF(0x2b00, 7);
        if (mom_rd8(0x2b010) != 0 || mom_rd8(0x2b011) != 7 ||
            mom_rd8(0x2b012) != 0 || mom_rd8(0x2b013) != 7) {
            printf("FAIL: F5BF\n"); fail = 1;
        }

        /* 0x1144A: clear the pixels inside an inclusive byte range */
        FUNC_04759(0x2b00, 0, 4); FUNC_04759(0x2b00, 2, 1);
        mom_wr8(0x2b010, 1); mom_wr8(0x2b011, 5);
        mom_wr8(0x2b012, 9); mom_wr8(0x2b013, 3);
        FUNC_1144A(0x2b00, 3, 5);
        if (mom_rd8(0x2b010) != 1 || mom_rd8(0x2b011) != 0 ||
            mom_rd8(0x2b012) != 9 || mom_rd8(0x2b013) != 0) {
            printf("FAIL: 1144A\n"); fail = 1;
        }

        /* 0x11EEA: colour -> repeating 8-byte pattern */
        {
            static const u8 exp[8] = {0, 0, 1, 3, 6, 2, 7, 5};
            FUNC_04759(0x2b00, 0, 1); FUNC_04759(0x2b00, 2, 8);
            for (i = 0; i < 8; ++i) {
                mom_wr8(0x2b010 + i, 1);
                NWR8(0xcd00 + i, (u8)i);
            }
            FUNC_11EEA(0x2b00, 1, 0xcd00);
            for (i = 0; i < 8; ++i)
                if (mom_rd8(0x2b010 + i) != exp[i]) {
                    printf("FAIL: 11EEA %d got %02x want %02x\n", i,
                           mom_rd8(0x2b010 + i), exp[i]); fail = 1;
                }
        }

        /* 0xBB5F: push a rectangle onto the four parallel clip arrays */
        FUNC_04759(0x2b00, 0, 10); FUNC_04759(0x2b00, 2, 5);
        NWR16(0x431a, 0);
        FUNC_0BB5F(2, 3, 0x2b00);
        if (NRD16(0xa84a) != 2 || NRD16(0xa842) != 3 ||
            NRD16(0xa83a) != 11 || NRD16(0xa832) != 7 ||
            NRD16(0x431a) != 1) {
            printf("FAIL: BB5F %x %x %x %x %x\n", NRD16(0xa84a),
                   NRD16(0xa842), NRD16(0xa83a), NRD16(0xa832),
                   NRD16(0x431a)); fail = 1;
        }
        FUNC_0BB5F(0, 0, 0x2b00); FUNC_0BB5F(0, 0, 0x2b00);
        FUNC_0BB5F(0, 0, 0x2b00); FUNC_0BB5F(0, 0, 0x2b00);
        if (NRD16(0x431a) != 4) { printf("FAIL: BB5F cap\n"); fail = 1; }

        printf("EMS bumps + bitmap helpers + clip stack OK\n");
    }

    /* ---- batch: driver tables, panel redraw, resource table ---- */
    {
        /* 0x1F985 / 0x1FC11: alternate entries into the driver routines */
        u16 src = 0xce00;
        memset(dispatch_cs, 0, sizeof(dispatch_cs));
        NWR16(src + 0, 0xaaaa);
        NWR16(src + 2, 0x1234); NWR16(src + 4, 0x5678);
        NWR16(src + 6, 0x9abc); NWR16(src + 8, 0xdef0);
        NWR16(src + 0xa, 0x1357);
        FUNC_1F985(1, src, (u16)(DS_BASE >> 4));
        if (cs_rd16(0xe5c) != 1 ||
            cs_rd16(0xe54 + 2) != 0x1234 ||
            cs_rd16(0xe44 + 2) != 0x5678 ||
            cs_rd16(0xe48 + 2) != 0x9abc ||
            cs_rd16(0xe4c + 2) != 0xdef0 ||
            cs_rd16(0xe50 + 2) != 0x1357 ||
            cs_rd16(0xe58 + 2) != 0) {
            printf("FAIL: 1F985\n"); fail = 1;
        }
        cs_wr16(0xe58, 0); cs_wr16(0xe5a, 0);
        FUNC_1FC11();
        if (cs_rd16(0xe58) != 3 || cs_rd16(0xe5a) != 3) {
            printf("FAIL: 1FC11\n"); fail = 1;
        }

        /* 0x207FD / 0x2071A / 0x20799: driver queries through the 0x1F0xx
         * dispatch thunks */
        {
            u16 seg = 0x2e00, off = 0x20;
            unsigned p = ((unsigned)seg << 4) + off;
            memset(dispatch_cs, 0, sizeof(dispatch_cs));
            dispatch_cs[0x126 / 2 + 3 * 2]     = off;
            dispatch_cs[0x126 / 2 + 3 * 2 + 1] = seg;
            mom_wr16(p + 0,  0x00ae); mom_wr16(p + 2,  0x1111);
            mom_wr16(p + 4,  0x00b1); mom_wr16(p + 6,  0x2222);
            mom_wr16(p + 8,  0x007e); mom_wr16(p + 10, 0x3333);
            mom_wr16(p + 12, 0xffff); mom_wr16(p + 14, 0x0000);
            NWR16(0x4d7e, 1); NWR16(0x4d80, 3);
            NWR16(0x4d82, 3); NWR16(0x4d7c, 1);
            NWR16(0x4d84, 0); NWR16(0x4d90, 2);
            if (FUNC_207FD() != 0x1111 || FUNC_2071A(5) != 0x2222 ||
                FUNC_20799() != 0x3333) {
                printf("FAIL: 207xx dispatch\n"); fail = 1;
            }
            NWR16(0x4d7e, 0);
            if (FUNC_207FD() != 2 || FUNC_2071A(5) != 0 ||
                FUNC_20799() != 0) {
                printf("FAIL: 207xx inactive\n"); fail = 1;
            }
        }

        /* 0x1E27D / 0x1E2B7: redraw entries (both branches) */
        NWR16(0x4d1c, 0); FUNC_1E27D(); FUNC_1E2B7();
        NWR16(0x4d1c, 1); NWR16(0x4d2c, 3);
        FUNC_1E27D(); FUNC_1E2B7();

        /* 0x0BE05: four fresh far-pointer slots */
        NWR16(0x90, 0); NWR16(0xa2, 0); NWR16(0xa4, 0x1000);
        NWR16(0x9e, 0); NWR16(0xa0, 0);
        NWR16(0xa6, 0x000f); NWR16(0xa8, 0xffff);
        NWR16(0x5272, 0);
        ems_heap_base = 0; ems_heap_cur = 0; ems_heap_head = 0;
        FUNC_0BE05();
        if (NRD16(0x4318) != 1 ||
            NRD16(0xa82c) != 0 || NRD16(0xa82e) == 0 ||
            NRD16(0xa828) != 0 || NRD16(0xa82a) == 0 ||
            NRD16(0xa824) != 0 || NRD16(0xa826) == 0 ||
            NRD16(0xa820) != 0 || NRD16(0xa822) == 0) {
            printf("FAIL: BE05\n"); fail = 1;
        }

        /* 0x15DAB: read the directory table into the EMS block */
        NWR16(0x4d18, 0x1000); NWR16(0x4d1a, 2); NWR16(0x4d66, 1);
        NWR16(0x4d62, 0x7777);
        FUNC_02F79(0x4d6e, 0xce20);
        FUNC_02F79(0xce10, 0x40da);       /* "r" */
        dos_handle_set_buf(5, (const u8*)"\x01\x02\x03\x04\x05\x06\x07\x08", 8);
        {
            u16 r = FUNC_15DAB(0xce10);
            if (mom_rd8(0x10000) != 1 || mom_rd8(0x10007) != 8 ||
                NRD16(0x4d62) != 0 || r != NRD16(0x4d12)) {
                printf("FAIL: 15DAB\n"); fail = 1;
            }
        }

        /* 0x2D9CE: globals init + ten string copies */
        NWR16(0x87d4, 0); NWR16(0x87fe, 0); NWR16(0x8804, 0xffff);
        NWR16(0x897e, 0xffff); NWR16(0x8992, 0xffff);
        NWR8(0x88b6, 0); NWR8(0x88ca, 0);
        {   /* the source is a shared data string; pin it to "A" */
            u8 save0 = NRD8(0x2932), save1 = NRD8(0x2933);
            NWR8(0x2932, 'A'); NWR8(0x2933, 0);
            FUNC_2D9CE();
            NWR8(0x2932, save0); NWR8(0x2933, save1);
        }
        if (NRD16(0x87d4) != 1 || NRD16(0x87e8) != 0 ||
            NRD16(0x87fe) != 4 || NRD16(0x87f8) != 2 ||
            NRD16(0x8804) != 0 || NRD16(0x897e) != 0 ||
            NRD16(0x8992) != 0 ||
            NRD8(0x88b6) != 'A' || NRD8(0x88ca) != 'A') {
            printf("FAIL: 2D9CE\n"); fail = 1;
        }
        printf("driver/panel/resource entries OK\n");
    }

    /* ---- batch: file-size query + fatal error with a number ---- */
    {
        extern char stub_fatal_message[160];
        NWR16(0xad1a, 0x4321); NWR16(0xad1c, 0x8765);
        dos_find_result = 0;
        if (FUNC_04072(0xce20) != 0x87654321UL ||
            dos_find_pattern != 0xce20) {
            printf("FAIL: 4072 found %lx\n", (unsigned long)FUNC_04072(0xce20));
            fail = 1;
        }
        dos_find_result = 3;
        if (FUNC_04072(0xce20) != 0) { printf("FAIL: 4072 miss\n"); fail = 1; }

        FUNC_04391(12345);
        if (strcmp(stub_fatal_message, "12345") != 0) {
            printf("FAIL: 4391 message '%s'\n", stub_fatal_message); fail = 1;
        }
        printf("file size + fatal number OK\n");
    }

    /* ---- batch: bitmap header/palette/rect helpers ---- */
    {
        /* 0x12CD8: clone header, stamp descriptor, clear pixel words */
        FUNC_04759(0x2b00, 0, 5); FUNC_04759(0x2b00, 2, 3);
        mom_wr16(0x2c000, 0); mom_wr16(0x2c002, 0); mom_wr16(0x2c004, 0);
        mom_wr16(0x2c006, 0); mom_wr16(0x2c008, 0); mom_wr16(0x2c010, 0xffff);
        FUNC_12CD8(0x2b00, 0x2c00, 0x77);
        if (mom_rd16(0x2c000) != 5 || mom_rd16(0x2c002) != 3 ||
            mom_rd16(0x2c004) != 0xde0a || mom_rd16(0x2c006) != 0x77 ||
            mom_rd16(0x2c008) != 0 || mom_rd16(0x2c010) != 0) {
            printf("FAIL: 12CD8\n"); fail = 1;
        }

        /* 0x13527 / 0x135A9 / 0x1362F: palette rebuild + bitmap remap */
        NWR16(0xa7de, 0x2d00);
        NWR16(0xa7f0, 0x2e00);
        mom_wr8(0x2d000, 0); mom_wr8(0x2d001, 0); mom_wr8(0x2d002, 0);
        mom_wr8(0x2d003, 40); mom_wr8(0x2d004, 20); mom_wr8(0x2d005, 10);
        FUNC_04759(0x2b00, 0, 2); FUNC_04759(0x2b00, 2, 1);
        mom_wr8(0x2b010, 0); mom_wr8(0x2b011, 1);
        FUNC_13527(0x2b00, 0);
        if (mom_rd8(0x2e001) != 6 || mom_rd8(0x2b011) != 6 ||
            mom_rd8(0x2b010) != 0) {
            printf("FAIL: 13527\n"); fail = 1;
        }
        mom_wr8(0x2b010, 0); mom_wr8(0x2b011, 1);
        FUNC_135A9(0x2b00, 100);
        if (mom_rd8(0x2e001) != 97 || mom_rd8(0x2b011) != 97) {
            printf("FAIL: 135A9\n"); fail = 1;
        }
        mom_wr8(0x2b010, 0); mom_wr8(0x2b011, 1);
        FUNC_1362F(0x2b00, 100);
        if (mom_rd8(0x2b011) != 97) { printf("FAIL: 1362F\n"); fail = 1; }

        /* 0xF47D / 0xF51B: rectangle add / replace */
        FUNC_04759(0x2b00, 0, 4); FUNC_04759(0x2b00, 2, 4);
        mom_wr8(0x2b010, 10); mom_wr8(0x2b011, 20);
        FUNC_0F47D(0, 0, 0, 1, 0x2b00, 5);
        if (mom_rd8(0x2b010) != 15 || mom_rd8(0x2b011) != 25) {
            printf("FAIL: F47D\n"); fail = 1;
        }
        mom_wr8(0x2b010, 7); mom_wr8(0x2b011, 8);
        FUNC_0F51B(0, 0, 0, 1, 0x2b00, 7, 9);
        if (mom_rd8(0x2b010) != 9 || mom_rd8(0x2b011) != 8) {
            printf("FAIL: F51B\n"); fail = 1;
        }

        /* 0x115D8: clipped rectangle clear on a column-major bitmap */
        FUNC_04759(0x2b00, 0, 2); FUNC_04759(0x2b00, 2, 4);
        for (i = 0; i < 8; ++i) mom_wr8(0x2b010 + i, 0xff);
        FUNC_115D8(0, 0, 1, 1, 0x2b00);
        if (mom_rd8(0x2b010) != 0 || mom_rd8(0x2b011) != 0 ||
            mom_rd8(0x2b012) != 0xff || mom_rd8(0x2b013) != 0xff ||
            mom_rd8(0x2b014) != 0 || mom_rd8(0x2b015) != 0 ||
            mom_rd8(0x2b016) != 0xff || mom_rd8(0x2b017) != 0xff) {
            printf("FAIL: 115D8\n"); fail = 1;
        }
        /* fully outside: whole pixel area cleared */
        for (i = 0; i < 8; ++i) mom_wr8(0x2b010 + i, 0xff);
        FUNC_115D8(9, 0, 12, 1, 0x2b00);
        if (mom_rd8(0x2b010) != 0 || mom_rd8(0x2b017) != 0) {
            printf("FAIL: 115D8 outside\n"); fail = 1;
        }

        /* 0x120AA: bounding box */
        FUNC_04759(0x2b00, 0, 3); FUNC_04759(0x2b00, 2, 3);
        for (i = 0; i < 9; ++i) mom_wr8(0x2b010 + i, 0);
        mom_wr8(0x2b014, 1);              /* y=1,i=1 -> 0x10+1*3+1 */
        NWR16(0xbb30, 0); NWR16(0xbb32, 0);
        NWR16(0xbb34, 0); NWR16(0xbb36, 0);
        FUNC_120AA(0x2b00, 0xbb30, 0xbb32, 0xbb34, 0xbb36);
        if (NRD16(0xbb30) != 1 || NRD16(0xbb32) != 1 ||
            NRD16(0xbb34) != 1 || NRD16(0xbb36) != 1) {
            printf("FAIL: 120AA %x %x %x %x\n", NRD16(0xbb30), NRD16(0xbb32),
                   NRD16(0xbb34), NRD16(0xbb36)); fail = 1;
        }

        /* 0x11829: a zero percentage just re-initializes the bitmap */
        FUNC_04759(0x2b00, 0, 4); FUNC_04759(0x2b00, 2, 2);
        for (i = 0; i < 8; ++i) mom_wr8(0x2b010 + i, 0xff);
        FUNC_11829(0x2b00, 0, 50);
        if (mom_rd16(0x2b000) != 4 || mom_rd16(0x2b002) != 2 ||
            mom_rd16(0x2b004) != 0xde0a || mom_rd8(0x2b010) != 0 ||
            mom_rd8(0x2b017) != 0) {
            printf("FAIL: 11829 clear\n"); fail = 1;
        }

        /* 0x12D1C: literal RLE row */
        FUNC_04759(0x2b00, 0, 1); FUNC_04759(0x2b00, 2, 0x10);
        for (i = 0; i < 8; ++i) mom_wr8(0x2b010 + i, 0);
        NWR8(0x2c00, 0x00); NWR8(0x2c01, 0x06); NWR8(0x2c02, 0x04);
        NWR8(0x2c03, 0x00); NWR8(0x2c04, 0x11); NWR8(0x2c05, 0x22);
        NWR8(0x2c06, 0x33); NWR8(0x2c07, 0x44); NWR8(0x2c08, 0xff);
        FUNC_12D1C(0x2c00, (u16)(DS_BASE >> 4), 0x2b00);
        if (mom_rd8(0x2b010) != 0x11 || mom_rd8(0x2b011) != 0x22 ||
            mom_rd8(0x2b012) != 0x33 || mom_rd8(0x2b013) != 0x44) {
            printf("FAIL: 12D1C %02x %02x %02x %02x\n", mom_rd8(0x2b010),
                   mom_rd8(0x2b011), mom_rd8(0x2b012), mom_rd8(0x2b013)); fail = 1;
        }

        printf("bitmap batch OK\n");
    }

    /* ---- batch: panel geometry, resource table, EMS heap list ---- */
    {
        /* 0x15F63 / 0x15FB0: panel width/height */
        NWR16(0xa8a2, 0); NWR16(0xa8a4, 0x2c00); NWR16(0xa898, 1);
        mom_wr16(0x2c000, 2); mom_wr16(0x2c002, 3);
        mom_wr16(0x2c004, 12); mom_wr16(0x2c006, 8);
        if (FUNC_15F63(0) != 11 || FUNC_15FB0(0) != 6 ||
            FUNC_15F63(1) != 0 || FUNC_15FB0(0xffff) != 0) {
            printf("FAIL: 15F63/15FB0 %x %x\n", FUNC_15F63(0), FUNC_15FB0(0));
            fail = 1;
        }

        /* 0x15EA0: mouse region hit test */
        NWR16(0x4394, 5); NWR16(0x4396, 6);
        NWR16(0xa868, 0x2c80); NWR16(0x4d6a, 1);
        NWR16(0x2c80, 7); NWR16(0x2c82, 1);
        NWR16(0x2c84, 2); NWR16(0x2c86, 10);
        NWR16(0x2c88, 20);
        stub_21ca0_calls = 0; stub_21ca0_arg = 0;
        if (FUNC_15EA0() != 0 || stub_21ca0_calls != 1 || stub_21ca0_arg != 7) {
            printf("FAIL: 15EA0 hit\n"); fail = 1;
        }
        NWR16(0x4394, 50);
        if (FUNC_15EA0() != 1 || stub_21ca0_calls != 1) {
            printf("FAIL: 15EA0 miss\n"); fail = 1;
        }

        /* 0x14CE7: append a directory entry */
        NWR16(0x4d18, 0x1000); NWR16(0x4d12, 0); NWR16(0x4d1a, 2);
        FUNC_14CE7(0x1234, 5, 9);
        if (mom_rd16(0x10000) != 0x1234 || mom_rd8(0x10004) != 5 ||
            mom_rd8(0x10006) != 9 || NRD16(0x4d12) != 2) {
            printf("FAIL: 14CE7\n"); fail = 1;
        }

        /* 0x212D1 / 0x212C5: block list key rewrite + exchange */
        mom_wr16(0x2c000, 8); mom_wr16(0x2c002, 0x1111);
        mom_wr16(0x2c004, 0x2222);
        mom_wr16(0x2c008, 0x10); mom_wr16(0x2c00c, 0x2222);
        mom_wr16(0x2c010, 0);
        if (FUNC_212D1(0x2c00, 0, 0x3333, 0x2222, 0) != 8 ||
            mom_rd16(0x2c004) != 0x3333 || mom_rd16(0x2c00c) != 0x3333) {
            printf("FAIL: 212D1 bx=%x k1=%x k2=%x\n",
                   FUNC_212D1(0x2c00, 0, 0x3333, 0x2222, 0),
                   mom_rd16(0x2c004), mom_rd16(0x2c00c)); fail = 1;
        }
        mom_wr16(0x2c00a, 0x1111);
        if (FUNC_212C5(0x2c00, 0, 0x4444, 0x3333, 0xabcd) != 0x1111 ||
            mom_rd16(0x2c00a) != 0xabcd || mom_rd16(0x2c004) != 0x4444 ||
            mom_rd16(0x2c00c) != 0x4444) {
            printf("FAIL: 212C5 ret=%x w=%x k=%x\n",
                   FUNC_212C5(0x2c00, 0, 0x4444, 0x3333, 0xabcd),
                   mom_rd16(0x2c002), mom_rd16(0x2c004)); fail = 1;
        }

        /* 0x49FA: arena header initialization */
        mom_wr16(0x2c000, 0); mom_wr16(0x2c008, 5);
        if (FUNC_049FA(0x2c00, 3) != 0x2c02 ||
            mom_rd16(0x2c00a) != 5 || mom_rd16(0x2c014) != 0x12fa ||
            mom_rd16(0x2c016) != 0x4ecf || mom_rd16(0x2c018) != 3 ||
            mom_rd16(0x2c01a) != 1 || mom_rd16(0x2c01e) != 1) {
            printf("FAIL: 49FA\n"); fail = 1;
        }

        printf("panel/resource/EMS batch OK\n");
    }

    /* ---- batch: text output, FILE helpers, temp names, wrappers ---- */
    {
        /* 0x4585: text-mode string write */
        NWR16(0xce30, 0x6948);             /* "Hi" */
        NWR16(0xce32, 0);
        FUNC_04585(0, 0, 0x0f, 0, 0xce30, (u16)(DS_BASE >> 4));
        if (mom_vram()[0x8000] != 'H' || mom_vram()[0x8001] != 0x0f ||
            mom_vram()[0x8002] != 'i' || mom_vram()[0x8003] != 0x0f) {
            printf("FAIL: 4585\n"); fail = 1;
        }

        /* 0x228B: character count of a FILE buffer */
        NWR16(0xbb40, 5); NWR16(0xbb42, 0);
        NWR16(0xbb44, 0); NWR16(0xbb46, 0);
        NWR16(0xbb48, 0); NWR16(0xbb4a, 0xbb60);
        NWR8(0xbb60, 'a'); NWR8(0xbb61, 'b');
        NWR8(0xbb62, 0x0a); NWR8(0xbb63, 'c'); NWR8(0xbb64, 'd');
        if (FUNC_0228B(0xbb40) != 6) {
            printf("FAIL: 228B %x\n", FUNC_0228B(0xbb40)); fail = 1;
        }

        /* 0x2C3F: freopen resets the FILE and attaches the buffer */
        NWR16(0xbb80, 0); NWR16(0xbb82, 0);
        NWR16(0xbb86, 0); NWR16(0xbb88, 0);
        NWR16(0xbb8a, 0); NWR16(0xbb8e, 0xbb80);
        if (FUNC_02C3F(0xbb80, 0, 2, 0) != 0 ||
            NRD16(0xbb88) != 0xbb85 || NRD16(0xbb8a) != 0xbb85) {
            printf("FAIL: 2C3F bare\n"); fail = 1;
        }
        if (FUNC_02C3F(0xbb80, 0xbc00, 0, 0x123) != 0 ||
            NRD16(0xbb88) != 0xbc00 || NRD16(0xbb8a) != 0xbc00 ||
            NRD16(0xbb86) != 0x123 || NRD16(0x507e) != 0x31b1) {
            printf("FAIL: 2C3F buffer\n"); fail = 1;
        }

        /* 0x40DA: DTA date/time words */
        NWR16(0xad16, 0x1234); NWR16(0xad18, 0x5678);
        dos_find_result = 0;
        if (FUNC_040DA(0xce20) != 0x56781234UL) {
            printf("FAIL: 40DA\n"); fail = 1;
        }

        /* wrapper argument shuffles (valid empty names, no resource table) */
        {
            u16 saved_f0 = NRD16(0xa5f0), saved_n = NRD16(0x4102);
            int j;
            NWR16(0xa5f0, 0); NWR16(0x4102, 0);
            for (j = 0; j < 7; ++j) {
                NWR8(0xc600 + j * 0x10, 'A');
                NWR8(0xc601 + j * 0x10, 0);
            }
            stub_6a80_calls = 0;
            FUNC_06A35(0xc600, 0xc610, 0xc620, 0xc630, 0xc640, 0xc650, 0xc660);
            if (stub_6a80_args[0] != 0xc600 || stub_6a80_args[1] != 0xc610 ||
                stub_6a80_args[2] != 0 || stub_6a80_args[3] != 0xc620 ||
                stub_6a80_args[4] != 0xc630 || stub_6a80_args[5] != 0xc640 ||
                stub_6a80_args[6] != 0xc650 || stub_6a80_args[7] != 0xc660) {
                printf("FAIL: 6A35\n"); fail = 1;
            }
            FUNC_06A5A(0xc600, 0xc610, 0xc620, 0xc630, 0xc640, 0xc650, 0xc660);
            if (stub_6a80_args[2] != 1) { printf("FAIL: 6A5A\n"); fail = 1; }
            NWR16(0xa5f0, saved_f0); NWR16(0x4102, saved_n);
        }
        /* the real 0x11711 core needs a valid bitmap: 2x2 at segment 0x2800 */
        {
            int j;
            mom_wr16(0x28000, 2); mom_wr16(0x28002, 2);
            for (j = 0; j < 4; ++j) mom_wr8(0x28010 + j, (u8)(j + 1));
            NWR16(0xa7de, 0x2d00);          /* RGB table */
            for (j = 0; j < 0x100; ++j) NWR8(0xca00 + j, (u8)j);
        }
        FUNC_116BE(0x2800, 0xca00, 0x33);
        if (stub_11711_args[0] != 0x2800 || stub_11711_args[1] != 0xca00 ||
            stub_11711_args[2] != 0x33 || stub_11711_args[3] != 0 ||
            stub_11711_args[4] != 0x32) {
            printf("FAIL: 116BE\n"); fail = 1;
        }
        FUNC_116DE(0x2800, 0xca00, 0x33, 1, 100);
        if (stub_11711_args[3] != 1 || stub_11711_args[4] != 0x32) {
            printf("FAIL: 116DE %x %x\n", stub_11711_args[3], stub_11711_args[4]); fail = 1;
        }
        FUNC_1A027(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11);
        if (stub_1a058_args[0] != 1 || stub_1a058_args[8] != 9 ||
            stub_1a058_args[9] != 0 || stub_1a058_args[10] != 10 ||
            stub_1a058_args[11] != 11) {
            printf("FAIL: 1A027\n"); fail = 1;
        }

        printf("text/FILE/wrapper batch OK\n");
    }

    /* ---- batch: exit/message paths and the 0x1e16 probe ---- */
    {
        FUNC_0019E(0x1234);
        if (exit_status_recorded != 0x1234) {
            printf("FAIL: 19E status %x\n", exit_status_recorded); fail = 1;
        }
        stub_56c_calls = 0;
        FUNC_002AD();
        if (stub_56c_calls != 1 || stub_56c_args[0] != 1 ||
            stub_56c_args[1] != 0 || stub_56c_args[2] != 3) {
            printf("FAIL: 2AD callback\n"); fail = 1;
        }
        /* 0x1e16: out-of-range fd goes through the error path (returns 0) */
        NWR16(0x51ca, 10);
        if (FUNC_01E16(20) != 0) { printf("FAIL: 1E16 range\n"); fail = 1; }
        /* a handle flagged 0x200 reports EOF */
        NWR16((u16)(0x51cc + 2 * 2), 0x0200);
        if (FUNC_01E16(2) != 1) { printf("FAIL: 1E16 flag\n"); fail = 1; }
        NWR16((u16)(0x51cc + 2 * 2), 0);
        if (FUNC_01E16(2) != 0) { printf("FAIL: 1E16 plain\n"); fail = 1; }
        printf("exit/message/1E16 batch OK\n");
    }

    /* ---- batch: arena block management + EMS page map ---- */
    {
        u16 es = 0x2c00, oldseg = 0x2d00, newseg = 0x2d80;
        unsigned base = (unsigned)es << 4;
        u16 i;

        /* 0x0e2a1: map two EMS pages and adjust SI */
        cs_wr16(4, 0x40);
        cs_wr16(6, 0x1234);
        ems_mapped[0] = ems_mapped[1] = 0; ems_mapped_handle = 0;
        i = FUNC_0E2A1(0x8000);
        if (i != 0x4000 || cs_rd16(4) != 0x41 ||
            ems_mapped[0] != 0x41 || ems_mapped[1] != 0x42 ||
            ems_mapped_handle != 0x1234) {
            printf("FAIL: E2A1 si=%x p0=%x p1=%x h=%x\n",
                   i, ems_mapped[0], ems_mapped[1], ems_mapped_handle);
            fail = 1;
        }

        /* 0x21256: move 8 words from ES:[0x10] to DS:0xb0 */
        NWR16(0xb0, newseg);
        mom_wr16(base + 8, 0x000f);       /* size 15 -> 8 words */
        mom_wr16(base + 0x10, oldseg);
        mom_wr8(base + 0x20, 0xcd);       /* skip stub relocation */
        for (i = 0; i < 8; ++i)
            mom_wr16(((unsigned)oldseg << 4) + 2 * i, (u16)(0x1000 + i));
        FUNC_21256(es, 0);
        if (mom_rd16(base + 0x10) != newseg ||
            mom_rd16(((unsigned)newseg << 4) - 2) != es ||
            mom_rd16(((unsigned)newseg << 4)) != 0x1000 ||
            mom_rd16(((unsigned)newseg << 4) + 14) != 0x1007) {
            printf("FAIL: 21256 seg=%x e=%x last=%x\n",
                   mom_rd16(base + 0x10), NRD16(0xe),
                   mom_rd16(((unsigned)newseg << 4) + 14)); fail = 1;
        }

        /* 0x21223: exchange the list entry and rebuild two stubs.
         * The arena list is held at ES:0x100 (BP) so it does not overlap
         * the 0x20-byte block header. */
        mom_wr16(base + 0x100, 8);        /* size 8 -> next node at +8 */
        mom_wr16(base + 0x102, 0xabcd);
        mom_wr16(base + 0x104, 0x5678);   /* key = ES:[0x10] */
        mom_wr16(base + 0x108, 0);        /* end of list */
        mom_wr16(base + 0x10, 0x5678);
        mom_wr16(base + 0xc, 2);
        mom_wr8(base + 0x20, 0);
        mom_wr16(base + 0x21, 0x1111);    /* stub 0 old offset */
        mom_wr16(base + 0x26, 0x2222);    /* stub 1 old offset */
        NWR16(0xa0, 0xbeef);
        FUNC_21223(es, 0x100);
        if (mom_rd16(base + 2) != 0xabcd || mom_rd16(base + 0x104) != es ||
            mom_rd16(base + 0x20) != 0xbeef ||
            mom_rd16(base + 0x22) != 0x1111 || mom_rd8(base + 0x24) != 0 ||
            mom_rd16(base + 0x25) != 0xbeef ||
            mom_rd16(base + 0x27) != 0x2222 || mom_rd8(base + 0x29) != 0) {
            printf("FAIL: 21223 hdr=%x key=%x w=%x %x %x\n",
                   mom_rd16(base + 2), mom_rd16(base + 0x104),
                   mom_rd16(base + 0x20), mom_rd16(base + 0x22),
                   mom_rd16(base + 0x27)); fail = 1;
        }

        /* 0x211e4: restore the stubs (exchange [2] with the list node) */
        mom_wr16(base + 0x100, 8);
        mom_wr16(base + 0x102, 0x3333);
        mom_wr16(base + 0x104, es);       /* key = DX = ES */
        mom_wr16(base + 0x108, 0);
        mom_wr16(base + 0xc, 2);
        mom_wr16(base + 0x10, 0x2222);
        mom_wr8(base + 0x20, 0);
        FUNC_211E4(es, 0x100);
        if (mom_rd16(base + 2) != 0x3333 || mom_rd16(base + 0x102) != 0xabcd ||
            mom_rd16(base + 0x104) != 0x2222 ||
            mom_rd8(base + 0x20) != 0xea ||
            mom_rd16(base + 0x21) != 0x1111 ||
            mom_rd16(base + 0x23) != 0x2222) {
            printf("FAIL: 211E4 hdr=%x node=%x key=%x op=%x\n",
                   mom_rd16(base + 2), mom_rd16(base + 0x102),
                   mom_rd16(base + 0x104), mom_rd8(base + 0x20)); fail = 1;
        }

        /* 0x21191: identity 0x4c8 dispatches through DS:0x10, clears +0x10 */
        mom_wr16(base + 0x18, 0x4c8);
        mom_wr16(base + 0x10, 0x9999);
        mom_wr8(base + 0x20, 0xcd);       /* 0x21223 returns immediately */
        NWR16(0x10, 0x4444);
        near_call_count = 0;
        FUNC_21191(es, 0x100);
        if (mom_rd16(base + 0x10) != 0 || near_call_count != 1 ||
            near_call_log[0] != 0x4444) {
            printf("FAIL: 21191 tgt=%x n=%u\n", near_call_log[0], near_call_count);
            fail = 1;
        }

        /* 0x20cb2: exchange INT vector [0xa1] with DS:2/DS:4, handle 0xb8 */
        NWR8(0xa1, 0x1c);
        NWR16(2, 0x1111); NWR16(4, 0x2222);
        dos_ivt[0x1c][0] = 0x3333; dos_ivt[0x1c][1] = 0x4444;
        NWR16(0xb8, 0);
        FUNC_20CB2();
        if (dos_ivt[0x1c][0] != 0x1111 || dos_ivt[0x1c][1] != 0x2222 ||
            NRD16(2) != 0x3333 || NRD16(4) != 0x4444 || NRD16(0xb8) != 5) {
            printf("FAIL: 20CB2 open ivt=%x:%x h=%x\n", dos_ivt[0x1c][1],
                   dos_ivt[0x1c][0], NRD16(0xb8)); fail = 1;
        }
        FUNC_20CB2();                    /* now closes the handle */
        if (NRD16(0xb8) != 0 || dos_ivt[0x1c][0] != 0x3333 ||
            NRD16(2) != 0x1111) {
            printf("FAIL: 20CB2 close h=%x\n", NRD16(0xb8)); fail = 1;
        }

        /* 0x20d05: calls the near handlers at DS:0x14 / DS:0x12 */
        NWR16(0xb8, 0);
        NWR16(0x14, 0xaaaa); NWR16(0x12, 0xbbbb);
        near_call_count = 0;
        FUNC_20D05();
        if (near_call_count != 2 || near_call_log[0] != 0xaaaa ||
            near_call_log[1] != 0xbbbb) {
            printf("FAIL: 20D05\n"); fail = 1;
        }

        /* 0x210cc: grow path advances DS:0xbc and reclaims the next block */
        {
            u16 blk2 = 0x2e00;
            unsigned b2 = (unsigned)blk2 << 4;
            NWR16(0xb0, 0);
            NWR16(0xb6, 0x200);
            NWR16(0xa8, 0xffff);
            NWR16(0xa0, es);
            NWR16(0xbc, blk2);
            NWR16(0xba, 0);
            mom_wr16(base + 8, 0); mom_wr16(base + 0xa, 0);   /* dx = 1 */
            mom_wr16(b2 + 0x1c, 0);
            mom_wr16(b2 + 0x10, 0);
            mom_wr16(b2 + 8, 0);
            mom_wr8(b2 + 0x1b, 0);
            mom_wr8(b2 + 0x20, 0xcd);
            mom_wr16(b2 + 0x18, 0x1234);
            FUNC_210CC(es, 0x100);
            if (mom_rd16(base + 0x10) != 0 || mom_rd16(b2 + 0x10) != 0 ||
                NRD16(0xba) != 1 || NRD16(0xbc) != 0) {
                printf("FAIL: 210CC es10=%x b2=%x bc=%x ba=%x\n",
                       mom_rd16(base + 0x10), mom_rd16(b2 + 0x10),
                       NRD16(0xbc), NRD16(0xba)); fail = 1;
            }
        }

        /* 0x21405: release path.  Set up a block that 0x21116 can process
         * without looping: the current block has no successor. */
        {
            u16 id = 0x77;
            NWR16(0xa0, es);
            NWR16(0xb0, 0);
            NWR16(0xb6, 0x100);
            NWR16(0xa8, 0);
            NWR16(0xbc, es);
            mom_wr16(base + 0, es);           /* block id */
            mom_wr16(base + 8, 0); mom_wr16(base + 0xa, 0);
            mom_wr16(base + 0xc, 0);
            mom_wr16(base + 0x10, 0);
            NWR16(0x16, 0x5555);
            NWR16(0x18, 0x7777);
            mom_wr8(base + 0x1a, 8);
            mom_wr8(base + 0x1b, 0);
            mom_wr8(base + 0x20, 0xcd);
            mom_wr16(base + 0x1c, 0);
            mom_wr16(base + 0x18, 0x1234);
            near_call_count = 0;
            arena_callback_carry = 0;
            driver_call_ax = driver_call_bx = 0;
            driver_call_entered[0] = driver_call_entered[1] = 0;
            i = FUNC_21405(id, es, 0x100);
            if (i != 0 || driver_call_ax != 8 || driver_call_bx != id ||
                driver_call_entered[0] != 0x7777 ||
                driver_call_entered[1] != 0x5555 ||
                near_call_count != 1 || near_call_log[0] != 0x1234 ||
                mom_rd8(base + 0x1a) != 0) {
                printf("FAIL: 21405 ret=%x ax=%x bx=%x call=%x:%x near=%x\n",
                       i, driver_call_ax, driver_call_bx,
                       driver_call_entered[0], driver_call_entered[1],
                       near_call_log[0]); fail = 1;
            }
        }
        printf("arena/EMS batch OK\n");
    }

    /* ---- batch: mouse mode switch, EMS probe, arena relink ---- */
    {
        u16 r;

        FUNC_1B8B1(0);
        if (NRD16(0x4d20) != 0 || NRD16(0xa890) != 0x64 ||
            NRD16(0xa892) != 0x9e || FUNC_1452C() != 0x9e ||
            FUNC_14537() != 0x64 || NRD16(0x4392) != 1 ||
            NRD16(0x4d22) != 0xffff || NRD16(0x4d44) != 0 ||
            NRD16(0xa898) != 1) {
            printf("FAIL: 1B8B1 mode0 4d20=%x pos=%x,%x\n",
                   NRD16(0x4d20), FUNC_1452C(), FUNC_14537()); fail = 1;
        }
        FUNC_1B8B1(1);                   /* mouse init -> 0xffff */
        if (NRD16(0x4d20) != 1) {
            printf("FAIL: 1B8B1 mode1 %x\n", NRD16(0x4d20)); fail = 1;
        }

        /* 0x6178: EMS probe.  The host open/ioctl shims supply the
         * block-device attribute and a non-zero AL from 4407h. */
        dos_ioctl_error = 0; dos_ioctl_dx = 0x80;
        dos_ioctl_shim_result = 1;
        ems_version = 0x40; ems_status_error = 0;
        ems_page_frame_seg = 0xe000; NWR16(0x40e4, 0);
        r = FUNC_06178();
        if (r != 0xffff || NRD16(0x40e4) != 0xe000) {
            printf("FAIL: 6178 ok r=%x seg=%x\n", r, NRD16(0x40e4));
            fail = 1;
        }
        ems_version = 0x30;
        if (FUNC_06178() != 0) { printf("FAIL: 6178 version\n"); fail = 1; }
        ems_version = 0x40; ems_status_error = 1;
        if (FUNC_06178() != 0) { printf("FAIL: 6178 ems error\n"); fail = 1; }
        ems_status_error = 0; dos_ioctl_dx = 0;
        if (FUNC_06178() != 0) { printf("FAIL: 6178 not block\n"); fail = 1; }

        /* 0x2136d: pass 1 marks the matching block */
        {
            u16 sseg = 0x2c00, blk = 0x3000;
            unsigned sb = (unsigned)sseg << 4, bb = (unsigned)blk << 4;
            NWR16(0xa0, 0x1234); NWR16(0xb4, 0x8000);
            mom_wr16(sb + 0x100, 8);      /* even size -> next at +8 */
            mom_wr16(sb + 0x102, 0);      /* node field must be zero */
            mom_wr16(sb + 0x104, blk);
            mom_wr16(sb + 0x108, 0);
            mom_wr16(bb + 0x00, 0x1234);
            mom_wr16(bb + 0x02, 0xdead);
            r = FUNC_2136D(sseg, 0x100, 0x200);
            if (r != 0x1234 || mom_rd16(bb + 0x02) != 0) {
                printf("FAIL: 2136D r=%x mark=%x\n", r, mom_rd16(bb + 0x02));
                fail = 1;
            }
        }
        /* 0x1b3c: heap split helper */
        NWR16(0x5276, 0xbb00);
        NWR16(0xbb00, 5);
        r = FUNC_01B3C(0xbb00, 0x10, 0x20);   /* special block, room */
        if (r != 0xbb04 || NRD16(0xbb00) != 0x11) {
            printf("FAIL: 1B3C special r=%x size=%x\n", r, NRD16(0xbb00));
            fail = 1;
        }
        r = FUNC_01B3C(0xbb00, 0x20, 0x20);   /* dx+8 exceeds the limit */
        if (r != 0xbb04) { printf("FAIL: 1B3C limit\n"); fail = 1; }
        NWR16(0x5276, 0x7777);
        NWR16(0xbb20, 0x100);
        NWR16(0xbc20, 1);                    /* stops the coalesce */
        r = FUNC_01B3C(0xbb20, 0x10, 0x18);   /* split: dx = cx = 0x18 */
        if (r != 0xbb24 || NRD16(0xbb20) != 0x100 ||
            NRD16(0xbb30) != 8 || NRD16(0xbb3a) != 0xbb20) {
            printf("FAIL: 1B3C split r=%x b=%x d=%x s=%x\n", r,
                   NRD16(0xbb20), NRD16(0xbb30), NRD16(0xbb3a)); fail = 1;
        }

        printf("mouse/EMS/arena-relink batch OK\n");
    }

    /* ---- batch: 0xc638 palette fade, 0xcb05 palette run, 0x1dc4 ---- */
    {
        /* 0xc638 with 50% and no deltas: DAC gets half of each dirty
         * entry, the dirty table is cleared. */
        u16 pal = 0x2e00;
        NWR16(0xa7de, pal);
        /* the fade loop starts at dirty index 3 / colour 1 */
        mom_wr8(((unsigned)pal << 4) + 3, 0x40);
        mom_wr8(((unsigned)pal << 4) + 4, 0x20);
        mom_wr8(((unsigned)pal << 4) + 5, 0x10);
        mom_wr8(((unsigned)pal << 4) + 0x303, 1);
        cs_wr8(8, 0); cs_wr8(0xa, 0); cs_wr8(0xc, 0);
        FUNC_0C638(50, 0, 0, 0);
        if (mom_rd8(((unsigned)pal << 4) + 0x303) != 0) {
            printf("FAIL: C638 dirty\n"); fail = 1;
        }
        if (((mom_vga_palette[1] >> 16) & 0xff) != ((0x20 * 255u) / 63u) ||
            ((mom_vga_palette[1] >> 8) & 0xff) != ((0x10 * 255u) / 63u)) {
            printf("FAIL: C638 dac %x\n", (unsigned)mom_vga_palette[1]); fail = 1;
        }

        /* 0xcb05: descriptor at 0x2e40, source +0x30, palette at 0x2e00 */
        {
            u16 d = 0x2e40, pb = 0x2e00;
            mom_wr8(((unsigned)d << 4) + 0xa, 0);
            mom_wr16(((unsigned)d << 4) + 0xe, 0x20);   /* sub-record ptr */
            mom_wr16(((unsigned)d << 4) + 0x20, 0x30);  /* src offset */
            mom_wr16(((unsigned)d << 4) + 0x22, 5);     /* dest index */
            mom_wr16(((unsigned)d << 4) + 0x24, 2);     /* count */
            mom_wr8(((unsigned)d << 4) + 0x30, 0x11);
            mom_wr8(((unsigned)d << 4) + 0x31, 0x22);
            mom_wr8(((unsigned)d << 4) + 0x32, 0x33);
            mom_wr8(((unsigned)d << 4) + 0x33, 0x44);
            mom_wr8(((unsigned)d << 4) + 0x34, 0x55);
            mom_wr8(((unsigned)d << 4) + 0x35, 0x66);
            NWR16(0xa7de, pb);
            FUNC_0CB05(d, 0);
            if (mom_rd8(((unsigned)pb << 4) + 15) != 0x11 ||
                mom_rd8(((unsigned)pb << 4) + 16) != 0x22 ||
                mom_rd8(((unsigned)pb << 4) + 17) != 0x33 ||
                mom_rd8(((unsigned)pb << 4) + 18) != 0x44 ||
                mom_rd8(((unsigned)pb << 4) + 0x305) != 1 ||
                mom_rd8(((unsigned)pb << 4) + 0x306) != 1) {
                printf("FAIL: CB05\n"); fail = 1;
            }
        }

        /* 0x1dc4: no open slots -> 0 */
        NWR16(0x51ca, 6);
        NWR8(0x50da + 4, 0xff);
        if (FUNC_01DC4() != 0) { printf("FAIL: 1DC4\n"); fail = 1; }

        /* 0x2095d: parse "MOMTEST=A12" with base 10 for letter 'A' */
        {
            const char *name = "MOMTEST", *val = "MOMTEST=A12";
            const char *digits = "0123456789";
            int j;
            for (j = 0; name[j]; ++j) NWR8((u16)(0x4dbb + j), (u8)name[j]);
            NWR8((u16)(0x4dbb + j), 0);
            for (j = 0; val[j]; ++j) NWR8((u16)(0x2f20 + j), (u8)val[j]);
            NWR8((u16)(0x2f20 + j), 0);
            NWR16(0x2f10, 0x2f20);
            NWR16(0x2f12, 0);
            NWR16(0x5288, 0x2f10);
            NWR8(0x4d92, 'A'); NWR8(0x4d93, 'B');
            NWR8(0x4d94, 'C'); NWR8(0x4d95, 'D');
            NWR16(0x4d98, 10); NWR16(0x4d9a, 10);
            NWR16(0x4d9c, 10); NWR16(0x4d9e, 10);
            NWR16(0x4da0, 0x2f00); NWR16(0x4da2, 0x2f02);
            NWR16(0x4da4, 0x2f04); NWR16(0x4da6, 0x2f06);
            for (j = 0; j < 10; ++j) NWR8((u16)(0x4dc3 + j), (u8)digits[j]);
            for (j = 0; j < 10; ++j) NWR8((u16)(0x4f7d + '0' + j), 2); /* ctype: digit */
            NWR16(0xa8c0, 2);
            NWR16(0x2f00, 0xffff);
            if (FUNC_2095D() != 2 || NRD16(0x2f00) != 12) {
                printf("FAIL: 2095D r=%u v=%u\n", FUNC_2095D(), NRD16(0x2f00));
                fail = 1;
            }
        }
    }

    /* ---- overlay self-contained batch (overlay.c) ---- */
    {
        int before = fail;
        static const u16 cleared_bytes[10] = {
            0x63b4, 0x6406, 0x6482, 0x6497, 0x64ac,
            0x6458, 0x646d, 0x6362, 0x61e2, 0x62fb
        };
        static const u16 struct_fields[18] = {
            0x02, 0x08, 0x0e, 0x10, 0x18, 0x1e, 0x24, 0x2c, 0x32,
            0x38, 0x3e, 0x44, 0x4c, 0x50, 0x54, 0x58, 0x5c, 0x60
        };

        /* empty bodies and the DS:0x352e flag setter */
        OVR_046F8(); OVR_046FD(); OVR_0EC85(); OVR_1814B();
        NWR16(0x352e, 0);
        OVR_11D4B();
        if (NRD16(0x352e) != 1) { printf("FAIL: OVR_11D4B\n"); fail = 1; }

        /* ten scattered bytes cleared */
        for (i = 0; i < 10; ++i) NWR8(cleared_bytes[i], 0xaa);
        OVR_16B89();
        for (i = 0; i < 10; ++i)
            if (NRD8(cleared_bytes[i]) != 0) {
                printf("FAIL: OVR_16B89 %x\n", cleared_bytes[i]); fail = 1;
            }

        /* 0x28 x 0x3c block clear at [0x89e6] + record*0x960 */
        NWR16(0x89e6, 0x0200);
        NWR16(0x89e8, 0x2000);
        for (i = 0; i < 0x12c1; ++i) mom_wr8(0x20200 + i, 0xff);
        NWR16(0x9040, 0);
        OVR_06120(1);
        if (NRD16(0x9040) != 1) { printf("FAIL: OVR_06120 flag\n"); fail = 1; }
        for (i = 0; i < 0x960; ++i)
            if (mom_rd8(0x20200 + i) != 0xff) {
                printf("FAIL: OVR_06120 before %x\n", i); fail = 1; break;
            }
        for (i = 0x960; i < 0x12c0; ++i)
            if (mom_rd8(0x20200 + i) != 0) {
                printf("FAIL: OVR_06120 block %x\n", i); fail = 1; break;
            }
        if (mom_rd8(0x20200 + 0x12c0) != 0xff) {
            printf("FAIL: OVR_06120 after\n"); fail = 1;
        }

        /* bounds-checked store at [0x89c6] + record*0x960 + row*0x3c + col */
        NWR16(0x89c6, 0x0400);
        NWR16(0x89c8, 0x2000);
        mom_wr8(0x20400 + 0xa16, 0x11);
        OVR_0DEAE(1, 2, 3, 0xab);
        if (mom_rd8(0x20400 + 0xa16) != 0xab) {
            printf("FAIL: OVR_0DEAE store\n"); fail = 1;
        }
        mom_wr8(0x20400 + 0xa16, 0x11);
        OVR_0DEAE(1, 0x3c, 3, 0xab);
        OVR_0DEAE(1, 2, 0x28, 0xab);
        OVR_0DEAE(1, 0xffff, 3, 0xab);
        if (mom_rd8(0x20400 + 0xa16) != 0x11) {
            printf("FAIL: OVR_0DEAE bounds\n"); fail = 1;
        }

        /* record-array clear at [0x64b0] and byte clear at [0x64b4] */
        NWR16(0x64b0, 0x0500);
        NWR16(0x64b2, 0x2000);
        for (i = 0; i < 0x8a; ++i) mom_wr16(0x20500 + i * 0x32 + 0x22, 0xffff);
        mom_wr16(0x20500 + 0x89 * 0x32 + 0x24, 0x1234);
        NWR16(0x64b4, 0x0600);
        NWR16(0x64b6, 0x2000);
        for (i = 0; i < 0xfa; ++i) mom_wr8(0x20600 + i, 0xff);
        OVR_1442E();
        for (i = 0; i < 0x8a; ++i)
            if (mom_rd16(0x20500 + i * 0x32 + 0x22) != 0) {
                printf("FAIL: OVR_1442E word %x\n", i); fail = 1; break;
            }
        if (mom_rd16(0x20500 + 0x89 * 0x32 + 0x24) != 0x1234) {
            printf("FAIL: OVR_1442E sentinel\n"); fail = 1;
        }
        for (i = 0; i < 0xfa; ++i)
            if (mom_rd8(0x20600 + i) != 0) {
                printf("FAIL: OVR_1442E byte %x\n", i); fail = 1; break;
            }

        /* structure field init at [0x61b8] */
        NWR16(0x61b8, 0x0700);
        NWR16(0x61ba, 0x2000);
        for (i = 0; i < 0x62; i += 2) mom_wr16(0x20700 + i, 0xffff);
        OVR_1644B();
        if (mom_rd16(0x20700) != 0x32) { printf("FAIL: OVR_1644B first\n"); fail = 1; }
        for (i = 0; i < 18; ++i)
            if (mom_rd16(0x20700 + struct_fields[i]) != 0) {
                printf("FAIL: OVR_1644B field %x\n", struct_fields[i]); fail = 1;
            }
        if (mom_rd16(0x20704) != 0xffff) { printf("FAIL: OVR_1644B untouched\n"); fail = 1; }

        /* record type byte -> three words */
        {
            u16 vals[4][3] = { {3, 5, 6}, {4, 6, 6}, {2, 5, 6}, {1, 5, 6} };
            u16 types[4] = {2, 3, 1, 0};
            for (i = 0; i < 4; ++i) {
                NWR8(0x21b + 2 * 0x24, (u8)types[i]);
                NWR16(0x800, 0); NWR16(0x802, 0); NWR16(0x804, 0);
                OVR_16BC0(2, 0x800);
                if (NRD16(0x800) != vals[i][0] || NRD16(0x802) != vals[i][1] ||
                    NRD16(0x804) != vals[i][2]) {
                    printf("FAIL: OVR_16BC0 type %u\n", types[i]); fail = 1;
                }
            }
        }

        /* 0x30-byte record scan at [0x89e2] (cwde compare) */
        NWR16(0x89e2, 0x3000);
        NWR16(0x89e4, 0x2000);
        for (i = 0; i < 0x1e * 0x30; ++i) mom_wr8(0x23000 + i, 0);
        mom_wr8(0x23000 + 2 * 0x30, 0x81);
        mom_wr8(0x23000 + 2 * 0x30 + 1, 2);
        mom_wr8(0x23000 + 2 * 0x30 + 2, 0xff);
        if (OVR_0E6DC(0xff81, 2, 0xffff) != 1) { printf("FAIL: OVR_0E6DC hit\n"); fail = 1; }
        if (OVR_0E6DC(0x0081, 2, 0xffff) != 0) { printf("FAIL: OVR_0E6DC sign\n"); fail = 1; }
        if (OVR_0E6DC(0xff81, 3, 0xffff) != 0) { printf("FAIL: OVR_0E6DC miss\n"); fail = 1; }

        /* 4-byte record scan at [0x89da] */
        NWR16(0x89da, 0x3100);
        NWR16(0x89dc, 0x2000);
        for (i = 0; i < 6 * 4; ++i) mom_wr8(0x23100 + i, 0);
        mom_wr8(0x23100 + 3 * 4, 5);
        mom_wr8(0x23100 + 3 * 4 + 1, 6);
        if (OVR_0E738(5, 6) != 1) { printf("FAIL: OVR_0E738 hit\n"); fail = 1; }
        if (OVR_0E738(5, 7) != 0) { printf("FAIL: OVR_0E738 miss\n"); fail = 1; }

        /* triangular-sum search at record*0x4c8 */
        NWR16(0x6b5e, 6); NWR16(0x6b60, 0); NWR8(0x696e, 0);
        if (OVR_17073(0) != 2) { printf("FAIL: OVR_17073 sum6\n"); fail = 1; }
        NWR16(0x6b5e, 7);
        if (OVR_17073(0) != 3) { printf("FAIL: OVR_17073 sum7\n"); fail = 1; }
        NWR8(0x696e, 1);
        if (OVR_17073(0) != 13) { printf("FAIL: OVR_17073 flag\n"); fail = 1; }
        NWR8(0x696e, 0);
        NWR16(0x7026, 2); NWR16(0x7028, 0); NWR8(0x6e36, 0);
        if (OVR_17073(1) != 1) { printf("FAIL: OVR_17073 record\n"); fail = 1; }

        /* per-record field copy at [0x89de] / [0x662c] */
        NWR16(0x87d2, 1);
        NWR16(0x89de, 0x0000);
        NWR16(0x89e0, 0x2000);
        mom_wr8(0x20000, 0x11);
        mom_wr8(0x20001, 0x22);
        mom_wr8(0x20002, 0xfe);
        NWR16(0x662c, 0x1000);
        NWR16(0x662e, 0x2000);
        mom_wr16(0x21000 + 0x1e10, 0x1234);
        NWR16(0x695a, 0); NWR16(0x695c, 0); NWR16(0x695e, 0);
        NWR16(0x6960, 0); NWR16(0x6962, 0);
        OVR_14466();
        if (NRD16(0x692e) != 0x11 || NRD16(0x6930) != 0x22 ||
            NRD16(0x6932) != 0xfffe || NRD16(0x6922) != 0x1234) {
            printf("FAIL: OVR_14466 copy %x %x %x %x\n", NRD16(0x692e),
                   NRD16(0x6930), NRD16(0x6932), NRD16(0x6922)); fail = 1;
        }
        NWR16(0x6960, 0xb);
        OVR_14466();
        if (NRD16(0x6922) != (u16)(0x1234 - 0xbb8)) {
            printf("FAIL: OVR_14466 reduce %x\n", NRD16(0x6922)); fail = 1;
        }

        /* map-tile classifiers: word at [0x89f2], remainder mod 0x2fa */
        NWR16(0x89f2, 0x0000);
        NWR16(0x89f4, 0x2100);
        {
            static const u16 tile[][12] = {
                /* r, E1FF, E66C, E77B, E7C6, E82F, E890, E8FE, E949, E994, E9DF, EA3C */
                {0x062, 1, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0},
                {0x0a4, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0},
                {0x0b1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
                {0x0b8, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0},
                {0x0c0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0},
                {0x100, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0},
                {0x1d5, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0},
                {0x200, 0, 1, 0, 0, 1, 1, 0, 0, 0, 0, 0},
                {0x25a, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                {0x001, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
                {0x3e8, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0}
            };
            u16 k;
            for (k = 0; k < 11; ++k) {
                u16 got[11];
                mom_wr16(0x21000, tile[k][0]);
                got[0] = OVR_0E1FF(0, 0, 0);
                got[1] = OVR_0E66C(0, 0, 0);
                got[2] = OVR_0E77B(0, 0, 0);
                got[3] = OVR_0E7C6(0, 0, 0);
                got[4] = OVR_0E82F(0, 0, 0);
                got[5] = OVR_0E890(0, 0, 0);
                got[6] = OVR_0E8FE(0, 0, 0);
                got[7] = OVR_0E949(0, 0, 0);
                got[8] = OVR_0E994(0, 0, 0);
                got[9] = OVR_0E9DF(0, 0, 0);
                got[10] = OVR_0EA3C(0, 0, 0);
                for (i = 0; i < 11; ++i)
                    if (got[i] != tile[k][i + 1]) {
                        printf("FAIL: tile %x fn %u got %u want %u\n",
                               tile[k][0], i, got[i], tile[k][i + 1]);
                        fail = 1;
                    }
            }
        }
        /* index arithmetic: a6=1, a8=2, aA=3 -> 3*0x12c0+2*0x78+1*2 */
        mom_wr16(0x21000, 0);
        mom_wr16(0x21000 + 0x3932, 0x35c);       /* remainder 0x62 */
        if (OVR_0E1FF(0, 0, 0) != 0 || OVR_0E1FF(1, 2, 3) != 1) {
            printf("FAIL: map index arithmetic\n"); fail = 1;
        }

        if (fail == before) printf("overlay self-contained batch OK\n");
    }

    /* ---- overlay complex functions: fixed vectors produced by running the
     *      original code under Unicorn ---- */
    {
        int before = fail;
        u16 k;
        static const u16 ovr_1420a_fields[4][5] = {
            {1, 2, 3, 4, 5}, {2, 1, 4, 3, 6},
            {0, 5, 2, 7, 1}, {3, 3, 3, 3, 3}
        };
        static const u16 ovr_1420a_wr[36][2] = {
            {0x6a53, 0xc7}, {0x6f1a, 0xc7}, {0x6a83, 0xc7}, {0x6f4a, 0xc7},
            {0x6db1, 0x00}, {0x7278, 0x00}, {0x6a54, 0xba}, {0x73e2, 0xba},
            {0x6a84, 0xba}, {0x7412, 0xba}, {0x6db2, 0x00}, {0x7740, 0x00},
            {0x6a55, 0xd0}, {0x78aa, 0xd0}, {0x6a85, 0xd0}, {0x78da, 0xd0},
            {0x6db3, 0x00}, {0x7c08, 0x00}, {0x6f1c, 0xb4}, {0x73e3, 0xb4},
            {0x6f4c, 0xb4}, {0x7413, 0xb4}, {0x727a, 0x00}, {0x7741, 0x00},
            {0x6f1d, 0xce}, {0x78ab, 0xce}, {0x6f4d, 0xce}, {0x78db, 0xce},
            {0x727b, 0x00}, {0x7c09, 0x00}, {0x73e5, 0xc9}, {0x78ac, 0xc9},
            {0x7415, 0xc9}, {0x78dc, 0xc9}, {0x7743, 0x00}, {0x7c0a, 0x00}
        };

        /* OVR_0742F: record 2's pair list matches a pair of record 0 */
        NWR16(0x89e2, 0x3000);
        NWR16(0x89e4, 0x2000);
        for (k = 0; k < 0xc0; k++) mom_wr8(0x23000 + k, 0);
        mom_wr8(0x23000 + 0x00 + 4, 2);
        mom_wr8(0x23000 + 0x00 + 5, 0x11);
        mom_wr8(0x23000 + 0x00 + 6, 0x22);
        mom_wr8(0x23000 + 0x00 + 0x19, 0x33);
        mom_wr8(0x23000 + 0x00 + 0x1a, 0x44);
        mom_wr8(0x23000 + 0x30 + 4, 1);
        mom_wr8(0x23000 + 0x30 + 5, 0x55);
        mom_wr8(0x23000 + 0x30 + 0x19, 0x66);
        mom_wr8(0x23000 + 0x60 + 4, 2);
        mom_wr8(0x23000 + 0x60 + 5, 0x77);
        mom_wr8(0x23000 + 0x60 + 6, 0x11);
        mom_wr8(0x23000 + 0x60 + 0x19, 0x88);
        mom_wr8(0x23000 + 0x60 + 0x1a, 0x33);
        if (OVR_0742F(2) != 1) { printf("FAIL: OVR_0742F vector\n"); fail = 1; }

        /* OVR_134DF: same-row branch, two non-0xff neighbours */
        for (k = 0; k < 5; k++) NWR16((u16)(0x3540 + 2 * k), k);
        for (k = 0; k < 0x1000; k++) mom_wr8(0x23000 + k, 0xff);
        mom_wr8(0x23000 + 0x25d, 0);
        mom_wr8(0x23000 + 0x2d5, 0);
        for (k = 0; k < 0x50; k++) mom_wr8(0x22510 + k, 0xaa);
        if (OVR_134DF(1, 2, 0, 2, 0x800, 0x840, 0x3000, 0x2000) != 2 ||
            NRD16(0x800) != 5 || NRD16(0x802) != 5 ||
            NRD16(0x840) != 0x0a || NRD16(0x842) != 0x0c) {
            printf("FAIL: OVR_134DF vector\n"); fail = 1;
        }

        /* OVR_1420A: symmetric metric bytes for 4 records */
        NWR16(0x87d2, 4);
        for (k = 0; k < 4; k++)
            for (i = 0; i < 5; i++)
                NWR16((u16)(k * 0x4c8 + 0x695a + 2 * i),
                      ovr_1420a_fields[k][i]);
        for (k = 0; k < 36; k++) NWR8(ovr_1420a_wr[k][0], 0xaa);
        OVR_1420A();
        for (k = 0; k < 36; k++)
            if (NRD8(ovr_1420a_wr[k][0]) != ovr_1420a_wr[k][1]) {
                printf("FAIL: OVR_1420A vector %x\n", ovr_1420a_wr[k][0]);
                fail = 1;
            }

        /* OVR_07779: neighbour values merge into the first one */
        NWR16(0x89e6, 0x1000);
        NWR16(0x89e8, 0x2000);
        for (k = 0; k < 0x960; k++) mom_wr8(0x21000 + 0x960 + k, 0);
        mom_wr8(0x21000 + 0x960 + 0x790, 3);   /* cell (0x20,0x10) */
        mom_wr8(0x21000 + 0x960 + 0x753, 2);   /* (-1,-1) */
        mom_wr8(0x21000 + 0x960 + 0x791, 4);   /* ( 0,+1) */
        mom_wr8(0x21000 + 0x960 + 0x7cd, 2);   /* (+1,+1) */
        mom_wr8(0x21000 + 0x960 + 0x50, 4);    /* elsewhere in the record */
        mom_wr8(0x21000 + 0x960 + 0x60, 2);
        mom_wr8(0x21000 + 0x960 + 0x70, 5);
        NWR16(0x9040, 0x2a);
        OVR_07779(1, 0x10, 0x20);
        if (mom_rd8(0x21000 + 0x960 + 0x790) != 3 ||
            mom_rd8(0x21000 + 0x960 + 0x753) != 3 ||
            mom_rd8(0x21000 + 0x960 + 0x791) != 3 ||
            mom_rd8(0x21000 + 0x960 + 0x7cd) != 3 ||
            mom_rd8(0x21000 + 0x960 + 0x50) != 3 ||
            mom_rd8(0x21000 + 0x960 + 0x60) != 3 ||
            mom_rd8(0x21000 + 0x960 + 0x70) != 5 ||
            NRD16(0x9040) != 0x2a) {
            printf("FAIL: OVR_07779 merge\n"); fail = 1;
        }
        /* empty neighbourhood: the running id is stored and bumped */
        for (k = 0; k < 0x960; k++) mom_wr8(0x21000 + 0x960 + k, 0);
        NWR16(0x9040, 0x2a);
        OVR_07779(1, 0x10, 0x20);
        if (mom_rd8(0x21000 + 0x960 + 0x790) != 0x2a ||
            NRD16(0x9040) != 0x2b) {
            printf("FAIL: OVR_07779 empty\n"); fail = 1;
        }

        /* OVR_12E94: fully connected 12x8 grid, start (0,0), target (3,2) */
        for (k = 0; k < 0x60; k++) mom_wr8(0x23000 + k, 0x0f);
        for (k = 0; k < 0x100; k++) mom_wr8(0x2ac10 + k, 0);
        if (OVR_12E94(0, 0, 3, 2, 0x8f00, 0x8f80, 0x3000, 0x2000) != 5 ||
            NRD8(0x8f00) != 0 || NRD8(0x8f01) != 3 || NRD8(0x8f04) != 3 ||
            NRD8(0x8f80) != 0 || NRD8(0x8f81) != 0 || NRD8(0x8f83) != 1 ||
            NRD8(0x8f84) != 2 ||
            NRD16(0x92c2 + 2 * 0x1b) != 0x0f ||
            NRD16(0x92c2 + 2 * 0x0f) != 0x03 ||
            NRD16(0x92c2 + 2 * 0x03) != 0xfff7) {
            printf("FAIL: OVR_12E94 vector\n"); fail = 1;
        }

        /* OVR_04F89: record byte fields multiplied by 0x11 */
        NWR16(0x89d6, 0x3000);
        NWR16(0x89d8, 0x2000);
        for (k = 0; k < 0x66 * 0x18; k++) mom_wr8(0x23000 + k, 0);
        mom_wr8(0x23000 + 6, 0x12);
        mom_wr8(0x23000 + 8, 0x34);
        mom_wr8(0x23000 + 0x18 + 6, 0xff);
        OVR_04F89();
        if (mom_rd8(0x23000 + 6) != 0x32 ||
            mom_rd8(0x23000 + 8) != 0x74 ||
            mom_rd8(0x23000 + 0x18 + 6) != 0xef) {
            printf("FAIL: OVR_04F89 vector\n"); fail = 1;
        }

        /* OVR_0EBF9: clipped neighbourhood at (0,0) */
        for (k = 0; k < 0x80; k++) mom_wr8(0x22510 + k, 0xaa);
        if (OVR_0EBF9(0, 0, 0, 0x8f00, 0x8f80) != 13 ||
            NRD16(0x8f00) != 0x3a || NRD16(0x8f02) != 0x3b ||
            NRD16(0x8f08) != 2 || NRD16(0x8f80) != 0 ||
            NRD16(0x8f8a) != 1 || NRD16(0x8f94) != 2 ||
            NRD16(0x8f14) != 0x3b) {
            printf("FAIL: OVR_0EBF9 vector\n"); fail = 1;
        }

        /* OVR_14A0D: per-record field reset */
        NWR16(0x87d2, 2);
        for (k = 0; k < 0x600; k++) mom_wr8(0x28a10 + k, 0x55);
        OVR_14A0D();
        if (NRD16(0x6daa) != 0 || NRD16(0x6dac) != 0 ||
            NRD16(0x6dae) != 0 || NRD8(0x6db0) != 0xff ||
            NRD8(0x6db1) != 0xff || NRD8(0x6db2) != 0x55 ||
            NRD16(0x6db6) != 0xffff || NRD16(0x6dbc) != 0xffff ||
            NRD16(0x7272) != 0 || NRD8(0x7278) != 0xff ||
            NRD8(0x727a) != 0x55 || NRD16(0x727e) != 0xffff) {
            printf("FAIL: OVR_14A0D vector\n"); fail = 1;
        }

        if (fail == before) printf("overlay complex batch OK\n");
    }

    /* ---- overlay batch: tile classifier, panel loops, separator ---- */
    {
        int before = fail;
        u16 k;
        static const u16 tile_expect[][2] = {
            {0x000, 0}, {0x001, 3}, {0x002, 1}, {0x061, 1},
            {0x0a2, 3}, {0x0a3, 1}, {0x0a4, 0}, {0x0a8, 4},
            {0x0ab, 1}, {0x0ac, 3}, {0x0b4, 3}, {0x0b7, 1},
            {0x0b8, 1}, {0x0b9, 4}, {0x100, 4}, {0x102, 4},
            {0x103, 0}, {0x112, 0}, {0x113, 1}, {0x123, 1},
            {0x124, 0}, {0x1c3, 0}, {0x1c4, 1}, {0x1d3, 1},
            {0x1d4, 4}, {0x1d8, 4}, {0x1d9, 1}, {0x258, 1},
            {0x259, 0}, {0x8000, 1}, {0xffff, 1}
        };
        static const struct { void (*fn)(void); u16 start; s16 step; u16 count; }
            loops[] = {
                { OVR_044D9, 0x19,  0x19, 4  },
                { OVR_17A2F, 0x32,  0x32, 2  },
                { OVR_17A67, 0x0a,  0x0a, 10 },
                { OVR_17A9F, 5,     5,    20 },
                { OVR_17AD7, 0x64, -0x32, 3  },
                { OVR_17B0E, 0x64, -2,    51 }
            };

        /* raw tile classifier at [0x89f2] */
        NWR16(0x89f2, 0x0000);
        NWR16(0x89f4, 0x2100);
        for (i = 0; i < (int)(sizeof tile_expect / sizeof tile_expect[0]); ++i) {
            mom_wr16(0x21000, tile_expect[i][0]);
            if (OVR_0EA92(0, 0, 0) != tile_expect[i][1]) {
                printf("FAIL: OVR_0EA92 tile %x got %u\n", tile_expect[i][0],
                       OVR_0EA92(0, 0, 0));
                fail = 1;
            }
        }
        /* index arithmetic: a6=1, a8=2, aA=3 -> 3*0x12c0+2*0x78+1*2 */
        mom_wr16(0x21000, 0);
        mom_wr16(0x21000 + 0x3932, 0x1d4);
        if (OVR_0EA92(0, 0, 0) != 0 || OVR_0EA92(1, 2, 3) != 4) {
            printf("FAIL: OVR_0EA92 index\n"); fail = 1;
        }

        /* neighbourhood average: 13 cells, class values halved */
        for (i = 0; i < 0x200; ++i) mom_wr16((unsigned)(0x21000 + i * 2), 0x0a4);
        if (OVR_0EB98(0, 0, 0) != 0) { printf("FAIL: OVR_0EB98 zero\n"); fail = 1; }
        mom_wr16(0x21000 + 0x74, 0x0a8);   /* first cell (col 0x3a, row 0) */
        if (OVR_0EB98(0, 0, 0) != 2) { printf("FAIL: OVR_0EB98 one4\n"); fail = 1; }
        mom_wr16(0x21000 + 0x74, 0x0ac);   /* class 3 -> 3/2 = 1 */
        if (OVR_0EB98(0, 0, 0) != 1) { printf("FAIL: OVR_0EB98 one3\n"); fail = 1; }
        mom_wr16(0x21000 + 0x76, 0x001);   /* second cell, also class 3 */
        if (OVR_0EB98(0, 0, 0) != 3) { printf("FAIL: OVR_0EB98 two3\n"); fail = 1; }

        /* disc stamp: clear both records at [0x89c6] then shade around
         * (column 5, row 6, record 1) from the array at [0x89de] */
        NWR16(0x89c6, 0x0000);
        NWR16(0x89c8, 0x2000);
        for (i = 0; i < 0x12c0 + 0x40; ++i) mom_wr8(0x20000 + i, 0xff);
        NWR16(0x89de, 0x0800);
        NWR16(0x89e0, 0x2300);
        mom_wr8(0x23800, 5); mom_wr8(0x23801, 6); mom_wr8(0x23802, 1);
        OVR_0DC4A();
        if (mom_rd8(0x20000) != 0 || mom_rd8(0x20000 + 0x12bf) != 0 ||
            mom_rd8(0x20000 + 0x12c0) != 0xff) {
            printf("FAIL: OVR_0DC4A clear\n"); fail = 1;
        }
        {
            static const u16 disc[][3] = {
                /* row, column, value (record 1) */
                {6, 5, 0xf}, {5, 5, 0xf}, {7, 5, 0xf},
                {4, 5, 9}, {8, 5, 6}, {6, 3, 0xc}, {6, 7, 2},
                {5, 4, 0xd}, {5, 6, 0xe}, {7, 4, 0xb}, {7, 6, 7},
                {4, 4, 8}, {4, 6, 1}, {8, 4, 4}, {8, 6, 2}
            };
            for (k = 0; k < (u16)(sizeof disc / sizeof disc[0]); ++k) {
                u16 idx = (u16)(0x960 + disc[k][0] * 0x3c + disc[k][1]);
                if (mom_rd8(0x20000 + idx) != disc[k][2]) {
                    printf("FAIL: OVR_0DC4A disc %u = %x\n", k,
                           mom_rd8(0x20000 + idx));
                    fail = 1;
                }
            }
            if (mom_rd8(0x20000 + 6 * 0x3c + 5) != 0) {
                printf("FAIL: OVR_0DC4A record 0\n"); fail = 1;
            }
        }
        /* edge position: negative neighbours are bounds-checked away */
        mom_wr8(0x23800, 0); mom_wr8(0x23801, 0); mom_wr8(0x23802, 0);
        OVR_0DC4A();
        if (mom_rd8(0x20000) != 0xf ||
            mom_rd8(0x20000 + 1) != 0xf ||
            mom_rd8(0x20000 + 0x3c) != 0xf ||
            mom_rd8(0x20000 + 0x3b) != 0 ||
            mom_rd8(0x20000 + 0x27 * 0x3c) != 0) {
            printf("FAIL: OVR_0DC4A edge\n"); fail = 1;
        }

        /* per-record re-init OVR_14AA7: five unit fields, no flag -> the
         * triangular search stops at 0x6b5e=91 with +0x6956=10; the
         * +0x696e flag doubles the target and adds 10 per search */
        NWR16(0x87d2, 1);
        for (i = 0; i < 0x4c8; ++i) NWR8((u16)i, 0xff);
        for (i = 0; i < 5; ++i) NWR16((u16)(0x695a + 2 * i), 1);
        NWR8(0x696e, 0);
        NWR8(0x6971, 0);
        OVR_14AA7();
        if (NRD16(0x6956) != 10 || NRD16(0x6b5e) != 91 ||
            NRD16(0x6b60) != 0 || NRD16(0x6924) != 0 ||
            NRD8(0x692a) != 0x22 || NRD8(0x692b) != 0x21 ||
            NRD8(0x692c) != 0x21 || NRD8(0x6c38) != 3 ||
            NRD16(0x6952) != 0 || NRD16(0x694e) != 0 ||
            NRD16(0x6928) != 0 || NRD8(0x6d98) != 0 ||
            NRD16(0x6958) != 2 || NRD16(0x6a20) != 0xffff ||
            NRD16(0x6a26) != 0xffff || NRD16(0x6976) != 0xffff ||
            NRD16(0x6a02) != 0xffff) {
            printf("FAIL: OVR_14AA7 base\n"); fail = 1;
        }
        for (i = 0x6d82; i <= 0x6d95; ++i)
            if (NRD8((u16)i) != 0) {
                printf("FAIL: OVR_14AA7 byte %x\n", i); fail = 1; break;
            }
        NWR8(0x6971, 1);
        NWR8(0x696e, 1);
        OVR_14AA7();
        if (NRD16(0x6924) != 0x0a || NRD16(0x6956) != 20 ||
            NRD16(0x6b5e) != 91) {
            printf("FAIL: OVR_14AA7 flag\n"); fail = 1;
        }

        /* table-record select OVR_04234: record 2 of the 0x16-byte table
         * at 0x2AD0, then one list copy with planted 0x2C.. entries */
        {
            u16 rb = (u16)(0x2ad0 + 2 * 0x16);
            static const char name[] = "TESTNAME";
            u16 q;
            for (q = 0; q < 10; ++q) NWR8((u16)(rb + q), 0);
            for (q = 0; q < sizeof name - 1; ++q) NWR8((u16)(rb + q), (u8)name[q]);
            NWR16((u16)(rb + 0x0a), 1);      /* -> 0x6960 */
            NWR16((u16)(rb + 0x0c), 1);      /* -> 0x695c */
            NWR16((u16)(rb + 0x0e), 0);      /* -> 0x695a */
            NWR16((u16)(rb + 0x10), 1);      /* -> 0x6962 */
            NWR16((u16)(rb + 0x12), 0);      /* -> 0x695e */
            NWR16((u16)(rb + 0x14), 3);
            OVR_04234(2);
            if (NRD8(0x6900) != 2 || NRD16(0x695a) != 0 ||
                NRD16(0x695c) != 1 || NRD16(0x695e) != 0 ||
                NRD16(0x6960) != 1 || NRD16(0x6962) != 1 ||
                NRD8(0x6964 + 3) != 1 || NRD8(0x6964) != 0 ||
                NRD8(0x6964 + 0x11) != 0) {
                printf("FAIL: OVR_04234 fields\n"); fail = 1;
            }
            for (q = 0; q < sizeof name; ++q)
                if (NRD8((u16)(0x6901 + q)) != (u8)name[q]) {
                    printf("FAIL: OVR_04234 name %u\n", q); fail = 1; break;
                }
            for (q = 0; q < 0xd; ++q)
                if (NRD16((u16)(0x8a42 + 2 * q)) != 0 ||
                    NRD16((u16)(0x8aaa + 2 * q)) != 0) {
                    printf("FAIL: OVR_04234 clear %u\n", q); fail = 1; break;
                }

            /* one block active: di = 3, two A entries, two B entries,
             * special word on */
            NWR16((u16)(rb + 0x0e), 3);
            NWR16(0x2c2c + 6, 2);
            NWR16(0x2c40 + 6, 2);
            NWR16(0x2c54 + 6, 1);
            NWR16(0x2c6a + 0, 0x1111); NWR16(0x2c6a + 2, 0x2222);
            NWR16(0x2c7e + 0, 0x3333); NWR16(0x2c7e + 2, 0x4444);
            NWR16(0x2c82, 0x5555);
            OVR_04234(2);
            if (NRD16(0x8a42) != 0x1111 || NRD16(0x8a44) != 0x2222 ||
                NRD16(0x8a56) != 0x3333 || NRD16(0x8a58) != 0x4444 ||
                NRD16(0x8a5a) != 0x5555) {
                printf("FAIL: OVR_04234 list\n"); fail = 1;
            }
            NWR16(0x2c54 + 6, 0);
            OVR_04234(2);
            if (NRD16(0x8a5a) != 0) {
                printf("FAIL: OVR_04234 special off\n"); fail = 1;
            }
        }

        /* panel loops: si sequence handed to 0xB14 */
        for (k = 0; k < (u16)(sizeof loops / sizeof loops[0]); ++k) {
            u16 j;
            stub_102_calls = 0; stub_c27_calls = 0;
            stub_b14_calls = 0; stub_128_calls = 0;
            stub_c27_args[0] = stub_c27_args[1] = 0;
            loops[k].fn();
            if (stub_b14_calls != loops[k].count ||
                stub_102_calls != loops[k].count ||
                stub_c27_calls != loops[k].count ||
                stub_128_calls != loops[k].count ||
                stub_c27_args[0] != 0xff || stub_c27_args[1] != 0 ||
                stub_128_args[0] != 1) {
                printf("FAIL: loop %u counts %u/%u/%u/%u\n", k,
                       stub_102_calls, stub_c27_calls,
                       stub_b14_calls, stub_128_calls);
                fail = 1;
            }
            for (j = 0; j < loops[k].count && j < 64; ++j)
                if (stub_b14_args[j] !=
                    (u16)(loops[k].start + (s16)(j * loops[k].step))) {
                    printf("FAIL: loop %u arg %u = %x\n", k, j,
                           stub_b14_args[j]);
                    fail = 1;
                }
        }

        /* separator builder: counter and source-string appends.  The two
         * source strings are planted (earlier tests use that image area as
         * scratch) and the previous bytes restored afterwards. */
        {
            static const char *want[] = { "X", "XA", "XAB", "XABA" };
            u8 saved[4];
            u16 j;
            saved[0] = NRD8(0x321a); saved[1] = NRD8(0x321b);
            saved[2] = NRD8(0x332d); saved[3] = NRD8(0x332e);
            NWR8(0x321a, 'A'); NWR8(0x321b, 0);
            NWR8(0x332d, 'B'); NWR8(0x332e, 0);
            NWR16(0x800, 0);
            NWR8(0x900, 'X'); NWR8(0x901, 0);
            for (j = 0; j < 4; ++j) {
                u16 p;
                OVR_046B9(0x800, 3, 0x900);
                if (NRD16(0x800) != (u16)(j + 1)) {
                    printf("FAIL: OVR_046B9 count %u\n", NRD16(0x800)); fail = 1;
                    break;
                }
                if ((u16)strlen(want[j]) != (u16)(j + 1)) {
                    printf("FAIL: OVR_046B9 model\n"); fail = 1;
                }
                for (p = 0; p <= (u16)strlen(want[j]); ++p)
                    if (NRD8((u16)(0x900 + p)) != (u8)want[j][p]) {
                        printf("FAIL: OVR_046B9 byte %u\n", p); fail = 1;
                        break;
                    }
            }
            NWR8(0x321a, saved[0]); NWR8(0x321b, saved[1]);
            NWR8(0x332d, saved[2]); NWR8(0x332e, saved[3]);
        }

        if (fail == before) printf("overlay batch OK\n");
    }

    /* ---- WIZARDS.EXE ----
     * Switch the image context to the child program and run its checks.
     * WIZARDS tests come last because they change the active DS base. */
    mom_select_context(WIZ_IMAGE_SIZE, WIZ_DS_BASE);
    if (load_image("../../WIZARDS.EXE", WIZ_IMAGE_SIZE) != 0 &&
        load_image("../../original/WIZARDS.EXE", WIZ_IMAGE_SIZE) != 0) return 1;
    fail += wiz_tests();
    fail += wiz_overlay_tests();
    fail += wiz_overlay2_tests();

    printf(fail ? "SOME TESTS FAILED\n" : "ALL TESTS PASSED\n");
    return fail;
}
