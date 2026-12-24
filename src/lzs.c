/**
 * @file
 * @brief C for the handwritten asm in src/lzs.s, for the native port.
 *
 * The PS1 build assembles src/lzs.s and never compiles this file (its subsegment is hasm).
 * The port has no MIPS, so it builds this instead (port/tools/gen_build.py). Each function
 * does what its asm does, step for step where the order is visible to a caller.
 */
#include "common.h"
#include "lzs.h"

/*
 * The decompressor's state, in D_80039418. func_8003947C decompresses until it has read
 * LZSS_BUDGET bytes, saves where it was and returns 1; cdread.c points src at the next
 * buffer of disc data and calls it again. In the asm, resume holds the code address to jump
 * back to; here it is one of the LZSS_AT_* steps, and the decompressor works on the state in
 * place where the asm keeps it in registers between saves.
 */
typedef struct {
    /* 0x00 */ u8 *src;
    /* 0x04 */ u8 *dst;
    /* 0x08 */ s32 left;     /* compressed bytes still to read */
    /* 0x0C */ u8 *start;    /* the output's start: bytes before it read as zero */
    /* 0x10 */ s32 flags;    /* the current flag byte, shifted right as it is used */
    /* 0x14 */ s32 flagBits; /* flags left in it */
    /* 0x18 */ s32 offsetLow; /* a reference's first byte, when the budget split the two */
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 savedRa;
    /* 0x24 */ s32 resume;
    /* 0x28 */ s32 outputSize; /* the output's start until done, then the output's size */
} LzssRun;

#define LZSS_BUDGET 0x5000

enum {
    LZSS_AT_START,
    LZSS_AT_NEXT_FLAG,
    LZSS_AT_TEST_FLAG,
    LZSS_AT_SHIFT_FLAGS,
    LZSS_AT_REFERENCE_SECOND,
};

LzssState D_80039418;

static s32 LzssWholeGroups(LzssRun *run, s32 budget);

s32 func_80039444(u8 *src, u8 *dest) {
    LzssRun *run = (LzssRun *)&D_80039418;

    run->outputSize = (s32)dest;
    run->src = src;
    run->dst = dest;
    run->start = dest;
    run->resume = LZSS_AT_START;
    /* The asm returns the resume address, which is never zero. */
    return 1;
}

/* The most bytes one flag byte and its eight literals or references take. */
#define LZSS_GROUP_MAX 17

/*
 * Decompresses whole groups of a flag byte and what its eight flags stand for, as long as neither the
 * data nor the budget can end in one, and returns what is left of the budget. It does what the steps
 * of func_8003947C do, but with the state in locals, which takes about half the time.
 */
static s32 LzssWholeGroups(LzssRun *run, s32 budget) {
    u8 *src = run->src;
    u8 *dst = run->dst;
    u8 *start = run->start;
    u8 *from;
    u8 *stop;
    u8 *group;
    s32 left = run->left;
    s32 reference = run->offsetLow;
    s32 length;
    s32 flags;
    s32 used;
    s32 i;

    while (left > LZSS_GROUP_MAX && budget > LZSS_GROUP_MAX) {
        group = src;
        flags = *src++;
        for (i = 0; i < 8; i++) {
            if (flags & 1) {
                *dst++ = *src++;
            } else {
                length = src[1];
                reference = src[0] | (length & 0xF0) << 4;
                src += 2;
                length = (length & 0xF) + 3;
                from = dst - (((u32)(dst - start) - (reference - 0xFEE)) & 0xFFF);
                if (from < start) {
                    stop = dst + length;
                    while (from < start) {
                        *dst++ = 0;
                        from++;
                    }
                    while (dst < stop) {
                        *dst++ = *from++;
                    }
                } else {
                    do {
                        *dst++ = *from++;
                    } while (--length != 0);
                }
            }
            flags >>= 1;
        }
        used = src - group;
        left -= used;
        budget -= used;
    }
    run->src = src;
    run->dst = dst;
    run->left = left;
    run->offsetLow = reference;
    run->flags = 0;
    return budget;
}

/* Returns 1 when the budget runs out (run->resume says where to carry on), 0 when the data is
 * all decompressed (run->outputSize is then its size). */
s32 func_8003947C(void) {
    LzssRun *run = (LzssRun *)&D_80039418;
    s32 budget = LZSS_BUDGET;
    s32 second;
    u8 *end;
    u8 *from;

    if (run->resume == LZSS_AT_START) {
        run->left = *(s32 *)run->src;
        run->src += 4;
        budget -= 4;
        run->flagBits = 0;
        run->resume = LZSS_AT_NEXT_FLAG;
    }
    while (1) {
        switch (run->resume) {
        case LZSS_AT_NEXT_FLAG:
            if (run->flagBits == 0 && run->left > LZSS_GROUP_MAX && budget > LZSS_GROUP_MAX) {
                budget = LzssWholeGroups(run, budget);
            }
            run->resume = LZSS_AT_TEST_FLAG;
            if (run->flagBits == 0) {
                run->flagBits = 8;
                run->flags = *run->src++;
                run->left--;
                budget--;
                if (run->left == 0) {
                    run->outputSize = (s32)run->dst - run->outputSize;
                    return 0;
                }
                if (budget == 0) {
                    return 1;
                }
            }
            break;

        case LZSS_AT_TEST_FLAG:
            if (run->flags & 1) {
                /* A literal byte */
                *run->dst++ = *run->src++;
                run->left--;
                budget--;
                run->resume = LZSS_AT_SHIFT_FLAGS;
                if (run->left == 0) {
                    run->outputSize = (s32)run->dst - run->outputSize;
                    return 0;
                }
                if (budget == 0) {
                    return 1;
                }
                break;
            }
            /* A reference: 12 bits of window position and 4 of length, in two bytes */
            run->offsetLow = *run->src++;
            budget--;
            run->resume = LZSS_AT_REFERENCE_SECOND;
            if (budget == 0) {
                return 1;
            }
            break;

        case LZSS_AT_REFERENCE_SECOND:
            second = *run->src++;
            run->offsetLow |= (second & 0xF0) << 4;
            end = run->dst + (second & 0xF) + 3;
            from = run->dst
                 - ((((u32)run->dst - (u32)run->start) - (run->offsetLow - 0xFEE)) & 0xFFF);
            /* A reference to before the output's start reads zeros. */
            while ((u32)from < (u32)run->start) {
                *run->dst++ = 0;
                from++;
            }
            while ((u32)run->dst < (u32)end) {
                *run->dst++ = *from++;
            }
            run->left -= 2;
            budget--;
            run->resume = LZSS_AT_SHIFT_FLAGS;
            if (run->left == 0) {
                run->outputSize = (s32)run->dst - run->outputSize;
                return 0;
            }
            if (budget <= 0) {
                return 1;
            }
            break;

        case LZSS_AT_SHIFT_FLAGS:
        default:
            run->flags >>= 1;
            run->flagBits--;
            run->resume = LZSS_AT_NEXT_FLAG;
            break;
        }
    }
}

void FastMemCpy(u8 *dest, u8 *src, u32 size) {
    u32 a;
    u32 b;
    u32 c;
    u32 d;

    while (size >= 0x10) {
        a = ((u32 *)src)[0];
        b = ((u32 *)src)[1];
        c = ((u32 *)src)[2];
        d = ((u32 *)src)[3];
        src += 0x10;
        ((u32 *)dest)[0] = a;
        ((u32 *)dest)[1] = b;
        ((u32 *)dest)[2] = c;
        ((u32 *)dest)[3] = d;
        dest += 0x10;
        size -= 0x10;
    }
    while (size != 0) {
        *dest++ = *src++;
        size--;
    }
}

void func_800396E0(void *dst, s32 size) {
    u8 *p = dst;

    while ((u32)size >= 0x10) {
        ((u32 *)p)[0] = 0;
        ((u32 *)p)[1] = 0;
        ((u32 *)p)[2] = 0;
        ((u32 *)p)[3] = 0;
        p += 0x10;
        size -= 0x10;
    }
    /* The asm's sb sits in the delay slot of the test for no bytes left, so when the size is
     * a multiple of 16 it also clears the byte after the buffer. */
    if (size == 0) {
        *p = 0;
    }
    while (size != 0) {
        *p++ = 0;
        size--;
    }
}

/* Entry idx of a table of {offset, size} pairs after a 4-byte header: the table's address plus
 * the offset, with the size in *size. */
u8 *func_80039728(u8 *table, s32 idx, s32 *size) {
    u32 *entry = (u32 *)(table + idx * 8 + 4);

    *size = entry[1];
    return table + entry[0];
}

u8 *getOffsetTableEntry(OffsetTable *table, s32 idx) {
    return (u8 *)table + table->offsets[idx];
}
