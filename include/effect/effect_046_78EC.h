#ifndef EFFECT_EFFECT_046_78EC_H
#define EFFECT_EFFECT_046_78EC_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "psxsdk/libgte.h"

void func_801A8750(EffectEntity *entity);

extern u8 D_801A8DBC[];

extern u8 D_801B5CF8[];

extern func_800B2A84_List D_801DF87C;

typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR pos;
    /** 0x24 */ u8 pad24[0x26 - 0x24];
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 pad28;
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad2A[0x30 - 0x2A];
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ CVECTOR unk40;
    /** 0x44 */ SVECTOR unk44;
    /** 0x4C */ s32 *unk4C;
    /** 0x50 */ s16 unk50;
    /** 0x52 */ u8 pad52[0x54 - 0x52];
    /** 0x54 */ s16 unk54;
    /** 0x56 */ s16 unk56;
} func_801A78EC_arg0;

#endif /* EFFECT_EFFECT_046_78EC_H */
