/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * libpress, the movie decompression library, in place of PSY-Z's: what src/movie/movie.c calls.
 *
 * The PS1's player gives the MDEC one frame while the CPU expands the next one's variable-length
 * codes (DecDCTvlc2), then hands it over (DecDCTin) and takes the picture back in strips
 * (DecDCTout), each asked for by the callback of the one before. Here both steps are the CPU's, some
 * 100 ms a frame on a New 3DS's game core with PSY-Z's decoder, where a frame has 66. So DecDCTvlc2
 * only copies the frame and leaves the rest to the worker (plat_async): it expands the codes and
 * decodes the whole picture, while the game's core shows the frame before. By the time the player
 * asks for the strips they are there, and DecDCTout copies them.
 *
 * The strips' pixels don't depend on the worker: without one, the frame is decoded in DecDCTvlc2.
 * The expanded codes stay in this file's buffer, not the game's, so the worker never writes into
 * the game's memory: a movie can be stopped, and its buffers used for something else, while a frame
 * is being decoded. A buffer given to DecDCTin that DecDCTvlc2 didn't fill is decoded as it is.
 *
 * Decoding ahead, and running the callbacks in a loop, not one inside the other, follow ff9-3ds
 * port/game/movie.c (https://github.com/maurizi/ff9-3ds, commit c38de6b), GPL-3.0-or-later.
 */
#include <string.h>

#include <psyz.h>
#include <libpress.h>

#include "mdec_decode.h"
#include "movie_vlc.h"
#include "runtime.h"

/* The most a frame of the player's holds: its slot in the ring (MOVIE_FRAME_SLOT_VIDEO_SIZE). */
#define SOURCE_SIZE 0x4000
/* The codes of one frame: the player's own buffer for them (MOVIE_DECODE_BUFFER_SIZE). */
#define CODES_SIZE 0xFA00
/* A 320x240 picture in 24 bits. */
#define PIXELS_SIZE (320 * 240 * 3)

/* Main's copy of libpress's tables, as it uploads them to the MDEC: 128 bytes of quantization, luma
 * then chroma, and the 64 halfwords of the cosine matrix, each after its command word. The program
 * holds none of the game's bytes, so it takes them from main's data once that is loaded. */
#define MDEC_QUANT_COMMAND 0x8005D9CC
#define MDEC_COSINE_COMMAND 0x8005DA50

/* DecDCTin's mode */
#define MODE_RGB24 1
#define MODE_MASK 2
/* The decode command's bits for them: 15-bit output, and each pixel's bit 15 set. */
#define COMMAND_RGB15 0x08000000u
#define COMMAND_MASK 0x02000000u

static PsxMdecEnv env;

static struct {
    /* The game's buffer the frame stands for, NULL when there is none. */
    const u_long *buffer;
    int mode;
    size_t source_size;
    int vlc_result;
    size_t pixels_size;
    uint8_t source[SOURCE_SIZE] __attribute__((aligned(4)));
    uint32_t codes[CODES_SIZE / 4];
    uint8_t pixels[PIXELS_SIZE] __attribute__((aligned(4)));
} frame;

/* The mode of the last DecDCTin. The next frame is decoded for the same one before its own is known;
 * a movie changes it once or twice, and that frame is decoded again. */
static int last_mode = MODE_RGB24;
static size_t pixels_taken;
static DecDCCb out_callback;
static struct {
    u_long *cell;
    size_t size;
    int waiting, running;
} out;

static const uint8_t *main_table(uint32_t address, uint32_t command) {
    const uint8_t *table = psx_ram + (address & (PSX_RAM_SIZE - 1));
    if (*(const uint32_t *)table != command) {
        port_fatal("main's MDEC tables aren't at 0x%08X", (unsigned int)address);
    }
    return table + 4;
}

static void decode_pixels(const uint32_t *codes, int mode) {
    uint32_t command = codes[0];
    const uint16_t *next = (const uint16_t *)(codes + 1);
    size_t left = (command & 0xFFFF) * 2, used;
    size_t size = mode & MODE_RGB24 ? 768 : 512;
    command = mode & MODE_RGB24 ? command & ~COMMAND_RGB15 : command | COMMAND_RGB15;
    command = mode & MODE_MASK ? command | COMMAND_MASK : command & ~COMMAND_MASK;
    frame.mode = mode;
    frame.pixels_size = 0;
    while (frame.pixels_size + size <= PIXELS_SIZE &&
           psx_mdec_macroblock(&env, next, left, command, frame.pixels + frame.pixels_size, size, &used) == PSX_MDEC_OK) {
        next += used;
        left -= used;
        frame.pixels_size += size;
    }
}

/* On the worker. */
static void decode_frame(void *unused) {
    MovieVlcInfo info;
    frame.vlc_result = movie_vlc_v2(frame.source, frame.source_size, (uint16_t *)frame.codes, CODES_SIZE / 2, &info);
    if (frame.vlc_result == VLC_OK) {
        decode_pixels(frame.codes, frame.mode);
    } else {
        frame.pixels_size = 0;
    }
}

void DecDCTReset(int mode) {
    static int ready;
    plat_async_wait(PORT_WORKER_MOVIE);
    if (!ready) {
        psx_mdec_env_init(&env, main_table(MDEC_QUANT_COMMAND, 0x40000001), main_table(MDEC_COSINE_COMMAND, 0x60000000));
        movie_vlc_init();
        ready = 1;
    }
    frame.buffer = NULL;
    frame.pixels_size = pixels_taken = 0;
}

/* The decoder has the codes' table built in. */
void DecDCTvlcBuild(u_short *table) {}

/* The game always asks for whole frames (0). */
int DecDCTvlcSize2(int size) { return 0; }

int DecDCTvlc2(u_long *bs, u_long *buf, DECDCTTAB table) {
    size_t to_end = (size_t)(psx_ram + PSX_RAM_SIZE - (const uint8_t *)bs);
    plat_async_wait(PORT_WORKER_MOVIE);
    frame.source_size = to_end < SOURCE_SIZE ? to_end : SOURCE_SIZE;
    memcpy(frame.source, bs, frame.source_size);
    port_scenario_movie_picture(frame.source);
    frame.buffer = buf;
    frame.mode = last_mode;
    if (!plat_async(PORT_WORKER_MOVIE, decode_frame, NULL)) {
        decode_frame(NULL);
    }
    return 0;
}

void DecDCTin(u_long *buf, int mode) {
    plat_async_wait(PORT_WORKER_MOVIE);
    if (frame.buffer != buf) {
        decode_pixels((const uint32_t *)buf, mode);
        frame.buffer = NULL;
    } else if (frame.vlc_result != VLC_OK) {
        static int reported;
        if (!reported++) {
            port_log("movie: a frame's codes are wrong (%d): it is left black\n", frame.vlc_result);
        }
    } else if (frame.mode != mode) {
        decode_pixels(frame.codes, mode);
    }
    last_mode = mode;
    pixels_taken = 0;
}

void DecDCTout(u_long *cell, int size) {
    out.cell = cell;
    out.size = (size_t)size * 4;
    out.waiting = 1;
    if (out.running) {
        return; /* from the callback: the loop below goes on with it */
    }
    out.running = 1;
    while (out.waiting) {
        size_t have = frame.pixels_size - pixels_taken;
        if (have > out.size) {
            have = out.size;
        }
        out.waiting = 0;
        memcpy(out.cell, frame.pixels + pixels_taken, have);
        /* A frame that ends early: the player waits for every strip, so the rest is black. */
        memset((uint8_t *)out.cell + have, 0, out.size - have);
        pixels_taken += have;
        if (out_callback) {
            out_callback();
        }
    }
    out.running = 0;
}

DecDCCb DecDCToutCallback(DecDCCb func) {
    DecDCCb before = out_callback;
    out_callback = func;
    return before;
}
