/**
 * @file effect_192.c
 * @brief Shot - Scatter Shot
 */
#include "common.h"
#include "effect/effect_192.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "psxsdk/libc.h"

#define D_801D8950_COUNT 100

typedef struct {
    /** 0x00 */ SVECTOR unk00;
    /** 0x08 */ MATRIX unk08;
} D_801D8950_Struct;

extern D_801D8950_Struct D_801D8950[D_801D8950_COUNT];

extern void *D_801D8934;

extern BattleSpriteAnim D_801D5084;

extern BattleSpriteAnim D_801D515C;

extern BattleSpriteAnim D_801D51D0;

extern BattleSpriteAnim D_801D53F4;

extern BattleSpriteAnim D_801D55A0;

extern s32 D_801D574C[];

extern s32 D_801D5C94[];

extern s32 D_801D6084[];

extern s32 D_801D62EC[];

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ u8 pad20[0x4];
} D_801D7B00_Node; /* 0x24 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801D6CE0_Node; /* 0x10 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801D9910_Struct; /* 0x18 */

#define D_801D9910_COUNT 300

#define D_801DD150_JOINT_COUNT 4

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ MATRIX unk4[D_801DD150_JOINT_COUNT];
} D_801DD150_Struct; /* 0x84 */

#define D_801DD150_COUNT 5

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801A044C_work; /* 0x4C */

#define D_801D6CA0_COUNT 4

#define D_801D6CF0_COUNT 100

#define D_801D7B10_COUNT 100

extern D_801D6CE0_Node D_801D6CA0[D_801D6CA0_COUNT];

extern D_801D7B00_Node D_801D6CF0[D_801D6CF0_COUNT];

extern D_801D7B00_Node D_801D7B10[D_801D7B10_COUNT];

extern D_801D9910_Struct D_801D9910[D_801D9910_COUNT];

extern D_801D9910_Struct D_801DB530[D_801D9910_COUNT];

extern D_801DD150_Struct D_801DD150[D_801DD150_COUNT];

extern MATRIX D_801DD3F0[D_801DD150_JOINT_COUNT];

extern func_800B2A84_List D_801D6CE0;

extern func_800B2A84_List D_801D7B00;

extern func_800B2A84_List D_801D8920;

extern u8 *D_801D8930;

extern u8 D_801A4184[];

extern u8 D_801D6B94[];

extern VECTOR D_801D6C6C;

typedef struct {
    /** 0x0 */ u32 unk0;
} D_801D6C7C_Struct;

extern u32 D_801D6C7C[D_801DD150_COUNT];

extern EffectAnimSet *D_801D6C90;

extern s32 D_801D6C98;

extern func_800B3B54_arg2 D_801A2C14;

extern struct EffectMesh D_801D98F0;

#define D_801D8938_FLAG_1 0x1
#define D_801D8938_FLAG_2 0x2
#define D_801D8938_FLAG_4 0x4

extern s32 D_801D8938;

extern s32 D_801D893C;

extern s32 D_801D8940;

extern s32 D_801D8944;

extern s32 D_801DD470;

extern s32 D_801DD474;

static void func_801A2894(void);
static s32 func_801A0EB8(D_801D7B00_Node *arg0);
static s32 func_801A0CF8(D_801D7B00_Node *arg0);
static s32 func_801A1010(D_801D7B00_Node *arg0);
static s32 func_801A2B04(D_801D6CE0_Node *arg0);

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801A00FC_unk078;

static void func_801A0044(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

s32 func_801A1C18(D_801D7B00_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801D8930 = D_801A4184;
    D_801D6C90 = arg0;
    D_801D6C98 = arg0->slot;
    func_801A2894();
    return &D_801D6CE0;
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

static s32 func_801A01C8(D_801D7B00_Node *arg0) {
    func_800C6DB4(arg0->unk18 / arg0->unkE * arg0->unkC, 0);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    return ++arg0->unkC >= arg0->unkE ? 2 : 0;
}

static s32 func_801A0278(D_801D7B00_Node *arg0) {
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

static s32 func_801A0564(D_801D7B00_Node *arg0) {
    u32 colour;
    s32 current;
    s32 count;
    s32 i;

    current = (s16)(arg0->unkC % D_801DD150_COUNT);
    D_801DD150[current].unk0 = 1;
    func_801A033C(D_800EF2D0[D_801D6C98].unk078, D_801DD150[current].unk4);
    func_801A033C(D_800EF2D0[D_801D6C98].unk078, D_801DD3F0);
    current = arg0->unkC - 1;
    colour = *(u32 *)&D_800EF2D0[D_801D6C98].unk028;
    if (current < 0) {
        current = 0;
    } else {
        current %= D_801DD150_COUNT;
    }
    if (arg0->unkC < D_801DD470) {
        count = D_801DD150_COUNT;
    } else {
        count = D_801DD150_COUNT - (arg0->unkC - D_801DD470);
    }
    for (i = 0; i < count; i++) {
        if (D_801DD150[current].unk0 == 0) {
            break;
        }
        func_801A03C4(D_800EF2D0[D_801D6C98].unk078, D_801DD150[current].unk4);
        *(u32 *)&D_800EF2D0[D_801D6C98].unk028 = D_801D6C7C[i];
        current--;
        func_801A044C(&D_800EF2D0[D_801D6C98]);
        if (current < 0) {
            current = D_801DD150_COUNT - 1;
        }
    }
    func_801A03C4(D_800EF2D0[D_801D6C98].unk078, D_801DD3F0);
    *(u32 *)&D_800EF2D0[D_801D6C98].unk028 = colour;
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    return ++arg0->unkC >= D_801DD470 + D_801DD150_COUNT ? 2 : 0;
}

static s32 func_801A08B0(D_801D7B00_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    MATRIX unused; // never used, but the stack frame only matches the original with it
    D_801D8950_Struct *spot = &D_801D8950[arg0->unkE];
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &m);
    MulMatrix2(&spot->unk08, &m);
    m.t[0] = spot->unk00.vx;
    m.t[1] = spot->unk00.vy;
    m.t[2] = spot->unk00.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801D574C;
    prim->unk08.word = 0;
    prim->flags = 0x33;
    if (arg0->unkC == 1) {
        prim->depth = 0xC00;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801D8934 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D8934);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    return ++arg0->unkC > 1 ? 2 : 0;
}

static s32 func_801A0A2C(D_801D7B00_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    MATRIX unused; // never used, but the stack frame only matches the original with it
    D_801D8950_Struct *spot = &D_801D8950[arg0->unkE];
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &m);
    MulMatrix2(&spot->unk08, &m);
    m.t[0] = spot->unk00.vx;
    m.t[1] = spot->unk00.vy;
    m.t[2] = spot->unk00.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801D5C94;
    prim->unk08.word = 0;
    prim->flags = 0x33;
    if (arg0->unkC > 0) {
        prim->depth = (arg0->unkC - 1) * 0x555;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801D8934 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D8934);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 3;
    return ++arg0->unkC > 3 ? 2 : 0;
}

s32 func_801A0C00(D_801D7B00_Node *arg0) {
    BattleSpritePrim *prim;
    void **head;
    s16 angle;

    angle = arg0->unk1C;
    func_800C96E4(&D_801D8950[arg0->unkE].unk00, angle, -(angle >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801D8934;
    prim->anim = &D_801D5084;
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

static s32 func_801A0CF8(D_801D7B00_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    MATRIX unused; // never used, but the stack frame only matches the original with it
    D_801D8950_Struct *spot = &D_801D8950[arg0->unkE];
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    MulMatrix2(&spot->unk08, &m);
    m.t[0] = spot->unk00.vx;
    m.t[1] = spot->unk00.vy;
    m.t[2] = spot->unk00.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801D62EC;
    prim->unk08.word = 0;
    prim->flags = 0x33;
    if (arg0->unkC > 0) {
        prim->depth = (arg0->unkC - 1) * 0x2AA;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801D8934 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D8934);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 4;
    return ++arg0->unkC > 6 ? 2 : 0;
}

static s32 func_801A0EB8(D_801D7B00_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    D_801D8950_Struct *spot = &D_801D8950[arg0->unkE];
    BattleSpritePrim *prim;
    void **head;

    rot.vx = 0x400;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = spot->unk00.vx;
    m.t[1] = 0;
    m.t[2] = spot->unk00.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801D8934;
    prim->anim = &D_801D515C;
    prim->frame = arg0->unkC;
    prim->flags = 8;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (prim->nextOffset >> 14) & 2;
}

static s32 func_801A1010(D_801D7B00_Node *arg0) {
    VECTOR dir;
    D_801D9910_Struct *pool;
    BattleSpritePrim *prim;
    s32 alive;
    s32 speed;
    s32 id;
    void *head;
    s32 i;
    s32 j;

    if (arg0->unk18 > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unk18--;
        return 0;
    }
    if (arg0->unkE & 1) {
        pool = D_801D9910;
    } else {
        pool = D_801DB530;
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    if (arg0->unkC < 16) {
        prim->anim = &D_801D51D0;
        prim->flags = 8;
        prim->frame = arg0->unkC;
        func_800C96E4(&arg0->unk10, arg0->unk1C, -arg0->unk10.pad);
        head = D_801D8934;
        D_801D8934 = func_800C9E10(prim, D_800FA5E8->ot, 2, head);
    }
    alive = 0;
    prim->anim = &D_801D55A0;
    prim->flags = 8;
    id = arg0->unkE + 1;
    for (i = 0; i < D_801D9910_COUNT; i++) {
        if (pool[i].unk0 == id) {
            prim->frame = pool[i].unk4;
            func_800C96E4(&pool[i].unk8, pool[i].unk6, -arg0->unk10.pad);
            D_801D8934 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D8934);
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
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        for (i = 0; i < 10; i++) {
            for (j = 0; j < D_801D9910_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801D9910_COUNT) {
                break;
            }
            pool[j].unk0 = id;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 1152 + 0x100;
            pool[j].unk8 = arg0->unk10;
            pool[j].unk8.vx += rand() % 300 - 150;
            pool[j].unk8.vy += rand() % 300 - 150;
            pool[j].unk8.vz += rand() % 300 - 150;
            dir.vx = rand() % 4096 - 0x800;
            dir.vy = rand() % 4096 - 0x800;
            dir.vz = rand() % 4096 - 0x800;
            VectorNormal(&dir, &dir);
            speed = rand() % 400 + 180;
            pool[j].unk10.vx = (speed * dir.vx) >> 12;
            pool[j].unk10.vy = (speed * dir.vy) >> 12;
            pool[j].unk10.vz = (speed * dir.vz) >> 12;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || alive != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A1540(D_801D7B00_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801D6084;
    prim->unk08.word = 0;
    prim->flags = 0x33;
    if (arg0->unkC >= 4) {
        prim->depth = (arg0->unkC - 4) << 10;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801D8934 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D8934);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 5;
    return ++arg0->unkC > 7 ? 2 : 0;
}

static s32 func_801A16D4(D_801D7B00_Node *arg0) {
    VECTOR dir;
    D_801D9910_Struct *pool;
    BattleSpritePrim *prim;
    s32 alive;
    s32 speed;
    s32 angle;
    s32 i;
    s32 j;

    if (arg0->unkE & 1) {
        pool = D_801D9910;
    } else {
        pool = D_801DB530;
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801D53F4;
    *(u32 *)&prim->colour = 0x404040;
    prim->flags = 4;
    alive = 0;
    for (i = 0; i < D_801D9910_COUNT; i++) {
        if (pool[i].unk0 == arg0->unkE) {
            prim->frame = pool[i].unk4;
            func_800C96E4(&pool[i].unk8, pool[i].unk6, -(pool[i].unk6 >> 4));
            D_801D8934 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D8934);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                pool[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    pool[i].unk0 = 0;
                } else {
                    alive++;
                    pool[i].unk6 += 32;
                    pool[i].unk8.vx += pool[i].unk10.vx;
                    pool[i].unk8.vz += pool[i].unk10.vz;
                    pool[i].unk10.vx -= pool[i].unk10.vx >> 3;
                    pool[i].unk10.vz -= pool[i].unk10.vz >> 3;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        for (i = 0; i < 10; i++) {
            for (j = 0; j < D_801D9910_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801D9910_COUNT) {
                break;
            }
            pool[j].unk0 = arg0->unkE;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 1536 + 0x800;
            pool[j].unk8 = arg0->unk10;
            angle = rand() % 4096;
            dir.vx = rcos(angle);
            dir.vz = rsin(angle);
            speed = rand() % 50 + 50;
            D_801D9910[j].unk8.vx += (speed * dir.vx) >> 12;
            D_801D9910[j].unk8.vz += (speed * dir.vz) >> 12;
            speed = rand() % 30 + 20;
            D_801D9910[j].unk10.vx = (speed * dir.vx) >> 12;
            D_801D9910[j].unk10.vz = (speed * dir.vz) >> 12;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || alive != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A1AB8(D_801D7B00_Node *arg0) {
    D_801D7B00_Node *task;

    if (arg0->unk18 > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unk18--;
        return 0;
    }
    task = func_800B2A84(&D_801D7B00, func_801A1540);
    task->unkC = 0;
    task->unk10 = arg0->unk10;
    task->unk18 = rand() % 4096;
    task->unk1C = task->unk1E = (rand() % 1536 + 0x700) / 4;
    task = func_800B2A84(&D_801D7B00, func_801A16D4);
    task->unkC = 0;
    task->unkE = arg0->unkE;
    task->unk10 = arg0->unk10;
    return 2;
}

#ifdef NON_MATCHING
s32 func_801A1C18(D_801D7B00_Node *arg0) {
    SVECTOR pos;
    VECTOR dir;
    VECTOR axis;
    D_801D8950_Struct *spot;
    BattleEffectSlot *slot;
    D_801D7B00_Node *task;
    D_801D7B00_Node *extra;
    s32 joint;
    s32 target;
    s32 i;
    s32 j;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (!(D_801D8938 & D_801D8938_FLAG_1)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        if (D_801D8938 & D_801D8938_FLAG_4) {
            return 0;
        }
        func_800C2AB0(&D_800EF2D0[D_801D6C98], arg0->unk18);
        D_801D8938 |= D_801D8938_FLAG_4;
    }
    if (arg0->unkC == 8) {
        D_801D6C90->unk009 = 1;
        D_801D8938 &= ~D_801D8938_FLAG_4;
    }
    if (arg0->unkC == 0) {
        spot = &D_801D8950[arg0->unkE];
        func_801A00FC(&D_800EF2D0[D_801D6C98], 2, &dir, &pos);
        spot->unk00.vx = pos.vx + ((dir.vx * 350) >> 12);
        spot->unk00.vy = pos.vy + ((dir.vy * 350) >> 12);
        spot->unk00.vz = pos.vz + ((dir.vz * 350) >> 12);
        func_800C6F88(func_800C6EAC(&D_801D6C6C, &dir, &axis), &spot->unk08, &axis);
        task = func_800B2A84(&D_801D7B00, func_801A08B0);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk18 = rand() % 4096;
        task->unk1C = rand() % 1280 + 0x900;
        task = func_800B2A84(&D_801D7B00, func_801A0A2C);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk18 = rand() % 4096;
        task->unk1C = task->unk1E = (rand() % 1536 + 0x800) / 3;
        task = func_800B2A84(&D_801D7B00, func_801A0C00);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk1C = rand() % 1792 + 0x400;
        extra = func_800B2A84(&D_801D7B00, func_801A0EB8);
        extra->unkC = 0;
        extra->unkE = arg0->unkE;
        extra->unk1C = (task->unk1C * 13) >> 3;
        task = func_800B2A84(&D_801D7B00, func_801A0CF8);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk1C = task->unk1E = (rand() % 768 + 0xA00) / 3;
    }
    if (arg0->unkC == 1) {
        for (i = 0; i < D_801D6C90->anims->unk010; i++) {
            target = D_801D6C90->anims->parts[i].half[0].unk0;
            slot = &D_800EF2D0[target];
            joint = slot->unk060.mesh->skeleton->count;
            if (joint != 0) {
                joint = rand() % joint;
            }
            task = func_800B2A84(&D_801D7B00, func_801A1010);
            task->unkC = 0;
            task->unkE = D_801D8944++;
            func_800B3960(slot, joint, rand() % 4096, &task->unk10);
            task->unk10.pad = (slot->unk026 * 125) >> 8;
            task->unk1C = rand() % 3072 + 0x800;
            task->unk18 = task->unk1C & 1;
            for (j = 0; j < 1; j++) {
                if (rand() & 1) {
                    joint = slot->unk060.mesh->skeleton->count;
                    if (joint != 0) {
                        joint = rand() % joint;
                    }
                    extra = func_800B2A84(&D_801D7B00, func_801A1010);
                    extra->unkC = 0;
                    extra->unkE = D_801D8944++;
                    func_800B3960(slot, joint, rand() % 4096, &extra->unk10);
                    extra->unk10.pad = task->unk10.pad;
                    extra->unk1C = rand() % 3072 + 0x800;
                    extra->unk18 = extra->unk1C & 1;
                } else {
                    extra = func_800B2A84(&D_801D7B00, func_801A1AB8);
                    extra->unkC = 0;
                    extra->unkE = D_801D8944++;
                    func_800C6DEC(&D_800EF2D0[target], &extra->unk10);
                    extra->unk10.pad = task->unk10.pad;
                    extra->unk10.vx += rand() % (task->unk10.pad * 2) - task->unk10.pad;
                    extra->unk10.vy = 0;
                    extra->unk10.vz += rand() % (task->unk10.pad * 2) - task->unk10.pad;
                    extra->unk18 = extra->unk10.vx & 1;
                }
            }
        }
    }
    if (arg0->unkC == 1) {
        func_800C00D8(D_801D6C90->anims->parts, D_801D6C90->anims->unk010);
    }
    if (arg0->unkC == 1) {
        joint = 2;
        if (arg0->unkE & 1) {
            joint = 1;
        }
        func_800C4764(D_801D6B94, joint, 0x80);
    }
    return ++arg0->unkC > 9 ? 2 : 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_192/nonmatchings/effect_192", func_801A1C18);
#endif

static s32 func_801A24FC(D_801D6CE0_Node *arg0) {
    D_801D7B00_Node *task;

    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && !(D_801D8938 & D_801D8938_FLAG_4)) {
        if (arg0->unkC == 0) {
            func_800C2AB0(&D_800EF2D0[D_801D6C98], 2);
            task = func_800B2A84(&D_801D7B00, func_801A0278);
            task->unkE = 8;
            task->unkC = 0;
            task->unk18 = 0x800;
            D_801DD470 = D_801DD474;
        }
        if (arg0->unkC == 4) {
            func_800C00D8(D_801D6C90->anims->parts, D_801D6C90->anims->unk010);
        }
        arg0->unkC++;
        if (arg0->unkC >= 12) {
            D_801D8938 |= D_801D8938_FLAG_2;
            D_801D6C90->unk009 = 1;
            return 2;
        }
    }
    return 0;
}

static s32 func_801A2640(D_801D7B00_Node *arg0) {
    D_801D7B00_Node *task;
    s32 i;

    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        if (arg0->unkC == 0) {
            func_800B3B54(&D_800EF2D0[D_801D6C98], &D_801D98F0, &D_801A2C14);
            func_800C2AB0(&D_800EF2D0[D_801D6C98], 1);
            task = func_800B2A84(&D_801D7B00, func_801A01C8);
            task->unkE = 8;
            task->unkC = 0;
            task->unk18 = 0x800;
            task = func_800B2A84(&D_801D7B00, func_801A0564);
            task->unkC = 0;
            D_801DD470 = 999999;
            for (i = 0; i < D_801DD150_COUNT; i++) {
                D_801DD150[i].unk0 = 0;
            }
        }
        arg0->unkC++;
        if (arg0->unkC >= 7) {
            D_801D8938 |= D_801D8938_FLAG_1;
            D_801D6C90->unk009 = 1;
            return 2;
        }
    }
    return 0;
}

s32 func_801A27B0(D_801D6CE0_Node *arg0) {
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (!(D_801D8938 & D_801D8938_FLAG_1)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        if (arg0->unkE < 9) {
            D_801D6C90->unk008 = 2;
            D_801D6C90->unk009 = 0;
            func_801A2894();
        } else {
            D_801D6C90->unk008 = 1;
            D_801D6C90->unk009 = 0;
            func_801A2894();
        }
    }
    if (D_801D6C90->unk009 == 1) {
        arg0->unkC = -1;
        arg0->unkE++;
    }
    arg0->unkC++;
    return arg0->unkE >= 10 ? 2 : 0;
}

static void func_801A2894(void) {
    D_801D7B00_Node *task;
    D_801D6CE0_Node *node;
    s32 i;

    switch (D_801D6C90->unk008) {
    case 0:
        func_800B2A00(&D_801D6CE0, D_801D6CA0, sizeof(D_801D6CE0_Node), D_801D6CA0_COUNT);
        node = func_800B2A84(&D_801D6CE0, func_801A2B04);
        node->unkC = 0;
        func_800B2A00(&D_801D7B00, D_801D6CF0, sizeof(D_801D7B00_Node), D_801D6CF0_COUNT);
        func_800B2A00(&D_801D8920, D_801D7B10, sizeof(D_801D7B00_Node), D_801D7B10_COUNT);
        task = func_800B2A84(&D_801D8920, func_801A2640);
        task->unkC = 0;
        D_801D8938 = 0;
        D_801D893C = 0;
        D_801D8940 = 0;
        D_801D8944 = 0;
        D_801DD474 = 0;
        for (i = 0; i < D_801D9910_COUNT; i++) {
            D_801DB530[i].unk0 = 0;
            D_801D9910[i].unk0 = 0;
        }
        func_800C3704();
        func_800BB084(D_801A4184);
        break;
    case 1:
        node = func_800B2A84(&D_801D6CE0, func_801A24FC);
        node->unkC = 0;
        break;
    case 2:
        task = func_800B2A84(&D_801D8920, func_801A1C18);
        if (task != NULL) {
            task->unkC = 0;
            task->unk18 = D_801D893C + 3;
            task->unkE = D_801D8940 % D_801D8950_COUNT;
            D_801D8940++;
            task->unk1A = D_801D6C90->anims->parts->half[0].unk0;
            D_801D893C = D_801D893C < 2 ? D_801D893C + 1 : 0;
        }
        break;
    }
}

static s32 func_801A2AAC(D_801D6CE0_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801D8930, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

static s32 func_801A2B04(D_801D6CE0_Node *arg0) {
    D_801D6CE0_Node *node;
    s32 shotsRunning;
    s32 running;
    u8 *head;

    D_801D8934 = (arg0->unkC & 1) ? D_801D8930 + 0x10000 : D_801D8930;
    shotsRunning = func_800B2B68(&D_801D8920);
    running = func_800B2B68(&D_801D7B00);
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        D_801DD474++;
    }
    if (running == 0 && (D_801D8938 & D_801D8938_FLAG_2)) {
        node = func_800B2A84(&D_801D6CE0, func_801A2AAC);
        node->unkC = 0;
        node->unkE = 0;
    }
    arg0->unkC++;
    if (running != 0 || shotsRunning != 0 || !(D_801D8938 & D_801D8938_FLAG_2)) {
        return 0;
    }
    return 2;
}
