/**
 * @file effect_300_10C8.c
 * @brief Bad Breath (Quistis)
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "effect/effect_300_024C.h"
#include "effect/effect_300_10C8.h"
#include "effect/lib/emit_mode.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"

extern BattleSpriteAnim D_801A4928;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x2];
    /** 0x10 */ SVECTOR unk10;
} func_801A1CEC_arg0;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4[1];
} func_801A2898_arg0_unk4;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ func_801A2898_arg0_unk4 unk4;
} func_801A2898_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s32 unk18[(0x140 - 0x18) / 4];
} func_801A1DAC_arg0; /* 0x140 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ BattleEffectSlot *unk10[4];
    /** 0x20 */ u8 unk20[4];
    /** 0x24 */ s16 unk24;
    /** 0x26 */ s16 unk26;
    /** 0x28 */ s16 unk28;
    /** 0x2A */ s16 unk2A;
    /** 0x2C */ s16 unk2C;
    /** 0x2E */ s16 unk2E;
    /** 0x30 */ s32 unk30;
    /** 0x34 */ SVECTOR unk34;
} func_801A227C_arg0; /* 0x3C */

#define D_801AC37C_UNK0_COUNT 32

#define D_801AC37C_UNK300_COUNT 4

#define D_801AC37C_UNK800_COUNT 1

typedef struct {
    /** 0x0000 */ func_801A1CEC_arg0 unk0[D_801AC37C_UNK0_COUNT];
    /** 0x0300 */ func_801A1DAC_arg0 unk300[D_801AC37C_UNK300_COUNT];
    /** 0x0800 */ func_801A227C_arg0 unk800[D_801AC37C_UNK800_COUNT];
    /** 0x083C */ EffectMesh unk83C[2];
    /** 0x085C */ SVECTOR unk85C[165];
    /** 0x0D84 */ u8 unkD84[2][0x18000];
} D_801AC37C_data;

extern D_801AC37C_data *D_801DD170;

extern DVECTOR D_801A837C[];

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A2918_arg0;

extern func_801A2918_arg0 D_801DD110;

extern BattleEffectSlot *D_801DD104;

extern EffectAnimSet *D_801DD100;

extern D_801AC37C_data D_801AC37C;

extern func_800B2A84_List D_801A8364;

extern u8 D_801A8084[];

extern s32 D_801A4B08[];

extern s32 D_801A5F88[];

extern EffectPoseModel D_801A7408;

extern u8 D_801A81F8[];

extern CVECTOR D_801A8320[4];

extern CVECTOR D_801A8330;

extern func_800B2A84_List D_801A8334;

extern func_800B2A84_List D_801A8344;

extern func_800B2A84_List D_801A8354;

extern SVECTOR D_801A8374;

extern func_800B3B54_arg2 D_801A2DB4;

extern MATRIX D_801DD130;

s32 func_801A2918(func_801A2918_arg0 *arg0);

typedef struct {
    /** 0x0 */ s32 unk0[3];
    /** 0xC */ s32 unkC[1]; // variable length
} func_801A1BE0_block;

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
} func_801A1BE0_arg0; /* 0x5C */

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
} func_801A10C8_packet;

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
} func_801A15D8_packet;

void *func_801A10C8(func_801A1BE0_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
void *func_801A15D8(func_801A1BE0_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
static POLY_F4 *func_801A21C8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, POLY_F4 *arg7);
static void func_801A1F34(func_801A2898_arg0 *arg0, s32 arg1);

#ifdef NON_MATCHING
void *func_801A10C8(func_801A1BE0_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitTexQuad *entry;
    func_801A10C8_packet *prim;
    func_801A10C8_packet *poly;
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
            prim = (func_801A10C8_packet *)(window + 1);
            ot = &arg1[arg0->unk30 >> arg2];
            setTexWindow(window, &arg0->unk10);
            addPrim(ot, window);
            tpage = (DR_TPAGE *)prim;
            prim = (func_801A10C8_packet *)(tpage + 1);
            setDrawTPage(tpage, 0, 1, getTPage(0, 1, 0, 0));
            addPrim(ot, tpage);
            addPrim(ot, poly);
            window = (DR_TWIN *)prim;
            prim = (func_801A10C8_packet *)(window + 1);
            setTexWindow(window, &arg0->unk18);
            addPrim(ot, window);
        }
    }
    arg0->unk24 = (s32 *)entry;
    return prim;
}
#else
INCLUDE_ASM("asm/ovl/effect_300/nonmatchings/effect_300_10C8", func_801A10C8);
#endif

#ifdef NON_MATCHING
void *func_801A15D8(func_801A1BE0_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudTexQuad *entry;
    func_801A15D8_packet *prim;
    func_801A15D8_packet *poly;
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
            prim = (func_801A15D8_packet *)(window + 1);
            ot = &arg1[arg0->unk30 >> arg2];
            setTexWindow(window, &arg0->unk10);
            addPrim(ot, window);
            tpage = (DR_TPAGE *)prim;
            prim = (func_801A15D8_packet *)(tpage + 1);
            setDrawTPage(tpage, 0, 1, getTPage(0, 1, 0, 0));
            addPrim(ot, tpage);
            addPrim(ot, poly);
            window = (DR_TWIN *)prim;
            prim = (func_801A15D8_packet *)(window + 1);
            setTexWindow(window, &arg0->unk18);
            addPrim(ot, window);
        }
    }
    arg0->unk24 = (s32 *)entry;
    return prim;
}
#else
INCLUDE_ASM("asm/ovl/effect_300/nonmatchings/effect_300_10C8", func_801A15D8);
#endif

void *func_801A1BE0(func_801A1BE0_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_801A1BE0_block *block = (func_801A1BE0_block *)((u8 *)arg0->unk0 + *arg0->unk0);

    arg0->unk24 = block->unkC;
    arg3 = func_801A10C8(arg0, arg1, arg2, arg3);
    arg0->unk24 += 3;
    return func_801A15D8(arg0, arg1, arg2, arg3);
}

void func_801A1C5C(s32 arg0) {
    s32 i;

    for (i = 0; i < 3; i++) {
        BattleEffectSlot *slot = &D_800EF2D0[i];

        if ((slot->flags & BATTLE_SLOT_FLAG_UNK02) &&
            !(slot->unk8 & (BATTLE_SLOT_UNK8_FLAG_UNK01 | BATTLE_SLOT_UNK8_FLAG_UNK02)) && slot != D_801DD104) {
            func_800C2AB0(slot, arg0);
        }
    }
}

static s32 func_801A1CEC(func_801A1CEC_arg0 *arg0) {
    BattleSpritePrim *prim = func_800B3698(sizeof(BattleSpritePrim));
    void *head;

    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    prim->anim = &D_801A4928;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    head = D_801DD124;
    D_801DD124 = func_800C9E10(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk10.vy -= 16;
    return ++arg0->unkC > 17 ? 2 : 0;
}

static s32 func_801A1DAC(func_801A1DAC_arg0 *arg0) {
    func_801A0350_arg2 req;
    BattleEffectSlot *slot;
    func_801A1CEC_arg0 *task;

    slot = &D_800EF2D0[arg0->unkF];
    req.unk0 = arg0->unk10;
    req.unk8.vx = req.unk8.vy = req.unk8.vz = (slot->unk026 >> 2) + 0x200;
    req.unk18 = D_801DD170->unk85C;
    effectPoseWalk(arg0->unk18, func_801A0350, (EffectDrawRequest *)&req);
    if (arg0->unkC < 9) {
        task = func_800B2A84(&D_801A8334, func_801A1CEC);
        if (task != NULL) {
            func_800B3960(slot, (rand() * slot->unk060.mesh->skeleton->count) >> 15, 0, &task->unk10);
            task->unkC = 0;
            task->unk10.pad = (rand() & 0x1FF) + 0x400;
        }
    }
    if (arg0->unkC == 30) {
        func_800BFE1C(&D_801DD100->anims->parts[arg0->unkE]);
    }
    arg0->unkC++;
    return (arg0->unkC > 36) * 2;
}

static void func_801A1F34(func_801A2898_arg0 *arg0, s32 arg1) {
    func_801A2898_arg0_unk4 *part;
    SVECTOR *vertex;
    SVECTOR *out;
    DVECTOR *entry;
    s32 scale;
    s32 count;

    part = &arg0->unk4;
    arg0 = (func_801A2898_arg0 *)part; // The match needs the stepped pointer stored in arg0: reading part directly folds the offset into the field address.
    vertex = part->unk4;
    count = part->unk0;
    out = D_801DD170->unk85C;
    // The match needs the count to go down.
    do {
        gte_ldv0(vertex);
        gte_rt();
        gte_stsv(out);
        scale = D_801A837C[(vertex->pad & 0xFFE) >> 1].vx >> 4;
        entry = &D_801A837C[(vertex->pad * 2 + arg1) & 0xFFF];
        out->vy -= (entry->vx * scale) >> 12;
        out->vx += (entry->vy * scale) >> 12;
        vertex++;
        out++;
        count--;
    } while (count != 0);
}

void func_801A2018(SVECTOR *arg0, SVECTOR *arg1) {
    MATRIX m;
    EffectJoint *joints = D_801DD104->unk060.mesh->skeleton->joints;

    func_800BC420(&D_801DD104->unk060);
    CompMatrix(&D_801DD104->mtx, &joints[arg0->pad].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stsv(arg1);
}

POLY_F4 *func_801A210C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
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

static POLY_F4 *func_801A21C8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, POLY_F4 *arg7) {
    if (arg0 < arg4) {
        return func_801A210C(arg1, arg2, arg3, ((arg0 + 1) << 12) / arg4, arg7);
    }
    if (arg0 >= arg5 + arg4) {
        return func_801A210C(arg1, arg2, arg3, ONE - ((arg0 + 1 - (arg5 + arg4)) << 12) / arg6, arg7);
    }
    return func_801A210C(arg1, arg2, arg3, ONE, arg7);
}

static s32 func_801A227C(func_801A227C_arg0 *arg0) {
    MATRIX m;
    MATRIX scale;
    VECTOR unused; // never used, but the stack frame only matches the original with it
    SVECTOR pos;
    VECTOR dir;
    func_801A1BE0_arg0 *work;
    func_801A1DAC_arg0 *task;
    BattleEffectSlot *slot;
    CVECTOR *colour;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 length;
    s32 step;
    s32 index;
    u32 time;

    func_801A2018(&D_801A8374, &arg0->unk34);
    time = arg0->unkC - 8;
    if (time < 50) {
        work = func_800B3698(sizeof(func_801A1BE0_arg0));
        D_801DD124 = func_801A21C8(time, 0x40, 0x40, 0, 14, 22, 14, D_801DD124);
        effectMatrixSetRotZ(arg0->unk2A, &m);
        SetRotMatrix(&m);
        gte_ldtr0();
        func_801A1F34((func_801A2898_arg0 *)D_801A4B08, arg0->unk2C);
        pos.vx = rcos((time << 11) / 50) * arg0->unk24 >> 12;
        pos.vy = arg0->unk28;
        pos.vz = arg0->unk26;
        if (arg0->unk2E < arg0->unkE && pos.vx - 300 <= arg0->unk10[arg0->unk2E]->pos.vx) {
            task = func_800B2A84(&D_801A8344, func_801A1DAC);
            if (task != NULL) {
                slot = arg0->unk10[arg0->unk2E];
                task->unkC = 0;
                task->unkE = arg0->unk20[arg0->unk2E];
                task->unkF = slot - D_800EF2D0;
                func_800C6DEC(slot, &task->unk10);
                task->unk10.vy = slot->pos.vy + slot->unk092 / 2;
                effectPoseInit(&D_801A7408, task->unk18, sizeof(task->unk18));
            }
            arg0->unk2E++;
        }
        dx = pos.vx - arg0->unk34.vx;
        dy = pos.vy - arg0->unk34.vy;
        dz = pos.vz - arg0->unk34.vz;
        length = SquareRoot0(dx * dx + dy * dy + dz * dz) + 0x200;
        arg0->unk30 = length;
        scale.m[2][2] = length;
        scale.m[0][0] = scale.m[1][1] = ONE;
        scale.m[0][1] = scale.m[0][2] = scale.m[1][0] = scale.m[1][2] = scale.m[2][0] = scale.m[2][1] = 0;
        step = time << 10;
        colour = &work->unk4;
        index = (step >> 12) % 3;
        step &= 0xFFF;
        LoadAverageCol((u8 *)&D_801A8320[index], (u8 *)&D_801A8320[index + 1], ONE - step, step, (u8 *)colour);
        if (time < 16) {
            scale.m[2][2] = (scale.m[2][2] * rsin((time << 10) / 16)) >> 12;
        }
        if (time < 8) {
            s32 weight = rsin((time << 10) >> 3);

            LoadAverageCol((u8 *)&D_801A8330, (u8 *)colour, ONE - weight, weight, (u8 *)colour);
        } else if (time >= 35) {
            s32 weight = rsin(((time - 34) << 10) / 16);

            LoadAverageCol((u8 *)&D_801A8330, (u8 *)colour, weight, ONE - weight, (u8 *)colour);
        }
        dir.vx = dx;
        dir.vy = dy;
        dir.vz = -dz;
        func_800B51F8(&dir, &m);
        MulMatrix(&m, &scale);
        m.t[0] = arg0->unk34.vx;
        m.t[1] = arg0->unk34.vy;
        m.t[2] = arg0->unk34.vz;
        CompMatrix(&D_800F02C8, &m, &D_801DD130);
        SetRotMatrix(&D_801DD130);
        SetTransMatrix(&D_801DD130);
        work->unk10.x = work->unk10.y = 0;
        work->unk10.w = work->unk10.h = 256;
        work->unk18.x = 0;
        work->unk18.y = 0;
        work->unk18.w = 128;
        work->unk18.h = 256;
        work->unkC = (time * 10) & 0x7F;
        work->unk0 = D_801A4B08;
        work->unk20 = (s32 *)D_801DD170->unk85C;
        D_801DD124 = func_801A1BE0(work, D_800FA5E8->ot, 2, D_801DD124);
        effectMatrixSetRotZ(-arg0->unk2A, &m);
        SetRotMatrix(&m);
        gte_ldtr0();
        func_801A1F34((func_801A2898_arg0 *)D_801A5F88, arg0->unk2C + 0x400);
        SetRotMatrix(&D_801DD130);
        SetTransMatrix(&D_801DD130);
        work->unk0 = D_801A5F88;
        D_801DD124 = func_801A1BE0(work, D_800FA5E8->ot, 2, D_801DD124);
        func_800B36B8(sizeof(func_801A1BE0_arg0));
        if (time == 0) {
            func_801A1C5C(2);
        } else if (time == 49) {
            func_801A1C5C(1);
        }
    }
    if (arg0->unkC == 10) {
        func_800C4764(D_801A81F8, 0, 0x80);
    }
    arg0->unk2A -= 50;
    arg0->unk2C += 200;
    if (arg0->unkC > 57) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

void func_801A2814(s16 arg0, s16 arg1, MATRIX *arg2) {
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

void func_801A2898(func_801A2898_arg0 *arg0) {
    SVECTOR *v = &arg0->unk4.unk4[2];
    s32 max = v->vz;
    s32 min = max;
    s32 i = arg0->unk4.unk0 - 1;

    do {
        if (v->vz < min) {
            min = v->vz;
        } else if (v->vz > max) {
            max = v->vz;
        }
        i--;
        v++;
    } while (i != 0);
    max -= min;
    i = arg0->unk4.unk0;
    v = arg0->unk4.unk4;
    do {
        v->pad = (v->vz << 12) / max;
        i--;
        v++;
    } while (i != 0);
}

s32 func_801A2918(func_801A2918_arg0 *arg0) {
    SVECTOR pos;
    func_801A227C_arg0 *task;
    BattleEffectSlot *slot;
    s32 beamRunning;
    s32 targetsRunning;
    s32 spritesRunning;
    s32 i;
    s32 j;
    u8 part;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801DD124 = D_801DD170->unkD84[0];
    } else {
        arg0->unk10 = 1;
        D_801DD124 = D_801DD170->unkD84[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A8354, D_801DD170->unk800, sizeof(func_801A227C_arg0), D_801AC37C_UNK800_COUNT);
            func_800B2A00(&D_801A8344, D_801DD170->unk300, sizeof(func_801A1DAC_arg0), D_801AC37C_UNK300_COUNT);
            func_800B2A00(&D_801A8334, D_801DD170->unk0, sizeof(func_801A1CEC_arg0), D_801AC37C_UNK0_COUNT);
            task = func_800B2A84(&D_801A8354, func_801A227C);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A227C_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            task->unkE = D_801DD100->anims->unk010;
            task->unk24 = 0x700;
            task->unk26 = 0;
            task->unk28 = 0;
            for (i = 0; i < task->unkE; i++) {
                task->unk20[i] = i;
                task->unk10[i] = &D_800EF2D0[D_801DD100->anims->parts[i].half[0].unk0];
                func_800C6DEC(task->unk10[i], &pos);
                pos.vx = ABS(pos.vx);
                if (task->unk24 < pos.vx) {
                    task->unk24 = pos.vx;
                }
                task->unk26 += pos.vz;
                task->unk28 += pos.vy;
            }
            task->unk24 += 0x100;
            task->unk26 /= task->unkE;
            task->unk28 /= task->unkE;
            for (i = 0; i < task->unkE - 1; i++) {
                for (j = i + 1; j < task->unkE; j++) {
                    if (task->unk10[i]->pos.vx < task->unk10[j]->pos.vx) {
                        slot = task->unk10[i];
                        task->unk10[i] = task->unk10[j];
                        task->unk10[j] = slot;
                        part = task->unk20[i];
                        task->unk20[i] = task->unk20[j];
                        task->unk20[j] = part;
                    }
                }
            }
            func_801A2898((func_801A2898_arg0 *)D_801A4B08);
            func_801A2898((func_801A2898_arg0 *)D_801A5F88);
            func_800B3B54(D_801DD104, D_801DD170->unk83C, &D_801A2DB4);
            func_800C2AB0(D_801DD104, 1);
        }
    }
    if (arg0->unkF != 0) {
        beamRunning = func_800B2B68(&D_801A8354);
        targetsRunning = func_800B2B68(&D_801A8344);
        spritesRunning = func_800B2B68(&D_801A8334);
        if (arg0->unkF != 0 && beamRunning == 0 && targetsRunning == 0 && spritesRunning == 0) {
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A2CE4(EffectAnimSet *arg0) {
    func_801A2918_arg0 *task;

    func_800BB084(&D_801AC37C);
    D_801DD170 = &D_801AC37C;
    D_801DD100 = arg0;
    D_801DD104 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A8364, &D_801DD110, sizeof(D_801DD110), 1);
    task = func_800B2A84(&D_801A8364, func_801A2918);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801A8084);
    return &D_801A8364;
}
