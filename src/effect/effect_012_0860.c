/**
 * @file effect_012_0860.c
 * @brief Blade Shot
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/effect_012.h"
#include "effect/effect_012_0860.h"
#include "effect/lib/fill.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} func_801A0AE4_arg0; /* 0x18 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x2];
    /** 0x10 */ s32 unk10;
    /** 0x14 */ func_801A0AE4_arg0 unk14;
    /** 0x2C */ SVECTOR unk2C;
    /** 0x34 */ SVECTOR unk34;
    /** 0x3C */ SVECTOR unk3C;
    /** 0x44 */ SVECTOR unk44;
    /** 0x4C */ SVECTOR unk4C;
    /** 0x54 */ SVECTOR unk54;
    /** 0x5C */ s16 unk5C;
    /** 0x5E */ s16 unk5E;
    /** 0x60 */ u8 unk60;
    /** 0x61 */ u8 pad61[0x3];
} func_801A1184_arg0; /* 0x64 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x2];
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
} func_801A0EC8_arg0; /* 0x20 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x2];
    /** 0x10 */ BattleSpriteAnim *unk10;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ SVECTOR unk24;
    /** 0x2C */ SVECTOR unk2C;
} func_801A0BC0_arg0; /* 0x34 */

#define D_801CE5B8_COUNT 16

#define D_801CE7B8_COUNT 64

extern void *D_801DF4B8;

extern BattleEffectSlot *D_801DF4BC;

extern BattleEffectSlot *D_801DF4C0;

extern EffectAnimSet *D_801DF4C4;

extern func_800B2A84_List D_801CE518;

extern func_800B2A84_List D_801CE528;

extern func_800B2A84_List D_801CE538;

extern func_801A1184_arg0 D_801CE548;

extern func_801A0EC8_arg0 D_801CE5B8[D_801CE5B8_COUNT];

extern func_801A0BC0_arg0 D_801CE7B8[D_801CE7B8_COUNT];

extern u8 D_801CF4B8[];

extern u8 D_801D74B8[];

extern u8 D_801A2438[];

extern u8 D_801CE438[];

extern u8 D_801CE2A0[];

extern u8 D_801CE3C8[];

extern s32 D_801CDB88[];

extern s32 D_801CCC90[];

extern s32 D_801CD360[];

extern s32 D_801CBAB0[];

extern s32 D_801CC3A0[];

extern func_801A078C_mesh D_801CC080;

extern func_801A078C_mesh D_801CC210;

extern func_801A078C_mesh D_801CC970;

extern func_801A078C_mesh D_801CCB00;

extern SVECTOR D_801A2430;

extern BattleSpriteAnim D_801CB458;

extern BattleSpriteAnim D_801CB570;

extern BattleSpriteAnim D_801CB600;

extern BattleSpriteAnim D_801CB760;

extern BattleSpriteAnim D_801CB8F4;

s32 func_801A1184(func_801A1184_arg0 *arg0);

static void func_801A0860(SVECTOR *arg0, SVECTOR *arg1) {
    s32 scale = rsin(arg0->vy);

    arg1->vz = rcos(arg0->vy);
    arg1->vy = (rsin(arg0->vz) * scale) >> 12;
    arg1->vx = (-rcos(arg0->vz) * scale) >> 12;
}

static void func_801A08EC(SVECTOR *arg0, SVECTOR *arg1, s32 arg2) {
    s32 sin = -rsin(arg2);
    s32 cos = rcos(arg2);

    arg1->vx = (arg0->vx * cos - arg0->vz * sin) >> 12;
    arg1->vz = (arg0->vx * sin + arg0->vz * cos) >> 12;
    arg1->vy = arg0->vy;
}

static void func_801A09A0(s16 arg0, MATRIX *arg1) {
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

static void func_801A0A14(s16 arg0, MATRIX *arg1) {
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

static void func_801A0A88(SVECTOR *arg0, MATRIX *arg1) {
    MATRIX m;

    func_801A0A14(arg0->vx, arg1);
    RotMatrixZ(arg0->vz, arg1);
    func_801A09A0(arg0->vy, &m);
    MulMatrix2(&m, arg1);
}

static void func_801A0AE4(func_801A0AE4_arg0 *arg0, s32 arg1) {
    arg0->unk0 = arg0->unk8;
    arg0->unk8.pad = 0;
    arg0->unk10.pad = ONE / arg1;
}

static void func_801A0B1C(func_801A0AE4_arg0 *arg0) {
    arg0->unk8.pad += arg0->unk10.pad;
    gte_lddp(ONE - arg0->unk8.pad);
    gte_ldsv(&arg0->unk8);
    gte_gpf1();
    gte_lddp(arg0->unk8.pad);
    gte_ldsv(&arg0->unk10);
    gte_gpl1();
    gte_stsv(&arg0->unk0);
}

static s32 func_801A0BC0(func_801A0BC0_arg0 *arg0) {
    BattleSpritePrim *prim = func_800B3698(sizeof(BattleSpritePrim));

    func_800C96E4(&arg0->unk14, arg0->unk1C.pad, -(arg0->unk1C.pad >> 2));
    prim->anim = arg0->unk10;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    D_801DF4B8 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801DF4B8);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC++;
    if (arg0->unkC >= arg0->unk14.pad) {
        return 2;
    }
    arg0->unk1C.vx += arg0->unk24.vx;
    arg0->unk1C.vy += arg0->unk24.vy;
    arg0->unk1C.vz += arg0->unk24.vz;
    arg0->unk14.vx += arg0->unk1C.vx;
    arg0->unk14.vy += arg0->unk1C.vy;
    arg0->unk14.vz += arg0->unk1C.vz;
    return 0;
}

static s32 func_801A0CE0(func_801A0BC0_arg0 *arg0) {
    SVECTOR pos;
    SVECTOR screen0;
    SVECTOR screen1;
    BattleSpritePrim *prim = func_800B3698(sizeof(BattleSpritePrim));

    pos.vx = arg0->unk14.vx - arg0->unk2C.vx;
    pos.vy = arg0->unk14.vy - arg0->unk2C.vy;
    pos.vz = arg0->unk14.vz - arg0->unk2C.vz;
    func_800C96E4(&pos, 0x800, -0x200);
    gte_ldv0(&D_801A2430);
    gte_rt();
    gte_stsv(&screen0);
    func_800C96E4(&arg0->unk14, 0x800, -0x200);
    gte_ldv0(&arg0->unk2C);
    gte_rt();
    gte_stsv(&screen1);
    prim->angle = -ratan2(screen0.vy - screen1.vy, screen1.vx - screen0.vx);
    prim->anim = arg0->unk10;
    prim->frame = arg0->unkC;
    prim->flags = 1;
    D_801DF4B8 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801DF4B8);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC++;
    if (arg0->unkC >= arg0->unk14.pad) {
        return 2;
    }
    arg0->unk1C.vx += arg0->unk24.vx;
    arg0->unk1C.vy += arg0->unk24.vy;
    arg0->unk1C.vz += arg0->unk24.vz;
    arg0->unk14.vx += arg0->unk1C.vx;
    arg0->unk14.vy += arg0->unk1C.vy;
    arg0->unk14.vz += arg0->unk1C.vz;
    return 0;
}

static s32 func_801A0EC8(func_801A0EC8_arg0 *arg0) {
    MATRIX m;
    BattleEffectPrim *prim = func_800B3698(sizeof(BattleEffectPrim));

    func_801A0A88(&arg0->unk18, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->depth = rsin((arg0->unkC << 10) / 8);
    if (arg0->unk10.pad < ONE) {
        prim->depth = ONE - ((arg0->unk10.pad * (ONE - prim->depth)) >> 12);
    }
    prim->flags = 0xC0;
    prim->dispatch = D_801CDB88;
    prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = 0;
    prim->unk08.bytes.bgB = (ONE - prim->depth) >> 5;
    prim->depth = (prim->depth >> 1) + 0x800;
    D_801DF4B8 = func_801A06D0(prim, D_800FA5E8->ot, 2, D_801DF4B8);
    func_800B36B8(sizeof(BattleEffectPrim));
    arg0->unkC++;
    return arg0->unkC > 7 ? 2 : 0;
}

static void func_801A1020(func_801A1184_arg0 *arg0, u32 arg1) {
    MATRIX m;
    BattleEffectPrim *prim;
    s32 scale;

    if (arg1 < 20) {
        scale = (arg1 << 12) / 20;
        prim = func_800B3698(sizeof(BattleEffectPrim));
        func_801A09A0(arg0->unk54.vy, &m);
        m.m[2][0] = (m.m[2][0] * (scale + ONE)) >> 12;
        m.m[2][2] = (m.m[2][2] * (scale + ONE)) >> 12;
        m.t[0] = arg0->unk4C.vx + ((m.m[0][2] * scale) >> 14);
        m.t[1] = D_801DF4C0->unk024;
        m.t[2] = arg0->unk4C.vz + ((m.m[0][0] * scale) >> 14);
        CompMatrix(&D_800F02C8, &m, &m);
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        prim->dispatch = D_801CCC90;
        prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
        prim->depth = rsin(scale >> 2);
        prim->flags = 0xF0;
        D_801DF4B8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801DF4B8);
        func_800B36B8(sizeof(BattleEffectPrim));
    }
}

#ifdef NON_MATCHING
s32 func_801A1184(func_801A1184_arg0 *arg0) {
    MATRIX m0;
    MATRIX m1;
    SVECTOR v0;
    MATRIX m2;
    MATRIX m3;
    SVECTOR v1;
    s32 bladesRunning;
    s32 spritesRunning;
    u32 time;

    if (arg0->unk10 != 0) {
        D_801DF4B8 = D_801CF4B8;
        arg0->unk10 = 0;
    } else {
        D_801DF4B8 = D_801D74B8;
        arg0->unk10 = 1;
    }
    if (arg0->unkC == 5) {
        func_800C4784(D_801CE2A0, 0, &arg0->unk14.unk8);
    }
    time = arg0->unkC;
    if (time < 32) {
        BattleEffectPrim *prim;
        s32 angle;
        s32 scale;
        s32 height;
        s32 x;
        s32 z;
        s16 previous;

        prim = func_800B3698(sizeof(BattleEffectPrim));
        angle = (arg0->unk14.unk8.pad >> 1) - 0x400;
        if (angle < 0) {
            angle = -SquareRoot0(-angle * angle * angle);
        } else {
            angle = SquareRoot0(angle * angle * angle);
        }
        angle = (angle >> 4) + 0x800;
        func_801A0B1C(&arg0->unk14);
        arg0->unk54.vx += 0x294 + ((angle - (u16)arg0->unk2C.pad) << 2);
        arg0->unk2C.pad = angle;
        height = rsin(angle >> 1);
        height = -(height * height) >> 13;
        scale = rsin(angle) >> 2;
        x = (arg0->unk5C * scale) >> 12;
        z = (arg0->unk5E * scale) >> 12;
        arg0->unk34 = arg0->unk2C;
        arg0->unk2C.vx = arg0->unk14.unk0.vx + x;
        arg0->unk2C.vy = arg0->unk14.unk0.vy + height;
        arg0->unk2C.vz = arg0->unk14.unk0.vz + z;
        func_801A0A88(&arg0->unk54, &m0);
        m0.t[0] = arg0->unk2C.vx;
        m0.t[1] = arg0->unk2C.vy;
        m0.t[2] = arg0->unk2C.vz;
        CompMatrix(&D_800F02C8, &m0, &m0);
        SetRotMatrix(&m0);
        SetTransMatrix(&m0);
        prim->dispatch = D_801CD360;
        prim->flags = 0;
        D_801DF4B8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801DF4B8);
        func_800B36B8(sizeof(BattleEffectPrim));
        arg0->unk54.vz -= 0x20;
    } else {
        arg0->unk54.vz = 0;
    }
    time = arg0->unkC - 32;
    if (time < 30) {
        BattleEffectPrim *prim;
        s32 scale;
        s32 angle;
        s32 height;
        s32 x;
        s32 z;

        prim = func_800B3698(sizeof(BattleEffectPrim));
        if (time == 0 && arg0->unk60 == 0) {
            arg0->unk60 = 1;
            arg0->unk44.vx = arg0->unk2C.vx - arg0->unk34.vx + (arg0->unk14.unk10.vx - arg0->unk14.unk8.vx) / 32;
            arg0->unk44.vz = arg0->unk2C.vz - arg0->unk34.vz + (arg0->unk14.unk10.vz - arg0->unk14.unk8.vz) / 32;
            v0 = arg0->unk14.unk8;
            arg0->unk14.unk8 = arg0->unk14.unk10;
            arg0->unk14.unk10 = v0;
            func_801A0AE4(&arg0->unk14, 30);
            arg0->unk5C = -arg0->unk5C;
            arg0->unk5E = -arg0->unk5E;
            arg0->unk44.vx += (arg0->unk14.unk8.vx - arg0->unk14.unk10.vx) / 30;
            arg0->unk44.vx >>= 1;
            arg0->unk44.vz += (arg0->unk14.unk8.vz - arg0->unk14.unk10.vz) / 30;
            arg0->unk44.vz >>= 1;
        }
        func_800B3960(D_801DF4BC, 7, 0, &arg0->unk14.unk10);
        arg0->unk14.unk10.vy -= 600;
        func_801A0B1C(&arg0->unk14);
        arg0->unk3C.vx += arg0->unk44.vx;
        arg0->unk3C.vz += arg0->unk44.vz;
        angle = arg0->unk14.unk8.pad;
        scale = ONE - angle;
        x = (arg0->unk3C.vx * scale) >> 12;
        z = (arg0->unk3C.vz * scale) >> 12;
        arg0->unk54.vx += 0x210;
        height = -rsin(angle >> 1) >> 2;
        arg0->unk34 = arg0->unk2C;
        arg0->unk2C.vx = arg0->unk14.unk0.vx + x;
        arg0->unk2C.vy = arg0->unk14.unk0.vy + height;
        arg0->unk2C.vz = arg0->unk14.unk0.vz + z;
        func_801A0A88(&arg0->unk54, &m1);
        m1.t[0] = arg0->unk2C.vx;
        m1.t[1] = arg0->unk2C.vy;
        m1.t[2] = arg0->unk2C.vz;
        CompMatrix(&D_800F02C8, &m1, &m1);
        SetRotMatrix(&m1);
        SetTransMatrix(&m1);
        prim->dispatch = D_801CD360;
        prim->flags = 0;
        D_801DF4B8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801DF4B8);
        func_800B36B8(sizeof(BattleEffectPrim));
    }
    if (arg0->unkC < 62) {
        D_801DF4BC->unk07C &= ~0x80;
    } else {
        D_801DF4BC->unk07C |= 0x80;
    }
    time = arg0->unkC - 32;
    if (time < 4) {
        BattleSpritePrim *sprite;

        sprite = func_800B3698(sizeof(BattleSpritePrim));
        if (time == 0) {
            func_800B3960(D_801DF4C0, FUNC_800B3960_UNK_F1, 0, &arg0->unk4C);
            func_800BFE1C(D_801DF4C4->anims->parts);
        }
        func_800C96E4(&arg0->unk4C, 0x1000, -0x400);
        sprite->anim = &D_801CB8F4;
        sprite->frame = time;
        sprite->flags = 0;
        D_801DF4B8 = func_800C9E10(sprite, D_800FA5E8->ot, 2, D_801DF4B8);
        func_800B36B8(sizeof(BattleSpritePrim));
    }
    time = arg0->unkC - 32;
    if (time < 5) {
        BattleSpritePrim *sprite;

        sprite = func_800B3698(sizeof(BattleSpritePrim));
        if (time == 0) {
            arg0->unk4C = arg0->unk2C;
        }
        func_800C96E4(&arg0->unk4C, 0x1000, -0x400);
        sprite->anim = &D_801CB570;
        sprite->frame = time;
        sprite->flags = 0;
        D_801DF4B8 = func_800C9E10(sprite, D_800FA5E8->ot, 2, D_801DF4B8);
        func_800B36B8(sizeof(BattleSpritePrim));
    }
    func_801A1020(arg0, arg0->unkC - 32);
    func_801A1020(arg0, arg0->unkC - 34);
    time = arg0->unkC - 32;
    if (time < 20) {
        BattleEffectPrim *prim;
        s32 angle;
        s32 scale;

        scale = (time << 12) / 20;
        prim = func_800B3698(sizeof(BattleEffectPrim));
        angle = scale >> 2;
        prim->dispatch = D_801CBAB0;
        prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
        prim->depth = rsin(angle);
        prim->flags = 0xF0;
        func_801A078C((func_801A078C_mesh **)prim, &D_801CC080, &D_801CC210, rsin(angle));
        func_801A09A0(arg0->unk54.vy + 0x71, &m2);
        m2.t[0] = arg0->unk4C.vx;
        m2.t[1] = arg0->unk4C.vy;
        m2.t[2] = arg0->unk4C.vz;
        CompMatrix(&D_800F02C8, &m2, &m2);
        SetRotMatrix(&m2);
        SetTransMatrix(&m2);
        D_801DF4B8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801DF4B8);
        func_801A09A0(arg0->unk54.vy - 0x71, &m2);
        m2.t[0] = arg0->unk4C.vx;
        m2.t[1] = arg0->unk4C.vy;
        m2.t[2] = arg0->unk4C.vz;
        CompMatrix(&D_800F02C8, &m2, &m2);
        SetRotMatrix(&m2);
        SetTransMatrix(&m2);
        D_801DF4B8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801DF4B8);
        func_800B36B8(sizeof(BattleEffectPrim));
    }
    time = arg0->unkC - 32;
    if (time < 20) {
        BattleEffectPrim *prim;
        s32 angle;
        s32 scale;

        scale = (time << 12) / 20;
        prim = func_800B3698(sizeof(BattleEffectPrim));
        angle = scale >> 2;
        prim->dispatch = D_801CC3A0;
        prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
        prim->depth = rsin(angle);
        prim->flags = 0xF0;
        func_801A078C((func_801A078C_mesh **)prim, &D_801CC970, &D_801CCB00, rsin(angle));
        func_801A09A0(arg0->unk54.vy + 0x11C, &m3);
        m3.t[0] = arg0->unk4C.vx;
        m3.t[1] = arg0->unk4C.vy;
        m3.t[2] = arg0->unk4C.vz;
        CompMatrix(&D_800F02C8, &m3, &m3);
        SetRotMatrix(&m3);
        SetTransMatrix(&m3);
        D_801DF4B8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801DF4B8);
        func_801A09A0(arg0->unk54.vy - 0x11C, &m3);
        m3.t[0] = arg0->unk4C.vx;
        m3.t[1] = arg0->unk4C.vy;
        m3.t[2] = arg0->unk4C.vz;
        CompMatrix(&D_800F02C8, &m3, &m3);
        SetRotMatrix(&m3);
        SetTransMatrix(&m3);
        D_801DF4B8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801DF4B8);
        func_800B36B8(sizeof(BattleEffectPrim));
    }
    time = arg0->unkC - 32;
    if (time < 10) {
        func_801A0BC0_arg0 *task;
        s32 angle;
        s32 spread;
        s32 offset;
        s32 i;

        for (i = 2; i != 0; i--) { // only matches counting down
            task = func_800B2A84(&D_801CE538, func_801A0BC0);
            if (task != NULL) {
                effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A0BC0_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
                angle = arg0->unk54.vy;
                spread = (rand() - 0x4000) >> 6;
                offset = (i & 1) ? spread + 0x400 : spread - 0x400;
                angle += offset;
                task->unk14.vx = arg0->unk4C.vx + (rsin(angle) >> 3);
                task->unk14.vz = arg0->unk4C.vz + (rcos(angle) >> 3);
                task->unk14.vy = D_801DF4C0->unk024 - (rand() >> 8);
                angle = arg0->unk54.vy;
                spread = (rand() - 0x4000) >> 6;
                offset = (i & 1) ? spread + 400 : spread - 400;
                angle += offset;
                task->unk1C.vx = rsin(angle) >> 4;
                task->unk24.vx = -task->unk1C.vx >> 5;
                task->unk1C.vz = rcos(angle) >> 4;
                task->unk24.vz = -task->unk1C.vz >> 5;
                task->unk1C.vy = -rand() >> 10;
                task->unk24.vy = -task->unk1C.vy >> 5;
                task->unk10 = &D_801CB760;
                task->unk14.pad = 15;
                task->unk1C.pad = (rand() >> 4) + 0xC00;
            }
        }
    }
    time = arg0->unkC - 32;
    if (time < 6 && !(time & 1)) {
        func_801A0BC0_arg0 *task;
        s32 i;

        v0.vy = (rand() >> 9) + 480;
        v0.vz = time * 136 + 68;
        for (i = 5; i != 0; i--) { // only matches counting down
            task = func_800B2A84(&D_801CE538, func_801A0BC0);
            if (task != NULL) {
                effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A0BC0_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
                func_801A0860(&v0, &v1);
                func_801A08EC(&v1, &task->unk14, arg0->unk54.vy);
                task->unk1C = task->unk14;
                task->unk14.vx = arg0->unk4C.vx + (task->unk14.vx >> 3);
                task->unk14.vy = arg0->unk4C.vy + (task->unk14.vy >> 3);
                task->unk14.vz = arg0->unk4C.vz + (task->unk14.vz >> 3);
                task->unk1C.vx >>= 5;
                task->unk24.vx = -task->unk1C.vx >> 4;
                task->unk1C.vy >>= 5;
                task->unk24.vy = -task->unk1C.vy >> 4;
                task->unk1C.vz >>= 5;
                task->unk24.vz = -task->unk1C.vz >> 4;
                task->unk10 = &D_801CB600;
                task->unk14.pad = 13;
                task->unk1C.pad = 0x800;
            }
            v0.vz += (rand() >> 9) + 0x313;
        }
    }
    time = arg0->unkC - 32;
    if (time < 6 && !(time & 1)) {
        func_801A0BC0_arg0 *task;
        s32 i;

        v1.vy = (rand() >> 9) + 768;
        v1.vz = time * 136;
        for (i = 5; i != 0; i--) { // only matches counting down
            task = func_800B2A84(&D_801CE538, func_801A0CE0);
            if (task != NULL) {
                effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A0BC0_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
                func_801A0860(&v1, &v0);
                func_801A08EC(&v0, &task->unk14, arg0->unk54.vy);
                task->unk1C = task->unk14;
                task->unk14.vx = arg0->unk4C.vx + (task->unk14.vx >> 3);
                task->unk14.vy = arg0->unk4C.vy + (task->unk14.vy >> 3);
                task->unk14.vz = arg0->unk4C.vz + (task->unk14.vz >> 3);
                task->unk1C.vx >>= 4;
                task->unk24.vx = -task->unk1C.vx >> 4;
                task->unk1C.vy >>= 4;
                task->unk24.vy = -task->unk1C.vy >> 4;
                task->unk1C.vz >>= 4;
                task->unk24.vz = -task->unk1C.vz >> 4;
                task->unk2C = task->unk1C;
                task->unk10 = &D_801CB458;
                task->unk14.pad = 8;
            }
            v1.vz += (rand() >> 9) + 0x313;
        }
    }
    if (arg0->unkC < 62) {
        func_801A0EC8_arg0 *trail;
        s32 i;

        for (i = 2; i != 0; i--) { // only matches counting down
            trail = func_800B2A84(&D_801CE528, func_801A0EC8);
            if (trail != NULL) {
                effectFillWords((s32 *)&trail->unkC, 0, (sizeof(func_801A0EC8_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
                trail->unk10 = arg0->unk2C;
                trail->unk18 = arg0->unk54;
                if (!(i & 1)) {
                    trail->unk18.vx -= 330;
                }
                trail->unk10.pad = arg0->unkC < 8 ? arg0->unkC << 9 : ONE;
            }
        }
    }
    time = arg0->unkC - 60;
    if (time < 5) {
        BattleSpritePrim *sprite;

        sprite = func_800B3698(sizeof(BattleSpritePrim));
        v1.vx = arg0->unk2C.vx;
        v1.vy = arg0->unk2C.vy + 100;
        v1.vz = arg0->unk2C.vz;
        func_800C96E4(&v1, 0x1000, -0x400);
        sprite->anim = &D_801CB8F4;
        sprite->frame = time;
        sprite->flags = 0;
        D_801DF4B8 = func_800C9E10(sprite, D_800FA5E8->ot, 2, D_801DF4B8);
        func_800B36B8(sizeof(BattleSpritePrim));
        if (time == 0) {
            func_800C4784(D_801CE3C8, 0, &v1);
        }
    }
    bladesRunning = func_800B2B68(&D_801CE528);
    spritesRunning = func_800B2B68(&D_801CE538);
    if (arg0->unkC > 64 && bladesRunning == 0 && spritesRunning == 0) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_012/nonmatchings/effect_012_0860", func_801A1184);
#endif

func_800B2A84_List *func_801A2228(EffectAnimSet *arg0) {
    func_801A1184_arg0 *task;
    s32 length;

    D_801DF4C4 = arg0;
    D_801DF4BC = &D_800EF2D0[arg0->slot];
    D_801DF4BC->unk07C &= ~0x80;
    D_801DF4C0 = &D_800EF2D0[arg0->anims->parts->half[0].unk0];
    func_800BB084(D_801A2438);
    func_800B2A00(&D_801CE518, &D_801CE548, sizeof(func_801A1184_arg0), 1);
    task = func_800B2A84(&D_801CE518, func_801A1184);
    effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A1184_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
    func_800B3960(D_801DF4BC, 7, 0, &task->unk14.unk8);
    func_800C6DEC(D_801DF4C0, &task->unk14.unk10);
    task->unk5C = task->unk14.unk10.vx - task->unk14.unk8.vx;
    task->unk5E = task->unk14.unk10.vz - task->unk14.unk8.vz;
    length = SquareRoot0(task->unk5C * task->unk5C + task->unk5E * task->unk5E);
    task->unk5C = (task->unk5C << 12) / length;
    task->unk5E = (task->unk5E << 12) / length;
    task->unk54.vy = ratan2(task->unk5C, task->unk5E);
    task->unk54.vz = 0x400;
    func_801A0AE4(&task->unk14, 32);
    func_800B2A00(&D_801CE528, D_801CE5B8, sizeof(func_801A0EC8_arg0), D_801CE5B8_COUNT);
    func_800B2A00(&D_801CE538, D_801CE7B8, sizeof(func_801A0BC0_arg0), D_801CE7B8_COUNT);
    func_800C3BE0(D_801CE438);
    return &D_801CE518;
}
