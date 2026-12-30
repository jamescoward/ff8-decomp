/**
 * @file effect_320_6408.c
 * @brief Dark Flare
 */
#include "common.h"
#include "effect/effect_320_6408.h"
#include "effect/lib/fill.h"
#include "psxsdk/inline_c.h"

typedef struct {
    /** 0x0000 */ u8 unk0[64][0x20];
    /** 0x0800 */ u8 unk800[0x4E8];
    /** 0x0CE8 */ u8 unkCE8[0x1A2C - 0xCE8];
    /** 0x1A2C */ u8 unk1A2C[2][0x10000];
} D_801B13BC_data;

extern D_801B13BC_data D_801B13BC;

extern D_801B13BC_data *D_801B13B8;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A6E24_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[2];
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
} func_801A6698_arg0;

extern func_801A6E24_arg0 D_801B1394;

extern func_800B2A84_List D_801B1384;

extern BattleEffectSlot *D_801B1360;

extern EffectAnimSet *D_801B135C;

extern u8 D_801A7358[];

extern POLY_F4 *D_801B1358;

extern BattleSpriteAnim D_801A752C;

s32 func_801A6E24(func_801A6E24_arg0 *arg0);

static s32 func_801A6698(func_801A6698_arg0 *arg0);

void func_801A6408(s32 arg0) {
    POLY_F4 *prim = D_801B1358;

    D_801B1358 = prim + 1;
    prim->x1 = prim->x3 = 320;
    prim->x2 = prim->x0 = 0;
    prim->y0 = prim->y1 = 0;
    prim->y2 = prim->y3 = 216;
    *(u32 *)&prim->r0 = arg0; // the match needs one store for the colour and code bytes
    setPolyF4(prim);
    setSemiTrans(prim, 1);
    addPrim(&D_800FA5E8->frontOT[3], prim);
}

INCLUDE_ASM("asm/ovl/effect_320/nonmatchings/effect_320_6408", func_801A6498);

void func_801A65C4(SVECTOR *arg0, SVECTOR *arg1) {
    MATRIX m;
    s32 index = arg0->pad;
    EffectJoint *joints = D_801B1360->unk060.mesh->skeleton->joints;

    CompMatrix(&D_801B1360->mtx, &joints[index].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stsv(arg1);
}

static s32 func_801A6698(func_801A6698_arg0 *arg0) {
    BattleSpritePrim *prim;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -0x100);
    prim->anim = &D_801A752C;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    D_801B1358 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801B1358);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC++;
    if (arg0->unkC >= 16) {
        return 2;
    }
    arg0->unk10.vx += arg0->unk18.vx;
    arg0->unk10.vy += arg0->unk18.vy;
    arg0->unk10.vz += arg0->unk18.vz;
    arg0->unk18.vy -= 2;
    return 0;
}

INCLUDE_ASM("asm/ovl/effect_320/nonmatchings/effect_320_6408", func_801A678C);

INCLUDE_ASM("asm/ovl/effect_320/nonmatchings/effect_320_6408", func_801A6E24);

func_800B2A84_List *func_801A70A4(EffectAnimSet *arg0) {
    func_801A6E24_arg0 *task;

    func_800BB084(&D_801B13BC);
    D_801B13B8 = &D_801B13BC;
    D_801B135C = arg0;
    D_801B1360 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801B1384, &D_801B1394, sizeof(D_801B1394), 1);
    task = func_800B2A84(&D_801B1384, func_801A6E24);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801A7358);
    return &D_801B1384;
}
