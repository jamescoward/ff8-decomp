/**
 * @file effect_049_4F74.c
 * @brief Resonance
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object16.h"
#include "effect.h"
#include "effect/lib/common.h"
#include "effect/lib/rotz.h"

typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ u8 pad24[0x26 - 0x24];
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 pad28[0x30 - 0x28];
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ CVECTOR unk40;
    /** 0x44 */ SVECTOR unk44;
    /** 0x4C */ s32 *unk4C;
    /** 0x50 */ s16 unk50;
} func_801A4F74_arg0;

void func_801A4F74(func_801A4F74_arg0 *arg0) {
    MATRIX mtx;
    BattleEffectPrim *prim;

    if (arg0->flags & EFFECT_FLAG_DONE) {
        return;
    }
    effectMatrixIdentity(&mtx);
    effectMatrixRotX(&mtx, arg0->unk44.vx);
    effectMatrixRotZ(&mtx, arg0->unk44.vz);
    effectMatrixRotY(&mtx, arg0->unk44.vy);
    mtx.t[0] = arg0->unk1C.vx;
    mtx.t[1] = arg0->unk1C.vy;
    mtx.t[2] = arg0->unk1C.vz;
    ScaleMatrix(&mtx, &arg0->unk30);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = arg0->unk4C;
    prim->unk08.cv = arg0->unk40;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    prim->depth = arg0->unk50;
    prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
}

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_4F74", func_801A5094);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_4F74", func_801A56F8);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_4F74", func_801A5960);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_4F74", func_801A5BAC);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_4F74", func_801A5E04);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_4F74", func_801A608C);
