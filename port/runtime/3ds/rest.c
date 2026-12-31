/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The HOME Menu and sleep. libctru opens the one and lets the console into the other from aptMainLoop, which each VSync
 * calls, and holds the game's thread there until the player is back. It tells on_apt before and after. Here the
 * rest of the program stops too, so that nothing keeps the console busy: the PS1's clock with its interrupts and the sound
 * driver (Psyz_3dsPause), the reads ahead from the disc between two blocks, the sound's thread and the watchdog. An
 * autosave that is being written gets to its end first, and so does the log. Then power.c lets go of what the system does for the program.
 *
 * The log says how long the console was away, and what the battery had before and after. If the lid is shut and the
 * console doesn't go to sleep, it says that.
 *
 * Azahar has neither the HOME Menu nor sleep. --away (script.c) does here what libctru does for them, without the system's
 * part: port/tools/away_check.py.
 */
#include <3ds.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../runtime.h"
#include "ctr.h"

void Psyz_3dsPause(int on); /* psyz/system.h */

#define FINISH_MS 5000 /* the longest that the console waits for the workers */

static LightEvent back; /* signaled but while the console is away */
static volatile int away, over;
static u32 times;
static volatile u32 ran[CTR_RAN_KINDS]; /* what ran all the same */
static u32 ran_before[CTR_RAN_KINDS];

static CtrBattery battery_before;
static u64 tick_before, time_before;

__attribute__((constructor)) static void init(void) {
    LightEvent_Init(&back, RESET_STICKY);
    LightEvent_Signal(&back);
}

int ctr_rest_wait(void) {
    const int was = away;
    LightEvent_Wait(&back);
    return was;
}

void ctr_rest_ran(int who) {
    if (away) {
        __sync_fetch_and_add(&ran[who], 1);
    }
}

void ctr_rest_over(void) {
    over = 1;
    LightEvent_Signal(&back);
}

unsigned int ctr_rest_times(void) {
    return times;
}

static void say(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
static void say(const char *fmt, ...) {
    char text[256];
    va_list args;
    int n;
    va_start(args, fmt);
    n = vsnprintf(text, sizeof text, fmt, args);
    va_end(args);
    ctr_log_write(text, (size_t)n < sizeof text ? (size_t)n : sizeof text - 1);
}

/* --- away and back --------------------------------------------------------------------------------- */

static void go_away(int sleep) {
    char text[32];
    CtrBattery b;
    if (away) {
        return;
    }
    Psyz_3dsPause(1);
    LightEvent_Clear(&back);
    away = 1;
    __sync_synchronize();
    if (over) { /* the program is ending: nobody may wait any more */
        LightEvent_Signal(&back);
    }
    if (ctr_crashed()) {
        return;
    }
    ctr_perf_away();
    if (!ctr_workers_rest(FINISH_MS)) {
        say("system: a worker is still busy after %d ms\n", FINISH_MS);
    }
    memcpy(ran_before, (const void *)ran, sizeof ran_before);
    battery_before = b = ctr_battery();
    say("system: %s, battery %s\n", sleep ? "the console goes to sleep" : "the HOME Menu opens", ctr_battery_say(&b, text, sizeof text));
    time_before = osGetTime();
    if (port_scenario.sleep_keep != 1) {
        say("system: letting go of ZL, ZR, the C-stick and the fast clock\n");
        ctr_log_flush();
        ctr_power_let_go();
    }
    say("system: at rest, %d mV\n", b.millivolts);
    ctr_log_flush();
    ctr_power_watch();
    tick_before = svcGetSystemTick();
}

/* The start menu's sleep tests (sleep= in a fixture): how it went, on the lower screen. The log says the same in every game. */
static void test_ends(u64 slept, const CtrBattery *b, const CtrSleep *seen, int disc, int still) {
    char length[32], before[32], after[32], text[800];
    const int longer = slept >= (u64)port_scenario.sleep * 60000;
    double lost, an_hour;
    int n;
    ctr_time_say(slept, length, sizeof length);
    n = snprintf(text, sizeof text, "Sleep test\nAsleep for %s\n%s\nBattery before: %s\nBattery after:  %s\n", length,
                 longer ? "" : "!That is short. Shut the lid again.\n", ctr_battery_say(&battery_before, before, sizeof before),
                 ctr_battery_say(b, after, sizeof after));
    if (battery_before.charging || b->charging) {
        n += snprintf(text + n, sizeof text - n, "!On the charger the battery says\n!nothing about sleep.\n");
    } else if (slept >= 1800000 && ctr_battery_lost(&battery_before, b, slept, &lost, &an_hour)) {
        n += snprintf(text + n, sizeof text - n, "%sThat is %.1f%% an hour: %s\n", an_hour < 4.0 ? "" : "!", an_hour,
                      an_hour < 4.0 ? "good" : "TOO MUCH");
    }
    if (seen->known) {
        ctr_time_say(seen->awake, length, sizeof length);
        n += snprintf(text + n, sizeof text - n, "The console was awake for %s\n", length);
    }
    n += snprintf(text + n, sizeof text - n, "\n%s\n%s\n\n", still ? "The program stood still: good" : "!Something ran meanwhile",
                  disc ? "The disc can be read: good" : "!The disc can't be read");
    snprintf(text + n, sizeof text - n, "Now touch Close and play on. Are the\npicture, the music and all the\nbuttons as before?\n");
    ctr_log_write(text, strlen(text));
    ctr_bottom_page(text);
}

static void come_back(int sleep) {
    char length[32], text[32];
    static const char *const names[CTR_RAN_KINDS] = {"sound", "driver", "disc", "watchdog"};
    u64 ticks, slept;
    CtrBattery b;
    CtrSleep seen;
    double lost, an_hour;
    int i, disc, well, still = 1;
    if (!away) {
        return;
    }
    if (ctr_crashed()) {
        away = 0;
        ctr_power_take_back();
        LightEvent_Signal(&back);
        Psyz_3dsPause(0);
        return;
    }
    ticks = svcGetSystemTick() - tick_before;
    slept = osGetTime() - time_before;
    well = ctr_power_take_back();
    b = ctr_battery();
    times++;
    ctr_time_say(slept, length, sizeof length);
    say("system: %s after %s, battery %s. The processor's clock counted %u ms\n", sleep ? "the console wakes up" : "back from the HOME Menu",
        length, ctr_battery_say(&b, text, sizeof text), plat_ms(ticks));
    if (ctr_battery_lost(&battery_before, &b, slept, &lost, &an_hour)) {
        say("system: %.1f%% of the battery in that time, %.1f%% an hour, and %d mV after %d\n", lost, an_hour, b.millivolts, battery_before.millivolts);
    }
    ctr_power_seen(&seen);
    if (!well) {
        say("system: ZL, ZR and the C-stick don't come back\n");
    }
    for (i = 0; i < CTR_RAN_KINDS; i++) {
        if (ran[i] != ran_before[i]) {
            still = 0;
            say("system: meanwhile the %s ran %u times\n", names[i], (unsigned int)(ran[i] - ran_before[i]));
        }
    }
    away = 0;
    __sync_synchronize();
    LightEvent_Signal(&back);
    disc = port_disc_there();
    say(disc ? "system: the disc is read as before\n" : "system: the disc's image can't be read any more\n");
    if (sleep && port_scenario.sleep > 0) {
        test_ends(slept, &b, &seen, disc, still);
    }
    ctr_perf_back();
    ctr_perf_was_away(svcGetSystemTick() - tick_before);
    Psyz_3dsPause(0);
}

static void on_apt(APT_HookType type, void *arg) {
    (void)arg;
    switch (type) {
    case APTHOOK_ONSUSPEND:
        go_away(0);
        break;
    case APTHOOK_ONSLEEP:
        go_away(1);
        break;
    case APTHOOK_ONRESTORE:
        come_back(0);
        break;
    case APTHOOK_ONWAKEUP:
        come_back(1);
        break;
    default:
        break;
    }
}

/* --- a lid that is shut, and no sleep ------------------------------------------------------------- */

static void test_begins(void) {
    const int hours = port_scenario.sleep / 60;
    char text[256];
    snprintf(text, sizeof text, "Sleep test\n1. Take the console off the charger.\n2. Wait until you hear the music.\n3. Shut the lid.\n"
             "4. Open it again after %d %s.\n\nThis screen then says how it went.\n", hours ? hours : port_scenario.sleep,
             hours ? "hours or more" : "minutes");
    ctr_bottom_page(text);
}

void ctr_rest_vsync(void) {
    static int begun;
    static u32 vblanks, shut;
    static int tried;
    u8 open = 1;
    if (!begun && port_scenario.sleep > 0 && !port_scenario_waiting()) {
        begun = 1;
        test_begins();
    }
    if (++vblanks % 60 != 0) {
        return;
    }
    if (!tried) {
        tried = R_SUCCEEDED(ptmuInit()) ? 1 : -1;
    }
    if (tried < 0 || R_FAILED(PTMU_GetShellState(&open)) || open) {
        shut = 0;
    } else if (++shut == 10) {
        say("system: the lid has been shut for 10 seconds, and the console isn't asleep\n");
    }
}

/* --- for tests ------------------------------------------------------------------------------------ */

/* libctru's own, which its header doesn't have: what puts the DSP to sleep, and wakes it. */
bool aptDspSleep(void);
void aptDspWakeup(void);

static void nothing(APT_HookType type, void *arg) {
    (void)type;
    (void)arg;
}

/* What libctru's aptCallHook does, which is its own too: a new cookie is a copy of the first one there was. */
static void call_hooks(APT_HookType type) {
    aptHookCookie mark, *c;
    aptHook(&mark, nothing, NULL);
    for (c = &mark; c && c->callback; c = c->next) {
        c->callback(type, c->param);
    }
    aptUnhook(&mark);
}

/* In the order of aptHandleSleep and aptJumpToHomeMenu. */
void plat_away(int sleep, unsigned int seconds) {
    if (sleep) {
        aptDspSleep();
        call_hooks(APTHOOK_ONSLEEP);
        svcSleepThread((s64)seconds * 1000000000);
        aptDspWakeup();
        call_hooks(APTHOOK_ONWAKEUP);
    } else {
        call_hooks(APTHOOK_ONSUSPEND);
        aptDspSleep();
        svcSleepThread((s64)seconds * 1000000000);
        call_hooks(APTHOOK_ONRESTORE);
        aptDspWakeup();
    }
}

static aptHookCookie cookie;

void ctr_rest_start(void) {
    aptHook(&cookie, on_apt, NULL);
}

void ctr_rest_stop(void) {
    aptUnhook(&cookie);
}
