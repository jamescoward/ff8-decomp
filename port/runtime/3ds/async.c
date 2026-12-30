/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The worker threads (runtime.h) on the 3DS.
 *
 * The movies' is on core 2, which only a New 3DS has and gives the application whole. PSY-Z's sound
 * thread is there too, above it: a sound buffer is short work with a deadline, and a picture can wait
 * for it. An old 3DS doesn't have this worker.
 *
 * The disc's is on the game's core, above the game: it runs only to ask for a read and when one comes
 * back.
 *
 * The autosaves' is on core 2 below the others, beside the thread that writes the log: it can wait.
 *
 * Adapted from ff9-3ds port/3ds/async.c (https://github.com/maurizi/ff9-3ds, commit c38de6b),
 * GPL-3.0-or-later: its movie worker and I/O thread, without the old 3DS's share of core 1.
 */
#include <3ds.h>
#include <stdlib.h>

#include "../runtime.h"
#include "ctr.h"

static struct Worker {
    int tried;
    Thread thread;
    LightEvent go, done;
    void (*volatile fn)(void *);
    void *volatile arg;
    volatile int busy, quit, rests;
    volatile u64 ticks;
} workers[PORT_WORKER_COUNT];

static const char *const names[PORT_WORKER_COUNT] = {"movie", "disc", "save"};

static void worker_main(void *arg) {
    struct Worker *w = arg;
    ctr_watch_thread(names[w - workers]);
    while (1) {
        u64 start;
        LightEvent_Wait(&w->go);
        if (w->quit) {
            break;
        }
        start = svcGetSystemTick();
        w->fn(w->arg);
        w->ticks += svcGetSystemTick() - start;
        __sync_synchronize();
        w->busy = 0;
        LightEvent_Signal(&w->done);
    }
}

uint64_t ctr_movie_ticks(void) {
    return workers[PORT_WORKER_MOVIE].ticks;
}

/* On a worker, between two pieces of its work. */
void plat_rest_point(PortWorker worker) {
    struct Worker *w = &workers[worker];
    w->rests = 1;
    ctr_rest_wait();
    w->rests = 0;
    ctr_rest_ran(CTR_RAN_DISC);
}

int ctr_workers_rest(int ms) {
    int i;
    svcSleepThread(5000000); /* one that was just past the point waits at the next, and the sound's thread wakes up every 2 ms */
    for (i = 0; i < PORT_WORKER_COUNT; i++) {
        while (workers[i].busy && !workers[i].rests) {
            if (ms-- <= 0) {
                return 0;
            }
            svcSleepThread(1000000);
        }
    }
    return 1;
}

/* The program can't end while a thread of its own still runs. */
static void stop_workers(void) {
    int i;
    port_log("closing: stopping the workers\n");
    ctr_rest_over();
    for (i = 0; i < PORT_WORKER_COUNT; i++) {
        struct Worker *w = &workers[i];
        if (w->thread) {
            plat_async_wait(i);
            w->quit = 1;
            LightEvent_Signal(&w->go);
            threadJoin(w->thread, U64_MAX);
            threadFree(w->thread);
            w->thread = NULL;
        }
    }
}

static void start_worker(PortWorker worker) {
    static int stops;
    struct Worker *w = &workers[worker];
    s32 priority = 0x30;
    LightEvent_Init(&w->go, RESET_ONESHOT);
    LightEvent_Init(&w->done, RESET_ONESHOT);
    svcGetThreadPriority(&priority, CUR_THREAD_HANDLE);
    if (worker == PORT_WORKER_DISC) {
        w->thread = threadCreate(worker_main, w, 8 * 1024, priority - 1, 0, false);
    } else if (ctr_is_new3ds()) {
        w->thread = threadCreate(worker_main, w, 32 * 1024, worker == PORT_WORKER_SAVE ? 0x3F : priority, 2, false);
    }
    port_log("async: %s worker %s\n", names[worker], w->thread ? "started" : "not started");
    if (w->thread && !stops++) {
        atexit(stop_workers);
    }
}

void plat_async_wait(PortWorker worker) {
    struct Worker *w = &workers[worker];
    while (w->busy) {
        LightEvent_Wait(&w->done);
    }
    __sync_synchronize();
}

int plat_async(PortWorker worker, void (*fn)(void *), void *arg) {
    struct Worker *w = &workers[worker];
    if (!w->tried) {
        w->tried = 1;
        start_worker(worker);
    }
    if (!w->thread) {
        return 0;
    }
    plat_async_wait(worker);
    w->fn = fn;
    w->arg = arg;
    w->busy = 1;
    __sync_synchronize();
    LightEvent_Signal(&w->go);
    return 1;
}
