/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The 3DS program's calls into libctru (ctr.c). libctru and PSY-Z both define s32 and u32, as
 * different C types of the same size, so no file includes both: main.c has PSY-Z's headers and
 * ctr.c has libctru's.
 */
#ifndef PORT_3DS_CTR_H
#define PORT_3DS_CTR_H

#include <stddef.h>
#include <stdint.h>

/* Copy everything written to stderr into the debug log (Azahar's, or gdb's) and into `path` in the
 * data folder, as well as the bottom screen; and log a CPU exception before the system handles it. */
void ctr_log_init(const char *path);

/* Whether [base, base + size) is the start of the application heap that PSY-Z kept for its arena,
 * mapped and outside malloc's reach (psyz/src/3ds/3ds_os.c). */
int ctr_heap_reserved(uintptr_t base, size_t size);

/* The New 3DS family: 804 MHz, the L2 cache and core 2. */
int ctr_is_new3ds(void);

/* After a fatal stop: keep the log on the bottom screen until START is pressed or the system asks the
 * program to close. */
void ctr_wait_for_start(void);

/* Open the sound output, before the SPU starts (audio.c). */
void ctr_audio_start(void);
/* The audio thread has mixed one of the sound driver's ticks in that many system ticks. */
void ctr_audio_mixed(uint64_t ticks);
/* Stop the audio thread (spu_client.c). */
void ctr_spu_stop(void);

#endif
