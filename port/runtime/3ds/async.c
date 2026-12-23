/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The worker thread (runtime.h) on the 3DS: on core 2, which only a New 3DS has and gives the
 * application whole. PSY-Z's sound thread is there too, above it: a sound buffer is short work with
 * a deadline, and the worker's jobs can wait for it. An old 3DS has no worker.
 *
 * Adapted from ff9-3ds port/3ds/async.c (https://github.com/maurizi/ff9-3ds, commit c38de6b),
 * GPL-3.0-or-later: its movie worker, without the old 3DS's share of core 1.
 */
#include <3ds.h>
#include <stdlib.h>

#include "ctr.h"

/* runtime.h's, whose other declarations need no libctru. */
int plat_async(void (*fn)(void *), void *arg);
void plat_async_wait(void);
void port_log(const char *fmt, ...) __attribute__((format(printf, 1, 2)));

static Thread worker;
static LightEvent go, done;
static void (*volatile job_fn)(void *);
static void *volatile job_arg;
static volatile int busy, quit;

static void worker_main(void *unused) {
    while (1) {
        LightEvent_Wait(&go);
        if (quit) {
            break;
        }
        job_fn(job_arg);
        __sync_synchronize();
        busy = 0;
        LightEvent_Signal(&done);
    }
}

/* The program can't end while a thread of its own still runs. */
static void stop_worker(void) {
    plat_async_wait();
    quit = 1;
    LightEvent_Signal(&go);
    threadJoin(worker, U64_MAX);
    threadFree(worker);
    worker = NULL;
}

static void start_worker(void) {
    s32 priority = 0x30;
    LightEvent_Init(&go, RESET_ONESHOT);
    LightEvent_Init(&done, RESET_ONESHOT);
    svcGetThreadPriority(&priority, CUR_THREAD_HANDLE);
    if (ctr_is_new3ds()) {
        worker = threadCreate(worker_main, NULL, 32 * 1024, priority, 2, false);
    }
    port_log("async: %s\n", worker ? "worker on core 2" : "no worker");
    if (worker) {
        atexit(stop_worker);
    }
}

void plat_async_wait(void) {
    while (busy) {
        LightEvent_Wait(&done);
    }
    __sync_synchronize();
}

int plat_async(void (*fn)(void *), void *arg) {
    static int tried;
    if (!tried) {
        tried = 1;
        start_worker();
    }
    if (!worker) {
        return 0;
    }
    plat_async_wait();
    job_fn = fn;
    job_arg = arg;
    busy = 1;
    __sync_synchronize();
    LightEvent_Signal(&go);
    return 1;
}
