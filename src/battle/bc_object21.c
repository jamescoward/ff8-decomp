#include "common.h"
#include "battle.h"
#include "kernel.h"
#include "game.h"
#include "gamestate.h"
#include "battle/bc_object1.h"
#include "battle/bc_object2.h"
#include "battle/bc_object4.h"
#include "battle/bc_object9.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object16.h"
#include "battle/bc_object17.h"
#include "battle/bc_object18.h"
#include "battle/bc_object20.h"
#include "battle/bc_object21.h"
#include "psxsdk/libapi.h"
#include "psxsdk/libetc.h"
#include "peripherals/gamepad.h"
#include "peripherals/button_remap.h"
#include "peripherals/vibration.h"
#include "snd_sfx.h"
#include "ui/icon.h"
#include "ui/text.h"
#include "ui/window.h"
#include "numstr.h"
#include "ui/display.h"
#include "battle_results/number.h"

extern u8 D_80103180[];
extern u8 D_80103182[];
extern volatile u8 D_80103183[];
extern u8 D_80103184[];
extern volatile u8 D_80103188;
extern u8 D_800ECA8C[];
extern u16 D_80103230;
extern u8 D_80103340[];
extern s16 D_801031A0;
extern s16 D_80103198[];
extern u8 D_801031B0[];
extern u8 D_80103190[];
extern u8 D_80103191[];
void func_800DE0C0(void);
TSPRT *func_800DE6FC(u32 *arg0, TSPRT *arg1);
TSPRT *func_800DF4E4(u32 *arg0, TSPRT *arg1);
void func_800DF718(void);
void func_800DF9A4(void);
TSPRT *func_800DFCD0(u32 *arg0, TSPRT *arg1);
POLY_FT4 *func_800DE410(u32 *arg0, POLY_FT4 *arg1, s32 arg2, s32 arg3);
TSPRT *func_800E0084(u32 *arg0, TSPRT *arg1, void *arg2, s32 arg3);

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ u8 unk8;
    /** 0x09 */ s8 unk9;
    /** 0x0A */ u8 unkA;
    /** 0x0B */ u8 unkB;
    /** 0x0C */ u8 unkC;
    /** 0x0D */ s8 unkD;
    /** 0x0E */ u8 unkE[3];
} D_80103568_Struct;

#define D_80103568_UNKA_FLAG_1 0x1

extern D_80103568_Struct D_80103568;

typedef struct {
    /** 0x00 */ u8 pad00[0x64];
    /** 0x64 */ u8 unk64[4];
    /** 0x68 */ u8 pad68[4];
} func_800DF718_work;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 pad04[0x13];
    /** 0x17 */ u8 unk17;
} func_800DEAA4_work;

typedef struct {
    /** 0x00 */ u8 pad00[0x1E];
    /** 0x1E */ u16 unk1E;
} func_800DEAA4_scratch;

#define FUNC_800DEAA4_FLAG_1E_800 0x800

#define FUNC_800DF16C_FLAG_14_8000 0x8000
#define FUNC_800DF16C_FLAG_14_4000 0x4000
#define FUNC_800DF16C_FLAG_14_2000 0x2000
#define FUNC_800DF16C_FLAG_14_1000 0x1000
#define FUNC_800DF16C_FLAG_14_40 0x40
#define FUNC_800DF16C_FLAG_14_10 0x10
#define FUNC_800DF16C_FLAG_1E_1 0x1
#define FUNC_800DF16C_FLAG_1E_4 0x4
#define FUNC_800DF16C_FLAG_1C_8000000 0x08000000
#define FUNC_800DF16C_FLAG_1C_400000 0x00400000

typedef struct {
    /** 0x00 */ u8 pad00[0x14];
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u8 pad16[6];
    /** 0x1C */ union {
        /** 0x0 */ u32 word;
        struct {
            /** 0x0 */ u8 pad0[2];
            /** 0x2 */ u16 unk1E;
        } half;
    } unk1C;
} func_800DF16C_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x34];
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
} func_800E0084_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x34];
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
    /** 0x38 */ u8 pad38[0xC];
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
} func_800E01C8_scratch;

#define FUNC_800DEB4C_FLAG_2C_2 0x2

typedef struct {
    /** 0x00 */ u8 pad00[0x28];
    /** 0x28 */ u8 unk28;
    /** 0x29 */ u8 pad29;
    /** 0x2A */ u8 unk2A;
    /** 0x2B */ u8 pad2B;
    /** 0x2C */ u8 unk2C;
    /** 0x2D */ u8 pad2D[7];
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ s16 unk3A;
    /** 0x3C */ u8 pad3C[8];
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
} func_800DEB4C_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x23];
    /** 0x23 */ u8 unk23;
    /** 0x24 */ u8 pad24[0x10];
    /** 0x34 */ RECT unk34;
} func_800DEC6C_scratch;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2[16];
    /** 0x22 */ s16 unk22[16];
    /** 0x42 */ s16 unk42;
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
    /** 0x48 */ s16 unk48;
    /** 0x4A */ s16 unk4A;
    /** 0x4C */ s16 unk4C;
    /** 0x4E */ s16 unk4E;
    /** 0x50 */ s16 unk50;
    /** 0x52 */ u8 unk52;
    /** 0x53 */ u8 unk53;
    /** 0x54 */ u8 unk54;
    /** 0x55 */ u8 unk55;
    /** 0x56 */ u8 unk56;
    /** 0x57 */ u8 unk57;
    /** 0x58 */ s16 unk58;
    /** 0x5A */ u8 pad5A[2];
    /** 0x5C */ u32 unk5C[32];
} func_800DD28C_work;

typedef struct {
    /** 0x00 */ u8 pad00[0x23];
    /** 0x23 */ u8 unk23;
    /** 0x24 */ u8 pad24[0x10];
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ s16 unk3A;
    /** 0x3C */ u8 pad3C[8];
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
} func_800DD86C_scratch;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 drawMode;
    /** 0x08 */ union {
        u32 word;
        struct {
            u8 pad[3];
            /** 0x0B */ u8 unkB;
        } byte;
    } unk8;
    /** 0x0C */ s16 x0, y0;
    /** 0x10 */ s16 w, h;
} func_800DD86C_tile;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 drawMode;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ s16 x0, y0;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ s16 x1, y1;
    /** 0x18 */ u32 unk18;
    /** 0x1C */ s16 x2, y2;
    /** 0x20 */ u32 unk20;
    /** 0x24 */ s16 x3, y3;
} func_800DD86C_poly;

typedef struct {
    /** 0x00 */ u8 pad00[0x1E];
    /** 0x1E */ u16 unk1E;
    /** 0x20 */ u8 pad20;
    /** 0x21 */ u8 unk21;
    /** 0x22 */ u8 pad22[9];
    /** 0x2B */ u8 unk2B;
    /** 0x2C */ u8 pad2C;
    /** 0x2D */ u8 unk2D;
} func_800DD28C_scratch;

#define FUNC_800DD28C_FLAG_8 0x8
#define FUNC_800DD28C_FLAG_1E_800 0x800
#define FUNC_800DD28C_FLAG_1E_1000 0x1000

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2[32];
    /** 0x42 */ s16 unk42;
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
    /** 0x48 */ u8 pad48[0xE];
    /** 0x56 */ u8 unk56;
    /** 0x57 */ u8 unk57;
    /** 0x58 */ s16 unk58;
} func_800DDCC8_work;

#define FUNC_800DDF98_UNK4_COUNT 8

typedef struct {
    /** 0x00 */ u8 pad00[0x14];
    /** 0x14 */ u16 unk14;
} func_800DDF98_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[4];
    /** 0x04 */ u16 unk4[FUNC_800DDF98_UNK4_COUNT];
    /** 0x14 */ u8 pad14[4];
    /** 0x18 */ u8 unk18;
} func_800DDF98_arg0;

#define FUNC_800DE004_UNK1A_COUNT 3
#define FUNC_800DE004_UNK1A_FLAG_40 0x40
#define FUNC_800DE004_UNK1A_FLAG_80 0x80
#define FUNC_800DE004_UNK4_COUNT 8
#define FUNC_800DE004_BUTTON_COUNT 5
#define FUNC_800DE004_UNK20_UNK7 7
#define FUNC_800DE004_UNK20_UNK80 0x80

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ u16 unk4[FUNC_800DE004_UNK4_COUNT];
    /** 0x14 */ s16 unk14;
    /** 0x16 */ u8 unk16;
    /** 0x17 */ u8 pad17;
    /** 0x18 */ u8 unk18;
    /** 0x19 */ u8 unk19;
    /** 0x1A */ u8 unk1A[FUNC_800DE004_UNK1A_COUNT];
    /** 0x1D */ u8 unk1D[FUNC_800DE004_UNK1A_COUNT];
    /** 0x20 */ u8 unk20[FUNC_800DE004_UNK1A_COUNT][FUNC_800DE004_BUTTON_COUNT];
    /** 0x2F */ u8 unk2F;
    /** 0x30 */ u8 unk30;
} func_800DE004_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0x1E];
    /** 0x1E */ u16 unk1E;
    /** 0x20 */ u8 pad20;
    /** 0x21 */ u8 unk21;
} func_800DE0C0_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x34];
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
} func_800DFF80_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x21];
    /** 0x21 */ u8 unk21;
    /** 0x22 */ u8 pad22[8];
    /** 0x2A */ u8 unk2A;
    /** 0x2B */ u8 pad2B[4];
    /** 0x2F */ u8 unk2F;
    /** 0x30 */ s16 unk30;
    /** 0x32 */ s16 unk32;
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ s16 unk3A;
} func_800E0214_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x23];
    /** 0x23 */ u8 unk23;
    /** 0x24 */ u8 pad24[0x10];
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ s16 unk3A;
    /** 0x3C */ u8 pad3C[8];
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
} func_800DE6FC_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x1E];
    /** 0x1E */ u16 unk1E;
    /** 0x20 */ u8 pad20[0x24];
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
} func_800DFCD0_scratch;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u8 pad04[0x28];
    /** 0x2C */ u8 unk2C;
    /** 0x2D */ u8 pad2D[0x17];
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
} func_800DE550_scratch;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u8 pad04[0x40];
    /** 0x44 */ u16 unk44;
} func_800DE410_scratch;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u8 pad10[0x13];
    /** 0x23 */ u8 unk23;
    /** 0x24 */ u8 pad24[4];
    /** 0x28 */ u8 unk28;
    /** 0x29 */ u8 unk29;
    /** 0x2A */ u8 pad2A[5];
    /** 0x2F */ u8 unk2F;
    /** 0x30 */ u16 unk30;
    /** 0x32 */ s16 unk32;
    /** 0x34 */ RECT unk34;
    /** 0x3C */ RECT unk3C;
} func_800DED4C_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x1E];
    /** 0x1E */ u16 unk1E;
    /** 0x20 */ u8 pad20;
    /** 0x21 */ u8 unk21;
} func_800DF9A4_scratch;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u8 pad04[0x1F];
    /** 0x23 */ u8 unk23;
    /** 0x24 */ u8 pad24[0x10];
    /** 0x34 */ RECT unk34;
    /** 0x3C */ RECT unk3C;
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
} func_800DF310_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x23];
    /** 0x23 */ u8 unk23;
    /** 0x24 */ u8 pad24[0x10];
    /** 0x34 */ RECT unk34;
} func_800DF4E4_scratch;

static void func_800DDF98(func_800DDF98_arg0 *arg0);
static TILE *func_800DD80C(u32 *arg0, TILE *arg1, u16 *arg2);
static s32 func_800DE004(func_800DE004_arg0 *arg0);
void func_800DE8EC(func_800DE004_arg0 *arg0, s32 arg1);
static TSPRT *func_800DE550(u32 *arg0, u32 *arg1, TSPRT *arg2, s32 arg3);
static void func_800E0458(void);
// Kept external because the asm definition is not visible to the C compiler; a static declaration warns.
TSPRT *func_800E0214(u32 *arg0, TSPRT *arg1);

/**
 * @brief Store a0 into indexed array and increment the index, inside a critical section.
 *
 * Stores the parameter as a byte into D_80103184 at the index given by
 * D_80103188, then increments the index.
 *
 * @param a0 Byte value to store in the array.
 */
void func_800DD1B0(s32 a0) {
    EnterCriticalSection();
    D_80103184[D_80103188] = a0;
    D_80103188++;
    ExitCriticalSection();
}

/** @brief Clear D_80103188 inside a critical section. */
void func_800DD208(void) {
    EnterCriticalSection();
    D_80103188 = 0;
    ExitCriticalSection();
}

/**
 * @brief Check if D_80103182 is nonzero, but only if D_80103180 is nonzero.
 *
 * @return 1 if both D_80103180 and D_80103182 are nonzero, 0 otherwise.
 */
s32 func_800DD238(void) {
    s32 result = 0;
    if (*(u8 *)D_80103180 != 0) {
        result = *(u8 *)D_80103182 != 0;
    }
    return result;
}

/**
 * @brief Return the byte value at D_80103182.
 *
 * @return Current value of D_80103182 (unsigned byte).
 */
s32 func_800DD264(void) {
    return *(u8 *)D_80103182;
}

/**
 * @brief Store a byte value to D_80103180.
 *
 * @param a0 Value to store (low byte).
 */
void func_800DD274(s32 a0) {
    *(u8 *)D_80103180 = (u8)a0;
}

/**
 * @brief Store a byte value to D_80103182.
 *
 * @param a0 Value to store (low byte).
 */
void func_800DD280(s32 a0) {
    *(u8 *)D_80103182 = (u8)a0;
}

#ifdef NON_MATCHING
void func_800DD28C(void) {
    func_800DD28C_work *work;
    func_800DD28C_scratch *spad;
    s16 state;
    s32 done;
    s32 posSum;
    s32 buttons;
    s32 diff;
    s32 value;
    s32 result;

    work = (func_800DD28C_work *)D_80103340;
    spad = (func_800DD28C_scratch *)getScratchAddr(0xE4);
    D_80103180[1] = 0;
    work->unk55++;
    posSum = work->unk48 + work->unk4A;
    buttons = func_800CFF7C(0);
    if (work->unk56 != 0) {
        work->unk56--;
    }
    if (work->unk44 == work->unk42) {
        if (work->unk58 > 0) {
            work->unk58 -= 682;
        }
        if (work->unk58 < 0) {
            work->unk58 = 0;
        }
    }

    done = 0;
    state = work->unk0;
    while (!done) {
        switch (state) {
        case 0:
            work->unk0 = 1;
            done = 1;
            break;
        case 1:
            if (spad->unk21 == 0) {
                done = 1;
                break;
            }
            work->unk54 = 1;
            state = 2;
            break;
        case 2:
        case 3:
            work->unk4C = 0;
            work->unk0 = 4;
            state = 4;
            break;
        case 4:
            if (work->unk2[work->unk44] < posSum) {
                state = 5;
                break;
            }
            if ((buttons & FUNC_800DD28C_FLAG_8) != 0 && work->unk4C == 0) {
                work->unk4C = 1;
            }
            state = 7;
            break;
        case 5:
            work->unk0 = 6;
            state = 6;
            break;
        case 6:
            D_80103180[1] = 1;
            diff = posSum - work->unk2[work->unk44];
            work->unk4E = diff;
            if (g_gameState.mainData.fieldD20 & FIELD_D20_FLAG_1) {
                if (diff == 25) {
                    result = func_800CEBF8();
                    D_800E3F52 = 1;
                    if (result < 8193) {
                        work->unk4C = 1;
                        func_800DD1B0(2);
                    } else {
                        work->unk4C = diff;
                        func_800DD1B0(3);
                        work->unk22[work->unk44] = 1;
                    }
                }
            } else if ((buttons & FUNC_800DD28C_FLAG_8) != 0) {
                if (work->unk4C == 0) {
                    value = diff + 5;
                    if (func_8009FDD4(value) != 0) {
                        work->unk4C = value;
                        func_800DD1B0(3);
                        work->unk56 = 31;
                        D_800E3F52 = 1;
                        work->unk22[work->unk44] = 1;
                    } else {
                        work->unk4C = 1;
                    }
                }
            }
            if (diff < 27) {
                state = 7;
                break;
            }
            if (func_8009FDD4(work->unk4C) != 0) {
                work->unk57++;
            }
            work->unk44++;
            func_800A63C0(work->unk44, work->unk42, work->unk4C, 32);
            work->unk4C = 0;
            if (work->unk44 < work->unk42) {
                work->unk0 = 3;
            } else {
                work->unk0 = 8;
            }
            state = 7;
            break;
        case 7:
            work->unk4A++;
            if (work->unk4A >= 4) {
                work->unk4A = 3;
            }
            if (spad->unk21 != 0) {
                work->unk4A = 0;
                work->unk48 += 4;
            }
            if (work->unk48 < work->unk46 * 4) {
                done = 1;
                break;
            }
            state = 9;
            break;
        case 8:
            work->unk0 = 7;
            state = 7;
            break;
        case 9:
            work->unk50 = 24;
            work->unk0 = 10;
            state = 10;
            break;
        case 10:
            work->unk50--;
            if (work->unk50 > 0) {
                done = 1;
                break;
            }
            state = 11;
            break;
        case 11:
            if (D_80103180[0] != 0) {
                func_800D5DD8(7);
                func_800D5D84(6);
            }
            work->unk0 = 12;
            done = 1;
            break;
        case 12:
            if (spad->unk21 == 0) {
                func_800D5DD8(7);
                done = 1;
                break;
            }
            if (D_80103180[0] != 0) {
                spad->unk1E &= ~(FUNC_800DD28C_FLAG_1E_800 | FUNC_800DD28C_FLAG_1E_1000);
                spad->unk2D = work->unk52;
                spad->unk2B = work->unk53;
            }
            func_800D5C28(6, NULL, NULL, NULL);
            func_800DD280(0);
            work->unk0 = 13;
            state = 13;
            break;
        case 13:
        default:
            done = 1;
            break;
        }
    }

    if (D_80103180[0] != 0) {
        func_800D0760(0, 0, 0, -1);
    }
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object21", func_800DD28C);
#endif

static TILE *func_800DD700(u32 *arg0, TILE *arg1, u16 *arg2, u32 arg3) {
    setTile(arg1);
    // colour and code bytes go out as one word, over the code setTile wrote
    *(u32 *)&arg1->r0 = arg3;
    arg1->x0 = arg2[0];
    arg1->y0 = arg2[1];
    arg1->w = 294;
    arg1->h = 2;
    addPrimFast(arg0, arg1);
    arg1++;
    setTile(arg1);
    *(u32 *)&arg1->r0 = arg3;
    arg1->x0 = arg2[0];
    arg1->y0 = arg2[3];
    arg1->w = 294;
    arg1->h = 2;
    addPrimFast(arg0, arg1);
    arg1++;
    setTile(arg1);
    *(u32 *)&arg1->r0 = arg3;
    arg1->x0 = arg2[0];
    arg1->y0 = arg2[1] + 2;
    arg1->w = 2;
    arg1->h = 24;
    addPrimFast(arg0, arg1);
    arg1++;
    setTile(arg1);
    *(u32 *)&arg1->r0 = arg3;
    arg1->x0 = arg2[2];
    arg1->y0 = arg2[1] + 2;
    arg1->w = 2;
    arg1->h = 24;
    addPrimFast(arg0, arg1);
    return arg1 + 1;
}

static TILE *func_800DD80C(u32 *arg0, TILE *arg1, u16 *arg2) {
    setTile(arg1);
    // colour and code bytes go out as one word: black, with code 0x60
    *(u32 *)&arg1->r0 = 0x60 << 24;
    arg1->x0 = arg2[0];
    arg1->y0 = arg2[1];
    arg1->w = arg2[2];
    arg1->h = arg2[3];
    addPrimFast(arg0, arg1);
    return arg1 + 1;
}

#ifdef NON_MATCHING
TSPRT *func_800DD86C(u32 *arg0, TSPRT *arg1) {
    func_800DD28C_work *work;
    func_800DD86C_scratch *spad;
    func_800DD86C_tile *tile;
    func_800DD86C_poly *poly;
    DR_TPAGE *tpage;
    u32 *ot;
    RECT rect;
    u32 frameColour;
    u32 colourA;
    u32 colour;
    s32 x;
    s32 y;
    s32 d;
    s32 i;

    frameColour = 0x60909090;
    work = (func_800DD28C_work *)D_80103340;
    spad = (func_800DD86C_scratch *)getScratchAddr(0xE4);
    if (work->unk54 == 0) {
        return arg1;
    }
    ot = &arg0[3];
    spad->unk46 = 0;
    if (D_80103180[1] != 0 && work->unk4E + 5 >= 12) {
        frameColour = 0x6000EBD9;
        spad->unk44 = 165;
        arg1 = func_800CEDF8(ot, arg1, 160, 182);
        spad->unk46 = 256;
    }
    colour = 0;
    if (work->unk56 != 0) {
        colour = work->unk5C[work->unk56];
    }
    spad->unk44 = 37;
    arg1 = func_800CEDF8(ot, arg1, 44, 181);
    arg1 = func_800CEDF8(ot, arg1, 88, 181);
    if (colour != 0) {
        tile = (func_800DD86C_tile *)arg1;
        setlen(tile, 4);
        tile->unk8.byte.unkB = 0x60;
        tile->drawMode = _get_mode(1, 1, 0x20);
        tile->unk8.word = colour;
        tile->x0 = 45;
        tile->y0 = 181;
        tile->w = 43;
        tile->h = 24;
        addPrimFast(ot, tile);
        arg1 = (TSPRT *)(tile + 1);
    }
    arg1 = func_800CF2D0(ot, arg1);
    spad->unk46 = 0;
    y = 182;
    if (work->unk58 < 0x1000 && work->unk57 != 0) {
        if (work->unk57 == work->unk42) {
            spad->unk44 = 164;
        } else {
            spad->unk44 = work->unk57 + 166;
        }
        x = g_animCurveFadeOut[work->unk58 / 64] * 152 / 64 + 160;
        arg1 = func_800CEDF8(ot, arg1, x, y);
    }
    tpage = (DR_TPAGE *)arg1;
    setDrawTPage(tpage, 1, 0, 0);
    addPrimFast(ot, tpage);
    poly = (func_800DD86C_poly *)(tpage + 1);
    for (i = 0; i < work->unk42; i++) {
        d = work->unk2[i] - (work->unk48 + work->unk4A - 16);
        x = d * 4 + 88;
        if (d >= 8) {
            colour = 0x38BF3C4E;
            colourA = 0x3A3F141A;
        } else {
            colour = 0x3800B0A2;
            colourA = 0x3A003A36;
        }
        if (x < -127 || x > 319 || work->unk22[i] != 0) {
            continue;
        }
        setlen(poly, 9);
        poly->drawMode = _get_mode(1, 1, 0x20);
        poly->unk8 = colourA;
        poly->unk18 = colourA;
        poly->unk10 = 0;
        poly->unk20 = 0;
        poly->x0 = x;
        poly->x2 = x;
        poly->x1 = x + 4;
        poly->x3 = x + 4;
        poly->y0 = y;
        poly->y1 = y;
        poly->y2 = y + 22;
        poly->y3 = y + 22;
        addPrimFast(ot, poly);
        poly++;
        setlen(poly, 9);
        poly->drawMode = _get_mode(1, 1, 0x20);
        poly->unk8 = colour;
        poly->unk18 = colour;
        poly->unk10 = 0;
        poly->unk20 = 0;
        poly->x0 = x;
        poly->x2 = x;
        poly->x1 = x + 64;
        poly->x3 = x + 64;
        poly->y0 = y;
        poly->y1 = y;
        poly->y2 = y + 22;
        poly->y3 = y + 22;
        addPrimFast(ot, poly);
        poly++;
    }
    rect.x = 16;
    rect.y = 181;
    rect.w = 288;
    rect.h = 24;
    arg1 = (TSPRT *)func_800CEFA0(ot, (DR_AREA *)poly, &rect);
    rect.x = 13;
    rect.y = 179;
    rect.w = 305;
    rect.h = 205;
    arg1 = (TSPRT *)func_800DD700(ot, (TILE *)arg1, (u16 *)&rect, frameColour);
    rect.x = 15;
    rect.y = 181;
    rect.w = 290;
    rect.h = 24;
    arg1 = (TSPRT *)func_800DD80C(ot, (TILE *)arg1, (u16 *)&rect);
    spad->unk34 = 8;
    spad->unk36 = 171;
    spad->unk38 = 304;
    spad->unk3A = 41;
    spad->unk23 = 0;
    return func_800CF1C0(ot, arg1, 0x1000, 78);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object21", func_800DD86C);
#endif

void func_800DDCC8(u8 *arg0) {
    func_800DDCC8_work *work = (func_800DDCC8_work *)D_80103340;
    s16 count;
    s32 i;
    s32 total;
    s32 pos;
    s32 first;
    s32 v;
    s16 *p;

    p = work->unk2;
    pos = 0;
    total = 0;
    work->unk44 = 0;
    count = *arg0++;
    first = 1;
    work->unk42 = count;
    /**
     * The countdown, the first flag and the pointer walks are all needed for
     * the match. Indexed or ascending forms compile to a different loop.
     */
    for (i = count; i >= 0; i--) {
        v = *arg0++;
        if (first) {
            v += 2;
            first = 0;
        }
        if (i == 0 && v > 10) {
            v = 10;
        }
        pos += v;
        *p++ = pos * 4 - 27;
        total += v;
    }
    work->unk46 = total;
    // An indexed loop here is reversed by the compiler and stores in the wrong order.
    p = &work->unk2[16];
    for (i = 0; i < 16; i++) {
        *p++ = 0;
    }
    work->unk56 = 0;
    work->unk57 = 0;
    work->unk58 = 0x1000;
}

#ifdef NON_MATCHING
void func_800DDD70(s32 arg0) {
    func_800DD28C_work *work;
    func_800DD28C_scratch *spad;
    u8 *savedGp;
    u8 *usedGp;
    s32 grey;
    s32 i;

    work = (func_800DD28C_work *)D_80103340;
    work->unk48 = 0;
    work->unk4A = 0;
    D_80103188 = 0;
    if (g_gameState.mainData.fieldD20 & (FIELD_D20_FLAG_1 | FIELD_D20_FLAG_8000)) {
        arg0 = 0;
    }
    func_800DD274(arg0);
    work->unk0 = 0;
    func_800DD280(1);
    EnterCriticalSection();
    spad = (func_800DD28C_scratch *)getScratchAddr(0xE4);
    GP_SAVE_SET(savedGp, spad);
    if (arg0 != 0) {
        for (i = 0; i < 32; i++) {
            grey = i * 7;
            work->unk5C[i] = grey | (grey << 16 | (grey << 8 | 0x62 << 24)); // code 0x62 in the top byte
        }
        work->unk52 = spad->unk2D;
        work->unk53 = spad->unk2B;
        work->unk54 = 0;
        spad->unk2D = 6;
        spad->unk2B = -2;
        spad->unk1E |= FUNC_800DD28C_FLAG_1E_800 | FUNC_800DD28C_FLAG_1E_1000;
        func_800D5C28(6, func_800DD28C, func_800DD86C, NULL);
        func_800D5D08(6, 3);
    } else {
        spad->unk1E &= ~(FUNC_800DD28C_FLAG_1E_800 | FUNC_800DD28C_FLAG_1E_1000);
        func_800D5C28(6, func_800DD28C, NULL, NULL);
    }
    ExitCriticalSection();
    func_800DD28C();
    GP_RESTORE_RET(savedGp, usedGp);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object21", func_800DDD70);
#endif

void func_800DDEE0(void) {
    s32 n;
    s32 v;

    EnterCriticalSection();
    n = D_80103188;
    if (n != 0) {
        while (n > 0) {
            v = D_80103183[n];
            n--;
            startVibration(D_800ECA8C, v, 0xFF);
            func_800DD208();
        }
    }
    ExitCriticalSection();
}

/**
 * @brief Reset status: clear D_80103182 and D_80103180.
 *
 * Calls func_800DD280(0) to clear D_80103182, then directly clears D_80103180.
 */
void func_800DDF6C(void) {
    func_800DD280(0);
    *(u8 *)D_80103180 = 0;
}

/**
 * @brief Return constant 0x20 (32).
 *
 * @return Always 0x20.
 */
s32 func_800DDF90(void) {
    return 0x20;
}

#ifdef NON_MATCHING
static void func_800DDF98(func_800DDF98_arg0 *arg0) {
    func_800DDF98_scratch *spad;
    s32 pressed;
    u16 buttonBits;
    u8 index;

    spad = (func_800DDF98_scratch *)getScratchAddr(0xE4);
    pressed = GetNewlyPressedButtons(0, 0);
    buttonBits = (spad->unk14 & 0xF000) | (pressed & 0xFF);
    if (buttonBits != 0) {
        index = (arg0->unk18 + 1u) % FUNC_800DDF98_UNK4_COUNT; // the unsigned 1 keeps the wrap a mask
        arg0->unk4[index] = buttonBits;
        arg0->unk18 = index;
        sendSpuCommand(2);
    }
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object21", func_800DDF98);
#endif

static s32 func_800DE004(func_800DE004_arg0 *arg0) {
    DuelEntry *duel;
    DuelEntry *duels;
    u16 *inputs;
    u16 *buttons;
    s32 index;
    s32 count;
    s32 i;
    u16 button;
    s32 result;

    duels = g_kernel.duel;
    inputs = arg0->unk4;
    result = -1;
    for (i = 0; i < FUNC_800DE004_UNK1A_COUNT; i++) {
        duel = &duels[arg0->unk1A[i] & ~(FUNC_800DE004_UNK1A_FLAG_40 | FUNC_800DE004_UNK1A_FLAG_80)];
        count = FUNC_800DE004_BUTTON_COUNT;
        // Indexing duel->buttons by count doesn't match; the original walks a pointer backwards.
        buttons = &duel->buttons[FUNC_800DE004_BUTTON_COUNT - 1];
        while (*buttons == DUEL_BUTTON_UNK_FFFF) {
            buttons--;
            count--;
        }
        index = arg0->unk18;
        while (count > 0) {
            // Loading and masking in a single statement doesn't match; the button needs both steps.
            button = *buttons;
            button &= ~(DUEL_BUTTON_FLAG_100 | DUEL_BUTTON_FLAG_200 | DUEL_BUTTON_FLAG_400 | DUEL_BUTTON_FLAG_800);
            if (inputs[index] != button) {
                break;
            }
            index = (index - 1) & (FUNC_800DE004_UNK4_COUNT - 1);
            count--;
            buttons--;
        }
        if (count == 0) {
            result = i;
            break;
        }
    }
    return result;
}

#ifdef NON_MATCHING
void func_800DE0C0(void) {
    func_800DE004_arg0 *work;
    func_800DE0C0_scratch *spad;
    u8 candidates[8];
    s32 result;
    s32 count;
    s32 i;
    s32 flagged;
    u8 state;
    u8 sequence;

    spad = (func_800DE0C0_scratch *)getScratchAddr(0xE4);
    work = (func_800DE004_arg0 *)D_80103340;
    result = -1;
    if (spad->unk21 != 0) {
        work->unk2F = 4;
    } else if (work->unk2F != 0) {
        work->unk2F--;
    }
    state = work->unk19;
    while (1) {
        switch (state) {
        case 0:
            if (spad->unk21 != 0) {
                work->unk19 = 1;
            }
            return;
        case 1:
            work->unk2 = 0x400;
            work->unk19 = 2;
            return;
        case 2:
            work->unk2 += 0x400;
            if (work->unk2 >= 0x1000) {
                work->unk2 = 0x1000;
                work->unk19 = 3;
            }
            return;
        case 3:
            work->unk14 = 0x78;
            work->unk19 = 4;
            // fallthrough
        case 4:
            if (work->unk2F != 0) {
                work->unk0--;
                if (work->unk0 <= 0) {
                    state = 7;
                    continue;
                }
                work->unk14--;
            }
            if (work->unk14 == 0x1E) {
                if (g_gameState.mainData.fieldD20 & FIELD_D20_FLAG_2) {
                    state = 5;
                    continue;
                }
                func_800DDF98((func_800DDF98_arg0 *)work);
                result = func_800DE004(work);
            } else {
                result = -1;
                if (!(g_gameState.mainData.fieldD20 & FIELD_D20_FLAG_2)) {
                    func_800DDF98((func_800DDF98_arg0 *)work);
                    result = func_800DE004(work);
                }
            }
            if (result < 0) {
                return;
            }
            state = 6;
            continue;
        case 5:
            count = 0;
            for (i = 0; i < FUNC_800DE004_UNK1A_COUNT; i++) {
                if (!(work->unk1A[i] & FUNC_800DE004_UNK1A_FLAG_80)) {
                    candidates[count] = i;
                    count++;
                }
            }
            result = 0;
            if (count != 0) {
                result = func_800CEBF8() / (0x8000 / count);
                result = candidates[result];
            }
            sendSpuCommand(4);
            flagged = work->unk1A[result] & FUNC_800DE004_UNK1A_FLAG_40;
            sequence = work->unk1D[result];
            func_800A6574(sequence);
            if (flagged != 0) {
                state = 10;
            } else {
                state = 8;
            }
            continue;
        case 6:
            sendSpuCommand(4);
            if (result == 0xFF) {
                sequence = 0xFF;
                flagged = 1;
            } else {
                flagged = work->unk1A[result] & FUNC_800DE004_UNK1A_FLAG_40;
                sequence = work->unk1D[result];
            }
            func_800A6574(sequence);
            if (flagged != 0) {
                state = 10;
            } else {
                state = 8;
            }
            continue;
        case 7:
            sendSpuCommand(5);
            func_800A6574(0xFF);
            state = 10;
            continue;
        case 8:
            work->unk2 = 0;
            work->unk19 = 9;
            return;
        case 10:
            work->unk19 = 0xB;
            func_800D5DD8(7);
            func_800D5D84(6);
            return;
        case 11:
            work->unk2 = 0;
            if (spad->unk21 != 0) {
                work->unk14 = 0x18;
                work->unk19 = 0xC;
            }
            return;
        case 12:
            work->unk14--;
            if (work->unk14 < 0 && spad->unk21 != 0) {
                spad->unk1E &= ~FUNC_800DEAA4_FLAG_1E_800;
                func_800D5C28(6, NULL, NULL, NULL);
                func_800DD274(0);
                func_800DD280(0);
            }
            return;
        default:
            return;
        }
    }
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object21", func_800DE0C0);
#endif

#ifdef NON_MATCHING
POLY_FT4 *func_800DE410(u32 *arg0, POLY_FT4 *arg1, s32 arg2, s32 arg3) {
    func_800DE410_scratch *spad;
    IconTable *table;
    IconCell *cell;
    POLY_FT4 *p;
    u32 descriptor;
    u32 texInfo;
    u32 metrics;
    u32 colour;
    u32 val;
    s32 count;
    s32 i;
    s32 u;
    s32 v;
    s32 w;
    s32 h;
    s32 x;
    s32 y;

    spad = (func_800DE410_scratch *)getScratchAddr(0xE4);
    table = &g_iconTable;
    colour = spad->unk0 & 0xFFFFFF;
    descriptor = table->descriptors[spad->unk44];
    count = descriptor >> 16;
    cell = (IconCell *)((u8 *)table + (descriptor & 0xFFFF));
    p = arg1;
    for (i = 0; i < count; i++) {
        texInfo = cell->texInfo;
        val = (texInfo & ICON_UVCLUT_MASK) + (getClut(ICON_CLUT_X, ICON_CLUT_Y) << 16);
        u = val & 0xFF;
        v = (val >> 8) & 0xFF;
        setPolyFT4(p);
        setIconRGBC(p, colour | 0x2C000000);
        setIconUVClut(p, val);
        setTPage(p, 0, 0, ICON_TPAGE_X, ICON_TPAGE_Y);
        metrics = cell->metrics;
        w = metrics & 0xFF;
        h = (metrics >> 16) & 0xFF;
        x = arg2 + (s8)(metrics >> 8);
        y = arg3 + (s8)(metrics >> 24);
        setXY4(p, x, y, x + w * 2 - 1, y, x, y + h * 2, x + w * 2 - 1, y + h * 2);
        p->u1 = u + w;
        p->v1 = v;
        p->u2 = u;
        p->v2 = v + h;
        p->u3 = u + w;
        p->v3 = v + h;
        addPrimFast(arg0, p);
        cell++;
        p++;
    }
    return p;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object21", func_800DE410);
#endif

#ifdef NON_MATCHING
static TSPRT *func_800DE550(u32 *arg0, u32 *arg1, TSPRT *arg2, s32 arg3) {
    func_800DE550_scratch *spad;
    void *prim;
    s32 firstValue;
    s32 secondValue;
    s32 remainder;
    u8 buf[8];

    spad = (func_800DE550_scratch *)getScratchAddr(0xE4);
    spad->unk46 = 0;
    spad->unk44 = 0x6F;
    prim = func_800CEDF8(arg0, arg2, 0xFF, 0xAF);
    firstValue = arg3 / 60;
    remainder = arg3 % 60;
    secondValue = remainder * 100 / 60;
    if (firstValue < 3 && (spad->unk2C & 1) != 0) {
        spad->unk0 = 0x64404040;
    }
    intToDecStringShort(firstValue, buf, 0x38);
    spad->unk46 = 0;
    spad->unk44 = buf[3];
    prim = func_800DE410(arg0, prim, 0x103, 0xBA);
    spad->unk44 = buf[4];
    prim = func_800DE410(arg0, prim, 0x113, 0xBA);
    intToDecStringShort(secondValue, buf, 0x38);
    spad->unk44 = buf[3];
    prim = func_800CEDF8(arg0, prim, 0x124, 0xC4);
    spad->unk44 = buf[4];
    prim = func_800CEDF8(arg0, prim, 0x12C, 0xC4);
    spad->unk46 = 0;
    prim = func_800CF4F4(arg1, prim, 0x24, 0x3C);
    spad->unk0 = 0x64808080;
    return prim;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object21", func_800DE550);
#endif

#ifdef NON_MATCHING
TSPRT *func_800DE6FC(u32 *arg0, TSPRT *arg1) {
    func_800DE6FC_scratch *spad;
    func_800DE004_arg0 *work;
    u32 *ot;
    u8 *name;
    TSPRT *prim;
    s32 colour;
    s32 nameColour;
    s32 i;
    s32 j;
    u8 c;
    u8 b;

    ot = &arg0[3];
    work = (func_800DE004_arg0 *)D_80103340;
    spad = (func_800DE6FC_scratch *)getScratchAddr(0xE4);
    prim = func_800CF2D0(ot, arg1);
    if (work->unk2 != 0) {
        colour = 171;
        for (i = 0; i < 3; i++) {
            c = work->unk1A[i];
            if (c & FUNC_800DE004_UNK1A_FLAG_80) {
                continue;
            }
            name = getDuelName(c & 0x3F);
            nameColour = 7;
            if (c & FUNC_800DE004_UNK1A_FLAG_40) {
                nameColour = 15;
            }
            prim = drawDecodedText((P_TAG *)ot, prim, 17, colour, name, nameColour);
            spad->unk46 = 0;
            for (j = 0; j < 5; j++) {
                b = work->unk20[i][j];
                spad->unk44 = b;
                prim = func_800CEDF8(ot, prim, 131 + j * 24, colour);
                if (work->unk20[i][j] != 7 && j > 0) {
                    spad->unk44 = 55;
                    prim = func_800CEDF8(ot, prim, 131 + j * 24 - 8, colour);
                }
            }
            colour += 13;
        }
        spad->unk34 = 12;
        spad->unk36 = 164;
        spad->unk38 = 242;
        spad->unk3A = 52;
        spad->unk23 = 0;
        prim = func_800CF1C0(ot, prim, work->unk2, 78);
    }
    return func_800DE550(ot, arg0, prim, work->unk0);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object21", func_800DE6FC);
#endif

static inline s32 func_800DE8EC_unk(s32 arg0, s32 arg1) {
    s32 mask;
    s32 i;

    for (i = 0; i < 32; i++) {
        mask = 1 << i;
        if (arg0 & mask) {
            if (arg1 == 0) {
                return i;
            }
            arg1--;
        }
    }
    return 0;
}

void func_800DE8EC(func_800DE004_arg0 *arg0, s32 arg1) {
    DuelEntry *duels;
    DuelSequence *sequences;
    u8 *nextSequence;
    u16 *buttons;
    s32 learned;
    s32 next;
    s32 id;
    u16 flag;
    s32 button;
    s32 value;
    s32 i;
    s32 j;

    learned = g_gameState.mainData.limitBreaks.zellLimits;
    duels = g_kernel.duel;
    sequences = g_kernel.duelParams;
    nextSequence = sequences[arg1].nextSequence;
    for (i = 0; i < FUNC_800DE004_UNK1A_COUNT; i++) {
        next = *nextSequence++;
        id = sequences[next].startMove;
        arg0->unk1D[i] = next;
        buttons = duels[id].buttons;
        flag = *buttons & DUEL_BUTTON_FLAG_100;
        for (j = 0; j < FUNC_800DE004_BUTTON_COUNT; j++) {
            button = *buttons++;
            if (button != DUEL_BUTTON_UNK_FFFF) {
                arg0->unk20[i][j] = func_800DE8EC_unk(button & 0xF0FF, 0) - FUNC_800DE004_UNK20_UNK80;
            } else {
                arg0->unk20[i][j] = FUNC_800DE004_UNK20_UNK7;
            }
        }
        value = id;
        if (flag) {
            value |= FUNC_800DE004_UNK1A_FLAG_40;
        }
        if (!((learned >> id) & 1)) {
            value |= FUNC_800DE004_UNK1A_FLAG_80;
        }
        arg0->unk1A[i] = value;
    }
    arg0->unk18 = 0;
    for (i = 0; i < FUNC_800DE004_UNK4_COUNT; i++) {
        arg0->unk4[i] = 0;
    }
    arg0->unk19 = 0;
    arg0->unk16 = arg1;
    arg0->unk30 = 1;
}

/**
 * @brief Process entity data inside a critical section.
 *
 * Calls func_800DE8EC with D_80103340 and the entity parameter.
 *
 * @param a0 Entity parameter passed to func_800DE8EC.
 */
void func_800DEA58(s32 a0) {
    func_800DE004_arg0 *base = (func_800DE004_arg0 *)D_80103340;
    EnterCriticalSection();
    func_800DE8EC(base, a0);
    ExitCriticalSection();
}

void func_800DEAA4(s32 arg0, s32 arg1) {
    func_800DEAA4_work *work = (func_800DEAA4_work *)D_80103340;
    func_800DEAA4_scratch *spad;

    func_800DE8EC((func_800DE004_arg0 *)D_80103340, arg0);
    work->unk0 = arg1 * 4;
    spad = (func_800DEAA4_scratch *)getScratchAddr(0xE4);
    spad->unk1E |= FUNC_800DEAA4_FLAG_1E_800;
    func_800DD274(1);
    func_800DD280(1);
    work->unk17 = 0;
    work->unk2 = 0;
    func_800D5C28(6, func_800DE0C0, func_800DE6FC, NULL);
    func_800D5D08(6, 3);
}

#ifdef NON_MATCHING
TSPRT *func_800DEB4C(void *arg0, TSPRT *arg1, s32 arg2) {
    func_800DEB4C_scratch *spad;
    s32 x;
    s32 y;
    s32 w;
    u8 count;

    spad = (func_800DEB4C_scratch *)getScratchAddr(0xE4);
    if (spad->unk2A < 2) {
        return arg1;
    }
    if (spad->unk2C & FUNC_800DEB4C_FLAG_2C_2) {
        spad->unk46 = 0;
    } else {
        spad->unk46 = 0x140;
    }
    spad->unk44 = 0x5C;
    y = spad->unk36 + spad->unk3A - 0xA;
    x = spad->unk34;
    count = spad->unk28;
    w = spad->unk38;
    arg1 = func_800CEDF8(arg0, arg1, x + 2, y);
    spad->unk44 = 0x5D;
    arg1 = func_800CEDF8(arg0, arg1, x + w - 9, y);
    x += arg2;
    spad->unk46 = 0;
    spad->unk44 = 0x32;
    arg1 = func_800CEDF8(arg0, arg1, x + 8, spad->unk36);
    spad->unk44 = count + 0x29;
    return func_800CEDF8(arg0, arg1, x + 0x10, spad->unk36);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object21", func_800DEB4C);
#endif

#ifdef NON_MATCHING
TSPRT *func_800DEC6C(u32 *arg0, TSPRT *arg1, s32 arg2, s32 arg3) {
    func_800DEC6C_scratch *spad;
    RECT saved;
    u8 *str;
    TSPRT *prim;

    spad = (func_800DEC6C_scratch *)getScratchAddr(0xE4);
    spad->unk23 = 8;
    saved = spad->unk34;
    spad->unk34.x = arg2;
    spad->unk34.y = 0x5D;
    spad->unk34.w = arg3;
    spad->unk34.h = 0x1E;
    str = getMenuString(0x14);
    prim = func_800CEE34(arg0, arg1, arg2 + 0xA, 0x67, str, 7);
    prim = func_800CF1C0(arg0, prim, 0x1000, 0x56);
    spad->unk34 = saved;
    return prim;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object21", func_800DEC6C);
#endif

#ifdef NON_MATCHING
TSPRT *func_800DED4C(u32 *arg0, TSPRT *arg1, void *arg2, TSPRT *(*arg3)(u32 *, TSPRT *, void *, s32), TSPRT *(*arg4)()) {
    func_800DED4C_scratch *spad;
    TSPRT *prim;
    DR_AREA *area;
    RECT rect;
    s32 sides;
    s32 shift;
    s32 alpha;
    s32 x;
    s32 left;
    s32 right;
    s32 frame;
    s32 i;
    s32 t;
    TSPRT *(*drawFn)();

    spad = (func_800DED4C_scratch *)getScratchAddr(0xE4);
    drawFn = arg4;
    prim = arg1;
    shift = 0;
    sides = 0;
    t = spad->unk32;
    alpha = spad->unk30;
    x = spad->unk34.x;
    if (alpha == 0) {
        return prim;
    }
    if (alpha < 0x1000) {
        prim = func_800CF2D0(arg0, prim);
    }
    if (t != 0) {
        area = (DR_AREA *)prim;
        setlen(area, 2);
        area->code[0] = spad->unk8;
        area->code[1] = spad->unkC;
        addPrimFast(arg0, area);
        prim = (TSPRT *)(area + 1);
        shift = spad->unk34.w - 8;
        if (t < 0) {
            shift = shift * g_animCurveFadeIn[-t / 64] / 64;
            sides = WINDOW_FRAME_LEFT;
        } else {
            shift = shift * (64 - g_animCurveFadeIn[t >> 6]) / 64;
            sides = WINDOW_FRAME_RIGHT;
        }
        right = spad->unk34.x + shift;
        left = right + 8;
        if (x + 8 < right) {
            if (t > 0) {
                frame = spad->unk28;
                spad->unk34.x = x - spad->unk34.w + shift + 8;
            } else {
                frame = spad->unk29;
            }
            frame *= 4;
            for (i = 0; i < spad->unk2F; i++) {
                prim = arg3(arg0, prim, arg2, frame);
                frame++;
            }
            spad->unk34.x = x;
            rect.x = spad->unk4 + x + 8;
            rect.y = spad->unk6;
            rect.w = right - x - 8;
            rect.h = 0xD8;
            area = (DR_AREA *)prim;
            SetDrawArea(area, &rect);
            addPrimFast(arg0, area);
            prim = (TSPRT *)(area + 1);
        }
        right = x + spad->unk34.w - 8;
        if (left < right) {
            if (t > 0) {
                frame = spad->unk29 * 4;
            } else {
                spad->unk34.x = x + shift;
                frame = spad->unk28 * 4;
            }
            for (i = 0; i < spad->unk2F; i++) {
                prim = arg3(arg0, prim, arg2, frame);
                frame++;
            }
            spad->unk34.x = x;
            rect.x = spad->unk4 + left;
            rect.y = spad->unk6;
            rect.w = right - left;
            rect.h = 0xD8;
            area = (DR_AREA *)prim;
            SetDrawArea(area, &rect);
            addPrimFast(arg0, area);
            prim = (TSPRT *)(area + 1);
        }
    } else {
        frame = spad->unk28 * 4;
        for (i = 0; i < spad->unk2F; i++) {
            prim = arg3(arg0, prim, arg2, frame);
            frame++;
        }
    }
    prim = drawFn(arg0, prim, arg2);
    if (spad->unk32 != 0) {
        spad->unk3C = spad->unk34;
        spad->unk3C.w = 8;
        spad->unk3C.x += shift;
        prim = (TSPRT *)func_8002B3A0(arg0, (DR_AREA *)prim, &spad->unk3C, spad->unk0, sides);
    }
    spad->unk23 = 8;
    return func_800CF1C0(arg0, prim, alpha, 0);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object21", func_800DED4C);
#endif

#ifdef NON_MATCHING
void func_800DF16C(void) {
    func_800DF16C_scratch *spad;
    s32 vibrationMask;
    s32 controllerSupportsVibration;
    u16 unk14;
    u16 unk1E;

    if (func_8009A2E0() == 0) {
        D_80103190[0] = 0;
        D_80103191[0] = 0;
        return;
    }
    SetVibrationIntensity(0, 0, 0);
    spad = (func_800DF16C_scratch *)getScratchAddr(0xE4);
    if (D_80103191[0] == 0) {
        func_800CEC64(7);
        if (D_80103338 != NULL) {
            if (spad->unk1C.half.unk1E & FUNC_800DF16C_FLAG_1E_4) {
                D_80103191[0] = 2;
            } else if (getTextSizeB(D_80103338) & 0xFFFF) { // width, the low half of the size
                D_80103191[0] = 1;
            } else {
                D_80103191[0] = 2;
            }
        } else {
            D_80103191[0] = 2;
        }
        RequestActuatorSetup(0);
    }
    D_80103190[0]++;
    if (func_800DD238() != 0) {
        D_80103191[0] = 2;
    } else {
        unk1E = spad->unk1C.half.unk1E;
        if ((unk1E & FUNC_800DF16C_FLAG_1E_4) || (unk1E & FUNC_800DF16C_FLAG_1E_1) ||
            (spad->unk1C.word & (FUNC_800DF16C_FLAG_1C_8000000 | FUNC_800DF16C_FLAG_1C_400000)) !=
                FUNC_800DF16C_FLAG_1C_400000) {
            D_80103191[0] = 2;
        }
    }
    unk14 = spad->unk14;
    vibrationMask = IsVibrationEnabled(0);
    controllerSupportsVibration = 1;
    if (!IsFirstGamePadConnected() || !GetActuatorCountForGamePad(0)) {
        SetVibrationEnabled(0, GAMEPAD_VIBRATION_DISABLED_MASK);
        controllerSupportsVibration = 0;
    }
    if ((unk14 & (FUNC_800DF16C_FLAG_14_8000 | FUNC_800DF16C_FLAG_14_4000 | FUNC_800DF16C_FLAG_14_2000 |
                  FUNC_800DF16C_FLAG_14_1000 | FUNC_800DF16C_FLAG_14_40 | FUNC_800DF16C_FLAG_14_10)) &&
        controllerSupportsVibration) {
        if (vibrationMask == GAMEPAD_VIBRATION_ENABLED_MASK) {
            vibrationMask = GAMEPAD_VIBRATION_DISABLED_MASK;
        } else {
            vibrationMask = GAMEPAD_VIBRATION_ENABLED_MASK;
        }
        SetVibrationEnabled(0, vibrationMask);
    }
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object21", func_800DF16C);
#endif



#ifdef NON_MATCHING
TSPRT *func_800DF310(u32 *arg0, TSPRT *arg1) {
    func_800DF310_scratch *spad;
    TSPRT *prim;
    s32 x;
    s32 y;
    s32 color;

    color = 0;
    if (D_80103191[0] == 2) {
        color = 75;
    }
    if ((D_80103190[0] >> 4) & 1) {
        color = 0;
    }
    spad = (func_800DF310_scratch *)getScratchAddr(0xE4);
    spad->unk34.x = D_80103198[0];
    spad->unk34.y = D_80103198[1];
    spad->unk34.w = D_80103198[2];
    spad->unk34.h = D_80103198[3];
    x = spad->unk34.x;
    y = spad->unk34.y;
    if (GetActuatorCountForGamePad(0) != 0) {
        spad->unk46 = 0;
    } else {
        spad->unk46 = 320;
    }
    x += 6;
    y += 3;
    if (D_80103191[0] == 2) {
        y += 3;
        spad->unk34.y -= 2;
        spad->unk34.h += 6;
    }
    spad->unk44 = 0xA0;
    prim = func_800CEDF8(arg0, arg1, x, y);
    if (IsVibrationEnabled(0) != 0) {
        spad->unk44 = 0xA1;
    } else {
        spad->unk44 = 0xA2;
    }
    prim = func_800CEDF8(arg0, prim, spad->unk34.x + 101, y);
    spad->unk3C = spad->unk34;
    spad->unk3C.w = 8;
    spad->unk3C.x = spad->unk34.x + 88;
    prim = (TSPRT *)func_8002B3A0(arg0, (DR_AREA *)prim, &spad->unk3C, spad->unk0, 2);
    spad->unk3C.w = 8;
    spad->unk3C.x = spad->unk34.x + 95;
    prim = (TSPRT *)func_8002B3A0(arg0, (DR_AREA *)prim, &spad->unk3C, spad->unk0, 1);
    spad->unk23 = 8;
    return func_800CF1C0(arg0, prim, 0x1000, color);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object21", func_800DF310);
#endif

#ifdef NON_MATCHING
TSPRT *func_800DF4E4(u32 *arg0, TSPRT *arg1) {
    func_800DF4E4_scratch *spad;
    u8 work[0x300]; // $gp points here while decodeMessage runs
    u8 *savedGp;
    u8 *workEnd;
    u32 *ot;
    TSPRT *prim;
    s32 size;
    s32 width;
    s32 height;
    s32 left;
    s32 top;

    func_800DF16C();
    ot = &arg0[2];
    if (func_8009A2E0() == 0) {
        return arg1;
    }
    GP_SAVE_SET(savedGp, work);
    decodeMessage(D_80103338, D_801031B0, -1);
    GP_RESTORE_RET(savedGp, workEnd);
    if (D_80103191[0] == 2) {
        D_80103198[1] = 100;
        return func_800DF310(ot, arg1);
    }
    size = getTextSizeB(D_801031B0);
    height = size >> 16;
    width = (size & 0xFFFF);
    width = (width + 1) / 2 * 2;
    left = (320 - width) / 2 - 1;
    if (width < 36) {
        width = 36;
    }
    top = (178 - height) / 2;
    prim = func_800CEE34(ot, arg1, left, top + 8, D_801031B0, 7);
    spad = (func_800DF4E4_scratch *)getScratchAddr(0xE4);
    spad->unk34.w = width + 16;
    spad->unk34.h = height + 14;
    spad->unk34.y = top;
    spad->unk34.x = (300 - width) / 2;
    D_80103198[1] = top + height + 22;
    spad->unk23 = 8;
    prim = func_800CF1C0(ot, prim, ONE, (D_80103190[0] >> 4) & 1 ? 0 : 85);
    return func_800DF310(ot, prim);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object21", func_800DF4E4);
#endif

/**
 * @brief Initialize display list handler and set screen parameters.
 *
 * Registers func_800DF4E4 as a handler via func_800D5C28 with size 8,
 * configures display dimensions via func_800D5D08, and sets screen
 * parameters: D_801031A0=0xC5, D_80103198=0x5F, D_8010319C=0x80,
 * D_8010319E=0x10, D_80103191=0.
 */
void func_800DF6AC(void) {
    s32 temp;

    func_800D5C28(8, NULL, func_800DF4E4, NULL);
    func_800D5D08(8, 3);
    D_801031A0 = 0xC5;
    temp = 0x80;
    D_80103198[0] = 0x5F;
    D_80103198[2] = temp;
    D_80103198[3] = 0x10;
    D_80103191[0] = 0;
}

void func_800DF718(void) {
    u16 prev;
    u16 current;
    s32 bits;
    s32 i;
    s32 j;

    current = func_800DA62C(0);
    prev = D_80103230;
    D_80103230 = current;
    bits = ((current ^ prev) & 0x78) >> 3;
    for (i = 0; i < 4; i++) {
        if ((bits >> i) & 1) {
            func_800DF718_work *p = (func_800DF718_work *)D_80103420;
            for (j = 0; j < 3; j++) {
                p->unk64[i] = 0;
                p++;
            }
        }
    }
}

/**
 * @brief Register callback func_800DF718 and clear D_80103230.
 *
 * Calls func_800D5C28 with mode=1, callback=func_800DF718, and two zero args.
 * Then clears the halfword at D_80103230.
 */
void func_800DF794(void) {
    func_800D5C28(1, func_800DF718, NULL, NULL);
    D_80103230 = 0;
}

/**
 * @brief Call three animation functions in sequence.
 *
 * Calls storeGpuPacket with a1, addPrimitive with a0, then getDisplayListHead.
 *
 * @param a0 Second animation parameter.
 * @param a1 First animation parameter.
 */
void *func_800DF7C8(s32 a0, void *a1) {
    storeGpuPacket(a1);
    addPrimitive(a0);
    return getDisplayListHead();
}

/** @brief Wrapper for setDialogTextOrigin. */
void func_800DF804(s32 arg0, s32 arg1, s32 arg2) {
    setDialogTextOrigin(arg0, arg1, arg2);
}

/** @brief Wrapper for setDialogMessage. */
void func_800DF824(s32 arg0, u8* arg1) {
    setDialogMessage(arg0, arg1);
}

/** @brief Wrapper for closeDialogInstant. */
void func_800DF844(s32 arg0) {
    closeDialogInstant(arg0);
}

/** @brief Wrapper for openDialogInstant. */
void func_800DF864(s32 arg0) {
    openDialogInstant(arg0);
}

/** @brief Wrapper for setDialogRect. */
void func_800DF884(s32 arg0, RECT* arg1) {
    setDialogRect(arg0, arg1);
}

/** @brief Wrapper for setDialogTextSpeed. */
void func_800DF8A4(s32 arg0, s32 arg1) {
    setDialogTextSpeed(arg0, arg1);
}

/** @brief Wrapper for setDialogAnimSpeed. */
void func_800DF8C4(s32 arg0, s32 arg1) {
    setDialogAnimSpeed(arg0, arg1);
}

/** @brief Wrapper for setDialogCornerIcon. */
void func_800DF8E4(s32 arg0, s32 arg1) {
    setDialogCornerIcon(arg0, arg1);
}

/** @brief Wrapper for resetAllDialogs. */
void func_800DF904(void) {
    resetAllDialogs();
}

s32 func_800DF924(void) {
    s32 value;
    s32 result;

    value = func_800CEBF8() / 10922;
    value -= value / 3 * 3;
    value++;
    result = CLAMP(value, 1, 3);
    return result;
}

#ifdef NON_MATCHING
void func_800DF9A4(void) {
    func_800DF9A4_scratch *spad;
    u8 buf[8];
    s32 pressed;
    s32 held;
    s32 roll;
    s32 count;

    spad = (func_800DF9A4_scratch *)getScratchAddr(0xE4);
    D_80103568.unkA++;
    pressed = spad->unk21;
    held = func_800CFF7C(0);
    roll = func_800CFF2C(0);
    if (!(spad->unk1E & BATTLE_SCRATCH_UNK1E_FLAG_UNK1)) {
        roll = 0;
        held = 0;
    }
    if (--D_80103568.unkD < 0) {
        D_80103568.unkD = 0;
    }
    switch (D_80103568.unkB) {
    case 0:
        D_80103568.unkB = 1;
    case 1:
        D_80103568.unkB = 2;
    case 2:
        if (pressed == 0) {
            break;
        }
        if (--D_80103568.unk6 <= 0) {
            D_80103568.unkB = 3;
        }
        D_80103568.unkD = 4;
        break;
    case 3:
        count = func_800DF924();
        count += func_800DF924();
        D_80103568.unk6 = count * 15;
        D_80103568.unk9 = 1;
        D_80103568.unkB = 4;
        break;
    case 4:
        if (pressed != 0) {
            D_80103568.unkD = 4;
            D_80103568.unk4--;
            D_80103568.unk6--;
        }
        if (D_80103568.unk4 <= 0) {
            D_80103568.unk9 = 0;
            // The original runs case 5 straight away, without storing the new state first.
            goto finish;
        }
        if (D_80103568.unk8 == 0) {
            break;
        }
        if (D_80103568.unkD == 0) {
            break;
        }
        if (roll & 0x80) {
            D_80103568.unkC = 1;
        } else {
            D_80103568.unkC = 0;
        }
        if (held & 0x80) {
            if (D_80103568.unk0 == 0) {
                D_80103568.unk0 = 75;
            }
            if (D_80103568.unk9 != 0) {
                D_80103568.unk0++;
                if (D_80103568.unk0 > 250) {
                    D_80103568.unk0 = 250;
                }
                D_80103568.unk2 = D_80103568.unk0;
            } else {
                D_80103568.unk0 = 75;
            }
        }
        if (D_80103568.unk6 > 0) {
            break;
        }
        D_80103568.unk9 = D_80103568.unk9 == 0;
        if (D_80103568.unk9 == 1) {
            count = func_800DF924();
            count += func_800DF924();
            D_80103568.unk6 = count * 15;
        } else {
            D_80103568.unk6 = func_800DF924() * 15;
        }
        break;
    case 5:
    finish:
        D_80103568.unk9 = 0;
        D_80103568.unk8 = 0;
        func_800A6310(D_80103568.unk0 != 0 ? D_80103568.unk0 : 100);
        D_80103568.unkB = 6;
        break;
    case 6:
        func_800D5C28(6, NULL, NULL, NULL);
        break;
    }
    if (D_80103568.unk0 < D_80103568.unk2) {
        D_80103568.unk2 -= 3;
        if (D_80103568.unk2 < D_80103568.unk0) {
            D_80103568.unk2 = D_80103568.unk0;
        }
    }
    intToDecStringShort(D_80103568.unk2, buf, 0x60);
    CopyString(D_80103568.unkE, buf + 2);
    replaceLeadingZeros(D_80103568.unkE, 2, 0x60, 7);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object21", func_800DF9A4);
#endif

#ifdef NON_MATCHING
TSPRT *func_800DFCD0(u32 *arg0, TSPRT *arg1) {
    func_800DFCD0_scratch *spad;
    void *prim;
    s32 x;
    s32 y;
    s32 colour;
    s32 i;
    u8 c;

    spad = (func_800DFCD0_scratch *)getScratchAddr(0xE4);
    if ((spad->unk1E & BATTLE_SCRATCH_UNK1E_FLAG_UNK1) == 0) {
        return arg1;
    }
    if (D_80103568.unk8 == 0) {
        return arg1;
    }
    if (D_80103568.unk9 < 0) {
        return arg1;
    }
    spad->unk46 = 0;
    prim = arg1;
    x = 248;
    y = 180;
    if (D_80103568.unk9 == 0) {
        spad->unk44 = 186;
        prim = func_800CEDF8(arg0, prim, x, y);
        colour = 185;
    } else {
        if (D_80103568.unk6 < 6 && (D_80103568.unkA & D_80103568_UNKA_FLAG_1)) {
            spad->unk44 = 186;
            prim = func_800CEDF8(arg0, prim, x, y);
        }
        if (D_80103568.unkC != 0) {
            colour = 184;
        } else {
            colour = 185;
        }
    }
    if (D_80103568.unk4 >= 8 || (D_80103568.unkA & D_80103568_UNKA_FLAG_1)) {
        spad->unk44 = colour;
        prim = func_800CEDF8(arg0, prim, x, y);
        spad->unk44 = reverseButtonRemap(7) + 128;
        prim = func_800CEDF8(arg0, prim, x + 12, y + 9);
    }
    x += 24;
    y += 8;
    if (D_80103568.unk2 != 0) {
        for (i = 0; i < 3; i++, x += 8) {
            c = D_80103568.unkE[i];
            if (c != 7) {
                spad->unk44 = c;
                prim = func_800CEDF8(arg0, prim, x, y);
            }
        }
    }
    prim = func_800CF2D0(arg0, prim);
    prim = func_800CF4F4(arg0, prim, 30, 66);
    return prim;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object21", func_800DFCD0);
#endif

void func_800DFEE0(s32 arg0, s32 arg1) {
    JunctionableGfEntry *gf;
    s32 idx;

    // Indexing the array directly doesn't match; the separate pointer step is needed.
    gf = g_kernel.junctionableGfs;
    idx = arg1 - BATTLE_GF_ID_BASE;
    gf += idx;
    D_80103568.unk4 = gf->unk81 * 15;
    D_80103568.unk6 = gf->unk80 * 15;
    D_80103568.unk8 = arg0;
    D_80103568.unk0 = 0;
    D_80103568.unk2 = 0;
    D_80103568.unk9 = -1;
    D_80103568.unkB = 0;
    D_80103568.unkD = 0;
    func_800D5C28(6, func_800DF9A4, func_800DFCD0, NULL);
    func_800D5D08(6, 3);
}

#ifdef NON_MATCHING
TSPRT *func_800DFF80(u32 *arg0, TSPRT *arg1, void *arg2, s32 arg3) {
    func_800DFF80_scratch *spad;
    D_801032A0_Struct *obj;
    BattleCommandArgument *entry;
    s32 x;
    s32 y;
    s32 color;

    spad = (func_800DFF80_scratch *)getScratchAddr(0xE4);
    obj = arg2;
    y = spad->unk36 + 7;
    x = spad->unk34 + 0xA;
    y += arg3 % 4 * 13;
    entry = &obj->unk00.fn(obj->unk1B)[arg3];
    color = 7;
    if (entry->flags & BTL_CMD_ARG_UNAVAILABLE) {
        color = 1;
    }
    if (!(entry->flags & BTL_CMD_ARG_EMPTY)) {
        arg1 = func_800CEE34(arg0, arg1, x, y, obj->unk04.fn(entry->id), color);
    }
    return arg1;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object21", func_800DFF80);
#endif

#ifdef NON_MATCHING
TSPRT *func_800E0084(u32 *arg0, TSPRT *arg1, void *arg2, s32 arg3) {
    func_800E0084_scratch *spad;
    D_801032A0_Struct *obj;
    BattleCommandArgument *entry;
    s16 spadX;
    s16 spadY;
    s32 x;
    s32 y;
    s32 color;

    spad = (func_800E0084_scratch *)getScratchAddr(0xE4);
    obj = arg2;
    spadX = spad->unk34;
    spadY = spad->unk36;
    entry = &obj->unk00.fn(obj->unk1B)[arg3];
    x = spadX + 0xA;
    y = spadY + 7 + arg3 % 4 * 13;
    color = 7;
    if (entry->flags & BTL_CMD_ARG_UNAVAILABLE) {
        color = 1;
    }
    if (!(entry->flags & BTL_CMD_ARG_EMPTY)) {
        arg1 = func_800CEE34(arg0, arg1, x, y, obj->unk04.fn(entry->id), color);
        return drawNumber((P_TAG *)arg0, (SPRT *)arg1, (y << 16) | ((spadX + 0x8E) & 0xFFFF), entry->count, 0x64808080, color);
    }
    return arg1;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object21", func_800E0084);
#endif

#ifdef NON_MATCHING
TSPRT *func_800E01C8(void *arg0, TSPRT *arg1) {
    func_800E01C8_scratch *spad;

    spad = (func_800E01C8_scratch *)getScratchAddr(0xE4);
    spad->unk46 = 0;
    spad->unk44 = 0x4E;
    arg1 = func_800CEDF8(arg0, arg1, spad->unk34, spad->unk36);
    return func_800DEB4C(arg0, arg1, 0x24);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object21", func_800E01C8);
#endif

#ifdef NON_MATCHING
TSPRT *func_800E0214(u32 *arg0, TSPRT *arg1) {
    func_800E0214_scratch *spad;
    TSPRT *(*draw)(u32 *, TSPRT *, void *, s32);
    s32 count;

    spad = (func_800E0214_scratch *)getScratchAddr(0xE4);
    if (spad->unk21 != 0 && D_801032A0.unk18.sv < 0) {
        D_801032A0.unk18.sv = 0;
    }
    if (D_801032A0.unk18.sv != 0) {
        arg1 = func_800DBCBC(arg0, arg1);
        spad->unk34 = 26;
        spad->unk36 = 152;
        spad->unk38 = D_801032A0.unk20.b.unk23;
        spad->unk3A = D_801032A0.unk2F;
        count = D_801032A0.unk18.sv;
        if (count < 0) {
            count = -count;
        }
        spad->unk30 = count;
        spad->unk32 = D_801032A0.unk28.uv.unk28;
        spad->unk2A = D_801032A0.unk20.b.unk21;
        spad->unk2F = D_801032A0.unk15;
        if (D_801032A0.unk30 != 0) {
            arg1 = func_800DEC6C(arg0, arg1, D_80103308.unk28, D_80103308.unk26);
        }
        if (D_801032A0.unk16 < 3) {
            draw = func_800DFF80;
        } else {
            draw = func_800E0084;
        }
        return func_800DED4C(arg0, arg1, &D_801032A0, draw, func_800E01C8);
    }
    return arg1;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object21", func_800E0214);
#endif

/**
 * @brief Get pointer to entity data at given index.
 *
 * returns a pointer to g_battleChars.chars[index].limitBreakArgs.
 *
 * @param index Entity index.
 * @return Pointer to entity data.
 */
BattleCommandArgument* func_800E034C(s32 index) {
    return g_battleChars.chars[index].limitBreakArgs;
}

s32 func_800E0370(D_801032A0_Struct *arg0, s32 arg1, s32 arg2) {
    BattleCommandArgument *limitBreakArgs;
    D_80103308_Struct *p;
    u32 maxWidth;
    s32 i;
    u32 width;

    limitBreakArgs = g_battleChars.chars[arg1].limitBreakArgs;
    maxWidth = 0;
    // Taking the address before the loop keeps it in a saved register, which the match needs.
    p = &D_80103308;
    // Indexing limitBreakArgs[i] instead of walking the pointer doesn't match.
    for (i = 0; i < arg2; i++, limitBreakArgs++) {
        width = getFirstLineWidth(arg0->unk04.fn(limitBreakArgs->id));
        if (maxWidth < width) {
            maxWidth = width;
        }
    }
    if (maxWidth < p->unk21) {
        maxWidth = p->unk21;
    }
    return (maxWidth + 21) / 2 * 2;
}

/** @brief Wrapper for func_800D90B4. */
static void func_800E0458(void) {
    func_800D90B4();
}

void func_800E0478(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, BattleCommandArgument *(*arg5)(s32)) {
    D_801032A0_Struct *obj;
    s32 value;

    obj = &D_801032A0;
    func_800DA3F0(arg1, arg3, arg2, arg4, 1, arg5);
    obj->unk16 = arg0;
    if (arg0 == 0) {
        obj->unk04.fn = getTempLimitBreakName;
        obj->unk08.fn = getTempLimitBreakDesc;
        obj->unk20.b.unk23 = func_800E0370(obj, arg1, arg4);
    } else if (arg0 == 1) {
        obj->unk04.fn = getBlueMagicName;
        obj->unk08.fn = getBlueMagicDesc;
        obj->unk20.b.unk23 = func_800E0370(obj, arg1, arg4);
    } else if (arg0 == 2) {
        obj->unk04.fn = getRinoaLimitBreak1Name;
        obj->unk08.fn = func_800B0360;
        obj->unk20.b.unk23 = func_800E0370(obj, arg1, arg4);
    } else {
        obj->unk04.fn = getItemName;
        obj->unk08.fn = getItemDesc;
        obj->unk20.b.unk23 = 152;
    }
    value = arg4;
    if (value >= 5) {
        value = 4;
    }
    obj->unk2F = value * 13 + 12;
    func_800D5C28(2, func_800E0458, func_800E0214, func_800DC0CC);
    obj->unk2C = 26;
    obj->unk2E = 152;
    func_800E0458();
}
