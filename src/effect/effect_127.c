/**
 * @file effect_127.c
 * @brief Petrify Stare
 */
#include "common.h"
#include "effect.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/inline_c.h"
#include "effect/lib/emit.h"
#include "effect/lib/emit_common.h"
#include "effect/effect_127.h"
#include "effect/effect_127_3028.h"

static EffectTri *func_801A0020(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A0308(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A0648(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A09D4(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
static EffectTri *func_801A0DB8(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A10DC(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A1480(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);
EffectTri *func_801A1840(EffectPrimBuild *prim, u32 *ot, s32 otShift, EffectTri *head);

typedef struct {
    /* 0x00 */ u32 tag;
    /* 0x04 */ u32 rgb0;
    /* 0x08 */ u16 x0;
    /* 0x0A */ u16 y0;
    /* 0x0C */ u32 rgb1;
    /* 0x10 */ u16 x1;
    /* 0x12 */ u16 y1;
    /* 0x14 */ u32 rgb2;
    /* 0x18 */ u16 x2;
    /* 0x1A */ u16 y2;
} EffectGouraudTri; /* 0x1C */

typedef struct {
    /* 0x00 */ u32 colour0;
    /* 0x04 */ u16 idx0;
    /* 0x06 */ u16 idx1;
    /* 0x08 */ u16 idx2;
    /* 0x0A */ u8 pad00A[0xC - 0xA];
    /* 0x0C */ u32 colour1;
    /* 0x10 */ u32 colour2;
} EffectEmitGouraudTri; /* 0x14 */

static void func_801A0000(s32 arg0) {
    func_801A3444(arg0);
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

INCLUDE_ASM("asm/ovl/effect_127/nonmatchings/effect_127", func_801A0308);

INCLUDE_ASM("asm/ovl/effect_127/nonmatchings/effect_127", func_801A0648);

INCLUDE_ASM("asm/ovl/effect_127/nonmatchings/effect_127", func_801A09D4);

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

INCLUDE_ASM("asm/ovl/effect_127/nonmatchings/effect_127", func_801A10DC);

INCLUDE_ASM("asm/ovl/effect_127/nonmatchings/effect_127", func_801A1480);

INCLUDE_ASM("asm/ovl/effect_127/nonmatchings/effect_127", func_801A1840);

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
