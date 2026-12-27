/**
 * @file effect_106_152C.c
 * @brief Reflect
 */
#include "common.h"
#include "psxsdk/libgte.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_106_152C.h"

#define FUNC_801A1FC4_FLAG_2 0x2

extern BattleSpritePrim *D_801D3638;

extern BattleSpriteAnim D_801AA444;

static s32 func_801A1FC4(void);

extern DVECTOR D_801AD544[];

extern s32 D_801D3634;

static void func_801A1D94(s32 arg0);

typedef struct func_801A1FC4_node {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ struct func_801A1FC4_node *unk4;
    /** 0x08 */ s32 (*unk8)(struct func_801A1FC4_node *);
} func_801A1FC4_node;

extern func_801A1FC4_node *D_801AD514;
extern func_801A1FC4_node *D_801AD518;

void func_801A152C(BattleEffectSlot *arg0, SVECTOR *arg1) {
    SVECTOR pt1;
    SVECTOR pt2;

    func_800B3960(arg0, 0xF1, 0, &pt1);
    func_800B3960(arg0, 0xF0, 0, &pt2);
    arg1->vx = (pt1.vx + pt2.vx) >> 1;
    arg1->vy = (pt1.vy + pt2.vy) >> 1;
    arg1->vz = (pt1.vz + pt2.vz) >> 1;
}

void func_801A15C8(s16 arg0, MATRIX *arg1, s16 arg2) {
    s32 sine = rsin(arg0) * arg2 >> 12;
    s32 cosine = rcos(arg0) * arg2 >> 12;

    arg1->m[0][0] = cosine;
    arg1->m[0][1] = 0;
    arg1->m[0][2] = sine;
    arg1->m[1][0] = 0;
    arg1->m[1][1] = arg2;
    arg1->m[1][2] = 0;
    arg1->m[2][0] = -sine;
    arg1->m[2][1] = 0;
    arg1->m[2][2] = cosine;
}

static void func_801A1668(s16 arg0, MATRIX *arg1) {
    s16 sin;
    s16 cos;

    sin = rsin(arg0);
    cos = rcos(arg0);
    arg1->m[0][0] = ONE;
    arg1->m[0][1] = 0;
    arg1->m[0][2] = 0;
    arg1->m[1][0] = 0;
    arg1->m[1][1] = cos;
    arg1->m[1][2] = -sin;
    arg1->m[2][0] = 0;
    arg1->m[2][1] = sin;
    arg1->m[2][2] = cos;
}

static void func_801A16DC(s16 arg0, MATRIX *arg1) {
    s16 sin;
    s16 cos;

    sin = rsin(arg0);
    cos = rcos(arg0);
    arg1->m[0][0] = cos;
    arg1->m[0][1] = -sin;
    arg1->m[0][2] = 0;
    arg1->m[1][0] = sin;
    arg1->m[1][1] = cos;
    arg1->m[1][2] = 0;
    arg1->m[2][0] = 0;
    arg1->m[2][1] = 0;
    arg1->m[2][2] = ONE;
}

INCLUDE_ASM("asm/ovl/effect_106/nonmatchings/effect_106_152C", func_801A1750);

INCLUDE_ASM("asm/ovl/effect_106/nonmatchings/effect_106_152C", func_801A1908);

void func_801A1D14(SVECTOR *arg0, SVECTOR *arg1, s32 arg2) {
    DVECTOR *turn = &D_801AD544[arg2 & 0xFFF];
    s32 cosine = turn->vy;
    s32 sine = -turn->vx;

    arg1->vx = (arg0->vx * cosine - arg0->vy * sine) >> 12;
    arg1->vy = (arg0->vx * sine + arg0->vy * cosine) >> 12;
    arg1->vz = arg0->vz;
}

static void func_801A1D94(s32 arg0) {
    D_801D3634 = arg0;
}

static s32 func_801A1DA0(void) {

    D_801D3634 = (D_801D3634 * 128 - D_801D3634 - D_801D3634 - D_801D3634 + 14) & 0x7FFF;
    return D_801D3634;
}

INCLUDE_ASM("asm/ovl/effect_106/nonmatchings/effect_106_152C", func_801A1DCC);

static s32 func_801A1FC4(void) {
    func_801A1FC4_node *node = D_801AD514;
    func_801A1FC4_node *last = NULL;
    s32 count = 0;

    while (node != NULL) {
        if (node->unk8(node) & FUNC_801A1FC4_FLAG_2) {
            node->unk0 = 0;
            if (last != NULL) {
                last->unk4 = node->unk4;
            } else {
                D_801AD514 = node->unk4;
            }
        } else {
            last = node;
            count++;
        }
        node = node->unk4;
    }
    D_801AD518 = last;
    return count;
}

s32 func_801A2074(void) {
    BattleSpritePrim *work;
    s32 count;

    work = func_800B3698(sizeof(BattleSpritePrim));
    work->anim = &D_801AA444;
    work->mtx.m[0][1] = work->mtx.m[0][2] = work->mtx.m[1][0] = work->mtx.m[1][2] = work->mtx.m[2][0] = work->mtx.m[2][1] = 0;
    work->corners[0].vz = work->corners[1].vz = work->corners[2].vz = work->corners[3].vz = 0;
    D_801D3638 = work;
    work->clutRow[0] = D_801AA444.clutRow[0];
    work->clutRow[1] = D_801AA444.clutRow[1];
    work->clutRow[2] = D_801AA444.clutRow[2];
    work->clutRow[3] = D_801AA444.clutRow[3];
    count = func_801A1FC4();
    func_800B36B8(sizeof(BattleSpritePrim));
    return count;
}

INCLUDE_ASM("asm/ovl/effect_106/nonmatchings/effect_106_152C", func_801A2114);

INCLUDE_ASM("asm/ovl/effect_106/nonmatchings/effect_106_152C", func_801A2334);

INCLUDE_ASM("asm/ovl/effect_106/nonmatchings/effect_106_152C", func_801A27B0);

INCLUDE_ASM("asm/ovl/effect_106/nonmatchings/effect_106_152C", func_801A2A80);
