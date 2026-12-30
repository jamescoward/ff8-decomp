/**
 * @file effect_006.c
 * @brief Leviathan Summon (Tsunami)
 */
#include "common.h"
#include "psxsdk/libapi.h"
#include "psxsdk/libc.h"
#include "psxsdk/libetc.h"
#include "psxsdk/libgte.h"
#include "psxsdk/inline_c.h"
#include "set_prim_len.h"
#include "battle.h"
#include "battle/bc_object1.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "effect/effect_006.h"
#include "effect/gte_func_801934CC.h"
#include "cd.h"
#include "snd_init.h"
#include "effect.h"
#include "battle/bc_object17.h"
#include "battle/bc_object2.h"
#include "btl_transition.h"
#include "peripherals/vibration.h"
#include "effect/gte_func_801A459C.h"

#define FUNC_801942AC_MASK_7 7
#define FUNC_801942AC_MASK_FC0 0xFC0
#define FUNC_801942AC_FLAG_100 0x100
#define FUNC_801942AC_MASK_60 0x60
#define FUNC_801942AC_MASK_2FFFFFF 0x2FFFFFF
#define FUNC_801942AC_CODE 0x3C000000

typedef struct {
    u32 tag;
    s32 rgb0;
    s32 xy0;
    s16 uv0;
    u16 clut;
    s32 rgb1;
    s32 xy1;
    s16 uv1;
    u16 tpage;
    s32 rgb2;
    s32 xy2;
    s16 uv2;
    u16 pad3;
    s32 rgb3;
    s32 xy3;
    s16 uv3;
    u16 pad5;
} func_801942AC_poly;

typedef union {
    D_801A75A0_Struct_UnkB8_Struct *args;
    func_801942AC_cell *cell;
    s32 *word;
    func_801942AC_cells *block;
} func_801942AC_cur;

typedef union {
    s16 *half;
    s32 *word;
} func_801942AC_row;

#define FUNC_80195A18_MASK_FFF 0xFFF
#define FUNC_80197350_MASK_2FFFFFF 0x2FFFFFF
#define FUNC_80197350_VALUE_24000000 0x24000000
#define FUNC_80197350_VALUE_2C000000 0x2C000000
#define FUNC_80197350_VALUE_E2000000 0xE2000000

// The match needs one local for the file, the counter and the vectors written; separate ones change the registers.
typedef union {
    D_801A7020_Struct *file;
    s32 word;
    SVECTOR *vector;
} func_8019C1F0_value;

// The match needs one local for both the entry and the script pointer.
typedef union {
    D_801A75A0_Struct *entry;
    s16 *args;
} func_8019C1F0_source;

#define FUNC_80197E78_UNK90_FLAG_10 0x10
#define FUNC_80197E78_CLIP_MASK 0x46
#define D_801A3278_COUNT 60
#define D_801A3368_COUNT 20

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
} func_80197E78_mesh; /* 0x24 */

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ union {
        s32 word;
        struct {
            /** 0x0 */ u16 unk0;
            /** 0x2 */ u16 unk2;
        } half;
    } unk4;
} func_80197E78_vertex;

typedef struct {
    /** 0x00 */ u8 pad0[0x40];
    /** 0x40 */ s32 unk40;
    /** 0x44 */ s32 unk44;
    /** 0x48 */ s32 unk48;
    /** 0x4C */ s16 *unk4C;
    /** 0x50 */ s32 unk50;
    /** 0x54 */ s32 unk54;
    /** 0x58 */ u8 *unk58;
    /** 0x5C */ u32 *unk5C;
    /** 0x60 */ void *unk60;
    /** 0x64 */ u8 pad64[0x68 - 0x64];
    /** 0x68 */ func_80197E78_mesh *unk68;
    /** 0x6C */ void *unk6C;
    /** 0x70 */ s32 unk70;
    /** 0x74 */ SVECTOR *unk74;
    /** 0x78 */ SVECTOR *unk78;
    /** 0x7C */ func_80197E78_vertex *unk7C;
    /** 0x80 */ SVECTOR *unk80;
    /** 0x84 */ s32 unk84;
    /** 0x88 */ SVECTOR *unk88;
    /** 0x8C */ s32 unk8C;
    /** 0x90 */ s32 unk90;
    /** 0x94 */ s32 unk94;
    /** 0x98 */ s32 unk98;
    /** 0x9C */ u8 pad9C[0xE0 - 0x9C];
    /** 0xE0 */ VECTOR unkE0;
    /** 0xF0 */ union {
        s32 word;
        SVECTOR *from;
    } unkF0;
    /** 0xF4 */ SVECTOR *unkF4;
    /** 0xF8 */ s32 unkF8;
} func_80197E78_view;

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
} func_80197E78_part; /* 0x4 */

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4[4];
    /** 0x0C */ u16 unkC[4];
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
} func_801991E0_record; /* 0x18 */

typedef struct {
    /** 0x00 */ u32 unk0[4];
    /** 0x10 */ u16 unk10[4];
    /** 0x18 */ u16 unk18[4];
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
} func_801993C4_record; /* 0x24 */

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ u8 pad8[0xA - 0x8];
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u8 unk10;
    /** 0x11 */ u8 pad11[0x12 - 0x11];
    /** 0x12 */ u16 unk12;
} func_80199C60_record; /* 0x14 */

typedef struct {
    /** 0x00 */ u8 pad0[0xE0];
    /** 0xE0 */ union {
        SVECTOR corners[4];
        s32 depths[2];
    } unkE0;
} func_80199C60_view;

extern void (*D_801A3278[D_801A3278_COUNT])(void);
extern u8 D_801A3368[D_801A3368_COUNT];

typedef struct {
    /** 0x00 */ u32 unk0[3];
    /** 0x0C */ u16 unkC[3];
    /** 0x12 */ u16 unk12[3];
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
} func_80198BA0_record; /* 0x1C */

typedef struct {
    /** 0x00 */ u32 unk0[4];
    /** 0x10 */ u16 unk10[4];
} func_80199000_record; /* 0x18 */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s32 unk1C;
    /** 0x20 */ s32 unk20;
    /** 0x24 */ s32 unk24;
    /** 0x28 */ s32 unk28;
} func_80199000_prim; /* 0x2C */

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4[3];
    /** 0x0A */ u16 unkA[3];
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
} func_801989CC_record; /* 0x14 */

#define FUNC_80195464_MASK_FFF 0xFFF

typedef struct {
    /** 0x00 */ u32 unk0[3];
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE[3];
} func_80198744_record; /* 0x14 */

typedef struct {
    /** 0x00 */ u32 unk0[4];
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u8 pad12[2];
    /** 0x14 */ u16 unk14[4];
} func_80198DA4_record; /* 0x1C */

typedef struct {
    /** 0x0 */ u32 tag;
    /** 0x4 */ s32 unk4;
    /** 0x8 */ s32 unk8;
} func_80198DA4_mode; /* 0x0C */

// func_80195464 keeps its own values where D_801A7584_Struct has matrices and vectors.
typedef struct {
    /** 0x00 */ u8 pad0[0xD0];
    /** 0xD0 */ u16 unkD0;
    /** 0xD2 */ u16 unkD2;
    /** 0xD4 */ u8 padD4[0xE0 - 0xD4];
    /** 0xE0 */ u32 *unkE0;
    /** 0xE4 */ func_800BB368_out *unkE4;
    /** 0xE8 */ s32 unkE8;
    /** 0xEC */ u8 padEC[0xF0 - 0xEC];
    /** 0xF0 */ void *unkF0;
    /** 0xF4 */ void *unkF4;
    /** 0xF8 */ u8 padF8[0xFC - 0xF8];
    /** 0xFC */ s32 unkFC;
} func_80195464_view;

s32 func_80195950(EffectMesh *arg0);

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ POLY_FT3 unk8;
    /** 0x28 */ s32 unk28[2];
    /** 0x30 */ POLY_FT3 unk30;
} func_80197350_triangle;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ POLY_FT4 unk8;
    /** 0x30 */ s32 unk30[2];
    /** 0x38 */ POLY_FT4 unk38;
} func_80197350_quad;

typedef union {
    DRAWENV env;
    s32 words[7];
} func_801A0308_block_Unk50;

// The head of the block func_801A0308 reserves; the buffers its pointers name follow it.
typedef struct {
    /** 0x00 */ u8 *unk0;
    /** 0x04 */ u8 *unk4;
    /** 0x08 */ u8 *unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ D_801A75A0_Struct_UnkBC_Struct_Unk40 unk10;
    /** 0x3C */ u8 pad3C[0x14];
    /** 0x50 */ func_801A0308_block_Unk50 unk50;
    /** 0xAC */ DR_ENV unkAC;
} func_801A0308_block;

// The match needs one local for the texture window, the vertex list and the saved D_801A75A0.
typedef union {
    s32 word;
    s16 *ptr;
    D_801A75A0_Struct *saved;
} func_80197014_data;

// The mesh and the attachment of a D_800EF738 entry, which BattleTint has as bytes.
typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ EffectMesh unk4;
    /** 0x14 */ struct EffectAttachment unk14;
    /** 0x28 */ u8 pad28[0x4];
} func_80191748_tint;

#define FUNC_80191748_COUNT 2

#define FUNC_801A0308_FLAG_1 0x1
#define FUNC_801A0308_FLAG_2 0x2

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
} func_80195074_work;

#define FUNC_80195074_UNK_100 0x100

// EffectSkeleton's count is a byte, and func_80195074 also reads it with the byte after it as one halfword.
typedef struct {
    /** 0x00 */ union {
        /** 0x00 */ u16 hw;
        /** 0x00 */ u8 b;
    } unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 pad4[4];
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[2];
    /** 0x10 */ EffectJoint entries[0];
} func_80195074_skeleton;

typedef struct {
    /** 0x00 */ u8 pad0[0x60];
    /** 0x60 */ D_801A75A0_Struct *unk60;
    /** 0x64 */ u8 pad64[0x1C];
    /** 0x80 */ VECTOR unk80;
} func_801A1828_scratch;

// The match needs one local for the file read, the vector found in it and the matrix built on the other path.
typedef union {
    s32 *words;
    SVECTOR *sv;
    MATRIX *mtx;
} func_801A1828_from;

#define D_801A75A4_VALUE_7654 0x7654
#define D_801A75B0_FLAG_80 0x80
#define D_801A75B0_VALUE_FF 0xFF
#define D_801A7630_VALUE_FF 0xFF
#define D_801A7630_FLAG_80 0x80
#define FUNC_801911DC_VALUE_FFF0 0xFFF0
#define FUNC_801911DC_FLAG_4000 0x4000
#define FUNC_801911DC_MASK_3FFF 0x3FFF
#define FUNC_801911DC_MASK_3 0x3
#define FUNC_80191440_COUNT 6
#define FUNC_80191B00_FLAG_8000 0x8000
#define FUNC_80191B00_MASK_7F00 0x7F00
#define FUNC_80191B00_MASK_FF 0xFF
#define FUNC_80191B00_MASK_2FFFFFF 0x2FFFFFF
#define FUNC_80191B00_VALUE_2C000000 0x2C000000
#define FUNC_80191C38_COUNT 12
#define FUNC_80191FAC_FLAG_8000 0x8000
#define FUNC_801927C4_MAX 10000
#define FUNC_80193888_COUNT 6
#define FUNC_8019688C_MASK_FFF 0xFFF
#define FUNC_80196D5C_COUNT 0xFFF
#define FUNC_8019979C_SIZE 20
#define FUNC_8019AA94_COUNT 4
#define FUNC_8019AB58_COUNT 4
#define FUNC_8019B0F4_COUNT 3
#define FUNC_8019B244_SIZE 16
#define FUNC_8019BF0C_VALUE_8 8
#define FUNC_8019C034_COUNT 3
#define FUNC_8019C49C_FLAG_8000 0x8000
#define FUNC_8019C49C_MASK_7FFF 0x7FFF
#define FUNC_8019C540_FLAG_20 0x20
#define FUNC_8019C540_FLAG_80 0x80
#define FUNC_8019C540_MASK_1F 0x1F
#define FUNC_8019C540_MASK_7F 0x7F
#define FUNC_8019C540_MASK_7FFF 0x7FFF
#define FUNC_8019C540_VALUE_363 363
#define FUNC_8019C540_VALUE_FF 0xFF
#define FUNC_8019CFE4_MASK_3FFF 0x3FFF
#define FUNC_8019D3B8_COUNT 6
#define FUNC_8019D3B8_MASK_F 0xF
#define FUNC_8019D3B8_OFFSET 10
#define FUNC_8019E104_VALUE_61 0x61
#define FUNC_8019E200_OUTER_COUNT 2
#define FUNC_8019E200_INNER_COUNT 3
#define FUNC_8019ED70_COUNT 4
#define FUNC_8019F348_VALUE_3 3
#define FUNC_801A00C0_COUNT 128
#define FUNC_801A1E64_MASK_FF 0xFF

// The match needs one local for both the graphics buffer and the matrix copied from; with two, the registers differ.
typedef union {
    BattleGfx *gfx;
    MATRIX *matrix;
} func_80190BAC_src;

typedef struct {
    /** 0x000 */ D_801A7584_Struct unk0;
    /** 0x100 */ D_801A7588_Struct unk100;
    /** 0x150 */ u8 pad150[0x30];
} func_80190184_scratch;

/**
 * func_80191440, func_80193268, func_80199628, func_8019985C and func_801999CC lay the end of
 * D_801A7584_Struct out differently: their matrix at 0xE0 overlaps both unkD0 and unkF0, and at 0xC0 the matrix
 * of the first and the scale vector of the last two overlap unkD0, so no field of the shared struct can hold them.
 */
typedef struct {
    /** 0x00 */ u8 pad0[0xC0];
    /** 0xC0 */ D_801A7584_Struct_Unk20 unkC0[2];
} func_801999CC_view;

/**
 * func_80192630 keeps four vectors in a row from 0xD0. The first two cover the memory where D_801A7584_Struct has the
 * matrix unkD0, and the last two that of unkF0.
 */
typedef struct {
    /** 0x00 */ u8 pad0[0xD0];
    /** 0xD0 */ VECTOR unkD0[4];
} func_80192630_view;

/**
 * func_801927C4 keeps three vectors in a row from 0xD0, the last one in unkF0. The first two cover the memory
 * where D_801A7584_Struct has the matrix unkD0.
 */
typedef struct {
    /** 0x00 */ u8 pad0[0xD0];
    /** 0xD0 */ VECTOR unkD0[3];
} func_801927C4_view;

typedef union {
    struct {
        /** 0x00 */ u8 pad0[0xD4];
        /** 0xD4 */ VECTOR unkD4;
    } vector;
    struct {
        /** 0x00 */ u8 pad0[0xE0];
        /** 0xE0 */ D_801A7730_Struct unkE0;
    } matrix;
} func_8019319C_view;

typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ s32 *unk4;
} func_80195950_arg0;

// func_80193888 copies six words in a row from 0xB0, where D_801A75A0_Struct has both unkB0 and unkB8.
typedef struct {
    /** 0x00 */ u8 pad0[0xB0];
    /** 0xB0 */ s32 unkB0[FUNC_80193888_COUNT];
} func_80193888_entry;

// func_80193888 keeps six words in a row from 0x30, where D_801A7584_Struct has several separate fields of unk20.
typedef struct {
    /** 0x00 */ u8 pad0[0x30];
    /** 0x30 */ s32 unk30[FUNC_80193888_COUNT];
} func_80193888_scratch;

typedef struct {
    /** 0x0 */ u16 unk0[3];
    /** 0x6 */ u16 unk6;
    /** 0x8 */ u16 unk8;
    /** 0xA */ u16 unkA;
    /** 0xC */ u16 unkC;
    /** 0xE */ u16 unkE;
} func_8019688C_triangle;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
} func_8019688C_quad;

// The match needs one local for both the compared value and the address of D_801A7730; with two, the last
// address is loaded into another register.
typedef union {
    s32 word;
    D_801A7730_Struct *matrix;
} func_80191324_value;

// The match needs one local for both the list searched and the entry returned; with two, the list's address is
// loaded into another register.
typedef union {
    u8 *list;
    D_801A7730_Struct *matrix;
} func_801913B4_value;

// The match needs one local for both the word copied to and the matrix built there afterwards.
typedef union {
    s32 *words;
    MATRIX *mtx;
} func_80191440_matrix;

// The match needs one local for the words cleared at the start and the file read after them.
typedef union {
    s32 *words;
    D_801A7020_Struct *file;
} func_80190234_word;

// The match needs one local for both the file read and the matrix copied to; with two, the registers differ.
typedef union {
    D_801A7020_Struct *file;
    D_801A80F0_Struct *matrix;
} func_80190234_data;

// The match needs one local for both the index passed in and the pointer returned.
typedef union {
    s32 word;
    u8 *ptr;
} func_80190B44_result;

typedef union {
    D_801A75A0_Struct *ptr;
    s32 word;
} func_801A0BF4_saved;

// The match needs one local for both the list index and the saved D_801A75A0; with two, gcc merges the saved
// pointer with the local it is copied from.
typedef union {
    D_801A75A0_Struct *ptr;
    s32 word;
} func_8019EF4C_saved;

// The match needs one local for both the copy's destination and the old value of the counter; with two, the
// copy's pointers swap registers.
typedef union {
    s32 *words;
    s32 word;
} func_8019EF4C_dst;

// The match needs one local for both the picked entry and the first byte of each of its parts.
typedef union {
    EffectAnim *anim;
    s32 word;
} func_801A2698_result;

// The match needs one local for the saved D_801A75A4, the script's byte offset and the fill value; with separate
// ones, the registers differ.
typedef union {
    s16 *ptr;
    s32 word;
} func_801A2490_value;

// The match needs one local for both the table entry and the script pointer.
typedef union {
    D_801A35A0_Struct *entry;
    s16 *ptr;
} func_8019D3B8_src;

// The match needs one local for the unk50 entry, the script pointer and the compared value; with separate ones,
// the registers differ.
typedef union {
    D_801A75A0_Struct_Unk50 *entry;
    s16 *ptr;
    s32 word;
} func_8019CB14_limit;

typedef struct {
    /** 0x00 */ D_801A7730_Struct unk0;
    /** 0x20 */ VECTOR unk20;
} func_801A1274_view_Unk60;

// func_801A1274 builds a matrix at 0x60 and a scale vector at 0x80, where D_801A7584_Struct has unk64 and unk6C.
typedef struct {
    /** 0x00 */ u8 pad0[0x60];
    /** 0x60 */ func_801A1274_view_Unk60 unk60;
} func_801A1274_view;

// The match needs one local for the block read from unkB8, the matrix built in D_801A7584 and the matrix passed on.
typedef union {
    D_801A75A0_Struct_UnkBC_Struct *block;
    func_801A1274_view_Unk60 *view;
    MATRIX *mtx;
} func_801A1274_parent;

// The match needs one local for both the script pointer and the copy's destination, and one for both the entry
// and the copy's source; with separate ones, the registers differ.
typedef union {
    s16 *ptr;
    u16 *halfPtr;
    D_801A758C_Struct_Unk9C *entry;
} func_80193CF0_ptr;

static void func_8019008C(EffectAnimSet *arg0);
static void func_8019B3A0(void);
static void func_801900DC(void);
static void func_801900F0(void);
static void func_80190120(void);
static void func_80190184(void);
static void func_80190214(void);
static void func_80190234(void);
static void func_80190500(void);
static void func_80190608(void);
static u8 *func_80190B44(s32 arg0);
s32 func_80190BAC(func_800B2A84_Node *arg0);
static void func_80190E70(void);
static void func_80190F3C(void);
static void func_80191C80(u16 *arg0, s32 arg1, s32 arg2);
void func_80191B00(s32 arg0);
static void func_80191D0C(u16 *arg0, s32 arg1);
static void func_80191D2C(s32 arg0);
static void func_80191DF0(s32 arg0);
void func_80191F0C(s32 arg0);
static void func_80191FAC(s32 arg0, s32 arg1, s32 arg2);
static void func_801915C0(MATRIX *arg0, MATRIX *arg1);
static void *func_80191604(s32 arg0);
static void func_80191638(void);
static void func_80191E5C(s32 arg0);
static s32 func_80191ED4(s32 arg0);
static void func_8019240C(void);
static s32 func_801924DC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
RECT *func_80191C0C(void);
static s32 func_80191C38(RECT *arg0, u16 *arg1);
void func_80190FB4(s32 arg0);
static void func_80191030(s32 arg0);
void func_8019114C(s32 arg0);
D_801A75A0_Struct *func_801911DC(s32 arg0);
static D_801A7730_Struct *func_80191324(void);
static D_801A7730_Struct *func_801913B4(s32 arg0);
MATRIX *func_80191440(SVECTOR *arg0, s32 arg1);
s32 func_80191674(s32 arg0);
s32 func_801916CC(s32 arg0);
static s32 *func_801916FC(s32 arg0);
static void func_80196474(void);
static void func_801966E4(void);
void func_80197014(void);
void func_80197350(void);
D_801A75A0_Struct_UnkD0 *func_80191AB0(s32 arg0);
MATRIX *func_80192540(struct EffectAttachment *arg0, s32 arg1, s32 arg2, MATRIX *arg3);
s32 func_801927C4(VECTOR *arg0, MATRIX *arg1);
static s32 func_80192A30(SVECTOR *arg0, SVECTOR *arg1, MATRIX *arg2);
void func_80191748(void);
static void func_80192CE4(void);
static void func_80192D90(void);
static void func_80193030(void);
void func_80193268(SVECTOR *arg0, SVECTOR *arg1, s32 arg2, s32 arg3);
static void func_80193564(void);
D_801A75A0_Struct_UnkBC_Struct *func_80195D94(s32 arg0);
D_801A75A0_Struct_UnkBC_Struct *func_80195E6C(BattleEffectSlot *arg0);
s32 func_80195EFC(D_801A75A0_Struct_UnkBC_Struct *arg0);
void func_80195FE0(D_801A75A0_Struct_UnkBC_Struct *arg0);
void func_8019602C(D_801A75A0_Struct_UnkBC_Struct *arg0);
void func_801953DC(s16 *arg0, func_800BB368_out *arg1);
s32 func_80195464(func_800BB1B4_arg1 *arg0, u32 *arg1, s32 arg2, s32 arg3);
void func_80197E78(s16 *arg0);
void func_80199628(u32 arg0);
void func_80199C60(void);
static void func_8019C708(s32 arg0);
static s32 func_801A05A8(void);
static s32 func_801A0634(s32 arg0);
void func_8019BFB8(s32 arg0, s32 arg1);
static void func_8019ECF4(void);
void func_8019EF4C(void);
static void func_8019F29C(void);
void func_8019F458(void);
void func_801A15F4(void);
void func_801A1BC4(void);
void func_801A2238(void);
static void func_801A2698(void);
static void func_801A2678(void);
static void func_801A27A4(void);
static void func_801A29C8(void);
static void func_801A2464(void);
static void func_801A2D58(void);
void func_801A2F48(void);
void func_800B8FE4(s32 arg0); // bc_object10.h declares battle's own func_801A0000, which clashes with this file's
void func_800B9048(s32 a0); // bc_object10.h clashes here in the same way
void func_800B7D20(s32 arg0); // bc_object10.h clashes here in the same way

func_800B2A84_List *func_80190000(EffectAnimSet *arg0) {
    D_801A7020_Struct *data; // the match needs one local for both addresses

    func_80026CF0();
    data = &D_801A3AE0;
    D_801A7020[0] = data;
    data = &D_801A8CF0;
    D_801A7020[1] = data;
    func_8019008C(arg0);
    func_801A2F48();
    func_801A2464();
    func_800B2A00(&D_801A7010, &D_801A7000, sizeof(D_801A7000), 1);
    func_800B2A84(&D_801A7010, func_80190BAC);
    return &D_801A7010;
}

static void func_8019008C(EffectAnimSet *arg0) {
    func_80190184();
    D_801A758C->unkC0 = arg0;
    D_801A758C->unkBC = 0;
    func_801900DC();
    func_80190234();
    func_80190214();
}

static void func_801900DC(void) {
    D_801A758C->unk0 = 0x5C00;
}

static void func_801900F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

static void func_80190120(void) {
    if (D_801A758C->unk0 & D_801A758C_STRUCT_UNK0_FLAG_8000) {
        ResetCallback();
        PadInit(0);
        ResetGraph(0);
        InitGeom();
        srand(1);
    }
    func_80190234();
}

static void func_80190184(void) {
    func_80190184_scratch *scratch = func_800B3698(sizeof(func_80190184_scratch));
    D_801A7588_Struct *entry;

    D_801A7584 = scratch->unk100.unk0.unk0 = &scratch->unk0;
    entry = &scratch->unk100;
    D_801A7588 = entry->unk0.unk4 = entry;
    D_801A758C = entry->unk0.unk8 = D_801A3200.unk8;
    D_801A7590 = entry->unk0.unkC = D_801A3200.unkC;
    D_801A7594 = entry->unk0.unk10 = D_801A3200.unk10;
    D_801A7598 = entry->unk0.unk14 = D_801A3200.unk14;
    D_801A759C = entry->unk0.unk18 = D_801A3200.unk18;
}

static void func_80190214(void) {
    func_800B36B8(0x180);
}

static void func_80190234(void) {
    func_80190234_word word;
    func_80190234_data data;
    D_801A80F0_Struct *matrix;
    EffectAnim *anim;
    s16 *half;
    s32 i;

    func_80190F3C();
    word.words = D_801A76B0.words;
    for (i = 0; i < D_801A76B0_WORDS_COUNT; i++) {
        *word.words++ = 0;
    }
    // The match needs unk30 cleared through locals; direct stores don't match.
    word.words = D_801A758C->unk30.words;
    *word.words = 0;
    half = &D_801A758C->unk30.sv.vz;
    *half = 0;
    D_801A758C->unk2 = 512;
    D_801A758C->unk84 = PSX_RAM(u8, 0x803F4000);
    D_801A758C->unk8C = 0x4000;
    D_801A7588->unk40.half = 0;
    D_801A7594->unk1C = 0x3814;
    data.file = D_801A7020[0];
    // The match needs the pointer added first in these three; GET_OFFSET swaps the operands.
    D_801A758C->unk94 = (s16 *)((u8 *)data.file + data.file->unk4);
    D_801A758C->unkC4 = (s32 *)((u8 *)data.file + data.file->unk10);
    D_801A758C->unkC8 = (s32 *)((u8 *)data.file + data.file->unk18);
    word.file = &D_801A2FA8;
    // The match needs the first offset read through words; as unk0 the registers change.
    D_801A758C->unk98 = GET_OFFSET(D_801A758C_Struct_Unk9C, word.file, word.words[0]);
    D_801A758C->unk9C = GET_OFFSET(D_801A758C_Struct_Unk9C, word.file, word.file->unk4);
    D_801A758C->unkA4 = GET_OFFSET(s8, word.file, word.file->unk8);
    D_801A758C->unkA8 = GET_OFFSET(u8, word.file, word.file->unkC);
    D_801A758C->unkAC = GET_OFFSET(u8, word.file, word.file->unk10);
    D_801A758C->unkB0 = GET_OFFSET(u8, word.file, word.file->unk18);
    D_801A76E0.vx = 256;
    D_801A76E0.vy = 768;
    D_801A76E0.vz = 0;
    D_801A76D0.vy = 512;
    D_801A76D0.vz = 0x4000;
    matrix = D_801A80F0;
    D_801A7584->unkF0.fields.unk0.word = 0;
    D_801A7584->unkF0.fields.unk4 = 0;
    RotMatrix(&D_801A7584->unkF0.sv, &matrix->mtx);
    data.matrix = matrix + 1;
    matrix->mtx.t[0] = matrix->mtx.t[1] = matrix->mtx.t[2] = 0;
    for (i = 0; i < D_801A80F0_COUNT - 1; i++) {
        data.matrix->words[0] = matrix->words[0];
        data.matrix->words[1] = matrix->words[1];
        data.matrix->words[2] = matrix->words[2];
        data.matrix->words[3] = matrix->words[3];
        data.matrix->words[4] = matrix->words[4];
        data.matrix->words[5] = matrix->words[5];
        data.matrix->words[6] = matrix->words[6];
        data.matrix->words[7] = matrix->words[7];
        data.matrix++;
    }
    matrix++;
    matrix->mtx.m[0][0] = -ONE;
    matrix++;
    matrix->mtx.m[1][1] = -ONE;
    matrix++;
    // These are m[0][0] and m[1][1]; the match needs the casts, storing to m moves a later load up.
    *(s16 *)&matrix->words[0] = -ONE;
    *(s16 *)&matrix->words[2] = -ONE;
    D_801A758C->unk74.ptr = D_801A758C->unk70 = PSX_RAM(u8, 0x80400000);
    if (D_801A758C->unk0 & D_801A758C_STRUCT_UNK0_FLAG_400) {
        D_801A7598->unk10 = PSX_RAM(u8, 0x80300000);
        D_801A7598->unk14 = 0x4000;
        D_801A758C->unk78 = PSX_RAM(u8, 0x80380000);
        D_801A758C->unk80 = 0x20000;
        D_801A758C->unk84 = PSX_RAM(u8, 0x80310000);
        D_801A758C->unk8C = 0x4000;
    }
    D_801A759C->unk0 = D_801A759C->unk6 = 0;
    D_801A759C->unk8.half[0] = 0;
    // The first four bytes of each list are filled as one word.
    *(s32 *)D_801A7630 = -1;
    *(s32 *)D_801A75B0 = -1;
    anim = D_801A758C->unkC0->anims;
    D_801A758C->unkD0 = 0;
    D_801A758C->unkD1 = anim->unk011;
    D_801A846C = 0;
    D_801A846D = 0xFF;
}

static void func_80190500(void) {
    if (D_801A758C->unk0 & D_801A758C_STRUCT_UNK0_FLAG_8000) {
        SetGeomOffset(160, 112);
        SetGeomScreen(D_801A758C->unk2);
        SetGraphDebug(0);
        SetDefDrawEnv(&D_801A8270[0], 0, 0, 320, 224);
        SetDefDrawEnv(&D_801A8270[1], 320, 0, 320, 224);
        SetDefDispEnv(&D_801A8330[0], 320, 0, 320, 224);
        SetDefDispEnv(&D_801A8330[1], 0, 0, 320, 224);
        D_801A8270[0].isbg = D_801A8270[1].isbg = 1;
        D_801A8330[0].screen.y = D_801A8330[1].screen.y = 8;
        D_801A8330[0].screen.h = D_801A8330[1].screen.h = 224;
    }
}

s32 func_80190600(void) {
    return 0;
}

static void func_80190608(void) {
    s32 flags; // the match needs one local for both the tested bit and the word read after it

    flags = D_801A758C->unk4C & D_801A758C_STRUCT_UNK4C_FLAG_10;
    if (flags) {
        flags = D_801A758C->unk40;
        if (flags & D_801A758C_STRUCT_UNK40_FLAG_8000) {
            D_801A76E0.vy += 32;
        }
        if (flags & D_801A758C_STRUCT_UNK40_FLAG_2000) {
            D_801A76E0.vy -= 32;
        }
        if (flags & D_801A758C_STRUCT_UNK40_FLAG_1000) {
            D_801A76E0.vx -= 32;
        }
        if (flags & D_801A758C_STRUCT_UNK40_FLAG_4000) {
            D_801A76E0.vx += 32;
        }
        if (flags & D_801A758C_STRUCT_UNK40_FLAG_4) {
            D_801A76E0.vz -= 32;
        }
        if (flags & D_801A758C_STRUCT_UNK40_FLAG_8) {
            D_801A76E0.vz += 32;
        }
        if (flags & D_801A758C_STRUCT_UNK40_FLAG_1) {
            D_801A76D0.vz -= 32;
        }
        if (flags & D_801A758C_STRUCT_UNK40_FLAG_2) {
            D_801A76D0.vz += 32;
        }
    }
    flags = D_801A758C->unk4C & D_801A758C_STRUCT_UNK4C_FLAG_40;
    if (flags) {
        flags = D_801A758C->unk40;
        if (flags & D_801A758C_STRUCT_UNK40_FLAG_8000) {
            D_801A76D0.vx -= 256;
        }
        if (flags & D_801A758C_STRUCT_UNK40_FLAG_2000) {
            D_801A76D0.vx += 256;
        }
        if (flags & D_801A758C_STRUCT_UNK40_FLAG_1000) {
            D_801A76D0.vy -= 256;
        }
        if (flags & D_801A758C_STRUCT_UNK40_FLAG_4000) {
            D_801A76D0.vy += 256;
        }
        if (flags & D_801A758C_STRUCT_UNK40_FLAG_1) {
            D_801A76D0.vz -= 256;
        }
        if (flags & D_801A758C_STRUCT_UNK40_FLAG_2) {
            D_801A76D0.vz += 256;
        }
        if (flags & D_801A758C_STRUCT_UNK40_FLAG_4) {
            D_801A76D0.vz -= 16;
        }
        if (flags & D_801A758C_STRUCT_UNK40_FLAG_8) {
            D_801A76D0.vz += 16;
        }
    }
}

s32 func_80190850(void) {
    return D_801A758C->unk61 & D_801A758C_STRUCT_UNK61_FLAG_1;
}

void func_80190868(void) {
    // unkC4 starts with a table of byte offsets from its own start, so it is read as both types.
    u8 *sequence = (u8 *)D_801A758C->unkC4;
    s32 *entry = &D_801A758C->unkC4[D_801A7588->unk4A >> 9];

    // The match needs the offset added in its own statement, not inside the call.
    sequence += *entry;
    func_800C4764(sequence, D_801A75A4[1], 0x80);
    D_801A75A4 += 2;
}

void func_801908D8(void) {
    if (D_801A846C == 0) {
        u8 *bank = func_80190B44((D_801A7588->unk4A >> 9) & 0xF);
        u8 *done = &D_801A758C->unkA3;

        if (D_801A7588->unk4A & D_801A7588_STRUCT_UNK4A_FLAG_8000) {
            D_800F1B7C = 0;
        }
        func_800C49A8(bank, done);
        D_801A75A4++;
    } else {
        D_801A7588->unk3E = D_801A75A0->unkC8;
    }
}

void func_8019098C(void) {
    if (D_801A758C->unkA3 == 0) {
        D_801A7588->unk3E = D_801A75A0->unkC8;
    } else {
        D_801A75A4++;
    }
}

void func_801909DC(void) {
    func_800C4A00(0x80, 1, D_801A7588->unk4A >> 9);
    D_801A75A4++;
}

void func_80190A20(void) {
    s32 value = D_801A7588->unk4A;

    // The match needs the local assigned twice; otherwise gcc makes the shift unsigned.
    value >>= 9;
    sndCmd21(0, value & 0xF);
    D_801A75A4++;
}

void func_80190A64(void) {
}

void func_80190A6C(void) {
}

void func_80190A74(void) {
    s32 value = D_801A75A4[1];

    if (D_801A7588->unk4A & D_801A7588_STRUCT_UNK4A_FLAG_8000) {
        sndCmdC1(0, value, 0);
    } else {
        func_8009B0F8(value);
    }
    D_801A75A4 += 2;
}

void func_80190AD8(void) {
    if (D_801A7588->unk4A & D_801A7588_STRUCT_UNK4A_FLAG_8000) {
        sndDisableReverb(2);
        sndDisableReverb(3);
    } else {
        sndEnableReverb(2);
        sndEnableReverb(3);
    }
    D_801A75A4++;
}

static u8 *func_80190B44(s32 arg0) {
    func_80190B44_result result;
    u8 *ptr; // The match needs one pointer for all three steps, which is why it is cast.
    s32 *table;
    s32 value; // The match needs this reused for the index and the table entry.

    result.word = arg0;
    ptr = &D_801A758C->unkB0[result.word];
    value = *ptr;
    if (value != D_801A758C_STRUCT_UNKB0_VALUE_FF) {
        ptr = (u8 *)D_801A7020[value];
        table = (s32 *)(ptr + ((D_801A7020_Struct *)ptr)->unk18);
        ptr = (u8 *)&table[result.word];
        value = *(s32 *)ptr;
        result.ptr = GET_OFFSET(u8, table, value);
    } else {
        result.ptr = D_801A758C->unkB8;
    }
    return result.ptr;
}

s32 func_80190BAC(func_800B2A84_Node *arg0) {
    D_801A7588_Struct *entry;
    func_80190BAC_src src;
    MATRIX *dst;
    s32 word0;
    s32 word1;
    s32 word2;
    s32 word3;
    s32 word4;
    s32 word5;
    s32 word6;
    s32 word7;

    func_80190184();
    D_801A7588->unk40.bytes[1] = ++D_801A758C->unk30.sv.vy & 1;
    rand();
    if (D_801A758C->unk0 & D_801A758C_STRUCT_UNK0_FLAG_400) {
        src.gfx = D_800FA5E8;
        D_801A7598->unk2C = &src.gfx->unk0000[3];
        D_801A7598->unk24 = 0;
    }
    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        D_801A758C->unk30.bytes[5] = -1;
    } else {
        D_801A758C->unk30.bytes[5] = 0;
    }
    D_801A7588->unk40.bytes[0] = D_801A7588->unk40.bytes[1];
    entry = D_801A7588;
    src.gfx = D_800FA5E8;
    entry->unk38 = src.gfx->ot;
    src.matrix = &D_800F02C8;
    dst = &D_801A7730[0].mtx;
    /**
     * The matrix is copied a word at a time, which its fields don't allow. The match also needs t written through
     * a cast; storing to it directly lets gcc load D_801A758C before the last stores.
     */
    *(u32 *)&dst->m[0][0] = word0 = *(u32 *)&src.matrix->m[0][0];
    *(u32 *)&dst->m[0][2] = word1 = *(u32 *)&src.matrix->m[0][2];
    *(u32 *)&dst->m[1][1] = word2 = *(u32 *)&src.matrix->m[1][1];
    *(u32 *)&dst->m[2][0] = word3 = *(u32 *)&src.matrix->m[2][0];
    // The match needs the cast for an unsigned load; it clears unk12 of D_801A7730_Struct.
    *(u32 *)&dst->m[2][2] = word4 = (u16)src.matrix->m[2][2];
    *(u32 *)&dst->t[0] = word5 = src.matrix->t[0];
    *(u32 *)&dst->t[1] = word6 = src.matrix->t[1];
    *(u32 *)&dst->t[2] = word7 = src.matrix->t[2];
    dst = &D_801A76F0.mtx;
    *(u32 *)&dst->m[0][0] = word0;
    *(u32 *)&dst->m[0][2] = word1;
    *(u32 *)&dst->m[1][1] = word2;
    *(u32 *)&dst->m[2][0] = word3;
    *(u32 *)&dst->m[2][2] = word4;
    *(u32 *)&dst->t[0] = word5;
    *(u32 *)&dst->t[1] = word6;
    *(u32 *)&dst->t[2] = word7;
    D_801A758C->unk7C = D_800FA5F0;
    D_801A758C->unkD8.ptr = D_801A758C->unkD4 + entry->unk40.bytes[1] * D_801A758C->unkDC;
    D_801A758C->unk88 = D_801A758C->unk84 + entry->unk40.bytes[0] * D_801A758C->unk8C;
    if (D_801A758C->unk0 & D_801A758C_STRUCT_UNK0_FLAG_8000) {
        ClearOTagR(entry->unk38, 4096);
        if (D_801A758C->unk0 & D_801A758C_STRUCT_UNK0_FLAG_8000) {
            func_80190608();
        }
    }
    D_801A758C->unkD2 = 0;
    if (D_801A758C->unk30.bytes[5] == 0) {
        func_801A27A4();
        func_80193564();
        func_801A2D58();
    }
    D_801A7588->unk46 = D_801A7598->unk4 = 0;
    func_8019B3A0();
    SetGeomScreen(D_800FA500);
    D_800FA5F0 = D_801A758C->unk7C | D_800FA5F0_FLAG_80000000;
    func_80190214();
    return !(D_801A759C->unk8.half[1] & D_801A759C_STRUCT_UNKA_FLAG_8000) * 2;
}

static void func_80190E50(void) {
    func_80190214();
}

static void func_80190E70(void) {
    s32 *ptr = D_801A31D4;
    s32 i;

    // The match needs the pointer walks; indexing the array makes gcc load D_801A7584 before the second loop.
    for (i = 0; i < D_801A31D4_COUNT; i++, ptr++) {
        if (*ptr == D_801A7584->unkF0.fields.unk0.word) {
            return;
        }
    }
    ptr = D_801A31D4;
    for (i = 0; i < D_801A31D4_COUNT; i++, ptr++) {
        if (*ptr == 0) {
            *ptr = D_801A7584->unkF0.fields.unk0.word;
            return;
        }
    }
}

void func_80190EF4(void) {
    s32 *ptr = D_801A31D4;
    s32 i;

    // The match needs the pointer walk; indexing the array makes gcc load D_801A7584 only once.
    for (i = 0; i < D_801A31D4_COUNT; i++, ptr++) {
        if (*ptr == D_801A7584->unkF0.fields.unk0.word) {
            *ptr = 0;
            break;
        }
    }
}

static void func_80190F3C(void) {
    s32 *ptr = D_801A31D4;
    s32 i;

    for (i = 0; i < D_801A31D4_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_80190F60(void) {
}

void func_80190F68(void) {
}

void func_80190F70(s32 arg0) {
    SystemError(0x6F, arg0);
    while (1) {
        D_801A7584->unk10++;
    }
}

void func_80190FB4(s32 arg0) {
    D_801A75A0_Struct *entry;
    s32 *word;
    s32 i;

    // The match needs the byte offset added first; indexing unk90 swaps the operands.
    entry = GET_OFFSET(D_801A75A0_Struct, D_801A758C->unk90, arg0 * sizeof(D_801A75A0_Struct));
    word = &entry->unk0[1];
    // The match needs the signed limit and the pointer walk; indexing word makes gcc clear it backwards.
    for (i = 0; i < (s32)(sizeof(D_801A75A0_Struct) / sizeof(s32)) - 1; i++) {
        *word++ = 0;
    }
    entry->unk18.word = 0x03000000;
    entry->unkCC = 0x808080;
    entry->unk8C.pad |= D_801A75A0_STRUCT_UNK92_FLAG_20;
    entry->unkC8 = D_801A759C->unkC.half[0];
    entry->unkCA = D_801A759C->unkC.half[1];
    entry->unk94.pad = D_801A7594->unk1C;
}

static void func_80191030(s32 arg0) {
    s32 i;
    s32 j;
    s32 value; // The match needs this reused for the D_801A7F30 entry; with a separate local, the registers differ.
    s32 current; // The match needs this reused for unk12; with a separate local, the registers differ.
    u8 next;
    u8 *list;
    s16 *entry;

    i = 0;
    value = arg0 & 0x7F;
    list = D_801A75B0;
    while (1) {
        current = list[i] & 0x7F;
        if (current == value) {
            break;
        }
        i++;
    }
    // The match needs goto here; in a while loop, gcc loads 0xFF only once, before the loop.
shift:
    j = i + 1;
    next = list[j];
    if (next != D_801A75B0_VALUE_FF) {
        list[i] = next;
        i = j;
        goto shift;
    }
    list[i] = D_801A75B0_VALUE_FF;
    /**
     * The match needs i to count bytes; with an element index, gcc walks a pointer or shifts the index on each pass.
     * A separate local for the byte count changes the registers.
     * It also needs goto; in a for loop, gcc moves the code that clears the entry in front of the loop.
     */
    list = (u8 *)D_801A7F30;
    i = 0;
    current = D_801A758C->unk90[arg0 & 0x7F].unk12;
find:
    entry = (s16 *)&list[i];
    value = *entry;
    if (current == value) {
        *entry = 0;
        return;
    }
    i += sizeof(D_801A7F30[0]);
    if (i < (s32)sizeof(D_801A7F30)) {
        goto find;
    }
}

void func_801910EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801A7630;

search:
    val = list[i];
    if (val == D_801A7630_VALUE_FF) {
        return;
    }
    if ((val & ~D_801A7630_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801A7630_VALUE_FF) {
        list[i] = next;
        return;
    }
    list[i] = next;
    i = j;
    j++;
    goto shift;
}

void func_8019114C(s32 arg0) {
    s32 i;
    u8 val;
    u8 *list;

    i = 0;
    list = D_801A7630;

loop:
    val = list[i];
    if (val == 0xFF) {
        list[i] = arg0;
        return;
    }
    if ((val & 0x7F) == arg0) {
        return;
    }
    i++;
    goto loop;
}

void func_80191188(s32 arg0) {
    s32 i;
    u8 val;
    u8 newVal;
    u8 *list;

    D_801A75A0->unk1C = arg0;
    newVal = D_801A7588->unk42;
    i = 0;
    list = D_801A7630;
    // A while (1) loop lets gcc load 0xFF once before the loop, which the original doesn't do.
loop:
    val = list[i];
    if (val == D_801A7630_VALUE_FF) {
        list[i] = newVal;
        return;
    }
    if ((val & ~D_801A7630_FLAG_80) == newVal) {
        return;
    }
    i++;
    goto loop;
}

D_801A75A0_Struct *func_801911DC(s32 arg0) {
    D_801A75A0_Struct *entry;
    s8 *list;
    s32 i;
    s32 value;
    s32 index;
    s32 parent;

    value = arg0 & 0xFFFF;
    if (value >= FUNC_801911DC_VALUE_FFF0) {
        value = ~value & FUNC_801911DC_MASK_3;
        if (value == 0) {
            value = D_801A75A0->unk14;
        } else if (value == 1) {
            value = D_801A75A0->unk16;
        } else {
            // The match needs the list read as signed bytes, here and below.
            list = (s8 *)D_801A75B0;
            i = 0;
            parent = D_801A75A0->unk16;
            // Both loops use goto because gcc loads -1 only once, before the loop, in a while (1) loop.
        search:
            index = list[i];
            if (index == -1) {
                goto missing;
            }
            // The match needs the byte offset added first; indexing unk90 swaps the operands.
            entry = GET_OFFSET(D_801A75A0_Struct, D_801A758C->unk90, (index & 0x7F) * sizeof(D_801A75A0_Struct));
            i++;
            if (entry->unk12 != parent) {
                goto search;
            }
            if (value == 2) {
                value = entry->unk14;
            } else {
                value = entry->unk16;
            }
        }
    } else if (arg0 & FUNC_801911DC_FLAG_4000) {
        value = arg0 & FUNC_801911DC_MASK_3FFF;
        value += D_801A75A0->unk18.bytes[3];
    }
    list = (s8 *)D_801A75B0;
    i = 0;
find:
    index = list[i];
    if (index == -1) {
        goto missing;
    }
    entry = GET_OFFSET(D_801A75A0_Struct, D_801A758C->unk90, (index & 0x7F) * sizeof(D_801A75A0_Struct));
    i++;
    if (entry->unk12 == value) {
        goto done;
    }
    goto find;
missing:
    entry = D_801A758C->unk90;
done:
    return entry;
}

static D_801A7730_Struct *func_80191324(void) {
    s32 offset;
    func_80191324_value value;
    u8 *list;

    /**
     * The match needs offset to count bytes, set before the other two locals; with an index, the code differs.
     * It also needs the pointer added first; GET_OFFSET swaps the operands.
     */
    offset = sizeof(D_801A7F30[0]);
    value.word = D_801A75A0->unk12;
    list = (u8 *)D_801A7F30;
    for (; offset < (s32)sizeof(D_801A7F30); offset += sizeof(D_801A7F30[0])) {
        if (*(u16 *)&list[offset] == value.word) {
            goto found;
        }
    }
    offset = sizeof(D_801A7F30[0]);
    while (1) {
        if (*(u16 *)&list[offset] == 0) {
            break;
        }
        offset += sizeof(D_801A7F30[0]);
        if (offset >= (s32)sizeof(D_801A7F30)) {
            offset = sizeof(D_801A7F30) - sizeof(D_801A7F30[0]);
            break;
        }
    }
    *(u16 *)&list[offset] = D_801A75A0->unk12;
found:
    offset *= sizeof(D_801A7730_Struct) / sizeof(D_801A7F30[0]);
    value.matrix = D_801A7730;
    return GET_OFFSET(D_801A7730_Struct, value.matrix, offset);
}

static D_801A7730_Struct *func_801913B4(s32 arg0) {
    func_801913B4_value value;
    s32 offset;
    s32 unk12;

    unk12 = func_801911DC(arg0)->unk12;
    /**
     * The match needs offset to count bytes and to be set before the list; with an index, the code differs.
     * It also needs the pointer added first; GET_OFFSET swaps the operands.
     */
    for (offset = 0, value.list = (u8 *)D_801A7F30; offset < (s32)sizeof(D_801A7F30);
         offset += sizeof(D_801A7F30[0])) {
        if (*(u16 *)&value.list[offset] == unk12) {
            goto found;
        }
    }
    offset = 0;
found:
    offset *= sizeof(D_801A7730_Struct) / sizeof(D_801A7F30[0]);
    // The match needs the address in value first; passing D_801A7730 to GET_OFFSET changes the registers.
    value.matrix = D_801A7730;
    value.matrix = GET_OFFSET(D_801A7730_Struct, value.matrix, offset);
    if (value.matrix->parts.unk12 != 0) {
        SetGeomScreen(value.matrix->parts.unk12);
    } else {
        SetGeomScreen(D_800FA500);
    }
    return value.matrix;
}

MATRIX *func_80191440(SVECTOR *arg0, s32 arg1) {
    func_801999CC_view *view;
    func_80191440_matrix x;
    MATRIX *y;
    MATRIX *z;
    D_801A7584_Struct_Unk20 *last;
    s32 *src;
    s32 i;

    if (arg1 != 0) {
        src = D_801A80F0[0].words;
        x.words = D_801A7584->unkA0.words;
        last = &((func_801999CC_view *)D_801A7584)->unkC0[1];
        // The match needs src and x walked, and both matrices of unkC0 reached from the second one.
        for (i = 0; i < FUNC_80191440_COUNT; i++, x.words++) {
            last[0].wordArray[i] = last[-1].wordArray[i] = *x.words = *src++;
        }
        view = (func_801999CC_view *)D_801A7584;
        x.mtx = &D_801A7584->unkA0.mtx;
        RotMatrixX(arg0->vx, x.mtx);
        y = &view->unkC0[0].mtx;
        RotMatrixY(arg0->vy, y);
        z = &view->unkC0[1].mtx;
        RotMatrixZ(arg0->vz, z);
        switch (arg1) {
        case 2:
            MulMatrix2(x.mtx, z);
            MulMatrix(z, y);
            return z;
        case 1:
            MulMatrix2(z, x.mtx);
            MulMatrix0(x.mtx, y, z);
            return z;
        case 3:
            RotMatrixYXZ(arg0, &((func_801999CC_view *)D_801A7584)->unkC0[1].mtx);
            break;
        default:
            // The callers pass 0, 1, the top four bits of D_801A7588->unk4A (0 to 15) or a halfword from the
            // script at D_801A75A4, so nothing in the code rules this path out.
            return; // the match needs the bare return: the original sets no return value here
        }
    } else {
        RotMatrix(arg0, &((func_801999CC_view *)D_801A7584)->unkC0[1].mtx);
    }
    return &((func_801999CC_view *)D_801A7584)->unkC0[1].mtx;
}

static void func_801915C0(MATRIX *arg0, MATRIX *arg1) {
    // The match needs the copy done two words at a time; assigning the struct moves four at a time.
    s32 *dst = (s32 *)arg0;
    s32 *src = (s32 *)arg1;
    s32 first;
    s32 second;

    first = src[0];
    second = src[1];
    dst[0] = first;
    dst[1] = second;
    first = src[2];
    second = src[3];
    dst[2] = first;
    dst[3] = second;
    first = src[4];
    second = src[5];
    dst[4] = first;
    dst[5] = second;
    first = src[6];
    second = src[7];
    dst[6] = first;
    dst[7] = second;
}

static void *func_80191604(s32 arg0) {
    u8 *ret;

    ret = D_801A758C->unk74.ptr;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801A758C->unk74.ptr = ret + arg0;
    return ret;
}

static void func_80191638(void) {
    s32 value;

    value = D_801A758C->unk74.word - D_801A7584->unkF0.fields.unk0.word;
    if (value & 3) {
        value += 4;
        value &= ~3;
    }
    D_801A758C->unk74.word = value;
}

#ifdef NON_MATCHING
s32 func_80191674(s32 arg0) {
    s32 value = rand();

    if (value & 1) {
        return -((u32)(value * arg0) >> 15);
    }
    return (u32)(value * arg0) >> 15;
}
#else
INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80191674);
#endif

#ifdef NON_MATCHING
s32 func_801916CC(s32 arg0) {
    return (u32)(rand() * arg0) >> 15;
}
#else
INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801916CC);
#endif

static s32 *func_801916FC(s32 arg0) {
    u8 *ptr; // The match needs one pointer for all three steps, which is why it is cast.
    s32 *table;

    ptr = &D_801A758C->unkAC[arg0];
    ptr = (u8 *)D_801A7020[*ptr];
    table = (s32 *)(ptr + ((D_801A7020_Struct *)ptr)->unkC);
    ptr = (u8 *)&table[arg0 + 1];
    return GET_OFFSET(s32, table, *(s32 *)ptr);
}

void func_80191748(void) {
    func_801A0308_block *block = (func_801A0308_block *)D_801A7584->unkF0.fields.unk0.word;
    D_801A75A0_Struct_UnkBC_Struct_Unk40 *mesh;
    func_80191748_tint *tint;
    struct EffectAttachment *attach;
    EffectMesh *tintMesh;
    D_801A7584_Struct *work;
    u32 *ot;
    u16 value;
    DRAWENV *source;
    DR_ENV *prim;
    DR_ENV *prim2;
    func_801A0308_block_Unk50 *env;
    s32 i;

    D_801A7584->unkD0.words[5] = (s32)block->unk8;
    mesh = &block->unk10;
    mesh->arg.unk14 = D_801A7584->unkD0.halves[0] - 96;
    mesh->arg.unk16 = D_801A7584->unkD0.halves[1] - 128;
    mesh->words[6] = (256 << 16) | 192;
    mesh->arg.unk1C.word = 0x808080;
    mesh->words[10] = 0;
    mesh->arg.unk24 = 0;
    mesh->arg.unk20 = -1;
    mesh->arg.unk10 = -1;
    D_801A7584->unkD0.words[6] = (s32)func_801913B4(0);
    source = &D_800FA508[(D_800E3F78 + 1) & 1];
    // Only the first seven words of the DRAWENV are copied.
    env = &block->unk50;
    env->words[0] = ((s32 *)source)[0];
    env->words[1] = ((s32 *)source)[1];
    env->words[2] = ((s32 *)source)[2];
    env->words[3] = ((s32 *)source)[3];
    env->words[4] = ((s32 *)source)[4];
    env->words[5] = ((s32 *)source)[5];
    env->words[6] = ((s32 *)source)[6];
    env->words[0] = D_801A7584->unkD0.words[1];
    env->words[1] = (256 << 16) | 192;
    value = D_801A7584->unkD0.halves[2] + 96;
    block->unk50.env.ofs[0] = value - D_801A7584->unkD0.halves[0];
    value = D_801A7584->unkD0.halves[3] + 128;
    block->unk50.env.ofs[1] = value - D_801A7584->unkD0.halves[1];
    env->env.isbg = 1;
    prim = &block->unk50.env.dr_env;
    SetDrawEnv(prim, &env->env);
    prim2 = &block->unkAC;
    SetDrawEnv(prim2, source);
    work = D_801A7584;
    ot = (u32 *)block->unk4;
    work->unkD0.words[4] = (s32)ot;
    if (ot != NULL) {
        ClearOTagR(ot, 4096);
        AddPrim((u32 *)D_801A7584->unkD0.words[4] + 16, prim2);
        tint = (func_80191748_tint *)&D_800EF738[2];
        for (i = 0; i < FUNC_80191748_COUNT; i++) {
            tintMesh = &tint->unk4;
            attach = &tint->unk14;
            func_800BC420(attach);
            func_800BD1B4(attach, (MATRIX *)D_801A7584->unkD0.words[6]);
            tint++;
            D_801A7584->unkD0.words[5] = func_800BB1B4(tintMesh, &mesh->arg, (u32 *)D_801A7584->unkD0.words[4], 4,
                                                       D_801A7584->unkD0.words[5]);
        }
        AddPrim((u32 *)D_801A7584->unkD0.words[4] + 4080, prim);
        AddPrims(D_801A7588->unk38 + 960, prim, prim2);
    }
    work = D_801A7584;
    ot = (u32 *)block->unk0;
    work->unkD0.words[4] = (s32)ot;
    if (ot != NULL) {
        ClearOTagR(ot, 1024);
        AddPrim((u32 *)D_801A7584->unkD0.words[4] + 16, prim2);
        tint = (func_80191748_tint *)D_800EF738;
        for (i = 0; i < FUNC_80191748_COUNT; i++) {
            tintMesh = &tint->unk4;
            attach = &tint->unk14;
            func_800BC420(attach);
            func_800BD1B4(attach, (MATRIX *)D_801A7584->unkD0.words[6]);
            tint++;
            D_801A7584->unkD0.words[5] = func_800BB1B4(tintMesh, &mesh->arg, (u32 *)D_801A7584->unkD0.words[4], 6,
                                                       D_801A7584->unkD0.words[5]);
        }
        AddPrim((u32 *)D_801A7584->unkD0.words[4] + 1008, prim);
        AddPrims(D_801A7588->unk38 + 960, prim, prim2);
    }
}

void func_80191A98(void) {
}

void func_80191AA0(void) {
}

void func_80191AA8(void) {
}

D_801A75A0_Struct_UnkD0 *func_80191AB0(s32 arg0) {
    u8 *ptr; // The match needs one pointer for all three steps, which is why it is cast.
    s32 *table;

    ptr = &D_801A758C->unkAC[arg0];
    ptr = (u8 *)D_801A7020[*ptr];
    table = (s32 *)(ptr + ((D_801A7020_Struct *)ptr)->unkC);
    D_801A7584->unkF0.fields.unkC.wordPtr = table;
    ptr = (u8 *)&table[arg0 + 1];
    return GET_OFFSET(D_801A75A0_Struct_UnkD0, table, *(s32 *)ptr);
}

#ifdef NON_MATCHING
void func_80191B00(s32 arg0) {
    D_801A75A0_Struct_UnkD0 *records;
    s32 *table;
    s32 offset;

    D_801A75A0->unkCC = (D_801A75A0->unkCC & FUNC_80191B00_MASK_2FFFFFF) | FUNC_80191B00_VALUE_2C000000;
    if (!(arg0 & FUNC_80191B00_FLAG_8000)) {
        records = func_80191AB0(arg0);
        offset = records->unk0;
        D_801A75A0->unkCA &= ~D_801A75A0_STRUCT_UNKCA_FLAG_8000;
    } else {
        records = func_80191AB0((arg0 & FUNC_80191B00_MASK_7F00) >> 8);
        offset = records[arg0 & FUNC_80191B00_MASK_FF].unk0;
        D_801A75A0->unkCA |= D_801A75A0_STRUCT_UNKCA_FLAG_8000;
    }
    table = D_801A7584->unkF0.fields.unkC.wordPtr;
    D_801A75A0->unkD0 = records;
    D_801A75A0->unkD4 = records;
    D_801A75A0->unkE4 = table;
    D_801A75A0->unkDC = D_801A75A0->unkCA;
    D_801A75A0->unkD8 = GET_OFFSET(s32, table, offset);
    func_80191188(5);
}
#else
INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80191B00);
#endif

RECT *func_80191C0C(void) {
    D_801A7594_Struct *p = D_801A7594;
    RECT *rect = D_801A81F0;

    rect += p->unk40.parts.unk3++ & 0xF;
    return rect;
}

static s32 func_80191C38(RECT *arg0, u16 *arg1) {
    if (D_801A758C->unkD2 < FUNC_80191C38_COUNT) {
        D_801A758C->unkD2++;
        func_800BB024(arg0, arg1);
        return 0;
    }
    return 1;
}

static void func_80191C80(u16 *arg0, s32 arg1, s32 arg2) {
    D_801A7594_Struct *p = D_801A7594;
    RECT *rect = D_801A81F0;
    s32 value;
    s32 x;
    s32 y;
    s32 part; // The match needs one variable for both parts of arg1.

    rect += p->unk40.parts.unk3++ & 0xF;
    value = D_801A7594->unk1C; // The match needs D_801A7594 loaded again here instead of using p.
    x = (value & 0x3F) << 4;
    y = (value & 0x7FC0) >> 6;
    part = arg1 & 0xFF;
    x += part;
    part = (arg1 & 0x1F00) >> 8;
    y += part;
    rect->x = x;
    rect->y = y;
    rect->w = arg2;
    rect->h = 1;
    func_800BB024(rect, arg0);
}

static void func_80191D0C(u16 *arg0, s32 arg1) {
    func_80191C80(arg0, arg1, 0x100);
}

static void func_80191D2C(s32 arg0) {
    D_801A758C_Struct_Unk9C *entry;
    s32 *ptr; // The match needs the same variable for the D_801A7020 entry and the table entry.
    s32 *table;
    s32 value; // The match needs this reused for the table entry and the first part of unk4.
    s32 part; // The match needs this reused for the index and the second part of unk4.
    s16 y;

    part = D_801A758C->unkA4[arg0] & 0x7F;
    D_801A7584->unkF0.fields.unk8 = D_801A758C->unkA4[arg0] & D_801A758C_STRUCT_UNKA4_FLAG_80;
    ptr = (s32 *)D_801A7020[part];
    // The match needs the pointer added first; GET_OFFSET swaps the operands.
    table = (s32 *)((u8 *)ptr + ((D_801A7020_Struct *)ptr)->unk14);
    ptr = &table[arg0];
    value = *ptr;
    D_801A7584->unkF0.fields.unkC.halfPtr = GET_OFFSET(u16, table, (value & 0xFFFFFF));
    // The match needs the byte offset added first; indexing unk98 swaps the operands.
    entry = GET_OFFSET(D_801A758C_Struct_Unk9C, D_801A758C->unk98, arg0 * sizeof(D_801A758C_Struct_Unk9C));
    D_801A7584->unkF0.fields.unk0.structPtr = entry;
    value = (entry->unk0 & 0xFC0) >> 6;
    y = entry->unk2 & D_801A758C_STRUCT_UNK9C_UNK2_FLAG_100;
    y >>= 4;
    part = y;
    D_801A7584->unkF0.fields.unk4 =
        (D_801A75A0->unk8C.pad & 0x60) | value | part | D_801A7584->unkF0.fields.unk8;
}

static void func_80191DF0(s32 arg0) {
    s32 *ptr; // The match needs the same variable for the D_801A7020 entry and the table entry.
    s32 *table;
    s32 value;

    value = D_801A758C->unkA8[arg0];
    ptr = (s32 *)D_801A7020[value];
    // The match needs the pointer added first; GET_OFFSET swaps the operands.
    table = (s32 *)((u8 *)ptr + ((D_801A7020_Struct *)ptr)->unk8);
    ptr = &table[arg0];
    value = *ptr;
    D_801A7584->unkF0.fields.unkC.halfPtr = GET_OFFSET(u16, table, value);
    // The match needs the byte offset added first; indexing unk9C swaps the operands.
    D_801A7584->unkF0.fields.unk0.structPtr =
        GET_OFFSET(D_801A758C_Struct_Unk9C, D_801A758C->unk9C, arg0 * sizeof(D_801A758C_Struct_Unk9C));
}

static void func_80191E5C(s32 arg0) {
    D_801A758C_Struct_Unk9C *entry;
    s32 flag;
    s32 x;
    s16 y;

    flag = D_801A758C->unkA4[arg0] & D_801A758C_STRUCT_UNKA4_FLAG_80;
    // The match needs the byte offset added first; indexing unk98 swaps the operands.
    entry = GET_OFFSET(D_801A758C_Struct_Unk9C, D_801A758C->unk98, arg0 * sizeof(D_801A758C_Struct_Unk9C));
    x = (entry->unk0 & 0xFC0) >> 6;
    y = entry->unk2 & D_801A758C_STRUCT_UNK9C_UNK2_FLAG_100;
    y >>= 4;
    D_801A7584->unkF0.fields.unkC.word = (D_801A75A0->unk8C.pad & 0x60) | flag | x | y;
    D_801A7584->unkF0.fields.unk8 = 0;
}

static s32 func_80191ED4(s32 arg0) {
    return ((D_801A758C->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801A758C->unk9C[arg0].unk2 & 0x1FF) << 6);
}

void func_80191F0C(s32 arg0) {
    D_801A758C_Struct_Unk9C *entry;
    s32 window;
    s32 value; // The match needs this reused for each part instead of one expression.

    func_80191D2C(arg0);
    entry = D_801A7584->unkF0.fields.unk0.structPtr;
    window = entry->unk0 & 0x38;
    window <<= 7;
    value = entry->unk2 & 0xF8;
    value <<= 12;
    window |= value;
    value = entry->unk4;
    if (D_801A7584->unkF0.fields.unk8 & D_801A7584_STRUCT_UNKF8_FLAG_80) {
        value *= 2;
    }
    value = ((~value + 1) & 0xF8) >> 3;
    window |= value;
    value = ((~entry->unk6 + 1) & 0xF8) << 2;
    window |= value;
    D_801A7584->unkF0.fields.unk8 = window | 0xE2000000; // GP0(E2h), the GPU's texture window command
}

static void func_80191FAC(s32 arg0, s32 arg1, s32 arg2) {
    s32 count;
    s16 *src;
    u16 *dst;
    s32 color;
    s32 red;
    s32 green;
    s32 blue;

    // The match needs both pointers loaded in each branch; loading them once after it drops the test.
    if (D_801A7584->unkF0.pointers.unk4 == 256) {
        count = 256;
        src = D_801A7584->unkF0.pointers.unk0;
        dst = D_801A7584->unkF0.pointers.unk8;
    } else {
        count = D_801A7584->unkF0.pointers.unk4;
        src = D_801A7584->unkF0.pointers.unk0;
        dst = D_801A7584->unkF0.pointers.unk8;
    }
    red = arg0;
    if (red >= 32) {
        red = 31;
    }
    green = arg1;
    if (green >= 32) {
        green = 31;
    }
    blue = arg2;
    green <<= 5;
    if (blue >= 32) {
        blue = 31;
    }
    blue <<= 10;
    // The match needs the loop to count down, and the parameters reused for the three parts of the result.
    for (; count > 0; count--) {
        color = *src;
        arg0 = (color & 0x1F) + red;
        if (arg0 >= 0x20) {
            arg0 = 0x1F;
        } else if (arg0 < 0) {
            arg0 = 0;
        }
        arg1 = (color & 0x3E0) + green;
        if (arg1 >= 0x3E0) {
            arg1 = 0x3E0;
        } else if (arg1 < 0x20) {
            arg1 = 0;
        }
        arg2 = (color & 0x7C00) + blue;
        if (arg2 >= 0x7C00) {
            arg2 = 0x7C00;
        } else if (arg2 < 0x400) {
            arg2 = 0;
        }
        color &= FUNC_80191FAC_FLAG_8000;
        color |= arg0 | arg1 | arg2;
        *dst = color;
        src++;
        dst++;
    }
    if (D_801A7584->unkF0.pointers.unk4 == 256) {
        func_80191D0C(D_801A7584->unkF0.pointers.unk8, D_801A7584->unkF0.pointers.unkC);
    } else {
        func_80191C80(D_801A7584->unkF0.pointers.unk8, D_801A7584->unkF0.pointers.unkC,
                      D_801A7584->unkF0.pointers.unk4);
    }
}

void func_8019210C(void) {
    u32 color = D_801A7584->unkF0.fields.unk0.word;
    s32 red = color & 0xFF;
    s32 green = (s32)(color & 0xFF00) >> 8; // the match needs the cast for a signed shift
    s32 blue = (color >> 16) & 0xFF;

    color &= 0xFF000000;
    red = red * D_801A7584->unkF0.fields.unk4 / 256;
    if (red > 0xFF) {
        red = 0xFF;
    } else if (red <= 0) {
        red = 0;
    }
    green = green * D_801A7584->unkF0.fields.unk4 / 256;
    if (green > 0xFF) {
        green = 0xFF;
    } else if (green <= 0) {
        green = 0;
    }
    blue = blue * D_801A7584->unkF0.fields.unk4 / 256;
    if (blue > 0xFF) {
        blue = 0xFF;
    } else if (blue <= 0) {
        blue = 0;
    }
    green <<= 8;
    blue <<= 16;
    D_801A7584->unkF0.fields.unkC.word = red | green | blue | color;
}

void func_8019222C(void) {
    u32 color;
    s32 red;
    s32 green;
    s32 blue;

    if (D_801A7584->unkF0.fields.unk4 >= 256) {
        D_801A7584->unkF0.fields.unk4 = 256;
    }
    if (D_801A7584->unkF0.fields.unk4 < 0) {
        D_801A7584->unkF0.fields.unk4 = 0;
    }
    color = D_801A7584->unkF0.fields.unk0.word;
    red = color & 0xFF;
    green = (s32)(color & 0xFF00) >> 8; // the match needs the cast for a signed shift
    blue = (color >> 16) & 0xFF;
    color &= 0xFF000000;
    red = red * D_801A7584->unkF0.fields.unk4 / 256;
    if (red > 0xFF) {
        red = 0xFF;
    } else if (red <= 0) {
        red = 0;
    }
    green = green * D_801A7584->unkF0.fields.unk4 / 256;
    if (green > 0xFF) {
        green = 0xFF;
    } else if (green <= 0) {
        green = 0;
    }
    blue = blue * D_801A7584->unkF0.fields.unk4 / 256;
    if (blue > 0xFF) {
        blue = 0xFF;
    } else if (blue <= 0) {
        blue = 0;
    }
    green <<= 8;
    blue <<= 16;
    D_801A7584->unkF0.fields.unkC.word = red | green | blue | color;
}

#ifdef NON_MATCHING
static u32 func_80192388(u32 arg0, s32 arg1) {
    SVECTOR color;

    color.vx = arg0 & 0xFF;
    color.vy = (arg0 >> 8) & 0xFF;
    color.vz = (arg0 >> 16) & 0xFF;
    gte_lddp(arg1 << 4);
    gte_ldsv(&color);
    gte_gpf1();
    gte_stsv(&color);
    return (color.vx & 0xFF) | ((color.vy & 0xFF) << 8) | ((color.vz & 0xFF) << 16) | (arg0 & 0xFF000000);
}
#else
INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80192388);
#endif

static void func_8019240C(void) {
    s32 red = D_801A7584->unkF0.fields.unk0.word;
    s32 green;
    s32 blue;

    if (red > 0xFF) {
        red = 0xFF;
    } else if (red < 0) {
        red = 0;
    }
    green = D_801A7584->unkF0.fields.unk4;
    if (green > 0xFF) {
        green = 0xFF;
    } else if (green < 0) {
        green = 0;
    }
    blue = D_801A7584->unkF0.fields.unk8;
    if (blue > 0xFF) {
        blue = 0xFF;
    } else if (blue < 0) {
        blue = 0;
    }
    D_801A7584->unkF0.fields.unk0.word = red;
    D_801A7584->unkF0.fields.unk4 = green;
    D_801A7584->unkF0.fields.unk8 = blue;
    D_801A7584->unkF0.fields.unkC.word = red | (green << 8) | (blue << 16);
}

void func_801924D4(void) {
}

static s32 func_801924DC(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 dx = arg2 - arg0;
    s32 dy = arg3 - arg1;

    D_801A7584->unkF0.fields.unkC.word = SquareRoot0(dy * dy + dx * dx);
    return ratan2(dx, dy) & 0xFFF;
}

MATRIX *func_80192540(struct EffectAttachment *arg0, s32 arg1, s32 arg2, MATRIX *arg3) {
    D_801A7584_Struct *scratch = D_801A7584;
    EffectMesh *mesh;
    EffectSkeleton *skeleton;
    EffectJoint *joints;
    EffectJoint *joint;
    EffectJoint *other;

    mesh = arg0->mesh;
    scratch->unkC0.words[0] = 0;
    skeleton = mesh->skeleton;
    joints = skeleton->joints;
    if (arg1 >= EFFECT_SKELETON_UNK_F0) {
        arg1 = skeleton->unk004[arg1 - EFFECT_SKELETON_UNK_F0];
        arg1 &= ~EFFECT_SKELETON_FLAG_80;
    }
    joint = &joints[arg1];
    if (joint->unk000 >= 0) {
        other = &joints[joint->unk000];
        scratch->unkC0.sv.vz = (other->unk002 * arg2) >> 12;
    } else {
        scratch->unkC0.sv.vz = 0;
    }
    CompMatrix(arg3, &joint->mtx, &D_801A7584->unkD0.mtx);
    SetRotMatrix(&D_801A7584->unkD0.mtx);
    SetTransMatrix(&D_801A7584->unkD0.mtx);
    RotTrans(&D_801A7584->unkC0.sv, &D_801A7584->unkF0.vec, &D_801A7584->unkF0.vec.pad);
    return &D_801A7584->unkD0.mtx;
}

void func_80192630(SVECTOR *arg0, SVECTOR *arg1, MATRIX *arg2) {
    VECTOR *axis; // the original never sets it, and nothing calls this function
    VECTOR *axes = ((func_80192630_view *)D_801A7584)->unkD0;

    axes[3].vx = arg1->vx - arg0->vx;
    axes[3].vy = arg1->vy - arg0->vy;
    axes[3].vz = arg1->vz - arg0->vz;
    SquareRoot0(VectorNormal(&axes[3], &axes[3]));
    axis[1].vz = -axes[3].vx;
    axis[1].vy = 0;
    axis[1].vx = axes[3].vz;
    VectorNormal(&axes[1], &axes[1]);
    OuterProduct12(&axes[3], &axes[1], &axes[2]);
    VectorNormal(&axes[2], &axes[2]);
    arg2->m[0][0] = axes[1].vx;
    arg2->m[0][1] = axes[1].vy;
    arg2->m[0][2] = axes[1].vz;
    arg2->m[1][0] = axes[2].vx;
    arg2->m[1][1] = axes[2].vy;
    arg2->m[1][2] = axes[2].vz;
    arg2->m[2][0] = axes[3].vx;
    arg2->m[2][1] = axes[3].vy;
    arg2->m[2][2] = axes[3].vz;
    axes[0].vx = -arg0->vx;
    axes[0].vy = -arg0->vy;
    axes[0].vz = -arg0->vz;
    ApplyMatrixLV(arg2, &axes[0], (VECTOR *)arg2->t);
}

s32 func_801927C4(VECTOR *arg0, MATRIX *arg1) {
    s32 ret;
    s32 x = arg0->vx;
    s32 y = arg0->vy;
    s32 z = arg0->vz;
    VECTOR *axes = ((func_801927C4_view *)D_801A7584)->unkD0;

    while (ABS(x) > FUNC_801927C4_MAX || ABS(y) > FUNC_801927C4_MAX || ABS(z) > FUNC_801927C4_MAX) {
        x = (x & 1) + x / 2;
        y = (y & 1) + y / 2;
        z = (z & 1) + z / 2;
    }
    axes[2].vx = x;
    axes[2].vy = y;
    axes[2].vz = z;
    SquareRoot0(VectorNormal(&axes[2], &axes[2]));
    axes[0].vx = axes[2].vz;
    axes[0].vy = 0;
    axes[0].vz = -axes[2].vx;
    VectorNormal(&axes[0], &axes[0]);
    OuterProduct12(&axes[2], &axes[0], &axes[1]);
    VectorNormal(&axes[1], &axes[1]);
    arg1->m[0][0] = axes[0].vx;
    arg1->m[0][1] = axes[0].vy;
    arg1->m[0][2] = axes[0].vz;
    arg1->m[1][0] = axes[1].vx;
    arg1->m[1][1] = axes[1].vy;
    arg1->m[1][2] = axes[1].vz;
    arg1->m[2][0] = axes[2].vx;
    arg1->m[2][1] = axes[2].vy;
    arg1->m[2][2] = axes[2].vz;
    return ret; // The original returns $s3 without setting it. Making this void or setting ret breaks the match.
}

s32 func_80192970(SVECTOR *arg0, SVECTOR *arg1, MATRIX *arg2) {
    s32 ret;

    D_801A7584->unkF0.vec.vx = arg1->vx - arg0->vx;
    D_801A7584->unkF0.vec.vy = arg1->vy - arg0->vy;
    D_801A7584->unkF0.vec.vz = arg1->vz - arg0->vz;
    ret = func_801927C4(&D_801A7584->unkF0.vec, arg2);
    D_801A7584->unkF0.vec.vx = -arg0->vx;
    D_801A7584->unkF0.vec.vy = -arg0->vy;
    D_801A7584->unkF0.vec.vz = -arg0->vz;
    // The translation words of the matrix are the first three words of a VECTOR.
    ApplyMatrixLV(arg2, &D_801A7584->unkF0.vec, (VECTOR *)arg2->t);
    return ret;
}

static s32 func_80192A30(SVECTOR *arg0, SVECTOR *arg1, MATRIX *arg2) {
    s32 angle;
    s32 ret;

    D_801A7584->unkF0.vec.vx = arg1->vx - arg0->vx;
    D_801A7584->unkF0.vec.vy = arg1->vy - arg0->vy;
    D_801A7584->unkF0.vec.vz = arg1->vz - arg0->vz;
    angle = (func_801924DC(arg0->vx, arg0->vz, arg1->vx, arg1->vz) + 0x400) & 0xFFF;
    // Both negations below are written as a ones' complement plus one because a minus sign compiles to negu, not the
    // original's nor and addiu.
    if (angle < 0x800) {
        D_801A7584->unkF0.vec.vy = ~D_801A7584->unkF0.vec.vy + 1;
    }
    D_801A7584->unkF0.vec.vz = ~D_801A7584->unkF0.vec.vz + 1;
    ret = 0;
    angle = func_801924DC(arg0->vy, arg0->vz, arg1->vy, arg1->vz);
    // The match needs two ifs; with && gcc merges the two comparisons into one.
    if (angle > 0x400) {
        if (angle < 0xC00) {
            ret = -1;
        }
    }
    func_801927C4(&D_801A7584->unkF0.vec, arg2);
    return ret;
}

void func_80192B60(RECT *arg0, u16 *arg1) {
    RECT *rect = &D_801A8470[D_801A846E & (D_801A8470_COUNT - 1)];

    rect->x = arg0->x;
    rect->y = arg0->y;
    rect->w = arg0->w;
    rect->h = arg0->h;
    func_800BB024(rect, arg1);
    D_801A846E++;
}

void func_80192BDC(RECT *arg0, u16 *arg1) {
    RECT *rect = &D_801A8470[D_801A846E & (D_801A8470_COUNT - 1)];

    rect->x = arg0->x;
    rect->y = arg0->y;
    rect->w = arg0->w;
    rect->h = arg0->h;
    func_800BB0DC(rect, arg1);
    D_801A846E++;
}

void func_80192C58(RECT *arg0, s16 arg1, s16 arg2) {
    RECT *rect = &D_801A8470[D_801A846E & (D_801A8470_COUNT - 1)];

    rect->x = arg0->x;
    rect->y = arg0->y;
    rect->w = arg0->w;
    rect->h = arg0->h;
    func_800BB140(rect, arg1, arg2);
    D_801A846E++;
}

void func_80192CDC(void) {
}

static void func_80192CE4(void) {
    D_801A7730_Struct *entry = func_801913B4(D_801A75A0->unk9C);

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801A75A0->unk94);
    gte_rt();
    gte_mvlvtr();
}

static void func_80192D90(void) {
    D_801A7730_Struct *entry = func_801913B4(D_801A75A0->unk9C);
    func_8019319C_view *view;
    D_801A7730_Struct *matrix;

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801A75A0->unk94);
    gte_rt();
    gte_mvlvtr();
    view = (func_8019319C_view *)D_801A7584;
    view->vector.unkD4.vx = D_801A75A0->unk8C.vx << 4;
    view->vector.unkD4.vy = D_801A75A0->unk8C.vy << 4;
    view->vector.unkD4.vz = D_801A75A0->unk8C.vz << 4;
    matrix = &view->matrix.unkE0;
    matrix->words[0] = entry->words[0];
    matrix->words[1] = entry->words[1];
    matrix->words[2] = entry->words[2];
    matrix->words[3] = entry->words[3];
    matrix->words[4] = entry->words[4];
    matrix->mtx.t[0] = entry->mtx.t[0];
    matrix->mtx.t[1] = entry->mtx.t[1];
    matrix->mtx.t[2] = entry->mtx.t[2];
    ScaleMatrix(&matrix->mtx, &view->vector.unkD4);
    gte_SetRotMatrix(&matrix->mtx);
}

void func_80192EFC(void) {
    D_801A7730_Struct *entry = func_801913B4(D_801A75A0->unk9C);
    D_801A7584_Struct *unk5C;
    D_801A80F0_Struct *matrix;

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801A75A0->unk94);
    gte_rt();
    gte_mvlvtr();
    unk5C = D_801A7584;
    // The matrix copied below overwrites these three words.
    unk5C->unkD0.words[1] = unk5C->unkF0.vec.vx;
    unk5C->unkD0.words[2] = unk5C->unkF0.vec.vy;
    unk5C->unkD0.words[3] = unk5C->unkF0.vec.vz;
    matrix = &unk5C->unkD0;
    matrix->words[0] = entry->words[0];
    matrix->words[1] = entry->words[1];
    matrix->words[2] = entry->words[2];
    matrix->words[3] = entry->words[3];
    matrix->words[4] = entry->words[4];
    matrix->mtx.t[0] = entry->mtx.t[0];
    matrix->mtx.t[1] = entry->mtx.t[1];
    matrix->mtx.t[2] = entry->mtx.t[2];
    ScaleMatrix(&matrix->mtx, &unk5C->unkF0.vec);
}

static void func_80193030(void) {
    D_801A7730_Struct *entry = func_801913B4(D_801A75A0->unk9C);
    func_8019319C_view *view;
    D_801A7730_Struct *matrix;

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801A76B0.sv[0]);
    gte_rt();
    gte_mvlvtr();
    view = (func_8019319C_view *)D_801A7584;
    view->vector.unkD4.vx = D_801A75A0->unk8C.vx << 4;
    view->vector.unkD4.vy = D_801A75A0->unk8C.vy << 4;
    view->vector.unkD4.vz = D_801A75A0->unk8C.vz << 4;
    matrix = &view->matrix.unkE0;
    matrix->words[0] = entry->words[0];
    matrix->words[1] = entry->words[1];
    matrix->words[2] = entry->words[2];
    matrix->words[3] = entry->words[3];
    matrix->words[4] = entry->words[4];
    matrix->mtx.t[0] = entry->mtx.t[0];
    matrix->mtx.t[1] = entry->mtx.t[1];
    matrix->mtx.t[2] = entry->mtx.t[2];
    ScaleMatrix(&matrix->mtx, &view->vector.unkD4);
    gte_SetRotMatrix(&matrix->mtx);
}

void func_8019319C(SVECTOR *arg0, s32 arg1) {
    D_801A7730_Struct *entry = func_801913B4(D_801A75A0->unk9C);
    func_8019319C_view *transView; // using view for the RotTrans call too swaps a register and breaks the match
    func_8019319C_view *view;
    D_801A7730_Struct *matrix;

    SetRotMatrix(&entry->mtx);
    SetTransMatrix(&entry->mtx);
    transView = (func_8019319C_view *)D_801A7584;
    RotTrans(arg0, (VECTOR *)transView->matrix.unkE0.mtx.t, &transView->vector.unkD4.vx);
    view = (func_8019319C_view *)D_801A7584;
    matrix = &view->matrix.unkE0;
    matrix->words[0] = entry->words[0];
    matrix->words[1] = entry->words[1];
    matrix->words[2] = entry->words[2];
    matrix->words[3] = entry->words[3];
    matrix->words[4] = entry->words[4];
    view->vector.unkD4.vx = view->vector.unkD4.vy = view->vector.unkD4.vz = arg1;
    ScaleMatrix(&matrix->mtx, &view->vector.unkD4);
}

void func_80193268(SVECTOR *arg0, SVECTOR *arg1, s32 arg2, s32 arg3) {
    D_801A7730_Struct *entry;
    func_801999CC_view *transView; // using view for the RotTrans call too swaps a register and breaks the match
    func_801999CC_view *view;

    func_80191440(arg1, arg3);
    entry = func_801913B4(D_801A75A0->unk9C);
    SetRotMatrix(&entry->mtx);
    SetTransMatrix(&entry->mtx);
    transView = (func_801999CC_view *)D_801A7584;
    // The translation words of the matrix are the first three words of a VECTOR.
    RotTrans(arg0, (VECTOR *)transView->unkC0[1].mtx.t, &transView->unkC0[0].vec.vx);
    MulMatrix2(&entry->mtx, &((func_801999CC_view *)D_801A7584)->unkC0[1].mtx);
    view = (func_801999CC_view *)D_801A7584;
    view->unkC0[0].vec.vx = view->unkC0[0].vec.vy = view->unkC0[0].vec.vz = arg2;
    ScaleMatrix(&view->unkC0[1].mtx, &view->unkC0[0].vec);
    SetRotMatrix(&((func_801999CC_view *)D_801A7584)->unkC0[1].mtx);
    SetTransMatrix(&((func_801999CC_view *)D_801A7584)->unkC0[1].mtx);
}

void func_8019333C(s32 arg0) {
    D_801A75A0_Struct *entry = func_801911DC(arg0);
    D_801A7730_Struct *matrix = func_801913B4(D_801A75A0->unk9C);

    gte_SetRotMatrix(&matrix->mtx);
    gte_SetTransMatrix(&matrix->mtx);
    gte_ldv0(&entry->unk94);
    gte_rt();
    gte_mvlvtr();
}

void func_801933E8(void) {
    D_801A7730_Struct *entry;

    D_801A75A8 = D_801A75A0->unkD8;
    D_801A7584->unk6C.word = *D_801A75A8++;
    D_801A7584->unk64.word = D_801A758C->unk7C;
    entry = func_801913B4(D_801A75A0->unk9C);
    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801A75A0->unk94);
    gte_rt();
    gte_mvlvtr();
}

void func_801934CC(void) {
    D_801A7730_Struct *entry = func_801913B4(D_801A75A0->unk9C);

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_func_801934CC();
    gte_rt();
    gte_mvlvtr();
}

// The match needs the goto here. With a loop, gcc loads the globals' addresses before it.
static void func_80193564(void) {
    s32 value; // The match needs this reused for the list entry, the flags and the function index.
    s32 x;
    s32 y;
    s32 z;

    D_801A7588->unk44 = 0;
next_entry:
    value = D_801A75B0[D_801A7588->unk44];
    if (value == D_801A75B0_VALUE_FF) {
        return;
    }
    if (D_801A7588->unk45 == 0 || value & D_801A75B0_FLAG_80) {
        D_801A7588->unk42 = value & ~D_801A75B0_FLAG_80;
        // The match needs the byte offset added first; indexing swaps the operands.
        D_801A75A0 = GET_OFFSET(D_801A75A0_Struct, D_801A758C->unk90,
                                D_801A7588->unk42 * sizeof(D_801A75A0_Struct));
        value = D_801A75A0->unk18.bytes[2];
        if (value & D_801A75A0_STRUCT_UNK1A_FLAG_1) {
            D_801A75A0->unk68.parts.unk0[0] += D_801A75A0->unk68.parts.unk18[0] << 12;
            D_801A75A0->unk68.parts.unk0[1] += D_801A75A0->unk68.parts.unk18[1] << 12;
            D_801A75A0->unk68.parts.unk0[2] += D_801A75A0->unk68.parts.unk18[2] << 12;
        }
        if (value & D_801A75A0_STRUCT_UNK1A_FLAG_8) {
            D_801A75A0->unk68.parts.unk0[3] += D_801A75A0->unk68.parts.unk18[3] << 12;
            D_801A75A0->unk68.parts.unk0[4] += D_801A75A0->unk68.parts.unk18[4] << 12;
            D_801A75A0->unk68.parts.unk0[5] += D_801A75A0->unk68.parts.unk18[5] << 12;
        }
        D_801A75A0->unk50[0].word += D_801A75A0->unk68.parts.unk0[0];
        D_801A75A0->unk50[1].word += D_801A75A0->unk68.parts.unk0[1];
        D_801A75A0->unk50[2].word += D_801A75A0->unk68.parts.unk0[2];
        D_801A75A0->unk50[3].word += D_801A75A0->unk68.parts.unk0[3];
        D_801A75A0->unk50[4].word += D_801A75A0->unk68.parts.unk0[4];
        D_801A75A0->unk50[5].word += D_801A75A0->unk68.parts.unk0[5];
        value = D_801A75A0->unk18.bytes[0];
        // The match needs all three read before the first is stored.
        x = D_801A75A0->unk50[0].half.unk2;
        y = D_801A75A0->unk50[1].half.unk2;
        z = D_801A75A0->unk50[2].half.unk2;
        D_801A75A0->unk8C.vx = x;
        D_801A75A0->unk8C.vy = y;
        D_801A75A0->unk8C.vz = z;
        D_801A3230[value]();
    }
    D_801A7588->unk44++;
    goto next_entry;
}

void func_80193758(void) {
    D_801A75A0_Struct *temp = D_801A75A0;
    s32 val52 = temp->unk50[0].half.unk2;
    s32 val56 = temp->unk50[1].half.unk2;
    s32 val5A = temp->unk50[2].half.unk2;

    temp->unk8C.vx = val52;
    temp->unk8C.vy = val56;
    temp->unk8C.vz = val5A;
}

void func_80193780(void) {
    D_801A75A0_Struct *temp = D_801A75A0;
    s32 val5E = temp->unk50[3].half.unk2;
    s32 val62 = temp->unk50[4].half.unk2;
    s32 val66 = temp->unk50[5].half.unk2;

    temp->unk94.vx = val5E;
    temp->unk94.vy = val62;
    temp->unk94.vz = val66;
}

void func_801937A8(void) {
    D_801A75A0_Struct *src = func_801911DC(*D_801A75A0->unkA0);
    D_801A75A0_Struct *dst = D_801A75A0;

    dst->unk94.vx = src->unk94.vx;
    dst->unk94.vy = src->unk94.vy;
    dst->unk94.vz = src->unk94.vz;
}

void func_8019380C(void) {
    D_801A75A0_Struct *src = func_801911DC(*D_801A75A0->unkA0);
    D_801A75A0_Struct *dst = D_801A75A0;
    s32 val5E = dst->unk50[3].half.unk2;
    s32 val62 = dst->unk50[4].half.unk2;
    s32 val66 = dst->unk50[5].half.unk2;

    dst->unk94.vx = src->unk94.vx + val5E;
    dst->unk94.vy = src->unk94.vy + val62;
    dst->unk94.vz = src->unk94.vz + val66;
}

void func_80193888(void) {
    D_801A75A0_Struct *entry = func_801911DC(D_801A75A0->unkB0.parts.unk0);
    s32 *src = ((func_80193888_entry *)entry)->unkB0;
    s32 *cur;
    s32 *saved;
    s32 i;

    D_801A7584->unk20.unk0.words.unk0 = D_801A75A0->unk50[3].word;
    D_801A7584->unk20.unk0.words.unk4 = D_801A75A0->unk50[4].word;
    D_801A7584->unk20.unk0.words.unk8 = D_801A75A0->unk50[5].word;
    // Indexing the arrays in the two loops swaps registers and breaks the match.
    cur = ((func_80193888_entry *)D_801A75A0)->unkB0;
    saved = ((func_80193888_scratch *)D_801A7584)->unk30;
    for (i = 0; i < FUNC_80193888_COUNT; i++) {
        *saved = *cur;
        *cur = *src++;
        saved++;
        cur++;
    }
    D_801A75A0->unk50[3].word += entry->unk50[3].word;
    D_801A75A0->unk50[4].word += entry->unk50[4].word;
    D_801A75A0->unk50[5].word += entry->unk50[5].word;
    D_801A3230[entry->unk18.bytes[0]]();
    D_801A75A0->unk50[3].word = D_801A7584->unk20.unk0.words.unk0;
    D_801A75A0->unk50[4].word = D_801A7584->unk20.unk0.words.unk4;
    D_801A75A0->unk50[5].word = D_801A7584->unk20.unk0.words.unk8;
    cur = ((func_80193888_entry *)D_801A75A0)->unkB0;
    saved = ((func_80193888_scratch *)D_801A7584)->unk30;
    for (i = 0; i < FUNC_80193888_COUNT; i++) {
        *cur++ = *saved++;
    }
}

void func_801939D0(void) {
    D_801A75A0_Struct *src = func_801911DC(D_801A75A0->unkB0.parts.unk0);
    s32 angle = D_801A75A0->unk50[5].half.unk2;
    s32 offset;
    s32 val62;

    offset = rcos(angle) >> 4;
    offset *= D_801A75A0->unk50[3].word >> 8;
    D_801A75A0->unk94.vz = src->unk94.vz + (offset >> 16);
    offset = rsin(angle) >> 4;
    offset *= D_801A75A0->unk50[3].word >> 8;
    val62 = D_801A75A0->unk50[4].half.unk2;
    D_801A75A0->unk94.vx = src->unk94.vx + (offset >> 16);
    D_801A75A0->unk94.vy = src->unk94.vy + val62;
}

void func_80193AA0(void) {
}

void func_80193AA8(void) {
}

void func_80193AB0(void) {
    s16 *args = D_801A75A0->unkA0;
    D_801A75A0_Struct *from = func_801911DC(args[0]);
    D_801A75A0_Struct *to = func_801911DC(args[1]);
    D_801A75A0_Struct *dst;
    s32 delta;
    s32 offset;

    delta = to->unk94.vx - from->unk94.vx;
    dst = D_801A75A0;
    delta = delta * dst->unk50[0].half.unk2 / 256;
    offset = dst->unk50[3].half.unk2;
    dst->unk94.vx = from->unk94.vx + delta + offset;

    delta = to->unk94.vy - from->unk94.vy;
    delta = delta * dst->unk50[1].half.unk2 / 256;
    offset = dst->unk50[4].half.unk2;
    dst->unk94.vy = from->unk94.vy + delta + offset;

    delta = to->unk94.vz - from->unk94.vz;
    delta = delta * dst->unk50[2].half.unk2 / 256;
    offset = dst->unk50[5].half.unk2;
    dst->unk94.vz = from->unk94.vz + delta + offset;
}

void func_80193BBC(void) {
}

void func_80193BC4(void) {
    D_801A75A0_Struct *temp = D_801A75A0;
    EffectSkeleton *skeleton = D_801A7594->unk60[temp->unk18.bytes[3]]->unk060.mesh->skeleton;
    s32 flags = *temp->unkA0;
    s32 scale = skeleton->unk002;
    s32 value;

    value = temp->unk50[3].half.unk2;
    if (flags & D_801A75A0_STRUCT_UNKA0_FLAG_1000) {
        temp->unk94.vx = value + skeleton->unk008 * scale / 256;
    } else {
        temp->unk94.vx = value;
    }
    value = temp->unk50[4].half.unk2;
    if (flags & D_801A75A0_STRUCT_UNKA0_FLAG_800) {
        temp->unk94.vy = value + skeleton->unk00A * scale / 256;
    } else {
        temp->unk94.vy = value;
    }
    value = temp->unk50[5].half.unk2;
    if (flags & D_801A75A0_STRUCT_UNKA0_FLAG_400) {
        temp->unk94.vz = value + skeleton->unk00C * scale / 256;
    } else {
        temp->unk94.vz = value;
    }
}

void func_80193CC0(void) {
    D_801A75A0_Struct *temp = D_801A75A0;
    s32 val52 = temp->unk50[0].half.unk2;
    s32 val56 = temp->unk50[1].half.unk2;
    s32 val5A = temp->unk50[2].half.unk2;

    temp->unk8C.vx = val52;
    temp->unk8C.vy = val56;
    temp->unk8C.vz = val5A;
}

void func_80193CE8(void) {
}

void func_80193CF0(void) {
    func_80193CF0_ptr dst;
    func_80193CF0_ptr src;
    s16 *rect; // The match needs the RECT filled through this; storing to its fields moves a later load up.
    s32 count;
    s32 offset; // The match needs one local for both byte offsets.

    dst.ptr = D_801A75A0->unkB8[0].ptr;
    func_80191D2C(dst.ptr[0]);
    D_801A7584->unk64.halfPtr = D_801A7584->unkF0.fields.unkC.halfPtr;
    src.entry = D_801A7584->unkF0.fields.unk0.structPtr;
    if (D_801A75A0->unkB8[1].halfPtr == NULL) {
        count = src.entry->unk4;
        D_801A75A0->unkB8[1].halfPtr = func_80191604(count * src.entry->unk6 * sizeof(u16));
    }
    D_801A7584->unk80.fields.unk0 = D_801A7584->unk60.halfPtr = D_801A75A0->unkB8[1].halfPtr;

    D_801A7584->unk68.rectPtr = func_80191C0C();
    rect = &D_801A7584->unk68.rectPtr->x;
    *rect++ = dst.ptr[1];
    *rect++ = dst.ptr[2];
    count = D_801A7584->unk78 = *rect++ = src.entry->unk4;
    D_801A7584->unk7C = *rect = src.entry->unk6;
    D_801A7584->unk6C.word = count - 1;
    D_801A7584->unk70 = D_801A75A0->unk94.vx & D_801A7584->unk6C.word;
    D_801A7584->unk80.fields.unk4 = count * sizeof(u16);

    while (D_801A7584->unk7C > 0) {
        dst.halfPtr = D_801A7584->unk60.halfPtr;
        src.halfPtr = D_801A7584->unk64.halfPtr;
        offset = D_801A7584->unk70 * sizeof(u16);
        // The match needs the pointer added first in these three; GET_OFFSET swaps the operands.
        dst.halfPtr = (u16 *)((u8 *)dst.halfPtr + offset);
        // The match needs both copy loops to count down.
        for (count = D_801A7584->unk78 - D_801A7584->unk70; count > 0; count--) {
            *dst.halfPtr++ = *src.halfPtr++;
        }
        dst.halfPtr = D_801A7584->unk60.halfPtr;
        for (count = D_801A7584->unk70; count > 0; count--) {
            *dst.halfPtr++ = *src.halfPtr++;
        }
        offset = D_801A7584->unk80.fields.unk4;
        D_801A7584->unk60.halfPtr = (u16 *)((u8 *)D_801A7584->unk60.halfPtr + offset);
        D_801A7584->unk7C--;
        D_801A7584->unk64.halfPtr = (u16 *)((u8 *)D_801A7584->unk64.halfPtr + offset);
    }
    func_800BB024(D_801A7584->unk68.rectPtr, D_801A7584->unk80.fields.unk0);
}

void func_80193EEC(void) {
    func_80193CF0_ptr dst;
    func_80193CF0_ptr src;
    s16 *rect; // The match needs the RECT filled through this; storing to its fields moves a later load up.
    s32 count;
    s32 offset; // The match needs one local for both the start of the row and the byte offset.

    dst.ptr = D_801A75A0->unkB8[0].ptr;
    func_80191D2C(dst.ptr[0]);
    D_801A7584->unk64.halfPtr = D_801A7584->unkF0.fields.unkC.halfPtr;
    src.entry = D_801A7584->unkF0.fields.unk0.structPtr;
    if (D_801A75A0->unkB8[1].halfPtr == NULL) {
        count = src.entry->unk4;
        D_801A75A0->unkB8[1].halfPtr = func_80191604(count * src.entry->unk6 * sizeof(u16));
    }
    D_801A7584->unk80.fields.unk0 = D_801A7584->unk60.halfPtr = D_801A75A0->unkB8[1].halfPtr;

    D_801A7584->unk68.rectPtr = func_80191C0C();
    rect = &D_801A7584->unk68.rectPtr->x;
    *rect++ = dst.ptr[1];
    *rect++ = dst.ptr[2];
    count = D_801A7584->unk78 = *rect++ = src.entry->unk4;
    D_801A7584->unk7C = *rect = src.entry->unk6;
    D_801A7584->unk6C.word = count - 1;
    D_801A7584->unk70 = D_801A75A0->unk94.vx & D_801A7584->unk6C.word;
    D_801A7584->unk80.fields.unk4 = count * sizeof(u16);
    D_801A7584->unk74 = D_801A75A0->unk8C.vx;
    D_801A7584->unk80.fields.unk8 = D_801A75A0->unk8C.vy;
    D_801A7584->unk80.fields.unkC = D_801A75A0->unk8C.vz;

    while (D_801A7584->unk7C > 0) {
        dst.halfPtr = D_801A7584->unk60.halfPtr;
        src.halfPtr = D_801A7584->unk64.halfPtr;
        offset = (rcos(D_801A7584->unk80.fields.unk8) * D_801A7584->unk74) >> 20;
        offset += D_801A7584->unk70;
        offset &= D_801A7584->unk6C.word;
        dst.halfPtr += offset;
        // The match needs both copy loops to count down.
        for (count = D_801A7584->unk78 - offset; count > 0; count--) {
            *dst.halfPtr++ = *src.halfPtr++;
        }
        dst.halfPtr = D_801A7584->unk60.halfPtr;
        for (count = offset; count > 0; count--) {
            *dst.halfPtr++ = *src.halfPtr++;
        }
        offset = D_801A7584->unk80.fields.unk4;
        // The match needs the pointer added first in these two; GET_OFFSET swaps the operands.
        D_801A7584->unk60.halfPtr = (u16 *)((u8 *)D_801A7584->unk60.halfPtr + offset);
        D_801A7584->unk64.halfPtr = (u16 *)((u8 *)D_801A7584->unk64.halfPtr + offset);
        D_801A7584->unk80.fields.unk8 += D_801A7584->unk80.fields.unkC;
        D_801A7584->unk7C--;
    }
    func_800BB024(D_801A7584->unk68.rectPtr, D_801A7584->unk80.fields.unk0);
}

void func_8019414C(void) {
    s16 *args = D_801A75A0->unkB8[0].ptr;
    D_801A758C_Struct_Unk9C *entry;
    RECT *rect;
    s16 *dst; // The match needs rect filled through this; storing to its fields moves a later load up.
    s32 x;
    s32 y;
    s32 offset; // The match needs this product in a local; written inline, the two loads swap.

    func_80191D2C(args[0]);
    D_801A7584->unk64.halfPtr = D_801A7584->unkF0.fields.unkC.halfPtr;
    entry = D_801A7584->unkF0.fields.unk0.structPtr;
    x = args[1];
    y = args[2];
    D_801A7584->unk78 = entry->unk4;
    D_801A7584->unk7C = entry->unk6;
    D_801A7584->unk70 = D_801A75A0->unk94.vy;
    D_801A7584->unk70 &= D_801A7584->unk7C - 1;

    rect = func_80191C0C();
    dst = &rect->x;
    *dst++ = x;
    *dst++ = y;
    *dst++ = D_801A7584->unk78;
    *dst = D_801A7584->unk7C - D_801A7584->unk70;
    offset = D_801A7584->unk70 * sizeof(u16);
    // The match needs the byte offset added first; indexing unk64 swaps the operands.
    func_800BB024(rect, GET_OFFSET(u16, D_801A7584->unk64.halfPtr, D_801A7584->unk78 * offset));

    if (D_801A7584->unk70 != 0) {
        rect = func_80191C0C();
        dst = &rect->x;
        *dst++ = x;
        *dst++ = D_801A7584->unk7C - D_801A7584->unk70 + y;
        *dst++ = D_801A7584->unk78;
        *dst = D_801A7584->unk70;
        func_800BB024(rect, D_801A7584->unk64.halfPtr);
    }
}

#ifdef NON_MATCHING
void func_801942AC(void) {
    D_801A75A0_Struct *src;
    func_801942AC_cur cur;
    func_801942AC_cell *second;
    func_801942AC_row row;
    s16 *otz;
    func_801942AC_poly *next;
    D_801A75A0_Struct_UnkB8_Unk1 *work;
    func_801942AC_poly *poly;
    s32 i;
    s32 x;
    s32 z;
    s32 sum;
    s32 sum2;
    s32 step;
    s32 step2;
    s32 depth;
    s32 u;
    s32 v;
    s16 part;

    if (D_801A75A0->unkB8[1].unk1Ptr == NULL) {
        work = func_80191604(sizeof(D_801A75A0_Struct_UnkB8_Unk1));
        cur.args = D_801A75A0->unkB8[0].structPtr;
        D_801A75A0->unkB8[1].unk1Ptr = work;
        work->unk4 = cur.args->unk6;
        work->unk6 = 32;
        x = (cur.args->unk0 & FUNC_801942AC_MASK_FC0) >> 6;
        part = cur.args->unk2 & FUNC_801942AC_FLAG_100;
        part >>= 4;
        step = part;
        step2 = cur.args->unk4;
        D_801A75A0->unk8C.pad = (D_801A75A0->unk8C.pad & FUNC_801942AC_MASK_60) | x | step | step2;
    }
    work = D_801A75A0->unkB8[1].unk1Ptr;
    src = func_801911DC(work->unk4);
    D_801A7584->unk80.cells.unk0 = D_801A758C->unk74.cellsPtr;
    D_801A7584->unk60.word = D_801A75A0->unk8C.vz;
    D_801A7584->unk64.word = src->unk94.vz;
    D_801A7584->unk68.word = D_801A75A0->unk8C.vx << 8;
    D_801A7584->unk6C.word = D_801A75A0->unk8C.vy << 4;
    D_801A7584->unk70 = src->unk8C.vx << 8;
    D_801A7584->unk74 = src->unk8C.vy;
    D_801A7584->unk78 = src->unk8C.vz;
    D_801A7584->unk80.cells.unk4 = D_801A75A0->unk8C.pad;
    D_801A7584->unk80.cells.unk8 = D_801A75A0->unk94.pad;
    D_801A7584->unk80.cells.unkC = (D_801A75A0->unkCC & FUNC_801942AC_MASK_2FFFFFF) | FUNC_801942AC_CODE;
    cur.cell = &D_801A7584->unk80.cells.unk0->unk0[0][0][0];
    second = &D_801A7584->unk80.cells.unk0->unk500[0][0][0];
    sum = 0;
    sum2 = 0;
    step2 = D_801A7584->unk60.word << 8;
    step = D_801A7584->unk60.word * D_801A7584->unk64.word;
    row.half = work->unk60;
    for (i = 0; i < 32; i++) {
        x = sum2 / 32;
        *row.half = x / 256;
        cur.cell[0].word = x;
        second[0].word = sum / 32;
        cur.cell[32].word = 0;
        second[32].word = 0;
        cur.cell++;
        second++;
        row.half++;
        sum += step2;
        sum2 += step;
    }
    step = 0x100;
    cur.cell = &D_801A7584->unk80.cells.unk0->unk0[0][0][0];
    second = &D_801A7584->unk80.cells.unk0->unk500[0][0][0];
    for (i = 0; i < 32; i++) {
        x = cur.cell[0].word;
        cur.cell[64].word = x * (rcos(step) >> 4) >> 16;
        cur.cell[96].word = x * (rsin(step) >> 4) >> 16;
        x = second[0].word;
        second[64].word = x * (rcos(step) >> 4) >> 16;
        second[96].word = x * (rsin(step) >> 4) >> 16;
        cur.cell++;
        second++;
    }
    step = 0x200;
    cur.cell = &D_801A7584->unk80.cells.unk0->unk0[0][0][0];
    second = &D_801A7584->unk80.cells.unk0->unk500[0][0][0];
    for (i = 0; i < 32; i++) {
        x = cur.cell[0].word;
        cur.cell[128].word = x * (rcos(step) >> 4) >> 16;
        cur.cell[160].word = x * (rsin(step) >> 4) >> 16;
        x = second[0].word;
        second[128].word = x * (rcos(step) >> 4) >> 16;
        second[160].word = x * (rsin(step) >> 4) >> 16;
        cur.cell++;
        second++;
    }
    step = 0x300;
    cur.cell = &D_801A7584->unk80.cells.unk0->unk0[0][0][0];
    second = &D_801A7584->unk80.cells.unk0->unk500[0][0][0];
    for (i = 0; i < 32; i++) {
        x = cur.cell[0].word;
        cur.cell[192].word = x * (rcos(step) >> 4) >> 16;
        cur.cell[224].word = x * (rsin(step) >> 4) >> 16;
        x = second[0].word;
        second[192].word = x * (rcos(step) >> 4) >> 16;
        second[224].word = x * (rsin(step) >> 4) >> 16;
        cur.cell++;
        second++;
    }
    cur.cell = &D_801A7584->unk80.cells.unk0->unk0[0][0][0];
    second = &D_801A7584->unk80.cells.unk0->unk500[0][0][0];
    for (i = 0; i < 32; i++) {
        x = cur.cell[0].word / 256;
        cur.cell[0].word = x;
        cur.cell[288].word = x;
        cur.cell[256].word = 0;
        x = second[0].word / 256;
        second[0].word = x;
        second[288].word = x;
        second[256].word = 0;
        cur.cell++;
        second++;
    }
    step = D_801A7584->unk68.word;
    step2 = D_801A7584->unk6C.word;
    u = D_801A7584->unk70;
    v = D_801A7584->unk74;
    i = D_801A7584->unk78;
    row.half = work->unk20;
    cur.word = D_801A7584->unk80.cells.unk0->unkA00;
    for (depth = 0; depth < 32; depth++) {
        x = step >> 4;
        x *= rsin(u >> 4);
        *cur.word++ = *row.half++ = x >> 20;
        step += step2;
        v += i;
        u += v;
    }
    func_80192CE4();
    u = src->unk94.vx;
    v = src->unk94.vy;
    next = (func_801942AC_poly *)D_801A758C->unk7C;
    cur.cell = &D_801A7584->unk80.cells.unk0->unk0[0][0][0];
    row.word = D_801A7584->unk80.cells.unk0->unkA00;
    second = &D_801A7584->unk80.cells.unk0->unk500[0][0][0];
    D_801A7584->unkD0.sv.vx = 0;
    D_801A7584->unkD0.sv.vz = cur.cell[0].word;
    D_801A7584->unkD0.sv.vy = row.word[0];
    z = RotTransPers(&D_801A7584->unkD0.sv, &next->xy0, &D_801A7584->unkF0.vec.pad, &D_801A7584->unkF0.vec.pad);
    otz = cur.block->unkB00;
    ((POLY_GT4 *)next)->u0 = second[0].word + u;
    ((POLY_GT4 *)next)->v0 = second[32].word + v;
    *otz = z;
    next++;
    cur.cell++;
    second++;
    otz++;
    for (i = 1; i < 32; i++) {
        D_801A7584->unkD0.sv.vz = cur.cell[0].word;
        D_801A7584->unkD0.sv.vy = row.word[i];
        z = RotTransPers(&D_801A7584->unkD0.sv, &next->xy0, &D_801A7584->unkF0.vec.pad, &D_801A7584->unkF0.vec.pad);
        next[-1].xy1 = next->xy0;
        ((POLY_GT4 *)next)[-1].u1 = ((POLY_GT4 *)next)->u0 = second[0].word + u;
        ((POLY_GT4 *)next)[-1].v1 = ((POLY_GT4 *)next)->v0 = second[32].word + v;
        *otz = z;
        next++;
        cur.cell++;
        second++;
        otz++;
    }
    poly = &next[-33];
    for (D_801A7584->unk7C = 1; D_801A7584->unk7C < 17; D_801A7584->unk7C++) {
        next++;
        x = D_801A3264[D_801A7584->unk7C];
        x &= FUNC_801942AC_MASK_7;
        cur.cell = &D_801A7584->unk80.cells.unk0->unk0[x][0][1];
        second = &D_801A7584->unk80.cells.unk0->unk500[x][0][1];
        row.word = &D_801A7584->unk80.cells.unk0->unkA00[1];
        x = poly[1].xy0;
        poly[33].xy0 = x;
        poly[1].xy2 = x;
        x = poly[1].uv0;
        poly[33].uv0 = x;
        poly[1].uv2 = x;
        *otz = otz[-16];
        poly++;
        otz++;
        x = (u8)D_801A3264[D_801A7584->unk7C] >> 6;
        switch (x) {
        case 0:
            i = 1;
            do {
                func_801942AC_poly *prim;

                D_801A7584->unkD0.sv.vz = cur.cell[0].word;
                D_801A7584->unkD0.sv.vy = row.word[0];
                D_801A7584->unkD0.sv.vx = cur.cell[32].word;
                depth = RotTransPers(&D_801A7584->unkD0.sv, &D_801A7584->unkF0.fields.unk0.word,
                                     &D_801A7584->unkF0.vec.pad, &D_801A7584->unkF0.vec.pad);
                next[0].xy0 = next[-1].xy1 = next[-32].xy2 = next[-33].xy3 = D_801A7584->unkF0.fields.unk0.word;
                x = second[0].half[0] + u;
                step = (second[32].half[0] + v) << 8;
                x |= step;
                next[0].uv0 = next[-1].uv1 = next[-32].uv2 = next[-33].uv3 = x;
                otz[0] = depth;
                setlen(poly, 12);
                next[-33].tpage = D_801A7584->unk80.cells.unk4;
                next[-33].clut = D_801A7584->unk80.cells.unk8;
                next[-33].rgb0 = next[-33].rgb1 = next[-33].rgb2 = next[-33].rgb3 = D_801A7584->unk80.cells.unkC;
                depth += otz[-1] + otz[-16] + otz[-17];
                depth = depth / 4 >> 2;
                prim = poly;
                poly++;
                next++;
                cur.cell++;
                second++;
                row.word++;
                otz++;
                i++;
                AddPrim(&D_801A7588->unk4C[depth], prim);
            } while (i < 32);
            break;
        case 1:
            i = 1;
            do {
                func_801942AC_poly *prim;

                x = cur.cell[0].half[0];
                D_801A7584->unkD0.sv.vz = -x;
                D_801A7584->unkD0.sv.vy = row.word[0];
                D_801A7584->unkD0.sv.vx = cur.cell[32].word;
                depth = RotTransPers(&D_801A7584->unkD0.sv, &D_801A7584->unkF0.fields.unk0.word,
                                     &D_801A7584->unkF0.vec.pad, &D_801A7584->unkF0.vec.pad);
                next[0].xy0 = next[-1].xy1 = next[-32].xy2 = next[-33].xy3 = D_801A7584->unkF0.fields.unk0.word;
                x = second[0].half[0];
                x = u - x;
                step = (second[32].half[0] + v) << 8;
                x |= step;
                next[0].uv0 = next[-1].uv1 = next[-32].uv2 = next[-33].uv3 = x;
                otz[0] = depth;
                setlen(poly, 12);
                next[-33].tpage = D_801A7584->unk80.cells.unk4;
                next[-33].clut = D_801A7584->unk80.cells.unk8;
                next[-33].rgb0 = next[-33].rgb1 = next[-33].rgb2 = next[-33].rgb3 = D_801A7584->unk80.cells.unkC;
                depth += otz[-1] + otz[-16] + otz[-17];
                depth = depth / 4 >> 2;
                prim = poly;
                poly++;
                next++;
                cur.cell++;
                second++;
                row.word++;
                otz++;
                i++;
                AddPrim(&D_801A7588->unk4C[depth], prim);
            } while (i < 32);
            break;
        case 2:
            i = 1;
            do {
                func_801942AC_poly *prim;

                D_801A7584->unkD0.sv.vz = cur.cell[0].word;
                D_801A7584->unkD0.sv.vy = row.word[0];
                x = cur.cell[32].half[0];
                D_801A7584->unkD0.sv.vx = -x;
                depth = RotTransPers(&D_801A7584->unkD0.sv, &D_801A7584->unkF0.fields.unk0.word,
                                     &D_801A7584->unkF0.vec.pad, &D_801A7584->unkF0.vec.pad);
                next[0].xy0 = next[-1].xy1 = next[-32].xy2 = next[-33].xy3 = D_801A7584->unkF0.fields.unk0.word;
                x = second[0].half[0] + u;
                step = second[32].half[0];
                step = (v - step) << 8;
                x |= step;
                next[0].uv0 = next[-1].uv1 = next[-32].uv2 = next[-33].uv3 = x;
                otz[0] = depth;
                setlen(poly, 12);
                next[-33].tpage = D_801A7584->unk80.cells.unk4;
                next[-33].clut = D_801A7584->unk80.cells.unk8;
                next[-33].rgb0 = next[-33].rgb1 = next[-33].rgb2 = next[-33].rgb3 = D_801A7584->unk80.cells.unkC;
                depth += otz[-1] + otz[-16] + otz[-17];
                depth = depth / 4 >> 2;
                prim = poly;
                poly++;
                next++;
                cur.cell++;
                second++;
                row.word++;
                otz++;
                i++;
                AddPrim(&D_801A7588->unk4C[depth], prim);
            } while (i < 32);
            break;
        default:
            i = 1;
            do {
                func_801942AC_poly *prim;

                x = cur.cell[0].half[0];
                D_801A7584->unkD0.sv.vz = -x;
                D_801A7584->unkD0.sv.vy = row.word[0];
                x = cur.cell[32].half[0];
                D_801A7584->unkD0.sv.vx = -x;
                depth = RotTransPers(&D_801A7584->unkD0.sv, &D_801A7584->unkF0.fields.unk0.word,
                                     &D_801A7584->unkF0.vec.pad, &D_801A7584->unkF0.vec.pad);
                next[0].xy0 = next[-1].xy1 = next[-32].xy2 = next[-33].xy3 = D_801A7584->unkF0.fields.unk0.word;
                x = second[0].half[0];
                x = u - x;
                step = second[32].half[0];
                step = (v - step) << 8;
                x |= step;
                next[0].uv0 = next[-1].uv1 = next[-32].uv2 = next[-33].uv3 = x;
                otz[0] = depth;
                setlen(poly, 12);
                next[-33].tpage = D_801A7584->unk80.cells.unk4;
                next[-33].clut = D_801A7584->unk80.cells.unk8;
                next[-33].rgb0 = next[-33].rgb1 = next[-33].rgb2 = next[-33].rgb3 = D_801A7584->unk80.cells.unkC;
                depth += otz[-1] + otz[-16] + otz[-17];
                depth = depth / 4 >> 2;
                prim = poly;
                poly++;
                next++;
                cur.cell++;
                second++;
                row.word++;
                otz++;
                i++;
                AddPrim(&D_801A7588->unk4C[depth], prim);
            } while (i < 32);
            break;
        }
        D_801A7584->unk20.unk0.wordArray[0] = 0;
        D_801A7584->unk20.unk0.wordArray[4] = 0;
        D_801A7584->unk20.unk20 = 0;
        *(s32 *)&D_801A7584->unk20.unk30.vx = 0;
    }
    next -= 32;
    D_801A758C->unk7C = (s32)next;
}
#else
INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801942AC);
#endif

void func_80195054(void) {
}

void func_8019505C(void) {
}

void func_80195064(void) {
}

void func_8019506C(void) {
}

void func_80195074(struct EffectAttachment *arg0) {
    func_80195074_skeleton *skeleton;
    EffectJoint *joint;
    EffectJoint *parent;
    EffectJoint *entries;
    func_80195074_work *work;
    s16 scale;
    s32 i;

    work = func_800B3698(sizeof(func_80195074_work));
    skeleton = (func_80195074_skeleton *)arg0->mesh->skeleton;
    entries = skeleton->entries;
    if (!(skeleton->unk0.hw & FUNC_80195074_UNK_100)) {
        for (i = 0; i < skeleton->unk0.b; i++) {
            joint = &entries[i];
            if (joint->unk000 == -1) {
                RotMatrixYXZ(&joint->unk004, &joint->mtx);
                scale = skeleton->unk2;
                work->unk20.vz = scale;
                work->unk20.vy = scale;
                work->unk20.vx = scale;
                ScaleMatrix(&joint->mtx, &work->unk20);
                joint->mtx.t[0] = (skeleton->unk8 * skeleton->unk2) >> 8;
                joint->mtx.t[1] = (skeleton->unkA * skeleton->unk2) >> 8;
                joint->mtx.t[2] = (skeleton->unkC * skeleton->unk2) >> 8;
            } else {
                RotMatrixYXZ(&joint->unk004, &work->unk0);
                parent = &entries[joint->unk000];
                work->unk0.t[0] = 0;
                work->unk0.t[1] = 0;
                work->unk0.t[2] = parent->unk002;
                CompMatrix(&parent->mtx, &work->unk0, &joint->mtx);
            }
        }
    } else {
        for (i = 0; i < skeleton->unk0.b; i++) {
            joint = &entries[i];
            RotMatrixYXZ(&joint->unk004, &work->unk0);
            work->unk20.vx = joint->unk004.pad;
            work->unk20.vy = joint->unk00C;
            work->unk20.vz = joint->unk00E;
            ScaleMatrixL(&work->unk0, &work->unk20);
            if (joint->unk000 == -1) {
                scale = skeleton->unk2;
                work->unk20.vz = scale;
                work->unk20.vy = scale;
                work->unk20.vx = scale;
                ScaleMatrix(&work->unk0, &work->unk20);
                work->unk0.t[0] = (skeleton->unk8 * skeleton->unk2) >> 8;
                work->unk0.t[1] = (skeleton->unkA * skeleton->unk2) >> 8;
                work->unk0.t[2] = (skeleton->unkC * skeleton->unk2) >> 8;
                joint->mtx = work->unk0;
            } else {
                parent = &entries[joint->unk000];
                work->unk0.t[0] = 0;
                work->unk0.t[1] = 0;
                work->unk0.t[2] = parent->unk002;
                CompMatrix(&parent->mtx, &work->unk0, &joint->mtx);
            }
            work->unk20.vz = 0x4000;
            work->unk20.vy = 0x4000;
            work->unk20.vx = 0x4000;
            ScaleMatrix(&joint->mtx, &work->unk20);
        }
    }
    func_800B36B8(sizeof(func_80195074_work));
}

void func_80195360(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joint = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        CompMatrix(arg1, &joint->mtx, &joint->mtx);
        joint++;
    }
}

#ifdef NON_MATCHING
void func_801953DC(s16 *arg0, func_800BB368_out *arg1) {
    D_801A7584_Struct *scratch = D_801A7584;
    s32 count = (u16)*arg0++;

    scratch->unkF0.fields.unk0.word = count;
    scratch->unkF0.fields.unk4 = (s32)arg0;
    scratch->unkF0.fields.unk8 = (s32)arg1;
    do {
        gte_func_801A459C(arg0);
        gte_rtps();
        arg0 += 3;
        gte_stsxy(&arg1->unk0);
        arg1++;
        gte_stsz(&arg1->unk4); // the original stores each depth one point further on than its position
        count--;
    } while (count > 0);
    scratch->unkF0.fields.unkC.word = (s32)arg1;
    scratch->unkF0.fields.unk8 = (s32)arg0;
}
#else
INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801953DC);
#endif

#ifdef NON_MATCHING
s32 func_80195464(func_800BB1B4_arg1 *arg0, u32 *arg1, s32 arg2, s32 arg3) {
    func_80195464_view *view = (func_80195464_view *)D_801A7584;
    func_800BB368_out *verts[4];
    func_8019688C_triangle *triangle;
    func_8019688C_quad *quad;
    POLY_FT3 *poly3;
    POLY_FT4 *poly4;
    u32 *table;
    s32 xy[4];
    s32 bothSides;
    s32 clip;
    s32 depth;
    s32 count;
    s32 colour;
    u16 uv0;
    u16 uv1;
    u16 uv2;
    u16 uv3;
    u16 page;
    s32 i;

    // What is read and written goes in the original's order: the arguments can lie in the memory it writes.
    view->unkF0 = arg0->unk00;
    view->unkF4 = (void *)arg3;
    bothSides = D_801A75A0->unkDE;
    view->unkE0 = arg1;
    view->unkFC = bothSides;
    view->unkE4 = arg0->unk04;
    view->unkE8 = (D_801A75A0->unkCC & FUNC_80191B00_MASK_2FFFFFF) | 0x24000000;
    view->unkD0 = arg0->unk08;
    view->unkD2 = arg0->unk0A;
    view = (func_80195464_view *)D_801A7584;
    poly3 = view->unkF4;
    triangle = view->unkF0;
    table = view->unkE0;
    count = view->unkD0;
    bothSides = view->unkFC;
    // Each loop runs at least once, as in the original.
    do {
        for (i = 0; i < 3; i++) {
            verts[i] = &view->unkE4[triangle->unk0[i] & FUNC_80195464_MASK_FFF];
            xy[i] = verts[i]->unk0;
        }
        *(s32 *)&poly3->x0 = xy[0];
        *(s32 *)&poly3->x1 = xy[1];
        *(s32 *)&poly3->x2 = xy[2];
        if (!bothSides) {
            gte_ldsxy3(xy[0], xy[1], xy[2]);
            gte_nclip();
            gte_stopz(&clip);
            if (clip < 0) {
                continue;
            }
        }
        depth = (u16)verts[0]->unk4 + (u16)verts[1]->unk4 + (u16)verts[2]->unk4;
        setlen(poly3, 7);
        page = triangle->unkE;
        uv1 = triangle->unkA;
        poly3->tpage = page;
        uv0 = triangle->unk8;
        poly3->clut = uv1;
        *(u16 *)&poly3->u0 = uv0;
        uv1 = triangle->unkC;
        uv2 = triangle->unk6;
        colour = view->unkE8;
        *(u16 *)&poly3->u1 = uv1;
        *(u16 *)&poly3->u2 = uv2;
        *(s32 *)&poly3->r0 = colour;
        addPrim(&table[depth / 3 >> 4], poly3);
        poly3 = (POLY_FT3 *)PSX_LINK_ADDR(poly3) + 1;
    } while (triangle++, --count > 0);
    view->unkE8 = (view->unkE8 & FUNC_80191B00_MASK_2FFFFFF) | 0x2C000000;
    quad = (func_8019688C_quad *)triangle;
    poly4 = (POLY_FT4 *)poly3;
    count = view->unkD2;
    do {
        for (i = 0; i < 4; i++) {
            verts[i] = &view->unkE4[quad->unk0[i] & FUNC_80195464_MASK_FFF];
            xy[i] = verts[i]->unk0;
        }
        *(s32 *)&poly4->x0 = xy[0];
        *(s32 *)&poly4->x1 = xy[1];
        *(s32 *)&poly4->x2 = xy[2];
        *(s32 *)&poly4->x3 = xy[3];
        if (!bothSides) {
            gte_ldsxy3(xy[0], xy[1], xy[2]);
            gte_nclip();
            gte_stopz(&clip);
            if (clip < 0) {
                continue;
            }
        }
        depth = (u16)verts[0]->unk4 + (u16)verts[1]->unk4 + (u16)verts[2]->unk4 + (u16)verts[3]->unk4;
        setlen(poly4, 9);
        page = quad->unkE;
        uv1 = quad->unkA;
        poly4->tpage = page;
        poly4->clut = uv1;
        uv0 = quad->unk8;
        uv1 = quad->unkC;
        uv2 = quad->unk10;
        uv3 = quad->unk12;
        colour = view->unkE8;
        *(u16 *)&poly4->u0 = uv0;
        *(u16 *)&poly4->u1 = uv1;
        *(u16 *)&poly4->u2 = uv2;
        *(u16 *)&poly4->u3 = uv3;
        *(s32 *)&poly4->r0 = colour;
        addPrim(&table[depth >> 6], poly4);
        poly4 = (POLY_FT4 *)PSX_LINK_ADDR(poly4) + 1;
    } while (quad++, --count > 0);
    view->unkF4 = poly4;
    view->unkF0 = quad;
    return (s32)poly4;
}
#else
INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80195464);
#endif

s32 func_80195798(EffectMesh *arg0, func_800BB1B4_arg1 *arg1, u32 *arg2, s32 arg3, s32 arg4) {
    EffectSkeleton *skeleton;
    EffectJoint *joints;
    EffectJoint *joint;
    func_800BB368_out *points;
    u32 *list;
    s16 *data;
    s32 count;
    s32 parts;
    s32 i;
    s32 j;

    list = arg0->parts;
    skeleton = arg0->skeleton;
    joints = skeleton->joints;
    count = *list++;
    SetFarColor(arg1->unk1C.byte.unk1C, arg1->unk1C.byte.unk1D, arg1->unk1C.byte.unk1E);
    for (i = 0; i < count; i++) {
        data = (s16 *)((u8 *)arg0->parts + *list++);
        if (arg1->unk20 & (1 << i)) {
            parts = *data++;
            points = arg1->unk04;
            for (j = 0; j < parts; j++) {
                joint = &joints[*data++];
                SetRotMatrix(&joint->mtx);
                SetTransMatrix(&joint->mtx);
                func_801953DC(data, points);
                data = (s16 *)D_801A7584->unkF0.fields.unk8;
                points = (func_800BB368_out *)D_801A7584->unkF0.fields.unkC.word;
            }
            data = (s16 *)(((intrptr_t)data + 3) & ~3);
            arg1->unk08 = *data++;
            arg1->unk0A = *data;
            data += 5;
            arg1->unk0C = 0;
            arg1->unk0E = 0;
            arg1->unk00 = data;
            arg1->unk10 = -1;
            arg4 = func_80195464(arg1, arg2, arg3, arg4);
        }
    }
    return arg4;
}

s32 func_80195950(EffectMesh *arg0) {
    s32 total = 0;
    u32 *list;
    s16 *data;
    s32 count;
    s32 parts;
    s32 size;
    s32 i;
    s32 j;

    D_801A7584->unkF0.fields.unkC.word = 0;
    D_801A7584->unkF0.fields.unk8 = 0;
    list = arg0->parts;
    count = *list++;
    for (i = 0; i < count; i++) {
        data = (s16 *)((u8 *)arg0->parts + *list++);
        parts = *data++;
        for (j = 0; j < parts; j++) {
            data++;
            size = *data++;
            total += size;
            size *= 3 * sizeof(s16);
            data = GET_OFFSET(s16, data, size);
        }
        data = (s16 *)(((intrptr_t)data + 3) & ~3);
        size = *data++;
        D_801A7584->unkF0.fields.unkC.word += size;
        D_801A7584->unkF0.fields.unk8 += *data;
    }
    return total;
}

#ifdef NON_MATCHING
void func_80195A18(struct EffectAttachment *arg0, SVECTOR *arg1) {
    EffectMesh *mesh;
    EffectJoint *joints;
    u32 *list;
    s16 *data;
    u16 *prim;
    SVECTOR *points;
    SVECTOR *point;
    SVECTOR *vertex0;
    SVECTOR *vertex1;
    SVECTOR *vertex2;
    VECTOR moved;
    s32 count;
    s32 parts;
    s32 triangles;
    s32 quads;
    s32 size;
    s32 i;
    s32 j;

    func_800BC420(arg0);
    mesh = arg0->mesh;
    size = func_80195950(mesh);
    points = (SVECTOR *)D_801A758C->unk74.ptr + size;
    list = mesh->parts;
    count = *list++;
    joints = mesh->skeleton->joints;
    for (i = 0; i < count; i++) {
        data = (s16 *)((u8 *)mesh->parts + *list++);
        point = points;
        parts = *data++;
        for (j = 0; j < parts; j++) {
            EffectJoint *joint = &joints[*data++];

            SetRotMatrix(&joint->mtx);
            SetTransMatrix(&joint->mtx);
            for (size = *data++; size > 0; size--) {
                gte_func_801A459C(data);
                gte_rt();
                data += 3;
                // The original stores the three halves straight from the GTE, for which the SDK has no macro.
                gte_stlvnl(&moved);
                point->vx = moved.vx;
                point->vy = moved.vy;
                point->vz = moved.vz;
                point++;
            }
        }
        data = (s16 *)(((intrptr_t)data + 3) & ~3);
        triangles = data[0];
        quads = data[1];
        prim = (u16 *)(data + 6);
        for (; triangles > 0; triangles--) {
            VECTOR *edge = (VECTOR *)&D_801A7584->unkD0.words[4];

            vertex0 = &points[prim[0] & FUNC_80195A18_MASK_FFF];
            vertex1 = &points[prim[1] & FUNC_80195A18_MASK_FFF];
            vertex2 = &points[prim[2] & FUNC_80195A18_MASK_FFF];
            edge->vx = vertex1->vx - vertex0->vx;
            edge->vy = vertex1->vy - vertex0->vy;
            edge->vz = vertex1->vz - vertex0->vz;
            D_801A7584->unkF0.vec.vx = vertex2->vx - vertex0->vx;
            D_801A7584->unkF0.vec.vy = vertex2->vy - vertex0->vy;
            D_801A7584->unkF0.vec.vz = vertex2->vz - vertex0->vz;
            OuterProduct12(edge, &D_801A7584->unkF0.vec, &D_801A7584->unkF0.vec);
            VectorNormalS(&D_801A7584->unkF0.vec, arg1++);
            prim += 8;
        }
        for (; quads > 0; quads--) {
            VECTOR *edge = (VECTOR *)&D_801A7584->unkD0.words[4];

            vertex0 = &points[prim[0] & FUNC_80195A18_MASK_FFF];
            vertex1 = &points[prim[1] & FUNC_80195A18_MASK_FFF];
            vertex2 = &points[prim[2] & FUNC_80195A18_MASK_FFF];
            edge->vx = vertex1->vx - vertex0->vx;
            edge->vy = vertex1->vy - vertex0->vy;
            edge->vz = vertex1->vz - vertex0->vz;
            D_801A7584->unkF0.vec.vx = vertex2->vx - vertex0->vx;
            D_801A7584->unkF0.vec.vy = vertex2->vy - vertex0->vy;
            D_801A7584->unkF0.vec.vz = vertex2->vz - vertex0->vz;
            OuterProduct12(edge, &D_801A7584->unkF0.vec, &D_801A7584->unkF0.vec);
            VectorNormalS(&D_801A7584->unkF0.vec, arg1++);
            prim += 10;
        }
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80195A18);
#endif

D_801A75A0_Struct_UnkBC_Struct *func_80195D94(s32 arg0) {
    s32 *data = func_801916FC(arg0 & 0xFF);
    D_801A75A0_Struct_UnkBC_Struct *block = func_80191604(sizeof(D_801A75A0_Struct_UnkBC_Struct));
    D_801A75A0_Struct_UnkBC_Struct_Unk10 *attach = &block->unk10;
    EffectMesh *mesh = &block->unk30;
    struct EffectAttachment_unk00C *state;
    D_801A75A0_Struct_UnkBC_Struct_Unk40 *entry;

    block->unk8.half = arg0;
    attach->unk4 = mesh;
    mesh->skeleton = (EffectSkeleton *)((u8 *)data + data[1]);
    mesh->parts = (u32 *)((u8 *)data + data[2]);
    mesh->unk008 = (u8 *)data + data[3];
    entry = &block->unk40;
    state = &block->unk20;
    block->unk40.words[6] = (208 << 16) | 320;
    block->unk40.words[5] = 0;
    entry->arg.unk1C.word = 0x808080;
    entry->arg.unk20 = -1;
    entry->arg.unk24 = 0;
    entry->words[10] = 0;
    entry->arg.unk10 = -1;
    block->unk0 = 0;
    block->unk2 = 0;
    state->unk0.bytes[1] = 0;
    block->unk78 = 0x808080;
    func_800BCF6C((struct EffectAttachment *)attach, state, block->unk8.bytes[1]);
    return block;
}

D_801A75A0_Struct_UnkBC_Struct *func_80195E6C(BattleEffectSlot *arg0) {
    D_801A75A0_Struct_UnkBC_Struct *block = func_80191604(sizeof(D_801A75A0_Struct_UnkBC_Struct));
    D_801A75A0_Struct_UnkBC_Struct_Unk40 *entry;
    struct EffectAttachment_unk00C *state;

    block->unkC = arg0;
    // The match needs this address taken before the call.
    state = &block->unk20;
    func_8019602C(block);
    entry = &block->unk40;
    // The match needs these two stores made through block.
    block->unk40.words[5] = 0;
    block->unk40.words[6] = (208 << 16) | 320;
    block->unk78 = arg0->unk028.word;
    entry->arg.unk1C.word = block->unk78;
    entry->arg.unk20 = arg0->unk07C;
    entry->arg.unk24 = 0;
    entry->words[10] = 0;
    entry->arg.unk10 = -1;
    block->unk0 = 0;
    block->unk2 = 0;
    state->unk0.bytes[1] = 0;
    return block;
}

// The match needs a return type here, but the original returns no value and no caller uses one.
s32 func_80195EFC(D_801A75A0_Struct_UnkBC_Struct *arg0) {
    struct EffectAttachment *attach = (struct EffectAttachment *)&arg0->unk10;
    struct EffectAttachment_unk00C *state = &arg0->unk20;

    if (D_801A7588->unk45 == 0 && !(arg0->unk2 & D_801A75A0_STRUCT_UNKBC_UNK2_FLAG_1) &&
        (arg0->unk0 == 0 || !(arg0->unk2 & D_801A75A0_STRUCT_UNKBC_UNK2_FLAG_2))) {
        if (arg0->unk0 != 0) {
            if (func_800BCA3C(attach, state) == 1) {
                func_800BCF6C(attach, state, arg0->unk8.bytes[1]);
            }
            arg0->unk0++;
        }
    } else {
        func_800BC420(attach);
    }
    func_800BD1B4(attach, (MATRIX *)&D_801A7584->unkD0.words[4]);
    if (arg0->unk0 == 0) {
        arg0->unk0++;
    }
}

void func_80195FE0(D_801A75A0_Struct_UnkBC_Struct *arg0) {
    func_80192D90();
    arg0->unk2 &= ~D_801A75A0_STRUCT_UNKBC_UNK2_FLAG_2;
    func_80195EFC(arg0);
    arg0->unk2 |= D_801A75A0_STRUCT_UNKBC_UNK2_FLAG_2;
}

void func_8019602C(D_801A75A0_Struct_UnkBC_Struct *arg0) {
    BattleEffectSlot *slot = arg0->unkC;

    memcpy(&arg0->unk10, &slot->unk060, sizeof(arg0->unk10));
    arg0->unk30 = *slot->unk060.mesh;
}

void func_8019607C(void) {
    D_801A75A0->unkB8[1].unkBCPtr = func_80195D94(D_801A75A4[1]);
    func_80191188(3);
    D_801A75A4 += 2;
}

void func_801960D4(void) {
    s16 *args = D_801A75A4;
    s32 flags = args[1];
    D_801A75A0_Struct_UnkBC_Struct *entry = D_801A75A0->unkB8[1].unkBCPtr;

    switch (D_801A7588->unk4A >> 12) {
    case 1:
        entry->unk7C = &args[1];
        D_801A75A4 += 3;
        entry->unk2 |= D_801A75A0_STRUCT_UNKBC_UNK2_FLAG_4;
        break;
    case 8:
        D_801A75A4 += 2;
        entry->unk2 |= flags;
        break;
    case 0:
        D_801A75A4 += 2;
        flags = ~flags; // The match needs this as its own statement; written inline, the registers differ.
        entry->unk2 &= flags;
        break;
    }
}

void func_8019617C(void) {
    func_80195FE0(D_801A75A0->unkB8[1].unkBCPtr);
    D_801A75A4++;
}

void func_801961B8(void) {
}

void func_801961C0(void) {
    D_801A75A0_Struct_UnkBC_Struct *entry;
    func_800BB1B4_arg1 *arg;
    EffectMesh *mesh;
    u32 *ot;

    func_80192D90();
    func_80195EFC(D_801A75A0->unkB8[1].unkBCPtr);
    entry = D_801A75A0->unkB8[1].unkBCPtr;
    mesh = &entry->unk30;
    arg = &entry->unk40.arg;
    arg->unk04 = D_801A758C->unk74.structPtr;
    ot = D_801A7588->unk4C;
    D_801A758C->unk7C = func_800BB1B4(mesh, arg, ot, 4, D_801A758C->unk7C);
}

void func_80196248(void) {
}

void func_80196250(void) {
    D_801A75A4 += 4;
}

void func_80196268(void) {
    s16 *args;
    s32 *file;
    D_801A75A0_Struct_UnkBC_Struct *block;
    struct EffectAttachment *attach;
    struct EffectAttachment_unk00C *state;
    EffectMesh *mesh;
    func_800BB1B4_arg1 *arg;
    D_801A75A0_Struct *entry;
    u32 *ot;

    if (D_801A75A0->unkB8[1].word == 0) {
        args = D_801A75A0->unkB8[0].ptr;
        block = func_80195D94(args[0]);
        D_801A75A0->unkB8[1].unkBCPtr = block;
        mesh = &block->unk30;
        file = func_801916FC(args[1]);
        D_801A7584->unkF0.files.unk4 = (D_801A7584_Struct_UnkF0_File *)((u8 *)file + file[2]);
        D_801A7584->unkF0.fields.unk0.word = (s32)mesh->parts;
        D_801A7584->unkF0.fields.unk8 = args[2];
        D_801A7584->unkF0.fields.unkC.word = args[3];
        func_80196474();
        block->unk4 = D_801A7584->unkF0.fields.unkC.word;
    }
    block = D_801A75A0->unkB8[1].unkBCPtr;
    attach = (struct EffectAttachment *)&block->unk10;
    state = &block->unk20;
    if (!(block->unk2 & D_801A75A0_STRUCT_UNKBC_UNK2_FLAG_1)) {
        if (block->unk0 != 0) {
            s32 result = func_800BCA3C(attach, state);

            block->unk0++;
            if (result == 1) {
                func_800BCF6C(attach, state, 0);
            }
        }
        if (!(block->unk2 & D_801A75A0_STRUCT_UNKBC_UNK2_FLAG_1)) {
            func_80192D90();
            func_800BD1B4(attach, (MATRIX *)&D_801A7584->unkD0.words[4]);
        }
    }
    arg = &block->unk40.arg;
    arg->unk04 = D_801A758C->unk74.structPtr;
    args = D_801A75A0->unkB8[0].ptr;
    mesh = &block->unk30;
    entry = func_801911DC(args[4]);
    D_801A7584->unkF0.fields.unk0.word = (s32)mesh->parts;
    D_801A7584->unkF0.fields.unk8 = block->unk4;
    D_801A7584->unkD0.words[4] = entry->unk94.vx;
    D_801A7584->unkD0.words[5] = entry->unk94.vy;
    D_801A7584->unkD0.words[6] = entry->unk94.vz;
    func_801966E4();
    ot = D_801A7588->unk4C;
    D_801A758C->unk7C = func_800BB1B4(mesh, arg, ot, 4, D_801A758C->unk7C);
}

static void func_80196474(void) {
    s16 *from = (s16 *)D_801A7584->unkF0.files.unk0;
    s16 *to;
    s16 *out = D_801A758C->unk74.halfPtr;
    s32 scale = D_801A7584->unkF0.fields.unk8;
    s32 divisor = D_801A7584->unkF0.fields.unkC.word;
    D_801A7584_Struct_UnkF0_File *file;
    s32 offset;
    s32 count;
    s32 size;

    D_801A7584->unkD0.halves[0] = *from;
    for (D_801A7584->unkD0.halves[1] = 0; D_801A7584->unkD0.halves[1] < D_801A7584->unkD0.halves[0];
         D_801A7584->unkD0.halves[1]++) {
        size = D_801A7584->unkD0.halves[1] * sizeof(s32);
        file = D_801A7584->unkF0.files.unk0;
        to = (s16 *)D_801A7584->unkF0.files.unk4;
        // The match needs the byte offset added first; indexing unk4 swaps the operands.
        offset = ((D_801A7584_Struct_UnkF0_File *)((u8 *)file + size))->unk4[0];
        from = (s16 *)((u8 *)file + offset);
        offset = ((D_801A7584_Struct_UnkF0_File *)((u8 *)to + size))->unk4[0];
        to = (s16 *)((u8 *)to + offset);
        D_801A7584->unkD0.halves[2] = *from++;
        to++;
        // The match needs this loop and the one inside it to count down.
        for (; D_801A7584->unkD0.halves[2] > 0; D_801A7584->unkD0.halves[2]--) {
            count = from[1];
            from += 2;
            to++;
            to++;
            for (; count > 0; count--) {
                out[0] = from[0];
                out[1] = from[1];
                out[2] = from[2];
                out[3] = to[0] * scale / divisor;
                out[4] = to[1] * scale / divisor;
                out[5] = to[2] * scale / divisor;
                from += 3;
                to += 3;
                out += 6;
            }
        }
    }
    size = (u8 *)out - D_801A758C->unk74.ptr;
    D_801A7584->unkF0.files.unkC = func_80191604(size);
    D_801A7584->unkF0.fields.unk8 = size;
}

static void func_801966E4(void) {
    D_801A7584_Struct_UnkF0_File *file;
    s16 *out = (s16 *)D_801A7584->unkF0.files.unk0;
    s16 *vertex = D_801A7584->unkF0.files.unk8;
    s32 scaleX = D_801A7584->unkD0.words[4];
    s32 scaleY = D_801A7584->unkD0.words[5];
    s32 scaleZ = D_801A7584->unkD0.words[6];
    s32 count;
    s32 value;

    D_801A7584->unkD0.halves[0] = *out;
    for (D_801A7584->unkD0.halves[1] = 0; D_801A7584->unkD0.halves[1] < D_801A7584->unkD0.halves[0];
         D_801A7584->unkD0.halves[1]++) {
        value = D_801A7584->unkD0.halves[1] * sizeof(s32);
        file = D_801A7584->unkF0.files.unk0;
        // The match needs the byte offset added first; indexing unk4 swaps the operands.
        out = (s16 *)((u8 *)file + ((D_801A7584_Struct_UnkF0_File *)((u8 *)file + value))->unk4[0]);
        D_801A7584->unkD0.halves[2] = *out++;
        // The match needs this loop and the one inside it to count down.
        for (; D_801A7584->unkD0.halves[2] > 0; D_801A7584->unkD0.halves[2]--) {
            count = out[1];
            out += 2;
            for (; count > 0; count--) {
                value = vertex[0];
                out[0] = value + (vertex[3] - value) * scaleX / 256;
                value = vertex[1];
                out[1] = value + (vertex[4] - value) * scaleY / 256;
                value = vertex[2];
                out[2] = value + (vertex[5] - value) * scaleZ / 256;
                out += 3;
                vertex += 6;
            }
        }
    }
}

void func_8019687C(void) {
}

void func_80196884(void) {
}

static void func_8019688C(D_801A75A0_Struct_UnkBC_Struct *arg0, s16 *arg1, s32 arg2) {
    s32 count;
    u8 *colours;
    func_800BB1B4_arg1 *mesh;
    func_8019688C_quad *quad;
    func_800BB368_out *vertices;
    func_8019688C_triangle *triangle;
    POLY_GT3 *poly3;
    POLY_GT4 *poly4;
    s32 index0;
    s32 index1;
    s32 index2;
    s32 index3;
    s32 xy0;
    s32 xy1;
    s32 xy2;
    s32 depth; // also holds the fourth vertex's position, which the match needs
    u8 *depths;

    index0 = arg1[arg2 + 8];
    mesh = &arg0->unk40.arg;
    triangle = (func_8019688C_triangle *)mesh->unk00;
    count = mesh->unk08;
    vertices = mesh->unk04;
    poly3 = (POLY_GT3 *)D_801A758C->unk7C;
    colours = D_801A758C->unk74.ptr + index0 * sizeof(s16);
    // The match needs both loops to count down.
    for (; count > 0; count--) {
        // The indices are turned into byte offsets into the vertices, and later into the colours.
        index0 = (triangle->unk0[0] & FUNC_8019688C_MASK_FFF) * sizeof(*vertices);
        index1 = (triangle->unk0[1] & FUNC_8019688C_MASK_FFF) * sizeof(*vertices);
        index2 = (triangle->unk0[2] & FUNC_8019688C_MASK_FFF) * sizeof(*vertices);
        xy0 = *(s32 *)((u8 *)vertices + index0);
        xy1 = *(s32 *)((u8 *)vertices + index1);
        xy2 = *(s32 *)((u8 *)vertices + index2);
        if (NormalClip(xy0, xy1, xy2) >= 0) {
            *(s32 *)&poly3->x0 = xy0;
            *(s32 *)&poly3->x1 = xy1;
            *(s32 *)&poly3->x2 = xy2;
            depths = (u8 *)&vertices->unk4;
            depth = *(u16 *)(depths + index0);
            depth += *(u16 *)(depths + index1);
            depth += *(u16 *)(depths + index2);
            index0 = index0 / (s32)sizeof(*vertices) * sizeof(s32);
            index1 = index1 / (s32)sizeof(*vertices) * sizeof(s32);
            index2 = index2 / (s32)sizeof(*vertices) * sizeof(s32);
            *(s32 *)&poly3->r0 = *(s32 *)(colours + index0);
            *(s32 *)&poly3->r1 = *(s32 *)(colours + index1);
            *(s32 *)&poly3->r2 = *(s32 *)(colours + index2);
            setcode(poly3, 0x34);
            setPrimLen(poly3, 9);
            poly3->tpage = triangle->unkE;
            poly3->clut = triangle->unkA;
            *(u16 *)&poly3->u0 = triangle->unk8;
            *(u16 *)&poly3->u1 = triangle->unkC;
            *(u16 *)&poly3->u2 = triangle->unk6;
            depth /= 3;
            depth = (depth >> 4) * sizeof(u32);
            AddPrim(GET_OFFSET(u32, D_801A7588->unk4C, depth), poly3);
            poly3++;
        }
        triangle++;
    }
    count = mesh->unk0A;
    poly4 = (POLY_GT4 *)poly3;
    quad = (func_8019688C_quad *)triangle;
    for (; count > 0; count--) {
        index0 = (quad->unk0[0] & FUNC_8019688C_MASK_FFF) * sizeof(*vertices);
        index1 = (quad->unk0[1] & FUNC_8019688C_MASK_FFF) * sizeof(*vertices);
        index2 = (quad->unk0[2] & FUNC_8019688C_MASK_FFF) * sizeof(*vertices);
        index3 = (quad->unk0[3] & FUNC_8019688C_MASK_FFF) * sizeof(*vertices);
        xy0 = *(s32 *)((u8 *)vertices + index0);
        xy1 = *(s32 *)((u8 *)vertices + index1);
        xy2 = *(s32 *)((u8 *)vertices + index2);
        depth = *(s32 *)((u8 *)vertices + index3);
        if (NormalClip(xy0, xy1, xy2) >= 0) {
            *(s32 *)&poly4->x0 = xy0;
            *(s32 *)&poly4->x1 = xy1;
            *(s32 *)&poly4->x2 = xy2;
            *(s32 *)&poly4->x3 = depth;
            depths = (u8 *)&vertices->unk4;
            depth = *(u16 *)(depths + index0);
            depth += *(u16 *)(depths + index1);
            depth += *(u16 *)(depths + index2);
            depth += *(u16 *)(depths + index3);
            index0 = index0 / (s32)sizeof(*vertices) * sizeof(s32);
            index1 = index1 / (s32)sizeof(*vertices) * sizeof(s32);
            index2 = index2 / (s32)sizeof(*vertices) * sizeof(s32);
            index3 = index3 / (s32)sizeof(*vertices) * sizeof(s32);
            *(s32 *)&poly4->r0 = *(s32 *)(colours + index0);
            *(s32 *)&poly4->r1 = *(s32 *)(colours + index1);
            *(s32 *)&poly4->r2 = *(s32 *)(colours + index2);
            *(s32 *)&poly4->r3 = *(s32 *)(colours + index3);
            setcode(poly4, 0x3C);
            setPrimLen(poly4, 12);
            poly4->tpage = quad->unkE;
            poly4->clut = quad->unkA;
            *(u16 *)&poly4->u0 = quad->unk8;
            *(u16 *)&poly4->u1 = quad->unkC;
            *(u16 *)&poly4->u2 = quad->unk10;
            *(u16 *)&poly4->u3 = quad->unk12;
            depth /= 4;
            depth = (depth >> 4) * sizeof(u32);
            AddPrim(GET_OFFSET(u32, D_801A7588->unk4C, depth), poly4);
            poly4++;
        }
        quad++;
    }
    D_801A758C->unk7C = (s32)poly4;
}

void func_80196D2C(void) {
}

void func_80196D34(void) {
}

void func_80196D3C(void) {
}

void func_80196D44(void) {
}

void func_80196D4C(void) {
}

void func_80196D54(void) {
}

#ifdef NON_MATCHING
static void func_80196D5C(s32 arg0, u32 *arg1) {
    if (arg0 < FUNC_80196D5C_COUNT) {
        addPrim(&D_801A7588->unk4C[arg0], arg1);
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80196D5C);
#endif

void func_80196DC0(void) {
}

void func_80196DC8(void) {
}

void func_80196DD0(void) {
}

void func_80196DD8(void) {
}

void func_80196DE0(void) {
}

void func_80196DE8(void) {
}

void func_80196DF0(void) {
}

void func_80196DF8(void) {
}

void func_80196E00(void) {
}

void func_80196E08(void) {
}

void func_80196E10(void) {
}

void func_80196E18(void) {
}

void func_80196E20(void) {
}

void func_80196E28(void) {
    s16 *args;
    s32 *file;
    D_801A75A0_Struct_UnkBC_Struct *block;
    D_801A75A0_Struct *entry;

    if (D_801A75A0->unkB8[1].word == 0) {
        args = D_801A75A0->unkB8[0].ptr;
        D_801A75A0->unkB8[1].unkBCPtr = func_80195D94(args[0]);
        func_80191D2C(args[1]);
        D_801A75A0->unkB8[2].word = D_801A7584->unkF0.fields.unk0.word;
        if (D_801A75A0->unkB8[3].ptr != NULL) {
            args = D_801A75A0->unkB8[3].ptr;
            block = D_801A75A0->unkB8[1].unkBCPtr;
            file = func_801916FC(args[1]);
            D_801A7584->unkF0.files.unk4 = (D_801A7584_Struct_UnkF0_File *)((u8 *)file + file[2]);
            file = func_801916FC(args[0]);
            D_801A7584->unkF0.files.unk0 = (D_801A7584_Struct_UnkF0_File *)((u8 *)file + file[2]);
            D_801A7584->unkF0.fields.unk8 = args[2];
            D_801A7584->unkF0.fields.unkC.word = args[3];
            func_80196474();
            block->unk4 = D_801A7584->unkF0.fields.unkC.word;
        }
    }
    if (D_801A75A0->unkB8[3].ptr != NULL) {
        args = D_801A75A0->unkB8[3].ptr;
        block = D_801A75A0->unkB8[1].unkBCPtr;
        entry = func_801911DC(args[4]);
        file = func_801916FC(args[0]);
        D_801A7584->unkF0.files.unk0 = (D_801A7584_Struct_UnkF0_File *)((u8 *)file + file[2]);
        D_801A7584->unkF0.fields.unk8 = block->unk4;
        D_801A7584->unkD0.words[4] = entry->unk94.vx;
        D_801A7584->unkD0.words[5] = entry->unk94.vy;
        D_801A7584->unkD0.words[6] = entry->unk94.vz;
        func_801966E4();
    }
    func_80192D90();
    func_80195EFC(D_801A75A0->unkB8[1].unkBCPtr);
    block = D_801A75A0->unkB8[1].unkBCPtr;
    args = D_801A75A0->unkB8[0].ptr;
    D_801A7584->unkF0.fields.unk0.word = (s32)block;
    D_801A7584->unkF0.fields.unk4 = args[2];
    D_801A7584->unkF0.fields.unk8 = args[1];
    func_80197014();
    block->unk0++;
}

void func_80197014(void) {
    D_801A75A0_Struct_UnkBC_Struct *block = (D_801A75A0_Struct_UnkBC_Struct *)D_801A7584->unkF0.fields.unk0.word;
    D_801A75A0_Struct *entry;
    struct EffectAttachment *attach;
    EffectMesh *mesh;
    func_800BB1B4_arg1 *arg;
    EffectJoint *joints;
    MATRIX *mtx;
    func_800BB368_out *points;
    RECT *rect;
    u32 *list;
    func_80197014_data data;
    s32 value;
    s32 part;
    s32 i;
    s32 count;
    s32 parts;
    s32 j;

    D_801A7584->unk80.fields.unk4 = (s32)block;
    entry = func_801911DC(D_801A7584->unkF0.fields.unk4);
    func_80191D2C(D_801A7584->unkF0.fields.unk8);
    rect = D_801A7584->unkF0.fields.unk0.rectPtr;
    value = rect->x;
    part = rect->y;
    data.word = value << 7;
    part <<= 12;
    data.word |= part;
    value = (~rect->w + 1) & 0xF8;
    data.word |= value >> 3;
    value = (~rect->h + 1) & 0xF8;
    part = value << 2;
    data.word |= part;
    D_801A7584->unk80.vec.vz = data.word | 0xE2000000;
    D_801A7584->unk78 = entry->unk8C.pad;
    D_801A7584->unk7C = entry->unk94.pad;
    D_801A7584->unk80.vec.vx = entry->unkCC;
    D_801A7584->unk70 = D_801A75A0->unk8C.pad;
    D_801A7584->unk74 = D_801A75A0->unk94.pad;
    D_801A7584->unk68.structPtr = D_801A758C->unk74.structPtr;
    mesh = &block->unk30;
    arg = &block->unk40.arg;
    attach = (struct EffectAttachment *)&block->unk10;
    list = mesh->parts;
    count = *list++;
    joints = mesh->skeleton->joints;
    for (i = 0; i < count; i++) {
        func_80192D90();
        func_800BC420(attach);
        func_800BD1B4(attach, (MATRIX *)&D_801A7584->unkD0.words[4]);
        data.ptr = (s16 *)((u8 *)mesh->parts + *list++);
        points = D_801A7584->unk68.structPtr;
        D_801A7584->unk80.vec.pad = data.word;
        parts = *data.ptr++;
        for (j = 0; j < parts; j++) {
            mtx = &joints[*data.ptr++].mtx;
            SetRotMatrix(mtx);
            SetTransMatrix(mtx);
            func_801953DC(data.ptr, points);
            data.ptr = (s16 *)D_801A7584->unkF0.fields.unk8;
            points = (func_800BB368_out *)D_801A7584->unkF0.fields.unkC.word;
        }
        D_801A7584->unk6C.word = D_801A7584->unkF0.fields.unkC.word;
        data.saved = D_801A75A0;
        D_801A75A0 = entry;
        func_80192D90();
        D_801A75A0 = data.saved;
        func_800BC420(attach);
        func_800BD1B4(attach, (MATRIX *)&D_801A7584->unkD0.words[4]);
        data.ptr = (s16 *)D_801A7584->unk80.vec.pad;
        points = (func_800BB368_out *)D_801A7584->unk6C.word;
        parts = *data.ptr++;
        for (j = 0; j < parts; j++) {
            mtx = &joints[*data.ptr++].mtx;
            SetRotMatrix(mtx);
            SetTransMatrix(mtx);
            func_801953DC(data.ptr, points);
            data.ptr = (s16 *)D_801A7584->unkF0.fields.unk8;
            points = (func_800BB368_out *)D_801A7584->unkF0.fields.unkC.word;
        }
        data.ptr = (s16 *)(((intrptr_t)data.ptr + 3) & ~3);
        arg->unk08 = *data.ptr++;
        arg->unk0A = *data.ptr++;
        arg->unk0C = *data.ptr++;
        arg->unk0E = *data.ptr;
        data.ptr += 3;
        arg->unk00 = data.ptr;
        func_80197350();
    }
}

#ifdef NON_MATCHING
void func_80197350(void) {
    func_800BB1B4_arg1 *mesh;
    func_8019688C_triangle *triangle;
    func_8019688C_quad *quad;
    func_80197350_triangle *packet3;
    func_80197350_quad *packet4;
    POLY_FT3 *poly3;
    POLY_FT4 *poly4;
    func_800BB368_out *vertices;
    func_800BB368_out *vertex0;
    func_800BB368_out *vertex1;
    func_800BB368_out *vertex2;
    func_800BB368_out *vertex3;
    func_800BB368_out *uvs;
    DVECTOR *uv;
    s32 index0;
    s32 index1;
    s32 index2;
    s32 index3;
    s32 xy0;
    s32 xy1;
    s32 xy2;
    s32 xy3;
    s32 depth;
    s32 i;

    D_801A7584->unkF0.fields.unk4 = D_801A758C->unk7C;
    D_801A7584->unkF0.fields.unkC.word = D_801A75A0->unkDE;
    D_801A7584->unkD0.words[4] = (s32)D_801A7588->unk38;
    D_801A7584->unkD0.words[6] = (D_801A75A0->unkCC & FUNC_80197350_MASK_2FFFFFF) | FUNC_80197350_VALUE_24000000;
    mesh = &D_801A7584->unk80.parts.unk4->unk40.arg;
    D_801A7584->unkD0.halves[0] = mesh->unk08;
    i = D_801A7584->unkD0.halves[0];
    D_801A7584->unkD0.halves[1] = mesh->unk0A;
    triangle = (func_8019688C_triangle *)mesh->unk00;
    packet3 = (func_80197350_triangle *)D_801A758C->unk7C;
    for (; i > 0; i--) {
        index0 = triangle->unk0[0] & FUNC_8019688C_MASK_FFF;
        index1 = triangle->unk0[1] & FUNC_8019688C_MASK_FFF;
        index2 = triangle->unk0[2] & FUNC_8019688C_MASK_FFF;
        vertices = D_801A7584->unk68.structPtr;
        vertex0 = &vertices[index0];
        vertex1 = &vertices[index1];
        vertex2 = &vertices[index2];
        xy0 = vertex0->unk0;
        xy1 = vertex1->unk0;
        xy2 = vertex2->unk0;
        if (NormalClip(xy0, xy1, xy2) >= 0) {
            poly3 = &packet3->unk30;
            setlen(poly3, 7);
            setlen(packet3, 11);
            packet3->unk8.tag = 0;
            packet3->unk28[0] = FUNC_80197350_VALUE_E2000000;
            packet3->unk28[1] = 0;
            *(s32 *)&packet3->unk8.x0 = xy0;
            *(s32 *)&packet3->unk30.x0 = xy0;
            *(s32 *)&packet3->unk8.x1 = xy1;
            *(s32 *)&packet3->unk30.x1 = xy1;
            *(s32 *)&packet3->unk8.x2 = xy2;
            *(s32 *)&packet3->unk30.x2 = xy2;
            depth = (s16)vertex0->unk4 + (s16)vertex1->unk4 + (s16)vertex2->unk4;
            depth = depth / 3 >> 4;
            uvs = D_801A7584->unk6C.structPtr;
            uv = (DVECTOR *)&uvs[index0];
            packet3->unk8.u0 = uv->vx;
            packet3->unk8.v0 = uv->vy;
            uv = (DVECTOR *)&uvs[index1];
            packet3->unk8.u1 = uv->vx;
            packet3->unk8.v1 = uv->vy;
            uv = (DVECTOR *)&uvs[index2];
            packet3->unk8.u2 = uv->vx;
            packet3->unk8.v2 = uv->vy;
            *(u16 *)&packet3->unk30.u0 = triangle->unk8;
            *(u16 *)&packet3->unk30.u1 = triangle->unkC;
            *(u16 *)&packet3->unk30.u2 = triangle->unk6;
            packet3->unk30.tpage = triangle->unkE;
            packet3->unk30.clut = triangle->unkA;
            *(s32 *)&packet3->unk30.r0 = D_801A7584->unkD0.words[6];
            packet3->unk8.tpage = D_801A7584->unk78;
            packet3->unk8.clut = D_801A7584->unk7C;
            *(s32 *)&packet3->unk8.r0 = D_801A7584->unk80.parts.unk0 | FUNC_80197350_VALUE_24000000;
            packet3->unk4 = D_801A7584->unk80.parts.unk8;
            AddPrim(&D_801A7588->unk4C[depth], packet3);
            packet3++;
            AddPrim(&D_801A7588->unk4C[depth], poly3);
        }
        triangle++;
    }
    quad = (func_8019688C_quad *)triangle;
    packet4 = (func_80197350_quad *)packet3;
    D_801A7584->unkD0.words[6] = (D_801A7584->unkD0.words[6] & FUNC_80197350_MASK_2FFFFFF) |
                                 FUNC_80197350_VALUE_2C000000;
    for (i = D_801A7584->unkD0.halves[1]; i > 0; i--) {
        index0 = quad->unk0[0] & FUNC_8019688C_MASK_FFF;
        index1 = quad->unk0[1] & FUNC_8019688C_MASK_FFF;
        index2 = quad->unk0[2] & FUNC_8019688C_MASK_FFF;
        vertices = D_801A7584->unk68.structPtr;
        vertex0 = &vertices[index0];
        vertex1 = &vertices[index1];
        vertex2 = &vertices[index2];
        xy0 = vertex0->unk0;
        xy1 = vertex1->unk0;
        xy2 = vertex2->unk0;
        if (NormalClip(xy0, xy1, xy2) >= 0) {
            poly4 = &packet4->unk38;
            setlen(poly4, 9);
            setlen(packet4, 13);
            packet4->unk8.tag = 0;
            packet4->unk30[0] = FUNC_80197350_VALUE_E2000000;
            packet4->unk30[1] = 0;
            index3 = quad->unk0[3] & FUNC_8019688C_MASK_FFF;
            vertex3 = &vertices[index3];
            xy3 = vertex3->unk0;
            *(s32 *)&packet4->unk8.x0 = xy0;
            *(s32 *)&packet4->unk38.x0 = xy0;
            *(s32 *)&packet4->unk8.x1 = xy1;
            *(s32 *)&packet4->unk38.x1 = xy1;
            *(s32 *)&packet4->unk8.x2 = xy2;
            *(s32 *)&packet4->unk38.x2 = xy2;
            *(s32 *)&packet4->unk8.x3 = xy3;
            *(s32 *)&packet4->unk38.x3 = xy3;
            depth = (s16)vertex0->unk4 + (s16)vertex1->unk4 + (s16)vertex2->unk4 + (s16)vertex3->unk4;
            depth = depth / 4 >> 4;
            uvs = D_801A7584->unk6C.structPtr;
            uv = (DVECTOR *)&uvs[index0];
            packet4->unk8.u0 = uv->vx;
            packet4->unk8.v0 = uv->vy;
            uv = (DVECTOR *)&uvs[index1];
            packet4->unk8.u1 = uv->vx;
            packet4->unk8.v1 = uv->vy;
            uv = (DVECTOR *)&uvs[index2];
            packet4->unk8.u2 = uv->vx;
            packet4->unk8.v2 = uv->vy;
            uv = (DVECTOR *)&uvs[index3];
            packet4->unk8.u3 = uv->vx;
            packet4->unk8.v3 = uv->vy;
            *(u16 *)&poly4->u0 = quad->unk8;
            *(u16 *)&poly4->u1 = quad->unkC;
            *(u16 *)&poly4->u2 = quad->unk10;
            *(u16 *)&poly4->u3 = quad->unk12;
            poly4->tpage = quad->unkE;
            poly4->clut = quad->unkA;
            *(s32 *)&poly4->r0 = D_801A7584->unkD0.words[6];
            packet4->unk8.tpage = D_801A7584->unk78;
            packet4->unk8.clut = D_801A7584->unk7C;
            *(s32 *)&packet4->unk8.r0 = D_801A7584->unk80.parts.unk0 | FUNC_80197350_VALUE_2C000000;
            packet4->unk4 = D_801A7584->unk80.parts.unk8;
            AddPrim(&D_801A7588->unk4C[depth], packet4);
            packet4++;
            AddPrim(&D_801A7588->unk4C[depth], poly4);
        }
        quad++;
    }
    D_801A758C->unk7C = (s32)packet4;
}
#else
INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80197350);
#endif

void func_80197938(void) {
}

void func_80197940(void) {
}

void func_80197948(void) {
}

void func_80197950(void) {
}

void func_80197958(void) {
}

void func_80197960(void) {
}

void func_80197968(void) {
}

void func_80197970(void) {
}

void func_80197978(void) {
}

void func_80197980(void) {
    D_801A75A0->unk18.bytes[0] = 0;
    D_801A75A0->unk48 = 0;
    func_80191188(4);
    D_801A75A4++;
}

#ifdef NON_MATCHING
void func_801979C4(void) {
    POLY_F4 *poly;
    DR_MODE *mode;
    s32 depth = 0;
    s32 red;
    s32 green;
    s32 blue;
    u32 colour;

    if (D_801A75A0->unkDE & 0x60) {
        depth = D_801A75A0->unkB8[2].word;
    }
    ((func_80197E78_view *)D_801A7584)->unkF0.word = getTPage(0, 1, 0, 0);
    red = D_801A75A0->unk94.vx;
    green = D_801A75A0->unk94.vy;
    blue = D_801A75A0->unk94.vz;
    if (red < 0) {
        red = -red;
        ((func_80197E78_view *)D_801A7584)->unkF0.word = getTPage(0, 2, 0, 0);
    }
    if (red > 255) {
        red = 255;
    }
    if (green < 0) {
        green = -green;
        ((func_80197E78_view *)D_801A7584)->unkF0.word = getTPage(0, 2, 0, 0);
    }
    if (green > 255) {
        green = 255;
    }
    if (blue < 0) {
        blue = -blue;
        ((func_80197E78_view *)D_801A7584)->unkF0.word = getTPage(0, 2, 0, 0);
    }
    if (blue > 255) {
        blue = 255;
    }
    poly = (POLY_F4 *)D_801A758C->unk7C;
    setlen(poly, 5);
    colour = red | (green << 8) | (blue << 16);
    if (colour == 0) {
        return;
    }
    *(u32 *)&poly->r0 = colour | 0x2A000000;
    setXYWH(poly, 0, 0, 320, 256);
    addPrim(&D_801A7588->unk4C[depth], poly);
    mode = (DR_MODE *)((POLY_F4 *)PSX_LINK_ADDR(poly) + 1);
    SetDrawMode(mode, 0, 0, ((func_80197E78_view *)D_801A7584)->unkF0.word, NULL);
    addPrim(&D_801A7588->unk4C[0], mode);
    D_801A758C->unk7C = (s32)(mode + 1);
}
#else
INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801979C4);
#endif

void func_80197BCC(void) {
}

void func_80197BD4(void) {
}

void func_80197BDC(void) {
}

void func_80197BE4(void) {
}

void func_80197BEC(void) {
    D_801A7584->unk20.unk28 = 0;
    D_801A7584->unk20.unk24.word = 0;
    D_801A7584->unk20.unk20 = 0;
    D_801A7584->unk20.unk2C = D_801A75A0->unkB8[1].ptr;
    func_80192CE4();
    func_80197E78(NULL);
}

void func_80197C34(void) {
    D_801A7584->unk20.unk2C = D_801A75A0->unkB8[1].ptr;
    D_801A7584->unk20.unk28 = 0;
    D_801A7584->unk20.unk24.word = 0;
    D_801A7584->unk20.unk20 = 0;
    func_80192D90();
    func_80197E78(NULL);
}

void func_80197C7C(void) {
    s16 *dest;

    D_801A7584->unk20.unk2C = D_801A75A0->unkB8[1].ptr;
    D_801A7584->unk20.unk28 = 0;
    D_801A7584->unk20.unk24.word = 0;
    D_801A7584->unk20.unk20 = 0;
    func_80193030();
    dest = D_801A7584->unk20.unk0.half;
    dest[0] = D_801A75A0->unk94.vx;
    dest[1] = D_801A75A0->unk94.vy;
    dest[2] = D_801A75A0->unk94.vz;
    dest[3] = D_801A75A0->unkB8[2].half[1];
    func_80197E78(dest);
}

void func_80197D04(void) {
    MATRIX *matrix;
    D_801A7584_Struct *unk5C;

    SetRotMatrix(&D_801A7730[0].mtx);
    SetTransMatrix(&D_801A7730[0].mtx);
    gte_ldv0(&D_801A75A0->unk94);
    gte_rt();
    gte_mvlvtr();
    matrix = &D_801A7584->unk20.unk0.mtx;
    RotMatrix(&D_801A75A0->unk8C, matrix);
    MulMatrix2(&D_801A7730[0].mtx, matrix);
    SetRotMatrix(matrix);
    unk5C = D_801A7584;
    unk5C->unk20.unk20 = unk5C->unk20.unk24.word = unk5C->unk20.unk28 = D_801A75A0->unkB8[0].word;
    unk5C->unk20.unk2C = D_801A75A0->unkB8[1].ptr;
    func_80197E78(NULL);
}

void func_80197DE8(void) {
    D_801A75A0_Struct *src = D_801A75A0;
    SVECTOR *rotation = &D_801A7584->unk90.sv;

    rotation->vx = src->unk8C.vx;
    rotation->vy = src->unk8C.vy;
    rotation->vz = 0;
    func_80193268(&src->unk94, rotation, src->unk8C.vz * 16, 0);
    D_801A7584->unk20.unk28 = 0;
    D_801A7584->unk20.unk24.word = 0;
    D_801A7584->unk20.unk20 = 0;
    D_801A7584->unk20.unk2C = D_801A75A0->unkB8[1].ptr;
    func_80197E78(NULL);
}

void func_80197E70(void) {
}

#ifdef NON_MATCHING
void func_80197E78(s16 *arg0) {
    func_80197E78_view *view = (func_80197E78_view *)D_801A7584;
    func_80197E78_mesh *mesh;
    func_80197E78_mesh *mesh0;
    func_80197E78_mesh *mesh1;
    func_80197E78_vertex *out;
    D_801A75A0_Struct *entry;
    SVECTOR *source;
    SVECTOR *from;
    SVECTOR *to;
    SVECTOR *cues;
    SVECTOR *result;
    SVECTOR vert;
    s16 *part;
    func_80197E78_part *group;
    s32 count;
    s32 depth;
    s32 flags;
    s32 type;
    s32 mode;
    s32 bias;
    s32 scaleX;
    s32 scaleY;
    s32 scaleZ;
    s32 limitY;

    view->unk60 = (void *)D_801A758C->unk7C;
    view->unk50 = D_801A75A0->unk8C.pad | 0xE1000200;
    view->unk54 = D_801A75A0->unk94.pad;
    view->unk84 = D_801A75A0->unkCC & FUNC_80191B00_MASK_2FFFFFF;
    view->unk8C = view->unk84 & D_801A75A0_STRUCT_UNKCC_FLAG_2000000;
    view->unk5C = D_801A7588->unk4C;
    view->unk90 = D_801A75A0->unkDE;
    view->unk94 = D_801A75A0->unkB8[2].half[0];
    view->unk98 = (u16)D_801A75A0->unk9E;
    mesh = (func_80197E78_mesh *)D_801A75A0->unkD8;
    view->unk68 = mesh;
    view->unk6C = GET_OFFSET(void, mesh, mesh->unk8);
    view->unk74 = GET_OFFSET(SVECTOR, mesh, mesh->unk14);
    view->unk78 = GET_OFFSET(SVECTOR, mesh, mesh->unk1C);
    view->unk7C = (func_80197E78_vertex *)D_801A758C->unk74.word;
    view->unk80 = (SVECTOR *)&view->unk7C[mesh->unk18];
    view->unk88 = &view->unk80[mesh->unk20];
    if (view->unk4C != NULL) {
        part = view->unk4C;
        entry = func_801911DC(part[0]);
        mesh0 = (func_80197E78_mesh *)func_801916FC(part[1]);
        mesh1 = (func_80197E78_mesh *)func_801916FC(part[2]);
        view = (func_80197E78_view *)D_801A7584;
        view->unkE0.vx = entry->unk94.vx;
        view->unkE0.vy = entry->unk94.vy;
        view->unkE0.vz = entry->unk94.vz;
        flags = mesh0->unk0 & mesh1->unk0;
        if (flags & 0x2) {
            view->unk74 = (SVECTOR *)view->unk7C;
            view->unkF0.from = GET_OFFSET(SVECTOR, mesh0, mesh0->unk14);
            view->unkF4 = GET_OFFSET(SVECTOR, mesh1, mesh1->unk14);
            view->unkF8 = mesh0->unk18;
            from = view->unkF0.from;
            to = view->unkF4;
            result = (SVECTOR *)view->unk7C;
            count = view->unkF8;
            do {
                result->vx = ((s16)view->unkE0.vx * (to->vx - from->vx) >> 8) + from->vx;
                result->vy = ((s16)view->unkE0.vy * (to->vy - from->vy) >> 8) + from->vy;
                result->vz = ((s16)view->unkE0.vz * (to->vz - from->vz) >> 8) + from->vz;
                from++;
                to++;
                result++;
            } while (--count > 0);
        }
        if (flags & 0x4) {
            result = view->unk80;
            view->unk78 = result;
            from = GET_OFFSET(SVECTOR, mesh0, mesh0->unk1C);
            to = GET_OFFSET(SVECTOR, mesh1, mesh1->unk1C);
            for (count = mesh0->unk20; count > 0; count--, from++, to++, result++) {
                result->vx = from->vx + (to->vx - from->vx) * view->unkE0.vx / 256;
                result->vy = from->vy + (to->vy - from->vy) * view->unkE0.vy / 256;
                result->vz = from->vz + (to->vz - from->vz) * view->unkE0.vz / 256;
            }
        }
    }
    if (arg0 != NULL && (arg0[3] & 0xC)) {
        view = (func_80197E78_view *)D_801A7584;
        result = (SVECTOR *)view->unk7C;
        source = view->unk74;
        view->unk74 = result;
        // Every y is held at arg0[1] or above it, or at arg0[1] or below it.
        flags = arg0[3] & 0x8;
        limitY = arg0[1];
        for (count = view->unk68->unk18; count > 0; count--, source++, result++) {
            if (flags ? limitY < source->vy : source->vy < limitY) {
                result->vy = limitY;
            } else {
                result->vy = source->vy;
            }
            result->vx = source->vx;
            result->vz = source->vz;
        }
    }
    view = (func_80197E78_view *)D_801A7584;
    source = view->unk74;
    out = view->unk7C;
    cues = view->unk88;
    count = view->unk68->unk18;
    mode = view->unk90 & 0x60;
    bias = view->unk94;
    scaleX = view->unk40;
    scaleY = view->unk44;
    scaleZ = view->unk48;
    if ((scaleX | scaleY | scaleZ) == 0) {
        if (!(D_801A75A0->unk4C & 0x2)) {
            do {
                vert = *source++;
                vert.pad = 0;
                gte_ldv0(&vert);
                gte_rtps();
                gte_stsxy(&out->unk0);
                gte_stsz(&depth);
                gte_stdp(cues);
                gte_stflg(&flags);
                if (mode) {
                    if (mode & 0x20) {
                        depth = bias;
                    } else {
                        depth = (depth >> 2) + bias;
                    }
                } else {
                    depth >>= 2;
                }
                out->unk4.word = flags << 4;
                out->unk4.half.unk0 = depth;
                out++;
                cues++;
            } while (--count > 0);
        } else {
            do {
                vert = *source++;
                vert.pad = 0;
                gte_ldv0(&vert);
                gte_rtps();
                gte_stsxy(&out->unk0);
                gte_stdp(cues);
                flags = 0;
                if ((s16)out->unk0 < 0) {
                    flags |= 0x8;
                } else if ((s16)out->unk0 >= 320) {
                    flags |= 0x2;
                }
                if (out->unk0 >> 16 < 0) {
                    flags |= 0x4;
                } else if (out->unk0 >> 16 >= 224) {
                    flags |= 0x1;
                }
                out->unk4.half.unk2 = flags;
                gte_stsz(&depth);
                if (mode) {
                    if (mode & 0x20) {
                        depth = bias;
                    } else {
                        depth = (depth >> 2) + bias;
                    }
                } else {
                    depth >>= 2;
                }
                out->unk4.half.unk0 = depth;
                out++;
                cues++;
            } while (--count > 0);
        }
    } else {
        do {
            vert.vx = source->vx * scaleX >> 12;
            vert.vy = source->vy * scaleY >> 12;
            *(s32 *)&vert.vz = source->vz * scaleZ >> 12;
            source++;
            gte_ldv0(&vert);
            gte_rtps();
            gte_stsxy(&out->unk0);
            gte_stsz(&depth);
            gte_stdp(cues);
            gte_stflg(&flags);
            if (mode) {
                if (mode & 0x20) {
                    depth = bias;
                } else {
                    depth = (depth >> 2) + bias;
                }
            } else {
                depth >>= 2;
            }
            // the original keeps this where the x scale was, so every later vertex uses it as its scale
            scaleX = flags << 4;
            out->unk4.word = scaleX;
            out->unk4.half.unk0 = depth;
            out++;
            cues++;
        } while (--count > 0);
    }
    if (D_801A75A0->unkE1 != 0) {
        view->unkF0.word = (view->unk84 & 0xFF000000) | 0x808080;
        gte_ldrgb(&view->unkF0.word);
        result = view->unk80;
        source = view->unk78;
        count = view->unk68->unk20;
        do {
            gte_ldv0(source);
            gte_nccs();
            gte_strgb(result);
            source++;
            result++;
        } while (--count > 0);
    }
    while (1) {
        view = (func_80197E78_view *)D_801A7584;
        group = view->unk6C;
        if (group->unk2 == -1) {
            break;
        }
        view->unk70 = group->unk2;
        view->unk6C = group + 1;
        type = group->unk0;
        view->unk58 = (u8 *)view->unk6C + D_801A3368[type] * view->unk70;
        if (D_801A75A0->unk4C & 0x2) {
            type += 20;
        }
        if (D_801A75A0->unk4C & 0x4) {
            type += 40;
        }
        D_801A3278[type]();
        view = (func_80197E78_view *)D_801A7584;
        view->unk6C = view->unk58;
    }
    D_801A758C->unk7C = (s32)view->unk60;
}
#else
INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80197E78);
#endif

void func_80198734(void) {
}

void func_8019873C(void) {
}

#ifdef NON_MATCHING
void func_80198744(void) {
    func_80197E78_view *view;
    func_80197E78_vertex *verts[3];
    func_80198744_record *record;
    POLY_G3 *poly;
    func_80198DA4_mode *mode;
    u32 *ot;
    s32 xy[3];
    u32 *table;
    s32 bothSides;
    s32 count;
    s32 clip;
    s32 flags;
    s32 depth;
    u32 colour;
    s32 i;

    ((func_80197E78_view *)D_801A7584)->unk84 = 0x32000000;
    view = (func_80197E78_view *)D_801A7584;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_80197E78_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 3; i++) {
            verts[i] = GET_OFFSET(func_80197E78_vertex, view->unk7C, record->unkE[i]);
            xy[i] = verts[i]->unk0;
        }
        *(s32 *)&poly->x0 = xy[0];
        *(s32 *)&poly->x1 = xy[1];
        *(s32 *)&poly->x2 = xy[2];
        if (!bothSides) {
            gte_ldsxy3(xy[0], xy[1], xy[2]);
            gte_nclip();
            gte_stopz(&clip);
            if (clip < 0) {
                continue;
            }
        }
        flags = verts[0]->unk4.word | verts[1]->unk4.word | verts[2]->unk4.word;
        if ((flags >> 16) & FUNC_80197E78_CLIP_MASK) {
            continue;
        }
        depth = (verts[0]->unk4.word + verts[1]->unk4.word + verts[2]->unk4.word) & 0xFFFF;
        ot = &table[((depth / 3) & 0x3FFC) >> 2];
        setlen(poly, 6);
        colour = record->unk0[0] | view->unk84;
        gte_ldrgb(&colour);
        gte_ldv0(GET_OFFSET(SVECTOR, view->unk78, record->unkC));
        gte_nccs();
        gte_strgb(&poly->r0);
        colour = record->unk0[1] | view->unk84;
        gte_ldrgb(&colour);
        gte_ldv0(GET_OFFSET(SVECTOR, view->unk78, record->unkC));
        gte_nccs();
        gte_strgb(&poly->r1);
        colour = record->unk0[2] | view->unk84;
        gte_ldrgb(&colour);
        gte_ldv0(GET_OFFSET(SVECTOR, view->unk78, record->unkC));
        gte_nccs();
        gte_strgb(&poly->r2);
        addPrim(ot, poly);
        mode = (func_80198DA4_mode *)((POLY_G3 *)PSX_LINK_ADDR(poly) + 1);
        mode->tag = 2 << 24;
        mode->unk4 = view->unk50;
        mode->unk8 = 0;
        addPrim(ot, mode);
        poly = (POLY_G3 *)((func_80198DA4_mode *)PSX_LINK_ADDR(mode) + 1);
    } while (record++, --count > 0);
    view->unk60 = poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80198744);
#endif

void func_801989A4(void) {
}

void func_801989AC(void) {
}

void func_801989B4(void) {
}

void func_801989BC(void) {
}

void func_801989C4(void) {
}

#ifdef NON_MATCHING
void func_801989CC(void) {
    func_80197E78_view *view;
    func_80197E78_vertex *verts[3];
    s32 xy[3];
    func_801989CC_record *record;
    POLY_FT3 *poly;
    u32 *ot;
    u32 *table;
    s32 bothSides;
    s32 count;
    s32 clip;
    s32 flags;
    s32 depth;
    u32 colour;
    s32 clut;
    u16 uv0;
    u16 uv1;
    u16 uv2;
    s32 i;

    func_80199628(((func_80197E78_view *)D_801A7584)->unk84);
    view = (func_80197E78_view *)D_801A7584;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_80197E78_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 3; i++) {
            verts[i] = GET_OFFSET(func_80197E78_vertex, view->unk7C, record->unkA[i]);
            xy[i] = verts[i]->unk0;
        }
        *(s32 *)&poly->x0 = xy[0];
        *(s32 *)&poly->x1 = xy[1];
        *(s32 *)&poly->x2 = xy[2];
        if (!bothSides) {
            gte_ldsxy3(xy[0], xy[1], xy[2]);
            gte_nclip();
            gte_stopz(&clip);
            if (clip < 0) {
                continue;
            }
        }
        flags = verts[0]->unk4.word | verts[1]->unk4.word | verts[2]->unk4.word;
        if ((flags >> 16) & FUNC_80197E78_CLIP_MASK) {
            continue;
        }
        depth = ((verts[0]->unk4.word + verts[1]->unk4.word + verts[2]->unk4.word) & 0xFFFF) / 3;
        ot = &table[(depth & 0x3FFC) >> 2];
        setlen(poly, 7);
        clut = view->unk54;
        poly->tpage = view->unk50 | record->unk12;
        uv0 = record->unk4[0];
        poly->clut = record->unk10 + clut;
        uv1 = record->unk4[1];
        uv2 = record->unk4[2];
        *(u16 *)&poly->u0 = uv0 + view->unk98;
        *(u16 *)&poly->u1 = uv1 + view->unk98;
        *(u16 *)&poly->u2 = uv2 + view->unk98;
        colour = record->unk0 | 0x24000000 | view->unk8C;
        gte_ldrgb(&colour);
        gte_nccs();
        gte_strgb(&poly->r0);
        addPrim(ot, poly);
        poly = (POLY_FT3 *)PSX_LINK_ADDR(poly) + 1;
    } while (record++, --count > 0);
    view->unk60 = poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801989CC);
#endif

#ifdef NON_MATCHING
void func_80198BA0(void) {
    func_80197E78_view *view;
    func_80197E78_vertex *verts[3];
    s32 xy[3];
    func_80198BA0_record *record;
    POLY_GT3 *poly;
    u32 *ot;
    u32 *table;
    s32 bothSides;
    s32 count;
    s32 clip;
    s32 flags;
    s32 depth;
    u32 colour;
    s32 clut;
    u16 uv0;
    u16 uv1;
    u16 uv2;
    s32 i;

    func_80199628(((func_80197E78_view *)D_801A7584)->unk84);
    view = (func_80197E78_view *)D_801A7584;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_80197E78_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 3; i++) {
            verts[i] = GET_OFFSET(func_80197E78_vertex, view->unk7C, record->unk12[i]);
            xy[i] = verts[i]->unk0;
        }
        *(s32 *)&poly->x0 = xy[0];
        *(s32 *)&poly->x1 = xy[1];
        *(s32 *)&poly->x2 = xy[2];
        if (!bothSides) {
            gte_ldsxy3(xy[0], xy[1], xy[2]);
            gte_nclip();
            gte_stopz(&clip);
            if (clip < 0) {
                continue;
            }
        }
        flags = verts[0]->unk4.word | verts[1]->unk4.word | verts[2]->unk4.word;
        if ((flags >> 16) & FUNC_80197E78_CLIP_MASK) {
            continue;
        }
        depth = ((verts[0]->unk4.word + verts[1]->unk4.word + verts[2]->unk4.word) & 0xFFFF) / 3;
        ot = &table[(depth & 0x3FFC) >> 2];
        setlen(poly, 9);
        clut = view->unk54;
        poly->tpage = view->unk50 | record->unk1A;
        uv0 = record->unkC[0];
        poly->clut = record->unk18 + clut;
        *(u16 *)&poly->u0 = uv0;
        uv1 = record->unkC[1];
        uv2 = record->unkC[2];
        *(u16 *)&poly->u1 = uv1;
        *(u16 *)&poly->u2 = uv2;
        colour = record->unk0[0] | 0x34000000 | view->unk8C;
        gte_ldrgb(&colour);
        gte_nccs();
        gte_strgb(&poly->r0);
        gte_ldrgb(&record->unk0[1]);
        gte_nccs();
        gte_strgb(&poly->r1);
        gte_ldrgb(&record->unk0[2]);
        gte_nccs();
        gte_strgb(&poly->r2);
        addPrim(ot, poly);
        poly = (POLY_GT3 *)PSX_LINK_ADDR(poly) + 1;
    } while (record++, --count > 0);
    view->unk60 = poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80198BA0);
#endif

void func_80198D94(void) {
}

void func_80198D9C(void) {
}

#ifdef NON_MATCHING
void func_80198DA4(void) {
    func_80197E78_view *view;
    func_80197E78_vertex *verts[4];
    func_80198DA4_record *record;
    POLY_G4 *poly;
    func_80198DA4_mode *mode;
    SVECTOR *normals;
    SVECTOR *normal;
    u32 *ot;
    s32 xy[4];
    u32 *table;
    s32 bothSides;
    s32 count;
    s32 clip;
    s32 flags;
    s32 depth;
    u32 colour;
    u32 code;
    s32 drawMode;
    s32 i;

    ((func_80197E78_view *)D_801A7584)->unk84 = 0x3A000000;
    view = (func_80197E78_view *)D_801A7584;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_80197E78_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 4; i++) {
            verts[i] = GET_OFFSET(func_80197E78_vertex, view->unk7C, record->unk14[i]);
            xy[i] = verts[i]->unk0;
        }
        *(s32 *)&poly->x0 = xy[0];
        *(s32 *)&poly->x1 = xy[1];
        *(s32 *)&poly->x2 = xy[2];
        *(s32 *)&poly->x3 = xy[3];
        if (!bothSides) {
            gte_ldsxy3(xy[0], xy[1], xy[2]);
            gte_nclip();
            gte_stopz(&clip);
            if (clip < 0) {
                continue;
            }
        }
        flags = verts[0]->unk4.word | verts[1]->unk4.word | verts[2]->unk4.word | verts[3]->unk4.word;
        if ((flags >> 16) & FUNC_80197E78_CLIP_MASK) {
            continue;
        }
        depth = verts[0]->unk4.word + verts[1]->unk4.word + verts[2]->unk4.word + verts[3]->unk4.word;
        ot = &table[((depth >> 2) & 0x3FFC) >> 2];
        setlen(poly, 8);
        // Each colour and normal is read before the colour ahead of it is stored.
        code = view->unk84;
        normals = view->unk78;
        colour = record->unk0[0] | code;
        normal = GET_OFFSET(SVECTOR, normals, record->unk10);
        gte_ldrgb(&colour);
        gte_ldv0(normal);
        colour = record->unk0[1] | code;
        normal = GET_OFFSET(SVECTOR, normals, record->unk10);
        gte_nccs();
        gte_strgb(&poly->r0);
        gte_ldrgb(&colour);
        gte_ldv0(normal);
        colour = record->unk0[2] | code;
        normal = GET_OFFSET(SVECTOR, normals, record->unk10);
        gte_nccs();
        gte_strgb(&poly->r1);
        gte_ldrgb(&colour);
        gte_ldv0(normal);
        colour = record->unk0[3] | code;
        normal = GET_OFFSET(SVECTOR, normals, record->unk10);
        gte_nccs();
        gte_strgb(&poly->r2);
        gte_ldrgb(&colour);
        gte_ldv0(normal);
        drawMode = view->unk50;
        gte_nccs();
        gte_strgb(&poly->r3);
        addPrim(ot, poly);
        poly = (POLY_G4 *)PSX_LINK_ADDR(poly) + 1;
        mode = (func_80198DA4_mode *)poly;
        mode->tag = 2 << 24;
        mode->unk4 = drawMode;
        mode->unk8 = 0;
        addPrim(ot, mode);
        poly = (POLY_G4 *)((func_80198DA4_mode *)PSX_LINK_ADDR(mode) + 1);
    } while (record++, --count > 0);
    view->unk60 = poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80198DA4);
#endif

void func_80198FE0(void) {
}

void func_80198FE8(void) {
}

void func_80198FF0(void) {
}

void func_80198FF8(void) {
}

#ifdef NON_MATCHING
void func_80199000(void) {
    func_80197E78_view *view;
    func_80197E78_vertex *verts[4];
    s32 xy[4];
    func_80199000_record *record;
    func_80199000_prim *poly;
    u32 *ot;
    u32 *table;
    s32 bothSides;
    s32 count;
    s32 clip;
    s32 flags;
    s32 depth;
    u32 colour;
    s32 i;

    func_80199628(((func_80197E78_view *)D_801A7584)->unk84);
    view = (func_80197E78_view *)D_801A7584;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_80197E78_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 4; i++) {
            verts[i] = GET_OFFSET(func_80197E78_vertex, view->unk7C, record->unk10[i]);
            xy[i] = verts[i]->unk0;
        }
        poly->unk10 = xy[0];
        poly->unk18 = xy[1];
        poly->unk20 = xy[2];
        poly->unk28 = xy[3];
        if (!bothSides) {
            gte_ldsxy3(xy[0], xy[1], xy[2]);
            gte_nclip();
            gte_stopz(&clip);
            if (clip < 0) {
                continue;
            }
        }
        flags = verts[0]->unk4.word | verts[1]->unk4.word | verts[2]->unk4.word | verts[3]->unk4.word;
        if ((flags >> 16) & FUNC_80197E78_CLIP_MASK) {
            continue;
        }
        depth = verts[0]->unk4.word + verts[1]->unk4.word + verts[2]->unk4.word + verts[3]->unk4.word;
        ot = &table[((depth >> 2) & 0x3FFC) >> 2];
        setlen(poly, 10);
        poly->unk8 = 0;
        colour = record->unk0[0] | 0x38000000 | view->unk8C;
        gte_ldrgb(&colour);
        gte_nccs();
        poly->unk4 = view->unk50;
        gte_strgb(&poly->unkC);
        gte_ldrgb(&record->unk0[1]);
        gte_nccs();
        gte_strgb(&poly->unk14);
        gte_ldrgb(&record->unk0[2]);
        gte_nccs();
        gte_strgb(&poly->unk1C);
        gte_ldrgb(&record->unk0[3]);
        gte_nccs();
        gte_strgb(&poly->unk24);
        addPrim(ot, poly);
        poly = (func_80199000_prim *)PSX_LINK_ADDR(poly) + 1;
    } while (record++, --count > 0);
    view->unk60 = poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80199000);
#endif

#ifdef NON_MATCHING
void func_801991E0(void) {
    func_80197E78_view *view;
    func_80197E78_vertex *verts[4];
    func_801991E0_record *record;
    POLY_FT4 *poly;
    u32 *ot;
    s32 xy[4];
    u32 *table;
    s32 bothSides;
    s32 count;
    s32 clip;
    s32 flags;
    s32 depth;
    u32 colour;
    s32 clut;
    s32 offset;
    u16 uv0;
    u16 uv1;
    u16 uv2;
    u16 uv3;
    s32 i;

    func_80199628(((func_80197E78_view *)D_801A7584)->unk84);
    view = (func_80197E78_view *)D_801A7584;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_80197E78_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 4; i++) {
            verts[i] = GET_OFFSET(func_80197E78_vertex, view->unk7C, record->unkC[i]);
            xy[i] = verts[i]->unk0;
        }
        *(s32 *)&poly->x0 = xy[0];
        *(s32 *)&poly->x1 = xy[1];
        *(s32 *)&poly->x2 = xy[2];
        *(s32 *)&poly->x3 = xy[3];
        if (!bothSides) {
            gte_ldsxy3(xy[0], xy[1], xy[2]);
            gte_nclip();
            gte_stopz(&clip);
            if (clip < 0) {
                continue;
            }
        }
        flags = verts[0]->unk4.word | verts[1]->unk4.word | verts[2]->unk4.word | verts[3]->unk4.word;
        if ((flags >> 16) & FUNC_80197E78_CLIP_MASK) {
            continue;
        }
        depth = verts[0]->unk4.word + verts[1]->unk4.word + verts[2]->unk4.word + verts[3]->unk4.word;
        ot = &table[((depth >> 2) & 0x3FFC) >> 2];
        setlen(poly, 9);
        clut = view->unk54;
        poly->tpage = view->unk50 | record->unk16;
        uv0 = record->unk4[0];
        poly->clut = record->unk14 + clut;
        offset = view->unk98;
        uv1 = record->unk4[1];
        uv2 = record->unk4[2];
        uv3 = record->unk4[3];
        *(u16 *)&poly->u0 = uv0 + offset;
        *(u16 *)&poly->u1 = uv1 + offset;
        *(u16 *)&poly->u2 = uv2 + offset;
        *(u16 *)&poly->u3 = uv3 + offset;
        colour = record->unk0 | 0x2C000000 | view->unk8C;
        gte_ldrgb(&colour);
        gte_nccs();
        addPrim(ot, poly);
        poly = (POLY_FT4 *)PSX_LINK_ADDR(poly);
        gte_strgb(&poly->r0);
        poly++;
    } while (record++, --count > 0);
    view->unk60 = poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801991E0);
#endif

#ifdef NON_MATCHING
void func_801993C4(void) {
    func_80197E78_view *view;
    func_80197E78_vertex *verts[4];
    func_801993C4_record *record;
    POLY_GT4 *poly;
    u32 *ot;
    s32 xy[4];
    u32 *table;
    s32 bothSides;
    s32 count;
    s32 clip;
    s32 flags;
    s32 depth;
    u32 colour;
    s32 clut;
    s32 offset;
    u16 uv0;
    u16 uv1;
    u16 uv2;
    u16 uv3;
    s32 i;

    func_80199628(((func_80197E78_view *)D_801A7584)->unk84);
    view = (func_80197E78_view *)D_801A7584;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_80197E78_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 4; i++) {
            verts[i] = GET_OFFSET(func_80197E78_vertex, view->unk7C, record->unk18[i]);
            xy[i] = verts[i]->unk0;
        }
        *(s32 *)&poly->x0 = xy[0];
        *(s32 *)&poly->x1 = xy[1];
        *(s32 *)&poly->x2 = xy[2];
        *(s32 *)&poly->x3 = xy[3];
        if (!bothSides) {
            gte_ldsxy3(xy[0], xy[1], xy[2]);
            gte_nclip();
            gte_stopz(&clip);
            if (clip < 0) {
                continue;
            }
        }
        flags = verts[0]->unk4.word | verts[1]->unk4.word | verts[2]->unk4.word | verts[3]->unk4.word;
        if ((flags >> 16) & FUNC_80197E78_CLIP_MASK) {
            continue;
        }
        depth = verts[0]->unk4.word + verts[1]->unk4.word + verts[2]->unk4.word + verts[3]->unk4.word;
        ot = &table[((depth >> 2) & 0x3FFC) >> 2];
        setlen(poly, 12);
        clut = view->unk54;
        poly->tpage = view->unk50 | record->unk22;
        uv0 = record->unk10[0];
        poly->clut = record->unk20 + clut;
        offset = view->unk98;
        uv1 = record->unk10[1];
        uv2 = record->unk10[2];
        uv3 = record->unk10[3];
        *(u16 *)&poly->u0 = uv0 + offset;
        *(u16 *)&poly->u1 = uv1 + offset;
        *(u16 *)&poly->u2 = uv2 + offset;
        *(u16 *)&poly->u3 = uv3 + offset;
        colour = record->unk0[0] | 0x3C000000 | view->unk8C;
        gte_ldrgb(&colour);
        gte_nccs();
        gte_strgb(&poly->r0);
        gte_ldrgb(&record->unk0[1]);
        gte_nccs();
        gte_strgb(&poly->r1);
        gte_ldrgb(&record->unk0[2]);
        gte_nccs();
        gte_strgb(&poly->r2);
        gte_ldrgb(&record->unk0[3]);
        gte_nccs();
        gte_strgb(&poly->r3);
        addPrim(ot, poly);
        poly = (POLY_GT4 *)PSX_LINK_ADDR(poly) + 1;
    } while (record++, --count > 0);
    view->unk60 = poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801993C4);
#endif

void func_801995F0(void) {
}

void func_801995F8(void) {
}

void func_80199600(void) {
}

void func_80199608(void) {
}

void func_80199610(void) {
}

void func_80199618(void) {
}

void func_80199620(void) {
}

void func_80199628(u32 arg0) {
    func_801999CC_view *view = (func_801999CC_view *)D_801A7584;
    func_801999CC_view *vectorView; // reusing view for the last block swaps two registers and breaks the match

    view->unkC0[1].wordArray[0] = ONE;
    view->unkC0[1].wordArray[1] = ONE << 16;
    view->unkC0[1].wordArray[2] = 0;
    view->unkC0[1].wordArray[3] = ONE;
    view->unkC0[1].wordArray[4] = 0;
    SetLightMatrix(&view->unkC0[1].mtx);
    view = (func_801999CC_view *)D_801A7584;
    view->unkC0[1].wordArray[0] = (arg0 & 0xFF) << 5;
    view->unkC0[1].wordArray[1] = (arg0 & 0xFF00) << 13;
    view->unkC0[1].wordArray[3] = ((arg0 >> 16) & 0xFF) << 5;
    SetColorMatrix(&view->unkC0[1].mtx);
    SetBackColor(0, 0, 0);
    vectorView = (func_801999CC_view *)D_801A7584;
    vectorView->unkC0[1].wordArray[0] = (ONE << 16) | ONE;
    vectorView->unkC0[1].wordArray[1] = ONE;
    gte_ldv0(&vectorView->unkC0[1]);
}

void func_801996E8(void) {
}

void func_801996F0(void) {
}

void func_801996F8(void) {
}

void func_80199700(void) {
}

void func_80199708(void) {
}

void func_80199710(void) {
}

void func_80199718(void) {
}

void func_80199720(void) {
}

void func_80199728(void) {
}

void func_80199730(void) {
}

void func_80199738(void) {
}

void func_80199740(void) {
}

void func_80199748(void) {
}

void func_80199750(void) {
}

void func_80199758(void) {
}

void func_80199760(void) {
    D_801A80F0_Struct *matrices = D_801A80F0; // indexing the array directly swaps two registers and breaks the match

    SetRotMatrix(&matrices[D_801A75A0->unkDE & D_801A75A0_STRUCT_UNKDE_MASK_3].mtx);
}

void func_8019979C(void) {
    D_801A80F0_Struct *src = D_801A80F0;
    D_801A80F0_Struct *dst;
    s32 i;

    // The match needs the index added in its own statement; &matrices[...] as in func_80199760 reorders the loads.
    src += D_801A75A0->unkDE & D_801A75A0_STRUCT_UNKDE_MASK_3;
    dst = &D_801A7584->unkD0;
    /**
     * Copies the rotation a word at a time, without the translation. The match needs i to count bytes:
     * indexing an s32 array, in a union or through s32 pointers, makes gcc walk two pointers instead.
     */
    for (i = 0; i < FUNC_8019979C_SIZE; i += sizeof(s32)) {
        *(s32 *)&dst->bytes[i] = *(s32 *)&src->bytes[i];
    }
    D_801A7584->unkF0.vec.vx = D_801A7584->unkF0.vec.vy = D_801A7584->unkF0.vec.vz = D_801A75A0->unkB8[0].word << 4;
    ScaleMatrix(&dst->mtx, &D_801A7584->unkF0.vec);
    SetRotMatrix(&dst->mtx);
}

void func_80199844(void) {
}

void func_8019984C(void) {
}

void func_80199854(void) {
}

void func_8019985C(void) {
    func_801999CC_view *view = (func_801999CC_view *)D_801A7584;
    D_801A7730_Struct *entry = func_801913B4(D_801A75A0->unk9C);
    D_801A7584_Struct_Unk20 *unkC0 = &view->unkC0[0];
    // Using view here breaks the match: D_801A7584 has to be read again after the call.
    MATRIX *matrix = &((func_801999CC_view *)D_801A7584)->unkC0[1].mtx;

    unkC0->parts.unk10.vx = D_801A75A0->unk8C.vx << 4;
    unkC0->parts.unk10.vy = D_801A75A0->unk8C.vy << 4;
    unkC0->parts.unk10.vz = ONE;
    unkC0->parts.unk0.vx = 0x400;
    unkC0->parts.unk0.vy = 0;
    unkC0->parts.unk0.vz = D_801A75A0->unk8C.vz;
    RotMatrix(&unkC0->parts.unk0, matrix);
    MulMatrix2(&entry->mtx, matrix);
    ScaleMatrix(matrix, &unkC0->parts.unk10);
    SetRotMatrix(matrix);
}

void func_80199918(void) {
    D_801A7584_Struct *unk5C = D_801A7584;
    D_801A7730_Struct *entry = func_801913B4(D_801A75A0->unk9C);
    D_801A7584_Struct_Unk20 *unk20 = &unk5C->unk20.unk0;
    MATRIX *matrix;

    unk20->parts.unk10.vx = D_801A75A0->unk8C.vx << 4;
    unk20->parts.unk10.vy = D_801A75A0->unk8C.vx << 4;
    unk20->parts.unk10.vz = ONE;
    unk20->parts.unk0.vx = 0;
    unk20->parts.unk0.vy = D_801A75A0->unk8C.vy;
    unk20->parts.unk0.vz = D_801A75A0->unk8C.vz;
    matrix = func_80191440(&unk20->parts.unk0, 1);
    MulMatrix2(&entry->mtx, matrix);
    ScaleMatrix(matrix, &unk20->parts.unk10);
    SetRotMatrix(matrix);
}

void func_801999CC(void) {
    func_801999CC_view *view = (func_801999CC_view *)D_801A7584;
    D_801A7584_Struct_Unk20 *unkC0 = &view->unkC0[0];
    MATRIX *matrix;
    // Holds the matrix pointer too: the match needs one variable for the scale values and the pointer.
    s32 value;

    value = D_801A75A0->unk8C.vx << 4;
    unkC0->parts.unk10.vx = value;
    value = D_801A75A0->unk8C.vy << 4;
    unkC0->parts.unk10.vy = value;
    unkC0->parts.unk10.vz = ONE;
    unkC0->parts.unk0.vx = 0;
    unkC0->parts.unk0.vy = 0;
    unkC0->parts.unk0.vz = D_801A75A0->unk8C.vz;
    matrix = &view->unkC0[1].mtx;
    value = (s32)&D_801A80F0[D_801A75A0->unkDE & D_801A75A0_STRUCT_UNKDE_MASK_3];
    RotMatrix(&unkC0->parts.unk0, matrix);
    MulMatrix2((MATRIX *)value, matrix);
    ScaleMatrix(matrix, &unkC0->parts.unk10);
    SetRotMatrix(matrix);
}

void func_80199A84(void) {
    D_801A75A0_Struct_UnkD0 *entry;
    D_801A7730_Struct *matrix;
    s32 value; // The match needs one variable for all of its values, the D_801A337C index too.

    if (D_801A7588->unk45 == 0) {
        value = D_801A75A0->unkCA;
        if (value >= 0) {
            D_801A75A0->unkDC -= value;
            if (D_801A75A0->unkDC <= 0) {
                entry = D_801A75A0->unkD0;
                value = entry->unk0;
                D_801A75A0->unkD8 = GET_OFFSET(s32, D_801A75A0->unkE4, value);
                D_801A75A0->unkDC += entry->unk4;
                value = entry->unk6;
                if (value != 0) {
                    if (value == 1) {
                        D_801A75A0->unk1C = 0;
                        func_801910EC(D_801A7588->unk42);
                        D_801A7584->unk0--;
                        return;
                    }
                    if (value == 2) {
                        entry = D_801A75A0->unkD4 - 1;
                    }
                }
                D_801A75A0->unkD0 = entry + 1;
            }
        }
    }
    matrix = func_801913B4(D_801A75A0->unk9C);
    SetRotMatrix(&matrix->mtx);
    SetTransMatrix(&matrix->mtx);
    gte_ldv0(&D_801A75A0->unk94);
    gte_rt();
    gte_mvlvtr();
    value = D_801A75A0->unk1E;
    D_801A337C[value]();
    D_801A7584->unk90.words.unk0 = D_801A75A0->unkD8;
    D_801A7584->unk90.words.unk4 = D_801A75A0->unk8C.pad;
    D_801A7584->unk90.words.unk8 = D_801A75A0->unkCC;
    D_801A7584->unk90.words.unkC = D_801A75A0->unk94.pad;
    func_80199C60();
}

#ifdef NON_MATCHING
void func_80199C60(void) {
    func_80199C60_view *view = (func_80199C60_view *)D_801A7584;
    SVECTOR *corners = view->unkE0.corners;
    s32 *words = D_801A7584->unk90.words.unk0;
    POLY_FT4 *poly = (POLY_FT4 *)D_801A758C->unk7C;
    // The original writes the colours and texture coordinates through a pointer of its own.
    POLY_FT4 *attributes = poly;
    func_80199C60_record *record;
    s32 count;
    s32 colour;
    s32 width;
    s32 height;
    s32 scaled;
    s32 left;
    s32 top;
    s32 depth;
    s32 tpage;
    u32 *ot;

    count = *words++;
    record = (func_80199C60_record *)words;
    corners[0].vz = corners[1].vz = corners[2].vz = corners[3].vz = 0;
    // The original's loop ends on 0, so a count below 0 wouldn't stop it either.
    for (; count != 0; count--, record++) {
        if (record->unk10 == 128 || (D_801A75A0->unkDE & 0x8)) {
            colour = D_801A7584->unk90.words.unk8;
        } else {
            colour = (record->unk10 << 16) | (record->unk10 << 8) | record->unk10;
            colour |= D_801A75A0->unkCC & D_801A75A0_STRUCT_UNKCC_FLAG_2000000;
        }
        *(s32 *)&attributes->r0 = colour | 0x2C000000;
        attributes->clut = record->unkE;
        width = record->unkC & 0xFF;
        height = record->unkC & 0xFF00;
        *(u16 *)&attributes->u0 = record->unkA;
        *(u16 *)&attributes->u1 = record->unkA + width;
        *(u16 *)&attributes->u2 = record->unkA + height;
        *(u16 *)&attributes->u3 = record->unkA + width + height;
        width *= 16;
        scaled = record->unk4 * width / ONE;
        left = record->unk0 + width / 2 - scaled / 2;
        corners[1].vx = corners[3].vx = left + scaled;
        corners[0].vx = corners[2].vx = left;
        height = (height >> 8) * 16;
        scaled = record->unk6 * height / ONE;
        top = record->unk2 + height / 2 - scaled / 2;
        corners[2].vy = corners[3].vy = top + scaled;
        corners[0].vy = corners[1].vy = top;
        corners[0].vz = corners[1].vz = corners[2].vz = corners[3].vz = 0;
        gte_ldv3(&corners[0], &corners[1], &corners[2]);
        gte_rtpt();
        gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
        gte_avsz3();
        gte_stotz(&view->unkE0.depths[0]);
        gte_ldv0(&corners[3]);
        gte_rtps();
        gte_stsxy(&poly->x3);
        gte_stszotz(&view->unkE0.depths[1]);
        depth = (view->unkE0.depths[0] + view->unkE0.depths[1]) / 2 >> 2;
        ot = &D_801A7588->unk4C[depth];
        addPrim(ot, poly);
        poly = (POLY_FT4 *)PSX_LINK_ADDR(poly);
        tpage = D_801A75A0->unkDE & 0x4 ? D_801A7584->unk90.words.unk4 : record->unk12;
        attributes->tpage = tpage;
        if ((tpage & 0x60) == getTPage(0, 1, 0, 0)) {
            setlen(poly, 9);
            poly++;
            attributes++;
        } else {
            // A draw mode command follows in the same packet.
            setlen(poly, 10);
            *(u32 *)(poly + 1) = _get_mode(0, 1, getTPage(0, 1, 0, 0));
            poly = (POLY_FT4 *)((u32 *)(poly + 1) + 1);
            attributes = (POLY_FT4 *)((u32 *)(attributes + 1) + 1);
        }
    }
    D_801A758C->unk7C = (s32)poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80199C60);
#endif

void func_80199FC4(void) {
}

void func_80199FCC(void) {
}

void func_80199FD4(void) {
    s32 count = D_801A75A4[1];
    D_801A75A0_Struct_UnkB8_Struct *block;
    D_801A7584_Struct_Unk44 *record;

    block = func_80191604(count * sizeof(D_801A7584_Struct_Unk44) + sizeof(D_801A75A0_Struct_UnkB8_Struct));
    D_801A75A0->unkB8[0].structPtr = block;
    block->unk0 = count;
    block->unk2 = 0;
    block->unk4 = 0;
    block->unk6 = 0;
    record = block->unk10;
    // The match needs the count going down and the pointer walk.
    for (; count > 0; record++, count--) {
        record->unk0 = 0;
        record->unk8 = NULL;
        record->unk30 = NULL;
        record->unk4 = NULL;
    }
    func_80191188(6);
    D_801A75A4 += 2;
}

void func_8019A080(void) {
    D_801A75A0_Struct *source;
    D_801A75A0_Struct_UnkB8_Struct *block;
    D_801A7584_Struct_Unk44 *record;
    D_801A7584_Struct_Unk44_Words *words;
    s32 index; // The match needs this reused as the byte counter of the loop that clears words.
    s32 value; // The match needs one variable for both of the script's halfwords.
    s32 color;

    if (D_801A7588->unk4A & D_801A7588_STRUCT_UNK4A_FLAG_1000) {
        value = D_801A75A4[1];
        source = func_801911DC(value);
        if (source == D_801A758C->unk90) {
            goto end; // Repeating the last statement here and returning breaks the match.
        }
        D_801A75A4++;
    } else {
        source = D_801A75A0;
    }
    block = source->unkB8[0].structPtr;
    index = block->unk2;
    block->unk2 = index + 1;
    index %= block->unk0;
    block->unk8 = source->unk18.bytes[0];
    // The match needs the byte offset added first; indexing unk10 adds the header size to the index instead.
    record = GET_OFFSET(D_801A75A0_Struct_UnkB8_Struct, block, index * sizeof(D_801A7584_Struct_Unk44))->unk10;
    record->unk0 = 1;
    record->unk2 = 0;
    value = D_801A75A4[1];
    record->unk4 = GET_OFFSET(s16, D_801A75A4, value);
    D_801A7584->unk20.unk0.words.unk18 = 0;
    D_801A7584->unk20.unk0.words.unk1C = 0;
    // The match needs index to count bytes; indexing the words makes gcc count down by one instead of four.
    words = &record->unk10.wordArrays.unk10;
    for (index = 0; index < (s32)sizeof(*words); index += sizeof(s32)) {
        *(s32 *)&words->bytes[index] = 0;
    }
    record->unk10.words.unk4.words[0] = D_801A75A0->unk94.vx << 8;
    record->unk10.words.unk4.words[1] = D_801A75A0->unk94.vy << 8;
    record->unk10.words.unk4.words[2] = D_801A75A0->unk94.vz << 8;
    record->unk40 = source->unk8C.pad;
    record->unk48 = source->unk94.pad;
    // The match needs unkCC read in its own statement, before the two stores.
    color = source->unkCC;
    record->unk3C.word = 0;
    record->unk37 = 1;
    record->unk38.word =
        color & (D_801A75A0_STRUCT_UNKCC_FLAG_2000000 | D_801A75A0_STRUCT_UNKCC_MASK_FFFFFF);
end:
    D_801A75A4 += 2;
}

void func_8019A238(void) {
    D_801A75A0_Struct_UnkB8_Struct *block;
    D_801A7584_Struct_Unk44 *record;
    D_801A75A0_Struct_UnkD0 *entry;
    D_801A80F0_Struct *matrices;
    // Holds two of the record's pointers and the matrix pointer too: the match needs one variable for all of them.
    s32 value;

    D_801A7588->unk3E = 0;
    D_801A7584->unk20.unk0.words.unk18 = 0;
    D_801A7584->unk20.unk0.words.unk1C = 0;
    D_801A7584->unk20.unk0.words.unk4 = D_801A75A0->unkC8;
    D_801A7584->unk20.unk0.words.unk8 = D_801A75A0->unkCA;
    D_801A7584->unk20.unk0.words.unk10 = func_801913B4(D_801A75A0->unk9C);
    block = D_801A75A0->unkB8[0].structPtr;
    record = block->unk10;
    D_801A7584->unk20.unk24.ptr = record;
    D_801A7584->unk20.unk0.words.unk0 = block->unk0;
    D_801A7584->unk20.unk0.words.unk14 = block->unk8;
    for (; D_801A7584->unk20.unk0.words.unk0 > 0; record++, D_801A7584->unk20.unk24.ptr = record, D_801A7584->unk20.unk0.words.unk0--) {
        D_801A7584->unk20.unk20 = 0;
        value = (s32)record->unk4;
        if (value != 0) {
            D_801A75A4 = (s16 *)value;
            if (D_801A7588->unk45 != 0) {
                value = (s32)record->unk30;
                if (value == 0) {
                    continue;
                }
                D_801A33A8[record->unk37]();
            } else {
                value = record->unk2;
                if (value > 0) {
                    value -= D_801A7584->unk20.unk0.words.unk4;
                    record->unk2 = value;
                } else {
                // The match needs the goto; with a do-while gcc loads the address of D_801A33BC before the loop.
                loop:
                    value = *D_801A75A4;
                    D_801A7588->unk4A = value;
                    // The match needs the mask in its own statement.
                    value &= D_801A7588_STRUCT_UNK4A_MASK_FF;
                    D_801A33BC[value]();
                    if (D_801A7588->unk3E == 0) {
                        goto loop;
                    }
                    value = D_801A7588->unk3E - D_801A7584->unk20.unk0.words.unk4;
                    record->unk2 += value;
                    D_801A7588->unk3E = 0;
                    record->unk4 = D_801A75A4;
                }
                value = record->unk10.halfArrays.unk18.halves[0];
                value += record->unk10.halfArrays.unk10.halves[0];
                record->unk10.halfArrays.unk10.halves[0] = value;
                record->unk10.unk0.words[0] += value << 4;
                value = record->unk10.halfArrays.unk18.halves[1];
                value += record->unk10.halfArrays.unk10.halves[1];
                record->unk10.halfArrays.unk10.halves[1] = value;
                record->unk10.unk0.words[1] += value << 4;
                value = record->unk10.halfArrays.unk18.halves[2];
                value += record->unk10.halfArrays.unk10.halves[2];
                record->unk10.halfArrays.unk10.halves[2] = value;
                record->unk10.unk0.words[2] += value << 4;
                value = record->unk10.halfArrays.unk18.halves[3];
                value += record->unk10.halfArrays.unk10.halves[3];
                record->unk10.halfArrays.unk10.halves[3] = value;
                record->unk10.unk0.words[3] += value << 4;
                D_801A33A8[record->unk37]();
                value = record->unk38.bytes[0] + record->unk3C.bytes[0];
                if (value > 255) {
                    value = 255;
                }
                if (value <= 0) {
                    value = 0;
                }
                record->unk38.bytes[0] = value;
                value = record->unk38.bytes[1] + record->unk3C.bytes[1];
                if (value > 255) {
                    value = 255;
                }
                if (value <= 0) {
                    value = 0;
                }
                record->unk38.bytes[1] = value;
                value = record->unk38.bytes[2] + record->unk3C.bytes[2];
                if (value > 255) {
                    value = 255;
                }
                if (value <= 0) {
                    value = 0;
                }
                record->unk38.bytes[2] = value;
                if (record->unk8 != NULL) {
                    value = record->unk34;
                    if (value > 0) {
                        value -= D_801A7584->unk20.unk0.words.unk8;
                        record->unk34 = value;
                    }
                    if (value <= 0) {
                        entry = record->unk8;
                        value = entry->unk0;
                        record->unk30 = GET_OFFSET(s32, record->unk4C, value);
                        record->unk34 += entry->unk4;
                        value = entry->unk6;
                        if (value == 1) {
                            entry--;
                            record->unk4 = NULL;
                            record->unk30 = NULL;
                        }
                        if (value == 2) {
                            entry = record->unkC - 1;
                        }
                        record->unk8 = entry + 1;
                    }
                }
            }
            if (record->unk30 != NULL) {
                value = (s32)&D_801A7584->unk20.unk0.words.unk10->mtx;
                SetRotMatrix((MATRIX *)value);
                SetTransMatrix((MATRIX *)value);
                gte_ldv0(&D_801A7584->unkA0.sv);
                gte_rt();
                gte_mvlvtr();
                value = record->unk10.unk0.words[0] >> 4;
                D_801A7584->unkA0.words[1] = D_801A7584->unkA0.words[3] = D_801A7584->unkA0.words[4] = 0;
                D_801A7584->unkA0.words[0] = D_801A7584->unkA0.words[2] = value;
                SetRotMatrix(&D_801A7584->unkA0.mtx);
                if (D_801A7584->unk20.unk20 != 0) {
                    // The match needs this local; without it gcc adds the element's offset to the symbol.
                    matrices = D_801A80F0;
                    SetMulRotMatrix(&matrices[1].mtx);
                }
                D_801A7584->unk90.words.unk0 = record->unk30;
                D_801A7584->unk90.words.unk4 = record->unk40;
                D_801A7584->unk90.words.unk8 = record->unk38.word;
                D_801A7584->unk90.words.unkC = record->unk48;
                func_80199C60();
            }
        }
    }
}

void func_8019A6E4(void) {
    D_801A7584_Struct_Unk44 *unk44;

    unk44 = D_801A7584->unk20.unk24.ptr;
    D_801A7584->unkA0.sv.vx = (unk44->unk10.words.unk4.words[0] >> 8) - D_801A7584->unk20.unk0.words.unk18;
    D_801A7584->unkA0.sv.vy = unk44->unk10.words.unk4.words[1] >> 8;
    D_801A7584->unkA0.sv.vz = (unk44->unk10.words.unk4.words[2] >> 8) - D_801A7584->unk20.unk0.words.unk1C;
}

void func_8019A734(void) {
    D_801A7584_Struct_Unk44 *unk44 = D_801A7584->unk20.unk24.ptr;
    s32 angle = (unk44->unk10.words.unk4.words[2] >> 4) & 0xFFF;
    s32 radius = unk44->unk10.words.unk4.words[0] >> 4;
    s32 z = (rcos(angle) * radius) >> 16;
    s32 x = (rsin(angle) * radius) >> 16;

    D_801A7584->unkA0.sv.vx = unk44->unk42[0] + x - D_801A7584->unk20.unk0.words.unk18;
    D_801A7584->unkA0.sv.vy = unk44->unk42[1] + (unk44->unk10.words.unk4.words[1] >> 8);
    D_801A7584->unkA0.sv.vz = unk44->unk42[2] + z - D_801A7584->unk20.unk0.words.unk1C;
}

void func_8019A7F8(void) {
    D_801A7584_Struct_Unk44 *unk44 = D_801A7584->unk20.unk24.ptr;
    D_801A75A0_Struct *entry = func_801911DC(D_801A75A0->unkB0.parts.unk6);
    s32 angle = (unk44->unk10.words.unk4.words[1] >> 4) & 0xFFF;
    // Holds the z offset first and the radius later: the match needs one variable for both.
    s32 value = (rsin(angle) * entry->unk94.vz) >> 12;
    s32 x;
    s32 y;

    D_801A7584->unkA0.sv.vz = unk44->unk42[2] + value;
    value = rcos(angle) * entry->unk94.vz;
    angle = (unk44->unk10.words.unk4.words[2] >> 4) & 0xFFF;
    x = (value * entry->unk94.vx / entry->unk94.vz) >> 4;
    x = (rcos(angle) * x) >> 20;
    D_801A7584->unkA0.sv.vx = unk44->unk42[0] + x - D_801A7584->unk20.unk0.words.unk18;
    y = (value * entry->unk94.vy / entry->unk94.vz) >> 4;
    y = (rsin(angle) * y) >> 20;
    D_801A7584->unkA0.sv.vy = unk44->unk42[1] + y - D_801A7584->unk20.unk0.words.unk1C;
}

void func_8019A9AC(void) {
    D_801A7584_Struct_Unk44 *unk44;

    unk44 = D_801A7584->unk20.unk24.ptr;
    unk44->unk0 = 0;
    D_801A75A4 = NULL;
    D_801A7588->unk3E = D_801A7584->unk20.unk0.half[2];
    unk44->unk30 = NULL;
    unk44->unk8 = NULL;
}

void func_8019A9E4(void) {
    D_801A7588->unk3E = (D_801A7588->unk4A >> 8) << 7;
    D_801A75A4++;
}

void func_8019AA10(void) {

    D_801A75A4 = (s16 *)((u8 *)D_801A75A4 + D_801A75A4[1]);
}

void func_8019AA30(void) {
    s32 value = D_801A7588->unk4A >> 8;
    D_801A7584_Struct_Unk44 *unk44 = D_801A7584->unk20.unk24.ptr;

    unk44->unk2 += func_80191674(value) << 7;
    D_801A75A4++;
}

void func_8019AA94(void) {
    s16 flags = D_801A7588->unk4A;
    D_801A7584_Struct_Unk44 *unk44 = D_801A7584->unk20.unk24.ptr;
    // Holds the flag bits first and each source value later: the match needs one variable for both.
    s32 value = flags & (D_801A7588_STRUCT_UNK4A_FLAG_100 | D_801A7588_STRUCT_UNK4A_FLAG_200);
    u8 *dst;
    s16 *src;
    s32 size;
    s32 shift;
    s32 i;
    s32 limit;

    if (value == 0) {
        dst = unk44->unk10.unk0.bytes;
        size = sizeof(s32);
        shift = 8;
    } else {
        if (value == D_801A7588_STRUCT_UNK4A_FLAG_100) {
            dst = unk44->unk10.halfArrays.unk10.bytes;
        } else {
            dst = unk44->unk10.halfArrays.unk18.bytes;
        }
        size = sizeof(s16);
        shift = 0;
    }
    // The match needs the limit in a local.
    limit = size * FUNC_8019AA94_COUNT;
    src = &D_801A75A4[1];
    for (i = 0; i < limit; i += size) {
        if (flags < 0) {
            value = *src;
            if (value != D_801A75A4_VALUE_7654) {
                // The match needs the shift written out in both branches.
                if (size != sizeof(s16)) {
                    *(s32 *)&dst[i] = value << shift;
                } else {
                    *(s16 *)&dst[i] = value << shift;
                }
            }
            src++;
        }
        flags <<= 1;
    }
    D_801A75A4 = src;
}

void func_8019AB58(void) {
    s16 flags = D_801A7588->unk4A;
    D_801A7584_Struct_Unk44 *unk44 = D_801A7584->unk20.unk24.ptr;
    s32 bits = flags & (D_801A7588_STRUCT_UNK4A_FLAG_100 | D_801A7588_STRUCT_UNK4A_FLAG_200);
    u8 *dst;
    s16 *src;
    s32 size;
    s32 shift;
    s32 i;
    s32 limit;
    s32 value;

    if (bits == 0) {
        dst = unk44->unk10.unk0.bytes;
        size = sizeof(s32);
        shift = 8;
    } else {
        if (bits == D_801A7588_STRUCT_UNK4A_FLAG_100) {
            dst = unk44->unk10.halfArrays.unk10.bytes;
        } else {
            dst = unk44->unk10.halfArrays.unk18.bytes;
        }
        size = sizeof(s16);
        shift = 0;
    }
    // The match needs the limit in a local.
    limit = size * FUNC_8019AB58_COUNT;
    src = &D_801A75A4[1];
    for (i = 0; i < limit; i += size) {
        if (flags < 0) {
            value = *src;
            if (value != 0) {
                value = func_80191674(value);
                // The match needs the shift written out in both branches.
                if (size != sizeof(s16)) {
                    *(s32 *)&dst[i] += value << shift;
                } else {
                    *(s16 *)&dst[i] += value << shift;
                }
            }
            src++;
        }
        flags <<= 1;
    }
    D_801A75A4 = src;
}

void func_8019AC90(void) {
    s32 i;
    s16 *src = &D_801A75A4[1];
    u8 *dst = D_801A7584->unk20.unk24.ptr->unk10.unk0.bytes;
    s16 flags = D_801A7588->unk4A;
    s32 value;

    for (i = 0; i < 16; i += sizeof(s32)) {
        if (flags < 0) {
            value = *src;
            if (value != D_801A75A4_VALUE_7654) {
                *(s32 *)&dst[i] += value << 8;
            }
            src++;
        }
        flags <<= 1;
    }
    D_801A75A4 = src;
}

void func_8019AD0C(void) {
    D_801A7584_Struct_Unk44 *unk44 = D_801A7584->unk20.unk24.ptr;

    unk44->unk42[0] = 0;
    unk44->unk42[1] = 0;
    unk44->unk42[2] = 0;
    D_801A33A8[unk44->unk37]();
    unk44->unk42[0] = D_801A7584->unkA0.sv.vx + D_801A7584->unk20.unk0.words.unk18;
    unk44->unk42[1] = D_801A7584->unkA0.sv.vy;
    unk44->unk42[2] = D_801A7584->unkA0.sv.vz + D_801A7584->unk20.unk0.words.unk1C;
    D_801A75A4++;
}

void func_8019ADB4(void) {
    D_801A7584->unk20.unk24.ptr->unk37 = 2;
    D_801A75A4++;
}

void func_8019ADE4(void) {
    D_801A7584->unk20.unk24.ptr->unk37 = 3;
    D_801A75A0->unkB0.parts.unk6 = D_801A75A4[1];
    D_801A75A4 += 2;
}

void func_8019AE1C(void) {
    s32 value = D_801A7588->unk4A;
    D_801A7584_Struct_Unk44 *unk44 = D_801A7584->unk20.unk24.ptr;
    D_801A75A0_Struct_UnkD0 *record;
    s32 *table;
    // The match needs this local; without it gcc drops the mask.
    s32 low = (value & 0xFF) - 7;

    unk44->unk4A = low;
    // The match needs the pointer to pass through the local that holds the parameter and the offset.
    value = (s32)func_80191AB0(value >> 8);
    record = (D_801A75A0_Struct_UnkD0 *)value;
    // The match needs the table read before the stores.
    table = D_801A7584->unkF0.fields.unkC.wordPtr;
    unk44->unk8 = record;
    unk44->unkC = record;
    unk44->unk4C = table;
    value = record->unk0;
    unk44->unk30 = GET_OFFSET(s32, D_801A7584->unkF0.fields.unkC.wordPtr, value);
    unk44->unk34 = D_801A75A0->unkCA;
    D_801A75A4++;
}

void func_8019AEBC(void) {
    D_801A7584_Struct_Unk44 *unk44 = D_801A7584->unk20.unk24.ptr;
    s32 value;

    unk44->unk38.bytes[0] = D_801A7588->unk4A >> 8;
    // The match needs the cast and the local assigned twice; otherwise gcc makes the shift unsigned.
    value = (u16)D_801A75A4[1];
    unk44->unk38.bytes[1] = value;
    value >>= 8;
    unk44->unk38.bytes[2] = value;
    D_801A75A4 += 2;
}

void func_8019AF10(void) {
    D_801A7584_Struct_Unk44 *unk44 = D_801A7584->unk20.unk24.ptr;
    s32 value;

    unk44->unk3C.bytes[0] = D_801A7588->unk4A >> 8;
    // The match needs the cast and the local assigned twice; otherwise gcc makes the shift unsigned.
    value = (u16)D_801A75A4[1];
    unk44->unk3C.bytes[1] = value;
    value >>= 8;
    unk44->unk3C.bytes[2] = value;
    D_801A75A4 += 2;
}

void func_8019AF64(void) {
    D_801A7584_Struct_Unk44 *unk44 = D_801A7584->unk20.unk24.ptr;
    // The match needs the cast; without it gcc loads the value sign-extended.
    D_801A75A0_Struct *target = func_801911DC((u16)D_801A75A4[1]);

    unk44->unk10.words.unk4.words[2] =
        func_801924DC(unk44->unk10.words.unk4.words[0], unk44->unk10.words.unk4.words[2], target->unk94.vx << 8,
                      target->unk94.vz << 8)
        << 4;
    D_801A75A4 += 2;
}

void func_8019AFDC(void) {
    s32 value;

    value = func_80191674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801A75A4[1] < value) {
        D_801A75A4 += 3;
    } else {
        // The offset is in bytes.
        value = D_801A75A4[2];
        D_801A75A4 = (s16 *)((u8 *)D_801A75A4 + value);
    }
}

void func_8019B038(void) {
    s32 value = D_801A7588->unk4A >> 8;
    D_801A7584_Struct_Unk44 *unk44 = D_801A7584->unk20.unk24.ptr;
    D_801A75A0_Struct_UnkD0 *record;

    if (value & (D_801A7588_STRUCT_UNK4A_FLAG_8000 >> 8)) {
        value = func_801916CC(value & (D_801A7588_STRUCT_UNK4A_MASK_7F00 >> 8));
    }
    record = &unk44->unkC[value];
    unk44->unk8 = record;
    // The match needs the offset in the same local as the index.
    value = record->unk0;
    unk44->unk30 = GET_OFFSET(s32, unk44->unk4C, value);
    unk44->unk34 = record->unk4;
    D_801A75A4++;
}

void func_8019B0CC(void) {
    D_801A7584->unk20.unk24.ptr->unk34 = 0x7F80;
    D_801A75A4++;
}

void func_8019B0F4(void) {
    s16 *src = &func_801911DC(D_801A75A4[1])->unk94.vx;
    s32 *dst = D_801A7584->unk20.unk24.ptr->unk10.words.unk4.words;
    s16 flags = D_801A7588->unk4A << 1;
    s32 i;

    // The match needs flags shifted in the loop header; at the end of the body it lands before the pointer steps.
    for (i = 0; i < FUNC_8019B0F4_COUNT; i++, flags <<= 1) {
        if (flags < 0 && src[i] != 0) {
            dst[i] += func_80191674(src[i]) << 8;
        }
    }
    D_801A75A4 += 2;
}

void func_8019B1C4(void) {
    s32 value = D_801A7588->unk4A >> 8;
    D_801A7584_Struct_Unk44 *unk44 = D_801A7584->unk20.unk24.ptr;

    func_80191E5C(value);
    unk44->unk40 = D_801A7584->unkF0.fields.unkC.word;
    unk44->unk48 = func_80191ED4(value);
    D_801A75A4++;
}

void func_8019B244(void) {
    D_801A7584_Struct_Unk44 *unk44 = D_801A7584->unk20.unk24.ptr;
    D_801A75A0_Struct *target = func_801911DC(D_801A75A4[1]);
    s16 flags = D_801A7588->unk4A;
    s16 *src = &target->unk94.vx;
    D_801A7584_Struct_Unk44_Words *dst;
    s32 i;

    if (flags & D_801A7588_STRUCT_UNK4A_FLAG_8000) {
        dst = &unk44->unk10.unk0;
        src = &target->unk8C.vx;
    } else {
        dst = &unk44->unk10.words.unk4;
        flags <<= 1;
    }
    // The match needs i to count bytes; indexing dst->words makes gcc walk two pointers.
    for (i = 0; i < FUNC_8019B244_SIZE; i += sizeof(s32)) {
        if (flags < 0) {
            *(s32 *)&dst->bytes[i] = *src << 8;
        }
        src++;
        flags <<= 1;
    }
    D_801A75A4 += 2;
}

void func_8019B304(void) {
    D_801A7584_Struct_Unk44 *unk44 = D_801A7584->unk20.unk24.ptr;
    D_801A75A0_Struct *target = func_801911DC(D_801A75A4[1]);
    s16 *dst = unk44->unk10.halves.unk12;
    s16 flags = D_801A7588->unk4A << 1;
    s16 *src = &target->unk94.vx;
    s32 value;
    s32 i;

    // The match needs i to count bytes, with a signed limit; indexing the halfwords makes gcc walk two pointers.
    for (i = 0; i < (s32)sizeof(unk44->unk10.halves.unk12); i += sizeof(s16)) {
        if (flags < 0) {
            // The match needs the copy through a local; otherwise gcc loads the value zero-extended.
            value = *(s16 *)((u8 *)src + i);
            *(s16 *)((u8 *)dst + i) = value;
        }
        flags <<= 1;
    }
    D_801A75A4 += 2;
}

void func_8019B398(void) {
}

static void func_8019B3A0(void) {
    D_801A7FB0_Struct *light;
    D_801A7584_Struct_Unk20 *matrix;
    MATRIX *parent;
    u8 *list;
    s32 flags;

    D_801A7584->unk0 = 0;
    D_801A7584->unk4 = D_801A758C->unk7C;
    list = D_801A7630; // the match needs the list in a local; indexing D_801A7630 reloads its address
    while (list[D_801A7584->unk0] != D_801A7630_VALUE_FF) {
        D_801A7588->unk42 = list[D_801A7584->unk0];
        // The match needs the offsets added first; indexing the arrays swaps the operands.
        D_801A75A0 = GET_OFFSET(D_801A75A0_Struct, D_801A758C->unk90,
                                D_801A7588->unk42 * sizeof(D_801A75A0_Struct));
        D_801A7588->unk4C = GET_OFFSET(u32, D_801A7588->unk38,
                                       (D_801A75A0->unk48 & D_801A75A0_STRUCT_UNK48_MASK_FFF) * sizeof(u32));
        flags = D_801A75A0->unkE1;
        if (flags != 0) {
            // The match needs the address in light first; indexing the array uses other registers.
            light = D_801A7FB0;
            light = GET_OFFSET(D_801A7FB0_Struct, light,
                               (flags & D_801A75A0_STRUCT_UNKE1_MASK_F) * sizeof(D_801A7FB0_Struct));
            SetColorMatrix(&light->unk20);
            SetBackColor(light->unk40.vx, light->unk40.vy, light->unk40.vz);
            D_801A7584->unk80.vec.vx = (D_801A75A0->unkCC & D_801A75A0_STRUCT_UNKCC_MASK_FF) << 5;
            D_801A7584->unk80.vec.vy = (D_801A75A0->unkCC & D_801A75A0_STRUCT_UNKCC_MASK_FF00) >> 3;
            D_801A7584->unk80.vec.vz = (D_801A75A0->unkCC & D_801A75A0_STRUCT_UNKCC_MASK_FF0000) >> 11;
            matrix = &D_801A7584->unk20.unk0;
            // The match needs the last two calls in both branches; after the if, two registers swap.
            if (flags & D_801A75A0_STRUCT_UNKE1_FLAG_80) {
                parent = &func_801913B4(D_801A75A0->unk9C)->mtx;
                D_801A7584->unkF0.fields.unkC.mtxPtr = parent;
                MulMatrix0(&light->unk0.mtx, parent, &matrix->mtx);
                ScaleMatrix(&matrix->mtx, &D_801A7584->unk80.vec);
                SetLightMatrix(&matrix->mtx);
            } else {
                matrix->wordArray[0] = light->unk0.words[0];
                matrix->wordArray[1] = light->unk0.words[1];
                matrix->wordArray[2] = light->unk0.words[2];
                matrix->wordArray[3] = light->unk0.words[3];
                matrix->wordArray[4] = light->unk0.words[4];
                ScaleMatrix(&matrix->mtx, &D_801A7584->unk80.vec);
                SetLightMatrix(&matrix->mtx);
            }
        }
        if (D_801A75A0->unk4C & D_801A75A0_STRUCT_UNK4C_FLAG_1) {
            D_801A7584->unk4 = D_801A758C->unk7C;
            D_801A758C->unk7C = D_801A758C->unkD8.word | D_800FA5F0_FLAG_80000000;
            D_801A341C[D_801A75A0->unk1C]();
            D_801A758C->unkD8.word = D_801A758C->unk7C;
            D_801A758C->unk7C = D_801A7584->unk4;
        } else {
            D_801A758C->unk7C |= D_800FA5F0_FLAG_80000000;
            D_801A341C[D_801A75A0->unk1C]();
        }
        D_801A7584->unk0++;
    }
}

void func_8019B698(void) {
    D_801A75A4++;
}

void func_8019B6B0(void) {

    D_801A75A4 = (s16 *)((u8 *)D_801A75A4 + D_801A75A4[1]);
}

void func_8019B6D0(void) {
    s32 index = D_801A75A0->unk44[D_801A7588->unk43]++;
    // The compiled code only matches the original with both values read before the store.
    s16 *next = D_801A75A4 + 2;
    s32 value = D_801A75A4[1];

    D_801A75A0->unk24[D_801A7588->unk43][index] = next;
    // The offset is in bytes.
    D_801A75A4 = (s16 *)((u8 *)D_801A75A4 + value);
}

void func_8019B738(void) {
    s32 index = --D_801A75A0->unk44[D_801A7588->unk43];

    D_801A75A4 = D_801A75A0->unk24[D_801A7588->unk43][index];
}

void func_8019B794(void) {
    s32 value = D_801A75A4[1];

    D_801A75A0->unk20[D_801A7588->unk4A >> 14] = value;
    D_801A75A4 += 2;
}

void func_8019B7D4(void) {
    D_801A75A4 += 2;
}

void func_8019B7EC(void) {
    D_801A75A4 += 2;
}

void func_8019B804(void) {
    // The compiled code only matches the original with both values read first.
    s32 index = D_801A75A4[1];
    s32 value = D_801A75A4[2];

    D_801A7594->unk14.bytes[index] = value;
    D_801A75A4 += 3;
}

void func_8019B838(void) {
    s32 value = --D_801A75A0->unk20[D_801A7588->unk4A >> 14];

    if (value != 0) {
        // The offset is in bytes.
        value = D_801A75A4[1];
        D_801A75A4 = (s16 *)((u8 *)D_801A75A4 + value);
    } else {
        D_801A75A4 += 2;
    }
}

void func_8019B898(void) {
    s32 index = D_801A75A4[1]; // the compiled code only matches the original with the index read first

    if (--D_801A7594->unk14.bytes[index] != 0) {
        // The offset is in bytes.
        D_801A75A4 = (s16 *)((u8 *)D_801A75A4 + D_801A75A4[2]);
    } else {
        D_801A75A4 += 3;
    }
}

void func_8019B8F8(void) {
    D_801A75A0->unk12 = D_801A75A4[1];
    D_801A75A4 += 2;
}

void func_8019B91C(void) {
    D_801A75A0->unk12 = D_801A75A4[1] + D_801A75A0->unk18.bytes[3];
    D_801A75A4 += 2;
}

void func_8019B948(void) {
    s32 value;

    value = func_80191674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801A75A4[1] < value) {
        D_801A75A4 += 3;
    } else {
        // The offset is in bytes.
        value = D_801A75A4[2];
        D_801A75A4 = (s16 *)((u8 *)D_801A75A4 + value);
    }
}

void func_8019B9A4(void) {
}

void func_8019B9AC(void) {
}

void func_8019B9B4(void) {
    u16 value = D_801A7588->unk4A;

    if (value & D_801A7588_STRUCT_UNK4A_FLAG_8000) {
        D_801A75A0->unk18.bytes[3] = D_801A758C->unkC0->slot;
    } else if (value & D_801A7588_STRUCT_UNK4A_FLAG_1000) {
        D_801A75A0->unk18.bytes[3] = D_801A75A4[1];
        D_801A75A4++;
    } else {
        D_801A75A0->unk18.bytes[3] = D_801A7594->unk48[0];
    }
    D_801A75A4++;
}

void func_8019BA5C(void) {
    D_801A75A4++;
}

void func_8019BA74(void) {
    D_801A759C->unk6 = D_801A75A4[1];
    D_801A75A4 += 2;
}

void func_8019BAA4(void) {
    D_801A75A0->unk48 = D_801A75A4[1];
    D_801A75A4 += 2;
}

void func_8019BAC8(void) {
}

void func_8019BAD0(void) {
    s32 count;

    func_80191188(D_801A75A4[1]);
    count = D_801A75A4[2]; // the compiled code only matches the original with the count read before the stores
    D_801A75A0->unkB8[0].ptr = D_801A75A4 + 3;
    D_801A75A0->unkB8[1].ptr = NULL;
    D_801A75A0->unkB8[2].word = 0;
    D_801A75A0->unkB8[3].word = 0;
    D_801A75A4 += count + 3;
}

void func_8019BB38(void) {
    s32 count;

    func_80191188(D_801A75A4[1]);
    count = D_801A75A4[2]; // the compiled code only matches the original with the count read before the stores
    D_801A75A0->unkB8[0].ptr = D_801A75A4 + 3;
    D_801A75A0->unkB8[1].ptr = NULL;
    D_801A75A4 += count + 3;
}

void func_8019BB98(void) {
}

void func_8019BBA0(void) {
}

void func_8019BBA8(void) {
    EffectAnim *anim = D_801A758C->unkCC;
    SubEntry *part = anim->parts;
    s32 count = anim->unk010;
    // The match needs one local for the byte searched for, the part's unk3 and the offset, and one for the part's
    // unk0 and unk2; with more, gcc picks other registers.
    s32 value = D_801A75A0->unk18.bytes[3];
    s32 partValue;

    // The match needs the loop to count down and step the pointer: counting up or indexing the array compiles to
    // different code.
    for (; count > 0; count--, part++) {
        partValue = part->half[0].unk0;
        if (partValue == value) {
            break;
        }
    }
    value = part->half[0].unk3;
    partValue = part->half[0].unk2;
    // The match needs the goto: a return or a second copy of either ending compiles to other branches.
    switch (D_801A7588->unk4A >> 9) {
    case 4:
        if (D_800ED148.entities[D_801A75A0->unk18.bytes[3]].flagsBackup & BATTLE_ENTITY_FLAG_BIT_13) {
            break;
        }
        goto skip;
    case 3:
        if (value & SUB_ENTRY_HALF_UNK3_FLAG_UNK02) {
            break;
        }
        goto skip;
    case 2:
        if (partValue & SUB_ENTRY_HALF_UNK2_FLAG_UNK08) {
            break;
        }
        goto skip;
    case 1:
        if (value & SUB_ENTRY_HALF_UNK3_FLAG_UNK04) {
            break;
        }
        goto skip;
    default:
        if (value & SUB_ENTRY_HALF_UNK3_FLAG_UNK04) {
            goto skip;
        }
        break;
    }
    // The offset is in bytes.
    value = D_801A75A4[1];
    D_801A75A4 = (s16 *)((u8 *)D_801A75A4 + value);
    return;

skip:
    D_801A75A4 += 2;
}

void func_8019BCE8(void) {
    EffectAnimSet *animSet = D_801A758C->unkC0;
    s32 value;
    u8 flags;

    // The match needs the goto: a return or a second copy of either ending compiles to other branches.
    switch (D_801A7588->unk4A >> 9) {
    case 3:
        flags = animSet->flags;
        if ((flags & (EFFECT_ANIMSET_FLAG_LOADED | EFFECT_ANIMSET_FLAG_UNK02)) && (flags & EFFECT_ANIMSET_FLAG_UNK02)) {
            break;
        }
        goto skip;
    case 2:
        flags = animSet->flags;
        if (!(flags & (EFFECT_ANIMSET_FLAG_LOADED | EFFECT_ANIMSET_FLAG_UNK02)) || (flags & EFFECT_ANIMSET_FLAG_UNK02)) {
            goto skip;
        }
        break;
    case 1:
        // The match needs this read into the local that holds the offset below.
        value = D_801A758C->unkD0;
        if (value == D_801A758C->unkD1) {
            goto skip;
        }
        break;
    default:
        if (D_801A758C->unkD0 == 0) {
            goto skip;
        }
        break;
    }
    // The offset is in bytes.
    value = D_801A75A4[1];
    D_801A75A4 = (s16 *)((u8 *)D_801A75A4 + value);
    return;

skip:
    D_801A75A4 += 2;
}

void func_8019BDDC(void) {
    s16 *p = D_801A75A4;
    s32 value = p[1];

    p += 2;
    D_801A75A4 = p;
    value <<= 16;
    D_801A758C->unk74.ptr = D_801A758C->unk70 + value;
}

void func_8019BE0C(void) {
    s32 unused[2]; // never used, but the match needs its stack space
    D_801A7588_Struct *entry;
    s32 value = (u16)D_801A75A4[1]; // the low half must not be sign-extended
    s32 flags;
    u8 *base;

    // The match needs the cast; without it gcc loads the high half as signed.
    value |= (u16)D_801A75A4[2] << 16;
    // The match needs D_801A7588 loaded into the same local here and below.
    entry = D_801A7588;
    flags = entry->unk4A;
    if (flags & D_801A7588_STRUCT_UNK4A_FLAG_8000) {
        base = (u8 *)D_801A7020[1];
        base += ((D_801A7020_Struct *)base)->unk1C;
    } else {
        base = D_801A0000; // the offset counts from here, though this overlay is loaded at 0x80190000
    }
    // The match needs the shifted bits stored back before the switch.
    flags = (flags & D_801A7588_STRUCT_UNK4A_MASK_7000) >> 12;
    switch (flags) {
    case 1:
        D_801A758C->unkB8 = GET_OFFSET(u8, base, value);
        break;
    case 2:
        D_801A758C->unkD4 = GET_OFFSET(u8, base, value);
        entry = D_801A7588;
        value = D_801A75A4[3] << 7;
        D_801A758C->unkDC = value;
        D_801A758C->unkD8.ptr = D_801A758C->unkD4 + entry->unk40.bytes[1] * value;
        break;
    default:
        D_801A758C->unk70 = D_801A758C->unk74.ptr = GET_OFFSET(u8, base, value);
        break;
    }
    D_801A75A4 += 4;
}

void func_8019BF0C(void) {
    EffectAnim *anim = D_801A758C->unkCC;
    SubEntry *part = anim->parts;
    s32 count = (s8)anim->unk010; // The original reads this byte as signed, unlike the shared type.
    s32 value;

    if (D_801A7588->unk4A >> 12 == FUNC_8019BF0C_VALUE_8) {
        func_800C00D8(part, count);
    } else {
        value = D_801A75A0->unk18.bytes[3];
        // The match needs the gotos: with the call inside the loop, or a second test after it, gcc orders the
        // branches differently. It also needs the loop to count down and step the pointer: counting up or indexing
        // the array compiles to different code.
        for (; count > 0; count--, part++) {
            if (value == part->half[0].unk0) {
                goto found;
            }
        }
        goto end;
    found:
        func_800BFE1C(part);
    }
end:
    D_801A75A4++;
}

void func_8019BFB0(void) {
}

void func_8019BFB8(s32 arg0, s32 arg1) {
    BattleEffectSlot *slot = &D_800EF2D0[arg0];
    s16 *entry = &D_801A7594->unk4E[arg0];
    s32 i;

    // The match needs both arrays walked by pointer in this order, and the entry read into an s32 first.
    for (i = 0; i < arg1; entry++, i++, slot++) {
        s32 value = *entry;

        if (!(value & D_801A7594_STRUCT_UNK4E_FLAG_4)) {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_8019C034(void) {
    s32 side = 0;
    s32 first;
    s32 count;
    s32 mode;
    s32 value;
    BattleEffectSlot *slot;

    value = D_801A758C->unk90->unk18.bytes[3];
    if (value < FUNC_8019C034_COUNT) {
        side = -1;
    }
    // The match needs the flag in the same local as the byte above.
    value = BATTLE_SLOT_FLAG_UNK04;
    mode = D_801A75A4[1];
    switch (mode) {
    case 5:
        // The match needs this loop and the two below to count down and step the pointer.
        for (slot = D_800EF2D0, count = D_800EF2D0_COUNT; count > 0; count--, slot++) {
            slot->flags |= value;
        }
        break;
    case 4:
        func_8019BFB8(0, D_800EF2D0_COUNT);
        break;
    case 3:
        if (side == 0) {
            first = 0;
            count = FUNC_8019C034_COUNT;
        } else {
            first = FUNC_8019C034_COUNT;
            count = D_800EF2D0_COUNT - FUNC_8019C034_COUNT;
        }
        for (slot = &D_800EF2D0[first]; count > 0; count--, slot++) {
            slot->flags |= value;
        }
        break;
    case 2:
        if (side == 0) {
            first = 0;
            count = FUNC_8019C034_COUNT;
        } else {
            first = FUNC_8019C034_COUNT;
            count = D_800EF2D0_COUNT - FUNC_8019C034_COUNT;
        }
        func_8019BFB8(first, count);
        break;
    case 1:
        if (side != 0) {
            first = 0;
            count = FUNC_8019C034_COUNT;
        } else {
            first = FUNC_8019C034_COUNT;
            count = D_800EF2D0_COUNT - FUNC_8019C034_COUNT;
        }
        for (slot = &D_800EF2D0[first]; count > 0; count--, slot++) {
            slot->flags |= value;
        }
        break;
    default:
        if (side != 0) {
            first = 0;
            count = FUNC_8019C034_COUNT;
        } else {
            first = FUNC_8019C034_COUNT;
            count = D_800EF2D0_COUNT - FUNC_8019C034_COUNT;
        }
        func_8019BFB8(first, count);
        break;
    }
    D_801A75A4 += 2;
}

void func_8019C1E8(void) {
}

void func_8019C1F0(void) {
    func_8019C1F0_value value;
    s32 xy;
    u16 z;
    s32 targetXy;
    u16 targetZ;
    s32 id;
    func_8019C1F0_source source;
    D_801A75A0_Struct *target;

    switch (D_801A7588->unk4A >> 12) {
    case 8:
        func_800BD594();
        break;
    case 1:
        value.file = D_801A7020[0];
        func_800C3BE0((u8 *)value.file + value.file->unk20);
        break;
    case 2:
        value.file = D_801A7020[0];
        id = ((u8 *)D_801A75A4)[2];
        D_801A7594->unk168[id] =
            startVibration((u8 *)value.file + value.file->unk24, ((u8 *)D_801A75A4)[3] + 1, 0x80);
        break;
    case 3:
        for (value.word = 0; value.word < D_801A7594_STRUCT_UNK168_COUNT; value.word++) {
            id = D_801A7594->unk168[value.word];
            if (id != 0) {
                stopVibration(id);
            }
        }
        break;
    case 4:
        D_800E3D80 = D_800E3D70;
        D_800E3D88 = D_800E3D78;
        D_800F02EA = D_800FA500;
        D_800F02B8 = D_800F02A0;
        break;
    case 5:
    case 6:
        func_800B7D20(1);
        break;
    case 7:
        func_800B7D20(0);
        break;
    default:
        if (!(D_801A759C->unk8.half[0] & D_801A759C_STRUCT_UNK8_FLAG_2000)) {
            source.entry = D_801A75A0;
            value.vector = &D_800E3D70;
            // The match needs vx and vy copied as one word, here and below.
            xy = *(s32 *)&source.entry->unk94.vx;
            z = source.entry->unk94.vz;
            *(s32 *)&value.vector->vx = xy;
            value.vector->vz = z;
            D_800FA500 = source.entry->unk8C.vx;
            D_800F02A0 = source.entry->unk8C.vy;
            source.args = D_801A75A4 + 1;
            // The match needs the address set before the call.
            value.vector = &D_800E3D78;
            target = func_801911DC(*source.args);
            targetXy = *(s32 *)&target->unk94.vx;
            targetZ = target->unk94.vz;
            *(s32 *)&value.vector->vx = targetXy;
            value.vector->vz = targetZ;
        }
        break;
    }
    D_801A75A4 += 2;
}

void func_8019C454(void) {
    // The match needs a pointer to the field, stepped separately; indexing drops the D_801A75A4 reload.
    s16 **dest = &D_801A75A0->unkB8[0].ptr;

    dest += D_801A75A4[1];
    *dest = D_801A75A4 + 3;
    D_801A75A4 += D_801A75A4[2] + 3;
}

void func_8019C49C(void) {
    s32 value = D_801A75A4[1];

    if (value & FUNC_8019C49C_FLAG_8000) {
        // The match needs the mask and the complement as separate steps on the same local.
        value &= FUNC_8019C49C_MASK_7FFF;
        value = ~value;
        D_801A759C->unk8.half[0] &= value;
    } else {
        value &= FUNC_8019C49C_MASK_7FFF;
        D_801A759C->unk8.half[0] |= value;
    }
    D_801A75A4 += 2;
}

void func_8019C504(void) {
    D_801A75A0_Struct *temp = D_801A75A0;
    s16 val96;
    s16 val98;

    D_801A75A4++;
    D_800F02C0.unk0 = temp->unk94.vx;
    // The match needs both values read before either is stored.
    val96 = temp->unk94.vy;
    val98 = temp->unk94.vz;
    D_800F02C0.unk2 = val96;
    D_800F02C0.unk4 = val98;
}

void func_8019C540(void) {
    // The match needs one local for the opcode word, the index and the offsets into the table.
    u32 word;
    // The match needs one local for the file number and the script word read again at the end.
    s32 file;
    s32 entry;
    // The match needs the table offset in a local for both its first and its last use.
    s32 offset;
    u8 *dst;
    u8 *base;

    if (D_801A846C != 0) {
        D_801A7588->unk3E = D_801A75A0->unkC8;
        return;
    }
    word = D_801A7588->unk4A;
    D_801A846C = 0xFF;
    if (word & D_801A7588_STRUCT_UNK4A_FLAG_8000) {
        word &= FUNC_8019C540_MASK_7FFF;
        file = word >> 9;
        dst = D_801A758C->unkB8;
        if (file & FUNC_8019C540_FLAG_20) {
            file &= FUNC_8019C540_MASK_1F;
            file += FUNC_8019C540_VALUE_363;
            // The match needs this goto; an else around the three lines at the end of the branches
            // makes gcc keep D_801A758C in a register.
            goto load;
        }
    } else {
        file = word >> 9;
        entry = (u16)D_801A75A4[1]; // the high byte must not be sign-extended
        word = entry & 0xFF;
        entry >>= 8;
        if (word == FUNC_8019C540_VALUE_FF) {
            dst = D_801A758C->unkB8;
        } else if (word & FUNC_8019C540_FLAG_80) {
            dst = (u8 *)D_801A7020[word & FUNC_8019C540_MASK_7F];
            entry <<= 12; // the match needs this as its own step
            dst += entry;
        } else {
            dst = (u8 *)D_801A7020[word];
            if ((entry & 0xFF) != FUNC_8019C540_VALUE_FF) {
                // The match needs each step of the lookup on its own.
                base = (u8 *)&D_801A2FA8;
                offset = D_801A2FA8.unk1C;
                base += offset;
                word *= sizeof(s32);
                word = *(s32 *)(base + word);
                base += word;
                word = entry * sizeof(s32);
                base += word;
                offset = *(s32 *)base;
                dst += offset;
            }
        }
    }
    file += D_801A758C->unkA2;
    D_801A7020[file] = (D_801A7020_Struct *)dst;
    file += D_801A758C->unkA0;
load:
    D_801A758C->unkB4 = (u16 *)dst;
    file &= 0xFFFF; // the match needs this as its own step
    func_8009B5C4(file, dst, 0, func_8019C708);
    file = (s16)D_801A7588->unk4A; // the sign bit is the flag tested above
    if (file > 0) {
        D_801A75A4 += 2;
    } else {
        D_801A75A4++;
    }
}

static void func_8019C708(s32 arg0) {
    D_801A846C = 0;
}

void func_8019C714(void) {
    // The script holds a single byte at this position.
    D_801A758C->unkA2 = ((u8 *)D_801A75A4)[2];
    D_801A75A4 += 2;
}

void func_8019C744(void) {
    if (D_801A846D == 0) {
        D_801A7588->unk3E = D_801A75A0->unkC8;
    } else {
        func_800B2FF8(D_801A758C->unkB8, &D_801A846D);
        D_801A75A4++;
    }
}

void func_8019C7B4(void) {
    if (D_801A846C == 0 && D_801A846D != 0) {
        D_801A75A4++;
    } else {
        D_801A7588->unk3E = D_801A75A0->unkC8;
    }
}

void func_8019C814(void) {
    // The match needs one local reused for the script word and then the index.
    s32 value = D_801A7588->unk4A;

    if (value & D_801A7588_STRUCT_UNK4A_FLAG_8000) {
        D_801A7588->unk45 = -1;
    }
    if (value & D_801A7588_STRUCT_UNK4A_FLAG_4000) {
        D_801A7588->unk45 = 0;
    }
    value = D_801A7588->unk44;
    D_801A75B0[value] |= D_801A75B0_FLAG_80;
    D_801A75A4++;
}

void func_8019C88C(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801A75A4++;
}

void func_8019C8B0(void) {
    // The match needs these four reads made up front, in this order.
    s32 index = D_801A75A0->unk18.bytes[3];
    BattleEffectSlot *slot = D_801A7594->unk60[index];
    s32 flags = D_801A75A4[1];
    s32 value = D_801A7594->unk4E[index];

    switch (D_801A7588->unk4A >> 12) {
        case 0:
            slot->flags |= flags;
            break;
        case 1:
            if (value & flags) {
                break;
            }
            // fall through
        case 8:
            slot->flags &= ~flags;
            break;
    }
    D_801A75A4 += 2;
}

void func_8019C970(void) {
    BattleEffectSlot *slot = D_801A7594->unk60[D_801A75A0->unk18.bytes[3]];
    s32 value = D_801A75A4[1];

    if (D_801A7588->unk4A >> 9 ? slot->unk026 < value : slot->unk026 > value) {
        // The offset is in bytes.
        value = D_801A75A4[2];
        D_801A75A4 = (s16 *)((u8 *)D_801A75A4 + value);
    } else {
        D_801A75A4 += 3;
    }
}

void func_8019CA0C(void) {
    BattleTint *tint = D_800EF738;
    // The match needs the count set once before the branch, and loops that count down and walk a pointer.
    s32 count = 4;

    if (D_801A7588->unk4A & D_801A7588_STRUCT_UNK4A_FLAG_8000) {
        for (; count > 0; count--) {
            tint->unk001_1 = 0;
            tint++;
        }
    } else {
        for (; count > 0; count--) {
            tint->unk001_1 = 1;
            tint++;
        }
    }
    D_801A75A4++;
}

void func_8019CA84(void) {
    // The script holds a byte offset into the struct, and the value there is a byte or a halfword.
    u8 *dest = (u8 *)D_801A75A0;
    s32 value;

    dest += D_801A75A4[1];
    // The match needs the value in a local and the D_801A75A4 update in both branches.
    if (D_801A7588->unk4A >> 9 == 1) {
        value = D_801A75A4[2];
        *(s16 *)dest = value;
        D_801A75A4 += 3;
    } else {
        value = D_801A75A4[2];
        *dest = value;
        D_801A75A4 += 3;
    }
}

void func_8019CAE4(void) {
    D_801A75A4 += 2;
}

void func_8019CAFC(void) {
    D_801A75A4 += 3;
}

void func_8019CB14(void) {
    s32 flags = D_801A7588->unk4A;
    s32 value;
    func_8019CB14_limit limit;

    /**
     * Bits 12 to 14 are an index into unk50, whose entries are four bytes, so shifting by 10 gives a byte offset.
     * The match needs this single shift; shifting by 12 and then indexing or scaling makes it unsigned.
     */
    value = (flags & D_801A7588_STRUCT_UNK4A_MASK_7000) >> 10;
    limit.entry = D_801A75A0->unk50;
    limit.entry = GET_OFFSET(D_801A75A0_Struct_Unk50, limit.entry, value);
    value = limit.entry->half.unk2;
    limit.ptr = D_801A75A4;
    limit.word = limit.ptr[1];
    if (flags & D_801A7588_STRUCT_UNK4A_FLAG_8000) {
        limit.word = limit.word < value;
    } else {
        limit.word = value < limit.word;
    }
    if (limit.word) {
        D_801A75A4 += 3;
    } else {
        // The offset is in bytes.
        D_801A75A4 = (s16 *)((u8 *)D_801A75A4 + D_801A75A4[2]);
    }
}

void func_8019CBA0(void) {
    s32 end = D_801A75A4[1];
    s32 start = D_801A7594->unk38;
    s32 count = end - start;
    D_801A75A0_Struct *entry;

    if (count > 0) {
        entry = &D_801A758C->unk90[start];
        // The match needs the loop to count down and walk a pointer.
        for (; count > 0; count--) {
            entry->unk0[0] = 0;
            entry++;
        }
        D_801A7594->unk38 = end;
    }
    D_801A75A4 += 2;
}

void func_8019CC14(void) {
    EffectAnimSet *animSet;

    switch (D_801A7588->unk4A >> 12) {
    case 3:
        func_800D056C(0);
        D_801A75A4++;
        break;
    case 2:
        func_800B8FE4(D_801A75A4[1]);
        D_801A75A4 += 2;
        break;
    case 1:
        func_800B9048(D_801A75A4[1]);
        D_801A75A4 += 2;
        break;
    default:
        animSet = D_801A758C->unkC0;
        animSet->unk00B = D_801A75A4[1] + 1;
        animSet->unk009 = D_801A75A4[2];
        D_801A75A4 += 3;
        break;
    }
}

void func_8019CD24(void) {
    BattleEffectSlot *slot = D_801A7594->unk60[D_801A75A0->unk18.bytes[3]];
    s32 parts = D_801A75A4[1];

    if (D_801A7588->unk4A & D_801A7588_STRUCT_UNK4A_FLAG_8000) {
        // The match needs the inverted mask stored back into the local.
        parts = ~parts;
        slot->unk07C &= parts;
    } else {
        slot->unk07C |= parts;
    }
    D_801A75A4 += 2;
}

void func_8019CDA0(void) {
}

void func_8019CDA8(void) {
}

void func_8019CDB0(void) {
}

#ifdef NON_MATCHING
void func_8019CDB8(void) {
    s16 *script = D_801A75A4;
    D_801A7594_Struct *value = D_801A7588->unk0.unk10;
    s32 mask = script[1];

    switch (D_801A7588->unk4A >> 12) {
    case 0:
        value->unk2 |= mask;
        script += 2;
        break;
    case 1:
        value->unk2 &= ~mask;
        script += 2;
        break;
    case 2:
        if (value->unk2 & mask) {
            script = GET_OFFSET(s16, script, script[2]);
        } else {
            script += 3;
        }
        break;
    case 3:
        if (value->unk2 & mask) {
            script += 3;
        } else {
            script = GET_OFFSET(s16, script, script[2]);
        }
        break;
    case 4:
        if (value->unk2 & mask) {
            D_801A7588->unk3E = D_801A75A0->unkC8;
        } else {
            script += 2;
        }
        break;
    case 5:
        if (value->unk2 & mask) {
            script += 2;
        } else {
            D_801A7588->unk3E = D_801A75A0->unkC8;
        }
        break;
    }
    D_801A75A4 = script;
}
#else
INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019CDB8);
#endif

static void func_8019CEC8(void) {
    s32 value = D_801A75A0->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801A75A4[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801A7588->unk4A >> 12) {
    case 5:
        if (value & mask) {
            break;
        }
        goto set_unk3E;
    case 4:
        if (value & mask) {
            goto set_unk3E;
        }
        break;
    case 3:
        if (value & mask) {
            goto skip;
        }
        goto jump;
    case 2:
        if (value & mask) {
            goto jump;
        }
        goto skip;
    case 1:
        mask = ~mask;
        value &= mask;
        D_801A75A0->unk4A = value;
        break;
    default:
        value |= mask;
        D_801A75A0->unk4A = value;
        break;
    jump:
        value = D_801A75A4[2];
        D_801A75A4 = (s16 *)((u8 *)D_801A75A4 + value);
        return;
    skip:
        D_801A75A4 += 3;
        return;
    set_unk3E:
        D_801A7588->unk3E = D_801A75A0->unkC8;
        return;
    }
    D_801A75A4 += 2;
}

void func_8019CFE4(void) {
    D_801A75A0_Struct *target = func_801911DC(D_801A75A4[1]);
    s32 bits = D_801A75A4[2] & FUNC_8019CFE4_MASK_3FFF;

    bits &= target->unk4A;
    if (D_801A7588->unk4A & D_801A7588_STRUCT_UNK4A_FLAG_1000 ? bits != 0 : bits == 0) {
        D_801A7588->unk3E = D_801A75A0->unkC8;
    } else {
        D_801A75A4 += 3;
    }
}

void func_8019D090(void) {
    D_801A75A4 += 2;
}

void func_8019D0A8(void) {
    // The match needs both variables reused for an address and then a number, so both are integers.
    intrptr_t value = D_801A75A4[1];
    intrptr_t limit = (intrptr_t)&D_801A75A0->unk8C.vx;

    value += limit; // the script holds a byte offset from unk8C
    value = *(s16 *)value;
    limit = D_801A75A4[2];
    if (limit >= value) {
        D_801A7588->unk3E = D_801A75A0->unkC8;
    } else {
        D_801A75A4 += 3;
    }
}

void func_8019D0FC(void) {
    // The match needs both variables reused for an address and then a number, so both are integers.
    intrptr_t value = D_801A75A4[1];
    intrptr_t limit = (intrptr_t)&D_801A75A0->unk8C.vx;

    value += limit; // the script holds a byte offset from unk8C
    value = *(s16 *)value;
    limit = D_801A75A4[2];
    if (value >= limit) {
        D_801A7588->unk3E = D_801A75A0->unkC8;
    } else {
        D_801A75A4 += 3;
    }
}

void func_8019D150(void) {
    s32 offset = D_801A75A4[1]; // the script holds a byte offset from unk8C
    u8 *other = (u8 *)func_801911DC(D_801A75A4[2]);
    D_801A75A0_Struct *entry = D_801A75A0;
    // The match needs this variable reused for an address and then a number, so it is an integer.
    intrptr_t value = (intrptr_t)entry;

    other += offset;
    value += offset;
    value = ((D_801A75A0_Struct *)value)->unk8C.vx;
    if (value >= ((D_801A75A0_Struct *)other)->unk8C.vx) {
        D_801A7588->unk3E = entry->unkC8;
    } else {
        D_801A75A4 += 3;
    }
}

void func_8019D1D8(void) {
    u8 *base = (u8 *)D_801A75A0;
    s16 *script = D_801A75A4;
    s32 value = script[1]; // the match needs this local reused for both offsets and the value
    s32 max;

    base += value; // the script holds a byte offset from unk8C
    value = ((D_801A75A0_Struct *)base)->unk8C.vx;
    max = script[3]; // the match needs this read before the first comparison
    if (value >= script[2] && value <= max) {
        // The offset is in bytes.
        value = script[4];
        D_801A75A4 = (s16 *)((u8 *)script + value);
    } else {
        D_801A75A4 += 5;
    }
}

void func_8019D244(void) {
    s32 mask = D_801A75A4[1];

    if (D_801A7588->unk4A & D_801A7588_STRUCT_UNK4A_FLAG_8000) {
        mask = ~mask;
        D_801A75A0->unk4C &= mask;
    }
    D_801A75A4 += 2;
    D_801A75A0->unk4C |= mask;
}

void func_8019D2A4(void) {
}

void func_8019D2AC(void) {
    D_801A75A4++;
}

void func_8019D2C4(void) {
    D_801A75A0->unk18.bytes[0] = D_801A75A4[1];
    D_801A3230[D_801A75A0->unk18.bytes[0]]();
    D_801A75A4 += 2;
}

void func_8019D338(void) {
    D_801A75A0_Struct_Unk50 *ptr = D_801A75A0->unk50;
    s32 value = 0; // the match needs this local reused for the cleared value and the table index
    s32 i;

    // The match needs the pointer walk; indexing the array makes gcc clear it backwards.
    for (i = 0; i < D_801A75A0_STRUCT_UNK50_COUNT; i++) {
        ptr->word = value;
        ptr++;
    }
    value = D_801A75A0->unk18.bytes[0];
    D_801A3230[value]();
    func_80193758();
    D_801A75A4++;
}

void func_8019D3B8(void) {
    s16 flags = D_801A7588->unk4A;
    // The match needs the first table entry's index subtracted from the pointer, not from the index.
    u8 *ptr = &D_801A3590[flags & D_801A7588_STRUCT_UNK4A_MASK_1FF];
    // The match needs one local for the table byte, the byte offsets, the mode and the script values.
    s32 value = ptr[-FUNC_8019D3B8_OFFSET];
    func_8019D3B8_src src;
    u8 *dst;
    s32 shift;
    s32 size;
    s32 limit;
    s32 next;
    s32 i;

    D_801A7584->unkD0.words[5] = value;
    value = (value & FUNC_8019D3B8_MASK_F) * sizeof(D_801A35A0_Struct);
    src.entry = GET_OFFSET(D_801A35A0_Struct, D_801A35A0, value);
    value = src.entry->unk0;
    shift = src.entry->unk1;
    size = src.entry->unk2;
    D_801A7584->unkD0.words[4] = src.entry->unk3;
    dst = (u8 *)D_801A75A0 + value;
    src.ptr = &D_801A75A4[1];
    limit = size * FUNC_8019D3B8_COUNT;
    value = D_801A7584->unkD0.words[5] >> 4;
    // The match needs the gotos: a switch compiles to a jump table, and an if/else chain to another block order.
    if (value == 0) {
        goto type_0;
    }
    if (value == 1) {
        goto type_1;
    }
    if (value == 2) {
        goto type_2;
    }
    if (value == 3) {
        goto type_3;
    }
    if (value == 4) {
        goto type_4;
    }
    if (value == 5) {
        goto type_5;
    }

type_0:
    for (i = 0; i < limit; i += size) {
        if (flags < 0) {
            value = *src.ptr;
            if (value != D_801A75A4_VALUE_7654) {
                if (size != sizeof(s16)) {
                    *(s32 *)&dst[i] = value << shift;
                } else {
                    *(s16 *)&dst[i] = value >> shift;
                }
            }
            src.ptr++;
        }
        flags <<= 1;
    }
    goto done;

type_1:
    if (size == sizeof(s16)) {
        value = *src.ptr >> shift;
    } else {
        value = *src.ptr << shift;
    }
    for (i = 0; i < limit; i += size) {
        if (flags < 0) {
            if (size != sizeof(s16)) {
                *(s32 *)&dst[i] = value;
            } else {
                *(s16 *)&dst[i] = value;
            }
        }
        flags <<= 1;
    }
    src.ptr++;
    goto done;

type_2:
    for (i = 0; i < limit; i += size) {
        if (flags < 0) {
            value = *src.ptr;
            if (value != D_801A75A4_VALUE_7654) {
                // The match needs the shift written out in both branches.
                if (size != sizeof(s16)) {
                    *(s32 *)&dst[i] += value << shift;
                } else {
                    *(s16 *)&dst[i] += value << shift;
                }
            }
            src.ptr++;
        }
        flags <<= 1;
    }
    goto done;

type_3:
    for (i = 0; i < limit; i += size) {
        if (flags < 0) {
            value = *src.ptr;
            if (value != 0) {
                value = func_80191674(value);
                // The match needs the shift written out in both branches.
                if (size != sizeof(s16)) {
                    *(s32 *)&dst[i] += value << shift;
                } else {
                    *(s16 *)&dst[i] += value << shift;
                }
            }
            src.ptr++;
        }
        flags <<= 1;
    }
    goto done;

type_4:
    value = func_80191674(*src.ptr);
    if (size == sizeof(s16)) {
        value >>= shift;
    } else {
        value <<= shift;
    }
    for (i = 0; i < limit; i += size) {
        if (flags < 0) {
            if (size != sizeof(s16)) {
                *(s32 *)&dst[i] += value;
            } else {
                *(s16 *)&dst[i] += value;
            }
        }
        flags <<= 1;
    }
    src.ptr++;
    goto done;

type_5:
    for (i = 0; i < limit; i += size) {
        if (flags < 0) {
            value = src.ptr[0];
            func_80191674(value);
            next = src.ptr[1];
            if (next < 0) {
                value = ~value + 1; // -value compiles to negu, not the original's nor and addiu
            }
            value += func_80191674(next);
            // The match needs the shift written out in both branches.
            if (size != sizeof(s16)) {
                *(s32 *)&dst[i] += value << shift;
            } else {
                *(s16 *)&dst[i] += value << shift;
            }
            src.ptr += 2;
        }
        flags <<= 1;
    }

done:
    D_801A75A4 = src.ptr;
    value = D_801A7584->unkD0.words[4];
    if (value == 1) {
        D_801A3230[D_801A75A0->unk18.bytes[0]]();
        func_80193758();
    }
    if (value == 2) {
        func_8019ECF4();
    }
}

void func_8019D80C(void) {
    SVECTOR *pos = &D_801A7594->unk60[D_801A75A0->unk18.bytes[3]]->pos;
    s32 value = D_801A75A4[1];

    if (value != D_801A75A4_VALUE_7654) {
        value += pos->vx;
        D_801A75A0->unk50[3].word = value << 16;
    }
    value = D_801A75A4[2];
    if (value != D_801A75A4_VALUE_7654) {
        value += pos->vy;
        D_801A75A0->unk50[4].word = value << 16;
    }
    value = D_801A75A4[3];
    if (value != D_801A75A4_VALUE_7654) {
        value += pos->vz;
        D_801A75A0->unk50[5].word = value << 16;
    }
    D_801A75A0->unk18.bytes[0] = 1;
    D_801A3230[1]();
    D_801A75A4 += 4;
}

void func_8019D904(void) {
    D_801A75A0_Struct *entry = D_801A75A0;
    // The match needs a pointer to unkC; reading unkC, facing and unk10 from the slot changes the code.
    SVECTOR *angles = (SVECTOR *)&D_801A7594->unk60[entry->unk18.bytes[3]]->unkC;

    entry->unk50[0].word = angles->vx << 16;
    entry->unk50[1].word = angles->vy << 16;
    entry->unk50[2].word = angles->vz << 16;
    func_80193758();
    D_801A75A4++;
}

void func_8019D984(void) {
    // The match needs the array in its own local; indexing it through D_801A7594 adds the offset of unk84 last.
    D_801A7594_Struct_Unk84 *base = D_801A7594->unk84;
    D_801A75A0_Struct *entry = D_801A75A0;
    SVECTOR *pos = &base[entry->unk18.bytes[3]].sv;

    entry->unk50[3].word = pos->vx << 16;
    entry->unk50[4].word = pos->vy << 16;
    entry->unk50[5].word = pos->vz << 16;
    D_801A3230[entry->unk18.bytes[0]]();
    func_80193758();
    D_801A75A4++;
}

void func_8019DA24(void) {
    s32 *ptr = D_801A75A0->unk68.words;
    s32 i;

    // The match needs the pointer walk; indexing the array makes gcc clear it backwards.
    for (i = 0; i < D_801A75A0_STRUCT_UNK68_COUNT; i++) {
        *ptr++ = 0;
    }
    func_8019ECF4();
    D_801A75A4++;
}

void func_8019DA74(void) {
    D_801A75A0_Struct *target = func_801911DC(D_801A75A4[1]);
    s32 count = D_801A75A4[2];
    D_801A75A0_Struct *entry = D_801A75A0;
    s32 delta; // the match needs one local reused for all three differences

    delta = target->unk50[3].word - entry->unk50[3].word;
    entry->unk68.words[3] = delta / count;
    delta = target->unk50[4].word - entry->unk50[4].word;
    entry->unk68.words[4] = delta / count;
    delta = target->unk50[5].word - entry->unk50[5].word;
    entry->unk68.words[5] = delta / count;
    D_801A75A4 += 3;
}

void func_8019DB84(void) {
    D_801A75A0_Struct *target = func_801911DC(D_801A75A0->unk14);
    s32 count = D_801A75A4[1];
    D_801A75A0_Struct *entry = D_801A75A0;
    s32 delta; // the match needs one local reused for all three differences

    delta = target->unk50[3].word - entry->unk50[3].word;
    entry->unk68.words[3] = delta / count;
    delta = target->unk50[4].word - entry->unk50[4].word;
    entry->unk68.words[4] = delta / count;
    delta = target->unk50[5].word - entry->unk50[5].word;
    entry->unk68.words[5] = delta / count;
    D_801A75A4 += 2;
}

void func_8019DC94(void) {
    D_801A75A0_Struct *entry = D_801A75A0;
    BattleEffectSlot *slot = D_801A7594->unk60[entry->unk18.bytes[3]];
    s32 selector;

    slot->flags |= BATTLE_SLOT_FLAG_UNK1000;
    selector = (D_801A7588->unk4A >> 9) & 0xF;
    if (selector != 0) {
        if (selector == 1) {
            // unkC and facing are copied as one packed word.
            *(s32 *)&slot->unkC = *(s32 *)&entry->unk8C.vx;
            slot->unk10 = entry->unk8C.vz;
        }
    } else {
        SVECTOR *pos = &entry->unk94;

        // vx and vy are copied as one packed word.
        *(s32 *)&slot->pos.vx = *(s32 *)&pos->vx;
        slot->pos.vz = pos->vz;
        if (D_801A7588->unk4A & D_801A7588_STRUCT_UNK4A_FLAG_8000) {
            slot->unk024 = pos->vy;
        }
    }
    D_801A75A4++;
}

void func_8019DD50(void) {
    s32 *ptr = &D_801A75A0->unk50[0].word;
    s32 index = D_801A75A4[1];
    s32 value;

    // The match needs the index added in its own statement, and the value read before the test.
    ptr += index;
    value = *ptr;
    if (index > 0) {
        *ptr = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
        if (index < D_801A75A0_STRUCT_UNK50_COUNT) {
            if (index >= 3) {
                D_801A3230[D_801A75A0->unk18.bytes[0]]();
            } else {
                func_80193758();
            }
        }
    }
    D_801A75A4 += 2;
}

void func_8019DDF8(void) {
    s32 *ptr = &D_801A75A0->unk50[0].word;
    s32 index = D_801A75A4[1];
    s32 value;

    // The match needs the index added in its own statement, and the value read before the test.
    ptr += index;
    value = *ptr;
    if (index < 0) {
        *ptr = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
        if (index < D_801A75A0_STRUCT_UNK50_COUNT) {
            if (index >= 3) {
                D_801A3230[D_801A75A0->unk18.bytes[0]]();
            } else {
                func_80193758();
            }
        }
    }
    D_801A75A4 += 2;
}

void func_8019DEA0(void) {
    // The match needs a plain s32 pointer; a pointer to the union makes gcc load D_801A75A0 only once.
    s32 *ptr = &D_801A75A0->unk50[0].word;

    // The match needs the index added in its own statement, not inside the initializer.
    ptr += D_801A75A4[1];
    *ptr = ~*ptr + 1; // written as a ones' complement plus one because -*ptr compiles to negu, not the original's nor and addiu
    D_801A3230[D_801A75A0->unk18.bytes[0]]();
    func_80193758();
    D_801A75A4 += 2;
}

void func_8019DF34(void) {
}

void func_8019DF3C(void) {
    D_801A75A0->unkB0.parts.unk0 = D_801A75A4[1];
    D_801A75A0->unk18.bytes[0] = 7;
    D_801A3230[D_801A75A0->unk18.bytes[0]]();
    D_801A75A4 += 2;
}

void func_8019DFB4(void) {
}

void func_8019DFBC(void) {
}

void func_8019DFC4(void) {
    D_801A75A0_Struct *temp = D_801A75A0;

    temp->unk18.bytes[0] = 0;
    temp->unk50[3].word = temp->unk94.vx << 16;
    temp->unk50[4].word = temp->unk94.vy << 16;
    temp->unk50[5].word = temp->unk94.vz << 16;
    D_801A75A4++;
}

void func_8019E00C(void) {
    D_801A75A0_Struct *from = func_801911DC(D_801A75A4[1]);
    D_801A75A0_Struct *to = func_801911DC(D_801A75A4[2]);
    D_801A75A0_Struct *entry;
    s32 value; // the match needs this local reused for the first coordinate and the table index
    s32 y;
    s32 z;

    D_801A75A0->unk18.bytes[0] = from->unk18.bytes[0];
    value = from->unk50[3].word;
    y = from->unk50[4].word;
    z = from->unk50[5].word;
    entry = D_801A75A0;
    entry->unk50[3].word = (to->unk50[3].word - value) / 2 + value;
    entry->unk50[4].word = (to->unk50[4].word - y) / 2 + y;
    entry->unk50[5].word = (to->unk50[5].word - z) / 2 + z;
    D_801A75A4 += 3;
    value = entry->unk18.bytes[0];
    D_801A3230[value]();
}

void func_8019E104(void) {
    s32 value = D_801A75A4[2]; // the match needs this local reused for the script values and the table index
    D_801A75A0_Struct *entry = func_801911DC(value);
    s32 *src;
    s32 *dst;
    s32 bit;
    s32 i;

    // The match needs the difference stored before the test; comparing directly loads the constant instead.
    value = D_801A7588->unk4A - FUNC_8019E104_VALUE_61;
    if (value == 0) {
        src = &entry->unk50[0].word;
        dst = &D_801A75A0->unk50[0].word;
    } else {
        src = entry->unk68.words;
        dst = D_801A75A0->unk68.words;
    }
    bit = 1;
    value = D_801A75A4[1];
    for (i = 0; i < D_801A75A0_STRUCT_UNK50_COUNT; i++) {
        if (value & bit) {
            *dst = *src;
        }
        bit <<= 1;
        dst++;
        src++;
    }
    func_80193758();
    value = D_801A75A0->unk18.bytes[0];
    D_801A3230[value]();
    D_801A75A4 += 3;
}

void func_8019E200(void) {
    s32 value = D_801A75A4[2]; // the match needs this local reused for both script values and the table index
    s16 *src = &func_801911DC(value)->unk8C.vx;
    D_801A75A0_Struct_Unk50 *dst = D_801A75A0->unk50;
    s32 bit = 1;
    s32 i;
    s32 j;

    value = D_801A75A4[1];
    for (i = 0; i < FUNC_8019E200_OUTER_COUNT; i++) {
        for (j = 0; j < FUNC_8019E200_INNER_COUNT; j++) {
            if (value & bit) {
                dst->word = *src << 16;
            }
            bit <<= 1;
            dst++;
            src++;
        }
        src++; // skips the pad of the SVECTOR
    }
    func_80193758();
    value = D_801A75A0->unk18.bytes[0];
    D_801A3230[value]();
    D_801A75A4 += 3;
}

void func_8019E2E4(void) {
}

void func_8019E2EC(void) {
}

void func_8019E2F4(void) {
    s32 value = D_801A75A0->unk18.bytes[3]; // the match needs this local reused for the slot index and the script value
    BattleEffectSlot *slot = D_801A7594->unk60[value];
    s32 size;
    s32 angle;
    s32 pos;

    func_80192540(&slot->unk060, D_801A75A4[1], 4096, &slot->mtx);
    if (D_801A7588->unk4A & D_801A7588_STRUCT_UNK4A_FLAG_8000) {
        size = slot->unk026;
        value = D_801A75A4[2];
        angle = D_801A75A4[3] << 4;
        pos = (rcos(angle) * size) >> 4;
        pos = pos * value / 65536;
        pos += D_801A7584->unkF0.vec.vz;
        D_801A75A0->unk50[5].word = pos << 16;
        pos = (rsin(angle) * size) >> 4;
        pos = pos * value / 65536;
        pos += D_801A7584->unkF0.vec.vx;
        D_801A75A0->unk50[3].word = pos << 16;
        pos = D_801A7584->unkF0.vec.vy;
        D_801A75A0->unk50[4].word = pos << 16;
        D_801A75A4 += 4;
    } else {
        D_801A75A0->unk50[3].word = D_801A7584->unkF0.vec.vx << 16;
        D_801A75A0->unk50[4].word = D_801A7584->unkF0.vec.vy << 16;
        D_801A75A0->unk50[5].word = D_801A7584->unkF0.vec.vz << 16;
        D_801A75A4 += 2;
    }
    D_801A3230[D_801A75A0->unk18.bytes[0]]();
}

void func_8019E4C8(void) {
    s32 angle = D_801A75A4[1];
    s32 x;
    s32 y;
    s32 z;
    s32 i;
    s32 value; // the match needs this local reused for the slot index and the flags
    s32 temp; // the match needs this local reused for the running x sum and the divisor

    y = 0;
    x = 0;
    for (i = 0, z = 0; i < D_801A7594->unk40.parts.unk1; i++) {
        BattleEffectSlot *slot;

        value = D_801A7594->unk48[i];
        slot = D_801A7594->unk60[value];
        func_80192540(&slot->unk060, angle, 4096, &slot->mtx);
        temp = x;
        x = temp + D_801A7584->unkF0.vec.vx;
        y += D_801A7584->unkF0.vec.vy;
        z += D_801A7584->unkF0.vec.vz;
    }
    value = D_801A7588->unk4A >> 9;
    temp = D_801A7594->unk40.parts.unk1;
    if (value & (D_801A7588_STRUCT_UNK4A_FLAG_1000 >> 9)) {
        x /= temp;
        D_801A75A0->unk50[3].word = x << 16;
    }
    if (value & (D_801A7588_STRUCT_UNK4A_FLAG_2000 >> 9)) {
        y /= temp;
        D_801A75A0->unk50[4].word = y << 16;
    }
    if (value & (D_801A7588_STRUCT_UNK4A_FLAG_4000 >> 9)) {
        z /= temp;
        D_801A75A0->unk50[5].word = z << 16;
    }
    D_801A3230[D_801A75A0->unk18.bytes[0]]();
    D_801A75A4 += 2;
}

void func_8019E6E4(void) {
    s32 value = D_801A75A4[1];

    D_801A75A0->unk18.bytes[0] = value >> 8;
    D_801A75A0->unkA0 = D_801A75A4 + 2;
    D_801A75A4 += (value & 0xF) + 2;
}

void func_8019E72C(void) {
    // The match needs the flags sign-extended when loaded but not on every pass, so an s32 and a cast.
    s32 flags = (s16)D_801A7588->unk4A;
    BattleEffectSlot *slot = D_801A7594->unk60[D_801A75A0->unk18.bytes[3]];
    s32 size = slot->unk026;
    s32 above;
    s32 below;
    s32 value; // the match needs this local reused for the script value and the product
    u8 *dst;
    s32 i;

    if (flags & D_801A7588_STRUCT_UNK4A_FLAG_200) {
        func_80192540(&slot->unk060, 0, 4096, &slot->mtx);
        // unk036 is unsigned in the shared struct, but the original loads it sign-extended here.
        above = D_801A7584->unkF0.fields.unk4 - (s16)slot->unk036;
        below = slot->unk03C - D_801A7584->unkF0.fields.unk4;
        if (above < below) {
            above = below;
        }
        if (size < above) {
            size = above;
        }
    }
    value = D_801A75A4[1];
    value = (value * size) << 8;
    dst = (u8 *)D_801A75A0->unk50;
    /**
     * The match needs i to count bytes, with a signed limit; indexing the array makes gcc walk a pointer.
     * The address of each element is a byte address because of that, so the store casts it back to the
     * element's type.
     */
    for (i = 0; i < (s32)sizeof(D_801A75A0->unk50); i += sizeof(D_801A75A0_Struct_Unk50)) {
        if (flags & D_801A7588_STRUCT_UNK4A_FLAG_8000) {
            ((D_801A75A0_Struct_Unk50 *)&dst[i])->word = value;
        }
        flags <<= 1;
    }
    D_801A3230[D_801A75A0->unk18.bytes[0]]();
    func_80193758();
    D_801A75A4 += 2;
}

void func_8019E87C(void) {
    // The match needs the flags sign-extended when loaded but not on every pass, so an s32 and a cast.
    s32 flags = (s16)D_801A7588->unk4A;
    // The tables hold byte offsets, and GET_OFFSET adds in the wrong order for the match.
    u8 *src = (u8 *)&func_801911DC(D_801A75A4[1])->unk8C;
    u8 *dst = (u8 *)D_801A75A0->unk50;
    s32 offset; // the match needs one local for both byte offsets
    s32 value;
    s32 i;

    for (i = 0; i < D_801A75A0_STRUCT_UNK50_COUNT; i++) {
        if (flags & D_801A7588_STRUCT_UNK4A_FLAG_8000) {
            offset = D_801A35B8[i];
            value = func_80191674(*(s16 *)&src[offset]) << 16;
            offset = D_801A35B0[i];
            *(s32 *)&dst[offset] += value;
        }
        flags <<= 1;
    }
    D_801A3230[D_801A75A0->unk18.bytes[0]]();
    func_80193758();
    D_801A75A4 += 2;
}

void func_8019E9A0(void) {
    s32 angle = func_80191674(4096);
    s32 radius = func_80191674(D_801A75A4[2]) + D_801A75A4[1];

    D_801A75A0->unk50[5].word += (rcos(angle) * radius) << 4;
    radius = func_80191674(D_801A75A4[4]) + D_801A75A4[3];
    D_801A75A0->unk50[3].word += (rsin(angle) * radius) << 4;
    D_801A75A4 += 5;
}

void func_8019EA80(void) {
    D_801A75A0_Struct_Unk50 *src = D_801A75A0->unk50;
    s32 *dst = D_801A75A0->unk68.parts.unk0;
    // The match needs an s32 with the flags in its high half; an s16 is sign-extended again on every pass.
    s32 flags = D_801A7588->unk4A << 16;
    s32 scale = D_801A75A4[1];
    s32 divisor = D_801A75A4[2];
    s32 value;
    s32 i;

    // The match needs i to count bytes, with a signed limit; indexing the arrays makes gcc walk two pointers.
    for (i = 0; i < (s32)sizeof(D_801A75A0->unk50); i += sizeof(*src)) {
        if (flags < 0) {
            value = ((D_801A75A0_Struct_Unk50 *)((u8 *)src + i))->half.unk2;
            *(s32 *)((u8 *)dst + i) = ((value * scale - (value << 8)) << 8) / divisor;
        }
        flags <<= 1;
    }
    D_801A75A4 += 3;
}

void func_8019EB34(void) {
}

void func_8019EB3C(void) {
    u16 bits = D_801A7588->unk4A & D_801A7588_STRUCT_UNK4A_FLAG_200; // the match needs the bit in a u16 first
    s32 fromScript = bits;
    s32 frames = D_801A75A4[1];
    s32 divisor = frames * (frames + 1);
    D_801A75A0_Struct *target;
    D_801A75A0_Struct *src;
    s16 *dst;
    u16 flags;
    s32 value;
    s32 i;

    if (fromScript) { // the original leaves target unset here; the loop steps it but never reads through it
        D_801A75A4 += 2;
    } else {
        target = func_801911DC(D_801A75A4[2]);
        D_801A75A4 += 3;
    }
    src = D_801A75A0;
    dst = D_801A75A0->unk68.parts.unk18;
    flags = D_801A7588->unk4A;
    for (i = 0; i < D_801A75A0_STRUCT_UNK50_COUNT; i++, flags <<= 1) {
        if (flags & D_801A7588_STRUCT_UNK4A_FLAG_8000) {
            if (fromScript) {
                value = src->unk68.words[0] * frames;
                value = (*D_801A75A4 << 16) - value;
                value /= divisor;
                D_801A75A4++;
                value >>= 7;
            } else {
                value = (src->unk68.words[0] >> 4) * frames;
                value += src->unk50[0].word >> 4;
                value = (target->unk50[0].word >> 4) - value;
                value /= divisor;
                value >>= 3;
            }
            dst[i] = value >> 4;
        }
        // The match needs both struct pointers stepped by one word; indexing unk50 and unk68 with i doesn't match.
        target = (D_801A75A0_Struct *)((u8 *)target + sizeof(D_801A75A0_Struct_Unk50));
        src = (D_801A75A0_Struct *)((u8 *)src + sizeof(D_801A75A0_Struct_Unk50));
    }
    func_8019ECF4();
}

static void func_8019ECF4(void) {
    s32 flags = 0;

    if (D_801A75A0->unk68.parts.unk18[0] != 0) {
        flags |= D_801A75A0_STRUCT_UNK1A_FLAG_1;
    }
    if (D_801A75A0->unk68.parts.unk18[1] != 0) {
        flags |= D_801A75A0_STRUCT_UNK1A_FLAG_1;
    }
    if (D_801A75A0->unk68.parts.unk18[2] != 0) {
        flags |= D_801A75A0_STRUCT_UNK1A_FLAG_1;
    }
    if (D_801A75A0->unk68.parts.unk18[3] != 0) {
        flags |= D_801A75A0_STRUCT_UNK1A_FLAG_8;
    }
    if (D_801A75A0->unk68.parts.unk18[4] != 0) {
        flags |= D_801A75A0_STRUCT_UNK1A_FLAG_8;
    }
    if (D_801A75A0->unk68.parts.unk18[5] != 0) {
        flags |= D_801A75A0_STRUCT_UNK1A_FLAG_8;
    }
    D_801A75A0->unk18.bytes[2] = flags;
}

void func_8019ED70(void) {
    s32 index = D_801A75A4[1];
    s32 value;

    if (index == 0) {
        // The original also tests index 3, one past the end of unk0, so the last test reads unkC.
        for (index = 1; index < FUNC_8019ED70_COUNT; index++) {
            if (D_801A75A0->unk0[index] == 0) {
                // The match needs the goto; a break and a second test of index adds instructions.
                goto store;
            }
        }
    } else {
    store:
        // unk0 holds addresses as s32. The match needs the sum in a local, with the offset first.
        value = D_801A75A4[2] + (s32)D_801A75A4;
        D_801A75A0->unk0[index] = PSX_KUSEG_AS(value, D_801A75A0->unk0[D_801A7588->unk43]);
        D_801A7584->unkF0.fields.unk0.word = index;
        func_8019F29C();
    }
    D_801A75A4 += 3;
}

void func_8019EE18(void) {
    s32 index = D_801A75A4[1];
    s32 value;

    if (index == 0) {
        // The original also tests index 3, one past the end of unk0, so the last test reads unkC.
        for (index = 1; index < FUNC_8019ED70_COUNT; index++) {
            if (D_801A75A0->unk0[index] == 0) {
                // The match needs the goto; a break and a second test of index adds instructions.
                goto store;
            }
        }
    } else {
    store:
        // unk0 holds addresses as s32. The match needs the sum in a local, with the offset first.
        value = PSX_KUSEG(D_801A75A4[2] + (s32)D_801A75A4);
        D_801A75A0->unk0[index] = value;
        D_801A7584->unkF0.fields.unk0.word = index;
        func_8019F29C();
    }
    D_801A75A4 += 3;
}

void func_8019EECC(void) {
    s32 index = D_801A7588->unk4A >> 14;

    if (index == 0) {
        D_801A75A0->unk0[2] = 0;
        D_801A75A0->unk0[1] = 0;
    } else {
        D_801A75A0->unk0[index] = 0;
    }
    D_801A75A4++;
}

void func_8019EF28(void) {
    s32 value = D_801A75A4[1];

    D_801A75A4++;
    D_801A75A0->unk12 = value;
}

void func_8019EF4C(void) {
    D_801A75A0_Struct *entry;
    D_801A75A0_Struct *current;
    func_8019EF4C_saved saved;
    func_8019EF4C_dst dst;
    s32 *src;
    u8 *list;
    s32 value;
    s32 i;
    s32 index;

    list = D_801A75B0;
    saved.word = D_801A7594->unk38 - 1;
    value = list[saved.word];
    if (value == D_801A75B0_VALUE_FF) { // when this fails, the original still stores entry at the end, unset
        i = 0;
        // Both loops use goto because gcc loads 0xFF only once, before the loop, in a while (1) loop, and copies
        // the test of a while loop to its end.
    find:
        value = list[i];
        if (value != D_801A75B0_VALUE_FF) {
            i++;
            goto find;
        }
        index = 0;
        entry = D_801A758C->unk90;
    search:
        if (entry->unk0[0] != 0) {
            entry++;
            index++;
            goto search;
        }
        list[i] = index;
        // unk0 holds addresses as s32. The match needs the offset read into the local before the address is added.
        value = D_801A75A4[1];
        value += (s32)D_801A75A4;
        entry->unk0[0] = PSX_KUSEG_AS(value, D_801A75A0->unk0[D_801A7588->unk43]);
        D_801A7594->unk18++;
        func_80190FB4(index);
        entry->unk50[3].word = D_801A75A0->unk50[3].word;
        entry->unk50[4].word = D_801A75A0->unk50[4].word;
        entry->unk50[5].word = D_801A75A0->unk50[5].word;
        entry->unk50[0].word = D_801A75A0->unk50[0].word;
        entry->unk50[1].word = D_801A75A0->unk50[1].word;
        entry->unk50[2].word = D_801A75A0->unk50[2].word;
        entry->unk18.bytes[0] = D_801A75A0->unk18.bytes[0];
        entry->unk48 = D_801A75A0->unk48;
        entry->unk18.bytes[3] = D_801A75A0->unk18.bytes[3];
        // The match needs i cleared before the pointers are set, and the pointer walks.
        i = 0;
        src = D_801A75A0->unkB0.words;
        dst.words = entry->unkB0.words;
        for (; i < D_801A75A0_STRUCT_UNKB0_COUNT; i++) {
            *dst.words++ = *src++;
        }
        current = D_801A75A0;
        entry->unk14 = current->unk12;
        entry->unk16 = current->unk14;
        // The match needs the cast for an unsigned load; func_801A2238 needs the field to be signed.
        dst.word = (u16)D_801A7594->unk0;
        D_801A7594->unk0 = dst.word + 1;
        entry->unk12 = dst.word;
        D_801A75A0 = entry;
        saved.ptr = current;
        value = entry->unk18.bytes[0];
        D_801A3230[value]();
        func_80193758();
        D_801A75A0 = saved.ptr;
    }
    D_801A7584->unkF0.fields.unkC.structPtr = entry;
    D_801A75A4 += 2;
}

void func_8019F15C(void) {
    func_8019EF4C();
    D_801A7584->unkF0.fields.unkC.structPtr->unk12 = *D_801A75A4++;
}

void func_8019F19C(void) {
    s32 remaining = D_801A7594->unk40.parts.unk1;
    s32 i;

    // The match needs the separate countdown; comparing i with the count adds instructions.
    for (i = 0; remaining > 0; i++) {
        remaining--;
        func_8019EF4C();
        D_801A7584->unkF0.fields.unkC.structPtr->unk18.bytes[3] = D_801A7594->unk48[i];
        D_801A75A4 -= 2;
    }
    D_801A75A4 += 2;
}

void func_8019F24C(void) {
    D_801A75A0_Struct *current;
    D_801A75A0_Struct *previous;

    func_8019EF4C();
    current = D_801A7584->unkF0.fields.unkC.structPtr;
    previous = current - 1;
    current->unk14 = previous->unk12;
    current->unk16 = previous->unk14;
}

void func_8019F294(void) {
}

static void func_8019F29C(void) {
    s32 index = D_801A7584->unkF0.fields.unk0.word;

    D_801A75A0->unkC[index] = 0;
    D_801A75A0->unk44[index] = 0;
}

void func_8019F2C8(void) {
    D_801A75A0->unk18.bytes[0] = D_801A75A4[1];
    D_801A75A0->unkB0.parts.unk0 = D_801A75A4[2];
    D_801A3230[D_801A75A0->unk18.bytes[0]]();
    D_801A75A4 += 3;
}

void func_8019F348(void) {
    s32 value = D_801A75A4[1]; // the match needs this local reused for the script value and the height difference
    s32 index;
    D_801A75A0_Struct *target;

    D_801A75A0->unk18.bytes[0] = value;
    index = D_801A75A4[2];
    D_801A75A0->unkB0.parts.unk0 = index;
    target = func_801911DC(index);
    if (value == FUNC_8019F348_VALUE_3) {
        D_801A75A0->unk50[5].word =
            func_801924DC(target->unk94.vx, target->unk94.vz, D_801A75A0->unk94.vx, D_801A75A0->unk94.vz) << 16;
        D_801A75A0->unk50[3].word = D_801A7584->unkF0.fields.unkC.word << 16;
        value = D_801A75A0->unk94.vy - target->unk94.vy;
        D_801A75A0->unk50[4].word = value << 16;
    }
    D_801A3230[D_801A75A0->unk18.bytes[0]]();
    D_801A75A4 += 3;
}

void func_8019F450(void) {
}

void func_8019F458(void) {
    func_80191B00(D_801A75A4[1]);
    D_801A75A0->unk1E = 1;
    D_801A75A4 += 2;
}

void func_8019F4AC(void) {
    func_8019F458();
    D_801A75A0->unk1C = 0x16;
}

void func_8019F4D8(void) {
    func_8019F458();
    D_801A75A0->unk1E = 2;
    D_801A75A0->unkB8[0].word = *D_801A75A4++;
}

void func_8019F520(void) {
    func_8019F458();
    D_801A75A0->unk1E = D_801A7588->unk4A >> 12;
}

void func_8019F558(void) {
    func_8019F458();
    D_801A75A0->unk1E = 9;
}

void func_8019F584(void) {
    func_8019F458();
    D_801A75A0->unk1C = 5;
}

void func_8019F5B0(void) {
    func_8019F458();
    D_801A75A0->unk1C = 6;
}

void func_8019F5DC(void) {
    s32 mask = D_801A7588->unk4A >> 9;
    s32 value = D_801A75A0->unkDE;

    // The match needs the result in a local; &= on the field gives other registers.
    value &= ~mask;
    D_801A75A0->unkDE = value;
    D_801A75A4++;
}

void func_8019F61C(void) {
    s32 value = D_801A7588->unk4A >> 9;

    if (value & D_801A75A0_STRUCT_UNKDE_MASK_3) {
        D_801A75A0->unkDE = value;
    } else {
        D_801A75A0->unkDE |= value;
    }
    D_801A75A4++;
}

void func_8019F67C(void) {
    s32 mask = D_801A7588->unk4A >> 9;
    s32 value = D_801A75A0->unkDE;
    s16 *dest;

    // The match needs the result in a local, as in func_8019F5DC.
    value |= mask;
    D_801A75A0->unkDE = value;
    // The match needs a pointer to the field; a direct store is moved after the D_801A75A4 update.
    dest = &D_801A75A0->unkB8[2].half[0];
    *dest = D_801A75A4[1];
    D_801A75A4 += 2;
}

void func_8019F6C0(void) {
    D_801A75A0->unkCA |= D_801A75A0_STRUCT_UNKCA_FLAG_8000;
    D_801A75A4++;
}

void func_8019F6E8(void) {
    D_801A75A0->unkCA &= ~D_801A75A0_STRUCT_UNKCA_FLAG_8000;
    D_801A75A4++;
}

void func_8019F710(void) {
    func_801910EC(D_801A7588->unk42);
    D_801A75A4++;
}

void func_8019F74C(void) {
    func_801910EC(D_801A7588->unk42);
    D_801A75A4++;
}

void func_8019F788(void) {
    func_8019114C(D_801A7588->unk42);
    D_801A75A4++;
}

void func_8019F7C4(void) {
    D_801A75A0->unkCA = D_801A75A4[1];
    D_801A75A4 += 2;
}

void func_8019F7E8(void) {
}

void func_8019F7F0(void) {
}

void func_8019F7F8(void) {
}

void func_8019F800(void) {
    BattleEffectSlot *slot = D_801A7594->unk60[D_801A75A0->unk18.bytes[3]];

    if (!(D_801A7588->unk4A & D_801A7588_STRUCT_UNK4A_FLAG_8000)) {
        slot->flags |= BATTLE_SLOT_FLAG_UNK20;
        D_801A758C->unk7C = func_800BC060(slot, D_801A7588->unk4C, 4, D_801A758C->unk7C);
    } else {
        slot->flags &= ~BATTLE_SLOT_FLAG_UNK20;
    }
    D_801A75A4++;
}

void func_8019F8AC(void) {
    D_801A75A0_Struct *source = func_801911DC(D_801A75A4[1]);
    s32 color;
    s32 green;
    s32 blue;
    s32 *dest;

    color = source->unk94.vx;
    if (color > 0xFF) {
        color = 0xFF;
    } else if (color < 0) {
        color = 0;
    }
    green = source->unk94.vy;
    if (green > 0xFF) {
        green = 0xFF;
    } else if (green < 0) {
        green = 0;
    }
    blue = source->unk94.vz;
    if (blue > 0xFF) {
        blue = 0xFF;
    } else if (blue < 0) {
        blue = 0;
    }
    green <<= 8;
    blue <<= 16;
    color = color | green | blue;
    // The match needs a pointer to the field; a direct load is moved before the D_801A75A4 update.
    dest = &D_801A75A0->unkCC;
    D_801A75A4 += 2;
    // The match needs the kept top byte in blue, as in func_8019F98C.
    blue = *dest & D_801A75A0_STRUCT_UNKCC_MASK_FF000000;
    *dest = color | blue;
}

void func_8019F98C(void) {
    s32 color;
    s32 green;
    s32 blue;

    if (D_801A7588->unk4A & D_801A7588_STRUCT_UNK4A_FLAG_8000) {
        color = D_801A75A4[1];
        D_801A75A4 += 2;
        green = color << 8;
        blue = color << 16;
    } else {
        color = D_801A75A4[1];
        green = D_801A75A4[2];
        blue = D_801A75A4[3];
        D_801A75A4 += 4;
        green <<= 8;
        blue <<= 16;
    }
    color = color | green | blue;
    // The match needs the kept top byte in blue; a single expression gives other registers.
    blue = D_801A75A0->unkCC & D_801A75A0_STRUCT_UNKCC_MASK_FF000000;
    D_801A75A0->unkCC = color | blue;
}

void func_8019FA18(void) {
    D_801A75A0_Struct *source = func_801911DC(D_801A75A4[1]);
    s32 scale = source->unk8C.vx;
    s32 color = source->unk94.vx * scale / 256;
    s32 green = source->unk94.vy * scale / 256;
    s32 blue = source->unk94.vz * scale / 256;
    s32 *dest;

    if (color > 0xFF) {
        color = 0xFF;
    } else if (color < 0) {
        color = 0;
    }
    if (green > 0xFF) {
        green = 0xFF;
    } else if (green < 0) {
        green = 0;
    }
    if (blue > 0xFF) {
        blue = 0xFF;
    } else if (blue < 0) {
        blue = 0;
    }
    green <<= 8;
    blue <<= 16;
    color = color | green | blue;
    // The match needs a pointer to the field; a direct load is moved before the D_801A75A4 update.
    dest = &D_801A75A0->unkCC;
    D_801A75A4 += 2;
    // The match needs the kept top byte in blue, as in func_8019F98C.
    blue = *dest & D_801A75A0_STRUCT_UNKCC_MASK_FF000000;
    *dest = color | blue;
}

void func_8019FB3C(void) {
    s32 color;
    s32 green;
    s32 blue;

    color = D_801A75A0->unk8C.vx;
    if (color > 0xFF) {
        color = 0xFF;
    } else if (color < 0) {
        color = 0;
    }
    green = D_801A75A0->unk8C.vy;
    if (green > 0xFF) {
        green = 0xFF;
    } else if (green < 0) {
        green = 0;
    }
    blue = D_801A75A0->unk8C.vz;
    if (blue > 0xFF) {
        blue = 0xFF;
    } else if (blue < 0) {
        blue = 0;
    }
    green <<= 8;
    blue <<= 16;
    color = color | green | blue;
    // The match needs the kept top byte in blue, as in func_8019F98C.
    blue = D_801A75A0->unkCC & D_801A75A0_STRUCT_UNKCC_MASK_FF000000;
    D_801A75A0->unkCC = color | blue;
    D_801A75A4++;
}

void func_8019FC18(void) {
    s32 value = D_801A7588->unk4A >> 9;

    if (value < 4) {
        value <<= 5;
        value |= D_801A75A0->unk8C.pad & D_801A75A0_STRUCT_UNK92_MASK_19F;
        D_801A75A0->unk8C.pad = value;
        D_801A75A0->unkCC |= D_801A75A0_STRUCT_UNKCC_FLAG_2000000;
    } else {
        value = D_801A75A0->unk8C.pad;
        // The match needs the 16-bit mask; ~0x60 is loaded into a register instead.
        value &= D_801A75A0_STRUCT_UNK92_MASK_FF9F;
        value |= D_801A75A0_STRUCT_UNK92_FLAG_20;
        D_801A75A0->unkCC &= ~D_801A75A0_STRUCT_UNKCC_FLAG_2000000;
        D_801A75A0->unk8C.pad = value;
    }
    D_801A75A4++;
}

void func_8019FCAC(void) {
    s32 value = D_801A75A4[1];
    s32 high;

    D_801A75A4 += 2;
    // The match needs both parts split into locals; a single expression makes gcc load the value too late.
    high = (value & 0x1F0) << 2;
    value &= 0xF;
    D_801A75A0->unk94.pad = D_801A7594->unk1C + value + high;
}

void func_8019FCF4(void) {
    s16 value = D_801A75A4[1];
    // The match needs this second local; shifting value itself fills the delay slot of the first call differently.
    s32 bank = value;
    s32 position;
    s32 offset; // The match needs this reused for the top four bits of unk4A.
    s32 *copy;
    D_801A75A0_Struct *source;

    func_80191DF0(value & 0xFF);
    D_801A7584->unkF0.fields.unk0.word = D_801A7584->unkF0.fields.unkC.word;
    // The match needs copy; indexing D_801A84F0 directly loads its address too late.
    copy = D_801A84F0;
    D_801A7584->unkF0.pointers.unk8 = (u16 *)&copy[(bank >> 8) * FUNC_801A00C0_COUNT];
    position = D_801A75A4[2];
    offset = position & 0xFF;
    // The match needs this line before the store to unkC; after it, position gets another register.
    D_801A7584->unkF0.pointers.unk0 += offset;
    D_801A7584->unkF0.pointers.unkC = position;
    D_801A7584->unkF0.pointers.unk8 += offset;
    offset = D_801A7588->unk4A >> 12;
    switch (offset) {
    case 1:
        D_801A7584->unkF0.pointers.unk4 = D_801A75A4[3];
        source = func_801911DC(D_801A75A4[4]);
        func_80191FAC(source->unk8C.vx, source->unk8C.vy, source->unk8C.vz);
        D_801A75A4 += 5;
        break;
    case 2:
        D_801A7584->unkF0.pointers.unk4 = D_801A75A4[3];
        func_80191FAC(D_801A75A0->unk8C.vx, D_801A75A0->unk8C.vy, D_801A75A0->unk8C.vz);
        D_801A75A4 += 4;
        break;
    default:
        D_801A7584->unkF0.pointers.unk4 = 256;
        func_80191FAC(D_801A75A0->unk8C.vx, D_801A75A0->unk8C.vy, D_801A75A0->unk8C.vz);
        D_801A75A4 += 3;
        break;
    }
}

void func_8019FE6C(void) {
}

void func_8019FE74(void) {
}

void func_8019FE7C(void) {
    // The four bytes of the colour are read as one word.
    u32 color = *(u32 *)&D_800E3D10;
    SVECTOR *offset;
    s32 channel;
    s32 red;
    s32 green;
    s32 blue;
    u32 *dest;

    if (D_801A7588->unk4A >> 9) {
        offset = &D_801A75A0->unk8C;
    } else {
        offset = &D_801A75A0->unk94;
    }
    // The match needs channel shared by all three colours; separate expressions give other registers.
    channel = color & 0xFF;
    red = channel - 0x80;
    // The match needs the cast; without it this is a logical shift.
    channel = (s32)(color & 0xFF00) >> 8;
    green = channel - 0x80;
    channel = (color >> 16) & 0xFF;
    blue = channel - 0x80;
    D_801A7584->unkF0.fields.unk0.word = offset->vx + red;
    D_801A7584->unkF0.fields.unk4 = offset->vy + green;
    D_801A7584->unkF0.fields.unk8 = offset->vz + blue;
    func_8019240C();
    // The match needs a pointer to the field; a direct store is moved after the D_801A75A4 update.
    dest = &D_801A7594->unk60[D_801A75A0->unk18.bytes[3]]->unk028.word;
    *dest = D_801A7584->unkF0.fields.unkC.word;
    D_801A75A4++;
}

void func_8019FF64(void) {
    BattleTint *tint;
    s32 level;
    s32 color;
    s32 count;

    D_801A7584->unkF0.fields.unk0.word = D_801A75A0->unk94.vx;
    D_801A7584->unkF0.fields.unk4 = D_801A75A0->unk94.vy;
    D_801A7584->unkF0.fields.unk8 = D_801A75A0->unk94.vz;
    func_8019240C();
    color = D_801A7584->unkF0.fields.unkC.word;
    level = D_801A75A0->unk8C.vx << 4;
    if (level < 0) {
        level = 0;
    } else if (level > 0x1000) {
        level = 0x1000;
    }
    tint = D_800EF738;
    // The match needs a loop that counts down and walks a pointer.
    for (count = 4; count > 0; count--) {
        tint->level = level;
        // The three colour bytes and the padding after them are written as one word.
        *(s32 *)&tint->r = color;
        tint++;
    }
    D_801A75A4++;
}

void func_801A002C(s32 arg0, s32 *arg1, s16 *arg2) {
    // The match needs these two sums done on integers; indexing arg2 swaps the operands of the add.
    D_801A75A0->unkB8[0].ptr = (s16 *)(D_801A75A4[1] * sizeof(s16) + (intrptr_t)arg2);
    D_801A75A0->unkB8[1].ptr = (s16 *)(D_801A75A4[2] * sizeof(s16) + (intrptr_t)arg2);
    // The match needs arg2 reused here; indexing D_801A84F0 directly gives other registers.
    arg2 = (s16 *)D_801A84F0;
    D_801A75A0->unkB8[2].ptr = &arg2[D_801A75A4[3]];
    D_801A75A0->unkB8[3].word = D_801A75A4[4];
    func_80191188(29);
    D_801A75A4 += 5;
}

void func_801A00B8(void) {
}

void func_801A00C0(s32 arg0, s32 *arg1, s32 *arg2) {
    s16 *operands = D_801A75A4;
    s32 *copy = D_801A84F0;
    s32 i;

    arg1 += operands[1] * FUNC_801A00C0_COUNT;
    arg2 += operands[2] * FUNC_801A00C0_COUNT;
    copy += operands[1] * FUNC_801A00C0_COUNT;
    // The match needs all three pointers walked; indexing them changes the registers.
    for (i = 0; i < FUNC_801A00C0_COUNT; i++) {
        s32 value = *arg2++;

        *copy = value;
        *arg1++ = value;
        copy++;
    }
    D_801A75A4 += 3;
}

void func_801A012C(void) {
    if (D_801A846C == 0) {
        s32 value = D_801A7588->unk4A; // The match needs this reused for the rectangle's index.

        if (value & D_801A7588_STRUCT_UNK4A_FLAG_8000) {
            value = D_801A75A4[1];
            // The match needs the byte offset added first; indexing unk98 swaps the operands.
            func_800BB024(GET_OFFSET(RECT, D_801A758C->unk98, value * sizeof(RECT)), D_801A758C->unkB4);
            D_801A75A4 += 2;
        } else if (value & D_801A7588_STRUCT_UNK4A_FLAG_4000) {
            value = D_801A75A4[1];
            func_800BB024(GET_OFFSET(RECT, D_801A758C->unk98, value * sizeof(RECT)),
                          // The match needs the pointer added first; GET_OFFSET swaps the operands.
                          (u16 *)((u8 *)D_801A7020[D_801A75A4[2] & 0x7F] + (D_801A75A4[3] << 12)));
            D_801A75A4 += 4;
        } else if (value & D_801A7588_STRUCT_UNK4A_FLAG_2000) {
            // The rectangle is stored in the script itself.
            func_800BB024((RECT *)&D_801A75A4[1], D_801A758C->unkB4);
            D_801A75A4 += 5;
        } else {
            func_801A05A8();
        }
    } else {
        D_801A7588->unk3E = D_801A75A0->unkC8;
    }
}

static void func_801A0278(s32 arg0) {
    func_801A0634(arg0);
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A0298);

void func_801A0308(void) {
    func_801A0308_block *block;
    s32 flags;
    s32 size;
    SVECTOR *sv;

    if (D_801A7598->unk30 == 0) {
        ((SVECTOR *)&D_801A7584->unkD0)->vz = D_801A75A4[2];
        ((SVECTOR *)&D_801A7584->unkD0)->pad = D_801A75A4[3];
        block = (func_801A0308_block *)D_801A758C->unk74.ptr;
        block->unk0 = NULL;
        block->unk4 = NULL;
        flags = D_801A75A4[1];
        size = sizeof(func_801A0308_block);
        if (flags & FUNC_801A0308_FLAG_1) {
            block->unk4 = D_801A758C->unk74.ptr + sizeof(func_801A0308_block);
            size = sizeof(func_801A0308_block) + 0x4000;
        }
        if (flags & FUNC_801A0308_FLAG_2) {
            block->unk0 = D_801A758C->unk74.ptr + size;
            size += 0x1000;
        }
        block->unk8 = D_801A758C->unk74.ptr + size;
        D_801A75A0->unkB8[3].word = block->unkC = size + 0x5DC0;
        func_80191604(block->unkC);
        block->unk10.arg.unk04 = D_801A758C->unk74.structPtr;
        func_80192CE4();
        sv = &D_801A7584->unkF0.sv;
        // vx and vy are copied as one word.
        *(s32 *)&sv->vx = *(s32 *)&D_801A75A0->unk94.vx;
        sv->vz = D_801A75A0->unk94.vz;
        RotTransPers(sv, (s32 *)&D_801A7584->unkD0, &D_801A7584->unkF0.fields.unkC.word, &D_801A7584->unkF0.fields.unkC.word);
        D_801A7584->unkF0.fields.unk0.word = (s32)block; // the word holds the block's address
        func_80191748();
    }
    D_801A75A4 += 4;
}

void func_801A0470(void) {
    D_801A75A4 += 3;
}

void func_801A0488(void) {
    D_801A75A4 += 5;
}

void func_801A04A0(void) {
}

void func_801A04A8(void) {
    s32 value = D_801A75A4[1];

    if (value != -1) {
        func_80191E5C(value);
        D_801A75A0->unk8C.pad = D_801A7584->unkF0.fields.unkC.word;
        D_801A75A0->unk9E = D_801A7584->unkF0.fields.unk8;
        D_801A75A0->unk94.pad = func_80191ED4(value);
    } else {
        D_801A75A0->unk8C.pad = 0;
        D_801A75A0->unk94.pad = 0;
        D_801A75A0->unk9E = 0;
    }
    D_801A75A4 += 2;
}

void func_801A0550(void) {
    D_801A75A0->unk8C.pad = D_801A75A4[1];
    D_801A75A0->unk94.pad = D_801A75A4[2];
    D_801A75A4 += 3;
}

void func_801A0580(void) {
}

void func_801A0588(void) {
}

void func_801A0590(void) {
}

void func_801A0598(void) {
}

void func_801A05A0(void) {
}

static s32 func_801A05A8(void) {
    s32 result;

    func_80191D2C(D_801A75A4[1]);
    result = func_80191C38(D_801A7584->unkF0.fields.unk0.rectPtr, D_801A7584->unkF0.fields.unkC.halfPtr);
    if (result == 0) {
        D_801A75A4 += 2;
    } else {
        D_801A7588->unk3E = D_801A75A0->unkC8;
    }
    return result;
}

static s32 func_801A0634(s32 arg0) {
    if (D_801A846C == 0) {
        func_80191DF0(D_801A75A4[1]);
        arg0 = func_80191C38(D_801A7584->unkF0.fields.unk0.rectPtr, D_801A7584->unkF0.fields.unkC.halfPtr);
        if (arg0 == 0) {
            D_801A75A4 += 2;
        } else {
            D_801A7588->unk3E = D_801A75A0->unkC8;
        }
    } else {
        D_801A7588->unk3E = D_801A75A0->unkC8;
    }
    return arg0;
}

void func_801A06D4(void) {
    D_801A7730_Struct *matrix = func_80191324();
    s32 *src;
    s32 *dst;
    s16 *cell;

    RotMatrix(&D_801A75A0->unk94, &matrix->mtx);
    // The match needs both translations copied through pointers.
    src = D_801A7730[0].mtx.t;
    dst = matrix->mtx.t;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    MulMatrix2(&D_801A7730[0].mtx, &matrix->mtx);
    // matrix is one of the slots 1 to 63 of D_801A7730, so matrix[2] is another slot of that array.
    // For slots 62 and 63 the original writes past its end. The match needs the store made through
    // a pointer; assigning the element directly lets gcc load D_801A75A4 before the store.
    cell = &matrix[2].mtx.m[1][1];
    *cell = 0;
    D_801A75A4 += 2;
}

void func_801A0758(void) {
    D_801A7730_Struct *matrix = func_80191324();
    s32 *last;
    s16 *cell;

    SetRotMatrix(&D_801A7730[0].mtx);
    SetTransMatrix(&D_801A7730[0].mtx);
    RotTrans(&D_801A75A0->unk94, (VECTOR *)matrix->mtx.t, &D_801A7584->unkF0.fields.unk0.word);
    matrix->words[0] = D_801A7730[0].words[0];
    matrix->words[1] = D_801A7730[0].words[1];
    matrix->words[2] = D_801A7730[0].words[2];
    matrix->words[3] = D_801A7730[0].words[3];
    // The match needs these two stores made through pointers; assigning the fields directly lets gcc
    // load D_801A758C and D_801A75A4 before the stores.
    last = &matrix->words[4];
    *last = D_801A7730[0].words[4];
    cell = &matrix->parts.unk12;
    *cell = D_801A758C->unk2;
    D_801A75A4 += 2;
}

void func_801A082C(void) {
    D_801A7730_Struct *matrix = func_80191324();
    // The match needs this read in its own statement, before D_801A75A0 is loaded.
    s32 mode = D_801A7588->unk4A >> 12;
    s32 *z;
    s16 *cell;

    MulMatrix0(&D_801A7730[0].mtx, func_80191440(&D_801A75A0->unk8C, mode), &matrix->mtx);
    matrix->mtx.t[0] = D_801A75A0->unk94.vx;
    matrix->mtx.t[1] = D_801A75A0->unk94.vy;
    // The match needs these two stores made through pointers; assigning the fields directly lets gcc
    // load D_801A758C and D_801A75A4 before the stores.
    z = &matrix->mtx.t[2];
    *z = D_801A75A0->unk94.vz;
    cell = &matrix->parts.unk12;
    *cell = D_801A758C->unk2;
    D_801A75A4 += 2;
}

void func_801A08E4(void) {
    D_801A7730_Struct *matrix = func_80191324();
    s16 *cell;

    SetRotMatrix(&D_801A7730[0].mtx);
    SetTransMatrix(&D_801A7730[0].mtx);
    RotTrans(&D_801A75A0->unk94, (VECTOR *)matrix->mtx.t, &D_801A7584->unkF0.fields.unk0.word);
    MulMatrix0(&D_801A7730[0].mtx, func_80191440(&D_801A75A0->unk8C, D_801A7588->unk4A >> 12), &matrix->mtx);
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801A75A4 before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801A75A4 += 2;
}

void func_801A0998(void) {
    D_801A7730_Struct *matrix = func_80191324();
    D_801A7730_Struct *entry = func_801913B4(D_801A75A4[2]);
    D_801A7730_Struct *base = D_801A7730; // the match needs the address in a local
    s32 *dst;
    s16 *cell;

    RotMatrix(&D_801A75A0->unk8C, &matrix->mtx);
    MulMatrix(&matrix->mtx, &base->mtx);
    MulMatrix(&matrix->mtx, &entry->mtx);
    // The match needs the translation written through a pointer.
    dst = matrix->mtx.t;
    dst[0] = D_801A75A0->unk94.vx;
    dst[1] = D_801A75A0->unk94.vy;
    dst[2] = D_801A75A0->unk94.vz;
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801A75A4 before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801A75A4 += 3;
}

void func_801A0A6C(void) {
    D_801A7730_Struct *matrix = func_80191324();
    // The match needs this read in its own statement, before D_801A75A0 is loaded.
    s32 mode = D_801A7588->unk4A >> 12;
    // The rotation is copied a word at a time, which a plain MATRIX has no fields for.
    D_801A7730_Struct *rotation = (D_801A7730_Struct *)func_80191440(&D_801A75A0->unk8C, mode);
    s32 *dst;
    s16 *cell;

    matrix->words[0] = rotation->words[0];
    matrix->words[1] = rotation->words[1];
    matrix->words[2] = rotation->words[2];
    matrix->words[3] = rotation->words[3];
    // The match needs these three stores made through pointers; assigning the fields directly lets gcc
    // load D_801A75A0, D_801A758C and D_801A75A4 before the stores.
    dst = &matrix->words[4];
    *dst = rotation->words[4];
    matrix->mtx.t[0] = D_801A75A0->unk94.vx;
    matrix->mtx.t[1] = D_801A75A0->unk94.vy;
    dst = &matrix->mtx.t[2];
    *dst = D_801A75A0->unk94.vz;
    cell = &matrix->parts.unk12;
    *cell = D_801A758C->unk2;
    D_801A75A4 += 2;
}

void func_801A0B4C(void) {
    D_801A7730_Struct *matrix = func_80191324();
    s16 *cell;

    SetRotMatrix(&D_801A7730[0].mtx);
    SetTransMatrix(&D_801A7730[0].mtx);
    RotTrans(&D_801A75A0->unk94, (VECTOR *)matrix->mtx.t, &D_801A7584->unkF0.fields.unk0.word);
    RotMatrix(&D_801A75A0->unk8C, &matrix->mtx);
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801A75A4 before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801A75A4 += 2;
}

void func_801A0BDC(void) {
    D_801A75A4 += 2;
}

void func_801A0BF4(void) {
    s32 index = D_801A75A4[1];
    D_801A75A0_Struct *target = func_801911DC(index);
    D_801A7730_Struct *matrix = func_80191324();
    func_801A0BF4_saved saved;
    MATRIX *parent;
    MATRIX *local;

    // func_80191324 works on the entry D_801A75A0 points at, so it is switched to target and back.
    saved.ptr = D_801A75A0;
    D_801A75A0 = target;
    if (index == 0) {
        parent = &D_801A7730[0].mtx;
    } else {
        parent = &func_80191324()->mtx;
    }
    D_801A75A0 = saved.ptr;
    saved.word = D_801A75A4[2];
    local = &matrix->mtx;
    if (saved.word != 0) {
        // The script holds a byte offset into the entry. GET_OFFSET adds the operands in the wrong order for the match.
        local = (MATRIX *)((u8 *)D_801A75A0 + saved.word);
    }
    CompMatrix(parent, local, &matrix->mtx);
    if (D_801A7588->unk4A & D_801A7588_STRUCT_UNK4A_FLAG_8000) {
        matrix->parts.unk12 = D_801A758C->unk2;
    } else {
        matrix->parts.unk12 = 0;
    }
    D_801A75A4 += 3;
}

void func_801A0CEC(void) {
    D_801A75A0_Struct *target = func_801911DC(D_801A75A4[1]);
    D_801A75A0_Struct *entry = D_801A75A0;
    s16 *cell;
    s32 offset;
    MATRIX *src;
    MATRIX *dst;

    // func_80191324 works on the entry D_801A75A0 points at, so it is switched to target and back.
    D_801A75A0 = target;
    // The match needs both offsets read through a pointer; indexing D_801A75A4 directly lets gcc read
    // them before the stores to D_801A75A0.
    cell = &D_801A75A4[2];
    offset = *cell;
    if (offset == 0) {
        src = &func_80191324()->mtx;
    } else {
        src = (MATRIX *)((u8 *)target + offset); // the script holds a byte offset into the entry
    }
    D_801A75A0 = entry;
    cell = &D_801A75A4[3];
    offset = *cell;
    if (offset == 0) {
        dst = &func_80191324()->mtx;
    } else {
        dst = (MATRIX *)((u8 *)entry + offset);
    }
    func_801915C0(dst, src);
    D_801A75A4 += 4;
}

void func_801A0DA8(void) {
    s32 value = D_801A75A4[1];

    D_801A75A4 += 2;
    D_801A75A0->unk9C = value;
}

void func_801A0DCC(void) {
    D_801A75A0_Struct *from;
    D_801A75A0_Struct *to;
    D_801A7730_Struct *matrix;
    s16 *cell;

    if (D_801A75A4[1] == 0) {
        from = D_801A75A0;
    } else {
        from = func_801911DC(D_801A75A4[1]);
    }
    if (D_801A75A4[2] == 0) {
        to = D_801A75A0;
    } else {
        to = func_801911DC(D_801A75A4[2]);
    }
    matrix = func_80191324();
    func_80192A30(&from->unk94, &to->unk94, &matrix->mtx);
    if (D_801A7588->unk4A & D_801A7588_STRUCT_UNK4A_FLAG_1000) {
        matrix->mtx.t[0] = to->unk94.vx;
        matrix->mtx.t[1] = to->unk94.vy;
        matrix->mtx.t[2] = to->unk94.vz;
    } else {
        matrix->mtx.t[0] = from->unk94.vx;
        matrix->mtx.t[1] = from->unk94.vy;
        matrix->mtx.t[2] = from->unk94.vz;
    }
    CompMatrix(&D_801A7730[0].mtx, &matrix->mtx, &matrix->mtx);
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801A75A4 before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801A75A4 += 3;
}

void func_801A0F10(void) {
    MATRIX *base = &D_801A76F0.mtx;
    MATRIX *local = &D_801A7584->unk20.unk0.mtx;
    D_801A7730_Struct *result = D_801A8170;
    VECTOR *vec;

    result += D_801A75A4[1];
    RotMatrix(&D_801A75A0->unk8C, local);
    // The match needs these three calls wrapped in a do { } while (0).
    do {
        MulMatrix0(base, local, &result->mtx);
        SetRotMatrix(base);
        SetTransMatrix(base);
    } while (0);
    vec = (VECTOR *)result->mtx.t;
    RotTrans(&D_801A75A0->unk94, vec, &D_801A7584->unkF0.vec.vx);
    // The match needs unk12 reached through vec, so the distance between the two is taken from the struct.
    *(s16 *)((u8 *)vec + (u32)&((D_801A7730_Struct *)0)->parts.unk12 - (u32)((D_801A7730_Struct *)0)->mtx.t) = 0;
    D_801A75A4 += 2;
}

void func_801A0FEC(void) {
    D_801A7730_Struct *matrix = func_80191324();
    D_801A7730_Struct *base = D_801A8170;
    s16 *cell;

    // The match needs the index added in its own statement; indexing the array
    // directly makes gcc load the index before the address.
    base += D_801A75A4[1];
    SetRotMatrix(&base->mtx);
    SetTransMatrix(&base->mtx);
    RotTrans(&D_801A75A0->unk94, (VECTOR *)matrix->mtx.t, &D_801A7584->unkF0.fields.unk0.word);
    MulMatrix0(&base->mtx, func_80191440(&D_801A75A0->unk8C, D_801A7588->unk4A >> 12), &matrix->mtx);
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801A75A4 before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801A75A4 += 3;
}

void func_801A10B8(void) {
}

void func_801A10C0(void) {
}

void func_801A10C8(void) {
}

void func_801A10D0(void) {
    s32 x = D_801A75A4[1];
    s32 y = D_801A75A4[2];
    s32 z = D_801A75A4[3];
    s32 baseX = D_801A76E0.vx;
    s32 baseY = D_801A76E0.vy;
    s32 baseZ;
    D_801A75A0_Struct *entry = D_801A75A0;

    // The match needs the first two D_801A76E0 fields read before the first store and vz after it.
    entry->unk50[0].word = (x - baseX) << 16;
    baseZ = D_801A76E0.vz;
    entry->unk50[1].word = (y - baseY) << 16;
    entry->unk50[2].word = (z - baseZ) << 16;
    func_80193758();
    D_801A75A4 += 4;
}

#ifdef NON_MATCHING
void func_801A1158(void) {
    D_801A75A0_Struct *entry = D_801A75A0;
    D_801A75A0_Struct *parent;
    // gte_ldtr copies whole registers, so the halfwords are widened here first.
    s32 x;
    s32 y;
    s32 z;

    D_801A75A0 = func_801911DC(D_801A75A4[1]);
    parent = func_801911DC(D_801A75A0->unk9C);
    SetRotMatrix(func_80191440(&parent->unk8C, D_801A75A4[2]));
    x = parent->unk94.vx;
    y = parent->unk94.vy;
    z = parent->unk94.vz;
    gte_ldtr(x, y, z);
    RotTrans(&D_801A75A0->unk94, &D_801A7584->unkF0.vec, &D_801A7584->unkF0.vec.pad);
    entry->unk50[3].word = D_801A7584->unkF0.vec.vx << 16;
    D_801A75A0 = entry;
    entry->unk50[4].word = D_801A7584->unkF0.vec.vy << 16;
    entry->unk50[5].word = D_801A7584->unkF0.vec.vz << 16;
    D_801A3230[entry->unk18.bytes[0]]();
    D_801A75A4 += 3;
}
#else
INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A1158);
#endif

void func_801A1274(void) {
    D_801A75A0_Struct *target;
    BattleEffectSlot *slot;
    struct EffectAttachment *attach;
    func_801A1274_parent parent;
    D_801A7730_Struct *matrix;
    s16 *cell;
    s32 offset;
    s32 joint;
    s32 length;
    s32 scale;
    s32 value; // the match needs this local reused for the top bits of unk4A and the table index

    if (D_801A7588->unk4A & D_801A7588_STRUCT_UNK4A_FLAG_400) {
        slot = D_801A7594->unk60[D_801A75A0->unk18.bytes[3]];
        attach = &slot->unk060;
        parent.mtx = &slot->mtx;
    } else {
        target = func_801911DC(D_801A75A4[1]);
        parent.block = target->unkB8[1].unkBCPtr;
        if (parent.block == NULL) {
            goto skip; // Putting the code at skip here and returning breaks the match.
        }
        attach = (struct EffectAttachment *)&parent.block->unk10; // the block ends before unk00C, which isn't read here
        parent.mtx = NULL;
    }
    if (D_801A7588->unk4A & D_801A7588_STRUCT_UNK4A_FLAG_800) {
        offset = D_801A75A4[2];
        // The match needs this read through a pointer; indexing D_801A75A4 lets gcc move it after the update.
        cell = &D_801A75A4[3];
        length = *cell;
        D_801A75A4 += 4;
        joint = offset & 0xFF;
        offset = (u16)offset >> 8;
        scale = length << 4;
    } else {
        offset = 0;
        scale = 4096;
        joint = D_801A75A0->unk8C.vx;
        D_801A75A4 += 2;
    }
    if (parent.mtx == NULL) {
        parent.view = &((func_801A1274_view *)D_801A7584)->unk60;
        // The match needs the same local for this source and the matrix written below, which is why it is cast.
        matrix = (D_801A7730_Struct *)D_801A80F0;
        parent.view->unk0.words[0] = matrix->words[0];
        parent.view->unk0.words[1] = matrix->words[1];
        parent.view->unk0.words[2] = matrix->words[2];
        parent.view->unk0.words[3] = matrix->words[3];
        // The match needs the last word stored through a cast; storing to words[4] lets gcc load D_801A75A0 first.
        *(s32 *)&parent.view->unk0.mtx.m[2][2] = matrix->words[4];
        parent.view->unk0.mtx.t[0] = D_801A75A0->unk94.vx;
        parent.view->unk0.mtx.t[1] = D_801A75A0->unk94.vy;
        parent.view->unk0.mtx.t[2] = D_801A75A0->unk94.vz;
        parent.view->unk20.vx = target->unk8C.vx << 4;
        parent.view->unk20.vy = target->unk8C.vy << 4;
        parent.view->unk20.vz = target->unk8C.vz << 4;
        ScaleMatrix(parent.mtx, &parent.view->unk20);
    }
    func_800BC420(attach);
    parent.mtx = func_80192540(attach, joint, scale, parent.mtx);
    value = D_801A7588->unk4A >> 12;
    switch (value) {
    case 2:
        if (offset == 0) {
            matrix = func_80191324();
        } else {
            // The match needs the pointer added first; GET_OFFSET swaps the operands.
            matrix = (D_801A7730_Struct *)((u8 *)D_801A75A0 + offset);
        }
        func_801915C0(&matrix->mtx, parent.mtx);
        matrix->mtx.t[0] = D_801A7584->unkF0.vec.vx;
        matrix->mtx.t[1] = D_801A7584->unkF0.vec.vy;
        matrix->mtx.t[2] = D_801A7584->unkF0.vec.vz;
        break;
    case 1:
        matrix = func_80191324();
        func_801915C0(&matrix->mtx, parent.mtx);
        matrix->mtx.t[0] = D_801A7584->unkF0.vec.vx;
        matrix->mtx.t[1] = D_801A7584->unkF0.vec.vy;
        matrix->mtx.t[2] = D_801A7584->unkF0.vec.vz;
        CompMatrix(&D_801A7730[0].mtx, &matrix->mtx, &matrix->mtx);
        matrix->parts.unk12 = 0;
        break;
    default:
        D_801A75A0->unk50[3].word = D_801A7584->unkF0.vec.vx << 16;
        D_801A75A0->unk50[4].word = D_801A7584->unkF0.vec.vy << 16;
        D_801A75A0->unk50[5].word = D_801A7584->unkF0.vec.vz << 16;
        value = D_801A75A0->unk18.bytes[0];
        D_801A3230[value]();
        break;
    }
    return;

skip:
    if (D_801A7588->unk4A & D_801A7588_STRUCT_UNK4A_FLAG_800) {
        D_801A75A4 += 4;
    } else {
        D_801A75A4 += 2;
    }
}

void func_801A15E4(void) {
}

void func_801A15EC(void) {
}

void func_801A15F4(void) {
    D_801A75A0->unkB8[1].ptr = NULL;
    D_801A75A0->unkCC &= 0x2FFFFFF;
    D_801A75A0->unkD8 = func_801916FC(D_801A75A4[1]);
    func_80191188(1);
    D_801A75A4 += 2;
}

void func_801A1670(void) {
    func_801A15F4();
    D_801A75A0->unk1C = 2;
}

void func_801A169C(void) {
    s16 *dest;

    func_801A15F4();
    D_801A75A0->unk1C = 9;
    // The match needs a pointer to the field; a direct store is moved after the D_801A75A4 update.
    dest = &D_801A75A0->unkB8[2].half[1];
    *dest = *D_801A75A4++;
}

void func_801A16E4(void) {
    D_801A75A0->unkCC = (D_801A75A0->unkCC & D_801A75A0_STRUCT_UNKCC_FLAG_2000000) | 0x808080;
    D_801A75A0->unkD8 = func_801916FC(D_801A75A4[2]);
    D_801A75A0->unkB8[0].word = D_801A75A4[3] << 4;
    D_801A75A0->unkB8[1].ptr = NULL;
    func_80191188(D_801A75A4[1]);
    D_801A75A4 += 4;
}

void func_801A177C(void) {
    D_801A75A0->unkB8[1].ptr = NULL;
    D_801A75A0->unkCC &= 0x2FFFFFF;
    D_801A75A0->unkD8 = func_801916FC(D_801A75A4[1]);
    func_80191188(D_801A7588->unk4A >> 9);
    D_801A75A4 += 2;
}

void func_801A1804(void) {
    D_801A75A0->unkB8[1].ptr = D_801A75A4 + 1;
    D_801A75A4 += 4;
}

void func_801A1828(void) {
    D_801A75A0_Struct *entry;
    D_801A75A0_Struct *saved;
    s16 *args;
    s32 *file;
    func_801A1828_from from;
    SVECTOR *to;
    s32 x;
    s32 y;
    s32 z;

    ((func_801A1828_scratch *)D_801A7584)->unk60 = D_801A75A0;
    D_801A75A0 = func_801911DC(D_801A75A4[1]);
    if (!(D_801A7588->unk4A & D_801A7588_STRUCT_UNK4A_FLAG_8000)) {
        args = D_801A75A0->unkB8[1].ptr;
        entry = func_801911DC(args[0]);
        from.words = func_801916FC(args[1]);
        file = func_801916FC(args[2]);
        from.sv = GET_OFFSET(SVECTOR, from.words, from.words[5]);
        to = GET_OFFSET(SVECTOR, file, file[5]);
        // The match needs the index scaled to bytes in x and the pointer added first; indexing from or using
        // GET_OFFSET changes the code.
        x = D_801A75A4[2] * sizeof(SVECTOR);
        from.sv = (SVECTOR *)((u8 *)from.sv + x);
        to = (SVECTOR *)((u8 *)to + x);
        x = to->vx - from.sv->vx;
        D_801A7584->unkD0.words[4] = x * entry->unk94.vx / 256 + from.sv->vx;
        x = to->vy - from.sv->vy;
        D_801A7584->unkD0.words[5] = x * entry->unk94.vy / 256 + from.sv->vy;
        x = to->vz - from.sv->vz;
        D_801A7584->unkD0.words[6] = x * entry->unk94.vz / 256 + from.sv->vz;
        x = D_801A75A0->unk8C.vx << 4;
        D_801A7584->unkD0.words[4] = D_801A7584->unkD0.words[4] * x / 4096;
        x = D_801A75A0->unk8C.vy << 4;
        D_801A7584->unkD0.words[5] = D_801A7584->unkD0.words[5] * x / 4096;
        x = D_801A75A0->unk8C.vz << 4;
        D_801A7584->unkD0.words[6] = D_801A7584->unkD0.words[6] * x / 4096;
        entry = func_801911DC(D_801A75A0->unk9C);
        x = (D_801A7584->unkD0.words[4] + entry->unk94.vx) << 16;
        // The match needs this update between the first two sums.
        D_801A75A4 += 3;
        y = (D_801A7584->unkD0.words[5] + entry->unk94.vy) << 16;
        z = (D_801A7584->unkD0.words[6] + entry->unk94.vz) << 16;
    } else {
        entry = func_801911DC(D_801A75A0->unk9C);
        from.mtx = func_80191440(&entry->unk8C, D_801A75A4[3]);
        ((func_801A1828_scratch *)D_801A7584)->unk80.vx = D_801A75A0->unk8C.vx << 4;
        ((func_801A1828_scratch *)D_801A7584)->unk80.vy = D_801A75A0->unk8C.vy << 4;
        ((func_801A1828_scratch *)D_801A7584)->unk80.vz = D_801A75A0->unk8C.vz << 4;
        ScaleMatrix(from.mtx, &((func_801A1828_scratch *)D_801A7584)->unk80);
        from.mtx->t[0] = entry->unk94.vx;
        from.mtx->t[1] = entry->unk94.vy;
        from.mtx->t[2] = entry->unk94.vz;
        SetRotMatrix(from.mtx);
        SetTransMatrix(from.mtx);
        RotTrans(&D_801A75A0->unk94, (VECTOR *)from.mtx->t, &((func_801A1828_scratch *)D_801A7584)->unk80.vx);
        SetTransMatrix(from.mtx);
        file = D_801A75A0->unkD8;
        from.sv = GET_OFFSET(SVECTOR, file, file[5]);
        // The byte offset is needed here for the same reason as above.
        x = D_801A75A4[2] * sizeof(SVECTOR);
        RotTrans((SVECTOR *)((u8 *)from.sv + x), &D_801A7584->unkF0.vec, &D_801A7584->unkF0.vec.pad);
        D_801A75A4 += 4;
        x = D_801A7584->unkF0.vec.vx << 16;
        y = D_801A7584->unkF0.vec.vy << 16;
        z = D_801A7584->unkF0.vec.vz << 16;
    }
    saved = ((func_801A1828_scratch *)D_801A7584)->unk60;
    D_801A75A0 = saved;
    saved->unk50[3].word = x;
    saved->unk50[4].word = y;
    saved->unk50[5].word = z;
    // The match needs x reused for the table index.
    x = saved->unk18.bytes[0];
    D_801A3230[x]();
}

void func_801A1BB4(void) {
}

void func_801A1BBC(void) {
}

void func_801A1BC4(void) {
    D_801A75A0_Struct *temp;

    D_801A75A0->unkB8[0].word = D_801A75A4[1];
    func_80191188(2);
    temp = D_801A75A0;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801A75A4 += 2;
}

void func_801A1C2C(void) {
    func_801A1BC4();
    D_801A75A0->unk1C = 3;
}

void func_801A1C58(void) {
    D_801A75A0_Struct *temp;

    D_801A75A0->unkB8[0].word = D_801A75A4[1];
    func_8019114C(D_801A7588->unk42);
    temp = D_801A75A0;
    temp->unk1C = 11;
    temp->unkCC = 0x40000000;
    D_801A75A4 += 2;
}

void func_801A1CD0(void) {
    s32 index = D_801A75A4[1];
    D_801A75A0_Struct *source;
    D_801A75A0_Struct *entry;
    s32 value;

    D_801A75A0->unkB8[0].word = index;
    source = func_801911DC(index);
    func_8019114C(D_801A7588->unk42);
    entry = D_801A75A0;
    entry->unk1C = 4;
    entry->unkCC = (entry->unkCC & D_801A75A0_STRUCT_UNKCC_FLAG_2000000) | D_801A75A0_STRUCT_UNKCC_FLAG_20000000;
    value = source->unk8C.vy;
    D_801A75A0->unkB8[1].word = func_80191674(value);
    D_801A75A0->unkB8[2].word = func_80191674(value);
    D_801A75A0->unkB8[3].word = func_80191674(value);
    D_801A75A4 += 2;
}

void func_801A1D98(void) {
    s32 red;
    s32 green;
    s32 blue;

    D_801A75A0->unkB8[0].word = D_801A75A4[1];
    red = D_801A75A4[2];
    green = D_801A75A4[3] << 8;
    blue = D_801A75A4[4] << 16;
    D_801A75A0->unkB8[1].word = red | green | blue;
    red = D_801A75A4[5];
    green = D_801A75A4[6] << 8;
    blue = D_801A75A4[7] << 16;
    D_801A75A0->unkB8[2].word = red | green | blue;
    D_801A75A0->unkCC = (D_801A75A0->unkCC & D_801A75A0_STRUCT_UNKCC_FLAG_2000000) |
                        D_801A75A0_STRUCT_UNKCC_FLAG_8000000 | D_801A75A0_STRUCT_UNKCC_FLAG_10000000 |
                        D_801A75A0_STRUCT_UNKCC_FLAG_20000000;
    D_801A75A0->unk1C = 26;
    D_801A75A0->unk18.bytes[0] = 0;
    func_8019114C(D_801A7588->unk42);
    D_801A75A4 += 8;
}

void func_801A1E64(void) {
    D_801A7FB0_Struct *dest = D_801A7FB0;
    D_801A7584_Struct_Unk20_Fields *scratch;
    D_801A75A0_Struct *source;
    s32 index;
    s32 value; // the match needs each scaled value in an s32 first; without it gcc loads the fields unsigned
    s32 *cell;

    // The match needs the index scaled in the local itself; indexing the array uses another register.
    index = D_801A75A4[1];
    index *= sizeof(D_801A7FB0_Struct);
    dest = GET_OFFSET(D_801A7FB0_Struct, dest, index);
    scratch = &D_801A7584->unk20;
    index = D_801A75A4[2];
    if (index != -1) {
        source = func_801911DC(index);
        value = source->unk94.vx << 4;
        scratch->unk0.mtx.m[0][0] = value;
        value = source->unk94.vy << 4;
        scratch->unk0.mtx.m[0][1] = value;
        value = source->unk94.vz << 4;
        scratch->unk0.mtx.m[0][2] = value;
        value = source->unk8C.vx << 4;
        dest->unk20.m[0][0] = value;
        value = source->unk8C.vy << 4;
        dest->unk20.m[1][0] = value;
        value = source->unk8C.vz << 4;
        dest->unk20.m[2][0] = value;
    } else {
        scratch->unk0.mtx.m[0][0] = scratch->unk0.mtx.m[0][1] = scratch->unk0.mtx.m[0][2] = 0;
    }
    index = D_801A75A4[3];
    if (index != -1) {
        source = func_801911DC(index);
        value = source->unk94.vx << 4;
        scratch->unk0.mtx.m[1][0] = value;
        value = source->unk94.vy << 4;
        scratch->unk0.mtx.m[1][1] = value;
        value = source->unk94.vz << 4;
        scratch->unk0.mtx.m[1][2] = value;
        value = source->unk8C.vx << 4;
        dest->unk20.m[0][1] = value;
        value = source->unk8C.vy << 4;
        dest->unk20.m[1][1] = value;
        value = source->unk8C.vz << 4;
        dest->unk20.m[2][1] = value;
    } else {
        scratch->unk0.mtx.m[1][0] = scratch->unk0.mtx.m[1][1] = scratch->unk0.mtx.m[1][2] = 0;
    }
    index = D_801A75A4[4];
    if (index != -1) {
        source = func_801911DC(index);
        value = source->unk94.vx << 4;
        scratch->unk0.mtx.m[2][0] = value;
        value = source->unk94.vy << 4;
        scratch->unk0.mtx.m[2][1] = value;
        value = source->unk94.vz << 4;
        scratch->unk0.mtx.m[2][2] = value;
        value = source->unk8C.vx << 4;
        dest->unk20.m[0][2] = value;
        value = source->unk8C.vy << 4;
        dest->unk20.m[1][2] = value;
        value = source->unk8C.vz << 4;
        dest->unk20.m[2][2] = value;
    } else {
        scratch->unk0.mtx.m[2][0] = scratch->unk0.mtx.m[2][1] = scratch->unk0.mtx.m[2][2] = 0;
    }
    scratch->unk30.vx = (D_801A75A0->unk94.vx & FUNC_801A1E64_MASK_FF) << 4;
    scratch->unk30.vy = (D_801A75A0->unk94.vy & FUNC_801A1E64_MASK_FF) << 4;
    scratch->unk30.vz = (D_801A75A0->unk94.vz & FUNC_801A1E64_MASK_FF) << 4;
    RotMatrix(&scratch->unk30, &dest->unk0.mtx);
    MulMatrix2(&scratch->unk0.mtx, &dest->unk0.mtx);
    dest->unk40.vx = D_801A75A0->unk8C.vx << 4;
    dest->unk40.vy = D_801A75A0->unk8C.vy << 4;
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801A75A4 before the store.
    cell = &dest->unk40.vz;
    *cell = D_801A75A0->unk8C.vz << 4;
    D_801A75A4 += 5;
}

void func_801A2110(void) {
    s32 value = D_801A75A4[1];

    if (value == -1) {
        value = 0;
    }
    D_801A75A0->unkE1 = value;
    D_801A75A4 += 2;
}

void func_801A2150(void) {
    SetFarColor(D_801A75A0->unk8C.vx, D_801A75A0->unk8C.vy, D_801A75A0->unk8C.vz);
    SetFogNear(D_801A75A0->unk94.vx, D_801A75A0->unk94.vy);
    D_801A75A4++;
}

void func_801A21B8(void) {
    SetFarColor(D_801A75A0->unk8C.vx, D_801A75A0->unk8C.vy, D_801A75A0->unk8C.vz);
    SetFogFar(D_801A75A0->unk94.vx, D_801A75A0->unk94.vy);
    D_801A75A4++;
}

#ifdef NON_MATCHING
void func_801A2220(void) {
    D_801A75A4 += 2;
}
#else
INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A2220);
#endif

void func_801A2238(void) {
    s32 i;
    // The match needs value, word and dst to be reused for the unrelated steps below.
    s32 value;
    s32 *word;
    s32 *dst;
    s32 (*unkD8)[2];
    s32 (*unk120)[2];
    BattleEffectSlot *slot;

    word = &D_801A759C->unk8.word;
    *word = 0x80000000;
    D_801A758C->unk74.ptr = D_801A758C->unk70;
    word = (s32 *)D_801A7020[1];
    value = word[7];
    D_801A75A0 = D_801A758C->unk90 = (D_801A75A0_Struct *)((u8 *)word + value);
    dst = (s32 *)D_801A7630;
    word = (s32 *)D_801A75B0;
    value = -1;
    // Both byte lists are filled a word at a time. The match needs i to count bytes.
    for (i = 0; i < D_801A7630_COUNT; i += sizeof(s32)) {
        *(s32 *)((u8 *)word + i) = *(s32 *)((u8 *)dst + i) = value;
    }
    D_801A75B0[0] = 0;
    D_801A7594->unk18 = 1;
    // unk40 and unk14 are cleared through word because a direct store doesn't match.
    word = &D_801A7594->unk40.word;
    *word = 0;
    D_801A7594->unk0 = -0x8000;
    D_801A7594->unk2 = 0;
    D_801A7594->unk1A = 0;
    D_801A759C->unkC.word = 0x04000080;
    D_801A7594->unk38 = 8;
    word = &D_801A7594->unk14.word;
    *word = 0;
    D_801A7594->unk3A = 0;
    D_801A846C = 0;
    D_801A846D = 0xFF;
    D_801A7588->unk45 = 0;
    D_801A758C->unkA2 = 0;
    D_801A7594->unk168[2] = 0;
    D_801A7594->unk168[1] = 0;
    D_801A7594->unk168[0] = 0;
    // Indexing word here makes the compiler clear the array backwards.
    word = (s32 *)D_801A7F30;
    for (i = 0; i < D_801A7F30_COUNT / 2; i++) {
        *word++ = 0;
    }
    // Indexing D_801A75A0 or walking it with a struct pointer doesn't match.
    word = D_801A75A0->unk0;
    for (i = 0; i < D_801A7594->unk38; i++) {
        *word = 0;
        word += sizeof(D_801A75A0_Struct) / sizeof(s32);
    }
    func_80190FB4(0);
    D_801A75A0->unk12 = 0;
    func_801A2698();
    // The match needs word for unk84 here, so its entries are indexed by hand.
    word = D_801A7594->unk84[0].words;
    unkD8 = D_801A7594->unkD8;
    unk120 = D_801A7594->unk120;
    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        slot = &D_800EF2D0[i];
        D_801A7594->unk60[i] = slot;
        // Each pair of halfwords is copied as one word.
        dst = &word[i * 2];
        dst[0] = *(s32 *)&slot->pos.vx;
        dst[1] = *(s32 *)&slot->pos.vz;
        dst = unk120[i];
        dst[0] = *(s32 *)&slot->unk094;
        dst[1] = *(s32 *)&slot->unk098;
        dst = unkD8[i];
        dst[0] = *(s32 *)&slot->unkC;
        dst[1] = *(s32 *)&slot->unk10;
    }
    // unk0 holds addresses as s32.
    D_801A75A0->unk0[0] = (s32)D_801A758C->unk94;
}

static void func_801A2464(void) {
    D_801A759C->unk0 = 1;
    func_801A2238();
}

void func_801A2490(void) {
    func_801A2490_value value;
    D_801A75A0_Struct *entry;
    s32 *word;
    s32 i;

    if (D_801A758C->unkD0 < D_801A758C->unkD1) {
        value.ptr = D_801A75A4;
        entry = D_801A75A0;
        D_801A758C->unkD0++;
        func_801A2238();
        D_801A75A4 = value.ptr;
        D_801A75A0 = entry;
        // The match needs the pointer stepped here; indexing it moves the load.
        value.word = *++value.ptr;
        // The offset is in bytes.
        D_801A75A4 = (s16 *)((u8 *)D_801A75A4 + value.word);
        D_801A7588->unk44 = 0;
        D_801A7588->unk3E = 0;
    } else {
        // The byte list is filled a word at a time. Indexing word here makes the compiler fill it backwards.
        word = (s32 *)D_801A75B0;
        value.word = -1;
        for (i = 0; i < D_801A75B0_COUNT / 4; i++) {
            *word++ = value.word;
        }
        // unk8 is cleared through word because a direct store doesn't match.
        word = &D_801A759C->unk8.word;
        *word = 0;
        D_801A75A4 = NULL;
        D_801A75A0->unk0[0] = D_801A75A0->unk0[1] = D_801A75A0->unk0[2] = 0;
        D_801A7588->unk3E = -1;
        D_801A7594->unk18 = 0;
        D_801A7594->unk1A = 4;
    }
}

void func_801A25A0(void) {
    s32 count = D_801A7594->unk1A;

    if (count > 0) {
        D_801A7594->unk1A = count - 1;
        return;
    }
    func_801A2678();
    if (D_801A758C->unk70 != NULL) {
        D_801A758C->unk74.ptr = NULL;
        D_801A758C->unk70 = NULL;
    }
}

void func_801A2604(void) {
    if (D_801A758C->unkD0 >= D_801A758C->unkD1) {
        // The offset is in bytes.
        D_801A75A4 = (s16 *)((u8 *)D_801A75A4 + D_801A75A4[1]);
    } else {
        D_801A758C->unkD0++;
        func_801A2698();
        D_801A75A4 += 2;
    }
}

static void func_801A2678(void) {
    s32 *unk8 = &D_801A759C->unk8.word; // a D_801A759C_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801A759C->unk0 = 0;
    D_801A7594->unk1A = 0;
}

static void func_801A2698(void) {
    EffectAnimSet *animSet;
    EffectAnim *anim;
    func_801A2698_result result;
    BattleEffectSlot *entry;
    SubEntry *part;
    s16 *dest;
    s32 i;
    s32 count;
    s32 seen;
    s32 value; // The match needs this reused for the byte offset and the bit.

    value = D_801A758C->unkD0;
    animSet = D_801A758C->unkC0;
    value *= sizeof(EffectAnim);
    anim = animSet->anims;
    anim = GET_OFFSET(EffectAnim, anim, value);
    D_801A758C->unkCC = anim;
    result.anim = anim;
    D_801A7594->unk44 = animSet->slot;
    D_801A7594->unk48[0] = animSet->anims->parts->half[0].unk0;
    for (i = 0, entry = D_800EF2D0, dest = D_801A7594->unk4E; i < D_800EF2D0_COUNT; entry++, dest++, i++) {
        *dest = entry->flags;
    }
    seen = 0;
    count = 0;
    // The match needs this loop to count down.
    for (i = result.anim->unk010, part = result.anim->parts; i > 0; i--, part++) {
        result.word = part->half[0].unk0;
        value = 1;
        value <<= result.word;
        if (!(seen & value)) {
            D_801A7594->unk48[count] = result.word;
            seen |= value;
            D_801A7594->unkCC[result.word] = count;
            count++;
        }
    }
    D_801A75A0->unk18.bytes[3] = D_801A7594->unk48[0];
    D_801A7594->unk40.parts.unk1 = count;
}

// The match needs the gotos here. With loops, gcc loads the globals' addresses before the loop, and with the code
// after run_script nested in its if, that code isn't placed at the end.
static void func_801A27A4(void) {
    s32 value; // The match needs this reused for the list entry, the wait and the script halfword.
    s32 script;

    D_801A7588->unk3E = 0;
    D_801A7588->unk4C = D_801A7588->unk38;
    D_801A7588->unk44 = 0;
next_entry:
    value = D_801A75B0[D_801A7588->unk44];
    if (value == D_801A75B0_VALUE_FF) {
        return;
    }
    if (D_801A7588->unk45 == 0 || value & D_801A75B0_FLAG_80) {
        D_801A7588->unk42 = value & ~D_801A75B0_FLAG_80;
        // The match needs the byte offset added first; indexing swaps the operands.
        D_801A75A0 = GET_OFFSET(D_801A75A0_Struct, D_801A758C->unk90,
                                D_801A7588->unk42 * sizeof(D_801A75A0_Struct));
        D_801A7588->unk43 = 0;
        do {
            // unk0 holds addresses as s32.
            script = D_801A75A0->unk0[D_801A7588->unk43];
            D_801A75A4 = (s16 *)script;
            if (PSX_IS_PTR(script)) {
                goto run_script;
            }
        script_done:
            D_801A7588->unk43++;
        } while (D_801A7588->unk43 < D_801A75A0_STRUCT_UNK0_COUNT);
    }
    D_801A7588->unk44++;
    goto next_entry;

run_script:
    value = D_801A75A0->unkC[D_801A7588->unk43];
    if (value > 0) {
        value -= D_801A75A0->unkC8;
        D_801A75A0->unkC[D_801A7588->unk43] = value;
    } else {
    loop:
        value = *D_801A75A4;
        D_801A7588->unk4A = value;
        // The match needs the mask in its own statement.
        value &= D_801A7588_STRUCT_UNK4A_MASK_1FF;
        D_801A35C0[value]();
        if (D_801A7588->unk3E == 0) {
            goto loop;
        }
        value = D_801A7588->unk3E - D_801A75A0->unkC8;
        D_801A75A0->unkC[D_801A7588->unk43] += value;
        D_801A7588->unk3E = 0;
        D_801A75A0->unk0[D_801A7588->unk43] = (s32)D_801A75A4;
    }
    goto script_done;
}

void func_801A299C(void) {
    D_801A7588->unk3E = (D_801A7588->unk4A >> 9) << 7;
    D_801A75A4++;
}

static void func_801A29C8(void) {
    s32 i;
    s32 value; // The match needs this reused for unk42 and unk12.
    u16 *entry;

    if (D_801A7588->unk43 == 0) {
        D_801A75A0->unk0[0] = 0;
        D_801A75A0->unk0[1] = 0;
        D_801A75A0->unk0[2] = 0;
        // The first two halfwords of unkC are cleared as one packed word.
        *(s32 *)D_801A75A0->unkC = 0;
        value = D_801A7588->unk42;
        func_80191030(value);
        func_801910EC(value);
        D_801A75A4 = NULL;
        D_801A7594->unk18--;
        D_801A7588->unk3E = D_801A75A0->unkC8;
        D_801A7588->unk44--;
        value = D_801A75A0->unk12;
        // The match needs the entries read as unsigned through a pointer walk; indexing the array doesn't match.
        entry = (u16 *)D_801A7F30;
        for (i = 0; i < D_801A7F30_COUNT; i++, entry++) {
            if (value == *entry) {
                *entry = 0;
                return;
            }
        }
    } else {
        D_801A75A4 = NULL;
        D_801A7588->unk3E = -0x8000;
    }
}

void func_801A2AC4(void) {
    if (func_801911DC(D_801A75A4[1]) == D_801A758C->unk90) {
        func_801A29C8();
    } else {
        D_801A7588->unk3E = 0x80;
    }
}

void func_801A2B28(void) {
}

void func_801A2B30(void) {
    if (D_801A758C->unk0 & D_801A758C_STRUCT_UNK0_FLAG_8000) {
        D_801A75A4 += 2;
    } else {
        // The offset is in bytes.
        D_801A75A4 = (s16 *)((u8 *)D_801A75A4 + D_801A75A4[1]);
    }
}

void func_801A2B88(void) {
    if (D_801A758C->unk0 & D_801A758C_STRUCT_UNK0_FLAG_8000) {
        // The offset is in bytes.
        D_801A75A4 = (s16 *)((u8 *)D_801A75A4 + D_801A75A4[1]);
    } else {
        D_801A75A4 += 2;
    }
}

void func_801A2BE0(void) {
    D_801A75A4 += 2;
}

void func_801A2BF8(void) {
    if (D_801A758C->unk0 & D_801A758C_STRUCT_UNK0_FLAG_2000) {
        D_801A75A4 += 2;
    } else {
        // The offset is in bytes.
        D_801A75A4 = (s16 *)((u8 *)D_801A75A4 + D_801A75A4[1]);
    }
}

void func_801A2C50(void) {
    s32 value = func_801916CC(D_801A75A4[1]) * D_801A75A0->unkC8;

    D_801A75A4 += 2;
    if (value != 0) {
        D_801A7588->unk3E = value;
    }
}

void func_801A2CC4(void) {
    s32 value = D_801A75A4[1];

    value *= D_801A7594->unkCC[D_801A75A0->unk18.bytes[3]];
    D_801A75A4 += 2;
    D_801A7588->unk3E = value << 7;
}

void func_801A2D14(void) {
    D_801A7584->unkF0.fields.unk0.word = D_801A75A0->unkB8[3].word;
    func_80191638();
    D_801A75A4++;
}

// The match needs the gotos here. With loops, gcc loads the globals' addresses before the loop, and with the code
// after run_script nested in its if, that code isn't placed at the end.
static void func_801A2D58(void) {
    s32 value; // The match needs this reused for the list entry, the wait and the script halfword.
    s32 script;

    D_801A7588->unk3E = 0;
    D_801A7588->unk44 = 0;
next_entry:
    value = D_801A75B0[D_801A7588->unk44];
    if (value == D_801A75B0_VALUE_FF) {
        return;
    }
    if (D_801A7588->unk45 == 0 || value & D_801A75B0_FLAG_80) {
        D_801A7588->unk42 = value & ~D_801A75B0_FLAG_80;
        // The match needs the byte offset added first; indexing swaps the operands.
        D_801A75A0 = GET_OFFSET(D_801A75A0_Struct, D_801A758C->unk90,
                                D_801A7588->unk42 * sizeof(D_801A75A0_Struct));
        D_801A7588->unk43 = 0;
        do {
            // unk0 holds addresses as s32.
            script = D_801A75A0->unk0[D_801A7588->unk43];
            D_801A75A4 = (s16 *)PSX_KUSEG_ADDR(script);
            if (PSX_IS_KUSEG(script)) {
                goto run_script;
            }
        script_done:
            D_801A7588->unk43++;
        } while (D_801A7588->unk43 < D_801A75A0_STRUCT_UNK0_COUNT);
    }
    D_801A7588->unk44++;
    goto next_entry;

run_script:
    value = D_801A75A0->unkC[D_801A7588->unk43];
    if (value > 0) {
        value -= D_801A75A0->unkC8;
        D_801A75A0->unkC[D_801A7588->unk43] = value;
    } else {
    loop:
        value = *D_801A75A4;
        D_801A7588->unk4A = value;
        // The match needs the mask in its own statement.
        value &= D_801A7588_STRUCT_UNK4A_MASK_1FF;
        D_801A35C0[value]();
        if (D_801A7588->unk3E == 0) {
            goto loop;
        }
        value = D_801A7588->unk3E - D_801A75A0->unkC8;
        D_801A75A0->unkC[D_801A7588->unk43] += value;
        D_801A7588->unk3E = 0;
        D_801A75A0->unk0[D_801A7588->unk43] = PSX_KUSEG_AS((s32)D_801A75A4, D_801A75A0->unk0[D_801A7588->unk43]);
    }
    goto script_done;
}

void func_801A2F48(void) {
    D_801A758C->unkA0 = 0x16D;
}
