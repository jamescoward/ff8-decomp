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
#include "effect/effect_150.h"

#define D_801B388C_COUNT 1
#define D_801B38AC_COUNT 100
#define D_801C46DC_COUNT 100
#define D_801C503C_COUNT 100

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
} D_801B388C_Node; /* 0x10 */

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
} D_801B38AC_Node; /* 0x24 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801C46DC_Entry; /* 0x18 */

#define D_801C46DC_UNK0_FLAG_1 0x1

extern EffectAnimSet *D_801B387C;
extern s32 D_801B3880;
extern s32 D_801B3884;
extern D_801B388C_Node D_801B388C[D_801B388C_COUNT];
extern func_800B2A84_List D_801B389C;
extern D_801B38AC_Node D_801B38AC[D_801B38AC_COUNT];
extern func_800B2A84_List D_801B46BC;

#define D_801B46CC_HALF 0x8000

extern u8 D_801B46CC[];
extern void *D_801C46CC;
extern SVECTOR D_801C46D4;
extern D_801C46DC_Entry D_801C46DC[D_801C46DC_COUNT];
extern D_801C46DC_Entry D_801C503C[D_801C503C_COUNT];
extern BattleSpriteAnim D_801B2928;
extern BattleSpriteAnim D_801B2B24;
extern BattleSpriteAnim D_801B2CD0;
extern s32 D_801B2E64[];
extern s32 D_801B3164[];
extern s32 D_801B342C[];
extern u8 D_801B36F4[];
extern u8 D_801A1D38[];
extern u8 D_801A1F08[];

static s32 func_801A1868(D_801B38AC_Node *arg0);
static s32 func_801A1CCC(D_801B388C_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801B388C_Node *root;
    D_801B38AC_Node *task;
    s32 i;

    D_801B387C = arg0;
    D_801B3880 = arg0->anims->parts->half[0].unk0;
    D_801B3884 = arg0->slot;
    func_800B2A00(&D_801B389C, D_801B388C, sizeof(D_801B388C_Node), D_801B388C_COUNT);
    root = func_800B2A84(&D_801B389C, func_801A1CCC);
    root->unkC = 0;
    func_800B2A00(&D_801B46BC, D_801B38AC, sizeof(D_801B38AC_Node), D_801B38AC_COUNT);
    task = func_800B2A84(&D_801B46BC, func_801A1868);
    task->unkC = 0;
    for (i = 0; i < D_801C46DC_COUNT; i++) {
        D_801C46DC[i].unk0 = 0;
    }
    for (i = 0; i < D_801C503C_COUNT; i++) {
        D_801C503C[i].unk0 = 0;
    }
    func_800C3BE0(D_801A1D38);
    func_800BB084(D_801A1F08);
    return &D_801B389C;
}

static s32 func_801A0114(D_801B38AC_Node *arg0) {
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
    prim->dispatch = D_801B2E64;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 0) {
        prim->depth = arg0->unkC * (ONE / 2);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    // func_800CBC68 takes and returns the primitive pointer as an s32.
    D_801C46CC = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801C46CC);
    D_801C46CC = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801C46CC);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC > 1) * 2;
}

static s32 func_801A02A4(D_801B38AC_Node *arg0) {
    BattleSpritePrim *prim;
    VECTOR dir;
    s32 amount;
    s32 active;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801B2B24;
    prim->flags = 0;
    for (i = 0; i < D_801C46DC_COUNT; i++) {
        if (D_801C46DC[i].unk0 & D_801C46DC_UNK0_FLAG_1) {
            prim->frame = D_801C46DC[i].unk4;
            func_800C96E4(&D_801C46DC[i].unk8, D_801C46DC[i].unk6, -(D_801C46DC[i].unk6 >> 4));
            D_801C46CC = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801C46CC);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801C46DC[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801C46DC[i].unk0 = 0;
                } else {
                    active++;
                    D_801C46DC[i].unk6 += 24;
                    D_801C46DC[i].unk8.vx += D_801C46DC[i].unk10.vx;
                    D_801C46DC[i].unk8.vy += D_801C46DC[i].unk10.vy;
                    D_801C46DC[i].unk8.vz += D_801C46DC[i].unk10.vz;
                    D_801C46DC[i].unk10.vx -= D_801C46DC[i].unk10.vx >> 3;
                    D_801C46DC[i].unk10.vz -= D_801C46DC[i].unk10.vz >> 3;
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
            for (j = 0; j < D_801C46DC_COUNT; j++) {
                if (D_801C46DC[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801C46DC_COUNT) {
                break;
            }
            D_801C46DC[j].unk0 = D_801C46DC_UNK0_FLAG_1;
            D_801C46DC[j].unk4 = 0;
            D_801C46DC[j].unk6 = rand() % 1536 + 0x800;
            D_801C46DC[j].unk8 = D_801C46D4;
            dir.vx = rand() % 4096 - 2048;
            dir.vy = rand() % 4096 - 2048;
            dir.vz = rand() % 4096 - 2048;
            VectorNormal(&dir, &dir);
            amount = rand() % 200;
            D_801C46DC[j].unk8.vx += amount * dir.vx >> 12;
            D_801C46DC[j].unk8.vy += amount * dir.vy >> 12;
            D_801C46DC[j].unk8.vz += amount * dir.vz >> 12;
            amount = rand() % 80 + 30;
            D_801C46DC[j].unk10.vx = amount * dir.vx >> 12;
            D_801C46DC[j].unk10.vy = -(rand() % 40 + 15);
            D_801C46DC[j].unk10.vz = amount * dir.vz >> 12;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 16 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A0710(D_801B38AC_Node *arg0) {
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
    prim->dispatch = D_801B3164;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 0) {
        prim->depth = arg0->unkC * (ONE / 8);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    // func_800CBC68 takes and returns the primitive pointer as an s32.
    D_801C46CC = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801C46CC);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 8;
    arg0->unkC++;
    return (arg0->unkC > 8) * 2;
}

static s32 func_801A0880(D_801B38AC_Node *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unk10, arg0->unk1C, -(arg0->unk1C >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801C46CC; // going through a pointer is needed for the match
    prim->anim = &D_801B2928;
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

static s32 func_801A0948(D_801B38AC_Node *arg0) {
    BattleSpritePrim *prim;
    VECTOR dir;
    s32 amount;
    s32 angle;
    s32 active;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801B2B24;
    *(u32 *)&prim->colour = 0x404040;
    active = 0;
    prim->flags = BATTLE_SPRITE_FLAG_COLOUR;
    for (i = 0; i < D_801C46DC_COUNT; i++) {
        if (D_801C46DC[i].unk0 & arg0->unkE) {
            prim->frame = D_801C46DC[i].unk4;
            func_800C96E4(&D_801C46DC[i].unk8, D_801C46DC[i].unk6, -(D_801C46DC[i].unk6 >> 4));
            D_801C46CC = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801C46CC);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801C46DC[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801C46DC[i].unk0 = 0;
                } else {
                    active++;
                    D_801C46DC[i].unk6 += 32;
                    D_801C46DC[i].unk8.vx += D_801C46DC[i].unk10.vx;
                    D_801C46DC[i].unk8.vz += D_801C46DC[i].unk10.vz;
                    D_801C46DC[i].unk10.vx -= D_801C46DC[i].unk10.vx >> 3;
                    D_801C46DC[i].unk10.vz -= D_801C46DC[i].unk10.vz >> 3;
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
            for (j = 0; j < D_801C46DC_COUNT; j++) {
                if (D_801C46DC[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801C46DC_COUNT) {
                break;
            }
            D_801C46DC[j].unk0 = arg0->unkE;
            D_801C46DC[j].unk4 = 0;
            D_801C46DC[j].unk6 = rand() % 1536 + 0x800;
            D_801C46DC[j].unk8 = arg0->unk10;
            angle = rand() % 4096;
            dir.vx = rcos(angle);
            dir.vz = rsin(angle);
            amount = rand() % 50 + 50;
            D_801C46DC[j].unk8.vx += amount * dir.vx >> 12;
            D_801C46DC[j].unk8.vz += amount * dir.vz >> 12;
            amount = rand() % 30 + 20;
            D_801C46DC[j].unk10.vx = amount * dir.vx >> 12;
            D_801C46DC[j].unk10.vz = amount * dir.vz >> 12;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 16 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A0D18(D_801B38AC_Node *arg0) {
    D_801B38AC_Node *node;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkE > 0) {
        arg0->unkE--;
        return 0;
    }
    node = func_800B2A84(&D_801B46BC, func_801A0710);
    node->unkC = 0;
    node->unk10 = arg0->unk10;
    node->unk18 = rand() % 2048;
    node->unk1C = 0x400;
    node->unk1E = 0x100;
    node = func_800B2A84(&D_801B46BC, func_801A0880);
    node->unkC = 0;
    node->unk10 = arg0->unk10;
    node->unk10.vy = -200;
    node->unk1C = rand() % 2304 + 0xC00;
    node = func_800B2A84(&D_801B46BC, func_801A0948);
    node->unkC = 0;
    node->unkE = 1 << arg0->unk18;
    node->unk10 = arg0->unk10;
    return 2;
}

static s32 func_801A0EB8(D_801B38AC_Node *arg0) {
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
    prim->dispatch = D_801B342C;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC > 0) {
        prim->depth = (arg0->unkC - 1) * (ONE / 4);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    // func_800CBC68 takes and returns the primitive pointer as an s32.
    D_801C46CC = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801C46CC);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 8;
    arg0->unkC++;
    return (arg0->unkC > 4) * 2;
}

static s32 func_801A1068(D_801B38AC_Node *arg0) {
    BattleSpritePrim *prim;
    VECTOR dir;
    s32 amount;
    s32 active;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801B2CD0;
    prim->flags = BATTLE_SPRITE_FLAG_ROTATE;
    for (i = 0; i < D_801C503C_COUNT; i++) {
        if (D_801C503C[i].unk0 & arg0->unkE) {
            prim->frame = D_801C503C[i].unk4;
            prim->angle = D_801C503C[i].unk10.pad;
            func_800C96E4(&D_801C503C[i].unk8, D_801C503C[i].unk6, -(D_801C503C[i].unk6 >> 4));
            D_801C46CC = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801C46CC);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801C503C[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801C503C[i].unk0 = 0;
                } else {
                    active++;
                    D_801C503C[i].unk8.vx += D_801C503C[i].unk10.vx;
                    D_801C503C[i].unk8.vy += D_801C503C[i].unk10.vy;
                    D_801C503C[i].unk8.vz += D_801C503C[i].unk10.vz;
                    D_801C503C[i].unk10.vx -= D_801C503C[i].unk10.vx / 3;
                    D_801C503C[i].unk10.vy -= D_801C503C[i].unk10.vy / 3;
                    D_801C503C[i].unk10.vz -= D_801C503C[i].unk10.vz / 3;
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
            for (j = 0; j < D_801C503C_COUNT; j++) {
                if (D_801C503C[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801C503C_COUNT) {
                break;
            }
            D_801C503C[j].unk0 = arg0->unkE;
            D_801C503C[j].unk4 = 0;
            D_801C503C[j].unk6 = rand() % 1024 + 0x500;
            D_801C503C[j].unk8 = arg0->unk10;
            dir.vx = rand() % 4096 - 2048;
            dir.vy = rand() % 4096 - 2048;
            dir.vz = rand() % 4096 - 2048;
            VectorNormal(&dir, &dir);
            amount = rand() % 100 + 90;
            D_801C503C[j].unk8.vx += amount * dir.vx >> 12;
            D_801C503C[j].unk8.vy += amount * dir.vy >> 12;
            D_801C503C[j].unk8.vz += amount * dir.vz >> 12;
            amount = rand() % 380 + 130;
            D_801C503C[j].unk10.vx = amount * dir.vx >> 12;
            D_801C503C[j].unk10.vy = amount * dir.vy >> 12;
            D_801C503C[j].unk10.vz = amount * dir.vz >> 12;
            D_801C503C[j].unk10.pad = rand() % 2048;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 15 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A153C(D_801B38AC_Node *arg0) {
    VECTOR dir;
    D_801B38AC_Node *ring;
    D_801B38AC_Node *node;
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
    ApplyMatrixLV(&D_800EF2D0[D_801B3880].mtx, &dir, &dir);
    VectorNormal(&dir, &dir);
    amount = rand() % 210 + 60;
    ring = func_800B2A84(&D_801B46BC, func_801A0EB8);
    ring->unkC = 0;
    ring->unk10.vx = arg0->unk10.vx + (amount * dir.vx >> 12);
    ring->unk10.vy = arg0->unk10.vy;
    ring->unk10.vz = arg0->unk10.vz + (amount * dir.vz >> 12);
    ring->unk18 = D_800EF2D0[D_801B3884].facing + 0x800;
    ring->unk1A = rand() % 2048;
    ring->unk1C = rand() % 864 + 0x440;
    ring->unk1E = ring->unk1C / 4;
    node = func_800B2A84(&D_801B46BC, func_801A0880);
    node->unkC = 0;
    node->unk10 = ring->unk10;
    node->unk1C = rand() % 3072 + 0x1100;
    node = func_800B2A84(&D_801B46BC, func_801A1068);
    node->unkC = 0;
    node->unkE = 1 << arg0->unk18;
    node->unk10 = ring->unk10;
    return 2;
}

static s32 func_801A1868(D_801B38AC_Node *arg0) {
    SVECTOR pos;
    D_801B38AC_Node *node;
    s32 i;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    func_800B3960(&D_800EF2D0[D_801B3884], 0xF0, 0, &D_801C46D4);
    if (arg0->unkC >= 2 && arg0->unkC < 26 && (arg0->unkC & 1)) {
        node = func_800B2A84(&D_801B46BC, func_801A0114);
        node->unkC = 0;
        node->unk10 = D_801C46D4;
        node->unk18 = D_800EF2D0[D_801B3884].facing;
        node->unk1A = rand() % 2048;
        node->unk1C = rand() % 1280 + 0xA00;
    }
    if (arg0->unkC == 2) {
        node = func_800B2A84(&D_801B46BC, func_801A02A4);
        node->unkC = 0;
    }
    if (arg0->unkC == 1) {
        func_800C6DEC(&D_800EF2D0[D_801B3880], &pos);
        pos.vx = (pos.vx - D_801C46D4.vx) / 6;
        pos.vz = (pos.vz - D_801C46D4.vz) / 6;
        for (i = 1; i < 6; i++) {
            node = func_800B2A84(&D_801B46BC, func_801A0D18);
            node->unkC = 0;
            node->unkE = i * 2;
            node->unk10.vx = D_801C46D4.vx + pos.vx * i;
            node->unk10.vy = 0;
            node->unk10.vz = D_801C46D4.vz + pos.vz * i;
            node->unk18 = i;
        }
    }
    if (arg0->unkC == 11) {
        func_800C6DEC(&D_800EF2D0[D_801B3880], &pos);
        pos.vy = ((s16)D_800EF2D0[D_801B3880].unk036 - D_800EF2D0[D_801B3880].unk03C) / 8;
        for (i = 1; i < 8; i++) {
            node = func_800B2A84(&D_801B46BC, func_801A153C);
            node->unkC = 0;
            node->unkE = i * 2;
            node->unk10.vx = pos.vx;
            node->unk10.vy = D_800EF2D0[D_801B3880].unk03C;
            node->unk10.vy += -(rand() % 100) + pos.vy * i;
            node->unk10.vz = pos.vz;
            node->unk18 = i;
        }
    }
    if (arg0->unkC == 30) {
        func_800BFE1C(D_801B387C->anims->parts);
    }
    if (arg0->unkC == 1) {
        func_800C4764(D_801B36F4, 0, 0x80);
    }
    arg0->unkC++;
    return (arg0->unkC > 36) * 2;
}

static s32 func_801A1CCC(D_801B388C_Node *arg0) {
    s32 active;

    D_801C46CC = (arg0->unkC & 1) ? D_801B46CC + D_801B46CC_HALF : D_801B46CC;
    active = func_800B2B68(&D_801B46BC);
    arg0->unkC++;
    return (active == 0) * 2;
}
