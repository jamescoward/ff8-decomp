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
#include "effect/effect_143.h"

#define D_801CDBFC_COUNT 1
#define D_801CDC1C_COUNT 100

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801CDBFC_Node; /* 0x10 */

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
} D_801CDC1C_Node; /* 0x24 */

extern EffectAnimSet *D_801CDBEC;
extern s32 D_801CDBF0;
extern s32 D_801CDBF4;
extern D_801CDBFC_Node D_801CDBFC[D_801CDBFC_COUNT];
extern func_800B2A84_List D_801CDC0C;
extern D_801CDC1C_Node D_801CDC1C[D_801CDC1C_COUNT];
extern func_800B2A84_List D_801CEA2C;
extern u8 *D_801CEA3C;
extern void *D_801CEA40;
extern SVECTOR D_801CEA4C[];
extern BattleSpriteAnim D_801CA688;
extern s32 D_801CA834[];
extern s32 D_801CC66C[];
extern s32 D_801CCF3C[];
extern s32 D_801CD2FC[];
extern u8 D_801CD9E4[];
extern u8 D_801A1520[];

#define D_801A2068_HALF 0x10000

extern u8 D_801A2068[];

static s32 func_801A0A58(D_801CDC1C_Node *arg0);
static s32 func_801A14B4(D_801CDBFC_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801CDBFC_Node *root;
    D_801CDC1C_Node *task;

    D_801CEA3C = D_801A2068;
    D_801CDBEC = arg0;
    D_801CDBF0 = arg0->anims->parts->half[0].unk0;
    D_801CDBF4 = arg0->slot;
    func_800B2A00(&D_801CDC0C, D_801CDBFC, sizeof(D_801CDBFC_Node), D_801CDBFC_COUNT);
    root = func_800B2A84(&D_801CDC0C, func_801A14B4);
    root->unkC = 0;
    func_800B2A00(&D_801CEA2C, D_801CDC1C, sizeof(D_801CDC1C_Node), D_801CDC1C_COUNT);
    task = func_800B2A84(&D_801CEA2C, func_801A0A58);
    task->unkC = 0;
    task->unkE = 0;
    task->unk20 = D_801CDBEC->anims->parts->half[0].unk0;
    if (!(D_801CDBEC->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801A1520);
        func_800BB084(D_801A2068);
    }
    return &D_801CDC0C;
}

static s32 func_801A012C(D_801CDC1C_Node *arg0) {
    SVECTOR angle;
    MATRIX mtx;
    VECTOR scale;
    BattleSpritePrim *prim;
    s32 shade;

    if (arg0->unkE > 0) {
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            arg0->unkE--;
        }
        return 0;
    }
    func_800C96E4(&arg0->unk10, arg0->unk1C, -(arg0->unk1C >> 4));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801CA688;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    D_801CEA40 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CEA40);
    angle.vx = 0x400;
    angle.vy = 0;
    angle.vz = 0;
    RotMatrix(&angle, &mtx);
    mtx.t[0] = arg0->unk10.vx;
    mtx.t[1] = arg0->unk10.pad;
    mtx.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = arg0->unk1C;
    scale.vz = ONE;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    shade = arg0->unk10.vy;
    if (shade < -2000) {
        shade = -2000;
    }
    shade = (shade << 12) / -2000;
    shade = 160 - shade * 160 / ONE;
    prim->colour.r = prim->colour.g = prim->colour.b = shade;
    prim->flags = BATTLE_SPRITE_FLAG_COLOUR | BATTLE_SPRITE_FLAG_UV_INSET;
    D_801CEA40 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CEA40);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        return (arg0->unkC > 15) * 2;
    }
    return 0;
}

static s32 func_801A0350(D_801CDC1C_Node *arg0) {
    SVECTOR angle;
    MATRIX mtx;
    VECTOR scale;
    BattleEffectPrim *prim;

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
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801CD2FC;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 10) {
        prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
        prim->depth = (arg0->unkC - 10) * (ONE / 10);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    // func_800CBC68 takes and returns the primitive pointer as an s32.
    D_801CEA40 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801CEA40);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 12;
    arg0->unkC++;
    return (arg0->unkC > 19) * 2;
}

static s32 func_801A0514(D_801CDC1C_Node *arg0) {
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
    prim->dispatch = D_801CA834;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 14) {
        prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
        prim->depth = (arg0->unkC - 14) * (ONE / 10);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    // func_800CBC68 takes and returns the primitive pointer as an s32.
    D_801CEA40 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801CEA40);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 4;
    arg0->unkC++;
    return (arg0->unkC > 23) * 2;
}

static s32 func_801A06D0(D_801CDC1C_Node *arg0) {
    // Never used, but the match needs their room on the stack.
    SVECTOR angle;
    MATRIX mtx;
    VECTOR scale;
    BattleEffectPrim *prim;

    func_800C96E4(&arg0->unk10, arg0->unk1C, -(arg0->unk1C >> 5));
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801CC66C;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    // func_800CBC68 takes and returns the primitive pointer as an s32.
    D_801CEA40 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801CEA40);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unk1C += arg0->unk1E;
        arg0->unk1E += arg0->unk1E >> 6;
        arg0->unkC++;
        return (D_801CEA4C[arg0->unkE].pad == 0) * 2;
    }
    return 0;
}

static s32 func_801A07D4(D_801CDC1C_Node *arg0) {
    SVECTOR angle; // never used, but the match needs its room on the stack
    MATRIX mtx;
    MATRIX unused; // the same
    VECTOR scale;
    VECTOR from;
    VECTOR dir;
    VECTOR axis;
    BattleEffectPrim *prim;

    axis.vx = arg0->unk18;
    axis.vy = arg0->unk1A;
    axis.vz = arg0->unk1C;
    dir.vx = arg0->unk10.vx;
    dir.vy = arg0->unk10.vy;
    dir.vz = arg0->unk10.vz;
    func_800C6F88(arg0->unk10.pad, &mtx, &axis);
    ApplyMatrixLV(&mtx, &dir, &dir);
    from.vx = 0;
    from.vy = -ONE;
    from.vz = 0;
    func_800C6F88(func_800C6EAC(&from, &dir, &axis), &mtx, &axis);
    mtx.t[0] = D_801CEA4C[arg0->unkE].vx;
    mtx.t[1] = D_801CEA4C[arg0->unkE].vy;
    mtx.t[2] = D_801CEA4C[arg0->unkE].vz;
    scale.vx = scale.vz = 0x2000;
    scale.vy = arg0->unk22;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801CCF3C;
    prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC < 6) {
        prim->depth = ONE - arg0->unkC * (ONE / 6);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    } else if (arg0->unkC >= 14) {
        prim->depth = (arg0->unkC - 14) * (ONE / 6);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    // func_800CBC68 takes and returns the primitive pointer as an s32.
    D_801CEA40 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801CEA40);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk10.pad += arg0->unk1E;
    arg0->unkC++;
    return (arg0->unkC > 19) * 2;
}

static s32 func_801A0A58(D_801CDC1C_Node *arg0) {
    VECTOR dir;
    VECTOR axis;
    SVECTOR pan;
    D_801CDC1C_Node *node;
    D_801CDC1C_Node *next;
    s32 range;
    // The match needs i to also hold the next target, and n to be a count first and a counter later.
    s32 i;
    s32 n;
    s16 size;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_800C6DEC(&D_800EF2D0[arg0->unk20], &D_801CEA4C[arg0->unkE]);
        D_801CEA4C[arg0->unkE].pad = 1;
    }
    if (arg0->unkC >= 1 && arg0->unkC < 15) {
        n = arg0->unkC / 6 + 1;
        for (i = 0; i < n; i++) {
            node = func_800B2A84(&D_801CEA2C, func_801A07D4);
            node->unkC = 0;
            node->unkE = arg0->unkE;
            dir.vx = rand() % 4096 - 2048;
            dir.vy = rand() % 4096 - 2048;
            dir.vz = rand() % 4096 - 2048;
            VectorNormal(&dir, &dir);
            axis.vx = rand() % 4096 - 2048;
            axis.vy = rand() % 4096 - 2048;
            axis.vz = rand() % 4096 - 2048;
            VectorNormal(&axis, &axis);
            OuterProduct12(&dir, &axis, &axis);
            node->unk10.vx = dir.vx;
            node->unk10.vy = dir.vy;
            node->unk10.vz = dir.vz;
            node->unk10.pad = 0;
            node->unk18 = axis.vx;
            node->unk1A = axis.vy;
            node->unk1C = axis.vz;
            node->unk1E = rand() % 30 + 20;
            size = rand() % 2500 + 1500;
            node->unk22 = (size << 12) / 1900;
        }
    }
    if (arg0->unkC == 4) {
        node = func_800B2A84(&D_801CEA2C, func_801A06D0);
        node->unkC = 0;
        node->unkE = arg0->unkE;
        node->unk10 = D_801CEA4C[arg0->unkE];
        node->unk1C = 0;
        node->unk1E = 0x80;
    }
    if (arg0->unkC == 32) {
        func_800C6D3C(0, 1, 2, 0xFF);
    }
    if (arg0->unkC == 33) {
        D_801CEA4C[arg0->unkE].pad = 0;
    }
    if (arg0->unkC == 33) {
        node = func_800B2A84(&D_801CEA2C, func_801A0514);
        node->unkC = 0;
        node->unk10 = D_801CEA4C[arg0->unkE];
        node->unk18 = rand() % 4096;
        node->unk1A = rand() % 30 + 60;
        node->unk1E = node->unk1C = 0x355;
        node = func_800B2A84(&D_801CEA2C, func_801A0514);
        node->unkC = 0;
        node->unk10 = D_801CEA4C[arg0->unkE];
        node->unk18 = rand() % 4096;
        node->unk1A = -(rand() % 20 + 40);
        node->unk1E = node->unk1C = 0x2AA;
    }
    if (arg0->unkC == 33) {
        node = func_800B2A84(&D_801CEA2C, func_801A0350);
        node->unkC = 0;
        node->unk10 = D_801CEA4C[arg0->unkE];
        node->unk1E = node->unk1C = 0x555;
    }
    if (arg0->unkC >= 36 && arg0->unkC < 49) {
        range = D_800EF2D0[arg0->unk20].unk026 * 425 >> 9;
        if (range > 1800) {
            range = 1800;
        }
        for (n = 0; n < 2; n++) {
            node = func_800B2A84(&D_801CEA2C, func_801A012C);
            node->unkC = 0;
            node->unkE = n + rand() % 6;
            node->unk10 = D_801CEA4C[arg0->unkE];
            node->unk10.vx += rand() % range - (range >> 1);
            node->unk10.vy += rand() % range - (range >> 1);
            node->unk10.vz += rand() % range - (range >> 1);
            node->unk10.pad = D_800EF2D0[arg0->unk20].unk024;
            if (node->unk10.vy > node->unk10.pad - 450) {
                node->unk10.vy -= rand() % 200 + 350;
            }
            node->unk1C = rand() % 3072 + 0xB00;
        }
    }
    if (arg0->unkC == 48) {
        func_800BFE1C(D_801CDBEC->anims[arg0->unkE].parts);
    }
    if (arg0->unkC == 44) {
        i = arg0->unkE + 1;
        if (i <= D_801CDBEC->anims->unk011) {
            next = func_800B2A84(&D_801CEA2C, func_801A0A58);
            next->unkC = 0;
            next->unkE = i;
            next->unk20 = D_801CDBEC->anims[i].parts->half[0].unk0;
        }
    }
    if (arg0->unkE == 0 && arg0->unkC < 9) {
        func_800C6DB4(arg0->unkC << 8, 0x101060);
    } else if (arg0->unkE == D_801CDBEC->anims->unk011 && arg0->unkC >= 52) {
        func_800C6DB4(0x800 - ((arg0->unkC - 52) << 8), 0x101080);
    }
    if (arg0->unkC == 1) {
        func_800C6DEC(&D_800EF2D0[arg0->unk20], &pan);
        func_800C4784(D_801CD9E4, 0, &pan);
    }
    arg0->unkC++;
    if (arg0->unkC < 61) {
        return 0;
    }
    if (arg0->unkE == D_801CDBEC->anims->unk011) {
        func_800C6DB4(0, 0);
    }
    return 2;
}

static s32 func_801A14B4(D_801CDBFC_Node *arg0) {
    s32 active;

    D_801CEA40 = (arg0->unkC & 1) ? D_801CEA3C + D_801A2068_HALF : D_801CEA3C;
    active = func_800B2B68(&D_801CEA2C);
    arg0->unkC++;
    return (active == 0) * 2;
}
