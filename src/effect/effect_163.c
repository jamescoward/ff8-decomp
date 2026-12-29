/**
 * @file effect_163.c
 * @brief Rough Divide
 */
#include "common.h"
#include "effect/effect_163.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect.h"
#include "effect/gte_func_801ABBD8.h"
#include "effect/lib/emit_mode.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"

extern u8 *D_801EFA28;
extern u8 *D_801EFA2C;
extern SVECTOR D_801EFA30;
extern s32 D_801EEBCC;
extern s32 D_801EEBD0;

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
} func_801B186C_arg0;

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
} func_801B186C_prim;

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801B1BE8_unk078;

static void func_801B1B30(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);
static void func_801B23E0(void);

#define D_801EFA98_COUNT 7

extern func_800B2A84_List D_801EFA18;
extern func_800B2A84_List D_801EEBF8;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
} D_801EFA98_entry;

extern D_801EFA98_entry D_801EFA98[D_801EFA98_COUNT];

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
} D_801EFA18_Node;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801F0158_entry; /* 0x18 */

#define D_801F0158_COUNT 100

// Which function's entry of D_801F0158 it is, in its unk0.
#define D_801F0158_UNK0_FLAG_1 0x1
#define D_801F0158_UNK0_FLAG_2 0x2
#define D_801F0158_UNK0_FLAG_4 0x4

extern D_801F0158_entry D_801F0158[D_801F0158_COUNT];

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
} D_801F0AB8_entry; /* 0x20 */

#define D_801F0AB8_COUNT 150

// Which function's entry of D_801F0AB8 or D_801F1D78 it is, in its unk0.
#define D_801F0AB8_UNK0_FLAG_1 0x1
#define D_801F0AB8_UNK0_FLAG_2 0x2
#define D_801F0AB8_UNK0_FLAG_4 0x4
#define D_801F0AB8_UNK0_FLAG_8 0x8

extern D_801F0AB8_entry D_801F0AB8[D_801F0AB8_COUNT];

extern D_801F0AB8_entry D_801F1D78[D_801F0AB8_COUNT];

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ VECTOR unk8;
    /** 0x18 */ MATRIX unk18;
} D_801EFDD8_entry; /* 0x38 */

#define D_801EFDD8_COUNT 11

#define D_801EEBD8_COUNT 2
#define D_801EEC08_COUNT 100

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801EEBD8_Node; /* 0x10 */

extern D_801EEBD8_Node D_801EEBD8[D_801EEBD8_COUNT];

extern D_801EFA18_Node D_801EEC08[D_801EEC08_COUNT];

extern D_801EFDD8_entry D_801EFDD8[D_801EFDD8_COUNT];

extern SVECTOR D_801F0048[D_801EFDD8_COUNT][3];

#define D_801EFBA8_COUNT 32

extern SVECTOR D_801EFB28[8];

extern SVECTOR D_801EFB68[8];

extern SVECTOR D_801EFBA8[D_801EFBA8_COUNT];

extern SVECTOR D_801EFCA8[D_801EFBA8_COUNT];

extern SVECTOR D_801EFDA8;

extern SVECTOR D_801EFDB0;

extern VECTOR D_801EFDC8;

extern VECTOR D_801EFDB8;

extern MATRIX D_801EFA38;

extern MATRIX D_801EFA58;

extern EffectMesh D_801EFA78;

extern func_800B3B54_arg2 D_801B75CC;

extern u8 D_801B8408[];

extern u8 D_801B8AB0[];

extern VECTOR D_801EEB88;

extern VECTOR D_801EEB98;

extern VECTOR D_801EEBA8;

extern VECTOR D_801EEBB8;

extern u8 D_801EE8CC[];

extern EffectAnimSet *D_801EEBC8;

extern BattleSpriteAnim D_801E9AD0;

extern BattleSpriteAnim D_801E9C7C;

extern s32 D_801E9DF4[];

extern s32 D_801EB35C[];

extern s32 D_801EB628[];

extern s32 D_801EBB38[];

extern s32 D_801EBDB8[];

extern s32 D_801EC558[];

extern s32 D_801ECA00[];

extern s32 D_801ECAF8[];

extern s32 D_801ED4B0[];

extern s32 D_801EE678[];

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ VECTOR unk28;
    /** 0x38 */ VECTOR unk38;
} func_801B26D0_work; /* 0x48 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ MATRIX unk28;
    /** 0x48 */ VECTOR unk48;
    /** 0x58 */ VECTOR unk58;
} func_801B3028_work; /* 0x68 */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u32 unk18;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u32 unk20;
} func_801B1CB4_packet; /* 0x24 */

typedef struct {
    /** 0x00 */ u8 pad0[0x8];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u8 pad18[0x4];
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ SVECTOR unk28;
    /** 0x30 */ VECTOR unk30;
} func_801B1CB4_work; /* 0x40 */

typedef struct {
    /** 0x00 */ u8 pad0[0x8];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u32 unk18;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ SVECTOR unk28;
    /** 0x30 */ SVECTOR unk30;
    /** 0x38 */ SVECTOR unk38;
    /** 0x40 */ VECTOR unk40;
    /** 0x50 */ VECTOR unk50;
    /** 0x60 */ VECTOR unk60;
    /** 0x70 */ MATRIX unk70;
} func_801B3BA8_work; /* 0x90 */

s32 func_801B1CB4(D_801EFA18_Node *arg0);
static s32 func_801B5D58(D_801EFA18_Node *arg0);
static s32 func_801B2430(D_801EFA18_Node *arg0);
s32 func_801B3BA8(D_801EFA18_Node *arg0);
static s32 func_801B42D8(D_801EFA18_Node *arg0);
static s32 func_801B458C(D_801EFA18_Node *arg0);
static s32 func_801B5158(D_801EFA18_Node *arg0);
static s32 func_801B6378(D_801EFA18_Node *arg0);
static s32 func_801B6F84(D_801EFA18_Node *arg0);
static s32 func_801B7530(D_801EFA18_Node *arg0);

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
} func_801B06BC_packet;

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
} func_801B0CBC_packet;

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
} func_801B1204_packet;

static func_801B186C_prim *func_801B01B4(func_801B186C_arg0 *arg0, u32 *arg1, s32 arg2, func_801B186C_prim *arg3);
static func_801B186C_prim *func_801B06BC(func_801B186C_arg0 *arg0, u32 *arg1, s32 arg2, func_801B186C_prim *arg3);
static func_801B186C_prim *func_801B0CBC(func_801B186C_arg0 *arg0, u32 *arg1, s32 arg2, func_801B186C_prim *arg3);
static func_801B186C_prim *func_801B1204(func_801B186C_arg0 *arg0, u32 *arg1, s32 arg2, func_801B186C_prim *arg3);

func_800B2A84_List *func_801B0000(EffectAnimSet *arg0) {
    D_801EFA18_Node *task;
    s32 i;

    D_801EFA28 = D_801B8AB0;
    D_801EEBC8 = arg0;
    D_801EEBCC = arg0->anims->parts->half[0].unk0;
    D_801EEBD0 = arg0->slot;
    func_800B2A00(&D_801EEBF8, D_801EEBD8, sizeof(D_801EEBD8[0]), D_801EEBD8_COUNT);
    task = func_800B2A84(&D_801EEBF8, func_801B7530);
    task->unkC = 0;
    func_800B2A00(&D_801EFA18, D_801EEC08, sizeof(D_801EFA18_Node), D_801EEC08_COUNT);
    task = func_800B2A84(&D_801EFA18, func_801B6F84);
    task->unkC = 0;
    for (i = 0; i < D_801F0158_COUNT; i++) {
        D_801F0158[i].unk0 = 0;
    }
    for (i = 0; i < D_801F0AB8_COUNT; i++) {
        D_801F0AB8[i].unk0 = 0;
    }
    for (i = 0; i < D_801F0AB8_COUNT; i++) {
        D_801F1D78[i].unk0 = 0;
    }
    func_800C3BE0(D_801B8408);
    func_800BB084(D_801B8AB0);
    D_801EFA38 = D_800EF2D0[D_801EEBD0].mtx;
    return &D_801EEBF8;
}

static func_801B186C_prim *func_801B01B4(func_801B186C_arg0 *arg0, u32 *arg1, s32 arg2, func_801B186C_prim *arg3) {
    EffectEmitTexTri *tri;
    func_801B186C_prim *prim;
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

static func_801B186C_prim *func_801B06BC(func_801B186C_arg0 *arg0, u32 *arg1, s32 arg2, func_801B186C_prim *arg3) {
    EffectEmitTexQuad *quad;
    func_801B06BC_packet *prim;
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
    prim = (func_801B06BC_packet *)arg3; // the packet buffer holds every kind of packet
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
    return (func_801B186C_prim *)prim;
}

static func_801B186C_prim *func_801B0CBC(func_801B186C_arg0 *arg0, u32 *arg1, s32 arg2, func_801B186C_prim *arg3) {
    EffectEmitGouraudTexTri *tri;
    func_801B0CBC_packet *prim;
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
    prim = (func_801B0CBC_packet *)arg3; // the packet buffer holds both kinds of packet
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
    return (func_801B186C_prim *)prim;
}

static func_801B186C_prim *func_801B1204(func_801B186C_arg0 *arg0, u32 *arg1, s32 arg2, func_801B186C_prim *arg3) {
    EffectEmitGouraudTexQuad *quad;
    func_801B1204_packet *prim;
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
    prim = (func_801B1204_packet *)arg3; // the packet buffer holds every kind of packet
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
    return (func_801B186C_prim *)prim;
}

static func_801B186C_prim *func_801B186C(func_801B186C_arg0 *arg0, u32 *arg1, s32 arg2, func_801B186C_prim *arg3) {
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
        arg3 = func_801B01B4(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801B06BC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    arg0->unk24 += 2;
    if (*arg0->unk24 != 0) {
        arg3 = func_801B0CBC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801B1204(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    return arg3;
}

static void func_801B1B04(s32 (*arg0)(D_801EFA18_Node *)) {
    D_801EFA18_Node *task;

    task = func_800B2A84(&D_801EFA18, arg0);
    task->unkC = 0;
    task->unkE = 0;
}

static void func_801B1B30(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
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

static void func_801B1BE8(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    MATRIX mtx;

    if (arg0->unk078 != NULL) {
        func_801B1B30(arg0->unk078, arg1, arg2, arg3);
        CompMatrix(&arg0->mtx, &((func_801B1BE8_unk078 *)arg0->unk078)->unk24, &mtx);
        ApplyMatrixLV(&mtx, arg2, arg2);
        VectorNormal(arg2, arg2);
        ApplyMatrixSV(&mtx, arg3, arg3);
        arg3->vx += mtx.t[0];
        arg3->vy += mtx.t[1];
        arg3->vz += mtx.t[2];
    }
}

#ifdef NON_MATCHING
s32 func_801B1CB4(D_801EFA18_Node *arg0) {
    func_801B1CB4_work *work;
    func_800C71D8_arg1 *curve;
    func_801B1CB4_packet *prim;
    func_801B1CB4_packet *next;
    s32 count; // also holds the depth cue, which the match needs
    s32 i;
    s32 j;

    work = func_800B3698(sizeof(func_801B1CB4_work));
    func_801B1BE8(&D_800EF2D0[D_801EEBD0], 1, &work->unk30, &work->unk20);
    work->unk28.vx = work->unk20.vx + (work->unk30.vx * 666 >> 12);
    work->unk28.vy = work->unk20.vy + (work->unk30.vy * 666 >> 12);
    work->unk28.vz = work->unk20.vz + (work->unk30.vz * 666 >> 12);
    j = arg0->unkC % D_801EFA98_COUNT;
    D_801EFA98[j].unk0 = 1;
    D_801EFA98[j].unk4 = work->unk20;
    D_801EFA98[j].unkC = work->unk28;
    if (arg0->unkC < 35) {
        count = D_801EFA98_COUNT;
    } else {
        count = 42 - arg0->unkC;
    }
    for (i = 0; i < count; i++) {
        if (D_801EFA98[j].unk0 == 0) {
            break;
        }
        D_801EFB28[i] = D_801EFA98[j].unk4;
        D_801EFB68[i] = D_801EFA98[j].unkC;
        j--;
        if (j < 0) {
            j = D_801EFA98_COUNT - 1;
        }
    }
    if (i >= 2) {
        curve = func_800B3698(sizeof(func_800C71D8_arg1));
        func_800C7134(i, D_801EFB28, curve->unk0);
        for (j = 0; j < D_801EFBA8_COUNT; j++) {
            func_800C71D8(i, curve, &D_801EFBA8[j], (j << 12) / (D_801EFBA8_COUNT - 1));
        }
        func_800C7134(i, D_801EFB68, curve->unk0);
        for (j = 0; j < D_801EFBA8_COUNT; j++) {
            func_800C71D8(i, curve, &D_801EFCA8[j], (j << 12) / (D_801EFBA8_COUNT - 1));
        }
        func_800B36B8(sizeof(func_800C71D8_arg1));
        D_801EFDA8 = D_801EFCA8[0];
        D_801EFDB8.vx = D_801EFCA8[0].vx - D_801EFCA8[1].vx;
        D_801EFDB8.vy = D_801EFCA8[0].vy - D_801EFCA8[1].vy;
        D_801EFDB8.vz = D_801EFCA8[0].vz - D_801EFCA8[1].vz;
        VectorNormal(&D_801EFDB8, &D_801EFDB8);
        D_801EFDB0 = D_801EFBA8[0];
        D_801EFDC8.vx = D_801EFDA8.vx - D_801EFDB0.vx;
        D_801EFDC8.vy = D_801EFDA8.vy - D_801EFDB0.vy;
        D_801EFDC8.vz = D_801EFDA8.vz - D_801EFDB0.vz;
        VectorNormal(&D_801EFDC8, &D_801EFDC8);
        SetRotMatrix(&D_800F02C8);
        SetTransMatrix(&D_800F02C8);
        SetFarColor(0, 0, 0);
        work->unk14 = 0x3A903030; // POLY_G4 with the semi-transparency bit, and its colour
        work->unk1C = 0x3A903030;
        prim = (func_801B1CB4_packet *)D_801EFA2C; // the packet buffer holds every kind of packet
        next = prim + 1;
        for (j = 0; j < D_801EFBA8_COUNT - 2; j++) {
            work->unk10 = work->unk14;
            prim->tag = 8 << 24;
            gte_ldv3(&D_801EFBA8[j], &D_801EFBA8[j + 1], &D_801EFCA8[j]);
            gte_rtpt();
            gte_stflg(&work->unkC);
            if (!(work->unkC & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
                gte_stsxy3(&prim->unk8, &prim->unk10, &prim->unk18);
                gte_ldv0(&D_801EFCA8[j + 1]);
                gte_rtps();
                count = (j << 12) / 30;
                gte_stsxy(&prim->unk20);
                gte_avsz4();
                gte_stotz(&work->unk8);
                gte_lddp(count);
                gte_ldrgb(&work->unk1C);
                gte_dpcs();
                gte_strgb(&work->unk14);
                prim->unk4 = prim->unk14 = work->unk10;
                prim->unkC = prim->unk1C = work->unk14;
                addPrim(&D_800FA5E8->ot[work->unk8 >> 2], prim);
                next->tag = 8 << 24;
                next->unk4 = next->unkC = 0x3A000000;
                next->unk14 = work->unk10;
                next->unk1C = work->unk14;
                next->unk8 = prim->unk8;
                next->unk10 = prim->unk10;
                next->unk18 = prim->unk18;
                next->unk20 = prim->unk20;
                addPrim(&D_800FA5E8->ot[work->unk8 >> 2], next);
                prim += 2;
                next += 2;
            }
        }
        D_801EFA2C = (u8 *)next;
    }
    func_800B36B8(sizeof(func_801B1CB4_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    return ++arg0->unkC > 40 ? 2 : 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B1CB4);
#endif

static void func_801B23E0(void) {
    D_801EFA18_Node *task;
    s32 i;

    task = func_800B2A84(&D_801EFA18, func_801B1CB4);
    task->unkC = 0;
    for (i = 0; i < D_801EFA98_COUNT; i++) {
        D_801EFA98[i].unk0 = 0;
    }
}

static s32 func_801B2430(D_801EFA18_Node *arg0) {
    SVECTOR unused; // the original's frame has room for it
    SVECTOR pos;
    MATRIX m;
    VECTOR scale;
    VECTOR delta;
    VECTOR axis;
    BattleEffectPrim *prim;
    s32 distance;
    s32 head;

    func_800B3960(&D_800EF2D0[D_801EEBD0], FUNC_800B3960_UNK_F1, 0, &pos);
    delta.vy = 0;
    delta.vx = arg0->unk10.vx - pos.vx;
    delta.vz = arg0->unk10.vz - pos.vz;
    distance = SquareRoot0(VectorNormal(&delta, &delta));
    func_800C6F88(func_800C6EAC(&D_801EEB98, &delta, &axis), &m, &axis);
    m.t[0] = pos.vx;
    m.t[1] = 0;
    m.t[2] = pos.vz;
    scale.vx = arg0->unk1C;
    scale.vy = arg0->unk20;
    scale.vz = (distance << 12) / 1800;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801ECAF8;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 7) {
        prim->depth = (arg0->unkC - 7) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = (s32)D_801EFA2C;
    D_801EFA2C = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk20 += arg0->unk22;
    return ++arg0->unkC > 14 ? 2 : 0;
}

static void func_801B2644(void) {
    D_801EFA18_Node *task;

    task = func_800B2A84(&D_801EFA18, func_801B2430);
    task->unkC = 0;
    func_800B3960(&D_800EF2D0[D_801EEBD0], FUNC_800B3960_UNK_F1, 0, &task->unk10);
    task->unk1C = 0x2800;
    task->unk20 = 0x2800;
    task->unk10.vy = 0;
    task->unk22 = 0x355;
}

static s32 func_801B26D0(D_801EFA18_Node *arg0) {
    BattleSpritePrim *prim;
    func_801B26D0_work *work;
    s32 alive;
    s32 joint;
    s32 i; // also holds the distance to move a sprite along its view direction, which the match needs
    s32 j;
    D_801F0158_entry *pool = D_801F0158;

    work = func_800B3698(sizeof(func_801B26D0_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 21) {
        for (i = 0; i < 2; i++) {
            joint = i != 0 ? 19 : 20;
            func_800B3960(&D_800EF2D0[D_801EEBD0], joint, ONE, &work->unk0);
            if (work->unk0.vy >= -39) {
                for (j = 0; j < D_801F0158_COUNT; j++) {
                    if (pool[j].unk0 == 0) {
                        break;
                    }
                }
                if (j >= D_801F0158_COUNT) {
                    break;
                }
                pool[j].unk0 = D_801F0158_UNK0_FLAG_1;
                pool[j].unk4 = 0;
                pool[j].unk6 = rand() % 512 + 0x500;
                pool[j].unk8 = work->unk0;
                pool[j].unk8.vx += rand() % 100 - 50;
                pool[j].unk8.vy += rand() % 100 - 50;
                pool[j].unk8.vz += rand() % 100 - 50;
            }
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    alive = 0;
    prim->anim = &D_801E9C7C;
    prim->flags = 8;
    work->unk8 = D_800F02C8;
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    for (j = 0; j < D_801F0158_COUNT; j++) {
        if (pool[j].unk0 & D_801F0158_UNK0_FLAG_1) {
            gte_ldv0(&pool[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(pool[j].unk6);
            prim->frame = pool[j].unk4;
            gte_stlvnl(&work->unk38);
            VectorNormal(&work->unk38, &work->unk28);
            i = -(pool[j].unk6 >> 3);
            work->unk38.vx += work->unk28.vx * i >> 12;
            work->unk38.vy += work->unk28.vy * i >> 12;
            work->unk38.vz += work->unk28.vz * i >> 12;
            gte_SetTransVector(&work->unk38);
            D_801EFA2C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801EFA2C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)prim->nextOffset < 0) {
                    pool[j].unk0 = 0;
                } else {
                    alive++;
                    pool[j].unk4++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801B26D0_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return alive == 0 ? 2 : 0;
}

static s32 func_801B2B94(D_801EFA18_Node *arg0) {
    BattleSpritePrim *prim;
    func_801B26D0_work *work;
    s32 alive;
    s32 i; // also holds the distance to move a sprite along its view direction, which the match needs
    s32 j;
    D_801F0158_entry *pool = D_801F0158;

    work = func_800B3698(sizeof(func_801B26D0_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 11) {
        work->unk0 = D_801EFDA8;
        for (i = 0; i < 2; i++) {
            for (j = 0; j < D_801F0158_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801F0158_COUNT) {
                break;
            }
            pool[j].unk0 = D_801F0158_UNK0_FLAG_2;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 768 + 0x400;
            pool[j].unk8 = D_801EFDA8;
            pool[j].unk8.vx += rand() % 80 - 40;
            pool[j].unk8.vy += rand() % 80 - 40;
            pool[j].unk8.vz += rand() % 80 - 40;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    alive = 0;
    prim->anim = &D_801E9C7C;
    prim->flags = 8;
    work->unk8 = D_800F02C8;
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    for (j = 0; j < D_801F0158_COUNT; j++) {
        if (pool[j].unk0 & D_801F0158_UNK0_FLAG_2) {
            gte_ldv0(&pool[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(pool[j].unk6);
            prim->frame = pool[j].unk4;
            gte_stlvnl(&work->unk38);
            VectorNormal(&work->unk38, &work->unk28);
            i = -(pool[j].unk6 >> 3);
            work->unk38.vx += work->unk28.vx * i >> 12;
            work->unk38.vy += work->unk28.vy * i >> 12;
            work->unk38.vz += work->unk28.vz * i >> 12;
            gte_SetTransVector(&work->unk38);
            D_801EFA2C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801EFA2C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)prim->nextOffset < 0) {
                    pool[j].unk0 = 0;
                } else {
                    alive++;
                    pool[j].unk4++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801B26D0_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return alive == 0 ? 2 : 0;
}

static s32 func_801B3028(D_801EFA18_Node *arg0) {
    BattleEffectPrim *prim;
    func_801B3028_work *work;
    s32 alive;
    s32 speed;
    s32 i;
    s32 j;
    D_801F0AB8_entry *pool = D_801F0AB8;

    work = func_800B3698(sizeof(func_801B3028_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 11) {
        work->unk0 = D_801EFDA8;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < D_801F0AB8_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801F0AB8_COUNT) {
                break;
            }
            pool[j].unk0 = D_801F0AB8_UNK0_FLAG_1;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 640 + 0x280;
            pool[j].unk8 = work->unk0;
            work->unk48.vx = rand() % 8192 - 4096;
            work->unk48.vy = -(rand() % 2048);
            work->unk48.vz = rand() % 8192 - 4096;
            VectorNormal(&work->unk48, &work->unk48);
            speed = rand() % 40 + 30;
            pool[j].unk8.vx += speed * work->unk48.vx >> 12;
            pool[j].unk8.vy += speed * work->unk48.vy >> 12;
            pool[j].unk8.vz += speed * work->unk48.vz >> 12;
            speed = rand() % 240 + 220;
            pool[j].unk10.vx = speed * work->unk48.vx >> 12;
            pool[j].unk10.vy = speed * work->unk48.vy >> 12;
            pool[j].unk10.vz = speed * work->unk48.vz >> 12;
            pool[j].unk18.vx = work->unk48.vx;
            pool[j].unk18.vy = work->unk48.vy;
            pool[j].unk18.vz = work->unk48.vz;
        }
    }
    prim = func_800B3698(sizeof(BattleEffectPrim));
    alive = 0;
    prim->dispatch = D_801EBB38;
    prim->unk08.word = 0;
    work->unk8 = D_800F02C8;
    for (j = 0; j < D_801F0AB8_COUNT; j++) {
        if (pool[j].unk0 & D_801F0AB8_UNK0_FLAG_1) {
            work->unk48.vx = pool[j].unk18.vx;
            work->unk48.vy = pool[j].unk18.vy;
            work->unk48.vz = pool[j].unk18.vz;
            func_800C6F88(func_800C6EAC(&D_801EEBA8, &work->unk48, &work->unk58), &work->unk28, &work->unk58);
            work->unk28.t[0] = pool[j].unk8.vx;
            work->unk28.t[1] = pool[j].unk8.vy;
            work->unk28.t[2] = pool[j].unk8.vz;
            work->unk48.vx = work->unk48.vy = work->unk48.vz = pool[j].unk6;
            ScaleMatrix(&work->unk28, &work->unk48);
            CompMatrix(&work->unk8, &work->unk28, &work->unk28);
            SetRotMatrix(&work->unk28);
            SetTransMatrix(&work->unk28);
            prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
            if (pool[j].unk4 >= 1) {
                prim->depth = (pool[j].unk4 - 1) * 682;
                prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
            }
            D_801EFA2C = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801EFA2C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if (pool[j].unk4 >= 7) {
                    pool[j].unk0 = 0;
                } else {
                    alive++;
                    pool[j].unk4++;
                    pool[j].unk8.vx += pool[j].unk10.vx;
                    pool[j].unk8.vy += pool[j].unk10.vy;
                    pool[j].unk8.vz += pool[j].unk10.vz;
                    pool[j].unk10.vx -= pool[j].unk10.vx >> 2;
                    pool[j].unk10.vy -= pool[j].unk10.vy >> 2;
                    pool[j].unk10.vz -= pool[j].unk10.vz >> 2;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleEffectPrim));
    func_800B36B8(sizeof(func_801B3028_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return alive == 0 ? 2 : 0;
}

static s32 func_801B35D4(D_801EFA18_Node *arg0) {
    BattleEffectPrim *prim;
    func_801B3028_work *work;
    s32 alive;
    s32 speed;
    s32 i; // also holds the size left, which the match needs
    s32 j;
    D_801F0AB8_entry *pool = D_801F0AB8;

    work = func_800B3698(sizeof(func_801B3028_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 11) {
        work->unk0 = D_801EFDA8;
        for (i = 0; i < 3; i++) {
            for (j = 0; j < D_801F0AB8_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801F0AB8_COUNT) {
                break;
            }
            pool[j].unk0 = D_801F0AB8_UNK0_FLAG_2;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 512 + 0x200;
            pool[j].unk8 = work->unk0;
            pool[j].unk8.pad = pool[j].unk6;
            work->unk48.vx = rand() % 5120 - 2560;
            work->unk48.vy = -(rand() % 2048);
            work->unk48.vz = rand() % 5120 - 2560;
            VectorNormal(&work->unk48, &work->unk48);
            speed = rand() % 220 + 40;
            pool[j].unk10.vx = speed * work->unk48.vx >> 12;
            pool[j].unk10.vy = speed * work->unk48.vy >> 12;
            pool[j].unk10.vz = speed * work->unk48.vz >> 12;
            pool[j].unk18.vx = rand() % 4096;
            pool[j].unk18.vy = rand() % 40 + 30;
            if (pool[j].unk18.vy & 1) {
                pool[j].unk18.vy = -pool[j].unk18.vy;
            }
            pool[j].unk18.vz = rand() % 4096;
            pool[j].unk18.pad = rand() % 60 + 20;
        }
    }
    prim = func_800B3698(sizeof(BattleEffectPrim));
    alive = 0;
    prim->dispatch = D_801ECA00;
    prim->unk08.word = 0;
    prim->flags = 0;
    work->unk8 = D_800F02C8;
    work->unk0.vy = 0;
    for (j = 0; j < D_801F0AB8_COUNT; j++) {
        if (pool[j].unk0 & D_801F0AB8_UNK0_FLAG_2) {
            work->unk0.vx = pool[j].unk18.vx;
            work->unk0.vz = pool[j].unk18.vz;
            RotMatrixYXZ(&work->unk0, &work->unk28);
            work->unk28.t[0] = pool[j].unk8.vx;
            work->unk28.t[1] = pool[j].unk8.vy;
            work->unk28.t[2] = pool[j].unk8.vz;
            work->unk48.vx = work->unk48.vy = work->unk48.vz = pool[j].unk6;
            ScaleMatrix(&work->unk28, &work->unk48);
            CompMatrix(&work->unk8, &work->unk28, &work->unk28);
            SetRotMatrix(&work->unk28);
            SetTransMatrix(&work->unk28);
            if (pool[j].unk4 >= 1) {
                i = 0x1000 - (pool[j].unk4 - 1) * 585;
                pool[j].unk6 = pool[j].unk8.pad * i >> 12;
            }
            D_801EFA2C = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801EFA2C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if (pool[j].unk4 >= 7) {
                    pool[j].unk0 = 0;
                } else {
                    alive++;
                    pool[j].unk4++;
                    pool[j].unk8.vx += pool[j].unk10.vx;
                    pool[j].unk8.vy += pool[j].unk10.vy;
                    pool[j].unk8.vz += pool[j].unk10.vz;
                    pool[j].unk10.vx -= pool[j].unk10.vx >> 3;
                    pool[j].unk10.vy -= pool[j].unk10.vy >> 3;
                    pool[j].unk10.vz -= pool[j].unk10.vz >> 3;
                    pool[j].unk18.vx += pool[j].unk18.vy;
                    pool[j].unk18.vz += pool[j].unk18.pad;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleEffectPrim));
    func_800B36B8(sizeof(func_801B3028_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return alive == 0 ? 2 : 0;
}

#ifdef NON_MATCHING
s32 func_801B3BA8(D_801EFA18_Node *arg0) {
    func_801B3BA8_work *work;
    func_801B1CB4_packet *prim;
    func_801B1CB4_packet *next;
    s32 count;
    s32 depth;
    s32 i;

    work = func_800B3698(sizeof(func_801B3BA8_work));
    if (arg0->unkC < D_801EFDD8_COUNT) {
        count = arg0->unkC;
        D_801EFDD8[count].unk0 = D_801EFDA8;
        D_801EFDD8[count].unk8 = D_801EFDB8;
        count++;
    } else {
        count = D_801EFDD8_COUNT;
    }
    if (count >= 2) {
        work->unk40 = D_801EEB88;
        work->unk30.vx = arg0->unk1C;
        work->unk30.vy = 0;
        work->unk30.vz = 0;
        for (i = 0; i < count; i++) {
            if (i != 0) {
                work->unk20 = D_801EFDD8[i].unk0;
                work->unk28 = D_801EFDD8[i - 1].unk0;
                work->unk50.vx = work->unk20.vx - work->unk28.vx;
                work->unk50.vz = work->unk20.vz - work->unk28.vz;
            } else {
                work->unk20 = D_801EFDD8[0].unk0;
                work->unk28 = D_801EFDD8[1].unk0;
                work->unk50.vx = work->unk28.vx - work->unk20.vx;
                work->unk50.vz = work->unk28.vz - work->unk20.vz;
            }
            work->unk50.vy = 0;
            VectorNormal(&work->unk50, &work->unk50);
            func_800C6F88(func_800C6EAC(&work->unk40, &work->unk50, &work->unk60), &work->unk70, &work->unk60);
            ApplyMatrixSV(&work->unk70, &work->unk30, &work->unk38);
            D_801F0048[i][0] = work->unk20;
            D_801F0048[i][1].vx = work->unk20.vx + work->unk38.vx;
            D_801F0048[i][2].vx = work->unk20.vx - work->unk38.vx;
            D_801F0048[i][1].vz = work->unk20.vz + work->unk38.vz;
            D_801F0048[i][2].vz = work->unk20.vz - work->unk38.vz;
            D_801F0048[i][1].vy = D_801F0048[i][2].vy = 0;
        }
        SetRotMatrix(&D_800F02C8);
        SetTransMatrix(&D_800F02C8);
        SetFarColor(0, 0, 0);
        // POLY_G4 with the semi-transparency bit, and its colours
        work->unk10 = 0x3A202080;
        work->unk14 = 0x3A04040E;
        work->unk18 = 0x3A04040E;
        work->unk1C = 0x3A000000;
        prim = (func_801B1CB4_packet *)D_801EFA2C; // the packet buffer holds every kind of packet
        next = prim + 1;
        if (arg0->unkC >= 32) {
            depth = (arg0->unkC - 32) << 9;
            gte_ldrgb3(&work->unk10, &work->unk14, &work->unk18);
            gte_lddp(depth);
            gte_dpct();
            gte_strgb3(&work->unk10, &work->unk14, &work->unk18);
            work->unk10 |= 0x3A000000;
            work->unk14 |= 0x3A000000;
        }
        count--;
        for (i = 0; i < count; i++) {
            next->tag = 8 << 24;
            prim->tag = 8 << 24;
            gte_ldv3(&D_801F0048[i + 1][0], &D_801F0048[i][1], &D_801F0048[i][2]);
            gte_rtpt();
            gte_stflg(&work->unkC);
            if (!(work->unkC & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
                gte_stsxy3(&prim->unk10, &prim->unk18, &next->unk20);
                next->unk8 = prim->unk10;
                gte_avsz3();
                gte_stotz(&work->unk8);
                gte_ldv3(&D_801F0048[i][0], &D_801F0048[i + 1][1], &D_801F0048[i + 1][2]);
                gte_rtpt();
                gte_stsxy3(&prim->unk20, &prim->unk8, &next->unk10);
                next->unk18 = prim->unk20;
                if (i == 0) {
                    prim->unk4 = next->unkC = work->unk14;
                    prim->unk14 = next->unk1C = work->unk1C;
                    prim->unkC = next->unk4 = work->unk10;
                    prim->unk1C = next->unk14 = work->unk18;
                } else {
                    if (i == count - 1) {
                        prim->unk4 = next->unkC = work->unk1C;
                        prim->unk14 = next->unk1C = work->unk14;
                        prim->unkC = next->unk4 = work->unk18;
                        prim->unk1C = next->unk14 = work->unk10;
                    } else {
                        prim->unk4 = prim->unk14 = work->unk14;
                        prim->unkC = prim->unk1C = work->unk10;
                        next->unk4 = next->unk14 = work->unk10;
                        next->unkC = next->unk1C = work->unk14;
                    }
                }
                addPrim(&D_800FA5E8->ot[work->unk8 >> 2], prim);
                addPrim(&D_800FA5E8->ot[work->unk8 >> 2], next);
                prim += 2;
                next += 2;
            }
        }
        D_801EFA2C = (u8 *)next;
    }
    func_800B36B8(sizeof(func_801B3BA8_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 20) {
        arg0->unk1C += 5;
    }
    return ++arg0->unkC > 39 ? 2 : 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_163/nonmatchings/effect_163", func_801B3BA8);
#endif

static void func_801B42A4(void) {
    D_801EFA18_Node *task;

    task = func_800B2A84(&D_801EFA18, func_801B3BA8);
    task->unkC = 0;
    task->unk1C = 20;
}

static s32 func_801B42D8(D_801EFA18_Node *arg0) {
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
    scale.vx = scale.vz = arg0->unk1C;
    scale.vy = arg0->unk20;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801ED4B0;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 1) {
        prim->depth = (arg0->unkC - 1) * 682;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = (s32)D_801EFA2C;
    D_801EFA2C = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk20 += arg0->unk22;
    arg0->unk22 -= arg0->unk22 / 7;
    return ++arg0->unkC > 6 ? 2 : 0;
}

static void func_801B44A0(void) {
    D_801EFA18_Node *task;

    task = func_800B2A84(&D_801EFA18, func_801B42D8);
    task->unkC = 0;
    func_800B3960(&D_800EF2D0[D_801EEBD0], FUNC_800B3960_UNK_F1, 0, &task->unk10);
    task->unk10.vy = 0;
    task->unk18 = rand() % 4096;
    task->unk1A = -(rand() % 40 + 0x50);
    task->unk1C = 0xC00;
    task->unk20 = task->unk22 = 0x1AA;
}

static s32 func_801B458C(D_801EFA18_Node *arg0) {
    BattleSpritePrim *prim;
    func_801B26D0_work *work;
    s32 alive;
    s32 angle;
    s32 speed;
    s32 i; // also holds the distance to move a sprite along its view direction, which the match needs
    s32 j;
    D_801F0158_entry *pool = D_801F0158;

    work = func_800B3698(sizeof(func_801B26D0_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 4) {
        work->unk0 = arg0->unk10;
        for (i = 0; i < 8; i++) {
            for (j = 0; j < D_801F0158_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801F0158_COUNT) {
                break;
            }
            pool[j].unk0 = D_801F0158_UNK0_FLAG_4;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 1408 + 0x580;
            pool[j].unk8 = work->unk0;
            angle = rand() % 4096;
            speed = rand() % 100 + 300;
            pool[j].unk8.vx += speed * rsin(angle) >> 12;
            pool[j].unk8.vy -= rand() % 100;
            pool[j].unk8.vz += speed * rcos(angle) >> 12;
            speed = rand() % 80 + 40;
            pool[j].unk10.vx = speed * rsin(angle) >> 12;
            pool[j].unk10.vz = speed * rcos(angle) >> 12;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    alive = 0;
    prim->anim = &D_801E9C7C;
    prim->flags = 8;
    work->unk8 = D_800F02C8;
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    for (j = 0; j < D_801F0158_COUNT; j++) {
        if (pool[j].unk0 & D_801F0158_UNK0_FLAG_4) {
            gte_ldv0(&pool[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(pool[j].unk6);
            prim->frame = pool[j].unk4;
            gte_stlvnl(&work->unk38);
            VectorNormal(&work->unk38, &work->unk28);
            i = -(pool[j].unk6 >> 3);
            work->unk38.vx += work->unk28.vx * i >> 12;
            work->unk38.vy += work->unk28.vy * i >> 12;
            work->unk38.vz += work->unk28.vz * i >> 12;
            gte_SetTransVector(&work->unk38);
            D_801EFA2C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801EFA2C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)prim->nextOffset < 0) {
                    pool[j].unk0 = 0;
                } else {
                    alive++;
                    pool[j].unk4++;
                    pool[j].unk8.vx += pool[j].unk10.vx;
                    pool[j].unk8.vy += pool[j].unk10.vy;
                    pool[j].unk8.vz += pool[j].unk10.vz;
                    pool[j].unk10.vx -= pool[j].unk10.vx >> 3;
                    pool[j].unk10.vy -= pool[j].unk10.vy >> 3;
                    pool[j].unk10.vz -= pool[j].unk10.vz >> 3;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801B26D0_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return alive == 0 ? 2 : 0;
}

static void func_801B4B18(void) {
    D_801EFA18_Node *task;

    task = func_800B2A84(&D_801EFA18, func_801B458C);
    task->unkC = 0;
    func_800B3960(&D_800EF2D0[D_801EEBD0], FUNC_800B3960_UNK_F1, 0, &task->unk10);
    task->unk10.vy = 0;
}

static s32 func_801B4B90(D_801EFA18_Node *arg0) {
    BattleEffectPrim *prim;
    func_801B3028_work *work;
    s32 alive;
    s32 speed; // also holds the unkE to compare with, which the match needs
    s32 i;
    s32 j;
    D_801F0AB8_entry *pool = D_801F1D78;

    work = func_800B3698(sizeof(func_801B3028_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 2) {
        work->unk0 = arg0->unk10;
        for (i = 0; i < 2; i++) {
            for (j = 0; j < D_801F0AB8_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801F0AB8_COUNT) {
                break;
            }
            pool[j].unk0 = arg0->unkE;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 640 + 0x280;
            pool[j].unk8 = work->unk0;
            work->unk48.vx = rand() % 8192 - 4096;
            work->unk48.vy = rand() % 8192 - 4096;
            work->unk48.vz = rand() % 8192 - 4096;
            VectorNormal(&work->unk48, &work->unk48);
            speed = rand() % 90 + 60;
            pool[j].unk8.vx += speed * work->unk48.vx >> 12;
            pool[j].unk8.vy += speed * work->unk48.vy >> 12;
            pool[j].unk8.vz += speed * work->unk48.vz >> 12;
            speed = rand() % 240 + 220;
            pool[j].unk10.vx = speed * work->unk48.vx >> 12;
            pool[j].unk10.vy = speed * work->unk48.vy >> 12;
            pool[j].unk10.vz = speed * work->unk48.vz >> 12;
            pool[j].unk18.vx = work->unk48.vx;
            pool[j].unk18.vy = work->unk48.vy;
            pool[j].unk18.vz = work->unk48.vz;
        }
    }
    prim = func_800B3698(sizeof(BattleEffectPrim));
    alive = 0;
    prim->dispatch = D_801EBB38;
    prim->unk08.word = 0;
    work->unk8 = D_800F02C8;
    speed = arg0->unkE;
    for (j = 0; j < D_801F0AB8_COUNT; j++) {
        if (pool[j].unk0 == speed) {
            work->unk48.vx = pool[j].unk18.vx;
            work->unk48.vy = pool[j].unk18.vy;
            work->unk48.vz = pool[j].unk18.vz;
            func_800C6F88(func_800C6EAC(&D_801EEBA8, &work->unk48, &work->unk58), &work->unk28, &work->unk58);
            work->unk28.t[0] = pool[j].unk8.vx;
            work->unk28.t[1] = pool[j].unk8.vy;
            work->unk28.t[2] = pool[j].unk8.vz;
            work->unk48.vx = work->unk48.vy = work->unk48.vz = pool[j].unk6;
            ScaleMatrix(&work->unk28, &work->unk48);
            CompMatrix(&work->unk8, &work->unk28, &work->unk28);
            SetRotMatrix(&work->unk28);
            SetTransMatrix(&work->unk28);
            prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
            if (pool[j].unk4 >= 1) {
                prim->depth = (pool[j].unk4 - 1) * 682;
                prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
            }
            D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if (pool[j].unk4 >= 7) {
                    pool[j].unk0 = 0;
                } else {
                    alive++;
                    pool[j].unk4++;
                    pool[j].unk8.vx += pool[j].unk10.vx;
                    pool[j].unk8.vy += pool[j].unk10.vy;
                    pool[j].unk8.vz += pool[j].unk10.vz;
                    pool[j].unk10.vx -= pool[j].unk10.vx >> 2;
                    pool[j].unk10.vy -= pool[j].unk10.vy >> 2;
                    pool[j].unk10.vz -= pool[j].unk10.vz >> 2;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleEffectPrim));
    func_800B36B8(sizeof(func_801B3028_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return alive == 0 ? 2 : 0;
}

static s32 func_801B5158(D_801EFA18_Node *arg0) {
    BattleSpritePrim *sprite;
    BattleEffectPrim *prim;
    func_801B3028_work *work;
    s32 alive;
    s32 range;
    s32 step;
    s32 height;
    s32 offset;
    s32 i; // also holds the distance to move a sprite along its view direction
    s32 j;
    D_801F0AB8_entry *pool = D_801F0AB8;

    work = func_800B3698(sizeof(func_801B3028_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 11) {
        work->unk0 = arg0->unk10;
        step = arg0->unkC + 1;
        range = rsin((arg0->unkC << 11) / 10) * 1500 >> 12;
        range += 100;
        for (i = 0; i < 2; i++) {
            for (j = 0; j < D_801F0AB8_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801F0AB8_COUNT) {
                break;
            }
            pool[j].unk0 = D_801F0AB8_UNK0_FLAG_4;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 2560 + 0x500;
            pool[j].unk8 = work->unk0;
            pool[j].unk8.vx += rand() % (range * 2) - range;
            height = rand();
            offset = step * 350 - 400;
            pool[j].unk8.vy = -(offset + height % 800);
            pool[j].unk8.vz += rand() % (range * 2) - range;
            pool[j].unk10.vx = pool[j].unk6 >> 1;
            pool[j].unk10.vy = pool[j].unk6 / 3;
            pool[j].unk10.vz = rand() % 4096;
            pool[j].unk10.pad = rand() % 70 + 50;
        }
    }
    sprite = func_800B3698(sizeof(BattleSpritePrim));
    alive = 0;
    sprite->anim = &D_801E9AD0;
    sprite->flags = 8;
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801EB628;
    prim->unk08.word = 0;
    work->unk8 = D_800F02C8;
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    work->unk0.vx = 0x200;
    work->unk0.vy = -0x200;
    for (j = 0; j < D_801F0AB8_COUNT; j++) {
        if (pool[j].unk0 & D_801F0AB8_UNK0_FLAG_4) {
            gte_ldv0(&pool[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(pool[j].unk6);
            sprite->frame = pool[j].unk4;
            gte_stlvnl(&work->unk58);
            VectorNormal(&work->unk58, &work->unk48);
            i = -(pool[j].unk6 >> 3);
            work->unk58.vx += work->unk48.vx * i >> 12;
            work->unk58.vy += work->unk48.vy * i >> 12;
            work->unk58.vz += work->unk48.vz * i >> 12;
            gte_SetTransVector(&work->unk58);
            D_801EFA2C = func_800C9E10(sprite, D_800FA5E8->ot, 2, D_801EFA2C);
            if (pool[j].unk4 < 6) {
                work->unk0.vz = pool[j].unk10.vz;
                RotMatrix(&work->unk0, &work->unk28);
                work->unk48.vx = work->unk48.vy = work->unk48.vz = pool[j].unk10.vx;
                ScaleMatrix(&work->unk28, &work->unk48);
                SetRotMatrix(&work->unk28);
                prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
                if (pool[j].unk4 >= 0) {
                    prim->depth = pool[j].unk4 * 682;
                    prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
                }
                D_801EFA2C = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801EFA2C);
            }
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)sprite->nextOffset < 0) {
                    pool[j].unk0 = 0;
                } else {
                    pool[j].unk4++;
                    pool[j].unk10.vx += pool[j].unk10.vy;
                    pool[j].unk10.vy -= pool[j].unk10.vy / 3;
                    pool[j].unk10.vz += pool[j].unk10.pad;
                    alive++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleEffectPrim));
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801B3028_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return alive == 0 ? 2 : 0;
}

static void func_801B585C(void) {
    D_801EFA18_Node *task;

    task = func_800B2A84(&D_801EFA18, func_801B5158);
    task->unkE = 1;
    task->unkC = 0;
    task->unk10.vx = D_800EF2D0[D_801EEBCC].pos.vx;
    task->unk10.vy = 0;
    task->unk10.vz = D_801EFDA8.vz;
    D_801EFA30 = task->unk10;
}

static s32 func_801B5900(D_801EFA18_Node *arg0) {
    BattleEffectPrim *prim;
    func_801B3028_work *work;
    s32 alive;
    s32 distance;
    s32 time;
    s32 j;
    D_801F0AB8_entry *pool = D_801F0AB8;

    work = func_800B3698(sizeof(func_801B3028_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 10) {
        time = arg0->unkC;
        for (j = 0; j < D_801F0AB8_COUNT; j++) {
            if (pool[j].unk0 == 0) {
                break;
            }
        }
        if (j < D_801F0AB8_COUNT) {
            pool[j].unk0 = D_801F0AB8_UNK0_FLAG_8;
            pool[j].unk4 = 0;
            pool[j].unk6 = time;
            pool[j].unk8 = D_801EFDD8[time].unk0;
            pool[j].unk10.vy = pool[j].unk10.pad = ((arg0->unkC << 9) + 0x400) / 3;
            work->unk48.vx = D_801EFDD8[time + 1].unk0.vx - D_801EFDD8[time].unk0.vx;
            work->unk48.vy = 0;
            work->unk48.vz = D_801EFDD8[time + 1].unk0.vz - D_801EFDD8[time].unk0.vz;
            distance = SquareRoot0(VectorNormal(&work->unk48, &work->unk48));
            func_800C6F88(func_800C6EAC(&D_801EEBB8, &work->unk48, &work->unk58), &D_801EFDD8[time].unk18, &work->unk58);
            pool[j].unk10.vx = (distance << 12) / 700;
        }
    }
    prim = func_800B3698(sizeof(BattleEffectPrim));
    alive = 0;
    prim->dispatch = D_801EE678;
    prim->unk08.word = 0;
    work->unk8 = D_800F02C8;
    work->unk48.vz = 0;
    for (j = 0; j < D_801F0AB8_COUNT; j++) {
        if (pool[j].unk0 & D_801F0AB8_UNK0_FLAG_8) {
            work->unk28 = D_801EFDD8[pool[j].unk6].unk18;
            work->unk28.t[0] = pool[j].unk8.vx;
            work->unk28.t[1] = 0;
            work->unk28.t[2] = pool[j].unk8.vz;
            work->unk48.vx = pool[j].unk10.vx;
            work->unk48.vy = pool[j].unk10.vy;
            ScaleMatrix(&work->unk28, &work->unk48);
            CompMatrix(&work->unk8, &work->unk28, &work->unk28);
            SetRotMatrix(&work->unk28);
            SetTransMatrix(&work->unk28);
            prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
            if (pool[j].unk4 >= 6) {
                prim->depth = (pool[j].unk4 - 6) * 682;
                prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
            }
            D_801EFA2C = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801EFA2C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if (pool[j].unk4 >= 12) {
                    pool[j].unk0 = 0;
                } else {
                    alive++;
                    pool[j].unk4++;
                    pool[j].unk10.vy += pool[j].unk10.pad;
                    pool[j].unk10.pad -= pool[j].unk10.pad / 5;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleEffectPrim));
    func_800B36B8(sizeof(func_801B3028_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return alive == 0 ? 2 : 0;
}

static s32 func_801B5D58(D_801EFA18_Node *arg0) {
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
    scale.vx = scale.vz = arg0->unk1C;
    scale.vy = arg0->unk20;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801E9DF4;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 12) {
        prim->depth = (arg0->unkC - 12) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = (s32)D_801EFA2C;
    D_801EFA2C = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk20 += arg0->unk22;
    arg0->unk22 -= arg0->unk22 / 4;
    return ++arg0->unkC > 19 ? 2 : 0;
}

static void func_801B5EDC(void) {
    D_801EFA18_Node *task;

    task = func_800B2A84(&D_801EFA18, func_801B5D58);
    task->unkC = 0;
    task->unk10 = D_801EFA30;
    task->unk18 = rand() % 4096;
    task->unk1C = rand() % 512 + 0xE00;
    task->unk20 = task->unk22 = (rand() % 1024 + 0x1400) / 3;
}

static s32 func_801B5FD0(D_801EFA18_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;
    s32 head;

    if (arg0->unkE > 0) {
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            arg0->unkE--;
        }
        return 0;
    }
    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vz = arg0->unk1C;
    scale.vy = arg0->unk20;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801EBDB8;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 8) {
        prim->depth = (arg0->unkC - 8) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = (s32)D_801EFA2C;
    D_801EFA2C = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unk18 += arg0->unk1A;
        arg0->unk1C += arg0->unk1E;
        arg0->unk1E -= arg0->unk1E / 6;
        return ++arg0->unkC > 15 ? 2 : 0;
    }
    return 0;
}

static void func_801B61B0(void) {
    D_801EFA18_Node *task;
    s32 i;

    for (i = 1; i < 4; i++) {
        task = func_800B2A84(&D_801EFA18, func_801B5FD0);
        task->unkC = 0;
        task->unkE = i;
        task->unk10.vx = D_801EFA30.vx;
        task->unk10.vy = -((i * 10 - 2) * 100 + rand() % 400);
        task->unk10.vz = D_801EFA30.vz;
        task->unk18 = rand() % 4096;
        task->unk1A = rand() % 100 + 30;
        task->unk1C = task->unk1E = (rand() % 768 + ((3 - i) * 2 + 12) * 256) / 4;
        task->unk20 = rand() % 1280 + 0xE00;
    }
}

static s32 func_801B6378(D_801EFA18_Node *arg0) {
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
    prim->dispatch = D_801EC558;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 8) {
        prim->depth = (arg0->unkC - 8) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = (s32)D_801EFA2C;
    D_801EFA2C = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 4;
    return ++arg0->unkC > 15 ? 2 : 0;
}

void func_801B64F4(void) {
    D_801EFA18_Node *task;

    task = func_800B2A84(&D_801EFA18, func_801B6378);
    task->unkC = 0;
    task->unk10 = D_801EFA30;
    task->unk18 = rand() % 4096;
    task->unk1C = task->unk1E = (rand() % 768 + 0x1400) / 3;
}

static s32 func_801B65D4(D_801EFA18_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    func_801B186C_arg0 *prim;
    func_801B186C_prim *head;

    if (arg0->unkE > 0) {
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            arg0->unkE--;
        }
        return 0;
    }
    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vz = arg0->unk1C;
    scale.vy = arg0->unk20;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(func_801B186C_arg0));
    prim->unk0 = D_801EB35C;
    prim->unk20 = 0x33;
    prim->unk18.y = 192;
    prim->unk18.w = 128;
    *(u32 *)&prim->unk8 = 0;
    prim->unk18.x = 0;
    prim->unk18.h = 64;
    prim->unk10 = arg0->unkC * arg0->unk22;
    prim->unk14 = 0;
    if (arg0->unkC < 4) {
        prim->unkC = 0x1000 - (arg0->unkC << 10);
        prim->unk20 |= 0xC0;
    } else if (arg0->unkC >= 10) {
        prim->unkC = (arg0->unkC - 10) << 9;
        prim->unk20 |= 0xC0;
    }
    head = (func_801B186C_prim *)D_801EFA2C;
    D_801EFA2C = (u8 *)func_801B186C(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(func_801B186C_arg0));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        return ++arg0->unkC > 17 ? 2 : 0;
    }
    return 0;
}

static void func_801B67D0(void) {
    D_801EFA18_Node *task;
    s32 i;

    for (i = 0; i < 12; i++) {
        task = func_800B2A84(&D_801EFA18, func_801B65D4);
        task->unkC = 0;
        task->unkE = i + rand() % 4;
        task->unk10 = D_801EFA30;
        task->unk10.vx += rand() % 4000 - 2000;
        task->unk10.vz += rand() % 4000 - 2000;
        task->unk18 = rand() % 4096;
        task->unk1C = rand() % 3072 + 0x900;
        task->unk20 = rand() % 1536 + 0xE00;
        task->unk22 = rand() % 10 + 6;
    }
}

static s32 func_801B69D8(D_801EFA18_Node *arg0) {
    BattleEffectPrim *prim;
    func_801B3028_work *work;
    s32 alive;
    s32 i; // also holds the size left, which the match needs
    s32 j;
    D_801F0AB8_entry *pool = D_801F1D78;

    work = func_800B3698(sizeof(func_801B3028_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 6) {
        work->unk0 = D_801EFA30;
        for (i = 0; i < 6; i++) {
            for (j = 0; j < D_801F0AB8_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801F0AB8_COUNT) {
                break;
            }
            pool[j].unk0 = D_801F0AB8_UNK0_FLAG_4;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 2560 + 0x100;
            pool[j].unk8 = work->unk0;
            pool[j].unk8.vx += rand() % 4000 - 2000;
            pool[j].unk8.vy = -(rand() % 300 + 100);
            pool[j].unk8.vz += rand() % 4000 - 2000;
            pool[j].unk8.pad = pool[j].unk6;
            pool[j].unk10.vy = -(rand() % 420 + 60);
            pool[j].unk18.vx = rand() % 4096;
            pool[j].unk18.vy = rand() % 150 + 100;
            if (pool[j].unk18.vy & 1) {
                pool[j].unk18.vy = -pool[j].unk18.vy;
            }
            pool[j].unk18.vz = rand() % 4096;
            pool[j].unk18.pad = rand() % 130 + 60;
        }
    }
    prim = func_800B3698(sizeof(BattleEffectPrim));
    alive = 0;
    prim->dispatch = D_801ECA00;
    prim->unk08.word = 0;
    prim->flags = 0;
    work->unk8 = D_800F02C8;
    work->unk0.vy = 0;
    for (j = 0; j < D_801F0AB8_COUNT; j++) {
        if (pool[j].unk0 & D_801F0AB8_UNK0_FLAG_4) {
            work->unk0.vx = pool[j].unk18.vx;
            work->unk0.vz = pool[j].unk18.vz;
            RotMatrixYXZ(&work->unk0, &work->unk28);
            work->unk28.t[0] = pool[j].unk8.vx;
            work->unk28.t[1] = pool[j].unk8.vy;
            work->unk28.t[2] = pool[j].unk8.vz;
            work->unk48.vx = work->unk48.vy = work->unk48.vz = pool[j].unk6;
            ScaleMatrix(&work->unk28, &work->unk48);
            CompMatrix(&work->unk8, &work->unk28, &work->unk28);
            SetRotMatrix(&work->unk28);
            SetTransMatrix(&work->unk28);
            if (pool[j].unk4 >= 8) {
                i = 0x1000 - (pool[j].unk4 - 8) * 682;
                pool[j].unk6 = pool[j].unk8.pad * i >> 12;
            }
            D_801EFA2C = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801EFA2C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if (pool[j].unk4 >= 14) {
                    pool[j].unk0 = 0;
                } else {
                    alive++;
                    pool[j].unk4++;
                    pool[j].unk8.vy += pool[j].unk10.vy;
                    pool[j].unk10.vy -= pool[j].unk10.vy >> 4;
                    pool[j].unk18.vx += pool[j].unk18.vy;
                    pool[j].unk18.vz += pool[j].unk18.pad;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleEffectPrim));
    func_800B36B8(sizeof(func_801B3028_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return alive == 0 ? 2 : 0;
}

static s32 func_801B6F84(D_801EFA18_Node *arg0) {
    s32 time;

    CompMatrix(&D_800F02C8, &D_801EFA38, &D_801EFA58);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_800B3B54(&D_800EF2D0[D_801EEBD0], &D_801EFA78, &D_801B75CC);
    }
    time = arg0->unkC;
    if (time < 7) {
        if (time == 0) {
            func_800C2AB0(&D_800EF2D0[D_801EEBD0], 1);
        }
        if (time == 1) {
            func_800C4764(D_801EE8CC, 0, 0x80);
            func_801B23E0();
            func_801B1B04(func_801B26D0);
        }
        if (time == 4) {
            func_801B2644();
        }
    } else {
        time -= 7;
        if (time < 6) {
            if (time == 0) {
                func_800C2AB0(&D_800EF2D0[D_801EEBD0], 2);
            }
        } else {
            time -= 6;
            if (time < 27) {
                if (time == 0) {
                    func_800C2AB0(&D_800EF2D0[D_801EEBD0], 3);
                }
                if (time == 7) {
                    func_801B1B04(func_801B2B94);
                    func_801B1B04(func_801B3028);
                    func_801B1B04(func_801B35D4);
                    func_801B42A4();
                }
                if (time == 18) {
                    func_801B44A0();
                }
                if (time == 17) {
                    func_801B4B18();
                }
                if (time == 18) {
                    func_801B585C();
                }
                if (time == 17) {
                    func_800C2AB0(&D_800EF2D0[D_801EEBCC], 6);
                }
                if (time == 25) {
                    arg0->unk10 = D_800EF2D0[D_801EEBD0].pos;
                    D_800EF2D0[D_801EEBD0].pos.vy = -12000;
                }
            } else {
                time -= 27;
                if (time < 5) {
                    if (time == 0) {
                        func_800C2AB0(&D_800EF2D0[D_801EEBD0], 4);
                        func_801B1B04(func_801B5900);
                    }
                } else {
                    time -= 5;
                    if (time < 34) {
                        if (time == 6) {
                            func_801B5EDC();
                            func_801B67D0();
                        }
                        if (time == 7) {
                            func_801B61B0();
                            func_801B64F4();
                        }
                        if (time == 6) {
                            func_801B1B04(func_801B69D8);
                        }
                    } else {
                        time -= 34;
                        if (time < 6) {
                            if (time == 0) {
                                func_800C2AB0(&D_800EF2D0[D_801EEBD0], 5);
                                D_800EF2D0[D_801EEBD0].pos.vy = arg0->unk10.vy;
                            }
                            D_800EF2D0[D_801EEBD0].pos.vz = arg0->unk10.vz - (s16)(time * 1000 / 6 - 1000);
                        }
                    }
                }
            }
        }
    }
    if (arg0->unkC == 65) {
        func_800BFE1C(D_801EEBC8->anims->parts);
    }
    if (arg0->unkC >= 77) {
        func_800C6DB4(0x800 - ((arg0->unkC - 77) << 8), 0);
    }
    arg0->unkC++;
    if (arg0->unkC < 86) {
        return 0;
    }
    func_800C6DB4(0, 0);
    D_800EF2D0[D_801EEBD0].pos = arg0->unk10;
    return 2;
}

static s32 func_801B74D8(D_801EFA18_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801EFA28, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

static s32 func_801B7530(D_801EFA18_Node *arg0) {
    D_801EFA18_Node *task;
    s32 count;

    D_801EFA2C = (arg0->unkC & 1) ? D_801EFA28 + 0x10000 : D_801EFA28;
    count = func_800B2B68(&D_801EFA18);
    if (count == 0) {
        task = func_800B2A84(&D_801EEBF8, func_801B74D8);
        task->unkC = 0;
        task->unkE = 0;
    }
    arg0->unkC++;
    return (count == 0) * 2;
}
