/* SPDX-License-Identifier: GPL-3.0-or-later */
/* SPU RAM transfers. */
#ifdef PORT_SPU_WORKER
#define psx_spu_ram_copy spuw_ram_copy /* see spu_core.c */
#endif
#include "psx_spu.h"
#include <string.h>

void psx_spu_ram_copy(unsigned at, uint8_t *out, const uint8_t *in, unsigned size) {
    while (size) {
        unsigned n;
        at &= PSX_SPU_RAM_SIZE - 1;
        n = size < PSX_SPU_RAM_SIZE - at ? size : PSX_SPU_RAM_SIZE - at;
        if (in) {
            memcpy(psx_spu_ram + at, in, n);
            in += n;
        } else if (out) {
            memcpy(out, psx_spu_ram + at, n);
            out += n;
        } else {
            memset(psx_spu_ram + at, 0, n);
        }
        at += n;
        size -= n;
    }
}
