/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The 3DS program (docs/port-plan.md task D1): the host program's start-up (port/runtime/host/main.c)
 * on PSY-Z's 3DS platform, which has set up the screens, the clock, the pads, the HOME menu and the
 * data folder before main runs (port/psyz/psyz/src/3ds/).
 *
 * The data folder is the .3dsx's own folder on the SD card (sdmc:/3ds/ff8/ when ff8.3dsx is there),
 * or sdmc:/psyz/ when it has none: a .3dsx sent with 3dslink, or started by an emulator. It holds:
 *
 *   the disc       disc 1 of the user's game: a .cue, a raw .bin or an .iso (port/runtime/disc.c).
 *                  The first argument names it when there is one (3dslink ff8.3dsx -a DISC);
 *                  otherwise the folder's only image, or the one whose name has "disc 1" in it
 *   psxrel.bin     the relocation tables made for this build (port/README.md)
 *   bu00/, bu10/   the memory cards (PSY-Z)
 *   ff8.log        what the program logs, written at each start; the bottom screen shows it too
 *   scenario.txt   optional: a fixture to start in (port/runtime/scenario.c, port/scenarios/)
 *   run.txt        optional: a scripted run, one option on each line (port/runtime/script.c)
 *   tests/         optional: fixtures to choose from in a menu at the start (menu.c). The logs then go to
 *                  logs/, one for each start
 *   agent.txt      optional: take the fixture and the script from a PC instead (agent.c,
 *                  port/tools/hwrun.py)
 *
 * psx_ram is placed at 0x08000000 by the link (--defsym, port/Makefile), the start of the application
 * heap. PSY-Z's start-up keeps the heap's first 2 MiB for its arena before malloc sees them, so that
 * is where psx_ram is mapped (docs/port-design.md sections 3 and 9).
 */
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>

#include <psyz/arena.h>
#include <psyz/cd.h>
#include <psyz/input.h>
#include <psyz/spu.h>
#include <psyz/system.h>
#include <psyz/video.h>

#include "../runtime.h"
#include "ctr.h"

/* Where PSY-Z allocates its own buffers in psx_ram: 0x80008000 to 0x80010000. */
#define PSYZ_ALLOC_LO 0x8000
#define PSYZ_ALLOC_HI 0x10000

/* The application heap holds nothing below psx_ram, so the scratchpad is a plain array. */
unsigned char psx_scratchpad[PSX_SCRATCHPAD_SIZE] __attribute__((aligned(16)));

/* Where main's copy of libspu keeps its reverb presets (see host/main.c). */
#define SPU_REV_STARTADDR 0x80056B0C
#define SPU_REV_PARAM 0x80056B3C

static void give_psyz_the_reverb_presets(void) {
    const int32_t *start = (const int32_t *)(psx_ram + (SPU_REV_STARTADDR & (PSX_RAM_SIZE - 1)));
    if (start[0] != 0xFFFE) {
        port_fatal("main's reverb presets aren't at 0x%08X", SPU_REV_STARTADDR);
    }
    Psyz_SpuSetReverbPresets(psx_ram + (SPU_REV_PARAM & (PSX_RAM_SIZE - 1)), start);
}

/* PSY-Z's libcd reads every data sector from the runtime's disc (see host/main.c). */
static int psyz_read_sector(struct PsyzCdRead *read) {
    if (read->size != 2352) {
        return -1;
    }
    port_disc_read_raw(read->sector, read->buffer);
    psx_cd_sector_read(read->sector);
    return (int)read->size;
}

static int has_suffix(const char *name, const char *suffix) {
    size_t n = port_strlen(name), m = port_strlen(suffix), i;
    if (n < m) {
        return 0;
    }
    for (i = 0; i < m; i++) {
        char c = name[n - m + i];
        if (c >= 'A' && c <= 'Z') {
            c += 'a' - 'A';
        }
        if (c != suffix[i]) {
            return 0;
        }
    }
    return 1;
}

/* Whether a name has "disc 1" or "disc1" in it, in any case, not followed by another digit. */
static int names_disc_1(const char *name) {
    for (; *name; name++) {
        static const char disc[] = "disc";
        int i;
        for (i = 0; i < 4; i++) {
            char c = name[i];
            if (c >= 'A' && c <= 'Z') {
                c += 'a' - 'A';
            }
            if (c != disc[i]) {
                break;
            }
        }
        if (i == 4) {
            const char *n = name + 4;
            if (*n == ' ' || *n == '_') {
                n++;
            }
            if (n[0] == '1' && !(n[1] >= '0' && n[1] <= '9')) {
                return 1;
            }
        }
    }
    return 0;
}

/* The data folder's disc image: a .cue if there is one, else a .bin or an .iso. With several of the
 * same kind, the one that names disc 1. */
static const char *find_disc(void) {
    static char found[256];
    static const char *const kinds[2][2] = {{".cue", NULL}, {".bin", ".iso"}};
    int k;
    for (k = 0; k < 2; k++) {
        DIR *dir = opendir(".");
        struct dirent *e;
        int count = 0, disc1 = 0;
        if (!dir) {
            port_fatal("can't read the data folder");
        }
        while ((e = readdir(dir)) != NULL) {
            int is_disc1;
            if (!has_suffix(e->d_name, kinds[k][0]) && !(kinds[k][1] && has_suffix(e->d_name, kinds[k][1]))) {
                continue;
            }
            count++;
            is_disc1 = names_disc_1(e->d_name);
            if (count == 1 || (is_disc1 && !disc1)) {
                snprintf(found, sizeof found, "%s", e->d_name);
                disc1 = is_disc1;
            }
        }
        closedir(dir);
        if (count == 1 || (count > 1 && disc1)) {
            return found;
        }
        if (count > 1) {
            port_fatal("the data folder has %d disc images and none of them names disc 1", count);
        }
    }
    port_fatal("no disc image (.cue, .bin or .iso) in the data folder");
}

/* Pad 1's buttons as the game reads them, logged when they change: libetc's PAD* bits, pressed = 1.
 * PSY-Z calls the VSync callback after the frame is shown and before it reads the pads, so these are
 * the buttons the game read for the vblank before. */
static unsigned int vblanks, pad_last;

/* On the PS1 the vblank's interrupt comes while the game works too, and the battle counts them to show each
 * picture for four. PSY-Z raises it from VSync, once for each vblank VSync waits for, so one that passed before
 * was lost, and a battle's pictures lasted five. A load isn't made up for whole: a fade would jump. */
#define MAX_MISSED 4
void Psyz_CdVBlank(void);
void Psyz_KernelVBlank(void);

static void raise_missed_vblanks(void) {
    unsigned int n = ctr_vblanks_missed();
    for (n = n < MAX_MISSED ? n : MAX_MISSED; n > 0; n--) {
        Psyz_CdVBlank();
        Psyz_KernelVBlank();
    }
}

static void on_vsync(void) {
    char frame[PSYZ_PAD_BUF_LEN];
    unsigned int pressed = 0;
    vblanks++;
    Psyz_PadsGet(0, frame, sizeof frame);
    if (frame[0] == 0x00) {
        /* The Circle Pad walks too: the game's pad is a digital one. */
        frame[2] &= (char)~(ctr_circle_pad() >> 8);
        Psyz_PadsSet(0, frame, sizeof frame);
        pressed = ~((unsigned char)frame[2] << 8 | (unsigned char)frame[3]) & 0xFFFF;
    }
    if (pressed != pad_last && !port_scenario_waiting()) {
        port_log("pad: 0x%04X at vblank %u\n", pressed, vblanks);
        pad_last = pressed;
    }
    if (port_script_active()) {
        port_script_vsync();
    }
    if (!port_script_repeats()) {
        raise_missed_vblanks();
    }
    ctr_perf_vsync();
}

void ff8main(void); /* the game's main (src/main.c), renamed by port/tools/ff8link.py */

void plat_exit(int code) {
    fflush(stdout);
    fflush(stderr);
    if (!ctr_agent_finish(code) && code != 0) {
        ctr_wait_for_start();
    }
    exit(code);
}

static int file_exists(const char *path) {
    FILE *f = fopen(path, "r");
    if (f) {
        fclose(f);
    }
    return f != NULL;
}

/* Which build this is, from the file port/tools/console_kit.py puts beside it. */
static void log_build(const char *path) {
    char line[160];
    FILE *f = fopen(path, "r");
    while (f && fgets(line, sizeof line, f)) {
        port_log("build: %s", line);
    }
    if (f) {
        fclose(f);
    }
}

int main(int argc, char **argv) {
    const char *disc;
    const char *scenario = "scenario.txt", *script = "run.txt", *log = "ff8.log";
    static CtrStart start;
    /* Before the log is begun: the one there may be a run's that crashed, which the PC wants. */
    if (ctr_agent_start("agent.txt")) {
        scenario = "agent/scenario.txt";
        script = "agent/run.txt";
    } else if (!file_exists(scenario) && !file_exists(script) && ctr_menu(&start)) {
        scenario = start.scenario;
        log = start.log;
        port_script_player();
    }
    ctr_log_init(log);
    port_log("ff8 on the %s 3DS\n", ctr_is_new3ds() ? "New" : "old");
    log_build("build.txt");
    if (ctr_flush_all) {
        port_log("careful drawing\n");
    }

    /* PSY-Z's start-up made the heap's first 2 MiB its arena: that must be psx_ram. The buffers PSY-Z
     * allocates for itself go in the kernel area, which the game doesn't use (docs/port-design.md
     * section 8). */
    if (((uintptr_t)psx_ram & 0xFFFFFF) != 0 || !ctr_heap_reserved((uintptr_t)psx_ram, PSX_RAM_SIZE)) {
        port_fatal("psx_ram at %p isn't the start of the application heap (port/Makefile)", (void *)psx_ram);
    }
    if (Psyz_ArenaInit(psx_ram, PSX_RAM_SIZE) != 0 &&
        (Psyz_ArenaPtr(0) != (void *)psx_ram || Psyz_ArenaSize() != PSX_RAM_SIZE)) {
        port_fatal("PSY-Z's arena isn't psx_ram at %p", (void *)psx_ram);
    }
    if (Psyz_ArenaSetAllocRange(PSYZ_ALLOC_LO, PSYZ_ALLOC_HI) != 0) {
        port_fatal("PSY-Z's arena can't allocate from 0x%X to 0x%X", PSYZ_ALLOC_LO, PSYZ_ALLOC_HI);
    }
    port_gp = (uint32_t)(uintptr_t)psx_scratchpad + 0x390;
    port_log("psx_ram at %p, scratchpad at %p\n", (void *)psx_ram, (void *)psx_scratchpad);

    if (scenario[0] && file_exists(scenario)) {
        port_scenario_load(scenario);
    }
    if (file_exists(script)) {
        port_script_load(script);
    }
    psx_relocs_load("psxrel.bin");
    disc = argc > 1 ? argv[1] : find_disc();
    port_disc_open(disc);
    Psyz_CdSetReadCB(psyz_read_sector);
    if (has_suffix(disc, ".cue") && Psyz_CdSetDiskPath(disc) != 0) {
        port_log("PSY-Z can't read %s: no CD audio\n", disc);
    }
    psx_load_main();
    give_psyz_the_reverb_presets();
    port_gpu_start();
    Psyz_SetVSyncCb(on_vsync);
    /* One pixel of the PS1's picture for each of the screen's: 320 wide in fields and battles and 384
     * in the menus, whose text the 4:3 shape would squeeze into 320. */
    Psyz_VideoSetAspectMode(PSYZ_ASPECT_SQUARE);
    if (port_replay_active()) {
        port_replay_run();
    }
    ctr_audio_start();
    port_spu_start();
    port_log("ff8main: entering the game\n");
    ctr_perf_start();
    ff8main();
    port_fatal("the game's main returned");
}
