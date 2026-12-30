/**
 * @file effect_196.c
 * @brief Shot - Quick Shot
 */
#include "common.h"
#include "effect/effect_196.h"
#include "effect.h"
#include "battle/bc_object14.h"
#include "battle/bc_object16.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object15.h"
#include "psxsdk/libc.h"

#define D_801C6514_COUNT 100

typedef struct {
    /** 0x00 */ SVECTOR unk00;
    /** 0x08 */ MATRIX unk08;
} D_801C6514_Struct;

extern D_801C6514_Struct D_801C6514[D_801C6514_COUNT];

extern u8 *D_801C64F8;

extern s32 D_801C3430[];

extern u8 *D_801C64F4;

extern func_800B2A84_List D_801C48A4;

extern EffectAnimSet *D_801C4854;

extern u8 D_801A2724[];

static void func_801A1910(void);

#define D_801C90F4_COUNT 5

#define D_801C90F4_JOINT_COUNT 4

extern s32 D_801C9414;

extern MATRIX D_801C9394[D_801C90F4_JOINT_COUNT];

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ MATRIX unk4[D_801C90F4_JOINT_COUNT];
} D_801C90F4_Struct; /* 0x84 */

extern D_801C90F4_Struct D_801C90F4[D_801C90F4_COUNT];

extern s32 D_801C485C;

extern u32 D_801C4840[D_801C90F4_COUNT];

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
    /** 0x20 */ u8 pad20[0x4];
} D_801C56C4_Node; /* 0x24 */

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801A00FC_unk078;

static void func_801A0044(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

#define D_801D8950_COUNT 100

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801C48A4_Node; /* 0x10 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801C74D4_Struct; /* 0x18 */

#define D_801C74D4_COUNT 150

#define D_801C4864_COUNT 4

#define D_801C48B4_COUNT 100

#define D_801C56D4_COUNT 100

extern D_801C48A4_Node D_801C4864[D_801C4864_COUNT];

extern D_801C56C4_Node D_801C48B4[D_801C48B4_COUNT];

extern D_801C56C4_Node D_801C56D4[D_801C56D4_COUNT];

extern D_801C74D4_Struct D_801C74D4[D_801C74D4_COUNT];

extern D_801C74D4_Struct D_801C82E4[D_801C74D4_COUNT];

extern func_800B2A84_List D_801C56C4;

extern func_800B2A84_List D_801C64E4;

extern func_800B3B54_arg2 D_801A1BFC;

extern struct EffectMesh D_801C74B4;

#define D_801C64FC_FLAG_1 0x1
#define D_801C64FC_FLAG_2 0x2
#define D_801C64FC_FLAG_4 0x4

extern s32 D_801C64FC;

extern s32 D_801C6500;

extern s32 D_801C6504;

extern s32 D_801C6508;

extern s32 D_801C9418;

s32 func_801A1B28(D_801C48A4_Node *arg0);

extern s32 D_801C4368[];
extern BattleSpriteAnim D_801C3144;
extern BattleSpriteAnim D_801C3354;
extern u8 D_801C4758[];
extern VECTOR D_801C4830;

static s32 func_801A0A2C(D_801C56C4_Node *arg0);
static s32 func_801A0B90(D_801C56C4_Node *arg0);
static s32 func_801A1090(D_801C56C4_Node *arg0);
static s32 func_801A1580(D_801C48A4_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801C64F4 = D_801A2724;
    D_801C4854 = arg0;
    D_801C485C = arg0->slot;
    func_801A1910();
    return &D_801C48A4;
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

static s32 func_801A01C8(D_801C56C4_Node *arg0) {
    func_800C6DB4(arg0->unk18 / arg0->unkE * arg0->unkC, 0);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    return ++arg0->unkC >= arg0->unkE ? 2 : 0;
}

static s32 func_801A0278(D_801C56C4_Node *arg0) {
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

static s32 func_801A0564(D_801C56C4_Node *arg0) {
    u32 colour;
    s32 current;
    s32 count;
    s32 i;

    current = (s16)(arg0->unkC % D_801C90F4_COUNT);
    D_801C90F4[current].unk0 = 1;
    func_801A033C(D_800EF2D0[D_801C485C].unk078, D_801C90F4[current].unk4);
    func_801A033C(D_800EF2D0[D_801C485C].unk078, D_801C9394);
    current = arg0->unkC - 1;
    colour = *(u32 *)&D_800EF2D0[D_801C485C].unk028;
    if (current < 0) {
        current = 0;
    } else {
        current %= D_801C90F4_COUNT;
    }
    if (arg0->unkC < D_801C9414) {
        count = D_801C90F4_COUNT;
    } else {
        count = D_801C90F4_COUNT - (arg0->unkC - D_801C9414);
    }
    for (i = 0; i < count; i++) {
        if (D_801C90F4[current].unk0 == 0) {
            break;
        }
        func_801A03C4(D_800EF2D0[D_801C485C].unk078, D_801C90F4[current].unk4);
        *(u32 *)&D_800EF2D0[D_801C485C].unk028 = D_801C4840[i];
        current--;
        func_801A044C(&D_800EF2D0[D_801C485C]);
        if (current < 0) {
            current = D_801C90F4_COUNT - 1;
        }
    }
    func_801A03C4(D_800EF2D0[D_801C485C].unk078, D_801C9394);
    *(u32 *)&D_800EF2D0[D_801C485C].unk028 = colour;
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    return ++arg0->unkC >= D_801C9414 + D_801C90F4_COUNT ? 2 : 0;
}

static s32 func_801A08B0(D_801C56C4_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    MATRIX unused;
    D_801C6514_Struct *spot = &D_801C6514[arg0->unkE];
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
    prim->dispatch = D_801C3430;
    prim->unk08.word = 0;
    prim->flags = 0x33;
    if (arg0->unkC == 1) {
        prim->depth = 0xC00;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801C64F8 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801C64F8);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    return ++arg0->unkC > 1 ? 2 : 0;
}

static s32 func_801A0A2C(D_801C56C4_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    MATRIX unused; // the original's stack frame has room for it
    D_801C6514_Struct *spot = &D_801C6514[arg0->unkE];
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = arg0->unk18;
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
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801C4368;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC == 1) {
        prim->depth = 0x800;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801C64F8 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801C64F8);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 2) * 2;
}

static s32 func_801A0B90(D_801C56C4_Node *arg0) {
    VECTOR dir;
    D_801C74D4_Struct *entries;
    BattleSpritePrim *prim;
    s32 active;
    s32 id;
    s32 speed;
    s32 i;
    s32 j;

    if (arg0->unkE & 1) {
        entries = D_801C74D4;
    } else {
        entries = D_801C82E4;
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    if (arg0->unkC < 16) {
        prim->anim = &D_801C3144;
        prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
        prim->frame = arg0->unkC;
        func_800C96E4(&arg0->unk10, arg0->unk1C, -arg0->unk10.pad);
        D_801C64F8 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801C64F8);
    }
    active = 0;
    prim->anim = &D_801C3354;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    id = arg0->unkE + 1;
    for (i = 0; i < D_801C74D4_COUNT; i++) {
        if (entries[i].unk0 == id) {
            prim->frame = entries[i].unk4;
            func_800C96E4(&entries[i].unk8, entries[i].unk6, -arg0->unk10.pad);
            D_801C64F8 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801C64F8);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                entries[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    entries[i].unk0 = 0;
                } else {
                    active++;
                    entries[i].unk8.vx += entries[i].unk10.vx;
                    entries[i].unk8.vy += entries[i].unk10.vy;
                    entries[i].unk8.vz += entries[i].unk10.vz;
                    entries[i].unk10.vx -= entries[i].unk10.vx >> 2;
                    entries[i].unk10.vy -= entries[i].unk10.vy >> 2;
                    entries[i].unk10.vz -= entries[i].unk10.vz >> 2;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        for (i = 0; i < 12; i++) {
            for (j = 0; j < D_801C74D4_COUNT; j++) {
                if (entries[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801C74D4_COUNT) {
                break;
            }
            entries[j].unk0 = id;
            entries[j].unk4 = 0;
            entries[j].unk6 = rand() % 1152 + 0x100;
            entries[j].unk8 = arg0->unk10;
            entries[j].unk8.vx += rand() % 300 - 150;
            entries[j].unk8.vy += rand() % 300 - 150;
            entries[j].unk8.vz += rand() % 300 - 150;
            dir.vx = rand() % 4096 - 0x800;
            dir.vy = rand() % 4096 - 0x800;
            dir.vz = rand() % 4096 - 0x800;
            VectorNormal(&dir, &dir);
            speed = rand() % 400 + 180;
            entries[j].unk10.vx = speed * dir.vx >> 12;
            entries[j].unk10.vy = speed * dir.vy >> 12;
            entries[j].unk10.vz = speed * dir.vz >> 12;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A1090(D_801C56C4_Node *arg0) {
    SVECTOR pos;
    VECTOR dir;
    VECTOR axis;
    D_801C6514_Struct *spot;
    D_801C56C4_Node *task;
    s32 joint; // also holds an argument of func_800C4764, which the match needs

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (!(D_801C64FC & D_801C64FC_FLAG_1)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        if (D_801C64FC & D_801C64FC_FLAG_4) {
            return 0;
        }
        func_800C2AB0(&D_800EF2D0[D_801C485C], arg0->unk18);
        D_801C64FC |= D_801C64FC_FLAG_4;
    }
    if (arg0->unkC == 0) {
        D_801C4854->unk009 = 1;
        D_801C64FC &= ~D_801C64FC_FLAG_4;
    }
    if (arg0->unkC == 0) {
        spot = &D_801C6514[arg0->unkE];
        func_801A00FC(&D_800EF2D0[D_801C485C], 2, &dir, &pos);
        spot->unk00.vx = pos.vx + (dir.vx * 350 >> 12);
        spot->unk00.vy = pos.vy + (dir.vy * 350 >> 12);
        spot->unk00.vz = pos.vz + (dir.vz * 350 >> 12);
        func_800C6F88(func_800C6EAC(&D_801C4830, &dir, &axis), &spot->unk08, &axis);
        task = func_800B2A84(&D_801C56C4, func_801A08B0);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk18 = rand() % 4096;
        task->unk1C = rand() % 1280 + 0x900;
        task = func_800B2A84(&D_801C56C4, func_801A0A2C);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk18 = rand() % 4096;
        task->unk1C = rand() % 640 + 0x800;
    }
    if (arg0->unkC == 0) {
        joint = D_800EF2D0[arg0->unk1A].unk060.mesh->skeleton->count;
        if (joint != 0) {
            joint = rand() % joint;
        }
        task = func_800B2A84(&D_801C56C4, func_801A0B90);
        task->unkC = 0;
        task->unkE = D_801C6508++;
        func_800B3960(&D_800EF2D0[arg0->unk1A], joint, rand() % 4096, &task->unk10);
        task->unk10.pad = D_800EF2D0[arg0->unk1A].unk026 * 125 >> 8;
        task->unk1C = rand() % 3072 + 0x800;
    }
    if (arg0->unkC == 0) {
        func_800C00D8(D_801C4854->anims->parts, D_801C4854->anims->unk010);
    }
    if (arg0->unkC == 0) {
        joint = 2;
        if (arg0->unkE & 1) {
            joint = 1;
        }
        func_800C4764(D_801C4758, joint, 0x80);
    }
    arg0->unkC++;
    return (arg0->unkC >= 2) * 2;
}

static s32 func_801A1580(D_801C48A4_Node *arg0) {
    D_801C56C4_Node *task;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (D_801C64FC & D_801C64FC_FLAG_4) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_800C2AB0(&D_800EF2D0[D_801C485C], 2);
        task = func_800B2A84(&D_801C56C4, func_801A0278);
        task->unkC = 0;
        task->unkE = 8;
        task->unk18 = 0x800;
        D_801C9414 = D_801C9418;
    }
    if (arg0->unkC == 0) {
        func_800C00D8(D_801C4854->anims->parts, D_801C4854->anims->unk010);
    }
    arg0->unkC++;
    if (arg0->unkC < 12) {
        return 0;
    }
    D_801C64FC |= D_801C64FC_FLAG_2;
    D_801C4854->unk009 = 1;
    return 2;
}

static s32 func_801A16BC(D_801C56C4_Node *arg0) {
    D_801C56C4_Node *task;
    s32 i;

    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        if (arg0->unkC == 0) {
            func_800B3B54(&D_800EF2D0[D_801C485C], &D_801C74B4, &D_801A1BFC);
            func_800C2AB0(&D_800EF2D0[D_801C485C], 1);
            task = func_800B2A84(&D_801C56C4, func_801A01C8);
            task->unkE = 8;
            task->unkC = 0;
            task->unk18 = 0x800;
            task = func_800B2A84(&D_801C56C4, func_801A0564);
            task->unkC = 0;
            D_801C9414 = 999999;
            for (i = 0; i < D_801C90F4_COUNT; i++) {
                D_801C90F4[i].unk0 = 0;
            }
        }
        arg0->unkC++;
        if (arg0->unkC >= 7) {
            D_801C64FC |= D_801C64FC_FLAG_1;
            D_801C4854->unk009 = 1;
            return 2;
        }
    }
    return 0;
}

s32 func_801A182C(D_801C48A4_Node *arg0) {
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (!(D_801C64FC & D_801C64FC_FLAG_1)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        if (arg0->unkE < 9) {
            D_801C4854->unk008 = 2;
            D_801C4854->unk009 = 0;
            func_801A1910();
        } else {
            D_801C4854->unk008 = 1;
            D_801C4854->unk009 = 0;
            func_801A1910();
        }
    }
    if (D_801C4854->unk009 == 1) {
        arg0->unkC = -1;
        arg0->unkE++;
    }
    arg0->unkC++;
    return arg0->unkE >= 10 ? 2 : 0;
}

static void func_801A1910(void) {
    D_801C56C4_Node *task;
    D_801C48A4_Node *node;
    s32 i;

    switch (D_801C4854->unk008) {
    case 0:
        func_800B2A00(&D_801C48A4, D_801C4864, sizeof(D_801C48A4_Node), D_801C4864_COUNT);
        node = func_800B2A84(&D_801C48A4, func_801A1B28);
        node->unkC = 0;
        func_800B2A00(&D_801C56C4, D_801C48B4, sizeof(D_801C56C4_Node), D_801C48B4_COUNT);
        func_800B2A00(&D_801C64E4, D_801C56D4, sizeof(D_801C56C4_Node), D_801C56D4_COUNT);
        task = func_800B2A84(&D_801C64E4, func_801A16BC);
        task->unkC = 0;
        D_801C64FC = 0;
        D_801C6500 = 0;
        D_801C6504 = 0;
        D_801C6508 = 0;
        D_801C9418 = 0;
        for (i = 0; i < D_801C74D4_COUNT; i++) {
            D_801C82E4[i].unk0 = 0;
            D_801C74D4[i].unk0 = 0;
        }
        func_800C3704();
        func_800BB084(D_801A2724);
        break;
    case 1:
        node = func_800B2A84(&D_801C48A4, func_801A1580);
        node->unkC = 0;
        break;
    case 2:
        task = func_800B2A84(&D_801C64E4, func_801A1090);
        if (task != NULL) {
            task->unkC = 0;
            task->unk18 = D_801C6500 + 3;
            task->unkE = D_801C6504 % D_801D8950_COUNT;
            D_801C6504++;
            task->unk1A = D_801C4854->anims->parts->half[0].unk0;
            D_801C6500 = D_801C6500 < 2 ? D_801C6500 + 1 : 0;
        }
        break;
    }
}

s32 func_801A1B28(D_801C48A4_Node *arg0) {
    s32 count;
    s32 count2;

    D_801C64F8 = (arg0->unkC & 1) ? D_801C64F4 + 0xC000 : D_801C64F4;
    count = func_800B2B68(&D_801C64E4);
    count2 = func_800B2B68(&D_801C56C4);
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        D_801C9418++;
    }
    arg0->unkC++;
    if (count2 != 0 || count != 0 || !(D_801C64FC & D_801C64FC_FLAG_2)) {
        return 0;
    }
    return 2;
}
