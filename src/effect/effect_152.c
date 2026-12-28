/**
 * @file effect_152.c
 * @brief Ultrasonic Waves
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "effect/effect_152.h"
#include "effect/lib/emit_mode.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"

extern void *D_801D4F44;

extern u8 *D_801D4F40;

extern func_800B2A84_List D_801D4F30;

extern func_800B2A84_List D_801D4110;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801D4110_Node;

#define D_801D40F0_COUNT 2
#define D_801D4120_COUNT 100
#define D_801D4F80_COUNT 100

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
} D_801D4F30_Node;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ u8 pad10[0x18 - 0x10];
} D_801D4F80_entry;

#define D_801D4F80_UNK0_FLAG_1 0x1
#define D_801D4F80_UNK0_FLAG_2 0x2
#define D_801D4F80_UNK0_FLAG_4 0x4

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
} func_801A13A8_arg0; /* 0x6C */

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
} func_801A0104_prim; /* 0x20 */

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
} func_801A0498_prim; /* 0x28 */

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
} func_801A0888_prim; /* 0x28 */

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
} func_801A0D98_prim; /* 0x34 */

extern u8 D_801A2C60[];
extern u8 D_801A2D10[];
extern BattleSpriteAnim D_801D3730;
extern BattleSpriteAnim D_801D38DC;
extern BattleSpriteAnim D_801D3AFC;
extern BattleSpriteAnim D_801D3B24;
extern BattleSpriteAnim D_801D3C14;
extern s32 D_801D3CF0[];
extern u8 D_801D3F60[];
extern u32 D_801D40B8[10];
extern EffectAnimSet *D_801D40E0;
extern s32 D_801D40E4;
extern s32 D_801D40E8;
extern D_801D4110_Node D_801D40F0[D_801D40F0_COUNT];
extern D_801D4F30_Node D_801D4120[D_801D4120_COUNT];
extern SVECTOR D_801D4F48;
extern SVECTOR D_801D4F50;
extern MATRIX D_801D4F60;
extern D_801D4F80_entry D_801D4F80[D_801D4F80_COUNT];

s32 func_801A2B6C(D_801D4110_Node *arg0);
static s32 func_801A2BC4(D_801D4110_Node *arg0);
void *func_801A0888(func_801A13A8_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
s32 func_801A152C(D_801D4F30_Node *arg0);
s32 func_801A198C(D_801D4F30_Node *arg0);
s32 func_801A1C70(D_801D4F30_Node *arg0);
s32 func_801A1F98(D_801D4F30_Node *arg0);
s32 func_801A22B0(D_801D4F30_Node *arg0);
s32 func_801A25D8(D_801D4F30_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801D4110_Node *task;
    D_801D4F30_Node *node;
    s32 i;

    D_801D4F40 = D_801A2D10;
    D_801D40E0 = arg0;
    D_801D40E4 = arg0->anims->parts->half[0].unk0;
    D_801D40E8 = arg0->slot;
    func_800B2A00(&D_801D4110, D_801D40F0, sizeof(D_801D4110_Node), D_801D40F0_COUNT);
    task = func_800B2A84(&D_801D4110, func_801A2BC4);
    task->unkC = 0;
    func_800B2A00(&D_801D4F30, D_801D4120, sizeof(D_801D4F30_Node), D_801D4120_COUNT);
    node = func_800B2A84(&D_801D4F30, func_801A25D8);
    node->unkC = 0;
    for (i = 0; i < D_801D4F80_COUNT; i++) {
        D_801D4F80[i].unk0 = 0;
    }
    func_800C3BE0(D_801A2C60);
    func_800BB084(D_801A2D10);
    return &D_801D4110;
}

static void *func_801A0104(func_801A13A8_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitTexTri *tri;
    func_801A0104_prim *prim;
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

static void *func_801A0498(func_801A13A8_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitTexQuad *quad;
    func_801A0498_prim *prim;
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
void *func_801A0888(func_801A13A8_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudTexTri *tri;
    func_801A0888_prim *prim;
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
            do {
                gte_ldv3(&verts[tri->idx0], &verts[tri->idx1],
                         &verts[(u16)tri->idx2uv2]);
            } while (0);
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
INCLUDE_ASM("asm/ovl/effect_152/nonmatchings/effect_152", func_801A0888);
#endif

static void *func_801A0D98(func_801A13A8_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudTexQuad *quad;
    func_801A0D98_prim *prim;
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

void *func_801A13A8(func_801A13A8_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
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
        arg3 = func_801A0104(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A0498(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }

    arg0->unk24 += 2;
    if (*arg0->unk24 != 0) {
        arg3 = func_801A0888(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A0D98(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    return arg3;
}

s32 func_801A152C(D_801D4F30_Node *arg0) {
    BattleSpritePrim *prim;
    s32 shade;
    s32 done;
    void **head;

    func_800C96E4(&arg0->unk10, arg0->unk1C, -(arg0->unk1C >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801D38DC;
    prim->frame = arg0->unkC;
    prim->angle = arg0->unk18;
    prim->flags = BATTLE_SPRITE_FLAG_ROTATE | BATTLE_SPRITE_FLAG_UV_INSET;
    if (arg0->unkC >= 8) {
        shade = 128 - ((arg0->unkC - 8) << 5);
        *(u32 *)&prim->colour = shade | (shade << 16 | shade << 8);
        prim->flags |= BATTLE_SPRITE_FLAG_COLOUR;
    }
    head = &D_801D4F44;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        done = (prim->nextOffset >> 14) & 2;
    } else {
        done = 0;
    }
    return done;
}

s32 func_801A1660(D_801D4F30_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleSpritePrim *prim;
    s32 pull;
    s32 shade;
    void **head;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk10.pad;
    RotMatrix(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk20;
    ScaleMatrix(&m, &scale);
    MulMatrix2(&D_801D4F60, &m);
    MulMatrix2(&D_800F02C8, &m);
    ApplyMatrixLV(&D_800F02C8, (VECTOR *)m.t, (VECTOR *)m.t);
    m.t[0] += D_800F02C8.t[0];
    m.t[1] += D_800F02C8.t[1];
    m.t[2] += D_800F02C8.t[2];
    VectorNormal((VECTOR *)m.t, &scale);
    pull = -(arg0->unk20 >> 4);
    m.t[0] += scale.vx * pull >> 12;
    m.t[1] += scale.vy * pull >> 12;
    m.t[2] += scale.vz * pull >> 12;
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801D3AFC;
    prim->frame = 0;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    *(u32 *)&prim->colour = D_801D40B8[arg0->unkC % 10];
    prim->flags |= BATTLE_SPRITE_FLAG_COLOUR;
    if (arg0->unkC >= 16) {
        pull = 128 - ((arg0->unkC - 16) << 5);
        shade = prim->colour.r;
        prim->colour.r = shade * pull >> 7;
        shade = prim->colour.g;
        prim->colour.g = shade * pull >> 7;
        shade = prim->colour.b;
        prim->colour.b = shade * pull >> 7;
    }
    head = &D_801D4F44;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk10.vx += arg0->unk18;
    arg0->unk10.vy += arg0->unk1A;
    arg0->unk10.vz += arg0->unk1C;
    arg0->unk10.pad += arg0->unk1E;
    arg0->unk20 += arg0->unk22;
    arg0->unkC++;
    return (arg0->unkC > 20) * 2;
}

s32 func_801A198C(D_801D4F30_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    func_801A13A8_arg0 *build;
    s32 pull;
    s32 index;
    void **head;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk10.pad;
    RotMatrix(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk20;
    ScaleMatrix(&m, &scale);
    MulMatrix2(&D_801D4F60, &m);
    MulMatrix2(&D_800F02C8, &m);
    ApplyMatrixLV(&D_800F02C8, (VECTOR *)m.t, (VECTOR *)m.t);
    m.t[0] += D_800F02C8.t[0];
    m.t[1] += D_800F02C8.t[1];
    m.t[2] += D_800F02C8.t[2];
    VectorNormal((VECTOR *)m.t, &scale);
    pull = -(arg0->unk20 >> 4);
    m.t[0] += scale.vx * pull >> 12;
    m.t[1] += scale.vy * pull >> 12;
    m.t[2] += scale.vz * pull >> 12;
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    build = func_800B3698(sizeof(func_801A13A8_arg0));
    build->unk0 = D_801D3CF0;
    build->unk1C = EFFECT_EMIT_SEMITRANS | EFFECT_EMIT_G_SEMITRANS | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    index = arg0->unkC % 10;
    *(u32 *)&build->unk8 = 0;
    build->unk20 = D_801D40B8[index];
    if (arg0->unkC >= 16) {
        build->unkC = (arg0->unkC - 16) << 10;
        build->unk1C |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
    }
    head = &D_801D4F44;
    *head = func_801A13A8(build, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(func_801A13A8_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk10.vx += arg0->unk18;
    arg0->unk10.vy += arg0->unk1A;
    arg0->unk10.vz += arg0->unk1C;
    arg0->unk10.pad += arg0->unk1E;
    arg0->unk20 += arg0->unk22;
    arg0->unkC++;
    return (arg0->unkC > 20) * 2;
}

s32 func_801A1C70(D_801D4F30_Node *arg0) {
    BattleSpritePrim *prim;
    s32 active;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801D3730;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    for (i = 0; i < D_801D4F80_COUNT; i++) {
        if (D_801D4F80[i].unk0 & D_801D4F80_UNK0_FLAG_1) {
            prim->frame = D_801D4F80[i].unk4;
            func_800C96E4(&D_801D4F80[i].unk8, D_801D4F80[i].unk6, -(D_801D4F80[i].unk6 >> 4));
            D_801D4F44 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D4F44);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D4F80[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801D4F80[i].unk0 = 0;
                } else {
                    active++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 9) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < D_801D4F80_COUNT; j++) {
                if (D_801D4F80[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801D4F80_COUNT) {
                break;
            }
            D_801D4F80[j].unk0 = D_801D4F80_UNK0_FLAG_1;
            D_801D4F80[j].unk4 = 0;
            D_801D4F80[j].unk6 = rand() % 1792 + 0x300;
            D_801D4F80[j].unk8 = arg0->unk10;
            D_801D4F80[j].unk8.vx += rand() % 800 - 400;
            D_801D4F80[j].unk8.vy += rand() % 800 - 400;
            D_801D4F80[j].unk8.vz += rand() % 800 - 400;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

s32 func_801A1F98(D_801D4F30_Node *arg0) {
    BattleSpritePrim *prim;
    s32 active;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801D3B24;
    prim->flags = 0;
    for (i = 0; i < D_801D4F80_COUNT; i++) {
        if (D_801D4F80[i].unk0 & D_801D4F80_UNK0_FLAG_2) {
            prim->frame = D_801D4F80[i].unk4;
            func_800C96E4(&D_801D4F80[i].unk8, D_801D4F80[i].unk6, -(D_801D4F80[i].unk6 >> 4));
            D_801D4F44 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D4F44);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D4F80[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801D4F80[i].unk0 = 0;
                } else {
                    active++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 14) {
        for (i = 0; i < 1; i++) {
            for (j = 0; j < D_801D4F80_COUNT; j++) {
                if (D_801D4F80[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801D4F80_COUNT) {
                break;
            }
            D_801D4F80[j].unk0 = D_801D4F80_UNK0_FLAG_2;
            D_801D4F80[j].unk4 = 0;
            D_801D4F80[j].unk6 = rand() % 1024 + 0x300;
            D_801D4F80[j].unk8 = arg0->unk10;
            D_801D4F80[j].unk8.vx += rand() % 900 - 450;
            D_801D4F80[j].unk8.vy += rand() % 900 - 450;
            D_801D4F80[j].unk8.vz += rand() % 900 - 450;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

s32 func_801A22B0(D_801D4F30_Node *arg0) {
    BattleSpritePrim *prim;
    s32 active;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801D3C14;
    prim->flags = 0;
    for (i = 0; i < D_801D4F80_COUNT; i++) {
        if (D_801D4F80[i].unk0 & D_801D4F80_UNK0_FLAG_4) {
            prim->frame = D_801D4F80[i].unk4;
            func_800C96E4(&D_801D4F80[i].unk8, D_801D4F80[i].unk6, -(D_801D4F80[i].unk6 >> 4));
            D_801D4F44 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D4F44);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D4F80[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801D4F80[i].unk0 = 0;
                } else {
                    active++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 14) {
        for (i = 0; i < 1; i++) {
            for (j = 0; j < D_801D4F80_COUNT; j++) {
                if (D_801D4F80[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801D4F80_COUNT) {
                break;
            }
            D_801D4F80[j].unk0 = D_801D4F80_UNK0_FLAG_4;
            D_801D4F80[j].unk4 = 0;
            D_801D4F80[j].unk6 = rand() % 1280 + 0x500;
            D_801D4F80[j].unk8 = arg0->unk10;
            D_801D4F80[j].unk8.vx += rand() % 900 - 450;
            D_801D4F80[j].unk8.vy += rand() % 900 - 450;
            D_801D4F80[j].unk8.vz += rand() % 900 - 450;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

s32 func_801A25D8(D_801D4F30_Node *arg0) {
    VECTOR forward;
    VECTOR dir;
    VECTOR axis;
    D_801D4F30_Node *node;
    D_801D4F30_Node *wave;

    forward.vx = 0;
    forward.vy = 0;
    forward.vz = -0x1000;
    dir.vx = D_801D4F50.vx - D_801D4F48.vx;
    dir.vy = D_801D4F50.vy - D_801D4F48.vy;
    dir.vz = D_801D4F50.vz - D_801D4F48.vz;
    VectorNormal(&dir, &dir);
    func_800C6F88(func_800C6EAC(&forward, &dir, &axis), &D_801D4F60, &axis);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_800B3960(&D_800EF2D0[D_801D40E8], FUNC_800B3960_UNK_F0, 0x1000, &D_801D4F48);
        func_800C6DEC(&D_800EF2D0[D_801D40E4], &D_801D4F50);
    }
    if (arg0->unkC >= 1 && arg0->unkC < 15 && arg0->unkC % 5 == 1) {
        node = func_800B2A84(&D_801D4F30, func_801A152C);
        node->unkC = 0;
        node->unk10 = D_801D4F48;
        node->unk10.vx += rand() % 110 - 55;
        node->unk10.vy += rand() % 110 - 55;
        node->unk10.vz += rand() % 110 - 55;
        node->unk18 = rand() % 4096;
        node->unk1C = rand() % 1024 + 0x900;
    }
    if (arg0->unkC >= 5 && arg0->unkC < 21) {
        wave = func_800B2A84(&D_801D4F30, func_801A198C);
        wave->unkC = 0;
        wave->unk10 = D_801D4F48;
        wave->unk10.pad = rand() % 4096;
        wave->unk18 = (D_801D4F50.vx - D_801D4F48.vx) / 18;
        wave->unk1A = (D_801D4F50.vy - D_801D4F48.vy) / 18;
        wave->unk1C = (D_801D4F50.vz - D_801D4F48.vz) / 18;
        wave->unk1E = rand() % 40 + 10;
        wave->unk20 = wave->unk22 = 151;
    }
    if (arg0->unkC == 25) {
        node = func_800B2A84(&D_801D4F30, func_801A1C70);
        node->unkC = 0;
        node->unk10 = D_801D4F50;
    }
    if (arg0->unkC == 26) {
        node = func_800B2A84(&D_801D4F30, func_801A1F98);
        node->unkC = 0;
        node->unk10 = D_801D4F50;
    }
    if (arg0->unkC == 26) {
        node = func_800B2A84(&D_801D4F30, func_801A22B0);
        node->unkC = 0;
        node->unk10 = D_801D4F50;
    }
    if (arg0->unkC == 35) {
        func_800BFE1C(D_801D40E0->anims->parts);
    }
    if (arg0->unkC == 1) {
        func_800C4764(D_801D3F60, 0, 128);
    }
    arg0->unkC++;
    return (arg0->unkC > 40) * 2;
}

s32 func_801A2B6C(D_801D4110_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801D4F40, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

static s32 func_801A2BC4(D_801D4110_Node *arg0) {
    D_801D4110_Node *task;
    s32 count;

    D_801D4F44 = (arg0->unkC & 1) ? D_801D4F40 + 0x8000 : D_801D4F40;
    count = func_800B2B68(&D_801D4F30);
    if (count == 0) {
        task = func_800B2A84(&D_801D4110, func_801A2B6C);
        task->unkC = 0;
        task->unkE = 0;
    }
    arg0->unkC++;
    return (count == 0) * 2;
}
