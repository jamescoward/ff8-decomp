#include "common.h"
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
#include "psxsdk/inline_c.h"
#include "effect/effect_157.h"
#include "effect/gte_func_8019A970.h"
#include "effect/gte_func_801ABBD8.h"

#define D_801E7C1C_COUNT 2

#define D_801E7C4C_COUNT 100

#define D_801E8A6C_HALF 0xC000

#define D_801E8A8C_COUNT 4

#define D_801E8B1C_COUNT 100

#define D_801E8B1C_UNK0_FLAG_1 0x1
#define D_801E8B1C_UNK0_FLAG_2 0x2
#define D_801E8B1C_UNK0_FLAG_4 0x4

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801E7C1C_Node;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
} D_801E7C4C_Node;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ u8 pad10[8];
} D_801E8B1C_Entry;

extern u8 D_801A229C[];

extern u8 D_801A2388[];

extern BattleSpriteAnim D_801E35A8;

extern BattleSpriteAnim D_801E3754;

extern BattleSpriteAnim D_801E37C8;

extern BattleSpriteAnim D_801E3974;

extern s32 D_801E3A50[];

extern s32 D_801E4D70[];

extern s32 D_801E5BE8[];

extern s32 D_801E6870[];

extern s32 D_801E6F58[];

extern u8 D_801E7940[];

extern u8 D_801E79F0[];

extern VECTOR D_801E7BDC;

extern MATRIX D_801E7BEC;

extern EffectAnimSet *D_801E7C0C;

extern s32 D_801E7C10;

extern s32 D_801E7C14;

extern D_801E7C1C_Node D_801E7C1C[D_801E7C1C_COUNT];

extern func_800B2A84_List D_801E7C3C;

extern D_801E7C4C_Node D_801E7C4C[D_801E7C4C_COUNT];

extern func_800B2A84_List D_801E8A5C;

extern u8 *D_801E8A6C;

extern void *D_801E8A70;

extern SVECTOR D_801E8A74;

extern SVECTOR D_801E8A7C;

extern SVECTOR D_801E8A84;

extern SVECTOR D_801E8A8C[D_801E8A8C_COUNT];

extern VECTOR D_801E8AAC;

extern VECTOR D_801E8ABC;

extern s32 D_801E8ACC;

extern s32 D_801E8AD0;

extern MATRIX D_801E8ADC;

extern MATRIX D_801E8AFC;

extern D_801E8B1C_Entry D_801E8B1C[D_801E8B1C_COUNT];

s32 func_801A0B10(D_801E7C4C_Node *arg0);

static s32 func_801A1BD8(D_801E7C4C_Node *arg0);

static s32 func_801A2200(D_801E7C1C_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801E7C1C_Node *root;
    D_801E7C4C_Node *task;
    s32 i;

    D_801E8A6C = D_801A2388;
    D_801E7C0C = arg0;
    D_801E7C10 = arg0->anims->parts->half[0].unk0;
    D_801E7C14 = arg0->slot;
    func_800B2A00(&D_801E7C3C, D_801E7C1C, sizeof(D_801E7C1C_Node), D_801E7C1C_COUNT);
    root = func_800B2A84(&D_801E7C3C, func_801A2200);
    root->unkC = 0;
    func_800B2A00(&D_801E8A5C, D_801E7C4C, sizeof(D_801E7C4C_Node), D_801E7C4C_COUNT);
    task = func_800B2A84(&D_801E8A5C, func_801A1BD8);
    task->unkC = 0;
    task->unkE = 0;
    for (i = 0; i < D_801E8B1C_COUNT; i++) {
        D_801E8B1C[i].unk0 = 0;
    }
    func_800C3BE0(D_801A229C);
    func_800BB084(D_801A2388);
    return &D_801E7C3C;
}

static s32 func_801A0108(D_801E7C4C_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = m.t[1] = m.t[2] = 0;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_801E8ADC, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801E3A50;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC < 4) {
        prim->depth = ONE - (arg0->unkC << 10);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    } else if (arg0->unkC >= 22) {
        prim->depth = (arg0->unkC - 22) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801E8A70 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801E8A70);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    return ++arg0->unkC > 29 ? 2 : 0;
}

static s32 func_801A0288(D_801E7C4C_Node *arg0) {
    SVECTOR pos;
    VECTOR dir;
    BattleSpritePrim *prim;
    s32 active;
    void *head;
    s32 i;
    s32 j; // also holds the distance to move a sprite along its view direction, which the match needs

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801E37C8;
    prim->flags = 0;
    gte_SetRotMatrix(&D_801E7BEC);
    gte_SetLightMatrix(&D_801E8ADC);
    gte_func_801ABBD8_ldbk(&D_801E8ADC);
    for (i = 0; i < D_801E8B1C_COUNT; i++) {
        if (D_801E8B1C[i].unk0 & D_801E8B1C_UNK0_FLAG_1) {
            pos.vx = D_801E8B1C[i].unk8.pad * rcos(D_801E8B1C[i].unk8.vx) >> 12;
            pos.vy = D_801E8B1C[i].unk8.pad * rsin(D_801E8B1C[i].unk8.vx) >> 12;
            pos.vz = D_801E8B1C[i].unk8.vz;
            gte_ldv0(&pos);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_8019A970(D_801E8B1C[i].unk6);
            prim->frame = D_801E8B1C[i].unk4;
            gte_stlvnl(D_801E7BEC.t);
            VectorNormal((VECTOR *)D_801E7BEC.t, &dir);
            j = -(D_801E8B1C[i].unk6 >> 3);
            D_801E7BEC.t[0] += dir.vx * j >> 12;
            D_801E7BEC.t[1] += dir.vy * j >> 12;
            D_801E7BEC.t[2] += dir.vz * j >> 12;
            gte_SetTransMatrix(&D_801E7BEC);
            head = D_801E8A70;
            D_801E8A70 = func_800C9E10(prim, D_800FA5E8->ot, 2, head);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801E8B1C[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801E8B1C[i].unk0 = 0;
                } else {
                    active++;
                    D_801E8B1C[i].unk8.vx += D_801E8B1C[i].unk8.vy;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 31) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < D_801E8B1C_COUNT; j++) {
                if (D_801E8B1C[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801E8B1C_COUNT) {
                break;
            }
            D_801E8B1C[j].unk0 = D_801E8B1C_UNK0_FLAG_1;
            D_801E8B1C[j].unk4 = 0;
            D_801E8B1C[j].unk6 = rand() % 1024 + 0x300;
            D_801E8B1C[j].unk8.vx = rand() % 4096;
            D_801E8B1C[j].unk8.vy = rand() % 50 + 10;
            D_801E8B1C[j].unk8.vz = -(rand() % 600 + 10);
            D_801E8B1C[j].unk8.pad = rand() % 1300 + 300;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A0744(D_801E7C4C_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = m.t[1] = m.t[2] = 0;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_801E8AFC, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801E6F58;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC < 8) {
        prim->depth = ONE - (arg0->unkC << 9);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801E8A70 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801E8A70);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C -= arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 24;
    return ++arg0->unkC > 9 ? 2 : 0;
}

static s32 func_801A08C8(D_801E7C4C_Node *arg0) {
    VECTOR dir;
    BattleSpritePrim *prim;
    s32 push;

    gte_SetRotMatrix(&D_801E7BEC);
    gte_SetLightMatrix(&D_801E8AFC);
    gte_func_801ABBD8_ldbk(&D_801E8AFC);
    gte_ldv0(&D_801E8A8C[arg0->unkE]);
    gte_mvmva(1, 1, 0, 1, 0);
    gte_func_8019A970(arg0->unk1C);
    gte_stlvnl(D_801E7BEC.t);
    VectorNormal((VECTOR *)D_801E7BEC.t, &dir);
    push = -(arg0->unk1C >> 3);
    D_801E7BEC.t[0] += dir.vx * push >> 12;
    D_801E7BEC.t[1] += dir.vy * push >> 12;
    D_801E7BEC.t[2] += dir.vz * push >> 12;
    gte_SetTransMatrix(&D_801E7BEC);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801E3754;
    prim->frame = arg0->unkC & 3;
    prim->flags = 0;
    D_801E8A70 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801E8A70);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    D_801E8A8C[arg0->unkE].vz -= arg0->unk14;
    return ++arg0->unkC > 4 ? 2 : 0;
}

#ifdef NON_MATCHING
s32 func_801A0B10(D_801E7C4C_Node *arg0) {
    VECTOR trans;
    BattleSpritePrim *prim;
    s32 active;
    s32 spread;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801E3974;
    prim->flags = 0;
    gte_SetRotMatrix(&D_801E7BEC);
    gte_SetLightMatrix(&D_801E8AFC);
    gte_func_801ABBD8_ldbk(&D_801E8AFC);
    for (i = 0; i < D_801E8B1C_COUNT; i++) {
        if (D_801E8B1C[i].unk0 & D_801E8B1C_UNK0_FLAG_2) {
            gte_ldv0(&D_801E8B1C[i].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_8019A970(D_801E8B1C[i].unk6);
            prim->frame = D_801E8B1C[i].unk4;
            gte_stlvnl(D_801E7BEC.t);
            gte_stlvl(&trans);
            gte_SetTransVector(&trans);
            D_801E8A70 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801E8A70);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801E8B1C[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801E8B1C[i].unk0 = 0;
                } else {
                    active++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 5) {
        spread = arg0->unkC * 30 + 350;
        for (i = 0; i < 6; i++) {
            for (j = 0; j < D_801E8B1C_COUNT; j++) {
                if (D_801E8B1C[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801E8B1C_COUNT) {
                break;
            }
            D_801E8B1C[j].unk0 = D_801E8B1C_UNK0_FLAG_2;
            D_801E8B1C[j].unk4 = 0;
            D_801E8B1C[j].unk6 = rand() % 896 + 0x200;
            D_801E8B1C[j].unk8 = D_801E8A8C[arg0->unkE];
            D_801E8B1C[j].unk8.vx += rand() % spread - (spread >> 1);
            D_801E8B1C[j].unk8.vy += rand() % spread - (spread >> 1);
            D_801E8B1C[j].unk8.vz += rand() % arg0->unk14;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}
#else
INCLUDE_ASM("asm/ovl/effect_157/nonmatchings/effect_157", func_801A0B10);
#endif

static s32 func_801A0F1C(D_801E7C4C_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = arg0->unk10;
    rot.vy = 0;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = D_801E8A8C[arg0->unkE].vx;
    m.t[1] = D_801E8A8C[arg0->unkE].vy;
    m.t[2] = D_801E8A8C[arg0->unkE].vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_801E8AFC, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801E4D70;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02;
    if (arg0->unkC >= 8) {
        prim->depth = (arg0->unkC - 8) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801E8A70 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801E8A70);
    func_800B36B8(sizeof(BattleEffectPrim));
    rot.vx = 0;
    rot.vy = arg0->unk10;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    scale.vx = scale.vy = scale.vz = arg0->unk1C + 0x2A0;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    prim->dispatch = D_801E5BE8;
    D_801E8A70 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801E8A70);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    D_801E8A8C[arg0->unkE].vz -= arg0->unk14;
    arg0->unk14 -= arg0->unk14 / 6;
    arg0->unk10 += arg0->unk12;
    arg0->unk18 += arg0->unk1A;
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 8;
    return ++arg0->unkC > 15 ? 2 : 0;
}

static s32 func_801A11EC(D_801E7C4C_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = arg0->unk20;
    rot.vy = 0;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = D_801E8A8C[arg0->unkE].vx;
    m.t[1] = D_801E8A8C[arg0->unkE].vy;
    m.t[2] = D_801E8A8C[arg0->unkE].vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C + 0xA00;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_801E8AFC, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801E6870;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 8) {
        prim->depth = (arg0->unkC - 8) * 409;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801E8A70 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801E8A70);
    func_800B36B8(sizeof(BattleEffectPrim));
    rot.vx = arg0->unk20 + 0x400;
    rot.vy = 0;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &m);
    scale.vx = scale.vy = scale.vz = arg0->unk1C + 0xA00;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_801E8ADC, &m, &m);
    SetRotMatrix(&m);
    D_801E8A70 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801E8A70);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1A -= arg0->unk1A >> 4;
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 8;
    return ++arg0->unkC > 17 ? 2 : 0;
}

static s32 func_801A1488(D_801E7C4C_Node *arg0) {
    BattleSpritePrim *prim;
    s32 active;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801E35A8;
    prim->flags = 0;
    for (i = 0; i < D_801E8B1C_COUNT; i++) {
        if (D_801E8B1C[i].unk0 & D_801E8B1C_UNK0_FLAG_4) {
            prim->frame = D_801E8B1C[i].unk4;
            func_800C96E4(&D_801E8B1C[i].unk8, D_801E8B1C[i].unk6, -(D_801E8B1C[i].unk6 >> 4));
            D_801E8A70 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801E8A70);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801E8B1C[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801E8B1C[i].unk0 = 0;
                } else {
                    active++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 5) {
        for (i = 0; i < 6; i++) {
            for (j = 0; j < D_801E8B1C_COUNT; j++) {
                if (D_801E8B1C[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801E8B1C_COUNT) {
                break;
            }
            D_801E8B1C[j].unk0 = D_801E8B1C_UNK0_FLAG_4;
            D_801E8B1C[j].unk4 = 0;
            D_801E8B1C[j].unk6 = rand() % 2816 + 0x600;
            D_801E8B1C[j].unk8 = D_801E8A84;
            D_801E8B1C[j].unk8.vx += rand() % 1200 - 600;
            D_801E8B1C[j].unk8.vy += rand() % 1200 - 600;
            D_801E8B1C[j].unk8.vz += rand() % 1200 - 600;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A17B8(D_801E7C4C_Node *arg0) {
    D_801E7C4C_Node *node;
    D_801E7C4C_Node *ring;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        D_801E8A8C[arg0->unkE].vx = D_801E8A8C[arg0->unkE].vy = D_801E8A8C[arg0->unkE].vz = 0;
        if (arg0->unkC == 0) {
            node = func_800B2A84(&D_801E8A5C, func_801A0744);
            node->unkC = 0;
            node->unk1C = 0x4000;
            node->unk1E = 0x800;
        }
    }
    if (arg0->unkC == 8) {
        node = func_800B2A84(&D_801E8A5C, func_801A08C8);
        node->unkC = 0;
        node->unkE = arg0->unkE;
        arg0->unk14 = node->unk14 = (D_801E8AD0 * 0xB00 >> 12) / 4;
        node->unk1C = 0xD00;
    }
    if (arg0->unkC == 9) {
        node = func_800B2A84(&D_801E8A5C, func_801A0B10);
        node->unkC = 0;
        node->unkE = arg0->unkE;
        node->unk14 = arg0->unk14;
    }
    if (arg0->unkC == 12) {
        node = func_800B2A84(&D_801E8A5C, func_801A0F1C);
        node->unkC = 0;
        node->unkE = arg0->unkE;
        node->unk10 = rand() % 4096;
        node->unk12 = rand() % 70 + 25;
        node->unk14 = ((D_801E8AD0 + (rand() % 600 - 300)) * 0x500 >> 12) / 5;
        node->unk18 = rand() % 4096;
        node->unk1A = rand() % 70 + 25;
        node->unk1C = node->unk1E = (rand() % 1536 + 0x700) / 8;
        ring = func_800B2A84(&D_801E8A5C, func_801A11EC);
        ring->unkC = 0;
        ring->unkE = arg0->unkE;
        ring->unk18 = rand() % 4096;
        ring->unk1A = rand() % 50 + 20;
        ring->unk1C = ring->unk1E = node->unk1E;
        ring->unk20 = rand() % 4096;
    }
    if (arg0->unkC == 15) {
        node = func_800B2A84(&D_801E8A5C, func_801A1488);
        node->unkC = 0;
    }
    return ++arg0->unkC > 21 ? 2 : 0;
}

static s32 func_801A1BD8(D_801E7C4C_Node *arg0) {
    VECTOR vec;
    SVECTOR unused; // never used, but the match needs its room on the stack
    D_801E7C4C_Node *node;

    func_800C6F88(func_800C6EAC(&D_801E7BDC, &D_801E8AAC, &vec), &D_801E8ADC, &vec);
    D_801E8ADC.t[0] = D_801E8A74.vx;
    D_801E8ADC.t[1] = D_801E8A74.vy;
    D_801E8ADC.t[2] = D_801E8A74.vz;
    CompMatrix(&D_800F02C8, &D_801E8ADC, &D_801E8ADC);
    func_800C6F88(func_800C6EAC(&D_801E7BDC, &D_801E8ABC, &vec), &D_801E8AFC, &vec);
    D_801E8AFC.t[0] = D_801E8A7C.vx;
    D_801E8AFC.t[1] = D_801E8A7C.vy;
    D_801E8AFC.t[2] = D_801E8A7C.vz;
    CompMatrix(&D_800F02C8, &D_801E8AFC, &D_801E8AFC);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_800C6DEC(&D_800EF2D0[D_801E7C10], &D_801E8A84);
        func_800B3960(&D_800EF2D0[D_801E7C14], 0xF0, 0x1000, &D_801E8A74);
        vec.vx = 0;
        vec.vy = 550;
        vec.vz = -640;
        ApplyMatrixLV(&D_800EF2D0[D_801E7C14].mtx, &vec, &vec);
        D_801E8A74.vx += vec.vx;
        D_801E8A74.vy += vec.vy;
        D_801E8A74.vz += vec.vz;
        D_801E8AAC.vx = D_801E8A84.vx - D_801E8A74.vx;
        D_801E8AAC.vy = D_801E8A84.vy - D_801E8A74.vy;
        D_801E8AAC.vz = D_801E8A84.vz - D_801E8A74.vz;
        D_801E8ACC = SquareRoot0(VectorNormal(&D_801E8AAC, &D_801E8AAC));
    }
    if (arg0->unkC == 1) {
        node = func_800B2A84(&D_801E8A5C, func_801A0108);
        node->unkC = 0;
        node->unk18 = rand() % 4096;
        node->unk1A = rand() % 50 + 30;
        node->unk1C = 0x1400;
        node = func_800B2A84(&D_801E8A5C, func_801A0108);
        node->unkC = 0;
        node->unk18 = rand() % 4096;
        node->unk1A = -(rand() % 60 + 20);
        node->unk1C = 0xF00;
    }
    if (arg0->unkC == 2) {
        node = func_800B2A84(&D_801E8A5C, func_801A0288);
        node->unkC = 0;
    }
    if (arg0->unkC == 19) {
        func_800B3960(&D_800EF2D0[D_801E7C14], 0xF0, 0x1000, &D_801E8A7C);
        vec.vx = 0;
        vec.vy = 900;
        vec.vz = -1350;
        ApplyMatrixLV(&D_800EF2D0[D_801E7C14].mtx, &vec, &vec);
        D_801E8A7C.vx += vec.vx;
        D_801E8A7C.vy += vec.vy;
        D_801E8A7C.vz += vec.vz;
        D_801E8ABC.vx = D_801E8A84.vx - D_801E8A7C.vx;
        D_801E8ABC.vy = D_801E8A84.vy - D_801E8A7C.vy;
        D_801E8ABC.vz = D_801E8A84.vz - D_801E8A7C.vz;
        D_801E8AD0 = SquareRoot0(VectorNormal(&D_801E8ABC, &D_801E8ABC));
    }
    if (arg0->unkC == 20 || arg0->unkC == 32 || arg0->unkC == 43) {
        node = func_800B2A84(&D_801E8A5C, func_801A17B8);
        node->unkC = 0;
        node->unkE = arg0->unkE;
        arg0->unkE++;
    }
    if (arg0->unkC == 65) {
        func_800BFE1C(D_801E7C0C->anims->parts);
    }
    if (arg0->unkC == 1) {
        func_800C4764(D_801E7940, 0, 0x80);
    }
    if (arg0->unkC == 20) {
        func_800C4764(D_801E79F0, 0, 0x80);
    }
    return ++arg0->unkC > 70 ? 2 : 0;
}

static s32 func_801A21A8(D_801E7C1C_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801E8A6C, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

static s32 func_801A2200(D_801E7C1C_Node *arg0) {
    D_801E7C1C_Node *task;
    s32 count;

    D_801E8A70 = (arg0->unkC & 1) ? D_801E8A6C + D_801E8A6C_HALF : D_801E8A6C;
    count = func_800B2B68(&D_801E8A5C);
    if (count == 0) {
        task = func_800B2A84(&D_801E7C3C, func_801A21A8);
        task->unkC = 0;
        task->unkE = 0;
    }
    arg0->unkC++;
    return (count == 0) * 2;
}
