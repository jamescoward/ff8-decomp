/**
 * @file effect_184.c
 * @brief Ultra Waves (Quistis)
 */
#include "common.h"
#include "effect.h"
#include "effect/effect_184.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "effect/lib/emit_mode.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"
#include "stage/stage.h"

#define D_801A9B9C_SIZE 0xC000
#define D_801A8D6C_COUNT 2
#define D_801A9B8C_COUNT 100
#define D_801DE67C_COUNT 100
#define FUNC_801A1F7C_COUNT 35

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801A8D6C_Node;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
} D_801A9B8C_Node;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801DE67C_Entry;

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ u32 *unk4;
    /** 0x08 */ CVECTOR unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u8 pad12[0x14 - 0x12];
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u8 pad16[0x18 - 0x16];
    /** 0x18 */ s32 unk18;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u32 unk20;
    /** 0x24 */ s32 *unk24;
    /** 0x28 */ s32 unk28;
    /** 0x2C */ u8 pad2C[0x30 - 0x2C];
    /** 0x30 */ s32 unk30;
    /** 0x34 */ u32 unk34;
    /** 0x38 */ u8 pad38[0x58 - 0x38];
    /** 0x58 */ CVECTOR unk58;
    /** 0x5C */ CVECTOR unk5C[4];
} func_801A1398_arg0; /* 0x6C */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ EffectPrimUV uv0;
    /** 0x10 */ u16 x1;
    /** 0x12 */ u16 y1;
    /** 0x14 */ EffectPrimUV uv1;
    /** 0x18 */ u16 x2;
    /** 0x1A */ u16 y2;
    /** 0x1C */ EffectPrimUV uv2;
} func_801A00F4_prim; /* 0x20 */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ EffectPrimUV uv0;
    /** 0x10 */ u16 x1;
    /** 0x12 */ u16 y1;
    /** 0x14 */ EffectPrimUV uv1;
    /** 0x18 */ u16 x2;
    /** 0x1A */ u16 y2;
    /** 0x1C */ EffectPrimUV uv2;
    /** 0x20 */ u16 x3;
    /** 0x22 */ u16 y3;
    /** 0x24 */ EffectPrimUV uv3;
} func_801A0488_prim; /* 0x28 */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb0;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ EffectPrimUV uv0;
    /** 0x10 */ u32 rgb1;
    /** 0x14 */ u16 x1;
    /** 0x16 */ u16 y1;
    /** 0x18 */ EffectPrimUV uv1;
    /** 0x1C */ u32 rgb2;
    /** 0x20 */ u16 x2;
    /** 0x22 */ u16 y2;
    /** 0x24 */ EffectPrimUV uv2;
} func_801A0878_prim; /* 0x28 */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb0;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ EffectPrimUV uv0;
    /** 0x10 */ u32 rgb1;
    /** 0x14 */ u16 x1;
    /** 0x16 */ u16 y1;
    /** 0x18 */ EffectPrimUV uv1;
    /** 0x1C */ u32 rgb2;
    /** 0x20 */ u16 x2;
    /** 0x22 */ u16 y2;
    /** 0x24 */ EffectPrimUV uv2;
    /** 0x28 */ u32 rgb3;
    /** 0x2C */ u16 x3;
    /** 0x2E */ u16 y3;
    /** 0x30 */ EffectPrimUV uv3;
} func_801A0D88_prim; /* 0x34 */

#define D_801C1BAC_ROWS 28
#define D_801C1BAC_COLUMNS 41
#define D_801C1BAC_FLAG_1 0x1
#define D_801C1BAC_FLAG_2 0x2

// A point of the grid that the picture is drawn on: where it is on the screen and in space.
typedef struct {
    /** 0x0 */ DVECTOR unk0;
    /** 0x4 */ SVECTOR unk4;
} D_801C1BAC_entry; /* 0xC */

typedef struct {
    /** 0x00 */ D_801C1BAC_entry *unk0[4];
    /** 0x10 */ POLY_FT4 unk10[2];
} D_801C517C_entry; /* 0x60 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
} D_801A8C7C_entry;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ MATRIX unk28;
    /** 0x48 */ VECTOR unk48;
    /** 0x58 */ VECTOR unk58;
    /** 0x68 */ VECTOR unk68;
    /** 0x78 */ VECTOR unk78;
} func_801A2054_work; /* 0x88 */

extern u8 D_801A9B9C[2][D_801A9B9C_SIZE];
extern u8 *D_801C1B9C;
extern EffectAnimSet *D_801A8D40;
extern s32 D_801A8D44;
extern s32 D_801A8D48;
extern D_801A8D6C_Node D_801A8D4C[D_801A8D6C_COUNT];
extern func_800B2A84_List D_801A9B8C;
extern func_800B2A84_List D_801A8D6C;
extern D_801A9B8C_Node D_801A8D7C[D_801A9B8C_COUNT];
extern u8 D_801A2934[];
extern u8 D_801A460C[];
extern func_800B3B54_arg2 D_801A2A98;
extern s32 D_801A8854[];
extern u8 D_801A8AC4[];
extern u32 D_801A8B50[];
extern SVECTOR D_801A8BFC[8];
extern u32 D_801A8C3C[16];
extern D_801A8C7C_entry D_801A8C7C[4];
extern POLY_F4 D_801A8CEC[2];
extern D_801A8C7C_entry D_801A8D1C[4];
extern u16 D_801A8D3C[2];
extern D_801C1BAC_entry D_801C1BAC[D_801C1BAC_ROWS][D_801C1BAC_COLUMNS];
extern D_801C517C_entry D_801C517C[D_801C1BAC_ROWS - 1][D_801C1BAC_COLUMNS - 1];
extern D_801DE67C_Entry D_801DE67C[D_801DE67C_COUNT];
extern EffectMesh D_801DEFDC;

static s32 func_801A1F7C(D_801A9B8C_Node *arg0);
static s32 func_801A2840(D_801A8D6C_Node *arg0);
static s32 func_801A2898(D_801A8D6C_Node *arg0);

s32 func_801A2054(D_801A9B8C_Node *arg0);
void *func_801A0878(func_801A1398_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
void func_801A1998(void);

// A libgte function that include/psxsdk/libgte.h doesn't declare.
void ReadGeomOffset(s32 *ofx, s32 *ofy);

void func_801A1580(void);
void func_801A1BC0(s32 arg0, s32 arg1);
void func_801A1DE0(s32 arg0, u32 arg1);
s32 func_801A2518(D_801A9B8C_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801A8D6C_Node *task;
    D_801A9B8C_Node *node;
    s32 i;

    D_801A8D40 = arg0;
    D_801A8D44 = arg0->anims->parts->half[0].unk0;
    D_801A8D48 = arg0->slot;
    func_800B2A00(&D_801A8D6C, D_801A8D4C, sizeof(D_801A8D6C_Node), D_801A8D6C_COUNT);
    task = func_800B2A84(&D_801A8D6C, func_801A2898);
    task->unkC = 0;
    func_800B2A00(&D_801A9B8C, D_801A8D7C, sizeof(D_801A9B8C_Node), D_801A9B8C_COUNT);
    node = func_800B2A84(&D_801A9B8C, func_801A2518);
    node->unkC = 0;
    for (i = 0; i < D_801DE67C_COUNT; i++) {
        D_801DE67C[i].unk0 = 0;
    }
    func_800C3BE0(D_801A2934);
    func_800BB084(D_801A460C);
    return &D_801A8D6C;
}

static void *func_801A00F4(func_801A1398_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitTexTri *tri;
    func_801A00F4_prim *prim;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    i = 0;
    prim = arg3;
    cursor = arg0->unk24;
    verts = arg0->unk4;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk24 = next;
    tri = (EffectEmitTexTri *)next;
    if (count > 0) {
        do {
            do {
                gte_ldv3(&verts[tri->idx0], &verts[tri->idx1],
                         &verts[(u16)tri->idx2uv2]);
            } while (0);
            gte_rtpt();
            setlen(prim, 7);
            colour = arg0->unk20 | EFFECT_PRIM_CODE(0x24);
            prim->rgb = colour;
            if (arg0->unk1C & EFFECT_EMIT_SEMITRANS) {
                prim->rgb = colour | EFFECT_PRIM_CODE(2);
            }
            if (arg0->unk1C & EFFECT_EMIT_OPAQUE) {
                prim->rgb &= ~EFFECT_PRIM_CODE(2);
            }
            prim->uv0.word = tri->uv0 + arg0->unk18;
            prim->uv1.word = tri->uv1 + arg0->unk18;
            prim->uv2.word = (tri->idx2uv2 >> 16) + arg0->unk18;
            gte_stflg(&arg0->unk34);
            if (!(arg0->unk34 & EFFECT_GTE_OUT_OF_RANGE)) {
                gte_nclip();
                if (arg0->unk1C & EFFECT_EMIT_TPAGE_ADD) {
                    prim->uv1.h.id = prim->uv1.h.id + arg0->unk10;
                } else if (arg0->unk1C & EFFECT_EMIT_TPAGE_SET) {
                    prim->uv1.h.id = arg0->unk10;
                }
                if (arg0->unk1C & EFFECT_EMIT_CLUT_ADD) {
                    prim->uv0.h.id = prim->uv0.h.id + arg0->unk14;
                } else if (arg0->unk1C & EFFECT_EMIT_CLUT_SET) {
                    prim->uv0.h.id = arg0->unk14;
                }
                reject = 0;
                gte_stopz(&arg0->unk28);
                if (arg0->unk28 != 0 &&
                    (arg0->unk28 >= 0 || (arg0->unk1C & EFFECT_EMIT_TWO_SIDED))) {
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
                        gte_stotz(&arg0->unk30);
                        if (arg0->unk1C & EFFECT_EMIT_DEPTH_CUE) {
                            gte_ldrgb(&prim->rgb);
                            gte_lddp(arg0->unkC);
                            gte_dpcs();
                            gte_strgb(&prim->rgb);
                        }
                        addPrim(&arg1[arg0->unk30 >> arg2], prim);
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
    arg0->unk24 = (s32 *)tri;
    return prim;
}

static void *func_801A0488(func_801A1398_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitTexQuad *quad;
    func_801A0488_prim *prim;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    u32 colour;
    u32 uv;
    s32 count;
    s32 reject;
    s32 i;

    i = 0;
    prim = arg3;
    cursor = arg0->unk24;
    verts = arg0->unk4;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk24 = next;
    quad = (EffectEmitTexQuad *)next;
    if (count > 0) {
        do {
            gte_ldv3(&verts[quad->idx0], &verts[quad->idx1],
                     &verts[quad->idx2]);
            gte_rtpt();
            setlen(prim, 9);
            colour = arg0->unk20 | EFFECT_PRIM_CODE(0x2C);
            prim->rgb = colour;
            if (arg0->unk1C & EFFECT_EMIT_SEMITRANS) {
                prim->rgb = colour | EFFECT_PRIM_CODE(2);
            }
            if (arg0->unk1C & EFFECT_EMIT_OPAQUE) {
                prim->rgb &= ~EFFECT_PRIM_CODE(2);
            }
            prim->uv0.word = quad->uv0 + arg0->unk18;
            prim->uv1.word = quad->uv1 + arg0->unk18;
            uv = quad->uv23 + (arg0->unk18 + (arg0->unk18 << 16));
            prim->uv2.word = uv;
            prim->uv3.word = uv >> 16;
            gte_stflg(&arg0->unk34);
            if (!(arg0->unk34 & EFFECT_GTE_OUT_OF_RANGE)) {
                gte_nclip();
                if (arg0->unk1C & EFFECT_EMIT_TPAGE_ADD) {
                    prim->uv1.h.id = prim->uv1.h.id + arg0->unk10;
                } else if (arg0->unk1C & EFFECT_EMIT_TPAGE_SET) {
                    prim->uv1.h.id = arg0->unk10;
                }
                if (arg0->unk1C & EFFECT_EMIT_CLUT_ADD) {
                    prim->uv0.h.id = prim->uv0.h.id + arg0->unk14;
                } else if (arg0->unk1C & EFFECT_EMIT_CLUT_SET) {
                    prim->uv0.h.id = arg0->unk14;
                }
                reject = 0;
                gte_stopz(&arg0->unk28);
                if (arg0->unk28 != 0 &&
                    (arg0->unk28 >= 0 || (arg0->unk1C & EFFECT_EMIT_TWO_SIDED))) {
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
                        gte_stotz(&arg0->unk30);
                        if (arg0->unk1C & EFFECT_EMIT_DEPTH_CUE) {
                            gte_ldrgb(&prim->rgb);
                            gte_lddp(arg0->unkC);
                            gte_dpcs();
                            gte_strgb(&prim->rgb);
                        }
                        addPrim(&arg1[arg0->unk30 >> arg2], prim);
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
    arg0->unk24 = (s32 *)quad;
    return prim;
}

#ifdef NON_MATCHING
void *func_801A0878(func_801A1398_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudTexTri *tri;
    func_801A0878_prim *prim;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    i = 0;
    prim = arg3;
    cursor = arg0->unk24;
    verts = arg0->unk4;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk24 = next;
    tri = (EffectEmitGouraudTexTri *)next;
    if (count > 0) {
        do {
            gte_ldv3(&verts[tri->idx0], &verts[tri->idx1],
                     &verts[(u16)tri->idx2uv2]);
            gte_rtpt();
            setlen(prim, 9);
            colour = tri->colour0;
            *(u32 *)&arg0->unk5C[0] = colour;
            if (arg0->unk1C & EFFECT_EMIT_G_SEMITRANS) {
                *(u32 *)&arg0->unk5C[0] = colour | EFFECT_PRIM_CODE(2);
            }
            if (arg0->unk1C & EFFECT_EMIT_G_OPAQUE) {
                *(u32 *)&arg0->unk5C[0] &= ~EFFECT_PRIM_CODE(2);
            }
            prim->uv0.word = tri->uv0 + arg0->unk18;
            prim->uv1.word = tri->uv1 + arg0->unk18;
            prim->uv2.word = (tri->idx2uv2 >> 16) + arg0->unk18;
            *(u32 *)&arg0->unk5C[1] = tri->colour1;
            *(u32 *)&arg0->unk5C[2] = tri->colour2;
            gte_stflg(&arg0->unk34);
            if (!(arg0->unk34 & EFFECT_GTE_OUT_OF_RANGE)) {
                gte_nclip();
                if (arg0->unk1C & EFFECT_EMIT_TPAGE_ADD) {
                    prim->uv1.h.id = prim->uv1.h.id + arg0->unk10;
                } else if (arg0->unk1C & EFFECT_EMIT_TPAGE_SET) {
                    prim->uv1.h.id = arg0->unk10;
                }
                if (arg0->unk1C & EFFECT_EMIT_CLUT_ADD) {
                    prim->uv0.h.id = prim->uv0.h.id + arg0->unk14;
                } else if (arg0->unk1C & EFFECT_EMIT_CLUT_SET) {
                    prim->uv0.h.id = arg0->unk14;
                }
                reject = 0;
                gte_stopz(&arg0->unk28);
                if (arg0->unk28 != 0 &&
                    (arg0->unk28 >= 0 || (arg0->unk1C & EFFECT_EMIT_G_TWO_SIDED))) {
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
                        gte_stotz(&arg0->unk30);
                        *(u32 *)&arg0->unk58 = arg0->unk20;
                        arg0->unk5C[0].r = arg0->unk5C[0].r * arg0->unk58.r >> 7;
                        arg0->unk5C[0].g = arg0->unk5C[0].g * arg0->unk58.g >> 7;
                        arg0->unk5C[0].b = arg0->unk5C[0].b * arg0->unk58.b >> 7;
                        arg0->unk5C[1].r = arg0->unk5C[1].r * arg0->unk58.r >> 7;
                        arg0->unk5C[1].g = arg0->unk5C[1].g * arg0->unk58.g >> 7;
                        arg0->unk5C[1].b = arg0->unk5C[1].b * arg0->unk58.b >> 7;
                        arg0->unk5C[2].r = arg0->unk5C[2].r * arg0->unk58.r >> 7;
                        arg0->unk5C[2].g = arg0->unk5C[2].g * arg0->unk58.g >> 7;
                        arg0->unk5C[2].b = arg0->unk5C[2].b * arg0->unk58.b >> 7;
                        if (arg0->unk1C & EFFECT_EMIT_G_DEPTH_CUE) {
                            gte_ldrgb3(&arg0->unk5C[1], &arg0->unk5C[2], &arg0->unk5C[0]);
                            gte_lddp(arg0->unkC);
                            gte_dpct();
                            gte_strgb3(&prim->rgb1, &prim->rgb2, &prim->rgb0);
                        } else {
                            prim->rgb0 = *(u32 *)&arg0->unk5C[0];
                            prim->rgb1 = *(u32 *)&arg0->unk5C[1];
                            prim->rgb2 = *(u32 *)&arg0->unk5C[2];
                        }
                        addPrim(&arg1[arg0->unk30 >> arg2], prim);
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
    arg0->unk24 = (s32 *)tri;
    return prim;
}
#else
INCLUDE_ASM("asm/ovl/effect_184/nonmatchings/effect_184", func_801A0878);
#endif

static void *func_801A0D88(func_801A1398_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudTexQuad *quad;
    func_801A0D88_prim *prim;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    u32 colour;
    u32 uv;
    s32 count;
    s32 reject;
    s32 i;

    i = 0;
    prim = arg3;
    cursor = arg0->unk24;
    verts = arg0->unk4;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk24 = next;
    quad = (EffectEmitGouraudTexQuad *)next;
    if (count > 0) {
        do {
            gte_ldv3(&verts[quad->idx0], &verts[quad->idx1],
                     &verts[quad->idx2]);
            gte_rtpt();
            setlen(prim, 12);
            colour = quad->colour0;
            *(u32 *)&arg0->unk5C[0] = colour;
            if (arg0->unk1C & EFFECT_EMIT_G_SEMITRANS) {
                *(u32 *)&arg0->unk5C[0] = colour | EFFECT_PRIM_CODE(2);
            }
            if (arg0->unk1C & EFFECT_EMIT_G_OPAQUE) {
                *(u32 *)&arg0->unk5C[0] &= ~EFFECT_PRIM_CODE(2);
            }
            prim->uv0.word = quad->uv0 + arg0->unk18;
            prim->uv1.word = quad->uv1 + arg0->unk18;
            uv = quad->uv23 + (arg0->unk18 + (arg0->unk18 << 16));
            prim->uv2.word = uv;
            prim->uv3.word = uv >> 16;
            *(u32 *)&arg0->unk5C[1] = quad->colour1;
            *(u32 *)&arg0->unk5C[2] = quad->colour2;
            *(u32 *)&arg0->unk5C[3] = quad->colour3;
            gte_stflg(&arg0->unk34);
            if (!(arg0->unk34 & EFFECT_GTE_OUT_OF_RANGE)) {
                gte_nclip();
                if (arg0->unk1C & EFFECT_EMIT_TPAGE_ADD) {
                    prim->uv1.h.id = prim->uv1.h.id + arg0->unk10;
                } else if (arg0->unk1C & EFFECT_EMIT_TPAGE_SET) {
                    prim->uv1.h.id = arg0->unk10;
                }
                if (arg0->unk1C & EFFECT_EMIT_CLUT_ADD) {
                    prim->uv0.h.id = prim->uv0.h.id + arg0->unk14;
                } else if (arg0->unk1C & EFFECT_EMIT_CLUT_SET) {
                    prim->uv0.h.id = arg0->unk14;
                }
                reject = 0;
                gte_stopz(&arg0->unk28);
                if (arg0->unk28 != 0 &&
                    (arg0->unk28 >= 0 || (arg0->unk1C & EFFECT_EMIT_G_TWO_SIDED))) {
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
                        gte_stotz(&arg0->unk30);
                        *(u32 *)&arg0->unk58 = arg0->unk20;
                        arg0->unk5C[0].r = arg0->unk5C[0].r * arg0->unk58.r >> 7;
                        arg0->unk5C[0].g = arg0->unk5C[0].g * arg0->unk58.g >> 7;
                        arg0->unk5C[0].b = arg0->unk5C[0].b * arg0->unk58.b >> 7;
                        arg0->unk5C[1].r = arg0->unk5C[1].r * arg0->unk58.r >> 7;
                        arg0->unk5C[1].g = arg0->unk5C[1].g * arg0->unk58.g >> 7;
                        arg0->unk5C[1].b = arg0->unk5C[1].b * arg0->unk58.b >> 7;
                        arg0->unk5C[2].r = arg0->unk5C[2].r * arg0->unk58.r >> 7;
                        arg0->unk5C[2].g = arg0->unk5C[2].g * arg0->unk58.g >> 7;
                        arg0->unk5C[2].b = arg0->unk5C[2].b * arg0->unk58.b >> 7;
                        arg0->unk5C[3].r = arg0->unk5C[3].r * arg0->unk58.r >> 7;
                        arg0->unk5C[3].g = arg0->unk5C[3].g * arg0->unk58.g >> 7;
                        arg0->unk5C[3].b = arg0->unk5C[3].b * arg0->unk58.b >> 7;
                        if (arg0->unk1C & EFFECT_EMIT_G_DEPTH_CUE) {
                            gte_ldrgb3(&arg0->unk5C[1], &arg0->unk5C[2], &arg0->unk5C[3]);
                            gte_lddp(arg0->unkC);
                            gte_dpct();
                            gte_strgb3(&prim->rgb1, &prim->rgb2, &prim->rgb3);
                            gte_ldrgb(&arg0->unk5C[0]);
                            gte_dpcs();
                            gte_strgb(&prim->rgb0);
                        } else {
                            prim->rgb0 = *(u32 *)&arg0->unk5C[0];
                            prim->rgb1 = *(u32 *)&arg0->unk5C[1];
                            prim->rgb2 = *(u32 *)&arg0->unk5C[2];
                            prim->rgb3 = *(u32 *)&arg0->unk5C[3];
                        }
                        addPrim(&arg1[arg0->unk30 >> arg2], prim);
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
    arg0->unk24 = (s32 *)quad;
    return prim;
}

void *func_801A1398(func_801A1398_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    if (!(arg0->unk1C & EFFECT_EMIT_UNK2000)) {
        arg0->unk4 = (u32 *)(arg0->unk0 + 2);
    }
    arg0->unk24 = (s32 *)((u8 *)arg0->unk0 + arg0->unk0[0]);
    if (!(arg0->unk1C & EFFECT_EMIT_UNK1000)) {
        arg0->unk18 = 0;
    }
    gte_SetFarColor(arg0->unk8.r, arg0->unk8.g, arg0->unk8.b);

    arg0->unk24 += 2;
    if (*arg0->unk24 != 0) {
        arg3 = func_801A00F4(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A0488(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }

    arg0->unk24 += 2;
    if (*arg0->unk24 != 0) {
        arg3 = func_801A0878(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A0D88(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    return arg3;
}

void func_801A151C(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 1;
    }
}

void func_801A154C(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 0;
    }
}

void func_801A1580(void) {
    RECT rect;
    s32 offsetX;
    s32 offsetY;
    func_8013E2E0_work *work;
    DR_ENV *env;
    DR_AREA *area;
    s32 i;

    rect.x = 384;
    rect.y = 256;
    rect.w = 320;
    rect.h = 216;
    env = (DR_ENV *)D_801C1B9C;
    SetDrawEnv(env, &D_800FA508[D_800E3F78 ^ 1]);
    AddPrim(&D_800FA5E8->unk4064[2], env);
    env++;
    D_801C1B9C = (u8 *)env;
    ReadGeomOffset(&offsetX, &offsetY);
    SetGeomOffset(rect.w / 2, rect.h / 2);
    work = func_800B3698(sizeof(func_8013E2E0_work));
    work->unk28.unk14 = 0;
    work->unk28.unk16 = 0;
    work->unk28.unk18 = 320;
    work->unk28.unk1A = 216;
    work->unk28.unk20 = -1;
    work->unk28.unk04 = (func_800BB368_out *)D_800F085C;
    work->unk28.unk10 = D_800FA4FC;
    for (i = 0; i < 4; i++) {
        func_800BC420(FUNC_8013E0BC_ATTACHMENT(i));
        func_800BD1B4(FUNC_8013E0BC_ATTACHMENT(i), &D_800F02C8);
        if (FUNC_8013E0BC_ENTRIES[i].unk1_0) {
            work->unk28.unk1C.cv = FUNC_8013E0BC_ENTRIES[i].tint;
            work->unk28.unk24 = FUNC_8013E0BC_ENTRIES[i].level;
            D_800FA5F0 = func_800BB1B4(&FUNC_8013E0BC_ENTRIES[i].mesh, &work->unk28, &D_800FA5E8->unk0000[D_801A8C7C[i].unk0], D_801A8C7C[i].unk4, D_800FA5F0);
        }
    }
    func_800B36B8(sizeof(func_8013E2E0_work));
    SetGeomOffset(offsetX, offsetY);
    AddPrim(&D_800FA5E8->unk4064[264], &D_801A8CEC[D_800E3F78]);
    area = (DR_AREA *)D_801C1B9C;
    SetDrawArea(area, &rect);
    AddPrim(&D_800FA5E8->unk4064[264], area);
    area++;
    D_801A8D3C[0] = rect.x;
    D_801A8D3C[1] = rect.y;
    SetDrawOffset((DR_OFFSET *)area, D_801A8D3C);
    AddPrim(&D_800FA5E8->unk4064[264], area);
    D_801C1B9C = (u8 *)(area + 1);
}

void func_801A1834(void) {
    func_800BB1B4_arg1 *work;
    s32 i;

    work = func_800B3698(sizeof(func_800BB1B4_arg1));
    work->unk18 = 320;
    work->unk1A = 216;
    work->unk14 = 0;
    work->unk16 = 0;
    work->unk20 = -1;
    work->unk04 = (func_800BB368_out *)D_800F085C;
    work->unk10 = D_800FA4FC;
    for (i = 0; i < 4; i++) {
        func_800BC420(FUNC_8013E0BC_ATTACHMENT(i));
        func_800BD1B4(FUNC_8013E0BC_ATTACHMENT(i), &D_800F02C8);
        if (FUNC_8013E0BC_ENTRIES[i].unk1_0) {
            work->unk1C.cv = FUNC_8013E0BC_ENTRIES[i].tint;
            work->unk24 = FUNC_8013E0BC_ENTRIES[i].level;
            D_800FA5F0 = func_800BB1B4(&FUNC_8013E0BC_ENTRIES[i].mesh, work, &D_800FA5E8->unk0000[D_801A8D1C[i].unk0], D_801A8D1C[i].unk4, D_800FA5F0);
        }
    }
    func_800B36B8(sizeof(func_800BB1B4_arg1));
}

void func_801A1998(void) {
    D_801C1BAC_entry *point;
    POLY_FT4 *prim;
    s32 i;
    s32 j;
    s32 next;
    u8 bottom;
    s32 last;
    s32 x;
    s32 y;
    s32 u;
    s32 page;

    point = D_801C1BAC[0];
    for (i = 0, y = -112; i < D_801C1BAC_ROWS; i++, y += 8) {
        for (j = 0, x = -164; j < D_801C1BAC_COLUMNS; j++, x += 8) {
            point->unk4.vx = x;
            point->unk4.vy = y;
            point->unk4.vz = 0;
            point->unk4.pad = 0;
            if (i == 0 || i == D_801C1BAC_ROWS - 1) {
                point->unk4.pad = D_801C1BAC_FLAG_1;
            }
            if (j == 0 || j == D_801C1BAC_COLUMNS - 1) {
                point->unk4.pad |= D_801C1BAC_FLAG_2;
            }
            point++;
        }
    }
    point = D_801C1BAC[0];
    for (i = 0, y = 0; i < D_801C1BAC_ROWS - 1; i++, y = next) {
        for (j = 0, x = 0; j < D_801C1BAC_COLUMNS - 1; j++, x += 8) {
            last = y + 7;
            D_801C517C[i][j].unk0[0] = point;
            D_801C517C[i][j].unk0[1] = point + 1;
            D_801C517C[i][j].unk0[2] = point + D_801C1BAC_COLUMNS;
            D_801C517C[i][j].unk0[3] = point + D_801C1BAC_COLUMNS + 1;
            point++;
            page = x / 64;
            u = x - page * 64;
            page = (page + 22) | 0x120;
            prim = &D_801C517C[i][j].unk10[0];
            prim->tag = EFFECT_PRIM_TAG(POLY_FT4);
            *(u32 *)&prim->r0 = EFFECT_PRIM_CODE(0x2C) | 0x808080;
            prim->u0 = prim->u2 = u;
            next = x + 8;
            prim->u1 = prim->u3 = next >= 320 ? u + 7 : u + 8;
            prim->v0 = prim->v1 = y;
            next = y + 8;
            if (next >= 216) {
                bottom = last;
            } else {
                bottom = next;
            }
            prim->v2 = prim->v3 = bottom;
            prim->tpage = page;
            prim = &D_801C517C[i][j].unk10[1];
            prim->tag = EFFECT_PRIM_TAG(POLY_FT4);
            *(u32 *)&prim->r0 = EFFECT_PRIM_CODE(0x2C) | 0x808080;
            prim->u0 = prim->u2 = u;
            next = x + 8;
            prim->u1 = prim->u3 = next >= 320 ? u + 7 : u + 8;
            prim->v0 = prim->v1 = y;
            next = y + 8;
            if (next >= 216) {
                bottom = last;
            } else {
                bottom = next;
            }
            prim->v2 = prim->v3 = bottom;
            prim->tpage = page;
        }
        point++;
    }
}

void func_801A1BC0(s32 arg0, s32 arg1) {
    D_801C1BAC_entry *point;
    s32 phase;
    s32 height;
    s32 angle;
    s32 down;
    s32 i;
    s32 j;

    phase = arg0 * ((arg0 >> 1) + 208);
    height = arg1 * rsin((arg0 << 10) / arg1) >> 12;
    height = rsin((height << 12) / arg1) * 48 >> 12;
    point = D_801C1BAC[0];
    for (i = 0; i < D_801C1BAC_ROWS; i++) {
        for (j = 0; j < D_801C1BAC_COLUMNS; j++, point++) {
            if (!(point->unk4.pad & (D_801C1BAC_FLAG_1 | D_801C1BAC_FLAG_2))) {
                angle = j * 6144 / D_801C1BAC_COLUMNS;
                down = (rsin(rcos(angle) * 1536 >> 12) * 896 >> 12) + (i << 10);
                down = down * 3 / 5;
                angle = rsin(angle) * 1408 >> 12;
                point->unk4.vz = height * rsin(phase + down + angle) >> 12;
            }
        }
    }
}

static void func_801A1DBC(MATRIX *arg0) {
    // The first eight elements are cleared as four packed words.
    *(s32 *)&arg0->m[0][0] = *(s32 *)&arg0->m[0][2] = *(s32 *)&arg0->m[1][1] = *(s32 *)&arg0->m[2][0] = 0;
    arg0->m[0][0] = arg0->m[1][1] = arg0->m[2][2] = ONE;
}

void func_801A1DE0(s32 arg0, u32 arg1) {
    MATRIX m;
    D_801C517C_entry *cell;
    POLY_FT4 *prim;
    s32 i;
    s32 j;

    func_801A1DBC(&m);
    m.t[0] = 4;
    m.t[1] = 4;
    m.t[2] = D_800FA500;
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    for (i = 0; i < D_801C1BAC_ROWS; i++) {
        for (j = 0; j < D_801C1BAC_COLUMNS; j++) {
            gte_ldv0(&D_801C1BAC[i][j].unk4);
            gte_rtps();
            gte_stsxy(&D_801C1BAC[i][j].unk0);
        }
    }
    cell = D_801C517C[0];
    for (i = 0; i < D_801C1BAC_ROWS - 1; i++) {
        for (j = 0; j < D_801C1BAC_COLUMNS - 1; cell++, j++) {
            prim = &cell->unk10[arg0];
            *(u32 *)&prim->r0 = arg1 | EFFECT_PRIM_CODE(0x2C);
            *(s32 *)&prim->x0 = *(s32 *)&cell->unk0[0]->unk0;
            *(s32 *)&prim->x1 = *(s32 *)&cell->unk0[1]->unk0;
            *(s32 *)&prim->x2 = *(s32 *)&cell->unk0[2]->unk0;
            *(s32 *)&prim->x3 = *(s32 *)&cell->unk0[3]->unk0;
            addPrim(&D_800FA5E8->unk4064[1], prim);
        }
    }
}

static s32 func_801A1F7C(D_801A9B8C_Node *arg0) {
    if (arg0->unkC < FUNC_801A1F7C_COUNT) {
        func_801A1580();
        func_801A1BC0(arg0->unkC, FUNC_801A1F7C_COUNT);
        func_801A1DE0(D_800E3F78, D_801A8B50[arg0->unkC]);
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_801A154C();
    }
    if (arg0->unkC == FUNC_801A1F7C_COUNT) {
        func_801A151C();
    }
    arg0->unkC++;
    return arg0->unkC > FUNC_801A1F7C_COUNT ? 2 : 0;
}

s32 func_801A2054(D_801A9B8C_Node *arg0) {
    func_801A1398_arg0 *build;
    func_801A2054_work *work;
    s32 active;
    s32 i;
    s32 j;

    build = func_800B3698(sizeof(func_801A1398_arg0));
    work = func_800B3698(sizeof(func_801A2054_work));
    active = 0;
    build->unk0 = D_801A8854;
    build->unk1C = EFFECT_EMIT_SEMITRANS | EFFECT_EMIT_G_SEMITRANS | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    *(u32 *)&build->unk8 = 0;
    work->unk58.vx = 0;
    work->unk58.vy = 0;
    work->unk58.vz = -0x1000;
    work->unk68.vx = arg0->unk18.vx;
    work->unk68.vy = arg0->unk18.vy;
    work->unk68.vz = arg0->unk18.vz;
    for (i = 0; i < D_801DE67C_COUNT; i++) {
        if (D_801DE67C[i].unk0 & arg0->unkE) {
            work->unk8.t[0] = D_801DE67C[i].unk8.vx;
            work->unk8.t[1] = D_801DE67C[i].unk8.vy;
            work->unk8.t[2] = D_801DE67C[i].unk8.vz;
            func_800C6F88(func_800C6EAC(&work->unk58, &work->unk68, &work->unk78), &work->unk8, &work->unk78);
            func_800C6F88(D_801DE67C[i].unk8.pad, &work->unk28, &work->unk68);
            MulMatrix(&work->unk28, &work->unk8);
            work->unk0.vx = D_801DE67C[i].unk10.pad;
            work->unk0.vy = 0;
            work->unk0.vz = 0;
            ApplyMatrixSV(&work->unk28, &work->unk0, &work->unk0);
            work->unk8.t[0] += work->unk0.vx;
            work->unk8.t[1] += work->unk0.vy;
            work->unk8.t[2] += work->unk0.vz;
            work->unk48.vx = work->unk48.vy = work->unk48.vz = D_801DE67C[i].unk6;
            ScaleMatrix(&work->unk8, &work->unk48);
            CompMatrix(&D_800F02C8, &work->unk8, &work->unk8);
            SetRotMatrix(&work->unk8);
            SetTransMatrix(&work->unk8);
            build->unk20 = D_801A8C3C[D_801DE67C[i].unk2];
            if (D_801DE67C[i].unk4 >= 6) {
                build->unkC = (D_801DE67C[i].unk4 - 6) * 682;
                build->unk1C |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
            }
            D_801C1B9C = func_801A1398(build, D_800FA5E8->ot, 2, D_801C1B9C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801DE67C[i].unk4++;
                if (D_801DE67C[i].unk4 < 12) {
                    D_801DE67C[i].unk2 = (D_801DE67C[i].unk2 + 1) & 0xF;
                    D_801DE67C[i].unk8.vx += D_801DE67C[i].unk10.vx;
                    D_801DE67C[i].unk8.vy += D_801DE67C[i].unk10.vy;
                    D_801DE67C[i].unk8.vz += D_801DE67C[i].unk10.vz;
                    D_801DE67C[i].unk6 += D_801DE67C[i].unk6 / 7;
                    D_801DE67C[i].unk8.pad += 0x200;
                    D_801DE67C[i].unk10.pad += 10;
                    active++;
                } else {
                    D_801DE67C[i].unk0 = 0;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_801A2054_work));
    func_800B36B8(sizeof(func_801A1398_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 21) {
        for (i = 0; i < 1; i++) {
            for (j = 0; j < D_801DE67C_COUNT; j++) {
                if (D_801DE67C[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801DE67C_COUNT) {
                break;
            }
            D_801DE67C[j].unk0 = arg0->unkE;
            D_801DE67C[j].unk2 = arg0->unk22;
            D_801DE67C[j].unk4 = 0;
            D_801DE67C[j].unk6 = 0x300;
            D_801DE67C[j].unk8 = arg0->unk10;
            D_801DE67C[j].unk8.pad = arg0->unk20;
            D_801DE67C[j].unk10.vx = arg0->unk18.vx * 75 >> 11;
            D_801DE67C[j].unk10.vy = arg0->unk18.vy * 75 >> 11;
            D_801DE67C[j].unk10.vz = arg0->unk18.vz * 75 >> 11;
            D_801DE67C[j].unk10.pad = 100;
        }
    }
    arg0->unk20 += 0x100;
    arg0->unk22 = (arg0->unk22 - 1) & 0xF;
    arg0->unkC++;
    if (arg0->unkC < 12 || active != 0) {
        return 0;
    }
    return 2;
}

s32 func_801A2518(D_801A9B8C_Node *arg0) {
    D_801A9B8C_Node *node;
    SVECTOR offset;
    s32 i;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_801A1998();
    }
    if (arg0->unkC == 1) {
        func_800B3B54(&D_800EF2D0[D_801A8D48], &D_801DEFDC, &D_801A2A98);
        func_800C2AB0(&D_800EF2D0[D_801A8D48], 1);
    }
    if (arg0->unkC == 6) {
        for (i = 0; i < 8; i += 2) {
            node = func_800B2A84(&D_801A9B8C, func_801A2054);
            node->unkC = 0;
            node->unkE = 1 << i;
            func_800B3960(&D_800EF2D0[D_801A8D48], FUNC_800B3960_UNK_F1, 0x800, &arg0->unk10);
            ApplyMatrixSV(&D_800EF2D0[D_801A8D48].mtx, &D_801A8BFC[i], &offset);
            node->unk10.vx = arg0->unk10.vx + offset.vx;
            node->unk10.vy = arg0->unk10.vy + offset.vy;
            node->unk10.vz = arg0->unk10.vz + offset.vz;
            ApplyMatrixSV(&D_800EF2D0[D_801A8D48].mtx, &D_801A8BFC[i + 1], &offset);
            node->unk18.vx = arg0->unk10.vx + offset.vx - node->unk10.vx;
            node->unk18.vy = arg0->unk10.vy + offset.vy - node->unk10.vy;
            node->unk18.vz = arg0->unk10.vz + offset.vz - node->unk10.vz;
            VectorNormalSS(&node->unk18, &node->unk18);
            node->unk20 = rand() % 4096;
            node->unk22 = 0;
        }
    }
    if (arg0->unkC == 14) {
        node = func_800B2A84(&D_801A9B8C, func_801A1F7C);
        node->unkC = 0;
    }
    if (arg0->unkC == 41) {
        func_800C00D8(D_801A8D40->anims->parts, D_801A8D40->anims->unk010);
    }
    if (arg0->unkC == 6) {
        func_800C4764(D_801A8AC4, 0, 128);
    }
    arg0->unkC++;
    return (arg0->unkC > 45) * 2;
}

static s32 func_801A2840(D_801A8D6C_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801A9B9C[0], (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return arg0->unkE != 0 ? 2 : 0;
}

static s32 func_801A2898(D_801A8D6C_Node *arg0) {
    D_801A8D6C_Node *task;
    s32 count;

    D_801C1B9C = (arg0->unkC & 1) ? D_801A9B9C[1] : D_801A9B9C[0];
    count = func_800B2B68(&D_801A9B8C);
    if (count == 0) {
        task = func_800B2A84(&D_801A8D6C, func_801A2840);
        task->unkC = 0;
        task->unkE = 0;
    }
    arg0->unkC++;
    return count == 0 ? 2 : 0;
}
