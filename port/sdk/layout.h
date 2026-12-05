/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The PS1 sizes and field offsets of the SDK structures the game passes to the SDK. Both sides
 * must have them: layout_game.c checks the decompilation's include/psxsdk/ against them, and
 * layout_psyz.c checks PSY-Z's psyz/include/, so a struct the two disagree on stops the build.
 * The values are Psy-Q's.
 */
#ifndef PORT_SDK_LAYOUT_H
#define PORT_SDK_LAYOUT_H

#include <stddef.h>

#define LAYOUT_SIZE(type, size) _Static_assert(sizeof(type) == (size), "size of " #type)
#define LAYOUT_AT(type, field, off) _Static_assert(offsetof(type, field) == (off), #type "." #field)

#define SDK_LAYOUT_CHECKS                                                                           \
    LAYOUT_SIZE(RECT, 8);                                                                           \
    LAYOUT_AT(RECT, w, 4);                                                                          \
    LAYOUT_SIZE(DISPENV, 0x14);                                                                     \
    LAYOUT_AT(DISPENV, screen, 8);                                                                  \
    LAYOUT_AT(DISPENV, isinter, 0x10);                                                              \
    LAYOUT_AT(DISPENV, isrgb24, 0x11);                                                              \
    LAYOUT_SIZE(DR_ENV, 0x40);                                                                      \
    LAYOUT_SIZE(DRAWENV, 0x5C);                                                                     \
    LAYOUT_AT(DRAWENV, ofs, 8);                                                                     \
    LAYOUT_AT(DRAWENV, tw, 0xC);                                                                    \
    LAYOUT_AT(DRAWENV, tpage, 0x14);                                                                \
    LAYOUT_AT(DRAWENV, dtd, 0x16);                                                                  \
    LAYOUT_AT(DRAWENV, dfe, 0x17);                                                                  \
    LAYOUT_AT(DRAWENV, isbg, 0x18);                                                                 \
    LAYOUT_AT(DRAWENV, r0, 0x19);                                                                   \
    LAYOUT_AT(DRAWENV, b0, 0x1B);                                                                   \
    LAYOUT_AT(DRAWENV, dr_env, 0x1C);                                                               \
    LAYOUT_SIZE(P_TAG, 8);                                                                          \
    LAYOUT_AT(P_TAG, code, 7);                                                                      \
    LAYOUT_SIZE(TILE, 0x10);                                                                        \
    LAYOUT_AT(TILE, w, 0xC);                                                                        \
    LAYOUT_SIZE(TILE_1, 0xC);                                                                       \
    LAYOUT_SIZE(SPRT, 0x14);                                                                        \
    LAYOUT_AT(SPRT, clut, 0xE);                                                                     \
    LAYOUT_AT(SPRT, w, 0x10);                                                                       \
    LAYOUT_SIZE(SPRT_8, 0x10);                                                                      \
    LAYOUT_SIZE(SPRT_16, 0x10);                                                                     \
    LAYOUT_SIZE(POLY_F3, 0x14);                                                                     \
    LAYOUT_SIZE(POLY_F4, 0x18);                                                                     \
    LAYOUT_SIZE(POLY_FT3, 0x20);                                                                    \
    LAYOUT_AT(POLY_FT3, tpage, 0x16);                                                               \
    LAYOUT_SIZE(POLY_FT4, 0x28);                                                                    \
    LAYOUT_AT(POLY_FT4, clut, 0xE);                                                                 \
    LAYOUT_AT(POLY_FT4, tpage, 0x16);                                                               \
    LAYOUT_AT(POLY_FT4, x3, 0x20);                                                                  \
    LAYOUT_SIZE(POLY_G3, 0x1C);                                                                     \
    LAYOUT_SIZE(POLY_G4, 0x24);                                                                     \
    LAYOUT_SIZE(POLY_GT3, 0x28);                                                                    \
    LAYOUT_SIZE(POLY_GT4, 0x34);                                                                    \
    LAYOUT_AT(POLY_GT4, tpage, 0x1A);                                                               \
    LAYOUT_AT(POLY_GT4, u3, 0x30);                                                                  \
    LAYOUT_SIZE(LINE_F2, 0x10);                                                                     \
    LAYOUT_SIZE(DR_MODE, 0xC);                                                                      \
    LAYOUT_SIZE(DR_TWIN, 0xC);                                                                      \
    LAYOUT_SIZE(DR_AREA, 0xC);                                                                      \
    LAYOUT_SIZE(DR_OFFSET, 0xC);                                                                    \
    LAYOUT_SIZE(DR_STP, 0xC);                                                                       \
    LAYOUT_SIZE(DR_TPAGE, 8);                                                                       \
    LAYOUT_SIZE(DR_MOVE, 0x18);                                                                     \
    LAYOUT_SIZE(DR_LOAD, 0x44);                                                                     \
    LAYOUT_SIZE(MATRIX, 0x20);                                                                      \
    LAYOUT_AT(MATRIX, t, 0x14);                                                                     \
    LAYOUT_SIZE(VECTOR, 0x10);                                                                      \
    LAYOUT_SIZE(SVECTOR, 8);                                                                        \
    LAYOUT_AT(SVECTOR, vz, 4);                                                                      \
    LAYOUT_SIZE(CVECTOR, 4);                                                                        \
    LAYOUT_SIZE(DVECTOR, 4);                                                                        \
    LAYOUT_SIZE(CdlLOC, 4);                                                                         \
    LAYOUT_AT(CdlLOC, sector, 2);                                                                   \
    LAYOUT_SIZE(CdlATV, 4);                                                                         \
    LAYOUT_SIZE(struct DIRENTRY, 0x28);                                                             \
    LAYOUT_AT(struct DIRENTRY, size, 0x18);                                                         \
    LAYOUT_AT(struct DIRENTRY, next, 0x1C)

#endif
