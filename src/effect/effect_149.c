/**
 * @file effect_149.c
 * @brief Ultima
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/lib/emit_mode.h"
#include "peripherals/vibration.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"

extern void *D_801DD608;

extern func_800B2A84_List D_801DD5F4;

extern func_800B2A84_List D_801DC7D4;

extern u8 *D_801DD604;

#define D_801A49DC_HALF 0xC000

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801DC7D4_Node;

static s32 func_801A4540(D_801DC7D4_Node *arg0);

#define D_801DC7B4_COUNT 2
#define D_801DC7E4_COUNT 100
#define D_801DD614_COUNT 100
#define D_801DE8E4_COUNT 120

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
} D_801DC7E4_Node; /* 0x24 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801DD614_Entry; /* 0x18 */

#define D_801DD614_UNK0_FLAG_1 0x1
#define D_801DD614_UNK0_FLAG_2 0x2
#define D_801DD614_UNK0_FLAG_4 0x4
#define D_801DD614_UNK0_FLAG_8 0x8

#define D_801DDF74_UNK0_FLAG_1 0x1

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u8 pad04[0x18 - 0x04];
} D_801DF424_Entry; /* 0x18 */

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
    /** 0x7C */ u32 unk7C;
} func_801A0DC4_arg0; /* 0x80 */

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
    /** 0x30 */ u32 unk30;
} func_801A0188_packet; /* 0x34 */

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
    /** 0x3C */ u32 unk3C;
} func_801A0788_packet; /* 0x40 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
} func_801A1034_work; /* 0x10 */

typedef struct {
    /** 0x00 */ u8 pad00[0x08 - 0x00];
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ MATRIX unk28;
    /** 0x48 */ VECTOR unk48;
    /** 0x58 */ VECTOR unk58;
    /** 0x68 */ VECTOR unk68;
    /** 0x78 */ VECTOR unk78;
} func_801A1470_work; /* 0x88 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ u8 pad10[0x18 - 0x10];
    /** 0x18 */ MATRIX unk18;
    /** 0x38 */ MATRIX unk38;
    /** 0x58 */ VECTOR unk58;
    /** 0x68 */ VECTOR unk68;
    /** 0x78 */ VECTOR unk78;
    /** 0x88 */ VECTOR unk88;
} func_801A1A38_work; /* 0x98 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ MATRIX unk10;
    /** 0x30 */ MATRIX unk30;
    /** 0x50 */ VECTOR unk50;
    /** 0x60 */ VECTOR unk60;
    /** 0x70 */ VECTOR unk70;
    /** 0x80 */ VECTOR unk80;
    /** 0x90 */ VECTOR unk90;
} func_801A1F84_work; /* 0xA0 */

extern u8 D_801A4634[];
extern u8 D_801A49DC[];
extern BattleSpriteAnim D_801D59FC;
extern BattleSpriteAnim D_801D5C0C;
extern BattleSpriteAnim D_801D5E88;
extern s32 D_801D6054[];
extern s32 D_801D7B24[];
extern s32 D_801D9774[];
extern SVECTOR D_801D977C[];
extern SVECTOR D_801DA464[];
extern s32 D_801DA824[];
extern s32 D_801DB0D4[];
extern s32 D_801DB494[];
extern u8 D_801DC38C[];
extern u8 D_801DC4A0[];
extern u8 D_801DC5D4[];
extern s32 D_801DC764[];
extern EffectAnimSet *D_801DC7A4;
extern s32 D_801DC7A8;
extern s32 D_801DC7AC;
extern D_801DC7D4_Node D_801DC7B4[D_801DC7B4_COUNT];
extern D_801DC7E4_Node D_801DC7E4[D_801DC7E4_COUNT];
extern D_801DD614_Entry D_801DD614[D_801DD614_COUNT];
extern D_801DD614_Entry D_801DDF74[D_801DD614_COUNT];
extern s32 D_801DE8D4;
extern SVECTOR D_801DE8E4[][D_801DE8E4_COUNT];
extern D_801DF424_Entry D_801DF424[D_800EF2D0_COUNT];
extern s32 D_801DF4CC;

static void func_801A1010(MATRIX *arg0);
static s32 func_801A4598(D_801DC7D4_Node *arg0);
static void func_801A3BE0(SubEntry *arg0, s32 arg1, SVECTOR *arg2);
static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0);
static void *func_801A0130(func_801A0DC4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
static void *func_801A015C(func_801A0DC4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
static void *func_801A075C(func_801A0DC4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
static void *func_801A0188(func_801A0DC4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
static void *func_801A0788(func_801A0DC4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
static void *func_801A0DC4(func_801A0DC4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
static s32 func_801A1034(D_801DC7E4_Node *arg0);
static s32 func_801A1470(D_801DC7E4_Node *arg0);
static s32 func_801A1A38(D_801DC7E4_Node *arg0);
s32 func_801A1F84(D_801DC7E4_Node *arg0);
static s32 func_801A2504(D_801DC7E4_Node *arg0);
static s32 func_801A26B4(D_801DC7E4_Node *arg0);
static s32 func_801A28EC(D_801DC7E4_Node *arg0);
static s32 func_801A2BAC(D_801DC7E4_Node *arg0);
static s32 func_801A301C(D_801DC7E4_Node *arg0);
static s32 func_801A34CC(D_801DC7E4_Node *arg0);
static s32 func_801A3748(D_801DC7E4_Node *arg0);
static void func_801A39DC(s32 arg0, s32 arg1);
static void func_801A3AD0(s32 arg0, s32 arg1);
static s32 func_801A3D74(D_801DC7E4_Node *arg0);

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801DC7D4_Node *head;
    D_801DC7E4_Node *task;
    s32 i;

    D_801DD604 = D_801A49DC;
    D_801DC7A4 = arg0;
    D_801DC7A8 = arg0->anims->parts->half[0].unk0;
    D_801DC7AC = arg0->slot;
    func_800B2A00(&D_801DC7D4, D_801DC7B4, sizeof(D_801DC7D4_Node), D_801DC7B4_COUNT);
    head = func_800B2A84(&D_801DC7D4, func_801A4598);
    head->unkC = 0;
    func_800B2A00(&D_801DD5F4, D_801DC7E4, sizeof(D_801DC7E4_Node), D_801DC7E4_COUNT);
    task = func_800B2A84(&D_801DD5F4, func_801A3D74);
    task->unkC = 0;
    task->unkE = 0;
    for (i = 0; i < D_801DD614_COUNT; i++) {
        D_801DD614[i].unk0 = 0;
    }
    for (i = 0; i < D_801DD614_COUNT; i++) {
        D_801DDF74[i].unk0 = 0;
    }
    func_800BD594();
    func_800C3BE0(D_801A4634);
    func_800BB084(D_801A49DC);
    return &D_801DC7D4;
}

static void *func_801A0130(func_801A0DC4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    s32 *cursor = arg0->unk24;
    s32 count = *cursor++;

    // after the count, the list at unk24 holds EffectEmitTri records
    arg0->unk24 = (s32 *)((EffectEmitTri *)cursor + count);
    return arg3;
}

static void *func_801A015C(func_801A0DC4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    s32 *cursor = arg0->unk24;
    s32 count = *cursor++;

    // after the count, the list at unk24 holds EffectEmitQuad records
    arg0->unk24 = (s32 *)((EffectEmitQuad *)cursor + count);
    return arg3;
}

static void *func_801A0188(func_801A0DC4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitTexQuad *quad;
    func_801A0188_packet *prim;
    s32 *cursor;
    s32 *verts;
    u32 uv;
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
    // after the count, the list at unk24 holds EffectEmitTexQuad records
    quad = (EffectEmitTexQuad *)arg0->unk24;
    for (i = 0; i < count; i++, quad++) {
        gte_ldv3(&verts[quad->idx0], &verts[quad->idx1], &verts[quad->idx2]);
        gte_rtpt();
        setlen(prim, 12);
        prim->unk8 = quad->colour | EFFECT_PRIM_CODE(2);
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
            reject = 0;
            gte_stopz(&arg0->unk28);
            if (arg0->unk28 >= 0 || (arg0->unk20 & EFFECT_EMIT_TWO_SIDED)) {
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
                    prim->unk30 = arg0->unk7C;
                    // The match needs the depth in the same variable as the clip codes.
                    reject = (arg0->unk30 >> arg2) - 1;
                    if (reject < 0) {
                        reject = 0;
                    }
                    addPrim(&arg1[reject], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk24 = (s32 *)quad;
    return prim;
}

static void *func_801A075C(func_801A0DC4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    s32 *cursor = arg0->unk24;
    s32 count = *cursor++;

    // after the count, the list at unk24 holds EffectEmitGouraudQuad records
    arg0->unk24 = (s32 *)((EffectEmitGouraudQuad *)cursor + count);
    return arg3;
}

static void *func_801A0788(func_801A0DC4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudTexQuad *quad;
    func_801A0788_packet *prim;
    s32 *cursor;
    s32 *verts;
    u32 uv;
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
    // after the count, the list at unk24 holds EffectEmitGouraudTexQuad records
    quad = (EffectEmitGouraudTexQuad *)arg0->unk24;
    for (i = 0; i < count; i++, quad++) {
        gte_ldv3(&verts[quad->idx0], &verts[quad->idx1], &verts[quad->idx2]);
        gte_rtpt();
        setlen(prim, 15);
        prim->unk8 = quad->colour0 | EFFECT_PRIM_CODE(2);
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
            reject = 0;
            gte_stopz(&arg0->unk28);
            if (arg0->unk28 >= 0 || (arg0->unk20 & EFFECT_EMIT_G_TWO_SIDED)) {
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
                    prim->unk3C = arg0->unk7C;
                    // The match needs the depth in the same variable as the clip codes.
                    reject = (arg0->unk30 >> arg2) - 1;
                    if (reject < 0) {
                        reject = 0;
                    }
                    addPrim(&arg1[reject], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk24 = (s32 *)quad;
    return prim;
}

static void *func_801A0DC4(func_801A0DC4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    RECT rect;

    arg0->unk4 = arg0->unk0 + 2;
    arg0->unk24 = (s32 *)((u8 *)arg0->unk0 + arg0->unk0[0]); // the first word is an offset in bytes
    rect.x = rect.y = 0;
    rect.w = rect.h = 0;
    arg0->unk74 = _get_tw(&arg0->unk18);
    arg0->unk78 = _get_tw(&rect);
    arg0->unk7C = _get_mode(0, 1, 0x20);
    arg0->unk6C = arg0->unk10 % arg0->unk18.w;
    arg0->unk70 = arg0->unk14 % arg0->unk18.h;
    gte_SetFarColor(arg0->unk8.cv.r, arg0->unk8.cv.g, arg0->unk8.cv.b);
    arg3 = func_801A0130(arg0, arg1, arg2, arg3);
    arg3 = func_801A015C(arg0, arg1, arg2, arg3);
    arg0->unk24++;
    arg3 = func_801A0188(arg0, arg1, arg2, arg3);
    arg0->unk24++;
    arg3 = func_801A075C(arg0, arg1, arg2, arg3);
    arg0->unk24++;
    return func_801A0788(arg0, arg1, arg2, arg3);
}

static void func_801A1010(MATRIX *arg0) {
    // The first eight elements are cleared as four packed words.
    *(s32 *)&arg0->m[0][0] = *(s32 *)&arg0->m[0][2] = *(s32 *)&arg0->m[1][1] = *(s32 *)&arg0->m[2][0] = 0;
    arg0->m[0][0] = arg0->m[1][1] = arg0->m[2][2] = ONE;
}

static s32 func_801A1034(D_801DC7E4_Node *arg0) {
    BattleSpritePrim *prim;
    func_801A1034_work *work;
    s32 angle;
    s32 active;
    s32 i;
    s32 j; // the first loop's radius too: the match needs one variable for both

    prim = func_800B3698(sizeof(BattleSpritePrim));
    work = func_800B3698(sizeof(func_801A1034_work));
    prim->anim = &D_801D5C0C;
    prim->flags = 0;
    work->unk0 = arg0->unk10;
    active = 0;
    for (i = 0; i < D_801DD614_COUNT; i++) {
        if (D_801DD614[i].unk0 & D_801DD614_UNK0_FLAG_1) {
            prim->frame = D_801DD614[i].unk4 / 3;
            angle = D_801DD614[i].unk10.vx;
            j = D_801DD614[i].unk8.vx;
            work->unk8.vx = work->unk0.vx + (j * rcos(angle) >> 12);
            work->unk8.vy = D_801DD614[i].unk8.vy + (D_801DD614[i].unk8.vz * rsin(angle * 2) >> 12);
            work->unk8.vz = work->unk0.vz + (j * rsin(angle) >> 12);
            func_800C96E4(&work->unk8, D_801DD614[i].unk6, -(D_801DD614[i].unk6 >> 4));
            D_801DD608 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801DD608);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801DD614[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801DD614[i].unk0 = 0;
                } else {
                    active++;
                    D_801DD614[i].unk10.vx += D_801DD614[i].unk10.vz;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_801A1034_work));
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 21) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < D_801DD614_COUNT; j++) {
                if (D_801DD614[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801DD614_COUNT) {
                break;
            }
            D_801DD614[j].unk0 = D_801DD614_UNK0_FLAG_1;
            D_801DD614[j].unk4 = 0;
            D_801DD614[j].unk6 = rand() % 1280 + 0x300;
            D_801DD614[j].unk8.vx = rand() % 5000 + 900;
            D_801DD614[j].unk8.vy = -(rand() % 2000 + 300);
            D_801DD614[j].unk8.vz = rand() % 300 + 30;
            D_801DD614[j].unk10.vx = rand() % 4096;
            D_801DD614[j].unk10.vy = 0;
            D_801DD614[j].unk10.vz = rand() % 30 + 10;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 24 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A1470(D_801DC7E4_Node *arg0) {
    BattleEffectPrim *prim;
    func_801A1470_work *work;
    VECTOR dir;
    s32 active;
    s32 amount;
    s32 count;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleEffectPrim));
    work = func_800B3698(sizeof(func_801A1470_work));
    active = 0;
    prim->dispatch = D_801DB494;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    prim->unk08.word = 0;
    work->unk58.vx = 0;
    work->unk58.vy = -ONE;
    work->unk58.vz = 0;
    for (i = 0; i < D_801DD614_COUNT; i++) {
        if (D_801DD614[i].unk0 & D_801DD614_UNK0_FLAG_2) {
            func_801A1010(&work->unk8);
            work->unk8.t[0] = D_801DD614[i].unk8.vx;
            work->unk8.t[1] = D_801DD614[i].unk8.vy;
            work->unk8.t[2] = D_801DD614[i].unk8.vz;
            work->unk68.vx = D_801DD614[i].unk10.vx;
            work->unk68.vy = D_801DD614[i].unk10.vy;
            work->unk68.vz = D_801DD614[i].unk10.vz;
            VectorNormal(&work->unk68, &work->unk68);
            func_800C6F88(func_800C6EAC(&work->unk58, &work->unk68, &work->unk78), &work->unk28, &work->unk78);
            MulMatrix2(&work->unk28, &work->unk8);
            work->unk48.vx = work->unk48.vz = ONE;
            work->unk48.vy = D_801DD614[i].unk6;
            ScaleMatrix(&work->unk8, &work->unk48);
            CompMatrix(&D_800F02C8, &work->unk8, &work->unk8);
            SetRotMatrix(&work->unk8);
            SetTransMatrix(&work->unk8);
            if (D_801DD614[i].unk4 >= 4) {
                prim->depth = (D_801DD614[i].unk4 - 4) << 10;
                prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
            }
            D_801DD608 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801DD608);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801DD614[i].unk4++;
                if (D_801DD614[i].unk4 < 8) {
                    active++;
                    D_801DD614[i].unk6 -= D_801DD614[i].unk6 >> 3;
                    D_801DD614[i].unk8.vx += D_801DD614[i].unk10.vx;
                    D_801DD614[i].unk8.vy += D_801DD614[i].unk10.vy;
                    D_801DD614[i].unk8.vz += D_801DD614[i].unk10.vz;
                    D_801DD614[i].unk10.vx -= D_801DD614[i].unk10.vx >> 3;
                    D_801DD614[i].unk10.vy -= D_801DD614[i].unk10.vy >> 3;
                    D_801DD614[i].unk10.vz -= D_801DD614[i].unk10.vz >> 3;
                } else {
                    D_801DD614[i].unk0 = 0;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_801A1470_work));
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 71) {
        count = arg0->unkC / 16 + 1;
        for (i = 0; i < count; i++) {
            for (j = 0; j < D_801DD614_COUNT; j++) {
                if (D_801DD614[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801DD614_COUNT) {
                break;
            }
            D_801DD614[j].unk0 = D_801DD614_UNK0_FLAG_2;
            D_801DD614[j].unk4 = 0;
            D_801DD614[j].unk6 = rand() % 3584 + ONE;
            D_801DD614[j].unk8 = arg0->unk10;
            dir.vx = rand() % 4096 - 0x800;
            dir.vy = rand() % 4096 - 0x800;
            dir.vz = rand() % 4096 - 0x800;
            VectorNormal(&dir, &dir);
            amount = rand() % 5000 + 2000;
            D_801DD614[j].unk8.vx += amount * dir.vx >> 12;
            D_801DD614[j].unk8.vy += amount * dir.vy >> 12;
            D_801DD614[j].unk8.vz += amount * dir.vz >> 12;
            amount = rand() % 210 + 120;
            D_801DD614[j].unk10.vx = -amount * dir.vx >> 12;
            D_801DD614[j].unk10.vy = -amount * dir.vy >> 12;
            D_801DD614[j].unk10.vz = -amount * dir.vz >> 12;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 8 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A1A38(D_801DC7E4_Node *arg0) {
    BattleEffectPrim *prim;
    func_801A1A38_work *work;
    s32 active;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleEffectPrim));
    work = func_800B3698(sizeof(func_801A1A38_work));
    prim->dispatch = D_801DB0D4;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    work->unk8 = arg0->unk10;
    work->unk68.vx = 0;
    work->unk68.vy = -ONE;
    work->unk68.vz = 0;
    active = 0;
    for (i = 0; i < D_801DD614_COUNT; i++) {
        if (D_801DD614[i].unk0 & D_801DD614_UNK0_FLAG_4) {
            func_801A1010(&work->unk18);
            work->unk18.t[0] = work->unk8.vx;
            work->unk18.t[1] = work->unk8.vy;
            work->unk18.t[2] = work->unk8.vz;
            work->unk78.vx = D_801DD614[i].unk8.vx;
            work->unk78.vy = D_801DD614[i].unk8.vy;
            work->unk78.vz = D_801DD614[i].unk8.vz;
            func_800C6F88(func_800C6EAC(&work->unk68, &work->unk78, &work->unk88), &work->unk38, &work->unk88);
            MulMatrix2(&work->unk38, &work->unk18);
            work->unk88.vx ^= work->unk88.vz;
            work->unk88.vz ^= work->unk88.vx;
            work->unk88.vx ^= work->unk88.vz;
            func_800C6F88(D_801DD614[i].unk8.pad, &work->unk38, &work->unk88);
            MulMatrix2(&work->unk38, &work->unk18);
            work->unk58.vx = work->unk58.vz = work->unk58.vy = D_801DD614[i].unk6;
            ScaleMatrix(&work->unk18, &work->unk58);
            CompMatrix(&D_800F02C8, &work->unk18, &work->unk18);
            SetRotMatrix(&work->unk18);
            SetTransMatrix(&work->unk18);
            if (D_801DD614[i].unk4 < 6) {
                prim->depth = ONE - D_801DD614[i].unk4 * 682;
                prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
            } else if (D_801DD614[i].unk4 >= 10) {
                prim->depth = (D_801DD614[i].unk4 - 10) * 682;
                prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
            }
            D_801DD608 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801DD608);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801DD614[i].unk4++;
                if (D_801DD614[i].unk4 < 16) {
                    active++;
                    D_801DD614[i].unk8.pad += D_801DD614[i].unk10.pad;
                    D_801DD614[i].unk6 += D_801DD614[i].unk6 / 6;
                } else {
                    D_801DD614[i].unk0 = 0;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_801A1A38_work));
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    work->unk68.vx = 0;
    work->unk68.vy = 0;
    work->unk68.vz = -ONE;
    work->unk78.vx = D_800E3D70.vx - work->unk8.vx;
    work->unk78.vy = D_800E3D70.vy - work->unk8.vy;
    work->unk78.vz = D_800E3D70.vz - work->unk8.vz;
    VectorNormal(&work->unk78, &work->unk78);
    if (arg0->unkC >= 0 && arg0->unkC < 41) {
        for (i = 0; i < 1; i++) {
            for (j = 0; j < D_801DD614_COUNT; j++) {
                if (D_801DD614[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801DD614_COUNT) {
                break;
            }
            D_801DD614[j].unk0 = D_801DD614_UNK0_FLAG_4;
            D_801DD614[j].unk4 = 0;
            D_801DD614[j].unk6 = rand() % 1024 + 0x500;
            work->unk0.vx = rand() % 4096 - 0x800;
            work->unk0.vy = rand() % 4096 - 0x800;
            work->unk0.vz = rand() % 4096 - 0x800;
            VectorNormalSS(&work->unk0, &D_801DD614[j].unk8);
            D_801DD614[j].unk8.pad = rand() % 4096;
            D_801DD614[j].unk10.pad = rand() % 30 + 10;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 16 || active != 0) {
        return 0;
    }
    return 2;
}

#ifdef NON_MATCHING
s32 func_801A1F84(D_801DC7E4_Node *arg0) {
    BattleEffectPrim *prim;
    func_801A1F84_work *work;
    s32 active;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleEffectPrim));
    work = func_800B3698(sizeof(func_801A1F84_work));
    prim->dispatch = D_801DB0D4;
    prim->unk08.word = 0;
    work->unk8 = arg0->unk10;
    work->unk60.vx = 0;
    work->unk60.vy = -ONE;
    work->unk60.vz = 0;
    work->unk90.vx = 0;
    work->unk90.vy = 0;
    work->unk90.vz = -ONE;
    work->unk90.vx = D_800E3D70.vx - work->unk8.vx;
    work->unk90.vy = D_800E3D70.vy - work->unk8.vy;
    work->unk90.vz = D_800E3D70.vz - work->unk8.vz;
    VectorNormal(&work->unk90, &work->unk90);
    active = 0;
    for (i = 0; i < D_801DD614_COUNT; i++) {
        if (D_801DD614[i].unk0 & D_801DD614_UNK0_FLAG_4) {
            func_801A1010(&work->unk10);
            work->unk10.t[0] = work->unk8.vx;
            work->unk10.t[1] = work->unk8.vy;
            work->unk10.t[2] = work->unk8.vz;
            work->unk70.vx = D_801DD614[i].unk8.vx;
            work->unk70.vy = D_801DD614[i].unk8.vy;
            work->unk70.vz = D_801DD614[i].unk8.vz;
            func_800C6F88(func_800C6EAC(&work->unk60, &work->unk70, &work->unk80), &work->unk30, &work->unk80);
            MulMatrix2(&work->unk30, &work->unk10);
            func_800C6F88(D_801DD614[i].unk8.pad, &work->unk30, &work->unk90);
            MulMatrix2(&work->unk30, &work->unk10);
            work->unk50.vx = work->unk50.vz = work->unk50.vy = D_801DD614[i].unk6;
            ScaleMatrix(&work->unk10, &work->unk50);
            CompMatrix(&D_800F02C8, &work->unk10, &work->unk10);
            SetRotMatrix(&work->unk10);
            SetTransMatrix(&work->unk10);
            prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
            if (D_801DD614[i].unk4 < 6) {
                prim->depth = ONE - D_801DD614[i].unk4 * 682;
                prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
            } else if (D_801DD614[i].unk4 >= 10) {
                prim->depth = (D_801DD614[i].unk4 - 10) * 682;
                prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
            }
            D_801DD608 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801DD608);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801DD614[i].unk4++;
                if (D_801DD614[i].unk4 < 16) {
                    active++;
                    D_801DD614[i].unk8.pad += D_801DD614[i].unk10.pad;
                    D_801DD614[i].unk6 += D_801DD614[i].unk6 / 6;
                } else {
                    D_801DD614[i].unk0 = 0;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_801A1F84_work));
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    work->unk60.vx = 0;
    work->unk60.vy = 0;
    work->unk60.vz = -ONE;
    func_800C6F88(func_800C6EAC(&work->unk60, &work->unk90, &work->unk80), &work->unk10, &work->unk80);
    if (arg0->unkC >= 0 && arg0->unkC < 41) {
        for (i = 0; i < 1; i++) {
            for (j = 0; j < D_801DD614_COUNT; j++) {
                if (D_801DD614[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801DD614_COUNT) {
                break;
            }
            D_801DD614[j].unk0 = D_801DD614_UNK0_FLAG_4;
            D_801DD614[j].unk4 = 0;
            D_801DD614[j].unk6 = rand() % 1024 + 0x500;
            work->unk0.vx = rand() % 4096 - 0x800;
            work->unk0.vy = rand() % 4096 - 0x800;
            work->unk0.vz = rand() % 512 - 0x100;
            VectorNormalSS(&work->unk0, &work->unk0);
            ApplyMatrixSV(&work->unk10, &work->unk0, &D_801DD614[j].unk8);
            D_801DD614[j].unk8.pad = rand() % 4096;
            D_801DD614[j].unk10.pad = rand() % 30 + 10;
            if (D_801DD614[j].unk8.pad & 1) {
                D_801DD614[j].unk10.pad = -D_801DD614[j].unk10.pad;
            }
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 16 || active != 0) {
        return 0;
    }
    return 2;
}
#else
INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A1F84);
#endif

static s32 func_801A2504(D_801DC7E4_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR unused; // the original's stack frame has room for it
    MATRIX *view;
    BattleEffectPrim *prim;

    view = func_800C96E4(&arg0->unk10, arg0->unk1C, 0);
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &m);
    MulMatrix2(view, &m);
    SetRotMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801DA824;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 91) {
        prim->depth = (arg0->unkC - 91) << 10;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801DD608 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 13, (s32)D_801DD608);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1C += arg0->unk1E;
    if (arg0->unk1C < 0) {
        arg0->unk1C = 0x7FFF;
    }
    if (arg0->unkC < 34) {
        arg0->unk1E += arg0->unk1E >> 5;
    } else {
        arg0->unk1E += arg0->unk1E / 12;
    }
    arg0->unkC++;
    return (arg0->unkC > 94) * 2;
}

static s32 func_801A26B4(D_801DC7E4_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;
    func_801A0DC4_arg0 *mesh;

    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    D_801DE8D4 = scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801D6054;
    prim->unk08.word = 0xCEE8CE;
    prim->flags = 0;
    prim->depth = D_801DC764[arg0->unkC & 0xF];
    prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    D_801DD608 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801DD608);
    func_800B36B8(sizeof(BattleEffectPrim));
    mesh = func_800B3698(sizeof(func_801A0DC4_arg0));
    mesh->unk0 = D_801D7B24;
    mesh->unk8.word = 0;
    mesh->unk20 = 0;
    if (arg0->unkC >= 54) {
        mesh->unkC = (arg0->unkC - 54) << 9;
        mesh->unk20 |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
    }
    setRECT(&mesh->unk18, 64, 128, 64, 128);
    mesh->unk10 = 0;
    mesh->unk14 = arg0->unkC * 8;
    D_801DD608 = func_801A0DC4(mesh, D_800FA5E8->ot, 2, D_801DD608);
    func_800B36B8(sizeof(func_801A0DC4_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 20;
    arg0->unkC++;
    return (arg0->unkC > 61) * 2;
}

static s32 func_801A28EC(D_801DC7E4_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;
    SVECTOR *from;
    SVECTOR *to;
    s32 blend;
    s32 row;
    s32 i;

    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = D_801DE8D4;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801D9774;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    if (arg0->unkC < 4) {
        prim->depth = ONE - (arg0->unkC << 10);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    } else if (arg0->unkC >= 32) {
        prim->depth = (arg0->unkC - 32) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    blend = rsin((arg0->unkC << 10) / 40);
    row = arg0->unkE;
    from = D_801D977C;
    to = D_801DA464;
    for (i = 0; i < D_801DE8E4_COUNT; i++, from++, to++) {
        D_801DE8E4[row][i].vx = from->vx + ((to->vx - from->vx) * blend >> 12);
        D_801DE8E4[row][i].vy = from->vy + ((to->vy - from->vy) * blend >> 12);
        D_801DE8E4[row][i].vz = from->vz + ((to->vz - from->vz) * blend >> 12);
    }
    prim->unk04 = (s32 *)D_801DE8E4[row];
    D_801DD608 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801DD608);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1A -= arg0->unk1A >> 4;
    arg0->unkC++;
    return (arg0->unkC > 39) * 2;
}

static s32 func_801A2BAC(D_801DC7E4_Node *arg0) {
    BattleSpritePrim *prim;
    VECTOR dir;
    s32 amount;
    s32 count;
    s32 base;
    s32 active;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801D59FC;
    prim->flags = 0;
    for (i = 0; i < D_801DD614_COUNT; i++) {
        if (D_801DD614[i].unk0 & D_801DD614_UNK0_FLAG_8) {
            prim->frame = D_801DD614[i].unk4;
            func_800C96E4(&D_801DD614[i].unk8, D_801DD614[i].unk6, -(D_801DD614[i].unk6 >> 4));
            D_801DD608 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801DD608);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801DD614[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801DD614[i].unk0 = 0;
                } else {
                    active++;
                    D_801DD614[i].unk8.vx += D_801DD614[i].unk10.vx;
                    D_801DD614[i].unk8.vy += D_801DD614[i].unk10.vy;
                    D_801DD614[i].unk8.vz += D_801DD614[i].unk10.vz;
                    D_801DD614[i].unk10.vx -= D_801DD614[i].unk10.vx >> 4;
                    D_801DD614[i].unk10.vy -= D_801DD614[i].unk10.vy >> 3;
                    D_801DD614[i].unk10.vz -= D_801DD614[i].unk10.vz >> 4;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 51) {
        base = D_801DE8D4 * 1025 >> 12;
        count = arg0->unkC / 14 + 5;
        for (i = 0; i < count; i++) {
            for (j = 0; j < D_801DD614_COUNT; j++) {
                if (D_801DD614[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801DD614_COUNT) {
                break;
            }
            D_801DD614[j].unk0 = D_801DD614_UNK0_FLAG_8;
            D_801DD614[j].unk4 = 0;
            D_801DD614[j].unk6 = rand() % 2048 + (s16)(arg0->unkC * 32 + 0x800);
            amount = rand() % 4096;
            dir.vx = rcos(amount);
            dir.vz = rsin(amount);
            amount = base + rand() % 400 - 200;
            D_801DD614[j].unk8 = arg0->unk10;
            D_801DD614[j].unk8.vx += amount * dir.vx >> 12;
            D_801DD614[j].unk8.vz += amount * dir.vz >> 12;
            amount = rand() % 100 + 80;
            D_801DD614[j].unk10.vx = amount * dir.vx >> 12;
            D_801DD614[j].unk10.vy = -(rand() % 80 + 50);
            D_801DD614[j].unk10.vz = amount * dir.vz >> 12;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 16 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A301C(D_801DC7E4_Node *arg0) {
    BattleSpritePrim *prim;
    VECTOR dir;
    s32 amount;
    s32 base;
    s32 active;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801D5E88;
    prim->clutRow[1] = 0;
    prim->flags = BATTLE_SPRITE_FLAG_KEEP_CLUT1;
    for (i = 0; i < D_801DD614_COUNT; i++) {
        if (D_801DDF74[i].unk0 & D_801DDF74_UNK0_FLAG_1) {
            prim->frame = D_801DDF74[i].unk4 << 1;
            func_800C96E4(&D_801DDF74[i].unk8, D_801DDF74[i].unk6, -(D_801DDF74[i].unk6 >> 4));
            D_801DD608 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801DD608);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801DDF74[i].unk4++;
                if (D_801DDF74[i].unk4 >= 16) {
                    D_801DDF74[i].unk0 = 0;
                } else {
                    active++;
                    D_801DDF74[i].unk8.vx += D_801DDF74[i].unk10.vx;
                    D_801DDF74[i].unk8.vy += D_801DDF74[i].unk10.vy;
                    D_801DDF74[i].unk8.vz += D_801DDF74[i].unk10.vz;
                    D_801DDF74[i].unk10.vx -= D_801DDF74[i].unk10.vx >> 2;
                    D_801DDF74[i].unk10.vy -= D_801DDF74[i].unk10.vy >> 3;
                    D_801DDF74[i].unk10.vz -= D_801DDF74[i].unk10.vz >> 2;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 52) {
        base = D_801DE8D4 * 1025 >> 12;
        for (i = 0; i < 7; i++) {
            for (j = 0; j < D_801DD614_COUNT; j++) {
                if (D_801DDF74[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801DD614_COUNT) {
                break;
            }
            D_801DDF74[j].unk0 = D_801DDF74_UNK0_FLAG_1;
            D_801DDF74[j].unk4 = 0;
            D_801DDF74[j].unk6 = rand() % 2048 + (s16)((arg0->unkC << 2) + 0xA00);
            amount = rand() % 4096;
            dir.vx = rcos(amount);
            dir.vz = rsin(amount);
            amount = base + rand() % 600 - 150;
            D_801DDF74[j].unk8 = arg0->unk10;
            D_801DDF74[j].unk8.vx += amount * dir.vx >> 12;
            D_801DDF74[j].unk8.vz += amount * dir.vz >> 12;
            amount = rand() % 360 + 310;
            D_801DDF74[j].unk10.vx = amount * dir.vx >> 12;
            D_801DDF74[j].unk10.vy = -(rand() % 170 + 160);
            D_801DDF74[j].unk10.vz = amount * dir.vz >> 12;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 16 || active != 0) {
        return 0;
    }
    return 2;
}

void func_801A3468(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 1;
    }
}

void func_801A3498(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 0;
    }
}

static s32 func_801A34CC(D_801DC7E4_Node *arg0) {
    u32 colour;
    s32 depth;

    colour = EFFECT_PRIM_CODE(0x32);
    depth = (arg0->unkC << 12) / arg0->unk18;
    gte_SetFarColor(D_800E3E80.r, D_800E3E80.g, D_800E3E80.b);
    gte_ldrgb(&colour);
    gte_lddp(depth);
    gte_dpcs();
    gte_strgb(&D_800EF2D0[arg0->unkE].unk02C);
    gte_SetFarColor(D_800E3D10.r, D_800E3D10.g, D_800E3D10.b);
    colour = 0;
    gte_ldrgb(&colour);
    gte_dpcs();
    gte_strgb(&D_800EF2D0[arg0->unkE].unk028);
    D_800EF2D0[arg0->unkE].unk028.cv.cd = 2;
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        D_800EF2D0[arg0->unkE].flags &= ~BATTLE_SLOT_FLAG_UNK04;
        D_800EF2D0[arg0->unkE].flags |= BATTLE_SLOT_FLAG_UNK800;
    }
    arg0->unkC++;
    if (arg0->unkC < arg0->unk18) {
        return 0;
    }
    *(u32 *)&D_800EF2D0[arg0->unkE].unk028.cv = *(u32 *)&D_800E3D10;
    D_800EF2D0[arg0->unkE].flags &= ~BATTLE_SLOT_FLAG_UNK800;
    D_800EF2D0[arg0->unkE].flags |= arg0->unk1A;
    return 2;
}

static s32 func_801A3748(D_801DC7E4_Node *arg0) {
    u32 colour;
    s32 depth;

    depth = ONE - (arg0->unkC << 12) / arg0->unk18;
    D_800EF2D0[arg0->unkE].unk7 = 0;
    colour = EFFECT_PRIM_CODE(0x32);
    gte_SetFarColor(D_800E3E80.r, D_800E3E80.g, D_800E3E80.b);
    gte_ldrgb(&colour);
    gte_lddp(depth);
    gte_dpcs();
    gte_strgb(&D_800EF2D0[arg0->unkE].unk02C);
    gte_SetFarColor(D_800E3D10.r / 2, D_800E3D10.g / 2, D_800E3D10.b / 2);
    colour = 0;
    gte_ldrgb(&colour);
    gte_dpcs();
    gte_strgb(&D_800EF2D0[arg0->unkE].unk028);
    D_800EF2D0[arg0->unkE].unk028.cv.cd = 2;
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        D_800EF2D0[arg0->unkE].flags |= BATTLE_SLOT_FLAG_UNK800;
    }
    arg0->unkC++;
    if (arg0->unkC < arg0->unk18) {
        return 0;
    }
    D_800EF2D0[arg0->unkE].flags |= BATTLE_SLOT_FLAG_UNK04;
    D_800EF2D0[arg0->unkE].flags &= ~BATTLE_SLOT_FLAG_UNK800;
    D_800EF2D0[arg0->unkE].flags |= arg0->unk1A;
    return 2;
}

static void func_801A39DC(s32 arg0, s32 arg1) {
    D_801DC7E4_Node *task;
    s32 first;
    s32 last;
    s32 i;

    if (arg1 >= 3) {
        first = 0;
        last = 3;
    } else {
        first = 3;
        last = 7;
    }
    for (i = first; i < last; i++) {
        if (D_801DF424[i].unk0 != 0) {
            task = func_800B2A84(&D_801DD5F4, func_801A34CC);
            task->unkC = 0;
            task->unkE = i;
            task->unk18 = arg0;
            task->unk1A = D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK800;
        }
    }
}

static void func_801A3AD0(s32 arg0, s32 arg1) {
    D_801DC7E4_Node *task;
    s32 first;
    s32 last;
    s32 i;

    if (arg1 >= 3) {
        first = 0;
        last = 3;
    } else {
        first = 3;
        last = 7;
    }
    for (i = first; i < last; i++) {
        if (!(D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) || (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK04)) {
            D_801DF424[i].unk0 = 0;
        } else {
            D_801DF424[i].unk0 = 1;
            task = func_800B2A84(&D_801DD5F4, func_801A3748);
            task->unkC = 0;
            task->unkE = i;
            task->unk18 = arg0;
            task->unk1A = D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK800;
        }
    }
}

static void func_801A3BE0(SubEntry *arg0, s32 arg1, SVECTOR *arg2) {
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

static s32 func_801A3D74(D_801DC7E4_Node *arg0) {
    SVECTOR pos;
    D_801DC7E4_Node *task;
    D_801DC7E4_Node *follower;
    s32 next;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_801A3BE0(D_801DC7A4->anims[arg0->unkE].parts, D_801DC7A4->anims[arg0->unkE].unk010, &arg0->unk10);
        arg0->unk10.vy = 0;
        arg0->unk10.pad = -1700;
        arg0->unk20 = D_801DC7A4->anims[arg0->unkE].parts->half[0].unk0;
        arg0->unk22 = 0;
        D_801DF4CC = startVibration(D_801DC38C, 1, 0x80);
    }
    if (arg0->unkC == 1) {
        task = func_800B2A84(&D_801DD5F4, func_801A1034);
        task->unkC = 0;
        task->unk10 = arg0->unk10;
    }
    if (arg0->unkC == 10) {
        task = func_800B2A84(&D_801DD5F4, func_801A1470);
        task->unkC = 0;
        task->unk10 = arg0->unk10;
        task->unk10.vy ^= task->unk10.pad;
        task->unk10.pad ^= task->unk10.vy;
        task->unk10.vy ^= task->unk10.pad;
    }
    if (arg0->unkC == 35) {
        task = func_800B2A84(&D_801DD5F4, func_801A1F84);
        task->unkC = 0;
        task->unk10 = arg0->unk10;
        task->unk10.vy ^= task->unk10.pad;
        task->unk10.pad ^= task->unk10.vy;
        task->unk10.vy ^= task->unk10.pad;
    }
    if (arg0->unkC == 1) {
        task = func_800B2A84(&D_801DD5F4, func_801A2504);
        task->unkC = 0;
        task->unk10 = arg0->unk10;
        task->unk10.vy ^= task->unk10.pad;
        task->unk10.pad ^= task->unk10.vy;
        task->unk10.vy ^= task->unk10.pad;
        task->unk18 = rand() % 4096;
        task->unk1A = 40;
        task->unk1C = 0;
        task->unk1E = 12;
        task = func_800B2A84(&D_801DD5F4, func_801A2504);
        task->unkC = 0;
        task->unk10 = arg0->unk10;
        task->unk10.vy ^= task->unk10.pad;
        task->unk10.pad ^= task->unk10.vy;
        task->unk10.vy ^= task->unk10.pad;
        task->unk18 = rand() % 4096;
        task->unk1A = -40;
        task->unk1C = 0;
        task->unk1E = 25;
    }
    if (arg0->unkC == 94) {
        task = func_800B2A84(&D_801DD5F4, func_801A26B4);
        task->unkC = 0;
        task->unk10 = arg0->unk10;
        task->unk18 = rand() % 4096;
        task->unk1C = ONE;
        task->unk1E = 585;
    }
    if (arg0->unkC == 100) {
        task = func_800B2A84(&D_801DD5F4, func_801A28EC);
        task->unkC = 0;
        task->unkE = 0;
        task->unk10 = arg0->unk10;
        task->unk18 = rand() % 4096;
        task->unk1A = 200;
    }
    if (arg0->unkC == 94) {
        task = func_800B2A84(&D_801DD5F4, func_801A2BAC);
        task->unkC = 0;
        task->unk10 = arg0->unk10;
    }
    if (arg0->unkC == 95) {
        task = func_800B2A84(&D_801DD5F4, func_801A301C);
        task->unkC = 0;
        task->unk10 = arg0->unk10;
    }
    if (arg0->unkC == 0) {
        func_801A3AD0(24, arg0->unk20);
    }
    if (arg0->unkC == 160) {
        func_801A39DC(8, arg0->unk20);
    }
    if (arg0->unkE == 0 && arg0->unkC < 25) {
        if (arg0->unkC == 24) {
            func_801A3498();
        } else {
            func_800C6DB4(arg0->unkC * 170, 0);
        }
    } else if (arg0->unkE == D_801DC7A4->anims->unk011 && arg0->unkC >= 160) {
        if (arg0->unkC == 160) {
            func_801A3468();
        } else {
            func_800C6DB4(ONE - ((arg0->unkC - 160) << 9), 0);
        }
    }
    if (arg0->unkC == 91) {
        func_800C6D3C(3, 1, 8, 0xFF);
    }
    if (arg0->unkC == 138) {
        func_800C6D3C(15, 8, 10, 0xFF);
    }
    if (arg0->unkC == 166) {
        func_800C00D8(D_801DC7A4->anims[arg0->unkE].parts, D_801DC7A4->anims[arg0->unkE].unk010);
    }
    if (arg0->unkC == 167) {
        next = arg0->unkE + 1;
        if (D_801DC7A4->anims->unk011 >= next) {
            follower = func_800B2A84(&D_801DD5F4, func_801A3D74);
            follower->unkC = 0;
            follower->unkE = next;
        }
    }
    if (arg0->unkC == 1) {
        func_801A3BE0(D_801DC7A4->anims[arg0->unkE].parts, D_801DC7A4->anims[arg0->unkE].unk010, &pos);
        func_800C4784(D_801DC4A0, 1, &pos);
    }
    if (arg0->unkC == 94) {
        func_801A3BE0(D_801DC7A4->anims[arg0->unkE].parts, D_801DC7A4->anims[arg0->unkE].unk010, &pos);
        func_800C4784(D_801DC5D4, 1, &pos);
    }
    if (arg0->unkC == 165) {
        if (isVibrationPlaying(D_801DF4CC)) {
            stopVibration(D_801DF4CC);
        }
    }
    arg0->unkC++;
    if (arg0->unkC <= 168) {
        return 0;
    }
    if (arg0->unkE == D_801DC7A4->anims->unk011) {
        func_800C6DB4(0, 0);
    }
    return 2;
}

static s32 func_801A4540(D_801DC7D4_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801DD604, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

static s32 func_801A4598(D_801DC7D4_Node *arg0) {
    D_801DC7D4_Node *task;
    s32 count;

    D_801DD608 = (arg0->unkC & 1) ? D_801DD604 + D_801A49DC_HALF : D_801DD604;
    count = func_800B2B68(&D_801DD5F4);
    if (count == 0) {
        task = func_800B2A84(&D_801DC7D4, func_801A4540);
        task->unkC = 0;
        task->unkE = 0;
    }
    arg0->unkC++;
    return (count == 0) * 2;
}
