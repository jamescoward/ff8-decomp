/**
 * @file effect_171.c
 * @brief Poison Gas
 */
#include "common.h"
#include "battle/bc_object11.h"
#include "effect/lib/emit_mode.h"
#include "battle/bc_object16.h"
#include "effect/gte_func_801A2144.h"
#include "psxsdk/inline_c.h"

typedef struct {
    /** 0x00 */ func_800BB1B4_arg1 unk0;
    /** 0x2C */ s32 unk2C;
    /** 0x30 */ u8 pad30[0x34 - 0x30];
    /** 0x34 */ s32 unk34;
    /** 0x38 */ s32 unk38;
    /** 0x3C */ u8 pad3C[0x5C - 0x3C];
    /** 0x5C */ u32 unk5C;
    /** 0x60 */ MATRIX unk60;
} func_801A07D4_arg0;

void *func_801A0124(func_801A07D4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

extern s32 D_801CF45C;

extern u8 *D_801CF458;

extern func_800B2A84_List D_801CF448;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s16 unk20;
} D_801CF448_Node;

INCLUDE_ASM("asm/ovl/effect_171/nonmatchings/effect_171", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_171/nonmatchings/effect_171", func_801A0124);

INCLUDE_ASM("asm/ovl/effect_171/nonmatchings/effect_171", func_801A0848);

static s32 func_801A0B14(EffectMesh *arg0, func_801A07D4_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4) {
    u32 *offsets;
    EffectJoint *joints;
    MATRIX *mtx;
    s32 count;
    s16 *stream;
    SVECTOR *out;
    s32 i;
    s32 j;
    s32 jointCount;
    s32 n;

    joints = arg0->skeleton->joints;
    offsets = arg0->parts;
    count = *offsets++;
    for (i = 0; i < count; i++) {
        stream = (s16 *)((u8 *)arg0->parts + *offsets++);
        if (arg1->unk0.unk20 & (1 << i)) {
            jointCount = *stream++;

            out = (SVECTOR *)arg1->unk0.unk04;
            for (j = 0; j < jointCount; j++) {
                mtx = &joints[*stream++].mtx;
                gte_SetRotMatrix(mtx);
                gte_SetTransMatrix(mtx);
                n = *stream++;

                while (n > 0) {
                    gte_func_801A2144_ld(stream);
                    stream += 3;
                    gte_rt();
                    n--;
                    gte_func_801A2144_st(out);
                    out++;
                }
            }

            stream = (s16 *)(((u32)stream + 3) & ~3);
            arg1->unk0.unk08 = *stream++;
            arg1->unk0.unk0A = *stream++;
            arg1->unk0.unk0C = *stream++;
            arg1->unk0.unk0E = *stream++;
            stream += 2;
            arg1->unk0.unk00 = stream;
            gte_SetRotMatrix(&D_800F02C8);
            gte_SetTransMatrix(&D_800F02C8);

            arg4 = (s32)func_801A0124(arg1, arg2, arg3, (void *)arg4);
        }
    }
    return arg4;
}

INCLUDE_ASM("asm/ovl/effect_171/nonmatchings/effect_171", func_801A0D60);

INCLUDE_ASM("asm/ovl/effect_171/nonmatchings/effect_171", func_801A0FF4);

INCLUDE_ASM("asm/ovl/effect_171/nonmatchings/effect_171", func_801A1160);

INCLUDE_ASM("asm/ovl/effect_171/nonmatchings/effect_171", func_801A1720);

INCLUDE_ASM("asm/ovl/effect_171/nonmatchings/effect_171", func_801A1C54);

INCLUDE_ASM("asm/ovl/effect_171/nonmatchings/effect_171", func_801A1E0C);

INCLUDE_ASM("asm/ovl/effect_171/nonmatchings/effect_171", func_801A2130);

static s32 func_801A2574(D_801CF448_Node *arg0) {
    s32 done;

    D_801CF45C = (s32)((arg0->unkC & 1) ? D_801CF458 + 0xC000 : D_801CF458);
    done = (func_800B2B68(&D_801CF448) == 0) * 2;
    arg0->unkC++;
    return done;
}
