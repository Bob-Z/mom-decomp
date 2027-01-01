CC      ?= gcc
CFLAGS  ?= -std=c99 -Wall -Wextra -Og -g -I.
SDL_CFLAGS := $(shell pkg-config --cflags sdl2 2>/dev/null)
SDL_LIBS   := $(shell pkg-config --libs sdl2 2>/dev/null)
SRCS     = memory.c runtime.c helpers.c mem.c heap.c graphics.c input.c fileio.c misc2.c vga_queue.c game_init.c main_recon.c getenv.c stdio.c load_menu.c resource.c panels.c dispatch.c bitmap.c angle.c rng.c blit.c driver.c altentry.c stubs.c recon_event.c recon_font.c recon_ui.c recon_text.c recon_drv.c recon_ovr.c recon_ovr2.c recon_ovr3.c recon_ovr4.c recon_ovr5.c recon_ovr6.c recon_ovr7.c recon_ovr8.c recon_ovr9.c recon_ovr10.c recon_ovr11.c recon_ovr12.c recon_ovr18.c recon_ovr13.c recon_ovr14.c recon_ovr15.c recon_ovr16.c recon_ovr17.c recon_ovr19.c recon_ovr20.c recon_ovr21.c recon_ovr22.c recon_ovr23.c recon_ovr24.c recon_ovr25.c wiz_recon.c wiz_overlay.c wiz_overlay2.c wiz_overlay_missing.c overlay.c
OBJS     = memory.o runtime.o helpers.o mem.o heap.o graphics.o input.o fileio.o misc2.o vga_queue.o game_init.o main_recon.o getenv.o stdio.o load_menu.o resource.o panels.o dispatch.o bitmap.o angle.o rng.o blit.o driver.o altentry.o stubs.o recon_event.o recon_font.o recon_ui.o recon_text.o recon_drv.o recon_ovr.o recon_ovr2.o recon_ovr3.o recon_ovr4.o recon_ovr5.o recon_ovr6.o recon_ovr7.o recon_ovr8.o recon_ovr9.o recon_ovr10.o recon_ovr11.o recon_ovr12.o recon_ovr18.o recon_ovr13.o recon_ovr14.o recon_ovr15.o recon_ovr16.o recon_ovr17.o recon_ovr19.o recon_ovr20.o recon_ovr21.o recon_ovr22.o recon_ovr23.o recon_ovr24.o recon_ovr25.o wiz_recon.o wiz_overlay.o wiz_overlay2.o wiz_overlay_missing.o overlay.o
TEST     = test_runtime
SDL_BIN  = mom_sdl

all: $(TEST)

$(TEST): $(OBJS) test_runtime.c
	$(CC) $(CFLAGS) -o $@ $(OBJS) test_runtime.c

memory.o: memory.c mom.h platform_sdl.h
runtime.o: runtime.c mom.h
helpers.o: helpers.c mom.h
mem.o: mem.c mom.h
heap.o: heap.c mom.h
graphics.o: graphics.c mom.h
input.o: input.c mom.h
fileio.o: fileio.c mom.h
misc2.o: misc2.c mom.h
game_init.o: game_init.c mom.h
vga_queue.o: vga_queue.c mom.h
getenv.o: getenv.c mom.h
stdio.o: stdio.c mom.h
load_menu.o: load_menu.c mom.h
resource.o: resource.c mom.h
panels.o: panels.c mom.h
dispatch.o: dispatch.c mom.h
bitmap.o: bitmap.c mom.h
angle.o: angle.c mom.h
rng.o: rng.c mom.h
blit.o: blit.c mom.h
driver.o: driver.c mom.h
overlay.o: overlay.c mom.h
main_recon.o: main_recon.c mom.h
stubs.o: stubs.c mom.h
recon_event.o: recon_event.c mom.h
altentry.o: altentry.c mom.h
recon_font.o: recon_font.c mom.h
recon_ui.o: recon_ui.c mom.h
recon_text.o: recon_text.c mom.h
recon_drv.o: recon_drv.c mom.h
recon_ovr.o: recon_ovr.c mom.h
recon_ovr2.o: recon_ovr2.c mom.h
recon_ovr3.o: recon_ovr3.c mom.h
recon_ovr5.o: recon_ovr5.c mom.h
recon_ovr6.o: recon_ovr6.c mom.h
recon_ovr8.o: recon_ovr8.c mom.h
recon_ovr9.o: recon_ovr9.c mom.h
recon_ovr10.o: recon_ovr10.c mom.h
recon_ovr4.o: recon_ovr4.c mom.h
recon_ovr7.o: recon_ovr7.c mom.h
recon_ovr11.o: recon_ovr11.c mom.h
recon_ovr12.o: recon_ovr12.c mom.h
recon_ovr14.o: recon_ovr14.c mom.h
recon_ovr15.o: recon_ovr15.c mom.h
recon_ovr19.o: recon_ovr19.c mom.h
recon_ovr21.o: recon_ovr21.c mom.h
recon_ovr17.o: recon_ovr17.c mom.h
recon_ovr18.o: recon_ovr18.c mom.h
recon_ovr23.o: recon_ovr23.c mom.h
recon_ovr13.o: recon_ovr13.c mom.h
recon_ovr16.o: recon_ovr16.c mom.h
recon_ovr20.o: recon_ovr20.c mom.h
recon_ovr24.o recon_ovr25.o: recon_ovr24.c recon_ovr25.c mom.h
recon_ovr22.o: recon_ovr22.c mom.h
wiz_recon.o: wiz_recon.c mom.h
wiz_overlay.o: wiz_overlay.c mom.h
wiz_overlay2.o: wiz_overlay2.c mom.h
wiz_overlay_missing.o: wiz_overlay_missing.c mom.h
platform_sdl.o: platform_sdl.c platform_sdl.h mom.h
	$(CC) $(CFLAGS) $(SDL_CFLAGS) -DMOM_USE_SDL2 -c -o $@ platform_sdl.c

$(SDL_BIN): $(SRCS) platform_sdl.c main_sdl.c platform_sdl.h mom.h
	$(CC) $(CFLAGS) -DMOM_USE_SDL2 $(SDL_CFLAGS) -o $@ $(SRCS) platform_sdl.c main_sdl.c $(SDL_LIBS)

sdl: $(SDL_BIN)

check: $(TEST)
	./$(TEST)

clean:
	rm -f $(OBJS) platform_sdl.o overlay.o $(TEST) $(SDL_BIN)

.PHONY: all check clean sdl
