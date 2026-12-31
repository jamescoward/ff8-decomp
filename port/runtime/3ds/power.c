/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * What sleep costs, and why: the battery to a tenth of a percent, what the program lets go of while the console is away, and how much of
 * that time the console was awake all the same. For rest.c and the start menu.
 *
 * A thread looks at two clocks every 10 seconds, and every second in the first minute: the clock chip's, and the processor's, by which this thread waits. That one ran for 46% and 51%
 * of the time in the first two sleeps on a console. Either it stands still in between, and the console wakes up over and over: then the chip's clock jumps now and then. Or it is
 * only slower: then each look finds the same small difference. osGetTime wouldn't tell, since it counts by the processor's clock too, until the system corrects it.
 *
 * What the program loses is only worth something beside what this console loses with nothing running. So the battery is written to a file when the
 * program ends, and the next start says what was lost since.
 */
#include <3ds.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../runtime.h"
#include "ctr.h"

#define SECOND_NS 1000000000LL
#define EARLY 60 /* looks */
#define ASLEEP_MS 2000 /* the clocks have to be so far apart to count as sleep */
#define KEPT 96
#define LEFT_FILE "battery.txt"
#define WHOLE 256 /* parts of a percent */

/* --- the battery ---------------------------------------------------------------------------------- */

CtrBattery ctr_battery(void) {
    CtrBattery b = {-1, -1, -1, 0};
    u8 value, level[3] = {0xFF, 0, 0}; /* the MCU's registers 0x0B to 0x0D: per cent, 256ths of one, and 256ths of 5 volts */
    srvSetBlockingPolicy(true); /* an error, not a wait, when a service isn't to be had */
    if (R_SUCCEEDED(mcuHwcInit())) {
        if (R_SUCCEEDED(MCUHWC_ReadRegister(0x0B, &level[0], 1)) && R_SUCCEEDED(MCUHWC_ReadRegister(0x0C, &level[1], 1)) &&
            R_SUCCEEDED(MCUHWC_ReadRegister(0x0D, &level[2], 1)) && level[0] <= 100) {
            b.parts = level[0] * WHOLE + level[1];
            b.millivolts = level[2] * 5000 / 256;
        } else if (R_SUCCEEDED(MCUHWC_GetBatteryLevel(&value)) && value <= 100) {
            b.parts = value * WHOLE;
        }
        mcuHwcExit();
    }
    if (R_SUCCEEDED(ptmuInit())) {
        if (R_SUCCEEDED(PTMU_GetBatteryLevel(&value))) {
            b.fifths = value;
        }
        if (R_SUCCEEDED(PTMU_GetBatteryChargeState(&value))) {
            b.charging = value != 0;
        }
        ptmuExit();
    }
    srvSetBlockingPolicy(false);
    return b;
}

const char *ctr_battery_say(const CtrBattery *b, char *text, size_t size) {
    const char *charging = b->charging ? ", charging" : "";
    if (b->parts >= 0) {
        snprintf(text, size, "%.1f%%%s", (double)b->parts / WHOLE, charging);
    } else if (b->fifths >= 0) {
        snprintf(text, size, "%d of 5%s", b->fifths, charging);
    } else {
        snprintf(text, size, "unknown");
    }
    return text;
}

int ctr_battery_lost(const CtrBattery *before, const CtrBattery *after, u64 ms, double *lost, double *an_hour) {
    if (before->parts < 0 || after->parts < 0 || before->charging || after->charging || !ms) {
        return 0;
    }
    *lost = (double)(before->parts - after->parts) / WHOLE;
    *an_hour = *lost * 3600000.0 / (double)ms;
    return 1;
}

void ctr_time_say(u64 ms, char *text, size_t size) {
    const unsigned int s = (unsigned int)(ms / 1000);
    if (s >= 3600) {
        snprintf(text, size, "%u h %u min", s / 3600, s / 60 % 60);
    } else if (s >= 60) {
        snprintf(text, size, "%u min %u s", s / 60, s % 60);
    } else {
        snprintf(text, size, "%u.%u s", s, (unsigned int)(ms % 1000 / 100));
    }
}

/* --- from one start to the next -------------------------------------------------------------------- */

static char since[160];

void ctr_power_left(void) {
    const CtrBattery b = ctr_battery();
    FILE *f = fopen(LEFT_FILE, "w");
    if (f) {
        fprintf(f, "%llu %d %d\n", (unsigned long long)osGetTime(), b.parts, b.charging);
        fclose(f);
    }
}

const char *ctr_power_since(void) {
    CtrBattery before = {-1, -1, -1, 0}, now;
    unsigned long long then = 0;
    char length[32], a[32], b[32];
    double lost, an_hour;
    FILE *f = fopen(LEFT_FILE, "r");
    if (!f) {
        return since;
    }
    if (fscanf(f, "%llu %d %d", &then, &before.parts, &before.charging) == 3 && osGetTime() > then) {
        const u64 ms = osGetTime() - then;
        now = ctr_battery();
        ctr_time_say(ms, length, sizeof length);
        if (ctr_battery_lost(&before, &now, ms, &lost, &an_hour)) {
            snprintf(since, sizeof since, "Closed for %s: battery\n%s to %s, %.1f%% an hour", length,
                     ctr_battery_say(&before, a, sizeof a), ctr_battery_say(&now, b, sizeof b), an_hour);
        }
    }
    fclose(f);
    remove(LEFT_FILE); /* only a program that ends as it should writes the next */
    return since;
}

/* --- what the program lets go of ------------------------------------------------------------------- */

static int had_ir, let_go;

/* The port's own threads and the DSP have stopped by now (rest.c, and libctru's aptDspSleep). What is left is what the system does for the program: it asks the
 * infrared chip for ZL, ZR and the C-stick every 10 ms, and has the processor at 804 MHz with its second cache. */
void ctr_power_let_go(void) {
    let_go = 1;
    svcSleepThread(20000000); /* the last picture gets to the screen */
    had_ir = irrstSharedMem != NULL;
    if (had_ir) {
        irrstExit();
    }
    osSetSpeedupEnable(false);
}

int ctr_power_take_back(void) {
    int well = 1;
    if (!let_go) {
        return 1;
    }
    let_go = 0;
    osSetSpeedupEnable(true);
    if (had_ir) {
        well = R_SUCCEEDED(irrstInit());
    }
    return well;
}

/* --- how much of the time the console was awake ---------------------------------------------------- */

static struct {
    Thread thread;
    LightEvent stop;
    u32 stretches, naps, looks;
    int chip;
    u64 start, awake, asleep; /* ms */
    u16 early[EARLY]; /* by the clock chip, at each of the first looks */
    struct {
        u32 awake, asleep; /* seconds: awake for so long, and then asleep */
    } kept[KEPT];
} watch;
static volatile int counting;
static volatile u32 asked[3]; /* what the program told APT: SleepSystem, ReplySleepQuery, ReplySleepNotificationComplete */

/* libctru's APT thread goes on while the console is away. What it is asked says how often the console tried to sleep. */
Result __real_svcSendSyncRequest(Handle session);
Result __wrap_svcSendSyncRequest(Handle session);
Result __wrap_svcSendSyncRequest(Handle session) {
    if (counting) {
        const u32 header = getThreadCommandBuffer()[0];
        const int what = header == 0x00420080 ? 0 : header == 0x003E0080 ? 1 : header == 0x003F0040 ? 2 : -1;
        if (what >= 0) {
            __sync_fetch_and_add(&asked[what], 1);
        }
    }
    return __real_svcSendSyncRequest(session);
}

/* The clock chip's, in ms, to a second. */
static u64 chip_time(void) {
    s64 ms;
    return watch.chip && R_SUCCEEDED(PTMSYSM_GetRtcTime(&ms)) ? (u64)ms : osGetTime();
}

static void watch_main(void *unused) {
    u64 real = chip_time(), ticks = svcGetSystemTick(), awake = 0;
    int last = 0;
    (void)unused;
    while (!last) { /* real and ticks: when the console slept last */
        u64 real_now, ticks_now;
        s64 asleep;
        last = LightEvent_WaitTimeout(&watch.stop, watch.looks < EARLY ? SECOND_NS : 10 * SECOND_NS) == 0;
        real_now = chip_time();
        ticks_now = svcGetSystemTick();
        awake = (ticks_now - ticks) / (SYSCLOCK_ARM11 / 1000);
        asleep = (s64)(real_now - real) - (s64)awake;
        if (watch.looks < EARLY) {
            watch.early[watch.looks] = (u16)((real_now - watch.start) / 1000);
        }
        watch.looks++;
        if (asleep >= ASLEEP_MS || last) {
            asleep = asleep >= ASLEEP_MS ? asleep : 0;
            watch.awake += awake;
            watch.asleep += (u64)asleep;
            watch.naps += asleep != 0;
            if (watch.stretches < KEPT) {
                watch.kept[watch.stretches].awake = (u32)(awake / 1000);
                watch.kept[watch.stretches].asleep = (u32)(asleep / 1000);
            }
            watch.stretches++;
            real = real_now;
            ticks = ticks_now;
        }
    }
}

void ctr_power_watch(void) {
    int i;
    memset(&watch, 0, sizeof watch);
    LightEvent_Init(&watch.stop, RESET_ONESHOT);
    for (i = 0; i < 3; i++) {
        asked[i] = 0;
    }
    watch.chip = R_SUCCEEDED(ptmSysmInit());
    watch.start = chip_time();
    counting = 1;
    watch.thread = threadCreate(watch_main, NULL, 4 * 1024, 0x3F, ctr_is_new3ds() ? 2 : 0, false);
}

void ctr_power_seen(CtrSleep *out) {
    char text[400];
    u32 i, n = 0;
    counting = 0;
    memset(out, 0, sizeof *out);
    if (watch.thread) {
        LightEvent_Signal(&watch.stop);
        threadJoin(watch.thread, U64_MAX);
        threadFree(watch.thread);
        watch.thread = NULL;
        if (watch.chip) {
            ptmSysmExit();
        }
        out->known = 1;
        out->awake = watch.awake;
        out->naps = watch.naps;
    }
    port_log("system: awake for %u s of it and asleep for %u s, %lu times at least, seen in %lu looks. APT: %lu tries to sleep, %lu questions, "
             "%lu answers. Wireless %u, strength %u\n",
             (unsigned int)(watch.awake / 1000), (unsigned int)(watch.asleep / 1000), watch.naps, watch.looks, asked[0], asked[1], asked[2],
             OS_SharedConfig->network_state, osGetWifiStrength());
    for (i = 0; i < watch.looks && i < EARLY; i++) {
        n += (u32)snprintf(text + n, sizeof text - n, " %u", watch.early[i]);
    }
    if (n) {
        port_log("system: the clock chip (%d) at each second of the processor's:%s\n", watch.chip, text);
        n = 0;
    }
    for (i = 0; i < watch.stretches && i < KEPT; i++) {
        n += (u32)snprintf(text + n, sizeof text - n, " %lu+%lu", watch.kept[i].awake, watch.kept[i].asleep);
        if (i % 12 == 11 || i + 1 == watch.stretches || i + 1 == KEPT) {
            port_log("system: seconds awake+asleep:%s\n", text);
            n = 0;
        }
    }
}
