/**
 * @file effect_169.c
 * @brief Gastric Juice
 */
#include "common.h"
#include "effect/lib/emit_mode.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/gte_func_8019A970.h"
#include "effect/gte_func_801A187C.h"
#include "effect/gte_func_801A2144.h"
#include "effect/gte_func_801ABBD8.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"
#include "psxsdk/libcd.h"
#include "effect/effect_169.h"

typedef struct {
    /** 0x00 */ EffectPrimBuild build;
    /** 0x34 */ u8 pad34[0x24];
    /** 0x58 */ u32 unk58;
} func_801A10B8_arg0;

static EffectTri *func_801A0C5C(func_801A10B8_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);

static EffectTri *func_801A088C(func_801A10B8_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);

static EffectTri *func_801A0498(func_801A10B8_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);

static EffectTri *func_801A0108(func_801A10B8_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);

typedef struct {
    /** 0x00 */ func_800BB1B4_arg1 unk0;
    /** 0x2C */ u8 pad2C[0x48 - 0x2C];
    /** 0x48 */ s32 unk48;
    /** 0x4C */ u8 pad4C[0x50 - 0x4C];
    /** 0x50 */ s32 unk50;
    /** 0x54 */ u8 pad54[0x58 - 0x54];
    /** 0x58 */ SVECTOR unk58[4];
    /** 0x78 */ u8 pad78[0xA8 - 0x78];
    /** 0xA8 */ s32 unkA8;
    /** 0xAC */ s32 unkAC;
    /** 0xB0 */ s32 unkB0;
    /** 0xB4 */ s32 unkB4;
    /** 0xB8 */ CVECTOR unkB8;
    /** 0xBC */ MATRIX unkBC;
} func_801A23A4_arg0;

s32 func_801A2120(EffectMesh *arg0, func_801A23A4_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4);

extern s32 D_801CF08C;

extern u8 *D_801CF088;

extern func_800B2A84_List D_801CF078;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
} D_801CF078_Node; /* 0x24 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
} D_801CE248_Node; /* 0x10 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801D0158_Entry; /* 0x18 */

#define D_801D0158_UNK0_FLAG_100 0x100

#define D_801CF098_UNK30_COUNT 28

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10[4];
    /** 0x30 */ SVECTOR unk30[D_801CF098_UNK30_COUNT];
} D_801CF098_Entry; /* 0x110 */

// Used both as the BattleEffectPrim func_800CBC68 takes and as the func_801A10B8_arg0 func_801A10B8 takes.
typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ SVECTOR *unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ u8 pad14[0x1C - 0x14];
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u8 pad20[0x5C - 0x20];
} func_801A2A64_prim; /* 0x5C */

#define D_801CE248_COUNT 1
#define D_801CE268_COUNT 100
#define D_801CF098_COUNT 5
#define D_801CF5E8_COUNT 73
#define D_801D0158_COUNT 100

extern u8 D_801A4288[];
extern u8 D_801A43D4[];
extern BattleSpriteAnim D_801CC9F4;
extern BattleSpriteAnim D_801CCAD0;
extern BattleSpriteAnim D_801CCBC8;
extern s32 D_801CCD74[];
extern SVECTOR D_801CD79C[];
extern s32 D_801CD9E4[];
extern u8 D_801CE0CC[];
extern s32 D_801CE1D8[];
extern MATRIX D_801CE218;
extern EffectAnimSet *D_801CE238;
extern s32 D_801CE23C;
extern s32 D_801CE240;
extern D_801CE248_Node D_801CE248[D_801CE248_COUNT];
extern func_800B2A84_List D_801CE258;
extern D_801CF078_Node D_801CE268[D_801CE268_COUNT];
extern D_801CF098_Entry D_801CF098[D_801CF098_COUNT];
extern SVECTOR D_801CF5E8[D_801CF098_COUNT][D_801CF5E8_COUNT];
extern D_801D0158_Entry D_801D0158[D_801D0158_COUNT];

static s32 func_801A4068(D_801CF078_Node *arg0);
static s32 func_801A421C(D_801CE248_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801CE248_Node *root;
    D_801CF078_Node *task;
    s32 i;

    D_801CF088 = D_801A43D4;
    D_801CE238 = arg0;
    D_801CE23C = arg0->anims->parts->half[0].unk0;
    D_801CE240 = arg0->slot;
    func_800B2A00(&D_801CE258, D_801CE248, sizeof(D_801CE248_Node), D_801CE248_COUNT);
    root = func_800B2A84(&D_801CE258, func_801A421C);
    root->unkC = 0;
    func_800B2A00(&D_801CF078, D_801CE268, sizeof(D_801CF078_Node), D_801CE268_COUNT);
    task = func_800B2A84(&D_801CF078, func_801A4068);
    task->unkC = 0;
    task->unkE = 0;
    for (i = 0; i < D_801D0158_COUNT; i++) {
        D_801D0158[i].unk0 = 0;
    }
    func_800C3BE0(D_801A4288);
    func_800BB084(D_801A43D4);
    return &D_801CE258;
}

static EffectTri *func_801A0108(func_801A10B8_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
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

static EffectTri *func_801A0498(func_801A10B8_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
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

static EffectTri *func_801A088C(func_801A10B8_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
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

static EffectTri *func_801A0C5C(func_801A10B8_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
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

EffectTri *func_801A10B8(func_801A10B8_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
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
        arg3 = func_801A0108(arg0, arg1, arg2, arg3);
    } else {
        arg0->build.cursor++;
    }
    if (*arg0->build.cursor != 0) {
        arg3 = func_801A0498(arg0, arg1, arg2, arg3);
    } else {
        arg0->build.cursor++;
    }

    arg0->build.cursor += 2;
    if (*arg0->build.cursor != 0) {
        arg3 = func_801A088C(arg0, arg1, arg2, arg3);
    } else {
        arg0->build.cursor++;
    }
    if (*arg0->build.cursor != 0) {
        arg3 = func_801A0C5C(arg0, arg1, arg2, arg3);
    } else {
        arg0->build.cursor++;
    }
    return arg3;
}

static void *func_801A1248(func_801A23A4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectMeshTri *tri = (EffectMeshTri *)arg0->unk0.unk00;
    EffectMeshQuad *quad;
    SVECTOR *verts = (SVECTOR *)arg0->unk0.unk04;
    POLY_FT3 *ft3 = arg3;
    POLY_FT4 *ft4;
    POLY_G3 *g3;
    POLY_G4 *g4;
    u32 uv1; // the match needs this to hold the place in the ordering table as well
    u32 code;
    s32 near;
    s32 dist; // and this the last two pairs of u and v
    s32 i;

    for (i = 0; i < arg0->unk0.unk08; i++, tri++) {
        arg0->unk58[0] = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk58[1] = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk58[2] = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
        gte_ldv3(&arg0->unk58[0], &arg0->unk58[1], &arg0->unk58[2]);
        gte_rtpt();
        ft3->tag = EFFECT_PRIM_TAG(POLY_FT3);
        uv1 = *(u32 *)&tri->uv1;
        code = (uv1 & (EFFECT_MESH_TPAGE_ABE << 16)) | EFFECT_PRIM_CODE(0x24);
        *(u32 *)&ft3->r0 = arg0->unk0.unk1C.word | code;
        *(u32 *)&ft3->u0 = tri->uv0;
        *(u32 *)&ft3->u1 = uv1 & 0x1FFFFFF;
        gte_nclip();
        gte_stopz(&arg0->unk48);
        if (arg0->unk48 <= 0) {
            continue;
        }
        gte_stsxy3(&ft3->x0, &ft3->x1, &ft3->x2);
        gte_avsz3();
        // Read through the word at idx2: the match needs it, or gcc bases the record pointer on uv2.
        *(s32 *)&ft3->u2 = *(s32 *)&tri->idx2 >> 16;
        gte_stotz(&arg0->unk50);
        uv1 = arg0->unk50 >> arg2;
        addPrim(&arg1[uv1], ft3);
        ft3++;
        near = 0;
        arg0->unk58[0].vx -= arg0->unkA8;
        arg0->unk58[0].vy -= arg0->unkAC;
        arg0->unk58[0].vz -= arg0->unkB0;
        dist = SquareRoot0(arg0->unk58[0].vx * arg0->unk58[0].vx + arg0->unk58[0].vy * arg0->unk58[0].vy + arg0->unk58[0].vz * arg0->unk58[0].vz);
        if (dist < arg0->unkB4) {
            dist <<= 12;
            dist /= arg0->unkB4;
            near |= 1;
            arg0->unk58[0].pad = ONE - dist;
        }
        arg0->unk58[1].vx -= arg0->unkA8;
        arg0->unk58[1].vy -= arg0->unkAC;
        arg0->unk58[1].vz -= arg0->unkB0;
        dist = SquareRoot0(arg0->unk58[1].vx * arg0->unk58[1].vx + arg0->unk58[1].vy * arg0->unk58[1].vy + arg0->unk58[1].vz * arg0->unk58[1].vz);
        if (dist < arg0->unkB4) {
            dist <<= 12;
            dist /= arg0->unkB4;
            near |= 2;
            arg0->unk58[1].pad = ONE - dist;
        }
        arg0->unk58[2].vx -= arg0->unkA8;
        arg0->unk58[2].vy -= arg0->unkAC;
        arg0->unk58[2].vz -= arg0->unkB0;
        dist = SquareRoot0(arg0->unk58[2].vx * arg0->unk58[2].vx + arg0->unk58[2].vy * arg0->unk58[2].vy + arg0->unk58[2].vz * arg0->unk58[2].vz);
        if (dist < arg0->unkB4) {
            dist <<= 12;
            dist /= arg0->unkB4;
            near |= 4;
            arg0->unk58[2].pad = ONE - dist;
        }
        if (near) {
            g3 = (POLY_G3 *)ft3;
            g3->tag = EFFECT_PRIM_TAG(POLY_G3);
            *(u32 *)&g3->r0 = EFFECT_PRIM_CODE(0x32);
            gte_stsxy3(&g3->x0, &g3->x1, &g3->x2);
            gte_ldrgb(&g3->r0);
            gte_func_801A187C(&arg0->unk58[0].pad);
            gte_dpcs();
            gte_strgb(&g3->r0);
            gte_func_801A187C(&arg0->unk58[1].pad);
            gte_dpcs();
            gte_strgb(&g3->r1);
            gte_func_801A187C(&arg0->unk58[2].pad);
            gte_dpcs();
            gte_strgb(&g3->r2);
            addPrim(&arg1[uv1 - 1], g3);
            ft3 = (POLY_FT3 *)(g3 + 1);
        }
    }
    quad = (EffectMeshQuad *)tri;
    ft4 = (POLY_FT4 *)ft3;
    for (i = 0; i < arg0->unk0.unk0A; i++, quad++) {
        arg0->unk58[0] = verts[quad->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk58[1] = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk58[2] = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
        gte_ldv3(&arg0->unk58[0], &arg0->unk58[1], &arg0->unk58[2]);
        gte_rtpt();
        arg0->unk58[3] = verts[quad->idx3 & EFFECT_MESH_INDEX_MASK];
        ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
        uv1 = *(u32 *)&quad->uv1;
        code = (uv1 & (EFFECT_MESH_TPAGE_ABE << 16)) | EFFECT_PRIM_CODE(0x2C);
        *(u32 *)&ft4->r0 = arg0->unk0.unk1C.word | code;
        *(u32 *)&ft4->u0 = quad->uv0;
        *(u32 *)&ft4->u1 = uv1 & 0x1FFFFFF;
        gte_nclip();
        gte_stopz(&arg0->unk48);
        if (arg0->unk48 <= 0) {
            continue;
        }
        gte_stsxy3(&ft4->x0, &ft4->x1, &ft4->x2);
        gte_ldv0(&arg0->unk58[3]);
        gte_rtps();
        dist = *(s32 *)&quad->uv2;
        *(s32 *)&ft4->u2 = dist;
        *(s32 *)&ft4->u3 = dist >> 16;
        gte_stsxy(&ft4->x3);
        gte_avsz4();
        gte_stotz(&arg0->unk50);
        uv1 = arg0->unk50 >> arg2;
        addPrim(&arg1[uv1], ft4);
        near = 0;
        arg0->unk58[0].vx -= arg0->unkA8;
        arg0->unk58[0].vy -= arg0->unkAC;
        arg0->unk58[0].vz -= arg0->unkB0;
        dist = SquareRoot0(arg0->unk58[0].vx * arg0->unk58[0].vx + arg0->unk58[0].vy * arg0->unk58[0].vy + arg0->unk58[0].vz * arg0->unk58[0].vz);
        if (dist < arg0->unkB4) {
            near |= 1;
            arg0->unk58[0].pad = ONE - (dist << 12) / arg0->unkB4;
        }
        arg0->unk58[1].vx -= arg0->unkA8;
        arg0->unk58[1].vy -= arg0->unkAC;
        arg0->unk58[1].vz -= arg0->unkB0;
        dist = SquareRoot0(arg0->unk58[1].vx * arg0->unk58[1].vx + arg0->unk58[1].vy * arg0->unk58[1].vy + arg0->unk58[1].vz * arg0->unk58[1].vz);
        if (dist < arg0->unkB4) {
            near |= 2;
            arg0->unk58[1].pad = ONE - (dist << 12) / arg0->unkB4;
        }
        arg0->unk58[2].vx -= arg0->unkA8;
        arg0->unk58[2].vy -= arg0->unkAC;
        arg0->unk58[2].vz -= arg0->unkB0;
        dist = SquareRoot0(arg0->unk58[2].vx * arg0->unk58[2].vx + arg0->unk58[2].vy * arg0->unk58[2].vy + arg0->unk58[2].vz * arg0->unk58[2].vz);
        if (dist < arg0->unkB4) {
            near |= 4;
            arg0->unk58[2].pad = ONE - (dist << 12) / arg0->unkB4;
        }
        arg0->unk58[3].vx -= arg0->unkA8;
        arg0->unk58[3].vy -= arg0->unkAC;
        arg0->unk58[3].vz -= arg0->unkB0;
        dist = SquareRoot0(arg0->unk58[3].vx * arg0->unk58[3].vx + arg0->unk58[3].vy * arg0->unk58[3].vy + arg0->unk58[3].vz * arg0->unk58[3].vz);
        if (dist < arg0->unkB4) {
            near |= 8;
            arg0->unk58[3].pad = ONE - (dist << 12) / arg0->unkB4;
        }
        if (near) {
            g4 = (POLY_G4 *)(ft4 + 1);
            g4->tag = EFFECT_PRIM_TAG(POLY_G4);
            *(u32 *)&g4->r0 = EFFECT_PRIM_CODE(0x3A);
            *(s32 *)&g4->x0 = *(s32 *)&ft4->x0;
            gte_stsxy3(&g4->x1, &g4->x2, &g4->x3);
            gte_ldrgb(&g4->r0);
            gte_func_801A187C(&arg0->unk58[0].pad);
            gte_dpcs();
            gte_strgb(&g4->r0);
            gte_func_801A187C(&arg0->unk58[1].pad);
            gte_dpcs();
            gte_strgb(&g4->r1);
            gte_func_801A187C(&arg0->unk58[2].pad);
            gte_dpcs();
            gte_strgb(&g4->r2);
            gte_func_801A187C(&arg0->unk58[3].pad);
            gte_dpcs();
            gte_strgb(&g4->r3);
            addPrim(&arg1[uv1 - 1], g4);
            // The match needs g4 to be stepped by itself.
            g4++;
            ft4 = (POLY_FT4 *)g4;
        } else {
            ft4++;
        }
    }
    return ft4;
}

void *func_801A1E54(func_801A23A4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectMeshTri *tri = (EffectMeshTri *)arg0->unk0.unk00;
    EffectMeshQuad *quad;
    SVECTOR *verts = (SVECTOR *)arg0->unk0.unk04;
    POLY_FT3 *ft3 = arg3;
    POLY_FT4 *ft4;
    s32 uv23;
    s32 i;

    for (i = 0; i < arg0->unk0.unk08; tri++, i++) {
        gte_ldv3(&verts[tri->idx0 & EFFECT_MESH_INDEX_MASK], &verts[tri->idx1 & EFFECT_MESH_INDEX_MASK], &verts[tri->idx2 & EFFECT_MESH_INDEX_MASK]);
        gte_rtpt();
        ft3->tag = EFFECT_PRIM_TAG(POLY_FT3);
        *(u32 *)&ft3->r0 = EFFECT_PRIM_CODE(0x24) | 0x808080;
        *(u32 *)&ft3->u0 = tri->uv0;
        *(u32 *)&ft3->u1 = *(u32 *)&tri->uv1;
        gte_stsxy3(&ft3->x0, &ft3->x1, &ft3->x2);
        gte_avsz3();
        // Read through the word at idx2: the match needs it, or gcc bases the record pointer on uv2.
        *(s32 *)&ft3->u2 = *(s32 *)&tri->idx2 >> 16;
        gte_stotz(&arg0->unk50);
        addPrim(&arg1[arg0->unk50 >> arg2], ft3);
        ft3++;
    }
    quad = (EffectMeshQuad *)tri;
    ft4 = (POLY_FT4 *)ft3;
    for (i = 0; i < arg0->unk0.unk0A; quad++, i++) {
        gte_ldv3(&verts[quad->idx0 & EFFECT_MESH_INDEX_MASK], &verts[quad->idx1 & EFFECT_MESH_INDEX_MASK], &verts[quad->idx2 & EFFECT_MESH_INDEX_MASK]);
        gte_rtpt();
        ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
        *(u32 *)&ft4->r0 = EFFECT_PRIM_CODE(0x2C) | 0x808080;
        *(u32 *)&ft4->u0 = quad->uv0;
        *(u32 *)&ft4->u1 = *(u32 *)&quad->uv1;
        gte_stsxy3(&ft4->x0, &ft4->x1, &ft4->x2);
        gte_ldv0(&verts[quad->idx3 & EFFECT_MESH_INDEX_MASK]);
        gte_rtps();
        uv23 = *(s32 *)&quad->uv2;
        *(s32 *)&ft4->u2 = uv23;
        *(s32 *)&ft4->u3 = uv23 >> 16;
        gte_stsxy(&ft4->x3);
        gte_avsz4();
        gte_stotz(&arg0->unk50);
        addPrim(&arg1[arg0->unk50 >> arg2], ft4);
        ft4++;
    }
    return ft4;
}

#ifdef NON_MATCHING
s32 func_801A2120(EffectMesh *arg0, func_801A23A4_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4) {
    u32 *offsets;
    EffectJoint *joints;
    MATRIX *mtx;
    s32 count;
    s16 *stream;
    SVECTOR *out;
    s32 i;
    s32 j;
    s32 jointCount;
    s32 n;

    gte_SetFarColor(arg1->unkB8.r, arg1->unkB8.g, arg1->unkB8.b);
    joints = arg0->skeleton->joints;
    offsets = arg0->parts;
    count = *offsets++;
    for (i = 0; i < count; i++) {
        stream = (s16 *)((u8 *)arg0->parts + *offsets++);
        if (arg1->unk0.unk20 & (1 << i)) {
            jointCount = *stream++;
            // The buffer func_800BB1B4 fills with screen points holds rotated vertices here.
            out = (SVECTOR *)arg1->unk0.unk04;
            for (j = 0; j < jointCount; j++) {
                mtx = &joints[*stream++].mtx;
                gte_SetRotMatrix(mtx);
                gte_SetTransMatrix(mtx);
                n = *stream++;
                while (n > 0) {
                    gte_func_801A2144_ld(stream);
                    stream += 3;
                    gte_rt();
                    n--;
                    gte_func_801A2144_st(out);
                    out++;
                }
            }
            // The address is rounded up as an integer; pointers are 32 bits wide here.
            stream = (s16 *)(((u32)stream + 3) & ~3);
            arg1->unk0.unk08 = *stream++;
            arg1->unk0.unk0A = *stream++;
            arg1->unk0.unk0C = *stream++;
            arg1->unk0.unk0E = *stream++;
            stream += 2;
            arg1->unk0.unk00 = stream;
            gte_SetRotMatrix(&D_800F02C8);
            gte_SetTransMatrix(&D_800F02C8);
            // The packet pointer is passed around as a word.
            arg4 = (s32)func_801A1248(arg1, arg2, arg3, (void *)arg4);
        }
    }
    return arg4;
}
#else
INCLUDE_ASM("asm/ovl/effect_169/nonmatchings/effect_169", func_801A2120);
#endif

static void func_801A23A4(func_801A23A4_arg0 *arg0, BattleEffectSlot *arg1) {
    struct EffectAttachment *attach = &arg1->unk060;

    if (!(arg1->flags & BATTLE_SLOT_FLAG_UNK20)) {
        D_800FA5F0 = func_800BC060(arg1, D_800FA5E8->unk4064, 0x10, D_800FA5F0);
    }
    CompMatrix(&D_800F02C8, &arg1->mtx, &arg0->unkBC);
    func_800BD1B4(attach, &arg1->mtx);
    arg0->unk0.unk18 = 320;
    arg0->unk0.unk14 = 0;
    arg0->unk0.unk16 = 0;
    arg0->unk0.unk1A = 216;

    arg0->unk0.unk04 = (func_800BB368_out *)D_800F085C;
    arg0->unk0.unk1C.word = arg1->unk028.word;
    arg0->unk0.unk20 = arg1->unk07C;
    arg0->unk0.unk28 = arg0->unk0.unk29 = arg0->unk0.unk2A = arg1->unk7;
    arg0->unk0.unk10 = D_800FA4FC;
    D_800FA5F0 = func_801A2120(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800BC420(attach);
    if (arg1->unk078 != NULL && !(arg1->flags & BATTLE_SLOT_FLAG_UNK200)) {
        attach = arg1->unk078;
        arg0->unk0.unk20 = -1;
        func_800BD1B4(attach, &arg0->unkBC);
        D_800FA5F0 = func_800BB1B4(attach->mesh, &arg0->unk0, D_800FA5E8->ot, 4, D_800FA5F0);
        func_800BC420(attach);
    }
}

static void func_801A2538(SVECTOR *arg0, SVECTOR *arg1, u32 arg2) {
    LINE_G2 *prim;
    s32 otz;

    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    prim = (LINE_G2 *)D_801CF08C;
    gte_ldv3(arg0, arg1, arg1);
    gte_rtpt();
    *(u32 *)&prim->r0 = arg2;
    *(u32 *)&prim->r1 = arg2;
    setlen(prim, 4);
    setcode(prim, 0x52);
    gte_stsxy3(&prim->x0, &prim->x1, &prim->x1);
    gte_avsz3();
    gte_stotz(&otz);
    addPrim(&D_800FA5E8->ot[otz >> 2], prim);
    prim++;
    D_801CF08C = (s32)prim;
}

static s32 func_801A2658(D_801CF078_Node *arg0) {
    D_801CF098_Entry *entry;
    BattleSpritePrim *prim;
    s32 shade;

    entry = &D_801CF098[arg0->unkE];
    func_800C96E4(&entry->unk30[arg0->unk18], arg0->unk1C, -(arg0->unk1C >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801CC9F4;
    prim->frame = arg0->unkC & 7;
    prim->flags = 0;
    if (arg0->unkC < 1) {
        shade = arg0->unkC << 7;
        *(u32 *)&prim->colour = shade | (shade << 16 | shade << 8);
        prim->flags |= BATTLE_SPRITE_FLAG_COLOUR;
    }
    // The packet pointer is kept as the integer func_800CBC68 takes and returns.
    D_801CF08C = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801CF08C);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    if (arg0->unk1A > 1 && arg0->unk18 < 14) {
        arg0->unk1A--;
    }
    arg0->unkC++;
    return (arg0->unk18 >= D_801CF098_UNK30_COUNT - 1) * 2;
}

static s32 func_801A27B8(D_801CF078_Node *arg0) {
    SVECTOR angle;
    MATRIX mtx;
    VECTOR scale;
    BattleEffectPrim *prim;
    SVECTOR *from;
    SVECTOR *to;
    s32 index;
    s32 amount;
    s32 i;
    s32 *head;

    angle.vx = 0;
    angle.vy = arg0->unk18;
    angle.vz = 0;
    RotMatrixYXZ(&angle, &mtx);
    mtx.t[0] = arg0->unk10.vx;
    mtx.t[1] = arg0->unk10.vy;
    mtx.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801CCD74;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 |
                  BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    if (arg0->unkC >= arg0->unk1A - 8) {
        prim->depth = (8 - arg0->unk1A + arg0->unkC) * (ONE / 8);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    amount = rsin(arg0->unkC * (ONE / 4) / arg0->unk1A);
    from = (SVECTOR *)&D_801CCD74[2]; // the vertices follow the two words at the start
    to = D_801CD79C;
    index = arg0->unkE;
    for (i = 0; i < D_801CF5E8_COUNT; i++, from++, to++) {
        D_801CF5E8[index][i].vx = from->vx + ((to->vx - from->vx) * amount >> 12);
        D_801CF5E8[index][i].vy = from->vy + ((to->vy - from->vy) * amount >> 12);
        D_801CF5E8[index][i].vz = from->vz + ((to->vz - from->vz) * amount >> 12);
    }
    prim->unk04 = (s32 *)D_801CF5E8[index];
    head = &D_801CF08C; // going through a pointer is needed for the match
    *head = func_800CBC68(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= arg0->unk1A) * 2;
}

static s32 func_801A2A64(D_801CF078_Node *arg0) {
    SVECTOR angle;
    MATRIX mtx;
    VECTOR scale;
    func_801A2A64_prim *prim;
    SVECTOR *from;
    SVECTOR *to;
    s32 index;
    s32 amount;
    s32 i; // the match needs this to count the time below as well
    s32 *head;

    angle.vx = 0;
    angle.vy = arg0->unk18;
    angle.vz = 0;
    RotMatrixYXZ(&angle, &mtx);
    mtx.t[0] = arg0->unk10.vx;
    mtx.t[1] = arg0->unk10.vy;
    mtx.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(func_801A2A64_prim));
    prim->unk0 = D_801CCD74;
    prim->unk8 = 0;
    prim->unk1C = EFFECT_EMIT_UNK2000 | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED | EFFECT_EMIT_SEMITRANS | EFFECT_EMIT_G_SEMITRANS;
    amount = rsin(arg0->unkC * 32);
    from = (SVECTOR *)&D_801CCD74[2]; // the vertices follow the two words at the start
    to = D_801CD79C;
    index = arg0->unkE;
    for (i = 0; i < D_801CF5E8_COUNT; i++, from++, to++) {
        D_801CF5E8[index][i].vx = from->vx + ((to->vx - from->vx) * amount >> 12);
        D_801CF5E8[index][i].vy = from->vy + ((to->vy - from->vy) * amount >> 12);
        D_801CF5E8[index][i].vz = from->vz + ((to->vz - from->vz) * amount >> 12);
    }
    prim->unk4 = D_801CF5E8[index];
    i = arg0->unkC;
    if (i < 8) {
        head = &D_801CF08C; // going through a pointer is needed for the match
        *head = func_800CBC68((BattleEffectPrim *)prim, D_800FA5E8->ot, 2, *head);
    } else {
        i -= 8;
        if (i < 8) {
            head = &D_801CF08C;
            prim->unkC = i * (ONE / 8);
            prim->unk1C |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
            *head = func_800CBC68((BattleEffectPrim *)prim, D_800FA5E8->ot, 2, *head);
        } else {
            i -= 8;
            if (i < 8) {
                head = &D_801CF08C;
                prim->unkC = ONE - i * (ONE / 8);
                prim->unk10 = 0x20;
                prim->unk1C |= EFFECT_EMIT_TPAGE_ADD | EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
                *head = (s32)func_801A10B8((func_801A10B8_arg0 *)prim, D_800FA5E8->ot, 2, (EffectTri *)*head);
            } else {
                i -= 8;
                if (i < 8) {
                    head = &D_801CF08C;
                    prim->unkC = i * (ONE / 8);
                    prim->unk10 = 0x20;
                    prim->unk1C |= EFFECT_EMIT_TPAGE_ADD | EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
                    *head = (s32)func_801A10B8((func_801A10B8_arg0 *)prim, D_800FA5E8->ot, 2, (EffectTri *)*head);
                }
            }
        }
    }
    func_800B36B8(sizeof(func_801A2A64_prim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC > 31) * 2;
}

static s32 func_801A2D6C(D_801CF078_Node *arg0) {
    BattleSpritePrim *prim;
    s32 active;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801CCBC8;
    prim->flags = 0;
    for (i = 0; i < D_801D0158_COUNT; i++) {
        if (D_801D0158[i].unk0 & arg0->unkE) {
            prim->frame = D_801D0158[i].unk4;
            func_800C96E4(&D_801D0158[i].unk8, D_801D0158[i].unk6, -(D_801D0158[i].unk6 >> 4));
            // The packet pointer is kept as the integer func_800CBC68 takes and returns.
            D_801CF08C = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801CF08C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D0158[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801D0158[i].unk0 = 0;
                } else {
                    active++;
                    D_801D0158[i].unk8.vy += D_801D0158[i].unk10.vy;
                    D_801D0158[i].unk10.vy -= D_801D0158[i].unk10.vy >> 4;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 12) {
        for (i = 0; i < D_801CE1D8[arg0->unkC]; i++) {
            for (j = 0; j < D_801D0158_COUNT; j++) {
                if (D_801D0158[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801D0158_COUNT) {
                break;
            }
            D_801D0158[j].unk0 = arg0->unkE;
            D_801D0158[j].unk4 = 0;
            D_801D0158[j].unk6 = rand() % 2304 + 0x600;
            D_801D0158[j].unk8 = arg0->unk10;
            D_801D0158[j].unk8.vx += rand() % 700 - 350;
            D_801D0158[j].unk8.vy -= rand() % 300 + 100;
            D_801D0158[j].unk8.vz += rand() % 700 - 350;
            D_801D0158[j].unk10.vy = -(rand() % 70 + 40);
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A3154(D_801CF078_Node *arg0) {
    SVECTOR angle;
    MATRIX mtx;
    VECTOR scale;
    BattleEffectPrim *prim;
    s32 *head;

    angle.vx = 0;
    angle.vy = arg0->unk18;
    angle.vz = 0;
    RotMatrixYXZ(&angle, &mtx);
    mtx.t[0] = arg0->unk10.vx;
    mtx.t[1] = arg0->unk10.vy;
    mtx.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801CD9E4;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 |
                  BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    prim->unk08.word = 0;
    prim->depth = ONE / 2;
    if (arg0->unkC >= 8) {
        prim->depth = arg0->unkC * (ONE / 16);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = &D_801CF08C; // going through a pointer is needed for the match
    *head = func_800CBC68(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unkC++;
    return (arg0->unkC > 15) * 2;
}

static s32 func_801A32BC(D_801CF078_Node *arg0) {
    func_801A23A4_arg0 *work;
    s32 fade;

    if (arg0->unkC < 22) {
        if (arg0->unkC < 8) {
            fade = ONE - arg0->unkC * (ONE / 8);
        } else if (arg0->unkC >= 13) {
            fade = (arg0->unkC - 13) * (ONE / 8);
        } else {
            fade = 0;
        }
        D_800EF2D0[D_801CE23C].flags |= BATTLE_SLOT_FLAG_UNK04;
        work = func_800B3698(sizeof(func_801A23A4_arg0));
        work->unkA8 = arg0->unk10.vx;
        work->unkAC = 0;
        work->unkB0 = arg0->unk10.vz;
        work->unkB4 = 1200;
        work->unkB8.r = 152;
        work->unkB8.g = 192;
        work->unkB8.b = 40;
        SetFarColor(0, 0, 0);
        gte_ldrgb(&work->unkB8);
        gte_lddp(fade);
        gte_dpcs();
        gte_strgb(&work->unkB8);
        func_801A23A4(work, &D_800EF2D0[D_801CE23C]);
        func_800B36B8(sizeof(func_801A23A4_arg0));
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC < 23) {
        return 0;
    }
    D_800EF2D0[D_801CE23C].flags &= ~BATTLE_SLOT_FLAG_UNK04;
    return 2;
}

static s32 func_801A347C(D_801CF078_Node *arg0) {
    D_801CF098_Entry *entry;
    D_801CF078_Node *node;
    func_800C71D8_arg1 *work;
    s32 dz;
    s32 i; // the match needs this to hold a third of the way in x as well

    entry = &D_801CF098[arg0->unkE];
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unk18 == 0) {
        func_800B3960(&D_800EF2D0[D_801CE240], 0xF0, 0, &entry->unk0);
        func_800C6DEC(&D_800EF2D0[D_801CE23C], &entry->unk8);
        entry->unk8.vx += rand() % 1400 - 700;
        entry->unk8.vy = 0;
        entry->unk8.vz += rand() % 1400 - 700;
        entry->unk10[0] = entry->unk0;
        entry->unk10[3] = entry->unk8;
        i = (entry->unk8.vx - entry->unk0.vx) / 3;
        dz = (entry->unk8.vz - entry->unk0.vz) / 3;
        entry->unk10[1].vx = entry->unk0.vx + i;
        entry->unk10[1].vy = entry->unk0.vy - (rand() % 500 + 2200);
        entry->unk10[1].vz = entry->unk0.vz + dz;
        entry->unk10[2].vx = entry->unk0.vx + i * 2;
        entry->unk10[2].vy = entry->unk10[1].vy - (rand() % 600 + 200);
        entry->unk10[2].vz = entry->unk0.vz + dz * 2;
        work = func_800B3698(sizeof(func_800C71D8_arg1));
        func_800C7134(4, entry->unk10, work->unk0);
        for (i = 0; i < D_801CF098_UNK30_COUNT; i++) {
            func_800C71D8(4, work, &entry->unk30[i], (i << 12) / (D_801CF098_UNK30_COUNT - 1));
        }
        func_800B36B8(sizeof(func_800C71D8_arg1));
        arg0->unk18 = 1;
    }
    if (arg0->unk1A > 0) {
        arg0->unk1A--;
        return 0;
    }
    if (arg0->unkC == 1) {
        node = func_800B2A84(&D_801CF078, func_801A2658);
        node->unkC = 0;
        node->unkE = arg0->unkE;
        node->unk18 = 0;
        node->unk1A = 4;
        node->unk1C = rand() % 384 + 320;
    }
    if (arg0->unkC == 22) {
        node = func_800B2A84(&D_801CF078, func_801A2A64);
        node->unkC = 0;
        node->unkE = arg0->unkE;
        node->unk10 = entry->unk8;
        node->unk18 = rand() % 4096;
        node->unk1A = rand() % 6 + 16;
        node->unk1C = rand() % 1536 + 0x400;
    }
    if (arg0->unkC == 22) {
        node = func_800B2A84(&D_801CF078, func_801A2D6C);
        node->unkC = 0;
        node->unkE = 1 << arg0->unkE;
        node->unk10 = entry->unk8;
    }
    if (arg0->unkC == 21) {
        node = func_800B2A84(&D_801CF078, func_801A3154);
        node->unkC = 0;
        node->unk10 = entry->unk8;
        node->unk18 = rand() % 4096;
        node->unk1C = node->unk1E = (rand() % 2048 + 0xD00) / 10;
    }
    arg0->unkC++;
    return (arg0->unkC > 39) * 2;
}

static s32 func_801A3A6C(D_801CF078_Node *arg0) {
    VECTOR from;
    VECTOR dir;
    VECTOR axis;
    MATRIX mtx;
    SVECTOR unused; // never used, but the match needs its room on the stack
    D_801CF098_Entry *entry;
    BattleSpritePrim *prim;
    s32 active;
    s32 angle;
    s32 speed;
    s32 i;
    s32 j; // also holds the distance to move a sprite along its view direction, which the match needs

    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801CCAD0;
    prim->flags = 0;
    active = 0;
    entry = &D_801CF098[arg0->unkE];
    from.vx = 0;
    from.vy = -ONE;
    from.vz = 0;
    dir.vx = entry->unk30[2].vx - entry->unk30[0].vx;
    dir.vy = entry->unk30[2].vy - entry->unk30[0].vy;
    dir.vz = entry->unk30[2].vz - entry->unk30[0].vz;
    VectorNormal(&dir, &dir);
    func_800C6F88(func_800C6EAC(&from, &dir, &axis), &mtx, &axis);
    mtx.t[0] = entry->unk30[1].vx;
    mtx.t[1] = entry->unk30[1].vy;
    mtx.t[2] = entry->unk30[1].vz;
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    gte_SetRotMatrix(&D_801CE218);
    gte_SetLightMatrix(&mtx);
    gte_func_801ABBD8_ldbk(&mtx);
    for (i = 0; i < D_801D0158_COUNT; i++) {
        if (D_801D0158[i].unk0 & D_801D0158_UNK0_FLAG_100) {
            gte_ldv0(&D_801D0158[i].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_8019A970(D_801D0158[i].unk6);
            prim->frame = D_801D0158[i].unk4;
            gte_stlvnl(D_801CE218.t);
            VectorNormal((VECTOR *)D_801CE218.t, &from);
            j = -(D_801D0158[i].unk6 >> 4);
            D_801CE218.t[0] += from.vx * j >> 12;
            D_801CE218.t[1] += from.vy * j >> 12;
            D_801CE218.t[2] += from.vz * j >> 12;
            gte_SetTransMatrix(&D_801CE218);
            // The packet pointer is kept as the integer func_800CBC68 takes and returns.
            D_801CF08C = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801CF08C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D0158[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801D0158[i].unk0 = 0;
                } else {
                    active++;
                    D_801D0158[i].unk8.vx += D_801D0158[i].unk10.vx;
                    D_801D0158[i].unk8.vy += D_801D0158[i].unk10.vy;
                    D_801D0158[i].unk8.vz += D_801D0158[i].unk10.vz;
                    D_801D0158[i].unk10.vx -= D_801D0158[i].unk10.vx >> 2;
                    D_801D0158[i].unk10.vy -= D_801D0158[i].unk10.vy >> 2;
                    D_801D0158[i].unk10.vz -= D_801D0158[i].unk10.vz >> 2;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 1 && arg0->unkC < 3) {
        for (i = 0; i < 12; i++) {
            for (j = 0; j < D_801D0158_COUNT; j++) {
                if (D_801D0158[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801D0158_COUNT) {
                break;
            }
            D_801D0158[j].unk0 = D_801D0158_UNK0_FLAG_100;
            D_801D0158[j].unk4 = 0;
            D_801D0158[j].unk6 = rand() % 384 + 0x200;
            D_801D0158[j].unk8.vx = rand() % 300 - 150;
            D_801D0158[j].unk8.vy = 0;
            D_801D0158[j].unk8.vz = rand() % 300 - 150;
            angle = rand() % 4096;
            speed = rand() % 100 + 80;
            D_801D0158[j].unk10.vx = speed * rcos(angle) >> 12;
            D_801D0158[j].unk10.vy = -(rand() % 120 + 100);
            D_801D0158[j].unk10.vz = speed * rsin(angle) >> 12;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A4068(D_801CF078_Node *arg0) {
    D_801CF078_Node *node;
    s32 i;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 6) {
        for (i = 0; i < D_801CF098_COUNT; i++) {
            node = func_800B2A84(&D_801CF078, func_801A347C);
            node->unkC = 0;
            node->unkE = arg0->unkE;
            node->unk18 = 0;
            node->unk1A = rand() % 4;
            arg0->unkE++;
        }
        node = func_800B2A84(&D_801CF078, func_801A3A6C);
        node->unkC = 0;
        node->unkE = 0;
    }
    if (arg0->unkC == 30) {
        node = func_800B2A84(&D_801CF078, func_801A32BC);
        node->unkC = 0;
        func_800C6DEC(&D_800EF2D0[D_801CE23C], &node->unk10);
    }
    if (arg0->unkC == 35) {
        func_800BFE1C(D_801CE238->anims->parts);
    }
    if (arg0->unkC == 1) {
        func_800C4764(D_801CE0CC, 0, 0x80);
    }
    arg0->unkC++;
    return (arg0->unkC > 50) * 2;
}

static s32 func_801A421C(D_801CE248_Node *arg0) {
    s32 done;

    D_801CF08C = (s32)((arg0->unkC & 1) ? D_801CF088 + 0x8000 : D_801CF088);
    done = (func_800B2B68(&D_801CF078) == 0) * 2;
    arg0->unkC++;
    return done;
}
