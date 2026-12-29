/**
 * @file effect_306.c
 * @brief Degenerator (Quistis)
 */
#include "common.h"
#include "battle/bc_object11.h"
#include "effect/lib/emit_mode.h"
#include "battle/bc_object9.h"
#include "battle/bc_object16.h"

extern s32 D_801E5B9C;

extern u8 *D_801E5B98;

extern func_800B2A84_List D_801E5B88;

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
} D_801E5B88_Node;

INCLUDE_ASM("asm/ovl/effect_306/nonmatchings/effect_306", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_306/nonmatchings/effect_306", func_801A0104);

INCLUDE_ASM("asm/ovl/effect_306/nonmatchings/effect_306", func_801A0498);

INCLUDE_ASM("asm/ovl/effect_306/nonmatchings/effect_306", func_801A0888);

INCLUDE_ASM("asm/ovl/effect_306/nonmatchings/effect_306", func_801A0D98);

INCLUDE_ASM("asm/ovl/effect_306/nonmatchings/effect_306", func_801A13A8);

INCLUDE_ASM("asm/ovl/effect_306/nonmatchings/effect_306", func_801A152C);

INCLUDE_ASM("asm/ovl/effect_306/nonmatchings/effect_306", func_801A18D0);

INCLUDE_ASM("asm/ovl/effect_306/nonmatchings/effect_306", func_801A1B9C);

INCLUDE_ASM("asm/ovl/effect_306/nonmatchings/effect_306", func_801A1E68);

INCLUDE_ASM("asm/ovl/effect_306/nonmatchings/effect_306", func_801A1FF8);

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
} func_801A2A94_arg0;

extern s32 D_801E477C[];

static s32 func_801A2A94(func_801A2A94_arg0 *arg0);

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

INCLUDE_ASM("asm/ovl/effect_306/nonmatchings/effect_306", func_801A24BC);

INCLUDE_ASM("asm/ovl/effect_306/nonmatchings/effect_306", func_801A25AC);

INCLUDE_ASM("asm/ovl/effect_306/nonmatchings/effect_306", func_801A2900);

static s32 func_801A2A94(func_801A2A94_arg0 *arg0) {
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
    prim->dispatch = D_801E477C;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 2) {
        prim->depth = (arg0->unkC - 2) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = D_801E5B9C;
    D_801E5B9C = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 16;
    return ++arg0->unkC > 9 ? 2 : 0;
}

INCLUDE_ASM("asm/ovl/effect_306/nonmatchings/effect_306", func_801A2C10);

void func_801A2D24(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 1;
    }
}

void func_801A2D54(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 0;
    }
}

INCLUDE_ASM("asm/ovl/effect_306/nonmatchings/effect_306", func_801A2D88);

INCLUDE_ASM("asm/ovl/effect_306/nonmatchings/effect_306", func_801A2EFC);

INCLUDE_ASM("asm/ovl/effect_306/nonmatchings/effect_306", func_801A30D4);

INCLUDE_ASM("asm/ovl/effect_306/nonmatchings/effect_306", func_801A3200);

INCLUDE_ASM("asm/ovl/effect_306/nonmatchings/effect_306", func_801A35E0);

INCLUDE_ASM("asm/ovl/effect_306/nonmatchings/effect_306", func_801A385C);

INCLUDE_ASM("asm/ovl/effect_306/nonmatchings/effect_306", func_801A3AE4);

INCLUDE_ASM("asm/ovl/effect_306/nonmatchings/effect_306", func_801A3B84);

INCLUDE_ASM("asm/ovl/effect_306/nonmatchings/effect_306", func_801A3CE8);

INCLUDE_ASM("asm/ovl/effect_306/nonmatchings/effect_306", func_801A3EF4);

INCLUDE_ASM("asm/ovl/effect_306/nonmatchings/effect_306", func_801A4198);

INCLUDE_ASM("asm/ovl/effect_306/nonmatchings/effect_306", func_801A41FC);

static s32 func_801A4D28(D_801E5B88_Node *arg0) {
    s32 done;

    D_801E5B9C = (s32)((arg0->unkC & 1) ? D_801E5B98 + 0xC000 : D_801E5B98);
    done = (func_800B2B68(&D_801E5B88) == 0) * 2;
    arg0->unkC++;
    return done;
}
