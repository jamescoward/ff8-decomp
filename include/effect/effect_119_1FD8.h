#ifndef EFFECT_EFFECT_119_1FD8_H
#define EFFECT_EFFECT_119_1FD8_H

#include "common.h"
#include "effect.h"
#include "effect/effect_119.h"

// func_801A1048 reads its request as this record instead of an EffectDrawRequest: it starts with a whole matrix, not a
// pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ SVECTOR *unk20;
    /** 0x24 */ SVECTOR unk24;
    /** 0x2C */ MATRIX unk2C;
} func_801A1048_arg2; /* 0x4C */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ BattleEffectSlot *unk10;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ s32 unk1C[314];
} func_801A3494_arg0; /* 0x504 */

#define D_801E62C4_UNK0_COUNT 3
#define D_801E62C4_SHARD_COUNT 514

typedef struct {
    /** 0x00000 */ func_801A3494_arg0 unk0[D_801E62C4_UNK0_COUNT];
    /** 0x00F0C */ SVECTOR unkF0C[222];
    /** 0x015FC */ func_801A0020_arg1 unk15FC[29];
    /** 0x01C54 */ func_801A0020_arg1 unk1C54[76];
    /** 0x02CF4 */ func_801A0020_arg1 unk2CF4[232];
    /** 0x05FB4 */ func_801A0020_arg1 unk5FB4[52];
    /** 0x06B14 */ func_801A0020_arg1 unk6B14[30];
    /** 0x071A4 */ func_801A0020_arg1 unk71A4[37];
    /** 0x079BC */ func_801A0020_arg1 unk79BC[58];
    /** 0x0866C */ u8 unk866C[2][0x18000];
} D_801E62C4_Struct;

extern D_801E62C4_Struct *D_801E62C4;

extern void *D_801E62A0;

func_800B2A84_List *func_801A38E4(EffectAnimSet *arg0);

#endif /* EFFECT_EFFECT_119_1FD8_H */
