/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * --watch-kernel: report every write into psx_ram's kernel area, [0x80000000, 0x80008000)
 * (docs/port-design.md section 8). On the host PSY-Z is the kernel, so nothing should write there;
 * reads through NULL land there and are expected.
 *
 * The area's pages are made read-only. A write faults: the handler logs the writing instruction and
 * the function it is in, opens the pages, and single-steps that one instruction (the trap flag),
 * after which the trap handler closes them again. Each writing instruction is logged once. Only for
 * finding bugs: a debugger would stop at each write instead.
 */
#define _GNU_SOURCE
#include <elf.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <ucontext.h>

#include "../runtime.h"

#define KERNEL_AREA 0x8000u
#define TRAP_FLAG 0x100u
#define MAX_WRITERS 256

typedef struct {
    uint32_t addr, size;
    const char *name;
} FuncSym;

/* The program's function symbols, sorted by address, read from its own ELF file before the watch
 * starts: the handler only looks them up. */
static FuncSym *syms;
static uint32_t nsyms;
static char *strtab;

static uint32_t writers[MAX_WRITERS];
static unsigned int nwriters, nwrites;

/* Memory for the symbol table, without the C library's allocator (runtime.h). */
static void *alloc(size_t size) {
    void *p = mmap(NULL, size ? size : 1, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (p == MAP_FAILED) {
        port_fatal("--watch-kernel: can't map %u bytes", (unsigned int)size);
    }
    return p;
}

static int read_at(FILE *f, long off, void *dst, size_t size) {
    return fseek(f, off, SEEK_SET) == 0 && fread(dst, 1, size, f) == size ? 0 : -1;
}

static void load_symbols(void) {
    FILE *f = fopen("/proc/self/exe", "rb");
    Elf32_Ehdr eh;
    Elf32_Shdr *sh;
    Elf32_Sym *st;
    uint32_t i, j, count;
    int symtab = -1;
    if (!f || read_at(f, 0, &eh, sizeof eh) != 0) {
        port_log("--watch-kernel: can't read the program's symbols, writers are logged by address\n");
        if (f) {
            fclose(f);
        }
        return;
    }
    sh = alloc(eh.e_shnum * sizeof *sh);
    if (read_at(f, (long)eh.e_shoff, sh, eh.e_shnum * sizeof *sh) != 0) {
        fclose(f);
        return;
    }
    for (i = 0; i < eh.e_shnum; i++) {
        if (sh[i].sh_type == SHT_SYMTAB) {
            symtab = (int)i;
        }
    }
    if (symtab < 0) {
        fclose(f);
        return;
    }
    count = sh[symtab].sh_size / sizeof(Elf32_Sym);
    st = alloc(sh[symtab].sh_size);
    strtab = alloc(sh[sh[symtab].sh_link].sh_size);
    if (read_at(f, (long)sh[symtab].sh_offset, st, sh[symtab].sh_size) != 0 ||
        read_at(f, (long)sh[sh[symtab].sh_link].sh_offset, strtab, sh[sh[symtab].sh_link].sh_size) != 0) {
        fclose(f);
        return;
    }
    fclose(f);
    syms = alloc(count * sizeof *syms);
    for (i = 0; i < count; i++) {
        if (ELF32_ST_TYPE(st[i].st_info) == STT_FUNC && st[i].st_value != 0) {
            syms[nsyms].addr = st[i].st_value;
            syms[nsyms].size = st[i].st_size;
            syms[nsyms].name = strtab + st[i].st_name;
            nsyms++;
        }
    }
    for (i = 1; i < nsyms; i++) {
        FuncSym s = syms[i];
        for (j = i; j > 0 && syms[j - 1].addr > s.addr; j--) {
            syms[j] = syms[j - 1];
        }
        syms[j] = s;
    }
}

static const char *symbol(uint32_t pc, uint32_t *off) {
    uint32_t lo = 0, hi = nsyms;
    while (lo < hi) {
        uint32_t mid = (lo + hi) / 2;
        if (syms[mid].addr <= pc) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    if (lo == 0 || pc - syms[lo - 1].addr >= (syms[lo - 1].size ? syms[lo - 1].size : 1)) {
        return NULL;
    }
    *off = pc - syms[lo - 1].addr;
    return syms[lo - 1].name;
}

static void protect(int prot) {
    if (mprotect(psx_ram, KERNEL_AREA, prot) != 0) {
        port_fatal("--watch-kernel: can't change the kernel area's protection");
    }
}

static void on_segv(int sig, siginfo_t *info, void *ctx) {
    ucontext_t *uc = ctx;
    uintptr_t addr = (uintptr_t)info->si_addr;
    uint32_t pc = (uint32_t)uc->uc_mcontext.gregs[REG_EIP], off = 0;
    unsigned int i;
    const char *name;
    (void)sig;
    if (addr < (uintptr_t)psx_ram || addr >= (uintptr_t)psx_ram + KERNEL_AREA) {
        signal(SIGSEGV, SIG_DFL);
        return;
    }
    nwrites++;
    for (i = 0; i < nwriters && writers[i] != pc; i++) {
    }
    if (i == nwriters && nwriters < MAX_WRITERS) {
        writers[nwriters++] = pc;
        name = symbol(pc, &off);
        port_log("kernel area write: 0x%08X by %s+0x%X (pc 0x%08X)\n",
                 0x80000000u | (uint32_t)(addr - (uintptr_t)psx_ram), name ? name : "?", off, pc);
    }
    protect(PROT_READ | PROT_WRITE);
    uc->uc_mcontext.gregs[REG_EFL] |= TRAP_FLAG;
}

static void on_trap(int sig, siginfo_t *info, void *ctx) {
    ucontext_t *uc = ctx;
    (void)sig;
    (void)info;
    uc->uc_mcontext.gregs[REG_EFL] &= ~TRAP_FLAG;
    protect(PROT_READ);
}

static void report(void) {
    port_log("--watch-kernel: %u writes into the kernel area by %u instructions\n", nwrites, nwriters);
}

void port_watch_kernel_area(void) {
    struct sigaction sa;
    load_symbols();
    port_zero(&sa, sizeof sa);
    sa.sa_flags = SA_SIGINFO | SA_NODEFER;
    sigemptyset(&sa.sa_mask);
    sa.sa_sigaction = on_segv;
    sigaction(SIGSEGV, &sa, NULL);
    sa.sa_sigaction = on_trap;
    sigaction(SIGTRAP, &sa, NULL);
    atexit(report);
    protect(PROT_READ);
    port_log("--watch-kernel: watching writes to 0x80000000-0x%08X\n", 0x80000000u | (KERNEL_AREA - 1));
}
