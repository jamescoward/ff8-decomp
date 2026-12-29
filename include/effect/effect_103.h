#ifndef EFFECT_EFFECT_103_H
#define EFFECT_EFFECT_103_H

#include "common.h"
#include "battle.h"
#include "psxsdk/libgpu.h"

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ s32 *unk4;
    /** 0x08 */ s32 *unk8;
    /** 0x0C */ s32 *unkC;
    /** 0x10 */ s32 *unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ u16 unk1C;
    /** 0x1E */ u16 unk1E;
    /** 0x20 */ RECT unk20;
    /** 0x28 */ RECT unk28;
    /** 0x30 */ s32 unk30;
    /** 0x34 */ u8 pad34[0x38 - 0x34];
    /** 0x38 */ s32 unk38;
    /** 0x3C */ s32 unk3C;
    /** 0x40 */ u8 pad40[0x64 - 0x40];
} func_801A0864_arg0;

#define FUNC_801A0864_ARG0_UNK18_FLAG_20 0x20
#define FUNC_801A0864_ARG0_UNK18_FLAG_40 0x40
#define FUNC_801A0864_ARG0_UNK18_FLAG_1000 0x1000
#define FUNC_801A0864_ARG0_UNK18_FLAG_2000 0x2000
#define FUNC_801A0864_ARG0_UNK18_FLAG_20000 0x20000

typedef union {
    u32 word;
    CVECTOR cv;
} func_801A0160_colour;

// The record of a gouraud textured triangle.
typedef struct {
    /** 0x00 */ func_801A0160_colour unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ func_801A0160_colour unk14;
    /** 0x18 */ func_801A0160_colour unk18;
} func_801A0160_rec;

// One record of a textured triangle, with its colour by the byte too.
typedef struct {
    /** 0x00 */ func_801A0160_colour unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
} func_801A0160_rec2;

void *func_801A0864(func_801A0864_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
u8 *func_801A0DB0(BattleEffectPrim *arg0, u32 *arg1, u8 *arg2);
s32 *func_801A0F74(s32 arg0, s32 *arg1, s32 *arg2);

#endif /* EFFECT_EFFECT_103_H */
