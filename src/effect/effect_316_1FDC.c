#include "common.h"
#include "effect/effect_316_1FDC.h"
#include "battle/bc_object16.h"
#include "psxsdk/inline_c.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"
#include "effect.h"

#include "effect/effect_316.h"
#include "effect/lib/fill.h"
#include "battle/bc_object1.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "peripherals/vibration.h"

static void *func_801A2120(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3);

POLY_F4 *func_801A1FDC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4);

static void func_801A2530(BattleSpritePrim *arg0, func_801A2694_spark *arg1);
extern BattleSpriteAnim D_801A2E8C;
extern void *D_801A3478;
static void func_801A2694(func_801A2694_arg0 *arg0);

typedef struct {
    /** 0x0 */ s16 *unk0;
    /** 0x4 */ u16 unk4;
    /** 0x6 */ u16 unk6;
} func_801A2730_arg0;

#define FUNC_801A2730_MASK_7FFF 0x7FFF

static void func_801A2730(func_801A2730_arg0 *arg0);
static void func_801A27DC(EffectMesh *arg0, func_801A2730_arg0 *arg1);
static void func_801A28C8(BattleEffectSlot *arg0);

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A2BE8_arg0; /* 0x14 */

typedef struct {
    /** 0x0000 */ func_801A2694_arg0 unk0;
    /** 0x081C */ func_801A0F94_vertex unk81C[0x800];
    /** 0x881C */ u8 unk881C[2][0x10000];
} D_801A3488_Struct;

extern u8 D_801A2FF8[];
extern u8 D_801A30F8[];
extern u8 D_801A332C[];
extern EffectAnimSet *D_801A343C;
extern BattleEffectSlot *D_801A3440;
extern func_800B2A84_List D_801A3444;
extern func_800B2A84_List D_801A3454;
extern func_801A2BE8_arg0 D_801A3464[1];
extern s32 D_801A3480;
extern CVECTOR D_801A3484;
extern D_801A3488_Struct *D_801A3488;
extern D_801A3488_Struct D_801A348C;
extern u8 D_801B3CAC[];

s32 func_801A2908(func_801A2694_arg0 *arg0);
s32 func_801A2BE8(func_801A2BE8_arg0 *arg0);

POLY_F4 *func_801A1FDC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
    arg4->x1 = arg4->x3 = 320;
    arg4->y2 = arg4->y3 = 216;
    setPolyF4(arg4);
    setSemiTrans(arg4, 1);
    arg4->y0 = arg4->y1 = arg4->x2 = arg4->x0 = 0;
    arg4->r0 = arg0 * arg3 >> 12;
    arg4->g0 = arg1 * arg3 >> 12;
    arg4->b0 = arg2 * arg3 >> 12;
    addPrim(&D_800FA5E8->frontOT[3], arg4);
    return arg4 + 1;
}

static POLY_F4 *func_801A2098(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, POLY_F4 *arg6) {
    s32 last;

    if (arg0 >= arg4) {
        last = arg4 - 1;
        return func_801A1FDC(arg1, arg2, arg3, ONE - ((arg0 - last) << 12) / arg5, arg6);
    }
    return func_801A1FDC(arg1, arg2, arg3, ((arg0 + 1) << 12) / arg4, arg6);
}

static void *func_801A2120(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
    BattleSprite *sprite = arg0->sprites;
    s32 count = arg0->spriteCount;
    POLY_FT4 *p = arg3;
    s32 i;
    s32 flags;
    s32 w;
    s32 h;
    s32 uv;

    for (i = 0; i < count; i++, sprite++) {
        arg0->m.m[2][1] = 0;
        arg0->m.m[2][0] = 0;
        arg0->m.m[1][2] = 0;
        arg0->m.m[1][0] = 0;
        arg0->m.m[0][2] = 0;
        arg0->m.m[0][1] = 0;
        arg0->m.m[2][2] = ONE;
        flags = sprite->flags;
        arg0->m.m[0][0] = sprite->scaleX;

        arg0->m.m[1][0] = 0;
        arg0->m.m[0][1] = 0;
        arg0->m.m[1][1] = sprite->scaleY;
        w = sprite->w;
        h = sprite->h;
        arg0->corners[2].vx = -(w << 3);
        arg0->corners[0].vx = -(w << 3);
        arg0->corners[3].vx = w << 3;
        arg0->corners[1].vx = w << 3;
        arg0->corners[1].vy = -(h << 3);
        arg0->corners[0].vy = -(h << 3);
        arg0->corners[3].vy = h << 3;
        arg0->corners[2].vy = h << 3;
        arg0->m.t[0] = (sprite->x << 4) + (w << 3);
        arg0->m.t[1] = (sprite->y << 4) + (h << 3);
        arg0->m.t[2] = 0;
        gte_SetRotMatrix(&arg0->mtx);
        gte_ldclmv(&arg0->m.m[0][0]);
        gte_rtir();
        setlen(p, 9);
        p->r0 = sprite->shade;
        p->g0 = sprite->shade;
        p->b0 = sprite->shade;
        p->code = sprite->code;
        gte_stclmv(&arg0->m.m[0][0]);
        gte_ldclmv(&arg0->m.m[0][1]);
        gte_rtir();

        *(u32 *)&p->u0 = *(u32 *)&sprite->u;
        gte_stclmv(&arg0->m.m[0][1]);
        gte_ldclmv(&arg0->m.m[0][2]);
        gte_rtir();
        p->u2 = sprite->u;
        gte_stclmv(&arg0->m.m[0][2]);
        gte_SetTransMatrix(&arg0->mtx);
        gte_ldlv0(arg0->m.t);
        gte_rt();
        p->v1 = sprite->v;
        gte_stlvnl(arg0->m.t);
        gte_SetRotMatrix(&arg0->m);
        gte_SetTransMatrix(&arg0->m);
        gte_ldv3(&arg0->corners[0], &arg0->corners[1], &arg0->corners[2]);
        gte_rtpt();
        uv = sprite->u + w;
        if (uv > 0xFF) {
            uv = 0xFF;
        }
        p->u3 = uv;
        p->u1 = uv;
        gte_stflg(&arg0->gteFlag);
        if (!(arg0->gteFlag & (0x20000 | 0x40000))) {
            p->tpage = flags & BATTLE_SPRITE_TPAGE_MASK;
            gte_stsxy3(&p->x0, &p->x1, &p->x2);
            gte_ldv0(&arg0->corners[3]);
            gte_rtps();
            uv = sprite->v + h;
            if (uv > 0xFF) {
                uv = 0xFF;
            }
            p->v3 = uv;
            p->v2 = uv;
            gte_stsxy(&p->x3);
            addPrim(&arg1[arg2], p);
            p++;
        }
    }
    return p;
}

static void func_801A2530(BattleSpritePrim *arg0, func_801A2694_spark *arg1) {
    BattleSpriteAnim *anim;
    s32 *sprites;
    s32 left;
    u16 *offsets;
    SVECTOR unused; // never used, but the match needs its stack space

    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    gte_ldv0(&arg1->unk0);
    gte_rt();
    gte_stlvnl(arg0->mtx.t);
    arg0->mtx.m[0][0] = arg0->mtx.m[1][1] = arg0->mtx.m[2][2] = arg1->unk8;
    anim = &D_801A2E8C;
    arg0->anim = anim;
    left = arg1->unk0.pad + 1;
    offsets = anim->offsets;
    sprites = (s32 *)((u8 *)anim + offsets[anim->frameCount - left]);
    arg0->sprites = (BattleSprite *)sprites;
    arg0->spriteCount = *sprites;
    arg0->sprites = (BattleSprite *)(sprites + 1);
    D_801A3478 = func_801A2120(arg0, D_800FA5E8->ot, 2, D_801A3478);
    arg1->unk0.pad--;
    arg1->unk0.vx += arg1->unkC << 2;
    arg1->unk0.vy += arg1->unkD << 2;
    arg1->unk0.vz += arg1->unkE << 2;
}

static void func_801A2694(func_801A2694_arg0 *arg0) {
    BattleSpritePrim *work = func_800B3698(sizeof(BattleSpritePrim));
    func_801A2694_spark *spark;
    s32 i;

    work->mtx.m[0][1] = work->mtx.m[0][2] = work->mtx.m[1][0] = work->mtx.m[1][2] = work->mtx.m[2][0] =
        work->mtx.m[2][1] = 0;
    work->corners[0].vz = work->corners[1].vz = work->corners[2].vz = work->corners[3].vz = 0;
    // The match needs the count to go down.
    for (spark = arg0->unk18, i = FUNC_801A2694_SPARK_COUNT; i != 0; i--, spark++) {
        if (spark->unk0.pad != 0) {
            func_801A2530(work, spark);
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
}

static void func_801A2730(func_801A2730_arg0 *arg0) {
    EffectMeshTri *triangle = (EffectMeshTri *)arg0->unk0;
    EffectMeshQuad *quad;

    while (--arg0->unk4 != 0xFFFF) {
        triangle->tpage &= FUNC_801A2730_MASK_7FFF;
        triangle++;
    }
    quad = (EffectMeshQuad *)triangle;
    while (--arg0->unk6 != 0xFFFF) {
        quad->tpage &= FUNC_801A2730_MASK_7FFF;
        quad++;
    }
}

static void func_801A27DC(EffectMesh *arg0, func_801A2730_arg0 *arg1) {
    u32 *part = arg0->parts;
    s32 parts = *part++;
    s16 *stream;
    s32 groups;
    s32 count;
    s32 i;
    s32 j;

    for (i = 0; i < parts; i++) {
        stream = (s16 *)((u8 *)arg0->parts + *part++);
        groups = *stream++;
        for (j = 0; j < groups; j++) {
            stream++;
            count = *stream++;
            stream += count * 3;
        }
        stream = (s16 *)(((intrptr_t)stream + 3) & ~3); // round the address up to a word
        arg1->unk4 = *stream++;
        arg1->unk6 = *stream;
        stream += 5;
        arg1->unk0 = stream;
        func_801A2730(arg1);
    }
}

static void func_801A28C8(BattleEffectSlot *arg0) {
    struct EffectAttachment *attachment = &arg0->unk060;
    func_801A2730_arg0 *work = func_800B3698(sizeof(func_801A2730_arg0));

    func_801A27DC(attachment->mesh, work);
    func_800B36B8(sizeof(func_801A2730_arg0));
}

s32 func_801A2908(func_801A2694_arg0 *arg0) {
    u32 frame;

    if (arg0->unkC >= 0x138) {
        D_801A3440->flags &= ~BATTLE_SLOT_FLAG_UNK08;
        D_801A3440->unk02C.cv = arg0->unk14;
        D_800EF2D0[0].flags &= ~BATTLE_SLOT_FLAG_UNK04;
        D_800EF2D0[1].flags &= ~BATTLE_SLOT_FLAG_UNK04;
        D_800EF2D0[2].flags &= ~BATTLE_SLOT_FLAG_UNK04;
        return 2;
    }
    if (arg0->unkC < 8) {
        D_801A3480 = arg0->unkC * 125;
    } else if (arg0->unkC >= 0x131) {
        D_801A3480 = (0x138 - arg0->unkC) * 125;
    } else {
        D_801A3480 = 1000;
    }
    frame = arg0->unkC - 0x14;
    if (frame < 0x64) {
        func_801A0D40(D_801A3440, -(s32)(frame * 40) + 0x200, 0xB, 0x414);
        D_801A3440->flags |= BATTLE_SLOT_FLAG_UNK04;
    } else if (frame < 0x82) {
        func_801A0D40(D_801A3440, -0xDA0, 0xB, 0x414);
        D_801A3440->flags |= BATTLE_SLOT_FLAG_UNK04;
    }
    frame = arg0->unkC - 0x96;
    if (frame < 0x96) {
        func_801A1E74(arg0, D_801A3440, D_801A3488->unk81C, -(s32)((0x96 - frame) * 4000 / 150) + 0x200, 0xB, 0x414);
        D_801A3440->flags |= BATTLE_SLOT_FLAG_UNK04;
    }
    frame = arg0->unkC - 0x96;
    if (frame < 0x8C) {
        s32 ratio = (frame << 12) / 140;

        LoadAverageCol((u8 *)&arg0->unk14, (u8 *)&D_801A3484, ONE - ratio, ratio, (u8 *)&D_801A3440->unk02C);
        D_801A3440->unk02C.cv.cd = 0x32;
    }
    if (arg0->unkC >= 0x3C) {
        D_801A3440->flags |= BATTLE_SLOT_FLAG_UNK08;
    }
    func_801A2694(arg0);
    if (arg0->unkC == 0x2D) {
        func_800C4764(D_801A30F8, 0, 0x80);
    } else if (arg0->unkC == 0x134) {
        stopVibration(arg0->unk10);
    }
    arg0->unkC++;
    return 0;
}

s32 func_801A2BE8(func_801A2BE8_arg0 *arg0) {
    func_801A2694_arg0 *node;
    s32 live;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801A3478 = D_801A3488->unk881C[0];
    } else {
        arg0->unk10 = 1;
        D_801A3478 = D_801A3488->unk881C[1];
    }
    D_801A3480 = 0;
    if (arg0->unkC == 2) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_8009B0F8(240);
            func_800B2A00(&D_801A3444, D_801A3488, sizeof(func_801A2694_arg0), 1);
            node = func_800B2A84(&D_801A3444, func_801A2908);
            effectFillWords((s32 *)&node->unkC, 0, 0x204);
            node->unk10 = startVibration(D_801A332C, 1, 0x80);
            node->unk14 = D_801A3440->unk02C.cv;
            node->unk818 = node->unk18;
            func_801A28C8(D_801A3440);
        }
    }
    if (arg0->unkF != 0) {
        live = func_800B2B68(&D_801A3444);
    }
    func_800C6DB4(D_801A3480, 0);
    if (arg0->unkF != 0 && live == 0) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A2D80(EffectAnimSet *arg0) {
    BattleEffectSlot *slot;
    func_801A2BE8_arg0 *node;

    func_800BB084(&D_801A348C);
    func_800BB084(D_801B3CAC);
    D_801A3488 = &D_801A348C;
    D_801A343C = arg0;
    slot = D_801A3440 = &D_800EF2D0[arg0->slot];
    slot->flags &= ~(BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08);
    func_800B2A00(&D_801A3454, D_801A3464, sizeof(func_801A2BE8_arg0), 1);
    node = func_800B2A84(&D_801A3454, func_801A2BE8);
    effectFillWords((s32 *)&node->unkC, 0, 2);
    D_800EF2D0[0].flags |= BATTLE_SLOT_FLAG_UNK04;
    D_800EF2D0[1].flags |= BATTLE_SLOT_FLAG_UNK04;
    D_800EF2D0[2].flags |= BATTLE_SLOT_FLAG_UNK04;
    func_800C3BE0(D_801A2FF8);
    return &D_801A3454;
}
