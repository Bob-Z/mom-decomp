#ifdef MOM_USE_SDL2
#include "platform_sdl.h"
#include <SDL2/SDL.h>
#include <stdlib.h>

static SDL_Window *win;
static SDL_Renderer *ren;
static SDL_Texture *tex;
static SDL_AudioDeviceID audio_dev;
static int quit_flag;
static u16 key_queue[64];
static unsigned khead, ktail;
static u16 mouse_buttons;
static u16 mouse_x, mouse_y;
static u32 local_palette[256];

static void audio_cb(void *userdata, Uint8 *stream, int len) {
    (void)userdata;
    SDL_memset(stream, 0, (size_t)len); /* silence placeholder; real audio TBD */
}

static void push_key(u16 k) {
    unsigned next = (khead + 1) % 64;
    if (next != ktail) { key_queue[khead] = k; khead = next; }
}

static u16 sdl_to_bios(SDL_Keycode sym) {
    switch (sym) {
    case SDLK_ESCAPE: return 0x011b;
    case SDLK_LEFT:   return 0x4b00;
    case SDLK_RIGHT:  return 0x4d00;
    case SDLK_UP:     return 0x4800;
    case SDLK_DOWN:   return 0x5000;
    case SDLK_PAGEUP: return 0x4900;
    case SDLK_PAGEDOWN:return 0x5100;
    case SDLK_HOME:   return 0x4700;
    case SDLK_END:    return 0x4f00;
    case SDLK_INSERT: return 0x5200;
    case SDLK_DELETE: return 0x5300;
    case SDLK_BACKSPACE:return 0x0e08;
    case SDLK_RETURN: return 0x1c0d;
    case SDLK_TAB:    return 0x0f09;
    case SDLK_F1: return 0x3b00; case SDLK_F2: return 0x3c00;
    case SDLK_F3: return 0x3d00; case SDLK_F4: return 0x3e00;
    case SDLK_F5: return 0x3f00; case SDLK_F6: return 0x4000;
    case SDLK_F7: return 0x4100; case SDLK_F8: return 0x4200;
    case SDLK_F9: return 0x4300; case SDLK_F10:return 0x4400;
    default:
        if (sym >= 32 && sym < 127) return (u16)sym;
        return 0;
    }
}

int mom_sdl_init(const char *title, int scale) {
    SDL_AudioSpec want, have;
    int i;
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_EVENTS) != 0)
        return -1;
    win = SDL_CreateWindow(title ? title : "Master of Magic (decomp)",
                           SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                           320 * scale, 200 * scale, SDL_WINDOW_SHOWN);
    ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888,
                            SDL_TEXTUREACCESS_STREAMING, 320, 200);
    for (i = 0; i < 256; ++i) {
        Uint8 v = (Uint8)i;
        local_palette[i] = 0xFF000000u | ((u32)v<<16) | ((u32)v<<8) | v;
    }
    local_palette[0] = 0xFF000000u;
    local_palette[15]= 0xFFFFFFFFu;

    SDL_memset(&want, 0, sizeof(want));
    want.freq = 22050;
    want.format = AUDIO_S16SYS;
    want.channels = 1;
    want.samples = 1024;
    want.callback = audio_cb;
    audio_dev = SDL_OpenAudioDevice(NULL, 0, &want, &have, 0);
    if (audio_dev) SDL_PauseAudioDevice(audio_dev, 0);
    SDL_ShowCursor(SDL_DISABLE);
    return 0;
}

void mom_sdl_shutdown(void) {
    if (audio_dev) { SDL_CloseAudioDevice(audio_dev); audio_dev = 0; }
    if (tex) { SDL_DestroyTexture(tex); tex = NULL; }
    if (ren) { SDL_DestroyRenderer(ren); ren = NULL; }
    if (win) { SDL_DestroyWindow(win); win = NULL; }
    SDL_Quit();
}

void mom_sdl_pump(void) {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_QUIT) {
            quit_flag = 1;
            mom_sdl_shutdown();
            exit(0);
        } else if (e.type == SDL_KEYDOWN) {
            u16 k = sdl_to_bios(e.key.keysym.sym);
            if (k) push_key(k);
        } else if (e.type == SDL_MOUSEBUTTONDOWN || e.type == SDL_MOUSEBUTTONUP) {
            u16 mask = 0;
            if (e.button.button == SDL_BUTTON_LEFT) mask = 1;
            if (e.button.button == SDL_BUTTON_RIGHT) mask = 2;
            if (e.type == SDL_MOUSEBUTTONDOWN) mouse_buttons |= mask;
            else mouse_buttons &= (u16)~mask;
            mouse_x = (u16)(e.button.x / (win ? (SDL_GetWindowSurface(win)?1:1) : 1));
            mouse_y = (u16)(e.button.y / 1);
        } else if (e.type == SDL_MOUSEMOTION) {
            /* scale back to 320x200 logical coords */
            int ww=320, wh=200;
            if (win) SDL_GetWindowSize(win, &ww, &wh);
            if (ww <= 0) ww = 320; if (wh <= 0) wh = 200;
            mouse_x = (u16)((e.motion.x * 320) / ww);
            mouse_y = (u16)((e.motion.y * 200) / wh);
        }
    }
}

void mom_sdl_present_vram(const u8 *vram, unsigned vram_size) {
    u32 pixels[320*200];
    int x,y;
    const u32 *pal = local_palette;
    int use_planar = 0;
    const u8 *p0 = mom_vram_plane(0);
    const u8 *p1 = mom_vram_plane(1);
    const u8 *p2 = mom_vram_plane(2);
    const u8 *p3 = mom_vram_plane(3);
    /* prefer VGA DAC palette if any entry was programmed */
    if (mom_vga_palette[1] != 0 || mom_vga_palette[15] != 0) pal = mom_vga_palette;
    /* SDL: keep last good palette; ignore corrupted uniform palettes. */
    {
        static u32 good[256];
        static int has_good = 0;
        u32 r0 = pal[0]; int same = 1, i2;
        for (i2 = 1; i2 < 256; i2++) { if (pal[i2] != r0) { same = 0; break; } }
        if (!same) { memcpy(good, pal, sizeof(good)); has_good = 1; }
        else if (has_good) { pal = good; }
    }
    /* Show the draw page (41c4). In double-buffered Mode X the game draws to
     * 41c4 (back) then flips 41c6/41c4 via E4F1. Showing 41c4 gives the most
     * complete frame in the SDL port. */
    {
        u16 drawseg = NRD16(0x41c4);
        unsigned page_off = (drawseg >= 0xA400u) ? 0x4000u : 0u;
        p0 = mom_vram_plane(0) + page_off;
        p1 = mom_vram_plane(1) + page_off;
        p2 = mom_vram_plane(2) + page_off;
        p3 = mom_vram_plane(3) + page_off;
        vram = mom_vram() + page_off;
    }
    /* Heuristic: if planar planes differ from linear-empty, render Mode X planar */
    for (y = 0; y < 64 && !use_planar; ++y) {
        if (p0[y] || p1[y] || p2[y] || p3[y]) use_planar = 1;
    }

    if (use_planar) {
        const u8 *pp[4] = {p0,p1,p2,p3};
        for (y = 0; y < 200; ++y) {
            for (x = 0; x < 320; ++x) {
                unsigned off = (unsigned)y * 80u + ((unsigned)x / 4u);
                unsigned plane = (unsigned)x & 3u;
                pixels[(unsigned)y * 320u + (unsigned)x] = pal[pp[plane][off]];
            }
        }
    } else {
        for (y = 0; y < 200; ++y) {
            for (x = 0; x < 320; ++x) {
                unsigned off = (unsigned)y * 320u + (unsigned)x;
                u8 idx = (off < vram_size) ? vram[off] : 0;
                pixels[off] = pal[idx];
            }
        }
    }
    SDL_UpdateTexture(tex, NULL, pixels, 320 * (int)sizeof(u32));
    SDL_RenderClear(ren);
    SDL_RenderCopy(ren, tex, NULL, NULL);
    SDL_RenderPresent(ren);
}

u16 mom_sdl_poll_key(void) {
    u16 k;
    if (ktail == khead) return 0;
    k = key_queue[ktail];
    ktail = (ktail + 1) % 64;
    return k;
}

u16 mom_sdl_key_available(void) { return (u16)(ktail != khead); }

u16 mom_sdl_mouse_buttons(void) { return mouse_buttons; }
u16 mom_sdl_mouse_x(void) { return mouse_x; }
u16 mom_sdl_mouse_y(void) { return mouse_y; }
int mom_sdl_should_quit(void) { return quit_flag; }
#endif
