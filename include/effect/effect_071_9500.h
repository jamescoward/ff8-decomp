#ifndef EFFECT_EFFECT_071_9500_H
#define EFFECT_EFFECT_071_9500_H

#include "common.h"
#include "effect.h"

// The task of func_801AA0A0. It keeps a VECTOR at 0x30, a matrix at 0x54 and four vectors after it, where
// EffectEntity has separate fields.
typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ EffectAnimSet *animSet;
    /** 0x10 */ u8 pad10[0x1C - 0x10];
    /** 0x1C */ SVECTOR pos;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 wait;
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad2A[0x2D - 0x2A];
    /** 0x2D */ u8 unk2D;
    /** 0x2E */ u8 pad2E[0x30 - 0x2E];
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ CVECTOR unk40;
    /** 0x44 */ SVECTOR unk44;
    /** 0x4C */ s32 *unk4C;
    /** 0x50 */ s16 unk50;
    /** 0x52 */ u8 pad52[0x54 - 0x52];
    /** 0x54 */ MATRIX unk54;
    /** 0x74 */ SVECTOR unk74;
    /** 0x7C */ SVECTOR unk7C;
    /** 0x84 */ SVECTOR unk84;
    /** 0x8C */ s16 unk8C;
    /** 0x8E */ s16 unk8E;
    /** 0x90 */ s16 unk90;
    /** 0x92 */ u8 pad92[2];
} func_801A98C4_arg0; /* 0x94 */

s32 func_801A96D8(EffectEntity *entity);

s32 func_801A95BC(EffectEntity *entity);

s32 func_801A9824(EffectEntity *entity);

void func_801A98C4(func_801A98C4_arg0 *arg0, MATRIX *arg1);

#endif /* EFFECT_EFFECT_071_9500_H */
