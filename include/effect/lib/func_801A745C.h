#ifndef EFFECT_LIB_FUNC_801A745C_H
#define EFFECT_LIB_FUNC_801A745C_H

#include "common.h"
#include "effect.h"
#include "effect/lib/pose.h"
#include "psxsdk/libgte.h"

/**
 * Many overlays have copies of effect 49's func_801A745C and func_801A758C. The task they draw keeps a model pointer, a
 * word and an s16 at 0x74, 0x78 and 0x82, where EffectEntity has two s16s and padding. From 0x94 to its end it is a pose
 * buffer, whose size follows the model.
 */
typedef struct {
    /** 0x00 */ u8 pad00[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 unk28;
    /** 0x29 */ u8 unk29;
    /** 0x2A */ u8 pad2A[0x2C - 0x2A];
    /** 0x2C */ u8 unk2C;
    /** 0x2D */ u8 unk2D;
    /** 0x2E */ u8 pad2E[0x30 - 0x2E];
    /** 0x30 */ MATRIX unk30;
    /** 0x50 */ VECTOR unk50;
    /** 0x60 */ SVECTOR unk60;
    /** 0x68 */ u8 pad68[0x70 - 0x68];
    /** 0x70 */ CVECTOR unk70;
    /** 0x74 */ EffectPoseModel *unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ s32 unk7C;
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x86 - 0x84];
    /** 0x86 */ s16 unk86;
    /** 0x88 */ s16 unk88;
    /** 0x8A */ s16 unk8A;
    /** 0x8C */ s16 unk8C;
    /** 0x8E */ s16 unk8E;
    /** 0x90 */ s16 unk90;
    /** 0x92 */ s16 unk92;
    /** 0x94 */ s32 unk94[1];
} func_801A745C_arg0;

// The request of the same two functions, which starts with a whole matrix where an EffectDrawRequest has a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x38 - 0x20];
    /** 0x38 */ CVECTOR unk38;
    /** 0x3C */ u8 pad3C[0x44 - 0x3C];
    /** 0x44 */ s32 unk44;
    /** 0x48 */ SVECTOR *unk48;
    /** 0x4C */ s16 unk4C;
    /** 0x4E */ s16 unk4E;
    /** 0x50 */ s16 unk50;
    /** 0x52 */ s16 unk52;
    /** 0x54 */ s16 unk54;
    /** 0x56 */ s16 unk56;
    /** 0x58 */ s16 unk58;
    /** 0x5A */ u8 pad5A[0x60 - 0x5A];
} func_801A66E0_arg2;

#endif /* EFFECT_LIB_FUNC_801A745C_H */
