#include "common.h"
#include "effect/effect_314_32D0.h"
#include "psxsdk/inline_c.h"
#include "battle/bc_object16.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"
#include "psxsdk/libgte.h"
#include "effect.h"

static s16 *func_801A6718(s16 *arg0);

#include "effect/lib/fill.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "effect/gte_func_801A459C.h"
#include "effect/effect_314.h"
#include "peripherals/vibration.h"
#include "psxsdk/libc.h"
#include "battle/bc_object1.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"

POLY_F4 *func_801A6DA4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4);

typedef struct {
    /** 0x0 */ SVECTOR unk0;
    /** 0x8 */ SVECTOR unk8;
} func_801A4120_arg1;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x20];
    /** 0x40 */ VECTOR unk40;
    /** 0x50 */ SVECTOR unk50;
    /** 0x58 */ SVECTOR unk58;
} func_801A4120_work;

extern BattleEffectSlot *D_801A8C28;

extern s32 D_801A8C74;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ u8 unk6;
    /** 0x07 */ u8 unk7;
} func_801A4D8C_point;

typedef struct {
    /** 0x0 */ SVECTOR unk0;
    /** 0x8 */ s16 unk8;
    /** 0xA */ u8 padA[0x2];
    /** 0xC */ s8 unkC;
    /** 0xD */ s8 unkD;
    /** 0xE */ s8 unkE;
    /** 0xF */ s8 unkF;
} func_801A59C0_spark; /* 0x10 */

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
} func_801A5958_point;

typedef struct {
    /** 0x00 */ s16 m[3][3];
    /** 0x12 */ u8 pad12[0x2];
} func_801A5958_rotation; /* 0x14 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ func_801A5958_rotation *unk10;
    /** 0x14 */ func_801A5958_point unk14[4];
    /** 0x2C */ u16 unk2C;
    /** 0x2E */ u16 unk2E;
    /** 0x30 */ u16 unk30;
    /** 0x32 */ u16 unk32;
    /** 0x34 */ u16 unk34;
    /** 0x36 */ u16 unk36;
} func_801A5958_shard; /* 0x38 */

#define FUNC_801A59C0_SPARK_COUNT 128
#define FUNC_801A5958_SHARD_COUNT 256
#define FUNC_801A5958_ROTATION_COUNT 64

typedef struct {
    /** 0x0000 */ func_800B2A84_Node node;
    /** 0x000C */ s16 unkC;
    /** 0x000E */ u8 padE[0x2];
    /** 0x0010 */ s32 unk10;
    /** 0x0014 */ CVECTOR unk14[2];
    /** 0x001C */ CVECTOR unk1C;
    /** 0x0020 */ func_801A4120_arg1 unk20[112];
    /** 0x0720 */ func_801A59C0_spark unk720[FUNC_801A59C0_SPARK_COUNT];
    /** 0x0F20 */ func_801A59C0_spark *unkF20;
    /** 0x0F24 */ func_801A5958_shard unkF24[FUNC_801A5958_SHARD_COUNT];
    /** 0x4724 */ func_801A5958_shard *unk4724;
    /** 0x4728 */ func_801A5958_rotation unk4728[FUNC_801A5958_ROTATION_COUNT];
} func_801A59C0_arg0; /* 0x4C28 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ BattleEffectSlot *unkC;
    /** 0x10 */ func_801A4120_arg1 *unk10;
    /** 0x14 */ func_801A4120_arg1 *unk14;
    /** 0x18 */ s16 *unk18;
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ SVECTOR unk24;
    /** 0x2C */ s16 unk2C;
    /** 0x2E */ u8 unk2E;
    /** 0x2F */ u8 pad2F[0x9];
} func_801A67C8_arg0; /* 0x38 */

typedef struct {
    /** 0x00000 */ func_801A67C8_arg0 unk0[48];
    /** 0x00A80 */ func_801A59C0_arg0 unkA80;
    /** 0x056A8 */ u8 unk56A8[0x48];
    /** 0x056F0 */ u8 unk56F0[2][0x10000];
    /** 0x256F0 */ u8 unk256F0[0];
} D_801A8C80_Struct;

typedef struct {
    /** 0x00 */ s16 *unk0;
    /** 0x04 */ SVECTOR *unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ func_801A59C0_arg0 *unk1C;
    /** 0x20 */ func_801A4120_arg1 *unk20;
    /** 0x24 */ SVECTOR unk24[4];
    /** 0x44 */ u8 pad44[0x10];
    /** 0x54 */ func_801A5958_rotation *unk54;
} func_801A5AC8_arg0; /* 0x58 */

typedef struct {
    /** 0x00 */ s16 *unk0;
    /** 0x04 */ func_801A4D8C_point *unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s32 unk1C;
    /** 0x20 */ func_801A4D8C_point unk20[4];
    /** 0x40 */ s32 unk40;
    /** 0x44 */ u8 pad44[0x4];
    /** 0x48 */ s32 unk48;
    /** 0x4C */ u8 pad4C[0x4];
    /** 0x50 */ func_801A4120_arg1 *unk50;
    /** 0x54 */ u8 pad54[0x48];
} func_801A4554_arg0; /* 0x9C */

#define FUNC_801A4D8C_POINT_UNK6_FLAG_1 0x1
#define FUNC_801A4D8C_POINT_UNK6_FLAG_2 0x2
#define FUNC_801A4D8C_POINT_UNK6_FLAG_4 0x4
#define FUNC_801A4D8C_POINT_UNK6_FLAG_8 0x8
#define FUNC_801A51AC_TPAGE_FLAG_8000 0x8000

extern D_801A8C80_Struct *D_801A8C80;
extern func_800B2A84_List D_801A8C2C;
extern func_800B2A84_List D_801A8C3C;
extern CVECTOR D_801A8C7C;
extern s32 D_801A8C78;

static func_801A5958_shard *func_801A5958(func_801A59C0_arg0 *arg0);
static func_801A59C0_spark *func_801A59C0(func_801A59C0_arg0 *arg0);
static void func_801A5A28(func_801A59C0_arg0 *arg0, SVECTOR *arg1);
static s32 func_801A592C(void);

static void func_801A72D4(BattleSpritePrim *arg0, func_801A59C0_spark *arg1);
extern BattleSpriteAnim *D_801A8C14[];
extern void *D_801A8C70;
static void func_801A744C(func_801A59C0_arg0 *arg0);

void func_801A6294(EffectMesh *arg0, func_801A5AC8_arg0 *arg1);
void func_801A64B4(s16 **arg0, SVECTOR **arg1, func_801A5AC8_arg0 *arg2, s32 arg3);
void func_801A5AC8(func_801A5AC8_arg0 *arg0);

#define FUNC_801A4D8C_POINT_UNK6_FLAG_10 0x10

static void *func_801A4B48(EffectMesh *arg0, func_801A4554_arg0 *arg1, u32 *arg2, s32 arg3, void *arg4);
static void func_801A4D8C(s16 **arg0, func_801A4D8C_point **arg1, func_801A4554_arg0 *arg2, s32 arg3);
static void *func_801A4554(func_801A4554_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

typedef struct {
    /** 0x0 */ DVECTOR unk0;
    /** 0x4 */ s16 unk4;
    /** 0x6 */ u8 unk6;
    /** 0x7 */ u8 unk7;
} func_801A32D0_vertex;

typedef struct {
    /** 0x00 */ s16 *unk0;
    /** 0x04 */ func_801A32D0_vertex *unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ func_801A32D0_vertex unk1C[4];
    /** 0x3C */ s32 unk3C;
    /** 0x40 */ u8 pad40[0x4];
    /** 0x44 */ s32 unk44;
    /** 0x48 */ u8 pad48[0x4];
    /** 0x4C */ s16 unk4C;
    /** 0x4E */ s16 unk4E;
    /** 0x50 */ s16 unk50;
    /** 0x52 */ u8 pad52[0x2];
    /** 0x54 */ s16 *unk54;
    /** 0x58 */ func_801A32D0_vertex *unk58;
    /** 0x5C */ s32 unk5C;
    /** 0x60 */ void *unk60;
} func_801A32D0_arg0; /* 0x64 */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_801A32D0_arg0 unk20;
} func_801A3FF0_work; /* 0x84 */

typedef struct {
    /** 0x0 */ s16 *unk0;
    /** 0x4 */ u16 unk4;
    /** 0x6 */ u16 unk6;
} func_801A51AC_arg0;

#define FUNC_801A51AC_MASK_7FFF 0x7FFF

void func_801A32D0(func_801A32D0_arg0 *arg0, u32 *arg1, s32 arg2);
void func_801A3E50(func_801A32D0_arg0 *arg0);
static void func_801A3CA0(EffectMesh *arg0, func_801A32D0_arg0 *arg1, u32 *arg2, s32 arg3);
static void func_801A3FF0(BattleEffectSlot *arg0, s16 arg1, s16 arg2, s16 arg3);
static void func_801A51AC(func_801A51AC_arg0 *arg0);
static void func_801A5258(EffectMesh *arg0, func_801A51AC_arg0 *arg1);
static void func_801A5344(BattleEffectSlot *arg0);
s32 func_801A67C8(func_801A67C8_arg0 *arg0);

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A7D1C_arg0; /* 0x14 */

extern s16 D_801DDA28[];
extern s16 D_801DDA54[];
extern s16 D_801DDA88[];
extern s16 D_801DDAB4[];
extern s16 D_801DDAE0[];
extern s16 D_801DDB0C[];
extern s16 D_801DDB3C[];
extern s16 D_801DDB6C[];
extern s16 D_801DDB98[];
extern s16 D_801DDBC4[];
extern s16 D_801DDBF0[];
extern s16 D_801DDC10[];
extern s16 D_801DDC3C[];
extern s16 D_801DDC68[];
extern s16 D_801DDC88[];
extern s16 D_801DDCB4[];
extern s16 D_801DDCE0[];
extern s16 D_801DDD00[];
extern s16 D_801DDD30[];
extern s16 D_801DDD60[];
extern s16 D_801DDD8C[];
extern s16 D_801DDDB8[];
extern s16 D_801DDDE4[];
extern s16 D_801DDE04[];
extern s16 D_801DDE30[];
extern s16 D_801DDE5C[];
extern s16 D_801DDE7C[];
extern s16 D_801DDEA8[];
extern s16 D_801DDED4[];
extern u8 D_801A8130[];
extern u8 D_801A823C[];
extern u8 D_801A84F4[];
extern EffectAnimSet *D_801A8C24;
extern func_800B2A84_List D_801A8C4C;
extern func_801A7D1C_arg0 D_801A8C5C[1];
extern D_801A8C80_Struct D_801ACE08;

s32 func_801A74E8(func_801A59C0_arg0 *arg0);
s32 func_801A7D1C(func_801A7D1C_arg0 *arg0);

typedef struct {
    /** 0x00 */ u8 pad0[0x2C];
    /** 0x2C */ s32 unk2C;
    /** 0x30 */ u8 pad30[0x4];
    /** 0x34 */ u8 *unk34;
} func_801A74E8_unused; /* 0x38 */

static POLY_F4 *func_801A6E60(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, POLY_F4 *arg6);

#ifdef NON_MATCHING
void func_801A32D0(func_801A32D0_arg0 *arg0, u32 *arg1, s32 arg2) {
    EffectMeshTri *tri = (EffectMeshTri *)arg0->unk0;
    EffectMeshQuad *quad;
    POLY_FT3 *ft3 = (POLY_FT3 *)arg0->unk5C;
    POLY_FT4 *ft4;
    POLY_GT3 *gt3;
    POLY_GT4 *gt4;
    POLY_GT3 *shadow3;
    POLY_GT4 *shadow4;
    func_801A32D0_vertex *verts = arg0->unk4;
    u32 *ot;
    u32 level;
    s32 i;

    for (i = 0; i < arg0->unk8; i++, tri++) {
        arg0->unk1C[0] = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[1] = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[2] = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
        if ((s16)(arg0->unk1C[0].unk4 | arg0->unk1C[1].unk4 | arg0->unk1C[2].unk4) > 0) {
            gte_ldsxy3(*(s32 *)&arg0->unk1C[0].unk0, *(s32 *)&arg0->unk1C[1].unk0, *(s32 *)&arg0->unk1C[2].unk0);
            gte_nclip();
            gte_stopz(&arg0->unk3C);
            if (arg0->unk3C >= 0) {
                gte_ldsz3((s32)arg0->unk1C[0].unk4, (s32)arg0->unk1C[1].unk4, (s32)arg0->unk1C[2].unk4);
                gte_avsz3();
                gte_stotz(&arg0->unk44);
                ot = &arg1[arg0->unk44 >> arg2];
                if ((arg0->unk1C[0].unk6 | arg0->unk1C[1].unk6 | arg0->unk1C[2].unk6) == 0) {
                    ft3->tag = EFFECT_PRIM_TAG(POLY_FT3);
                    *(u32 *)&ft3->r0 = arg0->unk14 | EFFECT_PRIM_CODE(0x24);
                    *(u32 *)&ft3->x0 = *(u32 *)&arg0->unk1C[0].unk0;
                    *(u32 *)&ft3->x1 = *(u32 *)&arg0->unk1C[1].unk0;
                    *(u32 *)&ft3->x2 = *(u32 *)&arg0->unk1C[2].unk0;
                    *(u32 *)&ft3->u0 = tri->uv0;
                    *(u32 *)&ft3->u1 = *(u32 *)&tri->uv1;
                    *(u16 *)&ft3->u2 = tri->uv2;
                    addPrim(ot, ft3);
                    ft3++;
                } else if ((arg0->unk1C[0].unk6 & arg0->unk1C[1].unk6 & arg0->unk1C[2].unk6) == 0x80) {
                    ft3->tag = EFFECT_PRIM_TAG(POLY_FT3);
                    *(u32 *)&ft3->r0 = arg0->unk14 | EFFECT_PRIM_CODE(0x24);
                    *(u32 *)&ft3->x0 = *(u32 *)&arg0->unk1C[0].unk0;
                    *(u32 *)&ft3->x1 = *(u32 *)&arg0->unk1C[1].unk0;
                    *(u32 *)&ft3->x2 = *(u32 *)&arg0->unk1C[2].unk0;
                    *(u32 *)&ft3->u0 = tri->uv0;
                    *(u32 *)&ft3->u1 = *(u32 *)&tri->uv1;
                    *(u16 *)&ft3->u2 = tri->uv2;
                    ft3->tpage += arg0->unk4E;
                    ft3->clut += arg0->unk50;
                    addPrim(ot, ft3);
                    ft3++;
                } else {
                    gt3 = (POLY_GT3 *)ft3;
                    ft3 = (POLY_FT3 *)(gt3 + 1);
                    shadow3 = arg0->unk60;
                    arg0->unk60 = shadow3 + 1;
                    gt3->tag = shadow3->tag = EFFECT_PRIM_TAG(POLY_GT3);
                    *(u32 *)&gt3->x0 = *(u32 *)&shadow3->x0 = *(u32 *)&arg0->unk1C[0].unk0;
                    *(u32 *)&gt3->x1 = *(u32 *)&shadow3->x1 = *(u32 *)&arg0->unk1C[1].unk0;
                    *(u32 *)&gt3->x2 = *(u32 *)&shadow3->x2 = *(u32 *)&arg0->unk1C[2].unk0;
                    *(u32 *)&gt3->u0 = *(u32 *)&shadow3->u0 = tri->uv0;
                    *(u32 *)&gt3->u1 = *(u32 *)&shadow3->u1 = *(u32 *)&tri->uv1;
                    *(u16 *)&gt3->u2 = *(u16 *)&shadow3->u2 = tri->uv2;
                    level = arg0->unk1C[0].unk6;
                    level |= (level << 16) | (level << 8);
                    *(u32 *)&gt3->r0 = level | EFFECT_PRIM_CODE(0x34);
                    *(u32 *)&shadow3->r0 = 0x36808080 - level;
                    level = arg0->unk1C[1].unk6;
                    level |= (level << 16) | (level << 8);
                    *(u32 *)&gt3->r1 = level;
                    *(u32 *)&shadow3->r1 = 0x808080 - level;
                    level = arg0->unk1C[2].unk6;
                    level |= (level << 16) | (level << 8);
                    *(u32 *)&gt3->r2 = level;
                    *(u32 *)&shadow3->r2 = 0x808080 - level;
                    addPrim(ot, shadow3);
                    gt3->tpage += arg0->unk4E;
                    gt3->clut += arg0->unk50;
                    addPrim(ot, gt3);
                }
            }
        }
    }
    quad = (EffectMeshQuad *)tri;
    ft4 = (POLY_FT4 *)ft3;
    for (i = 0; i < arg0->unkA; i++, quad++) {
        arg0->unk1C[0] = verts[quad->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[1] = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[2] = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[3] = verts[quad->idx3 & EFFECT_MESH_INDEX_MASK];
        if ((s16)(arg0->unk1C[0].unk4 | arg0->unk1C[1].unk4 | arg0->unk1C[2].unk4 | arg0->unk1C[3].unk4) > 0) {
            gte_ldsxy3(*(s32 *)&arg0->unk1C[0].unk0, *(s32 *)&arg0->unk1C[1].unk0, *(s32 *)&arg0->unk1C[2].unk0);
            gte_nclip();
            gte_stopz(&arg0->unk3C);
            if (arg0->unk3C >= 0) {
                gte_ldsz4((s32)arg0->unk1C[0].unk4, (s32)arg0->unk1C[1].unk4, (s32)arg0->unk1C[2].unk4, (s32)arg0->unk1C[3].unk4);
                gte_avsz4();
                gte_stotz(&arg0->unk44);
                ot = &arg1[arg0->unk44 >> arg2];
                if ((arg0->unk1C[0].unk6 | arg0->unk1C[1].unk6 | arg0->unk1C[2].unk6) == 0) {
                    ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
                    *(u32 *)&ft4->r0 = arg0->unk14 | EFFECT_PRIM_CODE(0x2C);
                    *(u32 *)&ft4->x0 = *(u32 *)&arg0->unk1C[0].unk0;
                    *(u32 *)&ft4->x1 = *(u32 *)&arg0->unk1C[1].unk0;
                    *(u32 *)&ft4->x2 = *(u32 *)&arg0->unk1C[2].unk0;
                    *(u32 *)&ft4->x3 = *(u32 *)&arg0->unk1C[3].unk0;
                    *(u32 *)&ft4->u0 = quad->uv0;
                    *(u32 *)&ft4->u1 = *(u32 *)&quad->uv1;
                    *(u16 *)&ft4->u2 = quad->uv2;
                    *(u16 *)&ft4->u3 = quad->uv3;
                    addPrim(ot, ft4);
                    ft4++;
                } else if ((arg0->unk1C[0].unk6 & arg0->unk1C[1].unk6 & arg0->unk1C[2].unk6) == 0x80) {
                    ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
                    *(u32 *)&ft4->r0 = arg0->unk14 | EFFECT_PRIM_CODE(0x2C);
                    *(u32 *)&ft4->x0 = *(u32 *)&arg0->unk1C[0].unk0;
                    *(u32 *)&ft4->x1 = *(u32 *)&arg0->unk1C[1].unk0;
                    *(u32 *)&ft4->x2 = *(u32 *)&arg0->unk1C[2].unk0;
                    *(u32 *)&ft4->x3 = *(u32 *)&arg0->unk1C[3].unk0;
                    *(u32 *)&ft4->u0 = quad->uv0;
                    *(u32 *)&ft4->u1 = *(u32 *)&quad->uv1;
                    *(u16 *)&ft4->u2 = quad->uv2;
                    *(u16 *)&ft4->u3 = quad->uv3;
                    ft4->tpage += arg0->unk4E;
                    ft4->clut += arg0->unk50;
                    addPrim(ot, ft4);
                    ft4++;
                } else {
                    gt4 = (POLY_GT4 *)ft4;
                    ft4 = (POLY_FT4 *)(gt4 + 1);
                    shadow4 = arg0->unk60;
                    arg0->unk60 = shadow4 + 1;
                    gt4->tag = shadow4->tag = EFFECT_PRIM_TAG(POLY_GT4);
                    *(u32 *)&gt4->x0 = *(u32 *)&shadow4->x0 = *(u32 *)&arg0->unk1C[0].unk0;
                    *(u32 *)&gt4->x1 = *(u32 *)&shadow4->x1 = *(u32 *)&arg0->unk1C[1].unk0;
                    *(u32 *)&gt4->x2 = *(u32 *)&shadow4->x2 = *(u32 *)&arg0->unk1C[2].unk0;
                    *(u32 *)&gt4->x3 = *(u32 *)&shadow4->x3 = *(u32 *)&arg0->unk1C[3].unk0;
                    *(u32 *)&gt4->u0 = *(u32 *)&shadow4->u0 = quad->uv0;
                    *(u32 *)&gt4->u1 = *(u32 *)&shadow4->u1 = *(u32 *)&quad->uv1;
                    *(u16 *)&gt4->u2 = *(u16 *)&shadow4->u2 = quad->uv2;
                    *(u16 *)&gt4->u3 = *(u16 *)&shadow4->u3 = quad->uv3;
                    level = arg0->unk1C[0].unk6;
                    level |= (level << 16) | (level << 8);
                    *(u32 *)&gt4->r0 = level | EFFECT_PRIM_CODE(0x3C);
                    *(u32 *)&shadow4->r0 = 0x3E808080 - level;
                    level = arg0->unk1C[1].unk6;
                    level |= (level << 16) | (level << 8);
                    *(u32 *)&gt4->r1 = level;
                    *(u32 *)&shadow4->r1 = 0x808080 - level;
                    level = arg0->unk1C[2].unk6;
                    level |= (level << 16) | (level << 8);
                    *(u32 *)&gt4->r2 = level;
                    *(u32 *)&shadow4->r2 = 0x808080 - level;
                    level = arg0->unk1C[3].unk6;
                    level |= (level << 16) | (level << 8);
                    *(u32 *)&gt4->r3 = level;
                    *(u32 *)&shadow4->r3 = 0x808080 - level;
                    addPrim(ot, shadow4);
                    gt4->tpage += arg0->unk4E;
                    gt4->clut += arg0->unk50;
                    addPrim(ot, gt4);
                }
            }
        }
    }
    arg0->unk5C = (s32)ft4;
}
#else
INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A32D0);
#endif

static void func_801A3CA0(EffectMesh *arg0, func_801A32D0_arg0 *arg1, u32 *arg2, s32 arg3) {
    u32 *part = arg0->parts;
    EffectJoint *joints = arg0->skeleton->joints;
    s32 parts = *part++;
    s32 i;
    s32 j;
    s32 count;
    s32 bit;
    MATRIX *mtx;

    for (i = 0; i < parts; i++) {
        arg1->unk54 = (s16 *)((u8 *)arg0->parts + *part++);
        bit = 1 << i;
        if (arg1->unk18 & bit) {
            arg1->unk58 = arg1->unk4;
            count = *arg1->unk54++;
            for (j = 0; j < count; j++) {
                mtx = &joints[*arg1->unk54++].mtx;
                gte_SetRotMatrix(mtx);
                gte_SetTransMatrix(mtx);
                func_801A3E50(arg1);
            }
            arg1->unk54 = (s16 *)(((intrptr_t)arg1->unk54 + 3) & ~3); // round the address up to a word
            arg1->unk8 = *arg1->unk54++;
            arg1->unkA = *arg1->unk54;
            arg1->unk54 += 5;
            arg1->unk0 = arg1->unk54;
            func_801A32D0(arg1, arg2, arg3);
        }
    }
}

#ifdef NON_MATCHING
void func_801A3E50(func_801A32D0_arg0 *arg0) {
    s16 *source = arg0->unk54;
    func_801A32D0_vertex *vertex = arg0->unk58;
    s32 count = *source++;
    s32 level;
    s32 i;

    for (i = count - 1; i != -1; i--) {
        gte_func_801A459C(source);
        gte_rt();
        source += 3;
        vertex++;
        gte_stsv(vertex - 1);
    }
    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    vertex = arg0->unk58;
    for (i = count - 1; i != -1; i--) {
        gte_ldv0(vertex);
        gte_rtps();
        level = ((vertex->unk0.vy - arg0->unk4C) >> 2) + 0x40;
        if (level < 0) {
            level = 0;
        } else if (level > 0x80) {
            level = 0x80;
        }
        gte_stsxy(&arg0->unk1C[0].unk0);
        gte_stszotz((s32 *)&arg0->unk1C[0].unk4);
        arg0->unk1C[0].unk6 = level;
        if (arg0->unk1C[0].unk4 > 0) {
            *vertex = arg0->unk1C[0];
        } else {
            vertex->unk4 = 0;
        }
        vertex++;
    }
    arg0->unk54 = source;
    arg0->unk58 = vertex;
}
#else
INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A3E50);
#endif

static void func_801A3FF0(BattleEffectSlot *arg0, s16 arg1, s16 arg2, s16 arg3) {
    func_801A3FF0_work *work;
    struct EffectAttachment *attachment;

    D_800FA5F0 = func_800BC060(arg0, &D_800FA5E8->ot[4095], 16, D_800FA5F0);
    work = func_800B3698(sizeof(func_801A3FF0_work));
    attachment = &arg0->unk060;
    work->unk20.unk4C = arg1;
    work->unk20.unk4E = arg2;
    work->unk20.unk50 = arg3;
    func_800BD1B4(attachment, &arg0->mtx);
    work->unk20.unkC = 0;
    work->unk20.unkE = 0;
    work->unk20.unk10 = 320;
    work->unk20.unk12 = 216;
    // D_800F085C is a byte cursor reused here as this pointer type.
    work->unk20.unk4 = (func_801A32D0_vertex *)D_800F085C;
    work->unk20.unk14 = arg0->unk028.word;
    work->unk20.unk18 = arg0->unk07C;
    work->unk20.unk5C = D_800FA5F0;
    work->unk20.unk60 = D_801A8C70;
    func_801A3CA0(attachment->mesh, &work->unk20, D_800FA5E8->ot, 0);
    D_800FA5F0 = work->unk20.unk5C;
    D_801A8C70 = work->unk20.unk60;
    func_800BC420(attachment);
    func_800B36B8(sizeof(func_801A3FF0_work));
}

static void func_801A4120(struct EffectAttachment *arg0, func_801A4120_arg1 *arg1) {
    MATRIX rotations[80];
    VECTOR scales[80];
    func_801A4120_work *work = func_800B3698(sizeof(func_801A4120_work));
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints;
    EffectJoint *joint;
    EffectJoint *parent;
    VECTOR *scale;
    s32 index;
    s32 i;

    joints = skeleton->joints;
    if (!(*(u16 *)skeleton & 0x100)) {
        for (i = 0; i < skeleton->count; i++) {
            joint = &joints[i];
            work->unk58.vx = joint->unk004.vx + arg1[i].unk8.vx;
            work->unk58.vy = joint->unk004.vy + arg1[i].unk8.vy;
            work->unk58.vz = joint->unk004.vz + arg1[i].unk8.vz;
            RotMatrixYXZ(&work->unk58, &work->unk0);
            if (joint->unk000 == -1) {
                work->unk40.vx = work->unk40.vy = work->unk40.vz = skeleton->unk002;
                ScaleMatrix(&work->unk0, &work->unk40);
                joint->mtx = work->unk0;
                joint->mtx.t[0] = (skeleton->unk008 * skeleton->unk002) >> 8;
                joint->mtx.t[1] = (skeleton->unk00A * skeleton->unk002) >> 8;
                joint->mtx.t[2] = (skeleton->unk00C * skeleton->unk002) >> 8;
            } else {
                parent = &joints[joint->unk000];
                work->unk0.t[0] = 0;
                work->unk0.t[1] = 0;
                work->unk0.t[2] = parent->unk002;
                CompMatrix(&parent->mtx, &work->unk0, &joint->mtx);
            }
        }
    } else {
        for (i = 0; i < skeleton->count; i++) {
            joint = &joints[i];
            work->unk58.vx = joint->unk004.vx + arg1[i].unk8.vx;
            work->unk58.vy = joint->unk004.vy + arg1[i].unk8.vy;
            work->unk58.vz = joint->unk004.vz + arg1[i].unk8.vz;
            RotMatrixYXZ(&work->unk58, &work->unk0);
            index = joint->unk000;
            if (index == -1) {
                work->unk40.vx = work->unk40.vy = work->unk40.vz = skeleton->unk002;
                func_800BC3B8(&work->unk0, &work->unk40, &rotations[i]);
                scales[i].vx = joint->unk004.pad * 4;
                scales[i].vy = joint->unk00C * 4;
                scales[i].vz = joint->unk00E * 4;
                func_800BC3B8(&rotations[i], &scales[i], &joint->mtx);
                joint->mtx.t[0] = (skeleton->unk008 * skeleton->unk002) >> 8;
                joint->mtx.t[1] = (skeleton->unk00A * skeleton->unk002) >> 8;
                joint->mtx.t[2] = (skeleton->unk00C * skeleton->unk002) >> 8;
            } else {
                parent = &joints[index];
                work->unk50.vx = 0;
                work->unk50.vy = 0;
                work->unk50.vz = parent->unk002;
                ApplyMatrix(&parent->mtx, &work->unk50, &work->unk40);
                joint->mtx.t[0] = work->unk40.vx + parent->mtx.t[0];
                joint->mtx.t[1] = work->unk40.vy + parent->mtx.t[1];
                joint->mtx.t[2] = work->unk40.vz + parent->mtx.t[2];
                MulMatrix0(&rotations[index], &work->unk0, &rotations[i]);
                scale = &scales[index];
                scales[i].vx = (scale->vx * joint->unk004.pad) >> 10;
                scales[i].vy = (scale->vy * joint->unk00C) >> 10;
                scales[i].vz = (scale->vz * joint->unk00E) >> 10;
                func_800BC3B8(&rotations[i], &scales[i], &joint->mtx);
            }
        }
    }
    func_800B36B8(sizeof(func_801A4120_work));
}

static void *func_801A4554(func_801A4554_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectMeshTri *tri = (EffectMeshTri *)arg0->unk0;
    EffectMeshQuad *quad;
    POLY_FT3 *ft3 = arg3;
    POLY_FT4 *ft4;
    func_801A4D8C_point *verts = arg0->unk4;

    while (--arg0->unk8 != 0xFFFF) {
        if (!(tri->tpage & FUNC_801A51AC_TPAGE_FLAG_8000)) {
            arg0->unk20[0] = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
            arg0->unk20[1] = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
            arg0->unk20[2] = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
            if ((arg0->unk20[0].unk6 | arg0->unk20[1].unk6 | arg0->unk20[2].unk6) < 0x10 && !(arg0->unk20[0].unk6 & arg0->unk20[1].unk6 & arg0->unk20[2].unk6) && arg0->unk20[0].unk7 == arg0->unk20[1].unk7 && arg0->unk20[0].unk7 == arg0->unk20[2].unk7) {
                gte_ldsxy3(*(s32 *)&arg0->unk20[0].unk0, *(s32 *)&arg0->unk20[1].unk0, *(s32 *)&arg0->unk20[2].unk0);
                gte_nclip();
                gte_stopz(&arg0->unk40);
                if (arg0->unk40 >= 0) {
                    u32 code;

                    gte_ldsz3((u16)arg0->unk20[0].unk4, (u16)arg0->unk20[1].unk4, (u16)arg0->unk20[2].unk4);
                    gte_avsz3();
                    ft3->tag = EFFECT_PRIM_TAG(POLY_FT3);
                    // The match needs the code in a local first.
                    code = ((tri->tpage & EFFECT_MESH_TPAGE_ABE) << 16) | EFFECT_PRIM_CODE(0x24);
                    *(u32 *)&ft3->r0 = arg0->unk14 | code;
                    *(u32 *)&ft3->x0 = *(u32 *)&arg0->unk20[0].unk0;
                    *(u32 *)&ft3->x1 = *(u32 *)&arg0->unk20[1].unk0;
                    *(u32 *)&ft3->x2 = *(u32 *)&arg0->unk20[2].unk0;
                    *(u32 *)&ft3->u0 = tri->uv0;
                    *(u32 *)&ft3->u1 = *(u32 *)&tri->uv1;
                    *(u16 *)&ft3->u2 = tri->uv2;
                    ft3->tpage = (ft3->tpage & ~EFFECT_MESH_TPAGE_ABE) + arg0->unk18;
                    ft3->clut += arg0->unk1A;
                    gte_stotz(&arg0->unk48);
                    addPrim(&arg1[arg0->unk48 >> arg2], ft3);
                    ft3++;
                }
            }
        }
        tri++;
    }
    quad = (EffectMeshQuad *)tri;
    ft4 = (POLY_FT4 *)ft3;
    while (--arg0->unkA != 0xFFFF) {
        if (!(quad->tpage & FUNC_801A51AC_TPAGE_FLAG_8000)) {
            arg0->unk20[0] = verts[quad->idx0 & EFFECT_MESH_INDEX_MASK];
            arg0->unk20[1] = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
            arg0->unk20[2] = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
            arg0->unk20[3] = verts[quad->idx3 & EFFECT_MESH_INDEX_MASK];
            if ((arg0->unk20[0].unk6 | arg0->unk20[1].unk6 | arg0->unk20[2].unk6 | arg0->unk20[3].unk6) < 0x10 && !(arg0->unk20[0].unk6 & arg0->unk20[1].unk6 & arg0->unk20[2].unk6 & arg0->unk20[3].unk6) && arg0->unk20[0].unk7 == arg0->unk20[1].unk7 && arg0->unk20[0].unk7 == arg0->unk20[2].unk7 && arg0->unk20[0].unk7 == arg0->unk20[3].unk7) {
                gte_ldsxy3(*(s32 *)&arg0->unk20[0].unk0, *(s32 *)&arg0->unk20[1].unk0, *(s32 *)&arg0->unk20[2].unk0);
                gte_nclip();
                gte_stopz(&arg0->unk40);
                if (arg0->unk40 >= 0) {
                    u32 code;

                    gte_ldsz4((u16)arg0->unk20[0].unk4, (u16)arg0->unk20[1].unk4, (u16)arg0->unk20[2].unk4, (u16)arg0->unk20[3].unk4);
                    gte_avsz4();
                    ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
                    code = ((quad->tpage & EFFECT_MESH_TPAGE_ABE) << 16) | EFFECT_PRIM_CODE(0x2C);
                    *(u32 *)&ft4->r0 = arg0->unk14 | code;
                    *(u32 *)&ft4->x0 = *(u32 *)&arg0->unk20[0].unk0;
                    *(u32 *)&ft4->x1 = *(u32 *)&arg0->unk20[1].unk0;
                    *(u32 *)&ft4->x2 = *(u32 *)&arg0->unk20[2].unk0;
                    *(u32 *)&ft4->x3 = *(u32 *)&arg0->unk20[3].unk0;
                    *(u32 *)&ft4->u0 = quad->uv0;
                    *(u32 *)&ft4->u1 = *(u32 *)&quad->uv1;
                    *(u16 *)&ft4->u2 = quad->uv2;
                    *(u16 *)&ft4->u3 = quad->uv3;
                    ft4->tpage = (ft4->tpage & ~EFFECT_MESH_TPAGE_ABE) + arg0->unk18;
                    ft4->clut += arg0->unk1A;
                    gte_stotz(&arg0->unk48);
                    addPrim(&arg1[arg0->unk48 >> arg2], ft4);
                    ft4++;
                }
            }
        }
        quad++;
    }
    return ft4;
}

static void *func_801A4B48(EffectMesh *arg0, func_801A4554_arg0 *arg1, u32 *arg2, s32 arg3, void *arg4) {
    s32 bit;
    s16 *stream;
    func_801A4D8C_point *out;
    u32 *part = arg0->parts;
    EffectJoint *joints = arg0->skeleton->joints;
    MATRIX *mtx;
    s32 joint;
    s32 parts = *part++;
    s32 groups;
    s32 count;
    s32 i;
    s32 j;

    for (i = 0; i < parts; i++) {
        stream = (s16 *)((u8 *)arg0->parts + *part++);
        bit = 1 << i;
        if (arg1->unk1C & bit) {
            out = arg1->unk4;
            groups = *stream++;
            for (j = 0; j < groups; j++) {
                joint = *stream++;
                if (arg1->unk50[joint].unk0.pad < 2) {
                    mtx = &joints[joint].mtx;
                    gte_SetRotMatrix(mtx);
                    gte_SetTransMatrix(mtx);
                    func_801A4D8C(&stream, &out, arg1, arg1->unk50[joint].unk0.pad == 1 ? (joint & 0xFF) | 0x80 : 0);
                } else {
                    count = *stream++;
                    stream += count * 3;
                    // The match needs the loop to count down.
                    while (--count != -1) {
                        out++->unk6 = FUNC_801A4D8C_POINT_UNK6_FLAG_10;
                    }
                }
            }
            stream = (s16 *)(((intrptr_t)stream + 3) & ~3); // round the address up to a word
            arg1->unk8 = *stream++;
            arg1->unkA = *stream++;
            stream += 4;
            arg1->unk0 = stream;
            arg4 = func_801A4554(arg1, arg2, arg3, arg4);
        }
    }
    return arg4;
}

static void func_801A4D8C(s16 **arg0, func_801A4D8C_point **arg1, func_801A4554_arg0 *arg2, s32 arg3) {
    s16 *vertex = *arg0;
    func_801A4D8C_point *point = *arg1;
    s32 count = *vertex++;

    // An ascending loop doesn't match.
    while (--count != -1) {
        gte_func_801A459C(vertex);
        gte_rtps();
        vertex += 3;
        gte_stsxy(&arg2->unk20[0].unk0);
        gte_stszotz(&arg2->unk20[0].unk4);
        if (arg2->unk20[0].unk4 <= 0) {
            point->unk6 = FUNC_801A4D8C_POINT_UNK6_FLAG_10;
        } else {
            arg2->unk20[0].unk6 = 0;
            arg2->unk20[0].unk7 = arg3;
            if (arg2->unk20[0].unk0 < arg2->unkC) {
                arg2->unk20[0].unk6 |= FUNC_801A4D8C_POINT_UNK6_FLAG_1;
            } else if (arg2->unk20[0].unk0 >= arg2->unk10) {
                arg2->unk20[0].unk6 |= FUNC_801A4D8C_POINT_UNK6_FLAG_2;
            }
            if (arg2->unk20[0].unk2 < arg2->unkE) {
                arg2->unk20[0].unk6 |= FUNC_801A4D8C_POINT_UNK6_FLAG_4;
            } else if (arg2->unk20[0].unk2 >= arg2->unk12) {
                arg2->unk20[0].unk6 |= FUNC_801A4D8C_POINT_UNK6_FLAG_8;
            }
            *point = arg2->unk20[0];
        }
        point++;
    }
    *arg0 = vertex;
    *arg1 = point;
}

static void func_801A4EE4(BattleEffectSlot *arg0, func_801A4120_arg1 *arg1, s16 arg2, s16 arg3) {
    func_801A4554_arg0 *work = func_800B3698(sizeof(func_801A4554_arg0));
    struct EffectAttachment *attachment = &arg0->unk060;
    EffectSkeleton *skeleton;
    EffectJoint *joint;
    func_801A4120_arg1 *part;
    s32 i;

    D_800FA5F0 = func_800BC060(arg0, &D_800FA5E8->ot[4095], 16, D_800FA5F0);
    func_801A4120(attachment, arg1);
    skeleton = attachment->mesh->skeleton;
    joint = skeleton->joints;
    part = arg1;
    for (i = 0; i < skeleton->count; i++) {
        CompMatrix(&arg0->mtx, &joint->mtx, &joint->mtx);
        joint->mtx.t[0] += part->unk0.vx;
        joint->mtx.t[1] += part->unk0.vy;
        joint->mtx.t[2] += part->unk0.vz;
        CompMatrix(&D_800F02C8, &joint->mtx, &joint->mtx);
        part++;
        joint++;
    }
    work->unk18 = arg2;
    work->unk1A = arg3;
    work->unk50 = arg1;
    work->unkC = 0;
    work->unkE = 0;
    work->unk10 = 320;
    work->unk12 = 216;
    // D_800F085C is a byte cursor reused here as this pointer type.
    work->unk4 = (func_801A4D8C_point *)D_800F085C;
    *(s32 *)&work->unk14 = arg0->unk028.word;
    work->unk1C = arg0->unk07C;
    D_800FA5F0 = (s32)func_801A4B48(attachment->mesh, work, D_800FA5E8->ot, 0, (void *)D_800FA5F0);
    func_801A4120(attachment, arg1);
    func_800B36B8(sizeof(func_801A4554_arg0));
}

void func_801A50D4(s32 arg0, s32 arg1, SVECTOR *arg2) {
    SVECTOR pos;
    EffectJoint *parent;
    EffectJoint *joints = D_801A8C28->unk060.mesh->skeleton->joints;
    EffectJoint *joint = &joints[arg0];

    *(s32 *)&pos = 0; // vx and vy
    if (joint->unk000 >= 0) {
        parent = joints + joint->unk000;
        pos.vz = parent->unk002 * arg1 >> 12;
    } else {
        pos.vz = 0;
    }
    SetRotMatrix(&joint->mtx);
    SetTransMatrix(&joint->mtx);
    gte_ldv0(&pos);
    gte_rt();
    gte_stsv(arg2);
}

static void func_801A51AC(func_801A51AC_arg0 *arg0) {
    EffectMeshTri *triangle = (EffectMeshTri *)arg0->unk0;
    EffectMeshQuad *quad;

    while (--arg0->unk4 != 0xFFFF) {
        triangle->tpage &= FUNC_801A51AC_MASK_7FFF;
        triangle++;
    }
    quad = (EffectMeshQuad *)triangle;
    while (--arg0->unk6 != 0xFFFF) {
        quad->tpage &= FUNC_801A51AC_MASK_7FFF;
        quad++;
    }
}

static void func_801A5258(EffectMesh *arg0, func_801A51AC_arg0 *arg1) {
    u32 *part = arg0->parts;
    s32 parts = *part++;
    s16 *stream;
    s32 groups;
    s32 count;
    s32 i;
    s32 j;

    for (i = 0; i < parts; i++) {
        stream = (s16 *)((u8 *)arg0->parts + *part++);
        groups = *stream++;
        for (j = 0; j < groups; j++) {
            stream++;
            count = *stream++;
            stream += count * 3;
        }
        stream = (s16 *)(((intrptr_t)stream + 3) & ~3); // round the address up to a word
        arg1->unk4 = *stream++;
        arg1->unk6 = *stream;
        stream += 5;
        arg1->unk0 = stream;
        func_801A51AC(arg1);
    }
}

static void func_801A5344(BattleEffectSlot *arg0) {
    struct EffectAttachment *attachment = &arg0->unk060;
    func_801A51AC_arg0 *work = func_800B3698(sizeof(func_801A51AC_arg0));

    func_801A5258(attachment->mesh, work);
    func_800B36B8(sizeof(func_801A51AC_arg0));
}

static void func_801A5384(func_801A59C0_arg0 *arg0) {
    SVECTOR *work;
    func_801A5958_shard *shard;
    POLY_FT4 *p;
    s32 flags;
    s32 i;

    SetRotMatrix(&D_800F02C8);
    SetTransMatrix(&D_800F02C8);
    work = func_800B3698(sizeof(SVECTOR));
    shard = arg0->unkF24;
    // The match needs the count to go down.
    for (i = FUNC_801A5958_SHARD_COUNT - 1; i != -1; shard++, i--) {
        p = D_801A8C70;
        if (shard->unk0.pad == 0) {
            continue;
        }
        work->vx = shard->unk0.vx + shard->unk14[0].unk0;
        work->vy = shard->unk0.vy + shard->unk14[0].unk2;
        work->vz = shard->unk0.vz + shard->unk14[0].unk4;
        gte_ldv0(work);
        work->vx = shard->unk0.vx + shard->unk14[1].unk0;
        work->vy = shard->unk0.vy + shard->unk14[1].unk2;
        work->vz = shard->unk0.vz + shard->unk14[1].unk4;
        gte_ldv1(work);
        work->vx = shard->unk0.vx + shard->unk14[2].unk0;
        work->vy = shard->unk0.vy + shard->unk14[2].unk2;
        work->vz = shard->unk0.vz + shard->unk14[2].unk4;
        gte_ldv2(work);
        gte_rtpt();
        *(s32 *)&p->u0 = *(s32 *)&shard->unk2C;
        *(s32 *)&p->u1 = *(s32 *)&shard->unk30;
        *(u16 *)&p->u2 = shard->unk34;
        gte_stsxy3(&p->x0, &p->x1, &p->x2);
        flags = 0;
        if ((u16)p->x0 > 320) {
            flags = 1;
        }
        if ((u16)p->x1 > 320) {
            flags |= 2;
        }
        if ((u16)p->x2 > 320) {
            flags |= 4;
        }
        if ((u16)p->y0 > 216) {
            flags |= 0x10;
        }
        if ((u16)p->y1 > 216) {
            flags |= 0x20;
        }
        if ((u16)p->y2 > 216) {
            flags |= 0x40;
        }
        if (shard->unk0.pad == 2) {
            work->vx = shard->unk0.vx + shard->unk14[3].unk0;
            work->vy = shard->unk0.vy + shard->unk14[3].unk2;
            work->vz = shard->unk0.vz + shard->unk14[3].unk4;
            gte_ldv0(work);
            gte_rtps();
            *(u16 *)&p->u3 = shard->unk36;
            gte_stsxy(&p->x3);
            gte_avsz4();
            if ((u16)p->x3 > 320) {
                flags |= 8;
            }
            if ((u16)p->y3 > 216) {
                flags |= 0x80;
            }
            if ((flags & 0xF) == 0xF || (flags & 0xF0) == 0xF0) {
                continue;
            }
            gte_stotz((s32 *)work);
            if (work->vx <= 0) {
                continue;
            }
            setlen(p, 9);
            *(u32 *)&p->r0 = 0x2CF0F0F0;
            D_801A8C70 = (POLY_FT4 *)D_801A8C70 + 1;
        } else {
            gte_avsz3();
            if ((flags & 7) == 7 || (flags & 0x70) == 0x70) {
                continue;
            }
            setlen(p, 7);
            *(u32 *)&p->r0 = 0x24F0F0F0;
            gte_stotz((s32 *)work);
            if (work->vx <= 0) {
                continue;
            }
            D_801A8C70 = (POLY_FT3 *)D_801A8C70 + 1;
        }
        addPrim(&D_800FA5E8->ot[(work->vx >> 2) - 17], p);
    }
    func_800B36B8(sizeof(SVECTOR));
}

static void func_801A5758(func_801A59C0_arg0 *arg0) {
    func_801A5958_shard *shard;
    s32 i;

    // The match needs the count to go down.
    for (i = FUNC_801A5958_SHARD_COUNT, shard = arg0->unkF24; i != 0; shard++, i--) {
        if (shard->unk0.pad == 0) {
            continue;
        }
        if (--shard->unkE == 0) {
kill:
            shard->unk0.pad = 0;
            arg0->unk4724 = shard;
            continue;
        }
        gte_SetRotMatrix(shard->unk10);
        gte_ldv0(&shard->unk14[0]);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stsv(&shard->unk14[0]);
        gte_func_801A459C(&shard->unk14[1]);
        gte_mvmva(1, 0, 0, 3, 0);
        if (*(s32 *)&shard->unk14[0] == 0 && shard->unk14[0].unk4 == 0) {
            goto kill;
        }
        gte_stsv(&shard->unk14[1]);
        gte_ldv0(&shard->unk14[2]);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stsv(&shard->unk14[2]);
        gte_func_801A459C(&shard->unk14[3]);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stsv(&shard->unk14[3]);
        shard->unk0.vx += shard->unk8;
        shard->unk0.vy += shard->unkA;
        shard->unk0.vz += shard->unkC;
    }
}

static s32 func_801A592C(void) {

    D_801A8C74 = (D_801A8C74 * 128 - D_801A8C74 - D_801A8C74 - D_801A8C74 + 14) & 0x7FFF;
    return D_801A8C74;
}

static func_801A5958_shard *func_801A5958(func_801A59C0_arg0 *arg0) {
    func_801A5958_shard *shard = arg0->unk4724;
    s32 i;

    if (shard->unk0.pad == 0) {
found:
        if (shard >= &arg0->unkF24[FUNC_801A5958_SHARD_COUNT - 1]) {
            arg0->unk4724 = arg0->unkF24;
        } else {
            arg0->unk4724 = shard + 1;
        }
        return shard;
    }
    // The match needs the count to go down.
    for (shard = arg0->unkF24, i = FUNC_801A5958_SHARD_COUNT; i != 0; i--, shard++) {
        if (shard->unk0.pad == 0) {
            goto found;
        }
    }
    return NULL;
}

static func_801A59C0_spark *func_801A59C0(func_801A59C0_arg0 *arg0) {
    func_801A59C0_spark *spark = arg0->unkF20;
    s32 i;

    if (spark->unk0.pad == 0) {
found:
        if (spark >= &arg0->unk720[FUNC_801A59C0_SPARK_COUNT - 1]) {
            arg0->unkF20 = arg0->unk720;
        } else {
            arg0->unkF20 = spark + 1;
        }
        return spark;
    }
    // The match needs the count to go down.
    for (spark = arg0->unk720, i = FUNC_801A59C0_SPARK_COUNT; i != 0; i--, spark++) {
        if (spark->unk0.pad == 0) {
            goto found;
        }
    }
    return NULL;
}

static void func_801A5A28(func_801A59C0_arg0 *arg0, SVECTOR *arg1) {
    func_801A59C0_spark *spark = func_801A59C0(arg0);

    if (spark != NULL) {
        spark->unk0 = *arg1;
        spark->unk0.pad = 11;
        spark->unk8 = ONE;
        *(s32 *)&spark->unkC = 0;
        spark->unkC = 0;
        spark->unkD = -(func_801A592C() & 7);
        spark->unkE = -(func_801A592C() & 0x1F) - 0x40;
        spark->unkF = 1;
    }
}

void func_801A5AC8(func_801A5AC8_arg0 *arg0) {
    EffectMeshTri *tri = (EffectMeshTri *)arg0->unk0;
    EffectMeshQuad *quad;
    SVECTOR *verts = arg0->unk4;
    func_801A5958_shard *shard;

    while (--arg0->unk8 != 0xFFFF) {
        if (!(tri->tpage & FUNC_801A51AC_TPAGE_FLAG_8000)) {
            arg0->unk24[0] = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
            arg0->unk24[1] = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
            arg0->unk24[2] = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
            if (((u8)arg0->unk24[0].pad & (u8)arg0->unk24[1].pad & (u8)arg0->unk24[2].pad) && arg0->unk24[0].pad == arg0->unk24[1].pad && arg0->unk24[0].pad == arg0->unk24[2].pad) {
                s32 x;
                s32 y;
                s32 z;

                shard = func_801A5958(arg0->unk1C);
                if (shard == NULL) {
                    return;
                }
                x = (arg0->unk24[0].vx + arg0->unk24[1].vx + arg0->unk24[2].vx) / 3;
                shard->unk0.vx = x;
                y = (arg0->unk24[0].vy + arg0->unk24[1].vy + arg0->unk24[2].vy) / 3;
                shard->unk0.vy = y;
                z = (arg0->unk24[0].vz + arg0->unk24[1].vz + arg0->unk24[2].vz) / 3;
                shard->unk0.vz = z;
                shard->unk0.pad = 1;
                shard->unk14[0].unk0 = arg0->unk24[0].vx - x;
                shard->unk14[0].unk2 = arg0->unk24[0].vy - y;
                shard->unk14[0].unk4 = arg0->unk24[0].vz - z;
                shard->unk14[1].unk0 = arg0->unk24[1].vx - x;
                shard->unk14[1].unk2 = arg0->unk24[1].vy - y;
                shard->unk14[1].unk4 = arg0->unk24[1].vz - z;
                shard->unk14[2].unk0 = arg0->unk24[2].vx - x;
                shard->unk14[2].unk2 = arg0->unk24[2].vy - y;
                shard->unk14[2].unk4 = arg0->unk24[2].vz - z;
                shard->unk8 = ((func_801A592C() & arg0->unk16) - (arg0->unk16 >> 1)) >> 2;
                shard->unkC = -(func_801A592C() & arg0->unk16) - (arg0->unk16 >> 1);
                shard->unkA = -(func_801A592C() & arg0->unk16) >> 1;
                shard->unkE = (func_801A592C() & 7) + 4;
                *(u32 *)&shard->unk2C = tri->uv0;
                *(u32 *)&shard->unk30 = *(u32 *)&tri->uv1;
                shard->unk34 = tri->uv2;
                shard->unk32 += arg0->unk18;
                shard->unk2E += arg0->unk1A;
                shard->unk10 = &arg0->unk54[func_801A592C() & (FUNC_801A5958_ROTATION_COUNT - 1)];
                tri->tpage |= FUNC_801A51AC_TPAGE_FLAG_8000;
                if (func_801A592C() < 0x2000) {
                    func_801A5A28(arg0->unk1C, &shard->unk0);
                }
            }
        }
        tri++;
    }
    quad = (EffectMeshQuad *)tri;
    while (--arg0->unkA != 0xFFFF) {
        if (!(quad->tpage & FUNC_801A51AC_TPAGE_FLAG_8000)) {
            arg0->unk24[0] = verts[quad->idx0 & EFFECT_MESH_INDEX_MASK];
            arg0->unk24[1] = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
            arg0->unk24[2] = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
            arg0->unk24[3] = verts[quad->idx3 & EFFECT_MESH_INDEX_MASK];
            if (((u8)arg0->unk24[0].pad & (u8)arg0->unk24[1].pad & (u8)arg0->unk24[2].pad & (u8)arg0->unk24[3].pad) && arg0->unk24[0].pad == arg0->unk24[1].pad && arg0->unk24[0].pad == arg0->unk24[2].pad && arg0->unk24[0].pad == arg0->unk24[3].pad) {
                s32 x;
                s32 y;
                s32 z;

                shard = func_801A5958(arg0->unk1C);
                if (shard == NULL) {
                    return;
                }
                x = (arg0->unk24[0].vx + arg0->unk24[1].vx + arg0->unk24[2].vx + arg0->unk24[3].vx) / 4;
                shard->unk0.vx = x;
                y = (arg0->unk24[0].vy + arg0->unk24[1].vy + arg0->unk24[2].vy + arg0->unk24[3].vy) / 4;
                shard->unk0.vy = y;
                z = (arg0->unk24[0].vz + arg0->unk24[1].vz + arg0->unk24[2].vz + arg0->unk24[3].vz) / 4;
                shard->unk0.vz = z;
                shard->unk0.pad = 2;
                shard->unk14[0].unk0 = arg0->unk24[0].vx - x;
                shard->unk14[0].unk2 = arg0->unk24[0].vy - y;
                shard->unk14[0].unk4 = arg0->unk24[0].vz - z;
                shard->unk14[1].unk0 = arg0->unk24[1].vx - x;
                shard->unk14[1].unk2 = arg0->unk24[1].vy - y;
                shard->unk14[1].unk4 = arg0->unk24[1].vz - z;
                shard->unk14[2].unk0 = arg0->unk24[2].vx - x;
                shard->unk14[2].unk2 = arg0->unk24[2].vy - y;
                shard->unk14[2].unk4 = arg0->unk24[2].vz - z;
                shard->unk14[3].unk0 = arg0->unk24[3].vx - x;
                shard->unk14[3].unk2 = arg0->unk24[3].vy - y;
                shard->unk14[3].unk4 = arg0->unk24[3].vz - z;
                shard->unk8 = (func_801A592C() & arg0->unk16) - (arg0->unk16 >> 1);
                shard->unkC = -(func_801A592C() & arg0->unk16) - (arg0->unk16 >> 1);
                shard->unkA = -(func_801A592C() & arg0->unk16);
                shard->unkE = (func_801A592C() & 7) + 4;
                *(u32 *)&shard->unk2C = quad->uv0;
                *(u32 *)&shard->unk30 = *(u32 *)&quad->uv1;
                shard->unk34 = quad->uv2;
                shard->unk36 = quad->uv3;
                shard->unk32 += arg0->unk18;
                shard->unk2E += arg0->unk1A;
                shard->unk10 = &arg0->unk54[func_801A592C() & (FUNC_801A5958_ROTATION_COUNT - 1)];
                quad->tpage |= FUNC_801A51AC_TPAGE_FLAG_8000;
                if (func_801A592C() < 0x2000) {
                    func_801A5A28(arg0->unk1C, &shard->unk0);
                }
            }
        }
        quad++;
    }
}

void func_801A6294(EffectMesh *arg0, func_801A5AC8_arg0 *arg1) {
    s16 *stream;
    SVECTOR *out;
    u32 *part = arg0->parts;
    EffectJoint *joints = arg0->skeleton->joints;
    MATRIX *mtx;
    s32 joint;
    s32 parts = *part++;
    s32 groups;
    s32 count;
    s32 i;
    s32 j;

    for (i = 0; i < parts; i++) {
        stream = (s16 *)((u8 *)arg0->parts + *part++);
        if (arg1->unk10 & (1 << i)) {
            out = arg1->unk4;
            groups = *stream++;
            for (j = 0; j < groups; j++) {
                joint = *stream++;
                if (arg1->unk20[joint].unk0.pad < 2) {
                    mtx = &joints[joint].mtx;
                    gte_SetRotMatrix(mtx);
                    gte_SetTransMatrix(mtx);
                    func_801A64B4(&stream, &out, arg1, arg1->unk20[joint].unk0.pad == 1 ? (joint << 24) >> 16 : 0);
                } else {
                    count = *stream++;
                    stream += count * 3;
                    // The match needs the loop to count down.
                    while (--count != -1) {
                        out->pad = 0;
                        out++;
                    }
                }
            }
            stream = (s16 *)(((intrptr_t)stream + 3) & ~3);
            arg1->unk8 = *stream++;
            arg1->unkA = *stream++;
            stream += 4;
            arg1->unk0 = stream;
            func_801A5AC8(arg1);
        }
    }
}

#ifdef NON_MATCHING
void func_801A64B4(s16 **arg0, SVECTOR **arg1, func_801A5AC8_arg0 *arg2, s32 arg3) {
    s16 *stream = *arg0;
    SVECTOR *out = *arg1;
    s32 count = *stream++;
    s32 i;

    // An ascending loop doesn't match.
    for (i = count - 1; i != -1; i--) {
        gte_func_801A459C(stream);
        gte_rt();
        stream += 3;
        out->pad = arg3;
        out++;
        gte_stsv(out - 1);
    }
    arg3 |= 1;
    out = *arg1;
    for (i = count - 1; i != -1; i--) {
        if (arg2->unk14 >= out->vy) {
            out->pad = arg3;
        }
        out++;
    }
    *arg0 = stream;
    *arg1 = out;
}
#else
INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A64B4);
#endif

static void func_801A657C(BattleEffectSlot *arg0, func_801A4120_arg1 *arg1, func_801A5958_rotation *arg2, s32 arg3, s32 arg4, s16 arg5, s16 arg6) {
    struct EffectAttachment *attachment = &arg0->unk060;
    EffectSkeleton *skeleton;
    func_801A5AC8_arg0 *work;
    EffectJoint *joint;
    func_801A4120_arg1 *part;
    s32 i;

    func_801A4120(attachment, arg1);
    skeleton = attachment->mesh->skeleton;
    joint = skeleton->joints;
    part = arg1;
    for (i = 0; i < skeleton->count; i++) {
        CompMatrix(&arg0->mtx, &joint->mtx, &joint->mtx);
        joint->mtx.t[0] += part->unk0.vx;
        joint->mtx.t[1] += part->unk0.vy;
        joint->mtx.t[2] += part->unk0.vz;
        part++;
        joint++;
    }
    work = func_800B3698(sizeof(func_801A5AC8_arg0));
    work->unk16 = arg4;
    work->unk20 = arg1;
    work->unk14 = arg3;
    work->unk54 = arg2;
    work->unk18 = arg5;
    work->unk1A = arg6;
    work->unk1C = &D_801A8C80->unkA80;
    // D_800F085C is a byte cursor reused here as this pointer type.
    work->unk4 = (SVECTOR *)D_800F085C;
    work->unkC = arg0->unk028.word;
    work->unk10 = arg0->unk07C;
    func_801A6294(attachment->mesh, work);
    func_800B36B8(sizeof(func_801A5AC8_arg0));
}

static s16 *func_801A6718(s16 *arg0) {
    POLY_F4 *poly = D_801A8C70;

    D_801A8C70 = poly + 1;
    poly->x1 = poly->x3 = 320;
    poly->y0 = poly->y1 = poly->x2 = poly->x0 = 0;
    poly->y2 = poly->y3 = 216;
    poly->r0 = *arg0++;
    poly->g0 = *arg0++;
    poly->b0 = *arg0++;
    setPolyF4(poly);
    setSemiTrans(poly, 1);
    addPrim(&D_800FA5E8->frontOT[3], poly);
    return arg0;
}

s32 func_801A67C8(func_801A67C8_arg0 *arg0) {
    s16 *script = arg0->unk18;
    func_801A4120_arg1 *part = arg0->unk14;
    func_801A59C0_spark *spark;
    SVECTOR unused; // never used, but the match needs its stack space
    VECTOR pos;
    s32 i;

    // A while (1) around the switch keeps the match away: gcc then moves a load out of the loop.
next:
    switch (*script++) {
    case 0x1100:
        return 2;
    case 0x1000:
        part->unk0.vx = *script++;
        part->unk0.vy = *script++;
        part->unk0.vz = *script++;
        goto next;
    case 0x1001:
        part->unk0.vx += *script++;
        part->unk0.vy += *script++;
        part->unk0.vz += *script++;
        goto next;
    case 0x1002:
        arg0->unk1C.vx = *script++;
        arg0->unk1C.vy = *script++;
        arg0->unk1C.vz = *script++;
        goto next;
    case 0x1003:
        arg0->unk1C.vx += *script++;
        arg0->unk1C.vy += *script++;
        arg0->unk1C.vz += *script++;
        goto next;
    case 0x1004:
        part->unk0.vx += arg0->unk1C.vx;
        part->unk0.vy += arg0->unk1C.vy;
        part->unk0.vz += arg0->unk1C.vz;
        ApplyMatrixLV(&arg0->unkC->mtx, (VECTOR *)arg0->unkC->unk060.mesh->skeleton->joints[arg0->unk14 - arg0->unk10].mtx.t, &pos);
        pos.vy += part->unk0.vy;
        if (arg0->unk2C < pos.vy) {
            arg0->unk1C.vy = (arg0->unk1C.vy >> 2) - arg0->unk1C.vy;
            if (arg0->unk2E == 0) {
                i = 16;
                arg0->unk2E = 1;
                for (; i != 0; i--) {
                    spark = func_801A59C0(&D_801A8C80->unkA80);
                    if (spark == NULL) {
                        break;
                    }
                    func_800B3960(D_801A8C28, arg0->unk14 - arg0->unk10, rand() & 0xFFF, &spark->unk0);
                    spark->unk0.vx += part->unk0.vx + (rand() & 0x7FF) - 0x400;
                    spark->unk0.vy += part->unk0.vy;
                    spark->unk0.vz += part->unk0.vz + (rand() & 0x7FF) - 0x400;
                    spark->unk0.pad = 12;
                    spark->unk8 = (rand() & 0x7FF) + 0xC00;
                    spark->unkC = (rand() & 7) - 4;
                    spark->unkE = (rand() & 7) - 4;
                    spark->unkD = -(rand() & 7) - 8;
                    spark->unkF = 0;
                }
            }
        }
        goto next;
    case 0x1008:
        arg0->unk2C = *script++;
        goto next;
    case 0x100A:
        part->unk0.pad = 1;
        goto next;
    case 0x1010:
        part->unk8.vx = *script++;
        part->unk8.vy = *script++;
        part->unk8.vz = *script++;
        goto next;
    case 0x1011:
        part->unk8.vx += *script++;
        part->unk8.vy += *script++;
        part->unk8.vz += *script++;
        goto next;
    case 0x1012:
        arg0->unk24.vx = *script++;
        arg0->unk24.vy = *script++;
        arg0->unk24.vz = *script++;
        goto next;
    case 0x1013:
        arg0->unk24.vx += *script++;
        arg0->unk24.vy += *script++;
        arg0->unk24.vz += *script++;
        goto next;
    case 0x1014:
        part->unk8.vx += arg0->unk24.vx;
        part->unk8.vy += arg0->unk24.vy;
        part->unk8.vz += arg0->unk24.vz;
        goto next;
    case 0x10B0:
        script = func_801A6718(script);
        goto next;
    case 0x10F0:
        if (script[0] != 0) {
            script[0]--;
            script++;
            script += script[1] - 2;
        } else {
            script[0] = script[1];
            script += 3;
        }
        goto next;
    case 0x10FF:
    default:
        arg0->unk18 = script;
        return 0;
    }
}

static void func_801A6D18(BattleEffectSlot *arg0, func_801A4120_arg1 *arg1, s16 *arg2) {
    func_801A67C8_arg0 *node = func_800B2A84(&D_801A8C2C, func_801A67C8);
    s32 joint;

    effectFillWords((s32 *)&node->unk14, 0, 9);
    node->unkC = arg0;
    node->unk10 = arg1;
    joint = *arg2++;
    node->unk18 = arg2;
    node->unk14 = &arg1[joint];
}

POLY_F4 *func_801A6DA4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
    arg4->x1 = arg4->x3 = 320;
    arg4->y2 = arg4->y3 = 216;
    setPolyF4(arg4);
    setSemiTrans(arg4, 1);
    arg4->y0 = arg4->y1 = arg4->x2 = arg4->x0 = 0;
    arg4->r0 = arg0 * arg3 >> 12;
    arg4->g0 = arg1 * arg3 >> 12;
    arg4->b0 = arg2 * arg3 >> 12;
    addPrim(&D_800FA5E8->frontOT[3], arg4);
    return arg4 + 1;
}

static POLY_F4 *func_801A6E60(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, POLY_F4 *arg6) {
    s32 last;

    if (arg0 >= arg4) {
        last = arg4 - 1;
        return func_801A6DA4(arg1, arg2, arg3, ONE - ((arg0 - last) << 12) / arg5, arg6);
    }
    return func_801A6DA4(arg1, arg2, arg3, ((arg0 + 1) << 12) / arg4, arg6);
}

static void *func_801A6EE8(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
    BattleSprite *sprite = arg0->sprites;
    s32 count = arg0->spriteCount;
    POLY_FT4 *p = arg3;
    s32 i;
    s32 flags;
    s32 w;
    s32 h;
    s32 uv;

    for (i = 0; i < count; i++, sprite++) {
        arg0->m.m[2][1] = 0;
        arg0->m.m[2][0] = 0;
        arg0->m.m[1][2] = 0;
        arg0->m.m[1][0] = 0;
        arg0->m.m[0][2] = 0;
        arg0->m.m[0][1] = 0;
        arg0->m.m[2][2] = ONE;
        flags = sprite->flags;
        arg0->m.m[0][0] = sprite->scaleX;

        arg0->m.m[1][0] = 0;
        arg0->m.m[0][1] = 0;
        arg0->m.m[1][1] = sprite->scaleY;
        w = sprite->w;
        h = sprite->h;
        arg0->corners[2].vx = -(w << 3);
        arg0->corners[0].vx = -(w << 3);
        arg0->corners[3].vx = w << 3;
        arg0->corners[1].vx = w << 3;
        arg0->corners[1].vy = -(h << 3);
        arg0->corners[0].vy = -(h << 3);
        arg0->corners[3].vy = h << 3;
        arg0->corners[2].vy = h << 3;
        arg0->m.t[0] = (sprite->x << 4) + (w << 3);
        arg0->m.t[1] = (sprite->y << 4) + (h << 3);
        arg0->m.t[2] = 0;
        gte_SetRotMatrix(&arg0->mtx);
        gte_ldclmv(&arg0->m.m[0][0]);
        gte_rtir();
        setlen(p, 9);

        *(u32 *)&p->r0 = *(u32 *)&sprite->w;
        gte_stclmv(&arg0->m.m[0][0]);
        gte_ldclmv(&arg0->m.m[0][1]);
        gte_rtir();
        *(u32 *)&p->u0 = *(u32 *)&sprite->u;
        gte_stclmv(&arg0->m.m[0][1]);
        gte_ldclmv(&arg0->m.m[0][2]);
        gte_rtir();
        p->u2 = sprite->u;
        gte_stclmv(&arg0->m.m[0][2]);
        gte_SetTransMatrix(&arg0->mtx);
        gte_ldlv0(arg0->m.t);
        gte_rt();
        p->v1 = sprite->v;
        gte_stlvnl(arg0->m.t);
        gte_SetRotMatrix(&arg0->m);
        gte_SetTransMatrix(&arg0->m);
        gte_ldv3(&arg0->corners[0], &arg0->corners[1], &arg0->corners[2]);
        gte_rtpt();
        uv = sprite->u + w;
        if (uv > 0xFF) {
            uv = 0xFF;
        }
        p->u3 = uv;
        p->u1 = uv;
        gte_stflg(&arg0->gteFlag);
        if (!(arg0->gteFlag & (0x20000 | 0x40000))) {
            p->tpage = flags & BATTLE_SPRITE_TPAGE_MASK;
            gte_stsxy3(&p->x0, &p->x1, &p->x2);
            gte_ldv0(&arg0->corners[3]);
            gte_rtps();
            uv = sprite->v + h;
            if (uv > 0xFF) {
                uv = 0xFF;
            }
            p->v3 = uv;
            p->v2 = uv;
            gte_stsxy(&p->x3);
            addPrim(&arg1[arg2], p);
            p++;
        }
    }
    return p;
}

static void func_801A72D4(BattleSpritePrim *arg0, func_801A59C0_spark *arg1) {
    BattleSpriteAnim *anim;
    s32 *sprites;
    s32 left;
    u16 *offsets;
    SVECTOR unused; // never used, but the match needs its stack space

    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    gte_ldv0(&arg1->unk0);
    gte_rt();
    gte_stlvnl(arg0->mtx.t);
    arg0->mtx.m[0][0] = arg0->mtx.m[1][1] = arg0->mtx.m[2][2] = arg1->unk8;
    anim = D_801A8C14[arg1->unkF];
    arg0->anim = anim;
    left = arg1->unk0.pad + 1;
    offsets = anim->offsets;
    sprites = (s32 *)((u8 *)anim + offsets[anim->frameCount - left]);
    arg0->sprites = (BattleSprite *)sprites;
    arg0->spriteCount = *(s32 *)arg0->sprites;
    arg0->sprites = (BattleSprite *)((s32 *)arg0->sprites + 1);
    D_801A8C70 = func_801A6EE8(arg0, D_800FA5E8->ot, 2, D_801A8C70);
    arg1->unk0.pad--;
    arg1->unk0.vx += arg1->unkC << 2;
    arg1->unk0.vy += arg1->unkD << 2;
    arg1->unk0.vz += arg1->unkE << 2;
}

static void func_801A744C(func_801A59C0_arg0 *arg0) {
    BattleSpritePrim *work = func_800B3698(sizeof(BattleSpritePrim));
    func_801A59C0_spark *spark;
    s32 i;

    work->mtx.m[0][1] = work->mtx.m[0][2] = work->mtx.m[1][0] = work->mtx.m[1][2] = work->mtx.m[2][0] =
        work->mtx.m[2][1] = 0;
    work->corners[0].vz = work->corners[1].vz = work->corners[2].vz = work->corners[3].vz = 0;
    // The match needs the count to go down.
    for (spark = arg0->unk720, i = FUNC_801A59C0_SPARK_COUNT; i != 0; i--, spark++) {
        if (spark->unk0.pad != 0) {
            func_801A72D4(work, spark);
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
}

s32 func_801A74E8(func_801A59C0_arg0 *arg0) {
    func_801A74E8_unused unused; // never read, but the match needs the two stores
    func_801A59C0_spark *spark;
    u32 frame;

    unused.unk2C = 0;
    unused.unk34 = D_801A8C80->unk256F0;
    if (arg0->unkC >= 0xE2) {
        D_801A8C28[0].flags &= ~BATTLE_SLOT_FLAG_UNK08;
        D_801A8C28[1].flags &= ~BATTLE_SLOT_FLAG_UNK08;
        D_801A8C28[0].unk02C.cv = arg0->unk14[0];
        D_801A8C28[1].unk02C.cv = arg0->unk14[1];
        func_801A5344(&D_801A8C28[0]);
        func_801A5344(&D_801A8C28[1]);
        D_800EF2D0[0].flags &= ~BATTLE_SLOT_FLAG_UNK04;
        D_800EF2D0[1].flags &= ~BATTLE_SLOT_FLAG_UNK04;
        D_800EF2D0[2].flags &= ~BATTLE_SLOT_FLAG_UNK04;
        return 2;
    }
    if (arg0->unkC < 8) {
        D_801A8C78 = arg0->unkC * 125;
    } else if (arg0->unkC >= 0xDB) {
        D_801A8C78 = (0xE2 - arg0->unkC) * 125;
    } else {
        D_801A8C78 = 1000;
    }
    frame = arg0->unkC - 0x10;
    if (frame < 0x32) {
        func_801A3FF0(D_801A8C28, -(s32)(frame * 84) + 0x200, 0xD, 0x314);
        D_801A8C28->flags |= BATTLE_SLOT_FLAG_UNK04;
    }
    frame = arg0->unkC - 0x51;
    if (frame < 0x10) {
        s32 ratio = (frame << 12) / 16;
        s32 i;

        for (i = 0; i < 2; i++) {
            LoadAverageCol((u8 *)&arg0->unk14[i], (u8 *)&D_801A8C7C, ONE - ratio, ratio, (u8 *)&D_801A8C28[i].unk02C);
            D_801A8C28[i].unk02C.cv.cd = 0x32;
        }
    }
    if (arg0->unkC == 0x42) {
        func_801A6D18(D_801A8C28, arg0->unk20, D_801DDA28);
        func_801A6D18(D_801A8C28, arg0->unk20, D_801DDA88);
        func_801A6D18(D_801A8C28, arg0->unk20, D_801DDA54);
        func_801A6D18(D_801A8C28, arg0->unk20, D_801DDAB4);
        func_801A6D18(D_801A8C28, arg0->unk20, D_801DDAE0);
        func_801A6D18(D_801A8C28, arg0->unk20, D_801DDB0C);
        func_801A6D18(D_801A8C28, arg0->unk20, D_801DDB3C);
        func_801A6D18(D_801A8C28, arg0->unk20, D_801DDB6C);
        func_801A6D18(D_801A8C28, arg0->unk20, D_801DDB98);
        func_801A6D18(D_801A8C28, arg0->unk20, D_801DDBC4);
        func_801A6D18(D_801A8C28, arg0->unk20, D_801DDBF0);
        func_801A6D18(D_801A8C28, arg0->unk20, D_801DDC10);
        func_801A6D18(D_801A8C28, arg0->unk20, D_801DDC3C);
        func_801A6D18(D_801A8C28, arg0->unk20, D_801DDC68);
        func_801A6D18(D_801A8C28, arg0->unk20, D_801DDC88);
        func_801A6D18(D_801A8C28, arg0->unk20, D_801DDCB4);
        func_801A6D18(D_801A8C28, arg0->unk20, D_801DDCE0);
        func_801A6D18(D_801A8C28, arg0->unk20, D_801DDD00);
        func_801A6D18(D_801A8C28, arg0->unk20, D_801DDD30);
        func_801A6D18(D_801A8C28, arg0->unk20, D_801DDD60);
        func_801A6D18(D_801A8C28, arg0->unk20, D_801DDD8C);
        func_801A6D18(D_801A8C28, arg0->unk20, D_801DDDB8);
        func_801A6D18(D_801A8C28, arg0->unk20, D_801DDDE4);
        func_801A6D18(D_801A8C28, arg0->unk20, D_801DDE04);
        func_801A6D18(D_801A8C28, arg0->unk20, D_801DDE30);
        func_801A6D18(D_801A8C28, arg0->unk20, D_801DDE5C);
        func_801A6D18(D_801A8C28, arg0->unk20, D_801DDE7C);
        func_801A6D18(D_801A8C28, arg0->unk20, D_801DDEA8);
        func_801A6D18(D_801A8C28, arg0->unk20, D_801DDED4);
    }
    if (arg0->unkC >= 0x42) {
        func_801A4EE4(D_801A8C28, arg0->unk20, 0xD, 0x314);
        D_801A8C28->flags |= BATTLE_SLOT_FLAG_UNK04;
    }
    frame = arg0->unkC;
    if (frame < 5) {
        D_801A8C70 = func_801A6E60(frame, 0xFF, 0x80, 0x80, 1, 4, D_801A8C70);
    }
    frame = arg0->unkC - 0xF;
    if (frame < 5) {
        D_801A8C70 = func_801A6E60(frame, 0xFF, 0x80, 0x80, 1, 4, D_801A8C70);
    }
    frame = arg0->unkC - 0x13;
    if (frame < 5) {
        D_801A8C70 = func_801A6E60(frame, 0xFF, 0x80, 0x80, 1, 4, D_801A8C70);
    }
    func_801A744C(arg0);
    func_801A5384(arg0);
    if (arg0->unkC == 1) {
        func_800C4764(D_801A823C, 0, 0x80);
    } else if (arg0->unkC == 0xDE) {
        stopVibration(arg0->unk10);
    }
    func_801A5758(arg0);
    frame = arg0->unkC;
    if (frame < 9) {
        s32 i;

        if (frame & 1) {
            for (i = 0; i < 2; i++) {
                D_801A8C28[i].flags &= ~BATTLE_SLOT_FLAG_UNK08;
            }
        } else {
            for (i = 0; i < 2; i++) {
                D_801A8C28[i].flags |= BATTLE_SLOT_FLAG_UNK08;
            }
        }
    }
    frame = arg0->unkC;
    if (frame < 0x11) {
        s32 ratio;
        s32 i;

        for (i = 8; i != 0; i--) {
            spark = func_801A59C0(arg0);
            if (spark == NULL) {
                break;
            }
            func_800B3960(D_801A8C28, rand() % D_801A8C28->unk060.mesh->skeleton->count, 0, &spark->unk0);
            spark->unk0.pad = 15;
            spark->unk8 = (rand() & 0x7FF) + 0x200;
            *(s32 *)&spark->unkC = 0;
            spark->unkF = (rand() & 1) + 2;
        }
        ratio = (frame << 8) + 0x80;
        LoadAverageCol((u8 *)&arg0->unk1C, (u8 *)&D_801A8C7C, ONE - ratio, ratio, (u8 *)&D_801A8C28[1].unk028);
        D_801A8C28[1].unk028.cv.cd = 2;
        D_801A8C28[1].flags |= BATTLE_SLOT_FLAG_UNK800;
    }
    if (frame == 0x10) {
        D_801A8C28[1].flags |= BATTLE_SLOT_FLAG_UNK04;
    }
    frame = arg0->unkC - 0x64;
    if (frame < 0x6F) {
        func_801A657C(D_801A8C28, arg0->unk20, arg0->unk4728, (s32)(0x6E - frame) * -3000 / 110 + 0x400, 0x7F, 0xD, 0x314);
    }
    arg0->unkC++;
    return 0;
}

s32 func_801A7D1C(func_801A7D1C_arg0 *arg0) {
    SVECTOR angles;
    VECTOR scale;
    func_801A59C0_arg0 *node;
    func_801A5958_rotation *rotation;
    s32 size;
    s32 i;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801A8C70 = D_801A8C80->unk56F0[0];
    } else {
        arg0->unk10 = 1;
        D_801A8C70 = D_801A8C80->unk56F0[1];
    }
    D_801A8C78 = 0;
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_8009B0F8(240);
            func_800B2A00(&D_801A8C3C, &D_801A8C80->unkA80, sizeof(func_801A59C0_arg0), 1);
            func_800B2A00(&D_801A8C2C, D_801A8C80->unk0, 48, sizeof(func_801A67C8_arg0));
            node = func_800B2A84(&D_801A8C3C, func_801A74E8);
            effectFillWords((s32 *)&node->unkC, 0, 0x1307);
            node->unk10 = startVibration(D_801A84F4, 1, 0x80);
            rotation = node->unk4728;
            node->unk14[0] = D_801A8C28[0].unk02C.cv;
            node->unk14[1] = D_801A8C28[1].unk02C.cv;
            node->unk1C = D_801A8C28[1].unk028.cv;
            node->unkF20 = node->unk720;
            node->unk4724 = node->unkF24;
            func_801A0020((D_801ACE04_Struct *)D_801A8C80->unk56A8);
            for (i = FUNC_801A5958_ROTATION_COUNT; i != 0; i--) {
                angles.vx = (rand() & 0x1FF) - 0x100;
                angles.vy = (rand() & 0x1FF) - 0x100;
                angles.vz = (rand() & 0x1FF) - 0x100;
                RotMatrix(&angles, (MATRIX *)rotation);
                size = 0xF00 - (rand() & 0x1FF);
                scale.vx = scale.vy = scale.vz = size;
                ScaleMatrix((MATRIX *)rotation, &scale);
                rotation++;
            }
        }
    }
    if (arg0->unkF != 0) {
        if (arg0->unkC < 0xE4) {
            func_800B2B68(&D_801A8C3C);
            func_801A4120(&D_801A8C28->unk060, D_801A8C80->unkA80.unk20);
            func_800B2B68(&D_801A8C2C);
            func_800BC420(&D_801A8C28->unk060);
        }
    }
    func_800C6DB4(D_801A8C78, 0);
    if (arg0->unkC == 0xE4) {
        func_801A0128(0x168, D_801A8C80->unk56F0[0], 1);
        func_801A0128(0x169, D_801A8C80->unk56F0[0], 0);
    }
    if (arg0->unkF != 0) {
        func_801A0160();
    }
    if (arg0->unkC < 0xE5) {
        arg0->unkC++;
        return 0;
    }
    return (func_801A0294(1) != 0) << 1;
}

func_800B2A84_List *func_801A8024(EffectAnimSet *arg0) {
    BattleEffectSlot *slot;
    func_801A7D1C_arg0 *node;

    func_800BB084(&D_801ACE08);
    D_801A8C80 = &D_801ACE08;
    D_801A8C24 = arg0;
    slot = D_801A8C28 = &D_800EF2D0[arg0->slot];
    slot[0].flags &= ~(BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08);
    slot[1].flags &= ~(BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08);
    func_800B2A00(&D_801A8C4C, D_801A8C5C, sizeof(func_801A7D1C_arg0), 1);
    node = func_800B2A84(&D_801A8C4C, func_801A7D1C);
    effectFillWords((s32 *)&node->unkC, 0, 2);
    D_800EF2D0[0].flags |= BATTLE_SLOT_FLAG_UNK04;
    D_800EF2D0[1].flags |= BATTLE_SLOT_FLAG_UNK04;
    D_800EF2D0[2].flags |= BATTLE_SLOT_FLAG_UNK04;
    func_800C3BE0(D_801A8130);
    return &D_801A8C4C;
}
