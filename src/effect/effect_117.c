/**
 * @file effect_117.c
 * @brief Break
 */
#include "common.h"
#include "effect.h"
#include "effect/effect_117.h"
#include "psxsdk/inline_c.h"
#include "effect/effect_117_314C.h"

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8[1]; // variable length
} func_801A11B4_block;

typedef struct {
    /** 0x0 */ s16 unk0[4];
} func_801A17C4_vertex;

typedef struct {
    /** 0x00 */ void *unk0;
    /** 0x04 */ func_801A17C4_vertex *unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u8 pad14[0x20 - 0x14];
    /** 0x20 */ s32 unk20;
} func_801A17C4_arg1;

void *func_801A0274(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, void *arg3);
void *func_801A0A88(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, void *arg3);
void *func_801A1230(func_801A17C4_arg1 *arg0, u32 *arg1, s32 arg2, void *arg3);
void func_801A19C8(s16 **arg0, func_801A17C4_vertex **arg1, func_801A17C4_arg1 *arg2);

static void *func_801A0000(EffectAnimSet *arg0) {
    return func_801A3B20(arg0);
}

INCLUDE_ASM("asm/ovl/effect_117/nonmatchings/effect_117", func_801A0020);

INCLUDE_ASM("asm/ovl/effect_117/nonmatchings/effect_117", func_801A013C);

INCLUDE_ASM("asm/ovl/effect_117/nonmatchings/effect_117", func_801A0274);

INCLUDE_ASM("asm/ovl/effect_117/nonmatchings/effect_117", func_801A08C8);

INCLUDE_ASM("asm/ovl/effect_117/nonmatchings/effect_117", func_801A0A88);

void *func_801A11B4(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_801A11B4_block *block = (func_801A11B4_block *)((u8 *)arg0->dispatch + *arg0->dispatch);

    arg0->unk20 = block->unk8;
    arg3 = func_801A0274(arg0, arg1, arg2, arg3);
    arg0->unk20 += 3;
    return func_801A0A88(arg0, arg1, arg2, arg3);
}

INCLUDE_ASM("asm/ovl/effect_117/nonmatchings/effect_117", func_801A1230);

void *func_801A17C4(EffectMesh *arg0, func_801A17C4_arg1 *arg1, u32 *arg2, s32 arg3, void *arg4) {
    s16 *stream;
    func_801A17C4_vertex *verts;
    u32 *parts = arg0->parts;
    EffectJoint *joints = arg0->skeleton->joints;
    s32 count = *parts++;
    s32 groups;
    s32 mask;
    s32 i;
    s32 j;
    MATRIX *joint;

    for (i = 0; i < count; i++) {
        stream = (s16 *)((u8 *)arg0->parts + *parts);
        parts++;
        mask = 1 << i;
        if (arg1->unk20 & mask) {
            verts = arg1->unk4;
            groups = *stream++;
            for (j = 0; j < groups; j++) {
                joint = &joints[*stream++].mtx;
                gte_SetRotMatrix(joint);
                gte_SetTransMatrix(joint);
                func_801A19C8(&stream, &verts, arg1);
            }
            // The faces start at the next word.
            stream = (s16 *)(((u32)stream + 3) & ~3);
            arg1->unk8 = *stream++;
            arg1->unkA = *stream++;
            arg1->unkC = *stream++;
            arg1->unkE = *stream++;
            arg1->unk10 = *stream++;
            arg1->unk12 = *stream++;
            arg1->unk0 = stream;
            arg4 = func_801A1230(arg1, arg2, arg3, arg4);
        }
    }
    return arg4;
}

INCLUDE_ASM("asm/ovl/effect_117/nonmatchings/effect_117", func_801A19C8);

INCLUDE_ASM("asm/ovl/effect_117/nonmatchings/effect_117", func_801A1B20);
