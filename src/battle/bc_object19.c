#include "common.h"
#include "game.h"
#include "battle.h"
#include "gamestate.h"
#include "status.h"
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

#define FUNC_800D72C8_COMMAND_COUNT 2
#define FUNC_800D72C8_RESULT_FLAG_80 0x80

extern u16 D_80102F48;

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

// D_801032A0 seen by func_800D71DC and func_800D72C8: the first word, a function pointer in
// D_801032A0_Struct, holds a step number here, and the words at 0x04 and 0x08 hold bytes only.
typedef struct {
    /** 0x00 */ s32 unk00;
    /** 0x04 */ u8 unk04;
    /** 0x05 */ u8 pad05;
    /** 0x06 */ u8 unk06;
    /** 0x07 */ u8 unk07;
    /** 0x08 */ u8 unk08;
    /** 0x09 */ u8 unk09;
    /** 0x0A */ u8 unk0A;
    /** 0x0B */ u8 unk0B;
    /** 0x0C */ u8 unk0C;
    /** 0x0D */ u8 unk0D;
    /** 0x0E */ u16 unk0E;
    /** 0x10 */ u8 unk10;
    /** 0x11 */ u8 unk11;
    /** 0x12 */ u8 pad12[2];
    /** 0x14 */ u8 unk14;
    /** 0x15 */ u8 unk15;
    /** 0x16 */ u8 unk16;
    /** 0x17 */ u8 unk17;
    /** 0x18 */ union {
        /** 0x00 */ s32 word;
        /** 0x00 */ struct {
            /** 0x00 */ u8 unk18;
            /** 0x01 */ u8 unk19;
            /** 0x02 */ u8 unk1A;
            /** 0x03 */ u8 unk1B;
        } byte;
    } unk18;
    /** 0x1C */ s8 unk1C;
    /** 0x1D */ u8 unk1D;
    /** 0x1E */ u8 unk1E;
    /** 0x1F */ u8 pad1F;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
    /** 0x24 */ drawSlot *unk24;
    /** 0x28 */ BattleCommand *unk28;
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
    /** 0x00 */ u8 pad00[0x10];
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u8 pad16[0xA];
    /** 0x20 */ u8 unk20;
    /** 0x21 */ u8 unk21;
    /** 0x22 */ u8 pad22[9];
    /** 0x2B */ s8 unk2B;
    /** 0x2C */ u8 pad2C;
    /** 0x2D */ s8 unk2D;
} func_800D72C8_scratch;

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

    before = arg0->unk18.byte.unk18 & 0xF;
    // Two views of the same battle object, as func_800D7110 reads fields this one doesn't.
    func_800D7110((func_800D7110_arg0 *)arg0);
    spad = (func_800D71DC_scratch *)getScratchAddr(0xE4);
    flags = spad->unk1E;
    if ((flags & FUNC_800D71DC_FLAG_4000) || ((before != (arg0->unk18.byte.unk18 & 0xF)) && arg1 != 0)) {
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
    nibble = arg0->unk18.byte.unk18 & 0xF;
    if (arg0->unk08 >= nibble) {
        arg0->unk08 = nibble - 1;
    }
    arg0->unk0C = arg0->unk24[arg0->unk08].unk0;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object19", func_800D71DC);
#endif

#ifdef NON_MATCHING
static void func_800D72C8(void) {
    func_800D72C8_scratch *spad;
    func_800D71DC_arg0 *obj;
    D_80103420_Struct *entry;
    BattleCommand *command;
    u16 held;
    u16 repeat;
    u16 pressed;
    u16 targets;
    s32 step;
    s32 result;
    s32 row;
    s32 previousRow;
    s32 count;
    s32 port;
    s32 x;
    s32 y;

    if (func_800DD238() != 0) {
        return;
    }
    spad = (func_800D72C8_scratch *)getScratchAddr(0xE4);
    obj = (func_800D71DC_arg0 *)&D_801032A0;
    held = 0;
    repeat = 0;
    pressed = 0;
    if (spad->unk2D == 2) {
        held = spad->unk10;
        repeat = spad->unk12;
        pressed = spad->unk14;
    }
    if (held & (PADLleft | PADLright)) {
        repeat &= ~(PADLup | PADLdown);
        pressed &= ~(PADLup | PADLdown);
    }
    step = func_800D40EC();
    if (step != obj->unk04 || step < 0) {
        obj->unk20 = 0;
        obj->unk22 = 0;
        spad->unk2D = 4;
        func_800D5D84(2);
        func_800D5D84(4);
        func_800D5DD8(7);
        func_800D5C28(2, NULL, NULL, NULL);
        func_800CED0C(0);
        return;
    }
    if (obj->unk0B != 0xFF && !((1 << obj->unk0B) & D_80103160) && obj->unk1E == 0) {
        obj->unk20 = 0;
        obj->unk22 = 0;
        obj->unk00 = 4;
        func_800D11D4(5);
    }
    entry = &D_80103420[obj->unk04];
    if ((g_battleChars.chars[obj->unk04].persistentStatus & STATUS_SILENCE) && obj->unk00 != 4 && obj->unk00 != 5 &&
        obj->unk1E == 0) {
        func_800D11D4(5);
        obj->unk00 = 4;
    }
    step = obj->unk00;
    while (1) {
        switch (step) {
        case 0:
            obj->unk20 = 0;
            obj->unk22 = 0;
            step = 1;
            continue;
        case 1:
            obj->unk20 = 0;
            obj->unk0B = 0xFF;
            port = spad->unk20 & 0xF;
            y = D_80103308.unk13 * 13 + 0xA1;
            func_800DC75C(port, obj->unk06, 0x80, obj->unk07, 0x1D, y);
            result = func_800DB248();
            func_800DC798(port, obj->unk06, 0x80, obj->unk07, 0x1D, y, 1 << (entry->unk68 + 3), result);
            func_800D5D08(2, 2);
            func_800D5D08(4, 2);
            obj->unk00 = 3;
            break;
        case 2:
            obj->unk20 = 0;
            targets = 1 << obj->unk0B;
            func_800DC798(spad->unk20 & 0xF, obj->unk06, 0x80, obj->unk07, 0x1D, D_80103308.unk13 * 13 + 0xA1,
                targets, D_80102F48);
            func_800D5D08(2, 2);
            func_800D5D08(4, 2);
            obj->unk0B = 0xFF;
            obj->unk00 = 3;
            break;
        case 3:
            result = func_800DB280();
            if ((result & 0x7F) == 0) {
                func_800D11D4(5);
                step = 4;
                continue;
            }
            if (repeat & PADRdown) {
                obj->unk0E = result;
                D_80102F48 = func_800DB248();
                step = 6;
                continue;
            }
            if (pressed & PADRup) {
                func_800D11D4(3);
                step = 4;
                continue;
            }
            if (pressed & PADRright) {
                step = 42;
                continue;
            }
            break;
        case 4:
            obj->unk1E = 1;
            if (obj->unk20 > 0) {
                obj->unk20 = -obj->unk20;
            }
            if (obj->unk22 > 0) {
                obj->unk22 = -obj->unk22;
            }
            func_800D0760(0, 0, 0, -1);
            func_800D5D84(2);
            func_800DBC88(0);
            obj->unk00 = 5;
            break;
        case 5:
            func_800D0760(0, 0, 0, -1);
            if (spad->unk21 != 0) {
                spad->unk2B = -1;
                func_800D3F78();
                obj->unk04 = 0xFE;
            }
            break;
        case 6:
            result = func_800DA744(obj->unk0E);
            obj->unk0B = result;
            func_800A8CA4(obj->unk04, obj->unk0B);
            func_800D6FA8(result);
            obj->unk24 = D_80102F38;
            obj->unk28 = g_battleChars.chars[obj->unk04].drawChoices;
            if (func_800D7004(&D_80102F38[0].unk0) == 0) {
                func_800D11D4(5);
                step = 39;
                continue;
            }
            func_800D11D4(2);
            // fallthrough
        case 7:
            obj->unk08 = entry->unk64[obj->unk0B - 3];
            func_800CED0C(1);
            func_800A8CA4(obj->unk04, obj->unk0B);
            func_800D71DC(obj, 0);
            func_800D6FA8(obj->unk0B);
            if (obj->unk1D != 0) {
                count = obj->unk18.byte.unk18 & 0xF;
                if (obj->unk08 >= count) {
                    obj->unk08 = count - 1;
                }
            }
            func_800D0844(-1, 1);
            func_800D5DD8(7);
            // fallthrough
        case 8:
            func_800DBC88(0);
            func_800D0760(obj->unk10 + 7, obj->unk11 + 9 + obj->unk08 * 13, 1, 0);
            func_800D0760(0, 0, 0, 2);
            func_800D5D08(2, 3);
            func_800D5DD8(7);
            obj->unk00 = 11;
            obj->unk1C = spad->unk2B == 1 ? 5 : 0;
            break;
        case 9:
            if (obj->unk20 > 0) {
                obj->unk20 = -obj->unk20;
            }
            if (obj->unk22 > 0) {
                obj->unk22 = -obj->unk22;
            }
            func_800DBC88(0);
            func_800D5DD8(7);
            func_800D0760(0, 0, 0, -1);
            obj->unk00 = 10;
            break;
        case 10:
            if (spad->unk21 == 0) {
                break;
            }
            obj->unk20 = 0;
            obj->unk22 = 0;
            spad->unk2B = -1;
            func_800D6FA8(obj->unk0B);
            func_800D71DC(obj, 1);
            step = 7;
            continue;
        case 11:
            obj->unk1C--;
            func_800D71DC(obj, 1);
            if (obj->unk1D != 0) {
                func_800D5DD8(7);
                step = 9;
                continue;
            }
            if (obj->unk1C >= 0 && spad->unk21 == 0) {
                break;
            }
            spad->unk2B = -1;
            obj->unk20 = 0x200;
            obj->unk00 = 12;
            step = 12;
            continue;
        case 12:
            func_800D71DC(obj, 1);
            if (obj->unk1D != 0) {
                func_800D5DD8(7);
                step = 9;
                continue;
            }
            obj->unk20 += 0x200;
            if (obj->unk20 >= 0x1000) {
                obj->unk20 = 0x1000;
                obj->unk00 = 13;
                step = 13;
                continue;
            }
            if (pressed & PADRup) {
                func_800D11D4(3);
                step = 15;
                continue;
            }
            break;
        case 13:
            func_800D5D08(2, 2);
            func_800D5D08(4, 2);
            func_800D5DD8(2);
            func_800D71DC(obj, 1);
            if (obj->unk1D != 0) {
                func_800D5DD8(7);
                step = 9;
                continue;
            }
            obj->unk00 = 14;
            // fallthrough
        case 14:
            func_800D71DC(obj, 1);
            if (obj->unk1D != 0) {
                func_800D5DD8(7);
                step = 9;
                continue;
            }
            row = obj->unk08;
            if (repeat & PADLdown) {
                previousRow = row;
                do {
                    row++;
                    if (row >= D_80102F38_COUNT) {
                        row = 0;
                    }
                } while (row != previousRow && obj->unk24[row].unk0 == 0);
                obj->unk08 = row;
                func_800D11D4(1);
            }
            if (repeat & PADLup) {
                previousRow = row;
                do {
                    row--;
                    if (row < 0) {
                        row = D_80102F38_COUNT - 1;
                    }
                } while (row != previousRow && obj->unk24[row].unk0 == 0);
                obj->unk08 = row;
                func_800D11D4(1);
            }
            entry->unk64[obj->unk0B - 3] = obj->unk08;
            entry->unk68 = obj->unk0B - 3;
            if (pressed & PADRup) {
                func_800D11D4(3);
                step = 15;
                continue;
            }
            if (repeat & PADRdown) {
                func_800D11D4(2);
                step = 17;
                continue;
            }
            if (pressed & PADRright) {
                step = 42;
                continue;
            }
            func_800D0760(obj->unk10 + 7, obj->unk11 + 9 + row * 13, 1, 0);
            func_800D0760(0, 0, 0, 2);
            if (obj->unk24[obj->unk08].unk1 & FUNC_800D706C_FLAG_8) {
                D_80103338 = func_800AFFF4();
            } else {
                D_80103338 = getSpellDesc(obj->unk24[obj->unk08].unk0);
            }
            break;
        case 15:
            if (obj->unk20 > 0) {
                obj->unk20 = -obj->unk20;
            }
            if (obj->unk22 > 0) {
                obj->unk22 = -obj->unk22;
            }
            func_800CED0C(0);
            func_800D5DD8(7);
            obj->unk00 = 16;
            break;
        case 16:
            if (spad->unk21 != 0) {
                obj->unk00 = 2;
            }
            break;
        case 17:
            obj->unk0C = obj->unk24[obj->unk08].unk0;
            func_800A8D7C(obj->unk04, obj->unk0C);
            step = 18;
            continue;
        case 18:
            obj->unk09 = entry->unk54[5];
            count = func_800D7038(&obj->unk28->commandId);
            obj->unk14 = 114;
            obj->unk15 = 190 - count * 13;
            obj->unk16 = 80;
            obj->unk17 = count * 13 + 11;
            if (count & 1) {
                obj->unk17++;
                obj->unk15--;
            }
            obj->unk18.word = (obj->unk18.word & ~0xF0) | ((count & 0xF) << 4);
            func_800D0844(-1, 1);
            // fallthrough
        case 19:
            obj->unk22 = 0;
            spad->unk2B = -1;
            func_800D0760(obj->unk14 + 7, obj->unk15 + 9 + obj->unk09 * 13, 1, 0);
            func_800D0760(obj->unk10 + 7, obj->unk11 + 9 + obj->unk08 * 13, obj->unk18.byte.unk19, 2);
            func_800D5D08(2, 3);
            func_800D5DD8(2);
            obj->unk00 = 20;
            // fallthrough
        case 20:
            if (spad->unk21 != 0) {
                obj->unk00 = 21;
            }
            func_800D0760(obj->unk10 + 7, obj->unk11 + 9 + obj->unk08 * 13, obj->unk18.byte.unk19, 2);
            break;
        case 21:
            obj->unk22 += 0x2AA;
            if (obj->unk22 >= 0x1000) {
                obj->unk22 = 0x1000;
                obj->unk00 = 22;
                step = 22;
                continue;
            }
            if (pressed & PADRup) {
                func_800D11D4(3);
                step = 24;
                continue;
            }
            func_800D0760(obj->unk10 + 7, obj->unk11 + 9 + obj->unk08 * 13, obj->unk18.byte.unk19, 2);
            break;
        case 22:
            func_800D0844(-1, 1);
            func_800CED0C(1);
            func_800D5D08(4, 2);
            func_800D5D08(2, 2);
            func_800D5DD8(7);
            obj->unk00 = 23;
            // fallthrough
        case 23:
            row = obj->unk09;
            func_800D71DC(obj, 1);
            if (obj->unk1D != 0) {
                step = 24;
                continue;
            }
            if (repeat & PADLdown) {
                do {
                    row++;
                    if (row >= FUNC_800D72C8_COMMAND_COUNT) {
                        row = 0;
                    }
                } while (obj->unk28[row].commandId == 0);
                obj->unk09 = row;
                entry->unk54[5] = row;
                func_800D11D4(1);
            }
            if (repeat & PADLup) {
                do {
                    row--;
                    if (row < 0) {
                        row = FUNC_800D72C8_COMMAND_COUNT - 1;
                    }
                } while (obj->unk28[row].commandId == 0);
                obj->unk09 = row;
                entry->unk54[5] = row;
                func_800D11D4(1);
            }
            if (pressed & PADRup) {
                func_800D11D4(3);
                step = 24;
                continue;
            }
            if (repeat & PADRdown) {
                if (obj->unk28[obj->unk09].flags & BTL_CMD_UNAVAILABLE) {
                    func_800D11D4(5);
                    step = obj->unk09 != 0 ? 35 : 36;
                    continue;
                }
                func_800D11D4(2);
                step = 26;
                continue;
            }
            if (pressed & PADRright) {
                step = 42;
                continue;
            }
            func_800D0760(obj->unk14 + 7, obj->unk15 + 9 + row * 13, 1, 0);
            func_800D0760(obj->unk10 + 7, obj->unk11 + 9 + obj->unk08 * 13, obj->unk18.byte.unk19, 2);
            D_80103338 = getBattleCommandDesc(obj->unk28[obj->unk09].commandId);
            break;
        case 24:
            row = obj->unk09;
            obj->unk22 = -obj->unk22;
            func_800D5DD8(7);
            func_800D0760(obj->unk14 + 7, obj->unk15 + 9 + row * 13, 1, 0);
            func_800D0760(obj->unk10 + 7, obj->unk11 + 9 + obj->unk08 * 13, obj->unk18.byte.unk19, 2);
            obj->unk00 = 25;
            break;
        case 25:
            step = 13;
            continue;
        case 26:
            obj->unk0D = obj->unk28[obj->unk09].commandId;
            if (obj->unk0D == 10) {
                obj->unk0E = 1 << obj->unk0B;
                step = 32;
                continue;
            }
            // fallthrough
        case 27:
            repeat = 0;
            pressed = 0;
            command = &obj->unk28[obj->unk09];
            func_800DC75C(spad->unk20 & 0xF, command->targetInfo, command->subMenuFlags, command->flags,
                obj->unk14 + 7, obj->unk15 + 9 + obj->unk09 * 13);
            func_800D5D08(4, 3);
            func_800D5D08(2, 3);
            func_800D5DD8(2);
            func_800CED0C(0);
            obj->unk00 = 28;
            step = 28;
            continue;
        case 28:
            result = func_800DB280();
            func_800D71DC(obj, 1);
            if (obj->unk1D != 0) {
                func_800D5DD8(7);
                step = 9;
                continue;
            }
            if ((result & 0x7F) == 0) {
                func_800D11D4(5);
                step = 4;
                continue;
            }
            if (repeat & PADRdown) {
                obj->unk0E = result;
                func_800D11D4(2);
                step = 31;
                continue;
            }
            if (result & FUNC_800D72C8_RESULT_FLAG_80) {
                obj->unk0E = result & ~FUNC_800D72C8_RESULT_FLAG_80;
                step = 31;
                continue;
            }
            if (pressed & PADRup) {
                func_800D11D4(3);
                step = 29;
                continue;
            }
            if (pressed & PADRright) {
                step = 42;
                continue;
            }
            if (func_800DA574() == 0) {
                if (obj->unk18.byte.unk19 != 0) {
                    x = obj->unk10 + 7;
                    y = obj->unk11 + 9 + obj->unk08 * 13;
                } else {
                    x = obj->unk14 + 7;
                    y = obj->unk15 + 9 + obj->unk09 * 13;
                }
                func_800D0760(x, y, 1, 0);
                func_800D0844(0, 1);
            }
            break;
        case 29:
            func_800DBC88(0);
            func_800D5DD8(7);
            obj->unk00 = 30;
            break;
        case 30:
            if (func_800DA574() == 0) {
                if (obj->unk18.byte.unk19 != 0) {
                    x = obj->unk10 + 7;
                    y = obj->unk11 + 9 + obj->unk08 * 13;
                } else {
                    x = obj->unk14 + 7;
                    y = obj->unk15 + 9 + obj->unk09 * 13;
                }
                func_800D0760(x, y, 1, 0);
                func_800D0844(0, 1);
            }
            func_800D5DD8(7);
            if (spad->unk21 != 0) {
                spad->unk2B = -1;
                obj->unk00 = 22;
            }
            break;
        case 31:
            step = 32;
            continue;
        case 32:
            obj->unk1E = 1;
            func_800A61CC(obj->unk04, obj->unk0A, obj->unk0C, obj->unk0B, obj->unk0D, obj->unk0E);
            func_800D5D08(2, 3);
            func_800D5D08(4, 3);
            func_800D5D84(4);
            func_800D5D84(2);
            func_800D5DD8(7);
            func_800DBC88(0);
            func_800D32E8(0, 0);
            func_800D0760(0, 0, 0, -1);
            obj->unk00 = 33;
            break;
        case 33:
            func_800D0760(0, 0, 0, -1);
            func_800D15B4(obj->unk04, 0x12, 0x80, 0);
            func_800D5DD8(7);
            obj->unk00 = 34;
            break;
        case 34:
            if (spad->unk21 != 0) {
                spad->unk2B = -1;
            }
            func_800D0760(0, 0, 0, -1);
            func_800D5DD8(7);
            break;
        case 35:
            obj->unk18.byte.unk1B = 0;
            obj->unk18.byte.unk1A = 3;
            func_800D0760(0, 0, 0, -1);
            obj->unk00 = 37;
            break;
        case 36:
            obj->unk18.byte.unk1B = 0;
            obj->unk18.byte.unk1A = 1;
            func_800D0760(0, 0, 0, -1);
            obj->unk00 = 37;
            break;
        case 37:
            if (pressed & (PADLup | PADLright | PADLdown | PADLleft | PADRup | PADRdown)) {
                step = 38;
                continue;
            }
            obj->unk18.byte.unk1B++;
            if (obj->unk18.byte.unk1B > 180) {
                step = 38;
                continue;
            }
            break;
        case 38:
            obj->unk18.byte.unk1B = 0;
            func_800D5DD8(7);
            obj->unk00 = 20;
            break;
        case 39:
            obj->unk18.byte.unk1B = 0;
            obj->unk18.byte.unk1A = 2;
            func_800D0760(0, 0, 0, -1);
            obj->unk00 = 40;
            break;
        case 40:
            if (pressed & (PADLup | PADLright | PADLdown | PADLleft | PADRup | PADRdown)) {
                step = 41;
                continue;
            }
            obj->unk18.byte.unk1B++;
            if (obj->unk18.byte.unk1B > 180) {
                step = 41;
                continue;
            }
            break;
        case 41:
            obj->unk18.byte.unk1B = 0;
            func_800D5DD8(7);
            obj->unk00 = 3;
            break;
        case 42:
            obj->unk00 = 42;
            if (func_800D1344() != 0) {
                func_800D11D4(7);
                func_800DBC88(0);
                func_800D5D84(2);
                func_800D5DD8(7);
                func_800D3EE8();
            }
            break;
        case 43:
            func_800D5DD8(7);
            break;
        }
        break;
    }
    obj->unk1D = 0;
    obj->unk18.byte.unk19 = obj->unk18.byte.unk19 == 0;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object19", func_800D72C8);
#endif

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
        arg1 = drawNumberMenuTintDefault(arg0, arg1, (y << 16) | ((spadX + 0x70) & 0xFFFF), entry->count);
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

