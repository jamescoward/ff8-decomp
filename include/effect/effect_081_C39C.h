#ifndef EFFECT_EFFECT_081_C39C_H
#define EFFECT_EFFECT_081_C39C_H

#include "common.h"
#include "battle.h"
#include "psxsdk/libgte.h"
#include "effect.h"
#include "battle/bc_object9.h"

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
} D_801AD488_Struct;

extern D_801AD488_Struct *D_801AD488;

void func_801ACD08(EffectEntity *entity);

extern func_800B2A84_List D_801D6F70;

extern s16 D_801D637C;

extern s16 D_801D637E;

void func_801ACD10(EffectEntity *entity);

#endif /* EFFECT_EFFECT_081_C39C_H */
