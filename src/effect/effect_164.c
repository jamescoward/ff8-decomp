/**
 * @file effect_164.c
 * @brief Blasting Zone
 */
#include "common.h"
#include "battle/bc_object11.h"
#include "effect/lib/emit_mode.h"
#include "psxsdk/libcd.h"

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ s32 *unk4;
    /** 0x08 */ u8 unk8;
    /** 0x09 */ u8 unk9;
    /** 0x0A */ u8 unkA;
    /** 0x0B */ u8 padB[0xC - 0xB];
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ RECT unk18;
    /** 0x20 */ s32 unk20;
    /** 0x24 */ s32 *unk24;
    /** 0x28 */ u8 pad28[0x6C - 0x28];
    /** 0x6C */ s32 unk6C;
    /** 0x70 */ s32 unk70;
    /** 0x74 */ u32 unk74;
    /** 0x78 */ u32 unk78;
} func_801B1960_arg0;

typedef struct {
    /** 0x00 */ POLY_FT3 unk0;
    /** 0x20 */ u32 unk20;
    /** 0x24 */ u32 unk24;
} func_801B1960_prim;

func_801B1960_prim *func_801B12F8(func_801B1960_arg0 *arg0, u32 *arg1, s32 arg2, func_801B1960_prim *arg3);

func_801B1960_prim *func_801B0DB0(func_801B1960_arg0 *arg0, u32 *arg1, s32 arg2, func_801B1960_prim *arg3);

func_801B1960_prim *func_801B07B0(func_801B1960_arg0 *arg0, u32 *arg1, s32 arg2, func_801B1960_prim *arg3);

func_801B1960_prim *func_801B02A8(func_801B1960_arg0 *arg0, u32 *arg1, s32 arg2, func_801B1960_prim *arg3);

extern s16 D_801F0FEE[];

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801B52A8_unk078;

static void func_801B51F0(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s16 *unk14;
    /** 0x18 */ MATRIX *unk18;
    /** 0x1C */ BattleEffectSlot *unk1C;
} func_801B4210_arg0;

s32 func_801B4210(func_801B4210_arg0 *arg0);

extern s32 D_801F10F4;

extern func_800B2A84_List D_801EE660;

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
} D_801EE660_Node;

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B0000);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B02A8);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B07B0);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B0DB0);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B12F8);

static func_801B1960_prim *func_801B1960(func_801B1960_arg0 *arg0, u32 *arg1, s32 arg2, func_801B1960_prim *arg3) {
    RECT rect;

    arg0->unk4 = arg0->unk0 + 2;
    arg0->unk24 = (s32 *)((u8 *)arg0->unk0 + arg0->unk0[0]); // the first word is an offset in bytes
    rect.x = rect.y = 0;
    rect.w = rect.h = 0;
    arg0->unk74 = _get_tw(&arg0->unk18);
    arg0->unk78 = _get_tw(&rect);
    arg0->unk6C = arg0->unk10 % arg0->unk18.w;
    arg0->unk70 = arg0->unk14 % arg0->unk18.h;
    gte_SetFarColor(arg0->unk8, arg0->unk9, arg0->unkA);
    arg0->unk24 += 2;
    if (*arg0->unk24 != 0) {
        arg3 = func_801B02A8(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801B07B0(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    arg0->unk24 += 2;
    if (*arg0->unk24 != 0) {
        arg3 = func_801B0DB0(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801B12F8(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    return arg3;
}

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B1BF8);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B1ED0);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B2200);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B2594);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B2984);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B2DE0);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B3330);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B3840);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B3E50);

static s32 func_801B4094(s16 **arg0) {
    s32 value;

    value = *(*arg0)++;
    if (value < 0) {
        value = D_801F0FEE[-value];
    }
    return value;
}

void func_801B40C8(s16 **arg0, SVECTOR *arg1) {
    arg1->vx = *(*arg0)++ * D_801F10F4;
    arg1->vy = *(*arg0)++;
    arg1->vz = *(*arg0)++;
}

s32 func_801B4118(s32 arg0, s32 arg1) {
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

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B4210);

void func_801B50F0(s16 *arg0, MATRIX *arg1, BattleEffectSlot *arg2) {
    func_801B4210_arg0 *task;

    task = func_800B2A84(&D_801EE660, func_801B4210);
    task->unkC = 0;
    task->unkE = 0;
    task->unk14 = arg0;
    task->unk18 = arg1;
    task->unk1C = arg2;
    D_801F10F4 = 1;
}

static void func_801B5160(s32 (*arg0)(D_801EE660_Node *)) {
    D_801EE660_Node *task;

    task = func_800B2A84(&D_801EE660, arg0);
    task->unkC = 0;
    task->unkE = 0;
}

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B518C);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B51BC);

static void func_801B51F0(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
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

static void func_801B52A8(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    MATRIX mtx;

    if (arg0->unk078 != NULL) {
        func_801B51F0(arg0->unk078, arg1, arg2, arg3);
        CompMatrix(&arg0->mtx, &((func_801B52A8_unk078 *)arg0->unk078)->unk24, &mtx);
        ApplyMatrixLV(&mtx, arg2, arg2);
        VectorNormal(arg2, arg2);
        ApplyMatrixSV(&mtx, arg3, arg3);
        arg3->vx += mtx.t[0];
        arg3->vy += mtx.t[1];
        arg3->vz += mtx.t[2];
    }
}

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B5374);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B5454);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B55F4);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B5694);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B5848);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B58E4);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B5DF4);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B6208);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B6414);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B6570);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B6748);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B68F4);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B6B24);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B6FC4);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B70E0);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B7184);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B732C);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B7374);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B74D8);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B753C);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B76CC);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B772C);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B7924);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B7A38);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B7D40);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B7F88);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B8170);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B8418);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B8624);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B8680);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B8964);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B8A24);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B8BC0);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B8C54);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B8DFC);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B8E90);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B931C);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B94B0);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B966C);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B96A8);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B9B68);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B9D0C);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B9D64);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B9FC8);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801BA01C);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801BA4B0);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801BA574);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801BA5CC);

INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801BAD00);
