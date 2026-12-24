#include "common.h"
#include "effect.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/inline_c.h"
#include "effect/lib/emit.h"
#include "effect/effect_260_1EB4.h"

EffectTri *func_801A3890(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A350C(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A30C8(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A2D04(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A2960(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A2614(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A2238(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A1EB4(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);

#ifdef NON_MATCHING
EffectTri *func_801A1EB4(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head) {
    s32 *data = prim->cursor;
    u32 *verts = (u32 *)prim->verts;
    EffectTri *out = head;
    EffectTri *last;
    DR_TPAGE *mode;
    u32 *slot;
    EffectEmitTri *tri;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    count = *data;
    tri = (EffectEmitTri *)(prim->cursor = data + 1);
    for (i = 0; i < count; i++, tri++) {
        gte_ldv3(&verts[tri->idx0], &verts[tri->idx1], &verts[tri->idx2]);
        gte_rtpt();
        setlen(out, 4);
        colour = tri->colour;
        out->rgb = colour;
        if (prim->flags & EFFECT_EMIT_SEMITRANS) {
            out->rgb = colour | EFFECT_PRIM_CODE(2);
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
                    if (prim->flags & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&out->rgb);
                        gte_lddp(prim->depth);
                        gte_dpcs();
                        gte_strgb(&out->rgb);
                    }
                    prim->otz += prim->unk018;
                    if (prim->otz < 0) {
                        prim->otz = 0;
                    }
                    last = out;
                    out++;
                    mode = (DR_TPAGE *)out;
                    out = (EffectTri *)(mode + 1);
                    slot = &ot[prim->otz >> otShift];
                    setDrawTPage(mode, 0, 1, getTPage(0, 1, 0, 0));
                    addPrim(slot, mode);
                    addPrim(slot, last);
                    mode = (DR_TPAGE *)out;
                    out = (EffectTri *)(mode + 1);
                    setDrawTPage(mode, 0, 1, getTPage(0, 2, 0, 0));
                    addPrim(slot, mode);
                }
            }
        }
    }
    prim->cursor = (s32 *)tri;
    return out;
}
#else
INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_1EB4", func_801A1EB4);
#endif

EffectTri *func_801A2238(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head) {
    s32 *data = prim->cursor;
    u32 *verts = (u32 *)prim->verts;
    EffectQuad *out = (EffectQuad *)head;
    EffectQuad *last;
    DR_TPAGE *mode;
    u32 *slot;
    EffectEmitQuad *quad;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    count = *data;
    quad = (EffectEmitQuad *)(prim->cursor = data + 1);
    for (i = 0; i < count; i++, quad++) {
        gte_ldv3(&verts[quad->idx0], &verts[quad->idx1], &verts[quad->idx2]);
        gte_rtpt();
        setlen(out, 5);
        colour = quad->colour;
        out->rgb = colour;
        if (prim->flags & EFFECT_EMIT_SEMITRANS) {
            out->rgb = colour | EFFECT_PRIM_CODE(2);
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
                gte_ldv0(&verts[quad->idx3]);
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
                    if (prim->flags & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&out->rgb);
                        gte_lddp(prim->depth);
                        gte_dpcs();
                        gte_strgb(&out->rgb);
                    }
                    prim->otz += prim->unk018;
                    if (prim->otz < 0) {
                        prim->otz = 0;
                    }
                    last = out;
                    out++;
                    mode = (DR_TPAGE *)out;
                    out = (EffectQuad *)(mode + 1);
                    slot = &ot[prim->otz >> otShift];
                    setDrawTPage(mode, 0, 1, getTPage(0, 1, 0, 0));
                    addPrim(slot, mode);
                    addPrim(slot, last);
                    mode = (DR_TPAGE *)out;
                    out = (EffectQuad *)(mode + 1);
                    setDrawTPage(mode, 0, 1, getTPage(0, 2, 0, 0));
                    addPrim(slot, mode);
                }
            }
        }
    }
    prim->cursor = (s32 *)quad;
    return (EffectTri *)out;
}

#ifdef NON_MATCHING
EffectTri *func_801A2614(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head) {
    s32 *data = prim->cursor;
    u32 *verts = (u32 *)prim->verts;
    EffectTexTri *out = (EffectTexTri *)head;
    EffectTexTri *last;
    DR_TPAGE *mode;
    u32 *slot;
    EffectEmitTexTri *tri;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    count = *data;
    tri = (EffectEmitTexTri *)(prim->cursor = data + 1);
    for (i = 0; i < count; i++, tri++) {
        gte_ldv3(&verts[tri->idx0], &verts[tri->idx1], &verts[(u16)tri->idx2uv2]);
        gte_rtpt();
        setlen(out, 7);
        colour = tri->colour;
        out->rgb = colour;
        if (prim->flags & EFFECT_EMIT_SEMITRANS) {
            out->rgb = colour | EFFECT_PRIM_CODE(2);
        }
        if (prim->flags & EFFECT_EMIT_OPAQUE) {
            out->rgb &= ~EFFECT_PRIM_CODE(2);
        }
        out->uv0.word = tri->uv0;
        out->uv1.word = tri->uv1;
        out->uv2.word = tri->idx2uv2 >> 16;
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
                    if (prim->flags & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&out->rgb);
                        gte_lddp(prim->depth);
                        gte_dpcs();
                        gte_strgb(&out->rgb);
                    }
                    prim->otz += prim->unk018;
                    if (prim->otz < 0) {
                        prim->otz = 0;
                    }
                    last = out;
                    out++;
                    mode = (DR_TPAGE *)out;
                    out = (EffectTexTri *)(mode + 1);
                    slot = &ot[prim->otz >> otShift];
                    setDrawTPage(mode, 0, 1, getTPage(0, 1, 0, 0));
                    addPrim(slot, mode);
                    addPrim(slot, last);
                }
            }
        }
    }
    prim->cursor = (s32 *)tri;
    return (EffectTri *)out;
}
#else
INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_1EB4", func_801A2614);
#endif

EffectTri *func_801A2960(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head) {
    s32 *data = prim->cursor;
    u32 *verts = (u32 *)prim->verts;
    EffectTexQuad *out = (EffectTexQuad *)head;
    EffectTexQuad *last;
    DR_TPAGE *mode;
    u32 *slot;
    EffectEmitTexQuad *quad;
    u32 colour;
    u32 uv;
    s32 count;
    s32 reject;
    s32 i;

    count = *data;
    quad = (EffectEmitTexQuad *)(prim->cursor = data + 1);
    for (i = 0; i < count; i++, quad++) {
        gte_ldv3(&verts[quad->idx0], &verts[quad->idx1], &verts[quad->idx2]);
        gte_rtpt();
        setlen(out, 9);
        colour = quad->colour;
        out->rgb = colour;
        if (prim->flags & EFFECT_EMIT_SEMITRANS) {
            out->rgb = colour | EFFECT_PRIM_CODE(2);
        }
        if (prim->flags & EFFECT_EMIT_OPAQUE) {
            out->rgb &= ~EFFECT_PRIM_CODE(2);
        }
        out->uv0.word = quad->uv0;
        out->uv1.word = quad->uv1;
        uv = quad->uv23;
        out->uv2.word = uv;
        out->uv3.word = uv >> 16;
        gte_stflg(&prim->gteFlag);
        if (!(prim->gteFlag & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&prim->nclip);
            if (prim->nclip >= 0 || (prim->flags & EFFECT_EMIT_TWO_SIDED)) {
                gte_stsxy3(&out->x0, &out->x1, &out->x2);
                gte_ldv0(&verts[quad->idx3]);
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
                    if (prim->flags & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&out->rgb);
                        gte_lddp(prim->depth);
                        gte_dpcs();
                        gte_strgb(&out->rgb);
                    }
                    prim->otz += prim->unk018;
                    if (prim->otz < 0) {
                        prim->otz = 0;
                    }
                    last = out;
                    out++;
                    mode = (DR_TPAGE *)out;
                    out = (EffectTexQuad *)(mode + 1);
                    slot = &ot[prim->otz >> otShift];
                    setDrawTPage(mode, 0, 1, getTPage(0, 1, 0, 0));
                    addPrim(slot, mode);
                    addPrim(slot, last);
                }
            }
        }
    }
    prim->cursor = (s32 *)quad;
    return (EffectTri *)out;
}

#ifdef NON_MATCHING
EffectTri *func_801A2D04(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head) {
    s32 *data = prim->cursor;
    u32 *verts = (u32 *)prim->verts;
    EffectGouraudTri *out = (EffectGouraudTri *)head;
    EffectGouraudTri *last;
    DR_TPAGE *mode;
    u32 *slot;
    EffectEmitGouraudTri *tri;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    count = *data;
    tri = (EffectEmitGouraudTri *)(prim->cursor = data + 1);
    for (i = 0; i < count; i++, tri++) {
        gte_ldv3(&verts[tri->idx0], &verts[tri->idx1], &verts[tri->idx2]);
        gte_rtpt();
        setlen(out, 6);
        colour = tri->colour0;
        out->rgb0 = colour;
        if (prim->flags & EFFECT_EMIT_G_SEMITRANS) {
            out->rgb0 = colour | EFFECT_PRIM_CODE(2);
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
                    if (prim->flags & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&tri->colour1, &tri->colour2, &out->rgb0);
                        gte_lddp(prim->depth);
                        gte_dpct();
                        gte_strgb3(&out->rgb1, &out->rgb2, &out->rgb0);
                    } else {
                        out->rgb1 = tri->colour1;
                        out->rgb2 = tri->colour2;
                    }
                    prim->otz += prim->unk018;
                    if (prim->otz < 0) {
                        prim->otz = 0;
                    }
                    last = out;
                    out++;
                    mode = (DR_TPAGE *)out;
                    out = (EffectGouraudTri *)(mode + 1);
                    slot = &ot[prim->otz >> otShift];
                    setDrawTPage(mode, 0, 1, getTPage(0, 1, 0, 0));
                    addPrim(slot, mode);
                    addPrim(slot, last);
                    mode = (DR_TPAGE *)out;
                    out = (EffectGouraudTri *)(mode + 1);
                    setDrawTPage(mode, 0, 1, getTPage(0, 2, 0, 0));
                    addPrim(slot, mode);
                    out++; // the original leaves a gap the size of a polygon here
                }
            }
        }
    }
    prim->cursor = (s32 *)tri;
    return (EffectTri *)out;
}
#else
INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_1EB4", func_801A2D04);
#endif

EffectTri *func_801A30C8(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head) {
    s32 *data = prim->cursor;
    u32 *verts = (u32 *)prim->verts;
    EffectGouraudQuad *out = (EffectGouraudQuad *)head;
    EffectGouraudQuad *last;
    DR_TPAGE *mode;
    u32 *slot;
    EffectEmitGouraudQuad *quad;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    count = *data;
    quad = (EffectEmitGouraudQuad *)(prim->cursor = data + 1);
    for (i = 0; i < count; i++, quad++) {
        gte_ldv3(&verts[quad->idx0], &verts[quad->idx1], &verts[quad->idx2]);
        gte_rtpt();
        setlen(out, 8);
        colour = quad->colour0;
        out->rgb0 = colour;
        if (prim->flags & EFFECT_EMIT_G_SEMITRANS) {
            out->rgb0 = colour | EFFECT_PRIM_CODE(2);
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
                gte_ldv0(&verts[quad->idx3]);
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
                    if (prim->flags & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&quad->colour1, &quad->colour2, &quad->colour3);
                        gte_lddp(prim->depth);
                        gte_dpct();
                        gte_strgb3(&out->rgb1, &out->rgb2, &out->rgb3);
                        gte_ldrgb(&out->rgb0);
                        gte_dpcs();
                        gte_strgb(&out->rgb0);
                    } else {
                        out->rgb1 = quad->colour1;
                        out->rgb2 = quad->colour2;
                        out->rgb3 = quad->colour3;
                    }
                    prim->otz += prim->unk018;
                    if (prim->otz < 0) {
                        prim->otz = 0;
                    }
                    last = out;
                    out++;
                    mode = (DR_TPAGE *)out;
                    out = (EffectGouraudQuad *)(mode + 1);
                    slot = &ot[prim->otz >> otShift];
                    setDrawTPage(mode, 0, 1, getTPage(0, 1, 0, 0));
                    addPrim(slot, mode);
                    addPrim(slot, last);
                    mode = (DR_TPAGE *)out;
                    out = (EffectGouraudQuad *)(mode + 1);
                    setDrawTPage(mode, 0, 1, getTPage(0, 2, 0, 0));
                    addPrim(slot, mode);
                    out++; // the original leaves a gap the size of a polygon here
                }
            }
        }
    }
    prim->cursor = (s32 *)quad;
    return (EffectTri *)out;
}

#ifdef NON_MATCHING
EffectTri *func_801A350C(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head) {
    s32 *data = prim->cursor;
    u32 *verts = (u32 *)prim->verts;
    EffectGouraudTexTri *out = (EffectGouraudTexTri *)head;
    EffectGouraudTexTri *last;
    DR_TPAGE *mode;
    u32 *slot;
    EffectEmitGouraudTexTri *tri;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    count = *data;
    tri = (EffectEmitGouraudTexTri *)(prim->cursor = data + 1);
    for (i = 0; i < count; i++, tri++) {
        gte_ldv3(&verts[tri->idx0], &verts[tri->idx1], &verts[(u16)tri->idx2uv2]);
        gte_rtpt();
        setlen(out, 9);
        colour = tri->colour0;
        out->rgb0 = colour;
        if (prim->flags & EFFECT_EMIT_G_SEMITRANS) {
            out->rgb0 = colour | EFFECT_PRIM_CODE(2);
        }
        if (prim->flags & EFFECT_EMIT_G_OPAQUE) {
            out->rgb0 &= ~EFFECT_PRIM_CODE(2);
        }
        out->uv0.word = tri->uv0;
        out->uv1.word = tri->uv1;
        out->uv2.word = tri->idx2uv2 >> 16;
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
                    if (prim->flags & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&tri->colour1, &tri->colour2, &out->rgb0);
                        gte_lddp(prim->depth);
                        gte_dpct();
                        gte_strgb3(&out->rgb1, &out->rgb2, &out->rgb0);
                    } else {
                        out->rgb1 = tri->colour1;
                        out->rgb2 = tri->colour2;
                    }
                    prim->otz += prim->unk018;
                    if (prim->otz < 0) {
                        prim->otz = 0;
                    }
                    last = out;
                    out++;
                    mode = (DR_TPAGE *)out;
                    out = (EffectGouraudTexTri *)(mode + 1);
                    slot = &ot[prim->otz >> otShift];
                    setDrawTPage(mode, 0, 1, getTPage(0, 1, 0, 0));
                    addPrim(slot, mode);
                    addPrim(slot, last);
                }
            }
        }
    }
    prim->cursor = (s32 *)tri;
    return (EffectTri *)out;
}
#else
INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_1EB4", func_801A350C);
#endif

EffectTri *func_801A3890(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head) {
    s32 *data = prim->cursor;
    u32 *verts = (u32 *)prim->verts;
    EffectGouraudTexQuad *out = (EffectGouraudTexQuad *)head;
    EffectGouraudTexQuad *last;
    DR_TPAGE *mode;
    u32 *slot;
    EffectEmitGouraudTexQuad *quad;
    u32 colour;
    u32 uv;
    s32 count;
    s32 reject;
    s32 i;

    count = *data;
    quad = (EffectEmitGouraudTexQuad *)(prim->cursor = data + 1);
    for (i = 0; i < count; i++, quad++) {
        gte_ldv3(&verts[quad->idx0], &verts[quad->idx1], &verts[quad->idx2]);
        gte_rtpt();
        setlen(out, 0xC);
        colour = quad->colour0;
        out->rgb0 = colour;
        if (prim->flags & EFFECT_EMIT_G_SEMITRANS) {
            out->rgb0 = colour | EFFECT_PRIM_CODE(2);
        }
        if (prim->flags & EFFECT_EMIT_G_OPAQUE) {
            out->rgb0 &= ~EFFECT_PRIM_CODE(2);
        }
        out->uv0.word = quad->uv0;
        out->uv1.word = quad->uv1;
        uv = quad->uv23;
        out->uv2.word = uv;
        out->uv3.word = uv >> 16;
        gte_stflg(&prim->gteFlag);
        if (!(prim->gteFlag & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&prim->nclip);
            if (prim->nclip >= 0 || (prim->flags & EFFECT_EMIT_G_TWO_SIDED)) {
                gte_stsxy3(&out->x0, &out->x1, &out->x2);
                gte_ldv0(&verts[quad->idx3]);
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
                    if (prim->flags & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&quad->colour1, &quad->colour2, &quad->colour3);
                        gte_lddp(prim->depth);
                        gte_dpct();
                        gte_strgb3(&out->rgb1, &out->rgb2, &out->rgb3);
                        gte_ldrgb(&out->rgb0);
                        gte_dpcs();
                        gte_strgb(&out->rgb0);
                    } else {
                        out->rgb1 = quad->colour1;
                        out->rgb2 = quad->colour2;
                        out->rgb3 = quad->colour3;
                    }
                    prim->otz += prim->unk018;
                    if (prim->otz < 0) {
                        prim->otz = 0;
                    }
                    last = out;
                    out++;
                    mode = (DR_TPAGE *)out;
                    out = (EffectGouraudTexQuad *)(mode + 1);
                    slot = &ot[prim->otz >> otShift];
                    setDrawTPage(mode, 0, 1, getTPage(0, 1, 0, 0));
                    addPrim(slot, mode);
                    addPrim(slot, last);
                }
            }
        }
    }
    prim->cursor = (s32 *)quad;
    return (EffectTri *)out;
}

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
