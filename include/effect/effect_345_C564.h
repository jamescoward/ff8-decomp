#ifndef EFFECT_EFFECT_345_C564_H
#define EFFECT_EFFECT_345_C564_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "psxsdk/libgte.h"

void func_801AF700(EffectEntity *entity);
void func_801AF708(EffectEntity *entity);

extern func_800B2A84_List D_801DF0E4;

extern u8 D_801B1118[];

extern func_800B2A84_List D_801E39E4;

extern s16 D_801D9F40;

extern s16 D_801D9F42;

extern func_800B2A84_List D_801DE124;

extern u8 *D_801DDFD4;

extern func_800B2A84_List D_801DFF54;

extern func_800B2A84_List D_801E3614;

extern func_800B2A84_List D_801DE3B4;

extern s16 D_801DE3D4;

extern s16 D_801DE3D6;

extern u8 *D_801DEE8C;

extern u8 *D_801DEE94;

extern u8 *D_801DEE90;

extern u8 *D_801DEE98;

s32 func_801AFB30(EffectEntity *entity);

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

extern s32 D_801B0028[];

#endif /* EFFECT_EFFECT_345_C564_H */
