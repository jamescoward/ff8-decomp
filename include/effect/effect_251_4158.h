#ifndef EFFECT_EFFECT_251_4158_H
#define EFFECT_EFFECT_251_4158_H

#include "common.h"
#include "effect.h"

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ u8 *unk4;
} D_801B6D20_Entry;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ D_801B6D20_Entry unk8[8];
} D_801B6D20_Struct; /* 0x48 */

typedef struct {
    // The records of the effect's tasks, which change as it goes on.
    /** 0x00000 */ union {
        u8 unk0[0x24 * 150];
        struct {
            /** 0x0000 */ u8 unk0[0x158 * 16];
            /** 0x1580 */ u8 unk1580[0x18 * 16];
            /** 0x1700 */ u8 unk1700[0x34C];
        } unk0_1;
    } unk0;
    /** 0x01A4C */ u8 pad1A4C[0xA24C - 0x1A4C];
    /** 0x0A24C */ D_801B6D20_Struct unkA24C;
    /** 0x0A294 */ u8 unkA294[0x5EC];
    /** 0x0A880 */ SVECTOR unkA880[0x150];
    // The two halves that hold the primitives, one for each frame.
    /** 0x0B300 */ u8 unkB300[2][0x10000];
} D_801B6CFC_Struct;

func_800B2A84_List *func_801A716C(EffectAnimSet *arg0);

extern s32 D_801A7274;
extern D_801B6CFC_Struct *D_801B6CFC;

#endif /* EFFECT_EFFECT_251_4158_H */
