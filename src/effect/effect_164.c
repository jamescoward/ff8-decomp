/**
 * @file effect_164.c
 * @brief Blasting Zone
 */
#include "common.h"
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
#include "effect/effect_164.h"
#include "effect/gte_func_801ABBD8.h"
#include "effect/lib/emit_common.h"
#include "effect/lib/emit_mode.h"
#include "psxsdk/libc.h"
#include "psxsdk/libcd.h"
#include "psxsdk/inline_c.h"

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb0;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ u32 rgb1;
    /** 0x10 */ u16 x1;
    /** 0x12 */ u16 y1;
    /** 0x14 */ u32 rgb2;
    /** 0x18 */ u16 x2;
    /** 0x1A */ u16 y2;
} func_801B2984_prim;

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
} func_801B3840_prim;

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
} func_801B3330_prim;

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
} func_801B2594_prim;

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
} func_801B2200_prim;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb0;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ u32 rgb1;
    /** 0x10 */ u16 x1;
    /** 0x12 */ u16 y1;
    /** 0x14 */ u32 rgb2;
    /** 0x18 */ u16 x2;
    /** 0x1A */ u16 y2;
    /** 0x1C */ u32 rgb3;
    /** 0x20 */ u16 x3;
    /** 0x22 */ u16 y3;
} func_801B2DE0_prim;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ u16 x1;
    /** 0x0E */ u16 y1;
    /** 0x10 */ u16 x2;
    /** 0x12 */ u16 y2;
    /** 0x14 */ u16 x3;
    /** 0x16 */ u16 y3;
} func_801B1ED0_prim;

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
} func_801B3E50_arg0;

void *func_801B3840(func_801B3E50_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

void *func_801B3330(func_801B3E50_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

static void *func_801B2DE0(func_801B3E50_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

void *func_801B2984(func_801B3E50_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

void *func_801B2594(func_801B3E50_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

void *func_801B2200(func_801B3E50_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

static void *func_801B1ED0(func_801B3E50_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

static void *func_801B1BF8(func_801B3E50_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ u16 x1;
    /** 0x0E */ u16 y1;
    /** 0x10 */ u16 x2;
    /** 0x12 */ u16 y2;
} func_801B1BF8_prim;

extern u8 *D_801EE670;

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
} func_801B1960_arg0;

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
} func_801B1960_prim;

extern s16 D_801F0FEE[];

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801B52A8_unk078;

static void func_801B51F0(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s16 *unk14;
    /** 0x18 */ MATRIX *unk18;
    /** 0x1C */ BattleEffectSlot *unk1C;
} func_801B4210_arg0;

extern s32 D_801F10F4;

extern func_800B2A84_List D_801EE660;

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
} D_801EE660_Node;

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
} func_801B07B0_packet;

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
} func_801B0DB0_packet;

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
} func_801B12F8_packet;

static func_801B1960_prim *func_801B02A8(func_801B1960_arg0 *arg0, u32 *arg1, s32 arg2, func_801B1960_prim *arg3);
static func_801B1960_prim *func_801B07B0(func_801B1960_arg0 *arg0, u32 *arg1, s32 arg2, func_801B1960_prim *arg3);
static func_801B1960_prim *func_801B0DB0(func_801B1960_arg0 *arg0, u32 *arg1, s32 arg2, func_801B1960_prim *arg3);
static func_801B1960_prim *func_801B12F8(func_801B1960_arg0 *arg0, u32 *arg1, s32 arg2, func_801B1960_prim *arg3);

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801EE700_Entry; /* 0x18 */

// Which function's entry of D_801EE700 it is, in its unk0.
#define D_801EE700_UNK0_FLAG_1 0x1
#define D_801EE700_UNK0_FLAG_2 0x2
#define D_801EF060_UNK0_FLAG_1 0x1
#define D_801EF9C0_UNK0_FLAG_1 0x1

typedef struct {
    /** 0x00 */ SVECTOR rot;
    /** 0x08 */ MATRIX m;
    /** 0x28 */ MATRIX turn;
    /** 0x48 */ VECTOR dir;
    /** 0x58 */ VECTOR axis;
} func_801B58E4_work; /* 0x68 */

typedef struct {
    /** 0x00 */ SVECTOR rot;
    /** 0x08 */ MATRIX m;
    /** 0x28 */ VECTOR dir;
    /** 0x38 */ VECTOR pos;
} func_801B96A8_work; /* 0x48 */

typedef struct {
    /** 0x00 */ SVECTOR rot;
    /** 0x08 */ MATRIX m;
    /** 0x28 */ VECTOR dir;
    /** 0x38 */ VECTOR pos;
    /** 0x48 */ u32 *ot;
    /** 0x4C */ s32 shift;
    /** 0x50 */ s32 flag;
    /** 0x54 */ s32 depth;
} func_801B8E90_work; /* 0x58 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801ED830_Node; /* 0x10 */

#define D_801ED688_COUNT 12
#define D_801ED830_COUNT 1
#define D_801ED850_COUNT 100
#define D_801EE700_COUNT 100
#define D_801EF060_COUNT 100
#define D_801EF9C0_COUNT 200
#define D_801F0CA0_COUNT 105

extern func_800B3B54_arg2 D_801BADC4;
extern u8 D_801BC36C[];
extern s32 D_801DF674[];
extern s32 D_801E0E5C[];
extern s32 D_801E1FEC[];
extern s32 D_801E5014[];
extern s32 D_801E9330[];
extern s32 D_801EB2B0[];
extern s32 D_801DD58C[];
extern s32 D_801DE6C4[];
extern s32 D_801DEB54[];
extern s32 D_801DEDC4[];
extern s32 D_801E2DFC[];
extern s32 D_801E3F34[];
extern s32 D_801E4444[];
extern s32 D_801E5698[];
extern s32 D_801E68E0[];
extern s32 D_801E7E08[];
extern s32 D_801E84F0[];
extern s32 D_801E8E48[];
extern s32 D_801E90C0[];
extern SVECTOR D_801E1954[];
extern SVECTOR D_801E1CA4[];
extern BattleSpriteAnim D_801ECB60;
extern BattleSpriteAnim D_801ECC8C;
extern BattleSpriteAnim D_801ECEF0;
extern u8 D_801ED154[];
extern u8 D_801ED3A8[];
extern s32 D_801ED688[D_801ED688_COUNT];
extern VECTOR D_801ED6B8;
extern VECTOR D_801ED6C8;
extern s16 D_801ED6D8[];
extern EffectAnimSet *D_801ED820;
extern s32 D_801ED824;
extern s32 D_801ED828;
extern D_801ED830_Node D_801ED830[D_801ED830_COUNT];
extern func_800B2A84_List D_801ED840;
extern D_801EE660_Node D_801ED850[D_801ED850_COUNT];
extern u8 *D_801EE674;
extern SVECTOR D_801EE678;
extern SVECTOR D_801EE680;
extern SVECTOR D_801EE688;
extern MATRIX D_801EE690;
extern MATRIX D_801EE6B0;
extern SVECTOR D_801EE6D0;
extern EffectMesh D_801EE6E0;
extern D_801EE700_Entry D_801EE700[D_801EE700_COUNT];
extern D_801EE700_Entry D_801EF060[D_801EF060_COUNT];
extern D_801EE700_Entry D_801EF9C0[D_801EF9C0_COUNT];
extern MATRIX D_801F0C80;
extern SVECTOR D_801F0CA0[D_801F0CA0_COUNT];
extern s32 D_801F0FE8;

func_800B2A84_List *func_801B0000(EffectAnimSet *arg0);

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ u8 pad14[0x9C - 0x14];
} func_801B0000_slot; // how the function sees a BattleEffectSlot

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ s16 unk28;
    /** 0x2A */ s16 unk2A;
    /** 0x2C */ SVECTOR unk2C[8];
} D_801F1010_Struct;

#define FUNC_801B4210_FLAG_40 0x40

#define FUNC_801B4210_FLAG_80 0x80

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ VECTOR unk10;
    /** 0x20 */ func_800C71D8_arg1 unk20;
} func_801B4210_work;

extern D_801F1010_Struct *D_801F10EC;
extern D_801F1010_Struct D_801F1010;
extern D_801F1010_Struct *D_801F10F0;
extern D_801F1010_Struct D_801F1080;
extern SVECTOR D_801F10F8;
extern SVECTOR D_801F1100;

static s32 func_801B4210(func_801B4210_arg0 *arg0);
static void func_801B5374(void);
static s32 func_801B5454(D_801EE660_Node *arg0);
static void func_801B55F4(void);
static s32 func_801B5694(D_801EE660_Node *arg0);
static void func_801B5848(void);
static s32 func_801B58E4(D_801EE660_Node *arg0);
static s32 func_801B5DF4(D_801EE660_Node *arg0);
static s32 func_801B6208(D_801EE660_Node *arg0);
static void func_801B6414(void);
static s32 func_801B6570(D_801EE660_Node *arg0);
static s32 func_801B6748(D_801EE660_Node *arg0);
static s32 func_801B68F4(D_801EE660_Node *arg0);
static s32 func_801B6B24(D_801EE660_Node *arg0);
static s32 func_801B6FC4(D_801EE660_Node *arg0);
static void func_801B70E0(void);
static s32 func_801B7184(D_801EE660_Node *arg0);
static void func_801B732C(void);
static s32 func_801B7374(D_801EE660_Node *arg0);
static void func_801B74D8(void);
static s32 func_801B753C(D_801EE660_Node *arg0);
static void func_801B76CC(void);
static s32 func_801B772C(D_801EE660_Node *arg0);
static s32 func_801B7924(D_801EE660_Node *arg0);
static void func_801B7A38(void);
static s32 func_801B7D40(D_801EE660_Node *arg0);
static void func_801B7F88(void);
static s32 func_801B8170(D_801EE660_Node *arg0);
static s32 func_801B8418(D_801EE660_Node *arg0);
static void func_801B8624(void);
static s32 func_801B8680(D_801EE660_Node *arg0);
static void func_801B8964(void);
static s32 func_801B8A24(D_801EE660_Node *arg0);
static void func_801B8BC0(void);
static s32 func_801B8C54(D_801EE660_Node *arg0);
static void func_801B8DFC(void);
static s32 func_801B8E90(D_801EE660_Node *arg0);
static s32 func_801B931C(D_801EE660_Node *arg0);
static s32 func_801B94B0(D_801EE660_Node *arg0);
static void func_801B966C(void);
static s32 func_801B96A8(D_801EE660_Node *arg0);
static s32 func_801B9B68(D_801EE660_Node *arg0);
static void func_801B9D0C(void);
static s32 func_801B9D64(D_801EE660_Node *arg0);
static void func_801B9FC8(void);
static s32 func_801BA01C(D_801EE660_Node *arg0);
static s32 func_801BA4B0(D_801EE660_Node *arg0);
static s32 func_801BA5CC(D_801EE660_Node *arg0);
static s32 func_801BAD00(D_801EE660_Node *arg0);

#ifdef NON_MATCHING
func_800B2A84_List *func_801B0000(EffectAnimSet *arg0) {
    VECTOR dir;
    VECTOR axis;
    D_801EE660_Node *task;
    s32 i;

    D_801EE670 = D_801BC36C;
    D_801ED820 = arg0;
    D_801ED824 = arg0->anims->parts->half[0].unk0;
    D_801ED828 = arg0->slot;
    func_800B2A00(&D_801ED840, D_801ED830, sizeof(D_801ED830_Node), D_801ED830_COUNT);
    task = func_800B2A84(&D_801ED840, func_801BAD00);
    task->unkC = 0;
    func_800B2A00(&D_801EE660, D_801ED850, sizeof(D_801EE660_Node), D_801ED850_COUNT);
    task = func_800B2A84(&D_801EE660, func_801BA5CC);
    task->unkC = 0;
    for (i = 0; i < D_801EE700_COUNT; i++) {
        D_801EE700[i].unk0 = 0;
    }
    for (i = 0; i < D_801EF060_COUNT; i++) {
        D_801EF060[i].unk0 = 0;
    }
    for (i = 0; i < D_801EF9C0_COUNT; i++) {
        D_801EF9C0[i].unk0 = 0;
    }
    func_800BB084(D_801BC36C);
    D_801EE6D0 = ((func_801B0000_slot *)&D_800EF2D0[D_801ED828])->unkC;
    func_800B3960(&D_800EF2D0[D_801ED828], FUNC_800B3960_UNK_F1, 0, &D_801EE680);
    func_800B37E0(D_801ED820->unk002, &D_801EE688);
    dir.vx = D_801EE688.vx - D_801EE680.vx;
    dir.vy = 0;
    dir.vz = D_801EE688.vz - D_801EE680.vz;
    VectorNormal(&dir, &dir);
    i = func_800C6EAC(&D_801ED6C8, &dir, &axis);
    func_800C6F88(i, &D_801EE690, &axis);
    D_801EE690.t[0] = D_801EE680.vx;
    D_801EE690.t[1] = 0;
    D_801EE690.t[2] = D_801EE680.vz;
    if (axis.vy < 0) {
        i = -i;
    }
    D_800EF2D0[D_801ED828].facing = i;
    return &D_801ED840;
}
#else
INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B0000);
#endif

static func_801B1960_prim *func_801B02A8(func_801B1960_arg0 *arg0, u32 *arg1, s32 arg2, func_801B1960_prim *arg3) {
    EffectEmitTexTri *tri;
    func_801B1960_prim *prim;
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

static func_801B1960_prim *func_801B07B0(func_801B1960_arg0 *arg0, u32 *arg1, s32 arg2, func_801B1960_prim *arg3) {
    EffectEmitTexQuad *quad;
    func_801B07B0_packet *prim;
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
    prim = (func_801B07B0_packet *)arg3; // the packet buffer holds every kind of packet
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
    return (func_801B1960_prim *)prim;
}

static func_801B1960_prim *func_801B0DB0(func_801B1960_arg0 *arg0, u32 *arg1, s32 arg2, func_801B1960_prim *arg3) {
    EffectEmitGouraudTexTri *tri;
    func_801B0DB0_packet *prim;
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
    prim = (func_801B0DB0_packet *)arg3; // the packet buffer holds both kinds of packet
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
    return (func_801B1960_prim *)prim;
}

static func_801B1960_prim *func_801B12F8(func_801B1960_arg0 *arg0, u32 *arg1, s32 arg2, func_801B1960_prim *arg3) {
    EffectEmitGouraudTexQuad *quad;
    func_801B12F8_packet *prim;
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
    prim = (func_801B12F8_packet *)arg3; // the packet buffer holds every kind of packet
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
    return (func_801B1960_prim *)prim;
}

static func_801B1960_prim *func_801B1960(func_801B1960_arg0 *arg0, u32 *arg1, s32 arg2, func_801B1960_prim *arg3) {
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
        arg3 = func_801B02A8(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801B07B0(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    arg0->unk24 += 2;
    if (*arg0->unk24 != 0) {
        arg3 = func_801B0DB0(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801B12F8(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    return arg3;
}

static void *func_801B1BF8(func_801B3E50_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitTri *tri;
    func_801B1BF8_prim *prim;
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
    tri = (EffectEmitTri *)next;
    if (count > 0) {
        do {
            do {
                gte_ldv3(&verts[tri->idx0], &verts[tri->idx1],
                         &verts[tri->idx2]);
            } while (0);
            gte_rtpt();
            setlen(prim, 4);
            colour = arg0->unk20 | EFFECT_PRIM_CODE(0x20);
            prim->rgb = colour;
            if (arg0->unk1C & EFFECT_EMIT_SEMITRANS) {
                prim->rgb = colour | EFFECT_PRIM_CODE(2);
            }
            if (arg0->unk1C & EFFECT_EMIT_OPAQUE) {
                prim->rgb &= ~EFFECT_PRIM_CODE(2);
            }
            gte_stflg(&arg0->unk34);
            if (!(arg0->unk34 & EFFECT_GTE_OUT_OF_RANGE)) {
                gte_nclip();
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

static void *func_801B1ED0(func_801B3E50_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitQuad *quad;
    func_801B1ED0_prim *prim;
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
    quad = (EffectEmitQuad *)next;
    if (count > 0) {
        do {
            gte_ldv3(&verts[quad->idx0], &verts[quad->idx1],
                     &verts[quad->idx2]);
            gte_rtpt();
            setlen(prim, 5);
            colour = arg0->unk20 | EFFECT_PRIM_CODE(0x28);
            prim->rgb = colour;
            if (arg0->unk1C & EFFECT_EMIT_SEMITRANS) {
                prim->rgb = colour | EFFECT_PRIM_CODE(2);
            }
            if (arg0->unk1C & EFFECT_EMIT_OPAQUE) {
                prim->rgb &= ~EFFECT_PRIM_CODE(2);
            }
            gte_stflg(&arg0->unk34);
            if (!(arg0->unk34 & EFFECT_GTE_OUT_OF_RANGE)) {
                gte_nclip();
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

void *func_801B2200(func_801B3E50_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitTexTri *tri;
    func_801B2200_prim *prim;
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

void *func_801B2594(func_801B3E50_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitTexQuad *quad;
    func_801B2594_prim *prim;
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
void *func_801B2984(func_801B3E50_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudTri *tri;
    func_801B2984_prim *prim;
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
    tri = (EffectEmitGouraudTri *)next;
    if (count > 0) {
        do {
            do {
                gte_ldv3(&verts[tri->idx0], &verts[tri->idx1],
                         &verts[tri->idx2]);
            } while (0);
            gte_rtpt();
            setlen(prim, 6);
            colour = tri->colour0;
            *(u32 *)&arg0->unk5C[0] = colour;
            if (arg0->unk1C & EFFECT_EMIT_G_SEMITRANS) {
                *(u32 *)&arg0->unk5C[0] = colour | EFFECT_PRIM_CODE(2);
            }
            if (arg0->unk1C & EFFECT_EMIT_G_OPAQUE) {
                *(u32 *)&arg0->unk5C[0] &= ~EFFECT_PRIM_CODE(2);
            }
            *(u32 *)&arg0->unk5C[1] = tri->colour1;
            *(u32 *)&arg0->unk5C[2] = tri->colour2;
            gte_stflg(&arg0->unk34);
            if (!(arg0->unk34 & EFFECT_GTE_OUT_OF_RANGE)) {
                gte_nclip();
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
INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B2984);
#endif

static void *func_801B2DE0(func_801B3E50_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudQuad *quad;
    func_801B2DE0_prim *prim;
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
    quad = (EffectEmitGouraudQuad *)next;
    if (count > 0) {
        do {
            gte_ldv3(&verts[quad->idx0], &verts[quad->idx1],
                     &verts[quad->idx2]);
            gte_rtpt();
            setlen(prim, 8);
            colour = quad->colour0;
            *(u32 *)&arg0->unk5C[0] = colour;
            if (arg0->unk1C & EFFECT_EMIT_G_SEMITRANS) {
                *(u32 *)&arg0->unk5C[0] = colour | EFFECT_PRIM_CODE(2);
            }
            if (arg0->unk1C & EFFECT_EMIT_G_OPAQUE) {
                *(u32 *)&arg0->unk5C[0] &= ~EFFECT_PRIM_CODE(2);
            }
            *(u32 *)&arg0->unk5C[1] = quad->colour1;
            *(u32 *)&arg0->unk5C[2] = quad->colour2;
            *(u32 *)&arg0->unk5C[3] = quad->colour3;
            gte_stflg(&arg0->unk34);
            if (!(arg0->unk34 & EFFECT_GTE_OUT_OF_RANGE)) {
                gte_nclip();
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

#ifdef NON_MATCHING
void *func_801B3330(func_801B3E50_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudTexTri *tri;
    func_801B3330_prim *prim;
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
INCLUDE_ASM("asm/ovl/effect_164/nonmatchings/effect_164", func_801B3330);
#endif

void *func_801B3840(func_801B3E50_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudTexQuad *quad;
    func_801B3840_prim *prim;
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

void *func_801B3E50(func_801B3E50_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    if (!(arg0->unk1C & EFFECT_EMIT_UNK2000)) {
        arg0->unk4 = (u32 *)(arg0->unk0 + 2);
    }
    arg0->unk24 = (s32 *)((u8 *)arg0->unk0 + arg0->unk0[0]);
    if (!(arg0->unk1C & EFFECT_EMIT_UNK1000)) {
        arg0->unk18 = 0;
    }
    gte_SetFarColor(arg0->unk8.r, arg0->unk8.g, arg0->unk8.b);
    if (*arg0->unk24 != 0) {
        arg3 = func_801B1BF8(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801B1ED0(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801B2200(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801B2594(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801B2984(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801B2DE0(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801B3330(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801B3840(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    return arg3;
}

static s32 func_801B4094(s16 **arg0) {
    s32 value;

    value = *(*arg0)++;
    if (value < 0) {
        value = D_801F0FEE[-value];
    }
    return value;
}

void func_801B40C8(s16 **arg0, SVECTOR *arg1) {
    arg1->vx = *(*arg0)++ * D_801F10F4;
    arg1->vy = *(*arg0)++;
    arg1->vz = *(*arg0)++;
}

s32 func_801B4118(s32 arg0, s32 arg1) {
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

static s32 func_801B4210(func_801B4210_arg0 *arg0) {
    MATRIX m;
    VECTOR unused; // never used, but the stack frame only has the original's size with it
    func_801B4210_work *work;
    SVECTOR *other;
    VECTOR *delta;
    func_800C71D8_arg1 *points;
    s32 i;
    s32 count;
    s32 value;
    u16 command;

    work = func_800B3698(sizeof(func_801B4210_work));
    other = &work->unk8;
    delta = &work->unk10;
    points = &work->unk20;
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        if (arg0->unkC == 0) {
            D_801F1010.unk2 = D_801F1080.unk2 = 0;
        }
        while (D_801F1010.unk2 == 0 || D_801F1080.unk2 == 0) {
            command = *arg0->unk14++;
            if (command & FUNC_801B4210_FLAG_40) {
                D_801F10EC = &D_801F1010;
                D_801F10F0 = &D_801F1080;
            } else {
                D_801F10EC = &D_801F1080;
                D_801F10F0 = &D_801F1010;
            }
            D_801F10EC->unk0 = command & ~(FUNC_801B4210_FLAG_40 | FUNC_801B4210_FLAG_80);
            switch (D_801F10EC->unk0) {
            case 0:
                D_801F10EC->unk2 = func_801B4094(&arg0->unk14);
                break;
            case 1:
                func_801B40C8(&arg0->unk14, &D_801F10EC->unk10);
                break;
            case 2:
                D_801F10EC->unk2 = func_801B4094(&arg0->unk14);
                func_801B40C8(&arg0->unk14, &work->unk0);
                D_801F10EC->unk20.vx = (work->unk0.vx - D_801F10EC->unk10.vx) / D_801F10EC->unk2;
                D_801F10EC->unk20.vy = (work->unk0.vy - D_801F10EC->unk10.vy) / D_801F10EC->unk2;
                D_801F10EC->unk20.vz = (work->unk0.vz - D_801F10EC->unk10.vz) / D_801F10EC->unk2;
                break;
            case 3:
                D_801F10EC->unk2 = func_801B4094(&arg0->unk14);
                D_801F10EC->unk28 = *arg0->unk14++;
                D_801F10EC->unk8 = ONE / D_801F10EC->unk2;
                D_801F10EC->unk4 = 0;
                D_801F10EC->unk18.vx = D_801F10EC->unk10.vx;
                D_801F10EC->unk18.vy = D_801F10EC->unk10.vy;
                D_801F10EC->unk18.vz = D_801F10EC->unk10.vz;
                func_801B40C8(&arg0->unk14, &work->unk0);
                D_801F10EC->unk20.vx = work->unk0.vx - D_801F10EC->unk10.vx;
                D_801F10EC->unk20.vy = work->unk0.vy - D_801F10EC->unk10.vy;
                D_801F10EC->unk20.vz = work->unk0.vz - D_801F10EC->unk10.vz;
                break;
            case 4:
                D_801F10EC->unk2 = func_801B4094(&arg0->unk14);
                // The script word goes through i because the code doesn't match with another local.
                i = *arg0->unk14++;
                D_801F10EC->unk28 = i & 0xFFF0;
                D_801F10EC->unk2A = i & 0xF;
                D_801F10EC->unk8 = ONE / D_801F10EC->unk2;
                D_801F10EC->unk4 = 0;
                D_801F10EC->unk2C[0] = D_801F10EC->unk10;
                for (i = 1; i <= D_801F10EC->unk2A; i++) {
                    func_801B40C8(&arg0->unk14, &D_801F10EC->unk2C[i]);
                }
                break;
            case 5:
                work->unk0.vx = D_801F10F0->unk10.vx - D_801F10EC->unk10.vx;
                work->unk0.vy = D_801F10F0->unk10.vy - D_801F10EC->unk10.vy;
                work->unk0.vz = D_801F10F0->unk10.vz - D_801F10EC->unk10.vz;
                value = work->unk0.vx * work->unk0.vx + work->unk0.vy * work->unk0.vy + work->unk0.vz * work->unk0.vz;
                D_801F10EC->unk4 = SquareRoot0(value);
                D_801F10EC->unk18 = D_801F10EC->unk10;
                D_801F10EC->unk2 = func_801B4094(&arg0->unk14);
                func_801B40C8(&arg0->unk14, &work->unk0);
                D_801F10EC->unk20.vx = (work->unk0.vx - D_801F10EC->unk10.vx) / D_801F10EC->unk2;
                D_801F10EC->unk20.vy = (work->unk0.vy - D_801F10EC->unk10.vy) / D_801F10EC->unk2;
                D_801F10EC->unk20.vz = (work->unk0.vz - D_801F10EC->unk10.vz) / D_801F10EC->unk2;
                switch (D_801F10F0->unk0) {
                case 2:
                    other->vx = D_801F10F0->unk10.vx + D_801F10F0->unk20.vx * D_801F10EC->unk2;
                    other->vy = D_801F10F0->unk10.vy + D_801F10F0->unk20.vy * D_801F10EC->unk2;
                    other->vz = D_801F10F0->unk10.vz + D_801F10F0->unk20.vz * D_801F10EC->unk2;
                    break;
                case 3:
                    other->vx = D_801F10F0->unk18.vx + D_801F10F0->unk20.vx;
                    other->vy = D_801F10F0->unk18.vy + D_801F10F0->unk20.vy;
                    other->vz = D_801F10F0->unk18.vz + D_801F10F0->unk20.vz;
                    break;
                case 4:
                    *other = D_801F10EC->unk2C[D_801F10EC->unk2A];
                    break;
                default:
                    *other = D_801F10F0->unk10;
                    break;
                }
                work->unk0.vx -= other->vx;
                work->unk0.vy -= other->vy;
                work->unk0.vz -= other->vz;
                value = work->unk0.vx * work->unk0.vx + work->unk0.vy * work->unk0.vy + work->unk0.vz * work->unk0.vz;
                D_801F10EC->unk8 = (SquareRoot0(value) - D_801F10EC->unk4) / D_801F10EC->unk2;
                break;
            case 6:
                D_800FA500 = *arg0->unk14++;
                break;
            case 7:
                D_801F10EC->unk2 = func_801B4094(&arg0->unk14);
                D_801F10EC->unk4 = *arg0->unk14++ - D_800FA500;
                D_801F10EC->unk28 = D_800FA500;
                D_801F10EC->unk8 = D_801F10EC->unk2;
                break;
            case 8:
                D_800F02A0 = *arg0->unk14++ * D_801F10F4;
                break;
            case 9:
                D_801F10EC->unk2 = func_801B4094(&arg0->unk14);
                D_801F10EC->unk4 = *arg0->unk14++ * D_801F10F4 - D_800F02A0;
                D_801F10EC->unk28 = D_800F02A0;
                D_801F10EC->unk8 = D_801F10EC->unk2;
                break;
            case 10:
                D_801F10EC->unk10 = (command & FUNC_801B4210_FLAG_40) ? D_800E3D70 : D_800E3D78;
                TransposeMatrix(arg0->unk18, &m);
                D_801F10EC->unk10.vx -= arg0->unk18->t[0];
                D_801F10EC->unk10.vy -= arg0->unk18->t[1];
                D_801F10EC->unk10.vz -= arg0->unk18->t[2];
                ApplyMatrixSV(&m, &D_801F10EC->unk10, &D_801F10EC->unk10);
                break;
            default:
                func_800B36B8(sizeof(func_801B4210_work));
                return 2;
            }
        }
        D_801F10EC = &D_801F1010;
        D_801F10F0 = &D_801F1080;
        for (i = 0; i < 2; i++) {
            switch (D_801F10EC->unk0) {
            case 0:
            case 1:
                break;
            case 2:
                D_801F10EC->unk10.vx += D_801F10EC->unk20.vx;
                D_801F10EC->unk10.vy += D_801F10EC->unk20.vy;
                D_801F10EC->unk10.vz += D_801F10EC->unk20.vz;
                break;
            case 3:
                D_801F10EC->unk4 += D_801F10EC->unk8;
                value = func_801B4118(D_801F10EC->unk4, D_801F10EC->unk28);
                D_801F10EC->unk10.vx = D_801F10EC->unk18.vx + (D_801F10EC->unk20.vx * value >> 12);
                D_801F10EC->unk10.vy = D_801F10EC->unk18.vy + (D_801F10EC->unk20.vy * value >> 12);
                D_801F10EC->unk10.vz = D_801F10EC->unk18.vz + (D_801F10EC->unk20.vz * value >> 12);
                break;
            case 4:
                D_801F10EC->unk4 += D_801F10EC->unk8;
                value = func_801B4118(D_801F10EC->unk4, D_801F10EC->unk28);
                count = D_801F10EC->unk2A + 1;
                func_800C7134(count, D_801F10EC->unk2C, points->unk0);
                func_800C71D8(count, points, &D_801F10EC->unk10, value);
                break;
            case 5:
                D_801F10EC->unk18.vx += D_801F10EC->unk20.vx;
                D_801F10EC->unk18.vy += D_801F10EC->unk20.vy;
                D_801F10EC->unk18.vz += D_801F10EC->unk20.vz;
                D_801F10EC->unk4 += D_801F10EC->unk8;
                delta->vx = D_801F10F0->unk10.vx - D_801F10EC->unk18.vx;
                delta->vy = D_801F10F0->unk10.vy - D_801F10EC->unk18.vy;
                delta->vz = D_801F10F0->unk10.vz - D_801F10EC->unk18.vz;
                VectorNormalS(delta, &work->unk0);
                D_801F10EC->unk10.vx = D_801F10F0->unk10.vx - (work->unk0.vx * D_801F10EC->unk4 >> 12);
                D_801F10EC->unk10.vy = D_801F10F0->unk10.vy - (work->unk0.vy * D_801F10EC->unk4 >> 12);
                D_801F10EC->unk10.vz = D_801F10F0->unk10.vz - (work->unk0.vz * D_801F10EC->unk4 >> 12);
                break;
            case 7:
                count = D_801F10EC->unk4 * (D_801F10EC->unk8 - D_801F10EC->unk2 + 1) / D_801F10EC->unk8;
                D_800FA500 = D_801F10EC->unk28 + count;
                break;
            case 9:
                count = D_801F10EC->unk4 * (D_801F10EC->unk8 - D_801F10EC->unk2 + 1) / D_801F10EC->unk8;
                D_800F02A0 = D_801F10EC->unk28 + count;
                break;
            }
            D_801F10EC->unk2--;
            D_801F10EC = &D_801F1080;
            D_801F10F0 = &D_801F1010;
        }
    }
    D_801F10F8 = D_800E3D70;
    D_801F1100 = D_800E3D78;
    ApplyMatrixSV(arg0->unk18, &D_801F1010.unk10, &work->unk0);
    work->unk0.vx += arg0->unk18->t[0];
    work->unk0.vy += arg0->unk18->t[1];
    work->unk0.vz += arg0->unk18->t[2];
    ApplyMatrixSV(arg0->unk18, &D_801F1080.unk10, other);
    other->vx += arg0->unk18->t[0];
    other->vy += arg0->unk18->t[1];
    other->vz += arg0->unk18->t[2];
    D_800E3D70 = work->unk0;
    D_800E3D78 = *other;
    func_800B36B8(sizeof(func_801B4210_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        // Returning here as well keeps the instructions the same as the original's.
        return 0;
    }
    return 0;
}

void func_801B50F0(s16 *arg0, MATRIX *arg1, BattleEffectSlot *arg2) {
    func_801B4210_arg0 *task;

    task = func_800B2A84(&D_801EE660, func_801B4210);
    task->unkC = 0;
    task->unkE = 0;
    task->unk14 = arg0;
    task->unk18 = arg1;
    task->unk1C = arg2;
    D_801F10F4 = 1;
}

static void func_801B5160(s32 (*arg0)(D_801EE660_Node *)) {
    D_801EE660_Node *task;

    task = func_800B2A84(&D_801EE660, arg0);
    task->unkC = 0;
    task->unkE = 0;
}

void func_801B518C(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 1;
    }
}

void func_801B51BC(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 0;
    }
}

static void func_801B51F0(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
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

static void func_801B52A8(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    MATRIX mtx;

    if (arg0->unk078 != NULL) {
        func_801B51F0(arg0->unk078, arg1, arg2, arg3);
        CompMatrix(&arg0->mtx, &((func_801B52A8_unk078 *)arg0->unk078)->unk24, &mtx);
        ApplyMatrixLV(&mtx, arg2, arg2);
        VectorNormal(arg2, arg2);
        ApplyMatrixSV(&mtx, arg3, arg3);
        arg3->vx += mtx.t[0];
        arg3->vy += mtx.t[1];
        arg3->vz += mtx.t[2];
    }
}

static void func_801B5374(void) {
    VECTOR dir;

    func_801B52A8(&D_800EF2D0[D_801ED828], 1, &dir, &D_801EE678);
    D_801EE678.vx += dir.vx * 380 >> 12;
    D_801EE678.vy += dir.vy * 380 >> 12;
    D_801EE678.vz += dir.vz * 380 >> 12;
}

static s32 func_801B5454(D_801EE660_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &m);
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    func_800C96E4(&arg0->unk10, arg0->unk1C, -(arg0->unk1C >> 4));
    SetRotMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801E2DFC;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 8) {
        prim->depth = (arg0->unkC - 8) * 682;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801EE674 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801EE674);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 5;
    arg0->unkC++;
    return (arg0->unkC >= 14) * 2;
}

static void func_801B55F4(void) {
    D_801EE660_Node *task;

    task = func_800B2A84(&D_801EE660, func_801B5454);
    task->unkC = 0;
    task->unk10 = D_801EE678;
    task->unk18 = rand() % 4096;
    task->unk1A = 30;
    task->unk1C = task->unk1E = 928;
}

static s32 func_801B5694(D_801EE660_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &m);
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    func_800C96E4(&arg0->unk10, arg0->unk1C, -(arg0->unk1C >> 4));
    SetRotMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801E3F34;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC < 8) {
        prim->depth = ONE - (arg0->unkC << 9);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801EE674 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801EE674);
    rot.vz = -rot.vz;
    RotMatrixYXZ(&rot, &m);
    SetRotMatrix(&m);
    scale.vx = scale.vz = arg0->unk1C >> 1;
    D_801EE674 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801EE674);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unkC++;
    return (arg0->unkC >= 58) * 2;
}

static void func_801B5848(void) {
    D_801EE660_Node *task;

    task = func_800B2A84(&D_801EE660, func_801B5694);
    task->unkC = 0;
    task->unk10 = D_801EE678;
    task->unk18 = rand() % 4096;
    task->unk1A = 20;
    task->unk1C = 0x1800;
}

static s32 func_801B58E4(D_801EE660_Node *arg0) {
    func_801B58E4_work *work;
    BattleSpritePrim *prim;
    s32 i;
    s32 j;
    D_801EE700_Entry *entries = D_801EE700;

    work = func_800B3698(sizeof(func_801B58E4_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 49) {
        for (i = 0; i < 1; i++) {
            for (j = 0; j < D_801EE700_COUNT; j++) {
                if (entries[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801EE700_COUNT) {
                break;
            }
            entries[j].unk0 = D_801EE700_UNK0_FLAG_1;
            entries[j].unk4 = 0;
            entries[j].unk6 = rand() % 640 + 0x300;
            work->rot.vx = rand() % 4096 - 0x800;
            work->rot.vy = rand() % 4096 - 0x800;
            work->rot.vz = rand() % 4096 - 0x800;
            VectorNormalSS(&work->rot, &entries[j].unk8);
            entries[j].unk8.pad = rand() % 150 + 400;
            entries[j].unk10.vx = rand() % 4096;
            entries[j].unk10.vy = rand() % 65 + 30;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801ECC8C;
    prim->flags = 0;
    work->rot.vx = 0;
    work->rot.vy = 0;
    work->rot.vz = 0;
    RotMatrixYXZ(&work->rot, &work->m);
    work->m.t[0] = D_801EE678.vx;
    work->m.t[1] = D_801EE678.vy;
    work->m.t[2] = D_801EE678.vz;
    CompMatrix(&D_800F02C8, &work->m, &work->m);
    gte_SetLightMatrix(&work->m);
    gte_func_801ABBD8_ldbk(&work->m);
    for (j = 0; j < D_801EE700_COUNT; j++) {
        if (entries[j].unk0 & D_801EE700_UNK0_FLAG_1) {
            work->dir.vx = entries[j].unk8.vx;
            work->dir.vy = entries[j].unk8.vy;
            work->dir.vz = entries[j].unk8.vz;
            work->axis.vx = -work->dir.vz;
            work->axis.vy = work->dir.vy;
            work->axis.vz = -work->dir.vx;
            func_800C6F88(entries[j].unk10.vx, &work->turn, &work->axis);
            ApplyMatrixLV(&work->turn, &work->dir, &work->dir);
            i = entries[j].unk8.pad;
            work->rot.vx = work->dir.vx * i >> 12;
            work->rot.vy = work->dir.vy * i >> 12;
            work->rot.vz = work->dir.vz * i >> 12;
            gte_ldv0(&work->rot);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(entries[j].unk6);
            prim->frame = entries[j].unk4;
            gte_mvlvtr();
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (u8 *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)prim->nextOffset < 0) {
                    entries[j].unk0 = 0;
                } else {
                    entries[j].unk4++;
                    entries[j].unk10.vx += entries[j].unk10.vy;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801B58E4_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC < 54) {
        return 0;
    }
    for (j = 0; j < D_801EE700_COUNT; j++) {
        if (entries[j].unk0 & D_801EE700_UNK0_FLAG_1) {
            entries[j].unk0 = 0;
        }
    }
    return 2;
}

static s32 func_801B5DF4(D_801EE660_Node *arg0) {
    func_801B58E4_work *work;
    func_801B1960_arg0 *mesh;
    s32 i;
    s32 j;
    D_801EE700_Entry *entries = D_801EE700;

    work = func_800B3698(sizeof(func_801B58E4_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 49 && (arg0->unkC & 1)) {
        for (i = 0; i < 1; i++) {
            for (j = 0; j < D_801EE700_COUNT; j++) {
                if (entries[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801EE700_COUNT) {
                break;
            }
            entries[j].unk0 = D_801EE700_UNK0_FLAG_2;
            entries[j].unk4 = 0;
            entries[j].unk6 = rand() % 6144 + 0x400;
            entries[j].unk8.vy = 0;
            entries[j].unk8.vz = rand() % 4096;
            entries[j].unk10.vy = -(rand() % 24 + 8);
            entries[j].unk10.vz = rand() % 40 + 10;
            if (entries[j].unk8.vz & 1) {
                entries[j].unk10.vz = -entries[j].unk10.vz;
            }
        }
    }
    mesh = func_800B3698(sizeof(func_801B1960_arg0));
    mesh->unk0 = D_801E5014;
    *(s32 *)&mesh->unk8 = 0;
    mesh->unk18.x = 0;
    mesh->unk18.y = 0;
    mesh->unk18.w = 64;
    mesh->unk18.h = 128;
    mesh->unk10 = 0;
    func_800C96E4(&D_801EE678, 0x1000, 0);
    work->rot.vx = work->rot.vy = 0;
    work->dir.vy = work->dir.vz = ONE;
    for (j = 0; j < D_801EE700_COUNT; j++) {
        if (entries[j].unk0 & D_801EE700_UNK0_FLAG_2) {
            work->rot.vz = entries[j].unk8.vz;
            RotMatrixYXZ(&work->rot, &work->turn);
            work->dir.vx = entries[j].unk6;
            ScaleMatrix(&work->turn, &work->dir);
            SetRotMatrix(&work->turn);
            mesh->unk20 = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
            if (entries[j].unk4 < 6) {
                mesh->unkC = ONE - entries[j].unk4 * 682;
                mesh->unk20 |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
            } else if (entries[j].unk4 >= 10) {
                mesh->unkC = (entries[j].unk4 - 10) * 682;
                mesh->unk20 |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
            }
            mesh->unk14 = entries[j].unk8.vy;
            D_801EE674 = (u8 *)func_801B1960(mesh, D_800FA5E8->ot, 2, (func_801B1960_prim *)D_801EE674);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if (entries[j].unk4 >= 16) {
                    entries[j].unk0 = 0;
                } else {
                    entries[j].unk4++;
                    entries[j].unk8.vy += entries[j].unk10.vy;
                    entries[j].unk8.vz += entries[j].unk10.vz;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_801B1960_arg0));
    func_800B36B8(sizeof(func_801B58E4_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC < 54) {
        return 0;
    }
    for (j = 0; j < D_801EE700_COUNT; j++) {
        if (entries[j].unk0 & D_801EE700_UNK0_FLAG_2) {
            entries[j].unk0 = 0;
        }
    }
    return 2;
}

static s32 func_801B6208(D_801EE660_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    if (arg0->unkE > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unkE--;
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
    prim->dispatch = D_801E84F0;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC < 6) {
        prim->depth = ONE - arg0->unkC * 682;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    } else if (arg0->unkC >= 24) {
        prim->depth = (arg0->unkC - 24) << 8;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801EE674 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801EE674);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk20 += arg0->unk22;
    arg0->unk22 -= arg0->unk22 / 32;
    arg0->unkC++;
    return (arg0->unkC >= 40) * 2;
}

static void func_801B6414(void) {
    D_801EE660_Node *task;
    s32 i;

    for (i = 0; i < 4; i++) {
        task = func_800B2A84(&D_801EE660, func_801B6208);
        task->unkC = 0;
        task->unkE = i + rand() % 8;
        task->unk10.vx = D_801EE678.vx;
        task->unk10.vy = 0;
        task->unk10.vz = D_801EE678.vz;
        task->unk18 = rand() % 4096;
        task->unk1A = -(rand() % 72 + 32);
        task->unk1C = 0x1600;
        task->unk20 = task->unk22 = (rand() % 6144 + 0xE00) / 16;
    }
}

static s32 func_801B6570(D_801EE660_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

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
    prim->dispatch = D_801E7E08;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 6) {
        prim->depth = (arg0->unkC - 6) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801EE674 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801EE674);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 8;
    arg0->unk20 += arg0->unk22;
    arg0->unk22 -= arg0->unk22 / 10;
    arg0->unkC++;
    return (arg0->unkC >= 14) * 2;
}

static s32 func_801B6748(D_801EE660_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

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
    prim->dispatch = D_801E7E08;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 4) {
        prim->depth = (arg0->unkC - 4) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801EE674 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801EE674);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 12;
    arg0->unkC++;
    return (arg0->unkC >= 12) * 2;
}

static s32 func_801B68F4(D_801EE660_Node *arg0) {
    D_801EE660_Node *task;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 34 && arg0->unkC % 4 == 1) {
        task = func_800B2A84(&D_801EE660, func_801B6570);
        task->unkC = 0;
        task->unk10.vx = D_801EE678.vx;
        task->unk10.vy = 0;
        task->unk10.vz = D_801EE678.vz;
        task->unk18 = rand() % 4096;
        task->unk1A = rand() % 50 + 40;
        task->unk1C = task->unk1E = 853;
        task->unk20 = task->unk22 = 1365;
    }
    if (arg0->unkC < 36 && arg0->unkC % 4 == 1) {
        task = func_800B2A84(&D_801EE660, func_801B6748);
        task->unkC = 0;
        task->unk10.vx = D_801EE678.vx;
        task->unk10.vy = 0;
        task->unk10.vz = D_801EE678.vz;
        task->unk18 = rand() % 4096;
        task->unk1A = rand() % 65 + 25;
        task->unk1C = task->unk1E = 1843;
        task->unk20 = 896;
    }
    arg0->unkC++;
    return (arg0->unkC >= 48) * 2;
}

static s32 func_801B6B24(D_801EE660_Node *arg0) {
    func_801B58E4_work *work;
    BattleEffectPrim *prim;
    s32 angle;
    s32 size;
    s32 count;
    s32 time;
    s32 i;
    s32 j;
    D_801EE700_Entry *entries = D_801EF060;

    work = func_800B3698(sizeof(func_801B58E4_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 29) {
        count = arg0->unkC / 22 + 1;
        time = arg0->unkC * 96;
        for (i = 0; i < count; i++) {
            for (j = 0; j < D_801EF060_COUNT; j++) {
                if (entries[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801EF060_COUNT) {
                break;
            }
            entries[j].unk0 = D_801EF060_UNK0_FLAG_1;
            entries[j].unk4 = 0;
            entries[j].unk6 = rand() % 1536 + 0x400;
            angle = rand() % 4096;
            size = rand() % 600 + 800;
            entries[j].unk8.vx = size * rsin(angle) >> 12;
            entries[j].unk8.vy = 0;
            entries[j].unk8.vz = size * rcos(angle) >> 12;
            entries[j].unk8.pad = angle;
            entries[j].unk10.vy = entries[j].unk10.pad = (rand() % 1024 + 0x300 + time) / 4;
        }
    }
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801E8E48;
    prim->unk08.word = 0;
    work->rot.vx = 0;
    work->rot.vy = 0;
    work->rot.vz = 0;
    RotMatrixYXZ(&work->rot, &work->m);
    work->m.t[0] = D_801EE678.vx;
    work->m.t[1] = 0;
    work->m.t[2] = D_801EE678.vz;
    CompMatrix(&D_800F02C8, &work->m, &work->m);
    work->rot.vx = work->rot.vz = 0;
    work->dir.vz = 0;
    for (j = 0; j < D_801EF060_COUNT; j++) {
        if (entries[j].unk0 & D_801EF060_UNK0_FLAG_1) {
            work->rot.vy = entries[j].unk8.pad;
            RotMatrixYXZ(&work->rot, &work->turn);
            work->turn.t[0] = entries[j].unk8.vx;
            work->turn.t[1] = 0;
            work->turn.t[2] = entries[j].unk8.vz;
            work->dir.vx = entries[j].unk6;
            work->dir.vy = entries[j].unk10.vy;
            ScaleMatrix(&work->turn, &work->dir);
            CompMatrix(&work->m, &work->turn, &work->turn);
            SetRotMatrix(&work->turn);
            SetTransMatrix(&work->turn);
            prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
            if (entries[j].unk4 >= 4) {
                prim->depth = (entries[j].unk4 - 4) * 682;
                prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
            }
            D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if (entries[j].unk4 >= 10) {
                    entries[j].unk0 = 0;
                } else {
                    entries[j].unk4++;
                    entries[j].unk10.vy += entries[j].unk10.pad;
                    entries[j].unk10.pad -= entries[j].unk10.pad / 8;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleEffectPrim));
    func_800B36B8(sizeof(func_801B58E4_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC < 38) {
        return 0;
    }
    for (j = 0; j < D_801EF060_COUNT; j++) {
        if (entries[j].unk0 & D_801EF060_UNK0_FLAG_1) {
            entries[j].unk0 = 0;
        }
    }
    return 2;
}

static s32 func_801B6FC4(D_801EE660_Node *arg0) {
    SVECTOR unused1; // the original's stack frame has room for these three
    MATRIX unused2;
    VECTOR unused3;
    BattleEffectPrim *prim;

    func_800C96E4(&arg0->unk10, arg0->unk1C, -arg0->unk10.pad);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801E4444;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 20) {
        prim->depth = (arg0->unkC - 20) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801EE674 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801EE674);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 18) {
        arg0->unk1C += arg0->unk1E;
    } else {
        if (arg0->unkC == 18) {
            arg0->unk1E = 0x400;
        }
        arg0->unk1C += arg0->unk1E;
    }
    arg0->unkC++;
    return (arg0->unkC >= 28) * 2;
}

static void func_801B70E0(void) {
    D_801EE660_Node *task;

    task = func_800B2A84(&D_801EE660, func_801B6FC4);
    task->unkC = 0;
    task->unk10 = D_801EE678;
    task->unk10.pad = D_800EF2D0[D_801ED828].unk026 * 125 >> 8;
    task->unk1C = task->unk1E = 0x80;
}

static s32 func_801B7184(D_801EE660_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_801EE6B0, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801E5698;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 4) {
        prim->depth = (arg0->unkC - 4) * 682;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801EE674 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801EE674);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 6;
    arg0->unkC++;
    return (arg0->unkC >= 10) * 2;
}

static void func_801B732C(void) {
    D_801EE660_Node *task;

    task = func_800B2A84(&D_801EE660, func_801B7184);
    task->unkC = 0;
    task->unk10.vx = 0;
    task->unk10.vy = -900;
    task->unk10.vz = 0;
    task->unk1C = task->unk1E = 0x300;
}

static s32 func_801B7374(D_801EE660_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    func_801B3E50_arg0 *mesh;

    rot.vx = 0;
    rot.vy = 0;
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
    mesh = func_800B3698(sizeof(func_801B3E50_arg0));
    mesh->unk0 = D_801DF674;
    *(s32 *)&mesh->unk8 = 0;
    mesh->unk1C = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    mesh->unk20 = D_801F0FE8;
    D_801EE674 = func_801B3E50(mesh, D_800FA5E8->ot, 3, D_801EE674);
    func_800B36B8(sizeof(func_801B3E50_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C -= arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 64;
    arg0->unkC++;
    return (arg0->unkC >= 17) * 2;
}

static void func_801B74D8(void) {
    D_801EE660_Node *task;

    task = func_800B2A84(&D_801EE660, func_801B7374);
    task->unkC = 0;
    task->unk10.vx = D_801EE678.vx;
    task->unk10.vy = 300;
    task->unk10.vz = D_801EE678.vz;
    task->unk1C = 0x4000;
    task->unk1E = 0x200;
    task->unk20 = 0x2000;
}

static s32 func_801B753C(D_801EE660_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    func_801B3E50_arg0 *mesh;
    u32 *ot;

    rot.vx = 0;
    rot.vy = 0;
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
    mesh = func_800B3698(sizeof(func_801B3E50_arg0));
    mesh->unk0 = D_801DF674;
    *(s32 *)&mesh->unk8 = 0;
    mesh->unk1C = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    mesh->unk20 = D_801F0FE8;
    ot = D_800FA5E8->ot;
    D_800FA5F0 = (s32)func_801B3E50(mesh, ot, 2, (u8 *)D_800FA5F0);
    func_800B36B8(sizeof(func_801B3E50_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 20) {
        arg0->unk20 += arg0->unk22;
        arg0->unk22 += arg0->unk22 / 16;
        if (arg0->unk20 >= 0x7000) {
            arg0->unk20 = 0x7000;
        }
    }
    arg0->unkC++;
    return (arg0->unkC >= 40) * 2;
}

static void func_801B76CC(void) {
    D_801EE660_Node *task;

    task = func_800B2A84(&D_801EE660, func_801B753C);
    task->unkC = 0;
    task->unk10.vx = D_801EE678.vx;
    task->unk10.vy = 0;
    task->unk10.vz = D_801EE678.vz;
    task->unk1C = 0xE00;
    task->unk20 = 0x2800;
    task->unk22 = 426;
}

static s32 func_801B772C(D_801EE660_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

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
    prim->dispatch = D_801E68E0;
    *(s32 *)&prim->unk08.cv = 0;
    prim->depth = 0xA00;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK04 | BATTLE_EFFECT_PRIM_FLAG_UNK08 | BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    D_800FA5F0 = func_800CBC68(prim, &D_800FA5E8->unk4064[1], 6, D_800FA5F0);
    rot.vy = arg0->unk1A;
    RotMatrixYXZ(&rot, &m);
    scale.vx = scale.vz = arg0->unk1C - 0x100;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    prim->depth = 0x600;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    D_800FA5F0 = func_800CBC68(prim, &D_800FA5E8->unk4064[1], 7, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += 4;
    arg0->unk1A -= 2;
    arg0->unkC++;
    return (arg0->unkC >= 40) * 2;
}

static s32 func_801B7924(D_801EE660_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    scale.vx = arg0->unk1C;
    scale.vy = arg0->unk20;
    scale.vz = 0;
    ScaleMatrix(&m, &scale);
    func_800C96E4(&arg0->unk10, arg0->unk1C, 0);
    SetRotMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801DE6C4;
    *(s32 *)&prim->unk08.cv = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk10.vx += arg0->unk1E;
    arg0->unkC++;
    return (arg0->unkC >= 40) * 2;
}

static void func_801B7A38(void) {
    D_801EE660_Node *task;
    s32 i;

    task = func_800B2A84(&D_801EE660, func_801B772C);
    task->unkC = 0;
    task->unk10.vx = D_801EE678.vx;
    task->unk10.vy = -9000;
    task->unk10.vz = D_801EE678.vz;
    task->unk18 = rand() % 4096;
    task->unk1A = rand() % 4096;
    task->unk1C = 0x3000;
    task->unk20 = 0x3000;
    for (i = 0; i < 8; i++) {
        task = func_800B2A84(&D_801EE660, func_801B7924);
        task->unkC = 0;
        task->unk10.vx = D_801EE678.vx - (1700 - rand() % 3400);
        task->unk10.vy = rand() % 700 - (i * 700 + 11350);
        task->unk10.vz = D_801EE678.vz - (1700 - rand() % 3400);
        task->unk18 = (task->unk10.vx & 1) << 11;
        task->unk1C = rand() % 1792 + 0x200;
        task->unk1E = rand() % 25 + 5;
        if (task->unk10.vx < D_801EE678.vx) {
            task->unk1E = -task->unk1E;
        }
        task->unk20 = rand() % 1280 + 0x200;
        if (task->unk1C < task->unk20) {
            task->unk20 = task->unk20 * 2 / 3;
        }
    }
}

static s32 func_801B7D40(D_801EE660_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    if (arg0->unkE > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unkE--;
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
    prim->dispatch = D_801DD58C;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 12) {
        prim->depth = (arg0->unkC - 12) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unk18 += arg0->unk1A;
        arg0->unk1A -= arg0->unk1A / 5;
        arg0->unk1C += arg0->unk1E;
        arg0->unk1E -= arg0->unk1E / 6;
        arg0->unk20 += arg0->unk22;
        arg0->unk22 -= arg0->unk22 / 12;
        arg0->unkC++;
        return (arg0->unkC >= 20) * 2;
    }
    return 0;
}

static void func_801B7F88(void) {
    D_801EE660_Node *task;
    s32 i;

    for (i = 0; i < 6; i++) {
        task = func_800B2A84(&D_801EE660, func_801B7D40);
        task->unkC = 0;
        task->unkE = i * 3;
        task->unk10.vx = D_801EE678.vx;
        task->unk10.vy = rand() % 900 - (i * 900 + 11450);
        task->unk10.vz = D_801EE678.vz;
        task->unk18 = rand() % 4096;
        task->unk1A = rand() % 110 + 10;
        task->unk1C = task->unk1E = (rand() % 3072 + 0x600) / 4;
        task->unk20 = task->unk22 = (rand() % 3584 + 0x400) / 10;
    }
}

static s32 func_801B8170(D_801EE660_Node *arg0) {
    TILE_1 *prim;
    s32 grey;
    s32 i;
    s32 j;
    D_801EE700_Entry *entries = D_801EF9C0;

    func_800B3698(sizeof(func_801B96A8_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC == 0) {
        for (i = 0; i < 160; i++) {
            for (j = 0; j < D_801EF9C0_COUNT; j++) {
                if (entries[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801EF9C0_COUNT) {
                break;
            }
            entries[j].unk0 = D_801EF9C0_UNK0_FLAG_1;
            entries[j].unk4 = 0;
            entries[j].unk8.vx = rand() % 320;
            entries[j].unk8.vy = rand() % 216;
            grey = rand() % 255;
            entries[j].unk10.vx = grey | (grey << 8);
            entries[j].unk10.vy = grey | 0x6800;
        }
    }
    prim = (TILE_1 *)D_800FA5F0;
    for (j = 0; j < D_801EF9C0_COUNT; j++) {
        if (entries[j].unk0 & D_801EF9C0_UNK0_FLAG_1) {
            prim->tag = 2 << 24;
            *(s32 *)&prim->r0 = *(s32 *)&entries[j].unk10;
            *(s32 *)&prim->x0 = *(s32 *)&entries[j].unk8;
            addPrim(&D_800FA5E8->unk4064[261], prim);
            prim++;
        }
    }
    D_800FA5F0 = (s32)prim;
    func_800B36B8(sizeof(func_801B96A8_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC < 60) {
        return 0;
    }
    for (j = 0; j < D_801EF9C0_COUNT; j++) {
        if (entries[j].unk0 & D_801EF9C0_UNK0_FLAG_1) {
            entries[j].unk0 = 0;
        }
    }
    return 2;
}

static s32 func_801B8418(D_801EE660_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = 0;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = D_800FA500;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801DEDC4;
    *(s32 *)&prim->unk08.cv = 0;
    prim->depth = 0x400;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK04 | BATTLE_EFFECT_PRIM_FLAG_UNK08 | BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    D_801EE674 = (u8 *)func_800CBC68(prim, &D_800FA5E8->unk4064[2], 12, (s32)D_801EE674);
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = 0;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = D_800FA500;
    scale.vx = scale.vy = scale.vz = arg0->unk1C + 0x60;
    ScaleMatrix(&m, &scale);
    SetRotMatrix(&m);
    prim->depth = 0xA00 - (arg0->unkC << 5);
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    D_801EE674 = (u8 *)func_800CBC68(prim, &D_800FA5E8->unk4064[1], 12, (s32)D_801EE674);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 18) {
        arg0->unk10.vy += arg0->unk22;
        if (arg0->unk22 > 0) {
            arg0->unk22--;
        }
    }
    arg0->unkC++;
    return (arg0->unkC >= 60) * 2;
}

static void func_801B8624(void) {
    D_801EE660_Node *task;

    task = func_800B2A84(&D_801EE660, func_801B8418);
    task->unkC = 0;
    task->unk10.vx = D_801EE678.vx;
    task->unk10.vy = -50;
    task->unk10.vz = D_801EE678.vz;
    task->unk1C = 0xF00;
    task->unk22 = 18;
}

static s32 func_801B8680(D_801EE660_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    MATRIX *view;
    func_801B3E50_arg0 *mesh;
    SVECTOR *from;
    SVECTOR *to;
    SVECTOR *out;
    s32 count;
    s32 less;
    s32 amount;
    s32 i;

    if (arg0->unkE > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unkE--;
        return 0;
    }
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    scale.vx = scale.vz = arg0->unk1C;
    scale.vy = arg0->unk20;
    ScaleMatrix(&m, &scale);
    view = func_800C96E4(&arg0->unk10, arg0->unk1C, 0);
    SetRotMatrix(&m);
    D_801F0C80 = m;
    D_801F0C80.t[0] = view->t[0];
    D_801F0C80.t[1] = view->t[1];
    D_801F0C80.t[2] = view->t[2];
    mesh = func_800B3698(sizeof(func_801B3E50_arg0));
    mesh->unk0 = D_801E0E5C;
    mesh->unkC = arg0->unk18;
    *(s32 *)&mesh->unk8 = 0;
    mesh->unk1C = 0x20F3;
    amount = (arg0->unkC << 12) / 36;
    from = D_801E1954;
    to = D_801E1CA4;
    out = D_801F0CA0;
    count = D_801E0E5C[1];
    less = amount - ONE;
    for (i = 0; i < count; i++, from++, to++, out++) {
        out->vx = from->vx + ((to->vx - from->vx) * amount >> 12);
        out->vy = from->vy + ((to->vy - from->vy) * less >> 12);
        out->vz = from->vz;
    }
    mesh->unk4 = (u32 *)D_801F0CA0;
    mesh->unk20 = D_801F0FE8;
    D_801EE674 = func_801B3E50(mesh, D_800FA5E8->ot, 2, D_801EE674);
    func_800B36B8(sizeof(func_801B3E50_arg0));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unk20 += arg0->unk22;
        arg0->unk22 -= arg0->unk22 / 12;
        arg0->unkC++;
        return (arg0->unkC >= 36 - arg0->unkE) * 2;
    }
    return 0;
}

static void func_801B8964(void) {
    D_801EE660_Node *task;
    s32 i;

    for (i = 0; i < 4; i++) {
        task = func_800B2A84(&D_801EE660, func_801B8680);
        task->unkC = 0;
        task->unkE = i * 2;
        task->unk10.vx = D_801EE678.vx;
        task->unk10.vy = -12200;
        task->unk10.vz = D_801EE678.vz;
        task->unk1C = 0xC00;
        task->unk20 = task->unk22 = 320;
        if (i == 0) {
            task->unk18 = 0;
        } else {
            task->unk18 = 0x600 + i * 0x200;
        }
    }
}

static s32 func_801B8A24(D_801EE660_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0x400;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = arg0->unk1C;
    scale.vz = 0;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801DEB54;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC < 4) {
        prim->depth = ONE - (arg0->unkC << 10);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801EE674 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801EE674);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 16;
    arg0->unkC++;
    return (arg0->unkC >= 39) * 2;
}

static void func_801B8BC0(void) {
    D_801EE660_Node *task;

    task = func_800B2A84(&D_801EE660, func_801B8A24);
    task->unkC = 0;
    task->unk10.vx = D_801EE678.vx;
    task->unk10.vy = -12200;
    task->unk10.vz = D_801EE678.vz;
    task->unk18 = rand() % 4096;
    task->unk1A = -16;
    task->unk1C = task->unk1E = 0x60;
}

static s32 func_801B8C54(D_801EE660_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0x400;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = arg0->unk1C;
    scale.vz = 0;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801E90C0;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 2) {
        prim->depth = (arg0->unkC - 2) << 8;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801EE674 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801EE674);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 12;
    arg0->unkC++;
    return (arg0->unkC >= 18) * 2;
}

static void func_801B8DFC(void) {
    D_801EE660_Node *task;

    task = func_800B2A84(&D_801EE660, func_801B8C54);
    task->unkC = 0;
    task->unk10.vx = D_801EE678.vx;
    task->unk10.vy = -12200;
    task->unk10.vz = D_801EE678.vz;
    task->unk18 = rand() % 4096;
    task->unk1A = -48;
    task->unk1C = task->unk1E = 266;
}

static s32 func_801B8E90(D_801EE660_Node *arg0) {
    func_801B8E90_work *work;
    TILE_1 *prim;
    s32 speed;
    s32 i;
    s32 j;
    D_801EE700_Entry *entries = D_801EE700;

    work = func_800B3698(sizeof(func_801B8E90_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 29) {
        for (i = 0; i < 5; i++) {
            for (j = 0; j < D_801EE700_COUNT; j++) {
                if (entries[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801EE700_COUNT) {
                break;
            }
            entries[j].unk0 = D_801EE700_UNK0_FLAG_1;
            entries[j].unk4 = 0;
            entries[j].unk8 = D_801F0CA0[rand() % D_801F0CA0_COUNT];
            work->dir.vx = rand() % 4096 - 0x800;
            work->dir.vy = rand() % 4096 - 0x800;
            work->dir.vz = rand() % 4096 - 0x800;
            VectorNormal(&work->dir, &work->dir);
            speed = rand() % 35 + 12;
            entries[j].unk10.vx = speed * work->dir.vx >> 12;
            entries[j].unk10.vy = speed * work->dir.vy >> 12;
            entries[j].unk10.vz = speed * work->dir.vz >> 12;
        }
    }
    SetRotMatrix(&D_801F0C80);
    SetTransMatrix(&D_801F0C80);
    prim = (TILE_1 *)D_800FA5F0;
    work->ot = D_800FA5E8->ot;
    work->shift = 4;
    for (j = 0; j < D_801EE700_COUNT; j++) {
        if (entries[j].unk0 & D_801EE700_UNK0_FLAG_1) {
            gte_ldv0(&entries[j].unk8);
            gte_rtps();
            prim->tag = 2 << 24;
            *(s32 *)&prim->r0 = D_801ED688[entries[j].unk4];
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                entries[j].unk4++;
                if (entries[j].unk4 >= D_801ED688_COUNT) {
                    entries[j].unk0 = 0;
                } else {
                    entries[j].unk8.vx += entries[j].unk10.vx;
                    entries[j].unk8.vy += entries[j].unk10.vy;
                    entries[j].unk8.vz += entries[j].unk10.vz;
                }
            }
            gte_stflg(&work->flag);
            if (!(work->flag & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
                gte_stsxy(&prim->x0);
                gte_stsz(&work->depth);
                addPrim(&work->ot[work->depth >> work->shift], prim);
                prim++;
            }
        }
    }
    D_800FA5F0 = (s32)prim;
    func_800B36B8(sizeof(func_801B8E90_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC < 36) {
        return 0;
    }
    for (j = 0; j < D_801EE700_COUNT; j++) {
        if (entries[j].unk0 & D_801EE700_UNK0_FLAG_1) {
            entries[j].unk0 = 0;
        }
    }
    return 2;
}

static s32 func_801B931C(D_801EE660_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    func_801B3E50_arg0 *mesh;

    rot.vx = arg0->unk18;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = arg0->unk1C;
    scale.vz = arg0->unk20;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_801EE6B0, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    mesh = func_800B3698(sizeof(func_801B3E50_arg0));
    mesh->unk0 = D_801E1FEC;
    *(s32 *)&mesh->unk8 = 0;
    mesh->unk1C = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 57) {
        mesh->unkC = (arg0->unkC - 57) << 9;
        mesh->unk1C |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    mesh->unk20 = D_801F0FE8;
    D_801EE674 = func_801B3E50(mesh, D_800FA5E8->ot, 2, D_801EE674);
    func_800B36B8(sizeof(func_801B3E50_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 30 && arg0->unkC < 40) {
        arg0->unk18 -= arg0->unk1A;
    }
    arg0->unkC++;
    return (arg0->unkC >= 65) * 2;
}

static s32 func_801B94B0(D_801EE660_Node *arg0) {
    SVECTOR rot;
    SVECTOR pos;
    MATRIX m;
    MATRIX unused; // the original's stack frame has room for it
    VECTOR scale;
    VECTOR unused2;
    VECTOR dir;
    VECTOR axis;
    func_801B3E50_arg0 *mesh;

    func_801B52A8(&D_800EF2D0[D_801ED828], 1, &dir, &pos);
    func_800C6F88(func_800C6EAC(&D_801ED6B8, &dir, &axis), &m, &axis);
    MulMatrix(&m, &D_801EE690);
    m.t[0] = pos.vx;
    m.t[1] = pos.vy;
    m.t[2] = pos.vz;
    scale.vx = scale.vz = arg0->unk1C;
    scale.vy = arg0->unk20;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    mesh = func_800B3698(sizeof(func_801B3E50_arg0));
    mesh->unk0 = D_801E1FEC;
    *(s32 *)&mesh->unk8 = 0;
    mesh->unk1C = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 57) {
        mesh->unkC = (arg0->unkC - 57) << 9;
        mesh->unk1C |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    mesh->unk20 = D_801F0FE8;
    D_801EE674 = func_801B3E50(mesh, D_800FA5E8->ot, 2, D_801EE674);
    func_800B36B8(sizeof(func_801B3E50_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 65) * 2;
}

static void func_801B966C(void) {
    D_801EE660_Node *task;

    task = func_800B2A84(&D_801EE660, func_801B94B0);
    task->unkC = 0;
    task->unk1C = 0x4000;
    task->unk20 = 0x1E00;
}

static s32 func_801B96A8(D_801EE660_Node *arg0) {
    func_801B96A8_work *work;
    BattleSpritePrim *prim;
    s32 angle;
    s32 size;
    s32 active;
    s32 i;
    s32 j;
    D_801EE700_Entry *entries = D_801EE700;

    work = func_800B3698(sizeof(func_801B96A8_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 21) {
        for (i = 0; i < 8; i++) {
            for (j = 0; j < D_801EE700_COUNT; j++) {
                if (entries[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801EE700_COUNT) {
                break;
            }
            entries[j].unk0 = D_801EE700_UNK0_FLAG_1;
            entries[j].unk4 = 0;
            entries[j].unk6 = rand() % 640 + 0x200;
            angle = rand() % 4096;
            size = rand() % 600 + 600;
            entries[j].unk8.vx = size * rsin(angle) >> 12;
            entries[j].unk8.vy = -(rand() % 6500 + 900);
            entries[j].unk8.vz = size * rcos(angle) >> 12;
            work->dir.vx = rsin(angle);
            work->dir.vy = rand() % 4096 - 0x800;
            work->dir.vz = rcos(angle);
            VectorNormal(&work->dir, &work->dir);
            size = rand() % 75 + 15;
            entries[j].unk10.vx = size * work->dir.vx >> 12;
            entries[j].unk10.vy = size * work->dir.vy >> 12;
            entries[j].unk10.vz = size * work->dir.vz >> 12;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801ECEF0;
    prim->flags = 0;
    work->rot.vx = 0;
    work->rot.vy = 0;
    work->rot.vz = 0;
    RotMatrixYXZ(&work->rot, &work->m);
    work->m.t[0] = D_801EE678.vx;
    work->m.t[1] = 0;
    work->m.t[2] = D_801EE678.vz;
    CompMatrix(&D_800F02C8, &work->m, &work->m);
    gte_SetLightMatrix(&work->m);
    gte_func_801ABBD8_ldbk(&work->m);
    for (j = 0; j < D_801EE700_COUNT; j++) {
        if (entries[j].unk0 & D_801EE700_UNK0_FLAG_1) {
            gte_ldv0(&entries[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(entries[j].unk6);
            prim->frame = entries[j].unk4;
            gte_mvlvtr();
            D_801EE674 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801EE674);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)prim->nextOffset < 0) {
                    entries[j].unk0 = 0;
                } else {
                    active++;
                    entries[j].unk4++;
                    entries[j].unk8.vx += entries[j].unk10.vx;
                    entries[j].unk8.vy += entries[j].unk10.vy;
                    entries[j].unk8.vz += entries[j].unk10.vz;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801B96A8_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (active == 0) * 2;
}

static s32 func_801B9B68(D_801EE660_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    func_801B1960_arg0 *mesh;

    rot.vx = 0;
    rot.vy = 0;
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
    mesh = func_800B3698(sizeof(func_801B1960_arg0));
    mesh->unk0 = D_801EB2B0;
    mesh->unk20 = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    *(s32 *)&mesh->unk8 = 0;
    mesh->unk18.x = 0;
    mesh->unk18.y = 0;
    mesh->unk18.w = 64;
    mesh->unk18.h = 128;
    mesh->unk10 = 0;
    mesh->unk14 = arg0->unkC * 24;
    if (arg0->unkC >= 14) {
        mesh->unkC = (arg0->unkC - 14) * 341;
        mesh->unk20 |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801EE674 = (u8 *)func_801B1960(mesh, D_800FA5E8->ot, 2, (func_801B1960_prim *)D_801EE674);
    func_800B36B8(sizeof(func_801B1960_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 26) * 2;
}

static void func_801B9D0C(void) {
    D_801EE660_Node *task;

    task = func_800B2A84(&D_801EE660, func_801B9B68);
    task->unkC = 0;
    task->unk10.vx = D_801EE678.vx;
    task->unk10.vy = 0;
    task->unk10.vz = D_801EE678.vz;
    task->unk1C = 0x1000;
    task->unk20 = 0x2000;
}

static s32 func_801B9D64(D_801EE660_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    func_801B1960_arg0 *mesh;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = 0x3800;
    scale.vy = arg0->unk20;
    scale.vz = 0x1000;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_801EE6B0, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    mesh = func_800B3698(sizeof(func_801B1960_arg0));
    mesh->unk0 = D_801E9330;
    mesh->unk20 = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    *(s32 *)&mesh->unk8 = 0;
    mesh->unk18.x = 0;
    mesh->unk18.y = 0;
    mesh->unk18.w = 64;
    mesh->unk18.h = 128;
    mesh->unk10 = 0;
    mesh->unk14 = arg0->unk1C;
    if (arg0->unkC >= 18) {
        mesh->unkC = (arg0->unkC - 18) << 9;
        mesh->unk20 |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801EE674 = (u8 *)func_801B1960(mesh, D_800FA5E8->ot, 2, (func_801B1960_prim *)D_801EE674);
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    scale.vx = 0x3880;
    scale.vy = arg0->unk20;
    scale.vz = 0x10C0;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_801EE6B0, &m, &m);
    SetRotMatrix(&m);
    D_801EE674 = (u8 *)func_801B1960(mesh, D_800FA5E8->ot, 2, (func_801B1960_prim *)D_801EE674);
    func_800B36B8(sizeof(func_801B1960_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E--;
    arg0->unk20 += arg0->unk22;
    arg0->unk22 -= arg0->unk22 / 4;
    arg0->unkC++;
    return (arg0->unkC >= 26) * 2;
}

static void func_801B9FC8(void) {
    D_801EE660_Node *task;

    task = func_800B2A84(&D_801EE660, func_801B9D64);
    task->unkC = 0;
    task->unk10.vx = 0;
    task->unk10.vy = 0;
    task->unk10.vz = -1100;
    task->unk1C = task->unk1E = 32;
    task->unk20 = task->unk22 = 0x400;
}

static s32 func_801BA01C(D_801EE660_Node *arg0) {
    func_801B96A8_work *work;
    BattleSpritePrim *prim;
    s32 i;
    s32 j;
    D_801EE700_Entry *entries = D_801EF060;

    work = func_800B3698(sizeof(func_801B96A8_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 21) {
        for (i = 0; i < 5; i++) {
            for (j = 0; j < D_801EF060_COUNT; j++) {
                if (entries[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801EF060_COUNT) {
                break;
            }
            entries[j].unk0 = D_801EF060_UNK0_FLAG_1;
            entries[j].unk4 = 0;
            entries[j].unk6 = rand() % 3072 + 0x300;
            entries[j].unk8.vx = rand() % 6000 - 3000;
            entries[j].unk8.vy = -(rand() % 1500);
            entries[j].unk8.vz = -(rand() % 8000 + 1100);
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801ECB60;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    work->rot.vx = 0;
    work->rot.vy = 0;
    work->rot.vz = 0;
    RotMatrixYXZ(&work->rot, &work->m);
    work->m.t[0] = D_801EE678.vx;
    work->m.t[1] = 0;
    work->m.t[2] = D_801EE678.vz;
    CompMatrix(&D_801EE6B0, &work->m, &work->m);
    gte_SetLightMatrix(&work->m);
    gte_func_801ABBD8_ldbk(&work->m);
    for (j = 0; j < D_801EF060_COUNT; j++) {
        if (entries[j].unk0 & D_801EF060_UNK0_FLAG_1) {
            gte_ldv0(&entries[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(entries[j].unk6);
            prim->frame = entries[j].unk4;
            gte_stlvnl(&work->pos);
            VectorNormal(&work->pos, &work->dir);
            i = -(entries[j].unk6 >> 3);
            work->pos.vx += work->dir.vx * i >> 12;
            work->pos.vy += work->dir.vy * i >> 12;
            work->pos.vz += work->dir.vz * i >> 12;
            gte_SetTransVector(&work->pos);
            D_801EE674 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801EE674);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)prim->nextOffset < 0) {
                    entries[j].unk0 = 0;
                } else {
                    entries[j].unk4++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801B96A8_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC < 25) {
        return 0;
    }
    for (j = 0; j < D_801EF060_COUNT; j++) {
        if (entries[j].unk0 & D_801EF060_UNK0_FLAG_1) {
            entries[j].unk0 = 0;
        }
    }
    return 2;
}

static s32 func_801BA4B0(D_801EE660_Node *arg0) {
    s32 offset;

    offset = rcos((arg0->unkC << 10) / 14) * 140 >> 12;
    D_800F02C0.unk2 = (arg0->unkC & 1) ? offset : -offset;
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        return (arg0->unkC >= 14) * 2;
    }
    return 0;
}

static s32 func_801BA574(D_801EE660_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801EE670, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

static s32 func_801BA5CC(D_801EE660_Node *arg0) {
    s32 frame;

    CompMatrix(&D_800F02C8, &D_801EE690, &D_801EE6B0);
    frame = (rcos(arg0->unkC << 9) + ONE) >> 1;
    D_801F0FE8 = 0x30587F;
    gte_SetFarColor(0x30, 0x30, 0x80);
    gte_ldrgb(&D_801F0FE8);
    gte_lddp(frame);
    gte_dpcs();
    gte_strgb(&D_801F0FE8);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        if ((D_800EEC5C & BATTLE_STATE_UNK001) || func_800C5490() < 0) {
            return 0;
        }
    }
    if (arg0->unkC == 0) {
        func_801B50F0(D_801ED6D8, &D_801EE690, &D_800EF2D0[D_801ED828]);
        func_800BD594();
        func_800B3B54(&D_800EF2D0[D_801ED828], &D_801EE6E0, &D_801BADC4);
    }
    frame = arg0->unkC;
    if (frame < 35) {
        if (frame == 0) {
            func_800C2AB0(&D_800EF2D0[D_801ED828], 1);
        }
        if (frame == 5) {
            func_800C52D0(538, D_801EE670);
        }
        if (frame == 15) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800BB084(D_801EE670);
        }
    } else if ((frame -= 35) < 70) {
        if (frame == 0) {
            func_800C2AB0(&D_800EF2D0[D_801ED828], 2);
            func_801B5374();
            func_800C4764(D_801ED154, 0, 0x80);
        }
        if (frame == 1) {
            func_801B55F4();
        }
        if (frame == 12) {
            func_801B5848();
        }
        if (frame == 16) {
            func_801B5160(func_801B58E4);
            func_801B5160(func_801B5DF4);
        }
        if (frame == 22) {
            func_801B6414();
            func_801B5160(func_801B68F4);
        }
        if (frame == 32) {
            func_801B5160(func_801B6B24);
        }
        if (frame == 50) {
            func_801B70E0();
        }
        if (frame == 62) {
            func_801B732C();
        }
        if (frame == 69) {
            func_800C6D3C(2, 1, 4, 0xFF);
        }
    } else if ((frame -= 70) < 19) {
        if (frame == 2) {
            func_801B74D8();
        }
    } else if ((frame -= 19) < 40) {
        if (frame == 0) {
            func_801B51BC();
            func_800C52D0(539, D_801EE670);
        }
        if (frame == 10) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800BB084(D_801EE670);
        }
        if (frame == 0) {
            func_801B76CC();
            func_801B7A38();
            func_801B7F88();
        }
    } else if ((frame -= 40) < 60) {
        if (frame == 0) {
            func_800C4764(D_801ED3A8, 0, 0x80);
            func_801B5160(func_801B8170);
            func_801B8624();
        }
        if (frame == 24) {
            func_801B8964();
        }
        if (frame == 21) {
            func_801B8BC0();
        }
        if (frame == 24) {
            func_801B8DFC();
            func_801B5160(func_801B8E90);
        }
        if (frame == 0) {
            D_800EF2D0[D_801ED824].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    } else if ((frame -= 60) < 20) {
        if (frame == 0) {
            func_801B518C();
            func_801B966C();
            func_801B5160(func_801B96A8);
            func_801B9D0C();
            D_800EF2D0[D_801ED824].flags &= ~BATTLE_SLOT_FLAG_UNK04;
        }
    } else if ((frame -= 20) < 45) {
        if (frame == 0) {
            func_800C2AB0(&D_800EF2D0[D_801ED828], 3);
        }
        if (frame == 19) {
            func_801B9FC8();
        }
        if (frame == 20) {
            func_801B5160(func_801BA01C);
        }
        if (frame == 32) {
            func_800C6D3C(12, 6, 15, 0xFF);
        }
        if (frame == 18) {
            D_800EF2D0[D_801ED828].flags |= BATTLE_SLOT_FLAG_UNK08;
        }
        if (frame == 17) {
            func_801B5160(func_801BA4B0);
        }
    } else if ((frame -= 45) < 25) {
        if (frame == 0) {
            func_800C2AB0(&D_800EF2D0[D_801ED828], 4);
            D_800EF2D0[D_801ED828].flags &= ~BATTLE_SLOT_FLAG_UNK08;
        }
        if (frame == 1) {
            func_801B5160(func_801BA574);
        }
    }
    if (arg0->unkC == 307) {
        func_800C00D8(D_801ED820->anims->parts, D_801ED820->anims->unk010);
    }
    if (arg0->unkC >= 306) {
        func_800C6DB4(0x800 - ((arg0->unkC - 306) << 8), 0);
    }
    arg0->unkC++;
    if (arg0->unkC < 315) {
        return 0;
    }
    func_800C6DB4(0, 0);
    return 2;
}

static s32 func_801BAD00(D_801EE660_Node *arg0) {
    s32 active;

    D_801EE674 = (arg0->unkC & 1) ? D_801EE670 + 0x10000 : D_801EE670;
    active = func_800B2B68(&D_801EE660);
    arg0->unkC++;
    return (active == 0) * 2;
}
