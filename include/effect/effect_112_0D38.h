#ifndef EFFECT_EFFECT_112_0D38_H
#define EFFECT_EFFECT_112_0D38_H

#include "common.h"
#include "effect.h"
#include "psxsdk/libgte.h"
#include "battle/bc_object9.h"

func_800B2A84_List *func_801A3248(EffectAnimSet *arg0);

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ SVECTOR unk28;
} func_801A1360_arg0;

typedef struct {
    /** 0x0000 */ u8 pad0[0x1E88];
    /** 0x1E88 */ u8 unk1E88[2][0x10000];
} D_801ECDAC_Struct;

extern void *D_801ECDA8;

extern D_801ECDAC_Struct *D_801ECDAC;

#endif /* EFFECT_EFFECT_112_0D38_H */
