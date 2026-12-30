#ifndef EFFECT_EFFECT_021_3994_H
#define EFFECT_EFFECT_021_3994_H

#include "common.h"
#include "psxsdk/libgte.h"
#include "effect.h"

// This task has its own layout from 0x30 on, where EffectEntity has other fields.
typedef struct {
    /** 0x00 */ u8 pad0[0x14];
    /** 0x14 */ EffectEntity *unk14;
    /** 0x18 */ u8 pad18[0x1C - 0x18];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 wait;
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad2A[0x30 - 0x2A];
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ SVECTOR unk40;
    /** 0x48 */ CVECTOR unk48;
    /** 0x4C */ BattleSpriteAnim *unk4C;
    /** 0x50 */ s16 unk50;
    /** 0x52 */ s16 unk52;
    /** 0x54 */ u8 pad54[0x58 - 0x54];
    /** 0x58 */ SVECTOR unk58;
    /** 0x60 */ SVECTOR unk60;
    /** 0x68 */ s16 unk68;
    /** 0x6A */ s16 unk6A;
    /** 0x6C */ s16 unk6C;
    /** 0x6E */ u8 pad6E[0x70 - 0x6E];
} func_801A4EFC_task; /* 0x70 */

void func_801A3994(EffectEntity *entity);

void func_801A3AA0(EffectEntity *entity, BattleSpriteAnim *anim, CVECTOR *colour);

#endif /* EFFECT_EFFECT_021_3994_H */
