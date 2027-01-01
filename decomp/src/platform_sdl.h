#ifndef MOM_PLATFORM_SDL_H
#define MOM_PLATFORM_SDL_H

#include "mom.h"

#ifdef MOM_USE_SDL2
int  mom_sdl_init(const char *title, int scale);
void mom_sdl_shutdown(void);
void mom_sdl_pump(void);
void mom_sdl_present_vram(const u8 *vram, unsigned vram_size);
u16  mom_sdl_poll_key(void);      /* returns BIOS-style extended key, 0 if none */
u16  mom_sdl_key_available(void); /* non-consuming: 1 when a key is queued */
u16  mom_sdl_mouse_buttons(void);
u16  mom_sdl_mouse_x(void);
u16  mom_sdl_mouse_y(void);
int  mom_sdl_should_quit(void);
#else
/* headless no-ops */
static inline int  mom_sdl_init(const char *t, int s) { (void)t; (void)s; return 0; }
static inline void mom_sdl_shutdown(void) {}
static inline void mom_sdl_pump(void) {}
static inline void mom_sdl_present_vram(const u8 *v, unsigned n) { (void)v; (void)n; }
static inline u16  mom_sdl_poll_key(void) { return 0; }
static inline u16  mom_sdl_key_available(void) { return 0; }
static inline u16  mom_sdl_mouse_buttons(void) { return 0; }
static inline u16  mom_sdl_mouse_x(void) { return 0; }
static inline u16  mom_sdl_mouse_y(void) { return 0; }
static inline int  mom_sdl_should_quit(void) { return 0; }
#endif

#endif
