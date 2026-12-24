/**
 * @file effect_110_0044.c
 * @brief Biggs + Wedge 1st Death
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_110_0044.h"
#include "battle/bc_object16.h"
#include "effect/lib/fill.h"
#include "psxsdk/inline_c.h"

extern void *D_801CE434;

extern s32 D_801A4ADC[];

extern s32 D_801A4E44[];

extern BattleSpriteAnim D_801A5034;

extern BattleSpriteAnim D_801A5194;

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
} func_801A0B44_arg0;

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[2];
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
} func_801A1334_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[2];
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ SVECTOR unk28;
} func_801A0F68_arg0;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} func_801A0BCC_arg1;

typedef struct {
    /** 0x00 */ u8 pad0[0x20];
    /** 0x20 */ func_801A0BCC_arg1 unk20;
} func_801A0EDC_scratch;

typedef struct {
    /** 0x0000 */ u8 unk0[2][0x2C];
    /** 0x0058 */ u8 unk58[16][0x30];
    /** 0x0358 */ u8 unk358[16][0x14];
    /** 0x0498 */ u8 unk498[128][0x20];
    /** 0x1498 */ u8 unk1498[0x64];
    /** 0x14FC */ SVECTOR unk14FC[308];
    /** 0x1E9C */ u8 unk1E9C[2][0x10000];
} D_801A53D8_data;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A2128_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ BattleEffectSlot *unk10[3];
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ s16 unk26;
    /** 0x28 */ s32 unk28;
    /** 0x2C */ u8 pad2C[0x34 - 0x2C];
    /** 0x34 */ SVECTOR unk34;
    /** 0x3C */ u8 pad3C[0x44 - 0x3C];
    /** 0x44 */ MATRIX unk44;
} func_801A18CC_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ func_801A18CC_arg0 *unk10;
} func_801A1148_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ func_801A18CC_arg0 *unk10;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ u8 pad18[0x1C - 0x18];
    /** 0x1C */ BattleEffectSlot *unk1C;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ s16 unk26;
    /** 0x28 */ s16 unk28;
    /** 0x2A */ u8 pad2A[0x2C - 0x2A];
} func_801A14FC_arg0;

extern D_801A53D8_data D_801A53D8;

extern D_801A53D8_data *D_801CE438;

extern func_800B2A84_List D_801A5378;

extern func_800B2A84_List D_801A53C8;

extern func_801A2128_arg0 D_801CE420;

extern EffectAnimSet *D_801CE410;

static void func_801A0044(s16 arg0, MATRIX *arg1);
static void func_801A00B8(s16 arg0, MATRIX *arg1);
void *func_801A012C(func_801A0B44_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
void *func_801A0604(func_801A0B44_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
static void *func_801A0B44(func_801A0B44_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
static s32 func_801A0BCC(EffectMesh *arg0, func_801A0BCC_arg1 *arg1);
static void func_801A0D44(BattleEffectSlot *arg0, s32 arg1, SVECTOR *arg2);
static s32 func_801A0E44(EffectMesh *arg0, u32 *arg1);
static s32 func_801A0EDC(BattleEffectSlot *arg0);
s32 func_801A0F68(func_801A0F68_arg0 *arg0);
s32 func_801A1148(func_801A1148_arg0 *arg0);
static s32 func_801A1418(func_801A1334_arg0 *arg0);
s32 func_801A14FC(func_801A14FC_arg0 *arg0);
static void func_801A1818(func_801A18CC_arg0 *arg0, s32 arg1);
s32 func_801A2128(func_801A2128_arg0 *arg0);

static void func_801A0044(s16 arg0, MATRIX *arg1) {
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

static void func_801A00B8(s16 arg0, MATRIX *arg1) {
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

INCLUDE_ASM("asm/ovl/effect_110/nonmatchings/effect_110_0044", func_801A012C);

INCLUDE_ASM("asm/ovl/effect_110/nonmatchings/effect_110_0044", func_801A0604);

static void *func_801A0B44(func_801A0B44_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    s32 *words = arg0->unk0; // the match needs this second pointer into the file
    s32 *file = words;

    words += 2;
    arg0->unk20 = words;
    file = (s32 *)((u8 *)file + file[0]); // the first word is an offset in bytes
    arg0->unk24 = file + 3;
    arg3 = func_801A012C(arg0, arg1, arg2, arg3);
    arg0->unk24 += 3;
    return func_801A0604(arg0, arg1, arg2, arg3);
}

static s32 func_801A0BCC(EffectMesh *arg0, func_801A0BCC_arg1 *arg1) {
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

static void func_801A0D44(BattleEffectSlot *arg0, s32 arg1, SVECTOR *arg2) {
    func_801A0EDC_scratch *scratch;
    struct EffectAttachment *attachment;
    struct EffectAttachment *model;
    s32 found;

    scratch = func_800B3698(sizeof(func_801A0EDC_scratch));
    model = &arg0->unk060;
    scratch->unk20.unk4 = arg1;
    scratch->unk20.unk0 = arg0->unk07C;
    func_800BD1B4(model, &arg0->mtx);
    found = func_801A0BCC(model->mesh, &scratch->unk20);
    func_800BC420(model);
    if (found == 0) {
        attachment = arg0->unk078;
        if (attachment != NULL) {
            scratch->unk20.unk0 = 0xFFFFFFFF;
            func_800BD1B4(attachment, &arg0->mtx);
            func_801A0BCC(attachment->mesh, &scratch->unk20);
            func_800BC420(attachment);
        }
    }
    *arg2 = scratch->unk20.unk8;
    func_800B36B8(sizeof(func_801A0EDC_scratch));
}

static s32 func_801A0E44(EffectMesh *arg0, u32 *arg1) {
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

static s32 func_801A0EDC(BattleEffectSlot *arg0) {
    func_801A0EDC_scratch *scratch;
    struct EffectAttachment *attachment;
    s32 count;

    scratch = func_800B3698(sizeof(func_801A0EDC_scratch));
    scratch->unk20.unk0 = arg0->unk07C;
    count = func_801A0E44(arg0->unk060.mesh, &scratch->unk20.unk0);
    attachment = arg0->unk078;
    if (attachment != NULL) {
        scratch->unk20.unk0 = 0xFFFFFFFF;
        count += func_801A0E44(attachment->mesh, &scratch->unk20.unk0);
    }
    func_800B36B8(sizeof(func_801A0EDC_scratch));
    return count;
}

s32 func_801A0F68(func_801A0F68_arg0 *arg0) {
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
    prim->dispatch = D_801A4E44;
    prim->flags = 0;
    D_801CE434 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801CE434);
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

s32 func_801A1148(func_801A1148_arg0 *arg0) {
    SVECTOR pos;
    VECTOR unused; // never used, but the stack frame only matches with it
    MATRIX mtx;
    VECTOR trans;
    func_801A18CC_arg0 *parent;
    BattleEffectPrim *prim;
    s16 angle;
    s16 radius;
    s16 scale;

    parent = arg0->unk10;
    prim = func_800B3698(sizeof(BattleEffectPrim));
    angle = arg0->unkE + parent->unk26;
    radius = rsin(arg0->unkE >> 1) >> 3;
    pos.vx = (rcos(angle) * radius) >> 12;
    pos.vy = -(rsin(angle) * radius) >> 12;
    pos.vz = (arg0->unkE * parent->unk28) >> 12;
    SetRotMatrix(&parent->unk44);
    trans.vx = parent->unk34.vx;
    trans.vy = parent->unk34.vy;
    trans.vz = parent->unk34.vz;
    // SetTransMatrix only reads the matrix's t, so it gets the address that puts t on trans
    SetTransMatrix((MATRIX *)((u8 *)&trans - (u32)&((MATRIX *)NULL)->t));
    gte_ldv0(&pos);
    gte_rt();
    gte_stlvnl(mtx.t);
    scale = arg0->unkE + 0x400;
    mtx.m[2][2] = ONE;
    mtx.m[0][1] = mtx.m[0][2] = mtx.m[1][0] = mtx.m[1][2] = mtx.m[2][0] = mtx.m[2][1] = 0;
    mtx.m[0][0] = mtx.m[1][1] = scale;
    MulMatrix2(&parent->unk44, &mtx);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    prim->dispatch = D_801A4ADC;
    D_801CE434 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801CE434);
    func_800B36B8(sizeof(BattleEffectPrim));
    arg0->unkE += 0x80;
    return arg0->unkE >= ONE ? 2 : 0;
}

s32 func_801A1334(func_801A1334_arg0 *arg0) {
    void **head;
    BattleSpritePrim *prim;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    head = &D_801CE434;
    prim->anim = &D_801A5034;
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

static s32 func_801A1418(func_801A1334_arg0 *arg0) {
    void **head;
    BattleSpritePrim *prim;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    head = &D_801CE434;
    prim->anim = &D_801A5194;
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

INCLUDE_ASM("asm/ovl/effect_110/nonmatchings/effect_110_0044", func_801A14FC);

static void func_801A1818(func_801A18CC_arg0 *arg0, s32 arg1) {
    func_801A14FC_arg0 *task;

    task = func_800B2A84(&D_801A5378, func_801A14FC);
    if (task != NULL) {
        effectFillWords((s32 *)&task->unkC, 0, 8); // clears unkC to the end of the struct as words
        task->unk10 = arg0;
        task->unk1C = arg0->unk10[arg1];
        task->unk16 = func_801A0EDC(task->unk1C);
        task->unk28 = 8;
        task->unk20 = arg1;
        switch (arg1) {
            case 0:
                task->unk22 = 10;
                task->unk14 = 15;
                break;
            case 1:
                task->unk22 = 2;
                task->unk14 = 15;
                break;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_110/nonmatchings/effect_110_0044", func_801A18CC);

INCLUDE_ASM("asm/ovl/effect_110/nonmatchings/effect_110_0044", func_801A2128);

func_800B2A84_List *func_801A24BC(EffectAnimSet *arg0) {
    func_801A2128_arg0 *task;

    func_800BB084(&D_801A53D8);
    // the image is in VRAM now, so its memory is reused
    D_801CE438 = &D_801A53D8;
    D_801CE410 = arg0;
    func_800B2A00(&D_801A53C8, &D_801CE420, sizeof(D_801CE420), 1);
    task = func_800B2A84(&D_801A53C8, func_801A2128);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    return &D_801A53C8;
}
