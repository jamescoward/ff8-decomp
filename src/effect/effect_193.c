/**
 * @file effect_193.c
 * @brief Shot - Dark Shot
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "effect/lib/emit_mode.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libcd.h"

extern func_800B2A84_List D_801D7174;

extern s32 D_801D712C;

extern EffectAnimSet *D_801D7124;

extern u8 D_801A4FA4[];

void func_801A36B4(void);

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801A15C4_work;

extern BattleSpriteAnim D_801D5F80;

typedef struct {
    /** 0x00 */ SVECTOR unk00;
    /** 0x08 */ MATRIX unk08;
} D_801D8DE4_Struct;

extern D_801D8DE4_Struct D_801D8DE4[];

extern void *D_801D8DC8;

extern BattleSpriteAnim D_801D5EA4;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ u16 unk1C;
    /** 0x1E */ s16 unk1E;
} D_801D7F94_Node;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801D7174_Node;

extern u8 *D_801D8DC4;

typedef struct {
    /** 0x00 */ EffectPrimBuild build;
    /** 0x34 */ u8 pad34[0x24];
    /** 0x58 */ u32 unk58;
} func_801A0FF4_arg0;

static EffectTri *func_801A0B98(func_801A0FF4_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);

static EffectTri *func_801A07C8(func_801A0FF4_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);

static EffectTri *func_801A03D4(func_801A0FF4_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);

static EffectTri *func_801A0044(func_801A0FF4_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801A126C_unk078;

static void func_801A11B4(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801D8DC4 = D_801A4FA4;
    D_801D7124 = arg0;
    D_801D712C = arg0->slot;
    func_801A36B4();
    return &D_801D7174;
}

static EffectTri *func_801A0044(func_801A0FF4_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitTexTri *tri;
    EffectTexTri *prim;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    i = 0;
    prim = (EffectTexTri *)arg3;
    cursor = arg0->build.cursor;
    verts = arg0->build.verts;
    count = cursor[0];
    next = cursor + 1;
    arg0->build.cursor = next;
    tri = (EffectEmitTexTri *)next;
    if (count > 0) {
        do {
            do {
                gte_ldv3(&verts[tri->idx0], &verts[tri->idx1],
                         &verts[(u16)tri->idx2uv2]);
            } while (0);
            gte_rtpt();
            setlen(prim, 8);
            colour = tri->colour;
            prim->rgb = colour;
            if (arg0->build.flags & EFFECT_EMIT_SEMITRANS) {
                prim->rgb = colour | EFFECT_PRIM_CODE(2);
            }
            if (arg0->build.flags & EFFECT_EMIT_OPAQUE) {
                prim->rgb &= ~EFFECT_PRIM_CODE(2);
            }
            prim->uv0.word = tri->uv0 + arg0->build.unk018;
            prim->uv1.word = tri->uv1 + arg0->build.unk018;
            prim->uv2.word = (tri->idx2uv2 >> 16) + arg0->build.unk018;
            gte_stflg(&arg0->build.gteFlag);
            if (!(arg0->build.gteFlag & EFFECT_GTE_OUT_OF_RANGE)) {
                gte_nclip();
                if (arg0->build.flags & EFFECT_EMIT_TPAGE_ADD) {
                    prim->uv1.h.id = prim->uv1.h.id + arg0->build.tpage;
                } else if (arg0->build.flags & EFFECT_EMIT_TPAGE_SET) {
                    prim->uv1.h.id = arg0->build.tpage;
                }
                if (arg0->build.flags & EFFECT_EMIT_CLUT_ADD) {
                    prim->uv0.h.id = prim->uv0.h.id + arg0->build.clut;
                } else if (arg0->build.flags & EFFECT_EMIT_CLUT_SET) {
                    prim->uv0.h.id = arg0->build.clut;
                }
                reject = 0;
                gte_stopz(&arg0->build.nclip);
                if (arg0->build.nclip != 0 &&
                    (arg0->build.nclip >= 0 || (arg0->build.flags & EFFECT_EMIT_TWO_SIDED))) {
                    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                    gte_avsz3();
                    if (prim->x0 >= EFFECT_EMIT_CLIP_X) {
                        reject = EFFECT_CLIP_X0;
                    }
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
                    if ((reject & EFFECT_CLIP_TRI_X) != EFFECT_CLIP_TRI_X &&
                        (reject & EFFECT_CLIP_TRI_Y) != EFFECT_CLIP_TRI_Y) {
                        gte_stotz(&arg0->build.otz);
                        if (arg0->build.flags & EFFECT_EMIT_DEPTH_CUE) {
                            gte_ldrgb(&prim->rgb);
                            gte_lddp(arg0->build.depth);
                            gte_dpcs();
                            gte_strgb(&prim->rgb);
                        }
                        prim->unk020 = arg0->unk58;
                        addPrim(&arg1[arg0->build.otz >> arg2], prim);
                        prim++;
                    }
                }
            }
            do {
                i++;
            } while (0);
            tri++;
        } while (i < count);
    }
    arg0->build.cursor = (s32 *)tri;
    return (EffectTri *)prim;
}

static EffectTri *func_801A03D4(func_801A0FF4_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitTexQuad *quad;
    EffectTexQuad *prim;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    u32 colour;
    u32 uv;
    s32 count;
    s32 reject;
    s32 i;

    i = 0;
    prim = (EffectTexQuad *)arg3;
    cursor = arg0->build.cursor;
    verts = arg0->build.verts;
    count = cursor[0];
    next = cursor + 1;
    arg0->build.cursor = next;
    quad = (EffectEmitTexQuad *)next;
    if (count > 0) {
        do {
            gte_ldv3(&verts[quad->idx0], &verts[quad->idx1],
                     &verts[quad->idx2]);
            gte_rtpt();
            setlen(prim, 0xA);
            colour = quad->colour;
            prim->rgb = colour;
            if (arg0->build.flags & EFFECT_EMIT_SEMITRANS) {
                prim->rgb = colour | EFFECT_PRIM_CODE(2);
            }
            if (arg0->build.flags & EFFECT_EMIT_OPAQUE) {
                prim->rgb &= ~EFFECT_PRIM_CODE(2);
            }
            prim->uv0.word = quad->uv0 + arg0->build.unk018;
            prim->uv1.word = quad->uv1 + arg0->build.unk018;
            uv = quad->uv23 + (arg0->build.unk018 + (arg0->build.unk018 << 16));
            prim->uv2.word = uv;
            prim->uv3.word = uv >> 16;
            gte_stflg(&arg0->build.gteFlag);
            if (!(arg0->build.gteFlag & EFFECT_GTE_OUT_OF_RANGE)) {
                gte_nclip();
                if (arg0->build.flags & EFFECT_EMIT_TPAGE_ADD) {
                    prim->uv1.h.id = prim->uv1.h.id + arg0->build.tpage;
                } else if (arg0->build.flags & EFFECT_EMIT_TPAGE_SET) {
                    prim->uv1.h.id = arg0->build.tpage;
                }
                if (arg0->build.flags & EFFECT_EMIT_CLUT_ADD) {
                    prim->uv0.h.id = prim->uv0.h.id + arg0->build.clut;
                } else if (arg0->build.flags & EFFECT_EMIT_CLUT_SET) {
                    prim->uv0.h.id = arg0->build.clut;
                }
                reject = 0;
                gte_stopz(&arg0->build.nclip);
                if (arg0->build.nclip != 0 &&
                    (arg0->build.nclip >= 0 || (arg0->build.flags & EFFECT_EMIT_TWO_SIDED))) {
                    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                    gte_ldv0(&verts[quad->idx3]);
                    gte_rtps();
                    if (prim->x0 >= EFFECT_EMIT_CLIP_X) {
                        reject = EFFECT_CLIP_X0;
                    }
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
                    if ((reject & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X &&
                        (reject & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                        gte_stotz(&arg0->build.otz);
                        if (arg0->build.flags & EFFECT_EMIT_DEPTH_CUE) {
                            gte_ldrgb(&prim->rgb);
                            gte_lddp(arg0->build.depth);
                            gte_dpcs();
                            gte_strgb(&prim->rgb);
                        }
                        prim->unk028 = arg0->unk58;
                        addPrim(&arg1[arg0->build.otz >> arg2], prim);
                        prim++;
                    }
                }
            }
            do {
                i++;
            } while (0);
            quad++;
        } while (i < count);
    }
    arg0->build.cursor = (s32 *)quad;
    return (EffectTri *)prim;
}

static EffectTri *func_801A07C8(func_801A0FF4_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitGouraudTexTri *tri;
    EffectGouraudTexTri *prim;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    i = 0;
    prim = (EffectGouraudTexTri *)arg3;
    cursor = arg0->build.cursor;
    verts = arg0->build.verts;
    count = cursor[0];
    next = cursor + 1;
    arg0->build.cursor = next;
    tri = (EffectEmitGouraudTexTri *)next;
    if (count > 0) {
        do {
            do {
                gte_ldv3(&verts[tri->idx0], &verts[tri->idx1],
                         &verts[(u16)tri->idx2uv2]);
            } while (0);
            gte_rtpt();
            setlen(prim, 0xA);
            colour = tri->colour0;
            prim->rgb0 = colour;
            if (arg0->build.flags & EFFECT_EMIT_G_SEMITRANS) {
                prim->rgb0 = colour | EFFECT_PRIM_CODE(2);
            }
            if (arg0->build.flags & EFFECT_EMIT_G_OPAQUE) {
                prim->rgb0 &= ~EFFECT_PRIM_CODE(2);
            }
            prim->uv0.word = tri->uv0 + arg0->build.unk018;
            prim->uv1.word = tri->uv1 + arg0->build.unk018;
            prim->uv2.word = (tri->idx2uv2 >> 16) + arg0->build.unk018;
            gte_stflg(&arg0->build.gteFlag);
            if (!(arg0->build.gteFlag & EFFECT_GTE_OUT_OF_RANGE)) {
                gte_nclip();
                if (arg0->build.flags & EFFECT_EMIT_TPAGE_ADD) {
                    prim->uv1.h.id = prim->uv1.h.id + arg0->build.tpage;
                } else if (arg0->build.flags & EFFECT_EMIT_TPAGE_SET) {
                    prim->uv1.h.id = arg0->build.tpage;
                }
                if (arg0->build.flags & EFFECT_EMIT_CLUT_ADD) {
                    prim->uv0.h.id = prim->uv0.h.id + arg0->build.clut;
                } else if (arg0->build.flags & EFFECT_EMIT_CLUT_SET) {
                    prim->uv0.h.id = arg0->build.clut;
                }
                reject = 0;
                gte_stopz(&arg0->build.nclip);
                if (arg0->build.nclip != 0 &&
                    (arg0->build.nclip >= 0 || (arg0->build.flags & EFFECT_EMIT_G_TWO_SIDED))) {
                    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                    gte_avsz3();
                    if (prim->x0 >= EFFECT_EMIT_CLIP_X) {
                        reject = EFFECT_CLIP_X0;
                    }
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
                    if ((reject & EFFECT_CLIP_TRI_X) != EFFECT_CLIP_TRI_X &&
                        (reject & EFFECT_CLIP_TRI_Y) != EFFECT_CLIP_TRI_Y) {
                        gte_stotz(&arg0->build.otz);
                        if (arg0->build.flags & EFFECT_EMIT_G_DEPTH_CUE) {
                            gte_ldrgb3(&tri->colour1, &tri->colour2,
                                       &prim->rgb0);
                            gte_lddp(arg0->build.depth);
                            gte_dpct();
                            gte_strgb3(&prim->rgb1, &prim->rgb2, &prim->rgb0);
                        } else {
                            prim->rgb1 = tri->colour1;
                            prim->rgb2 = tri->colour2;
                        }
                        prim->unk028 = arg0->unk58;
                        addPrim(&arg1[arg0->build.otz >> arg2], prim);
                        prim++;
                    }
                }
            }
            do {
                i++;
            } while (0);
            tri++;
        } while (i < count);
    }
    arg0->build.cursor = (s32 *)tri;
    return (EffectTri *)prim;
}

static EffectTri *func_801A0B98(func_801A0FF4_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitGouraudTexQuad *quad;
    EffectGouraudTexQuad *prim;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    u32 colour;
    u32 uv;
    s32 count;
    s32 reject;
    s32 i;

    i = 0;
    prim = (EffectGouraudTexQuad *)arg3;
    cursor = arg0->build.cursor;
    verts = arg0->build.verts;
    count = cursor[0];
    next = cursor + 1;
    arg0->build.cursor = next;
    quad = (EffectEmitGouraudTexQuad *)next;
    if (count > 0) {
        do {
            gte_ldv3(&verts[quad->idx0], &verts[quad->idx1],
                     &verts[quad->idx2]);
            gte_rtpt();
            setlen(prim, 0xD);
            colour = quad->colour0;
            prim->rgb0 = colour;
            if (arg0->build.flags & EFFECT_EMIT_G_SEMITRANS) {
                prim->rgb0 = colour | EFFECT_PRIM_CODE(2);
            }
            if (arg0->build.flags & EFFECT_EMIT_G_OPAQUE) {
                prim->rgb0 &= ~EFFECT_PRIM_CODE(2);
            }
            prim->uv0.word = quad->uv0 + arg0->build.unk018;
            prim->uv1.word = quad->uv1 + arg0->build.unk018;
            uv = quad->uv23 + (arg0->build.unk018 + (arg0->build.unk018 << 16));
            prim->uv2.word = uv;
            prim->uv3.word = uv >> 16;
            gte_stflg(&arg0->build.gteFlag);
            if (!(arg0->build.gteFlag & EFFECT_GTE_OUT_OF_RANGE)) {
                gte_nclip();
                if (arg0->build.flags & EFFECT_EMIT_TPAGE_ADD) {
                    prim->uv1.h.id = prim->uv1.h.id + arg0->build.tpage;
                } else if (arg0->build.flags & EFFECT_EMIT_TPAGE_SET) {
                    prim->uv1.h.id = arg0->build.tpage;
                }
                if (arg0->build.flags & EFFECT_EMIT_CLUT_ADD) {
                    prim->uv0.h.id = prim->uv0.h.id + arg0->build.clut;
                } else if (arg0->build.flags & EFFECT_EMIT_CLUT_SET) {
                    prim->uv0.h.id = arg0->build.clut;
                }
                reject = 0;
                gte_stopz(&arg0->build.nclip);
                if (arg0->build.nclip != 0 &&
                    (arg0->build.nclip >= 0 || (arg0->build.flags & EFFECT_EMIT_G_TWO_SIDED))) {
                    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                    gte_ldv0(&verts[quad->idx3]);
                    gte_rtps();
                    if (prim->x0 >= EFFECT_EMIT_CLIP_X) {
                        reject = EFFECT_CLIP_X0;
                    }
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
                    if ((reject & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X &&
                        (reject & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                        gte_stotz(&arg0->build.otz);
                        if (arg0->build.flags & EFFECT_EMIT_G_DEPTH_CUE) {
                            gte_ldrgb3(&quad->colour1, &quad->colour2,
                                       &quad->colour3);
                            gte_lddp(arg0->build.depth);
                            gte_dpct();
                            gte_strgb3(&prim->rgb1, &prim->rgb2, &prim->rgb3);
                            gte_ldrgb(&prim->rgb0);
                            gte_dpcs();
                            gte_strgb(&prim->rgb0);
                        } else {
                            prim->rgb1 = quad->colour1;
                            prim->rgb2 = quad->colour2;
                            prim->rgb3 = quad->colour3;
                        }
                        prim->unk034 = arg0->unk58;
                        addPrim(&arg1[arg0->build.otz >> arg2], prim);
                        prim++;
                    }
                }
            }
            do {
                i++;
            } while (0);
            quad++;
        } while (i < count);
    }
    arg0->build.cursor = (s32 *)quad;
    return (EffectTri *)prim;
}

EffectTri *func_801A0FF4(func_801A0FF4_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    if (!(arg0->build.flags & EFFECT_EMIT_UNK2000)) {
        arg0->build.verts = (u32 *)(arg0->build.stream + 2);
    }
    arg0->build.cursor = (s32 *)((u8 *)arg0->build.stream + arg0->build.stream[0]);
    if (!(arg0->build.flags & EFFECT_EMIT_UNK1000)) {
        arg0->build.unk018 = 0;
    }
    arg0->unk58 = _get_mode(0, 1, 0x20);
    gte_SetFarColor(arg0->build.r, arg0->build.g, arg0->build.b);

    arg0->build.cursor += 2;
    if (*arg0->build.cursor != 0) {
        arg3 = func_801A0044(arg0, arg1, arg2, arg3);
    } else {
        arg0->build.cursor++;
    }
    if (*arg0->build.cursor != 0) {
        arg3 = func_801A03D4(arg0, arg1, arg2, arg3);
    } else {
        arg0->build.cursor++;
    }

    arg0->build.cursor += 2;
    if (*arg0->build.cursor != 0) {
        arg3 = func_801A07C8(arg0, arg1, arg2, arg3);
    } else {
        arg0->build.cursor++;
    }
    if (*arg0->build.cursor != 0) {
        arg3 = func_801A0B98(arg0, arg1, arg2, arg3);
    } else {
        arg0->build.cursor++;
    }
    return arg3;
}

INCLUDE_ASM("asm/ovl/effect_193/nonmatchings/effect_193", func_801A1184);

static void func_801A11B4(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    EffectJoint *joint;

    if (arg1 >= EFFECT_SKELETON_UNK_F0) {
        arg1 = skeleton->unk004[arg1 - EFFECT_SKELETON_UNK_F0];
    }
    joint = &joints[arg1];
    arg2->vx = arg2->vy = 0;
    arg2->vz = -ONE;
    ApplyMatrixLV(&joint->mtx, arg2, arg2);
    VectorNormal(arg2, arg2);
    arg3->vx = joint->mtx.t[0];
    arg3->vy = joint->mtx.t[1];
    arg3->vz = joint->mtx.t[2];
}

static void func_801A126C(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    MATRIX mtx;

    if (arg0->unk078 != NULL) {
        func_801A11B4(arg0->unk078, arg1, arg2, arg3);
        CompMatrix(&arg0->mtx, &((func_801A126C_unk078 *)arg0->unk078)->unk24, &mtx);
        ApplyMatrixLV(&mtx, arg2, arg2);
        VectorNormal(arg2, arg2);
        ApplyMatrixSV(&mtx, arg3, arg3);
        arg3->vx += mtx.t[0];
        arg3->vy += mtx.t[1];
        arg3->vz += mtx.t[2];
    }
}

INCLUDE_ASM("asm/ovl/effect_193/nonmatchings/effect_193", func_801A1338);

INCLUDE_ASM("asm/ovl/effect_193/nonmatchings/effect_193", func_801A13EC);

static void func_801A14B4(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        arg1[i] = joints[i].mtx;
    }
}

static void func_801A153C(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        joints[i].mtx = arg1[i];
    }
}

static void func_801A15C4(BattleEffectSlot *arg0) {
    func_801A15C4_work *work;
    struct EffectAttachment *attach;

    work = func_800B3698(sizeof(func_801A15C4_work));
    if (arg0->unk078 != NULL && !(arg0->flags & BATTLE_SLOT_FLAG_UNK200)) {
        CompMatrix(&D_800F02C8, &arg0->mtx, &work->unk0);
        work->unk20.unk18 = 320;
        work->unk20.unk1A = 216;
        work->unk20.unk14 = 0;
        work->unk20.unk16 = 0;
        attach = arg0->unk078;
        work->unk20.unk04 = (func_800BB368_out *)D_800F085C;
        work->unk20.unk10 = D_800FA4FC;
        work->unk20.unk1C.word = arg0->unk028.word;
        work->unk20.unk20 = -1;
        work->unk20.unk28 = work->unk20.unk29 = work->unk20.unk2A = arg0->unk7;
        CompMatrix(&work->unk0, &((func_801A126C_unk078 *)arg0->unk078)->unk24, &work->unk0);
        func_800BD1B4(attach, &work->unk0);
        D_800FA5F0 = func_800BB1B4(attach->mesh, &work->unk20, D_800FA5E8->ot, 4, D_800FA5F0);
    }
    func_800B36B8(sizeof(func_801A15C4_work));
}

INCLUDE_ASM("asm/ovl/effect_193/nonmatchings/effect_193", func_801A16DC);

s32 func_801A1A28(D_801D7F94_Node *arg0) {
    BattleSpritePrim *prim;
    void **head;
    s16 angle;

    angle = arg0->unk1C;
    func_800C96E4(&D_801D8DE4[arg0->unkE].unk00, angle, -(angle >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801D8DC8;
    prim->anim = &D_801D5EA4;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (prim->nextOffset >> 14) & 2;
}

INCLUDE_ASM("asm/ovl/effect_193/nonmatchings/effect_193", func_801A1B20);

s32 func_801A1CF4(D_801D7F94_Node *arg0) {
    BattleSpritePrim *prim;
    void **head;
    s16 angle;

    angle = arg0->unk1C;
    func_800C96E4(&D_801D8DE4[arg0->unkE].unk00, angle, -(angle >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801D8DC8;
    prim->anim = &D_801D5F80;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (prim->nextOffset >> 14) & 2;
}

INCLUDE_ASM("asm/ovl/effect_193/nonmatchings/effect_193", func_801A1DEC);

INCLUDE_ASM("asm/ovl/effect_193/nonmatchings/effect_193", func_801A1FAC);

INCLUDE_ASM("asm/ovl/effect_193/nonmatchings/effect_193", func_801A2104);

INCLUDE_ASM("asm/ovl/effect_193/nonmatchings/effect_193", func_801A25EC);

INCLUDE_ASM("asm/ovl/effect_193/nonmatchings/effect_193", func_801A2B40);

INCLUDE_ASM("asm/ovl/effect_193/nonmatchings/effect_193", func_801A2C64);

INCLUDE_ASM("asm/ovl/effect_193/nonmatchings/effect_193", func_801A331C);

INCLUDE_ASM("asm/ovl/effect_193/nonmatchings/effect_193", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_193/nonmatchings/effect_193", func_801A35D0);

INCLUDE_ASM("asm/ovl/effect_193/nonmatchings/effect_193", func_801A36B4);

static s32 func_801A38CC(D_801D7174_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801D8DC4, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

INCLUDE_ASM("asm/ovl/effect_193/nonmatchings/effect_193", func_801A3924);
