/* SPDX-License-Identifier: GPL-3.0-or-later */
/* From ff9-3ds port/psx/spu_adpcm.c (https://github.com/maurizi/ff9-3ds, commit c38de6b), GPL-3.0-or-later.
 * Changed for ff8-decomp: the DS's hardware mixing is left out. */
/* PSX SPU ADPCM arithmetic. */
#include "psx_spu_adpcm.h"
#if defined(__ARM_FEATURE_SAT)
#include <arm_acle.h>
#endif

/* The sample clamped to 16 bits: an ARM's SSAT, one instruction for the four of the comparison (the decoder's per
 * sample cost on an Old 3DS: 16 instructions -> 9) */
static inline __attribute__((always_inline)) int saturate16(int sample) {
#if defined(__ARM_FEATURE_SAT)
    return __ssat(sample, 16);
#else
    if ((unsigned)(sample + 32768) > 65535u) sample = (sample >> 31) ^ 32767;
    return sample;
#endif
}

uint8_t psx_spu_decode_block(const uint8_t block[PSX_SPU_BLOCK_BYTES],
                           PsxSpuAdpcmHistory *history,
                           int16_t output[PSX_SPU_BLOCK_SAMPLES]) {
    static const int8_t coefficients[5][2] = {
        {0, 0}, {60, 0}, {115, -52}, {98, -55}, {122, -60}
    };
    unsigned filter = block[0] >> 4;
    unsigned shift = block[0] & 15;
    int previous = history->previous, older = history->older;
    int c1 = filter < 5 ? coefficients[filter][0] : 0;
    int c2 = filter < 5 ? coefficients[filter][1] : 0;
    /* Reserved shifts follow psx-spx/DuckStation; hardware confirmation pending. */
    if (shift > 12) shift = 9;
    if (!c1 && !c2) {
        /* No prediction and all-zero nibbles decode to silence whatever the shift: FF9 parks idle voices on
         * the zeroed CD input buffer, which they keep fetching. Blocks start 16-byte aligned. */
        typedef uint32_t __attribute__((may_alias)) word;
        const word *w = (const word *)__builtin_assume_aligned(block, 4);
        if (!((w[0] >> 16) | w[1] | w[2] | w[3])) {
            for (unsigned i = 0; i < PSX_SPU_BLOCK_SAMPLES; ++i) output[i] = 0;
            history->previous = history->older = 0;
            return block[1];
        }
    }
    /* The nibbles a word at a time (blocks start 16-byte aligned): each one moved to the top bits and shifted down
     * arithmetically, (n << 28) >> (16 + shift), which is n * 4096 >> shift exactly for the shifts up to 12.
     * Round BOTH predictor terms down before summing: no XA-style +32. (The supported ARM/x86 targets implement
     * arithmetic signed right shift.) */
    typedef uint32_t __attribute__((may_alias)) word;
    const word *w = (const word *)__builtin_assume_aligned(block, 4);
    const unsigned down = 16 + shift;
    int16_t *out = output;
    /* (unrolled: the history kept in registers) */
#define ADPCM_NIBBLE(bits, at) do { \
        int sample = (int32_t)(((bits) << (28 - 4 * (at))) & 0xF0000000u) >> down; \
        sample += (previous * c1) >> 6; \
        sample += (older * c2) >> 6; \
        older = previous; \
        previous = saturate16(sample); \
        *out++ = (int16_t)previous; \
    } while (0)
    {
        const uint32_t bits = w[0] >> 16;
        ADPCM_NIBBLE(bits, 0); ADPCM_NIBBLE(bits, 1); ADPCM_NIBBLE(bits, 2); ADPCM_NIBBLE(bits, 3);
    }
    for (unsigned k = 1; k < 4; ++k) {
        const uint32_t bits = w[k];
        ADPCM_NIBBLE(bits, 0); ADPCM_NIBBLE(bits, 1); ADPCM_NIBBLE(bits, 2); ADPCM_NIBBLE(bits, 3);
        ADPCM_NIBBLE(bits, 4); ADPCM_NIBBLE(bits, 5); ADPCM_NIBBLE(bits, 6); ADPCM_NIBBLE(bits, 7);
    }
#undef ADPCM_NIBBLE
    history->previous = (int16_t)previous;
    history->older = (int16_t)older;
    return block[1];
}
