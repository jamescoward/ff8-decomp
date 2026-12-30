#include "common.h"
#include "effect.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object15.h"
#include "effect/lib/emit_common.h"
#include "psxsdk/inline_c.h"
#include "effect/gte_func_801ABBD8.h"
#include "effect/effect_340.h"
#include "battle/bc_object14.h"
#include "battle/bc_object16.h"
#include "psxsdk/libc.h"
#include "battle/bc_object12b.h"

extern VECTOR D_801DC0E8;

extern SVECTOR D_801DC0D8;

extern func_800B2A84_List D_801DB4E8;

#define D_801DC108_COUNT 12

extern SVECTOR D_801DA638[D_801DC108_COUNT];

extern s32 D_801DA608[D_801DC108_COUNT];

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
} D_801DB9F8_entry;

#define D_801DB9F8_COUNT 40

extern D_801DB9F8_entry D_801DB9F8[D_801DB9F8_COUNT];

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ SVECTOR unk4;
} D_801DB818_entry;

#define D_801DB818_COUNT 40

extern D_801DB818_entry D_801DB818[D_801DB818_COUNT];

#define D_801DA598_COUNT 24

extern u32 D_801DA598[D_801DA598_COUNT];

extern BattleSpriteAnim D_801D3CC4;

extern BattleSpriteAnim D_801D3BA0;

extern BattleSpriteAnim D_801D39F4;

#define D_801DC108_UNK1C_COUNT 16

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ VECTOR unk8;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s16 unk1C[D_801DC108_UNK1C_COUNT];
    /** 0x3C */ s16 unk3C[D_801DC108_UNK1C_COUNT];
    /** 0x5C */ s16 unk5C[D_801DC108_UNK1C_COUNT];
    /** 0x7C */ s16 unk7C[D_801DC108_UNK1C_COUNT];
} D_801DC108_entry;

extern D_801DC108_entry D_801DC108[D_801DC108_COUNT];

extern s32 D_801DB4FC;

extern VECTOR D_801DA5F8;

extern s32 D_801D4964[];

extern s32 D_801D3F7C[];

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ u8 pad10[0x1C - 0x10];
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
} func_801A6AD8_arg0;

static s32 func_801A6AD8(func_801A6AD8_arg0 *arg0);

#define FUNC_801A6860_COUNT 40

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x10 - 0xE];
} D_801DBD18_entry;

#define D_801DBD18_COUNT 60

extern D_801DBD18_entry D_801DBD18[D_801DBD18_COUNT];

extern s32 D_801DB500;

extern s32 D_801DA6B0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} func_801A6860_arg0;

#define D_801A0428_COUNT 8

extern u16 D_801A0428[D_801A0428_COUNT];

#define D_801A0418_COUNT 8

extern u16 D_801A0418[D_801A0418_COUNT];

extern s32 D_801A02A0[];

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ u8 pad1E[0x20 - 0x1E];
    /** 0x20 */ s16 unk20;
} func_801A54C8_arg0;

static s32 func_801A54C8(func_801A54C8_arg0 *arg0);

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801A5F48_unk078;

static void func_801A5E90(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

#define D_801DA6D8_COUNT 100
#define D_801DC858_COUNT 100
#define D_801A9828_SIZE 0xC000
#define D_801A9828_COUNT 2
#define D_801DB618_COUNT 32
#define D_801DB508_COUNT 7
#define D_801DB598_COUNT 8

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ MATRIX unk10;
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ VECTOR unk40;
} func_801A7CBC_work;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ MATRIX unk10;
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ VECTOR unk40;
} func_801A8204_work;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4; // byte offset of a func_800B3B54_arg2, from the start of this struct
    /** 0x08 */ s32 unk8; // byte offset of another func_800B3B54_arg2, from the start of this struct
} func_801A88A8_arg3;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
} D_801DC858_entry;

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
} D_801DB4E8_Node;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x10 - 0xE];
} func_801A97AC_arg0;

typedef struct {
    /** 0x00 */ u8 pad0[0x8];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u8 pad18[0x1C - 0x18];
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ SVECTOR unk28;
    /** 0x30 */ VECTOR unk30;
} func_801A6134_work;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
} D_801DB508_entry;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4; // byte offset of a func_800B3B54_arg2, from the start of this struct
    /** 0x08 */ s32 unk8; // byte offset of another func_800B3B54_arg2, from the start of this struct
} func_801A8884_arg3;

extern u8 D_801A0008[];
extern u8 D_801A0468[];
extern u8 D_801A9828[D_801A9828_COUNT][D_801A9828_SIZE];
extern EffectAnimSet *D_801DA6A8;
extern s32 D_801DA6AC;
extern func_801A97AC_arg0 D_801DA6B8;
extern func_800B2A84_List D_801DA6C8;
extern D_801DB4E8_Node D_801DA6D8[D_801DA6D8_COUNT];
extern u8 (*D_801DB4F8)[D_801A9828_SIZE];
extern s32 D_801DB504;
extern D_801DB508_entry D_801DB508[D_801DB508_COUNT];
extern SVECTOR D_801DB598[D_801DB598_COUNT];
extern SVECTOR D_801DB5D8[D_801DB598_COUNT];
extern SVECTOR D_801DB618[D_801DB618_COUNT];
extern SVECTOR D_801DB718[D_801DB618_COUNT];
extern SVECTOR D_801DC0E0;
extern VECTOR D_801DC0F8;
extern D_801DC858_entry D_801DC858[D_801DC858_COUNT];
extern VECTOR D_801DA698;
extern BattleSpriteAnim D_801D3848;
extern s32 D_801D83B4[];
extern s32 D_801D98EC[];
extern s32 D_801D66F4[];
extern s32 D_801D55CC[];
extern EffectMesh D_801A0438;
extern func_801A88A8_arg3 D_801A0850;

static s32 func_801A6134(D_801DB4E8_Node *arg0);
static s32 func_801A7544(D_801DB4E8_Node *arg0);
static s32 func_801A7744(D_801DB4E8_Node *arg0);
static s32 func_801A7920(D_801DB4E8_Node *arg0);
static s32 func_801A7B20(D_801DB4E8_Node *arg0);
static s32 func_801A7CBC(D_801DB4E8_Node *arg0);
static s32 func_801A8204(D_801DB4E8_Node *arg0);
static D_801DB4E8_Node *func_801A87FC(s32 (*arg0)(D_801DB4E8_Node *));
static void func_801A8884(BattleEffectSlot *arg0, BattleEffectSlot *arg1, EffectMesh *arg2, func_801A88A8_arg3 *arg3, s32 arg4);
static void func_801A88A8(BattleEffectSlot *arg0, BattleEffectSlot *arg1, EffectMesh *arg2, func_801A88A8_arg3 *arg3, s32 arg4);
static s32 func_801A8920(D_801DB4E8_Node *arg0);
static s32 func_801A97AC(func_801A97AC_arg0 *arg0);

static s32 func_801A54C8(func_801A54C8_arg0 *arg0) {
    SVECTOR rot;
    SVECTOR pos;
    MATRIX mtx;
    MATRIX turn;
    VECTOR scale;
    VECTOR from;
    VECTOR dir;
    VECTOR axis;
    BattleEffectPrim *prim;
    s32 angle;
    s32 value;
    s32 head;

    if (arg0->unkE > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unkE--;
        return 0;
    }
    func_800B3960(&D_800EF2D0[arg0->unk1A], arg0->unk18, arg0->unkC << 9, &pos);
    from.vx = 0;
    from.vy = 0;
    from.vz = -ONE;
    dir.vx = D_800E3D70.vx - pos.vx;
    dir.vy = 0;
    dir.vz = D_800E3D70.vz - pos.vz;
    VectorNormal(&dir, &dir);
    angle = func_800C6EAC(&from, &dir, &axis);
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix(&rot, &mtx);
    mtx.t[0] = 240;
    mtx.t[1] = 0;
    mtx.t[2] = 0;
    func_800C6F88(angle, &turn, &axis);
    MulMatrix2(&turn, &mtx);

    value = -(arg0->unkC << 6);
    if (axis.vy < 0) {
        value = arg0->unkC << 6;
    }
    func_800C6F88(value, &turn, &dir);
    MulMatrix2(&turn, &mtx);
    from.vx = 0;
    from.vy = -ONE;
    from.vz = 0;
    dir.vx = arg0->unk10.vx - pos.vx;
    dir.vy = arg0->unk10.vy - pos.vy;
    dir.vz = arg0->unk10.vz - pos.vz;
    value = SquareRoot0(VectorNormal(&dir, &dir));
    func_800C6F88(func_800C6EAC(&from, &dir, &axis), &turn, &axis);
    turn.t[0] = pos.vx;
    turn.t[1] = pos.vy;
    turn.t[2] = pos.vz;
    scale.vx = scale.vz = arg0->unk20;
    scale.vy = (value << 12) / 2000;
    ScaleMatrix(&turn, &scale);
    CompMatrix(&D_800F02C8, &turn, &turn);
    CompMatrix(&turn, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801A02A0;
    prim->unk08.word = 0;
    prim->depth = D_801A0428[arg0->unkC];
    prim->unk18 = D_801A0418[arg0->unk1C];
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 |
                  BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80 | BATTLE_EFFECT_PRIM_FLAG_UNK1000;
    head = D_800FA5F0;
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C++;
    if (arg0->unk1C >= D_801A0418_COUNT) {
        arg0->unk1C = 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= D_801A0428_COUNT) * 2;
}

static s32 func_801A585C(func_801A54C8_arg0 *arg0) {
    SVECTOR center;
    SVECTOR pos;
    VECTOR dir;
    func_801A54C8_arg0 *task;
    s32 i;
    s32 joint;
    s32 dist;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 4 && arg0->unkC <= 8) {
        func_800C6DEC(&D_800EF2D0[arg0->unk1A], &center);

        center.vy ^= center.pad;
        center.pad ^= center.vy;
        center.vy ^= center.pad;
        for (i = 0; i < 6; i++) {
            task = func_800B2A84(D_800FB408, func_801A54C8);
            task->unkC = 0;
            task->unkE = rand() % 6 + i;
            joint = D_800EF2D0[arg0->unk1A].unk060.mesh->skeleton->count;
            if (joint != 0) {
                joint = rand() % joint;
            }
            func_800B3960(&D_800EF2D0[arg0->unk1A], joint, 0, &pos);
            pos.vx += rand() % 175 - 87;
            pos.vy += rand() % 175 - 87;
            pos.vz += rand() % 175 - 87;
            if (pos.vy >= -599) {
                pos.vy -= 600;
            }
            dir.vx = pos.vx - center.vx;
            dir.vy = pos.vy - center.vy;
            dir.vz = pos.vz - center.vz;
            VectorNormal(&dir, &dir);
            dir.vx *= 4;
            dir.vz *= 4;
            VectorNormal(&dir, &dir);
            dist = rand() % 600 + 350;
            task->unk10.vx = pos.vx + (dist * dir.vx >> 12);
            task->unk10.vy = pos.vy + (dist * dir.vy >> 12);
            task->unk10.vz = pos.vz + (dist * dir.vz >> 12);
            task->unk18 = joint;
            task->unk1A = arg0->unk1A;
            task->unk1C = rand() % D_801A0418_COUNT;
            task->unk20 = rand() % 1664 + 128;
        }
    }
    if (arg0->unkC == 1) {
        func_800C744C(&D_800EF2D0[arg0->unk1A], 3);
    }
    arg0->unkC++;
    return (arg0->unkC >= 30) * 2;
}

func_800B2A84_List *func_801A5CF0(EffectAnimSet *arg0) {
    func_801A97AC_arg0 *root;
    D_801DB4E8_Node *task;
    s32 i;

    D_801DB4F8 = D_801A9828;
    D_801DA6A8 = arg0;
    D_801DA6AC = arg0->anims->parts->half[0].unk0;
    D_801DA6B0 = arg0->slot;
    func_800B2A00(&D_801DA6C8, &D_801DA6B8, sizeof(D_801DA6B8), 1);
    root = func_800B2A84(&D_801DA6C8, func_801A97AC);
    root->unkC = 0;
    func_800B2A00(&D_801DB4E8, D_801DA6D8, sizeof(D_801DA6D8[0]), D_801DA6D8_COUNT);
    task = func_800B2A84(&D_801DB4E8, func_801A8920);
    task->unkC = 0;
    D_801DB500 = 4;
    D_801DB504 = D_801DA6A8->anims->unk004 == EFFECT_ANIM_UNK004_FFFE;
    for (i = 0; i < D_801DB818_COUNT; i++) {
        D_801DB818[i].unk0 = -1;
    }
    for (i = 0; i < D_801DB9F8_COUNT; i++) {
        D_801DB9F8[i].unk0 = -1;
    }
    for (i = 0; i < D_801DBD18_COUNT; i++) {
        D_801DBD18[i].unk0 = -1;
    }
    for (i = 0; i < D_801DC858_COUNT; i++) {
        D_801DC858[i].unk0 = 0;
    }
    func_800C3BE0(D_801A0468);
    func_800BB084(D_801A9828);
    return &D_801DA6C8;
}

static void func_801A5E90(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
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

static void func_801A5F48(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    MATRIX mtx;

    if (arg0->unk078 != NULL) {
        func_801A5E90(arg0->unk078, arg1, arg2, arg3);
        CompMatrix(&arg0->mtx, &((func_801A5F48_unk078 *)arg0->unk078)->unk24, &mtx);
        ApplyMatrixLV(&mtx, arg2, arg2);
        VectorNormal(arg2, arg2);
        ApplyMatrixSV(&mtx, arg3, arg3);
        arg3->vx += mtx.t[0];
        arg3->vy += mtx.t[1];
        arg3->vz += mtx.t[2];
    }
}

static void func_801A6014(SVECTOR *arg0, SVECTOR *arg1, u32 arg2) {
    LINE_G2 *prim;
    s32 otz;

    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    prim = (LINE_G2 *)D_800FA5F0;
    gte_ldv3(arg0, arg1, arg1);
    gte_rtpt();
    *(u32 *)&prim->r0 = arg2;
    *(u32 *)&prim->r1 = arg2;
    setlen(prim, 4);
    setcode(prim, 0x52);
    gte_stsxy3(&prim->x0, &prim->x1, &prim->x1);
    gte_avsz3();
    gte_stotz(&otz);
    addPrim(&D_800FA5E8->ot[otz >> 2], prim);
    prim++;
    D_800FA5F0 = (s32)prim;
}

static s32 func_801A6134(D_801DB4E8_Node *arg0) {
    func_801A6134_work *work;
    func_800C71D8_arg1 *curve;
    POLY_G4 *front;
    POLY_G4 *back;
    s32 i;
    s32 j;
    s32 count;

    work = func_800B3698(sizeof(func_801A6134_work));
    func_801A5F48(&D_800EF2D0[D_801DA6B0], 1, &work->unk30, &work->unk20);
    work->unk28.vx = work->unk20.vx + (work->unk30.vx * 666 >> 12);
    work->unk28.vy = work->unk20.vy + (work->unk30.vy * 666 >> 12);
    work->unk28.vz = work->unk20.vz + (work->unk30.vz * 666 >> 12);
    j = arg0->unkC % D_801DB508_COUNT;
    D_801DB508[j].unk0 = 1;
    D_801DB508[j].unk4 = work->unk20;
    D_801DB508[j].unkC = work->unk28;
    i = D_801DB500 - D_801DB508_COUNT;
    if (arg0->unkC < i) {
        count = D_801DB508_COUNT;
    } else {
        count = D_801DB508_COUNT - (arg0->unkC - i);
    }
    for (i = 0; i < count; i++) {
        if (D_801DB508[j].unk0 == 0) {
            break;
        }
        D_801DB598[i] = D_801DB508[j].unk4;
        D_801DB5D8[i] = D_801DB508[j].unkC;
        j--;
        if (j < 0) {
            j = D_801DB508_COUNT - 1;
        }
    }
    if (i >= 2) {
        curve = func_800B3698(sizeof(func_800C71D8_arg1));
        func_800C7134(i, D_801DB598, curve->unk0);
        for (j = 0; j < D_801DB618_COUNT; j++) {
            func_800C71D8(i, curve, &D_801DB618[j], (j << 12) / (D_801DB618_COUNT - 1));
        }
        func_800C7134(i, D_801DB5D8, curve->unk0);
        for (j = 0; j < D_801DB618_COUNT; j++) {
            func_800C71D8(i, curve, &D_801DB718[j], (j << 12) / (D_801DB618_COUNT - 1));
        }
        func_800B36B8(sizeof(func_800C71D8_arg1));
        D_801DC0E0 = D_801DC0D8;
        D_801DC0F8 = D_801DC0E8;
        D_801DC0D8 = D_801DB718[1];
        D_801DC0E8.vx = D_801DB718[0].vx - D_801DB718[1].vx;
        D_801DC0E8.vy = D_801DB718[0].vy - D_801DB718[1].vy;
        D_801DC0E8.vz = D_801DB718[0].vz - D_801DB718[1].vz;
        VectorNormal(&D_801DC0E8, &D_801DC0E8);
        SetRotMatrix(&D_800F02C8);
        SetTransMatrix(&D_800F02C8);
        SetFarColor(0, 0, 0);
        front = (POLY_G4 *)D_801DB4FC; // D_801DB4FC holds the address as a word
        work->unk1C = work->unk14 = 0x3A903030;
        back = front + 1;
        for (j = 0; j < D_801DB618_COUNT - 2; j++) {
            work->unk10 = work->unk14;
            front->tag = 8 << 24;
            gte_ldv3(&D_801DB618[j], &D_801DB618[j + 1], &D_801DB718[j]);
            gte_rtpt();
            gte_stflg(&work->unkC);
            if (!(work->unkC & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
                gte_stsxy3(&front->x0, &front->x1, &front->x2);
                gte_ldv0(&D_801DB718[j + 1]);
                gte_rtps();

                // Reusing count for the fade is needed for the match: it puts the value in the right register.
                count = (j << 12) / (D_801DB618_COUNT - 2);
                gte_stsxy(&front->x3);
                gte_avsz4();
                gte_stotz(&work->unk8);
                gte_lddp(count);
                gte_ldrgb(&work->unk1C);
                gte_dpcs();
                gte_strgb(&work->unk14);

                // The colour words carry the primitive code, and the GTE packs each x and y into one word.
                *(u32 *)&front->r0 = *(u32 *)&front->r2 = work->unk10;
                *(u32 *)&front->r1 = *(u32 *)&front->r3 = work->unk14;
                addPrim(&D_800FA5E8->ot[work->unk8 >> 2], front);
                back->tag = 8 << 24;
                *(u32 *)&back->r0 = *(u32 *)&back->r1 = 0x3A000000;
                *(u32 *)&back->r2 = work->unk10;
                *(u32 *)&back->r3 = work->unk14;
                *(u32 *)&back->x0 = *(u32 *)&front->x0;
                *(u32 *)&back->x1 = *(u32 *)&front->x1;
                *(u32 *)&back->x2 = *(u32 *)&front->x2;
                *(u32 *)&back->x3 = *(u32 *)&front->x3;
                addPrim(&D_800FA5E8->ot[work->unk8 >> 2], back);
                front += 2;
                back += 2;
            }
        }
        D_801DB4FC = (s32)back;
    }
    func_800B36B8(sizeof(func_801A6134_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= D_801DB500 - 1) * 2;
}

static s32 func_801A6860(func_801A6860_arg0 *arg0) {
    s32 i;
    s32 j;
    s32 joint;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < D_801DB500 - 8) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < FUNC_801A6860_COUNT; j++) {
                if (D_801DBD18[j].unk0 < 0) {
                    break;
                }
            }
            if (j >= FUNC_801A6860_COUNT) {
                break;
            }
            D_801DBD18[j].unk0 = 0;
            D_801DBD18[j].unk2 = rand() % 768 + 1024;
            joint = D_800EF2D0[D_801DA6B0].unk060.mesh->skeleton->count;
            if (joint != 0) {
                joint = rand() % joint;
            }
            func_800B3960(&D_800EF2D0[D_801DA6B0], joint, 0, &D_801DBD18[j].unk4);
            D_801DBD18[j].unk4.pad = rand() % 10 + 2;
            D_801DBD18[j].unkC = arg0->unkE % 24;
        }
    }
    arg0->unkC++;
    arg0->unkE++;
    return (arg0->unkC >= D_801DB500 - 1) * 2;
}

static s32 func_801A6AD8(func_801A6AD8_arg0 *arg0) {
    SVECTOR rot;
    SVECTOR offset;
    MATRIX mtx;
    MATRIX base;
    VECTOR scale;
    VECTOR axis;
    D_801DC108_entry *entry = &D_801DC108[arg0->unkE];
    BattleEffectPrim *prim;
    s32 i;
    s32 size;
    s32 head;

    func_800C6F88(func_800C6EAC(&D_801DA5F8, &entry->unk8, &axis), &base, &axis);
    base.t[0] = entry->unk0.vx;
    base.t[1] = entry->unk0.vy;
    base.t[2] = entry->unk0.vz;
    CompMatrix(&D_800F02C8, &base, &base);
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix(&rot, &mtx);
    mtx.t[0] = 0;
    mtx.t[1] = 0;
    mtx.t[2] = 0;
    scale.vx = scale.vy = arg0->unk1C;
    scale.vz = ONE;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&base, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801D3F7C;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 2) {
        prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
        prim->depth = (arg0->unkC - 2) * (ONE / 6);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = D_801DB4FC;
    D_801DB4FC = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    prim->dispatch = D_801D4964;
    prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02;
    for (i = 0; i < entry->unk18; i++) {
        rot.vz = entry->unk1C[i];
        RotMatrix(&rot, &mtx);
        offset.vx = offset.vz = 0;
        offset.vy = entry->unk5C[i];
        gte_ldv0(&offset);
        SetRotMatrix(&mtx);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stlvnl(mtx.t);
        size = entry->unk3C[i];
        scale.vy = size;
        scale.vx = size + (size >> 1);
        ScaleMatrix(&mtx, &scale);
        CompMatrix(&base, &mtx, &mtx);
        SetRotMatrix(&mtx);
        SetTransMatrix(&mtx);
        head = D_801DB4FC;
        D_801DB4FC = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            entry->unk5C[i] += entry->unk7C[i];
            entry->unk7C[i] -= entry->unk7C[i] >> 4;
        }
    }
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 6;
    arg0->unkC++;

    i = arg0->unkC;
    return (i >= 8) * 2;
}

static s32 func_801A6E5C(func_801A6860_arg0 *arg0) {
    SVECTOR pos;
    func_801A6AD8_arg0 *task;
    s32 i;
    s32 j;
    s32 k;
    s32 time;
    s32 size;
    s32 speed;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    time = 0;
    for (i = 0; i < D_800E3F48[0]; i++) {
        time += D_800E3F48[i + 1];
        if (arg0->unkC == time - D_801DA608[i]) {
            task = func_800B2A84(&D_801DB4E8, func_801A6AD8);
            task->unkC = 0;
            task->unkE = i;
            task->unk1C = task->unk1E = rand() % 640 + 1024;
            ApplyMatrixSV(&D_800EF2D0[D_801DA6B0].mtx, &D_801DA638[i], &pos);
            pos.vx += D_801DC0D8.vx;
            pos.vy += D_801DC0D8.vy;
            pos.vz += D_801DC0D8.vz;
            D_801DC108[i].unk0 = pos;
            D_801DC108[i].unk8 = D_801DC0E8;
            D_801DC108[i].unk18 = D_801DC108_UNK1C_COUNT;
            for (j = 0; j < D_801DC108[i].unk18; j++) {
                D_801DC108[i].unk1C[j] = rand() % 4096;
                size = rand();
                size = size % 2048 + 2048;
                D_801DC108[i].unk3C[j] = size;
                D_801DC108[i].unk5C[j] = (size * 1000 - 300) >> 12;
                D_801DC108[i].unk7C[j] = rand() % 200 + 120;
            }
            for (j = 0; j < 3; j++) {
                for (k = 0; k < D_801DB818_COUNT; k++) {
                    if (D_801DB818[k].unk0 < 0) {
                        break;
                    }
                }
                if (k >= D_801DB818_COUNT) {
                    break;
                }
                D_801DB818[k].unk0 = 0;
                D_801DB818[k].unk2 = rand() % 1536 + 2560;
                D_801DB818[k].unk4 = pos;
                D_801DB818[k].unk4.vx += rand() % 350 - 175;
                D_801DB818[k].unk4.vy += rand() % 350 - 175;
                D_801DB818[k].unk4.vz += rand() % 350 - 175;
            }
            for (j = 0; j < 12; j++) {
                for (k = 0; k < D_801DB9F8_COUNT; k++) {
                    if (D_801DB9F8[k].unk0 < 0) {
                        break;
                    }
                }
                if (k >= D_801DB9F8_COUNT) {
                    break;
                }
                D_801DB9F8[k].unk0 = 0;
                D_801DB9F8[k].unk2 = rand() % 2048 + 3072;
                D_801DB9F8[k].unk4 = pos;
                speed = rand() % 200 + 140;
                D_801DB9F8[k].unkC.vx = (speed * D_801DC0E8.vx >> 12) + (rand() % 200 - 100);
                D_801DB9F8[k].unkC.vy = (speed * D_801DC0E8.vy >> 12) + (rand() % 200 - 100);
                D_801DB9F8[k].unkC.vz = (speed * D_801DC0E8.vz >> 12) + (rand() % 200 - 100);
                if (i == 3) {
                    D_801DB9F8[k].unkC.vx = -D_801DB9F8[k].unkC.vx;
                    D_801DB9F8[k].unkC.vy = -D_801DB9F8[k].unkC.vy;
                    D_801DB9F8[k].unkC.vz = -D_801DB9F8[k].unkC.vz;
                }
            }
        }
    }
    arg0->unkC++;
    return (arg0->unkC >= D_801DB500 - 1) * 2;
}

static s32 func_801A7544(D_801DB4E8_Node *arg0) {
    SVECTOR unused; // the original's stack frame has room for it
    MATRIX mtx;
    VECTOR scale;
    VECTOR dir;
    VECTOR axis;
    BattleEffectPrim *prim;
    s32 head;
    D_801DC858_entry *entry = &D_801DC858[arg0->unkE];

    dir.vx = entry->unk18.vx;
    dir.vy = entry->unk18.vy;
    dir.vz = entry->unk18.vz;
    func_800C6F88(func_800C6EAC(&D_801DA5F8, &dir, &axis), &mtx, &axis);
    mtx.t[0] = entry->unk8.vx;
    mtx.t[1] = entry->unk8.vy;
    mtx.t[2] = entry->unk8.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801D66F4;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 6) {
        prim->depth = (arg0->unkC - 6) * (ONE / 10);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = D_801DB4FC;
    D_801DB4FC = func_800CBC68(prim, D_800FA5E8->ot, 3, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 4;
    arg0->unkC++;
    if (arg0->unkC >= 16) {
        D_801DC858[arg0->unkE].unk0 = 0;
        return 2;
    }
    return 0;
}

static s32 func_801A7744(D_801DB4E8_Node *arg0) {
    SVECTOR unused; // the original's stack frame has room for it
    MATRIX mtx;
    VECTOR scale;
    BattleEffectPrim *prim;
    s32 head;

    mtx = D_800EF2D0[D_801DA6B0].mtx;
    mtx.t[0] = arg0->unk10.vx;
    mtx.t[1] = arg0->unk10.vy;
    mtx.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801D83B4;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 6) {
        prim->depth = (arg0->unkC - 6) * (ONE / 10);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = D_801DB4FC;
    D_801DB4FC = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 4;
    arg0->unkC++;
    return (arg0->unkC >= 16) * 2;
}

static s32 func_801A7920(D_801DB4E8_Node *arg0) {
    SVECTOR unused; // the original's stack frame has room for it
    MATRIX mtx;
    VECTOR scale;
    VECTOR dir;
    VECTOR axis;
    BattleEffectPrim *prim;
    s32 head;
    D_801DC858_entry *entry = &D_801DC858[arg0->unkE];

    dir.vx = entry->unk18.vx;
    dir.vy = entry->unk18.vy;
    dir.vz = entry->unk18.vz;
    func_800C6F88(func_800C6EAC(&D_801DA698, &dir, &axis), &mtx, &axis);
    mtx.t[0] = entry->unk8.vx;
    mtx.t[1] = entry->unk8.vy;
    mtx.t[2] = entry->unk8.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801D55CC;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 6) {
        prim->depth = (arg0->unkC - 6) * (ONE / 10);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = D_801DB4FC;
    D_801DB4FC = func_800CBC68(prim, D_800FA5E8->ot, 3, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 4;
    arg0->unkC++;
    if (arg0->unkC >= 16) {
        D_801DC858[arg0->unkE].unk0 = 0;
        return 2;
    }
    return 0;
}

static s32 func_801A7B20(D_801DB4E8_Node *arg0) {
    SVECTOR rot;
    MATRIX mtx;
    VECTOR scale;
    BattleEffectPrim *prim;
    s32 head;

    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &mtx);
    mtx.t[0] = arg0->unk10.vx;
    mtx.t[1] = arg0->unk10.vy;
    mtx.t[2] = arg0->unk10.vz;
    scale.vx = scale.vz = arg0->unk1C;
    scale.vy = arg0->unk20;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801D98EC;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 8) {
        prim->depth = (arg0->unkC - 8) * (ONE / 10);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = D_801DB4FC;
    D_801DB4FC = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk20 += arg0->unk22;
    arg0->unk22 -= arg0->unk22 / 4;
    arg0->unkC++;
    return (arg0->unkC >= 18) * 2;
}

static s32 func_801A7CBC(D_801DB4E8_Node *arg0) {
    BattleSpritePrim *prim;
    func_801A7CBC_work *work;
    s32 alive;
    s32 speed;
    s32 i; // also holds the distance to move a sprite along its view direction, which the match needs
    s32 j;
    D_801DC858_entry *pool = D_801DC858;

    work = func_800B3698(sizeof(func_801A7CBC_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 15) {
        func_800B3960(&D_800EF2D0[D_801DA6AC], 0x1D, 0, &work->unk0);
        func_800B3960(&D_800EF2D0[D_801DA6AC], 0x1D, ONE, &work->unk8);
        work->unk30.vx = work->unk8.vx - work->unk0.vx;
        work->unk30.vy = work->unk8.vy - work->unk0.vy;
        work->unk30.vz = work->unk8.vz - work->unk0.vz;
        VectorNormal(&work->unk30, &work->unk30);
        for (i = 0; i < 3; i++) {
            for (j = 0; j < D_801DC858_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801DC858_COUNT) {
                break;
            }
            pool[j].unk0 = 2;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 2176 + 0x700;
            pool[j].unk8 = work->unk8;
            speed = rand() % 100 + 25;
            pool[j].unk10.vx = speed * work->unk30.vx >> 12;
            pool[j].unk10.vy = speed * work->unk30.vy >> 12;
            pool[j].unk10.vz = speed * work->unk30.vz >> 12;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    alive = 0;
    prim->anim = &D_801D3848;
    prim->flags = 0;
    work->unk10 = D_800F02C8;
    gte_SetLightMatrix(&work->unk10);
    gte_func_801ABBD8_ldbk(&work->unk10);
    for (j = 0; j < D_801DC858_COUNT; j++) {
        if (pool[j].unk0 == 2) {
            gte_ldv0(&pool[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(pool[j].unk6);
            prim->frame = pool[j].unk4;
            gte_stlvnl(&work->unk40);
            VectorNormal(&work->unk40, &work->unk30);
            i = -(pool[j].unk6 >> 3);
            work->unk40.vx += work->unk30.vx * i >> 12;
            work->unk40.vy += work->unk30.vy * i >> 12;
            work->unk40.vz += work->unk30.vz * i >> 12;
            gte_SetTransVector(&work->unk40);
            D_801DB4FC = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801DB4FC);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)prim->nextOffset < 0) {
                    pool[j].unk0 = 0;
                } else {
                    alive++;
                    pool[j].unk4++;
                    pool[j].unk6 += pool[j].unk6 >> 4;
                    pool[j].unk8.vx += pool[j].unk10.vx;
                    pool[j].unk8.vy += pool[j].unk10.vy;
                    pool[j].unk8.vz += pool[j].unk10.vz;
                    pool[j].unk10.vx -= pool[j].unk10.vx >> 4;
                    pool[j].unk10.vy -= pool[j].unk10.vy >> 4;
                    pool[j].unk10.vz -= pool[j].unk10.vz >> 4;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801A7CBC_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return alive == 0 ? 2 : 0;
}

static s32 func_801A8204(D_801DB4E8_Node *arg0) {
    BattleSpritePrim *prim;
    func_801A8204_work *work;
    s32 alive;
    s32 speed;
    s32 i; // also holds the distance to move a sprite along its view direction, which the match needs
    s32 j;
    D_801DC858_entry *pool = D_801DC858;

    work = func_800B3698(sizeof(func_801A8204_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 17) {
        work->unk30.vx = rand() % 512 - 0x100;
        work->unk30.vy = -(rand() % 1280 + 0x900);
        work->unk30.vz = rand() % 1536 + 0x400;
        VectorNormal(&work->unk30, &work->unk30);
        ApplyMatrixLV(&D_800EF2D0[D_801DA6B0].mtx, &work->unk30, &work->unk30);
        work->unk0 = arg0->unk10;
        for (i = 0; i < 3; i++) {
            for (j = 0; j < D_801DC858_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801DC858_COUNT) {
                break;
            }
            pool[j].unk0 = 4;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 2176 + 0x700;
            pool[j].unk8 = work->unk0;
            speed = rand() % 140 + 40;
            pool[j].unk10.vx = (speed * work->unk30.vx >> 12) + (rand() % 40 - 20);
            pool[j].unk10.vy = speed * work->unk30.vy >> 12;
            pool[j].unk10.vz = speed * work->unk30.vz >> 12;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    alive = 0;
    prim->anim = &D_801D3848;
    prim->flags = 0;
    work->unk10 = D_800F02C8;
    gte_SetLightMatrix(&work->unk10);
    gte_func_801ABBD8_ldbk(&work->unk10);
    for (j = 0; j < D_801DC858_COUNT; j++) {
        if (pool[j].unk0 == 4) {
            gte_ldv0(&pool[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(pool[j].unk6);
            prim->frame = pool[j].unk4;
            gte_stlvnl(&work->unk40);
            VectorNormal(&work->unk40, &work->unk30);
            i = -(pool[j].unk6 >> 3);
            work->unk40.vx += work->unk30.vx * i >> 12;
            work->unk40.vy += work->unk30.vy * i >> 12;
            work->unk40.vz += work->unk30.vz * i >> 12;
            gte_SetTransVector(&work->unk40);
            D_801DB4FC = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801DB4FC);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)prim->nextOffset < 0) {
                    pool[j].unk0 = 0;
                } else {
                    alive++;
                    pool[j].unk4++;
                    pool[j].unk6 += pool[j].unk6 >> 4;
                    pool[j].unk8.vx += pool[j].unk10.vx;
                    pool[j].unk8.vy += pool[j].unk10.vy;
                    pool[j].unk8.vz += pool[j].unk10.vz;
                    pool[j].unk10.vx -= pool[j].unk10.vx >> 4;
                    pool[j].unk10.vy -= pool[j].unk10.vy >> 4;
                    pool[j].unk10.vz -= pool[j].unk10.vz >> 4;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801A8204_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return alive == 0 ? 2 : 0;
}

static D_801DB4E8_Node *func_801A87FC(s32 (*arg0)(D_801DB4E8_Node *)) {
    D_801DB4E8_Node *task;
    s32 i;

    for (i = 0; i < D_801DC858_COUNT; i++) {
        if (D_801DC858[i].unk0 == 0) {
            break;
        }
    }
    if (i < D_801DC858_COUNT) {
        D_801DC858[i].unk0 = -1;
        task = func_800B2A84(&D_801DB4E8, arg0);
        task->unkC = 0;
        task->unkE = i;
        return task;
    }
    return NULL;
}

static void func_801A8884(BattleEffectSlot *arg0, BattleEffectSlot *arg1, EffectMesh *arg2, func_801A88A8_arg3 *arg3, s32 arg4) {
    func_800C2AB0(arg1, 1);
}

static void func_801A88A8(BattleEffectSlot *arg0, BattleEffectSlot *arg1, EffectMesh *arg2, func_801A88A8_arg3 *arg3, s32 arg4) {
    func_800B3B54(arg1, func_800B3B54(arg0, arg2, (func_800B3B54_arg2 *)((u8 *)arg3 + arg3->unk4)),
                  (func_800B3B54_arg2 *)((u8 *)arg3 + arg3->unk8));
    func_800C2AB0(arg0, arg4);
}

static s32 func_801A8920(D_801DB4E8_Node *arg0) {
    SVECTOR pos;
    SVECTOR end;
    VECTOR dir;
    u32 colour; // a CVECTOR
    D_801DB4E8_Node *task;
    D_801DB4E8_Node *other;
    s32 i;
    s32 j;
    s32 value;
    s32 time;
    s32 angle;
    s32 speed;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        arg0->unkE = D_800EF2D0[D_801DA6B0].flags & BATTLE_SLOT_FLAG_UNK800;
        D_800EF2D0[D_801DA6B0].flags |= BATTLE_SLOT_FLAG_UNK800;
    }
    if (arg0->unkC == 1) {
        i = 1;
        if (D_801DB504 != 0) {
            i = 2;
        }
        func_801A8884(&D_800EF2D0[D_801DA6B0], &D_800EF2D0[D_801DA6AC], &D_801A0438, &D_801A0850, i);
    }
    if (arg0->unkC == 2) {
        i = 1;
        if (D_801DB504 != 0) {
            i = 2;
        }
        func_801A88A8(&D_800EF2D0[D_801DA6B0], &D_800EF2D0[D_801DA6AC], &D_801A0438, &D_801A0850, i);
    }
    if (arg0->unkC == 3) {
        D_801DB500 = 0;
        for (i = 1; i <= D_800E3F48[0] + 1; i++) {
            D_801DB500 += D_800E3F48[i];
        }
    }
    if (arg0->unkC == 2) {
        task = func_800B2A84(&D_801DB4E8, func_801A6134);
        task->unkC = 0;
        for (i = 0; i < D_801DB508_COUNT; i++) {
            D_801DB508[i].unk0 = 0;
        }
        task = func_800B2A84(&D_801DB4E8, func_801A6860);
        task->unkC = 0;
        task->unkE = rand() % 24;
        task = func_800B2A84(&D_801DB4E8, func_801A6E5C);
        task->unkC = 0;
    }
    if (D_801DB504 != 0 && arg0->unkC == D_801DB500) {
        other = func_800B2A84(D_800FB408, func_801A585C);
        other->unkC = 0;
        other->unk1A = D_801DA6B0;
    }
    if (arg0->unkC == 28) {
        task = func_801A87FC(func_801A7544);
        task->unk1C = task->unk1E = (rand() % 2304 + 0x1400) / 3;
        D_801DC858[task->unkE].unk8 = D_801DC0D8;
        D_801DC858[task->unkE].unk18.vx = D_801DC0E8.vx;
        D_801DC858[task->unkE].unk18.vy = D_801DC0E8.vy;
        D_801DC858[task->unkE].unk18.vz = D_801DC0E8.vz;
    }
    if (arg0->unkC == 35) {
        task = func_801A87FC(func_801A7544);
        task->unk10.vx = 600;
        task->unk10.vy = 100;
        task->unk10.vz = -400;
        ApplyMatrixSV(&D_800EF2D0[D_801DA6B0].mtx, &task->unk10, &task->unk10);
        task->unk1C = task->unk1E = (rand() % 2304 + 0x1400) / 3;
        D_801DC858[task->unkE].unk8 = D_801DC0D8;
        D_801DC858[task->unkE].unk8.vx += task->unk10.vx;
        D_801DC858[task->unkE].unk8.vy += task->unk10.vy;
        D_801DC858[task->unkE].unk8.vz += task->unk10.vz;
        D_801DC858[task->unkE].unk18.vx = D_801DC0E8.vx;
        D_801DC858[task->unkE].unk18.vy = D_801DC0E8.vy;
        D_801DC858[task->unkE].unk18.vz = D_801DC0E8.vz;
    }
    if (arg0->unkC == 59) {
        task = func_800B2A84(&D_801DB4E8, func_801A7744);
        task->unkC = 0;
        func_800B3960(&D_800EF2D0[D_801DA6AC], 0x1D, 0, &task->unk10);
        task->unk1C = task->unk1E = (rand() % 2048 + 0x2000) / 3;
    }
    if (arg0->unkC == 67) {
        task = func_801A87FC(func_801A7920);
        task->unk1C = task->unk1E = (rand() % 1280 + 0xD00) / 3;
        D_801DC858[task->unkE].unk8 = D_801DC0D8;
        D_801DC858[task->unkE].unk18.vx = D_801DC0E8.vx;
        D_801DC858[task->unkE].unk18.vy = D_801DC0E8.vy;
        D_801DC858[task->unkE].unk18.vz = D_801DC0E8.vz;
    }
    if (arg0->unkC == 68) {
        task = func_800B2A84(&D_801DB4E8, func_801A7B20);
        task->unkC = 0;
        task->unk10.vx = D_801DC0D8.vx;
        task->unk10.vy = 550;
        task->unk10.vz = D_801DC0D8.vz;
        task->unk18 = rand() % 4096;
        task->unk1C = 0x3200;
        task->unk20 = task->unk22 = (rand() % 3072 + 0x1400) / 3;
    }
    if (arg0->unkC == 59) {
        task = func_800B2A84(&D_801DB4E8, func_801A7CBC);
        task->unkC = 0;
    }
    if (arg0->unkC == 67) {
        task = func_800B2A84(&D_801DB4E8, func_801A8204);
        task->unkC = 0;
        task->unk10 = D_801DC0D8;
        task->unk10.vy -= 300;
    }
    time = arg0->unkC;
    if (time < 17) {
        func_800C6DB4(time << 7, 0);
    } else if (time >= D_801DB500 - 8 && time >= 5 && D_801DB504 == 0) {
        time += 8;
        func_800C6DB4(0x800 - ((time - D_801DB500) << 8), 0);
    }
    time = arg0->unkC;
    if (time < 9) {
        gte_SetFarColor(240, 96, 64);
        j = time << 9;
        colour = *(u32 *)&D_800E3D10;
        gte_ldrgb(&colour);
        gte_lddp(j);
        gte_dpcs();
        gte_strgb(&D_800EF2D0[D_801DA6B0].unk028);
    } else if (time >= D_801DB500 - 8 && time >= 5) {
        gte_SetFarColor(240, 96, 64);
        value = time + 8;
        j = ONE - ((value - D_801DB500) << 9);
        colour = *(u32 *)&D_800E3D10;
        gte_ldrgb(&colour);
        gte_lddp(j);
        gte_dpcs();
        gte_strgb(&D_800EF2D0[D_801DA6B0].unk028);
    }
    if (arg0->unkC == 1) {
        func_800C4764(D_801A0008, 0x8000, 0x80);
    }
    arg0->unkC++;
    if (arg0->unkC <= D_801DB500) {
        return 0;
    }
    if (D_801DB504 == 0) {
        func_800C6DB4(0, 0);
    }
    D_800EF2D0[D_801DA6B0].unk028.cv = D_800E3D10;
    D_800EF2D0[D_801DA6B0].flags &= ~BATTLE_SLOT_FLAG_UNK800;
    D_800EF2D0[D_801DA6B0].flags |= arg0->unkE;
    return 2;
}

static void func_801A9428(void) {
    BattleSpritePrim *prim;
    s32 i;
    s16 scale;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801D39F4;
    prim->flags = 0;
    for (i = 0; i < D_801DB818_COUNT; i++) {
        if (D_801DB818[i].unk0 >= 0) {
            prim->frame = D_801DB818[i].unk0;
            scale = D_801DB818[i].unk2;
            func_800C96E4(&D_801DB818[i].unk4, scale, -(scale >> 4));
            D_801DB4FC = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801DB4FC);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801DB818[i].unk0++;
                if ((s16)prim->nextOffset < 0) {
                    D_801DB818[i].unk0 = -1;
                }
            }
        }
    }
    prim->anim = &D_801D3CC4;
    for (i = 0; i < D_801DB9F8_COUNT; i++) {
        if (D_801DB9F8[i].unk0 >= 0) {
            prim->frame = D_801DB9F8[i].unk0;
            scale = D_801DB9F8[i].unk2;
            func_800C96E4(&D_801DB9F8[i].unk4, scale, -(scale >> 4));
            D_801DB4FC = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801DB4FC);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801DB9F8[i].unk0++;
                if ((s16)prim->nextOffset < 0) {
                    D_801DB9F8[i].unk0 = -1;
                } else {
                    D_801DB9F8[i].unk2 -= D_801DB9F8[i].unk2 >> 5;
                    D_801DB9F8[i].unk4.vx += D_801DB9F8[i].unkC.vx;
                    D_801DB9F8[i].unk4.vy += D_801DB9F8[i].unkC.vy;
                    D_801DB9F8[i].unk4.vz += D_801DB9F8[i].unkC.vz;
                    D_801DB9F8[i].unkC.vx -= D_801DB9F8[i].unkC.vx >> 3;
                    D_801DB9F8[i].unkC.vy -= D_801DB9F8[i].unkC.vy >> 3;
                    D_801DB9F8[i].unkC.vz -= D_801DB9F8[i].unkC.vz >> 3;
                }
            }
        }
    }
    prim->anim = &D_801D3BA0;
    prim->flags = BATTLE_SPRITE_FLAG_COLOUR;
    for (i = 0; i < D_801DBD18_COUNT; i++) {
        if (D_801DBD18[i].unk0 >= 0) {
            prim->frame = D_801DBD18[i].unk0;

            *(u32 *)&prim->colour = D_801DA598[D_801DBD18[i].unkC];
            scale = D_801DBD18[i].unk2;
            func_800C96E4(&D_801DBD18[i].unk4, scale, -(scale >> 4));
            D_801DB4FC = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801DB4FC);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801DBD18[i].unk0++;
                if ((s16)prim->nextOffset < 0) {
                    D_801DBD18[i].unk0 = -1;
                } else {
                    D_801DBD18[i].unk4.vy += D_801DBD18[i].unk4.pad;
                    D_801DBD18[i].unkC++;
                    if (D_801DBD18[i].unkC >= D_801DA598_COUNT) {
                        D_801DBD18[i].unkC = 0;
                    }
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
}

static s32 func_801A97AC(func_801A97AC_arg0 *arg0) {
    s32 count;

    D_801DB4FC = (s32)((arg0->unkC & 1) ? D_801DB4F8[1] : D_801DB4F8[0]); // D_801DB4FC holds the address as a word
    count = func_800B2B68(&D_801DB4E8);
    func_801A9428();
    arg0->unkC++;
    return count == 0 ? 2 : 0;
}
