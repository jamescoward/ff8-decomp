#ifndef EFFECT_EFFECT_117_314C_H
#define EFFECT_EFFECT_117_314C_H

#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_117.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x2];
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ SVECTOR unk20;
} func_801A314C_arg0; /* 0x28 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x2];
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ SVECTOR unk28;
} func_801A3264_arg0; /* 0x30 */

typedef struct {
    /** 0x0000 */ func_800B2A84_Node node;
    /** 0x000C */ s16 unkC;
    /** 0x000E */ s16 unkE;
    /** 0x0010 */ SVECTOR unk10;
    /** 0x0018 */ BattleEffectSlot *unk18;
    /** 0x001C */ s32 unk1C[(0x1570 - 0x1C) / 4];
} func_801A33C8_arg0; /* 0x1570 */

#define D_801E47E8_UNK0_COUNT 32

#define D_801E47E8_UNK500_COUNT 30

#define D_801E47E8_UNKAA0_COUNT 3

#define D_801E47E8_UNK5CF0_COUNT 256

typedef struct {
    /** 0x0000 */ func_801A314C_arg0 unk0[D_801E47E8_UNK0_COUNT];
    /** 0x0500 */ func_801A3264_arg0 unk500[D_801E47E8_UNK500_COUNT];
    /** 0x0AA0 */ func_801A33C8_arg0 unkAA0[D_801E47E8_UNKAA0_COUNT];
    /** 0x4AF0 */ SVECTOR unk4AF0[64];
    /** 0x4CF0 */ func_801A0020_arg1 unk4CF0[512];
    /** 0x5CF0 */ u16 unk5CF0[D_801E47E8_UNK5CF0_COUNT];
    /** 0x5EF0 */ u8 unk5EF0[2][0x18000];
} D_801E47E8_Struct;

extern D_801E47E8_Struct *D_801E47E8;

extern void *D_801E47E4;

extern MATRIX D_801AE8B0;

func_800B2A84_List *func_801A3B20(EffectAnimSet *arg0);

#endif /* EFFECT_EFFECT_117_314C_H */
