/**
 * @file effect_185.c
 * @brief Shiva Summon (Diamond Dust)
 */
#include "common.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/effect_185.h"
#include "effect/gte_func_8019A970.h"
#include "effect/gte_func_801A00DC.h"
#include "effect/gte_func_801A0774.h"
#include "effect/gte_func_801A2144.h"
#include "effect/gte_func_801ABBD8.h"
#include "effect/lib/emit_mode.h"
#include "peripherals/vibration.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"
#include "psxsdk/libcd.h"

extern s32 D_801B1088;

extern func_800B2A84_List D_801B0E14;

extern u8 *D_801B0E24;

extern u8 *D_801B0E28;

#define D_801B0F5C_FLAG_1 0x1
#define D_801B0F5C_FLAG_2 0x2

extern s32 D_801B0F5C;

extern MATRIX D_801B0E34;

extern MATRIX D_801B0E54;

extern BattleEffectSlot D_801B0E74;

extern D_800F05F0_Entry D_801B0F14;

extern SVECTOR D_801B0F4C;

extern SVECTOR D_801B0F54;

extern MATRIX *D_801B0F7C;

extern SVECTOR D_801B0F6C;

extern SVECTOR D_801B0F74;

extern s16 D_801B0F82[]; // indexed from 1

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
} D_801B0E14_Node;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ u8 pad16[0x18 - 0x16];
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
} D_801AFD2C_Struct;

extern SVECTOR D_8019E214[];

extern BattleSpriteAnim D_8019DB00;

extern BattleSpriteAnim D_8019DC44;

extern BattleSpriteAnim D_8019DD20;

extern BattleSpriteAnim D_8019DECC;

extern BattleSpriteAnim D_8019E060;

extern s32 D_8019E814[];

extern s32 D_8019EDEC[];

extern s32 D_801A2A1C[];

extern s32 D_801A50BC[];

extern s32 D_801A775C[];

extern s32 D_801A8C8C[];

extern s32 D_801AA850[];

extern s32 D_801AC414[];

extern s32 D_801AD6DC[];

extern s32 D_801ADBF4[];

extern s32 D_801AE5DC[];

extern s32 D_801AECC4[];

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
} D_801AFD24_Struct;

#define D_801AFD24_UNK0_FLAG_1 0x1
#define D_801AFD24_UNK0_FLAG_2 0x2
#define D_801AFD24_UNK0_FLAG_4 0x4
#define D_801AFD24_UNK0_FLAG_8 0x8
#define D_801AFD24_UNK0_FLAG_200 0x200

#define D_801AFD24_COUNT 150

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801AFD28_Struct;

#define D_801AFD28_UNK0_FLAG_100 0x100

#define D_801AFD28_COUNT 100

extern MATRIX D_801AFCFC;

#define D_801AFD20_COUNT 74

extern SVECTOR *D_801AFD20;

extern D_801AFD24_Struct *D_801AFD24;

extern D_801AFD28_Struct *D_801AFD28;

extern D_801AFD2C_Struct *D_801AFD2C;

extern u8 *D_801AFD30;

extern func_800BB368_out *D_801AFD34;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801AFD38_Entry;

#define D_801AFD38_COUNT 4

extern D_801AFD38_Entry D_801AFD38[D_801AFD38_COUNT];

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
} D_801AFD78_Entry;

#define D_801AFD78_COUNT 4

extern D_801AFD78_Entry D_801AFD78[D_801AFD78_COUNT];

extern D_801B0E14_Node *D_801AFD88;

extern s32 D_801AFD8C[]; // one entry for each frame from 48 to 53

#define D_801AFDA4_COUNT 56

extern s32 D_801AFDA4[D_801AFDA4_COUNT];

extern EffectAnimSet *D_801AFFC4;

extern s32 D_801AFFC8;

extern s32 D_801AFFCC;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x10 - 0xE];
} D_801AFFF4_Node;

#define D_801AFFD4_COUNT 2

extern D_801AFFF4_Node D_801AFFD4[D_801AFFD4_COUNT];

extern func_800B2A84_List D_801AFFF4;

#define D_801B0004_COUNT 100

extern D_801B0E14_Node D_801B0004[D_801B0004_COUNT];

extern SVECTOR D_801B0E2C;

extern u8 D_801AF594[];

extern u8 D_801AF6D8[];

extern u8 D_801AF964[];

extern u8 D_801AFA44[];

extern u8 D_801AFC2C[];

extern s16 D_801AFE84[];

extern s32 D_801B0F60;

extern u8 D_801B0F64;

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
} D_801B0FA4_Struct;

extern D_801B0FA4_Struct D_801B0FA4;

extern D_801B0FA4_Struct D_801B1014;

extern D_801B0FA4_Struct *D_801B1080;

extern D_801B0FA4_Struct *D_801B1084;

extern SVECTOR D_801B108C;

extern SVECTOR D_801B1094;

extern u8 D_801B109C[];

extern u8 D_801BB09C[];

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
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s32 unk1C;
    /** 0x20 */ s32 unk20;
    /** 0x24 */ s32 unk24;
    /** 0x28 */ D_801AFD2C_Struct *unk28;
    /** 0x2C */ s32 *unk2C;
    /** 0x30 */ s32 unk30;
    /** 0x34 */ u8 pad34[0x38 - 0x34];
    /** 0x38 */ s32 unk38;
    /** 0x3C */ s32 unk3C;
    /** 0x40 */ SVECTOR unk40;
    /** 0x48 */ SVECTOR unk48;
    /** 0x50 */ SVECTOR unk50;
    /** 0x58 */ u8 pad58[0x64 - 0x58];
    /** 0x64 */ SVECTOR unk64;
    /** 0x6C */ VECTOR unk6C;
    /** 0x7C */ MATRIX unk7C;
    /** 0x9C */ MATRIX unk9C;
} func_80196BB4_arg0;

// The packet is a POLY_FT3, but its colour and code, and each pair of texture coordinates, are
// written as one word, which the SDK's separate fields can't express.
typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ u32 unk1C;
} func_801956FC_packet;

// The packet is a POLY_FT4, but its colour and code, and each pair of texture coordinates, are
// written as one word, which the SDK's separate fields can't express.
typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
    /** 0x24 */ u32 unk24;
} func_80194D84_packet;

#define FUNC_80194D84_COUNT 36

// The packet is a POLY_GT3, but its colours and each pair of texture coordinates are written as one
// word, which the SDK's separate fields can't express.
typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ u32 unk18;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
    /** 0x24 */ u32 unk24;
} func_80195900_packet;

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
} func_80191940_arg0;

// The packet is a POLY_FT3 with a texture window command in front of its colour and another behind it.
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
} func_80191940_prim;

// The packet is a POLY_FT4 with a texture window command in front of its colour and another behind it.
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
} func_80190790_packet;

// The packet is a POLY_GT3 with a texture window command in front of its first colour and another
// behind it.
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
} func_80190D90_packet;

// The packet is a POLY_GT4 with a texture window command in front of its first colour and another
// behind it.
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
} func_801912D8_packet;

typedef struct {
    /** 0x00 */ EffectPrimBuild unk0;
    /** 0x34 */ u8 pad34[0x58 - 0x34];
    /** 0x58 */ s32 unk58;
    /** 0x5C */ s32 unk5C;
    /** 0x60 */ s32 unk60;
    /** 0x64 */ u8 pad64[0x68 - 0x64];
} func_8019514C_arg0;

typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
} func_80191BD8_arg2;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_80191D04_work;

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 unk2;
    /** 0x3 */ u8 unk3;
    /** 0x4 */ u8 unk4;
    /** 0x5 */ u8 unk5[1][2]; // as many pairs as the record needs
} func_80191DF4_record;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_80193BD0_arg0_unk58;

#define FUNC_80193BD0_ARG0_UNK24_FLAG_2000 0x2000

#define FUNC_80193BD0_ARG0_UNK2C_FLAG_1 0x1
#define FUNC_80193BD0_ARG0_UNK2C_FLAG_2 0x2
#define FUNC_80193BD0_ARG0_UNK2C_FLAG_4 0x4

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
    /** 0x58 */ func_80193BD0_arg0_unk58 unk58[6];
    /** 0xB8 */ SVECTOR unkB8;
    /** 0xC0 */ u8 padC0[0xC8 - 0xC0];
    /** 0xC8 */ union {
        func_80193BD0_arg0_unk58 *ptrs[D_801AFDA4_COUNT];
        MATRIX mtx;
    } unkC8;
} func_80193BD0_arg0;

// The attachment at a slot's unk078 has a matrix after it, which the shared struct ends before.
typedef struct {
    /** 0x00 */ struct EffectAttachment unk0;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_80193A20_unk078;

// The task func_80193DF0 runs keeps pointers where D_801B0E14_Node has a vector and halfwords.
typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ u8 pad10[0x14 - 0x10];
    /** 0x14 */ s16 *unk14;
    /** 0x18 */ MATRIX *unk18;
    /** 0x1C */ BattleEffectSlot *unk1C;
} func_80193DF0_arg0;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ VECTOR unk10;
    /** 0x20 */ func_800C71D8_arg1 unk20;
} func_80193DF0_work;

// Bits of a command word of the script func_80193DF0 runs.
#define FUNC_80193DF0_FLAG_40 0x40
#define FUNC_80193DF0_FLAG_80 0x80

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ VECTOR unk28;
} func_8019A54C_work;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ MATRIX unk10;
    /** 0x30 */ VECTOR unk30;
} func_8019A970_work;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ VECTOR unk28;
    /** 0x38 */ VECTOR unk38;
} func_8019CB50_work;

static func_80191940_prim *func_80190288(func_80191940_arg0 *arg0, u32 *arg1, s32 arg2, func_80191940_prim *arg3);
static func_80191940_prim *func_80190790(func_80191940_arg0 *arg0, u32 *arg1, s32 arg2, func_80191940_prim *arg3);
static func_80191940_prim *func_80190D90(func_80191940_arg0 *arg0, u32 *arg1, s32 arg2, func_80191940_prim *arg3);
static func_80191940_prim *func_801912D8(func_80191940_arg0 *arg0, u32 *arg1, s32 arg2, func_80191940_prim *arg3);
static func_80191940_prim *func_80191940(func_80191940_arg0 *arg0, u32 *arg1, s32 arg2, func_80191940_prim *arg3);
static void func_80191BD8(BattleEffectSlot *arg0, D_800F05F0_Entry *arg1, func_80191BD8_arg2 *arg2, u16 arg3);
static void func_80191C90(BattleEffectSlot *arg0);
static void func_80191D04(BattleEffectSlot *arg0, MATRIX *arg1);
static void func_80191DF4(BattleEffectSlot *arg0, s32 arg1, s32 arg2);
static void func_80191EFC(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2);
static void func_80191F90(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3);
static void func_80192094(SVECTOR *arg0, SVECTOR *arg1);
static void func_801920E8(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3);
static void func_80192294(func_80193BD0_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3, SVECTOR *arg4);
static void func_801923D4(func_80193BD0_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3);
static void func_801924E8(func_80193BD0_arg0 *arg0);
static void func_801925D8(func_80193BD0_arg0 *arg0);
static void func_80192724(func_80193BD0_arg0 *arg0);
static void func_801929E4(func_80193BD0_arg0 *arg0);
static POLY_FT3 *func_80192EAC(func_80193BD0_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3);
static void func_80193A20(func_80193BD0_arg0 *arg0, BattleEffectSlot *arg1);
static void func_80193BD0(func_80193BD0_arg0 *arg0, BattleEffectSlot *arg1, MATRIX *arg2);
static s32 func_80193C74(s16 **arg0);
static void func_80193CA8(s16 **arg0, SVECTOR *arg1);
static s32 func_80193CF8(s32 arg0, s32 arg1);
static s32 func_80193DF0(func_80193DF0_arg0 *arg0);
static void func_80194CD0(s16 *arg0, MATRIX *arg1, BattleEffectSlot *arg2);
static POLY_FT4 *func_80194D84(func_8019514C_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT4 *arg3);
static POLY_FT4 *func_8019514C(func_8019514C_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT4 *arg3);
static void func_801951CC(func_80196BB4_arg0 *arg0, s32 *arg1);
static void func_80195424(func_80196BB4_arg0 *arg0, s32 *arg1);
static void func_80195694(func_80196BB4_arg0 *arg0);
static POLY_FT3 *func_801956FC(func_80196BB4_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3);
static POLY_GT3 *func_80195900(func_80196BB4_arg0 *arg0, u32 *arg1, s32 arg2, POLY_GT3 *arg3);
static POLY_GT3 *func_80195B1C(func_80196BB4_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3);
static POLY_FT3 *func_80195C20(func_80196BB4_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3);
static POLY_GT3 *func_80196234(func_80196BB4_arg0 *arg0, u32 *arg1, s32 arg2, POLY_GT3 *arg3);
static POLY_GT3 *func_80196868(func_80196BB4_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3);
static void func_80196928(func_80196BB4_arg0 *arg0, s32 *arg1);
static void func_80196BB4(func_80196BB4_arg0 *arg0);
static POLY_FT3 *func_80196BF8(func_80196BB4_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3);
static POLY_FT3 *func_801972CC(func_80196BB4_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3);
static void func_80197354(func_80196BB4_arg0 *arg0, s32 *arg1);
static void func_801975BC(func_80196BB4_arg0 *arg0);
static POLY_FT3 *func_80197600(func_80196BB4_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3);
static POLY_FT3 *func_8019788C(func_80196BB4_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3);
static void func_80197984(MATRIX *arg0);
static void func_801979A8(s32 arg0);
static s32 func_80197D30(D_801B0E14_Node *arg0);
static s32 func_801983BC(D_801B0E14_Node *arg0);
static s32 func_801984FC(D_801B0E14_Node *arg0);
static void func_80198698(void);
static s32 func_80198714(D_801B0E14_Node *arg0);
static s32 func_80198A28(D_801B0E14_Node *arg0);
static s32 func_80198BE4(D_801B0E14_Node *arg0);
static s32 func_80198D08(D_801B0E14_Node *arg0);
static s32 func_80199184(D_801B0E14_Node *arg0);
static s32 func_801995FC(D_801B0E14_Node *arg0);
static void func_80199824(void);
static s32 func_80199A34(D_801B0E14_Node *arg0);
static s32 func_80199E58(D_801B0E14_Node *arg0);
static void func_8019A0C8(void);
static s32 func_8019A108(D_801B0E14_Node *arg0);
static s32 func_8019A54C(D_801B0E14_Node *arg0);
static s32 func_8019BE18(D_801B0E14_Node *arg0);
static void func_8019C024(void);
static void func_8019C6E0(void);
static s32 func_8019C71C(D_801B0E14_Node *arg0);
static void func_8019CA98(void);
static s32 func_8019CB50(D_801B0E14_Node *arg0);
static s32 func_8019D000(D_801B0E14_Node *arg0);
static s32 func_8019D078(D_801B0E14_Node *arg0);
static s32 func_8019D4BC(D_801B0E14_Node *arg0);
static s32 func_8019DA0C(D_801AFFF4_Node *arg0);

POLY_FT3 *func_80192FCC(func_80193BD0_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3);
s32 func_80193764(EffectMesh *arg0, func_80193BD0_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4);
static s32 func_8019A970(D_801B0E14_Node *arg0);
s32 func_8019AFD4(D_801B0E14_Node *arg0);
s32 func_8019B1AC(D_801B0E14_Node *arg0);
static s32 func_8019B42C(D_801B0E14_Node *arg0);
s32 func_8019BAD0(D_801B0E14_Node *arg0);
static s32 func_8019C078(D_801B0E14_Node *arg0);

func_800B2A84_List *func_80190000(EffectAnimSet *arg0) {
    SVECTOR vec;
    D_801AFFF4_Node *task0;
    D_801B0E14_Node *task1;
    s32 i;

    D_801B0E24 = D_801BB09C;
    // D_801B0E24 is a byte buffer that holds several kinds of data, so the records in it need casts.
    D_801AFD20 = (SVECTOR *)(D_801B0E24 + 0x33000);
    D_801AFD24 = (D_801AFD24_Struct *)(D_801B0E24 + 0x2C000);
    D_801AFD28 = (D_801AFD28_Struct *)(D_801B0E24 + 0x2D000);
    D_801AFD2C = (D_801AFD2C_Struct *)(D_801B0E24 + 0x2E000);
    D_801AFD30 = D_801B0E24 + 0x30800;
    D_801AFD34 = (func_800BB368_out *)(D_801B0E24 + 0x33000);
    D_801AFFC4 = arg0;
    D_801AFFC8 = arg0->anims->parts->half[0].unk0;
    D_801AFFCC = arg0->slot;
    func_800B2A00(&D_801AFFF4, D_801AFFD4, sizeof(D_801AFFD4[0]), D_801AFFD4_COUNT);
    task0 = func_800B2A84(&D_801AFFF4, func_8019DA0C);
    task0->unkC = 0;
    func_800B2A00(&D_801B0E14, D_801B0004, sizeof(D_801B0004[0]), D_801B0004_COUNT);
    task1 = func_800B2A84(&D_801B0E14, func_8019D4BC);
    task1->unkC = 0;
    for (i = 0; i < D_801AFD24_COUNT; i++) {
        D_801AFD24[i].unk0 = 0;
    }
    for (i = 0; i < D_801AFD28_COUNT; i++) {
        D_801AFD28[i].unk0 = 0;
    }
    func_800BB084(D_801BB09C);
    vec.vx = 0;
    vec.vy = D_800EF2D0[D_801AFFC8].facing + 2048;
    vec.vz = 0;
    RotMatrix(&vec, &D_801B0E34);
    func_800B37E0(D_801AFFC4->unk002, &D_801B0E2C);
    D_801B0E34.t[0] = 0;
    D_801B0E34.t[1] = 0;
    D_801B0E34.t[2] = D_801B0E2C.vz;
    vec.vx = 0;
    vec.vy = 0;
    vec.vz = -4000;
    ApplyMatrixSV(&D_800EF2D0[D_801AFFC8].mtx, &vec, &vec);
    D_801B0E34.t[0] += vec.vx;
    D_801B0E34.t[1] += vec.vy;
    D_801B0E34.t[2] += vec.vz;
    D_801B0F5C = 0;
    return &D_801AFFF4;
}

static func_80191940_prim *func_80190288(func_80191940_arg0 *arg0, u32 *arg1, s32 arg2, func_80191940_prim *arg3) {
    EffectEmitTexTri *tri;
    func_80191940_prim *prim;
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

static func_80191940_prim *func_80190790(func_80191940_arg0 *arg0, u32 *arg1, s32 arg2, func_80191940_prim *arg3) {
    EffectEmitTexQuad *quad;
    func_80190790_packet *prim;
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
    prim = (func_80190790_packet *)arg3; // the packet buffer holds every kind of packet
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
    return (func_80191940_prim *)prim;
}

static func_80191940_prim *func_80190D90(func_80191940_arg0 *arg0, u32 *arg1, s32 arg2, func_80191940_prim *arg3) {
    EffectEmitGouraudTexTri *tri;
    func_80190D90_packet *prim;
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
    prim = (func_80190D90_packet *)arg3; // the packet buffer holds both kinds of packet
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
    return (func_80191940_prim *)prim;
}

static func_80191940_prim *func_801912D8(func_80191940_arg0 *arg0, u32 *arg1, s32 arg2, func_80191940_prim *arg3) {
    EffectEmitGouraudTexQuad *quad;
    func_801912D8_packet *prim;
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
    prim = (func_801912D8_packet *)arg3; // the packet buffer holds every kind of packet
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
    return (func_80191940_prim *)prim;
}

static func_80191940_prim *func_80191940(func_80191940_arg0 *arg0, u32 *arg1, s32 arg2, func_80191940_prim *arg3) {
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
        arg3 = func_80190288(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_80190790(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    arg0->unk24 += 2;
    if (*arg0->unk24 != 0) {
        arg3 = func_80190D90(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801912D8(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    return arg3;
}

static void func_80191BD8(BattleEffectSlot *arg0, D_800F05F0_Entry *arg1, func_80191BD8_arg2 *arg2, u16 arg3) {
    EffectMesh *mesh = &arg1->unkC.mesh;

    arg0->flags = BATTLE_SLOT_FLAG_UNK02;
    arg0->unk028.word = 0x808080;
    arg0->unk7 = 0;
    arg0->unk060.unk001 = 0;
    arg0->unk060.unk000 = 0;
    arg0->unk060.mesh = arg0->unk060.unk008 = mesh;
    arg0->unk078 = NULL;
    arg0->unk07C = -1;
    arg0->unk084 = (u8 *)arg1; // unk084 is a byte pointer in the shared slot struct
    arg0->unk08C = NULL;
    mesh->skeleton = (EffectSkeleton *)((u8 *)arg2 + arg2->unk4);
    mesh->parts = (u32 *)((u8 *)arg2 + arg2->unk8);
    mesh->unk008 = (u8 *)arg2 + arg2->unkC;
    arg1->unk2 = arg3;
    arg1->unk30 = (u8 *)arg2 + arg2->unk10;
}

static void func_80191C60(BattleEffectSlot *arg0, s16 arg1) {
    func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg1);
}

static void func_80191C90(BattleEffectSlot *arg0) {
    if (func_800BCA3C(&arg0->unk060, &arg0->unk060.unk00C) == 1 && !(arg0->flags & BATTLE_SLOT_FLAG_UNK01)) {
        func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg0->unk060.unk00C.unk0.b);
    }
}

static void func_80191D04(BattleEffectSlot *arg0, MATRIX *arg1) {
    struct EffectAttachment *attach;
    func_80191D04_work *work = func_800B3698(sizeof(func_80191D04_work));

    attach = &arg0->unk060;
    CompMatrix(arg1, &arg0->mtx, &work->unk0);
    func_800BD1B4(attach, &work->unk0);
    work->unk20.unk04 = D_801AFD34;
    work->unk20.unk18 = 320;
    work->unk20.unk14 = 0;
    work->unk20.unk16 = 0;
    work->unk20.unk1A = 216;
    work->unk20.unk10 = D_800FA4FC;
    work->unk20.unk1C.word = arg0->unk028.word;
    *(s32 *)&work->unk20.unk28 = 0; // unk28 to unk2B are cleared as one word
    work->unk20.unk24 = 0;
    work->unk20.unk20 = arg0->unk07C;
    D_800FA5F0 = func_800BB1B4(attach->mesh, &work->unk20, D_800FA5E8->ot, 4, D_800FA5F0);
    func_800BC420(attach);
    func_800B36B8(sizeof(func_80191D04_work));
}

static void func_80191DF4(BattleEffectSlot *arg0, s32 arg1, s32 arg2) {
    RECT rect;
    D_800F05F0_Entry *entry = (D_800F05F0_Entry *)arg0->unk084; // unk084 is a byte pointer in the shared slot struct
    func_80191DF4_record *record;
    u8 *offsets;
    u8 *pair;
    s32 page;
    s32 x;
    s32 y;
    s32 i;

    offsets = entry->unk30;
    if (offsets != NULL && offsets[arg1] != 0) {
        record = (func_80191DF4_record *)(offsets + offsets[arg1]);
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

static void func_80191EFC(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2) {
    arg2->vx = arg0->vy * arg1->vz - arg1->vy * arg0->vz;
    arg2->vy = arg1->vx * arg0->vz - arg0->vx * arg1->vz;
    arg2->vz = arg0->vx * arg1->vy - arg1->vx * arg0->vy;
}

static void func_80191F90(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
    SVECTOR edge1;
    SVECTOR edge2;

    edge1.vx = arg1->vx - arg0->vx;
    edge1.vy = arg1->vy - arg0->vy;
    edge1.vz = arg1->vz - arg0->vz;
    edge2.vx = arg2->vx - arg0->vx;
    edge2.vy = arg2->vy - arg0->vy;
    edge2.vz = arg2->vz - arg0->vz;
    func_80191EFC(&edge1, &edge2, arg3);
    VectorNormalSS(arg3, arg3);
    arg3->pad = -((arg3->vx * arg0->vx + arg3->vy * arg0->vy + arg3->vz * arg0->vz) >> 12);
}

static void func_80192094(SVECTOR *arg0, SVECTOR *arg1) {
    arg1->pad = -((arg1->vx * arg0->vx + arg1->vy * arg0->vy + arg1->vz * arg0->vz) >> 12);
}

static void func_801920E8(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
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

static void func_80192294(func_80193BD0_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3, SVECTOR *arg4) {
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

static void func_801923D4(func_80193BD0_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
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

static void func_801924E8(func_80193BD0_arg0 *arg0) {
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

static void func_801925D8(func_80193BD0_arg0 *arg0) {
    s32 base;

    if (arg0->unk58[3].unk8 != 0) {
        func_801920E8(&arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unkB8, &arg0->unk58[3].unk0);
    }
    if (arg0->unk58[4].unk8 != 0) {
        func_801920E8(&arg0->unk58[1].unk0, &arg0->unk58[2].unk0, &arg0->unkB8, &arg0->unk58[4].unk0);
    }
    if (arg0->unk58[5].unk8 != 0) {
        func_801920E8(&arg0->unk58[2].unk0, &arg0->unk58[0].unk0, &arg0->unkB8, &arg0->unk58[5].unk0);
    }
    base = arg0->unk2C * 8;
    switch (arg0->unk2C) {
    case 1:
    case 2:
    case 4:
        if (arg0->unkC8.ptrs[base + 3]->unkC > 0) {
            func_801923D4(arg0, &arg0->unkC8.ptrs[base]->unk0, &arg0->unkC8.ptrs[base + 1]->unk0, &arg0->unkC8.ptrs[base + 2]->unk0);
        } else {
            func_801923D4(arg0, &arg0->unkC8.ptrs[base + 4]->unk0, &arg0->unkC8.ptrs[base + 5]->unk0, &arg0->unkC8.ptrs[base + 6]->unk0);
        }
        break;
    case 3:
    case 5:
    case 6:
        if (arg0->unkC8.ptrs[base + 3]->unkC > 0) {
            func_801923D4(arg0, &arg0->unkC8.ptrs[base]->unk0, &arg0->unkC8.ptrs[base + 1]->unk0, &arg0->unkC8.ptrs[base + 2]->unk0);
        } else {
            func_80192294(arg0, &arg0->unkC8.ptrs[base + 4]->unk0, &arg0->unkC8.ptrs[base + 5]->unk0, &arg0->unkC8.ptrs[base + 6]->unk0, &arg0->unkC8.ptrs[base + 7]->unk0);
        }
        break;
    }
}

static void func_80192724(func_80193BD0_arg0 *arg0) {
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
                arg0->unk58[3].unk8 = FUNC_80193BD0_ARG0_UNK2C_FLAG_1;
            }
            if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
                arg0->unk58[4].unk8 = FUNC_80193BD0_ARG0_UNK2C_FLAG_2;
            }
            if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
                arg0->unk58[5].unk8 = FUNC_80193BD0_ARG0_UNK2C_FLAG_4;
            }
            arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
            if (arg0->unk2C != 0) {
                func_801925D8(arg0);
            } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
                func_801923D4(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
            }
        }
    }
    arg0->unk28 = (s32 *)rec;
}

static void func_801929E4(func_80193BD0_arg0 *arg0) {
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
                arg0->unk58[3].unk8 = FUNC_80193BD0_ARG0_UNK2C_FLAG_1;
            }
            if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
                arg0->unk58[4].unk8 = FUNC_80193BD0_ARG0_UNK2C_FLAG_2;
            }
            if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
                arg0->unk58[5].unk8 = FUNC_80193BD0_ARG0_UNK2C_FLAG_4;
            }
            arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
            if (arg0->unk2C != 0) {
                func_801925D8(arg0);
            } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
                func_801923D4(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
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
                arg0->unk58[3].unk8 = FUNC_80193BD0_ARG0_UNK2C_FLAG_1;
            }
            if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
                arg0->unk58[4].unk8 = FUNC_80193BD0_ARG0_UNK2C_FLAG_2;
            }
            if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
                arg0->unk58[5].unk8 = FUNC_80193BD0_ARG0_UNK2C_FLAG_4;
            }
            arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
            if (arg0->unk2C != 0) {
                func_801925D8(arg0);
            } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
                func_801923D4(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
            }
        }
    }
    arg0->unk28 = (s32 *)rec;
}

static POLY_FT3 *func_80192EAC(func_80193BD0_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3) {
    func_80193BD0_arg0_unk58 *base;
    s32 i;

    if (!(arg0->unk24 & FUNC_80193BD0_ARG0_UNK24_FLAG_2000)) {
        arg0->unk20 = arg0->unk1C + 2;
    }
    arg0->unk28 = (s32 *)((u8 *)arg0->unk1C + arg0->unk1C[0]); // unk1C[0] is an offset in bytes
    gte_func_801A0774(&arg0->unkB8);
    base = arg0->unk58;
    for (i = 0; i < D_801AFDA4_COUNT; i++) {
        arg0->unkC8.ptrs[i] = &base[D_801AFDA4[i]];
    }
    arg0->unk3C = arg1;
    arg0->unk40 = arg2;
    arg0->unk44 = arg3;
    arg0->unk28 += 2;
    if (*arg0->unk28 != 0) {
        func_80192724(arg0);
    } else {
        arg0->unk28++;
    }
    if (*arg0->unk28 != 0) {
        func_801929E4(arg0);
    } else {
        arg0->unk28++;
    }
    return arg0->unk44;
}

POLY_FT3 *func_80192FCC(func_80193BD0_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3) {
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
            arg0->unk58[3].unk8 = FUNC_80193BD0_ARG0_UNK2C_FLAG_1;
        }
        if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
            arg0->unk58[4].unk8 = FUNC_80193BD0_ARG0_UNK2C_FLAG_2;
        }
        if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
            arg0->unk58[5].unk8 = FUNC_80193BD0_ARG0_UNK2C_FLAG_4;
        }
        arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
        if (arg0->unk2C != 0) {
            func_801925D8(arg0);
        } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
            func_801923D4(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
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
            arg0->unk58[3].unk8 = FUNC_80193BD0_ARG0_UNK2C_FLAG_1;
        }
        if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
            arg0->unk58[4].unk8 = FUNC_80193BD0_ARG0_UNK2C_FLAG_2;
        }
        if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
            arg0->unk58[5].unk8 = FUNC_80193BD0_ARG0_UNK2C_FLAG_4;
        }
        arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
        if (arg0->unk2C != 0) {
            func_801925D8(arg0);
        } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
            func_801923D4(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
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
            arg0->unk58[3].unk8 = FUNC_80193BD0_ARG0_UNK2C_FLAG_1;
        }
        if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
            arg0->unk58[4].unk8 = FUNC_80193BD0_ARG0_UNK2C_FLAG_2;
        }
        if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
            arg0->unk58[5].unk8 = FUNC_80193BD0_ARG0_UNK2C_FLAG_4;
        }
        arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
        if (arg0->unk2C != 0) {
            func_801925D8(arg0);
        } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
            func_801923D4(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
        }
    }
    return arg0->unk44;
}

#ifdef NON_MATCHING
s32 func_80193764(EffectMesh *arg0, func_80193BD0_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4) {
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
    for (i = 0; i < D_801AFDA4_COUNT; i++) {
        arg1->unkC8.ptrs[i] = &arg1->unk58[D_801AFDA4[i]];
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
            gte_SetRotMatrix(D_801B0F7C);
            gte_SetTransMatrix(D_801B0F7C);
            // The packet pointer is passed around as a word.
            arg4 = (s32)func_80192FCC(arg1, arg2, arg3, (POLY_FT3 *)arg4);
        }
    }
    return arg4;
}
#else
INCLUDE_ASM("asm/ovl/effect_185/nonmatchings/effect_185", func_80193764);
#endif

static void func_80193A20(func_80193BD0_arg0 *arg0, BattleEffectSlot *arg1) {
    struct EffectAttachment *attach = &arg1->unk060;
    MATRIX *mtx = &arg0->unkC8.mtx;

    if (!(arg1->flags & BATTLE_SLOT_FLAG_UNK20)) {
        D_800FA5F0 = func_800BC060(arg1, D_800FA5E8->unk4064, 16, D_800FA5F0);
    }
    *mtx = arg1->mtx;
    D_801B0F7C = &D_800F02C8;
    func_800BD1B4(attach, mtx);
    // D_800F085C is a byte cursor reused here as this pointer type.
    arg0->unk4 = (SVECTOR *)D_800F085C;
    // Written as one word: the match needs the cast, or gcc loads D_800FA5F0 too early.
    *(s32 *)&arg0->unk10 = arg1->unk028.word;
    arg0->unk14 = arg1->unk07C;
    D_800FA5F0 = func_80193764(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800BC420(attach);
    if (arg1->unk078 != NULL && !(arg1->flags & BATTLE_SLOT_FLAG_UNK200)) {
        attach = arg1->unk078;
        arg0->unk14 = -1;
        // A bug in the original: func_80193764 has already overwritten this matrix with pointers.
        CompMatrix(mtx, &((func_80193A20_unk078 *)arg1->unk078)->unk24, mtx);
        func_800BD1B4(attach, mtx);
        D_800FA5F0 = func_80193764(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
        func_800BC420(attach);
    }
}

static void func_80193BD0(func_80193BD0_arg0 *arg0, BattleEffectSlot *arg1, MATRIX *arg2) {
    struct EffectAttachment *attach = &arg1->unk060;

    func_800BD1B4(attach, &arg1->mtx);
    // Written as one word: the match needs the cast, or gcc loads D_800FA5F0 too early.
    *(s32 *)&arg0->unk10 = arg1->unk028.word;
    arg0->unk18 = 0;
    D_801B0F7C = arg2;
    arg0->unk14 = arg1->unk07C;
    D_800FA5F0 = func_80193764(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800BC420(attach);
}

static s32 func_80193C74(s16 **arg0) {
    s32 value;

    value = *(*arg0)++;
    if (value < 0) {
        value = D_801B0F82[-value];
    }
    return value;
}

static void func_80193CA8(s16 **arg0, SVECTOR *arg1) {
    arg1->vx = *(*arg0)++ * D_801B1088;
    arg1->vy = *(*arg0)++;
    arg1->vz = *(*arg0)++;
}

static s32 func_80193CF8(s32 arg0, s32 arg1) {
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

static s32 func_80193DF0(func_80193DF0_arg0 *arg0) {
    MATRIX m;
    VECTOR unused; // never used, but the stack frame only has the original's size with it
    func_80193DF0_work *work;
    SVECTOR *other;
    VECTOR *delta;
    func_800C71D8_arg1 *points;
    s32 i;
    s32 count;
    s32 value;
    u16 command;

    work = func_800B3698(sizeof(func_80193DF0_work));
    other = &work->unk8;
    delta = &work->unk10;
    points = &work->unk20;
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        if (arg0->unkC == 0) {
            D_801B0FA4.unk2 = D_801B1014.unk2 = 0;
        }
        while (D_801B0FA4.unk2 == 0 || D_801B1014.unk2 == 0) {
            command = *arg0->unk14++;
            if (command & FUNC_80193DF0_FLAG_40) {
                D_801B1080 = &D_801B0FA4;
                D_801B1084 = &D_801B1014;
            } else {
                D_801B1080 = &D_801B1014;
                D_801B1084 = &D_801B0FA4;
            }
            D_801B1080->unk0 = command & ~(FUNC_80193DF0_FLAG_40 | FUNC_80193DF0_FLAG_80);
            switch (D_801B1080->unk0) {
            case 0:
                D_801B1080->unk2 = func_80193C74(&arg0->unk14);
                break;
            case 1:
                func_80193CA8(&arg0->unk14, &D_801B1080->unk10);
                break;
            case 2:
                D_801B1080->unk2 = func_80193C74(&arg0->unk14);
                func_80193CA8(&arg0->unk14, &work->unk0);
                D_801B1080->unk20.vx = (work->unk0.vx - D_801B1080->unk10.vx) / D_801B1080->unk2;
                D_801B1080->unk20.vy = (work->unk0.vy - D_801B1080->unk10.vy) / D_801B1080->unk2;
                D_801B1080->unk20.vz = (work->unk0.vz - D_801B1080->unk10.vz) / D_801B1080->unk2;
                break;
            case 3:
                D_801B1080->unk2 = func_80193C74(&arg0->unk14);
                D_801B1080->unk28 = *arg0->unk14++;
                D_801B1080->unk8 = ONE / D_801B1080->unk2;
                D_801B1080->unk4 = 0;
                D_801B1080->unk18.vx = D_801B1080->unk10.vx;
                D_801B1080->unk18.vy = D_801B1080->unk10.vy;
                D_801B1080->unk18.vz = D_801B1080->unk10.vz;
                func_80193CA8(&arg0->unk14, &work->unk0);
                D_801B1080->unk20.vx = work->unk0.vx - D_801B1080->unk10.vx;
                D_801B1080->unk20.vy = work->unk0.vy - D_801B1080->unk10.vy;
                D_801B1080->unk20.vz = work->unk0.vz - D_801B1080->unk10.vz;
                break;
            case 4:
                D_801B1080->unk2 = func_80193C74(&arg0->unk14);
                // The script word goes through i because the code doesn't match with another local.
                i = *arg0->unk14++;
                D_801B1080->unk28 = i & 0xFFF0;
                D_801B1080->unk2A = i & 0xF;
                D_801B1080->unk8 = ONE / D_801B1080->unk2;
                D_801B1080->unk4 = 0;
                D_801B1080->unk2C[0] = D_801B1080->unk10;
                for (i = 1; i <= D_801B1080->unk2A; i++) {
                    func_80193CA8(&arg0->unk14, &D_801B1080->unk2C[i]);
                }
                break;
            case 5:
                work->unk0.vx = D_801B1084->unk10.vx - D_801B1080->unk10.vx;
                work->unk0.vy = D_801B1084->unk10.vy - D_801B1080->unk10.vy;
                work->unk0.vz = D_801B1084->unk10.vz - D_801B1080->unk10.vz;
                value = work->unk0.vx * work->unk0.vx + work->unk0.vy * work->unk0.vy + work->unk0.vz * work->unk0.vz;
                D_801B1080->unk4 = SquareRoot0(value);
                D_801B1080->unk18 = D_801B1080->unk10;
                D_801B1080->unk2 = func_80193C74(&arg0->unk14);
                func_80193CA8(&arg0->unk14, &work->unk0);
                D_801B1080->unk20.vx = (work->unk0.vx - D_801B1080->unk10.vx) / D_801B1080->unk2;
                D_801B1080->unk20.vy = (work->unk0.vy - D_801B1080->unk10.vy) / D_801B1080->unk2;
                D_801B1080->unk20.vz = (work->unk0.vz - D_801B1080->unk10.vz) / D_801B1080->unk2;
                switch (D_801B1084->unk0) {
                case 2:
                    other->vx = D_801B1084->unk10.vx + D_801B1084->unk20.vx * D_801B1080->unk2;
                    other->vy = D_801B1084->unk10.vy + D_801B1084->unk20.vy * D_801B1080->unk2;
                    other->vz = D_801B1084->unk10.vz + D_801B1084->unk20.vz * D_801B1080->unk2;
                    break;
                case 3:
                    other->vx = D_801B1084->unk18.vx + D_801B1084->unk20.vx;
                    other->vy = D_801B1084->unk18.vy + D_801B1084->unk20.vy;
                    other->vz = D_801B1084->unk18.vz + D_801B1084->unk20.vz;
                    break;
                case 4:
                    *other = D_801B1080->unk2C[D_801B1080->unk2A];
                    break;
                default:
                    *other = D_801B1084->unk10;
                    break;
                }
                work->unk0.vx -= other->vx;
                work->unk0.vy -= other->vy;
                work->unk0.vz -= other->vz;
                value = work->unk0.vx * work->unk0.vx + work->unk0.vy * work->unk0.vy + work->unk0.vz * work->unk0.vz;
                D_801B1080->unk8 = (SquareRoot0(value) - D_801B1080->unk4) / D_801B1080->unk2;
                break;
            case 6:
                D_800FA500 = *arg0->unk14++;
                break;
            case 7:
                D_801B1080->unk2 = func_80193C74(&arg0->unk14);
                D_801B1080->unk4 = *arg0->unk14++ - D_800FA500;
                D_801B1080->unk28 = D_800FA500;
                D_801B1080->unk8 = D_801B1080->unk2;
                break;
            case 8:
                D_800F02A0 = *arg0->unk14++ * D_801B1088;
                break;
            case 9:
                D_801B1080->unk2 = func_80193C74(&arg0->unk14);
                D_801B1080->unk4 = *arg0->unk14++ * D_801B1088 - D_800F02A0;
                D_801B1080->unk28 = D_800F02A0;
                D_801B1080->unk8 = D_801B1080->unk2;
                break;
            case 10:
                D_801B1080->unk10 = (command & FUNC_80193DF0_FLAG_40) ? D_800E3D70 : D_800E3D78;
                TransposeMatrix(arg0->unk18, &m);
                D_801B1080->unk10.vx -= arg0->unk18->t[0];
                D_801B1080->unk10.vy -= arg0->unk18->t[1];
                D_801B1080->unk10.vz -= arg0->unk18->t[2];
                ApplyMatrixSV(&m, &D_801B1080->unk10, &D_801B1080->unk10);
                break;
            default:
                func_800B36B8(sizeof(func_80193DF0_work));
                return 2;
            }
        }
        D_801B1080 = &D_801B0FA4;
        D_801B1084 = &D_801B1014;
        for (i = 0; i < 2; i++) {
            switch (D_801B1080->unk0) {
            case 0:
            case 1:
                break;
            case 2:
                D_801B1080->unk10.vx += D_801B1080->unk20.vx;
                D_801B1080->unk10.vy += D_801B1080->unk20.vy;
                D_801B1080->unk10.vz += D_801B1080->unk20.vz;
                break;
            case 3:
                D_801B1080->unk4 += D_801B1080->unk8;
                value = func_80193CF8(D_801B1080->unk4, D_801B1080->unk28);
                D_801B1080->unk10.vx = D_801B1080->unk18.vx + (D_801B1080->unk20.vx * value >> 12);
                D_801B1080->unk10.vy = D_801B1080->unk18.vy + (D_801B1080->unk20.vy * value >> 12);
                D_801B1080->unk10.vz = D_801B1080->unk18.vz + (D_801B1080->unk20.vz * value >> 12);
                break;
            case 4:
                D_801B1080->unk4 += D_801B1080->unk8;
                value = func_80193CF8(D_801B1080->unk4, D_801B1080->unk28);
                count = D_801B1080->unk2A + 1;
                func_800C7134(count, D_801B1080->unk2C, points->unk0);
                func_800C71D8(count, points, &D_801B1080->unk10, value);
                break;
            case 5:
                D_801B1080->unk18.vx += D_801B1080->unk20.vx;
                D_801B1080->unk18.vy += D_801B1080->unk20.vy;
                D_801B1080->unk18.vz += D_801B1080->unk20.vz;
                D_801B1080->unk4 += D_801B1080->unk8;
                delta->vx = D_801B1084->unk10.vx - D_801B1080->unk18.vx;
                delta->vy = D_801B1084->unk10.vy - D_801B1080->unk18.vy;
                delta->vz = D_801B1084->unk10.vz - D_801B1080->unk18.vz;
                VectorNormalS(delta, &work->unk0);
                D_801B1080->unk10.vx = D_801B1084->unk10.vx - (work->unk0.vx * D_801B1080->unk4 >> 12);
                D_801B1080->unk10.vy = D_801B1084->unk10.vy - (work->unk0.vy * D_801B1080->unk4 >> 12);
                D_801B1080->unk10.vz = D_801B1084->unk10.vz - (work->unk0.vz * D_801B1080->unk4 >> 12);
                break;
            case 7:
                count = D_801B1080->unk4 * (D_801B1080->unk8 - D_801B1080->unk2 + 1) / D_801B1080->unk8;
                D_800FA500 = D_801B1080->unk28 + count;
                break;
            case 9:
                count = D_801B1080->unk4 * (D_801B1080->unk8 - D_801B1080->unk2 + 1) / D_801B1080->unk8;
                D_800F02A0 = D_801B1080->unk28 + count;
                break;
            }
            D_801B1080->unk2--;
            D_801B1080 = &D_801B1014;
            D_801B1084 = &D_801B0FA4;
        }
    }
    D_801B108C = D_800E3D70;
    D_801B1094 = D_800E3D78;
    ApplyMatrixSV(arg0->unk18, &D_801B0FA4.unk10, &work->unk0);
    work->unk0.vx += arg0->unk18->t[0];
    work->unk0.vy += arg0->unk18->t[1];
    work->unk0.vz += arg0->unk18->t[2];
    ApplyMatrixSV(arg0->unk18, &D_801B1014.unk10, other);
    other->vx += arg0->unk18->t[0];
    other->vy += arg0->unk18->t[1];
    other->vz += arg0->unk18->t[2];
    D_800E3D70 = work->unk0;
    D_800E3D78 = *other;
    func_800B36B8(sizeof(func_80193DF0_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        // Returning here as well keeps the instructions the same as the original's.
        return 0;
    }
    return 0;
}

static void func_80194CD0(s16 *arg0, MATRIX *arg1, BattleEffectSlot *arg2) {
    func_80193DF0_arg0 *task;

    task = func_800B2A84(&D_801B0E14, func_80193DF0);
    task->unkC = 0;
    task->unkE = 0;
    task->unk14 = arg0;
    task->unk18 = arg1;
    task->unk1C = arg2;
    if (rand() % 48 == 1) {
        D_801B1088 = -1;
    } else {
        D_801B1088 = 1;
    }
}

static POLY_FT4 *func_80194D84(func_8019514C_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT4 *arg3) {
    func_80194D84_packet *prim;
    EffectEmitTexQuad *uvRec;
    EffectEmitTexQuad *rec;
    u32 *verts;
    u32 colour;
    s32 count;
    s32 step;
    s32 clip;
    s32 i;
    u32 uv;

    colour = EFFECT_PRIM_CODE(0x2E) | 0x909090;
    count = arg0->unk60;
    verts = arg0->unk0.verts;
    arg0->unk0.cursor++;
    uvRec = (EffectEmitTexQuad *)arg0->unk0.cursor;
    rec = uvRec + (FUNC_80194D84_COUNT - arg0->unk5C);
    step = 128 / (count == FUNC_80194D84_COUNT ? arg0->unk5C + 5 : count + 2);
    step |= (step << 16) | (step << 8);
    prim = (func_80194D84_packet *)arg3;
    for (i = 0; i < count; i++, uvRec++, rec++) {
        if (arg0->unk58 >= arg0->unk5C) {
            break;
        }
        arg0->unk58++;
        gte_ldv3(&verts[rec->idx0], &verts[rec->idx1], &verts[rec->idx2]);
        gte_rtpt();
        setlen(prim, 9);
        prim->unk4 = colour;
        colour -= step;
        prim->unkC = uvRec->uv0;
        prim->unk14 = uvRec->uv1;
        uv = uvRec->uv23;
        prim->unk1C = uv;
        prim->unk24 = uv >> 16;
        gte_stflg(&arg0->unk0.gteFlag);
        if (!(arg0->unk0.gteFlag & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            clip = 0;
            gte_stopz(&arg0->unk0.nclip);
            if (arg0->unk0.nclip != 0 && (arg0->unk0.nclip >= 0 || (arg0->unk0.flags & EFFECT_EMIT_TWO_SIDED))) {
                gte_stsxy3(&prim->unk8, &prim->unk10, &prim->unk18);
                gte_ldv0(&verts[rec->idx3]);
                gte_rtps();
                if (prim->unk8 >= EFFECT_EMIT_CLIP_X) {
                    clip = EFFECT_CLIP_X0;
                }
                if (prim->unk10 >= EFFECT_EMIT_CLIP_X) {
                    clip |= EFFECT_CLIP_X1;
                }
                if (prim->unk18 >= EFFECT_EMIT_CLIP_X) {
                    clip |= EFFECT_CLIP_X2;
                }
                if (prim->unkA >= EFFECT_EMIT_CLIP_Y) {
                    clip |= EFFECT_CLIP_Y0;
                }
                if (prim->unk12 >= EFFECT_EMIT_CLIP_Y) {
                    clip |= EFFECT_CLIP_Y1;
                }
                if (prim->unk1A >= EFFECT_EMIT_CLIP_Y) {
                    clip |= EFFECT_CLIP_Y2;
                }
                gte_stsxy(&prim->unk20);
                gte_avsz4();
                if (prim->unk20 >= EFFECT_EMIT_CLIP_X) {
                    clip |= EFFECT_CLIP_X3;
                }
                if (prim->unk22 >= EFFECT_EMIT_CLIP_Y) {
                    clip |= EFFECT_CLIP_Y3;
                }
                if ((clip & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X && (clip & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                    gte_stotz(&arg0->unk0.otz);
                    if (arg0->unk0.flags & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&prim->unk4);
                        gte_lddp(arg0->unk0.depth);
                        gte_dpcs();
                        gte_strgb(&prim->unk4);
                    }
                    addPrim(&arg1[arg0->unk0.otz >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk0.cursor = (s32 *)uvRec;
    return (POLY_FT4 *)prim;
}

static POLY_FT4 *func_8019514C(func_8019514C_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT4 *arg3) {
    if (!(arg0->unk0.flags & EFFECT_EMIT_UNK2000)) {
        arg0->unk0.verts = (u32 *)(arg0->unk0.stream + 2);
    }
    arg0->unk0.cursor = (s32 *)((u8 *)arg0->unk0.stream + arg0->unk0.stream[0]); // stream[0] is an offset in bytes
    gte_SetFarColor(arg0->unk0.r, arg0->unk0.g, arg0->unk0.b);
    arg0->unk58 = 0;
    arg0->unk0.cursor += 3;
    return func_80194D84(arg0, arg1, arg2, arg3);
}

static void func_801951CC(func_80196BB4_arg0 *arg0, s32 *arg1) {
    s32 count; // declared before rec, which the match needs
    EffectEmitTexTri *rec;
    s32 i;
    D_801AFD2C_Struct *entry;
    SVECTOR *vert;
    s32 *data;
    s32 random;
    s32 x;
    s32 y;
    s32 z;
    s32 scaled;

    data = arg0->unk2C;
    entry = arg0->unk28;
    count = *data;
    arg0->unk2C = data + 1;
    // after the count, the list at unk2C holds EffectEmitTexTri records
    rec = (EffectEmitTexTri *)(data + 1);
    for (i = 0; i < count; i++, rec++, entry++) {
        // the indices count words, but each one points at an SVECTOR
        vert = (SVECTOR *)&arg1[rec->idx0];
        x = vert->vx;
        y = vert->vy;
        z = vert->vz;
        vert = (SVECTOR *)&arg1[rec->idx1];
        x += vert->vx;
        y += vert->vy;
        z += vert->vz;
        vert = (SVECTOR *)&arg1[(u16)rec->idx2uv2];
        x += vert->vx;
        y += vert->vy;
        z += vert->vz;
        random = rand();
        x /= 3;
        y /= 3;
        z /= 3;
        scaled = SquareRoot0(x * x + y * y + z * z) * 6 / 2000;
        entry->unk0.vx = x;
        entry->unk0.vy = y;
        entry->unk0.vz = z;
        entry->unk0.pad = scaled;
        entry->unkE = 0;
        entry->unkA = 0;
        entry->unk18 = 0;
        entry->unk1C = 0;
        // reusing x for this value is needed for the match
        x = random % 50 * (6 - scaled) + 20;
        entry->unk12 = -x;
        entry->unk1A = (random & 7) * 16;
        entry->unk1E = random & 0x38;
    }
    arg0->unk2C = (s32 *)rec;
    arg0->unk28 = entry;
}

static void func_80195424(func_80196BB4_arg0 *arg0, s32 *arg1) {
    s32 count; // declared before rec, which the match needs
    EffectEmitGouraudTexTri *rec;
    s32 i;
    D_801AFD2C_Struct *entry;
    SVECTOR *vert;
    s32 *data;
    s32 random;
    s32 x;
    s32 y;
    s32 z;
    s32 scaled;

    data = arg0->unk2C;
    entry = arg0->unk28;
    count = *data;
    arg0->unk2C = data + 1;
    // after the count, the list at unk2C holds EffectEmitGouraudTexTri records
    rec = (EffectEmitGouraudTexTri *)(data + 1);
    for (i = 0; i < count; i++, rec++, entry++) {
        // the indices count words, but each one points at an SVECTOR
        vert = (SVECTOR *)&arg1[rec->idx0];
        x = vert->vx;
        y = vert->vy;
        z = vert->vz;
        vert = (SVECTOR *)&arg1[rec->idx1];
        x += vert->vx;
        y += vert->vy;
        z += vert->vz;
        vert = (SVECTOR *)&arg1[(u16)rec->idx2uv2];
        x += vert->vx;
        y += vert->vy;
        z += vert->vz;
        random = rand();
        x /= 3;
        y /= 3;
        z /= 3;
        scaled = SquareRoot0(x * x + y * y + z * z) * 6 / 2000;
        entry->unk0.vx = x;
        entry->unk0.vy = y;
        entry->unk0.vz = z;
        entry->unk0.pad = scaled;
        entry->unkE = 0;
        entry->unkA = 0;
        entry->unk18 = 0;
        entry->unk1A = (random & 7) * 16;
        // reusing x for this value is needed for the match
        x = random % 50 * (6 - scaled) + 20;
        entry->unk12 = -x;
        if (random & 1) {
            entry->unk1A = -((random & 7) * 16);
        }
        entry->unk1C = 0;
        entry->unk1E = random & 0x38;
        if (!(random & 1)) {
            entry->unk1E = -(random & 0x38);
        }
    }
    arg0->unk2C = (s32 *)rec;
    arg0->unk28 = entry;
}

static void func_80195694(func_80196BB4_arg0 *arg0) {
    s32 *data;
    s32 *cursor;

    // advancing a copy of the pointer, instead of data + 2, is needed for the match
    cursor = arg0->unk0;
    data = cursor;
    cursor += 2;
    arg0->unk4 = cursor;
    arg0->unk2C = (s32 *)((u8 *)data + data[0]) + 2; // data[0] is an offset in bytes
    func_801951CC(arg0, arg0->unk4);
    arg0->unk2C += 3;
    func_80195424(arg0, arg0->unk4);
}

static POLY_FT3 *func_801956FC(func_80196BB4_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3) {
    func_801956FC_packet *prim;
    EffectEmitTexTri *rec;
    s32 i; // declared before entry, which the match needs
    D_801AFD2C_Struct *entry;
    s32 *data;
    s32 *verts;
    s32 count;
    s32 limit;
    s32 idx0;
    s32 idx1;
    s32 idx2;

    data = arg0->unk2C;
    entry = arg0->unk28;
    limit = arg0->unk20;
    verts = arg0->unk4;
    count = *data;
    arg0->unk2C = data + 1;
    // after the count, the list at unk2C holds EffectEmitTexTri records
    rec = (EffectEmitTexTri *)(data + 1);
    prim = (func_801956FC_packet *)arg3;
    for (i = 0; i < count; i++, rec++, entry++) {
        if (entry->unk0.pad < limit || limit >= 6) {
            idx0 = rec->idx0;
            idx1 = rec->idx1;
            idx2 = (u16)rec->idx2uv2;
            // The do/while (0) does nothing, but the compiled code only matches the original with it.
            do {
                gte_ldv3(&verts[idx0], &verts[idx1], &verts[idx2]);
            } while (0);
            gte_rtpt();
            setlen(prim, 7);
            prim->unk4 = rec->colour;
            prim->unkC = rec->uv0;
            prim->unk14 = rec->uv1;
            prim->unk1C = rec->idx2uv2 >> 16;
            gte_stflg(&arg0->unk3C);
            if (!(arg0->unk3C & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
                gte_nclip();
                gte_stopz(&arg0->unk30);
                if (arg0->unk30 != 0 && (arg0->unk30 >= 0 || (arg0->unk1C & EFFECT_EMIT_TWO_SIDED))) {
                    gte_stsxy3(&prim->unk8, &prim->unk10, &prim->unk18);
                    gte_avsz3();
                    gte_stotz(&arg0->unk38);
                    addPrim(&arg1[arg0->unk38 >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk2C = (s32 *)rec;
    arg0->unk28 = entry;
    return (POLY_FT3 *)prim;
}

static POLY_GT3 *func_80195900(func_80196BB4_arg0 *arg0, u32 *arg1, s32 arg2, POLY_GT3 *arg3) {
    func_80195900_packet *prim;
    EffectEmitGouraudTexTri *rec;
    s32 i; // declared before entry, which the match needs
    D_801AFD2C_Struct *entry;
    s32 *data;
    s32 *verts;
    s32 count;
    s32 limit;
    s32 idx0;
    s32 idx1;
    s32 idx2;

    data = arg0->unk2C;
    entry = arg0->unk28;
    limit = arg0->unk20;
    verts = arg0->unk4;
    count = *data;
    arg0->unk2C = data + 1;
    // after the count, the list at unk2C holds EffectEmitGouraudTexTri records
    rec = (EffectEmitGouraudTexTri *)(data + 1);
    prim = (func_80195900_packet *)arg3;
    for (i = 0; i < count; i++, rec++, entry++) {
        if (entry->unk0.pad < limit || limit >= 6) {
            idx0 = rec->idx0;
            idx1 = rec->idx1;
            idx2 = (u16)rec->idx2uv2;
            // The do/while (0) makes gcc count these uses of verts as one loop deeper, so
            // verts gets the register it has in the original.
            do {
                gte_ldv3(&verts[idx0], &verts[idx1], &verts[idx2]);
            } while (0);
            gte_rtpt();
            setlen(prim, 9);
            prim->unk4 = rec->colour0;
            prim->unk10 = rec->colour1;
            prim->unk1C = rec->colour2;
            prim->unkC = rec->uv0;
            prim->unk18 = rec->uv1;
            prim->unk24 = rec->idx2uv2 >> 16;
            gte_stflg(&arg0->unk3C);
            if (!(arg0->unk3C & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
                gte_nclip();
                gte_stopz(&arg0->unk30);
                if (arg0->unk30 != 0 && (arg0->unk30 >= 0 || (arg0->unk1C & EFFECT_EMIT_G_TWO_SIDED))) {
                    gte_stsxy3(&prim->unk8, &prim->unk14, &prim->unk20);
                    gte_avsz3();
                    gte_stotz(&arg0->unk38);
                    addPrim(&arg1[arg0->unk38 >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk2C = (s32 *)rec;
    arg0->unk28 = entry;
    return (POLY_GT3 *)prim;
}

static POLY_GT3 *func_80195B1C(func_80196BB4_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3) {
    s32 *data;
    s32 *cursor;
    POLY_GT3 *gt3;

    // advancing a copy of the pointer, instead of data + 2, is needed for the match
    cursor = arg0->unk0;
    data = cursor;
    cursor += 2;
    arg0->unk4 = cursor;
    arg0->unk2C = (s32 *)((u8 *)data + data[0]); // data[0] is an offset in bytes
    gte_SetFarColor(arg0->unk8, arg0->unk9, arg0->unkA);
    gte_SetRotMatrix(&arg0->unk7C);
    gte_SetTransMatrix(&arg0->unk7C);
    arg0->unk2C += 2;
    // The POLY_GT3s go into the same buffer, right behind the POLY_FT3s.
    gt3 = (POLY_GT3 *)func_801956FC(arg0, arg1, arg2, arg3);
    arg0->unk2C += 3;
    gt3 = func_80195900(arg0, arg1, arg2, gt3);
    arg0->unk24 = (POLY_GT3 *)arg3 != gt3;
    return gt3;
}

static POLY_FT3 *func_80195C20(func_80196BB4_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3) {
    func_801956FC_packet *prim;
    EffectEmitTexTri *rec;
    s32 count; // declared before i, which the match needs
    s32 i;
    D_801AFD2C_Struct *entry;
    s32 *data;
    s32 *verts;
    s32 limit;

    data = arg0->unk2C;
    entry = arg0->unk28;
    count = *data;
    arg0->unk2C = data + 1;
    // after the count, the list at unk2C holds EffectEmitTexTri records
    rec = (EffectEmitTexTri *)(data + 1);
    limit = arg0->unk20;
    // the indices into verts count words, but each one points at an SVECTOR
    verts = arg0->unk4;
    prim = (func_801956FC_packet *)arg3;
    for (i = 0; i < count; i++, rec++, entry++) {
        if (entry->unkE >= 0) {
            if (entry->unk0.pad * 2 < limit) {
                arg0->unk64 = entry->unk0;
                arg0->unk40 = *(SVECTOR *)&verts[rec->idx0];
                arg0->unk40.vx -= arg0->unk64.vx;
                arg0->unk40.vy -= arg0->unk64.vy;
                arg0->unk40.vz -= arg0->unk64.vz;
                arg0->unk48 = *(SVECTOR *)&verts[rec->idx1];
                arg0->unk48.vx -= arg0->unk64.vx;
                arg0->unk48.vy -= arg0->unk64.vy;
                arg0->unk48.vz -= arg0->unk64.vz;
                arg0->unk50 = *(SVECTOR *)&verts[(u16)rec->idx2uv2];
                arg0->unk50.vx -= arg0->unk64.vx;
                arg0->unk50.vy -= arg0->unk64.vy;
                arg0->unk50.vz -= arg0->unk64.vz;
                arg0->unk9C.t[0] = arg0->unk64.vx;
                arg0->unk9C.t[1] = arg0->unk64.vy + entry->unkA;
                arg0->unk9C.t[2] = arg0->unk64.vz;
                arg0->unkC = entry->unkE != 0 ? entry->unkE * 85 : -ONE;
                arg0->unk6C.vx = arg0->unk6C.vy = arg0->unk6C.vz = ONE - entry->unkE * 128;
                if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                    entry->unkA += entry->unk12;
                    entry->unk12 -= entry->unk12 >> 3;
                    entry->unk18 += entry->unk1A;
                    entry->unk1C += entry->unk1E;
                    entry->unkE++;
                    if (entry->unkE >= 48) {
                        entry->unkE = -1;
                    }
                }
                arg0->unk64.vx = entry->unk18;
                arg0->unk64.vy = 0;
                arg0->unk64.vz = entry->unk1C;
                RotMatrix(&arg0->unk64, &arg0->unk9C);
                ScaleMatrix(&arg0->unk9C, &arg0->unk6C);
                CompMatrix(&arg0->unk7C, &arg0->unk9C, &arg0->unk9C);
                gte_SetRotMatrix(&arg0->unk9C);
                gte_SetTransMatrix(&arg0->unk9C);
            } else {
                // The do/while (0) makes gcc count these uses of verts as one loop deeper, so
                // verts gets the register it has in the original.
                do {
                    arg0->unk40 = *(SVECTOR *)&verts[rec->idx0];
                    arg0->unk48 = *(SVECTOR *)&verts[rec->idx1];
                    arg0->unk50 = *(SVECTOR *)&verts[(u16)rec->idx2uv2];
                } while (0);
                gte_SetRotMatrix(&arg0->unk7C);
                gte_SetTransMatrix(&arg0->unk7C);
                arg0->unkC = 0;
            }
            gte_ldv3(&arg0->unk40, &arg0->unk48, &arg0->unk50);
            gte_rtpt();
            setlen(prim, 7);
            prim->unk4 = rec->colour;
            prim->unkC = rec->uv0;
            prim->unk14 = rec->uv1;
            prim->unk1C = rec->idx2uv2 >> 16;
            gte_stflg(&arg0->unk3C);
            if (!(arg0->unk3C & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
                gte_nclip();
                gte_stopz(&arg0->unk30);
                if (arg0->unk30 != 0 && (arg0->unk30 >= 0 || (arg0->unk1C & EFFECT_EMIT_G_TWO_SIDED))) {
                    gte_stsxy3(&prim->unk8, &prim->unk10, &prim->unk18);
                    gte_avsz3();
                    gte_stotz(&arg0->unk38);
                    gte_ldrgb(&prim->unk4);
                    gte_lddp(arg0->unkC);
                    gte_dpcs();
                    gte_strgb(&prim->unk4);
                    addPrim(&arg1[arg0->unk38 >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk2C = (s32 *)rec;
    arg0->unk28 = entry;
    return (POLY_FT3 *)prim;
}

static POLY_GT3 *func_80196234(func_80196BB4_arg0 *arg0, u32 *arg1, s32 arg2, POLY_GT3 *arg3) {
    func_80195900_packet *prim;
    EffectEmitGouraudTexTri *rec;
    s32 count; // declared before i, which the match needs
    s32 i;
    D_801AFD2C_Struct *entry;
    s32 *data;
    s32 *verts;
    s32 limit;

    data = arg0->unk2C;
    entry = arg0->unk28;
    count = *data;
    arg0->unk2C = data + 1;
    // after the count, the list at unk2C holds EffectEmitGouraudTexTri records
    rec = (EffectEmitGouraudTexTri *)(data + 1);
    limit = arg0->unk20;
    // the indices into verts count words, but each one points at an SVECTOR
    verts = arg0->unk4;
    prim = (func_80195900_packet *)arg3;
    for (i = 0; i < count; i++, rec++, entry++) {
        if (entry->unkE >= 0) {
            if (entry->unk0.pad * 2 < limit) {
                arg0->unk64 = entry->unk0;
                arg0->unk40 = *(SVECTOR *)&verts[rec->idx0];
                arg0->unk40.vx -= arg0->unk64.vx;
                arg0->unk40.vy -= arg0->unk64.vy;
                arg0->unk40.vz -= arg0->unk64.vz;
                arg0->unk48 = *(SVECTOR *)&verts[rec->idx1];
                arg0->unk48.vx -= arg0->unk64.vx;
                arg0->unk48.vy -= arg0->unk64.vy;
                arg0->unk48.vz -= arg0->unk64.vz;
                arg0->unk50 = *(SVECTOR *)&verts[(u16)rec->idx2uv2];
                arg0->unk50.vx -= arg0->unk64.vx;
                arg0->unk50.vy -= arg0->unk64.vy;
                arg0->unk50.vz -= arg0->unk64.vz;
                arg0->unk9C.t[0] = arg0->unk64.vx;
                arg0->unk9C.t[1] = arg0->unk64.vy + entry->unkA;
                arg0->unk9C.t[2] = arg0->unk64.vz;
                arg0->unkC = entry->unkE != 0 ? entry->unkE * 85 : -ONE;
                arg0->unk6C.vx = arg0->unk6C.vy = arg0->unk6C.vz = ONE - entry->unkE * 128;
                if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                    entry->unkA += entry->unk12;
                    entry->unk12 -= entry->unk12 >> 3;
                    entry->unk18 += entry->unk1A;
                    entry->unk1C += entry->unk1E;
                    entry->unkE++;
                    if (entry->unkE >= 48) {
                        entry->unkE = -1;
                    }
                }
                arg0->unk64.vx = entry->unk18;
                arg0->unk64.vy = 0;
                arg0->unk64.vz = entry->unk1C;
                RotMatrix(&arg0->unk64, &arg0->unk9C);
                ScaleMatrix(&arg0->unk9C, &arg0->unk6C);
                CompMatrix(&arg0->unk7C, &arg0->unk9C, &arg0->unk9C);
                gte_SetRotMatrix(&arg0->unk9C);
                gte_SetTransMatrix(&arg0->unk9C);
            } else {
                // The do/while (0) makes gcc count these uses of verts as one loop deeper, so
                // verts gets the register it has in the original.
                do {
                    arg0->unk40 = *(SVECTOR *)&verts[rec->idx0];
                    arg0->unk48 = *(SVECTOR *)&verts[rec->idx1];
                    arg0->unk50 = *(SVECTOR *)&verts[(u16)rec->idx2uv2];
                } while (0);
                gte_SetRotMatrix(&arg0->unk7C);
                gte_SetTransMatrix(&arg0->unk7C);
                arg0->unkC = 0;
            }
            gte_ldv3(&arg0->unk40, &arg0->unk48, &arg0->unk50);
            gte_rtpt();
            setlen(prim, 9);
            prim->unk4 = rec->colour0;
            prim->unkC = rec->uv0;
            prim->unk18 = rec->uv1;
            prim->unk24 = rec->idx2uv2 >> 16;
            gte_stflg(&arg0->unk3C);
            if (!(arg0->unk3C & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
                gte_nclip();
                gte_stopz(&arg0->unk30);
                if (arg0->unk30 != 0 && (arg0->unk30 >= 0 || (arg0->unk1C & EFFECT_EMIT_G_TWO_SIDED))) {
                    gte_stsxy3(&prim->unk8, &prim->unk14, &prim->unk20);
                    gte_avsz3();
                    gte_stotz(&arg0->unk38);
                    gte_ldrgb3(&rec->colour1, &rec->colour2, &prim->unk4);
                    gte_lddp(arg0->unkC);
                    gte_dpct();
                    gte_strgb3(&prim->unk10, &prim->unk1C, &prim->unk4);
                    addPrim(&arg1[arg0->unk38 >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk2C = (s32 *)rec;
    arg0->unk28 = entry;
    return (POLY_GT3 *)prim;
}

static POLY_GT3 *func_80196868(func_80196BB4_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3) {
    s32 *data;
    s32 *cursor;
    POLY_GT3 *gt3;

    // advancing a copy of the pointer, instead of data + 2, is needed for the match
    cursor = arg0->unk0;
    data = cursor;
    cursor += 2;
    arg0->unk4 = cursor;
    arg0->unk2C = (s32 *)((u8 *)data + data[0]); // data[0] is an offset in bytes
    gte_SetFarColor(arg0->unk8, arg0->unk9, arg0->unkA);
    arg0->unk2C += 2;
    // The POLY_GT3s go into the same buffer, right behind the POLY_FT3s.
    gt3 = (POLY_GT3 *)func_80195C20(arg0, arg1, arg2, arg3);
    arg0->unk2C += 3;
    gt3 = func_80196234(arg0, arg1, arg2, gt3);
    arg0->unk24 = (POLY_GT3 *)arg3 != gt3;
    return gt3;
}

static void func_80196928(func_80196BB4_arg0 *arg0, s32 *arg1) {
    s32 count;
    EffectEmitTexTri *rec;
    s32 i;
    D_801AFD2C_Struct *entry;
    SVECTOR *vert;
    s32 *data;
    s32 random;
    s32 x;
    s32 y;
    s32 z;
    s32 scaled;

    data = arg0->unk2C;
    entry = arg0->unk28;
    count = *data;
    arg0->unk2C = data + 1;
    // after the count, the list at unk2C holds EffectEmitTexTri records
    rec = (EffectEmitTexTri *)(data + 1);
    for (i = 0; i < count; i++, rec++, entry++) {
        // the indices count words, but each one points at an SVECTOR
        vert = (SVECTOR *)&arg1[rec->idx0];
        x = vert->vx;
        y = vert->vy;
        z = vert->vz;
        vert = (SVECTOR *)&arg1[rec->idx1];
        x += vert->vx;
        y += vert->vy;
        z += vert->vz;
        vert = (SVECTOR *)&arg1[(u16)rec->idx2uv2];
        x += vert->vx;
        y += vert->vy;
        z += vert->vz;
        random = rand();
        x /= 3;
        y /= 3;
        z /= 3;
        scaled = SquareRoot0(x * x + y * y + z * z) / 190;
        entry->unk0.vx = x;
        entry->unk0.vy = y;
        entry->unk0.vz = z;
        VectorNormalSS(&entry->unk0, &arg0->unk40);
        entry->unk0.pad = scaled;
        entry->unkE = 0;
        entry->unkA = 0;
        // reusing x for this value is needed for the match
        x = random % 135 + 95;
        entry->unk10 = (x * arg0->unk40.vx) >> 12;
        entry->unk12 = (x * arg0->unk40.vy) >> 12;
        entry->unk14 = (x * arg0->unk40.vz) >> 12;
        entry->unk18 = 0;
        entry->unk1A = (random & 7) * 32;
        entry->unk1C = 0;
        entry->unk1E = random & 0x38;
    }
    arg0->unk2C = (s32 *)rec;
    arg0->unk28 = entry;
}

static void func_80196BB4(func_80196BB4_arg0 *arg0) {
    s32 *data;
    s32 *cursor;

    // advancing a copy of the pointer, instead of data + 2, is needed for the match
    cursor = arg0->unk0;
    data = cursor;
    cursor += 2;
    arg0->unk4 = cursor;
    arg0->unk2C = (s32 *)((u8 *)data + data[0]) + 2; // data[0] is an offset in bytes
    func_80196928(arg0, arg0->unk4);
}

static POLY_FT3 *func_80196BF8(func_80196BB4_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3) {
    func_801956FC_packet *prim;
    EffectEmitTexTri *rec;
    s32 count; // declared before i, which the match needs
    s32 i;
    D_801AFD2C_Struct *entry;
    s32 *data;
    s32 *verts;
    s32 limit;
    u32 code;

    data = arg0->unk2C;
    entry = arg0->unk28;
    count = *data;
    arg0->unk2C = data + 1;
    // after the count, the list at unk2C holds EffectEmitTexTri records
    rec = (EffectEmitTexTri *)(data + 1);
    limit = arg0->unk20;
    // the indices into verts count words, but each one points at an SVECTOR
    verts = arg0->unk4;
    prim = (func_801956FC_packet *)arg3;
    for (i = 0; i < count; i++, rec++, entry++) {
        if (entry->unkE >= 0) {
            if (entry->unk0.pad < limit) {
                arg0->unk64 = entry->unk0;
                arg0->unk40 = *(SVECTOR *)&verts[rec->idx0];
                arg0->unk40.vx -= arg0->unk64.vx;
                arg0->unk40.vy -= arg0->unk64.vy;
                arg0->unk40.vz -= arg0->unk64.vz;
                arg0->unk48 = *(SVECTOR *)&verts[rec->idx1];
                arg0->unk48.vx -= arg0->unk64.vx;
                arg0->unk48.vy -= arg0->unk64.vy;
                arg0->unk48.vz -= arg0->unk64.vz;
                arg0->unk50 = *(SVECTOR *)&verts[(u16)rec->idx2uv2];
                arg0->unk50.vx -= arg0->unk64.vx;
                arg0->unk50.vy -= arg0->unk64.vy;
                arg0->unk50.vz -= arg0->unk64.vz;
                arg0->unk9C.t[0] = arg0->unk64.vx + entry->unk8;
                arg0->unk9C.t[1] = arg0->unk64.vy + entry->unkA;
                arg0->unk9C.t[2] = arg0->unk64.vz + entry->unkC;
                arg0->unkC = entry->unkE != 0 ? ONE / arg0->unk14 * entry->unkE : -ONE;
                arg0->unk6C.vx = arg0->unk6C.vy = arg0->unk6C.vz = ONE - (entry->unkE << arg0->unk18);
                if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                    entry->unk8 += entry->unk10;
                    entry->unkA += entry->unk12;
                    entry->unkC += entry->unk14;
                    entry->unk10 -= entry->unk10 >> arg0->unk10;
                    entry->unk12 -= entry->unk12 >> arg0->unk10;
                    entry->unk14 -= entry->unk14 >> arg0->unk10;
                    entry->unk18 += entry->unk1A;
                    entry->unk1C += entry->unk1E;
                    entry->unkE++;
                    if (entry->unkE >= arg0->unk14) {
                        entry->unkE = -1;
                    }
                }
                arg0->unk64.vx = entry->unk18;
                arg0->unk64.vy = 0;
                arg0->unk64.vz = entry->unk1C;
                RotMatrix(&arg0->unk64, &arg0->unk9C);
                ScaleMatrix(&arg0->unk9C, &arg0->unk6C);
                CompMatrix(&arg0->unk7C, &arg0->unk9C, &arg0->unk9C);
                gte_SetRotMatrix(&arg0->unk9C);
                gte_SetTransMatrix(&arg0->unk9C);
                code = EFFECT_PRIM_CODE(2);
            } else {
                // The do/while (0) makes gcc count these uses of verts as one loop deeper, so
                // verts gets the register it has in the original.
                do {
                    arg0->unk40 = *(SVECTOR *)&verts[rec->idx0];
                    arg0->unk48 = *(SVECTOR *)&verts[rec->idx1];
                    arg0->unk50 = *(SVECTOR *)&verts[(u16)rec->idx2uv2];
                } while (0);
                gte_SetRotMatrix(&arg0->unk7C);
                gte_SetTransMatrix(&arg0->unk7C);
                code = 0;
                arg0->unkC = 0;
            }
            gte_ldv3(&arg0->unk40, &arg0->unk48, &arg0->unk50);
            gte_rtpt();
            setlen(prim, 7);
            prim->unk4 = rec->colour | code;
            prim->unkC = rec->uv0;
            prim->unk14 = rec->uv1;
            prim->unk1C = rec->idx2uv2 >> 16;
            gte_stflg(&arg0->unk3C);
            if (!(arg0->unk3C & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
                gte_nclip();
                gte_stopz(&arg0->unk30);
                if (arg0->unk30 != 0 && (arg0->unk30 >= 0 || (arg0->unk1C & EFFECT_EMIT_G_TWO_SIDED))) {
                    gte_stsxy3(&prim->unk8, &prim->unk10, &prim->unk18);
                    gte_avsz3();
                    gte_stotz(&arg0->unk38);
                    gte_ldrgb(&prim->unk4);
                    gte_lddp(arg0->unkC);
                    gte_dpcs();
                    gte_strgb(&prim->unk4);
                    addPrim(&arg1[arg0->unk38 >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk2C = (s32 *)rec;
    arg0->unk28 = entry;
    return (POLY_FT3 *)prim;
}

static POLY_FT3 *func_801972CC(func_80196BB4_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3) {
    s32 *data;
    s32 *cursor;
    POLY_FT3 *end;

    // advancing a copy of the pointer, instead of data + 2, is needed for the match
    cursor = arg0->unk0;
    data = cursor;
    cursor += 2;
    arg0->unk4 = cursor;
    arg0->unk2C = (s32 *)((u8 *)data + data[0]); // data[0] is an offset in bytes
    gte_SetFarColor(arg0->unk8, arg0->unk9, arg0->unkA);
    arg0->unk2C += 2;
    end = func_80196BF8(arg0, arg1, arg2, arg3);
    arg0->unk24 = arg3 != end;
    return end;
}

static void func_80197354(func_80196BB4_arg0 *arg0, s32 *arg1) {
    s32 count;
    EffectEmitTexTri *rec;
    s32 i;
    D_801AFD2C_Struct *entry;
    SVECTOR *vert;
    s32 *data;
    s32 random;
    s32 x;
    s32 y;
    s32 z;
    s32 scaled;
    s32 value;

    data = arg0->unk2C;
    entry = arg0->unk28;
    count = *data;
    arg0->unk2C = data + 1;
    // after the count, the list at unk2C holds EffectEmitTexTri records
    rec = (EffectEmitTexTri *)(data + 1);
    for (i = 0; i < count; i++, rec++, entry++) {
        // the indices count words, but each one points at an SVECTOR
        vert = (SVECTOR *)&arg1[rec->idx0];
        x = vert->vx;
        y = vert->vy;
        z = vert->vz;
        vert = (SVECTOR *)&arg1[rec->idx1];
        x += vert->vx;
        y += vert->vy;
        z += vert->vz;
        vert = (SVECTOR *)&arg1[(u16)rec->idx2uv2];
        x += vert->vx;
        y += vert->vy;
        z += vert->vz;
        random = rand();
        x /= 3;
        y /= 3;
        z /= 3;
        entry->unk0.vx = x;
        entry->unk0.vy = y;
        entry->unk0.vz = z;
        z += 5050;
        scaled = SquareRoot0(x * x + y * y + z * z) / 675;
        entry->unk0.pad = scaled;
        entry->unk8 = entry->unkA = entry->unkC = entry->unkE = 0;
        entry->unk10 = 0;
        entry->unk14 = 0;
        entry->unk18 = 0;
        value = (random & 7) * 24;
        entry->unk1A = value;
        // reusing x for this value is needed for the match
        x = random % 190 + 10;
        entry->unk12 = -x;
        if (random & 1) {
            entry->unk1A = -value;
        }
        entry->unk1C = 0;
        entry->unk1E = (random * 2) & 0x70;
    }
    arg0->unk2C = (s32 *)rec;
    arg0->unk28 = entry;
}

static void func_801975BC(func_80196BB4_arg0 *arg0) {
    s32 *data;
    s32 *cursor;

    // advancing a copy of the pointer, instead of data + 2, is needed for the match
    cursor = arg0->unk0;
    data = cursor;
    cursor += 2;
    arg0->unk4 = cursor;
    arg0->unk2C = (s32 *)((u8 *)data + data[0]) + 2; // data[0] is an offset in bytes
    func_80197354(arg0, arg0->unk4);
}

static POLY_FT3 *func_80197600(func_80196BB4_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3) {
    func_801956FC_packet *prim;
    EffectEmitTexTri *rec;
    D_801AFD2C_Struct *entry;
    s32 i;
    s32 *data;
    s32 *verts;
    s32 count;
    s32 limit;
    s32 idx0;
    s32 idx1;
    s32 idx2;

    data = arg0->unk2C;
    entry = arg0->unk28;
    limit = arg0->unk20;
    verts = arg0->unk4;
    count = *data;
    arg0->unk2C = data + 1;
    // after the count, the list at unk2C holds EffectEmitTexTri records
    rec = (EffectEmitTexTri *)(data + 1);
    prim = (func_801956FC_packet *)arg3;
    for (i = 0; i < count; i++, rec++, entry++) {
        if (entry->unk0.pad < limit || limit >= 16) {
            idx0 = rec->idx0;
            idx1 = rec->idx1;
            idx2 = (u16)rec->idx2uv2;
            // The do/while (0) makes gcc count these uses of verts as one loop deeper, so
            // verts gets the register it has in the original.
            do {
                gte_ldv3(&verts[idx0], &verts[idx1], &verts[idx2]);
            } while (0);
            gte_rtpt();
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                entry->unk8 += 48;
            }
            if (entry->unk8 <= 96) {
                prim->unk4 = entry->unk8 | (entry->unk8 << 8) | (entry->unk8 << 16) | EFFECT_PRIM_CODE(0x26);
            } else {
                prim->unk4 = EFFECT_PRIM_CODE(0x24) | 0x808080;
            }
            setlen(prim, 7);
            if (arg0->unk1C & EFFECT_EMIT_SEMITRANS) {
                prim->unk4 |= EFFECT_PRIM_CODE(2);
            }
            prim->unkC = rec->uv0;
            prim->unk14 = rec->uv1;
            prim->unk1C = rec->idx2uv2 >> 16;
            gte_stflg(&arg0->unk3C);
            if (!(arg0->unk3C & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
                gte_nclip();
                gte_stopz(&arg0->unk30);
                if (arg0->unk30 != 0 && (arg0->unk30 >= 0 || (arg0->unk1C & EFFECT_EMIT_TWO_SIDED))) {
                    gte_stsxy3(&prim->unk8, &prim->unk10, &prim->unk18);
                    gte_avsz3();
                    gte_stotz(&arg0->unk38);
                    addPrim(&arg1[arg0->unk38 >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk2C = (s32 *)rec;
    arg0->unk28 = entry;
    return (POLY_FT3 *)prim;
}

static POLY_FT3 *func_8019788C(func_80196BB4_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3) {
    s32 *data;
    s32 *cursor;
    POLY_FT3 *end;

    // advancing a copy of the pointer, instead of data + 2, is needed for the match
    cursor = arg0->unk0;
    data = cursor;
    cursor += 2;
    arg0->unk4 = cursor;
    arg0->unk2C = (s32 *)((u8 *)data + data[0]); // data[0] is an offset in bytes
    gte_SetFarColor(arg0->unk8, arg0->unk9, arg0->unkA);
    gte_SetRotMatrix(&arg0->unk7C);
    gte_SetTransMatrix(&arg0->unk7C);
    arg0->unk2C += 2;
    end = func_80197600(arg0, arg1, arg2, arg3);
    arg0->unk24 = arg3 != end;
    return end;
}

static void func_80197958(s32 (*arg0)(D_801B0E14_Node *)) {
    D_801B0E14_Node *task;

    task = func_800B2A84(&D_801B0E14, arg0);
    task->unkC = 0;
    task->unkE = 0;
}

static void func_80197984(MATRIX *arg0) {
    // The first eight elements are cleared as four packed words.
    *(s32 *)&arg0->m[0][0] = *(s32 *)&arg0->m[0][2] = *(s32 *)&arg0->m[1][1] = *(s32 *)&arg0->m[2][0] = 0;
    arg0->m[0][0] = arg0->m[1][1] = arg0->m[2][2] = ONE;
}

static void func_801979A8(s32 arg0) {
    VECTOR delta;
    SVECTOR *src;
    SVECTOR *dst;
    SVECTOR *edge;
    s32 start;
    s32 length;
    s32 i;

    for (i = 0; i < D_801AFD20_COUNT; i++) {
        D_801AFD20[i].pad = 0;
    }
    start = (36 - arg0) * 2;
    edge = D_8019E214;
    src = &D_8019E214[start];
    // advancing dst separately, instead of using &D_801AFD20[start], is needed for the match
    dst = D_801AFD20;
    dst += start;
    arg0++;
    for (i = 0; i < arg0; i++) {
        delta.vx = edge[1].vx - edge[0].vx;
        delta.vy = edge[1].vy - edge[0].vy;
        delta.vz = edge[1].vz - edge[0].vz;
        // reusing length for the sum, instead of passing it directly, is needed for the match
        length = delta.vx * delta.vx + delta.vy * delta.vy + delta.vz * delta.vz;
        length = SquareRoot0(length) >> 1;
        dst[0].vx = dst[1].vx = (src[1].vx + src[0].vx) >> 1;
        dst[0].vy = dst[1].vy = (src[1].vy + src[0].vy) >> 1;
        dst[0].vz = dst[1].vz = (src[1].vz + src[0].vz) >> 1;
        if (i == 0) {
            D_801B0F74 = D_801B0F6C;
            D_801B0F6C = dst[0];
            if (D_801B0F6C.vy < D_801B0F74.vy) {
                D_801B0F6C.vy ^= D_801B0F74.vy;
                D_801B0F74.vy ^= D_801B0F6C.vy;
                D_801B0F6C.vy ^= D_801B0F74.vy;
            }
        }
        delta.vx = src[1].vx - src[0].vx;
        delta.vy = src[1].vy - src[0].vy;
        delta.vz = src[1].vz - src[0].vz;
        VectorNormal(&delta, &delta);
        dst[0].vx += (length * delta.vx) >> 12;
        dst[0].vy += (length * delta.vy) >> 12;
        dst[0].vz += (length * delta.vz) >> 12;
        dst[0].pad = dst[1].pad = 1;
        dst[1].vx += (length * -delta.vx) >> 12;
        dst[1].vy += (length * -delta.vy) >> 12;
        dst[1].vz += (length * -delta.vz) >> 12;
        edge += 2;
        src += 2;
        dst += 2;
    }
    D_801B0F6C.pad = start;
}

static s32 func_80197D30(D_801B0E14_Node *arg0) {
    SVECTOR pos; // holds the rotation first, then a position
    MATRIX mtx;
    MATRIX world;
    VECTOR vec; // holds the scale first, then a direction
    func_8019514C_arg0 *work;
    BattleSpritePrim *prim;
    void *next;
    s32 active;
    s32 start;
    s32 value; // used for both the vertex index and the speed, which the match needs
    s32 i;
    s32 j;

    pos.vx = 0;
    pos.vy = arg0->unk18;
    pos.vz = 0;
    RotMatrixYXZ(&pos, &mtx);
    mtx.t[0] = arg0->unk10.vx;
    mtx.t[1] = arg0->unk10.vy;
    mtx.t[2] = arg0->unk10.vz;
    vec.vx = vec.vz = arg0->unk1C;
    vec.vy = arg0->unk20;
    ScaleMatrix(&mtx, &vec);
    CompMatrix(&D_801B0E54, &mtx, &world);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    active = 0;
    if (arg0->unkC < 60) {
        work = func_800B3698(sizeof(func_8019514C_arg0));
        work->unk0.stream = D_8019E814;
        work->unk0.verts = (u32 *)D_801AFD20;
        *(s32 *)&work->unk0.r = 0; // r, g, b and the byte after them are cleared as one word
        work->unk0.flags = EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED | EFFECT_EMIT_UNK2000;
        work->unk5C = arg0->unk22 < FUNC_80194D84_COUNT ? arg0->unk22 : FUNC_80194D84_COUNT;
        work->unk60 = FUNC_80194D84_COUNT;
        if (arg0->unkC >= 18) {
            work->unk60 = FUNC_80194D84_COUNT - (arg0->unkC - 18) * 2;
            if (work->unk60 < 0) {
                work->unk60 = 0;
            }
            work->unk0.flags |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
            work->unk0.depth = ONE - work->unk60 * ONE / FUNC_80194D84_COUNT;
        }
        // storing the results of the next two draw calls through next, instead of directly in
        // D_800FA5F0, is needed for the match
        next = func_8019514C(work, D_800FA5E8->ot, 2, (POLY_FT4 *)D_800FA5F0);
        D_800FA5F0 = (s32)next;
        active++;
        func_800B36B8(sizeof(func_8019514C_arg0));
    }
    CompMatrix(&D_801B0E34, &mtx, &world);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_8019DC44;
    prim->flags = 0;
    if (arg0->unkC < 29) {
        ApplyMatrixSV(&world, &D_801B0F6C, &pos);
        pos.vx += world.t[0];
        pos.vy += world.t[1];
        pos.vz += world.t[2];
        prim->frame = arg0->unkC & 7;
        func_800C96E4(&pos, 2304, -144);
        next = func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
        D_800FA5F0 = (s32)next;
        active++;
    }
    prim->anim = &D_8019DECC;
    for (i = 0; i < D_801AFD24_COUNT; i++) {
        if (D_801AFD24[i].unk0 & arg0->unkE) {
            prim->frame = D_801AFD24[i].unk4;
            func_800C96E4(&D_801AFD24[i].unk8, D_801AFD24[i].unk6, -(D_801AFD24[i].unk6 >> 4));
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801AFD24[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801AFD24[i].unk0 = 0;
                } else {
                    D_801AFD24[i].unk8.vx += D_801AFD24[i].unk10;
                    D_801AFD24[i].unk8.vy += D_801AFD24[i].unk12;
                    D_801AFD24[i].unk8.vz += D_801AFD24[i].unk14;
                    active++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk22 += 2;
    if (arg0->unkC >= 0 && arg0->unkC < 31) {
        start = D_801B0F6C.pad;
        for (i = 0; i < 3; i++) {
            for (j = 0; j < D_801AFD24_COUNT; j++) {
                if (D_801AFD24[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801AFD24_COUNT) {
                break;
            }
            D_801AFD24[j].unk0 = arg0->unkE;
            D_801AFD24[j].unk4 = 0;
            D_801AFD24[j].unk6 = rand() % 768 + 1024;
            value = start + rand() % (D_801AFD20_COUNT - start);
            ApplyMatrixSV(&world, &D_801AFD20[value], &D_801AFD24[j].unk8);
            D_801AFD24[j].unk8.vx += world.t[0];
            D_801AFD24[j].unk8.vy += world.t[1];
            D_801AFD24[j].unk8.vz += world.t[2];
            vec.vx = rand() % 4096 - 2048;
            vec.vy = rand() % 4096 - 2048;
            vec.vz = rand() % 4096 - 2048;
            VectorNormal(&vec, &vec);
            value = rand() % 40 + 30;
            D_801AFD24[j].unk10 = value * vec.vx >> 12;
            D_801AFD24[j].unk12 = value * vec.vy >> 12;
            D_801AFD24[j].unk14 = value * vec.vz >> 12;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 60 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801983BC(D_801B0E14_Node *arg0) {
    D_801B0E14_Node *task;
    s32 value;
    s32 i;

    value = arg0->unkE < 36 ? arg0->unkE : 36;
    func_801979A8(value);
    if (arg0->unkC == 0) {
        value = rand() % ONE;
        for (i = 0; i < 4; i++) {
            task = func_800B2A84(&D_801B0E14, func_80197D30);
            task->unkC = 0;
            task->unkE = 1 << i;
            task->unk10.vx = task->unk10.vy = 0;
            task->unk10.vz = 0;
            task->unk18 = value + i * 1024;
            task->unk1A = 60;
            task->unk1C = 4096;
            task->unk20 = 6144;
            task->unk22 = 0;
        }
        D_801B0F6C.vy = -9999;
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkE += 2;
    arg0->unkC++;
    return (arg0->unkC > 59) * 2;
}

static s32 func_801984FC(D_801B0E14_Node *arg0) {
    SVECTOR rot;
    MATRIX mtx;
    VECTOR scale;
    func_80196BB4_arg0 *work;
    POLY_GT3 *next;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &mtx);
    mtx.t[0] = arg0->unk10.vx;
    mtx.t[1] = arg0->unk10.vy;
    mtx.t[2] = arg0->unk10.vz;
    scale.vx = scale.vz = arg0->unk1C;
    scale.vy = arg0->unk20;
    ScaleMatrix(&mtx, &scale);
    work = func_800B3698(sizeof(func_80196BB4_arg0));
    work->unk0 = D_801AC414;
    work->unk1C = 0x33;
    *(s32 *)&work->unk8 = 0; // unk8 to unkA and the byte after them are cleared as one word
    work->unk20 = arg0->unkC;
    work->unk28 = D_801AFD2C;
    CompMatrix(&D_801B0E54, &mtx, &work->unk7C);
    // storing the result through next, instead of directly in D_800FA5F0, is needed for the match
    if (arg0->unkC >= 18) {
        work->unk20 -= 18;
        next = func_80196868(work, D_800FA5E8->ot, 2, (POLY_FT3 *)D_800FA5F0);
        D_800FA5F0 = (s32)next;
    } else {
        next = func_80195B1C(work, D_800FA5E8->ot, 2, (POLY_FT3 *)D_800FA5F0);
        D_800FA5F0 = (s32)next;
    }
    func_800B36B8(sizeof(func_80196BB4_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC < 18 || work->unk24 != 0) {
        return 0;
    }
    return 2;
}

static void func_80198698(void) {
    D_801B0E14_Node *task;
    func_80196BB4_arg0 *work;

    task = func_800B2A84(&D_801B0E14, func_801984FC);
    task->unkC = 0;
    task->unk10.vx = task->unk10.vy = task->unk10.vz = 0;
    task->unk1C = 5120;
    task->unk20 = 8704;
    work = func_800B3698(sizeof(func_80196BB4_arg0));
    work->unk0 = D_801AC414;
    work->unk28 = D_801AFD2C;
    func_80195694(work);
    func_800B36B8(sizeof(func_80196BB4_arg0));
}

static s32 func_80198714(D_801B0E14_Node *arg0) {
    SVECTOR rot;
    MATRIX mtx;
    VECTOR scale;
    POLY_FT3 *next;
    s32 active;

    rot.vx = 0;
    rot.vy = 64;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &mtx);
    mtx.t[0] = arg0->unk10.vx;
    mtx.t[1] = arg0->unk10.vy;
    mtx.t[2] = arg0->unk10.vz;
    if (arg0->unkC >= 52 && arg0->unkC < 62) {
        mtx.t[2] += 70;
    }
    scale.vx = scale.vz = arg0->unk1C;
    scale.vy = arg0->unk20;
    ScaleMatrix(&mtx, &scale);
    active = 0;
    if (arg0->unkC < 64) {
        CompMatrix(&D_801B0E54, &mtx, &mtx);
        SetRotMatrix(&mtx);
        SetTransMatrix(&mtx);
    }
    // storing the result through next, instead of directly in D_800FA5F0, is needed for the match
    if (arg0->unkC < 5) {
        func_80193BD0_arg0 *work = func_800B3698(sizeof(func_80193BD0_arg0));

        work->unk1C = D_801A8C8C;
        work->unk24 = 0;
        // setting vy before vx is needed for the match
        work->unk58[0].unk0.vy = arg0->unkC * 532 - 2660;
        work->unk58[0].unk0.vx = 0;
        work->unk58[0].unk0.vz = 0;
        work->unkB8.vx = 0;
        work->unkB8.vy = -ONE;
        work->unkB8.vz = 0;
        func_80192094(&work->unk58[0].unk0, &work->unkB8);
        next = func_80192EAC(work, D_800FA5E8->ot, 2, (POLY_FT3 *)D_800FA5F0);
        D_800FA5F0 = (s32)next;
        func_800B36B8(sizeof(func_80193BD0_arg0));
    } else if (arg0->unkC < 64) {
        BattleEffectPrim *prim = func_800B3698(sizeof(BattleEffectPrim));

        prim->dispatch = D_801A8C8C;
        // Written through a cast: the match needs it, or gcc loads D_800FA5F0 too early.
        *(s32 *)&prim->unk08 = 0;
        prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
        D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
        func_800B36B8(sizeof(BattleEffectPrim));
    } else {
        func_80196BB4_arg0 *work = func_800B3698(sizeof(func_80196BB4_arg0));

        if (arg0->unkC == 64) {
            work->unk0 = D_801A8C8C;
            work->unk28 = D_801AFD2C;
            func_80196BB4(work);
        }
        work->unk0 = D_801A8C8C;
        work->unk1C = EFFECT_EMIT_SEMITRANS | EFFECT_EMIT_G_SEMITRANS | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
        *(s32 *)&work->unk8 = 0; // unk8 to unkA and the byte after them are cleared as one word
        work->unk10 = 3;
        work->unk14 = 51;
        work->unk18 = 6;
        work->unk20 = arg0->unkC + 14;
        work->unk28 = D_801AFD2C;
        CompMatrix(&D_801B0E54, &mtx, &work->unk7C);
        next = func_801972CC(work, D_800FA5E8->ot, 2, (POLY_FT3 *)D_800FA5F0);
        D_800FA5F0 = (s32)next;
        active = work->unk24;
        func_800B36B8(sizeof(func_80196BB4_arg0));
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 5) {
        arg0->unk10.vy -= arg0->unk22;
    } else {
        arg0->unk10.vy = 0;
    }
    arg0->unkC++;
    if (arg0->unkC < 89 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_80198A28(D_801B0E14_Node *arg0) {
    SVECTOR rot;
    MATRIX mtx;
    VECTOR scale;
    func_80191940_arg0 *work;
    func_80191940_prim *next;

    rot.vx = 0;
    rot.vy = 64;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &mtx);
    mtx.t[0] = arg0->unk10.vx;
    mtx.t[1] = arg0->unk10.vy;
    mtx.t[2] = arg0->unk10.vz;
    scale.vx = scale.vz = arg0->unk1C;
    scale.vy = arg0->unk20;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_801B0E54, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    work = func_800B3698(sizeof(func_80191940_arg0));
    work->unk0 = D_801AA850;
    work->unk20 = EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    *(s32 *)&work->unk8 = 0; // unk8 to unkA and the byte after them are cleared as one word
    work->unk18.x = 0;
    work->unk18.y = 0;
    work->unk18.w = 64;
    work->unk18.h = 128;
    work->unk10 = 0;
    work->unk14 = arg0->unkC * 8;
    if (arg0->unkC < 4) {
        work->unkC = ONE - arg0->unkC * 1024;
        work->unk20 |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
    } else if (arg0->unkC >= 8) {
        work->unkC = (arg0->unkC - 8) * 1024;
        work->unk20 |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
    }
    // storing the result through next, instead of directly in D_800FA5F0, is needed for the match
    next = func_80191940(work, D_800FA5E8->ot, 3, (func_80191940_prim *)D_800FA5F0);
    D_800FA5F0 = (s32)next;
    func_800B36B8(sizeof(func_80191940_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC > 12) * 2;
}

static s32 func_80198BE4(D_801B0E14_Node *arg0) {
    D_801B0E14_Node *task;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        task = func_800B2A84(&D_801B0E14, func_80198714);
        task->unkC = 0;
        task->unk10.vx = 0;
        task->unk10.vy = 1828;
        task->unk10.vz = 40;
        task->unk1C = 2304;
        task->unk20 = 2816;
        task->unk22 = task->unk10.vy / 5;
    }
    if (arg0->unkC == 14 || arg0->unkC == 31) {
        task = func_800B2A84(&D_801B0E14, func_80198A28);
        task->unkC = 0;
        task->unk10.vx = task->unk10.vy = 0;
        task->unk10.vz = 40;
        task->unk1C = 2304;
        task->unk20 = 2816;
    }
    arg0->unkC++;
    return (arg0->unkC > 88) * 2;
}

static s32 func_80198D08(D_801B0E14_Node *arg0) {
    BattleSpritePrim *prim;
    s32 active;
    s32 angle;
    s32 speed;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_8019DD20;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    for (i = 0; i < D_801AFD28_COUNT; i++) {
        if (D_801AFD28[i].unk0 & D_801AFD28_UNK0_FLAG_100) {
            prim->frame = D_801AFD28[i].unk4;
            func_800C96E4(&D_801AFD28[i].unk8, D_801AFD28[i].unk6, -(D_801AFD28[i].unk6 >> 4));
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801AFD28[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801AFD28[i].unk0 = 0;
                } else {
                    D_801AFD28[i].unk8.vx += D_801AFD28[i].unk10.vx;
                    D_801AFD28[i].unk8.vz += D_801AFD28[i].unk10.vz;
                    D_801AFD28[i].unk10.vx -= D_801AFD28[i].unk10.vx >> 2;
                    D_801AFD28[i].unk10.vz -= D_801AFD28[i].unk10.vz >> 2;
                    active++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 9) {
        for (i = 0; i < 12; i++) {
            // the original searches with the count of D_801AFD24, not the smaller D_801AFD28_COUNT
            for (j = 0; j < D_801AFD24_COUNT; j++) {
                if (D_801AFD28[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801AFD24_COUNT) {
                break;
            }
            D_801AFD28[j].unk0 = D_801AFD28_UNK0_FLAG_100;
            D_801AFD28[j].unk4 = 0;
            D_801AFD28[j].unk6 = rand() % 1536 + 2048;
            D_801AFD28[j].unk8.vx = rand() % 400 - 200;
            D_801AFD28[j].unk8.vy = -(rand() % 100);
            D_801AFD28[j].unk8.vz = rand() % 400 - 200;
            // the original transforms the D_801AFD24 record with the same index, not the new one
            ApplyMatrixSV(&D_801B0E34, &D_801AFD24[j].unk8, &D_801AFD24[j].unk8);
            D_801AFD28[j].unk8.vx += D_801B0E34.t[0];
            D_801AFD28[j].unk8.vy += D_801B0E34.t[1];
            D_801AFD28[j].unk8.vz += D_801B0E34.t[2];
            angle = rand() % 4096;
            speed = rand() % 350 + 270;
            D_801AFD28[j].unk10.vx = speed * rcos(angle) >> 12;
            D_801AFD28[j].unk10.vz = speed * rsin(angle) >> 12;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_80199184(D_801B0E14_Node *arg0) {
    BattleSpritePrim *prim;
    s32 active;
    s32 angle;
    s32 length; // used for both the position and the speed, which the match needs
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_8019DD20;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    for (i = 0; i < D_801AFD24_COUNT; i++) {
        if (D_801AFD24[i].unk0 & D_801AFD24_UNK0_FLAG_200) {
            prim->frame = D_801AFD24[i].unk4;
            func_800C96E4(&D_801AFD24[i].unk8, D_801AFD24[i].unk6, -(D_801AFD24[i].unk6 >> 4));
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801AFD24[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801AFD24[i].unk0 = 0;
                } else {
                    D_801AFD24[i].unk6 += D_801AFD24[i].unk6 >> 6;
                    D_801AFD24[i].unk8.vx += D_801AFD24[i].unk10;
                    D_801AFD24[i].unk8.vz += D_801AFD24[i].unk14;
                    D_801AFD24[i].unk10 -= D_801AFD24[i].unk10 >> 3;
                    D_801AFD24[i].unk14 -= D_801AFD24[i].unk14 >> 3;
                    active++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 31) {
        for (i = 0; i < 6; i++) {
            for (j = 0; j < D_801AFD24_COUNT; j++) {
                if (D_801AFD24[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801AFD24_COUNT) {
                break;
            }
            D_801AFD24[j].unk0 = D_801AFD24_UNK0_FLAG_200;
            D_801AFD24[j].unk4 = 0;
            D_801AFD24[j].unk6 = rand() % 1152 + 896;
            angle = rand() % 4096;
            length = rand() % 450 + 400;
            D_801AFD24[j].unk8.vx = length * rcos(angle) >> 12;
            D_801AFD24[j].unk8.vy = -(rand() % 200);
            D_801AFD24[j].unk8.vz = length * rsin(angle) >> 12;
            ApplyMatrixSV(&D_801B0E34, &D_801AFD24[j].unk8, &D_801AFD24[j].unk8);
            D_801AFD24[j].unk8.vx += D_801B0E34.t[0];
            D_801AFD24[j].unk8.vy += D_801B0E34.t[1];
            D_801AFD24[j].unk8.vz += D_801B0E34.t[2];
            length = rand() % 70 + 30;
            D_801AFD24[j].unk10 = length * rcos(angle) >> 12;
            D_801AFD24[j].unk14 = length * rsin(angle) >> 12;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801995FC(D_801B0E14_Node *arg0) {
    SVECTOR rot;
    MATRIX mtx;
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
        RotMatrixYXZ(&rot, &mtx);
        mtx.t[0] = arg0->unk10.vx;
        mtx.t[1] = arg0->unk10.vy;
        mtx.t[2] = arg0->unk10.vz;
        scale.vx = scale.vz = arg0->unk1C;
        scale.vy = arg0->unk20;
        ScaleMatrix(&mtx, &scale);
        CompMatrix(&D_801B0E54, &mtx, &mtx);
        SetRotMatrix(&mtx);
        SetTransMatrix(&mtx);
        prim = func_800B3698(sizeof(BattleEffectPrim));
        prim->dispatch = D_801AE5DC;
        prim->unk08.word = 0;
        prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
        if (arg0->unkC >= 8) {
            prim->depth = (arg0->unkC - 8) * 682;
            prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        }
        D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
        func_800B36B8(sizeof(BattleEffectPrim));
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unk18 += arg0->unk1A;
        arg0->unk1A -= arg0->unk1A >> 3;
        arg0->unk1C += arg0->unk1E;
        arg0->unk1E -= arg0->unk1E / arg0->unk22;
        arg0->unkC++;
        return (arg0->unkC > 13) * 2;
    }
    return 0;
}

static void func_80199824(void) {
    D_801B0E14_Node *task;
    s32 i;

    for (i = 0; i < D_801AFD38_COUNT; i++) {
        task = func_800B2A84(&D_801B0E14, func_801995FC);
        task->unkC = 0;
        task->unkE = i * 2 + rand() % 4;
        task->unk10.vx = task->unk10.vz = 0;
        task->unk10.vy = -(D_801AFD38[i].unkC + rand() % D_801AFD38[i].unkE);
        task->unk18 = rand() % 4096;
        task->unk1A = rand() % 120 + 90;
        task->unk1C = task->unk1E = (D_801AFD38[i].unk0 + rand() % D_801AFD38[i].unk2) / D_801AFD38[i].unk8;
        task->unk20 = D_801AFD38[i].unk4 + rand() % D_801AFD38[i].unk6;
        task->unk22 = D_801AFD38[i].unkA;
    }
}

static s32 func_80199A34(D_801B0E14_Node *arg0) {
    BattleSpritePrim *prim;
    s32 active;
    s32 jointCount;
    s32 joint;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_8019DB00;
    prim->flags = 0;
    prim->scale.vz = ONE;
    for (i = 0; i < D_801AFD24_COUNT; i++) {
        if (D_801AFD24[i].unk0 & D_801AFD24_UNK0_FLAG_1) {
            prim->frame = D_801AFD24[i].unk4;
            func_800C96E4(&D_801AFD24[i].unk8, D_801AFD24[i].unk6, -(D_801AFD24[i].unk6 >> 4));
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801AFD24[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801AFD24[i].unk0 = 0;
                } else {
                    D_801AFD24[i].unk6 -= D_801AFD24[i].unk6 >> 5;
                    active++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 42) {
        jointCount = D_801B0E74.unk060.mesh->skeleton->count;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < D_801AFD24_COUNT; j++) {
                if (D_801AFD24[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801AFD24_COUNT) {
                break;
            }
            D_801AFD24[j].unk0 = D_801AFD24_UNK0_FLAG_1;
            D_801AFD24[j].unk4 = 0;
            D_801AFD24[j].unk6 = rand() % 1536 + 384;
            joint = rand() % jointCount;
            func_800B3960(&D_801B0E74, joint, rand() % 4096, &D_801AFD24[j].unk8);
            ApplyMatrixSV(&D_801B0E34, &D_801AFD24[j].unk8, &D_801AFD24[j].unk8);
            D_801AFD24[j].unk8.vx += D_801B0E34.t[0] + (rand() % 1900 - 950);
            D_801AFD24[j].unk8.vy += D_801B0E34.t[1] + (rand() % 1900 - 950);
            D_801AFD24[j].unk8.vz += D_801B0E34.t[2] + (rand() % 1900 - 950);
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_80199E58(D_801B0E14_Node *arg0) {
    SVECTOR pos0;
    SVECTOR pos1;
    BattleEffectPrim *prim;

    if (arg0->unkC < 47) {
        func_800B3960(&D_801B0E74, 26, FUNC_800B3960_ARG2_UNK800 | FUNC_800B3960_ARG2_UNK1000, &pos0);
        func_800B3960(&D_801B0E74, 32, FUNC_800B3960_ARG2_UNK800 | FUNC_800B3960_ARG2_UNK1000, &pos1);
        D_801B0F4C.vx = (pos0.vx + pos1.vx) / 2;
        D_801B0F4C.vy = (pos0.vy + pos1.vy) / 2;
        D_801B0F4C.vz = (pos0.vz + pos1.vz) / 2;
        ApplyMatrixSV(&D_801B0E34, &D_801B0F4C, &D_801B0F54);
        D_801B0F54.vx += D_801B0E34.t[0];
        D_801B0F54.vy += D_801B0E34.t[1];
        D_801B0F54.vz += D_801B0E34.t[2];
    }
    func_800C96E4(&D_801B0F54, arg0->unk1C, -(arg0->unk1C >> 3));
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801AECC4;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 50) {
        prim->depth = (arg0->unkC - 50) * 682;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 36) {
        arg0->unk1C += arg0->unk1E;
    }
    if (arg0->unkC >= 46) {
        arg0->unk1C += arg0->unk22;
        arg0->unk22 -= arg0->unk22 / 8;
    }
    arg0->unkC++;
    return (arg0->unkC > 55) * 2;
}

static void func_8019A0C8(void) {
    D_801B0E14_Node *task;

    task = func_800B2A84(&D_801B0E14, func_80199E58);
    task->unkC = 0;
    task->unk1C = task->unk1E = 35;
    task->unk22 = 1228;
}

static s32 func_8019A108(D_801B0E14_Node *arg0) {
    BattleEffectPrim *prim;
    func_8019A54C_work *work;
    s32 active;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleEffectPrim));
    work = func_800B3698(sizeof(func_8019A54C_work));
    active = 0;
    prim->dispatch = D_801AD6DC;
    prim->unk08.word = 0;
    work->unk8.t[0] = D_801B0F54.vx;
    work->unk8.t[1] = D_801B0F54.vy;
    work->unk8.t[2] = D_801B0F54.vz;
    ApplyMatrixLV(&D_800F02C8, (VECTOR *)work->unk8.t, (VECTOR *)work->unk8.t);
    work->unk8.t[0] += D_800F02C8.t[0];
    work->unk8.t[1] += D_800F02C8.t[1];
    work->unk8.t[2] += D_800F02C8.t[2];
    work->unk0.vx = work->unk0.vy = 0;
    SetTransMatrix(&work->unk8);
    work->unk28.vy = 1280;
    work->unk28.vz = 0;
    for (i = 0; i < D_801AFD24_COUNT; i++) {
        if (D_801AFD24[i].unk0 & D_801AFD24_UNK0_FLAG_2) {
            work->unk0.vz = D_801AFD24[i].unk14;
            work->unk28.vx = D_801AFD24[i].unk6;
            RotMatrix(&work->unk0, &work->unk8);
            ScaleMatrix(&work->unk8, &work->unk28);
            SetRotMatrix(&work->unk8);
            prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
            if (D_801AFD24[i].unk4 < 6) {
                prim->depth = ONE - D_801AFD24[i].unk4 * 682;
                prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
            } else {
                prim->depth = (D_801AFD24[i].unk4 - 6) * 682;
                prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
            }
            D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801AFD24[i].unk4++;
                if (D_801AFD24[i].unk4 < 12) {
                    D_801AFD24[i].unk14 += D_801AFD24[i].unk16;
                    active++;
                } else {
                    D_801AFD24[i].unk0 = 0;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_8019A54C_work));
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 24) {
        for (i = 0; i < 1; i++) {
            for (j = 0; j < D_801AFD24_COUNT; j++) {
                if (D_801AFD24[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801AFD24_COUNT) {
                break;
            }
            D_801AFD24[j].unk0 = D_801AFD24_UNK0_FLAG_2;
            D_801AFD24[j].unk4 = 0;
            D_801AFD24[j].unk6 = rand() % 304 + 320;
            D_801AFD24[j].unk14 = rand() % 4096;
            D_801AFD24[j].unk16 = rand() % 55 + 20;
            if (D_801AFD24[j].unk14 & 1) {
                D_801AFD24[j].unk16 = -D_801AFD24[j].unk16;
            }
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 12 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_8019A54C(D_801B0E14_Node *arg0) {
    BattleEffectPrim *prim;
    func_8019A54C_work *work;
    s32 active;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleEffectPrim));
    work = func_800B3698(sizeof(func_8019A54C_work));
    active = 0;
    prim->dispatch = D_801ADBF4;
    prim->unk08.word = 0;
    work->unk0.vx = 0;
    for (i = 0; i < D_801AFD24_COUNT; i++) {
        if (D_801AFD24[i].unk0 & D_801AFD24_UNK0_FLAG_4) {
            work->unk0.vy = D_801AFD24[i].unk12;
            work->unk0.vz = D_801AFD24[i].unk14;
            work->unk28.vx = work->unk28.vy = work->unk28.vz = D_801AFD24[i].unk6;
            RotMatrixYXZ(&work->unk0, &work->unk8);
            ScaleMatrix(&work->unk8, &work->unk28);
            work->unk8.t[0] = D_801B0F4C.vx;
            work->unk8.t[1] = D_801B0F4C.vy;
            work->unk8.t[2] = D_801B0F4C.vz;
            CompMatrix(&D_801B0E54, &work->unk8, &work->unk8);
            SetRotMatrix(&work->unk8);
            SetTransMatrix(&work->unk8);
            prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
            if (D_801AFD24[i].unk4 < 6) {
                prim->depth = ONE - D_801AFD24[i].unk4 * 682;
                prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
            }
            D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801AFD24[i].unk4++;
                if (D_801AFD24[i].unk4 < 10) {
                    D_801AFD24[i].unk6 -= D_801AFD24[i].unk16;
                    D_801AFD24[i].unk16 -= D_801AFD24[i].unk16 / 6;
                    active++;
                } else {
                    D_801AFD24[i].unk0 = 0;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_8019A54C_work));
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 17 && arg0->unkC % 4 == 1) {
        for (i = 0; i < 1; i++) {
            for (j = 0; j < D_801AFD24_COUNT; j++) {
                if (D_801AFD24[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801AFD24_COUNT) {
                break;
            }
            D_801AFD24[j].unk0 = D_801AFD24_UNK0_FLAG_4;
            D_801AFD24[j].unk4 = 0;
            D_801AFD24[j].unk6 = rand() % 2560 + 6144;
            D_801AFD24[j].unk12 = rand() % 4096;
            D_801AFD24[j].unk14 = rand() % 2048;
            D_801AFD24[j].unk16 = D_801AFD24[j].unk6 / 5;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 10 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_8019A970(D_801B0E14_Node *arg0) {
    BattleSpritePrim *prim;
    func_8019A970_work *work;
    s32 active;
    s32 i;
    s32 j; // also holds the distances in the first loop, which the match needs
    s32 angle;
    s32 radius;
    u32 *ot; // read into a local first, which the match needs

    prim = func_800B3698(sizeof(BattleSpritePrim));
    work = func_800B3698(sizeof(func_8019A970_work));
    active = 0;
    prim->anim = &D_8019E060;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    work->unk0.vx = 0;
    work->unk0.vy = -128;
    work->unk0.vz = 512;
    RotMatrixYXZ(&work->unk0, &work->unk10);
    work->unk10.t[0] = D_801B0F4C.vx;
    work->unk10.t[1] = D_801B0F4C.vy;
    work->unk10.t[2] = D_801B0F4C.vz;
    CompMatrix(&D_801B0E54, &work->unk10, &work->unk10);
    gte_SetRotMatrix(&D_801AFCFC);
    gte_SetLightMatrix(&work->unk10);
    gte_func_801ABBD8_ldbk(&work->unk10);
    for (i = 0; i < D_801AFD24_COUNT; i++) {
        if (D_801AFD24[i].unk0 & D_801AFD24_UNK0_FLAG_8) {
            angle = D_801AFD24[i].unk8.vz;
            j = D_801AFD24[i].unk8.vx;
            work->unk8.vx = j * rcos(angle) >> 12;
            work->unk8.vy = D_801AFD24[i].unk8.vy;
            work->unk8.vz = j * rsin(angle) >> 12;
            gte_ldv0(&work->unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_8019A970(D_801AFD24[i].unk6);
            prim->frame = D_801AFD24[i].unk4;
            gte_stlvnl(D_801AFCFC.t);
            VectorNormal((VECTOR *)D_801AFCFC.t, &work->unk30);
            j = -(D_801AFD24[i].unk6 >> 3);
            D_801AFCFC.t[0] += work->unk30.vx * j >> 12;
            D_801AFCFC.t[1] += work->unk30.vy * j >> 12;
            D_801AFCFC.t[2] += work->unk30.vz * j >> 12;
            gte_SetTransMatrix(&D_801AFCFC);
            ot = D_800FA5E8->ot;
            D_800FA5F0 = (s32)func_800C9E10(prim, ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801AFD24[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801AFD24[i].unk0 = 0;
                } else {
                    if (D_801AFD24[i].unk4 < 9) {
                        D_801AFD24[i].unk8.vx -= D_801AFD24[i].unk10;
                    }
                    active++;
                    D_801AFD24[i].unk8.vz += D_801AFD24[i].unk14;
                    D_801AFD24[i].unk14 += D_801AFD24[i].unk14 >> 3;
                    D_801AFD24[i].unk8.vy -= D_801AFD24[i].unk12;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_8019A970_work));
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 17) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < D_801AFD24_COUNT; j++) {
                if (D_801AFD24[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801AFD24_COUNT) {
                break;
            }
            D_801AFD24[j].unk0 = D_801AFD24_UNK0_FLAG_8;
            D_801AFD24[j].unk4 = 0;
            D_801AFD24[j].unk6 = rand() % 384 + 512;
            angle = rand() % 4096;
            radius = rand() % 600 + 700;
            D_801AFD24[j].unk8.vz = angle;
            D_801AFD24[j].unk8.vx = radius;
            D_801AFD24[j].unk8.vy = rand() % 800 - 400;
            D_801AFD24[j].unk10 = (radius - 600) / 8;
            D_801AFD24[j].unk14 = rand() % 90 + 40;
            D_801AFD24[j].unk12 = D_801AFD24[j].unk8.vy / (rand() % 10 + 14);
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

s32 func_8019AFD4(D_801B0E14_Node *arg0) {
    SVECTOR rot;
    MATRIX mtx;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &mtx);
    mtx.t[0] = arg0->unk10.vx;
    mtx.t[1] = arg0->unk10.vy;
    mtx.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = arg0->unk1C;
    scale.vz = arg0->unk20;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_801B0E54, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_8019EDEC;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 22) {
        prim->depth = (arg0->unkC - 22) * 409;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1C += arg0->unk1E;
    if (arg0->unk1C >= 28672) {
        arg0->unk1C = 28672;
    }
    arg0->unk20 += arg0->unk22;
    if (arg0->unk20 >= 28672) {
        arg0->unk20 = 28672;
    }
    arg0->unkC++;
    return (arg0->unkC > 31) * 2;
}

s32 func_8019B1AC(D_801B0E14_Node *arg0) {
    SVECTOR rot;
    MATRIX mtx;
    VECTOR scale;
    BattleEffectPrim *prim;

    if (arg0->unkE > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unkE--;
    } else {
        if (arg0->unkC == 0) {
            arg0->unk1C = arg0->unk1E = (D_801AFD88->unk1C + rand() % 2048) / 5;
        }
        rot.vx = 1024;
        rot.vy = arg0->unk18;
        rot.vz = 0;
        RotMatrix(&rot, &mtx);
        mtx.t[0] = arg0->unk10.vx;
        mtx.t[1] = arg0->unk10.vy;
        mtx.t[2] = arg0->unk10.vz;
        scale.vx = scale.vz = arg0->unk1C;
        scale.vy = arg0->unk20;
        ScaleMatrix(&mtx, &scale);
        CompMatrix(&D_801B0E54, &mtx, &mtx);
        SetRotMatrix(&mtx);
        SetTransMatrix(&mtx);
        prim = func_800B3698(sizeof(BattleEffectPrim));
        prim->dispatch = D_801AE5DC;
        prim->unk08.word = 0;
        prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
        if (arg0->unkC >= 12) {
            prim->depth = (arg0->unkC - 12) * 682;
            prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        }
        D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
        func_800B36B8(sizeof(BattleEffectPrim));
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unk18 += arg0->unk1A;
        arg0->unk1A -= arg0->unk1A >> 3;
        arg0->unk1C += arg0->unk1E;
        arg0->unk1E -= arg0->unk1E / 3;
        arg0->unkC++;
        return (arg0->unkC > 17) * 2;
    }
    return 0;
}

static s32 func_8019B42C(D_801B0E14_Node *arg0) {
    BattleSpritePrim *prim;
    func_8019A54C_work *work;
    s32 active;
    s32 i;
    s32 j; // also holds the distance to move a sprite along its view direction, which the match needs
    s32 speed;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    work = func_800B3698(sizeof(func_8019A54C_work));
    active = 0;
    prim->anim = &D_8019E060;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET | BATTLE_SPRITE_FLAG_NO_ROLL;
    work->unk0.vx = 0;
    work->unk0.vy = 0;
    work->unk0.vz = arg0->unk18;
    RotMatrixYXZ(&work->unk0, &work->unk8);
    work->unk8.t[0] = arg0->unk10.vx;
    work->unk8.t[1] = arg0->unk10.vy;
    work->unk8.t[2] = arg0->unk10.vz;
    CompMatrix(&D_801B0E54, &work->unk8, &work->unk8);
    gte_SetRotMatrix(&D_801AFCFC);
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    for (i = 0; i < D_801AFD24_COUNT; i++) {
        if (D_801AFD24[i].unk0 & D_801AFD24_UNK0_FLAG_1) {
            gte_ldv0(&D_801AFD24[i].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_8019A970(D_801AFD24[i].unk6);
            j = D_801AFD24[i].unk4;
            if (j >= 8) {
                prim->frame = j;
            } else {
                prim->frame = 8;
            }
            gte_stlvnl(D_801AFCFC.t);
            VectorNormal((VECTOR *)D_801AFCFC.t, &work->unk28);
            j = -(D_801AFD24[i].unk6 >> 3);
            D_801AFCFC.t[0] += work->unk28.vx * j >> 12;
            D_801AFCFC.t[1] += work->unk28.vy * j >> 12;
            D_801AFCFC.t[2] += work->unk28.vz * j >> 12;
            gte_SetTransMatrix(&D_801AFCFC);
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801AFD24[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801AFD24[i].unk0 = 0;
                } else {
                    active++;
                    D_801AFD24[i].unk8.vx += D_801AFD24[i].unk10;
                    D_801AFD24[i].unk8.vy += D_801AFD24[i].unk12;
                    D_801AFD24[i].unk8.vz += D_801AFD24[i].unk14;
                    D_801AFD24[i].unk10 -= D_801AFD24[i].unk10 >> 4;
                    D_801AFD24[i].unk12 -= D_801AFD24[i].unk12 >> 4;
                    D_801AFD24[i].unk14 -= D_801AFD24[i].unk14 >> 4;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_8019A54C_work));
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 -= arg0->unk1A;
    arg0->unk1A -= arg0->unk1A >> 4;
    work = func_800B3698(sizeof(func_8019A54C_work));
    if (arg0->unkC >= 0 && arg0->unkC < 23) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < D_801AFD24_COUNT; j++) {
                if (D_801AFD24[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801AFD24_COUNT) {
                break;
            }
            D_801AFD24[j].unk0 = D_801AFD24_UNK0_FLAG_1;
            D_801AFD24[j].unk4 = 0;
            D_801AFD24[j].unk6 = rand() % 864 + 384;
            D_801AFD24[j].unk8.vx = rand() % 160 - 80;
            D_801AFD24[j].unk8.vy = rand() % 160 - 80;
            D_801AFD24[j].unk8.vz = -(rand() % 80);
            work->unk28.vx = rand() % 2048 - 1024;
            work->unk28.vy = rand() % 2048 - 1024;
            work->unk28.vz = -(rand() % 2560 + 1536);
            VectorNormal(&work->unk28, &work->unk28);
            speed = rand() % 400 + 230;
            D_801AFD24[j].unk10 = speed * work->unk28.vx >> 12;
            D_801AFD24[j].unk12 = speed * work->unk28.vy >> 12;
            D_801AFD24[j].unk14 = speed * work->unk28.vz >> 12;
        }
    }
    func_800B36B8(sizeof(func_8019A54C_work));
    arg0->unkC++;
    if (arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

s32 func_8019BAD0(D_801B0E14_Node *arg0) {
    D_801B0E14_Node *task;
    s32 i;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        arg0->unk10.vx = D_801B0F4C.vx;
        arg0->unk10.vy = D_801B0F4C.vy - 150;
        arg0->unk10.vz = D_801B0F4C.vz;
        arg0->unk1C = 4096;
        arg0->unk1E = 341;
        arg0->unk20 = 0;
        arg0->unk22 = 2048;
        task = func_800B2A84(&D_801B0E14, func_8019AFD4);
        task->unkC = 0;
        task->unk10 = arg0->unk10;
        task->unk18 = rand() % 4096;
        task->unk1A = -(rand() % 30 + 80);
        task->unk1C = arg0->unk1C;
        task->unk1E = arg0->unk1E;
        task->unk20 = arg0->unk20;
        task->unk22 = arg0->unk22;
        D_801AFD88 = task;
        task = func_800B2A84(&D_801B0E14, func_8019B42C);
        task->unkC = 0;
        task->unk10 = arg0->unk10;
        task->unk18 = rand() % 4096;
        task->unk1A = rand() % 50 + 60;
    }
    if (arg0->unkC == 1) {
        for (i = 0; i < D_801AFD78_COUNT; i++) {
            task = func_800B2A84(&D_801B0E14, func_8019B1AC);
            task->unkC = 0;
            task->unkE = D_801AFD78[i].unk0;
            task->unk10.vx = arg0->unk10.vx;
            task->unk10.vy = arg0->unk10.vy;
            task->unk10.vz = arg0->unk10.vz + D_801AFD78[i].unk2;
            task->unk18 = rand() % 4096;
            task->unk1A = rand() % 190 + 120;
            task->unk20 = rand() % 4608 + 7680;
        }
    }
    arg0->unkC++;
    return (arg0->unkC > 31) * 2;
}

static s32 func_8019BE18(D_801B0E14_Node *arg0) {
    SVECTOR rot;
    MATRIX mtx;
    VECTOR scale;
    func_80191940_arg0 *work;
    func_80191940_prim *next;

    rot.vx = 0;
    rot.vy = 2048;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &mtx);
    mtx.t[0] = arg0->unk10.vx;
    mtx.t[1] = arg0->unk10.vy;
    mtx.t[2] = arg0->unk10.vz;
    scale.vx = scale.vz = arg0->unk1C;
    scale.vy = arg0->unk20;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_801B0E54, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    work = func_800B3698(sizeof(func_80191940_arg0));
    work->unk0 = D_801A775C;
    work->unk20 = EFFECT_EMIT_SEMITRANS | EFFECT_EMIT_G_SEMITRANS | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    *(s32 *)&work->unk8 = 0; // unk8 to unkA and the byte after them are cleared as one word
    work->unk18.x = 64;
    work->unk18.y = 0;
    work->unk18.w = 64;
    work->unk18.h = 128;
    work->unk10 = 0;
    work->unk14 = arg0->unkC * 16;
    if (arg0->unkC >= 22) {
        work->unkC = (arg0->unkC - 22) * 512;
        work->unk20 |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
    }
    // storing the result through next, instead of directly in D_800FA5F0, is needed for the match
    next = func_80191940(work, D_800FA5E8->ot, 2, (func_80191940_prim *)D_800FA5F0);
    D_800FA5F0 = (s32)next;
    func_800B36B8(sizeof(func_80191940_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 6) {
        arg0->unk1C += arg0->unk1E;
        arg0->unk1E -= arg0->unk1E / 3;
        arg0->unk20 += arg0->unk22;
        arg0->unk22 -= arg0->unk22 / 3;
    }
    arg0->unkC++;
    return (arg0->unkC > 29) * 2;
}

static void func_8019C024(void) {
    D_801B0E14_Node *task;

    task = func_800B2A84(&D_801B0E14, func_8019BE18);
    task->unkC = 0;
    task->unk10.vx = 0;
    task->unk10.vy = 0;
    task->unk10.vz = -2500;
    task->unk1C = task->unk1E = 2730;
    task->unk20 = task->unk22 = 1877;
}

static s32 func_8019C078(D_801B0E14_Node *arg0) {
    BattleSpritePrim *prim;
    func_8019A54C_work *work;
    s32 active;
    s32 i;
    s32 j; // also holds the distance to move a sprite along its view direction, which the match needs
    s32 speed;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    work = func_800B3698(sizeof(func_8019A54C_work));
    active = 0;
    prim->anim = &D_8019DD20;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    work->unk0.vx = 0;
    work->unk0.vy = 0;
    work->unk0.vz = 0;
    RotMatrixYXZ(&work->unk0, &work->unk8);
    work->unk8.t[0] = arg0->unk10.vx;
    work->unk8.t[1] = arg0->unk10.vy;
    work->unk8.t[2] = arg0->unk10.vz;
    CompMatrix(&D_801B0E54, &work->unk8, &work->unk8);
    gte_SetRotMatrix(&D_801AFCFC);
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    for (i = 0; i < D_801AFD24_COUNT; i++) {
        if (D_801AFD24[i].unk0 & D_801AFD24_UNK0_FLAG_2) {
            gte_ldv0(&D_801AFD24[i].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_8019A970(D_801AFD24[i].unk6);
            prim->frame = D_801AFD24[i].unk4;
            gte_stlvnl(D_801AFCFC.t);
            VectorNormal((VECTOR *)D_801AFCFC.t, &work->unk28);
            j = -(D_801AFD24[i].unk6 >> 3);
            D_801AFCFC.t[0] += work->unk28.vx * j >> 12;
            D_801AFCFC.t[1] += work->unk28.vy * j >> 12;
            D_801AFCFC.t[2] += work->unk28.vz * j >> 12;
            gte_SetTransMatrix(&D_801AFCFC);
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801AFD24[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801AFD24[i].unk0 = 0;
                } else {
                    active++;
                    D_801AFD24[i].unk8.vx += D_801AFD24[i].unk10;
                    D_801AFD24[i].unk8.vy += D_801AFD24[i].unk12;
                    D_801AFD24[i].unk8.vz += D_801AFD24[i].unk14;
                    D_801AFD24[i].unk10 -= D_801AFD24[i].unk10 >> 3;
                    D_801AFD24[i].unk12 -= D_801AFD24[i].unk12 >> 3;
                    D_801AFD24[i].unk14 += D_801AFD24[i].unk14 >> 4;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_8019A54C_work));
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    work = func_800B3698(sizeof(func_8019A54C_work));
    if (arg0->unkC >= 0 && arg0->unkC < 19) {
        for (i = 0; i < 5; i++) {
            for (j = 0; j < D_801AFD24_COUNT; j++) {
                if (D_801AFD24[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801AFD24_COUNT) {
                break;
            }
            D_801AFD24[j].unk0 = D_801AFD24_UNK0_FLAG_2;
            D_801AFD24[j].unk4 = 0;
            D_801AFD24[j].unk6 = rand() % 3584 + 1536;
            D_801AFD24[j].unk8.vx = rand() % 400 - 200;
            D_801AFD24[j].unk8.vy = -(rand() % 100);
            D_801AFD24[j].unk8.vz = rand() % 400 - 200;
            work->unk28.vx = rand() % 8192 - 4096;
            work->unk28.vy = -(rand() % 2048);
            work->unk28.vz = -(rand() % 1024 + 512);
            VectorNormal(&work->unk28, &work->unk28);
            speed = rand() % 150 + 130;
            D_801AFD24[j].unk10 = speed * work->unk28.vx >> 12;
            D_801AFD24[j].unk12 = speed * work->unk28.vy >> 12;
            D_801AFD24[j].unk14 = speed * work->unk28.vz >> 12;
        }
    }
    func_800B36B8(sizeof(func_8019A54C_work));
    arg0->unkC++;
    if (arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

static void func_8019C6E0(void) {
    D_801B0E14_Node *task;

    task = func_800B2A84(&D_801B0E14, func_8019C078);
    task->unkC = 0;
    task->unk10.vx = 0;
    task->unk10.vy = 0;
    task->unk10.vz = -2500;
}

static s32 func_8019C71C(D_801B0E14_Node *arg0) {
    SVECTOR rot;
    MATRIX mtx;
    VECTOR scale;
    func_80196BB4_arg0 *work;
    POLY_FT3 *next;

    rot.vx = 0;
    rot.vy = 2048;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &mtx);
    mtx.t[0] = arg0->unk10.vx;
    mtx.t[1] = arg0->unk10.vy;
    mtx.t[2] = arg0->unk10.vz;
    scale.vx = 5888;
    scale.vy = 6144;
    scale.vz = 6144;
    ScaleMatrix(&mtx, &scale);
    if (arg0->unkC < 16) {
        work = func_800B3698(sizeof(func_80196BB4_arg0));
        work->unk0 = D_801A2A1C;
        *(s32 *)&work->unk8 = 0; // unk8 to unkA and the byte after them are cleared as one word
        work->unk1C = 0;
        work->unk20 = arg0->unkC;
        // D_801B0E24 is a byte buffer that holds several kinds of data, so the records in it need a cast.
        work->unk28 = (D_801AFD2C_Struct *)(D_801B0E24 + 0x20000);
        CompMatrix(&D_801B0E54, &mtx, &work->unk7C);
        D_801B0E28 = (u8 *)func_8019788C(work, D_800FA5E8->ot, 2, (POLY_FT3 *)D_801B0E28);
        work->unk0 = D_801A50BC;
        work->unk1C = EFFECT_EMIT_SEMITRANS | EFFECT_EMIT_G_SEMITRANS;
        work->unk28 = (D_801AFD2C_Struct *)(D_801B0E24 + 0x24000);
        D_801B0E28 = (u8 *)func_8019788C(work, D_800FA5E8->ot, 3, (POLY_FT3 *)D_801B0E28);
        func_800B36B8(sizeof(func_80196BB4_arg0));
    } else if (arg0->unkC < 32) {
        BattleEffectPrim *prim;

        CompMatrix(&D_801B0E54, &mtx, &mtx);
        SetRotMatrix(&mtx);
        SetTransMatrix(&mtx);
        prim = func_800B3698(sizeof(BattleEffectPrim));
        prim->dispatch = D_801A2A1C;
        // Written through a cast: the match needs it, or gcc loads D_801B0E28 too early.
        *(s32 *)&prim->unk08 = 0;
        prim->flags = 0;
        D_801B0E28 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801B0E28);
        func_800B36B8(sizeof(BattleEffectPrim));
        if (arg0->unkC < 27) {
            func_80191940_arg0 *scroll = func_800B3698(sizeof(func_80191940_arg0));

            scroll->unk0 = D_801A50BC;
            *(s32 *)&scroll->unk8 = 0; // unk8 to unkA and the byte after them are cleared as one word
            scroll->unk20 = EFFECT_EMIT_SEMITRANS | EFFECT_EMIT_G_SEMITRANS;
            if (arg0->unkC >= 18) {
                scroll->unkC = (arg0->unkC - 18) * 512;
                scroll->unk20 |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
            }
            scroll->unk18.x = 64;
            scroll->unk18.y = 0;
            scroll->unk18.w = 64;
            scroll->unk18.h = 128;
            scroll->unk10 = 0;
            scroll->unk14 = (arg0->unkC - 18) * 12;
            D_801B0E28 = (u8 *)func_80191940(scroll, D_800FA5E8->ot, 3, (func_80191940_prim *)D_801B0E28);
            func_800B36B8(sizeof(func_80191940_arg0));
        }
    } else {
        D_801B0F5C |= D_801B0F5C_FLAG_2;
        work = func_800B3698(sizeof(func_80196BB4_arg0));
        work->unk0 = D_801A2A1C;
        work->unk1C = EFFECT_EMIT_SEMITRANS | EFFECT_EMIT_G_SEMITRANS | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
        *(s32 *)&work->unk8 = 0; // unk8 to unkA and the byte after them are cleared as one word
        work->unk10 = 5;
        work->unk14 = 24;
        work->unk18 = 8;
        work->unk20 = arg0->unkC - 32;
        work->unk28 = (D_801AFD2C_Struct *)(D_801B0E24 + 0x20000);
        CompMatrix(&D_801B0E54, &mtx, &work->unk7C);
        // storing the result through next, instead of directly in D_800FA5F0, is needed for the match
        next = func_801972CC(work, D_800FA5E8->ot, 2, (POLY_FT3 *)D_800FA5F0);
        D_800FA5F0 = (s32)next;
        work->unk24 = 0;
        func_800B36B8(sizeof(func_80196BB4_arg0));
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC > 63) * 2;
}

static void func_8019CA98(void) {
    D_801B0E14_Node *task;
    func_80196BB4_arg0 *work;

    task = func_800B2A84(&D_801B0E14, func_8019C71C);
    task->unkC = 0;
    task->unk10.vx = 0;
    task->unk10.vy = 700;
    task->unk10.vz = -7000;
    work = func_800B3698(sizeof(func_80196BB4_arg0));
    work->unk0 = D_801A2A1C;
    // D_801B0E24 is a byte buffer that holds several kinds of data, so the records in it need a cast.
    work->unk28 = (D_801AFD2C_Struct *)(D_801B0E24 + 0x20000);
    func_801975BC(work);
    work->unk0 = D_801A50BC;
    work->unk28 = (D_801AFD2C_Struct *)(D_801B0E24 + 0x24000);
    func_801975BC(work);
    func_800B36B8(sizeof(func_80196BB4_arg0));
}

static s32 func_8019CB50(D_801B0E14_Node *arg0) {
    BattleSpritePrim *prim;
    func_8019CB50_work *work;
    s32 active;
    s32 i;
    s32 j; // also holds the distance to move a sprite along its view direction, which the match needs

    prim = func_800B3698(sizeof(BattleSpritePrim));
    work = func_800B3698(sizeof(func_8019CB50_work));
    active = 0;
    prim->anim = &D_8019DB00;
    prim->flags = 0;
    work->unk0.vx = 0;
    work->unk0.vy = 0;
    work->unk0.vz = 0;
    RotMatrixYXZ(&work->unk0, &work->unk8);
    work->unk8.t[0] = 0;
    work->unk8.t[1] = 700;
    work->unk8.t[2] = -7000;
    CompMatrix(&D_801B0E54, &work->unk8, &work->unk8);
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    for (i = 0; i < D_801AFD24_COUNT; i++) {
        if (D_801AFD24[i].unk0 & D_801AFD24_UNK0_FLAG_4) {
            gte_ldv0(&D_801AFD24[i].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(D_801AFD24[i].unk6);
            prim->frame = D_801AFD24[i].unk4;
            gte_stlvnl(&work->unk38);
            VectorNormal(&work->unk38, &work->unk28);
            j = -(D_801AFD24[i].unk6 >> 3);
            work->unk38.vx += work->unk28.vx * j >> 12;
            work->unk38.vy += work->unk28.vy * j >> 12;
            work->unk38.vz += work->unk28.vz * j >> 12;
            gte_SetTransVector(&work->unk38);
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801AFD24[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801AFD24[i].unk0 = 0;
                } else {
                    active++;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_8019CB50_work));
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    work = func_800B3698(sizeof(func_8019CB50_work));
    if (arg0->unkC >= 0 && arg0->unkC < 27) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < D_801AFD24_COUNT; j++) {
                if (D_801AFD24[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801AFD24_COUNT) {
                break;
            }
            D_801AFD24[j].unk0 = D_801AFD24_UNK0_FLAG_4;
            D_801AFD24[j].unk4 = 0;
            D_801AFD24[j].unk6 = rand() % 3584 + 768;
            D_801AFD24[j].unk8.vx = rand() % 8000 - 4000;
            D_801AFD24[j].unk8.vy = -(rand() % 3500 + 300);
            D_801AFD24[j].unk8.vz = rand() % 8000 - 4000;
        }
    }
    func_800B36B8(sizeof(func_8019CB50_work));
    arg0->unkC++;
    if (arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_8019D000(D_801B0E14_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801B0E24, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    if (D_801B0F5C == (D_801B0F5C_FLAG_1 | D_801B0F5C_FLAG_2)) {
        arg0->unkC++;
    }
    return (arg0->unkE != 0) * 2;
}

static s32 func_8019D078(D_801B0E14_Node *arg0) {
    func_80193BD0_arg0 *work;
    s32 frame;

    if (arg0->unkC == 0) {
        func_80197984(&D_801B0E74.mtx);
        D_801B0E74.mtx.m[0][0] = D_801B0E74.mtx.m[1][1] = D_801B0E74.mtx.m[2][2] = ONE;
        D_801B0E74.mtx.t[0] = D_801B0E74.mtx.t[1] = 0;
        D_801B0E74.mtx.t[2] = 0;
        // D_801B0E24 is a byte buffer that holds several kinds of data, so the records in it need a cast.
        func_80191BD8(&D_801B0E74, &D_801B0F14, (func_80191BD8_arg2 *)D_801B0E24, 3);
        arg0->unk20 = 1250;
        arg0->unk22 = -250;
    }
    frame = arg0->unkC;
    if (frame < 5) {
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && frame == 0) {
            func_80191C60(&D_801B0E74, 0);
        }
        D_801B0E74.mtx.t[1] = arg0->unk20;
        work = func_800B3698(sizeof(func_80193BD0_arg0));
        work->unk58[0].unk0.vx = 0;
        work->unk58[0].unk0.vy = 0;
        work->unk58[0].unk0.vz = 0;
        work->unkB8.vx = 0;
        work->unkB8.vy = -ONE;
        work->unkB8.vz = 0;
        func_80192094(&work->unk58[0].unk0, &work->unkB8);
        // The buffer D_801AFD34 points at holds plain vectors here, so it needs a cast.
        work->unk4 = (SVECTOR *)D_801AFD34;
        func_80191DF4(&D_801B0E74, 1, 0);
        func_80193BD0(work, &D_801B0E74, &D_801B0E54);
        func_800B36B8(sizeof(func_80193BD0_arg0));
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unk20 += arg0->unk22;
    } else {
        frame -= 5;
        if (frame < 54) {
            D_801B0E74.mtx.t[1] = 0;
            if (frame >= 48 && frame < 54) {
                func_80191DF4(&D_801B0E74, 1, D_801AFD8C[frame - 48]);
            }
            func_80191D04(&D_801B0E74, &D_801B0E54);
        } else {
            frame -= 54;
            if (frame < 80) {
                if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                    if (frame == 0) {
                        func_80191C60(&D_801B0E74, 1);
                    }
                    if (frame == 1) {
                        func_800C6D3C(0, 1, 8, 255);
                    }
                    if (frame == 44) {
                        func_80191DF4(&D_801B0E74, 0, 1);
                    }
                    if (frame == 46) {
                        func_80191DF4(&D_801B0E74, 0, 0);
                    }
                    if (frame == 0) {
                        func_80197958(func_80199A34);
                    }
                    if (frame == 43) {
                        func_8019A0C8();
                    }
                    if (frame == 49) {
                        func_80197958(func_8019A108);
                    }
                    if (frame == 58) {
                        func_80197958(func_8019A54C);
                    }
                    if (frame == 50) {
                        func_80197958(func_8019A970);
                    }
                }
                func_80191D04(&D_801B0E74, &D_801B0E54);
                if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
                    return 0;
                }
                func_80191C90(&D_801B0E74);
            } else {
                frame -= 80;
                if (frame < 6) {
                    func_80191D04(&D_801B0E74, &D_801B0E54);
                } else {
                    frame -= 6;
                    if (frame < 5) {
                        func_80191D04(&D_801B0E74, &D_801B0E54);
                        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
                            return 0;
                        }
                        func_80191C90(&D_801B0E74);
                    } else {
                        frame -= 5;
                        if (frame < 49) {
                            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                                if (frame == 0) {
                                    func_80191C60(&D_801B0E74, 2);
                                }
                                if (frame == 1) {
                                    func_80197958(func_8019BAD0);
                                }
                                if (frame == 14) {
                                    func_8019C024();
                                }
                                if (frame == 13) {
                                    func_8019C6E0();
                                }
                                if (frame == 18) {
                                    func_8019CA98();
                                }
                                if (frame == 46) {
                                    func_80197958(func_8019CB50);
                                }
                            }
                            func_80191D04(&D_801B0E74, &D_801B0E54);
                            if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
                                return 0;
                            }
                            func_80191C90(&D_801B0E74);
                        }
                    }
                }
            }
        }
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC > 198) {
        D_801B0F5C |= D_801B0F5C_FLAG_1;
        return 2;
    }
    return 0;
}

static s32 func_8019D4BC(D_801B0E14_Node *arg0) {
    s32 frame;

    CompMatrix(&D_800F02C8, &D_801B0E34, &D_801B0E54);
    if ((D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && ((D_800EEC5C & BATTLE_STATE_UNK001) || func_800C5490() < 0)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_80194CD0(D_801AFE84, &D_801B0E34, &D_801B0E74);
        func_800C49A8(D_801B109C, &D_801B0F64);
        D_801B0F60 = startVibration(D_801AF594, 1, 128);
        func_80197958(func_8019D000);
    }
    // Each test below takes off the length of the phase before it, so frame counts from the start of its own phase.
    // Nothing happens in the phases with an empty body.
    frame = arg0->unkC;
    if (frame < 30) {
        if (frame == 1) {
            func_800C4764(D_801AF6D8, 0, 128);
            func_80197958(func_801983BC);
            func_800C52D0(543, D_801B0E24 + 0x10000);
        }
        if (frame == 15) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800BB084(D_801B0E24 + 0x10000);
            func_800C52D0(544, D_801B0E24);
        }
        if (frame == 19) {
            func_80197958(func_80198D08);
        }
        if (frame == 22) {
            func_80198698();
        }
    } else if ((frame -= 30) < 8) {
    } else if ((frame -= 8) < 24) {
        if (frame == 2) {
            func_800C4A00(128, 0, 96);
        }
        if (frame == 5) {
            func_80197958(func_80199184);
        }
        if (frame == 4) {
            func_80199824();
        }
        if (frame == 3) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_80197958(func_8019D078);
            func_80197958(func_80198BE4);
        }
    } else if ((frame -= 24) < 30) {
        if (frame == 0 && D_801B0F64 != 0) {
            func_800C52D0(545, D_801B109C);
        }
        if (frame == 10) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800C49A8(D_801B109C, &D_801B0F64);
        }
        if (frame == 15 && D_801B0F64 != 0) {
            func_800C52D0(546, D_801B109C);
        }
    } else if ((frame -= 30) < 9) {
    } else if ((frame -= 9) < 1) {
    } else if ((frame -= 1) < 15) {
        if (frame == 0) {
            func_800C4764(D_801AF964, 0, 128);
            func_800C4A00(128, 0, 96);
        }
    } else if ((frame -= 15) < 30) {
        if (frame == 15) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800C49A8(D_801B109C, &D_801B0F64);
        }
    } else if ((frame -= 30) < 50) {
        if (frame == 0) {
            func_800C4764(D_801AFA44, 0, 128);
        }
        if (frame == 44) {
            func_800C4A00(128, 0, 96);
        }
        if (frame == 0) {
            func_800C52D0(547, D_801B0E24 + 0x10000);
        }
        if (frame == 10) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800BB084(D_801B0E24 + 0x10000);
            func_800C52D0(548, D_801B109C);
        }
    } else if ((frame -= 50) < 14) {
    } else if ((frame -= 14) < 14) {
    } else if ((frame -= 14) < 50) {
        if (frame == 0) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800C49A8(D_801B109C, &D_801B0F64);
        }
        if (frame == 24) {
            func_800C4764(D_801AFC2C, 0, 128);
            func_800C4A00(128, 0, 96);
        }
        if (frame == 47 && isVibrationPlaying(D_801B0F60) != 0) {
            stopVibration(D_801B0F60);
        }
    }
    if (arg0->unkC < 17) {
        func_800C6DB4(arg0->unkC * 128, 0);
    } else if (arg0->unkC >= 259) {
        func_800C6DB4(2048 - (arg0->unkC - 259) * 128, 0);
    }
    if (arg0->unkC == 265) {
        func_800C00D8(D_801AFFC4->anims->parts, D_801AFFC4->anims->unk010);
    }
    arg0->unkC++;
    if (arg0->unkC < 276) {
        return 0;
    }
    func_800C6DB4(0, 0);
    return 2;
}

static s32 func_8019DA0C(D_801AFFF4_Node *arg0) {
    s32 done;

    D_801B0E28 = (arg0->unkC & 1) ? D_801B0E24 + 0x10000 : D_801B0E24 + 0x18000;
    done = (func_800B2B68(&D_801B0E14) == 0) * 2;
    arg0->unkC++;
    return done;
}
