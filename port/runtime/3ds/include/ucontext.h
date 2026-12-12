/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The part of <ucontext.h> that port/sdk/psyq.c's threads use (OpenTh, ChangeTh), for the 3DS,
 * whose C library has none: getcontext before makecontext with no arguments, and swapcontext.
 * A context holds what the ARM calling convention keeps across a call: r4 to r11, sp, lr and d8 to
 * d15. The switch itself is in port/runtime/3ds/context.c.
 */
#ifndef PORT_3DS_UCONTEXT_H
#define PORT_3DS_UCONTEXT_H

#include <stddef.h>
#include <stdint.h>

typedef struct ucontext {
    uint32_t core[10];  /* r4-r11, sp, lr: swapcontext's layout */
    uint64_t vfp[8];    /* d8-d15 */
    struct {
        void *ss_sp;
        size_t ss_size;
    } uc_stack;
    struct ucontext *uc_link; /* must be NULL: a thread's function never returns */
} ucontext_t;

/* Runs the function makecontext gave in r4 (context.c). */
void port_ctx_start(void);

static inline int getcontext(ucontext_t *ctx) {
    unsigned char *p = (unsigned char *)ctx;
    size_t i;
    for (i = 0; i < sizeof *ctx; i++) {
        p[i] = 0;
    }
    return 0;
}

/* Only makecontext(ctx, fn, 0): the function takes no arguments. */
static inline void makecontext(ucontext_t *ctx, void (*fn)(void), int argc, ...) {
    uintptr_t top = ((uintptr_t)ctx->uc_stack.ss_sp + ctx->uc_stack.ss_size) & ~(uintptr_t)7;
    (void)argc;
    ctx->core[0] = (uint32_t)(uintptr_t)fn;
    ctx->core[8] = (uint32_t)top;
    ctx->core[9] = (uint32_t)(uintptr_t)port_ctx_start;
}

int swapcontext(ucontext_t *from, const ucontext_t *to);

#endif
