/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * Game functions that reach into what the host doesn't have: the BIOS's kernel tables, since PSY-Z
 * is the kernel there (docs/port-design.md section 8), and the PS1's stack. Each one is listed in port/config/overrides.txt,
 * so this definition replaces the decompilation's, under the name the link gives it
 * (port/tools/ff8link.py).
 */
#include "runtime.h"

/* field_init's func_800982D8 (src/ovl/field_init/field_init.c) writes 0x404 to the saved status
 * register of the first four threads in the BIOS's thread table (its pointer at 0x110, 0xC0 bytes
 * a thread, the register at 0x94), so they run with interrupts enabled. The host's threads are
 * PSY-Z contexts (port/sdk/psyq.c, OpenTh) that keep no status register, and PSY-Z's interrupts
 * reach them anyway, so there is nothing to do. */
void fli_func_800982D8(void) {}

/* battle's func_800B3534 (src/battle/bc_object9.c) clears memory from dst up to the stack pointer, 16
 * bytes at a time. The battle calls it on 0x801A0000 before it loads an effect there. The port's stack
 * is the host's, so this one clears as far as the PS1 does in that call, where the stack pointer is 0x801FFEE0. A
 * summon's effect is copied down by 0x10000 with what follows it, and Shiva's uses some of that without setting it. */
void bat_func_800B3534(void *dst) {
    unsigned char *end = psx_ram + 0x1FFEC0;
    if ((unsigned char *)dst < end) {
        port_zero(dst, (size_t)(end - (unsigned char *)dst));
    }
}
