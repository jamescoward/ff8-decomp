/**
 * @file effect_198.c
 * @brief Shot - Hyper Shot
 */
#include "common.h"
#include "effect/effect_198.h"
#include "effect.h"
#include "effect/lib/emit_mode.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libcd.h"
#include "battle/bc_object14.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object15.h"
#include "psxsdk/libc.h"
#include "effect/lib/emit_common.h"
#include "effect/gte_ldv3_block.h"
#include "effect/gte_func_801ABBD8.h"
#include "battle/bc_object16.h"

extern u8 *D_801D15D4;

extern func_800B2A84_List D_801CF984;

extern EffectAnimSet *D_801CF934;

extern u8 D_801A970C[];

static void func_801A7054(void);

#define D_801D5174_COUNT 5

#define D_801D5174_JOINT_COUNT 4

extern s32 D_801D5494;

extern MATRIX D_801D5414[D_801D5174_JOINT_COUNT];

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ MATRIX unk4[D_801D5174_JOINT_COUNT];
} D_801D5174_Struct; /* 0x84 */

extern D_801D5174_Struct D_801D5174[D_801D5174_COUNT];

extern s32 D_801CF93C;

extern u32 D_801CF920[D_801D5174_COUNT];

static void func_801A3C90(BattleEffectSlot *arg0);

static void func_801A3C08(struct EffectAttachment *arg0, MATRIX *arg1);

static void func_801A3B80(struct EffectAttachment *arg0, MATRIX *arg1);

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801A3C90_work;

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
} D_801D07A4_Node; /* 0x24 */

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
} func_801A3940_unk078;

static void func_801A3888(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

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
} func_801A34DC_arg0;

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
} func_801A34DC_prim;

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
} func_801A1C8C_packet;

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
} func_801A292C_packet;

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
} func_801A2E74_packet;

static func_801A34DC_prim *func_801A1784(func_801A34DC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A34DC_prim *arg3);
static func_801A34DC_prim *func_801A1C8C(func_801A34DC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A34DC_prim *arg3);
static func_801A34DC_prim *func_801A292C(func_801A34DC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A34DC_prim *arg3);
static func_801A34DC_prim *func_801A2E74(func_801A34DC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A34DC_prim *arg3);

#define D_801D8950_COUNT 100

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801CF984_Node; /* 0x10 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801D2BF4_Struct; /* 0x18 */

#define D_801D2BF4_COUNT 200

#define D_801CF944_COUNT 4

#define D_801CF994_COUNT 100

#define D_801D07B4_COUNT 100

extern D_801CF984_Node D_801CF944[D_801CF944_COUNT];

extern D_801D07A4_Node D_801CF994[D_801CF994_COUNT];

extern D_801D07A4_Node D_801D07B4[D_801D07B4_COUNT];

extern D_801D2BF4_Struct D_801D2BF4[D_801D2BF4_COUNT];

extern D_801D2BF4_Struct D_801D3EB4[D_801D2BF4_COUNT];

extern func_800B2A84_List D_801D07A4;

extern func_800B2A84_List D_801D15C4;

extern func_800B3B54_arg2 D_801A7340;

extern struct EffectMesh D_801D2BD4;

#define D_801D15DC_FLAG_1 0x1

#define D_801D15DC_FLAG_2 0x2

#define D_801D15DC_FLAG_4 0x4

extern s32 D_801D15DC;

extern s32 D_801D15E0;

extern s32 D_801D15E4;

extern s32 D_801D15E8;

extern s32 D_801D5498;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 padA;
} func_801A1184_face;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
} func_801A1184_packet;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
} func_801A1458_rec;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
} func_801A1458_packet;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
} func_801A228C_rec;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ s16 x0;
    /** 0x0A */ s16 y0;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ s16 x1;
    /** 0x12 */ s16 y1;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ s16 x2;
    /** 0x1A */ s16 y2;
} func_801A228C_packet;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
} func_801A259C_rec;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ s16 x0;
    /** 0x0A */ s16 y0;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ s16 x1;
    /** 0x12 */ s16 y1;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ s16 x2;
    /** 0x1A */ s16 y2;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ s16 x3;
    /** 0x22 */ s16 y3;
} func_801A259C_packet;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ VECTOR unk8;
    /** 0x18 */ MATRIX unk18;
} D_801D15F4_Entry; /* 0x38 */

typedef struct {
    /** 0x00 */ SVECTOR rot;
    /** 0x08 */ MATRIX m;
    /** 0x28 */ VECTOR dir;
    /** 0x38 */ VECTOR pos;
} func_801A44CC_work; /* 0x48 */

extern BattleSpriteAnim D_801CA32C;
extern BattleSpriteAnim D_801CA53C;
extern BattleSpriteAnim D_801CA6E8;
extern s32 D_801CA87C[];
extern s32 D_801CD214[];
extern s32 D_801CDD1C[];
extern s32 D_801CEA14[];
extern s32 D_801CF34C[];
extern u8 D_801CF7E4[];
extern VECTOR D_801CF900;
extern VECTOR D_801CF910;
extern u8 *D_801D15D8;
extern D_801D15F4_Entry D_801D15F4[];

static func_801A34DC_prim *func_801A1184(func_801A34DC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A34DC_prim *arg3);
static func_801A34DC_prim *func_801A1458(func_801A34DC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A34DC_prim *arg3);
static func_801A34DC_prim *func_801A228C(func_801A34DC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A34DC_prim *arg3);
static func_801A34DC_prim *func_801A259C(func_801A34DC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A34DC_prim *arg3);
static func_801A34DC_prim *func_801A34DC(func_801A34DC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A34DC_prim *arg3);
static s32 func_801A40F4(D_801D07A4_Node *arg0);
static s32 func_801A42D0(D_801D07A4_Node *arg0);
static s32 func_801A44CC(D_801D07A4_Node *arg0);
static s32 func_801A4AD0(D_801D07A4_Node *arg0);
static s32 func_801A4E84(D_801D07A4_Node *arg0);
static s32 func_801A556C(D_801D07A4_Node *arg0);
static s32 func_801A5C28(D_801D07A4_Node *arg0);
static s32 func_801A6288(D_801D07A4_Node *arg0);
static s32 func_801A64AC(D_801D07A4_Node *arg0);
static s32 func_801A726C(D_801CF984_Node *arg0);

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} func_801A6F74_arg0; /* 0x10 */

static s32 func_801A6F74(func_801A6F74_arg0 *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801D15D4 = D_801A970C;
    D_801CF934 = arg0;
    D_801CF93C = arg0->slot;
    func_801A7054();
    return &D_801CF984;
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

static func_801A34DC_prim *func_801A1184(func_801A34DC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A34DC_prim *arg3) {
    s32 *verts;
    func_801A1184_face *face;
    s32 i;
    func_801A1184_packet *packet;
    s32 count;
    s32 clip;

    count = *arg0->unk24;
    face = (func_801A1184_face *)++arg0->unk24;
    verts = arg0->unk4;
    packet = (func_801A1184_packet *)arg3; // the packet buffer holds every kind of packet
    for (i = 0; i < count; i++, face++) {
        gte_ldv3_block(&verts[face->unk4], &verts[face->unk6], &verts[face->unk8]);
        gte_rtpt();
        setlen(packet, 4);
        packet->unk4 = face->unk0;
        if (arg0->unk20 & EFFECT_EMIT_SEMITRANS) {
            packet->unk4 |= EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk20 & EFFECT_EMIT_OPAQUE) {
            packet->unk4 &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&arg0->unk34);
        if (arg0->unk34 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        gte_nclip();
        clip = 0;
        gte_stopz(&arg0->unk28);
        if (arg0->unk28 == 0 || (arg0->unk28 < 0 && !(arg0->unk20 & EFFECT_EMIT_TWO_SIDED))) {
            continue;
        }
        gte_stsxy3(&packet->unk8, &packet->unkC, &packet->unk10);
        gte_avsz3();
        if (packet->unk8 >= EFFECT_EMIT_CLIP_X) {
            clip = EFFECT_CLIP_X0;
        }
        if (packet->unkC >= EFFECT_EMIT_CLIP_X) {
            clip |= EFFECT_CLIP_X1;
        }
        if (packet->unk10 >= EFFECT_EMIT_CLIP_X) {
            clip |= EFFECT_CLIP_X2;
        }
        if (packet->unkA >= EFFECT_EMIT_CLIP_Y) {
            clip |= EFFECT_CLIP_Y0;
        }
        if (packet->unkE >= EFFECT_EMIT_CLIP_Y) {
            clip |= EFFECT_CLIP_Y1;
        }
        if (packet->unk12 >= EFFECT_EMIT_CLIP_Y) {
            clip |= EFFECT_CLIP_Y2;
        }
        if ((clip & EFFECT_CLIP_TRI_X) == EFFECT_CLIP_TRI_X ||
            (clip & EFFECT_CLIP_TRI_Y) == EFFECT_CLIP_TRI_Y) {
            continue;
        }
        gte_stotz(&arg0->unk30);
        if (arg0->unk20 & EFFECT_EMIT_DEPTH_CUE) {
            gte_ldrgb(&packet->unk4);
            gte_lddp(arg0->unkC);
            gte_dpcs();
            gte_strgb(&packet->unk4);
        }
        addPrim(&arg1[arg0->unk30 >> arg2], packet);
        packet++;
    }
    arg0->unk24 = (s32 *)face;
    return (func_801A34DC_prim *)packet;
}

static func_801A34DC_prim *func_801A1458(func_801A34DC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A34DC_prim *arg3) {
    func_801A1458_rec *rec;
    func_801A1458_packet *packet;
    s32 *verts;
    s32 count;
    s32 i;
    s32 clip;

    count = *arg0->unk24;
    rec = (func_801A1458_rec *)++arg0->unk24;
    verts = arg0->unk4;
    packet = (func_801A1458_packet *)arg3; // the packet buffer holds every kind of packet
    for (i = 0; i < count; i++, rec++) {
        gte_ldv3(&verts[rec->unk4], &verts[rec->unk6], &verts[rec->unk8]);
        gte_rtpt();
        setlen(packet, 5);
        packet->unk4 = rec->unk0;
        if (arg0->unk20 & EFFECT_EMIT_SEMITRANS) {
            packet->unk4 |= EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk20 & EFFECT_EMIT_OPAQUE) {
            packet->unk4 &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&arg0->unk34);
        if (arg0->unk34 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        gte_nclip();
        clip = 0;
        gte_stopz(&arg0->unk28);
        if (arg0->unk28 == 0 || (arg0->unk28 < 0 && !(arg0->unk20 & EFFECT_EMIT_TWO_SIDED))) {
            continue;
        }
        gte_stsxy3(&packet->unk8, &packet->unkC, &packet->unk10);
        gte_ldv0(&verts[rec->unkA]);
        gte_rtps();
        if (packet->unk8 >= EFFECT_EMIT_CLIP_X) {
            clip = EFFECT_CLIP_X0;
        }
        if (packet->unkC >= EFFECT_EMIT_CLIP_X) {
            clip |= EFFECT_CLIP_X1;
        }
        if (packet->unk10 >= EFFECT_EMIT_CLIP_X) {
            clip |= EFFECT_CLIP_X2;
        }
        if (packet->unkA >= EFFECT_EMIT_CLIP_Y) {
            clip |= EFFECT_CLIP_Y0;
        }
        if (packet->unkE >= EFFECT_EMIT_CLIP_Y) {
            clip |= EFFECT_CLIP_Y1;
        }
        if (packet->unk12 >= EFFECT_EMIT_CLIP_Y) {
            clip |= EFFECT_CLIP_Y2;
        }
        gte_stsxy(&packet->unk14);
        gte_avsz4();
        if (packet->unk14 >= EFFECT_EMIT_CLIP_X) {
            clip |= EFFECT_CLIP_X3;
        }
        if (packet->unk16 >= EFFECT_EMIT_CLIP_Y) {
            clip |= EFFECT_CLIP_Y3;
        }
        if ((clip & EFFECT_CLIP_QUAD_X) == EFFECT_CLIP_QUAD_X ||
            (clip & EFFECT_CLIP_QUAD_Y) == EFFECT_CLIP_QUAD_Y) {
            continue;
        }
        gte_stotz(&arg0->unk30);
        if (arg0->unk20 & EFFECT_EMIT_DEPTH_CUE) {
            gte_ldrgb(&packet->unk4);
            gte_lddp(arg0->unkC);
            gte_dpcs();
            gte_strgb(&packet->unk4);
        }
        addPrim(&arg1[arg0->unk30 >> arg2], packet);
        packet++;
    }
    arg0->unk24 = (s32 *)rec;
    return (func_801A34DC_prim *)packet;
}

static func_801A34DC_prim *func_801A1784(func_801A34DC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A34DC_prim *arg3) {
    EffectEmitTexTri *tri;
    func_801A34DC_prim *prim;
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

static func_801A34DC_prim *func_801A1C8C(func_801A34DC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A34DC_prim *arg3) {
    EffectEmitTexQuad *quad;
    func_801A1C8C_packet *prim;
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
    prim = (func_801A1C8C_packet *)arg3; // the packet buffer holds every kind of packet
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
    return (func_801A34DC_prim *)prim;
}

static func_801A34DC_prim *func_801A228C(func_801A34DC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A34DC_prim *arg3) {
    func_801A228C_rec *rec;
    func_801A228C_packet *p;
    s32 count;
    s32 i;
    s32 clip;
    u32 color;
    s32 *verts;
    s32 *data;

    data = arg0->unk24;
    count = *data;
    verts = arg0->unk4;
    arg0->unk24 = data + 1;
    rec = (func_801A228C_rec *)(data + 1);
    p = (func_801A228C_packet *)arg3; // the packet buffer holds every kind of packet
    for (i = 0; i < count; i++, rec++) {
        // The do/while wrapper weighs verts higher in register allocation, which the match needs.
        do {
            gte_ldv3(&verts[rec->unk4], &verts[rec->unk6], &verts[rec->unk8]);
        } while (0);
        gte_rtpt();
        setlen(p, 6);
        color = rec->unk0;
        p->unk4 = color;
        if (arg0->unk20 & EFFECT_EMIT_G_SEMITRANS) {
            p->unk4 = color | EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk20 & EFFECT_EMIT_G_OPAQUE) {
            p->unk4 &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&arg0->unk34);
        if (!(arg0->unk34 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            clip = 0;
            gte_stopz(&arg0->unk28);
            if (arg0->unk28 != 0 && (arg0->unk28 >= 0 || (arg0->unk20 & EFFECT_EMIT_G_TWO_SIDED))) {
                gte_stsxy3(&p->x0, &p->x1, &p->x2);
                gte_avsz3();
                if ((u16)p->x0 >= EFFECT_EMIT_CLIP_X) {
                    clip = EFFECT_CLIP_X0;
                }
                if ((u16)p->x1 >= EFFECT_EMIT_CLIP_X) {
                    clip |= EFFECT_CLIP_X1;
                }
                if ((u16)p->x2 >= EFFECT_EMIT_CLIP_X) {
                    clip |= EFFECT_CLIP_X2;
                }
                if ((u16)p->y0 >= EFFECT_EMIT_CLIP_Y) {
                    clip |= EFFECT_CLIP_Y0;
                }
                if ((u16)p->y1 >= EFFECT_EMIT_CLIP_Y) {
                    clip |= EFFECT_CLIP_Y1;
                }
                if ((u16)p->y2 >= EFFECT_EMIT_CLIP_Y) {
                    clip |= EFFECT_CLIP_Y2;
                }
                if ((clip & EFFECT_CLIP_TRI_X) != EFFECT_CLIP_TRI_X &&
                    (clip & EFFECT_CLIP_TRI_Y) != EFFECT_CLIP_TRI_Y) {
                    gte_stotz(&arg0->unk30);
                    if (arg0->unk20 & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&rec->unkC, &rec->unk10, &p->unk4);
                        gte_lddp(arg0->unkC);
                        gte_dpct();
                        gte_strgb3(&p->unkC, &p->unk14, &p->unk4);
                    } else {
                        p->unkC = rec->unkC;
                        p->unk14 = rec->unk10;
                    }
                    addPrim(&arg1[arg0->unk30 >> arg2], p);
                    p++;
                }
            }
        }
    }
    arg0->unk24 = (s32 *)rec;
    return (func_801A34DC_prim *)p;
}

static func_801A34DC_prim *func_801A259C(func_801A34DC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A34DC_prim *arg3) {
    func_801A259C_rec *rec;
    func_801A259C_packet *p;
    s32 count;
    s32 i;
    s32 clip;
    u32 color;
    s32 *verts;
    s32 *data;

    data = arg0->unk24;
    count = *data;
    verts = arg0->unk4;
    arg0->unk24 = data + 1;
    rec = (func_801A259C_rec *)(data + 1);
    p = (func_801A259C_packet *)arg3; // the packet buffer holds every kind of packet
    for (i = 0; i < count; i++, rec++) {
        gte_ldv3(&verts[rec->unk4], &verts[rec->unk6], &verts[rec->unk8]);
        gte_rtpt();
        setlen(p, 8);
        color = rec->unk0;
        p->unk4 = color;
        if (arg0->unk20 & EFFECT_EMIT_G_SEMITRANS) {
            p->unk4 = color | EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk20 & EFFECT_EMIT_G_OPAQUE) {
            p->unk4 &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&arg0->unk34);
        if (!(arg0->unk34 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            clip = 0;
            gte_stopz(&arg0->unk28);
            if (arg0->unk28 != 0 && (arg0->unk28 >= 0 || (arg0->unk20 & EFFECT_EMIT_G_TWO_SIDED))) {
                gte_stsxy3(&p->x0, &p->x1, &p->x2);
                gte_ldv0(&verts[rec->unkA]);
                gte_rtps();
                if ((u16)p->x0 >= EFFECT_EMIT_CLIP_X) {
                    clip = EFFECT_CLIP_X0;
                }
                if ((u16)p->x1 >= EFFECT_EMIT_CLIP_X) {
                    clip |= EFFECT_CLIP_X1;
                }
                if ((u16)p->x2 >= EFFECT_EMIT_CLIP_X) {
                    clip |= EFFECT_CLIP_X2;
                }
                if ((u16)p->y0 >= EFFECT_EMIT_CLIP_Y) {
                    clip |= EFFECT_CLIP_Y0;
                }
                if ((u16)p->y1 >= EFFECT_EMIT_CLIP_Y) {
                    clip |= EFFECT_CLIP_Y1;
                }
                if ((u16)p->y2 >= EFFECT_EMIT_CLIP_Y) {
                    clip |= EFFECT_CLIP_Y2;
                }
                gte_stsxy(&p->x3);
                gte_avsz4();
                if ((u16)p->x3 >= EFFECT_EMIT_CLIP_X) {
                    clip |= EFFECT_CLIP_X3;
                }
                if ((u16)p->y3 >= EFFECT_EMIT_CLIP_Y) {
                    clip |= EFFECT_CLIP_Y3;
                }
                if ((clip & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X &&
                    (clip & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                    gte_stotz(&arg0->unk30);
                    if (arg0->unk20 & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&rec->unkC, &rec->unk10, &rec->unk14);
                        gte_lddp(arg0->unkC);
                        gte_dpct();
                        gte_strgb3(&p->unkC, &p->unk14, &p->unk1C);
                        gte_ldrgb(&p->unk4);
                        gte_dpcs();
                        gte_strgb(&p->unk4);
                    } else {
                        p->unkC = rec->unkC;
                        p->unk14 = rec->unk10;
                        p->unk1C = rec->unk14;
                    }
                    addPrim(&arg1[arg0->unk30 >> arg2], p);
                    p++;
                }
            }
        }
    }
    arg0->unk24 = (s32 *)rec;
    return (func_801A34DC_prim *)p;
}

static func_801A34DC_prim *func_801A292C(func_801A34DC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A34DC_prim *arg3) {
    EffectEmitGouraudTexTri *tri;
    func_801A292C_packet *prim;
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
    prim = (func_801A292C_packet *)arg3; // the packet buffer holds both kinds of packet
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
    return (func_801A34DC_prim *)prim;
}

static func_801A34DC_prim *func_801A2E74(func_801A34DC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A34DC_prim *arg3) {
    EffectEmitGouraudTexQuad *quad;
    func_801A2E74_packet *prim;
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
    prim = (func_801A2E74_packet *)arg3; // the packet buffer holds every kind of packet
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
    return (func_801A34DC_prim *)prim;
}

static func_801A34DC_prim *func_801A34DC(func_801A34DC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A34DC_prim *arg3) {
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
    if (*arg0->unk24 != 0) {
        arg3 = func_801A1184(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A1458(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A1784(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A1C8C(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A228C(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A259C(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A292C(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A2E74(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    return arg3;
}

static u32 func_801A3834(BattleEffectSlot *arg0) {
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

static void func_801A3864(MATRIX *arg0) {
    // The first eight elements are cleared as four packed words.
    *(s32 *)&arg0->m[0][0] = *(s32 *)&arg0->m[0][2] = *(s32 *)&arg0->m[1][1] = *(s32 *)&arg0->m[2][0] = 0;
    arg0->m[0][0] = arg0->m[1][1] = arg0->m[2][2] = ONE;
}

static void func_801A3888(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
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

static void func_801A3940(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    MATRIX mtx;

    if (arg0->unk078 != NULL) {
        func_801A3888(arg0->unk078, arg1, arg2, arg3);
        CompMatrix(&arg0->mtx, &((func_801A3940_unk078 *)arg0->unk078)->unk24, &mtx);
        ApplyMatrixLV(&mtx, arg2, arg2);
        VectorNormal(arg2, arg2);
        ApplyMatrixSV(&mtx, arg3, arg3);
        arg3->vx += mtx.t[0];
        arg3->vy += mtx.t[1];
        arg3->vz += mtx.t[2];
    }
}

static s32 func_801A3A0C(D_801D07A4_Node *arg0) {
    func_800C6DB4(arg0->unk18 / arg0->unkE * arg0->unkC, 0);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    return ++arg0->unkC >= arg0->unkE ? 2 : 0;
}

static s32 func_801A3ABC(D_801D07A4_Node *arg0) {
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

static void func_801A3B80(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        arg1[i] = joints[i].mtx;
    }
}

static void func_801A3C08(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        joints[i].mtx = arg1[i];
    }
}

static void func_801A3C90(BattleEffectSlot *arg0) {
    func_801A3C90_work *work;
    struct EffectAttachment *attach;

    work = func_800B3698(sizeof(func_801A3C90_work));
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
        CompMatrix(&work->unk0, &((func_801A3940_unk078 *)arg0->unk078)->unk24, &work->unk0);
        func_800BD1B4(attach, &work->unk0);
        D_800FA5F0 = func_800BB1B4(attach->mesh, &work->unk20, D_800FA5E8->ot, 4, D_800FA5F0);
    }
    func_800B36B8(sizeof(func_801A3C90_work));
}

static s32 func_801A3DA8(D_801D07A4_Node *arg0) {
    u32 colour;
    s32 current;
    s32 count;
    s32 i;

    current = (s16)(arg0->unkC % D_801D5174_COUNT);
    D_801D5174[current].unk0 = 1;
    func_801A3B80(D_800EF2D0[D_801CF93C].unk078, D_801D5174[current].unk4);
    func_801A3B80(D_800EF2D0[D_801CF93C].unk078, D_801D5414);
    current = arg0->unkC - 1;
    colour = *(u32 *)&D_800EF2D0[D_801CF93C].unk028;
    if (current < 0) {
        current = 0;
    } else {
        current %= D_801D5174_COUNT;
    }
    if (arg0->unkC < D_801D5494) {
        count = D_801D5174_COUNT;
    } else {
        count = D_801D5174_COUNT - (arg0->unkC - D_801D5494);
    }
    for (i = 0; i < count; i++) {
        if (D_801D5174[current].unk0 == 0) {
            break;
        }
        func_801A3C08(D_800EF2D0[D_801CF93C].unk078, D_801D5174[current].unk4);
        *(u32 *)&D_800EF2D0[D_801CF93C].unk028 = D_801CF920[i];
        current--;
        func_801A3C90(&D_800EF2D0[D_801CF93C]);
        if (current < 0) {
            current = D_801D5174_COUNT - 1;
        }
    }
    func_801A3C08(D_800EF2D0[D_801CF93C].unk078, D_801D5414);
    *(u32 *)&D_800EF2D0[D_801CF93C].unk028 = colour;
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    return ++arg0->unkC >= D_801D5494 + D_801D5174_COUNT ? 2 : 0;
}

static s32 func_801A40F4(D_801D07A4_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    MATRIX unused; // the original's stack frame has room for it
    D_801D15F4_Entry *spot = &D_801D15F4[arg0->unkE];
    func_801A34DC_arg0 *mesh;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &m);
    MulMatrix2(&spot->unk18, &m);
    m.t[0] = spot->unk0.vx;
    m.t[1] = spot->unk0.vy;
    m.t[2] = spot->unk0.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    mesh = func_800B3698(sizeof(func_801A34DC_arg0));
    mesh->unk0 = D_801CDD1C;
    mesh->unk20 = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    *(s32 *)&mesh->unk8 = 0;
    mesh->unk18.x = 0;
    mesh->unk18.y = 128;
    mesh->unk18.w = 64;
    mesh->unk18.h = 128;
    mesh->unk10 = 0;
    mesh->unk14 = -(arg0->unkC * 16);
    if (arg0->unkC >= 8) {
        mesh->unkC = (arg0->unkC - 8) << 9;
        mesh->unk20 |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801D15D8 = (u8 *)func_801A34DC(mesh, D_800FA5E8->ot, 2, (func_801A34DC_prim *)D_801D15D8);
    func_800B36B8(sizeof(func_801A34DC_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 4;
    arg0->unkC++;
    return (arg0->unkC >= 16) * 2;
}

static s32 func_801A42D0(D_801D07A4_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    MATRIX unused; // the original's stack frame has room for it
    D_801D15F4_Entry *spot = &D_801D15F4[arg0->unkE];
    func_801A0FF4_arg0 *mesh;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &m);
    MulMatrix2(&spot->unk18, &m);
    m.t[0] = spot->unk0.vx;
    m.t[1] = spot->unk0.vy;
    m.t[2] = spot->unk0.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    mesh = func_800B3698(sizeof(func_801A0FF4_arg0));
    mesh->build.stream = D_801CEA14;
    *(s32 *)&mesh->build.r = 0;
    mesh->build.flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 2) {
        mesh->build.depth = (arg0->unkC - 2) << 9;
        mesh->build.flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801D15D8 = (u8 *)func_801A0FF4(mesh, D_800FA5E8->ot, 2, (EffectTri *)D_801D15D8);
    func_800B36B8(sizeof(func_801A0FF4_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1A -= arg0->unk1A / 10;
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 5;
    arg0->unkC++;
    return (arg0->unkC >= 10) * 2;
}

static s32 func_801A44CC(D_801D07A4_Node *arg0) {
    D_801D2BF4_Struct *entries;
    func_801A44CC_work *work;
    BattleSpritePrim *prim;
    s32 id;
    s32 active;
    s32 i;
    s32 j;

    if (arg0->unkE & 1) {
        entries = D_801D2BF4;
    } else {
        entries = D_801D3EB4;
    }
    work = func_800B3698(sizeof(func_801A44CC_work));
    id = arg0->unkE + 1;
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 4) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < D_801D2BF4_COUNT; j++) {
                if (entries[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801D2BF4_COUNT) {
                break;
            }
            entries[j].unk0 = id;
            entries[j].unk4 = 0;
            entries[j].unk6 = rand() % 640 + 800;
            func_800B3960(&D_800EF2D0[D_801CF93C], 0x1D, 0xC00, &entries[j].unk8);
            entries[j].unk8.vx += rand() % 50 - 25;
            entries[j].unk8.vy += rand() % 50 - 25;
            entries[j].unk8.vz += rand() % 50 - 25;
            j++;
            entries[j].unk0 = id;
            entries[j].unk4 = 0;
            entries[j].unk6 = rand() % 640 + 800;
            func_800B3960(&D_800EF2D0[D_801CF93C], 0x1E, 0xC00, &entries[j].unk8);
            entries[j].unk8.vx += rand() % 50 - 25;
            entries[j].unk8.vy += rand() % 50 - 25;
            entries[j].unk8.vz += rand() % 50 - 25;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801CA53C;
    prim->flags = 0;
    work->m = D_800F02C8;
    gte_SetLightMatrix(&work->m);
    gte_func_801ABBD8_ldbk(&work->m);
    for (j = 0; j < D_801D2BF4_COUNT; j++) {
        if (entries[j].unk0 == id) {
            gte_ldv0(&entries[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(entries[j].unk6);
            prim->frame = entries[j].unk4;
            gte_stlvnl(&work->pos);
            VectorNormal(&work->pos, &work->dir);
            i = -(entries[j].unk6 >> 4);
            work->pos.vx += work->dir.vx * i >> 12;
            work->pos.vy += work->dir.vy * i >> 12;
            work->pos.vz += work->dir.vz * i >> 12;
            gte_SetTransVector(&work->pos);
            D_801D15D8 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D15D8);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                entries[j].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    entries[j].unk0 = 0;
                } else {
                    active++;
                    entries[j].unk6 += entries[j].unk6 >> 4;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801A44CC_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (active == 0) * 2;
}

static s32 func_801A4AD0(D_801D07A4_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    MATRIX turn;
    VECTOR scale;
    VECTOR dir;
    VECTOR axis;
    D_801D15F4_Entry *spot = &D_801D15F4[arg0->unkE];
    BattleEffectPrim *prim;
    s32 length;
    s32 drop;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    func_800C6F88(func_800C6EAC(&D_801CF900, &spot->unk8, &axis), &turn, &axis);
    MulMatrix2(&turn, &m);
    m.t[0] = spot->unk0.vx;
    m.t[1] = spot->unk0.vy;
    m.t[2] = spot->unk0.vz;
    scale.vx = scale.vy = arg0->unk1C;
    length = (arg0->unk20 << 12) / 6000;
    scale.vz = length;
    ScaleMatrix(&m, &scale);
    spot->unk18.t[0] = arg0->unk1C * 75 >> 9;
    spot->unk18.t[2] = arg0->unk20;
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801CA87C;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 8) {
        prim->depth = (arg0->unkC - 8) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801D15D8 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D15D8);
    dir = spot->unk8;
    dir.vy = 0;
    VectorNormal(&dir, &dir);
    func_800C6F88(func_800C6EAC(&D_801CF900, &dir, &axis), &m, &axis);
    m.t[0] = spot->unk0.vx;
    m.t[1] = 0;
    m.t[2] = spot->unk0.vz;
    scale.vx = scale.vy = arg0->unk1C;
    drop = spot->unk0.vy + (arg0->unk20 * spot->unk8.vy >> 12);
    length = arg0->unk20 * arg0->unk20;
    drop *= drop;
    scale.vz = (SquareRoot0(length - drop) << 12) / 6000;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->dispatch = D_801CD214;
    D_801D15D8 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D15D8);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C -= arg0->unk1E;
    arg0->unk1E += arg0->unk1E / 8;
    if (arg0->unkC < 4) {
        arg0->unk20 += arg0->unk22;
    }
    arg0->unkC++;
    return (arg0->unkC >= 16) * 2;
}

static s32 func_801A4E84(D_801D07A4_Node *arg0) {
    D_801D15F4_Entry *spot = &D_801D15F4[arg0->unkE];
    D_801D2BF4_Struct *entries;
    func_801A44CC_work *work;
    BattleSpritePrim *prim;
    s32 id;
    s32 active;
    s32 size;
    s32 i;
    s32 j;

    if (arg0->unk10.pad & 1) {
        entries = D_801D2BF4;
    } else {
        entries = D_801D3EB4;
    }
    work = func_800B3698(sizeof(func_801A44CC_work));
    id = arg0->unk10.pad + 1;
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 6) {
        work->rot = spot->unk0;
        work->dir = spot->unk8;
        work->m = spot->unk18;
        for (i = 0; i < 8; i++) {
            for (j = 0; j < D_801D2BF4_COUNT; j++) {
                if (entries[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801D2BF4_COUNT) {
                break;
            }
            entries[j].unk0 = id;
            entries[j].unk4 = 0;
            entries[j].unk6 = rand() % 384 + 0x300;
            size = rand() % work->m.t[2];
            entries[j].unk8.vx = work->rot.vx + (size * work->dir.vx >> 12);
            entries[j].unk8.vy = work->rot.vy + (size * work->dir.vy >> 12);
            entries[j].unk8.vz = work->rot.vz + (size * work->dir.vz >> 12);
            size = rand() % work->m.t[0];
            work->pos.vx = rand() % 4096 - 0x800;
            work->pos.vy = rand() % 4096 - 0x800;
            work->pos.vz = rand() % 1664 - 0x340;
            VectorNormal(&work->pos, &work->pos);
            ApplyMatrixLV(&work->m, &work->pos, &work->pos);
            entries[j].unk8.vx += size * work->pos.vx >> 12;
            entries[j].unk8.vy += size * work->pos.vy >> 12;
            entries[j].unk8.vz += size * work->pos.vz >> 12;
            size = rand() % 85 + 15;
            entries[j].unk10.vx = size * work->pos.vx >> 12;
            entries[j].unk10.vy = size * work->pos.vy >> 12;
            entries[j].unk10.vz = size * work->pos.vz >> 12;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801CA6E8;
    prim->flags = 0;
    work->m = D_800F02C8;
    gte_SetLightMatrix(&work->m);
    gte_func_801ABBD8_ldbk(&work->m);
    i = -arg0->unk10.pad;
    for (j = 0; j < D_801D2BF4_COUNT; j++) {
        if (entries[j].unk0 == id) {
            gte_ldv0(&entries[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(entries[j].unk6);
            prim->frame = entries[j].unk4;
            gte_stlvnl(&work->pos);
            VectorNormal(&work->pos, &work->dir);
            work->pos.vx += work->dir.vx * i >> 12;
            work->pos.vy += work->dir.vy * i >> 12;
            work->pos.vz += work->dir.vz * i >> 12;
            gte_SetTransVector(&work->pos);
            D_801D15D8 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D15D8);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                entries[j].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    entries[j].unk0 = 0;
                } else {
                    active++;
                    entries[j].unk8.vx += entries[j].unk10.vx;
                    entries[j].unk8.vy += entries[j].unk10.vy;
                    entries[j].unk8.vz += entries[j].unk10.vz;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801A44CC_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (active == 0) * 2;
}

static s32 func_801A556C(D_801D07A4_Node *arg0) {
    D_801D15F4_Entry *spot = &D_801D15F4[arg0->unkE];
    D_801D2BF4_Struct *entries;
    func_801A44CC_work *work;
    BattleSpritePrim *prim;
    s32 id;
    s32 active;
    s32 size;
    s32 i;
    s32 j;

    if (arg0->unk20 & 1) {
        entries = D_801D2BF4;
    } else {
        entries = D_801D3EB4;
    }
    work = func_800B3698(sizeof(func_801A44CC_work));
    id = arg0->unk20 + 1;
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 13) {
        size = -arg0->unk10.pad;
        work->rot = arg0->unk10;
        work->rot.vx += size * spot->unk8.vx >> 12;
        work->rot.vy += size * spot->unk8.vy >> 12;
        work->rot.vz += size * spot->unk8.vz >> 12;
        func_800C6F88(func_800C6EAC(&D_801CF900, &spot->unk8, &work->dir), &work->m, &work->dir);
        for (i = 0; i < 8; i++) {
            for (j = 0; j < D_801D2BF4_COUNT; j++) {
                if (entries[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801D2BF4_COUNT) {
                break;
            }
            entries[j].unk0 = id;
            entries[j].unk4 = 0;
            entries[j].unk6 = rand() % 640 + 0x400;
            entries[j].unk8 = work->rot;
            work->pos.vx = rand() % 4096 - 0x800;
            work->pos.vy = rand() % 4096 - 0x800;
            work->pos.vz = -(rand() % 1024 + 0x80);
            VectorNormal(&work->pos, &work->pos);
            ApplyMatrixLV(&work->m, &work->pos, &work->pos);
            size = rand() % 600 + 300;
            entries[j].unk8.vx += size * work->pos.vx >> 12;
            entries[j].unk8.vy += size * work->pos.vy >> 12;
            entries[j].unk8.vz += size * work->pos.vz >> 12;
            size = rand() % 300 + 200;
            entries[j].unk10.vx = size * work->pos.vx >> 12;
            entries[j].unk10.vy = size * work->pos.vy >> 12;
            entries[j].unk10.vz = size * work->pos.vz >> 12;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801CA6E8;
    prim->flags = 0;
    work->m = D_800F02C8;
    gte_SetLightMatrix(&work->m);
    gte_func_801ABBD8_ldbk(&work->m);
    i = -arg0->unk10.pad;
    for (j = 0; j < D_801D2BF4_COUNT; j++) {
        if (entries[j].unk0 == id) {
            gte_ldv0(&entries[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(entries[j].unk6);
            prim->frame = entries[j].unk4;
            gte_stlvnl(&work->pos);
            VectorNormal(&work->pos, &work->dir);
            work->pos.vx += work->dir.vx * i >> 12;
            work->pos.vy += work->dir.vy * i >> 12;
            work->pos.vz += work->dir.vz * i >> 12;
            gte_SetTransVector(&work->pos);
            D_801D15D8 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D15D8);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                entries[j].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    entries[j].unk0 = 0;
                } else {
                    active++;
                    entries[j].unk8.vx += entries[j].unk10.vx;
                    entries[j].unk8.vy += entries[j].unk10.vy;
                    entries[j].unk8.vz += entries[j].unk10.vz;
                    entries[j].unk10.vx -= entries[j].unk10.vx >> 2;
                    entries[j].unk10.vy -= entries[j].unk10.vy >> 2;
                    entries[j].unk10.vz -= entries[j].unk10.vz >> 2;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801A44CC_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (active == 0) * 2;
}

static s32 func_801A5C28(D_801D07A4_Node *arg0) {
    D_801D15F4_Entry *spot = &D_801D15F4[arg0->unkE];
    D_801D2BF4_Struct *entries;
    func_801A44CC_work *work;
    BattleSpritePrim *prim;
    s32 id;
    s32 active;
    s32 size;
    s32 i;
    s32 j;

    if (arg0->unk20 & 1) {
        entries = D_801D2BF4;
    } else {
        entries = D_801D3EB4;
    }
    work = func_800B3698(sizeof(func_801A44CC_work));
    id = arg0->unk20 + 1;
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 13) {
        size = -arg0->unk10.pad;
        work->rot = arg0->unk10;
        work->rot.vx += size * spot->unk8.vx >> 12;
        work->rot.vy += size * spot->unk8.vy >> 12;
        work->rot.vz += size * spot->unk8.vz >> 12;
        func_800C6F88(func_800C6EAC(&D_801CF900, &spot->unk8, &work->dir), &work->m, &work->dir);
        for (i = 0; i < 2; i++) {
            for (j = 0; j < D_801D2BF4_COUNT; j++) {
                if (entries[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801D2BF4_COUNT) {
                break;
            }
            entries[j].unk0 = id;
            entries[j].unk4 = 0;
            entries[j].unk6 = rand() % 4352 + 0x680;
            entries[j].unk8 = work->rot;
            work->pos.vx = rand() % 1792 - 0x380;
            work->pos.vy = rand() % 1792 - 0x380;
            work->pos.vz = -(rand() % 4608 + 0x400);
            VectorNormal(&work->pos, &work->pos);
            ApplyMatrixLV(&work->m, &work->pos, &work->pos);
            size = rand() % 300 + 100;
            entries[j].unk8.vx += size * work->pos.vx >> 12;
            entries[j].unk8.vy += size * work->pos.vy >> 12;
            entries[j].unk8.vz += size * work->pos.vz >> 12;
            size = rand() % 350 + 100;
            entries[j].unk10.vx = size * work->pos.vx >> 12;
            entries[j].unk10.vy = size * work->pos.vy >> 12;
            entries[j].unk10.vz = size * work->pos.vz >> 12;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801CA32C;
    prim->flags = 0;
    work->m = D_800F02C8;
    gte_SetLightMatrix(&work->m);
    gte_func_801ABBD8_ldbk(&work->m);
    for (j = 0; j < D_801D2BF4_COUNT; j++) {
        if (entries[j].unk0 == id) {
            gte_ldv0(&entries[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(entries[j].unk6);
            prim->frame = entries[j].unk4;
            gte_mvlvtr();
            D_801D15D8 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D15D8);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                entries[j].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    entries[j].unk0 = 0;
                } else {
                    active++;
                    entries[j].unk8.vx += entries[j].unk10.vx;
                    entries[j].unk8.vy += entries[j].unk10.vy;
                    entries[j].unk8.vz += entries[j].unk10.vz;
                    entries[j].unk10.vx -= entries[j].unk10.vx >> 2;
                    entries[j].unk10.vy -= entries[j].unk10.vy >> 2;
                    entries[j].unk10.vz -= entries[j].unk10.vz >> 2;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801A44CC_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (active == 0) * 2;
}

static s32 func_801A6288(D_801D07A4_Node *arg0) {
    SVECTOR unused; // the original's stack frame has room for these two
    MATRIX m;
    MATRIX unused2;
    VECTOR scale;
    VECTOR dir;
    VECTOR axis;
    BattleEffectPrim *prim;
    s32 size;
    D_801D15F4_Entry *spot;

    spot = &D_801D15F4[arg0->unkE];
    dir = spot->unk8;
    dir.vy = 0;
    VectorNormal(&dir, &dir);
    func_800C6F88(func_800C6EAC(&D_801CF910, &dir, &axis), &m, &axis);
    size = -arg0->unk10.pad;
    m.t[0] = arg0->unk10.vx + (size * dir.vx >> 12);
    m.t[1] = 0;
    m.t[2] = arg0->unk10.vz + (size * dir.vz >> 12);
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801CF34C;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 4) {
        prim->depth = (arg0->unkC - 4) * 682;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801D15D8 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D15D8);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 4;
    arg0->unkC++;
    return (arg0->unkC >= 10) * 2;
}

static s32 func_801A64AC(D_801D07A4_Node *arg0) {
    SVECTOR pos;
    VECTOR dir;
    VECTOR axis;
    D_801D15F4_Entry *spot;
    D_801D07A4_Node *task;
    s32 value; // holds a distance, a scale and an argument of func_800C4764

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (!(D_801D15DC & D_801D15DC_FLAG_1)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        if (D_801D15DC & D_801D15DC_FLAG_4) {
            return 0;
        }
        func_800C2AB0(&D_800EF2D0[D_801CF93C], arg0->unk18);
        D_801D15DC |= D_801D15DC_FLAG_4;
    }
    if (arg0->unkC == 22) {
        D_801CF934->unk009 = 1;
        D_801D15DC &= ~D_801D15DC_FLAG_4;
    }
    if (arg0->unkC == 0) {
        spot = &D_801D15F4[arg0->unkE];
        func_801A3940(&D_800EF2D0[D_801CF93C], 2, &dir, &pos);
        spot->unk0.vx = pos.vx + (dir.vx * 350 >> 12);
        spot->unk0.vy = pos.vy + (dir.vy * 350 >> 12);
        spot->unk0.vz = pos.vz + (dir.vz * 350 >> 12);
        func_800C6F88(func_800C6EAC(&D_801CF900, &dir, &axis), &spot->unk18, &axis);
        func_800C6DEC(&D_800EF2D0[arg0->unk1A], &arg0->unk10);
        if (arg0->unk10.vy > spot->unk0.vy) {
            arg0->unk10.vy = spot->unk0.vy;
        }
        spot->unk8.vx = arg0->unk10.vx - spot->unk0.vx;
        spot->unk8.vy = arg0->unk10.vy - spot->unk0.vy;
        spot->unk8.vz = arg0->unk10.vz - spot->unk0.vz;
        value = SquareRoot0(VectorNormal(&spot->unk8, &spot->unk8));
        arg0->unk10.pad = D_800EF2D0[arg0->unk1A].unk026 * 125 >> 8;
        arg0->unk1C = func_801A3834(&D_800EF2D0[arg0->unk1A]) * 125 >> 8;
        if (D_800EF2D0[arg0->unk1A].unk03C >= -499) {
            arg0->unk1E = 1;
        } else {
            arg0->unk1E = 0;
        }
        task = func_800B2A84(&D_801D07A4, func_801A40F4);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk18 = rand() % 4096;
        task->unk1C = task->unk1E = (rand() % 896 + 0xC80) / 3;task = func_800B2A84(&D_801D07A4, func_801A44CC);
        task->unkC = 0;
        task->unkE = D_801D15E8++;task = func_800B2A84(&D_801D07A4, func_801A4AD0);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk1C = 0x3400;
        task->unk1E = 332;
        task->unk20 = task->unk22 = value / 2;task = func_800B2A84(&D_801D07A4, func_801A4E84);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk10.pad = D_801D15E8++;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 9 && arg0->unkC % 3 == 0) {
        task = func_800B2A84(&D_801D07A4, func_801A42D0);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk18 = rand() % 4096;
        task->unk1A = rand() % 150 + 110;
        task->unk1C = task->unk1E = (rand() % 896 + 0xC80) / 3;
    }
    if (arg0->unkC == 2) {
        task = func_800B2A84(&D_801D07A4, func_801A556C);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk10 = arg0->unk10;
        task->unk20 = D_801D15E8++;task = func_800B2A84(&D_801D07A4, func_801A5C28);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk10 = arg0->unk10;
        task->unk20 = D_801D15E8++;
    }
    if (arg0->unkC >= 2 && arg0->unkC < 11 && arg0->unkC % 3 == 0 && arg0->unk1E != 0) {
        task = func_800B2A84(&D_801D07A4, func_801A6288);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk10 = arg0->unk10;
        value = (arg0->unk1C << 12) / 2200;
        task->unk1C = task->unk1E = ((rand() % 896 + 0xA00) * value >> 12) / 3;
    }
    if (arg0->unkC == 10) {
        func_800C00D8(D_801CF934->anims->parts, D_801CF934->anims->unk010);
    }
    if (arg0->unkC == 1) {
        value = 2;
        if (arg0->unkE & 1) {
            value = 1;
        }
        func_800C4764(D_801CF7E4, value, 0x80);
    }
    arg0->unkC++;
    return (arg0->unkC >= 25) * 2;
}

static s32 func_801A6CC0(D_801CF984_Node *arg0) {
    D_801D07A4_Node *task;

    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && !(D_801D15DC & D_801D15DC_FLAG_4)) {
        if (arg0->unkC == 0) {
            func_800C2AB0(&D_800EF2D0[D_801CF93C], 2);
            task = func_800B2A84(&D_801D07A4, func_801A3ABC);
            task->unkE = 8;
            task->unkC = 0;
            task->unk18 = 0x800;
            D_801D5494 = D_801D5498;
        }
        if (arg0->unkC == 10) {
            func_800C00D8(D_801CF934->anims->parts, D_801CF934->anims->unk010);
        }
        arg0->unkC++;
        if (arg0->unkC >= 14) {
            D_801D15DC |= D_801D15DC_FLAG_2;
            D_801CF934->unk009 = 1;
            return 2;
        }
    }
    return 0;
}

static s32 func_801A6E04(D_801D07A4_Node *arg0) {
    D_801D07A4_Node *task;
    s32 i;

    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        if (arg0->unkC == 0) {
            func_800B3B54(&D_800EF2D0[D_801CF93C], &D_801D2BD4, &D_801A7340);
            func_800C2AB0(&D_800EF2D0[D_801CF93C], 1);
            task = func_800B2A84(&D_801D07A4, func_801A3A0C);
            task->unkE = 8;
            task->unkC = 0;
            task->unk18 = 0x800;
            task = func_800B2A84(&D_801D07A4, func_801A3DA8);
            task->unkC = 0;
            D_801D5494 = 999999;
            for (i = 0; i < D_801D5174_COUNT; i++) {
                D_801D5174[i].unk0 = 0;
            }
        }
        arg0->unkC++;
        if (arg0->unkC >= 7) {
            D_801D15DC |= D_801D15DC_FLAG_1;
            D_801CF934->unk009 = 1;
            return 2;
        }
    }
    return 0;
}

static s32 func_801A6F74(func_801A6F74_arg0 *arg0) {
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (!(D_801D15DC & D_801D15DC_FLAG_1)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        if (arg0->unkE < 1) {
            D_801CF934->unk008 = 2;
            D_801CF934->unk009 = 0;
            func_801A7054();
        } else {
            D_801CF934->unk008 = 1;
            D_801CF934->unk009 = 0;
            func_801A7054();
        }
    }
    if (D_801CF934->unk009 == 1) {
        arg0->unkC = -1;
        arg0->unkE++;
    }
    arg0->unkC++;
    return arg0->unkE >= 2 ? 2 : 0;
}

static void func_801A7054(void) {
    D_801D07A4_Node *task;
    D_801CF984_Node *node;
    s32 i;

    switch (D_801CF934->unk008) {
    case 0:
        func_800B2A00(&D_801CF984, D_801CF944, sizeof(D_801CF984_Node), D_801CF944_COUNT);
        node = func_800B2A84(&D_801CF984, func_801A726C);
        node->unkC = 0;
        func_800B2A00(&D_801D07A4, D_801CF994, sizeof(D_801D07A4_Node), D_801CF994_COUNT);
        func_800B2A00(&D_801D15C4, D_801D07B4, sizeof(D_801D07A4_Node), D_801D07B4_COUNT);
        task = func_800B2A84(&D_801D15C4, func_801A6E04);
        task->unkC = 0;
        D_801D15DC = 0;
        D_801D15E0 = 0;
        D_801D15E4 = 0;
        D_801D15E8 = 0;
        D_801D5498 = 0;
        for (i = 0; i < D_801D2BF4_COUNT; i++) {
            D_801D3EB4[i].unk0 = 0;
            D_801D2BF4[i].unk0 = 0;
        }
        func_800C3704();
        func_800BB084(D_801A970C);
        break;
    case 1:
        node = func_800B2A84(&D_801CF984, func_801A6CC0);
        node->unkC = 0;
        break;
    case 2:
        task = func_800B2A84(&D_801D15C4, func_801A64AC);
        if (task != NULL) {
            task->unkC = 0;
            task->unk18 = D_801D15E0 + 3;
            task->unkE = D_801D15E4 % D_801D8950_COUNT;
            D_801D15E4++;
            task->unk1A = D_801CF934->anims->parts->half[0].unk0;
            D_801D15E0 = D_801D15E0 < 2 ? D_801D15E0 + 1 : 0;
        }
        break;
    }
}

static s32 func_801A726C(D_801CF984_Node *arg0) {
    s32 count;
    s32 count2;

    D_801D15D8 = (arg0->unkC & 1) ? D_801D15D4 + 0xC000 : D_801D15D4;
    count = func_800B2B68(&D_801D15C4);
    count2 = func_800B2B68(&D_801D07A4);
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        D_801D5498++;
    }
    arg0->unkC++;
    if (count2 != 0 || count != 0 || !(D_801D15DC & D_801D15DC_FLAG_2)) {
        return 0;
    }
    return 2;
}
