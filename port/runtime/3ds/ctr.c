/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The 3DS program's libctru side (ctr.h): the log, the check that psx_ram is mapped, and the wait
 * after a fatal stop. PSY-Z's 3DS platform has already set up the screens, the clock, the data
 * folder and the arena when main runs (psyz/src/3ds/3ds_os.c).
 *
 * The exception handler is adapted from ff9-3ds port/3ds/platform.c (https://github.com/maurizi/ff9-3ds,
 * commit 41c3c74), GPL-3.0-or-later.
 */
#include <3ds.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/iosupport.h>
#include <unistd.h>

#include <psyz/input.h>

#include "../runtime.h"
#include "ctr.h"

/* --- the log -------------------------------------------------------------------------------------- */

/* A write to the SD card can take the console many milliseconds, and what isn't flushed is lost when it is
 * switched off after a crash. So the lines go into a ring, and a thread on core 2, below everything
 * else there, writes and flushes them. Without that thread, or when the ring is full, whoever logs does. */
#define RING 0x8000u
static const devoptab_t *stderr_prev;
static devoptab_t stderr_tee;
static FILE *log_file;
static char line[256];
static size_t line_len;
static char ring[RING];
static volatile u32 ring_head, ring_tail;
static LightLock ring_lock, file_lock;
static LightEvent ring_filled;
static Thread log_thread;
static volatile int log_quit;

static void flush_line(void) {
    if (line_len) {
        svcOutputDebugString(line, (s32)line_len);
        line_len = 0;
    }
}

/* With file_lock held. */
static void write_ring(void) {
    u32 tail = ring_tail, head = ring_head;
    if (tail == head) {
        return;
    }
    __sync_synchronize();
    while (tail != head) {
        u32 at = tail % RING, n = head - tail < RING - at ? head - tail : RING - at;
        if (log_file) {
            fwrite(ring + at, 1, n, log_file);
        }
        tail += n;
    }
    ring_tail = tail;
    if (log_file) {
        fflush(log_file);
        fsync(fileno(log_file)); /* the file's size too, so that nothing is lost without power */
    }
}

static void drain(void) {
    LightLock_Lock(&file_lock);
    write_ring();
    LightLock_Unlock(&file_lock);
}

static void log_main(void *arg) {
    ctr_watch_thread("log");
    while (!log_quit) {
        LightEvent_Wait(&ring_filled);
        drain();
        svcSleepThread(100000000); /* lines that come together are written together */
    }
}

static void to_debug_log(const char *ptr, size_t len) {
    size_t i;
    for (i = 0; i < len; i++) {
        if (ptr[i] == '\n') {
            flush_line();
        } else if (ptr[i] != '\r') {
            if (line_len == sizeof line) {
                flush_line();
            }
            line[line_len++] = ptr[i];
        }
    }
}

static void to_ring(const char *ptr, size_t len) {
    size_t i;
    for (i = 0; i < len; i++) {
        if (ring_head - ring_tail == RING) {
            drain();
        }
        ring[ring_head % RING] = ptr[i];
        __sync_synchronize();
        ring_head++;
    }
}

void ctr_log_write(const char *ptr, size_t len) {
    LightLock_Lock(&ring_lock);
    to_debug_log(ptr, len);
    to_ring(ptr, len);
    LightLock_Unlock(&ring_lock);
    if (log_thread) {
        LightEvent_Signal(&ring_filled);
    } else {
        drain();
    }
}

static ssize_t tee_write(struct _reent *r, void *fd, const char *ptr, size_t len) {
    ctr_log_write(ptr, len);
    return stderr_prev && stderr_prev->write_r ? stderr_prev->write_r(r, fd, ptr, len) : (ssize_t)len;
}

void ctr_screen_write(const char *text, size_t len) {
    if (stderr_prev && stderr_prev->write_r) {
        stderr_prev->write_r(_REENT, NULL, text, len);
    }
}

/* --- crashes -------------------------------------------------------------------------------------- */

#define EXCEPTION_STACK 0x2000
static __thread const char *thread_name; /* once its exceptions are handled */
extern char __exidx_start[];
#define CODE 0x00100000u

/* The locks' holder may be the thread that crashed, or stay stopped: half a second, then without. */
static int lock_soon(LightLock *lock) {
    int i;
    for (i = 0; i < 50; i++) {
        if (LightLock_TryLock(lock) == 0) {
            return 1;
        }
        svcSleepThread(10000000);
    }
    return 0;
}

static void crash_log_list(const char *fmt, va_list ap) {
    static char text[256];
    int n = vsnprintf(text, sizeof text, fmt, ap);
    if (n > (int)sizeof text - 1) {
        n = sizeof text - 1;
    }
    to_debug_log(text, (size_t)n);
    if (ring_head - ring_tail + (u32)n <= RING) {
        to_ring(text, (size_t)n);
    }
    ctr_screen_write(text, (size_t)n);
}

static void crash_log(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    crash_log_list(fmt, ap);
    va_end(ap);
}

/* The words on the stack that point after a call in the program: the functions that were running, the
 * innermost first, with some that ran before. addr2line finds them in the build's ff8.elf. */
static void log_calls(const char *word, u32 sp) {
    MemInfo memory;
    PageInfo page;
    u32 end;
    int found = 0;
    sp &= ~3u;
    if (R_FAILED(svcQueryMemory(&memory, &page, sp)) || !(memory.perm & MEMPERM_READ)) {
        return;
    }
    end = memory.base_addr + memory.size;
    crash_log("%s: calls", word);
    for (; sp < end && found < 24; sp += 4) {
        u32 at = *(u32 *)sp;
        if (at > CODE && at < (u32)__exidx_start && !(at & 3)) {
            u32 call = ((u32 *)at)[-1];
            if ((call & 0x0F000000) == 0x0B000000 || (call & 0x0FFFFFF0) == 0x012FFF30) {
                crash_log(" %08lx", (unsigned long)at);
                found++;
            }
        }
    }
    crash_log("\n");
}

typedef struct {
    int ring, file;
} Held;

static Held hold_soon(void) {
    Held held;
    held.ring = lock_soon(&ring_lock);
    held.file = lock_soon(&file_lock);
    return held;
}

static void let_go(Held held) {
    if (held.file) {
        LightLock_Unlock(&file_lock);
    }
    if (held.ring) {
        LightLock_Unlock(&ring_lock);
    }
}

void ctr_log_now(const char *fmt, ...) {
    Held held = hold_soon();
    va_list ap;
    va_start(ap, fmt);
    crash_log_list(fmt, ap);
    va_end(ap);
    if (held.file) { /* else the C library's own lock on the file may be held too, and this would wait for good */
        write_ring();
    }
    let_go(held);
}

void ctr_log_calls(const char *word, uint32_t sp) {
    Held held = hold_soon();
    log_calls(word, sp);
    if (held.file) {
        write_ring();
    }
    let_go(held);
}

/* A data or prefetch abort or an undefined instruction on a thread of the program: where, into the log. A run for a PC
 * then restarts the console (agent.c). Otherwise, once START is pressed, the system ends the program: Luma3DS shows
 * its own screen. The handler has a stack of its own, since the faulting thread's may be what went wrong. */
static void __attribute__((noreturn)) on_exception(ERRF_ExceptionInfo *e, CpuRegisters *r) {
    static const char *const names[4] = {"prefetch abort", "data abort", "undefined instruction", "VFP"};
    static void *volatile crashed;
    void *self = getThreadLocalStorage(), *first = __sync_val_compare_and_swap(&crashed, NULL, self);
    Held held;
    int i;
    if (first == self) {
        ctr_agent_crashed();
        svcBreak(USERBREAK_PANIC); /* in here */
    }
    while (first) { /* another thread has crashed already, and ends the program */
        svcSleepThread(1000000000);
    }
    ctr_agent_crashing();
    held = hold_soon();
    crash_log("fatal: %s in the %s thread at pc %08lx lr %08lx sp %08lx, address %08lx, status %08lx\n",
              e->type < 4 ? names[e->type] : "exception", thread_name ? thread_name : "unnamed", (unsigned long)r->pc,
              (unsigned long)r->lr, (unsigned long)r->sp, (unsigned long)e->far, (unsigned long)e->fsr);
    for (i = 0; i < 13; i++) {
        crash_log("%sr%d %08lx", i % 7 ? " " : "fatal: ", i, (unsigned long)r->r[i]);
        if (i == 6 || i == 12) {
            crash_log("\n");
        }
    }
    write_ring();
    log_calls("fatal", r->sp);
    write_ring();
    let_go(held);
    ctr_agent_crashed();
    crash_log("\nThe program crashed. The log is saved.\nSTART: end it (Luma3DS may show a screen of its own)\n");
    ctr_bottom_log_only();
    while (1) {
        hidScanInput();
        if (hidKeysDown() & KEY_START) {
            break;
        }
        svcSleepThread(16000000);
    }
    while (1) {
        svcBreak(USERBREAK_PANIC);
    }
}

void ctr_watch_thread(const char *name) {
    u8 *stack;
    if (thread_name) {
        return;
    }
    thread_name = name;
    stack = malloc(EXCEPTION_STACK);
    if (stack) {
        threadOnException(on_exception, stack + EXCEPTION_STACK, WRITE_DATA_TO_HANDLER_STACK);
    }
}

static aptHookCookie apt_cookie;
static int log_open;

/* The HOME Menu and sleep, into the log only: the screens are being handed over. APTHOOK_ONEXIT isn't here, since it
 * comes after the log is closed. */
static void on_apt(APT_HookType type, void *arg) {
    const char *text = type == APTHOOK_ONSUSPEND   ? "system: the HOME Menu opens\n"
                       : type == APTHOOK_ONRESTORE ? "system: back from the HOME Menu\n"
                       : type == APTHOOK_ONSLEEP   ? "system: the console goes to sleep\n"
                       : type == APTHOOK_ONWAKEUP  ? "system: the console wakes up\n"
                                                   : "";
    (void)arg;
    ctr_log_write(text, strlen(text));
}

void ctr_log_init(const char *path) {
    LightLock_Init(&ring_lock);
    LightLock_Init(&file_lock);
    LightEvent_Init(&ring_filled, RESET_ONESHOT);
    ctr_watch_thread("game");
    log_file = fopen(path, "w");
    if (ctr_is_new3ds()) {
        log_thread = threadCreate(log_main, NULL, 8 * 1024, 0x3F, 2, false);
    }
    aptHook(&apt_cookie, on_apt, NULL);
    log_open = 1;
    stderr_prev = devoptab_list[STD_ERR];
    stderr_tee = *stderr_prev;
    stderr_tee.write_r = tee_write;
    devoptab_list[STD_ERR] = &stderr_tee;
    if (!log_file) {
        fprintf(stderr, "can't write %s: the log goes to the screen only\n", path);
    }
}

/* The last step of closing that the log can show (audio.c). */
void ctr_log_close(void) {
    if (!log_open) { /* the start menu ends the program before there is a log */
        return;
    }
    log_open = 0;
    aptUnhook(&apt_cookie);
    if (log_thread) {
        log_quit = 1;
        LightEvent_Signal(&ring_filled);
        threadJoin(log_thread, U64_MAX);
        threadFree(log_thread);
        log_thread = NULL;
    }
    drain();
    if (log_file) {
        fclose(log_file);
        log_file = NULL;
    }
}

uint64_t plat_ticks(void) {
    return svcGetSystemTick();
}

unsigned int plat_ms(uint64_t ticks) {
    return (unsigned int)(ticks / (SYSCLOCK_ARM11 / 1000));
}

/* --- memory --------------------------------------------------------------------------------------- */

extern char *fake_heap_start;

int ctr_heap_reserved(uintptr_t base, size_t size) {
    return base == OS_HEAP_AREA_BEGIN && (uintptr_t)fake_heap_start >= base + size;
}

int ctr_is_new3ds(void) {
    bool n3ds = false;
    APT_CheckNew3DS(&n3ds);
    return n3ds;
}

/* The game confirms with Cross and goes back with Triangle, so A is Cross and B is Triangle, as in other 3DS
 * games. The game's own settings screen changes them from here as it does on the PS1. */
void ctr_set_buttons(void) {
    static const Psyz3dsButton map[] = {
        {KEY_A, 0x0040},     /* Cross: confirm, talk */
        {KEY_B, 0x0010},     /* Triangle: go back */
        {KEY_X, 0x0020},     /* Circle: the menu */
        {KEY_Y, 0x0080},     /* Square: a game of cards */
        {KEY_L, 0x0004},     {KEY_R, 0x0008},     /* L1, R1 */
        {KEY_ZL, 0x0001},    {KEY_ZR, 0x0002},    /* L2, R2 */
        {KEY_START, 0x0800}, {KEY_SELECT, 0x0100},
        {KEY_DUP, 0x1000},   {KEY_DRIGHT, 0x2000}, {KEY_DDOWN, 0x4000}, {KEY_DLEFT, 0x8000},
    };
    Psyz_3dsSetButtons(map, sizeof map / sizeof map[0]);
}

unsigned int ctr_circle_pad(void) {
    circlePosition at; /* up to about 156 each way */
    hidCircleRead(&at);
    return (at.dy > 60 ? 0x1000u : 0) | (at.dx > 60 ? 0x2000u : 0) | (at.dy < -60 ? 0x4000u : 0) |
           (at.dx < -60 ? 0x8000u : 0);
}

void ctr_wait_for_start(void) {
    fputs("\nstopped. START: exit\n", stderr);
    ctr_bottom_log_only();
    while (aptMainLoop()) {
        hidScanInput();
        if (hidKeysDown() & KEY_START) {
            break;
        }
        gspWaitForVBlank();
    }
}
