/**
 * @file
 * @brief C for the handwritten asm in src/282EC.s, for the native port.
 *
 * The PS1 build assembles src/282EC.s and never compiles this file (its subsegment is hasm).
 * The port builds this instead (port/tools/gen_build.py).
 */
#include "common.h"
#include "282EC.h"

/* Copies the u16 table between the two offsets in the header's second word (low half: start,
 * high half: end) to table, with bit 15 cleared, and gives the next word-aligned address
 * after the copy in *outBase. Returns the number of entries. */
s32 func_80037AEC(u8 *header, u16 *table, s32 **outBase) {
    u32 bounds = *(u32 *)(header + 4);
    s16 *from = (s16 *)(header + (bounds & 0xFFFF));
    s16 *end = (s16 *)(header + (bounds >> 16));
    s32 count = 0;

    do {
        *table++ = *from++ & 0x7FFF;
        count++;
    } while ((u32)from < (u32)end);
    *outBase = (s32 *)(((u32)table + 3) & ~3);
    return count;
}

/* The end of the same table, walked an entry at a time. */
u16 *func_80037B44(u8 *header) {
    u32 bounds = *(u32 *)(header + 4);
    u16 *p = (u16 *)(header + (bounds & 0xFFFF));
    u16 *end = (u16 *)(header + (bounds >> 16));

    do {
        p++;
    } while ((u32)p < (u32)end);
    return p;
}

/* Splits a script word: a word with a top byte gives that byte in *outA and the low 24 bits,
 * sign-extended, in *outB. A word without one is given whole in *outA. */
void func_80037B7C(s32 *base, s32 *outA, s32 *outB) {
    s32 word = *base;
    s32 arg = 0; /* the asm leaves $v1 as the caller had it */

    if (word & 0xFF000000) {
        arg = (s32)((u32)word << 8) >> 8;
        word = (u32)word >> 24;
    }
    *outA = word;
    *outB = arg;
}
