#include "common.h"
#include "effect.h"

// A slot's unk078 points at an attachment that carries its own matrix after the EffectAttachment part.
typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801A3610_unk078;

static void func_801A3558(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);
static void func_801A3610(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);
static void func_801A36DC(SVECTOR *arg0, SVECTOR *arg1, u32 arg2);

INCLUDE_ASM("asm/ovl/effect_141/nonmatchings/effect_141_2BB0", func_801A2BB0);

INCLUDE_ASM("asm/ovl/effect_141/nonmatchings/effect_141_2BB0", func_801A2F44);

INCLUDE_ASM("asm/ovl/effect_141/nonmatchings/effect_141_2BB0", func_801A33D8);

static void func_801A3558(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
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

static void func_801A3610(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    MATRIX mtx;

    if (arg0->unk078 != NULL) {
        func_801A3558(arg0->unk078, arg1, arg2, arg3);
        CompMatrix(&arg0->mtx, &((func_801A3610_unk078 *)arg0->unk078)->unk24, &mtx);
        ApplyMatrixLV(&mtx, arg2, arg2);
        VectorNormal(arg2, arg2);
        ApplyMatrixSV(&mtx, arg3, arg3);
        arg3->vx += mtx.t[0];
        arg3->vy += mtx.t[1];
        arg3->vz += mtx.t[2];
    }
}

static void func_801A36DC(SVECTOR *arg0, SVECTOR *arg1, u32 arg2) {
    LINE_G2 *prim;
    s32 otz;

    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    prim = (LINE_G2 *)D_800FA5F0; // D_800FA5F0 holds the address as a word
    gte_ldv3(arg0, arg1, arg1);
    gte_rtpt();
    *(u32 *)&prim->r0 = arg2;
    *(u32 *)&prim->r1 = arg2;
    setlen(prim, 4);
    setcode(prim, 0x52); // LINE_G2 (0x50) with the semi-transparency bit
    gte_stsxy3(&prim->x0, &prim->x1, &prim->x1);
    gte_avsz3();
    gte_stotz(&otz);
    addPrim(&D_800FA5E8->ot[otz >> 2], prim);
    prim++;
    D_800FA5F0 = (s32)prim;
}

INCLUDE_ASM("asm/ovl/effect_141/nonmatchings/effect_141_2BB0", func_801A37FC);

INCLUDE_ASM("asm/ovl/effect_141/nonmatchings/effect_141_2BB0", func_801A3ED0);

INCLUDE_ASM("asm/ovl/effect_141/nonmatchings/effect_141_2BB0", func_801A4148);

INCLUDE_ASM("asm/ovl/effect_141/nonmatchings/effect_141_2BB0", func_801A44CC);

INCLUDE_ASM("asm/ovl/effect_141/nonmatchings/effect_141_2BB0", func_801A4B54);

INCLUDE_ASM("asm/ovl/effect_141/nonmatchings/effect_141_2BB0", func_801A4D1C);

INCLUDE_ASM("asm/ovl/effect_141/nonmatchings/effect_141_2BB0", func_801A5300);

INCLUDE_ASM("asm/ovl/effect_141/nonmatchings/effect_141_2BB0", func_801A5684);
