/**
 * @file effect_326.c
 * @brief Zantetsuken Reverse
 */
#include "common.h"
#include "psxsdk/libgte.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "psxsdk/libcd.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/effect_326.h"
#include "effect/gte_func_801A00DC.h"
#include "effect/gte_func_801A0774.h"
#include "effect/gte_func_801A2144.h"
#include "effect/gte_func_801ABBD8.h"
#include "effect/lib/emit_mode.h"
#include "peripherals/vibration.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgpu.h"

typedef union {
    /** 0x00 */ u32 word;
    /** 0x00 */ CVECTOR cv;
} func_80191C5C_colour;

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
} func_8019143C_packet;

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
} func_80190DAC_packet;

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
} func_801907A8_packet;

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
    /** 0x5C */ func_80191C5C_colour unk5C[5];
    /** 0x70 */ s32 unk70;
    /** 0x74 */ s32 unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ s32 unk7C;
    /** 0x80 */ s32 unk80;
    /** 0x84 */ s32 unk84;
    /** 0x88 */ u32 unk88;
    /** 0x8C */ u32 unk8C;
} func_80191C5C_arg0;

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
} func_80191C5C_prim;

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
} func_8019299C_prim;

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
} func_80192EAC_prim;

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
} func_801925AC_prim;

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
} func_801934BC_arg0;

static void *func_80192EAC(func_801934BC_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

void *func_8019299C(func_801934BC_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

static void *func_801925AC(func_801934BC_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

static void *func_80192218(func_801934BC_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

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
} func_80192218_prim;

extern u8 *D_801A9F4C;
extern func_800BB368_out *D_801A8D38;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_80192020_work;

typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
} func_80191EF4_arg2;

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 unk2;
    /** 0x3 */ u8 unk3;
    /** 0x4 */ u8 unk4;
    /** 0x5 */ u8 unk5[1][2];
} func_80192110_record;

static void func_8019470C(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2);

extern s16 D_801AA88A[];

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s16 *unk14;
    /** 0x18 */ MATRIX *unk18;
    /** 0x1C */ BattleEffectSlot *unk1C;
} func_801937BC_arg0;

#define FUNC_801937BC_FLAG_40 0x40
#define FUNC_801937BC_FLAG_80 0x80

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
} D_801AA8AC_Struct; /* 0x6C */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ VECTOR unk10;
    /** 0x20 */ func_800C71D8_arg1 unk20;
} func_801937BC_work; /* 0x1B0 */

extern D_801AA8AC_Struct D_801AA8AC;
extern D_801AA8AC_Struct D_801AA91C;
extern D_801AA8AC_Struct *D_801AA988;
extern D_801AA8AC_Struct *D_801AA98C;
extern SVECTOR D_801AA994;
extern SVECTOR D_801AA99C;

static s32 func_801937BC(func_801937BC_arg0 *arg0);

extern s32 D_801AA990;

extern func_800B2A84_List D_801A9F3C;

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
} D_801A9F3C_Node; /* 0x24 */

s32 func_8019BFEC(BattleEffectSlot *slot, s32 id, s32 arg2, SVECTOR *out);

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ s32 unk30;
} func_8019BFEC_scratch;

#define D_801A8CF0_COUNT 150
#define D_801A8CF4_COUNT 150
#define D_801A8CF8_COUNT 150
#define D_801A8CF0_FLAG_1 0x1
#define D_801A8CF0_FLAG_2 0x2
#define D_801A8CF0_FLAG_4 0x4
#define FUNC_80195D44_ARG0_UNK14_FLAG_1 0x1
#define FUNC_80195D44_ARG0_UNK14_FLAG_2 0x2
#define FUNC_80195D44_ARG0_UNK14_FLAG_4 0x4
#define D_801A8CF0_FLAG_8 0x8
#define D_801A90FC_COUNT 2
#define D_801A912C_COUNT 100
#define D_801AA7AC_COUNT 6
#define D_801A900C_COUNT 56
#define D_801AA26C_COUNT 10
#define D_801AA33C_COUNT 3
#define FUNC_80195D44_ARG0_UNK20_FLAG_2000000 0x2000000

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801A911C_Node; /* 0x10 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801A8CF0_Struct; /* 0x18 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_80195D44_arg0_unk40; /* 0x10 */

typedef struct {
    /** 0x000 */ EffectMeshTri *unk0;
    /** 0x004 */ SVECTOR *unk4;
    /** 0x008 */ u16 unk8;
    /** 0x00A */ u16 unkA;
    /** 0x00C */ u16 unkC;
    /** 0x00E */ u16 unkE;
    /** 0x010 */ u32 unk10;
    /** 0x014 */ s32 unk14;
    /** 0x018 */ union {
        /** 0x00 */ u32 word;
        /** 0x00 */ CVECTOR cv;
    } unk18;
    /** 0x01C */ u32 unk1C;
    /** 0x020 */ u32 unk20;
    /** 0x024 */ u32 *unk24;
    /** 0x028 */ s32 unk28;
    /** 0x02C */ POLY_FT4 *unk2C;
    /** 0x030 */ s32 unk30;
    /** 0x034 */ u8 pad34[0x38 - 0x34];
    /** 0x038 */ s32 unk38;
    /** 0x03C */ s32 unk3C;
    /** 0x040 */ func_80195D44_arg0_unk40 unk40[6];
    /** 0x0A0 */ SVECTOR unkA0;
    /** 0x0A8 */ u8 padA8[0xB0 - 0xA8];
    /** 0x0B0 */ func_80195D44_arg0_unk40 *unkB0[D_801A900C_COUNT];
    /** 0x190 */ MATRIX unk190;
    /** 0x1B0 */ MATRIX unk1B0;
} func_80195D44_arg0; /* 0x1D0 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s32 unk1C;
    /** 0x20 */ s32 unk20;
    /** 0x24 */ s32 unk24;
    /** 0x28 */ u8 pad28[0x2C - 0x28];
    /** 0x2C */ s32 unk2C;
    /** 0x30 */ s32 unk30;
    /** 0x34 */ s32 unk34;
    /** 0x38 */ s32 unk38;
    /** 0x3C */ s32 unk3C;
    /** 0x40 */ s32 unk40;
    /** 0x44 */ u8 pad44[0x4C - 0x44];
    /** 0x4C */ s32 unk4C;
    /** 0x50 */ s32 unk50;
    /** 0x54 */ SVECTOR unk54[4];
    /** 0x74 */ u32 unk74;
} func_80195F04_arg0; /* 0x78 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ MATRIX unk28;
    /** 0x48 */ VECTOR unk48;
    /** 0x58 */ u8 pad58[0x68 - 0x58];
} func_80196A38_work; /* 0x68 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ VECTOR unk28;
    /** 0x38 */ u8 pad38[0x48 - 0x38];
} func_80197734_work; /* 0x48 */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ u32 unkC;
} func_80198B58_prim; /* 0x10 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
} D_801AA33C_Struct; /* 0x14 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ MATRIX unk10;
    /** 0x30 */ u8 pad30[0x50 - 0x30];
} func_801992DC_work; /* 0x50 */

typedef struct {
    /** 0x00 */ u8 pad0[0x8];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ union {
        /** 0x00 */ u32 word;
        /** 0x00 */ CVECTOR cv;
    } unk14;
    /** 0x18 */ u8 pad18[0x1C - 0x18];
    /** 0x1C */ union {
        /** 0x00 */ u32 word;
        /** 0x00 */ CVECTOR cv;
    } unk1C;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ SVECTOR unk28;
    /** 0x30 */ VECTOR unk30;
} func_8019A8A0_work; /* 0x40 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ VECTOR unk28;
    /** 0x38 */ u8 pad38[0x48 - 0x38];
} func_8019B9B8_work; /* 0x48 */

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
} D_801A8D94_Struct; /* 0x8 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ MATRIX unk4;
} D_801AA7AC_Struct; /* 0x24 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ MATRIX unk28;
    /** 0x48 */ u8 pad48[0x58 - 0x48];
    /** 0x58 */ VECTOR unk58;
    /** 0x68 */ VECTOR unk68;
} func_8019DA48_work; /* 0x78 */

extern BattleSpriteAnim D_8019F580;
extern BattleSpriteAnim D_8019F72C;
extern BattleSpriteAnim D_8019F820;
extern BattleSpriteAnim D_8019F918;
extern BattleSpriteAnim D_8019F940;
extern BattleSpriteAnim D_8019FA9C;
extern BattleSpriteAnim D_8019FC48;
extern s32 D_801A0430[];
extern s32 D_801A1CD8[];
extern s32 D_801A3580[];
extern SVECTOR D_801A4300[];
extern s32 D_801A46F0[];
extern s32 D_801A49A8[];
extern s32 D_801A5090[];
extern s32 D_801A5988[];
extern s32 D_801A60E8[];
extern s32 D_801A6848[];
extern s32 D_801A6DE8[];
extern s32 D_801A77D0[];
extern func_80191EF4_arg2 D_801A7990[];
extern u8 D_801A817C[];
extern u8 D_801A82E4[];
extern u8 D_801A84C0[];
extern u8 D_801A86DC[];
extern u8 D_801A88A8[];
extern u8 D_801A8ABC[];
extern u8 D_801A8C0C[];
extern D_801A8CF0_Struct *D_801A8CF0;
extern D_801A8CF0_Struct *D_801A8CF4;
extern D_801A8CF0_Struct *D_801A8CF8;
extern s32 D_801A8CFC[];
extern D_801AA33C_Struct *D_801A8D2C[];
extern RECT D_801A8D3C;
extern s32 *D_801A8D44[];
extern D_801A8D94_Struct D_801A8D94[];
extern s32 D_801A8DB4[];
extern VECTOR D_801A8DC4;
extern VECTOR D_801A8DD4;
extern u32 D_801A8E14[];
extern u32 D_801A8E34[];
extern s16 D_801A8E54[];
extern s32 D_801A900C[D_801A900C_COUNT];
extern EffectAnimSet *D_801A90EC;
extern s32 D_801A90F0;
extern s32 D_801A90F4;
extern D_801A911C_Node D_801A90FC[D_801A90FC_COUNT];
extern func_800B2A84_List D_801A911C;
extern D_801A9F3C_Node D_801A912C[D_801A912C_COUNT];
extern u16 *D_801A9F50;
extern SVECTOR D_801A9F5C;
extern MATRIX D_801A9F6C;
extern MATRIX D_801A9F8C;
extern BattleEffectSlot D_801A9FAC;
extern D_800F05F0_Entry D_801AA04C;
extern s32 D_801AA080;
extern s32 D_801AA084;
extern u8 D_801AA088;
extern BattleEffectSlot D_801AA08C;
extern D_800F05F0_Entry D_801AA12C;
extern BattleEffectSlot D_801AA16C;
extern D_800F05F0_Entry D_801AA20C;
extern MATRIX D_801AA24C;
extern D_801AA33C_Struct D_801AA26C[D_801AA26C_COUNT];
extern D_801AA33C_Struct D_801AA33C[D_801AA33C_COUNT];
extern D_801AA33C_Struct D_801AA40C[D_801AA33C_COUNT];
extern SVECTOR D_801AA4DC[];
extern SVECTOR D_801AA53C[];
extern SVECTOR D_801AA59C[];
extern SVECTOR D_801AA69C[];
extern SVECTOR D_801AA79C;
extern SVECTOR D_801AA7A4;
extern D_801AA7AC_Struct D_801AA7AC[D_801AA7AC_COUNT];
extern u8 D_801AA9A4[];
extern u16 D_801B40D4[];
extern u8 D_801BC0D4[];
func_800B2A84_List *func_80190000(EffectAnimSet *arg0);
static void func_80191EF4(BattleEffectSlot *arg0, D_800F05F0_Entry *arg1, func_80191EF4_arg2 *arg2, u16 arg3);
static void func_80191F7C(BattleEffectSlot *arg0, s16 arg1);
static void func_80191FAC(BattleEffectSlot *arg0);
static void func_80192020(BattleEffectSlot *arg0, MATRIX *arg1);
static void func_80192110(BattleEffectSlot *arg0, s32 arg1, s32 arg2);
void *func_801934BC(func_801934BC_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
static s32 func_80193640(s16 **arg0);
void func_80193674(s16 **arg0, SVECTOR *arg1);
s32 func_801936C4(s32 arg0, s32 arg1);
void func_8019469C(s16 *arg0, MATRIX *arg1, BattleEffectSlot *arg2);
static void func_801947A0(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3);
static void func_801948A4(SVECTOR *arg0, SVECTOR *arg1);
static void func_80195E50(s32 (*arg0)(D_801A9F3C_Node *));
static void func_80195E7C(MATRIX *arg0);
void func_80195EA0(void);
void func_80195ED0(void);
static s32 func_80196384(D_801A9F3C_Node *arg0);
static s32 func_80196508(D_801A9F3C_Node *arg0);
static s32 func_80196694(D_801A9F3C_Node *arg0);
static s32 func_80196814(D_801A9F3C_Node *arg0);
static void func_80196994(void);
static s32 func_8019F4CC(D_801A911C_Node *arg0);
s32 func_80196A38(D_801A9F3C_Node *arg0);
static s32 func_801971CC(D_801A9F3C_Node *arg0);
static s32 func_80197330(D_801A9F3C_Node *arg0);
static s32 func_80197494(D_801A9F3C_Node *arg0);
static void func_80197600(void);
s32 func_80197734(D_801A9F3C_Node *arg0);
static s32 func_80197C7C(D_801A9F3C_Node *arg0);
static s32 func_80197E1C(D_801A9F3C_Node *arg0);
static void func_80197FA0(void);
s32 func_80198090(D_801A9F3C_Node *arg0);
s32 func_80198514(D_801A9F3C_Node *arg0);
static s32 func_80198A98(D_801A9F3C_Node *arg0);
static s32 func_80198C70(D_801A9F3C_Node *arg0);
static s32 func_80198EB8(D_801A9F3C_Node *arg0);
static void func_8019924C(void);
s32 func_801992DC(D_801A9F3C_Node *arg0);
static void func_80199B7C(void);
s32 func_80199BCC(D_801A9F3C_Node *arg0);
static void func_8019A45C(void);
static void func_80194E3C(func_80195D44_arg0 *arg0);
static POLY_FT4 *func_80195148(func_80195D44_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT4 *arg3);
s32 func_80195A9C(EffectMesh *arg0, func_80195D44_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4);
static void func_80195D44(func_80195D44_arg0 *arg0, BattleEffectSlot *arg1, MATRIX *arg2, MATRIX *arg3);
static s32 func_8019A52C(D_801A9F3C_Node *arg0);
static s32 func_8019B110(D_801A9F3C_Node *arg0);
static s32 func_8019B37C(D_801A9F3C_Node *arg0);
static s32 func_8019B5D8(D_801A9F3C_Node *arg0);
static void func_8019B834(void);
static void func_8019B8D8(void);
static void func_8019B948(void);
static s32 func_8019B9B8(D_801A9F3C_Node *arg0);
static void func_8019BF38(void);
static s32 func_8019C148(D_801A9F3C_Node *arg0);
static s32 func_8019C37C(D_801A9F3C_Node *arg0);
static s32 func_8019C5A8(D_801A9F3C_Node *arg0);
static s32 func_8019C7E4(D_801A9F3C_Node *arg0);
static void func_8019CA18(void);
static s32 func_8019CC7C(D_801A9F3C_Node *arg0);
static s32 func_8019CDE4(D_801A9F3C_Node *arg0);
static void func_8019CF2C(void);
static s32 func_8019CFC4(D_801A9F3C_Node *arg0);
static s32 func_8019D144(D_801A9F3C_Node *arg0);
static void func_8019D298(void);
static s32 func_8019D470(D_801A9F3C_Node *arg0);
static s32 func_8019D858(D_801A9F3C_Node *arg0);
static s32 func_8019DA48(D_801A9F3C_Node *arg0);
static s32 func_8019DF80(D_801A9F3C_Node *arg0);
static s32 func_8019E110(D_801A9F3C_Node *arg0);
static s32 func_8019E2A0(D_801A9F3C_Node *arg0);
static s32 func_8019E3F4(D_801A9F3C_Node *arg0);
static s32 func_8019ED68(D_801A9F3C_Node *arg0);
s32 func_8019A8A0(D_801A9F3C_Node *arg0);
static void func_8019AF0C(void);
static s32 func_8019AF5C(D_801A9F3C_Node *arg0);
static void func_8019B00C(s32 arg0);
func_800B2A84_List *func_80190000(EffectAnimSet *arg0) {
    SVECTOR rot;
    D_801A911C_Node *task;
    D_801A9F3C_Node *node;
    s32 i;

    D_801A9F4C = D_801BC0D4;
    D_801A9F50 = D_801B40D4;
    // D_801A9F4C is a byte buffer that holds several kinds of data, so the records in it need casts.
    D_801A8CF0 = (D_801A8CF0_Struct *)(D_801A9F4C + 0x30800);
    D_801A8CF4 = (D_801A8CF0_Struct *)(D_801A9F4C + 0x31800);
    D_801A8CF8 = (D_801A8CF0_Struct *)(D_801A9F4C + 0x32800);
    D_801A8D38 = (func_800BB368_out *)(D_801A9F4C + 0x38800);
    D_801A90EC = arg0;
    D_801A90F0 = arg0->anims->parts->half[0].unk0;
    D_801A90F4 = arg0->slot;
    func_800B2A00(&D_801A911C, D_801A90FC, sizeof(D_801A911C_Node), D_801A90FC_COUNT);
    task = func_800B2A84(&D_801A911C, func_8019F4CC);
    task->unkC = 0;
    func_800B2A00(&D_801A9F3C, D_801A912C, sizeof(D_801A9F3C_Node), D_801A912C_COUNT);
    node = func_800B2A84(&D_801A9F3C, func_8019ED68);
    node->unkC = 0;
    for (i = 0; i < D_801A8CF0_COUNT; i++) {
        D_801A8CF0[i].unk0 = 0;
    }
    for (i = 0; i < D_801A8CF4_COUNT; i++) {
        D_801A8CF4[i].unk0 = 0;
    }
    for (i = 0; i < D_801A8CF8_COUNT; i++) {
        D_801A8CF8[i].unk0 = 0;
    }
    func_800BB084(D_801BC0D4);
    rot.vx = 0;
    rot.vy = D_800EF2D0[D_801A90F0].facing + 2048;
    rot.vz = 0;
    RotMatrix(&rot, &D_801A9F6C);
    func_800B37E0(D_801A90EC->unk002, &D_801A9F5C);
    D_801A9F6C.t[0] = 0;
    D_801A9F6C.t[1] = 0;
    D_801A9F6C.t[2] = D_801A9F5C.vz;
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = -4400;
    ApplyMatrixSV(&D_800EF2D0[D_801A90F0].mtx, &rot, &rot);
    D_801A9F6C.t[0] += rot.vx;
    D_801A9F6C.t[1] += rot.vy;
    D_801A9F6C.t[2] += rot.vz;
    D_801AA080 = 0;
    return &D_801A911C;
}

static func_80191C5C_prim *func_8019029C(func_80191C5C_arg0 *arg0, u32 *arg1, s32 arg2, func_80191C5C_prim *arg3) {
    EffectEmitTexTri *tri;
    func_80191C5C_prim *prim;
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

static func_80191C5C_prim *func_801907A8(func_80191C5C_arg0 *arg0, u32 *arg1, s32 arg2, func_80191C5C_prim *arg3) {
    EffectEmitTexQuad *quad;
    func_801907A8_packet *prim;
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
    prim = (func_801907A8_packet *)arg3;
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
    return (func_80191C5C_prim *)prim;
}

static func_80191C5C_prim *func_80190DAC(func_80191C5C_arg0 *arg0, u32 *arg1, s32 arg2, func_80191C5C_prim *arg3) {
    EffectEmitGouraudTexTri *tri;
    func_80190DAC_packet *prim;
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
    prim = (func_80190DAC_packet *)arg3;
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
    return (func_80191C5C_prim *)prim;
}

static func_80191C5C_prim *func_8019143C(func_80191C5C_arg0 *arg0, u32 *arg1, s32 arg2, func_80191C5C_prim *arg3) {
    EffectEmitGouraudTexQuad *quad;
    func_8019143C_packet *prim;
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
    prim = (func_8019143C_packet *)arg3;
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
    return (func_80191C5C_prim *)prim;
}

static func_80191C5C_prim *func_80191C5C(func_80191C5C_arg0 *arg0, u32 *arg1, s32 arg2, func_80191C5C_prim *arg3) {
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
        arg3 = func_8019029C(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk28++;
    }
    if (*arg0->unk28 != 0) {
        arg3 = func_801907A8(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk28++;
    }
    arg0->unk28 += 2;
    if (*arg0->unk28 != 0) {
        arg3 = func_80190DAC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk28++;
    }
    if (*arg0->unk28 != 0) {
        arg3 = func_8019143C(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk28++;
    }
    return arg3;
}

static void func_80191EF4(BattleEffectSlot *arg0, D_800F05F0_Entry *arg1, func_80191EF4_arg2 *arg2, u16 arg3) {
    EffectMesh *mesh = &arg1->unkC.mesh;

    arg0->flags = BATTLE_SLOT_FLAG_UNK02;
    arg0->unk028.word = 0x808080;
    arg0->unk7 = 0;
    arg0->unk060.unk001 = 0;
    arg0->unk060.unk000 = 0;
    arg0->unk060.mesh = arg0->unk060.unk008 = mesh;
    arg0->unk078 = NULL;
    arg0->unk07C = -1;
    arg0->unk084 = (u8 *)arg1;
    arg0->unk08C = NULL;
    mesh->skeleton = (EffectSkeleton *)((u8 *)arg2 + arg2->unk4);
    mesh->parts = (u32 *)((u8 *)arg2 + arg2->unk8);
    mesh->unk008 = (u8 *)arg2 + arg2->unkC;
    arg1->unk2 = arg3;
    arg1->unk30 = (u8 *)arg2 + arg2->unk10;
}

static void func_80191F7C(BattleEffectSlot *arg0, s16 arg1) {
    func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg1);
}

static void func_80191FAC(BattleEffectSlot *arg0) {
    if (func_800BCA3C(&arg0->unk060, &arg0->unk060.unk00C) == 1 && !(arg0->flags & BATTLE_SLOT_FLAG_UNK01)) {
        func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg0->unk060.unk00C.unk0.b);
    }
}

static void func_80192020(BattleEffectSlot *arg0, MATRIX *arg1) {
    struct EffectAttachment *attach;
    func_80192020_work *work = func_800B3698(sizeof(func_80192020_work));

    attach = &arg0->unk060;
    CompMatrix(arg1, &arg0->mtx, &work->unk0);
    func_800BD1B4(attach, &work->unk0);
    work->unk20.unk04 = D_801A8D38;
    work->unk20.unk18 = 320;
    work->unk20.unk14 = 0;
    work->unk20.unk16 = 0;
    work->unk20.unk1A = 216;
    work->unk20.unk10 = D_800FA4FC;
    work->unk20.unk1C.word = arg0->unk028.word;
    *(s32 *)&work->unk20.unk28 = 0;
    work->unk20.unk24 = 0;
    work->unk20.unk20 = arg0->unk07C;
    D_800FA5F0 = func_800BB1B4(attach->mesh, &work->unk20, D_800FA5E8->ot, 4, D_800FA5F0);
    func_800BC420(attach);
    func_800B36B8(sizeof(func_80192020_work));
}

static void func_80192110(BattleEffectSlot *arg0, s32 arg1, s32 arg2) {
    RECT rect;
    D_800F05F0_Entry *entry = (D_800F05F0_Entry *)arg0->unk084;
    func_80192110_record *record;
    u8 *offsets;
    u8 *pair;
    s32 page;
    s32 x;
    s32 y;
    s32 i;

    offsets = entry->unk30;
    if (offsets != NULL && offsets[arg1] != 0) {
        record = (func_80192110_record *)(offsets + offsets[arg1]);
        pair = record->unk5[arg2];
        page = record->unk0;
        for (i = 0; i < 12; i++) {
            if ((entry->unk2 >> i) & 1) {
                page--;
                if (page == -1) {
                    page = i;
                    break;
                }
            }
        }
        x = 832 - page / 2 * 64;
        y = (page & 1) * 128;
        rect.x = pair[0] + x;
        rect.y = pair[1] + y + 256;
        rect.w = record->unk3;
        rect.h = record->unk4;
        func_800BB140(&rect, record->unk1 + x, record->unk2 + y + 256);
    }
}

static void *func_80192218(func_801934BC_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitTexTri *tri;
    func_80192218_prim *prim;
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

static void *func_801925AC(func_801934BC_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitTexQuad *quad;
    func_801925AC_prim *prim;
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
void *func_8019299C(func_801934BC_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudTexTri *tri;
    func_8019299C_prim *prim;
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
INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019299C);
#endif

static void *func_80192EAC(func_801934BC_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudTexQuad *quad;
    func_80192EAC_prim *prim;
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

void *func_801934BC(func_801934BC_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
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
        arg3 = func_80192218(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801925AC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }

    arg0->unk24 += 2;
    if (*arg0->unk24 != 0) {
        arg3 = func_8019299C(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_80192EAC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    return arg3;
}

static s32 func_80193640(s16 **arg0) {
    s32 value;

    value = *(*arg0)++;
    if (value < 0) {
        value = D_801AA88A[-value];
    }
    return value;
}

void func_80193674(s16 **arg0, SVECTOR *arg1) {
    arg1->vx = *(*arg0)++ * D_801AA990;
    arg1->vy = *(*arg0)++;
    arg1->vz = *(*arg0)++;
}

s32 func_801936C4(s32 arg0, s32 arg1) {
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

static s32 func_801937BC(func_801937BC_arg0 *arg0) {
    MATRIX m;
    VECTOR unused; // never used, but the stack frame only has the original's size with it
    func_801937BC_work *work;
    SVECTOR *other;
    VECTOR *delta;
    func_800C71D8_arg1 *points;
    s32 i;
    s32 count;
    s32 value;
    u16 command;

    work = func_800B3698(sizeof(func_801937BC_work));
    other = &work->unk8;
    delta = &work->unk10;
    points = &work->unk20;
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        if (arg0->unkC == 0) {
            D_801AA8AC.unk2 = D_801AA91C.unk2 = 0;
        }
        while (D_801AA8AC.unk2 == 0 || D_801AA91C.unk2 == 0) {
            command = *arg0->unk14++;
            if (command & FUNC_801937BC_FLAG_40) {
                D_801AA988 = &D_801AA8AC;
                D_801AA98C = &D_801AA91C;
            } else {
                D_801AA988 = &D_801AA91C;
                D_801AA98C = &D_801AA8AC;
            }
            D_801AA988->unk0 = command & ~(FUNC_801937BC_FLAG_40 | FUNC_801937BC_FLAG_80);
            switch (D_801AA988->unk0) {
            case 0:
                D_801AA988->unk2 = func_80193640(&arg0->unk14);
                break;
            case 1:
                func_80193674(&arg0->unk14, &D_801AA988->unk10);
                break;
            case 2:
                D_801AA988->unk2 = func_80193640(&arg0->unk14);
                func_80193674(&arg0->unk14, &work->unk0);
                D_801AA988->unk20.vx = (work->unk0.vx - D_801AA988->unk10.vx) / D_801AA988->unk2;
                D_801AA988->unk20.vy = (work->unk0.vy - D_801AA988->unk10.vy) / D_801AA988->unk2;
                D_801AA988->unk20.vz = (work->unk0.vz - D_801AA988->unk10.vz) / D_801AA988->unk2;
                break;
            case 3:
                D_801AA988->unk2 = func_80193640(&arg0->unk14);
                D_801AA988->unk28 = *arg0->unk14++;
                D_801AA988->unk8 = ONE / D_801AA988->unk2;
                D_801AA988->unk4 = 0;
                D_801AA988->unk18.vx = D_801AA988->unk10.vx;
                D_801AA988->unk18.vy = D_801AA988->unk10.vy;
                D_801AA988->unk18.vz = D_801AA988->unk10.vz;
                func_80193674(&arg0->unk14, &work->unk0);
                D_801AA988->unk20.vx = work->unk0.vx - D_801AA988->unk10.vx;
                D_801AA988->unk20.vy = work->unk0.vy - D_801AA988->unk10.vy;
                D_801AA988->unk20.vz = work->unk0.vz - D_801AA988->unk10.vz;
                break;
            case 4:
                D_801AA988->unk2 = func_80193640(&arg0->unk14);
                // The script word goes through i because the code doesn't match with another local.
                i = *arg0->unk14++;
                D_801AA988->unk28 = i & 0xFFF0;
                D_801AA988->unk2A = i & 0xF;
                D_801AA988->unk8 = ONE / D_801AA988->unk2;
                D_801AA988->unk4 = 0;
                D_801AA988->unk2C[0] = D_801AA988->unk10;
                for (i = 1; i <= D_801AA988->unk2A; i++) {
                    func_80193674(&arg0->unk14, &D_801AA988->unk2C[i]);
                }
                break;
            case 5:
                work->unk0.vx = D_801AA98C->unk10.vx - D_801AA988->unk10.vx;
                work->unk0.vy = D_801AA98C->unk10.vy - D_801AA988->unk10.vy;
                work->unk0.vz = D_801AA98C->unk10.vz - D_801AA988->unk10.vz;
                value = work->unk0.vx * work->unk0.vx + work->unk0.vy * work->unk0.vy + work->unk0.vz * work->unk0.vz;
                D_801AA988->unk4 = SquareRoot0(value);
                D_801AA988->unk18 = D_801AA988->unk10;
                D_801AA988->unk2 = func_80193640(&arg0->unk14);
                func_80193674(&arg0->unk14, &work->unk0);
                D_801AA988->unk20.vx = (work->unk0.vx - D_801AA988->unk10.vx) / D_801AA988->unk2;
                D_801AA988->unk20.vy = (work->unk0.vy - D_801AA988->unk10.vy) / D_801AA988->unk2;
                D_801AA988->unk20.vz = (work->unk0.vz - D_801AA988->unk10.vz) / D_801AA988->unk2;
                switch (D_801AA98C->unk0) {
                case 2:
                    other->vx = D_801AA98C->unk10.vx + D_801AA98C->unk20.vx * D_801AA988->unk2;
                    other->vy = D_801AA98C->unk10.vy + D_801AA98C->unk20.vy * D_801AA988->unk2;
                    other->vz = D_801AA98C->unk10.vz + D_801AA98C->unk20.vz * D_801AA988->unk2;
                    break;
                case 3:
                    other->vx = D_801AA98C->unk18.vx + D_801AA98C->unk20.vx;
                    other->vy = D_801AA98C->unk18.vy + D_801AA98C->unk20.vy;
                    other->vz = D_801AA98C->unk18.vz + D_801AA98C->unk20.vz;
                    break;
                case 4:
                    *other = D_801AA988->unk2C[D_801AA988->unk2A];
                    break;
                default:
                    *other = D_801AA98C->unk10;
                    break;
                }
                work->unk0.vx -= other->vx;
                work->unk0.vy -= other->vy;
                work->unk0.vz -= other->vz;
                value = work->unk0.vx * work->unk0.vx + work->unk0.vy * work->unk0.vy + work->unk0.vz * work->unk0.vz;
                D_801AA988->unk8 = (SquareRoot0(value) - D_801AA988->unk4) / D_801AA988->unk2;
                break;
            case 6:
                D_800FA500 = *arg0->unk14++;
                break;
            case 7:
                D_801AA988->unk2 = func_80193640(&arg0->unk14);
                D_801AA988->unk4 = *arg0->unk14++ - D_800FA500;
                D_801AA988->unk28 = D_800FA500;
                D_801AA988->unk8 = D_801AA988->unk2;
                break;
            case 8:
                D_800F02A0 = *arg0->unk14++ * D_801AA990;
                break;
            case 9:
                D_801AA988->unk2 = func_80193640(&arg0->unk14);
                D_801AA988->unk4 = *arg0->unk14++ * D_801AA990 - D_800F02A0;
                D_801AA988->unk28 = D_800F02A0;
                D_801AA988->unk8 = D_801AA988->unk2;
                break;
            case 10:
                D_801AA988->unk10 = (command & FUNC_801937BC_FLAG_40) ? D_800E3D70 : D_800E3D78;
                TransposeMatrix(arg0->unk18, &m);
                D_801AA988->unk10.vx -= arg0->unk18->t[0];
                D_801AA988->unk10.vy -= arg0->unk18->t[1];
                D_801AA988->unk10.vz -= arg0->unk18->t[2];
                ApplyMatrixSV(&m, &D_801AA988->unk10, &D_801AA988->unk10);
                break;
            default:
                func_800B36B8(sizeof(func_801937BC_work));
                return 2;
            }
        }
        D_801AA988 = &D_801AA8AC;
        D_801AA98C = &D_801AA91C;
        for (i = 0; i < 2; i++) {
            switch (D_801AA988->unk0) {
            case 0:
            case 1:
                break;
            case 2:
                D_801AA988->unk10.vx += D_801AA988->unk20.vx;
                D_801AA988->unk10.vy += D_801AA988->unk20.vy;
                D_801AA988->unk10.vz += D_801AA988->unk20.vz;
                break;
            case 3:
                D_801AA988->unk4 += D_801AA988->unk8;
                value = func_801936C4(D_801AA988->unk4, D_801AA988->unk28);
                D_801AA988->unk10.vx = D_801AA988->unk18.vx + (D_801AA988->unk20.vx * value >> 12);
                D_801AA988->unk10.vy = D_801AA988->unk18.vy + (D_801AA988->unk20.vy * value >> 12);
                D_801AA988->unk10.vz = D_801AA988->unk18.vz + (D_801AA988->unk20.vz * value >> 12);
                break;
            case 4:
                D_801AA988->unk4 += D_801AA988->unk8;
                value = func_801936C4(D_801AA988->unk4, D_801AA988->unk28);
                count = D_801AA988->unk2A + 1;
                func_800C7134(count, D_801AA988->unk2C, points->unk0);
                func_800C71D8(count, points, &D_801AA988->unk10, value);
                break;
            case 5:
                D_801AA988->unk18.vx += D_801AA988->unk20.vx;
                D_801AA988->unk18.vy += D_801AA988->unk20.vy;
                D_801AA988->unk18.vz += D_801AA988->unk20.vz;
                D_801AA988->unk4 += D_801AA988->unk8;
                delta->vx = D_801AA98C->unk10.vx - D_801AA988->unk18.vx;
                delta->vy = D_801AA98C->unk10.vy - D_801AA988->unk18.vy;
                delta->vz = D_801AA98C->unk10.vz - D_801AA988->unk18.vz;
                VectorNormalS(delta, &work->unk0);
                D_801AA988->unk10.vx = D_801AA98C->unk10.vx - (work->unk0.vx * D_801AA988->unk4 >> 12);
                D_801AA988->unk10.vy = D_801AA98C->unk10.vy - (work->unk0.vy * D_801AA988->unk4 >> 12);
                D_801AA988->unk10.vz = D_801AA98C->unk10.vz - (work->unk0.vz * D_801AA988->unk4 >> 12);
                break;
            case 7:
                count = D_801AA988->unk4 * (D_801AA988->unk8 - D_801AA988->unk2 + 1) / D_801AA988->unk8;
                D_800FA500 = D_801AA988->unk28 + count;
                break;
            case 9:
                count = D_801AA988->unk4 * (D_801AA988->unk8 - D_801AA988->unk2 + 1) / D_801AA988->unk8;
                D_800F02A0 = D_801AA988->unk28 + count;
                break;
            }
            D_801AA988->unk2--;
            D_801AA988 = &D_801AA91C;
            D_801AA98C = &D_801AA8AC;
        }
    }
    D_801AA994 = D_800E3D70;
    D_801AA99C = D_800E3D78;
    ApplyMatrixSV(arg0->unk18, &D_801AA8AC.unk10, &work->unk0);
    work->unk0.vx += arg0->unk18->t[0];
    work->unk0.vy += arg0->unk18->t[1];
    work->unk0.vz += arg0->unk18->t[2];
    ApplyMatrixSV(arg0->unk18, &D_801AA91C.unk10, other);
    other->vx += arg0->unk18->t[0];
    other->vy += arg0->unk18->t[1];
    other->vz += arg0->unk18->t[2];
    D_800E3D70 = work->unk0;
    D_800E3D78 = *other;
    func_800B36B8(sizeof(func_801937BC_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        // Returning here as well keeps the instructions the same as the original's.
        return 0;
    }
    return 0;
}

void func_8019469C(s16 *arg0, MATRIX *arg1, BattleEffectSlot *arg2) {
    func_801937BC_arg0 *task;

    task = func_800B2A84(&D_801A9F3C, func_801937BC);
    task->unkC = 0;
    task->unkE = 0;
    task->unk14 = arg0;
    task->unk18 = arg1;
    task->unk1C = arg2;
    D_801AA990 = 1;
}

static void func_8019470C(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2) {
    arg2->vx = arg0->vy * arg1->vz - arg1->vy * arg0->vz;
    arg2->vy = arg1->vx * arg0->vz - arg0->vx * arg1->vz;
    arg2->vz = arg0->vx * arg1->vy - arg1->vx * arg0->vy;
}

static void func_801947A0(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
    SVECTOR edge1;
    SVECTOR edge2;

    edge1.vx = arg1->vx - arg0->vx;
    edge1.vy = arg1->vy - arg0->vy;
    edge1.vz = arg1->vz - arg0->vz;
    edge2.vx = arg2->vx - arg0->vx;
    edge2.vy = arg2->vy - arg0->vy;
    edge2.vz = arg2->vz - arg0->vz;
    func_8019470C(&edge1, &edge2, arg3);
    VectorNormalSS(arg3, arg3);
    arg3->pad = -((arg3->vx * arg0->vx + arg3->vy * arg0->vy + arg3->vz * arg0->vz) >> 12);
}

static void func_801948A4(SVECTOR *arg0, SVECTOR *arg1) {
    arg1->pad = -((arg1->vx * arg0->vx + arg1->vy * arg0->vy + arg1->vz * arg0->vz) >> 12);
}

static void func_801948F8(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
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

static void func_80194AA4(func_80195D44_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3, SVECTOR *arg4) {
    POLY_FT4 *prim = arg0->unk2C;
    u32 code;

    gte_ldv3(arg1, arg2, arg3);
    gte_rtpt();
    setlen(prim, 9);
    // The colour and code, and each corner's u, v and CLUT or texture page, are copied as one word.
    code = (arg0->unk20 & FUNC_80195D44_ARG0_UNK20_FLAG_2000000) | EFFECT_PRIM_CODE(0x2C);
    *(u32 *)&prim->r0 = arg0->unk18.word | code;
    *(u32 *)&prim->u0 = arg0->unk1C;
    *(u32 *)&prim->u1 = arg0->unk20 & 0x1FFFFFF;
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
    gte_stotz(&arg0->unk38);
    addPrim(&arg0->unk24[arg0->unk38 >> arg0->unk28], prim);
    prim++;
    arg0->unk2C = prim;
}

static void func_80194C00(func_80195D44_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
    POLY_FT3 *prim = (POLY_FT3 *)arg0->unk2C;
    u32 code;

    gte_ldv3(arg1, arg2, arg3);
    gte_rtpt();
    setlen(prim, 7);
    // The colour and code, and each corner's u, v and CLUT or texture page, are copied as one word.
    code = (arg0->unk20 & FUNC_80195D44_ARG0_UNK20_FLAG_2000000) | EFFECT_PRIM_CODE(0x24);
    *(u32 *)&prim->r0 = arg0->unk18.word | code;
    *(u32 *)&prim->u0 = arg0->unk1C;
    *(u32 *)&prim->u1 = arg0->unk20 & 0x1FFFFFF;
    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
    gte_avsz3();
    // The pad of each vector holds the corner's u and v.
    *(u16 *)&prim->u0 = arg1->pad;
    *(u16 *)&prim->u1 = arg2->pad;
    *(u16 *)&prim->u2 = arg3->pad;
    gte_stotz(&arg0->unk38);
    addPrim(&arg0->unk24[arg0->unk38 >> arg0->unk28], prim);
    prim++;
    arg0->unk2C = (POLY_FT4 *)prim;
}

static void func_80194D30(func_80195D44_arg0 *arg0) {
    POLY_FT3 *prim = (POLY_FT3 *)arg0->unk2C;
    u32 code;

    setlen(prim, 7);
    // The colour and code, and each corner's u, v and CLUT or texture page, are copied as one word.
    code = (arg0->unk20 & FUNC_80195D44_ARG0_UNK20_FLAG_2000000) | EFFECT_PRIM_CODE(0x24);
    *(u32 *)&prim->r0 = arg0->unk18.word | code;
    *(u32 *)&prim->u0 = arg0->unk1C;
    *(u32 *)&prim->u1 = arg0->unk20 & 0x1FFFFFF;
    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
    gte_avsz3();
    // The pad of each vector holds the corner's u and v.
    *(u16 *)&prim->u0 = arg0->unk40[0].unk0.pad;
    *(u16 *)&prim->u1 = arg0->unk40[1].unk0.pad;
    *(u16 *)&prim->u2 = arg0->unk40[2].unk0.pad;
    gte_stotz(&arg0->unk38);
    addPrim(&arg0->unk24[arg0->unk38 >> arg0->unk28], prim);
    prim++;
    arg0->unk2C = (POLY_FT4 *)prim;
}

static void func_80194E3C(func_80195D44_arg0 *arg0) {
    s32 base;

    if (arg0->unk40[3].unk8 != 0) {
        func_801948F8(&arg0->unk40[0].unk0, &arg0->unk40[1].unk0, &arg0->unkA0, &arg0->unk40[3].unk0);
    }
    if (arg0->unk40[4].unk8 != 0) {
        func_801948F8(&arg0->unk40[1].unk0, &arg0->unk40[2].unk0, &arg0->unkA0, &arg0->unk40[4].unk0);
    }
    if (arg0->unk40[5].unk8 != 0) {
        func_801948F8(&arg0->unk40[2].unk0, &arg0->unk40[0].unk0, &arg0->unkA0, &arg0->unk40[5].unk0);
    }
    base = arg0->unk14 * 8;
    switch (arg0->unk14) {
    case 1:
    case 2:
    case 4:
        if (arg0->unkB0[base + 3]->unkC > 0) {
            func_80194C00(arg0, &arg0->unkB0[base + 4]->unk0, &arg0->unkB0[base + 5]->unk0, &arg0->unkB0[base + 6]->unk0);
            gte_SetRotMatrix(&arg0->unk1B0);
            gte_SetTransMatrix(&arg0->unk1B0);
            func_80194C00(arg0, &arg0->unkB0[base]->unk0, &arg0->unkB0[base + 1]->unk0, &arg0->unkB0[base + 2]->unk0);
        } else {
            func_80194C00(arg0, &arg0->unkB0[base]->unk0, &arg0->unkB0[base + 1]->unk0, &arg0->unkB0[base + 2]->unk0);
            gte_SetRotMatrix(&arg0->unk1B0);
            gte_SetTransMatrix(&arg0->unk1B0);
            func_80194C00(arg0, &arg0->unkB0[base + 4]->unk0, &arg0->unkB0[base + 5]->unk0, &arg0->unkB0[base + 6]->unk0);
        }
        break;
    case 3:
    case 5:
    case 6:
        if (arg0->unkB0[base + 3]->unkC > 0) {
            func_80194AA4(arg0, &arg0->unkB0[base + 4]->unk0, &arg0->unkB0[base + 5]->unk0, &arg0->unkB0[base + 6]->unk0, &arg0->unkB0[base + 7]->unk0);
            gte_SetRotMatrix(&arg0->unk1B0);
            gte_SetTransMatrix(&arg0->unk1B0);
            func_80194C00(arg0, &arg0->unkB0[base]->unk0, &arg0->unkB0[base + 1]->unk0, &arg0->unkB0[base + 2]->unk0);
        } else {
            func_80194C00(arg0, &arg0->unkB0[base]->unk0, &arg0->unkB0[base + 1]->unk0, &arg0->unkB0[base + 2]->unk0);
            gte_SetRotMatrix(&arg0->unk1B0);
            gte_SetTransMatrix(&arg0->unk1B0);
            func_80194AA4(arg0, &arg0->unkB0[base + 4]->unk0, &arg0->unkB0[base + 5]->unk0, &arg0->unkB0[base + 6]->unk0, &arg0->unkB0[base + 7]->unk0);
        }
        break;
    }
    gte_SetRotMatrix(&arg0->unk190);
    gte_SetTransMatrix(&arg0->unk190);
}

static POLY_FT4 *func_80195148(func_80195D44_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT4 *arg3) {
    EffectMeshTri *tri = arg0->unk0;
    EffectMeshQuad *quad;
    SVECTOR *verts = arg0->unk4;
    s32 uv23;
    s32 i;

    // Each pair of u, v and CLUT or texture page is copied as one word.
    arg0->unk24 = arg1;
    arg0->unk28 = arg2;
    arg0->unk2C = arg3;
    for (i = 0; i < arg0->unk8; i++, tri++) {
        arg0->unk40[0].unk0 = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk40[1].unk0 = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk40[2].unk0 = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
        gte_ldv3(&arg0->unk40[0].unk0, &arg0->unk40[1].unk0, &arg0->unk40[2].unk0);
        gte_rtpt();
        arg0->unk1C = tri->uv0;
        arg0->unk20 = *(u32 *)&tri->uv1;
        arg0->unk40[0].unk0.pad = arg0->unk1C;
        arg0->unk40[1].unk0.pad = arg0->unk20;
        // Read through the word at idx2: the match needs it, or gcc bases the record pointer on uv2.
        arg0->unk40[2].unk0.pad = *(u32 *)&tri->idx2 >> 16;
        gte_stflg(&arg0->unk3C);
        if (arg0->unk3C & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        gte_nclip();
        gte_stopz(&arg0->unk30);
        if (arg0->unk30 <= 0) {
            continue;
        }
        gte_mvmva(1, 1, 0, 1, 0);
        arg0->unk40[3].unk8 = 0;
        gte_func_801A00DC(&arg0->unk40[3].unkC);
        gte_mvmva(1, 1, 1, 1, 0);
        arg0->unk40[4].unk8 = 0;
        gte_func_801A00DC(&arg0->unk40[4].unkC);
        gte_mvmva(1, 1, 2, 1, 0);
        arg0->unk40[5].unk8 = 0;
        gte_func_801A00DC(&arg0->unk40[5].unkC);
        if (arg0->unk40[3].unkC != 0 && (arg0->unk40[3].unkC ^ arg0->unk40[4].unkC) < 0) {
            arg0->unk40[3].unk8 = FUNC_80195D44_ARG0_UNK14_FLAG_1;
        }
        if (arg0->unk40[4].unkC != 0 && (arg0->unk40[4].unkC ^ arg0->unk40[5].unkC) < 0) {
            arg0->unk40[4].unk8 = FUNC_80195D44_ARG0_UNK14_FLAG_2;
        }
        if (arg0->unk40[5].unkC != 0 && (arg0->unk40[5].unkC ^ arg0->unk40[3].unkC) < 0) {
            arg0->unk40[5].unk8 = FUNC_80195D44_ARG0_UNK14_FLAG_4;
        }
        arg0->unk14 = arg0->unk40[3].unk8 | arg0->unk40[4].unk8 | arg0->unk40[5].unk8;
        if (arg0->unk14 != 0) {
            func_80194E3C(arg0);
        } else if ((arg0->unk40[3].unkC | arg0->unk40[4].unkC | arg0->unk40[5].unkC) > 0) {
            gte_SetRotMatrix(&arg0->unk1B0);
            gte_SetTransMatrix(&arg0->unk1B0);
            func_80194C00(arg0, &arg0->unk40[0].unk0, &arg0->unk40[1].unk0, &arg0->unk40[2].unk0);
            gte_SetRotMatrix(&arg0->unk190);
            gte_SetTransMatrix(&arg0->unk190);
        } else {
            func_80194D30(arg0);
        }
    }
    quad = (EffectMeshQuad *)tri;
    for (i = 0; i < arg0->unkA; i++, quad++) {
        arg0->unk40[0].unk0 = verts[quad->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk40[1].unk0 = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk40[2].unk0 = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
        gte_ldv3(&arg0->unk40[0].unk0, &arg0->unk40[1].unk0, &arg0->unk40[2].unk0);
        gte_rtpt();
        arg0->unk1C = quad->uv0;
        arg0->unk20 = *(u32 *)&quad->uv1;
        arg0->unk40[0].unk0.pad = arg0->unk1C;
        arg0->unk40[1].unk0.pad = arg0->unk20;
        uv23 = *(s32 *)&quad->uv2;
        arg0->unk40[2].unk0.pad = uv23;
        gte_stflg(&arg0->unk3C);
        if (arg0->unk3C & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        gte_nclip();
        gte_stopz(&arg0->unk30);
        if (arg0->unk30 <= 0) {
            continue;
        }
        gte_mvmva(1, 1, 0, 1, 0);
        arg0->unk40[3].unk8 = 0;
        gte_func_801A00DC(&arg0->unk40[3].unkC);
        gte_mvmva(1, 1, 1, 1, 0);
        arg0->unk40[4].unk8 = 0;
        gte_func_801A00DC(&arg0->unk40[4].unkC);
        gte_mvmva(1, 1, 2, 1, 0);
        arg0->unk40[5].unk8 = 0;
        gte_func_801A00DC(&arg0->unk40[5].unkC);
        if (arg0->unk40[3].unkC != 0 && (arg0->unk40[3].unkC ^ arg0->unk40[4].unkC) < 0) {
            arg0->unk40[3].unk8 = FUNC_80195D44_ARG0_UNK14_FLAG_1;
        }
        if (arg0->unk40[4].unkC != 0 && (arg0->unk40[4].unkC ^ arg0->unk40[5].unkC) < 0) {
            arg0->unk40[4].unk8 = FUNC_80195D44_ARG0_UNK14_FLAG_2;
        }
        if (arg0->unk40[5].unkC != 0 && (arg0->unk40[5].unkC ^ arg0->unk40[3].unkC) < 0) {
            arg0->unk40[5].unk8 = FUNC_80195D44_ARG0_UNK14_FLAG_4;
        }
        arg0->unk14 = arg0->unk40[3].unk8 | arg0->unk40[4].unk8 | arg0->unk40[5].unk8;
        if (arg0->unk14 != 0) {
            func_80194E3C(arg0);
        } else if ((arg0->unk40[3].unkC | arg0->unk40[4].unkC | arg0->unk40[5].unkC) > 0) {
            gte_SetRotMatrix(&arg0->unk1B0);
            gte_SetTransMatrix(&arg0->unk1B0);
            func_80194C00(arg0, &arg0->unk40[0].unk0, &arg0->unk40[1].unk0, &arg0->unk40[2].unk0);
            gte_SetRotMatrix(&arg0->unk190);
            gte_SetTransMatrix(&arg0->unk190);
        } else {
            func_80194D30(arg0);
        }
        arg0->unk40[0].unk0 = verts[quad->idx3 & EFFECT_MESH_INDEX_MASK];
        arg0->unk40[1].unk0 = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk40[2].unk0 = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
        gte_ldv3(&arg0->unk40[0].unk0, &arg0->unk40[1].unk0, &arg0->unk40[2].unk0);
        gte_rtpt();
        arg0->unk40[0].unk0.pad = uv23 >> 16;
        arg0->unk40[1].unk0.pad = arg0->unk20;
        arg0->unk40[2].unk0.pad = uv23;
        gte_stflg(&arg0->unk3C);
        gte_mvmva(1, 1, 0, 1, 0);
        arg0->unk40[3].unk8 = 0;
        gte_func_801A00DC(&arg0->unk40[3].unkC);
        gte_mvmva(1, 1, 1, 1, 0);
        arg0->unk40[4].unk8 = 0;
        gte_func_801A00DC(&arg0->unk40[4].unkC);
        gte_mvmva(1, 1, 2, 1, 0);
        arg0->unk40[5].unk8 = 0;
        gte_func_801A00DC(&arg0->unk40[5].unkC);
        if (arg0->unk40[3].unkC != 0 && (arg0->unk40[3].unkC ^ arg0->unk40[4].unkC) < 0) {
            arg0->unk40[3].unk8 = FUNC_80195D44_ARG0_UNK14_FLAG_1;
        }
        if (arg0->unk40[4].unkC != 0 && (arg0->unk40[4].unkC ^ arg0->unk40[5].unkC) < 0) {
            arg0->unk40[4].unk8 = FUNC_80195D44_ARG0_UNK14_FLAG_2;
        }
        if (arg0->unk40[5].unkC != 0 && (arg0->unk40[5].unkC ^ arg0->unk40[3].unkC) < 0) {
            arg0->unk40[5].unk8 = FUNC_80195D44_ARG0_UNK14_FLAG_4;
        }
        arg0->unk14 = arg0->unk40[3].unk8 | arg0->unk40[4].unk8 | arg0->unk40[5].unk8;
        if (arg0->unk14 != 0) {
            func_80194E3C(arg0);
        } else if ((arg0->unk40[3].unkC | arg0->unk40[4].unkC | arg0->unk40[5].unkC) > 0) {
            gte_SetRotMatrix(&arg0->unk1B0);
            gte_SetTransMatrix(&arg0->unk1B0);
            func_80194C00(arg0, &arg0->unk40[0].unk0, &arg0->unk40[1].unk0, &arg0->unk40[2].unk0);
            gte_SetRotMatrix(&arg0->unk190);
            gte_SetTransMatrix(&arg0->unk190);
        } else {
            func_80194D30(arg0);
        }
    }
    return arg0->unk2C;
}

#ifdef NON_MATCHING
s32 func_80195A9C(EffectMesh *arg0, func_80195D44_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4) {
    func_80195D44_arg0_unk40 *base;
    EffectJoint *joints;
    MATRIX *mtx;
    SVECTOR vert;
    SVECTOR *out;
    u32 *offsets;
    s16 *cursor;
    s32 partCount;
    s32 jointCount;
    s32 vertCount;
    s32 i;
    s32 j;
    s32 k;

    gte_func_801A0774(&arg1->unkA0);
    base = arg1->unk40;
    for (i = 0; i < D_801A900C_COUNT; i++) {
        arg1->unkB0[i] = &base[D_801A900C[i]];
    }
    joints = arg0->skeleton->joints;
    offsets = arg0->parts;
    partCount = *offsets++;
    for (i = 0; i < partCount; i++) {
        cursor = (s16 *)((u8 *)arg0->parts + *offsets++);
        if (arg1->unk10 & (1 << i)) {
            jointCount = *cursor++;
            out = arg1->unk4;
            for (j = 0; j < jointCount; j++) {
                mtx = &joints[*cursor++].mtx;
                gte_SetRotMatrix(mtx);
                gte_SetTransMatrix(mtx);
                vertCount = *cursor++;
                if (vertCount != 0) {
                    vert.vx = cursor[0];
                    vert.vy = cursor[1];
                    vert.vz = cursor[2];
                    vert.pad = 0;
                }
                for (k = 0; k < vertCount; k++) {
                    gte_ldv0(&vert);
                    cursor += 3;
                    gte_rt();
                    // The next x and y are read before this vertex is stored, as in the original.
                    vert.vx = cursor[0];
                    vert.vy = cursor[1];
                    gte_stsv(out);
                    vert.vz = cursor[2];
                    out++;
                }
            }
            // The address is rounded up as an integer; pointers are 32 bits wide here.
            cursor = (s16 *)(((u32)cursor + 3) & ~3);
            arg1->unk8 = *cursor++;
            arg1->unkA = *cursor++;
            arg1->unkC = *cursor++;
            arg1->unkE = *cursor;
            cursor += 3;
            arg1->unk0 = (EffectMeshTri *)cursor;
            gte_SetRotMatrix(&arg1->unk190);
            gte_SetTransMatrix(&arg1->unk190);
            // The packet pointer is passed around as a word.
            arg4 = (s32)func_80195148(arg1, arg2, arg3, (POLY_FT4 *)arg4);
        }
    }
    return arg4;
}
#else
INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80195A9C);
#endif

static void func_80195D44(func_80195D44_arg0 *arg0, BattleEffectSlot *arg1, MATRIX *arg2, MATRIX *arg3) {
    struct EffectAttachment *attach = &arg1->unk060;

    if (!(arg1->flags & BATTLE_SLOT_FLAG_UNK20)) {
        D_800FA5F0 = func_800BC060(arg1, D_800FA5E8->unk4064, 16, D_800FA5F0);
    }
    CompMatrix(&D_801A9F8C, arg2, &arg0->unk190);
    CompMatrix(&D_801A9F8C, arg3, &arg0->unk1B0);
    arg0->unk4 = (SVECTOR *)D_801A8D38;
    arg0->unk18.word = arg1->unk028.word;
    arg0->unk10 = arg1->unk07C;
    D_800FA5F0 = func_80195A9C(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800BC420(attach);
}

static void func_80195E50(s32 (*arg0)(D_801A9F3C_Node *)) {
    D_801A9F3C_Node *task;

    task = func_800B2A84(&D_801A9F3C, arg0);
    task->unkC = 0;
    task->unkE = 0;
}

static void func_80195E7C(MATRIX *arg0) {
    // The first eight elements are cleared as four packed words.
    *(s32 *)&arg0->m[0][0] = *(s32 *)&arg0->m[0][2] = *(s32 *)&arg0->m[1][1] = *(s32 *)&arg0->m[2][0] = 0;
    arg0->m[0][0] = arg0->m[1][1] = arg0->m[2][2] = ONE;
}

void func_80195EA0(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 1;
    }
}

void func_80195ED0(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 0;
    }
}

static void func_80195F04(func_80195F04_arg0 *arg0, u32 *arg1, s32 arg2) {
    func_801925AC_prim *prim;
    s32 half;
    s32 mask; // where a cell starts in the picture, and then which of its corners are off the screen
    s32 end;
    u32 colour;
    s32 i;
    s32 j;

    arg0->unk24 = arg0->unk0 / arg0->unk4;
    half = arg0->unk8 / 2 * arg0->unk0;
    arg0->unk54[0].vy = arg0->unk54[1].vy = arg0->unk54[2].vy = arg0->unk54[3].vy = 0;
    prim = (func_801925AC_prim *)D_800FA5F0; // the packet pointer is kept as the integer func_800CBC68 takes and returns
    arg0->unk18 = (u8)arg0->unk10;
    arg0->unk1C = arg0->unk20 = -half;
    arg0->unk1C -= (u8)arg0->unkC * arg0->unk24;
    arg0->unk20 -= (u8)arg0->unk10 * arg0->unk24;
    for (i = 0; i < arg0->unk8; i++) {
        mask = (u8)arg0->unk18;
        end = mask + arg0->unk4;
        if (end >= 256) {
            arg0->unk38 = mask;
            arg0->unk3C = 255;
            arg0->unk40 = 256 - mask;
        } else {
            arg0->unk38 = mask;
            arg0->unk3C = end;
            arg0->unk40 = arg0->unk4;
        }
        arg0->unk54[0].vz = arg0->unk54[1].vz = arg0->unk20 + arg0->unk18 * arg0->unk24;
        arg0->unk18 += arg0->unk40;
        arg0->unk54[2].vz = arg0->unk54[3].vz = arg0->unk20 + arg0->unk18 * arg0->unk24;
        arg0->unk14 = (u8)arg0->unkC;
        for (j = 0; j < arg0->unk8; j++) {
            mask = (u8)arg0->unk14;
            end = mask + arg0->unk4;
            if (end >= 256) {
                arg0->unk2C = mask;
                arg0->unk30 = 255;
                arg0->unk34 = 256 - mask;
            } else {
                arg0->unk2C = mask;
                arg0->unk30 = end;
                arg0->unk34 = arg0->unk4;
            }
            arg0->unk54[0].vx = arg0->unk54[2].vx = arg0->unk1C + arg0->unk14 * arg0->unk24;
            arg0->unk14 += arg0->unk34;
            arg0->unk54[1].vx = arg0->unk54[3].vx = arg0->unk1C + arg0->unk14 * arg0->unk24;
            gte_ldv3(&arg0->unk54[0], &arg0->unk54[1], &arg0->unk54[2]);
            gte_rtpt();
            setlen(prim, 9);
            colour = arg0->unk74;
            prim->uv0.h.id = 0x3FD4;
            prim->uv1.h.id = 0xB6;
            prim->rgb = colour | EFFECT_PRIM_CODE(0x2E);
            prim->uv0.byte[0] = prim->uv2.byte[0] = arg0->unk2C;
            prim->uv1.byte[0] = prim->uv3.byte[0] = arg0->unk30;
            prim->uv0.byte[1] = prim->uv1.byte[1] = arg0->unk38;
            prim->uv2.byte[1] = prim->uv3.byte[1] = arg0->unk3C;
            gte_stflg(&arg0->unk50);
            if (!(arg0->unk50 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_ldv0(&arg0->unk54[3]);
                gte_rtps();
                mask = 0;
                if (prim->x0 > 320) {
                    mask |= 0x1;
                }
                if (prim->x1 > 320) {
                    mask |= 0x2;
                }
                if (prim->x2 > 320) {
                    mask |= 0x4;
                }
                if (prim->y0 > 216) {
                    mask |= 0x10;
                }
                if (prim->y1 > 216) {
                    mask |= 0x20;
                }
                if (prim->y2 > 216) {
                    mask |= 0x40;
                }
                gte_stsxy(&prim->x3);
                gte_avsz4();
                if (prim->x3 > 320) {
                    mask |= 0x8;
                }
                if (prim->y3 > 216) {
                    mask |= 0x80;
                }
                if ((mask & 0xF) != 0xF && (mask & 0xF0) != 0xF0) {
                    gte_stotz(&arg0->unk4C);
                    addPrim(&arg1[arg0->unk4C >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    D_800FA5F0 = (s32)prim;
}

static s32 func_80196384(D_801A9F3C_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    func_80195F04_arg0 *work;
    s32 level;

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
    work = func_800B3698(sizeof(func_80195F04_arg0));
    work->unk0 = 256;
    work->unk4 = 32;
    work->unk8 = 32;
    work->unkC = arg0->unkC;
    work->unk10 = arg0->unkC * 2;
    if (arg0->unkC < 8) {
        level = arg0->unkC << 3;
    } else if (arg0->unkC >= 46) {
        level = 64 - ((arg0->unkC - 46) << 3);
    } else {
        level = 64;
    }
    work->unk74 = level | (level << 8) | (level << 16);
    func_80195F04(work, D_800FA5E8->ot, 2);
    func_800B36B8(sizeof(func_80195F04_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 54) * 2;
}

static s32 func_80196508(D_801A9F3C_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    func_80195F04_arg0 *work;
    s32 level;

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
    work = func_800B3698(sizeof(func_80195F04_arg0));
    work->unk0 = 512;
    work->unk4 = 32;
    work->unk8 = 16;
    work->unkC = arg0->unkC * 2;
    work->unk10 = arg0->unkC * 2;
    if (arg0->unkC < 8) {
        level = arg0->unkC << 3;
    } else if (arg0->unkC >= 38) {
        level = 64 - ((arg0->unkC - 38) << 2);
    } else {
        level = 64;
    }
    work->unk74 = level | (level << 8) | (level << 16);
    func_80195F04(work, D_800FA5E8->ot, 2);
    func_800B36B8(sizeof(func_80195F04_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 54) * 2;
}

static s32 func_80196694(D_801A9F3C_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleSpritePrim *prim;
    u32 *ot;

    if (arg0->unkE > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unkE--;
    } else {
        rot.vx = -1024;
        rot.vy = 0;
        rot.vz = 0;
        RotMatrixYXZ(&rot, &m);
        m.t[0] = arg0->unk10.vx;
        m.t[1] = arg0->unk10.vy;
        m.t[2] = arg0->unk10.vz;
        scale.vx = arg0->unk1C;
        scale.vy = scale.vz = arg0->unk20;
        ScaleMatrix(&m, &scale);
        CompMatrix(&D_801A9F8C, &m, &m);
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        prim = func_800B3698(sizeof(BattleSpritePrim));
        prim->anim = &D_8019F72C;
        prim->frame = arg0->unkC;
        prim->flags = 8;
        ot = D_800FA5E8->ot;
        // The packet pointer is kept as the integer func_800CBC68 takes and returns.
        D_800FA5F0 = (s32)func_800C9E10(prim, ot, 2, (void *)D_800FA5F0);
        func_800B36B8(sizeof(BattleSpritePrim));
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            arg0->unkC++;
            return ((s16)prim->nextOffset < 0) * 2;
        }
    }
    return 0;
}

static s32 func_80196814(D_801A9F3C_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleSpritePrim *prim;
    u32 *ot;

    if (arg0->unkE > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unkE--;
    } else {
        rot.vx = -1024;
        rot.vy = 0;
        rot.vz = 0;
        RotMatrixYXZ(&rot, &m);
        m.t[0] = arg0->unk10.vx;
        m.t[1] = arg0->unk10.vy;
        m.t[2] = arg0->unk10.vz;
        scale.vx = arg0->unk1C;
        scale.vy = scale.vz = arg0->unk20;
        ScaleMatrix(&m, &scale);
        CompMatrix(&D_801A9F8C, &m, &m);
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        prim = func_800B3698(sizeof(BattleSpritePrim));
        prim->anim = &D_8019F820;
        prim->frame = arg0->unkC;
        prim->flags = 8;
        ot = D_800FA5E8->ot;
        // The packet pointer is kept as the integer func_800CBC68 takes and returns.
        D_800FA5F0 = (s32)func_800C9E10(prim, ot, 2, (void *)D_800FA5F0);
        func_800B36B8(sizeof(BattleSpritePrim));
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            arg0->unkC++;
            return ((s16)prim->nextOffset < 0) * 2;
        }
    }
    return 0;
}

static void func_80196994(void) {
    D_801A9F3C_Node *task;

    task = func_800B2A84(&D_801A9F3C, func_80196384);
    task->unkC = 0;
    task->unk10.vx = 0;
    task->unk10.vy = -7000;
    task->unk10.vz = -4500;
    task->unk18 = 1024;
    task->unk1C = 0x3000;
    task = func_800B2A84(&D_801A9F3C, func_80196508);
    task->unkC = 0;
    task->unk10.vx = 0;
    task->unk10.vy = -6800;
    task->unk10.vz = -4500;
    task->unk18 = 1024;
    task->unk1C = 0x3000;
}

#ifdef NON_MATCHING
s32 func_80196A38(D_801A9F3C_Node *arg0) {
    BattleSpritePrim *prim;
    func_80196A38_work *work;
    VECTOR trans;
    s32 alive;
    s32 count;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    work = func_800B3698(sizeof(func_80196A38_work));
    alive = 0;
    prim->anim = &D_8019F918;
    prim->scale.vx = prim->scale.vz = ONE;
    prim->frame = 0;
    prim->flags = 2;
    work->unk8 = D_800F02C8;
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    for (i = 0; i < D_801A8CF0_COUNT; i++) {
        if (D_801A8CF0[i].unk0 & D_801A8CF0_FLAG_1) {
            gte_ldv0(&D_801A8CF0[i].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(D_801A8CF0[i].unk6);
            prim->scale.vy = D_801A8CF0[i].unk6 * 2 + 0x1200;
            gte_stlvl(&trans);
            gte_SetTransVector(&trans);
            // The packet pointer is kept as the integer func_800CBC68 takes and returns.
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801A8CF0[i].unk8.vy += D_801A8CF0[i].unk10.vy;
                D_801A8CF0[i].unk10.vy += D_801A8CF0[i].unk10.vy >> 5;
                if (D_801A8CF0[i].unk8.vy >= 0) {
                    D_801A8CF0[i].unk0 = 0;
                    for (j = 0; j < D_801A8CF4_COUNT; j++) {
                        if (D_801A8CF4[j].unk0 == 0) {
                            break;
                        }
                    }
                    if (j < D_801A8CF4_COUNT) {
                        D_801A8CF4[j].unk0 = D_801A8CF0_FLAG_1;
                        D_801A8CF4[j].unk4 = 0;
                        D_801A8CF4[j].unk6 = rand() % 1024 + (D_801A8CF0[i].unk6 + 0x400);
                        D_801A8CF4[j].unk8.vx = D_801A8CF0[i].unk8.vx;
                        D_801A8CF4[j].unk8.vy = 0;
                        D_801A8CF4[j].unk8.vz = D_801A8CF0[i].unk8.vz;
                    }
                } else {
                    alive++;
                }
            }
        }
    }
    prim->anim = &D_8019F940;
    prim->flags = 0x200;
    work->unk0.vx = 1024;
    work->unk0.vy = 0;
    work->unk0.vz = 0;
    RotMatrixYXZ(&work->unk0, &work->unk8);
    for (i = 0; i < D_801A8CF4_COUNT; i++) {
        if (D_801A8CF4[i].unk0 & D_801A8CF0_FLAG_1) {
            work->unk28 = work->unk8;
            work->unk28.t[0] = D_801A8CF4[i].unk8.vx;
            work->unk28.t[1] = D_801A8CF4[i].unk8.vy;
            work->unk28.t[2] = D_801A8CF4[i].unk8.vz;
            work->unk48.vx = work->unk48.vy = work->unk48.vz = D_801A8CF4[i].unk6;
            ScaleMatrix(&work->unk28, &work->unk48);
            CompMatrix(&D_800F02C8, &work->unk28, &work->unk28);
            gte_SetRotMatrix(&work->unk28);
            gte_SetTransMatrix(&work->unk28);
            prim->frame = D_801A8CF4[i].unk4;
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801A8CF4[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801A8CF4[i].unk0 = 0;
                } else {
                    alive++;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_80196A38_work));
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    work = func_800B3698(sizeof(func_80196A38_work));
    if (arg0->unkC >= 0 && arg0->unkC < 151) {
        count = arg0->unkC / 4 + (rand() % 6 + 1);
        if (count > 30) {
            count = 30;
        }
        for (i = 0; i < count; i++) {
            for (j = 0; j < D_801A8CF0_COUNT; j++) {
                if (D_801A8CF0[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801A8CF0_COUNT) {
                break;
            }
            D_801A8CF0[j].unk0 = D_801A8CF0_FLAG_1;
            D_801A8CF0[j].unk4 = 0;
            D_801A8CF0[j].unk6 = rand() % 1152 + 0x300;
            D_801A8CF0[j].unk8.vx = rand() % 6000 - 3000;
            D_801A8CF0[j].unk8.vy = -(rand() % 1000 + 4000);
            D_801A8CF0[j].unk8.vz = rand() % 10000 - 5000;
            D_801A8CF0[j].unk10.vy = rand() % 550 + 180;
        }
    }
    func_800B36B8(sizeof(func_80196A38_work));
    arg0->unkC++;
    if (arg0->unkC < 4 || alive != 0) {
        return 0;
    }
    return 2;
}
#else
INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80196A38);
#endif

static s32 func_801971CC(D_801A9F3C_Node *arg0) {
    u8 *src;
    u8 *dst;
    s32 wave;
    s32 shift;
    s32 angle;
    s32 row;
    s32 column;
    s32 i;
    s32 j;

    src = (u8 *)D_801A9F50; // the picture has a texel in each byte
    dst = src + 0x4000;
    wave = angle = arg0->unk18;
    for (i = 0; i < 128; i++) {
        shift = rsin(wave) * -12 >> 12;
        wave += 32;
        shift = shift * rsin(i << 4) >> 12;
        row = rsin(angle) * 2 >> 12;
        angle += 112;
        row = (i - row) & 0x7F;
        for (j = 0; j < 128; j++) {
            column = (j - shift) & 0x7F;
            dst[i * 128 + j] = src[(127 - row) * 128 + column];
        }
    }
    func_800BB024(&D_801A8D3C, (u16 *)dst);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += 32;
    arg0->unkC++;
    return (arg0->unkC >= 27) * 2;
}

static s32 func_80197330(D_801A9F3C_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    func_80191C5C_arg0 *work;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_801A9F8C, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    work = func_800B3698(sizeof(func_80191C5C_arg0));
    work->unk0 = D_801A5090;
    *(u32 *)&work->unk8 = 0;
    work->unkC = 0x400;
    work->unk20 = 0xF3;
    work->unk18.x = 0;
    work->unk18.y = 0;
    work->unk18.w = 128;
    work->unk18.h = 128;
    work->unk10 = -arg0->unkC;
    work->unk14 = arg0->unkC;
    work->unk24 = 0x808080;
    // The packet pointer is kept as the integer func_800CBC68 takes and returns.
    D_800FA5F0 = (s32)func_80191C5C(work, D_800FA5E8->ot, 2, (func_80191C5C_prim *)D_800FA5F0);
    func_800B36B8(sizeof(func_80191C5C_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 26) * 2;
}

static s32 func_80197494(D_801A9F3C_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    if (arg0->unkE > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unkE--;
    } else {
        rot.vx = 0;
        rot.vy = arg0->unk18;
        rot.vz = 0;
        RotMatrixYXZ(&rot, &m);
        m.t[0] = arg0->unk10.vx;
        m.t[1] = arg0->unk10.vy;
        m.t[2] = D_800FA500;
        scale.vx = arg0->unk1C;
        scale.vy = scale.vz = arg0->unk20;
        ScaleMatrix(&m, &scale);
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        prim = func_800B3698(sizeof(BattleEffectPrim));
        prim->dispatch = D_801A49A8;
        // The colour is cleared as one word; the match needs the cast.
        *(u32 *)&prim->unk08.cv = 0;
        prim->depth = 0x800;
        prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 14, D_800FA5F0);
        func_800B36B8(sizeof(BattleEffectPrim));
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unk10.vx += arg0->unk1E;
        arg0->unkC++;
        return (arg0->unkC >= 23) * 2;
    }
    return 0;
}

static void func_80197600(void) {
    D_801A9F3C_Node *task;

    task = func_800B2A84(&D_801A9F3C, func_801971CC);
    task->unkC = 0;
    task->unk18 = rand() % 4096;
    task = func_800B2A84(&D_801A9F3C, func_80197330);
    task->unkC = 0;
    task->unk10.vx = 0;
    task->unk10.vy = 0;
    task->unk10.vz = 0;
    task->unk1C = 0xB00;
    task = func_800B2A84(&D_801A9F3C, func_80197494);
    task->unkC = 0;
    task->unkE = 1;
    task->unk10.vx = -50;
    task->unk10.vy = 60;
    task->unk18 = 0;
    task->unk1C = 0xC00;
    task->unk1E = -4;
    task->unk20 = 0x500;
    task = func_800B2A84(&D_801A9F3C, func_80197494);
    task->unkC = 0;
    task->unkE = 1;
    task->unk10.vx = 90;
    task->unk10.vy = 10;
    task->unk18 = 2048;
    task->unk1C = 0x1200;
    task->unk1E = -6;
    task->unk20 = 0x700;
}

#ifdef NON_MATCHING
s32 func_80197734(D_801A9F3C_Node *arg0) {
    BattleSpritePrim *prim;
    func_80197734_work *work;
    VECTOR trans;
    s32 alive;
    s32 angle;
    s32 value;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    work = func_800B3698(sizeof(func_80197734_work));
    alive = 0;
    prim->anim = &D_8019FC48;
    prim->flags = 0;
    work->unk0.vx = 0;
    work->unk0.vy = 0;
    work->unk0.vz = 0;
    RotMatrixYXZ(&work->unk0, &work->unk8);
    work->unk8.t[0] = 0;
    work->unk8.t[1] = 0;
    work->unk8.t[2] = 40;
    CompMatrix(&D_801A9F8C, &work->unk8, &work->unk8);
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    for (i = 0; i < D_801A8CF0_COUNT; i++) {
        if (D_801A8CF0[i].unk0 & D_801A8CF0_FLAG_2) {
            gte_ldv0(&D_801A8CF0[i].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(D_801A8CF0[i].unk6);
            prim->frame = D_801A8CF0[i].unk4;
            gte_stlvl(&trans);
            gte_SetTransVector(&trans);
            // The packet pointer is kept as the integer func_800CBC68 takes and returns.
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801A8CF0[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801A8CF0[i].unk0 = 0;
                } else {
                    alive++;
                    D_801A8CF0[i].unk8.vx += D_801A8CF0[i].unk10.vx;
                    D_801A8CF0[i].unk8.vy += D_801A8CF0[i].unk10.vy;
                    D_801A8CF0[i].unk8.vz += D_801A8CF0[i].unk10.vz;
                    D_801A8CF0[i].unk10.vx -= D_801A8CF0[i].unk10.vx >> 2;
                    D_801A8CF0[i].unk10.vy -= D_801A8CF0[i].unk10.vy >> 2;
                    D_801A8CF0[i].unk10.vz -= D_801A8CF0[i].unk10.vz >> 2;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_80197734_work));
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    work = func_800B3698(sizeof(func_80197734_work));
    if (arg0->unkC >= 0 && arg0->unkC < 4) {
        for (i = 0; i < 10; i++) {
            for (j = 0; j < D_801A8CF0_COUNT; j++) {
                if (D_801A8CF0[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801A8CF0_COUNT) {
                break;
            }
            D_801A8CF0[j].unk0 = D_801A8CF0_FLAG_2;
            D_801A8CF0[j].unk4 = 0;
            D_801A8CF0[j].unk6 = rand() % 352 + 0x80;
            angle = rand() % 4096;
            value = rand() % 150 + 200;
            D_801A8CF0[j].unk8.vx = value * rcos(angle) >> 12;
            D_801A8CF0[j].unk8.vy = -(rand() % 100);
            D_801A8CF0[j].unk8.vz = value * rsin(angle) >> 12;
            value = rand() % 55 + 35;
            D_801A8CF0[j].unk10.vx = value * rcos(angle) >> 12;
            D_801A8CF0[j].unk10.vy = -(rand() % 125 + 50);
            D_801A8CF0[j].unk10.vz = value * rsin(angle) >> 12;
        }
    }
    func_800B36B8(sizeof(func_80197734_work));
    arg0->unkC++;
    if (arg0->unkC < 4 || alive != 0) {
        return 0;
    }
    return 2;
}
#else
INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80197734);
#endif

static s32 func_80197C7C(D_801A9F3C_Node *arg0) {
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
    CompMatrix(&D_801A9F8C, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801A6DE8;
    // The colour is cleared as one word; the match needs the cast.
    *(u32 *)&prim->unk08.cv = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 6) {
        prim->depth = (arg0->unkC - 6) * 682;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk20 += arg0->unk22;
    arg0->unk22 -= arg0->unk22 / 4;
    arg0->unkC++;
    return (arg0->unkC >= 12) * 2;
}

static s32 func_80197E1C(D_801A9F3C_Node *arg0) {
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
    CompMatrix(&D_801A9F8C, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801A6DE8;
    // The colour is cleared as one word; the match needs the cast.
    *(u32 *)&prim->unk08.cv = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 4) {
        prim->depth = (arg0->unkC - 4) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 4;
    arg0->unkC++;
    return (arg0->unkC >= 12) * 2;
}

static void func_80197FA0(void) {
    D_801A9F3C_Node *task;

    task = func_800B2A84(&D_801A9F3C, func_80197C7C);
    task->unkC = 0;
    task->unk10.vx = 0;
    task->unk10.vy = 0;
    task->unk10.vz = 40;
    task->unk18 = rand() % 4096;
    task->unk1C = 0xE00;
    task->unk20 = task->unk22 = 0x555;
    task = func_800B2A84(&D_801A9F3C, func_80197E1C);
    task->unkC = 0;
    task->unk10.vx = 0;
    task->unk10.vy = 0;
    task->unk10.vz = 40;
    task->unk18 = rand() % 4096;
    task->unk1C = task->unk1E = 0x500;
    task->unk20 = 0x200;
}

#ifdef NON_MATCHING
s32 func_80198090(D_801A9F3C_Node *arg0) {
    BattleSpritePrim *prim;
    func_80197734_work *work;
    VECTOR trans;
    s32 alive;
    s32 angle;
    s32 value;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    work = func_800B3698(sizeof(func_80197734_work));
    alive = 0;
    prim->anim = &D_8019F580;
    prim->flags = 0;
    work->unk0.vx = 0;
    work->unk0.vy = 0;
    work->unk0.vz = 0;
    RotMatrixYXZ(&work->unk0, &work->unk8);
    work->unk8.t[0] = 0;
    work->unk8.t[1] = -40;
    work->unk8.t[2] = 40;
    CompMatrix(&D_801A9F8C, &work->unk8, &work->unk8);
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    for (i = 0; i < D_801A8CF4_COUNT; i++) {
        if (D_801A8CF4[i].unk0 & D_801A8CF0_FLAG_2) {
            gte_ldv0(&D_801A8CF4[i].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(D_801A8CF4[i].unk6);
            prim->frame = D_801A8CF4[i].unk4;
            gte_stlvl(&trans);
            gte_SetTransVector(&trans);
            // The packet pointer is kept as the integer func_800CBC68 takes and returns.
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801A8CF4[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801A8CF4[i].unk0 = 0;
                } else {
                    alive++;
                    D_801A8CF4[i].unk8.vx += D_801A8CF4[i].unk10.vx;
                    D_801A8CF4[i].unk8.vz += D_801A8CF4[i].unk10.vz;
                    D_801A8CF4[i].unk10.vx -= D_801A8CF4[i].unk10.vx >> 3;
                    D_801A8CF4[i].unk10.vz -= D_801A8CF4[i].unk10.vz >> 3;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_80197734_work));
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    work = func_800B3698(sizeof(func_80197734_work));
    if (arg0->unkC >= 0 && arg0->unkC < 2) {
        for (i = 0; i < 12; i++) {
            for (j = 0; j < D_801A8CF4_COUNT; j++) {
                if (D_801A8CF4[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801A8CF4_COUNT) {
                break;
            }
            D_801A8CF4[j].unk0 = D_801A8CF0_FLAG_2;
            D_801A8CF4[j].unk4 = 0;
            D_801A8CF4[j].unk6 = rand() % 640 + 0x600;
            angle = rand() % 4096;
            value = rand() % 60 + 170;
            D_801A8CF4[j].unk8.vx = value * rcos(angle) >> 12;
            D_801A8CF4[j].unk8.vy = 0;
            D_801A8CF4[j].unk8.vz = value * rsin(angle) >> 12;
            value = rand() % 20 + 15;
            D_801A8CF4[j].unk10.vx = value * rcos(angle) >> 12;
            D_801A8CF4[j].unk10.vz = value * rsin(angle) >> 12;
        }
    }
    func_800B36B8(sizeof(func_80197734_work));
    arg0->unkC++;
    if (arg0->unkC < 4 || alive != 0) {
        return 0;
    }
    return 2;
}
#else
INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80198090);
#endif

#ifdef NON_MATCHING
s32 func_80198514(D_801A9F3C_Node *arg0) {
    BattleSpritePrim *prim;
    func_80197734_work *work;
    VECTOR trans;
    s32 alive;
    s32 value;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    work = func_800B3698(sizeof(func_80197734_work));
    alive = 0;
    prim->anim = &D_8019F580;
    prim->flags = 4;
    // The colour is written as one word; the match needs the cast.
    *(u32 *)&prim->colour = 0x404040;
    work->unk0.vx = 0;
    work->unk0.vy = 0;
    work->unk0.vz = 0;
    RotMatrixYXZ(&work->unk0, &work->unk8);
    func_800B3960(&D_801A9FAC, 240, 0, &work->unk0);
    work->unk8.t[0] = work->unk0.vx;
    work->unk8.t[1] = work->unk0.vy + 20;
    work->unk8.t[2] = work->unk0.vz - 50;
    CompMatrix(&D_801A9F8C, &work->unk8, &work->unk8);
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    for (i = 0; i < D_801A8CF0_COUNT; i++) {
        if (D_801A8CF0[i].unk0 & D_801A8CF0_FLAG_4) {
            gte_ldv0(&D_801A8CF0[i].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(D_801A8CF0[i].unk6);
            prim->frame = D_801A8CF0[i].unk4;
            gte_stlvl(&trans);
            gte_SetTransVector(&trans);
            // The packet pointer is kept as the integer func_800CBC68 takes and returns.
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801A8CF0[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801A8CF0[i].unk0 = 0;
                } else {
                    alive++;
                    D_801A8CF0[i].unk6 += D_801A8CF0[i].unk6 >> 5;
                    D_801A8CF0[i].unk8.vx += D_801A8CF0[i].unk10.vx;
                    D_801A8CF0[i].unk8.vy += D_801A8CF0[i].unk10.vy;
                    D_801A8CF0[i].unk8.vz += D_801A8CF0[i].unk10.vz;
                    D_801A8CF0[i].unk10.vx -= D_801A8CF0[i].unk10.vx >> 3;
                    D_801A8CF0[i].unk10.vy -= D_801A8CF0[i].unk10.vy >> 3;
                    D_801A8CF0[i].unk10.vz -= D_801A8CF0[i].unk10.vz >> 3;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_80197734_work));
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    work = func_800B3698(sizeof(func_80197734_work));
    if (arg0->unkC >= 0 && arg0->unkC < 8) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < D_801A8CF0_COUNT; j++) {
                if (D_801A8CF0[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801A8CF0_COUNT) {
                break;
            }
            D_801A8CF0[j].unk0 = D_801A8CF0_FLAG_4;
            D_801A8CF0[j].unk4 = 0;
            D_801A8CF0[j].unk6 = rand() % 128 + 0x200;
            D_801A8CF0[j].unk8.vx = rand() % 10 - 5;
            D_801A8CF0[j].unk8.vy = rand() % 10 - 5;
            D_801A8CF0[j].unk8.vz = rand() % 10 - 5;
            value = rand() % 8 + 15;
            work->unk28.vx = rand() % 512 - 0x100;
            work->unk28.vy = rand() % 1024 - 0x180;
            work->unk28.vz = -(rand() % 512 + 0xE00);
            VectorNormal(&work->unk28, &work->unk28);
            D_801A8CF0[j].unk10.vx = value * work->unk28.vx >> 12;
            D_801A8CF0[j].unk10.vy = value * work->unk28.vy >> 12;
            D_801A8CF0[j].unk10.vz = value * work->unk28.vz >> 12;
        }
    }
    func_800B36B8(sizeof(func_80197734_work));
    arg0->unkC++;
    if (arg0->unkC < 4 || alive != 0) {
        return 0;
    }
    return 2;
}
#else
INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80198514);
#endif

static s32 func_80198A98(D_801A9F3C_Node *arg0) {
    s32 level;

    if (arg0->unkE > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unkE--;
    } else {
        level = arg0->unkC > 0 ? (arg0->unkC - 1) * 12 : 0;
        *(u32 *)&D_801A9FAC.unk028.cv = level | (level << 8) | (level << 16);
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            arg0->unkC++;
            if (arg0->unkC >= 11) {
                *(u32 *)&D_801A9FAC.unk028.cv = 0x808080;
                return 2;
            }
        }
    }
    return 0;
}

static void func_80198B58(u8 arg0, u8 arg1, u8 arg2, s32 arg3) {
    func_80198B58_prim *prim;
    u32 colour;
    u32 corner;
    u32 size;
    s32 i;

    colour = arg0 | (arg1 << 8) | (arg2 << 16) | EFFECT_PRIM_CODE(0x62);
    corner = 0;
    size = (8 << 16) | 160;
    prim = (func_80198B58_prim *)D_800FA5F0; // the packet pointer is kept as the integer func_800CBC68 takes and returns
    for (i = 0; i < 27; i++) {
        setlen(prim, 3);
        prim->unk4 = colour;
        prim->unk8 = corner;
        prim->unkC = size;
        addPrim(&D_800FA5E8->ot[arg3], prim);
        prim++;
        setlen(prim, 3);
        prim->unk4 = colour;
        prim->unk8 = corner | 160;
        prim->unkC = size;
        addPrim(&D_800FA5E8->ot[arg3], prim);
        prim++;
        corner += 8 << 16;
    }
    D_800FA5F0 = (s32)prim;
}

static s32 func_80198C70(D_801A9F3C_Node *arg0) {
    SVECTOR pos;
    VECTOR dir;
    s32 otz;
    s32 level;
    s32 frame;
    s32 length;
    s16 lengths;
    s32 peak;

    dir.vx = D_800E3D78.vx - D_800E3D70.vx;
    dir.vy = D_800E3D78.vy - D_800E3D70.vy;
    dir.vz = D_800E3D78.vz - D_800E3D70.vz;
    VectorNormal(&dir, &dir);
    pos = D_800E3D78;
    pos.vx += dir.vx * 200 >> 12;
    pos.vy += dir.vy * 200 >> 12;
    pos.vz += dir.vz * 200 >> 12;
    gte_ldv0(&pos);
    gte_rtps();
    gte_stotz(&otz);
    // Each test below takes off the length of the phase before it, so frame counts from the start of its own phase.
    lengths = arg0->unkE;
    frame = arg0->unkC;
    peak = arg0->unk1C;
    length = lengths & 0xF;
    if (frame < length) {
        level = peak / length * frame;
    } else {
        frame -= length;
        length = (lengths >> 4) & 0xF;
        if (frame < length) {
            level = peak;
        } else {
            frame -= length;
            length = (lengths >> 8) & 0xF;
            level = -1;
            if (frame < length) {
                level = peak - peak / length * frame;
            }
        }
    }
    if (level >= 0) {
        func_80198B58(level, level, level, otz);
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (level < 0) * 2;
}

static s32 func_80198EB8(D_801A9F3C_Node *arg0) {
    SVECTOR rot;
    SVECTOR pos;
    MATRIX m;
    VECTOR scale;
    VECTOR dir;
    BattleEffectPrim *prim;
    SVECTOR *from;
    SVECTOR *to;
    SVECTOR *out;
    s32 ratio;
    s32 i;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    scale.vx = arg0->unk1C;
    scale.vy = scale.vz = arg0->unk20;
    ScaleMatrix(&m, &scale);
    dir.vx = D_800E3D78.vx - D_800E3D70.vx;
    dir.vy = D_800E3D78.vy - D_800E3D70.vy;
    dir.vz = D_800E3D78.vz - D_800E3D70.vz;
    VectorNormal(&dir, &dir);
    pos = D_800E3D78;
    pos.vx += dir.vx * 200 >> 13;
    pos.vy += dir.vy * 200 >> 13;
    pos.vz += dir.vz * 200 >> 13;
    ApplyMatrixSV(&D_800F02C8, &pos, &pos);
    m.t[0] = pos.vx + D_800F02C8.t[0];
    m.t[1] = pos.vy + D_800F02C8.t[1];
    m.t[2] = pos.vz + D_800F02C8.t[2];
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801A3580;
    // The colour is cleared as one word; the match needs the cast.
    *(u32 *)&prim->unk08.cv = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    if (arg0->unkC >= 6) {
        prim->depth = (arg0->unkC - 6) * 682;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    ratio = rsin((arg0->unkC << 10) / 12);
    // The vertices follow the two words at the start of D_801A3580.
    from = (SVECTOR *)&D_801A3580[2];
    to = D_801A4300;
    out = (SVECTOR *)D_801A8D38;
    for (i = 0; i < 126; i++, from++, to++, out++) {
        out->vx = from->vx + ((to->vx - from->vx) * ratio >> 12);
        out->vy = from->vy + ((to->vy - from->vy) * ratio >> 12);
        out->vz = from->vz + ((to->vz - from->vz) * ratio >> 12);
    }
    prim->unk04 = (s32 *)D_801A8D38;
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 12) * 2;
}

static void func_8019924C(void) {
    D_801A9F3C_Node *task;

    task = func_800B2A84(&D_801A9F3C, func_80198A98);
    task->unkC = 0;
    task->unkE = 0;
    task = func_800B2A84(&D_801A9F3C, func_80198C70);
    task->unkC = 0;
    task->unkE = 0xA10;
    task->unk1C = 0xFF;
    task = func_800B2A84(&D_801A9F3C, func_80198EB8);
    task->unkC = 0;
    task->unk1C = 0x400;
    task->unk20 = 0x400;
}

#ifdef NON_MATCHING
s32 func_801992DC(D_801A9F3C_Node *arg0) {
    BattleSpritePrim *prim;
    func_801992DC_work *work;
    func_800C71D8_arg1 *points;
    VECTOR trans;
    s32 count;
    s32 alive;
    s32 value;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    work = func_800B3698(sizeof(func_801992DC_work));
    func_800B3960(&D_801A9FAC, 40, 0, &work->unk0);
    func_800B3960(&D_801A9FAC, 40, ONE, &work->unk8);
    work->unk0.vx = work->unk8.vx - work->unk0.vx;
    work->unk0.vy = work->unk8.vy - work->unk0.vy;
    work->unk0.vz = work->unk8.vz - work->unk0.vz;
    VectorNormalSS(&work->unk0, &work->unk0);
    ApplyMatrixSV(&D_801A9F6C, &work->unk0, &work->unk0);
    i = arg0->unkC % D_801AA33C_COUNT;
    D_801AA33C[i].unk0 = 1;
    D_801AA33C[i].unk4 = work->unk8;
    D_801AA33C[i].unkC = work->unk0;
    for (count = 0; count < D_801AA33C_COUNT; count++) {
        if (D_801AA33C[i].unk0 == 0) {
            break;
        }
        D_801AA4DC[count] = D_801AA33C[i].unk4;
        D_801AA53C[count] = D_801AA33C[i].unkC;
        i--;
        if (i < 0) {
            i = D_801AA33C_COUNT - 1;
        }
    }
    prim->anim = &D_8019F580;
    prim->flags = 12;
    // The colour is written as one word; the match needs the cast.
    *(u32 *)&prim->colour = 0x404040;
    alive = 0;
    work->unk10 = D_801A9F8C;
    gte_SetLightMatrix(&work->unk10);
    gte_func_801ABBD8_ldbk(&work->unk10);
    for (i = 0; i < D_801A8CF8_COUNT; i++) {
        if (D_801A8CF8[i].unk0 & D_801A8CF0_FLAG_1) {
            gte_ldv0(&D_801A8CF8[i].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(D_801A8CF8[i].unk6);
            prim->frame = D_801A8CF8[i].unk4;
            gte_stlvl(&trans);
            gte_SetTransVector(&trans);
            // The packet pointer is kept as the integer func_800CBC68 takes and returns.
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801A8CF8[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801A8CF8[i].unk0 = 0;
                } else {
                    alive++;
                    D_801A8CF8[i].unk6 += D_801A8CF8[i].unk6 >> 5;
                    D_801A8CF8[i].unk8.vx += D_801A8CF8[i].unk10.vx;
                    D_801A8CF8[i].unk8.vy += D_801A8CF8[i].unk10.vy;
                    D_801A8CF8[i].unk8.vz += D_801A8CF8[i].unk10.vz;
                    D_801A8CF8[i].unk10.vx -= D_801A8CF8[i].unk10.vx >> 3;
                    D_801A8CF8[i].unk10.vy -= D_801A8CF8[i].unk10.vy >> 3;
                    D_801A8CF8[i].unk10.vz -= D_801A8CF8[i].unk10.vz >> 3;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_801992DC_work));
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 12 && count >= 2) {
        points = func_800B3698(sizeof(func_800C71D8_arg1));
        func_800C7134(count, D_801AA4DC, points->unk0);
        for (i = 0; i < 6; i++) {
            func_800C71D8(count, points, &D_801AA59C[i], (i << 12) / 5);
        }
        func_800C7134(count, D_801AA53C, points->unk0);
        for (i = 0; i < 6; i++) {
            func_800C71D8(count, points, &D_801AA69C[i], (i << 12) / 5);
        }
        func_800B36B8(sizeof(func_800C71D8_arg1));
        for (i = 0; i < 5; i++) {
            for (j = 0; j < D_801A8CF8_COUNT; j++) {
                if (D_801A8CF8[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801A8CF8_COUNT) {
                break;
            }
            D_801A8CF8[j].unk0 = D_801A8CF0_FLAG_1;
            D_801A8CF8[j].unk4 = 0;
            D_801A8CF8[j].unk6 = rand() % 1152 + 0x380;
            D_801A8CF8[j].unk8 = D_801AA59C[i];
            D_801A8CF8[j].unk8.vx += rand() % 10 - 5;
            D_801A8CF8[j].unk8.vy += rand() % 10 - 5;
            D_801A8CF8[j].unk8.vz += rand() % 10 - 5;
            value = rand() % 15 + 25;
            D_801A8CF8[j].unk10.vx = (value * D_801AA69C[i].vx >> 12) + (rand() % 10 - 5);
            D_801A8CF8[j].unk10.vy = (value * D_801AA69C[i].vy >> 12) + (rand() % 10 - 5);
            D_801A8CF8[j].unk10.vz = (value * D_801AA69C[i].vz >> 12) + (rand() % 10 - 5);
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || alive != 0) {
        return 0;
    }
    return 2;
}
#else
INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_801992DC);
#endif

static void func_80199B7C(void) {
    D_801A9F3C_Node *task;
    s32 i;

    task = func_800B2A84(&D_801A9F3C, func_801992DC);
    task->unkC = 0;
    for (i = 0; i < D_801AA33C_COUNT; i++) {
        D_801AA33C[i].unk0 = 0;
    }
}

#ifdef NON_MATCHING
s32 func_80199BCC(D_801A9F3C_Node *arg0) {
    BattleSpritePrim *prim;
    func_801992DC_work *work;
    func_800C71D8_arg1 *points;
    D_801AA33C_Struct *pool;
    VECTOR trans;
    s32 count;
    s32 alive;
    s32 value;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    work = func_800B3698(sizeof(func_801992DC_work));
    pool = D_801A8D2C[arg0->unk18];
    func_800B3960(&D_801A9FAC, arg0->unkE, 0, &work->unk0);
    func_800B3960(&D_801A9FAC, arg0->unkE, ONE, &work->unk8);
    work->unk0.vx = work->unk8.vx - work->unk0.vx;
    work->unk0.vy = work->unk8.vy - work->unk0.vy;
    work->unk0.vz = work->unk8.vz - work->unk0.vz;
    VectorNormalSS(&work->unk0, &work->unk0);
    ApplyMatrixSV(&D_801A9F6C, &work->unk0, &work->unk0);
    i = arg0->unkC % D_801AA33C_COUNT;
    pool[i].unk0 = 1;
    pool[i].unk4 = work->unk8;
    pool[i].unkC = work->unk0;
    for (count = 0; count < D_801AA33C_COUNT; count++) {
        if (pool[i].unk0 == 0) {
            break;
        }
        D_801AA4DC[count] = pool[i].unk4;
        D_801AA53C[count] = pool[i].unkC;
        i--;
        if (i < 0) {
            i = D_801AA33C_COUNT - 1;
        }
    }
    prim->anim = &D_8019FA9C;
    prim->flags = 12;
    // The colour is written as one word; the match needs the cast.
    *(u32 *)&prim->colour = 0x202020;
    alive = 0;
    work->unk10 = D_801A9F8C;
    gte_SetLightMatrix(&work->unk10);
    gte_func_801ABBD8_ldbk(&work->unk10);
    for (i = 0; i < D_801A8CF8_COUNT; i++) {
        if (D_801A8CF8[i].unk0 & D_801A8CF0_FLAG_2) {
            gte_ldv0(&D_801A8CF8[i].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(D_801A8CF8[i].unk6);
            prim->frame = D_801A8CF8[i].unk4;
            gte_stlvl(&trans);
            gte_SetTransVector(&trans);
            // The packet pointer is kept as the integer func_800CBC68 takes and returns.
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801A8CF8[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801A8CF8[i].unk0 = 0;
                } else {
                    alive++;
                    D_801A8CF8[i].unk6 += D_801A8CF8[i].unk6 >> 6;
                    D_801A8CF8[i].unk8.vx += D_801A8CF8[i].unk10.vx;
                    D_801A8CF8[i].unk8.vy += D_801A8CF8[i].unk10.vy;
                    D_801A8CF8[i].unk8.vz += D_801A8CF8[i].unk10.vz;
                    D_801A8CF8[i].unk10.vx -= D_801A8CF8[i].unk10.vx >> 3;
                    D_801A8CF8[i].unk10.vy -= D_801A8CF8[i].unk10.vy >> 3;
                    D_801A8CF8[i].unk10.vz -= D_801A8CF8[i].unk10.vz >> 3;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_801992DC_work));
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 12 && count >= 2) {
        points = func_800B3698(sizeof(func_800C71D8_arg1));
        func_800C7134(count, D_801AA4DC, points->unk0);
        for (i = 0; i < 4; i++) {
            func_800C71D8(count, points, &D_801AA59C[i], (i << 12) / 3);
        }
        func_800C7134(count, D_801AA53C, points->unk0);
        for (i = 0; i < 4; i++) {
            func_800C71D8(count, points, &D_801AA69C[i], (i << 12) / 3);
        }
        func_800B36B8(sizeof(func_800C71D8_arg1));
        for (i = 0; i < 3; i++) {
            for (j = 0; j < D_801A8CF8_COUNT; j++) {
                if (D_801A8CF8[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801A8CF8_COUNT) {
                break;
            }
            D_801A8CF8[j].unk0 = D_801A8CF0_FLAG_2;
            D_801A8CF8[j].unk4 = 0;
            D_801A8CF8[j].unk6 = rand() % 1024 + 0x100;
            D_801A8CF8[j].unk8 = D_801AA59C[i];
            D_801A8CF8[j].unk8.vx += rand() % 20 - 10;
            D_801A8CF8[j].unk8.vy += rand() % 20 - 10;
            D_801A8CF8[j].unk8.vz += rand() % 20 - 10;
            value = rand() % 15 + 25;
            D_801A8CF8[j].unk10.vx = (value * D_801AA69C[i].vx >> 12) + (rand() % 20 - 10);
            D_801A8CF8[j].unk10.vy = (value * D_801AA69C[i].vy >> 12) + (rand() % 20 - 10);
            D_801A8CF8[j].unk10.vz = (value * D_801AA69C[i].vz >> 12) + (rand() % 20 - 10);
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || alive != 0) {
        return 0;
    }
    return 2;
}
#else
INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80199BCC);
#endif

static void func_8019A45C(void) {
    D_801A9F3C_Node *task;
    s32 i;

    task = func_800B2A84(&D_801A9F3C, func_80199BCC);
    task->unkC = 0;
    task->unkE = 30;
    task->unk18 = 1;
    task = func_800B2A84(&D_801A9F3C, func_80199BCC);
    task->unkC = 0;
    task->unkE = 52;
    task->unk18 = 2;
    for (i = 0; i < D_801AA26C_COUNT; i++) {
        D_801AA26C[i].unk0 = 0;
    }
    for (i = 0; i < D_801AA33C_COUNT; i++) {
        D_801AA33C[i].unk0 = 0;
        D_801AA40C[i].unk0 = 0;
    }
}

static s32 func_8019A52C(D_801A9F3C_Node *arg0) {
    SVECTOR pos;
    MATRIX m;
    MATRIX joint;
    VECTOR scale;
    s32 otz;
    s32 otz2;
    s32 nearest;
    BattleEffectPrim *prim;

    if (!(D_801A9FAC.unk07C & 4)) {
        return 2;
    }
    pos.vx = 1024;
    pos.vy = 0;
    pos.vz = 2048;
    RotMatrixYXZ(&pos, &m);
    m.t[0] = 0;
    m.t[1] = 0;
    m.t[2] = 0;
    scale.vx = scale.vy = scale.vz = 0x1A00;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_801A9FAC.mtx, &D_801AA24C, &joint);
    MulMatrix2(&joint, &m);
    pos.vx = 0;
    pos.vy = 0;
    pos.vz = 0;
    ApplyMatrixLV(&joint, (VECTOR *)m.t, (VECTOR *)m.t);
    m.t[0] += joint.t[0];
    m.t[1] += joint.t[1];
    m.t[2] += joint.t[2];
    pos.vx = 0;
    pos.vy = 1000;
    pos.vz = -1000;
    ApplyMatrixSV(&m, &pos, &D_801AA79C);
    D_801AA79C.vx += m.t[0];
    D_801AA79C.vy += m.t[1];
    D_801AA79C.vz += m.t[2];
    pos.vx = 0;
    pos.vy = 6200;
    pos.vz = 600;
    ApplyMatrixSV(&m, &pos, &D_801AA7A4);
    D_801AA7A4.vx += m.t[0];
    D_801AA7A4.vy += m.t[1];
    D_801AA7A4.vz += m.t[2];
    CompMatrix(&D_801A9F8C, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    gte_ldv0(&D_801AA79C);
    gte_rtps();
    gte_stsxy(&pos);
    gte_stotz(&otz);
    gte_ldv0(&D_801AA7A4);
    gte_rtps();
    gte_stsxy(&pos);
    gte_stotz(&otz2);
    nearest = otz;
    if (otz2 < nearest) {
        nearest = otz2;
    }
    otz = nearest;
    otz = otz / 4 - 8;
    if (otz < 0) {
        otz = 0;
    }
    if (arg0->unkC > 0) {
        prim = func_800B3698(sizeof(BattleEffectPrim));
        prim->dispatch = D_801A77D0;
        // The colour is cleared as one word; the match needs the cast.
        *(u32 *)&prim->unk08.cv = 0;
        prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
        D_800FA5F0 = func_800CBC68(prim, &D_800FA5E8->ot[otz - 17], 14, D_800FA5F0);
        func_800B36B8(sizeof(BattleEffectPrim));
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    D_801AA24C = D_801A9FAC.unk060.mesh->skeleton->joints[59].mtx;
    arg0->unkC++;
    return 0;
}

#ifdef NON_MATCHING
s32 func_8019A8A0(D_801A9F3C_Node *arg0) {
    func_8019A8A0_work *work;
    func_800C71D8_arg1 *points;
    POLY_G4 *prim;
    POLY_G4 *next;
    s32 count;
    s32 ratio;
    s32 i;

    work = func_800B3698(sizeof(func_8019A8A0_work));
    i = D_801A8CFC[arg0->unkC];
    work->unk30.vx = D_801AA7A4.vx - D_801AA79C.vx;
    work->unk30.vy = D_801AA7A4.vy - D_801AA79C.vy;
    work->unk30.vz = D_801AA7A4.vz - D_801AA79C.vz;
    count = SquareRoot0(VectorNormal(&work->unk30, &work->unk30)) * i >> 12;
    work->unk28.vx = D_801AA79C.vx + (count * work->unk30.vx >> 12);
    work->unk28.vy = D_801AA79C.vy + (count * work->unk30.vy >> 12);
    work->unk28.vz = D_801AA79C.vz + (count * work->unk30.vz >> 12);
    i = arg0->unkC % D_801AA26C_COUNT;
    D_801AA26C[i].unk0 = 1;
    D_801AA26C[i].unk4 = D_801AA79C;
    D_801AA26C[i].unkC = work->unk28;
    for (count = 0; count < D_801AA26C_COUNT; count++) {
        if (D_801AA26C[i].unk0 == 0) {
            break;
        }
        D_801AA4DC[count] = D_801AA26C[i].unk4;
        D_801AA53C[count] = count != 0 ? D_801AA26C[i].unkC : D_801AA7A4;
        i--;
        if (i < 0) {
            i = D_801AA26C_COUNT - 1;
        }
    }
    if (count >= 2) {
        points = func_800B3698(sizeof(func_800C71D8_arg1));
        func_800C7134(count, D_801AA4DC, points->unk0);
        for (i = 0; i < 32; i++) {
            func_800C71D8(count, points, &D_801AA59C[i], (i << 12) / 31);
        }
        func_800C7134(count, D_801AA53C, points->unk0);
        for (i = 0; i < 32; i++) {
            func_800C71D8(count, points, &D_801AA69C[i], (i << 12) / 31);
        }
        func_800B36B8(sizeof(func_800C71D8_arg1));
        SetRotMatrix(&D_801A9F8C);
        SetTransMatrix(&D_801A9F8C);
        SetFarColor(0, 0, 0);
        prim = (POLY_G4 *)D_800FA5F0; // the packet pointer is kept as the integer func_800CBC68 takes and returns
        next = prim + 1;
        work->unk1C.word = work->unk14.word = 0x3A903030;
        for (i = 0; i < 30; i++) {
            work->unk10 = work->unk14.word;
            prim->tag = EFFECT_PRIM_TAG(POLY_G4);
            gte_ldv3(&D_801AA59C[i], &D_801AA59C[i + 1], &D_801AA69C[i]);
            gte_rtpt();
            gte_stflg(&work->unkC);
            if (!(work->unkC & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_ldv0(&D_801AA69C[i + 1]);
                gte_rtps();
                ratio = (i << 12) / 30;
                gte_stsxy(&prim->x3);
                gte_avsz4();
                gte_stotz(&work->unk8);
                gte_lddp(ratio);
                gte_ldrgb(&work->unk1C.cv);
                gte_dpcs();
                gte_strgb(&work->unk14.cv);
                // Each colour with its code, and each corner's x and y, is copied as one word.
                *(u32 *)&prim->r0 = *(u32 *)&prim->r2 = work->unk10;
                *(u32 *)&prim->r1 = *(u32 *)&prim->r3 = work->unk14.word;
                addPrim(&D_800FA5E8->ot[work->unk8 >> 2], prim);
                next->tag = EFFECT_PRIM_TAG(POLY_G4);
                *(u32 *)&next->r0 = *(u32 *)&next->r1 = EFFECT_PRIM_CODE(0x3A);
                *(u32 *)&next->r2 = work->unk10;
                *(u32 *)&next->r3 = work->unk14.word;
                *(u32 *)&next->x0 = *(u32 *)&prim->x0;
                *(u32 *)&next->x1 = *(u32 *)&prim->x1;
                *(u32 *)&next->x2 = *(u32 *)&prim->x2;
                *(u32 *)&next->x3 = *(u32 *)&prim->x3;
                addPrim(&D_800FA5E8->ot[work->unk8 >> 2], next);
                prim += 2;
                next += 2;
            }
        }
        D_800FA5F0 = (s32)next;
    }
    func_800B36B8(sizeof(func_8019A8A0_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 6) * 2;
}
#else
INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019A8A0);
#endif

static void func_8019AF0C(void) {
    D_801A9F3C_Node *task;
    s32 i;

    task = func_800B2A84(&D_801A9F3C, func_8019A8A0);
    task->unkC = 0;
    for (i = 0; i < D_801AA26C_COUNT; i++) {
        D_801AA26C[i].unk0 = 0;
    }
}

static s32 func_8019AF5C(D_801A9F3C_Node *arg0) {
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC < arg0->unkE) {
        return 0;
    }
    D_800EF2D0[arg0->unk18].flags &= ~BATTLE_SLOT_FLAG_UNK08;
    D_800EF2D0[arg0->unk18].flags |= arg0->unk1A;
    return 2;
}

static void func_8019B00C(s32 arg0) {
    D_801A9F3C_Node *task;
    s32 index;
    s32 i;

    for (i = 0; i < D_801A90EC->anims->unk010; i++) {
        index = D_801A90EC->anims->parts[i].half[0].unk0;
        task = func_800B2A84(&D_801A9F3C, func_8019AF5C);
        task->unkC = 0;
        task->unkE = arg0;
        task->unk18 = index;
        task->unk1A = D_800EF2D0[index].flags & BATTLE_SLOT_FLAG_UNK08;
        D_800EF2D0[index].flags |= BATTLE_SLOT_FLAG_UNK08;
    }
}

static s32 func_8019B110(D_801A9F3C_Node *arg0) {
    SVECTOR rot;
    SVECTOR unused;
    MATRIX m;
    MATRIX turn;
    VECTOR scale;
    VECTOR dir;
    VECTOR axis;
    func_80191C5C_arg0 *work;
    u32 *ot;

    dir.vx = D_801AA994.vx - arg0->unk10.vx;
    dir.vy = D_801AA994.vy - arg0->unk10.vy;
    dir.vz = D_801AA994.vz - arg0->unk10.vz;
    VectorNormal(&dir, &dir);
    func_800C6F88(func_800C6EAC(&D_801A8DC4, &dir, &axis), &turn, &axis);
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &m);
    MulMatrix2(&turn, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = arg0->unk1C;
    scale.vz = arg0->unk20;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    work = func_800B3698(sizeof(func_80191C5C_arg0));
    work->unk0 = D_801A0430;
    *(u32 *)&work->unk8 = 0;
    work->unk20 = 0x33;
    work->unk18.x = 0;
    work->unk18.y = 0;
    work->unk18.w = 64;
    work->unk18.h = 128;
    work->unk10 = 0;
    work->unk14 = arg0->unkC * 16;
    work->unk24 = D_801A8E14[arg0->unkC % 8];
    if (arg0->unkC >= 6) {
        work->unkC = (arg0->unkC - 6) * 682;
        work->unk20 |= 0xC0;
    }
    ot = D_800FA5E8->ot;
    // The packet pointer is kept as the integer func_800CBC68 takes and returns.
    D_800FA5F0 = (s32)func_80191C5C(work, ot, 2, (func_80191C5C_prim *)D_800FA5F0);
    func_800B36B8(sizeof(func_80191C5C_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 12) * 2;
}

static s32 func_8019B37C(D_801A9F3C_Node *arg0) {
    SVECTOR rot;
    SVECTOR unused;
    MATRIX m;
    MATRIX turn;
    VECTOR scale;
    VECTOR dir;
    VECTOR axis;
    func_80191C5C_arg0 *work;
    u32 *ot;

    dir.vx = D_801AA994.vx - D_801AA99C.vx;
    dir.vy = D_801AA994.vy - D_801AA99C.vy;
    dir.vz = D_801AA994.vz - D_801AA99C.vz;
    VectorNormal(&dir, &dir);
    func_800C6F88(func_800C6EAC(&D_801A8DC4, &dir, &axis), &turn, &axis);
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &m);
    MulMatrix2(&turn, &m);
    m.t[0] = D_801AA99C.vx;
    m.t[1] = D_801AA99C.vy;
    m.t[2] = D_801AA99C.vz;
    scale.vx = scale.vy = arg0->unk1C;
    scale.vz = arg0->unk20;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    work = func_800B3698(sizeof(func_80191C5C_arg0));
    work->unk0 = D_801A1CD8;
    *(u32 *)&work->unk8 = 0;
    work->unk20 = 0x33;
    work->unk18.x = 0;
    work->unk18.y = 0;
    work->unk18.w = 64;
    work->unk18.h = 128;
    work->unk10 = 0;
    work->unk14 = arg0->unkC * 16;
    work->unk24 = D_801A8E34[arg0->unkC % 8];
    if (arg0->unkC >= 7) {
        work->unkC = (arg0->unkC - 7) * 1024;
        work->unk20 |= 0xC0;
    }
    ot = D_800FA5E8->ot;
    // The packet pointer is kept as the integer func_800CBC68 takes and returns.
    D_800FA5F0 = (s32)func_80191C5C(work, ot, 2, (func_80191C5C_prim *)D_800FA5F0);
    func_800B36B8(sizeof(func_80191C5C_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 11) * 2;
}

static s32 func_8019B5D8(D_801A9F3C_Node *arg0) {
    SVECTOR rot;
    SVECTOR unused;
    MATRIX m;
    MATRIX turn;
    VECTOR scale;
    VECTOR dir;
    VECTOR axis;
    func_80191C5C_arg0 *work;
    u32 *ot;

    dir.vx = D_801AA994.vx - D_801AA99C.vx;
    dir.vy = D_801AA994.vy - D_801AA99C.vy;
    dir.vz = D_801AA994.vz - D_801AA99C.vz;
    VectorNormal(&dir, &dir);
    func_800C6F88(func_800C6EAC(&D_801A8DC4, &dir, &axis), &turn, &axis);
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &m);
    MulMatrix2(&turn, &m);
    m.t[0] = D_801AA99C.vx;
    m.t[1] = D_801AA99C.vy;
    m.t[2] = D_801AA99C.vz;
    scale.vx = scale.vy = arg0->unk1C;
    scale.vz = arg0->unk20;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    work = func_800B3698(sizeof(func_80191C5C_arg0));
    work->unk0 = D_801A0430;
    *(u32 *)&work->unk8 = 0;
    work->unk20 = 0x33;
    work->unk18.x = 0;
    work->unk18.y = 0;
    work->unk18.w = 64;
    work->unk18.h = 128;
    work->unk10 = 0;
    work->unk14 = arg0->unkC * 16;
    work->unk24 = D_801A8E14[arg0->unkC % 8];
    if (arg0->unkC >= 8) {
        work->unkC = (arg0->unkC - 8) * 1024;
        work->unk20 |= 0xC0;
    }
    ot = D_800FA5E8->ot;
    // The packet pointer is kept as the integer func_800CBC68 takes and returns.
    D_800FA5F0 = (s32)func_80191C5C(work, ot, 2, (func_80191C5C_prim *)D_800FA5F0);
    func_800B36B8(sizeof(func_80191C5C_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 12) * 2;
}

static void func_8019B834(void) {
    D_801A9F3C_Node *task;

    task = func_800B2A84(&D_801A9F3C, func_8019B110);
    task->unkC = 0;
    func_800C6DEC(&D_800EF2D0[D_801A90F0], &task->unk10);
    task->unk18 = rand() % 4096;
    task->unk1C = 0x1000;
    task->unk20 = 0x1E00;
}

static void func_8019B8D8(void) {
    D_801A9F3C_Node *task;

    task = func_800B2A84(&D_801A9F3C, func_8019B37C);
    task->unkC = 0;
    task->unk18 = rand() % 4096;
    task->unk1C = 0x600;
    task->unk20 = 0xA00;
}

static void func_8019B948(void) {
    D_801A9F3C_Node *task;

    task = func_800B2A84(&D_801A9F3C, func_8019B5D8);
    task->unkC = 0;
    task->unk18 = rand() % 4096;
    task->unk1C = 0x800;
    task->unk20 = 0x1000;
}

static s32 func_8019B9B8(D_801A9F3C_Node *arg0) {
    func_8019B9B8_work *work;
    BattleSpritePrim *prim;
    D_801A8CF0_Struct *pool;
    D_801A8CF0_Struct *part;
    s32 alive;
    s32 value;
    s32 sign;
    s32 i;
    s32 j;

    pool = D_801A8CF8;
    work = func_800B3698(sizeof(func_8019B9B8_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 7) {
        work->unk0 = arg0->unk10;
        sign = work->unk0.vx >= 0 ? 1 : -1;
        for (j = 0; j < 6; j++) {
            for (i = 0; i < D_801A8CF8_COUNT; i++) {
                if (pool[i].unk0 == 0) {
                    break;
                }
            }
            if (i >= D_801A8CF8_COUNT) {
                break;
            }
            // The address is added up as an integer because the match needs the offset first; pointers are 32 bits wide here.
            part = (D_801A8CF0_Struct *)(i * sizeof(D_801A8CF0_Struct) + (u32)pool);
            part->unk0 = arg0->unkE;
            part->unk4 = 0;
            part->unk6 = rand() % 1536 + 0x200;
            part->unk8 = work->unk0;
            work->unk28.vx = rand() % 2048 * sign;
            work->unk28.vy = 0;
            work->unk28.vz = rand() % 8192 - 0x1000;
            VectorNormal(&work->unk28, &work->unk28);
            value = rand() % 400 + 300;
            part->unk8.vx += value * work->unk28.vx >> 12;
            part->unk8.vy = -(rand() % 100);
            part->unk8.vz += value * work->unk28.vz >> 12;
            value = rand() % 100 + 90;
            part->unk10.vx = value * work->unk28.vx >> 12;
            part->unk10.vy = -(rand() % 25 + 15);
            part->unk10.vz = value * work->unk28.vz >> 12;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    alive = 0;
    prim->anim = &D_8019FA9C;
    prim->flags = 8;
    work->unk8 = D_801A9F8C;
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    // From here on sign holds the flag of the particles to draw; the match needs the same variable.
    sign = arg0->unkE;
    for (i = 0; i < D_801A8CF8_COUNT; i++) {
        if (pool[i].unk0 & sign) {
            gte_ldv0(&pool[i].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(pool[i].unk6);
            prim->frame = pool[i].unk4;
            gte_mvlvtr();
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)prim->nextOffset < 0) {
                    pool[i].unk0 = 0;
                } else {
                    alive++;
                    pool[i].unk4++;
                    pool[i].unk6 += pool[i].unk6 >> 5;
                    pool[i].unk8.vx += pool[i].unk10.vx;
                    pool[i].unk8.vy += pool[i].unk10.vy;
                    pool[i].unk8.vz += pool[i].unk10.vz;
                    pool[i].unk10.vx -= pool[i].unk10.vx >> 3;
                    pool[i].unk10.vy += pool[i].unk10.vy >> 6;
                    pool[i].unk10.vz -= pool[i].unk10.vz >> 3;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_8019B9B8_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (alive == 0) * 2;
}

static void func_8019BF38(void) {
    D_801A9F3C_Node *task;
    D_801A9F3C_Node *copy;

    task = func_800B2A84(&D_801A9F3C, func_8019B9B8);
    task->unkC = 0;
    task->unkE = D_801A8CF0_FLAG_4;
    func_800B3960(&D_801A9FAC, 241, 0, &task->unk10);
    task->unk10.vx = 800;
    task->unk10.vy = 0;
    copy = func_800B2A84(&D_801A9F3C, func_8019B9B8);
    copy->unkC = 0;
    copy->unkE = D_801A8CF0_FLAG_8;
    copy->unk10.vx = -task->unk10.vx;
    copy->unk10.vy = 0;
    copy->unk10.vz = task->unk10.vz;
}

s32 func_8019BFEC(BattleEffectSlot *slot, s32 id, s32 arg2, SVECTOR *out) {
    SVECTOR offset;
    EffectSkeleton *skeleton;
    EffectJoint *joints;
    EffectJoint *joint;
    func_8019BFEC_scratch *scratch;
    MATRIX *mtx;

    offset.vx = 0;
    offset.vy = 0;
    offset.vz = 0;
    if (!(slot->flags & BATTLE_SLOT_FLAG_UNK02)) {
        out->vx = slot->pos.vx;
        out->vy = slot->pos.vy;
        out->vz = slot->pos.vz;
        return -1;
    }
    scratch = func_800B3698(sizeof(func_8019BFEC_scratch));
    skeleton = slot->unk060.mesh->skeleton;
    joints = skeleton->joints;
    if (id >= EFFECT_SKELETON_UNK_F0) {
        id = skeleton->unk004[id - EFFECT_SKELETON_UNK_F0];
        if (id & EFFECT_SKELETON_FLAG_80) {
            arg2 = ONE;
            id &= ~EFFECT_SKELETON_FLAG_80;
        }
    }
    joint = &joints[id];
    if (joint->unk000 >= 0) {
        offset.vz = (joint->unk002 * arg2) >> 12;
    } else {
        offset.vz = 0; // already zero, but the match needs the store repeated here
    }
    mtx = &joint->mtx;
    SetRotMatrix(mtx);
    SetTransMatrix(mtx);
    RotTrans(&offset, &scratch->unk20, &scratch->unk30);
    out->vx = scratch->unk20.vx;
    out->vy = scratch->unk20.vy;
    out->vz = scratch->unk20.vz;
    func_800B36B8(sizeof(func_8019BFEC_scratch));
    return 0;
}

static s32 func_8019C148(D_801A9F3C_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    func_801934BC_arg0 *prim;
    s32 start;
    s32 end;
    s32 frame;
    s32 range;

    if (arg0->unk22 > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unk22--;
        return 0;
    }
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = D_800FA500;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(func_801934BC_arg0));
    prim->unk0 = D_801A8D44[arg0->unkE];
    prim->unkC = arg0->unk10.pad;
    // The colour is cleared as one word; the match needs the cast.
    *(u32 *)&prim->unk8 = 0;
    prim->unk1C = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    end = arg0->unk20 - 8;
    range = ONE - arg0->unk10.pad;
    start = arg0->unk10.pad;
    frame = arg0->unkC;
    if (frame < 8) {
        prim->unkC = ONE - range / 8 * frame;
    } else if (frame >= end) {
        prim->unkC = start + range / 8 * (frame - end);
    }
    prim->unk20 = D_801A8DB4[arg0->unkE];
    // The packet pointer is kept as the integer func_800CBC68 takes and returns.
    D_800FA5F0 = (s32)func_801934BC(prim, D_800FA5E8->ot, 3, (void *)D_800FA5F0);
    func_800B36B8(sizeof(func_801934BC_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 4) {
        arg0->unk1C -= arg0->unk1E;
        arg0->unk1E -= arg0->unk1E / 2;
    }
    arg0->unkC++;
    return (arg0->unkC >= arg0->unk20) * 2;
}

static s32 func_8019C37C(D_801A9F3C_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    func_801934BC_arg0 *prim;
    s32 start;
    s32 end;
    s32 frame;
    s32 range;

    if (arg0->unk22 > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unk22--;
        return 0;
    }
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = D_800FA500;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(func_801934BC_arg0));
    prim->unk0 = D_801A8D44[arg0->unkE];
    prim->unkC = arg0->unk10.pad;
    // The colour is cleared as one word; the match needs the cast.
    *(u32 *)&prim->unk8 = 0;
    prim->unk1C = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    end = arg0->unk20 - 8;
    range = ONE - arg0->unk10.pad;
    start = arg0->unk10.pad;
    frame = arg0->unkC;
    if (frame < 8) {
        prim->unkC = ONE - range / 8 * frame;
    } else if (frame >= end) {
        prim->unkC = start + range / 8 * (frame - end);
    }
    prim->unk20 = D_801A8DB4[arg0->unkE];
    // The packet pointer is kept as the integer func_800CBC68 takes and returns.
    D_800FA5F0 = (s32)func_801934BC(prim, D_800FA5E8->ot, 3, (void *)D_800FA5F0);
    func_800B36B8(sizeof(func_801934BC_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 4) {
        arg0->unk1C -= arg0->unk1E;
        arg0->unk1E -= arg0->unk1E / 2;
    }
    arg0->unkC++;
    return (arg0->unkC >= 7) * 2;
}

static s32 func_8019C5A8(D_801A9F3C_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    func_801934BC_arg0 *prim;
    s32 start;
    s32 end;
    s32 frame;
    s32 range;

    if (arg0->unk22 > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unk22--;
        return 0;
    }
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = D_800FA500;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(func_801934BC_arg0));
    prim->unk0 = D_801A8D44[arg0->unkE];
    prim->unkC = arg0->unk10.pad;
    // The colour is cleared as one word; the match needs the cast.
    *(u32 *)&prim->unk8 = 0;
    prim->unk1C = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    end = arg0->unk20 - 8;
    range = ONE - arg0->unk10.pad;
    start = arg0->unk10.pad;
    frame = arg0->unkC;
    if (frame < 8) {
        prim->unkC = ONE - range / 8 * frame;
    } else if (frame >= end) {
        prim->unkC = start + range / 8 * (frame - end);
    }
    prim->unk20 = D_801A8DB4[arg0->unkE];
    // The packet pointer is kept as the integer func_800CBC68 takes and returns.
    D_800FA5F0 = (s32)func_801934BC(prim, D_800FA5E8->ot, 3, (void *)D_800FA5F0);
    func_800B36B8(sizeof(func_801934BC_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 6) {
        arg0->unk1C -= arg0->unk1E;
        arg0->unk1E -= arg0->unk1E / 3;
    }
    arg0->unkC++;
    return (arg0->unkC >= arg0->unk20) * 2;
}

static s32 func_8019C7E4(D_801A9F3C_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    func_801934BC_arg0 *prim;
    s32 start;
    s32 end;
    s32 frame;
    s32 range;

    if (arg0->unk22 > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unk22--;
        return 0;
    }
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = D_800FA500;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(func_801934BC_arg0));
    prim->unk0 = D_801A8D44[arg0->unkE];
    prim->unkC = arg0->unk10.pad;
    // The colour is cleared as one word; the match needs the cast.
    *(u32 *)&prim->unk8 = 0;
    prim->unk1C = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    end = arg0->unk20 - 8;
    range = ONE - arg0->unk10.pad;
    start = arg0->unk10.pad;
    frame = arg0->unkC;
    if (frame < 8) {
        prim->unkC = ONE - range / 8 * frame;
    } else if (frame >= end) {
        prim->unkC = start + range / 8 * (frame - end);
    }
    prim->unk20 = D_801A8DB4[arg0->unkE];
    // The packet pointer is kept as the integer func_800CBC68 takes and returns.
    D_800FA5F0 = (s32)func_801934BC(prim, D_800FA5E8->ot, 3, (void *)D_800FA5F0);
    func_800B36B8(sizeof(func_801934BC_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 6) {
        arg0->unk1C -= arg0->unk1E;
        arg0->unk1E -= arg0->unk1E / 3;
    }
    arg0->unkC++;
    return (arg0->unkC >= 7) * 2;
}

static void func_8019CA18(void) {
    D_801A9F3C_Node *task;
    D_801A9F3C_Node *copy;
    s32 i;
    s32 j;

    for (i = 0; i < 3; i++) {
        task = func_800B2A84(&D_801A9F3C, func_8019C148);
        task->unkC = 0;
        task->unkE = D_801A8D94[i].unk6;
        task->unk10.vx = D_801A8D94[i].unk0;
        task->unk10.vy = D_801A8D94[i].unk2;
        task->unk10.vz = D_801A8D94[i].unk4;
        task->unk10.pad = 0;
        task->unk1C = 0x4000;
        task->unk1E = 0x2000;
        task->unk20 = 40 - task->unk10.vz;
        task->unk22 = task->unk10.vz;
        for (j = 0; j < 2; j++) {
            copy = func_800B2A84(&D_801A9F3C, func_8019C37C);
            copy->unkC = 0;
            copy->unkE = task->unkE;
            copy->unk10 = task->unk10;
            copy->unk10.vz += j;
            copy->unk10.pad = 0x800;
            copy->unk1C = task->unk1C;
            copy->unk1E = task->unk1E;
            copy->unk20 = 40 - copy->unk10.vz;
            copy->unk22 = copy->unk10.vz;
        }
    }
    task = func_800B2A84(&D_801A9F3C, func_8019C5A8);
    task->unkC = 0;
    task->unkE = D_801A8D94[i].unk6;
    task->unk10.vx = D_801A8D94[i].unk0;
    task->unk10.vy = D_801A8D94[i].unk2;
    task->unk10.vz = D_801A8D94[i].unk4;
    task->unk10.pad = 0;
    task->unk1C = 0x2DC0;
    task->unk1E = 0xF40;
    task->unk20 = 40 - task->unk10.vz;
    task->unk22 = task->unk10.vz;
    for (j = 0; j < 4; j++) {
        copy = func_800B2A84(&D_801A9F3C, func_8019C7E4);
        copy->unkC = 0;
        copy->unkE = task->unkE;
        copy->unk10 = task->unk10;
        copy->unk10.vz += j;
        copy->unk10.pad = 0x800;
        copy->unk1C = task->unk1C;
        copy->unk1E = task->unk1E;
        copy->unk20 = 40 - copy->unk10.vz;
        copy->unk22 = copy->unk10.vz;
    }
}

static s32 func_8019CC7C(D_801A9F3C_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    func_80195F04_arg0 *work;
    s32 level;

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
    work = func_800B3698(sizeof(func_80195F04_arg0));
    work->unk0 = 256;
    work->unk4 = 32;
    work->unk8 = 32;
    if (arg0->unkC < 30) {
        level = 64;
        work->unkC = arg0->unkC;
        work->unk10 = -arg0->unkC;
    } else {
        level = 32;
        work->unkC = 30;
        work->unk10 = -30;
    }
    work->unk74 = level | (level << 8) | (level << 16);
    func_80195F04(work, D_800FA5E8->ot, 2);
    func_800B36B8(sizeof(func_80195F04_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 60) * 2;
}

static s32 func_8019CDE4(D_801A9F3C_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    func_80195F04_arg0 *work;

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
    work = func_800B3698(sizeof(func_80195F04_arg0));
    work->unk0 = 512;
    work->unk4 = 32;
    work->unk8 = 16;
    work->unkC = arg0->unkC * 2;
    work->unk10 = -(arg0->unkC * 2);
    work->unk74 = 0x404040;
    func_80195F04(work, D_800FA5E8->ot, 2);
    func_800B36B8(sizeof(func_80195F04_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 30) * 2;
}

static void func_8019CF2C(void) {
    D_801A9F3C_Node *task;

    task = func_800B2A84(&D_801A9F3C, func_8019CC7C);
    task->unkC = 0;
    task->unk10.vx = 0;
    task->unk10.vy = -13000;
    task->unk10.vz = -4500;
    task->unk18 = 0;
    task->unk1C = 0x3000;
    task = func_800B2A84(&D_801A9F3C, func_8019CDE4);
    task->unkC = 0;
    task->unk10.vx = 0;
    task->unk10.vy = -12000;
    task->unk10.vz = -4500;
    task->unk18 = 0;
    task->unk1C = 0x3000;
}

static s32 func_8019CFC4(D_801A9F3C_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx + arg0->unk20;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = arg0->unkE != 0 ? D_801A60E8 : D_801A5988;
    prim->depth = arg0->unk10.pad;
    // The colour is cleared as one word; the match needs the cast.
    *(u32 *)&prim->unk08.cv = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk10.vz += arg0->unk22;
    arg0->unk20 += arg0->unk1E / 4;
    arg0->unkC++;
    return (arg0->unkC >= 30) * 2;
}

static s32 func_8019D144(D_801A9F3C_Node *arg0) {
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
    scale.vx = arg0->unk1C;
    scale.vy = scale.vz = arg0->unk20;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801A6848;
    // The colour is cleared as one word; the match needs the cast.
    *(u32 *)&prim->unk08.cv = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E += arg0->unk1E >> 5;
    arg0->unkC++;
    return (arg0->unkC >= 30) * 2;
}

static void func_8019D298(void) {
    D_801A9F3C_Node *task;

    task = func_800B2A84(&D_801A9F3C, func_8019CFC4);
    task->unkC = 0;
    task->unkE = 0;
    task->unk10.vx = 0;
    task->unk10.vy = -12000;
    task->unk10.vz = -4500;
    task->unk10.pad = 0;
    task->unk18 = 0;
    task->unk1C = 0x3000;
    task->unk22 = 50;
    task->unk20 = task->unk1E = -33;
    task = func_800B2A84(&D_801A9F3C, func_8019CFC4);
    task->unkC = 0;
    task->unkE = 1;
    task->unk10.vx = 0;
    task->unk10.vy = -12000;
    task->unk10.vz = -1100;
    task->unk10.pad = 0;
    task->unk18 = 0;
    task->unk1C = 0x3000;
    task->unk22 = -40;
    task->unk20 = task->unk1E = 33;
    task = func_800B2A84(&D_801A9F3C, func_8019CFC4);
    task->unkC = 0;
    task->unkE = 0;
    task->unk10.vx = 0;
    task->unk10.vy = -12450;
    task->unk10.vz = -4500;
    task->unk10.pad = 0x800;
    task->unk18 = 0;
    task->unk1C = 0x3000;
    task->unk22 = 50;
    task->unk20 = task->unk1E = -33;
    task = func_800B2A84(&D_801A9F3C, func_8019CFC4);
    task->unkC = 0;
    task->unkE = 1;
    task->unk10.vx = 0;
    task->unk10.vy = -12450;
    task->unk10.vz = -1100;
    task->unk10.pad = 0x800;
    task->unk18 = 0;
    task->unk1C = 0x3000;
    task->unk22 = -40;
    task->unk20 = task->unk1E = 33;
    task = func_800B2A84(&D_801A9F3C, func_8019D144);
    task->unkC = 0;
    task->unk10.vx = 0;
    task->unk10.vy = -12500;
    task->unk10.vz = -4500;
    task->unk18 = 0;
    task->unk1C = task->unk1E = 0x120;
    task->unk20 = 0x4800;
}

static s32 func_8019D470(D_801A9F3C_Node *arg0) {
    SVECTOR rot;
    MATRIX saved;
    VECTOR scale;
    u32 colour;
    s32 index;
    s32 i;

    if (arg0->unkC == 0) {
        func_80195E7C(&D_801AA08C.mtx);
        D_801AA08C.mtx.m[0][0] = D_801AA08C.mtx.m[1][1] = D_801AA08C.mtx.m[2][2] = ONE;
        D_801AA08C.mtx.t[0] = 3750;
        D_801AA08C.mtx.t[1] = -5000;
        D_801AA08C.mtx.t[2] = 5400;
        func_80191EF4(&D_801AA08C, &D_801AA12C, D_801A7990, 16);
        func_80191F7C(&D_801AA08C, 1);
        arg0->unk10.vx = -375;
        arg0->unk10.vy = -708;
        arg0->unk10.vz = -741;
        arg0->unk18 = rand() % 4096;
        arg0->unk1A = 0x300;
        for (index = 0; index < D_801AA7AC_COUNT; index++) {
            D_801AA7AC[index].unk0 = 0;
        }
    }
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        D_801AA08C.mtx.t[0] += arg0->unk10.vx;
        D_801AA08C.mtx.t[1] += arg0->unk10.vy;
        D_801AA08C.mtx.t[2] += arg0->unk10.vz;
        arg0->unk18 += arg0->unk1A;
        arg0->unkC++;
    }
    rot.vx = arg0->unk18;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &D_801AA08C.mtx);
    scale.vx = scale.vy = scale.vz = ONE;
    ScaleMatrix(&D_801AA08C.mtx, &scale);
    func_80192020(&D_801AA08C, &D_801A9F8C);
    index = arg0->unkC % D_801AA7AC_COUNT;
    D_801AA7AC[index].unk0 = 1;
    D_801AA7AC[index].unk4 = D_801AA08C.mtx;
    saved = D_801AA08C.mtx;
    colour = 0x2606060;
    for (i = 0; i < D_801AA7AC_COUNT; i++) {
        if (D_801AA7AC[index].unk0 == 0) {
            break;
        }
        D_801AA08C.mtx = D_801AA7AC[index].unk4;
        D_801AA08C.unk028.word = colour;
        func_80192020(&D_801AA08C, &D_801A9F8C);
        colour -= 0xC0C0C;
        index--;
        if (index < 0) {
            index = D_801AA7AC_COUNT - 1;
        }
    }
    D_801AA08C.mtx = saved;
    *(u32 *)&D_801AA08C.unk028.cv = 0x808080;
    return (arg0->unkC >= 30) * 2;
}

static s32 func_8019D858(D_801A9F3C_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    MATRIX joint;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = 0;
    m.t[1] = 0;
    m.t[2] = 0;
    scale.vx = scale.vy = scale.vz = 0x5400;
    ScaleMatrix(&m, &scale);
    D_801AA24C = D_801AA08C.unk060.mesh->skeleton->joints[0].mtx;
    CompMatrix(&D_801AA08C.mtx, &D_801AA24C, &joint);
    MulMatrix2(&joint, &m);
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    ApplyMatrixLV(&joint, (VECTOR *)m.t, (VECTOR *)m.t);
    m.t[0] += joint.t[0];
    m.t[1] += joint.t[1];
    m.t[2] += joint.t[2];
    CompMatrix(&D_801A9F8C, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    if (arg0->unkC > 0) {
        prim = func_800B3698(sizeof(BattleEffectPrim));
        prim->dispatch = D_801A77D0;
        // The colour is cleared as one word; the match needs the cast.
        *(u32 *)&prim->unk08.cv = 0;
        prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
        D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 3, D_800FA5F0);
        func_800B36B8(sizeof(BattleEffectPrim));
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 30) * 2;
}

static s32 func_8019DA48(D_801A9F3C_Node *arg0) {
    BattleEffectPrim *prim;
    func_8019DA48_work *work;
    s32 count;
    s32 spread;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleEffectPrim));
    work = func_800B3698(sizeof(func_8019DA48_work));
    prim->dispatch = D_801A46F0;
    // The colour is cleared as one word; the match needs the cast.
    *(u32 *)&prim->unk08.cv = 0;
    func_80195E7C(&work->unk8);
    work->unk8.t[0] = 0;
    work->unk8.t[1] = -12500;
    work->unk8.t[2] = -2500;
    CompMatrix(&D_801A9F8C, &work->unk8, &work->unk8);
    for (i = 0; i < D_801A8CF0_COUNT; i++) {
        if (D_801A8CF0[i].unk0 & D_801A8CF0_FLAG_8) {
            work->unk58.vx = D_801A8CF0[i].unk10.vx;
            work->unk58.vy = D_801A8CF0[i].unk10.vy;
            work->unk58.vz = D_801A8CF0[i].unk10.vz;
            func_800C6F88(func_800C6EAC(&D_801A8DD4, &work->unk58, &work->unk68), &work->unk28, &work->unk68);
            work->unk28.t[0] = D_801A8CF0[i].unk8.vx;
            work->unk28.t[1] = D_801A8CF0[i].unk8.vy;
            work->unk28.t[2] = D_801A8CF0[i].unk8.vz;
            work->unk58.vx = work->unk58.vy = work->unk58.vz = D_801A8CF0[i].unk6;
            ScaleMatrix(&work->unk28, &work->unk58);
            CompMatrix(&work->unk8, &work->unk28, &work->unk28);
            SetRotMatrix(&work->unk28);
            SetTransMatrix(&work->unk28);
            prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
            if (D_801A8CF0[i].unk4 < 6) {
                prim->depth = ONE - D_801A8CF0[i].unk4 * 682;
                prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
            } else if (D_801A8CF0[i].unk4 >= 12) {
                prim->depth = (D_801A8CF0[i].unk4 - 12) << 9;
                prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
            }
            D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801A8CF0[i].unk4++;
                if (D_801A8CF0[i].unk4 >= 18) {
                    D_801A8CF0[i].unk0 = 0;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_8019DA48_work));
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 22) {
        count = arg0->unkC / 10 + 1;
        spread = arg0->unkC + 2;
        for (i = 0; i < count; i++) {
            for (j = 0; j < D_801A8CF0_COUNT; j++) {
                if (D_801A8CF0[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801A8CF0_COUNT) {
                break;
            }
            D_801A8CF0[j].unk0 = D_801A8CF0_FLAG_8;
            D_801A8CF0[j].unk4 = 0;
            D_801A8CF0[j].unk6 = rand() % 2048 + 0x1000;
            D_801A8CF0[j].unk8.vx = rand() % (spread * 15 * 2) - spread * 15;
            D_801A8CF0[j].unk8.vy = 0;
            D_801A8CF0[j].unk8.vz = rand() % (spread * 350 * 2) - spread * 350;
            D_801A8CF0[j].unk10.vx = rand() % 2560 - 0x500;
            D_801A8CF0[j].unk10.vy = rand() % 1536 + 0xA00;
            D_801A8CF0[j].unk10.vz = rand() % 2560 - 0x500;
            VectorNormalSS(&D_801A8CF0[j].unk10, &D_801A8CF0[j].unk10);
        }
    }
    arg0->unkC++;
    return (arg0->unkC >= 40) * 2;
}

static s32 func_8019DF80(D_801A9F3C_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    CVECTOR black;
    s32 level;

    if (arg0->unkC == 0) {
        func_80195E7C(&D_801AA08C.mtx);
        D_801AA08C.mtx.m[0][0] = D_801AA08C.mtx.m[1][1] = D_801AA08C.mtx.m[2][2] = ONE;
        D_801AA08C.mtx.t[0] = -250;
        D_801AA08C.mtx.t[1] = -1800;
        D_801AA08C.mtx.t[2] = 600;
        func_80191EF4(&D_801AA08C, &D_801AA12C, D_801A7990, 16);
        D_801AA08C.flags |= BATTLE_SLOT_FLAG_UNK01;
        func_80191F7C(&D_801AA08C, 0);
    } else if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        func_80191FAC(&D_801AA08C);
    }
    if (arg0->unkC >= 19) {
        level = ONE - rsin((arg0->unkC - 19) << 7);
        gte_SetFarColor(128, 128, 128);
        // The colour is cleared as one word; the match needs the cast.
        *(u32 *)&black = 0;
        gte_ldrgb(&black);
        gte_lddp(level);
        gte_dpcs();
        gte_strgb(&D_801AA08C.unk028.cv);
    }
    func_80192020(&D_801AA08C, &D_801A9F8C);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 27) * 2;
}

static s32 func_8019E110(D_801A9F3C_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    CVECTOR black;
    s32 level;

    if (arg0->unkC == 0) {
        func_80195E7C(&D_801AA16C.mtx);
        D_801AA16C.mtx.m[0][0] = D_801AA16C.mtx.m[1][1] = D_801AA16C.mtx.m[2][2] = ONE;
        D_801AA16C.mtx.t[0] = -250;
        D_801AA16C.mtx.t[1] = -1800;
        D_801AA16C.mtx.t[2] = 600;
        // D_801A9F50 holds several kinds of data, so the records in it need a cast.
        func_80191EF4(&D_801AA16C, &D_801AA20C, (func_80191EF4_arg2 *)D_801A9F50, 16);
        D_801AA16C.flags |= BATTLE_SLOT_FLAG_UNK01;
        func_80191F7C(&D_801AA16C, 0);
    } else if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        func_80191FAC(&D_801AA16C);
    }
    if (arg0->unkC >= 19) {
        level = ONE - rsin((arg0->unkC - 19) << 7);
        gte_SetFarColor(128, 128, 128);
        // The colour is cleared as one word; the match needs the cast.
        *(u32 *)&black = 0;
        gte_ldrgb(&black);
        gte_lddp(level);
        gte_dpcs();
        gte_strgb(&D_801AA16C.unk028.cv);
    }
    func_80192020(&D_801AA16C, &D_801A9F8C);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 27) * 2;
}

static s32 func_8019E2A0(D_801A9F3C_Node *arg0) {
    CVECTOR colour;
    CVECTOR black;
    s32 level;

    colour.r = 0x70;
    colour.g = 0x80;
    colour.b = 0xF0;
    if (arg0->unkC >= 19) {
        level = ONE - rsin((arg0->unkC - 19) << 7);
        gte_SetFarColor(colour.r, colour.g, colour.b);
        // The colour is cleared as one word; the match needs the cast.
        *(u32 *)&black = 0;
        gte_ldrgb(&black);
        gte_lddp(level);
        gte_dpcs();
        gte_strgb(&colour);
    }
    func_80198B58(colour.r, colour.g, colour.b, ONE);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 27) * 2;
}

static s32 func_8019E390(D_801A9F3C_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801A9F4C + 0x14800, (u8 *)&arg0->unkE);
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

static s32 func_8019E3F4(D_801A9F3C_Node *arg0) {
    SVECTOR rot;
    MATRIX left;
    MATRIX right;
    MATRIX turn;
    CVECTOR black;
    func_80195D44_arg0 *work;
    s32 level;
    s32 frame;

    if (arg0->unkC == 0) {
        func_80195E7C(&D_801A9FAC.mtx);
        D_801A9FAC.mtx.m[0][0] = D_801A9FAC.mtx.m[1][1] = D_801A9FAC.mtx.m[2][2] = 0x2000;
        D_801A9FAC.mtx.t[0] = D_801A9FAC.mtx.t[1] = 0;
        D_801A9FAC.mtx.t[2] = 1800;
        // D_801A9F4C is a byte buffer that holds several kinds of data, so the records in it need casts.
        func_80191EF4(&D_801A9FAC, &D_801AA04C, (func_80191EF4_arg2 *)D_801A9F4C, 15);
        D_801A9FAC.flags |= BATTLE_SLOT_FLAG_UNK01;
        func_80195E50(func_8019A52C);
        D_801A9FAC.unk07C = 7;
    }
    // Each test below takes off the length of the phase before it, so frame counts from the start of its own phase.
    frame = arg0->unkC;
    if (frame < 12) {
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            if (frame == 0) {
                func_80191F7C(&D_801A9FAC, 0);
            }
            if (frame == 3) {
                func_80195E50(func_80197734);
                func_80197FA0();
                func_80195E50(func_80198090);
            }
        }
        func_80192020(&D_801A9FAC, &D_801A9F8C);
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        func_80191FAC(&D_801A9FAC);
    } else if ((frame -= 12) < 28) {
        D_801A9FAC.mtx.m[0][0] = D_801A9FAC.mtx.m[1][1] = D_801A9FAC.mtx.m[2][2] = ONE;
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            if (frame == 0) {
                func_80191F7C(&D_801A9FAC, 1);
            }
            if (frame == 9) {
                func_80195E50(func_80198514);
            }
            func_80191FAC(&D_801A9FAC);
        }
        func_80192020(&D_801A9FAC, &D_801A9F8C);
    } else if ((frame -= 28) < 13) {
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            if (frame == 0) {
                func_80191F7C(&D_801A9FAC, 2);
                func_80191FAC(&D_801A9FAC);
            }
            if (frame == 12) {
                func_8019924C();
            }
            func_80191FAC(&D_801A9FAC);
        }
        func_80192020(&D_801A9FAC, &D_801A9F8C);
    } else if ((frame -= 13) < 12) {
        func_80192020(&D_801A9FAC, &D_801A9F8C);
    } else if ((frame -= 12) < 43) {
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            if (frame == 0) {
                func_80191F7C(&D_801A9FAC, 3);
            }
            if (frame == 17) {
                func_80199B7C();
            }
            if (frame == 41) {
                func_8019A45C();
            }
        }
        func_80192020(&D_801A9FAC, &D_801A9F8C);
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        func_80191FAC(&D_801A9FAC);
    } else if ((frame -= 43) < 12) {
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            if (frame == 0) {
                func_80191F7C(&D_801A9FAC, 4);
                func_8019B834();
            }
        }
        func_80192020(&D_801A9FAC, &D_801A9F8C);
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        func_80191FAC(&D_801A9FAC);
    } else if ((frame -= 12) < 12) {
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            if (frame == 0) {
                func_80191F7C(&D_801A9FAC, 4);
            }
        }
        func_80192020(&D_801A9FAC, &D_801A9F8C);
    } else if ((frame -= 12) < 11) {
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            if (frame == 0) {
                func_8019B8D8();
            }
        }
        func_80192020(&D_801A9FAC, &D_801A9F8C);
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        func_80191FAC(&D_801A9FAC);
        func_800B3960(&D_801A9FAC, 0, 0, &arg0->unk10);
    } else if ((frame -= 11) < 31) {
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            if (frame == 0) {
                D_801A9FAC.mtx.t[0] = 210;
                D_801A9FAC.mtx.t[2] = arg0->unk10.vz + 1200;
                func_80191F7C(&D_801A9FAC, 5);
                func_800C6D3C(4, 6, 12, 255);
            }
            if (frame == 10) {
                D_801A9FAC.unk07C = 3;
            }
            if (frame < 10) {
                D_801A9FAC.mtx.t[2] -= 450;
            }
            if (frame == 3) {
                func_8019AF0C();
            }
        }
        func_80192020(&D_801A9FAC, &D_801A9F8C);
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        func_80191FAC(&D_801A9FAC);
    } else if ((frame -= 31) < 26) {
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            if (frame == 24) {
                func_8019CA18();
            }
        }
        if (frame <= 0) {
            func_80192020(&D_801A9FAC, &D_801A9F8C);
        } else {
            work = func_800B3698(sizeof(func_80195D44_arg0));
            work->unkA0.vx = -ONE;
            work->unkA0.vy = 0;
            work->unkA0.vz = 0;
            func_8019BFEC(&D_801A9FAC, 33, 0x800, &work->unk40[0].unk0);
            work->unk40[0].unk0.vx += 13;
            func_801948A4(&work->unk40[0].unk0, &work->unkA0);
            left = right = D_801A9FAC.mtx;
            level = (frame - 1) * 8;
            left.t[0] += level;
            right.t[0] -= level;
            func_80195D44(work, &D_801A9FAC, &left, &right);
            func_800B36B8(sizeof(func_80195D44_arg0));
            arg0->unk20 = 128;
        }
    } else if ((frame -= 26) < 54) {
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            if (frame == 22) {
                func_800C6D3C(2, 1, 4, 255);
            }
            if (frame == 46) {
                func_8019BF38();
            }
            if (frame < 30) {
                D_800EF2D0[D_801A90F0].flags |= BATTLE_SLOT_FLAG_UNK08;
                D_800EF2D0[D_801A90F0 + 1].flags |= BATTLE_SLOT_FLAG_UNK08;
            } else {
                D_800EF2D0[D_801A90F0].flags &= ~BATTLE_SLOT_FLAG_UNK08;
                D_800EF2D0[D_801A90F0 + 1].flags &= ~BATTLE_SLOT_FLAG_UNK08;
                arg0->unk20 += 18;
            }
        }
        work = func_800B3698(sizeof(func_80195D44_arg0));
        work->unkA0.vx = -ONE;
        work->unkA0.vy = 0;
        work->unkA0.vz = 0;
        func_8019BFEC(&D_801A9FAC, 33, 0x800, &work->unk40[0].unk0);
        work->unk40[0].unk0.vx += 13;
        func_801948A4(&work->unk40[0].unk0, &work->unkA0);
        left = right = D_801A9FAC.mtx;
        left.t[0] = 800;
        right.t[0] = -800;
        rot.vx = 0;
        rot.vy = 0;
        rot.vz = arg0->unk20;
        RotMatrixYXZ(&rot, &turn);
        MulMatrix2(&turn, &left);
        rot.vz = -rot.vz;
        RotMatrixYXZ(&rot, &turn);
        MulMatrix2(&turn, &right);
        if (frame >= 46) {
            level = ONE - rsin(((frame - 46) << 10) / 12);
            gte_SetFarColor(128, 128, 128);
            // The colour is cleared as one word; the match needs the cast.
            *(u32 *)&black = 0;
            gte_ldrgb(&black);
            gte_lddp(level);
            gte_dpcs();
            gte_strgb(&D_801A9FAC.unk028.cv);
            D_801A9FAC.unk028.cv.cd = 2;
        }
        func_80195D44(work, &D_801A9FAC, &left, &right);
        func_800B36B8(sizeof(func_80195D44_arg0));
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC < 256) {
        return 0;
    }
    D_801AA080 |= 1;
    return 2;
}

static s32 func_8019ED68(D_801A9F3C_Node *arg0) {
    s32 frame;

    CompMatrix(&D_800F02C8, &D_801A9F6C, &D_801A9F8C);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        if (D_800EEC5C & BATTLE_STATE_UNK001) {
            return 0;
        }
        if (func_800C5490() < 0) {
            return 0;
        }
    }
    if (arg0->unkC == 0) {
        func_8019469C(D_801A8E54, &D_801A9F6C, &D_801A9FAC);
        func_800C49A8(D_801AA9A4, &D_801AA088);
        D_801AA084 = startVibration(D_801A817C, 1, 128);
    }
    // Each test below takes off the length of the phase before it, so frame counts from the start of its own phase.
    frame = arg0->unkC;
    if (frame < 12) {
        if (frame == 1) {
            func_800C4764(D_801A82E4, 0, 128);
            func_800C52D0(737, D_801A9F4C + 0x14800);
        }
        if (frame == 6) {
            func_80196994();
        }
        if (frame == 10) {
            func_80195E50(func_80196A38);
        }
    } else if ((frame -= 12) < 28) {
        if (frame == 1) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800BB084(D_801A9F4C + 0x14800);
            func_800C52D0(738, D_801A9F4C);
        }
        if (frame == 10) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800C52D0(739, D_801AA9A4);
        }
    } else if ((frame -= 28) < 23) {
        if (frame == 16) {
            func_800C4A00(128, 0, 96);
        }
        if (frame == 0) {
            func_80197600();
        }
        if (frame == 12) {
            func_80195E50(func_8019E3F4);
        }
    } else if ((frame -= 23) < 28) {
    } else if ((frame -= 28) < 25) {
        if (frame == 20) {
            func_800C4764(D_801A84C0, 0, 128);
        }
    } else if ((frame -= 25) < 35) {
        if (frame == 17) {
            func_800C49A8(D_801AA9A4, &D_801AA088);
        }
        if (frame == 22) {
            func_800C4A00(128, 0, 96);
        }
        if (frame == 1) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800C52D0(740, D_801A9F4C + 0x14800);
        }
        if (frame == 11) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800BB084(D_801A9F4C + 0x14800);
        }
        if (frame == 25) {
            func_800C52D0(741, D_801AA9A4);
        }
    } else if ((frame -= 35) < 20) {
        if (frame == 19) {
            func_800C2AB0(&D_800EF2D0[D_801A90F0], 52);
        }
        if (frame == 12) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800C49A8(D_801AA9A4, &D_801AA088);
        }
    } else if ((frame -= 20) < 12) {
        if (frame == 0) {
            func_800C4764(D_801A86DC, 0, 128);
        }
    } else if ((frame -= 12) < 12) {
    } else if ((frame -= 12) < 23) {
        if (frame == 3) {
            func_800C4A00(128, 0, 96);
        }
        if (frame == 0) {
            func_800C52D0(742, D_801A9F4C + 0x14800);
        }
    } else if ((frame -= 23) < 34) {
        if (frame == 0) {
            func_800C2AB0(&D_800EF2D0[D_801A90F0], 53);
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800C52D0(743, D_801AA9A4);
        }
    } else if ((frame -= 34) < 70) {
        if (frame == 0) {
            func_800C4764(D_801A88A8, 0, 128);
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800C49A8(D_801AA9A4, &D_801AA088);
            func_800C52D0(744, D_801A9F50);
        }
    } else if ((frame -= 70) < 60) {
        if (frame == 0) {
            func_800C4764(D_801A8ABC, 0, 128);
        }
        if (frame == 30) {
            func_800C4A00(128, 0, 96);
        }
        if (frame == 0) {
            func_800BB084(D_801A9F4C + 0x14800);
            func_800C2AB0(&D_800EF2D0[D_801A90F0], 1);
        }
        if (frame == 1) {
            func_80195E50(func_8019D470);
            func_80195E50(func_8019D858);
        }
        if (frame == 0) {
            func_8019CF2C();
        }
        if (frame == 30) {
            func_8019D298();
        }
        if (frame == 27) {
            func_800C6D3C(2, 1, 2, 255);
        }
    } else if ((frame -= 60) < 20) {
        if (frame == 0) {
            func_800C4764(D_801A8C0C, 0, 128);
            func_80195E50(func_8019DF80);
            func_80195E50(func_8019E110);
            func_80195E50(func_8019E2A0);
            func_80195ED0();
        }
    } else if ((frame -= 20) < 8) {
        if (frame == 5 && isVibrationPlaying(D_801AA084) != 0) {
            stopVibration(D_801AA084);
        }
    }
    if (arg0->unkC < 6) {
        func_800C6DB4(arg0->unkC * 682, 0);
    } else if (arg0->unkC == 6) {
        func_80195ED0();
    } else if (arg0->unkC == 40) {
        func_80195EA0();
        func_800C6DB4(0xA00, 0);
    } else if (arg0->unkC >= 354 && arg0->unkC < 370) {
        func_800C6DB4(0xA00 - (arg0->unkC - 354) * 160, 0);
    }
    if (arg0->unkC == 408) {
        func_800C00D8(D_801A90EC->anims->parts, D_801A90EC->anims->unk010);
    }
    arg0->unkC++;
    if (arg0->unkC < 410) {
        return 0;
    }
    func_80195E50(func_8019E390);
    func_80195EA0();
    func_800C6DB4(0, 0);
    return 2;
}

static s32 func_8019F4CC(D_801A911C_Node *arg0) {
    s32 done;

    done = func_800B2B68(&D_801A9F3C) == 0 ? 2 : 0;
    arg0->unkC++;
    return done;
}
