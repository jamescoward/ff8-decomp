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
#include "effect/effect_305.h"

extern void *D_801C6508;

extern s32 D_801B4CA0[];

extern s32 D_801B4FA0[];

extern BattleSpriteAnim D_801B4764;

#define D_801C6518_COUNT 100

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801C6518_Entry;

extern D_801C6518_Entry D_801C6518[D_801C6518_COUNT];

extern BattleSpriteAnim D_801B4960;

extern func_800B2A84_List D_801B64F8;

extern s32 D_801B5268[];

#define D_801C6E78_COUNT 100

extern D_801C6518_Entry D_801C6E78[D_801C6E78_COUNT];

extern BattleSpriteAnim D_801B4B0C;

extern s32 D_801B56BC;

extern s32 D_801B56C0;

#define D_801B6508_HALF 0x8000

extern u8 D_801B6508[];

#define D_801B56C8_COUNT 1

#define D_801B56E8_COUNT 100

extern EffectAnimSet *D_801B56B8;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
} D_801B56C8_Node;

extern D_801B56C8_Node D_801B56C8[D_801B56C8_COUNT];

extern func_800B2A84_List D_801B56D8;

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
} D_801B56E8_Node;

extern D_801B56E8_Node D_801B56E8[D_801B56E8_COUNT];

extern u8 D_801A1EC4[];

extern u8 D_801A3D44[];

extern struct EffectMesh D_801C77D8;

extern func_800B3B54_arg2 D_801A21D0;

extern u8 D_801B5530[];

static s32 func_801A1888(D_801B56E8_Node *arg0);

static s32 func_801A1E58(D_801B56C8_Node *arg0);

#define D_801C6518_UNK0_FLAG_1 0x1

extern SVECTOR D_801C6510;

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801B56C8_Node *root;
    D_801B56E8_Node *task;
    s32 i;

    D_801B56B8 = arg0;
    D_801B56BC = arg0->anims->parts->half[0].unk0;
    D_801B56C0 = arg0->slot;
    func_800B2A00(&D_801B56D8, D_801B56C8, sizeof(D_801B56C8_Node), D_801B56C8_COUNT);
    root = func_800B2A84(&D_801B56D8, func_801A1E58);
    root->unkC = 0;
    func_800B2A00(&D_801B64F8, D_801B56E8, sizeof(D_801B56E8_Node), D_801B56E8_COUNT);
    task = func_800B2A84(&D_801B64F8, func_801A1888);
    task->unkC = 0;
    for (i = 0; i < D_801C6518_COUNT; i++) {
        D_801C6518[i].unk0 = 0;
    }
    for (i = 0; i < D_801C6E78_COUNT; i++) {
        D_801C6E78[i].unk0 = 0;
    }
    func_800C3BE0(D_801A1EC4);
    func_800BB084(D_801A3D44);
    return &D_801B56D8;
}

static s32 func_801A0114(D_801B56E8_Node *arg0) {
    SVECTOR angle;
    MATRIX mtx;
    VECTOR scale;
    BattleEffectPrim *prim;

    angle.vx = 0;
    angle.vy = arg0->unk18;
    angle.vz = arg0->unk1A;
    RotMatrixYXZ(&angle, &mtx);
    mtx.t[0] = arg0->unk10.vx;
    mtx.t[1] = arg0->unk10.vy;
    mtx.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    func_800C96E4(&arg0->unk10, 0, -(arg0->unk1C >> 3));
    SetRotMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801B4CA0;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 0) {
        prim->depth = arg0->unkC * (ONE / 2);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    // func_800CBC68 takes and returns the primitive pointer as an s32.
    D_801C6508 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801C6508);
    D_801C6508 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801C6508);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC > 1) * 2;
}

static s32 func_801A02A4(D_801B56E8_Node *arg0) {
    BattleSpritePrim *prim;
    VECTOR dir;
    s32 amount;
    s32 active;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    *(s32 *)&prim->colour = 0x404040; // stored as one word
    active = 0;
    prim->anim = &D_801B4960;
    prim->flags = BATTLE_SPRITE_FLAG_COLOUR;
    for (i = 0; i < D_801C6518_COUNT; i++) {
        if (D_801C6518[i].unk0 & D_801C6518_UNK0_FLAG_1) {
            prim->frame = D_801C6518[i].unk4;
            func_800C96E4(&D_801C6518[i].unk8, D_801C6518[i].unk6, -(D_801C6518[i].unk6 >> 4));
            D_801C6508 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801C6508);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801C6518[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801C6518[i].unk0 = 0;
                } else {
                    active++;
                    D_801C6518[i].unk6 += 24;
                    D_801C6518[i].unk8.vx += D_801C6518[i].unk10.vx;
                    D_801C6518[i].unk8.vy += D_801C6518[i].unk10.vy;
                    D_801C6518[i].unk8.vz += D_801C6518[i].unk10.vz;
                    D_801C6518[i].unk10.vx -= D_801C6518[i].unk10.vx >> 3;
                    D_801C6518[i].unk10.vz -= D_801C6518[i].unk10.vz >> 3;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 24) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < D_801C6518_COUNT; j++) {
                if (D_801C6518[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801C6518_COUNT) {
                break;
            }
            D_801C6518[j].unk0 = D_801C6518_UNK0_FLAG_1;
            D_801C6518[j].unk4 = 0;
            D_801C6518[j].unk6 = rand() % 1536 + 0x400;
            D_801C6518[j].unk8 = D_801C6510;
            dir.vx = rand() % 4096 - 2048;
            dir.vy = rand() % 4096 - 2048;
            dir.vz = rand() % 4096 - 2048;
            VectorNormal(&dir, &dir);
            amount = rand() % 20;
            D_801C6518[j].unk8.vx += amount * dir.vx >> 12;
            D_801C6518[j].unk8.vy += amount * dir.vy >> 12;
            D_801C6518[j].unk8.vz += amount * dir.vz >> 12;
            amount = rand() % 50 + 20;
            D_801C6518[j].unk10.vx = amount * dir.vx >> 12;
            D_801C6518[j].unk10.vy = -(rand() % 35 + 10);
            D_801C6518[j].unk10.vz = amount * dir.vz >> 12;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 16 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A0730(D_801B56E8_Node *arg0) {
    SVECTOR angle;
    MATRIX mtx;
    VECTOR scale;
    BattleEffectPrim *prim;

    angle.vx = 0;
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
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801B4FA0;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 0) {
        prim->depth = arg0->unkC * (ONE / 8);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    // func_800CBC68 takes and returns the primitive pointer as an s32.
    D_801C6508 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801C6508);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 8;
    arg0->unkC++;
    return (arg0->unkC > 8) * 2;
}

static s32 func_801A08A0(D_801B56E8_Node *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unk10, arg0->unk1C, -(arg0->unk1C >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801C6508; // going through a pointer is needed for the match
    prim->anim = &D_801B4764;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC > 15) * 2;
}

static s32 func_801A0968(D_801B56E8_Node *arg0) {
    BattleSpritePrim *prim;
    VECTOR dir;
    s32 amount;
    s32 angle;
    s32 active;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801B4960;
    *(u32 *)&prim->colour = 0x404040;
    active = 0;
    prim->flags = BATTLE_SPRITE_FLAG_COLOUR;
    for (i = 0; i < D_801C6518_COUNT; i++) {
        if (D_801C6518[i].unk0 & arg0->unkE) {
            prim->frame = D_801C6518[i].unk4;
            func_800C96E4(&D_801C6518[i].unk8, D_801C6518[i].unk6, -(D_801C6518[i].unk6 >> 4));
            D_801C6508 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801C6508);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801C6518[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801C6518[i].unk0 = 0;
                } else {
                    active++;
                    D_801C6518[i].unk6 += 32;
                    D_801C6518[i].unk8.vx += D_801C6518[i].unk10.vx;
                    D_801C6518[i].unk8.vz += D_801C6518[i].unk10.vz;
                    D_801C6518[i].unk10.vx -= D_801C6518[i].unk10.vx >> 3;
                    D_801C6518[i].unk10.vz -= D_801C6518[i].unk10.vz >> 3;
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
            for (j = 0; j < D_801C6518_COUNT; j++) {
                if (D_801C6518[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801C6518_COUNT) {
                break;
            }
            D_801C6518[j].unk0 = arg0->unkE;
            D_801C6518[j].unk4 = 0;
            D_801C6518[j].unk6 = rand() % 1536 + 0x800;
            D_801C6518[j].unk8 = arg0->unk10;
            angle = rand() % 4096;
            dir.vx = rcos(angle);
            dir.vz = rsin(angle);
            amount = rand() % 50 + 50;
            D_801C6518[j].unk8.vx += amount * dir.vx >> 12;
            D_801C6518[j].unk8.vz += amount * dir.vz >> 12;
            amount = rand() % 30 + 20;
            D_801C6518[j].unk10.vx = amount * dir.vx >> 12;
            D_801C6518[j].unk10.vz = amount * dir.vz >> 12;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 16 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A0D38(D_801B56E8_Node *arg0) {
    D_801B56E8_Node *node;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkE > 0) {
        arg0->unkE--;
        return 0;
    }
    node = func_800B2A84(&D_801B64F8, func_801A0730);
    node->unkC = 0;
    node->unk10 = arg0->unk10;
    node->unk18 = rand() % 2048;
    node->unk1C = 0x400;
    node->unk1E = 0x100;
    node = func_800B2A84(&D_801B64F8, func_801A08A0);
    node->unkC = 0;
    node->unk10 = arg0->unk10;
    node->unk10.vy = -200;
    node->unk1C = rand() % 2304 + 0xC00;
    node = func_800B2A84(&D_801B64F8, func_801A0968);
    node->unkC = 0;
    node->unkE = 1 << arg0->unk18;
    node->unk10 = arg0->unk10;
    return 2;
}

static s32 func_801A0ED8(D_801B56E8_Node *arg0) {
    SVECTOR angle;
    MATRIX mtx;
    MATRIX turn;
    VECTOR scale;
    BattleEffectPrim *prim;

    angle.vx = 0;
    angle.vy = arg0->unk1A;
    angle.vz = 0;
    RotMatrix(&angle, &turn);
    angle.vx = 0x400;
    angle.vy = arg0->unk18;
    angle.vz = 0;
    RotMatrixYXZ(&angle, &mtx);
    mtx.t[0] = arg0->unk10.vx;
    mtx.t[1] = arg0->unk10.vy;
    mtx.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    MulMatrix(&mtx, &turn);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801B5268;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC > 0) {
        prim->depth = (arg0->unkC - 1) * (ONE / 4);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    // func_800CBC68 takes and returns the primitive pointer as an s32.
    D_801C6508 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801C6508);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 8;
    arg0->unkC++;
    return (arg0->unkC > 4) * 2;
}

static s32 func_801A1088(D_801B56E8_Node *arg0) {
    BattleSpritePrim *prim;
    VECTOR dir;
    s32 amount;
    s32 active;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801B4B0C;
    prim->flags = BATTLE_SPRITE_FLAG_ROTATE;
    for (i = 0; i < D_801C6E78_COUNT; i++) {
        if (D_801C6E78[i].unk0 & arg0->unkE) {
            prim->frame = D_801C6E78[i].unk4;
            prim->angle = D_801C6E78[i].unk10.pad;
            func_800C96E4(&D_801C6E78[i].unk8, D_801C6E78[i].unk6, -(D_801C6E78[i].unk6 >> 4));
            D_801C6508 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801C6508);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801C6E78[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801C6E78[i].unk0 = 0;
                } else {
                    active++;
                    D_801C6E78[i].unk8.vx += D_801C6E78[i].unk10.vx;
                    D_801C6E78[i].unk8.vy += D_801C6E78[i].unk10.vy;
                    D_801C6E78[i].unk8.vz += D_801C6E78[i].unk10.vz;
                    D_801C6E78[i].unk10.vx -= D_801C6E78[i].unk10.vx / 3;
                    D_801C6E78[i].unk10.vy -= D_801C6E78[i].unk10.vy / 3;
                    D_801C6E78[i].unk10.vz -= D_801C6E78[i].unk10.vz / 3;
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
            for (j = 0; j < D_801C6E78_COUNT; j++) {
                if (D_801C6E78[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801C6E78_COUNT) {
                break;
            }
            D_801C6E78[j].unk0 = arg0->unkE;
            D_801C6E78[j].unk4 = 0;
            D_801C6E78[j].unk6 = rand() % 1024 + 0x500;
            D_801C6E78[j].unk8 = arg0->unk10;
            dir.vx = rand() % 4096 - 2048;
            dir.vy = rand() % 4096 - 2048;
            dir.vz = rand() % 4096 - 2048;
            VectorNormal(&dir, &dir);
            amount = rand() % 100 + 90;
            D_801C6E78[j].unk8.vx += amount * dir.vx >> 12;
            D_801C6E78[j].unk8.vy += amount * dir.vy >> 12;
            D_801C6E78[j].unk8.vz += amount * dir.vz >> 12;
            amount = rand() % 380 + 130;
            D_801C6E78[j].unk10.vx = amount * dir.vx >> 12;
            D_801C6E78[j].unk10.vy = amount * dir.vy >> 12;
            D_801C6E78[j].unk10.vz = amount * dir.vz >> 12;
            D_801C6E78[j].unk10.pad = rand() % 2048;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 15 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A155C(D_801B56E8_Node *arg0) {
    VECTOR dir;
    D_801B56E8_Node *ring;
    D_801B56E8_Node *node;
    s32 amount;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkE > 0) {
        arg0->unkE--;
        return 0;
    }
    dir.vx = rand() % 4096 - 2048;
    dir.vy = 0;
    dir.vz = -(rand() % 2048);
    ApplyMatrixLV(&D_800EF2D0[D_801B56BC].mtx, &dir, &dir);
    VectorNormal(&dir, &dir);
    amount = rand() % 210 + 60;
    ring = func_800B2A84(&D_801B64F8, func_801A0ED8);
    ring->unkC = 0;
    ring->unk10.vx = arg0->unk10.vx + (amount * dir.vx >> 12);
    ring->unk10.vy = arg0->unk10.vy;
    ring->unk10.vz = arg0->unk10.vz + (amount * dir.vz >> 12);
    ring->unk18 = D_800EF2D0[D_801B56C0].facing + 0x800;
    ring->unk1A = rand() % 2048;
    ring->unk1C = rand() % 864 + 0x440;
    ring->unk1E = ring->unk1C / 4;
    node = func_800B2A84(&D_801B64F8, func_801A08A0);
    node->unkC = 0;
    node->unk10 = ring->unk10;
    node->unk1C = rand() % 3072 + 0x1100;
    node = func_800B2A84(&D_801B64F8, func_801A1088);
    node->unkC = 0;
    node->unkE = 1 << arg0->unk18;
    node->unk10 = ring->unk10;
    return 2;
}

static s32 func_801A1888(D_801B56E8_Node *arg0) {
    SVECTOR pos;
    D_801B56E8_Node *node;
    s32 i;

    func_800B3960(&D_800EF2D0[D_801B56C0], 0xF0, 0xC00, &D_801C6510);
    D_801C6510.vx += rsin(D_800EF2D0[D_801B56C0].facing) * -100 >> 12;
    D_801C6510.vz += rcos(D_800EF2D0[D_801B56C0].facing) * -100 >> 12;
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 1) {
        func_800B3B54(&D_800EF2D0[D_801B56C0], &D_801C77D8, &D_801A21D0);
        func_800C2AB0(&D_800EF2D0[D_801B56C0], 1);
    }
    if (arg0->unkC >= 9 && arg0->unkC < 33 && (arg0->unkC & 1)) {
        node = func_800B2A84(&D_801B64F8, func_801A0114);
        node->unkC = 0;
        node->unk10 = D_801C6510;
        node->unk18 = D_800EF2D0[D_801B56C0].facing;
        node->unk1A = rand() % 2048;
        node->unk1C = rand() % 640 + 0x600;
    }
    if (arg0->unkC == 9) {
        node = func_800B2A84(&D_801B64F8, func_801A02A4);
        node->unkC = 0;
    }
    if (arg0->unkC == 8) {
        func_800C6DEC(&D_800EF2D0[D_801B56BC], &pos);
        pos.vx = (pos.vx - D_801C6510.vx) / 6;
        pos.vz = (pos.vz - D_801C6510.vz) / 6;
        for (i = 1; i < 6; i++) {
            node = func_800B2A84(&D_801B64F8, func_801A0D38);
            node->unkC = 0;
            node->unkE = i * 2;
            node->unk10.vx = D_801C6510.vx + pos.vx * i;
            node->unk10.vy = 0;
            node->unk10.vz = D_801C6510.vz + pos.vz * i;
            node->unk18 = i;
        }
    }
    if (arg0->unkC == 18) {
        func_800C6DEC(&D_800EF2D0[D_801B56BC], &pos);
        pos.vy = ((s16)D_800EF2D0[D_801B56BC].unk036 - D_800EF2D0[D_801B56BC].unk03C) / 8;
        for (i = 1; i < 8; i++) {
            node = func_800B2A84(&D_801B64F8, func_801A155C);
            node->unkC = 0;
            node->unkE = i * 2;
            node->unk10.vx = pos.vx;
            node->unk10.vy = D_800EF2D0[D_801B56BC].unk03C;
            node->unk10.vy += -(rand() % 100) + pos.vy * i;
            node->unk10.vz = pos.vz;
            node->unk18 = i;
        }
    }
    if (arg0->unkC < 9) {
        func_800C6DB4(arg0->unkC * 192, 0);
    } else if (arg0->unkC >= 28) {
        func_800C6DB4(0x600 - (arg0->unkC - 28) * 192, 0);
    }
    if (arg0->unkC == 30) {
        func_800BFE1C(D_801B56B8->anims->parts);
    }
    if (arg0->unkC == 8) {
        func_800C4764(D_801B5530, 0, 0x80);
    }
    arg0->unkC++;
    if (arg0->unkC < 37) {
        return 0;
    }
    func_800C6DB4(0, 0);
    return 2;
}

static s32 func_801A1E58(D_801B56C8_Node *arg0) {
    s32 active;

    D_801C6508 = (arg0->unkC & 1) ? D_801B6508 + D_801B6508_HALF : D_801B6508;
    active = func_800B2B68(&D_801B64F8);
    arg0->unkC++;
    return (active == 0) * 2;
}
