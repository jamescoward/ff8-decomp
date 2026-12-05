/**
 * @file
 * @brief C for the handwritten asm in src/cpu.s, for the native port.
 *
 * The PS1 build assembles src/cpu.s and never compiles this file (its subsegment is hasm).
 * The port builds this instead (port/tools/gen_build.py).
 */
#include "common.h"
#include "cpu.h"

/* On the PS1, 1024 nops run through the instruction cache after code was loaded over it. The
 * port's code is native, so there is nothing to flush. */
void FlushInstructionCache(void) {
}
