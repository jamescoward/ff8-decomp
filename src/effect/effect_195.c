/**
 * @file effect_195.c
 * @brief Shot - Canister Shot
 */
#include "common.h"
#include "effect/effect_195.h"
#include "effect.h"
#include "battle/bc_object14.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/gte_func_801ABBD8.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"


extern u8 *D_801D2D34;

extern func_800B2A84_List D_801D10E4;

extern EffectAnimSet *D_801D1094;

extern u8 D_801A5AC0[];

void func_801A33D8(void);

#define D_801D7874_COUNT 5

#define D_801D7874_JOINT_COUNT 4

extern s32 D_801D7B94;

extern MATRIX D_801D7B14[D_801D7874_JOINT_COUNT];

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ MATRIX unk4[D_801D7874_JOINT_COUNT];
} D_801D7874_Struct; /* 0x84 */

extern D_801D7874_Struct D_801D7874[D_801D7874_COUNT];

extern s32 D_801D109C;

extern u32 D_801D1080[D_801D7874_COUNT];

static void func_801A044C(BattleEffectSlot *arg0);

static void func_801A03C4(struct EffectAttachment *arg0, MATRIX *arg1);

static void func_801A033C(struct EffectAttachment *arg0, MATRIX *arg1);

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801A044C_work;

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
} D_801D1F04_Node; /* 0x24 */

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801A00FC_unk078;

static void func_801A0044(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801D6CE0_Node; /* 0x10 */

extern func_800B2A84_List D_801D1F04;

extern func_800B3B54_arg2 D_801A36F4;

extern struct EffectMesh D_801D4334;

#define D_801D2D3C_FLAG_1 0x1

#define D_801D2D3C_FLAG_2 0x2

#define D_801D2D3C_FLAG_4 0x4

extern s32 D_801D2D3C;

extern s32 D_801D7B98;

#define D_801D10A4_COUNT 4
#define D_801D10F4_COUNT 100
#define D_801D2D54_COUNT 100
#define D_801D4354_COUNT 150
#define D_801D5F74_COUNT 100

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ VECTOR unk8;
    /** 0x18 */ MATRIX unk18;
} D_801D2D54_Struct; /* 0x38 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801D4354_Struct; /* 0x18 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
} D_801D5F74_Struct; /* 0x20 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ VECTOR unk28;
    /** 0x38 */ VECTOR unk38;
} func_801A0F78_work; /* 0x48 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ MATRIX unk28;
    /** 0x48 */ VECTOR unk48;
    /** 0x58 */ VECTOR unk58;
} func_801A1CE8_work; /* 0x68 */

extern BattleSpriteAnim D_801CE9C0;
extern BattleSpriteAnim D_801CEBE4;
extern BattleSpriteAnim D_801CECA8;
extern BattleSpriteAnim D_801CEE54;
extern BattleSpriteAnim D_801CF000;
extern s32 D_801CF1AC[];
extern s32 D_801CFB6C[];
extern s32 D_801CFF5C[];
extern s32 D_801D01D4[];
extern s32 D_801D067C[];
extern u8 D_801D0F24[];
extern VECTOR D_801D1060;
extern VECTOR D_801D1070;
extern D_801D6CE0_Node D_801D10A4[D_801D10A4_COUNT];
extern D_801D1F04_Node D_801D10F4[D_801D10F4_COUNT];
extern D_801D1F04_Node D_801D1F14[D_801D10F4_COUNT];
extern func_800B2A84_List D_801D2D24;
extern void *D_801D2D38;
extern s32 D_801D2D40;
extern s32 D_801D2D44;
extern s32 D_801D2D48;
extern D_801D2D54_Struct D_801D2D54[D_801D2D54_COUNT];
extern D_801D4354_Struct D_801D4354[D_801D4354_COUNT];
extern D_801D4354_Struct D_801D5164[D_801D4354_COUNT];
extern D_801D5F74_Struct D_801D5F74[D_801D5F74_COUNT];
extern D_801D5F74_Struct D_801D6BF4[D_801D5F74_COUNT];

static s32 func_801A3040(D_801D6CE0_Node *arg0);
static s32 func_801A3184(D_801D1F04_Node *arg0);
static s32 func_801A3620(D_801D6CE0_Node *arg0);
static s32 func_801A08B0(D_801D1F04_Node *arg0);
static s32 func_801A1A78(D_801D1F04_Node *arg0);
static s32 func_801A09A8(D_801D1F04_Node *arg0);
static s32 func_801A0B48(D_801D1F04_Node *arg0);
static s32 func_801A0D44(D_801D1F04_Node *arg0);
static s32 func_801A1B54(D_801D1F04_Node *arg0);
static s32 func_801A1470(D_801D1F04_Node *arg0);
static s32 func_801A0F78(D_801D1F04_Node *arg0);
static s32 func_801A1CE8(D_801D1F04_Node *arg0);
static s32 func_801A2270(D_801D1F04_Node *arg0);
static s32 func_801A24EC(D_801D1F04_Node *arg0);
static s32 func_801A2718(D_801D1F04_Node *arg0);
static s32 func_801A3620(D_801D6CE0_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801D2D34 = D_801A5AC0;
    D_801D1094 = arg0;
    D_801D109C = arg0->slot;
    func_801A33D8();
    return &D_801D10E4;
}

static void func_801A0044(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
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

static void func_801A00FC(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    MATRIX mtx;

    if (arg0->unk078 != NULL) {
        func_801A0044(arg0->unk078, arg1, arg2, arg3);
        CompMatrix(&arg0->mtx, &((func_801A00FC_unk078 *)arg0->unk078)->unk24, &mtx);
        ApplyMatrixLV(&mtx, arg2, arg2);
        VectorNormal(arg2, arg2);
        ApplyMatrixSV(&mtx, arg3, arg3);
        arg3->vx += mtx.t[0];
        arg3->vy += mtx.t[1];
        arg3->vz += mtx.t[2];
    }
}

static s32 func_801A01C8(D_801D1F04_Node *arg0) {
    func_800C6DB4(arg0->unk18 / arg0->unkE * arg0->unkC, 0);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    return ++arg0->unkC >= arg0->unkE ? 2 : 0;
}

static s32 func_801A0278(D_801D1F04_Node *arg0) {
    func_800C6DB4(arg0->unk18 - arg0->unk18 / arg0->unkE * arg0->unkC, 0);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC >= arg0->unkE) {
        func_800C6DB4(0, 0);
        return 2;
    }
    return 0;
}

static void func_801A033C(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        arg1[i] = joints[i].mtx;
    }
}

static void func_801A03C4(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        joints[i].mtx = arg1[i];
    }
}

static void func_801A044C(BattleEffectSlot *arg0) {
    func_801A044C_work *work;
    struct EffectAttachment *attach;

    work = func_800B3698(sizeof(func_801A044C_work));
    if (arg0->unk078 != NULL && !(arg0->flags & BATTLE_SLOT_FLAG_UNK200)) {
        CompMatrix(&D_800F02C8, &arg0->mtx, &work->unk0);
        work->unk20.unk18 = 320;
        work->unk20.unk1A = 216;
        work->unk20.unk14 = 0;
        work->unk20.unk16 = 0;
        attach = arg0->unk078;
        work->unk20.unk04 = (func_800BB368_out *)D_800F085C;
        work->unk20.unk10 = D_800FA4FC;
        work->unk20.unk1C.word = arg0->unk028.word;
        work->unk20.unk20 = -1;
        work->unk20.unk28 = work->unk20.unk29 = work->unk20.unk2A = arg0->unk7;
        CompMatrix(&work->unk0, &((func_801A00FC_unk078 *)arg0->unk078)->unk24, &work->unk0);
        func_800BD1B4(attach, &work->unk0);
        D_800FA5F0 = func_800BB1B4(attach->mesh, &work->unk20, D_800FA5E8->ot, 4, D_800FA5F0);
    }
    func_800B36B8(sizeof(func_801A044C_work));
}

static s32 func_801A0564(D_801D1F04_Node *arg0) {
    u32 colour;
    s32 current;
    s32 count;
    s32 i;

    current = (s16)(arg0->unkC % D_801D7874_COUNT);
    D_801D7874[current].unk0 = 1;
    func_801A033C(D_800EF2D0[D_801D109C].unk078, D_801D7874[current].unk4);
    func_801A033C(D_800EF2D0[D_801D109C].unk078, D_801D7B14);
    current = arg0->unkC - 1;
    colour = *(u32 *)&D_800EF2D0[D_801D109C].unk028;
    if (current < 0) {
        current = 0;
    } else {
        current %= D_801D7874_COUNT;
    }
    if (arg0->unkC < D_801D7B94) {
        count = D_801D7874_COUNT;
    } else {
        count = D_801D7874_COUNT - (arg0->unkC - D_801D7B94);
    }
    for (i = 0; i < count; i++) {
        if (D_801D7874[current].unk0 == 0) {
            break;
        }
        func_801A03C4(D_800EF2D0[D_801D109C].unk078, D_801D7874[current].unk4);
        *(u32 *)&D_800EF2D0[D_801D109C].unk028 = D_801D1080[i];
        current--;
        func_801A044C(&D_800EF2D0[D_801D109C]);
        if (current < 0) {
            current = D_801D7874_COUNT - 1;
        }
    }
    func_801A03C4(D_800EF2D0[D_801D109C].unk078, D_801D7B14);
    *(u32 *)&D_800EF2D0[D_801D109C].unk028 = colour;
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    return ++arg0->unkC >= D_801D7B94 + D_801D7874_COUNT ? 2 : 0;
}

static s32 func_801A08B0(D_801D1F04_Node *arg0) {
    BattleSpritePrim *prim;
    void **head;
    s16 size = arg0->unk1C;

    func_800C96E4(&D_801D2D54[arg0->unkE].unk0, size, -(size >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801D2D38;
    prim->anim = &D_801CEBE4;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (prim->nextOffset >> 14) & 2;
}

static s32 func_801A09A8(D_801D1F04_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    MATRIX unused; // never used, but the stack frame only matches the original with it
    BattleEffectPrim *prim;
    D_801D2D54_Struct *spot = &D_801D2D54[arg0->unkE];

    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = spot->unk0.vx;
    m.t[1] = 0;
    m.t[2] = spot->unk0.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801CFB6C;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC == 0) {
        prim->depth = 0x800;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    } else if (arg0->unkC >= 2) {
        prim->depth = (arg0->unkC - 2) * 819;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801D2D38 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D2D38);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC > 6) * 2;
}

static s32 func_801A0B48(D_801D1F04_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    MATRIX unused; // never used, but the stack frame only matches the original with it
    BattleEffectPrim *prim;
    D_801D2D54_Struct *spot = &D_801D2D54[arg0->unkE];

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &m);
    MulMatrix2(&spot->unk18, &m);
    m.t[0] = spot->unk0.vx;
    m.t[1] = spot->unk0.vy;
    m.t[2] = spot->unk0.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801D01D4;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 2) {
        prim->depth = (arg0->unkC - 2) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801D2D38 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D2D38);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1A -= arg0->unk1A / 10;
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 5;
    arg0->unkC++;
    return (arg0->unkC > 9) * 2;
}

static s32 func_801A0D44(D_801D1F04_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    MATRIX turn;
    VECTOR scale;
    VECTOR unused; // never used, but the stack frame only matches the original with it
    VECTOR axis;
    BattleEffectPrim *prim;
    D_801D2D54_Struct *spot = &D_801D2D54[arg0->unkE];

    rot.vx = arg0->unk18;
    rot.vy = arg0->unk20;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    func_800C6F88(func_800C6EAC(&D_801D1070, &spot->unk8, &axis), &turn, &axis);
    MulMatrix2(&turn, &m);
    m.t[0] = spot->unk0.vx;
    m.t[1] = spot->unk0.vy;
    m.t[2] = spot->unk0.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801D067C;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 6) {
        prim->depth = (arg0->unkC - 6) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801D2D38 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D2D38);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1A -= arg0->unk1A / 10;
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 8;
    arg0->unkC++;
    return (arg0->unkC > 13) * 2;
}

static s32 func_801A0F78(D_801D1F04_Node *arg0) {
    D_801D4354_Struct *pool;
    D_801D2D54_Struct *spot;
    BattleSpritePrim *prim;
    func_801A0F78_work *work;
    s32 alive;
    s32 id;
    s32 i; // also holds the distance to move a sprite along its view direction, which the match needs
    s32 j;

    spot = &D_801D2D54[arg0->unkE];
    if (arg0->unkE & 1) {
        pool = D_801D4354;
    } else {
        pool = D_801D5164;
    }
    work = func_800B3698(sizeof(func_801A0F78_work));
    id = arg0->unk10.pad + 1;
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 4) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < D_801D4354_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801D4354_COUNT) {
                break;
            }
            pool[j].unk0 = id;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 640 + 0x580;
            pool[j].unk8 = spot->unk0;
            pool[j].unk8.vx = (s16)(pool[j].unk8.vx - 120) + rand() % 240;
            pool[j].unk8.vy = (s16)(pool[j].unk8.vy - 120) + rand() % 240;
            pool[j].unk8.vz = (s16)(pool[j].unk8.vz - 120) + rand() % 240;
            pool[j].unk10.vy = -(rand() % 10 + 5);
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    alive = 0;
    prim->anim = &D_801CECA8;
    prim->flags = 0;
    work->unk8 = D_800F02C8;
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    for (j = 0; j < D_801D4354_COUNT; j++) {
        if (pool[j].unk0 == id) {
            gte_ldv0(&pool[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(pool[j].unk6);
            prim->frame = pool[j].unk4;
            gte_stlvnl(&work->unk38);
            VectorNormal(&work->unk38, &work->unk28);
            i = -(pool[j].unk6 >> 4);
            work->unk38.vx += work->unk28.vx * i >> 12;
            work->unk38.vy += work->unk28.vy * i >> 12;
            work->unk38.vz += work->unk28.vz * i >> 12;
            gte_SetTransVector(&work->unk38);
            D_801D2D38 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D2D38);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                pool[j].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    pool[j].unk0 = 0;
                } else {
                    alive++;
                    pool[j].unk8.vy += pool[j].unk10.vy;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801A0F78_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return alive == 0 ? 2 : 0;
}

static s32 func_801A1470(D_801D1F04_Node *arg0) {
    D_801D4354_Struct *pool;
    BattleSpritePrim *prim;
    func_801A0F78_work *work;
    s32 alive;
    s32 id;
    s32 i; // also holds the distance to move a sprite along its view direction, which the match needs
    s32 j;

    if (arg0->unkE & 1) {
        pool = D_801D4354;
    } else {
        pool = D_801D5164;
    }
    work = func_800B3698(sizeof(func_801A0F78_work));
    id = arg0->unk10.pad + 1;
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 4) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < D_801D4354_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801D4354_COUNT) {
                break;
            }
            pool[j].unk0 = id;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 640 + 0x320;
            func_800B3960(&D_800EF2D0[D_801D109C], 29, 0xC00, &pool[j].unk8);
            pool[j].unk8.vx += rand() % 50 - 25;
            pool[j].unk8.vy += rand() % 50 - 25;
            pool[j].unk8.vz += rand() % 50 - 25;
            j++;
            pool[j].unk0 = id;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 640 + 0x320;
            func_800B3960(&D_800EF2D0[D_801D109C], 30, 0xC00, &pool[j].unk8);
            pool[j].unk8.vx += rand() % 50 - 25;
            pool[j].unk8.vy += rand() % 50 - 25;
            pool[j].unk8.vz += rand() % 50 - 25;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    alive = 0;
    prim->anim = &D_801CEE54;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    work->unk8 = D_800F02C8;
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    for (j = 0; j < D_801D4354_COUNT; j++) {
        if (pool[j].unk0 == id) {
            gte_ldv0(&pool[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(pool[j].unk6);
            prim->frame = pool[j].unk4;
            gte_stlvnl(&work->unk38);
            VectorNormal(&work->unk38, &work->unk28);
            i = -(pool[j].unk6 >> 4);
            work->unk38.vx += work->unk28.vx * i >> 12;
            work->unk38.vy += work->unk28.vy * i >> 12;
            work->unk38.vz += work->unk28.vz * i >> 12;
            gte_SetTransVector(&work->unk38);
            D_801D2D38 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D2D38);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                pool[j].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    pool[j].unk0 = 0;
                } else {
                    alive++;
                    pool[j].unk6 += pool[j].unk6 >> 4;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801A0F78_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return alive == 0 ? 2 : 0;
}

static s32 func_801A1A78(D_801D1F04_Node *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unk10, arg0->unk1C, -arg0->unk10.pad);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801D2D38;
    prim->anim = &D_801CE9C0;
    prim->frame = arg0->unkC;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (prim->nextOffset >> 14) & 2;
}

static s32 func_801A1B54(D_801D1F04_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    MATRIX unused; // never used, but the stack frame only matches the original with it
    BattleEffectPrim *prim;
    D_801D2D54_Struct *spot = &D_801D2D54[arg0->unkE];

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    MulMatrix2(&spot->unk18, &m);
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    func_800C96E4(&arg0->unk10, arg0->unk1C, -arg0->unk10.pad);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801CF1AC;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 4) {
        prim->depth = (arg0->unkC - 4) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801D2D38 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D2D38);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 4;
    arg0->unkC++;
    return (arg0->unkC > 11) * 2;
}

static s32 func_801A1CE8(D_801D1F04_Node *arg0) {
    BattleEffectPrim *prim;
    func_801A1CE8_work *work;
    D_801D5F74_Struct *pool;
    s32 alive;
    s32 id;
    s32 speed;
    s32 i;
    s32 j;

    if (arg0->unkE & 1) {
        pool = D_801D5F74;
    } else {
        pool = D_801D6BF4;
    }
    work = func_800B3698(sizeof(func_801A1CE8_work));
    id = arg0->unk20;
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 3) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < D_801D5F74_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801D5F74_COUNT) {
                break;
            }
            pool[j].unk0 = id;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 640 + 0x80;
            pool[j].unk8 = arg0->unk10;
            work->unk48.vx = rand() % 4096 - 2048;
            work->unk48.vy = rand() % 4096 - 2048;
            work->unk48.vz = rand() % 4096 - 2048;
            VectorNormal(&work->unk48, &work->unk48);
            speed = rand() % 400 + 140;
            pool[j].unk10.vx = speed * work->unk48.vx >> 12;
            pool[j].unk10.vy = speed * work->unk48.vy >> 12;
            pool[j].unk10.vz = speed * work->unk48.vz >> 12;
            pool[j].unk18.vx = rand() % 4096;
            pool[j].unk18.vz = pool[j].unk18.vx >> 1;
            pool[j].unk18.vy = rand() % 390 + 90;
            if (j & 1) {
                pool[j].unk18.vy = -pool[j].unk18.vy;
            }
            pool[j].unk18.pad = rand() % 320 + 80;
        }
    }
    prim = func_800B3698(sizeof(BattleEffectPrim));
    alive = 0;
    prim->dispatch = D_801CFF5C;
    prim->unk08.word = 0;
    work->unk8 = D_800F02C8;
    for (j = 0; j < D_801D5F74_COUNT; j++) {
        if (pool[j].unk0 == id) {
            work->unk0.vx = pool[j].unk18.vx;
            work->unk0.vy = 0;
            work->unk0.vz = pool[j].unk18.vz;
            RotMatrix(&work->unk0, &work->unk28);
            work->unk28.t[0] = pool[j].unk8.vx;
            work->unk28.t[1] = pool[j].unk8.vy;
            work->unk28.t[2] = pool[j].unk8.vz;
            work->unk48.vx = work->unk48.vy = work->unk48.vz = pool[j].unk6;
            ScaleMatrix(&work->unk28, &work->unk48);
            CompMatrix(&work->unk8, &work->unk28, &work->unk28);
            SetRotMatrix(&work->unk28);
            SetTransMatrix(&work->unk28);
            if (pool[j].unk4 >= 6) {
                prim->depth = (pool[j].unk4 - 6) << 9;
                prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
            } else {
                prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK04 | BATTLE_EFFECT_PRIM_FLAG_UNK08;
            }
            D_801D2D38 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D2D38);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                pool[j].unk4++;
                if (pool[j].unk4 >= 14) {
                    pool[j].unk0 = 0;
                } else {
                    alive++;
                    pool[j].unk8.vx += pool[j].unk10.vx;
                    pool[j].unk8.vy += pool[j].unk10.vy;
                    pool[j].unk8.vz += pool[j].unk10.vz;
                    pool[j].unk10.vx -= pool[j].unk10.vx >> 3;
                    pool[j].unk10.vy -= pool[j].unk10.vy >> 3;
                    pool[j].unk10.vz -= pool[j].unk10.vz >> 3;
                    pool[j].unk18.vx += pool[j].unk18.vy;
                    pool[j].unk18.vz += pool[j].unk18.pad;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleEffectPrim));
    func_800B36B8(sizeof(func_801A1CE8_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return alive == 0 ? 2 : 0;
}

static s32 func_801A2270(D_801D1F04_Node *arg0) {
    BattleSpritePrim *prim;
    D_801D1F04_Node *task;
    void *head;

    if (arg0->unk22 > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unk22--;
        return 0;
    }
    func_800C96E4(&arg0->unk10, arg0->unk1C, -arg0->unk10.pad);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801CF000;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    head = D_801D2D38;
    D_801D2D38 = func_800C9E10(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 15) {
        task = func_800B2A84(&D_801D1F04, func_801A1A78);
        task->unkC = 0;
        task->unk10 = arg0->unk10;
        task->unk1C = rand() % 2048 + 0xD00;
        task->unk1A = arg0->unk1A;
        task = func_800B2A84(&D_801D1F04, func_801A1B54);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk10 = arg0->unk10;
        task->unk1C = task->unk1E = (rand() % 2688 + 0x1480) / 3;
        task = func_800B2A84(&D_801D1F04, func_801A1CE8);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk10 = arg0->unk10;
        task->unk20 = D_801D2D48++;
    }
    arg0->unkC++;
    return (prim->nextOffset >> 14) & 2;
}

static s32 func_801A24EC(D_801D1F04_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    MATRIX unused; // never used, but the stack frame only matches the original with it
    BattleEffectPrim *prim;
    D_801D2D54_Struct *spot;

    if (arg0->unk22 > 0) {
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            arg0->unk22--;
        }
        return 0;
    }
    spot = &D_801D2D54[arg0->unkE];
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &m);
    MulMatrix2(&spot->unk18, &m);
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    func_800C96E4(&arg0->unk10, arg0->unk1C, -arg0->unk10.pad);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801D01D4;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 0) {
        prim->depth = arg0->unkC * 409;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801D2D38 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D2D38);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unk18 += arg0->unk1A;
        arg0->unk1A -= arg0->unk1A / 10;
        arg0->unk1C += arg0->unk1E;
        arg0->unk1E -= arg0->unk1E / 5;
        arg0->unkC++;
        return (arg0->unkC > 9) * 2;
    }
    return 0;
}

static s32 func_801A2718(D_801D1F04_Node *arg0) {
    SVECTOR pos;
    VECTOR unused; // never used, but the stack frame only matches the original with it
    VECTOR axis;
    D_801D2D54_Struct *spot;
    D_801D1F04_Node *task;
    D_801D1F04_Node *extra;
    s32 joint;
    s32 count;
    s32 i; // also holds the sound to play, which the match needs

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (!(D_801D2D3C & D_801D2D3C_FLAG_1)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        if (D_801D2D3C & D_801D2D3C_FLAG_4) {
            return 0;
        }
        func_800C2AB0(&D_800EF2D0[D_801D109C], arg0->unk18);
        D_801D2D3C |= D_801D2D3C_FLAG_4;
    }
    if (arg0->unkC == 22) {
        D_801D1094->unk009 = 1;
        D_801D2D3C &= ~D_801D2D3C_FLAG_4;
    }
    if (arg0->unkC == 0) {
        spot = &D_801D2D54[arg0->unkE];
        func_801A00FC(&D_800EF2D0[D_801D109C], 2, &spot->unk8, &pos);
        spot->unk0.vx = pos.vx + (spot->unk8.vx * 350 >> 12);
        spot->unk0.vy = pos.vy + (spot->unk8.vy * 350 >> 12);
        spot->unk0.vz = pos.vz + (spot->unk8.vz * 350 >> 12);
        func_800C6F88(func_800C6EAC(&D_801D1060, &spot->unk8, &axis), &spot->unk18, &axis);
        task = func_800B2A84(&D_801D1F04, func_801A08B0);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk1C = rand() % 640 + 0x600;
        task = func_800B2A84(&D_801D1F04, func_801A09A8);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk18 = rand() % 4096;
        task->unk1C = rand() % 640 + 0x800;
        task = func_800B2A84(&D_801D1F04, func_801A0F78);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk10.pad = D_801D2D48++;
        task = func_800B2A84(&D_801D1F04, func_801A1470);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk10.pad = D_801D2D48++;
        arg0->unk1C = rand() % 640 + 0x780;
    }
    if (arg0->unkC == 1) {
        task = func_800B2A84(&D_801D1F04, func_801A0D44);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk18 = rand() % 4096;
        task->unk1A = rand() % 150 + 110;
        if (task->unk18 & 1) {
            task->unk1A = -task->unk1A;
        }
        task->unk1C = task->unk1E = (rand() % 640 + 0x300) / 4;
        task->unk20 = 0;
        task = func_800B2A84(&D_801D1F04, func_801A0D44);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk18 = rand() % 4096;
        task->unk1A = rand() % 150 + 110;
        task->unk1C = task->unk1E = (rand() % 640 + 0x300) / 4;
        task->unk20 = 0x800;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 5 && !(arg0->unkC & 1)) {
        task = func_800B2A84(&D_801D1F04, func_801A0B48);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk18 = rand() % 4096;
        task->unk1A = rand() % 150 + 110;
        task->unk1C = task->unk1E = arg0->unk1C / 3;
    }
    if (arg0->unkC == 2) {
        count = D_800EF2D0[arg0->unk1A].unk060.mesh->skeleton->count;
        for (i = 0; i < 4; i++) {
            if (count != 0) {
                joint = rand() % count;
            } else {
                joint = 0;
            }
            task = func_800B2A84(&D_801D1F04, func_801A2270);
            task->unkC = 0;
            task->unkE = arg0->unkE;
            func_800B3960(&D_800EF2D0[arg0->unk1A], joint, rand() % 4096, &task->unk10);
            task->unk10.pad = D_800EF2D0[arg0->unk1A].unk026 * 125 >> 8;
            task->unk1A = i;
            task->unk1C = rand() % 640 + 0x600;
            task->unk22 = 0;
            extra = func_800B2A84(&D_801D1F04, func_801A24EC);
            extra->unkC = 0;
            extra->unkE = arg0->unkE;
            extra->unk10 = task->unk10;
            extra->unk18 = rand() % 4096;
            extra->unk1A = rand() % 190 + 185;
            if (extra->unk18 & 1) {
                extra->unk1A = -extra->unk1A;
            }
            extra->unk1C = extra->unk1E = task->unk1C / 5;
            extra->unk22 = task->unk22;
        }
    }
    if (arg0->unkC == 18) {
        func_800BFE1C(D_801D1094->anims->parts);
    }
    if (arg0->unkC == 1) {
        i = 2;
        if (arg0->unkE & 1) {
            i = 1;
        }
        func_800C4764(D_801D0F24, i, 0x80);
    }
    arg0->unkC++;
    return (arg0->unkC > 24) * 2;
}

static s32 func_801A3040(D_801D6CE0_Node *arg0) {
    D_801D1F04_Node *task;

    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && !(D_801D2D3C & D_801D2D3C_FLAG_4)) {
        if (arg0->unkC == 0) {
            func_800C2AB0(&D_800EF2D0[D_801D109C], 2);
            task = func_800B2A84(&D_801D1F04, func_801A0278);
            task->unkE = 8;
            task->unkC = 0;
            task->unk18 = 0x800;
            D_801D7B94 = D_801D7B98;
        }
        if (arg0->unkC == 2) {
            func_800C00D8(D_801D1094->anims->parts, D_801D1094->anims->unk010);
        }
        arg0->unkC++;
        if (arg0->unkC >= 14) {
            D_801D2D3C |= D_801D2D3C_FLAG_2;
            D_801D1094->unk009 = 1;
            return 2;
        }
    }
    return 0;
}

static s32 func_801A3184(D_801D1F04_Node *arg0) {
    D_801D1F04_Node *task;
    s32 i;

    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        if (arg0->unkC == 0) {
            func_800B3B54(&D_800EF2D0[D_801D109C], &D_801D4334, &D_801A36F4);
            func_800C2AB0(&D_800EF2D0[D_801D109C], 1);
            task = func_800B2A84(&D_801D1F04, func_801A01C8);
            task->unkE = 8;
            task->unkC = 0;
            task->unk18 = 0x800;
            task = func_800B2A84(&D_801D1F04, func_801A0564);
            task->unkC = 0;
            D_801D7B94 = 999999;
            for (i = 0; i < D_801D7874_COUNT; i++) {
                D_801D7874[i].unk0 = 0;
            }
        }
        arg0->unkC++;
        if (arg0->unkC >= 7) {
            D_801D2D3C |= D_801D2D3C_FLAG_1;
            D_801D1094->unk009 = 1;
            return 2;
        }
    }
    return 0;
}

s32 func_801A32F4(D_801D6CE0_Node *arg0) {
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (!(D_801D2D3C & D_801D2D3C_FLAG_1)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        if (arg0->unkE < 9) {
            D_801D1094->unk008 = 2;
            D_801D1094->unk009 = 0;
            func_801A33D8();
        } else {
            D_801D1094->unk008 = 1;
            D_801D1094->unk009 = 0;
            func_801A33D8();
        }
    }
    if (D_801D1094->unk009 == 1) {
        arg0->unkC = -1;
        arg0->unkE++;
    }
    arg0->unkC++;
    return arg0->unkE >= 10 ? 2 : 0;
}

void func_801A33D8(void) {
    D_801D6CE0_Node *task;
    D_801D1F04_Node *node;
    s32 i;

    switch (D_801D1094->unk008) {
    case 0:
        func_800B2A00(&D_801D10E4, D_801D10A4, sizeof(D_801D6CE0_Node), D_801D10A4_COUNT);
        task = func_800B2A84(&D_801D10E4, func_801A3620);
        task->unkC = 0;
        func_800B2A00(&D_801D1F04, D_801D10F4, sizeof(D_801D1F04_Node), D_801D10F4_COUNT);
        func_800B2A00(&D_801D2D24, D_801D1F14, sizeof(D_801D1F04_Node), D_801D10F4_COUNT);
        node = func_800B2A84(&D_801D2D24, func_801A3184);
        node->unkC = 0;
        D_801D2D3C = 0;
        D_801D2D40 = 0;
        D_801D2D44 = 0;
        D_801D2D48 = 0;
        D_801D7B98 = 0;
        for (i = 0; i < D_801D4354_COUNT; i++) {
            D_801D4354[i].unk0 = D_801D5164[i].unk0 = 0;
        }
        for (i = 0; i < D_801D5F74_COUNT; i++) {
            D_801D5F74[i].unk0 = D_801D6BF4[i].unk0 = 0;
        }
        func_800C3704();
        func_800BB084(D_801A5AC0);
        break;
    case 1:
        task = func_800B2A84(&D_801D10E4, func_801A3040);
        task->unkC = 0;
        break;
    case 2:
        node = func_800B2A84(&D_801D2D24, func_801A2718);
        if (node != NULL) {
            node->unkC = 0;
            node->unk18 = D_801D2D40 + 3;
            node->unkE = D_801D2D44 % D_801D10F4_COUNT;
            D_801D2D44++;
            node->unk1A = D_801D1094->anims->parts->half[0].unk0;
            D_801D2D40 = D_801D2D40 < 2 ? D_801D2D40 + 1 : 0;
        }
        break;
    }
}

static s32 func_801A3620(D_801D6CE0_Node *arg0) {
    s32 count;
    s32 count2;

    D_801D2D38 = (arg0->unkC & 1) ? D_801D2D34 + 0xE000 : D_801D2D34;
    count = func_800B2B68(&D_801D2D24);
    count2 = func_800B2B68(&D_801D1F04);
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        D_801D7B98++;
    }
    arg0->unkC++;
    if (count2 != 0 || count != 0 || !(D_801D2D3C & D_801D2D3C_FLAG_2)) {
        return 0;
    }
    return 2;
}
