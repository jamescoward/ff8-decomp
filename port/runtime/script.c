/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * Scripted runs, for runs with nobody at the controls: what pad 1 holds from a vblank on, which
 * frames to write, and when to stop. The host program takes them as options and the 3DS program
 * from run.txt in its data folder (port/tools/azahar.py writes it), and both mean the same:
 *
 *   --pad VBLANK:BUTTONS   from that vblank on, hold BUTTONS on pad 1 instead of what the
 *                          platform's input gives: libetc's PAD* bits, pressed = 1 (0x0800 Start,
 *                          0x0040 Cross, 0 none), until the next --pad
 *   --touch VBLANK:X,Y     from that vblank on, hold the stylus at that pixel of the lower screen (320 by 240).
 *                          VBLANK:off lifts it. The host has no lower screen, but its menus answer the same
 *   --one-screen           the menu on the upper screen and the log on the lower one, without touch (touch.c)
 *   --extras WHICH         what the port adds to the game (extras.c): original, enhanced, or some of the switches, such as
 *                          map,exits. player: as extras.txt says, as when a person plays. Without this none of it is there, nor its page in Config
 *   --signs 3ds|ps1        the pictures of buttons that the game draws: the 3DS's own, as the 3DS program has them, or the PS1's symbols, as
 *                          the host program does (signs.c)
 *   --autosave             write autosaves, as when a person plays (autosave.c)
 *   --autosave-ram FOLDER  write the game's memory there with each of them, and when one that was loaded has begun
 *   --frame VBLANK:FILE    write the frame shown at that vblank to FILE, a binary PPM
 *   --film VBLANK:COUNT:FILE  write the frame shown at each of COUNT vblanks from that one on, one after the other into one
 *                          FILE. Each has its line "FILM vblank N frame F WxH between B" before its pixels, F being the
 *                          game's frame and B whether it is one between two of the game's (smooth.c)
 *   --after-battle N       say how the fixture's battle ended, and end the program N vblanks after the
 *                          game has left it for the map, the field or, after a defeat, the intro
 *   --away VBLANK:HOW:N    at that vblank, as if the player had opened the HOME Menu (HOW: home) or shut the lid (sleep), and
 *                          come back after N seconds (3ds/rest.c). The host only says so
 *   --frames N             end the program, with status 0, at that vblank
 *   --pad-random SEED      instead of --pad, press buttons at random: mostly walking and Cross, at times
 *                          the others, except Circle, which opens the menu. The same seed presses the same buttons
 *   --no-wait              don't wait for vblanks: the game runs as fast as it can, its sound as always.
 *                          A fixture then does the same as with the waiting
 *   --wav FILE             write the sound to FILE from the sound driver's start on (wav.c)
 *   --continue-missing     log a call to a function with no C and return 0 from it
 *   --disc-speed N         read the game's files in the background, as the 3DS program does when a person plays,
 *                          at N KB a second at most. Two runs then differ. Without it the game waits for each read
 *   --replay FILE          draw a frame captured in the PS1 emulator instead (replay.c)
 *
 * Vblanks count from the game's start, or from the scenario's when there is one.
 */
#include <stdio.h>
#include <stdlib.h>

#include <psyz/input.h>
#include <psyz/video.h>

#include "runtime.h"

#define MAX_PAD_STEPS 2048
static struct {
    unsigned int vblank, buttons;
} pad_steps[MAX_PAD_STEPS];
static int npad_steps, pad_step;
#define MAX_TOUCH_STEPS 256
static struct {
    unsigned int vblank;
    int held, x, y;
} touch_steps[MAX_TOUCH_STEPS];
static int ntouch_steps;
#define MAX_AWAYS 32
static struct {
    unsigned int vblank, seconds;
    int sleep;
} aways[MAX_AWAYS];
static int naways, away_step;
static unsigned int vblanks, last_vblank, after_battle, after_battle_wait;
static uint32_t random_state;
static unsigned int random_until;
static int no_wait;
static int player; /* someone holds the pad: a fixture leaves it alone once it has started */

/* The frames to write, in vblank order. */
#define MAX_FRAMES 1024
static struct {
    unsigned int vblank;
    const char *path;
} frames[MAX_FRAMES];
static int nframes, frame_step;

/* How many pixels in the middle of a wide picture aren't what the PS1's picture has. */
static int count_different(const unsigned char *wide) {
    int w, h, x, y, count = 0;
    unsigned char *rgb = Psyz_VideoAllocCapturedFrame(&w, &h);
    for (y = 0; rgb && y < h; y++) {
        for (x = 0; x < w; x++) {
            const unsigned char *a = &wide[((y + (PSYZ_WIDE_H - h) / 2) * PSYZ_WIDE_W + x + (PSYZ_WIDE_W - w) / 2) * 3];
            const unsigned char *b = &rgb[(y * w + x) * 3];
            count += a[0] >> 3 != b[0] >> 3 || a[1] >> 3 != b[1] >> 3 || a[2] >> 3 != b[2] >> 3; /* 32 steps, as on the PS1 */
        }
    }
    free(rgb);
    return count;
}

static unsigned int film_from, film_count;
static const char *film_path;

static unsigned char *shown_frame(int *w, int *h) {
    unsigned char *rgb = port_smooth_shows() ? plat_between_picture(w, h) : NULL;
    if (!rgb && (rgb = Psyz_WideAllocCaptured(-1)) != NULL) {
        *w = PSYZ_WIDE_W;
        *h = PSYZ_WIDE_H;
    }
    return rgb ? rgb : Psyz_VideoAllocCapturedFrame(w, h);
}

static void film(void) {
    static FILE *f;
    int w, h;
    unsigned char *rgb;
    if (vblanks < film_from || vblanks - film_from >= film_count || !(rgb = shown_frame(&w, &h))) {
        return;
    }
    if (!f) {
        f = fopen(film_path, "wb");
    }
    if (!f || fprintf(f, "FILM vblank %u frame %u %dx%d between %d\n", vblanks, port_scenario_frames(), w, h, port_smooth_shows()) < 0 ||
        fwrite(rgb, 3, (size_t)w * h, f) != (size_t)w * h || (vblanks - film_from + 1 == film_count && fclose(f) != 0)) {
        port_fatal("can't write %s", film_path);
    }
    free(rgb);
}

static void write_frame(const char *path) {
    int w, h;
    char note[48] = "";
    unsigned char *rgb = shown_frame(&w, &h);
    FILE *f;
    if (rgb && w == PSYZ_WIDE_W && h == PSYZ_WIDE_H && !port_smooth_shows()) {
        snprintf(note, sizeof note, ", %d pixels of the middle differ", count_different(rgb));
    }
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
    port_log("frame: vblank %u (%dx%d%s%s) written to %s\n", vblanks, w, h, note, port_smooth_shows() ? ", between" : "", path);
}

/* The frames libpad leaves in the game's buffers: a digital pad in port 1 with these buttons held,
 * and nothing in port 2 (0xFF, then what the buffer held, which is zeros). */
void port_script_hold(unsigned int pressed) {
    char frame[PSYZ_PAD_BUF_LEN] = {0};
    port_stick_dpad = 0; /* whatever the 3DS's own pad does */
    frame[1] = 0x41;
    frame[2] = (char)~(pressed >> 8);
    frame[3] = (char)~(pressed & 0xFF);
    if (port_scenario_stick() >= 0) { /* stick= in the fixture */
        frame[1] = 0x73;
        frame[4] = frame[5] = (char)0x80;
        frame[6] = (char)(port_scenario_stick() >> 8);
        frame[7] = (char)port_scenario_stick();
    }
    Psyz_PadsSet(0, frame, sizeof frame);
    frame[0] = (char)0xFF;
    frame[1] = frame[2] = frame[3] = 0;
    Psyz_PadsSet(1, frame, sizeof frame);
}

/* Count down from when another overlay takes the battle's place. How it ended is in the save's counters of
 * battles won, lost and escaped (SaveMainData in include/gamestate.h). */
static void follow_battle(void) {
    static int in_battle, over;
    const PsxOverlay *o = psx_overlay_by_id(psx_ovl_resident[0]);
    int now = o && port_strcmp(o->path, "bin/battle/battle.ovl") == 0;
    if (in_battle && !now && !over) {
        const unsigned char *save = psx_ram + 0x78054;
        over = 1;
        after_battle += vblanks;
        port_log("battle: over at vblank %u, %u won, %u lost, %u escaped\n", vblanks, *(const uint32_t *)save,
                 *(const uint16_t *)(save + 4), *(const uint16_t *)(save + 6));
    }
    in_battle |= now;
    if (over && vblanks >= after_battle) {
        port_log("battle: stopping %u vblanks after it\n", after_battle_wait);
        plat_exit(0);
    }
}

static unsigned int random_below(unsigned int n) {
    random_state = random_state * 1103515245u + 12345u;
    return (random_state >> 16) % n;
}

static void random_pad(void) {
    static const unsigned short ways[] = {0x1000, 0x3000, 0x2000, 0x6000, 0x4000, 0xC000, 0x8000, 0x9000};
    static const unsigned short others[] = {0x0010, 0x0080, 0x0004, 0x0008, 0x0001, 0x0002};
    static unsigned int buttons;
    static int paused;
    if (vblanks >= random_until) {
        unsigned int what = random_below(100);
        if (paused) {
            what = 99;
        }
        buttons = what < 55 ? ways[random_below(8)] : what < 85 ? 0x0040 : what < 93 ? 0 : others[random_below(6)];
        if (what == 99) { /* the pause screen, which the next press leaves */
            buttons = 0x0800;
            paused = !paused;
        }
        random_until = vblanks + (what < 55 ? 10 + random_below(80) : 4 + random_below(8));
    } else if (random_until - vblanks == 2) {
        buttons = 0; /* released before the next one */
    }
    port_script_hold(buttons);
}

/* A run from a fixture has a digital pad with the fixture's buttons, or nothing pressed, until --pad
 * says otherwise, so it doesn't depend on what is plugged in. */
static void script_pad(void) {
    if (random_state) {
        random_pad();
        return;
    }
    while (pad_step < npad_steps && pad_steps[pad_step].vblank <= vblanks) {
        pad_step++;
    }
    if (pad_step != 0) {
        port_script_hold(pad_steps[pad_step - 1].buttons);
    } else if (port_scenario.kind != PORT_SCENARIO_NONE && !player) {
        port_script_hold(port_scenario_pad());
    }
}

void port_script_touch(int *held, int *x, int *y) {
    int i;
    for (i = 0; i < ntouch_steps && touch_steps[i].vblank <= vblanks; i++) {
        *held = touch_steps[i].held;
        *x = touch_steps[i].x;
        *y = touch_steps[i].y;
    }
}

void port_script_player(void) {
    player = 1;
}

int port_script_repeats(void) {
    return port_script_active() && !player;
}

unsigned int port_script_vblank(void) {
    return vblanks;
}

int port_script_active(void) {
    return random_state || no_wait || npad_steps || ntouch_steps || nframes || film_count || last_vblank || port_scenario.kind != PORT_SCENARIO_NONE;
}

void port_script_vsync(void) {
    port_cd_vsync();
    if (no_wait) {
        Psyz_VideoSetVsyncMode(PSYZ_VSYNC_LIMITLESS);
        no_wait = 0;
    }
    if (port_scenario_waiting()) {
        port_script_hold(port_scenario_title_pad());
        return;
    }
    vblanks++;
    while (frame_step < nframes && frames[frame_step].vblank <= vblanks) {
        write_frame(frames[frame_step++].path);
    }
    film();
    if (after_battle) {
        follow_battle();
    }
    if (last_vblank && vblanks >= last_vblank) {
        port_log("frames: stopping at vblank %u\n", vblanks);
        if (port_scenario.kind != PORT_SCENARIO_NONE) {
            port_log("scenario: %u frames of the game\n", port_scenario_frames());
        }
        plat_exit(0);
    }
    script_pad();
    while (away_step < naways && aways[away_step].vblank <= vblanks) {
        port_log("away: %s at vblank %u\n", aways[away_step].sleep ? "sleep" : "home", vblanks);
        plat_away(aways[away_step].sleep, aways[away_step].seconds);
        away_step++;
    }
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

static int parse_film(const char *arg) {
    char *end;
    film_from = (unsigned int)strtoul(arg, &end, 0);
    if (end == arg || *end != ':') {
        return -1;
    }
    arg = end + 1;
    film_count = (unsigned int)strtoul(arg, &end, 0);
    film_path = end + 1;
    return film_count && *end == ':' && end[1] ? 0 : -1;
}

static int parse_away(const char *arg) {
    char how[8];
    unsigned int vblank, seconds;
    int end = 0;
    if (naways == MAX_AWAYS || sscanf(arg, "%u:%7[a-z]:%u%n", &vblank, how, &seconds, &end) != 3 || arg[end]) {
        return -1;
    }
    aways[naways].sleep = port_strcmp(how, "sleep") == 0;
    if (!aways[naways].sleep && port_strcmp(how, "home") != 0) {
        return -1;
    }
    aways[naways].vblank = vblank;
    aways[naways++].seconds = seconds;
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

static int parse_touch(const char *arg) {
    char *end;
    unsigned long vblank = strtoul(arg, &end, 0);
    int x = 0, y = 0, held;
    if (end == arg || *end != ':' || ntouch_steps == MAX_TOUCH_STEPS ||
        (ntouch_steps && vblank < touch_steps[ntouch_steps - 1].vblank)) {
        return -1;
    }
    arg = end + 1;
    held = port_strcmp(arg, "off") != 0;
    if (held) {
        x = (int)strtoul(arg, &end, 0);
        if (end == arg || *end != ',') {
            return -1;
        }
        arg = end + 1;
        y = (int)strtoul(arg, &end, 0);
        if (end == arg || *end || x >= PORT_BOTTOM_W || y >= PORT_BOTTOM_H) {
            return -1;
        }
    }
    touch_steps[ntouch_steps].vblank = (unsigned int)vblank;
    touch_steps[ntouch_steps].held = held;
    touch_steps[ntouch_steps].x = x;
    touch_steps[ntouch_steps].y = y;
    ntouch_steps++;
    return 0;
}

int port_script_option(const char *name, const char *value) {
    if (port_strcmp(name, "--continue-missing") == 0) {
        port_missing_continue = 1;
        return 1;
    }
    if (port_strcmp(name, "--no-wait") == 0) {
        no_wait = 1;
        return 1;
    }
    if (port_strcmp(name, "--one-screen") == 0) {
        port_touch_on = 0;
        return 1;
    }
    if (port_strcmp(name, "--autosave") == 0) {
        port_autosave_ask();
        return 1;
    }
    if (!value) {
        return 0;
    }
    if (port_strcmp(name, "--extras") == 0) {
        return port_extras_option(value) == 0 ? 2 : -1;
    }
    if (port_strcmp(name, "--signs") == 0) {
        port_signs_3ds = port_strcmp(value, "3ds") == 0;
        return port_signs_3ds || port_strcmp(value, "ps1") == 0 ? 2 : -1;
    }
    if (port_strcmp(name, "--touch") == 0) {
        return parse_touch(value) == 0 ? 2 : -1;
    }
    if (port_strcmp(name, "--pad-random") == 0) {
        random_state = (unsigned int)strtoul(value, NULL, 0) * 2 + 1;
        return 2;
    }
    if (port_strcmp(name, "--disc-speed") == 0) {
        int speed = (int)strtoul(value, NULL, 0);
        if (speed < 100) {
            return -1;
        }
        port_disc_background(speed);
        return 2;
    }
    if (port_strcmp(name, "--autosave-ram") == 0) {
        port_autosave_ram(value);
        return 2;
    }
    if (port_strcmp(name, "--away") == 0) {
        return parse_away(value) == 0 ? 2 : -1;
    }
    if (port_strcmp(name, "--pad") == 0) {
        return parse_pad(value) == 0 ? 2 : -1;
    }
    if (port_strcmp(name, "--frame") == 0) {
        return parse_frame(value) == 0 ? 2 : -1;
    }
    if (port_strcmp(name, "--film") == 0) {
        return parse_film(value) == 0 ? 2 : -1;
    }
    if (port_strcmp(name, "--wav") == 0) {
        port_wav_open(value);
        return 2;
    }
    if (port_strcmp(name, "--replay") == 0) {
        port_replay_open(value);
        return 2;
    }
    if (port_strcmp(name, "--after-battle") == 0) {
        after_battle = after_battle_wait = (unsigned int)strtoul(value, NULL, 0);
        return after_battle ? 2 : -1;
    }
    if (port_strcmp(name, "--frames") == 0) {
        last_vblank = (unsigned int)strtoul(value, NULL, 0);
        return last_vblank ? 2 : -1;
    }
    return 0;
}

void port_script_load(const char *path) {
    /* Kept: a --frame's file name points into it. */
    static char text[8192];
    char *line, *next;
    size_t size;
    FILE *f = fopen(path, "r");
    if (!f) {
        port_fatal("can't open the script %s", path);
    }
    size = fread(text, 1, sizeof text, f);
    fclose(f);
    if (size == sizeof text) {
        port_fatal("%s is longer than %u bytes", path, (unsigned int)sizeof text - 1);
    }
    for (line = text; *line; line = next) {
        char *end = port_strchr(line, '\n'), *value;
        next = end ? end + 1 : line + port_strlen(line);
        if (end) {
            if (end > line && end[-1] == '\r') {
                end--;
            }
            *end = 0;
        }
        if (!line[0] || line[0] == '#') {
            continue;
        }
        value = port_strchr(line, ' ');
        if (value) {
            *value++ = 0;
        }
        if (port_script_option(line, value) != (value ? 2 : 1)) {
            port_fatal("%s: can't use %s %s", path, line, value ? value : "");
        }
    }
    port_log("script: %s\n", path);
}
