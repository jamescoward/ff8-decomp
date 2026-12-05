/**
 * @file
 * @brief C for the handwritten asm in src/field/99B8.s, for the native port.
 *
 * The PS1 build assembles src/field/99B8.s and never compiles this file (its subsegment is
 * hasm). The port builds this instead (port/tools/gen_build.py).
 */
#include "common.h"
#include "psxsdk/libetc.h"
#include "psxsdk/libgpu.h"
#include "field/99B8.h"

#define TILE_S8(t, off) (*(s8 *)((u8 *)(t) + (off)))
#define TILE_S16(t, off) (*(s16 *)((u8 *)(t) + (off)))
#define TILE_U16(t, off) (*(u16 *)((u8 *)(t) + (off)))
#define TILE_S32(t, off) (*(s32 *)((u8 *)(t) + (off)))

/* Links tile into the ordering-table entry ot, keeping the length byte it was given. */
static void linkTag(u32 *ot, u32 *tag) {
    u32 head = *ot;

    *tag = (*tag & 0xFF000000) | (head & 0xFFFFFF);
    *ot = (head & 0xFF000000) | ((u32)tag & 0xFFFFFF);
}

/**
 * @brief Builds a sprite for each background tile in view and links it into the ordering
 * table, with a texture page change before each run of tiles on a new page.
 *
 * The scratchpad holds the view's bounds (word 0x40: x min and max, word 0x41: y min and
 * max), each layer's scroll (from word 0x20), wrap flag (from word 0x30) and wrap size (from
 * word 0x44), and the animation state of each tile group (from word 0).
 *
 * @param ot     the ordering table
 * @param sprite the sprites to fill
 * @param tpage  the texture page primitives to fill
 * @param tile   the tiles, 0x10 bytes each, ending with x 0x7FFF
 */
int func_800A19B8(u32 *ot, SPRT_16 *sprite, DR_TPAGE *tpage, u8 *tile) {
    s32 bounds = *(s32 *)getScratchAddr(0x40);
    s32 xMin = (s16)bounds;
    s32 xMax = bounds >> 16;
    s32 yMin;
    s32 yMax;
    s32 layer;
    s32 scroll;
    s32 wrap;
    s32 x;
    s32 y;
    s32 group;
    s32 state;
    s32 page;
    u32 *entry;

    bounds = *(s32 *)getScratchAddr(0x41);
    yMin = (s16)bounds;
    yMax = bounds >> 16;

    while (1) {
        x = TILE_S16(tile, 0);
        if (x == 0x7FFF) {
            return 0;
        }
        y = TILE_S16(tile, 2);
        layer = TILE_S8(tile, 0xC) * 2;
        scroll = *(s32 *)((u8 *)getScratchAddr(0x20) + layer);
        x += (s16)scroll;
        y += scroll >> 16;
        if (*(u16 *)((u8 *)getScratchAddr(0x30) + layer) != 0) {
            wrap = *(s32 *)((u8 *)getScratchAddr(0x44) + layer);
            if (xMin - x > 0) {
                x += wrap & 0xFFFF;
            } else if (xMax - x < 0) {
                x -= wrap & 0xFFFF;
            }
            if (yMin - y > 0) {
                y += wrap >> 16;
            } else if (yMax - y < 0) {
                y -= wrap >> 16;
            }
        }
        sprite->x0 = x;
        sprite->y0 = y;
        if (x - xMin > 0 && x - xMax <= 0 && y - yMin > 0 && y - yMax <= 0) {
            group = TILE_U16(tile, 0xE) & 0xFF;
            state = TILE_U16(tile, 0xE) >> 8;
            if (group != 0xFF) {
                /* A tile of an animated group is drawn only in its group's current state. */
                bounds = *(s32 *)getScratchAddr(group);
                if (state != bounds >> 24) {
                    goto next;
                }
                sprite->r0 = bounds;
                sprite->g0 = bounds >> 8;
                sprite->b0 = bounds >> 16;
            }
            entry = ot + TILE_U16(tile, 4);
            sprite->tag = 0x03000000;
            linkTag(entry, &sprite->tag);
        }
    next:
        page = TILE_S32(tile, 4);
        sprite++;
        tile += 0x10;
        if (page != TILE_S32(tile, 4)) {
            /* The next tile is on another texture page or ordering-table entry. */
            setlen(tpage, 1);
            tpage->code[0] = 0xE1000000 | ((page >> 16) & 0x9FF);
            linkTag(ot + (page & 0xFFFF), &tpage->tag);
            tpage++;
        }
    }
}
