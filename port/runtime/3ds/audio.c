/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * Sound out on the 3DS: what the SPU mixes (spu_client.c), queued on one NDSP channel.
 *
 * The sound driver's timer paces the mix, and the DSP plays by its own clock, so the channel's rate is
 * nudged to keep the queue about half full. When the queue is full, the driver is ahead after a stall:
 * the samples are dropped. When it is empty the DSP plays silence.
 *
 * It defines PSY-Z's audio functions (psyz/audio.h and its private 3ds_platform.h), so the link leaves
 * PSY-Z's own output (psyz/src/3ds/3ds_audio.c) out: the two would share the NDSP channel.
 *
 * Adapted from ff9-3ds port/3ds/audio.c (https://github.com/maurizi/ff9-3ds, commit c38de6b),
 * GPL-3.0-or-later.
 */
#include <3ds.h>
#include <string.h>

#include "../../spu/psx_spu.h"
#include "../runtime.h"
#include "ctr.h"

#define BUFFERS 8
#define BUFFER_FRAMES 512u /* 11.6 ms: about 46 ms queued */
#define RATE 44100.0f
#define STUCK 44100u

static ndspWaveBuf buffers[BUFFERS];
static s16 *pcm; /* linear memory: the DSP reads it */
static unsigned int current, filled;
static int held;            /* the channel waits until enough is queued */
static u32 stuck;           /* samples dropped since a buffer was last free */
static RecursiveLock lock;

/* for PSY-Z's statistics on the bottom screen */
static volatile u64 mix_ticks, mix_longest;
static volatile u32 mix_calls, underruns, dropped;

__attribute__((constructor)) static void init_lock(void) {
    RecursiveLock_Init(&lock);
}

void ctr_audio_start(void) {
    float mix[12] = {1.0f, 1.0f};
    unsigned int i;
    Result rc = ndspInit();
    if (R_FAILED(rc)) {
        port_log("sound: ndspInit failed (%08lX), so there is none: sdmc:/3ds/dspfirm.cdc is the DSP's "
                 "firmware, which the DSP1 homebrew dumps\n", rc);
        return;
    }
    pcm = linearAlloc(BUFFERS * BUFFER_FRAMES * 4);
    if (!pcm) {
        port_log("sound: no memory for the buffers\n");
        ndspExit();
        return;
    }
    ndspSetOutputMode(NDSP_OUTPUT_STEREO);
    ndspChnReset(0);
    ndspChnSetInterp(0, NDSP_INTERP_LINEAR);
    ndspChnSetRate(0, RATE);
    ndspChnSetFormat(0, NDSP_FORMAT_STEREO_PCM16);
    ndspChnSetMix(0, mix);
    for (i = 0; i < BUFFERS; i++) {
        buffers[i].data_pcm16 = pcm + i * BUFFER_FRAMES * 2;
        buffers[i].nsamples = BUFFER_FRAMES;
        buffers[i].status = NDSP_WBUF_DONE;
    }
}

void ctr_audio_mixed(uint64_t ticks) {
    mix_ticks += ticks;
    mix_calls++;
    if (ticks > mix_longest) {
        mix_longest = ticks;
    }
}

void ctr_audio_load(CtrAudioLoad *load) {
    load->ticks = mix_ticks;
    load->longest = mix_longest;
    load->late = underruns;
    load->dropped = dropped / BUFFER_FRAMES;
    mix_longest = 0;
}

/* No buffer has come back for a second: the DSP has forgotten them, so begin anew. */
static void unstick(void) {
    int i;
    port_log("sound: the DSP plays nothing any more, beginning anew\n");
    ndspChnWaveBufClear(0);
    ndspChnSetPaused(0, false);
    for (i = 0; i < BUFFERS; i++) {
        buffers[i].status = NDSP_WBUF_DONE;
    }
    held = 0;
    stuck = 0;
}

/* On the audio thread. */
void port_spu_output(const int16_t *samples, unsigned int frames) {
    port_wav_write(samples, frames);
    while (pcm && frames) {
        ndspWaveBuf *b = &buffers[current];
        unsigned int n = BUFFER_FRAMES - filled;
        if (b->status != NDSP_WBUF_DONE && b->status != NDSP_WBUF_FREE) {
            dropped += frames;
            stuck += frames;
            if (stuck > STUCK) {
                unstick();
            }
            return;
        }
        stuck = 0;
        if (n > frames) {
            n = frames;
        }
        memcpy(b->data_pcm16 + filled * 2, samples, n * 4);
        samples += n * 2;
        frames -= n;
        filled += n;
        if (filled == BUFFER_FRAMES) {
            int i, queued = 0;
            for (i = 0; i < BUFFERS; i++) {
                queued += buffers[i].status == NDSP_WBUF_QUEUED || buffers[i].status == NDSP_WBUF_PLAYING;
            }
            /* Nothing is left, as after the HOME Menu. Half of the buffers are filled before it goes on, or else each one
             * would come at the last moment, with a gap before it. */
            if (!queued) {
                underruns++;
                held = 1;
                ndspChnSetPaused(0, true);
            }
            /* the kernel's flush: DSP_FlushDataCache asks the DSP service, which ff9-3ds saw take 2.3 ms on a
             * console */
            svcFlushProcessDataCache(CUR_PROCESS_HANDLE, (u32)b->data_pcm16, BUFFER_FRAMES * 4);
            ndspChnWaveBufAdd(0, b);
            if (held && queued + 1 >= BUFFERS / 2) {
                held = 0;
                ndspChnSetPaused(0, false);
            }
            /* up to half a percent slower or faster, which isn't heard */
            ndspChnSetRate(0, RATE * (1.0f + 0.005f * (float)(queued + 1 - BUFFERS / 2) / (BUFFERS / 2)));
            current = (current + 1) % BUFFERS;
            filled = 0;
        }
    }
}

/* --- PSY-Z's audio functions ------------------------------------------------------------------------ */

/* Its libcd opens the output when it plays CD audio: this one is always open. */
int Psyz_AudioInit(void) {
    return 0;
}

void Psyz_AudioDestroy(void) {
}

/* Its libcd's, around the CD audio it hands out. Recursive, as PSY-Z's own is. */
void Psyz_AudioLock(void) {
    RecursiveLock_Lock(&lock);
}

void Psyz_AudioUnlock(void) {
    RecursiveLock_Unlock(&lock);
}

void Psyz_AudioPause(void) {
}

void Psyz_AudioUnpause(void) {
}

/* At exit, before the screens close: PSY-Z has stopped its interrupt thread and the GPU. The last of the port's own
 * steps, so the log ends here. */
void Psyz_3dsAudioShutdown(void) {
    port_log("closing: the renderer is closed\n");
    ctr_spu_stop();
    if (pcm) {
        ndspChnReset(0);
        ndspExit();
        linearFree(pcm);
        pcm = NULL;
    }
    port_log("closing: the sound is closed\n");
    ctr_log_close();
}

/* The time to mix a driver tick (4.2 ms of sound). */
void Psyz_3dsAudioStats(double *mix_us, unsigned *n_underruns, int *core) {
    *mix_us = mix_calls ? (double)mix_ticks * 1000000.0 / SYSCLOCK_ARM11 / mix_calls : 0.0;
    *n_underruns = underruns;
    *core = pcm ? 2 : -1;
}
