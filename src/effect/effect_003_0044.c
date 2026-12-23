/**
 * @file effect_003_0044.c
 * @brief Thunder
 */
#include "common.h"
#include "psxsdk/libgte.h"
#include "psxsdk/libgpu.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_003_0044.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A05D0_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ BattleEffectSlot *unk10;
    /** 0x14 */ SVECTOR unk14;
} func_801A0140_arg0;

#define D_801CA7A8_COUNT 3

extern u8 D_801A08B4[];
extern u8 D_801CA064[];
extern BattleSpriteAnim D_801C90D4;
extern BattleSpriteAnim D_801C9328;
extern BattleSpriteAnim D_801C957C;
extern BattleSpriteAnim D_801C969C;
extern BattleSpriteAnim D_801C97A8;
extern BattleSpriteAnim D_801C98C8;
extern BattleSpriteAnim D_801C9A4C;
extern BattleSpriteAnim D_801C9F04;
extern u8 D_801CA5F4[];
extern func_800B2A84_List D_801CA754;
extern func_800B2A84_List D_801CA764;
extern u32 D_801CA774;
extern EffectAnimSet *D_801CA778;
extern func_801A05D0_arg0 D_801CA788;
extern func_801A0140_arg0 D_801CA7A8[D_801CA7A8_COUNT];
extern void *D_801CA7FC;
extern u8 *D_801CA800;

static void func_801A0044(s16 arg0, MATRIX *arg1);
static POLY_F4 *func_801A00B8(u32 *arg0, POLY_F4 *arg1);
static s32 func_801A0140(func_801A0140_arg0 *arg0);
static s32 func_801A05D0(func_801A05D0_arg0 *arg0);

static void func_801A0044(s16 arg0, MATRIX *arg1) {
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

static POLY_F4 *func_801A00B8(u32 *arg0, POLY_F4 *arg1) {
    arg1->x1 = arg1->x3 = 320;
    arg1->x2 = arg1->x0 = 0;
    arg1->y0 = arg1->y1 = 0;
    arg1->y2 = arg1->y3 = 216;
    *(u32 *)&arg1->r0 = *arg0; // r, g, b and code in one store
    setlen(arg1, 5);
    setcode(arg1, 0x2A); // semi-transparent POLY_F4
    addPrim(&D_800FA5E8->frontOT[3], arg1);
    return arg1 + 1;
}

static s32 func_801A0140(func_801A0140_arg0 *arg0) {
    SVECTOR pos;
    MATRIX m;
    SVECTOR ground;
    BattleSpritePrim *prim;
    s32 count;
    s32 firstFrame;
    s32 frame;
    s32 sharedFrame;

    if (arg0->unkC == 0) {
        D_801CA7FC = func_801A00B8(&D_801CA774, D_801CA7FC);
    }
    count = arg0->unkC;
    if (count > 0) {
        firstFrame = count - 1;
        if (firstFrame == 0) {
            func_800C4784(D_801CA5F4, 0x101, &arg0->unk14);
        }
        prim = func_800B3698(sizeof(BattleSpritePrim));
        if (firstFrame < 7) {
            func_800C96E4(&arg0->unk14, ONE, arg0->unk14.pad);
            prim->anim = &D_801C90D4;
            prim->frame = firstFrame;
            prim->flags = 0;
            D_801CA7FC = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CA7FC);
        }
        frame = count - 3;
        if (frame >= 0 && frame < 7) {
            pos = arg0->unk14;
            pos.vy += 200;
            func_800C96E4(&pos, ONE, arg0->unk14.pad);
            prim->anim = &D_801C9328;
            prim->frame = frame;
            prim->flags = 0;
            D_801CA7FC = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CA7FC);
        }
        sharedFrame = count - 2;
        if (sharedFrame >= 0 && sharedFrame < 9) {
            func_800C96E4(&arg0->unk14, ONE, arg0->unk14.pad);
            prim->anim = &D_801C957C;
            prim->frame = sharedFrame;
            prim->flags = 0;
            D_801CA7FC = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CA7FC);
        }
        frame = count - 4;
        if (frame >= 0 && frame < 9) {
            func_800C96E4(&arg0->unk14, ONE, arg0->unk14.pad);
            prim->anim = &D_801C969C;
            prim->frame = frame;
            prim->flags = 0;
            D_801CA7FC = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CA7FC);
        }
        frame = count - 7;
        if (frame >= 0 && frame < 9) {
            func_800C96E4(&arg0->unk14, ONE, arg0->unk14.pad);
            prim->anim = &D_801C97A8;
            prim->frame = frame;
            prim->flags = 0;
            D_801CA7FC = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CA7FC);
        }
        if (sharedFrame >= 0 && sharedFrame < 9) {
            func_800C96E4(&arg0->unk14, ONE, arg0->unk14.pad);
            prim->anim = &D_801C98C8;
            prim->frame = sharedFrame;
            prim->flags = 0;
            D_801CA7FC = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CA7FC);
        }
        if (sharedFrame >= 0 && sharedFrame < 13) {
            func_801A0044(90, &m);
            ground.vx = arg0->unk14.vx;
            ground.vy = arg0->unk10->unk024;
            ground.vz = arg0->unk14.vz;
            gte_SetRotMatrix(&D_800F02C8);
            gte_ldv0(&ground);
            gte_mvmva(1, 0, 0, 3, 0);
            gte_stlvnl(m.t);
            m.t[0] += D_800F02C8.t[0];
            m.t[1] += D_800F02C8.t[1];
            m.t[2] += D_800F02C8.t[2] + 500;
            SetRotMatrix(&m);
            SetTransMatrix(&m);
            prim->anim = &D_801C9F04;
            prim->frame = sharedFrame;
            prim->flags = 0;
            D_801CA7FC = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CA7FC);
        }
        frame = count - 6;
        if (frame >= 0 && frame < 19) {
            func_800C96E4(&arg0->unk14, ONE, arg0->unk14.pad);
            prim->anim = &D_801C9A4C;
            prim->frame = frame;
            prim->flags = 0;
            D_801CA7FC = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CA7FC);
        }
        func_800B36B8(sizeof(BattleSpritePrim));
    }
    if (arg0->unkC == 5) {
        func_800BFE1C(D_801CA778->anims[arg0->unkE].parts);
    }
    arg0->unkC++;
    return arg0->unkC > 24 ? 2 : 0;
}

static s32 func_801A05D0(func_801A05D0_arg0 *arg0) {
    EffectAnim *anims;
    BattleEffectSlot *slot;
    func_801A0140_arg0 *task;
    s32 running;
    s32 i;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801CA7FC = D_801CA800;
    } else {
        arg0->unk10 = 1;
        D_801CA7FC = D_801CA800 + 0x8000;
    }
    if (arg0->unkC == 1) {
        arg0->unkF = 1;
        anims = D_801CA778->anims;
        if (arg0->unkE <= anims->unk011) {
            slot = &D_800EF2D0[anims[arg0->unkE].parts->half[0].unk0];
            for (i = 0, task = D_801CA7A8; i < D_801CA7A8_COUNT; i++, task++) {
                if ((task->node.unk0 & FUNC_800B2A38_FLAG_1) && task->unk10 == slot && task->unkC < 16) {
                    arg0->unkC = 0;
                    goto run;
                }
            }
            task = func_800B2A84(&D_801CA764, func_801A0140);
            effectFillWords((s32 *)&task->unkC, 0, 4); // clears unkC to unk14 as four words
            task->unkE = arg0->unkE;
            task->unk10 = slot;
            func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &task->unk14);
            task->unk14.pad = -(task->unk10->unk026 + 0x1000) >> 2;
            arg0->unkE++;
        }
    }
run:
    running = func_800B2B68(&D_801CA764);
    if (arg0->unkF != 0 && running == 0) {
        return 2;
    }
    arg0->unkC++;
    if (arg0->unkC >= 5) {
        arg0->unkC = 0;
    }
    return 0;
}

void *func_801A07E0(EffectAnimSet *arg0) {
    func_801A05D0_arg0 *task;

    D_801CA800 = D_801A08B4;
    D_801CA778 = arg0;
    func_800B2A00(&D_801CA754, &D_801CA788, sizeof(D_801CA788), 1);
    task = func_800B2A84(&D_801CA754, func_801A05D0);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800B2A00(&D_801CA764, D_801CA7A8, sizeof(D_801CA7A8[0]), D_801CA7A8_COUNT);
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801CA064);
        func_800BB084(D_801A08B4);
    }
    return &D_801CA754;
}
