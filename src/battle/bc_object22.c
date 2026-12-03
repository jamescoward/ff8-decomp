#include "common.h"
#include "battle/bc_object16.h"
#include "battle/bc_object18.h"
#include "battle/bc_object22.h"
#include "psxsdk/libapi.h"
#include "psxsdk/libetc.h"

extern u8 D_8010334C[];
extern u8 D_80103340[];

typedef struct {
    /** 0x00 */ u8 pad0[0x2D];
    /** 0x2D */ u8 unk2D;
} func_800E1218_scratch;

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
void func_800E071C(s32 a0) {
    getMenuString(a0 + 2);
}

/**
 * @brief Wrapper for getMenuString.
 */
void func_800E073C(void) {
    getMenuString();
}

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object22", func_800E075C);


INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object22", func_800E07F8);

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object22", func_800E0A5C);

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

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object22", func_800E1640);

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object22", func_800E173C);

/**
 * @brief Process entity through display pipeline.
 *
 * Calls func_800DBCBC for preprocessing, then func_800E173C with
 * display table parameters from D_80103340, then func_800E1640
 * with the accumulated results and D_800EEBD0 config byte.
 *
 * @param a0 Entity parameter.
 */
void func_800E17F4(s32 a0) {
    s32 val1 = func_800DBCBC(a0);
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
