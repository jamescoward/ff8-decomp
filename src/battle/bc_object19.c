#include "common.h"
#include "game.h"
#include "battle.h"
#include "gamestate.h"
#include "battle_results/number.h"
#include "battle/bc_object4.h"
#include "battle/bc_object7.h"
#include "battle/bc_object16.h"
#include "battle/bc_object18.h"
#include "battle/bc_object20.h"
#include "battle/bc_object19.h"
#include "battle/bc_object21.h"
#include "psxsdk/libetc.h"
#include "ui/text.h"

#define FUNC_800D6FA8_ARG0_BASE 3

#define FUNC_800D706C_FLAG_8 0x8
#define FUNC_800D706C_COUNT 4
#define FUNC_800D706C_NAME_PADDING 14
#define FUNC_800D706C_BOX_PADDING 21

#define FUNC_800D85B4_FLAG_3_2 0x02

#define FUNC_800D868C_FLAG_1_4 0x04
#define FUNC_800D868C_FLAG_1_8 0x08

#define FUNC_800D71DC_FLAG_4000 0x4000
#define FUNC_800D71DC_FLAG_2000 0x2000

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 pad2[2];
} func_800D706C_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0x10];
    /** 0x10 */ u8 unk10;
    /** 0x11 */ u8 unk11;
    /** 0x12 */ u8 unk12;
    /** 0x13 */ u8 unk13;
    /** 0x14 */ u8 pad14[4];
    /** 0x18 */ s32 unk18;
    /** 0x1C */ u8 pad1C[8];
    /** 0x24 */ func_800D706C_arg0 *unk24;
} func_800D7110_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[4];
    /** 0x04 */ u8 unk04;
    /** 0x05 */ u8 pad05[3];
    /** 0x08 */ u8 unk08;
    /** 0x09 */ u8 pad09[2];
    /** 0x0B */ u8 unk0B;
    /** 0x0C */ u8 unk0C;
    /** 0x0D */ u8 pad0D[0xB];
    /** 0x18 */ u8 unk18;
    /** 0x19 */ u8 pad19[4];
    /** 0x1D */ u8 unk1D;
    /** 0x1E */ u8 pad1E[6];
    /** 0x24 */ func_800D706C_arg0 *unk24;
} func_800D71DC_arg0;

TSPRT *func_800D6BAC(u32 *arg0, TSPRT *arg1, void *arg2, s32 arg3);
TSPRT *func_800D8B4C(u32 *arg0, TSPRT *arg1, void *arg2, s32 arg3);
TSPRT *func_800D6D80(u32 *arg0, TSPRT *arg1);
static s32 func_800D706C(func_800D706C_arg0 *arg0);
static void func_800D7110(func_800D7110_arg0 *arg0);
static void func_800D72C8(void);
static TSPRT *func_800D87E8(u32 *arg0, TSPRT *arg1);
static TSPRT *func_800D8D7C(u32 *arg0, TSPRT *arg1);
static TSPRT *func_800D87B8(u32 *arg0, TSPRT *arg1);
static void func_800D6FA8(s32 arg0);

typedef struct {
    /** 0x00 */ u8 pad00[0x34];
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
} func_800D6BAC_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x34];
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
    /** 0x38 */ u8 pad38[0xC];
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
} func_800D6D00_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x21];
    /** 0x21 */ u8 unk21;
    /** 0x22 */ u8 pad22[8];
    /** 0x2A */ u8 unk2A;
    /** 0x2B */ u8 pad2B[4];
    /** 0x2F */ u8 unk2F;
    /** 0x30 */ s16 unk30;
    /** 0x32 */ u16 unk32;
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ s16 unk3A;
} func_800D6D80_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x34];
    /** 0x34 */ union {
        /** 0x34 */ D_801032A0_unkC unkC;
        /** 0x34 */ s16 half[4];
    } unk34;
} func_800D6F10_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x34];
    /** 0x34 */ union {
        /** 0x34 */ D_801032A0_unkC unkC;
        /** 0x34 */ s16 half[4];
    } unk34;
} func_800D6AF4_scratch;

typedef struct {
    /** 0x00 */ void (*unk00)(void);
    /** 0x04 */ u8 unk04;
    /** 0x05 */ u8 pad05;
    /** 0x06 */ u8 unk06;
    /** 0x07 */ u8 unk07;
    /** 0x08 */ u8 pad08[2];
    /** 0x0A */ u8 unk0A;
    /** 0x0B */ u8 unk0B;
    /** 0x0C */ u8 pad0C[0xD];
    /** 0x19 */ u8 unk19;
    /** 0x1A */ u8 unk1A;
    /** 0x1B */ u8 unk1B;
    /** 0x1C */ u8 pad1C;
    /** 0x1D */ u8 unk1D;
    /** 0x1E */ u8 unk1E;
    /** 0x1F */ u8 pad1F;
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
    /** 0x24 */ u8 pad24[0xC];
    /** 0x30 */ u16 unk30;
} func_800D8AB0_view;

typedef struct {
    /** 0x00 */ u8 pad00[0x2B];
    /** 0x2B */ s8 unk2B;
    /** 0x2C */ u8 pad2C;
    /** 0x2D */ u8 unk2D;
} func_800D8AB0_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x34];
    /** 0x34 */ union {
        /** 0x34 */ D_801032A0_unkC unkC;
        /** 0x34 */ s16 half[4];
    } unk34;
} func_800D8EAC_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x34];
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
    /** 0x38 */ u8 pad38[0xC];
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
} func_800D8CB4_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x34];
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
} func_800D85B4_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x34];
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ u8 pad3A[0xA];
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
} func_800D868C_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x34];
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
    /** 0x38 */ u8 pad38[0xC];
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
} func_800D8B4C_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x1E];
    /** 0x1E */ u16 unk1E;
} func_800D71DC_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x21];
    /** 0x21 */ u8 unk21;
    /** 0x22 */ u8 pad22[8];
    /** 0x2A */ u8 unk2A;
    /** 0x2B */ u8 pad2B[4];
    /** 0x2F */ u8 unk2F;
    /** 0x30 */ s16 unk30;
    /** 0x32 */ u16 unk32;
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ s16 unk3A;
} func_800D8D7C_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x21];
    /** 0x21 */ u8 unk21;
    /** 0x22 */ u8 pad22;
    /** 0x23 */ u8 unk23;
    /** 0x24 */ u8 pad24[4];
    /** 0x28 */ u8 unk28;
    /** 0x29 */ u8 pad29;
    /** 0x2A */ u8 unk2A;
    /** 0x2B */ u8 pad2B[4];
    /** 0x2F */ u8 unk2F;
    /** 0x30 */ s16 unk30;
    /** 0x32 */ s16 unk32;
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ s16 unk3A;
} func_800D87E8_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x34];
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
    /** 0x38 */ u8 pad38[0xC];
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
} func_800D87B8_scratch;

void func_800D6AF4(s32 a0, s32 a1, s32 a2, BattleCommandArgument *(*a3)(s32)) {
    D_801032A0_Struct *obj;
    func_800D6AF4_scratch *spad;

    obj = &D_801032A0;
    func_800DA3F0(a0, a1, 3, a2, 1, a3);
    obj->unk20.b.unk23 = func_800D6AEC(a0);
    func_800D5C28(2, func_800D90B4, func_800D69BC, func_800DC0CC);
    spad = (func_800D6AF4_scratch *)getScratchAddr(0xE4);
    spad->unk34.half[0] = 26;
    spad->unk34.half[1] = 152;
    spad->unk34.half[2] = obj->unk20.b.unk23;
    spad->unk34.half[3] = 64;
    func_800DA3C0(&spad->unk34.unkC);
    func_800D90B4();
}

#ifdef NON_MATCHING
TSPRT *func_800D6BAC(u32 *arg0, TSPRT *arg1, void *arg2, s32 arg3) {
    func_800D6BAC_scratch *spad;
    D_801032A0_Struct *obj;
    BattleCommandArgument *entry;
    s16 spadX;
    s32 x;
    s32 y;
    s32 count;
    s32 color;

    spad = (func_800D6BAC_scratch *)getScratchAddr(0xE4);
    obj = arg2;
    spadX = spad->unk34;
    x = spadX + 0xC;
    y = spad->unk36 + 7;
    entry = &obj->unk00.fn(obj->unk1B)[arg3];
    y += arg3 % 4 * 13;
    count = entry->count - obj->unk34[arg3];
    color = 7;
    if (count <= 0) {
        return arg1;
    }
    if (entry->flags & BTL_CMD_ARG_UNAVAILABLE) {
        color = 0;
    }
    arg1 = func_800CEE34(arg0, arg1, x, y, getItemName(entry->id), color);
    return drawNumber((P_TAG *)arg0, (SPRT *)arg1, (y << 16) | ((spadX + 0x8A) & 0xFFFF), count, 0x64808080, color);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object19", func_800D6BAC);
#endif

#ifdef NON_MATCHING
TSPRT *func_800D6D00(void *arg0, TSPRT *arg1) {
    func_800D6D00_scratch *spad;
    s32 unk34;
    s32 unk36;

    spad = (func_800D6D00_scratch *)getScratchAddr(0xE4);
    unk34 = spad->unk34;
    unk36 = spad->unk36;
    spad->unk46 = 0;
    spad->unk44 = 0x4C;
    arg1 = func_800CEDF8(arg0, arg1, unk34, unk36);
    spad->unk44 = 0x4D;
    arg1 = func_800CEDF8(arg0, arg1, unk34 + 0x72, unk36);
    return func_800DEB4C(arg0, arg1, 0x15);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object19", func_800D6D00);
#endif


#ifdef NON_MATCHING
TSPRT *func_800D6D80(u32 *arg0, TSPRT *arg1) {
    D_801032A0_Struct *obj;
    func_800D6D80_scratch *spad;
    s32 count;

    obj = &D_801032A0;
    spad = (func_800D6D80_scratch *)getScratchAddr(0xE4);
    if (spad->unk21 != 0 && obj->unk18.sv < 0) {
        obj->unk18.sv = 0;
    }
    if (obj->unk18.sv != 0) {
        arg1 = func_800DBCBC(arg0, arg1);
        spad->unk34 = 26;
        spad->unk36 = 152;
        spad->unk38 = 150;
        spad->unk3A = 64;
        count = obj->unk18.sv;
        if (count < 0) {
            count = -count;
        }
        spad->unk30 = count;
        spad->unk32 = obj->unk28.uv.unk28;
        spad->unk2F = 4;
        spad->unk2A = obj->unk20.b.unk21;
        if (obj->unk30 != 0) {
            arg1 = func_800DEC6C(arg0, arg1, D_80103308.unk28, D_80103308.unk26);
        }
        return func_800DED4C(arg0, arg1, obj, func_800D6BAC, func_800D6D00);
    }
    return arg1;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object19", func_800D6D80);
#endif

/**
 * @brief Return the address of D_800EE9E8.
 */
BattleCommandArgument *func_800D6E8C(s32 arg0) {
    // The slots at the start of D_800EE9E8 have the same 5-byte layout as a command argument.
    return (BattleCommandArgument *)D_800EE9E8.animSlots;
}

/**
 * @brief Initialize battle object 19 with render and update callbacks.
 *
 * Rearranges parameters and calls func_800DA3F0 for initial setup,
 * stores getItemDesc into D_801032A0 render table, registers task
 * callbacks via func_800D5C28, then calls func_800D90B4 for first frame.
 *
 * @param a0 First init parameter.
 * @param a1 Second init parameter.
 * @param a2 Configuration value (passed as fourth arg).
 * @param a3 Third parameter (passed on stack).
 */
void func_800D6E98(s32 a0, s32 a1, s32 a2, BattleCommandArgument *(*a3)(s32)) {
    D_801032A0_Struct *base = &D_801032A0;
    func_800DA3F0(a0, a1, 4, a2, 1, a3);
    base->unk08.fn = getItemDesc;
    func_800D5C28(2, func_800D90B4, func_800D6D80, func_800DC0CC);
    func_800D90B4();
}

#ifdef NON_MATCHING
void func_800D6F10(s32 a0, s32 a1, s32 a2, BattleCommandArgument *(*a3)(s32)) {
    func_800D6F10_scratch *spad;

    func_800DA3F0(a0, a1, 0xD, a2, 2, a3);
    D_801032A0.unk08.fn = getItemDesc;
    func_800D5C28(2, func_800D90B4, func_800D6D80, func_800DC0CC);
    spad = (func_800D6F10_scratch *)getScratchAddr(0xE4);
    spad->unk34.half[0] = 0x1A;
    spad->unk34.half[1] = 0x98;
    spad->unk34.half[2] = 0x96;
    spad->unk34.half[3] = 0x40;
    func_800DA3C0(&spad->unk34.unkC);
    func_800D90B4();
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object19", func_800D6F10);
#endif

static void func_800D6FA8(s32 arg0) {
    BattleAnimSubEntry *entry;
    s32 i;

    arg0 -= FUNC_800D6FA8_ARG0_BASE;
    entry = &D_800EE9E8.subEntries[arg0];
    for (i = 0; i < D_80102F38_COUNT; i++) {
        D_80102F38[i] = entry->array0[i];
    }
}

/**
 * @brief Count the last nonzero entry position in a 4-element array.
 *
 * Iterates 4 entries at stride 4, checking byte[0] of each.
 * Returns the 1-based index of the last nonzero entry, or 0 if all zero.
 *
 * @param a0 Pointer to array of entries (stride 4, first byte checked).
 * @return 1-based position of last nonzero entry, or 0.
 */
s32 func_800D7004(u8 *a0) {
    s32 count = 0;
    s32 i = count;
    do {
        if (*a0 != 0) {
            count = i + 1;
        }
        i++;
        a0 += 4;
    } while (i < 4);
    return count;
}

/**
 * @brief Find last non-zero entry index in a 2-element array (stride 4).
 *
 * Iterates 2 entries at stride 4. Tracks the index of the last non-zero
 * byte found, and returns that index + 1.
 *
 * @param a0 Pointer to array of entries (stride 4, first byte checked).
 * @return Index of last non-zero entry + 1.
 */
s32 func_800D7038(u8 *a0) {
    s32 result = 0;
    s32 i = 0;
    do {
        if (*a0 != 0) {
            result = i;
        }
        i++;
        a0 += 4;
    } while (i < 2);
    return result + 1;
}

static s32 func_800D706C(func_800D706C_arg0 *arg0) {
    u32 max = 0;
    s32 i;

    // Indexing arg0[i] instead of stepping the pointer doesn't match.
    for (i = 0; i < FUNC_800D706C_COUNT; i++, arg0++) {
        u8 *name;
        u32 width;

        if (arg0->unk1 & FUNC_800D706C_FLAG_8) {
            name = func_800AFFF4();
        } else {
            name = getMagicNamePtr(arg0->unk0);
        }
        width = getFirstLineWidth(name) + FUNC_800D706C_NAME_PADDING;
        if (max < width) {
            // Adding the difference keeps the accumulator in $s0, as the original does.
            max += width - max;
        }
    }
    return (max + FUNC_800D706C_BOX_PADDING) / 2 * 2;
}

static void func_800D7110(func_800D7110_arg0 *arg0) {
    s32 count = func_800D7004(&arg0->unk24->unk0);
    s32 width = func_800D706C(arg0->unk24);
    s32 n;

    arg0->unk10 = 122 - width;
    arg0->unk11 = 204 - count * 13;
    arg0->unk13 = width;
    arg0->unk12 = count * 13 + 12;
    if (count & 1) {
        arg0->unk11--;
        arg0->unk12++;
    }
    n = count < 0 ? 0 : count > 15 ? 15 : count;
    arg0->unk18 = (arg0->unk18 & ~0xF) | (n & 0xF);
}

#ifdef NON_MATCHING
void func_800D71DC(func_800D71DC_arg0 *arg0, s32 arg1) {
    func_800D71DC_scratch *spad;
    u16 flags;
    u32 before;
    u32 nibble;

    before = arg0->unk18 & 0xF;
    // Two views of the same battle object, as func_800D7110 reads fields this one doesn't.
    func_800D7110((func_800D7110_arg0 *)arg0);
    spad = (func_800D71DC_scratch *)getScratchAddr(0xE4);
    flags = spad->unk1E;
    if ((flags & FUNC_800D71DC_FLAG_4000) || ((before != (arg0->unk18 & 0xF)) && arg1 != 0)) {
        spad->unk1E = flags & ~FUNC_800D71DC_FLAG_4000;
        func_800A8CA4(arg0->unk04, arg0->unk0B);
        arg0->unk1D = 1;
        // func_800A8CA4 may write the same halfword.
        flags = spad->unk1E;
    }
    if (flags & FUNC_800D71DC_FLAG_2000) {
        spad->unk1E = flags & ~FUNC_800D71DC_FLAG_2000;
        func_800D6FA8(arg0->unk0B);
    }
    nibble = arg0->unk18 & 0xF;
    if (arg0->unk08 >= nibble) {
        arg0->unk08 = nibble - 1;
    }
    arg0->unk0C = arg0->unk24[arg0->unk08].unk0;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object19", func_800D71DC);
#endif

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object19", func_800D72C8);

#ifdef NON_MATCHING
TSPRT *func_800D85B4(u32 *arg0, TSPRT *arg1, void *arg2, s32 arg3) {
    func_800D85B4_scratch *spad;
    func_800D85B4_arg2 *entries;
    func_800D85B4_arg2 *entry;
    u8 *name;
    s32 x;
    s32 y;

    entries = arg2;
    entry = &entries[arg3];
    if (entry->unk0 == 0) {
        return arg1;
    }
    spad = (func_800D85B4_scratch *)getScratchAddr(0xE4);
    x = spad->unk34 + 10;
    y = spad->unk36 + 7 + (arg3 % 4) * 13;
    name = getBattleCommandName(entry->unk0);
    return func_800CEE34(arg0, arg1, x, y, name, (entry->unk3 & FUNC_800D85B4_FLAG_3_2) ? 0 : 7);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object19", func_800D85B4);
#endif

#ifdef NON_MATCHING
TSPRT *func_800D868C(u32 *arg0, TSPRT *arg1, void *arg2, s32 arg3) {
    func_800D868C_scratch *spad;
    func_800D85B4_arg2 *entries;
    func_800D85B4_arg2 *entry;
    u8 *name;
    s32 x;
    s32 y;

    entries = arg2;
    entry = &entries[arg3];
    if (entry->unk0 == 0) {
        return arg1;
    }
    spad = (func_800D868C_scratch *)getScratchAddr(0xE4);
    x = spad->unk34;
    y = spad->unk36 + 7 + (arg3 % 4) * 13;
    if (entry->unk1 & FUNC_800D868C_FLAG_1_8) {
        name = func_800AFFF4();
    } else {
        name = getMagicNamePtr(entry->unk0);
    }
    arg1 = func_800CEE34(arg0, arg1, x + 10, y, name, 7);
    if (entry->unk1 & FUNC_800D868C_FLAG_1_4) {
        spad->unk46 = 0;
        spad->unk44 = 0xC0;
        arg1 = func_800CEDF8(arg0, arg1, x + spad->unk38 - 14, y);
    }
    return arg1;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object19", func_800D868C);
#endif


#ifdef NON_MATCHING
static TSPRT *func_800D87B8(u32 *arg0, TSPRT *arg1) {
    func_800D87B8_scratch *spad;

    spad = (func_800D87B8_scratch *)getScratchAddr(0xE4);
    spad->unk46 = 0;
    spad->unk44 = 0x4F;
    return func_800CEDF8(arg0, arg1, spad->unk34, spad->unk36);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object19", func_800D87B8);
#endif

#ifdef NON_MATCHING
static TSPRT *func_800D87E8(u32 *arg0, TSPRT *arg1) {
    func_800D87E8_scratch *spad;
    u8 *str;
    s32 width;
    s32 x;
    s32 count;

    spad = (func_800D87E8_scratch *)getScratchAddr(0xE4);
    arg1 = func_800DBCBC(arg0, arg1);
    if (D_801032A0.unk1B != 0) {
        switch (D_801032A0.unk1A) {
        case 1:
            str = func_800B00A8();
            break;
        case 3:
            str = getMenuString(0x34);
            break;
        default:
            str = func_800B00C8();
            break;
        }
        width = getTextWidth(str);
        x = (304 - width) / 2;
        spad->unk34 = x;
        spad->unk38 = width + 16;
        spad->unk3A = 30;
        spad->unk23 = 8;
        spad->unk36 = 93;
        arg1 = func_800CEE34(arg0, arg1, x + 8, 102, str, 7);
        arg1 = func_800CF1C0(arg0, arg1, 0x1000, 86);
    }
    spad->unk28 = 0;
    spad->unk2A = 0;
    spad->unk32 = 0;
    count = D_801032A0.unk20.sv.unk22;
    if (count != 0) {
        if (spad->unk21 != 0 && count < 0) {
            D_801032A0.unk20.sv.unk22 = 0;
            count = 0;
        }
        if (count < 0) {
            count = -count;
        }
        if (count != 0) {
            spad->unk34 = D_801032A0.unk14;
            spad->unk36 = D_801032A0.unk15;
            spad->unk38 = D_801032A0.unk16;
            spad->unk30 = count;
            spad->unk3A = D_801032A0.unk17;
            spad->unk2F = D_801032A0.unk18.b >> 4;
            arg1 = func_800DED4C(arg0, arg1, D_801032A0.unk28.ptr, func_800D85B4, func_800D87B8);
        }
    }
    count = D_801032A0.unk20.sv.unk20;
    if (count != 0) {
        if (spad->unk21 != 0 && count < 0) {
            D_801032A0.unk20.sv.unk20 = 0;
            count = 0;
        }
        if (count < 0) {
            count = -count;
        }
        if (count != 0) {
            spad->unk34 = D_801032A0.unk0C.unk4;
            spad->unk36 = D_801032A0.unk0C.unk5;
            spad->unk38 = D_801032A0.unk0C.unk7;
            spad->unk30 = count;
            spad->unk3A = D_801032A0.unk0C.unk6;
            spad->unk2F = D_801032A0.unk18.b & 0xF;
            arg1 = func_800DED4C(arg0, arg1, D_801032A0.unk24.ptr, func_800D868C, func_800D87B8);
        }
    }
    return func_800CF2D0(arg0, arg1);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object19", func_800D87E8);
#endif

/**
 * @brief Set bit 14 (0x4000) of the scratchpad control halfword at 0x1F8003AE.
 *
 * Uses base pointer 0x1F800390 with offset 0x1E to access the control register.
 */
void func_800D8A78(void) {
    s32 base = 0x1F800390;
    REGALLOC_BARRIER(base);
    *(u16 *)(base + 0x1E) |= 0x4000;
}

/**
 * @brief Set bit 13 (0x2000) of the scratchpad control halfword at 0x1F8003AE.
 *
 * Uses base pointer 0x1F800390 with offset 0x1E to access the control register.
 */
void func_800D8A94(void) {
    s32 base = 0x1F800390;
    REGALLOC_BARRIER(base);
    *(u16 *)(base + 0x1E) |= 0x2000;
}

#ifdef NON_MATCHING
void func_800D8AB0(s32 a0, s32 a1, s32 a2, s32 a3) {
    func_800D8AB0_view *view;
    func_800D8AB0_scratch *spad;

    view = (func_800D8AB0_view *)&D_801032A0;
    spad = (func_800D8AB0_scratch *)getScratchAddr(0xE4);
    view->unk06 = a2;
    view->unk07 = a3;
    view->unk04 = a0;
    view->unk0A = a1;
    view->unk20 = 0;
    view->unk22 = 0;
    view->unk00 = NULL;
    view->unk0B = 0xFF;
    view->unk19 = 1;
    spad->unk2B = -1;
    spad->unk2D = 2;
    view->unk1A = 0;
    view->unk1B = 0;
    view->unk1D = 0;
    view->unk1E = 0;
    func_800D5C28(2, func_800D72C8, func_800D87E8, func_800DC0CC);
    view->unk30 = 0;
    func_800D72C8();
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object19", func_800D8AB0);
#endif

#ifdef NON_MATCHING
TSPRT *func_800D8B4C(u32 *arg0, TSPRT *arg1, void *arg2, s32 arg3) {
    func_800D8B4C_scratch *spad;
    D_801032A0_Struct *obj;
    BattleCommandArgument *entry;
    u8 *name;
    s32 spadX;
    s32 x;
    s32 y;
    s32 color;

    spad = (func_800D8B4C_scratch *)getScratchAddr(0xE4);
    obj = arg2;
    spadX = spad->unk34;
    x = spadX + 0xC;
    y = spad->unk36 + 7;
    entry = &obj->unk00.fn(obj->unk1B)[arg3];
    y += (arg3 % 4) * 13;
    if (entry->flags & BTL_CMD_ARG_JUNCTIONED) {
        spad->unk46 = 0;
        spad->unk44 = 0xC0;
        arg1 = func_800CEDF8(arg0, arg1, spadX + 0x4D, y);
    }
    if (entry->count <= 0) {
        return arg1;
    }
    color = 7;
    if (entry->flags & BTL_CMD_ARG_UNAVAILABLE) {
        color = 0;
    }
    name = getMagicNamePtr(entry->id);
    arg1 = func_800CEE34(arg0, arg1, x, y, name, color);
    if (color != 0) {
        arg1 = drawNumberMenuTintDefault((s32)arg0, (s32)arg1, (y << 16) | ((spadX + 0x70) & 0xFFFF), entry->count);
    }
    return arg1;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object19", func_800D8B4C);
#endif

#ifdef NON_MATCHING
TSPRT *func_800D8CB4(u32 *arg0, TSPRT *arg1, D_801032A0_Struct *arg2) {
    func_800D8CB4_scratch *spad;
    s32 x;
    s32 y;
    s32 v;

    spad = (func_800D8CB4_scratch *)getScratchAddr(0xE4);
    x = spad->unk34;
    y = spad->unk36;
    spad->unk46 = 0;
    if (arg2->unk1A == 2) {
        spad->unk44 = 83;
        v = 35;
    } else if (arg2->unk1A == 3) {
        spad->unk44 = 84;
        v = 31;
    } else {
        spad->unk44 = 74;
        v = 30;
    }
    arg1 = func_800CEDF8(arg0, arg1, x, y);
    spad->unk44 = 77;
    arg1 = func_800CEDF8(arg0, arg1, x + 88, y);
    return func_800DEB4C(arg0, arg1, v);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object19", func_800D8CB4);
#endif

#ifdef NON_MATCHING
static TSPRT *func_800D8D7C(u32 *arg0, TSPRT *arg1) {
    D_801032A0_Struct *obj;
    func_800D8D7C_scratch *spad;
    s32 count;

    obj = &D_801032A0;
    spad = (func_800D8D7C_scratch *)getScratchAddr(0xE4);
    if (spad->unk21 != 0 && obj->unk18.sv < 0) {
        obj->unk18.sv = 0;
    }
    if (obj->unk18.sv != 0) {
        arg1 = func_800DBCBC(arg0, arg1);
        spad->unk34 = 26;
        spad->unk36 = 152;
        spad->unk38 = 124;
        spad->unk3A = 64;
        count = obj->unk18.sv;
        if (count < 0) {
            count = -count;
        }
        spad->unk30 = count;
        spad->unk32 = obj->unk28.uv.unk28;
        spad->unk2F = 4;
        spad->unk2A = obj->unk20.b.unk21;
        if (obj->unk30 != 0) {
            arg1 = func_800DEC6C(arg0, arg1, D_80103308.unk28, D_80103308.unk26);
        }
        return func_800DED4C(arg0, arg1, obj, func_800D8B4C, func_800D8CB4);
    }
    return arg1;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object19", func_800D8D7C);
#endif

BattleCommandArgument *func_800D8E88(s32 arg0) {
    return g_battleChars.chars[arg0].magicArgs;
}

#ifdef NON_MATCHING
void func_800D8EAC(s32 a0, s32 a1, s32 a2, s32 a3, BattleCommandArgument *(*a4)(s32)) {
    D_801032A0_Struct *base = &D_801032A0;
    func_800D8EAC_scratch *spad;

    func_800DA3F0(a0, a1, 2, a2, 1, a4);
    func_800D5C28(2, func_800D90B4, func_800D8D7C, func_800DC0CC);
    spad = (func_800D8EAC_scratch *)getScratchAddr(0xE4);
    spad->unk34.half[0] = 0x1A;
    spad->unk34.half[1] = 0x98;
    spad->unk34.half[2] = 0x7C;
    spad->unk34.half[3] = 0x40;
    base->unk1A = a3;
    func_800DA3C0(&spad->unk34.unkC);
    func_800D90B4();
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object19", func_800D8EAC);
#endif

/**
 * @brief Clear bytes at offsets 0x34+ in D_801032A0 based on count at offset 0x24.
 *
 * Reads the count from D_801032A0[0x24]. For i = 0 to count-1, sets
 * D_801032A0[0x34 + i] to zero.
 */
void func_800D8F54(void) {
    D_801032A0_Struct *base = &D_801032A0;
    s32 i = 0;
    if (base->unk24.b.unk24 != 0) {
        do {
            base->unk34[i] = 0;
            i++;
        } while (i < base->unk24.b.unk24);
    }
}

