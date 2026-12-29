/**
 * @file effect_322_341C.c
 * @brief Zan
 */
#include "common.h"
#include "effect/effect_322.h"
#include "effect/effect_322_247C.h"
#include "effect/effect_322_341C.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"
#include "battle/bc_object10.h"
#include "battle/bc_object12.h"
#include "battle/bc_object15.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"
#include "effect/lib/fill.h"
#include "battle/bc_object14.h"
#include "battle/bc_object16.h"

extern s32 D_801A5F44[];

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ MATRIX unk10;
} func_801A3728_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ BattleEffectSlot *unk10;
    /** 0x14 */ SVECTOR unk14[8];
    /** 0x54 */ u8 pad54[0x64 - 0x54];
    /** 0x64 */ SVECTOR unk64;
    /** 0x6C */ SVECTOR unk6C;
    /** 0x74 */ u8 pad74[0x7C - 0x74];
} func_801A3860_arg0; /* 0x7C */

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ BattleEffectSlot *unkC;
    /** 0x010 */ SVECTOR unk10;
    /** 0x018 */ s32 unk18[132];
} func_801A36B8_arg0; /* 0x228 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ SVECTOR unk24;
} func_801A34CC_arg0; /* 0x2C */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ u8 pad16[0x18 - 0x16];
} func_801A341C_arg0; /* 0x18 */

typedef struct {
    /** 0x00000 */ func_801A3860_arg0 unk0[1];
    /** 0x0007C */ func_801A3728_arg0 unk7C[8];
    /** 0x001FC */ func_801A36B8_arg0 unk1FC[1];
    /** 0x00424 */ func_801A34CC_arg0 unk424[32];
    /** 0x009A4 */ func_801A341C_arg0 unk9A4[32];
    /** 0x00CA4 */ u8 unkCA4[0xCEC - 0xCA4]; // a D_801A7918_Struct
    /** 0x00CEC */ u8 unkCEC[2][0xE000];
    /** 0x1CCEC */ u8 unk1CCEC[4];
    /** 0x1CCF0 */ SVECTOR unk1CCF0[1];
} D_801A791C_data;

extern D_801A791C_data D_801A791C;

extern D_801A791C_data *D_801A7914;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A4460_arg0;

extern func_801A4460_arg0 D_801A78F4;

extern func_800B2A84_List D_801A78E4;

extern BattleEffectSlot *D_801A7890;

extern EffectAnimSet *D_801A788C;

extern u8 D_801A7608[];

extern BattleSpriteAnim D_801A479C;
extern BattleSpriteAnim D_801A4878;
extern s32 D_801A49BC[];
extern EffectPoseModel D_801A61B4;
extern u8 D_801A74F4[];
extern func_800B2A84_List D_801A7894;
extern func_800B2A84_List D_801A78A4;
extern func_800B2A84_List D_801A78B4;
extern func_800B2A84_List D_801A78C4;
extern func_800B2A84_List D_801A78D4;
extern SVECTOR D_801A790C;

s32 func_801A3860(func_801A3860_arg0 *arg0);
static s32 func_801A4460(func_801A4460_arg0 *arg0);

static s32 func_801A341C(func_801A341C_arg0 *arg0) {
    BattleSpritePrim *prim;
    void *head; // never used, but the compiled code only matches the original with it

    func_800C96E4(&arg0->unkC, arg0->unk14, -(arg0->unk14 >> 2));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801A4878;
    head = D_801A7908;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    D_801A7908 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801A7908);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.pad++;
    return arg0->unkC.pad > 11 ? 2 : 0;
}

static s32 func_801A34CC(func_801A34CC_arg0 *arg0) {
    SVECTOR pos;
    SVECTOR from;
    SVECTOR to;
    BattleSpritePrim *prim;
    void *head;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    pos.vx = arg0->unkC.vx - arg0->unk24.vx;
    pos.vy = arg0->unkC.vy - arg0->unk24.vy;
    pos.vz = arg0->unkC.vz - arg0->unk24.vz;
    func_800C96E4(&pos, 0x400, -0x100);
    gte_ldv0(&D_801A790C);
    gte_rt();
    gte_stsv(&from);
    func_800C96E4(&arg0->unkC, 0x400, -0x100);
    gte_ldv0(&arg0->unk24);
    gte_rt();
    gte_stsv(&to);
    prim->angle = -ratan2(from.vy - to.vy, to.vx - from.vx);
    prim->anim = &D_801A479C;
    prim->frame = arg0->unkC.pad;
    head = D_801A7908;
    prim->flags = BATTLE_SPRITE_FLAG_ROTATE;
    D_801A7908 = func_800C9E10(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.pad++;
    if (arg0->unkC.pad >= 8) {
        return 2;
    } else {
        arg0->unkC.vx += arg0->unk14.vx;
        arg0->unkC.vy += arg0->unk14.vy;
        arg0->unkC.vz += arg0->unk14.vz;
        arg0->unk14.vx += arg0->unk1C.vx;
        arg0->unk14.vy += arg0->unk1C.vy;
        arg0->unk14.vz += arg0->unk1C.vz;
        return 0;
    }
}

static s32 func_801A36B8(func_801A36B8_arg0 *arg0) {
    func_801A2610_arg2 req;

    req.unk0 = arg0->unk10;
    req.unk8 = -128;
    req.unkC = D_801A7914->unk1CCF0;
    return effectPoseWalk(arg0->unk18, func_801A2610, (EffectDrawRequest *)&req) == 0 ? 2 : 0;
}

static s32 func_801A3728(func_801A3728_arg0 *arg0) {
    MATRIX m;
    BattleEffectPrim *prim;
    s32 level;

    prim = func_800B3698(sizeof(BattleEffectPrim));
    CompMatrix(&D_800F02C8, &arg0->unk10, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->depth = rsin((arg0->unkC << 10) / 8);
    if (arg0->unkE < ONE) {
        prim->depth = ONE - ((arg0->unkE * (ONE - prim->depth)) >> 12);
    }
    prim->unk08.cv.r = prim->unk08.cv.g = 0;
    level = (ONE - prim->depth) >> 4;
    if (level >= 0x100) {
        level = 0xFF;
    }
    prim->flags = 0xF0;
    prim->dispatch = D_801A5F44;
    prim->unk08.cv.b = level;
    prim->depth = prim->depth;
    D_801A7908 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801A7908);
    func_800B36B8(sizeof(BattleEffectPrim));
    arg0->unkC++;
    return arg0->unkC >= 8 ? 2 : 0;
}

#ifdef NON_MATCHING
s32 func_801A3860(func_801A3860_arg0 *arg0) {
    SVECTOR pos;
    SVECTOR start;
    SVECTOR offset;
    VECTOR dir;
    MATRIX mtx;
    VECTOR turn;
    MATRIX world;
    MATRIX view;
    MATRIX unused; // the original's stack frame has room for it
    MATRIX face;
    SVECTOR end;
    SVECTOR before;
    SVECTOR after;
    MATRIX spread;
    VECTOR delta;
    SVECTOR *point;
    SVECTOR *next;
    SVECTOR *side;
    BattleEffectPrim *prim;
    BattleEffectSlot *slot;
    func_801A3728_arg0 *trail;
    func_801A341C_arg0 *dust;
    func_801A36B8_arg0 *model;
    func_801A34CC_arg0 *spark;
    u32 frame;
    s32 segment;
    s32 weight;
    s32 span;
    s32 length;
    s32 angle;
    s32 speed;
    s32 i;

    if (arg0->unkC == 13) {
        func_800B3960(D_801A7890, 0x18, 0x800, &arg0->unk64);
        arg0->unk6C = arg0->unk64;
    }
    frame = arg0->unkC - 14;
    if (frame < 20) {
        if (frame == 0) {
            func_800B3960(D_801A7890, 0x18, 0x800, &start);
            dir.vx = start.vx - arg0->unk14[0].vx;
            dir.vy = 0;
            dir.vz = arg0->unk14[0].vz - start.vz;
            func_800B51F8(&dir, &mtx);
            mtx.t[0] = arg0->unk14[0].vx;
            mtx.t[1] = arg0->unk14[0].vy;
            mtx.t[2] = arg0->unk14[0].vz;
            arg0->unk14[1] = start;
            arg0->unk14[2] = start;
            SetRotMatrix(&mtx);
            SetTransMatrix(&mtx);
            offset.vx = offset.vy = 0;
            offset.vz = -1000;
            gte_ldv0(&offset);
            gte_rt();
            gte_stsv(&arg0->unk14[3]);
            arg0->unk14[3].vy += 300;
            arg0->unk14[4] = arg0->unk14[0];
            offset.vz = 1000;
            gte_ldv0(&offset);
            gte_rt();
            gte_stsv(&arg0->unk14[5]);
            arg0->unk14[5].vy -= 600;
            arg0->unk14[6] = start;
            arg0->unk14[7] = start;
        }
        weight = (frame << 12) / 20 + 0x66;
        weight = (weight * weight) >> 12;
        segment = 0;
    } else {
        frame = arg0->unkC - 34;
        if (frame < 4) {
            weight = (frame << 13) / 4 + 0x200;
            segment = (weight >> 12) + 1;
            weight &= 0xFFF;
        } else {
            frame = arg0->unkC - 38;
            if (frame < 20) {
                segment = 3;
                weight = (frame << 12) / 20 + 0x66;
            }
        }
    }
    frame = arg0->unkC - 14;
    if (frame < 58) {
        point = &arg0->unk14[segment + 2];
        next = point + 1;
        delta.vx = point->vx - next->vx;
        delta.vy = point->vy - next->vy;
        delta.vz = point->vz - next->vz;
        gte_ldlvl(&delta);
        gte_SQR(0);
        gte_stlvnl(&delta);
        span = SquareRoot0(delta.vx + delta.vy + delta.vz);
        point = &arg0->unk14[segment + 1];
        next = point + 1;
        before.vx = next->vx - point->vx;
        before.vy = next->vy - point->vy;
        before.vz = next->vz - point->vz;
        side = &before;
        gte_ldsv(side);
        gte_SQR(0);
        gte_stlvnl(&delta);
        length = SquareRoot0(delta.vx + delta.vy + delta.vz);
        if (length > 0) {
            before.vx = next->vx + before.vx * span / length;
            before.vy = next->vy + before.vy * span / length;
            before.vz = next->vz + before.vz * span / length;
            LoadAverageShort12(next, side, ONE - weight, weight, side);
        } else {
            before = *next;
        }
        point = &arg0->unk14[segment + 3];
        next = point + 1;
        after.vx = point->vx - next->vx;
        after.vy = point->vy - next->vy;
        after.vz = point->vz - next->vz;
        side = &after;
        gte_ldsv(side);
        gte_SQR(0);
        gte_stlvnl(&delta);
        length = SquareRoot0(delta.vx + delta.vy + delta.vz);
        if (length > 0) {
            after.vx = point->vx + after.vx * span / length;
            after.vy = point->vy + after.vy * span / length;
            after.vz = point->vz + after.vz * span / length;
            LoadAverageShort12(point, side, weight, ONE - weight, side);
        } else {
            after = *point;
        }
        LoadAverageShort12(&before, &after, ONE - weight, weight, &pos);
        if (arg0->unk64.vx != pos.vx || arg0->unk64.vz != pos.vz) {
            arg0->unk6C = arg0->unk64;
        }
        arg0->unk64 = pos;
        arg0->unkE += 0x400;
        D_801A7890->unk07C &= ~BATTLE_SLOT_UNK7C_FLAG_UNK02;
        turn.vx = arg0->unk6C.vx - pos.vx;
        turn.vy = 0;
        turn.vz = pos.vz - arg0->unk6C.vz;
        effectMatrixSetRotX(arg0->unkE, &world);
        func_800B51F8(&turn, &face);
        MulMatrix2(&face, &world);
        world.t[0] = pos.vx;
        world.t[1] = pos.vy;
        world.t[2] = pos.vz;
        prim = func_800B3698(sizeof(BattleEffectPrim));
        CompMatrix(&D_800F02C8, &world, &view);
        SetRotMatrix(&view);
        SetTransMatrix(&view);
        prim->flags = 0;
        prim->dispatch = D_801A49BC;
        D_801A7908 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801A7908);
        func_800B36B8(sizeof(BattleEffectPrim));
        trail = func_800B2A84(&D_801A78C4, func_801A3728);
        if (trail != NULL) {
            // The original copies the first eight elements two at a time and leaves the padding alone.
            *(s32 *)&trail->unk10.m[0][0] = *(s32 *)&world.m[0][0];
            *(s32 *)&trail->unk10.m[0][2] = *(s32 *)&world.m[0][2];
            *(s32 *)&trail->unk10.m[1][1] = *(s32 *)&world.m[1][1];
            *(s32 *)&trail->unk10.m[2][0] = *(s32 *)&world.m[2][0];
            trail->unkC = 0;
            trail->unk10.m[2][2] = world.m[2][2];
            trail->unk10.t[0] = world.t[0];
            trail->unk10.t[1] = world.t[1];
            trail->unk10.t[2] = world.t[2];
            if (frame < 16) {
                trail->unkE = frame << 8;
            } else if (frame < 37) {
                trail->unkE = ONE;
            } else {
                trail->unkE = (44 - frame) << 9;
            }
        }
        if (pos.vy > -512) {
            dust = func_800B2A84(&D_801A7894, func_801A341C);
            if (dust != NULL) {
                dust->unkC = pos;
                dust->unkC.vy = 0;
                dust->unkC.pad = 0;
                dust->unk14 = pos.vy * 8 + 0x1800;
            }
            dust = func_800B2A84(&D_801A7894, func_801A341C);
            if (dust != NULL) {
                dust->unkC.vx = (pos.vx + arg0->unk6C.vx) >> 1;
                dust->unkC.vy = 0;
                dust->unkC.vz = (pos.vz + arg0->unk6C.vz) >> 1;
                dust->unkC.pad = 0;
                dust->unk14 = pos.vy * 8 + 0x1800;
            }
        }
        if (arg0->unkC == 36) {
            slot = arg0->unk10;
            model = func_800B2A84(&D_801A78B4, func_801A36B8);
            if (model != NULL) {
                model->unkC = slot;
                func_800C6DEC(slot, &model->unk10);
                effectPoseInit(&D_801A61B4, model->unk18, sizeof(model->unk18));
            }
            func_800B51F8(&turn, &spread);
            pos.pad = 0;
            angle = 0;
            for (i = 0; i < 32; i++) {
                spark = func_800B2A84(&D_801A78A4, func_801A34CC);
                if (spark != NULL) {
                    spark->unkC = pos;
                    speed = (rand() & 0x3F) + 0x40;
                    spark->unk14.vx = rsin(angle) * speed / 4096;
                    spark->unk14.vy = rcos(angle) * speed / 4096;
                    spark->unk14.vz = (rand() & 0x3F) + 0x40;
                    ApplyMatrixSV(&spread, &spark->unk14, &spark->unk14);
                    spark->unk24 = spark->unk14;
                    spark->unk1C.vx = -spark->unk14.vx / 12;
                    spark->unk1C.vy = -spark->unk14.vy / 12;
                    spark->unk1C.vz = -spark->unk14.vz / 12;
                    angle += 0x80;
                }
            }
            func_800BFE1C(D_801A788C->anims->parts);
        }
    }
    if (arg0->unkC == 15) {
        func_800C4764(D_801A74F4, 0, 0x80);
    }
    if (arg0->unkC == 30) {
        func_800B3960(D_801A7890, 0x18, 0x800, &end);
        arg0->unk14[6] = end;
        arg0->unk14[7] = end;
    }
    arg0->unkC++;
    if (arg0->unkC >= 57) {
        D_801A7890->unk07C |= BATTLE_SLOT_UNK7C_FLAG_UNK02;
        return 2;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_322/nonmatchings/effect_322_341C", func_801A3860);
#endif

static s32 func_801A4460(func_801A4460_arg0 *arg0) {
    VECTOR unused; // never used, but the stack frame only matches the original with it
    func_801A3860_arg0 *task;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801A7908 = D_801A7914->unkCEC[0];
    } else {
        arg0->unk10 = 1;
        D_801A7908 = D_801A7914->unkCEC[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A78D4, D_801A7914->unk0, sizeof(func_801A3860_arg0), 1);
            func_800B2A00(&D_801A78C4, D_801A7914->unk7C, sizeof(func_801A3728_arg0), 8);
            func_800B2A00(&D_801A78B4, D_801A7914->unk1FC, sizeof(func_801A36B8_arg0), 1);
            func_800B2A00(&D_801A78A4, D_801A7914->unk424, sizeof(func_801A34CC_arg0), 32);
            func_800B2A00(&D_801A7894, D_801A7914->unk9A4, sizeof(func_801A341C_arg0), 32);
            task = func_800B2A84(&D_801A78D4, func_801A3860);
            if (task != NULL) {
                effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A3860_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
                task->unk10 = &D_800EF2D0[D_801A788C->anims->parts->half[0].unk0];
                func_800C6DEC(task->unk10, task->unk14);
            }
            func_801A0020_322((D_801A7918_Struct *)D_801A7914->unkCA4);
        }
    }
    if (arg0->unkF != 0) {
        func_800B2B68(&D_801A78D4);
        func_800B2B68(&D_801A78C4);
        func_800B2B68(&D_801A78B4);
        func_800B2B68(&D_801A78A4);
        func_800B2B68(&D_801A7894);
    }
    if (arg0->unkC == 59) {
        func_801A0128(360, D_801A7914->unk1CCEC, 0);
    }
    if (arg0->unkF != 0) {
        func_801A0160();
    }
    if (arg0->unkC < 60) {
        arg0->unkC++;
        return 0;
    }
    return func_801A0294(0) != 0 ? 2 : 0;
}

func_800B2A84_List *func_801A46CC(EffectAnimSet *arg0) {
    func_801A4460_arg0 *task;

    func_800BB084(&D_801A791C);
    D_801A7914 = &D_801A791C;
    D_801A788C = arg0;
    D_801A7890 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A78E4, &D_801A78F4, sizeof(D_801A78F4), 1);
    task = func_800B2A84(&D_801A78E4, func_801A4460);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801A7608);
    return &D_801A78E4;
}
