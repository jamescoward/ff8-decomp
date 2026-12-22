/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The names the decompilation's port build leaves to the runtime (docs/port-design.md sections 4
 * and 6), and the runtime's messages.
 */
#include <stdarg.h>
#include <stdio.h>

#include "runtime.h"

/* Battle threads point $gp at the scratchpad (port_common.h's GP_ macros). The PS1 starts it at
 * 0x1F800390 (AGENTS.md). */
uint32_t port_gp;

/* The file id of the overlay loaded in each slot, 0 for none (gen_link.py's trampolines read it). */
uint16_t psx_ovl_resident[PSX_SLOT_COUNT];

int port_missing_continue;

void port_log(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
}

void port_fatal(const char *fmt, ...) {
    va_list ap;
    fputs("fatal: ", stderr);
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
    fputc('\n', stderr);
    plat_exit(1);
}

void port_copy(void *dst, const void *src, size_t n) {
    unsigned char *d = dst;
    const unsigned char *s = src;
    while (n--) {
        *d++ = *s++;
    }
}

void port_zero(void *dst, size_t n) {
    unsigned char *d = dst;
    while (n--) {
        *d++ = 0;
    }
}

size_t port_strlen(const char *s) {
    size_t n = 0;
    while (s[n]) {
        n++;
    }
    return n;
}

int port_memcmp(const void *a, const void *b, size_t n) {
    const unsigned char *x = a, *y = b;
    for (; n; n--, x++, y++) {
        if (*x != *y) {
            return *x - *y;
        }
    }
    return 0;
}

int port_strncmp(const char *a, const char *b, size_t n) {
    for (; n; n--, a++, b++) {
        if (*a != *b || *a == '\0') {
            return (unsigned char)*a - (unsigned char)*b;
        }
    }
    return 0;
}

int port_strcmp(const char *a, const char *b) {
    return port_strncmp(a, b, (size_t)-1);
}

char *port_strchr(const char *s, int c) {
    for (;; s++) {
        if (*s == (char)c) {
            return (char *)s;
        }
        if (*s == '\0') {
            return NULL;
        }
    }
}

char *port_strrchr(const char *s, int c) {
    const char *last = NULL;
    for (;; s++) {
        if (*s == (char)c) {
            last = s;
        }
        if (*s == '\0') {
            return (char *)last;
        }
    }
}

void psx_bad_overlay_call(const char *tramp) {
    int i;
    fprintf(stderr, "fatal: %s called with no matching overlay resident (slots:", tramp);
    for (i = 0; i < PSX_SLOT_COUNT; i++) {
        fprintf(stderr, " %u", psx_ovl_resident[i]);
    }
    fputs(")\n", stderr);
    plat_exit(1);
}

uint32_t port_missing_call(const char *name) {
    /* each stub's name is its own string: logged once, by its address */
    static const char *seen[1024];
    static unsigned int nseen;
    unsigned int i;
    if (!port_missing_continue) {
        port_fatal("the game called %s, which has no C yet", name);
    }
    for (i = 0; i < nseen; i++) {
        if (seen[i] == name) {
            return 0;
        }
    }
    if (nseen < sizeof seen / sizeof seen[0]) {
        seen[nseen++] = name;
    }
    port_log("missing: %s (returns 0 from now on)\n", name);
    return 0;
}

/* --- hardware registers (port_mem.h's PSX_HW) ---------------------------------------------------- */

/* The SPU's registers, 0x1F801C00-0x1F801FFF: a plain register file until the emulated SPU
 * takes them over (docs/port-plan.md D3). */
static uint16_t spu_regs[0x200];

/* DMA channel 1 (MDEC out) control, which src/movie/movie.c polls: always idle, since a
 * strip is there when DecDCTout returns (port/sdk/press.c, docs/port-design.md section 4). */
static uint32_t mdec_out_chcr;

unsigned int port_hw_addr(unsigned int addr) {
    if (addr >= 0x1F801C00u && addr < 0x1F802000u) {
        /* the low bits, not addr - 0x1F801C00: see PSX_HW (port_mem.h) */
        return (unsigned int)(uintptr_t)spu_regs + (addr & 0x3FFu);
    }
    if (addr == 0x1F801098u) {
        mdec_out_chcr = 0;
        return (unsigned int)(uintptr_t)&mdec_out_chcr;
    }
    port_fatal("the game used PS1 hardware address 0x%08X, which the port doesn't emulate", addr);
}
