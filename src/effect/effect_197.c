/**
 * @file effect_197.c
 * @brief Shot - Armor Shot
 */
#include "common.h"
#include "effect/effect_197.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object14.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/gte_func_801ABBD8.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"


extern void *D_801E96D8;

extern func_800B2A84_List D_801E96C4;

extern func_800B2A84_List D_801E7A84;

extern EffectAnimSet *D_801E7A34;

extern u8 D_801A6770[];

void func_801A401C(void);

#define D_801EC914_COUNT 5

#define D_801EC914_JOINT_COUNT 4

extern s32 D_801ECC34;

extern MATRIX D_801ECBB4[D_801EC914_JOINT_COUNT];

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ MATRIX unk4[D_801EC914_JOINT_COUNT];
} D_801EC914_Struct; /* 0x84 */

extern D_801EC914_Struct D_801EC914[D_801EC914_COUNT];

extern s32 D_801E7A3C;

extern u32 D_801E7A20[D_801EC914_COUNT];

static void func_801A04A0(BattleEffectSlot *arg0);

static void func_801A0418(struct EffectAttachment *arg0, MATRIX *arg1);

static void func_801A0390(struct EffectAttachment *arg0, MATRIX *arg1);

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801A04A0_work;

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
} D_801E88A4_Node; /* 0x24 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801E7A84_Node;

static s32 func_801A423C(D_801E7A84_Node *arg0);

extern u8 *D_801E96D4;

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801A0150_unk078;

static void func_801A0098(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801D6CE0_Node; /* 0x10 */

extern func_800B2A84_List D_801E88A4;

extern func_800B3B54_arg2 D_801A43A4;

extern struct EffectMesh D_801EACD4;

#define D_801E96DC_FLAG_1 0x1

#define D_801E96DC_FLAG_2 0x2

#define D_801E96DC_FLAG_4 0x4

extern s32 D_801E96DC;

extern s32 D_801ECC38;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801EACF4_Struct; /* 0x18 */

#define D_801EACF4_COUNT 150

extern D_801EACF4_Struct D_801EACF4[D_801EACF4_COUNT];

extern D_801EACF4_Struct D_801EBB04[D_801EACF4_COUNT];

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ VECTOR unk28;
    /** 0x38 */ VECTOR unk38;
} func_801A2444_work; /* 0x48 */

extern BattleSpriteAnim D_801DFD90;

#define D_801E7A44_COUNT 4
#define D_801E7A94_COUNT 100
#define D_801E96F4_COUNT 100
#define D_801ECC44_COUNT 8
#define D_801ECC44_POINT_COUNT 24

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ VECTOR unk8;
    /** 0x18 */ MATRIX unk18;
} D_801E96F4_Struct; /* 0x38 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10[3];
    /** 0x28 */ SVECTOR unk28[D_801ECC44_POINT_COUNT];
} D_801ECC44_Struct; /* 0xE8 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ MATRIX unk28;
    /** 0x48 */ MATRIX unk48;
    /** 0x68 */ VECTOR unk68;
    /** 0x78 */ VECTOR unk78;
    /** 0x88 */ VECTOR unk88;
} func_801A1EAC_work; /* 0x98 */

extern BattleSpriteAnim D_801E00F0;
extern BattleSpriteAnim D_801E029C;
extern s32 D_801E0394[];
extern s32 D_801E1464[];
extern s32 D_801E1974[];
extern s32 D_801E392C[];
extern s32 D_801E47FC[];
extern s32 D_801E4BEC[];
extern s32 D_801E5914[];
extern s32 D_801E5FBC[];
extern s32 D_801E7204[];
extern u8 D_801E78AC[];
extern VECTOR D_801E79F0;
extern VECTOR D_801E7A00;
extern VECTOR D_801E7A10;
extern D_801E7A84_Node D_801E7A44[D_801E7A44_COUNT];
extern D_801E88A4_Node D_801E7A94[D_801E7A94_COUNT];
extern D_801E88A4_Node D_801E88B4[D_801E7A94_COUNT];
extern s32 D_801E96E0;
extern s32 D_801E96E4;
extern s32 D_801E96E8;
extern s32 D_801E96EC;
extern D_801E96F4_Struct D_801E96F4[D_801E96F4_COUNT];
extern D_801ECC44_Struct D_801ECC44[D_801ECC44_COUNT];

static s32 func_801A3C84(D_801D6CE0_Node *arg0);
static s32 func_801A3DC8(D_801E88A4_Node *arg0);
static s32 func_801A4294(D_801E7A84_Node *arg0);
static s32 func_801A0904(D_801E88A4_Node *arg0);
static s32 func_801A0AC4(D_801E88A4_Node *arg0);
static s32 func_801A0C88(D_801E88A4_Node *arg0);
static s32 func_801A0DF4(D_801E88A4_Node *arg0);
static s32 func_801A13F8(D_801E88A4_Node *arg0);
static s32 func_801A16EC(D_801E88A4_Node *arg0);
static s32 func_801A194C(D_801E88A4_Node *arg0);
static s32 func_801A1B18(D_801E88A4_Node *arg0);
static s32 func_801A1D30(D_801E88A4_Node *arg0);
static s32 func_801A1EAC(D_801E88A4_Node *arg0);
static s32 func_801A2998(D_801E88A4_Node *arg0);
static s32 func_801A2C78(D_801E88A4_Node *arg0);
s32 func_801A3064(D_801E88A4_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801E96D4 = D_801A6770;
    D_801E7A34 = arg0;
    D_801E7A3C = arg0->slot;
    func_801A401C();
    return &D_801E7A84;
}

static u32 func_801A0044(BattleEffectSlot *arg0) {
    s32 height;

    height = arg0->unk026;
    if (height > 0x1100) {
        height = 0x1100;
    }
    if (height < 0x600) {
        height = 0x600;
    }
    return height;
}

static void func_801A0074(MATRIX *arg0) {
    // The first eight elements are cleared as four packed words.
    *(s32 *)&arg0->m[0][0] = *(s32 *)&arg0->m[0][2] = *(s32 *)&arg0->m[1][1] = *(s32 *)&arg0->m[2][0] = 0;
    arg0->m[0][0] = arg0->m[1][1] = arg0->m[2][2] = ONE;
}

static void func_801A0098(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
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

static void func_801A0150(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    MATRIX mtx;

    if (arg0->unk078 != NULL) {
        func_801A0098(arg0->unk078, arg1, arg2, arg3);
        CompMatrix(&arg0->mtx, &((func_801A0150_unk078 *)arg0->unk078)->unk24, &mtx);
        ApplyMatrixLV(&mtx, arg2, arg2);
        VectorNormal(arg2, arg2);
        ApplyMatrixSV(&mtx, arg3, arg3);
        arg3->vx += mtx.t[0];
        arg3->vy += mtx.t[1];
        arg3->vz += mtx.t[2];
    }
}

static s32 func_801A021C(D_801E88A4_Node *arg0) {
    func_800C6DB4(arg0->unk18 / arg0->unkE * arg0->unkC, 0);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    return ++arg0->unkC >= arg0->unkE ? 2 : 0;
}

static s32 func_801A02CC(D_801E88A4_Node *arg0) {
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

static void func_801A0390(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        arg1[i] = joints[i].mtx;
    }
}

static void func_801A0418(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        joints[i].mtx = arg1[i];
    }
}

static void func_801A04A0(BattleEffectSlot *arg0) {
    func_801A04A0_work *work;
    struct EffectAttachment *attach;

    work = func_800B3698(sizeof(func_801A04A0_work));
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
        CompMatrix(&work->unk0, &((func_801A0150_unk078 *)arg0->unk078)->unk24, &work->unk0);
        func_800BD1B4(attach, &work->unk0);
        D_800FA5F0 = func_800BB1B4(attach->mesh, &work->unk20, D_800FA5E8->ot, 4, D_800FA5F0);
    }
    func_800B36B8(sizeof(func_801A04A0_work));
}

static s32 func_801A05B8(D_801E88A4_Node *arg0) {
    u32 colour;
    s32 current;
    s32 count;
    s32 i;

    current = (s16)(arg0->unkC % D_801EC914_COUNT);
    D_801EC914[current].unk0 = 1;
    func_801A0390(D_800EF2D0[D_801E7A3C].unk078, D_801EC914[current].unk4);
    func_801A0390(D_800EF2D0[D_801E7A3C].unk078, D_801ECBB4);
    current = arg0->unkC - 1;
    colour = *(u32 *)&D_800EF2D0[D_801E7A3C].unk028;
    if (current < 0) {
        current = 0;
    } else {
        current %= D_801EC914_COUNT;
    }
    if (arg0->unkC < D_801ECC34) {
        count = D_801EC914_COUNT;
    } else {
        count = D_801EC914_COUNT - (arg0->unkC - D_801ECC34);
    }
    for (i = 0; i < count; i++) {
        if (D_801EC914[current].unk0 == 0) {
            break;
        }
        func_801A0418(D_800EF2D0[D_801E7A3C].unk078, D_801EC914[current].unk4);
        *(u32 *)&D_800EF2D0[D_801E7A3C].unk028 = D_801E7A20[i];
        current--;
        func_801A04A0(&D_800EF2D0[D_801E7A3C]);
        if (current < 0) {
            current = D_801EC914_COUNT - 1;
        }
    }
    func_801A0418(D_800EF2D0[D_801E7A3C].unk078, D_801ECBB4);
    *(u32 *)&D_800EF2D0[D_801E7A3C].unk028 = colour;
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    return ++arg0->unkC >= D_801ECC34 + D_801EC914_COUNT ? 2 : 0;
}

static s32 func_801A0904(D_801E88A4_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    MATRIX unused; // never used, but the stack frame only matches the original with it
    BattleEffectPrim *prim;
    D_801E96F4_Struct *spot = &D_801E96F4[arg0->unkE];

    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = 0;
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
    prim->dispatch = D_801E392C;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 2) {
        prim->depth = (arg0->unkC - 2) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801E96D8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801E96D8);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 3;
    arg0->unkC++;
    return (arg0->unkC > 9) * 2;
}

static s32 func_801A0AC4(D_801E88A4_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    MATRIX unused; // never used, but the stack frame only matches the original with it
    BattleEffectPrim *prim;
    D_801E96F4_Struct *spot = &D_801E96F4[arg0->unkE];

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
    prim->dispatch = D_801E5FBC;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 6) {
        prim->depth = (arg0->unkC - 6) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801E96D8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801E96D8);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 5;
    arg0->unkC++;
    return (arg0->unkC > 13) * 2;
}

static s32 func_801A0C88(D_801E88A4_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    MATRIX unused; // never used, but the stack frame only matches the original with it
    BattleEffectPrim *prim;
    D_801E96F4_Struct *spot = &D_801E96F4[arg0->unkE];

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
    prim->dispatch = D_801E47FC;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 2) {
        prim->depth = (arg0->unkC - 2) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801E96D8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801E96D8);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC > 9) * 2;
}

static s32 func_801A0DF4(D_801E88A4_Node *arg0) {
    D_801EACF4_Struct *pool;
    BattleSpritePrim *prim;
    func_801A2444_work *work;
    s32 alive;
    s32 id;
    s32 i; // also holds the distance to move a sprite along its view direction, which the match needs
    s32 j;

    if (arg0->unkE & 1) {
        pool = D_801EACF4;
    } else {
        pool = D_801EBB04;
    }
    work = func_800B3698(sizeof(func_801A2444_work));
    id = arg0->unkE + 1;
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 4) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < D_801EACF4_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801EACF4_COUNT) {
                break;
            }
            pool[j].unk0 = id;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 640 + 0x320;
            func_800B3960(&D_800EF2D0[D_801E7A3C], 29, 0xC00, &pool[j].unk8);
            pool[j].unk8.vx += rand() % 50 - 25;
            pool[j].unk8.vy += rand() % 50 - 25;
            pool[j].unk8.vz += rand() % 50 - 25;
            j++;
            pool[j].unk0 = id;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 640 + 0x320;
            func_800B3960(&D_800EF2D0[D_801E7A3C], 30, 0xC00, &pool[j].unk8);
            pool[j].unk8.vx += rand() % 50 - 25;
            pool[j].unk8.vy += rand() % 50 - 25;
            pool[j].unk8.vz += rand() % 50 - 25;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    alive = 0;
    prim->anim = &D_801E00F0;
    prim->flags = 0;
    work->unk8 = D_800F02C8;
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    for (j = 0; j < D_801EACF4_COUNT; j++) {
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
            D_801E96D8 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801E96D8);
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
    func_800B36B8(sizeof(func_801A2444_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return alive == 0 ? 2 : 0;
}

static s32 func_801A13F8(D_801E88A4_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    MATRIX turn;
    VECTOR scale;
    VECTOR unused; // never used, but the stack frame only matches the original with it
    VECTOR axis;
    BattleEffectPrim *prim;
    D_801E96F4_Struct *spot = &D_801E96F4[arg0->unkE];

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    func_800C6F88(func_800C6EAC(&D_801E79F0, &spot->unk8, &axis), &turn, &axis);
    MulMatrix2(&turn, &m);
    m.t[0] = spot->unk0.vx;
    m.t[1] = spot->unk0.vy;
    m.t[2] = spot->unk0.vz;
    scale.vx = scale.vy = arg0->unk1C;
    scale.vz = (arg0->unk20 << 12) / 6000;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801E0394;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 4) {
        prim->depth = (arg0->unkC - 4) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801E96D8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801E96D8);
    rot.vx = spot->unk0.vx + (arg0->unk20 * spot->unk8.vx >> 12);
    rot.vy = spot->unk0.vy + (arg0->unk20 * spot->unk8.vy >> 12);
    rot.vz = spot->unk0.vz + (arg0->unk20 * spot->unk8.vz >> 12);
    rot.pad = rand() % 768 + 0x800;
    func_800C96E4(&rot, rot.pad, -(rot.pad >> 3));
    prim->dispatch = D_801E1464;
    D_801E96D8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801E96D8);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 4) {
        arg0->unk20 += arg0->unk22;
    }
    arg0->unkC++;
    return (arg0->unkC > 11) * 2;
}

static s32 func_801A16EC(D_801E88A4_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    MATRIX turn;
    VECTOR scale;
    VECTOR unused; // never used, but the stack frame only matches the original with it
    VECTOR axis;
    BattleEffectPrim *prim;
    D_801E96F4_Struct *spot;

    if (arg0->unk10.pad > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unk10.pad--;
        return 0;
    }
    spot = &D_801E96F4[arg0->unkE];
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &m);
    func_800C6F88(func_800C6EAC(&D_801E79F0, &spot->unk8, &axis), &turn, &axis);
    MulMatrix2(&turn, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = arg0->unk1C;
    scale.vz = arg0->unk20;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801E7204;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 4) {
        prim->depth = (arg0->unkC - 4) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801E96D8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801E96D8);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1A -= arg0->unk1A / 10;
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 4;
    arg0->unkC++;
    return (arg0->unkC > 11) * 2;
}

static s32 func_801A194C(D_801E88A4_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    MATRIX turn;
    VECTOR scale;
    VECTOR unused; // never used, but the stack frame only matches the original with it
    VECTOR axis;
    BattleEffectPrim *prim;
    D_801E96F4_Struct *spot = &D_801E96F4[arg0->unkE];

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &m);
    func_800C6F88(func_800C6EAC(&D_801E7A00, &spot->unk8, &axis), &turn, &axis);
    MulMatrix2(&turn, &m);
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    func_800C96E4(&arg0->unk10, arg0->unk1C, -arg0->unk10.pad);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801E4BEC;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 2) {
        prim->depth = (arg0->unkC - 2) << 10;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801E96D8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801E96D8);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 4;
    arg0->unkC++;
    return (arg0->unkC > 5) * 2;
}

static s32 func_801A1B18(D_801E88A4_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    MATRIX turn;
    VECTOR scale;
    VECTOR unused; // never used, but the stack frame only matches the original with it
    VECTOR axis;
    BattleEffectPrim *prim;
    D_801E96F4_Struct *spot = &D_801E96F4[arg0->unkE];

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &m);
    func_800C6F88(func_800C6EAC(&D_801E79F0, &spot->unk8, &axis), &turn, &axis);
    MulMatrix2(&turn, &m);
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    func_800C96E4(&arg0->unk10, arg0->unk1C, -arg0->unk10.pad);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801E5914;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 6) {
        prim->depth = (arg0->unkC - 6) * 682;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801E96D8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801E96D8);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1A -= arg0->unk1A / 16;
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 4;
    arg0->unkC++;
    return (arg0->unkC > 11) * 2;
}

static s32 func_801A1D30(D_801E88A4_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    MATRIX unused; // never used, but the stack frame only matches the original with it
    VECTOR scale;
    VECTOR unused2;
    VECTOR unused3;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    func_800C96E4(&arg0->unk10, arg0->unk1C, -arg0->unk10.pad);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801E1974;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 6) {
        prim->depth = (arg0->unkC - 6) * 682;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801E96D8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801E96D8);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 3;
    arg0->unkC++;
    return (arg0->unkC > 11) * 2;
}

static s32 func_801A1EAC(D_801E88A4_Node *arg0) {
    D_801EACF4_Struct *pool;
    BattleSpritePrim *prim;
    func_801A1EAC_work *work;
    s32 id;
    s32 alive;
    s32 amount;
    s32 i;
    s32 j;

    if (arg0->unkE & 1) {
        pool = D_801EACF4;
    } else {
        pool = D_801EBB04;
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    work = func_800B3698(sizeof(func_801A1EAC_work));
    alive = 0;
    prim->anim = &D_801E029C;
    prim->flags = BATTLE_SPRITE_FLAG_NO_ROLL | BATTLE_SPRITE_FLAG_UV_INSET;
    work->unk0.vx = 0;
    work->unk0.vy = 0;
    work->unk0.vz = 0;
    RotMatrixYXZ(&work->unk0, &work->unk8);
    work->unk8.t[0] = arg0->unk10.vx;
    work->unk8.t[1] = arg0->unk10.vy;
    work->unk8.t[2] = arg0->unk10.vz;
    CompMatrix(&D_800F02C8, &work->unk8, &work->unk8);
    SetRotMatrix(&work->unk8);
    SetTransMatrix(&work->unk8);
    id = arg0->unkE + 1;
    work->unk68.vx = work->unk68.vz = ONE;
    for (i = 0; i < D_801EACF4_COUNT; i++) {
        if (pool[i].unk0 == id) {
            func_801A0074(&work->unk28);
            work->unk28.t[0] = pool[i].unk8.vx;
            work->unk28.t[1] = pool[i].unk8.vy;
            work->unk28.t[2] = pool[i].unk8.vz;
            work->unk68.vy = pool[i].unk6;
            ScaleMatrix(&work->unk28, &work->unk68);
            work->unk78.vx = pool[i].unk10.vx;
            work->unk78.vy = pool[i].unk10.vy;
            work->unk78.vz = pool[i].unk10.vz;
            VectorNormal(&work->unk78, &work->unk78);
            func_800C6F88(func_800C6EAC(&D_801E7A10, &work->unk78, &work->unk88), &work->unk48, &work->unk88);
            MulMatrix2(&work->unk48, &work->unk28);
            CompMatrix(&work->unk8, &work->unk28, &work->unk28);
            SetRotMatrix(&work->unk28);
            SetTransMatrix(&work->unk28);
            prim->frame = pool[i].unk4;
            D_801E96D8 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801E96D8);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                pool[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    pool[i].unk0 = 0;
                } else {
                    alive++;
                    pool[i].unk8.vx += pool[i].unk10.vx;
                    pool[i].unk8.vy += pool[i].unk10.vy;
                    pool[i].unk8.vz += pool[i].unk10.vz;
                    pool[i].unk10.vx -= pool[i].unk10.vx >> 2;
                    pool[i].unk10.vy -= pool[i].unk10.vy >> 2;
                    pool[i].unk10.vz -= pool[i].unk10.vz >> 2;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_801A1EAC_work));
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    work = func_800B3698(sizeof(func_801A1EAC_work));
    if (arg0->unkC >= 0 && arg0->unkC < 3) {
        for (i = 0; i < 8; i++) {
            for (j = 0; j < D_801EACF4_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801EACF4_COUNT) {
                break;
            }
            pool[j].unk0 = id;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 4096 + 0x1400;
            work->unk68.vx = rand() % 4096 - 0x800;
            work->unk68.vy = rand() % 4096 - 0x800;
            work->unk68.vz = rand() % 4096 - 0x800;
            VectorNormal(&work->unk68, &work->unk68);
            amount = rand() % 400 + 300;
            pool[j].unk8.vx = amount * work->unk68.vx >> 12;
            pool[j].unk8.vy = amount * work->unk68.vy >> 12;
            pool[j].unk8.vz = amount * work->unk68.vz >> 12;
            amount = rand() % 260 + 220;
            pool[j].unk10.vx = amount * work->unk68.vx >> 12;
            pool[j].unk10.vy = amount * work->unk68.vy >> 12;
            pool[j].unk10.vz = amount * work->unk68.vz >> 12;
        }
    }
    func_800B36B8(sizeof(func_801A1EAC_work));
    arg0->unkC++;
    if (arg0->unkC < 4 || alive != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A2444(D_801E88A4_Node *arg0) {
    D_801EACF4_Struct *pool;
    BattleSpritePrim *prim;
    func_801A2444_work *work;
    s32 alive;
    s32 count;
    s32 joint;
    s32 id;
    s32 i; // also holds the distance to move a sprite along its view direction, which the match needs
    s32 j;

    if (arg0->unkE & 1) {
        pool = D_801EACF4;
    } else {
        pool = D_801EBB04;
    }
    work = func_800B3698(sizeof(func_801A2444_work));
    id = arg0->unkE + 1;
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 3) {
        count = D_800EF2D0[arg0->unk1A].unk060.mesh->skeleton->count;
        for (i = 0; i < 3; i++) {
            for (j = 0; j < D_801EACF4_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801EACF4_COUNT) {
                break;
            }
            pool[j].unk0 = id;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 2560 + 0x580;
            if (count != 0) {
                joint = rand() % count;
            } else {
                joint = 0;
            }
            func_800B3960(&D_800EF2D0[arg0->unk1A], joint, rand() % 4096, &pool[j].unk8);
            pool[j].unk8.vx += rand() % 1000 - 500;
            pool[j].unk8.vy += rand() % 1000 - 500;
            pool[j].unk8.vz += rand() % 1000 - 500;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    alive = 0;
    prim->anim = &D_801DFD90;
    prim->flags = 0;
    work->unk8 = D_800F02C8;
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    i = -arg0->unk10.pad;
    for (j = 0; j < D_801EACF4_COUNT; j++) {
        if (pool[j].unk0 == id) {
            gte_ldv0(&pool[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(pool[j].unk6);
            prim->frame = pool[j].unk4;
            gte_stlvnl(&work->unk38);
            VectorNormal(&work->unk38, &work->unk28);
            work->unk38.vx += work->unk28.vx * i >> 12;
            work->unk38.vy += work->unk28.vy * i >> 12;
            work->unk38.vz += work->unk28.vz * i >> 12;
            gte_SetTransVector(&work->unk38);
            D_801E96D8 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801E96D8);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                pool[j].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    pool[j].unk0 = 0;
                } else {
                    alive++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801A2444_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return alive == 0 ? 2 : 0;
}

static s32 func_801A2998(D_801E88A4_Node *arg0) {
    D_801EACF4_Struct *pool;
    D_801ECC44_Struct *trail;
    BattleSpritePrim *prim;
    s32 id;
    s32 alive;
    s32 i;
    s32 j;

    trail = &D_801ECC44[arg0->unkE];
    if (arg0->unk10.pad & 1) {
        pool = D_801EACF4;
    } else {
        pool = D_801EBB04;
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    alive = 0;
    prim->anim = &D_801DFD90;
    prim->flags = 0;
    id = arg0->unk10.pad + 1;
    for (i = 0; i < D_801EACF4_COUNT; i++) {
        if (pool[i].unk0 == id) {
            prim->frame = (pool[i].unk4 << 1) + 1;
            func_800C96E4(&pool[i].unk8, pool[i].unk6, -(pool[i].unk6 >> 4));
            D_801E96D8 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801E96D8);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                pool[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    pool[i].unk0 = 0;
                } else {
                    alive++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    if (arg0->unk1A >= 3) {
        arg0->unk1A--;
    }
    if (arg0->unk18 < D_801ECC44_POINT_COUNT) {
        for (i = arg0->unk18; i >= arg0->unk18 - arg0->unk1A; i--) {
            for (j = 0; j < D_801EACF4_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801EACF4_COUNT) {
                break;
            }
            pool[j].unk0 = id;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 512 + 0x480;
            pool[j].unk8 = trail->unk28[i];
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || alive != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A2C78(D_801E88A4_Node *arg0) {
    VECTOR dir;
    MATRIX unused[2]; // never used, but the stack frame only matches the original with these two
    SVECTOR unused2;
    D_801ECC44_Struct *trail;
    D_801E88A4_Node *task;
    func_800C71D8_arg1 *work;
    s32 i; // also holds the joint and the distance to it, which the match needs

    trail = &D_801ECC44[arg0->unk18];
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        i = D_800EF2D0[arg0->unk1A].unk060.mesh->skeleton->count;
        if (i != 0) {
            i = rand() % i;
        }
        func_800B3960(&D_800EF2D0[arg0->unk1A], i, rand() % 4096, &trail->unk0);
        dir.vx = trail->unk0.vx - arg0->unk10.vx;
        dir.vy = trail->unk0.vy - arg0->unk10.vy;
        dir.vz = trail->unk0.vz - arg0->unk10.vz;
        VectorNormal(&dir, &dir);
        i = rand() % 2500 + 1500;
        trail->unk8.vx = trail->unk0.vx + (i * dir.vx >> 12);
        trail->unk8.vy = trail->unk0.vy - ((rand() % 1200 + 500) >> 1);
        trail->unk8.vz = trail->unk0.vz + (i * dir.vz >> 12);
        trail->unk10[0] = trail->unk0;
        trail->unk10[1].vx = (trail->unk0.vx + trail->unk8.vx) >> 1;
        trail->unk10[1].vy = (s16)(((trail->unk0.vy + trail->unk8.vy) >> 1) - 500) - rand() % 1200;
        trail->unk10[1].vz = (trail->unk0.vz + trail->unk8.vz) >> 1;
        trail->unk10[2] = trail->unk8;
        work = func_800B3698(sizeof(func_800C71D8_arg1));
        func_800C7134(3, trail->unk10, work->unk0);
        for (i = 0; i < D_801ECC44_POINT_COUNT; i++) {
            func_800C71D8(3, work, &trail->unk28[i], (i << 12) / (D_801ECC44_POINT_COUNT - 1));
        }
        func_800B36B8(sizeof(func_800C71D8_arg1));
    }
    if (arg0->unkC == 0) {
        task = func_800B2A84(&D_801E88A4, func_801A2998);
        task->unkC = 0;
        task->unkE = arg0->unk18;
        task->unk18 = 0;
        task->unk1A = 5;
        task->unk10.pad = D_801E96E8++;
    }
    arg0->unkC++;
    return (arg0->unkC > 9) * 2;
}

#ifdef NON_MATCHING
s32 func_801A3064(D_801E88A4_Node *arg0) {
    SVECTOR pos;
    VECTOR dir;
    VECTOR axis;
    D_801E96F4_Struct *spot;
    D_801E88A4_Node *task;
    D_801E88A4_Node *extra;
    s32 value; // the distance to the target, then a scale, and then the sound to play, which the match needs
    s32 scale;
    s32 step;
    s32 i;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (!(D_801E96DC & D_801E96DC_FLAG_1)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        if (D_801E96DC & D_801E96DC_FLAG_4) {
            return 0;
        }
        func_800C2AB0(&D_800EF2D0[D_801E7A3C], arg0->unk18);
        D_801E96DC |= D_801E96DC_FLAG_4;
    }
    if (arg0->unkC == 22) {
        D_801E7A34->unk009 = 1;
        D_801E96DC &= ~D_801E96DC_FLAG_4;
    }
    if (arg0->unkC == 0) {
        spot = &D_801E96F4[arg0->unkE];
        func_801A0150(&D_800EF2D0[D_801E7A3C], 2, &dir, &pos);
        spot->unk0.vx = pos.vx + (dir.vx * 350 >> 12);
        spot->unk0.vy = pos.vy + (dir.vy * 350 >> 12);
        spot->unk0.vz = pos.vz + (dir.vz * 350 >> 12);
        func_800C6F88(func_800C6EAC(&D_801E79F0, &dir, &axis), &spot->unk18, &axis);
        func_800C6DEC(&D_800EF2D0[arg0->unk1A], &arg0->unk10);
        if (arg0->unk10.vy > spot->unk0.vy) {
            arg0->unk10.vy = spot->unk0.vy;
        }
        spot->unk8.vx = arg0->unk10.vx - spot->unk0.vx;
        spot->unk8.vy = arg0->unk10.vy - spot->unk0.vy;
        spot->unk8.vz = arg0->unk10.vz - spot->unk0.vz;
        value = SquareRoot0(VectorNormal(&spot->unk8, &spot->unk8));
        arg0->unk10.pad = D_800EF2D0[arg0->unk1A].unk026 * 125 >> 8;
        arg0->unk1C = func_801A0044(&D_800EF2D0[arg0->unk1A]) * 125 >> 8;
        task = func_800B2A84(&D_801E88A4, func_801A0904);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk18 = rand() % 4096;
        task->unk1C = task->unk1E = (rand() % 896 + 0xA80) / 3;
        task = func_800B2A84(&D_801E88A4, func_801A0AC4);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk18 = rand() % 4096;
        task->unk1C = task->unk1E = (rand() % 512 + 0xA00) / 3;
        task = func_800B2A84(&D_801E88A4, func_801A0C88);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk18 = rand() % 4096;
        task->unk1C = rand() % 1152 + 0x980;
        task = func_800B2A84(&D_801E88A4, func_801A0DF4);
        task->unkC = 0;
        task->unkE = D_801E96E8++;
        step = value / 6;
        for (i = 1; i < 6; i++) {
            extra = func_800B2A84(&D_801E88A4, func_801A16EC);
            extra->unkC = 0;
            extra->unkE = arg0->unkE;
            extra->unk10 = spot->unk0;
            extra->unk10.vx += step * i * spot->unk8.vx >> 12;
            extra->unk10.vy += step * i * spot->unk8.vy >> 12;
            extra->unk10.vz += step * i * spot->unk8.vz >> 12;
            extra->unk10.pad = i - 1;
            extra->unk18 = rand() % 4096;
            extra->unk1A = rand() % 220 + 120;
            scale = ONE - rsin((i << 9) / 5);
            extra->unk1C = extra->unk1E = ((rand() % 896 + 0xE00) * scale >> 12) / 3;
            extra->unk20 = rand() % 1536 + 0x1100;
        }
        task = func_800B2A84(&D_801E88A4, func_801A13F8);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk1C = 0x480;
        task->unk20 = task->unk22 = value / 2;
    }
    if (arg0->unkC == 1) {
        task = func_800B2A84(&D_801E88A4, func_801A194C);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk10 = arg0->unk10;
        task->unk18 = rand() % 4096;
        value = rand() % 640;
        task->unk1C = task->unk1E = (value + 0x500) / 3;
        extra = func_800B2A84(&D_801E88A4, func_801A1B18);
        extra->unkC = 0;
        extra->unkE = arg0->unkE;
        extra->unk10 = task->unk10;
        extra->unk18 = rand() % 4096;
        extra->unk1A = rand() % 260 + 160;
        extra->unk1C = extra->unk1E = (value + 0x800) / 4;
    }
    if (arg0->unkC == 6) {
        task = func_800B2A84(&D_801E88A4, func_801A1D30);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk10 = arg0->unk10;
        task->unk18 = rand() % 4096;
        value = (arg0->unk1C << 12) / 2400;
        task->unk1C = task->unk1E = ((rand() % 1152 + 0xA00) * value >> 12) / 3;
        task = func_800B2A84(&D_801E88A4, func_801A1EAC);
        task->unkC = 0;
        task->unkE = D_801E96E8++;
        task->unk10 = arg0->unk10;
        task = func_800B2A84(&D_801E88A4, func_801A2444);
        task->unkC = 0;
        task->unkE = D_801E96E8++;
        task->unk10.pad = arg0->unk10.pad;
        task->unk1A = arg0->unk1A;
        task = func_800B2A84(&D_801E88A4, func_801A2C78);
        task->unkC = 0;
        task->unk10 = arg0->unk10;
        task->unk18 = D_801E96EC++ % D_801ECC44_COUNT;
        task->unk1A = arg0->unk1A;
        task = func_800B2A84(&D_801E88A4, func_801A2C78);
        task->unkC = 0;
        task->unk10 = arg0->unk10;
        task->unk18 = D_801E96EC++ % D_801ECC44_COUNT;
        task->unk1A = arg0->unk1A;
        task = func_800B2A84(&D_801E88A4, func_801A2C78);
        task->unkC = 0;
        task->unk10 = arg0->unk10;
        task->unk18 = D_801E96EC++ % D_801ECC44_COUNT;
        task->unk1A = arg0->unk1A;
    }
    if (arg0->unkC == 6) {
        func_800C00D8(D_801E7A34->anims->parts, D_801E7A34->anims->unk010);
    }
    if (arg0->unkC == 1) {
        value = 2;
        if (arg0->unkE & 1) {
            value = 1;
        }
        func_800C4764(D_801E78AC, value, 0x80);
    }
    arg0->unkC++;
    return (arg0->unkC > 24) * 2;
}
#else
INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A3064);
#endif

static s32 func_801A3C84(D_801D6CE0_Node *arg0) {
    D_801E88A4_Node *task;

    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && !(D_801E96DC & D_801E96DC_FLAG_4)) {
        if (arg0->unkC == 0) {
            func_800C2AB0(&D_800EF2D0[D_801E7A3C], 2);
            task = func_800B2A84(&D_801E88A4, func_801A02CC);
            task->unkE = 8;
            task->unkC = 0;
            task->unk18 = 0x800;
            D_801ECC34 = D_801ECC38;
        }
        if (arg0->unkC == 6) {
            func_800C00D8(D_801E7A34->anims->parts, D_801E7A34->anims->unk010);
        }
        arg0->unkC++;
        if (arg0->unkC >= 14) {
            D_801E96DC |= D_801E96DC_FLAG_2;
            D_801E7A34->unk009 = 1;
            return 2;
        }
    }
    return 0;
}

static s32 func_801A3DC8(D_801E88A4_Node *arg0) {
    D_801E88A4_Node *task;
    s32 i;

    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        if (arg0->unkC == 0) {
            func_800B3B54(&D_800EF2D0[D_801E7A3C], &D_801EACD4, &D_801A43A4);
            func_800C2AB0(&D_800EF2D0[D_801E7A3C], 1);
            task = func_800B2A84(&D_801E88A4, func_801A021C);
            task->unkE = 8;
            task->unkC = 0;
            task->unk18 = 0x800;
            task = func_800B2A84(&D_801E88A4, func_801A05B8);
            task->unkC = 0;
            D_801ECC34 = 999999;
            for (i = 0; i < D_801EC914_COUNT; i++) {
                D_801EC914[i].unk0 = 0;
            }
        }
        arg0->unkC++;
        if (arg0->unkC >= 7) {
            D_801E96DC |= D_801E96DC_FLAG_1;
            D_801E7A34->unk009 = 1;
            return 2;
        }
    }
    return 0;
}

s32 func_801A3F38(D_801D6CE0_Node *arg0) {
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (!(D_801E96DC & D_801E96DC_FLAG_1)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        if (arg0->unkE < 9) {
            D_801E7A34->unk008 = 2;
            D_801E7A34->unk009 = 0;
            func_801A401C();
        } else {
            D_801E7A34->unk008 = 1;
            D_801E7A34->unk009 = 0;
            func_801A401C();
        }
    }
    if (D_801E7A34->unk009 == 1) {
        arg0->unkC = -1;
        arg0->unkE++;
    }
    arg0->unkC++;
    return arg0->unkE >= 10 ? 2 : 0;
}

void func_801A401C(void) {
    D_801E7A84_Node *task;
    D_801E88A4_Node *node;
    s32 i;

    switch (D_801E7A34->unk008) {
    case 0:
        func_800B2A00(&D_801E7A84, D_801E7A44, sizeof(D_801E7A84_Node), D_801E7A44_COUNT);
        task = func_800B2A84(&D_801E7A84, func_801A4294);
        task->unkC = 0;
        func_800B2A00(&D_801E88A4, D_801E7A94, sizeof(D_801E88A4_Node), D_801E7A94_COUNT);
        func_800B2A00(&D_801E96C4, D_801E88B4, sizeof(D_801E88A4_Node), D_801E7A94_COUNT);
        node = func_800B2A84(&D_801E96C4, func_801A3DC8);
        node->unkC = 0;
        D_801E96DC = 0;
        D_801E96E0 = 0;
        D_801E96E4 = 0;
        D_801E96E8 = 0;
        D_801E96EC = 0;
        D_801ECC38 = 0;
        for (i = 0; i < D_801EACF4_COUNT; i++) {
            D_801EACF4[i].unk0 = D_801EBB04[i].unk0 = 0;
        }
        func_800C3704();
        func_800BB084(D_801A6770);
        break;
    case 1:
        task = func_800B2A84(&D_801E7A84, func_801A3C84);
        task->unkC = 0;
        break;
    case 2:
        node = func_800B2A84(&D_801E96C4, func_801A3064);
        if (node != NULL) {
            node->unkC = 0;
            node->unk18 = D_801E96E0 + 3;
            node->unkE = D_801E96E4 % D_801E7A94_COUNT;
            D_801E96E4++;
            node->unk1A = D_801E7A34->anims->parts->half[0].unk0;
            D_801E96E0 = D_801E96E0 < 2 ? D_801E96E0 + 1 : 0;
        }
        break;
    }
}

static s32 func_801A423C(D_801E7A84_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801E96D4, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

static s32 func_801A4294(D_801E7A84_Node *arg0) {
    D_801E7A84_Node *node;
    s32 shotsRunning;
    s32 running;

    D_801E96D8 = (arg0->unkC & 1) ? D_801E96D4 + 0xC000 : D_801E96D4;
    shotsRunning = func_800B2B68(&D_801E96C4);
    running = func_800B2B68(&D_801E88A4);
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        D_801ECC38++;
    }
    if (running == 0 && (D_801E96DC & D_801E96DC_FLAG_2)) {
        node = func_800B2A84(&D_801E7A84, func_801A423C);
        node->unkC = 0;
        node->unkE = 0;
    }
    arg0->unkC++;
    if (running != 0 || shotsRunning != 0 || !(D_801E96DC & D_801E96DC_FLAG_2)) {
        return 0;
    }
    return 2;
}
