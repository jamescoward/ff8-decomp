/**
 * @file effect_194.c
 * @brief Shot - Flame Shot
 */
#include "common.h"
#include "effect/effect_194.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object14.h"
#include "effect/lib/emit_mode.h"
#include "psxsdk/inline_c.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object15.h"

extern func_800B2A84_List D_801E73E8;

extern func_800B2A84_List D_801E57A8;

extern s32 D_801E5760;

extern EffectAnimSet *D_801E5758;

extern u8 D_801A70D8[];

void func_801A5190(void);

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801A1F30_work;

typedef struct {
    /** 0x00 */ SVECTOR unk00;
    /** 0x08 */ MATRIX unk08;
} D_801E7418_Struct;

extern D_801E7418_Struct D_801E7418[];

extern void *D_801E73FC;

extern BattleSpriteAnim D_801E031C;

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
} D_801E65C8_Node; /* 0x24 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801E57A8_Node;

static s32 func_801A53B0(D_801E57A8_Node *arg0);

extern u8 *D_801E73F8;

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ s32 *unk4;
    /** 0x08 */ u8 unk8;
    /** 0x09 */ u8 unk9;
    /** 0x0A */ u8 unkA;
    /** 0x0B */ u8 padB[0xC - 0xB];
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ RECT unk18;
    /** 0x20 */ s32 unk20;
    /** 0x24 */ s32 *unk24;
    /** 0x28 */ s32 unk28;
    /** 0x2C */ u8 pad2C[0x30 - 0x2C];
    /** 0x30 */ s32 unk30;
    /** 0x34 */ s32 unk34;
    /** 0x38 */ u8 pad38[0x5C - 0x38];
    /** 0x5C */ s32 unk5C;
    /** 0x60 */ s32 unk60;
    /** 0x64 */ s32 unk64;
    /** 0x68 */ s32 unk68;
    /** 0x6C */ s32 unk6C;
    /** 0x70 */ s32 unk70;
    /** 0x74 */ u32 unk74;
    /** 0x78 */ u32 unk78;
} func_801A16FC_arg0;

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
} func_801A16FC_prim;

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801A1BE0_unk078;

static void func_801A1B28(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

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
} func_801A054C_packet;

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
} func_801A0B4C_packet;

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
} func_801A1094_packet;

static func_801A16FC_prim *func_801A0044(func_801A16FC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A16FC_prim *arg3);
static func_801A16FC_prim *func_801A054C(func_801A16FC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A16FC_prim *arg3);
static func_801A16FC_prim *func_801A0B4C(func_801A16FC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A16FC_prim *arg3);
static func_801A16FC_prim *func_801A1094(func_801A16FC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A16FC_prim *arg3);

#define D_801E7418_COUNT 100

extern BattleSpriteAnim D_801E03F4;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801D6CE0_Node; /* 0x10 */

#define D_801E9FF8_JOINT_COUNT 4

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ MATRIX unk4[D_801E9FF8_JOINT_COUNT];
} D_801E9FF8_Struct; /* 0x84 */

#define D_801E9FF8_COUNT 5

extern D_801E9FF8_Struct D_801E9FF8[D_801E9FF8_COUNT];

extern MATRIX D_801EA298[D_801E9FF8_JOINT_COUNT];

extern func_800B2A84_List D_801E65C8;

extern u32 D_801E5724[D_801E9FF8_COUNT];

extern func_800B3B54_arg2 D_801A5518;

extern struct EffectMesh D_801E83B8;

#define D_801E7400_FLAG_1 0x1

#define D_801E7400_FLAG_2 0x2

#define D_801E7400_FLAG_4 0x4

extern s32 D_801E7400;

extern s32 D_801EA318;

extern s32 D_801EA31C;

static s32 func_801A280C(D_801E65C8_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801E73F8 = D_801A70D8;
    D_801E5758 = arg0;
    D_801E5760 = arg0->slot;
    func_801A5190();
    return &D_801E57A8;
}

static func_801A16FC_prim *func_801A0044(func_801A16FC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A16FC_prim *arg3) {
    EffectEmitTexTri *tri;
    func_801A16FC_prim *prim;
    s32 *cursor;
    s32 *verts;
    u32 colour;
    s32 width;
    s32 height;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk24;
    verts = arg0->unk4;
    prim = arg3;
    width = arg0->unk18.w;
    height = arg0->unk18.h;
    count = cursor[0];
    arg0->unk24 = cursor + 1;
    // after the count, the list at unk24 holds EffectEmitTexTri records
    tri = (EffectEmitTexTri *)arg0->unk24;
    for (i = 0; i < count; i++, tri++) {
        // The do/while (0) does nothing, but the compiled code only matches the original with it.
        do {
            gte_ldv3(&verts[tri->idx0], &verts[tri->idx1], &verts[(u16)tri->idx2uv2]);
        } while (0);
        gte_rtpt();
        setlen(prim, 9);
        colour = tri->colour;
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
        gte_stflg(&arg0->unk34);
        if (!(arg0->unk34 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            if (arg0->unk6C != 0) {
                arg0->unk5C = prim->unk10.byte[0] + arg0->unk6C;
                arg0->unk60 = prim->unk18.byte[0] + arg0->unk6C;
                arg0->unk64 = prim->unk20.byte[0] + arg0->unk6C;
                if (arg0->unk5C >= 256 || arg0->unk60 >= 256 || arg0->unk64 >= 256) {
                    arg0->unk5C -= width;
                    arg0->unk60 -= width;
                    arg0->unk64 -= width;
                } else if (arg0->unk5C < 0 || arg0->unk60 < 0 || arg0->unk64 < 0) {
                    arg0->unk5C += width;
                    arg0->unk60 += width;
                    arg0->unk64 += width;
                }
                prim->unk10.byte[0] = arg0->unk5C;
                prim->unk18.byte[0] = arg0->unk60;
                prim->unk20.byte[0] = arg0->unk64;
            }
            if (arg0->unk70 != 0) {
                arg0->unk5C = prim->unk10.byte[1] + arg0->unk70;
                arg0->unk60 = prim->unk18.byte[1] + arg0->unk70;
                arg0->unk64 = prim->unk20.byte[1] + arg0->unk70;
                if (arg0->unk5C >= 256 || arg0->unk60 >= 256 || arg0->unk64 >= 256) {
                    arg0->unk5C -= height;
                    arg0->unk60 -= height;
                    arg0->unk64 -= height;
                } else if (arg0->unk5C < 0 || arg0->unk60 < 0 || arg0->unk64 < 0) {
                    arg0->unk5C += height;
                    arg0->unk60 += height;
                    arg0->unk64 += height;
                }
                prim->unk10.byte[1] = arg0->unk5C;
                prim->unk18.byte[1] = arg0->unk60;
                prim->unk20.byte[1] = arg0->unk64;
            }
            reject = 0;
            gte_stopz(&arg0->unk28);
            if (arg0->unk28 != 0 && (arg0->unk28 >= 0 || (arg0->unk20 & EFFECT_EMIT_TWO_SIDED))) {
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
                    gte_stotz(&arg0->unk30);
                    if (arg0->unk20 & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&prim->unk8);
                        gte_lddp(arg0->unkC);
                        gte_dpcs();
                        gte_strgb(&prim->unk8);
                    }
                    prim->unk4 = arg0->unk74;
                    prim->unk24 = arg0->unk78;
                    addPrim(&arg1[arg0->unk30 >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk24 = (s32 *)tri;
    return prim;
}

static func_801A16FC_prim *func_801A054C(func_801A16FC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A16FC_prim *arg3) {
    EffectEmitTexQuad *quad;
    func_801A054C_packet *prim;
    s32 *cursor;
    s32 *verts;
    u32 colour;
    u32 uv;
    s32 width;
    s32 height;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk24;
    verts = arg0->unk4;
    prim = (func_801A054C_packet *)arg3; // the packet buffer holds every kind of packet
    width = arg0->unk18.w;
    height = arg0->unk18.h;
    count = cursor[0];
    arg0->unk24 = cursor + 1;
    // after the count, the list at unk24 holds EffectEmitTexQuad records
    quad = (EffectEmitTexQuad *)arg0->unk24;
    for (i = 0; i < count; i++, quad++) {
        gte_ldv3(&verts[quad->idx0], &verts[quad->idx1], &verts[quad->idx2]);
        gte_rtpt();
        setlen(prim, 11);
        colour = quad->colour;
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
        gte_stflg(&arg0->unk34);
        if (!(arg0->unk34 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            if (arg0->unk6C != 0) {
                arg0->unk5C = prim->unk10.byte[0] + arg0->unk6C;
                arg0->unk60 = prim->unk18.byte[0] + arg0->unk6C;
                arg0->unk64 = prim->unk20.byte[0] + arg0->unk6C;
                arg0->unk68 = prim->unk28.byte[0] + arg0->unk6C;
                if (arg0->unk5C >= 256 || arg0->unk60 >= 256 || arg0->unk64 >= 256 || arg0->unk68 >= 256) {
                    arg0->unk5C -= width;
                    arg0->unk60 -= width;
                    arg0->unk64 -= width;
                    arg0->unk68 -= width;
                } else if (arg0->unk5C < 0 || arg0->unk60 < 0 || arg0->unk64 < 0 || arg0->unk68 < 0) {
                    arg0->unk5C += width;
                    arg0->unk60 += width;
                    arg0->unk64 += width;
                    arg0->unk68 += width;
                }
                prim->unk10.byte[0] = arg0->unk5C;
                prim->unk18.byte[0] = arg0->unk60;
                prim->unk20.byte[0] = arg0->unk64;
                prim->unk28.byte[0] = arg0->unk68;
            }
            if (arg0->unk70 != 0) {
                arg0->unk5C = prim->unk10.byte[1] + arg0->unk70;
                arg0->unk60 = prim->unk18.byte[1] + arg0->unk70;
                arg0->unk64 = prim->unk20.byte[1] + arg0->unk70;
                arg0->unk68 = prim->unk28.byte[1] + arg0->unk70;
                if (arg0->unk5C >= 256 || arg0->unk60 >= 256 || arg0->unk64 >= 256 || arg0->unk68 >= 256) {
                    arg0->unk5C -= height;
                    arg0->unk60 -= height;
                    arg0->unk64 -= height;
                    arg0->unk68 -= height;
                } else if (arg0->unk5C < 0 || arg0->unk60 < 0 || arg0->unk64 < 0 || arg0->unk68 < 0) {
                    arg0->unk5C += height;
                    arg0->unk60 += height;
                    arg0->unk64 += height;
                    arg0->unk68 += height;
                }
                prim->unk10.byte[1] = arg0->unk5C;
                prim->unk18.byte[1] = arg0->unk60;
                prim->unk20.byte[1] = arg0->unk64;
                prim->unk28.byte[1] = arg0->unk68;
            }
            reject = 0;
            gte_stopz(&arg0->unk28);
            if (arg0->unk28 != 0 && (arg0->unk28 >= 0 || (arg0->unk20 & EFFECT_EMIT_TWO_SIDED))) {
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
                    gte_stotz(&arg0->unk30);
                    if (arg0->unk20 & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&prim->unk8);
                        gte_lddp(arg0->unkC);
                        gte_dpcs();
                        gte_strgb(&prim->unk8);
                    }
                    prim->unk4 = arg0->unk74;
                    prim->unk2C = arg0->unk78;
                    addPrim(&arg1[arg0->unk30 >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk24 = (s32 *)quad;
    return (func_801A16FC_prim *)prim;
}

static func_801A16FC_prim *func_801A0B4C(func_801A16FC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A16FC_prim *arg3) {
    EffectEmitGouraudTexTri *tri;
    func_801A0B4C_packet *prim;
    s32 *cursor;
    s32 *verts;
    u32 colour;
    s32 width;
    s32 height;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk24;
    verts = arg0->unk4;
    prim = (func_801A0B4C_packet *)arg3; // the packet buffer holds both kinds of packet
    width = arg0->unk18.w;
    height = arg0->unk18.h;
    count = cursor[0];
    arg0->unk24 = cursor + 1;
    // after the count, the list at unk24 holds EffectEmitGouraudTexTri records
    tri = (EffectEmitGouraudTexTri *)arg0->unk24;
    for (i = 0; i < count; i++, tri++) {
        // The do/while (0) does nothing, but the compiled code only matches the original with it.
        do {
            gte_ldv3(&verts[tri->idx0], &verts[tri->idx1], &verts[(u16)tri->idx2uv2]);
        } while (0);
        gte_rtpt();
        setlen(prim, 11);
        colour = tri->colour0;
        prim->unk8 = colour;
        if (arg0->unk20 & EFFECT_EMIT_G_SEMITRANS) {
            prim->unk8 = colour | EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk20 & EFFECT_EMIT_G_OPAQUE) {
            prim->unk8 &= ~EFFECT_PRIM_CODE(2);
        }
        prim->unk10.word = tri->uv0;
        prim->unk1C.word = tri->uv1;
        prim->unk28.word = tri->idx2uv2 >> 16;
        gte_stflg(&arg0->unk34);
        if (!(arg0->unk34 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            if (arg0->unk6C != 0) {
                arg0->unk5C = prim->unk10.byte[0] + arg0->unk6C;
                arg0->unk60 = prim->unk1C.byte[0] + arg0->unk6C;
                arg0->unk64 = prim->unk28.byte[0] + arg0->unk6C;
                if (arg0->unk5C >= 256 || arg0->unk60 >= 256 || arg0->unk64 >= 256) {
                    arg0->unk5C -= width;
                    arg0->unk60 -= width;
                    arg0->unk64 -= width;
                } else if (arg0->unk5C < 0 || arg0->unk60 < 0 || arg0->unk64 < 0) {
                    arg0->unk5C += width;
                    arg0->unk60 += width;
                    arg0->unk64 += width;
                }
                prim->unk10.byte[0] = arg0->unk5C;
                prim->unk1C.byte[0] = arg0->unk60;
                prim->unk28.byte[0] = arg0->unk64;
            }
            if (arg0->unk70 != 0) {
                arg0->unk5C = prim->unk10.byte[1] + arg0->unk70;
                arg0->unk60 = prim->unk1C.byte[1] + arg0->unk70;
                arg0->unk64 = prim->unk28.byte[1] + arg0->unk70;
                if (arg0->unk5C >= 256 || arg0->unk60 >= 256 || arg0->unk64 >= 256) {
                    arg0->unk5C -= height;
                    arg0->unk60 -= height;
                    arg0->unk64 -= height;
                } else if (arg0->unk5C < 0 || arg0->unk60 < 0 || arg0->unk64 < 0) {
                    arg0->unk5C += height;
                    arg0->unk60 += height;
                    arg0->unk64 += height;
                }
                prim->unk10.byte[1] = arg0->unk5C;
                prim->unk1C.byte[1] = arg0->unk60;
                prim->unk28.byte[1] = arg0->unk64;
            }
            reject = 0;
            gte_stopz(&arg0->unk28);
            if (arg0->unk28 != 0 && (arg0->unk28 >= 0 || (arg0->unk20 & EFFECT_EMIT_G_TWO_SIDED))) {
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
                    gte_stotz(&arg0->unk30);
                    if (arg0->unk20 & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&tri->colour1, &tri->colour2, &prim->unk8);
                        gte_lddp(arg0->unkC);
                        gte_dpct();
                        gte_strgb3(&prim->unk14, &prim->unk20, &prim->unk8);
                    } else {
                        prim->unk14 = tri->colour1;
                        prim->unk20 = tri->colour2;
                    }
                    prim->unk4 = arg0->unk74;
                    prim->unk2C = arg0->unk78;
                    addPrim(&arg1[arg0->unk30 >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk24 = (s32 *)tri;
    return (func_801A16FC_prim *)prim;
}

static func_801A16FC_prim *func_801A1094(func_801A16FC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A16FC_prim *arg3) {
    EffectEmitGouraudTexQuad *quad;
    func_801A1094_packet *prim;
    s32 *cursor;
    s32 *verts;
    u32 colour;
    u32 uv;
    s32 width;
    s32 height;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk24;
    verts = arg0->unk4;
    prim = (func_801A1094_packet *)arg3; // the packet buffer holds every kind of packet
    width = arg0->unk18.w;
    height = arg0->unk18.h;
    count = cursor[0];
    arg0->unk24 = cursor + 1;
    // after the count, the list at unk24 holds EffectEmitGouraudTexQuad records
    quad = (EffectEmitGouraudTexQuad *)arg0->unk24;
    for (i = 0; i < count; i++, quad++) {
        gte_ldv3(&verts[quad->idx0], &verts[quad->idx1], &verts[quad->idx2]);
        gte_rtpt();
        setlen(prim, 14);
        colour = quad->colour0;
        prim->unk8 = colour;
        if (arg0->unk20 & EFFECT_EMIT_G_SEMITRANS) {
            prim->unk8 = colour | EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk20 & EFFECT_EMIT_G_OPAQUE) {
            prim->unk8 &= ~EFFECT_PRIM_CODE(2);
        }
        prim->unk10.word = quad->uv0;
        prim->unk1C.word = quad->uv1;
        uv = quad->uv23;
        prim->unk28.word = uv;
        prim->unk34.word = uv >> 16;
        gte_stflg(&arg0->unk34);
        if (!(arg0->unk34 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            if (arg0->unk6C != 0) {
                arg0->unk5C = prim->unk10.byte[0] + arg0->unk6C;
                arg0->unk60 = prim->unk1C.byte[0] + arg0->unk6C;
                arg0->unk64 = prim->unk28.byte[0] + arg0->unk6C;
                arg0->unk68 = prim->unk34.byte[0] + arg0->unk6C;
                if (arg0->unk5C >= 256 || arg0->unk60 >= 256 || arg0->unk64 >= 256 || arg0->unk68 >= 256) {
                    arg0->unk5C -= width;
                    arg0->unk60 -= width;
                    arg0->unk64 -= width;
                    arg0->unk68 -= width;
                } else if (arg0->unk5C < 0 || arg0->unk60 < 0 || arg0->unk64 < 0 || arg0->unk68 < 0) {
                    arg0->unk5C += width;
                    arg0->unk60 += width;
                    arg0->unk64 += width;
                    arg0->unk68 += width;
                }
                prim->unk10.byte[0] = arg0->unk5C;
                prim->unk1C.byte[0] = arg0->unk60;
                prim->unk28.byte[0] = arg0->unk64;
                prim->unk34.byte[0] = arg0->unk68;
            }
            if (arg0->unk70 != 0) {
                arg0->unk5C = prim->unk10.byte[1] + arg0->unk70;
                arg0->unk60 = prim->unk1C.byte[1] + arg0->unk70;
                arg0->unk64 = prim->unk28.byte[1] + arg0->unk70;
                arg0->unk68 = prim->unk34.byte[1] + arg0->unk70;
                if (arg0->unk5C >= 256 || arg0->unk60 >= 256 || arg0->unk64 >= 256 || arg0->unk68 >= 256) {
                    arg0->unk5C -= height;
                    arg0->unk60 -= height;
                    arg0->unk64 -= height;
                    arg0->unk68 -= height;
                } else if (arg0->unk5C < 0 || arg0->unk60 < 0 || arg0->unk64 < 0 || arg0->unk68 < 0) {
                    arg0->unk5C += height;
                    arg0->unk60 += height;
                    arg0->unk64 += height;
                    arg0->unk68 += height;
                }
                prim->unk10.byte[1] = arg0->unk5C;
                prim->unk1C.byte[1] = arg0->unk60;
                prim->unk28.byte[1] = arg0->unk64;
                prim->unk34.byte[1] = arg0->unk68;
            }
            reject = 0;
            gte_stopz(&arg0->unk28);
            if (arg0->unk28 != 0 && (arg0->unk28 >= 0 || (arg0->unk20 & EFFECT_EMIT_G_TWO_SIDED))) {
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
                    gte_stotz(&arg0->unk30);
                    if (arg0->unk20 & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&quad->colour1, &quad->colour2, &quad->colour3);
                        gte_lddp(arg0->unkC);
                        gte_dpct();
                        gte_strgb3(&prim->unk14, &prim->unk20, &prim->unk2C);
                        gte_ldrgb(&prim->unk8);
                        gte_dpcs();
                        gte_strgb(&prim->unk8);
                    } else {
                        prim->unk14 = quad->colour1;
                        prim->unk20 = quad->colour2;
                        prim->unk2C = quad->colour3;
                    }
                    prim->unk4 = arg0->unk74;
                    prim->unk38 = arg0->unk78;
                    addPrim(&arg1[arg0->unk30 >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk24 = (s32 *)quad;
    return (func_801A16FC_prim *)prim;
}

static func_801A16FC_prim *func_801A16FC(func_801A16FC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A16FC_prim *arg3) {
    RECT rect;

    arg0->unk4 = arg0->unk0 + 2;
    arg0->unk24 = (s32 *)((u8 *)arg0->unk0 + arg0->unk0[0]); // the first word is an offset in bytes
    rect.x = rect.y = 0;
    rect.w = rect.h = 0;
    arg0->unk74 = _get_tw(&arg0->unk18);
    arg0->unk78 = _get_tw(&rect);
    arg0->unk6C = arg0->unk10 % arg0->unk18.w;
    arg0->unk70 = arg0->unk14 % arg0->unk18.h;
    gte_SetFarColor(arg0->unk8, arg0->unk9, arg0->unkA);
    arg0->unk24 += 2;
    if (*arg0->unk24 != 0) {
        arg3 = func_801A0044(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A054C(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    arg0->unk24 += 2;
    if (*arg0->unk24 != 0) {
        arg3 = func_801A0B4C(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A1094(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    return arg3;
}

static void func_801A1994(SubEntry *arg0, s32 arg1, SVECTOR *arg2) {
    SVECTOR sum;
    SVECTOR pos;
    s32 i;

    sum.vx = sum.vy = sum.vz = 0;
    for (i = 0; i < arg1; i++) {
        func_800C6DEC(&D_800EF2D0[arg0[i].half[0].unk0], &pos);
        sum.vx += pos.vx;
        sum.vy += pos.vy;
        sum.vz += pos.vz;
    }
    sum.vx /= arg1;
    sum.vy /= arg1;
    sum.vz /= arg1;
    *arg2 = sum;
}

static void func_801A1B28(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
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

static void func_801A1BE0(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    MATRIX mtx;

    if (arg0->unk078 != NULL) {
        func_801A1B28(arg0->unk078, arg1, arg2, arg3);
        CompMatrix(&arg0->mtx, &((func_801A1BE0_unk078 *)arg0->unk078)->unk24, &mtx);
        ApplyMatrixLV(&mtx, arg2, arg2);
        VectorNormal(arg2, arg2);
        ApplyMatrixSV(&mtx, arg3, arg3);
        arg3->vx += mtx.t[0];
        arg3->vy += mtx.t[1];
        arg3->vz += mtx.t[2];
    }
}

static s32 func_801A1CAC(D_801E65C8_Node *arg0) {
    func_800C6DB4(arg0->unk18 / arg0->unkE * arg0->unkC, 0);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    return ++arg0->unkC >= arg0->unkE ? 2 : 0;
}

static s32 func_801A1D5C(D_801E65C8_Node *arg0) {
    func_800C6DB4(arg0->unk18 - arg0->unk18 / arg0->unkE * arg0->unkC, 0);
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

static void func_801A1E20(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        arg1[i] = joints[i].mtx;
    }
}

static void func_801A1EA8(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        joints[i].mtx = arg1[i];
    }
}

static void func_801A1F30(BattleEffectSlot *arg0) {
    func_801A1F30_work *work;
    struct EffectAttachment *attach;

    work = func_800B3698(sizeof(func_801A1F30_work));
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
        CompMatrix(&work->unk0, &((func_801A1BE0_unk078 *)arg0->unk078)->unk24, &work->unk0);
        func_800BD1B4(attach, &work->unk0);
        D_800FA5F0 = func_800BB1B4(attach->mesh, &work->unk20, D_800FA5E8->ot, 4, D_800FA5F0);
    }
    func_800B36B8(sizeof(func_801A1F30_work));
}

static s32 func_801A2048(D_801E65C8_Node *arg0) {
    u32 colour;
    s32 current;
    s32 count;
    s32 i;

    current = (s16)(arg0->unkC % D_801E9FF8_COUNT);
    D_801E9FF8[current].unk0 = 1;
    func_801A1E20(D_800EF2D0[D_801E5760].unk078, D_801E9FF8[current].unk4);
    func_801A1E20(D_800EF2D0[D_801E5760].unk078, D_801EA298);
    current = arg0->unkC - 1;
    colour = *(u32 *)&D_800EF2D0[D_801E5760].unk028;
    if (current < 0) {
        current = 0;
    } else {
        current %= D_801E9FF8_COUNT;
    }
    if (arg0->unkC < D_801EA318) {
        count = D_801E9FF8_COUNT;
    } else {
        count = D_801E9FF8_COUNT - (arg0->unkC - D_801EA318);
    }
    for (i = 0; i < count; i++) {
        if (D_801E9FF8[current].unk0 == 0) {
            break;
        }
        func_801A1EA8(D_800EF2D0[D_801E5760].unk078, D_801E9FF8[current].unk4);
        *(u32 *)&D_800EF2D0[D_801E5760].unk028 = D_801E5724[i];
        current--;
        func_801A1F30(&D_800EF2D0[D_801E5760]);
        if (current < 0) {
            current = D_801E9FF8_COUNT - 1;
        }
    }
    func_801A1EA8(D_800EF2D0[D_801E5760].unk078, D_801EA298);
    *(u32 *)&D_800EF2D0[D_801E5760].unk028 = colour;
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    return ++arg0->unkC >= D_801EA318 + D_801E9FF8_COUNT ? 2 : 0;
}

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A2394);

s32 func_801A2540(D_801E65C8_Node *arg0) {
    BattleSpritePrim *prim;
    void **head;
    s16 angle;

    angle = arg0->unk1C;
    func_800C96E4(&D_801E7418[arg0->unkE].unk00, angle, -(angle >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801E73FC;
    prim->anim = &D_801E031C;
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

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A2638);

static s32 func_801A280C(D_801E65C8_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    D_801E7418_Struct *spot = &D_801E7418[arg0->unkE];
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
    head = &D_801E73FC;
    prim->anim = &D_801E03F4;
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

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A2964);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A2A88);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A2D80);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A35D4);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A392C);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A3A70);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A3C4C);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A3E44);

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A42EC);

static s32 func_801A4DF8(D_801D6CE0_Node *arg0) {
    D_801E65C8_Node *task;

    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && !(D_801E7400 & D_801E7400_FLAG_4)) {
        if (arg0->unkC == 0) {
            func_800C2AB0(&D_800EF2D0[D_801E5760], 2);
            task = func_800B2A84(&D_801E65C8, func_801A1D5C);
            task->unkE = 8;
            task->unkC = 0;
            task->unk18 = 0x800;
            D_801EA318 = D_801EA31C;
        }
        if (arg0->unkC == 4) {
            func_800C00D8(D_801E5758->anims->parts, D_801E5758->anims->unk010);
        }
        arg0->unkC++;
        if (arg0->unkC >= 12) {
            D_801E7400 |= D_801E7400_FLAG_2;
            D_801E5758->unk009 = 1;
            return 2;
        }
    }
    return 0;
}

static s32 func_801A4F3C(D_801E65C8_Node *arg0) {
    D_801E65C8_Node *task;
    s32 i;

    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        if (arg0->unkC == 0) {
            func_800B3B54(&D_800EF2D0[D_801E5760], &D_801E83B8, &D_801A5518);
            func_800C2AB0(&D_800EF2D0[D_801E5760], 1);
            task = func_800B2A84(&D_801E65C8, func_801A1CAC);
            task->unkE = 8;
            task->unkC = 0;
            task->unk18 = 0x800;
            task = func_800B2A84(&D_801E65C8, func_801A2048);
            task->unkC = 0;
            D_801EA318 = 999999;
            for (i = 0; i < D_801E9FF8_COUNT; i++) {
                D_801E9FF8[i].unk0 = 0;
            }
        }
        arg0->unkC++;
        if (arg0->unkC >= 7) {
            D_801E7400 |= D_801E7400_FLAG_1;
            D_801E5758->unk009 = 1;
            return 2;
        }
    }
    return 0;
}

s32 func_801A50AC(D_801D6CE0_Node *arg0) {
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (!(D_801E7400 & D_801E7400_FLAG_1)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        if (arg0->unkE < 9) {
            D_801E5758->unk008 = 2;
            D_801E5758->unk009 = 0;
            func_801A5190();
        } else {
            D_801E5758->unk008 = 1;
            D_801E5758->unk009 = 0;
            func_801A5190();
        }
    }
    if (D_801E5758->unk009 == 1) {
        arg0->unkC = -1;
        arg0->unkE++;
    }
    arg0->unkC++;
    return arg0->unkE >= 10 ? 2 : 0;
}

INCLUDE_ASM("asm/ovl/effect_194/nonmatchings/effect_194", func_801A5190);

static s32 func_801A53B0(D_801E57A8_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801E73F8, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

static s32 func_801A5408(D_801E57A8_Node *arg0) {
    D_801E57A8_Node *node;
    s32 shotsRunning;
    s32 running;

    D_801E73FC = (arg0->unkC & 1) ? D_801E73F8 + 0xC000 : D_801E73F8;
    shotsRunning = func_800B2B68(&D_801E73E8);
    running = func_800B2B68(&D_801E65C8);
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        D_801EA31C++;
    }
    if (running == 0 && (D_801E7400 & D_801E7400_FLAG_2)) {
        node = func_800B2A84(&D_801E57A8, func_801A53B0);
        node->unkC = 0;
        node->unkE = 0;
    }
    arg0->unkC++;
    if (running != 0 || shotsRunning != 0 || !(D_801E7400 & D_801E7400_FLAG_2)) {
        return 0;
    }
    return 2;
}
