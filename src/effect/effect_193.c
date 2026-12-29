/**
 * @file effect_193.c
 * @brief Shot - Dark Shot
 */
#include "common.h"
#include "effect/effect_193.h"
#include "effect.h"
#include "effect/gte_func_801ABBD8.h"
#include "battle/bc_object9.h"
#include "effect/lib/emit_mode.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libcd.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "psxsdk/libc.h"

extern func_800B2A84_List D_801D7174;

extern s32 D_801D712C;

extern EffectAnimSet *D_801D7124;

extern u8 D_801A4FA4[];

static void func_801A36B4(void);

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
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ u8 pad20[0x4];
} D_801D7F94_Node; /* 0x24 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801D7174_Node; /* 0x10 */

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

#define D_801D8DE4_COUNT 100

extern BattleSpriteAnim D_801D6058;

extern s32 D_801D678C[];

extern s32 D_801D6B7C[];

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801D9DA4_Struct; /* 0x18 */

#define D_801D9DA4_COUNT 150

#define D_801DB9C4_JOINT_COUNT 4

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ MATRIX unk4[D_801DB9C4_JOINT_COUNT];
} D_801DB9C4_Struct; /* 0x84 */

#define D_801DB9C4_COUNT 5

#define D_801D7134_COUNT 4

#define D_801D7184_COUNT 100

#define D_801D7FA4_COUNT 100

extern D_801D7174_Node D_801D7134[D_801D7134_COUNT];

extern D_801D7F94_Node D_801D7184[D_801D7184_COUNT];

extern D_801D7F94_Node D_801D7FA4[D_801D7FA4_COUNT];

extern D_801D9DA4_Struct D_801D9DA4[D_801D9DA4_COUNT];

extern D_801D9DA4_Struct D_801DABB4[D_801D9DA4_COUNT];

extern D_801DB9C4_Struct D_801DB9C4[D_801DB9C4_COUNT];

extern MATRIX D_801DBC64[D_801DB9C4_JOINT_COUNT];

extern func_800B2A84_List D_801D7F94;

extern func_800B2A84_List D_801D8DB4;

extern u32 D_801D7110[D_801DB9C4_COUNT];

extern func_800B3B54_arg2 D_801A3A34;

extern struct EffectMesh D_801D9D84;

#define D_801D8DCC_FLAG_1 0x1

#define D_801D8DCC_FLAG_2 0x2

#define D_801D8DCC_FLAG_4 0x4

extern s32 D_801D8DCC;

extern s32 D_801D8DD0;

extern s32 D_801D8DD4;

extern s32 D_801D8DD8;

extern s32 D_801DBCE4;

extern s32 D_801DBCE8;

static s32 func_801A1FAC(D_801D7F94_Node *arg0);

static s32 func_801A1DEC(D_801D7F94_Node *arg0);

static s32 func_801A3924(D_801D7174_Node *arg0);

static s32 func_801A2C64(D_801D7F94_Node *arg0);


typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ VECTOR unk28;
    /** 0x38 */ VECTOR unk38;
} func_801A25EC_work; /* 0x48 */

extern BattleSpriteAnim D_801D6424;

extern BattleSpriteAnim D_801D60CC;

extern s32 D_801D651C[];

extern u8 D_801D7024[];

extern VECTOR D_801D7100;

static s32 func_801A1338(D_801D7F94_Node *arg0);
static s32 func_801A13EC(D_801D7F94_Node *arg0);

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

static u32 func_801A1184(BattleEffectSlot *arg0) {
    s32 height;

    height = arg0->unk026;
    if (height > 0x1100) {
        height = 0x1100;
    }
    if (height < 0x600) {
        height = 0x600;
    }
    return height;
}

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

static s32 func_801A1338(D_801D7F94_Node *arg0) {
    func_800C6DB4(arg0->unk18 / arg0->unkE * arg0->unkC, 0x204820);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    return ++arg0->unkC >= arg0->unkE ? 2 : 0;
}

static s32 func_801A13EC(D_801D7F94_Node *arg0) {
    func_800C6DB4(arg0->unk18 - arg0->unk18 / arg0->unkE * arg0->unkC, 0x204820);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC >= arg0->unkE) {
        func_800C6DB4(0, 0);
        return 2;
    }
    return 0;
}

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

static s32 func_801A16DC(D_801D7F94_Node *arg0) {
    u32 colour;
    s32 current;
    s32 count;
    s32 i;

    current = (s16)(arg0->unkC % D_801DB9C4_COUNT);
    D_801DB9C4[current].unk0 = 1;
    func_801A14B4(D_800EF2D0[D_801D712C].unk078, D_801DB9C4[current].unk4);
    func_801A14B4(D_800EF2D0[D_801D712C].unk078, D_801DBC64);
    current = arg0->unkC - 1;
    colour = *(u32 *)&D_800EF2D0[D_801D712C].unk028;
    if (current < 0) {
        current = 0;
    } else {
        current %= D_801DB9C4_COUNT;
    }
    if (arg0->unkC < D_801DBCE4) {
        count = D_801DB9C4_COUNT;
    } else {
        count = D_801DB9C4_COUNT - (arg0->unkC - D_801DBCE4);
    }
    for (i = 0; i < count; i++) {
        if (D_801DB9C4[current].unk0 == 0) {
            break;
        }
        func_801A153C(D_800EF2D0[D_801D712C].unk078, D_801DB9C4[current].unk4);
        *(u32 *)&D_800EF2D0[D_801D712C].unk028 = D_801D7110[i];
        current--;
        func_801A15C4(&D_800EF2D0[D_801D712C]);
        if (current < 0) {
            current = D_801DB9C4_COUNT - 1;
        }
    }
    func_801A153C(D_800EF2D0[D_801D712C].unk078, D_801DBC64);
    *(u32 *)&D_800EF2D0[D_801D712C].unk028 = colour;
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    return ++arg0->unkC >= D_801DBCE4 + D_801DB9C4_COUNT ? 2 : 0;
}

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

static s32 func_801A1B20(D_801D7F94_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    MATRIX unused; // never used, but the stack frame only matches the original with it
    D_801D8DE4_Struct *spot = &D_801D8DE4[arg0->unkE];
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &m);
    MulMatrix2(&spot->unk08, &m);
    m.t[0] = spot->unk00.vx;
    m.t[1] = spot->unk00.vy;
    m.t[2] = spot->unk00.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801D678C;
    prim->unk08.word = 0;
    prim->flags = 0x33;
    if (arg0->unkC > 0) {
        prim->depth = (arg0->unkC - 1) * 0x555;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801D8DC8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D8DC8);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 3;
    return ++arg0->unkC > 3 ? 2 : 0;
}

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

static s32 func_801A1DEC(D_801D7F94_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    MATRIX unused; // never used, but the stack frame only matches the original with it
    D_801D8DE4_Struct *spot = &D_801D8DE4[arg0->unkE];
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    MulMatrix2(&spot->unk08, &m);
    m.t[0] = spot->unk00.vx;
    m.t[1] = spot->unk00.vy;
    m.t[2] = spot->unk00.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801D6B7C;
    prim->unk08.word = 0;
    prim->flags = 0x33;
    if (arg0->unkC > 0) {
        prim->depth = (arg0->unkC - 1) * 0x2AA;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801D8DC8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D8DC8);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 4;
    return ++arg0->unkC > 6 ? 2 : 0;
}

static s32 func_801A1FAC(D_801D7F94_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    D_801D8DE4_Struct *spot = &D_801D8DE4[arg0->unkE];
    BattleSpritePrim *prim;
    void **head;

    rot.vx = 0x400;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = spot->unk00.vx;
    m.t[1] = 0;
    m.t[2] = spot->unk00.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801D8DC8;
    prim->anim = &D_801D6058;
    prim->frame = arg0->unkC;
    prim->flags = 8;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (prim->nextOffset >> 14) & 2;
}

static s32 func_801A2104(D_801D7F94_Node *arg0) {
    VECTOR dir;
    D_801D9DA4_Struct *pool;
    BattleSpritePrim *prim;
    s32 alive;
    s32 speed;
    s32 id;
    void *head;
    s32 i;
    s32 j;

    if (arg0->unkE & 1) {
        pool = D_801D9DA4;
    } else {
        pool = D_801DABB4;
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    if (arg0->unkC < 7) {
        prim->anim = &D_801D5F80;
        prim->flags = 8;
        prim->frame = arg0->unkC;
        func_800C96E4(&arg0->unk10, arg0->unk1C, -arg0->unk10.pad);
        head = D_801D8DC8;
        D_801D8DC8 = func_800C9E10(prim, D_800FA5E8->ot, 2, head);
    }
    alive = 0;
    prim->anim = &D_801D6424;
    prim->flags = 8;
    id = arg0->unkE + 1;
    for (i = 0; i < D_801D9DA4_COUNT; i++) {
        if (pool[i].unk0 == id) {
            prim->frame = pool[i].unk4;
            func_800C96E4(&pool[i].unk8, pool[i].unk6, -arg0->unk10.pad);
            D_801D8DC8 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D8DC8);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                pool[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    pool[i].unk0 = 0;
                } else {
                    alive++;
                    pool[i].unk8.vx += pool[i].unk10.vx;
                    pool[i].unk8.vy += pool[i].unk10.vy;
                    pool[i].unk8.vz += pool[i].unk10.vz;
                    pool[i].unk10.vx -= pool[i].unk10.vx >> 2;
                    pool[i].unk10.vy -= pool[i].unk10.vy >> 2;
                    pool[i].unk10.vz -= pool[i].unk10.vz >> 2;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        for (i = 0; i < 16; i++) {
            for (j = 0; j < D_801D9DA4_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801D9DA4_COUNT) {
                break;
            }
            pool[j].unk0 = id;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 1152 + 0x100;
            pool[j].unk8 = arg0->unk10;
            pool[j].unk8.vx += rand() % 320 - 160;
            pool[j].unk8.vy += rand() % 320 - 160;
            pool[j].unk8.vz += rand() % 320 - 160;
            dir.vx = rand() % 4096 - 0x800;
            dir.vy = rand() % 4096 - 0x800;
            dir.vz = rand() % 4096 - 0x800;
            VectorNormal(&dir, &dir);
            speed = rand() % 400 + 200;
            pool[j].unk10.vx = (speed * dir.vx) >> 12;
            pool[j].unk10.vy = (speed * dir.vy) >> 12;
            pool[j].unk10.vz = (speed * dir.vz) >> 12;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || alive != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A25EC(D_801D7F94_Node *arg0) {
    D_801D9DA4_Struct *pool;
    BattleSpritePrim *prim;
    func_801A25EC_work *work;
    s32 alive;
    s32 count;
    s32 joint;
    s32 id;
    s32 i; // also holds the distance to move a sprite along its view direction, which the match needs
    s32 j;

    if (arg0->unkE & 1) {
        pool = D_801D9DA4;
    } else {
        pool = D_801DABB4;
    }
    work = func_800B3698(sizeof(func_801A25EC_work));
    id = arg0->unkE + 1;
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 3) {
        count = D_800EF2D0[arg0->unk1A].unk060.mesh->skeleton->count;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < D_801D9DA4_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801D9DA4_COUNT) {
                break;
            }
            pool[j].unk0 = id;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 2304 + 0x400;
            if (count != 0) {
                joint = rand() % count;
            } else {
                joint = 0;
            }
            func_800B3960(&D_800EF2D0[arg0->unk1A], joint, rand() % 4096, &pool[j].unk8);
            pool[j].unk8.vx += rand() % 1000 - 500;
            pool[j].unk8.vy += rand() % 1000 - 500;
            pool[j].unk8.vz += rand() % 1000 - 500;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    alive = 0;
    prim->anim = &D_801D60CC;
    prim->flags = 0;
    work->unk8 = D_800F02C8;
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    i = -arg0->unk10.pad;
    for (j = 0; j < D_801D9DA4_COUNT; j++) {
        if (pool[j].unk0 == id) {
            gte_ldv0(&pool[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(pool[j].unk6);
            prim->frame = pool[j].unk4;
            gte_stlvnl(&work->unk38);
            VectorNormal(&work->unk38, &work->unk28);
            work->unk38.vx += work->unk28.vx * i >> 12;
            work->unk38.vy += work->unk28.vy * i >> 12;
            work->unk38.vz += work->unk28.vz * i >> 12;
            gte_SetTransVector(&work->unk38);
            D_801D8DC8 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D8DC8);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                pool[j].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    pool[j].unk0 = 0;
                } else {
                    alive++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801A25EC_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return alive == 0 ? 2 : 0;
}

static s32 func_801A2B40(D_801D7F94_Node *arg0) {
    SVECTOR rot; // rot, m and scale aren't used, but the original's frame has room for them
    MATRIX m;
    VECTOR scale;
    func_801A0FF4_arg0 *work;
    EffectTri *head;

    func_800C96E4(&arg0->unk10, arg0->unk1C, arg0->unk10.pad);
    work = func_800B3698(sizeof(func_801A0FF4_arg0));
    work->build.stream = D_801D651C;
    *(u32 *)&work->build.r = 0;
    work->build.flags = 0x33;
    if (arg0->unkC >= 4) {
        work->build.depth = (arg0->unkC - 4) << 9;
        work->build.flags |= 0xC0;
    }
    head = D_801D8DC8;
    D_801D8DC8 = func_801A0FF4(work, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(func_801A0FF4_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 5;
    return ++arg0->unkC > 11 ? 2 : 0;
}

static s32 func_801A2C64(D_801D7F94_Node *arg0) {
    SVECTOR pos;
    VECTOR dir;
    VECTOR axis;
    D_801D8DE4_Struct *spot;
    D_801D7F94_Node *task;
    D_801D7F94_Node *extra;
    s32 value; // a scale, and then the sound to play, which the match needs

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (!(D_801D8DCC & D_801D8DCC_FLAG_1)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        if (D_801D8DCC & D_801D8DCC_FLAG_4) {
            return 0;
        }
        func_800C2AB0(&D_800EF2D0[D_801D712C], arg0->unk18);
        D_801D8DCC |= D_801D8DCC_FLAG_4;
    }
    if (arg0->unkC == 8) {
        D_801D7124->unk009 = 1;
        D_801D8DCC &= ~D_801D8DCC_FLAG_4;
    }
    if (arg0->unkC == 0) {
        spot = &D_801D8DE4[arg0->unkE];
        func_801A126C(&D_800EF2D0[D_801D712C], 2, &dir, &pos);
        spot->unk00.vx = pos.vx + ((dir.vx * 350) >> 12);
        spot->unk00.vy = pos.vy + ((dir.vy * 350) >> 12);
        spot->unk00.vz = pos.vz + ((dir.vz * 350) >> 12);
        func_800C6F88(func_800C6EAC(&D_801D7100, &dir, &axis), &spot->unk08, &axis);
        func_800C6DEC(&D_800EF2D0[arg0->unk1A], &arg0->unk10);
        arg0->unk10.pad = (D_800EF2D0[arg0->unk1A].unk026 * 125) >> 8;
        arg0->unk1C = (func_801A1184(&D_800EF2D0[arg0->unk1A]) * 125) >> 8;
        task = func_800B2A84(&D_801D7F94, func_801A1A28);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk1C = rand() % 1792 + 0x400;
        task = func_800B2A84(&D_801D7F94, func_801A1B20);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk18 = rand() % 4096;
        task->unk1C = task->unk1E = (rand() % 1536 + 0x800) / 3;
        task = func_800B2A84(&D_801D7F94, func_801A1CF4);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk1C = rand() % 1792 + 0x400;
        extra = func_800B2A84(&D_801D7F94, func_801A1FAC);
        extra->unkC = 0;
        extra->unkE = arg0->unkE;
        extra->unk1C = (task->unk1C * 7) >> 2;
        task = func_800B2A84(&D_801D7F94, func_801A1DEC);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk1C = task->unk1E = (rand() % 768 + 0x780) / 3;
    }
    if (arg0->unkC == 1) {
        task = func_800B2A84(&D_801D7F94, func_801A2104);
        task->unkC = 0;
        task->unkE = D_801D8DD8++;
        task->unk10 = arg0->unk10;
        task->unk1C = rand() % 2560 + 0x700;
        extra = func_800B2A84(&D_801D7F94, func_801A25EC);
        extra->unkC = 0;
        extra->unkE = D_801D8DD8++;
        extra->unk10.pad = task->unk10.pad;
        extra->unk1A = arg0->unk1A;
        extra = func_800B2A84(&D_801D7F94, func_801A2B40);
        extra->unkC = 0;
        func_800C6DEC(&D_800EF2D0[arg0->unk1A], &extra->unk10);
        extra->unk10.pad = task->unk10.pad;
        value = (task->unk10.pad << 12) / 1000;
        extra->unk1C = extra->unk1E = ((rand() % 1536 + 0x1600) * value >> 12) / 4;
    }
    if (arg0->unkC == 1) {
        func_800C00D8(D_801D7124->anims->parts, D_801D7124->anims->unk010);
    }
    if (arg0->unkC == 1) {
        value = 2;
        if (arg0->unkE & 1) {
            value = 1;
        }
        func_800C4764(D_801D7024, value, 0x80);
    }
    return ++arg0->unkC > 9 ? 2 : 0;
}

static s32 func_801A331C(D_801D7174_Node *arg0) {
    D_801D7F94_Node *task;

    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && !(D_801D8DCC & D_801D8DCC_FLAG_4)) {
        if (arg0->unkC == 0) {
            func_800C2AB0(&D_800EF2D0[D_801D712C], 2);
            task = func_800B2A84(&D_801D7F94, func_801A13EC);
            task->unkE = 8;
            task->unkC = 0;
            task->unk18 = 0x800;
            D_801DBCE4 = D_801DBCE8;
        }
        if (arg0->unkC == 4) {
            func_800C00D8(D_801D7124->anims->parts, D_801D7124->anims->unk010);
        }
        arg0->unkC++;
        if (arg0->unkC >= 12) {
            D_801D8DCC |= D_801D8DCC_FLAG_2;
            D_801D7124->unk009 = 1;
            return 2;
        }
    }
    return 0;
}

static s32 func_801A3460(D_801D7F94_Node *arg0) {
    D_801D7F94_Node *task;
    s32 i;

    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        if (arg0->unkC == 0) {
            func_800B3B54(&D_800EF2D0[D_801D712C], &D_801D9D84, &D_801A3A34);
            func_800C2AB0(&D_800EF2D0[D_801D712C], 1);
            task = func_800B2A84(&D_801D7F94, func_801A1338);
            task->unkE = 8;
            task->unkC = 0;
            task->unk18 = 0x800;
            task = func_800B2A84(&D_801D7F94, func_801A16DC);
            task->unkC = 0;
            D_801DBCE4 = 999999;
            for (i = 0; i < D_801DB9C4_COUNT; i++) {
                D_801DB9C4[i].unk0 = 0;
            }
        }
        arg0->unkC++;
        if (arg0->unkC >= 7) {
            D_801D8DCC |= D_801D8DCC_FLAG_1;
            D_801D7124->unk009 = 1;
            return 2;
        }
    }
    return 0;
}

s32 func_801A35D0(D_801D7174_Node *arg0) {
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (!(D_801D8DCC & D_801D8DCC_FLAG_1)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        if (arg0->unkE < 9) {
            D_801D7124->unk008 = 2;
            D_801D7124->unk009 = 0;
            func_801A36B4();
        } else {
            D_801D7124->unk008 = 1;
            D_801D7124->unk009 = 0;
            func_801A36B4();
        }
    }
    if (D_801D7124->unk009 == 1) {
        arg0->unkC = -1;
        arg0->unkE++;
    }
    arg0->unkC++;
    return arg0->unkE >= 10 ? 2 : 0;
}

static void func_801A36B4(void) {
    D_801D7F94_Node *task;
    D_801D7174_Node *node;
    s32 i;

    switch (D_801D7124->unk008) {
    case 0:
        func_800B2A00(&D_801D7174, D_801D7134, sizeof(D_801D7174_Node), D_801D7134_COUNT);
        node = func_800B2A84(&D_801D7174, func_801A3924);
        node->unkC = 0;
        func_800B2A00(&D_801D7F94, D_801D7184, sizeof(D_801D7F94_Node), D_801D7184_COUNT);
        func_800B2A00(&D_801D8DB4, D_801D7FA4, sizeof(D_801D7F94_Node), D_801D7FA4_COUNT);
        task = func_800B2A84(&D_801D8DB4, func_801A3460);
        task->unkC = 0;
        D_801D8DCC = 0;
        D_801D8DD0 = 0;
        D_801D8DD4 = 0;
        D_801D8DD8 = 0;
        D_801DBCE8 = 0;
        for (i = 0; i < D_801D9DA4_COUNT; i++) {
            D_801DABB4[i].unk0 = 0;
            D_801D9DA4[i].unk0 = 0;
        }
        func_800C3704();
        func_800BB084(D_801A4FA4);
        break;
    case 1:
        node = func_800B2A84(&D_801D7174, func_801A331C);
        node->unkC = 0;
        break;
    case 2:
        task = func_800B2A84(&D_801D8DB4, func_801A2C64);
        if (task != NULL) {
            task->unkC = 0;
            task->unk18 = D_801D8DD0 + 3;
            task->unkE = D_801D8DD4 % D_801D8DE4_COUNT;
            D_801D8DD4++;
            task->unk1A = D_801D7124->anims->parts->half[0].unk0;
            D_801D8DD0 = D_801D8DD0 < 2 ? D_801D8DD0 + 1 : 0;
        }
        break;
    }
}

static s32 func_801A38CC(D_801D7174_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801D8DC4, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

static s32 func_801A3924(D_801D7174_Node *arg0) {
    D_801D7174_Node *node;
    s32 shotsRunning;
    s32 running;

    D_801D8DC8 = (arg0->unkC & 1) ? D_801D8DC4 + 0xC000 : D_801D8DC4;
    shotsRunning = func_800B2B68(&D_801D8DB4);
    running = func_800B2B68(&D_801D7F94);
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        D_801DBCE8++;
    }
    if (running == 0 && (D_801D8DCC & D_801D8DCC_FLAG_2)) {
        node = func_800B2A84(&D_801D7174, func_801A38CC);
        node->unkC = 0;
        node->unkE = 0;
    }
    arg0->unkC++;
    if (running != 0 || shotsRunning != 0 || !(D_801D8DCC & D_801D8DCC_FLAG_2)) {
        return 0;
    }
    return 2;
}
