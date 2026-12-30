/**
 * @file effect_186.c
 * @brief Blaster
 */
#include "common.h"
#include "effect.h"
#include "effect/effect_186.h"
#include "effect/gte_func_801ABBD8.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"
#include "battle/bc_object11.h"
#include "effect/lib/emit_mode.h"
#include "battle/bc_object16.h"
#include "battle/bc_object9.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "effect/lib/emit_common.h"

extern s32 D_801DE7D4;

extern func_800B2A84_List D_801DE7C0;

extern func_800B2A84_List D_801DD9A0;

extern u8 *D_801DE7D0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801DD9A0_Node;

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
} D_801DE7C0_Node; /* 0x24 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ VECTOR unk28;
    /** 0x38 */ VECTOR unk38;
} func_801A1414_work; /* 0x48 */

#define D_801E1B40_COUNT 100

#define D_801E1B40_UNK0_FLAG_1 0x1

#define D_801E1B40_UNK0_FLAG_2 0x2

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801E1B40_Struct;

extern u8 D_801A2170[];

extern u8 D_801A246C[];

extern BattleSpriteAnim D_801DAD0C;

extern BattleSpriteAnim D_801DAD80;

extern BattleSpriteAnim D_801DAF2C;

extern BattleSpriteAnim D_801DB0D8;

#define D_801DB224_COUNT 102

extern SVECTOR D_801DB224[D_801DB224_COUNT];

extern SVECTOR D_801DB55C[D_801DB224_COUNT];

extern SVECTOR D_801DB894[D_801DB224_COUNT];

extern SVECTOR D_801DBBCC[D_801DB224_COUNT];

extern s32 D_801DBEFC[];

extern s32 D_801DC704[];

extern s32 D_801DD1B4[];

extern u8 D_801DD7A4[];

extern VECTOR D_801DD8CC;

/** Four tables of five meshes that follow each other. func_801A0884 reads all 20 through the first one. */
extern SVECTOR *D_801DD8DC[5];

extern SVECTOR *D_801DD8F0[5];

extern SVECTOR *D_801DD904[5];

extern SVECTOR *D_801DD918[5];

extern s32 D_801DD92C[8];

extern s32 D_801DD94C[9];

extern EffectAnimSet *D_801DD970;

extern s32 D_801DD974;

extern s32 D_801DD978;

#define D_801DD980_COUNT 2

extern D_801DD9A0_Node D_801DD980[D_801DD980_COUNT];

#define D_801DD9B0_COUNT 100

extern D_801DE7C0_Node D_801DD9B0[D_801DD9B0_COUNT];

extern SVECTOR D_801DE7D8;

extern SVECTOR D_801DE7E0;

extern SVECTOR D_801DE7E8;

extern VECTOR D_801DE800;

extern VECTOR D_801DE810;

extern MATRIX D_801DE820;

extern D_801E1B40_Struct D_801E1B40[D_801E1B40_COUNT];

static s32 func_801A1A10(D_801DE7C0_Node *arg0);

static s32 func_801A20D4(D_801DD9A0_Node *arg0);

static s32 func_801A207C(D_801DD9A0_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801DD9A0_Node *task;
    D_801DE7C0_Node *node;
    s32 i;

    D_801DE7D0 = D_801A246C;
    D_801DD970 = arg0;
    D_801DD974 = arg0->anims->parts->half[0].unk0;
    D_801DD978 = arg0->slot;
    func_800B2A00(&D_801DD9A0, D_801DD980, sizeof(D_801DD9A0_Node), D_801DD980_COUNT);
    task = func_800B2A84(&D_801DD9A0, func_801A20D4);
    task->unkC = 0;
    func_800B2A00(&D_801DE7C0, D_801DD9B0, sizeof(D_801DE7C0_Node), D_801DD9B0_COUNT);
    node = func_800B2A84(&D_801DE7C0, func_801A1A10);
    node->unkC = 0;
    for (i = 0; i < D_801E1B40_COUNT; i++) {
        D_801E1B40[i].unk0 = 0;
    }
    func_800C3BE0(D_801A2170);
    func_800BB084(D_801A246C);
    return &D_801DD9A0;
}

static s32 func_801A0104(D_801DE7C0_Node *arg0) {
    s32 frame;
    s32 peak;
    s32 length;
    s32 level;

    // unkE holds the lengths of three stages, one in each hex digit
    frame = arg0->unkC;
    peak = arg0->unk1C;
    length = arg0->unkE & 0xF;
    if (frame < length) {
        level = peak / length * frame;
    } else {
        frame -= length;
        length = (arg0->unkE >> 4) & 0xF;
        if (frame < length) {
            level = peak;
        } else {
            frame -= length;
            length = (arg0->unkE >> 8) & 0xF;
            if (frame < length) {
                level = peak - peak / length * frame;
            } else {
                level = -1;
            }
        }
    }
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        if (level < 0) {
            return 2;
        }
        func_800C6B38(level, level >> 2, level >> 2);
    }
    return 0;
}

static s32 func_801A0240(D_801DE7C0_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    MATRIX turn;
    VECTOR scale;
    VECTOR from[2];
    VECTOR axis;
    BattleSpritePrim *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = D_801DE7E8.vx;
    m.t[1] = D_801DE7E8.vy;
    m.t[2] = D_801DE7E8.vz;
    scale.vx = arg0->unk1C * D_801DE7E8.pad / 820;
    scale.vy = arg0->unk20;
    scale.vz = 0;
    ScaleMatrix(&m, &scale);
    from[0].vx = -ONE;
    from[0].vy = 0;
    from[0].vz = 0;
    func_800C6F88(func_800C6EAC(&from[0], &D_801DE810, &axis), &turn, &axis);
    MulMatrix2(&turn, &m);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801DAD0C;
    prim->frame = arg0->unkC & 3;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    D_801DE7D4 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801DE7D4);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= arg0->unkE) * 2;
}

static s32 func_801A0400(D_801DE7C0_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale; // unused, like the other two; the original's stack frame has room for them
    BattleEffectPrim *prim;
    s32 head;

    func_800C96E4(&D_801DE7E8, arg0->unk1C, -(arg0->unk1C >> 3));
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801DD1B4;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= arg0->unk20) {
        prim->depth = ONE / arg0->unk22 * (arg0->unkC - arg0->unk20);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = D_801DE7D4;
    D_801DE7D4 = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= arg0->unkE) * 2;
}

static s32 func_801A0544(D_801DE7C0_Node *arg0) {
    SVECTOR from;
    D_801DE7C0_Node *task;
    s32 frame;
    s32 start;
    s32 end;

    func_800B3960(&D_800EF2D0[D_801DD978], 49, 0x1000, &from);
    func_800B3960(&D_800EF2D0[D_801DD978], 50, 0x1000, &D_801DE7E8);
    D_801DE810.vx = from.vx - D_801DE7E8.vx;
    D_801DE810.vy = from.vy - D_801DE7E8.vy;
    D_801DE810.vz = from.vz - D_801DE7E8.vz;
    D_801DE7E8.pad = SquareRoot0(VectorNormal(&D_801DE810, &D_801DE810));
    D_801DE7E8.vx = (D_801DE7E8.vx + from.vx) / 2;
    D_801DE7E8.vy = (D_801DE7E8.vy + from.vy) / 2;
    D_801DE7E8.vz = (D_801DE7E8.vz + from.vz) / 2;
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    end = D_801DD94C[arg0->unkE];
    frame = arg0->unkC;
    start = D_801DD94C[arg0->unkE - 1];
    if (frame < end && frame >= start) {
        if (frame == start) {
            if (arg0->unkE & 1) {
                task = func_800B2A84(&D_801DE7C0, func_801A0240);
                task->unkC = 0;
                task->unkE = end - frame;
                task->unk1C = 0x680;
                task->unk20 = 0x400;
                task = func_800B2A84(&D_801DE7C0, func_801A0400);
                task->unkC = 0;
                task->unkE = end - frame;
                task->unk1C = rand() % 768 + 0x900;
                task->unk20 = task->unk22 = task->unkE / 2;
            }
            arg0->unkE++;
        }
    }
    arg0->unkC++;
    return (arg0->unkC > 39) * 2;
}

static void func_801A07D0(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, s32 arg3) {
    s32 i;

    for (i = 0; i < D_801DB224_COUNT; i++) {
        arg2->vx = arg0->vx + ((arg1->vx - arg0->vx) * arg3 >> 12);
        arg2->vy = arg0->vy + ((arg1->vy - arg0->vy) * arg3 >> 12);
        arg2->vz = arg0->vz + ((arg1->vz - arg0->vz) * arg3 >> 12);
        arg0++;
        arg1++;
        arg2++;
    }
}

static s32 func_801A0884(D_801DE7C0_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;
    s32 head;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = D_801DE7D8.vx;
    m.t[1] = D_801DE7D8.vy;
    m.t[2] = D_801DE7D8.vz;
    scale.vx = scale.vy = arg0->unk1C;
    scale.vz = (D_801DE7D8.pad << 12) / 5000;
    ScaleMatrix(&m, &scale);
    MulMatrix2(&D_801DE820, &m);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801DBEFC;
    prim->unk04 = (s32 *)D_801DD8DC[arg0->unk1A % 20];
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    if (arg0->unkC >= arg0->unk20) {
        prim->depth = ONE / arg0->unk22 * (arg0->unkC - arg0->unk20);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = D_801DE7D4;
    D_801DE7D4 = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1A++;
    arg0->unkC++;
    return (arg0->unkC >= arg0->unkE) * 2;
}

static s32 func_801A0AC0(D_801DE7C0_Node *arg0) {
    D_801DE7C0_Node *task;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 13 && (arg0->unkC & 1)) {
        task = func_800B2A84(&D_801DE7C0, func_801A0884);
        task->unkC = 0;
        task->unkE = rand() % 10 + 10;
        task->unk18 = (arg0->unkE & 1) ? -0x200 : 0x200;
        task->unk1A = rand() % 5;
        task->unk1C = rand() % 2560 + 0xB00;
        task->unk1E = task->unk1C / 4;
        task->unk22 = 4;
        task->unk20 = task->unkE - 4;
        arg0->unkE++;
    }
    arg0->unkC++;
    return (arg0->unkC > 29) * 2;
}

static s32 func_801A0C44(D_801DE7C0_Node *arg0) {
    BattleSpritePrim *prim;
    s32 alive;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    alive = 0;
    prim->anim = &D_801DAF2C;
    prim->flags = 0;
    for (i = 0; i < D_801E1B40_COUNT; i++) {
        if (D_801E1B40[i].unk0 & D_801E1B40_UNK0_FLAG_1) {
            prim->frame = D_801E1B40[i].unk4;
            func_800C96E4(&D_801E1B40[i].unk8, D_801E1B40[i].unk6, -(D_801E1B40[i].unk6 >> 4));
            D_801DE7D4 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801DE7D4);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801E1B40[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801E1B40[i].unk0 = 0;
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
    if (arg0->unkC >= 0 && arg0->unkC < 17) {
        for (i = 0; i < 1; i++) {
            for (j = 0; j < D_801E1B40_COUNT; j++) {
                if (D_801E1B40[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801E1B40_COUNT) {
                break;
            }
            D_801E1B40[j].unk0 = D_801E1B40_UNK0_FLAG_1;
            D_801E1B40[j].unk4 = 0;
            D_801E1B40[j].unk6 = rand() % 512 + 0x500;
            D_801E1B40[j].unk8 = D_801DE7D8;
            D_801E1B40[j].unk8.vx += rand() % 320 - 160;
            D_801E1B40[j].unk8.vy += rand() % 320 - 160;
            D_801E1B40[j].unk8.vz += rand() % 320 - 160;
            for (j = 0; j < D_801E1B40_COUNT; j++) {
                if (D_801E1B40[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801E1B40_COUNT) {
                break;
            }
            D_801E1B40[j].unk0 = D_801E1B40_UNK0_FLAG_1;
            D_801E1B40[j].unk4 = 0;
            D_801E1B40[j].unk6 = rand() % 1280 + 0x700;
            D_801E1B40[j].unk8 = D_801DE7E0;
            D_801E1B40[j].unk8.vx += rand() % 520 - 260;
            D_801E1B40[j].unk8.vy += rand() % 520 - 260;
            D_801E1B40[j].unk8.vz += rand() % 520 - 260;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || alive != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A1098(D_801DE7C0_Node *arg0) {
    BattleSpritePrim *prim;
    s32 level;

    func_800C96E4(&D_801DE7D8, arg0->unk1C, -(arg0->unk1C >> 4));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801DAD80;
    prim->frame = arg0->unkC & 0xF;
    prim->flags = 0;
    if (arg0->unkC >= 14) {
        level = 128 - (arg0->unkC - 14) * 16;
        prim->colour.r = prim->colour.g = prim->colour.b = level;
        prim->flags |= BATTLE_SPRITE_FLAG_COLOUR;
    }
    D_801DE7D4 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801DE7D4);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC > 21) * 2;
}

static s32 func_801A11A8(D_801DE7C0_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;
    s32 head;
    s32 shake;
    s32 z;

    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = D_801DE7E0.vx;
    m.t[1] = D_801DE7E0.vy;
    m.t[2] = D_801DE7E0.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801DC704;
    // Written as a word, which covers the padding behind it.
    *(s32 *)&prim->unk10 = (arg0->unkC % 8 & 1) == 0;
    prim->unk18 = D_801DD92C[arg0->unkC & 7];
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK400 | BATTLE_EFFECT_PRIM_FLAG_UNK1000;
    if (arg0->unkC >= 16) {
        prim->depth = (arg0->unkC - 16) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = D_801DE7D4;
    D_801DE7D4 = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    shake = rsin((arg0->unkC << 11) / 24) * 40 >> 12;
    D_800EF2D0[D_801DD974].pos.vz = arg0->unk10.vz;
    z = D_800EF2D0[D_801DD974].pos.vz;
    D_800EF2D0[D_801DD974].pos.vz = (arg0->unkC & 1) == 0 ? z - shake : z + shake;
    arg0->unkC++;
    if (arg0->unkC < 24) {
        return 0;
    }
    D_800EF2D0[D_801DD974].pos.vz = arg0->unk10.vz;
    return 2;
}

static s32 func_801A1414(D_801DE7C0_Node *arg0) {
    BattleSpritePrim *prim;
    func_801A1414_work *work;
    s32 active;
    s32 speed;
    s32 i;
    s32 j; // also holds the distance to move a sprite along its view direction, which the match needs

    prim = func_800B3698(sizeof(BattleSpritePrim));
    work = func_800B3698(sizeof(func_801A1414_work));
    active = 0;
    prim->anim = &D_801DB0D8;
    prim->flags = 0;
    work->unk8 = D_801DE820;
    work->unk8.t[0] = D_801DE7E0.vx;
    work->unk8.t[1] = D_801DE7E0.vy;
    work->unk8.t[2] = D_801DE7E0.vz;
    CompMatrix(&D_800F02C8, &work->unk8, &work->unk8);
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    for (i = 0; i < D_801E1B40_COUNT; i++) {
        if (D_801E1B40[i].unk0 & D_801E1B40_UNK0_FLAG_2) {
            gte_ldv0(&D_801E1B40[i].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(D_801E1B40[i].unk6);
            prim->frame = D_801E1B40[i].unk4;
            gte_stlvnl(&work->unk38);
            VectorNormal(&work->unk38, &work->unk28);
            j = -(D_801E1B40[i].unk6 >> 3);
            work->unk38.vx += work->unk28.vx * j >> 12;
            work->unk38.vy += work->unk28.vy * j >> 12;
            work->unk38.vz += work->unk28.vz * j >> 12;
            gte_SetTransVector(&work->unk38);
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801E1B40[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801E1B40[i].unk0 = 0;
                } else {
                    active++;
                    D_801E1B40[i].unk8.vx += D_801E1B40[i].unk10.vx;
                    D_801E1B40[i].unk8.vy += D_801E1B40[i].unk10.vy;
                    D_801E1B40[i].unk8.vz += D_801E1B40[i].unk10.vz;
                    D_801E1B40[i].unk10.vx -= D_801E1B40[i].unk10.vx >> 2;
                    D_801E1B40[i].unk10.vy -= D_801E1B40[i].unk10.vy >> 2;
                    D_801E1B40[i].unk10.vz -= D_801E1B40[i].unk10.vz >> 2;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_801A1414_work));
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    work = func_800B3698(sizeof(func_801A1414_work));
    if (arg0->unkC >= 0 && arg0->unkC < 15) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < D_801E1B40_COUNT; j++) {
                if (D_801E1B40[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801E1B40_COUNT) {
                break;
            }
            D_801E1B40[j].unk0 = D_801E1B40_UNK0_FLAG_2;
            D_801E1B40[j].unk4 = 0;
            D_801E1B40[j].unk6 = rand() % 2048 + 0x900;
            D_801E1B40[j].unk8.vx = rand() % 400 - 200;
            D_801E1B40[j].unk8.vy = rand() % 400 - 200;
            D_801E1B40[j].unk8.vz = -(rand() % 100);
            work->unk28.vx = rand() % 4096 - 0x800;
            work->unk28.vy = rand() % 4096 - 0x800;
            work->unk28.vz = -(rand() % 1280);
            VectorNormal(&work->unk28, &work->unk28);
            speed = rand() % 260 + 200;
            D_801E1B40[j].unk10.vx = speed * work->unk28.vx >> 12;
            D_801E1B40[j].unk10.vy = speed * work->unk28.vy >> 12;
            D_801E1B40[j].unk10.vz = speed * work->unk28.vz >> 12;
        }
    }
    func_800B36B8(sizeof(func_801A1414_work));
    arg0->unkC++;
    if (arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A1A10(D_801DE7C0_Node *arg0) {
    VECTOR dir;
    VECTOR axis;
    MATRIX turn;
    s32 i;
    D_801DE7C0_Node *task;

    func_800B3960(&D_800EF2D0[D_801DD978], 21, 0x1000, &D_801DE7D8);
    if (arg0->unkC == 0) {
        func_800C6DEC(&D_800EF2D0[D_801DD974], &D_801DE7E0);
    }
    D_801DE800.vx = D_801DE7E0.vx - D_801DE7D8.vx;
    D_801DE800.vy = 0;
    D_801DE800.vz = D_801DE7E0.vz - D_801DE7D8.vz;
    VectorNormal(&D_801DE800, &dir);
    func_800C6F88(func_800C6EAC(&D_801DD8CC, &dir, &axis), &D_801DE820, &axis);
    D_801DE800.vy = D_801DE7E0.vy - D_801DE7D8.vy;
    D_801DE7D8.pad = SquareRoot0(VectorNormal(&D_801DE800, &D_801DE800));
    func_800C6F88(func_800C6EAC(&dir, &D_801DE800, &axis), &turn, &axis);
    MulMatrix2(&turn, &D_801DE820);
    D_801DE7D8.vx += D_801DE800.vx * 300 >> 12;
    D_801DE7D8.vy += D_801DE800.vy * 300 >> 12;
    D_801DE7D8.vz += D_801DE800.vz * 300 >> 12;
    D_801DE7D8.pad -= 300;
    if (arg0->unkC == 0) {
        D_801DE7E0.vx += -(D_801DE800.vx * 400) >> 12;
        D_801DE7E0.vy += -(D_801DE800.vy * 400) >> 12;
        D_801DE7E0.vz += -(D_801DE800.vz * 400) >> 12;
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        for (i = 1; i < 5; i++) {
            func_801A07D0(D_801DB224, D_801DB55C, D_801DD8DC[i], ONE / 5 * i);
        }
        for (i = 1; i < 5; i++) {
            func_801A07D0(D_801DB55C, D_801DB894, D_801DD8F0[i], ONE / 5 * i);
        }
        for (i = 1; i < 5; i++) {
            func_801A07D0(D_801DB894, D_801DBBCC, D_801DD904[i], ONE / 5 * i);
        }
        for (i = 1; i < 5; i++) {
            func_801A07D0(D_801DBBCC, D_801DB224, D_801DD918[i], ONE / 5 * i);
        }
    }
    if (arg0->unkC == 7) {
        task = func_800B2A84(&D_801DE7C0, func_801A0544);
        task->unkC = 0;
        task->unkE = 1;
    }
    if (arg0->unkC == 39) {
        task = func_800B2A84(&D_801DE7C0, func_801A0104);
        task->unkC = 0;
        task->unkE = 0xE10;
        task->unk1C = 255;
    }
    if (arg0->unkC == 40) {
        task = func_800B2A84(&D_801DE7C0, func_801A0AC0);
        task->unkC = 0;
        task->unkE = 1;
    }
    if (arg0->unkC == 39) {
        task = func_800B2A84(&D_801DE7C0, func_801A0C44);
        task->unkC = 0;
    }
    if (arg0->unkC == 39) {
        task = func_800B2A84(&D_801DE7C0, func_801A1098);
        task->unkC = 0;
        task->unk1C = 0xE00;
    }
    if (arg0->unkC == 40) {
        task = func_800B2A84(&D_801DE7C0, func_801A11A8);
        task->unkC = 0;
        task->unk10 = D_800EF2D0[D_801DD974].pos;
        task->unk18 = D_800EF2D0[D_801DD978].facing + 0x800;
        task->unk1C = 0x1600;
    }
    if (arg0->unkC == 40) {
        task = func_800B2A84(&D_801DE7C0, func_801A1414);
        task->unkC = 0;
    }
    if (arg0->unkC == 60) {
        func_800BFE1C(D_801DD970->anims->parts);
    }
    if (arg0->unkC <= 16) {
        func_800C6DB4(arg0->unkC << 7, 0);
    } else if (arg0->unkC >= 57) {
        func_800C6DB4(0x800 - ((arg0->unkC - 57) << 8), 0);
    }
    if (arg0->unkC == 7) {
        func_800C4764(D_801DD7A4, 0, 0x80);
    }
    arg0->unkC++;
    if (arg0->unkC <= 65) {
        return 0;
    }
    func_800C6DB4(0, 0);
    return 2;
}

static s32 func_801A207C(D_801DD9A0_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801DE7D0, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

static s32 func_801A20D4(D_801DD9A0_Node *arg0) {
    D_801DD9A0_Node *task;
    s32 count;

    D_801DE7D4 = (s32)((arg0->unkC & 1) ? D_801DE7D0 + 0xC000 : D_801DE7D0);
    count = func_800B2B68(&D_801DE7C0);
    if (count == 0) {
        task = func_800B2A84(&D_801DD9A0, func_801A207C);
        task->unkC = 0;
        task->unkE = 0;
    }
    arg0->unkC++;
    return (count == 0) * 2;
}
