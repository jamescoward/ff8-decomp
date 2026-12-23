/* SPDX-License-Identifier: GPL-3.0-or-later */
/* From ff9-3ds port/include/psx_spu.h (https://github.com/maurizi/ff9-3ds, commit c38de6b), GPL-3.0-or-later.
 * Changed for ff8-decomp: comments and includes only. */
#ifndef PSX_SPU_H
#define PSX_SPU_H
#include <stdint.h>

typedef struct { uint32_t counter, level; } PsxSpuNoise;
void psx_spu_noise_tick(PsxSpuNoise *noise, unsigned clock);

/* Register offsets are bytes relative to 0x1f801c00. All writes are explicit,
 * including repeated values. Voice offsets use the same hardware layout. */
void psx_spu_reset(void);
uint16_t psx_spu_read(unsigned offset);
void psx_spu_write(unsigned offset, uint16_t value);
void psx_spu_voice_register(unsigned voice, unsigned offset, uint16_t value);

/* Off, the voices stand still and nothing is output. A reset keeps this setting. */
void psx_spu_set_rendering(int enabled);
/* Root counter clock is master/8: one output sample per 96 ticks. */
void psx_spu_advance(unsigned ticks);

/* SPU RAM, 512 KiB, and transfers to and from it: in, out, or with neither, cleared. They wrap at its end. */
enum { PSX_SPU_RAM_SIZE = 0x80000 };
extern unsigned char *psx_spu_ram;
void psx_spu_ram_copy(unsigned at, uint8_t *out, const uint8_t *in, unsigned size);

/* The program's: takes what psx_spu_advance made, interleaved stereo at 44.1 kHz. */
void port_spu_output(const int16_t *samples, unsigned frames);
/* The program's: the SPU interrupt, called from psx_spu_advance. Once, until SPUCNT's bit 6 is cleared. */
void port_spu_irq(void);

#endif
