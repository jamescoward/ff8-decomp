/**
 * @file effect_213_0D38.c
 * @brief Storm Breath
 */
#include "common.h"
#include "effect/effect_213_0D38.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "psxsdk/inline_c.h"
#include "battle/bc_object16.h"

extern BattleSpriteAnim D_801A68CC;

extern BattleSpriteAnim D_801A67F0;

extern s32 D_801A64A0[];

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[2];
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ SVECTOR unk28;
} func_801A1EB0_arg0;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} func_801A1B14_arg1;

typedef struct {
    /** 0x00 */ u8 pad0[0x20];
    /** 0x20 */ func_801A1B14_arg1 unk20;
} func_801A1E24_scratch;

static s32 func_801A1B14(EffectMesh *arg0, func_801A1B14_arg1 *arg1);

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ CVECTOR unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u8 padE[0x2];
    /** 0x10 */ RECT unk10;
    /** 0x18 */ RECT unk18;
    /** 0x20 */ s32 *unk20;
    /** 0x24 */ s32 *unk24;
    /** 0x28 */ u8 pad28[0x8];
    /** 0x30 */ s32 unk30;
    /** 0x34 */ s32 unk34;
    /** 0x38 */ u8 pad38[0x5C - 0x38];
} func_801A1A8C_arg0;

void *func_801A154C(func_801A1A8C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

void *func_801A1074(func_801A1A8C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

typedef struct {
    /** 0x0000 */ u8 unk0[64][0x20];
    /** 0x0800 */ u8 unk800[0x4E8];
    /** 0x0CE8 */ u8 unkCE8[0x1A2C - 0xCE8];
    /** 0x1A2C */ u8 unk1A2C[2][0x10000];
} D_801A9FBC_data;

extern D_801A9FBC_data *D_801D3048;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3530_arg0;

extern func_801A3530_arg0 D_801D3030;

extern BattleEffectSlot *D_801D3024;

extern EffectAnimSet *D_801D3020;

extern D_801A9FBC_data D_801A9FBC;

extern func_800B2A84_List D_801A9FAC;

extern u8 D_801A3A28[];

s32 func_801A3530(func_801A3530_arg0 *arg0);

extern void *D_801D3044;

extern BattleSpriteAnim D_801A6690;

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[2];
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
} func_801A227C_arg0;

INCLUDE_ASM("asm/ovl/effect_213/nonmatchings/effect_213_0D38", func_801A0D38);

static void func_801A0F8C(s16 arg0, MATRIX *arg1) {
    s16 sin;
    s16 cos;

    sin = rsin(arg0);
    cos = rcos(arg0);
    arg1->m[0][0] = cos;
    arg1->m[0][1] = 0;
    arg1->m[0][2] = sin;
    arg1->m[1][0] = 0;
    arg1->m[1][1] = ONE;
    arg1->m[1][2] = 0;
    arg1->m[2][0] = -sin;
    arg1->m[2][1] = 0;
    arg1->m[2][2] = cos;
}

static void func_801A1000(s16 arg0, MATRIX *arg1) {
    s16 sin;
    s16 cos;

    sin = rsin(arg0);
    cos = rcos(arg0);
    arg1->m[0][0] = cos;
    arg1->m[0][1] = -sin;
    arg1->m[0][2] = 0;
    arg1->m[1][0] = sin;
    arg1->m[1][1] = cos;
    arg1->m[1][2] = 0;
    arg1->m[2][0] = 0;
    arg1->m[2][1] = 0;
    arg1->m[2][2] = ONE;
}

INCLUDE_ASM("asm/ovl/effect_213/nonmatchings/effect_213_0D38", func_801A1074);

INCLUDE_ASM("asm/ovl/effect_213/nonmatchings/effect_213_0D38", func_801A154C);

static void *func_801A1A8C(func_801A1A8C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    s32 *words = arg0->unk0; // the match needs this second pointer into the file
    s32 *file = words;

    words += 2;
    arg0->unk20 = words;
    file = (s32 *)((u8 *)file + file[0]); // the first word is an offset in bytes
    arg0->unk24 = file + 3;
    arg3 = func_801A1074(arg0, arg1, arg2, arg3);
    arg0->unk24 += 3;
    return func_801A154C(arg0, arg1, arg2, arg3);
}

static s32 func_801A1B14(EffectMesh *arg0, func_801A1B14_arg1 *arg1) {
    EffectJoint *joints;
    MATRIX *mtx;
    u32 *list;
    s16 *data;
    s32 count;
    s32 groups;
    s32 joint;
    s32 size;
    s32 i;
    s32 j;

    joints = arg0->skeleton->joints;
    list = arg0->parts;
    count = *list++;
    for (i = 0; i < count; i++) {
        data = (s16 *)((u8 *)arg0->parts + *list++);
        if (arg1->unk0 & (1 << i)) {
            groups = *data++;
            for (j = 0; j < groups; j++) {
                joint = *data++;
                size = *data++;
                mtx = &joints[joint].mtx;
                arg1->unk4 -= size;
                if (arg1->unk4 <= 0) {
                    arg1->unk4 = -arg1->unk4;
                    data += arg1->unk4 * 3;
                    SetRotMatrix(mtx);
                    SetTransMatrix(mtx);
                    arg1->unk10.vx = *data++;
                    arg1->unk10.vy = *data++;
                    arg1->unk10.vz = *data++;
                    gte_ldv0(&arg1->unk10);
                    gte_rt();
                    gte_stsv(&arg1->unk8);
                    return 1;
                }
                data += size * 3;
            }
        }
    }
    return 0;
}

static void func_801A1C8C(BattleEffectSlot *arg0, s32 arg1, SVECTOR *arg2) {
    func_801A1E24_scratch *scratch;
    struct EffectAttachment *attachment;
    struct EffectAttachment *model;
    s32 found;

    scratch = func_800B3698(sizeof(func_801A1E24_scratch));
    model = &arg0->unk060;
    scratch->unk20.unk4 = arg1;
    scratch->unk20.unk0 = arg0->unk07C;
    func_800BD1B4(model, &arg0->mtx);
    found = func_801A1B14(model->mesh, &scratch->unk20);
    func_800BC420(model);
    if (found == 0) {
        attachment = arg0->unk078;
        if (attachment != NULL) {
            scratch->unk20.unk0 = 0xFFFFFFFF;
            func_800BD1B4(attachment, &arg0->mtx);
            func_801A1B14(attachment->mesh, &scratch->unk20);
            func_800BC420(attachment);
        }
    }
    *arg2 = scratch->unk20.unk8;
    func_800B36B8(sizeof(func_801A1E24_scratch));
}

static s32 func_801A1D8C(EffectMesh *arg0, u32 *arg1) {
    s32 total = 0;
    u32 *list;
    s16 *data;
    s32 count;
    s32 groups;
    s32 size;
    s32 i;
    s32 j;

    list = arg0->parts;
    count = *list++;
    for (i = 0; i < count; i++) {
        data = (s16 *)((u8 *)arg0->parts + *list++);
        if (*arg1 & (1 << i)) {
            groups = *data++;
            for (j = 0; j < groups; j++) {
                data++;
                size = *data++;
                data += size * 3;
                total += size;
            }
        }
    }
    return total;
}

INCLUDE_ASM("asm/ovl/effect_213/nonmatchings/effect_213_0D38", func_801A1E24);

s32 func_801A1EB0(func_801A1EB0_arg0 *arg0) {
    MATRIX mtx;
    VECTOR scale;
    BattleEffectPrim *prim;

    prim = func_800B3698(sizeof(BattleEffectPrim));
    RotMatrix(&arg0->unk20, &mtx);
    if (arg0->unkC > 21) {
        scale.vx = scale.vy = scale.vz = ONE - ((arg0->unkC - 22) << 12) / 12;
        ScaleMatrix(&mtx, &scale);
    }
    mtx.t[0] = arg0->unk10.vx;
    mtx.t[1] = arg0->unk10.vy;
    mtx.t[2] = arg0->unk10.vz;
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim->dispatch = D_801A64A0;
    prim->flags = 0;
    D_801D3044 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D3044);
    func_800B36B8(sizeof(BattleEffectPrim));
    arg0->unk18.vy += 20;
    arg0->unk10.vx += arg0->unk18.vx;
    arg0->unk10.vy += arg0->unk18.vy;
    arg0->unk10.vz += arg0->unk18.vz;
    if (arg0->unk10.vy >= 0 && arg0->unk18.vy > 0) {
        arg0->unk18.vy = -arg0->unk18.vy - 20;
        arg0->unk28.vx = -arg0->unk28.vx;
        arg0->unk28.vy = -arg0->unk28.vy;
        arg0->unk28.vz = -arg0->unk28.vz;
    }
    arg0->unk20.vx += arg0->unk28.vx;
    arg0->unk20.vy += arg0->unk28.vy;
    arg0->unk20.vz += arg0->unk28.vz;
    arg0->unkC++;
    return arg0->unkC > 29 ? 2 : 0;
}

INCLUDE_ASM("asm/ovl/effect_213/nonmatchings/effect_213_0D38", func_801A2090);

s32 func_801A227C(func_801A227C_arg0 *arg0) {
    void **head;
    BattleSpritePrim *prim;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    head = &D_801D3044;
    prim->anim = &D_801A6690;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk10.vx += arg0->unk18.vx;
    arg0->unk10.vy += arg0->unk18.vy;
    arg0->unk10.vz += arg0->unk18.vz;
    arg0->unkC++;
    return arg0->unkC > 12 ? 2 : 0;
}

INCLUDE_ASM("asm/ovl/effect_213/nonmatchings/effect_213_0D38", func_801A2360);

s32 func_801A24C0(func_801A227C_arg0 *arg0) {
    void **head;
    BattleSpritePrim *prim;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    head = &D_801D3044;
    prim->anim = &D_801A68CC;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk10.vx += arg0->unk18.vx;
    arg0->unk10.vy += arg0->unk18.vy;
    arg0->unk10.vz += arg0->unk18.vz;
    arg0->unkC++;
    return arg0->unkC > 11 ? 2 : 0;
}

static s32 func_801A25A4(func_801A227C_arg0 *arg0) {
    void **head;
    BattleSpritePrim *prim;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    head = &D_801D3044;
    prim->anim = &D_801A67F0;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk10.vx += arg0->unk18.vx;
    arg0->unk10.vy += arg0->unk18.vy;
    arg0->unk10.vz += arg0->unk18.vz;
    arg0->unkC++;
    return arg0->unkC > 7 ? 2 : 0;
}

INCLUDE_ASM("asm/ovl/effect_213/nonmatchings/effect_213_0D38", func_801A2688);

INCLUDE_ASM("asm/ovl/effect_213/nonmatchings/effect_213_0D38", func_801A3530);

func_800B2A84_List *func_801A3958(EffectAnimSet *arg0) {
    func_801A3530_arg0 *task;

    func_800BB084(&D_801A9FBC);
    D_801D3048 = &D_801A9FBC;
    D_801D3020 = arg0;
    D_801D3024 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A9FAC, &D_801D3030, sizeof(D_801D3030), 1);
    task = func_800B2A84(&D_801A9FAC, func_801A3530);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801A3A28);
    return &D_801A9FAC;
}
