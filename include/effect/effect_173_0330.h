#ifndef EFFECT_EFFECT_173_0330_H
#define EFFECT_EFFECT_173_0330_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "effect/lib/func_801A0370.h"
#include "effect/lib/pose.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801E819C_Node; /* 0x10 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s32 unk20;
} D_801E8FBC_Node; /* 0x24 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801E904C_entry; /* 0x18 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
} D_801E8144_entry;

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ s32 *unk4;
    /** 0x08 */ union {
        CVECTOR cv;
        u32 word;
    } unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ u8 pad10[0x1C - 0x10];
    /** 0x1C */ s32 unk1C;
    /** 0x20 */ s32 unk20;
    /** 0x24 */ s32 unk24;
    /** 0x28 */ D_801E8144_entry *unk28;
    /** 0x2C */ s32 *unk2C;
    /** 0x30 */ s32 unk30;
    /** 0x34 */ u8 pad34[0x38 - 0x34];
    /** 0x38 */ s32 unk38;
    /** 0x3C */ s32 unk3C;
    /** 0x40 */ SVECTOR unk40;
    /** 0x48 */ SVECTOR unk48;
    /** 0x50 */ SVECTOR unk50;
    /** 0x58 */ SVECTOR unk58;
    /** 0x60 */ u8 pad60[0x64 - 0x60];
    /** 0x64 */ SVECTOR unk64;
    /** 0x6C */ MATRIX unk6C;
    /** 0x8C */ MATRIX unk8C;
} func_801A1210_arg0; /* 0xAC */

#define D_801E904C_UNK0_FLAG_1 0x1
#define D_801E904C_UNK0_FLAG_2 0x2
#define D_801E904C_UNK0_FLAG_4 0x4

#define D_801E904C_COUNT 100

extern func_800B2A84_List D_801E819C;
extern func_800B2A84_List D_801E8FBC;
extern EffectAnimSet *D_801E816C;
extern s32 D_801E8174;
extern u8 *D_801E8FCC;
extern D_801E904C_entry D_801E904C[D_801E904C_COUNT];

void func_801A0330(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out);
void func_801A0434(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);
POLY_GT3 *func_801A1924(func_801A1210_arg0 *arg0, u32 *arg1, s32 arg2, POLY_GT3 *arg3);
s32 func_801A3790(D_801E8FBC_Node *arg0);
s32 func_801A3DA0(D_801E819C_Node *arg0);

#endif /* EFFECT_EFFECT_173_0330_H */
