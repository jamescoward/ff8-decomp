/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The sound the game makes, as the emulated SPU mixes it, written to a WAV file (--wav, script.c). */
#include <stdio.h>
#include <stdlib.h>

#include "runtime.h"

#define RATE 44100u

static FILE *wav;
static uint32_t written; /* frames */
static uint32_t header_at; /* the length the header has, in frames */

static void put_header(void) {
    const uint32_t bytes = written * 4;
    /* "RIFF" size "WAVE", "fmt " 16: PCM, 2 channels, rate, bytes a second, 4 a frame, 16 bits, "data" size */
    const uint32_t header[11] = {0x46464952, 36 + bytes, 0x45564157, 0x20746D66, 16, 0x00020001,
                                 RATE, RATE * 4, 0x00100004, 0x61746164, bytes};
    fseek(wav, 0, SEEK_SET);
    fwrite(header, sizeof header, 1, wav);
    fseek(wav, 0, SEEK_END);
    header_at = written;
}

/* At exit. The audio thread may still be writing, so the file stays open. */
static void finish(void) {
    if (wav) {
        put_header();
        fflush(wav);
        port_log("wav: %u.%02u seconds written\n", written / RATE, written % RATE * 100 / RATE);
    }
}

void port_wav_close(void) {
    finish();
    if (wav) {
        fclose(wav);
        wav = NULL;
    }
}

void port_wav_open(const char *path) {
    wav = fopen(path, "wb");
    if (!wav) {
        port_fatal("can't write %s", path);
    }
    put_header();
    atexit(finish);
}

void port_wav_write(const int16_t *samples, unsigned int frames) {
    if (!wav) {
        return;
    }
    if (fwrite(samples, 4, frames, wav) != frames) {
        port_fatal("can't write the WAV file");
    }
    written += frames;
    /* once a second, so a run that is killed leaves a file that plays */
    if (written - header_at >= RATE) {
        put_header();
    }
}

unsigned int port_wav_position(void) {
    return written;
}
