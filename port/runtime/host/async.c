/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The worker threads (runtime.h) on the host.
 */
#include <pthread.h>

#include "../runtime.h"

static struct Worker {
    void (*fn)(void *); /* NULL: nothing to do */
    void *arg;
    int state; /* 1: it runs, -1: it couldn't be made */
} workers[PORT_WORKER_COUNT];
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t changed = PTHREAD_COND_INITIALIZER;

static void *worker_main(void *arg) {
    struct Worker *w = arg;
    pthread_mutex_lock(&lock);
    while (1) {
        while (!w->fn) {
            pthread_cond_wait(&changed, &lock);
        }
        pthread_mutex_unlock(&lock);
        w->fn(w->arg);
        pthread_mutex_lock(&lock);
        w->fn = NULL;
        pthread_cond_broadcast(&changed);
    }
    return NULL;
}

void plat_async_wait(PortWorker worker) {
    pthread_mutex_lock(&lock);
    while (workers[worker].fn) {
        pthread_cond_wait(&changed, &lock);
    }
    pthread_mutex_unlock(&lock);
}

int plat_async(PortWorker worker, void (*fn)(void *), void *arg) {
    struct Worker *w = &workers[worker];
    if (!w->state) {
        pthread_t thread;
        w->state = pthread_create(&thread, NULL, worker_main, w) == 0 ? 1 : -1;
    }
    if (w->state < 0) {
        return 0;
    }
    plat_async_wait(worker);
    pthread_mutex_lock(&lock);
    w->arg = arg;
    w->fn = fn;
    pthread_cond_broadcast(&changed);
    pthread_mutex_unlock(&lock);
    return 1;
}
