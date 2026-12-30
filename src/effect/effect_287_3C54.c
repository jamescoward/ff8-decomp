/**
 * @file effect_287_3C54.c
 * @brief Mega Pulse Cannon
 */
#include "common.h"
#include "effect/effect_287_2D2C.h"
#include "effect/effect_287_3C54.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"
#include "effect/lib/fill.h"
#include "psxsdk/libc.h"
#include "psxsdk/inline_c.h"

extern func_800B2A84_List D_801B1794;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ u8 unkC;
    /** 0x0D */ u8 unkD;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR *unk18;
    /** 0x1C */ EffectMesh *unk1C;
    /** 0x20 */ DVECTOR unk20[8];
} func_801A492C_arg0;

s32 func_801A492C(func_801A492C_arg0 *arg0);

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A5780_arg0;

s32 func_801A5780(func_801A5780_arg0 *arg0);

extern u8 D_801B1930[][128];

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ DVECTOR unk8;
    /** 0x0C */ u8 padC[0x2];
    /** 0x0E */ s16 unkE;
} func_801A4100_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ BattleSpriteAnim *unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
} func_801A3E70_arg0;

typedef struct {
    /** 0x0000 */ u8 pad0[0x1A18];
    /** 0x1A18 */ SVECTOR unk1A18[1];
} D_801B1928_Struct;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s32 unk14[111];
} func_801A406C_arg0;

extern func_800B2A84_List D_801B17B4;

extern func_801A5780_arg0 D_801B17C4;

extern u8 D_801B1368[];

extern u8 D_801DFCD4[];

extern D_801B1928_Struct D_801B6AB4;

extern EffectAnimSet *D_801B175C;

extern BattleEffectSlot *D_801B1760;

extern D_801B1928_Struct *D_801B1928;

extern s32 D_801B17E4;

void func_801A3C54(SVECTOR *arg0, VECTOR *arg1) {
    s32 index = arg0->pad;
    EffectJoint *joints = D_801B1760->unk060.mesh->skeleton->joints;
    MATRIX *mtx = &joints[index].mtx;

    gte_SetRotMatrix(mtx);
    gte_SetTransMatrix(mtx);
    gte_ldv0(arg0);
    gte_rt();
    gte_stlvnl(arg1);
}

static void func_801A3CE4(s32 arg0, s32 arg1, SVECTOR *arg2) {
    s32 cosArg0;

    cosArg0 = rcos(arg0);
    arg2->vy = -rsin(arg0);
    arg2->vx = (rsin(arg1) * cosArg0) >> 12;
    arg2->vz = (-rcos(arg1) * cosArg0) >> 12;
}

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287_3C54", func_801A3D6C);

s32 func_801A3E70(func_801A3E70_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unk14, (s16)arg0->unk10, -(arg0->unk10 >> 2));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801B17D8;
    prim->anim = arg0->unkC;
    prim->frame = arg0->unk14.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk14.vx += arg0->unk1C.vx;
    arg0->unk14.vy += arg0->unk1C.vy;
    arg0->unk14.vz += arg0->unk1C.vz;
    arg0->unk14.pad++;
    return arg0->unk14.pad >= arg0->unk1C.pad ? 2 : 0;
}

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287_3C54", func_801A3F50);

s32 func_801A406C(func_801A406C_arg0 *arg0) {
    func_801A2E30_arg2 req;

    effectMatrixSetRotY(0, &req.unk0);
    req.unk0.t[0] = arg0->unkC.vx;
    req.unk0.t[1] = arg0->unkC.vy;
    req.unk0.t[2] = arg0->unkC.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk20 = -0x80;
    req.unk23 = 0;
    req.unk24 = D_801B1928->unk1A18;
    return effectPoseWalk(arg0->unk14, func_801A2E30, (EffectDrawRequest *)&req) == 0 ? 2 : 0;
}

void func_801A4100(func_801A4100_arg0 *arg0, func_801A4100_arg0 *arg1, DVECTOR *arg2, DVECTOR *arg3) {
    s32 dx;
    s32 dy;
    s32 absY;
    s32 absX;
    s32 stepX;
    s32 stepY;
    s32 length;
    s32 push;

    if (arg0->unk0.vz < 0) {
        return;
    }
    if (arg1 != NULL) {
        if (arg1->unk0.vz < 0) {
            return;
        }
        dy = arg1->unk0.vx - arg0->unk0.vx;
        absY = dy < 0 ? -dy : dy;
        if (absY >= 128) {
            absY = 127;
        }
        dx = arg0->unk0.vy - arg1->unk0.vy;
        absX = dx < 0 ? -dx : dx;
        if (absX >= 128) {
            absX = 127;
        }
        length = D_801B1930[absX][absY];
        if (arg2 != NULL) {
            if (length == 0) {
                dx = arg3->vx = arg2->vx;
                dy = arg3->vy = arg2->vy;
            } else {
                stepX = (dx << 12) / length;
                stepY = (dy << 12) / length;
                dx = stepX + arg2->vx;
                dy = stepY + arg2->vy;
                arg3->vx = stepX;
                arg3->vy = stepY;
                if (dx == 0 && dy == 0) {
                    dx = stepX * 2;
                    dy = stepY * 2;
                }
                length = (dx * dx + dy * dy) >> 13;
                length = 0x4000 - length;
                dx = (dx * length) >> 13;
                dy = (dy * length) >> 13;
            }
        } else {
            if (length == 0) {
                arg0->unk0.vz = -1;
                return;
            }
            dx = (dx << 12) / length;
            dy = (dy << 12) / length;
            arg3->vx = dx;
            arg3->vy = dy;
        }
        push = 0x2080 / (arg0->unk0.vz + 0x400);
        dx = (dx * push) >> 12;
        dy = (dy * push) >> 12;
    } else {
        dx = dy = 0;
    }
    arg0->unk8.vx = arg0->unk0.vx + dx;
    arg0->unk0.vx -= dx;
    arg0->unk8.vy = arg0->unk0.vy + dy;
    arg0->unk0.vy -= dy;
}

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287_3C54", func_801A4310);

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287_3C54", func_801A4558);

static s32 func_801A4900(void) {

    D_801B17E4 = (D_801B17E4 * 128 - D_801B17E4 - D_801B17E4 - D_801B17E4 + 14) & 0x7FFF;
    return D_801B17E4;
}

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287_3C54", func_801A492C);

s32 func_801A4FC0(EffectMesh *arg0, SVECTOR *arg1, SVECTOR *arg2, s32 arg3, s32 arg4, s32 arg5) {
    func_801A492C_arg0 *task;
    DVECTOR *point;
    s32 i;

    task = func_800B2A84(&D_801B1794, func_801A492C);
    if (task != NULL) {
        task->unkC = 0;
        task->unkE = arg4;
        task->unkF = arg5;
        task->unkD = arg3;
        task->unk10 = *arg2;
        task->unk18 = arg1;
        task->unk1C = arg0;
        for (point = task->unk20, i = 0; i < 8; i++, point++) {
            point->vx = 0x80;
            point->vy = 0;
        }
    }
    return 1;
}

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287_3C54", func_801A5094);

INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287_3C54", func_801A5780);

func_800B2A84_List *func_801A5AD4(EffectAnimSet *arg0) {
    func_801A5780_arg0 *task;

    func_800BB084(&D_801B6AB4);
    func_800BB084(D_801DFCD4);
    D_801B1928 = &D_801B6AB4;
    D_801B17E4 = rand();
    D_801B175C = arg0;
    D_801B1760 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801B17B4, &D_801B17C4, sizeof(D_801B17C4), 1);
    task = func_800B2A84(&D_801B17B4, func_801A5780);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801B1368);
    return &D_801B17B4;
}
