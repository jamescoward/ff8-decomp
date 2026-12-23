/**
 * @file effect_162.c
 * @brief Fated Circle
 */
#include "common.h"
#include "battle/bc_object11.h"
#include "effect/lib/emit_mode.h"

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801B115C_unk078;

static void func_801B10A4(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

extern s32 D_801E937C;

extern u8 *D_801E9378;

extern func_800B2A84_List D_801E9368;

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
} D_801E9368_Node;

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B0000);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B0140);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B05FC);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B06D8);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B0B2C);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B0FBC);

static void func_801B10A4(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    EffectJoint *joint;

    if (arg1 >= EFFECT_SKELETON_UNK_F0) {
        arg1 = skeleton->unk004[arg1 - EFFECT_SKELETON_UNK_F0];
    }
    joint = &joints[arg1];
    arg2->vx = arg2->vy = 0;
    arg2->vz = -ONE;
    ApplyMatrixLV(&joint->mtx, arg2, arg2);
    VectorNormal(arg2, arg2);
    arg3->vx = joint->mtx.t[0];
    arg3->vy = joint->mtx.t[1];
    arg3->vz = joint->mtx.t[2];
}

static void func_801B115C(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    MATRIX mtx;

    if (arg0->unk078 != NULL) {
        func_801B10A4(arg0->unk078, arg1, arg2, arg3);
        CompMatrix(&arg0->mtx, &((func_801B115C_unk078 *)arg0->unk078)->unk24, &mtx);
        ApplyMatrixLV(&mtx, arg2, arg2);
        VectorNormal(arg2, arg2);
        ApplyMatrixSV(&mtx, arg3, arg3);
        arg3->vx += mtx.t[0];
        arg3->vy += mtx.t[1];
        arg3->vz += mtx.t[2];
    }
}

static void func_801B1228(SVECTOR *arg0, SVECTOR *arg1, u32 arg2) {
    LINE_G2 *prim;
    s32 otz;

    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    prim = (LINE_G2 *)D_800FA5F0;
    gte_ldv3(arg0, arg1, arg1);
    gte_rtpt();
    *(u32 *)&prim->r0 = arg2;
    *(u32 *)&prim->r1 = arg2;
    setlen(prim, 4);
    setcode(prim, 0x52);
    gte_stsxy3(&prim->x0, &prim->x1, &prim->x1);
    gte_avsz3();
    gte_stotz(&otz);
    addPrim(&D_800FA5E8->ot[otz >> 2], prim);
    prim++;
    D_800FA5F0 = (s32)prim;
}

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B1348);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B1A90);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B1C80);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B204C);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B21D0);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B22D8);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B2830);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B2CC8);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B3164);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B37B4);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B3A88);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B3C50);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B3EC8);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B4114);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B42B4);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B4760);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B4BA0);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B4FC0);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B53DC);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B5440);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B5550);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B556C);

static s32 func_801B61C8(D_801E9368_Node *arg0) {
    s32 done;

    D_801E937C = (s32)((arg0->unkC & 1) ? D_801E9378 + 0x8000 : D_801E9378);
    done = (func_800B2B68(&D_801E9368) == 0) * 2;
    arg0->unkC++;
    return done;
}
