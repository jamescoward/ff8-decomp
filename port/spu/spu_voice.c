/* SPDX-License-Identifier: GPL-3.0-or-later */
/* From ff9-3ds port/psx/spu_voice.c (https://github.com/maurizi/ff9-3ds, commit c38de6b), GPL-3.0-or-later.
 * Changed for ff8-decomp: the DS's hardware mixing and the profiling are left out. */
#include "psx_spu_voice.h"
#include "spu_inline.h"
#include "psx_spu_gauss.h"
#include <string.h>

unsigned psx_spu_ticks = 1;

static int16_t clamp_sample(int32_t value) {
    if (value > 32767) return 32767;
    if (value < -32768) return -32768;
    return value;
}

void psx_spu_voice_write(PsxSpuVoice *voice, unsigned index, uint16_t value) {
    if (index >= 8) return;
    voice->registers[index] = value;
    if (index < 2) psx_spu_volume_write(&voice->volume[index], value);
    else if (index == 4 || index == 5)
        psx_spu_adsr_set_registers(&voice->adsr, voice->registers[4], voice->registers[5]);
    else if (index == 6) voice->adsr.level = (int16_t)value;
    else if (index == 7)
        psx_spu_source_set_loop(&voice->source, &voice->registers[7], value,
                                voice->adsr.phase != PSX_SPU_ADSR_OFF);
}

uint16_t psx_spu_voice_read(const PsxSpuVoice *voice, unsigned index) {
    if (index >= 8) return 0xffff;
    if (index == 6) return (uint16_t)voice->adsr.level;
    return voice->registers[index];
}

void psx_spu_voice_key_on(PsxSpuVoice *voice) {
    psx_spu_source_key_on(&voice->source, voice->registers[3]);
    psx_spu_adsr_key_on(&voice->adsr);
}

void psx_spu_voice_key_off(PsxSpuVoice *voice) {
    psx_spu_adsr_key_off(&voice->adsr);
}

void psx_spu_mix_voices(PsxSpuVoice voices[PSX_SPU_VOICES], const uint8_t *ram,
                         int16_t noise, uint32_t noise_mask, uint32_t modulation_mask,
                         uint32_t reverb_mask, int fetch_off_voices, PsxSpuVoiceMix *mix) {
    memset(mix, 0, sizeof *mix);
    int32_t previous = 0;
    modulation_mask &= ~1u;
    for (unsigned i = 0; i < PSX_SPU_VOICES; ++i) {
        PsxSpuVoice *voice = &voices[i];
        uint32_t bit = 1u << i;
        if (voice->adsr.phase == PSX_SPU_ADSR_OFF && !fetch_off_voices) {
            voice->last_sample = previous = 0;
            continue;
        }
        if (!voice->source.fetched)
            psx_spu_source_fetch(&voice->source, ram, &voice->registers[7]);
        /* Interpolation is read-only. A zero envelope still advances decoder,
         * pitch, loop/end state and ADSR below, but its product is exactly zero. */
        int32_t sample = 0;
        if (voice->adsr.level) {
            sample = (noise_mask & bit) ? noise : psx_spu_source_interpolate(&voice->source);
            sample = (sample * voice->adsr.level) >> 15;
        }
        voice->last_sample = sample;
        uint16_t pitch = voice->registers[2];
        if (modulation_mask & bit) {
            /* PMON uses signed pitch, then truncates to 16 bits before the
             * source's 0x3fff clamp. Previous voice is AFTER ADSR, before VOLL. */
            int32_t signed_pitch = pitch;
            if (signed_pitch >= 32768) signed_pitch -= 65536;
            pitch = (uint16_t)((signed_pitch * (clamp_sample(previous) + 32768)) >> 15);
        }
        previous = sample;
        for (unsigned channel = 0; channel < 2; ++channel) {
            int32_t value = (sample * voice->volume[channel].level) >> 15;
            mix->dry[channel] += value;
            if (reverb_mask & bit) mix->reverb_send[channel] += value;
        }
        for (unsigned t = 0; t < psx_spu_ticks; ++t) { /* (each tick's steps, the sample mixed once) */
            /* OFF and a held SUSTAIN return without touching envelope state. */
            if (voice->adsr.phase != PSX_SPU_ADSR_OFF &&
                (voice->adsr.phase != PSX_SPU_ADSR_SUSTAIN || voice->adsr.envelope.increment))
                psx_spu_adsr_tick(&voice->adsr);
            unsigned action = psx_spu_source_advance(&voice->source, pitch,
                                                     voice->registers[7], !!(noise_mask & bit));
            if (action & PSX_SPU_SOURCE_END) mix->ended |= bit;
            if (action & PSX_SPU_SOURCE_MUTE) psx_spu_adsr_force_off(&voice->adsr);
            for (unsigned channel = 0; channel < 2; ++channel)
                if (voice->volume[channel].active) psx_spu_volume_tick(&voice->volume[channel]);
        }
        if (i == 1 || i == 3) mix->capture[i >> 1] = clamp_sample(sample);
    }
}

/* The Gaussian coefficients a source phase uses, in sample order: {g[255-p], g[511-p], g[256+p], g[p]}.
 * The same values and summation order as spu_source_interpolate; one row per phase keeps them together. */
static int16_t gauss4[256][4];
/* The same rows as halfword pairs, for the steady loops: {g0 | g1 << 16, g2 | g3 << 16} (16-bit multiplies). */
static uint32_t gauss4w[256][2];
static int gauss4_ready;
static void gauss4_init(void) {
    for (unsigned p = 0; p < 256; ++p) {
        gauss4[p][0] = psx_spu_gauss[255 - p];
        gauss4[p][1] = psx_spu_gauss[511 - p];
        gauss4[p][2] = psx_spu_gauss[256 + p];
        gauss4[p][3] = psx_spu_gauss[p];
        gauss4w[p][0] = (uint16_t)gauss4[p][0] | (uint32_t)(uint16_t)gauss4[p][1] << 16;
        gauss4w[p][1] = (uint16_t)gauss4[p][2] | (uint32_t)(uint16_t)gauss4[p][3] << 16;
    }
    gauss4_ready = 1;
}

/* gauss_sample's value, its envelope product and the two volume products, all 16 x 16 bits: the interpolated
 * sample, the envelope level and both volume levels are halfwords (`volumes`: left | right << 16). */
static inline __attribute__((always_inline)) int32_t steady_sample(const int16_t *samples, uint32_t counter,
                                                                   int32_t level) {
    const int16_t *at = samples + (counter >> 12);
    const uint32_t *c = gauss4w[(counter >> 4) & 255];
    int32_t g = at[0] * (int16_t)c[0] + at[1] * (int16_t)(c[0] >> 16) +
                at[2] * (int16_t)c[1] + at[3] * (int16_t)(c[1] >> 16);
    return ((int16_t)(g >> 15) * (int16_t)level) >> 15;
}

static inline __attribute__((always_inline)) int32_t gauss_sample(const int16_t *samples, uint32_t counter) {
    const int16_t *at = samples + (counter >> 12), *c = gauss4[(counter >> 4) & 255];
    return at[0] * c[0] + at[1] * c[1] + at[2] * c[2] + at[3] * c[3];
}

/* A voice without noise, pitch modulation or a volume sweep, from sample s to the span's end: exactly the
 * single-sample mixer's steps. The source position and the whole ADSR state are kept in locals whose address
 * never escapes, so stores to the mix buffers don't force reloads; the voice struct is written back around the
 * rare out-of-line steps (block crossing and fetch, ADSR phase change, mute). Stops early only when the voice
 * switched off and off voices don't fetch (the caller's per-sample loop then skips it). Returns the next sample. */
static __attribute__((noinline)) unsigned fast_span(PsxSpuVoice *restrict voice, unsigned s, unsigned n,
        const uint8_t *ram, int32_t (*restrict dry)[2], int32_t (*restrict send)[2], int32_t *restrict keep,
        int16_t (*restrict capture)[2], unsigned capture_channel, int fetch_off, uint32_t bit,
        uint32_t *restrict ended, int32_t *restrict last) {
    PsxSpuSource *src = &voice->source;
    const uint32_t pitch = voice->registers[2] > 0x3fff ? 0x3fff : voice->registers[2];
    const int32_t left = voice->volume[0].level, right = voice->volume[1].level;
    const int16_t *samples = src->samples;
    PsxSpuAdsr adsr = voice->adsr;
    uint32_t counter = src->counter;
    int32_t sample = *last;
    if (!src->fetched) {
        psx_spu_source_fetch(src, ram, &voice->registers[7]);
    }
    for (; s < n; ++s) {
        if (adsr.phase == PSX_SPU_ADSR_OFF && !fetch_off) goto done;
        if (!keep && !capture &&
            (adsr.phase == PSX_SPU_ADSR_OFF || (adsr.phase == PSX_SPU_ADSR_SUSTAIN && !adsr.envelope.increment))) {
            /* The envelope holds: run to the block crossing or the span's end with nothing else per sample. */
            const int32_t level = adsr.level;
            if (!level) {
                sample = 0; /* contributes nothing: only the position moves */
                for (;;) {
                    counter += pitch;
                    if (counter >= (PSX_SPU_BLOCK_SAMPLES << 12)) break;
                    if (++s == n) goto done;
                }
            } else {
                /* Pointer-walked, so the loop keeps everything in registers. */
                const uint32_t volumes = (uint16_t)left | (uint32_t)(uint16_t)right << 16;
                int32_t (*d)[2] = dry + s, (*const end)[2] = dry + n;
                if (send) {
                    int32_t (*w)[2] = send + s;
                    for (;;) {
                        sample = steady_sample(samples, counter, level);
                        int32_t l = (sample * (int16_t)volumes) >> 15, r = (sample * (int16_t)(volumes >> 16)) >> 15;
                        (*d)[0] += l; (*d)[1] += r;
                        (*w)[0] += l; (*w)[1] += r;
                        counter += pitch;
                        if (counter >= (PSX_SPU_BLOCK_SAMPLES << 12)) break;
                        ++w;
                        if (++d == end) { s = n; goto done; }
                    }
                } else {
                    for (;;) {
                        sample = steady_sample(samples, counter, level);
                        (*d)[0] += (sample * (int16_t)volumes) >> 15;
                        (*d)[1] += (sample * (int16_t)(volumes >> 16)) >> 15;
                        counter += pitch;
                        if (counter >= (PSX_SPU_BLOCK_SAMPLES << 12)) break;
                        if (++d == end) { s = n; goto done; }
                    }
                }
                s = (unsigned)(d - dry);
            }
        } else {
            sample = 0;
            if (adsr.level) sample = ((int16_t)(gauss_sample(samples, counter) >> 15) * adsr.level) >> 15;
            /* spu_adsr_tick, on the local copy; the phase change itself runs on the voice. */
            if (adsr.phase != PSX_SPU_ADSR_OFF && (adsr.phase != PSX_SPU_ADSR_SUSTAIN || adsr.envelope.increment)) {
                if (adsr.envelope.increment) spu_envelope_tick(&adsr.envelope, &adsr.level);
                if (adsr.phase != PSX_SPU_ADSR_SUSTAIN &&
                    (adsr.envelope.decrease ? adsr.level <= adsr.target : adsr.level >= adsr.target)) {
                    voice->adsr = adsr;
                    psx_spu_adsr_advance_phase(&voice->adsr);
                    adsr = voice->adsr;
                }
            }
            if (keep) keep[s] = sample;
            int32_t l = (sample * left) >> 15, r = (sample * right) >> 15;
            dry[s][0] += l;
            dry[s][1] += r;
            if (send) send[s][0] += l, send[s][1] += r;
            if (capture) capture[s][capture_channel] = clamp_sample(sample);
            counter += pitch;
            if (counter < (PSX_SPU_BLOCK_SAMPLES << 12)) continue;
        }
        /* spu_source_advance's block step for sample s; then the fetch the next sample would do first. Mixing
         * doesn't depend on it, so it may follow the sample's mix. */
        src->counter = counter - pitch;
        unsigned action = spu_source_advance(src, pitch, voice->registers[7], 0);
        if (action & PSX_SPU_SOURCE_END) *ended |= bit;
        if (action & PSX_SPU_SOURCE_MUTE) {
            voice->adsr = adsr;
            psx_spu_adsr_force_off(&voice->adsr);
            adsr = voice->adsr;
        }
        counter = src->counter;
        if (s + 1 < n && (adsr.phase != PSX_SPU_ADSR_OFF || fetch_off))
            psx_spu_source_fetch(src, ram, &voice->registers[7]);
    }
done:
    src->counter = counter;
    voice->adsr = adsr;
    *last = sample;
    return s;
}

static inline __attribute__((always_inline)) uint32_t modulated_pitch(int32_t signed_pitch, int32_t previous) {
    uint32_t pitch = (uint16_t)((signed_pitch * (clamp_sample(previous) + 32768)) >> 15);
    return pitch > 0x3fff ? 0x3fff : pitch;
}

/* fast_span at two ticks an output sample (psx_spu_ticks): the sample interpolated and mixed once, each tick's envelope
 * and source steps as fast_span's. `modulation`: the previous voice's samples, this voice's pitch modulated by them
 * (its pitch then the sample's, both its ticks the same, as psx_spu_mix_voices_block's per-sample path) */
static inline __attribute__((always_inline)) unsigned span2_body(PsxSpuVoice *restrict voice, unsigned s, unsigned n,
        const uint8_t *ram, int32_t (*restrict dry)[2], int32_t (*restrict send)[2], int32_t *restrict keep,
        int16_t (*restrict capture)[2], unsigned capture_channel, int fetch_off, uint32_t bit,
        uint32_t *restrict ended, int32_t *restrict last, const int32_t *restrict modulation) {
    PsxSpuSource *src = &voice->source;
    const uint32_t register_pitch = voice->registers[2] > 0x3fff ? 0x3fff : voice->registers[2];
    const int32_t signed_pitch = (int16_t)voice->registers[2];
#define PITCH_AT(s) (modulation ? modulated_pitch(signed_pitch, modulation[s]) : register_pitch)
    const int32_t left = voice->volume[0].level, right = voice->volume[1].level;
    PsxSpuAdsr adsr = voice->adsr;
    uint32_t counter = src->counter;
    int32_t sample = *last;
    if (!src->fetched) psx_spu_source_fetch(src, ram, &voice->registers[7]);
    for (; s < n; ++s) {
        if (adsr.phase == PSX_SPU_ADSR_OFF && !fetch_off) goto done;
        uint32_t pitch = PITCH_AT(s);
        const int steady = adsr.phase == PSX_SPU_ADSR_OFF || (adsr.phase == PSX_SPU_ADSR_SUSTAIN && !adsr.envelope.increment);
        /* An envelope moving, but slowly: its level changes only when its counter reaches 0x8000, and until then its
         * increment is the same each tick (the exponential rise's adjustment is by the level). The samples whose two
         * ticks all come before that change are steady ones too, their ticks the counter's alone: they go through the
         * steady loop, and the counter is moved on by their ticks at once. (An Old 3DS: the voices in a long attack,
         * decay or release took half the sound thread's time on the airship, 9.5 of 21 ms a VBlank) */
        unsigned run_end = n;
        uint32_t run_inc = 0;
        int pseudo = 0;
        if (!steady) {
            uint32_t inc = adsr.envelope.increment;
            const int32_t lv = adsr.level;
            if (adsr.envelope.exponential && !adsr.envelope.decrease && lv >= 0x6000) {
                if (adsr.envelope.rate >= 44) inc >>= 2;
                else if (adsr.envelope.rate >= 40) inc >>= 1;
            }
            const int reached = adsr.phase != PSX_SPU_ADSR_SUSTAIN &&
                                (adsr.envelope.decrease ? lv <= adsr.target : lv >= adsr.target);
            const uint32_t c = adsr.envelope.counter;
            if (!reached && inc <= 0x8000 && c < 0x8000) {
                uint32_t m = n - s;
                if (inc) {
                    uint32_t k = (0x8000 - c + inc - 1) / inc; /* (the tick the level changes at) */
                    if ((k - 1) / 2 < m) m = (k - 1) / 2;
                }
                if (m) pseudo = 1, run_end = s + m, run_inc = adsr.envelope.increment ? inc * 2 : 0;
            }
        }
        if (steady || pseudo) {
            /* The envelope holds: samples to the block crossing (in either of a sample's two ticks) or the span's end,
             * nothing else per sample (fast_span's loop, two steps of the position each) */
            const unsigned s0 = s;
            const int32_t level = adsr.level;
            const uint32_t volumes = (uint16_t)left | (uint32_t)(uint16_t)right << 16;
            const int16_t *samples = src->samples;
            int second = 0; /* (the crossing in the sample's second tick) */
            for (;;) {
                if (level) {
                    sample = steady_sample(samples, counter, level);
                    int32_t l = (sample * (int16_t)volumes) >> 15, r = (sample * (int16_t)(volumes >> 16)) >> 15;
                    dry[s][0] += l, dry[s][1] += r;
                    if (send) send[s][0] += l, send[s][1] += r;
                } else sample = 0;
                if (keep || capture) { /* (the next voice's modulation, the capture of voices 1 and 3) */
                    if (keep) keep[s] = sample;
                    if (capture) capture[s][capture_channel] = clamp_sample(sample);
                }
                counter += pitch;
                if (counter >= (PSX_SPU_BLOCK_SAMPLES << 12)) break;
                counter += pitch;
                if (counter >= (PSX_SPU_BLOCK_SAMPLES << 12)) { second = 1; break; }
                if (++s == run_end) {
                    adsr.envelope.counter += run_inc * (s - s0);
                    if (s == n) goto done;
                    --s; /* (the outer loop's step brings it back: this sample as the envelope's) */
                    goto next;
                }
                if (modulation) pitch = PITCH_AT(s);
            }
            adsr.envelope.counter += run_inc * (s - s0 + 1); /* (the crossing's sample: both its ticks) */
            src->counter = counter - pitch;
            unsigned action = spu_source_advance(src, pitch, voice->registers[7], 0);
            if (action & PSX_SPU_SOURCE_END) *ended |= bit;
            if (action & PSX_SPU_SOURCE_MUTE) {
                voice->adsr = adsr;
                psx_spu_adsr_force_off(&voice->adsr);
                adsr = voice->adsr;
            }
            counter = src->counter;
            if (!second) counter += pitch; /* (the sample's second tick, past the crossing: no other one) */
            if (s + 1 < n && (adsr.phase != PSX_SPU_ADSR_OFF || fetch_off)) psx_spu_source_fetch(src, ram, &voice->registers[7]);
            continue;
        }
        sample = adsr.level ? (steady ? steady_sample(src->samples, counter, adsr.level)
                                      : ((int16_t)(gauss_sample(src->samples, counter) >> 15) * adsr.level) >> 15)
                            : 0;
        if (keep) keep[s] = sample;
        int32_t l = (sample * left) >> 15, r = (sample * right) >> 15;
        dry[s][0] += l;
        dry[s][1] += r;
        if (send) send[s][0] += l, send[s][1] += r;
        if (capture) capture[s][capture_channel] = clamp_sample(sample);
        int crossed = 0;
        for (int t = 0; t < 2; ++t) {
            if (!steady && adsr.phase != PSX_SPU_ADSR_OFF && (adsr.phase != PSX_SPU_ADSR_SUSTAIN || adsr.envelope.increment)) {
                if (adsr.envelope.increment) spu_envelope_tick(&adsr.envelope, &adsr.level);
                if (adsr.phase != PSX_SPU_ADSR_SUSTAIN &&
                    (adsr.envelope.decrease ? adsr.level <= adsr.target : adsr.level >= adsr.target)) {
                    voice->adsr = adsr;
                    psx_spu_adsr_advance_phase(&voice->adsr);
                    adsr = voice->adsr;
                }
            }
            counter += pitch;
            if (counter >= (PSX_SPU_BLOCK_SAMPLES << 12)) { /* (at most one crossing in two ticks: pitch < a block) */
                src->counter = counter - pitch;
                unsigned action = spu_source_advance(src, pitch, voice->registers[7], 0);
                if (action & PSX_SPU_SOURCE_END) *ended |= bit;
                if (action & PSX_SPU_SOURCE_MUTE) {
                    voice->adsr = adsr;
                    psx_spu_adsr_force_off(&voice->adsr);
                    adsr = voice->adsr;
                }
                counter = src->counter;
                crossed = 1;
            }
        }
        if (crossed && s + 1 < n && (adsr.phase != PSX_SPU_ADSR_OFF || fetch_off))
            psx_spu_source_fetch(src, ram, &voice->registers[7]);
    next:;
    }
done:
    src->counter = counter;
    voice->adsr = adsr;
    *last = sample;
    return s;
#undef PITCH_AT
}

static __attribute__((noinline)) unsigned fast_span2(PsxSpuVoice *restrict voice, unsigned s, unsigned n,
        const uint8_t *ram, int32_t (*restrict dry)[2], int32_t (*restrict send)[2], int32_t *restrict keep,
        int16_t (*restrict capture)[2], unsigned capture_channel, int fetch_off, uint32_t bit,
        uint32_t *restrict ended, int32_t *restrict last) {
    return span2_body(voice, s, n, ram, dry, send, keep, capture, capture_channel, fetch_off, bit, ended, last, NULL);
}

/* (An Old 3DS: the voices modulated, the airship's engine, were 4.6 ms of its 21 a VBlank in the per-sample path) */
static __attribute__((noinline)) unsigned fast_span2_modulated(PsxSpuVoice *restrict voice, unsigned s,
        unsigned n, const uint8_t *ram, int32_t (*restrict dry)[2], int32_t (*restrict send)[2],
        int32_t *restrict keep, int16_t (*restrict capture)[2], unsigned capture_channel, int fetch_off, uint32_t bit,
        uint32_t *restrict ended, int32_t *restrict last, const int32_t *restrict modulation) {
    return span2_body(voice, s, n, ram, dry, send, keep, capture, capture_channel, fetch_off, bit, ended, last,
                      modulation);
}

/* The same arithmetic as psx_spu_mix_voices, for n consecutive samples at once: each voice runs its whole span
 * before the next, with its state kept local. Pitch modulation reads the previous voice's post-ADSR samples
 * from a buffer, so voice order and values are identical. The caller applies key events before the span and
 * must ensure no voice fetches SPU RAM that capture or reverb writes during it (spu_core.c). */
void psx_spu_mix_voices_block(PsxSpuVoice voices[PSX_SPU_VOICES], const uint8_t *ram, unsigned n,
                                      const int16_t *noise, uint32_t noise_mask, uint32_t modulation_mask,
                                      uint32_t reverb_mask, int fetch_off_voices, PsxSpuVoiceBlock *out) {
    static int32_t previous_buffer[2][PSX_SPU_BLOCK_SPAN];
    int32_t *previous = previous_buffer[0], *current = previous_buffer[1];
    if (!gauss4_ready) gauss4_init();
    memset(out, 0, sizeof *out);
    modulation_mask &= ~1u; /* voice 0 is never modulated, so nothing reads a buffer before voice 0's */
    for (unsigned i = 0; i < PSX_SPU_VOICES; ++i) {
        PsxSpuVoice *voice = &voices[i];
        uint32_t bit = 1u << i;
        const int keep = (modulation_mask >> (i + 1)) & 1; /* only a modulated next voice reads `current` */
        if (voice->adsr.phase == PSX_SPU_ADSR_OFF && !fetch_off_voices) {
            voice->last_sample = 0;
            if (keep) memset(current, 0, n * sizeof *current);
        } else {
            const int noisy = !!(noise_mask & bit), modulated = !!(modulation_mask & bit);
            const int reverb = !!(reverb_mask & bit);
            int32_t sample = 0;
            for (unsigned s = 0; s < n; ++s) {
                if (voice->adsr.phase == PSX_SPU_ADSR_OFF && !fetch_off_voices) {
                    /* Ended inside the span: skipped from here on, as in the single-sample mixer. */
                    current[s] = sample = 0;
                    continue;
                }
                if (!noisy && modulated && psx_spu_ticks == 2 && !voice->volume[0].active && !voice->volume[1].active) {
                    unsigned next = fast_span2_modulated(voice, s, n, ram, out->dry, reverb ? out->reverb_send : NULL,
                                                         keep ? current : NULL, (i == 1 || i == 3) ? out->capture : NULL,
                                                         i >> 1, fetch_off_voices, bit, &out->ended, &sample, previous);
                    s = next - 1;
                    continue;
                }
                if (!noisy && !modulated && !voice->volume[0].active && !voice->volume[1].active) {
                    unsigned next = (psx_spu_ticks == 2 ? fast_span2 : fast_span)(voice, s, n, ram, out->dry, reverb ? out->reverb_send : NULL,
                                              keep ? current : NULL, (i == 1 || i == 3) ? out->capture : NULL,
                                              i >> 1, fetch_off_voices, bit, &out->ended, &sample);
                    s = next - 1; /* the loop's ++s: next is n, or a switched-off voice's next sample */
                    continue;
                }
                if (!voice->source.fetched)
                    psx_spu_source_fetch(&voice->source, ram, &voice->registers[7]);
                sample = 0;
                if (voice->adsr.level) {
                    sample = noisy ? noise[s] : spu_source_interpolate(&voice->source);
                    sample = (sample * voice->adsr.level) >> 15;
                }
                uint16_t pitch = voice->registers[2];
                if (modulated) {
                    int32_t signed_pitch = pitch;
                    if (signed_pitch >= 32768) signed_pitch -= 65536;
                    pitch = (uint16_t)((signed_pitch * (clamp_sample(previous[s]) + 32768)) >> 15);
                }
                current[s] = sample;
                for (unsigned channel = 0; channel < 2; ++channel) {
                    int32_t value = (sample * voice->volume[channel].level) >> 15;
                    out->dry[s][channel] += value;
                    if (reverb) out->reverb_send[s][channel] += value;
                }
                for (unsigned t = 0; t < psx_spu_ticks; ++t) { /* (each tick's steps, the sample mixed once) */
                    if (voice->adsr.phase != PSX_SPU_ADSR_OFF &&
                        (voice->adsr.phase != PSX_SPU_ADSR_SUSTAIN || voice->adsr.envelope.increment))
                        spu_adsr_tick(&voice->adsr);
                    unsigned action = spu_source_advance(&voice->source, pitch, voice->registers[7], noisy);
                    if (action & PSX_SPU_SOURCE_END) out->ended |= bit;
                    if (action & PSX_SPU_SOURCE_MUTE) psx_spu_adsr_force_off(&voice->adsr);
                    for (unsigned channel = 0; channel < 2; ++channel)
                        if (voice->volume[channel].active) spu_volume_tick(&voice->volume[channel]);
                    if (t + 1 < psx_spu_ticks && !voice->source.fetched)
                        psx_spu_source_fetch(&voice->source, ram, &voice->registers[7]); /* (the next tick's block) */
                }
                if (i == 1 || i == 3) out->capture[s][i >> 1] = clamp_sample(sample);
            }
            voice->last_sample = sample;
        }
        int32_t *swap = previous;
        previous = current;
        current = swap;
    }
}
