/**
 * @file effect_283_3AAC.c
 * @brief Magic Summon
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "effect/effect_283_2990.h"
#include "effect/effect_283_3AAC.h"
#include "effect/gte_func_801A459C.h"
#include "effect/lib/emit_common.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libgpu.h"

#define FUNC_801A42E4_FLAG_1 0x1
#define FUNC_801A42E4_FLAG_2 0x2
#define FUNC_801A42E4_FLAG_4 0x4
#define FUNC_801A42E4_FLAG_8 0x8
#define FUNC_801A42E4_FLAG_10 0x10

// A projected vertex: its screen position, its depth and which screen edges it is outside of.
typedef struct {
    /** 0x00 */ DVECTOR unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u8 unk6[2];
} func_801A42E4_vertex;

typedef struct {
    /** 0x00 */ void *unk0;
    /** 0x04 */ func_801A42E4_vertex *unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ CVECTOR unk14;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ func_801A42E4_vertex unk1C[4];
    /** 0x3C */ s32 unk3C;
    /** 0x40 */ u8 pad40[0x4];
    /** 0x44 */ s32 unk44;
    /** 0x48 */ u8 pad48[0x4];
    /** 0x4C */ u16 *unk4C;
    /** 0x50 */ s16 unk50;
    /** 0x52 */ s16 unk52;
    /** 0x54 */ s16 unk54;
    /** 0x56 */ s16 unk56;
} func_801A4120_arg1;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_801A4120_arg1 unk20;
    /** 0x78 */ s32 unk78;
} func_801A4574_work;

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ s16 unkE;
    /** 0x010 */ s32 unk10;
    /** 0x014 */ CVECTOR unk14;
    /** 0x018 */ SVECTOR unk18;
    /** 0x020 */ SVECTOR unk20;
    /** 0x028 */ BattleEffectSlot *unk28;
    /** 0x02C */ s32 unk2C[(0x4E8 - 0x2C) / 4];
    /** 0x4E8 */ s32 unk4E8[(0x648 - 0x4E8) / 4];
} func_801A4780_arg0; /* 0x648 */

#define D_801AEA50_UNK0_COUNT 1

typedef struct {
    /** 0x0000 */ func_801A4780_arg0 unk0[D_801AEA50_UNK0_COUNT];
    /** 0x0648 */ u8 unk648[2][0x10000];
} D_801AEA50_data;

extern D_801AEA50_data D_801AEA50;

extern D_801AEA50_data *D_801A962C;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A4B28_arg0;

extern func_801A4B28_arg0 D_801A95F4;

extern func_800B2A84_List D_801A95E4;

extern BattleEffectSlot *D_801A95D0;

extern EffectAnimSet *D_801A95CC;

extern u8 D_801A4DE8[];

extern u16 D_801A9650[][128];

extern u8 D_801AAA50[][128];

extern u8 D_801A94B0[];

extern CVECTOR D_801A960C[8];

extern EffectPoseModel D_801A4FA0;

extern EffectPoseModel D_801A8840;

extern func_800B2A84_List D_801A95D4;

void *func_801A3AAC(func_801A4120_arg1 *arg0, u32 *arg1, s32 arg2, void *arg3);

void func_801A42E4(s16 **arg0, func_801A42E4_vertex **arg1, func_801A4120_arg1 *arg2);

s32 func_801A4B28(func_801A4B28_arg0 *arg0);

#ifdef NON_MATCHING
void *func_801A3AAC(func_801A4120_arg1 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectMeshTri *tri = arg0->unk0;
    EffectMeshQuad *quad;
    POLY_FT3 *ft3 = arg3;
    POLY_FT4 *ft4;
    POLY_F3 *f3;
    POLY_F4 *f4;
    DR_TPAGE *tpage;
    u32 *ot;
    func_801A42E4_vertex *verts = arg0->unk4;

    while (--arg0->unk8 != 0xFFFF) {
        arg0->unk1C[0] = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[1] = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[2] = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
        if ((arg0->unk1C[0].unk6[0] | arg0->unk1C[1].unk6[0] | arg0->unk1C[2].unk6[0]) < 0x10 && !(arg0->unk1C[0].unk6[0] & arg0->unk1C[1].unk6[0] & arg0->unk1C[2].unk6[0])) {
            gte_ldsxy3(*(s32 *)&arg0->unk1C[0].unk0, *(s32 *)&arg0->unk1C[1].unk0, *(s32 *)&arg0->unk1C[2].unk0);
            gte_nclip();
            gte_stopz(&arg0->unk3C);
            if (arg0->unk3C >= 0) {
                u32 code;

                gte_ldsz3(arg0->unk1C[0].unk4, arg0->unk1C[1].unk4, arg0->unk1C[2].unk4);
                gte_avsz3();
                ft3->tag = EFFECT_PRIM_TAG(POLY_FT3);
                // The match needs the code in a local first.
                code = ((tri->tpage & EFFECT_MESH_TPAGE_ABE) << 16) | EFFECT_PRIM_CODE(0x24);
                *(u32 *)&ft3->r0 = *(u32 *)&arg0->unk14 | code;
                *(u32 *)&ft3->x0 = *(u32 *)&arg0->unk1C[0].unk0;
                *(u32 *)&ft3->x1 = *(u32 *)&arg0->unk1C[1].unk0;
                *(u32 *)&ft3->x2 = *(u32 *)&arg0->unk1C[2].unk0;
                *(u32 *)&ft3->u0 = tri->uv0;
                *(u32 *)&ft3->u1 = *(u32 *)&tri->uv1;
                *(u16 *)&ft3->u2 = tri->uv2;
                ft3->tpage &= ~EFFECT_MESH_TPAGE_ABE;
                gte_stotz(&arg0->unk44);
                ot = &arg1[arg0->unk44 >> arg2];
                addPrim(ot, ft3);
                ft3++;
                f3 = (POLY_F3 *)ft3;
                *(u32 *)&f3->tag = EFFECT_PRIM_TAG(POLY_F3);
                *(u32 *)&f3->r0 = *(u32 *)&arg0->unk14 | EFFECT_PRIM_CODE(0x22);
                *(u32 *)&f3->x0 = *(u32 *)&arg0->unk1C[0].unk0;
                *(u32 *)&f3->x1 = *(u32 *)&arg0->unk1C[1].unk0;
                *(u32 *)&f3->x2 = *(u32 *)&arg0->unk1C[2].unk0;
                addPrim(ot, f3);
                tpage = (DR_TPAGE *)(f3 + 1);
                setDrawTPage(tpage, 0, 1, getTPage(0, 2, 0, 0));
                addPrim(ot, tpage);
                ft3 = (POLY_FT3 *)(tpage + 1);
            }
        }
        tri++;
    }
    quad = (EffectMeshQuad *)tri;
    ft4 = (POLY_FT4 *)ft3;
    while (--arg0->unkA != 0xFFFF) {
        arg0->unk1C[0] = verts[quad->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[1] = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[2] = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[3] = verts[quad->idx3 & EFFECT_MESH_INDEX_MASK];
        if ((arg0->unk1C[0].unk6[0] | arg0->unk1C[1].unk6[0] | arg0->unk1C[2].unk6[0] | arg0->unk1C[3].unk6[0]) < 0x10 && !(arg0->unk1C[0].unk6[0] & arg0->unk1C[1].unk6[0] & arg0->unk1C[2].unk6[0] & arg0->unk1C[3].unk6[0])) {
            gte_ldsxy3(*(s32 *)&arg0->unk1C[0].unk0, *(s32 *)&arg0->unk1C[1].unk0, *(s32 *)&arg0->unk1C[2].unk0);
            gte_nclip();
            gte_stopz(&arg0->unk3C);
            if (arg0->unk3C >= 0) {
                u32 code;

                gte_ldsz4(arg0->unk1C[0].unk4, arg0->unk1C[1].unk4, arg0->unk1C[2].unk4, arg0->unk1C[3].unk4);
                gte_avsz4();
                ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
                code = ((quad->tpage & EFFECT_MESH_TPAGE_ABE) << 16) | EFFECT_PRIM_CODE(0x2C);
                *(u32 *)&ft4->r0 = *(u32 *)&arg0->unk14 | code;
                *(u32 *)&ft4->x0 = *(u32 *)&arg0->unk1C[0].unk0;
                *(u32 *)&ft4->x1 = *(u32 *)&arg0->unk1C[1].unk0;
                *(u32 *)&ft4->x2 = *(u32 *)&arg0->unk1C[2].unk0;
                *(u32 *)&ft4->x3 = *(u32 *)&arg0->unk1C[3].unk0;
                *(u32 *)&ft4->u0 = quad->uv0;
                *(u32 *)&ft4->u1 = *(u32 *)&quad->uv1;
                *(u16 *)&ft4->u2 = quad->uv2;
                *(u16 *)&ft4->u3 = quad->uv3;
                ft4->tpage &= ~EFFECT_MESH_TPAGE_ABE;
                gte_stotz(&arg0->unk44);
                ot = &arg1[arg0->unk44 >> arg2];
                addPrim(ot, ft4);
                ft4++;
                f4 = (POLY_F4 *)ft4;
                *(u32 *)&f4->tag = EFFECT_PRIM_TAG(POLY_F4);
                *(u32 *)&f4->r0 = *(u32 *)&arg0->unk14 | EFFECT_PRIM_CODE(0x2A);
                *(u32 *)&f4->x0 = *(u32 *)&arg0->unk1C[0].unk0;
                *(u32 *)&f4->x1 = *(u32 *)&arg0->unk1C[1].unk0;
                *(u32 *)&f4->x2 = *(u32 *)&arg0->unk1C[2].unk0;
                *(u32 *)&f4->x3 = *(u32 *)&arg0->unk1C[3].unk0;
                addPrim(ot, f4);
                tpage = (DR_TPAGE *)(f4 + 1);
                setDrawTPage(tpage, 0, 1, getTPage(0, 2, 0, 0));
                addPrim(ot, tpage);
                ft4 = (POLY_FT4 *)(tpage + 1);
            }
        }
        quad++;
    }
    return ft4;
}
#else
INCLUDE_ASM("asm/ovl/effect_283/nonmatchings/effect_283_3AAC", func_801A3AAC);
#endif

void *func_801A4120(EffectMesh *arg0, func_801A4120_arg1 *arg1, u32 *arg2, s32 arg3, void *arg4) {
    s16 *stream;
    func_801A42E4_vertex *verts;
    u32 *parts = arg0->parts;
    EffectJoint *joints = arg0->skeleton->joints;
    s32 count = *parts++;
    s32 groups;
    s32 mask;
    s32 i;
    s32 j;
    MATRIX *joint;

    for (i = 0; i < count; i++) {
        stream = (s16 *)((u8 *)arg0->parts + *parts);
        parts++;
        mask = 1 << i;
        if (arg1->unk18 & mask) {
            verts = arg1->unk4;
            groups = *stream++;
            for (j = 0; j < groups; j++) {
                joint = &joints[*stream++].mtx;
                gte_SetRotMatrix(joint);
                gte_SetTransMatrix(joint);
                func_801A42E4(&stream, &verts, arg1);
            }
            // The faces start at the next word.
            stream = (s16 *)(((u32)stream + 3) & ~3);
            arg1->unk8 = *stream++;
            arg1->unkA = *stream++;
            stream += 4;
            arg1->unk0 = stream;
            arg4 = func_801A3AAC(arg1, arg2, arg3, arg4);
        }
    }
    return arg4;
}

#ifdef NON_MATCHING
void func_801A42E4(s16 **arg0, func_801A42E4_vertex **arg1, func_801A4120_arg1 *arg2) {
    func_801A42E4_vertex *out = *arg1;
    s16 *stream = *arg0;
    s32 count;
    s16 dx;
    s16 dy;
    s16 distX;
    s16 distY;
    s32 range;
    s32 scale;

    count = *stream++;
    // The match needs the loop to count down.
    while (--count != -1) {
        gte_func_801A459C(stream);
        gte_rtps();
        stream += 3;
        gte_stsxy(&arg2->unk1C[0].unk0);
        gte_stszotz(&arg2->unk1C[0].unk4);
        if (arg2->unk1C[0].unk4 == 0) {
            // Both bytes of unk6 are stored as one halfword.
            *(s16 *)out->unk6 = FUNC_801A42E4_FLAG_10;
        } else {
            dy = arg2->unk1C[0].unk0.vy - arg2->unk54;
            dx = arg2->unk1C[0].unk0.vx - arg2->unk52;
            distX = abs(dx);
            if (distX >= 128) {
                distX = 128;
            }
            distY = abs(dy);
            if (distY >= 128) {
                distY = 128;
            }
            if (arg2->unk56 < distX) {
                arg2->unk56 = distX;
            }
            if (arg2->unk56 < distY) {
                arg2->unk56 = distY;
            }
            range = D_801AAA50[distY][distX];
            if (range != 0 && range < arg2->unk50) {
                scale = arg2->unk4C[(range << 7) / arg2->unk50];
                arg2->unk1C[0].unk0.vx = arg2->unk52 + ((dx * scale) >> 12);
                arg2->unk1C[0].unk0.vy = arg2->unk54 + ((dy * scale) >> 12);
            }
            if (arg2->unk1C[0].unk0.vx < arg2->unkC) {
                *(u16 *)&arg2->unk1C[0].unk6 |= FUNC_801A42E4_FLAG_1;
            } else if (arg2->unk1C[0].unk0.vx >= arg2->unk10) {
                *(u16 *)&arg2->unk1C[0].unk6 |= FUNC_801A42E4_FLAG_2;
            }
            if (arg2->unk1C[0].unk0.vy < arg2->unkE) {
                *(u16 *)&arg2->unk1C[0].unk6 |= FUNC_801A42E4_FLAG_4;
            } else if (arg2->unk1C[0].unk0.vy >= arg2->unk12) {
                *(u16 *)&arg2->unk1C[0].unk6 |= FUNC_801A42E4_FLAG_8;
            }
            *out = arg2->unk1C[0];
        }
        out++;
    }
    *arg0 = stream;
    *arg1 = out;
}
#else
INCLUDE_ASM("asm/ovl/effect_283/nonmatchings/effect_283_3AAC", func_801A42E4);
#endif

s16 func_801A4574(BattleEffectSlot *arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4, s32 arg5) {
    struct EffectAttachment *attach;
    func_801A4574_work *work;

    work = func_800B3698(sizeof(func_801A4574_work));
    work->unk20.unk52 = arg1;
    work->unk20.unk54 = arg2;
    work->unk20.unk50 = arg3;
    work->unk20.unk56 = 0;
    attach = &arg0->unk060;
    work->unk78 = arg5;
    work->unk20.unk4C = D_801A9650[arg4];
    CompMatrix(&D_800F02C8, &arg0->mtx, &work->unk0);
    D_800FA5F0 = func_800BC060(arg0, D_800FA5E8->unk4040, 0x10, D_800FA5F0);
    func_800BD1B4(attach, &work->unk0);
    work->unk20.unkC = 0;
    work->unk20.unkE = 0;
    work->unk20.unk10 = 320;
    work->unk20.unk12 = 216;
    work->unk20.unk4 = (func_801A42E4_vertex *)D_800F085C;
    arg5 = ONE - arg5;
    gte_lddp(arg5);
    gte_ldcv(&arg0->unk028.cv);
    gte_gpf1();
    gte_stcv(&work->unk20.unk14);
    if (arg5 == ONE) {
        work->unk20.unk14.cd = 0;
    } else {
        work->unk20.unk14.cd = 2;
    }
    work->unk20.unk18 = arg0->unk07C;
    D_800FA5F0 = (s32)func_801A4120(attach->mesh, &work->unk20, D_800FA5E8->ot, 0, (void *)D_800FA5F0);
    func_800BC420(attach);
    if (arg0->unk078 != NULL) {
        attach = arg0->unk078;
        work->unk20.unk18 = -1;
        func_800BD1B4(attach, &work->unk0);
        D_800FA5F0 = (s32)func_801A4120(attach->mesh, &work->unk20, D_800FA5E8->ot, 0, (void *)D_800FA5F0);
        func_800BC420(attach);
    }
    func_800B36B8(sizeof(func_801A4574_work));
    return work->unk20.unk56;
}

static s32 func_801A4780(func_801A4780_arg0 *arg0) {
    func_801A2BB8_arg2 req;
    CVECTOR colour;
    func_801A42E4_vertex point;
    u32 time;
    s32 step;
    s32 index;
    s32 level;
    s32 left;
    s32 weight;

    step = arg0->unkC * 0x7000 / 60;
    index = step >> 12;
    step &= 0xFFF;
    LoadAverageCol((u8 *)&D_801A960C[index], (u8 *)&D_801A960C[index + 1], ONE - step, step, (u8 *)&colour);
    if (arg0->unkC < 8) {
        level = arg0->unkC * 275;
        *(s32 *)&colour = 0;
    } else if (arg0->unkC >= 52) {
        level = (60 - arg0->unkC) * 275;
        *(s32 *)&colour = 0;
    } else {
        level = 2200;
    }
    func_800C6DB4(level, *(s32 *)&colour);
    time = arg0->unkC;
    if (time < 60) {
        req.unk0 = arg0->unk18;
        req.unk8.vx = req.unk8.vy = req.unk8.vz = arg0->unk10;
        req.unk8.pad = 1;
        req.unk1C = (SVECTOR *)D_801A962C->unk648[0];
        req.unk18 = -0x200;
        req.unk1A = (time * 8) & 0x7F;
        effectPoseWalk(arg0->unk2C, func_801A2BB8, (EffectDrawRequest *)&req);
    }
    time = arg0->unkC - 24;
    if (time < 36) {
        if (time < 20) {
            left = 20 - time;
            weight = rsin((left << 10) / 20);
            gte_lddp(ONE - weight);
            gte_ldcv(&arg0->unk14);
            gte_gpf1();
            gte_stcv(&arg0->unk28->unk02C.cv);
            arg0->unk28->unk02C.cv.cd = 0x32;
            SetRotMatrix(&D_800F02C8);
            SetTransMatrix(&D_800F02C8);
            gte_ldv0(&arg0->unk20);
            gte_rtps();
            gte_stsxy(&point.unk0);
            gte_stszotz(&point.unk4);
            if (point.unk4 != 0) {
                arg0->unkE = func_801A4574(arg0->unk28, point.unk0.vx, point.unk0.vy, arg0->unkE, left, weight);
            }
        }
        if (time == 20) {
            arg0->unk28->flags &= ~BATTLE_SLOT_FLAG_UNK04;
            arg0->unk28->unk02C.cv = arg0->unk14;
        }
        req.unk8.vx = req.unk8.vy = req.unk8.vz = arg0->unk10;
        req.unk8.pad = 1;
        req.unk0 = arg0->unk20;
        req.unk1C = (SVECTOR *)D_801A962C->unk648[0];
        req.unk18 = -0x200;
        req.unk1A = 0;
        effectPoseWalk(arg0->unk4E8, func_801A2BB8, (EffectDrawRequest *)&req);
    }
    if (arg0->unkC == 10) {
        func_800C4764(D_801A94B0, 0, 0x80);
    }
    arg0->unkC++;
    return (arg0->unkC > 59) * 2;
}

s32 func_801A4B28(func_801A4B28_arg0 *arg0) {
    func_801A4780_arg0 *task;
    s32 running;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801A9608 = D_801A962C->unk648[0];
    } else {
        arg0->unk10 = 1;
        D_801A9608 = D_801A962C->unk648[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A95D4, D_801A962C->unk0, sizeof(func_801A4780_arg0), D_801AEA50_UNK0_COUNT);
            task = func_800B2A84(&D_801A95D4, func_801A4780);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A4780_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            task->unk28 = &D_800EF2D0[D_801A95CC->anims->parts->half[0].unk0];
            task->unk28->flags |= BATTLE_SLOT_FLAG_UNK04;
            effectPoseInit(&D_801A4FA0, task->unk2C, sizeof(task->unk2C));
            effectPoseInit(&D_801A8840, task->unk4E8, sizeof(task->unk4E8));
            func_800C6DEC(task->unk28, &task->unk20);
            task->unk18.vx = task->unk20.vx;
            task->unk18.vz = task->unk20.vz;
            task->unk18.vy = task->unk28->unk024;
            task->unk14 = task->unk28->unk02C.cv;
            task->unk10 = task->unk28->unk026;
        }
    }
    if (arg0->unkF != 0) {
        running = func_800B2B68(&D_801A95D4);
        if (arg0->unkF != 0 && running == 0) {
            func_800C6DB4(0, 0);
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A4D18(EffectAnimSet *arg0) {
    func_801A4B28_arg0 *task;

    func_800BB084(&D_801AEA50);
    D_801A962C = &D_801AEA50;
    D_801A95CC = arg0;
    D_801A95D0 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A95E4, &D_801A95F4, sizeof(D_801A95F4), 1);
    task = func_800B2A84(&D_801A95E4, func_801A4B28);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801A4DE8);
    return &D_801A95E4;
}
