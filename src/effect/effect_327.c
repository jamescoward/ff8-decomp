/**
 * @file effect_327.c
 * @brief Gilgamesh - Zantetsuken
 */
#include "common.h"
#include "psxsdk/libgte.h"
#include "battle.h"
#include "effect.h"
#include "psxsdk/libcd.h"
#include "battle/bc_object14.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "effect/gte_func_801A00DC.h"
#include "effect/gte_func_801A0774.h"
#include "effect/lib/emit_mode.h"
#include "psxsdk/inline_c.h"
#include "battle/bc_object9.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/gte_func_801A2144.h"
#include "effect/gte_func_801ABBD8.h"
#include "effect/effect_327.h"
#include "peripherals/vibration.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgpu.h"

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_8019A978_work;

extern func_800BB368_out *D_801A9938;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801903C0_work;

typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
} func_80190294_arg2;

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 unk2;
    /** 0x3 */ u8 unk3;
    /** 0x4 */ u8 unk4;
    /** 0x5 */ u8 unk5[1][2];
} func_801904B0_record;

extern s16 D_801ABD02[];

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
} func_801966A0_sprite;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s16 *unk14;
    /** 0x18 */ MATRIX *unk18;
    /** 0x1C */ BattleEffectSlot *unk1C;
} func_801924AC_arg0;

extern s32 D_801ABE08;

extern func_800B2A84_List D_801AAE24;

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
} D_801AAE24_Node; /* 0x24 */

extern func_800B2A84_List D_801AAD84;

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
} D_801AAD84_Node; /* 0x24 */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ s32 unk30;
} func_8019B00C_scratch;

extern MATRIX *D_801ABCF8;

#define D_801A9A24_COUNT 56

extern s32 D_801A9A24[D_801A9A24_COUNT];

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_8019228C_arg0_unk58;

#define FUNC_8019228C_ARG0_UNK24_FLAG_2000 0x2000
#define FUNC_8019228C_ARG0_UNK2C_FLAG_1 0x1
#define FUNC_8019228C_ARG0_UNK2C_FLAG_2 0x2
#define FUNC_8019228C_ARG0_UNK2C_FLAG_4 0x4

typedef struct {
    /** 0x00 */ EffectMeshTri *unk0;
    /** 0x04 */ SVECTOR *unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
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
    /** 0x58 */ func_8019228C_arg0_unk58 unk58[6];
    /** 0xB8 */ SVECTOR unkB8;
    /** 0xC0 */ u8 padC0[0xC8 - 0xC0];
    /** 0xC8 */ union {
        func_8019228C_arg0_unk58 *ptrs[D_801A9A24_COUNT];
        MATRIX mtx;
    } unkC8;
} func_8019228C_arg0;

typedef struct {
    /** 0x00 */ struct EffectAttachment unk0;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801920DC_unk078;

#define D_801A9F44_COUNT 2
#define D_801A9F74_COUNT 100
#define D_801AAD94_COUNT 4
#define D_801A9930_COUNT 200
#define D_801A9934_COUNT 200
#define D_801A993C_COUNT 8
#define D_801A99CC_COUNT 3
#define D_801A997C_COUNT 4
#define D_801A99E4_COUNT 4
#define D_801AAF74_COUNT 4
#define D_801AB474_COUNT 4
#define D_801AB7B4_COUNT 10
#define D_801AB884_COUNT 12
#define D_801AB944_COUNT 32
#define D_801ABA44_COUNT 32
#define D_801ABB54_COUNT 7
#define FUNC_801924AC_FLAG_40 0x40
#define FUNC_801924AC_FLAG_80 0x80
#define FUNC_8019B904_FLAG_4 0x4
#define D_801A9930_FLAG_1 0x1
#define D_801A9934_FLAG_1 0x1
#define D_801A9934_FLAG_10 0x10
#define FUNC_80195524_ARG0_UNK28_FLAG_2000000 0x2000000 // copied to the primitive code's blend bit

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801A9F64_Node; /* 0x10 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801A9930_Struct; /* 0x18 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
} D_801A9934_Struct; /* 0x20 */

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
} D_801A993C_Struct; /* 0x8 */

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
} D_801A99CC_Struct; /* 0x8 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
} D_801A9ED4_Struct; /* 0x8 */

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
} D_801ABD24_Struct; /* 0x6C */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ VECTOR unk10;
    /** 0x20 */ func_800C71D8_arg1 unk20;
} func_801924AC_work; /* 0x1B0 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ VECTOR unk28;
    /** 0x38 */ VECTOR unk38;
} func_80197B64_work; /* 0x48 */

typedef struct {
    /** 0x00 */ u8 pad0[0x28];
    /** 0x28 */ VECTOR unk28;
    /** 0x38 */ VECTOR unk38;
    /** 0x48 */ u32 *unk48;
    /** 0x4C */ s32 unk4C;
    /** 0x50 */ s32 unk50;
    /** 0x54 */ s32 unk54;
} func_8019872C_work; /* 0x58 */

typedef struct {
    /** 0x000 */ EffectMeshTri *unk0;
    /** 0x004 */ SVECTOR *unk4;
    /** 0x008 */ u16 unk8;
    /** 0x00A */ u16 unkA;
    /** 0x00C */ u16 unkC;
    /** 0x00E */ u16 unkE;
    /** 0x010 */ u32 unk10;
    /** 0x014 */ CVECTOR unk14;
    /** 0x018 */ u16 unk18;
    /** 0x01A */ u8 pad1A[0x1C - 0x1A];
    /** 0x01C */ s32 unk1C;
    /** 0x020 */ union {
        /** 0x00 */ u32 word;
        /** 0x00 */ CVECTOR cv;
    } unk20;
    /** 0x024 */ u32 unk24;
    /** 0x028 */ u32 unk28;
    /** 0x02C */ u32 *unk2C;
    /** 0x030 */ s32 unk30;
    /** 0x034 */ POLY_FT4 *unk34;
    /** 0x038 */ s32 unk38;
    /** 0x03C */ u32 unk3C;
    /** 0x040 */ s32 unk40;
    /** 0x044 */ s32 unk44;
    /** 0x048 */ func_8019228C_arg0_unk58 unk48[6];
    /** 0x0A8 */ SVECTOR unkA8;
    /** 0x0B0 */ u8 padB0[0xB8 - 0xB0];
    /** 0x0B8 */ func_8019228C_arg0_unk58 *unkB8[D_801A9A24_COUNT];
    /** 0x198 */ MATRIX unk198;
    /** 0x1B8 */ MATRIX unk1B8;
} func_80195524_arg0; /* 0x1D8 */

typedef struct {
    /** 0x00 */ EffectMeshTri *unk0;
    /** 0x04 */ SVECTOR *unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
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
    /** 0x2C */ u16 *unk2C;
    /** 0x30 */ u8 pad30[0x44 - 0x30];
    /** 0x44 */ s32 unk44;
    /** 0x48 */ s32 unk48;
    /** 0x4C */ s32 unk4C;
    /** 0x50 */ s32 unk50;
    /** 0x54 */ s32 unk54;
    /** 0x58 */ SVECTOR unk58[4];
    /** 0x78 */ u8 pad78[0xB0 - 0x78];
} func_80193DC8_arg0; /* 0xB0 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ MATRIX unk28;
    /** 0x48 */ VECTOR unk48;
    /** 0x58 */ VECTOR unk58;
} func_80198F08_work; /* 0x68 */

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
} func_80199A78_work; /* 0x40 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ MATRIX unk28;
    /** 0x48 */ VECTOR unk48;
    /** 0x58 */ VECTOR unk58;
    /** 0x68 */ VECTOR unk68;
    /** 0x78 */ VECTOR unk78;
} func_8019DB70_work; /* 0x88 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
} D_801AB7B4_Struct; /* 0x14 */

typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ u8 padC[0x1C - 0xC];
    /** 0x1C */ MATRIX unk1C;
} D_801ABB54_Struct; /* 0x3C */

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
} D_801A99E4_Struct; /* 0x4 */

typedef struct {
    /** 0x00 */ u16 idx0;
    /** 0x02 */ u16 idx1;
    /** 0x04 */ u16 idx2;
    /** 0x06 */ u16 uv2;
    /** 0x08 */ u32 uv0;
    /** 0x0C */ u16 uv1;
    /** 0x0E */ u16 tpage;
    /** 0x10 */ u32 unk10;
} func_80195624_tri; /* 0x14 */

typedef struct {
    /** 0x00 */ u16 idx0;
    /** 0x02 */ u16 idx1;
    /** 0x04 */ u16 idx2;
    /** 0x06 */ u16 idx3;
    /** 0x08 */ u32 uv0;
    /** 0x0C */ u16 uv1;
    /** 0x0E */ u16 tpage;
    /** 0x10 */ u16 uv2;
    /** 0x12 */ u16 uv3;
    /** 0x14 */ u32 unk14;
} func_80195624_quad; /* 0x18 */

// The mesh and the attachment of a D_800EF738 entry, which BattleTint has as bytes.
typedef struct {
    /** 0x00 */ u32 unk0 : 8;
    /** 0x01 */ u32 unk1_0 : 1;
    /** 0x01 */ u32 unk1_1 : 7;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ EffectMesh mesh;
    /** 0x14 */ struct EffectAttachment unk14;
    /** 0x28 */ CVECTOR unk28;
} func_801962D4_entry; /* 0x2C */

#define FUNC_801962D4_ENTRIES ((func_801962D4_entry *)D_800EF738)

extern BattleSpriteAnim D_8019F2A8;
extern BattleSpriteAnim D_8019F4CC;
extern BattleSpriteAnim D_8019F6DC;
extern BattleSpriteAnim D_8019F784;
extern BattleSpriteAnim D_8019FAEC;
extern BattleSpriteAnim D_8019F7AC;
extern BattleSpriteAnim D_8019F940;
extern BattleSpriteAnim D_8019FC98;
extern s32 D_8019FE74[];
extern s32 D_801A0464[];
extern s32 D_801A060C[];
extern s32 D_801A12F4[];
extern s32 D_801A19DC[];
extern s32 D_801A1AD4[];
extern s32 D_801A2CC4[];
extern s32 D_801A38B4[];
extern s32 D_801A44A4[];
extern s32 D_801A4FAC[];
extern s32 D_801A5694[];
extern s32 D_801A697C[];
extern s32 D_801A7154[];
extern s32 D_801A77D4[];
extern s32 D_801A7E54[];
extern s32 D_801A862C[];
extern u8 D_801A8EF0[];
extern u8 D_801A9088[];
extern u8 D_801A91C8[];
extern D_801A9930_Struct *D_801A9930;
extern D_801A9934_Struct *D_801A9934;
extern D_801A993C_Struct D_801A993C[D_801A993C_COUNT];
extern func_80190294_arg2 *D_801A997C[D_801A997C_COUNT];
extern u32 D_801A998C[];
extern D_801A99CC_Struct D_801A99CC[D_801A99CC_COUNT];
extern D_801A99E4_Struct D_801A99E4[D_801A99E4_COUNT];
extern u32 D_801A99F4[];
extern u8 *D_801A9A04[];
extern u8 *D_801A9A14[];
extern s16 *D_801A9EC4[];
extern D_801A9ED4_Struct D_801A9ED4[];
extern MATRIX D_801A9EF4;
extern s32 (*D_801A9F14[])(D_801AAD84_Node *);
extern s32 D_801A9F24[];
extern EffectAnimSet *D_801A9F34;
extern s32 D_801A9F38;
extern s32 D_801A9F3C;
extern D_801A9F64_Node D_801A9F44[D_801A9F44_COUNT];
extern func_800B2A84_List D_801A9F64;
extern D_801AAD84_Node D_801A9F74[D_801A9F74_COUNT];
extern D_801AAE24_Node D_801AAD94[D_801AAD94_COUNT];
extern u8 *D_801AAE34;
extern SVECTOR D_801AAE3C;
extern MATRIX D_801AAE44;
extern MATRIX D_801AAE64;
extern BattleEffectSlot D_801AAE84;
extern D_800F05F0_Entry D_801AAF24;
extern s32 D_801AAF58;
extern s32 D_801AAF5C;
extern u8 D_801AAF60;
extern s32 D_801AAF64;
extern BattleEffectSlot D_801AAF74[D_801AAF74_COUNT];
extern D_800F05F0_Entry D_801AB1E4[D_801AAF74_COUNT];
extern BattleEffectSlot D_801AB2B4;
extern BattleEffectSlot D_801AB354;
extern D_800F05F0_Entry D_801AB3F4;
extern D_800F05F0_Entry D_801AB434;
extern BattleEffectSlot D_801AB474[D_801AB474_COUNT];
extern D_800F05F0_Entry D_801AB6E4[D_801AB474_COUNT];
extern D_801AB7B4_Struct D_801AB7B4[D_801AB7B4_COUNT];
extern SVECTOR D_801AB884[D_801AB884_COUNT];
extern SVECTOR D_801AB8E4[D_801AB884_COUNT];
extern SVECTOR D_801AB944[D_801AB944_COUNT];
extern SVECTOR D_801ABA44[D_801ABA44_COUNT];
extern D_801ABB54_Struct D_801ABB54[D_801ABB54_COUNT];
extern D_801ABD24_Struct D_801ABD24;
extern D_801ABD24_Struct D_801ABD94;
extern D_801ABD24_Struct *D_801ABE00;
extern D_801ABD24_Struct *D_801ABE04;
extern SVECTOR D_801ABE0C;
extern SVECTOR D_801ABE14;
extern u8 D_801B012C[];
extern u8 D_801B98BC[];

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
} func_80196B88_arg0; /* 0x24 */

static void func_80190294(BattleEffectSlot *arg0, D_800F05F0_Entry *arg1, func_80190294_arg2 *arg2, u16 arg3);
static void func_8019031C(BattleEffectSlot *arg0, s32 arg1);
static void func_8019034C(BattleEffectSlot *arg0);
static void func_801903C0(BattleEffectSlot *arg0, MATRIX *arg1);
static void func_801904B0(BattleEffectSlot *arg0, s32 arg1, s32 arg2);
static void func_801905B8(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2);
static void func_8019064C(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3);
static void func_80190750(SVECTOR *arg0, SVECTOR *arg1);
static void func_801907A4(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3);
static void func_80190950(func_8019228C_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3, SVECTOR *arg4);
static void func_80190A90(func_8019228C_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3);
static void func_80190BA4(func_8019228C_arg0 *arg0);
static void func_80190C94(func_8019228C_arg0 *arg0);
static void func_80190DE0(func_8019228C_arg0 *arg0);
static void func_801910A0(func_8019228C_arg0 *arg0);
static POLY_FT3 *func_80191568(func_8019228C_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3);
static POLY_FT3 *func_80191688(func_8019228C_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3);
s32 func_80191E20(EffectMesh *arg0, func_8019228C_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4);
static void func_801920DC(func_8019228C_arg0 *arg0, BattleEffectSlot *arg1);
static void func_8019228C(func_8019228C_arg0 *arg0, BattleEffectSlot *arg1, MATRIX *arg2);
static s32 func_80192330(s16 **arg0);
static void func_80192364(s16 **arg0, SVECTOR *arg1);
static s32 func_801923B4(s32 arg0, s32 arg1);
static s32 func_801924AC(func_801924AC_arg0 *arg0);
static void func_8019338C(s16 *arg0, MATRIX *arg1, BattleEffectSlot *arg2);
static s32 func_801933FC(func_80193DC8_arg0 *arg0, u32 *arg1, s32 arg2, s32 arg3);
static void func_801937CC(func_80193DC8_arg0 *arg0);
static s32 func_80193B34(EffectMesh *arg0, func_80193DC8_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4);
static void func_80193DC8(func_80193DC8_arg0 *arg0, BattleEffectSlot *arg1);
static void func_80193E9C(func_80195524_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3, SVECTOR *arg4);
static void func_8019401C(func_80195524_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3);
static void func_80194170(func_80195524_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3, SVECTOR *arg4);
static void func_801942CC(func_80195524_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3);
static void func_801943FC(func_80195524_arg0 *arg0);
static void func_80194508(func_80195524_arg0 *arg0);
static POLY_FT4 *func_801948AC(func_80195524_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT4 *arg3);
s32 func_8019527C(EffectMesh *arg0, func_80195524_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4);
static void func_80195524(func_80195524_arg0 *arg0, BattleEffectSlot *arg1, MATRIX *arg2);
static POLY_FT4 *func_80195624(func_80195524_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT4 *arg3);
s32 func_80196008(EffectMesh *arg0, func_80195524_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4);
static void func_801962D4(func_80195524_arg0 *arg0, MATRIX *arg1);
static void func_80196448(s32 (*arg0)(D_801AAD84_Node *));
static void func_80196474(s32 (*arg0)(D_801AAE24_Node *));
static void func_801964A0(MATRIX *arg0);
static void func_801964C4(void);
static void func_801964F4(void);
static void func_80196528(u8 arg0, u8 arg1, u8 arg2, s32 arg3);
static s32 func_801966A0(D_801AAD84_Node *arg0);
static s32 func_801968F4(D_801AAD84_Node *arg0);
static void func_80196B2C(s32 arg0, s16 arg1);
static s32 func_80196B88(func_80196B88_arg0 *arg0);
static s32 func_80196C38(func_80196B88_arg0 *arg0);
static void func_80196CFC(void);
static void func_80196D38(void);
static s32 func_80196D74(D_801AAD84_Node *arg0);
static s32 func_80196E40(D_801AAD84_Node *arg0);
static s32 func_80196F6C(D_801AAD84_Node *arg0);
static s32 func_801970D0(D_801AAD84_Node *arg0);
static void func_8019722C(void);
static MATRIX *func_80197444(SVECTOR *arg0, s32 arg1, s32 arg2);
static s32 func_80197508(D_801AAD84_Node *arg0);
static void func_80197814(void);
static s32 func_801978C4(D_801AAD84_Node *arg0);
static void func_80197A8C(void);
static s32 func_80197B64(D_801AAD84_Node *arg0);
static s32 func_80197FA4(D_801AAD84_Node *arg0);
static s32 func_80198464(D_801AAD84_Node *arg0);
static s32 func_80198628(D_801AAD84_Node *arg0);
static s32 func_8019872C(D_801AAD84_Node *arg0);
static s32 func_80198BB4(D_801AAD84_Node *arg0);
static void func_80198DC8(void);
static s32 func_80198F08(D_801AAD84_Node *arg0);
static s32 func_80199530(D_801AAD84_Node *arg0);
static s32 func_80199A78(D_801AAD84_Node *arg0);
static void func_8019A118(void);
static s32 func_8019A168(D_801AAD84_Node *arg0);
static s32 func_8019A370(D_801AAE24_Node *arg0);
static void func_8019A4C8(void);
static s32 func_8019A5C8(D_801AAD84_Node *arg0);
static s32 func_8019A784(D_801AAE24_Node *arg0);
static s32 func_8019A82C(D_801AAD84_Node *arg0);
static void func_8019A978(BattleEffectSlot *arg0, MATRIX *arg1);
static s32 func_8019AA68(D_801AAE24_Node *arg0);
static s32 func_8019ABE8(D_801AAD84_Node *arg0);
static s32 func_8019AD28(D_801AAE24_Node *arg0);
static s32 func_8019AEA0(D_801AAD84_Node *arg0);
static s32 func_8019B00C(BattleEffectSlot *slot, s32 id, s32 arg2, SVECTOR *out);
static void func_8019B168(BattleEffectSlot *arg0, SVECTOR *arg1);
static s32 func_8019B228(D_801AAD84_Node *arg0);
static s32 func_8019B458(D_801AAD84_Node *arg0);
static s32 func_8019B754(D_801AAD84_Node *arg0);
static s32 func_8019B904(D_801AAD84_Node *arg0);
static s32 func_8019BCE8(D_801AAD84_Node *arg0);
static s32 func_8019BE54(D_801AAD84_Node *arg0);
static s32 func_8019BFD0(D_801AAD84_Node *arg0);
static s32 func_8019C164(D_801AAD84_Node *arg0);
static s32 func_8019C780(D_801AAD84_Node *arg0);
static s32 func_8019CCCC(D_801AAD84_Node *arg0);
static s32 func_8019D0A4(D_801AAD84_Node *arg0);
static s32 func_8019D228(D_801AAD84_Node *arg0);
static s32 func_8019D66C(D_801AAD84_Node *arg0);
static s32 func_8019DB70(D_801AAD84_Node *arg0);
static s32 func_8019E0E0(D_801AAD84_Node *arg0);
static s32 func_8019E2D0(D_801AAD84_Node *arg0);
static s32 func_8019E630(D_801AAD84_Node *arg0);
static s32 func_8019E994(D_801AAD84_Node *arg0);
static s32 func_8019E9F4(D_801AAD84_Node *arg0);
static s32 func_8019F1C0(D_801A9F64_Node *arg0);

func_800B2A84_List *func_80190000(EffectAnimSet *arg0) {
    SVECTOR rot;
    D_801A9F64_Node *task;
    D_801AAD84_Node *node;
    s32 i;

    D_801AAE34 = D_801B98BC;
    // D_801AAE34 is a byte buffer that holds several kinds of data, so the records in it need casts.
    D_801A9930 = (D_801A9930_Struct *)(D_801AAE34 + 0x2E000);
    D_801A9934 = (D_801A9934_Struct *)(D_801AAE34 + 0x2F800);
    D_801A9938 = (func_800BB368_out *)(D_801AAE34 + 0x31800);
    D_801A9F34 = arg0;
    D_801A9F38 = arg0->anims->parts->half[0].unk0;
    D_801A9F3C = arg0->slot;
    func_800B2A00(&D_801A9F64, D_801A9F44, sizeof(D_801A9F64_Node), D_801A9F44_COUNT);
    task = func_800B2A84(&D_801A9F64, func_8019F1C0);
    task->unkC = 0;
    func_800B2A00(&D_801AAD84, D_801A9F74, sizeof(D_801AAD84_Node), D_801A9F74_COUNT);
    node = func_800B2A84(&D_801AAD84, func_8019E9F4);
    node->unkC = 0;
    func_800B2A00(&D_801AAE24, D_801AAD94, sizeof(D_801AAE24_Node), D_801AAD94_COUNT);
    for (i = 0; i < D_801A9930_COUNT; i++) {
        D_801A9930[i].unk0 = 0;
    }
    for (i = 0; i < D_801A9934_COUNT; i++) {
        D_801A9934[i].unk0 = 0;
    }
    func_800BB084(D_801B98BC);
    rot.vx = 0;
    rot.vy = D_800EF2D0[D_801A9F38].facing + 2048;
    rot.vz = 0;
    RotMatrix(&rot, &D_801AAE44);
    func_800B37E0(D_801A9F34->unk002, &D_801AAE3C);
    D_801AAE44.t[0] = 0;
    D_801AAE44.t[1] = 0;
    D_801AAE44.t[2] = D_801AAE3C.vz;
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = -4500;
    ApplyMatrixSV(&D_800EF2D0[D_801A9F38].mtx, &rot, &rot);
    D_801AAE44.t[0] += rot.vx;
    D_801AAE44.t[1] += rot.vy;
    D_801AAE44.t[2] += rot.vz;
    D_801AAF58 = 0;
    D_801AAF64 = D_801A9F34->anims->unk006 - 327;
    return &D_801A9F64;
}

static void func_80190294(BattleEffectSlot *arg0, D_800F05F0_Entry *arg1, func_80190294_arg2 *arg2, u16 arg3) {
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

static void func_8019031C(BattleEffectSlot *arg0, s32 arg1) {
    func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg1);
}

static void func_8019034C(BattleEffectSlot *arg0) {
    if (func_800BCA3C(&arg0->unk060, &arg0->unk060.unk00C) == 1 && !(arg0->flags & BATTLE_SLOT_FLAG_UNK01)) {
        func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg0->unk060.unk00C.unk0.b);
    }
}

static void func_801903C0(BattleEffectSlot *arg0, MATRIX *arg1) {
    struct EffectAttachment *attach;
    func_801903C0_work *work = func_800B3698(sizeof(func_801903C0_work));

    attach = &arg0->unk060;
    CompMatrix(arg1, &arg0->mtx, &work->unk0);
    func_800BD1B4(attach, &work->unk0);
    work->unk20.unk04 = D_801A9938;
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
    func_800B36B8(sizeof(func_801903C0_work));
}

static void func_801904B0(BattleEffectSlot *arg0, s32 arg1, s32 arg2) {
    RECT rect;
    D_800F05F0_Entry *entry = (D_800F05F0_Entry *)arg0->unk084;
    func_801904B0_record *record;
    u8 *offsets;
    u8 *pair;
    s32 page;
    s32 x;
    s32 y;
    s32 i;

    offsets = entry->unk30;
    if (offsets != NULL && offsets[arg1] != 0) {
        record = (func_801904B0_record *)(offsets + offsets[arg1]);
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

static void func_801905B8(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2) {
    arg2->vx = arg0->vy * arg1->vz - arg1->vy * arg0->vz;
    arg2->vy = arg1->vx * arg0->vz - arg0->vx * arg1->vz;
    arg2->vz = arg0->vx * arg1->vy - arg1->vx * arg0->vy;
}

static void func_8019064C(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
    SVECTOR edge1;
    SVECTOR edge2;

    edge1.vx = arg1->vx - arg0->vx;
    edge1.vy = arg1->vy - arg0->vy;
    edge1.vz = arg1->vz - arg0->vz;
    edge2.vx = arg2->vx - arg0->vx;
    edge2.vy = arg2->vy - arg0->vy;
    edge2.vz = arg2->vz - arg0->vz;
    func_801905B8(&edge1, &edge2, arg3);
    VectorNormalSS(arg3, arg3);
    arg3->pad = -((arg3->vx * arg0->vx + arg3->vy * arg0->vy + arg3->vz * arg0->vz) >> 12);
}

static void func_80190750(SVECTOR *arg0, SVECTOR *arg1) {
    arg1->pad = -((arg1->vx * arg0->vx + arg1->vy * arg0->vy + arg1->vz * arg0->vz) >> 12);
}

static void func_801907A4(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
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

static void func_80190950(func_8019228C_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3, SVECTOR *arg4) {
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

static void func_80190A90(func_8019228C_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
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

static void func_80190BA4(func_8019228C_arg0 *arg0) {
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

static void func_80190C94(func_8019228C_arg0 *arg0) {
    s32 base;

    if (arg0->unk58[3].unk8 != 0) {
        func_801907A4(&arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unkB8, &arg0->unk58[3].unk0);
    }
    if (arg0->unk58[4].unk8 != 0) {
        func_801907A4(&arg0->unk58[1].unk0, &arg0->unk58[2].unk0, &arg0->unkB8, &arg0->unk58[4].unk0);
    }
    if (arg0->unk58[5].unk8 != 0) {
        func_801907A4(&arg0->unk58[2].unk0, &arg0->unk58[0].unk0, &arg0->unkB8, &arg0->unk58[5].unk0);
    }
    base = arg0->unk2C * 8;
    switch (arg0->unk2C) {
    case 1:
    case 2:
    case 4:
        if (arg0->unkC8.ptrs[base + 3]->unkC > 0) {
            func_80190A90(arg0, &arg0->unkC8.ptrs[base]->unk0, &arg0->unkC8.ptrs[base + 1]->unk0, &arg0->unkC8.ptrs[base + 2]->unk0);
        } else {
            func_80190A90(arg0, &arg0->unkC8.ptrs[base + 4]->unk0, &arg0->unkC8.ptrs[base + 5]->unk0, &arg0->unkC8.ptrs[base + 6]->unk0);
        }
        break;
    case 3:
    case 5:
    case 6:
        if (arg0->unkC8.ptrs[base + 3]->unkC > 0) {
            func_80190A90(arg0, &arg0->unkC8.ptrs[base]->unk0, &arg0->unkC8.ptrs[base + 1]->unk0, &arg0->unkC8.ptrs[base + 2]->unk0);
        } else {
            func_80190950(arg0, &arg0->unkC8.ptrs[base + 4]->unk0, &arg0->unkC8.ptrs[base + 5]->unk0, &arg0->unkC8.ptrs[base + 6]->unk0, &arg0->unkC8.ptrs[base + 7]->unk0);
        }
        break;
    }
}

static void func_80190DE0(func_8019228C_arg0 *arg0) {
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
                arg0->unk58[3].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_1;
            }
            if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
                arg0->unk58[4].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_2;
            }
            if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
                arg0->unk58[5].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_4;
            }
            arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
            if (arg0->unk2C != 0) {
                func_80190C94(arg0);
            } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
                func_80190A90(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
            }
        }
    }
    arg0->unk28 = (s32 *)rec;
}

static void func_801910A0(func_8019228C_arg0 *arg0) {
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
                arg0->unk58[3].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_1;
            }
            if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
                arg0->unk58[4].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_2;
            }
            if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
                arg0->unk58[5].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_4;
            }
            arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
            if (arg0->unk2C != 0) {
                func_80190C94(arg0);
            } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
                func_80190A90(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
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
                arg0->unk58[3].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_1;
            }
            if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
                arg0->unk58[4].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_2;
            }
            if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
                arg0->unk58[5].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_4;
            }
            arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
            if (arg0->unk2C != 0) {
                func_80190C94(arg0);
            } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
                func_80190A90(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
            }
        }
    }
    arg0->unk28 = (s32 *)rec;
}

static POLY_FT3 *func_80191568(func_8019228C_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3) {
    func_8019228C_arg0_unk58 *base;
    s32 i;

    if (!(arg0->unk24 & FUNC_8019228C_ARG0_UNK24_FLAG_2000)) {
        arg0->unk20 = arg0->unk1C + 2;
    }
    arg0->unk28 = (s32 *)((u8 *)arg0->unk1C + arg0->unk1C[0]); // unk1C[0] is an offset in bytes
    gte_func_801A0774(&arg0->unkB8);
    base = arg0->unk58;
    for (i = 0; i < D_801A9A24_COUNT; i++) {
        arg0->unkC8.ptrs[i] = &base[D_801A9A24[i]];
    }
    arg0->unk3C = arg1;
    arg0->unk40 = arg2;
    arg0->unk44 = arg3;
    arg0->unk28 += 2;
    if (*arg0->unk28 != 0) {
        func_80190DE0(arg0);
    } else {
        arg0->unk28++;
    }
    if (*arg0->unk28 != 0) {
        func_801910A0(arg0);
    } else {
        arg0->unk28++;
    }
    return arg0->unk44;
}

static POLY_FT3 *func_80191688(func_8019228C_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3) {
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
            arg0->unk58[3].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_1;
        }
        if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
            arg0->unk58[4].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_2;
        }
        if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
            arg0->unk58[5].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_4;
        }
        arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
        if (arg0->unk2C != 0) {
            func_80190C94(arg0);
        } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
            func_80190A90(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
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
            arg0->unk58[3].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_1;
        }
        if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
            arg0->unk58[4].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_2;
        }
        if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
            arg0->unk58[5].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_4;
        }
        arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
        if (arg0->unk2C != 0) {
            func_80190C94(arg0);
        } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
            func_80190A90(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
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
            arg0->unk58[3].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_1;
        }
        if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
            arg0->unk58[4].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_2;
        }
        if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
            arg0->unk58[5].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_4;
        }
        arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
        if (arg0->unk2C != 0) {
            func_80190C94(arg0);
        } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
            func_80190A90(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
        }
    }
    return arg0->unk44;
}

#ifdef NON_MATCHING
s32 func_80191E20(EffectMesh *arg0, func_8019228C_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4) {
    func_8019228C_arg0_unk58 *base;
    EffectJoint *joints;
    MATRIX *mtx;
    SVECTOR *out;
    u32 *offsets;
    s16 *cursor;
    s32 partCount;
    s32 jointCount;
    s32 vertCount;
    s32 i;
    s32 j;
    s32 k;

    gte_func_801A0774(&arg1->unkB8);
    base = arg1->unk58;
    for (i = 0; i < D_801A9A24_COUNT; i++) {
        arg1->unkC8.ptrs[i] = &base[D_801A9A24[i]];
    }
    joints = arg0->skeleton->joints;
    offsets = arg0->parts;
    partCount = *offsets++;
    for (i = 0; i < partCount; i++) {
        cursor = (s16 *)((u8 *)arg0->parts + *offsets++);
        if (arg1->unk14 & (1 << i)) {
            jointCount = *cursor++;
            out = arg1->unk4;
            for (j = 0; j < jointCount; j++) {
                mtx = &joints[*cursor++].mtx;
                gte_SetRotMatrix(mtx);
                gte_SetTransMatrix(mtx);
                vertCount = *cursor++;
                for (k = 0; k < vertCount; k++) {
                    gte_func_801A2144_ld(cursor);
                    gte_rt();
                    gte_stsv(out);
                    cursor += 3;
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
            gte_SetRotMatrix(D_801ABCF8);
            gte_SetTransMatrix(D_801ABCF8);
            // The packet pointer is passed around as a word.
            arg4 = (s32)func_80191688(arg1, arg2, arg3, (POLY_FT3 *)arg4);
        }
    }
    return arg4;
}
#else
INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80191E20);
#endif

static void func_801920DC(func_8019228C_arg0 *arg0, BattleEffectSlot *arg1) {
    struct EffectAttachment *attach = &arg1->unk060;
    MATRIX *mtx = &arg0->unkC8.mtx;

    if (!(arg1->flags & BATTLE_SLOT_FLAG_UNK20)) {
        D_800FA5F0 = func_800BC060(arg1, D_800FA5E8->unk4064, 16, D_800FA5F0);
    }
    *mtx = arg1->mtx;
    D_801ABCF8 = &D_800F02C8;
    func_800BD1B4(attach, mtx);
    // D_800F085C is a byte cursor reused here as this pointer type.
    arg0->unk4 = (SVECTOR *)D_800F085C;
    // Written as one word: the match needs the cast, or gcc loads D_800FA5F0 too early.
    *(s32 *)&arg0->unk10 = arg1->unk028.word;
    arg0->unk14 = arg1->unk07C;
    D_800FA5F0 = func_80191E20(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800BC420(attach);
    if (arg1->unk078 != NULL && !(arg1->flags & BATTLE_SLOT_FLAG_UNK200)) {
        attach = arg1->unk078;
        arg0->unk14 = -1;
        // A bug in the original: func_80191E20 has already overwritten this matrix with pointers.
        CompMatrix(mtx, &((func_801920DC_unk078 *)arg1->unk078)->unk24, mtx);
        func_800BD1B4(attach, mtx);
        D_800FA5F0 = func_80191E20(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
        func_800BC420(attach);
    }
}

static void func_8019228C(func_8019228C_arg0 *arg0, BattleEffectSlot *arg1, MATRIX *arg2) {
    struct EffectAttachment *attach = &arg1->unk060;

    func_800BD1B4(attach, &arg1->mtx);
    // Written as one word: the match needs the cast, or gcc loads D_800FA5F0 too early.
    *(s32 *)&arg0->unk10 = arg1->unk028.word;
    arg0->unk18 = 0;
    D_801ABCF8 = arg2;
    arg0->unk14 = arg1->unk07C;
    D_800FA5F0 = func_80191E20(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800BC420(attach);
}

static s32 func_80192330(s16 **arg0) {
    s32 value;

    value = *(*arg0)++;
    if (value < 0) {
        value = D_801ABD02[-value];
    }
    return value;
}

static void func_80192364(s16 **arg0, SVECTOR *arg1) {
    arg1->vx = *(*arg0)++ * D_801ABE08;
    arg1->vy = *(*arg0)++;
    arg1->vz = *(*arg0)++;
}

static s32 func_801923B4(s32 arg0, s32 arg1) {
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

static s32 func_801924AC(func_801924AC_arg0 *arg0) {
    MATRIX m;
    VECTOR unused; // never used, but the stack frame only has the original's size with it
    func_801924AC_work *work;
    SVECTOR *other;
    VECTOR *delta;
    func_800C71D8_arg1 *points;
    s32 i;
    s32 count;
    s32 value;
    u16 command;

    work = func_800B3698(sizeof(func_801924AC_work));
    other = &work->unk8;
    delta = &work->unk10;
    points = &work->unk20;
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        if (arg0->unkC == 0) {
            D_801ABD24.unk2 = D_801ABD94.unk2 = 0;
        }
        while (D_801ABD24.unk2 == 0 || D_801ABD94.unk2 == 0) {
            command = *arg0->unk14++;
            if (command & FUNC_801924AC_FLAG_40) {
                D_801ABE00 = &D_801ABD24;
                D_801ABE04 = &D_801ABD94;
            } else {
                D_801ABE00 = &D_801ABD94;
                D_801ABE04 = &D_801ABD24;
            }
            D_801ABE00->unk0 = command & ~(FUNC_801924AC_FLAG_40 | FUNC_801924AC_FLAG_80);
            switch (D_801ABE00->unk0) {
            case 0:
                D_801ABE00->unk2 = func_80192330(&arg0->unk14);
                break;
            case 1:
                func_80192364(&arg0->unk14, &D_801ABE00->unk10);
                break;
            case 2:
                D_801ABE00->unk2 = func_80192330(&arg0->unk14);
                func_80192364(&arg0->unk14, &work->unk0);
                D_801ABE00->unk20.vx = (work->unk0.vx - D_801ABE00->unk10.vx) / D_801ABE00->unk2;
                D_801ABE00->unk20.vy = (work->unk0.vy - D_801ABE00->unk10.vy) / D_801ABE00->unk2;
                D_801ABE00->unk20.vz = (work->unk0.vz - D_801ABE00->unk10.vz) / D_801ABE00->unk2;
                break;
            case 3:
                D_801ABE00->unk2 = func_80192330(&arg0->unk14);
                D_801ABE00->unk28 = *arg0->unk14++;
                D_801ABE00->unk8 = ONE / D_801ABE00->unk2;
                D_801ABE00->unk4 = 0;
                D_801ABE00->unk18.vx = D_801ABE00->unk10.vx;
                D_801ABE00->unk18.vy = D_801ABE00->unk10.vy;
                D_801ABE00->unk18.vz = D_801ABE00->unk10.vz;
                func_80192364(&arg0->unk14, &work->unk0);
                D_801ABE00->unk20.vx = work->unk0.vx - D_801ABE00->unk10.vx;
                D_801ABE00->unk20.vy = work->unk0.vy - D_801ABE00->unk10.vy;
                D_801ABE00->unk20.vz = work->unk0.vz - D_801ABE00->unk10.vz;
                break;
            case 4:
                D_801ABE00->unk2 = func_80192330(&arg0->unk14);
                // The script word goes through i because the code doesn't match with another local.
                i = *arg0->unk14++;
                D_801ABE00->unk28 = i & 0xFFF0;
                D_801ABE00->unk2A = i & 0xF;
                D_801ABE00->unk8 = ONE / D_801ABE00->unk2;
                D_801ABE00->unk4 = 0;
                D_801ABE00->unk2C[0] = D_801ABE00->unk10;
                for (i = 1; i <= D_801ABE00->unk2A; i++) {
                    func_80192364(&arg0->unk14, &D_801ABE00->unk2C[i]);
                }
                break;
            case 5:
                work->unk0.vx = D_801ABE04->unk10.vx - D_801ABE00->unk10.vx;
                work->unk0.vy = D_801ABE04->unk10.vy - D_801ABE00->unk10.vy;
                work->unk0.vz = D_801ABE04->unk10.vz - D_801ABE00->unk10.vz;
                value = work->unk0.vx * work->unk0.vx + work->unk0.vy * work->unk0.vy + work->unk0.vz * work->unk0.vz;
                D_801ABE00->unk4 = SquareRoot0(value);
                D_801ABE00->unk18 = D_801ABE00->unk10;
                D_801ABE00->unk2 = func_80192330(&arg0->unk14);
                func_80192364(&arg0->unk14, &work->unk0);
                D_801ABE00->unk20.vx = (work->unk0.vx - D_801ABE00->unk10.vx) / D_801ABE00->unk2;
                D_801ABE00->unk20.vy = (work->unk0.vy - D_801ABE00->unk10.vy) / D_801ABE00->unk2;
                D_801ABE00->unk20.vz = (work->unk0.vz - D_801ABE00->unk10.vz) / D_801ABE00->unk2;
                switch (D_801ABE04->unk0) {
                case 2:
                    other->vx = D_801ABE04->unk10.vx + D_801ABE04->unk20.vx * D_801ABE00->unk2;
                    other->vy = D_801ABE04->unk10.vy + D_801ABE04->unk20.vy * D_801ABE00->unk2;
                    other->vz = D_801ABE04->unk10.vz + D_801ABE04->unk20.vz * D_801ABE00->unk2;
                    break;
                case 3:
                    other->vx = D_801ABE04->unk18.vx + D_801ABE04->unk20.vx;
                    other->vy = D_801ABE04->unk18.vy + D_801ABE04->unk20.vy;
                    other->vz = D_801ABE04->unk18.vz + D_801ABE04->unk20.vz;
                    break;
                case 4:
                    *other = D_801ABE00->unk2C[D_801ABE00->unk2A];
                    break;
                default:
                    *other = D_801ABE04->unk10;
                    break;
                }
                work->unk0.vx -= other->vx;
                work->unk0.vy -= other->vy;
                work->unk0.vz -= other->vz;
                value = work->unk0.vx * work->unk0.vx + work->unk0.vy * work->unk0.vy + work->unk0.vz * work->unk0.vz;
                D_801ABE00->unk8 = (SquareRoot0(value) - D_801ABE00->unk4) / D_801ABE00->unk2;
                break;
            case 6:
                D_800FA500 = *arg0->unk14++;
                break;
            case 7:
                D_801ABE00->unk2 = func_80192330(&arg0->unk14);
                D_801ABE00->unk4 = *arg0->unk14++ - D_800FA500;
                D_801ABE00->unk28 = D_800FA500;
                D_801ABE00->unk8 = D_801ABE00->unk2;
                break;
            case 8:
                D_800F02A0 = *arg0->unk14++ * D_801ABE08;
                break;
            case 9:
                D_801ABE00->unk2 = func_80192330(&arg0->unk14);
                D_801ABE00->unk4 = *arg0->unk14++ * D_801ABE08 - D_800F02A0;
                D_801ABE00->unk28 = D_800F02A0;
                D_801ABE00->unk8 = D_801ABE00->unk2;
                break;
            case 10:
                D_801ABE00->unk10 = (command & FUNC_801924AC_FLAG_40) ? D_800E3D70 : D_800E3D78;
                TransposeMatrix(arg0->unk18, &m);
                D_801ABE00->unk10.vx -= arg0->unk18->t[0];
                D_801ABE00->unk10.vy -= arg0->unk18->t[1];
                D_801ABE00->unk10.vz -= arg0->unk18->t[2];
                ApplyMatrixSV(&m, &D_801ABE00->unk10, &D_801ABE00->unk10);
                break;
            default:
                func_800B36B8(sizeof(func_801924AC_work));
                return 2;
            }
        }
        D_801ABE00 = &D_801ABD24;
        D_801ABE04 = &D_801ABD94;
        for (i = 0; i < 2; i++) {
            switch (D_801ABE00->unk0) {
            case 0:
            case 1:
                break;
            case 2:
                D_801ABE00->unk10.vx += D_801ABE00->unk20.vx;
                D_801ABE00->unk10.vy += D_801ABE00->unk20.vy;
                D_801ABE00->unk10.vz += D_801ABE00->unk20.vz;
                break;
            case 3:
                D_801ABE00->unk4 += D_801ABE00->unk8;
                value = func_801923B4(D_801ABE00->unk4, D_801ABE00->unk28);
                D_801ABE00->unk10.vx = D_801ABE00->unk18.vx + (D_801ABE00->unk20.vx * value >> 12);
                D_801ABE00->unk10.vy = D_801ABE00->unk18.vy + (D_801ABE00->unk20.vy * value >> 12);
                D_801ABE00->unk10.vz = D_801ABE00->unk18.vz + (D_801ABE00->unk20.vz * value >> 12);
                break;
            case 4:
                D_801ABE00->unk4 += D_801ABE00->unk8;
                value = func_801923B4(D_801ABE00->unk4, D_801ABE00->unk28);
                count = D_801ABE00->unk2A + 1;
                func_800C7134(count, D_801ABE00->unk2C, points->unk0);
                func_800C71D8(count, points, &D_801ABE00->unk10, value);
                break;
            case 5:
                D_801ABE00->unk18.vx += D_801ABE00->unk20.vx;
                D_801ABE00->unk18.vy += D_801ABE00->unk20.vy;
                D_801ABE00->unk18.vz += D_801ABE00->unk20.vz;
                D_801ABE00->unk4 += D_801ABE00->unk8;
                delta->vx = D_801ABE04->unk10.vx - D_801ABE00->unk18.vx;
                delta->vy = D_801ABE04->unk10.vy - D_801ABE00->unk18.vy;
                delta->vz = D_801ABE04->unk10.vz - D_801ABE00->unk18.vz;
                VectorNormalS(delta, &work->unk0);
                D_801ABE00->unk10.vx = D_801ABE04->unk10.vx - (work->unk0.vx * D_801ABE00->unk4 >> 12);
                D_801ABE00->unk10.vy = D_801ABE04->unk10.vy - (work->unk0.vy * D_801ABE00->unk4 >> 12);
                D_801ABE00->unk10.vz = D_801ABE04->unk10.vz - (work->unk0.vz * D_801ABE00->unk4 >> 12);
                break;
            case 7:
                count = D_801ABE00->unk4 * (D_801ABE00->unk8 - D_801ABE00->unk2 + 1) / D_801ABE00->unk8;
                D_800FA500 = D_801ABE00->unk28 + count;
                break;
            case 9:
                count = D_801ABE00->unk4 * (D_801ABE00->unk8 - D_801ABE00->unk2 + 1) / D_801ABE00->unk8;
                D_800F02A0 = D_801ABE00->unk28 + count;
                break;
            }
            D_801ABE00->unk2--;
            D_801ABE00 = &D_801ABD94;
            D_801ABE04 = &D_801ABD24;
        }
    }
    D_801ABE0C = D_800E3D70;
    D_801ABE14 = D_800E3D78;
    ApplyMatrixSV(arg0->unk18, &D_801ABD24.unk10, &work->unk0);
    work->unk0.vx += arg0->unk18->t[0];
    work->unk0.vy += arg0->unk18->t[1];
    work->unk0.vz += arg0->unk18->t[2];
    ApplyMatrixSV(arg0->unk18, &D_801ABD94.unk10, other);
    other->vx += arg0->unk18->t[0];
    other->vy += arg0->unk18->t[1];
    other->vz += arg0->unk18->t[2];
    D_800E3D70 = work->unk0;
    D_800E3D78 = *other;
    func_800B36B8(sizeof(func_801924AC_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        // Returning here as well keeps the instructions the same as the original's.
        return 0;
    }
    return 0;
}

static void func_8019338C(s16 *arg0, MATRIX *arg1, BattleEffectSlot *arg2) {
    func_801924AC_arg0 *task;

    task = func_800B2A84(&D_801AAD84, func_801924AC);
    task->unkC = 0;
    task->unkE = 0;
    task->unk14 = arg0;
    task->unk18 = arg1;
    task->unk1C = arg2;
    D_801ABE08 = 1;
}

static s32 func_801933FC(func_80193DC8_arg0 *arg0, u32 *arg1, s32 arg2, s32 arg3) {
    u16 *depths = arg0->unk2C;
    EffectMeshTri *tri = arg0->unk0;
    EffectMeshQuad *quad;
    SVECTOR *verts = arg0->unk4;
    POLY_FT3 *prim = (POLY_FT3 *)arg3;
    POLY_FT4 *prim4;
    u32 code;
    u32 uv1;
    s32 uv23;
    s32 index;
    s32 i;

    // The colour and code, and each corner's u, v and CLUT or texture page, are copied as one word.
    for (i = 0; i < arg0->unk8; i++, tri++, depths++) {
        if (arg0->unk44 < (*depths & 0x3FFF)) {
            continue;
        }
        gte_ldv3(&verts[tri->idx0 & EFFECT_MESH_INDEX_MASK], &verts[tri->idx1 & EFFECT_MESH_INDEX_MASK], &verts[tri->idx2 & EFFECT_MESH_INDEX_MASK]);
        gte_rtpt();
        prim->tag = EFFECT_PRIM_TAG(POLY_FT3);
        uv1 = *(u32 *)&tri->uv1;
        code = (uv1 & FUNC_80195524_ARG0_UNK28_FLAG_2000000) | EFFECT_PRIM_CODE(0x24);
        *(u32 *)&prim->r0 = arg0->unk1C | code;
        *(u32 *)&prim->u0 = tri->uv0;
        *(u32 *)&prim->u1 = uv1 & 0x1FFFFFF;
        gte_stflg(&arg0->unk54);
        if (arg0->unk54 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        gte_nclip();
        gte_stopz(&arg0->unk48);
        if (arg0->unk48 <= 0) {
            continue;
        }
        gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
        gte_avsz3();
        *(s32 *)&prim->u2 = *(s32 *)&tri->idx2 >> 16;
        gte_stotz(&arg0->unk50);
        index = arg0->unk50 >> arg2;
        addPrim(&arg1[index], prim);
        prim++;
    }
    quad = (EffectMeshQuad *)tri;
    prim4 = (POLY_FT4 *)prim;
    for (i = 0; i < arg0->unkA; i++, quad++, depths++) {
        if (arg0->unk44 < (*depths & 0x3FFF)) {
            continue;
        }
        gte_ldv3(&verts[quad->idx0 & EFFECT_MESH_INDEX_MASK], &verts[quad->idx1 & EFFECT_MESH_INDEX_MASK], &verts[quad->idx2 & EFFECT_MESH_INDEX_MASK]);
        gte_rtpt();
        prim4->tag = EFFECT_PRIM_TAG(POLY_FT4);
        uv1 = *(u32 *)&quad->uv1;
        code = (uv1 & FUNC_80195524_ARG0_UNK28_FLAG_2000000) | EFFECT_PRIM_CODE(0x2C);
        *(u32 *)&prim4->r0 = arg0->unk1C | code;
        *(u32 *)&prim4->u0 = quad->uv0;
        *(u32 *)&prim4->u1 = uv1 & 0x1FFFFFF;
        gte_stflg(&arg0->unk54);
        if (arg0->unk54 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        gte_nclip();
        gte_stopz(&arg0->unk48);
        if (arg0->unk48 <= 0) {
            continue;
        }
        gte_stsxy3(&prim4->x0, &prim4->x1, &prim4->x2);
        gte_ldv0(&verts[quad->idx3 & EFFECT_MESH_INDEX_MASK]);
        gte_rtps();
        uv23 = *(s32 *)&quad->uv2;
        *(s32 *)&prim4->u2 = uv23;
        *(s32 *)&prim4->u3 = uv23 >> 16;
        gte_stsxy(&prim4->x3);
        gte_avsz4();
        gte_stotz(&arg0->unk50);
        index = arg0->unk50 >> arg2;
        addPrim(&arg1[index], prim4);
        prim4++;
    }
    arg0->unk2C = depths;
    return (s32)prim4;
}

static void func_801937CC(func_80193DC8_arg0 *arg0) {
    u16 *depths = arg0->unk2C;
    EffectMeshTri *tri = arg0->unk0;
    EffectMeshQuad *quad;
    SVECTOR *verts = arg0->unk4;
    s32 x;
    s32 z;
    s32 i;

    for (i = 0; i < arg0->unk8; i++, tri++) {
        arg0->unk58[0] = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk58[1] = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk58[2] = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
        x = (arg0->unk58[0].vx + arg0->unk58[1].vx + arg0->unk58[2].vx) / 3;
        z = (arg0->unk58[0].vz + arg0->unk58[1].vz + arg0->unk58[2].vz) / 3;
        x = SquareRoot0(x * x + z * z);
        *depths++ |= x / 150;
    }
    quad = (EffectMeshQuad *)tri;
    for (i = 0; i < arg0->unkA; i++, quad++) {
        arg0->unk58[0] = verts[quad->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk58[1] = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk58[2] = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
        arg0->unk58[3] = verts[quad->idx3 & EFFECT_MESH_INDEX_MASK];
        x = (arg0->unk58[0].vx + arg0->unk58[1].vx + arg0->unk58[2].vx + arg0->unk58[3].vx) / 4;
        z = (arg0->unk58[0].vz + arg0->unk58[1].vz + arg0->unk58[2].vz + arg0->unk58[3].vz) / 4;
        x = SquareRoot0(x * x + z * z);
        *depths++ |= x / 150;
    }
    arg0->unk2C = depths;
}

static s32 func_80193B34(EffectMesh *arg0, func_80193DC8_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4) {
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
            out = arg1->unk4;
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
            arg1->unk8 = *cursor++;
            arg1->unkA = *cursor++;
            arg1->unkC = *cursor++;
            arg1->unkE = *cursor;
            cursor += 3;
            arg1->unk0 = (EffectMeshTri *)cursor;
            gte_SetFarColor(255, 255, 255);
            gte_SetRotMatrix(&D_801AAE64);
            gte_SetTransMatrix(&D_801AAE64);
            if (arg1->unk44 != 0) {
                arg4 = func_801933FC(arg1, arg2, arg3, arg4);
            } else {
                func_801937CC(arg1);
            }
        }
    }
    return arg4;
}

static void func_80193DC8(func_80193DC8_arg0 *arg0, BattleEffectSlot *arg1) {
    struct EffectAttachment *attach = &arg1->unk060;

    func_800BD1B4(attach, &arg1->mtx);
    arg0->unk4 = (SVECTOR *)D_801A9938; // the buffer holds the turned vertices here
    arg0->unk18 = 320;
    arg0->unk14 = 0;
    arg0->unk16 = 0;
    arg0->unk1A = 216;
    arg0->unk1C = arg1->unk028.word;
    arg0->unk20 = arg1->unk07C;
    arg0->unk28 = arg0->unk29 = arg0->unk2A = arg1->unk7;
    arg0->unk10 = D_800FA4FC;
    D_800FA5F0 = func_80193B34(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800BC420(attach);
}

static void func_80193E9C(func_80195524_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3, SVECTOR *arg4) {
    POLY_FT4 *prim = arg0->unk34;
    u32 code;

    gte_ldv3(arg1, arg2, arg3);
    gte_rtpt();
    arg0->unk3C = arg0->unk20.word & FUNC_80195524_ARG0_UNK28_FLAG_2000000 ? 0x1FFFFFF : 0x19FFFFF;
    setlen(prim, 9);
    // The colour and code, and each corner's u, v and CLUT or texture page, are copied as one word.
    code = (arg0->unk28 & FUNC_80195524_ARG0_UNK28_FLAG_2000000) | EFFECT_PRIM_CODE(0x2C);
    *(u32 *)&prim->r0 = arg0->unk20.word | code;
    *(u32 *)&prim->u0 = arg0->unk24;
    *(u32 *)&prim->u1 = arg0->unk28 & arg0->unk3C;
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
    gte_stotz(&arg0->unk40);
    addPrim(&arg0->unk2C[arg0->unk40 >> arg0->unk30], prim);
    prim++;
    arg0->unk34 = prim;
}

static void func_8019401C(func_80195524_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
    POLY_FT3 *prim = (POLY_FT3 *)arg0->unk34;
    u32 code;

    gte_ldv3(arg1, arg2, arg3);
    gte_rtpt();
    arg0->unk3C = arg0->unk20.word & FUNC_80195524_ARG0_UNK28_FLAG_2000000 ? 0x1FFFFFF : 0x19FFFFF;
    setlen(prim, 7);
    // The colour and code, and each corner's u, v and CLUT or texture page, are copied as one word.
    code = (arg0->unk28 & FUNC_80195524_ARG0_UNK28_FLAG_2000000) | EFFECT_PRIM_CODE(0x24);
    *(u32 *)&prim->r0 = arg0->unk20.word | code;
    *(u32 *)&prim->u0 = arg0->unk24;
    *(u32 *)&prim->u1 = arg0->unk28 & arg0->unk3C;
    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
    gte_avsz3();
    // The pad of each vector holds the corner's u and v.
    *(u16 *)&prim->u0 = arg1->pad;
    *(u16 *)&prim->u1 = arg2->pad;
    *(u16 *)&prim->u2 = arg3->pad;
    gte_stotz(&arg0->unk40);
    addPrim(&arg0->unk2C[arg0->unk40 >> arg0->unk30], prim);
    prim++;
    arg0->unk34 = (POLY_FT4 *)prim;
}

static void func_80194170(func_80195524_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3, SVECTOR *arg4) {
    POLY_FT4 *prim = arg0->unk34;
    u32 code;

    gte_ldv3(arg1, arg2, arg3);
    gte_rtpt();
    setlen(prim, 9);
    // The colour and code, and each corner's u, v and CLUT or texture page, are copied as one word.
    code = (arg0->unk28 & FUNC_80195524_ARG0_UNK28_FLAG_2000000) | EFFECT_PRIM_CODE(0x2C);
    *(u32 *)&prim->r0 = arg0->unk20.word | code;
    *(u32 *)&prim->u0 = arg0->unk24;
    *(u32 *)&prim->u1 = arg0->unk28 & 0x1FFFFFF;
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
    gte_stotz(&arg0->unk40);
    addPrim(&arg0->unk2C[arg0->unk40 >> arg0->unk30], prim);
    prim++;
    arg0->unk34 = prim;
}

static void func_801942CC(func_80195524_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
    POLY_FT3 *prim = (POLY_FT3 *)arg0->unk34;
    u32 code;

    gte_ldv3(arg1, arg2, arg3);
    gte_rtpt();
    setlen(prim, 7);
    // The colour and code, and each corner's u, v and CLUT or texture page, are copied as one word.
    code = (arg0->unk28 & FUNC_80195524_ARG0_UNK28_FLAG_2000000) | EFFECT_PRIM_CODE(0x24);
    *(u32 *)&prim->r0 = arg0->unk20.word | code;
    *(u32 *)&prim->u0 = arg0->unk24;
    *(u32 *)&prim->u1 = arg0->unk28 & 0x1FFFFFF;
    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
    gte_avsz3();
    // The pad of each vector holds the corner's u and v.
    *(u16 *)&prim->u0 = arg1->pad;
    *(u16 *)&prim->u1 = arg2->pad;
    *(u16 *)&prim->u2 = arg3->pad;
    gte_stotz(&arg0->unk40);
    addPrim(&arg0->unk2C[arg0->unk40 >> arg0->unk30], prim);
    prim++;
    arg0->unk34 = (POLY_FT4 *)prim;
}

static void func_801943FC(func_80195524_arg0 *arg0) {
    POLY_FT3 *prim = (POLY_FT3 *)arg0->unk34;
    u32 code;

    setlen(prim, 7);
    // The colour and code, and each corner's u, v and CLUT or texture page, are copied as one word.
    code = (arg0->unk28 & FUNC_80195524_ARG0_UNK28_FLAG_2000000) | EFFECT_PRIM_CODE(0x24);
    *(u32 *)&prim->r0 = arg0->unk20.word | code;
    *(u32 *)&prim->u0 = arg0->unk24;
    *(u32 *)&prim->u1 = arg0->unk28 & 0x1FFFFFF;
    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
    gte_avsz3();
    // The pad of each vector holds the corner's u and v.
    *(u16 *)&prim->u0 = arg0->unk48[0].unk0.pad;
    *(u16 *)&prim->u1 = arg0->unk48[1].unk0.pad;
    *(u16 *)&prim->u2 = arg0->unk48[2].unk0.pad;
    gte_stotz(&arg0->unk40);
    addPrim(&arg0->unk2C[arg0->unk40 >> arg0->unk30], prim);
    prim++;
    arg0->unk34 = (POLY_FT4 *)prim;
}

static void func_80194508(func_80195524_arg0 *arg0) {
    s32 base;

    if (arg0->unk48[3].unk8 != 0) {
        func_801907A4(&arg0->unk48[0].unk0, &arg0->unk48[1].unk0, &arg0->unkA8, &arg0->unk48[3].unk0);
    }
    if (arg0->unk48[4].unk8 != 0) {
        func_801907A4(&arg0->unk48[1].unk0, &arg0->unk48[2].unk0, &arg0->unkA8, &arg0->unk48[4].unk0);
    }
    if (arg0->unk48[5].unk8 != 0) {
        func_801907A4(&arg0->unk48[2].unk0, &arg0->unk48[0].unk0, &arg0->unkA8, &arg0->unk48[5].unk0);
    }
    base = arg0->unk1C * 8;
    switch (arg0->unk1C) {
    case 1:
    case 2:
    case 4:
        if (arg0->unkB8[base + 3]->unkC > 0) {
            func_801942CC(arg0, &arg0->unkB8[base + 4]->unk0, &arg0->unkB8[base + 5]->unk0, &arg0->unkB8[base + 6]->unk0);
            gte_SetRotMatrix(&arg0->unk1B8);
            gte_SetTransMatrix(&arg0->unk1B8);
            if (arg0->unk38 > 0) {
                func_801942CC(arg0, &arg0->unkB8[base]->unk0, &arg0->unkB8[base + 1]->unk0, &arg0->unkB8[base + 2]->unk0);
            } else {
                func_8019401C(arg0, &arg0->unkB8[base]->unk0, &arg0->unkB8[base + 1]->unk0, &arg0->unkB8[base + 2]->unk0);
            }
        } else {
            func_801942CC(arg0, &arg0->unkB8[base]->unk0, &arg0->unkB8[base + 1]->unk0, &arg0->unkB8[base + 2]->unk0);
            gte_SetRotMatrix(&arg0->unk1B8);
            gte_SetTransMatrix(&arg0->unk1B8);
            if (arg0->unk38 > 0) {
                func_801942CC(arg0, &arg0->unkB8[base + 4]->unk0, &arg0->unkB8[base + 5]->unk0, &arg0->unkB8[base + 6]->unk0);
            } else {
                func_8019401C(arg0, &arg0->unkB8[base + 4]->unk0, &arg0->unkB8[base + 5]->unk0, &arg0->unkB8[base + 6]->unk0);
            }
        }
        break;
    case 3:
    case 5:
    case 6:
        if (arg0->unkB8[base + 3]->unkC > 0) {
            func_80194170(arg0, &arg0->unkB8[base + 4]->unk0, &arg0->unkB8[base + 5]->unk0, &arg0->unkB8[base + 6]->unk0, &arg0->unkB8[base + 7]->unk0);
            gte_SetRotMatrix(&arg0->unk1B8);
            gte_SetTransMatrix(&arg0->unk1B8);
            if (arg0->unk38 > 0) {
                func_801942CC(arg0, &arg0->unkB8[base]->unk0, &arg0->unkB8[base + 1]->unk0, &arg0->unkB8[base + 2]->unk0);
            } else {
                func_8019401C(arg0, &arg0->unkB8[base]->unk0, &arg0->unkB8[base + 1]->unk0, &arg0->unkB8[base + 2]->unk0);
            }
        } else {
            func_801942CC(arg0, &arg0->unkB8[base]->unk0, &arg0->unkB8[base + 1]->unk0, &arg0->unkB8[base + 2]->unk0);
            gte_SetRotMatrix(&arg0->unk1B8);
            gte_SetTransMatrix(&arg0->unk1B8);
            if (arg0->unk38 > 0) {
                func_80194170(arg0, &arg0->unkB8[base + 4]->unk0, &arg0->unkB8[base + 5]->unk0, &arg0->unkB8[base + 6]->unk0, &arg0->unkB8[base + 7]->unk0);
            } else {
                func_80193E9C(arg0, &arg0->unkB8[base + 4]->unk0, &arg0->unkB8[base + 5]->unk0, &arg0->unkB8[base + 6]->unk0, &arg0->unkB8[base + 7]->unk0);
            }
        }
        break;
    }
    gte_SetRotMatrix(&arg0->unk198);
    gte_SetTransMatrix(&arg0->unk198);
}

static POLY_FT4 *func_801948AC(func_80195524_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT4 *arg3) {
    EffectMeshTri *tri = arg0->unk0;
    EffectMeshQuad *quad;
    SVECTOR *verts = arg0->unk4;
    s32 uv23;
    s32 i;

    // Each pair of u, v and CLUT or texture page is copied as one word.
    arg0->unk2C = arg1;
    arg0->unk30 = arg2;
    arg0->unk34 = arg3;
    for (i = 0; i < arg0->unk8; i++, tri++) {
        arg0->unk48[0].unk0 = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk48[1].unk0 = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk48[2].unk0 = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
        gte_ldv3(&arg0->unk48[0].unk0, &arg0->unk48[1].unk0, &arg0->unk48[2].unk0);
        gte_rtpt();
        arg0->unk24 = tri->uv0;
        arg0->unk28 = *(u32 *)&tri->uv1;
        arg0->unk48[0].unk0.pad = arg0->unk24;
        arg0->unk48[1].unk0.pad = arg0->unk28;
        // Read through the word at idx2: the match needs it, or gcc bases the record pointer on uv2.
        arg0->unk48[2].unk0.pad = *(u32 *)&tri->idx2 >> 16;
        gte_stflg(&arg0->unk44);
        if (arg0->unk44 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        gte_nclip();
        gte_stopz(&arg0->unk38);
        gte_mvmva(1, 1, 0, 1, 0);
        arg0->unk48[3].unk8 = 0;
        gte_func_801A00DC(&arg0->unk48[3].unkC);
        gte_mvmva(1, 1, 1, 1, 0);
        arg0->unk48[4].unk8 = 0;
        gte_func_801A00DC(&arg0->unk48[4].unkC);
        gte_mvmva(1, 1, 2, 1, 0);
        arg0->unk48[5].unk8 = 0;
        gte_func_801A00DC(&arg0->unk48[5].unkC);
        if (arg0->unk48[3].unkC != 0 && (arg0->unk48[3].unkC ^ arg0->unk48[4].unkC) < 0) {
            arg0->unk48[3].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_1;
        }
        if (arg0->unk48[4].unkC != 0 && (arg0->unk48[4].unkC ^ arg0->unk48[5].unkC) < 0) {
            arg0->unk48[4].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_2;
        }
        if (arg0->unk48[5].unkC != 0 && (arg0->unk48[5].unkC ^ arg0->unk48[3].unkC) < 0) {
            arg0->unk48[5].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_4;
        }
        arg0->unk1C = arg0->unk48[3].unk8 | arg0->unk48[4].unk8 | arg0->unk48[5].unk8;
        if (arg0->unk1C != 0) {
            func_80194508(arg0);
        } else if ((arg0->unk48[3].unkC | arg0->unk48[4].unkC | arg0->unk48[5].unkC) > 0) {
            gte_SetRotMatrix(&arg0->unk1B8);
            gte_SetTransMatrix(&arg0->unk1B8);
            if (arg0->unk38 > 0) {
                func_801942CC(arg0, &arg0->unk48[0].unk0, &arg0->unk48[1].unk0, &arg0->unk48[2].unk0);
            } else {
                func_8019401C(arg0, &arg0->unk48[0].unk0, &arg0->unk48[1].unk0, &arg0->unk48[2].unk0);
            }
            gte_SetRotMatrix(&arg0->unk198);
            gte_SetTransMatrix(&arg0->unk198);
        } else if (arg0->unk38 > 0) {
            func_801943FC(arg0);
        }
    }
    quad = (EffectMeshQuad *)tri;
    for (i = 0; i < arg0->unkA; i++, quad++) {
        arg0->unk48[0].unk0 = verts[quad->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk48[1].unk0 = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk48[2].unk0 = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
        gte_ldv3(&arg0->unk48[0].unk0, &arg0->unk48[1].unk0, &arg0->unk48[2].unk0);
        gte_rtpt();
        arg0->unk24 = quad->uv0;
        arg0->unk28 = *(u32 *)&quad->uv1;
        arg0->unk48[0].unk0.pad = arg0->unk24;
        arg0->unk48[1].unk0.pad = arg0->unk28;
        uv23 = *(s32 *)&quad->uv2;
        arg0->unk48[2].unk0.pad = uv23;
        gte_stflg(&arg0->unk44);
        if (arg0->unk44 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        gte_nclip();
        gte_stopz(&arg0->unk38);
        gte_mvmva(1, 1, 0, 1, 0);
        arg0->unk48[3].unk8 = 0;
        gte_func_801A00DC(&arg0->unk48[3].unkC);
        gte_mvmva(1, 1, 1, 1, 0);
        arg0->unk48[4].unk8 = 0;
        gte_func_801A00DC(&arg0->unk48[4].unkC);
        gte_mvmva(1, 1, 2, 1, 0);
        arg0->unk48[5].unk8 = 0;
        gte_func_801A00DC(&arg0->unk48[5].unkC);
        if (arg0->unk48[3].unkC != 0 && (arg0->unk48[3].unkC ^ arg0->unk48[4].unkC) < 0) {
            arg0->unk48[3].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_1;
        }
        if (arg0->unk48[4].unkC != 0 && (arg0->unk48[4].unkC ^ arg0->unk48[5].unkC) < 0) {
            arg0->unk48[4].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_2;
        }
        if (arg0->unk48[5].unkC != 0 && (arg0->unk48[5].unkC ^ arg0->unk48[3].unkC) < 0) {
            arg0->unk48[5].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_4;
        }
        arg0->unk1C = arg0->unk48[3].unk8 | arg0->unk48[4].unk8 | arg0->unk48[5].unk8;
        if (arg0->unk1C != 0) {
            func_80194508(arg0);
        } else if ((arg0->unk48[3].unkC | arg0->unk48[4].unkC | arg0->unk48[5].unkC) > 0) {
            gte_SetRotMatrix(&arg0->unk1B8);
            gte_SetTransMatrix(&arg0->unk1B8);
            if (arg0->unk38 > 0) {
                func_801942CC(arg0, &arg0->unk48[0].unk0, &arg0->unk48[1].unk0, &arg0->unk48[2].unk0);
            } else {
                func_8019401C(arg0, &arg0->unk48[0].unk0, &arg0->unk48[1].unk0, &arg0->unk48[2].unk0);
            }
            gte_SetRotMatrix(&arg0->unk198);
            gte_SetTransMatrix(&arg0->unk198);
        } else if (arg0->unk38 > 0) {
            func_801943FC(arg0);
        }
        arg0->unk48[0].unk0 = verts[quad->idx3 & EFFECT_MESH_INDEX_MASK];
        arg0->unk48[1].unk0 = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk48[2].unk0 = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
        gte_ldv3(&arg0->unk48[0].unk0, &arg0->unk48[1].unk0, &arg0->unk48[2].unk0);
        gte_rtpt();
        arg0->unk48[0].unk0.pad = uv23 >> 16;
        arg0->unk48[1].unk0.pad = arg0->unk28;
        arg0->unk48[2].unk0.pad = uv23;
        gte_stflg(&arg0->unk44);
        gte_mvmva(1, 1, 0, 1, 0);
        arg0->unk48[3].unk8 = 0;
        gte_func_801A00DC(&arg0->unk48[3].unkC);
        gte_mvmva(1, 1, 1, 1, 0);
        arg0->unk48[4].unk8 = 0;
        gte_func_801A00DC(&arg0->unk48[4].unkC);
        gte_mvmva(1, 1, 2, 1, 0);
        arg0->unk48[5].unk8 = 0;
        gte_func_801A00DC(&arg0->unk48[5].unkC);
        if (arg0->unk48[3].unkC != 0 && (arg0->unk48[3].unkC ^ arg0->unk48[4].unkC) < 0) {
            arg0->unk48[3].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_1;
        }
        if (arg0->unk48[4].unkC != 0 && (arg0->unk48[4].unkC ^ arg0->unk48[5].unkC) < 0) {
            arg0->unk48[4].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_2;
        }
        if (arg0->unk48[5].unkC != 0 && (arg0->unk48[5].unkC ^ arg0->unk48[3].unkC) < 0) {
            arg0->unk48[5].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_4;
        }
        arg0->unk1C = arg0->unk48[3].unk8 | arg0->unk48[4].unk8 | arg0->unk48[5].unk8;
        if (arg0->unk1C != 0) {
            func_80194508(arg0);
        } else if ((arg0->unk48[3].unkC | arg0->unk48[4].unkC | arg0->unk48[5].unkC) > 0) {
            gte_SetRotMatrix(&arg0->unk1B8);
            gte_SetTransMatrix(&arg0->unk1B8);
            if (arg0->unk38 > 0) {
                func_801942CC(arg0, &arg0->unk48[0].unk0, &arg0->unk48[1].unk0, &arg0->unk48[2].unk0);
            } else {
                func_8019401C(arg0, &arg0->unk48[0].unk0, &arg0->unk48[1].unk0, &arg0->unk48[2].unk0);
            }
            gte_SetRotMatrix(&arg0->unk198);
            gte_SetTransMatrix(&arg0->unk198);
        } else if (arg0->unk38 > 0) {
            func_801943FC(arg0);
        }
    }
    return arg0->unk34;
}

#ifdef NON_MATCHING
s32 func_8019527C(EffectMesh *arg0, func_80195524_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4) {
    func_8019228C_arg0_unk58 *base;
    EffectJoint *joints;
    MATRIX *mtx;
    SVECTOR *out;
    u32 *offsets;
    s16 *cursor;
    s32 partCount;
    s32 jointCount;
    s32 vertCount;
    s32 i;
    s32 j;
    s32 k;

    gte_func_801A0774(&arg1->unkA8);
    base = arg1->unk48;
    for (i = 0; i < D_801A9A24_COUNT; i++) {
        arg1->unkB8[i] = &base[D_801A9A24[i]];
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
                for (k = 0; k < vertCount; k++) {
                    gte_func_801A2144_ld(cursor);
                    gte_rt();
                    gte_stsv(out);
                    cursor += 3;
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
            gte_SetRotMatrix(&arg1->unk198);
            gte_SetTransMatrix(&arg1->unk198);
            // The packet pointer is passed around as a word.
            arg4 = (s32)func_801948AC(arg1, arg2, arg3, (POLY_FT4 *)arg4);
        }
    }
    return arg4;
}
#else
INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019527C);
#endif

static void func_80195524(func_80195524_arg0 *arg0, BattleEffectSlot *arg1, MATRIX *arg2) {
    struct EffectAttachment *attach = &arg1->unk060;

    if (!(arg1->flags & BATTLE_SLOT_FLAG_UNK20)) {
        D_800FA5F0 = func_800BC060(arg1, D_800FA5E8->unk4064, 16, D_800FA5F0);
    }
    CompMatrix(&D_800F02C8, &arg1->mtx, &arg0->unk198);
    CompMatrix(&D_800F02C8, arg2, &arg0->unk1B8);
    // D_800F085C is a byte cursor reused here as this pointer type.
    arg0->unk4 = (SVECTOR *)D_800F085C;
    arg0->unk20.word = arg1->unk028.word;
    arg0->unk10 = arg1->unk07C;
    D_800FA5F0 = func_8019527C(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800BC420(attach);
}

static POLY_FT4 *func_80195624(func_80195524_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT4 *arg3) {
    func_80195624_tri *tri = (func_80195624_tri *)arg0->unk0;
    func_80195624_quad *quad;
    SVECTOR *verts = arg0->unk4;
    s32 uv23;
    s32 i;

    // Each pair of u, v and CLUT or texture page is copied as one word.
    arg0->unk2C = arg1;
    arg0->unk30 = arg2;
    arg0->unk34 = arg3;
    for (i = 0; i < arg0->unkC; i++, tri++) {
        arg0->unk48[0].unk0 = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk48[1].unk0 = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk48[2].unk0 = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
        gte_ldv3(&arg0->unk48[0].unk0, &arg0->unk48[1].unk0, &arg0->unk48[2].unk0);
        gte_rtpt();
        arg0->unk20.word = tri->unk10 & (EFFECT_PRIM_CODE(0x02) | EFFECT_PRIM_RGB);
        arg0->unk24 = tri->uv0;
        arg0->unk28 = *(u32 *)&tri->uv1;
        arg0->unk48[0].unk0.pad = arg0->unk24;
        arg0->unk48[1].unk0.pad = arg0->unk28;
        // Read through the word at idx2: the match needs it, or gcc bases the record pointer on uv2.
        arg0->unk48[2].unk0.pad = *(u32 *)&tri->idx2 >> 16;
        gte_stflg(&arg0->unk44);
        if (arg0->unk44 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        gte_nclip();
        gte_stopz(&arg0->unk38);
        if (arg0->unk38 <= 0) {
            continue;
        }
        gte_mvmva(1, 1, 0, 1, 0);
        arg0->unk48[3].unk8 = 0;
        gte_func_801A00DC(&arg0->unk48[3].unkC);
        gte_mvmva(1, 1, 1, 1, 0);
        arg0->unk48[4].unk8 = 0;
        gte_func_801A00DC(&arg0->unk48[4].unkC);
        gte_mvmva(1, 1, 2, 1, 0);
        arg0->unk48[5].unk8 = 0;
        gte_func_801A00DC(&arg0->unk48[5].unkC);
        if (arg0->unk48[3].unkC != 0 && (arg0->unk48[3].unkC ^ arg0->unk48[4].unkC) < 0) {
            arg0->unk48[3].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_1;
        }
        if (arg0->unk48[4].unkC != 0 && (arg0->unk48[4].unkC ^ arg0->unk48[5].unkC) < 0) {
            arg0->unk48[4].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_2;
        }
        if (arg0->unk48[5].unkC != 0 && (arg0->unk48[5].unkC ^ arg0->unk48[3].unkC) < 0) {
            arg0->unk48[5].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_4;
        }
        gte_ldrgb(&arg0->unk20.cv);
        gte_lddp(arg0->unk18);
        gte_dpcs();
        arg0->unk1C = arg0->unk48[3].unk8 | arg0->unk48[4].unk8 | arg0->unk48[5].unk8;
        gte_strgb(&arg0->unk20.cv);
        if (arg0->unk1C != 0) {
            func_80194508(arg0);
        } else if ((arg0->unk48[3].unkC | arg0->unk48[4].unkC | arg0->unk48[5].unkC) > 0) {
            gte_SetRotMatrix(&arg0->unk1B8);
            gte_SetTransMatrix(&arg0->unk1B8);
            func_801942CC(arg0, &arg0->unk48[0].unk0, &arg0->unk48[1].unk0, &arg0->unk48[2].unk0);
            gte_SetRotMatrix(&arg0->unk198);
            gte_SetTransMatrix(&arg0->unk198);
        } else {
            func_801943FC(arg0);
        }
    }
    quad = (func_80195624_quad *)tri;
    for (i = 0; i < arg0->unkE; i++, quad++) {
        arg0->unk48[0].unk0 = verts[quad->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk48[1].unk0 = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk48[2].unk0 = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
        gte_ldv3(&arg0->unk48[0].unk0, &arg0->unk48[1].unk0, &arg0->unk48[2].unk0);
        gte_rtpt();
        arg0->unk20.word = quad->unk14 & (EFFECT_PRIM_CODE(0x02) | EFFECT_PRIM_RGB);
        arg0->unk24 = quad->uv0;
        arg0->unk28 = *(u32 *)&quad->uv1;
        arg0->unk48[0].unk0.pad = arg0->unk24;
        arg0->unk48[1].unk0.pad = arg0->unk28;
        uv23 = *(s32 *)&quad->uv2;
        arg0->unk48[2].unk0.pad = uv23;
        gte_stflg(&arg0->unk44);
        if (arg0->unk44 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        gte_nclip();
        gte_stopz(&arg0->unk38);
        if (arg0->unk38 <= 0) {
            continue;
        }
        gte_mvmva(1, 1, 0, 1, 0);
        arg0->unk48[3].unk8 = 0;
        gte_func_801A00DC(&arg0->unk48[3].unkC);
        gte_mvmva(1, 1, 1, 1, 0);
        arg0->unk48[4].unk8 = 0;
        gte_func_801A00DC(&arg0->unk48[4].unkC);
        gte_mvmva(1, 1, 2, 1, 0);
        arg0->unk48[5].unk8 = 0;
        gte_func_801A00DC(&arg0->unk48[5].unkC);
        if (arg0->unk48[3].unkC != 0 && (arg0->unk48[3].unkC ^ arg0->unk48[4].unkC) < 0) {
            arg0->unk48[3].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_1;
        }
        if (arg0->unk48[4].unkC != 0 && (arg0->unk48[4].unkC ^ arg0->unk48[5].unkC) < 0) {
            arg0->unk48[4].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_2;
        }
        if (arg0->unk48[5].unkC != 0 && (arg0->unk48[5].unkC ^ arg0->unk48[3].unkC) < 0) {
            arg0->unk48[5].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_4;
        }
        gte_ldrgb(&arg0->unk20.cv);
        gte_lddp(arg0->unk18);
        gte_dpcs();
        arg0->unk1C = arg0->unk48[3].unk8 | arg0->unk48[4].unk8 | arg0->unk48[5].unk8;
        gte_strgb(&arg0->unk20.cv);
        if (arg0->unk1C != 0) {
            func_80194508(arg0);
        } else if ((arg0->unk48[3].unkC | arg0->unk48[4].unkC | arg0->unk48[5].unkC) > 0) {
            gte_SetRotMatrix(&arg0->unk1B8);
            gte_SetTransMatrix(&arg0->unk1B8);
            func_801942CC(arg0, &arg0->unk48[0].unk0, &arg0->unk48[1].unk0, &arg0->unk48[2].unk0);
            gte_SetRotMatrix(&arg0->unk198);
            gte_SetTransMatrix(&arg0->unk198);
        } else {
            func_801943FC(arg0);
        }
        arg0->unk48[0].unk0 = verts[quad->idx3 & EFFECT_MESH_INDEX_MASK];
        arg0->unk48[1].unk0 = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk48[2].unk0 = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
        gte_ldv3(&arg0->unk48[0].unk0, &arg0->unk48[1].unk0, &arg0->unk48[2].unk0);
        gte_rtpt();
        arg0->unk48[0].unk0.pad = uv23 >> 16;
        arg0->unk48[1].unk0.pad = arg0->unk28;
        arg0->unk48[2].unk0.pad = uv23;
        gte_stflg(&arg0->unk44);
        gte_mvmva(1, 1, 0, 1, 0);
        arg0->unk48[3].unk8 = 0;
        gte_func_801A00DC(&arg0->unk48[3].unkC);
        gte_mvmva(1, 1, 1, 1, 0);
        arg0->unk48[4].unk8 = 0;
        gte_func_801A00DC(&arg0->unk48[4].unkC);
        gte_mvmva(1, 1, 2, 1, 0);
        arg0->unk48[5].unk8 = 0;
        gte_func_801A00DC(&arg0->unk48[5].unkC);
        if (arg0->unk48[3].unkC != 0 && (arg0->unk48[3].unkC ^ arg0->unk48[4].unkC) < 0) {
            arg0->unk48[3].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_1;
        }
        if (arg0->unk48[4].unkC != 0 && (arg0->unk48[4].unkC ^ arg0->unk48[5].unkC) < 0) {
            arg0->unk48[4].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_2;
        }
        if (arg0->unk48[5].unkC != 0 && (arg0->unk48[5].unkC ^ arg0->unk48[3].unkC) < 0) {
            arg0->unk48[5].unk8 = FUNC_8019228C_ARG0_UNK2C_FLAG_4;
        }
        arg0->unk1C = arg0->unk48[3].unk8 | arg0->unk48[4].unk8 | arg0->unk48[5].unk8;
        if (arg0->unk1C != 0) {
            func_80194508(arg0);
        } else if ((arg0->unk48[3].unkC | arg0->unk48[4].unkC | arg0->unk48[5].unkC) > 0) {
            gte_SetRotMatrix(&arg0->unk1B8);
            gte_SetTransMatrix(&arg0->unk1B8);
            func_801942CC(arg0, &arg0->unk48[0].unk0, &arg0->unk48[1].unk0, &arg0->unk48[2].unk0);
            gte_SetRotMatrix(&arg0->unk198);
            gte_SetTransMatrix(&arg0->unk198);
        } else {
            func_801943FC(arg0);
        }
    }
    return arg0->unk34;
}

#ifdef NON_MATCHING
s32 func_80196008(EffectMesh *arg0, func_80195524_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4) {
    func_8019228C_arg0_unk58 *base;
    EffectJoint *joints;
    MATRIX *mtx;
    SVECTOR *out;
    u32 *offsets;
    s16 *cursor;
    s32 partCount;
    s32 jointCount;
    s32 vertCount;
    s32 i;
    s32 j;
    s32 k;

    gte_func_801A0774(&arg1->unkA8);
    base = arg1->unk48;
    for (i = 0; i < D_801A9A24_COUNT; i++) {
        arg1->unkB8[i] = &base[D_801A9A24[i]];
    }
    joints = arg0->skeleton->joints;
    offsets = arg0->parts;
    partCount = *offsets++;
    gte_SetFarColor(arg1->unk14.r, arg1->unk14.g, arg1->unk14.b);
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
                for (k = 0; k < vertCount; k++) {
                    gte_func_801A2144_ld(cursor);
                    gte_rt();
                    gte_stsv(out);
                    cursor += 3;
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
            gte_SetRotMatrix(&arg1->unk198);
            gte_SetTransMatrix(&arg1->unk198);
            // The packet pointer is passed around as a word.
            arg4 = (s32)func_80195624(arg1, arg2, arg3, (POLY_FT4 *)arg4);
        }
    }
    return arg4;
}
#else
INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80196008);
#endif

static void func_801962D4(func_80195524_arg0 *arg0, MATRIX *arg1) {
    s32 i;

    arg0->unk198 = D_800F02C8;
    CompMatrix(&D_800F02C8, arg1, &arg0->unk1B8);
    // D_800F085C is a byte cursor reused here as this pointer type.
    arg0->unk4 = (SVECTOR *)D_800F085C;
    arg0->unk10 = -1;
    for (i = 0; i < 4; i++) {
        func_800BC420(&FUNC_801962D4_ENTRIES[i].unk14);
        if (FUNC_801962D4_ENTRIES[i].unk1_0) {
            arg0->unk14 = FUNC_801962D4_ENTRIES[i].unk28;
            arg0->unk18 = FUNC_801962D4_ENTRIES[i].unk2;
            D_800FA5F0 = func_80196008(&FUNC_801962D4_ENTRIES[i].mesh, arg0, &D_800FA5E8->unk0000[D_801A9ED4[i].unk0], D_801A9ED4[i].unk4, D_800FA5F0);
        }
    }
}

static void func_80196448(s32 (*arg0)(D_801AAD84_Node *)) {
    D_801AAD84_Node *task;

    task = func_800B2A84(&D_801AAD84, arg0);
    task->unkC = 0;
    task->unkE = 0;
}

static void func_80196474(s32 (*arg0)(D_801AAE24_Node *)) {
    D_801AAE24_Node *task;

    task = func_800B2A84(&D_801AAE24, arg0);
    task->unkC = 0;
    task->unkE = 0;
}

static void func_801964A0(MATRIX *arg0) {
    // The first eight elements are cleared as four packed words.
    *(s32 *)&arg0->m[0][0] = *(s32 *)&arg0->m[0][2] = *(s32 *)&arg0->m[1][1] = *(s32 *)&arg0->m[2][0] = 0;
    arg0->m[0][0] = arg0->m[1][1] = arg0->m[2][2] = ONE;
}

static void func_801964C4(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 1;
    }
}

static void func_801964F4(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 0;
    }
}

static void func_80196528(u8 arg0, u8 arg1, u8 arg2, s32 arg3) {
    TILE *tile;
    DR_TPAGE *mode;
    u32 colour = arg0 | (arg1 << 8) | (arg2 << 16) | EFFECT_PRIM_CODE(0x62);
    u32 xy = 0;
    u32 size = (8 << 16) | 160;
    s32 i;

    tile = (TILE *)D_800FA5F0;
    // The colour and code, the position and the size are each written as one word.
    for (i = 0; i < 27; i++) {
        setlen(tile, 3);
        *(u32 *)&tile->r0 = colour;
        *(u32 *)&tile->x0 = xy;
        *(u32 *)&tile->w = size;
        addPrim(&D_800FA5E8->ot[arg3], tile);
        tile++;
        setlen(tile, 3);
        *(u32 *)&tile->r0 = colour;
        *(u32 *)&tile->x0 = xy | 160;
        *(u32 *)&tile->w = size;
        addPrim(&D_800FA5E8->ot[arg3], tile);
        tile++;
        xy += 8 << 16;
    }
    mode = (DR_TPAGE *)tile;
    mode->tag = EFFECT_PRIM_TAG(DR_TPAGE);
    mode->code[0] = _get_mode(0, 1, 0x20);
    addPrim(&D_800FA5E8->ot[arg3], mode);
    mode++;
    D_800FA5F0 = (s32)mode;
}

static s32 func_801966A0(D_801AAD84_Node *arg0) {
    DR_MOVE *move;
    DR_TPAGE *prim;
    func_801966A0_sprite *sprite;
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
        sprite = (func_801966A0_sprite *)(prim + 1);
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
            sprite = (func_801966A0_sprite *)(prim + 1);
        }
        D_800FA5F0 = (s32)sprite;
    }
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        return (arg0->unkC >= arg0->unkE) * 2;
    }
    return 0;
}

static s32 func_801968F4(D_801AAD84_Node *arg0) {
    DR_TPAGE *prim;
    func_801966A0_sprite *sprite;
    RECT *rect;
    s32 tpage;
    s32 i;
    s32 j;

    if (arg0->unkC > 0) {
        prim = (DR_TPAGE *)D_800FA5F0;
        prim->tag = EFFECT_PRIM_TAG(DR_TPAGE);
        prim->code[0] = _get_mode(0, 1, 0x20);
        addPrim(D_800FA5E8->ot, prim);
        sprite = (func_801966A0_sprite *)(prim + 1);
        rect = &D_800FA5C0[D_800E3F78 ^ 1].disp;
        tpage = GetTPage(2, 0, rect->x, rect->y);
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
            j = tpage + i / 2;
            prim = (DR_TPAGE *)sprite;
            prim->tag = EFFECT_PRIM_TAG(DR_TPAGE);
            prim->code[0] = _get_mode(0, 0, j);
            addPrim(D_800FA5E8->ot, prim);
            sprite = (func_801966A0_sprite *)(prim + 1);
        }
        D_800FA5F0 = (s32)sprite;
    }
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        return (arg0->unkC >= arg0->unkE) * 2;
    }
    return 0;
}

static void func_80196B2C(s32 arg0, s16 arg1) {
    D_801AAD84_Node *task;

    if (arg0 != 0) {
        task = func_800B2A84(&D_801AAD84, func_801968F4);
    } else {
        task = func_800B2A84(&D_801AAD84, func_801966A0);
    }
    task->unkC = 0;
    task->unkE = arg1;
}

static s32 func_80196B88(func_80196B88_arg0 *arg0) {
    func_800C6DB4(arg0->unk18 / arg0->unkE * arg0->unkC, 0);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    return ++arg0->unkC >= arg0->unkE ? 2 : 0;
}

static s32 func_80196C38(func_80196B88_arg0 *arg0) {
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

static void func_80196CFC(void) {
    func_80196B88_arg0 *task;

    task = func_800B2A84(&D_801AAD84, func_80196B88);
    task->unkE = 16;
    task->unkC = 0;
    task->unk18 = 0x800;
}

static void func_80196D38(void) {
    func_80196B88_arg0 *task;

    task = func_800B2A84(&D_801AAD84, func_80196C38);
    task->unkE = 16;
    task->unkC = 0;
    task->unk18 = 0x800;
}

static s32 func_80196D74(D_801AAD84_Node *arg0) {
    s32 level;

    if (arg0->unkC < 4) {
        level = (arg0->unkC * 255 / 4) & 0xFF;
    } else if (arg0->unkC < 8) {
        level = 255;
    } else {
        level = (255 - (arg0->unkC - 8) * 255 / 16) & 0xFF;
    }
    func_80196528(level, level, level, 0);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 24) * 2;
}

static s32 func_80196E40(D_801AAD84_Node *arg0) {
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
    scale.vx = scale.vz = arg0->unk1C;
    scale.vy = arg0->unk20;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_801AAE64, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801A1AD4;
    // The colour is cleared as one word; the match needs the cast.
    *(u32 *)&prim->unk08.cv = 0;
    prim->flags = 0;
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 1, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 68) * 2;
}

static s32 func_80196F6C(D_801AAD84_Node *arg0) {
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
    CompMatrix(&D_801AAE64, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = arg0->unkE != 0 ? D_801A4FAC : D_801A44A4;
    prim->depth = arg0->unk22;
    // The colour is cleared as one word; the match needs the cast.
    *(u32 *)&prim->unk08.cv = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unkC++;
    return (arg0->unkC >= 68) * 2;
}

static s32 func_801970D0(D_801AAD84_Node *arg0) {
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
    CompMatrix(&D_801AAE64, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = arg0->unkE != 0 ? D_801A38B4 : D_801A2CC4;
    prim->depth = arg0->unk22;
    // The colour is cleared as one word; the match needs the cast.
    *(u32 *)&prim->unk08.cv = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unkC++;
    return (arg0->unkC >= 68) * 2;
}

static void func_8019722C(void) {
    D_801AAD84_Node *task;

    task = func_800B2A84(&D_801AAD84, func_80196E40);
    task->unkC = 0;
    task->unk10.vx = 0;
    task->unk10.vy = -7000;
    task->unk10.vz = 0;
    task->unk1C = 0x2400;
    task->unk20 = 0x3000;
    task = func_800B2A84(&D_801AAD84, func_80196F6C);
    task->unkC = 0;
    task->unkE = 0;
    task->unk10.vx = 0;
    task->unk10.vy = -7000;
    task->unk10.vz = 0;
    task->unk18 = rand() % 4096;
    task->unk1A = 4;
    task->unk1C = 0x2000;
    task->unk20 = 0x3000;
    task->unk22 = 0;
    task = func_800B2A84(&D_801AAD84, func_80196F6C);
    task->unkC = 0;
    task->unkE = 1;
    task->unk10.vx = 0;
    task->unk10.vy = -7000;
    task->unk10.vz = 0;
    task->unk18 = rand() % 4096;
    task->unk1A = 8;
    task->unk1C = 0x2000;
    task->unk20 = 0x3000;
    task->unk22 = 0x600;
    task = func_800B2A84(&D_801AAD84, func_801970D0);
    task->unkC = 0;
    task->unkE = 0;
    task->unk10.vx = 0;
    task->unk10.vy = -13000;
    task->unk10.vz = 0;
    task->unk18 = rand() % 4096;
    task->unk1A = 4;
    task->unk1C = 0x3400;
    task->unk22 = 0x800;
    task = func_800B2A84(&D_801AAD84, func_801970D0);
    task->unkC = 0;
    task->unkE = 1;
    task->unk10.vx = 0;
    task->unk10.vy = -14000;
    task->unk10.vz = 0;
    task->unk18 = rand() % 4096;
    task->unk1A = -4;
    task->unk1C = 0x3000;
    task->unk22 = 0x800;
}

static MATRIX *func_80197444(SVECTOR *arg0, s32 arg1, s32 arg2) {
    DVECTOR screen;

    D_801A9EF4.m[0][0] = D_801A9EF4.m[1][1] = D_801A9EF4.m[2][2] = arg1;
    SetRotMatrix(&D_800F02C8);
    SetTransMatrix(&D_800F02C8);
    gte_ldv0(arg0);
    gte_rtps();
    gte_stsxy(&screen);
    D_801A9EF4.t[0] = screen.vx - 160;
    D_801A9EF4.t[1] = screen.vy - 108;
    D_801A9EF4.t[2] = D_800FA500 + arg2;
    SetRotMatrix(&D_801A9EF4);
    SetTransMatrix(&D_801A9EF4);
    return &D_801A9EF4;
}

static s32 func_80197508(D_801AAD84_Node *arg0) {
    SVECTOR pos;
    MATRIX m;
    VECTOR vec;
    VECTOR dir;
    VECTOR axis;
    BattleSpritePrim *prim;
    s32 value;
    s32 i;

    vec.vx = 0;
    vec.vy = 0;
    vec.vz = -ONE;
    dir.vx = D_800E3D70.vx - arg0->unk10.vx;
    dir.vy = D_800E3D70.vy - arg0->unk10.vy;
    dir.vz = D_800E3D70.vz - arg0->unk10.vz;
    VectorNormal(&dir, &dir);
    func_800C6F88(func_800C6EAC(&vec, &dir, &axis), &m, &axis);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_8019F6DC;
    prim->flags = 4;
    if (arg0->unkC < 2) {
        i = arg0->unkC << 6;
    } else if (arg0->unkC < 10) {
        i = 128;
    } else {
        i = 128 - (arg0->unkC - 10) * 10;
    }
    if (arg0->unkC & 1) {
        i >>= 1;
    }
    *(u32 *)&prim->colour = i = (i << 16) | (i << 8);
    vec.vx = arg0->unk20 + 512;
    vec.vy = arg0->unk20 / 2 - 256;
    vec.vz = arg0->unkC * 45 - 3584;
    for (i = 0; i < D_801A993C_COUNT; i++) {
        value = D_801A993C[i].unk4 * 275 >> 9;
        pos.vx = value * vec.vx >> 12;
        pos.vy = value * vec.vy >> 12;
        pos.vz = value * vec.vz >> 12;
        ApplyMatrixSV(&m, &pos, &pos);
        pos.vx += m.t[0];
        pos.vy += m.t[1];
        pos.vz += m.t[2];
        func_80197444(&pos, D_801A993C[i].unk2, 0);
        prim->frame = D_801A993C[i].unk0;
        // The packet pointer is kept as the integer func_800CBC68 takes and returns.
        D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk20 += arg0->unk22;
    arg0->unk22 -= arg0->unk22 >> 4;
    arg0->unkC++;
    return (arg0->unkC >= 22) * 2;
}

static void func_80197814(void) {
    D_801AAD84_Node *task;

    task = func_800B2A84(&D_801AAD84, func_80197508);
    task->unkC = 0;
    task->unk10.vx = 0;
    task->unk10.vy = -14000;
    task->unk10.vz = 0;
    ApplyMatrixSV(&D_801AAE44, &task->unk10, &task->unk10);
    task->unk10.vx += D_801AAE44.t[0];
    task->unk10.vy += D_801AAE44.t[1];
    task->unk10.vz += D_801AAE44.t[2];
    task->unk20 = task->unk22 = 800;
}

static s32 func_801978C4(D_801AAD84_Node *arg0) {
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
    CompMatrix(&D_801AAE64, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801A0464;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC < 6) {
        prim->depth = ONE - arg0->unkC * 682;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1C >> 6;
    arg0->unk10.vy += arg0->unk22;
    arg0->unk22 += arg0->unk22 / 12;
    arg0->unkC++;
    return (arg0->unkC >= 30) * 2;
}

static void func_80197A8C(void) {
    D_801AAD84_Node *task;
    s32 angle;
    s32 i;
    s32 value;

    value = rand() % 4096;
    for (i = 0, angle = value; i < 4; i++) {
        task = func_800B2A84(&D_801AAD84, func_801978C4);
        task->unkC = 0;
        task->unk10.vx = rsin(angle) * 1000 >> 12;
        task->unk10.vy = -15000;
        task->unk10.vz = rcos(angle) * 1000 >> 12;
        task->unk18 = angle;
        angle += 1024;
        task->unk1C = 0x400;
        task->unk22 = 90;
    }
}

static s32 func_80197B64(D_801AAD84_Node *arg0) {
    BattleSpritePrim *prim;
    func_80197B64_work *work;
    D_801A9930_Struct *pool = D_801A9930;
    s32 angle;
    s32 radius;
    s32 i;
    s32 j;

    work = func_800B3698(sizeof(func_80197B64_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 63) {
        radius = 2700 - arg0->unkC * 27;
        for (i = 0; i < 8; i++) {
            for (j = 0; j < D_801A9930_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801A9930_COUNT) {
                break;
            }
            pool[j].unk0 = D_801A9930_FLAG_1;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 2048 + 0x600;
            angle = rand() % 4096;
            pool[j].unk8.vx = radius * rsin(angle) >> 12;
            pool[j].unk8.vy = -(rand() % 50);
            pool[j].unk8.vz = radius * rcos(angle) >> 12;
            pool[j].unk8.vx = (s16)(pool[j].unk8.vx - 20) + rand() % 40;
            pool[j].unk8.vz = (s16)(pool[j].unk8.vz - 20) + rand() % 40;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_8019F940;
    prim->flags = 0;
    work->unk8 = D_801AAE64;
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    for (j = 0; j < D_801A9930_COUNT; j++) {
        if (pool[j].unk0 & D_801A9930_FLAG_1) {
            gte_ldv0(&pool[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(pool[j].unk6);
            prim->frame = pool[j].unk4;
            gte_mvlvtr();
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
    func_800B36B8(sizeof(func_80197B64_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC < 68) {
        return 0;
    }
    for (j = 0; j < D_801A9930_COUNT; j++) {
        if (pool[j].unk0 & D_801A9930_FLAG_1) {
            pool[j].unk0 = 0;
        }
    }
    return 2;
}

static s32 func_80197FA4(D_801AAD84_Node *arg0) {
    BattleSpritePrim *prim;
    func_80197B64_work *work;
    D_801A9934_Struct *pool = D_801A9934;
    s32 alive;
    s32 value; // an value and then a value, which the match needs
    s32 radius;
    s32 i;
    s32 j;

    work = func_800B3698(sizeof(func_80197B64_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 9) {
        radius = arg0->unkC * 145 + 200;
        for (i = 0; i < 12; i++) {
            for (j = 0; j < D_801A9934_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801A9934_COUNT) {
                break;
            }
            pool[j].unk0 = D_801A9934_FLAG_10;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 2048 + 0x600;
            value = rand() % 4096;
            work->unk28.vx = rsin(value);
            work->unk28.vz = rcos(value);
            pool[j].unk8.vx = radius * work->unk28.vx >> 12;
            pool[j].unk8.vy = -(rand() % 50);
            pool[j].unk8.vz = radius * work->unk28.vz >> 12;
            pool[j].unk8.vx = (s16)(pool[j].unk8.vx - 30) + rand() % 60;
            pool[j].unk8.vz = (s16)(pool[j].unk8.vz - 30) + rand() % 60;
            value = rand() % 100 + 150;
            pool[j].unk10.vx = value * work->unk28.vx >> 12;
            pool[j].unk10.vz = value * work->unk28.vz >> 12;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    alive = 0;
    prim->anim = &D_8019F940;
    prim->flags = 0;
    work->unk8 = D_801AAE64;
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    for (j = 0; j < D_801A9934_COUNT; j++) {
        if (pool[j].unk0 & D_801A9934_FLAG_10) {
            gte_ldv0(&pool[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(pool[j].unk6);
            prim->frame = pool[j].unk4;
            gte_mvlvtr();
            // The packet pointer is kept as the integer func_800CBC68 takes and returns.
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)prim->nextOffset < 0) {
                    pool[j].unk0 = 0;
                } else {
                    pool[j].unk4++;
                    alive++;
                    pool[j].unk8.vx += pool[j].unk10.vx;
                    pool[j].unk8.vz += pool[j].unk10.vz;
                    pool[j].unk10.vx -= pool[j].unk10.vx >> 3;
                    pool[j].unk10.vz -= pool[j].unk10.vz >> 3;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_80197B64_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (alive == 0) * 2;
}

static s32 func_80198464(D_801AAD84_Node *arg0) {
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
    CompMatrix(&D_801AAE64, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801A5694;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 18) {
        prim->depth = (arg0->unkC - 18) * 341;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk20 += arg0->unk22;
    arg0->unk22 += arg0->unk22 / 12;
    arg0->unkC++;
    return (arg0->unkC >= 30) * 2;
}

static s32 func_80198628(D_801AAD84_Node *arg0) {
    D_801AAD84_Node *task;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 20 && arg0->unkC % 8 == 1) {
        task = func_800B2A84(&D_801AAD84, func_80198464);
        task->unkC = 0;
        task->unk10.vx = 0;
        task->unk10.vy = 0;
        task->unk10.vz = 0;
        task->unk18 = rand() % 4096;
        task->unk1A = 50;
        task->unk1C = 0x2400;
        task->unk20 = task->unk22 = 186;
    }
    arg0->unkC++;
    return (arg0->unkC >= 30) * 2;
}

static s32 func_8019872C(D_801AAD84_Node *arg0) {
    func_8019872C_work *work;
    TILE_1 *prim;
    D_801A9934_Struct *pool = D_801A9934;
    s32 alive;
    s32 value; // an value and then a value, which the match needs
    s32 radius;
    s32 i;
    s32 j;

    work = func_800B3698(sizeof(func_8019872C_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 41) {
        radius = 1900 - arg0->unkC * 35;
        for (i = 0; i < 10; i++) {
            for (j = 0; j < D_801A9934_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801A9934_COUNT) {
                break;
            }
            pool[j].unk0 = D_801A9934_FLAG_1;
            pool[j].unk4 = 0;
            value = rand() % 4096;
            work->unk28.vx = rsin(value);
            work->unk28.vz = rcos(value);
            pool[j].unk8.vx = radius * work->unk28.vx >> 12;
            pool[j].unk8.vy = -(rand() % 90);
            pool[j].unk8.vz = radius * work->unk28.vz >> 12;
            value = rand() % 240 + 90;
            pool[j].unk10.vx = value * work->unk28.vx >> 12;
            pool[j].unk10.vy = -(rand() % 50 + 10);
            pool[j].unk10.vz = value * work->unk28.vz >> 12;
        }
    }
    SetRotMatrix(&D_801AAE64);
    SetTransMatrix(&D_801AAE64);
    alive = 0;
    prim = (TILE_1 *)D_800FA5F0; // the packet pointer is kept as the integer func_800CBC68 takes and returns
    work->unk4C = 4;
    work->unk48 = D_800FA5E8->ot;
    for (j = 0; j < D_801A9934_COUNT; j++) {
        if (pool[j].unk0 & D_801A9934_FLAG_1) {
            gte_ldv0(&pool[j].unk8);
            gte_rtps();
            prim->tag = EFFECT_PRIM_TAG(TILE_1);
            *(u32 *)&prim->r0 = D_801A998C[pool[j].unk4];
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                pool[j].unk4++;
                if (pool[j].unk4 >= 16) {
                    pool[j].unk0 = 0;
                } else {
                    alive++;
                    pool[j].unk8.vx += pool[j].unk10.vx;
                    pool[j].unk8.vy += pool[j].unk10.vy;
                    pool[j].unk8.vz += pool[j].unk10.vz;
                    pool[j].unk10.vx -= pool[j].unk10.vx >> 3;
                    pool[j].unk10.vy += pool[j].unk10.vy >> 4;
                    pool[j].unk10.vz -= pool[j].unk10.vz >> 3;
                }
            }
            gte_stflg(&work->unk50);
            if (!(work->unk50 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
                gte_stsxy(&prim->x0);
                gte_stsz(&work->unk54);
                addPrim(&work->unk48[work->unk54 >> work->unk4C], prim);
                prim++;
            }
        }
    }
    D_800FA5F0 = (s32)prim;
    func_800B36B8(sizeof(func_8019872C_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (alive == 0) * 2;
}

static s32 func_80198BB4(D_801AAD84_Node *arg0) {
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
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vz = arg0->unk1C;
    scale.vy = arg0->unk20;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_801AAE64, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801A060C;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC < 4) {
        prim->depth = ONE - (arg0->unkC << 10);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    } else if (arg0->unkC >= 6) {
        prim->depth = (arg0->unkC - 6) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 12;
    arg0->unkC++;
    return (arg0->unkC >= 14) * 2;
    }
    return 0;
}

static void func_80198DC8(void) {
    D_801AAD84_Node *task;
    s32 i;

    for (i = 0; i < D_801A99CC_COUNT; i++) {
        task = func_800B2A84(&D_801AAD84, func_80198BB4);
        task->unkC = 0;
        task->unkE = D_801A99CC[i].unk0;
        task->unk10.vx = 0;
        task->unk10.vy = D_801A99CC[i].unk2;
        task->unk10.vz = 0;
        task->unk18 = rand() % 4096;
        task->unk1A = rand() % 60 + 20;
        task->unk1E = D_801A99CC[i].unk4 / 8;
        task->unk1C = task->unk1E * 2;
        task->unk20 = D_801A99CC[i].unk6 + rand() % 1536;
    }
}

static s32 func_80198F08(D_801AAD84_Node *arg0) {
    BattleEffectPrim *prim;
    func_80198F08_work *work;
    D_801A9934_Struct *pool = D_801A9934;
    s32 alive;
    s32 angle; // an angle and then arg0's unk1C, which the match needs
    s32 value;
    s32 i;
    s32 j;

    work = func_800B3698(sizeof(func_80198F08_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 2) {
        for (i = 0; i < 6; i++) {
            for (j = 0; j < D_801A9934_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801A9934_COUNT) {
                break;
            }
            pool[j].unk0 = arg0->unk1C;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 256 + 64;
            angle = rand() % 4096;
            work->unk48.vx = rsin(angle);
            work->unk48.vz = rcos(angle);
            value = rand() % 80;
            pool[j].unk8.vx = value * work->unk48.vx >> 12;
            pool[j].unk8.vy = -(rand() % 40);
            pool[j].unk8.vz = value * work->unk48.vz >> 12;
            pool[j].unk8.pad = pool[j].unk6;
            value = (rand() % 140 + 60) >> 1;
            pool[j].unk10.vx = value * work->unk48.vx >> 12;
            pool[j].unk10.vy = -(rand() % 140 + 60);
            pool[j].unk10.vz = value * work->unk48.vz >> 12;
            pool[j].unk18 = rand() % 4096;
            pool[j].unk1A = rand() % 40 + 20;
            if (pool[j].unk1A & 1) {
                pool[j].unk1A = -pool[j].unk1A;
            }
            pool[j].unk1C = rand() % 2048;
            pool[j].unk1E = rand() % 40 + 20;
            if (pool[j].unk1E & 1) {
                pool[j].unk1E = -pool[j].unk1E;
            }
        }
    }
    prim = func_800B3698(sizeof(BattleEffectPrim));
    alive = 0;
    prim->dispatch = D_801A19DC;
    prim->unk08.word = 0;
    prim->flags = 0;
    work->unk0.vx = 0;
    work->unk0.vy = 0;
    work->unk0.vz = 0;
    RotMatrixYXZ(&work->unk0, &work->unk8);
    func_800B3960(&D_801AAF74[arg0->unk1E], 1, ONE, &work->unk0);
    work->unk8.t[0] = work->unk0.vx;
    work->unk8.t[1] = 0;
    work->unk8.t[2] = work->unk0.vz;
    CompMatrix(&D_801AAE64, &work->unk8, &work->unk8);
    work->unk0.vy = 0;
    angle = arg0->unk1C;
    for (j = 0; j < D_801A9934_COUNT; j++) {
        if (pool[j].unk0 & angle) {
            work->unk0.vx = pool[j].unk18;
            work->unk0.vz = pool[j].unk1C;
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
                value = ONE - ((pool[j].unk4 - 8) << 9);
                pool[j].unk6 = pool[j].unk8.pad * value >> 12;
            }
            D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if (pool[j].unk4 >= 16) {
                    pool[j].unk0 = 0;
                } else {
                    pool[j].unk4++;
                    alive++;
                    pool[j].unk8.vx += pool[j].unk10.vx;
                    pool[j].unk8.vy += pool[j].unk10.vy;
                    pool[j].unk8.vz += pool[j].unk10.vz;
                    pool[j].unk10.vx -= pool[j].unk10.vx >> 3;
                    pool[j].unk10.vy -= pool[j].unk10.vy >> 3;
                    pool[j].unk10.vz -= pool[j].unk10.vz >> 3;
                    pool[j].unk18 += pool[j].unk1A;
                    pool[j].unk1C += pool[j].unk1E;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleEffectPrim));
    func_800B36B8(sizeof(func_80198F08_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (alive == 0) * 2;
}

static s32 func_80199530(D_801AAD84_Node *arg0) {
    BattleSpritePrim *prim;
    func_80197B64_work *work;
    D_801A9930_Struct *pool;
    s32 alive;
    s32 angle; // an angle and then arg0's unk1C, which the match needs
    s32 value;
    s32 i;
    s32 j;

    if (arg0->unkE > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unkE--;
    } else {
        pool = D_801A9930;
        work = func_800B3698(sizeof(func_80197B64_work));
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 2) {
            for (i = 0; i < 4; i++) {
                for (j = 0; j < D_801A9930_COUNT; j++) {
                    if (pool[j].unk0 == 0) {
                        break;
                    }
                }
                if (j >= D_801A9930_COUNT) {
                    break;
                }
                pool[j].unk0 = arg0->unk1C;
                pool[j].unk4 = 0;
                pool[j].unk6 = rand() % 1024 + 0x400;
                angle = rand() % 4096;
                work->unk28.vx = rsin(angle);
                work->unk28.vz = rcos(angle);
                value = rand() % 100;
                pool[j].unk8.vx = value * work->unk28.vx >> 12;
                pool[j].unk8.vy = -(rand() % 40);
                pool[j].unk8.vz = value * work->unk28.vz >> 12;
                value = rand() % 10 + 10;
                pool[j].unk10.vx = value * work->unk28.vx >> 12;
                pool[j].unk10.vz = value * work->unk28.vz >> 12;
            }
        }
        prim = func_800B3698(sizeof(BattleSpritePrim));
        alive = 0;
        prim->anim = &D_8019F7AC;
        prim->flags = 8;
        work->unk0.vx = 0;
        work->unk0.vy = 0;
        work->unk0.vz = 0;
        RotMatrixYXZ(&work->unk0, &work->unk8);
        func_800B3960(&D_801AAF74[arg0->unk1E], 1, ONE, &work->unk0);
        work->unk8.t[0] = work->unk0.vx;
        work->unk8.t[1] = 0;
        work->unk8.t[2] = work->unk0.vz;
        CompMatrix(&D_801AAE64, &work->unk8, &work->unk8);
        gte_SetLightMatrix(&work->unk8);
        gte_func_801ABBD8_ldbk(&work->unk8);
        angle = arg0->unk1C;
        for (j = 0; j < D_801A9930_COUNT; j++) {
            if (pool[j].unk0 & angle) {
                gte_ldv0(&pool[j].unk8);
                gte_mvmva(1, 1, 0, 1, 0);
                gte_func_801ABBD8_ldrot(pool[j].unk6);
                prim->frame = pool[j].unk4;
                gte_stlvnl(&work->unk38);
                VectorNormal(&work->unk38, &work->unk28);
                i = -(pool[j].unk6 >> 2);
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
                        alive++;
                        pool[j].unk4++;
                        pool[j].unk8.vx += pool[j].unk10.vx;
                        pool[j].unk8.vz += pool[j].unk10.vz;
                    }
                }
            }
        }
        func_800B36B8(sizeof(BattleSpritePrim));
        func_800B36B8(sizeof(func_80197B64_work));
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unkC++;
        return (alive == 0) * 2;
    }
    return 0;
}

static s32 func_80199A78(D_801AAD84_Node *arg0) {
    func_80199A78_work *work;
    func_800C71D8_arg1 *points;
    POLY_G4 *prim;
    POLY_G4 *next;
    s32 count;
    s32 ratio;
    s32 i;

    work = func_800B3698(sizeof(func_80199A78_work));
    func_800B3960(&D_801AAF74[D_801AAF64], 1, 0, &work->unk20);
    func_800B3960(&D_801AAF74[D_801AAF64], 1, ONE, &work->unk28);
    work->unk30.vx = work->unk28.vx - work->unk20.vx;
    work->unk30.vy = work->unk28.vy - work->unk20.vy;
    work->unk30.vz = work->unk28.vz - work->unk20.vz;
    VectorNormal(&work->unk30, &work->unk30);
    work->unk28.vx = work->unk20.vx + (work->unk30.vx * 1400 >> 12);
    work->unk28.vy = work->unk20.vy + (work->unk30.vy * 1400 >> 12);
    work->unk28.vz = work->unk20.vz + (work->unk30.vz * 1400 >> 12);
    i = arg0->unkC % D_801AB7B4_COUNT;
    D_801AB7B4[i].unk0 = 1;
    D_801AB7B4[i].unk4 = work->unk20;
    D_801AB7B4[i].unkC = work->unk28;
    for (count = 0; count < D_801AB7B4_COUNT; count++) {
        if (D_801AB7B4[i].unk0 == 0) {
            break;
        }
        D_801AB884[count] = D_801AB7B4[i].unk4;
        D_801AB8E4[count] = D_801AB7B4[i].unkC;
        i--;
        if (i < 0) {
            i = D_801AB7B4_COUNT - 1;
        }
    }
    if (count >= 2) {
        points = func_800B3698(sizeof(func_800C71D8_arg1));
        func_800C7134(count, D_801AB884, points->unk0);
        for (i = 0; i < D_801AB944_COUNT; i++) {
            func_800C71D8(count, points, &D_801AB944[i], (i << 12) / (D_801AB944_COUNT - 1));
        }
        func_800C7134(count, D_801AB8E4, points->unk0);
        for (i = 0; i < D_801ABA44_COUNT; i++) {
            func_800C71D8(count, points, &D_801ABA44[i], (i << 12) / (D_801ABA44_COUNT - 1));
        }
        func_800B36B8(sizeof(func_800C71D8_arg1));
        SetRotMatrix(&D_801AAE64);
        SetTransMatrix(&D_801AAE64);
        SetFarColor(0, 0, 0);
        prim = (POLY_G4 *)D_800FA5F0; // the packet pointer is kept as the integer func_800CBC68 takes and returns
        next = prim + 1;
        work->unk1C.word = work->unk14.word = D_801A99F4[D_801AAF64];
        for (i = 0; i < 30; i++) {
            work->unk10 = work->unk14.word;
            prim->tag = EFFECT_PRIM_TAG(POLY_G4);
            gte_ldv3(&D_801AB944[i], &D_801AB944[i + 1], &D_801ABA44[i]);
            gte_rtpt();
            gte_stflg(&work->unkC);
            if (!(work->unkC & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_ldv0(&D_801ABA44[i + 1]);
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
    func_800B36B8(sizeof(func_80199A78_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 10) * 2;
}

static void func_8019A118(void) {
    D_801AAD84_Node *task;
    s32 i;

    task = func_800B2A84(&D_801AAD84, func_80199A78);
    task->unkC = 0;
    for (i = 0; i < D_801AB7B4_COUNT; i++) {
        D_801AB7B4[i].unk0 = 0;
    }
}

static s32 func_8019A168(D_801AAD84_Node *arg0) {
    func_8019228C_arg0 *work;
    s32 frame;
    s32 i;

    if (arg0->unkC == 0) {
        for (i = 0; i < D_801AAF74_COUNT; i++) {
            func_801964A0(&D_801AAF74[i].mtx);
            D_801AAF74[i].mtx.m[0][0] = D_801AAF74[i].mtx.m[1][1] = D_801AAF74[i].mtx.m[2][2] = ONE;
            D_801AAF74[i].mtx.t[0] = D_801AAF74[i].mtx.t[1] = D_801AAF74[i].mtx.t[2] = 0;
            func_80190294(&D_801AAF74[i], &D_801AB1E4[i], D_801A997C[i], 16);
            func_8019031C(&D_801AAF74[i], arg0->unkE);
        }
    }
    D_801AAF74[0].flags |= BATTLE_SLOT_FLAG_UNK04;
    work = func_800B3698(sizeof(func_8019228C_arg0));
    work->unk58[0].unk0.vx = 0;
    work->unk58[0].unk0.vy = 0;
    work->unk58[0].unk0.vz = 0;
    work->unkB8.vx = 0;
    work->unkB8.vy = -ONE;
    work->unkB8.vz = 0;
    func_80190750(&work->unk58[0].unk0, &work->unkB8);
    work->unk4 = (SVECTOR *)D_801A9938; // the buffer holds the turned vertices here
    for (i = 0; i < D_801AAF74_COUNT; i++) {
        func_8019228C(work, &D_801AAF74[i], &D_801AAE64);
    }
    func_800B36B8(sizeof(func_8019228C_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    // Each test below takes off the length of the phase before it, so frame counts from the start of its own phase.
    // Nothing happens in the phases with an empty body.
    frame = arg0->unkC;
    if (frame < 10) {
    } else if ((frame -= 10) < 15) {
        if (frame == 0) {
            D_801AAF74[0].flags |= BATTLE_SLOT_FLAG_UNK08;
        }
    } else if ((frame -= 15) < 20) {
    } else if ((frame -= 20) < 60) {
        if (frame == 0) {
            D_801AAF74[0].flags &= ~BATTLE_SLOT_FLAG_UNK08;
        }
    }
    arg0->unkC++;
    return (arg0->unkC >= 105) * 2;
}

static s32 func_8019A370(D_801AAE24_Node *arg0) {
    s32 i;

    if (!(D_801AAF74[0].flags & BATTLE_SLOT_FLAG_UNK04)) {
        for (i = 0; i < D_801AAF74_COUNT; i++) {
            if (i != 0) {
                D_801AAF74[i].mtx = D_801AAF74[0].mtx;
                *(s32 *)&D_801AAF74[i].unk028.cv = *(s32 *)&D_801AAF74[0].unk028.cv;
            }
            func_801903C0(&D_801AAF74[i], &D_801AAE64);
        }
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (!(D_801AAF74[0].flags & BATTLE_SLOT_FLAG_UNK08)) {
        for (i = 0; i < D_801AAF74_COUNT; i++) {
            func_8019034C(&D_801AAF74[i]);
        }
    }
    arg0->unkC++;
    return (arg0->unkC >= arg0->unkE) * 2;
}

static void func_8019A4C8(void) {
    D_801AAD84_Node *task;
    s32 flag;
    s32 i;

    task = func_800B2A84(&D_801AAD84, func_8019A168);
    task->unkC = 0;
    task->unkE = D_801AAF64;
    task = func_800B2A84(&D_801AAE24, func_8019A370);
    task->unkC = 0;
    task->unkE = 105;
    for (i = 0; i < D_801A99E4_COUNT; i++) {
        task = func_800B2A84(&D_801AAD84, func_80199530);
        flag = 1 << i;
        task->unkC = 0;
        task->unkE = i;
        task->unk1C = flag;
        task->unk1E = D_801A99E4[i].unk0;
        task = func_800B2A84(&D_801AAD84, func_80198F08);
        task->unkC = 0;
        task->unk1C = flag;
        task->unk1E = D_801A99E4[i].unk0;
    }
}

static s32 func_8019A5C8(D_801AAD84_Node *arg0) {
    func_80193DC8_arg0 *work;
    u16 *depths;
    s32 frame;
    s32 i;

    if (arg0->unkC == 0) {
        func_801964A0(&D_801AB2B4.mtx);
        D_801AB2B4.mtx.m[0][0] = D_801AB2B4.mtx.m[1][1] = D_801AB2B4.mtx.m[2][2] = ONE;
        D_801AB2B4.mtx.t[0] = D_801AB2B4.mtx.t[1] = D_801AB2B4.mtx.t[2] = 0;
        // D_801AAE34 is a byte buffer that holds several kinds of data, so the record in it needs a cast.
        func_80190294(&D_801AB2B4, &D_801AB3F4, (func_80190294_arg2 *)D_801AAE34, 32);
    }
    // Each test below takes off the length of the phase before it, so frame counts from the start of its own phase.
    frame = arg0->unkC;
    if (frame < 10) {
        if (frame == 0) {
            D_801AB2B4.flags |= BATTLE_SLOT_FLAG_UNK04;
            func_8019031C(&D_801AB2B4, 0);
        }
    } else if ((frame -= 10) < 15) {
        if (frame == 0) {
            D_801AB2B4.flags |= BATTLE_SLOT_FLAG_UNK08;
        }
    } else if ((frame -= 15) < 20) {
        depths = (u16 *)(D_801AAE34 + 0x22000);
        if (frame == 0) {
            for (i = 0; i < 1024; i++) {
                depths[i] = 0x4000;
            }
        }
        work = func_800B3698(sizeof(func_80193DC8_arg0));
        work->unk2C = depths;
        work->unk44 = frame;
        func_80193DC8(work, &D_801AB2B4);
        func_800B36B8(sizeof(func_80193DC8_arg0));
    } else if ((frame -= 20) < 60) {
        if (frame == 0) {
            D_801AB2B4.flags &= ~(BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08);
        }
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 60) * 2;
}

static s32 func_8019A784(D_801AAE24_Node *arg0) {
    if (!(D_801AB2B4.flags & BATTLE_SLOT_FLAG_UNK04)) {
        func_801903C0(&D_801AB2B4, &D_801AAE64);
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (!(D_801AB2B4.flags & BATTLE_SLOT_FLAG_UNK08)) {
        func_8019034C(&D_801AB2B4);
    }
    arg0->unkC++;
    return (arg0->unkC >= 105) * 2;
}

static s32 func_8019A82C(D_801AAD84_Node *arg0) {
    u8 *data;
    s32 i;

    if (arg0->unkC == 0) {
        func_801964A0(&D_801AB354.mtx);
        D_801AB354.mtx.m[0][0] = D_801AB354.mtx.m[1][1] = D_801AB354.mtx.m[2][2] = ONE;
        D_801AB354.mtx.t[0] = 0;
        D_801AB354.mtx.t[1] = -1000;
        D_801AB354.mtx.t[2] = 0;
        // D_801AAE34 is a byte buffer that holds several kinds of data, so the records in it need casts.
        func_80190294(&D_801AB354, &D_801AB434, (func_80190294_arg2 *)(D_801AAE34 + 0x22000), 128);
        func_8019031C(&D_801AB354, 0);
        data = D_801AAE34 + 0x2379C;
        for (i = 0; i < D_801AB474_COUNT; i++) {
            func_80190294(&D_801AB474[i], &D_801AB6E4[i], (func_80190294_arg2 *)data, 64);
            func_8019031C(&D_801AB474[i], i);
            data += 0x1860;
        }
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 42) * 2;
}

static void func_8019A978(BattleEffectSlot *arg0, MATRIX *arg1) {
    struct EffectAttachment *attach;
    func_8019A978_work *work = func_800B3698(sizeof(func_8019A978_work));

    attach = &arg0->unk060;
    CompMatrix(arg1, &arg0->mtx, &work->unk0);
    func_800BD1B4(attach, &work->unk0);
    work->unk20.unk04 = D_801A9938;
    work->unk20.unk18 = 320;
    work->unk20.unk14 = 0;
    work->unk20.unk16 = 0;
    work->unk20.unk1A = 216;
    work->unk20.unk10 = D_800FA4FC;
    work->unk20.unk1C.word = arg0->unk028.word;
    *(s32 *)&work->unk20.unk28 = 0;
    work->unk20.unk24 = 0;
    work->unk20.unk20 = arg0->unk07C;
    D_800FA5F0 = func_800BB1B4(attach->mesh, &work->unk20, D_800FA5E8->ot, 3, D_800FA5F0);
    func_800BC420(attach);
    func_800B36B8(sizeof(func_8019A978_work));
}

static s32 func_8019AA68(D_801AAE24_Node *arg0) {
    s32 i;

    if (!(D_801AB354.flags & BATTLE_SLOT_FLAG_UNK04)) {
        func_8019A978(&D_801AB354, &D_801AAE64);
        for (i = 0; i < D_801AB474_COUNT; i++) {
            D_801AB474[i].flags = D_801AB354.flags;
            D_801AB474[i].mtx = D_801AB354.mtx;
            D_801AB474[i].mtx.t[2] += 80;
            *(s32 *)&D_801AB474[i].unk028.cv = *(s32 *)&D_801AB354.unk028.cv;
            func_801903C0(&D_801AB474[i], &D_801AAE64);
        }
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (!(D_801AB354.flags & BATTLE_SLOT_FLAG_UNK08)) {
        func_8019034C(&D_801AB354);
        for (i = 0; i < D_801AB474_COUNT; i++) {
            func_8019034C(&D_801AB474[i]);
        }
    }
    arg0->unkC++;
    return (arg0->unkC >= 42) * 2;
}

static s32 func_8019ABE8(D_801AAD84_Node *arg0) {
    s32 i;

    if (arg0->unkC == 0) {
        func_801964A0(&D_801AAE84.mtx);
        D_801AAE84.mtx.m[0][0] = D_801AAE84.mtx.m[1][1] = D_801AAE84.mtx.m[2][2] = ONE;
        D_801AAE84.mtx.t[0] = 0;
        D_801AAE84.mtx.t[1] = 0;
        D_801AAE84.mtx.t[2] = 0;
        // D_801AAE34 is a byte buffer that holds several kinds of data, so the record in it needs a cast.
        func_80190294(&D_801AAE84, &D_801AAF24, (func_80190294_arg2 *)D_801AAE34, 15);
        func_8019031C(&D_801AAE84, 0);
        for (i = 0; i < D_801AAF74_COUNT; i++) {
            func_80190294(&D_801AAF74[i], &D_801AB1E4[i], D_801A997C[i], 16);
            func_8019031C(&D_801AAF74[i], D_801AAF64 + 4);
        }
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 50) * 2;
}

static s32 func_8019AD28(D_801AAE24_Node *arg0) {
    s32 colour;
    s32 i;

    if (!(D_801AAE84.flags & BATTLE_SLOT_FLAG_UNK04)) {
        func_801903C0(&D_801AAE84, &D_801AAE64);
        for (i = 0; i < D_801AAF74_COUNT; i++) {
            D_801AAF74[i].flags = D_801AAE84.flags;
            // The packed colour is copied as one word; the match needs the casts.
            colour = *(s32 *)&D_801AAE84.unk028.cv;
            D_801AAF74[i].mtx = D_801AAE84.mtx;
            *(s32 *)&D_801AAF74[i].unk028.cv = colour;
            func_801903C0(&D_801AAF74[i], &D_801AAE64);
        }
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (!(D_801AB354.flags & BATTLE_SLOT_FLAG_UNK08)) {
        func_8019034C(&D_801AAE84);
        for (i = 0; i < D_801AAF74_COUNT; i++) {
            func_8019034C(&D_801AAF74[i]);
        }
    }
    arg0->unkC++;
    return (arg0->unkC >= 50) * 2;
}

static s32 func_8019AEA0(D_801AAD84_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = 288;
    scale.vx = arg0->unk1C;
    scale.vy = scale.vz = arg0->unk20;
    ScaleMatrix(&m, &scale);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801A697C;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    SetGeomScreen(288);
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    SetGeomScreen(D_800FA500);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 6) {
        arg0->unk1C += arg0->unk1E;
        arg0->unk1E -= arg0->unk1E / 16;
    }
    arg0->unkC++;
    return (arg0->unkC >= 8) * 2;
}

static s32 func_8019B00C(BattleEffectSlot *slot, s32 id, s32 arg2, SVECTOR *out) {
    SVECTOR offset;
    EffectSkeleton *skeleton;
    EffectJoint *joints;
    EffectJoint *joint;
    func_8019B00C_scratch *scratch;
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
    scratch = func_800B3698(sizeof(func_8019B00C_scratch));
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
        offset.vz = 0;
    }
    mtx = &joint->mtx;
    SetRotMatrix(mtx);
    SetTransMatrix(mtx);
    RotTrans(&offset, &scratch->unk20, &scratch->unk30);
    out->vx = scratch->unk20.vx;
    out->vy = scratch->unk20.vy;
    out->vz = scratch->unk20.vz;
    func_800B36B8(sizeof(func_8019B00C_scratch));
    return 0;
}

static void func_8019B168(BattleEffectSlot *arg0, SVECTOR *arg1) {
    SVECTOR top;

    func_8019B00C(arg0, 0xF0, 0, &top);
    func_8019B00C(arg0, 0xF1, 0, arg1);
    arg1->vx = (arg1->vx + top.vx) / 2;
    arg1->vy = (arg1->vy + top.vy) / 2;
    arg1->vz = (arg1->vz + top.vz) / 2;
    arg1->pad = arg0->unk024;
}

static s32 func_8019B228(D_801AAD84_Node *arg0) {
    SVECTOR pos;
    MATRIX m;
    s32 index;

    if (arg0->unk10.pad > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unk10.pad--;
    } else {
        index = arg0->unkE;
        if (arg0->unkC == 0) {
            D_801ABB54[index].unk4.vx = D_801ABB54[index].unk4.vy = D_801ABB54[index].unk4.vz = 0;
        }
        if (arg0->unkC < 41) {
            D_801ABB54[index].unk4.vx = arg0->unk18 * arg0->unkC / 40;
            D_801ABB54[index].unk4.vy = arg0->unk18 / 2 * arg0->unkC / 40;
            RotMatrixYXZ(&D_801ABB54[index].unk4, &m);
            ApplyMatrixSV(&m, &arg0->unk10, &pos);
            m.t[0] = arg0->unk10.vx - pos.vx;
            m.t[1] = arg0->unk10.vy - pos.vy + arg0->unk20;
            m.t[2] = arg0->unk10.vz - pos.vz;
            CompMatrix(&D_800EF2D0[index].mtx, &m, &D_801ABB54[index].unk1C);
        }
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unk20 += arg0->unk22;
        arg0->unk22 -= arg0->unk22 >> 3;
        arg0->unkC++;
        return (arg0->unkC >= 40) * 2;
    }
    return 0;
}

static s32 func_8019B458(D_801AAD84_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    CVECTOR colour;
    func_80195524_arg0 *work;
    s32 ratio;
    s32 level;
    s32 code;

    if (arg0->unk10.pad > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unk10.pad--;
    } else {
        if (arg0->unkC < 40) {
            D_800EF2D0[arg0->unkE].flags |= BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08;
            work = func_800B3698(sizeof(func_80195524_arg0));
            rot.vx = 0;
            rot.vy = 0;
            rot.vz = arg0->unk18;
            RotMatrixYXZ(&rot, &m);
            work->unk48[0].unk0 = arg0->unk10;
            work->unkA8.vx = 0;
            work->unkA8.vy = -ONE;
            work->unkA8.vz = 0;
            ApplyMatrixSV(&m, &work->unkA8, &work->unkA8);
            func_80190750(&work->unk48[0].unk0, &work->unkA8);
            if (arg0->unkC >= 24) {
                ratio = ONE - rsin((arg0->unkC - 24) << 6);
                level = ratio * 128 >> 12;
                code = level | EFFECT_PRIM_CODE(0x32);
                level = code | ((level << 8) | (level << 16));
                // The colour and code are written as one word; the match needs the cast.
                *(u32 *)&D_800EF2D0[arg0->unkE].unk02C.cv = level;
                gte_SetFarColor(D_800E3D10.r, D_800E3D10.g, D_800E3D10.b);
                *(u32 *)&colour = 0;
                gte_ldrgb(&colour);
                gte_lddp(ratio);
                gte_dpcs();
                gte_strgb(&D_800EF2D0[arg0->unkE].unk028.cv);
                D_800EF2D0[arg0->unkE].unk028.cv.cd = 2;
                D_800EF2D0[arg0->unkE].unk7 = 0;
            }
            func_80195524(work, &D_800EF2D0[arg0->unkE], &D_801ABB54[arg0->unkE].unk1C);
            func_800B36B8(sizeof(func_80195524_arg0));
        }
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unkC++;
        if (arg0->unkC >= 41) {
            func_800BFE1C(&D_801A9F34->anims->parts[arg0->unk1A]);
            return 2;
        }
    }
    return 0;
}

static s32 func_8019B754(D_801AAD84_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    func_80195524_arg0 *work;

    if (arg0->unkE > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unkE--;
    } else {
        if (arg0->unkC < 65) {
            func_801964F4();
            work = func_800B3698(sizeof(func_80195524_arg0));
            work->unk48[0].unk0.vx = 0;
            work->unk48[0].unk0.vy = -3000;
            work->unk48[0].unk0.vz = 0;
            work->unkA8.vx = 0;
            work->unkA8.vy = -ONE;
            work->unkA8.vz = 0;
            rot.vx = 0;
            rot.vy = 0;
            rot.vz = -96;
            RotMatrixYXZ(&rot, &m);
            work->unkA8.vx = 0;
            work->unkA8.vy = -ONE;
            work->unkA8.vz = 0;
            ApplyMatrixSV(&m, &work->unkA8, &work->unkA8);
            func_80190750(&work->unk48[0].unk0, &work->unkA8);
            func_801964A0(&m);
            m.m[0][0] = m.m[1][1] = m.m[2][2] = ONE;
            m.t[0] = m.t[1] = 0;
            m.t[2] = arg0->unk20;
            func_801962D4(work, &m);
            func_800B36B8(sizeof(func_80195524_arg0));
        }
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unk20 -= arg0->unk22;
        arg0->unk22 -= arg0->unk22 >> 3;
        arg0->unkC++;
        if (arg0->unkC >= 66) {
            func_801964C4();
            return 2;
        }
    }
    return 0;
}

static s32 func_8019B904(D_801AAD84_Node *arg0) {
    D_801AAD84_Node *task;
    D_801AAD84_Node *next;
    s32 count;
    s32 slot;
    s32 scale;
    s32 range;
    s32 i;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        task = func_800B2A84(&D_801AAD84, func_8019AEA0);
        task->unkC = 0;
        task->unk10.vx = -170;
        task->unk10.vy = -30;
        task->unk18 = 0x860;
        task->unk1C = task->unk1E = 448;
        task->unk20 = 0x600;
    }
    if (arg0->unkC == 16) {
        count = 0;
        for (i = 0; i < D_801A9F34->anims->unk010; i++) {
            if (!(D_801A9F34->anims->parts[i].half[0].unk3 & FUNC_8019B904_FLAG_4)) {
                slot = D_801A9F34->anims->parts[i].half[0].unk0;
                task = func_800B2A84(&D_801AAD84, func_8019B228);
                task->unkC = 0;
                task->unkE = slot;
                func_8019B168(&D_800EF2D0[slot], &task->unk10);
                task->unk18 = rand() % 1280 + 0xB00;
                if (task->unk18 & 1) {
                    task->unk18 = -task->unk18;
                }
                task->unk20 = task->unk22 = -(rand() % 300 + 150);
                next = func_800B2A84(&D_801AAD84, func_8019B458);
                next->unkC = 0;
                next->unkE = slot;
                next->unk10 = task->unk10;
                scale = D_800EF2D0[slot].unk026;
                range = (rand() % 256 + 128) * scale >> 12;
                next->unk10.vx += rand() % (range * 2) - range;
                next->unk10.vy += rand() % (range * 2) - range;
                next->unk10.vz += rand() % (range * 2) - range;
                next->unk18 = 128;
                next->unk1A = i;
                next->unk10.pad = i;
                count++;
                task->unk10.pad = i;
            } else {
                func_800BFE1C(&D_801A9F34->anims->parts[i]);
            }
        }
        if (count == 0) {
            task = func_800B2A84(&D_801AAD84, func_8019B754);
            task->unkC = 0;
            task->unkE = 20;
            task->unk20 = 0;
            task->unk22 = 600;
        }
    }
    arg0->unkC++;
    return (arg0->unkC >= 50) * 2;
}

static s32 func_8019BCE8(D_801AAD84_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = 288;
    scale.vx = arg0->unk1C;
    scale.vy = scale.vz = arg0->unk20;
    ScaleMatrix(&m, &scale);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801A7E54;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    SetGeomScreen(288);
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    SetGeomScreen(D_800FA500);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 6) {
        arg0->unk1C += arg0->unk1E;
        arg0->unk1E -= arg0->unk1E / 16;
    }
    arg0->unkC++;
    return (arg0->unkC >= 8) * 2;
}

static s32 func_8019BE54(D_801AAD84_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk18;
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
    prim->dispatch = D_8019FE74;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 8) {
        prim->depth = (arg0->unkC - 8) << 9;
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
    return (arg0->unkC >= 16) * 2;
}

static s32 func_8019BFD0(D_801AAD84_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk18;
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
    prim->dispatch = D_801A12F4;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 4) {
        prim->depth = (arg0->unkC - 4) * 341;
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
    return (arg0->unkC >= 16) * 2;
}

static s32 func_8019C164(D_801AAD84_Node *arg0) {
    BattleSpritePrim *prim;
    func_80197B64_work *work;
    D_801A9934_Struct *pool = D_801A9934;
    s32 alive;
    s32 angle;
    s32 value;
    s32 i;
    s32 j;

    work = func_800B3698(sizeof(func_80197B64_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 3) {
        for (i = 0; i < 8; i++) {
            for (j = 0; j < D_801A9934_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801A9934_COUNT) {
                break;
            }
            pool[j].unk0 = arg0->unk10.pad;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 2048 + 0x600;
            work->unk28.vx = rand() % 8192 - 0x1000;
            work->unk28.vy = rand() % 8192 - 0x1000;
            work->unk28.vz = rand() % 8192 - 0x1000;
            VectorNormal(&work->unk28, &work->unk28);
            value = rand() % 400 + 300;
            pool[j].unk8.vx = value * work->unk28.vx >> 12;
            pool[j].unk8.vy = value * work->unk28.vy >> 12;
            pool[j].unk8.vz = value * work->unk28.vz >> 12;
            value = rand() % 350 + 120;
            pool[j].unk10.vx = value * work->unk28.vx >> 12;
            pool[j].unk10.vy = value * work->unk28.vy >> 12;
            pool[j].unk10.vz = value * work->unk28.vz >> 12;
            pool[j].unk1C = rand() % 2048;
            pool[j].unk1E = rand() % 90 + 30;
            if (pool[j].unk1E & 1) {
                pool[j].unk1E = -pool[j].unk1E;
            }
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    alive = 0;
    prim->anim = &D_8019FC98;
    prim->flags = 9;
    work->unk0.vx = 0;
    work->unk0.vy = 0;
    work->unk0.vz = 0;
    RotMatrixYXZ(&work->unk0, &work->unk8);
    work->unk8.t[0] = arg0->unk10.vx;
    work->unk8.t[1] = arg0->unk10.vy;
    work->unk8.t[2] = arg0->unk10.vz;
    CompMatrix(&D_800F02C8, &work->unk8, &work->unk8);
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    angle = arg0->unk10.pad;
    for (j = 0; j < D_801A9934_COUNT; j++) {
        if (pool[j].unk0 & angle) {
            gte_ldv0(&pool[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(pool[j].unk6);
            prim->frame = pool[j].unk4;
            prim->angle = pool[j].unk1C;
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
                    alive++;
                    pool[j].unk4++;
                    pool[j].unk8.vx += pool[j].unk10.vx;
                    pool[j].unk8.vy += pool[j].unk10.vy;
                    pool[j].unk8.vz += pool[j].unk10.vz;
                    pool[j].unk10.vx -= pool[j].unk10.vx >> 3;
                    pool[j].unk10.vy -= pool[j].unk10.vy >> 3;
                    pool[j].unk10.vz -= pool[j].unk10.vz >> 3;
                    pool[j].unk1C += pool[j].unk1E;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_80197B64_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (alive == 0) * 2;
}

static s32 func_8019C780(D_801AAD84_Node *arg0) {
    BattleSpritePrim *prim;
    func_80197B64_work *work;
    D_801A9930_Struct *pool;
    s32 alive;
    s32 angle; // an angle and then arg0's unk10.pad, which the match needs
    s32 value;
    s32 i;
    s32 j;

    if (arg0->unkE > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unkE--;
    } else {
        pool = D_801A9930;
        work = func_800B3698(sizeof(func_80197B64_work));
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 3) {
            for (i = 0; i < 8; i++) {
                for (j = 0; j < D_801A9930_COUNT; j++) {
                    if (pool[j].unk0 == 0) {
                        break;
                    }
                }
                if (j >= D_801A9930_COUNT) {
                    break;
                }
                pool[j].unk0 = arg0->unk10.pad;
                pool[j].unk4 = 0;
                pool[j].unk6 = rand() % 4096 + 0x500;
                angle = rand() % 4096;
                work->unk28.vx = rsin(angle);
                work->unk28.vy = 0;
                work->unk28.vz = rcos(angle);
                value = rand() % 300 + 400;
                pool[j].unk8.vx = value * work->unk28.vx >> 12;
                pool[j].unk8.vy = -(rand() % 50);
                pool[j].unk8.vz = value * work->unk28.vz >> 12;
                value = rand() % 200 + 90;
                pool[j].unk10.vx = value * work->unk28.vx >> 12;
                pool[j].unk10.vz = value * work->unk28.vz >> 12;
            }
        }
        prim = func_800B3698(sizeof(BattleSpritePrim));
        alive = 0;
        prim->anim = &D_8019F940;
        prim->flags = 8;
        work->unk0.vx = 0;
        work->unk0.vy = 0;
        work->unk0.vz = 0;
        RotMatrixYXZ(&work->unk0, &work->unk8);
        work->unk8.t[0] = arg0->unk10.vx;
        work->unk8.t[1] = 0;
        work->unk8.t[2] = arg0->unk10.vz;
        CompMatrix(&D_800F02C8, &work->unk8, &work->unk8);
        gte_SetLightMatrix(&work->unk8);
        gte_func_801ABBD8_ldbk(&work->unk8);
        angle = arg0->unk10.pad;
        for (j = 0; j < D_801A9930_COUNT; j++) {
            if (pool[j].unk0 & angle) {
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
                        alive++;
                        pool[j].unk4++;
                        pool[j].unk8.vx += pool[j].unk10.vx;
                        pool[j].unk8.vz += pool[j].unk10.vz;
                        pool[j].unk10.vx -= pool[j].unk10.vx >> 3;
                        pool[j].unk10.vz -= pool[j].unk10.vz >> 3;
                    }
                }
            }
        }
        func_800B36B8(sizeof(BattleSpritePrim));
        func_800B36B8(sizeof(func_80197B64_work));
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unkC++;
        return (alive == 0) * 2;
    }
    return 0;
}

static s32 func_8019CCCC(D_801AAD84_Node *arg0) {
    DVECTOR screen;
    D_801AAD84_Node *task;
    D_801AAD84_Node *next;
    s32 flag;
    s32 slot;
    s32 i;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        for (i = 0; i < D_801A9F34->anims->unk010; i++) {
            slot = D_801A9F34->anims->parts[i].half[0].unk0;
            task = func_800B2A84(&D_801AAD84, func_8019BCE8);
            task->unkC = 0;
            func_800C6DEC(&D_800EF2D0[slot], &task->unk10);
            SetRotMatrix(&D_800F02C8);
            SetTransMatrix(&D_800F02C8);
            gte_ldv0(&task->unk10);
            gte_rtps();
            gte_stsxy(&screen);
            task->unk10.vx = screen.vx - 360;
            task->unk10.vy = screen.vy - 308;
            task->unk18 = 0xA00;
            task->unk1C = task->unk1E = 448;
            task->unk20 = 0x300;
        }
    }
    if (arg0->unkC == 16) {
        for (i = 0; i < D_801A9F34->anims->unk010; i++) {
            slot = D_801A9F34->anims->parts[i].half[0].unk0;
            task = func_800B2A84(&D_801AAD84, func_8019BE54);
            task->unkC = 0;
            func_800C6DEC(&D_800EF2D0[slot], &task->unk10);
            task->unk18 = 0x200;
            task->unk1C = task->unk1E = (rand() % 2560 + 2560) / 3;
            next = func_800B2A84(&D_801AAD84, func_8019BFD0);
            next->unkC = 0;
            next->unk10 = task->unk10;
            next->unk18 = 0x200;
            next->unk1C = next->unk1E = task->unk1E + 0x600;
            next = func_800B2A84(&D_801AAD84, func_8019C164);
            next->unkC = 0;
            next->unk10 = task->unk10;
            flag = 1 << i;
            next->unk10.pad = flag;
            next = func_800B2A84(&D_801AAD84, func_8019C780);
            next->unkC = 0;
            next->unkE = 3;
            next->unk10 = task->unk10;
            next->unk10.pad = flag;
        }
    }
    if (arg0->unkC == 17) {
        func_800C00D8(D_801A9F34->anims->parts, D_801A9F34->anims->unk010);
    }
    arg0->unkC++;
    return (arg0->unkC >= 50) * 2;
}

static s32 func_8019D0A4(D_801AAD84_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = 288;
    scale.vx = arg0->unk1C;
    scale.vy = scale.vz = arg0->unk20;
    ScaleMatrix(&m, &scale);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = arg0->unkE != 0 ? D_801A77D4 : D_801A7154;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    SetGeomScreen(288);
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    SetGeomScreen(D_800FA500);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 6) {
        arg0->unk1C += arg0->unk1E;
        arg0->unk1E -= arg0->unk1E / 16;
    }
    arg0->unkC++;
    return (arg0->unkC >= 8) * 2;
}

static s32 func_8019D228(D_801AAD84_Node *arg0) {
    BattleSpritePrim *prim;
    func_80197B64_work *work;
    D_801A9930_Struct *pool = D_801A9930;
    s32 alive;
    s32 flag;
    s32 i;
    s32 j;

    work = func_800B3698(sizeof(func_80197B64_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 2) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < D_801A9930_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801A9930_COUNT) {
                break;
            }
            pool[j].unk0 = arg0->unk10.pad;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 8192 + 0x600;
            pool[j].unk8.vx = rand() % 1200 - 600;
            pool[j].unk8.vy = rand() % 1200 - 600;
            pool[j].unk8.vz = rand() % 1200 - 600;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = arg0->unkE != 0 ? &D_8019F4CC : &D_8019F2A8;
    alive = 0;
    prim->flags = 8;
    work->unk0.vx = 0;
    work->unk0.vy = 0;
    work->unk0.vz = 0;
    RotMatrixYXZ(&work->unk0, &work->unk8);
    work->unk8.t[0] = arg0->unk10.vx;
    work->unk8.t[1] = arg0->unk10.vy;
    work->unk8.t[2] = arg0->unk10.vz;
    CompMatrix(&D_800F02C8, &work->unk8, &work->unk8);
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    flag = arg0->unk10.pad;
    for (j = 0; j < D_801A9930_COUNT; j++) {
        if (pool[j].unk0 & flag) {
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
                    alive++;
                    pool[j].unk4++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_80197B64_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (alive == 0) * 2;
}

static s32 func_8019D66C(D_801AAD84_Node *arg0) {
    BattleSpritePrim *prim;
    func_80197B64_work *work;
    D_801A9930_Struct *pool = D_801A9930;
    s32 alive;
    s32 flag;
    s32 value;
    s32 i;
    s32 j;

    work = func_800B3698(sizeof(func_80197B64_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 3) {
        for (i = 0; i < 6; i++) {
            for (j = 0; j < D_801A9930_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801A9930_COUNT) {
                break;
            }
            pool[j].unk0 = arg0->unk10.pad;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 1536 + 0x300;
            work->unk28.vx = rand() % 8192 - 0x1000;
            work->unk28.vy = rand() % 8192 - 0x1000;
            work->unk28.vz = -(rand() % 2048 + 0x800);
            VectorNormal(&work->unk28, &work->unk28);
            value = rand() % 500 + 200;
            pool[j].unk8.vx = value * work->unk28.vx >> 12;
            pool[j].unk8.vy = value * work->unk28.vy >> 12;
            pool[j].unk8.vz = value * work->unk28.vz >> 12;
            value = rand() % 300 + 100;
            pool[j].unk10.vx = value * work->unk28.vx >> 12;
            pool[j].unk10.vy = value * work->unk28.vy >> 12;
            pool[j].unk10.vz = value * work->unk28.vz >> 12;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    alive = 0;
    prim->anim = &D_8019FAEC;
    prim->flags = 12;
    *(u32 *)&prim->colour = arg0->unkE != 0 ? 0x404080 : 0x808080;
    work->unk0.vx = 0;
    work->unk0.vy = 0;
    work->unk0.vz = 0;
    RotMatrixYXZ(&work->unk0, &work->unk8);
    work->unk8.t[0] = arg0->unk10.vx;
    work->unk8.t[1] = arg0->unk10.vy;
    work->unk8.t[2] = arg0->unk10.vz;
    CompMatrix(&D_800F02C8, &work->unk8, &work->unk8);
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    flag = arg0->unk10.pad;
    for (j = 0; j < D_801A9930_COUNT; j++) {
        if (pool[j].unk0 & flag) {
            gte_ldv0(&pool[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(pool[j].unk6);
            prim->frame = pool[j].unk4;
            gte_mvlvtr();
            // The packet pointer is kept as the integer func_800CBC68 takes and returns.
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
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
    func_800B36B8(sizeof(func_80197B64_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (alive == 0) * 2;
}

static s32 func_8019DB70(D_801AAD84_Node *arg0) {
    BattleSpritePrim *prim;
    func_8019DB70_work *work;
    D_801A9934_Struct *pool = D_801A9934;
    s32 alive;
    s32 flag;
    s32 value;
    s32 i;
    s32 j;

    work = func_800B3698(sizeof(func_8019DB70_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 3) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < D_801A9934_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801A9934_COUNT) {
                break;
            }
            pool[j].unk0 = arg0->unk10.pad;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 4096 + 0x600;
            work->unk58.vx = rand() % 8192 - 0x1000;
            work->unk58.vy = rand() % 8192 - 0x1000;
            work->unk58.vz = rand() % 8192 - 0x1000;
            VectorNormal(&work->unk58, &work->unk58);
            value = rand() % 400 + 400;
            pool[j].unk8.vx = value * work->unk58.vx >> 12;
            pool[j].unk8.vy = value * work->unk58.vy >> 12;
            pool[j].unk8.vz = value * work->unk58.vz >> 12;
            pool[j].unk8.pad = pool[j].unk6;
            value = rand() % 380 + 140;
            pool[j].unk10.vx = value * work->unk58.vx >> 12;
            pool[j].unk10.vy = value * work->unk58.vy >> 12;
            pool[j].unk10.vz = value * work->unk58.vz >> 12;
            pool[j].unk18 = work->unk58.vx;
            pool[j].unk1A = work->unk58.vy;
            pool[j].unk1C = work->unk58.vz;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    alive = 0;
    prim->anim = &D_8019F784;
    prim->flags = 8;
    prim->frame = 0;
    work->unk0.vx = 0;
    work->unk0.vy = 0;
    work->unk0.vz = 0;
    RotMatrixYXZ(&work->unk0, &work->unk8);
    work->unk8.t[0] = arg0->unk10.vx;
    work->unk8.t[1] = arg0->unk10.vy;
    work->unk8.t[2] = arg0->unk10.vz;
    CompMatrix(&D_800F02C8, &work->unk8, &work->unk8);
    work->unk48.vx = 0;
    work->unk48.vy = -ONE;
    work->unk48.vz = 0;
    work->unk78.vx = 0xC00;
    work->unk78.vz = 0;
    flag = arg0->unk10.pad;
    for (j = 0; j < D_801A9934_COUNT; j++) {
        if (pool[j].unk0 & flag) {
            work->unk58.vx = pool[j].unk18;
            work->unk58.vy = pool[j].unk1A;
            work->unk58.vz = pool[j].unk1C;
            func_800C6F88(func_800C6EAC(&work->unk48, &work->unk58, &work->unk68), &work->unk28, &work->unk68);
            work->unk28.t[0] = pool[j].unk8.vx;
            work->unk28.t[1] = pool[j].unk8.vy;
            work->unk28.t[2] = pool[j].unk8.vz;
            work->unk78.vy = pool[j].unk6;
            ScaleMatrix(&work->unk28, &work->unk78);
            CompMatrix(&work->unk8, &work->unk28, &work->unk28);
            SetRotMatrix(&work->unk28);
            SetTransMatrix(&work->unk28);
            if (pool[j].unk4 >= 6) {
                value = ONE - (pool[j].unk4 - 6) * 682;
                pool[j].unk6 = pool[j].unk8.pad * value >> 12;
            }
            // The packet pointer is kept as the integer func_800CBC68 takes and returns.
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if (pool[j].unk4 >= 12) {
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
    func_800B36B8(sizeof(func_8019DB70_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (alive == 0) * 2;
}

static s32 func_8019E0E0(D_801AAD84_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

if (arg0->unkE > 0) {
if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) { return 0; }
arg0->unkE--;
return 0;
}
    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = 0;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vz = arg0->unk1C;
    scale.vy = arg0->unk20;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801A862C;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 4) {
        prim->depth = (arg0->unkC - 4) * 341;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) { return 0; }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 4;
    arg0->unk20 += arg0->unk22;
    arg0->unk22 -= arg0->unk22 / 4;
    arg0->unkC++;
return (arg0->unkC >= 16) * 2;
return 0;
}

static s32 func_8019E2D0(D_801AAD84_Node *arg0) {
    D_801AAD84_Node *task;
    D_801AAD84_Node *next;
    s32 flag;
    s32 slot;
    s32 i;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        task = func_800B2A84(&D_801AAD84, func_8019D0A4);
        task->unkC = 0;
        task->unkE = 0;
        task->unk10.vx = -170;
        task->unk10.vy = -100;
        task->unk18 = 0x968;
        task->unk1C = task->unk1E = 0x555;
        task->unk20 = 0x1000;
    }
    if (arg0->unkC == 18) {
        for (i = 0; i < D_801A9F34->anims->unk010; i++) {
            slot = D_801A9F34->anims->parts[i].half[0].unk0;
            task = func_800B2A84(&D_801AAD84, func_8019D228);
            task->unkC = 0;
            task->unkE = 0;
            func_800C6DEC(&D_800EF2D0[slot], &task->unk10);
            flag = 1 << i;
            task->unk10.pad = flag;
            next = func_800B2A84(&D_801AAD84, func_8019D66C);
            next->unkC = 0;
            next->unkE = 0;
            next->unk10 = task->unk10;
            next->unk10.pad = 0x100 << i;
            next = func_800B2A84(&D_801AAD84, func_8019DB70);
            next->unkC = 0;
            next->unk10 = task->unk10;
            next->unk10.pad = flag;
            next = func_800B2A84(&D_801AAD84, func_8019E0E0);
            next->unkC = 0;
            next->unkE = 1;
            next->unk10 = task->unk10;
            next->unk18 = 0x800;
            next->unk1C = next->unk1E = (rand() % 512 + 0x300) / 3;
            next->unk20 = next->unk22 = (rand() % 768 + 0x300) / 3;
        }
    }
    if (arg0->unkC == 19) {
        func_800C00D8(D_801A9F34->anims->parts, D_801A9F34->anims->unk010);
    }
    arg0->unkC++;
    return (arg0->unkC >= 50) * 2;
}

static s32 func_8019E630(D_801AAD84_Node *arg0) {
    D_801AAD84_Node *task;
    D_801AAD84_Node *next;
    s32 flag;
    s32 slot;
    s32 i;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        task = func_800B2A84(&D_801AAD84, func_8019D0A4);
        task->unkC = 0;
        task->unkE = 1;
        task->unk10.vx = -170;
        task->unk10.vy = -100;
        task->unk18 = 0x968;
        task->unk1C = task->unk1E = 0x555;
        task->unk20 = 0x1000;
    }
    if (arg0->unkC == 18) {
        for (i = 0; i < D_801A9F34->anims->unk010; i++) {
            slot = D_801A9F34->anims->parts[i].half[0].unk0;
            task = func_800B2A84(&D_801AAD84, func_8019D228);
            task->unkC = 0;
            task->unkE = 1;
            func_800C6DEC(&D_800EF2D0[slot], &task->unk10);
            flag = 1 << i;
            task->unk10.pad = flag;
            next = func_800B2A84(&D_801AAD84, func_8019D66C);
            next->unkC = 0;
            next->unkE = 1;
            next->unk10 = task->unk10;
            next->unk10.pad = 0x100 << i;
            next = func_800B2A84(&D_801AAD84, func_8019DB70);
            next->unkC = 0;
            next->unk10 = task->unk10;
            next->unk10.pad = flag;
            next = func_800B2A84(&D_801AAD84, func_8019E0E0);
            next->unkC = 0;
            next->unkE = 1;
            next->unk10 = task->unk10;
            next->unk18 = 0x800;
            next->unk1C = next->unk1E = (rand() % 512 + 0x300) / 3;
            next->unk20 = next->unk22 = (rand() % 768 + 0x300) / 3;
        }
    }
    if (arg0->unkC == 19) {
        func_800C00D8(D_801A9F34->anims->parts, D_801A9F34->anims->unk010);
    }
    arg0->unkC++;
    return (arg0->unkC >= 50) * 2;
}

static s32 func_8019E994(D_801AAD84_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801AAE34 + 0xE000, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

static s32 func_8019E9F4(D_801AAD84_Node *arg0) {
    s32 frame;

    CompMatrix(&D_800F02C8, &D_801AAE44, &D_801AAE64);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        if (D_800EEC5C & BATTLE_STATE_UNK001) { return 0;} if (func_800C5490() < 0) {
            return 0;
        }
    }
    if (arg0->unkC == 0) {
        func_8019338C(D_801A9EC4[D_801AAF64], &D_801AAE44, &D_801AAE84);
        func_800C49A8(D_801B012C, &D_801AAF60);
        D_801AAF5C = startVibration(D_801A9A04[D_801AAF64], 1, 128);
    }
    // Each test below takes off the length of the phase before it, so frame counts from the start of its own phase.
    frame = arg0->unkC;
    if (frame < 16) {
        if (frame == 1) {
            func_800C4764(D_801A8EF0, 0, 128);
        }
        if (frame == 2) {
            func_800C52D0(745, D_801AAE34 + 0xE000);
        }
        if (frame == 0) {
            func_80196448(func_80196D74);
        }
        if (frame == 8) {
            func_8019722C();
            func_801964F4();
        }
    } else if ((frame -= 16) < 60) {
        if (frame == 0) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800BB084(D_801AAE34 + 0xE000);
            func_800C52D0(746, D_801AAE34);
        }
        if (frame == 8) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800C52D0(747, D_801AAE34 + 0x8000);
        }
        if (frame == 2) {
            func_80197814();
        }
        if (frame == 28) {
            func_80197A8C();
        }
    } else if ((frame -= 60) < 45) {
        if (frame == 3) {
            func_800C4A00(128, 0, 96);
        }
        if (frame == 0) {
            func_801964C4();
        }
        if (frame == 24) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800BB084(D_801AAE34 + 0x8000);
        }
        if (frame == 0) {
            func_8019A4C8();
            func_80196474(func_8019A784);
            func_80196448(func_8019A5C8);
        }
        if (frame == 25) {
            func_80196448(func_80197FA4);
        }
        if (frame == 37) {
            func_80196448(func_80197B64);
        }
        if (frame == 0) {
            func_80196CFC();
        }
    } else if ((frame -= 45) < 60) {
        if (frame == 0) {
            func_800C4764(D_801A9088, 0, 128);
        }
        if (frame == 1) {
            func_800C52D0(748, D_801AAE34 + 0x8000);
        }
        if (frame == 15) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800BB084(D_801AAE34 + 0x8000);
            func_800C52D0(749, D_801AAE34 + 0x22000);
        }
        if (frame == 30) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800C52D0(750, D_801B012C);
        }
        if (frame == 55) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800C49A8(D_801B012C, &D_801AAF60);
        }
        if (frame == 2) {
            func_80196448(func_80198628);
        }
        if (frame == 1) {
            func_80196448(func_8019872C);
        }
        if (frame == 0) {
            func_80198DC8();
        }
    } else if ((frame -= 60) < 42) {
        if (frame == 0) {
            func_800C4764(D_801A91C8, 0, 128);
            func_800C4A00(128, 0, 96);
            func_800C52D0(751, D_801AAE34);
        }
        if (frame == 10) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800C52D0(752, D_801B012C);
        }
        if (frame == 37) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800C49A8(D_801B012C, &D_801AAF60);
        }
        if (frame == 0) {
            func_80196474(func_8019AA68);
            func_80196448(func_8019A82C);
            func_80196B2C(1, 92);
        }
    } else if ((frame -= 42) < 50) {
        if (frame == 20) {
            func_800C4A00(128, 0, 96);
        }
        if (frame == 0) {
            func_800C52D0(755, D_801AAE34 + 0xE000);
        }
        if (frame == 14) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800BB084(D_801AAE34 + 0xE000);
        }
        if (frame == 15) {
            if (D_801A9F24[D_801AAF64] != 0) {
                func_800C52D0(D_801A9F24[D_801AAF64], D_801AAE34 + 0xE000);
            }
        }
        if (frame == 30) {
            if (D_801A9F24[D_801AAF64] != 0 && func_800C5490() < 0) {
                return 0;
            }
            func_800C52D0(753, D_801B012C);
        }
        if (frame == 45) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800C49A8(D_801B012C, &D_801AAF60);
        }
        if (frame == 0) {
            func_80196474(func_8019AD28);
            func_80196448(func_8019ABE8);
        }
        if (frame == 40) {
            func_8019A118();
        }
        if (frame == 10) {
            func_800BD5FC();
        }
    } else if ((frame -= 50) < 50) {
        if (frame == 0) {
            func_800C4764(D_801A9A14[D_801AAF64], 0, 128);
            func_800C4A00(128, 0, 96);
            func_800BB084(D_801AAE34 + 0xE000);
            func_80196448(D_801A9F14[D_801AAF64]);
        }
        if (frame == 38) {
            func_80196D38();
        }
        if (frame == 6) {
            func_800C6D3C(2, 2, 12, 255);
            func_80196448(func_8019E994);
        }
        if (frame == 7) {
            func_80196B2C(1, 43);
        }
    } else if ((frame -= 50) < 4) {
        if (frame == 1 && isVibrationPlaying(D_801AAF5C) != 0) {
            stopVibration(D_801AAF5C);
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 328) {
        return 0;
    }
    func_800C6DB4(0, 0);
    return 2;
}

static s32 func_8019F1C0(D_801A9F64_Node *arg0) {
    s32 alive;

    alive = ((func_800B2B68(&D_801AAD84) | func_800B2B68(&D_801AAE24)) == 0) * 2;
    arg0->unkC++;
    return alive;
}
