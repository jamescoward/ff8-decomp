/**
 * @file effect_105.c
 * @brief Thundaga
 */
#include "common.h"
#include "effect.h"
#include "effect/effect_105.h"
#include "effect/effect_105_18F0.h"
#include "effect/lib/emit.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/inline_c.h"

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ EffectPrimUV unkC;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ EffectPrimUV unk14;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ EffectPrimUV unk1C;
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
    /** 0x24 */ EffectPrimUV unk24;
} func_801A0020_packet;

typedef struct {
    /** 0x0 */ s32 unk0[3];
    /** 0xC */ s32 unkC[1];
} func_801A0A38_block;

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    return func_801A3F94(arg0);
}

static void *func_801A0020(func_801A0A38_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitTexQuad *entry;
    func_801A0020_packet *quad;
    func_801A0020_packet *prim;
    DR_TWIN *twin;
    u32 *ot;
    s32 *cursor;
    s32 *next;
    s32 *verts;
    s32 count;
    s32 reject;
    s32 i;
    u32 uv;
    s32 u0;
    s32 u1;
    s32 u2;
    s32 u3;

    cursor = arg0->prim.unk20;
    count = *cursor;
    verts = arg0->prim.unk04;
    next = cursor + 1;
    arg0->prim.unk20 = next;
    entry = (EffectEmitTexQuad *)next;
    quad = arg3;
    for (i = 0; i < count; i++, entry++) {
        gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[entry->idx2]);
        gte_rtpt();
        setlen(quad, 9);
        quad->unk4 = entry->colour;
        quad->unkC.word = entry->uv0;
        quad->unk14.word = entry->uv1;
        uv = entry->uv23;
        quad->unk1C.word = uv;
        quad->unk24.word = uv >> 16;
        gte_stflg(&arg0->prim.unk30);
        if (!(arg0->prim.unk30 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            reject = 0;
            gte_stsxy3(&quad->unk8, &quad->unk10, &quad->unk18);
            gte_ldv0(&verts[entry->idx3]);
            gte_rtps();
            if (quad->unk8 >= EFFECT_EMIT_CLIP_X) {
                reject = EFFECT_CLIP_X0;
            }
            if (quad->unk10 >= EFFECT_EMIT_CLIP_X) {
                reject |= EFFECT_CLIP_X1;
            }
            if (quad->unk18 >= EFFECT_EMIT_CLIP_X) {
                reject |= EFFECT_CLIP_X2;
            }
            if (quad->unkA >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y0;
            }
            if (quad->unk12 >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y1;
            }
            if (quad->unk1A >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y2;
            }
            gte_stsxy(&quad->unk20);
            gte_avsz4();
            if (quad->unk20 >= EFFECT_EMIT_CLIP_X) {
                reject |= EFFECT_CLIP_X3;
            }
            if (quad->unk22 >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y3;
            }
            if ((reject & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X &&
                (reject & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                gte_stotz(&arg0->prim.unk2C);
                if (arg0->prim.depth != 0) {
                    gte_SetFarColor(arg0->prim.unk08.cv.r, arg0->prim.unk08.cv.g, arg0->prim.unk08.cv.b);
                    gte_ldrgb(&quad->unk4);
                    gte_lddp(arg0->prim.depth);
                    gte_dpcs();
                    gte_strgb(&quad->unk4);
                }
                u0 = quad->unkC.byte[1] + arg0->unk5A;
                u1 = quad->unk14.byte[1] + arg0->unk5A;
                u2 = quad->unk1C.byte[1] + arg0->unk5A;
                u3 = quad->unk24.byte[1] + arg0->unk5A;
                if ((u0 | u1 | u2 | u3) > 0xFF) {
                    quad->unkC.byte[1] = u0 - arg0->unk64.h;
                    quad->unk14.byte[1] = u1 - arg0->unk64.h;
                    quad->unk1C.byte[1] = u2 - arg0->unk64.h;
                    quad->unk24.byte[1] = u3 - arg0->unk64.h;
                } else {
                    quad->unkC.byte[1] = u0;
                    quad->unk14.byte[1] = u1;
                    quad->unk1C.byte[1] = u2;
                    quad->unk24.byte[1] = u3;
                }
                prim = quad;
                quad++;
                twin = (DR_TWIN *)quad;
                quad = (func_801A0020_packet *)(twin + 1);
                ot = &arg1[arg0->prim.unk2C >> arg2];
                setTexWindow(twin, &arg0->unk5C);
                addPrim(ot, twin);
                addPrim(ot, prim);
                twin = (DR_TWIN *)quad;
                quad = (func_801A0020_packet *)(twin + 1);
                setTexWindow(twin, &arg0->unk64);
                addPrim(ot, twin);
            }
        }
    }
    arg0->prim.unk20 = (s32 *)entry;
    return quad;
}

static void *func_801A04F8(func_801A0A38_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudTexQuad *entry;
    EffectGouraudTexQuad *quad;
    EffectGouraudTexQuad *prim;
    DR_TWIN *twin;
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

    cursor = arg0->prim.unk20;
    verts = arg0->prim.unk04;
    count = cursor[0];
    next = cursor + 1;
    arg0->prim.unk20 = next;
    entry = (EffectEmitGouraudTexQuad *)next;
    for (i = 0, quad = arg3; i < count; i++, entry++) {
        gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[entry->idx2]);
        gte_rtpt();
        setlen(quad, 12);
        quad->rgb0 = entry->colour0;
        quad->uv0.word = entry->uv0;
        quad->uv1.word = entry->uv1;
        quad->uv2.word = entry->uv23;
        quad->uv3.word = quad->uv2.word >> 16;
        gte_stflg(&arg0->prim.unk30);
        if (!(arg0->prim.unk30 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            reject = 0;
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
            if ((reject & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X &&
                (reject & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                gte_stotz(&arg0->prim.unk2C);
                if (arg0->prim.depth != 0) {
                    gte_ldfcb(arg0->prim.unk08.cv.r, arg0->prim.unk08.cv.g, arg0->prim.unk08.cv.b);
                    gte_ldrgb3(&entry->colour1, &entry->colour2, &entry->colour3);
                    gte_lddp(arg0->prim.depth);
                    gte_dpct();
                    gte_strgb3(&quad->rgb1, &quad->rgb2, &quad->rgb3);
                    gte_ldrgb(&quad->rgb0);
                    gte_dpcs();
                    gte_strgb(&quad->rgb0);
                } else {
                    quad->rgb1 = entry->colour1;
                    quad->rgb2 = entry->colour2;
                    quad->rgb3 = entry->colour3;
                }
                u0 = quad->uv0.byte[1] + arg0->unk5A;
                u1 = quad->uv1.byte[1] + arg0->unk5A;
                u2 = quad->uv2.byte[1] + arg0->unk5A;
                u3 = quad->uv3.byte[1] + arg0->unk5A;
                if ((u0 | u1 | u2 | u3) > 0xFF) {
                    quad->uv0.byte[1] = u0 - arg0->unk64.w;
                    quad->uv1.byte[1] = u1 - arg0->unk64.w;
                    quad->uv2.byte[1] = u2 - arg0->unk64.w;
                    quad->uv3.byte[1] = u3 - arg0->unk64.w;
                } else {
                    quad->uv0.byte[1] = u0;
                    quad->uv1.byte[1] = u1;
                    quad->uv2.byte[1] = u2;
                    quad->uv3.byte[1] = u3;
                }
                ot = &arg1[arg0->prim.unk2C >> arg2];
                prim = quad;
                quad++;
                twin = (DR_TWIN *)quad;
                quad = (EffectGouraudTexQuad *)(twin + 1);
                setTexWindow(twin, &arg0->unk5C);
                addPrim(ot, twin);
                addPrim(ot, prim);
                twin = (DR_TWIN *)quad;
                quad = (EffectGouraudTexQuad *)(twin + 1);
                setTexWindow(twin, &arg0->unk64);
                addPrim(ot, twin);
            }
        }
    }
    arg0->prim.unk20 = (s32 *)entry;
    return quad;
}

void *func_801A0A38(func_801A0A38_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_801A0A38_block *block = (func_801A0A38_block *)((u8 *)arg0->prim.dispatch + *arg0->prim.dispatch);

    arg0->prim.unk20 = block->unkC;
    arg3 = func_801A0020(arg0, arg1, arg2, arg3);
    arg0->prim.unk20 += 3;
    return func_801A04F8(arg0, arg1, arg2, arg3);
}
