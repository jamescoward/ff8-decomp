/**
 * @file effect_112_0D38.c
 * @brief Meteor Barret (Zell's Finisher)
 */
#include "common.h"
#include "effect/effect_112_0D38.h"
#include "battle/bc_object16.h"
#include "psxsdk/inline_c.h"

extern s32 D_801A6F9C[];
extern s16 D_801ECD7C;
extern s16 D_801ECD7E;

// func_801A12AC reads offset 0x18 as a BattleSpriteAnim pointer, while func_801A1360 reads it as an SVECTOR.
typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ BattleSpriteAnim *unk18;
} func_801A12AC_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ BattleSpriteAnim *unk10;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
} func_801A14C4_arg0;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ SVECTOR unk8[1]; // unk4 of them
} func_801A15AC_arg0;

INCLUDE_ASM("asm/ovl/effect_112/nonmatchings/effect_112_0D38", func_801A0D38);

INCLUDE_ASM("asm/ovl/effect_112/nonmatchings/effect_112_0D38", func_801A1130);

static void func_801A1238(s16 arg0, MATRIX *arg1) {
    s16 sin;
    s16 cos;

    sin = rsin(arg0);
    cos = rcos(arg0);
    arg1->m[0][0] = cos;
    arg1->m[0][1] = 0;
    arg1->m[0][2] = sin;
    arg1->m[1][0] = 0;
    arg1->m[1][1] = ONE;
    arg1->m[1][2] = 0;
    arg1->m[2][0] = -sin;
    arg1->m[2][1] = 0;
    arg1->m[2][2] = cos;
}

static s32 func_801A12AC(func_801A12AC_arg0 *arg0) {
    BattleSpritePrim *prim;
    s32 result;

    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = arg0->unk18;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    D_801ECDA8 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801ECDA8);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC++;
    result = arg0->unkC >= arg0->unkE ? 2 : 0;
    return result;
}

static s32 func_801A1360(func_801A1360_arg0 *arg0) {
    MATRIX m;
    BattleEffectPrim *prim = func_800B3698(sizeof(BattleEffectPrim));

    RotMatrix(&arg0->unk20, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->dispatch = D_801A6F9C;
    prim->flags = 0;
    D_801ECDA8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801ECDA8);
    func_800B36B8(sizeof(BattleEffectPrim));
    arg0->unk20.vx += arg0->unk28.vx;
    arg0->unk20.vy += arg0->unk28.vy;
    arg0->unk20.vz += arg0->unk28.vz;
    arg0->unk18.vy += 10;
    arg0->unk10.vx += arg0->unk18.vx;
    arg0->unk10.vy += arg0->unk18.vy;
    arg0->unk10.vz += arg0->unk18.vz;
    if (arg0->unk10.vy > 0) {
        arg0->unk10.vy = 0;
        arg0->unk18.vy = (arg0->unk18.vy >> 2) - arg0->unk18.vy;
    }
    return ++arg0->unkC > 29 ? 2 : 0;
}

static s32 func_801A14C4(func_801A14C4_arg0 *arg0) {
    BattleSpritePrim *prim = func_800B3698(sizeof(BattleSpritePrim));

    func_800C96E4(&arg0->unk14, arg0->unk14.pad, -(arg0->unk1C.pad >> 2));
    prim->anim = arg0->unk10;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    D_801ECDA8 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801ECDA8);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk14.vx += arg0->unk1C.vx;
    arg0->unk14.vy += arg0->unk1C.vy;
    arg0->unk14.vz += arg0->unk1C.vz;
    return ++arg0->unkC >= arg0->unkE ? 2 : 0;
}

static void func_801A15AC(func_801A15AC_arg0 *arg0, SVECTOR *arg1, s16 arg2) {
    SVECTOR *out = arg1;
    SVECTOR *from = arg0->unk8;
    s32 count = arg0->unk4;

    // the match needs the countdown loop and the decrement before out++
    do {
        gte_ldv0(from);
        gte_rt();
        gte_stsv(out);
        out->vz -= (rsin(rsin((((D_801ECD7C - out->vy) << 10) / D_801ECD7E) - 0x400) >> 2) + 0x1000) * arg2 >> 12;
        from++;
        count--;
        out++;
    } while (count != 0);
}

static s32 func_801A1698(func_801A1360_arg0 *arg0) {
    u8 *ptr = D_801ECDAC->unk1E88[0]; // the match needs the pointer computed before the branch
    if (arg0->unkC == 0) {
        func_800B2FF8(ptr, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return arg0->unkE != 0 ? 2 : 0;
}

static void func_801A16F4(BattleEffectSlot *arg0, SVECTOR *arg1) {
    SVECTOR sp10;

    func_800B3960(arg0, 0x15, 0, &sp10);
    func_800B3960(arg0, 0x16, 0, arg1);
    arg1->vx = (arg1->vx + sp10.vx) >> 1;
    arg1->vy = (arg1->vy + sp10.vy) >> 1;
    arg1->vz = (arg1->vz + sp10.vz) >> 1;
}

INCLUDE_ASM("asm/ovl/effect_112/nonmatchings/effect_112_0D38", func_801A1790);

INCLUDE_ASM("asm/ovl/effect_112/nonmatchings/effect_112_0D38", func_801A2EEC);

INCLUDE_ASM("asm/ovl/effect_112/nonmatchings/effect_112_0D38", func_801A3248);
