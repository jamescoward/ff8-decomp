/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * swapcontext for the 3DS's ucontext.h (port/runtime/3ds/include/ucontext.h): save the registers
 * the ARM calling convention keeps across a call into `from`, load `to`'s, and return into it.
 */
#include <ucontext.h>

#include "../runtime.h"

__asm__(".text\n"
        ".arm\n"
        ".align 2\n"
        ".global swapcontext\n"
        ".type swapcontext, %function\n"
        "swapcontext:\n"
        "    mov r2, sp\n"
        "    stmia r0!, {r4-r11}\n"
        "    stmia r0!, {r2, lr}\n"
        "    vstmia r0, {d8-d15}\n"
        "    ldmia r1!, {r4-r11}\n"
        "    ldmia r1!, {r2, lr}\n"
        "    vldmia r1, {d8-d15}\n"
        "    mov sp, r2\n"
        "    mov r0, #0\n"
        "    bx lr\n"
        ".size swapcontext, . - swapcontext\n"
        ".global port_ctx_start\n"
        ".type port_ctx_start, %function\n"
        "port_ctx_start:\n"
        "    blx r4\n"
        "    bl port_ctx_returned\n"
        ".size port_ctx_start, . - port_ctx_start\n");

void port_ctx_returned(void) __attribute__((noreturn, used));
void port_ctx_returned(void) {
    port_fatal("a thread's function returned (OpenTh)");
}
