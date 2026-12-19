#include "common.h"
#include "battle.h"
#include "psxsdk/libgte.h"
#include "battle/bc_object6.h"
#include "battle/bc_object8.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object16.h"
#include "battle/bc_object17.h"
#include "battle/bc_object9.h"
#include "psxsdk/libapi.h"
#include "psxsdk/libetc.h"
#include "item.h"

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
} D_800E3F54_Struct;

extern s32 *D_800E662C[];
extern u8 D_800FA4F8[];
extern DISPENV D_800FA5C0[2];
extern BattleGfx D_800F1BE8[2];
extern CVECTOR D_800E3F74;
extern u8 D_80106000[];
extern s16 D_800FA504[];
extern s16 D_800FA500;
extern u8 D_800EEC54[];
extern u8 D_800F02EC;
extern u8 D_800F1B88;
extern u16 D_800E3F68[];
extern D_800E3F54_Struct D_800E3F54[];
void sndEnableReverb(s32);
void sndDisableReverb(s32);
void func_8009B6B0(void);

// Each D_800F1BE8 buffer is one ordering table of this many words.
#define BATTLE_OT_LEN 4386
#define BATTLE_SCREEN_CENTER_X 160
#define BATTLE_SCREEN_CENTER_Y 108
// How much D_800FA4F8 drops each frame before the display is switched.
#define FUNC_800C675C_FADE_STEP 16
// Bytes of primitive buffer per frame, with and without BATTLE_STATE_UNK080.
#define FUNC_800C675C_BUF_SIZE_UNK080 0x24000
#define FUNC_800C675C_BUF_SIZE 0x1C000
// GPU code of a TILE (0x60) with its semi-transparent bit (0x02) set.
#define FUNC_800C6B38_TILE_CODE 0x62
// Rows of tiles and the height of each row in pixels.
#define FUNC_800C6B38_STRIPS 27
#define FUNC_800C6B38_STRIP_H 8

static void func_800C58D8(u16 *arg0, s32 arg1, s32 arg2);
static void func_800C5848(u16 *arg0, s32 arg1, s32 arg2);
static void func_800C599C(u16 *arg0, s32 arg1);
void func_800C561C(BattleEffectSlot *arg0, s32 arg1, s32 arg2);
void func_800C5D28(BattleEffectSlot *arg0);
void func_800C5F98(BattleEffectSlot *arg0);
void func_800C60A0(BattleEffectSlot *arg0);
static void func_800C6198(BattleEffectSlot *arg0);
static void func_800C62EC(BattleEffectSlot *arg0);
static void func_800C6DB4(s32 level, s32 colour);

typedef struct {
    /** 0x00 */ DR_AREA unk0;
    /** 0x0C */ DR_OFFSET unkC;
} func_800C6AA4_arg2;

static func_800C6AA4_arg2 *func_800C6AA4(P_TAG *arg0, RECT *arg1, func_800C6AA4_arg2 *arg2);

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u8 pad10[0xC];
    /** 0x1C */ s16 unk1C;
} func_800C6C44_arg0;

typedef struct {
    /** 0x00 */ u8 pad0[0xD];
    /** 0x0D */ u8 unkD;
    /** 0x0E */ u8 padE[2];
    /** 0x10 */ func_800B4E54_arg0 *unk10;
} func_800C5B1C_arg0;

static s32 func_800C6C44(func_800C6C44_arg0 *arg0);
s32 func_800C5B1C(func_800C5B1C_arg0 *arg0);

typedef struct {
    /** 0x00 */ union {
        u32 word;
        CVECTOR cv;
    } unk0;
    /** 0x04 */ u8 pad4[4];
} func_800C5BC8_scratch;

#define FUNC_800C5848_UNK_BIAS 0x100

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
} func_800C5848_unkC;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u8 pad8[4];
    /** 0x0C */ func_800C5848_unkC unkC[1];
} func_800C5848_unk0;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u8 unk8;
    /** 0x09 */ u8 unk9;
    /** 0x0A */ u16 unkA;
} func_800C599C_unk0;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ u8 pad4[0x28];
    /** 0x2C */ u16 *unk2C;
    /** 0x30 */ u16 *unk30;
} func_800C5758_arg0;

typedef struct {
    /** 0x00 */ u8 pad0[5];
    /** 0x05 */ u8 unk5;
    /** 0x06 */ u8 unk6;
    /** 0x07 */ u8 unk7;
} func_800C5758_unk0;

typedef struct func_800C71D8_arg1 {
    /** 0x000 */ VECTOR unk0[12];
    /** 0x0C0 */ VECTOR unkC0[12];
    /** 0x180 */ VECTOR unk180;
} func_800C71D8_arg1;

#define FUNC_800C4A64_SCENE_UNK_1003 1003
#define FUNC_800C4A64_SCENE_UNK_63 63
#define FUNC_800C4A64_UNK_11 11
#define FUNC_800C4A64_RANGE_START 152
#define FUNC_800C4A64_RANGE_END 157
#define FUNC_800C4A64_UNK_2 2
#define FUNC_800C4A64_UNK_256 256

#define FUNC_800C4B78_UNK_193 193U // unsigned so that the modulo is unsigned, which the match needs
#define FUNC_800C4B78_UNK_256 256

#define FUNC_800C5188_UNK_3 3
#define FUNC_800C5188_SLOT_UNK_3 3
#define FUNC_800C5188_UNK_2000 0x2000U // unsigned so that the compare is unsigned, which the match needs
#define FUNC_800C5188_UNK_16 0x16

#define FUNC_800C550C_MASK_BITS 12
#define FUNC_800C550C_UNK_280 0x280
#define FUNC_800C550C_UNK_40 0x40

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
} func_800C550C_unk8;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ func_800C550C_unk8 unk8[1];
} func_800C550C_unk0;

s32 func_800C4A64(BattleEffectSlot *arg0, s32 arg1) {
    s32 value;

    if (g_battleConfig.battleSceneId == FUNC_800C4A64_SCENE_UNK_1003 ||
        g_battleConfig.battleSceneId == FUNC_800C4A64_SCENE_UNK_63) {
        if (arg1 & ~7) {
            return 0;
        }
    }
    if (D_800EF738[0].unk000 == FUNC_800C4A64_UNK_11 ||
        (D_800EF738[0].unk000 >= FUNC_800C4A64_RANGE_START && D_800EF738[0].unk000 < FUNC_800C4A64_RANGE_END)) {
        return 0;
    }
    if (D_800F02EC == FUNC_800C4A64_UNK_2) {
        return 1;
    }
    // The sum is kept untruncated so that the test below sees when the u8 field wraps.
    value = arg0->unk083 + D_800E3F54[D_800F1B88].unk0;
    if (D_800E3F54[D_800F1B88].unk2 != 0) {
        // func_80023D04 returns s32, but the original takes the remainder unsigned.
        value += (u32)func_80023D04() % D_800E3F54[D_800F1B88].unk2;
    }
    arg0->unk083 = value;
    return value >= FUNC_800C4A64_UNK_256;
}

u8 func_800C4B78(D_800F16A4_Struct *arg0, s32 arg1) {
    BattleEffectSlot *slot;
    func_800C5758_arg0 *unk84;

    slot = &D_800EF2D0[arg0->unk0[0]];
    unk84 = (func_800C5758_arg0 *)slot->unk084; // unk084 is a byte pointer in the shared slot struct, read here through this file's view
    switch (arg0->unk0[1]) {
    case 6:
        if (arg0->unk6 == 15) {
            D_800EEC5C |= BATTLE_STATE_UNK20000000;
        }
    case 2:
    case 24:
    case 25:
    case 26:
    case 27:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
        if (D_800F02EC == 0) {
            return 0;
        }
        if (unk84->unk2C == NULL) {
            break;
        }
        return func_800C4A64(slot, arg1);
    case 8:
        if (arg0->unk0[3] == 0xFF) {
            break;
        }
        if (D_800F02EC == 0) {
            return 0;
        }
        if (unk84->unk2C == NULL) {
            break;
        }
        if (arg0->unk0[3] & D_800F16A4_UNK3_FLAG_80) {
            return 1;
        }
        return D_800E3F68[D_800F1B88] + func_80023D04() % FUNC_800C4B78_UNK_193 >= FUNC_800C4B78_UNK_256;
    case 5:
    case 11:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 239:
    case 244:
    case 254:
        return 1;
    }
    return 0;
}

void func_800C4D70(D_800F16A4_Struct *arg0, u8 arg1) {
    BattleEffectSlot *slot;
    BattleEffectSlot *other;
    func_800C5758_arg0 *unk84;
    u32 value;
    BattleEffectSlot *slots; // indexing D_800EF2D0 directly does not match

    D_800F0290[0] = -1;
    if (arg1 == 0) {
        return;
    }
    slots = D_800EF2D0;
    slot = &slots[arg0->unk0[0]];
    D_800F02F4.hw |= D_800F02F4_FLAG_8000;
    unk84 = (func_800C5758_arg0 *)slot->unk084; // unk084 is a byte pointer in the shared slot struct, read here through this file's view
    other = &slots[D_800F1A24];
    switch (arg0->unk0[1]) {
    case 2:
    case 6:
    case 24:
    case 25:
    case 26:
    case 27:
    case 29:
    case 30:
    case 32:
    case 33:
    case 34:
        if (func_800CECC8() == 1) {
            D_800F02F4.hw &= ~D_800F02F4_FLAG_8000;
            break;
        }
        if (slot->unk4 < 16) {
            value = (slot->unk082 + (func_80023D04() & 3) + 2) % 6U;
            if (D_800F1A2D >= 2 || (other->unk4 < 16 && (other->unk8 & (BATTLE_SLOT_UNK8_FLAG_UNK01 | BATTLE_SLOT_UNK8_FLAG_UNK20 | BATTLE_SLOT_UNK8_FLAG_UNK1000 | BATTLE_SLOT_UNK8_FLAG_UNK40000)))) {
                value &= ~1;
            }
            slot->unk082 = value;
            D_800F0290[0] = value & 0xFF;
        } else {
            value = 1;
            if (slot->unk074->unk2 == 1) {
                value = arg0->unk0[2] != 11;
            }
            D_800F0290[0] = 8;
        }
        if (arg0->unk0[1] == 6 && arg0->unk6 == 15) {
            D_800F02F4.hw &= ~D_800F02F4_FLAG_8000;
            break;
        }
        func_800B789C(unk84->unk2C, value);
        break;
    case 5:
    case 11:
    case 14:
    case 15:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 31:
    case 239:
        D_800F0290[0] = func_80023D04() & 1;
        func_800B789C(unk84->unk2C, D_800F0290[0] | 6);
        if (arg0->unk4 == 0xFFFE) {
            D_800F0290[1] = 1;
        } else {
            D_800F0290[1] = 0;
        }
        D_800EF724 |= D_800EF724_FLAG_8000;
        break;
    case 16:
        D_800F0290[0] = func_80023D04() & 1;
        func_800B789C(unk84->unk2C, D_800F0290[0] | 6);
        D_800F0290[0] = 8;
        D_800EF724 |= D_800EF724_FLAG_8000;
        break;
    case 8:
        if (!(arg0->unk0[3] & D_800F16A4_UNK3_FLAG_80)) {
            if (func_800CECC8() == 1) {
                D_800F02F4.hw &= ~D_800F02F4_FLAG_8000;
                break;
            }
        } else {
            D_800EF724 |= D_800EF724_FLAG_8000;
        }
        // Without the cast the mask is 0xFF7F instead of 0x7F and the code no longer matches
        D_800F0290[0] = (u8)(arg0->unk0[3] & ~D_800F16A4_UNK3_FLAG_80);
        func_800B789C(unk84->unk2C, D_800F0290[0]);
        break;
    case 244:
    case 254:
        value = (slot->unk082 + (func_80023D04() & 3) + 2) % 6U;
        slot->unk082 = value;
        D_800F0290[0] = value & 0xFF;
        func_800B789C(unk84->unk2C, value);
        D_800EF724 |= D_800EF724_FLAG_8000;
        break;
    }
}

void func_800C5188(u8 *arg0) {
    BattleEffectSlot *slots; // indexing D_800EF2D0 directly does not match
    BattleEffectSlot *slot;
    func_800C5758_arg0 *unk84;
    s32 value;

    if (D_800F02EC == 0 || D_800F02EC == FUNC_800C5188_UNK_3) {
        return;
    }
    if (D_800EF738[0].unk000 == FUNC_800C4A64_UNK_11) {
        return;
    }
    if (D_800EF738[0].unk000 >= FUNC_800C4A64_RANGE_START &&
        D_800EF738[0].unk000 < FUNC_800C4A64_RANGE_END) {
        return;
    }
    if (D_800F16BB < FUNC_800C5188_SLOT_UNK_3) {
        slots = D_800EF2D0;
        slot = &slots[D_800F16BB];
        if ((slot->flags & BATTLE_SLOT_FLAG_UNK02) &&
            !(slot->unk8 & (BATTLE_SLOT_UNK8_FLAG_UNK02 | BATTLE_SLOT_UNK8_FLAG_UNK08 |
                            BATTLE_SLOT_UNK8_FLAG_UNK10)) &&
            func_80023D04() < FUNC_800C5188_UNK_2000) {
            func_800C02D4(D_800F16BB, 1 << D_800F16BB);
            value = func_80023D04() & 1;
            // unk084 is a byte pointer in the shared slot struct, read here through this file's view
            unk84 = (func_800C5758_arg0 *)slots[D_800F16BB].unk084;
            func_800B789C(unk84->unk2C, value | FUNC_800C5188_UNK_16);
            return;
        }
    }
    func_800C3BE0(arg0);
}

/**
 * @brief Store a word value to D_800F1B90.
 *
 * @param a0 Value to store.
 */
void func_800C52C4(s32 a0) {
    D_800F1B90 = a0;
}

/**
 * @brief Set D_800F1B90 to -1 and register callback with mode 0.
 *
 * Stores -1 to D_800F1B90, then calls func_8009B5C4 with a2=0
 * and func_800C52C4 as the callback.
 *
 * @param arg0 First argument passed through.
 * @param arg1 Second argument passed through.
 */
void func_800C52D0(s32 arg0, void *arg1) {
    D_800F1B90 = -1;
    func_8009B5C4(arg0, arg1, 0, func_800C52C4);
}

/**
 * @brief Set D_800F1B90 to -1 and register callback with mode 1.
 *
 * Stores -1 to D_800F1B90, then calls func_8009B5C4 with a2=1
 * and func_800C52C4 as the callback.
 *
 * @param a0 First argument passed through.
 * @param a1 Second argument passed through.
 */
void func_800C5304(s32 a0, void *a1) {
    D_800F1B90 = -1;
    func_8009B5C4(a0, a1, 1, func_800C52C4);
}

void func_800C5338(s32 arg0) {
    if (arg0 != 0) {
        EnterCriticalSection();
        D_800EEED4 |= D_800EEED4_FLAG_4 | D_800EEED4_FLAG_8;
        sndEnableReverb(2);
        sndEnableReverb(3);
        ExitCriticalSection();
        func_800B7D20(1);
        D_800EEC5C |= BATTLE_STATE_UNK200;
    } else {
        EnterCriticalSection();
        sndDisableReverb(2);
        sndDisableReverb(3);
        D_800EEED4 &= ~(D_800EEED4_FLAG_4 | D_800EEED4_FLAG_8);
        ExitCriticalSection();
        func_800B7D20(0);
        D_800EEC5C &= ~BATTLE_STATE_UNK200;
    }
}

/**
 * @brief Wait for the pending CD read to finish, with reverb on for channels 2 and 3 meanwhile.
 *
 * If D_800F1B90 is negative (a read that func_800C52D0 or func_800C5304
 * started is still running), turns reverb on for channels 2 and 3 inside a
 * critical section, yields through func_8009B6B0 until D_800F1B90 becomes
 * non-negative, then turns their reverb off again inside a critical section.
 *
 * @return Current value of D_800F1B90 after completion.
 */
s32 func_800C53F0(void) {
    if (D_800F1B90 < 0) {
        EnterCriticalSection();
        sndEnableReverb(2);
        sndEnableReverb(3);
        ExitCriticalSection();
        while (D_800F1B90 < 0) {
            func_8009B6B0();
        }
        EnterCriticalSection();
        sndDisableReverb(2);
        sndDisableReverb(3);
        ExitCriticalSection();
    }
    return D_800F1B90;
}

/**
 * @brief Check D_800F1B90 sign and D_800EEC5C bit 0x200, conditionally call func_800C5338.
 *
 * If D_800F1B90 is negative: if bit 0x200 of D_800EEC5C is set, returns -1;
 * otherwise calls func_800C5338(1) and returns -1.
 * If D_800F1B90 is non-negative: if bit 0x200 of D_800EEC5C is set, calls
 * func_800C5338(0). Returns the (re-read) value of D_800F1B90.
 *
 * @return -1 if D_800F1B90 < 0, otherwise current value of D_800F1B90.
 */
s32 func_800C5490(void) {
    s32 *pVal = &D_800F1B90;
    s32 val = *pVal;
    if (val < 0) {
        if (D_800EEC5C & BATTLE_STATE_UNK200) {
            return -1;
        }
        func_800C5338(1);
        return -1;
    } else {
        if (D_800EEC5C & BATTLE_STATE_UNK200) {
            func_800C5338(0);
        }
        return *pVal;
    }
}

void func_800C550C(BattleEffectSlot *arg0, s32 arg1, s32 arg2) {
    SVECTOR vec;
    func_800C5758_arg0 *unk84;
    func_800C550C_unk0 *node;
    func_800C550C_unk8 *entry;
    u16 mask;
    s32 group;
    s32 offset;
    s32 half;
    s32 i;

    if (!(arg0->flags & BATTLE_SLOT_FLAG_UNK02)) {
        return;
    }
    unk84 = (func_800C5758_arg0 *)arg0->unk084;
    if (unk84->unk30 == NULL || unk84->unk30[arg1] == 0) {
        return;
    }
    node = (func_800C550C_unk0 *)((u8 *)unk84->unk30 + unk84->unk30[arg1]);
    entry = &node->unk8[arg2];
    mask = unk84->unk2;
    group = node->unk0;
    for (i = 0; i < FUNC_800C550C_MASK_BITS; i++) {
        if ((mask >> i) & 1) {
            if (--group == -1) {
                group = i;
                break;
            }
        }
    }
    offset = group / 2 * FUNC_800C550C_UNK_40 + FUNC_800C550C_UNK_280;
    half = (group & 1) << 7;
    vec.vx = entry->unk0 + offset;
    vec.vy = entry->unk1 + half;
    vec.vz = node->unk3;
    vec.pad = node->unk4;
    func_800BB140(&vec, node->unk1 + offset, node->unk2 + half);
}

void func_800C561C(BattleEffectSlot *arg0, s32 arg1, s32 arg2) {
    SVECTOR vec;
    func_800C5758_arg0 *unk84;
    func_800C550C_unk0 *node;
    u16 mask;
    s32 group;
    s32 offset;
    s32 half;
    s32 i;

    unk84 = (func_800C5758_arg0 *)arg0->unk084;
    if (unk84->unk30 == NULL || unk84->unk30[arg1] == 0) {
        return;
    }
    node = (func_800C550C_unk0 *)((u8 *)unk84->unk30 + unk84->unk30[arg1]);
    mask = unk84->unk2;
    group = node->unk0;
    for (i = 0; i < FUNC_800C550C_MASK_BITS; i++) {
        if ((mask >> i) & 1) {
            if (--group == -1) {
                group = i;
                break;
            }
        }
    }
    offset = group / 2 * FUNC_800C550C_UNK_40 + FUNC_800C550C_UNK_280;
    half = (group & 1) << 7;
    vec.vx = node->unk1 + offset;
    vec.vy = node->unk2 + half;
    vec.vz = node->unk3;
    vec.pad = node->unk4;
    func_800BB140(&vec, vec.vx, vec.vy - arg2);
    vec.pad = arg2;
    vec.vy -= arg2;
    func_800BB140(&vec, vec.vx, node->unk2 + half + node->unk4 - arg2);
}

void func_800C5758(BattleEffectSlot *arg0, s32 arg1) {
    func_800C5758_arg0 *unk84 = (func_800C5758_arg0 *)arg0->unk084;
    func_800C5758_unk0 *node;
    s32 oldGroup;
    s32 group;

    if (unk84->unk30 != NULL && unk84->unk30[arg1] != 0) {
        node = (func_800C5758_unk0 *)((u8 *)unk84->unk30 + unk84->unk30[arg1]);
        if (node->unk5 != 0) {
            if (node->unk6 != 8) {
                oldGroup = node->unk7 >> 3;
                node->unk7 = (node->unk7 + node->unk6) % ((node->unk5 + 1) * 8);
                group = node->unk7 >> 3;
            } else {
                oldGroup = node->unk7;
                node->unk7 = (node->unk7 + 1) % (node->unk5 + 1);
                group = node->unk7;
            }
            if (group != oldGroup) {
                func_800C550C(arg0, arg1, group);
            }
        } else {
            func_800C561C(arg0, arg1, node->unk6);
        }
    }
}

static void func_800C5848(u16 *arg0, s32 arg1, s32 arg2) {
    SVECTOR vec;
    func_800C5848_unk0 *unk0;
    func_800C5848_unkC *unkC;
    // Adding the offset to arg0 held as an integer is needed for the match, &arg0[arg1] does not match.
    u16 *index = (u16 *)(arg1 * 2 + (s32)arg0);

    if (*index != 0) {
        unk0 = (func_800C5848_unk0 *)&arg0[*index];
        unkC = &unk0->unkC[arg2];
        vec.vx = unkC->unk0;
        vec.vy = unkC->unk2 + FUNC_800C5848_UNK_BIAS;
        vec.vz = unk0->unk4;
        vec.pad = unk0->unk6;
        func_800BB140(&vec, unk0->unk0, unk0->unk2 + FUNC_800C5848_UNK_BIAS);
    }
}

static void func_800C58D8(u16 *arg0, s32 arg1, s32 arg2) {
    SVECTOR vec;
    func_800C5848_unk0 *unk0;
    // Adding the offset to arg0 held as an integer is needed for the match, &arg0[arg1] does not match.
    u16 *index = (u16 *)(arg1 * 2 + (s32)arg0);

    if (*index != 0) {
        unk0 = (func_800C5848_unk0 *)&arg0[*index];
        vec.vx = unk0->unk0;
        vec.vy = unk0->unk2 + FUNC_800C5848_UNK_BIAS;
        vec.vz = unk0->unk4;
        vec.pad = unk0->unk6;
        func_800BB140(&vec, unk0->unk0, vec.vy - arg2);
        vec.pad = arg2;
        vec.vy -= arg2;
        func_800BB140(&vec, unk0->unk0, unk0->unk2 + FUNC_800C5848_UNK_BIAS + unk0->unk6 - arg2);
    }
}

static void func_800C599C(u16 *arg0, s32 arg1) {
    func_800C599C_unk0 *node;
    s32 oldGroup;
    s32 group;

    if (arg0[arg1] != 0) {
        node = (func_800C599C_unk0 *)&arg0[arg0[arg1]];
        if (node->unk8 != 0) {
            oldGroup = node->unkA >> 3;
            node->unkA = (node->unkA + node->unk9) % ((node->unk8 + 1) * 8);
            group = node->unkA >> 3;
            if (group != oldGroup) {
                func_800C5848(arg0, arg1, group);
            }
        } else {
            func_800C58D8(arg0, arg1, node->unk9);
        }
    }
}

/**
 * @brief Check if an entity passes multiple flag checks.
 *
 * Checks halfword[0] bit 3, word[8] against mask a1, byte[5],
 * and indirect halfword at ptr[0x74]->0x2C against mask a2.
 *
 * @param a0 Pointer to entity data.
 * @param a1 Bitmask for word at offset 0x8.
 * @param a2 Bitmask for indirect halfword check.
 * @return 0 if blocked, 1 if entity passes all checks.
 */
s32 func_800C5A34(BattleEffectSlot *arg0, s32 arg1, s32 arg2) {
    if ((arg0->flags & BATTLE_SLOT_FLAG_UNK08) || (arg0->unk8 & arg1)) {
        return 0;
    }
    if ((arg0->unk5 != 0) || !(arg0->unk074->unk2C & arg2)) {
        return 1;
    }
    return 0;
}

s32 func_800C5A94(s32 arg0, s32 arg1) {
    BattleEffectSlot *slot;
    s32 i;

    for (i = 0; i < 7; i++) {
        slot = &D_800EF2D0[i];
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            if (func_800C5A34(slot, arg0, arg1) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

s32 func_800C5B1C(func_800C5B1C_arg0 *arg0) {
    if (D_800EEC54[0] != 0 || func_800C5A94(0x18, 0x40) != 0 || D_800F02F4.b[0] != 0) {
        return 0;
    }
    arg0->unk10->unk1 = 0xFF;
    return 2;
}

s32 func_800C5B88(func_800B4E54_arg0 *a0) {
    func_800C5B1C_arg0 *handler = func_800B853C(func_800C5B1C);
    handler->unkD = 0;
    handler->unk10 = a0;
    return 8;
}

void func_800C5BC8(BattleEffectSlot *arg0) {
    func_800C5BC8_scratch *scratch = func_800B3698(8);
    s32 frame;
    s32 scale;

    // The wrapped byte has to be an int here for the compiled code to match.
    frame = arg0->unk6 += 1;
    if (frame < 15) {
        scale = frame * ONE / 15;
        scratch->unk0.word = 0;
        SetFarColor(arg0->unk028.cv.r, arg0->unk028.cv.g, arg0->unk028.cv.b);
        DpqColor(&scratch->unk0.cv, rsin(scale / 4), &arg0->unk028.cv);
        arg0->unk028.cv.cd = 2;
        SetFarColor(D_800E3E80.r, D_800E3E80.g, D_800E3E80.b);
        DpqColor(&scratch->unk0.cv, scale, &arg0->unk02C.cv);
        arg0->unk02C.cv.cd = 50;
        arg0->unk7 = (scale * 255) >> 12;
    } else {
        arg0->unk02C.cv = D_800E3E80;
        arg0->unk02C.cv.cd = 50;
        arg0->unk7 = 0;
        arg0->unk5 = 0;
    }
    if (!(D_800EEC5C & BATTLE_STATE_UNK001)) {
        arg0->unk6++;
    }
    func_800B36B8(8);
}

void func_800C5D28(BattleEffectSlot *arg0) {
    func_800C5BC8_scratch *scratch = func_800B3698(8);
    s32 frame;
    s32 scale;

    frame = arg0->unk6 += 1;
    if (frame < 15) {
        scale = frame * ONE / 15;
        scratch->unk0.word = 0;
        SetFarColor(arg0->unk028.cv.r, arg0->unk028.cv.g, arg0->unk028.cv.b);
        DpqColor(&scratch->unk0.cv, scale, &arg0->unk028.cv);
        arg0->unk028.cv.cd = 2;
        SetFarColor(D_800E3E80.r, D_800E3E80.g, D_800E3E80.b);
        DpqColor(&scratch->unk0.cv, scale, &arg0->unk02C.cv);
        arg0->unk02C.cv.cd = 50;
        arg0->unk7 = 0;
    } else {
        arg0->unk02C.cv = D_800E3E80;
        arg0->unk02C.cv.cd = 50;
        arg0->unk7 = 0;
        arg0->unk5 = 0;
    }
    if (!(D_800EEC5C & BATTLE_STATE_UNK001)) {
        arg0->unk6++;
    }
    func_800B36B8(8);
}

void func_800C5E68(BattleEffectSlot *arg0) {
    s32 frame = arg0->unk6;
    s32 scale;

    if (frame < 15) {
        scale = frame * ONE / 15;
        SetFarColor(0, 0, 0);
        DpqColor(&D_800E3D10, ONE - rcos(scale / 4), &arg0->unk028.cv);
        arg0->unk028.cv.cd = 2;
        SetFarColor(0, 0, 0);
        DpqColor(&D_800E3E80, scale, &arg0->unk02C.cv);
        arg0->unk02C.cv.cd = 50;
        arg0->unk7 = ((scale * -255) >> 12) - 1;
    } else {
        arg0->unk028.word = 0;
        arg0->unk5 = 0;
        arg0->flags |= BATTLE_SLOT_FLAG_UNK04;
        arg0->unk02 |= BATTLE_SLOT_UNK02_FLAG_UNK80;
    }
    if (!(D_800EEC5C & BATTLE_STATE_UNK001)) {
        arg0->unk6++;
    }
}


void func_800C5F98(BattleEffectSlot *arg0) {
    s32 frame = arg0->unk6;
    s32 scale;

    if (frame < 15) {
        scale = frame * ONE / 15;
        SetFarColor(0, 0, 0);
        DpqColor(&D_800E3D10, scale, &arg0->unk028.cv);
        arg0->unk028.cv.cd = 2;
        SetFarColor(0, 0, 0);
        DpqColor(&D_800E3E80, scale, &arg0->unk02C.cv);
        arg0->unk02C.cv.cd = 50;
        arg0->unk7 = 0;
    } else {
        arg0->unk028.word = 0;
        arg0->unk5 = 0;
        arg0->flags |= BATTLE_SLOT_FLAG_UNK04;
        arg0->unk02 |= BATTLE_SLOT_UNK02_FLAG_UNK80;
    }
    if (!(D_800EEC5C & BATTLE_STATE_UNK001)) {
        arg0->unk6++;
    }
}

void func_800C60A0(BattleEffectSlot *arg0) {
    s32 scale;

    if (arg0->unk6 < 15) {
        scale = arg0->unk6 * ONE / 15;
        SetFarColor(0, 0, 0);
        DpqColor(&D_800E3F74, scale, &arg0->unk028.cv);
        arg0->unk028.cv.cd = 2;
        DpqColor(&D_800E3E80, scale, &arg0->unk02C.cv);
        arg0->unk02C.cv.cd = 50;
    } else {
        arg0->unk028.word = 0;
        arg0->unk5 = 0;
        arg0->flags |= BATTLE_SLOT_FLAG_UNK04;
        arg0->unk02 |= BATTLE_SLOT_UNK02_FLAG_UNK80;
    }
    if (!(D_800EEC5C & BATTLE_STATE_UNK001)) {
        arg0->unk6++;
    }
}

static void func_800C6198(BattleEffectSlot *arg0) {
    if (arg0->unk6 == 0) {
        func_800AD50C(arg0 - D_800EF2D0);
        if (arg0->unk4 == 0x8F) {
            arg0->flags = 0;
            arg0->unk5 = 0;
        }
        arg0->unk6++;
    } else if (func_800C42FC() == 0 && D_800F02F4.b[0] == 0) {
        func_800BAD28(arg0->unk060.mesh);
        arg0->flags = 0;
        arg0->unk5 = 0;
    }
}

/**
 * @brief Update animation frame counter with optional palette reset.
 *
 * If the frame counter (byte at +6) is less than 2, resets the palette
 * via SetFarColor(0xFF, 0xFF, 0xFF), then sets up a palette entry via
 * DpqColor with the counter shifted left by 11, and clears byte +0x2B.
 * Then, if the counter is non-zero, decrements it. If the counter is zero,
 * generates a new random value in the range [1, 15] using func_80023D04.
 *
 * @param a0 Pointer to entity/animation state structure.
 */
void func_800C624C(BattleEffectSlot *a0) {
    if (a0->unk6 < 2) {
        SetFarColor(0xFF, 0xFF, 0xFF);
        DpqColor(&a0->unk028.cv, (a0->unk6 + 1) << 11, &a0->unk028.cv);
        a0->unk028.cv.cd = 0;
    }
    if (a0->unk6 != 0) {
        a0->unk6 = a0->unk6 - 1;
    } else {
        a0->unk6 = (u32)func_80023D04() % 15 + 1;
    }
}

static void func_800C62EC(BattleEffectSlot *arg0) {
    s32 frame = arg0->unk6;

    if (frame < 15) {
        if (frame == 0) {
            arg0->pos.vz = arg0->unk18 + 800;
        }
    } else {
        // Reusing frame for the angle is needed for the match, a second local
        // does not give the same registers.
        frame -= 15;
        if (frame < 2) {
            s32 half;
            s32 off;

            half = ((frame + 1) << 12) / 2;
            off = (-(half * 800) >> 12) + 800;
            arg0->pos.vz = arg0->unk18 + off;
            arg0->pos.vy = -(rsin(half / 2) * 100) >> 12;
        } else {
            arg0->unk5 = 0;
            arg0->pos.vz = arg0->unk18;
        }
    }
    arg0->unk6++;
}

s32 func_800C63D4(BattleEffectSlot *arg0, s32 arg1) {
    arg0->unk5 = arg1;
    arg0->unk6 = 0;
    switch (arg1) {
    case 2:
    case 12:
        arg0->flags &= ~BATTLE_SLOT_FLAG_UNK04;
        arg0->unk02 &= ~BATTLE_SLOT_UNK02_FLAG_UNK80;
        break;
    case 6:
        if (arg0->unk02 & BATTLE_SLOT_UNK02_FLAG_UNK10) {
            arg0->unk5 = 13;
        }
        break;
    case 3:
        if (arg0->unk8 & BATTLE_SLOT_UNK8_FLAG_UNK100000) {
            arg0->unk5 = 11;
        }
        break;
    case 1:
        if (arg0->unk8 & BATTLE_SLOT_UNK8_FLAG_UNK100000) {
            arg0->unk5 = 10;
        }
        break;
    }
    return 0;
}

s32 func_800C6480(BattleEffectSlot *arg0) {
    switch (arg0->unk5) {
    case 1:
    case 2:
        func_800C5BC8(arg0);
        return 0;
    case 3:
        func_800C5E68(arg0);
        return 0;
    case 4:
        func_800C60A0(arg0);
        return 0;
    case 5:
        func_800C6198(arg0);
        if (arg0->unk5 == 0) {
            return 2;
        }
    case 6:
        func_800C5E68(arg0);
        break;
    case 7:
        func_800C60A0(arg0);
        break;
    case 8:
        func_800C624C(arg0);
        return 0;
    case 9:
        func_800C62EC(arg0);
        return 0;
    case 10:
    case 12:
        func_800C5D28(arg0);
        return 0;
    case 11:
        func_800C5F98(arg0);
        return 0;
    case 13:
        func_800C5F98(arg0);
        break;
    default:
        return 0;
    }
    if (arg0->unk5 == 0) {
        func_800C63D4(arg0, 5);
    }
    return 0;
}

void func_800C65A8(void) {
    s32 unused[2]; // never read, but the compiled code only matches the original with it

    SetDefDrawEnv(&D_800FA508[0], 0, 0, 320, 216);
    SetDefDispEnv(&D_800FA5C0[0], 320, 0, 320, 216);
    setRECT(&D_800FA5C0[0].screen, 0, 12, 256, 216);
    SetDefDrawEnv(&D_800FA508[1], 320, 0, 320, 216);
    SetDefDispEnv(&D_800FA5C0[1], 0, 0, 320, 216);
    setRECT(&D_800FA5C0[1].screen, 0, 12, 256, 216);
    ClearOTagR(D_800F1BE8[0].unk0000, BATTLE_OT_LEN);
    D_800FA5F0 = (s32)D_80106000; // the original keeps this address in the word
    D_800FA4F8[0] = 0;
    D_800FA5E8 = &D_800F1BE8[D_800E3F78];
    func_800BAEDC();
}

/**
 * @brief Initialize palette and display state for battle effect.
 *
 * Calls InitGeom to reset state, clears D_800FA504 (2 halfwords),
 * calls SetGeomOffset with dimensions 0xA0 x 0x6C, stores 0x200 to
 * D_800FA500, calls SetGeomScreen with 0x200, sets D_800FA4F8 to 0x11,
 * and sets bit 2 of D_800EEC5C.
 */
void func_800C66E4(void) {
    InitGeom();
    D_800FA504[1] = 0;
    D_800FA504[0] = 0;
    SetGeomOffset(0xA0, 0x6C);
    D_800FA500 = 0x200;
    SetGeomScreen(0x200);
    D_800EEC5C |= BATTLE_STATE_UNK004;
    D_800FA4F8[0] = 0x11;
}

/**
 * @brief Store constant 2 to D_800FA4F8.
 */
void func_800C674C(s32 arg0) {
    *(u8 *)D_800FA4F8 = 2;
}

#ifdef NON_MATCHING
void func_800C675C(void) {
    if (D_800EEC5C & BATTLE_STATE_UNK004) {
        // The ordering table entry is passed on as the start of a P_TAG chain.
        func_800D0970((P_TAG *)&D_800FA5E8->unk0000[2], &D_800FA508[D_800E3F78 ^ 1], D_800E3F7C);
    }
    if (D_800EEC5C & BATTLE_STATE_UNK008) {
        VSync(1);
        DrawSync(0);
        VSync(1);
    }
    if (D_800EEC5C & BATTLE_STATE_UNK004) {
        func_800D09F0(D_800E3F7C, &D_800FA5C0[D_800E3F78 ^ 1], &D_800FA508[D_800E3F78 ^ 1], &D_800FA508[D_800E3F78]);
        D_800E3F80 = VSync(1);
        if (D_800FA4F8[0] != 0) {
            if (D_800FA4F8[0] > FUNC_800C675C_FADE_STEP) {
                D_800FA4F8[0] -= FUNC_800C675C_FADE_STEP;
            } else {
                SetDispMask(D_800FA4F8[0] & 1);
                D_800FA4F8[0] = 0;
            }
        }
        ClearImage(&D_800FA508[D_800E3F78 ^ 1].clip, 0, 0, 0);
    }
    func_800B3330();
    func_800C45FC();
    if (D_800EEC5C & BATTLE_STATE_UNK008) {
        func_800BAEE8();
        SetDrawStp(&D_800F1B98, 1);
        DrawPrim(&D_800F1B98);
        DrawSync(0);
    }
    if (D_800EEC5C & BATTLE_STATE_UNK004) {
        DrawOTag(&D_800F1BE8[D_800E3F78].unk0000[BATTLE_OT_LEN - 1]);
        SetGeomScreen(D_800FA500);
        SetGeomOffset(D_800FA504[0] + BATTLE_SCREEN_CENTER_X, D_800FA504[1] + BATTLE_SCREEN_CENTER_Y);
        D_800FA504[1] = 0;
        D_800FA504[0] = 0;
    }
    D_800E3F78 ^= 1;
    ClearOTagR(D_800F1BE8[D_800E3F78].unk0000, BATTLE_OT_LEN);
    // D_800FA5F0 and D_800FA4FC keep these buffer addresses as words, as the original does.
    if (D_800EEC5C & BATTLE_STATE_UNK080) {
        D_800FA5F0 = (s32)PSX_RAM(u8, 0x801A0000) + D_800E3F78 * FUNC_800C675C_BUF_SIZE_UNK080;
        D_800FA4FC = D_800FA5F0 + FUNC_800C675C_BUF_SIZE_UNK080;
    } else {
        D_800FA5F0 = (s32)D_80106000 + D_800E3F78 * FUNC_800C675C_BUF_SIZE;
        D_800FA4FC = D_800FA5F0 + FUNC_800C675C_BUF_SIZE;
    }
    D_800FA5E8 = &D_800F1BE8[D_800E3F78];
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object14", func_800C675C);
#endif

/**
 * @brief Compute the difference between D_800FA4FC and D_800FA5F0.
 *
 * @return D_800FA4FC - D_800FA5F0.
 */
s32 func_800C6A8C(void) {
    return D_800FA4FC - D_800FA5F0;
}

static func_800C6AA4_arg2 *func_800C6AA4(P_TAG *arg0, RECT *arg1, func_800C6AA4_arg2 *arg2) {
    SetDrawArea(&arg2->unk0, arg1);
    AddPrim(arg0, &arg2->unk0);
    SetDrawOffset(&arg2->unkC, &arg1->x);
    AddPrim(arg0, &arg2->unkC);
    return arg2 + 1;
}

/**
 * @brief Look up a word from the D_800E662C array.
 *
 * @param a0 Array index.
 * @return The word at D_800E662C[a0].
 */
s32 *func_800C6B1C(s32 a0) {
    return D_800E662C[a0];
}

void func_800C6B38(s32 arg0, s32 arg1, s32 arg2) {
    TILE *tile;
    u32 colour;
    s32 xy;
    s32 i;
    u32 wh;

    /**
     * The colour, the position and the size are each stored as one word, as the
     * original does. setTile, setRGB0 and setXY0 store bytes and halfwords and
     * don't match, so only the length is set on its own.
     */
    colour = (arg0 & 0xFF) | ((arg1 & 0xFF) << 8) | ((arg2 & 0xFF) << 16) | (FUNC_800C6B38_TILE_CODE << 24);
    xy = 0;
    wh = (FUNC_800C6B38_STRIP_H << 16) | BATTLE_SCREEN_CENTER_X;
    // D_800FA5F0 stays an s32 because other battle code adds byte counts to it and subtracts it from an address.
    tile = (TILE *)D_800FA5F0;
    for (i = 0; i < FUNC_800C6B38_STRIPS; i++) {
        setlen(tile, 3);
        setSprtRGBC(tile, colour);
        *(u32 *)&tile->x0 = xy; // x0 in the low half, y0 in the high half
        setSprtWH(tile, wh);
        addPrim(D_800FA5E8->ot, tile);
        tile++;
        setlen(tile, 3);
        setSprtRGBC(tile, colour);
        *(u32 *)&tile->x0 = xy | BATTLE_SCREEN_CENTER_X;
        setSprtWH(tile, wh);
        addPrim(D_800FA5E8->ot, tile);
        tile++;
        xy += FUNC_800C6B38_STRIP_H << 16;
    }
    D_800FA5F0 = (s32)tile;
}

static s32 func_800C6C44(func_800C6C44_arg0 *arg0) {
    s32 frame = arg0->unkC;
    s32 param = arg0->unk1C;
    s16 packed = arg0->unkE;
    s32 value;
    s32 n;

    n = packed & 0xF;
    if (frame < n) {
        value = param / n * frame;
    } else {
        frame -= n;
        n = (packed >> 4) & 0xF;
        if (frame < n) {
            value = param;
        } else {
            frame -= n;
            n = (packed >> 8) & 0xF;
            if (frame < n) {
                value = param - param / n * frame;
            } else {
                value = -1;
            }
        }
    }

    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        return 0;
    }

    arg0->unkC++;
    if (value >= 0) {
        func_800C6B38(value & 0xFF, value & 0xFF, value & 0xFF);
        return 0;
    }
    return 2;
}

extern u8 D_800FB408[];

/**
 * @brief Allocate a particle entry and store packed type + parameter.
 *
 * Allocates an entry from D_800FB408 with callback func_800C6C44,
 * packs a0, a1, a2 into a 16-bit value (a0 | a1<<4 | a2<<8),
 * stores it at offset 0xE, clears offset 0xC, and stores a3 at 0x1C.
 *
 * @param a0 Low nibble of packed type.
 * @param a1 Mid nibble of packed type (shifted left 4).
 * @param a2 High byte of packed type (shifted left 8).
 * @param a3 Parameter stored at offset 0x1C.
 */
void func_800C6D3C(s32 a0, s32 a1, s32 a2, s32 a3) {
    u8 *entry = (u8 *)func_800B2A84(D_800FB408, func_800C6C44);
    s32 packed = a0 | (a1 << 4) | (a2 << 8);
    *(u16 *)(entry + 0xC) = 0;
    *(u16 *)(entry + 0xE) = packed;
    *(u16 *)(entry + 0x1C) = a3;
}

/**
 * @brief Set every screen tint to @p colour at @p level.
 *
 * @param level  How far each tint has come up; @ref func_800B9078 steps it.
 * @param colour The three colour bytes, written together as one word.
 */
static void func_800C6DB4(s32 level, s32 colour) {
    s32 i = 0;
    BattleTint *base = D_800EF738;
    u32 *rgb = (u32 *)&base->r;
    BattleTint *tint = base;

    do {
        tint->level = level;
        *rgb = colour;
        rgb += sizeof(BattleTint) / sizeof(u32);
        i++;
        tint++;
    } while (i < 4);
}

void func_800C6DEC(BattleEffectSlot *arg0, SVECTOR *arg1) {
    SVECTOR top;

    func_800B3960(arg0, 0xF0, 0, &top);
    func_800B3960(arg0, 0xF1, 0, arg1);
    arg1->vx = (arg1->vx + top.vx) / 2;
    arg1->vy = (arg1->vy + top.vy) / 2;
    arg1->vz = (arg1->vz + top.vz) / 2;
    arg1->pad = arg0->unk024;
}

s32 func_800C6EAC(VECTOR *arg0, VECTOR *arg1, VECTOR *arg2) {
    s32 dot;
    VECTOR unused; // never used, but the compiled code only matches the original with it
    s32 angle;

    dot = (arg0->vx * arg1->vx + arg0->vy * arg1->vy + arg0->vz * arg1->vz) >> 12;
    OuterProduct12(arg0, arg1, arg2);
    angle = ratan2(SquareRoot12((arg2->vx * arg2->vx + arg2->vy * arg2->vy + arg2->vz * arg2->vz) >> 12), dot);
    VectorNormal(arg2, arg2);
    return angle;
}

void func_800C6F88(s32 arg0, MATRIX *arg1, VECTOR *arg2) {
    s32 sin;
    s32 cos;
    s32 x;
    s32 y;
    s32 z;
    s32 x2;
    s32 y2;
    s32 z2;
    s32 d;

    sin = rsin(arg0);
    cos = rcos(arg0);
    x = arg2->vx;
    y = arg2->vy;
    z = arg2->vz;
    d = ONE - cos;
    x2 = (x * x) >> 12;
    y2 = (y * y) >> 12;
    z2 = (z * z) >> 12;
    arg1->m[0][0] = x2 + (((ONE - x2) * cos) >> 12);
    arg1->m[0][1] = ((((x * y) >> 12) * d) >> 12) - ((z * sin) >> 12);
    arg1->m[0][2] = ((((x * z) >> 12) * d) >> 12) + ((y * sin) >> 12);
    arg1->m[1][0] = ((((x * y) >> 12) * d) >> 12) + ((z * sin) >> 12);
    arg1->m[1][1] = y2 + (((ONE - y2) * cos) >> 12);
    arg1->m[1][2] = ((((y * z) >> 12) * d) >> 12) - ((x * sin) >> 12);
    arg1->m[2][0] = ((((x * z) >> 12) * d) >> 12) - ((y * sin) >> 12);
    arg1->m[2][1] = ((((y * z) >> 12) * d) >> 12) + ((x * sin) >> 12);
    arg1->m[2][2] = z2 + (((ONE - z2) * cos) >> 12);
}

void func_800C7134(s32 arg0, SVECTOR *arg1, VECTOR *arg2) {
    s32 count = arg0 - 1;
    s32 coef;
    s32 i;

    for (i = 0; i <= count; i++) {
        if (i == 0) {
            coef = 1;
        } else if (i == 1) {
            coef = count;
        } else {
            coef = coef * (count - i + 1) / i;
        }
        arg2[i].vx = arg1[i].vx * coef;
        arg2[i].vy = arg1[i].vy * coef;
        arg2[i].vz = arg1[i].vz * coef;
    }
}

void func_800C71D8(s32 arg0, func_800C71D8_arg1 *arg1, SVECTOR *arg2, s32 arg3) {
    s32 count = arg0 - 1;
    s32 factor = arg3;
    s32 u;
    s32 i;

    arg1->unkC0[0].vx = arg1->unk0[0].vx;
    arg1->unkC0[0].vy = arg1->unk0[0].vy;
    arg1->unkC0[0].vz = arg1->unk0[0].vz;
    for (i = 1; i <= count; i++) {
        arg1->unkC0[i].vx = arg1->unk0[i].vx * factor >> 12;
        arg1->unkC0[i].vy = arg1->unk0[i].vy * factor >> 12;
        arg1->unkC0[i].vz = arg1->unk0[i].vz * factor >> 12;
        factor = factor * arg3 >> 12;
    }
    arg1->unk180.vx = arg1->unkC0[count].vx;
    arg1->unk180.vy = arg1->unkC0[count].vy;
    arg1->unk180.vz = arg1->unkC0[count].vz;
    u = ONE - arg3;
    factor = u;
    for (i = count - 1; i >= 0; i--) {
        arg1->unk180.vx += arg1->unkC0[i].vx * factor >> 12;
        arg1->unk180.vy += arg1->unkC0[i].vy * factor >> 12;
        arg1->unk180.vz += arg1->unkC0[i].vz * factor >> 12;
        factor = factor * u >> 12;
    }
    arg2->vx = arg1->unk180.vx;
    arg2->vy = arg1->unk180.vy;
    arg2->vz = arg1->unk180.vz;
}
