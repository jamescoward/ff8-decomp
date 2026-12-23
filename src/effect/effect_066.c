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

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A4270);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A42A4);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A42F4);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A43EC);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A52CC);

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

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A7370);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A739C);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A73C0);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A74F8);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A7568);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A78D4);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A7974);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A7BC8);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A7E04);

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

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801AB540);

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

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801ABFF4);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801AC04C);

INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801AC818);
