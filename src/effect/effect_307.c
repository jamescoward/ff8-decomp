/**
 * @file effect_307.c
 * @brief Ray-Bomb (Quistis)
 */
#include "common.h"
#include "effect.h"
#include "effect/effect_307.h"
#include "battle/bc_object14.h"
#include "battle/bc_object16.h"
#include "psxsdk/libc.h"

extern SVECTOR D_801D8E50;

extern s32 D_801D778C[];

extern BattleSpriteAnim D_801D5164;

s32 func_801A2644(void);

extern void *D_801D8E4C;

extern BattleSpriteAnim D_801D518C;

#define D_801D8E68_COUNT 80

#define D_801D8028_COUNT 100

#define D_801D7FF8_COUNT 2

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u8 pad04[0x14];
} D_801D8E68_Struct;

extern D_801D8E68_Struct D_801D8E68[];

typedef struct {
    /** 0x00000 */ u8 unk0[2][0x8000];
    /** 0x10000 */ u8 unk10000[1]; // the real length isn't known
} D_801D8E48_Struct;

extern D_801D8E48_Struct *D_801D8E48;

extern func_800B2A84_List D_801D8E38;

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
} D_801D8E38_Node;

extern D_801D8E38_Node D_801D8028[];

extern func_800B2A84_List D_801D8018;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801D6834_Node;

extern D_801D6834_Node D_801D7FF8[];

extern s32 D_801D7FF0;

extern EffectAnimSet *D_801D7FE8;

extern D_801D8E48_Struct D_801A4598;

extern u8 D_801A2890[];

static s32 func_801A2810(D_801D6834_Node *arg0);

s32 func_801A178C(D_801D8E38_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801D6834_Node *node0;
    D_801D8E38_Node *node1;
    s32 i;

    D_801D8E48 = &D_801A4598;
    D_801D7FE8 = arg0;
    D_801D7FF0 = arg0->slot;
    func_800B2A00(&D_801D8018, D_801D7FF8, sizeof(D_801D6834_Node), D_801D7FF8_COUNT);
    node0 = func_800B2A84(&D_801D8018, func_801A2810);
    node0->unkC = 0;
    func_800B2A00(&D_801D8E38, D_801D8028, sizeof(D_801D8E38_Node), D_801D8028_COUNT);
    node1 = func_800B2A84(&D_801D8E38, func_801A178C);
    node1->unkC = 0;
    func_800C3BE0(D_801A2890);
    func_800BB084(&D_801A4598);
    for (i = 0; i < D_801D8E68_COUNT; i++) {
        D_801D8E68[i].unk0 = 0;
    }
    return &D_801D8018;
}

INCLUDE_ASM("asm/ovl/effect_307/nonmatchings/effect_307", func_801A00F4);

INCLUDE_ASM("asm/ovl/effect_307/nonmatchings/effect_307", func_801A02D8);

s32 func_801A047C(D_801D8E38_Node *arg0) {
    SVECTOR angle;
    MATRIX mtx;
    VECTOR scale;
    BattleSpritePrim *prim;
    void **head;

    if (arg0->unkE > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unkE--;
    } else {
        angle.vx = ONE / 4;
        angle.vy = arg0->unk18;
        angle.vz = 0;
        RotMatrixYXZ(&angle, &mtx);
        mtx.t[0] = arg0->unk10.vx;
        mtx.t[1] = arg0->unk10.vy;
        mtx.t[2] = arg0->unk10.vz;
        scale.vx = scale.vy = scale.vz = arg0->unk1C;
        ScaleMatrix(&mtx, &scale);
        CompMatrix(&D_800F02C8, &mtx, &mtx);
        SetRotMatrix(&mtx);
        SetTransMatrix(&mtx);
        prim = func_800B3698(sizeof(BattleSpritePrim));
        prim->anim = &D_801D5164;
        prim->frame = 0;
        prim->colour.r = prim->colour.g = prim->colour.b = 128 - 128 / arg0->unk20 * arg0->unkC;
        prim->flags = BATTLE_SPRITE_FLAG_COLOUR | BATTLE_SPRITE_FLAG_UV_INSET;
        head = &D_801D8E4C;
        *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
        func_800B36B8(sizeof(BattleSpritePrim));
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unkC++;
        return (arg0->unkC >= arg0->unk20) * 2;
    }
    return 0;
}

static s32 func_801A0644(D_801D8E38_Node *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unk10, arg0->unk1C, -(arg0->unk1C >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801D8E4C;
    prim->anim = &D_801D518C;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk10.vy += arg0->unk10.pad;
    arg0->unkC++;
    return arg0->unkC >= arg0->unkE ? 2 : 0;
}

s32 func_801A0724(D_801D8E38_Node *arg0) {
    SVECTOR angle;
    SVECTOR pos;
    MATRIX mtx;
    MATRIX roll;
    VECTOR scale;
    VECTOR axis;
    VECTOR delta;
    VECTOR cross;
    VECTOR dir;
    VECTOR view;
    BattleEffectPrim *prim;
    D_801D8E38_Node *task;
    s32 length;
    s32 count;
    s32 i;

    axis.vx = 0;
    axis.vy = 0;
    axis.vz = -ONE;
    angle.vx = 0;
    angle.vy = arg0->unk18;
    angle.vz = 0;
    RotMatrix(&angle, &mtx);
    delta.vx = arg0->unk10.vx - D_801D8E50.vx;
    delta.vy = arg0->unk10.vy - D_801D8E50.vy;
    delta.vz = arg0->unk10.vz - D_801D8E50.vz;
    count = VectorNormal(&delta, &dir);
    ApplyMatrixLV(&mtx, &dir, &dir);
    func_800C6F88(func_800C6EAC(&axis, &dir, &cross), &mtx, &cross);
    axis.vx = 0;
    axis.vy = -ONE;
    axis.vz = 0;
    mtx.t[0] = D_801D8E50.vx;
    mtx.t[1] = D_801D8E50.vy;
    mtx.t[2] = D_801D8E50.vz;
    ApplyMatrixLV(&mtx, &axis, &axis);
    view.vx = D_800E3D70.vx - D_801D8E50.vx;
    view.vy = D_800E3D70.vy - D_801D8E50.vy;
    view.vz = D_800E3D70.vz - D_801D8E50.vz;
    VectorNormal(&view, &view);
    OuterProduct12(&dir, &view, &cross);
    OuterProduct12(&view, &cross, &delta);

    i = func_800C6EAC(&axis, &delta, &cross);
    length = cross.vx * dir.vx + cross.vy * dir.vy + cross.vz * dir.vz;
    if (length < 0) {
        i = -i;
    }
    func_800C6F88(i, &roll, &dir);
    MulMatrix2(&roll, &mtx);
    length = SquareRoot0(count);
    pos = D_801D8E50;
    pos.vx += (length * dir.vx) >> 12;
    pos.vy += (length * dir.vy) >> 12;
    pos.vz += (length * dir.vz) >> 12;
    i = length * ONE / 1046;
    if (arg0->unkC < 2) {
        i = i / 2 * arg0->unkC;
    }
    scale.vx = scale.vy = arg0->unk20;
    scale.vz = i;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801D778C;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 |
                  BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 3) {
        prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
        prim->depth = (arg0->unkC - 3) * (ONE / 6);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801D8E4C = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D8E4C);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1A += arg0->unk1A >> 4;
    if (arg0->unkC >= 2) {
        count = rand() % 5 + 3;
        for (i = 0; i < count; i++) {
            task = func_800B2A84(&D_801D8E38, func_801A0644);
            task->unkC = 0;
            task->unkE = rand() % 8 + 8;
            task->unk10 = pos;
            task->unk10.vx += rand() % 1000 - 500;
            task->unk10.vy = 0;
            task->unk10.vz += rand() % 900 - 400;
            task->unk10.pad = -(rand() % 20 + 10);
            task->unk1C = rand() % 1792 + 3072;
        }
    }
    arg0->unkC++;
    return (arg0->unkC > 9) * 2;
}

INCLUDE_ASM("asm/ovl/effect_307/nonmatchings/effect_307", func_801A0D3C);

INCLUDE_ASM("asm/ovl/effect_307/nonmatchings/effect_307", func_801A0EA8);

INCLUDE_ASM("asm/ovl/effect_307/nonmatchings/effect_307", func_801A1058);

static s32 func_801A16AC(D_801D6834_Node *arg0) {
    if (arg0->unkC == 0) {
        arg0->unkE = 0;
        func_800B2FF8(D_801D8E48->unk10000, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return arg0->unkE != 0 ? 2 : 0;
}

INCLUDE_ASM("asm/ovl/effect_307/nonmatchings/effect_307", func_801A1710);

INCLUDE_ASM("asm/ovl/effect_307/nonmatchings/effect_307", func_801A178C);

INCLUDE_ASM("asm/ovl/effect_307/nonmatchings/effect_307", func_801A2644);

static s32 func_801A2810(D_801D6834_Node *arg0) {
    s32 done;

    D_801D8E4C = (arg0->unkC & 1) ? D_801D8E48->unk0[1] : D_801D8E48->unk0[0];
    done = (func_800B2B68(&D_801D8E38) | func_801A2644()) == 0 ? 2 : 0;
    arg0->unkC++;
    return done;
}
