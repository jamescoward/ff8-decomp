/**
 * @file effect_207.c
 * @brief Maelstrom
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/inline_c.h"
#include "effect/lib/emit.h"
#include "effect/effect_207.h"
#include "effect/effect_207_6684.h"

static EffectTri *func_801A0020(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A03A4(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A0780(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A0D44(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A13B0(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A1774(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A1BB8(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A21BC(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A2ABC(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A2DAC(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A30F4(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A367C(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A3CA4(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A3FD0(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A437C(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A4944(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    return func_801A86B0(arg0);
}

static EffectTri *func_801A0020(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitTri *entry;
    EffectTri *tri;
    EffectTri *prim;
    DR_TPAGE *tpage;
    u32 *ot;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk34;
    verts = arg0->unk4;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk34 = next;
    entry = (EffectEmitTri *)next;
    for (i = 0, tri = arg3; i < count; i++, entry++) {
        // The do/while (0) makes gcc count these uses of verts as one loop deeper, so
        // verts is given its register before entry and i, as in the original.
        do {
            gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[entry->idx2]);
        } while (0);
        gte_rtpt();
        setlen(tri, 4);
        tri->rgb = entry->colour;
        if (arg0->unk1C & EFFECT_EMIT_SEMITRANS) {
            tri->rgb |= EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk1C & EFFECT_EMIT_OPAQUE) {
            tri->rgb &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&arg0->unk44);
        if (!(arg0->unk44 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk38);
            if (arg0->unk38 >= 0 || (arg0->unk1C & EFFECT_EMIT_TWO_SIDED)) {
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
                    gte_stotz(&arg0->unk40);
                    if (arg0->unk1C & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&tri->rgb);
                        gte_lddp(arg0->unkC);
                        gte_dpcs();
                        gte_strgb(&tri->rgb);
                    }
                    arg0->unk40 += arg0->unk18;
                    if (arg0->unk40 < 0) {
                        arg0->unk40 = 0;
                    }
                    ot = &arg1[arg0->unk40 >> arg2];
                    prim = tri;
                    tri++;
                    tpage = (DR_TPAGE *)tri;
                    tri = (EffectTri *)(tpage + 1);
                    setDrawTPage(tpage, 0, 1, getTPage(0, 1, 0, 0));
                    addPrim(ot, tpage);
                    addPrim(ot, prim);
                    tpage = (DR_TPAGE *)tri;
                    tri = (EffectTri *)(tpage + 1);
                    setDrawTPage(tpage, 0, 1, getTPage(0, 2, 0, 0));
                    addPrim(ot, tpage);
                }
            }
        }
    }
    arg0->unk34 = (s32 *)entry;
    return tri;
}

static EffectTri *func_801A03A4(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitQuad *entry;
    EffectQuad *quad;
    EffectQuad *prim;
    DR_TPAGE *tpage;
    u32 *ot;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk34;
    verts = arg0->unk4;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk34 = next;
    entry = (EffectEmitQuad *)next;
    for (i = 0, quad = (EffectQuad *)arg3; i < count; i++, entry++) {
        gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[entry->idx2]);
        gte_rtpt();
        setlen(quad, 5);
        quad->rgb = entry->colour;
        if (arg0->unk1C & EFFECT_EMIT_SEMITRANS) {
            quad->rgb |= EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk1C & EFFECT_EMIT_OPAQUE) {
            quad->rgb &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&arg0->unk44);
        if (!(arg0->unk44 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk38);
            if (arg0->unk38 >= 0 || (arg0->unk1C & EFFECT_EMIT_TWO_SIDED)) {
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
                    gte_stotz(&arg0->unk40);
                    if (arg0->unk1C & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&quad->rgb);
                        gte_lddp(arg0->unkC);
                        gte_dpcs();
                        gte_strgb(&quad->rgb);
                    }
                    arg0->unk40 += arg0->unk18;
                    if (arg0->unk40 < 0) {
                        arg0->unk40 = 0;
                    }
                    ot = &arg1[arg0->unk40 >> arg2];
                    prim = quad;
                    quad++;
                    tpage = (DR_TPAGE *)quad;
                    quad = (EffectQuad *)(tpage + 1);
                    setDrawTPage(tpage, 0, 1, getTPage(0, 1, 0, 0));
                    addPrim(ot, tpage);
                    addPrim(ot, prim);
                    tpage = (DR_TPAGE *)quad;
                    quad = (EffectQuad *)(tpage + 1);
                    setDrawTPage(tpage, 0, 1, getTPage(0, 2, 0, 0));
                    addPrim(ot, tpage);
                }
            }
        }
    }
    arg0->unk34 = (s32 *)entry;
    return (EffectTri *)quad;
}

static EffectTri *func_801A0780(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitTexTri *entry;
    EffectTexTri *tri;
    EffectTexTri *prim;
    DR_TPAGE *tpage;
    DR_TWIN *twin;
    u32 *ot;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;
    s32 uv0;
    s32 uv1;
    s32 uv2;

    cursor = arg0->unk34;
    verts = arg0->unk4;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk34 = next;
    entry = (EffectEmitTexTri *)next;
    for (i = 0, tri = (EffectTexTri *)arg3; i < count; i++, entry++) {
        // The do/while (0) makes gcc count these uses of verts as one loop deeper, so
        // verts is given its register before entry and i, as in the original.
        do {
            gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[(u16)entry->idx2uv2]);
        } while (0);
        gte_rtpt();
        setlen(tri, 7);
        tri->rgb = entry->colour;
        if (arg0->unk1C & EFFECT_EMIT_SEMITRANS) {
            tri->rgb |= EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk1C & EFFECT_EMIT_OPAQUE) {
            tri->rgb &= ~EFFECT_PRIM_CODE(2);
        }
        tri->uv0.word = entry->uv0;
        tri->uv1.word = entry->uv1;
        tri->uv2.word = entry->idx2uv2 >> 16;
        gte_stflg(&arg0->unk44);
        if (!(arg0->unk44 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk38);
            if (arg0->unk38 >= 0 || (arg0->unk1C & EFFECT_EMIT_TWO_SIDED)) {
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
                    gte_stotz(&arg0->unk40);
                    if (arg0->unk1C & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&tri->rgb);
                        gte_lddp(arg0->unkC);
                        gte_dpcs();
                        gte_strgb(&tri->rgb);
                    }
                    arg0->unk40 += arg0->unk18;
                    if (arg0->unk40 < 0) {
                        arg0->unk40 = 0;
                    }
                    ot = &arg1[arg0->unk40 >> arg2];
                    prim = tri;
                    tri++;
                    tpage = (DR_TPAGE *)tri;
                    tri = (EffectTexTri *)(tpage + 1);
                    setDrawTPage(tpage, 0, 1, getTPage(0, 1, 0, 0));
                    addPrim(ot, tpage);
                    if ((arg0->unk22 | arg0->unk20) != 0) {
                        if (arg0->unk20 != 0) {
                            uv0 = prim->uv0.byte[0] + arg0->unk20;
                            uv1 = prim->uv1.byte[0] + arg0->unk20;
                            uv2 = prim->uv2.byte[0] + arg0->unk20;
                            if ((uv0 | uv1 | uv2) > 0xFF) {
                                prim->uv0.byte[0] = uv0 - arg0->unk2C.w;
                                prim->uv1.byte[0] = uv1 - arg0->unk2C.w;
                                prim->uv2.byte[0] = uv2 - arg0->unk2C.w;
                            } else {
                                prim->uv0.byte[0] = uv0;
                                prim->uv1.byte[0] = uv1;
                                prim->uv2.byte[0] = uv2;
                            }
                        }
                        if (arg0->unk22 != 0) {
                            uv0 = prim->uv0.byte[1] + arg0->unk22;
                            uv1 = prim->uv1.byte[1] + arg0->unk22;
                            uv2 = prim->uv2.byte[1] + arg0->unk22;
                            if ((uv0 | uv1 | uv2) > 0xFF) {
                                prim->uv0.byte[1] = uv0 - arg0->unk2C.h;
                                prim->uv1.byte[1] = uv1 - arg0->unk2C.h;
                                prim->uv2.byte[1] = uv2 - arg0->unk2C.h;
                            } else {
                                prim->uv0.byte[1] = uv0;
                                prim->uv1.byte[1] = uv1;
                                prim->uv2.byte[1] = uv2;
                            }
                        }
                        twin = (DR_TWIN *)tri;
                        tri = (EffectTexTri *)(twin + 1);
                        setTexWindow(twin, &arg0->unk24);
                        addPrim(ot, twin);
                        addPrim(ot, prim);
                        twin = (DR_TWIN *)tri;
                        tri = (EffectTexTri *)(twin + 1);
                        setTexWindow(twin, &arg0->unk2C);
                        addPrim(ot, twin);
                    } else {
                        addPrim(ot, prim);
                    }
                }
            }
        }
    }
    arg0->unk34 = (s32 *)entry;
    return (EffectTri *)tri;
}

static EffectTri *func_801A0D44(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitTexQuad *entry;
    EffectTexQuad *quad;
    EffectTexQuad *prim;
    DR_TPAGE *tpage;
    DR_TWIN *twin;
    u32 *ot;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;
    s32 u0;
    s32 u1;
    s32 u2;
    s32 u3;
    s32 v0;
    s32 v1;
    s32 v2;
    s32 v3;

    cursor = arg0->unk34;
    verts = arg0->unk4;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk34 = next;
    entry = (EffectEmitTexQuad *)next;
    for (i = 0, quad = (EffectTexQuad *)arg3; i < count; i++, entry++) {
        gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[entry->idx2]);
        gte_rtpt();
        setlen(quad, 9);
        quad->rgb = entry->colour;
        if (arg0->unk1C & EFFECT_EMIT_SEMITRANS) {
            quad->rgb |= EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk1C & EFFECT_EMIT_OPAQUE) {
            quad->rgb &= ~EFFECT_PRIM_CODE(2);
        }
        quad->uv0.word = entry->uv0;
        quad->uv1.word = entry->uv1;
        quad->uv2.word = entry->uv23;
        quad->uv3.word = quad->uv2.word >> 16;
        gte_stflg(&arg0->unk44);
        if (!(arg0->unk44 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk38);
            if (arg0->unk38 >= 0 || (arg0->unk1C & EFFECT_EMIT_TWO_SIDED)) {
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
                    gte_stotz(&arg0->unk40);
                    if (arg0->unk1C & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&quad->rgb);
                        gte_lddp(arg0->unkC);
                        gte_dpcs();
                        gte_strgb(&quad->rgb);
                    }
                    arg0->unk40 += arg0->unk18;
                    if (arg0->unk40 < 0) {
                        arg0->unk40 = 0;
                    }
                    ot = &arg1[arg0->unk40 >> arg2];
                    prim = quad;
                    quad++;
                    tpage = (DR_TPAGE *)quad;
                    quad = (EffectTexQuad *)(tpage + 1);
                    setDrawTPage(tpage, 0, 1, getTPage(0, 1, 0, 0));
                    addPrim(ot, tpage);
                    if ((arg0->unk22 | arg0->unk20) != 0) {
                        if (arg0->unk20 != 0) {
                            u0 = prim->uv0.byte[0] + arg0->unk20;
                            u1 = prim->uv1.byte[0] + arg0->unk20;
                            u2 = prim->uv2.byte[0] + arg0->unk20;
                            u3 = prim->uv3.byte[0] + arg0->unk20;
                            if ((u0 | u1 | u2 | u3) > 0xFF) {
                                prim->uv0.byte[0] = u0 - arg0->unk2C.w;
                                prim->uv1.byte[0] = u1 - arg0->unk2C.w;
                                prim->uv2.byte[0] = u2 - arg0->unk2C.w;
                                prim->uv3.byte[0] = u3 - arg0->unk2C.w;
                            } else {
                                prim->uv0.byte[0] = u0;
                                prim->uv1.byte[0] = u1;
                                prim->uv2.byte[0] = u2;
                                prim->uv3.byte[0] = u3;
                            }
                        }
                        if (arg0->unk22 != 0) {
                            v0 = prim->uv0.byte[1] + arg0->unk22;
                            v1 = prim->uv1.byte[1] + arg0->unk22;
                            v2 = prim->uv2.byte[1] + arg0->unk22;
                            v3 = prim->uv3.byte[1] + arg0->unk22;
                            if ((v0 | v1 | v2 | v3) > 0xFF) {
                                prim->uv0.byte[1] = v0 - arg0->unk2C.h;
                                prim->uv1.byte[1] = v1 - arg0->unk2C.h;
                                prim->uv2.byte[1] = v2 - arg0->unk2C.h;
                                prim->uv3.byte[1] = v3 - arg0->unk2C.h;
                            } else {
                                prim->uv0.byte[1] = v0;
                                prim->uv1.byte[1] = v1;
                                prim->uv2.byte[1] = v2;
                                prim->uv3.byte[1] = v3;
                            }
                        }
                        twin = (DR_TWIN *)quad;
                        quad = (EffectTexQuad *)(twin + 1);
                        setTexWindow(twin, &arg0->unk24);
                        addPrim(ot, twin);
                        addPrim(ot, prim);
                        twin = (DR_TWIN *)quad;
                        quad = (EffectTexQuad *)(twin + 1);
                        setTexWindow(twin, &arg0->unk2C);
                        addPrim(ot, twin);
                    } else {
                        addPrim(ot, prim);
                    }
                }
            }
        }
    }
    arg0->unk34 = (s32 *)entry;
    return (EffectTri *)quad;
}

static EffectTri *func_801A13B0(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitGouraudTri *entry;
    EffectGouraudTri *tri;
    EffectGouraudTri *prim;
    DR_TPAGE *tpage;
    u32 *ot;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;
    s32 idx0;
    s32 idx1;
    s32 idx2;

    cursor = arg0->unk34;
    verts = arg0->unk4;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk34 = next;
    entry = (EffectEmitGouraudTri *)next;
    for (i = 0, tri = (EffectGouraudTri *)arg3; i < count; i++, entry++) {
        // The do/while (0) makes gcc count these uses of verts as one loop deeper, so
        // verts is given its register before i, as in the original. The indices are read
        // outside it because entry would otherwise be given its register too early.
        idx0 = entry->idx0;
        idx1 = entry->idx1;
        idx2 = entry->idx2;
        do {
            gte_ldv3(&verts[idx0], &verts[idx1], &verts[idx2]);
        } while (0);
        gte_rtpt();
        setlen(tri, 6);
        tri->rgb0 = entry->colour0;
        if (arg0->unk1C & EFFECT_EMIT_G_SEMITRANS) {
            tri->rgb0 |= EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk1C & EFFECT_EMIT_G_OPAQUE) {
            tri->rgb0 &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&arg0->unk44);
        if (!(arg0->unk44 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk38);
            if (arg0->unk38 >= 0 || (arg0->unk1C & EFFECT_EMIT_G_TWO_SIDED)) {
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
                    gte_stotz(&arg0->unk40);
                    if (arg0->unk1C & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&entry->colour1, &entry->colour2, &tri->rgb0);
                        gte_lddp(arg0->unkC);
                        gte_dpct();
                        gte_strgb3(&tri->rgb1, &tri->rgb2, &tri->rgb0);
                    } else {
                        tri->rgb1 = entry->colour1;
                        tri->rgb2 = entry->colour2;
                    }
                    arg0->unk40 += arg0->unk18;
                    if (arg0->unk40 < 0) {
                        arg0->unk40 = 0;
                    }
                    ot = &arg1[arg0->unk40 >> arg2];
                    prim = tri;
                    tri++;
                    tpage = (DR_TPAGE *)tri;
                    tri = (EffectGouraudTri *)(tpage + 1);
                    setDrawTPage(tpage, 0, 1, getTPage(0, 1, 0, 0));
                    addPrim(ot, tpage);
                    addPrim(ot, prim);
                    tpage = (DR_TPAGE *)tri;
                    tri = (EffectGouraudTri *)(tpage + 1);
                    setDrawTPage(tpage, 0, 1, getTPage(0, 2, 0, 0));
                    addPrim(ot, tpage);
                    tri++; // leaves the space of one triangle unused in the packet buffer
                }
            }
        }
    }
    arg0->unk34 = (s32 *)entry;
    return (EffectTri *)tri;
}

static EffectTri *func_801A1774(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitGouraudQuad *entry;
    EffectGouraudQuad *quad;
    EffectGouraudQuad *prim;
    DR_TPAGE *tpage;
    u32 *ot;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk34;
    verts = arg0->unk4;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk34 = next;
    entry = (EffectEmitGouraudQuad *)next;
    for (i = 0, quad = (EffectGouraudQuad *)arg3; i < count; i++, entry++) {
        gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[entry->idx2]);
        gte_rtpt();
        setlen(quad, 8);
        quad->rgb0 = entry->colour0;
        if (arg0->unk1C & EFFECT_EMIT_G_SEMITRANS) {
            quad->rgb0 |= EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk1C & EFFECT_EMIT_G_OPAQUE) {
            quad->rgb0 &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&arg0->unk44);
        if (!(arg0->unk44 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk38);
            if (arg0->unk38 >= 0 || (arg0->unk1C & EFFECT_EMIT_G_TWO_SIDED)) {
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
                    gte_stotz(&arg0->unk40);
                    if (arg0->unk1C & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&entry->colour1, &entry->colour2, &entry->colour3);
                        gte_lddp(arg0->unkC);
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
                    arg0->unk40 += arg0->unk18;
                    if (arg0->unk40 < 0) {
                        arg0->unk40 = 0;
                    }
                    ot = &arg1[arg0->unk40 >> arg2];
                    prim = quad;
                    quad++;
                    tpage = (DR_TPAGE *)quad;
                    quad = (EffectGouraudQuad *)(tpage + 1);
                    setDrawTPage(tpage, 0, 1, getTPage(0, 1, 0, 0));
                    addPrim(ot, tpage);
                    addPrim(ot, prim);
                    tpage = (DR_TPAGE *)quad;
                    quad = (EffectGouraudQuad *)(tpage + 1);
                    setDrawTPage(tpage, 0, 1, getTPage(0, 2, 0, 0));
                    addPrim(ot, tpage);
                    quad++; // leaves the space of one quad unused in the packet buffer
                }
            }
        }
    }
    arg0->unk34 = (s32 *)entry;
    return (EffectTri *)quad;
}

static EffectTri *func_801A1BB8(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitGouraudTexTri *entry;
    EffectGouraudTexTri *tri;
    EffectGouraudTexTri *prim;
    DR_TPAGE *tpage;
    DR_TWIN *twin;
    u32 *ot;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;
    s32 uv0;
    s32 uv1;
    s32 uv2;

    cursor = arg0->unk34;
    verts = arg0->unk4;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk34 = next;
    entry = (EffectEmitGouraudTexTri *)next;
    for (i = 0, tri = (EffectGouraudTexTri *)arg3; i < count; i++, entry++) {
        // The do/while (0) makes gcc count these uses of verts as one loop deeper, so
        // verts is given its register before i, as in the original.
        do {
            gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[(u16)entry->idx2uv2]);
        } while (0);
        gte_rtpt();
        setlen(tri, 9);
        tri->rgb0 = entry->colour0;
        if (arg0->unk1C & EFFECT_EMIT_G_SEMITRANS) {
            tri->rgb0 |= EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk1C & EFFECT_EMIT_G_OPAQUE) {
            tri->rgb0 &= ~EFFECT_PRIM_CODE(2);
        }
        tri->uv0.word = entry->uv0;
        tri->uv1.word = entry->uv1;
        tri->uv2.word = entry->idx2uv2 >> 16;
        gte_stflg(&arg0->unk44);
        if (!(arg0->unk44 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk38);
            if (arg0->unk38 >= 0 || (arg0->unk1C & EFFECT_EMIT_G_TWO_SIDED)) {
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
                    gte_stotz(&arg0->unk40);
                    if (arg0->unk1C & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&entry->colour1, &entry->colour2, &tri->rgb0);
                        gte_lddp(arg0->unkC);
                        gte_dpct();
                        gte_strgb3(&tri->rgb1, &tri->rgb2, &tri->rgb0);
                    } else {
                        tri->rgb1 = entry->colour1;
                        tri->rgb2 = entry->colour2;
                    }
                    arg0->unk40 += arg0->unk18;
                    if (arg0->unk40 < 0) {
                        arg0->unk40 = 0;
                    }
                    ot = &arg1[arg0->unk40 >> arg2];
                    prim = tri;
                    tri++;
                    tpage = (DR_TPAGE *)tri;
                    tri = (EffectGouraudTexTri *)(tpage + 1);
                    setDrawTPage(tpage, 0, 1, getTPage(0, 1, 0, 0));
                    addPrim(ot, tpage);
                    if ((arg0->unk22 | arg0->unk20) != 0) {
                        if (arg0->unk20 != 0) {
                            uv0 = prim->uv0.byte[0] + arg0->unk20;
                            uv1 = prim->uv1.byte[0] + arg0->unk20;
                            uv2 = prim->uv2.byte[0] + arg0->unk20;
                            if ((uv0 | uv1 | uv2) > 0xFF) {
                                prim->uv0.byte[0] = uv0 - arg0->unk2C.w;
                                prim->uv1.byte[0] = uv1 - arg0->unk2C.w;
                                prim->uv2.byte[0] = uv2 - arg0->unk2C.w;
                            } else {
                                prim->uv0.byte[0] = uv0;
                                prim->uv1.byte[0] = uv1;
                                prim->uv2.byte[0] = uv2;
                            }
                        }
                        if (arg0->unk22 != 0) {
                            uv0 = prim->uv0.byte[1] + arg0->unk22;
                            uv1 = prim->uv1.byte[1] + arg0->unk22;
                            uv2 = prim->uv2.byte[1] + arg0->unk22;
                            if ((uv0 | uv1 | uv2) > 0xFF) {
                                prim->uv0.byte[1] = uv0 - arg0->unk2C.h;
                                prim->uv1.byte[1] = uv1 - arg0->unk2C.h;
                                prim->uv2.byte[1] = uv2 - arg0->unk2C.h;
                            } else {
                                prim->uv0.byte[1] = uv0;
                                prim->uv1.byte[1] = uv1;
                                prim->uv2.byte[1] = uv2;
                            }
                        }
                        twin = (DR_TWIN *)tri;
                        tri = (EffectGouraudTexTri *)(twin + 1);
                        setTexWindow(twin, &arg0->unk24);
                        addPrim(ot, twin);
                        addPrim(ot, prim);
                        twin = (DR_TWIN *)tri;
                        tri = (EffectGouraudTexTri *)(twin + 1);
                        setTexWindow(twin, &arg0->unk2C);
                        addPrim(ot, twin);
                    } else {
                        addPrim(ot, prim);
                    }
                }
            }
        }
    }
    arg0->unk34 = (s32 *)entry;
    return (EffectTri *)tri;
}

static EffectTri *func_801A21BC(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitGouraudTexQuad *entry;
    EffectGouraudTexQuad *quad;
    EffectGouraudTexQuad *prim;
    DR_TPAGE *tpage;
    DR_TWIN *twin;
    u32 *ot;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;
    s32 u0;
    s32 u1;
    s32 u2;
    s32 u3;
    s32 v0;
    s32 v1;
    s32 v2;
    s32 v3;

    cursor = arg0->unk34;
    verts = arg0->unk4;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk34 = next;
    entry = (EffectEmitGouraudTexQuad *)next;
    for (i = 0, quad = (EffectGouraudTexQuad *)arg3; i < count; i++, entry++) {
        gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[entry->idx2]);
        gte_rtpt();
        setlen(quad, 12);
        quad->rgb0 = entry->colour0;
        if (arg0->unk1C & EFFECT_EMIT_G_SEMITRANS) {
            quad->rgb0 |= EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk1C & EFFECT_EMIT_G_OPAQUE) {
            quad->rgb0 &= ~EFFECT_PRIM_CODE(2);
        }
        quad->uv0.word = entry->uv0;
        quad->uv1.word = entry->uv1;
        quad->uv2.word = entry->uv23;
        quad->uv3.word = quad->uv2.word >> 16;
        gte_stflg(&arg0->unk44);
        if (!(arg0->unk44 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk38);
            if (arg0->unk38 >= 0 || (arg0->unk1C & EFFECT_EMIT_G_TWO_SIDED)) {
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
                    gte_stotz(&arg0->unk40);
                    if (arg0->unk1C & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&entry->colour1, &entry->colour2, &entry->colour3);
                        gte_lddp(arg0->unkC);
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
                    arg0->unk40 += arg0->unk18;
                    if (arg0->unk40 < 0) {
                        arg0->unk40 = 0;
                    }
                    ot = &arg1[arg0->unk40 >> arg2];
                    prim = quad;
                    quad++;
                    tpage = (DR_TPAGE *)quad;
                    quad = (EffectGouraudTexQuad *)(tpage + 1);
                    setDrawTPage(tpage, 0, 1, getTPage(0, 1, 0, 0));
                    addPrim(ot, tpage);
                    if ((arg0->unk22 | arg0->unk20) != 0) {
                        if (arg0->unk20 != 0) {
                            u0 = prim->uv0.byte[0] + arg0->unk20;
                            u1 = prim->uv1.byte[0] + arg0->unk20;
                            u2 = prim->uv2.byte[0] + arg0->unk20;
                            u3 = prim->uv3.byte[0] + arg0->unk20;
                            if ((u0 | u1 | u2 | u3) > 0xFF) {
                                prim->uv0.byte[0] = u0 - arg0->unk2C.w;
                                prim->uv1.byte[0] = u1 - arg0->unk2C.w;
                                prim->uv2.byte[0] = u2 - arg0->unk2C.w;
                                prim->uv3.byte[0] = u3 - arg0->unk2C.w;
                            } else {
                                prim->uv0.byte[0] = u0;
                                prim->uv1.byte[0] = u1;
                                prim->uv2.byte[0] = u2;
                                prim->uv3.byte[0] = u3;
                            }
                        }
                        if (arg0->unk22 != 0) {
                            v0 = prim->uv0.byte[1] + arg0->unk22;
                            v1 = prim->uv1.byte[1] + arg0->unk22;
                            v2 = prim->uv2.byte[1] + arg0->unk22;
                            v3 = prim->uv3.byte[1] + arg0->unk22;
                            if ((v0 | v1 | v2 | v3) > 0xFF) {
                                prim->uv0.byte[1] = v0 - arg0->unk2C.h;
                                prim->uv1.byte[1] = v1 - arg0->unk2C.h;
                                prim->uv2.byte[1] = v2 - arg0->unk2C.h;
                                prim->uv3.byte[1] = v3 - arg0->unk2C.h;
                            } else {
                                prim->uv0.byte[1] = v0;
                                prim->uv1.byte[1] = v1;
                                prim->uv2.byte[1] = v2;
                                prim->uv3.byte[1] = v3;
                            }
                        }
                        twin = (DR_TWIN *)quad;
                        quad = (EffectGouraudTexQuad *)(twin + 1);
                        setTexWindow(twin, &arg0->unk24);
                        addPrim(ot, twin);
                        addPrim(ot, prim);
                        twin = (DR_TWIN *)quad;
                        quad = (EffectGouraudTexQuad *)(twin + 1);
                        setTexWindow(twin, &arg0->unk2C);
                        addPrim(ot, twin);
                    } else {
                        addPrim(ot, prim);
                    }
                }
            }
        }
    }
    arg0->unk34 = (s32 *)entry;
    return (EffectTri *)quad;
}

EffectTri *func_801A2890(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    if (!(arg0->unk1C & EFFECT_EMIT_VERTS_SET)) {
        arg0->unk4 = (u32 *)(arg0->unk0 + 2);
    }
    arg0->unk34 = (s32 *)((u8 *)arg0->unk0 + arg0->unk0[0]);
    gte_SetFarColor(arg0->unk8.r, arg0->unk8.g, arg0->unk8.b);
    if (*arg0->unk34 != 0) {
        arg3 = func_801A0020(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk34++;
    }
    if (*arg0->unk34 != 0) {
        arg3 = func_801A03A4(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk34++;
    }
    if (*arg0->unk34 != 0) {
        arg3 = func_801A0780(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk34++;
    }
    if (*arg0->unk34 != 0) {
        arg3 = func_801A0D44(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk34++;
    }
    if (*arg0->unk34 != 0) {
        arg3 = func_801A13B0(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk34++;
    }
    if (*arg0->unk34 != 0) {
        arg3 = func_801A1774(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk34++;
    }
    if (*arg0->unk34 != 0) {
        arg3 = func_801A1BB8(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk34++;
    }
    if (*arg0->unk34 != 0) {
        arg3 = func_801A21BC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk34++;
    }
    return arg3;
}

static EffectTri *func_801A2ABC(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitTri *entry;
    EffectTri *tri;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk34;
    verts = arg0->unk4;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk34 = next;
    entry = (EffectEmitTri *)next;
    for (i = 0, tri = arg3; i < count; i++, entry++) {
        // The do/while (0) makes gcc count these uses of verts as one loop deeper, so
        // verts is given its register before entry and i, as in the original.
        do {
            gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[entry->idx2]);
        } while (0);
        gte_rtpt();
        setlen(tri, 4);
        tri->rgb = entry->colour;
        gte_stflg(&arg0->unk44);
        if (!(arg0->unk44 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk38);
            if (arg0->unk38 >= 0 || (arg0->unk1C & EFFECT_EMIT_TWO_SIDED)) {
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
                    gte_stotz(&arg0->unk40);
                    if (arg0->unk1C & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&tri->rgb);
                        gte_lddp(arg0->unkC);
                        gte_dpcs();
                        gte_strgb(&tri->rgb);
                    }
                    if (arg0->unk1C & EFFECT_EMIT_SEMITRANS) {
                        tri->rgb |= EFFECT_PRIM_CODE(2);
                    }
                    if (arg0->unk1C & EFFECT_EMIT_OPAQUE) {
                        tri->rgb &= ~EFFECT_PRIM_CODE(2);
                    }
                    arg0->unk40 += arg0->unk18;
                    if (arg0->unk40 < 0) {
                        arg0->unk40 = 0;
                    }
                    addPrim(&arg1[arg0->unk40 >> arg2], tri);
                    tri++;
                }
            }
        }
    }
    arg0->unk34 = (s32 *)entry;
    return tri;
}

static EffectTri *func_801A2DAC(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitQuad *entry;
    EffectQuad *quad;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk34;
    verts = arg0->unk4;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk34 = next;
    entry = (EffectEmitQuad *)next;
    for (i = 0, quad = (EffectQuad *)arg3; i < count; i++, entry++) {
        gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[entry->idx2]);
        gte_rtpt();
        setlen(quad, 5);
        quad->rgb = entry->colour;
        gte_stflg(&arg0->unk44);
        if (!(arg0->unk44 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk38);
            if (arg0->unk38 >= 0 || (arg0->unk1C & EFFECT_EMIT_TWO_SIDED)) {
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
                    gte_stotz(&arg0->unk40);
                    if (arg0->unk1C & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&quad->rgb);
                        gte_lddp(arg0->unkC);
                        gte_dpcs();
                        gte_strgb(&quad->rgb);
                    }
                    if (arg0->unk1C & EFFECT_EMIT_SEMITRANS) {
                        quad->rgb |= EFFECT_PRIM_CODE(2);
                    }
                    if (arg0->unk1C & EFFECT_EMIT_OPAQUE) {
                        quad->rgb &= ~EFFECT_PRIM_CODE(2);
                    }
                    arg0->unk40 += arg0->unk18;
                    if (arg0->unk40 < 0) {
                        arg0->unk40 = 0;
                    }
                    addPrim(&arg1[arg0->unk40 >> arg2], quad);
                    quad++;
                }
            }
        }
    }
    arg0->unk34 = (s32 *)entry;
    return (EffectTri *)quad;
}

static EffectTri *func_801A30F4(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitTexTri *entry;
    EffectTexTri *tri;
    EffectTexTri *prim;
    DR_TWIN *twin;
    u32 *ot;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;
    s32 uv0;
    s32 uv1;
    s32 uv2;

    cursor = arg0->unk34;
    verts = arg0->unk4;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk34 = next;
    entry = (EffectEmitTexTri *)next;
    for (i = 0, tri = (EffectTexTri *)arg3; i < count; i++, entry++) {
        // The do/while (0) makes gcc count these uses of verts as one loop deeper, so
        // verts is given its register before entry and i, as in the original.
        do {
            gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[(u16)entry->idx2uv2]);
        } while (0);
        gte_rtpt();
        setlen(tri, 7);
        tri->rgb = entry->colour;
        tri->uv0.word = entry->uv0;
        tri->uv1.word = entry->uv1;
        tri->uv2.word = entry->idx2uv2 >> 16;
        gte_stflg(&arg0->unk44);
        if (!(arg0->unk44 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk38);
            if (arg0->unk38 >= 0 || (arg0->unk1C & EFFECT_EMIT_TWO_SIDED)) {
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
                    gte_stotz(&arg0->unk40);
                    if (arg0->unk1C & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&tri->rgb);
                        gte_lddp(arg0->unkC);
                        gte_dpcs();
                        gte_strgb(&tri->rgb);
                    }
                    if (arg0->unk1C & EFFECT_EMIT_SEMITRANS) {
                        tri->rgb |= EFFECT_PRIM_CODE(2);
                    }
                    if (arg0->unk1C & EFFECT_EMIT_OPAQUE) {
                        tri->rgb &= ~EFFECT_PRIM_CODE(2);
                    }
                    arg0->unk40 += arg0->unk18;
                    if (arg0->unk40 < 0) {
                        arg0->unk40 = 0;
                    }
                    ot = &arg1[arg0->unk40 >> arg2];
                    if ((arg0->unk22 | arg0->unk20) != 0) {
                        if (arg0->unk20 != 0) {
                            uv0 = tri->uv0.byte[0] + arg0->unk20;
                            uv1 = tri->uv1.byte[0] + arg0->unk20;
                            uv2 = tri->uv2.byte[0] + arg0->unk20;
                            if ((uv0 | uv1 | uv2) > 0xFF) {
                                tri->uv0.byte[0] = uv0 - arg0->unk2C.w;
                                tri->uv1.byte[0] = uv1 - arg0->unk2C.w;
                                tri->uv2.byte[0] = uv2 - arg0->unk2C.w;
                            } else {
                                tri->uv0.byte[0] = uv0;
                                tri->uv1.byte[0] = uv1;
                                tri->uv2.byte[0] = uv2;
                            }
                        }
                        if (arg0->unk22 != 0) {
                            uv0 = tri->uv0.byte[1] + arg0->unk22;
                            uv1 = tri->uv1.byte[1] + arg0->unk22;
                            uv2 = tri->uv2.byte[1] + arg0->unk22;
                            if ((uv0 | uv1 | uv2) > 0xFF) {
                                tri->uv0.byte[1] = uv0 - arg0->unk2C.h;
                                tri->uv1.byte[1] = uv1 - arg0->unk2C.h;
                                tri->uv2.byte[1] = uv2 - arg0->unk2C.h;
                            } else {
                                tri->uv0.byte[1] = uv0;
                                tri->uv1.byte[1] = uv1;
                                tri->uv2.byte[1] = uv2;
                            }
                        }
                        prim = tri++;
                        twin = (DR_TWIN *)tri;
                        tri = (EffectTexTri *)(twin + 1);
                        setTexWindow(twin, &arg0->unk24);
                        addPrim(ot, twin);
                        addPrim(ot, prim);
                        twin = (DR_TWIN *)tri;
                        tri = (EffectTexTri *)(twin + 1);
                        setTexWindow(twin, &arg0->unk2C);
                        addPrim(ot, twin);
                    } else {
                        addPrim(ot, tri);
                        tri++;
                    }
                }
            }
        }
    }
    arg0->unk34 = (s32 *)entry;
    return (EffectTri *)tri;
}

static EffectTri *func_801A367C(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitTexQuad *entry;
    EffectTexQuad *quad;
    EffectTexQuad *prim;
    DR_TWIN *twin;
    u32 *ot;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;
    s32 uv0;
    s32 uv1;
    s32 uv2;
    s32 uv3;

    cursor = arg0->unk34;
    verts = arg0->unk4;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk34 = next;
    entry = (EffectEmitTexQuad *)next;
    for (i = 0, quad = (EffectTexQuad *)arg3; i < count; i++, entry++) {
        gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[entry->idx2]);
        gte_rtpt();
        setlen(quad, 9);
        quad->rgb = entry->colour;
        quad->uv0.word = entry->uv0;
        quad->uv1.word = entry->uv1;
        quad->uv2.word = entry->uv23;
        quad->uv3.word = quad->uv2.word >> 16;
        gte_stflg(&arg0->unk44);
        if (!(arg0->unk44 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk38);
            if (arg0->unk38 >= 0 || (arg0->unk1C & EFFECT_EMIT_TWO_SIDED)) {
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
                    gte_stotz(&arg0->unk40);
                    if (arg0->unk1C & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&quad->rgb);
                        gte_lddp(arg0->unkC);
                        gte_dpcs();
                        gte_strgb(&quad->rgb);
                    }
                    if (arg0->unk1C & EFFECT_EMIT_SEMITRANS) {
                        quad->rgb |= EFFECT_PRIM_CODE(2);
                    }
                    if (arg0->unk1C & EFFECT_EMIT_OPAQUE) {
                        quad->rgb &= ~EFFECT_PRIM_CODE(2);
                    }
                    arg0->unk40 += arg0->unk18;
                    if (arg0->unk40 < 0) {
                        arg0->unk40 = 0;
                    }
                    ot = &arg1[arg0->unk40 >> arg2];
                    if ((arg0->unk22 | arg0->unk20) != 0) {
                        if (arg0->unk20 != 0) {
                            uv0 = quad->uv0.byte[0] + arg0->unk20;
                            uv1 = quad->uv1.byte[0] + arg0->unk20;
                            uv2 = quad->uv2.byte[0] + arg0->unk20;
                            uv3 = quad->uv3.byte[0] + arg0->unk20;
                            if ((uv0 | uv1 | uv2 | uv3) > 0xFF) {
                                quad->uv0.byte[0] = uv0 - arg0->unk2C.w;
                                quad->uv1.byte[0] = uv1 - arg0->unk2C.w;
                                quad->uv2.byte[0] = uv2 - arg0->unk2C.w;
                                quad->uv3.byte[0] = uv3 - arg0->unk2C.w;
                            } else {
                                quad->uv0.byte[0] = uv0;
                                quad->uv1.byte[0] = uv1;
                                quad->uv2.byte[0] = uv2;
                                quad->uv3.byte[0] = uv3;
                            }
                        }
                        if (arg0->unk22 != 0) {
                            uv0 = quad->uv0.byte[1] + arg0->unk22;
                            uv1 = quad->uv1.byte[1] + arg0->unk22;
                            uv2 = quad->uv2.byte[1] + arg0->unk22;
                            uv3 = quad->uv3.byte[1] + arg0->unk22;
                            if ((uv0 | uv1 | uv2 | uv3) > 0xFF) {
                                quad->uv0.byte[1] = uv0 - arg0->unk2C.h;
                                quad->uv1.byte[1] = uv1 - arg0->unk2C.h;
                                quad->uv2.byte[1] = uv2 - arg0->unk2C.h;
                                quad->uv3.byte[1] = uv3 - arg0->unk2C.h;
                            } else {
                                quad->uv0.byte[1] = uv0;
                                quad->uv1.byte[1] = uv1;
                                quad->uv2.byte[1] = uv2;
                                quad->uv3.byte[1] = uv3;
                            }
                        }
                        prim = quad++;
                        twin = (DR_TWIN *)quad;
                        quad = (EffectTexQuad *)(twin + 1);
                        setTexWindow(twin, &arg0->unk24);
                        addPrim(ot, twin);
                        addPrim(ot, prim);
                        twin = (DR_TWIN *)quad;
                        quad = (EffectTexQuad *)(twin + 1);
                        setTexWindow(twin, &arg0->unk2C);
                        addPrim(ot, twin);
                    } else {
                        addPrim(ot, quad);
                        quad++;
                    }
                }
            }
        }
    }
    arg0->unk34 = (s32 *)entry;
    return (EffectTri *)quad;
}

static EffectTri *func_801A3CA4(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitGouraudTri *entry;
    EffectGouraudTri *tri;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk34;
    verts = arg0->unk4;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk34 = next;
    entry = (EffectEmitGouraudTri *)next;
    for (i = 0, tri = (EffectGouraudTri *)arg3; i < count; i++, entry++) {
        // The do/while (0) makes gcc count these uses of verts as one loop deeper, so
        // verts is given its register before i, as in the original.
        do {
            gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[entry->idx2]);
        } while (0);
        gte_rtpt();
        setlen(tri, 6);
        tri->rgb0 = entry->colour0;
        gte_stflg(&arg0->unk44);
        if (!(arg0->unk44 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk38);
            if (arg0->unk38 >= 0 || (arg0->unk1C & EFFECT_EMIT_G_TWO_SIDED)) {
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
                    gte_stotz(&arg0->unk40);
                    if (arg0->unk1C & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&entry->colour1, &entry->colour2, &tri->rgb0);
                        gte_lddp(arg0->unkC);
                        gte_dpct();
                        gte_strgb3(&tri->rgb1, &tri->rgb2, &tri->rgb0);
                    } else {
                        tri->rgb1 = entry->colour1;
                        tri->rgb2 = entry->colour2;
                    }
                    if (arg0->unk1C & EFFECT_EMIT_G_SEMITRANS) {
                        tri->rgb0 |= EFFECT_PRIM_CODE(2);
                    }
                    if (arg0->unk1C & EFFECT_EMIT_G_OPAQUE) {
                        tri->rgb0 &= ~EFFECT_PRIM_CODE(2);
                    }
                    arg0->unk40 += arg0->unk18;
                    if (arg0->unk40 < 0) {
                        arg0->unk40 = 0;
                    }
                    addPrim(&arg1[arg0->unk40 >> arg2], tri);
                    tri++;
                }
            }
        }
    }
    arg0->unk34 = (s32 *)entry;
    return (EffectTri *)tri;
}

static EffectTri *func_801A3FD0(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitGouraudQuad *entry;
    EffectGouraudQuad *quad;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk34;
    verts = arg0->unk4;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk34 = next;
    entry = (EffectEmitGouraudQuad *)next;
    for (i = 0, quad = (EffectGouraudQuad *)arg3; i < count; i++, entry++) {
        gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[entry->idx2]);
        gte_rtpt();
        setlen(quad, 8);
        quad->rgb0 = entry->colour0;
        gte_stflg(&arg0->unk44);
        if (!(arg0->unk44 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk38);
            if (arg0->unk38 >= 0 || (arg0->unk1C & EFFECT_EMIT_G_TWO_SIDED)) {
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
                    gte_stotz(&arg0->unk40);
                    if (arg0->unk1C & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&entry->colour1, &entry->colour2, &entry->colour3);
                        gte_lddp(arg0->unkC);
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
                    if (arg0->unk1C & EFFECT_EMIT_G_SEMITRANS) {
                        quad->rgb0 |= EFFECT_PRIM_CODE(2);
                    }
                    if (arg0->unk1C & EFFECT_EMIT_G_OPAQUE) {
                        quad->rgb0 &= ~EFFECT_PRIM_CODE(2);
                    }
                    arg0->unk40 += arg0->unk18;
                    if (arg0->unk40 < 0) {
                        arg0->unk40 = 0;
                    }
                    addPrim(&arg1[arg0->unk40 >> arg2], quad);
                    quad++;
                }
            }
        }
    }
    arg0->unk34 = (s32 *)entry;
    return (EffectTri *)quad;
}

static EffectTri *func_801A437C(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitGouraudTexTri *entry;
    EffectGouraudTexTri *tri;
    EffectGouraudTexTri *prim;
    DR_TWIN *twin;
    u32 *ot;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;
    s32 idx0;
    s32 idx1;
    s32 idx2;
    s32 uv0;
    s32 uv1;
    s32 uv2;

    cursor = arg0->unk34;
    verts = arg0->unk4;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk34 = next;
    entry = (EffectEmitGouraudTexTri *)next;
    for (i = 0, tri = (EffectGouraudTexTri *)arg3; i < count; i++, entry++) {
        // The do/while (0) makes gcc count these uses of verts as one loop deeper, so
        // verts is given its register before i, as in the original. The indices are read
        // outside it because entry would otherwise be given its register too early.
        idx0 = entry->idx0;
        idx1 = entry->idx1;
        idx2 = (u16)entry->idx2uv2;
        do {
            gte_ldv3(&verts[idx0], &verts[idx1], &verts[idx2]);
        } while (0);
        gte_rtpt();
        setlen(tri, 9);
        tri->rgb0 = entry->colour0;
        tri->uv0.word = entry->uv0;
        tri->uv1.word = entry->uv1;
        tri->uv2.word = entry->idx2uv2 >> 16;
        gte_stflg(&arg0->unk44);
        if (!(arg0->unk44 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk38);
            if (arg0->unk38 >= 0 || (arg0->unk1C & EFFECT_EMIT_G_TWO_SIDED)) {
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
                    gte_stotz(&arg0->unk40);
                    if (arg0->unk1C & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&entry->colour1, &entry->colour2, &tri->rgb0);
                        gte_lddp(arg0->unkC);
                        gte_dpct();
                        gte_strgb3(&tri->rgb1, &tri->rgb2, &tri->rgb0);
                    } else {
                        tri->rgb1 = entry->colour1;
                        tri->rgb2 = entry->colour2;
                    }
                    if (arg0->unk1C & EFFECT_EMIT_G_SEMITRANS) {
                        tri->rgb0 |= EFFECT_PRIM_CODE(2);
                    }
                    if (arg0->unk1C & EFFECT_EMIT_G_OPAQUE) {
                        tri->rgb0 &= ~EFFECT_PRIM_CODE(2);
                    }
                    arg0->unk40 += arg0->unk18;
                    if (arg0->unk40 < 0) {
                        arg0->unk40 = 0;
                    }
                    ot = &arg1[arg0->unk40 >> arg2];
                    if ((arg0->unk22 | arg0->unk20) != 0) {
                        if (arg0->unk20 != 0) {
                            uv0 = tri->uv0.byte[0] + arg0->unk20;
                            uv1 = tri->uv1.byte[0] + arg0->unk20;
                            uv2 = tri->uv2.byte[0] + arg0->unk20;
                            if ((uv0 | uv1 | uv2) > 0xFF) {
                                tri->uv0.byte[0] = uv0 - arg0->unk2C.w;
                                tri->uv1.byte[0] = uv1 - arg0->unk2C.w;
                                tri->uv2.byte[0] = uv2 - arg0->unk2C.w;
                            } else {
                                tri->uv0.byte[0] = uv0;
                                tri->uv1.byte[0] = uv1;
                                tri->uv2.byte[0] = uv2;
                            }
                        }
                        if (arg0->unk22 != 0) {
                            uv0 = tri->uv0.byte[1] + arg0->unk22;
                            uv1 = tri->uv1.byte[1] + arg0->unk22;
                            uv2 = tri->uv2.byte[1] + arg0->unk22;
                            if ((uv0 | uv1 | uv2) > 0xFF) {
                                tri->uv0.byte[1] = uv0 - arg0->unk2C.h;
                                tri->uv1.byte[1] = uv1 - arg0->unk2C.h;
                                tri->uv2.byte[1] = uv2 - arg0->unk2C.h;
                            } else {
                                tri->uv0.byte[1] = uv0;
                                tri->uv1.byte[1] = uv1;
                                tri->uv2.byte[1] = uv2;
                            }
                        }
                        prim = tri++;
                        twin = (DR_TWIN *)tri;
                        tri = (EffectGouraudTexTri *)(twin + 1);
                        setTexWindow(twin, &arg0->unk24);
                        addPrim(ot, twin);
                        addPrim(ot, prim);
                        twin = (DR_TWIN *)tri;
                        tri = (EffectGouraudTexTri *)(twin + 1);
                        setTexWindow(twin, &arg0->unk2C);
                        addPrim(ot, twin);
                    } else {
                        addPrim(ot, tri);
                        tri++;
                    }
                }
            }
        }
    }
    arg0->unk34 = (s32 *)entry;
    return (EffectTri *)tri;
}

static EffectTri *func_801A4944(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitGouraudTexQuad *entry;
    EffectGouraudTexQuad *quad;
    EffectGouraudTexQuad *prim;
    DR_TWIN *twin;
    u32 *ot;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;
    s32 uv0;
    s32 uv1;
    s32 uv2;
    s32 uv3;

    cursor = arg0->unk34;
    verts = arg0->unk4;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk34 = next;
    entry = (EffectEmitGouraudTexQuad *)next;
    for (i = 0, quad = (EffectGouraudTexQuad *)arg3; i < count; i++, entry++) {
        gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[entry->idx2]);
        gte_rtpt();
        setlen(quad, 12);
        quad->rgb0 = entry->colour0;
        quad->uv0.word = entry->uv0;
        quad->uv1.word = entry->uv1;
        quad->uv2.word = entry->uv23;
        quad->uv3.word = quad->uv2.word >> 16;
        gte_stflg(&arg0->unk44);
        if (!(arg0->unk44 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk38);
            if (arg0->unk38 >= 0 || (arg0->unk1C & EFFECT_EMIT_G_TWO_SIDED)) {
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
                    gte_stotz(&arg0->unk40);
                    if (arg0->unk1C & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&entry->colour1, &entry->colour2, &entry->colour3);
                        gte_lddp(arg0->unkC);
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
                    if (arg0->unk1C & EFFECT_EMIT_G_SEMITRANS) {
                        quad->rgb0 |= EFFECT_PRIM_CODE(2);
                    }
                    if (arg0->unk1C & EFFECT_EMIT_G_OPAQUE) {
                        quad->rgb0 &= ~EFFECT_PRIM_CODE(2);
                    }
                    arg0->unk40 += arg0->unk18;
                    if (arg0->unk40 < 0) {
                        arg0->unk40 = 0;
                    }
                    ot = &arg1[arg0->unk40 >> arg2];
                    if ((arg0->unk22 | arg0->unk20) != 0) {
                        if (arg0->unk20 != 0) {
                            uv0 = quad->uv0.byte[0] + arg0->unk20;
                            uv1 = quad->uv1.byte[0] + arg0->unk20;
                            uv2 = quad->uv2.byte[0] + arg0->unk20;
                            uv3 = quad->uv3.byte[0] + arg0->unk20;
                            if ((uv0 | uv1 | uv2 | uv3) > 0xFF) {
                                quad->uv0.byte[0] = uv0 - arg0->unk2C.w;
                                quad->uv1.byte[0] = uv1 - arg0->unk2C.w;
                                quad->uv2.byte[0] = uv2 - arg0->unk2C.w;
                                quad->uv3.byte[0] = uv3 - arg0->unk2C.w;
                            } else {
                                quad->uv0.byte[0] = uv0;
                                quad->uv1.byte[0] = uv1;
                                quad->uv2.byte[0] = uv2;
                                quad->uv3.byte[0] = uv3;
                            }
                        }
                        if (arg0->unk22 != 0) {
                            uv0 = quad->uv0.byte[1] + arg0->unk22;
                            uv1 = quad->uv1.byte[1] + arg0->unk22;
                            uv2 = quad->uv2.byte[1] + arg0->unk22;
                            uv3 = quad->uv3.byte[1] + arg0->unk22;
                            if ((uv0 | uv1 | uv2 | uv3) > 0xFF) {
                                quad->uv0.byte[1] = uv0 - arg0->unk2C.h;
                                quad->uv1.byte[1] = uv1 - arg0->unk2C.h;
                                quad->uv2.byte[1] = uv2 - arg0->unk2C.h;
                                quad->uv3.byte[1] = uv3 - arg0->unk2C.h;
                            } else {
                                quad->uv0.byte[1] = uv0;
                                quad->uv1.byte[1] = uv1;
                                quad->uv2.byte[1] = uv2;
                                quad->uv3.byte[1] = uv3;
                            }
                        }
                        prim = quad++;
                        twin = (DR_TWIN *)quad;
                        quad = (EffectGouraudTexQuad *)(twin + 1);
                        setTexWindow(twin, &arg0->unk24);
                        addPrim(ot, twin);
                        addPrim(ot, prim);
                        twin = (DR_TWIN *)quad;
                        quad = (EffectGouraudTexQuad *)(twin + 1);
                        setTexWindow(twin, &arg0->unk2C);
                        addPrim(ot, twin);
                    } else {
                        addPrim(ot, quad);
                        quad++;
                    }
                }
            }
        }
    }
    arg0->unk34 = (s32 *)entry;
    return (EffectTri *)quad;
}

EffectTri *func_801A4FD4(func_801A2890_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    if (!(arg0->unk1C & EFFECT_EMIT_VERTS_SET)) {
        arg0->unk4 = (u32 *)(arg0->unk0 + 2);
    }
    arg0->unk34 = (s32 *)((u8 *)arg0->unk0 + arg0->unk0[0]);
    gte_SetFarColor(arg0->unk8.r, arg0->unk8.g, arg0->unk8.b);
    if (*arg0->unk34 != 0) {
        arg3 = func_801A2ABC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk34++;
    }
    if (*arg0->unk34 != 0) {
        arg3 = func_801A2DAC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk34++;
    }
    if (*arg0->unk34 != 0) {
        arg3 = func_801A30F4(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk34++;
    }
    if (*arg0->unk34 != 0) {
        arg3 = func_801A367C(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk34++;
    }
    if (*arg0->unk34 != 0) {
        arg3 = func_801A3CA4(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk34++;
    }
    if (*arg0->unk34 != 0) {
        arg3 = func_801A3FD0(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk34++;
    }
    if (*arg0->unk34 != 0) {
        arg3 = func_801A437C(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk34++;
    }
    if (*arg0->unk34 != 0) {
        arg3 = func_801A4944(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk34++;
    }
    return arg3;
}
