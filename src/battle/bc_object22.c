#include "common.h"
#include "battle/bc_object16.h"
#include "battle/bc_object17.h"
#include "battle/bc_object18.h"
#include "battle/bc_object22.h"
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

static TSPRT *func_800E07F8(u32 *arg0, TSPRT *arg1, func_800E07F8_arg2 *arg2);
static TSPRT *func_800E0A5C(u32 *arg0, TSPRT *arg1, func_800E07F8_arg2 *arg2);

/**
 * @brief Call func_800E0478 with mode 0 and forwarded args.
 */
void func_800E060C(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    func_800E0478(0, a0, a1, a2, a3, a4);
}

/**
 * @brief Call func_800E0478 with mode 1 and forwarded args.
 */
void func_800E0650(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    func_800E0478(1, a0, a1, a2, a3, a4);
}

/**
 * @brief Call func_800E0478 with mode 2 and forwarded args.
 */
void func_800E0694(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    func_800E0478(2, a0, a1, a2, a3, a4);
}

/**
 * @brief Call func_800E0478 with mode 3 and forwarded args.
 */
void func_800E06D8(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4) {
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
TSPRT *func_800E075C(u32 *arg0, TSPRT *arg1, func_800E07F8_arg2 *arg2, s32 arg3) {
    func_800E075C_scratch *spad;
    s32 x;
    s32 y;

    spad = (func_800E075C_scratch *)getScratchAddr(0xE4);
    x = spad->unk34 + 0x17;
    y = spad->unk36 + 0x21 + arg3 * 13;
    return func_800CEE34(arg0, arg1, x, y, func_800E073C(arg2->unk00[arg3 * 5 + 5]), 7);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object22", func_800E075C);
#endif


INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object22", func_800E07F8);

#ifdef NON_MATCHING
static TSPRT *func_800E0A5C(u32 *arg0, TSPRT *arg1, func_800E07F8_arg2 *arg2) {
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

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object22", func_800E0AD8);

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object22", func_800E0BB0);

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object22", func_800E116C);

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
    func_800CF4F4(arg1, prim, 0x26, 0x3A);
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
void func_800E17F4(s32 a0, s32 a1) {
    s32 val1 = func_800DBCBC(a0, a1);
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
