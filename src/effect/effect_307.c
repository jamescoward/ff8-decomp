/**
 * @file effect_307.c
 * @brief Ray-Bomb (Quistis)
 */
#include "common.h"
#include "effect.h"
#include "effect/effect_307.h"
#include "battle/bc_object12b.h"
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

#define D_801D8E68_UNK0_FLAG_1 0x1

#define D_801D8028_COUNT 100

#define D_801D7FF8_COUNT 2

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801D8E68_Struct;

// func_801A1058 copies a BattleEffectSlot's unkC to unk10 as one vector.
typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ SVECTOR unkC;
} func_801A1058_slot;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u8 pad2[2];
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
} D_801D95E8_Struct;

extern D_801D95E8_Struct D_801D95E8[];

extern BattleSpriteAnim D_801D4FB8;

extern BattleSpriteAnim D_801D5338;

extern s32 D_801D54E4[];

extern s32 D_801D70E4[];

extern u8 D_801D7CA4[];

extern u8 D_801D7E28[];

#define D_801D7F6C_COUNT 5

extern s32 D_801D7F6C[D_801D7F6C_COUNT];

extern s32 D_801D7F80[D_801D7F6C_COUNT];

extern s32 D_801D7F94[D_801D7F6C_COUNT];

extern s32 D_801D7FA8[D_801D7F6C_COUNT];

extern s32 *D_801D7FBC[];

#define D_801D7FC8_COUNT 2

extern SVECTOR D_801D7FC8[D_801D7FC8_COUNT];

extern SVECTOR D_801D7FD8[D_801D7FC8_COUNT];

extern SVECTOR D_801D8E58;

extern func_800B3B54_arg2 D_801A2A24;

extern EffectMesh D_801D9678;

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
    /** 0x22 */ s16 unk22;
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

s32 func_801A00F4(D_801D8E38_Node *arg0) {
    SVECTOR angle;
    MATRIX mtx;
    VECTOR scale;
    BattleEffectPrim *prim;

    angle.vx = arg0->unk1C;
    angle.vy = 0;
    angle.vz = arg0->unk20;
    RotMatrix(&angle, &mtx);
    mtx.t[0] = arg0->unk10.vx;
    mtx.t[1] = arg0->unk10.vy;
    mtx.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1A;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801D7FBC[arg0->unk18];
    prim->flags = 0;
    if (arg0->unkC >= arg0->unkE - 8) {
        prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
        prim->depth = (arg0->unkC - (arg0->unkE - 8)) * (ONE / 8);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK40 |
                       BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801D8E4C = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D8E4C);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk10.vy += arg0->unk10.pad;
    arg0->unk10.pad -= arg0->unk10.pad / 9;
    arg0->unk1C += arg0->unk1E;
    arg0->unk20 += arg0->unk22;
    arg0->unkC++;
    return (arg0->unkC >= arg0->unkE) * 2;
}

s32 func_801A02D8(D_801D8E38_Node *arg0) {
    SVECTOR angle;
    MATRIX mtx;
    VECTOR scale;
    BattleEffectPrim *prim;

    angle.vz = angle.vy = angle.vx = 0;
    RotMatrix(&angle, &mtx);
    mtx.t[0] = arg0->unk10.vx;
    mtx.t[1] = arg0->unk10.vy;
    mtx.t[2] = arg0->unk10.vz;
    scale.vx = arg0->unk1C;
    scale.vy = arg0->unk20;
    scale.vz = arg0->unk1C;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801D54E4;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 10) {
        prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
        prim->depth = (arg0->unkC - 10) * (ONE / 14);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801D8E4C = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D8E4C);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk20 += arg0->unk22;
    arg0->unk22 -= arg0->unk22 >> 1;
    arg0->unkC++;
    return (arg0->unkC > 23) * 2;
}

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

s32 func_801A0D3C(D_801D8E38_Node *arg0) {
    SVECTOR unused0; // these five are never used, but the stack frame only matches with them
    MATRIX unused1;
    MATRIX unused2;
    VECTOR unused3;
    VECTOR unused4;
    BattleEffectPrim *prim;

    func_800C96E4(&D_801D8E50, arg0->unk1C, -arg0->unk10.pad);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801D70E4;
    prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
    prim->flags = 0;
    if (arg0->unkC < 16) {
        prim->depth = ONE - arg0->unkC * (ONE / 16);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    } else if (arg0->unkC >= 22) {
        prim->depth = (arg0->unkC - 22) * (ONE / 6);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801D8E4C = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D8E4C);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 10) {
        arg0->unk1C -= arg0->unk1E;
        arg0->unk1E += arg0->unk1E >> 5;
    }
    arg0->unkC++;
    return (arg0->unkC > 27) * 2;
}

s32 func_801A0EA8(D_801D8E38_Node *arg0) {
    MATRIX unused[4]; // never used, but the stack frame only matches with it
    BattleSpritePrim *prim;
    void **head;

    if (arg0->unkE > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unkE--;
        return 0;
    }
    func_800C96E4(&D_801D8E50, arg0->unk1C, -(arg0->unk10.pad >> 1));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801D4FB8;
    prim->frame = arg0->unk20;
    prim->angle = arg0->unk18;
    prim->flags = BATTLE_SPRITE_FLAG_ROTATE;
    if (arg0->unkC < 8) {
        prim->colour.r = prim->colour.g = prim->colour.b = arg0->unkC * 16;
        prim->flags |= BATTLE_SPRITE_FLAG_COLOUR;
    } else if (arg0->unkC >= 14) {
        prim->colour.r = prim->colour.g = prim->colour.b = 128 - (arg0->unkC - 14) * 16;
        prim->flags |= BATTLE_SPRITE_FLAG_COLOUR;
    }
    head = &D_801D8E4C;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    // The animation is over once the next frame's offset has its top bit set.
    if ((s16)prim->nextOffset < 0) {
        arg0->unk20 = 0;
    } else {
        arg0->unk20++;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unkC++;
    return (arg0->unkC > 21) * 2;
}

s32 func_801A1058(D_801D8E38_Node *arg0) {
    SVECTOR offset;
    MATRIX mtx;
    D_801D8E68_Struct *entry;
    s32 index;
    s32 height;
    s32 angle;
    s32 speed;
    s32 i;
    s32 j;

    index = arg0->unkE;
    if (arg0->unkC == 0) {
        func_800C6DEC(&D_800EF2D0[index], &arg0->unk10);
        D_801D95E8[index].unk0 = D_800EF2D0[index].flags & (BATTLE_SLOT_FLAG_UNK20 | BATTLE_SLOT_FLAG_UNK1000);
        D_801D95E8[index].unkC = D_800EF2D0[index].pos;
        D_801D95E8[index].unk4 = ((func_801A1058_slot *)&D_800EF2D0[index])->unkC;
    }
    if (arg0->unkC < 25) {
        D_800EF2D0[index].flags |= BATTLE_SLOT_FLAG_UNK20 | BATTLE_SLOT_FLAG_UNK1000;
        height = (rsin(arg0->unkC * 2048 / 24) * arg0->unk20) >> 12;
        D_800EF2D0[index].unkC = arg0->unk18 * arg0->unkC / 24;
        D_800EF2D0[index].facing = arg0->unkC * 8192 / 24;
        offset.vx = arg0->unk10.vx - D_801D95E8[index].unkC.vx;
        offset.vy = arg0->unk10.vy - D_801D95E8[index].unkC.vy;
        offset.vz = arg0->unk10.vz - D_801D95E8[index].unkC.vz;
        RotMatrixYXZ((SVECTOR *)&D_800EF2D0[index].unkC, &mtx);
        ApplyMatrixSV(&mtx, &offset, &offset);
        D_800EF2D0[index].pos.vx = arg0->unk10.vx - offset.vx;
        D_800EF2D0[index].pos.vy = arg0->unk10.vy - offset.vy + height;
        D_800EF2D0[index].pos.vz = arg0->unk10.vz - offset.vz;
    } else if (arg0->unkC < 33) {
        D_800EF2D0[index].flags |= BATTLE_SLOT_FLAG_UNK20 | BATTLE_SLOT_FLAG_UNK1000;
        height = (rsin((arg0->unkC - 24) * 256) * (arg0->unk20 >> 3)) >> 12;
        D_800EF2D0[index].pos.vy = height;
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 24) {
        for (i = 0; i < 16; i++) {
            for (j = 0; j < D_801D8E68_COUNT; j++) {
                if (D_801D8E68[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801D8E68_COUNT) {
                break;
            }
            entry = &D_801D8E68[j];
            entry->unk0 = D_801D8E68_UNK0_FLAG_1;
            entry->unk4 = 0;
            entry->unk6 = rand() % 1024 + 2560;
            entry->unk8.vx = arg0->unk10.vx;
            entry->unk8.vy = 0;
            entry->unk8.vz = arg0->unk10.vz;
            angle = rand() % ONE;
            speed = rand() % 90 + 120;
            entry->unk10.vx = (speed * rcos(angle)) >> 12;
            entry->unk10.vy = 0;
            entry->unk10.vz = (speed * rsin(angle)) >> 12;
        }
    }
    if (arg0->unkC == 31) {
        for (i = 0; i < 12; i++) {
            for (j = 0; j < D_801D8E68_COUNT; j++) {
                if (D_801D8E68[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801D8E68_COUNT) {
                break;
            }
            entry = &D_801D8E68[j];
            entry->unk0 = D_801D8E68_UNK0_FLAG_1;
            entry->unk4 = 0;
            entry->unk6 = rand() % 768 + 2048;
            entry->unk8.vx = arg0->unk10.vx;
            entry->unk8.vy = 0;
            entry->unk8.vz = arg0->unk10.vz;
            angle = rand() % ONE;
            speed = rand() % 60 + 100;
            entry->unk10.vx = (speed * rcos(angle)) >> 12;
            entry->unk10.vy = 0;
            entry->unk10.vz = (speed * rsin(angle)) >> 12;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 32) {
        return 0;
    }
    D_800EF2D0[index].flags &= ~(BATTLE_SLOT_FLAG_UNK20 | BATTLE_SLOT_FLAG_UNK1000);
    D_800EF2D0[index].flags |= D_801D95E8[index].unk0;
    D_800EF2D0[index].pos = D_801D95E8[index].unkC;
    ((func_801A1058_slot *)&D_800EF2D0[index])->unkC = D_801D95E8[index].unk4;
    func_800BFE1C(&D_801D7FE8->anims->parts[arg0->unk1A]);
    return 2;
}

static s32 func_801A16AC(D_801D6834_Node *arg0) {
    if (arg0->unkC == 0) {
        arg0->unkE = 0;
        func_800B2FF8(D_801D8E48->unk10000, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return arg0->unkE != 0 ? 2 : 0;
}

static void func_801A1710(struct EffectAttachment *arg0, s32 arg1, MATRIX *arg2) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    EffectJoint *joint;

    if (arg1 >= EFFECT_SKELETON_UNK_F0) {
        arg1 = skeleton->unk004[arg1 - EFFECT_SKELETON_UNK_F0];
    }
    joint = &joints[arg1];
    *arg2 = joint->mtx;
}

s32 func_801A178C(D_801D8E38_Node *arg0) {
    SVECTOR vec;
    SVECTOR dir;
    MATRIX mtx;
    D_801D8E38_Node *task;
    D_801D6834_Node *loader;
    D_801D8E68_Struct *entry;
    s32 i;
    // The match needs j for the free entry, the count, the width and the slot, and k for the speed and the inner loops.
    s32 j;
    s32 k;
    s32 n;

    func_801A1710(&D_800EF2D0[D_801D7FF0].unk060, EFFECT_SKELETON_UNK_F0, &mtx);
    CompMatrix(&D_800EF2D0[D_801D7FF0].mtx, &mtx, &mtx);
    D_801D8E50.vx = mtx.t[0];
    D_801D8E50.vy = mtx.t[1];
    D_801D8E50.vz = mtx.t[2];
    vec.vx = 3500;
    vec.vy = 0;
    vec.vz = -1000;
    ApplyMatrixSV(&mtx, &vec, &vec);
    D_801D8E50.vx = vec.vx + mtx.t[0];
    D_801D8E50.vy = vec.vy + mtx.t[1];
    D_801D8E50.vz = vec.vz + mtx.t[2];
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 1) {
        func_800B3B54(&D_800EF2D0[D_801D7FF0], &D_801D9678, &D_801A2A24);
        func_800C2AB0(&D_800EF2D0[D_801D7FF0], 3);
    }
    if (arg0->unkC == 15) {
        D_800EF2D0[D_801D7FF0].flags |= BATTLE_SLOT_FLAG_UNK08;
    }
    if (arg0->unkC == 32) {
        D_800EF2D0[D_801D7FF0].flags &= ~BATTLE_SLOT_FLAG_UNK08;
    }
    if (arg0->unkC == 0) {
        func_800B37E0(D_801D7FE8->unk002, &D_801D8E58);
        arg0->unk10.pad = (D_800EF2D0[D_801D7FF0].unk026 * 475) >> 10;
    }
    if (arg0->unkC == 12) {
        for (i = 0; i < 2; i++) {
            task = func_800B2A84(&D_801D8E38, func_801A0EA8);
            task->unkC = 0;
            task->unkE = i + rand() % 6;
            task->unk10.pad = arg0->unk10.pad;
            task->unk18 = rand() % 800 + 400;
            task->unk1C = 2560;
            task->unk1E = 64;
            task->unk20 = 0;
        }
    }
    if (arg0->unkC >= 12 && arg0->unkC < 30) {
        for (i = 0; i < D_801D7FC8_COUNT; i++) {
            for (n = 0; n < 2; n++) {
                for (j = 0; j < D_801D8E68_COUNT; j++) {
                    if (D_801D8E68[j].unk0 == 0) {
                        break;
                    }
                }
                if (j >= D_801D8E68_COUNT) {
                    break;
                }
                entry = &D_801D8E68[j];
                entry->unk0 = D_801D8E68_UNK0_FLAG_1;
                entry->unk4 = 0;
                entry->unk6 = rand() % 768 + 512;
                vec = D_801D7FC8[i];
                ApplyMatrixSV(&D_800EF2D0[D_801D7FF0].mtx, &vec, &vec);
                entry->unk8 = D_801D8E50;
                entry->unk8.vx += vec.vx;
                entry->unk8.vy += vec.vy;
                entry->unk8.vz += vec.vz;
                dir = D_801D7FD8[i];
                ApplyMatrixSV(&D_800EF2D0[D_801D7FF0].mtx, &dir, &dir);
                VectorNormalSS(&dir, &dir);
                k = rand() % 100 + 60;
                entry->unk10.vx = (k * dir.vx) >> 12;
                entry->unk10.vy = (k * dir.vy) >> 12;
                entry->unk10.vz = (k * dir.vz) >> 12;
            }
        }
    }
    if (arg0->unkC == 27) {
        task = func_800B2A84(&D_801D8E38, func_801A0D3C);
        task->unkC = 0;
        task->unk10.pad = arg0->unk10.pad;
        task->unk1C = 0x3333;
        task->unk1E = 1008;
    }
    if (arg0->unkC == 37) {
        task = func_800B2A84(&D_801D8E38, func_801A0724);
        task->unkC = 0;
        dir.vy = 0;
        vec.vx = 0;
        vec.vy = -1024;
        vec.vz = 0;
        dir.vx = D_801D8E58.vx - D_801D8E50.vx;
        dir.vz = D_801D8E58.vz - D_801D8E50.vz;
        RotMatrix(&vec, &mtx);
        ApplyMatrixSV(&mtx, &dir, &task->unk10);
        task->unk10.vx += D_801D8E50.vx;
        task->unk10.vy = D_801D8E58.vy;
        task->unk10.vz += D_801D8E50.vz;
        task->unk18 = 70;
        task->unk1A = 160;
        task->unk20 = 2048;
    }
    if (arg0->unkC >= 62 && arg0->unkC < 68) {
        for (i = 0; i < D_801D7F6C_COUNT; i++) {
            j = rand() % 2 + 1;
            for (k = 0; k < j; k++) {
                task = func_800B2A84(&D_801D8E38, func_801A047C);
                task->unkC = 0;
                task->unkE = j + rand() % 8;
                task->unk10 = D_801D8E58;
                task->unk10.vx += D_801D7F6C[i] + (rand() % 800 - 400);
                task->unk10.vy = 0;
                task->unk10.vz += D_801D7F94[i] + (rand() % 800 - 300);
                task->unk18 = rand() % 4096;
                task->unk1C = rand() % 3584 + 2048;
                task->unk20 = rand() % 4 + 4;
            }
        }
    }
    if (arg0->unkC == 84) {
        j = 14628;
        task = func_800B2A84(&D_801D8E38, func_801A02D8);
        task->unkC = 0;
        task->unk10 = D_801D8E58;
        task->unk1C = j;
        task->unk20 = 0;
        task->unk22 = j / 2;
    }
    if (arg0->unkC >= 84 && arg0->unkC < 88) {
        for (i = 0; i < D_801D7F6C_COUNT; i++) {
            j = rand() % 2 + 2;
            for (k = 0; k < j; k++) {
                task = func_800B2A84(&D_801D8E38, func_801A00F4);
                task->unkC = 0;
                task->unkE = k + 11 + rand() % 8;
                task->unk10 = D_801D8E58;
                task->unk10.vx += D_801D7F80[i] + (rand() % 3600 - 1800);
                task->unk10.vy = -(rand() % 60);
                task->unk10.vz += D_801D7FA8[i] + (rand() % 3600 - 1800);
                task->unk10.pad = -(rand() % 500 + 30);
                task->unk18 = rand() % 2;
                task->unk1A = rand() % 1280 + 256;
                task->unk1C = j * 400;
                task->unk1E = task->unk10.pad;
                task->unk20 = rand() % 100 + 40;
                task->unk22 = task->unk20 >> 2;
            }
        }
    }
    if (arg0->unkC == 62) {
        loader = func_800B2A84(&D_801D8018, func_801A16AC);
        loader->unkC = 0;
    }
    if (arg0->unkC == 85) {
        for (i = 0; i < D_801D7FE8->anims->unk010; i++) {
            j = D_801D7FE8->anims->parts[i].half[0].unk0;
            task = func_800B2A84(&D_801D8E38, func_801A1058);
            task->unkC = 0;
            task->unkE = j;
            task->unk18 = (rand() % 3 + 1) << 12;
            task->unk1A = i;
            task->unk20 = -(rand() % 9000 + 3500);
        }
    }
    if (arg0->unkC < 9) {
        func_800C6DB4(arg0->unkC * 256, 0);
    } else if (arg0->unkC >= 127) {
        func_800C6DB4(2048 - (arg0->unkC - 127) * 256, 0);
    }
    if (arg0->unkC == 10) {
        func_800C4784(D_801D7CA4, 0, &D_801D8E50);
    }
    if (arg0->unkC == 81) {
        func_800C4784(D_801D7E28, 256, &D_801D8E58);
    }
    arg0->unkC++;
    if (arg0->unkC < 136) {
        return 0;
    }
    func_800C6DB4(0, 0);
    return 2;
}

s32 func_801A2644(void) {
    BattleSpritePrim *prim;
    s32 count;
    s32 i;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801D5338;
    prim->flags = 0;
    count = 0;
    for (i = 0; i < D_801D8E68_COUNT; i++) {
        if (D_801D8E68[i].unk0 & D_801D8E68_UNK0_FLAG_1) {
            if (D_801D8E68[i].unk4 != 0) {
                prim->frame = D_801D8E68[i].unk4;
                func_800C96E4(&D_801D8E68[i].unk8, D_801D8E68[i].unk6, -(D_801D8E68[i].unk6 >> 3));
                D_801D8E4C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D8E4C);
            } else {
                prim->nextOffset = 0;
            }
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D8E68[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801D8E68[i].unk0 = 0;
                } else {
                    count++;
                    D_801D8E68[i].unk6 += D_801D8E68[i].unk6 >> 5;
                    D_801D8E68[i].unk8.vx += D_801D8E68[i].unk10.vx;
                    D_801D8E68[i].unk8.vy += D_801D8E68[i].unk10.vy;
                    D_801D8E68[i].unk8.vz += D_801D8E68[i].unk10.vz;
                    D_801D8E68[i].unk10.vx -= D_801D8E68[i].unk10.vx >> 3;
                    D_801D8E68[i].unk10.vy -= D_801D8E68[i].unk10.vy >> 3;
                    D_801D8E68[i].unk10.vz -= D_801D8E68[i].unk10.vz >> 3;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    return count;
}

static s32 func_801A2810(D_801D6834_Node *arg0) {
    s32 done;

    D_801D8E4C = (arg0->unkC & 1) ? D_801D8E48->unk0[1] : D_801D8E48->unk0[0];
    done = (func_800B2B68(&D_801D8E38) | func_801A2644()) == 0 ? 2 : 0;
    arg0->unkC++;
    return done;
}
