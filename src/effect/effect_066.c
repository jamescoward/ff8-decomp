/**
 * @file effect_066.c
 * @brief Griever + Ultimecia Death
 */
#include "common.h"
#include "psxsdk/libgte.h"
#include "psxsdk/inline_c.h"
#include "battle.h"
#include "battle/bc_object5.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"
#include "effect.h"
#include "effect/effect_066.h"
#include "effect/gte_func_801ABBD8.h"
#include "psxsdk/libcd.h"
#include "battle/bc_object14.h"
#include "effect/lib/emit_mode.h"
#include "psxsdk/libc.h"
#include "battle/bc_object16.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object17.h"
#include "peripherals/vibration.h"
#include "snd_init.h"
#include "effect/gte_func_801A2144.h"
#include "effect/gte_func_801A0774.h"

typedef struct {
    /* 0x00 */ EffectMeshTri *triangles;
    /* 0x04 */ SVECTOR *vertices;
    /* 0x08 */ u16 triangleCount;
    /* 0x0A */ u16 quadCount;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u32 unk20;
    /** 0x24 */ s32 unk24;
    /** 0x28 */ u8 unk28;
    /** 0x29 */ u8 unk29;
    /** 0x2A */ u8 unk2A;
    /** 0x2B */ u8 pad2B;
    /* 0x2C */ u16 *faceState;
    /** 0x30 */ u8 pad30[0x38 - 0x30];
    /** 0x38 */ u32 unk38;
    /** 0x3C */ u8 pad3C[0x44 - 0x3C];
    /** 0x44 */ s32 unk44;
    /** 0x48 */ s32 unk48;
    /** 0x4C */ s32 unk4C;
    /** 0x50 */ s32 unk50;
    /** 0x54 */ s32 unk54;
    /* 0x58 */ SVECTOR faceVertices[4];
    /** 0x78 */ SVECTOR unk78;
    /** 0x80 */ SVECTOR unk80;
    /** 0x88 */ u8 pad88[0xB0 - 0x88];
} GrieverMesh;

static s32 func_801A7008(EffectMesh *arg0, GrieverMesh *arg1, u32 *arg2, s32 arg3, s32 arg4);

extern MATRIX D_801B3754;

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
} func_801A2B60_prim;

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
} func_801A3A1C_prim;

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
} func_801A350C_prim;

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
} func_801A2770_prim;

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
} func_801A23DC_prim;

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
} func_801A2FBC_prim;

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
} func_801A20AC_prim;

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
} func_801A402C_arg0;

void *func_801A3A1C(func_801A402C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

void *func_801A350C(func_801A402C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

static void *func_801A2FBC(func_801A402C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

void *func_801A2B60(func_801A402C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

void *func_801A2770(func_801A402C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

void *func_801A23DC(func_801A402C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

static void *func_801A20AC(func_801A402C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

static void *func_801A1DD4(func_801A402C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ u16 x1;
    /** 0x0E */ u16 y1;
    /** 0x10 */ u16 x2;
    /** 0x12 */ u16 y2;
} func_801A1DD4_prim;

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
} func_801A131C_packet;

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
} func_801A0C8C_packet;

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
} func_801A0688_packet;

typedef union {
    /** 0x00 */ u32 word;
    /** 0x00 */ CVECTOR cv;
} func_801A1B3C_colour;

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
    /** 0x5C */ func_801A1B3C_colour unk5C[5];
    /** 0x70 */ s32 unk70;
    /** 0x74 */ s32 unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ s32 unk7C;
    /** 0x80 */ s32 unk80;
    /** 0x84 */ s32 unk84;
    /** 0x88 */ u32 unk88;
    /** 0x8C */ u32 unk8C;
} func_801A1B3C_arg0;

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
} func_801A1B3C_prim;

static func_801A1B3C_prim *func_801A131C(func_801A1B3C_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1B3C_prim *arg3);

static func_801A1B3C_prim *func_801A0C8C(func_801A1B3C_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1B3C_prim *arg3);

static func_801A1B3C_prim *func_801A0688(func_801A1B3C_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1B3C_prim *arg3);

static func_801A1B3C_prim *func_801A017C(func_801A1B3C_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1B3C_prim *arg3);

extern u8 *D_801B45D4;

extern s16 D_801B6272[];

extern SVECTOR D_801B45DC;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 code;
    /** 0x08 */ s16 x0;
    /** 0x0A */ s16 y0;
    /** 0x0C */ u8 u0;
    /** 0x0D */ u8 v0;
    /** 0x0E */ u16 clut;
    /** 0x10 */ s16 w;
    /** 0x12 */ s16 h;
} func_801A7974_sprite;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s16 *unk14;
    /** 0x18 */ MATRIX *unk18;
    /** 0x1C */ BattleEffectSlot *unk1C;
} func_801A43EC_arg0;

static s32 func_801A43EC(func_801A43EC_arg0 *arg0);

extern s32 D_801B6378;

extern func_800B2A84_List D_801B45C4;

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
} D_801B45C4_Node;

s32 func_801AB3F4(D_801B45C4_Node *arg0);

s32 func_801A7BC8(D_801B45C4_Node *arg0);

static s32 func_801A7974(D_801B45C4_Node *arg0);

#define GRIEVER_DETACH_ORDER_RANGE 320
#define GRIEVER_DETACH_HEIGHT -6000

#define D_801B3574_COUNT 800
#define D_801B3574_UNK0_FLAG_1 0x1

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801B3574_Struct;

typedef struct {
    /** 0x00 */ u8 pad00[0x0C - 0x00];
    /** 0x0C */ s16 unkC;
} func_801ABBD8_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0x08 - 0x00];
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ u8 pad28[0x48 - 0x28];
} func_801ABBD8_work;

extern BattleSpriteAnim D_801ACE1C;
extern D_801B3574_Struct *D_801B3574;

static void func_801A6EAC(GrieverMesh *mesh);

typedef struct {
    /** 0x00 */ func_800BB1B4_arg1 unk0;
    /** 0x2C */ s32 unk2C;
    /** 0x30 */ s32 unk30;
    /** 0x34 */ s32 unk34;
    /** 0x38 */ s32 unk38;
    /** 0x3C */ s32 unk3C;
    /** 0x40 */ s32 unk40;
    /** 0x44 */ s32 unk44;
    /** 0x48 */ u8 pad48[0x4C - 0x48];
    /** 0x4C */ s32 unk4C;
    /** 0x50 */ s32 unk50;
    /** 0x54 */ SVECTOR unk54;
    /** 0x5C */ u8 pad5C[0x74 - 0x5C];
    /** 0x74 */ SVECTOR unk74;
    /** 0x7C */ SVECTOR unk7C;
    /** 0x84 */ MATRIX unk84;
} func_801A5B24_arg0;

s32 func_801A56E0(EffectMesh *arg0, func_801A5B24_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4);

s32 func_801A5CB8(GrieverMesh *arg0, u32 *arg1, s32 arg2, s32 arg3);

#define D_801A2068_HALF 0x10000

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801CDBFC_Node;

extern void *D_801B45D8;

#define FUNC_801A43EC_FLAG_40 0x40

#define FUNC_801A43EC_FLAG_80 0x80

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
} D_801B6294_Struct;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ VECTOR unk10;
    /** 0x20 */ func_800C71D8_arg1 unk20;
} func_801A43EC_work;

extern D_801B6294_Struct D_801B6294;

extern D_801B6294_Struct D_801B6304;

extern D_801B6294_Struct *D_801B6370;

extern D_801B6294_Struct *D_801B6374;

extern SVECTOR D_801B637C;

extern SVECTOR D_801B6384;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ SVECTOR unk4[4];
    /** 0x24 */ SVECTOR unk24[4];
} D_801B625C_Struct;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801B4634_Struct;

typedef struct {
    /** 0x00 */ u8 pad0[0x8 - 0x0];
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ MATRIX unk10;
    /** 0x30 */ MATRIX unk30;
    /** 0x50 */ VECTOR unk50;
    /** 0x60 */ VECTOR unk60;
    /** 0x70 */ VECTOR unk70;
} func_801A7E60_work;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ VECTOR unk28;
    /** 0x38 */ VECTOR unk38;
} func_801A85F8_work;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ MATRIX unk28;
    /** 0x48 */ VECTOR unk48;
    /** 0x58 */ u8 pad58[0x68 - 0x58];
} func_801A9AB4_work;

// How func_801ABE6C sees an entry of D_800EF738 (BattleTint): the drawn model of a stage's part.
typedef struct {
    /** 0x00 */ u32 unk0 : 8;
    /** 0x01 */ u32 unk1_0 : 1;
    /** 0x01 */ u32 unk1_1 : 1;
    /** 0x01 */ u32 unk1_2 : 6;
    /** 0x02 */ u32 level : 16;
    /** 0x04 */ EffectMesh unk4;
    /** 0x14 */ u8 unk14[0x28 - 0x14];
    /** 0x28 */ CVECTOR tint;
} func_801ABE6C_entry;

#define D_801B625C_COUNT 1000
#define D_801B6258_COUNT 2242
#define D_801B4634_COUNT 100
#define D_801B4F94_COUNT 200
#define D_801B3570_COUNT 400
#define D_801B4634_UNK0_FLAG_1 0x1
#define D_801B4634_UNK0_FLAG_2 0x2
#define GRIEVER_FACE_FLAG_4000 0x4000
#define GRIEVER_FACE_FLAG_8000 0x8000

typedef struct {
    /** 0x00000 */ u8 unk0[0x28000];
    /** 0x28000 */ u16 unk28000[D_801B6258_COUNT];
    /** 0x29184 */ D_801B625C_Struct unk29184[D_801B625C_COUNT];
} D_801B638C_data;

extern BattleSpriteAnim D_801AC8DC;
extern BattleSpriteAnim D_801ACA88;
extern BattleSpriteAnim D_801ACC70;
extern BattleSpriteAnim D_801ACFB0;
extern s32 D_801AD0F4[];
extern s32 D_801ADCCC[];
extern s32 D_801B05F4[];
extern s32 D_801B0E9C[];
extern s32 D_801B176C[];
extern s32 D_801B1E44[];
extern s32 D_801B1F84[];
extern u8 D_801B28AC[];
extern u8 D_801B29E4[];
extern u8 D_801B2FD4[];
extern u8 D_801B3098[];
extern u8 D_801B3250[];
extern u8 D_801B32F8[];
extern u8 D_801B343C[];
extern s32 D_801B34FC[37];
extern D_801B3574_Struct *D_801B3570;
extern s32 D_801B3578[18];
extern s32 D_801B35C0[12];
extern s32 D_801B35F0[12];
extern s16 D_801B3620[];
extern EffectAnimSet *D_801B3774;
extern s32 D_801B3778;
extern s32 D_801B377C;
extern func_800B2A84_Node D_801B3784[2];
extern func_800B2A84_List D_801B37A4;
extern D_801B45C4_Node D_801B37B4[100];
extern MATRIX D_801B45E4;
extern MATRIX D_801B4604;
extern SVECTOR D_801B4624;
extern SVECTOR D_801B462C;
extern D_801B4634_Struct D_801B4634[D_801B4634_COUNT];
extern D_801B4634_Struct D_801B4F94[D_801B4F94_COUNT];
extern s32 D_801B6254;
extern u16 *D_801B6258;
extern D_801B625C_Struct *D_801B625C;
extern s32 D_801B6260;
extern s32 D_801B6264;
extern u8 D_801B638C[];
extern u8 D_801D6FAC[];

static s32 func_801AC818(D_801CDBFC_Node *arg0);
static s32 func_801AC04C(D_801B45C4_Node *arg0);
static s32 func_801A85F8(D_801B45C4_Node *arg0);
static s32 func_801A8AA4(D_801B45C4_Node *arg0);
static s32 func_801A905C(D_801B45C4_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801B45C4_Node *task;
    s32 i;

    D_801B45D4 = D_801B638C;
    D_801B3774 = arg0;
    D_801B3778 = arg0->anims->parts->half[0].unk0;
    D_801B377C = arg0->slot;
    func_800B2A00(&D_801B37A4, D_801B3784, 0x10, 2);
    task = func_800B2A84(&D_801B37A4, func_801AC818);
    task->unkC = 0;
    func_800B2A00(&D_801B45C4, D_801B37B4, sizeof(D_801B45C4_Node), 100);
    task = func_800B2A84(&D_801B45C4, func_801AC04C);
    task->unkC = 0;
    for (i = 0; i < D_801B4634_COUNT; i++) {
        D_801B4634[i].unk0 = 0;
    }
    for (i = 0; i < D_801B4F94_COUNT; i++) {
        D_801B4F94[i].unk0 = 0;
    }
    D_801B45E4 = D_800EF2D0[D_801B377C].mtx;
    return &D_801B37A4;
}

static func_801A1B3C_prim *func_801A017C(func_801A1B3C_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1B3C_prim *arg3) {
    EffectEmitTexTri *tri;
    func_801A1B3C_prim *prim;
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

static func_801A1B3C_prim *func_801A0688(func_801A1B3C_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1B3C_prim *arg3) {
    EffectEmitTexQuad *quad;
    func_801A0688_packet *prim;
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
    prim = (func_801A0688_packet *)arg3;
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
    return (func_801A1B3C_prim *)prim;
}

static func_801A1B3C_prim *func_801A0C8C(func_801A1B3C_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1B3C_prim *arg3) {
    EffectEmitGouraudTexTri *tri;
    func_801A0C8C_packet *prim;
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
    prim = (func_801A0C8C_packet *)arg3;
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
    return (func_801A1B3C_prim *)prim;
}

static func_801A1B3C_prim *func_801A131C(func_801A1B3C_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1B3C_prim *arg3) {
    EffectEmitGouraudTexQuad *quad;
    func_801A131C_packet *prim;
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
    prim = (func_801A131C_packet *)arg3;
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
    return (func_801A1B3C_prim *)prim;
}

static func_801A1B3C_prim *func_801A1B3C(func_801A1B3C_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1B3C_prim *arg3) {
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
        arg3 = func_801A017C(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk28++;
    }
    if (*arg0->unk28 != 0) {
        arg3 = func_801A0688(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk28++;
    }
    arg0->unk28 += 2;
    if (*arg0->unk28 != 0) {
        arg3 = func_801A0C8C(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk28++;
    }
    if (*arg0->unk28 != 0) {
        arg3 = func_801A131C(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk28++;
    }
    return arg3;
}

static void *func_801A1DD4(func_801A402C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitTri *tri;
    func_801A1DD4_prim *prim;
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

static void *func_801A20AC(func_801A402C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitQuad *quad;
    func_801A20AC_prim *prim;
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

void *func_801A23DC(func_801A402C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitTexTri *tri;
    func_801A23DC_prim *prim;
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

void *func_801A2770(func_801A402C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitTexQuad *quad;
    func_801A2770_prim *prim;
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
void *func_801A2B60(func_801A402C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudTri *tri;
    func_801A2B60_prim *prim;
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
INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A2B60);
#endif

static void *func_801A2FBC(func_801A402C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudQuad *quad;
    func_801A2FBC_prim *prim;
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
void *func_801A350C(func_801A402C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudTexTri *tri;
    func_801A350C_prim *prim;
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
INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A350C);
#endif

void *func_801A3A1C(func_801A402C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudTexQuad *quad;
    func_801A3A1C_prim *prim;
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

void *func_801A402C(func_801A402C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    if (!(arg0->unk1C & EFFECT_EMIT_UNK2000)) {
        arg0->unk4 = (u32 *)(arg0->unk0 + 2);
    }
    arg0->unk24 = (s32 *)((u8 *)arg0->unk0 + arg0->unk0[0]);
    if (!(arg0->unk1C & EFFECT_EMIT_UNK1000)) {
        arg0->unk18 = 0;
    }
    gte_SetFarColor(arg0->unk8.r, arg0->unk8.g, arg0->unk8.b);
    if (*arg0->unk24 != 0) {
        arg3 = func_801A1DD4(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A20AC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A23DC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A2770(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A2B60(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A2FBC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A350C(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A3A1C(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    return arg3;
}

static s32 func_801A4270(s16 **arg0) {
    s32 value;

    value = *(*arg0)++;
    if (value < 0) {
        value = D_801B6272[-value];
    }
    return value;
}

void func_801A42A4(s16 **arg0, SVECTOR *arg1) {
    arg1->vx = *(*arg0)++ * D_801B6378;
    arg1->vy = *(*arg0)++;
    arg1->vz = *(*arg0)++;
}

s32 func_801A42F4(s32 arg0, s32 arg1) {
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

static s32 func_801A43EC(func_801A43EC_arg0 *arg0) {
    MATRIX m;
    VECTOR unused; // never used, but the stack frame only has the original's size with it
    func_801A43EC_work *work;
    SVECTOR *other;
    VECTOR *delta;
    func_800C71D8_arg1 *points;
    s32 i;
    s32 count;
    s32 value;
    u16 command;

    work = func_800B3698(sizeof(func_801A43EC_work));
    other = &work->unk8;
    delta = &work->unk10;
    points = &work->unk20;
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        if (arg0->unkC == 0) {
            D_801B6294.unk2 = D_801B6304.unk2 = 0;
        }
        while (D_801B6294.unk2 == 0 || D_801B6304.unk2 == 0) {
            command = *arg0->unk14++;
            if (command & FUNC_801A43EC_FLAG_40) {
                D_801B6370 = &D_801B6294;
                D_801B6374 = &D_801B6304;
            } else {
                D_801B6370 = &D_801B6304;
                D_801B6374 = &D_801B6294;
            }
            D_801B6370->unk0 = command & ~(FUNC_801A43EC_FLAG_40 | FUNC_801A43EC_FLAG_80);
            switch (D_801B6370->unk0) {
            case 0:
                D_801B6370->unk2 = func_801A4270(&arg0->unk14);
                break;
            case 1:
                func_801A42A4(&arg0->unk14, &D_801B6370->unk10);
                break;
            case 2:
                D_801B6370->unk2 = func_801A4270(&arg0->unk14);
                func_801A42A4(&arg0->unk14, &work->unk0);
                D_801B6370->unk20.vx = (work->unk0.vx - D_801B6370->unk10.vx) / D_801B6370->unk2;
                D_801B6370->unk20.vy = (work->unk0.vy - D_801B6370->unk10.vy) / D_801B6370->unk2;
                D_801B6370->unk20.vz = (work->unk0.vz - D_801B6370->unk10.vz) / D_801B6370->unk2;
                break;
            case 3:
                D_801B6370->unk2 = func_801A4270(&arg0->unk14);
                D_801B6370->unk28 = *arg0->unk14++;
                D_801B6370->unk8 = ONE / D_801B6370->unk2;
                D_801B6370->unk4 = 0;
                D_801B6370->unk18.vx = D_801B6370->unk10.vx;
                D_801B6370->unk18.vy = D_801B6370->unk10.vy;
                D_801B6370->unk18.vz = D_801B6370->unk10.vz;
                func_801A42A4(&arg0->unk14, &work->unk0);
                D_801B6370->unk20.vx = work->unk0.vx - D_801B6370->unk10.vx;
                D_801B6370->unk20.vy = work->unk0.vy - D_801B6370->unk10.vy;
                D_801B6370->unk20.vz = work->unk0.vz - D_801B6370->unk10.vz;
                break;
            case 4:
                D_801B6370->unk2 = func_801A4270(&arg0->unk14);
                // The script word goes through i because the code doesn't match with another local.
                i = *arg0->unk14++;
                D_801B6370->unk28 = i & 0xFFF0;
                D_801B6370->unk2A = i & 0xF;
                D_801B6370->unk8 = ONE / D_801B6370->unk2;
                D_801B6370->unk4 = 0;
                D_801B6370->unk2C[0] = D_801B6370->unk10;
                for (i = 1; i <= D_801B6370->unk2A; i++) {
                    func_801A42A4(&arg0->unk14, &D_801B6370->unk2C[i]);
                }
                break;
            case 5:
                work->unk0.vx = D_801B6374->unk10.vx - D_801B6370->unk10.vx;
                work->unk0.vy = D_801B6374->unk10.vy - D_801B6370->unk10.vy;
                work->unk0.vz = D_801B6374->unk10.vz - D_801B6370->unk10.vz;
                value = work->unk0.vx * work->unk0.vx + work->unk0.vy * work->unk0.vy + work->unk0.vz * work->unk0.vz;
                D_801B6370->unk4 = SquareRoot0(value);
                D_801B6370->unk18 = D_801B6370->unk10;
                D_801B6370->unk2 = func_801A4270(&arg0->unk14);
                func_801A42A4(&arg0->unk14, &work->unk0);
                D_801B6370->unk20.vx = (work->unk0.vx - D_801B6370->unk10.vx) / D_801B6370->unk2;
                D_801B6370->unk20.vy = (work->unk0.vy - D_801B6370->unk10.vy) / D_801B6370->unk2;
                D_801B6370->unk20.vz = (work->unk0.vz - D_801B6370->unk10.vz) / D_801B6370->unk2;
                switch (D_801B6374->unk0) {
                case 2:
                    other->vx = D_801B6374->unk10.vx + D_801B6374->unk20.vx * D_801B6370->unk2;
                    other->vy = D_801B6374->unk10.vy + D_801B6374->unk20.vy * D_801B6370->unk2;
                    other->vz = D_801B6374->unk10.vz + D_801B6374->unk20.vz * D_801B6370->unk2;
                    break;
                case 3:
                    other->vx = D_801B6374->unk18.vx + D_801B6374->unk20.vx;
                    other->vy = D_801B6374->unk18.vy + D_801B6374->unk20.vy;
                    other->vz = D_801B6374->unk18.vz + D_801B6374->unk20.vz;
                    break;
                case 4:
                    *other = D_801B6370->unk2C[D_801B6370->unk2A];
                    break;
                default:
                    *other = D_801B6374->unk10;
                    break;
                }
                work->unk0.vx -= other->vx;
                work->unk0.vy -= other->vy;
                work->unk0.vz -= other->vz;
                value = work->unk0.vx * work->unk0.vx + work->unk0.vy * work->unk0.vy + work->unk0.vz * work->unk0.vz;
                D_801B6370->unk8 = (SquareRoot0(value) - D_801B6370->unk4) / D_801B6370->unk2;
                break;
            case 6:
                D_800FA500 = *arg0->unk14++;
                break;
            case 7:
                D_801B6370->unk2 = func_801A4270(&arg0->unk14);
                D_801B6370->unk4 = *arg0->unk14++ - D_800FA500;
                D_801B6370->unk28 = D_800FA500;
                D_801B6370->unk8 = D_801B6370->unk2;
                break;
            case 8:
                D_800F02A0 = *arg0->unk14++ * D_801B6378;
                break;
            case 9:
                D_801B6370->unk2 = func_801A4270(&arg0->unk14);
                D_801B6370->unk4 = *arg0->unk14++ * D_801B6378 - D_800F02A0;
                D_801B6370->unk28 = D_800F02A0;
                D_801B6370->unk8 = D_801B6370->unk2;
                break;
            case 10:
                D_801B6370->unk10 = (command & FUNC_801A43EC_FLAG_40) ? D_800E3D70 : D_800E3D78;
                TransposeMatrix(arg0->unk18, &m);
                D_801B6370->unk10.vx -= arg0->unk18->t[0];
                D_801B6370->unk10.vy -= arg0->unk18->t[1];
                D_801B6370->unk10.vz -= arg0->unk18->t[2];
                ApplyMatrixSV(&m, &D_801B6370->unk10, &D_801B6370->unk10);
                break;
            default:
                func_800B36B8(sizeof(func_801A43EC_work));
                return 2;
            }
        }
        D_801B6370 = &D_801B6294;
        D_801B6374 = &D_801B6304;
        for (i = 0; i < 2; i++) {
            switch (D_801B6370->unk0) {
            case 0:
            case 1:
                break;
            case 2:
                D_801B6370->unk10.vx += D_801B6370->unk20.vx;
                D_801B6370->unk10.vy += D_801B6370->unk20.vy;
                D_801B6370->unk10.vz += D_801B6370->unk20.vz;
                break;
            case 3:
                D_801B6370->unk4 += D_801B6370->unk8;
                value = func_801A42F4(D_801B6370->unk4, D_801B6370->unk28);
                D_801B6370->unk10.vx = D_801B6370->unk18.vx + (D_801B6370->unk20.vx * value >> 12);
                D_801B6370->unk10.vy = D_801B6370->unk18.vy + (D_801B6370->unk20.vy * value >> 12);
                D_801B6370->unk10.vz = D_801B6370->unk18.vz + (D_801B6370->unk20.vz * value >> 12);
                break;
            case 4:
                D_801B6370->unk4 += D_801B6370->unk8;
                value = func_801A42F4(D_801B6370->unk4, D_801B6370->unk28);
                count = D_801B6370->unk2A + 1;
                func_800C7134(count, D_801B6370->unk2C, points->unk0);
                func_800C71D8(count, points, &D_801B6370->unk10, value);
                break;
            case 5:
                D_801B6370->unk18.vx += D_801B6370->unk20.vx;
                D_801B6370->unk18.vy += D_801B6370->unk20.vy;
                D_801B6370->unk18.vz += D_801B6370->unk20.vz;
                D_801B6370->unk4 += D_801B6370->unk8;
                delta->vx = D_801B6374->unk10.vx - D_801B6370->unk18.vx;
                delta->vy = D_801B6374->unk10.vy - D_801B6370->unk18.vy;
                delta->vz = D_801B6374->unk10.vz - D_801B6370->unk18.vz;
                VectorNormalS(delta, &work->unk0);
                D_801B6370->unk10.vx = D_801B6374->unk10.vx - (work->unk0.vx * D_801B6370->unk4 >> 12);
                D_801B6370->unk10.vy = D_801B6374->unk10.vy - (work->unk0.vy * D_801B6370->unk4 >> 12);
                D_801B6370->unk10.vz = D_801B6374->unk10.vz - (work->unk0.vz * D_801B6370->unk4 >> 12);
                break;
            case 7:
                count = D_801B6370->unk4 * (D_801B6370->unk8 - D_801B6370->unk2 + 1) / D_801B6370->unk8;
                D_800FA500 = D_801B6370->unk28 + count;
                break;
            case 9:
                count = D_801B6370->unk4 * (D_801B6370->unk8 - D_801B6370->unk2 + 1) / D_801B6370->unk8;
                D_800F02A0 = D_801B6370->unk28 + count;
                break;
            }
            D_801B6370->unk2--;
            D_801B6370 = &D_801B6304;
            D_801B6374 = &D_801B6294;
        }
    }
    D_801B637C = D_800E3D70;
    D_801B6384 = D_800E3D78;
    ApplyMatrixSV(arg0->unk18, &D_801B6294.unk10, &work->unk0);
    work->unk0.vx += arg0->unk18->t[0];
    work->unk0.vy += arg0->unk18->t[1];
    work->unk0.vz += arg0->unk18->t[2];
    ApplyMatrixSV(arg0->unk18, &D_801B6304.unk10, other);
    other->vx += arg0->unk18->t[0];
    other->vy += arg0->unk18->t[1];
    other->vz += arg0->unk18->t[2];
    D_800E3D70 = work->unk0;
    D_800E3D78 = *other;
    func_800B36B8(sizeof(func_801A43EC_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        // Returning here as well keeps the instructions the same as the original's.
        return 0;
    }
    return 0;
}

void func_801A52CC(s16 *arg0, MATRIX *arg1, BattleEffectSlot *arg2) {
    func_801A43EC_arg0 *task;

    task = func_800B2A84(&D_801B45C4, func_801A43EC);
    task->unkC = 0;
    task->unkE = 0;
    task->unk14 = arg0;
    task->unk18 = arg1;
    task->unk1C = arg2;
    D_801B6378 = 1;
}

static void *func_801A533C(func_801A5B24_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectMeshTri *tri = (EffectMeshTri *)arg0->unk0.unk00;
    EffectMeshQuad *quad;
    SVECTOR *verts = (SVECTOR *)arg0->unk0.unk04;
    POLY_FT3 *ft3 = arg3;
    POLY_FT4 *ft4;
    u32 uv1;
    u32 code;
    s32 uv23;
    s32 i;

    for (i = 0; i < arg0->unk0.unk08; i++, tri++) {
        gte_ldv3(&verts[tri->idx0 & EFFECT_MESH_INDEX_MASK], &verts[tri->idx1 & EFFECT_MESH_INDEX_MASK], &verts[tri->idx2 & EFFECT_MESH_INDEX_MASK]);
        gte_rtpt();
        ft3->tag = EFFECT_PRIM_TAG(POLY_FT3);
        uv1 = *(u32 *)&tri->uv1;
        code = (uv1 & (EFFECT_MESH_TPAGE_ABE << 16)) | EFFECT_PRIM_CODE(0x24);
        *(u32 *)&ft3->r0 = arg0->unk0.unk1C.word | code;
        *(u32 *)&ft3->u0 = tri->uv0;
        *(u32 *)&ft3->u1 = uv1 & 0x1FFFFFF;
        gte_stflg(&arg0->unk50);
        if (arg0->unk50 & EFFECT_GTE_OUT_OF_RANGE) {
            continue;
        }
        gte_nclip();
        gte_stopz(&arg0->unk44);
        if (arg0->unk44 <= 0) {
            continue;
        }
        gte_stsxy3(&ft3->x0, &ft3->x1, &ft3->x2);
        gte_avsz3();
        // Read through the word at idx2: the match needs it, or gcc bases the record pointer on uv2.
        *(s32 *)&ft3->u2 = *(s32 *)&tri->idx2 >> 16;
        gte_stotz(&arg0->unk4C);
        addPrim(&arg1[arg0->unk4C >> arg2], ft3);
        ft3++;
    }
    quad = (EffectMeshQuad *)tri;
    ft4 = (POLY_FT4 *)ft3;
    for (i = 0; i < arg0->unk0.unk0A; i++, quad++) {
        gte_ldv3(&verts[quad->idx0 & EFFECT_MESH_INDEX_MASK], &verts[quad->idx1 & EFFECT_MESH_INDEX_MASK], &verts[quad->idx2 & EFFECT_MESH_INDEX_MASK]);
        gte_rtpt();
        ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
        uv1 = *(u32 *)&quad->uv1;
        code = (uv1 & (EFFECT_MESH_TPAGE_ABE << 16)) | EFFECT_PRIM_CODE(0x2C);
        *(u32 *)&ft4->r0 = arg0->unk0.unk1C.word | code;
        *(u32 *)&ft4->u0 = quad->uv0;
        *(u32 *)&ft4->u1 = uv1 & 0x1FFFFFF;
        gte_stflg(&arg0->unk50);
        if (arg0->unk50 & EFFECT_GTE_OUT_OF_RANGE) {
            continue;
        }
        gte_nclip();
        gte_stopz(&arg0->unk44);
        if (arg0->unk44 <= 0) {
            continue;
        }
        gte_stsxy3(&ft4->x0, &ft4->x1, &ft4->x2);
        gte_ldv0(&verts[quad->idx3 & EFFECT_MESH_INDEX_MASK]);
        gte_rtps();
        uv23 = *(s32 *)&quad->uv2;
        *(s32 *)&ft4->u2 = uv23;
        *(s32 *)&ft4->u3 = uv23 >> 16;
        gte_stsxy(&ft4->x3);
        gte_avsz4();
        gte_stotz(&arg0->unk4C);
        addPrim(&arg1[arg0->unk4C >> arg2], ft4);
        ft4++;
    }
    return ft4;
}

#ifdef NON_MATCHING
s32 func_801A56E0(EffectMesh *arg0, func_801A5B24_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4) {
    u32 *offsets;
    EffectJoint *joints;
    MATRIX *mtx;
    s32 count;
    s16 *stream;
    SVECTOR *out;
    s32 i;
    s32 j;
    s32 jointCount;
    s32 n;
    s32 dist;
    VECTOR mac;

    gte_func_801A0774(&arg1->unk74);
    joints = arg0->skeleton->joints;
    offsets = arg0->parts;
    count = *offsets++;
    for (i = 0; i < count; i++) {
        stream = (s16 *)((u8 *)arg0->parts + *offsets++);
        if (arg1->unk0.unk20 & (1 << i)) {
            jointCount = *stream++;
            // The buffer func_800BB1B4 fills with screen points holds rotated vertices here.
            out = (SVECTOR *)arg1->unk0.unk04;
            for (j = 0; j < jointCount; j++) {
                mtx = &joints[*stream++].mtx;
                gte_SetRotMatrix(mtx);
                gte_SetTransMatrix(mtx);
                n = *stream++;
                // Counting down is needed for the match.
                while (n > 0) {
                    gte_func_801A2144_ld(stream);
                    stream += 3;
                    gte_rt();
                    n--;
                    gte_func_801A2144_st(out);
                    gte_mvmva(1, 1, 3, 3, 0);
                    arg1->unk54.vx = out->vx - arg1->unk7C.vx;
                    arg1->unk54.vy = out->vy - arg1->unk7C.vy;
                    arg1->unk54.vz = out->vz - arg1->unk7C.vz;
                    dist = arg1->unk54.vx * arg1->unk54.vx + arg1->unk54.vy * arg1->unk54.vy +
                           arg1->unk54.vz * arg1->unk54.vz;
                    if (dist < arg1->unk40) {
                        if (dist < 640000) {
                            dist = 640000;
                        }
                        dist = (dist << 12) / arg1->unk40 * arg1->unk3C >> 9;
                        gte_stlvnl(&mac);
                        // Doesn't match: the original shifts and stores MAC1 inside an inline macro.
                        arg1->unk2C = mac.vx << 12;
                        arg1->unk38 = (arg1->unk30 - arg1->unk2C) / arg1->unk34 * dist;
                        arg1->unk38 = (arg1->unk38 >> 13) + (arg1->unk38 >> 15);
                        if (arg1->unk38 < 0) {
                            arg1->unk38 = -arg1->unk38;
                        }
                        out->vx -= arg1->unk38 * arg1->unk74.vx >> 12;
                        out->vy -= arg1->unk38 * arg1->unk74.vy >> 12;
                        out->vz -= arg1->unk38 * arg1->unk74.vz >> 12;
                    }
                    out++;
                }
            }
            // The address is rounded up as an integer; pointers are 32 bits wide here.
            stream = (s16 *)(((u32)stream + 3) & ~3);
            arg1->unk0.unk08 = *stream++;
            arg1->unk0.unk0A = *stream++;
            arg1->unk0.unk0C = *stream++;
            arg1->unk0.unk0E = *stream++;
            stream += 2;
            arg1->unk0.unk00 = stream;
            gte_SetRotMatrix(&D_800F02C8);
            gte_SetTransMatrix(&D_800F02C8);
            // The packet pointer is passed around as a word.
            arg4 = (s32)func_801A533C(arg1, arg2, arg3, (void *)arg4);
        }
    }
    return arg4;
}
#else
INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A56E0);
#endif

static void func_801A5B24(func_801A5B24_arg0 *arg0, BattleEffectSlot *arg1) {
    struct EffectAttachment *attach = &arg1->unk060;

    if (!(arg1->flags & BATTLE_SLOT_FLAG_UNK20)) {
        D_800FA5F0 = func_800BC060(arg1, D_800FA5E8->unk4064, 0x10, D_800FA5F0);
    }
    CompMatrix(&D_800F02C8, &arg1->mtx, &arg0->unk84);
    func_800BD1B4(attach, &arg1->mtx);
    arg0->unk0.unk18 = 320;
    arg0->unk0.unk14 = 0;
    arg0->unk0.unk16 = 0;
    arg0->unk0.unk1A = 216;
    // D_800F085C is a byte cursor reused here as this pointer type.
    arg0->unk0.unk04 = (func_800BB368_out *)D_800F085C;
    arg0->unk0.unk1C.word = arg1->unk028.word;
    arg0->unk0.unk20 = arg1->unk07C;
    arg0->unk0.unk28 = arg0->unk0.unk29 = arg0->unk0.unk2A = arg1->unk7;
    arg0->unk0.unk10 = D_800FA4FC;
    D_800FA5F0 = func_801A56E0(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800BC420(attach);
    if (arg1->unk078 != NULL && !(arg1->flags & BATTLE_SLOT_FLAG_UNK200)) {
        attach = arg1->unk078;
        arg0->unk0.unk20 = -1;
        func_800BD1B4(attach, &arg0->unk84);
        D_800FA5F0 = func_800BB1B4(attach->mesh, &arg0->unk0, D_800FA5E8->ot, 4, D_800FA5F0);
        func_800BC420(attach);
    }
}

#ifdef NON_MATCHING
s32 func_801A5CB8(GrieverMesh *arg0, u32 *arg1, s32 arg2, s32 arg3) {
    SVECTOR *verts;
    s32 free;
    EffectMeshTri *tri;
    EffectMeshQuad *quad;
    u16 *state;
    D_801B625C_Struct *shard;
    POLY_FT3 *ft3;
    POLY_FT4 *ft4;
    POLY_F3 *f3;
    POLY_F4 *f4;
    s32 face;
    s32 shattered;
    s32 speed;
    s32 index;
    s32 otz;
    s32 uv23;
    u32 uv1;
    u32 code;
    s32 i;
    s32 j;

    free = 1;
    state = arg0->faceState;
    ft3 = (POLY_FT3 *)arg3;
    tri = arg0->triangles;
    verts = arg0->vertices;
    for (i = 0; i < arg0->triangleCount; i++, tri++, state++) {
        face = *state;
        if (!(face & GRIEVER_FACE_FLAG_8000)) {
            if (face & GRIEVER_FACE_FLAG_4000) {
                arg0->faceVertices[0] = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
                arg0->faceVertices[1] = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
                arg0->faceVertices[2] = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
                if ((face & 0x3FFF) < arg0->unk44 && free) {
                    index = D_801B6260;
                    for (j = 0; j < D_801B625C_COUNT; j++, index++) {
                        if (index >= D_801B625C_COUNT) {
                            index = 0;
                        }
                        if (D_801B625C[index].unk0 == 0) {
                            break;
                        }
                    }
                    if (j < D_801B625C_COUNT) {
                        *state = index;
                        D_801B6260 = (u16)index;
                        shard = &D_801B625C[index];
                        shard->unk0 = 1;
                        shard->unk2 = rand() % 24 + 16;
                        shard->unk4[0] = arg0->faceVertices[0];
                        shard->unk4[1] = arg0->faceVertices[1];
                        shard->unk4[2] = arg0->faceVertices[2];
                        arg0->unk78 = arg0->faceVertices[1];
                        arg0->unk78.vy -= 4000;
                        arg0->unk80.vx = arg0->unk78.vx - arg0->faceVertices[0].vx;
                        arg0->unk80.vy = arg0->unk78.vy - arg0->faceVertices[0].vy;
                        arg0->unk80.vz = arg0->unk78.vz - arg0->faceVertices[0].vz;
                        VectorNormalSS(&arg0->unk80, &shard->unk24[0]);
                        arg0->unk80.vx = arg0->unk78.vx - arg0->faceVertices[1].vx;
                        arg0->unk80.vy = arg0->unk78.vy - arg0->faceVertices[1].vy;
                        arg0->unk80.vz = arg0->unk78.vz - arg0->faceVertices[1].vz;
                        VectorNormalSS(&arg0->unk80, &shard->unk24[1]);
                        arg0->unk80.vx = arg0->unk78.vx - arg0->faceVertices[2].vx;
                        arg0->unk80.vy = arg0->unk78.vy - arg0->faceVertices[2].vy;
                        arg0->unk80.vz = arg0->unk78.vz - arg0->faceVertices[2].vz;
                        VectorNormalSS(&arg0->unk80, &shard->unk24[2]);
                        index = D_801B6254;
                        for (j = 0; j < D_801B3574_COUNT; j++, index++) {
                            if (index >= D_801B3574_COUNT) {
                                index = 0;
                            }
                            if (D_801B3574[index].unk0 == 0) {
                                break;
                            }
                        }
                        if (j < D_801B3574_COUNT) {
                            D_801B6254 = index;
                            D_801B3574[index].unk0 = D_801B3574_UNK0_FLAG_1;
                            D_801B3574[index].unk4 = 0;
                            D_801B3574[index].unk6 = rand() % 2176 + 0x880;
                            D_801B3574[index].unk8 = arg0->faceVertices[0];
                            D_801B3574[index].unk10.vy = -(rand() % 65 + 25);
                        }
                    } else {
                        free = 0;
                    }
                }
                shattered = 0;
            } else {
                shard = &D_801B625C[face];
                arg0->faceVertices[0] = shard->unk4[0];
                arg0->faceVertices[1] = shard->unk4[1];
                arg0->faceVertices[2] = shard->unk4[2];
                shattered = 1;
                if (shard->unk0 < 48) {
                    speed = (shard->unk0 << 12) / 48;
                    arg0->unk38 = 0;
                    gte_ldrgb(&arg0->unk38);
                    gte_lddp(speed);
                    gte_dpcs();
                    gte_strgb(&arg0->unk38);
                } else {
                    arg0->unk38 = 0xFFFFFF;
                }
                if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                    if (++shard->unk0 >= 64) {
                        *state = GRIEVER_FACE_FLAG_8000;
                        shard->unk0 = 0;
                    }
                    speed = shard->unk2 * 3 >> 2;
                    shard->unk4[0].vx += speed * shard->unk24[0].vx >> 12;
                    shard->unk4[0].vy += speed * shard->unk24[0].vy >> 12;
                    shard->unk4[0].vz += speed * shard->unk24[0].vz >> 12;
                    speed = shard->unk2;
                    shard->unk4[1].vx += speed * shard->unk24[1].vx >> 12;
                    shard->unk4[1].vy += speed * shard->unk24[1].vy >> 12;
                    shard->unk4[1].vz += speed * shard->unk24[1].vz >> 12;
                    speed = shard->unk2 * 7 >> 4;
                    shard->unk4[2].vx += speed * shard->unk24[2].vx >> 12;
                    shard->unk4[2].vy += speed * shard->unk24[2].vy >> 12;
                    shard->unk4[2].vz += speed * shard->unk24[2].vz >> 12;
                    shard->unk2 += shard->unk2 >> 4;
                }
            }
            gte_ldv3(&arg0->faceVertices[0], &arg0->faceVertices[1], &arg0->faceVertices[2]);
            gte_rtpt();
            ft3->tag = EFFECT_PRIM_TAG(POLY_FT3);
            uv1 = *(u32 *)&tri->uv1;
            code = (uv1 & (EFFECT_MESH_TPAGE_ABE << 16)) | EFFECT_PRIM_CODE(0x24);
            *(u32 *)&ft3->r0 = arg0->unk1C | code;
            *(u32 *)&ft3->u0 = tri->uv0;
            *(u32 *)&ft3->u1 = uv1 & 0x1FFFFFF;
            gte_stflg(&arg0->unk54);
            if (!(arg0->unk54 & EFFECT_GTE_OUT_OF_RANGE)) {
                gte_nclip();
                gte_stopz(&arg0->unk48);
                if (arg0->unk48 > 0) {
                    gte_stsxy3(&ft3->x0, &ft3->x1, &ft3->x2);
                    gte_avsz3();
                    *(s32 *)&ft3->u2 = *(s32 *)&tri->idx2 >> 16;
                    gte_stotz(&arg0->unk50);
                    otz = arg0->unk50 >> arg2;
                    addPrim(&arg1[otz], ft3);
                    if (shattered) {
                        f3 = (POLY_F3 *)(ft3 + 1);
                        otz--;
                        f3->tag = EFFECT_PRIM_TAG(POLY_F3);
                        *(u32 *)&f3->r0 = arg0->unk38 | EFFECT_PRIM_CODE(0x22);
                        *(s32 *)&f3->x0 = *(s32 *)&ft3->x0;
                        *(s32 *)&f3->x1 = *(s32 *)&ft3->x1;
                        *(s32 *)&f3->x2 = *(s32 *)&ft3->x2;
                        if (otz < 0) {
                            otz = 0;
                        }
                        addPrim(&arg1[otz], f3);
                        ft3 = (POLY_FT3 *)(f3 + 1);
                    } else {
                        ft3++;
                    }
                }
            }
        }
    }
    quad = (EffectMeshQuad *)tri;
    ft4 = (POLY_FT4 *)ft3;
    for (i = 0; i < arg0->quadCount; i++, quad++, state++) {
        face = *state;
        if (!(face & GRIEVER_FACE_FLAG_8000)) {
            if (face & GRIEVER_FACE_FLAG_4000) {
                arg0->faceVertices[0] = verts[quad->idx0 & EFFECT_MESH_INDEX_MASK];
                arg0->faceVertices[1] = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
                arg0->faceVertices[2] = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
                arg0->faceVertices[3] = verts[quad->idx3 & EFFECT_MESH_INDEX_MASK];
                if ((face & 0x3FFF) < arg0->unk44 && free) {
                    index = D_801B6260;
                    for (j = 0; j < D_801B625C_COUNT; j++, index++) {
                        if (index >= D_801B625C_COUNT) {
                            index = 0;
                        }
                        if (D_801B625C[index].unk0 == 0) {
                            break;
                        }
                    }
                    if (j < D_801B625C_COUNT) {
                        *state = index;
                        D_801B6260 = (u16)index;
                        shard = &D_801B625C[index];
                        shard->unk0 = 1;
                        shard->unk2 = rand() % 24 + 16;
                        shard->unk4[0] = arg0->faceVertices[0];
                        shard->unk4[1] = arg0->faceVertices[1];
                        shard->unk4[2] = arg0->faceVertices[2];
                        shard->unk4[3] = arg0->faceVertices[3];
                        arg0->unk78 = arg0->faceVertices[1];
                        arg0->unk78.vy -= 4000;
                        arg0->unk80.vx = arg0->unk78.vx - arg0->faceVertices[0].vx;
                        arg0->unk80.vy = arg0->unk78.vy - arg0->faceVertices[0].vy;
                        arg0->unk80.vz = arg0->unk78.vz - arg0->faceVertices[0].vz;
                        VectorNormalSS(&arg0->unk80, &shard->unk24[0]);
                        arg0->unk80.vx = arg0->unk78.vx - arg0->faceVertices[1].vx;
                        arg0->unk80.vy = arg0->unk78.vy - arg0->faceVertices[1].vy;
                        arg0->unk80.vz = arg0->unk78.vz - arg0->faceVertices[1].vz;
                        VectorNormalSS(&arg0->unk80, &shard->unk24[1]);
                        arg0->unk80.vx = arg0->unk78.vx - arg0->faceVertices[2].vx;
                        arg0->unk80.vy = arg0->unk78.vy - arg0->faceVertices[2].vy;
                        arg0->unk80.vz = arg0->unk78.vz - arg0->faceVertices[2].vz;
                        VectorNormalSS(&arg0->unk80, &shard->unk24[2]);
                        arg0->unk80.vx = arg0->unk78.vx - arg0->faceVertices[3].vx;
                        arg0->unk80.vy = arg0->unk78.vy - arg0->faceVertices[3].vy;
                        arg0->unk80.vz = arg0->unk78.vz - arg0->faceVertices[3].vz;
                        VectorNormalSS(&arg0->unk80, &shard->unk24[3]);
                    } else {
                        free = 0;
                    }
                }
                shattered = 0;
            } else {
                shard = &D_801B625C[face];
                arg0->faceVertices[0] = shard->unk4[0];
                arg0->faceVertices[1] = shard->unk4[1];
                arg0->faceVertices[2] = shard->unk4[2];
                arg0->faceVertices[3] = shard->unk4[3];
                shattered = 1;
                if (shard->unk0 < 48) {
                    speed = (shard->unk0 << 12) / 48;
                    arg0->unk38 = 0;
                    gte_ldrgb(&arg0->unk38);
                    gte_lddp(speed);
                    gte_dpcs();
                    gte_strgb(&arg0->unk38);
                } else {
                    arg0->unk38 = 0xFFFFFF;
                }
                if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                    if (++shard->unk0 >= 64) {
                        *state = GRIEVER_FACE_FLAG_8000;
                        shard->unk0 = 0;
                    }
                    speed = shard->unk2 * 5 >> 3;
                    shard->unk4[0].vx += speed * shard->unk24[0].vx >> 12;
                    shard->unk4[0].vy += speed * shard->unk24[0].vy >> 12;
                    shard->unk4[0].vz += speed * shard->unk24[0].vz >> 12;
                    speed = shard->unk2;
                    shard->unk4[1].vx += speed * shard->unk24[1].vx >> 12;
                    shard->unk4[1].vy += speed * shard->unk24[1].vy >> 12;
                    shard->unk4[1].vz += speed * shard->unk24[1].vz >> 12;
                    speed = shard->unk2 * 3 >> 2;
                    shard->unk4[2].vx += speed * shard->unk24[2].vx >> 12;
                    shard->unk4[2].vy += speed * shard->unk24[2].vy >> 12;
                    shard->unk4[2].vz += speed * shard->unk24[2].vz >> 12;
                    speed = shard->unk2 * 7 >> 4;
                    shard->unk4[3].vx += speed * shard->unk24[3].vx >> 12;
                    shard->unk4[3].vy += speed * shard->unk24[3].vy >> 12;
                    shard->unk4[3].vz += speed * shard->unk24[3].vz >> 12;
                    shard->unk2 += shard->unk2 >> 4;
                }
            }
            gte_ldv3(&arg0->faceVertices[0], &arg0->faceVertices[1], &arg0->faceVertices[2]);
            gte_rtpt();
            ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
            uv1 = *(u32 *)&quad->uv1;
            code = (uv1 & (EFFECT_MESH_TPAGE_ABE << 16)) | EFFECT_PRIM_CODE(0x2C);
            *(u32 *)&ft4->r0 = arg0->unk1C | code;
            *(u32 *)&ft4->u0 = quad->uv0;
            *(u32 *)&ft4->u1 = uv1 & 0x1FFFFFF;
            gte_stflg(&arg0->unk54);
            if (!(arg0->unk54 & EFFECT_GTE_OUT_OF_RANGE)) {
                gte_nclip();
                gte_stopz(&arg0->unk48);
                if (arg0->unk48 > 0) {
                    gte_stsxy3(&ft4->x0, &ft4->x1, &ft4->x2);
                    gte_ldv0(&arg0->faceVertices[3]);
                    gte_rtps();
                    uv23 = *(s32 *)&quad->uv2;
                    *(s32 *)&ft4->u2 = uv23;
                    *(s32 *)&ft4->u3 = uv23 >> 16;
                    gte_stsxy(&ft4->x3);
                    gte_avsz4();
                    gte_stotz(&arg0->unk50);
                    otz = arg0->unk50 >> arg2;
                    addPrim(&arg1[otz], ft4);
                    if (shattered) {
                        f4 = (POLY_F4 *)(ft4 + 1);
                        otz--;
                        f4->tag = EFFECT_PRIM_TAG(POLY_F4);
                        *(u32 *)&f4->r0 = arg0->unk38 | EFFECT_PRIM_CODE(0x2A);
                        *(s32 *)&f4->x0 = *(s32 *)&ft4->x0;
                        *(s32 *)&f4->x1 = *(s32 *)&ft4->x1;
                        *(s32 *)&f4->x2 = *(s32 *)&ft4->x2;
                        *(s32 *)&f4->x3 = *(s32 *)&ft4->x3;
                        if (otz < 0) {
                            otz = 0;
                        }
                        addPrim(&arg1[otz], f4);
                        ft4 = (POLY_FT4 *)(f4 + 1);
                    } else {
                        ft4++;
                    }
                }
            }
        }
    }
    arg0->faceState = state;
    return (s32)ft4;
}
#else
INCLUDE_ASM("asm/ovl/effect_066/nonmatchings/effect_066", func_801A5CB8);
#endif

/** @brief Initializes the height-based order in which mesh faces detach. */
static void func_801A6EAC(GrieverMesh *mesh) {
    u16 *faceState = mesh->faceState;
    EffectMeshTri *triangles = mesh->triangles;
    SVECTOR *vertices = mesh->vertices;
    EffectMeshQuad *quads;
    s32 i;

    for (i = 0; i < mesh->triangleCount; i++, triangles++) {
        mesh->faceVertices[1] = vertices[triangles->idx1 & EFFECT_MESH_INDEX_MASK];
        *faceState++ |= GRIEVER_DETACH_ORDER_RANGE -
            mesh->faceVertices[1].vy * GRIEVER_DETACH_ORDER_RANGE / GRIEVER_DETACH_HEIGHT;
    }

    /* The quad records immediately follow the triangle records in the mesh stream. */
    quads = (EffectMeshQuad *)triangles;
    for (i = 0; i < mesh->quadCount; i++, quads++) {
        mesh->faceVertices[1] = vertices[quads->idx1 & EFFECT_MESH_INDEX_MASK];
        *faceState++ |= GRIEVER_DETACH_ORDER_RANGE -
            mesh->faceVertices[1].vy * GRIEVER_DETACH_ORDER_RANGE / GRIEVER_DETACH_HEIGHT;
    }
    mesh->faceState = faceState;
}

static s32 func_801A7008(EffectMesh *arg0, GrieverMesh *arg1, u32 *arg2, s32 arg3, s32 arg4) {
    EffectJoint *joints;
    MATRIX *mtx;
    SVECTOR *out;
    u32 *offsets;
    s16 *cursor;
    s32 partCount;
    s32 jointCount;
    s32 i;
    s32 j;
    s32 k;

    offsets = arg0->parts;
    joints = arg0->skeleton->joints;
    partCount = *offsets++;
    for (i = 0; i < partCount; i++) {
        cursor = (s16 *)((u8 *)arg0->parts + *offsets++);
        if (arg1->unk20 & (1 << i)) {
            jointCount = *cursor++;
            out = arg1->vertices;
            for (j = 0; j < jointCount; j++) {
                mtx = &joints[*cursor++].mtx;
                gte_SetRotMatrix(mtx);
                gte_SetTransMatrix(mtx);
                // Counts down, which the match needs.
                k = *cursor++;
                while (k > 0) {
                    gte_func_801A2144_ld(cursor);
                    cursor += 3;
                    gte_rt();
                    k--;
                    gte_func_801A2144_st(out);
                    out++;
                }
            }
            // The address is rounded up as an integer; pointers are 32 bits wide here.
            cursor = (s16 *)(((u32)cursor + 3) & ~3);
            arg1->triangleCount = *cursor++;
            arg1->quadCount = *cursor++;
            arg1->unkC = *cursor++;
            arg1->unkE = *cursor;
            cursor += 3;
            arg1->triangles = (EffectMeshTri *)cursor;
            gte_SetFarColor(255, 255, 255);
            gte_SetRotMatrix(&D_800F02C8);
            gte_SetTransMatrix(&D_800F02C8);
            if (arg1->unk44 != 0) {
                arg4 = func_801A5CB8(arg1, arg2, arg3, arg4);
            } else {
                func_801A6EAC(arg1);
            }
        }
    }
    return arg4;
}

static void func_801A729C(GrieverMesh *arg0, BattleEffectSlot *arg1) {
    struct EffectAttachment *attach = &arg1->unk060;

    func_800BD1B4(attach, &arg1->mtx);
    arg0->vertices = (SVECTOR *)D_800F085C;
    arg0->unk18 = 320;
    arg0->unk14 = 0;
    arg0->unk16 = 0;
    arg0->unk1A = 216;
    arg0->unk1C = arg1->unk028.word;
    arg0->unk20 = arg1->unk07C;
    arg0->unk28 = arg0->unk29 = arg0->unk2A = arg1->unk7;
    arg0->unk10 = D_800FA4FC;
    D_800FA5F0 = func_801A7008(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800BC420(attach);
}

static void func_801A7370(s32 (*arg0)(D_801B45C4_Node *)) {
    D_801B45C4_Node *task;

    task = func_800B2A84(&D_801B45C4, arg0);
    task->unkC = 0;
    task->unkE = 0;
}

static void func_801A739C(MATRIX *arg0) {
    // The first eight elements are cleared as four packed words.
    *(s32 *)&arg0->m[0][0] = *(s32 *)&arg0->m[0][2] = *(s32 *)&arg0->m[1][1] = *(s32 *)&arg0->m[2][0] = 0;
    arg0->m[0][0] = arg0->m[1][1] = arg0->m[2][2] = ONE;
}

static s32 func_801A73C0(D_801B45C4_Node *arg0) {
    s32 frame = arg0->unkC;
    s32 length = arg0->unk10.vx;
    s32 peak = arg0->unk1C;
    s32 level;

    if (frame < length) {
        level = peak / length * frame;
    } else {
        frame -= length;
        length = arg0->unk10.vy;
        if (frame < length) {
            level = peak;
        } else {
            frame -= length;
            length = arg0->unk10.vz;
            if (frame < length) {
                level = peak - peak / length * frame;
            } else {
                level = -1;
            }
        }
    }
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        if (level < 0) {
            return 2;
        }
        func_800C6B38(level, level, level);
    }
    return 0;
}

static void func_801A74F8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    D_801B45C4_Node *task = func_800B2A84(&D_801B45C4, func_801A73C0);

    task->unkC = 0;
    task->unk10.vx = arg0;
    task->unk10.vy = arg1;
    task->unk10.vz = arg2;
    task->unk1C = arg3;
}

static s32 func_801A7568(D_801B45C4_Node *arg0) {
    MATRIX unused; // never used, but the match needs its room on the stack
    MATRIX mtx;
    VECTOR from;
    VECTOR dir;
    VECTOR axis;
    SVECTOR start;
    SVECTOR pos;
    func_801A5B24_arg0 *work;

    D_800EF2D0[D_801B377C].flags |= BATTLE_SLOT_FLAG_UNK04;
    start = D_801B4624;
    pos = D_801B462C;
    from.vx = 0;
    from.vy = 0;
    from.vz = -ONE;
    dir.vx = start.vx - pos.vx;
    dir.vy = 0;
    dir.vz = start.vz - pos.vz;
    VectorNormal(&dir, &dir);
    func_800C6F88(func_800C6EAC(&from, &dir, &axis), &mtx, &axis);
    axis.vx = start.vx - pos.vx;
    axis.vy = start.vy - pos.vy;
    axis.vz = start.vz - pos.vz;
    VectorNormal(&axis, &axis);
    from.vx = axis.vx;
    from.vy = axis.vy;
    from.vz = axis.vz;
    work = func_800B3698(sizeof(func_801A5B24_arg0));
    work->unk40 = 12250000;
    work->unk7C = D_801B462C;
    work->unk74.vx = from.vx;
    work->unk74.vy = from.vy;
    work->unk74.vz = from.vz;
    work->unk74.pad = -((pos.vx * from.vx + pos.vy * from.vy + pos.vz * from.vz) >> 12);
    work->unk30 = pos.vx * work->unk74.vx + pos.vy * work->unk74.vy + pos.vz * work->unk74.vz;
    work->unk34 = -(work->unk74.vy << 12) >> 12;
    if (work->unk34 == 0) {
        work->unk34 = 1;
    }
    work->unk3C = arg0->unkC * 77;
    if (arg0->unkC < 53) {
        func_801A5B24(work, &D_800EF2D0[D_801B377C]);
    }
    func_800B36B8(sizeof(func_801A5B24_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC < 54) {
        return 0;
    }
    D_800EF2D0[D_801B377C].flags &= ~BATTLE_SLOT_FLAG_UNK04;
    return 2;
}

static void func_801A78D4(void) {
    D_801B45C4_Node *task = func_800B2A84(&D_801B45C4, func_801A7568);

    task->unkC = 0;
    func_800B3960(&D_800EF2D0[D_801B377C], 36, 0x800, &D_801B462C);
    D_801B4624.vx = D_801B462C.vx;
    D_801B4624.vy = 0;
    D_801B4624.vz = D_801B462C.vz + 2500;
}

static s32 func_801A7974(D_801B45C4_Node *arg0) {
    DR_MOVE *move;
    DR_TPAGE *prim;
    func_801A7974_sprite *sprite;
    s32 i;
    s32 j;

    move = (DR_MOVE *)D_800FA5F0;
    SetDrawMove(move, &D_800FA5C0[D_800E3F78].disp, 576, 256);
    AddPrim(D_800FA5E8->ot, move);
    move++;
    D_800FA5F0 = (s32)move;
    if (arg0->unkC > 0) {
        prim = (DR_TPAGE *)move;
        prim->tag = 0x01000000;
        prim->code[0] = _get_mode(0, 1, 0x20);
        addPrim(D_800FA5E8->ot, prim);
        sprite = (func_801A7974_sprite *)(prim + 1);
        for (i = 0; i < 10; i++) {
            for (j = 0; j < 7; j++) {
                sprite->tag = 0x04000000;
                sprite->code = 0x66808080;
                sprite->x0 = i * 32;
                sprite->y0 = j * 32;
                if (i & 1) {
                    sprite->u0 = 32;
                } else {
                    sprite->u0 = 0;
                }
                sprite->v0 = j * 32;
                sprite->w = sprite->h = 32;
                addPrim(D_800FA5E8->ot, sprite);
                sprite++;
            }
            j = i / 2 + 0x119;
            prim = (DR_TPAGE *)sprite;
            prim->tag = 0x01000000;
            prim->code[0] = _get_mode(0, 1, j);
            addPrim(D_800FA5E8->ot, prim);
            sprite = (func_801A7974_sprite *)(prim + 1);
        }
        D_800FA5F0 = (s32)sprite;
    }
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        return (arg0->unkC >= arg0->unkE) * 2;
    }
    return 0;
}

s32 func_801A7BC8(D_801B45C4_Node *arg0) {
    DR_TPAGE *prim;
    func_801A7974_sprite *sprite;
    s32 i;
    s32 j;
    s32 base;
    DISPENV *disp;

    if (arg0->unkC > 0) {
        prim = (DR_TPAGE *)D_800FA5F0;
        prim->tag = 0x01000000;
        prim->code[0] = _get_mode(0, 1, 0x20);
        addPrim(D_800FA5E8->ot, prim);
        sprite = (func_801A7974_sprite *)(prim + 1);
        disp = &D_800FA5C0[D_800E3F78 ^ 1];
        base = GetTPage(2, 0, disp->disp.x, disp->disp.y);
        for (i = 0; i < 10; i++) {
            for (j = 0; j < 7; j++) {
                sprite->tag = 0x04000000;
                sprite->code = 0x66808080;
                sprite->x0 = i * 32;
                sprite->y0 = j * 32;
                if (i & 1) {
                    sprite->u0 = 32;
                } else {
                    sprite->u0 = 0;
                }
                sprite->v0 = j * 32;
                sprite->w = sprite->h = 32;
                addPrim(D_800FA5E8->ot, sprite);
                sprite++;
            }
            j = base + i / 2;
            prim = (DR_TPAGE *)sprite;
            prim->tag = 0x01000000;
            prim->code[0] = _get_mode(0, 1, j);
            addPrim(D_800FA5E8->ot, prim);
            sprite = (func_801A7974_sprite *)(prim + 1);
        }
        D_800FA5F0 = (s32)sprite;
    }
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        return (arg0->unkC >= arg0->unkE) * 2;
    }
    return 0;
}

void func_801A7E04(s32 arg0, s16 arg1) {
    D_801B45C4_Node *task;

    if (arg0 != 0) {
        task = func_800B2A84(&D_801B45C4, func_801A7BC8);
    } else {
        task = func_800B2A84(&D_801B45C4, func_801A7974);
    }
    task->unkC = 0;
    task->unkE = arg1;
}

s32 func_801A7E60(D_801B45C4_Node *arg0) {
    func_801A7E60_work *work;
    func_801A402C_arg0 *prim;
    D_801B4634_Struct *pool = D_801B4634;
    s32 active;
    s32 index;
    s32 i;
    void *head;

    work = func_800B3698(sizeof(func_801A7E60_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 71 && arg0->unkC % 3 == 0) {
        for (i = 0; i < D_801B4634_COUNT; i++) {
            if (pool[i].unk0 == 0) {
                break;
            }
        }
        if (i < D_801B4634_COUNT) {
            pool[i].unk0 = D_801B4634_UNK0_FLAG_1;
            pool[i].unk4 = 0;
            index = rand() % 29;
            func_800B3960(&D_800EF2D0[D_801B377C], D_801B34FC[index], rand() % 4096, &work->unk8);
            work->unk50.vx = work->unk8.vx + (rand() % 600 - 300) - D_801B45DC.vx;
            work->unk50.vy = work->unk8.vy + (rand() % 600 - 300) - D_801B45DC.vy;
            work->unk50.vz = work->unk8.vz + (rand() % 600 - 300) - D_801B45DC.vz;
            VectorNormal(&work->unk50, &work->unk50);
            pool[i].unk8 = work->unk8;
            pool[i].unk10.vx = work->unk50.vx;
            pool[i].unk10.vy = work->unk50.vy;
            pool[i].unk10.vz = work->unk50.vz;
            pool[i].unk8.pad = rand() % 4608 + 0x2800;
            pool[i].unk10.pad = rand() % 8192 + 0x1800;
        }
    }
    prim = func_800B3698(sizeof(func_801A402C_arg0));
    active = 0;
    prim->unk0 = D_801B176C;
    *(s32 *)&prim->unk8 = 0; // cleared as one word
    work->unk10 = D_800F02C8;
    work->unk70.vx = 0;
    work->unk70.vy = -0x1000;
    work->unk70.vz = 0;
    for (i = 0; i < D_801B4634_COUNT; i++) {
        if (pool[i].unk0 == D_801B4634_UNK0_FLAG_1) {
            work->unk50.vx = pool[i].unk10.vx;
            work->unk50.vy = pool[i].unk10.vy;
            work->unk50.vz = pool[i].unk10.vz;
            func_800C6F88(func_800C6EAC(&work->unk70, &work->unk50, &work->unk60), &work->unk30, &work->unk60);
            work->unk30.t[0] = pool[i].unk8.vx;
            work->unk30.t[1] = pool[i].unk8.vy;
            work->unk30.t[2] = pool[i].unk8.vz;
            work->unk50.vx = work->unk50.vz = pool[i].unk8.pad;
            work->unk50.vy = pool[i].unk10.pad;
            ScaleMatrix(&work->unk30, &work->unk50);
            CompMatrix(&work->unk10, &work->unk30, &work->unk30);
            SetRotMatrix(&work->unk30);
            SetTransMatrix(&work->unk30);
            prim->unk1C = EFFECT_EMIT_SEMITRANS | EFFECT_EMIT_G_SEMITRANS | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
            if (pool[i].unk4 < 6) {
                prim->unkC = ONE - pool[i].unk4 * 682;
                prim->unk1C |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
            } else if (pool[i].unk4 >= 18) {
                prim->unkC = (pool[i].unk4 - 18) * 682;
                prim->unk1C |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
            }
            prim->unk20 = D_801B3578[pool[i].unk4 % 18];
            head = D_801B45D8;
            D_801B45D8 = func_801A402C(prim, D_800FA5E8->ot, 2, head);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if (pool[i].unk4 >= 24) {
                    pool[i].unk0 = 0;
                } else {
                    pool[i].unk4++;
                    active++;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_801A402C_arg0));
    func_800B36B8(sizeof(func_801A7E60_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (active == 0) * 2;
}

static s32 func_801A8480(D_801B45C4_Node *arg0) {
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
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    func_800C96E4(&arg0->unk10, arg0->unk1C, -D_801B45DC.pad);
    SetRotMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801AD0F4;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 2) {
        prim->depth = (arg0->unkC - 2) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801B45D8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801B45D8);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 4;
    return (++arg0->unkC > 9) * 2;
}

static s32 func_801A85F8(D_801B45C4_Node *arg0) {
    func_801A85F8_work *work;
    BattleSpritePrim *prim;
    s32 active;
    s32 id;
    s32 i; // also holds the distance to move a sprite along its view direction, which the match needs
    s32 j;
    D_801B4634_Struct *pool = D_801B4634;

    work = func_800B3698(sizeof(func_801A85F8_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 5) {
        work->unk0 = arg0->unk10;
        for (i = 0; i < 1; i++) {
            for (j = 0; j < D_801B4634_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801B4634_COUNT) {
                break;
            }
            pool[j].unk0 = arg0->unkE;
            pool[j].unk4 = 0;
            pool[j].unk6 = arg0->unkC != 0 ? rand() % 3072 + 0x600 : 0x1200;
            pool[j].unk8.vx = work->unk0.vx + (rand() % 800 - 400);
            pool[j].unk8.vy = work->unk0.vy + (rand() % 800 - 400);
            pool[j].unk8.vz = work->unk0.vz + (rand() % 800 - 400);
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801ACA88;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    active = 0;
    work->unk8 = D_800F02C8;
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    i = -D_801B45DC.pad;
    id = arg0->unkE;
    for (j = 0; j < D_801B4634_COUNT; j++) {
        if (pool[j].unk0 == id) {
            gte_ldv0(&pool[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(pool[j].unk6);
            prim->frame = pool[j].unk4;
            gte_stlvnl(&work->unk38);
            VectorNormal(&work->unk38, &work->unk28);
            work->unk38.vx += work->unk28.vx * i >> 12;
            work->unk38.vy += work->unk28.vy * i >> 12;
            work->unk38.vz += work->unk28.vz * i >> 12;
            gte_SetTransVector(&work->unk38);
            // The packet pointer is kept as the integer func_800CBC68 takes and returns.
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)prim->nextOffset < 0) {
                    pool[j].unk0 = 0;
                } else {
                    pool[j].unk4++;
                    active++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801A85F8_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (active == 0) * 2;
}

static s32 func_801A8AA4(D_801B45C4_Node *arg0) {
    func_801A85F8_work *work;
    BattleSpritePrim *prim;
    s32 active;
    s32 id; // also holds the speed of a new sprite, which the match needs
    s32 i; // also holds the distance to move a sprite along its view direction, which the match needs
    s32 j;
    D_801B4634_Struct *pool = D_801B4F94;

    work = func_800B3698(sizeof(func_801A85F8_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 2) {
        work->unk0 = arg0->unk10;
        for (i = 0; i < 5; i++) {
            for (j = 0; j < D_801B4F94_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801B4F94_COUNT) {
                break;
            }
            pool[j].unk0 = arg0->unkE;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 1024 + 0x300;
            pool[j].unk8.vx = work->unk0.vx + (rand() % 1000 - 500);
            pool[j].unk8.vy = work->unk0.vy + (rand() % 1000 - 500);
            pool[j].unk8.vz = work->unk0.vz + (rand() % 1000 - 500);
            work->unk28.vx = pool[j].unk8.vx - D_801B45DC.vx;
            work->unk28.vy = pool[j].unk8.vy - D_801B45DC.vy;
            work->unk28.vz = pool[j].unk8.vz - D_801B45DC.vz;
            VectorNormal(&work->unk28, &work->unk28);
            id = rand() % 300 + 150;
            pool[j].unk10.vx = id * work->unk28.vx >> 12;
            pool[j].unk10.vy = id * work->unk28.vy >> 12;
            pool[j].unk10.vz = id * work->unk28.vz >> 12;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801ACFB0;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    active = 0;
    work->unk8 = D_800F02C8;
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    i = -D_801B45DC.pad;
    id = arg0->unkE;
    for (j = 0; j < D_801B4F94_COUNT; j++) {
        if (pool[j].unk0 == id) {
            gte_ldv0(&pool[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(pool[j].unk6);
            prim->frame = pool[j].unk4;
            gte_stlvnl(&work->unk38);
            VectorNormal(&work->unk38, &work->unk28);
            work->unk38.vx += work->unk28.vx * i >> 12;
            work->unk38.vy += work->unk28.vy * i >> 12;
            work->unk38.vz += work->unk28.vz * i >> 12;
            gte_SetTransVector(&work->unk38);
            // The packet pointer is kept as the integer func_800CBC68 takes and returns.
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)prim->nextOffset < 0) {
                    pool[j].unk0 = 0;
                } else {
                    active++;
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
    func_800B36B8(sizeof(func_801A85F8_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (active == 0) * 2;
}

static s32 func_801A905C(D_801B45C4_Node *arg0) {
    func_801A85F8_work *work;
    BattleSpritePrim *prim;
    s32 active;
    s32 id; // also holds the speed of a new sprite, which the match needs
    s32 i; // also holds the distance to move a sprite along its view direction, which the match needs
    s32 j;
    D_801B4634_Struct *pool = D_801B4F94;

    work = func_800B3698(sizeof(func_801A85F8_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 9) {
        work->unk0 = arg0->unk10;
        for (i = 0; i < 1; i++) {
            for (j = 0; j < D_801B4F94_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801B4F94_COUNT) {
                break;
            }
            pool[j].unk0 = arg0->unkE;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 2176 + 0x600;
            pool[j].unk8 = work->unk0;
            work->unk28.vx = pool[j].unk8.vx - D_801B45DC.vx;
            work->unk28.vy = pool[j].unk8.vy - D_801B45DC.vy;
            work->unk28.vz = pool[j].unk8.vz - D_801B45DC.vz;
            VectorNormal(&work->unk28, &work->unk28);
            id = rand() % 250 + 130;
            pool[j].unk10.vx = id * work->unk28.vx >> 12;
            pool[j].unk10.vy = id * work->unk28.vy >> 12;
            pool[j].unk10.vz = id * work->unk28.vz >> 12;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801AC8DC;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    active = 0;
    work->unk8 = D_800F02C8;
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    i = -D_801B45DC.pad;
    id = arg0->unkE;
    for (j = 0; j < D_801B4F94_COUNT; j++) {
        if (pool[j].unk0 == id) {
            gte_ldv0(&pool[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(pool[j].unk6);
            prim->frame = pool[j].unk4;
            gte_stlvnl(&work->unk38);
            VectorNormal(&work->unk38, &work->unk28);
            work->unk38.vx += work->unk28.vx * i >> 12;
            work->unk38.vy += work->unk28.vy * i >> 12;
            work->unk38.vz += work->unk28.vz * i >> 12;
            gte_SetTransVector(&work->unk38);
            // The packet pointer is kept as the integer func_800CBC68 takes and returns.
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)prim->nextOffset < 0) {
                    pool[j].unk0 = 0;
                } else {
                    active++;
                    pool[j].unk4++;
                    pool[j].unk6 += pool[j].unk6 >> 5;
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
    func_800B36B8(sizeof(func_801A85F8_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (active == 0) * 2;
}

static s32 func_801A9574(D_801B45C4_Node *arg0) {
    SVECTOR pos;
    D_801B45C4_Node *task;
    s32 index;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (++arg0->unkC < 105) {
        if (arg0->unkC % 3 == 1) {
            index = rand() % 29;
            func_800B3960(&D_800EF2D0[D_801B377C], D_801B34FC[index], rand() % 4096, &pos);
            task = func_800B2A84(&D_801B45C4, func_801A8480);
            task->unkC = 0;
            task->unk10 = pos;
            task->unk18 = rand() % 512 + 128;
            task->unk1C = task->unk1E = (rand() % 5632 + 0xC00) / 3;
            task = func_800B2A84(&D_801B45C4, func_801A85F8);
            task->unkC = 0;
            task->unkE = arg0->unkC + 100;
            task->unk10 = pos;
            task = func_800B2A84(&D_801B45C4, func_801A8AA4);
            task->unkC = 0;
            task->unkE = arg0->unkC + 200;
            task->unk10 = pos;
            task = func_800B2A84(&D_801B45C4, func_801A905C);
            task->unkC = 0;
            task->unkE = arg0->unkC + 300;
            task->unk10 = pos;
            arg0->unkE++;
            if (arg0->unkE % 6 == 3) {
                if (rand() % 100 < 60) {
                    func_800C6D3C(0, 2, 6, 255);
                }
            }
        }
        return 0;
    }
    return 2;
}

static s32 func_801A9904(D_801B45C4_Node *arg0) {
    GrieverMesh *work;

    if (arg0->unkC < 160) {
        work = func_800B3698(sizeof(GrieverMesh));
        work->faceState = D_801B6258;
        work->unk44 = arg0->unkC;
        if (work->unk44 != 0) {
            D_800EF2D0[D_801B377C].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
        func_801A729C(work, &D_800EF2D0[D_801B377C]);
        func_800B36B8(sizeof(GrieverMesh));
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    return (++arg0->unkC > 160) * 2;
}

static void func_801A9A08(void) {
    D_801B45C4_Node *task = func_800B2A84(&D_801B45C4, func_801A9904);
    s32 i;

    task->unkC = 0;
    D_801B6260 = 0;
    D_801B6258 = ((D_801B638C_data *)D_801B45D4)->unk28000;
    D_801B625C = ((D_801B638C_data *)D_801B45D4)->unk29184;
    for (i = 0; i < D_801B6258_COUNT; i++) {
        D_801B6258[i] = GRIEVER_FACE_FLAG_4000;
    }
    for (i = 0; i < D_801B625C_COUNT; i++) {
        D_801B625C[i].unk0 = 0;
    }
}

s32 func_801A9AB4(D_801B45C4_Node *arg0) {
    func_801A9AB4_work *work;
    func_801A1B3C_arg0 *prim;
    D_801B4634_Struct *pool = D_801B4634;
    s32 i;

    work = func_800B3698(sizeof(func_801A9AB4_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 121) {
        if (arg0->unkC % 16 == 0) {
            for (i = 0; i < D_801B4634_COUNT; i++) {
                if (pool[i].unk0 == 0) {
                    break;
                }
            }
            if (i < D_801B4634_COUNT) {
                pool[i].unk0 = D_801B4634_UNK0_FLAG_2;
                pool[i].unk4 = 0;
                pool[i].unk6 = rand() % 5120 + 0x600;
                pool[i].unk8.vx = D_801B45DC.vx + (rand() % 6000 - 3000);
                pool[i].unk8.vy = 0;
                pool[i].unk8.vz = D_801B45DC.vz + (rand() % 6000 - 3000);
                pool[i].unk8.pad = rand() % 4096;
                pool[i].unk10.vx = 0;
                pool[i].unk10.vy = pool[i].unk10.pad = rand() % 16 + 4;
            }
        }
    }
    prim = func_800B3698(sizeof(func_801A1B3C_arg0));
    prim->unk0 = D_801B1E44;
    prim->unk8.word = 0;
    prim->unk18.x = 0;
    prim->unk18.y = 128;
    prim->unk18.w = 64;
    prim->unk18.h = 128;
    prim->unk10 = 0;
    work->unk8 = D_800F02C8;
    work->unk48.vy = 0x3000;
    work->unk0.vx = work->unk0.vz = 0;
    for (i = 0; i < D_801B4634_COUNT; i++) {
        if (pool[i].unk0 & D_801B4634_UNK0_FLAG_2) {
            work->unk0.vy = pool[i].unk8.pad;
            RotMatrixYXZ(&work->unk0, &work->unk28);
            work->unk28.t[0] = pool[i].unk8.vx;
            work->unk28.t[1] = pool[i].unk8.vy;
            work->unk28.t[2] = pool[i].unk8.vz;
            work->unk48.vx = work->unk48.vz = pool[i].unk6;
            ScaleMatrix(&work->unk28, &work->unk48);
            CompMatrix(&work->unk8, &work->unk28, &work->unk28);
            SetRotMatrix(&work->unk28);
            SetTransMatrix(&work->unk28);
            prim->unk20 = EFFECT_EMIT_SEMITRANS | EFFECT_EMIT_G_SEMITRANS | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
            if (pool[i].unk4 < 16) {
                prim->unkC = ONE - (pool[i].unk4 << 8);
                prim->unk20 |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
            }
            prim->unk14 = pool[i].unk10.vy;
            prim->unk24 = D_801B35C0[pool[i].unk10.vx];
            // The packet pointer is kept as the integer func_800CBC68 takes and returns.
            D_800FA5F0 = (s32)func_801A1B3C(prim, D_800FA5E8->ot, 2, (func_801A1B3C_prim *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if (++pool[i].unk10.vx >= 12) {
                    pool[i].unk10.vx = 0;
                }
                pool[i].unk10.vy += pool[i].unk10.pad;
                pool[i].unk4++;
            }
        }
    }
    func_800B36B8(sizeof(func_801A1B3C_arg0));
    func_800B36B8(sizeof(func_801A9AB4_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (++arg0->unkC < 140) {
        return 0;
    }
    for (i = 0; i < D_801B4634_COUNT; i++) {
        if (pool[i].unk0 & D_801B4634_UNK0_FLAG_2) {
            pool[i].unk0 = 0;
        }
    }
    return 2;
}

static s32 func_801A9F5C(D_801B45C4_Node *arg0) {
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
    prim->dispatch = D_801ADCCC;
    *(s32 *)&prim->unk08 = 0; // cleared as one word
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    D_801B45D8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801B45D8);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    if (arg0->unkC < 110) {
        arg0->unk1C -= arg0->unk1E;
        arg0->unk1E -= arg0->unk1E / 32;
    }
    return (++arg0->unkC > 119) * 2;
}

static void func_801AA0D4(void) {
    D_801B45C4_Node *task;

    D_801B45DC.vy += 2000;
    task = func_800B2A84(&D_801B45C4, func_801A9F5C);
    task->unkC = 0;
    task->unk10.vx = D_801B45DC.vx;
    task->unk10.vy = D_801B45DC.vy;
    task->unk10.vz = D_801B45DC.vz;
    task->unk18 = 0;
    task->unk1A = 30;
    task->unk1C = 0x4000;
    task->unk1E = 215;
    task->unk20 = 0x2000;
}

static s32 func_801AA16C(D_801B45C4_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;
    s32 start;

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
    prim->dispatch = D_801B05F4;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    start = arg0->unkE - arg0->unk22;
    if (arg0->unkC < arg0->unk10.pad) {
        prim->depth = ONE - ONE / arg0->unk10.pad * arg0->unkC;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    } else if (arg0->unkC >= start) {
        prim->depth = ONE / arg0->unk22 * (arg0->unkC - start);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801B45D8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801B45D8);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1C += arg0->unk1E;
    return (++arg0->unkC >= arg0->unkE) * 2;
}

static void func_801AA39C(void) {
    D_801B45C4_Node *task;
    s32 size;

    task = func_800B2A84(&D_801B45C4, func_801AA16C);
    task->unkC = 0;
    task->unkE = 34;
    task->unk10 = D_801B45DC;
    task->unk10.vy -= 1000;
    task->unk10.pad = 8;
    task->unk18 = rand() % 2048;
    task->unk1A = 30;
    size = 0x1800; // set through a local, which the match needs
    task->unk1C = size;
    task->unk1E = 1;
    task->unk20 = 0x1000;
    task->unk22 = 12;
    task = func_800B2A84(&D_801B45C4, func_801AA16C);
    task->unkC = 0;
    task->unkE = 36;
    task->unk10 = D_801B45DC;
    task->unk10.vy += 0; // changes nothing, but the original loads the value here and drops it
    task->unk10.pad = 12;
    task->unk18 = rand() % 2048;
    task->unk1A = 55;
    task->unk1C = 0x1800;
    task->unk1E = 1;
    task->unk20 = 0xE00;
    task->unk22 = 12;
    task = func_800B2A84(&D_801B45C4, func_801AA16C);
    task->unkC = 0;
    task->unkE = 32;
    task->unk10 = D_801B45DC;
    task->unk10.vy += 1200;
    task->unk10.pad = 10;
    task->unk18 = rand() % 2048;
    task->unk1A = 40;
    task->unk1C = 0x1000;
    task->unk1E = 1;
    task->unk20 = 0xA00;
    task->unk22 = 10;
}

static s32 func_801AA5B8(D_801B45C4_Node *arg0) {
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
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801B1F84;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC < 6) {
        prim->depth = ONE - arg0->unkC * 682;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    } else if (arg0->unkC >= 34) {
        prim->depth = (arg0->unkC - 34) << 8;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801B45D8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 3, (s32)D_801B45D8);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 64;
    return (++arg0->unkC > 49) * 2;
}

static void func_801AA778(void) {
    D_801B45C4_Node *task = func_800B2A84(&D_801B45C4, func_801AA5B8);

    task->unkC = 0;
    task->unk10 = D_801B45DC;
    task->unk10.vy += 280;
    task->unk18 = rand() % 4096;
    task->unk1A = 80;
    task->unk1C = 0x2000;
    task->unk1E = 0x200;
}

static s32 func_801AA828(D_801B45C4_Node *arg0) {
    func_801A85F8_work *work;
    BattleSpritePrim *prim;
    s32 i; // also holds the distance to move a sprite along its view direction, which the match needs
    s32 j;
    D_801B4634_Struct *pool = D_801B4F94;

    work = func_800B3698(sizeof(func_801A85F8_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 111) {
        work->unk0 = D_801B45DC;
        for (i = 0; i < 2; i++) {
            for (j = 0; j < D_801B4F94_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801B4F94_COUNT) {
                break;
            }
            pool[j].unk0 = D_801B4634_UNK0_FLAG_1;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 8192 + 0x1600;
            pool[j].unk8 = work->unk0;
            pool[j].unk8.vx += rand() % 7600 - 3800;
            pool[j].unk8.vy += rand() % 7600 - 3800;
            pool[j].unk8.vz += rand() % 7600 - 3800;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801ACC70;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    work->unk8 = D_800F02C8;
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    for (j = 0; j < D_801B4F94_COUNT; j++) {
        if (pool[j].unk0 & D_801B4634_UNK0_FLAG_1) {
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
            // The packet pointer is kept as the integer func_800CBC68 takes and returns.
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)prim->nextOffset < 0) {
                    pool[j].unk0 = 0;
                } else {
                    pool[j].unk4++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801A85F8_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (++arg0->unkC < 120) {
        return 0;
    }
    for (j = 0; j < D_801B4F94_COUNT; j++) {
        if (pool[j].unk0 & D_801B4634_UNK0_FLAG_1) {
            pool[j].unk0 = 0;
        }
    }
    return 2;
}

s32 func_801AAD08(D_801B45C4_Node *arg0) {
    D_801B4634_Struct *pool = D_801B4634;
    func_801A9AB4_work *work;
    func_801A402C_arg0 *prim;
    s32 i;
    s32 j;

    work = func_800B3698(sizeof(func_801A9AB4_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 111) {
        for (j = 0; j < 1; j++) {
            for (i = 0; i < D_801B4634_COUNT; i++) {
                if (pool[i].unk0 == 0) {
                    break;
                }
            }
            if (i >= D_801B4634_COUNT) {
                break;
            }
            pool[i].unk0 = D_801B4634_UNK0_FLAG_1;
            pool[i].unk4 = 0;
            pool[i].unk6 = rand() % 10240 + 0x3000;
            pool[i].unk8.vx = rand() % 12;
            pool[i].unk8.vy = 0;
            pool[i].unk8.vz = rand() % 4096;
            pool[i].unk10.vy = -(rand() % 24 + 8);
            pool[i].unk10.vz = rand() % 20 + 5;
            if (pool[i].unk8.vz & 1) {
                pool[i].unk10.vz = -pool[i].unk10.vz;
            }
        }
    }
    prim = func_800B3698(sizeof(func_801A402C_arg0));
    prim->unk0 = D_801B176C;
    *(s32 *)&prim->unk8 = 0; // cleared as one word
    func_800C96E4(&D_801B45DC, ONE, -1000);
    work->unk0.vx = work->unk0.vy = 0;
    work->unk48.vy = work->unk48.vz = 0x2800;
    for (i = 0; i < D_801B4634_COUNT; i++) {
        if (pool[i].unk0 & D_801B4634_UNK0_FLAG_1) {
            work->unk0.vz = pool[i].unk8.vz;
            RotMatrixYXZ(&work->unk0, &work->unk28);
            work->unk48.vx = pool[i].unk6;
            ScaleMatrix(&work->unk28, &work->unk48);
            SetRotMatrix(&work->unk28);
            prim->unk1C = EFFECT_EMIT_SEMITRANS | EFFECT_EMIT_G_SEMITRANS | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
            if (pool[i].unk4 < 6) {
                prim->unkC = ONE - pool[i].unk4 * 682;
                prim->unk1C |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
            } else if (pool[i].unk4 >= 10) {
                prim->unkC = (pool[i].unk4 - 10) * 682;
                prim->unk1C |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
            }
            prim->unk20 = D_801B35F0[pool[i].unk8.vx];
            D_801B45D8 = func_801A402C(prim, D_800FA5E8->ot, 2, D_801B45D8);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if (pool[i].unk4 >= 16) {
                    pool[i].unk0 = 0;
                } else {
                    pool[i].unk4++;
                    pool[i].unk8.vx++;
                    if (pool[i].unk8.vx >= 12) {
                        pool[i].unk8.vx = 0;
                    }
                    pool[i].unk8.vy += pool[i].unk10.vy;
                    pool[i].unk8.vz += pool[i].unk10.vz;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_801A402C_arg0));
    func_800B36B8(sizeof(func_801A9AB4_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (++arg0->unkC < 120) {
        return 0;
    }
    for (i = 0; i < D_801B4634_COUNT; i++) {
        if (pool[i].unk0 & D_801B4634_UNK0_FLAG_1) {
            pool[i].unk0 = 0;
        }
    }
    return 2;
}

static MATRIX *func_801AB164(SVECTOR *arg0, s16 arg1, s32 arg2) {
    DVECTOR sxy;

    D_801B3754.m[2][2] = arg1;
    D_801B3754.m[1][1] = arg1;
    D_801B3754.m[0][0] = arg1;
    SetRotMatrix(&D_800F02C8);
    SetTransMatrix(&D_800F02C8);
    gte_ldv0(arg0);
    gte_rtps();
    gte_stsxy(&sxy);
    D_801B3754.t[0] = sxy.vx - 160;
    D_801B3754.t[1] = sxy.vy - 108;
    D_801B3754.t[2] = D_800FA500 + arg2;
    SetRotMatrix(&D_801B3754);
    SetTransMatrix(&D_801B3754);
    return &D_801B3754;
}

s32 func_801AB228(D_801B45C4_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    scale.vx = arg0->unk1C;
    scale.vy = arg0->unk20;
    scale.vz = 0;
    ScaleMatrix(&m, &scale);
    func_801AB164(&arg0->unk10, ONE, 0);
    SetRotMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801B0E9C;
    *(s32 *)&prim->unk08 = 0; // cleared as one word
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 22) {
        prim->depth = (arg0->unkC - 22) << 10;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801B45D8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 14, (s32)D_801B45D8);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 6;
    return (++arg0->unkC > 25) * 2;
}

void func_801AB38C(void) {
    D_801B45C4_Node *task;

    task = func_800B2A84(&D_801B45C4, func_801AB228);
    task->unkC = 0;
    task->unk10 = D_801B45DC;
    task->unk1C = task->unk1E = 0x600;
    task->unk20 = 32;
}

s32 func_801AB3F4(D_801B45C4_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = 0;
    m.t[1] = 0;
    m.t[2] = D_800FA500;
    scale.vx = scale.vy = arg0->unk1C;
    scale.vz = 0;
    ScaleMatrix(&m, &scale);
    func_801AB164(&arg0->unk10, ONE, 0);
    SetRotMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801B0E9C;
    *(s32 *)&prim->unk08 = 0; // cleared as one word
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    D_801B45D8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 14, (s32)D_801B45D8);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 17) {
        arg0->unk1C += arg0->unk1E;
        arg0->unk1E -= arg0->unk1E / 16;
    }
    return (++arg0->unkC > 16) * 2;
}

void func_801AB540(void) {
    D_801B45C4_Node *task;

    task = func_800B2A84(&D_801B45C4, func_801AB3F4);
    task->unkC = 0;
    task->unk10 = D_801B45DC;
    task->unk1C = task->unk1E = 0x1D5;
}

static s32 func_801AB5A0(D_801B45C4_Node *arg0) {
    func_801A85F8_work *work;
    BattleSpritePrim *prim;
    s32 speed;
    s32 i;
    s32 j;
    D_801B3574_Struct *pool = D_801B3570;

    work = func_800B3698(sizeof(func_801A85F8_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 309) {
        work->unk0 = arg0->unk10;
        for (i = 0; i < 8; i++) {
            for (j = 0; j < D_801B3570_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801B3570_COUNT) {
                break;
            }
            pool[j].unk0 = D_801B3574_UNK0_FLAG_1;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 3072 + 0x100;
            pool[j].unk8 = work->unk0;
            pool[j].unk8.vx += rand() % 10000 - 5000;
            pool[j].unk8.vy = -(rand() % 1800 + 2000);
            pool[j].unk8.vz += rand() % 10000 - 5000;
            work->unk28.vx = rand() % 1536 + 0x300;
            work->unk28.vy = rand() % 1280 + 0x400;
            work->unk28.vz = rand() % 1792 + 0x200;
            VectorNormal(&work->unk28, &work->unk28);
            speed = rand() % 55 + 10;
            pool[j].unk10.vx = speed * work->unk28.vx >> 12;
            pool[j].unk10.vy = speed * work->unk28.vy >> 12;
            pool[j].unk10.vz = speed * work->unk28.vz >> 12;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801ACE1C;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    work->unk8 = D_800F02C8;
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    for (j = 0; j < D_801B3570_COUNT; j++) {
        if (pool[j].unk0 & D_801B3574_UNK0_FLAG_1) {
            gte_ldv0(&pool[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(pool[j].unk6);
            prim->frame = pool[j].unk4 >> 2;
            gte_mvlvtr();
            // The packet pointer is kept as the integer func_800CBC68 takes and returns.
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)prim->nextOffset < 0) {
                    pool[j].unk0 = 0;
                } else {
                    pool[j].unk4++;
                    pool[j].unk8.vx += pool[j].unk10.vx;
                    pool[j].unk8.vy += pool[j].unk10.vy;
                    pool[j].unk8.vz += pool[j].unk10.vz;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801A85F8_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (++arg0->unkC < 308) {
        return 0;
    }
    for (j = 0; j < D_801B3570_COUNT; j++) {
        if (pool[j].unk0 & D_801B3574_UNK0_FLAG_1) {
            pool[j].unk0 = 0;
        }
    }
    return 2;
}

static void func_801ABB60(void) {
    D_801B45C4_Node *task;
    s32 i;

    task = func_800B2A84(&D_801B45C4, func_801AB5A0);
    task->unkC = 0;
    task->unk10.vx = D_801B45DC.vx;
    task->unk10.vy = 0;
    task->unk10.vz = D_801B45DC.vz + 7600;
    D_801B3570 = (D_801B3574_Struct *)D_801B625C;
    for (i = 0; i < D_801B3570_COUNT; i++) {
        D_801B3570[i].unk0 = 0;
    }
}

s32 func_801ABBD8(func_801ABBD8_arg0 *arg0) {
    D_801B3574_Struct *entry = D_801B3574;
    func_801ABBD8_work *work = func_800B3698(sizeof(func_801ABBD8_work));
    BattleSpritePrim *prim = func_800B3698(sizeof(BattleSpritePrim));
    s32 i;

    prim->anim = &D_801ACE1C;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    work->unk8 = D_800F02C8;
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    for (i = 0; i < D_801B3574_COUNT; i++) {
        if (entry[i].unk0 & D_801B3574_UNK0_FLAG_1) {
            gte_ldv0(&entry[i].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(entry[i].unk6);
            prim->frame = entry[i].unk4;
            gte_mvlvtr();
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)prim->nextOffset < 0) {
                    entry[i].unk0 = 0;
                } else {
                    entry[i].unk4++;
                    entry[i].unk8.vy += entry[i].unk10.vy;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801ABBD8_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC > 151) {
        return 2;
    }
    return 0;
}

static void func_801ABE0C(void) {
    D_801B45C4_Node *task;
    s32 i;

    task = func_800B2A84(&D_801B45C4, func_801ABBD8);
    task->unkC = 0;
    D_801B6254 = 0;
    D_801B3574 = (D_801B3574_Struct *)D_801B45D4;
    for (i = 0; i < D_801B3574_COUNT; i++) {
        D_801B3574[i].unk0 = 0;
    }
}

static s32 func_801ABE6C(D_801B45C4_Node *arg0) {
    func_801ABE6C_entry *entries;
    func_801ABE6C_entry *entry;
    func_800BB1B4_arg1 *work;
    struct EffectAttachment *attachment;

    if (arg0->unkC < 120) {
        entries = (func_801ABE6C_entry *)D_800EF738;
        D_800EF738[1].unk001_1 = 0;
        work = func_800B3698(sizeof(func_800BB1B4_arg1));
        work->unk18 = 320;
        work->unk1A = 216;
        work->unk14 = 0;
        work->unk16 = 0;
        work->unk20 = -1;
        work->unk04 = (func_800BB368_out *)D_800F085C;
        work->unk10 = D_800FA4FC;
        entry = &entries[1];
        attachment = (struct EffectAttachment *)entries[1].unk14;
        func_800BC420(attachment);
        func_800BD1B4(attachment, &D_800F02C8);
        if (entries[1].unk1_0) {
            work->unk1C.cv = entries[1].tint;
            work->unk24 = entry->level;
            D_800FA5F0 = func_800BB1B4(&entries[1].unk4, work, D_800FA5E8->ot, 4, D_800FA5F0);
        }
        func_800B36B8(sizeof(func_800BB1B4_arg1));
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (++arg0->unkC < 121) {
        return 0;
    }
    D_800EF738[1].unk001_1 = 1;
    return 2;
}

static s32 func_801ABFF4(D_801B45C4_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801B45D4, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

static s32 func_801AC04C(D_801B45C4_Node *arg0) {
    SVECTOR pos;
    SVECTOR pos2;
    s32 time;

    CompMatrix(&D_800F02C8, &D_801B45E4, &D_801B4604);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        if (D_800EEC5C & BATTLE_STATE_UNK001) {
            return 0;
        }
        if (func_800C5490() < 0) {
            return 0;
        }
    }
    if (arg0->unkC == 0) {
        func_801A52CC(D_801B3620, &D_801B45E4, &D_800EF2D0[D_801B377C]);
        func_800BD594();
        D_800EF2D0[D_801B377C].unk07C = 3;
        D_801B6264 = startVibration(D_801B28AC, 1, 0x80);
        func_800D056C(0);
        D_800EEC5C |= BATTLE_STATE_UNK400;
    }
    time = arg0->unkC;
    if (time < 53) {
        if (time == 1) {
            func_800C4764(D_801B29E4, 1, 0x80);
        }
        if (time == 0) {
            func_800C2AB0(&D_800EF2D0[D_801B377C], 18);
            func_801A7E04(0, 53);
            sndCmdC1(0, 52, 0);
        }
    } else {
        time -= 53;
        if (time < 128) {
            if (time == 0) {
                func_800C2AB0(&D_800EF2D0[D_801B377C], 19);
                func_800B3960(&D_800EF2D0[D_801B377C], 1, 0x800, &pos);
                func_800B3960(&D_800EF2D0[D_801B377C], 10, 0x800, &pos2);
                D_801B45DC.vx = (pos.vx + pos2.vx) / 2;
                D_801B45DC.vy = (pos.vy + pos2.vy) / 2;
                D_801B45DC.vz = (pos.vz + pos2.vz) / 2;
                D_801B45DC.pad = D_800EF2D0[D_801B377C].unk026 * 725 >> 12;
                sndCmd11(0);
            }
            if (time == 1) {
                func_800BB084(D_801B638C);
            }
            if (time == 2) {
                func_800BB084(D_801D6FAC);
            }
            if (time == 3) {
                func_801A7370(func_801A7E60);
                func_801A7370(func_801A9574);
            }
        } else {
            time -= 128;
            if (time < 36) {
                if (time == 0) {
                    func_800C2AB0(&D_800EF2D0[D_801B377C], 20);
                }
                if (time == 10) {
                    func_800AB3FC(D_801B377C, 5, 40);
                }
            } else {
                time -= 36;
                if (time < 5) {
                    if (time == 1) {
                        func_800C4764(D_801B2FD4, 1, 0x80);
                    }
                    if (time == 0) {
                        func_800C2AB0(&D_800EF2D0[D_801B377C], 21);
                        func_801A7E04(1, 172);
                        func_801ABE0C();
                    }
                } else {
                    time -= 5;
                    if (time < 160) {
                        if (time == 159) {
                            func_800C4764(D_801B3098, 1, 0x80);
                        }
                        if (time == 0) {
                            func_800C2AB0(&D_800EF2D0[D_801B377C], 22);
                            func_801A9A08();
                        }
                        if (time == 20) {
                            func_801A7370(func_801A9AB4);
                        }
                        if (time == 147) {
                            func_800C6D3C(8, 11, 15, 255);
                        }
                    } else {
                        time -= 160;
                        if (time < 120) {
                            if (time == 60) {
                                func_800C4764(D_801B32F8, 1, 0x80);
                            }
                            if (time == 102) {
                                func_800C4764(D_801B343C, 1, 0x80);
                            }
                            if (time == 0) {
                                func_801A7370(func_801ABE6C);
                                func_801AA0D4();
                            }
                            if (time == 2) {
                                func_801AA39C();
                            }
                            if (time == 60) {
                                func_801AA778();
                            }
                            if (time == 10) {
                                func_801A7370(func_801AA828);
                                func_801A7370(func_801AAD08);
                            }
                            if (time == 96) {
                                func_801AB38C();
                            }
                            if (time == 102) {
                                func_801AB540();
                            }
                            if (time == 112) {
                                func_801A74F8(7, 20, 32, 255);
                            }
                        } else {
                            time -= 120;
                            if (time < 224) {
                                if (time == 20) {
                                    func_800C4764(D_801B3250, 1, 0x80);
                                }
                                if (time == 22) {
                                    func_801ABB60();
                                }
                                if (time == 30) {
                                    func_801A7E04(0, 300);
                                }
                            } else {
                                time -= 224;
                                if (time < 106) {
                                    if (time == 76) {
                                        sndSetChannelVolume(120, 0);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (arg0->unkC < 33) {
        func_800C6DB4(arg0->unkC << 6, 0);
    } else if (arg0->unkC >= 641 && arg0->unkC < 657) {
        func_800C6DB4(0x800 - ((arg0->unkC - 641) << 7), 0);
    }
    if (arg0->unkC == 25) {
        func_800BFE1C(D_801B3774->anims->parts);
    }
    if (arg0->unkC == 829) {
        if (isVibrationPlaying(D_801B6264)) {
            stopVibration(D_801B6264);
        }
    }
    if (++arg0->unkC < 833) {
        return 0;
    }
    func_800C6DB4(0x1000, 0);
    D_800E3D80 = D_800E3D70;
    D_800E3D88 = D_800E3D78;
    D_800F02EA = D_800FA500;
    sndCmd21(-1, 0);
    func_800C2AB0(&D_800EF2D0[D_801B377C], 1);
    return 2;
}

static s32 func_801AC818(D_801CDBFC_Node *arg0) {
    s32 active;

    D_801B45D8 = (arg0->unkC & 1) ? D_801B45D4 + D_801A2068_HALF : D_801B45D4;
    active = func_800B2B68(&D_801B45C4);
    arg0->unkC++;
    return (active == 0) * 2;
}
