#include "common.h"
#include "battle/bc_object16.h"
#include "battle/bc_object17.h"
#include "battle/bc_object18.h"
#include "battle/bc_object20.h"
#include "battle/bc_object21.h"
#include "battle/bc_object22.h"
#include "battle_results/number.h"
#include "ui/display.h"
#include "game.h"
#include "numstr.h"
#include "psxsdk/libapi.h"
#include "psxsdk/libetc.h"

extern u8 D_8010334C[];
extern u8 D_80103340[];

#define FUNC_800E0A5C_UNK_44 0x4E

typedef struct {
    /** 0x00 */ u8 pad0[0x2D];
    /** 0x2D */ u8 unk2D;
} func_800E1218_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x34];
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
    /** 0x38 */ u8 pad38[0xC];
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
} func_800E0A5C_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x34];
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
} func_800E075C_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x21];
    /** 0x21 */ u8 unk21;
    /** 0x22 */ u8 pad22[6];
    /** 0x28 */ u8 unk28;
    /** 0x29 */ u8 unk29;
    /** 0x2A */ u8 unk2A;
    /** 0x2B */ u8 pad2B[4];
    /** 0x2F */ u8 unk2F;
    /** 0x30 */ s16 unk30;
    /** 0x32 */ s16 unk32;
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ s16 unk3A;
} func_800E0AD8_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x44];
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
} func_800E1640_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x34];
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ s16 unk3A;
    /** 0x3C */ u8 pad3C[8];
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
} func_800E173C_scratch;

typedef struct {
    /** 0x00 */ u8 *unk00;
    /** 0x04 */ u8 pad04[2];
    /** 0x06 */ s16 unk06;
    /** 0x08 */ u8 pad08[4];
    /** 0x0C */ u8 unk0C;
    /** 0x0D */ u8 unk0D;
    /** 0x0E */ u8 unk0E;
    /** 0x0F */ u8 unk0F;
} func_800E07F8_arg2;

typedef struct {
    /** 0x00 */ u8 pad00[0x34];
    /** 0x34 */ RECT unk34;
} func_800E07F8_scratch;

static TSPRT *func_800E07F8(u32 *arg0, TSPRT *arg1, func_800E07F8_arg2 *arg2);
static TSPRT *func_800E0A5C(u32 *arg0, TSPRT *arg1, void *arg2);
TSPRT *func_800E0AD8(u32 *arg0, TSPRT *arg1);
void func_800E0BB0(void);

/**
 * @brief Call func_800E0478 with mode 0 and forwarded args.
 */
void func_800E060C(s32 a0, s32 a1, s32 a2, s32 a3, BattleCommandArgument *(*a4)(s32)) {
    func_800E0478(0, a0, a1, a2, a3, a4);
}

/**
 * @brief Call func_800E0478 with mode 1 and forwarded args.
 */
void func_800E0650(s32 a0, s32 a1, s32 a2, s32 a3, BattleCommandArgument *(*a4)(s32)) {
    func_800E0478(1, a0, a1, a2, a3, a4);
}

/**
 * @brief Call func_800E0478 with mode 2 and forwarded args.
 */
void func_800E0694(s32 a0, s32 a1, s32 a2, s32 a3, BattleCommandArgument *(*a4)(s32)) {
    func_800E0478(2, a0, a1, a2, a3, a4);
}

/**
 * @brief Call func_800E0478 with mode 3 and forwarded args.
 */
void func_800E06D8(s32 a0, s32 a1, s32 a2, s32 a3, BattleCommandArgument *(*a4)(s32)) {
    func_800E0478(3, a0, a1, a2, a3, a4);
}

/**
 * @brief Call getMenuString with a0 + 2.
 *
 * @param a0 Base value; 2 is added before passing.
 */
u8 * func_800E071C(s32 a0) {
    return getMenuString(a0 + 2);
}

/**
 * @brief Wrapper for getMenuString.
 */
u8 *func_800E073C(s32 arg0) {
    return getMenuString(arg0);
}

#ifdef NON_MATCHING
TSPRT *func_800E075C(u32 *arg0, TSPRT *arg1, void *arg2, s32 arg3) {
    func_800E075C_scratch *spad;
    func_800E07F8_arg2 *obj;
    s32 x;
    s32 y;

    spad = (func_800E075C_scratch *)getScratchAddr(0xE4);
    obj = arg2;
    x = spad->unk34 + 0x17;
    y = spad->unk36 + 0x21 + arg3 * 13;
    return func_800CEE34(arg0, arg1, x, y, func_800E073C(obj->unk00[arg3 * 5 + 5]), 7);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object22", func_800E075C);
#endif

#ifdef NON_MATCHING
static TSPRT *func_800E07F8(u32 *arg0, TSPRT *arg1, func_800E07F8_arg2 *arg2) {
    func_800E07F8_scratch *spad;
    RECT rect;
    s32 x;
    s32 y;
    s32 offset;
    s32 left;

    spad = (func_800E07F8_scratch *)getScratchAddr(0xE4);
    y = spad->unk34.y + 7;
    x = spad->unk34.x + 10;
    offset = spad->unk34.w * g_animCurveFadeOut[arg2->unk06 / 64] / 64;
    if (arg2->unk06 != 0) {
        arg1 = func_800CF2D0(arg0, arg1);
        left = x + offset - spad->unk34.w;
        arg1 = func_800CEE34(arg0, arg1, left, y, getMagicNamePtr(arg2->unk0E), 7);
        left = x + offset - (spad->unk34.w - 0x4E);
        arg1 = (TSPRT *)drawNumber((P_TAG *)arg0, (SPRT *)arg1, (y << 16) | (left & 0xFFFF), arg2->unk0F, 0x64808080, 7);
        arg1 = func_800CEE34(arg0, arg1, left + 1, y, func_800E073C(arg2->unk00[0]), 7);
    }
    left = x + offset;
    arg1 = func_800CEE34(arg0, arg1, left, y, getMagicNamePtr(arg2->unk0C), 7);
    left += 0x4E;
    arg1 = (TSPRT *)drawNumber((P_TAG *)arg0, (SPRT *)arg1, (y << 16) | (left & 0xFFFF), arg2->unk0D, 0x64808080, 7);
    arg1 = func_800CEE34(arg0, arg1, left + 1, y, func_800E073C(arg2->unk00[0]), 7);
    if (arg2->unk06 != 0) {
        rect.x = spad->unk34.x + 8;
        rect.y = spad->unk34.y;
        rect.w = spad->unk34.w - 0x10;
        rect.h = spad->unk34.h;
        arg1 = (TSPRT *)func_800CEFA0(arg0, (DR_AREA *)arg1, &rect);
    }
    return arg1;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object22", func_800E07F8);
#endif

#ifdef NON_MATCHING
static TSPRT *func_800E0A5C(u32 *arg0, TSPRT *arg1, void *arg2) {
    func_800E0A5C_scratch *spad;
    TSPRT *prim;
    s32 unk34;
    s32 unk36;

    spad = (func_800E0A5C_scratch *)getScratchAddr(0xE4);
    unk34 = spad->unk34;
    unk36 = spad->unk36;
    prim = func_800CF2D0(arg0, arg1);
    prim = func_800E07F8(arg0, prim, arg2);
    spad->unk46 = 0;
    spad->unk44 = FUNC_800E0A5C_UNK_44;
    return func_800CEDF8(arg0, prim, unk34, unk36);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object22", func_800E0A5C);
#endif

#ifdef NON_MATCHING
TSPRT *func_800E0AD8(u32 *arg0, TSPRT *arg1) {
    func_800E0AD8_scratch *spad;
    TSPRT *prim;
    s32 count;

    spad = (func_800E0AD8_scratch *)getScratchAddr(0xE4);
    prim = func_800CF2D0(arg0, arg1);
    if (spad->unk21 != 0 && D_801032A0.unk04.half < 0) {
        D_801032A0.unk04.half = 0;
    }
    if (D_801032A0.unk04.half != 0) {
        spad->unk34 = 32;
        spad->unk36 = 152;
        spad->unk38 = 134;
        spad->unk3A = 64;
        count = D_801032A0.unk04.half;
        spad->unk2A = 1;
        spad->unk2F = 2;
        spad->unk32 = 0;
        spad->unk28 = 0;
        spad->unk29 = 0;
        if (count < 0) {
            count = -count;
        }
        spad->unk30 = count;
        return func_800DED4C(arg0, prim, &D_801032A0, func_800E075C, func_800E0A5C);
    }
    return prim;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object22", func_800E0AD8);
#endif

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object22", func_800E0BB0);

void func_800E116C(s32 arg0, s32 arg1) {
    D_80103420_Struct *entry;

    // Indexing D_80103420[arg0] directly orders the address computation differently from the original.
    entry = D_80103420;
    entry += arg0;
    D_801032A0.unk0C.unk4 = arg1;
    D_801032A0.unk00.ptr = g_battleChars.chars[arg0].limitBreakArgs;
    D_801032A0.unk08.bytes.unk09 = arg0;
    D_801032A0.unk08.bytes.unk0B = 0;
    D_801032A0.unk04.sv.unk06 = 0;
    D_801032A0.unk08.bytes.unk08 = entry->unk54[4];
    func_800D0760(0, 0, 0, -1);
    func_800D5C28(2, func_800E0BB0, func_800E0AD8, NULL);
    func_800E0BB0();
}

void func_800E1218(s32 arg0, s32 arg1) {
    func_800E1218_scratch *spad;

    D_80103338 = NULL;
    func_800CED0C(0);
    spad = (func_800E1218_scratch *)getScratchAddr(0xE4);
    spad->unk2D = 2;
    func_800E116C(arg0, arg1);
}

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object22", func_800E1270);

#ifdef NON_MATCHING
void func_800E1640(u32 *arg0, u32 *arg1, TSPRT *arg2, s32 arg3) {
    func_800E1640_scratch *spad;
    TSPRT *prim;
    u8 buf[8];

    spad = (func_800E1640_scratch *)getScratchAddr(0xE4);
    spad->unk46 = 0;
    spad->unk44 = 0x14;
    prim = func_800CEDF8(arg0, arg2, 0xFC, 0xB0);
    intToDecStringShort(arg3, buf, 0x38);
    replaceLeadingZeros(&buf[2], 2, 0x38, 7);
    spad->unk46 = 0;
    spad->unk44 = buf[2];
    prim = func_800CEDF8(arg0, prim, 0x11A, 0xB7);
    spad->unk44 = buf[3];
    prim = func_800CEDF8(arg0, prim, 0x122, 0xB7);
    spad->unk44 = buf[4];
    prim = func_800CEDF8(arg0, prim, 0x12A, 0xB7);
    spad->unk46 = 0;
    func_800CF4F4(arg1, (DR_MOVE *)prim, 0x26, 0x3A);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object22", func_800E1640);
#endif

#ifdef NON_MATCHING
static TSPRT *func_800E173C(u32 *arg0, TSPRT *arg1, s32 arg2, s32 arg3) {
    func_800E173C_scratch *spad;
    TSPRT *prim;
    s32 x;
    s32 y;
    s32 width;

    spad = (func_800E173C_scratch *)getScratchAddr(0xE4);
    if (arg2 < 0) {
        arg2 = 0;
    }
    width = arg2 * 48 / arg3;
    x = 257;
    y = 207;
    spad->unk34 = x;
    spad->unk36 = y;
    spad->unk38 = x + width;
    spad->unk3A = y + 3;
    prim = func_800D2464(arg0, arg1, 0x38FF0000, 0x38FFF2F1);
    spad->unk46 = 0;
    spad->unk44 = 90;
    prim = func_800CEDF8(arg0, prim, x, y - 1);
    spad->unk46 = 0;
    spad->unk44 = 111;
    return func_800CEDF8(arg0, prim, x - 5, y - 7);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object22", func_800E173C);
#endif

/**
 * @brief Process entity through display pipeline.
 *
 * Calls func_800DBCBC for preprocessing, then func_800E173C with
 * display table parameters from D_80103340, then func_800E1640
 * with the accumulated results and D_800EEBD0 config byte.
 *
 * @param a0 Entity parameter.
 */
void func_800E17F4(u32 *a0, TSPRT *a1) {
    TSPRT *val1 = func_800DBCBC(a0, a1);
    s16 *tbl = (s16 *)D_80103340;
    s32 val2 = func_800E173C(a0, val1, tbl[1], tbl[0]);
    func_800E1640(a0, a0, val2, D_800EEBD0);
}

/** @brief Set the D_8010334C flag to 1 inside a critical section. */
void func_800E1850(void) {
    EnterCriticalSection();
    *(u8 *)D_8010334C = 1;
    ExitCriticalSection();
}

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object22", func_800E1880);
