/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The worker thread (runtime.h) on the host.
 */
#include <pthread.h>

#include "../runtime.h"

static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t changed = PTHREAD_COND_INITIALIZER;
static void (*job_fn)(void *);
static void *job_arg;

static void *worker_main(void *unused) {
    pthread_mutex_lock(&lock);
    while (1) {
        while (!job_fn) {
            pthread_cond_wait(&changed, &lock);
        }
        pthread_mutex_unlock(&lock);
        job_fn(job_arg);
        pthread_mutex_lock(&lock);
        job_fn = NULL;
        pthread_cond_broadcast(&changed);
    }
    return NULL;
}

void plat_async_wait(void) {
    pthread_mutex_lock(&lock);
    while (job_fn) {
        pthread_cond_wait(&changed, &lock);
    }
    pthread_mutex_unlock(&lock);
}

int plat_async(void (*fn)(void *), void *arg) {
    static int state; /* 1: the worker runs, -1: it couldn't be made */
    if (!state) {
        pthread_t worker;
        state = pthread_create(&worker, NULL, worker_main, NULL) == 0 ? 1 : -1;
        port_log("async: %s\n", state == 1 ? "worker started" : "no worker");
    }
    if (state < 0) {
        return 0;
    }
    plat_async_wait();
    pthread_mutex_lock(&lock);
    job_arg = arg;
    job_fn = fn;
    pthread_cond_broadcast(&changed);
    pthread_mutex_unlock(&lock);
    return 1;
}
