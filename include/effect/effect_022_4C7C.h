#ifndef EFFECT_EFFECT_022_4C7C_H
#define EFFECT_EFFECT_022_4C7C_H

#include "common.h"
#include "effect/lib/particle.h"

typedef struct {
    /** 0x00 */ u8 pad000[0x14];
    /** 0x14 */ struct func_801A8ACC_arg0 *unk014;
    /** 0x18 */ u8 pad018[0x1C - 0x18];
    /** 0x1C */ SVECTOR unk01C;
    /** 0x24 */ u16 unk024;
    /** 0x26 */ u16 unk026;
    /** 0x28 */ u8 unk028;
    /** 0x29 */ u8 unk029;
    /** 0x2A */ u8 pad02A[0x30 - 0x2A];
    /** 0x30 */ VECTOR unk030;
    /** 0x40 */ u8 pad040[0x44 - 0x40];
    /** 0x44 */ SVECTOR unk044;
    /** 0x4C */ EffectPointSet *unk04C;
    /** 0x50 */ s16 unk050;
    /** 0x52 */ u8 pad052[0x54 - 0x52];
    /** 0x54 */ SVECTOR unk054;
    /** 0x5C */ SVECTOR unk05C;
    /** 0x64 */ SVECTOR unk064;
    /** 0x6C */ EffectPointSet *unk06C;
    /** 0x70 */ EffectPointSet *unk070;
    /** 0x74 */ s16 unk074;
    /** 0x76 */ s16 unk076;
    /** 0x78 */ s16 unk078;
    /** 0x7A */ u8 pad07A[0x82 - 0x7A];
    /** 0x82 */ s16 unk082;
    /** 0x84 */ s16 unk084;
    /** 0x86 */ u8 pad086[0x8A - 0x86];
    /** 0x8A */ s16 unk08A;
    /** 0x8C */ s16 unk08C;
    /** 0x8E */ s16 unk08E;
    /** 0x90 */ s16 unk090;
    /** 0x92 */ s16 unk092;
    /** 0x94 */ s16 unk094;
    /** 0x96 */ s16 unk096;
} func_801A66D4_arg0; /* 0x98 */

// From 0x58 on, this task keeps other things than an EffectEntity does.
typedef struct func_801A8ACC_arg0 {
    /** 0x00 */ u8 pad000[0x24];
    /** 0x24 */ s16 unk024;
    /** 0x26 */ u16 unk026;
    /** 0x28 */ u8 unk028;
    /** 0x29 */ u8 unk029;
    /** 0x2A */ u8 pad02A[0x58 - 0x2A];
    /** 0x58 */ MATRIX unk058;
    /** 0x78 */ SVECTOR unk078;
    /** 0x80 */ s16 unk080;
    /** 0x82 */ u16 unk082;
    /** 0x84 */ s16 unk084;
    /** 0x86 */ s16 unk086;
    /** 0x88 */ s16 unk088;
    /** 0x8A */ u8 pad08A[0x8C - 0x8A];
} func_801A8ACC_arg0; /* 0x8C */

void func_801A4C7C(func_801A66D4_arg0 *arg0);
void func_801A4F6C(func_801A66D4_arg0 *arg0);
void func_801A5528(EffectPointSet *arg0, EffectPointSet *arg1, EffectPointSet *arg2, s16 arg3);

#endif /* EFFECT_EFFECT_022_4C7C_H */
