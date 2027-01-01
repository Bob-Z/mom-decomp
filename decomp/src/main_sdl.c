/* SDL2 frontend scaffold for the decompiled Master of Magic code.
 *
 * Builds with: make sdl
 * Runs: ./mom_sdl [path/to/MAGIC.EXE]
 *
 * Provides SDL2 graphics/audio/input plumbing and a safe per-frame tick.
 */
#include "mom.h"
#include "platform_sdl.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#ifdef MOM_USE_SDL2
#include <SDL2/SDL.h>
#endif

static void chdir_to_file_dir(const char *path) {
    char buf[1024];
    char *slash;
    strncpy(buf, path, sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = 0;
    slash = strrchr(buf, '/');
    if (!slash) return;
    *slash = 0;
    if (buf[0]) chdir(buf);
}

static int load_image(const char *path) {
    FILE *f = fopen(path, "rb");
    size_t n;
    unsigned char hdr[32];
    long data_off = 0;
    if (!f) return -1;
    /* If this is an MZ EXE, skip the header so program bytes land at offset 0
     * (matching the relocation-relative addresses used by the decomp). */
    if (fread(hdr, 1, 32, f) == 32 && hdr[0] == 'M' && hdr[1] == 'Z') {
        unsigned hdr_paras = (unsigned)hdr[8] | ((unsigned)hdr[9] << 8);
        data_off = (long)hdr_paras * 16L;
    }
    fseek(f, data_off, SEEK_SET);
    n = fread(mom_image, 1, MOM_IMAGE_SIZE, f);
    fclose(f);
    printf("loaded %zu bytes of %s (data_off=0x%lx)\n", n, path, (unsigned long)data_off);
    /* Game data files (CONFIG.MOM, *.LBX) are expected in the working dir. */
    chdir_to_file_dir(path);
    return 0;
}

static void run_game(void) {
    /* Reconstructed startup path: initializes memory/EMS/globals, then enters
     * game init (FUNC_03209) and main flow. FUNC_03FDF pumps SDL/presents. */
    FUNC_00000();
}

int main(int argc, char **argv) {
    const char *exe = (argc > 1) ? argv[1] : "../../MAGIC.EXE";
    if (load_image(exe) != 0) {
        fprintf(stderr, "could not load %s\n", exe);
        return 1;
    }
    if (mom_sdl_init("Master of Magic (decomp)", 3) != 0) {
        fprintf(stderr, "SDL2 init failed\n");
        return 1;
    }

    /* Mode-X plane mask tables used by E7AC/E8AC/EA9E blitters. */
    { static const unsigned char m[4] = {1,2,4,8}; int i;
      for(i=0;i<4;i++){ mom_wr8(0x4372+i, m[i]); mom_wr8(0x78a0+i, m[i]); }
    }
    fprintf(stderr, "[decomp] calling run_game()...\n");
    run_game();
    fprintf(stderr, "[decomp] run_game() returned\n");

    /* If the game returns, keep the window up until closed. */
    while (!mom_sdl_should_quit()) {
        mom_sdl_pump();
        mom_sdl_present_vram(mom_vram(), 0x10000);
#ifdef MOM_USE_SDL2
        SDL_Delay(16);
#endif
    }
    mom_sdl_shutdown();
    return 0;
}
