/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * Game functions that reach into the BIOS's kernel tables, which the host doesn't have: PSY-Z is
 * the kernel there (docs/port-design.md section 8). Each one is listed in port/config/overrides.txt,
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
