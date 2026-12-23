/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The C library names the game's SDK defines (port/config/sdk_libc.txt). The port renames the
 * game's references to psyq_<name>, and each is defined here from a source chosen for what the
 * PS1 does:
 *
 * - the host's C library, where it does the same thing: the memory and string functions, abs,
 *   strtol, printf (the PS1 prints to its debug TTY, the port to stdout) and sprintf;
 * - PSY-Z, for file I/O: Psy-Q's open takes the BIOS's flags (FREAD 1, FWRITE 2, FCREAT 0x200)
 *   and memory card paths ("bu00:NAME"), which psyz_open translates for the host;
 * - the port, for rand: the game's rand calls the BIOS's (A(2Fh)), a 15-bit linear congruential
 *   generator, so the game sees the same sequence as on the PS1. Its seed starts at 0 here; if
 *   the BIOS starts it elsewhere, task C8's RAM comparison will show it.
 */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <psyz/system.h>

int psyq_abs(int x) { return abs(x); }
void *psyq_memcpy(void *dst, const void *src, size_t n) { return memcpy(dst, src, n); }
void *psyq_memmove(void *dst, const void *src, size_t n) { return memmove(dst, src, n); }
void *psyq_memset(void *dst, int c, size_t n) { return memset(dst, c, n); }
char *psyq_strcat(char *dst, const char *src) { return strcat(dst, src); }
char *psyq_strcpy(char *dst, const char *src) { return strcpy(dst, src); }
size_t psyq_strlen(const char *s) { return strlen(s); }
int psyq_strcmp(const char *a, const char *b) { return strcmp(a, b); }
int psyq_strncmp(const char *a, const char *b, size_t n) { return strncmp(a, b, n); }
long psyq_strtol(const char *s, char **end, int base) { return strtol(s, end, base); }

int psyq_printf(const char *fmt, ...) {
    va_list ap;
    int n;
    va_start(ap, fmt);
    n = vprintf(fmt, ap);
    va_end(ap);
    return n;
}

int psyq_sprintf(char *dst, const char *fmt, ...) {
    va_list ap;
    int n;
    va_start(ap, fmt);
    n = vsprintf(dst, fmt, ap);
    va_end(ap);
    return n;
}

/* psyz/system.h renames these to PSY-Z's psyz_open, psyz_read, ...
 *
 * Two things the BIOS does with a memory card's files and PSY-Z doesn't: a file is made with all of
 * its blocks, whose number is in the top half of the flags, and a read or write of one opened with
 * O_NOWAIT returns 0, since it has only been started. The game takes any other value as a failure.
 * PSY-Z has done it by then, and raises the event the game waits for. */
#define PSYQ_FCREAT 0x0200
#define PSYQ_FASYNC 0x8000
#define CARD_BLOCK_SIZE 0x2000
#define MAX_ASYNC_FD 256

static unsigned char fd_async[MAX_ASYNC_FD];

int psyq_open(const char *path, int flags) {
    int fd = open(path, flags);
    int blocks = flags >> 16;
    if (fd < 0 || path[0] != 'b' || path[1] != 'u') {
        return fd;
    }
    if ((flags & PSYQ_FCREAT) && blocks > 0) {
        char zero = 0;
        lseek(fd, (unsigned int)(blocks * CARD_BLOCK_SIZE - 1), SEEK_SET);
        write(fd, &zero, 1);
        lseek(fd, 0, SEEK_SET);
    }
    if (fd < MAX_ASYNC_FD) {
        fd_async[fd] = (flags & PSYQ_FASYNC) != 0;
    }
    return fd;
}

int psyq_close(int fd) {
    if (fd >= 0 && fd < MAX_ASYNC_FD) {
        fd_async[fd] = 0;
    }
    return close(fd);
}

static long card_result(int fd, long n) {
    return n > 0 && fd >= 0 && fd < MAX_ASYNC_FD && fd_async[fd] ? 0 : n;
}

long psyq_lseek(int fd, long offset, int whence) { return (long)lseek(fd, (unsigned int)offset, whence); }
long psyq_read(int fd, void *buf, long n) { return card_result(fd, read(fd, buf, n)); }
long psyq_write(int fd, void *buf, long n) { return card_result(fd, write(fd, buf, (int)n)); }

static unsigned int rand_next;

int psyq_rand(void) {
    rand_next = rand_next * 0x41C64E6Du + 0x3039u;
    return (int)((rand_next >> 16) & 0x7FFF);
}

/* A scenario fixture's seed= (port/runtime/scenario.c): what the BIOS's srand would set. */
void port_rand_seed(unsigned int seed) { rand_next = seed; }
