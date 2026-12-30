/**
 * @file effect_324.c
 * @brief Tonberry King Death
 */
#include "common.h"
#include "effect.h"
#include "effect/effect_324.h"

#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "peripherals/vibration.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"
#include "effect/gte_func_801ABBD8.h"

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801A0F2C_work;

#define D_801C3528_COUNT 100

#define D_801B26F8_COUNT 100

#define D_801B26D8_COUNT 1

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ u8 pad10[0x2];
    /** 0x12 */ s16 unk12;
    /** 0x14 */ u8 pad14[0x4];
} D_801C3528_Entry; /* 0x18 */

extern D_801C3528_Entry D_801C3528[D_801C3528_COUNT];

extern func_800B2A84_List D_801B3508;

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
} D_801B26F8_Node;

extern D_801B26F8_Node D_801B26F8[D_801B26F8_COUNT];

extern func_800B2A84_List D_801B26E8;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801B26D8_Node;

extern D_801B26D8_Node D_801B26D8[D_801B26D8_COUNT];

extern s32 D_801B26D0;

extern s32 D_801B26CC;

extern EffectAnimSet *D_801B26C8;

extern u8 D_801A19F0[];

extern u8 D_801A18B4[];

s32 func_801A1848(D_801B26D8_Node *arg0);

s32 func_801A15D0(D_801B26F8_Node *arg0);

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ VECTOR unk28;
    /** 0x38 */ VECTOR unk38;
} func_801A00F4_work; /* 0x48 */

#define D_801C3528_UNK0_FLAG_1 0x1
#define D_801C3528_UNK0_FLAG_2 0x2
#define D_801B2664_COUNT 24
#define D_801B3518_HALF 0x8000

extern BattleSpriteAnim D_801B1E50;
extern BattleSpriteAnim D_801B1EAC;
extern BattleSpriteAnim D_801B2024;
extern u8 D_801B2428[];
extern u8 D_801B2534[];
extern s32 D_801B2664[];
extern u8 D_801B3518[];
extern void *D_801C3518;
extern MATRIX D_801C3E88[];
extern MATRIX D_801C4888[];
extern MATRIX D_801C5288;
extern SVECTOR D_801C52A8;
extern s32 D_801C52B0;

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801B26D8_Node *task;
    D_801B26F8_Node *node;
    s32 i;

    D_801B26C8 = arg0;
    D_801B26CC = arg0->anims->parts->half[0].unk0;
    D_801B26D0 = arg0->slot;
    func_800B2A00(&D_801B26E8, D_801B26D8, sizeof(D_801B26D8_Node), D_801B26D8_COUNT);
    task = func_800B2A84(&D_801B26E8, func_801A1848);
    task->unkC = 0;
    func_800B2A00(&D_801B3508, D_801B26F8, sizeof(D_801B26F8_Node), D_801B26F8_COUNT);
    node = func_800B2A84(&D_801B3508, func_801A15D0);
    node->unkC = 0;
    for (i = 0; i < D_801C3528_COUNT; i++) {
        D_801C3528[i].unk0 = 0;
    }
    func_800C3BE0(D_801A18B4);
    func_800BB084(D_801A19F0);
    return &D_801B26E8;
}

static s32 func_801A00F4(D_801B26F8_Node *arg0) {
    BattleSpritePrim *prim;
    func_801A00F4_work *work;
    s32 alive;
    s32 joints;
    s32 joint;
    s32 i; // also holds the distance to move a sprite along its view direction, which the match needs
    s32 j;
    D_801C3528_Entry *pool = D_801C3528;

    work = func_800B3698(sizeof(func_801A00F4_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 47) {
        joints = D_800EF2D0[D_801B26D0].unk060.mesh->skeleton->count;
        for (i = 0; i < 2; i++) {
            for (j = 0; j < D_801C3528_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801C3528_COUNT) {
                break;
            }
            pool[j].unk0 = D_801C3528_UNK0_FLAG_1;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 1536 - (s16)(arg0->unkC * 40 - 0x800);
            if (joints != 0) {
                joint = rand() % joints;
            } else {
                joint = 0;
            }
            func_800B3960(&D_800EF2D0[D_801B26D0], joint, rand() % 4096, &pool[j].unk8);
            joint = 250 - arg0->unkC * 3;
            pool[j].unk8.vx += rand() % (joint * 2) - joint;
            pool[j].unk8.vy += rand() % (joint * 2) - joint;
            pool[j].unk8.vz += rand() % (joint * 2) - joint;
            pool[j].unk12 = -(rand() % 25 + 5);
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    alive = 0;
    prim->anim = &D_801B1EAC;
    prim->flags = 0;
    work->unk8 = D_800F02C8;
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    for (j = 0; j < D_801C3528_COUNT; j++) {
        if (pool[j].unk0 & D_801C3528_UNK0_FLAG_1) {
            gte_ldv0(&pool[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(pool[j].unk6);
            prim->frame = pool[j].unk4;
            gte_stlvnl(&work->unk38);
            VectorNormal(&work->unk38, &work->unk28);
            i = -(pool[j].unk6 >> 3);
            work->unk38.vx += work->unk28.vx * i >> 12;
            work->unk38.vy += work->unk28.vy * i >> 12;
            work->unk38.vz += work->unk28.vz * i >> 12;
            gte_SetTransVector(&work->unk38);
            D_801C3518 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801C3518);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)prim->nextOffset < 0) {
                    pool[j].unk0 = 0;
                } else {
                    alive++;
                    pool[j].unk4++;
                    pool[j].unk8.vy += pool[j].unk12;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801A00F4_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return alive == 0 ? 2 : 0;
}

static s32 func_801A06B4(D_801B26F8_Node *arg0) {
    BattleSpritePrim *prim;
    func_801A00F4_work *work;
    s32 alive;
    s32 joints;
    s32 joint;
    s32 i; // also holds the distance to move a sprite along its view direction, which the match needs
    s32 j;
    D_801C3528_Entry *pool = D_801C3528;

    work = func_800B3698(sizeof(func_801A00F4_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 47) {
        joints = D_800EF2D0[D_801B26D0].unk060.mesh->skeleton->count;
        for (i = 0; i < 2; i++) {
            for (j = 0; j < D_801C3528_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801C3528_COUNT) {
                break;
            }
            pool[j].unk0 = D_801C3528_UNK0_FLAG_2;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 1536 - (s16)(arg0->unkC * 32 - 0x300);
            if (joints != 0) {
                joint = rand() % joints;
            } else {
                joint = 0;
            }
            func_800B3960(&D_800EF2D0[D_801B26D0], joint, rand() % 4096, &pool[j].unk8);
            joint = 300 - arg0->unkC * 3;
            pool[j].unk8.vx += rand() % (joint * 2) - joint;
            pool[j].unk8.vy += rand() % (joint * 2) - joint;
            pool[j].unk8.vz += rand() % (joint * 2) - joint;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    alive = 0;
    prim->anim = &D_801B2024;
    prim->flags = 0;
    work->unk8 = D_800F02C8;
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    for (j = 0; j < D_801C3528_COUNT; j++) {
        if (pool[j].unk0 & D_801C3528_UNK0_FLAG_2) {
            gte_ldv0(&pool[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(pool[j].unk6);
            prim->frame = pool[j].unk4;
            gte_stlvnl(&work->unk38);
            VectorNormal(&work->unk38, &work->unk28);
            i = -(pool[j].unk6 >> 3);
            work->unk38.vx += work->unk28.vx * i >> 12;
            work->unk38.vy += work->unk28.vy * i >> 12;
            work->unk38.vz += work->unk28.vz * i >> 12;
            gte_SetTransVector(&work->unk38);
            D_801C3518 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801C3518);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)prim->nextOffset < 0) {
                    pool[j].unk0 = 0;
                } else {
                    alive++;
                    pool[j].unk4++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801A00F4_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return alive == 0 ? 2 : 0;
}

static s32 func_801A0C14(D_801B26F8_Node *arg0) {
    s32 slot = arg0->unkE;
    s32 value;
    u32 *colour; // the compiled code only matches the original when the store goes through a pointer

    if (arg0->unkC < 4) {
        value = 4096 - arg0->unkC * 1024;
        gte_SetFarColor(D_800E3D10.r, D_800E3D10.g, D_800E3D10.b);
        gte_ldrgb(&D_801B2664[0]);
        gte_lddp(value);
        gte_dpcs();
        gte_strgb(&D_800EF2D0[slot].unk028);
    } else if (arg0->unkC >= 42) {
        value = (arg0->unkC - 42) * 512;
        gte_SetFarColor(0, 0, 0);
        gte_ldrgb(&D_801B2664[arg0->unk1C]);
        gte_lddp(value);
        gte_dpcs();
        gte_strgb(&D_800EF2D0[slot].unk028);
    } else {
        value = (arg0->unkC - 4) % D_801B2664_COUNT;
        colour = &D_800EF2D0[slot].unk028.word;
        *colour = D_801B2664[value];
        arg0->unk1C = value;
    }
    D_800EF2D0[slot].flags |= BATTLE_SLOT_FLAG_UNK800;
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        if (arg0->unkC >= 50) {
            D_800EF2D0[slot].flags &= ~BATTLE_SLOT_FLAG_UNK800;
            return 2;
        }
    }
    return 0;
}

static void func_801A0E1C(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        arg1[i] = joints[i].mtx;
    }
}

static void func_801A0EA4(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        joints[i].mtx = arg1[i];
    }
}

static void func_801A0F2C(BattleEffectSlot *arg0) {
    func_801A0F2C_work *work = func_800B3698(sizeof(func_801A0F2C_work));
    struct EffectAttachment *attach = &arg0->unk060;
    s32 head;

    CompMatrix(&D_800F02C8, &arg0->mtx, &work->unk0);
    func_800BD1B4(attach, &work->unk0);
    work->unk20.unk18 = 320;
    work->unk20.unk14 = 0;
    work->unk20.unk16 = 0;
    work->unk20.unk1A = 216;

    work->unk20.unk04 = (func_800BB368_out *)D_800F085C;
    work->unk20.unk10 = D_800FA4FC;
    work->unk20.unk1C.word = arg0->unk028.word;
    work->unk20.unk20 = arg0->unk07C;
    work->unk20.unk28 = work->unk20.unk29 = work->unk20.unk2A = arg0->unk7;
    head = D_800FA5F0;
    D_800FA5F0 = func_800BB1B4(attach->mesh, &work->unk20, D_800FA5E8->ot, 4, head);
    func_800B36B8(sizeof(func_801A0F2C_work));
}

static s32 func_801A101C(D_801B26F8_Node *arg0) {
    MATRIX mtx;
    s32 parts;
    s32 colour;

    if (arg0->unkC == 0) {
        func_801A0E1C(&D_800EF2D0[D_801B26D0].unk060, D_801C3E88);
        D_800EF2D0[D_801B26D0].unk07C &= ~2;
        D_801C5288 = D_800EF2D0[D_801B26D0].mtx;
    }
    func_801A0E1C(&D_800EF2D0[D_801B26D0].unk060, D_801C4888);
    parts = D_800EF2D0[D_801B26D0].unk07C;
    colour = *(s32 *)&D_800EF2D0[D_801B26D0].unk028;
    if (arg0->unkC >= 7) {
        mtx = D_800EF2D0[D_801B26D0].mtx;
        D_800EF2D0[D_801B26D0].mtx = D_801C5288;
    }
    D_800EF2D0[D_801B26D0].unk07C = 2;
    func_801A0EA4(&D_800EF2D0[D_801B26D0].unk060, D_801C3E88);
    if (arg0->unkC >= 16) {
        s32 level = (arg0->unkC - 16) * 256;

        gte_SetFarColor(0, 0, 0);
        gte_ldrgb(&D_800EF2D0[D_801B26D0].unk028);
        gte_lddp(level);
        gte_dpcs();
        gte_strgb(&D_800EF2D0[D_801B26D0].unk028);
        D_800EF2D0[D_801B26D0].unk028.cv.cd = 2;
        D_800EF2D0[D_801B26D0].unk7 = 0;
    }
    func_801A0F2C(&D_800EF2D0[D_801B26D0]);
    func_801A0EA4(&D_800EF2D0[D_801B26D0].unk060, D_801C4888);
    D_800EF2D0[D_801B26D0].unk07C = parts;
    *(s32 *)&D_800EF2D0[D_801B26D0].unk028 = colour;
    if (arg0->unkC >= 7) {
        D_800EF2D0[D_801B26D0].mtx = mtx;
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC > 32) * 2;
}

static s32 func_801A1464(D_801B26F8_Node *arg0) {
    void **head;
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    MATRIX *view;
    s32 x;
    BattleSpritePrim *prim;

    rot.vx = 0;
    rot.vy = arg0->unkE * 0x800;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    view = func_800C96E4(&D_801C52A8, arg0->unk1C, -(arg0->unk1C >> 4));
    x = view->t[0];
    m.t[0] = arg0->unkE != 0 ? x + 200 : x - 200;
    m.t[1] = view->t[1] - 60;
    m.t[2] = view->t[2];
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801C3518;
    prim->anim = &D_801B1E50;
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

s32 func_801A15D0(D_801B26F8_Node *arg0) {
    D_801B26F8_Node *node;

    func_800B3960(&D_800EF2D0[D_801B26D0], 240, ONE, &D_801C52A8);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        D_801C52B0 = startVibration(D_801B2428, 1, 0x80);
    }
    if (arg0->unkC == 12) {
        node = func_800B2A84(&D_801B3508, func_801A00F4);
        node->unkC = 0;
        arg0->unkE = 0;
    }
    if (arg0->unkC == 12) {
        node = func_800B2A84(&D_801B3508, func_801A06B4);
        node->unkC = 0;
    }
    if (arg0->unkC == 8) {
        node = func_800B2A84(&D_801B3508, func_801A0C14);
        node->unkC = 0;
        node->unkE = D_801B26D0;
    }
    if (arg0->unkC == 18) {
        node = func_800B2A84(&D_801B3508, func_801A101C);
        node->unkC = 0;
    }
    if (arg0->unkC >= 125 && arg0->unkC < 136 && arg0->unkC % 2 == 1) {
        node = func_800B2A84(&D_801B3508, func_801A1464);
        node->unkC = 0;
        node->unkE = arg0->unkE & 1;
        node->unk1C = 0x800;
        arg0->unkE++;
    }
    if (arg0->unkC == 130) {
        func_800BFE1C(D_801B26C8->anims->parts);
    }
    if (arg0->unkC == 1) {
        func_800C4784(D_801B2534, 0, &D_801C52A8);
    }
    if (arg0->unkC == 197) {
        if (isVibrationPlaying(D_801C52B0) != 0) {
            stopVibration(D_801C52B0);
        }
    }
    arg0->unkC++;
    return (arg0->unkC > 200) * 2;
}

s32 func_801A1848(D_801B26D8_Node *arg0) {
    s32 active;

    D_801C3518 = (arg0->unkC & 1) ? D_801B3518 + D_801B3518_HALF : D_801B3518;
    active = func_800B2B68(&D_801B3508);
    arg0->unkC++;
    return (active == 0) * 2;
}
