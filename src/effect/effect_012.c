/**
 * @file effect_012.c
 * @brief Blade Shot
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_012.h"
#include "effect/effect_012_0860.h"
#include "effect/lib/emit_common.h"
#include "psxsdk/inline_c.h"

// The packets have the shape of a POLY_G3 and a POLY_G4, but each colour is written as one word with its code byte, which the
// SDK's separate bytes can't express.
typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb0;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ u32 rgb1;
    /** 0x10 */ u16 x1;
    /** 0x12 */ u16 y1;
    /** 0x14 */ u32 rgb2;
    /** 0x18 */ u16 x2;
    /** 0x1A */ u16 y2;
} func_801A0020_packet;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb0;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ u32 rgb1;
    /** 0x10 */ u16 x1;
    /** 0x12 */ u16 y1;
    /** 0x14 */ u32 rgb2;
    /** 0x18 */ u16 x2;
    /** 0x1A */ u16 y2;
    /** 0x1C */ u32 rgb3;
    /** 0x20 */ u16 x3;
    /** 0x22 */ u16 y3;
} func_801A03AC_packet;

void *func_801A0020(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, void *arg3);

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    return func_801A2228(arg0);
}

#ifdef NON_MATCHING
void *func_801A0020(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudTri *entry;
    func_801A0020_packet *tri;
    s32 *cursor;
    s32 *next;
    s32 *verts;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk20;
    verts = arg0->unk04;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk20 = next;
    entry = (EffectEmitGouraudTri *)next;
    for (i = 0, tri = arg3; i < count; i++, entry++) {
        arg0->unk34[0] = *(SVECTOR *)&verts[entry->idx0];
        arg0->unk34[1] = *(SVECTOR *)&verts[entry->idx1];
        arg0->unk34[2] = *(SVECTOR *)&verts[entry->idx2];
        gte_ldv3(&arg0->unk34[0], &arg0->unk34[1], &arg0->unk34[2]);
        gte_rtpt();
        setlen(tri, 6);
        tri->rgb0 = entry->colour0;
        gte_stflg(&arg0->unk30);
        if (arg0->unk30 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        gte_nclip();
        reject = 0;
        gte_stopz(&arg0->unk24);
        if (arg0->unk24 < 0 && !(arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK20)) {
            continue;
        }
        gte_stsxy3(&tri->x0, &tri->x1, &tri->x2);
        gte_avsz3();
        if (tri->x0 >= EFFECT_EMIT_CLIP_X) {
            reject = EFFECT_CLIP_X0;
        }
        if (tri->x1 >= EFFECT_EMIT_CLIP_X) {
            reject |= EFFECT_CLIP_X1;
        }
        if (tri->x2 >= EFFECT_EMIT_CLIP_X) {
            reject |= EFFECT_CLIP_X2;
        }
        if (tri->y0 >= EFFECT_EMIT_CLIP_Y) {
            reject |= EFFECT_CLIP_Y0;
        }
        if (tri->y1 >= EFFECT_EMIT_CLIP_Y) {
            reject |= EFFECT_CLIP_Y1;
        }
        if (tri->y2 >= EFFECT_EMIT_CLIP_Y) {
            reject |= EFFECT_CLIP_Y2;
        }
        gte_stotz(&arg0->unk2C);
        if ((reject & EFFECT_CLIP_TRI_X) == EFFECT_CLIP_TRI_X || (reject & EFFECT_CLIP_TRI_Y) == EFFECT_CLIP_TRI_Y) {
            continue;
        }
        arg0->unk2C -= 8;
        if (arg0->unk2C > 0) {
            gte_SetFarColor(arg0->unk08.bytes.bgR, arg0->unk08.bytes.bgG, arg0->unk08.bytes.bgB);
            gte_ldrgb3(&entry->colour1, &entry->colour2, &tri->rgb0);
            gte_lddp(arg0->depth);
            gte_dpct();
            gte_strgb3(&tri->rgb1, &tri->rgb2, &tri->rgb0);
            addPrim(&arg1[arg0->unk2C >> arg2], tri);
            tri++;
        }
    }
    arg0->unk20 = (s32 *)entry;
    return tri;
}
#else
INCLUDE_ASM("asm/ovl/effect_012/nonmatchings/effect_012", func_801A0020);
#endif

static void *func_801A03AC(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudQuad *entry;
    func_801A03AC_packet *quad;
    s32 *cursor;
    s32 *next;
    s32 *verts;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk20;
    verts = arg0->unk04;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk20 = next;
    entry = (EffectEmitGouraudQuad *)next;
    for (i = 0, quad = arg3; i < count; i++, entry++) {
        gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[entry->idx2]);
        gte_rtpt();
        setlen(quad, 8);
        quad->rgb0 = entry->colour0;
        gte_stflg(&arg0->unk30);
        if (arg0->unk30 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        gte_nclip();
        reject = 0;
        gte_stopz(&arg0->unk24);
        if (arg0->unk24 < 0 && !(arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK20)) {
            continue;
        }
        gte_stsxy3(&quad->x0, &quad->x1, &quad->x2);
        gte_ldv0(&verts[entry->idx3]);
        gte_rtps();
        if (quad->x0 >= EFFECT_EMIT_CLIP_X) {
            reject = EFFECT_CLIP_X0;
        }
        if (quad->x1 >= EFFECT_EMIT_CLIP_X) {
            reject |= EFFECT_CLIP_X1;
        }
        if (quad->x2 >= EFFECT_EMIT_CLIP_X) {
            reject |= EFFECT_CLIP_X2;
        }
        if (quad->y0 >= EFFECT_EMIT_CLIP_Y) {
            reject |= EFFECT_CLIP_Y0;
        }
        if (quad->y1 >= EFFECT_EMIT_CLIP_Y) {
            reject |= EFFECT_CLIP_Y1;
        }
        if (quad->y2 >= EFFECT_EMIT_CLIP_Y) {
            reject |= EFFECT_CLIP_Y2;
        }
        gte_stsxy(&quad->x3);
        gte_avsz4();
        if (quad->x3 >= EFFECT_EMIT_CLIP_X) {
            reject |= EFFECT_CLIP_X3;
        }
        if (quad->y3 >= EFFECT_EMIT_CLIP_Y) {
            reject |= EFFECT_CLIP_Y3;
        }
        if ((reject & EFFECT_CLIP_QUAD_X) == EFFECT_CLIP_QUAD_X || (reject & EFFECT_CLIP_QUAD_Y) == EFFECT_CLIP_QUAD_Y) {
            continue;
        }
        gte_stotz(&arg0->unk2C);
        arg0->unk2C -= 8;
        if (arg0->unk2C > 0) {
            gte_ldrgb3(&entry->colour1, &entry->colour2, &entry->colour3);
            gte_lddp(arg0->depth);
            gte_dpct();
            gte_strgb3(&quad->rgb1, &quad->rgb2, &quad->rgb3);
            gte_ldrgb(&quad->rgb0);
            gte_dpcs();
            gte_strgb(&quad->rgb0);
            addPrim(&arg1[arg0->unk2C >> arg2], quad);
        }
        quad++;
    }
    arg0->unk20 = (s32 *)entry;
    return quad;
}

void *func_801A06D0(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
    arg0->unk04 = arg0->dispatch + 2;
    arg0->unk20 = (s32 *)((u8 *)arg0->dispatch + *arg0->dispatch) + 4;
    if (*arg0->unk20 != 0) {
        arg3 = func_801A0020(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg3 = func_801A03AC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk20++;
    }
    return arg3;
}

void func_801A078C(func_801A078C_mesh **arg0, func_801A078C_mesh *arg1, func_801A078C_mesh *arg2, s32 arg3) {
    SVECTOR *from = arg1->unk8;
    SVECTOR *to = arg2->unk8;
    SVECTOR *out = (*arg0)->unk8;
    s32 left = (*arg0)->unk4;
    s32 weight = ONE - arg3;

    while (--left != -1) {
        gte_lddp(weight);
        gte_ldsv(from);
        gte_gpf1();
        gte_lddp(arg3);
        gte_ldsv(to);
        gte_gpl1();
        gte_stsv(out);
        out++;
        from++;
        to++;
    }
}
