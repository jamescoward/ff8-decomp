/**
 * @file effect_131_0F9C.c
 * @brief Bad Breath
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "effect/effect_131_024C.h"
#include "effect/effect_131_0F9C.h"
#include "effect/lib/emit_mode.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x2];
    /** 0x10 */ SVECTOR unk10;
} func_801A1B30_arg0; /* 0x18 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ CVECTOR unk18;
    /** 0x1C */ s32 unk1C[(0x144 - 0x1C) / 4];
} func_801A1BF0_arg0; /* 0x144 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ BattleEffectSlot *unk10[3];
    /** 0x1C */ u8 unk1C[4];
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ s16 unk26;
    /** 0x28 */ s32 unk28;
    /** 0x2C */ SVECTOR unk2C;
} func_801A208C_arg0; /* 0x34 */

#define D_801AA598_UNK0_COUNT 64

#define D_801AA598_UNK600_COUNT 3

#define D_801AA598_UNK9CC_COUNT 1

typedef struct {
    /** 0x0000 */ func_801A1B30_arg0 unk0[D_801AA598_UNK0_COUNT];
    /** 0x0600 */ func_801A1BF0_arg0 unk600[D_801AA598_UNK600_COUNT];
    /** 0x09CC */ func_801A208C_arg0 unk9CC[D_801AA598_UNK9CC_COUNT];
    /** 0x0A00 */ SVECTOR unkA00[165];
    /** 0x0F28 */ u8 unkF28[2][0x18000];
} D_801AA598_data;

extern D_801AA598_data *D_801DB530;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A273C_arg0;

extern func_801A273C_arg0 D_801DB4D0;

extern BattleEffectSlot *D_801DB4C4;

extern EffectAnimSet *D_801DB4C0;

extern MATRIX D_801DB4F0;

extern D_801AA598_data D_801AA598;

extern func_800B2A84_List D_801A6554;

extern func_800B2A84_List D_801A6564;

extern func_800B2A84_List D_801A6574;

extern func_800B2A84_List D_801A6584;

extern u8 D_801A6274[];

extern u8 D_801A6418[];

extern BattleSpriteAnim D_801A2B18;

extern EffectPoseModel D_801A55F8;

extern CVECTOR D_801A6540[4];

extern CVECTOR D_801A6550;

extern CVECTOR D_801A6594;

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
} D_801A6598_entry;

extern D_801A6598_entry D_801A6598[];

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ s32 unk4;
    /** 0x8 */ SVECTOR unk8[1]; // unk4 of them
} func_801A268C_arg0;

extern s32 D_801A2CF8[];

extern s32 D_801A4178[];

static s32 func_801A208C(func_801A208C_arg0 *arg0);
static s32 func_801A273C(func_801A273C_arg0 *arg0);

typedef struct {
    /** 0x0 */ s32 unk0[3];
    /** 0xC */ s32 unkC[1]; // variable length
} func_801A1AB4_block;

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ CVECTOR unk4;
    /** 0x08 */ u8 pad8[0x4];
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u8 padE[0x2];
    /** 0x10 */ RECT unk10;
    /** 0x18 */ RECT unk18;
    /** 0x20 */ s32 *unk20;
    /** 0x24 */ s32 *unk24;
    /** 0x28 */ u8 pad28[0x8];
    /** 0x30 */ s32 unk30;
    /** 0x34 */ s32 unk34;
    /** 0x38 */ u8 pad38[0x24];
} func_801A1AB4_arg0; /* 0x5C */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ EffectPrimUV uv0;
    /** 0x10 */ u16 x1;
    /** 0x12 */ u16 y1;
    /** 0x14 */ EffectPrimUV uv1;
    /** 0x18 */ u16 x2;
    /** 0x1A */ u16 y2;
    /** 0x1C */ EffectPrimUV uv2;
    /** 0x20 */ u16 x3;
    /** 0x22 */ u16 y3;
    /** 0x24 */ EffectPrimUV uv3;
} func_801A0F9C_packet;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb0;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ EffectPrimUV uv0;
    /** 0x10 */ u32 rgb1;
    /** 0x14 */ u16 x1;
    /** 0x16 */ u16 y1;
    /** 0x18 */ EffectPrimUV uv1;
    /** 0x1C */ u32 rgb2;
    /** 0x20 */ u16 x2;
    /** 0x22 */ u16 y2;
    /** 0x24 */ EffectPrimUV uv2;
    /** 0x28 */ u32 rgb3;
    /** 0x2C */ u16 x3;
    /** 0x2E */ u16 y3;
    /** 0x30 */ EffectPrimUV uv3;
} func_801A14AC_packet;

void *func_801A0F9C(func_801A1AB4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

void *func_801A14AC(func_801A1AB4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

POLY_F4 *func_801A1FD8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, POLY_F4 *arg7);

#ifdef NON_MATCHING
void *func_801A0F9C(func_801A1AB4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitTexQuad *entry;
    func_801A0F9C_packet *prim;
    func_801A0F9C_packet *poly;
    DR_TWIN *window;
    DR_TPAGE *tpage;
    u32 *ot;
    s32 *cursor;
    s32 *next;
    s32 *verts;
    s32 count;
    s32 reject;
    s32 i;
    s32 u0;
    s32 u1;
    s32 u2;
    s32 u3;

    cursor = arg0->unk24;
    verts = arg0->unk20;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk24 = next;
    entry = (EffectEmitTexQuad *)next;
    for (i = 0, prim = arg3; i < count; i++, entry++) {
        gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[entry->idx2]);
        gte_rtpt();
        setlen(prim, 9);
        prim->rgb = entry->colour;
        prim->uv0.word = entry->uv0;
        prim->uv1.word = entry->uv1;
        prim->uv2.word = entry->uv23;
        prim->uv3.word = prim->uv2.word >> 16;
        gte_stflg(&arg0->unk34);
        if (arg0->unk34 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
        gte_ldv0(&verts[entry->idx3]);
        gte_rtps();
        reject = prim->x0 >= EFFECT_EMIT_CLIP_X;
        if (prim->x1 >= EFFECT_EMIT_CLIP_X) {
            reject |= EFFECT_CLIP_X1;
        }
        if (prim->x2 >= EFFECT_EMIT_CLIP_X) {
            reject |= EFFECT_CLIP_X2;
        }
        if (prim->y0 >= EFFECT_EMIT_CLIP_Y) {
            reject |= EFFECT_CLIP_Y0;
        }
        if (prim->y1 >= EFFECT_EMIT_CLIP_Y) {
            reject |= EFFECT_CLIP_Y1;
        }
        if (prim->y2 >= EFFECT_EMIT_CLIP_Y) {
            reject |= EFFECT_CLIP_Y2;
        }
        gte_stsxy(&prim->x3);
        gte_avsz4();
        if (prim->x3 >= EFFECT_EMIT_CLIP_X) {
            reject |= EFFECT_CLIP_X3;
        }
        if (prim->y3 >= EFFECT_EMIT_CLIP_Y) {
            reject |= EFFECT_CLIP_Y3;
        }
        if ((reject & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X && (reject & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
            gte_stotz(&arg0->unk30);
            gte_lddp((entry->colour & 0xFF) << 5);
            gte_ldcv(&arg0->unk4);
            gte_gpf1();
            gte_stcv(&prim->rgb);
            u0 = prim->uv0.byte[0] + arg0->unkC;
            u1 = prim->uv1.byte[0] + arg0->unkC;
            u2 = prim->uv2.byte[0] + arg0->unkC;
            u3 = prim->uv3.byte[0] + arg0->unkC;
            if ((u0 | u1 | u2 | u3) >= 256) {
                prim->uv0.byte[0] = u0 - arg0->unk18.w;
                prim->uv1.byte[0] = u1 - arg0->unk18.w;
                prim->uv2.byte[0] = u2 - arg0->unk18.w;
                prim->uv3.byte[0] = u3 - arg0->unk18.w;
            } else {
                prim->uv0.byte[0] = u0;
                prim->uv1.byte[0] = u1;
                prim->uv2.byte[0] = u2;
                prim->uv3.byte[0] = u3;
            }
            poly = prim;
            prim++;
            window = (DR_TWIN *)prim;
            prim = (func_801A0F9C_packet *)(window + 1);
            ot = &arg1[arg0->unk30 >> arg2];
            setTexWindow(window, &arg0->unk10);
            addPrim(ot, window);
            tpage = (DR_TPAGE *)prim;
            prim = (func_801A0F9C_packet *)(tpage + 1);
            setDrawTPage(tpage, 0, 1, getTPage(0, 1, 0, 0));
            addPrim(ot, tpage);
            addPrim(ot, poly);
            window = (DR_TWIN *)prim;
            prim = (func_801A0F9C_packet *)(window + 1);
            setTexWindow(window, &arg0->unk18);
            addPrim(ot, window);
        }
    }
    arg0->unk24 = (s32 *)entry;
    return prim;
}
#else
INCLUDE_ASM("asm/ovl/effect_131/nonmatchings/effect_131_0F9C", func_801A0F9C);
#endif

#ifdef NON_MATCHING
void *func_801A14AC(func_801A1AB4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudTexQuad *entry;
    func_801A14AC_packet *prim;
    func_801A14AC_packet *poly;
    DR_TWIN *window;
    DR_TPAGE *tpage;
    u32 *ot;
    s32 *cursor;
    s32 *next;
    s32 *verts;
    s32 count;
    s32 reject;
    s32 i;
    s32 u0;
    s32 u1;
    s32 u2;
    s32 u3;

    cursor = arg0->unk24;
    verts = arg0->unk20;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk24 = next;
    entry = (EffectEmitGouraudTexQuad *)next;
    for (i = 0, prim = arg3; i < count; i++, entry++) {
        gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[entry->idx2]);
        gte_rtpt();
        setlen(prim, 12);
        prim->rgb0 = entry->colour0;
        prim->uv0.word = entry->uv0;
        prim->uv1.word = entry->uv1;
        prim->uv2.word = entry->uv23;
        prim->uv3.word = prim->uv2.word >> 16;
        gte_stflg(&arg0->unk34);
        if (arg0->unk34 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
        gte_ldv0(&verts[entry->idx3]);
        gte_rtps();
        reject = prim->x0 >= EFFECT_EMIT_CLIP_X;
        if (prim->x1 >= EFFECT_EMIT_CLIP_X) {
            reject |= EFFECT_CLIP_X1;
        }
        if (prim->x2 >= EFFECT_EMIT_CLIP_X) {
            reject |= EFFECT_CLIP_X2;
        }
        if (prim->y0 >= EFFECT_EMIT_CLIP_Y) {
            reject |= EFFECT_CLIP_Y0;
        }
        if (prim->y1 >= EFFECT_EMIT_CLIP_Y) {
            reject |= EFFECT_CLIP_Y1;
        }
        if (prim->y2 >= EFFECT_EMIT_CLIP_Y) {
            reject |= EFFECT_CLIP_Y2;
        }
        gte_stsxy(&prim->x3);
        gte_avsz4();
        if (prim->x3 >= EFFECT_EMIT_CLIP_X) {
            reject |= EFFECT_CLIP_X3;
        }
        if (prim->y3 >= EFFECT_EMIT_CLIP_Y) {
            reject |= EFFECT_CLIP_Y3;
        }
        if ((reject & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X && (reject & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
            gte_stotz(&arg0->unk30);
            gte_lddp((entry->colour0 & 0xFF) << 5);
            gte_ldcv(&arg0->unk4);
            gte_gpf1();
            gte_stcv(&prim->rgb0);
            gte_lddp((entry->colour1 & 0xFF) << 5);
            gte_ldcv(&arg0->unk4);
            gte_gpf1();
            gte_stcv(&prim->rgb1);
            gte_lddp((entry->colour2 & 0xFF) << 5);
            gte_ldcv(&arg0->unk4);
            gte_gpf1();
            gte_stcv(&prim->rgb2);
            gte_lddp((entry->colour3 & 0xFF) << 5);
            gte_ldcv(&arg0->unk4);
            gte_gpf1();
            gte_stcv(&prim->rgb3);
            u0 = prim->uv0.byte[0] + arg0->unkC;
            u1 = prim->uv1.byte[0] + arg0->unkC;
            u2 = prim->uv2.byte[0] + arg0->unkC;
            u3 = prim->uv3.byte[0] + arg0->unkC;
            if ((u0 | u1 | u2 | u3) >= 256) {
                prim->uv0.byte[0] = u0 - arg0->unk18.w;
                prim->uv1.byte[0] = u1 - arg0->unk18.w;
                prim->uv2.byte[0] = u2 - arg0->unk18.w;
                prim->uv3.byte[0] = u3 - arg0->unk18.w;
            } else {
                prim->uv0.byte[0] = u0;
                prim->uv1.byte[0] = u1;
                prim->uv2.byte[0] = u2;
                prim->uv3.byte[0] = u3;
            }
            poly = prim;
            prim++;
            window = (DR_TWIN *)prim;
            prim = (func_801A14AC_packet *)(window + 1);
            ot = &arg1[arg0->unk30 >> arg2];
            setTexWindow(window, &arg0->unk10);
            addPrim(ot, window);
            tpage = (DR_TPAGE *)prim;
            prim = (func_801A14AC_packet *)(tpage + 1);
            setDrawTPage(tpage, 0, 1, getTPage(0, 1, 0, 0));
            addPrim(ot, tpage);
            addPrim(ot, poly);
            window = (DR_TWIN *)prim;
            prim = (func_801A14AC_packet *)(window + 1);
            setTexWindow(window, &arg0->unk18);
            addPrim(ot, window);
        }
    }
    arg0->unk24 = (s32 *)entry;
    return prim;
}
#else
INCLUDE_ASM("asm/ovl/effect_131/nonmatchings/effect_131_0F9C", func_801A14AC);
#endif

void *func_801A1AB4(func_801A1AB4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_801A1AB4_block *block = (func_801A1AB4_block *)((u8 *)arg0->unk0 + *arg0->unk0);

    arg0->unk24 = block->unkC;
    arg3 = func_801A0F9C(arg0, arg1, arg2, arg3);
    arg0->unk24 += 3;
    return func_801A14AC(arg0, arg1, arg2, arg3);
}

static s32 func_801A1B30(func_801A1B30_arg0 *arg0) {
    BattleSpritePrim *prim = func_800B3698(sizeof(BattleSpritePrim));
    void *head;

    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    prim->anim = &D_801A2B18;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    head = D_801DB4E4;
    D_801DB4E4 = func_800C9E10(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk10.vy -= 16;
    return ++arg0->unkC > 17 ? 2 : 0;
}

static s32 func_801A1BF0(func_801A1BF0_arg0 *arg0) {
    func_801A0350_arg2 req;
    BattleEffectSlot *slot;
    func_801A1B30_arg0 *task;
    u32 time;

    slot = &D_800EF2D0[arg0->unkF];
    req.unk0 = arg0->unk10;
    req.unk8 = D_801DB530->unkA00;
    effectPoseWalk(arg0->unk1C, func_801A0350, (EffectDrawRequest *)&req);
    slot->flags |= BATTLE_SLOT_FLAG_UNK800;
    time = arg0->unkC;
    if (time < 8) {
        LoadAverageCol((u8 *)&D_801A6594, (u8 *)&arg0->unk18, time << 9, ONE - (time << 9), (u8 *)&slot->unk028.cv);
    } else {
        time -= 30;
        if (time < 9) {
                LoadAverageCol((u8 *)&D_801A6594, (u8 *)&arg0->unk18, ONE - (time << 9), time << 9, (u8 *)&slot->unk028.cv);
        } else if ((u16)arg0->unkC < 31) {
            slot->unk028.cv = D_801A6594;
        } else {
            slot->unk028.cv = arg0->unk18;
        }
    }
    if (arg0->unkC < 17) {
        task = func_800B2A84(&D_801A6554, func_801A1B30);
        if (task != NULL) {
            func_800B3960(slot, (rand() * slot->unk060.mesh->skeleton->count) >> 15, 0, &task->unk10);
            task->unkC = 0;
            task->unk10.pad = (rand() & 0x1FF) + 0x400;
        }
    }
    if (arg0->unkC == 40) {
        func_800BFE1C(&D_801DB4C0->anims->parts[arg0->unkE]);
    }
    arg0->unkC++;
    if (arg0->unkC > 46) {
        slot->flags &= ~BATTLE_SLOT_FLAG_UNK800;
        return 2;
    }
    return 0;
}

static void func_801A1E38(s32 *arg0, s32 arg1) {
    s16 pad;
    SVECTOR *vert;
    SVECTOR *out;
    D_801A6598_entry *entry;
    s32 weight;
    s32 left;

    arg0++;
    vert = (SVECTOR *)(arg0 + 1);
    left = *arg0;
    out = D_801DB530->unkA00;
    // The match needs the loop to count down.
    do {
        gte_ldv0(vert);
        gte_rt();
        gte_stsv(out);
        pad = vert->pad;
        weight = D_801A6598[(pad & 0xFFE) >> 1].unk0 >> 4;
        entry = &D_801A6598[(pad * 2 + arg1) & 0xFFF];
        out->vy -= (entry->unk0 * weight) >> 12;
        out->vx += (entry->unk2 * weight) >> 12;
        vert++;
        out++;
    } while (--left != 0);
}

POLY_F4 *func_801A1F1C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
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

#ifdef NON_MATCHING
POLY_F4 *func_801A1FD8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, POLY_F4 *arg7) {
    s32 weight;

    if (arg0 < arg4) {
        return func_801A1F1C(arg1, arg2, arg3, ((arg0 + 1) << 12) / arg4, arg7);
    }
    weight = arg5 + arg4;
    if (arg0 >= weight) {
        return func_801A1F1C(arg1, arg2, arg3, ONE - ((arg0 - (weight - 1)) << 12) / arg6, arg7);
    }
    return func_801A1F1C(arg1, arg2, arg3, ONE, arg7);
}
#else
INCLUDE_ASM("asm/ovl/effect_131/nonmatchings/effect_131_0F9C", func_801A1FD8);
#endif

static s32 func_801A208C(func_801A208C_arg0 *arg0) {
    MATRIX m;
    MATRIX scale;
    VECTOR unused; // never used, but the stack frame only matches the original with it
    SVECTOR pos;
    VECTOR dir;
    func_801A1AB4_arg0 *work;
    func_801A1BF0_arg0 *task;
    BattleEffectSlot *slot;
    CVECTOR *colour;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 length;
    s32 step;
    s32 index;
    u32 time;

    func_800B3960(D_801DB4C4, 11, 0x2000, &arg0->unk2C);
    time = arg0->unkC - 15;
    if (time < 50) {
        work = func_800B3698(sizeof(func_801A1AB4_arg0));
        D_801DB4E4 = func_801A1FD8(time, 0x40, 0x40, 0, 14, 22, 14, D_801DB4E4);
        effectMatrixSetRotZ(arg0->unk22, &m);
        SetRotMatrix(&m);
        gte_ldtr0();
        func_801A1E38(D_801A2CF8, arg0->unk24);
        pos.vx = rcos((time << 12) / 50) >> 1;
        pos.vy = -500;
        pos.vz = arg0->unk20;
        if (time >= 25 && arg0->unk26 < arg0->unkE && pos.vx >= arg0->unk10[arg0->unk26]->pos.vx - 1000) {
            task = func_800B2A84(&D_801A6564, func_801A1BF0);
            if (task != NULL) {
                slot = arg0->unk10[arg0->unk26];
                task->unkC = 0;
                task->unkE = arg0->unk1C[arg0->unk26];
                task->unk18 = slot->unk028.cv;
                task->unkF = slot - D_800EF2D0;
                func_800C6DEC(slot, &task->unk10);
                task->unk10.vy = slot->unk024 - 200;
                effectPoseInit(&D_801A55F8, task->unk1C, sizeof(task->unk1C));
            }
            arg0->unk26++;
        }
        dx = pos.vx - arg0->unk2C.vx;
        dy = pos.vy - arg0->unk2C.vy;
        dz = pos.vz - arg0->unk2C.vz;
        length = SquareRoot0(dx * dx + dy * dy + dz * dz) + 0x200;
        arg0->unk28 = length;
        scale.m[2][2] = length;
        scale.m[0][0] = scale.m[1][1] = ONE;
        scale.m[0][1] = scale.m[0][2] = scale.m[1][0] = scale.m[1][2] = scale.m[2][0] = scale.m[2][1] = 0;
        step = time << 10;
        colour = &work->unk4;
        index = (step >> 12) % 3;
        step &= 0xFFF;
        LoadAverageCol((u8 *)&D_801A6540[index], (u8 *)&D_801A6540[index + 1], ONE - step, step, (u8 *)colour);
        if (time < 24) {
            s32 weight = (time << 12) / 24;

            scale.m[2][2] = (scale.m[2][2] * weight) >> 12;
        }
        if (time < 8) {
            s32 weight = rsin((time << 10) >> 3);

            LoadAverageCol((u8 *)&D_801A6550, (u8 *)colour, ONE - weight, weight, (u8 *)colour);
        } else if (time >= 43) {
            s32 weight = rsin(((time - 42) << 10) / 8);

            LoadAverageCol((u8 *)&D_801A6550, (u8 *)colour, weight, ONE - weight, (u8 *)colour);
        }
        dir.vx = dx;
        dir.vy = -dy;
        dir.vz = -dz;
        func_800B51F8(&dir, &m);
        MulMatrix(&m, &scale);
        m.t[0] = arg0->unk2C.vx;
        m.t[1] = arg0->unk2C.vy;
        m.t[2] = arg0->unk2C.vz;
        CompMatrix(&D_800F02C8, &m, &D_801DB4F0);
        SetRotMatrix(&D_801DB4F0);
        SetTransMatrix(&D_801DB4F0);
        work->unk10.x = work->unk10.y = 0;
        work->unk10.w = work->unk10.h = 256;
        work->unk18.x = 0;
        work->unk18.y = 0;
        work->unk18.w = 128;
        work->unk18.h = 256;
        work->unkC = (time * 10) & 0x7F;
        work->unk0 = D_801A2CF8;
        work->unk20 = (s32 *)D_801DB530->unkA00;
        D_801DB4E4 = func_801A1AB4(work, D_800FA5E8->ot, 2, D_801DB4E4);
        effectMatrixSetRotZ(-arg0->unk22, &m);
        SetRotMatrix(&m);
        gte_ldtr0();
        func_801A1E38(D_801A4178, arg0->unk24 + 0x400);
        SetRotMatrix(&D_801DB4F0);
        SetTransMatrix(&D_801DB4F0);
        work->unk0 = D_801A4178;
        D_801DB4E4 = func_801A1AB4(work, D_800FA5E8->ot, 2, D_801DB4E4);
        func_800B36B8(sizeof(func_801A1AB4_arg0));
    }
    if (arg0->unkC == 20) {
        func_800C4764(D_801A6418, 0, 0x80);
    }
    arg0->unk22 -= 50;
    arg0->unk24 += 200;
    if (arg0->unkC > 64) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

void func_801A2608(s16 arg0, s16 arg1, MATRIX *arg2) {
    s32 *words = (s32 *)arg2;
    s32 i;
    s32 sine;
    s32 cosine;

    // The match needs the count to go down.
    for (i = 5; i != 0; i--) {
        *words++ = 0;
    }
    sine = rsin(arg0);
    cosine = rcos(arg0);
    arg2->m[2][0] = sine;
    arg2->m[0][0] = cosine;
    arg2->m[1][1] = arg1;
    arg2->m[0][2] = -sine;
    arg2->m[2][2] = cosine;
}

static void func_801A268C(func_801A268C_arg0 *arg0) {
    SVECTOR *vert = &arg0->unk8[2];
    s32 max = vert->vz;
    s32 min = max;
    s32 left;

    left = arg0->unk4 - 1;
    // The match needs both loops to count down.
    do {
        if (vert->vz < min) {
            min = vert->vz;
        } else if (max < vert->vz) {
            max = vert->vz;
        }
        vert->vx += vert->vx >> 2;
        vert->vy += vert->vy >> 2;
        vert++;
    } while (--left != 0);
    max -= min;
    vert = arg0->unk8;
    left = arg0->unk4;
    do {
        vert->pad = (vert->vz << 12) / max;
        vert++;
    } while (--left != 0);
}

static s32 func_801A273C(func_801A273C_arg0 *arg0) {
    func_801A208C_arg0 *task;
    BattleEffectSlot *slot;
    s32 beamRunning;
    s32 targetsRunning;
    s32 spritesRunning;
    s32 i;
    s32 j;
    u8 part;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801DB4E4 = D_801DB530->unkF28[0];
    } else {
        arg0->unk10 = 1;
        D_801DB4E4 = D_801DB530->unkF28[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A6574, D_801DB530->unk9CC, sizeof(func_801A208C_arg0), D_801AA598_UNK9CC_COUNT);
            func_800B2A00(&D_801A6564, D_801DB530->unk600, sizeof(func_801A1BF0_arg0), D_801AA598_UNK600_COUNT);
            func_800B2A00(&D_801A6554, D_801DB530->unk0, sizeof(func_801A1B30_arg0), D_801AA598_UNK0_COUNT);
            task = func_800B2A84(&D_801A6574, func_801A208C);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A208C_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            task->unkE = D_801DB4C0->anims->unk010;
            task->unk20 = 0;
            for (i = 0; i < task->unkE; i++) {
                task->unk1C[i] = i;
                task->unk10[i] = &D_800EF2D0[D_801DB4C0->anims->parts[i].half[0].unk0];
                task->unk20 += task->unk10[i]->pos.vz;
            }
            task->unk20 /= task->unkE;
            for (i = 0; i < task->unkE - 1; i++) {
                for (j = i + 1; j < task->unkE; j++) {
                    if (task->unk10[i]->pos.vx > task->unk10[j]->pos.vx) {
                        slot = task->unk10[i];
                        task->unk10[i] = task->unk10[j];
                        task->unk10[j] = slot;
                        part = task->unk1C[i];
                        task->unk1C[i] = task->unk1C[j];
                        task->unk1C[j] = part;
                    }
                }
            }
            func_801A268C((func_801A268C_arg0 *)D_801A2CF8);
            func_801A268C((func_801A268C_arg0 *)D_801A4178);
        }
    }
    if (arg0->unkF != 0) {
        beamRunning = func_800B2B68(&D_801A6574);
        targetsRunning = func_800B2B68(&D_801A6564);
        spritesRunning = func_800B2B68(&D_801A6554);
        if (arg0->unkF != 0 && beamRunning == 0 && targetsRunning == 0 && spritesRunning == 0) {
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A2A48(EffectAnimSet *arg0) {
    func_801A273C_arg0 *task;

    func_800BB084(&D_801AA598);
    D_801DB530 = &D_801AA598;
    D_801DB4C0 = arg0;
    D_801DB4C4 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A6584, &D_801DB4D0, sizeof(D_801DB4D0), 1);
    task = func_800B2A84(&D_801A6584, func_801A273C);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801A6274);
    return &D_801A6584;
}
