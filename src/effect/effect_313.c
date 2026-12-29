#include "common.h"
#include "effect.h"
#include "effect/effect_313.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object14.h"
#include "battle/bc_object16.h"
#include "psxsdk/libc.h"

typedef struct {
    /** 0x00000 */ u8 unk0[2][0x8000];
    /** 0x10000 */ u8 unk10000[1]; // the real length isn't known
} D_801D7664_Struct;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801D6834_Node;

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
} D_801D7654_Node;

#define D_801D6814_COUNT 2
#define D_801D6844_COUNT 100
#define D_801D7684_COUNT 80
#define D_801D6778_COUNT 5
#define D_801D67D4_COUNT 3
#define D_801D7E04_COUNT 3
#define D_801D7684_UNK0_FLAG_1 0x1

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801D7684_Struct;

// func_801A1060 copies a BattleEffectSlot's unkC to unk10 as one vector.
typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ SVECTOR unkC;
} func_801A1060_slot;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u8 pad2[2];
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
} D_801D7E04_Struct;

extern BattleSpriteAnim D_801D32EC;
extern BattleSpriteAnim D_801D3498;
extern BattleSpriteAnim D_801D34C0;
extern BattleSpriteAnim D_801D366C;
extern s32 D_801D3818[];
extern s32 D_801D5418[];
extern s32 D_801D5AC0[];
extern u8 D_801D64C8[];
extern s32 D_801D6778[D_801D6778_COUNT];
extern s32 D_801D678C[D_801D6778_COUNT];
extern s32 D_801D67A0[D_801D6778_COUNT];
extern s32 D_801D67B4[D_801D6778_COUNT];
extern s32 *D_801D67C8[];
extern SVECTOR D_801D67D4[D_801D67D4_COUNT];
extern SVECTOR D_801D67EC[D_801D67D4_COUNT];
extern SVECTOR D_801D766C;
extern SVECTOR D_801D7674;
extern D_801D7664_Struct *D_801D7664;
extern void *D_801D7668;
extern EffectAnimSet *D_801D6804;
extern s32 D_801D680C;
extern D_801D6834_Node D_801D6814[];
extern func_800B2A84_List D_801D6834;
extern D_801D7654_Node D_801D6844[];
extern func_800B2A84_List D_801D7654;
extern u8 D_801A2770[];
extern D_801D7664_Struct D_801A28CC;
extern D_801D7684_Struct D_801D7684[];
extern D_801D7E04_Struct D_801D7E04[D_801D7E04_COUNT];

s32 func_801A00F4(D_801D7654_Node *arg0);
s32 func_801A02D8(D_801D7654_Node *arg0);
s32 func_801A047C(D_801D7654_Node *arg0);
s32 func_801A0724(D_801D7654_Node *arg0);
s32 func_801A0D3C(D_801D7654_Node *arg0);
s32 func_801A0EB0(D_801D7654_Node *arg0);
s32 func_801A1060(D_801D7654_Node *arg0);
s32 func_801A1794(D_801D7654_Node *arg0);
s32 func_801A2548(void);

static s32 func_801A0644(D_801D7654_Node *arg0);
static s32 func_801A1730(D_801D6834_Node *arg0);
static s32 func_801A26F0(D_801D6834_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801D6834_Node *node0;
    D_801D7654_Node *node1;
    s32 i;

    D_801D7664 = &D_801A28CC;
    D_801D6804 = arg0;
    D_801D680C = arg0->slot;
    func_800B2A00(&D_801D6834, D_801D6814, sizeof(D_801D6834_Node), D_801D6814_COUNT);
    node0 = func_800B2A84(&D_801D6834, func_801A26F0);
    node0->unkC = 0;
    func_800B2A00(&D_801D7654, D_801D6844, sizeof(D_801D7654_Node), D_801D6844_COUNT);
    node1 = func_800B2A84(&D_801D7654, func_801A1794);
    node1->unkC = 0;
    func_800C3BE0(D_801A2770);
    func_800BB084(&D_801A28CC);
    for (i = 0; i < D_801D7684_COUNT; i++) {
        D_801D7684[i].unk0 = 0;
    }
    return &D_801D6834;
}

s32 func_801A00F4(D_801D7654_Node *arg0) {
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
    prim->dispatch = D_801D67C8[arg0->unk18];
    prim->flags = 0;
    if (arg0->unkC >= arg0->unkE - 8) {
        prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
        prim->depth = (arg0->unkC - (arg0->unkE - 8)) * (ONE / 8);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK40 |
                       BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801D7668 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D7668);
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

s32 func_801A02D8(D_801D7654_Node *arg0) {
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
    prim->dispatch = D_801D3818;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 10) {
        prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
        prim->depth = (arg0->unkC - 10) * (ONE / 14);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801D7668 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D7668);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk20 += arg0->unk22;
    arg0->unk22 -= arg0->unk22 >> 1;
    arg0->unkC++;
    return (arg0->unkC > 23) * 2;
}

s32 func_801A047C(D_801D7654_Node *arg0) {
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
        prim->anim = &D_801D3498;
        prim->frame = 0;
        prim->colour.r = prim->colour.g = prim->colour.b = 128 - 128 / arg0->unk20 * arg0->unkC;
        prim->flags = BATTLE_SPRITE_FLAG_COLOUR | BATTLE_SPRITE_FLAG_UV_INSET;
        head = &D_801D7668;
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

static s32 func_801A0644(D_801D7654_Node *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unk10, arg0->unk1C, -(arg0->unk1C >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801D7668;
    prim->anim = &D_801D34C0;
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

s32 func_801A0724(D_801D7654_Node *arg0) {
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
    D_801D7654_Node *task;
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
    delta.vx = arg0->unk10.vx - D_801D766C.vx;
    delta.vy = arg0->unk10.vy - D_801D766C.vy;
    delta.vz = arg0->unk10.vz - D_801D766C.vz;
    count = VectorNormal(&delta, &dir);
    ApplyMatrixLV(&mtx, &dir, &dir);
    func_800C6F88(func_800C6EAC(&axis, &dir, &cross), &mtx, &cross);
    axis.vx = 0;
    axis.vy = -ONE;
    axis.vz = 0;
    mtx.t[0] = D_801D766C.vx;
    mtx.t[1] = D_801D766C.vy;
    mtx.t[2] = D_801D766C.vz;
    ApplyMatrixLV(&mtx, &axis, &axis);
    view.vx = D_800E3D70.vx - D_801D766C.vx;
    view.vy = D_800E3D70.vy - D_801D766C.vy;
    view.vz = D_800E3D70.vz - D_801D766C.vz;
    VectorNormal(&view, &view);
    OuterProduct12(&dir, &view, &cross);
    OuterProduct12(&view, &cross, &delta);
    // The match needs one local for the angle, the length's scale and the loop below.
    i = func_800C6EAC(&axis, &delta, &cross);
    length = cross.vx * dir.vx + cross.vy * dir.vy + cross.vz * dir.vz;
    if (length < 0) {
        i = -i;
    }
    func_800C6F88(i, &roll, &dir);
    MulMatrix2(&roll, &mtx);
    length = SquareRoot0(count);
    pos = D_801D766C;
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
    prim->dispatch = D_801D5AC0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 |
                  BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 3) {
        prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
        prim->depth = (arg0->unkC - 3) * (ONE / 6);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801D7668 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D7668);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1A += arg0->unk1A >> 4;
    if (arg0->unkC >= 2) {
        count = rand() % 5 + 3;
        for (i = 0; i < count; i++) {
            task = func_800B2A84(&D_801D7654, func_801A0644);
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

s32 func_801A0D3C(D_801D7654_Node *arg0) {
    SVECTOR unused0; // these five are never used, but the stack frame only matches with them
    MATRIX unused1;
    MATRIX unused2;
    VECTOR unused3;
    VECTOR unused4;
    BattleEffectPrim *prim;

    func_800C96E4(&D_801D766C, arg0->unk1C, -(arg0->unk1C >> 3));
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801D5418;
    prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
    prim->flags = 0;
    if (arg0->unkC < 16) {
        prim->depth = ONE - arg0->unkC * (ONE / 16);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    } else if (arg0->unkC >= 30) {
        prim->depth = (arg0->unkC - 30) * (ONE / 6);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801D7668 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D7668);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 18) {
        arg0->unk1C -= arg0->unk1E;
        arg0->unk1E += arg0->unk1E >> 5;
    }
    arg0->unkC++;
    return (arg0->unkC > 35) * 2;
}

s32 func_801A0EB0(D_801D7654_Node *arg0) {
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
    func_800C96E4(&D_801D766C, arg0->unk1C, -(arg0->unk1C >> 4));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801D32EC;
    prim->frame = arg0->unk20;
    prim->angle = arg0->unk18;
    prim->flags = BATTLE_SPRITE_FLAG_ROTATE;
    if (arg0->unkC < 8) {
        prim->colour.r = prim->colour.g = prim->colour.b = arg0->unkC * 16;
        prim->flags |= BATTLE_SPRITE_FLAG_COLOUR;
    } else if (arg0->unkC >= 22) {
        prim->colour.r = prim->colour.g = prim->colour.b = 128 - (arg0->unkC - 22) * 16;
        prim->flags |= BATTLE_SPRITE_FLAG_COLOUR;
    }
    head = &D_801D7668;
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
    return (arg0->unkC > 29) * 2;
}

s32 func_801A1060(D_801D7654_Node *arg0) {
    SVECTOR offset;
    MATRIX mtx;
    D_801D7684_Struct *entry;
    s32 index;
    s32 height;
    s32 angle;
    s32 speed;
    s32 i;
    s32 j;

    index = arg0->unkE;
    if (arg0->unkC == 0) {
        func_800C6DEC(&D_800EF2D0[index], &arg0->unk10);
        D_801D7E04[index].unk0 = D_800EF2D0[index].flags & (BATTLE_SLOT_FLAG_UNK20 | BATTLE_SLOT_FLAG_UNK1000);
        D_801D7E04[index].unkC = D_800EF2D0[index].pos;
        D_801D7E04[index].unk4 = ((func_801A1060_slot *)&D_800EF2D0[index])->unkC;
    }
    if (arg0->unkC < 25) {
        D_800EF2D0[index].flags |= BATTLE_SLOT_FLAG_UNK20 | BATTLE_SLOT_FLAG_UNK1000;
        height = (rsin(arg0->unkC * 2048 / 24) * arg0->unk20) >> 12;
        D_800EF2D0[index].unkC = arg0->unk18 * arg0->unkC / 24;
        D_800EF2D0[index].facing = arg0->unkC * 8192 / 24;
        offset.vx = arg0->unk10.vx - D_801D7E04[index].unkC.vx;
        offset.vy = arg0->unk10.vy - D_801D7E04[index].unkC.vy;
        offset.vz = arg0->unk10.vz - D_801D7E04[index].unkC.vz;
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
            for (j = 0; j < D_801D7684_COUNT; j++) {
                if (D_801D7684[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801D7684_COUNT) {
                break;
            }
            entry = &D_801D7684[j];
            entry->unk0 = D_801D7684_UNK0_FLAG_1;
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
        if (arg0->unk1A >= 0) {
            func_800C2AB0(&D_800EF2D0[index], 6);
        }
    }
    if (arg0->unkC == 31) {
        for (i = 0; i < 12; i++) {
            for (j = 0; j < D_801D7684_COUNT; j++) {
                if (D_801D7684[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801D7684_COUNT) {
                break;
            }
            entry = &D_801D7684[j];
            entry->unk0 = D_801D7684_UNK0_FLAG_1;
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
    if (arg0->unk1A >= 0 && D_800EF2D0[index].unk074->unk0 == 6) {
        return 0;
    }
    D_800EF2D0[index].flags &= ~(BATTLE_SLOT_FLAG_UNK20 | BATTLE_SLOT_FLAG_UNK1000);
    D_800EF2D0[index].flags |= D_801D7E04[index].unk0;
    D_800EF2D0[index].pos = D_801D7E04[index].unkC;
    ((func_801A1060_slot *)&D_800EF2D0[index])->unkC = D_801D7E04[index].unk4;
    if (arg0->unk1A >= 0) {
        func_800BFE1C(&D_801D6804->anims->parts[arg0->unk1A]);
    }
    return 2;
}

static s32 func_801A1730(D_801D6834_Node *arg0) {
    if (arg0->unkC == 0) {
        arg0->unkE = 0;
        func_800B2FF8(D_801D7664->unk10000, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return arg0->unkE != 0 ? 2 : 0;
}

s32 func_801A1794(D_801D7654_Node *arg0) {
    SVECTOR vec;
    SVECTOR dir;
    MATRIX mtx;
    D_801D7654_Node *task;
    D_801D6834_Node *loader;
    D_801D7684_Struct *entry;
    s32 hit;
    s32 i;
    // The match needs j for the free entry, the count, the width and the target, and k for the speed, the inner loops and the slot.
    s32 j;
    s32 k;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_800B3960(&D_800EF2D0[D_801D680C], 0xF0, 0x1000, &D_801D766C);
        vec.vx = 0;
        vec.vy = 200;
        vec.vz = 50;
        ApplyMatrixSV(&D_800EF2D0[D_801D680C].mtx, &vec, &vec);
        D_801D766C.vx += vec.vx;
        D_801D766C.vy += vec.vy;
        D_801D766C.vz += vec.vz;
        func_800B37E0(D_801D6804->unk002, &D_801D7674);
    }
    if (arg0->unkC == 26) {
        for (i = 0; i < 2; i++) {
            task = func_800B2A84(&D_801D7654, func_801A0EB0);
            task->unkC = 0;
            task->unkE = i + rand() % 6;
            task->unk18 = rand() % 800 + 400;
            task->unk1C = 3072;
            task->unk1E = 76;
            task->unk20 = 0;
        }
    }
    if (arg0->unkC >= 26 && arg0->unkC < 56) {
        for (i = 0; i < D_801D67D4_COUNT; i++) {
            for (j = 0; j < D_801D7684_COUNT; j++) {
                if (D_801D7684[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801D7684_COUNT) {
                break;
            }
            entry = &D_801D7684[j];
            entry->unk0 = D_801D7684_UNK0_FLAG_1;
            entry->unk4 = 0;
            entry->unk6 = rand() % 1280 + 2304;
            vec = D_801D67D4[i];
            ApplyMatrixSV(&D_800EF2D0[D_801D680C].mtx, &vec, &vec);
            entry->unk8 = D_801D766C;
            entry->unk8.vx += vec.vx;
            entry->unk8.vy += vec.vy;
            entry->unk8.vz += vec.vz;
            dir = D_801D67EC[i];
            ApplyMatrixSV(&D_800EF2D0[D_801D680C].mtx, &dir, &dir);
            VectorNormalSS(&dir, &dir);
            k = rand() % 110 + 90;
            entry->unk10.vx = (k * dir.vx) >> 12;
            entry->unk10.vy = (k * dir.vy) >> 12;
            entry->unk10.vz = (k * dir.vz) >> 12;
        }
    }
    if (arg0->unkC == 56) {
        task = func_800B2A84(&D_801D7654, func_801A0D3C);
        task->unkC = 0;
        task->unk1C = 0x3333;
        task->unk1E = 468;
    }
    if (arg0->unkC == 74) {
        task = func_800B2A84(&D_801D7654, func_801A0724);
        task->unkC = 0;
        dir.vy = 0;
        vec.vx = 0;
        vec.vy = -1024;
        vec.vz = 0;
        dir.vx = D_801D7674.vx - D_801D766C.vx;
        dir.vz = D_801D7674.vz - D_801D766C.vz;
        RotMatrix(&vec, &mtx);
        ApplyMatrixSV(&mtx, &dir, &task->unk10);
        task->unk10.vx += D_801D766C.vx;
        task->unk10.vy = D_801D7674.vy;
        task->unk10.vz += D_801D766C.vz;
        task->unk18 = 70;
        task->unk1A = 160;
        task->unk20 = 4096;
        task = func_800B2A84(&D_801D7654, func_801A0724);
        task->unkC = 0;
        dir.vy = 0;
        vec.vx = 0;
        vec.vy = 1024;
        vec.vz = 0;
        dir.vx = D_801D7674.vx - D_801D766C.vx;
        dir.vz = D_801D7674.vz - D_801D766C.vz;
        RotMatrix(&vec, &mtx);
        ApplyMatrixSV(&mtx, &dir, &task->unk10);
        task->unk10.vx += D_801D766C.vx;
        task->unk10.vy = D_801D7674.vy;
        task->unk10.vz += D_801D766C.vz;
        task->unk18 = -70;
        task->unk1A = -160;
        task->unk20 = 4096;
    }
    if (arg0->unkC >= 99 && arg0->unkC < 105) {
        for (i = 0; i < D_801D6778_COUNT; i++) {
            j = rand() % 2 + 1;
            for (k = 0; k < j; k++) {
                task = func_800B2A84(&D_801D7654, func_801A047C);
                task->unkC = 0;
                task->unkE = j + rand() % 8;
                task->unk10 = D_801D7674;
                task->unk10.vx += D_801D6778[i] + (rand() % 800 - 400);
                task->unk10.vy = 0;
                task->unk10.vz += D_801D67A0[i] + (rand() % 800 - 300);
                task->unk18 = rand() % 4096;
                task->unk1C = rand() % 3584 + 2048;
                task->unk20 = rand() % 4 + 4;
            }
        }
    }
    if (arg0->unkC == 121) {
        j = 14628;
        task = func_800B2A84(&D_801D7654, func_801A02D8);
        task->unkC = 0;
        task->unk10 = D_801D7674;
        task->unk1C = j;
        task->unk20 = 0;
        task->unk22 = j / 3;
    }
    if (arg0->unkC >= 121 && arg0->unkC < 125) {
        for (i = 0; i < D_801D6778_COUNT; i++) {
            j = rand() % 2 + 2;
            for (k = 0; k < j; k++) {
                task = func_800B2A84(&D_801D7654, func_801A00F4);
                task->unkC = 0;
                task->unkE = k + 11 + rand() % 8;
                task->unk10 = D_801D7674;
                task->unk10.vx += D_801D678C[i] + (rand() % 3600 - 1800);
                task->unk10.vy = -(rand() % 60);
                task->unk10.vz += D_801D67B4[i] + (rand() % 3600 - 1800);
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
    if (arg0->unkC == 99) {
        loader = func_800B2A84(&D_801D6834, func_801A1730);
        loader->unkC = 0;
    }
    if (arg0->unkC == 122) {
        for (i = 0; i < D_801D7E04_COUNT; i++) {
            if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
                task = func_800B2A84(&D_801D7654, func_801A1060);
                task->unkC = 0;
                task->unkE = i;
                task->unk18 = (rand() % 3 + 1) << 12;
                task->unk20 = -(rand() % 1000 + 2500);
                hit = -1;
                for (j = 0; j < D_801D6804->anims->unk010; j++) {
                    k = D_801D6804->anims->parts[j].half[0].unk0;
                    if (i == k) {
                        hit = j;
                        break;
                    }
                }
                task->unk1A = hit;
                if (hit < 0) {
                    task->unk20 >>= 1;
                }
            }
        }
    }
    if (arg0->unkC < 17) {
        func_800C6DB4(arg0->unkC * 128, 0);
    } else if (arg0->unkC >= 182) {
        func_800C6DB4(2048 - (arg0->unkC - 182) * 256, 0);
    }
    if (arg0->unkC == 10) {
        func_800C4764(D_801D64C8, 0, 128);
    }
    arg0->unkC++;
    if (arg0->unkC < 191) {
        return 0;
    }
    func_800C6DB4(0, 0);
    return 2;
}

s32 func_801A2548(void) {
    BattleSpritePrim *prim;
    s32 count;
    s32 i;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801D366C;
    prim->flags = 0;
    count = 0;
    for (i = 0; i < D_801D7684_COUNT; i++) {
        if (D_801D7684[i].unk0 & D_801D7684_UNK0_FLAG_1) {
            prim->frame = D_801D7684[i].unk4;
            func_800C96E4(&D_801D7684[i].unk8, D_801D7684[i].unk6, -(D_801D7684[i].unk6 >> 4));
            D_801D7668 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D7668);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D7684[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801D7684[i].unk0 = 0;
                } else {
                    count++;
                    D_801D7684[i].unk8.vx += D_801D7684[i].unk10.vx;
                    D_801D7684[i].unk8.vy += D_801D7684[i].unk10.vy;
                    D_801D7684[i].unk8.vz += D_801D7684[i].unk10.vz;
                    D_801D7684[i].unk10.vx -= D_801D7684[i].unk10.vx >> 4;
                    D_801D7684[i].unk10.vy -= D_801D7684[i].unk10.vy >> 4;
                    D_801D7684[i].unk10.vz -= D_801D7684[i].unk10.vz >> 4;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    return count;
}

static s32 func_801A26F0(D_801D6834_Node *arg0) {
    s32 done;

    D_801D7668 = (arg0->unkC & 1) ? D_801D7664->unk0[1] : D_801D7664->unk0[0];
    done = (func_800B2B68(&D_801D7654) | func_801A2548()) == 0 ? 2 : 0;
    arg0->unkC++;
    return done;
}
