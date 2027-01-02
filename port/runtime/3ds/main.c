/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The 3DS program (docs/port-plan.md task D1): the host program's start-up (port/runtime/host/main.c)
 * on PSY-Z's 3DS platform, which has set up the screens, the clock, the pads, the HOME menu and the
 * data folder before main runs (port/psyz/psyz/src/3ds/).
 *
 * The data folder is the .3dsx's own folder on the SD card (sdmc:/3ds/ff8/ when ff8.3dsx is there),
 * or sdmc:/psyz/ for a .3dsx sent with 3dslink. An installed title, or a .3dsx started by an emulator, has
 * sdmc:/3ds/ff8/ (title.c). It holds:
 *
 *   the discs      the user's game, one image or up to four: .cue, raw .bin or .iso files
 *                  (port/runtime/disc.c). With an argument (3dslink ff8.3dsx -a DISC), only that one
 *   psxrel.bin     the relocation tables made for this build (port/README.md)
 *   bu00/, bu10/   the memory cards (PSY-Z)
 *   autosave/      the last rooms the player came into (port/runtime/autosave.c)
 *   extras.txt     which of the port's extras are on (port/runtime/extras.c)
 *   ff8.log        what the program logs, written at each start; the bottom screen shows it too
 *   scenario.txt   optional: a fixture to start in (port/runtime/scenario.c, port/scenarios/)
 *   run.txt        optional: a scripted run, one option on each line (port/runtime/script.c)
 *   tests/         optional: fixtures to choose from in a menu at the start (menu.c). The logs then go to
 *                  logs/, one for each start
 *   update/        only while a kit from a phone is put in place (update.c)
 *   agent.txt      optional: take the fixture and the script from a PC instead (agent.c,
 *                  port/tools/hwrun.py)
 *   remote.txt     optional: let a program on a PC play (port/runtime/remote.c, port/tools/play.py)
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

/* The application heap holds nothing below psx_ram, so the scratchpad is a plain array. It starts at a multiple of
 * its size, as on the PS1: the field's exits and lines make addresses in it with | 0x10 and | 0x20. */
unsigned char psx_scratchpad[PSX_SCRATCHPAD_SIZE] __attribute__((aligned(PSX_SCRATCHPAD_SIZE)));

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

/* Give PSY-Z the disc's CD audio, which it reads itself, from a .cue's tracks. */
void plat_disc_inserted(const char *path) {
    if (Psyz_CdSetDiskPath(has_suffix(path, ".cue") ? path : NULL) != 0) {
        port_log("PSY-Z can't read %s: no CD audio\n", path);
    }
}

/* Tell the runtime of the data folder's disc images: every .cue, then every .bin and .iso for the discs that no .cue gave.
 * Returns the lowest disc of the game among them, which is in the drive at the start. */
static int find_discs(void) {
    static const char *const kinds[2][2] = {{".cue", NULL}, {".bin", ".iso"}};
    int k, first = 0;
    for (k = 0; k < 2; k++) {
        DIR *dir = opendir(".");
        struct dirent *e;
        if (!dir) {
            port_fatal("can't read the data folder");
        }
        while ((e = readdir(dir)) != NULL) {
            int number;
            if (!has_suffix(e->d_name, kinds[k][0]) && !(kinds[k][1] && has_suffix(e->d_name, kinds[k][1]))) {
                continue;
            }
            /* A Mac leaves a small ._NAME beside each file it copies to the card. */
            if (e->d_name[0] == '.' || port_strcmp(e->d_name, "psxrel.bin") == 0) {
                continue;
            }
            number = port_disc_add(e->d_name);
            if (number != 0 && (first == 0 || number < first)) {
                first = number;
            }
        }
        closedir(dir);
    }
    if (first == 0) {
        port_fatal("no disc image of the game (.cue, .bin or .iso) in the data folder");
    }
    return first;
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

/* The buttons that are down when the console comes back from the HOME Menu or from sleep, such as the A that left the
 * menu, are the system's: the game sees them once they have been let go. The d-pad is only walking. */
#define NOT_THE_DPAD 0x0FFFu
#define JUST_BACK 3 /* vblanks */
static unsigned int without_held_over(unsigned int pressed) {
    static unsigned int times, held_over, since = JUST_BACK;
    if (ctr_rest_times() != times) {
        times = ctr_rest_times();
        since = 0;
    }
    if (since < JUST_BACK) {
        since++;
        held_over = pressed & NOT_THE_DPAD;
    }
    held_over &= pressed;
    return pressed & ~held_over;
}

static void on_vsync(void) {
    char frame[PSYZ_PAD_BUF_LEN];
    unsigned int pressed = 0;
    int right, up;
    vblanks++;
    port_cd_vsync();
    /* The pads and the screen only have something new at a real one. A script counts the game's. */
    if (!ctr_vblank_was_real() && !port_remote_active() && !port_script_repeats()) {
        ctr_perf_vsync();
        return;
    }
    Psyz_PadsGet(0, frame, sizeof frame);
    if (frame[0] == 0x00) {
        /* The game's pad is a DualShock, with the Circle Pad for its left stick. */
        unsigned char axes[2];
        pressed = ~((unsigned char)frame[2] << 8 | (unsigned char)frame[3]) & 0xFFFF;
        ctr_circle_pad(&right, &up);
        port_stick_axes(right, up, &axes[0], &axes[1]);
        port_stick_dpad = port_stick_ways(axes[0], axes[1]) & ~pressed;
        pressed = without_held_over(pressed | port_stick_dpad);
        frame[1] = 0x73;
        frame[4] = frame[5] = (char)0x80; /* the right one */
        frame[6] = (char)axes[0];
        frame[7] = (char)axes[1];
        frame[2] = (char)~(pressed >> 8);
        frame[3] = (char)~pressed;
        Psyz_PadsSet(0, frame, sizeof frame);
    }
    if (pressed != pad_last && !port_scenario_waiting()) {
        port_log("pad: 0x%04X at vblank %u\n", pressed, vblanks);
        pad_last = pressed;
    }
    ctr_rest_vsync();
    ctr_agent_vsync();
    if (port_remote_active()) {
        ctr_perf_away();
        port_remote_vsync();
        ctr_perf_back();
    } else if (port_script_active()) {
        port_script_vsync();
    }
    if (!port_script_repeats() && !port_remote_active()) {
        raise_missed_vblanks();
    }
    ctr_bottom_vsync();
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
    int disc;
    const char *scenario = "scenario.txt", *script = "run.txt", *log = "ff8.log";
    static CtrStart start;
    ctr_check_model();
    ctr_update_finish();
    /* Before the log is begun: the one there may be a run's that crashed, which the PC wants. */
    if (ctr_agent_start("agent.txt")) {
        scenario = "agent/scenario.txt";
        script = "agent/run.txt";
    } else if (!ctr_remote_start("remote.txt") && !file_exists(scenario) && !file_exists(script)) {
        ctr_show_notices();
        ctr_check_files(argc > 1);
        if (ctr_menu(&start)) {
            scenario = start.scenario;
            log = start.log;
            port_script_player();
        }
    }
    ctr_log_init(log);
    port_log("ff8-3ds version %s, %s\n", port_version(), ctr_is_title() ? "installed" : "a .3dsx");
    log_build("build.txt");
    if (ctr_power_since()[0]) {
        port_log("%s\n", ctr_power_since());
    }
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
    if (!port_remote_active() && !port_script_repeats()) {
        port_extras_load();
    }
    if (port_remote_active() || !port_script_repeats()) {
        port_disc_background(0);
    }
    psx_relocs_load("psxrel.bin");
    Psyz_CdSetReadCB(psyz_read_sector);
    disc = argc > 1 ? port_disc_add(argv[1]) : find_discs();
    if (disc == 0) {
        port_fatal("%s is no disc of the game", argv[1]);
    }
    port_disc_insert(disc);
    psx_load_main();
    port_places_load();
    give_psyz_the_reverb_presets();
    port_gpu_start();
    Psyz_SetVSyncCb(on_vsync);
    ctr_set_buttons();
    /* One pixel of the PS1's picture for each of the screen's: 320 wide in fields and battles and 384
     * in the menus, whose text the 4:3 shape would squeeze into 320. */
    Psyz_VideoSetAspectMode(PSYZ_ASPECT_SQUARE);
    if (port_replay_active()) {
        port_replay_run();
    }
    ctr_bottom_start();
    ctr_audio_start();
    port_spu_start();
    port_log("ff8main: entering the game\n");
    ctr_perf_start();
    ff8main();
    port_fatal("the game's main returned");
}
