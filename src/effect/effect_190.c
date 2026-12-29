#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "psxsdk/libc.h"
#include "effect/effect_190.h"

#define D_801B3D68_COUNT 1
#define D_801B3D88_COUNT 100
#define D_801C4BB8_COUNT 100
#define D_801C5518_COUNT 100

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
} D_801B3D68_Node; /* 0x10 */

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
} D_801B3D88_Node; /* 0x24 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801C4BB8_Entry; /* 0x18 */

#define D_801C4BB8_UNK0_FLAG_1 0x1

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ SVECTOR unk8;
} D_801C5E78_Entry; /* 0x10 */

#define D_801C5E78_COUNT 48

extern EffectAnimSet *D_801B3D58;
extern s32 D_801B3D5C;
extern s32 D_801B3D60;
extern D_801B3D68_Node D_801B3D68[D_801B3D68_COUNT];
extern func_800B2A84_List D_801B3D78;
extern D_801B3D88_Node D_801B3D88[D_801B3D88_COUNT];
extern func_800B2A84_List D_801B4B98;

#define D_801B4BA8_HALF 0x8000

extern u8 D_801B4BA8[];
extern void *D_801C4BA8;
extern SVECTOR D_801C4BB0;
extern D_801C4BB8_Entry D_801C4BB8[D_801C4BB8_COUNT];
extern D_801C4BB8_Entry D_801C5518[D_801C5518_COUNT];
extern D_801C5E78_Entry D_801C5E78[D_801C5E78_COUNT];
extern BattleSpriteAnim D_801B2E04;
extern BattleSpriteAnim D_801B3000;
extern BattleSpriteAnim D_801B31AC;
extern s32 D_801B3340[];
extern s32 D_801B3640[];
extern s32 D_801B3908[];
extern u8 D_801B3BD0[];
extern u8 D_801A22E4[];
extern u8 D_801A23E4[];

static s32 func_801A1EF8(D_801B3D88_Node *arg0);
static s32 func_801A2278(D_801B3D68_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801B3D68_Node *root;
    D_801B3D88_Node *task;
    s32 i;

    D_801B3D58 = arg0;
    D_801B3D5C = arg0->anims->parts->half[0].unk0;
    D_801B3D60 = arg0->slot;
    func_800B2A00(&D_801B3D78, D_801B3D68, sizeof(D_801B3D68_Node), D_801B3D68_COUNT);
    root = func_800B2A84(&D_801B3D78, func_801A2278);
    root->unkC = 0;
    func_800B2A00(&D_801B4B98, D_801B3D88, sizeof(D_801B3D88_Node), D_801B3D88_COUNT);
    task = func_800B2A84(&D_801B4B98, func_801A1EF8);
    task->unkC = 0;
    for (i = 0; i < D_801C4BB8_COUNT; i++) {
        D_801C4BB8[i].unk0 = 0;
    }
    for (i = 0; i < D_801C5518_COUNT; i++) {
        D_801C5518[i].unk0 = 0;
    }
    func_800C3BE0(D_801A22E4);
    func_800BB084(D_801A23E4);
    return &D_801B3D78;
}

static s32 func_801A0114(D_801B3D88_Node *arg0) {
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
    prim->dispatch = D_801B3340;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 0) {
        prim->depth = arg0->unkC * (ONE / 2);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    // func_800CBC68 takes and returns the primitive pointer as an s32.
    D_801C4BA8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801C4BA8);
    D_801C4BA8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801C4BA8);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC > 1) * 2;
}

static s32 func_801A02A4(D_801B3D88_Node *arg0) {
    BattleSpritePrim *prim;
    VECTOR dir;
    s32 amount;
    s32 active;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801B3000;
    prim->flags = 0;
    for (i = 0; i < D_801C4BB8_COUNT; i++) {
        if (D_801C4BB8[i].unk0 & D_801C4BB8_UNK0_FLAG_1) {
            prim->frame = D_801C4BB8[i].unk4;
            func_800C96E4(&D_801C4BB8[i].unk8, D_801C4BB8[i].unk6, -(D_801C4BB8[i].unk6 >> 4));
            D_801C4BA8 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801C4BA8);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801C4BB8[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801C4BB8[i].unk0 = 0;
                } else {
                    active++;
                    D_801C4BB8[i].unk6 += 24;
                    D_801C4BB8[i].unk8.vx += D_801C4BB8[i].unk10.vx;
                    D_801C4BB8[i].unk8.vy += D_801C4BB8[i].unk10.vy;
                    D_801C4BB8[i].unk8.vz += D_801C4BB8[i].unk10.vz;
                    D_801C4BB8[i].unk10.vx -= D_801C4BB8[i].unk10.vx >> 3;
                    D_801C4BB8[i].unk10.vz -= D_801C4BB8[i].unk10.vz >> 3;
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
            for (j = 0; j < D_801C4BB8_COUNT; j++) {
                if (D_801C4BB8[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801C4BB8_COUNT) {
                break;
            }
            D_801C4BB8[j].unk0 = D_801C4BB8_UNK0_FLAG_1;
            D_801C4BB8[j].unk4 = 0;
            D_801C4BB8[j].unk6 = rand() % 1536 + 0x800;
            D_801C4BB8[j].unk8 = D_801C4BB0;
            dir.vx = rand() % 4096 - 2048;
            dir.vy = rand() % 4096 - 2048;
            dir.vz = rand() % 4096 - 2048;
            VectorNormal(&dir, &dir);
            amount = rand() % 200;
            D_801C4BB8[j].unk8.vx += amount * dir.vx >> 12;
            D_801C4BB8[j].unk8.vy += amount * dir.vy >> 12;
            D_801C4BB8[j].unk8.vz += amount * dir.vz >> 12;
            amount = rand() % 80 + 30;
            D_801C4BB8[j].unk10.vx = amount * dir.vx >> 12;
            D_801C4BB8[j].unk10.vy = -(rand() % 40 + 15);
            D_801C4BB8[j].unk10.vz = amount * dir.vz >> 12;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 16 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A0710(D_801B3D88_Node *arg0) {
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
    prim->dispatch = D_801B3640;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 0) {
        prim->depth = arg0->unkC * (ONE / 8);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    // func_800CBC68 takes and returns the primitive pointer as an s32.
    D_801C4BA8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801C4BA8);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 8;
    arg0->unkC++;
    return (arg0->unkC > 8) * 2;
}

static s32 func_801A0880(D_801B3D88_Node *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unk10, arg0->unk1C, -(arg0->unk1C >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801C4BA8; // going through a pointer is needed for the match
    prim->anim = &D_801B2E04;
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

static s32 func_801A0948(D_801B3D88_Node *arg0) {
    BattleSpritePrim *prim;
    VECTOR dir;
    s32 amount;
    s32 angle;
    s32 active;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801B3000;
    *(u32 *)&prim->colour = 0x404040;
    active = 0;
    prim->flags = BATTLE_SPRITE_FLAG_COLOUR;
    for (i = 0; i < D_801C4BB8_COUNT; i++) {
        if (D_801C4BB8[i].unk0 == arg0->unkE) {
            prim->frame = D_801C4BB8[i].unk4;
            func_800C96E4(&D_801C4BB8[i].unk8, D_801C4BB8[i].unk6, -(D_801C4BB8[i].unk6 >> 4));
            D_801C4BA8 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801C4BA8);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801C4BB8[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801C4BB8[i].unk0 = 0;
                } else {
                    active++;
                    D_801C4BB8[i].unk6 += 32;
                    D_801C4BB8[i].unk8.vx += D_801C4BB8[i].unk10.vx;
                    D_801C4BB8[i].unk8.vz += D_801C4BB8[i].unk10.vz;
                    D_801C4BB8[i].unk10.vx -= D_801C4BB8[i].unk10.vx >> 3;
                    D_801C4BB8[i].unk10.vz -= D_801C4BB8[i].unk10.vz >> 3;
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
            for (j = 0; j < D_801C4BB8_COUNT; j++) {
                if (D_801C4BB8[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801C4BB8_COUNT) {
                break;
            }
            D_801C4BB8[j].unk0 = arg0->unkE;
            D_801C4BB8[j].unk4 = 0;
            D_801C4BB8[j].unk6 = rand() % 1536 + 0x800;
            D_801C4BB8[j].unk8 = arg0->unk10;
            angle = rand() % 4096;
            dir.vx = rcos(angle);
            dir.vz = rsin(angle);
            amount = rand() % 50 + 50;
            D_801C4BB8[j].unk8.vx += amount * dir.vx >> 12;
            D_801C4BB8[j].unk8.vz += amount * dir.vz >> 12;
            amount = rand() % 30 + 20;
            D_801C4BB8[j].unk10.vx = amount * dir.vx >> 12;
            D_801C4BB8[j].unk10.vz = amount * dir.vz >> 12;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 16 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A0D14(D_801B3D88_Node *arg0) {
    D_801B3D88_Node *node;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkE > 0) {
        arg0->unkE--;
        return 0;
    }
    node = func_800B2A84(&D_801B4B98, func_801A0710);
    node->unkC = 0;
    node->unk10 = arg0->unk10;
    node->unk18 = rand() % 2048;
    node->unk1C = 0x400;
    node->unk1E = 0x100;
    node = func_800B2A84(&D_801B4B98, func_801A0880);
    node->unkC = 0;
    node->unk10 = arg0->unk10;
    node->unk10.vy = -200;
    node->unk1C = rand() % 2304 + 0xC00;
    node = func_800B2A84(&D_801B4B98, func_801A0948);
    node->unkC = 0;
    node->unkE = arg0->unk18;
    node->unk10 = arg0->unk10;
    return 2;
}

static s32 func_801A0EAC(D_801B3D88_Node *arg0) {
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
    prim->dispatch = D_801B3908;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC > 0) {
        prim->depth = (arg0->unkC - 1) * (ONE / 4);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    // func_800CBC68 takes and returns the primitive pointer as an s32.
    D_801C4BA8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801C4BA8);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 8;
    arg0->unkC++;
    return (arg0->unkC > 4) * 2;
}

static s32 func_801A105C(D_801B3D88_Node *arg0) {
    BattleSpritePrim *prim;
    VECTOR dir;
    s32 amount;
    s32 active;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801B31AC;
    prim->flags = BATTLE_SPRITE_FLAG_ROTATE;
    for (i = 0; i < D_801C5518_COUNT; i++) {
        if (D_801C5518[i].unk0 == arg0->unkE) {
            prim->frame = D_801C5518[i].unk4;
            prim->angle = D_801C5518[i].unk10.pad;
            func_800C96E4(&D_801C5518[i].unk8, D_801C5518[i].unk6, -(D_801C5518[i].unk6 >> 4));
            D_801C4BA8 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801C4BA8);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801C5518[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801C5518[i].unk0 = 0;
                } else {
                    active++;
                    D_801C5518[i].unk8.vx += D_801C5518[i].unk10.vx;
                    D_801C5518[i].unk8.vy += D_801C5518[i].unk10.vy;
                    D_801C5518[i].unk8.vz += D_801C5518[i].unk10.vz;
                    D_801C5518[i].unk10.vx -= D_801C5518[i].unk10.vx / 3;
                    D_801C5518[i].unk10.vy -= D_801C5518[i].unk10.vy / 3;
                    D_801C5518[i].unk10.vz -= D_801C5518[i].unk10.vz / 3;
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
            for (j = 0; j < D_801C5518_COUNT; j++) {
                if (D_801C5518[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801C5518_COUNT) {
                break;
            }
            D_801C5518[j].unk0 = arg0->unkE;
            D_801C5518[j].unk4 = 0;
            D_801C5518[j].unk6 = rand() % 1024 + 0x500;
            D_801C5518[j].unk8 = arg0->unk10;
            dir.vx = rand() % 4096 - 2048;
            dir.vy = rand() % 4096 - 2048;
            dir.vz = rand() % 4096 - 2048;
            VectorNormal(&dir, &dir);
            amount = rand() % 100 + 90;
            D_801C5518[j].unk8.vx += amount * dir.vx >> 12;
            D_801C5518[j].unk8.vy += amount * dir.vy >> 12;
            D_801C5518[j].unk8.vz += amount * dir.vz >> 12;
            amount = rand() % 380 + 130;
            D_801C5518[j].unk10.vx = amount * dir.vx >> 12;
            D_801C5518[j].unk10.vy = amount * dir.vy >> 12;
            D_801C5518[j].unk10.vz = amount * dir.vz >> 12;
            D_801C5518[j].unk10.pad = rand() % 2048;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 15 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A152C(D_801B3D88_Node *arg0) {
    VECTOR dir;
    D_801B3D88_Node *ring;
    D_801B3D88_Node *node;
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
    ApplyMatrixLV(&D_800EF2D0[D_801B3D5C].mtx, &dir, &dir);
    VectorNormal(&dir, &dir);
    amount = rand() % 210 + 60;
    ring = func_800B2A84(&D_801B4B98, func_801A0EAC);
    ring->unkC = 0;
    ring->unk10.vx = arg0->unk10.vx + (amount * dir.vx >> 12);
    ring->unk10.vy = arg0->unk10.vy;
    ring->unk10.vz = arg0->unk10.vz + (amount * dir.vz >> 12);
    ring->unk18 = D_800EF2D0[D_801B3D60].facing + 0x800;
    ring->unk1A = rand() % 2048;
    ring->unk1C = rand() % 864 + 0x440;
    ring->unk1E = ring->unk1C / 4;
    node = func_800B2A84(&D_801B4B98, func_801A0880);
    node->unkC = 0;
    node->unk10 = ring->unk10;
    node->unk1C = rand() % 3072 + 0x1100;
    node = func_800B2A84(&D_801B4B98, func_801A105C);
    node->unkC = 0;
    node->unkE = arg0->unk18;
    node->unk10 = ring->unk10;
    return 2;
}

static void func_801A1850(s32 arg0, s32 arg1, s32 arg2) {
    s32 part;
    s32 i;

    for (i = arg0; i < arg0 + arg1; i++) {
        D_801C5E78[i].unk0 = 1;
        if ((i & 1) || (rand() & 1)) {
            D_801C5E78[i].unk4 = arg2;
            part = D_800EF2D0[arg2].unk060.mesh->skeleton->count;
            if (part != 0) {
                part = rand() % part;
            }
            func_800B3960(&D_800EF2D0[arg2], part, rand() % 4096, &D_801C5E78[i].unk8);
        } else {
            D_801C5E78[i].unk4 = -1;
            D_801C5E78[i].unk8 = D_800EF2D0[arg2].pos;
        }
    }
}

static void func_801A19F0(s32 arg0, s32 arg1, SVECTOR *arg2, SVECTOR *arg3) {
    SVECTOR step;
    s32 i;
    s32 j;

    j = arg1 + 1;
    step.vx = (arg3->vx - arg2->vx) / j;
    step.vz = (arg3->vz - arg2->vz) / j;
    j = 1;
    for (i = arg0; i < arg0 + arg1; i++) {
        D_801C5E78[i].unk0 = 1;
        D_801C5E78[i].unk4 = -1;
        D_801C5E78[i].unk8.vx = arg2->vx + step.vx * j;
        D_801C5E78[i].unk8.vy = 0;
        D_801C5E78[i].unk8.vz = arg2->vz + step.vz * j;
        j++;
    }
}

static void func_801A1B0C(void) {
    SVECTOR middle;
    s32 a;
    s32 b;
    s32 c;
    s32 i;

    for (i = 0; i < D_801C5E78_COUNT; i++) {
        D_801C5E78[i].unk0 = 0;
    }
    switch (D_801B3D58->anims->unk010) {
    case 1:
        func_801A1850(0, 12, D_801B3D58->anims->parts[0].half[0].unk0);
        break;
    case 2:
        a = D_801B3D58->anims->parts[0].half[0].unk0;
        b = D_801B3D58->anims->parts[1].half[0].unk0;
        if (b < a) {
            b ^= a;
            a ^= b;
            b ^= a;
        }
        switch ((1 << a) | (1 << b)) {
        case 3:
            func_801A1850(0, 5, b);
            func_801A19F0(5, 2, &D_800EF2D0[b].pos, &D_800EF2D0[a].pos);
            func_801A1850(7, 5, a);
            break;
        case 5:
            middle.vx = (D_800EF2D0[b].pos.vx + D_800EF2D0[a].pos.vx) / 2;
            middle.vy = 0;
            middle.vz = (D_800EF2D0[b].pos.vz + D_800EF2D0[a].pos.vz) / 2;
            func_801A19F0(0, 2, &middle, &D_800EF2D0[b].pos);
            func_801A1850(2, 3, b);
            func_801A19F0(5, 4, &D_800EF2D0[b].pos, &D_800EF2D0[a].pos);
            func_801A1850(9, 3, a);
            break;
        case 6:
            func_801A1850(0, 2, a);
            func_801A19F0(2, 2, &D_800EF2D0[a].pos, &D_800EF2D0[b].pos);
            func_801A1850(4, 3, b);
            func_801A19F0(7, 2, &D_800EF2D0[b].pos, &D_800EF2D0[a].pos);
            func_801A1850(9, 3, a);
            break;
        }
    case 3:
        a = D_801B3D58->anims->parts[0].half[0].unk0;
        b = D_801B3D58->anims->parts[1].half[0].unk0;
        c = D_801B3D58->anims->parts[2].half[0].unk0;
        if (b < a) {
            b ^= a;
            a ^= b;
            b ^= a;
        }
        if (c < b) {
            c ^= b;
            b ^= c;
            c ^= b;
        }
        if (b < a) {
            b ^= a;
            a ^= b;
            b ^= a;
        }
        func_801A1850(0, 2, b);
        func_801A19F0(2, 2, &D_800EF2D0[b].pos, &D_800EF2D0[c].pos);
        func_801A1850(4, 3, c);
        func_801A19F0(7, 2, &D_800EF2D0[c].pos, &D_800EF2D0[a].pos);
        func_801A1850(9, 3, a);
        break;
    }
}

static s32 func_801A1EF8(D_801B3D88_Node *arg0) {
    D_801B3D88_Node *node;
    s32 index;
    SVECTOR unused; // The original leaves room for this on its stack.

    func_800B3960(&D_800EF2D0[D_801B3D60], 0xB, 0x1800, &D_801C4BB0);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_801A1B0C();
        arg0->unkE = 0;
    }
    if (arg0->unkC >= 2 && arg0->unkC < 26 && (arg0->unkC & 1)) {
        node = func_800B2A84(&D_801B4B98, func_801A0114);
        node->unkC = 0;
        node->unk10 = D_801C4BB0;
        node->unk18 = D_800EF2D0[D_801B3D60].facing;
        node->unk1A = rand() % 2048;
        node->unk1C = rand() % 1280 + 0xA00;
        index = arg0->unkE;
        if (D_801C5E78[index].unk0 != 0) {
            if (D_801C5E78[index].unk4 >= 0) {
                node = func_800B2A84(&D_801B4B98, func_801A152C);
                node->unkC = 0;
                node->unkE = 0;
                node->unk10 = D_801C5E78[index].unk8;
                node->unk18 = index + 1;
            } else {
                node = func_800B2A84(&D_801B4B98, func_801A0D14);
                node->unkC = 0;
                node->unkE = 0;
                node->unk10 = D_801C5E78[index].unk8;
                node->unk10.vx += rand() % 1000 - 500;
                node->unk10.vz += rand() % 1000 - 500;
                node->unk18 = index + 1;
            }
            arg0->unkE++;
        }
    }
    if (arg0->unkC == 2) {
        node = func_800B2A84(&D_801B4B98, func_801A02A4);
        node->unkC = 0;
    }
    if (arg0->unkC == 30) {
        func_800C00D8(D_801B3D58->anims->parts, D_801B3D58->anims->unk010);
    }
    if (arg0->unkC == 1) {
        func_800C4764(D_801B3BD0, 0, 0x80);
    }
    arg0->unkC++;
    return (arg0->unkC > 36) * 2;
}

static s32 func_801A2278(D_801B3D68_Node *arg0) {
    s32 active;

    D_801C4BA8 = (arg0->unkC & 1) ? D_801B4BA8 + D_801B4BA8_HALF : D_801B4BA8;
    active = func_800B2B68(&D_801B4B98);
    arg0->unkC++;
    return (active == 0) * 2;
}
