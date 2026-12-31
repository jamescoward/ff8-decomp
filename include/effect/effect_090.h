#ifndef EFFECT_EFFECT_090_H
#define EFFECT_EFFECT_090_H

#include "common.h"
#include "psxsdk/libgte.h"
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
    /** 0x4E */ s16 unk4E;
    /** 0x50 */ u8 pad50[0x52 - 0x50];
    /** 0x52 */ s16 unk52;
} D_8019DADC_Struct;

extern D_8019DADC_Struct *D_8019DADC;

func_800B2A84_List *func_80190000(EffectAnimSet *arg0);

s32 func_8019024C(s16 arg0);

s32 func_80190314(s16 arg0);

s32 func_80190334(s16 arg0);

void func_80190290(EffectEntity *entity);

#endif /* EFFECT_EFFECT_090_H */
