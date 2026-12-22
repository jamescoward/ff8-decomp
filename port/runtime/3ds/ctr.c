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
#include <stdio.h>
#include <string.h>
#include <sys/iosupport.h>

#include "ctr.h"

/* --- the log -------------------------------------------------------------------------------------- */

static const devoptab_t *stderr_prev;
static devoptab_t stderr_tee;
static FILE *log_file;
static char line[256];
static size_t line_len;

static void flush_line(void) {
    if (line_len) {
        svcOutputDebugString(line, (s32)line_len);
        line_len = 0;
    }
}

static ssize_t tee_write(struct _reent *r, void *fd, const char *ptr, size_t len) {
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
    if (log_file) {
        fwrite(ptr, 1, len, log_file);
        fflush(log_file);
    }
    return stderr_prev && stderr_prev->write_r ? stderr_prev->write_r(r, fd, ptr, len) : (ssize_t)len;
}

/* A data or prefetch abort or an undefined instruction on the game's thread: where, into the log, then
 * the system's handler. It has a stack of its own, since the faulting thread's may be what went wrong. */
static u8 exception_stack[16 * 1024] __attribute__((aligned(8)));

static void __attribute__((noreturn)) on_exception(ERRF_ExceptionInfo *e, CpuRegisters *r) {
    static const char *const names[4] = {"prefetch abort", "data abort", "undefined instruction", "VFP"};
    static volatile int inside;
    if (!inside++) {
        fprintf(stderr, "fatal: %s at pc %08lx lr %08lx sp %08lx, address %08lx\n",
                e->type < 4 ? names[e->type] : "exception", (unsigned long)r->pc, (unsigned long)r->lr,
                (unsigned long)r->sp, (unsigned long)e->far);
        fprintf(stderr, "fatal: r0 %08lx r1 %08lx r2 %08lx r3 %08lx r4 %08lx r5 %08lx\n", (unsigned long)r->r[0],
                (unsigned long)r->r[1], (unsigned long)r->r[2], (unsigned long)r->r[3], (unsigned long)r->r[4],
                (unsigned long)r->r[5]);
        flush_line();
    }
    svcBreak(USERBREAK_PANIC);
    for (;;) {
    }
}

void ctr_log_init(const char *path) {
    log_file = fopen(path, "w");
    stderr_prev = devoptab_list[STD_ERR];
    stderr_tee = *stderr_prev;
    stderr_tee.write_r = tee_write;
    devoptab_list[STD_ERR] = &stderr_tee;
    threadOnException(on_exception, exception_stack + sizeof exception_stack, WRITE_DATA_TO_HANDLER_STACK);
    if (!log_file) {
        fprintf(stderr, "can't write %s: the log goes to the screen only\n", path);
    }
}

void ctr_log_close(void) {
    if (log_file) {
        fclose(log_file);
        log_file = NULL;
    }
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

void ctr_wait_for_start(void) {
    fputs("\nstopped. START: exit\n", stderr);
    while (aptMainLoop()) {
        hidScanInput();
        if (hidKeysDown() & KEY_START) {
            break;
        }
        gspWaitForVBlank();
    }
}
