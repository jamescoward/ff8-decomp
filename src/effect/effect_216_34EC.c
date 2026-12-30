/**
 * @file effect_216_34EC.c
 * @brief Different Beat (Zell's Finisher)
 */
#include "common.h"

#include "effect.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/inline_c.h"
#include "effect/gte_ldv3_block.h"
#include "effect/lib/emit.h"
#include "effect/effect_216_34EC.h"

EffectTri *func_801A34EC(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head) {
    EffectEmitTri *entry;
    EffectTri *out;
    POLY_F3 *flat;
    DR_TPAGE *mode;
    u32 *slot;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;
    s32 idx0;
    s32 idx1;
    s32 idx2;

    cursor = prim->cursor;
    verts = prim->verts;
    count = cursor[0];
    next = cursor + 1;
    prim->cursor = next;
    entry = (EffectEmitTri *)next;
    for (i = 0, out = (EffectTri *)head; i < count; i++, entry++) {
        idx0 = entry->idx0;
        idx1 = entry->idx1;
        idx2 = entry->idx2;
        gte_ldv3_block(&verts[idx0], &verts[idx1], &verts[idx2]);
        gte_rtpt();
        setlen(out, 4);
        out->rgb = entry->colour;
        if (prim->flags & EFFECT_EMIT_SEMITRANS) {
            out->rgb |= EFFECT_PRIM_CODE(2);
        }
        if (prim->flags & EFFECT_EMIT_OPAQUE) {
            out->rgb &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&prim->gteFlag);
        if (!(prim->gteFlag & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&prim->nclip);
            if (prim->nclip >= 0 || (prim->flags & EFFECT_EMIT_TWO_SIDED)) {
                gte_stsxy3(&out->x0, &out->x1, &out->x2);
                gte_avsz3();
                if (out->x0 >= EFFECT_EMIT_CLIP_X) {
                    reject = EFFECT_CLIP_X0;
                }
                if (out->x1 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X1;
                }
                if (out->x2 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X2;
                }
                if (out->y0 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y0;
                }
                if (out->y1 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y1;
                }
                if (out->y2 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y2;
                }
                if ((reject & EFFECT_CLIP_TRI_X) != EFFECT_CLIP_TRI_X && (reject & EFFECT_CLIP_TRI_Y) != EFFECT_CLIP_TRI_Y) {
                    gte_stotz(&prim->otz);
                    prim->otz += prim->unk018;
                    if (prim->otz < 0) {
                        prim->otz = 0;
                    }
                    slot = &ot[prim->otz >> otShift];
                    if (prim->flags & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&out->rgb);
                        gte_lddp(prim->depth);
                        gte_dpcs();
                        gte_strgb(&out->rgb);
                        setSemiTrans((POLY_F3 *)out, 1);
                        addPrim(slot, out);
                        out++;
                        mode = (DR_TPAGE *)out;
                        out = (EffectTri *)(mode + 1);
                        setDrawTPage(mode, 0, 1, getTPage(0, 1, 0, 0));
                        addPrim(slot, mode);
                        flat = (POLY_F3 *)out;
                        out = (EffectTri *)(flat + 1);
                        gte_stsxy3(&flat->x0, &flat->x1, &flat->x2);
                        flat->r0 = flat->g0 = flat->b0 = 0x80 - (prim->depth >> 5);
                        setlen(flat, 4);
                        setcode(flat, 0x22);
                        addPrim(slot, flat);
                        mode = (DR_TPAGE *)out;
                        out = (EffectTri *)(mode + 1);
                        setDrawTPage(mode, 0, 1, getTPage(0, 2, 0, 0));
                        addPrim(slot, mode);
                    } else {
                        addPrim(slot, out);
                        out++;
                    }
                }
            }
        }
    }
    prim->cursor = (s32 *)entry;
    return (EffectTri *)out;
}

EffectTri *func_801A392C(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head) {
    EffectEmitQuad *entry;
    EffectQuad *out;
    POLY_F4 *flat;
    DR_TPAGE *mode;
    u32 *slot;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;

    cursor = prim->cursor;
    verts = prim->verts;
    count = cursor[0];
    next = cursor + 1;
    prim->cursor = next;
    entry = (EffectEmitQuad *)next;
    for (i = 0, out = (EffectQuad *)head; i < count; i++, entry++) {
        gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[entry->idx2]);
        gte_rtpt();
        setlen(out, 5);
        out->rgb = entry->colour;
        if (prim->flags & EFFECT_EMIT_SEMITRANS) {
            out->rgb |= EFFECT_PRIM_CODE(2);
        }
        if (prim->flags & EFFECT_EMIT_OPAQUE) {
            out->rgb &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&prim->gteFlag);
        if (!(prim->gteFlag & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&prim->nclip);
            if (prim->nclip >= 0 || (prim->flags & EFFECT_EMIT_TWO_SIDED)) {
                gte_stsxy3(&out->x0, &out->x1, &out->x2);
                gte_ldv0(&verts[entry->idx3]);
                gte_rtps();
                if (out->x0 >= EFFECT_EMIT_CLIP_X) {
                    reject = EFFECT_CLIP_X0;
                }
                if (out->x1 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X1;
                }
                if (out->x2 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X2;
                }
                if (out->y0 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y0;
                }
                if (out->y1 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y1;
                }
                if (out->y2 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y2;
                }
                gte_stsxy(&out->x3);
                gte_avsz4();
                if (out->x3 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X3;
                }
                if (out->y3 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y3;
                }
                if ((reject & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X && (reject & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                    gte_stotz(&prim->otz);
                    prim->otz += prim->unk018;
                    if (prim->otz < 0) {
                        prim->otz = 0;
                    }
                    slot = &ot[prim->otz >> otShift];
                    if (prim->flags & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&out->rgb);
                        gte_lddp(prim->depth);
                        gte_dpcs();
                        gte_strgb(&out->rgb);
                        prim->unk034 = *(s32 *)&out->x2; // both halves at once
                        setSemiTrans((POLY_F4 *)out, 1);
                        addPrim(slot, out);
                        out++;
                        mode = (DR_TPAGE *)out;
                        out = (EffectQuad *)(mode + 1);
                        setDrawTPage(mode, 0, 1, getTPage(0, 1, 0, 0));
                        addPrim(slot, mode);
                        flat = (POLY_F4 *)out;
                        out = (EffectQuad *)(flat + 1);
                        *(s32 *)&flat->x2 = prim->unk034;
                        gte_stsxy3(&flat->x0, &flat->x1, &flat->x3);
                        flat->r0 = flat->g0 = flat->b0 = 0x80 - (prim->depth >> 5);
                        setlen(flat, 5);
                        setcode(flat, 0x2A);
                        addPrim(slot, flat);
                        mode = (DR_TPAGE *)out;
                        out = (EffectQuad *)(mode + 1);
                        setDrawTPage(mode, 0, 1, getTPage(0, 2, 0, 0));
                        addPrim(slot, mode);
                    } else {
                        addPrim(slot, out);
                        out++;
                    }
                }
            }
        }
    }
    prim->cursor = (s32 *)entry;
    return (EffectTri *)out;
}

EffectTri *func_801A3DD4(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head) {
    EffectEmitTexTri *entry;
    EffectTexTri *out;
    POLY_F3 *flat;
    DR_TPAGE *mode;
    u32 *slot;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;

    cursor = prim->cursor;
    verts = prim->verts;
    count = cursor[0];
    next = cursor + 1;
    prim->cursor = next;
    entry = (EffectEmitTexTri *)next;
    for (i = 0, out = (EffectTexTri *)head; i < count; i++, entry++) {
        gte_ldv3_block(&verts[entry->idx0], &verts[entry->idx1], &verts[(u16)entry->idx2uv2]);
        gte_rtpt();
        setlen(out, 7);
        out->rgb = entry->colour;
        if (prim->flags & EFFECT_EMIT_SEMITRANS) {
            out->rgb |= EFFECT_PRIM_CODE(2);
        }
        if (prim->flags & EFFECT_EMIT_OPAQUE) {
            out->rgb &= ~EFFECT_PRIM_CODE(2);
        }
        out->uv0.word = entry->uv0;
        out->uv1.word = entry->uv1;
        out->uv2.word = entry->idx2uv2 >> 16;
        gte_stflg(&prim->gteFlag);
        if (!(prim->gteFlag & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&prim->nclip);
            if (prim->nclip >= 0 || (prim->flags & EFFECT_EMIT_TWO_SIDED)) {
                gte_stsxy3(&out->x0, &out->x1, &out->x2);
                gte_avsz3();
                if (out->x0 >= EFFECT_EMIT_CLIP_X) {
                    reject = EFFECT_CLIP_X0;
                }
                if (out->x1 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X1;
                }
                if (out->x2 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X2;
                }
                if (out->y0 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y0;
                }
                if (out->y1 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y1;
                }
                if (out->y2 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y2;
                }
                if ((reject & EFFECT_CLIP_TRI_X) != EFFECT_CLIP_TRI_X && (reject & EFFECT_CLIP_TRI_Y) != EFFECT_CLIP_TRI_Y) {
                    gte_stotz(&prim->otz);
                    prim->otz += prim->unk018;
                    if (prim->otz < 0) {
                        prim->otz = 0;
                    }
                    slot = &ot[prim->otz >> otShift];
                    if (prim->flags & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&out->rgb);
                        gte_lddp(prim->depth);
                        gte_dpcs();
                        gte_strgb(&out->rgb);
                        setSemiTrans((POLY_F3 *)out, 1);
                        addPrim(slot, out);
                        out++;
                        flat = (POLY_F3 *)out;
                        out = (EffectTexTri *)(flat + 1);
                        gte_stsxy3(&flat->x0, &flat->x1, &flat->x2);
                        flat->r0 = flat->g0 = flat->b0 = 0x80 - (prim->depth >> 5);
                        setlen(flat, 4);
                        setcode(flat, 0x22);
                        addPrim(slot, flat);
                        mode = (DR_TPAGE *)out;
                        out = (EffectTexTri *)(mode + 1);
                        setDrawTPage(mode, 0, 1, getTPage(0, 2, 0, 0));
                        addPrim(slot, mode);
                    } else {
                        addPrim(slot, out);
                        out++;
                    }
                }
            }
        }
    }
    prim->cursor = (s32 *)entry;
    return (EffectTri *)out;
}

EffectTri *func_801A41D8(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head) {
    EffectEmitTexQuad *entry;
    EffectTexQuad *out;
    POLY_F4 *flat;
    DR_TPAGE *mode;
    u32 *slot;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;
    u32 uv23;

    cursor = prim->cursor;
    verts = prim->verts;
    count = cursor[0];
    next = cursor + 1;
    prim->cursor = next;
    entry = (EffectEmitTexQuad *)next;
    for (i = 0, out = (EffectTexQuad *)head; i < count; i++, entry++) {
        gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[entry->idx2]);
        gte_rtpt();
        setlen(out, 9);
        out->rgb = entry->colour;
        if (prim->flags & EFFECT_EMIT_SEMITRANS) {
            out->rgb |= EFFECT_PRIM_CODE(2);
        }
        if (prim->flags & EFFECT_EMIT_OPAQUE) {
            out->rgb &= ~EFFECT_PRIM_CODE(2);
        }
        out->uv0.word = entry->uv0;
        out->uv1.word = entry->uv1;
        uv23 = entry->uv23;
        out->uv2.word = uv23;
        out->uv3.word = uv23 >> 16;
        gte_stflg(&prim->gteFlag);
        if (!(prim->gteFlag & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&prim->nclip);
            if (prim->nclip >= 0 || (prim->flags & EFFECT_EMIT_TWO_SIDED)) {
                gte_stsxy3(&out->x0, &out->x1, &out->x2);
                gte_ldv0(&verts[entry->idx3]);
                gte_rtps();
                if (out->x0 >= EFFECT_EMIT_CLIP_X) {
                    reject = EFFECT_CLIP_X0;
                }
                if (out->x1 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X1;
                }
                if (out->x2 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X2;
                }
                if (out->y0 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y0;
                }
                if (out->y1 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y1;
                }
                if (out->y2 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y2;
                }
                gte_stsxy(&out->x3);
                gte_avsz4();
                if (out->x3 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X3;
                }
                if (out->y3 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y3;
                }
                if ((reject & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X && (reject & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                    gte_stotz(&prim->otz);
                    prim->otz += prim->unk018;
                    if (prim->otz < 0) {
                        prim->otz = 0;
                    }
                    slot = &ot[prim->otz >> otShift];
                    if (prim->flags & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&out->rgb);
                        gte_lddp(prim->depth);
                        gte_dpcs();
                        gte_strgb(&out->rgb);
                        prim->unk034 = *(s32 *)&out->x2; // both halves at once
                        setSemiTrans((POLY_F4 *)out, 1);
                        addPrim(slot, out);
                        out++;
                        flat = (POLY_F4 *)out;
                        out = (EffectTexQuad *)(flat + 1);
                        *(s32 *)&flat->x2 = prim->unk034;
                        gte_stsxy3(&flat->x0, &flat->x1, &flat->x3);
                        flat->r0 = flat->g0 = flat->b0 = 0x80 - (prim->depth >> 5);
                        setlen(flat, 5);
                        setcode(flat, 0x2A);
                        addPrim(slot, flat);
                        mode = (DR_TPAGE *)out;
                        out = (EffectTexQuad *)(mode + 1);
                        setDrawTPage(mode, 0, 1, getTPage(0, 2, 0, 0));
                        addPrim(slot, mode);
                    } else {
                        addPrim(slot, out);
                        out++;
                    }
                }
            }
        }
    }
    prim->cursor = (s32 *)entry;
    return (EffectTri *)out;
}

EffectTri *func_801A4650(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head) {
    EffectEmitGouraudTri *entry;
    EffectGouraudTri *out;
    POLY_F3 *flat;
    DR_TPAGE *mode;
    u32 *slot;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;

    cursor = prim->cursor;
    verts = prim->verts;
    count = cursor[0];
    next = cursor + 1;
    prim->cursor = next;
    entry = (EffectEmitGouraudTri *)next;
    for (i = 0, out = (EffectGouraudTri *)head; i < count; i++, entry++) {
        gte_ldv3_block(&verts[entry->idx0], &verts[entry->idx1], &verts[entry->idx2]);
        gte_rtpt();
        setlen(out, 6);
        out->rgb0 = entry->colour0;
        if (prim->flags & EFFECT_EMIT_G_SEMITRANS) {
            out->rgb0 |= EFFECT_PRIM_CODE(2);
        }
        if (prim->flags & EFFECT_EMIT_G_OPAQUE) {
            out->rgb0 &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&prim->gteFlag);
        if (!(prim->gteFlag & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&prim->nclip);
            if (prim->nclip >= 0 || (prim->flags & EFFECT_EMIT_G_TWO_SIDED)) {
                gte_stsxy3(&out->x0, &out->x1, &out->x2);
                gte_avsz3();
                if (out->x0 >= EFFECT_EMIT_CLIP_X) {
                    reject = EFFECT_CLIP_X0;
                }
                if (out->x1 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X1;
                }
                if (out->x2 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X2;
                }
                if (out->y0 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y0;
                }
                if (out->y1 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y1;
                }
                if (out->y2 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y2;
                }
                if ((reject & EFFECT_CLIP_TRI_X) != EFFECT_CLIP_TRI_X && (reject & EFFECT_CLIP_TRI_Y) != EFFECT_CLIP_TRI_Y) {
                    gte_stotz(&prim->otz);
                    prim->otz += prim->unk018;
                    if (prim->otz < 0) {
                        prim->otz = 0;
                    }
                    slot = &ot[prim->otz >> otShift];
                    if (prim->flags & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&entry->colour1, &entry->colour2, &out->rgb0);
                        gte_lddp(prim->depth);
                        gte_dpct();
                        gte_strgb3(&out->rgb1, &out->rgb2, &out->rgb0);
                        setSemiTrans((POLY_F3 *)out, 1);
                        addPrim(slot, out);
                        out++;
                        mode = (DR_TPAGE *)out;
                        out = (EffectGouraudTri *)(mode + 1);
                        setDrawTPage(mode, 0, 1, getTPage(0, 1, 0, 0));
                        addPrim(slot, mode);
                        flat = (POLY_F3 *)out;
                        out = (EffectGouraudTri *)(flat + 1);
                        gte_stsxy3(&flat->x0, &flat->x1, &flat->x2);
                        flat->r0 = flat->g0 = flat->b0 = 0x80 - (prim->depth >> 5);
                        setlen(flat, 4);
                        setcode(flat, 0x22);
                        addPrim(slot, flat);
                        mode = (DR_TPAGE *)out;
                        out = (EffectGouraudTri *)(mode + 1);
                        setDrawTPage(mode, 0, 1, getTPage(0, 2, 0, 0));
                        addPrim(slot, mode);
                    } else {
                        out->rgb1 = entry->colour1;
                        out->rgb2 = entry->colour2;
                        addPrim(slot, out);
                        out++;
                    }
                }
            }
        }
    }
    prim->cursor = (s32 *)entry;
    return (EffectTri *)out;
}

EffectTri *func_801A4AC0(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head) {
    EffectEmitGouraudQuad *entry;
    EffectGouraudQuad *out;
    POLY_F4 *flat;
    DR_TPAGE *mode;
    u32 *slot;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;

    cursor = prim->cursor;
    verts = prim->verts;
    count = cursor[0];
    next = cursor + 1;
    prim->cursor = next;
    entry = (EffectEmitGouraudQuad *)next;
    for (i = 0, out = (EffectGouraudQuad *)head; i < count; i++, entry++) {
        gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[entry->idx2]);
        gte_rtpt();
        setlen(out, 8);
        out->rgb0 = entry->colour0;
        if (prim->flags & EFFECT_EMIT_G_SEMITRANS) {
            out->rgb0 |= EFFECT_PRIM_CODE(2);
        }
        if (prim->flags & EFFECT_EMIT_G_OPAQUE) {
            out->rgb0 &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&prim->gteFlag);
        if (!(prim->gteFlag & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&prim->nclip);
            if (prim->nclip >= 0 || (prim->flags & EFFECT_EMIT_G_TWO_SIDED)) {
                gte_stsxy3(&out->x0, &out->x1, &out->x2);
                gte_ldv0(&verts[entry->idx3]);
                gte_rtps();
                if (out->x0 >= EFFECT_EMIT_CLIP_X) {
                    reject = EFFECT_CLIP_X0;
                }
                if (out->x1 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X1;
                }
                if (out->x2 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X2;
                }
                if (out->y0 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y0;
                }
                if (out->y1 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y1;
                }
                if (out->y2 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y2;
                }
                gte_stsxy(&out->x3);
                gte_avsz4();
                if (out->x3 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X3;
                }
                if (out->y3 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y3;
                }
                if ((reject & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X && (reject & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                    gte_stotz(&prim->otz);
                    prim->otz += prim->unk018;
                    if (prim->otz < 0) {
                        prim->otz = 0;
                    }
                    slot = &ot[prim->otz >> otShift];
                    if (prim->flags & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&entry->colour1, &entry->colour2, &entry->colour3);
                        gte_lddp(prim->depth);
                        gte_dpct();
                        gte_strgb3(&out->rgb1, &out->rgb2, &out->rgb3);
                        gte_ldrgb(&out->rgb0);
                        gte_dpcs();
                        gte_strgb(&out->rgb0);
                        prim->unk034 = *(s32 *)&out->x2; // both halves at once
                        setSemiTrans((POLY_F4 *)out, 1);
                        addPrim(slot, out);
                        out++;
                        mode = (DR_TPAGE *)out;
                        out = (EffectGouraudQuad *)(mode + 1);
                        setDrawTPage(mode, 0, 1, getTPage(0, 1, 0, 0));
                        addPrim(slot, mode);
                        flat = (POLY_F4 *)out;
                        out = (EffectGouraudQuad *)(flat + 1);
                        *(s32 *)&flat->x2 = prim->unk034;
                        gte_stsxy3(&flat->x0, &flat->x1, &flat->x3);
                        flat->r0 = flat->g0 = flat->b0 = 0x80 - (prim->depth >> 5);
                        setlen(flat, 5);
                        setcode(flat, 0x2A);
                        addPrim(slot, flat);
                        mode = (DR_TPAGE *)out;
                        out = (EffectGouraudQuad *)(mode + 1);
                        setDrawTPage(mode, 0, 1, getTPage(0, 2, 0, 0));
                        addPrim(slot, mode);
                    } else {
                        out->rgb1 = entry->colour1;
                        out->rgb2 = entry->colour2;
                        out->rgb3 = entry->colour3;
                        addPrim(slot, out);
                        out++;
                    }
                }
            }
        }
    }
    prim->cursor = (s32 *)entry;
    return (EffectTri *)out;
}

EffectTri *func_801A4FC0(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head) {
    EffectEmitGouraudTexTri *entry;
    EffectGouraudTexTri *out;
    POLY_F3 *flat;
    DR_TPAGE *mode;
    u32 *slot;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;
    s32 idx0;
    s32 idx1;
    s32 idx2;

    cursor = prim->cursor;
    verts = prim->verts;
    count = cursor[0];
    next = cursor + 1;
    prim->cursor = next;
    entry = (EffectEmitGouraudTexTri *)next;
    for (i = 0, out = (EffectGouraudTexTri *)head; i < count; i++, entry++) {
        idx0 = entry->idx0;
        idx1 = entry->idx1;
        idx2 = (u16)entry->idx2uv2;
        gte_ldv3_block(&verts[idx0], &verts[idx1], &verts[idx2]);
        gte_rtpt();
        setlen(out, 9);
        out->rgb0 = entry->colour0;
        if (prim->flags & EFFECT_EMIT_G_SEMITRANS) {
            out->rgb0 |= EFFECT_PRIM_CODE(2);
        }
        if (prim->flags & EFFECT_EMIT_G_OPAQUE) {
            out->rgb0 &= ~EFFECT_PRIM_CODE(2);
        }
        out->uv0.word = entry->uv0;
        out->uv1.word = entry->uv1;
        out->uv2.word = entry->idx2uv2 >> 16;
        gte_stflg(&prim->gteFlag);
        if (!(prim->gteFlag & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&prim->nclip);
            if (prim->nclip >= 0 || (prim->flags & EFFECT_EMIT_G_TWO_SIDED)) {
                gte_stsxy3(&out->x0, &out->x1, &out->x2);
                gte_avsz3();
                if (out->x0 >= EFFECT_EMIT_CLIP_X) {
                    reject = EFFECT_CLIP_X0;
                }
                if (out->x1 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X1;
                }
                if (out->x2 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X2;
                }
                if (out->y0 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y0;
                }
                if (out->y1 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y1;
                }
                if (out->y2 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y2;
                }
                if ((reject & EFFECT_CLIP_TRI_X) != EFFECT_CLIP_TRI_X && (reject & EFFECT_CLIP_TRI_Y) != EFFECT_CLIP_TRI_Y) {
                    gte_stotz(&prim->otz);
                    prim->otz += prim->unk018;
                    if (prim->otz < 0) {
                        prim->otz = 0;
                    }
                    slot = &ot[prim->otz >> otShift];
                    if (prim->flags & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&entry->colour1, &entry->colour2, &out->rgb0);
                        gte_lddp(prim->depth);
                        gte_dpct();
                        gte_strgb3(&out->rgb1, &out->rgb2, &out->rgb0);
                        setSemiTrans((POLY_F3 *)out, 1);
                        addPrim(slot, out);
                        out++;
                        flat = (POLY_F3 *)out;
                        out = (EffectGouraudTexTri *)(flat + 1);
                        gte_stsxy3(&flat->x0, &flat->x1, &flat->x2);
                        flat->r0 = flat->g0 = flat->b0 = 0x80 - (prim->depth >> 5);
                        setlen(flat, 4);
                        setcode(flat, 0x22);
                        addPrim(slot, flat);
                        mode = (DR_TPAGE *)out;
                        out = (EffectGouraudTexTri *)(mode + 1);
                        setDrawTPage(mode, 0, 1, getTPage(0, 2, 0, 0));
                        addPrim(slot, mode);
                    } else {
                        out->rgb1 = entry->colour1;
                        out->rgb2 = entry->colour2;
                        addPrim(slot, out);
                        out++;
                    }
                }
            }
        }
    }
    prim->cursor = (s32 *)entry;
    return (EffectTri *)out;
}

EffectTri *func_801A53F8(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head) {
    EffectEmitGouraudTexQuad *entry;
    EffectGouraudTexQuad *out;
    POLY_F4 *flat;
    DR_TPAGE *mode;
    u32 *slot;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;
    u32 uv23;

    cursor = prim->cursor;
    verts = prim->verts;
    count = cursor[0];
    next = cursor + 1;
    prim->cursor = next;
    entry = (EffectEmitGouraudTexQuad *)next;
    for (i = 0, out = (EffectGouraudTexQuad *)head; i < count; i++, entry++) {
        gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[entry->idx2]);
        gte_rtpt();
        setlen(out, 12);
        out->rgb0 = entry->colour0;
        if (prim->flags & EFFECT_EMIT_G_SEMITRANS) {
            out->rgb0 |= EFFECT_PRIM_CODE(2);
        }
        if (prim->flags & EFFECT_EMIT_G_OPAQUE) {
            out->rgb0 &= ~EFFECT_PRIM_CODE(2);
        }
        out->uv0.word = entry->uv0;
        out->uv1.word = entry->uv1;
        uv23 = entry->uv23;
        out->uv2.word = uv23;
        out->uv3.word = uv23 >> 16;
        gte_stflg(&prim->gteFlag);
        if (!(prim->gteFlag & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&prim->nclip);
            if (prim->nclip >= 0 || (prim->flags & EFFECT_EMIT_G_TWO_SIDED)) {
                gte_stsxy3(&out->x0, &out->x1, &out->x2);
                gte_ldv0(&verts[entry->idx3]);
                gte_rtps();
                if (out->x0 >= EFFECT_EMIT_CLIP_X) {
                    reject = EFFECT_CLIP_X0;
                }
                if (out->x1 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X1;
                }
                if (out->x2 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X2;
                }
                if (out->y0 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y0;
                }
                if (out->y1 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y1;
                }
                if (out->y2 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y2;
                }
                gte_stsxy(&out->x3);
                gte_avsz4();
                if (out->x3 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X3;
                }
                if (out->y3 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y3;
                }
                if ((reject & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X && (reject & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                    gte_stotz(&prim->otz);
                    prim->otz += prim->unk018;
                    if (prim->otz < 0) {
                        prim->otz = 0;
                    }
                    slot = &ot[prim->otz >> otShift];
                    if (prim->flags & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&entry->colour1, &entry->colour2, &entry->colour3);
                        gte_lddp(prim->depth);
                        gte_dpct();
                        gte_strgb3(&out->rgb1, &out->rgb2, &out->rgb3);
                        gte_ldrgb(&out->rgb0);
                        gte_dpcs();
                        gte_strgb(&out->rgb0);
                        prim->unk034 = *(s32 *)&out->x2; // both halves at once
                        setSemiTrans((POLY_F4 *)out, 1);
                        addPrim(slot, out);
                        out++;
                        flat = (POLY_F4 *)out;
                        out = (EffectGouraudTexQuad *)(flat + 1);
                        *(s32 *)&flat->x2 = prim->unk034;
                        gte_stsxy3(&flat->x0, &flat->x1, &flat->x3);
                        flat->r0 = flat->g0 = flat->b0 = 0x80 - (prim->depth >> 5);
                        setlen(flat, 5);
                        setcode(flat, 0x2A);
                        addPrim(slot, flat);
                        mode = (DR_TPAGE *)out;
                        out = (EffectGouraudTexQuad *)(mode + 1);
                        setDrawTPage(mode, 0, 1, getTPage(0, 2, 0, 0));
                        addPrim(slot, mode);
                    } else {
                        out->rgb1 = entry->colour1;
                        out->rgb2 = entry->colour2;
                        out->rgb3 = entry->colour3;
                        addPrim(slot, out);
                        out++;
                    }
                }
            }
        }
    }
    prim->cursor = (s32 *)entry;
    return (EffectTri *)out;
}

EffectTri *func_801A58CC(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head) {
    if (!(prim->flags & EFFECT_EMIT_VERTS_SET)) {
        prim->verts = (u32 *)(prim->stream + 2);
    }
    prim->cursor = (s32 *)((u8 *)prim->stream + prim->stream[0]);
    gte_SetFarColor(prim->color.r, prim->color.g, prim->color.b);
    if (*prim->cursor != 0) {
        head = func_801A34EC(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A392C(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A3DD4(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A41D8(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A4650(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A4AC0(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A4FC0(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A53F8(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    return head;
}
