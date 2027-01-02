/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * How long things take on a console (docs/port-plan.md task D5), for the log and the foot of the bottom
 * screen. An emulator can't tell: Azahar has no model of the GPU's speed, the caches or the SD card.
 *
 * The link sends the calls below here first (--wrap, port/Makefile). A picture is what the game shows
 * from one change of its display buffer to the next. Its time on the game's core is split into:
 *
 *   list    the game's drawing calls, in which PSY-Z builds the GPU's commands and decodes textures
 *   show    the rest of VSync: PSY-Z drawing the picture on the top screen
 *   gpu     waiting for the GPU
 *   game    everything else, the sound driver and other interrupts included
 *
 * and what is left is the wait for the vblank. busy is the four together.
 *
 * The intro draws on the picture it shows, and never changes the buffer. After a quarter of a second without
 * a change, what counts is the time from one VSync to the next instead. So does a load that takes longer.
 */
#include <3ds.h>
#include <citro3d.h>
#include <malloc.h>
#include <stdio.h>
#include <string.h>

#include "../runtime.h"
#include "ctr.h"

enum { LIST, SHOW, GPU, IDLE, OWN, PARTS };
typedef struct {
    u64 all, part[PARTS]; /* ticks. OWN is this file's own time, which counts nowhere */
    u64 disc;             /* the wait for the disc, which is in the others too, mostly in the game's */
} Times;
typedef struct {
    Times sum, worst; /* the longest picture's */
    u64 worst_busy;
    float gpu_sum, gpu_worst; /* ms the GPU drew for, by citro3d */
    u32 pictures, spans, vblanks, over[3]; /* spans: the pictures, and vblanks when the display doesn't change */
} Window;

static Times now_picture, at_vsync; /* at_vsync: now_picture at the last VSync */
static Window second, beat, steps;  /* steps: the picture's time, split at its VSyncs */
static u64 picture_start, vsync_start, second_start, beat_start;
static u64 picture_disc, vsync_disc; /* port_disc_waited then */
static void *game; /* the game's thread */
static int drawing, in_vsync;
static PrintConsole foot;

static int counts(void) {
    return game && getThreadLocalStorage() == game;
}

/* The time from start on goes to a part, but for what went to another meanwhile. */
static u64 all_parts(void) {
    u64 sum = 0;
    int i;
    for (i = 0; i < PARTS; i++) {
        sum += now_picture.part[i];
    }
    return sum;
}

typedef struct {
    int on, part;
    u64 start, others;
} Span;

static Span begin(int part, int on) {
    Span s = {on && counts(), part, 0, 0};
    if (s.on) {
        s.start = svcGetSystemTick();
        s.others = all_parts();
    }
    return s;
}

static void end(const Span *s) {
    if (s->on) {
        now_picture.part[s->part] += svcGetSystemTick() - s->start - (all_parts() - s->others);
    }
}

static u64 busy(const Times *t) {
    return t->all - t->part[IDLE] - t->part[OWN];
}

/* In milliseconds. */
static double ms(u64 ticks) {
    return (double)ticks * 1000.0 / SYSCLOCK_ARM11;
}

static double game_ms(const Times *t) {
    return ms(busy(t) - t->part[LIST] - t->part[SHOW] - t->part[GPU]);
}

static void add_window(Window *to, const Window *w) {
    int i;
    to->sum.all += w->sum.all;
    for (i = 0; i < PARTS; i++) {
        to->sum.part[i] += w->sum.part[i];
    }
    for (i = 0; i < 3; i++) {
        to->over[i] += w->over[i];
    }
    if (w->worst_busy > to->worst_busy) {
        to->worst_busy = w->worst_busy;
        to->worst = w->worst;
    }
    if (w->gpu_worst > to->gpu_worst) {
        to->gpu_worst = w->gpu_worst;
    }
    to->gpu_sum += w->gpu_sum;
    to->pictures += w->pictures;
    to->spans += w->spans;
    to->vblanks += w->vblanks;
}

/* Adds one stretch of time. pictures: how many the game showed in it, 0 or 1. */
static void add_span(Window *to, const Times *t, int pictures) {
    static const unsigned char limits[3] = {17, 34, 67};
    Window w;
    int i;
    memset(&w, 0, sizeof w);
    w.pictures = pictures;
    w.spans = 1;
    w.sum = w.worst = *t;
    w.worst_busy = busy(t);
    for (i = 0; i < 3; i++) {
        w.over[i] = w.worst_busy > (u64)limits[i] * (SYSCLOCK_ARM11 / 1000);
    }
    add_window(to, &w);
}

/* The time since the last VSync or picture goes to steps. */
static void step_done(u64 now) {
    Times t;
    int i;
    t.all = now - vsync_start;
    t.disc = port_disc_waited() - vsync_disc;
    for (i = 0; i < PARTS; i++) {
        t.part[i] = now_picture.part[i] - at_vsync.part[i];
    }
    add_span(&steps, &t, 0);
    at_vsync = now_picture;
    vsync_start = now;
    vsync_disc = port_disc_waited();
}

static void next_picture(u64 now) {
    memset(&now_picture, 0, sizeof now_picture);
    memset(&at_vsync, 0, sizeof at_vsync);
    memset(&steps, 0, sizeof steps);
    picture_start = vsync_start = now;
    picture_disc = vsync_disc = port_disc_waited();
}

static u32 long_pictures; /* since the last line of log_beat */

/* A picture that took longer than the game gives it, at most 20 lines in five seconds. The game shows a battle's
 * for four vblanks, a movie's for as many as it asks VSync for, and one of a field or the world map for two.
 * While the picture doesn't change, it is the time between two VSyncs that is told, as "long wait". */
static int vsync_asked;

static void log_long(const char *what, const Times *t) {
    const PsxOverlay *mode = psx_overlay_by_id(psx_ovl_resident[0]);
    char text[200];
    int len, limit = (mode && port_strcmp(mode->path, "bin/battle/battle.ovl") == 0) || vsync_asked > 3 ? 67 : 34;
    vsync_asked = 0;
    if (busy(t) <= (u64)limit * (SYSCLOCK_ARM11 / 1000) || long_pictures++ >= 20) {
        return;
    }
    len = snprintf(text, sizeof text, "long %s in %s: %.1f ms = game %.1f list %.1f show %.1f gpu %.1f, disc %.1f of it\n", what,
                   mode ? port_strrchr(mode->path, '/') + 1 : "start", ms(busy(t)),
                   game_ms(t), ms(t->part[LIST]), ms(t->part[SHOW]), ms(t->part[GPU]), ms(t->disc));
    ctr_log_write(text, (size_t)len);
}

static void picture_done(void) {
    u64 now = svcGetSystemTick();
    now_picture.all = now - picture_start;
    now_picture.disc = port_disc_waited() - picture_disc;
    log_long("picture", &now_picture);
    add_span(&second, &now_picture, 1);
    next_picture(now);
}

/* --- the calls ------------------------------------------------------------------------------------ */

#define TIMED(name, params, args)                                                                                 \
    int __real_##name params;                                                                                     \
    int __wrap_##name params;                                                                                     \
    int __wrap_##name params {                                                                                    \
        Span s = begin(LIST, !drawing);                                                                           \
        int result;                                                                                               \
        drawing += s.on;                                                                                          \
        result = __real_##name args;                                                                              \
        drawing -= s.on;                                                                                          \
        end(&s);                                                                                                  \
        return result;                                                                                            \
    }
TIMED(DrawOTag, (void *ot), (ot))
TIMED(DrawOTagEnv, (void *ot, void *env), (ot, env))
TIMED(DrawPrim, (void *prim), (prim))
TIMED(DrawSync, (int mode), (mode))
TIMED(LoadImage, (void *rect, void *data), (rect, data))
TIMED(StoreImage, (void *rect, void *data), (rect, data))
TIMED(MoveImage, (void *rect, int x, int y), (rect, x, y))
TIMED(ClearImage, (void *rect, int r, int g, int b), (rect, r, g, b))
TIMED(PutDrawEnv, (void *env), (env))

void *__real_PutDispEnv(short *env);
void *__wrap_PutDispEnv(short *env);
/* A DISPENV starts with where the picture is in VRAM. */
void *__wrap_PutDispEnv(short *env) {
    static short shown[2];
    if (counts() && (env[0] != shown[0] || env[1] != shown[1])) {
        shown[0] = env[0];
        shown[1] = env[1];
        picture_done();
    }
    return __real_PutDispEnv(env);
}

/* The picture that a battle shows at once, and the one between (Psyz_3dsPresentNow and Psyz_3dsPresentLater). */
void __real_Psyz_3dsPresentNow(void);
void __wrap_Psyz_3dsPresentNow(void);
void __wrap_Psyz_3dsPresentNow(void) {
    Span s = begin(SHOW, 1);
    __real_Psyz_3dsPresentNow();
    end(&s);
}

int __real_Psyz_3dsPresentLater(int layer, unsigned int vblank);
int __wrap_Psyz_3dsPresentLater(int layer, unsigned int vblank);
int __wrap_Psyz_3dsPresentLater(int layer, unsigned int vblank) {
    Span s = begin(SHOW, 1);
    const int result = __real_Psyz_3dsPresentLater(layer, vblank);
    end(&s);
    return result;
}

static unsigned int missed;
static int was_away; /* since the last VSync */

unsigned int ctr_vblanks_missed(void) {
    return missed;
}

int __real_Psyz_VideoVSync(int mode);
int __wrap_Psyz_VideoVSync(int mode);
static int timed_vsync(int mode);
static unsigned int ahead;
static int was_real = 1, was_fast;

unsigned int ctr_vblanks_ahead(void) {
    return ahead;
}

int ctr_vblank_was_real(void) {
    return was_real;
}

/* The game goes faster than the vblanks: most of its own pass at once. When the work takes longer than the vblanks that are left, nothing is
 * waited for, and the game goes as fast as it can. */
static int fast_vsync(int mode) {
    static u32 due;
    const int vblanks = mode ? mode : 1, waits = port_speed_waits(vblanks);
    u32 now = C3D_FrameCounter(0);
    int result;
    ahead += (unsigned int)(vblanks - waits);
    was_real = waits > 0;
    missed = 0;
    if (!was_real) {
        return 0;
    }
    due = was_fast && !was_away ? due + (u32)waits : now + (u32)waits;
    was_fast = 1;
    port_smooth_vsync();
    ctr_bottom_between();
    port_sides_vsync();
    if ((s32)(now - due) > 1) {
        due = now;
    }
    if ((s32)(now - due) >= 0) {
        ctr_vsync_waits(0);
        result = timed_vsync(0);
        ctr_vsync_waits(1);
    } else {
        result = timed_vsync((int)(due - now));
    }
    missed = 0;
    return result;
}

int __wrap_Psyz_VideoVSync(int mode) {
    if (mode < 0) {
        return timed_vsync(mode) + (int)ahead;
    }
    if (mode != 1 && port_speed_fast()) {
        return fast_vsync(mode);
    }
    if (mode != 1) {
        was_real = 1;
        was_fast = 0;
        port_smooth_vsync();
        ctr_bottom_between();
        port_sides_vsync();
    }
    return timed_vsync(mode);
}

static int timed_vsync(int mode) {
    Span s = begin(SHOW, mode >= 0 && mode != 1);
    int result;
    static u32 last;
    if (s.on && mode > vsync_asked) {
        vsync_asked = mode;
    }
    in_vsync += s.on; /* the interrupt thread asks for the time with VSync(-1) */
    result = __real_Psyz_VideoVSync(mode);
    in_vsync -= s.on;
    if (s.on) {
        u32 now = C3D_FrameCounter(0), waited = mode > 0 ? (u32)mode : 1;
        missed = now - last > waited && !was_away ? now - last - waited : 0;
        was_away = 0;
        last = now;
    }
    end(&s);
    return result;
}

void __real_gspWaitForEvent(GSPGPU_Event id, bool next);
void __wrap_gspWaitForEvent(GSPGPU_Event id, bool next);
void __wrap_gspWaitForEvent(GSPGPU_Event id, bool next) {
    Span s = begin(IDLE, in_vsync);
    __real_gspWaitForEvent(id, next);
    end(&s);
}

bool __real_C3D_FrameBegin(u8 flags);
bool __wrap_C3D_FrameBegin(u8 flags);
bool __wrap_C3D_FrameBegin(u8 flags) {
    Span s = begin(GPU, 1);
    bool result = __real_C3D_FrameBegin(flags);
    end(&s);
    return result;
}

int ctr_flush_all;
void __real_C3D_FrameEnd(u8 flags);
void __wrap_C3D_FrameEnd(u8 flags);
/* Without GX_CMDLIST_FLUSH, citro3d flushes everything the GPU may read from the CPU's cache. */
void __wrap_C3D_FrameEnd(u8 flags) {
    __real_C3D_FrameEnd(ctr_flush_all ? flags & ~GX_CMDLIST_FLUSH : flags);
}

void __real_C3D_SyncTextureCopy(u32 *in, u32 indim, u32 *out, u32 outdim, u32 size, u32 flags);
void __wrap_C3D_SyncTextureCopy(u32 *in, u32 indim, u32 *out, u32 outdim, u32 size, u32 flags);
void __wrap_C3D_SyncTextureCopy(u32 *in, u32 indim, u32 *out, u32 outdim, u32 size, u32 flags) {
    Span s = begin(GPU, 1);
    __real_C3D_SyncTextureCopy(in, indim, out, outdim, size, flags);
    end(&s);
}

/* Waiting for the PC that plays (port/runtime/remote.c) isn't the console's work. */
static Span away;

void ctr_perf_away(void) {
    away = begin(OWN, 1);
}

void ctr_perf_back(void) {
    end(&away);
}

void ctr_perf_was_away(uint64_t ticks) {
    second_start += ticks;
    beat_start += ticks;
    was_away = 1;
}

/* --- what is told --------------------------------------------------------------------------------- */

static void log_memory(const char *when) {
    char text[128];
    extern char *fake_heap_end;
    extern char *sbrk(int);
    int n = snprintf(text, sizeof text, "memory %s: %u KB of heap free, %u KB of linear memory, %u KB of VRAM\n", when,
                     (unsigned)(((u32)(fake_heap_end - sbrk(0)) + mallinfo().fordblks) >> 10),
                     (unsigned)(linearSpaceFree() >> 10), (unsigned)(vramSpaceFree() >> 10));
    ctr_log_write(text, (size_t)n);
}

static void log_beat(double seconds) {
    static CtrAudioLoad audio_before;
    static PortDiscLoad disc_before;
    static u64 movie_before;
    const PsxOverlay *mode = psx_overlay_by_id(psx_ovl_resident[0]);
    const double n = beat.spans ? beat.spans : 1;
    const Times *t = &beat.sum, *w = &beat.worst;
    CtrAudioLoad audio;
    PortDiscLoad disc;
    u64 movie = ctr_movie_ticks();
    char text[640];
    int len;
    ctr_audio_load(&audio);
    port_disc_load(&disc);
    len = snprintf(text, sizeof text,
                   "perf %s: %.1f pictures/s %.1f vblanks/s | busy %.1f ms worst %.1f = game %.1f/%.1f list %.1f/%.1f "
                   "show %.1f/%.1f gpu %.1f/%.1f | over 17/34/67 ms: %lu/%lu/%lu | GPU draws %.1f ms worst %.1f | "
                   "core 2: sound %.1f%% (tick worst %.2f ms) movie %.1f%% | sound late %lu dropped %lu | "
                   "disc %lu reads %lu KB %.1f ms worst %.1f, waited %.1f\n",
                   mode ? port_strrchr(mode->path, '/') + 1 : "start", beat.pictures / seconds, beat.vblanks / seconds,
                   ms(busy(t)) / n, ms(beat.worst_busy), game_ms(t) / n, game_ms(w), ms(t->part[LIST]) / n,
                   ms(w->part[LIST]), ms(t->part[SHOW]) / n, ms(w->part[SHOW]), ms(t->part[GPU]) / n, ms(w->part[GPU]),
                   beat.over[0], beat.over[1], beat.over[2], beat.vblanks ? beat.gpu_sum / beat.vblanks : 0.0,
                   beat.gpu_worst, ms(audio.ticks - audio_before.ticks) / seconds / 10.0, ms(audio.longest),
                   ms(movie - movie_before) / seconds / 10.0, audio.late - audio_before.late,
                   audio.dropped - audio_before.dropped, disc.reads - disc_before.reads,
                   (disc.bytes - disc_before.bytes) >> 10, ms(disc.ticks - disc_before.ticks), ms(disc.longest),
                   ms(disc.waited - disc_before.waited));
    ctr_log_write(text, (size_t)len < sizeof text ? (size_t)len : sizeof text - 1);
    audio_before = audio;
    disc_before = disc;
    movie_before = movie;
}

static void show_foot(double seconds) {
    const double n = second.spans ? second.spans : 1;
    char text[160];
    PrintConsole *before;
    int len = snprintf(text, sizeof text,
                       "\x1b[1;1H\x1b[33m%5.1f pictures/s %5.1f vblanks/s\x1b[0m\x1b[K"
                       "\x1b[2;1Hbusy %5.1f ms worst %5.1f, GPU %5.1f\x1b[K",
                       second.pictures / seconds, second.vblanks / seconds, ms(busy(&second.sum)) / n,
                       ms(second.worst_busy), second.vblanks ? second.gpu_sum / second.vblanks : 0.0);
    before = consoleSelect(&foot);
    ctr_screen_write(text, (size_t)len);
    consoleSelect(before);
    /* the console flushes the CPU's cache at the end of a line only, and the LCD reads memory */
    svcFlushProcessDataCache(CUR_PROCESS_HANDLE, (u32)gfxGetFramebuffer(GFX_BOTTOM, GFX_LEFT, NULL, NULL), 320 * 240 * 2);
}

void ctr_perf_start(void) {
    PrintConsole *log = consoleSelect(&foot);
    foot = *log;
    consoleSetWindow(&foot, 0, ctr_log_rows() - 2, 40, 2);
    consoleSetWindow(log, 0, 6, 40, ctr_log_rows() - 8); /* PSY-Z's statistics have the first six rows */
    consoleSelect(log);
    log_memory("at the start");
    game = getThreadLocalStorage();
    picture_start = vsync_start = second_start = beat_start = svcGetSystemTick();
}

void ctr_perf_vsync(void) {
    static int first = 1;
    static u32 beats;
    Span s;
    u64 now;
    float drew;
    if (!counts()) {
        return;
    }
    now = svcGetSystemTick();
    step_done(now);
    if (now - picture_start > SYSCLOCK_ARM11 / 4) {
        add_window(&second, &steps);
        log_long("wait", &steps.worst);
        next_picture(now);
    }
    s = begin(OWN, 1);
    now = s.start;
    if (first) {
        first = 0;
        log_memory("with the renderer");
    }
    drew = C3D_GetDrawingTime();
    second.vblanks++;
    second.gpu_sum += drew;
    if (drew > second.gpu_worst) {
        second.gpu_worst = drew;
    }
    if (now - second_start >= SYSCLOCK_ARM11) {
        show_foot(ms(now - second_start) / 1000.0);
        add_window(&beat, &second);
        memset(&second, 0, sizeof second);
        second_start = now;
        if (now - beat_start >= 5ULL * SYSCLOCK_ARM11) {
            log_beat(ms(now - beat_start) / 1000.0);
            long_pictures = 0;
            memset(&beat, 0, sizeof beat);
            beat_start = now;
            if (++beats % 12 == 0) {
                log_memory("now");
            }
        }
    }
    end(&s);
}
