#include "common.h"
#include "ui/icon.h"
#include "ui/text.h"
#include "ui/window.h"
#include "ui/dialog.h"
#include "peripherals/gamepad.h"
#include "peripherals/button_remap.h"
#include "peripherals/vibration.h"
#include "psxsdk/libapi.h"
#include "psxsdk/libetc.h"
#include "psxsdk/libgte.h"
#include "battle.h"
#include "battle/bc_object1.h"
#include "battle/bc_object6.h"
#include "battle/bc_object10.h"
#include "battle/bc_object17.h"
#include "battle/bc_object16.h"
#include "battle/bc_object18.h"
#include "battle/bc_object20.h"
#include "ui/countdown.h"
#include "battle/bc_object9.h"
#include "thread.h"
#include "battle_results/display.h"
#include "battle/bc_object21.h"
#include "ui/display.h"
#include "character.h"
#include "game.h"
#include "gamestate.h"
#include "snd_sfx.h"

#define FUNC_800D261C_UNK_38 (0x38 << 24)
#define FUNC_800D261C_UNK_80 0x80

extern func_800B8798_arg0 D_80102C60;
extern func_800B88A0_arg0 D_80102C70;
extern func_800B8754_entry D_80102D20[];
extern s32 D_80102E10;
extern u8 D_80102E14;
typedef struct D_80102E20_Struct {
    /** 0x0 */ struct D_80102E20_Struct *unk0;
    /** 0x4 */ s16 unk4;
    /** 0x6 */ s16 unk6;
} D_80102E20_Struct;

extern D_80102E20_Struct *D_80102E18;
typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ s16 unk4;
    /** 0x6 */ s16 unk6;
    /** 0x8 */ s16 unk8;
    /** 0xA */ u8 unkA;
} D_801032F8_Struct;

extern D_801032F8_Struct D_801032F8;

#define FUNC_800D2DD4_MAX_X 313
#define FUNC_800D2DD4_ENTRY_SPAN 14
#define FUNC_800D2DD4_ROW_Y 165
#define FUNC_800D2DD4_ROW_SPAN 5

extern u32 D_800EC9BC[4];
extern u32 D_800EC9CC[4];
extern u32 D_800EC9DC[4];
extern u32 D_800EC9EC[4];
extern s32 D_800FB418;
extern s32 D_800FB41C;
extern u8 D_800FB42D;
extern u16 D_800FB42E;
extern s32 D_800FB430;
extern s32 D_800FB440;
extern s32 D_800FB44C;
extern u8 D_80082FB0;
extern u8 D_80082FB1;
s32 func_800D134C(void);
void intToDecStringShort(s32, u8 *, s32);
void replaceLeadingZeros(u8 *, s32, s32, s32);
static void func_800D1388(void);
static TSPRT *func_800D1DAC(u32 *arg0, TSPRT *arg1, D_80103420_Struct *arg2, s32 arg3, s32 arg4);
static TSPRT *func_800D2A48(D_80103420_Struct *arg0, u32 *arg1, TSPRT *arg2, s32 arg3);
static s32 func_800D17D8(void);
static void func_800D05D0(void);
void func_800CFFC4(void);
void func_800D1654(void);
void func_800D29E8(void);
static void func_800D16DC(void);
static void func_800D2DD4(RECT *arg0, s32 arg1);

typedef struct {
    /** 0x00 */ u8 pad0[0x1E];
    /** 0x1E */ u16 unk1E;
} func_800D13CC_scratch;

typedef struct {
    /** 0x00 */ u8 pad0[0x1E];
    /** 0x1E */ u16 unk1E;
    /** 0x20 */ u8 pad20[0xE];
    /** 0x2E */ u8 unk2E;
} func_800D09F0_scratch;

typedef struct {
    /** 0x00 */ u8 pad0[0x22];
    /** 0x22 */ u8 unk22;
    /** 0x23 */ u8 pad23[0xA];
    /** 0x2D */ s8 unk2D;
} func_800D0B0C_scratch;

typedef struct {
    /** 0x00 */ u8 pad0[4];
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ u8 pad8[0x16];
    /** 0x1E */ u16 unk1E;
    /** 0x20 */ u8 pad20;
    /** 0x21 */ u8 unk21;
    /** 0x22 */ u8 unk22;
    /** 0x23 */ u8 pad23[9];
    /** 0x2C */ u8 unk2C;
} func_800D0608_scratch;

#define FUNC_800D0EF8_FLAG_1E_10 0x10


#define FUNC_800D13CC_UNK2_11 0x11

#define FUNC_800D13CC_UNK2_12 0x12

#define FUNC_800D13CC_UNK2_40 0x40

#define FUNC_800D13CC_UNK2_41 0x41

#define FUNC_800D13CC_UNK2_50 0x50

#define FUNC_800D1940_UNK_60 0x60

#define FUNC_800D1A20_FLAG_1 0x1

#define FUNC_800D22C8_FLAG_C_1 0x1

#define FUNC_800D26C4_FLAG_3E_1 0x1
#define FUNC_800D26C4_UNK_30 48

#define FUNC_800D1E74_FLAG_3E_1 0x1
#define FUNC_800D1E74_FLAG_C_1 0x1
#define FUNC_800D1E74_UNK_40 0x40

#define FUNC_800D1F70_FLAG_C_1 0x1

#define FUNC_800D2044_FLAG_C_1 0x1


typedef struct {
    /** 0x00 */ u8 pad0[0x1E];
    /** 0x1E */ u16 unk1E;
} func_800D1654_scratch;

typedef struct {
    /** 0x00 */ u8 pad0[0x1E];
    /** 0x1E */ u16 unk1E;
    /** 0x20 */ u8 pad20[0xD];
    /** 0x2D */ s8 unk2D;
} func_800D0EF8_scratch;

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s32 unk4;
    /** 0x8 */ u8 unk8;
} func_800D15B4_view;

typedef struct {
    /** 0x00 */ u8 pad0[0x34];
    /** 0x34 */ RECT unk34;
} func_800D1700_scratch;

typedef struct {
    /** 0x00 */ u8 pad0[0x34];
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ s16 unk3A;
    /** 0x3C */ s16 unk3C;
    /** 0x3E */ s16 unk3E;
    /** 0x40 */ s16 unk40;
    /** 0x42 */ s16 unk42;
} func_800D17D8_scratch;

typedef struct {
    /** 0x00 */ u8 pad0[0x44];
    /** 0x44 */ u16 unk44;
    /** 0x46 */ u16 unk46;
} func_800D1DAC_scratch;

typedef struct {
    /** 0x00 */ u8 pad0[0x44];
    /** 0x44 */ u16 unk44;
    /** 0x46 */ u16 unk46;
} func_800D1E74_scratch;

typedef struct {
    /** 0x00 */ u8 pad0[0x44];
    /** 0x44 */ u16 unk44;
    /** 0x46 */ u16 unk46;
} func_800D1F70_scratch;

typedef struct {
    /** 0x00 */ u8 pad0[0x44];
    /** 0x44 */ u16 unk44;
    /** 0x46 */ u16 unk46;
} func_800D2044_scratch;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u8 pad4[0x30];
    /** 0x34 */ RECT unk34;
    /** 0x3C */ RECT unk3C;
} func_800D2134_scratch;

typedef struct {
    /** 0x00 */ u8 pad0[0x21];
    /** 0x21 */ u8 unk21;
    /** 0x22 */ u8 pad22[0x1A];
    /** 0x3C */ s16 unk3C;
    /** 0x3E */ s16 unk3E;
    /** 0x40 */ s16 unk40;
    /** 0x42 */ s16 unk42;
} func_800D2F14_scratch;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u8 pad4[0x28];
    /** 0x2C */ u8 unk2C;
    /** 0x2D */ u8 pad2D[0x17];
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
} func_800D22C8_scratch;

typedef struct func_800D22C8_arg0 {
    /** 0x00 */ u8 pad0[8];
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u8 pad10[4];
    /** 0x14 */ func_800D1940_view unk14[2];
    /** 0x3C */ u8 unk3C;
    /** 0x3D */ u8 pad3D[0xB];
    /** 0x48 */ s8 unk48;
} func_800D22C8_arg0;

typedef struct func_800D1E74_arg2 {
    /** 0x00 */ u8 pad0[8];
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u8 pad10[4];
    /** 0x14 */ func_800D1940_view unk14[2];
    /** 0x3C */ u8 unk3C;
    /** 0x3D */ u8 pad3D;
    /** 0x3E */ u8 unk3E;
    /** 0x3F */ u8 pad3F;
} func_800D1E74_arg2;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ union {
        /** 0x0 */ u32 word;
        struct {
            /** 0x0 */ u8 pad0;
            /** 0x1 */ u8 unk11;
            /** 0x2 */ u8 unk12;
            /** 0x3 */ u8 unk13;
        } bytes;
        struct {
            /** 0x0 */ u32 unk0_0 : 4;
            /** 0x0 */ u32 unk0_4 : 28;
        } bits;
    } unk10;
} func_800D0C3C_block;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u8 pad08[8];
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u32 unk18;
    /** 0x1C */ u16 unk1C;
    /** 0x1E */ u16 unk1E;
    /** 0x20 */ u32 unk20;
    /** 0x24 */ u8 pad24[0x09];
    /** 0x2D */ u8 unk2D;
    /** 0x2E */ u8 unk2E;
    /** 0x2F */ u8 pad2F[0x19];
    /** 0x48 */ func_800D0C3C_block unk48[2];
} func_800D0C3C_scratch;

typedef struct func_800D26C4_arg0 {
    /** 0x00 */ u8 pad0[8];
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u8 padC[4];
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u8 pad14[0x2A];
    /** 0x3E */ u8 unk3E;
    /** 0x3F */ u8 pad3F;
    /** 0x40 */ s16 unk40;
    /** 0x42 */ s16 unk42;
    /** 0x44 */ u8 pad44[4];
    /** 0x48 */ s8 unk48;
} func_800D26C4_arg0;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 pad1[0x2B];
    /** 0x2C */ u8 unk2C;
    /** 0x2D */ u8 pad2D[7];
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ s16 unk3A;
    /** 0x3C */ u8 pad3C[8];
    /** 0x44 */ u16 unk44;
    /** 0x46 */ u16 unk46;
} func_800D26C4_scratch;

/** The colour bits of func_800D2464's arg2 that pick how the bar is drawn. */
#define FUNC_800D2464_ARG2_FLAG_1000000 0x1000000
#define FUNC_800D2464_ARG2_FLAG_2000000 0x2000000

#define FUNC_800D2464_PRIM_LEN 9

typedef struct func_800D2464_prim {
    /** 0x00 */ u32 tag;
    /** 0x04 */ POLY_G4 unk4; // its tag word holds the draw mode
} func_800D2464_prim;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u8 pad8[0x19];
    /** 0x21 */ u8 unk21;
    /** 0x22 */ u8 pad22[0xA];
    /** 0x2C */ u8 unk2C;
    /** 0x2D */ u8 pad2D[7];
    /** 0x34 */ RECT unk34;
} func_800D2A48_scratch;

typedef struct {
    /** 0x00 */ u8 pad0[0x10];
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ u8 pad1C[2];
    /** 0x1E */ u16 unk1E;
    /** 0x20 */ u8 pad20;
    /** 0x21 */ u8 unk21;
    /** 0x22 */ u8 pad22[2];
    /** 0x24 */ u16 unk24;
    /** 0x26 */ u8 unk26;
    /** 0x27 */ s8 unk27;
} func_800CFFC4_scratch;

static void func_800D30B8(D_80103420_Struct *arg0, s32 arg1);

extern D_80102E20_Struct D_80102E20[];

/**
 * @brief Call GetPressedButtons with a1=0, pass result to applyButtonRemapTranslation.
 *
 * @param a0 First argument passed through to GetPressedButtons.
 */
s32 func_800CFF2C(s32 a0) {
    return applyButtonRemapTranslation(GetPressedButtons(a0, 0));
}

/**
 * @brief Call GetAutoRepeatedButtons with a1=0, pass result to applyButtonRemapTranslation.
 *
 * @param a0 First argument passed through to GetAutoRepeatedButtons.
 */
s32 func_800CFF54(s32 a0) {
    return applyButtonRemapTranslation(GetAutoRepeatedButtons(a0, 0));
}

/**
 * @brief Call GetNewlyPressedButtons with a1=0, pass result to applyButtonRemapTranslation.
 *
 * @param a0 First argument passed through to GetNewlyPressedButtons.
 */
s32 func_800CFF7C(s32 a0) {
    return applyButtonRemapTranslation(GetNewlyPressedButtons(a0, 0));
}

/**
 * @brief Call GetAnalogStickAxis with a2 = 0.
 *
 * @param a0 First argument passed through.
 * @param a1 Second argument passed through.
 */
int func_800CFFA4(s32 a0, s32 a1) {
    return GetAnalogStickAxis(a0, a1, 0);
}

#ifdef NON_MATCHING
void func_800CFFC4(void) {
    func_800CFFC4_scratch *spad;
    u16 newPressed;
    s32 x;
    s32 y;
    s32 angle;
    s32 oldSector;
    s32 newSector;
    u16 dirBit;
    u8 state;

    spad = (func_800CFFC4_scratch *)getScratchAddr(0xE4);
    newPressed = spad->unk14;
    if (D_800FB42D < 2) {
        D_800FB418 = 0;
        if (spad->unk10 & PADselect) {
            if (spad->unk21 != 0) {
                func_800D60A0(1);
            }
        } else if (func_800D6090() != 0 && spad->unk21 != 0) {
            func_800D60A0(0);
        }
        if (func_8009A2F4() == 0) {
            D_800FB41C = 0;
        } else {
            D_800FB41C++;
            if (D_800FB41C >= 18) {
                D_800FB41C = 17;
            }
        }
        if (newPressed & PADstart) {
            if (spad->unk1E & BATTLE_SCRATCH_UNK1E_FLAG_UNK2) {
                if (func_8009A2E0() != 0 && D_800FB41C >= 17) {
                    // The original passes 7 here, which func_800CEC94 ignores.
                    func_800CEC94();
                    if (D_800FB42C == 0) {
                        spad->unk1E |= BATTLE_SCRATCH_UNK1E_FLAG_UNK80;
                    }
                    func_800CEDD4();
                    SetPlayTimePaused(0);
                    D_800FB41C = 0;
                }
            } else if (func_8009A2F4() != 0 && D_800FB41C >= 17) {
                func_800CEDD4();
                SetPlayTimePaused(1);
                D_800FB41C = 0;
            }
        }
    }
    if (D_800FB43C != NULL) {
        func_800CF630();
    }
    RecordGamePadInput();
    spad->unk10 = func_800CFF2C(0);
    spad->unk12 = func_800CFF54(0);
    spad->unk14 = func_800CFF7C(0);
    spad->unk18 = spad->unk10;
    spad->unk16 = spad->unk12;
    spad->unk1A = spad->unk14;
    if (GetPressedButtons(0, 0) == (PADselect | PADstart | PADL1 | PADL2 | PADR1 | PADR2)) {
        D_800FB42D++;
        if (D_800FB42D >= 2) {
            spad->unk1E &= ~(BATTLE_SCRATCH_UNK1E_FLAG_UNK2 | BATTLE_SCRATCH_UNK1E_FLAG_UNK4);
            // The original passes 7 here, which func_800CEC94 ignores.
            func_800CEC94();
            SetPlayTimePaused(0);
            func_800AEE64();
            D_800FB42D = 2;
        }
    } else {
        D_800FB42D = 0;
    }
    if (func_8009A2E0() == 0) {
        if ((spad->unk10 & (PADL2 | PADR2)) == (PADL2 | PADR2)) {
            func_800CED5C();
        } else {
            func_800CED84();
        }
    }
    if (spad->unk10 & (PADLup | PADLright | PADLdown | PADLleft)) {
        spad->unk26 = 0;
    } else {
        x = func_800CFFA4(0, 2);
        if (x < 0) {
            spad->unk26 = 0;
            spad->unk27 = 0;
        } else {
            y = func_800CFFA4(0, 3);
            x -= 0x80;
            y -= 0x80;
            if (x * x + y * y > D_800FB42E) {
                if (x == 0) {
                    if (y > 0) {
                        angle = 0x400;
                    } else {
                        angle = 0xC00;
                    }
                } else if (y == 0) {
                    angle = (x <= 0) << 11;
                } else {
                    angle = ratan2(x, y);
                }
                angle &= 0xFFF;
                oldSector = ((spad->unk24 + 0x200) & 0xFFF) / 0x400;
                newSector = ((angle + 0x200) & 0xFFF) / 0x400;
                if (spad->unk26 == 0) {
                    spad->unk26 = BATTLE_SCRATCH_UNK26_FLAG_UNK1 | BATTLE_SCRATCH_UNK26_FLAG_UNK2 | BATTLE_SCRATCH_UNK26_FLAG_UNK4;
                    spad->unk24 = angle;
                    spad->unk27 = D_80082FB0;
                } else {
                    spad->unk27--;
                    if (spad->unk27 < 0) {
                        spad->unk26 = BATTLE_SCRATCH_UNK26_FLAG_UNK1 | BATTLE_SCRATCH_UNK26_FLAG_UNK2;
                        spad->unk27 = D_80082FB1;
                    } else {
                        spad->unk26 = BATTLE_SCRATCH_UNK26_FLAG_UNK1;
                    }
                    if ((oldSector & 1) != (newSector & 1)) {
                        spad->unk26 = BATTLE_SCRATCH_UNK26_FLAG_UNK8;
                    }
                }
            } else {
                spad->unk26 = 0;
            }
        }
    }
    state = spad->unk26;
    if (state & ~BATTLE_SCRATCH_UNK26_FLAG_UNK8) {
        dirBit = (1 << ((~(spad->unk24 + 0x600) & 0xFFF) / 0x400 + 12)) & (PADLup | PADLright | PADLdown | PADLleft);
        if (state & BATTLE_SCRATCH_UNK26_FLAG_UNK4) {
            spad->unk14 |= dirBit;
        }
        if (state & BATTLE_SCRATCH_UNK26_FLAG_UNK2) {
            spad->unk12 |= dirBit;
        }
        spad->unk10 |= dirBit;
    }
    if (spad->unk1E & BATTLE_SCRATCH_UNK1E_FLAG_UNK100) {
        func_800D5DD8(7);
        func_800D15B4(0, FUNC_800D13CC_UNK2_40, 0x80, 0);
        spad->unk1E &= ~BATTLE_SCRATCH_UNK1E_FLAG_UNK100;
    }
    if (spad->unk1E & BATTLE_SCRATCH_UNK1E_FLAG_UNK200) {
        func_800D5DD8(7);
        func_800D15B4(0, FUNC_800D13CC_UNK2_41, 0x80, 0);
        spad->unk1E &= ~BATTLE_SCRATCH_UNK1E_FLAG_UNK200;
    }
    func_800CF38C();
    if (spad->unk1E & BATTLE_SCRATCH_UNK1E_FLAG_UNK8) {
        func_800D15B4(0, FUNC_800D13CC_UNK2_50, 0x80, 0);
        spad->unk1E &= ~BATTLE_SCRATCH_UNK1E_FLAG_UNK8;
    }
    if (spad->unk1E & BATTLE_SCRATCH_UNK1E_FLAG_UNK400) {
        func_800D3164();
        func_800D5DD8(7);
        spad->unk1E &= ~BATTLE_SCRATCH_UNK1E_FLAG_UNK400;
    }
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object17", func_800CFFC4);
#endif

/**
 * @brief Set bit 10 of scratchpad control register inside a critical section.
 *
 * Sets bit 0x400 in the halfword at scratchpad address 0x1F8003AE.
 */
void func_800D0530(void) {
    s32 base;
    EnterCriticalSection();
    base = 0x1F800390;
    *(u16 *)(base + 0x1E) |= 0x400;
    ExitCriticalSection();
}

/**
 * @brief Toggle render mode bits based on parameter.
 *
 * Calls EnterCriticalSection for setup. If a0 is non-zero, sets bit 8 and
 * clears bit 9 in scratchpad halfword at 0x1F8003AE. Otherwise sets
 * bit 9 and clears bit 8. Stores the result and calls ExitCriticalSection.
 *
 * @param a0 Mode selector (0 = mode B, non-zero = mode A).
 */
void func_800D056C(s32 a0) {
    u16 val;
    s32 base;
    EnterCriticalSection();
    if (a0 != 0) {
        base = 0x1F800390;
        val = *(u16 *)(base + 0x1E);
        val |= 0x100;
        val &= 0xFDFF;
    } else {
        base = 0x1F800390;
        val = *(u16 *)(base + 0x1E);
        val |= 0x200;
        val &= 0xFEFF;
    }
    *(u16 *)(base + 0x1E) = val;
    ExitCriticalSection();
}

#ifdef NON_MATCHING
// Entry point of the thread func_800D0FB0 opens.
static void func_800D05D0(void) {
    while (1) {
        func_800CFFC4();
        switchThread(0);
    }
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object17", func_800D05D0);
#endif

#ifdef NON_MATCHING
void func_800D0608(void) {
    func_800D0608_scratch *spad;
    u32 count;

    spad = (func_800D0608_scratch *)getScratchAddr(0xE4);
    D_800FB430++;
    spad->unk21 = 0;
    if (func_800CF3FC() != NULL) {
        count = D_800FB430;
        if (count - func_800CF3E0() >= D_800FB440) {
            spad->unk22 = 0;
            if (D_800FB43C != NULL) {
                spad->unk4 = D_800FB43C->ofs[0];
                spad->unk6 = D_800FB43C->ofs[1];
            }
            D_800FB434 = count;
            PutDispEnv(func_800CF3FC());
            spad->unk21 = 1;
            spad->unk2C++;
            func_800CF3F0(NULL);
            if (D_800FB43C != NULL) {
                func_800DA5DC();
                func_800D29E8();
                func_800CF4D4((u8)D_800F05D8);
            }
        }
    }
    switchThread(D_800FB44C);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object17", func_800D0608);
#endif

/**
 * @brief Store pointer, run two init functions, then poll until complete.
 *
 * Stores a0 to D_800FB440, calls func_800CF3F0 with a1, func_800CF40C
 * with a2, then polls func_800CF3FC in a loop until it returns 0.
 */
void func_800D0714(s32 a0, DISPENV *a1, DRAWENV *a2) {
    D_800FB440 = a0;
    func_800CF3F0(a1);
    func_800CF40C(a2);
    do {
        PSX_WAIT_INTERRUPT();
    } while (func_800CF3FC() != NULL);
}

void func_800D0760(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_800D0C3C_block *block;

    block = ((func_800D0C3C_scratch *)getScratchAddr(0xE4))->unk48;
    if (arg3 < 0) {
        block[0].unk10.bytes.unk12 = 0;
        block[0].unkC = 0;
        block[0].unkE = 0;
        block[1].unk10.bytes.unk12 = 0;
        block[1].unkC = 0;
        block[1].unkE = 0;
        return;
    }
    // The else branch tests FLAG_4 again although it is always clear there, because the match needs it.
    if (arg3 & FUNC_800D0760_FLAG_4) {
        arg0 -= 8;
        arg1 -= 8;
    } else if (!(arg3 & (FUNC_800D0760_FLAG_1 | FUNC_800D0760_FLAG_4))) {
        arg0 -= 23;
    }
    if (arg3 & FUNC_800D0760_FLAG_2) {
        if (arg2 != 0) {
            block[0].unkC = arg0;
            block[0].unkE = arg1;
        } else {
            block[0].unkC = 0;
            block[0].unkE = 0;
        }
        block[0].unk10.bytes.unk12 = arg2;
        block[0].unk10.bytes.unk11 = arg3 & (FUNC_800D0760_FLAG_1 | FUNC_800D0760_FLAG_4);
    } else {
        if (arg2 != 0) {
            block[1].unkC = arg0;
            block[1].unkE = arg1;
        } else {
            block[1].unkC = 0;
            block[1].unkE = 0;
        }
        block[1].unk10.bytes.unk12 = arg2;
        block[1].unk10.bytes.unk11 = arg3 & (FUNC_800D0760_FLAG_1 | FUNC_800D0760_FLAG_4);
    }
}

void func_800D0814(s32 arg0, s32 arg1) {
    if ((arg0 & 3) >= 2) {
        ((func_800D0C3C_scratch *)getScratchAddr(0xE4))->unk48[0].unk10.bytes.unk13 = arg1;
    } else {
        ((func_800D0C3C_scratch *)getScratchAddr(0xE4))->unk48[1].unk10.bytes.unk13 = arg1;
    }
}


void func_800D0844(s32 arg0, s32 arg1) {
    if (arg0 < 0) {
        func_800D0C3C_block *block0 = &((func_800D0C3C_scratch *)getScratchAddr(0xE4))->unk48[0];
        func_800D0C3C_block *block1 = &((func_800D0C3C_scratch *)getScratchAddr(0xE4))->unk48[1];

        block0->unk10.bits.unk0_0 = arg1;
        block1->unk10.bits.unk0_0 = arg1;
    } else if ((arg0 & 3) >= 2) {
        func_800D0C3C_block *block = &((func_800D0C3C_scratch *)getScratchAddr(0xE4))->unk48[0];

        block->unk10.bits.unk0_0 = arg1;
    } else {
        func_800D0C3C_block *block = &((func_800D0C3C_scratch *)getScratchAddr(0xE4))->unk48[1];

        block->unk10.bits.unk0_0 = arg1;
    }
}

/**
 * @brief Wrapper for setFocusedDialog.
 */
void func_800D08C4(s32 arg0) {
    setFocusedDialog(arg0);
}

/**
 * @brief Wrapper for renderDisplay.
 */
void func_800D08E4(s32 arg0) {
    renderDisplay(arg0);
}

#ifdef NON_MATCHING
void func_800D0904(P_TAG *arg0) {
    storeGpuPacket(drawBattleCountdown(arg0, func_800DF7C8((s32)arg0, getDisplayListHead())));
    storeGpuPacket(func_800D6294(arg0, getDisplayListHead()));
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object17", func_800D0904);
#endif


void func_800D0970(P_TAG *arg0, DRAWENV *arg1, s32 arg2) {
    func_800DA984_buf_entry xyWords[8];
    s32 unused[8];
    u16 result;

    g_activeDrawEnv = arg1;
    func_800D08E4(arg2);
    func_800D0904(arg0);
    func_800DA5AC();
    result = func_800DCAA0(xyWords, unused, D_800EF724);
    func_800DA984(xyWords, unused, D_800EF724, result);
    func_800DAA30(D_800EF724);
}

/**
 * Part of func_800D09F0 below, kept as a separate inline function because the
 * match needs it: written inside func_800D09F0, gcc keeps the scratchpad address
 * in one register instead of loading it for each access.
 */
static inline void func_800D09F0_inline(void) {
    func_800D09F0_scratch *spad;

    spad = (func_800D09F0_scratch *)getScratchAddr(0xE4);
    if (spad->unk1E & BATTLE_SCRATCH_UNK1E_FLAG_UNK80) {
        startVibration(g_unpauseVibrationPattern, 1, 1);
        spad->unk1E &= ~BATTLE_SCRATCH_UNK1E_FLAG_UNK80;
    }
}

void func_800D09F0(s32 arg0, DISPENV *arg1, DRAWENV *arg2, DRAWENV *arg3) {
    g_activeDrawEnv = arg2;
    arg0 = arg0 ? arg0 : 1;
    func_800D0714(arg0, arg1, arg3);
    if (getOpenDialogScale(3) == ONE) {
        getDialogRect(3, &D_800FB420);
        ((func_800D09F0_scratch *)getScratchAddr(0xE4))->unk2E = 1;
    } else {
        ((func_800D09F0_scratch *)getScratchAddr(0xE4))->unk2E = 0;
    }
    func_800DDEE0();
    func_800D09F0_inline();
    if (D_800FB42C == 0) {
        stepVibrations();
    } else {
        EnterCriticalSection();
        SetVibrationIntensity(0, 0, 0);
        ExitCriticalSection();
    }
    PutDrawEnv(arg2);
    swapDisplayList();
}

#ifdef NON_MATCHING
void func_800D0B0C(void) {
    func_800D0B0C_scratch *spad;

    spad = (func_800D0B0C_scratch *)getScratchAddr(0xE4);
    spad->unk22 = 0;
    spad->unk2D = -1;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object17", func_800D0B0C);
#endif

#ifdef NON_MATCHING
void func_800D0B24(void) {
    u8 *savedGp;
    s32 i;

    SetPlayTimePaused(0);
    GP_SAVE_SET(savedGp, getScratchAddr(0xE4));
    EnterCriticalSection();
    resetAllDialogs();
    stopVibration(-1);
    closeThreadSafe(D_800FB44C);
    setCountdownVisible(0);
    ExitCriticalSection();
    SetAutoRepeatButtonMask(0, 0, 0xFFF);
    SetAutoRepeatButtonMask(0, 1, 0x5000);
    SetAutoRepeatButtonMask(0, 2, 0xA000);
    SetAutoRepeatButtonMask(0, 3, 0x900);
    SetVibrationIntensity(0, 0, 0);
    for (i = 0; i < 8; i++) {
        func_800DF804(i, 0, 0);
    }
    if (((func_800D0C3C_scratch *)getScratchAddr(0xE4))->unk20 & 0xF) {
        g_gameState.config.flags |= CONFIG_UNK_10;
    } else {
        g_gameState.config.flags &= ~CONFIG_UNK_10;
    }
    StopGamePadVibration();
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object17", func_800D0B24);
#endif

void func_800D0C3C(void) {
    func_800D0C3C_block *block;
    func_800D0C3C_scratch *spad;

    block = &((func_800D0C3C_scratch *)getScratchAddr(0xE4))->unk48[0];
    spad = (func_800D0C3C_scratch *)getScratchAddr(0xE4);
    block->unk8 = 0xF00118;
    block->unk4 = 0xF00118;
    block->unk0 = 0x100018;
    block->unk10.word &= ~0xF0;
    block->unk10.bytes.unk13 = 0;
    block = &spad->unk48[1];
    block->unk8 = 0xF00100;
    block->unk4 = 0xF00100;
    block->unk0 = 0x100018;
    block->unk10.word &= ~0xF0;
    block->unk10.bytes.unk13 = 0;
    spad->unk1C = 0;
    spad->unk2E = 0;
    spad->unk2D = 4;
    func_800CF4D4(0x1000);
    if (g_gameState.config.flags & CONFIG_UNK_10) {
        spad->unk20 = (spad->unk20 & ~0xF) | 1;
    } else {
        spad->unk20 &= ~0xF;
    }
    spad->unk4 = 0;
    spad->unk10 = 0;
    spad->unk14 = 0;
    spad->unk18 = 0;
    spad->unk1E = 0;
    spad->unk20 &= ~0xF0;
    func_800CEC58(g_gameState.mainData.playTimeSeconds & 0x7FFF);
}

#ifdef NON_MATCHING
static inline TSPRT *func_800D0D54_1(u32 *ot, TSPRT *p, IconTable *table, s32 idx, s32 x, s32 y, u32 color, s32 clut) {
    IconCell *cell;
    u32 word;
    u32 val;
    s32 tpage;
    u32 flags;
    u32 rgbCode;
    s32 n;

    cell = (IconCell *)table;
    rgbCode = color;
    flags = rgbCode >> SPRT_CODE_SHIFT;
    rgbCode &= 0xFFFFFF;
    rgbCode |= SPRT_CODE;
    word = table->descriptors[idx];
    n = word >> 16;
    word &= 0xFFFF;
    // The descriptor's low half is a byte offset from the start of the table.
    cell = (IconCell *)((u8 *)cell + word);

    for (; n > 0; p++, cell++, n--) {
        word = cell->texInfo;
        val = word;
        val &= ICON_UVCLUT_MASK;
        val += getClut(ICON_CLUT_X, ICON_CLUT_Y) << 16;
        val += clut << 16;
        // setIconUVClut has a do while (0) around the same store, which changes the order of the instructions after it.
        *(u32 *)&p->u0 = val;

        val = getTPage(0, flags, 0, 0);
        tpage = val;
        tpage |= getTPage(0, 0, ICON_TPAGE_X, ICON_TPAGE_Y);
        setTSprt(p, 1, 0, tpage);

        val = (flags >> 1) & SPRT_CODE_ABE;
        val <<= SPRT_CODE_SHIFT;
        val |= rgbCode;
        setIconRGBC(p, val);

        word = cell->metrics;
        val = word & ICON_WH_MASK;
        setIconWH(p, val);
        val = (s8)(word >> 24); // signed Y offset, byte 3
        word <<= 16;
        word = (s8)(word >> 24); // signed X offset, byte 1
        setXY0(p, x + word, y + val);

        addPrimFast(ot, p);
    }
    return p;
}

void func_800D0D54(u32 *arg0, s32 arg1, u8 *arg2, u32 arg3) {
    TSPRT *prim;
    IconTable *table;
    s32 count;
    s32 icon;
    s32 x;
    s32 y;
    s32 clut;

    prim = getDisplayListHead();
    table = &g_iconTable;
    count = table->iconCount;
    x = (s16)arg1;
    y = arg1 >> 16;
    while (1) {
        icon = *arg2++;
        if (icon == 0) {
            break;
        }
        if (icon < count) {
            clut = 0;
            prim = func_800D0D54_1(arg0, prim, table, icon, x, y, arg3, clut);
        }
        x += 8;
    }
    storeGpuPacket(prim);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object17", func_800D0D54);
#endif

s32 func_800D0EF8(void) {
    func_800D0EF8_scratch *spad;
    s32 value;

    if (!(g_gameState.config.flags & CONFIG_ATB)) {
        return 1;
    }
    spad = (func_800D0EF8_scratch *)getScratchAddr(0xE4);
    value = spad->unk2D;
    if (value == 4 || value < 0) {
        return 1;
    }
    if (!(spad->unk1E & FUNC_800D0EF8_FLAG_1E_10) || func_800D134C() == 0) {
        return 1;
    }
    return 0;
}

/**
 * @brief Set bit 3 of scratchpad control register inside a critical section.
 *
 * Sets bit 0x8 in the halfword at scratchpad address 0x1F8003AE.
 */
void func_800D0F74(void) {
    s32 base;
    EnterCriticalSection();
    base = 0x1F800390;
    *(u16 *)(base + 0x1E) |= 0x8;
    ExitCriticalSection();
}

#ifdef NON_MATCHING
void func_800D0FB0(void) {
    func_800D0608_scratch *spad;

    SetPlayTimePaused(0);
    swapDisplayList();
    RequestActuatorSetup(0);
    D_800FB42D = 0;
    D_800FB41C = 0;
    D_800FB43C = NULL;
    spad = (func_800D0608_scratch *)getScratchAddr(0xE4);
    D_800FB42E = GetStickDeadZoneSquared(0);
    spad->unk22 = 0;
    spad->unk4 = 0;
    spad->unk6 = 0;
    func_800D0C3C();
    D_800FB430 = 0;
    D_800FB434 = 0;
    stopVibration(-1);
    D_800FB440 = 1;
    func_800CF3F0(NULL);
    func_800D0760(128, 128, 0, 0);
    func_800D0760(128, 128, 0, FUNC_800D0760_FLAG_2);
    func_800D0844(-1, 1);
    spad->unk1E &= ~BATTLE_SCRATCH_UNK1E_FLAG_UNK2;
    D_80102C58 = &D_800FB458[0xF00];
    D_80102C5C = D_800FB458;
    ClearOTag(D_80102C58, 11);
    func_800D0B0C();
    D_80103238 = 0;
    func_800DC62C();
    func_800DDF6C();
    func_800D6310();
    func_800D1654();
    func_800D5B3C();
    func_800D325C();
    func_800CED84();
    func_800DC3D0();
    func_800DD1A8();
    func_800D3BB8();
    func_800DF794();
    SetAutoRepeatButtonMask(0, 0, 0x5000);
    SetAutoRepeatButtonMask(0, 1, 0xA000);
    SetAutoRepeatButtonMask(0, 2, 0xF0);
    SetAutoRepeatButtonMask(0, 3, 0xF);
    D_800FB44C = openThreadSafe(func_800D05D0, getThreadStackTop());
    D_80102C58 = D_800FB458;
    D_80102C5C = &D_800FB458[0xF00];
    spad->unk1E &= ~BATTLE_SCRATCH_UNK1E_FLAG_UNK8;
    func_800CF4D4(128);
    setTextBrightness(ONE);
    D_800FB418 = 0;
    D_800FB42C = 0;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object17", func_800D0FB0);
#endif

/**
 * @brief Check a condition and optionally call the handler, inside a critical section.
 *
 * If func_800CEDA4 returns 0, calls sendSpuCommand with a0.
 *
 * @param a0 Parameter passed to sendSpuCommand if condition met.
 */
void func_800D11D4(s32 a0) {
    EnterCriticalSection();
    if (func_800CEDA4() == 0) {
        sendSpuCommand(a0);
    }
    ExitCriticalSection();
}

s32 func_800D121C(s32 arg0) {
    D_80102E20_Struct *list = D_80102E18;
    D_80102E20_Struct *p = list;

    while (1) {
        if (p == NULL) {
            // arg0 holds the result because a separate local doesn't match.
            arg0 = -1;
            if (list != NULL) {
                arg0 = list->unk4;
            }
            break;
        }
        if (p->unk4 == arg0) {
            p = p->unk0;
            if (p == NULL) {
                // Same fallback as above; sharing one copy doesn't match.
                arg0 = -1;
                if (list != NULL) {
                    arg0 = list->unk4;
                }
                return arg0;
            }
            arg0 = p->unk4;
            break;
        }
        p = p->unk0;
    }
    return arg0;
}

/**
 * @brief Remove an entry from the D_80102E18 linked list by key.
 *
 * Walks the linked list starting at D_80102E18, searching for an
 * entry whose halfword at offset 4 matches a0. If found, unlinks
 * the entry from the list, clears its next pointer, and sets its
 * halfword at offset 6 to zero (deactivate).
 *
 * @param a0 Key value to search for (compared as s16).
 */
void func_800D128C(s32 a0) {
    D_80102E20_Struct **prev = &D_80102E18;
    D_80102E20_Struct *cur = D_80102E18;
    D_80102E20_Struct *next;
    if (cur == NULL) {
        return;
    }
top:
    if (cur == NULL) {
        return;
    }
    if (cur->unk4 == a0) {
        goto found;
    }
    prev = &cur->unk0;
    cur = *prev;
    goto top;
found:
    next = cur->unk0;
    cur->unk6 = 0;
    cur->unk0 = NULL;
    *prev = next;
}

/**
 * @brief Append an entry to the D_80102E18 linked list.
 *
 * Computes the entry address as D_80102E20 + a0 * 8. If the entry
 * is already active (halfword at offset 6 is non-zero), returns
 * immediately. Otherwise, walks the linked list starting at
 * D_80102E18 to find the tail, marks the entry active, clears its
 * next pointer, and links it at the end of the list.
 *
 * @param a0 Entry index (stride 8 in D_80102E20).
 */
void func_800D12E0(s32 a0) {
    D_80102E20_Struct *entry = &D_80102E20[a0];
    D_80102E20_Struct **prev = &D_80102E18;
    D_80102E20_Struct *next;
    if (entry->unk6 != 0) {
        return;
    }
top:
    next = *prev;
    if (next == NULL) goto found;
    prev = &next->unk0;
    goto top;
found:
    entry->unk6 = 1;
    entry->unk0 = NULL;
    *prev = entry;
}

/**
 * @brief Return the byte value at D_80102E14.
 *
 * @return Current value of D_80102E14 (unsigned byte).
 */
s32 func_800D1334(void) {
    return D_80102E14;
}

/**
 * @brief Return constant 1.
 *
 * @return Always 1.
 */
s32 func_800D1344(void) {
    return 1;
}

/**
 * @brief Check if D_80102E10 is non-zero.
 *
 * @return 1 if D_80102E10 is non-zero, 0 otherwise.
 */
s32 func_800D134C(void) {
    return D_80102E10 != 0;
}

/**
 * @brief Test if bit a0 is set in D_80102E10.
 *
 * Returns 0 if a0 is negative. Otherwise, checks if the bit
 * at position a0 in the D_80102E10 word is set.
 *
 * @param a0 Bit position to test (0-31). Returns 0 if negative.
 * @return 1 if bit is set, 0 otherwise.
 */
s32 func_800D135C(s32 a0) {
    s32 mask;
    s32 val;
    if (a0 < 0) {
        return 0;
    }
    mask = 1 << a0;
    val = D_80102E10 & mask;
    return val != 0;
}

static void func_800D1388(void) {
    s32 count;
    s32 i;
    s32 mask; // writing 1 << i inside the if doesn't match

    count = 0;
    for (i = 0; i < 32; i++) {
        mask = 1 << i;
        if (D_80102E10 & mask) {
            count++;
        }
    }
    D_80102E14 = count;
}

#ifdef NON_MATCHING
void func_800D13CC(void) {
    func_800D13CC_scratch *spad;
    func_800B8754_entry *entry;
    s32 count;
    s32 mask;
    s32 value;
    s32 result40EC;
    s32 i;

    count = func_800B872C(&D_80102C60);
    for (i = 0; i < count; i++) {
        entry = func_800B87E4(&D_80102C60);
        if (entry != NULL) {
            mask = 1 << entry->unk0;
            switch (entry->unk2) {
            case FUNC_800D13CC_UNK2_40:
                spad = (func_800D13CC_scratch *)getScratchAddr(0xE4);
                if (!(spad->unk1E & BATTLE_SCRATCH_UNK1E_FLAG_UNK40)) {
                    func_800D5DD8(7);
                }
                spad->unk1E |= BATTLE_SCRATCH_UNK1E_FLAG_UNK40;
                break;
            case FUNC_800D13CC_UNK2_41:
                spad = (func_800D13CC_scratch *)getScratchAddr(0xE4);
                spad->unk1E &= ~BATTLE_SCRATCH_UNK1E_FLAG_UNK40;
                break;
            case FUNC_800D13CC_UNK2_11:
                func_800D12E0(entry->unk0);
                if (D_80102E10 == 0) {
                    func_800D4038(entry->unk0);
                }
                D_80102E10 |= mask;
                func_800D1388();
                break;
            case FUNC_800D13CC_UNK2_12:
                value = func_800D121C(entry->unk0);
                func_800D128C(entry->unk0);
                result40EC = func_800D40EC();
                D_80102E10 &= ~mask;
                func_800D1388();
                if (D_80102E10 == 0) {
                    func_800D4038(-1);
                } else if (result40EC == entry->unk0) {
                    func_800D4038(value);
                }
                break;
            case FUNC_800D13CC_UNK2_50:
                func_800D16DC();
                break;
            }
        }
        func_800B8838(&D_80102C60);
    }
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object17", func_800D13CC);
#endif

void *func_800D15B4(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_800D15B4_view *entry;

    if (arg0 >= 3) {
        return NULL;
    }
    EnterCriticalSection();
    entry = func_800B8798(&D_80102C60, arg2 & 0xF0);
    if (entry != NULL) {
        entry->unk0 = arg0;
        entry->unk2 = arg1;
        entry->unk4 = arg3;
    }
    ExitCriticalSection();
    // When no entry was free the original still returns the address of unk8 in a NULL entry.
    return &PSX_NULLABLE(entry)->unk8;
}

/**
 * @brief Clear D_80102E10 to zero.
 */
void func_800D1648(void) {
    D_80102E10 = 0;
}

void func_800D1654(void) {
    func_800D1654_scratch *spad;
    s32 i;

    func_800B86C0(&D_80102C60, &D_80102C70, D_80102D20, 0x14);
    func_800D1648();
    spad = (func_800D1654_scratch *)getScratchAddr(0xE4);
    spad->unk1E |= BATTLE_SCRATCH_UNK1E_FLAG_UNK40;
    for (i = 0; i < 4; i++) {
        D_80102E20[i].unk4 = i;
        D_80102E20[i].unk6 = 0;
        D_80102E20[i].unk0 = NULL;
    }
    D_80102E18 = NULL;
    D_80102E14 = 0;
}

/**
 * @brief Clamp D_801032F8 to a minimum value of 2.
 *
 * If the current value is less than 2, sets it to 2.
 */
static void func_800D16DC(void) {
    if (D_801032F8.unk0 < 2) {
        D_801032F8.unk0 = 2;
    }
}

#ifdef NON_MATCHING
void func_800D1700(void) {
    D_801032F8_Struct *state;
    func_800D1700_scratch *spad;
    u32 unk0;
    s32 x;

    state = &D_801032F8;
    unk0 = state->unk0;
    while (1) {
        if (unk0 >= 6) {
            break;
        }
        switch (unk0) {
        case 0:
            state->unk0 = 1;
            break;
        case 1:
        case 5:
            break;
        case 2:
            state->unk0 = 3;
            // fallthrough
        case 3:
            x = state->unk4;
            func_800D5DD8(7);
            x += 0x80;
            if (x >= 0x1000) {
                state->unk4 = 0x1000;
                unk0 = 4;
                continue;
            }
            state->unk4 = x;
            break;
        case 4:
            state->unk0 = 5;
            break;
        }
        // only the clamped state above goes round again
        break;
    }
    spad = (func_800D1700_scratch *)getScratchAddr(0xE4);
    spad->unk34.x = 122;
    spad->unk34.y = 171;
    spad->unk34.w = 190;
    spad->unk34.h = 45;
    func_800D5C60(&spad->unk34);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object17", func_800D1700);
#endif

#ifdef NON_MATCHING
static s32 func_800D17D8(void) {
    func_800D17D8_scratch *spad;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    s32 right0;
    s32 bottom0;
    s32 right1;
    s32 bottom1;
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;

    if (D_801032F8.unk4 == 0x1000) {
        return 1;
    }
    spad = (func_800D17D8_scratch *)getScratchAddr(0xE4);
    x0 = spad->unk34;
    y0 = spad->unk36;
    x1 = spad->unk3C;
    y1 = spad->unk3E;
    right0 = x0 + spad->unk38 - 1;
    bottom0 = y0 + spad->unk3A - 1;
    right1 = x1 + spad->unk40 - 1;
    bottom1 = y1 + spad->unk42 - 1;
    left = x0 > x1 ? x0 : x1;
    top = y0 > y1 ? y0 : y1;
    right = right0 < right1 ? right0 : right1;
    bottom = bottom0 < bottom1 ? bottom0 : bottom1;
    if (left >= right || top >= bottom) {
        return 0;
    }
    spad->unk38 = right - left + 1;
    spad->unk34 = left;
    spad->unk36 = top;
    spad->unk3A = bottom - top + 1;
    return 1;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object17", func_800D17D8);
#endif

/**
 * @brief Clear D_801032F8 word and the halfword at offset 4.
 *
 * Zeros the 32-bit value at D_801032F8 and the 16-bit value at D_801032F8+4.
 */
void func_800D18B0(void) {
    D_801032F8.unk0 = 0;
    D_801032F8.unk4 = 0;
}

/**
 * @brief Convert a fixed-point value to 4-byte BCD representation.
 *
 * Divides the input by 4096 (rounding toward zero for negatives),
 * converts to radix-96 then to radix-107, and copies the resulting
 * 4 bytes to the output buffer.
 *
 * @param a0 Fixed-point input value.
 * @param a1 Output buffer (4 bytes).
 */
void func_800D18C4(s32 a0, u8 *a1) {
    u8 buf[8];
    u8 *p;
    u8 b0, b1;

    if (a0 < 0) {
        a0 += 0xFFF;
    }
    a0 >>= 12;
    intToDecStringShort(a0, buf, ICON_THIN_DIGIT_0);
    p = &buf[1];
    replaceLeadingZeros(p, 3, ICON_THIN_DIGIT_0, ICON_THIN_SLASH);
    b0 = buf[1];
    b1 = p[1];
    a1[0] = b0;
    a1[1] = b1;
    b0 = p[2];
    b1 = p[3];
    a1[2] = b0;
    a1[3] = b1;
}

void func_800D1940(s32 arg0, D_80103420_Struct *arg1, s32 arg2, s32 arg3) {
    func_800D1940_view *entry;
    u8 buf[8];
    u8 *src;
    u8 *dst;
    s32 v;

    entry = &arg1->unk14[arg0];
    entry->unkA = arg2;
    entry->unk8 = arg3;
    if (arg0 == 1) {
        entry->unk4 = arg2 << 12;
    }
    func_800D18C4(entry->unk4, entry->unk10);
    v = (arg3 << 12) / FUNC_800D1940_UNK_60;
    entry->unk0 = v;
    if (v == 0) {
        entry->unk0 = 0x1000;
    }
    intToDecStringShort(arg3, buf, ICON_THIN_DIGIT_0);
    // Reusing arg0 as the counter and walking the pointers is needed for the match.
    src = &buf[1];
    dst = entry->unkC;
    for (arg0 = 0; arg0 < 4; arg0++) {
        *dst++ = *src++;
    }
    replaceLeadingZeros(entry->unkC, 3, ICON_THIN_DIGIT_0, ICON_THIN_SLASH);
}

void func_800D1A20(void) {
    D_80103420_Struct *entry;
    BattleCharData *chr;
    u8 flag;
    u8 merged;
    s32 cast;
    s32 atb;
    s32 value;
    s32 target;
    s32 prev;
    s32 width;
    s32 i;
    s32 j;
    s32 step;
    s32 prev2;
    func_800D1940_view *view;

    entry = D_80103420;
    for (i = 0; i < 3; i++, entry++) {
        if (entry->unk49 != 1) {
            continue;
        }
        chr = &g_battleChars.chars[entry->unk48];
        entry->unk10 = chr->battleStatus;
        entry->unkC = chr->persistentStatus;
        if (!(entry->unk3D & FUNC_800D1A20_FLAG_1)) {
            if (chr->summoningCountDownInProgress & FUNC_800D1A20_FLAG_1) {
                entry->unk4 = getMagicNamePtr(chr->summoningGfId);
                width = getFirstLineWidth(entry->unk4);
                entry->unk4C = width;
                entry->unk4E = (96 - width) / 2 + 1;
                func_800D5DD8(7);
                // The original reads this field as signed here.
                func_800D1940(1, entry, chr->summoningCurrentHp, (s16)chr->summoningMaxHp);
            }
        } else if (!(chr->summoningCountDownInProgress & FUNC_800D1A20_FLAG_1)) {
            func_800D5DD8(7);
        }
        func_800D1940(0, entry, chr->currentHp, chr->maxHp);
        flag = chr->summoningCountDownInProgress;
        merged = entry->unk3E | flag;
        entry->unk3D = flag;
        entry->unk3E = merged;
        if (flag & FUNC_800D1A20_FLAG_1) {
            value = entry->unk3C;
            value += 4;
            if (value > 64) {
                value = 64;
            } else {
                func_800D5DD8(4);
            }
            entry->unk3C = value;
            cast = (chr->summoningTimeLeft * 48) / chr->summoningTime;
            prev = entry->unk42;
            cast = CLAMP(cast, 0, 48);
            entry->unk42 = cast;
            if (prev != cast) {
                func_800D5DD8(7);
            }
        } else if (!(merged & FUNC_800D1A20_FLAG_1)) {
            entry->unk3C = 0;
        }
        entry->unk14[0].unkA = chr->currentHp;
        entry->unk14[1].unkA = chr->summoningCurrentHp;
        view = entry->unk14;
        for (j = 0; j < 2; j++, view++) {
            if (!(entry->unk3D & FUNC_800D1A20_FLAG_1) && j == 1) {
                break;
            }
            target = view->unkA;
            target <<= 12;
            value = view->unk4;
            step = view->unk0;
            if (value < target) {
                value += step;
                if (value > target) {
                    value = target;
                }
                func_800D18C4(value, view->unk10);
                func_800D5DD8(7);
            } else if (value > target) {
                value -= step;
                if (value < target) {
                    value = target;
                }
                if (value < 0) {
                    value = 0;
                }
                func_800D18C4(value, view->unk10);
                func_800D5DD8(7);
            }
            view->unk4 = value;
        }
        // The casts keep the division signed, as in the original.
        atb = (s32)chr->currentAtb * 48 / (s32)chr->maxAtb;
        prev2 = entry->unk40;
        atb = CLAMP(atb, 0, 48);
        if (prev2 != atb) {
            func_800D5DD8(7);
        }
        entry->unk40 = atb;
        if ((entry->unk3E & FUNC_800D1A20_FLAG_1) && entry->unk3C - 1 < 63U) {
            func_800D5DD8(7);
        }
    }
    func_800D1700();
}

#ifdef NON_MATCHING
static TSPRT *func_800D1DAC(u32 *arg0, TSPRT *arg1, D_80103420_Struct *arg2, s32 arg3, s32 arg4) {
    func_800D1DAC_scratch *spad;
    func_800D1940_view *entry;
    u8 *src;
    s32 value;
    s32 i;
    s32 unk;

    entry = &arg2->unk14[1];
    if ((entry->unk4 >> 12) == 0) {
        value = 0xC0;
    } else {
        value = (entry->unkA < (entry->unk8 >> 2)) << 8;
    }
    spad = (func_800D1DAC_scratch *)getScratchAddr(0xE4);
    spad->unk46 = value;
    src = entry->unk10;
    for (i = 0; i < 4; i++) {
        unk = *src++;
        if (unk < 0x6A) {
            spad->unk44 = unk;
            arg1 = func_800CEDF8(arg0, arg1, arg3, arg4);
        }
        arg3 += 8;
    }
    return arg1;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object17", func_800D1DAC);
#endif

#ifdef NON_MATCHING
TSPRT *func_800D1E74(void *arg0, TSPRT *arg1, func_800D1E74_arg2 *arg2, s32 arg3, s32 arg4) {
    func_800D1E74_scratch *spad;
    func_800D1940_view *entry;
    s32 value;
    s32 i;
    u8 unk;

    value = -1;
    if ((arg2->unk3E & FUNC_800D1E74_FLAG_3E_1) && arg2->unk3C == FUNC_800D1E74_UNK_40) {
        return arg1;
    }
    entry = arg2->unk14;
    if ((arg2->unkC & FUNC_800D1E74_FLAG_C_1) && (entry->unk4 >> 12) == 0) {
        value = 0xC0;
    }
    if (value < 0) {
        value = (entry->unkA < (entry->unk8 >> 2)) << 8;
    }
    spad = (func_800D1E74_scratch *)getScratchAddr(0xE4);
    spad->unk46 = value;
    for (i = 0; i < 4; i++) {
        unk = entry->unk10[i];
        if (unk < 0x6A) {
            spad->unk44 = unk;
            arg1 = func_800CEDF8(arg0, arg1, arg3, arg4);
        }
        arg3 += 8;
    }
    return arg1;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object17", func_800D1E74);
#endif

#ifdef NON_MATCHING
TSPRT *func_800D1F70(u32 *arg0, TSPRT *arg1, D_80103420_Struct *arg2, s32 arg3, s32 arg4) {
    func_800D1F70_scratch *spad;
    func_800D1940_view *entry;
    s32 value;
    s32 i;
    u8 unk;

    value = -1;
    entry = arg2->unk14;
    if ((arg2->unkC & FUNC_800D1F70_FLAG_C_1) && entry->unk4 == 0) {
        value = 0xC0;
    }
    if (value < 0) {
        value = (entry->unkA < (entry->unk8 >> 2)) << 8;
    }
    spad = (func_800D1F70_scratch *)getScratchAddr(0xE4);
    spad->unk46 = value;
    for (i = 0; i < 4; i++) {
        unk = entry->unk10[i];
        if (unk < 0x6A) {
            spad->unk44 = unk;
            arg1 = func_800CEDF8(arg0, arg1, arg3, arg4);
        }
        arg3 += 8;
    }
    return arg1;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object17", func_800D1F70);
#endif

#ifdef NON_MATCHING
TSPRT *func_800D2044(u32 *arg0, TSPRT *arg1, D_80103420_Struct *arg2, s32 arg3, s32 arg4) {
    func_800D2044_scratch *spad;
    func_800D1940_view *entry;
    s32 x;
    s32 value;
    s32 i;
    u8 unk;

    entry = arg2->unk14;
    value = 0;
    if ((arg2->unkC & FUNC_800D2044_FLAG_C_1) && entry->unk4 == 0) {
        value = 0xC0;
    }
    spad = (func_800D2044_scratch *)getScratchAddr(0xE4);
    spad->unk46 = 0;
    spad->unk44 = 0x6B;
    x = arg3 + 1;
    arg1 = func_800CEDF8(arg0, arg1, x, arg4);
    spad->unk46 = value;
    x += 0xA;
    for (i = 0; i < 4; i++) {
        unk = entry->unkC[i];
        if (unk < 0x6A) {
            spad->unk44 = unk;
            arg1 = func_800CEDF8(arg0, arg1, x, arg4);
        }
        x += 8;
    }
    return arg1;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object17", func_800D2044);
#endif

#ifdef NON_MATCHING
static TSPRT *func_800D2134(D_80103420_Struct *arg0, u32 *arg1, TSPRT *arg2) {
    func_800D2134_scratch *spad;
    RECT rect;
    s32 x;
    s32 y;

    rect.x = 0;
    rect.y = 0;
    rect.w = 0x138;
    rect.h = 0xD8;
    if (arg0->unk3C != 0) {
        spad = (func_800D2134_scratch *)getScratchAddr(0xE4);
        y = arg0->unkA;
        x = 0x60 - (0x40 - g_animCurveFadeIn[arg0->unk3C]) * 0x60 / 0x40;
        spad->unk34.y = y;
        y += 2;
        spad->unk34.w = 0x84;
        spad->unk34.h = 0xF;
        x += arg0->unk8;
        spad->unk34.x = x;
        x += arg0->unk4E;
        arg2 = func_800CEE34(arg1, arg2, x, y, arg0->unk4, 7);
        arg2 = func_800D1DAC(arg1, arg2, arg0, x + 0x61 - arg0->unk4E, y);
        spad->unk3C = spad->unk34;
        spad->unk3C.w = 8;
        spad->unk3C.x += 0x59;
        // The window helpers take the same packet buffer through a DR_AREA pointer.
        arg2 = (TSPRT *)func_8002B3A0(arg1, (DR_AREA *)arg2, &spad->unk3C, spad->unk0, WINDOW_FRAME_RIGHT);
        arg2 = func_800CF164(arg1, arg2, &spad->unk34, 0x38);
        arg2 = (TSPRT *)func_800CEFA0(arg1, (DR_AREA *)arg2, &rect);
    }
    return arg2;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object17", func_800D2134);
#endif

#ifdef NON_MATCHING
TSPRT *func_800D22C8(func_800D22C8_arg0 *arg0, u32 *arg1, TSPRT *arg2) {
    func_800D22C8_scratch *spad;
    TSPRT *prim;
    u32 base;
    u32 shade;
    u16 unk8;
    s32 unkA;
    s16 unk;

    spad = (func_800D22C8_scratch *)getScratchAddr(0xE4);
    unk = 0;
    unk8 = arg0->unk8;
    unkA = arg0->unkA + 2;
    if (arg0->unkC & FUNC_800D22C8_FLAG_C_1) {
        if (arg0->unk14[0].unk4 == 0) {
            unk = 320;
        }
    }
    prim = func_800CF2D0(arg1, arg2);
    if (arg0->unk3C < 0x40) {
        base = spad->unk0;
        if (func_800D4110() == arg0->unk48) {
            shade = spad->unk2C & 0xF;
            if (shade >= 8) {
                shade = 0xF - shade;
            }
            shade = (shade << 4) + 0x40;
            spad->unk0 = ((shade | (shade << 8) | (shade << 16)) & 0xFFFFFF) | (base & 0xFF000000);
        }
        spad->unk46 = unk;
        spad->unk44 = arg0->unk48 + 8;
        prim = func_800CEDF8(arg1, prim, unk8, unkA);
        spad->unk0 = base;
    }
    return prim;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object17", func_800D22C8);
#endif

/**
 * @brief Read fields from a0 and call func_800D1E74 with rearranged args.
 *
 * Reads halfwords at offsets 8 and 0xA from a0, adds constants, and calls
 * func_800D1E74 with shuffled parameters.
 *
 * @param a0 Pointer to source data with halfwords at +8 and +0xA.
 * @param a1 Passed as first arg to func_800D1E74.
 * @param a2 Passed as second arg to func_800D1E74.
 */
TSPRT * func_800D2424(func_800D1E74_arg2 *a0, void *a1, TSPRT *a2) {
    u16 field8 = a0->unk8;
    u16 fieldA = a0->unkA;
    return func_800D1E74(a1, a2, a0, field8 + 0x61, fieldA + 2);
}

#ifdef NON_MATCHING
TSPRT *func_800D2464(u32 *arg0, TSPRT *arg1, u32 arg2, u32 arg3) {
    func_800D26C4_scratch *spad;
    func_800D2464_prim *prim;
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;
    s32 width;
    s32 tpage;

    spad = (func_800D26C4_scratch *)getScratchAddr(0xE4);
    prim = (func_800D2464_prim *)arg1;
    x0 = spad->unk34;
    x1 = spad->unk38;
    y0 = spad->unk36;
    y1 = spad->unk3A;
    width = x1 - x0;
    if (width == 0 || width > FUNC_800D26C4_UNK_30) {
        return arg1;
    }
    tpage = 0x20;
    if (width != FUNC_800D26C4_UNK_30) {
        if (arg2 & FUNC_800D2464_ARG2_FLAG_1000000) {
            // A strip of up to 4 pixels at the bar's right end, from black to half of arg2's colour.
            setDrawTPage((DR_TPAGE *)prim, 1, 1, tpage);
            setlen(prim, FUNC_800D2464_PRIM_LEN);
            *(u32 *)&prim->unk4.r0 = 0;
            *(u32 *)&prim->unk4.r1 = (arg2 >> 1) & 0x7F7F7F;
            *(u32 *)&prim->unk4.r2 = 0;
            *(u32 *)&prim->unk4.r3 = (arg2 >> 1) & 0x7F7F7F;
            setcode(&prim->unk4, 0x3A);
            if (width >= 5) {
                width = 4;
            }
            setXY4(&prim->unk4, x1 - width, y0, x1, y0, x1 - width, y1, x1, y1);
            addPrimFast(arg0, prim);
            prim++;
        }
        arg2 &= ~FUNC_800D2464_ARG2_FLAG_1000000;
        arg3 &= ~FUNC_800D2464_ARG2_FLAG_1000000;
        tpage = 0;
    } else if (arg2 & FUNC_800D2464_ARG2_FLAG_2000000) {
        arg2 = (arg2 >> 1) & 0x7F7F7F;
        arg3 = (arg3 >> 1) & 0x7F7F7F;
    }
    setDrawTPage((DR_TPAGE *)prim, 1, 1, tpage);
    setlen(prim, FUNC_800D2464_PRIM_LEN);
    *(u32 *)&prim->unk4.r0 = arg2;
    *(u32 *)&prim->unk4.r1 = arg3;
    *(u32 *)&prim->unk4.r2 = arg2;
    *(u32 *)&prim->unk4.r3 = arg3;
    if (tpage != 0) {
        setcode(&prim->unk4, 0x3A);
    }
    setXY4(&prim->unk4, x0, y0, x1, y0, x0, y1, x1, y1);
    addPrimFast(arg0, prim);
    return (TSPRT *)(prim + 1);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object17", func_800D2464);
#endif

u32 func_800D261C(u32 *arg0, u32 arg1, u32 arg2) {
    u32 color;
    u32 r;
    u32 g;
    u32 b;
    u32 greenAndCode;

    if (arg1 & BATTLE_STATUS_HASTE) {
        color = arg0[1];
    } else if (arg1 & BATTLE_STATUS_SLOW) {
        color = arg0[2];
    } else if (arg1 & BATTLE_STATUS_STOP) {
        color = arg0[3];
    } else {
        color = arg0[0];
    }
    if (arg2 != FUNC_800D261C_UNK_80) {
        r = color & 0xFF;
        g = (color >> 8) & 0xFF;
        b = (color >> 16) & 0xFF;
        r = (arg2 * r) >> 7;
        g = (arg2 * g) >> 7;
        b = (arg2 * b) >> 7;
        color = b << 16;
        // Joined in their own variable because the match needs these two combined first.
        greenAndCode = (g << 8) | FUNC_800D261C_UNK_38;
        color |= greenAndCode;
        color |= r;
    }
    return color;
}

#ifdef NON_MATCHING
TSPRT *func_800D26C4(func_800D26C4_arg0 *arg0, u32 *arg1, TSPRT *arg2) {
    func_800D26C4_scratch *spad;
    TSPRT *prim;
    u32 color1;
    u32 color2;
    s32 shade;
    s32 x;
    s32 y;
    s32 width;
    s32 r;
    s32 g;
    s32 b;

    spad = (func_800D26C4_scratch *)getScratchAddr(0xE4);
    shade = spad->unk0;
    x = arg0->unk8 + 135;
    y = arg0->unkA;
    setDrawTPage((DR_TPAGE *)arg2, 1, 0, 0x1E);
    addPrimFast(arg1, arg2);
    arg2 = (TSPRT *)((DR_TPAGE *)arg2 + 1);
    if (arg0->unk3E & FUNC_800D26C4_FLAG_3E_1) {
        if (shade != 128) {
            color1 = 0x38000000 | (((shade * 0xFF) / 128) << 16);
            r = (shade * 0xF2) / 128;
            g = (shade * 0xF1) / 128;
            b = (shade * 0xEE) / 128;
            color2 = 0x38000000 | (b << 16) | (g << 8) | r;
        } else {
            color1 = 0x38FF0000;
            color2 = 0x38EEF1F2;
        }
        width = arg0->unk42;
    } else {
        width = CLAMP(arg0->unk40, 0, FUNC_800D26C4_UNK_30);
        if (width == FUNC_800D26C4_UNK_30) {
            color1 = func_800D261C(D_800EC9DC, arg0->unk10, shade);
            color2 = func_800D261C(D_800EC9EC, arg0->unk10, shade);
        } else {
            color1 = func_800D261C(D_800EC9BC, arg0->unk10, shade);
            color2 = func_800D261C(D_800EC9CC, arg0->unk10, shade);
        }
        if (func_800D4110() == arg0->unk48) {
            b = spad->unk2C & 0xF;
            b = (b + 8) & 0xF;
            if (b >= 8) {
                b = 0xF - b;
            }
            b <<= 5;
            r = CLAMP((color1 & 0xFF) + b, 0, 0xFF);
            g = CLAMP(((color1 >> 8) & 0xFF) + b, 0, 0xFF);
            b = CLAMP(((color1 >> 16) & 0xFF) + b, 0, 0xFF);
            color2 = 0x38000000 | (b << 16) | (g << 8) | r;
            color1 = color2;
        }
    }
    spad->unk34 = x;
    spad->unk36 = y + 7;
    spad->unk38 = x + width;
    spad->unk3A = y + 10;
    prim = func_800D2464(arg1, arg2, color1, color2);
    spad->unk46 = 0;
    spad->unk44 = 90;
    return func_800CEDF8(arg1, prim, x, y + 6);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object17", func_800D26C4);
#endif

/**
 * @brief Set default position values for entries matching command type 1.
 *
 * Iterates 3 entries at stride 0x6C in D_80103420. For each entry
 * where byte at offset 0x49 equals 1, stores 0xDA at offset 0x44
 * and 0x7A at offset 0x46. After the loop, stores 0xD9 and 0x7A
 * to D_801032F8 offsets 6 and 8.
 */
void func_800D29E8(void) {
    s32 base = (s32)&D_801032F8;
    s32 i = 0;
    register s32 one asm("$7") = 1;
    s32 val1 = 0xDA;
    s32 val2 = 0x7A;
    s32 tableBase = (s32)D_80103420;
    s32 p = tableBase + 0x46;
top:
    if (*(u8 *)(p + 3) == one) {
        *(s16 *)(p - 2) = val1;
        *(s16 *)p = val2;
    }
    i++;
    p += 0x6C;
    if (i < 3) goto top;
    *(s16 *)(base + 6) = 0xD9;
    *(s16 *)(base + 8) = 0x7A;
}

#ifdef NON_MATCHING
static TSPRT *func_800D2A48(D_80103420_Struct *arg0, u32 *arg1, TSPRT *arg2, s32 arg3) {
    func_800D2A48_scratch *spad;
    TSPRT *prim;
    DR_MOVE *move;
    RECT rect;
    u32 color;
    u32 shade;
    s32 left;
    s32 width;
    s32 srcX;
    s32 moveWidth;
    s32 dstX;
    s32 dstY;

    spad = (func_800D2A48_scratch *)getScratchAddr(0xE4);
    if (spad->unk21 != 0) {
        arg0->unk3E = arg0->unk3D;
        if (!(arg0->unk3E & FUNC_800D1E74_FLAG_3E_1)) {
            arg0->unk3C = 0;
        }
    }
    prim = func_800CF2D0(arg1, arg2);
    left = arg0->unk46;
    if (left < 0x7A) {
        left = 0x7A;
    }
    prim = func_800D2134(arg0, arg1, prim);
    width = 0xDA - left;
    if (width > 0) {
        rect.x = left;
        rect.y = arg0->unkA;
        rect.w = width;
        rect.h = 0xF;
        if (func_800D17D8() != 0) {
            /**
             * The helpers below take the same record through their own views and the same packet
             * buffer as a DR_AREA. The original also passes &rect as a fourth argument here, which
             * func_800D22C8 never reads.
             */
            prim = func_800D22C8((func_800D22C8_arg0 *)arg0, arg1, prim);
            prim = (TSPRT *)func_800CEFA0(arg1, (DR_AREA *)prim, &rect);
        }
    }
    left = arg0->unk44;
    if (left < 0xDA) {
        left = 0xDA;
    }
    width = 0x138 - left;
    if (width > 0) {
        spad->unk34.x = left;
        spad->unk34.y = arg0->unkA;
        spad->unk34.w = width;
        spad->unk34.h = 0xF;
        if (func_800D17D8() == 0 || spad->unk34.h <= 0) {
            return func_800CF2D0(arg1, prim);
        }
        rect = spad->unk34;
        color = spad->unk0;
        if (func_800D4110() == arg0->unk48) {
            shade = spad->unk2C & 0xF;
            if (shade >= 8) {
                shade = 0xF - shade;
            }
            shade = (shade << 4) + 0x40;
            spad->unk0 = ((shade | (shade << 8) | (shade << 16)) & 0xFFFFFF) | (color & 0xFF000000);
        }
        if (left < 0x100) {
            prim = func_800D2424((func_800D1E74_arg2 *)arg0, arg1, prim);
        }
        spad->unk0 = color;
        if (left < 0x138) {
            prim = func_800D26C4((func_800D26C4_arg0 *)arg0, arg1, prim);
        }
        spad->unk34.x = left;
        spad->unk34.y = arg0->unkA;
        // Worked out again so that width doesn't take a saved register: with an odd arg1 the list
        // insertions below keep stale bytes of theirs, and equiv.py compares them with the original's.
        spad->unk34.w = 0x138 - left;
        spad->unk34.h = 0xF;
        if (spad->unk21 == 0) {
            srcX = spad->unk34.x - 0xDA + arg0->unk3F * 0xC0;
            moveWidth = 0x138 - spad->unk34.x;
            if (moveWidth > 0) {
                dstX = spad->unk34.x + spad->unk4;
                dstY = spad->unk34.y + spad->unk6;
                move = (DR_MOVE *)prim;
                move->code[0] = 0x01000000;
                move->code[1] = 0x80000000;
                move->code[2] = (srcX & 0xFFFF) | (0xD8 << 16);
                setlen(move, 5);
                move->code[4] = (moveWidth & 0xFFFF) | (8 << 16);
                move->code[3] = (dstX & 0xFFFF) | (dstY << 16);
                addPrimFast(arg1 - 1, move);
                srcX += 0x60;
                dstY += 8;
                move++;
                move->code[0] = 0x01000000;
                move->code[1] = 0x80000000;
                move->code[2] = (srcX & 0xFFFF) | (0xD8 << 16);
                setlen(move, 5);
                move->code[3] = (dstX & 0xFFFF) | (dstY << 16);
                move->code[4] = (moveWidth & 0xFFFF) | (7 << 16);
                addPrimFast(arg1 - 1, move);
                prim = (TSPRT *)(move + 1);
            }
        }
        prim = (TSPRT *)func_800CEFA0(arg1, (DR_AREA *)prim, &spad->unk34);
    }
    return func_800CF2D0(arg1, prim);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object17", func_800D2A48);
#endif

static void func_800D2DD4(RECT *arg0, s32 arg1) {
    D_801032F8_Struct *state;
    s32 i;
    D_80103420_Struct *entry;
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
    s32 edge;
    s32 rowY;
    s32 low;
    s32 high;
    s32 limit;

    left = arg0->x;
    top = arg0->y;
    if (left < FUNC_800D2DD4_MAX_X) {
        // right and bottom are the last column and row inside the rectangle. Loading the
        // size first and adding the corner after is the only order found that matches.
        right = arg0->w;
        bottom = arg0->h;
        right += left - 1;
        bottom += top - 1;
        // Walking the pointer alongside the counter is needed for the match.
        for (i = 0, entry = D_80103420; i < PARTY_SLOT_COUNT; i++, entry++) {
            if (entry->unk49 != 0 && entry->unkA + FUNC_800D2DD4_ENTRY_SPAN >= top && bottom >= entry->unkA) {
                // Working out the edge in each branch, not once before them, keeps it inside the
                // loop as in the original.
                if (arg1 != 0) {
                    edge = right + 1;
                    if (entry->unk44 < edge) {
                        entry->unk44 = edge;
                    }
                } else {
                    edge = right + 1;
                    if (entry->unk46 < edge) {
                        entry->unk46 = edge;
                    }
                }
            }
        }
        // The original compares top against the row's last line held in a register, which
        // only happens with the row's first line in a local.
        rowY = FUNC_800D2DD4_ROW_Y;
        if (rowY + FUNC_800D2DD4_ROW_SPAN >= top && bottom >= rowY) {
            // The pointer local and the separate limit are both needed for the register allocation.
            state = &D_801032F8;
            // Both old values are read before either store, which the match needs.
            low = state->unk6;
            high = state->unk8;
            limit = right + 1;
            if (left < low) {
                state->unk6 = left;
            }
            if (high < limit) {
                state->unk8 = limit;
            }
        }
    }
}

/**
 * @brief Call func_800D2DD4 with a1 = 0.
 *
 * @param a0 First argument passed through.
 */
void func_800D2ED4(RECT *a0) {
    func_800D2DD4(a0, 0);
}

/**
 * @brief Call func_800D2DD4 with a1 = 1.
 *
 * @param a0 First argument passed through.
 */
void func_800D2EF4(RECT *a0) {
    func_800D2DD4(a0, 1);
}

#ifdef NON_MATCHING
TSPRT *func_800D2F14(u32 *arg0, TSPRT *arg1, void *arg2, s32 arg3) {
    func_800D2F14_scratch *spad;
    TSPRT *prim;
    s32 i;

    prim = arg1;
    spad = (func_800D2F14_scratch *)getScratchAddr(0xE4);
    if (spad->unk21 != 0) {
        for (i = 0; i < 3; i++) {
            D_80103420[i].unk50 = D_80103420[i].unk51;
        }
    }
    if (D_801032F8.unk4 >= 0x1000) {
        spad->unk3C = 122;
        spad->unk3E = 165;
        spad->unk40 = 190;
        spad->unk42 = 51;
        for (i = 0; i < 3; i++) {
            if (D_80103420[i].unk49 == 1 && D_80103420[i].unk50 != 0) {
                prim = func_800D2A48(&D_80103420[i], arg0, prim, arg3);
            }
        }
    }
    return prim;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object17", func_800D2F14);
#endif

/**
 * @brief Initialize entity fields and call func_800D422C.
 *
 * Sets various bytes and halfwords in the entity structure pointed to by a0.
 * Stores a1 to offset 0x48, clears multiple status fields, sets byte at 0x51
 * to 1, then calls func_800D422C.
 *
 * @param a0 Pointer to entity data.
 * @param a1 Value for the command byte at offset 0x48.
 */
void func_800D3044(D_80103420_Struct *a0, s32 a1) {
    a0->unk48 = a1;
    a0->unk3F = 0;
    a0->unk50 = 0;
    a0->unk51 = 1;
    a0->unk40 = 0;
    a0->unk42 = 0;
    a0->unk3C = 0;
    a0->unk3D = 0;
    a0->unk3E = 0;
    a0->unk42 = 0;
    a0->unk49 = 0;
    func_800D422C(a0);
}

/**
 * @brief Store a byte value at index into the D_80103420 table.
 *
 * Computes D_80103420 + index * 108 + 0x51, stores val there.
 *
 * @param index Table index (stride 108).
 * @param val Byte value to store.
 */
void func_800D3090(s32 index, s32 val) {
    s32 base = (s32)D_80103420;
    base += index * 108;
    *(u8 *)(base + 0x51) = val;
}

static void func_800D30B8(D_80103420_Struct *arg0, s32 arg1) {
    BattleCharData *chr;
    s32 hp;

    arg0->unk0 = getBattleCharName(arg0->unk48);
    arg0->unk52 = 0;
    chr = &g_battleChars.chars[arg0->unk48];
    func_800D1940(0, arg0, chr->currentHp, chr->maxHp);
    // The temporary keeps this currentHp load ahead of the stores.
    hp = chr->currentHp;
    arg0->unk8 = 122;
    arg0->unkA = arg1 * 15 + 171;
    arg0->unk14[0].unk4 = hp << 12;
    func_800D422C(arg0);
}

void func_800D3164(void) {
    D_80103420_Struct *entry;
    D_801032F8_Struct *state;
    s32 count;
    s32 i;
    u8 active;

    entry = D_80103420;
    // The local keeps the D_801032F8 load out of the loop, which the match needs.
    state = &D_801032F8;
    count = 0;
    // Walking the pointer alongside the counter is needed for the match.
    for (i = 0; i < PARTY_SLOT_COUNT; i++, entry++) {
        active = g_battleChars.chars[entry->unk48].characterId != PARTY_SLOT_EMPTY;
        entry->unk49 = active;
        if (active == 1) {
            entry->unk50 = 0;
            entry->unk51 = 1;
            entry->unk40 = 0;
            entry->unk42 = 0;
            entry->unk3C = 0;
            entry->unk3D = 0;
            entry->unk3E = 0;
            entry->unk42 = 0; // the asm stores this field twice
            func_800D30B8(entry, count);
            entry->unk3F = count;
            count++;
        }
    }
    state->unkA = count;
}
