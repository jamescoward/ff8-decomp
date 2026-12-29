/**
 * @file effect_174.c
 * @brief Degenerator
 */
#include "common.h"
#include "battle/bc_object11.h"
#include "effect/lib/emit_mode.h"
#include "battle/bc_object9.h"
#include "battle/bc_object16.h"

extern s32 D_801E3D30;

extern u8 *D_801E3D2C;

extern func_800B2A84_List D_801E3D1C;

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
} D_801E3D1C_Node;

INCLUDE_ASM("asm/ovl/effect_174/nonmatchings/effect_174", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_174/nonmatchings/effect_174", func_801A0104);

INCLUDE_ASM("asm/ovl/effect_174/nonmatchings/effect_174", func_801A0498);

INCLUDE_ASM("asm/ovl/effect_174/nonmatchings/effect_174", func_801A0888);

INCLUDE_ASM("asm/ovl/effect_174/nonmatchings/effect_174", func_801A0D98);

INCLUDE_ASM("asm/ovl/effect_174/nonmatchings/effect_174", func_801A13A8);

INCLUDE_ASM("asm/ovl/effect_174/nonmatchings/effect_174", func_801A152C);

INCLUDE_ASM("asm/ovl/effect_174/nonmatchings/effect_174", func_801A18D0);

INCLUDE_ASM("asm/ovl/effect_174/nonmatchings/effect_174", func_801A1B9C);

INCLUDE_ASM("asm/ovl/effect_174/nonmatchings/effect_174", func_801A1E68);

INCLUDE_ASM("asm/ovl/effect_174/nonmatchings/effect_174", func_801A1FF8);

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
    /** 0x22 */ s16 unk22;
} func_801A2A6C_arg0;

extern s32 D_801E27B0[];

static s32 func_801A2A6C(func_801A2A6C_arg0 *arg0);

static void func_801A23AC(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        arg1[i] = joints[i].mtx;
    }
}

static void func_801A2434(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        joints[i].mtx = arg1[i];
    }
}

INCLUDE_ASM("asm/ovl/effect_174/nonmatchings/effect_174", func_801A24BC);

INCLUDE_ASM("asm/ovl/effect_174/nonmatchings/effect_174", func_801A25AC);

INCLUDE_ASM("asm/ovl/effect_174/nonmatchings/effect_174", func_801A2900);

static s32 func_801A2A6C(func_801A2A6C_arg0 *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;
    s32 head;

    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801E27B0;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 2) {
        prim->depth = (arg0->unkC - 2) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = D_801E3D30;
    D_801E3D30 = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 16;
    return ++arg0->unkC > 9 ? 2 : 0;
}

INCLUDE_ASM("asm/ovl/effect_174/nonmatchings/effect_174", func_801A2BE8);

void func_801A2CFC(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 1;
    }
}

void func_801A2D2C(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 0;
    }
}

INCLUDE_ASM("asm/ovl/effect_174/nonmatchings/effect_174", func_801A2D60);

INCLUDE_ASM("asm/ovl/effect_174/nonmatchings/effect_174", func_801A2ED4);

INCLUDE_ASM("asm/ovl/effect_174/nonmatchings/effect_174", func_801A30AC);

INCLUDE_ASM("asm/ovl/effect_174/nonmatchings/effect_174", func_801A31D8);

INCLUDE_ASM("asm/ovl/effect_174/nonmatchings/effect_174", func_801A35B8);

INCLUDE_ASM("asm/ovl/effect_174/nonmatchings/effect_174", func_801A3834);

INCLUDE_ASM("asm/ovl/effect_174/nonmatchings/effect_174", func_801A3ABC);

INCLUDE_ASM("asm/ovl/effect_174/nonmatchings/effect_174", func_801A3B6C);

INCLUDE_ASM("asm/ovl/effect_174/nonmatchings/effect_174", func_801A3C1C);

INCLUDE_ASM("asm/ovl/effect_174/nonmatchings/effect_174", func_801A3E28);

INCLUDE_ASM("asm/ovl/effect_174/nonmatchings/effect_174", func_801A40B8);

INCLUDE_ASM("asm/ovl/effect_174/nonmatchings/effect_174", func_801A411C);

static s32 func_801A4B54(D_801E3D1C_Node *arg0) {
    s32 done;

    D_801E3D30 = (s32)((arg0->unkC & 1) ? D_801E3D2C + 0xC000 : D_801E3D2C);
    done = (func_800B2B68(&D_801E3D1C) == 0) * 2;
    arg0->unkC++;
    return done;
}
