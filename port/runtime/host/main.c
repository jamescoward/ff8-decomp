/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The host program (32-bit Linux): the fast loop for the port, headless for now.
 *
 *   ff8 --disc IMAGE [--disc IMAGE]... [--psxrel FILE] [--overlay NAME]... [--no-game] [--ram-dump FILE]
 *       [--continue-missing] [--scenario FILE] [--frames N] [--pad VBLANK:BUTTONS]...
 *       [--frame VBLANK:FILE]... [--scenario-pokes FILE] [--ram-at FRAME:FILE]... [--watch-kernel]
 *       [--wav FILE] [--remote IN:OUT]
 *
 * --disc       a disc of the user's game: a .cue, a raw .bin or an .iso. With several, the first one is in
 *              the drive at the start, and the game changes to the others by itself
 * --psxrel     the relocation tables (default build/port/psxrel.bin, where port/README.md makes it)
 * --overlay    load an overlay into its slot before the game starts, through the game's own loader
 * --no-game    stop after loading, before the game's main
 * --ram-dump   with --no-game, write psx_ram (2 MiB) to FILE there: port/tools/check_load.py
 *              checks it against the disc's binaries
 * --continue-missing
 *              log a call to a function with no C and return 0 from it, instead of stopping: for
 *              finding what a path still needs, never for comparing behaviour (script.c)
 * --scenario   start in the field, world map or battle a fixture describes (port/runtime/scenario.c,
 *              port/scenarios/). The program presses its own way through the intro and the title
 *              menu, and vblanks then count from the scenario's start instead of the game's
 * --scenario-pokes
 *              with --scenario, write what the fixture changed in psx_ram to FILE, for the emulator
 * --ram-at     with --scenario, write psx_ram to FILE at the start of that frame of the scenario's
 *              mode (the game's frames, not vblanks), and end the program after the last one
 * --pad, --frame, --frames, --wav, --replay
 *              hold buttons, write frames and end the program at set vblanks, write the sound to a
 *              WAV file, and draw a captured frame (port/runtime/script.c)
 * --remote     another program holds the buttons and reads psx_ram, over two open file descriptors
 *              (port/runtime/remote.c, port/tools/play.py)
 * --lower      draw the room's map of the 3DS's lower screen (lower.c), to see whether that changes the game's memory
 * --screens    write the upper screen of the 3DS at each vblank from one to another, soft sides included (sides.c)
 * --wide-gaps  with widescreen, log where what is behind a battle's scene ends before the larger picture does (wide_gaps.c)
 * --wide-shift X,Y  move a battle's scene by so many pixels (wide_gaps.c)
 * --software   draw with PSY-Z's software renderer, which blends and dithers 15-bit pixels as the PS1
 *              does: the reference for the 3DS's renderer (port/tools/render_compare.py)
 * --watch-kernel
 *              log each instruction that writes into psx_ram's kernel area, 0x80000000 to 0x80007FFF,
 *              and the function it is in (port/runtime/host/watch.c). Nothing should: debugging only
 *
 * psx_ram is placed at 0x02000000 by the link (--defsym, port/Makefile) and the scratchpad in the
 * page below it; both are mapped here before anything touches them (docs/port-design.md section 3).
 *
 * Partly adapted from ff9-3ds port/pc/platform.c (https://github.com/maurizi/ff9-3ds, commit
 * 41c3c74), GPL-3.0-or-later.
 */
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <sys/mman.h>

#include <psyz/arena.h>
#include <psyz/cd.h>
#include <psyz/spu.h>
#include <psyz/system.h>
#include <psyz/video.h>

#include "../../spu/psx_spu.h"
#include "../runtime.h"

#ifndef MAP_FIXED_NOREPLACE
#define MAP_FIXED_NOREPLACE 0x100000
#endif

/* Where PSY-Z allocates its own buffers in psx_ram: 0x80008000 to 0x80010000. */
#define PSYZ_ALLOC_LO 0x8000
#define PSYZ_ALLOC_HI 0x10000

/* Where main's copy of libspu keeps its reverb presets: the ten modes' work area starts, then
 * their register settings. PSY-Z is built without its own copy (port/Makefile), so the program
 * holds none of the game's bytes, and gets them from the game. */
#define SPU_REV_STARTADDR 0x80056B0C
#define SPU_REV_PARAM 0x80056B3C

static void give_psyz_the_reverb_presets(void)
{
    const int32_t *start = (const int32_t *)(psx_ram + (SPU_REV_STARTADDR & (PSX_RAM_SIZE - 1)));
    /* Mode 0 (off) has no work area: the table starts with 0xFFFE. */
    if (start[0] != 0xFFFE) {
        port_fatal("main's reverb presets aren't at 0x%08X", SPU_REV_STARTADDR);
    }
    Psyz_SpuSetReverbPresets(psx_ram + (SPU_REV_PARAM & (PSX_RAM_SIZE - 1)), start);
}

/* PSY-Z's libcd reads every data sector from the runtime's disc (task C5), which follows the
 * game's reads to find the overlays they land (port/runtime/load.c). */
static int psyz_read_sector(struct PsyzCdRead *read) {
    if (read->size != 2352) {
        return -1;
    }
    port_disc_read_raw(read->sector, read->buffer);
    psx_cd_sector_read(read->sector);
    return (int)read->size;
}

void plat_disc_inserted(const char *path) {
    const char *dot = port_strrchr(path, '.');
    int cue = dot && (port_strcmp(dot, ".cue") == 0 || port_strcmp(dot, ".CUE") == 0);
    Psyz_CdSetReadCB(psyz_read_sector);
    /* CD audio (CD-DA and XA) is PSY-Z's own, from a .cue's tracks: a .bin or an .iso has none. */
    if (Psyz_CdSetDiskPath(cue ? path : NULL) != 0) {
        port_log("PSY-Z can't read %s: no CD audio\n", path);
    }
}

/* The SPU's output: nothing plays it on the host, which has no display either. */
void port_spu_output(const int16_t *samples, unsigned int frames) {
    port_wav_write(samples, frames);
}

void ff8main(void); /* the game's main (src/main.c), renamed by port/tools/ff8link.py */

/* This program is never in a HOME Menu, and doesn't sleep. */
void plat_rest_point(PortWorker worker) {
    (void)worker;
}

void plat_away(int sleep, unsigned int seconds) {
    (void)sleep;
    (void)seconds;
}

uint64_t plat_ticks(void) {
    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);
    return (uint64_t)now.tv_sec * 1000000000u + (uint64_t)now.tv_nsec;
}

unsigned int plat_ms(uint64_t ticks) {
    return (unsigned int)(ticks / 1000000);
}

/* A fixture has a clock of its own that goes by the vblanks the game waits for, so that two runs do the same
 * whatever else the machine is doing. The link wraps what PSY-Z takes the time from (port/Makefile):
 *   Psyz_OsNowUs       the root counters' time, and so the sound driver's tempo and the SPU's
 *   Psyz_OsThreadStart their thread. Without it PSY-Z fires them at the vblank, on the game's thread
 *   Psyz_KernelPostIn  a delay, for the end of an SPU transfer. It's due at once, and comes when interrupts are
 *                      let in next: at the vblank or the end of a critical section
 *   Psyz_VideoVSync    VSync(-1), the count of vblanks, and the horizontal blanks since the last VSync, which are
 *                      none since the game's own work takes no time */
#define VBLANK_US 16683
static uint32_t fixture_vblanks;
static uint32_t fixture_us; /* the sound goes on at its own pace when the game is faster */

static int fixture_clock(void) {
    return port_scenario.kind != PORT_SCENARIO_NONE;
}

int __real_Psyz_VideoVSync(int mode);
int __wrap_Psyz_VideoVSync(int mode);
int __wrap_Psyz_VideoVSync(int mode) {
    int elapsed;
    if (fixture_clock() && mode < 0) {
        return (int)fixture_vblanks;
    }
    if (mode >= 0 && mode != 1) {
        if (port_speed_fast()) {
            mode = port_speed_waits(mode ? mode : 1);
            if (mode == 0) {
                return 0;
            }
            mode = mode == 1 ? 0 : mode;
        }
        port_smooth_vsync();
        port_sides_vsync();
    }
    elapsed = __real_Psyz_VideoVSync(mode);
    return fixture_clock() ? 0 : elapsed;
}

uint32_t __real_Psyz_OsNowUs(void);
uint32_t __wrap_Psyz_OsNowUs(void);
uint32_t __wrap_Psyz_OsNowUs(void) {
    return fixture_clock() ? fixture_us : __real_Psyz_OsNowUs();
}

int __real_Psyz_OsThreadStart(void (*fn)(void), const char *name);
int __wrap_Psyz_OsThreadStart(void (*fn)(void), const char *name);
int __wrap_Psyz_OsThreadStart(void (*fn)(void), const char *name) {
    return fixture_clock() ? -1 : __real_Psyz_OsThreadStart(fn, name);
}

void __real_Psyz_KernelPostIn(void (*fn)(void), uint32_t delay_us);
void __wrap_Psyz_KernelPostIn(void (*fn)(void), uint32_t delay_us);
void __wrap_Psyz_KernelPostIn(void (*fn)(void), uint32_t delay_us) {
    __real_Psyz_KernelPostIn(fn, fixture_clock() ? 0 : delay_us);
}

void __real_Psyz_KernelVBlank(void);
void __wrap_Psyz_KernelVBlank(void);
void __wrap_Psyz_KernelVBlank(void) {
    fixture_vblanks++;
    fixture_us += port_speed_fast() ? VBLANK_US / PORT_SPEED : VBLANK_US;
    __real_Psyz_KernelVBlank();
}

void plat_exit(int code) {
    fflush(stdout);
    fflush(stderr);
    exit(code);
}

/* psx_scratchpad and psx_ram, one mapping: the scratchpad's page sits right below psx_ram. */
static void map_psx_memory(void) {
    unsigned char *lo = psx_scratchpad;
    size_t size = (size_t)(psx_ram + PSX_RAM_SIZE - lo);
    void *p;
    if (psx_scratchpad + 0x1000 != psx_ram || ((uintptr_t)psx_ram & 0xFFFFFF) != 0) {
        port_fatal("psx_ram must be 16 MiB aligned with the scratchpad's page below it (port/Makefile)");
    }
    p = mmap(lo, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    if (p != (void *)lo) {
        port_fatal("can't map PS1 memory at %p", (void *)lo);
    }
}

/* --remote's link: the two file descriptors the other program left open for this one. */
static FILE *remote_in, *remote_out;

static int remote_line(char *line, size_t size) {
    char *end;
    fflush(remote_out);
    if (!fgets(line, (int)size, remote_in)) {
        return -1;
    }
    end = port_strchr(line, '\n');
    if (end) {
        *end = 0;
    }
    return 0;
}

static void remote_send(const void *data, size_t size) {
    fwrite(data, 1, size, remote_out);
}

/* Returns -1 for a value that isn't two open file descriptors. */
static int open_remote(const char *fds) {
    static const PortRemote remote = {remote_line, remote_send};
    char *end;
    long in = strtol(fds, &end, 10), out;
    if (end == fds || *end != ':') {
        return -1;
    }
    out = strtol(end + 1, &end, 10);
    if (*end || !(remote_in = fdopen((int)in, "r")) || !(remote_out = fdopen((int)out, "w"))) {
        return -1;
    }
    port_remote_start(&remote);
    return 0;
}

static void usage(void) {
    fputs("usage: ff8 --disc IMAGE [--disc IMAGE]... [--psxrel FILE] [--overlay NAME]... [--no-game] [--ram-dump FILE]\n"
          "           [--continue-missing] [--scenario FILE] [--frames N] [--pad VBLANK:BUTTONS]...\n"
          "           [--frame VBLANK:FILE]... [--scenario-pokes FILE] [--ram-at FRAME:FILE]...\n"
          "           [--watch-kernel] [--wav FILE] [--software] [--replay FILE] [--remote IN:OUT]\n"
          "           [--screens FROM-TO:FILE] [--wide-gaps] [--wide-shift X,Y]\n",
          stderr);
    exit(2);
}

/* There is no lower screen: --touch reaches the menus all the same. */
unsigned short *plat_upper_card(void) {
    return NULL; /* there is one picture here, the PS1's */
}

void plat_upper_card_drawn(void) {
}

void plat_bottom_changed(void) {
}

static void on_script_vsync(void) {
    plat_screens_vsync();
    port_script_vsync();
    port_touch_vsync(0, 0, 0);
}

static void on_remote_vsync(void) {
    plat_screens_vsync();
    port_remote_vsync();
    port_touch_vsync(0, 0, 0);
}

int main(int argc, char **argv) {
    const char *discs[PORT_DISCS], *psxrel = "build/port/psxrel.bin", *ram_dump = NULL, *scenario = NULL;
    const char *overlays[16];
    int ndiscs = 0, first_disc = 0, noverlays = 0, no_game = 0, watch_kernel = 0, i;
    for (i = 1; i < argc; i++) {
        if (port_strcmp(argv[i], "--disc") == 0 && i + 1 < argc && ndiscs < PORT_DISCS) {
            discs[ndiscs++] = argv[++i];
        } else if (port_strcmp(argv[i], "--wide-gaps") == 0) {
            port_wide_gaps_on = 1;
        } else if (port_strcmp(argv[i], "--wide-shift") == 0 && i + 1 < argc) {
            if (sscanf(argv[++i], "%d,%d", &port_wide_shift[0], &port_wide_shift[1]) != 2) {
                usage();
            }
        } else if (port_strcmp(argv[i], "--lower") == 0) {
            plat_lower_always();
        } else if (port_strcmp(argv[i], "--screens") == 0 && i + 1 < argc) {
            if (plat_screens_open(argv[++i]) != 0) {
                usage();
            }
        } else if (port_strcmp(argv[i], "--psxrel") == 0 && i + 1 < argc) {
            psxrel = argv[++i];
        } else if (port_strcmp(argv[i], "--overlay") == 0 && i + 1 < argc && noverlays < 16) {
            overlays[noverlays++] = argv[++i];
        } else if (port_strcmp(argv[i], "--ram-dump") == 0 && i + 1 < argc) {
            ram_dump = argv[++i];
        } else if (port_strcmp(argv[i], "--no-game") == 0) {
            no_game = 1;
        } else if (port_strcmp(argv[i], "--software") == 0) {
            Psyz_VideoSetSoftwareRenderer(1);
        } else if (port_strcmp(argv[i], "--watch-kernel") == 0) {
            watch_kernel = 1;
        } else if (port_strcmp(argv[i], "--scenario") == 0 && i + 1 < argc) {
            scenario = argv[++i];
        } else if (port_strcmp(argv[i], "--scenario-pokes") == 0 && i + 1 < argc) {
            port_scenario_write_pokes(argv[++i]);
        } else if (port_strcmp(argv[i], "--remote") == 0 && i + 1 < argc) {
            if (open_remote(argv[++i]) != 0) {
                usage();
            }
        } else if (port_strcmp(argv[i], "--ram-at") == 0 && i + 1 < argc) {
            char *end;
            unsigned long frame = strtoul(argv[++i], &end, 0);
            if (*end != ':' || !end[1] || port_scenario_ram_at((unsigned int)frame, end + 1) != 0) {
                usage();
            }
        } else {
            int used = port_script_option(argv[i], i + 1 < argc ? argv[i + 1] : NULL);
            if (used <= 0) {
                usage();
            }
            i += used - 1;
        }
    }
    if (ndiscs == 0 || (ram_dump && !no_game)) {
        usage();
    }

    /* Headless for now: SDL is built without X11 and Wayland (port/Makefile). SDL would turn SIGINT
     * and SIGTERM into a quit event, which the game never reads: let them stop the program. */
    setenv("SDL_VIDEODRIVER", "offscreen", 0);
    setenv("SDL_NO_SIGNAL_HANDLERS", "1", 0);
    /* The offscreen driver has no display to wait for, and PSY-Z would leave the wait for a vblank to it:
     * vblanks would come at up to 120 Hz while the sound driver's timer kept its own time. */
    Psyz_VideoSetVsyncMode(PSYZ_VSYNC_OFF);
    if (scenario) {
        port_scenario_load(scenario);
    }
    map_psx_memory();
    port_allow_divisions();
    /* PSY-Z's arena is psx_ram, and the buffers PSY-Z allocates for itself go in the kernel area,
     * which the game doesn't use (docs/port-design.md section 8). */
    if (Psyz_ArenaInit(psx_ram, PSX_RAM_SIZE) != 0 || Psyz_ArenaSetAllocRange(PSYZ_ALLOC_LO, PSYZ_ALLOC_HI) != 0) {
        port_fatal("PSY-Z's arena can't be psx_ram at %p", (void *)psx_ram);
    }
    port_gp = (uint32_t)(uintptr_t)psx_scratchpad + 0x390;
    port_log("psx_ram at %p, scratchpad at %p\n", (void *)psx_ram, (void *)psx_scratchpad);
    psx_relocs_load(psxrel);
    for (i = ndiscs - 1; i >= 0; i--) {
        first_disc = port_disc_add(discs[i]);
        if (first_disc == 0) {
            port_fatal("%s is no disc of the game", discs[i]);
        }
    }
    port_disc_insert(first_disc);
    psx_load_main();
    port_places_load();
    give_psyz_the_reverb_presets();
    port_gpu_start();
    for (i = 0; i < noverlays; i++) {
        port_overlay_load(overlays[i]);
    }
    if (no_game) {
        if (ram_dump) {
            FILE *f = fopen(ram_dump, "wb");
            if (!f || fwrite(psx_ram, 1, PSX_RAM_SIZE, f) != PSX_RAM_SIZE || fclose(f) != 0) {
                port_fatal("can't write %s", ram_dump);
            }
            port_log("psx_ram written to %s\n", ram_dump);
        }
        port_log("stopping before the game (--no-game)\n");
        return 0;
    }
    if (port_remote_active()) {
        Psyz_SetVSyncCb(on_remote_vsync);
    } else if (port_script_active()) {
        Psyz_SetVSyncCb(on_script_vsync);
    }
    port_spu_start();
    if (watch_kernel) {
        port_watch_kernel_area();
    }
    if (port_replay_active()) {
        port_replay_run();
    }
    port_log("ff8main: entering the game\n");
    ff8main();
    port_fatal("the game's main returned");
}
