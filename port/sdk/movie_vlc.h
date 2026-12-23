/* SPDX-License-Identifier: GPL-3.0-or-later
 * From ff9-3ds port/include/movie_vlc.h (https://github.com/maurizi/ff9-3ds, commit c38de6b). See movie_vlc.c. */
#ifndef MOVIE_VLC_H
#define MOVIE_VLC_H
#include <stddef.h>
#include <stdint.h>

typedef struct { unsigned halfwords, blocks, consumed_bits; } MovieVlcInfo;
/* Make the tables. */
void movie_vlc_init(void);

enum { VLC_OK=0, VLC_HEADER=-1, VLC_TRUNCATED=-2,
       VLC_CAPACITY=-3, VLC_CODE=-4 };
/* Expand a BS v2 stream to an MDEC command followed by run-level codes.
 * movie_vlc_init has to run once first. Capacity counts uint16_t elements, including
 * the command. No allocations; partial output on error.
 * Remaining declared MDEC words are padded with FE00, as in DecDCTvlc2.
 * This stage does not inverse-quantize, perform IDCT or produce pixels. */
int movie_vlc_v2(const uint8_t *bs, size_t bytes,
                     uint16_t *out, size_t capacity, MovieVlcInfo *info);
#endif
