/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * Divisions the PS1 allows and x86 doesn't (docs/port-requests.md R31). The PS1's div never traps:
 * divided by zero it leaves -1, or 1 when a signed dividend is negative, and the dividend as the
 * remainder, and 0x80000000 / -1 leaves 0x80000000 and 0. x86 raises SIGFPE for each, so the handler
 * works out the instruction's result as the PS1 would and goes on after it.
 */
#define _GNU_SOURCE
#include <signal.h>
#include <ucontext.h>

#include "../runtime.h"

/* The 32-bit operand of the instruction whose ModRM byte is at p, and the length from there on. */
static uint32_t operand(const greg_t *regs, const uint8_t *p, unsigned int *length) {
    static const int number[8] = {REG_EAX, REG_ECX, REG_EDX, REG_EBX, REG_ESP, REG_EBP, REG_ESI, REG_EDI};
    unsigned int mod = p[0] >> 6, rm = p[0] & 7, base = rm, n = 1;
    uint32_t addr = 0;
    if (mod == 3) {
        *length = 1;
        return (uint32_t)regs[number[rm]];
    }
    if (rm == 4) { /* a SIB byte: base + index * scale */
        unsigned int index = p[1] >> 3 & 7;
        base = p[1] & 7;
        if (index != 4) {
            addr = (uint32_t)regs[number[index]] << (p[1] >> 6);
        }
        n = 2;
    }
    if (mod == 0 && base == 5) { /* no base, a 32-bit address */
        mod = 2;
    } else {
        addr += (uint32_t)regs[number[base]];
    }
    if (mod == 1) {
        addr += (uint32_t)(int8_t)p[n];
        n += 1;
    } else if (mod == 2) {
        addr += *(const uint32_t *)(p + n);
        n += 4;
    }
    *length = n;
    return *(const uint32_t *)addr;
}

static void on_fpe(int sig, siginfo_t *info, void *ctx) {
    greg_t *regs = ((ucontext_t *)ctx)->uc_mcontext.gregs;
    const uint8_t *pc = (const uint8_t *)regs[REG_EIP];
    uint32_t dividend = (uint32_t)regs[REG_EAX], divisor;
    unsigned int length;
    int is_signed = (pc[1] >> 3 & 7) == 7;
    /* F7 /6 is div and F7 /7 idiv, on edx:eax. gcc extends a 32-bit dividend into edx. */
    if (pc[0] == 0xF7 && (pc[1] >> 3 & 7) >= 6) {
        divisor = operand(regs, pc + 1, &length);
        if (divisor == 0) {
            regs[REG_EAX] = is_signed && (int32_t)dividend < 0 ? 1 : -1;
            regs[REG_EDX] = (greg_t)dividend;
            regs[REG_EIP] += 1 + (greg_t)length;
            return;
        }
        if (is_signed && divisor == 0xFFFFFFFFu && dividend == 0x80000000u) {
            regs[REG_EDX] = 0;
            regs[REG_EIP] += 1 + (greg_t)length;
            return;
        }
    }
    signal(SIGFPE, SIG_DFL); /* something else: the instruction runs again and stops the program */
}

void port_allow_divisions(void) {
    struct sigaction sa;
    port_zero(&sa, sizeof sa);
    sa.sa_flags = SA_SIGINFO;
    sigemptyset(&sa.sa_mask);
    sa.sa_sigaction = on_fpe;
    sigaction(SIGFPE, &sa, NULL);
}
