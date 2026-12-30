#ifndef EFFECT_EFFECT_074_C564_H
#define EFFECT_EFFECT_074_C564_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "psxsdk/libgte.h"

void func_801AF754(EffectEntity *entity);
void func_801AF75C(EffectEntity *entity);

extern func_800B2A84_List D_801DFE80;

extern u8 D_801B0340[];

extern func_800B2A84_List D_801E4780;

extern s16 D_801D9168;

extern s16 D_801D916A;

extern func_800B2A84_List D_801DEEC0;

extern u8 *D_801DED70;

extern func_800B2A84_List D_801E0CF0;

extern func_800B2A84_List D_801E43B0;

extern func_800B2A84_List D_801DF150;

extern s16 D_801DF170;

extern s16 D_801DF172;

extern u8 *D_801DFC28;

extern u8 *D_801DFC30;

extern u8 *D_801DFC2C;

extern u8 *D_801DFC34;

s32 func_801AFB84(EffectEntity *entity);

typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 wait;
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad2A[0x30 - 0x2A];
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ CVECTOR unk40;
    /** 0x44 */ SVECTOR unk44;
    /** 0x4C */ s32 *unk4C;
    /** 0x50 */ s16 unk50;
    /** 0x52 */ s16 unk52;
} func_801A5718_arg0;

extern s32 D_801B0078[];

#endif /* EFFECT_EFFECT_074_C564_H */
