/**
 * @file effect_165.c
 * @brief Lion Heart
 */
#include "common.h"
#include "battle/bc_object11.h"
#include "effect/lib/emit_mode.h"
#include "psxsdk/libcd.h"

static void func_801B1F08(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2);

extern s16 D_801F402E[];

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801B5A50_unk078;

static void func_801B5998(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

extern s32 D_801F1788;

extern u8 *D_801F1784;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s16 *unk14;
    /** 0x18 */ MATRIX *unk18;
    /** 0x1C */ BattleEffectSlot *unk1C;
} func_801B3DFC_arg0;

s32 func_801B3DFC(func_801B3DFC_arg0 *arg0);

extern s32 D_801F4134;

extern func_800B2A84_List D_801F1770;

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
} D_801F1770_Node;

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B0000);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B02B0);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B07BC);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B0DC0);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B1450);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B1C70);

static void func_801B1F08(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2) {
    arg2->vx = arg0->vy * arg1->vz - arg1->vy * arg0->vz;
    arg2->vy = arg1->vx * arg0->vz - arg0->vx * arg1->vz;
    arg2->vz = arg0->vx * arg1->vy - arg1->vx * arg0->vy;
}

static void func_801B1F9C(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
    SVECTOR edge1;
    SVECTOR edge2;

    edge1.vx = arg1->vx - arg0->vx;
    edge1.vy = arg1->vy - arg0->vy;
    edge1.vz = arg1->vz - arg0->vz;
    edge2.vx = arg2->vx - arg0->vx;
    edge2.vy = arg2->vy - arg0->vy;
    edge2.vz = arg2->vz - arg0->vz;
    func_801B1F08(&edge1, &edge2, arg3);
    VectorNormalSS(arg3, arg3);
    arg3->pad = -((arg3->vx * arg0->vx + arg3->vy * arg0->vy + arg3->vz * arg0->vz) >> 12);
}

static void func_801B20A0(SVECTOR *arg0, SVECTOR *arg1) {
    arg1->pad = -((arg1->vx * arg0->vx + arg1->vy * arg0->vy + arg1->vz * arg0->vz) >> 12);
}

static void func_801B20F4(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
    s32 dx; // dx and dy also hold the u and v differences, which the match needs
    s32 dy;
    s32 dz;
    s32 value; // the divisor, then arg0's u and v: the match needs one variable for all of them
    s32 t;

    dx = arg1->vx - arg0->vx;
    dy = arg1->vy - arg0->vy;
    dz = arg1->vz - arg0->vz;
    value = (arg2->vx * dx + arg2->vy * dy + arg2->vz * dz) >> 12;
    if (value == 0) {
        value = 1;
    }
    t = -(arg2->vx * arg0->vx + arg2->vy * arg0->vy + arg2->vz * arg0->vz + (arg2->pad << 12)) / value;
    arg3->vx = arg0->vx + (t * dx >> 12);
    arg3->vy = arg0->vy + (t * dy >> 12);
    arg3->vz = arg0->vz + (t * dz >> 12);

    // The pads of arg0, arg1 and arg3 hold u in the low byte and v in the high byte.
    value = arg0->pad & 0xFF;
    dx = (arg1->pad & 0xFF) - value;
    arg3->pad = value + (t * dx >> 12);
    value = arg0->pad & 0xFF00;
    dy = (arg1->pad & 0xFF00) - value;
    arg3->pad |= (value + (t * dy >> 12)) & 0xFF00;
}

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B22A0);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B23E0);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B24F4);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B25E4);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B2730);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B29F0);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B2EB8);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B2FD8);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B3770);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B3A2C);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B3BDC);

static s32 func_801B3C80(s16 **arg0) {
    s32 value;

    value = *(*arg0)++;
    if (value < 0) {
        value = D_801F402E[-value];
    }
    return value;
}

void func_801B3CB4(s16 **arg0, SVECTOR *arg1) {
    arg1->vx = *(*arg0)++ * D_801F4134;
    arg1->vy = *(*arg0)++;
    arg1->vz = *(*arg0)++;
}

s32 func_801B3D04(s32 arg0, s32 arg1) {
    s32 start;
    s32 count;
    s32 i;

    start = arg0;
    if (arg1 > 0) {
        count = arg1 >> 8;
        for (i = 0; i < count; i++) {
            arg0 = rsin(arg0 / 4);
        }
    } else if (arg1 < 0) {
        arg1 = -arg1;
        count = arg1 >> 8;
        arg0 = ONE - arg0;
        for (i = 0; i < count; i++) {
            arg0 = rsin(arg0 / 4);
        }
        arg0 = ONE - arg0;
    } else {
        return arg0;
    }
    count = (arg1 & 0xFF) + 1;
    arg0 *= count;
    return (arg0 + start * (256 - count)) >> 8;
}

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B3DFC);

void func_801B4CDC(s16 *arg0, MATRIX *arg1, BattleEffectSlot *arg2) {
    func_801B3DFC_arg0 *task;

    task = func_800B2A84(&D_801F1770, func_801B3DFC);
    task->unkC = 0;
    task->unkE = 0;
    task->unk14 = arg0;
    task->unk18 = arg1;
    task->unk1C = arg2;
    D_801F4134 = 1;
}

static void func_801B4D4C(s32 (*arg0)(D_801F1770_Node *)) {
    D_801F1770_Node *task;

    task = func_800B2A84(&D_801F1770, arg0);
    task->unkC = 0;
    task->unkE = 0;
}

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B4D78);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B4DA8);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B4DDC);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B4EAC);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B4F98);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B4FDC);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B5020);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B5308);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B5608);

static void func_801B5998(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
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

static void func_801B5A50(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    MATRIX mtx;

    if (arg0->unk078 != NULL) {
        func_801B5998(arg0->unk078, arg1, arg2, arg3);
        CompMatrix(&arg0->mtx, &((func_801B5A50_unk078 *)arg0->unk078)->unk24, &mtx);
        ApplyMatrixLV(&mtx, arg2, arg2);
        VectorNormal(arg2, arg2);
        ApplyMatrixSV(&mtx, arg3, arg3);
        arg3->vx += mtx.t[0];
        arg3->vy += mtx.t[1];
        arg3->vz += mtx.t[2];
    }
}

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B5B1C);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B6188);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B61D8);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B62B8);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B647C);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B6554);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B6918);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B6E68);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B74C8);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B75BC);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B7AB8);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B7AF8);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B7C3C);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B7CA4);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B80CC);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B8134);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B8684);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B86EC);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B88D8);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B8A7C);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B8F18);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B9514);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B9718);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B9918);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B9DC4);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B9F40);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BA560);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BA6D8);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BA7C8);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BA8AC);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BAA94);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BABD8);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BAD78);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BAE1C);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BB278);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BB2E0);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BB570);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BB5E4);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BB77C);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BBC0C);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BC168);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BC2E0);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BC6F4);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BCAD8);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BCFFC);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BD194);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BD258);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BD688);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BD7D8);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BD830);

static s32 func_801BE158(D_801F1770_Node *arg0) {
    s32 done;

    D_801F1788 = (s32)((arg0->unkC & 1) ? D_801F1784 + 0x8000 : D_801F1784);
    done = (func_800B2B68(&D_801F1770) == 0) * 2;
    arg0->unkC++;
    return done;
}
