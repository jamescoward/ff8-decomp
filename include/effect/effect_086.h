#ifndef EFFECT_EFFECT_086_H
#define EFFECT_EFFECT_086_H

#include "common.h"
#include "effect.h"

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ u8 pad10[0x20 - 0x10];
    /** 0x20 */ s32 unk20[D_800EF2D0_COUNT];
    /** 0x3C */ u8 pad3C[0x40 - 0x3C];
    /** 0x40 */ s16 unk40;
    /** 0x42 */ s16 unk42;
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
    /** 0x48 */ s16 unk48;
    /** 0x4A */ s16 unk4A;
    /** 0x4C */ s16 unk4C;
    /** 0x4E */ u8 pad4E[0x54 - 0x4E];
} D_801ADEFC_Struct;

extern D_801ADEFC_Struct *D_801ADEFC;

s32 func_801A027C(s16 arg0);

s32 func_801A0344(s16 arg0);

s32 func_801A0364(s16 arg0);

void func_801A02C0(EffectEntity *entity);

extern func_800B2A84_List D_801E2D74;

extern u8 D_801E2CA4[];

extern u8 D_801E2D84[];

extern u8 D_801E2904[];

extern u8 D_801E7864[];

extern u8 D_801E3174[];

extern u8 D_801E5344[];

extern u8 D_801E29F4[];

extern u8 D_801E76F4[];

extern u8 D_801E2834[];

extern u8 D_801B2718[];

extern u8 *D_801E26A4;

#endif /* EFFECT_EFFECT_086_H */
