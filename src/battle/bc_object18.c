#include "common.h"
#include "gamestate.h"
#include "battle.h"
#include "battle/bc_object1.h"
#include "battle/bc_object3.h"
#include "battle/bc_object4.h"
#include "battle/bc_object16.h"
#include "battle/bc_object17.h"
#include "battle/bc_object18.h"
#include "battle/bc_object19.h"
#include "battle/bc_object20.h"
#include "battle/bc_object21.h"
#include "battle/bc_object22.h"
#include "battle_results/number.h"
#include "ui/display.h"
#include "game.h"
#include "kernel.h"
#include "snd_sfx.h"
#include "psxsdk/libetc.h"
#include "ui/text.h"
#include "ui/window.h"

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ u16 unk8;
} D_80102E40_Entry;

#define D_80102E40_ENTRY_UNK2_FLAG_80 0x80

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ u8 unk6;
    /** 0x07 */ u8 unk7;
} D_80103240_Struct;

extern D_80102E40_Entry D_80102E40[];
extern s32 D_80102E70;
extern u8 D_80102E78[];
extern D_80103240_Struct D_80103240;
extern u8 D_8007873E[];
void func_800D33F8(void);
TSPRT *func_800D3A00(u32 *arg0, TSPRT *arg1);
void func_800D3D4C(s32 arg0, s32 arg1);
s32 func_800D5F98(void);
void func_800D636C(void);
// No parameter list: func_800D4294's default case calls it with three arguments, and the
// original leaves the fourth register as it was. A full prototype can't match that call.
void func_800D674C();
static BattleCommandArgument *func_800D6AC8(s32 index);
TSPRT *func_800D37D8(u32 *arg0, TSPRT *arg1, D_80103240_Struct *arg2);

typedef struct {
    /** 0x00 */ u8 pad00[0x14];
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u8 pad16[0x1E];
    /** 0x34 */ RECT unk34;
} func_800D33F8_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x21];
    /** 0x21 */ u8 unk21;
    /** 0x22 */ u8 pad22;
    /** 0x23 */ u8 unk23;
    /** 0x24 */ u8 pad24[0x10];
    /** 0x34 */ RECT unk34;
    /** 0x3C */ RECT unk3C;
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
} func_800D3A00_scratch;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u8 pad4[0x38];
    /** 0x3C */ RECT unk3C;
} func_800D37D8_scratch;

#define FUNC_800D33F8_FLAG_14_80 0x80
#define FUNC_800D33F8_UNK1000 0x1000
#define FUNC_800D33F8_UNK199 0x199
#define FUNC_800D33F8_UNK155 0x155

#define FUNC_800D475C_STATUSES (BATTLE_STATUS_DOUBLE | BATTLE_STATUS_TRIPLE)
#define FUNC_800D475C_BUTTONS (PADLup | PADLright | PADLdown | PADLleft | PADRup | PADRdown)

#define FUNC_800D4294_UNK20 0x20
#define FUNC_800D4294_UNK10 0x10
#define FUNC_800D4294_UNK4 4

TSPRT *func_800D568C(u32 *arg0, TSPRT *arg1, D_80103308_Struct *arg2);
TSPRT *func_800D67B8(u32 *arg0, TSPRT *arg1, void *arg2, s32 arg3);

typedef struct {
    /** 0x0 */ union {
        /** 0x0 */ u32 word;
        /** 0x0 */ u16 half[2];
    } unk0;
    /** 0x4 */ union {
        /** 0x4 */ u32 word;
        /** 0x4 */ u16 half[2];
    } unk4;
} D_80102F30_Struct;

extern D_80102F30_Struct D_80102F30;

#define FUNC_800D5580_FLAG_2C_2 0x02
#define FUNC_800D5580_FLAG_3_2 0x02
#define FUNC_800D5580_FLAG_3_4 0x04
#define FUNC_800D5580_FLAG_3_20 0x20

#define FUNC_800D5840_FLAG_3_4 0x04

#define FUNC_800D4630_FLAG_3_2 0x02
#define FUNC_800D4630_FLAG_3_8 0x08
#define FUNC_800D4630_FLAG_3_10 0x10

#define FUNC_800D5E48_FLAG_1E_1 0x1
#define FUNC_800D5E48_FLAG_1E_800 0x800

#define FUNC_800D5F98_FLAG_10_1 0x1
#define FUNC_800D5F98_FLAG_10_2 0x2
#define FUNC_800D5F98_FLAG_10_4 0x4
#define FUNC_800D5F98_FLAG_10_8 0x8

#define FUNC_800D60A0_FLAG_1E_1 0x1

#define FUNC_800D60F4_FLAG_1E_1 0x1
#define FUNC_800D60F4_FLAG_1E_20 0x20
#define FUNC_800D60F4_FLAG_1E_800 0x800

typedef struct {
    /** 0x00 */ u8 pad0[0x1E];
    /** 0x1E */ u16 unk1E;
} func_800D6294_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x2D];
    /** 0x2D */ u8 unk2D;
} func_800D3EE8_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x2D];
    /** 0x2D */ u8 unk2D;
} func_800D4038_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x1C];
    /** 0x1C */ u16 unk1C;
    /** 0x1E */ u8 pad1E[0xF];
    /** 0x2D */ u8 unk2D;
} func_800D3F78_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x10];
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u8 pad16[0xA];
    /** 0x20 */ union {
        /** 0x0 */ u32 word;
        struct {
            /** 0x0 */ u8 pad0;
            /** 0x1 */ u8 unk21;
        } bytes;
    } unk20;
    /** 0x24 */ u8 pad24[7];
    /** 0x2B */ s8 unk2B;
    /** 0x2C */ u8 pad2C;
    /** 0x2D */ s8 unk2D;
    /** 0x2E */ u8 pad2E[6];
    /** 0x34 */ RECT unk34;
} func_800D475C_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x2B];
    /** 0x2B */ s8 unk2B;
} func_800D5B3C_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x21];
    /** 0x21 */ u8 unk21;
    /** 0x22 */ u8 pad22;
    /** 0x23 */ u8 unk23;
    /** 0x24 */ u8 pad24[0x10];
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ s16 unk3A;
} func_800D568C_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x2C];
    /** 0x2C */ u8 unk2C;
    /** 0x2D */ u8 pad2D[7];
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
    /** 0x38 */ u8 pad38[0xC];
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
} func_800D5580_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x2B];
    /** 0x2B */ s8 unk2B;
    /** 0x2C */ u8 pad2C;
    /** 0x2D */ u8 unk2D;
} func_800D674C_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x34];
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
} func_800D67B8_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x34];
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
    /** 0x38 */ u8 pad38[0xC];
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
} func_800D6938_scratch;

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
} func_800D69BC_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x10];
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ u8 pad1C[2];
    /** 0x1E */ u16 unk1E;
} func_800D5E48_scratch;

typedef struct func_800D5E48_entry {
    /** 0x00 */ void (*unk00)(struct func_800D5E48_entry *);
    /** 0x04 */ u8 pad04[0x10];
} func_800D5E48_entry;

typedef struct {
    /** 0x00 */ u8 pad00[0x1E];
    /** 0x1E */ u16 unk1E;
} func_800D60A0_scratch;

typedef struct func_800D60F4_entry {
    /** 0x00 */ s32 unk00;
    /** 0x04 */ s32 unk04;
    /** 0x08 */ TSPRT *(*unk08)(u32 *, TSPRT *, struct func_800D60F4_entry *, s32);
    /** 0x0C */ s32 unk0C;
    /** 0x10 */ s8 unk10;
    /** 0x11 */ s8 unk11;
    /** 0x12 */ s8 unk12;
    /** 0x13 */ s8 unk13;
} func_800D60F4_entry;

typedef struct {
    /** 0x00 */ u8 pad00[0x1E];
    /** 0x1E */ u16 unk1E;
    /** 0x20 */ u8 pad20;
    /** 0x21 */ u8 unk21;
} func_800D60F4_scratch;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u8 pad04[8];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ u32 unk10;
} func_800D5F98_entry;

typedef struct {
    /** 0x00 */ u8 pad00[0x21];
    /** 0x21 */ u8 unk21;
    /** 0x22 */ u8 pad22[0x26];
    /** 0x48 */ func_800D5F98_entry unk48[2];
} func_800D5F98_scratch;

typedef struct func_800D6294_entry {
    /** 0x00 */ s32 unk00;
    /** 0x04 */ u8 unk04[4];
    /** 0x08 */ s32 unk08;
    /** 0x0C */ void *(*unk0C)(P_TAG *, void *, struct func_800D6294_entry *);
    /** 0x10 */ s8 unk10;
    /** 0x11 */ s8 unk11;
    /** 0x12 */ u8 unk12;
    /** 0x13 */ u8 unk13;
} func_800D6294_entry;

typedef struct {
    /** 0x00 */ u8 pad00[0x10];
    /** 0x10 */ s8 unk10;
    /** 0x11 */ s8 unk11;
    /** 0x12 */ u8 unk12;
    /** 0x13 */ s8 unk13;
} func_800D5D08_entry;

typedef struct {
    /** 0x00 */ u8 pad00[0x23];
    /** 0x23 */ u8 unk23;
    /** 0x24 */ u8 pad24[0x10];
    /** 0x34 */ RECT unk34;
} func_800D5840_scratch;

typedef struct {
    /** 0x00 */ u8 pad00[0x12];
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u8 pad16[6];
    /** 0x1C */ u16 unk1C;
    /** 0x1E */ u8 pad1E[2];
    /** 0x20 */ u8 unk20;
    /** 0x21 */ u8 unk21;
    /** 0x22 */ u8 pad22[9];
    /** 0x2B */ s8 unk2B;
    /** 0x2C */ u8 pad2C;
    /** 0x2D */ s8 unk2D;
} func_800D636C_scratch;

// D_801032A0 seen by func_800D636C: the first word, a function pointer in D_801032A0_Struct,
// holds a step number here, and the byte at 0x04 is read signed.
typedef struct {
    /** 0x00 */ s32 unk00;
    /** 0x04 */ s8 unk04;
    /** 0x05 */ u8 unk05;
    /** 0x06 */ u8 unk06;
    /** 0x07 */ u8 unk07;
} func_800D636C_view;

#define FUNC_800D636C_FLAG_12_40 0x40
#define FUNC_800D636C_FLAG_14_10 0x10
#define FUNC_800D636C_FLAG_14_20 0x20

#define FUNC_800D3F78_FLAG_1C_4 0x04

#define FUNC_800D3344_BIT_COUNT 64

static s32 func_800D3344(D_80103420_Struct *arg0);
static s32 func_800D4134(D_80103308_Struct *arg0, s32 arg1);

static s32 func_800D4630(D_80103308_Struct *arg0, BattleCommand *arg1, D_80103420_Struct *arg2);

static TSPRT *func_800D3734(u32 *arg0, TSPRT *arg1, D_80103420_Struct *arg2, s32 arg3, s32 arg4, s32 arg5);

/**
 * @brief Initialize 3 entries in D_80103420 table and register task handlers.
 *
 * Calls func_800D18B0 to prepare, then iterates 3 entries in D_80103420
 * (stride 0x6C each) calling func_800D3044 for each. Registers func_800D1A20
 * and func_800D2F14 as task handlers for slot 7, sets slot 7 mode to 2,
 * then calls func_800D1A20.
 */
void func_800D325C(void) {
    // Walks a pointer because indexing D_80103420 loads its address after the first call.
    D_80103420_Struct *entry = D_80103420;
    s32 i;

    func_800D18B0();
    for (i = 0; i < 3; i++) {
        func_800D3044(entry, i);
        entry++;
    }
    func_800D3164();
    func_800D5C28(7, func_800D1A20, func_800D2F14, NULL);
    func_800D5D08(7, 2);
    func_800D1A20();
}

/**
 * @brief Store battle command parameters to D_80103240.
 *
 * Always stores a0 at offset 7. If a0 is zero, clears the
 * D_80103240 halfword. If a0 is non-zero, stores a1 at offset 6.
 *
 * @param a0 Command type (stored at offset 7).
 * @param a1 Command parameter (stored at offset 6 if a0 != 0).
 */
void func_800D32E8(s32 a0, s32 a1) {
    D_80103240.unk7 = a0;
    if (a0 == 0) {
        D_80103240.unk0 = 0;
    } else {
        D_80103240.unk6 = a1;
    }
}

/**
 * @brief Test if a specific bit is set in a 64-bit value.
 *
 * The low 32 bits are at a0+0xC, high 32 bits at a0+0x10.
 *
 * @param a0 Pointer to data containing 64-bit bitfield.
 * @param bit Bit position to test (0-63, masked to 6 bits).
 * @return 1 if bit is set, 0 otherwise.
 */
s32 func_800D330C(D_80103420_Struct *a0, s32 bit) {
    s32 word;
    s32 mask;
    s32 result;
    bit &= 0x3F;
    if (bit >= 32) {
        word = a0->unk10;
        bit &= 0x1F;
    } else {
        word = a0->unkC;
        bit &= 0x1F;
    }
    mask = 1 << bit;
    result = word & mask;
    return result != 0;
}

static s32 func_800D3344(D_80103420_Struct *arg0) {
    s32 start;
    s32 i;
    s32 bit;

    // Written as two statements because arg0->unk52 + 1 in one does not match.
    start = arg0->unk52;
    start++;
    for (i = 0; i < FUNC_800D3344_BIT_COUNT - 1; i++) {
        bit = (start + i) & (FUNC_800D3344_BIT_COUNT - 1);
        if (func_800D330C(arg0, bit)) {
            return bit;
        }
    }
    return arg0->unk52;
}

/**
 * @brief Count the number of set bits in a 32-bit value.
 *
 * @param val Bitmask to count.
 * @return Number of set bits (popcount).
 */
s32 func_800D33C0(s32 val) {
    s32 count = 0;
    s32 i = 0;
    s32 mask = 1;
    do {
        if (val & (mask << i)) {
            count++;
        }
        i++;
    } while (i < 32);
    return count;
}

#ifdef NON_MATCHING
void func_800D33F8(void) {
    func_800D33F8_scratch *spad;
    D_80103240_Struct *state;
    D_80103420_Struct *entry;
    u16 flags;
    s32 found;
    s32 count;
    s32 mask;
    s32 timer;
    s32 mode;
    s32 i;

    spad = (func_800D33F8_scratch *)getScratchAddr(0xE4);
    state = &D_80103240;
    entry = D_80103420;
    flags = spad->unk14;
    if (state->unk7 != 0) {
        timer = state->unk0 + FUNC_800D33F8_UNK199;
        if (timer >= FUNC_800D33F8_UNK1000) {
            timer = FUNC_800D33F8_UNK1000;
            mode = 2;
        } else {
            mode = 3;
        }
        func_800D5D08(5, mode);
        state->unk0 = timer;
        state->unk2 = timer;
    } else {
        state->unk0 = 0;
        state->unk4 = 0;
    }
    if (state->unk4 != 0) {
        state->unk4 -= FUNC_800D33F8_UNK155;
        func_800D5DD8(7);
        if (state->unk4 < 0) {
            state->unk4 = 0;
        }
    }
    state->unk7 = 0;
    if (state->unk0 != 0) {
        spad->unk34.x = 218;
        spad->unk34.y = 164;
        spad->unk34.w = 94;
        spad->unk34.h = 52;
        func_800D5C60(&spad->unk34);
    }
    if (flags & FUNC_800D33F8_FLAG_14_80) {
        mask = 0;
        found = 0;
        for (i = 0; i < 3; i++) {
            count = 0;
            if (entry[i].unk49 != 0) {
                // mask accumulates across the entries on purpose.
                mask |= entry[i].unkC;
                count = func_800D33C0(mask);
                mask |= entry[i].unk10;
                count += func_800D33C0(mask);
            }
            if (count >= 2) {
                found = 1;
            }
        }
        if (state->unk0 == FUNC_800D33F8_UNK1000 && found != 0) {
            for (i = 0; i < 3; i++) {
                if (entry[i].unk49 != 0) {
                    entry[i].unk53 = entry[i].unk52;
                    entry[i].unk52 = func_800D3344(&entry[i]);
                }
            }
            state->unk4 = FUNC_800D33F8_UNK1000;
        }
    } else if (state->unk0 != 0) {
        for (i = 0; i < 3; i++) {
            if (entry[i].unk49 != 0 && (entry[i].unkC | entry[i].unk10) != 0) {
                if (func_800D330C(&entry[i], entry[i].unk52) == 0) {
                    entry[i].unk52 = func_800D3344(&entry[i]);
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object18", func_800D33F8);
#endif

TSPRT *func_800D365C(u32 *arg0, TSPRT *arg1) {
    D_80103420_Struct *entry;
    s32 i;
    s32 y;

    entry = D_80103420;
    i = 0;
    y = 0;
    for (; i < 3; i++) {
        if (entry->unk49 != 0) {
            arg1 = func_800D1F70(arg0, arg1, entry, 0xE3, y + 0xAC);
            arg1 = func_800D2044(arg0, arg1, entry, 0x103, y + 0xAC);
            y += 0xD;
        }
        entry++;
    }
    return arg1;
}

/**
 * @brief Clamp a0 and call getMenuString with offset.
 *
 * If a0 >= 0x20, subtracts 0x10 to wrap it back. Then calls
 * getMenuString with the adjusted value plus 0x39.
 *
 * @param a0 Input index, clamped if >= 0x20.
 */
u8 *func_800D3708(s32 a0) {
    if (a0 >= 0x20) {
        a0 -= 0x10;
    }
    return getMenuString(a0 + 0x39);
}

static TSPRT *func_800D3734(u32 *arg0, TSPRT *arg1, D_80103420_Struct *arg2, s32 arg3, s32 arg4, s32 arg5) {
    u32 word;
    s32 bit;

    // Written as two statements because masking arg5 in one assignment does not match.
    bit = arg5;
    if (arg5 >= 0x20) {
        word = arg2->unk10;
    } else {
        word = arg2->unkC;
    }
    bit &= 0x1F;
    if (word & (1 << bit)) {
        arg1 = func_800CEE34(arg0, arg1, arg3, arg4, func_800D3708(arg5), 7);
    }
    return arg1;
}

#ifdef NON_MATCHING
TSPRT *func_800D37D8(u32 *arg0, TSPRT *arg1, D_80103240_Struct *arg2) {
    func_800D37D8_scratch *spad;
    D_80103420_Struct *entry;
    TSPRT *prim;
    s32 value;
    s32 fade;
    s32 base;
    s32 offset;
    s32 i;

    spad = (func_800D37D8_scratch *)getScratchAddr(0xE4);
    prim = func_800CF2D0(arg0, arg1);
    base = 0xE0;
    value = arg2->unk4;
    if (value != 0) {
        fade = g_animCurveFadeOut[value / 64] * 86 / 64;
        base = fade + 0xE0;
        if (fade >= 6) {
            offset = 0;
            for (i = 0; i < 3; i++) {
                entry = &D_80103420[i];
                if (entry->unk49 != 0) {
                    prim = func_800D3734(arg0, prim, entry, 0xE0, offset + 0xAD, entry->unk53);
                    offset += 0xD;
                }
            }
            spad->unk3C.x = 0xDA;
            spad->unk3C.y = 0xA4;
            spad->unk3C.w = fade;
            spad->unk3C.h = 0x34;
            prim = (TSPRT *)func_800CEFA0(arg0, (DR_AREA *)prim, &spad->unk3C);
        }
        spad->unk3C.x = base - 6;
        spad->unk3C.y = 0xA4;
        spad->unk3C.w = 8;
        spad->unk3C.h = 0x34;
        prim = (TSPRT *)func_8002B3A0(arg0, (DR_AREA *)prim, &spad->unk3C, spad->unk0, WINDOW_FRAME_LEFT);
    }
    offset = 0;
    for (i = 0; i < 3; i++) {
        entry = &D_80103420[i];
        if (entry->unk49 != 0) {
            prim = func_800D3734(arg0, prim, entry, base, offset + 0xAD, entry->unk52);
            offset += 0xD;
        }
    }
    spad->unk3C.x = 0xDA;
    spad->unk3C.y = 0xA4;
    spad->unk3C.w = 0x58;
    spad->unk3C.h = 0x34;
    return (TSPRT *)func_800CEFA0(arg0, (DR_AREA *)prim, &spad->unk3C);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object18", func_800D37D8);
#endif

#ifdef NON_MATCHING
TSPRT *func_800D3A00(u32 *arg0, TSPRT *arg1) {
    func_800D3A00_scratch *spad;
    D_80103240_Struct *state;
    D_80103420_Struct *entry;
    u32 *ot;
    u16 saved[3];
    s32 count;
    s32 i;

    spad = (func_800D3A00_scratch *)getScratchAddr(0xE4);
    state = &D_80103240;
    entry = D_80103420;
    if (spad->unk21 != 0) {
        state->unk2 = state->unk0;
    }
    count = state->unk2;
    if (count == 0) {
        for (i = 0; i < 3; i++) {
            entry[i].unk52 = 0;
        }
        return arg1;
    }
    ot = &arg0[2];
    spad->unk46 = 0;
    if (state->unk6 != 0) {
        spad->unk44 = 0x52;
        arg1 = func_800CEDF8(ot, arg1, 218, 164);
        arg1 = func_800D37D8(ot, arg1, state);
    } else {
        spad->unk44 = 0x5B;
        arg1 = func_800CEDF8(ot, arg1, 218, 164);
        arg1 = func_800D365C(ot, arg1);
    }
    spad->unk34.x = 218;
    spad->unk34.y = 164;
    spad->unk34.w = 94;
    spad->unk34.h = 52;
    spad->unk23 = 8;
    for (i = 0; i < 3; i++) {
        saved[i] = entry[i].unk46;
    }
    if (count < 0) {
        count = 0;
    } else if (count > 0x1000) {
        count = 0x1000;
    }
    arg1 = func_800CF1C0(ot, arg1, count, 0);
    for (i = 0; i < 3; i++) {
        entry[i].unk46 = saved[i];
    }
    func_800D2EF4(&spad->unk3C);
    return arg1;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object18", func_800D3A00);
#endif

/**
 * @brief Initialize D_80103240 struct and register task handler.
 *
 * Zeros all fields of the D_80103240 state struct, then registers
 * func_800D33F8 and func_800D3A00 as task handlers via func_800D5C28,
 * and calls func_800D33F8 to start processing.
 */
void func_800D3BB8(void) {
    D_80103240.unk7 = 0;
    D_80103240.unk6 = 0;
    D_80103240.unk0 = 0;
    D_80103240.unk2 = 0;
    D_80103240.unk6 = 0;
    D_80103240.unk4 = 0;
    func_800D5C28(5, func_800D33F8, func_800D3A00, NULL);
    func_800D33F8();
}

/**
 * @brief Compute pointer into entity table from D_80103308 fields.
 *
 * Reads entity index from D_80103308+0x14 and sub-index from D_80103308+0x13,
 * then returns D_8007873E + entity_index * 464 + sub_index * 4.
 *
 * @return Computed entity field pointer.
 */
/**
 * @brief Get entity field pointer from D_80103308 config.
 *
 * Reads the signed entity index from D_80103308+0x14 and the unsigned
 * sub-field index from D_80103308+0x13. Returns pointer into
 * D_8007873E at index * 464 + sub * 4.
 *
 * @return Pointer to entity field (as integer).
 */
BattleCommand *func_800D3C14(void) {
    return &g_battleChars.chars[D_80103308.unk14].abilityCommands[D_80103308.unk13];
}

D_80102E40_Entry *func_800D3C50(void) {
    return D_80102E40;
}

/**
 * @brief Read word at offset 4 from entry in D_80102E40 table.
 *
 * @param index Entry index (stride 12).
 * @return Word at offset 4 of the entry.
 */
s32 func_800D3C5C(s32 index) {
    D_80102E40_Entry *base = func_800D3C50();
    return base[index].unk4;
}

/**
 * @brief Read halfword at offset 2 from entry in D_80102E40 table.
 *
 * @param index Entry index (stride 12).
 * @return Halfword at offset 2 of the entry.
 */
u16 func_800D3C98(s32 index) {
    D_80102E40_Entry *base = func_800D3C50();
    return base[index].unk2;
}

/**
 * @brief Read halfword at offset 8 from entry in D_80102E40 table.
 *
 * @param index Entry index (stride 12).
 * @return Halfword at offset 8 of the entry.
 */
u16 func_800D3CD4(s32 index) {
    D_80102E40_Entry *base = func_800D3C50();
    return base[index].unk8;
}

/**
 * @brief Clear D_80102E70 to zero.
 */
void func_800D3D10(void) {
    D_80102E70 = 0;
}

/**
 * @brief Decrement D_80102E70 if it is positive.
 */
void func_800D3D1C(void) {
    s32 val = D_80102E70;
    if (val > 0) {
        D_80102E70 = val - 1;
    }
}

/**
 * @brief Return the word value at D_80102E70.
 *
 * @return Current value of D_80102E70.
 */
s32 func_800D3D3C(void) {
    return D_80102E70;
}

#ifdef NON_MATCHING
void func_800D3D4C(s32 arg0, s32 arg1) {
    D_80102E40_Entry *entry;
    s32 i;

    entry = func_800D3C50();
    for (i = 0; i < D_80102E70; i++) {
        func_800A5F24(arg1 != 0 ? i : 0, arg0, entry[i].unk0, entry[i].unk1, entry[i].unk2 & ~D_80102E40_ENTRY_UNK2_FLAG_80);
    }
    func_800D3D10();
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object18", func_800D3D4C);
#endif

/**
 * @brief Call func_800D3D4C with a1 = 1.
 *
 * @param a0 First argument passed through.
 */
void func_800D3E18(s32 a0) {
    func_800D3D4C(a0, 1);
}

/**
 * @brief Call func_800D3D4C with a1 = 0.
 *
 * @param a0 First argument passed through.
 */
void func_800D3E38(s32 a0) {
    func_800D3D4C(a0, 0);
}

/**
 * @brief Enqueue a sound/effect command into the command buffer.
 *
 * Calls func_800D3C50 to get the buffer base, then stores a new entry
 * at index D_80102E70 (stride 12), incrementing the count. Each entry
 * holds type, channel, value, pointer, and duration fields.
 *
 * @param a0 Command type (byte).
 * @param a1 Channel index (byte).
 * @param a2 Value parameter (halfword).
 * @param a3 Data pointer (word).
 * @param a4 Duration (halfword, 5th arg on stack).
 */
void func_800D3E58(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    D_80102E40_Entry *base = func_800D3C50();
    s32 idx = D_80102E70;
    D_80102E70 = idx + 1;
    base += idx;
    base->unk0 = a0;
    base->unk1 = a1;
    base->unk2 = a2;
    base->unk4 = a3;
    base->unk8 = a4;
}

#ifdef NON_MATCHING
void func_800D3EE8(void) {
    func_800D3EE8_scratch *spad;
    s32 index;

    spad = (func_800D3EE8_scratch *)getScratchAddr(0xE4);
    D_80103308.unk2B = 0x13;
    spad->unk2D = 4;
    D_80103338 = NULL;
    func_800CED0C(0);
    index = D_80103308.unk14;
    D_80103308.unk24 = 0;
    D_80103308.unk18 = 0;
    if (index >= 0) {
        D_80103308.unk04 = &g_battleChars.chars[index].abilityCommands[0];
        D_80103308.unk08 = &g_battleChars.chars[index].limitBreakCommand;
    }
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object18", func_800D3EE8);
#endif

void func_800D3F70(void) {
}

#ifdef NON_MATCHING
void func_800D3F78(void) {
    func_800D3F78_scratch *spad;
    s32 index;

    spad = (func_800D3F78_scratch *)getScratchAddr(0xE4);
    D_80103308.unk2B = 0x17;
    D_80103308.unk24 = 0;
    spad->unk1C &= ~FUNC_800D3F78_FLAG_1C_4;
    D_80103338 = NULL;
    spad->unk2D = 4;
    D_80103338 = NULL;
    func_800D0760(0, 0, 0, -1);
    func_800D5C28(2, NULL, NULL, NULL);
    func_800CED0C(0);
    index = D_80103308.unk14;
    if (index >= 0) {
        D_80103308.unk04 = &g_battleChars.chars[index].abilityCommands[0];
        D_80103308.unk08 = &g_battleChars.chars[index].limitBreakCommand;
    }
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object18", func_800D3F78);
#endif

#ifdef NON_MATCHING
void func_800D4038(s32 arg0) {
    func_800D4038_scratch *spad;

    spad = (func_800D4038_scratch *)getScratchAddr(0xE4);
    D_80103308.unk14 = arg0;
    spad->unk2D = 4;
    D_80103338 = NULL;
    func_800D0760(0, 0, 0, -1);
    D_80103338 = NULL;
    D_80103308.unk15 = -2;
    D_80103308.unk10 = 0;
    D_80103308.unk2B = 0;
    D_80103308.unk24 = 0;
    D_80103308.unk1A = 0;
    D_80103308.unk18 = 0;
    if (arg0 < 0) {
        func_800CF33C();
    }
    func_800D5D84(4);
    func_800D5D84(3);
    func_800D5C28(2, NULL, NULL, NULL);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object18", func_800D4038);
#endif

/**
 * @brief Read battle state value or return -1.
 *
 * If the halfword at D_80103308+0x10 equals 0x1000, returns the
 * signed byte at D_80103308+0x14. Otherwise returns -1.
 *
 * @return Battle state byte or -1.
 */
s32 func_800D40EC(void) {
    if (D_80103308.unk10 == 0x1000) {
        return D_80103308.unk14;
    }
    return -1;
}

/**
 * @brief Read battle state value or return -1 (zero check).
 *
 * If the halfword at D_80103308+0x10 is non-zero, returns the
 * signed byte at D_80103308+0x14. Otherwise returns -1.
 *
 * @return Battle state byte or -1.
 */
s32 func_800D4110(void) {
    if (D_80103308.unk10 != 0) {
        return D_80103308.unk14;
    }
    return -1;
}

static s32 func_800D4134(D_80103308_Struct *arg0, s32 arg1) {
    u32 max;
    u32 width;
    s32 i;

    max = 0;
    func_800A2360(arg1);
    arg0->unk2A = func_800A9370(arg1);
    for (i = 0; i < 4; i++) {
        width = getFirstLineWidth(getBattleCommandName(arg0->unk04[i].commandId));
        if (max < width) {
            max = width;
        }
        if (arg0->unk04[i].flags & BTL_CMD_LIMIT_READY) {
            width = getFirstLineWidth(getBattleCommandName(arg0->unk08->commandId));
            if (max < width) {
                max = width;
            }
        }
    }
    max = (max + 27) / 2 * 2;
    return max;
}

/**
 * @brief Clear 21 bytes in a structure (offsets 0x54-0x68).
 *
 * Zeroes 16 bytes at a0+0x54, 4 bytes at a0+0x64, and 1 byte at a0+0x68
 * using two countdown loops and a final store.
 *
 * @param a0 Base pointer to structure.
 */
void func_800D422C(D_80103420_Struct *a0) {
    s32 i;

    for (i = 0; i < 16; i++) {
        a0->unk54[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        a0->unk64[i] = 0;
    }
    a0->unk68 = 0;
}

/**
 * @brief Conditionally call func_800D422C based on the cursor config flag.
 *
 * If @ref CONFIG_CURSOR is clear, calls func_800D422C
 * with the passed pointer.
 *
 * @param a0 Base pointer passed through to func_800D422C.
 */
void func_800D4264(D_80103420_Struct *a0) {
    if ((g_gameState.config.flags & CONFIG_CURSOR) == 0) {
        func_800D422C(a0);
    }
}

s32 func_800D4294(D_80103308_Struct *arg0, BattleCommand *arg1) {
    s32 result;
    s32 value;
    s32 target;
    s32 mask;
    s32 sub;
    s32 i;
    s32 bit;
    s32 flags;
    s32 flag1A;
    s32 id;
    s32 a3;

    result = 0;
    if (arg0->unk1A != 0 && (arg1->flags & BTL_CMD_LIMIT_READY)) {
        arg1 = arg0->unk08;
        arg0->unk1A = D_80103308_UNK1A_UNK40;
    } else {
        arg0->unk1A = 0;
    }
    func_800D5D08(4, 2);
    func_800D5D08(3, 2);
    if (!(arg1->flags & BTL_CMD_UNAVAILABLE) && arg1->commandId != 0) {
        sub = arg1->subMenuFlags & SUB_MENU_MASK;
        target = arg1->targetInfo;
        if (arg1->subMenuFlags & SUB_MENU_NONE) {
            flag1A = arg0->unk1A != 0;
            flags = arg1->flags;
            if (target & TARGET_INFO_NO_CURSOR) {
                mask = func_800DA62C(flags & BTL_CMD_TARGETS_KO);
                if (target & TARGET_INFO_ENEMY_SIDE) {
                    bit = 1 << 3;
                    for (i = 3; i < 7; i++) {
                        // Testing mask & (1 << i) directly compiles to a shift of mask instead.
                        value = 1 << i;
                        if (mask & value) {
                            // The original shifts i by itself here, not 1 by i.
                            bit = i << i;
                            break;
                        }
                    }
                } else {
                    bit = 1 << arg0->unk14;
                }
                bit = func_800DB140(target, bit, mask, func_800DBF84(target, 0xFFFF));
                func_800D3E58(arg1->commandId, 0, bit & 0xFFFF, 0, func_800DB248() & 0xFFFF);
                result = 2;
            } else {
                func_800D674C(arg0->unk14, arg1->commandId, arg1->subMenuFlags, flag1A);
            }
        } else {
            switch (sub) {
            case SUB_MENU_MAGIC:
                id = arg1->commandId;
                a3 = 1;
                switch (id) {
                case BATTLE_CMD_DOUBLE:
                    a3 = 2;
                    break;
                case BATTLE_CMD_TRIPLE:
                    a3 = 3;
                    break;
                }
                func_800D8EAC(arg0->unk14, 1, FUNC_800D4294_UNK20, a3, func_800D8E88);
                break;
            case SUB_MENU_ITEM:
                if (arg1->commandId == BATTLE_CMD_DOUBLE) {
                    func_800D6F10(arg0->unk14, 2, FUNC_800D4294_UNK20, func_800D6E8C);
                } else {
                    func_800D6E98(arg0->unk14, 2, FUNC_800D4294_UNK20, func_800D6E8C);
                }
                break;
            case SUB_MENU_GF:
                func_800D6AF4(arg0->unk14, 3, FUNC_800D4294_UNK10, func_800D6AC8);
                break;
            case SUB_MENU_DRAW:
                func_800D8AB0(arg0->unk14, arg1->commandId, arg1->targetInfo, arg1->flags);
                break;
            case SUB_MENU_BLUE_MAGIC:
                func_800E0650(arg0->unk14, arg1->commandId, FUNC_800D4294_UNK4, arg0->unk2A, func_800E034C);
                break;
            case SUB_MENU_COMBINE:
                func_800E0694(arg0->unk14, arg1->commandId, FUNC_800D4294_UNK4, arg0->unk2A, func_800E034C);
                break;
            case SUB_MENU_SHOT:
                func_800E06D8(arg0->unk14, arg1->commandId, FUNC_800D4294_UNK4, arg0->unk2A, func_800E034C);
                break;
            case SUB_MENU_LIMIT:
                func_800E060C(arg0->unk14, arg1->commandId, FUNC_800D4294_UNK4, arg0->unk2A, func_800E034C);
                break;
            case SUB_MENU_SLOT:
                func_800E1218(arg0->unk14, arg1->commandId);
                break;
            default:
                // The original sets no fourth argument here, so the callee stores whatever the
                // register held.
                func_800D674C(arg0->unk14, arg1->commandId, arg1->subMenuFlags);
                break;
            }
        }
        func_800D11D4(2);
        if (result == 0) {
            result = 1;
        }
    } else {
        func_800D11D4(5);
        result = 0;
    }
    return result;
}

static s32 func_800D4630(D_80103308_Struct *arg0, BattleCommand *arg1, D_80103420_Struct *arg2) {
    s32 result;
    s32 count;

    result = 0;
    if (!(arg1->flags & FUNC_800D4630_FLAG_3_2)) {
        if (arg1->flags & FUNC_800D4630_FLAG_3_8) {
            count = func_800A8AFC(arg0->unk14);
            if (count != arg0->unk1B) {
                arg2->unk54[7] = 0;
            }
            if (arg2->unk54[7] >= count) {
                arg2->unk54[7] = count - 1;
            }
            arg0->unk1B = count;
            arg0->unk1C = 7;
            arg0->unk20 = 0x4C;
            if (arg0->unk1B != 0) {
                result = 1;
            }
        }
        if (arg1->flags & FUNC_800D4630_FLAG_3_10) {
            count = func_800A8B7C(arg0->unk14);
            if (count != arg0->unk1B) {
                arg2->unk54[6] = 0;
            }
            if (arg2->unk54[6] >= count) {
                arg2->unk54[6] = count - 1;
            }
            arg0->unk1B = count;
            arg0->unk1C = 6;
            arg0->unk20 = 0x4A;
            if (arg0->unk1B != 0) {
                result = 1;
            }
        }
    }
    return result;
}

#ifdef NON_MATCHING
void func_800D475C(void) {
    func_800D475C_scratch *spad;
    D_80103420_Struct *entry;
    BattleCharData *character;
    BattleCommand *commands;
    BattleCommand *command;
    u16 held;
    u16 repeated;
    u16 pressed;
    u32 status;
    s32 state;
    s32 value;
    s32 selected;
    s32 width;
    s32 i;

    if (func_800DD238() != 0) {
        return;
    }
    spad = (func_800D475C_scratch *)getScratchAddr(0xE4);
    held = 0;
    repeated = 0;
    pressed = 0;
    if (spad->unk2D == 4) {
        held = spad->unk10;
        repeated = spad->unk12;
        pressed = spad->unk14;
    }
    if (held & (PADLleft | PADLright)) {
        repeated &= ~(PADLup | PADLdown);
        pressed &= ~(PADLup | PADLdown);
    }
    if (func_800D135C(D_80103308.unk14) == 0) {
        func_800D0760(0, 0, 0, -1);
        D_80103338 = NULL;
        D_80103308.unk14 = func_800D121C(D_80103308.unk14);
        D_80103308.unk15 = -1;
        D_80103308.unk10 = 0;
        D_80103308.unk2B = 0;
        D_80103308.unk24 = 0;
        D_80103308.unk1A = 0;
        D_80103308.unk18 = 0;
        return;
    }
    entry = &D_80103420[D_80103308.unk14];
    character = &g_battleChars.chars[D_80103308.unk14];
    if (entry->unk49 == 0) {
        func_800D0760(0, 0, 0, -1);
        D_80103338 = NULL;
        D_80103308.unk1A = 0;
        D_80103308.unk14 = func_800D121C(D_80103308.unk14);
        D_80103308.unk15 = -1;
        D_80103308.unk10 = 0;
        D_80103308.unk2B = 0;
        D_80103308.unk24 = 0;
        D_80103308.unk18 = 0;
        return;
    }
    if (D_80103308.unk15 != D_80103308.unk14) {
        func_800D0760(0, 0, 0, -1);
        D_80103308.unk2B = 0;
        D_80103308.unk10 = FUNC_800D33F8_UNK199;
        D_80103308.unk24 = 0;
        D_80103308.unk18 = 0;
        D_80103308.unk1A = 0;
        D_80103308.unk13 = entry->unk54[0];
    }
    D_80103308.unk15 = D_80103308.unk14;
    if (D_80103308.unk10 == 0) {
        return;
    }

    state = D_80103308.unk2B;
    // A case that ends in continue runs another state in the same frame.
    while (1) {
        switch (state) {
        case 0:
            D_80103338 = NULL;
            func_800D3D10();
            func_800D4264(entry);
            D_80103308.unk24 = 0;
            D_80103308.unk18 = 0;
            D_80103308.unk1A = 0;
            D_80103308.unk10 = FUNC_800D33F8_UNK199;
            D_80103308.unk13 = entry->unk54[0];
            D_80103308.unk04 = g_battleChars.chars[D_80103308.unk14].abilityCommands;
            D_80103308.unk08 = &g_battleChars.chars[D_80103308.unk14].limitBreakCommand;
            value = func_800D4134(&D_80103308, D_80103308.unk14);
            D_80103308.unk21 = value;
            D_80103308.unk22 = value - 16;
            spad->unk2B = -1;
            spad->unk20.word &= ~0xF0;
            D_80103308.unk2B = 1;
            // fallthrough
        case 1:
            D_80103308.unk17 = 0;
            D_80103338 = NULL;
            D_80103308.unk2B = 2;
            // fallthrough
        case 2:
            D_80103308.unk17++;
            if (D_80103308.unk17 >= 6) {
                func_800D5D08(4, 3);
                func_800D5D08(3, 3);
                func_800D5DD8(7);
                spad->unk2B = -1;
                if (D_80103308.unk10 == FUNC_800D33F8_UNK199) {
                    if (D_80103308.unk04->flags & BTL_CMD_LIMIT_READY) {
                        D_80103308.unk2C = 16;
                        func_800D11D4(21);
                    } else {
                        D_80103308.unk2C = 0;
                        func_800D11D4(4);
                    }
                }
                state = 3;
                continue;
            }
            if (D_80103308.unk2C != 0) {
                D_80103308.unk2C--;
            } else if ((pressed & PADRright) && func_800D1344() != 0) {
                func_800D11D4(7);
                state = 19;
                continue;
            }
            break;
        case 3:
            D_80103308.unk2B = 4;
            // fallthrough
        case 4:
            value = D_80103308.unk10 + FUNC_800D33F8_UNK199;
            if (value >= ONE) {
                value = ONE;
                func_800D5D08(4, 2);
                func_800D5D08(3, 2);
                D_80103308.unk2B = 5;
            }
            if (D_80103308.unk2C != 0) {
                D_80103308.unk2C--;
            } else if ((pressed & PADRright) && func_800D1344() != 0) {
                func_800D11D4(7);
                state = 19;
                continue;
            }
            D_80103308.unk10 = value;
            break;
        case 5:
            func_800D3D10();
            func_800D5D08(4, 2);
            func_800D5D08(3, 2);
            func_800D5DD8(4);
            D_80103308.unk2B = 6;
            // fallthrough
        case 6:
            D_80103308.unk2B = 7;
            // fallthrough
        case 7:
            spad->unk2D = 4;
            selected = D_80103308.unk13;
            commands = D_80103308.unk04;
            D_80103308.unk23 = 1;
            command = &commands[selected];
            if (repeated & PADRdown) {
                entry->unk54[0] = selected;
                D_80103308.unk18 = 0;
                if (func_800D4630(&D_80103308, command, entry) != 0) {
                    sendSpuCommand(2);
                    state = 8;
                    continue;
                }
                value = func_800D4294(&D_80103308, command);
                if (value == 0) {
                    state = 15;
                    continue;
                }
                if (value == 1) {
                    D_80103308.unk23 = 1;
                    state = 21;
                    continue;
                }
                if (value == 2) {
                    D_80103308.unk23 = 1;
                    state = 12;
                    continue;
                }
            }
            if (D_80103308.unk2C != 0) {
                D_80103308.unk2C--;
            } else if ((pressed & PADRright) && func_800D1344() != 0) {
                func_800D11D4(7);
                state = 19;
                continue;
            }
            if (repeated & PADLup) {
                // The entry before this one that isn't empty, going round to the last.
                for (i = selected - 1; i >= 0 && commands[i].commandId == 0; i--) {
                }
                if (i < 0) {
                    for (i = 3; i > selected && commands[i].commandId == 0; i--) {
                    }
                    if (i < selected) {
                        i = selected;
                    }
                }
                selected = i;
                D_80103308.unk13 = selected;
                func_800D11D4(1);
            }
            if (repeated & PADLdown) {
                for (i = selected + 1; i < 4 && commands[i].commandId == 0; i++) {
                }
                if (i >= 4) {
                    for (i = 0; i < selected && commands[i].commandId == 0; i++) {
                    }
                }
                selected = i;
                D_80103308.unk13 = selected;
                func_800D11D4(1);
            }
            if ((held & (PADLup | PADLright | PADLdown)) == PADLright && (command->flags & BTL_CMD_LIMIT_READY)) {
                value = D_80103308.unk1A + 8;
                if (value <= D_80103308_UNK1A_UNK40) {
                    func_800D5DD8(4);
                } else {
                    value = D_80103308_UNK1A_UNK40;
                }
            } else {
                value = D_80103308.unk1A - 8;
                if (value >= 0) {
                    func_800D5DD8(4);
                } else {
                    value = 0;
                }
            }
            D_80103308.unk1A = value;
            if (spad->unk2D == 4) {
                func_800D0760(29, D_80103308.unk13 * 13 + 161, 1, 0);
                func_800D0760(0, 0, 0, FUNC_800D0760_FLAG_2);
            }
            if (D_80103308.unk1A != 0 && (command->flags & BTL_CMD_LIMIT_READY)) {
                D_80103338 = getBattleCommandDesc(D_80103308.unk08->commandId);
            } else {
                D_80103338 = getBattleCommandDesc(command->commandId);
            }
            break;
        case 8:
            width = 0;
            D_80103338 = NULL;
            commands = g_battleChars.chars[D_80103308.unk14].multicastChoices;
            D_80103308.unk0C = commands;
            for (i = 0; i < D_80103308.unk1B; i++) {
                value = getFirstLineWidth(getBattleCommandName(commands[i].commandId));
                if (width < value) {
                    width = value;
                }
            }
            width += 18;
            D_80103308.unk1E = width;
            D_80103308.unk1D = 122 - width;
            D_80103308.unk1F = D_80103308.unk1B * 13 + 13;
            func_800D0844(-1, 1);
            func_800D0760(0, 0, 0, -1);
            func_800D5D08(4, 3);
            func_800D5D08(3, 3);
            D_80103308.unk00 = character->battleStatus & FUNC_800D475C_STATUSES;
            D_80103308.unk2B = 9;
            // fallthrough
        case 9:
            D_80103308.unk18 += FUNC_800D33F8_UNK199;
            if (D_80103308.unk18 >= ONE) {
                D_80103308.unk18 = ONE;
                func_800D5D08(4, 2);
                func_800D5D08(3, 2);
                D_80103308.unk2B = 10;
            }
            status = character->battleStatus & FUNC_800D475C_STATUSES;
            if (pressed & PADRup) {
                func_800D11D4(3);
                state = 23;
            } else if (D_80103308.unk1C == 6 &&
                       (status != D_80103308.unk00 || (character->persistentStatus & STATUS_SILENCE))) {
                state = 5;
            } else {
                break;
            }
            D_80103308.unk23 = 1;
            D_80103308.unk18 = -D_80103308.unk18;
            continue;
        case 10:
            if (entry->unk54[D_80103308.unk1C] >= D_80103308.unk1B) {
                entry->unk54[D_80103308.unk1C] = D_80103308.unk1B - 1;
            }
            D_80103308.unk2B = 11;
            break;
        case 11:
            status = character->battleStatus & FUNC_800D475C_STATUSES;
            selected = entry->unk54[D_80103308.unk1C];
            if (D_80103308.unk1C != 6 ||
                (!(character->persistentStatus & STATUS_SILENCE) &&
                 D_80103308.unk1B == func_800A8B7C(D_80103308.unk14) && D_80103308.unk1B != 0)) {
                if (repeated & PADLup) {
                    func_800D11D4(1);
                    selected--;
                    if (selected < 0) {
                        selected = D_80103308.unk1B - 1;
                    }
                }
                if (repeated & PADLdown) {
                    func_800D11D4(1);
                    selected++;
                    if (selected >= D_80103308.unk1B) {
                        selected = 0;
                    }
                }
                entry->unk54[D_80103308.unk1C] = selected;
                command = &D_80103308.unk0C[selected];
                D_80103338 = getBattleCommandDesc(command->commandId);
                if (repeated & PADRdown) {
                    func_800D11D4(2);
                    if (func_800D4294(&D_80103308, command) != 0) {
                        D_80103308.unk23 = 8;
                        state = 21;
                    } else {
                        state = 17;
                    }
                    continue;
                }
                if (D_80103308.unk1C != 6 || status == D_80103308.unk00) {
                    if (!(pressed & PADRup)) {
                        if ((pressed & PADRright) && func_800D1344() != 0) {
                            func_800D11D4(7);
                            state = 19;
                            continue;
                        }
                        func_800D0760(D_80103308.unk1D + 7, 225 - D_80103308.unk1F + selected * 13, 1, 0);
                        break;
                    }
                    func_800D11D4(3);
                }
            }
            func_800D0760(0, 0, 0, -1);
            D_80103308.unk23 = 1;
            D_80103308.unk18 = -D_80103308.unk18;
            state = 23;
            continue;
        case 12:
            func_800D3E18(D_80103308.unk14);
            func_800D5D08(2, 2);
            func_800D5D08(4, 2);
            func_800D5D08(3, 2);
            func_800D5D84(4);
            func_800D5D84(3);
            func_800D5D84(2);
            func_800DBC88(0);
            func_800D32E8(0, 0);
            func_800D5DD8(7);
            D_80103308.unk2B = 13;
            break;
        case 13:
            func_800D15B4(D_80103308.unk14, 18, 128, 0);
            func_800D5DD8(7);
            func_800D0760(0, 0, 0, -1);
            D_80103308.unk2B = 14;
            break;
        case 14:
            if (spad->unk20.bytes.unk21 != 0) {
                spad->unk2B = -1;
            }
            func_800D0760(0, 0, 0, -1);
            break;
        case 15:
            D_80103308.unk24 = 180;
            func_800D0760(0, 0, 0, -1);
            D_80103308.unk2B = 16;
            break;
        case 16:
            D_80103308.unk24--;
            if (pressed & FUNC_800D475C_BUTTONS) {
                D_80103308.unk24 = 0;
                func_800D5DD8(7);
                D_80103308.unk2C = 0;
                D_80103308.unk2B = 7;
            }
            if (D_80103308.unk24 < 2) {
                D_80103308.unk24 = 0;
                func_800D5DD8(7);
                D_80103308.unk2C = 0;
                D_80103308.unk2B = 7;
            }
            break;
        case 17:
            D_80103308.unk24 = 180;
            func_800D0760(0, 0, 0, -1);
            D_80103308.unk2B = 18;
            break;
        case 18:
            D_80103308.unk24--;
            if (pressed & FUNC_800D475C_BUTTONS) {
                D_80103308.unk24 = 0;
                func_800D5DD8(7);
                D_80103308.unk2B = 11;
            }
            if (D_80103308.unk24 < 2) {
                D_80103308.unk24 = 0;
                func_800D5DD8(7);
                D_80103308.unk2B = 11;
            }
            break;
        case 19:
            value = func_800D121C(D_80103308.unk14);
            if (value >= 0 && value != D_80103308.unk14) {
                D_80103308.unk14 = value;
                state = 20;
                continue;
            }
            D_80103308.unk15 = -3;
            break;
        case 20:
            entry->unk54[0] = D_80103308.unk13;
            func_800D4264(entry);
            D_80103308.unk13 = entry->unk54[0];
            func_800D0760(0, 0, 0, -1);
            func_800D5DD8(7);
            D_80103308.unk10 = FUNC_800D33F8_UNK199;
            D_80103308.unk15 = -1;
            D_80103338 = NULL;
            break;
        case 21:
            D_80103308.unk2B = 22;
            break;
        case 23:
            func_800D4630(&D_80103308, &D_80103308.unk04[D_80103308.unk13], entry);
            D_80103338 = NULL;
            D_80103308.unk13 = entry->unk54[0];
            D_80103308.unk2B = 24;
            // fallthrough
        case 24:
            state = D_80103308.unk23;
            spad->unk2B = -1;
            D_80103308.unk23 = 1;
            continue;
        }
        break;
    }
    setRECT(&spad->unk34, 22, 152, D_80103308.unk21, 64);
    func_800D5C60(&spad->unk34);
    D_80103308.unk12++;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object18", func_800D475C);
#endif

#ifdef NON_MATCHING
TSPRT *func_800D5580(void *arg0, TSPRT *arg1, BattleCommand *arg2, u8 *arg3) {
    func_800D5580_scratch *spad;
    s32 x;
    s32 y;
    u8 flags;
    s32 value;

    spad = (func_800D5580_scratch *)getScratchAddr(0xE4);
    spad->unk46 = 0;
    flags = arg2->flags;
    x = spad->unk34;
    y = spad->unk36;
    value = 7;
    if (flags & FUNC_800D5580_FLAG_3_20) {
        value = (spad->unk2C & FUNC_800D5580_FLAG_2C_2) ? 7 : 1;
    }
    if (flags & FUNC_800D5580_FLAG_3_2) {
        value = 0;
    }
    arg1 = func_800CEE34(arg0, arg1, x, y, arg3, value);
    if (flags & FUNC_800D5580_FLAG_3_4) {
        if (spad->unk2C & FUNC_800D5580_FLAG_2C_2) {
            spad->unk46 = 0;
        } else {
            spad->unk46 = 320;
        }
        spad->unk44 = 6;
        arg1 = func_800CEDF8(arg0, arg1, x + D_80103308.unk21 - 22, y);
        spad->unk46 = 0;
    }
    return arg1;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object18", func_800D5580);
#endif

#ifdef NON_MATCHING
TSPRT *func_800D568C(u32 *arg0, TSPRT *arg1, D_80103308_Struct *arg2) {
    func_800D568C_scratch *spad;
    s32 count;
    s32 x;
    s32 y;
    s32 i;

    spad = (func_800D568C_scratch *)getScratchAddr(0xE4);
    if (arg2->unk1B == 0) {
        return arg1;
    }
    count = arg2->unk18;
    if (count < 0) {
        if (spad->unk21 != 0) {
            arg2->unk18 = 0;
            count = 0;
        } else {
            count = -count;
        }
    }
    if (count == 0) {
        return arg1;
    }
    x = 216 - arg2->unk1F;
    if (count < 0x1000) {
        arg1 = func_800CF2D0(arg0, arg1);
    }
    y = arg2->unk1D + 10;
    for (i = 0; i < arg2->unk1B; i++) {
        arg1 = func_800CEE34(arg0, arg1, y, x + 7 + i * 13,
            getBattleCommandName(arg2->unk0C[i].commandId), 7);
    }
    spad->unk23 = 8;
    spad->unk34 = arg2->unk1D;
    spad->unk36 = x;
    spad->unk38 = arg2->unk1E;
    spad->unk3A = arg2->unk1F;
    return func_800CF1C0(arg0, arg1, count, arg2->unk20);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object18", func_800D568C);
#endif

/**
 * @brief Call func_800D568C with a2 = D_80103308.
 *
 * @param a0 First argument passed through.
 * @param a1 Second argument passed through.
 */
TSPRT *func_800D581C(u32 *a0, TSPRT *a1) {
    return func_800D568C(a0, a1, &D_80103308);
}

#ifdef NON_MATCHING
TSPRT *func_800D5840(u32 *arg0, TSPRT *arg1) {
    func_800D5840_scratch *spad;
    D_80103308_Struct *p;
    BattleCommand *entry;
    TSPRT *prim;
    s32 count;
    s32 fade;
    s32 slide;
    s32 y;
    s32 i;

    p = &D_80103308;
    spad = (func_800D5840_scratch *)getScratchAddr(0xE4);
    prim = arg1;
    count = p->unk10;
    if (count < 410) {
        return prim;
    }
    spad->unk34.x = 22;
    spad->unk34.y = 152;
    if (count < 4096) {
        prim = func_800CF2D0(arg0, prim);
    }
    y = 159;
    for (i = 0; i < 4; i++) {
        entry = &p->unk04[i];
        if (p->unk1A != 0 && (entry->flags & FUNC_800D5840_FLAG_3_4) != 0) {
            fade = g_animCurveFadeIn[p->unk1A] * p->unk21 / 64;
            slide = p->unk21 - fade - 18;
            prim = func_800CF2D0(arg0, prim);
            if (slide > 0) {
                entry = p->unk08;
                spad->unk34.x = 32 + fade;
                spad->unk34.y = y;
                prim = func_800D5580(arg0, prim, entry, getBattleCommandName(entry->commandId));
                spad->unk34.w = slide;
                spad->unk34.h = 64;
                prim = (TSPRT *)func_800CEFA0(arg0, (DR_AREA *)prim, &spad->unk34);
            }
            if (fade > 0) {
                entry = &p->unk04[i];
                spad->unk34.x = 32;
                spad->unk34.y = y;
                prim = func_800D5580(arg0, prim, entry, getBattleCommandName(entry->commandId));
                spad->unk34.x = 24;
                spad->unk34.y = y;
                spad->unk34.w = fade;
                spad->unk34.h = 64;
                prim = (TSPRT *)func_800CEFA0(arg0, (DR_AREA *)prim, &spad->unk34);
            }
        } else {
            spad->unk34.x = 32;
            spad->unk34.y = y;
            prim = func_800D5580(arg0, prim, entry, getBattleCommandName(entry->commandId));
        }
        y += 13;
    }
    spad->unk23 = 8;
    spad->unk34.x = 22;
    spad->unk34.y = 152;
    spad->unk34.w = p->unk21;
    spad->unk34.h = 64;
    prim = func_800CF1C0(arg0, prim, count, 72);
    if (p->unk24 != 0) {
        prim = func_800DEC6C(arg0, prim, p->unk28, p->unk26);
    }
    return prim;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object18", func_800D5840);
#endif

/**
 * @brief Initialize default state fields in D_80103308.
 *
 * Sets display dimensions, clears status flags, and resets counters
 * in the battle state structure.
 */
void func_800D5ADC(void) {
    D_80103308.unk21 = 0x40;
    D_80103308.unk22 = 0x38;
    D_80103308.unk26 = 0x40;
    D_80103308.unk10 = 0;
    D_80103308.unk12 = 0;
    D_80103308.unk13 = 0;
    D_80103308.unk16 = 0;
    D_80103308.unk17 = 0;
    D_80103308.unk1A = 0;
    D_80103308.unk24 = 0;
    D_80103308.unk28 = 0;
    D_80103308.unk18 = 0;
    D_80103308.unk1B = 0;
    D_80103308.unk14 = -1;
    D_80103308.unk15 = -1;
    D_80103308.unk10 = 0;
    D_80103308.unk2B = 0;
}

#ifdef NON_MATCHING
void func_800D5B3C(void) {
    func_800D5B3C_scratch *spad;
    D_80103308_Struct *p;
    s16 width;

    spad = (func_800D5B3C_scratch *)getScratchAddr(0xE4);
    p = &D_80103308;
    func_800D5ADC();
    func_800D5C28(4, func_800D475C, func_800D5840, NULL);
    func_800D5C28(3, NULL, func_800D581C, NULL);
    func_800DF6AC();
    func_800D3D10();
    D_80103338 = NULL;
    spad->unk2B = -1;
    p->unk24 = 0;
    width = getFirstLineWidth(getMenuString(20));
    p->unk26 = width;
    p->unk28 = (300 - width) / 2;
    p->unk26 = width + 20;
    func_800D475C();
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object18", func_800D5B3C);
#endif

/**
 * @brief Return the address of D_80102E78.
 *
 * @return Address of D_80102E78 as an integer.
 */
s32 func_800D5C00(void) {
    return (s32)D_80102E78;
}

/**
 * @brief Compute a pointer into the D_80102E78 array with stride 20.
 *
 * @param a0 Array index.
 * @return Pointer to the entry at a0 * 20 + D_80102E78.
 */
s32 func_800D5C0C(s32 a0) {
    return a0 * 20 + (s32)D_80102E78;
}

/**
 * @brief Initialize an entry in the D_80102E78 table.
 *
 * Computes the entry at D_80102E78 + a0 * 20, sets bytes at offsets
 * 0x10 and 0x11 to 0xFF, byte at 0x12 to 0, and stores a1, a2, a3
 * as words at offsets 0, 8, and 0xC.
 *
 * @param a0 Entry index (stride 20).
 * @param a1 Value for offset 0.
 * @param a2 Value for offset 8.
 * @param a3 Value for offset 0xC.
 */
void func_800D5C28(s32 a0, void (*a1)(), TSPRT *(*a2)(), TSPRT *(*a3)(u32 *, TSPRT *)) {
    s32 entry = (s32)D_80102E78;
    entry += a0 * 20;
    *(s8 *)(entry + 0x10) = -1;
    *(s8 *)(entry + 0x11) = -1;
    *(u8 *)(entry + 0x12) = 0;
    *(void (**)())entry = a1;
    *(TSPRT *(**)())(entry + 8) = a2;
    *(TSPRT *(**)(u32 *, TSPRT *))(entry + 0xC) = a3;
}

void func_800D5C60(RECT *arg0) {
    u32 x;
    u32 y;
    u32 minX = D_80102F30.unk0.word;
    u32 minY = minX >> 16;
    u32 maxX;
    u32 maxY;

    minX &= 0xFFFF;
    maxX = D_80102F30.unk4.word;
    maxY = maxX >> 16;
    maxX &= 0xFFFF;
    x = arg0->x;
    y = arg0->y;
    if (x < minX) {
        minX = x;
    }
    if (y < minY) {
        minY = y;
    }
    x += arg0->w;
    y += arg0->h;
    if (maxX < x) {
        maxX = x;
    }
    if (maxY < y) {
        maxY = y;
    }
    D_80102F30.unk0.half[0] = minX;
    D_80102F30.unk0.half[1] = minY;
    D_80102F30.unk4.half[0] = maxX;
    D_80102F30.unk4.half[1] = maxY;
}

/**
 * @brief Read a signed byte from an array element at stride 20.
 *
 * Reads the signed byte at offset 0x10 within the a0-th entry
 * (stride 20) of the D_80102E78 array.
 *
 * @param a0 Array index.
 * @return Signed byte value.
 */
s32 func_800D5CE4(s32 a0) {
    u8 *base = D_80102E78;
    base = base + a0 * 20;
    return *(s8 *)(base + 0x10);
}

void func_800D5D08(s32 arg0, s32 arg1) {
    func_800D5D08_entry *entry;

    entry = (func_800D5D08_entry *)D_80102E78;
    entry += arg0;
    if (arg1 > 0) {
        if (entry->unk10 == 1) {
            entry->unk13 = arg1;
        } else {
            entry->unk10 = arg1;
        }
        entry->unk11 = arg1;
        entry->unk12 = 1;
    } else {
        entry->unk10 = -1;
        entry->unk11 = -1;
        entry->unk12 = 1;
    }
}

/**
 * @brief Store a byte into an array element at stride 20.
 *
 * Writes a1 as a byte to offset 0x10 within the a0-th entry
 * (stride 20) of the D_80102E78 array.
 *
 * @param a0 Array index.
 * @param a1 Byte value to store.
 */
void func_800D5D64(s32 a0, s32 a1) {
    u8 *base = D_80102E78;
    base = base + a0 * 20;
    base[0x10] = a1;
}

/**
 * @brief Set entry fields to -1 and 1 at stride-20 offsets.
 *
 * Stores -1 at offset 0x11 and 1 at offset 0x12 in the a0-th entry
 * (stride 20) of D_80102E78.
 *
 * @param a0 Array index.
 */
void func_800D5D84(s32 a0) {
    u8 *base = D_80102E78;
    base = base + a0 * 20;
    *(s8 *)(base + 0x11) = -1;
    base[0x12] = 1;
}

/**
 * @brief Store a value and set flag at stride-20 offsets.
 *
 * Stores a1 at offset 0x11 and 1 at offset 0x12 in the a0-th entry
 * (stride 20) of D_80102E78.
 *
 * @param a0 Array index.
 * @param a1 Value to store at offset 0x11.
 */
void func_800D5DB0(s32 a0, s32 a1) {
    s32 base = (s32)D_80102E78;
    base = base + a0 * 20;
    *(u8 *)(base + 0x11) = a1;
    *(u8 *)(base + 0x12) = 1;
}

void func_800D5DD8(s32 arg0) {
    func_800D5D08_entry *entry;
    s32 i;

    entry = (func_800D5D08_entry *)D_80102E78;
    entry += arg0;
    // The entries have to be walked downwards for the match.
    for (i = arg0; i >= 0; i--) {
        if (entry->unk10 != 1) {
            entry->unk13 = entry->unk10;
        }
        if (entry->unk10 > 0) {
            entry->unk10 = 1;
        } else {
            entry->unk13 = -1;
            entry->unk10 = -1;
        }
        entry--;
    }
}

#ifdef NON_MATCHING
void func_800D5E48(void) {
    func_800D5E48_scratch *spad;
    func_800D5E48_entry *entry;
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u16 unk18;
    u16 unk1A;
    s32 i;

    spad = (func_800D5E48_scratch *)getScratchAddr(0xE4);
    D_80102F30.unk0.half[0] = 320;
    D_80102F30.unk0.half[1] = 216;
    D_80102F30.unk4.half[0] = 0;
    D_80102F30.unk4.half[1] = 0;
    if (spad->unk1E & (FUNC_800D5E48_FLAG_1E_1 | FUNC_800D5E48_FLAG_1E_800)) {
        unk10 = spad->unk10;
        unk12 = spad->unk12;
        unk14 = spad->unk14;
        unk16 = spad->unk16;
        unk18 = spad->unk18;
        unk1A = spad->unk1A;
        spad->unk10 = 0;
        spad->unk12 = 0;
        spad->unk14 = 0;
        spad->unk16 = 0;
        spad->unk18 = 0;
        spad->unk1A = 0;
    }
    entry = (func_800D5E48_entry *)D_80102E78;
    for (i = 0; i < 9; i++) {
        if ((spad->unk1E & (FUNC_800D5E48_FLAG_1E_1 | FUNC_800D5E48_FLAG_1E_800)) && i == 6) {
            spad->unk10 = unk10;
            spad->unk12 = unk12;
            spad->unk14 = unk14;
            spad->unk16 = unk16;
            spad->unk18 = unk18;
            spad->unk1A = unk1A;
        }
        if (entry[i].unk00 != NULL) {
            entry[i].unk00(&entry[i]);
        }
    }
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object18", func_800D5E48);
#endif

#ifdef NON_MATCHING
s32 func_800D5F98(void) {
    func_800D5F98_scratch *spad;
    u32 minX;
    u32 minY;
    u32 maxX;
    u32 maxY;
    u32 pos;
    u32 x;
    u32 y;
    u32 width;
    u32 height;
    u32 tmp;
    s32 i;
    s32 result;

    spad = (func_800D5F98_scratch *)getScratchAddr(0xE4);
    if (spad->unk21 != 0) {
        return 1;
    }
    minX = D_80102F30.unk0.word;
    minY = minX >> 16;
    minX &= 0xFFFF;
    maxX = D_80102F30.unk4.word;
    maxY = maxX >> 16;
    maxX &= 0xFFFF;
    result = 0;
    for (i = 0; i < 2; i++) {
        if (spad->unk48[i].unk10 & (FUNC_800D5F98_FLAG_10_1 | FUNC_800D5F98_FLAG_10_2
                | FUNC_800D5F98_FLAG_10_4 | FUNC_800D5F98_FLAG_10_8)) {
            continue;
        }
        pos = spad->unk48[i].unk0;
        x = pos & 0xFFFF;
        y = pos >> 16;
        width = spad->unk48[i].unkC;
        height = spad->unk48[i].unkE;
        // clamp the rectangle to the far screen edge, 320 by 216
        tmp = 320 - x;
        if (tmp < width) {
            width = tmp;
        }
        tmp = 216 - y;
        if (tmp < height) {
            height = tmp;
        }
        if (x + width < minX || y + height < minY || maxX < width || maxY < height) {
            continue;
        }
        result = 1;
        break;
    }
    return result;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object18", func_800D5F98);
#endif

/**
 * @brief Read bit 0 from scratchpad control register at 0x1F8003AE.
 *
 * @return 1 if bit 0 is set, 0 otherwise.
 */
s32 func_800D6090(void) {
    return *(u16 *)0x1F8003AE & 1;
}

#ifdef NON_MATCHING
void func_800D60A0(s32 arg0) {
    func_800D60A0_scratch *spad;

    if (func_8009A2E0() != 0) {
        return;
    }
    spad = (func_800D60A0_scratch *)getScratchAddr(0xE4);
    if (arg0 != 0) {
        spad->unk1E |= FUNC_800D60A0_FLAG_1E_1;
    } else {
        spad->unk1E &= ~FUNC_800D60A0_FLAG_1E_1;
    }
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object18", func_800D60A0);
#endif

#ifdef NON_MATCHING
TSPRT *func_800D60F4(u32 *arg0, TSPRT *arg1) {
    func_800D60F4_scratch *spad;
    func_800D60F4_entry *entry;
    s32 result;
    s32 i;
    s8 state;
    u16 flags;

    spad = (func_800D60F4_scratch *)getScratchAddr(0xE4);
    result = func_800D5F98();
    entry = (func_800D60F4_entry *)D_80102E78;
    for (i = 0; i < 9; i++) {
        flags = spad->unk1E;
        if (flags & (FUNC_800D60F4_FLAG_1E_1 | FUNC_800D60F4_FLAG_1E_800)) {
            if (i < 6) {
                continue;
            }
            if (i == 7) {
                continue;
            }
        }
        if (flags & FUNC_800D60F4_FLAG_1E_800) {
            if (i == 7) {
                continue;
            }
        }
        if (!(flags & BATTLE_SCRATCH_UNK1E_FLAG_UNK40) && i != 8) {
            continue;
        }
        state = entry[i].unk10;
        if (entry[i].unk12 != 0 && spad->unk21 != 0) {
            state = entry[i].unk11;
            entry[i].unk12 = 0;
            entry[i].unk13 = state;
        }
        if (state == 3 || state == 1 ||
            (state == 2 && (result != 0 || (spad->unk1E & FUNC_800D60F4_FLAG_1E_20)))) {
            if (entry[i].unk08 != NULL) {
                arg1 = entry[i].unk08(arg0, arg1, &entry[i], state);
            }
            if (state == 1) {
                state = entry[i].unk13;
            }
        }
        entry[i].unk10 = state;
    }
    if (result != 0) {
        spad->unk1E |= FUNC_800D60F4_FLAG_1E_20;
    } else {
        spad->unk1E &= ~FUNC_800D60F4_FLAG_1E_20;
    }
    return arg1;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object18", func_800D60F4);
#endif

void *func_800D6294(P_TAG *arg0, void *arg1) {
    func_800D6294_scratch *spad;
    func_800D6294_entry *entry;
    s32 i;

    entry = (func_800D6294_entry *)D_80102E78;
    spad = (func_800D6294_scratch *)getScratchAddr(0xE4);
    if (spad->unk1E & BATTLE_SCRATCH_UNK1E_FLAG_UNK40) {
        // The count runs downwards while the table is walked upwards; the ascending loop does not match.
        for (i = 9; i > 0; i--) {
            if (entry->unk0C != NULL) {
                arg1 = entry->unk0C(arg0, arg1, entry);
            }
            entry++;
        }
    }
    return arg1;
}

/**
 * @brief Clear all 9 display slots and reset scratchpad bit 5.
 *
 * Calls func_800D5C28 with (i, 0, 0, 0) for i from 8 down to 0,
 * then clears bit 5 of the scratchpad status halfword at 0x1F8003AE.
 */
void func_800D6310(void) {
    s32 i = 8;
top:
    func_800D5C28(i, NULL, NULL, NULL);
    i--;
    if (i >= 0) goto top;
    {
        s32 scratch = 0x1F800390;
        *(u16 *)(scratch + 0x1E) &= 0xFFDF;
    }
}

#ifdef NON_MATCHING
void func_800D636C(void) {
    func_800D636C_scratch *spad;
    func_800D636C_view *view;
    BattleCommand *command;
    s32 result;
    s32 step;
    u16 unk12;
    u16 unk14;

    result = 0;
    if (func_800DD238() != 0) {
        return;
    }
    spad = (func_800D636C_scratch *)getScratchAddr(0xE4);
    view = (func_800D636C_view *)&D_801032A0;
    unk12 = 0;
    unk14 = 0;
    if (spad->unk2D == 2) {
        unk12 = spad->unk12;
        unk14 = spad->unk14;
    }
    step = func_800D40EC();
    if (step != view->unk04 || step < 0) {
        spad->unk2D = 4;
        spad->unk2B = -1;
        spad->unk1C &= ~FUNC_800D3F78_FLAG_1C_4;
        func_800D5C28(2, NULL, NULL, NULL);
        return;
    }
    step = view->unk00;
    while (1) {
        switch (step) {
        case 0:
            if (D_80103308.unk1A == D_80103308_UNK1A_UNK40) {
                command = D_80103308.unk08;
            } else {
                command = func_800D3C14();
            }
            if (view->unk07 == 0) {
                func_800DC75C(spad->unk20 & 0xF, command->targetInfo, command->subMenuFlags, command->flags, 0x1D,
                    D_80103308.unk13 * 13 + 0xA1);
            } else {
                func_800DC8B8(spad->unk20 & 0xF, command->targetInfo, command->subMenuFlags, command->flags, 0x1D,
                    D_80103308.unk13 * 13 + 0xA1);
            }
            func_800D5D08(4, 2);
            func_800D5D08(2, 2);
            D_80103338 = NULL;
            view->unk00 = 1;
            return;
        case 1:
            result = func_800DB280();
            if ((result & 0x7F) == 0) {
                func_800D11D4(5);
                step = 5;
                continue;
            }
            if (unk12 & FUNC_800D636C_FLAG_12_40) {
                func_800D11D4(2);
                step = 2;
                continue;
            }
            if (unk14 & FUNC_800D636C_FLAG_14_10) {
                func_800D11D4(3);
                step = 5;
                continue;
            }
            if (!(unk14 & FUNC_800D636C_FLAG_14_20)) {
                return;
            }
            if (func_800D1344() == 0) {
                return;
            }
            func_800D11D4(7);
            spad->unk2B = -1;
            func_800D5D08(4, 2);
            func_800D5DD8(7);
            func_800D3EE8();
            return;
        case 2:
            // The original sets no fifth argument here, so the callee stores whatever its stack
            // slot held.
            func_800D3E58(view->unk05, 0, result & 0xFFFF, 0, 0);
            func_800D3E18(view->unk04);
            func_800D0760(0, 0, 0, -1);
            func_800D5D08(2, 2);
            func_800D5D08(4, 2);
            func_800D5D84(4);
            func_800D5D84(2);
            func_800DBC88(0);
            func_800D32E8(0, 0);
            func_800D5DD8(7);
            view->unk00 = 3;
            return;
        case 3:
            func_800D15B4(view->unk04, 0x12, 0x80, 0);
            func_800D5DD8(7);
            func_800D0760(0, 0, 0, -1);
            view->unk00 = 4;
            return;
        case 4:
            if (spad->unk21 != 0) {
                spad->unk2B = -1;
            }
            func_800D0760(0, 0, 0, -1);
            return;
        case 5:
            func_800D5D08(2, 3);
            func_800D5D84(2);
            func_800D5DD8(7);
            func_800DBC88(0);
            view->unk00 = 6;
            return;
        case 6:
            func_800D5DD8(7);
            view->unk00 = 7;
            return;
        case 7:
            func_800D5DD8(7);
            if (spad->unk21 != 0) {
                func_800D3F78();
                view->unk04 = -2;
            }
            return;
        default:
            return;
        }
    }
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object18", func_800D636C);
#endif

/**
 * @brief Wrapper for func_800DBCBC.
 */
TSPRT *func_800D672C(u32 *ot, TSPRT *prim) {
    return func_800DBCBC(ot, prim);
}

#ifdef NON_MATCHING
void func_800D674C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_800D674C_scratch *spad;

    spad = (func_800D674C_scratch *)getScratchAddr(0xE4);
    spad->unk2B = -1;
    D_801032A0.unk04.byte.unk04 = arg0;
    D_801032A0.unk00.fn = NULL;
    D_801032A0.unk04.byte.unk05 = arg1;
    D_801032A0.unk04.byte.unk06 = arg2;
    D_801032A0.unk04.byte.unk07 = arg3;
    spad->unk2D = 2;
    func_800D5C28(2, func_800D636C, func_800D672C, func_800DC0CC);
    func_800D636C();
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object18", func_800D674C);
#endif

#ifdef NON_MATCHING
TSPRT *func_800D67B8(u32 *arg0, TSPRT *arg1, void *arg2, s32 arg3) {
    func_800D67B8_scratch *spad;
    D_801032A0_Struct *obj;
    BattleCommandArgument *entry;
    s16 spadX;
    s32 x;
    s32 y;
    s32 count;
    s32 color;

    spad = (func_800D67B8_scratch *)getScratchAddr(0xE4);
    obj = arg2;
    spadX = spad->unk34;
    x = spadX + 0xC;
    y = spad->unk36 + 7;
    entry = &obj->unk00.fn(obj->unk1B)[arg3];
    y += arg3 % 4 * 13;
    count = entry->count - obj->unk34[arg3];
    if (count <= 0) {
        return arg1;
    }
    color = 7;
    if (g_battleChars.gfs[entry->id - BATTLE_GF_ID_BASE].flags & GF_STATS_LOW_HP) {
        color = 2;
    }
    if (entry->flags & BTL_CMD_ARG_UNAVAILABLE) {
        color = 0;
    }
    arg1 = func_800CEE34(arg0, arg1, x, y, getMagicNamePtr(entry->id), color);
    return drawNumber((P_TAG *)arg0, (SPRT *)arg1, (y << 16) | ((spadX + 0x96) & 0xFFFF),
        g_battleChars.gfs[entry->id - BATTLE_GF_ID_BASE].hp, 0x64808080, color);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object18", func_800D67B8);
#endif

#ifdef NON_MATCHING
TSPRT *func_800D6938(void *arg0, TSPRT *arg1) {
    func_800D6938_scratch *spad;
    s32 x;
    s32 y;

    spad = (func_800D6938_scratch *)getScratchAddr(0xE4);
    x = spad->unk34;
    y = spad->unk36;
    spad->unk46 = 0;
    spad->unk44 = 0x50;
    arg1 = func_800CEDF8(arg0, arg1, x, y);
    spad->unk46 = 0;
    spad->unk44 = 0x5B;
    arg1 = func_800CEDF8(arg0, arg1, x + 0x6E, y);
    return func_800DEB4C(arg0, arg1, 0x10);
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object18", func_800D6938);
#endif

#ifdef NON_MATCHING
TSPRT *func_800D69BC(u32 *arg0, TSPRT *arg1) {
    func_800D69BC_scratch *spad;
    s32 count;

    spad = (func_800D69BC_scratch *)getScratchAddr(0xE4);
    if (spad->unk21 != 0 && D_801032A0.unk18.sv < 0) {
        D_801032A0.unk18.sv = 0;
    }
    if (D_801032A0.unk18.sv != 0) {
        arg1 = func_800DBCBC(arg0, arg1);
        spad->unk34 = 26;
        spad->unk36 = 152;
        spad->unk3A = 64;
        spad->unk38 = D_801032A0.unk20.b.unk23;
        count = D_801032A0.unk18.sv;
        if (count < 0) {
            count = -count;
        }
        spad->unk30 = count;
        spad->unk32 = D_801032A0.unk28.uv.unk28;
        spad->unk2F = 4;
        spad->unk2A = D_801032A0.unk20.b.unk21;
        if (D_801032A0.unk30 != 0) {
            arg1 = func_800DEC6C(arg0, arg1, D_80103308.unk28, D_80103308.unk26);
        }
        return func_800DED4C(arg0, arg1, &D_801032A0, func_800D67B8, func_800D6938);
    }
    return arg1;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object18", func_800D69BC);
#endif

/**
 * @brief Get pointer to entity data at given index.
 *
 * returns a pointer to g_battleChars.chars[index].gfArgs.
 *
 * @param index Entity index.
 * @return Pointer to entity data.
 */
static BattleCommandArgument *func_800D6AC8(s32 index) {
    return g_battleChars.chars[index].gfArgs;
}

/**
 * @brief Return constant 0xA2 (162).
 *
 * @return Always 0xA2.
 */
s32 func_800D6AEC(s32 arg0) { // unused, but the caller passes it in a0 and only matches when it does
    return 0xA2;
}
