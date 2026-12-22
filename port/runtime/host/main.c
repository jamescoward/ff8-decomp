/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The host program (32-bit Linux): the fast loop for the port, headless for now.
 *
 *   ff8 --disc IMAGE [--psxrel FILE] [--overlay NAME]... [--no-game] [--ram-dump FILE]
 *       [--continue-missing] [--scenario FILE] [--frames N] [--pad VBLANK:BUTTONS]...
 *       [--frame VBLANK:FILE]... [--scenario-pokes FILE] [--ram-at FRAME:FILE]... [--watch-kernel]
 *       [--wav FILE]
 *
 * --disc       disc 1 of the user's game: a .cue, a raw .bin or an .iso
 * --psxrel     the relocation tables (default build/port/psxrel.bin, where port/README.md makes it)
 * --overlay    load an overlay into its slot before the game starts, through the game's own loader
 * --no-game    stop after loading, before the game's main
 * --ram-dump   with --no-game, write psx_ram (2 MiB) to FILE there: port/tools/check_load.py
 *              checks it against the disc's binaries
 * --continue-missing
 *              log a call to a function with no C and return 0 from it, instead of stopping: for
 *              finding what a path still needs, never for comparing behaviour
 * --scenario   start in the field, world map or battle a fixture describes (port/runtime/scenario.c,
 *              port/scenarios/). The program presses its own way through the intro and the title
 *              menu, and vblanks then count from the scenario's start instead of the game's
 * --frames     end the program, with status 0, at that vblank
 * --scenario-pokes
 *              with --scenario, write what the fixture changed in psx_ram to FILE, for the emulator
 * --ram-at     with --scenario, write psx_ram to FILE at the start of that frame of the scenario's
 *              mode (the game's frames, not vblanks), and end the program after the last one
 * --pad        from that vblank on (counted from the game's start), hold BUTTONS on pad 1 instead
 *              of what the host's input gives: libetc's PAD* bits, pressed = 1 (0x0800 Start,
 *              0x0040 Cross, 0 none), until the next --pad. For runs with nobody at the controls
 * --frame      write the frame shown at that vblank to FILE, a binary PPM
 * --wav        write the sound to FILE, 44.1 kHz stereo, from the sound driver's start on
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
#include <stdlib.h>
#include <sys/mman.h>

#include <psyz/arena.h>
#include <psyz/cd.h>
#include <psyz/input.h>
#include <psyz/spu.h>
#include <psyz/system.h>
#include <psyz/video.h>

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

static void give_psyz_the_disc(const char *path) {
    const char *dot = port_strrchr(path, '.');
    Psyz_CdSetReadCB(psyz_read_sector);
    /* CD audio (CD-DA and XA) is PSY-Z's own, from a .cue's tracks: a .bin or an .iso has none. */
    if (dot && (port_strcmp(dot, ".cue") == 0 || port_strcmp(dot, ".CUE") == 0) && Psyz_CdSetDiskPath(path) != 0) {
        port_log("PSY-Z can't read %s: no CD audio\n", path);
    }
}

/* --pad: pad 1's buttons from a vblank on. PSY-Z calls the VSync callback before it reads the pads,
 * so the frame set here is the one the game reads for that vblank. */
#define MAX_PAD_STEPS 64
static struct {
    unsigned int vblank, buttons;
} pad_steps[MAX_PAD_STEPS];
static int npad_steps, pad_step;
static unsigned int vblanks, last_vblank;

/* --frame: the frames to write, in vblank order. */
#define MAX_FRAMES 64
static struct {
    unsigned int vblank;
    const char *path;
} frames[MAX_FRAMES];
static int nframes, frame_step;

static void write_frame(const char *path) {
    int w, h;
    unsigned char *rgb = Psyz_VideoAllocCapturedFrame(&w, &h);
    FILE *f;
    if (!rgb) {
        port_log("frame: PSY-Z gave no frame for %s\n", path);
        return;
    }
    f = fopen(path, "wb");
    if (!f || fprintf(f, "P6\n%d %d\n255\n", w, h) < 0 || fwrite(rgb, 3, (size_t)w * h, f) != (size_t)w * h ||
        fclose(f) != 0) {
        port_fatal("can't write %s", path);
    }
    free(rgb);
    port_log("frame: vblank %u (%dx%d) written to %s\n", vblanks, w, h, path);
}

/* The frames libpad leaves in the game's buffers: a digital pad in port 1 with these buttons held,
 * and nothing in port 2 (0xFF, then what the buffer held, which is zeros). */
static void hold_pad(unsigned int pressed) {
    char frame[PSYZ_PAD_BUF_LEN] = {0};
    frame[1] = 0x41;
    frame[2] = (char)~(pressed >> 8);
    frame[3] = (char)~(pressed & 0xFF);
    Psyz_PadsSet(0, frame, sizeof frame);
    frame[0] = (char)0xFF;
    frame[1] = frame[2] = frame[3] = 0;
    Psyz_PadsSet(1, frame, sizeof frame);
}

/* A run from a fixture has a digital pad with nothing pressed until --pad says otherwise, so it
 * doesn't depend on what is plugged into the host. */
static int scenario_run;

static void script_pad(void) {
    while (pad_step < npad_steps && pad_steps[pad_step].vblank <= vblanks) {
        pad_step++;
    }
    if (pad_step != 0) {
        hold_pad(pad_steps[pad_step - 1].buttons);
    } else if (scenario_run) {
        hold_pad(0);
    }
}

/* After the frame is shown, before the pads are read. */
static void on_vsync(void) {
    if (port_scenario_waiting()) {
        hold_pad(port_scenario_title_pad());
        return;
    }
    vblanks++;
    while (frame_step < nframes && frames[frame_step].vblank <= vblanks) {
        write_frame(frames[frame_step++].path);
    }
    if (last_vblank && vblanks >= last_vblank) {
        port_log("frames: stopping at vblank %u\n", vblanks);
        plat_exit(0);
    }
    script_pad();
}

static int parse_frame(const char *arg) {
    char *end;
    unsigned long vblank = strtoul(arg, &end, 0);
    if (end == arg || *end != ':' || !end[1] || nframes == MAX_FRAMES ||
        (nframes && vblank < frames[nframes - 1].vblank)) {
        return -1;
    }
    frames[nframes].vblank = (unsigned int)vblank;
    frames[nframes].path = end + 1;
    nframes++;
    return 0;
}

static int parse_pad(const char *arg) {
    char *end;
    unsigned long vblank = strtoul(arg, &end, 0), buttons;
    if (end == arg || *end != ':' || npad_steps == MAX_PAD_STEPS) {
        return -1;
    }
    arg = end + 1;
    buttons = strtoul(arg, &end, 0);
    if (end == arg || *end || buttons > 0xFFFF ||
        (npad_steps && vblank < pad_steps[npad_steps - 1].vblank)) {
        return -1;
    }
    pad_steps[npad_steps].vblank = (unsigned int)vblank;
    pad_steps[npad_steps].buttons = (unsigned int)buttons;
    npad_steps++;
    return 0;
}

void ff8main(void); /* the game's main (src/main.c), renamed by port/tools/ff8link.py */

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

static void usage(void) {
    fputs("usage: ff8 --disc IMAGE [--psxrel FILE] [--overlay NAME]... [--no-game] [--ram-dump FILE]\n"
          "           [--continue-missing] [--scenario FILE] [--frames N] [--pad VBLANK:BUTTONS]...\n"
          "           [--frame VBLANK:FILE]... [--scenario-pokes FILE] [--ram-at FRAME:FILE]...\n"
          "           [--watch-kernel] [--wav FILE]\n",
          stderr);
    exit(2);
}

int main(int argc, char **argv) {
    const char *disc = NULL, *psxrel = "build/port/psxrel.bin", *ram_dump = NULL, *scenario = NULL;
    const char *overlays[16];
    int noverlays = 0, no_game = 0, watch_kernel = 0, i;
    for (i = 1; i < argc; i++) {
        if (port_strcmp(argv[i], "--disc") == 0 && i + 1 < argc) {
            disc = argv[++i];
        } else if (port_strcmp(argv[i], "--psxrel") == 0 && i + 1 < argc) {
            psxrel = argv[++i];
        } else if (port_strcmp(argv[i], "--overlay") == 0 && i + 1 < argc && noverlays < 16) {
            overlays[noverlays++] = argv[++i];
        } else if (port_strcmp(argv[i], "--ram-dump") == 0 && i + 1 < argc) {
            ram_dump = argv[++i];
        } else if (port_strcmp(argv[i], "--no-game") == 0) {
            no_game = 1;
        } else if (port_strcmp(argv[i], "--watch-kernel") == 0) {
            watch_kernel = 1;
        } else if (port_strcmp(argv[i], "--continue-missing") == 0) {
            port_missing_continue = 1;
        } else if (port_strcmp(argv[i], "--wav") == 0 && i + 1 < argc) {
            port_wav_open(argv[++i]);
        } else if (port_strcmp(argv[i], "--scenario") == 0 && i + 1 < argc) {
            scenario = argv[++i];
        } else if (port_strcmp(argv[i], "--scenario-pokes") == 0 && i + 1 < argc) {
            port_scenario_write_pokes(argv[++i]);
        } else if (port_strcmp(argv[i], "--ram-at") == 0 && i + 1 < argc) {
            char *end;
            unsigned long frame = strtoul(argv[++i], &end, 0);
            if (*end != ':' || !end[1] || port_scenario_ram_at((unsigned int)frame, end + 1) != 0) {
                usage();
            }
        } else if (port_strcmp(argv[i], "--frames") == 0 && i + 1 < argc) {
            last_vblank = (unsigned int)strtoul(argv[++i], NULL, 0);
            if (!last_vblank) {
                usage();
            }
        } else if (port_strcmp(argv[i], "--pad") == 0 && i + 1 < argc) {
            if (parse_pad(argv[++i]) != 0) {
                usage();
            }
        } else if (port_strcmp(argv[i], "--frame") == 0 && i + 1 < argc) {
            if (parse_frame(argv[++i]) != 0) {
                usage();
            }
        } else {
            usage();
        }
    }
    if (!disc || (ram_dump && !no_game)) {
        usage();
    }

    /* Headless for now: SDL is built without X11 and Wayland (port/Makefile). SDL would turn SIGINT
     * and SIGTERM into a quit event, which the game never reads: let them stop the program. */
    setenv("SDL_VIDEODRIVER", "offscreen", 0);
    setenv("SDL_NO_SIGNAL_HANDLERS", "1", 0);
    if (scenario) {
        port_scenario_load(scenario);
        scenario_run = 1;
    }
    map_psx_memory();
    /* PSY-Z's arena is psx_ram, and the buffers PSY-Z allocates for itself go in the kernel area,
     * which the game doesn't use (docs/port-design.md section 8). */
    if (Psyz_ArenaInit(psx_ram, PSX_RAM_SIZE) != 0 || Psyz_ArenaSetAllocRange(PSYZ_ALLOC_LO, PSYZ_ALLOC_HI) != 0) {
        port_fatal("PSY-Z's arena can't be psx_ram at %p", (void *)psx_ram);
    }
    port_gp = (uint32_t)(uintptr_t)psx_scratchpad + 0x390;
    port_log("psx_ram at %p, scratchpad at %p\n", (void *)psx_ram, (void *)psx_scratchpad);
    psx_relocs_load(psxrel);
    port_disc_open(disc);
    give_psyz_the_disc(disc);
    psx_load_main();
    give_psyz_the_reverb_presets();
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
    if (npad_steps || nframes || last_vblank || scenario) {
        Psyz_SetVSyncCb(on_vsync);
    }
    port_spu_start(1);
    if (watch_kernel) {
        port_watch_kernel_area();
    }
    port_log("ff8main: entering the game\n");
    ff8main();
    port_fatal("the game's main returned");
}
