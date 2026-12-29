/**
 * @file effect_156.c
 * @brief Wild Cannon Blow
 */
#include "common.h"
#include "effect.h"
#include "effect/effect_156.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "effect/lib/emit_mode.h"
#include "psxsdk/inline_c.h"
#include "battle/bc_object16.h"
#include "psxsdk/libc.h"

extern s32 D_801DF8C4[];

#define D_801E1344_POINT_COUNT 32

extern SVECTOR D_801E1344[4][D_801E1344_POINT_COUNT];

extern BattleSpriteAnim D_801DD6CC;

extern s32 D_801DED2C[];

#define D_801E1844_COUNT 100

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801E1844_Struct;

extern D_801E1844_Struct D_801E1844[D_801E1844_COUNT];

extern BattleSpriteAnim D_801DD740;

extern MATRIX D_801E1744[];

extern s32 D_801DF23C[];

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
} D_801E1264_Node;

extern s32 D_801E1278;

extern func_800B2A84_List D_801E1264;

extern func_800B2A84_List D_801E0444;

extern u8 *D_801E1274;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801E0444_Node;

#define D_801E0424_COUNT 2
#define D_801E0454_COUNT 100

#define D_801E21A4_COUNT 150

extern u8 D_801A3EF4[];

extern u8 D_801A3FA8[];

extern BattleSpriteAnim D_801DD1C8;

extern BattleSpriteAnim D_801DD374;

extern BattleSpriteAnim D_801DD520;

extern s32 D_801DD8EC[];

extern u8 D_801E01EC[];

extern u8 D_801E0310[];

extern EffectAnimSet *D_801E0414;

extern s32 D_801E0418;

extern s32 D_801E041C;

extern SVECTOR D_801E1284[4];

extern SVECTOR D_801E12A4[4];

extern SVECTOR D_801E12C4[4][4];

extern D_801E0444_Node D_801E0424[D_801E0424_COUNT];

extern D_801E1264_Node D_801E0454[D_801E0454_COUNT];

extern D_801E1844_Struct D_801E21A4[D_801E21A4_COUNT];

extern D_801E1844_Struct D_801E2FB4[D_801E21A4_COUNT];

static s32 func_801A3E58(D_801E0444_Node *arg0);
static s32 func_801A31B8(D_801E1264_Node *arg0);
static s32 func_801A3CE8(D_801E1264_Node *arg0);

static s32 func_801A3E00(D_801E0444_Node *arg0);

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
} func_801A1800_arg0;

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
} func_801A1800_prim;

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
} func_801A0650_packet;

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
} func_801A0C50_packet;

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
} func_801A1198_packet;

static func_801A1800_prim *func_801A0148(func_801A1800_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1800_prim *arg3);
static func_801A1800_prim *func_801A0650(func_801A1800_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1800_prim *arg3);
static func_801A1800_prim *func_801A0C50(func_801A1800_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1800_prim *arg3);
static func_801A1800_prim *func_801A1198(func_801A1800_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1800_prim *arg3);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801E0444_Node *head;
    D_801E1264_Node *task;
    s32 i;

    D_801E1274 = D_801A3FA8;
    D_801E0414 = arg0;
    D_801E0418 = arg0->anims->parts->half[0].unk0;
    D_801E041C = arg0->slot;
    func_800B2A00(&D_801E0444, D_801E0424, sizeof(D_801E0444_Node), D_801E0424_COUNT);
    head = func_800B2A84(&D_801E0444, func_801A3E58);
    head->unkC = 0;
    func_800B2A00(&D_801E1264, D_801E0454, sizeof(D_801E1264_Node), D_801E0454_COUNT);
    task = func_800B2A84(&D_801E1264, func_801A3CE8);
    task->unkC = 0;
    task->unkE = 0;
    for (i = 0; i < D_801E1844_COUNT; i++) {
        D_801E1844[i].unk0 = 0;
    }
    for (i = 0; i < D_801E21A4_COUNT; i++) {
        D_801E21A4[i].unk0 = 0;
    }
    for (i = 0; i < D_801E21A4_COUNT; i++) {
        D_801E2FB4[i].unk0 = 0;
    }
    func_800C3BE0(D_801A3EF4);
    func_800BB084(D_801A3FA8);
    return &D_801E0444;
}

static func_801A1800_prim *func_801A0148(func_801A1800_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1800_prim *arg3) {
    EffectEmitTexTri *tri;
    func_801A1800_prim *prim;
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

static func_801A1800_prim *func_801A0650(func_801A1800_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1800_prim *arg3) {
    EffectEmitTexQuad *quad;
    func_801A0650_packet *prim;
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
    prim = (func_801A0650_packet *)arg3; // the packet buffer holds every kind of packet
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
    return (func_801A1800_prim *)prim;
}

static func_801A1800_prim *func_801A0C50(func_801A1800_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1800_prim *arg3) {
    EffectEmitGouraudTexTri *tri;
    func_801A0C50_packet *prim;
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
    prim = (func_801A0C50_packet *)arg3; // the packet buffer holds both kinds of packet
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
    return (func_801A1800_prim *)prim;
}

static func_801A1800_prim *func_801A1198(func_801A1800_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1800_prim *arg3) {
    EffectEmitGouraudTexQuad *quad;
    func_801A1198_packet *prim;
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
    prim = (func_801A1198_packet *)arg3; // the packet buffer holds every kind of packet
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
    return (func_801A1800_prim *)prim;
}

static func_801A1800_prim *func_801A1800(func_801A1800_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1800_prim *arg3) {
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
        arg3 = func_801A0148(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A0650(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    arg0->unk24 += 2;
    if (*arg0->unk24 != 0) {
        arg3 = func_801A0C50(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A1198(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    return arg3;
}

static void func_801A1A98(SVECTOR *arg0, SVECTOR *arg1, u32 arg2) {
    LINE_G2 *prim;
    s32 otz;

    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    prim = (LINE_G2 *)D_801E1278; // D_801E1278 holds the address as a word
    gte_ldv3(arg0, arg1, arg1);
    gte_rtpt();
    *(u32 *)&prim->r0 = arg2;
    *(u32 *)&prim->r1 = arg2;
    setlen(prim, 4);
    setcode(prim, 0x52); // LINE_G2 (0x50) with the semi-transparency bit
    gte_stsxy3(&prim->x0, &prim->x1, &prim->x1);
    gte_avsz3();
    gte_stotz(&otz);
    addPrim(&D_800FA5E8->ot[otz >> 2], prim);
    prim++;
    D_801E1278 = (s32)prim;
}

static s32 func_801A1BB8(D_801E1264_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    MATRIX composed;
    VECTOR scale;
    BattleEffectPrim *prim;
    s32 head;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = 0;
    m.t[1] = 0;
    m.t[2] = 0;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_801E1744[arg0->unkE], &m, &m);
    CompMatrix(&D_800F02C8, &m, &composed);
    SetRotMatrix(&composed);
    SetTransMatrix(&composed);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801DF23C;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 4) {
        prim->depth = (arg0->unkC - 4) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = D_801E1278;
    D_801E1278 = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 10;
    return ++arg0->unkC > 11 ? 2 : 0;
}

static s32 func_801A1D5C(D_801E1264_Node *arg0) {
    SVECTOR pos;
    BattleSpritePrim *prim;
    s32 alive;
    s32 angle;
    s32 speed;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    alive = 0;
    prim->anim = &D_801DD740;
    prim->flags = 0;
    for (i = 0; i < D_801E1844_COUNT; i++) {
        if (D_801E1844[i].unk0 & arg0->unk18) {
            prim->frame = D_801E1844[i].unk4;
            ApplyMatrixSV(&D_801E1744[arg0->unkE], &D_801E1844[i].unk8, &pos);
            pos.vx += D_801E1744[arg0->unkE].t[0];
            pos.vy += D_801E1744[arg0->unkE].t[1];
            pos.vz += D_801E1744[arg0->unkE].t[2];
            func_800C96E4(&pos, D_801E1844[i].unk6, -(D_801E1844[i].unk6 >> 4));
            D_801E1278 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801E1278);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801E1844[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801E1844[i].unk0 = 0;
                } else {
                    alive++;
                    D_801E1844[i].unk8.vx += D_801E1844[i].unk10.vx;
                    D_801E1844[i].unk8.vy += D_801E1844[i].unk10.vy;
                    D_801E1844[i].unk8.vz += D_801E1844[i].unk10.vz;
                    D_801E1844[i].unk10.vx -= D_801E1844[i].unk10.vx >> 2;
                    D_801E1844[i].unk10.vy -= D_801E1844[i].unk10.vy >> 2;
                    D_801E1844[i].unk10.vz -= D_801E1844[i].unk10.vz >> 4;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 2) {
        for (i = 0; i < 12; i++) {
            for (j = 0; j < D_801E1844_COUNT; j++) {
                if (D_801E1844[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801E1844_COUNT) {
                break;
            }
            D_801E1844[j].unk0 = arg0->unk18;
            D_801E1844[j].unk4 = 0;
            D_801E1844[j].unk6 = rand() % 2048 + 0x400;
            D_801E1844[j].unk8.vx = rand() % 200 - 100;
            D_801E1844[j].unk8.vy = rand() % 200 - 100;
            D_801E1844[j].unk8.vz = rand() % 100;
            angle = rand() % 4096;
            speed = rand() % 110 + 90;
            D_801E1844[j].unk10.vx = speed * rcos(angle) >> 12;
            D_801E1844[j].unk10.vy = speed * rsin(angle) >> 12;
            D_801E1844[j].unk10.vz = rand() % 40 + 20;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || alive != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A21F0(D_801E1264_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;
    s32 head;

    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = D_801E1744[arg0->unkE].t[0];
    m.t[1] = 0;
    m.t[2] = D_801E1744[arg0->unkE].t[2];
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801DED2C;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 0) {
        prim->depth = arg0->unkC << 10;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = D_801E1278;
    D_801E1278 = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    return ++arg0->unkC > 3 ? 2 : 0;
}

static s32 func_801A2350(D_801E1264_Node *arg0) {
    BattleSpritePrim *prim;

    func_800C96E4(&D_801E1344[arg0->unkE][arg0->unk18], arg0->unk1C, -(arg0->unk1C >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801DD6CC;
    prim->frame = arg0->unkC & 3;
    prim->flags = 0;
    D_801E1278 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801E1278);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    if (arg0->unk1A >= 3) {
        arg0->unk1A--;
    }
    arg0->unkC++;
    return arg0->unk18 >= D_801E1344_POINT_COUNT ? 2 : 0;
}

static s32 func_801A2468(D_801E1264_Node *arg0) {
    BattleSpritePrim *prim;
    s32 alive;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    alive = 0;
    prim->anim = &D_801DD374;
    prim->flags = 0;
    for (i = 0; i < D_801E21A4_COUNT; i++) {
        if (D_801E21A4[i].unk0 & arg0->unk18) {
            prim->frame = D_801E21A4[i].unk4;
            func_800C96E4(&D_801E21A4[i].unk8, D_801E21A4[i].unk6, -(D_801E21A4[i].unk6 >> 4));
            D_801E1278 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801E1278);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801E21A4[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801E21A4[i].unk0 = 0;
                } else {
                    alive++;
                    D_801E21A4[i].unk6 += D_801E21A4[i].unk6 >> 5;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    if (arg0->unk1E >= 3) {
        arg0->unk1E--;
    }
    if (arg0->unk1C < D_801E1344_POINT_COUNT) {
        // Counting down is needed for the match
        for (i = arg0->unk1C; i >= arg0->unk1C - arg0->unk1E; i--) {
            for (j = 0; j < D_801E21A4_COUNT; j++) {
                if (D_801E21A4[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801E21A4_COUNT) {
                break;
            }
            D_801E21A4[j].unk0 = arg0->unk18;
            D_801E21A4[j].unk4 = 0;
            D_801E21A4[j].unk6 = rand() % 1792 + 0xB00;
            D_801E21A4[j].unk8 = D_801E1344[arg0->unkE][i];
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || alive != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A2744(D_801E1264_Node *arg0) {
    BattleSpritePrim *prim;
    s32 alive;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    alive = 0;
    prim->anim = &D_801DD520;
    prim->flags = 0;
    for (i = 0; i < D_801E21A4_COUNT; i++) {
        if (D_801E2FB4[i].unk0 & arg0->unk18) {
            prim->frame = D_801E2FB4[i].unk4;
            func_800C96E4(&D_801E2FB4[i].unk8, D_801E2FB4[i].unk6, -(D_801E2FB4[i].unk6 >> 4));
            D_801E1278 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801E1278);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801E2FB4[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801E2FB4[i].unk0 = 0;
                } else {
                    alive++;
                    D_801E2FB4[i].unk6 += D_801E2FB4[i].unk6 >> 5;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    if (arg0->unk1E >= 3) {
        arg0->unk1E--;
    }
    if (arg0->unk1C < D_801E1344_POINT_COUNT) {
        // Counting down is needed for the match
        for (i = arg0->unk1C; i >= arg0->unk1C - arg0->unk1E; i--) {
            for (j = 0; j < D_801E21A4_COUNT; j++) {
                if (D_801E2FB4[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801E21A4_COUNT) {
                break;
            }
            D_801E2FB4[j].unk0 = arg0->unk18;
            D_801E2FB4[j].unk4 = 0;
            D_801E2FB4[j].unk6 = rand() % 1792 + 0xB00;
            D_801E2FB4[j].unk8 = D_801E1344[arg0->unkE][i];
            D_801E2FB4[j].unk8.vx += rand() % 200 - 100;
            D_801E2FB4[j].unk8.vy += rand() % 200 - 100;
            D_801E2FB4[j].unk8.vz += rand() % 200 - 100;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || alive != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A2AEC(D_801E1264_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    MATRIX turned;
    VECTOR scale;
    BattleEffectPrim *prim;
    s32 head;

    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    turned = m; // never used again
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801DD8EC;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02;
    if (arg0->unkC >= 8) {
        prim->depth = (arg0->unkC - 8) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = D_801E1278;
    D_801E1278 = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1A -= arg0->unk1A >> 3;
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 5;
    return ++arg0->unkC > 16 ? 2 : 0;
}

static s32 func_801A2CE4(D_801E1264_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;
    s32 head;

    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801DF8C4;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 3) {
        prim->depth = (arg0->unkC - 3) * 409;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = D_801E1278;
    D_801E1278 = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 7;
    return ++arg0->unkC > 13 ? 2 : 0;
}

static s32 func_801A2E94(D_801E1264_Node *arg0) {
    BattleSpritePrim *prim;
    s32 alive;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    alive = 0;
    prim->anim = &D_801DD1C8;
    prim->flags = 0;
    for (i = 0; i < D_801E1844_COUNT; i++) {
        if (D_801E1844[i].unk0 & arg0->unk18) {
            prim->frame = D_801E1844[i].unk4;
            func_800C96E4(&D_801E1844[i].unk8, D_801E1844[i].unk6, -(D_801E1844[i].unk6 >> 4));
            D_801E1278 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801E1278);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801E1844[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801E1844[i].unk0 = 0;
                } else {
                    alive++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 3) {
        for (i = 0; i < 1; i++) {
            for (j = 0; j < D_801E1844_COUNT; j++) {
                if (D_801E1844[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801E1844_COUNT) {
                break;
            }
            D_801E1844[j].unk0 = arg0->unk18;
            D_801E1844[j].unk4 = 0;
            D_801E1844[j].unk6 = rand() % 1280 + 0x500;
            D_801E1844[j].unk8 = arg0->unk10;
            D_801E1844[j].unk8.vx += rand() % 600 - 300;
            D_801E1844[j].unk8.vy += rand() % 600 - 300;
            D_801E1844[j].unk8.vz += rand() % 600 - 300;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || alive != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A31B8(D_801E1264_Node *arg0) {
    VECTOR dir;
    VECTOR delta;
    VECTOR axis;
    MATRIX unused; // the original's frame has room for it
    SVECTOR pos;
    D_801E1264_Node *task;
    func_800C71D8_arg1 *work;
    s32 i;
    s32 j;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        if (arg0->unkE & 1) {
            func_800B3960(&D_800EF2D0[D_801E041C], 15, ONE, &D_801E1284[arg0->unkE]);
            pos.vx = 200;
        } else {
            func_800B3960(&D_800EF2D0[D_801E041C], 9, ONE, &D_801E1284[arg0->unkE]);
            pos.vx = -200;
        }
        pos.vy = -250;
        pos.vz = -250;
        ApplyMatrixSV(&D_800EF2D0[D_801E041C].mtx, &pos, &pos);
        D_801E1284[arg0->unkE].vx += pos.vx;
        D_801E1284[arg0->unkE].vy += pos.vy;
        D_801E1284[arg0->unkE].vz += pos.vz;
        func_800B37E0(D_801E0414->unk002, &D_801E12A4[arg0->unkE]);
        D_801E12A4[arg0->unkE].vx += rand() % 1600 - 800;
        D_801E12A4[arg0->unkE].vz += rand() % 800 - 400;
        dir.vx = 0;
        dir.vy = 0;
        dir.vz = -ONE;
        ApplyMatrixLV(&D_800EF2D0[D_801E041C].mtx, &dir, &dir);
        D_801E12C4[arg0->unkE][0] = D_801E1284[arg0->unkE];
        D_801E12C4[arg0->unkE][1] = D_801E1284[arg0->unkE];
        D_801E12C4[arg0->unkE][1].vx += dir.vx * 600 >> 12;
        D_801E12C4[arg0->unkE][1].vy -= 500;
        D_801E12C4[arg0->unkE][1].vz += dir.vz * 600 >> 12;
        D_801E12C4[arg0->unkE][2].vx = (D_801E1284[arg0->unkE].vx + D_801E12A4[arg0->unkE].vx) / 2;
        D_801E12C4[arg0->unkE][2].vy = D_801E12C4[arg0->unkE][1].vy - 1400;
        D_801E12C4[arg0->unkE][2].vz = (D_801E1284[arg0->unkE].vz + D_801E12A4[arg0->unkE].vz) / 2;
        D_801E12C4[arg0->unkE][3] = D_801E12A4[arg0->unkE];
        work = func_800B3698(sizeof(func_800C71D8_arg1));
        func_800C7134(4, D_801E12C4[arg0->unkE], work->unk0);
        for (i = 0; i < D_801E1344_POINT_COUNT; i++) {
            func_800C71D8(4, work, &D_801E1344[arg0->unkE][i], (i << 12) / (D_801E1344_POINT_COUNT - 1));
        }
        func_800B36B8(sizeof(func_800C71D8_arg1));
        dir.vx = 0;
        dir.vy = 0;
        dir.vz = -ONE;
        delta.vx = D_801E12C4[arg0->unkE][1].vx - D_801E12C4[arg0->unkE][0].vx;
        delta.vy = D_801E12C4[arg0->unkE][1].vy - D_801E12C4[arg0->unkE][0].vy;
        delta.vz = D_801E12C4[arg0->unkE][1].vz - D_801E12C4[arg0->unkE][0].vz;
        VectorNormal(&delta, &delta);
        func_800C6F88(func_800C6EAC(&dir, &delta, &axis), &D_801E1744[arg0->unkE], &axis);
        D_801E1744[arg0->unkE].t[0] = D_801E12C4[arg0->unkE][0].vx;
        D_801E1744[arg0->unkE].t[1] = D_801E12C4[arg0->unkE][0].vy;
        D_801E1744[arg0->unkE].t[2] = D_801E12C4[arg0->unkE][0].vz;
        if (arg0->unkC == 0) {
            task = func_800B2A84(&D_801E1264, func_801A1BB8);
            task->unkC = 0;
            task->unkE = arg0->unkE;
            task->unk18 = rand() % 4096;
            task->unk1C = task->unk1E = (rand() % 768 + 0x800) / 4;
            task = func_800B2A84(&D_801E1264, func_801A1D5C);
            task->unkC = 0;
            task->unkE = arg0->unkE;
            task->unk18 = 1 << arg0->unkE;
            task = func_800B2A84(&D_801E1264, func_801A21F0);
            task->unkC = 0;
            task->unkE = arg0->unkE;
            task->unk18 = rand() % 4096;
            task->unk1C = rand() % 1536 + 0x1900;
        }
        if (arg0->unkC == 0) {
            task = func_800B2A84(&D_801E1264, func_801A2350);
            task->unkC = 0;
            task->unkE = arg0->unkE;
            task->unk18 = 0;
            task->unk1A = 5;
            task->unk1C = rand() % 512 + 0xC00;
            task = func_800B2A84(&D_801E1264, func_801A2468);
            task->unkC = 0;
            task->unkE = arg0->unkE;
            task->unk18 = 1 << arg0->unkE;
            task->unk1C = 0;
            task->unk1E = 5;
            task = func_800B2A84(&D_801E1264, func_801A2744);
            task->unkC = 0;
            task->unkE = arg0->unkE;
            task->unk18 = 0x100 << arg0->unkE;
            task->unk1C = 0;
            task->unk1E = 5;
        }
    }
    if (arg0->unkC == 13) {
        task = func_800B2A84(&D_801E1264, func_801A2AEC);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk10 = D_801E12A4[arg0->unkE];
        task->unk18 = rand() % 4096;
        task->unk1A = rand() % 140 + 80;
        task->unk1C = task->unk1E = (rand() % 1280 + 0xE00) / 4;
    }
    if (arg0->unkC == 13) {
        task = func_800B2A84(&D_801E1264, func_801A2CE4);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk10 = D_801E12A4[arg0->unkE];
        task->unk18 = rand() % 4096;
        task->unk1C = task->unk1E = (rand() % 1024 + 0x1E00) / 4;
    }
    if (arg0->unkC == 15) {
        for (i = 0; i < D_801E0414->anims->unk010; i++) {
            j = D_801E0414->anims->parts[i].half[0].unk0;
            task = func_800B2A84(&D_801E1264, func_801A2E94);
            task->unkC = 0;
            task->unk18 = 0x100 << arg0->unkE;
            func_800B3960(&D_800EF2D0[j], FUNC_800B3960_UNK_F1, 0, &task->unk10);
        }
    }
    if (arg0->unkC >= 13 && arg0->unkC < 17) {
        D_800F02C0.unk2 += (arg0->unkC & 1) ? 0x40 : -0x40;
    }
    return ++arg0->unkC > 19 ? 2 : 0;
}

static s32 func_801A3CE8(D_801E1264_Node *arg0) {
    D_801E1264_Node *task;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 1 || arg0->unkC == 4 || arg0->unkC == 7 || arg0->unkC == 10) {
        task = func_800B2A84(&D_801E1264, func_801A31B8);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        arg0->unkE++;
    }
    if (arg0->unkC == 36) {
        func_800C00D8(D_801E0414->anims->parts, D_801E0414->anims->unk010);
    }
    if (arg0->unkC == 1) {
        func_800C4764(D_801E01EC, 0, 0x80);
        func_800C4764(D_801E0310, 0, 0x80);
    }
    return ++arg0->unkC > 45 ? 2 : 0;
}

static s32 func_801A3E00(D_801E0444_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801E1274, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

static s32 func_801A3E58(D_801E0444_Node *arg0) {
    D_801E0444_Node *task;
    s32 count;

    D_801E1278 = (s32)((arg0->unkC & 1) ? D_801E1274 + 0xC000 : D_801E1274);
    count = func_800B2B68(&D_801E1264);
    if (count == 0) {
        task = func_800B2A84(&D_801E0444, func_801A3E00);
        task->unkC = 0;
        task->unkE = 0;
    }
    arg0->unkC++;
    return (count == 0) * 2;
}
