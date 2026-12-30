/**
 * @file effect_165.c
 * @brief Lion Heart
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "effect/lib/emit_mode.h"
#include "psxsdk/libcd.h"
#include "battle/bc_object10.h"
#include "effect/gte_func_801A00DC.h"
#include "effect/gte_func_801A0774.h"
#include "psxsdk/inline_c.h"
#include "battle/bc_object16.h"
#include "psxsdk/libc.h"

#define FUNC_801B5608_POINTS 17

typedef struct {
    /** 0x000 */ float unk0[FUNC_801B5608_POINTS];
    /** 0x044 */ float unk44[FUNC_801B5608_POINTS];
    /** 0x088 */ float unk88[FUNC_801B5608_POINTS];
    /** 0x0CC */ float unkCC[49];
} func_801B5608_work;

static void func_801B5308(float *arg0, float *arg1, float *arg2, s16 arg3, s16 arg4, float *arg5);

static void func_801B5020(s32 arg0, float *arg1, float *arg2, float *arg3);

#define FUNC_801A69D8_POINTS 17

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ EffectPrimUV unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ EffectPrimUV unk1C;
    /** 0x20 */ u32 unk20;
    /** 0x24 */ u16 unk24;
    /** 0x26 */ u16 unk26;
    /** 0x28 */ EffectPrimUV unk28;
    /** 0x2C */ u32 unk2C;
    /** 0x30 */ u16 unk30;
    /** 0x32 */ u16 unk32;
    /** 0x34 */ EffectPrimUV unk34;
    /** 0x38 */ u32 unk38;
} func_801B1450_packet;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ EffectPrimUV unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ EffectPrimUV unk1C;
    /** 0x20 */ u32 unk20;
    /** 0x24 */ u16 unk24;
    /** 0x26 */ u16 unk26;
    /** 0x28 */ EffectPrimUV unk28;
    /** 0x2C */ u32 unk2C;
} func_801B0DC0_packet;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ EffectPrimUV unk10;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ EffectPrimUV unk18;
    /** 0x1C */ u16 unk1C;
    /** 0x1E */ u16 unk1E;
    /** 0x20 */ EffectPrimUV unk20;
    /** 0x24 */ u16 unk24;
    /** 0x26 */ u16 unk26;
    /** 0x28 */ EffectPrimUV unk28;
    /** 0x2C */ u32 unk2C;
} func_801B07BC_packet;

typedef union {
    /** 0x00 */ u32 word;
    /** 0x00 */ CVECTOR cv;
} func_801B1C70_colour;

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ s32 *unk4;
    /** 0x08 */ union {
        /** 0x00 */ s32 word;
        /** 0x00 */ CVECTOR cv;
    } unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ RECT unk18;
    /** 0x20 */ s32 unk20;
    /** 0x24 */ u32 unk24;
    /** 0x28 */ s32 *unk28;
    /** 0x2C */ s32 unk2C;
    /** 0x30 */ u8 pad30[0x34 - 0x30];
    /** 0x34 */ s32 unk34;
    /** 0x38 */ s32 unk38;
    /** 0x3C */ u8 pad3C[0x5C - 0x3C];
    /** 0x5C */ func_801B1C70_colour unk5C[5];
    /** 0x70 */ s32 unk70;
    /** 0x74 */ s32 unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ s32 unk7C;
    /** 0x80 */ s32 unk80;
    /** 0x84 */ s32 unk84;
    /** 0x88 */ u32 unk88;
    /** 0x8C */ u32 unk8C;
} func_801B1C70_arg0;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ EffectPrimUV unk10;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ EffectPrimUV unk18;
    /** 0x1C */ u16 unk1C;
    /** 0x1E */ u16 unk1E;
    /** 0x20 */ EffectPrimUV unk20;
    /** 0x24 */ u32 unk24;
} func_801B1C70_prim;

static func_801B1C70_prim *func_801B1450(func_801B1C70_arg0 *arg0, u32 *arg1, s32 arg2, func_801B1C70_prim *arg3);

static func_801B1C70_prim *func_801B0DC0(func_801B1C70_arg0 *arg0, u32 *arg1, s32 arg2, func_801B1C70_prim *arg3);

static func_801B1C70_prim *func_801B07BC(func_801B1C70_arg0 *arg0, u32 *arg1, s32 arg2, func_801B1C70_prim *arg3);

static func_801B1C70_prim *func_801B02B0(func_801B1C70_arg0 *arg0, u32 *arg1, s32 arg2, func_801B1C70_prim *arg3);

#define D_801F1840_COUNT 6

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u8 pad4[0x14 - 0x4];
} D_801F1840_Node;

extern D_801F1840_Node D_801F1840[D_801F1840_COUNT];

extern u8 *D_801F1780;

static void func_801B1F08(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2);

extern s16 D_801F402E[];

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801B5A50_unk078;

static void func_801B5998(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

extern s32 D_801F1788;

extern u8 *D_801F1784;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s16 *unk14;
    /** 0x18 */ MATRIX *unk18;
    /** 0x1C */ BattleEffectSlot *unk1C;
} func_801B3DFC_arg0;

s32 func_801B3DFC(func_801B3DFC_arg0 *arg0);

extern s32 D_801F4134;

extern func_800B2A84_List D_801F1770;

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
} D_801F1770_Node;

void func_801B5B1C(D_801F1770_Node *arg0);

extern MATRIX *D_801F4028;

#define D_801F06EC_COUNT 56

extern s32 D_801F06EC[D_801F06EC_COUNT];

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_801B3BDC_arg0_unk58;

#define FUNC_801B3BDC_ARG0_UNK24_FLAG_2000 0x2000
#define FUNC_801B3BDC_ARG0_UNK2C_FLAG_1 0x1
#define FUNC_801B3BDC_ARG0_UNK2C_FLAG_2 0x2
#define FUNC_801B3BDC_ARG0_UNK2C_FLAG_4 0x4

typedef struct {
    /** 0x00 */ EffectMeshTri *unk0;
    /** 0x04 */ SVECTOR *unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u8 padC[0x10 - 0xC];
    /** 0x10 */ CVECTOR unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ u8 pad1A[0x1C - 0x1A];
    /** 0x1C */ s32 *unk1C;
    /** 0x20 */ s32 *unk20;
    /** 0x24 */ s32 unk24;
    /** 0x28 */ s32 *unk28;
    /** 0x2C */ s32 unk2C;
    /** 0x30 */ u32 unk30;
    /** 0x34 */ u32 unk34;
    /** 0x38 */ u32 unk38;
    /** 0x3C */ u32 *unk3C;
    /** 0x40 */ s32 unk40;
    /** 0x44 */ POLY_FT3 *unk44;
    /** 0x48 */ s32 unk48;
    /** 0x4C */ u8 pad4C[0x50 - 0x4C];
    /** 0x50 */ s32 unk50;
    /** 0x54 */ s32 unk54;
    /** 0x58 */ func_801B3BDC_arg0_unk58 unk58[6];
    /** 0xB8 */ SVECTOR unkB8;
    /** 0xC0 */ u8 padC0[0xC8 - 0xC0];
    /** 0xC8 */ union {
        func_801B3BDC_arg0_unk58 *ptrs[D_801F06EC_COUNT];
        MATRIX mtx;
    } unkC8;
} func_801B3BDC_arg0;

typedef struct {
    /** 0x00 */ struct EffectAttachment unk0;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801B3A2C_unk078;

static void func_801B20F4(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3);
static void func_801B22A0(func_801B3BDC_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3, SVECTOR *arg4);
static void func_801B23E0(func_801B3BDC_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3);
static void func_801B24F4(func_801B3BDC_arg0 *arg0);
static void func_801B25E4(func_801B3BDC_arg0 *arg0);
static void func_801B2730(func_801B3BDC_arg0 *arg0);
static POLY_FT3 *func_801B2EB8(func_801B3BDC_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3);
static void func_801B3A2C(func_801B3BDC_arg0 *arg0, BattleEffectSlot *arg1);
static void func_801B3BDC(func_801B3BDC_arg0 *arg0, BattleEffectSlot *arg1, MATRIX *arg2);
s32 func_801B3770(EffectMesh *arg0, func_801B3BDC_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4);


static void func_801B29F0(func_801B3BDC_arg0 *arg0);
POLY_FT3 *func_801B2FD8(func_801B3BDC_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B0000);

static func_801B1C70_prim *func_801B02B0(func_801B1C70_arg0 *arg0, u32 *arg1, s32 arg2, func_801B1C70_prim *arg3) {
    EffectEmitTexTri *tri;
    func_801B1C70_prim *prim;
    s32 *cursor;
    s32 *verts;
    u32 colour;
    s32 width;
    s32 height;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk28;
    verts = arg0->unk4;
    prim = arg3;
    width = arg0->unk18.w;
    height = arg0->unk18.h;
    count = cursor[0];
    arg0->unk28 = cursor + 1;

    tri = (EffectEmitTexTri *)arg0->unk28;
    for (i = 0; i < count; i++, tri++) {

        do {
            gte_ldv3(&verts[tri->idx0], &verts[tri->idx1], &verts[(u16)tri->idx2uv2]);
        } while (0);
        gte_rtpt();
        setlen(prim, 9);
        colour = arg0->unk24 | EFFECT_PRIM_CODE(0x24);
        prim->unk8 = colour;
        if (arg0->unk20 & EFFECT_EMIT_SEMITRANS) {
            prim->unk8 = colour | EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk20 & EFFECT_EMIT_OPAQUE) {
            prim->unk8 &= ~EFFECT_PRIM_CODE(2);
        }
        prim->unk10.word = tri->uv0;
        prim->unk18.word = tri->uv1;
        prim->unk20.word = tri->idx2uv2 >> 16;
        gte_stflg(&arg0->unk38);
        if (!(arg0->unk38 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            if (arg0->unk80 != 0) {
                arg0->unk70 = prim->unk10.byte[0] + arg0->unk80;
                arg0->unk74 = prim->unk18.byte[0] + arg0->unk80;
                arg0->unk78 = prim->unk20.byte[0] + arg0->unk80;
                if (arg0->unk70 >= 256 || arg0->unk74 >= 256 || arg0->unk78 >= 256) {
                    arg0->unk70 -= width;
                    arg0->unk74 -= width;
                    arg0->unk78 -= width;
                } else if (arg0->unk70 < 0 || arg0->unk74 < 0 || arg0->unk78 < 0) {
                    arg0->unk70 += width;
                    arg0->unk74 += width;
                    arg0->unk78 += width;
                }
                prim->unk10.byte[0] = arg0->unk70;
                prim->unk18.byte[0] = arg0->unk74;
                prim->unk20.byte[0] = arg0->unk78;
            }
            if (arg0->unk84 != 0) {
                arg0->unk70 = prim->unk10.byte[1] + arg0->unk84;
                arg0->unk74 = prim->unk18.byte[1] + arg0->unk84;
                arg0->unk78 = prim->unk20.byte[1] + arg0->unk84;
                if (arg0->unk70 >= 256 || arg0->unk74 >= 256 || arg0->unk78 >= 256) {
                    arg0->unk70 -= height;
                    arg0->unk74 -= height;
                    arg0->unk78 -= height;
                } else if (arg0->unk70 < 0 || arg0->unk74 < 0 || arg0->unk78 < 0) {
                    arg0->unk70 += height;
                    arg0->unk74 += height;
                    arg0->unk78 += height;
                }
                prim->unk10.byte[1] = arg0->unk70;
                prim->unk18.byte[1] = arg0->unk74;
                prim->unk20.byte[1] = arg0->unk78;
            }
            reject = 0;
            gte_stopz(&arg0->unk2C);
            if (arg0->unk2C != 0 && (arg0->unk2C >= 0 || (arg0->unk20 & EFFECT_EMIT_TWO_SIDED))) {
                gte_stsxy3(&prim->unkC, &prim->unk14, &prim->unk1C);
                gte_avsz3();
                if (prim->unkC >= EFFECT_EMIT_CLIP_X) {
                    reject = EFFECT_CLIP_X0;
                }
                if (prim->unk14 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X1;
                }
                if (prim->unk1C >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X2;
                }
                if (prim->unkE >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y0;
                }
                if (prim->unk16 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y1;
                }
                if (prim->unk1E >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y2;
                }
                if ((reject & EFFECT_CLIP_TRI_X) != EFFECT_CLIP_TRI_X &&
                    (reject & EFFECT_CLIP_TRI_Y) != EFFECT_CLIP_TRI_Y) {
                    gte_stotz(&arg0->unk34);
                    if (arg0->unk20 & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&prim->unk8);
                        gte_lddp(arg0->unkC);
                        gte_dpcs();
                        gte_strgb(&prim->unk8);
                    }
                    prim->unk4 = arg0->unk88;
                    prim->unk24 = arg0->unk8C;
                    addPrim(&arg1[arg0->unk34 >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk28 = (s32 *)tri;
    return prim;
}

static func_801B1C70_prim *func_801B07BC(func_801B1C70_arg0 *arg0, u32 *arg1, s32 arg2, func_801B1C70_prim *arg3) {
    EffectEmitTexQuad *quad;
    func_801B07BC_packet *prim;
    s32 *cursor;
    s32 *verts;
    u32 colour;
    u32 uv;
    s32 width;
    s32 height;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk28;
    verts = arg0->unk4;
    prim = (func_801B07BC_packet *)arg3;
    width = arg0->unk18.w;
    height = arg0->unk18.h;
    count = cursor[0];
    arg0->unk28 = cursor + 1;

    quad = (EffectEmitTexQuad *)arg0->unk28;
    for (i = 0; i < count; i++, quad++) {
        gte_ldv3(&verts[quad->idx0], &verts[quad->idx1], &verts[quad->idx2]);
        gte_rtpt();
        setlen(prim, 11);
        colour = arg0->unk24 | EFFECT_PRIM_CODE(0x2C);
        prim->unk8 = colour;
        if (arg0->unk20 & EFFECT_EMIT_SEMITRANS) {
            prim->unk8 = colour | EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk20 & EFFECT_EMIT_OPAQUE) {
            prim->unk8 &= ~EFFECT_PRIM_CODE(2);
        }
        prim->unk10.word = quad->uv0;
        prim->unk18.word = quad->uv1;
        uv = quad->uv23;
        prim->unk20.word = uv;
        prim->unk28.word = uv >> 16;
        gte_stflg(&arg0->unk38);
        if (!(arg0->unk38 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            if (arg0->unk80 != 0) {
                arg0->unk70 = prim->unk10.byte[0] + arg0->unk80;
                arg0->unk74 = prim->unk18.byte[0] + arg0->unk80;
                arg0->unk78 = prim->unk20.byte[0] + arg0->unk80;
                arg0->unk7C = prim->unk28.byte[0] + arg0->unk80;
                if (arg0->unk70 >= 256 || arg0->unk74 >= 256 || arg0->unk78 >= 256 || arg0->unk7C >= 256) {
                    arg0->unk70 -= width;
                    arg0->unk74 -= width;
                    arg0->unk78 -= width;
                    arg0->unk7C -= width;
                } else if (arg0->unk70 < 0 || arg0->unk74 < 0 || arg0->unk78 < 0 || arg0->unk7C < 0) {
                    arg0->unk70 += width;
                    arg0->unk74 += width;
                    arg0->unk78 += width;
                    arg0->unk7C += width;
                }
                prim->unk10.byte[0] = arg0->unk70;
                prim->unk18.byte[0] = arg0->unk74;
                prim->unk20.byte[0] = arg0->unk78;
                prim->unk28.byte[0] = arg0->unk7C;
            }
            if (arg0->unk84 != 0) {
                arg0->unk70 = prim->unk10.byte[1] + arg0->unk84;
                arg0->unk74 = prim->unk18.byte[1] + arg0->unk84;
                arg0->unk78 = prim->unk20.byte[1] + arg0->unk84;
                arg0->unk7C = prim->unk28.byte[1] + arg0->unk84;
                if (arg0->unk70 >= 256 || arg0->unk74 >= 256 || arg0->unk78 >= 256 || arg0->unk7C >= 256) {
                    arg0->unk70 -= height;
                    arg0->unk74 -= height;
                    arg0->unk78 -= height;
                    arg0->unk7C -= height;
                } else if (arg0->unk70 < 0 || arg0->unk74 < 0 || arg0->unk78 < 0 || arg0->unk7C < 0) {
                    arg0->unk70 += height;
                    arg0->unk74 += height;
                    arg0->unk78 += height;
                    arg0->unk7C += height;
                }
                prim->unk10.byte[1] = arg0->unk70;
                prim->unk18.byte[1] = arg0->unk74;
                prim->unk20.byte[1] = arg0->unk78;
                prim->unk28.byte[1] = arg0->unk7C;
            }
            reject = 0;
            gte_stopz(&arg0->unk2C);
            if (arg0->unk2C != 0 && (arg0->unk2C >= 0 || (arg0->unk20 & EFFECT_EMIT_TWO_SIDED))) {
                gte_stsxy3(&prim->unkC, &prim->unk14, &prim->unk1C);
                gte_ldv0(&verts[quad->idx3]);
                gte_rtps();
                if (prim->unkC >= EFFECT_EMIT_CLIP_X) {
                    reject = EFFECT_CLIP_X0;
                }
                if (prim->unk14 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X1;
                }
                if (prim->unk1C >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X2;
                }
                if (prim->unkE >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y0;
                }
                if (prim->unk16 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y1;
                }
                if (prim->unk1E >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y2;
                }
                gte_stsxy(&prim->unk24);
                gte_avsz4();
                if (prim->unk24 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X3;
                }
                if (prim->unk26 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y3;
                }
                if ((reject & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X &&
                    (reject & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                    gte_stotz(&arg0->unk34);
                    if (arg0->unk20 & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&prim->unk8);
                        gte_lddp(arg0->unkC);
                        gte_dpcs();
                        gte_strgb(&prim->unk8);
                    }
                    prim->unk4 = arg0->unk88;
                    prim->unk2C = arg0->unk8C;
                    addPrim(&arg1[arg0->unk34 >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk28 = (s32 *)quad;
    return (func_801B1C70_prim *)prim;
}

static func_801B1C70_prim *func_801B0DC0(func_801B1C70_arg0 *arg0, u32 *arg1, s32 arg2, func_801B1C70_prim *arg3) {
    EffectEmitGouraudTexTri *tri;
    func_801B0DC0_packet *prim;
    s32 *cursor;
    s32 *verts;
    u32 colour;
    s32 width;
    s32 height;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk28;
    verts = arg0->unk4;
    prim = (func_801B0DC0_packet *)arg3;
    width = arg0->unk18.w;
    height = arg0->unk18.h;
    count = cursor[0];
    arg0->unk28 = cursor + 1;

    tri = (EffectEmitGouraudTexTri *)arg0->unk28;
    for (i = 0; i < count; i++, tri++) {

        do {
            gte_ldv3(&verts[tri->idx0], &verts[tri->idx1], &verts[(u16)tri->idx2uv2]);
        } while (0);
        gte_rtpt();
        setlen(prim, 11);
        colour = tri->colour0;
        arg0->unk5C[1].word = colour;
        if (arg0->unk20 & EFFECT_EMIT_G_SEMITRANS) {
            arg0->unk5C[1].word = colour | EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk20 & EFFECT_EMIT_G_OPAQUE) {
            arg0->unk5C[1].word &= ~EFFECT_PRIM_CODE(2);
        }
        prim->unk10.word = tri->uv0;
        prim->unk1C.word = tri->uv1;
        prim->unk28.word = tri->idx2uv2 >> 16;
        arg0->unk5C[2].word = tri->colour1;
        arg0->unk5C[3].word = tri->colour2;
        gte_stflg(&arg0->unk38);
        if (!(arg0->unk38 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            if (arg0->unk80 != 0) {
                arg0->unk70 = prim->unk10.byte[0] + arg0->unk80;
                arg0->unk74 = prim->unk1C.byte[0] + arg0->unk80;
                arg0->unk78 = prim->unk28.byte[0] + arg0->unk80;
                if (arg0->unk70 >= 256 || arg0->unk74 >= 256 || arg0->unk78 >= 256) {
                    arg0->unk70 -= width;
                    arg0->unk74 -= width;
                    arg0->unk78 -= width;
                } else if (arg0->unk70 < 0 || arg0->unk74 < 0 || arg0->unk78 < 0) {
                    arg0->unk70 += width;
                    arg0->unk74 += width;
                    arg0->unk78 += width;
                }
                prim->unk10.byte[0] = arg0->unk70;
                prim->unk1C.byte[0] = arg0->unk74;
                prim->unk28.byte[0] = arg0->unk78;
            }
            if (arg0->unk84 != 0) {
                arg0->unk70 = prim->unk10.byte[1] + arg0->unk84;
                arg0->unk74 = prim->unk1C.byte[1] + arg0->unk84;
                arg0->unk78 = prim->unk28.byte[1] + arg0->unk84;
                if (arg0->unk70 >= 256 || arg0->unk74 >= 256 || arg0->unk78 >= 256) {
                    arg0->unk70 -= height;
                    arg0->unk74 -= height;
                    arg0->unk78 -= height;
                } else if (arg0->unk70 < 0 || arg0->unk74 < 0 || arg0->unk78 < 0) {
                    arg0->unk70 += height;
                    arg0->unk74 += height;
                    arg0->unk78 += height;
                }
                prim->unk10.byte[1] = arg0->unk70;
                prim->unk1C.byte[1] = arg0->unk74;
                prim->unk28.byte[1] = arg0->unk78;
            }
            reject = 0;
            gte_stopz(&arg0->unk2C);
            if (arg0->unk2C != 0 && (arg0->unk2C >= 0 || (arg0->unk20 & EFFECT_EMIT_G_TWO_SIDED))) {
                gte_stsxy3(&prim->unkC, &prim->unk18, &prim->unk24);
                gte_avsz3();
                if (prim->unkC >= EFFECT_EMIT_CLIP_X) {
                    reject = EFFECT_CLIP_X0;
                }
                if (prim->unk18 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X1;
                }
                if (prim->unk24 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X2;
                }
                if (prim->unkE >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y0;
                }
                if (prim->unk1A >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y1;
                }
                if (prim->unk26 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y2;
                }
                if ((reject & EFFECT_CLIP_TRI_X) != EFFECT_CLIP_TRI_X &&
                    (reject & EFFECT_CLIP_TRI_Y) != EFFECT_CLIP_TRI_Y) {
                    gte_stotz(&arg0->unk34);
                    arg0->unk5C[0].word = arg0->unk24;
                    arg0->unk5C[1].cv.r = arg0->unk5C[1].cv.r * arg0->unk5C[0].cv.r >> 7;
                    arg0->unk5C[1].cv.g = arg0->unk5C[1].cv.g * arg0->unk5C[0].cv.g >> 7;
                    arg0->unk5C[1].cv.b = arg0->unk5C[1].cv.b * arg0->unk5C[0].cv.b >> 7;
                    arg0->unk5C[2].cv.r = arg0->unk5C[2].cv.r * arg0->unk5C[0].cv.r >> 7;
                    arg0->unk5C[2].cv.g = arg0->unk5C[2].cv.g * arg0->unk5C[0].cv.g >> 7;
                    arg0->unk5C[2].cv.b = arg0->unk5C[2].cv.b * arg0->unk5C[0].cv.b >> 7;
                    arg0->unk5C[3].cv.r = arg0->unk5C[3].cv.r * arg0->unk5C[0].cv.r >> 7;
                    arg0->unk5C[3].cv.g = arg0->unk5C[3].cv.g * arg0->unk5C[0].cv.g >> 7;
                    arg0->unk5C[3].cv.b = arg0->unk5C[3].cv.b * arg0->unk5C[0].cv.b >> 7;
                    if (arg0->unk20 & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&arg0->unk5C[2], &arg0->unk5C[3], &arg0->unk5C[1]);
                        gte_lddp(arg0->unkC);
                        gte_dpct();
                        gte_strgb3(&prim->unk14, &prim->unk20, &prim->unk8);
                    } else {
                        prim->unk8 = arg0->unk5C[1].word;
                        prim->unk14 = arg0->unk5C[2].word;
                        prim->unk20 = arg0->unk5C[3].word;
                    }
                    prim->unk4 = arg0->unk88;
                    prim->unk2C = arg0->unk8C;
                    addPrim(&arg1[arg0->unk34 >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk28 = (s32 *)tri;
    return (func_801B1C70_prim *)prim;
}

static func_801B1C70_prim *func_801B1450(func_801B1C70_arg0 *arg0, u32 *arg1, s32 arg2, func_801B1C70_prim *arg3) {
    EffectEmitGouraudTexQuad *quad;
    func_801B1450_packet *prim;
    s32 *cursor;
    s32 *verts;
    u32 colour;
    u32 uv;
    s32 width;
    s32 height;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk28;
    verts = arg0->unk4;
    prim = (func_801B1450_packet *)arg3;
    width = arg0->unk18.w;
    height = arg0->unk18.h;
    count = cursor[0];
    arg0->unk28 = cursor + 1;

    quad = (EffectEmitGouraudTexQuad *)arg0->unk28;
    for (i = 0; i < count; i++, quad++) {
        gte_ldv3(&verts[quad->idx0], &verts[quad->idx1], &verts[quad->idx2]);
        gte_rtpt();
        setlen(prim, 14);
        colour = quad->colour0;
        arg0->unk5C[1].word = colour;
        if (arg0->unk20 & EFFECT_EMIT_G_SEMITRANS) {
            arg0->unk5C[1].word = colour | EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk20 & EFFECT_EMIT_G_OPAQUE) {
            arg0->unk5C[1].word &= ~EFFECT_PRIM_CODE(2);
        }
        prim->unk10.word = quad->uv0;
        prim->unk1C.word = quad->uv1;
        uv = quad->uv23;
        prim->unk28.word = uv;
        prim->unk34.word = uv >> 16;
        arg0->unk5C[2].word = quad->colour1;
        arg0->unk5C[3].word = quad->colour2;
        arg0->unk5C[4].word = quad->colour3;
        gte_stflg(&arg0->unk38);
        if (!(arg0->unk38 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            if (arg0->unk80 != 0) {
                arg0->unk70 = prim->unk10.byte[0] + arg0->unk80;
                arg0->unk74 = prim->unk1C.byte[0] + arg0->unk80;
                arg0->unk78 = prim->unk28.byte[0] + arg0->unk80;
                arg0->unk7C = prim->unk34.byte[0] + arg0->unk80;
                if (arg0->unk70 >= 256 || arg0->unk74 >= 256 || arg0->unk78 >= 256 || arg0->unk7C >= 256) {
                    arg0->unk70 -= width;
                    arg0->unk74 -= width;
                    arg0->unk78 -= width;
                    arg0->unk7C -= width;
                } else if (arg0->unk70 < 0 || arg0->unk74 < 0 || arg0->unk78 < 0 || arg0->unk7C < 0) {
                    arg0->unk70 += width;
                    arg0->unk74 += width;
                    arg0->unk78 += width;
                    arg0->unk7C += width;
                }
                prim->unk10.byte[0] = arg0->unk70;
                prim->unk1C.byte[0] = arg0->unk74;
                prim->unk28.byte[0] = arg0->unk78;
                prim->unk34.byte[0] = arg0->unk7C;
            }
            if (arg0->unk84 != 0) {
                arg0->unk70 = prim->unk10.byte[1] + arg0->unk84;
                arg0->unk74 = prim->unk1C.byte[1] + arg0->unk84;
                arg0->unk78 = prim->unk28.byte[1] + arg0->unk84;
                arg0->unk7C = prim->unk34.byte[1] + arg0->unk84;
                if (arg0->unk70 >= 256 || arg0->unk74 >= 256 || arg0->unk78 >= 256 || arg0->unk7C >= 256) {
                    arg0->unk70 -= height;
                    arg0->unk74 -= height;
                    arg0->unk78 -= height;
                    arg0->unk7C -= height;
                } else if (arg0->unk70 < 0 || arg0->unk74 < 0 || arg0->unk78 < 0 || arg0->unk7C < 0) {
                    arg0->unk70 += height;
                    arg0->unk74 += height;
                    arg0->unk78 += height;
                    arg0->unk7C += height;
                }
                prim->unk10.byte[1] = arg0->unk70;
                prim->unk1C.byte[1] = arg0->unk74;
                prim->unk28.byte[1] = arg0->unk78;
                prim->unk34.byte[1] = arg0->unk7C;
            }
            reject = 0;
            gte_stopz(&arg0->unk2C);
            if (arg0->unk2C != 0 && (arg0->unk2C >= 0 || (arg0->unk20 & EFFECT_EMIT_G_TWO_SIDED))) {
                gte_stsxy3(&prim->unkC, &prim->unk18, &prim->unk24);
                gte_ldv0(&verts[quad->idx3]);
                gte_rtps();
                if (prim->unkC >= EFFECT_EMIT_CLIP_X) {
                    reject = EFFECT_CLIP_X0;
                }
                if (prim->unk18 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X1;
                }
                if (prim->unk24 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X2;
                }
                if (prim->unkE >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y0;
                }
                if (prim->unk1A >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y1;
                }
                if (prim->unk26 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y2;
                }
                gte_stsxy(&prim->unk30);
                gte_avsz4();
                if (prim->unk30 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X3;
                }
                if (prim->unk32 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y3;
                }
                if ((reject & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X &&
                    (reject & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                    gte_stotz(&arg0->unk34);
                    arg0->unk5C[0].word = arg0->unk24;
                    arg0->unk5C[1].cv.r = arg0->unk5C[1].cv.r * arg0->unk5C[0].cv.r >> 7;
                    arg0->unk5C[1].cv.g = arg0->unk5C[1].cv.g * arg0->unk5C[0].cv.g >> 7;
                    arg0->unk5C[1].cv.b = arg0->unk5C[1].cv.b * arg0->unk5C[0].cv.b >> 7;
                    arg0->unk5C[2].cv.r = arg0->unk5C[2].cv.r * arg0->unk5C[0].cv.r >> 7;
                    arg0->unk5C[2].cv.g = arg0->unk5C[2].cv.g * arg0->unk5C[0].cv.g >> 7;
                    arg0->unk5C[2].cv.b = arg0->unk5C[2].cv.b * arg0->unk5C[0].cv.b >> 7;
                    arg0->unk5C[3].cv.r = arg0->unk5C[3].cv.r * arg0->unk5C[0].cv.r >> 7;
                    arg0->unk5C[3].cv.g = arg0->unk5C[3].cv.g * arg0->unk5C[0].cv.g >> 7;
                    arg0->unk5C[3].cv.b = arg0->unk5C[3].cv.b * arg0->unk5C[0].cv.b >> 7;
                    arg0->unk5C[4].cv.r = arg0->unk5C[4].cv.r * arg0->unk5C[0].cv.r >> 7;
                    arg0->unk5C[4].cv.g = arg0->unk5C[4].cv.g * arg0->unk5C[0].cv.g >> 7;
                    arg0->unk5C[4].cv.b = arg0->unk5C[4].cv.b * arg0->unk5C[0].cv.b >> 7;
                    if (arg0->unk20 & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&arg0->unk5C[2], &arg0->unk5C[3], &arg0->unk5C[4]);
                        gte_lddp(arg0->unkC);
                        gte_dpct();
                        gte_strgb3(&prim->unk14, &prim->unk20, &prim->unk2C);
                        gte_ldrgb(&arg0->unk5C[1]);
                        gte_dpcs();
                        gte_strgb(&prim->unk8);
                    } else {
                        prim->unk8 = arg0->unk5C[1].word;
                        prim->unk14 = arg0->unk5C[2].word;
                        prim->unk20 = arg0->unk5C[3].word;
                        prim->unk2C = arg0->unk5C[4].word;
                    }
                    prim->unk4 = arg0->unk88;
                    prim->unk38 = arg0->unk8C;
                    addPrim(&arg1[arg0->unk34 >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk28 = (s32 *)quad;
    return (func_801B1C70_prim *)prim;
}

static func_801B1C70_prim *func_801B1C70(func_801B1C70_arg0 *arg0, u32 *arg1, s32 arg2, func_801B1C70_prim *arg3) {
    RECT rect;

    arg0->unk4 = arg0->unk0 + 2;
    arg0->unk28 = (s32 *)((u8 *)arg0->unk0 + arg0->unk0[0]);
    rect.x = rect.y = 0;
    rect.w = rect.h = 0;
    arg0->unk88 = _get_tw(&arg0->unk18);
    arg0->unk8C = _get_tw(&rect);
    arg0->unk80 = arg0->unk10 % arg0->unk18.w;
    arg0->unk84 = arg0->unk14 % arg0->unk18.h;
    gte_SetFarColor(arg0->unk8.cv.r, arg0->unk8.cv.g, arg0->unk8.cv.b);
    arg0->unk28 += 2;
    if (*arg0->unk28 != 0) {
        arg3 = func_801B02B0(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk28++;
    }
    if (*arg0->unk28 != 0) {
        arg3 = func_801B07BC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk28++;
    }
    arg0->unk28 += 2;
    if (*arg0->unk28 != 0) {
        arg3 = func_801B0DC0(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk28++;
    }
    if (*arg0->unk28 != 0) {
        arg3 = func_801B1450(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk28++;
    }
    return arg3;
}

static void func_801B1F08(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2) {
    arg2->vx = arg0->vy * arg1->vz - arg1->vy * arg0->vz;
    arg2->vy = arg1->vx * arg0->vz - arg0->vx * arg1->vz;
    arg2->vz = arg0->vx * arg1->vy - arg1->vx * arg0->vy;
}

static void func_801B1F9C(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
    SVECTOR edge1;
    SVECTOR edge2;

    edge1.vx = arg1->vx - arg0->vx;
    edge1.vy = arg1->vy - arg0->vy;
    edge1.vz = arg1->vz - arg0->vz;
    edge2.vx = arg2->vx - arg0->vx;
    edge2.vy = arg2->vy - arg0->vy;
    edge2.vz = arg2->vz - arg0->vz;
    func_801B1F08(&edge1, &edge2, arg3);
    VectorNormalSS(arg3, arg3);
    arg3->pad = -((arg3->vx * arg0->vx + arg3->vy * arg0->vy + arg3->vz * arg0->vz) >> 12);
}

static void func_801B20A0(SVECTOR *arg0, SVECTOR *arg1) {
    arg1->pad = -((arg1->vx * arg0->vx + arg1->vy * arg0->vy + arg1->vz * arg0->vz) >> 12);
}

static void func_801B20F4(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
    s32 dx; // dx and dy also hold the u and v differences, which the match needs
    s32 dy;
    s32 dz;
    s32 value; // the divisor, then arg0's u and v: the match needs one variable for all of them
    s32 t;

    dx = arg1->vx - arg0->vx;
    dy = arg1->vy - arg0->vy;
    dz = arg1->vz - arg0->vz;
    value = (arg2->vx * dx + arg2->vy * dy + arg2->vz * dz) >> 12;
    if (value == 0) {
        value = 1;
    }
    t = -(arg2->vx * arg0->vx + arg2->vy * arg0->vy + arg2->vz * arg0->vz + (arg2->pad << 12)) / value;
    arg3->vx = arg0->vx + (t * dx >> 12);
    arg3->vy = arg0->vy + (t * dy >> 12);
    arg3->vz = arg0->vz + (t * dz >> 12);

    // The pads of arg0, arg1 and arg3 hold u in the low byte and v in the high byte.
    value = arg0->pad & 0xFF;
    dx = (arg1->pad & 0xFF) - value;
    arg3->pad = value + (t * dx >> 12);
    value = arg0->pad & 0xFF00;
    dy = (arg1->pad & 0xFF00) - value;
    arg3->pad |= (value + (t * dy >> 12)) & 0xFF00;
}

static void func_801B22A0(func_801B3BDC_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3, SVECTOR *arg4) {
    POLY_FT4 *prim = (POLY_FT4 *)arg0->unk44; // the packet buffer holds both POLY_FT3 and POLY_FT4

    gte_ldv3(arg1, arg2, arg3);
    gte_rtpt();
    setlen(prim, 9);
    // The colour and code, and each corner's u, v and CLUT or texture page, are copied as one word.
    *(u32 *)&prim->r0 = arg0->unk30 | EFFECT_PRIM_CODE(0x2C);
    *(u32 *)&prim->u0 = arg0->unk34;
    *(u32 *)&prim->u1 = arg0->unk38;
    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
    gte_ldv0(arg4);
    gte_rtps();
    // The pad of each vector holds the corner's u and v.
    *(u16 *)&prim->u0 = arg1->pad;
    *(u16 *)&prim->u1 = arg2->pad;
    *(u16 *)&prim->u2 = arg3->pad;
    *(u16 *)&prim->u3 = arg4->pad;
    gte_stsxy(&prim->x3);
    gte_avsz4();
    gte_stotz(&arg0->unk50);
    addPrim(&arg0->unk3C[arg0->unk50 >> arg0->unk40], prim);
    prim++;
    arg0->unk44 = (POLY_FT3 *)prim;
}

static void func_801B23E0(func_801B3BDC_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
    POLY_FT3 *prim = arg0->unk44;

    gte_ldv3(arg1, arg2, arg3);
    gte_rtpt();
    setlen(prim, 7);
    // The colour and code, and each corner's u, v and CLUT or texture page, are copied as one word.
    *(u32 *)&prim->r0 = arg0->unk30 | EFFECT_PRIM_CODE(0x24);
    *(u32 *)&prim->u0 = arg0->unk34;
    *(u32 *)&prim->u1 = arg0->unk38;
    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
    gte_avsz3();
    // The pad of each vector holds the corner's u and v.
    *(u16 *)&prim->u0 = arg1->pad;
    *(u16 *)&prim->u1 = arg2->pad;
    *(u16 *)&prim->u2 = arg3->pad;
    gte_stotz(&arg0->unk50);
    addPrim(&arg0->unk3C[arg0->unk50 >> arg0->unk40], prim);
    arg0->unk44 = prim + 1;
}

static void func_801B24F4(func_801B3BDC_arg0 *arg0) {
    POLY_FT3 *prim = arg0->unk44;

    setlen(prim, 7);
    // The colour and code, and each corner's u, v and CLUT or texture page, are copied as one word.
    *(u32 *)&prim->r0 = arg0->unk30 | EFFECT_PRIM_CODE(0x24);
    *(u32 *)&prim->u0 = arg0->unk34;
    *(u32 *)&prim->u1 = arg0->unk38;
    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
    gte_avsz3();
    // The pad of each vector holds the corner's u and v.
    *(u16 *)&prim->u0 = arg0->unk58[0].unk0.pad;
    *(u16 *)&prim->u1 = arg0->unk58[1].unk0.pad;
    *(u16 *)&prim->u2 = arg0->unk58[2].unk0.pad;
    gte_stotz(&arg0->unk50);
    addPrim(&arg0->unk3C[arg0->unk50 >> arg0->unk40], prim);
    arg0->unk44 = prim + 1;
}

static void func_801B25E4(func_801B3BDC_arg0 *arg0) {
    s32 base;

    if (arg0->unk58[3].unk8 != 0) {
        func_801B20F4(&arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unkB8, &arg0->unk58[3].unk0);
    }
    if (arg0->unk58[4].unk8 != 0) {
        func_801B20F4(&arg0->unk58[1].unk0, &arg0->unk58[2].unk0, &arg0->unkB8, &arg0->unk58[4].unk0);
    }
    if (arg0->unk58[5].unk8 != 0) {
        func_801B20F4(&arg0->unk58[2].unk0, &arg0->unk58[0].unk0, &arg0->unkB8, &arg0->unk58[5].unk0);
    }
    base = arg0->unk2C * 8;
    switch (arg0->unk2C) {
    case 1:
    case 2:
    case 4:
        if (arg0->unkC8.ptrs[base + 3]->unkC > 0) {
            func_801B23E0(arg0, &arg0->unkC8.ptrs[base]->unk0, &arg0->unkC8.ptrs[base + 1]->unk0, &arg0->unkC8.ptrs[base + 2]->unk0);
        } else {
            func_801B23E0(arg0, &arg0->unkC8.ptrs[base + 4]->unk0, &arg0->unkC8.ptrs[base + 5]->unk0, &arg0->unkC8.ptrs[base + 6]->unk0);
        }
        break;
    case 3:
    case 5:
    case 6:
        if (arg0->unkC8.ptrs[base + 3]->unkC > 0) {
            func_801B23E0(arg0, &arg0->unkC8.ptrs[base]->unk0, &arg0->unkC8.ptrs[base + 1]->unk0, &arg0->unkC8.ptrs[base + 2]->unk0);
        } else {
            func_801B22A0(arg0, &arg0->unkC8.ptrs[base + 4]->unk0, &arg0->unkC8.ptrs[base + 5]->unk0, &arg0->unkC8.ptrs[base + 6]->unk0, &arg0->unkC8.ptrs[base + 7]->unk0);
        }
        break;
    }
}

static void func_801B2730(func_801B3BDC_arg0 *arg0) {
    EffectEmitTexTri *rec;
    s32 *data;
    s32 count;
    s32 i;

    data = arg0->unk28;
    count = *data;
    arg0->unk28 = data + 1;
    // after the count, the list at unk28 holds EffectEmitTexTri records
    rec = (EffectEmitTexTri *)(data + 1);
    for (i = 0; i < count; i++, rec++) {
        // each index counts words, and an SVECTOR starts there
        arg0->unk58[0].unk0 = *(SVECTOR *)&arg0->unk20[rec->idx0];
        arg0->unk58[1].unk0 = *(SVECTOR *)&arg0->unk20[rec->idx1];
        arg0->unk58[2].unk0 = *(SVECTOR *)&arg0->unk20[(u16)rec->idx2uv2];
        gte_ldv3(&arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
        gte_rtpt();
        arg0->unk30 = rec->colour & (EFFECT_PRIM_CODE(0x02) | EFFECT_PRIM_RGB);
        arg0->unk34 = rec->uv0;
        arg0->unk38 = rec->uv1;
        arg0->unk58[0].unk0.pad = arg0->unk34;
        arg0->unk58[1].unk0.pad = arg0->unk38;
        arg0->unk58[2].unk0.pad = rec->idx2uv2 >> 16;
        gte_stflg(&arg0->unk54);
        if (!(arg0->unk54 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_mvmva(1, 1, 0, 1, 0);
            arg0->unk58[3].unk8 = 0;
            gte_func_801A00DC(&arg0->unk58[3].unkC);
            gte_mvmva(1, 1, 1, 1, 0);
            arg0->unk58[4].unk8 = 0;
            gte_func_801A00DC(&arg0->unk58[4].unkC);
            gte_mvmva(1, 1, 2, 1, 0);
            arg0->unk58[5].unk8 = 0;
            gte_func_801A00DC(&arg0->unk58[5].unkC);
            if (arg0->unk58[3].unkC != 0 && (arg0->unk58[3].unkC ^ arg0->unk58[4].unkC) < 0) {
                arg0->unk58[3].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_1;
            }
            if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
                arg0->unk58[4].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_2;
            }
            if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
                arg0->unk58[5].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_4;
            }
            arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
            if (arg0->unk2C != 0) {
                func_801B25E4(arg0);
            } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
                func_801B23E0(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
            }
        }
    }
    arg0->unk28 = (s32 *)rec;
}

static void func_801B29F0(func_801B3BDC_arg0 *arg0) {
    EffectEmitTexQuad *rec;
    s32 *data;
    s32 count;
    s32 i;
    u32 uv23;

    data = arg0->unk28;
    count = *data;
    arg0->unk28 = data + 1;
    // after the count, the list at unk28 holds EffectEmitTexQuad records
    rec = (EffectEmitTexQuad *)(data + 1);
    for (i = 0; i < count; i++, rec++) {
        // each index counts words, and an SVECTOR starts there
        arg0->unk58[0].unk0 = *(SVECTOR *)&arg0->unk20[rec->idx0];
        arg0->unk58[1].unk0 = *(SVECTOR *)&arg0->unk20[rec->idx1];
        arg0->unk58[2].unk0 = *(SVECTOR *)&arg0->unk20[rec->idx2];
        gte_ldv3(&arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
        gte_rtpt();
        arg0->unk30 = rec->colour & (EFFECT_PRIM_CODE(0x02) | EFFECT_PRIM_RGB);
        arg0->unk34 = rec->uv0;
        arg0->unk38 = rec->uv1;
        arg0->unk58[0].unk0.pad = arg0->unk34;
        arg0->unk58[1].unk0.pad = arg0->unk38;
        uv23 = rec->uv23;
        arg0->unk58[2].unk0.pad = uv23;
        gte_stflg(&arg0->unk54);
        if (!(arg0->unk54 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_mvmva(1, 1, 0, 1, 0);
            arg0->unk58[3].unk8 = 0;
            gte_func_801A00DC(&arg0->unk58[3].unkC);
            gte_mvmva(1, 1, 1, 1, 0);
            arg0->unk58[4].unk8 = 0;
            gte_func_801A00DC(&arg0->unk58[4].unkC);
            gte_mvmva(1, 1, 2, 1, 0);
            arg0->unk58[5].unk8 = 0;
            gte_func_801A00DC(&arg0->unk58[5].unkC);
            if (arg0->unk58[3].unkC != 0 && (arg0->unk58[3].unkC ^ arg0->unk58[4].unkC) < 0) {
                arg0->unk58[3].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_1;
            }
            if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
                arg0->unk58[4].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_2;
            }
            if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
                arg0->unk58[5].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_4;
            }
            arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
            if (arg0->unk2C != 0) {
                func_801B25E4(arg0);
            } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
                func_801B23E0(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
            }
            arg0->unk58[0].unk0 = *(SVECTOR *)&arg0->unk20[rec->idx3];
            arg0->unk58[1].unk0 = *(SVECTOR *)&arg0->unk20[rec->idx1];
            arg0->unk58[2].unk0 = *(SVECTOR *)&arg0->unk20[rec->idx2];
            gte_ldv3(&arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
            gte_rtpt();
            arg0->unk58[0].unk0.pad = uv23 >> 16;
            arg0->unk58[1].unk0.pad = arg0->unk38;
            arg0->unk58[2].unk0.pad = uv23;
            gte_stflg(&arg0->unk54);
            gte_mvmva(1, 1, 0, 1, 0);
            arg0->unk58[3].unk8 = 0;
            gte_func_801A00DC(&arg0->unk58[3].unkC);
            gte_mvmva(1, 1, 1, 1, 0);
            arg0->unk58[4].unk8 = 0;
            gte_func_801A00DC(&arg0->unk58[4].unkC);
            gte_mvmva(1, 1, 2, 1, 0);
            arg0->unk58[5].unk8 = 0;
            gte_func_801A00DC(&arg0->unk58[5].unkC);
            if (arg0->unk58[3].unkC != 0 && (arg0->unk58[3].unkC ^ arg0->unk58[4].unkC) < 0) {
                arg0->unk58[3].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_1;
            }
            if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
                arg0->unk58[4].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_2;
            }
            if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
                arg0->unk58[5].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_4;
            }
            arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
            if (arg0->unk2C != 0) {
                func_801B25E4(arg0);
            } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
                func_801B23E0(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
            }
        }
    }
    arg0->unk28 = (s32 *)rec;
}

static POLY_FT3 *func_801B2EB8(func_801B3BDC_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3) {
    func_801B3BDC_arg0_unk58 *base;
    s32 i;

    if (!(arg0->unk24 & FUNC_801B3BDC_ARG0_UNK24_FLAG_2000)) {
        arg0->unk20 = arg0->unk1C + 2;
    }
    arg0->unk28 = (s32 *)((u8 *)arg0->unk1C + arg0->unk1C[0]); // unk1C[0] is an offset in bytes
    gte_func_801A0774(&arg0->unkB8);
    base = arg0->unk58;
    for (i = 0; i < D_801F06EC_COUNT; i++) {
        arg0->unkC8.ptrs[i] = &base[D_801F06EC[i]];
    }
    arg0->unk3C = arg1;
    arg0->unk40 = arg2;
    arg0->unk44 = arg3;
    arg0->unk28 += 2;
    if (*arg0->unk28 != 0) {
        func_801B2730(arg0);
    } else {
        arg0->unk28++;
    }
    if (*arg0->unk28 != 0) {
        func_801B29F0(arg0);
    } else {
        arg0->unk28++;
    }
    return arg0->unk44;
}

POLY_FT3 *func_801B2FD8(func_801B3BDC_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3) {
    EffectMeshTri *tri = arg0->unk0;
    EffectMeshQuad *quad;
    SVECTOR *verts = arg0->unk4;
    s32 uv23;
    s32 i;

    // The colour, and each pair of u, v and CLUT or texture page, are copied as one word.
    arg0->unk30 = *(u32 *)&arg0->unk10;
    arg0->unk3C = arg1;
    arg0->unk40 = arg2;
    arg0->unk44 = arg3;
    for (i = 0; i < arg0->unk8; i++, tri++) {
        arg0->unk58[0].unk0 = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk58[1].unk0 = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk58[2].unk0 = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
        gte_ldv3(&arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
        gte_rtpt();
        arg0->unk34 = tri->uv0;
        arg0->unk38 = *(u32 *)&tri->uv1;
        arg0->unk58[0].unk0.pad = arg0->unk34;
        arg0->unk58[1].unk0.pad = arg0->unk38;
        // Read through the word at idx2: the match needs it, or gcc bases the record pointer on uv2.
        arg0->unk58[2].unk0.pad = *(u32 *)&tri->idx2 >> 16;
        gte_stflg(&arg0->unk54);
        if (arg0->unk54 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        gte_nclip();
        gte_stopz(&arg0->unk48);
        if (arg0->unk48 <= 0) {
            continue;
        }
        gte_mvmva(1, 1, 0, 1, 0);
        arg0->unk58[3].unk8 = 0;
        gte_func_801A00DC(&arg0->unk58[3].unkC);
        gte_mvmva(1, 1, 1, 1, 0);
        arg0->unk58[4].unk8 = 0;
        gte_func_801A00DC(&arg0->unk58[4].unkC);
        gte_mvmva(1, 1, 2, 1, 0);
        arg0->unk58[5].unk8 = 0;
        gte_func_801A00DC(&arg0->unk58[5].unkC);
        if (arg0->unk58[3].unkC != 0 && (arg0->unk58[3].unkC ^ arg0->unk58[4].unkC) < 0) {
            arg0->unk58[3].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_1;
        }
        if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
            arg0->unk58[4].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_2;
        }
        if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
            arg0->unk58[5].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_4;
        }
        arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
        if (arg0->unk2C != 0) {
            func_801B25E4(arg0);
        } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
            func_801B23E0(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
        }
    }
    quad = (EffectMeshQuad *)tri;
    for (i = 0; i < arg0->unkA; i++, quad++) {
        arg0->unk58[0].unk0 = verts[quad->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk58[1].unk0 = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk58[2].unk0 = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
        gte_ldv3(&arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
        gte_rtpt();
        arg0->unk34 = quad->uv0;
        arg0->unk38 = *(u32 *)&quad->uv1;
        arg0->unk58[0].unk0.pad = arg0->unk34;
        arg0->unk58[1].unk0.pad = arg0->unk38;
        uv23 = *(s32 *)&quad->uv2;
        arg0->unk58[2].unk0.pad = uv23;
        gte_stflg(&arg0->unk54);
        if (arg0->unk54 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        gte_nclip();
        gte_stopz(&arg0->unk48);
        if (arg0->unk48 <= 0) {
            continue;
        }
        gte_mvmva(1, 1, 0, 1, 0);
        arg0->unk58[3].unk8 = 0;
        gte_func_801A00DC(&arg0->unk58[3].unkC);
        gte_mvmva(1, 1, 1, 1, 0);
        arg0->unk58[4].unk8 = 0;
        gte_func_801A00DC(&arg0->unk58[4].unkC);
        gte_mvmva(1, 1, 2, 1, 0);
        arg0->unk58[5].unk8 = 0;
        gte_func_801A00DC(&arg0->unk58[5].unkC);
        if (arg0->unk58[3].unkC != 0 && (arg0->unk58[3].unkC ^ arg0->unk58[4].unkC) < 0) {
            arg0->unk58[3].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_1;
        }
        if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
            arg0->unk58[4].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_2;
        }
        if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
            arg0->unk58[5].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_4;
        }
        arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
        if (arg0->unk2C != 0) {
            func_801B25E4(arg0);
        } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
            func_801B23E0(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
        }
        arg0->unk58[0].unk0 = verts[quad->idx3 & EFFECT_MESH_INDEX_MASK];
        arg0->unk58[1].unk0 = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk58[2].unk0 = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
        gte_ldv3(&arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
        gte_rtpt();
        arg0->unk58[0].unk0.pad = uv23 >> 16;
        arg0->unk58[1].unk0.pad = arg0->unk38;
        arg0->unk58[2].unk0.pad = uv23;
        gte_stflg(&arg0->unk54);
        gte_mvmva(1, 1, 0, 1, 0);
        arg0->unk58[3].unk8 = 0;
        gte_func_801A00DC(&arg0->unk58[3].unkC);
        gte_mvmva(1, 1, 1, 1, 0);
        arg0->unk58[4].unk8 = 0;
        gte_func_801A00DC(&arg0->unk58[4].unkC);
        gte_mvmva(1, 1, 2, 1, 0);
        arg0->unk58[5].unk8 = 0;
        gte_func_801A00DC(&arg0->unk58[5].unkC);
        if (arg0->unk58[3].unkC != 0 && (arg0->unk58[3].unkC ^ arg0->unk58[4].unkC) < 0) {
            arg0->unk58[3].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_1;
        }
        if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
            arg0->unk58[4].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_2;
        }
        if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
            arg0->unk58[5].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_4;
        }
        arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
        if (arg0->unk2C != 0) {
            func_801B25E4(arg0);
        } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
            func_801B23E0(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
        }
    }
    return arg0->unk44;
}

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B3770);

static void func_801B3A2C(func_801B3BDC_arg0 *arg0, BattleEffectSlot *arg1) {
    struct EffectAttachment *attach = &arg1->unk060;
    MATRIX *mtx = &arg0->unkC8.mtx;

    if (!(arg1->flags & BATTLE_SLOT_FLAG_UNK20)) {
        D_800FA5F0 = func_800BC060(arg1, D_800FA5E8->unk4064, 16, D_800FA5F0);
    }
    *mtx = arg1->mtx;
    D_801F4028 = &D_800F02C8;
    func_800BD1B4(attach, mtx);
    // D_800F085C is a byte cursor reused here as this pointer type.
    arg0->unk4 = (SVECTOR *)D_800F085C;
    // Written as one word: the match needs the cast, or gcc loads D_800FA5F0 too early.
    *(s32 *)&arg0->unk10 = arg1->unk028.word;
    arg0->unk14 = arg1->unk07C;
    D_800FA5F0 = func_801B3770(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800BC420(attach);
    if (arg1->unk078 != NULL && !(arg1->flags & BATTLE_SLOT_FLAG_UNK200)) {
        attach = arg1->unk078;
        arg0->unk14 = -1;
        // A bug in the original: func_801B3770 has already overwritten this matrix with pointers.
        CompMatrix(mtx, &((func_801B3A2C_unk078 *)arg1->unk078)->unk24, mtx);
        func_800BD1B4(attach, mtx);
        D_800FA5F0 = func_801B3770(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
        func_800BC420(attach);
    }
}

static void func_801B3BDC(func_801B3BDC_arg0 *arg0, BattleEffectSlot *arg1, MATRIX *arg2) {
    struct EffectAttachment *attach = &arg1->unk060;

    func_800BD1B4(attach, &arg1->mtx);
    // Written as one word: the match needs the cast, or gcc loads D_800FA5F0 too early.
    *(s32 *)&arg0->unk10 = arg1->unk028.word;
    arg0->unk18 = 0;
    D_801F4028 = arg2;
    arg0->unk14 = arg1->unk07C;
    D_800FA5F0 = func_801B3770(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800BC420(attach);
}

static s32 func_801B3C80(s16 **arg0) {
    s32 value;

    value = *(*arg0)++;
    if (value < 0) {
        value = D_801F402E[-value];
    }
    return value;
}

void func_801B3CB4(s16 **arg0, SVECTOR *arg1) {
    arg1->vx = *(*arg0)++ * D_801F4134;
    arg1->vy = *(*arg0)++;
    arg1->vz = *(*arg0)++;
}

s32 func_801B3D04(s32 arg0, s32 arg1) {
    s32 start;
    s32 count;
    s32 i;

    start = arg0;
    if (arg1 > 0) {
        count = arg1 >> 8;
        for (i = 0; i < count; i++) {
            arg0 = rsin(arg0 / 4);
        }
    } else if (arg1 < 0) {
        arg1 = -arg1;
        count = arg1 >> 8;
        arg0 = ONE - arg0;
        for (i = 0; i < count; i++) {
            arg0 = rsin(arg0 / 4);
        }
        arg0 = ONE - arg0;
    } else {
        return arg0;
    }
    count = (arg1 & 0xFF) + 1;
    arg0 *= count;
    return (arg0 + start * (256 - count)) >> 8;
}

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B3DFC);

void func_801B4CDC(s16 *arg0, MATRIX *arg1, BattleEffectSlot *arg2) {
    func_801B3DFC_arg0 *task;

    task = func_800B2A84(&D_801F1770, func_801B3DFC);
    task->unkC = 0;
    task->unkE = 0;
    task->unk14 = arg0;
    task->unk18 = arg1;
    task->unk1C = arg2;
    D_801F4134 = 1;
}

static void func_801B4D4C(s32 (*arg0)(D_801F1770_Node *)) {
    D_801F1770_Node *task;

    task = func_800B2A84(&D_801F1770, arg0);
    task->unkC = 0;
    task->unkE = 0;
}

void func_801B4D78(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 1;
    }
}

void func_801B4DA8(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 0;
    }
}

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B4DDC);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B4EAC);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B4F98);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B4FDC);

static void func_801B5020(s32 arg0, float *arg1, float *arg2, float *arg3) {
    float *widths;
    float *slopes;
    float ratio;
    s32 i;

    widths = func_800B3698(FUNC_801A69D8_POINTS * sizeof(float));
    slopes = &widths[arg0];
    arg3[0] = arg3[arg0 - 1] = 0;
    for (i = 0; i < arg0 - 1; i++) {
        widths[i] = arg1[i + 1] - arg1[i];
        slopes[i + 1] = (arg2[i + 1] - arg2[i]) / widths[i];
    }
    arg3[1] = slopes[2] - slopes[1] - widths[0] * arg3[0];
    slopes[1] = 2 * (arg1[2] - arg1[0]);
    for (i = 1; i < arg0 - 2; i++) {
        ratio = widths[i] / slopes[i];
        arg3[i + 1] = slopes[i + 2] - slopes[i + 1] - arg3[i] * ratio;
        slopes[i + 1] = 2 * (arg1[i + 2] - arg1[i]) - widths[i] * ratio;
    }
    arg3[arg0 - 2] -= widths[arg0 - 2] * arg3[arg0 - 1];
    for (i = arg0 - 2; i > 0; i--) {
        arg3[i] = (arg3[i] - widths[i] * arg3[i + 1]) / slopes[i];
    }
    func_800B36B8(FUNC_801A69D8_POINTS * sizeof(float));
}

static void func_801B5308(float *arg0, float *arg1, float *arg2, s16 arg3, s16 arg4, float *arg5) {
    float from;
    float to;
    float b;
    float c;
    s32 last;

    to = arg1[arg3 + 1];
    arg4--;
    last = arg4;
    arg5[last] = to;
    from = arg1[arg3];
    *arg5++ = from;
    if (last < 2) {
        return;
    }
    c = arg0[arg3 + 1] - arg0[arg3];
    c = c * c;
    b = 2 * arg1[arg3] + arg1[arg3 + 1] - c * (2 * arg2[arg3] + arg2[arg3 + 1]);
    c = arg1[arg3] + 2 * arg1[arg3 + 1] - c * (arg2[arg3] + 2 * arg2[arg3 + 1]);
    to = (to + b - c - from) / last / last / last;
    c = (c - 2 * b + from * 3) / last / last;
    b = (b - from * 3) / last;
    b = b - (c - to);
    to = to * 6;
    c = c + (c - to);
    while (arg4 > 0) {
        c += to;
        b += c;
        from += b;
        *arg5++ = from;
        arg4--;
    }
}

static void func_801B5608(s32 arg0, SVECTOR *arg1, s32 arg2, SVECTOR *arg3) {
    func_801B5608_work *work;
    s32 last;
    s32 i;

    work = func_800B3698(sizeof(func_801B5608_work));
    last = arg0 - 1;
    for (i = 0; i < arg0; i++) {
        work->unk0[i] = i;
        work->unk44[i] = arg1[i].vx;
    }
    func_801B5020(arg0, work->unk0, work->unk44, work->unk88);
    for (i = 0; i < last; i++) {
        func_801B5308(work->unk0, work->unk44, work->unk88, i, arg2 / last + 1, &work->unkCC[arg2 / last * i]);
    }
    for (i = 0; i < arg2; i++) {
        arg3[i].vx = work->unkCC[i];
    }
    for (i = 0; i < arg0; i++) {
        work->unk44[i] = arg1[i].vy;
    }
    func_801B5020(arg0, work->unk0, work->unk44, work->unk88);
    for (i = 0; i < last; i++) {
        func_801B5308(work->unk0, work->unk44, work->unk88, i, arg2 / last + 1, &work->unkCC[arg2 / last * i]);
    }
    for (i = 0; i < arg2; i++) {
        arg3[i].vy = work->unkCC[i];
    }
    for (i = 0; i < arg0; i++) {
        work->unk44[i] = arg1[i].vz;
    }
    func_801B5020(arg0, work->unk0, work->unk44, work->unk88);
    for (i = 0; i < last; i++) {
        func_801B5308(work->unk0, work->unk44, work->unk88, i, arg2 / last + 1, &work->unkCC[arg2 / last * i]);
    }
    for (i = 0; i < arg2; i++) {
        arg3[i].vz = work->unkCC[i];
    }
    func_800B36B8(sizeof(func_801B5608_work));
}

static void func_801B5998(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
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

static void func_801B5A50(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    MATRIX mtx;

    if (arg0->unk078 != NULL) {
        func_801B5998(arg0->unk078, arg1, arg2, arg3);
        CompMatrix(&arg0->mtx, &((func_801B5A50_unk078 *)arg0->unk078)->unk24, &mtx);
        ApplyMatrixLV(&mtx, arg2, arg2);
        VectorNormal(arg2, arg2);
        ApplyMatrixSV(&mtx, arg3, arg3);
        arg3->vx += mtx.t[0];
        arg3->vy += mtx.t[1];
        arg3->vz += mtx.t[2];
    }
}

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B5B1C);

static void func_801B6188(void) {
    D_801F1770_Node *task;
    s32 i;

    task = func_800B2A84(&D_801F1770, func_801B5B1C);
    task->unkC = 0;
    for (i = 0; i < D_801F1840_COUNT; i++) {
        D_801F1840[i].unk0 = 0;
    }
}

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B61D8);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B62B8);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B647C);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B6554);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B6918);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B6E68);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B74C8);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B75BC);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B7AB8);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B7AF8);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B7C3C);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B7CA4);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B80CC);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B8134);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B8684);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B86EC);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B88D8);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B8A7C);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B8F18);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B9514);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B9718);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B9918);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B9DC4);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B9F40);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BA560);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BA6D8);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BA7C8);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BA8AC);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BAA94);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BABD8);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BAD78);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BAE1C);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BB278);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BB2E0);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BB570);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BB5E4);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BB77C);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BBC0C);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BC168);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BC2E0);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BC6F4);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BCAD8);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BCFFC);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BD194);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BD258);

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BD688);

static s32 func_801BD7D8(D_801F1770_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801F1780, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801BD830);

static s32 func_801BE158(D_801F1770_Node *arg0) {
    s32 done;

    D_801F1788 = (s32)((arg0->unkC & 1) ? D_801F1784 + 0x8000 : D_801F1784);
    done = (func_800B2B68(&D_801F1770) == 0) * 2;
    arg0->unkC++;
    return done;
}
