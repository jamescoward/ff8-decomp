/**
 * @file effect_066.c
 * @brief Griever + Ultimecia Death
 */
#include "common.h"
#include "psxsdk/libgte.h"
#include "psxsdk/inline_c.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"
#include "effect.h"
#include "effect/gte_func_801ABBD8.h"
#include "psxsdk/libcd.h"
#include "battle/bc_object14.h"

extern u8 *D_801B45D4;

extern s16 D_801B6272[];

extern SVECTOR D_801B45DC;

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
} func_801A7974_sprite;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s16 *unk14;
    /** 0x18 */ MATRIX *unk18;
    /** 0x1C */ BattleEffectSlot *unk1C;
} func_801A43EC_arg0;

s32 func_801A43EC(func_801A43EC_arg0 *arg0);

extern s32 D_801B6378;

extern func_800B2A84_List D_801B45C4;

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
} D_801B45C4_Node;

s32 func_801AB3F4(D_801B45C4_Node *arg0);

s32 func_801A7BC8(D_801B45C4_Node *arg0);

static s32 func_801A7974(D_801B45C4_Node *arg0);

#define GRIEVER_DETACH_ORDER_RANGE 320
#define GRIEVER_DETACH_HEIGHT -6000

typedef struct {
    /* 0x00 */ EffectMeshTri *triangles;
    /* 0x04 */ SVECTOR *vertices;
    /* 0x08 */ u16 triangleCount;
    /* 0x0A */ u16 quadCount;
    /* 0x0C */ u8 pad00C[0x2C - 0x0C];
    /* 0x2C */ u16 *faceState;
    /* 0x30 */ u8 pad030[0x58 - 0x30];
    /* 0x58 */ SVECTOR faceVertices[4];
} GrieverMesh;

#define D_801B3574_COUNT 800
#define D_801B3574_UNK0_FLAG_1 0x1

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801B3574_Struct;

typedef struct {
    /** 0x00 */ u8 pad00[0x0C - 0x00];
    /** 0x0C */ s16 unkC;
} func_801ABBD8_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0x08 - 0x00];
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ u8 pad28[0x48 - 0x28];
} func_801ABBD8_work;

extern BattleSpriteAnim D_801ACE1C;
extern D_801B3574_Struct *D_801B3574;

static void func_801A6EAC(GrieverMesh *mesh);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A017C);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A0688);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A0C8C);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A131C);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A1B3C);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A1DD4);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A20AC);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A23DC);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A2770);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A2B60);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A2FBC);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A350C);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A3A1C);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A402C);

static s32 func_801A4270(s16 **arg0) {
    s32 value;

    value = *(*arg0)++;
    if (value < 0) {
        value = D_801B6272[-value];
    }
    return value;
}

void func_801A42A4(s16 **arg0, SVECTOR *arg1) {
    arg1->vx = *(*arg0)++ * D_801B6378;
    arg1->vy = *(*arg0)++;
    arg1->vz = *(*arg0)++;
}

s32 func_801A42F4(s32 arg0, s32 arg1) {
    s32 start;
    s32 count;
    s32 i;

    start = arg0;
    if (arg1 > 0) {
        count = arg1 >> 8;
        for (i = 0; i < count; i++) {
            arg0 = rsin(arg0 / 4);
        }
    } else if (arg1 < 0) {
        arg1 = -arg1;
        count = arg1 >> 8;
        arg0 = ONE - arg0;
        for (i = 0; i < count; i++) {
            arg0 = rsin(arg0 / 4);
        }
        arg0 = ONE - arg0;
    } else {
        return arg0;
    }
    count = (arg1 & 0xFF) + 1;
    arg0 *= count;
    return (arg0 + start * (256 - count)) >> 8;
}

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A43EC);

void func_801A52CC(s16 *arg0, MATRIX *arg1, BattleEffectSlot *arg2) {
    func_801A43EC_arg0 *task;

    task = func_800B2A84(&D_801B45C4, func_801A43EC);
    task->unkC = 0;
    task->unkE = 0;
    task->unk14 = arg0;
    task->unk18 = arg1;
    task->unk1C = arg2;
    D_801B6378 = 1;
}

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A533C);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A56E0);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A5B24);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A5CB8);

/** @brief Initializes the height-based order in which mesh faces detach. */
static void func_801A6EAC(GrieverMesh *mesh) {
    u16 *faceState = mesh->faceState;
    EffectMeshTri *triangles = mesh->triangles;
    SVECTOR *vertices = mesh->vertices;
    EffectMeshQuad *quads;
    s32 i;

    for (i = 0; i < mesh->triangleCount; i++, triangles++) {
        mesh->faceVertices[1] = vertices[triangles->idx1 & EFFECT_MESH_INDEX_MASK];
        *faceState++ |= GRIEVER_DETACH_ORDER_RANGE -
            mesh->faceVertices[1].vy * GRIEVER_DETACH_ORDER_RANGE / GRIEVER_DETACH_HEIGHT;
    }

    /* The quad records immediately follow the triangle records in the mesh stream. */
    quads = (EffectMeshQuad *)triangles;
    for (i = 0; i < mesh->quadCount; i++, quads++) {
        mesh->faceVertices[1] = vertices[quads->idx1 & EFFECT_MESH_INDEX_MASK];
        *faceState++ |= GRIEVER_DETACH_ORDER_RANGE -
            mesh->faceVertices[1].vy * GRIEVER_DETACH_ORDER_RANGE / GRIEVER_DETACH_HEIGHT;
    }
    mesh->faceState = faceState;
}

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A7008);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A729C);

static void func_801A7370(s32 (*arg0)(D_801B45C4_Node *)) {
    D_801B45C4_Node *task;

    task = func_800B2A84(&D_801B45C4, arg0);
    task->unkC = 0;
    task->unkE = 0;
}

static void func_801A739C(MATRIX *arg0) {
    // The first eight elements are cleared as four packed words.
    *(s32 *)&arg0->m[0][0] = *(s32 *)&arg0->m[0][2] = *(s32 *)&arg0->m[1][1] = *(s32 *)&arg0->m[2][0] = 0;
    arg0->m[0][0] = arg0->m[1][1] = arg0->m[2][2] = ONE;
}

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A73C0);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A74F8);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A7568);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A78D4);

static s32 func_801A7974(D_801B45C4_Node *arg0) {
    DR_MOVE *move;
    DR_TPAGE *prim;
    func_801A7974_sprite *sprite;
    s32 i;
    s32 j;

    move = (DR_MOVE *)D_800FA5F0;
    SetDrawMove(move, &D_800FA5C0[D_800E3F78].disp, 576, 256);
    AddPrim(D_800FA5E8->ot, move);
    move++;
    D_800FA5F0 = (s32)move;
    if (arg0->unkC > 0) {
        prim = (DR_TPAGE *)move;
        prim->tag = 0x01000000;
        prim->code[0] = _get_mode(0, 1, 0x20);
        addPrim(D_800FA5E8->ot, prim);
        sprite = (func_801A7974_sprite *)(prim + 1);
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
            sprite = (func_801A7974_sprite *)(prim + 1);
        }
        D_800FA5F0 = (s32)sprite;
    }
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        return (arg0->unkC >= arg0->unkE) * 2;
    }
    return 0;
}

s32 func_801A7BC8(D_801B45C4_Node *arg0) {
    DR_TPAGE *prim;
    func_801A7974_sprite *sprite;
    s32 i;
    s32 j;
    s32 base;
    DISPENV *disp;

    if (arg0->unkC > 0) {
        prim = (DR_TPAGE *)D_800FA5F0;
        prim->tag = 0x01000000;
        prim->code[0] = _get_mode(0, 1, 0x20);
        addPrim(D_800FA5E8->ot, prim);
        sprite = (func_801A7974_sprite *)(prim + 1);
        disp = &D_800FA5C0[D_800E3F78 ^ 1];
        base = GetTPage(2, 0, disp->disp.x, disp->disp.y);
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
            j = base + i / 2;
            prim = (DR_TPAGE *)sprite;
            prim->tag = 0x01000000;
            prim->code[0] = _get_mode(0, 1, j);
            addPrim(D_800FA5E8->ot, prim);
            sprite = (func_801A7974_sprite *)(prim + 1);
        }
        D_800FA5F0 = (s32)sprite;
    }
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        return (arg0->unkC >= arg0->unkE) * 2;
    }
    return 0;
}

void func_801A7E04(s32 arg0, s16 arg1) {
    D_801B45C4_Node *task;

    if (arg0 != 0) {
        task = func_800B2A84(&D_801B45C4, func_801A7BC8);
    } else {
        task = func_800B2A84(&D_801B45C4, func_801A7974);
    }
    task->unkC = 0;
    task->unkE = arg1;
}

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A7E60);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A8480);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A85F8);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A8AA4);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A905C);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A9574);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A9904);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A9A08);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A9AB4);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A9F5C);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801AA0D4);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801AA16C);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801AA39C);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801AA5B8);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801AA778);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801AA828);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801AAD08);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801AB164);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801AB228);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801AB38C);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801AB3F4);

void func_801AB540(void) {
    D_801B45C4_Node *task;

    task = func_800B2A84(&D_801B45C4, func_801AB3F4);
    task->unkC = 0;
    task->unk10 = D_801B45DC;
    task->unk1C = task->unk1E = 0x1D5;
}

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801AB5A0);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801ABB60);

s32 func_801ABBD8(func_801ABBD8_arg0 *arg0) {
    D_801B3574_Struct *entry = D_801B3574;
    func_801ABBD8_work *work = func_800B3698(sizeof(func_801ABBD8_work));
    BattleSpritePrim *prim = func_800B3698(sizeof(BattleSpritePrim));
    s32 i;

    prim->anim = &D_801ACE1C;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    work->unk8 = D_800F02C8;
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    for (i = 0; i < D_801B3574_COUNT; i++) {
        if (entry[i].unk0 & D_801B3574_UNK0_FLAG_1) {
            gte_ldv0(&entry[i].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(entry[i].unk6);
            prim->frame = entry[i].unk4;
            gte_mvlvtr();
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)prim->nextOffset < 0) {
                    entry[i].unk0 = 0;
                } else {
                    entry[i].unk4++;
                    entry[i].unk8.vy += entry[i].unk10.vy;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801ABBD8_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC > 151) {
        return 2;
    }
    return 0;
}

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801ABE0C);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801ABE6C);

static s32 func_801ABFF4(D_801B45C4_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801B45D4, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801AC04C);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801AC818);
