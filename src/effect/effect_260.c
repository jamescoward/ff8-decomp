/**
 * @file effect_260.c
 * @brief Shockwave Pulsar (Quistis)
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_260_53B8.h"
#include "effect.h"
#include "psxsdk/inline_c.h"
#include "effect/lib/emit.h"
#include "effect/effect_260.h"

EffectTri *func_801A3890(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A350C(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A30C8(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A2D04(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A2960(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A2614(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A2238(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A1EB4(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
static EffectTri *func_801A1840(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
static EffectTri *func_801A1480(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
static EffectTri *func_801A10DC(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
static EffectTri *func_801A0DB8(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
static EffectTri *func_801A09D4(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
static EffectTri *func_801A0648(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
static EffectTri *func_801A0308(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
static EffectTri *func_801A0020(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);

static void func_801A0000(s32 arg0) {
    func_801A8468(arg0);
}

static EffectTri *func_801A0020(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head) {
    EffectEmitTri *entry;
    EffectTri *tri;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    cursor = prim->cursor;
    verts = prim->verts;
    count = cursor[0];
    next = cursor + 1;
    prim->cursor = next;
    entry = (EffectEmitTri *)next;
    for (i = 0, tri = head; i < count; i++, entry++) {
        // The do/while (0) makes gcc count these uses of verts as one loop deeper, so
        // verts is given its register before entry and i, as in the original.
        do {
            gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[entry->idx2]);
        } while (0);
        gte_rtpt();
        setlen(tri, 4);
        colour = entry->colour;
        tri->rgb = colour;
        if (prim->flags & EFFECT_EMIT_SEMITRANS) {
            tri->rgb = colour | EFFECT_PRIM_CODE(2);
        }
        if (prim->flags & EFFECT_EMIT_OPAQUE) {
            tri->rgb &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&prim->gteFlag);
        if (!(prim->gteFlag & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&prim->nclip);
            if (prim->nclip >= 0 || (prim->flags & EFFECT_EMIT_TWO_SIDED)) {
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
                if ((reject & EFFECT_CLIP_TRI_X) != EFFECT_CLIP_TRI_X &&
                    (reject & EFFECT_CLIP_TRI_Y) != EFFECT_CLIP_TRI_Y) {
                    gte_stotz(&prim->otz);
                    if (prim->flags & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&tri->rgb);
                        gte_lddp(prim->depth);
                        gte_dpcs();
                        gte_strgb(&tri->rgb);
                    }
                    prim->otz += prim->unk018;
                    if (prim->otz < 0) {
                        prim->otz = 0;
                    }
                    addPrim(&ot[prim->otz >> otShift], tri);
                    tri++;
                }
            }
        }
    }
    prim->cursor = (s32 *)entry;
    return tri;
}

static EffectTri *func_801A0308(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head) {
    EffectEmitQuad *entry;
    EffectQuad *quad;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    cursor = prim->cursor;
    verts = prim->verts;
    count = cursor[0];
    next = cursor + 1;
    prim->cursor = next;
    entry = (EffectEmitQuad *)next;
    for (i = 0, quad = (EffectQuad *)head; i < count; i++, entry++) {
        gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[entry->idx2]);
        gte_rtpt();
        setlen(quad, 5);
        colour = entry->colour;
        quad->rgb = colour;
        if (prim->flags & EFFECT_EMIT_SEMITRANS) {
            quad->rgb = colour | EFFECT_PRIM_CODE(2);
        }
        if (prim->flags & EFFECT_EMIT_OPAQUE) {
            quad->rgb &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&prim->gteFlag);
        if (!(prim->gteFlag & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&prim->nclip);
            if (prim->nclip >= 0 || (prim->flags & EFFECT_EMIT_TWO_SIDED)) {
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
                    gte_stotz(&prim->otz);
                    if (prim->flags & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&quad->rgb);
                        gte_lddp(prim->depth);
                        gte_dpcs();
                        gte_strgb(&quad->rgb);
                    }
                    prim->otz += prim->unk018;
                    if (prim->otz < 0) {
                        prim->otz = 0;
                    }
                    addPrim(&ot[prim->otz >> otShift], quad);
                    quad++;
                }
            }
        }
    }
    prim->cursor = (s32 *)entry;
    return (EffectTri *)quad;
}

static EffectTri *func_801A0648(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head) {
    EffectEmitTexTri *entry;
    EffectTexTri *tri;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    cursor = prim->cursor;
    verts = prim->verts;
    count = cursor[0];
    next = cursor + 1;
    prim->cursor = next;
    entry = (EffectEmitTexTri *)next;
    for (i = 0, tri = (EffectTexTri *)head; i < count; i++, entry++) {
        // The do/while (0) makes gcc count these uses of verts as one loop deeper, so
        // verts is given its register before entry and i, as in the original.
        do {
            gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[(u16)entry->idx2uv2]);
        } while (0);
        gte_rtpt();
        setlen(tri, 7);
        colour = entry->colour;
        tri->rgb = colour;
        if (prim->flags & EFFECT_EMIT_SEMITRANS) {
            tri->rgb = colour | EFFECT_PRIM_CODE(2);
        }
        if (prim->flags & EFFECT_EMIT_OPAQUE) {
            tri->rgb &= ~EFFECT_PRIM_CODE(2);
        }
        tri->uv0.word = entry->uv0;
        tri->uv1.word = entry->uv1;
        tri->uv2.word = entry->idx2uv2 >> 16;
        gte_stflg(&prim->gteFlag);
        if (!(prim->gteFlag & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            if (prim->flags & EFFECT_EMIT_TPAGE_ADD) {
                tri->uv1.h.id = tri->uv1.h.id + prim->tpage;
            } else if (prim->flags & EFFECT_EMIT_TPAGE_SET) {
                tri->uv1.h.id = prim->tpage;
            }
            if (prim->flags & EFFECT_EMIT_CLUT_ADD) {
                tri->uv0.h.id = tri->uv0.h.id + prim->clut;
            } else if (prim->flags & EFFECT_EMIT_CLUT_SET) {
                tri->uv0.h.id = prim->clut;
            }
            reject = 0;
            gte_stopz(&prim->nclip);
            if (prim->nclip >= 0 || (prim->flags & EFFECT_EMIT_TWO_SIDED)) {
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
                if ((reject & EFFECT_CLIP_TRI_X) != EFFECT_CLIP_TRI_X &&
                    (reject & EFFECT_CLIP_TRI_Y) != EFFECT_CLIP_TRI_Y) {
                    gte_stotz(&prim->otz);
                    if (prim->flags & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&tri->rgb);
                        gte_lddp(prim->depth);
                        gte_dpcs();
                        gte_strgb(&tri->rgb);
                    }
                    prim->otz += prim->unk018;
                    if (prim->otz < 0) {
                        prim->otz = 0;
                    }
                    addPrim(&ot[prim->otz >> otShift], tri);
                    tri++;
                }
            }
        }
    }
    prim->cursor = (s32 *)entry;
    return (EffectTri *)tri;
}

static EffectTri *func_801A09D4(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head) {
    EffectEmitTexQuad *entry;
    EffectTexQuad *quad;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    u32 colour;
    u32 uv;
    s32 count;
    s32 reject;
    s32 i;

    cursor = prim->cursor;
    verts = prim->verts;
    count = cursor[0];
    next = cursor + 1;
    prim->cursor = next;
    entry = (EffectEmitTexQuad *)next;
    for (i = 0, quad = (EffectTexQuad *)head; i < count; i++, entry++) {
        gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[entry->idx2]);
        gte_rtpt();
        setlen(quad, 9);
        colour = entry->colour;
        quad->rgb = colour;
        if (prim->flags & EFFECT_EMIT_SEMITRANS) {
            quad->rgb = colour | EFFECT_PRIM_CODE(2);
        }
        if (prim->flags & EFFECT_EMIT_OPAQUE) {
            quad->rgb &= ~EFFECT_PRIM_CODE(2);
        }
        quad->uv0.word = entry->uv0;
        quad->uv1.word = entry->uv1;
        uv = entry->uv23;
        quad->uv2.word = uv;
        quad->uv3.word = uv >> 16;
        gte_stflg(&prim->gteFlag);
        if (!(prim->gteFlag & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            if (prim->flags & EFFECT_EMIT_TPAGE_ADD) {
                quad->uv1.h.id = quad->uv1.h.id + prim->tpage;
            } else if (prim->flags & EFFECT_EMIT_TPAGE_SET) {
                quad->uv1.h.id = prim->tpage;
            }
            if (prim->flags & EFFECT_EMIT_CLUT_ADD) {
                quad->uv0.h.id = quad->uv0.h.id + prim->clut;
            } else if (prim->flags & EFFECT_EMIT_CLUT_SET) {
                quad->uv0.h.id = prim->clut;
            }
            reject = 0;
            gte_stopz(&prim->nclip);
            if (prim->nclip >= 0 || (prim->flags & EFFECT_EMIT_TWO_SIDED)) {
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
                    gte_stotz(&prim->otz);
                    if (prim->flags & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&quad->rgb);
                        gte_lddp(prim->depth);
                        gte_dpcs();
                        gte_strgb(&quad->rgb);
                    }
                    prim->otz += prim->unk018;
                    if (prim->otz < 0) {
                        prim->otz = 0;
                    }
                    addPrim(&ot[prim->otz >> otShift], quad);
                    quad++;
                }
            }
        }
    }
    prim->cursor = (s32 *)entry;
    return (EffectTri *)quad;
}

static EffectTri *func_801A0DB8(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head) {
    EffectEmitGouraudTri *entry;
    EffectGouraudTri *tri;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    cursor = prim->cursor;
    verts = prim->verts;
    count = cursor[0];
    next = cursor + 1;
    prim->cursor = next;
    entry = (EffectEmitGouraudTri *)next;
    for (i = 0, tri = (EffectGouraudTri *)head; i < count; i++, entry++) {
        // The do/while (0) makes gcc count these uses of verts as one loop deeper, so
        // verts is given its register before i, as in the original.
        do {
            gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[entry->idx2]);
        } while (0);
        gte_rtpt();
        setlen(tri, 6);
        colour = entry->colour0;
        tri->rgb0 = colour;
        if (prim->flags & EFFECT_EMIT_G_SEMITRANS) {
            tri->rgb0 = colour | EFFECT_PRIM_CODE(2);
        }
        if (prim->flags & EFFECT_EMIT_G_OPAQUE) {
            tri->rgb0 &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&prim->gteFlag);
        if (!(prim->gteFlag & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&prim->nclip);
            if (prim->nclip >= 0 || (prim->flags & EFFECT_EMIT_G_TWO_SIDED)) {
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
                if ((reject & EFFECT_CLIP_TRI_X) != EFFECT_CLIP_TRI_X &&
                    (reject & EFFECT_CLIP_TRI_Y) != EFFECT_CLIP_TRI_Y) {
                    gte_stotz(&prim->otz);
                    if (prim->flags & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&entry->colour1, &entry->colour2, &tri->rgb0);
                        gte_lddp(prim->depth);
                        gte_dpct();
                        gte_strgb3(&tri->rgb1, &tri->rgb2, &tri->rgb0);
                    } else {
                        tri->rgb1 = entry->colour1;
                        tri->rgb2 = entry->colour2;
                    }
                    prim->otz += prim->unk018;
                    if (prim->otz < 0) {
                        prim->otz = 0;
                    }
                    addPrim(&ot[prim->otz >> otShift], tri);
                    tri++;
                }
            }
        }
    }
    prim->cursor = (s32 *)entry;
    return (EffectTri *)tri;
}

static EffectTri *func_801A10DC(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head) {
    EffectEmitGouraudQuad *entry;
    EffectGouraudQuad *quad;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    cursor = prim->cursor;
    verts = prim->verts;
    count = cursor[0];
    next = cursor + 1;
    prim->cursor = next;
    entry = (EffectEmitGouraudQuad *)next;
    for (i = 0, quad = (EffectGouraudQuad *)head; i < count; i++, entry++) {
        gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[entry->idx2]);
        gte_rtpt();
        setlen(quad, 8);
        colour = entry->colour0;
        quad->rgb0 = colour;
        if (prim->flags & EFFECT_EMIT_G_SEMITRANS) {
            quad->rgb0 = colour | EFFECT_PRIM_CODE(2);
        }
        if (prim->flags & EFFECT_EMIT_G_OPAQUE) {
            quad->rgb0 &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&prim->gteFlag);
        if (!(prim->gteFlag & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&prim->nclip);
            if (prim->nclip >= 0 || (prim->flags & EFFECT_EMIT_G_TWO_SIDED)) {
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
                    gte_stotz(&prim->otz);
                    if (prim->flags & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&entry->colour1, &entry->colour2, &entry->colour3);
                        gte_lddp(prim->depth);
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
                    prim->otz += prim->unk018;
                    if (prim->otz < 0) {
                        prim->otz = 0;
                    }
                    addPrim(&ot[prim->otz >> otShift], quad);
                    quad++;
                }
            }
        }
    }
    prim->cursor = (s32 *)entry;
    return (EffectTri *)quad;
}

static EffectTri *func_801A1480(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head) {
    EffectEmitGouraudTexTri *entry;
    EffectGouraudTexTri *tri;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    cursor = prim->cursor;
    verts = prim->verts;
    count = cursor[0];
    next = cursor + 1;
    prim->cursor = next;
    entry = (EffectEmitGouraudTexTri *)next;
    for (i = 0, tri = (EffectGouraudTexTri *)head; i < count; i++, entry++) {
        // The do/while (0) makes gcc count these uses of verts as one loop deeper, so
        // verts is given its register before i, as in the original.
        do {
            gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[(u16)entry->idx2uv2]);
        } while (0);
        gte_rtpt();
        setlen(tri, 9);
        colour = entry->colour0;
        tri->rgb0 = colour;
        if (prim->flags & EFFECT_EMIT_G_SEMITRANS) {
            tri->rgb0 = colour | EFFECT_PRIM_CODE(2);
        }
        if (prim->flags & EFFECT_EMIT_G_OPAQUE) {
            tri->rgb0 &= ~EFFECT_PRIM_CODE(2);
        }
        tri->uv0.word = entry->uv0;
        tri->uv1.word = entry->uv1;
        tri->uv2.word = entry->idx2uv2 >> 16;
        gte_stflg(&prim->gteFlag);
        if (!(prim->gteFlag & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            if (prim->flags & EFFECT_EMIT_TPAGE_ADD) {
                tri->uv1.h.id = tri->uv1.h.id + prim->tpage;
            } else if (prim->flags & EFFECT_EMIT_TPAGE_SET) {
                tri->uv1.h.id = prim->tpage;
            }
            if (prim->flags & EFFECT_EMIT_CLUT_ADD) {
                tri->uv0.h.id = tri->uv0.h.id + prim->clut;
            } else if (prim->flags & EFFECT_EMIT_CLUT_SET) {
                tri->uv0.h.id = prim->clut;
            }
            reject = 0;
            gte_stopz(&prim->nclip);
            if (prim->nclip >= 0 || (prim->flags & EFFECT_EMIT_G_TWO_SIDED)) {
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
                if ((reject & EFFECT_CLIP_TRI_X) != EFFECT_CLIP_TRI_X &&
                    (reject & EFFECT_CLIP_TRI_Y) != EFFECT_CLIP_TRI_Y) {
                    gte_stotz(&prim->otz);
                    if (prim->flags & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&entry->colour1, &entry->colour2, &tri->rgb0);
                        gte_lddp(prim->depth);
                        gte_dpct();
                        gte_strgb3(&tri->rgb1, &tri->rgb2, &tri->rgb0);
                    } else {
                        tri->rgb1 = entry->colour1;
                        tri->rgb2 = entry->colour2;
                    }
                    prim->otz += prim->unk018;
                    if (prim->otz < 0) {
                        prim->otz = 0;
                    }
                    addPrim(&ot[prim->otz >> otShift], tri);
                    tri++;
                }
            }
        }
    }
    prim->cursor = (s32 *)entry;
    return (EffectTri *)tri;
}

static EffectTri *func_801A1840(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head) {
    EffectEmitGouraudTexQuad *entry;
    EffectGouraudTexQuad *quad;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    u32 colour;
    u32 uv;
    s32 count;
    s32 reject;
    s32 i;

    cursor = prim->cursor;
    verts = prim->verts;
    count = cursor[0];
    next = cursor + 1;
    prim->cursor = next;
    entry = (EffectEmitGouraudTexQuad *)next;
    for (i = 0, quad = (EffectGouraudTexQuad *)head; i < count; i++, entry++) {
        gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[entry->idx2]);
        gte_rtpt();
        setlen(quad, 12);
        colour = entry->colour0;
        quad->rgb0 = colour;
        if (prim->flags & EFFECT_EMIT_G_SEMITRANS) {
            quad->rgb0 = colour | EFFECT_PRIM_CODE(2);
        }
        if (prim->flags & EFFECT_EMIT_G_OPAQUE) {
            quad->rgb0 &= ~EFFECT_PRIM_CODE(2);
        }
        quad->uv0.word = entry->uv0;
        quad->uv1.word = entry->uv1;
        uv = entry->uv23;
        quad->uv2.word = uv;
        quad->uv3.word = uv >> 16;
        gte_stflg(&prim->gteFlag);
        if (!(prim->gteFlag & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            if (prim->flags & EFFECT_EMIT_TPAGE_ADD) {
                quad->uv1.h.id = quad->uv1.h.id + prim->tpage;
            } else if (prim->flags & EFFECT_EMIT_TPAGE_SET) {
                quad->uv1.h.id = prim->tpage;
            }
            if (prim->flags & EFFECT_EMIT_CLUT_ADD) {
                quad->uv0.h.id = quad->uv0.h.id + prim->clut;
            } else if (prim->flags & EFFECT_EMIT_CLUT_SET) {
                quad->uv0.h.id = prim->clut;
            }
            reject = 0;
            gte_stopz(&prim->nclip);
            if (prim->nclip >= 0 || (prim->flags & EFFECT_EMIT_G_TWO_SIDED)) {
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
                    gte_stotz(&prim->otz);
                    if (prim->flags & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&entry->colour1, &entry->colour2, &entry->colour3);
                        gte_lddp(prim->depth);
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
                    prim->otz += prim->unk018;
                    if (prim->otz < 0) {
                        prim->otz = 0;
                    }
                    addPrim(&ot[prim->otz >> otShift], quad);
                    quad++;
                }
            }
        }
    }
    prim->cursor = (s32 *)entry;
    return (EffectTri *)quad;
}

EffectTri *func_801A1C88(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head) {
    if (!(prim->flags & EFFECT_EMIT_VERTS_SET)) {
        prim->verts = (u32 *)(prim->stream + 2);
    }
    prim->cursor = (s32 *)((u8 *)prim->stream + prim->stream[0]);
    gte_SetFarColor(prim->color.r, prim->color.g, prim->color.b);
    if (*prim->cursor != 0) {
        head = func_801A0020(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A0308(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A0648(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A09D4(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A0DB8(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A10DC(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A1480(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A1840(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    return head;
}

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260", func_801A1EB4);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260", func_801A2238);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260", func_801A2614);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260", func_801A2960);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260", func_801A2D04);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260", func_801A30C8);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260", func_801A350C);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260", func_801A3890);

EffectTri *func_801A3C9C(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head) {
    if (!(prim->flags & EFFECT_EMIT_VERTS_SET)) {
        prim->verts = (u32 *)(prim->stream + 2);
    }
    prim->cursor = (s32 *)((u8 *)prim->stream + prim->stream[0]);
    gte_SetFarColor(prim->color.r, prim->color.g, prim->color.b);
    if (*prim->cursor != 0) {
        head = func_801A1EB4(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A2238(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A2614(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A2960(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A2D04(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A30C8(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A350C(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    if (*prim->cursor != 0) {
        head = func_801A3890(prim, ot, otShift, head);
    } else {
        prim->cursor++;
    }
    return head;
}
