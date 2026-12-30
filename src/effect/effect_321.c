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
#include "peripherals/vibration.h"
#include "psxsdk/libc.h"
#include "psxsdk/inline_c.h"
#include "effect/effect_321.h"
#include "effect/gte_func_801ABBD8.h"

#define D_801BC3B0_COUNT 2

#define D_801BC3E0_COUNT 100

#define D_801BD200_SIZE 0xE000

#define D_801D9210_COUNT 100

#define D_801D9210_UNK0_FLAG_1 0x1
#define D_801D9210_UNK0_FLAG_2 0x2

#define D_801D9B70_COUNT 7

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801BC3B0_Node;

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
} D_801BC3E0_Node;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801D9210_Entry;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ u8 pad2[2];
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ u8 pad14[0x10];
} D_801D9B70_Entry;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ VECTOR unk28;
    /** 0x38 */ VECTOR unk38;
} func_801A029C_work;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ MATRIX unk28;
    /** 0x48 */ VECTOR unk48;
    /** 0x58 */ u8 pad58[0x10];
} func_801A07B4_work;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 code;
    /** 0x08 */ s16 x0;
    /** 0x0A */ s16 y0;
    /** 0x0C */ u8 u0;
    /** 0x0D */ u8 v0;
    /** 0x0E */ u16 clut;
    /** 0x10 */ s16 w;
    /** 0x12 */ s16 h;
} func_801A0D48_sprite;

/** func_801A1494's view of a BattleEffectSlot, with the slot's three angles as one vector. */
typedef struct {
    /** 0x00 */ u8 pad00[0x0C];
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ u8 pad14[0x88];
} func_801A1494_slot;

extern u8 D_801A2128[];

extern u8 D_801A2234[];

extern BattleSpriteAnim D_801BA854;

extern s32 D_801BAA00[];

extern s32 D_801BB0E8[];

extern s32 D_801BB220[];

extern u8 D_801BBEA0[];

extern u8 D_801BBFB4[];

extern u8 D_801BC2D4[];

extern EffectAnimSet *D_801BC3A0;

extern s32 D_801BC3A4;

extern s32 D_801BC3A8;

extern D_801BC3B0_Node D_801BC3B0[D_801BC3B0_COUNT];

extern func_800B2A84_List D_801BC3D0;

extern D_801BC3E0_Node D_801BC3E0[D_801BC3E0_COUNT];

extern func_800B2A84_List D_801BD1F0;

extern u8 D_801BD200[2][D_801BD200_SIZE];

extern void *D_801D9200;

extern D_801D9210_Entry D_801D9210[D_801D9210_COUNT];

extern D_801D9B70_Entry D_801D9B70[D_801D9B70_COUNT];

extern s32 D_801D9C6C;

s32 func_801A1AE0(D_801BC3E0_Node *arg0);

static s32 func_801A208C(D_801BC3B0_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801BC3B0_Node *root;
    D_801BC3E0_Node *task;
    s32 i;

    D_801BC3A0 = arg0;
    D_801BC3A4 = arg0->anims->parts->half[0].unk0;
    D_801BC3A8 = arg0->slot;
    func_800B2A00(&D_801BC3D0, D_801BC3B0, sizeof(D_801BC3B0_Node), D_801BC3B0_COUNT);
    root = func_800B2A84(&D_801BC3D0, func_801A208C);
    root->unkC = 0;
    func_800B2A00(&D_801BD1F0, D_801BC3E0, sizeof(D_801BC3E0_Node), D_801BC3E0_COUNT);
    task = func_800B2A84(&D_801BD1F0, func_801A1AE0);
    task->unkC = 0;
    for (i = 0; i < D_801D9210_COUNT; i++) {
        D_801D9210[i].unk0 = 0;
    }
    func_800C3BE0(D_801A2128);
    func_800BB084(D_801A2234);
    return &D_801BC3D0;
}

static s32 func_801A00F4(D_801BC3E0_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    if (arg0->unkE > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unkE--;
        return 0;
    }
    rot.vx = 0;
    rot.vy = 0;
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
    prim->dispatch = D_801BAA00;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 12) {
        prim->depth = (arg0->unkC - 12) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801D9200 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D9200);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 8;
    return ++arg0->unkC > 19 ? 2 : 0;
}

static s32 func_801A029C(D_801BC3E0_Node *arg0) {
    BattleSpritePrim *prim;
    func_801A029C_work *work;
    s32 alive;
    s32 i; // also holds the distance to move a sprite along its view direction, which the match needs
    s32 j;
    D_801D9210_Entry *pool = D_801D9210;

    work = func_800B3698(sizeof(func_801A029C_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 11) {
        work->unk0 = arg0->unk10;
        for (i = 0; i < 6; i++) {
            for (j = 0; j < D_801D9210_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801D9210_COUNT) {
                break;
            }
            pool[j].unk0 = D_801D9210_UNK0_FLAG_1;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 2560 + 0x900;
            pool[j].unk8 = work->unk0;
            pool[j].unk8.vx += rand() % 4400 - 2200;
            pool[j].unk8.vy -= rand() % 300;
            pool[j].unk8.vz += rand() % 4400 - 2200;
            pool[j].unk10.vy = -(rand() % 45 + 5);
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    alive = 0;
    prim->anim = &D_801BA854;
    prim->flags = 0;
    work->unk8 = D_800F02C8;
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    for (j = 0; j < D_801D9210_COUNT; j++) {
        if (pool[j].unk0 & D_801D9210_UNK0_FLAG_1) {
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
            D_801D9200 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D9200);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)prim->nextOffset < 0) {
                    pool[j].unk0 = 0;
                } else {
                    alive++;
                    pool[j].unk4++;
                    pool[j].unk8.vy += pool[j].unk10.vy;
                    pool[j].unk10.vx -= pool[j].unk10.vx >> 4;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801A029C_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return alive == 0 ? 2 : 0;
}

static s32 func_801A07B4(D_801BC3E0_Node *arg0) {
    BattleEffectPrim *prim;
    func_801A07B4_work *work;
    s32 alive;
    s32 i; // also holds the size, which the match needs
    s32 j;
    D_801D9210_Entry *pool = D_801D9210;

    work = func_800B3698(sizeof(func_801A07B4_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 6) {
        work->unk0 = arg0->unk10;
        for (i = 0; i < 5; i++) {
            for (j = 0; j < D_801D9210_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801D9210_COUNT) {
                break;
            }
            pool[j].unk0 = D_801D9210_UNK0_FLAG_2;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 1280 + 0x300;
            pool[j].unk8 = work->unk0;
            pool[j].unk8.vx += rand() % 3800 - 1900;
            pool[j].unk8.vy -= rand() % 250;
            pool[j].unk8.vz += rand() % 3800 - 1900;
            pool[j].unk10.vx = rand() % 4096;
            pool[j].unk10.vy = -(rand() % 240 + 110);
            pool[j].unk10.vz = pool[j].unk10.vx >> 1;
            pool[j].unk8.pad = rand() % 70 + 30;
            if (pool[j].unk10.vx & 1) {
                pool[j].unk8.pad = -pool[j].unk8.pad;
            }
            pool[j].unk10.pad = rand() % 40 + 15;
            if (pool[j].unk10.vz & 1) {
                pool[j].unk10.pad = -pool[j].unk10.pad;
            }
        }
    }
    prim = func_800B3698(sizeof(BattleEffectPrim));
    alive = 0;
    prim->dispatch = D_801BB0E8;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    work->unk8 = D_800F02C8;
    work->unk0.vy = 0;
    for (j = 0; j < D_801D9210_COUNT; j++) {
        if (pool[j].unk0 & D_801D9210_UNK0_FLAG_2) {
            work->unk0.vx = pool[j].unk10.vx;
            work->unk0.vz = pool[j].unk10.vz;
            RotMatrixYXZ(&work->unk0, &work->unk28);
            work->unk28.t[0] = pool[j].unk8.vx;
            work->unk28.t[1] = pool[j].unk8.vy;
            work->unk28.t[2] = pool[j].unk8.vz;
            i = pool[j].unk6;
            if (pool[j].unk4 >= 8) {
                i -= i / 8 * (pool[j].unk4 - 8);
            }
            work->unk48.vx = work->unk48.vy = work->unk48.vz = i;
            ScaleMatrix(&work->unk28, &work->unk48);
            CompMatrix(&work->unk8, &work->unk28, &work->unk28);
            SetRotMatrix(&work->unk28);
            SetTransMatrix(&work->unk28);
            D_801D9200 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D9200);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if (pool[j].unk4 >= 16) {
                    pool[j].unk0 = 0;
                } else {
                    alive++;
                    pool[j].unk4++;
                    pool[j].unk8.vy += pool[j].unk10.vy;
                    pool[j].unk10.vy -= pool[j].unk10.vy >> 3;
                    pool[j].unk10.vx += pool[j].unk8.pad;
                    pool[j].unk10.vz += pool[j].unk10.pad;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleEffectPrim));
    func_800B36B8(sizeof(func_801A07B4_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return alive == 0 ? 2 : 0;
}

static s32 func_801A0D48(D_801BC3E0_Node *arg0) {
    DR_MOVE *move;
    DR_TPAGE *prim;
    func_801A0D48_sprite *sprite;
    s32 i;
    s32 j; // also holds the texture page and the offset, which the match needs

    move = (DR_MOVE *)D_801D9200;
    SetDrawMove(move, &D_800FA5C0[D_800E3F78].disp, 576, 256);
    AddPrim(D_800FA5E8->ot, move);
    move++;
    D_801D9200 = move;
    if (arg0->unkC > 0) {
        sprite = (func_801A0D48_sprite *)move;
        for (i = 0; i < 10; i++) {
            for (j = 0; j < 7; j++) {
                sprite->tag = 0x04000000;
                sprite->code = 0x66808080;
                sprite->x0 = i * 32;
                sprite->y0 = j * 32;
                if (i & 1) {
                    sprite->u0 = 32;
                } else {
                    sprite->u0 = 0;
                }
                sprite->v0 = j * 32;
                sprite->w = sprite->h = 32;
                addPrim(D_800FA5E8->ot, sprite);
                sprite++;
            }
            j = i / 2 + 0x119;
            prim = (DR_TPAGE *)sprite;
            prim->tag = 0x01000000;
            prim->code[0] = _get_mode(0, 1, j);
            addPrim(D_800FA5E8->ot, prim);
            sprite = (func_801A0D48_sprite *)(prim + 1);
        }
        D_801D9200 = sprite;
    }
    i = rsin((arg0->unkC << 10) / 20 + 0x400) * 200 >> 12;
    D_800F02C0.unk2 = (arg0->unkC & 1) ? i : -i;
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        return ++arg0->unkC > 19 ? 2 : 0;
    }
    return 0;
}

static s32 func_801A0FAC(D_801BC3E0_Node *arg0) {
    BattleSpritePrim *prim;
    func_801A029C_work *work;
    s32 alive;
    s32 angle; // also holds the entries' flag, which the match needs
    s32 speed;
    s32 i; // also holds the distance to move a sprite along its view direction, which the match needs
    s32 j;
    D_801D9210_Entry *pool = D_801D9210;

    work = func_800B3698(sizeof(func_801A029C_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 4) {
        work->unk0 = arg0->unk10;
        for (i = 0; i < 8; i++) {
            for (j = 0; j < D_801D9210_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801D9210_COUNT) {
                break;
            }
            pool[j].unk0 = arg0->unkE;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 1024 + 0x600;
            pool[j].unk8 = work->unk0;
            angle = rand() % 4096;
            speed = rand() % 90 + 70;
            pool[j].unk10.vx = speed * rsin(angle) >> 12;
            pool[j].unk10.vy = -(rand() % 120);
            pool[j].unk10.vz = speed * rcos(angle) >> 12;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    alive = 0;
    prim->anim = &D_801BA854;
    prim->flags = 0;
    work->unk8 = D_800F02C8;
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    angle = arg0->unkE;
    for (j = 0; j < D_801D9210_COUNT; j++) {
        if (pool[j].unk0 & angle) {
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
            D_801D9200 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D9200);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)prim->nextOffset < 0) {
                    pool[j].unk0 = 0;
                } else {
                    alive++;
                    pool[j].unk4++;
                    pool[j].unk8.vx += pool[j].unk10.vx;
                    pool[j].unk8.vz += pool[j].unk10.vz;
                    pool[j].unk10.vx -= pool[j].unk10.vx >> 3;
                    pool[j].unk10.vz -= pool[j].unk10.vz >> 3;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801A029C_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return alive == 0 ? 2 : 0;
}

static s32 func_801A1494(D_801BC3E0_Node *arg0) {
    SVECTOR pos;
    MATRIX m;
    D_801BC3E0_Node *node;
    s32 index;

    index = arg0->unkE;
    if (arg0->unkC == 0) {
        D_801D9B70[index].unk0 = D_800EF2D0[index].flags & (BATTLE_SLOT_FLAG_UNK20 | BATTLE_SLOT_FLAG_UNK1000);
        D_801D9B70[index].unkC = D_800EF2D0[index].pos;
        D_801D9B70[index].unk4 = ((func_801A1494_slot *)D_800EF2D0)[index].unkC;
    }
    if (arg0->unkC < 66) {
        D_800EF2D0[index].flags |= BATTLE_SLOT_FLAG_UNK20 | BATTLE_SLOT_FLAG_UNK1000;
        D_800EF2D0[index].unkC = arg0->unk18 * arg0->unkC / 12;
        D_800EF2D0[index].facing = (arg0->unkC << 13) / 12;
        pos.vx = arg0->unk10.vx - D_801D9B70[index].unkC.vx;
        pos.vy = arg0->unk10.vy - D_801D9B70[index].unkC.vy;
        pos.vz = arg0->unk10.vz - D_801D9B70[index].unkC.vz;
        RotMatrixYXZ((SVECTOR *)&D_800EF2D0[index].unkC, &m);
        ApplyMatrixSV(&m, &pos, &pos);
        D_800EF2D0[index].pos.vx = arg0->unk10.vx - pos.vx;
        D_800EF2D0[index].pos.vy = arg0->unk10.vy - pos.vy;
        D_800EF2D0[index].pos.vz = arg0->unk10.vz - pos.vz;
    }
    if (arg0->unkC < 12) {
        D_800EF2D0[index].pos.vy += rsin((arg0->unkC << 10) / 12) * arg0->unk20 >> 12;
    } else if (arg0->unkC < 54) {
        D_800EF2D0[index].pos.vy += arg0->unk20;
    } else if (arg0->unkC < 66) {
        D_800EF2D0[index].pos.vy += rsin(((arg0->unkC - 54) << 10) / 12 + 0x400) * arg0->unk20 >> 12;
    } else {
        D_800EF2D0[index].pos = D_801D9B70[index].unkC;
        ((func_801A1494_slot *)D_800EF2D0)[index].unkC = D_801D9B70[index].unk4;
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 66) {
        node = func_800B2A84(&D_801BD1F0, func_801A0FAC);
        node->unkC = 0;
        node->unkE = 4 << arg0->unk1A;
        node->unk10.vx = arg0->unk10.vx;
        node->unk10.vy = 0;
        node->unk10.vz = arg0->unk10.vz;
    }
    arg0->unkC++;
    if (arg0->unkC < 68) {
        return 0;
    }
    D_800EF2D0[index].flags &= ~(BATTLE_SLOT_FLAG_UNK20 | BATTLE_SLOT_FLAG_UNK1000);
    D_800EF2D0[index].flags |= D_801D9B70[index].unk0;
    func_800BFE1C(&D_801BC3A0->anims->parts[arg0->unk1A]);
    return 2;
}

static s32 func_801A1910(D_801BC3E0_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    if (arg0->unkE > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unkE--;
    } else {
        rot.vx = 0;
        rot.vy = 0;
        rot.vz = 0;
        RotMatrixYXZ(&rot, &m);
        m.t[0] = arg0->unk10.vx;
        m.t[1] = arg0->unk10.vy;
        m.t[2] = arg0->unk10.vz;
        scale.vx = scale.vz = arg0->unk1C;
        scale.vy = arg0->unk20;
        ScaleMatrix(&m, &scale);
        CompMatrix(&D_800F02C8, &m, &m);
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        prim = func_800B3698(sizeof(BattleEffectPrim));
        prim->dispatch = D_801BB220;
        prim->unk08.word = 0;
        prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
        if (arg0->unkC >= 6) {
            prim->depth = (arg0->unkC - 6) << 9;
            prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        }
        D_801D9200 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D9200);
        func_800B36B8(sizeof(BattleEffectPrim));
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unk20 += arg0->unk22;
        arg0->unk22 -= arg0->unk22 / 10;
        return ++arg0->unkC > 13 ? 2 : 0;
    }
    return 0;
}

#ifdef NON_MATCHING
s32 func_801A1AE0(D_801BC3E0_Node *arg0) {
    SVECTOR pos;
    D_801BC3E0_Node *node;
    D_801BC3E0_Node *ring;
    s32 index;
    s32 i;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_800C6DEC(&D_800EF2D0[D_801BC3A8], &arg0->unk10);
        arg0->unk10.vx += rsin(D_800EF2D0[D_801BC3A8].facing) * -2800 >> 12;
        arg0->unk10.vy = 0;
        arg0->unk10.vz += rcos(D_800EF2D0[D_801BC3A8].facing) * -2800 >> 12;
        D_801D9C6C = startVibration(D_801BBEA0, 1, 0x80);
    }
    if (arg0->unkC == 24) {
        for (i = 0; i < 3; i++) {
            node = func_800B2A84(&D_801BD1F0, func_801A00F4);
            node->unkC = 0;
            node->unkE = i * 3;
            node->unk10 = arg0->unk10;
            node->unk1C = node->unk1E = 0x5CC;
        }
    }
    if (arg0->unkC == 24) {
        node = func_800B2A84(&D_801BD1F0, func_801A029C);
        node->unkC = 0;
        node->unk10 = arg0->unk10;
    }
    if (arg0->unkC == 24) {
        node = func_800B2A84(&D_801BD1F0, func_801A07B4);
        node->unkC = 0;
        node->unk10 = arg0->unk10;
    }
    if (arg0->unkC == 24) {
        node = func_800B2A84(&D_801BD1F0, func_801A0D48);
        node->unkC = 0;
    }
    if (arg0->unkC == 24) {
        for (i = 0; i < D_801BC3A0->anims->unk010; i++) {
            index = D_801BC3A0->anims->parts[i].half[0].unk0;
            node = func_800B2A84(&D_801BD1F0, func_801A1494);
            node->unkC = 0;
            node->unkE = index;
            func_800C6DEC(&D_800EF2D0[index], &node->unk10);
            node->unk18 = (rand() % 3 + 1) << 12;
            node->unk1A = i;
            node->unk20 = -(rand() % 2500 + 6000);
            ring = func_800B2A84(&D_801BD1F0, func_801A1910);
            ring->unkC = 0;
            ring->unkE = 1;
            ring->unk10.vx = node->unk10.vx;
            ring->unk10.vy = 0;
            ring->unk10.vz = node->unk10.vz;
            ring->unk18 = rand() % 4096;
            ring->unk1C = rand() % 640 + 0x900;
            ring->unk20 = ring->unk22 = (rand() % 2048 + 0x1800) / 8;
        }
    }
    if (arg0->unkC == 1) {
        func_800C4764(D_801BBFB4, 0, 0x80);
    }
    if (arg0->unkC == 92) {
        func_800B37E0(D_801BC3A0->unk002, &pos);
        func_800C4784(D_801BC2D4, 0, &pos);
    }
    if (arg0->unkC == 97) {
        if (isVibrationPlaying(D_801D9C6C)) {
            stopVibration(D_801D9C6C);
        }
    }
    return ++arg0->unkC > 100 ? 2 : 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_321/nonmatchings/effect_321", func_801A1AE0);
#endif

static s32 func_801A2034(D_801BC3B0_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801BD200[0], (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return arg0->unkE != 0 ? 2 : 0;
}

static s32 func_801A208C(D_801BC3B0_Node *arg0) {
    D_801BC3B0_Node *task;
    s32 count;

    D_801D9200 = (arg0->unkC & 1) ? D_801BD200[1] : D_801BD200[0];
    count = func_800B2B68(&D_801BD1F0);
    if (count == 0) {
        task = func_800B2A84(&D_801BC3D0, func_801A2034);
        task->unkC = 0;
        task->unkE = 0;
    }
    arg0->unkC++;
    return count == 0 ? 2 : 0;
}
