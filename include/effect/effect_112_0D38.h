#ifndef EFFECT_EFFECT_112_0D38_H
#define EFFECT_EFFECT_112_0D38_H

#include "common.h"
#include "effect.h"
#include "psxsdk/libgte.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"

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
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ s16 unkE;
    /** 0x010 */ EffectMesh unk10;
    /** 0x020 */ u8 pad20[0x10];
    /** 0x030 */ CVECTOR unk30;
    /** 0x034 */ CVECTOR unk34;
    /** 0x038 */ u8 pad38[0x4];
    /** 0x03C */ SVECTOR unk3C;
    /** 0x044 */ SVECTOR unk44;
    /** 0x04C */ SVECTOR unk4C;
    /** 0x054 */ SVECTOR unk54;
    /** 0x05C */ SVECTOR unk5C;
    /** 0x064 */ SVECTOR unk64;
    /** 0x06C */ MATRIX unk6C;
    /** 0x08C */ MATRIX unk8C;
    /** 0x0AC */ s32 unkAC;
    /** 0x0B0 */ BattleEffectSlot *unkB0;
    /** 0x0B4 */ s32 unkB4[48];
    /** 0x174 */ s32 unk174[68];
    /** 0x284 */ s32 unk284[206];
    /** 0x5BC */ s32 unk5BC[212];
    /** 0x90C */ s32 unk90C[67];
    /** 0xA18 */ s32 unkA18[224];
    /** 0xD98 */ s32 unkD98[56];
    /** 0xE78 */ s32 unkE78[52];
} func_801A1790_arg0;

// func_801A12AC reads offset 0x18 as a BattleSpriteAnim pointer, while func_801A1360 reads it as an SVECTOR.
typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ BattleSpriteAnim *unk18;
} func_801A12AC_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ BattleSpriteAnim *unk10;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
} func_801A14C4_arg0;

typedef struct {
    /** 0x0000 */ func_801A1790_arg0 unk0;
    /** 0x0F48 */ func_801A1360_arg0 unkF48[16];
    /** 0x1248 */ func_801A14C4_arg0 unk1248[16];
    /** 0x1488 */ func_801A12AC_arg0 unk1488[32];
    /** 0x1808 */ SVECTOR unk1808[208];
    /** 0x1E88 */ u8 unk1E88[2][0x10000];
} D_801ECDAC_Struct;

extern void *D_801ECDA8;

extern D_801ECDAC_Struct *D_801ECDAC;

#endif /* EFFECT_EFFECT_112_0D38_H */
