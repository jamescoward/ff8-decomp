/**
 * @file effect_204.c
 * @brief Alexander Summon (Holy Judgment)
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
#include "effect/effect_204.h"
#include "cd.h"
#include "snd_init.h"
#include "battle/bc_object17.h"
#include "battle/bc_object2.h"
#include "effect/gte_func_801934CC.h"
#include "btl_transition.h"
#include "peripherals/vibration.h"
#include "effect/gte_func_801A459C.h"

#define FUNC_8019593C_VALUE_38000000 0x38000000

#define FUNC_8019593C_MASK_2FFFFFF 0x2FFFFFF

#define FUNC_8019593C_CODE_G4 0x3A

#define D_801B4980_VALUE_7654 0x7654
#define D_801B498C_FLAG_80 0x80
#define D_801B498C_VALUE_FF 0xFF
#define D_801B4A0C_VALUE_FF 0xFF
#define D_801B4A0C_FLAG_80 0x80
#define FUNC_801911DC_VALUE_FFF0 0xFFF0
#define FUNC_801911DC_FLAG_4000 0x4000
#define FUNC_801911DC_MASK_3FFF 0x3FFF
#define FUNC_801911DC_MASK_3 0x3
#define FUNC_80191440_COUNT 6
#define FUNC_801917B8_FLAG_8000 0x8000
#define FUNC_801917B8_MASK_7F00 0x7F00
#define FUNC_801917B8_MASK_FF 0xFF
#define FUNC_801917B8_MASK_2FFFFFF 0x2FFFFFF
#define FUNC_801917B8_VALUE_2C000000 0x2C000000
#define FUNC_801918F0_COUNT 12
#define FUNC_80191C64_FLAG_8000 0x8000
#define FUNC_8019247C_MAX 10000
#define FUNC_80193540_COUNT 6
#define FUNC_80194074_MASK_FFF 0xFFF
#define FUNC_80194544_COUNT 0xFFF
#define FUNC_80198A28_SIZE 20
#define FUNC_80199D20_COUNT 4
#define FUNC_80199DE4_COUNT 4
#define FUNC_8019A380_COUNT 3
#define FUNC_8019A4D0_SIZE 16
#define FUNC_8019B058_VALUE_8 8
#define FUNC_8019B180_COUNT 3
#define FUNC_8019B5E8_FLAG_8000 0x8000
#define FUNC_8019B5E8_MASK_7FFF 0x7FFF
#define FUNC_8019B68C_FLAG_20 0x20
#define FUNC_8019B68C_FLAG_80 0x80
#define FUNC_8019B68C_MASK_1F 0x1F
#define FUNC_8019B68C_MASK_7F 0x7F
#define FUNC_8019B68C_MASK_7FFF 0x7FFF
#define FUNC_8019B68C_VALUE_363 363
#define FUNC_8019B68C_VALUE_FF 0xFF
#define FUNC_8019C130_MASK_3FFF 0x3FFF
#define FUNC_8019C504_COUNT 6
#define FUNC_8019C504_MASK_F 0xF
#define FUNC_8019C504_OFFSET 10
#define FUNC_8019D250_VALUE_61 0x61
#define FUNC_8019D34C_OUTER_COUNT 2
#define FUNC_8019D34C_INNER_COUNT 3
#define FUNC_8019DEBC_COUNT 4
#define FUNC_8019E494_VALUE_3 3
#define FUNC_8019F20C_COUNT 128
#define FUNC_80195BF4_COUNT 2
#define FUNC_80195BF4_WORDS_COUNT 7
#define FUNC_80195BF4_CLIP_SIZE ((224 << 16) | 320)
#define FUNC_80195BF4_BACKGROUND 0x1000000
#define FUNC_80195BF4_MASK_3C0 0x3C0
#define FUNC_80195BF4_FLAG_100 0x100
#define FUNC_80195BF4_CODE_FT4 0x2C000000
#define FUNC_80195BF4_POLY_COUNT 5
#define FUNC_80195F20_MASK_3C0 0x3C0
#define FUNC_80195F20_MASK_FFC0 0xFFC0
#define FUNC_80195F20_MASK_3F 0x3F
#define FUNC_80195F20_FLAG_100 0x100
#define FUNC_80195F20_CODE_GT3 0x34000000
#define FUNC_80195F20_CODE_GT4 0x3C000000
#define FUNC_80195F20_COUNT 16
#define FUNC_80195F20_ROW 24

// The match needs func_80195BF4 to read D_800E3F78 as a struct member; gcc moves a plain read above the store
// before it.
typedef struct {
    /** 0x0 */ u8 unk0;
} func_80195BF4_view;

typedef struct {
    /** 0x000 */ D_801B4960_Struct unk0;
    /** 0x100 */ D_801B4964_Struct unk100;
    /** 0x150 */ u8 pad150[0x30];
} func_80190184_scratch;

/**
 * func_80191440, func_80192F20, func_801988B4, func_80198AE8 and func_80198C58 lay the end of
 * D_801B4960_Struct out differently: their matrix at 0xE0 overlaps both unkD0 and unkF0, and at 0xC0 the matrix
 * of the first and the scale vector of the last two overlap unkD0, so no field of the shared struct can hold them.
 */
typedef struct {
    /** 0x00 */ u8 pad0[0xC0];
    /** 0xC0 */ D_801B4960_Struct_Unk20 unkC0[2];
} func_80198C58_view;

/**
 * func_801922E8 keeps four vectors in a row from 0xD0. The first two cover the memory where D_801B4960_Struct has the
 * matrix unkD0, and the last two that of unkF0.
 */
typedef struct {
    /** 0x00 */ u8 pad0[0xD0];
    /** 0xD0 */ VECTOR unkD0[4];
} func_801922E8_view;

/**
 * func_8019247C keeps three vectors in a row from 0xD0, the last one in unkF0. The first two cover the memory
 * where D_801B4960_Struct has the matrix unkD0.
 */
typedef struct {
    /** 0x00 */ u8 pad0[0xD0];
    /** 0xD0 */ VECTOR unkD0[3];
} func_8019247C_view;

// The match needs func_80195780 to read D_801B4960 as a struct member; gcc moves a plain read above the stores
// before it.
typedef struct {
    /** 0x00 */ D_801B4960_Struct *unk0;
} func_80195780_view;

typedef union {
    struct {
        /** 0x00 */ u8 pad0[0xD4];
        /** 0xD4 */ VECTOR unkD4;
    } vector;
    struct {
        /** 0x00 */ u8 pad0[0xE0];
        /** 0xE0 */ D_801B4B0C_Struct unkE0;
    } matrix;
} func_80192E54_view;

// func_80193540 copies six words in a row from 0xB0, where D_801B497C_Struct has both unkB0 and unkB8.
typedef struct {
    /** 0x00 */ u8 pad0[0xB0];
    /** 0xB0 */ s32 unkB0[FUNC_80193540_COUNT];
} func_80193540_entry;

// func_80193540 keeps six words in a row from 0x30, where D_801B4960_Struct has the end of unk20, unk40 and unk44.
typedef struct {
    /** 0x00 */ u8 pad0[0x30];
    /** 0x30 */ s32 unk30[FUNC_80193540_COUNT];
} func_80193540_scratch;

// The match needs one local for both the graphics buffer and the matrix copied from; with two, the registers differ.
typedef union {
    BattleGfx *gfx;
    MATRIX *matrix;
} func_80190BAC_src;

typedef struct {
    /** 0x0 */ u16 unk0[3];
    /** 0x6 */ u16 unk6;
    /** 0x8 */ u16 unk8;
    /** 0xA */ u16 unkA;
    /** 0xC */ u16 unkC;
    /** 0xE */ u16 unkE;
} func_80194074_triangle;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
} func_80194074_quad;

// The match needs one local for both the compared value and the address of D_801B4B0C; with two, the last
// address is loaded into another register.
typedef union {
    s32 word;
    D_801B4B0C_Struct *matrix;
} func_80191324_value;

// The match needs one local for both the list searched and the entry returned; with two, the list's address is
// loaded into another register.
typedef union {
    u8 *list;
    D_801B4B0C_Struct *matrix;
} func_801913B4_value;

// The match needs one local for both the word copied to and the matrix built there afterwards.
typedef union {
    s32 *words;
    MATRIX *mtx;
} func_80191440_matrix;

// The match needs one local for the words cleared at the start and the file read after them.
typedef union {
    s32 *words;
    D_801B43FC_Struct *file;
} func_80190234_word;

// The match needs one local for both the file read and the matrix copied to; with two, the registers differ.
typedef union {
    D_801B43FC_Struct *file;
    D_801B54CC_Struct *matrix;
} func_80190234_data;

// The match needs one local for both the index passed in and the pointer returned.
typedef union {
    s32 word;
    u8 *ptr;
} func_80190B44_result;

typedef union {
    D_801B497C_Struct *ptr;
    s32 word;
} func_8019FBF0_saved;

// The match needs one local for both the list index and the saved D_801B497C; with two, gcc merges the saved
// pointer with the local it is copied from.
typedef union {
    D_801B497C_Struct *ptr;
    s32 word;
} func_8019E098_saved;

// The match needs one local for both the copy's destination and the old value of the counter; with two, the
// copy's pointers swap registers.
typedef union {
    s32 *words;
    s32 word;
} func_8019E098_dst;

// The match needs one local for both the picked entry and the first byte of each of its parts.
typedef union {
    EffectAnim *anim;
    s32 word;
} func_801A106C_result;

// The match needs one local for the saved D_801B4980, the script's byte offset and the fill value; with separate
// ones, the registers differ.
typedef union {
    s16 *ptr;
    s32 word;
} func_801A0E64_value;

// The match needs one local for both the table entry and the script pointer.
typedef union {
    D_801A1FB8_Struct *entry;
    s16 *ptr;
} func_8019C504_src;

// The match needs one local for the unk50 entry, the script pointer and the compared value; with separate ones,
// the registers differ.
typedef union {
    D_801B497C_Struct_Unk50 *entry;
    s16 *ptr;
    s32 word;
} func_8019BC60_limit;

typedef struct {
    /** 0x00 */ D_801B4B0C_Struct unk0;
    /** 0x20 */ VECTOR unk20;
} func_801A0270_view_Unk60;

// func_801A0270 builds a matrix at 0x60 and a scale vector at 0x80, where D_801B4960_Struct has unk64 and unk6C.
typedef struct {
    /** 0x00 */ u8 pad0[0x60];
    /** 0x60 */ func_801A0270_view_Unk60 unk60;
} func_801A0270_view;

// The match needs one local for the block read from unkB8, the matrix built in D_801B4960 and the matrix passed on.
typedef union {
    D_801B497C_Struct_UnkBC_Struct *block;
    func_801A0270_view_Unk60 *view;
    MATRIX *mtx;
} func_801A0270_parent;

// The match needs one local for the file, the counter and the vectors written; separate ones change the registers.
typedef union {
    D_801B43FC_Struct *file;
    s32 word;
    SVECTOR *vector;
} func_8019B33C_value;

// The match needs one local for both the entry and the script pointer.
typedef union {
    D_801B497C_Struct *entry;
    s16 *args;
} func_8019B33C_source;

#define FUNC_80194628_VALUE_E1000000 0xE1000000
#define FUNC_80194628_VALUE_38000000 0x38000000
#define FUNC_80194628_UNKCC_FLAG_2000000 0x2000000
#define FUNC_80194628_UNK10_FLAG_1 0x1
#define FUNC_80194628_SIDES 8
#define FUNC_80194628_POINTS 9
typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
} func_80194628_unkB8;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u8 pad12[0xE];
    /** 0x20 */ SVECTOR unk20[0][FUNC_80194628_POINTS];
} func_80194628_unkBC;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s32 unk1C;
    /** 0x20 */ s32 unk20;
    /** 0x24 */ s32 unk24;
    /** 0x28 */ s32 unk28;
} func_80194628_prim;

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ union {
        s32 word;
        u16 half;
    } unk4;
} func_80194628_vertex;

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ s32 unk4;
} func_80194628_colour;

typedef struct {
    /** 0x00 */ u8 pad0[0x60];
    /** 0x60 */ s32 unk60;
    /** 0x64 */ s32 unk64;
    /** 0x68 */ SVECTOR *unk68;
    /** 0x6C */ SVECTOR *unk6C;
    /** 0x70 */ func_80194628_vertex *unk70;
    /** 0x74 */ func_80194628_vertex *unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ s32 unk7C;
    /** 0x80 */ s32 unk80;
    /** 0x84 */ func_80194628_colour *unk84;
    /** 0x88 */ s32 unk88;
    /** 0x8C */ u8 pad8C[0x4];
    /** 0x90 */ s32 unk90;
    /** 0x94 */ s32 unk94;
    /** 0x98 */ D_801B497C_Struct *unk98;
    /** 0x9C */ D_801B497C_Struct *unk9C;
    /** 0xA0 */ MATRIX unkA0;
    /** 0xC0 */ u8 padC0[0x10];
    /** 0xD0 */ SVECTOR unkD0;
    /** 0xD8 */ u8 padD8[0x8];
    /** 0xE0 */ SVECTOR unkE0;
    /** 0xE8 */ u8 padE8[0x8];
    /** 0xF0 */ s32 unkF0;
    /** 0xF4 */ s32 unkF4;
    /** 0xF8 */ s32 unkF8;
    /** 0xFC */ s32 unkFC;
} func_80194628_view;

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ union {
        s32 word;
        struct {
            /** 0x0 */ u16 unk0;
            /** 0x2 */ u16 unk2;
        } half;
    } unk4;
} func_80197424_vertex;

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
} func_80197424_mesh;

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
    /** 0x68 */ func_80197424_mesh *unk68;
    /** 0x6C */ void *unk6C;
    /** 0x70 */ s32 unk70;
    /** 0x74 */ SVECTOR *unk74;
    /** 0x78 */ SVECTOR *unk78;
    /** 0x7C */ func_80197424_vertex *unk7C;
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
} func_80197424_view;

typedef struct {
    /** 0x00 */ u32 unk0[3];
    /** 0x0C */ u16 unkC[3];
    /** 0x12 */ u8 pad12[2];
} func_80197D18_record;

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
} func_80197D18_prim;

#define FUNC_80197424_CLIP_MASK 0x46
#define FUNC_80197424_UNK90_FLAG_10 0x10

typedef struct {
    /** 0x00 */ u32 unk0[3];
    /** 0x0C */ u16 unkC[3];
    /** 0x12 */ u16 unk12[3];
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
} func_80197EE4_record;

typedef struct {
    /** 0x00 */ u32 unk0[4];
    /** 0x10 */ u16 unk10[4];
} func_80198110_record;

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
} func_80198110_prim;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4[4];
    /** 0x0C */ u16 unkC[4];
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
} func_801982F0_record;

typedef struct {
    /** 0x00 */ u32 unk0[4];
    /** 0x10 */ u16 unk10[4];
    /** 0x18 */ u16 unk18[4];
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
} func_801984D4_record;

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
} func_80198EEC_record;

typedef struct {
    /** 0x00 */ u8 pad0[0xE0];
    /** 0xE0 */ union {
        SVECTOR corners[4];
        s32 depths[2];
    } unkE0;
} func_80198EEC_view;

static void func_8019008C(EffectAnimSet *arg0);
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
static void func_80191938(u16 *arg0, s32 arg1, s32 arg2);
void func_8019593C(u32 arg0, u32 arg1, CVECTOR *arg2);
void func_801917B8(s32 arg0);
static void func_801919C4(u16 *arg0, s32 arg1);
static void func_801919E4(s32 arg0);
static void func_80191AA8(s32 arg0);
void func_80191BC4(s32 arg0);
static void func_80191C64(s32 arg0, s32 arg1, s32 arg2);
static void func_801915C0(MATRIX *arg0, MATRIX *arg1);
static void *func_80191604(s32 arg0);
static void func_80191638(void);
static void func_80191B14(s32 arg0);
static s32 func_80191B8C(s32 arg0);
static void func_801920C4(void);
static s32 func_80192194(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
RECT *func_801918C4(void);
static s32 func_801918F0(RECT *arg0, u16 *arg1);
void func_80190FB4(s32 arg0);
static void func_80191030(s32 arg0);
void func_8019114C(s32 arg0);
D_801B497C_Struct *func_801911DC(s32 arg0);
static D_801B4B0C_Struct *func_80191324(void);
static D_801B4B0C_Struct *func_801913B4(s32 arg0);
MATRIX *func_80191440(SVECTOR *arg0, s32 arg1);
s32 func_80191674(s32 arg0);
s32 func_801916CC(s32 arg0);
static s32 *func_801916FC(s32 arg0);
D_801B497C_Struct_UnkD0 *func_80191768(s32 arg0);
MATRIX *func_801921F8(struct EffectAttachment *arg0, s32 arg1, s32 arg2, MATRIX *arg3);
s32 func_8019247C(VECTOR *arg0, MATRIX *arg1);
static s32 func_801926E8(SVECTOR *arg0, SVECTOR *arg1, MATRIX *arg2);
static void func_8019299C(void);
static void func_80192A48(void);
static void func_80192CE8(void);
void func_80192F20(SVECTOR *arg0, SVECTOR *arg1, s32 arg2, s32 arg3);
static void func_8019321C(void);
void func_8019A62C(void);
void func_801954B8(s32 arg0, u32 *arg1);
void func_8019551C(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2);
static s32 func_8019565C(s32 arg0, s32 arg1, s32 arg2);
s32 func_801956EC(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2);
void func_80195780(s32 arg0, s32 arg1, SVECTOR *arg2, s32 arg3);
D_801B497C_Struct_UnkBC_Struct *func_80193B78(s32 arg0);
D_801B497C_Struct_UnkBC_Struct *func_80193C50(BattleEffectSlot *arg0);
s32 func_80193CE0(D_801B497C_Struct_UnkBC_Struct *arg0);
void func_80193DC4(D_801B497C_Struct_UnkBC_Struct *arg0);
void func_80193E10(D_801B497C_Struct_UnkBC_Struct *arg0);
void func_80197424(s16 *arg0);
void func_801988B4(u32 arg0);
void func_80198EEC(void);
static void func_8019B854(s32 arg0);
static s32 func_8019F5A4(void);
static s32 func_8019F630(s32 arg0);
void func_8019B104(s32 arg0, s32 arg1);
static void func_8019DE40(void);
void func_8019E098(void);
static void func_8019E3E8(void);
void func_8019E5A4(void);
void func_801A05F0(void);
void func_801A083C(void);
void func_801A0C0C(void);
static void func_801A106C(void);
static void func_801A104C(void);
static void func_801A1178(void);
static void func_801A139C(void);
static void func_801A0E38(void);
static void func_801A172C(void);
void RotTransSV(SVECTOR *v0, SVECTOR *v1, s32 *flag); // psxsdk/libgte.h has no prototype for it
void func_801A191C(void);
void func_800B8FE4(s32 arg0); // bc_object10.h declares battle's own func_801A0000, which clashes with this file's
void func_800B9048(s32 a0); // bc_object10.h clashes here in the same way
void func_800B7D20(s32 arg0); // bc_object10.h clashes here in the same way

func_800B2A84_List *func_80190000(EffectAnimSet *arg0) {
    D_801B43FC_Struct *data; // the match needs one local for both addresses

    func_80026CF0();
    data = &D_801A24F8;
    D_801B43FC[0] = data;
    data = &D_801B60CC;
    D_801B43FC[1] = data;
    func_8019008C(arg0);
    func_801A191C();
    func_801A0E38();
    func_800B2A00(&D_801B43EC, &D_801B43DC, sizeof(D_801B43DC), 1);
    func_800B2A84(&D_801B43EC, func_80190BAC);
    return &D_801B43EC;
}

static void func_8019008C(EffectAnimSet *arg0) {
    func_80190184();
    D_801B4968->unkC0 = arg0;
    D_801B4968->unkBC = 0;
    func_801900DC();
    func_80190234();
    func_80190214();
}

static void func_801900DC(void) {
    D_801B4968->unk0 = 0x5C00;
}

static void func_801900F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

static void func_80190120(void) {
    if (D_801B4968->unk0 & D_801B4968_STRUCT_UNK0_FLAG_8000) {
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
    D_801B4964_Struct *entry;

    D_801B4960 = scratch->unk100.unk0.unk0 = &scratch->unk0;
    entry = &scratch->unk100;
    D_801B4964 = entry->unk0.unk4 = entry;
    D_801B4968 = entry->unk0.unk8 = D_801A1C18.unk8;
    D_801B496C = entry->unk0.unkC = D_801A1C18.unkC;
    D_801B4970 = entry->unk0.unk10 = D_801A1C18.unk10;
    D_801B4974 = entry->unk0.unk14 = D_801A1C18.unk14;
    D_801B4978 = entry->unk0.unk18 = D_801A1C18.unk18;
}

static void func_80190214(void) {
    func_800B36B8(0x180);
}

static void func_80190234(void) {
    func_80190234_word word;
    func_80190234_data data;
    D_801B54CC_Struct *matrix;
    EffectAnim *anim;
    s16 *half;
    s32 i;

    func_80190F3C();
    word.words = D_801B4A8C.words;
    for (i = 0; i < D_801B4A8C_WORDS_COUNT; i++) {
        *word.words++ = 0;
    }
    // The match needs unk30 cleared through locals; direct stores don't match.
    word.words = D_801B4968->unk30.words;
    *word.words = 0;
    half = &D_801B4968->unk30.sv.vz;
    *half = 0;
    D_801B4968->unk2 = 512;
    D_801B4968->unk84 = PSX_RAM(u8, 0x803F4000);
    D_801B4968->unk8C = 0x4000;
    D_801B4964->unk40.half = 0;
    D_801B4970->unk1C = 0x3814;
    data.file = D_801B43FC[0];
    // The match needs the pointer added first in these three; GET_OFFSET swaps the operands.
    D_801B4968->unk94 = (s16 *)((u8 *)data.file + data.file->unk4);
    D_801B4968->unkC4 = (s32 *)((u8 *)data.file + data.file->unk10);
    D_801B4968->unkC8 = (s32 *)((u8 *)data.file + data.file->unk18);
    word.file = &D_801A197C;
    // The match needs the first offset read through words; as unk0 the registers change.
    D_801B4968->unk98 = GET_OFFSET(D_801B4968_Struct_Unk9C, word.file, word.words[0]);
    D_801B4968->unk9C = GET_OFFSET(D_801B4968_Struct_Unk9C, word.file, word.file->unk4);
    D_801B4968->unkA4 = GET_OFFSET(s8, word.file, word.file->unk8);
    D_801B4968->unkA8 = GET_OFFSET(u8, word.file, word.file->unkC);
    D_801B4968->unkAC = GET_OFFSET(u8, word.file, word.file->unk10);
    D_801B4968->unkB0 = GET_OFFSET(u8, word.file, word.file->unk18);
    D_801B4ABC.vx = 256;
    D_801B4ABC.vy = 768;
    D_801B4ABC.vz = 0;
    D_801B4AAC.vy = 512;
    D_801B4AAC.vz = 0x4000;
    matrix = D_801B54CC;
    D_801B4960->unkF0.fields.unk0.word = 0;
    D_801B4960->unkF0.fields.unk4 = 0;
    RotMatrix(&D_801B4960->unkF0.sv, &matrix->mtx);
    data.matrix = matrix + 1;
    matrix->mtx.t[0] = matrix->mtx.t[1] = matrix->mtx.t[2] = 0;
    for (i = 0; i < D_801B54CC_COUNT - 1; i++) {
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
    D_801B4968->unk74.ptr = D_801B4968->unk70 = PSX_RAM(u8, 0x80400000);
    if (D_801B4968->unk0 & D_801B4968_STRUCT_UNK0_FLAG_400) {
        D_801B4974->unk10 = PSX_RAM(u8, 0x80300000);
        D_801B4974->unk14 = 0x4000;
        D_801B4968->unk78 = PSX_RAM(u8, 0x80380000);
        D_801B4968->unk80 = 0x20000;
        D_801B4968->unk84 = PSX_RAM(u8, 0x80310000);
        D_801B4968->unk8C = 0x4000;
    }
    D_801B4978->unk0 = D_801B4978->unk6 = 0;
    D_801B4978->unk8.half[0] = 0;
    // The first four bytes of each list are filled as one word.
    *(s32 *)D_801B4A0C = -1;
    *(s32 *)D_801B498C = -1;
    anim = D_801B4968->unkC0->anims;
    D_801B4968->unkD0 = 0;
    D_801B4968->unkD1 = anim->unk011;
    D_801B5848 = 0;
    D_801B5849 = 0xFF;
}

static void func_80190500(void) {
    if (D_801B4968->unk0 & D_801B4968_STRUCT_UNK0_FLAG_8000) {
        SetGeomOffset(160, 112);
        SetGeomScreen(D_801B4968->unk2);
        SetGraphDebug(0);
        SetDefDrawEnv(&D_801B564C[0], 0, 0, 320, 224);
        SetDefDrawEnv(&D_801B564C[1], 320, 0, 320, 224);
        SetDefDispEnv(&D_801B570C[0], 320, 0, 320, 224);
        SetDefDispEnv(&D_801B570C[1], 0, 0, 320, 224);
        D_801B564C[0].isbg = D_801B564C[1].isbg = 1;
        D_801B570C[0].screen.y = D_801B570C[1].screen.y = 8;
        D_801B570C[0].screen.h = D_801B570C[1].screen.h = 224;
    }
}

s32 func_80190600(void) {
    return 0;
}

static void func_80190608(void) {
    s32 flags; // the match needs one local for both the tested bit and the word read after it

    flags = D_801B4968->unk4C & D_801B4968_STRUCT_UNK4C_FLAG_10;
    if (flags) {
        flags = D_801B4968->unk40;
        if (flags & D_801B4968_STRUCT_UNK40_FLAG_8000) {
            D_801B4ABC.vy += 32;
        }
        if (flags & D_801B4968_STRUCT_UNK40_FLAG_2000) {
            D_801B4ABC.vy -= 32;
        }
        if (flags & D_801B4968_STRUCT_UNK40_FLAG_1000) {
            D_801B4ABC.vx -= 32;
        }
        if (flags & D_801B4968_STRUCT_UNK40_FLAG_4000) {
            D_801B4ABC.vx += 32;
        }
        if (flags & D_801B4968_STRUCT_UNK40_FLAG_4) {
            D_801B4ABC.vz -= 32;
        }
        if (flags & D_801B4968_STRUCT_UNK40_FLAG_8) {
            D_801B4ABC.vz += 32;
        }
        if (flags & D_801B4968_STRUCT_UNK40_FLAG_1) {
            D_801B4AAC.vz -= 32;
        }
        if (flags & D_801B4968_STRUCT_UNK40_FLAG_2) {
            D_801B4AAC.vz += 32;
        }
    }
    flags = D_801B4968->unk4C & D_801B4968_STRUCT_UNK4C_FLAG_40;
    if (flags) {
        flags = D_801B4968->unk40;
        if (flags & D_801B4968_STRUCT_UNK40_FLAG_8000) {
            D_801B4AAC.vx -= 256;
        }
        if (flags & D_801B4968_STRUCT_UNK40_FLAG_2000) {
            D_801B4AAC.vx += 256;
        }
        if (flags & D_801B4968_STRUCT_UNK40_FLAG_1000) {
            D_801B4AAC.vy -= 256;
        }
        if (flags & D_801B4968_STRUCT_UNK40_FLAG_4000) {
            D_801B4AAC.vy += 256;
        }
        if (flags & D_801B4968_STRUCT_UNK40_FLAG_1) {
            D_801B4AAC.vz -= 256;
        }
        if (flags & D_801B4968_STRUCT_UNK40_FLAG_2) {
            D_801B4AAC.vz += 256;
        }
        if (flags & D_801B4968_STRUCT_UNK40_FLAG_4) {
            D_801B4AAC.vz -= 16;
        }
        if (flags & D_801B4968_STRUCT_UNK40_FLAG_8) {
            D_801B4AAC.vz += 16;
        }
    }
}

s32 func_80190850(void) {
    return D_801B4968->unk61 & D_801B4968_STRUCT_UNK61_FLAG_1;
}

void func_80190868(void) {
    // unkC4 starts with a table of byte offsets from its own start, so it is read as both types.
    u8 *sequence = (u8 *)D_801B4968->unkC4;
    s32 *entry = &D_801B4968->unkC4[D_801B4964->unk4A >> 9];

    // The match needs the offset added in its own statement, not inside the call.
    sequence += *entry;
    func_800C4764(sequence, D_801B4980[1], 0x80);
    D_801B4980 += 2;
}

void func_801908D8(void) {
    if (D_801B5848 == 0) {
        u8 *bank = func_80190B44((D_801B4964->unk4A >> 9) & 0xF);
        u8 *done = &D_801B4968->unkA3;

        if (D_801B4964->unk4A & D_801B4964_STRUCT_UNK4A_FLAG_8000) {
            D_800F1B7C = 0;
        }
        func_800C49A8(bank, done);
        D_801B4980++;
    } else {
        D_801B4964->unk3E = D_801B497C->unkC8;
    }
}

void func_8019098C(void) {
    if (D_801B4968->unkA3 == 0) {
        D_801B4964->unk3E = D_801B497C->unkC8;
    } else {
        D_801B4980++;
    }
}

void func_801909DC(void) {
    func_800C4A00(0x80, 1, D_801B4964->unk4A >> 9);
    D_801B4980++;
}

void func_80190A20(void) {
    s32 value = D_801B4964->unk4A;

    // The match needs the local assigned twice; otherwise gcc makes the shift unsigned.
    value >>= 9;
    sndCmd21(0, value & 0xF);
    D_801B4980++;
}

void func_80190A64(void) {
}

void func_80190A6C(void) {
}

void func_80190A74(void) {
    s32 value = D_801B4980[1];

    if (D_801B4964->unk4A & D_801B4964_STRUCT_UNK4A_FLAG_8000) {
        sndCmdC1(0, value, 0);
    } else {
        func_8009B0F8(value);
    }
    D_801B4980 += 2;
}

void func_80190AD8(void) {
    if (D_801B4964->unk4A & D_801B4964_STRUCT_UNK4A_FLAG_8000) {
        sndDisableReverb(2);
        sndDisableReverb(3);
    } else {
        sndEnableReverb(2);
        sndEnableReverb(3);
    }
    D_801B4980++;
}

static u8 *func_80190B44(s32 arg0) {
    func_80190B44_result result;
    u8 *ptr; // The match needs one pointer for all three steps, which is why it is cast.
    s32 *table;
    s32 value; // The match needs this reused for the index and the table entry.

    result.word = arg0;
    ptr = &D_801B4968->unkB0[result.word];
    value = *ptr;
    if (value != D_801B4968_STRUCT_UNKB0_VALUE_FF) {
        ptr = (u8 *)D_801B43FC[value];
        table = (s32 *)(ptr + ((D_801B43FC_Struct *)ptr)->unk18);
        ptr = (u8 *)&table[result.word];
        value = *(s32 *)ptr;
        result.ptr = GET_OFFSET(u8, table, value);
    } else {
        result.ptr = D_801B4968->unkB8;
    }
    return result.ptr;
}

s32 func_80190BAC(func_800B2A84_Node *arg0) {
    D_801B4964_Struct *entry;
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
    D_801B4964->unk40.bytes[1] = ++D_801B4968->unk30.sv.vy & 1;
    rand();
    if (D_801B4968->unk0 & D_801B4968_STRUCT_UNK0_FLAG_400) {
        src.gfx = D_800FA5E8;
        D_801B4974->unk2C = &src.gfx->unk0000[3];
        D_801B4974->unk24 = 0;
    }
    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        D_801B4968->unk30.bytes[5] = -1;
    } else {
        D_801B4968->unk30.bytes[5] = 0;
    }
    D_801B4964->unk40.bytes[0] = D_801B4964->unk40.bytes[1];
    entry = D_801B4964;
    src.gfx = D_800FA5E8;
    entry->unk38 = src.gfx->ot;
    src.matrix = &D_800F02C8;
    dst = &D_801B4B0C[0].mtx;
    /**
     * The matrix is copied a word at a time, which its fields don't allow. The match also needs t written through
     * a cast; storing to it directly lets gcc load D_801B4968 before the last stores.
     */
    *(u32 *)&dst->m[0][0] = word0 = *(u32 *)&src.matrix->m[0][0];
    *(u32 *)&dst->m[0][2] = word1 = *(u32 *)&src.matrix->m[0][2];
    *(u32 *)&dst->m[1][1] = word2 = *(u32 *)&src.matrix->m[1][1];
    *(u32 *)&dst->m[2][0] = word3 = *(u32 *)&src.matrix->m[2][0];
    // The match needs the cast for an unsigned load; it clears unk12 of D_801B4B0C_Struct.
    *(u32 *)&dst->m[2][2] = word4 = (u16)src.matrix->m[2][2];
    *(u32 *)&dst->t[0] = word5 = src.matrix->t[0];
    *(u32 *)&dst->t[1] = word6 = src.matrix->t[1];
    *(u32 *)&dst->t[2] = word7 = src.matrix->t[2];
    dst = &D_801B4ACC.mtx;
    *(u32 *)&dst->m[0][0] = word0;
    *(u32 *)&dst->m[0][2] = word1;
    *(u32 *)&dst->m[1][1] = word2;
    *(u32 *)&dst->m[2][0] = word3;
    *(u32 *)&dst->m[2][2] = word4;
    *(u32 *)&dst->t[0] = word5;
    *(u32 *)&dst->t[1] = word6;
    *(u32 *)&dst->t[2] = word7;
    D_801B4968->unk7C = D_800FA5F0;
    D_801B4968->unkD8.ptr = D_801B4968->unkD4 + entry->unk40.bytes[1] * D_801B4968->unkDC;
    D_801B4968->unk88 = D_801B4968->unk84 + entry->unk40.bytes[0] * D_801B4968->unk8C;
    if (D_801B4968->unk0 & D_801B4968_STRUCT_UNK0_FLAG_8000) {
        ClearOTagR(entry->unk38, 4096);
        if (D_801B4968->unk0 & D_801B4968_STRUCT_UNK0_FLAG_8000) {
            func_80190608();
        }
    }
    D_801B4968->unkD2 = 0;
    if (D_801B4968->unk30.bytes[5] == 0) {
        func_801A1178();
        func_8019321C();
        func_801A172C();
    }
    D_801B4964->unk46 = D_801B4974->unk4 = 0;
    func_8019A62C();
    SetGeomScreen(D_800FA500);
    D_800FA5F0 = D_801B4968->unk7C | D_800FA5F0_FLAG_80000000;
    func_80190214();
    return !(D_801B4978->unk8.half[1] & D_801B4978_STRUCT_UNKA_FLAG_8000) * 2;
}

static void func_80190E50(void) {
    func_80190214();
}

static void func_80190E70(void) {
    s32 *ptr = D_801A1BEC;
    s32 i;

    // The match needs the pointer walks; indexing the array makes gcc load D_801B4960 before the second loop.
    for (i = 0; i < D_801A1BEC_COUNT; i++, ptr++) {
        if (*ptr == D_801B4960->unkF0.fields.unk0.word) {
            return;
        }
    }
    ptr = D_801A1BEC;
    for (i = 0; i < D_801A1BEC_COUNT; i++, ptr++) {
        if (*ptr == 0) {
            *ptr = D_801B4960->unkF0.fields.unk0.word;
            return;
        }
    }
}

void func_80190EF4(void) {
    s32 *ptr = D_801A1BEC;
    s32 i;

    // The match needs the pointer walk; indexing the array makes gcc load D_801B4960 only once.
    for (i = 0; i < D_801A1BEC_COUNT; i++, ptr++) {
        if (*ptr == D_801B4960->unkF0.fields.unk0.word) {
            *ptr = 0;
            break;
        }
    }
}

static void func_80190F3C(void) {
    s32 *ptr = D_801A1BEC;
    s32 i;

    for (i = 0; i < D_801A1BEC_COUNT; i++) {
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
        D_801B4960->unk10++;
    }
}

void func_80190FB4(s32 arg0) {
    D_801B497C_Struct *entry;
    s32 *word;
    s32 i;

    // The match needs the byte offset added first; indexing unk90 swaps the operands.
    entry = GET_OFFSET(D_801B497C_Struct, D_801B4968->unk90, arg0 * sizeof(D_801B497C_Struct));
    word = &entry->unk0[1];
    // The match needs the signed limit and the pointer walk; indexing word makes gcc clear it backwards.
    for (i = 0; i < (s32)(sizeof(D_801B497C_Struct) / sizeof(s32)) - 1; i++) {
        *word++ = 0;
    }
    entry->unk18.word = 0x03000000;
    entry->unkCC = 0x808080;
    entry->unk8C.pad |= D_801B497C_STRUCT_UNK92_FLAG_20;
    entry->unkC8 = D_801B4978->unkC.half[0];
    entry->unkCA = D_801B4978->unkC.half[1];
    entry->unk94.pad = D_801B4970->unk1C;
}

static void func_80191030(s32 arg0) {
    s32 i;
    s32 j;
    s32 value; // The match needs this reused for the D_801B530C entry; with a separate local, the registers differ.
    s32 current; // The match needs this reused for unk12; with a separate local, the registers differ.
    u8 next;
    u8 *list;
    s16 *entry;

    i = 0;
    value = arg0 & 0x7F;
    list = D_801B498C;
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
    if (next != D_801B498C_VALUE_FF) {
        list[i] = next;
        i = j;
        goto shift;
    }
    list[i] = D_801B498C_VALUE_FF;
    /**
     * The match needs i to count bytes; with an element index, gcc walks a pointer or shifts the index on each pass.
     * A separate local for the byte count changes the registers.
     * It also needs goto; in a for loop, gcc moves the code that clears the entry in front of the loop.
     */
    list = (u8 *)D_801B530C;
    i = 0;
    current = D_801B4968->unk90[arg0 & 0x7F].unk12;
find:
    entry = (s16 *)&list[i];
    value = *entry;
    if (current == value) {
        *entry = 0;
        return;
    }
    i += sizeof(D_801B530C[0]);
    if (i < (s32)sizeof(D_801B530C)) {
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
    list = D_801B4A0C;

search:
    val = list[i];
    if (val == D_801B4A0C_VALUE_FF) {
        return;
    }
    if ((val & ~D_801B4A0C_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801B4A0C_VALUE_FF) {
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
    list = D_801B4A0C;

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

    D_801B497C->unk1C = arg0;
    newVal = D_801B4964->unk42;
    i = 0;
    list = D_801B4A0C;
    // A while (1) loop lets gcc load 0xFF once before the loop, which the original doesn't do.
loop:
    val = list[i];
    if (val == D_801B4A0C_VALUE_FF) {
        list[i] = newVal;
        return;
    }
    if ((val & ~D_801B4A0C_FLAG_80) == newVal) {
        return;
    }
    i++;
    goto loop;
}

D_801B497C_Struct *func_801911DC(s32 arg0) {
    D_801B497C_Struct *entry;
    s8 *list;
    s32 i;
    s32 value;
    s32 index;
    s32 parent;

    value = arg0 & 0xFFFF;
    if (value >= FUNC_801911DC_VALUE_FFF0) {
        value = ~value & FUNC_801911DC_MASK_3;
        if (value == 0) {
            value = D_801B497C->unk14;
        } else if (value == 1) {
            value = D_801B497C->unk16;
        } else {
            // The match needs the list read as signed bytes, here and below.
            list = (s8 *)D_801B498C;
            i = 0;
            parent = D_801B497C->unk16;
            // Both loops use goto because gcc loads -1 only once, before the loop, in a while (1) loop.
        search:
            index = list[i];
            if (index == -1) {
                goto missing;
            }
            // The match needs the byte offset added first; indexing unk90 swaps the operands.
            entry = GET_OFFSET(D_801B497C_Struct, D_801B4968->unk90, (index & 0x7F) * sizeof(D_801B497C_Struct));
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
        value += D_801B497C->unk18.bytes[3];
    }
    list = (s8 *)D_801B498C;
    i = 0;
find:
    index = list[i];
    if (index == -1) {
        goto missing;
    }
    entry = GET_OFFSET(D_801B497C_Struct, D_801B4968->unk90, (index & 0x7F) * sizeof(D_801B497C_Struct));
    i++;
    if (entry->unk12 == value) {
        goto done;
    }
    goto find;
missing:
    entry = D_801B4968->unk90;
done:
    return entry;
}

static D_801B4B0C_Struct *func_80191324(void) {
    s32 offset;
    func_80191324_value value;
    u8 *list;

    /**
     * The match needs offset to count bytes, set before the other two locals; with an index, the code differs.
     * It also needs the pointer added first; GET_OFFSET swaps the operands.
     */
    offset = sizeof(D_801B530C[0]);
    value.word = D_801B497C->unk12;
    list = (u8 *)D_801B530C;
    for (; offset < (s32)sizeof(D_801B530C); offset += sizeof(D_801B530C[0])) {
        if (*(u16 *)&list[offset] == value.word) {
            goto found;
        }
    }
    offset = sizeof(D_801B530C[0]);
    while (1) {
        if (*(u16 *)&list[offset] == 0) {
            break;
        }
        offset += sizeof(D_801B530C[0]);
        if (offset >= (s32)sizeof(D_801B530C)) {
            offset = sizeof(D_801B530C) - sizeof(D_801B530C[0]);
            break;
        }
    }
    *(u16 *)&list[offset] = D_801B497C->unk12;
found:
    offset *= sizeof(D_801B4B0C_Struct) / sizeof(D_801B530C[0]);
    value.matrix = D_801B4B0C;
    return GET_OFFSET(D_801B4B0C_Struct, value.matrix, offset);
}

static D_801B4B0C_Struct *func_801913B4(s32 arg0) {
    func_801913B4_value value;
    s32 offset;
    s32 unk12;

    unk12 = func_801911DC(arg0)->unk12;
    /**
     * The match needs offset to count bytes and to be set before the list; with an index, the code differs.
     * It also needs the pointer added first; GET_OFFSET swaps the operands.
     */
    for (offset = 0, value.list = (u8 *)D_801B530C; offset < (s32)sizeof(D_801B530C);
         offset += sizeof(D_801B530C[0])) {
        if (*(u16 *)&value.list[offset] == unk12) {
            goto found;
        }
    }
    offset = 0;
found:
    offset *= sizeof(D_801B4B0C_Struct) / sizeof(D_801B530C[0]);
    // The match needs the address in value first; passing D_801B4B0C to GET_OFFSET changes the registers.
    value.matrix = D_801B4B0C;
    value.matrix = GET_OFFSET(D_801B4B0C_Struct, value.matrix, offset);
    if (value.matrix->parts.unk12 != 0) {
        SetGeomScreen(value.matrix->parts.unk12);
    } else {
        SetGeomScreen(D_800FA500);
    }
    return value.matrix;
}

MATRIX *func_80191440(SVECTOR *arg0, s32 arg1) {
    func_80198C58_view *view;
    func_80191440_matrix x;
    MATRIX *y;
    MATRIX *z;
    D_801B4960_Struct_Unk20 *last;
    s32 *src;
    s32 i;

    if (arg1 != 0) {
        src = D_801B54CC[0].words;
        x.words = D_801B4960->unkA0.words;
        last = &((func_80198C58_view *)D_801B4960)->unkC0[1];
        // The match needs src and x walked, and both matrices of unkC0 reached from the second one.
        for (i = 0; i < FUNC_80191440_COUNT; i++, x.words++) {
            last[0].wordArray[i] = last[-1].wordArray[i] = *x.words = *src++;
        }
        view = (func_80198C58_view *)D_801B4960;
        x.mtx = &D_801B4960->unkA0.mtx;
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
            RotMatrixYXZ(arg0, &((func_80198C58_view *)D_801B4960)->unkC0[1].mtx);
            break;
        default:
            // The callers pass 0, 1, the top four bits of D_801B4964->unk4A (0 to 15) or a halfword from the
            // script at D_801B4980, so nothing in the code rules this path out.
            return; // the match needs the bare return: the original sets no return value here
        }
    } else {
        RotMatrix(arg0, &((func_80198C58_view *)D_801B4960)->unkC0[1].mtx);
    }
    return &((func_80198C58_view *)D_801B4960)->unkC0[1].mtx;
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

    ret = D_801B4968->unk74.ptr;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801B4968->unk74.ptr = ret + arg0;
    return ret;
}

static void func_80191638(void) {
    s32 value;

    value = D_801B4968->unk74.word - D_801B4960->unkF0.fields.unk0.word;
    if (value & 3) {
        value += 4;
        value &= ~3;
    }
    D_801B4968->unk74.word = value;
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
INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80191674);
#endif

#ifdef NON_MATCHING
s32 func_801916CC(s32 arg0) {
    return (u32)(rand() * arg0) >> 15;
}
#else
INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801916CC);
#endif

static s32 *func_801916FC(s32 arg0) {
    u8 *ptr; // The match needs one pointer for all three steps, which is why it is cast.
    s32 *table;

    ptr = &D_801B4968->unkAC[arg0];
    ptr = (u8 *)D_801B43FC[*ptr];
    table = (s32 *)(ptr + ((D_801B43FC_Struct *)ptr)->unkC);
    ptr = (u8 *)&table[arg0 + 1];
    return GET_OFFSET(s32, table, *(s32 *)ptr);
}

void func_80191748(void) {
}

void func_80191750(void) {
}

void func_80191758(void) {
}

void func_80191760(void) {
}

D_801B497C_Struct_UnkD0 *func_80191768(s32 arg0) {
    u8 *ptr; // The match needs one pointer for all three steps, which is why it is cast.
    s32 *table;

    ptr = &D_801B4968->unkAC[arg0];
    ptr = (u8 *)D_801B43FC[*ptr];
    table = (s32 *)(ptr + ((D_801B43FC_Struct *)ptr)->unkC);
    D_801B4960->unkF0.fields.unkC.wordPtr = table;
    ptr = (u8 *)&table[arg0 + 1];
    return GET_OFFSET(D_801B497C_Struct_UnkD0, table, *(s32 *)ptr);
}

#ifdef NON_MATCHING
void func_801917B8(s32 arg0) {
    D_801B497C_Struct_UnkD0 *records;
    s32 *table;
    s32 offset;

    D_801B497C->unkCC = (D_801B497C->unkCC & FUNC_801917B8_MASK_2FFFFFF) | FUNC_801917B8_VALUE_2C000000;
    if (!(arg0 & FUNC_801917B8_FLAG_8000)) {
        records = func_80191768(arg0);
        offset = records->unk0;
        D_801B497C->unkCA &= ~D_801B497C_STRUCT_UNKCA_FLAG_8000;
    } else {
        records = func_80191768((arg0 & FUNC_801917B8_MASK_7F00) >> 8);
        offset = records[arg0 & FUNC_801917B8_MASK_FF].unk0;
        D_801B497C->unkCA |= D_801B497C_STRUCT_UNKCA_FLAG_8000;
    }
    table = D_801B4960->unkF0.fields.unkC.wordPtr;
    D_801B497C->unkD0 = records;
    D_801B497C->unkD4 = records;
    D_801B497C->unkE4 = table;
    D_801B497C->unkDC = D_801B497C->unkCA;
    D_801B497C->unkD8 = GET_OFFSET(s32, table, offset);
    func_80191188(5);
}
#else
INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801917B8);
#endif

RECT *func_801918C4(void) {
    D_801B4970_Struct *p = D_801B4970;
    RECT *rect = D_801B55CC;

    rect += p->unk40.parts.unk3++ & 0xF;
    return rect;
}

static s32 func_801918F0(RECT *arg0, u16 *arg1) {
    if (D_801B4968->unkD2 < FUNC_801918F0_COUNT) {
        D_801B4968->unkD2++;
        func_800BB024(arg0, arg1);
        return 0;
    }
    return 1;
}

static void func_80191938(u16 *arg0, s32 arg1, s32 arg2) {
    D_801B4970_Struct *p = D_801B4970;
    RECT *rect = D_801B55CC;
    s32 value;
    s32 x;
    s32 y;
    s32 part; // The match needs one variable for both parts of arg1.

    rect += p->unk40.parts.unk3++ & 0xF;
    value = D_801B4970->unk1C; // The match needs D_801B4970 loaded again here instead of using p.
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

static void func_801919C4(u16 *arg0, s32 arg1) {
    func_80191938(arg0, arg1, 0x100);
}

static void func_801919E4(s32 arg0) {
    D_801B4968_Struct_Unk9C *entry;
    s32 *ptr; // The match needs the same variable for the D_801B43FC entry and the table entry.
    s32 *table;
    s32 value; // The match needs this reused for the table entry and the first part of unk4.
    s32 part; // The match needs this reused for the index and the second part of unk4.
    s16 y;

    part = D_801B4968->unkA4[arg0] & 0x7F;
    D_801B4960->unkF0.fields.unk8 = D_801B4968->unkA4[arg0] & D_801B4968_STRUCT_UNKA4_FLAG_80;
    ptr = (s32 *)D_801B43FC[part];
    // The match needs the pointer added first; GET_OFFSET swaps the operands.
    table = (s32 *)((u8 *)ptr + ((D_801B43FC_Struct *)ptr)->unk14);
    ptr = &table[arg0];
    value = *ptr;
    D_801B4960->unkF0.fields.unkC.halfPtr = GET_OFFSET(u16, table, (value & 0xFFFFFF));
    // The match needs the byte offset added first; indexing unk98 swaps the operands.
    entry = GET_OFFSET(D_801B4968_Struct_Unk9C, D_801B4968->unk98, arg0 * sizeof(D_801B4968_Struct_Unk9C));
    D_801B4960->unkF0.fields.unk0.structPtr = entry;
    value = (entry->unk0 & 0xFC0) >> 6;
    y = entry->unk2 & D_801B4968_STRUCT_UNK9C_UNK2_FLAG_100;
    y >>= 4;
    part = y;
    D_801B4960->unkF0.fields.unk4 =
        (D_801B497C->unk8C.pad & 0x60) | value | part | D_801B4960->unkF0.fields.unk8;
}

static void func_80191AA8(s32 arg0) {
    s32 *ptr; // The match needs the same variable for the D_801B43FC entry and the table entry.
    s32 *table;
    s32 value;

    value = D_801B4968->unkA8[arg0];
    ptr = (s32 *)D_801B43FC[value];
    // The match needs the pointer added first; GET_OFFSET swaps the operands.
    table = (s32 *)((u8 *)ptr + ((D_801B43FC_Struct *)ptr)->unk8);
    ptr = &table[arg0];
    value = *ptr;
    D_801B4960->unkF0.fields.unkC.halfPtr = GET_OFFSET(u16, table, value);
    // The match needs the byte offset added first; indexing unk9C swaps the operands.
    D_801B4960->unkF0.fields.unk0.structPtr =
        GET_OFFSET(D_801B4968_Struct_Unk9C, D_801B4968->unk9C, arg0 * sizeof(D_801B4968_Struct_Unk9C));
}

static void func_80191B14(s32 arg0) {
    D_801B4968_Struct_Unk9C *entry;
    s32 flag;
    s32 x;
    s16 y;

    flag = D_801B4968->unkA4[arg0] & D_801B4968_STRUCT_UNKA4_FLAG_80;
    // The match needs the byte offset added first; indexing unk98 swaps the operands.
    entry = GET_OFFSET(D_801B4968_Struct_Unk9C, D_801B4968->unk98, arg0 * sizeof(D_801B4968_Struct_Unk9C));
    x = (entry->unk0 & 0xFC0) >> 6;
    y = entry->unk2 & D_801B4968_STRUCT_UNK9C_UNK2_FLAG_100;
    y >>= 4;
    D_801B4960->unkF0.fields.unkC.word = (D_801B497C->unk8C.pad & 0x60) | flag | x | y;
    D_801B4960->unkF0.fields.unk8 = 0;
}

static s32 func_80191B8C(s32 arg0) {
    return ((D_801B4968->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801B4968->unk9C[arg0].unk2 & 0x1FF) << 6);
}

void func_80191BC4(s32 arg0) {
    D_801B4968_Struct_Unk9C *entry;
    s32 window;
    s32 value; // The match needs this reused for each part instead of one expression.

    func_801919E4(arg0);
    entry = D_801B4960->unkF0.fields.unk0.structPtr;
    window = entry->unk0 & 0x38;
    window <<= 7;
    value = entry->unk2 & 0xF8;
    value <<= 12;
    window |= value;
    value = entry->unk4;
    if (D_801B4960->unkF0.fields.unk8 & D_801B4960_STRUCT_UNKF8_FLAG_80) {
        value *= 2;
    }
    value = ((~value + 1) & 0xF8) >> 3;
    window |= value;
    value = ((~entry->unk6 + 1) & 0xF8) << 2;
    window |= value;
    D_801B4960->unkF0.fields.unk8 = window | 0xE2000000; // GP0(E2h), the GPU's texture window command
}

static void func_80191C64(s32 arg0, s32 arg1, s32 arg2) {
    s32 count;
    s16 *src;
    u16 *dst;
    s32 color;
    s32 red;
    s32 green;
    s32 blue;

    // The match needs both pointers loaded in each branch; loading them once after it drops the test.
    if (D_801B4960->unkF0.pointers.unk4 == 256) {
        count = 256;
        src = D_801B4960->unkF0.pointers.unk0;
        dst = D_801B4960->unkF0.pointers.unk8;
    } else {
        count = D_801B4960->unkF0.pointers.unk4;
        src = D_801B4960->unkF0.pointers.unk0;
        dst = D_801B4960->unkF0.pointers.unk8;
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
        color &= FUNC_80191C64_FLAG_8000;
        color |= arg0 | arg1 | arg2;
        *dst = color;
        src++;
        dst++;
    }
    if (D_801B4960->unkF0.pointers.unk4 == 256) {
        func_801919C4(D_801B4960->unkF0.pointers.unk8, D_801B4960->unkF0.pointers.unkC);
    } else {
        func_80191938(D_801B4960->unkF0.pointers.unk8, D_801B4960->unkF0.pointers.unkC,
                      D_801B4960->unkF0.pointers.unk4);
    }
}

void func_80191DC4(void) {
    u32 color = D_801B4960->unkF0.fields.unk0.word;
    s32 red = color & 0xFF;
    s32 green = (s32)(color & 0xFF00) >> 8; // the match needs the cast for a signed shift
    s32 blue = (color >> 16) & 0xFF;

    color &= 0xFF000000;
    red = red * D_801B4960->unkF0.fields.unk4 / 256;
    if (red > 0xFF) {
        red = 0xFF;
    } else if (red <= 0) {
        red = 0;
    }
    green = green * D_801B4960->unkF0.fields.unk4 / 256;
    if (green > 0xFF) {
        green = 0xFF;
    } else if (green <= 0) {
        green = 0;
    }
    blue = blue * D_801B4960->unkF0.fields.unk4 / 256;
    if (blue > 0xFF) {
        blue = 0xFF;
    } else if (blue <= 0) {
        blue = 0;
    }
    green <<= 8;
    blue <<= 16;
    D_801B4960->unkF0.fields.unkC.word = red | green | blue | color;
}

void func_80191EE4(void) {
    u32 color;
    s32 red;
    s32 green;
    s32 blue;

    if (D_801B4960->unkF0.fields.unk4 >= 256) {
        D_801B4960->unkF0.fields.unk4 = 256;
    }
    if (D_801B4960->unkF0.fields.unk4 < 0) {
        D_801B4960->unkF0.fields.unk4 = 0;
    }
    color = D_801B4960->unkF0.fields.unk0.word;
    red = color & 0xFF;
    green = (s32)(color & 0xFF00) >> 8; // the match needs the cast for a signed shift
    blue = (color >> 16) & 0xFF;
    color &= 0xFF000000;
    red = red * D_801B4960->unkF0.fields.unk4 / 256;
    if (red > 0xFF) {
        red = 0xFF;
    } else if (red <= 0) {
        red = 0;
    }
    green = green * D_801B4960->unkF0.fields.unk4 / 256;
    if (green > 0xFF) {
        green = 0xFF;
    } else if (green <= 0) {
        green = 0;
    }
    blue = blue * D_801B4960->unkF0.fields.unk4 / 256;
    if (blue > 0xFF) {
        blue = 0xFF;
    } else if (blue <= 0) {
        blue = 0;
    }
    green <<= 8;
    blue <<= 16;
    D_801B4960->unkF0.fields.unkC.word = red | green | blue | color;
}

#ifdef NON_MATCHING
static u32 func_80192040(u32 arg0, s32 arg1) {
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
INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80192040);
#endif

static void func_801920C4(void) {
    s32 red = D_801B4960->unkF0.fields.unk0.word;
    s32 green;
    s32 blue;

    if (red > 0xFF) {
        red = 0xFF;
    } else if (red < 0) {
        red = 0;
    }
    green = D_801B4960->unkF0.fields.unk4;
    if (green > 0xFF) {
        green = 0xFF;
    } else if (green < 0) {
        green = 0;
    }
    blue = D_801B4960->unkF0.fields.unk8;
    if (blue > 0xFF) {
        blue = 0xFF;
    } else if (blue < 0) {
        blue = 0;
    }
    D_801B4960->unkF0.fields.unk0.word = red;
    D_801B4960->unkF0.fields.unk4 = green;
    D_801B4960->unkF0.fields.unk8 = blue;
    D_801B4960->unkF0.fields.unkC.word = red | (green << 8) | (blue << 16);
}

void func_8019218C(void) {
}

static s32 func_80192194(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 dx = arg2 - arg0;
    s32 dy = arg3 - arg1;

    D_801B4960->unkF0.fields.unkC.word = SquareRoot0(dy * dy + dx * dx);
    return ratan2(dx, dy) & 0xFFF;
}

MATRIX *func_801921F8(struct EffectAttachment *arg0, s32 arg1, s32 arg2, MATRIX *arg3) {
    D_801B4960_Struct *scratch = D_801B4960;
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
    CompMatrix(arg3, &joint->mtx, &D_801B4960->unkD0.mtx);
    SetRotMatrix(&D_801B4960->unkD0.mtx);
    SetTransMatrix(&D_801B4960->unkD0.mtx);
    RotTrans(&D_801B4960->unkC0.sv, &D_801B4960->unkF0.vec, &D_801B4960->unkF0.vec.pad);
    return &D_801B4960->unkD0.mtx;
}

void func_801922E8(SVECTOR *arg0, SVECTOR *arg1, MATRIX *arg2) {
    VECTOR *axis; // the original never sets it, and nothing calls this function
    VECTOR *axes = ((func_801922E8_view *)D_801B4960)->unkD0;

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

s32 func_8019247C(VECTOR *arg0, MATRIX *arg1) {
    s32 ret;
    s32 x = arg0->vx;
    s32 y = arg0->vy;
    s32 z = arg0->vz;
    VECTOR *axes = ((func_8019247C_view *)D_801B4960)->unkD0;

    while (ABS(x) > FUNC_8019247C_MAX || ABS(y) > FUNC_8019247C_MAX || ABS(z) > FUNC_8019247C_MAX) {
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

s32 func_80192628(SVECTOR *arg0, SVECTOR *arg1, MATRIX *arg2) {
    s32 ret;

    D_801B4960->unkF0.vec.vx = arg1->vx - arg0->vx;
    D_801B4960->unkF0.vec.vy = arg1->vy - arg0->vy;
    D_801B4960->unkF0.vec.vz = arg1->vz - arg0->vz;
    ret = func_8019247C(&D_801B4960->unkF0.vec, arg2);
    D_801B4960->unkF0.vec.vx = -arg0->vx;
    D_801B4960->unkF0.vec.vy = -arg0->vy;
    D_801B4960->unkF0.vec.vz = -arg0->vz;
    // The translation words of the matrix are the first three words of a VECTOR.
    ApplyMatrixLV(arg2, &D_801B4960->unkF0.vec, (VECTOR *)arg2->t);
    return ret;
}

static s32 func_801926E8(SVECTOR *arg0, SVECTOR *arg1, MATRIX *arg2) {
    s32 angle;
    s32 ret;

    D_801B4960->unkF0.vec.vx = arg1->vx - arg0->vx;
    D_801B4960->unkF0.vec.vy = arg1->vy - arg0->vy;
    D_801B4960->unkF0.vec.vz = arg1->vz - arg0->vz;
    angle = (func_80192194(arg0->vx, arg0->vz, arg1->vx, arg1->vz) + 0x400) & 0xFFF;
    // Both negations below are written as a ones' complement plus one because a minus sign compiles to negu, not the
    // original's nor and addiu.
    if (angle < 0x800) {
        D_801B4960->unkF0.vec.vy = ~D_801B4960->unkF0.vec.vy + 1;
    }
    D_801B4960->unkF0.vec.vz = ~D_801B4960->unkF0.vec.vz + 1;
    ret = 0;
    angle = func_80192194(arg0->vy, arg0->vz, arg1->vy, arg1->vz);
    // The match needs two ifs; with && gcc merges the two comparisons into one.
    if (angle > 0x400) {
        if (angle < 0xC00) {
            ret = -1;
        }
    }
    func_8019247C(&D_801B4960->unkF0.vec, arg2);
    return ret;
}

void func_80192818(RECT *arg0, u16 *arg1) {
    RECT *rect = &D_801B584C[D_801B584A & (D_801B584C_COUNT - 1)];

    rect->x = arg0->x;
    rect->y = arg0->y;
    rect->w = arg0->w;
    rect->h = arg0->h;
    func_800BB024(rect, arg1);
    D_801B584A++;
}

void func_80192894(RECT *arg0, u16 *arg1) {
    RECT *rect = &D_801B584C[D_801B584A & (D_801B584C_COUNT - 1)];

    rect->x = arg0->x;
    rect->y = arg0->y;
    rect->w = arg0->w;
    rect->h = arg0->h;
    func_800BB0DC(rect, arg1);
    D_801B584A++;
}

void func_80192910(RECT *arg0, s16 arg1, s16 arg2) {
    RECT *rect = &D_801B584C[D_801B584A & (D_801B584C_COUNT - 1)];

    rect->x = arg0->x;
    rect->y = arg0->y;
    rect->w = arg0->w;
    rect->h = arg0->h;
    func_800BB140(rect, arg1, arg2);
    D_801B584A++;
}

void func_80192994(void) {
}

static void func_8019299C(void) {
    D_801B4B0C_Struct *entry = func_801913B4(D_801B497C->unk9C);

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801B497C->unk94);
    gte_rt();
    gte_mvlvtr();
}

static void func_80192A48(void) {
    D_801B4B0C_Struct *entry = func_801913B4(D_801B497C->unk9C);
    func_80192E54_view *view;
    D_801B4B0C_Struct *matrix;

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801B497C->unk94);
    gte_rt();
    gte_mvlvtr();
    view = (func_80192E54_view *)D_801B4960;
    view->vector.unkD4.vx = D_801B497C->unk8C.vx << 4;
    view->vector.unkD4.vy = D_801B497C->unk8C.vy << 4;
    view->vector.unkD4.vz = D_801B497C->unk8C.vz << 4;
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

void func_80192BB4(void) {
    D_801B4B0C_Struct *entry = func_801913B4(D_801B497C->unk9C);
    D_801B4960_Struct *unk5C;
    D_801B54CC_Struct *matrix;

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801B497C->unk94);
    gte_rt();
    gte_mvlvtr();
    unk5C = D_801B4960;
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

static void func_80192CE8(void) {
    D_801B4B0C_Struct *entry = func_801913B4(D_801B497C->unk9C);
    func_80192E54_view *view;
    D_801B4B0C_Struct *matrix;

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801B4A8C.sv[0]);
    gte_rt();
    gte_mvlvtr();
    view = (func_80192E54_view *)D_801B4960;
    view->vector.unkD4.vx = D_801B497C->unk8C.vx << 4;
    view->vector.unkD4.vy = D_801B497C->unk8C.vy << 4;
    view->vector.unkD4.vz = D_801B497C->unk8C.vz << 4;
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

void func_80192E54(SVECTOR *arg0, s32 arg1) {
    D_801B4B0C_Struct *entry = func_801913B4(D_801B497C->unk9C);
    func_80192E54_view *transView; // using view for the RotTrans call too swaps a register and breaks the match
    func_80192E54_view *view;
    D_801B4B0C_Struct *matrix;

    SetRotMatrix(&entry->mtx);
    SetTransMatrix(&entry->mtx);
    transView = (func_80192E54_view *)D_801B4960;
    RotTrans(arg0, (VECTOR *)transView->matrix.unkE0.mtx.t, &transView->vector.unkD4.vx);
    view = (func_80192E54_view *)D_801B4960;
    matrix = &view->matrix.unkE0;
    matrix->words[0] = entry->words[0];
    matrix->words[1] = entry->words[1];
    matrix->words[2] = entry->words[2];
    matrix->words[3] = entry->words[3];
    matrix->words[4] = entry->words[4];
    view->vector.unkD4.vx = view->vector.unkD4.vy = view->vector.unkD4.vz = arg1;
    ScaleMatrix(&matrix->mtx, &view->vector.unkD4);
}

void func_80192F20(SVECTOR *arg0, SVECTOR *arg1, s32 arg2, s32 arg3) {
    D_801B4B0C_Struct *entry;
    func_80198C58_view *transView; // using view for the RotTrans call too swaps a register and breaks the match
    func_80198C58_view *view;

    func_80191440(arg1, arg3);
    entry = func_801913B4(D_801B497C->unk9C);
    SetRotMatrix(&entry->mtx);
    SetTransMatrix(&entry->mtx);
    transView = (func_80198C58_view *)D_801B4960;
    // The translation words of the matrix are the first three words of a VECTOR.
    RotTrans(arg0, (VECTOR *)transView->unkC0[1].mtx.t, &transView->unkC0[0].vec.vx);
    MulMatrix2(&entry->mtx, &((func_80198C58_view *)D_801B4960)->unkC0[1].mtx);
    view = (func_80198C58_view *)D_801B4960;
    view->unkC0[0].vec.vx = view->unkC0[0].vec.vy = view->unkC0[0].vec.vz = arg2;
    ScaleMatrix(&view->unkC0[1].mtx, &view->unkC0[0].vec);
    SetRotMatrix(&((func_80198C58_view *)D_801B4960)->unkC0[1].mtx);
    SetTransMatrix(&((func_80198C58_view *)D_801B4960)->unkC0[1].mtx);
}

void func_80192FF4(s32 arg0) {
    D_801B497C_Struct *entry = func_801911DC(arg0);
    D_801B4B0C_Struct *matrix = func_801913B4(D_801B497C->unk9C);

    gte_SetRotMatrix(&matrix->mtx);
    gte_SetTransMatrix(&matrix->mtx);
    gte_ldv0(&entry->unk94);
    gte_rt();
    gte_mvlvtr();
}

void func_801930A0(void) {
    D_801B4B0C_Struct *entry;

    D_801B4984 = D_801B497C->unkD8;
    D_801B4960->unk6C = *D_801B4984++;
    D_801B4960->unk64.word = D_801B4968->unk7C;
    entry = func_801913B4(D_801B497C->unk9C);
    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801B497C->unk94);
    gte_rt();
    gte_mvlvtr();
}

void func_80193184(void) {
    D_801B4B0C_Struct *entry = func_801913B4(D_801B497C->unk9C);

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_func_801934CC();
    gte_rt();
    gte_mvlvtr();
}

// The match needs the goto here. With a loop, gcc loads the globals' addresses before it.
static void func_8019321C(void) {
    s32 value; // The match needs this reused for the list entry, the flags and the function index.
    s32 x;
    s32 y;
    s32 z;

    D_801B4964->unk44 = 0;
next_entry:
    value = D_801B498C[D_801B4964->unk44];
    if (value == D_801B498C_VALUE_FF) {
        return;
    }
    if (D_801B4964->unk45 == 0 || value & D_801B498C_FLAG_80) {
        D_801B4964->unk42 = value & ~D_801B498C_FLAG_80;
        // The match needs the byte offset added first; indexing swaps the operands.
        D_801B497C = GET_OFFSET(D_801B497C_Struct, D_801B4968->unk90,
                                D_801B4964->unk42 * sizeof(D_801B497C_Struct));
        value = D_801B497C->unk18.bytes[2];
        if (value & D_801B497C_STRUCT_UNK1A_FLAG_1) {
            D_801B497C->unk68.parts.unk0[0] += D_801B497C->unk68.parts.unk18[0] << 12;
            D_801B497C->unk68.parts.unk0[1] += D_801B497C->unk68.parts.unk18[1] << 12;
            D_801B497C->unk68.parts.unk0[2] += D_801B497C->unk68.parts.unk18[2] << 12;
        }
        if (value & D_801B497C_STRUCT_UNK1A_FLAG_8) {
            D_801B497C->unk68.parts.unk0[3] += D_801B497C->unk68.parts.unk18[3] << 12;
            D_801B497C->unk68.parts.unk0[4] += D_801B497C->unk68.parts.unk18[4] << 12;
            D_801B497C->unk68.parts.unk0[5] += D_801B497C->unk68.parts.unk18[5] << 12;
        }
        D_801B497C->unk50[0].word += D_801B497C->unk68.parts.unk0[0];
        D_801B497C->unk50[1].word += D_801B497C->unk68.parts.unk0[1];
        D_801B497C->unk50[2].word += D_801B497C->unk68.parts.unk0[2];
        D_801B497C->unk50[3].word += D_801B497C->unk68.parts.unk0[3];
        D_801B497C->unk50[4].word += D_801B497C->unk68.parts.unk0[4];
        D_801B497C->unk50[5].word += D_801B497C->unk68.parts.unk0[5];
        value = D_801B497C->unk18.bytes[0];
        // The match needs all three read before the first is stored.
        x = D_801B497C->unk50[0].half.unk2;
        y = D_801B497C->unk50[1].half.unk2;
        z = D_801B497C->unk50[2].half.unk2;
        D_801B497C->unk8C.vx = x;
        D_801B497C->unk8C.vy = y;
        D_801B497C->unk8C.vz = z;
        D_801A1C48[value]();
    }
    D_801B4964->unk44++;
    goto next_entry;
}

void func_80193410(void) {
    D_801B497C_Struct *temp = D_801B497C;
    s32 val52 = temp->unk50[0].half.unk2;
    s32 val56 = temp->unk50[1].half.unk2;
    s32 val5A = temp->unk50[2].half.unk2;

    temp->unk8C.vx = val52;
    temp->unk8C.vy = val56;
    temp->unk8C.vz = val5A;
}

void func_80193438(void) {
    D_801B497C_Struct *temp = D_801B497C;
    s32 val5E = temp->unk50[3].half.unk2;
    s32 val62 = temp->unk50[4].half.unk2;
    s32 val66 = temp->unk50[5].half.unk2;

    temp->unk94.vx = val5E;
    temp->unk94.vy = val62;
    temp->unk94.vz = val66;
}

void func_80193460(void) {
    D_801B497C_Struct *src = func_801911DC(*D_801B497C->unkA0);
    D_801B497C_Struct *dst = D_801B497C;

    dst->unk94.vx = src->unk94.vx;
    dst->unk94.vy = src->unk94.vy;
    dst->unk94.vz = src->unk94.vz;
}

void func_801934C4(void) {
    D_801B497C_Struct *src = func_801911DC(*D_801B497C->unkA0);
    D_801B497C_Struct *dst = D_801B497C;
    s32 val5E = dst->unk50[3].half.unk2;
    s32 val62 = dst->unk50[4].half.unk2;
    s32 val66 = dst->unk50[5].half.unk2;

    dst->unk94.vx = src->unk94.vx + val5E;
    dst->unk94.vy = src->unk94.vy + val62;
    dst->unk94.vz = src->unk94.vz + val66;
}

void func_80193540(void) {
    D_801B497C_Struct *entry = func_801911DC(D_801B497C->unkB0.parts.unk0);
    s32 *src = ((func_80193540_entry *)entry)->unkB0;
    s32 *cur;
    s32 *saved;
    s32 i;

    D_801B4960->unk20.words.unk0 = D_801B497C->unk50[3].word;
    D_801B4960->unk20.words.unk4 = D_801B497C->unk50[4].word;
    D_801B4960->unk20.words.unk8 = D_801B497C->unk50[5].word;
    // Indexing the arrays in the two loops swaps registers and breaks the match.
    cur = ((func_80193540_entry *)D_801B497C)->unkB0;
    saved = ((func_80193540_scratch *)D_801B4960)->unk30;
    for (i = 0; i < FUNC_80193540_COUNT; i++) {
        *saved = *cur;
        *cur = *src++;
        saved++;
        cur++;
    }
    D_801B497C->unk50[3].word += entry->unk50[3].word;
    D_801B497C->unk50[4].word += entry->unk50[4].word;
    D_801B497C->unk50[5].word += entry->unk50[5].word;
    D_801A1C48[entry->unk18.bytes[0]]();
    D_801B497C->unk50[3].word = D_801B4960->unk20.words.unk0;
    D_801B497C->unk50[4].word = D_801B4960->unk20.words.unk4;
    D_801B497C->unk50[5].word = D_801B4960->unk20.words.unk8;
    cur = ((func_80193540_entry *)D_801B497C)->unkB0;
    saved = ((func_80193540_scratch *)D_801B4960)->unk30;
    for (i = 0; i < FUNC_80193540_COUNT; i++) {
        *cur++ = *saved++;
    }
}

void func_80193688(void) {
    D_801B497C_Struct *src = func_801911DC(D_801B497C->unkB0.parts.unk0);
    s32 angle = D_801B497C->unk50[5].half.unk2;
    s32 offset;
    s32 val62;

    offset = rcos(angle) >> 4;
    offset *= D_801B497C->unk50[3].word >> 8;
    D_801B497C->unk94.vz = src->unk94.vz + (offset >> 16);
    offset = rsin(angle) >> 4;
    offset *= D_801B497C->unk50[3].word >> 8;
    val62 = D_801B497C->unk50[4].half.unk2;
    D_801B497C->unk94.vx = src->unk94.vx + (offset >> 16);
    D_801B497C->unk94.vy = src->unk94.vy + val62;
}

void func_80193758(void) {
}

void func_80193760(void) {
}

void func_80193768(void) {
    s16 *args = D_801B497C->unkA0;
    D_801B497C_Struct *from = func_801911DC(args[0]);
    D_801B497C_Struct *to = func_801911DC(args[1]);
    D_801B497C_Struct *dst;
    s32 delta;
    s32 offset;

    delta = to->unk94.vx - from->unk94.vx;
    dst = D_801B497C;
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

void func_80193874(void) {
}

void func_8019387C(void) {
    D_801B497C_Struct *temp = D_801B497C;
    EffectSkeleton *skeleton = D_801B4970->unk60[temp->unk18.bytes[3]]->unk060.mesh->skeleton;
    s32 flags = *temp->unkA0;
    s32 scale = skeleton->unk002;
    s32 value;

    value = temp->unk50[3].half.unk2;
    if (flags & D_801B497C_STRUCT_UNKA0_FLAG_1000) {
        temp->unk94.vx = value + skeleton->unk008 * scale / 256;
    } else {
        temp->unk94.vx = value;
    }
    value = temp->unk50[4].half.unk2;
    if (flags & D_801B497C_STRUCT_UNKA0_FLAG_800) {
        temp->unk94.vy = value + skeleton->unk00A * scale / 256;
    } else {
        temp->unk94.vy = value;
    }
    value = temp->unk50[5].half.unk2;
    if (flags & D_801B497C_STRUCT_UNKA0_FLAG_400) {
        temp->unk94.vz = value + skeleton->unk00C * scale / 256;
    } else {
        temp->unk94.vz = value;
    }
}

void func_80193978(void) {
    D_801B497C_Struct *temp = D_801B497C;
    s32 val52 = temp->unk50[0].half.unk2;
    s32 val56 = temp->unk50[1].half.unk2;
    s32 val5A = temp->unk50[2].half.unk2;

    temp->unk8C.vx = val52;
    temp->unk8C.vy = val56;
    temp->unk8C.vz = val5A;
}

void func_801939A0(void) {
}

void func_801939A8(void) {
}

void func_801939B0(void) {
}

void func_801939B8(void) {
    s16 *args = D_801B497C->unkB8[0].ptr;
    D_801B4968_Struct_Unk9C *entry;
    RECT *rect;
    s16 *dst; // The match needs rect filled through this; storing to its fields moves a later load up.
    s32 x;
    s32 y;
    s32 offset; // The match needs this product in a local; written inline, the two loads swap.

    func_801919E4(args[0]);
    D_801B4960->unk64.halfPtr = D_801B4960->unkF0.fields.unkC.halfPtr;
    entry = D_801B4960->unkF0.fields.unk0.structPtr;
    x = args[1];
    y = args[2];
    D_801B4960->unk78 = entry->unk4;
    D_801B4960->unk7C = entry->unk6;
    D_801B4960->unk70 = D_801B497C->unk94.vy;
    D_801B4960->unk70 &= D_801B4960->unk7C - 1;

    rect = func_801918C4();
    dst = &rect->x;
    *dst++ = x;
    *dst++ = y;
    *dst++ = D_801B4960->unk78;
    *dst = D_801B4960->unk7C - D_801B4960->unk70;
    offset = D_801B4960->unk70 * sizeof(u16);
    // The match needs the byte offset added first; indexing unk64 swaps the operands.
    func_800BB024(rect, GET_OFFSET(u16, D_801B4960->unk64.halfPtr, D_801B4960->unk78 * offset));

    if (D_801B4960->unk70 != 0) {
        rect = func_801918C4();
        dst = &rect->x;
        *dst++ = x;
        *dst++ = D_801B4960->unk7C - D_801B4960->unk70 + y;
        *dst++ = D_801B4960->unk78;
        *dst = D_801B4960->unk70;
        func_800BB024(rect, D_801B4960->unk64.halfPtr);
    }
}

void func_80193B18(void) {
}

void func_80193B20(void) {
}

void func_80193B28(void) {
}

void func_80193B30(void) {
}

void func_80193B38(void) {
}

void func_80193B40(void) {
}

void func_80193B48(void) {
}

void func_80193B50(void) {
}

void func_80193B58(void) {
}

void func_80193B60(void) {
}

void func_80193B68(void) {
}

void func_80193B70(void) {
}

D_801B497C_Struct_UnkBC_Struct *func_80193B78(s32 arg0) {
    s32 *data = func_801916FC(arg0 & 0xFF);
    D_801B497C_Struct_UnkBC_Struct *block = func_80191604(sizeof(D_801B497C_Struct_UnkBC_Struct));
    D_801B497C_Struct_UnkBC_Struct_Unk10 *attach = &block->unk10;
    EffectMesh *mesh = &block->unk30;
    struct EffectAttachment_unk00C *state;
    D_801B497C_Struct_UnkBC_Struct_Unk40 *entry;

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

D_801B497C_Struct_UnkBC_Struct *func_80193C50(BattleEffectSlot *arg0) {
    D_801B497C_Struct_UnkBC_Struct *block = func_80191604(sizeof(D_801B497C_Struct_UnkBC_Struct));
    D_801B497C_Struct_UnkBC_Struct_Unk40 *entry;
    struct EffectAttachment_unk00C *state;

    block->unkC = arg0;
    // The match needs this address taken before the call.
    state = &block->unk20;
    func_80193E10(block);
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
s32 func_80193CE0(D_801B497C_Struct_UnkBC_Struct *arg0) {
    struct EffectAttachment *attach = (struct EffectAttachment *)&arg0->unk10;
    struct EffectAttachment_unk00C *state = &arg0->unk20;

    if (D_801B4964->unk45 == 0 && !(arg0->unk2 & D_801B497C_STRUCT_UNKBC_UNK2_FLAG_1) &&
        (arg0->unk0 == 0 || !(arg0->unk2 & D_801B497C_STRUCT_UNKBC_UNK2_FLAG_2))) {
        if (arg0->unk0 != 0) {
            if (func_800BCA3C(attach, state) == 1) {
                func_800BCF6C(attach, state, arg0->unk8.bytes[1]);
            }
            arg0->unk0++;
        }
    } else {
        func_800BC420(attach);
    }
    func_800BD1B4(attach, (MATRIX *)&D_801B4960->unkD0.words[4]);
    if (arg0->unk0 == 0) {
        arg0->unk0++;
    }
}

void func_80193DC4(D_801B497C_Struct_UnkBC_Struct *arg0) {
    func_80192A48();
    arg0->unk2 &= ~D_801B497C_STRUCT_UNKBC_UNK2_FLAG_2;
    func_80193CE0(arg0);
    arg0->unk2 |= D_801B497C_STRUCT_UNKBC_UNK2_FLAG_2;
}

void func_80193E10(D_801B497C_Struct_UnkBC_Struct *arg0) {
    BattleEffectSlot *slot = arg0->unkC;

    memcpy(&arg0->unk10, &slot->unk060, sizeof(arg0->unk10));
    arg0->unk30 = *slot->unk060.mesh;
}

void func_80193E60(void) {
    D_801B497C->unkB8[1].unkBCPtr = func_80193B78(D_801B4980[1]);
    func_80191188(3);
    D_801B4980 += 2;
}

void func_80193EB8(void) {
    s16 *args = D_801B4980;
    s32 flags = args[1];
    D_801B497C_Struct_UnkBC_Struct *entry = D_801B497C->unkB8[1].unkBCPtr;

    switch (D_801B4964->unk4A >> 12) {
    case 1:
        entry->unk7C = &args[1];
        D_801B4980 += 3;
        entry->unk2 |= D_801B497C_STRUCT_UNKBC_UNK2_FLAG_4;
        break;
    case 8:
        D_801B4980 += 2;
        entry->unk2 |= flags;
        break;
    case 0:
        D_801B4980 += 2;
        flags = ~flags; // The match needs this as its own statement; written inline, the registers differ.
        entry->unk2 &= flags;
        break;
    }
}

void func_80193F60(void) {
    func_80193DC4(D_801B497C->unkB8[1].unkBCPtr);
    D_801B4980++;
}

void func_80193F9C(void) {
}

void func_80193FA4(void) {
    D_801B497C_Struct_UnkBC_Struct *entry;
    func_800BB1B4_arg1 *arg;
    EffectMesh *mesh;
    u32 *ot;

    func_80192A48();
    func_80193CE0(D_801B497C->unkB8[1].unkBCPtr);
    entry = D_801B497C->unkB8[1].unkBCPtr;
    mesh = &entry->unk30;
    arg = &entry->unk40.arg;
    arg->unk04 = D_801B4968->unk74.structPtr;
    ot = D_801B4964->unk4C;
    D_801B4968->unk7C = func_800BB1B4(mesh, arg, ot, 4, D_801B4968->unk7C);
}

void func_8019402C(void) {
}

void func_80194034(void) {
    D_801B4980 += 4;
}

void func_8019404C(void) {
}

void func_80194054(void) {
}

void func_8019405C(void) {
}

void func_80194064(void) {
}

void func_8019406C(void) {
}

static void func_80194074(D_801B497C_Struct_UnkBC_Struct *arg0, s16 *arg1, s32 arg2) {
    s32 count;
    u8 *colours;
    func_800BB1B4_arg1 *mesh;
    func_80194074_quad *quad;
    func_800BB368_out *vertices;
    func_80194074_triangle *triangle;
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
    triangle = (func_80194074_triangle *)mesh->unk00;
    count = mesh->unk08;
    vertices = mesh->unk04;
    poly3 = (POLY_GT3 *)D_801B4968->unk7C;
    colours = D_801B4968->unk74.ptr + index0 * sizeof(s16);
    // The match needs both loops to count down.
    for (; count > 0; count--) {
        // The indices are turned into byte offsets into the vertices, and later into the colours.
        index0 = (triangle->unk0[0] & FUNC_80194074_MASK_FFF) * sizeof(*vertices);
        index1 = (triangle->unk0[1] & FUNC_80194074_MASK_FFF) * sizeof(*vertices);
        index2 = (triangle->unk0[2] & FUNC_80194074_MASK_FFF) * sizeof(*vertices);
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
            AddPrim(GET_OFFSET(u32, D_801B4964->unk4C, depth), poly3);
            poly3++;
        }
        triangle++;
    }
    count = mesh->unk0A;
    poly4 = (POLY_GT4 *)poly3;
    quad = (func_80194074_quad *)triangle;
    for (; count > 0; count--) {
        index0 = (quad->unk0[0] & FUNC_80194074_MASK_FFF) * sizeof(*vertices);
        index1 = (quad->unk0[1] & FUNC_80194074_MASK_FFF) * sizeof(*vertices);
        index2 = (quad->unk0[2] & FUNC_80194074_MASK_FFF) * sizeof(*vertices);
        index3 = (quad->unk0[3] & FUNC_80194074_MASK_FFF) * sizeof(*vertices);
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
            AddPrim(GET_OFFSET(u32, D_801B4964->unk4C, depth), poly4);
            poly4++;
        }
        quad++;
    }
    D_801B4968->unk7C = (s32)poly4;
}

void func_80194514(void) {
}

void func_8019451C(void) {
}

void func_80194524(void) {
}

void func_8019452C(void) {
}

void func_80194534(void) {
}

void func_8019453C(void) {
}

#ifdef NON_MATCHING
static void func_80194544(s32 arg0, u32 *arg1) {
    if (arg0 < FUNC_80194544_COUNT) {
        addPrim(&D_801B4964->unk4C[arg0], arg1);
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80194544);
#endif

void func_801945A8(void) {
}

void func_801945B0(void) {
}

void func_801945B8(void) {
}

void func_801945C0(void) {
}

void func_801945C8(void) {
}

void func_801945D0(void) {
}

void func_801945D8(void) {
}

void func_801945E0(void) {
}

void func_801945E8(void) {
}

void func_801945F0(void) {
}

void func_801945F8(void) {
}

void func_80194600(void) {
}

void func_80194608(void) {
}

void func_80194610(void) {
}

void func_80194618(void) {
}

void func_80194620(void) {
}

#ifdef NON_MATCHING
void func_80194628(void) {
    func_80194628_view *view;
    func_80194628_unkB8 *source;
    func_80194628_unkBC *block = (func_80194628_unkBC *)D_801B497C->unkB8[1].word;
    func_80194628_prim *prim;
    func_80194628_vertex *verts;
    func_80194628_vertex *ends[2];
    func_80194628_colour *colours;
    // As in the original, target isn't set for a ring that exists and gets no new points.
    D_801B497C_Struct *target;
    D_801B497C_Struct *other;
    u32 inner;
    u32 outer;
    SVECTOR *from;
    SVECTOR *to;
    s32 count;
    s32 width;
    s32 angle;
    s32 limit;
    s32 side;
    s32 step;
    s32 x;
    s32 y;
    s32 z;
    s32 a;
    s32 b;
    s32 i;

    if (block == NULL) {
        source = (func_80194628_unkB8 *)D_801B497C->unkB8[0].word;
        count = source->unk8;
        block = func_80191604(count * sizeof(block->unk20[0]) + sizeof(func_80194628_unkBC));
        D_801B497C->unkB8[1].word = (s32)block;
        block->unk2 = count;
        block->unk0 = 1;
        block->unk4 = 1;
        block->unk8 = source->unkE;
        block->unkA = source->unkA;
        block->unkE = 0;
        block->unkC = source->unkC;
        block->unk10 = source->unk10;
        block->unk6 = source->unk0;
        target = func_801911DC(source->unk0);
        ((func_80194628_view *)D_801B4960)->unk98 = target;
        x = D_801B497C->unk94.vx;
        y = D_801B497C->unk94.vy;
        z = D_801B497C->unk94.vz;
        from = block->unk20[0];
        from[0].vx = x;
        from[0].vy = y;
        from[0].vz = z;
        to = block->unk20[1];
        // The points' pads hold the ring's two angles.
        if (block->unk10 & FUNC_80194628_UNK10_FLAG_1) {
            angle = func_80192194(x, z, x + (D_801B497C->unk68.parts.unk0[3] >> 16),
                                  z + (D_801B497C->unk68.parts.unk0[5] >> 16));
            to[0].pad = angle & 0xFFF;
            from[0].pad = angle & 0xFFF;
            angle = func_80192194(y, z, y + (D_801B497C->unk68.parts.unk0[4] >> 16),
                                  z + (D_801B497C->unk68.parts.unk0[5] >> 16));
        } else {
            angle = func_80192194(x, z, x + source->unk2, z + source->unk6);
            to[0].pad = angle & 0xFFF;
            from[0].pad = angle & 0xFFF;
            angle = func_80192194(y, z, y + source->unk4, z + source->unk6);
        }
        to[1].pad = angle & 0xFFF;
        from[1].pad = angle & 0xFFF;
        x = rsin(angle);
        ((func_80194628_view *)D_801B4960)->unkD0.vy = x;
        angle = from[0].pad;
        x = rcos(angle);
        ((func_80194628_view *)D_801B4960)->unkD0.vz = x;
        x = rsin(angle);
        ((func_80194628_view *)D_801B4960)->unkD0.vx = x;
        view = (func_80194628_view *)D_801B4960;
        side = func_801926E8(D_801B4A8C.sv, &view->unkD0, &view->unkA0);
        SetRotMatrix(&((func_80194628_view *)D_801B4960)->unkA0);
        x = from[0].vx;
        y = from[0].vy;
        z = from[0].vz;
        gte_ldtr(x, y, z);
        func_80195780(D_801B497C->unk8C.vz, 0, from, side);
        width = 0;
        if (!(block->unk10 & FUNC_80194628_UNK10_FLAG_1)) {
            width = D_801B497C->unk8C.vx;
        }
        func_80195780(D_801B497C->unk8C.vz, width, to, side);
        view = (func_80194628_view *)D_801B4960;
        view->unk68 = from;
        view->unk6C = to;
        view->unk80 = block->unk0;
        view->unk78 = block->unk4;
        other = func_801911DC(block->unk8);
        ((func_80194628_view *)D_801B4960)->unk9C = other;
    } else {
        other = func_801911DC(block->unk6);
        ((func_80194628_view *)D_801B4960)->unk98 = other;
        other = func_801911DC(block->unk8);
        ((func_80194628_view *)D_801B4960)->unk9C = other;
        if (D_801B4964->unk45 == 0) {
            if (D_801B497C->unk8C.vx < 0) {
                if (D_801B497C->unk8C.vx != -2) {
                    count = block->unkE + 1;
                    block->unkE = count;
                    if ((count & 0xFFFF) >= block->unk2) {
                        return;
                    }
                }
                ((func_80194628_view *)D_801B4960)->unk6C =
                    ((func_80194628_unkBC *)D_801B497C->unkB8[1].word)->unk20[(u32)block->unk0 % block->unk2];
            } else {
                count = block->unk4 + 1;
                block->unk0++;
                if (count < block->unk2) {
                    block->unk4 = count;
                }
                block = (func_80194628_unkBC *)D_801B497C->unkB8[1].word;
                view = (func_80194628_view *)D_801B4960;
                count = block->unk0;
                view->unk80 = count;
                limit = block->unk2;
                target = view->unk98;
                view->unk6C = block->unk20[count % limit];
                to = view->unk6C;
                view->unk68 = block->unk20[(count - 1) % limit];
                view->unk78 = block->unk4;
                from = view->unk68;
                if (block->unk10 & FUNC_80194628_UNK10_FLAG_1) {
                    width = func_801956EC(&D_801B497C->unk94, from, to);
                    ((func_80194628_view *)D_801B4960)->unk94 = width;
                } else {
                    func_8019551C(&target->unk94, from, to);
                }
                view = (func_80194628_view *)D_801B4960;
                side = func_801926E8(D_801B4A8C.sv, &view->unkE0, &view->unkA0);
                SetRotMatrix(&((func_80194628_view *)D_801B4960)->unkA0);
                x = from[0].vx;
                y = from[0].vy;
                z = from[0].vz;
                gte_ldtr(x, y, z);
                if (block->unk10 & FUNC_80194628_UNK10_FLAG_1) {
                    func_80195780(D_801B497C->unk8C.vz, ((func_80194628_view *)D_801B4960)->unk94, to, side);
                    x = D_801B497C->unk94.vx - to[0].vx;
                    y = D_801B497C->unk94.vy - to[0].vy;
                    z = D_801B497C->unk94.vz - to[0].vz;
                    for (i = 0; i < FUNC_80194628_POINTS; i++) {
                        to[i].vx += x;
                        to[i].vy += y;
                        to[i].vz += z;
                    }
                } else {
                    func_80195780(D_801B497C->unk8C.vz, D_801B497C->unk8C.vx, to, side);
                    x = to[0].vx;
                    D_801B497C->unk94.vx = x;
                    D_801B497C->unk50[3].word = x << 16;
                    y = to[0].vy;
                    D_801B497C->unk94.vy = y;
                    D_801B497C->unk50[4].word = y << 16;
                    z = to[0].vz;
                    D_801B497C->unk94.vz = z;
                    D_801B497C->unk50[5].word = z << 16;
                    x = target->unk94.vx - x;
                    y = target->unk94.vy - y;
                    z = target->unk94.vz - z;
                    if (target->unk8C.vy >= SquareRoot0(x * x + y * y + z * z)) {
                        D_801B497C->unk4A |= 1;
                    } else {
                        D_801B497C->unk4A &= 0xFFFE;
                    }
                }
            }
        }
    }

    block = (func_80194628_unkBC *)D_801B497C->unkB8[1].word;
    if (block->unk10 & FUNC_80194628_UNK10_FLAG_1) {
        width = D_801B497C->unk8C.vy;
    } else {
        width = target->unk8C.vx;
    }
    view = (func_80194628_view *)D_801B4960;
    view->unk90 = width << 4;
    target = view->unk9C;
    inner = target->unk94.vx | (target->unk94.vy << 8) | (target->unk94.vz << 16) | FUNC_80194628_UNKCC_FLAG_2000000;
    outer = target->unk8C.vx | (target->unk8C.vy << 8) | (target->unk8C.vz << 16) | FUNC_80194628_UNKCC_FLAG_2000000;
    colours = (func_80194628_colour *)(D_801B4968->unk74.ptr + 0x100);
    view->unk84 = colours;
    view->unkF0 = block->unkA;
    view->unkF4 = block->unkC;
    view->unkF8 = block->unk2;
    func_8019593C(inner, outer, (CVECTOR *)colours);
    func_80193184();
    from = ((func_80194628_unkBC *)D_801B497C->unkB8[1].word)->unk20[(u32)block->unk0 % block->unk2];
    prim = (func_80194628_prim *)D_801B4968->unk7C;
    ((func_80194628_view *)D_801B4960)->unk6C = from;
    verts = (func_80194628_vertex *)D_801B4968->unk74.ptr;
    for (i = 0; i < FUNC_80194628_POINTS; i++, from++, verts++) {
        view = (func_80194628_view *)D_801B4960;
        verts->unk4.word = RotTransPers(from, &verts->unk0, &view->unkFC, &view->unkFC);
    }
    view = (func_80194628_view *)D_801B4960;
    view->unk7C = 0;
    view->unk60 = (D_801B497C->unkCC & FUNC_80194628_UNKCC_FLAG_2000000) | FUNC_80194628_VALUE_38000000;
    view->unk64 = D_801B497C->unk8C.pad | FUNC_80194628_VALUE_E1000000;
    view->unk88 = block->unk4;
    colours = view->unk84;
    count = block->unkE;
    if (count != 0) {
        colours += count;
        view->unk88 = block->unk4 - count;
    }
    while (1) {
        view = (func_80194628_view *)D_801B4960;
        step = view->unk7C + 1;
        view->unk7C = step;
        if (view->unk88 < step) {
            break;
        }
        from = ((func_80194628_unkBC *)D_801B497C->unkB8[1].word)->unk20[(block->unk0 - step) % block->unk2];
        view->unk68 = from;
        // The two halves of the buffer take turns as the near and the far ring.
        verts = (func_80194628_vertex *)D_801B4968->unk74.ptr;
        if (step & 1) {
            view->unk74 = verts;
            view->unk70 = verts + 16;
            verts += 16;
        } else {
            view->unk70 = verts;
            view->unk74 = verts + 16;
        }
        for (i = 0; i < FUNC_80194628_POINTS; i++, from++, verts++) {
            gte_func_801A459C(from);
            gte_rtps();
            gte_stsxy(&verts->unk0);
            gte_stsz(&a);
            verts->unk4.half = a;
        }
        view = (func_80194628_view *)D_801B4960;
        ends[0] = view->unk74;
        ends[1] = view->unk70;
        // Points 1 to 4 and 5 to 8 are two crosses around point 0: each has two outer faces and two inner ones.
        for (i = 0; i < FUNC_80194628_SIDES; i++) {
            view = (func_80194628_view *)D_801B4960;
            a = i + 1;
            setlen(prim, 10);
            prim->unk8 = 0;
            prim->unk4 = view->unk64;
            if (i & 2) {
                b = 0;
                prim->unkC = colours[0].unk4;
                prim->unk14 = colours[0].unk0;
                prim->unk1C = colours[1].unk4;
                prim->unk24 = colours[1].unk0;
            } else {
                b = i + 3;
                prim->unkC = view->unk60;
                x = colours[0].unk4;
                prim->unk1C = 0;
                prim->unk14 = x;
                prim->unk24 = colours[1].unk4;
            }
            prim->unk10 = ends[0][a].unk0;
            prim->unk18 = ends[0][b].unk0;
            prim->unk20 = ends[1][a].unk0;
            prim->unk28 = ends[1][b].unk0;
            func_801954B8(ends[0][a].unk4.half + ends[0][b].unk4.half + ends[1][a].unk4.half + ends[1][b].unk4.half, &prim->tag);
            prim++;
        }
        colours++;
    }
    D_801B4968->unk7C = (s32)prim;
}
#else
INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80194628);
#endif

#ifdef NON_MATCHING
void func_801954B8(s32 arg0, u32 *arg1) {
    addPrim(&D_801B4964->unk4C[arg0 / 4 >> 4], arg1);
}
#else
INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801954B8);
#endif

void func_8019551C(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2) {
    s32 x = arg1->vx;
    s32 targetX = arg0->vx;
    s32 z = arg1->vz;
    s32 targetZ = arg0->vz;
    s32 y = arg1->vy;
    s32 targetY = arg0->vy;
    D_801B4960_Struct *scratch;
    SVECTOR *delta;
    SVECTOR *pos;
    s32 step;
    s32 angle;

    arg2[0].pad = func_8019565C(arg1[0].pad, func_80192194(x, z, targetX, targetZ), D_801B497C->unk8C.vy);
    arg2[1].pad = func_8019565C(arg1[1].pad, func_80192194(y, z, targetY, targetZ), D_801B497C->unk8C.vy);
    scratch = D_801B4960;
    delta = &((func_80198C58_view *)scratch)->unkC0[1].parts.unk0;
    pos = &scratch->unkF0.sv;
    step = (rsin(arg2[1].pad) << 12) >> 12;
    delta->vy = step;
    pos->vy = step + y;
    angle = arg2[0].pad;
    step = (rcos(angle) << 12) >> 12;
    delta->vz = step;
    pos->vz = step + z;
    step = (rsin(angle) << 12) >> 12;
    delta->vx = step;
    pos->vx = step + x;
}

static s32 func_8019565C(s32 arg0, s32 arg1, s32 arg2) {
    s32 target;

    arg1 &= 0xFFF;
    arg0 &= 0xFFF;
    target = arg1;
    if (target < arg0) {
        target += 0x1000;
    }
    if (target - arg0 >= 0x800) {
        target = arg1;
        arg0 = (arg0 - arg2) & 0xFFF;
        if (target < arg0) {
            target += 0x1000;
        }
        if (target - arg0 < 0x800) {
            arg0 = target;
        }
    } else {
        target = arg1;
        arg0 = (arg0 + arg2) & 0xFFF;
        if (target < arg0) {
            target += 0x1000;
        }
        if (target - arg0 >= 0x800) {
            arg0 = target;
        }
    }
    return arg0 & 0xFFF;
}

s32 func_801956EC(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2) {
    // The match needs these three locals for the squares too; with separate ones, the registers differ.
    s32 x1 = arg1->vx;
    s32 y1 = arg1->vy;
    s32 z1 = arg1->vz;
    s32 x0 = arg0->vx;
    s32 y0 = arg0->vy;
    s32 z0 = arg0->vz;
    s32 dx = x0 - x1;
    s32 dy = y0 - y1;
    s32 dz = z0 - z1;
    D_801B4960_Struct *scratch = D_801B4960;
    SVECTOR *pos = &scratch->unkF0.sv;
    SVECTOR *delta;

    pos->vx = x0;
    pos->vy = y0;
    pos->vz = z0;
    delta = &((func_80198C58_view *)scratch)->unkC0[1].parts.unk0;
    delta->vx = dx;
    delta->vy = dy;
    delta->vz = dz;
    x1 = dx * dx;
    y1 = dy * dy;
    z1 = dz * dz;
    return SquareRoot0(x1 + y1 + z1);
}

void func_80195780(s32 arg0, s32 arg1, SVECTOR *arg2, s32 arg3) {
    func_80195780_view *view = (func_80195780_view *)&D_801B4960;
    D_801B4960_Struct *scratch = view->unk0;
    s16 pad0 = arg2[0].pad;
    s16 pad1 = arg2[1].pad;
    s32 half;
    SVECTOR *sv = &scratch->unkF0.sv;

    if (arg3 != 0) {
        // Written as a ones' complement plus one because a minus sign compiles to negu, not the original's nor and
        // addiu.
        arg0 = ~arg0 + 1;
    }
    sv->vx = 0;
    sv->vy = 0;
    sv->vz = -arg1;
    RotTransSV(sv, &arg2[0], &scratch->unkF0.vec.pad);
    sv->vx = arg0;
    sv->vy = 0;
    sv->vz = -arg1;
    RotTransSV(sv, &arg2[1], &view->unk0->unkF0.vec.pad);
    sv->vx = -arg0;
    RotTransSV(sv, &arg2[2], &view->unk0->unkF0.vec.pad);
    half = arg0 * 0x600 / 0x1000;
    sv->vx = half;
    RotTransSV(sv, &arg2[3], &view->unk0->unkF0.vec.pad);
    sv->vx = -half;
    RotTransSV(sv, &arg2[4], &view->unk0->unkF0.vec.pad);
    sv->vx = 0;
    sv->vy = arg0;
    sv->vz = -arg1;
    RotTransSV(sv, &arg2[5], &view->unk0->unkF0.vec.pad);
    sv->vy = -arg0;
    RotTransSV(sv, &arg2[6], &view->unk0->unkF0.vec.pad);
    sv->vy = half;
    RotTransSV(sv, &arg2[7], &view->unk0->unkF0.vec.pad);
    sv->vy = -half;
    RotTransSV(sv, &arg2[8], &view->unk0->unkF0.vec.pad);
    arg2[0].pad = pad0;
    arg2[1].pad = pad1;
}

#ifdef NON_MATCHING
void func_8019593C(u32 arg0, u32 arg1, CVECTOR *arg2) {
    CVECTOR *from;
    SVECTOR colour;
    u32 code = FUNC_8019593C_CODE_G4 << 24;
    s32 count;
    s32 weight;
    s32 step;
    u32 inner;
    u32 outer;

    // The original loads the colour register straight from a register, for which the SDK has no macro.
    gte_ldrgb(&code);
    D_801B4960->unkD0.words[4] = (arg0 & FUNC_8019593C_MASK_2FFFFFF) | FUNC_8019593C_VALUE_38000000;
    D_801B4960->unkD0.words[5] = (arg1 & FUNC_8019593C_MASK_2FFFFFF) | FUNC_8019593C_VALUE_38000000;
    from = (CVECTOR *)&D_801B4960->unkD0.words[4];
    count = D_801B4960->unkF0.vec.vx;
    if (count != 0) {
        step = ONE / count;
        weight = 0;
        for (; count > 0; count--) {
            gte_lddp(weight);
            colour.vx = from[0].r;
            colour.vy = from[0].g;
            colour.vz = from[0].b;
            gte_ldsv(&colour);
            gte_gpf1();
            gte_stsv(&colour);
            arg2[0].r = colour.vx;
            arg2[0].g = colour.vy;
            arg2[0].b = colour.vz;
            arg2[0].cd = FUNC_8019593C_CODE_G4;
            gte_lddp(weight);
            colour.vx = from[1].r;
            colour.vy = from[1].g;
            colour.vz = from[1].b;
            gte_ldsv(&colour);
            gte_gpf1();
            gte_stsv(&colour);
            arg2[1].r = colour.vx;
            arg2[1].g = colour.vy;
            arg2[1].b = colour.vz;
            arg2[1].cd = FUNC_8019593C_CODE_G4;
            arg2 += 2;
            weight += step;
        }
    }
    count = D_801B4960->unkF0.vec.vy - D_801B4960->unkF0.vec.vx;
    inner = D_801B4960->unkD0.words[4];
    outer = D_801B4960->unkD0.words[5];
    for (; count > 0; count--) {
        *(u32 *)&arg2[0] = inner;
        *(u32 *)&arg2[1] = outer;
        arg2 += 2;
    }
    count = D_801B4960->unkF0.vec.vz - D_801B4960->unkF0.vec.vy;
    if (count != 0) {
        weight = ONE;
        step = ONE / count;
        for (; count > 0; count--) {
            gte_lddp(weight);
            colour.vx = from[0].r;
            colour.vy = from[0].g;
            colour.vz = from[0].b;
            gte_ldsv(&colour);
            gte_gpf1();
            gte_stsv(&colour);
            arg2[0].r = colour.vx;
            arg2[0].g = colour.vy;
            arg2[0].b = colour.vz;
            arg2[0].cd = FUNC_8019593C_CODE_G4;
            gte_lddp(weight);
            colour.vx = from[1].r;
            colour.vy = from[1].g;
            colour.vz = from[1].b;
            gte_ldsv(&colour);
            gte_gpf1();
            gte_stsv(&colour);
            arg2[1].r = colour.vx;
            arg2[1].g = colour.vy;
            arg2[1].b = colour.vz;
            arg2[1].cd = FUNC_8019593C_CODE_G4;
            arg2 += 2;
            weight -= step;
        }
    }
    for (count = D_801B4960->unkF0.vec.vz; count > 0; count--) {
        *(u32 *)&arg2[0] = FUNC_8019593C_CODE_G4 << 24;
        *(u32 *)&arg2[1] = FUNC_8019593C_CODE_G4 << 24;
        arg2 += 2;
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019593C);
#endif

void func_80195BE4(void) {
}

void func_80195BEC(void) {
}

#ifdef NON_MATCHING
void func_80195BF4(void) {
    s16 *args;
    s32 value;
    DRAWENV *source;
    DRAWENV *env;
    DR_ENV *prim;
    u32 *ot;
    s32 *dst;
    s32 *src;
    POLY_FT4 *poly;
    s32 x;
    s32 y;
    s32 i;

    if (D_801B497C->unkB8[1].blockPtr == NULL) {
        D_801B497C->unkB8[1].blockPtr = func_80191604(FUNC_80195BF4_COUNT * sizeof(func_80195BF4_block));
    }
    args = D_801B497C->unkB8[0].ptr;
    D_801B4960->unk60 = args[0];
    value = (((func_80195BF4_view *)&D_800E3F78)->unk0 + 1) & 1;
    D_801B4960->unk64.word = args[1];
    source = &D_800FA508[value];
    dst = (s32 *)D_801B4968->unk74.halfPtr;
    src = (s32 *)source;
    // Only the first seven words of the DRAWENV are copied.
    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;
    env = (DRAWENV *)(dst - FUNC_80195BF4_WORDS_COUNT);
    source = (DRAWENV *)(src - FUNC_80195BF4_WORDS_COUNT);
    prim = D_801B497C->unkB8[1].blockPtr[D_801B4964->unk40.bytes[1]].unk0;
    env->clip.x = env->ofs[0] = D_801B4960->unk60;
    env->clip.y = env->ofs[1] = D_801B4960->unk64.word;
    *(s32 *)&env->clip.w = FUNC_80195BF4_CLIP_SIZE;
    *(s32 *)&env->isbg = FUNC_80195BF4_BACKGROUND;
    SetDrawEnv(&prim[0], env);
    SetDrawEnv(&prim[1], source);
    ot = D_801B4964->unk4C;
    AddPrim(&ot[4], &prim[1]);
    AddPrim(&ot[4368], &prim[0]);
    value = ((D_801B4960->unk60 & FUNC_80195BF4_MASK_3C0) >> 6) |
            ((D_801B4960->unk64.word & FUNC_80195BF4_FLAG_100) >> 4);
    D_801B4960->unk80 = value | D_801B497C->unk8C.pad | FUNC_80195BF4_FLAG_100;
    poly = (POLY_FT4 *)D_801B4968->unk7C;
    x = D_801B497C->unk94.vx;
    y = D_801B497C->unk94.vy;
    D_801B4960->unk68 = D_801B497C->unk8C.vx;
    D_801B4960->unk6C = D_801B497C->unk8C.vy;
    if (D_801B4960->unk68 != D_801B4980_VALUE_7654) {
        for (i = 0; i < FUNC_80195BF4_POLY_COUNT; i++) {
            setlen(poly, 9);
            *(s32 *)&poly->r0 = D_801B497C->unkCC | FUNC_80195BF4_CODE_FT4;
            poly->tpage = D_801B4960->unk80;
            poly->x0 = poly->x2 = (D_801B4960->unk68 * i * 64 >> 8) + x;
            poly->x1 = poly->x3 = (D_801B4960->unk68 * (i + 1) * 64 >> 8) + x;
            poly->y0 = poly->y1 = y;
            poly->y2 = poly->y3 = (D_801B4960->unk6C * 224 >> 8) + y;
            *(s16 *)&poly->u0 = 0;
            *(s16 *)&poly->u1 = 64;
            *(s16 *)&poly->u2 = 224 << 8;
            *(s16 *)&poly->u3 = (224 << 8) | 64;
            AddPrim(&D_801B4964->unk4C[2], poly);
            poly++;
            D_801B4960->unk80++;
        }
        D_801B4968->unk7C = (s32)poly;
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80195BF4);
#endif

#ifdef NON_MATCHING
void func_80195F20(void) {
    s16 *points;
    POLY_GT4 *prim;
    POLY_GT3 *poly;
    void *packet;
    s32 i;
    s32 value;
    s32 low;
    s32 high;
    s32 ratio;
    s32 product;
    s32 x;
    s32 y;
    s32 scale;
    s32 dividend;

    points = D_801B497C->unkB8[0].ptr;
    D_801B4960->unk60 = points[0];
    D_801B4960->unk64.word = points[1];
    D_801B4960->unk68 = D_801B497C->unk94.vx;
    D_801B4960->unk6C = D_801B497C->unk94.vy;
    x = D_801B497C->unk8C.vx;
    D_801B4960->unk70 = x;
    y = D_801B497C->unk8C.vy;
    D_801B4960->unk74 = y;
    x = (x * y) >> 8;
    D_801B4960->unk78 = x;
    y = D_801B4960->unk6C & 0xFF;
    D_801B4960->unk90.wordArray[1] = y;
    x = D_801B4960->unk68 & FUNC_80195F20_MASK_3F;
    D_801B4960->unk90.wordArray[0] = x;
    ratio = D_801B497C->unkCC & FUNC_801917B8_MASK_2FFFFFF;
    D_801B4960->unk8C = ratio;
    y = D_801B4960->unk60;
    x = D_801B4960->unk68;
    y = ((y + x) & FUNC_80195F20_MASK_3C0) >> 6;
    x = (D_801B4960->unk64.word & FUNC_80195F20_FLAG_100) >> 4;
    value = y | x;
    ratio = D_801B497C->unk8C.pad;
    ratio = value | ratio | FUNC_80195F20_FLAG_100;
    D_801B4960->unk80 = ratio;
    value = D_801B4960->unk60;
    x = D_801B4960->unk68;
    y = D_801B4960->unk78;
    value += x;
    high = value - y;
    value &= FUNC_80195F20_MASK_FFC0;
    low = high & FUNC_80195F20_MASK_FFC0;
    if (value == low) {
        high = ratio;
    } else {
        high = (value - low) >> 6;
        high = ratio - high;
    }
    D_801B4960->unk84 = high;
    func_80026CF0();
    value = D_801B4960->unk68 - D_801B4960->unk78;
    if (value >= 0) {
        value &= FUNC_80195F20_MASK_FFC0;
        low = ~value + 1;
    } else {
        if ((value & FUNC_80195F20_MASK_3F) == 0) {
            value++;
        }
        value = ~value + 1;
        low = (value & FUNC_80195F20_MASK_FFC0) + 64;
    }
    D_801B4960->unk88 = low;
    i = D_801B4960->unk70;
    scale = (D_801B4960->unk74 * i) >> 8;
    points = D_801B4968->unk74.halfPtr;
    for (low = 0; low <= ONE; low += 256) {
        points[0] = (i * rcos(low)) >> 12;
        points[FUNC_80195F20_ROW] = (i * rsin(low)) >> 12;
        points[FUNC_80195F20_ROW * 2] = (scale * rcos(low)) >> 12;
        points[FUNC_80195F20_ROW * 3] = (scale * rsin(low)) >> 12;
        points++;
    }
    prim = (POLY_GT4 *)D_801B4968->unk7C;
    points = D_801B4968->unk74.halfPtr;
    D_801B4960->unkF0.fields.unk0.word = D_801B4960->unk8C;
    for (i = 0; i < FUNC_80195F20_COUNT; i++) {
        if (i < 4) {
            poly = (POLY_GT3 *)prim;
            setlen(poly, 9);
            *(s32 *)&poly->r0 = D_801B4960->unk8C | FUNC_80195F20_CODE_GT3;
            *(s32 *)&poly->r1 = *(s32 *)&poly->r2 = 0;
            poly->tpage = D_801B4960->unk80;
            value = D_801B4960->unk68 & FUNC_80195F20_MASK_3F;
            poly->u0 = value;
            poly->u1 = points[FUNC_80195F20_ROW * 2] + value;
            poly->u2 = points[FUNC_80195F20_ROW * 2 + 1] + value;
            value = D_801B4960->unk6C & 0xFF;
            poly->v0 = value;
            poly->v1 = points[FUNC_80195F20_ROW * 3] + value;
            poly->v2 = points[FUNC_80195F20_ROW * 3 + 1] + value;
            value = D_801B4960->unk68;
            poly->x0 = value;
            poly->x1 = points[0] + value;
            poly->x2 = points[1] + value;
            value = D_801B4960->unk6C;
            poly->y0 = value;
            poly->y1 = points[FUNC_80195F20_ROW] + value;
            poly->y2 = points[FUNC_80195F20_ROW + 1] + value;
            goto triangle_done;
        } else if (i < 8) {
            poly = (POLY_GT3 *)prim;
            setlen(poly, 9);
            *(s32 *)&poly->r0 = D_801B4960->unk8C | FUNC_80195F20_CODE_GT3;
            *(s32 *)&poly->r1 = *(s32 *)&poly->r2 = 0;
            poly->tpage = D_801B4960->unk84;
            value = D_801B4960->unk68;
            poly->u0 = D_801B4960->unk88 + value;
            poly->u1 = D_801B4960->unk88 + (points[FUNC_80195F20_ROW * 2] + value);
            poly->u2 = D_801B4960->unk88 + (points[FUNC_80195F20_ROW * 2 + 1] + value);
            value = D_801B4960->unk6C & 0xFF;
            poly->v0 = value;
            poly->v1 = points[FUNC_80195F20_ROW * 3] + value;
            poly->v2 = points[FUNC_80195F20_ROW * 3 + 1] + value;
            value = D_801B4960->unk68;
            poly->x0 = value;
            poly->x1 = points[0] + value;
            poly->x2 = points[1] + value;
            value = D_801B4960->unk6C;
            poly->y0 = value;
            poly->y1 = points[FUNC_80195F20_ROW] + value;
            poly->y2 = points[FUNC_80195F20_ROW + 1] + value;
            goto triangle_done;
        } else if (i < 12) {
            poly = (POLY_GT3 *)prim;
            poly->tpage = D_801B4960->unk84;
            value = D_801B4960->unk90.wordArray[1];
            low = value + points[FUNC_80195F20_ROW * 3 + 1];
            if (low >= 0) {
                setlen(poly, 9);
                *(s32 *)&poly->r0 = D_801B4960->unk8C | FUNC_80195F20_CODE_GT3;
                *(s32 *)&poly->r1 = *(s32 *)&poly->r2 = 0;
                value = D_801B4960->unk68;
                poly->x0 = value;
                poly->x1 = points[0] + value;
                poly->x2 = points[1] + value;
                value = D_801B4960->unk6C;
                poly->y0 = value;
                poly->y1 = points[FUNC_80195F20_ROW] + value;
                poly->y2 = points[FUNC_80195F20_ROW + 1] + value;
                value = D_801B4960->unk68 + D_801B4960->unk88;
                poly->u0 = value;
                poly->u1 = points[FUNC_80195F20_ROW * 2] + value;
                poly->u2 = points[FUNC_80195F20_ROW * 2 + 1] + value;
                value = D_801B4960->unk90.wordArray[1];
                poly->v0 = value;
                poly->v1 = points[FUNC_80195F20_ROW * 3] + value;
                poly->v2 = points[FUNC_80195F20_ROW * 3 + 1] + value;
                goto triangle_done;
            } else {
                high = value + points[FUNC_80195F20_ROW * 3];
                if (high >= 0) {
                    // Stored before the division below, which traps when ratio is 0.
                    do {
                        setlen(prim, 12);
                    } while (0);
                    ratio = ~low + 1 + value;
                    ratio = (value << 8) / ratio;
                    *(s32 *)&prim->r0 = D_801B4960->unk8C | FUNC_80195F20_CODE_GT4;
                    prim->v2 = 0;
                    high = points[FUNC_80195F20_ROW * 2 + 1];
                    high = high * ratio / 256;
                    prim->u2 = D_801B4960->unk88 + (D_801B4960->unk68 + high);
                    high = ~points[FUNC_80195F20_ROW + 1] + 1;
                    product = high * ratio;
                    if (product < 0) {
                        product += 255;
                    }
                    high = product >> 8;
                    prim->y2 = D_801B4960->unk6C - high;
                    high = points[1];
                    product = high * ratio;
                    if (product < 0) {
                        product += 255;
                    }
                    high = product >> 8;
                    prim->x2 = D_801B4960->unk68 + high;
                    D_801B4960->unkF0.fields.unk4 = 256 - ratio;
                    func_80191DC4();
                    *(s32 *)&prim->r2 = D_801B4960->unkF0.fields.unkC.word;
                    product = points[FUNC_80195F20_ROW * 3];
                    value = product + D_801B4960->unk90.wordArray[1];
                    high = product - points[FUNC_80195F20_ROW * 3 + 1];
                    ratio = (value << 8) / high;
                    prim->v3 = 0;
                    prim->v1 = value;
                    value = points[FUNC_80195F20_ROW * 2 + 1];
                    low = points[FUNC_80195F20_ROW * 2];
                    high = value - low;
                    high = high * ratio / 256;
                    low = low + D_801B4960->unk68 + D_801B4960->unk88;
                    prim->u3 = low + high;
                    prim->u1 = low;
                    value = points[FUNC_80195F20_ROW];
                    high = value - points[FUNC_80195F20_ROW + 1];
                    product = high * ratio;
                    if (product < 0) {
                        product += 255;
                    }
                    high = product >> 8;
                    low = value + D_801B4960->unk6C;
                    prim->y3 = low - high;
                    prim->y1 = low;
                    value = points[1];
                    low = points[0];
                    high = value - low;
                    product = high * ratio;
                    if (product < 0) {
                        product += 255;
                    }
                    high = product >> 8;
                    low = low + D_801B4960->unk68;
                    prim->x3 = low + high;
                    prim->x1 = low;
                    *(s32 *)&prim->r1 = *(s32 *)&prim->r3 = 0;
                    prim->v0 = D_801B4960->unk90.wordArray[1];
                    prim->u0 = D_801B4960->unk68 + D_801B4960->unk88;
                    prim->y0 = D_801B4960->unk6C;
                    prim->x0 = D_801B4960->unk68;
                    goto quad_done;
                } else {
                    // Stored before the division below, which traps when ratio is 0.
                    do {
                        setlen(poly, 9);
                    } while (0);
                    dividend = value << 8;
                    ratio = ~low + 1 + value;
                    ratio = dividend / ratio;
                    *(s32 *)&poly->r0 = D_801B4960->unk8C | FUNC_80195F20_CODE_GT3;
                    poly->v2 = 0;
                    low = ~points[FUNC_80195F20_ROW * 2 + 1] + 1;
                    low = low * ratio / 256;
                    poly->u2 = D_801B4960->unk88 + (D_801B4960->unk68 - low);
                    low = ~points[FUNC_80195F20_ROW + 1] + 1;
                    product = low * ratio;
                    if (product < 0) {
                        product += 255;
                    }
                    low = product >> 8;
                    poly->y2 = D_801B4960->unk6C - low;
                    low = ~points[1] + 1;
                    product = low * ratio;
                    if (product < 0) {
                        product += 255;
                    }
                    low = product >> 8;
                    poly->x2 = D_801B4960->unk68 - low;
                    D_801B4960->unkF0.fields.unk4 = 256 - ratio;
                    func_80191DC4();
                    ratio = ~high + 1 + value;
                    ratio = dividend / ratio;
                    *(s32 *)&poly->r2 = D_801B4960->unkF0.fields.unkC.word;
                    poly->v1 = 0;
                    high = ~points[FUNC_80195F20_ROW * 2] + 1;
                    high = high * ratio / 256;
                    poly->u1 = D_801B4960->unk88 + (D_801B4960->unk68 - high);
                    high = ~points[FUNC_80195F20_ROW] + 1;
                    product = high * ratio;
                    if (product < 0) {
                        product += 255;
                    }
                    high = product >> 8;
                    poly->y1 = D_801B4960->unk6C - high;
                    high = ~points[0] + 1;
                    product = high * ratio;
                    if (product < 0) {
                        product += 255;
                    }
                    high = product >> 8;
                    poly->x1 = D_801B4960->unk68 - high;
                    D_801B4960->unkF0.fields.unk4 = 256 - ratio;
                    func_80191DC4();
                    *(s32 *)&poly->r1 = D_801B4960->unkF0.fields.unkC.word;
                    poly->v0 = D_801B4960->unk90.wordArray[1];
                    poly->u0 = D_801B4960->unk68 + D_801B4960->unk88;
                    poly->y0 = D_801B4960->unk6C;
                    poly->x0 = D_801B4960->unk68;
                    goto triangle_done;
                }
            }
        } else {
            poly = (POLY_GT3 *)prim;
            poly->tpage = D_801B4960->unk80;
            value = D_801B4960->unk90.wordArray[1];
            high = value + points[FUNC_80195F20_ROW * 3];
            if (high >= 0) {
                setlen(poly, 9);
                *(s32 *)&poly->r0 = D_801B4960->unk8C | FUNC_80195F20_CODE_GT3;
                *(s32 *)&poly->r1 = *(s32 *)&poly->r2 = 0;
                value = D_801B4960->unk68;
                poly->x0 = value;
                poly->x1 = points[0] + value;
                poly->x2 = points[1] + value;
                value = D_801B4960->unk6C;
                poly->y0 = value;
                poly->y1 = points[FUNC_80195F20_ROW] + value;
                poly->y2 = points[FUNC_80195F20_ROW + 1] + value;
                value = D_801B4960->unk90.wordArray[0];
                poly->u0 = value;
                poly->u1 = points[FUNC_80195F20_ROW * 2] + value;
                poly->u2 = points[FUNC_80195F20_ROW * 2 + 1] + value;
                value = D_801B4960->unk90.wordArray[1];
                poly->v0 = value;
                poly->v1 = points[FUNC_80195F20_ROW * 3] + value;
                poly->v2 = points[FUNC_80195F20_ROW * 3 + 1] + value;
                goto triangle_done;
            } else {
                low = value + points[FUNC_80195F20_ROW * 3 + 1];
                if (low >= 0) {
                    // Stored before the division below, which traps when ratio is 0.
                    do {
                        setlen(prim, 12);
                    } while (0);
                    ratio = ~high + 1 + value;
                    ratio = (value << 8) / ratio;
                    *(s32 *)&prim->r0 = D_801B4960->unk8C | FUNC_80195F20_CODE_GT4;
                    prim->v1 = 0;
                    high = points[FUNC_80195F20_ROW * 2];
                    product = high * ratio;
                    if (product < 0) {
                        product += 255;
                    }
                    high = product >> 8;
                    prim->u1 = D_801B4960->unk90.wordArray[0] + high;
                    high = ~points[FUNC_80195F20_ROW] + 1;
                    product = high * ratio;
                    if (product < 0) {
                        product += 255;
                    }
                    high = product >> 8;
                    prim->y1 = D_801B4960->unk6C - high;
                    high = points[0];
                    product = high * ratio;
                    if (product < 0) {
                        product += 255;
                    }
                    high = product >> 8;
                    prim->x1 = D_801B4960->unk68 + high;
                    D_801B4960->unkF0.fields.unk4 = 256 - ratio;
                    func_80191DC4();
                    *(s32 *)&prim->r1 = D_801B4960->unkF0.fields.unkC.word;
                    product = points[FUNC_80195F20_ROW * 3 + 1];
                    value = product + D_801B4960->unk90.wordArray[1];
                    high = product - points[FUNC_80195F20_ROW * 3];
                    ratio = (value << 8) / high;
                    prim->v3 = 0;
                    prim->v2 = value;
                    value = points[FUNC_80195F20_ROW * 2 + 1];
                    high = value - points[FUNC_80195F20_ROW * 2];
                    product = high * ratio;
                    if (product < 0) {
                        product += 255;
                    }
                    high = product >> 8;
                    low = value + D_801B4960->unk90.wordArray[0];
                    prim->u3 = low - high;
                    prim->u2 = low;
                    value = points[FUNC_80195F20_ROW + 1];
                    high = value - points[FUNC_80195F20_ROW];
                    product = high * ratio;
                    if (product < 0) {
                        product += 255;
                    }
                    high = product >> 8;
                    low = value + D_801B4960->unk6C;
                    prim->y3 = low - high;
                    prim->y2 = low;
                    value = points[1];
                    high = value - points[0];
                    product = high * ratio;
                    if (product < 0) {
                        product += 255;
                    }
                    high = product >> 8;
                    low = value + D_801B4960->unk68;
                    prim->x3 = low - high;
                    prim->x2 = low;
                    *(s32 *)&prim->r2 = *(s32 *)&prim->r3 = 0;
                    prim->v0 = D_801B4960->unk90.wordArray[1];
                    prim->u0 = D_801B4960->unk90.wordArray[0];
                    prim->y0 = D_801B4960->unk6C;
                    prim->x0 = D_801B4960->unk68;
                    goto quad_done;
                } else {
                    // Stored before the division below, which traps when ratio is 0.
                    do {
                        setlen(poly, 9);
                    } while (0);
                    dividend = value << 8;
                    ratio = ~high + 1 + value;
                    ratio = dividend / ratio;
                    *(s32 *)&poly->r0 = D_801B4960->unk8C | FUNC_80195F20_CODE_GT3;
                    poly->v1 = 0;
                    high = points[FUNC_80195F20_ROW * 2];
                    product = high * ratio;
                    if (product < 0) {
                        product += 255;
                    }
                    high = product >> 8;
                    poly->u1 = D_801B4960->unk90.wordArray[0] + high;
                    high = ~points[FUNC_80195F20_ROW] + 1;
                    product = high * ratio;
                    if (product < 0) {
                        product += 255;
                    }
                    high = product >> 8;
                    poly->y1 = D_801B4960->unk6C - high;
                    high = points[0];
                    product = high * ratio;
                    if (product < 0) {
                        product += 255;
                    }
                    high = product >> 8;
                    poly->x1 = D_801B4960->unk68 + high;
                    D_801B4960->unkF0.fields.unk4 = 256 - ratio;
                    func_80191DC4();
                    ratio = ~low + 1 + value;
                    ratio = dividend / ratio;
                    *(s32 *)&poly->r1 = D_801B4960->unkF0.fields.unkC.word;
                    poly->v2 = 0;
                    high = points[FUNC_80195F20_ROW * 2 + 1];
                    product = high * ratio;
                    if (product < 0) {
                        product += 255;
                    }
                    high = product >> 8;
                    poly->u2 = D_801B4960->unk90.wordArray[0] + high;
                    high = ~points[FUNC_80195F20_ROW + 1] + 1;
                    product = high * ratio;
                    if (product < 0) {
                        product += 255;
                    }
                    high = product >> 8;
                    poly->y2 = D_801B4960->unk6C - high;
                    high = points[1];
                    product = high * ratio;
                    if (product < 0) {
                        product += 255;
                    }
                    high = product >> 8;
                    poly->x2 = D_801B4960->unk68 + high;
                    D_801B4960->unkF0.fields.unk4 = 256 - ratio;
                    func_80191DC4();
                    *(s32 *)&poly->r2 = D_801B4960->unkF0.fields.unkC.word;
                    poly->v0 = D_801B4960->unk90.wordArray[1];
                    poly->u0 = D_801B4960->unk90.wordArray[0];
                    poly->y0 = D_801B4960->unk6C;
                    poly->x0 = D_801B4960->unk68;
                    goto triangle_done;
                }
            }
        }
triangle_done:
        packet = poly;
        prim = (POLY_GT4 *)((POLY_GT3 *)packet + 1);
        AddPrim(&D_801B4964->unk4C[2], packet);
        goto next;
quad_done:
        packet = prim;
        prim = (POLY_GT4 *)packet + 1;
        AddPrim(&D_801B4964->unk4C[2], packet);
next:
        points++;
    }
    D_801B4968->unk7C = (s32)prim;
}
#else
INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80195F20);
#endif

void func_80196F0C(void) {
}

void func_80196F14(void) {
}

void func_80196F1C(void) {
}

void func_80196F24(void) {
}

void func_80196F2C(void) {
    D_801B497C->unk18.bytes[0] = 0;
    D_801B497C->unk48 = 0;
    func_80191188(4);
    D_801B4980++;
}

#ifdef NON_MATCHING
void func_80196F70(void) {
    POLY_F4 *poly;
    DR_MODE *mode;
    s32 depth = 0;
    s32 red;
    s32 green;
    s32 blue;
    u32 colour;

    if (D_801B497C->unkDE & 0x60) {
        depth = D_801B497C->unkB8[2].word;
    }
    ((func_80197424_view *)D_801B4960)->unkF0.word = getTPage(0, 1, 0, 0);
    red = D_801B497C->unk94.vx;
    green = D_801B497C->unk94.vy;
    blue = D_801B497C->unk94.vz;
    if (red < 0) {
        red = -red;
        ((func_80197424_view *)D_801B4960)->unkF0.word = getTPage(0, 2, 0, 0);
    }
    if (red > 255) {
        red = 255;
    }
    if (green < 0) {
        green = -green;
        ((func_80197424_view *)D_801B4960)->unkF0.word = getTPage(0, 2, 0, 0);
    }
    if (green > 255) {
        green = 255;
    }
    if (blue < 0) {
        blue = -blue;
        ((func_80197424_view *)D_801B4960)->unkF0.word = getTPage(0, 2, 0, 0);
    }
    if (blue > 255) {
        blue = 255;
    }
    poly = (POLY_F4 *)D_801B4968->unk7C;
    setlen(poly, 5);
    colour = red | (green << 8) | (blue << 16);
    if (colour == 0) {
        return;
    }
    *(u32 *)&poly->r0 = colour | 0x2A000000;
    setXYWH(poly, 0, 0, 320, 256);
    addPrim(&D_801B4964->unk4C[depth], poly);
    mode = (DR_MODE *)((POLY_F4 *)PSX_LINK_ADDR(poly) + 1);
    SetDrawMode(mode, 0, 0, ((func_80197424_view *)D_801B4960)->unkF0.word, NULL);
    addPrim(&D_801B4964->unk4C[0], mode);
    D_801B4968->unk7C = (s32)(mode + 1);
}
#else
INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80196F70);
#endif

void func_80197178(void) {
}

void func_80197180(void) {
}

void func_80197188(void) {
}

void func_80197190(void) {
}

void func_80197198(void) {
    D_801B4960->unk48 = 0;
    D_801B4960->unk44.word = 0;
    D_801B4960->unk40 = 0;
    D_801B4960->unk4C = D_801B497C->unkB8[1].ptr;
    func_8019299C();
    func_80197424(NULL);
}

void func_801971E0(void) {
    D_801B4960->unk4C = D_801B497C->unkB8[1].ptr;
    D_801B4960->unk48 = 0;
    D_801B4960->unk44.word = 0;
    D_801B4960->unk40 = 0;
    func_80192A48();
    func_80197424(NULL);
}

void func_80197228(void) {
    s16 *dest;

    D_801B4960->unk4C = D_801B497C->unkB8[1].ptr;
    D_801B4960->unk48 = 0;
    D_801B4960->unk44.word = 0;
    D_801B4960->unk40 = 0;
    func_80192CE8();
    dest = D_801B4960->unk20.half;
    dest[0] = D_801B497C->unk94.vx;
    dest[1] = D_801B497C->unk94.vy;
    dest[2] = D_801B497C->unk94.vz;
    dest[3] = D_801B497C->unkB8[2].half[1];
    func_80197424(dest);
}

void func_801972B0(void) {
    MATRIX *matrix;
    D_801B4960_Struct *unk5C;

    SetRotMatrix(&D_801B4B0C[0].mtx);
    SetTransMatrix(&D_801B4B0C[0].mtx);
    gte_ldv0(&D_801B497C->unk94);
    gte_rt();
    gte_mvlvtr();
    matrix = &D_801B4960->unk20.mtx;
    RotMatrix(&D_801B497C->unk8C, matrix);
    MulMatrix2(&D_801B4B0C[0].mtx, matrix);
    SetRotMatrix(matrix);
    unk5C = D_801B4960;
    unk5C->unk40 = unk5C->unk44.word = unk5C->unk48 = D_801B497C->unkB8[0].word;
    unk5C->unk4C = D_801B497C->unkB8[1].ptr;
    func_80197424(NULL);
}

void func_80197394(void) {
    D_801B497C_Struct *src = D_801B497C;
    SVECTOR *rotation = &D_801B4960->unk90.sv;

    rotation->vx = src->unk8C.vx;
    rotation->vy = src->unk8C.vy;
    rotation->vz = 0;
    func_80192F20(&src->unk94, rotation, src->unk8C.vz * 16, 0);
    D_801B4960->unk48 = 0;
    D_801B4960->unk44.word = 0;
    D_801B4960->unk40 = 0;
    D_801B4960->unk4C = D_801B497C->unkB8[1].ptr;
    func_80197424(NULL);
}

void func_8019741C(void) {
}

#ifdef NON_MATCHING
void func_80197424(s16 *arg0) {
    func_80197424_view *view = (func_80197424_view *)D_801B4960;
    func_80197424_mesh *mesh;
    func_80197424_mesh *mesh0;
    func_80197424_mesh *mesh1;
    func_80197424_vertex *out;
    D_801B497C_Struct *entry;
    SVECTOR *source;
    SVECTOR *from;
    SVECTOR *to;
    SVECTOR *cues;
    SVECTOR *result;
    SVECTOR vert;
    s16 *part;
    s32 count;
    s32 depth;
    s32 flags;
    s32 type;
    s32 mode;
    s32 bias;
    s32 scaleX;
    s32 scaleY;
    s32 scaleZ;

    view->unk60 = (void *)D_801B4968->unk7C;
    view->unk50 = D_801B497C->unk8C.pad | 0xE1000200;
    view->unk54 = D_801B497C->unk94.pad;
    view->unk84 = D_801B497C->unkCC & FUNC_801917B8_MASK_2FFFFFF;
    view->unk8C = view->unk84 & D_801B497C_STRUCT_UNKCC_FLAG_2000000;
    view->unk5C = D_801B4964->unk4C;
    view->unk90 = D_801B497C->unkDE;
    view->unk94 = D_801B497C->unkB8[2].half[0];
    view->unk98 = (u16)D_801B497C->unk9E;
    mesh = (func_80197424_mesh *)D_801B497C->unkD8;
    view->unk68 = mesh;
    view->unk6C = GET_OFFSET(void, mesh, mesh->unk8);
    view->unk74 = GET_OFFSET(SVECTOR, mesh, mesh->unk14);
    view->unk78 = GET_OFFSET(SVECTOR, mesh, mesh->unk1C);
    view->unk7C = (func_80197424_vertex *)D_801B4968->unk74.word;
    view->unk80 = (SVECTOR *)&view->unk7C[mesh->unk18];
    view->unk88 = &view->unk80[mesh->unk20];
    if (view->unk4C != NULL) {
        part = view->unk4C;
        entry = func_801911DC(part[0]);
        mesh0 = (func_80197424_mesh *)func_801916FC(part[1]);
        mesh1 = (func_80197424_mesh *)func_801916FC(part[2]);
        view = (func_80197424_view *)D_801B4960;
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
        view = (func_80197424_view *)D_801B4960;
        result = (SVECTOR *)view->unk7C;
        source = view->unk74;
        view->unk74 = result;
        // Every y is held at arg0[1] or above it, or at arg0[1] or below it.
        for (count = view->unk68->unk18; count > 0; count--, source++, result++) {
            if (arg0[3] & 0x8 ? arg0[1] < source->vy : source->vy < arg0[1]) {
                result->vy = arg0[1];
            } else {
                result->vy = source->vy;
            }
            result->vx = source->vx;
            result->vz = source->vz;
        }
    }
    view = (func_80197424_view *)D_801B4960;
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
        if (!(D_801B497C->unk4C & 0x2)) {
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
    if (D_801B497C->unkE1 != 0) {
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
        view = (func_80197424_view *)D_801B4960;
        part = view->unk6C;
        if (part[1] == -1) {
            break;
        }
        type = part[0];
        view->unk70 = part[1];
        view->unk6C = part + 2;
        view->unk58 = (u8 *)view->unk6C + D_801A1D80[type] * view->unk70;
        if (D_801B497C->unk4C & 0x2) {
            type += 20;
        }
        if (D_801B497C->unk4C & 0x4) {
            type += 40;
        }
        D_801A1C90[type]();
        view = (func_80197424_view *)D_801B4960;
        view->unk6C = view->unk58;
    }
    D_801B4968->unk7C = (s32)view->unk60;
}
#else
INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80197424);
#endif

void func_80197CE0(void) {
}

void func_80197CE8(void) {
}

void func_80197CF0(void) {
}

void func_80197CF8(void) {
}

void func_80197D00(void) {
}

void func_80197D08(void) {
}

void func_80197D10(void) {
}

#ifdef NON_MATCHING
void func_80197D18(void) {
    func_80197424_view *view;
    func_80197424_vertex *verts[3];
    func_80197D18_record *record;
    func_80197D18_prim *poly;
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

    func_801988B4(((func_80197424_view *)D_801B4960)->unk84);
    view = (func_80197424_view *)D_801B4960;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_80197424_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 3; i++) {
            verts[i] = GET_OFFSET(func_80197424_vertex, view->unk7C, record->unkC[i]);
            xy[i] = verts[i]->unk0;
        }
        poly->unk10 = xy[0];
        poly->unk18 = xy[1];
        poly->unk20 = xy[2];
        if (!bothSides) {
            gte_ldsxy3(xy[0], xy[1], xy[2]);
            gte_nclip();
            gte_stopz(&clip);
            if (clip < 0) {
                continue;
            }
        }
        flags = verts[0]->unk4.word | verts[1]->unk4.word | verts[2]->unk4.word;
        if ((flags >> 16) & FUNC_80197424_CLIP_MASK) {
            continue;
        }
        depth = ((verts[0]->unk4.word + verts[1]->unk4.word + verts[2]->unk4.word) & 0xFFFF) / 3;
        ot = &table[(depth & 0x3FFC) >> 2];
        setlen(poly, 8);
        poly->unk4 = view->unk50;
        poly->unk8 = 0;
        colour = record->unk0[0] | 0x30000000 | view->unk8C;
        gte_ldrgb(&colour);
        gte_nccs();
        gte_strgb(&poly->unkC);
        gte_ldrgb(&record->unk0[1]);
        gte_nccs();
        gte_strgb(&poly->unk14);
        gte_ldrgb(&record->unk0[2]);
        gte_nccs();
        gte_strgb(&poly->unk1C);
        addPrim(ot, poly);
        poly = (func_80197D18_prim *)PSX_LINK_ADDR(poly) + 1;
    } while (record++, --count > 0);
    view->unk60 = poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80197D18);
#endif

void func_80197EDC(void) {
}

#ifdef NON_MATCHING
void func_80197EE4(void) {
    func_80197424_view *view;
    func_80197424_vertex *verts[3];
    func_80197EE4_record *record;
    POLY_GT3 *poly;
    u32 *ot;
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

    func_801988B4(((func_80197424_view *)D_801B4960)->unk84);
    view = (func_80197424_view *)D_801B4960;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    bothSides = view->unk90 & FUNC_80197424_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 3; i++) {
            verts[i] = GET_OFFSET(func_80197424_vertex, view->unk7C, record->unk12[i]);
        }
        *(s32 *)&poly->x0 = verts[0]->unk0;
        *(s32 *)&poly->x1 = verts[1]->unk0;
        *(s32 *)&poly->x2 = verts[2]->unk0;
        if (!bothSides) {
            gte_ldsxy3(verts[0]->unk0, verts[1]->unk0, verts[2]->unk0);
            gte_nclip();
            gte_stopz(&clip);
            if (clip < 0) {
                continue;
            }
        }
        flags = verts[0]->unk4.word | verts[1]->unk4.word | verts[2]->unk4.word;
        if ((flags >> 16) & FUNC_80197424_CLIP_MASK) {
            continue;
        }
        depth = ((verts[0]->unk4.word + verts[1]->unk4.word + verts[2]->unk4.word) & 0xFFFF) / 3;
        ot = &view->unk5C[(depth & 0x3FFC) >> 2];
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
INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80197EE4);
#endif

void func_801980D8(void) {
}

void func_801980E0(void) {
}

void func_801980E8(void) {
}

void func_801980F0(void) {
}

void func_801980F8(void) {
}

void func_80198100(void) {
}

void func_80198108(void) {
}

#ifdef NON_MATCHING
void func_80198110(void) {
    func_80197424_view *view;
    func_80197424_vertex *verts[4];
    func_80198110_record *record;
    func_80198110_prim *poly;
    u32 *ot;
    s32 xy[4];
    u32 *table;
    s32 bothSides;
    s32 count;
    s32 clip;
    s32 flags;
    s32 depth;
    u32 colour;
    u32 page;
    s32 i;

    func_801988B4(((func_80197424_view *)D_801B4960)->unk84);
    view = (func_80197424_view *)D_801B4960;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_80197424_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 4; i++) {
            verts[i] = GET_OFFSET(func_80197424_vertex, view->unk7C, record->unk10[i]);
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
        if ((flags >> 16) & FUNC_80197424_CLIP_MASK) {
            continue;
        }
        depth = verts[0]->unk4.word + verts[1]->unk4.word + verts[2]->unk4.word + verts[3]->unk4.word;
        ot = &table[((depth >> 2) & 0x3FFC) >> 2];
        setlen(poly, 10);
        poly->unk8 = 0;
        colour = record->unk0[0] | 0x38000000 | view->unk8C;
        gte_ldrgb(&colour);
        page = view->unk50;
        gte_nccs();
        poly->unk4 = page;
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
        poly = (func_80198110_prim *)PSX_LINK_ADDR(poly) + 1;
    } while (record++, --count > 0);
    view->unk60 = poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80198110);
#endif

#ifdef NON_MATCHING
void func_801982F0(void) {
    func_80197424_view *view;
    func_80197424_vertex *verts[4];
    func_801982F0_record *record;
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

    func_801988B4(((func_80197424_view *)D_801B4960)->unk84);
    view = (func_80197424_view *)D_801B4960;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_80197424_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 4; i++) {
            verts[i] = GET_OFFSET(func_80197424_vertex, view->unk7C, record->unkC[i]);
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
        if ((flags >> 16) & FUNC_80197424_CLIP_MASK) {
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
INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801982F0);
#endif

#ifdef NON_MATCHING
void func_801984D4(void) {
    func_80197424_view *view;
    func_80197424_vertex *verts[4];
    func_801984D4_record *record;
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

    func_801988B4(((func_80197424_view *)D_801B4960)->unk84);
    view = (func_80197424_view *)D_801B4960;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_80197424_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 4; i++) {
            verts[i] = GET_OFFSET(func_80197424_vertex, view->unk7C, record->unk18[i]);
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
        if ((flags >> 16) & FUNC_80197424_CLIP_MASK) {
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
INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801984D4);
#endif

void func_80198700(void) {
}

#ifdef NON_MATCHING
void func_80198708(void) {
    func_80197424_view *view = (func_80197424_view *)D_801B4960;
    func_80197424_vertex *verts[3];
    func_80197EE4_record *record;
    POLY_GT3 *poly;
    u32 *ot;
    s32 xy[3];
    u16 uv[3];
    u32 colours[3];
    u32 *table;
    s32 count;
    s32 clip;
    s32 depth;
    u16 clut;
    s32 i;

    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 3; i++) {
            verts[i] = GET_OFFSET(func_80197424_vertex, view->unk7C, record->unk12[i]);
        }
        if (verts[0]->unk4.half.unk2 & verts[1]->unk4.half.unk2 & verts[2]->unk4.half.unk2) {
            continue;
        }
        for (i = 0; i < 3; i++) {
            xy[i] = verts[i]->unk0;
        }
        *(s32 *)&poly->x0 = xy[0];
        *(s32 *)&poly->x1 = xy[1];
        *(s32 *)&poly->x2 = xy[2];
        gte_ldsxy3(xy[0], xy[1], xy[2]);
        gte_nclip();
        gte_stopz(&clip);
        if (clip < 0) {
            continue;
        }
        depth = ((u16)verts[0]->unk4.half.unk0 + (u16)verts[1]->unk4.half.unk0 + (u16)verts[2]->unk4.half.unk0) / 3;
        ot = &table[(depth & 0x3FFC) >> 2];
        setlen(poly, 9);
        poly->tpage = view->unk50 | record->unk1A;
        clut = record->unk18 + view->unk54;
        uv[0] = record->unkC[0];
        poly->clut = clut;
        *(u16 *)&poly->u0 = uv[0];
        for (i = 1; i < 3; i++) {
            uv[i] = record->unkC[i];
        }
        *(u16 *)&poly->u1 = uv[1];
        *(u16 *)&poly->u2 = uv[2];
        for (i = 0; i < 3; i++) {
            colours[i] = record->unk0[i];
        }
        *(u32 *)&poly->r0 = colours[0] | 0x34000000;
        *(u32 *)&poly->r1 = colours[1];
        *(u32 *)&poly->r2 = colours[2];
        addPrim(ot, poly);
        poly = (POLY_GT3 *)PSX_LINK_ADDR(poly) + 1;
    } while (record++, --count > 0);
    view->unk60 = poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80198708);
#endif

void func_8019888C(void) {
}

void func_80198894(void) {
}

void func_8019889C(void) {
}

void func_801988A4(void) {
}

void func_801988AC(void) {
}

void func_801988B4(u32 arg0) {
    func_80198C58_view *view = (func_80198C58_view *)D_801B4960;
    func_80198C58_view *vectorView; // reusing view for the last block swaps two registers and breaks the match

    view->unkC0[1].wordArray[0] = ONE;
    view->unkC0[1].wordArray[1] = ONE << 16;
    view->unkC0[1].wordArray[2] = 0;
    view->unkC0[1].wordArray[3] = ONE;
    view->unkC0[1].wordArray[4] = 0;
    SetLightMatrix(&view->unkC0[1].mtx);
    view = (func_80198C58_view *)D_801B4960;
    view->unkC0[1].wordArray[0] = (arg0 & 0xFF) << 5;
    view->unkC0[1].wordArray[1] = (arg0 & 0xFF00) << 13;
    view->unkC0[1].wordArray[3] = ((arg0 >> 16) & 0xFF) << 5;
    SetColorMatrix(&view->unkC0[1].mtx);
    SetBackColor(0, 0, 0);
    vectorView = (func_80198C58_view *)D_801B4960;
    vectorView->unkC0[1].wordArray[0] = (ONE << 16) | ONE;
    vectorView->unkC0[1].wordArray[1] = ONE;
    gte_ldv0(&vectorView->unkC0[1]);
}

void func_80198974(void) {
}

void func_8019897C(void) {
}

void func_80198984(void) {
}

void func_8019898C(void) {
}

void func_80198994(void) {
}

void func_8019899C(void) {
}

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

void func_801989CC(void) {
}

void func_801989D4(void) {
}

void func_801989DC(void) {
}

void func_801989E4(void) {
}

void func_801989EC(void) {
    D_801B54CC_Struct *matrices = D_801B54CC; // indexing the array directly swaps two registers and breaks the match

    SetRotMatrix(&matrices[D_801B497C->unkDE & D_801B497C_STRUCT_UNKDE_MASK_3].mtx);
}

void func_80198A28(void) {
    D_801B54CC_Struct *src = D_801B54CC;
    D_801B54CC_Struct *dst;
    s32 i;

    // The match needs the index added in its own statement; &matrices[...] as in func_801989EC reorders the loads.
    src += D_801B497C->unkDE & D_801B497C_STRUCT_UNKDE_MASK_3;
    dst = &D_801B4960->unkD0;
    /**
     * Copies the rotation a word at a time, without the translation. The match needs i to count bytes:
     * indexing an s32 array, in a union or through s32 pointers, makes gcc walk two pointers instead.
     */
    for (i = 0; i < FUNC_80198A28_SIZE; i += sizeof(s32)) {
        *(s32 *)&dst->bytes[i] = *(s32 *)&src->bytes[i];
    }
    D_801B4960->unkF0.vec.vx = D_801B4960->unkF0.vec.vy = D_801B4960->unkF0.vec.vz = D_801B497C->unkB8[0].word << 4;
    ScaleMatrix(&dst->mtx, &D_801B4960->unkF0.vec);
    SetRotMatrix(&dst->mtx);
}

void func_80198AD0(void) {
}

void func_80198AD8(void) {
}

void func_80198AE0(void) {
}

void func_80198AE8(void) {
    func_80198C58_view *view = (func_80198C58_view *)D_801B4960;
    D_801B4B0C_Struct *entry = func_801913B4(D_801B497C->unk9C);
    D_801B4960_Struct_Unk20 *unkC0 = &view->unkC0[0];
    // Using view here breaks the match: D_801B4960 has to be read again after the call.
    MATRIX *matrix = &((func_80198C58_view *)D_801B4960)->unkC0[1].mtx;

    unkC0->parts.unk10.vx = D_801B497C->unk8C.vx << 4;
    unkC0->parts.unk10.vy = D_801B497C->unk8C.vy << 4;
    unkC0->parts.unk10.vz = ONE;
    unkC0->parts.unk0.vx = 0x400;
    unkC0->parts.unk0.vy = 0;
    unkC0->parts.unk0.vz = D_801B497C->unk8C.vz;
    RotMatrix(&unkC0->parts.unk0, matrix);
    MulMatrix2(&entry->mtx, matrix);
    ScaleMatrix(matrix, &unkC0->parts.unk10);
    SetRotMatrix(matrix);
}

void func_80198BA4(void) {
    D_801B4960_Struct *unk5C = D_801B4960;
    D_801B4B0C_Struct *entry = func_801913B4(D_801B497C->unk9C);
    D_801B4960_Struct_Unk20 *unk20 = &unk5C->unk20;
    MATRIX *matrix;

    unk20->parts.unk10.vx = D_801B497C->unk8C.vx << 4;
    unk20->parts.unk10.vy = D_801B497C->unk8C.vx << 4;
    unk20->parts.unk10.vz = ONE;
    unk20->parts.unk0.vx = 0;
    unk20->parts.unk0.vy = D_801B497C->unk8C.vy;
    unk20->parts.unk0.vz = D_801B497C->unk8C.vz;
    matrix = func_80191440(&unk20->parts.unk0, 1);
    MulMatrix2(&entry->mtx, matrix);
    ScaleMatrix(matrix, &unk20->parts.unk10);
    SetRotMatrix(matrix);
}

void func_80198C58(void) {
    func_80198C58_view *view = (func_80198C58_view *)D_801B4960;
    D_801B4960_Struct_Unk20 *unkC0 = &view->unkC0[0];
    MATRIX *matrix;
    // Holds the matrix pointer too: the match needs one variable for the scale values and the pointer.
    s32 value;

    value = D_801B497C->unk8C.vx << 4;
    unkC0->parts.unk10.vx = value;
    value = D_801B497C->unk8C.vy << 4;
    unkC0->parts.unk10.vy = value;
    unkC0->parts.unk10.vz = ONE;
    unkC0->parts.unk0.vx = 0;
    unkC0->parts.unk0.vy = 0;
    unkC0->parts.unk0.vz = D_801B497C->unk8C.vz;
    matrix = &view->unkC0[1].mtx;
    value = (s32)&D_801B54CC[D_801B497C->unkDE & D_801B497C_STRUCT_UNKDE_MASK_3];
    RotMatrix(&unkC0->parts.unk0, matrix);
    MulMatrix2((MATRIX *)value, matrix);
    ScaleMatrix(matrix, &unkC0->parts.unk10);
    SetRotMatrix(matrix);
}

void func_80198D10(void) {
    D_801B497C_Struct_UnkD0 *entry;
    D_801B4B0C_Struct *matrix;
    s32 value; // The match needs one variable for all of its values, the D_801A1D94 index too.

    if (D_801B4964->unk45 == 0) {
        value = D_801B497C->unkCA;
        if (value >= 0) {
            D_801B497C->unkDC -= value;
            if (D_801B497C->unkDC <= 0) {
                entry = D_801B497C->unkD0;
                value = entry->unk0;
                D_801B497C->unkD8 = GET_OFFSET(s32, D_801B497C->unkE4, value);
                D_801B497C->unkDC += entry->unk4;
                value = entry->unk6;
                if (value != 0) {
                    if (value == 1) {
                        D_801B497C->unk1C = 0;
                        func_801910EC(D_801B4964->unk42);
                        D_801B4960->unk0--;
                        return;
                    }
                    if (value == 2) {
                        entry = D_801B497C->unkD4 - 1;
                    }
                }
                D_801B497C->unkD0 = entry + 1;
            }
        }
    }
    matrix = func_801913B4(D_801B497C->unk9C);
    SetRotMatrix(&matrix->mtx);
    SetTransMatrix(&matrix->mtx);
    gte_ldv0(&D_801B497C->unk94);
    gte_rt();
    gte_mvlvtr();
    value = D_801B497C->unk1E;
    D_801A1D94[value]();
    D_801B4960->unk90.words.unk0 = D_801B497C->unkD8;
    D_801B4960->unk90.words.unk4 = D_801B497C->unk8C.pad;
    D_801B4960->unk90.words.unk8 = D_801B497C->unkCC;
    D_801B4960->unk90.words.unkC = D_801B497C->unk94.pad;
    func_80198EEC();
}

#ifdef NON_MATCHING
void func_80198EEC(void) {
    func_80198EEC_view *view = (func_80198EEC_view *)D_801B4960;
    SVECTOR *corners = view->unkE0.corners;
    s32 *words = D_801B4960->unk90.words.unk0;
    POLY_FT4 *poly = (POLY_FT4 *)D_801B4968->unk7C;
    // The original writes the colours and texture coordinates through a pointer of its own.
    POLY_FT4 *attributes = poly;
    func_80198EEC_record *record;
    s32 count;
    s32 colour;
    s32 width;
    s32 height;
    s32 scaled;
    s32 left;
    s32 top;
    s32 depth;
    s32 tpage;

    count = *words++;
    record = (func_80198EEC_record *)words;
    corners[0].vz = corners[1].vz = corners[2].vz = corners[3].vz = 0;
    // The original's loop ends on 0, so a count below 0 wouldn't stop it either.
    for (; count != 0; count--, record++) {
        if (record->unk10 == 128 || (D_801B497C->unkDE & 0x8)) {
            colour = D_801B4960->unk90.words.unk8;
        } else {
            colour = (record->unk10 << 16) | (record->unk10 << 8) | record->unk10;
            colour |= D_801B497C->unkCC & D_801B497C_STRUCT_UNKCC_FLAG_2000000;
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
        addPrim(&D_801B4964->unk4C[depth], poly);
        poly = (POLY_FT4 *)PSX_LINK_ADDR(poly);
        tpage = D_801B497C->unkDE & 0x4 ? D_801B4960->unk90.words.unk4 : record->unk12;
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
    D_801B4968->unk7C = (s32)poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80198EEC);
#endif

void func_80199250(void) {
}

void func_80199258(void) {
}

void func_80199260(void) {
    s32 count = D_801B4980[1];
    D_801B497C_Struct_UnkB8_Struct *block;
    D_801B4960_Struct_Unk44 *record;

    block = func_80191604(count * sizeof(D_801B4960_Struct_Unk44) + sizeof(D_801B497C_Struct_UnkB8_Struct));
    D_801B497C->unkB8[0].structPtr = block;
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
    D_801B4980 += 2;
}

void func_8019930C(void) {
    D_801B497C_Struct *source;
    D_801B497C_Struct_UnkB8_Struct *block;
    D_801B4960_Struct_Unk44 *record;
    D_801B4960_Struct_Unk44_Words *words;
    s32 index; // The match needs this reused as the byte counter of the loop that clears words.
    s32 value; // The match needs one variable for both of the script's halfwords.
    s32 color;

    if (D_801B4964->unk4A & D_801B4964_STRUCT_UNK4A_FLAG_1000) {
        value = D_801B4980[1];
        source = func_801911DC(value);
        if (source == D_801B4968->unk90) {
            goto end; // Repeating the last statement here and returning breaks the match.
        }
        D_801B4980++;
    } else {
        source = D_801B497C;
    }
    block = source->unkB8[0].structPtr;
    index = block->unk2;
    block->unk2 = index + 1;
    index %= block->unk0;
    block->unk8 = source->unk18.bytes[0];
    // The match needs the byte offset added first; indexing unk10 adds the header size to the index instead.
    record = GET_OFFSET(D_801B497C_Struct_UnkB8_Struct, block, index * sizeof(D_801B4960_Struct_Unk44))->unk10;
    record->unk0 = 1;
    record->unk2 = 0;
    value = D_801B4980[1];
    record->unk4 = GET_OFFSET(s16, D_801B4980, value);
    D_801B4960->unk20.words.unk18 = 0;
    D_801B4960->unk20.words.unk1C = 0;
    // The match needs index to count bytes; indexing the words makes gcc count down by one instead of four.
    words = &record->unk10.wordArrays.unk10;
    for (index = 0; index < (s32)sizeof(*words); index += sizeof(s32)) {
        *(s32 *)&words->bytes[index] = 0;
    }
    record->unk10.words.unk4.words[0] = D_801B497C->unk94.vx << 8;
    record->unk10.words.unk4.words[1] = D_801B497C->unk94.vy << 8;
    record->unk10.words.unk4.words[2] = D_801B497C->unk94.vz << 8;
    record->unk40 = source->unk8C.pad;
    record->unk48 = source->unk94.pad;
    // The match needs unkCC read in its own statement, before the two stores.
    color = source->unkCC;
    record->unk3C.word = 0;
    record->unk37 = 1;
    record->unk38.word =
        color & (D_801B497C_STRUCT_UNKCC_FLAG_2000000 | D_801B497C_STRUCT_UNKCC_MASK_FFFFFF);
end:
    D_801B4980 += 2;
}

void func_801994C4(void) {
    D_801B497C_Struct_UnkB8_Struct *block;
    D_801B4960_Struct_Unk44 *record;
    D_801B497C_Struct_UnkD0 *entry;
    D_801B54CC_Struct *matrices;
    // Holds two of the record's pointers and the matrix pointer too: the match needs one variable for all of them.
    s32 value;

    D_801B4964->unk3E = 0;
    D_801B4960->unk20.words.unk18 = 0;
    D_801B4960->unk20.words.unk1C = 0;
    D_801B4960->unk20.words.unk4 = D_801B497C->unkC8;
    D_801B4960->unk20.words.unk8 = D_801B497C->unkCA;
    D_801B4960->unk20.words.unk10 = func_801913B4(D_801B497C->unk9C);
    block = D_801B497C->unkB8[0].structPtr;
    record = block->unk10;
    D_801B4960->unk44.ptr = record;
    D_801B4960->unk20.words.unk0 = block->unk0;
    D_801B4960->unk20.words.unk14 = block->unk8;
    for (; D_801B4960->unk20.words.unk0 > 0; record++, D_801B4960->unk44.ptr = record, D_801B4960->unk20.words.unk0--) {
        D_801B4960->unk40 = 0;
        value = (s32)record->unk4;
        if (value != 0) {
            D_801B4980 = (s16 *)value;
            if (D_801B4964->unk45 != 0) {
                value = (s32)record->unk30;
                if (value == 0) {
                    continue;
                }
                D_801A1DC0[record->unk37]();
            } else {
                value = record->unk2;
                if (value > 0) {
                    value -= D_801B4960->unk20.words.unk4;
                    record->unk2 = value;
                } else {
                // The match needs the goto; with a do-while gcc loads the address of D_801A1DD4 before the loop.
                loop:
                    value = *D_801B4980;
                    D_801B4964->unk4A = value;
                    // The match needs the mask in its own statement.
                    value &= D_801B4964_STRUCT_UNK4A_MASK_FF;
                    D_801A1DD4[value]();
                    if (D_801B4964->unk3E == 0) {
                        goto loop;
                    }
                    value = D_801B4964->unk3E - D_801B4960->unk20.words.unk4;
                    record->unk2 += value;
                    D_801B4964->unk3E = 0;
                    record->unk4 = D_801B4980;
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
                D_801A1DC0[record->unk37]();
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
                        value -= D_801B4960->unk20.words.unk8;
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
                value = (s32)&D_801B4960->unk20.words.unk10->mtx;
                SetRotMatrix((MATRIX *)value);
                SetTransMatrix((MATRIX *)value);
                gte_ldv0(&D_801B4960->unkA0.sv);
                gte_rt();
                gte_mvlvtr();
                value = record->unk10.unk0.words[0] >> 4;
                D_801B4960->unkA0.words[1] = D_801B4960->unkA0.words[3] = D_801B4960->unkA0.words[4] = 0;
                D_801B4960->unkA0.words[0] = D_801B4960->unkA0.words[2] = value;
                SetRotMatrix(&D_801B4960->unkA0.mtx);
                if (D_801B4960->unk40 != 0) {
                    // The match needs this local; without it gcc adds the element's offset to the symbol.
                    matrices = D_801B54CC;
                    SetMulRotMatrix(&matrices[1].mtx);
                }
                D_801B4960->unk90.words.unk0 = record->unk30;
                D_801B4960->unk90.words.unk4 = record->unk40;
                D_801B4960->unk90.words.unk8 = record->unk38.word;
                D_801B4960->unk90.words.unkC = record->unk48;
                func_80198EEC();
            }
        }
    }
}

void func_80199970(void) {
    D_801B4960_Struct_Unk44 *unk44;

    unk44 = D_801B4960->unk44.ptr;
    D_801B4960->unkA0.sv.vx = (unk44->unk10.words.unk4.words[0] >> 8) - D_801B4960->unk20.words.unk18;
    D_801B4960->unkA0.sv.vy = unk44->unk10.words.unk4.words[1] >> 8;
    D_801B4960->unkA0.sv.vz = (unk44->unk10.words.unk4.words[2] >> 8) - D_801B4960->unk20.words.unk1C;
}

void func_801999C0(void) {
    D_801B4960_Struct_Unk44 *unk44 = D_801B4960->unk44.ptr;
    s32 angle = (unk44->unk10.words.unk4.words[2] >> 4) & 0xFFF;
    s32 radius = unk44->unk10.words.unk4.words[0] >> 4;
    s32 z = (rcos(angle) * radius) >> 16;
    s32 x = (rsin(angle) * radius) >> 16;

    D_801B4960->unkA0.sv.vx = unk44->unk42[0] + x - D_801B4960->unk20.words.unk18;
    D_801B4960->unkA0.sv.vy = unk44->unk42[1] + (unk44->unk10.words.unk4.words[1] >> 8);
    D_801B4960->unkA0.sv.vz = unk44->unk42[2] + z - D_801B4960->unk20.words.unk1C;
}

void func_80199A84(void) {
    D_801B4960_Struct_Unk44 *unk44 = D_801B4960->unk44.ptr;
    D_801B497C_Struct *entry = func_801911DC(D_801B497C->unkB0.parts.unk6);
    s32 angle = (unk44->unk10.words.unk4.words[1] >> 4) & 0xFFF;
    // Holds the z offset first and the radius later: the match needs one variable for both.
    s32 value = (rsin(angle) * entry->unk94.vz) >> 12;
    s32 x;
    s32 y;

    D_801B4960->unkA0.sv.vz = unk44->unk42[2] + value;
    value = rcos(angle) * entry->unk94.vz;
    angle = (unk44->unk10.words.unk4.words[2] >> 4) & 0xFFF;
    x = (value * entry->unk94.vx / entry->unk94.vz) >> 4;
    x = (rcos(angle) * x) >> 20;
    D_801B4960->unkA0.sv.vx = unk44->unk42[0] + x - D_801B4960->unk20.words.unk18;
    y = (value * entry->unk94.vy / entry->unk94.vz) >> 4;
    y = (rsin(angle) * y) >> 20;
    D_801B4960->unkA0.sv.vy = unk44->unk42[1] + y - D_801B4960->unk20.words.unk1C;
}

void func_80199C38(void) {
    D_801B4960_Struct_Unk44 *unk44;

    unk44 = D_801B4960->unk44.ptr;
    unk44->unk0 = 0;
    D_801B4980 = NULL;
    D_801B4964->unk3E = D_801B4960->unk20.half[2];
    unk44->unk30 = NULL;
    unk44->unk8 = NULL;
}

void func_80199C70(void) {
    D_801B4964->unk3E = (D_801B4964->unk4A >> 8) << 7;
    D_801B4980++;
}

void func_80199C9C(void) {

    D_801B4980 = (s16 *)((u8 *)D_801B4980 + D_801B4980[1]);
}

void func_80199CBC(void) {
    s32 value = D_801B4964->unk4A >> 8;
    D_801B4960_Struct_Unk44 *unk44 = D_801B4960->unk44.ptr;

    unk44->unk2 += func_80191674(value) << 7;
    D_801B4980++;
}

void func_80199D20(void) {
    s16 flags = D_801B4964->unk4A;
    D_801B4960_Struct_Unk44 *unk44 = D_801B4960->unk44.ptr;
    // Holds the flag bits first and each source value later: the match needs one variable for both.
    s32 value = flags & (D_801B4964_STRUCT_UNK4A_FLAG_100 | D_801B4964_STRUCT_UNK4A_FLAG_200);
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
        if (value == D_801B4964_STRUCT_UNK4A_FLAG_100) {
            dst = unk44->unk10.halfArrays.unk10.bytes;
        } else {
            dst = unk44->unk10.halfArrays.unk18.bytes;
        }
        size = sizeof(s16);
        shift = 0;
    }
    // The match needs the limit in a local.
    limit = size * FUNC_80199D20_COUNT;
    src = &D_801B4980[1];
    for (i = 0; i < limit; i += size) {
        if (flags < 0) {
            value = *src;
            if (value != D_801B4980_VALUE_7654) {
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
    D_801B4980 = src;
}

void func_80199DE4(void) {
    s16 flags = D_801B4964->unk4A;
    D_801B4960_Struct_Unk44 *unk44 = D_801B4960->unk44.ptr;
    s32 bits = flags & (D_801B4964_STRUCT_UNK4A_FLAG_100 | D_801B4964_STRUCT_UNK4A_FLAG_200);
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
        if (bits == D_801B4964_STRUCT_UNK4A_FLAG_100) {
            dst = unk44->unk10.halfArrays.unk10.bytes;
        } else {
            dst = unk44->unk10.halfArrays.unk18.bytes;
        }
        size = sizeof(s16);
        shift = 0;
    }
    // The match needs the limit in a local.
    limit = size * FUNC_80199DE4_COUNT;
    src = &D_801B4980[1];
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
    D_801B4980 = src;
}

void func_80199F1C(void) {
    s32 i;
    s16 *src = &D_801B4980[1];
    u8 *dst = D_801B4960->unk44.ptr->unk10.unk0.bytes;
    s16 flags = D_801B4964->unk4A;
    s32 value;

    for (i = 0; i < 16; i += sizeof(s32)) {
        if (flags < 0) {
            value = *src;
            if (value != D_801B4980_VALUE_7654) {
                *(s32 *)&dst[i] += value << 8;
            }
            src++;
        }
        flags <<= 1;
    }
    D_801B4980 = src;
}

void func_80199F98(void) {
    D_801B4960_Struct_Unk44 *unk44 = D_801B4960->unk44.ptr;

    unk44->unk42[0] = 0;
    unk44->unk42[1] = 0;
    unk44->unk42[2] = 0;
    D_801A1DC0[unk44->unk37]();
    unk44->unk42[0] = D_801B4960->unkA0.sv.vx + D_801B4960->unk20.words.unk18;
    unk44->unk42[1] = D_801B4960->unkA0.sv.vy;
    unk44->unk42[2] = D_801B4960->unkA0.sv.vz + D_801B4960->unk20.words.unk1C;
    D_801B4980++;
}

void func_8019A040(void) {
    D_801B4960->unk44.ptr->unk37 = 2;
    D_801B4980++;
}

void func_8019A070(void) {
    D_801B4960->unk44.ptr->unk37 = 3;
    D_801B497C->unkB0.parts.unk6 = D_801B4980[1];
    D_801B4980 += 2;
}

void func_8019A0A8(void) {
    s32 value = D_801B4964->unk4A;
    D_801B4960_Struct_Unk44 *unk44 = D_801B4960->unk44.ptr;
    D_801B497C_Struct_UnkD0 *record;
    s32 *table;
    // The match needs this local; without it gcc drops the mask.
    s32 low = (value & 0xFF) - 7;

    unk44->unk4A = low;
    // The match needs the pointer to pass through the local that holds the parameter and the offset.
    value = (s32)func_80191768(value >> 8);
    record = (D_801B497C_Struct_UnkD0 *)value;
    // The match needs the table read before the stores.
    table = D_801B4960->unkF0.fields.unkC.wordPtr;
    unk44->unk8 = record;
    unk44->unkC = record;
    unk44->unk4C = table;
    value = record->unk0;
    unk44->unk30 = GET_OFFSET(s32, D_801B4960->unkF0.fields.unkC.wordPtr, value);
    unk44->unk34 = D_801B497C->unkCA;
    D_801B4980++;
}

void func_8019A148(void) {
    D_801B4960_Struct_Unk44 *unk44 = D_801B4960->unk44.ptr;
    s32 value;

    unk44->unk38.bytes[0] = D_801B4964->unk4A >> 8;
    // The match needs the cast and the local assigned twice; otherwise gcc makes the shift unsigned.
    value = (u16)D_801B4980[1];
    unk44->unk38.bytes[1] = value;
    value >>= 8;
    unk44->unk38.bytes[2] = value;
    D_801B4980 += 2;
}

void func_8019A19C(void) {
    D_801B4960_Struct_Unk44 *unk44 = D_801B4960->unk44.ptr;
    s32 value;

    unk44->unk3C.bytes[0] = D_801B4964->unk4A >> 8;
    // The match needs the cast and the local assigned twice; otherwise gcc makes the shift unsigned.
    value = (u16)D_801B4980[1];
    unk44->unk3C.bytes[1] = value;
    value >>= 8;
    unk44->unk3C.bytes[2] = value;
    D_801B4980 += 2;
}

void func_8019A1F0(void) {
    D_801B4960_Struct_Unk44 *unk44 = D_801B4960->unk44.ptr;
    // The match needs the cast; without it gcc loads the value sign-extended.
    D_801B497C_Struct *target = func_801911DC((u16)D_801B4980[1]);

    unk44->unk10.words.unk4.words[2] =
        func_80192194(unk44->unk10.words.unk4.words[0], unk44->unk10.words.unk4.words[2], target->unk94.vx << 8,
                      target->unk94.vz << 8)
        << 4;
    D_801B4980 += 2;
}

void func_8019A268(void) {
    s32 value;

    value = func_80191674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801B4980[1] < value) {
        D_801B4980 += 3;
    } else {
        // The offset is in bytes.
        value = D_801B4980[2];
        D_801B4980 = (s16 *)((u8 *)D_801B4980 + value);
    }
}

void func_8019A2C4(void) {
    s32 value = D_801B4964->unk4A >> 8;
    D_801B4960_Struct_Unk44 *unk44 = D_801B4960->unk44.ptr;
    D_801B497C_Struct_UnkD0 *record;

    if (value & (D_801B4964_STRUCT_UNK4A_FLAG_8000 >> 8)) {
        value = func_801916CC(value & (D_801B4964_STRUCT_UNK4A_MASK_7F00 >> 8));
    }
    record = &unk44->unkC[value];
    unk44->unk8 = record;
    // The match needs the offset in the same local as the index.
    value = record->unk0;
    unk44->unk30 = GET_OFFSET(s32, unk44->unk4C, value);
    unk44->unk34 = record->unk4;
    D_801B4980++;
}

void func_8019A358(void) {
    D_801B4960->unk44.ptr->unk34 = 0x7F80;
    D_801B4980++;
}

void func_8019A380(void) {
    s16 *src = &func_801911DC(D_801B4980[1])->unk94.vx;
    s32 *dst = D_801B4960->unk44.ptr->unk10.words.unk4.words;
    s16 flags = D_801B4964->unk4A << 1;
    s32 i;

    // The match needs flags shifted in the loop header; at the end of the body it lands before the pointer steps.
    for (i = 0; i < FUNC_8019A380_COUNT; i++, flags <<= 1) {
        if (flags < 0 && src[i] != 0) {
            dst[i] += func_80191674(src[i]) << 8;
        }
    }
    D_801B4980 += 2;
}

void func_8019A450(void) {
    s32 value = D_801B4964->unk4A >> 8;
    D_801B4960_Struct_Unk44 *unk44 = D_801B4960->unk44.ptr;

    func_80191B14(value);
    unk44->unk40 = D_801B4960->unkF0.fields.unkC.word;
    unk44->unk48 = func_80191B8C(value);
    D_801B4980++;
}

void func_8019A4D0(void) {
    D_801B4960_Struct_Unk44 *unk44 = D_801B4960->unk44.ptr;
    D_801B497C_Struct *target = func_801911DC(D_801B4980[1]);
    s16 flags = D_801B4964->unk4A;
    s16 *src = &target->unk94.vx;
    D_801B4960_Struct_Unk44_Words *dst;
    s32 i;

    if (flags & D_801B4964_STRUCT_UNK4A_FLAG_8000) {
        dst = &unk44->unk10.unk0;
        src = &target->unk8C.vx;
    } else {
        dst = &unk44->unk10.words.unk4;
        flags <<= 1;
    }
    // The match needs i to count bytes; indexing dst->words makes gcc walk two pointers.
    for (i = 0; i < FUNC_8019A4D0_SIZE; i += sizeof(s32)) {
        if (flags < 0) {
            *(s32 *)&dst->bytes[i] = *src << 8;
        }
        src++;
        flags <<= 1;
    }
    D_801B4980 += 2;
}

void func_8019A590(void) {
    D_801B4960_Struct_Unk44 *unk44 = D_801B4960->unk44.ptr;
    D_801B497C_Struct *target = func_801911DC(D_801B4980[1]);
    s16 *dst = unk44->unk10.halves.unk12;
    s16 flags = D_801B4964->unk4A << 1;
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
    D_801B4980 += 2;
}

void func_8019A624(void) {
}

void func_8019A62C(void) {
    u8 *list; // The match needs the local; indexing D_801B4A0C directly changes the registers.

    D_801B4960->unk0 = 0;
    D_801B4960->unk4 = D_801B4968->unk7C;
    list = D_801B4A0C;
    while (list[D_801B4960->unk0] != D_801B4A0C_VALUE_FF) {
        D_801B4964->unk42 = list[D_801B4960->unk0];
        // The match needs the byte offset added first, here and for unk38; indexing swaps the operands.
        D_801B497C = GET_OFFSET(D_801B497C_Struct, D_801B4968->unk90,
                                D_801B4964->unk42 * sizeof(D_801B497C_Struct));
        D_801B4964->unk4C = GET_OFFSET(u32, D_801B4964->unk38,
                                        (D_801B497C->unk48 & D_801B497C_STRUCT_UNK48_MASK_FFF) * sizeof(u32));
        if (D_801B497C->unk4C & D_801B497C_STRUCT_UNK4C_FLAG_1) {
            D_801B4960->unk4 = D_801B4968->unk7C;
            D_801B4968->unk7C = D_801B4968->unkD8.word | D_801B4968_STRUCT_UNK7C_FLAG_80000000;
            D_801A1E34[D_801B497C->unk1C]();
            D_801B4968->unkD8.word = D_801B4968->unk7C;
            D_801B4968->unk7C = D_801B4960->unk4;
        } else {
            D_801B4968->unk7C |= D_801B4968_STRUCT_UNK7C_FLAG_80000000;
            D_801A1E34[D_801B497C->unk1C]();
        }
        D_801B4960->unk0++;
    }
}

void func_8019A7E4(void) {
    D_801B4980++;
}

void func_8019A7FC(void) {

    D_801B4980 = (s16 *)((u8 *)D_801B4980 + D_801B4980[1]);
}

void func_8019A81C(void) {
    s32 index = D_801B497C->unk44[D_801B4964->unk43]++;
    // The compiled code only matches the original with both values read before the store.
    s16 *next = D_801B4980 + 2;
    s32 value = D_801B4980[1];

    D_801B497C->unk24[D_801B4964->unk43][index] = next;
    // The offset is in bytes.
    D_801B4980 = (s16 *)((u8 *)D_801B4980 + value);
}

void func_8019A884(void) {
    s32 index = --D_801B497C->unk44[D_801B4964->unk43];

    D_801B4980 = D_801B497C->unk24[D_801B4964->unk43][index];
}

void func_8019A8E0(void) {
    s32 value = D_801B4980[1];

    D_801B497C->unk20[D_801B4964->unk4A >> 14] = value;
    D_801B4980 += 2;
}

void func_8019A920(void) {
    D_801B4980 += 2;
}

void func_8019A938(void) {
    D_801B4980 += 2;
}

void func_8019A950(void) {
    // The compiled code only matches the original with both values read first.
    s32 index = D_801B4980[1];
    s32 value = D_801B4980[2];

    D_801B4970->unk14.bytes[index] = value;
    D_801B4980 += 3;
}

void func_8019A984(void) {
    s32 value = --D_801B497C->unk20[D_801B4964->unk4A >> 14];

    if (value != 0) {
        // The offset is in bytes.
        value = D_801B4980[1];
        D_801B4980 = (s16 *)((u8 *)D_801B4980 + value);
    } else {
        D_801B4980 += 2;
    }
}

void func_8019A9E4(void) {
    s32 index = D_801B4980[1]; // the compiled code only matches the original with the index read first

    if (--D_801B4970->unk14.bytes[index] != 0) {
        // The offset is in bytes.
        D_801B4980 = (s16 *)((u8 *)D_801B4980 + D_801B4980[2]);
    } else {
        D_801B4980 += 3;
    }
}

void func_8019AA44(void) {
    D_801B497C->unk12 = D_801B4980[1];
    D_801B4980 += 2;
}

void func_8019AA68(void) {
    D_801B497C->unk12 = D_801B4980[1] + D_801B497C->unk18.bytes[3];
    D_801B4980 += 2;
}

void func_8019AA94(void) {
    s32 value;

    value = func_80191674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801B4980[1] < value) {
        D_801B4980 += 3;
    } else {
        // The offset is in bytes.
        value = D_801B4980[2];
        D_801B4980 = (s16 *)((u8 *)D_801B4980 + value);
    }
}

void func_8019AAF0(void) {
}

void func_8019AAF8(void) {
}

void func_8019AB00(void) {
    u16 value = D_801B4964->unk4A;

    if (value & D_801B4964_STRUCT_UNK4A_FLAG_8000) {
        D_801B497C->unk18.bytes[3] = D_801B4968->unkC0->slot;
    } else if (value & D_801B4964_STRUCT_UNK4A_FLAG_1000) {
        D_801B497C->unk18.bytes[3] = D_801B4980[1];
        D_801B4980++;
    } else {
        D_801B497C->unk18.bytes[3] = D_801B4970->unk48[0];
    }
    D_801B4980++;
}

void func_8019ABA8(void) {
    D_801B4980++;
}

void func_8019ABC0(void) {
    D_801B4978->unk6 = D_801B4980[1];
    D_801B4980 += 2;
}

void func_8019ABF0(void) {
    D_801B497C->unk48 = D_801B4980[1];
    D_801B4980 += 2;
}

void func_8019AC14(void) {
}

void func_8019AC1C(void) {
    s32 count;

    func_80191188(D_801B4980[1]);
    count = D_801B4980[2]; // the compiled code only matches the original with the count read before the stores
    D_801B497C->unkB8[0].ptr = D_801B4980 + 3;
    D_801B497C->unkB8[1].ptr = NULL;
    D_801B497C->unkB8[2].word = 0;
    D_801B497C->unkB8[3].word = 0;
    D_801B4980 += count + 3;
}

void func_8019AC84(void) {
    s32 count;

    func_80191188(D_801B4980[1]);
    count = D_801B4980[2]; // the compiled code only matches the original with the count read before the stores
    D_801B497C->unkB8[0].ptr = D_801B4980 + 3;
    D_801B497C->unkB8[1].ptr = NULL;
    D_801B4980 += count + 3;
}

void func_8019ACE4(void) {
}

void func_8019ACEC(void) {
}

void func_8019ACF4(void) {
    EffectAnim *anim = D_801B4968->unkCC;
    SubEntry *part = anim->parts;
    s32 count = anim->unk010;
    // The match needs one local for the byte searched for, the part's unk3 and the offset, and one for the part's
    // unk0 and unk2; with more, gcc picks other registers.
    s32 value = D_801B497C->unk18.bytes[3];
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
    switch (D_801B4964->unk4A >> 9) {
    case 4:
        if (D_800ED148.entities[D_801B497C->unk18.bytes[3]].flagsBackup & BATTLE_ENTITY_FLAG_BIT_13) {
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
    value = D_801B4980[1];
    D_801B4980 = (s16 *)((u8 *)D_801B4980 + value);
    return;

skip:
    D_801B4980 += 2;
}

void func_8019AE34(void) {
    EffectAnimSet *animSet = D_801B4968->unkC0;
    s32 value;
    u8 flags;

    // The match needs the goto: a return or a second copy of either ending compiles to other branches.
    switch (D_801B4964->unk4A >> 9) {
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
        value = D_801B4968->unkD0;
        if (value == D_801B4968->unkD1) {
            goto skip;
        }
        break;
    default:
        if (D_801B4968->unkD0 == 0) {
            goto skip;
        }
        break;
    }
    // The offset is in bytes.
    value = D_801B4980[1];
    D_801B4980 = (s16 *)((u8 *)D_801B4980 + value);
    return;

skip:
    D_801B4980 += 2;
}

void func_8019AF28(void) {
    s16 *p = D_801B4980;
    s32 value = p[1];

    p += 2;
    D_801B4980 = p;
    value <<= 16;
    D_801B4968->unk74.ptr = D_801B4968->unk70 + value;
}

void func_8019AF58(void) {
    s32 unused[2]; // never used, but the match needs its stack space
    D_801B4964_Struct *entry;
    s32 value = (u16)D_801B4980[1]; // the low half must not be sign-extended
    s32 flags;
    u8 *base;

    // The match needs the cast; without it gcc loads the high half as signed.
    value |= (u16)D_801B4980[2] << 16;
    // The match needs D_801B4964 loaded into the same local here and below.
    entry = D_801B4964;
    flags = entry->unk4A;
    if (flags & D_801B4964_STRUCT_UNK4A_FLAG_8000) {
        base = (u8 *)D_801B43FC[1];
        base += ((D_801B43FC_Struct *)base)->unk1C;
    } else {
        base = D_801A0000; // the offset counts from here, though this overlay is loaded at 0x80190000
    }
    // The match needs the shifted bits stored back before the switch.
    flags = (flags & D_801B4964_STRUCT_UNK4A_MASK_7000) >> 12;
    switch (flags) {
    case 1:
        D_801B4968->unkB8 = GET_OFFSET(u8, base, value);
        break;
    case 2:
        D_801B4968->unkD4 = GET_OFFSET(u8, base, value);
        entry = D_801B4964;
        value = D_801B4980[3] << 7;
        D_801B4968->unkDC = value;
        D_801B4968->unkD8.ptr = D_801B4968->unkD4 + entry->unk40.bytes[1] * value;
        break;
    default:
        D_801B4968->unk70 = D_801B4968->unk74.ptr = GET_OFFSET(u8, base, value);
        break;
    }
    D_801B4980 += 4;
}

void func_8019B058(void) {
    EffectAnim *anim = D_801B4968->unkCC;
    SubEntry *part = anim->parts;
    s32 count = (s8)anim->unk010; // The original reads this byte as signed, unlike the shared type.
    s32 value;

    if (D_801B4964->unk4A >> 12 == FUNC_8019B058_VALUE_8) {
        func_800C00D8(part, count);
    } else {
        value = D_801B497C->unk18.bytes[3];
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
    D_801B4980++;
}

void func_8019B0FC(void) {
}

void func_8019B104(s32 arg0, s32 arg1) {
    BattleEffectSlot *slot = &D_800EF2D0[arg0];
    s16 *entry = &D_801B4970->unk4E[arg0];
    s32 i;

    // The match needs both arrays walked by pointer in this order, and the entry read into an s32 first.
    for (i = 0; i < arg1; entry++, i++, slot++) {
        s32 value = *entry;

        if (!(value & D_801B4970_STRUCT_UNK4E_FLAG_4)) {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_8019B180(void) {
    s32 side = 0;
    s32 first;
    s32 count;
    s32 mode;
    s32 value;
    BattleEffectSlot *slot;

    value = D_801B4968->unk90->unk18.bytes[3];
    if (value < FUNC_8019B180_COUNT) {
        side = -1;
    }
    // The match needs the flag in the same local as the byte above.
    value = BATTLE_SLOT_FLAG_UNK04;
    mode = D_801B4980[1];
    switch (mode) {
    case 5:
        // The match needs this loop and the two below to count down and step the pointer.
        for (slot = D_800EF2D0, count = D_800EF2D0_COUNT; count > 0; count--, slot++) {
            slot->flags |= value;
        }
        break;
    case 4:
        func_8019B104(0, D_800EF2D0_COUNT);
        break;
    case 3:
        if (side == 0) {
            first = 0;
            count = FUNC_8019B180_COUNT;
        } else {
            first = FUNC_8019B180_COUNT;
            count = D_800EF2D0_COUNT - FUNC_8019B180_COUNT;
        }
        for (slot = &D_800EF2D0[first]; count > 0; count--, slot++) {
            slot->flags |= value;
        }
        break;
    case 2:
        if (side == 0) {
            first = 0;
            count = FUNC_8019B180_COUNT;
        } else {
            first = FUNC_8019B180_COUNT;
            count = D_800EF2D0_COUNT - FUNC_8019B180_COUNT;
        }
        func_8019B104(first, count);
        break;
    case 1:
        if (side != 0) {
            first = 0;
            count = FUNC_8019B180_COUNT;
        } else {
            first = FUNC_8019B180_COUNT;
            count = D_800EF2D0_COUNT - FUNC_8019B180_COUNT;
        }
        for (slot = &D_800EF2D0[first]; count > 0; count--, slot++) {
            slot->flags |= value;
        }
        break;
    default:
        if (side != 0) {
            first = 0;
            count = FUNC_8019B180_COUNT;
        } else {
            first = FUNC_8019B180_COUNT;
            count = D_800EF2D0_COUNT - FUNC_8019B180_COUNT;
        }
        func_8019B104(first, count);
        break;
    }
    D_801B4980 += 2;
}

void func_8019B334(void) {
}

void func_8019B33C(void) {
    func_8019B33C_value value;
    s32 xy;
    u16 z;
    s32 targetXy;
    u16 targetZ;
    s32 id;
    func_8019B33C_source source;
    D_801B497C_Struct *target;

    switch (D_801B4964->unk4A >> 12) {
    case 8:
        func_800BD594();
        break;
    case 1:
        value.file = D_801B43FC[0];
        func_800C3BE0((u8 *)value.file + value.file->unk20);
        break;
    case 2:
        value.file = D_801B43FC[0];
        id = ((u8 *)D_801B4980)[2];
        D_801B4970->unk168[id] =
            startVibration((u8 *)value.file + value.file->unk24, ((u8 *)D_801B4980)[3] + 1, 0x80);
        break;
    case 3:
        for (value.word = 0; value.word < D_801B4970_STRUCT_UNK168_COUNT; value.word++) {
            id = D_801B4970->unk168[value.word];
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
        if (!(D_801B4978->unk8.half[0] & D_801B4978_STRUCT_UNK8_FLAG_2000)) {
            source.entry = D_801B497C;
            value.vector = &D_800E3D70;
            // The match needs vx and vy copied as one word, here and below.
            xy = *(s32 *)&source.entry->unk94.vx;
            z = source.entry->unk94.vz;
            *(s32 *)&value.vector->vx = xy;
            value.vector->vz = z;
            D_800FA500 = source.entry->unk8C.vx;
            D_800F02A0 = source.entry->unk8C.vy;
            source.args = D_801B4980 + 1;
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
    D_801B4980 += 2;
}

void func_8019B5A0(void) {
    // The match needs a pointer to the field, stepped separately; indexing drops the D_801B4980 reload.
    s16 **dest = &D_801B497C->unkB8[0].ptr;

    dest += D_801B4980[1];
    *dest = D_801B4980 + 3;
    D_801B4980 += D_801B4980[2] + 3;
}

void func_8019B5E8(void) {
    s32 value = D_801B4980[1];

    if (value & FUNC_8019B5E8_FLAG_8000) {
        // The match needs the mask and the complement as separate steps on the same local.
        value &= FUNC_8019B5E8_MASK_7FFF;
        value = ~value;
        D_801B4978->unk8.half[0] &= value;
    } else {
        value &= FUNC_8019B5E8_MASK_7FFF;
        D_801B4978->unk8.half[0] |= value;
    }
    D_801B4980 += 2;
}

void func_8019B650(void) {
    D_801B497C_Struct *temp = D_801B497C;
    s16 val96;
    s16 val98;

    D_801B4980++;
    D_800F02C0.unk0 = temp->unk94.vx;
    // The match needs both values read before either is stored.
    val96 = temp->unk94.vy;
    val98 = temp->unk94.vz;
    D_800F02C0.unk2 = val96;
    D_800F02C0.unk4 = val98;
}

void func_8019B68C(void) {
    // The match needs one local for the opcode word, the index and the offsets into the table.
    u32 word;
    // The match needs one local for the file number and the script word read again at the end.
    s32 file;
    s32 entry;
    // The match needs the table offset in a local for both its first and its last use.
    s32 offset;
    u8 *dst;
    u8 *base;

    if (D_801B5848 != 0) {
        D_801B4964->unk3E = D_801B497C->unkC8;
        return;
    }
    word = D_801B4964->unk4A;
    D_801B5848 = 0xFF;
    if (word & D_801B4964_STRUCT_UNK4A_FLAG_8000) {
        word &= FUNC_8019B68C_MASK_7FFF;
        file = word >> 9;
        dst = D_801B4968->unkB8;
        if (file & FUNC_8019B68C_FLAG_20) {
            file &= FUNC_8019B68C_MASK_1F;
            file += FUNC_8019B68C_VALUE_363;
            // The match needs this goto; an else around the three lines at the end of the branches
            // makes gcc keep D_801B4968 in a register.
            goto load;
        }
    } else {
        file = word >> 9;
        entry = (u16)D_801B4980[1]; // the high byte must not be sign-extended
        word = entry & 0xFF;
        entry >>= 8;
        if (word == FUNC_8019B68C_VALUE_FF) {
            dst = D_801B4968->unkB8;
        } else if (word & FUNC_8019B68C_FLAG_80) {
            dst = (u8 *)D_801B43FC[word & FUNC_8019B68C_MASK_7F];
            entry <<= 12; // the match needs this as its own step
            dst += entry;
        } else {
            dst = (u8 *)D_801B43FC[word];
            if ((entry & 0xFF) != FUNC_8019B68C_VALUE_FF) {
                // The match needs each step of the lookup on its own.
                base = (u8 *)&D_801A197C;
                offset = D_801A197C.unk1C;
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
    file += D_801B4968->unkA2;
    D_801B43FC[file] = (D_801B43FC_Struct *)dst;
    file += D_801B4968->unkA0;
load:
    D_801B4968->unkB4 = (u16 *)dst;
    file &= 0xFFFF; // the match needs this as its own step
    func_8009B5C4(file, dst, 0, func_8019B854);
    file = (s16)D_801B4964->unk4A; // the sign bit is the flag tested above
    if (file > 0) {
        D_801B4980 += 2;
    } else {
        D_801B4980++;
    }
}

static void func_8019B854(s32 arg0) {
    D_801B5848 = 0;
}

void func_8019B860(void) {
    // The script holds a single byte at this position.
    D_801B4968->unkA2 = ((u8 *)D_801B4980)[2];
    D_801B4980 += 2;
}

void func_8019B890(void) {
    if (D_801B5849 == 0) {
        D_801B4964->unk3E = D_801B497C->unkC8;
    } else {
        func_800B2FF8(D_801B4968->unkB8, &D_801B5849);
        D_801B4980++;
    }
}

void func_8019B900(void) {
    if (D_801B5848 == 0 && D_801B5849 != 0) {
        D_801B4980++;
    } else {
        D_801B4964->unk3E = D_801B497C->unkC8;
    }
}

void func_8019B960(void) {
    // The match needs one local reused for the script word and then the index.
    s32 value = D_801B4964->unk4A;

    if (value & D_801B4964_STRUCT_UNK4A_FLAG_8000) {
        D_801B4964->unk45 = -1;
    }
    if (value & D_801B4964_STRUCT_UNK4A_FLAG_4000) {
        D_801B4964->unk45 = 0;
    }
    value = D_801B4964->unk44;
    D_801B498C[value] |= D_801B498C_FLAG_80;
    D_801B4980++;
}

void func_8019B9D8(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801B4980++;
}

void func_8019B9FC(void) {
    // The match needs these four reads made up front, in this order.
    s32 index = D_801B497C->unk18.bytes[3];
    BattleEffectSlot *slot = D_801B4970->unk60[index];
    s32 flags = D_801B4980[1];
    s32 value = D_801B4970->unk4E[index];

    switch (D_801B4964->unk4A >> 12) {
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
    D_801B4980 += 2;
}

void func_8019BABC(void) {
    BattleEffectSlot *slot = D_801B4970->unk60[D_801B497C->unk18.bytes[3]];
    s32 value = D_801B4980[1];

    if (D_801B4964->unk4A >> 9 ? slot->unk026 < value : slot->unk026 > value) {
        // The offset is in bytes.
        value = D_801B4980[2];
        D_801B4980 = (s16 *)((u8 *)D_801B4980 + value);
    } else {
        D_801B4980 += 3;
    }
}

void func_8019BB58(void) {
    BattleTint *tint = D_800EF738;
    // The match needs the count set once before the branch, and loops that count down and walk a pointer.
    s32 count = 4;

    if (D_801B4964->unk4A & D_801B4964_STRUCT_UNK4A_FLAG_8000) {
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
    D_801B4980++;
}

void func_8019BBD0(void) {
    // The script holds a byte offset into the struct, and the value there is a byte or a halfword.
    u8 *dest = (u8 *)D_801B497C;
    s32 value;

    dest += D_801B4980[1];
    // The match needs the value in a local and the D_801B4980 update in both branches.
    if (D_801B4964->unk4A >> 9 == 1) {
        value = D_801B4980[2];
        *(s16 *)dest = value;
        D_801B4980 += 3;
    } else {
        value = D_801B4980[2];
        *dest = value;
        D_801B4980 += 3;
    }
}

void func_8019BC30(void) {
    D_801B4980 += 2;
}

void func_8019BC48(void) {
    D_801B4980 += 3;
}

void func_8019BC60(void) {
    s32 flags = D_801B4964->unk4A;
    s32 value;
    func_8019BC60_limit limit;

    /**
     * Bits 12 to 14 are an index into unk50, whose entries are four bytes, so shifting by 10 gives a byte offset.
     * The match needs this single shift; shifting by 12 and then indexing or scaling makes it unsigned.
     */
    value = (flags & D_801B4964_STRUCT_UNK4A_MASK_7000) >> 10;
    limit.entry = D_801B497C->unk50;
    limit.entry = GET_OFFSET(D_801B497C_Struct_Unk50, limit.entry, value);
    value = limit.entry->half.unk2;
    limit.ptr = D_801B4980;
    limit.word = limit.ptr[1];
    if (flags & D_801B4964_STRUCT_UNK4A_FLAG_8000) {
        limit.word = limit.word < value;
    } else {
        limit.word = value < limit.word;
    }
    if (limit.word) {
        D_801B4980 += 3;
    } else {
        // The offset is in bytes.
        D_801B4980 = (s16 *)((u8 *)D_801B4980 + D_801B4980[2]);
    }
}

void func_8019BCEC(void) {
    s32 end = D_801B4980[1];
    s32 start = D_801B4970->unk38;
    s32 count = end - start;
    D_801B497C_Struct *entry;

    if (count > 0) {
        entry = &D_801B4968->unk90[start];
        // The match needs the loop to count down and walk a pointer.
        for (; count > 0; count--) {
            entry->unk0[0] = 0;
            entry++;
        }
        D_801B4970->unk38 = end;
    }
    D_801B4980 += 2;
}

void func_8019BD60(void) {
    EffectAnimSet *animSet;

    switch (D_801B4964->unk4A >> 12) {
    case 3:
        func_800D056C(0);
        D_801B4980++;
        break;
    case 2:
        func_800B8FE4(D_801B4980[1]);
        D_801B4980 += 2;
        break;
    case 1:
        func_800B9048(D_801B4980[1]);
        D_801B4980 += 2;
        break;
    default:
        animSet = D_801B4968->unkC0;
        animSet->unk00B = D_801B4980[1] + 1;
        animSet->unk009 = D_801B4980[2];
        D_801B4980 += 3;
        break;
    }
}

void func_8019BE70(void) {
    BattleEffectSlot *slot = D_801B4970->unk60[D_801B497C->unk18.bytes[3]];
    s32 parts = D_801B4980[1];

    if (D_801B4964->unk4A & D_801B4964_STRUCT_UNK4A_FLAG_8000) {
        // The match needs the inverted mask stored back into the local.
        parts = ~parts;
        slot->unk07C &= parts;
    } else {
        slot->unk07C |= parts;
    }
    D_801B4980 += 2;
}

void func_8019BEEC(void) {
}

void func_8019BEF4(void) {
}

void func_8019BEFC(void) {
}

#ifdef NON_MATCHING
void func_8019BF04(void) {
    s16 *script = D_801B4980;
    D_801B4970_Struct *value = D_801B4964->unk0.unk10;
    s32 mask = script[1];

    switch (D_801B4964->unk4A >> 12) {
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
            D_801B4964->unk3E = D_801B497C->unkC8;
        } else {
            script += 2;
        }
        break;
    case 5:
        if (value->unk2 & mask) {
            script += 2;
        } else {
            D_801B4964->unk3E = D_801B497C->unkC8;
        }
        break;
    }
    D_801B4980 = script;
}
#else
INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019BF04);
#endif

static void func_8019C014(void) {
    s32 value = D_801B497C->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801B4980[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801B4964->unk4A >> 12) {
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
        D_801B497C->unk4A = value;
        break;
    default:
        value |= mask;
        D_801B497C->unk4A = value;
        break;
    jump:
        value = D_801B4980[2];
        D_801B4980 = (s16 *)((u8 *)D_801B4980 + value);
        return;
    skip:
        D_801B4980 += 3;
        return;
    set_unk3E:
        D_801B4964->unk3E = D_801B497C->unkC8;
        return;
    }
    D_801B4980 += 2;
}

void func_8019C130(void) {
    D_801B497C_Struct *target = func_801911DC(D_801B4980[1]);
    s32 bits = D_801B4980[2] & FUNC_8019C130_MASK_3FFF;

    bits &= target->unk4A;
    if (D_801B4964->unk4A & D_801B4964_STRUCT_UNK4A_FLAG_1000 ? bits != 0 : bits == 0) {
        D_801B4964->unk3E = D_801B497C->unkC8;
    } else {
        D_801B4980 += 3;
    }
}

void func_8019C1DC(void) {
    D_801B4980 += 2;
}

void func_8019C1F4(void) {
    // The match needs both variables reused for an address and then a number, so both are integers.
    intrptr_t value = D_801B4980[1];
    intrptr_t limit = (intrptr_t)&D_801B497C->unk8C.vx;

    value += limit; // the script holds a byte offset from unk8C
    value = *(s16 *)value;
    limit = D_801B4980[2];
    if (limit >= value) {
        D_801B4964->unk3E = D_801B497C->unkC8;
    } else {
        D_801B4980 += 3;
    }
}

void func_8019C248(void) {
    // The match needs both variables reused for an address and then a number, so both are integers.
    intrptr_t value = D_801B4980[1];
    intrptr_t limit = (intrptr_t)&D_801B497C->unk8C.vx;

    value += limit; // the script holds a byte offset from unk8C
    value = *(s16 *)value;
    limit = D_801B4980[2];
    if (value >= limit) {
        D_801B4964->unk3E = D_801B497C->unkC8;
    } else {
        D_801B4980 += 3;
    }
}

void func_8019C29C(void) {
    s32 offset = D_801B4980[1]; // the script holds a byte offset from unk8C
    u8 *other = (u8 *)func_801911DC(D_801B4980[2]);
    D_801B497C_Struct *entry = D_801B497C;
    // The match needs this variable reused for an address and then a number, so it is an integer.
    intrptr_t value = (intrptr_t)entry;

    other += offset;
    value += offset;
    value = ((D_801B497C_Struct *)value)->unk8C.vx;
    if (value >= ((D_801B497C_Struct *)other)->unk8C.vx) {
        D_801B4964->unk3E = entry->unkC8;
    } else {
        D_801B4980 += 3;
    }
}

void func_8019C324(void) {
    u8 *base = (u8 *)D_801B497C;
    s16 *script = D_801B4980;
    s32 value = script[1]; // the match needs this local reused for both offsets and the value
    s32 max;

    base += value; // the script holds a byte offset from unk8C
    value = ((D_801B497C_Struct *)base)->unk8C.vx;
    max = script[3]; // the match needs this read before the first comparison
    if (value >= script[2] && value <= max) {
        // The offset is in bytes.
        value = script[4];
        D_801B4980 = (s16 *)((u8 *)script + value);
    } else {
        D_801B4980 += 5;
    }
}

void func_8019C390(void) {
    s32 mask = D_801B4980[1];

    if (D_801B4964->unk4A & D_801B4964_STRUCT_UNK4A_FLAG_8000) {
        mask = ~mask;
        D_801B497C->unk4C &= mask;
    }
    D_801B4980 += 2;
    D_801B497C->unk4C |= mask;
}

void func_8019C3F0(void) {
}

void func_8019C3F8(void) {
    D_801B4980++;
}

void func_8019C410(void) {
    D_801B497C->unk18.bytes[0] = D_801B4980[1];
    D_801A1C48[D_801B497C->unk18.bytes[0]]();
    D_801B4980 += 2;
}

void func_8019C484(void) {
    D_801B497C_Struct_Unk50 *ptr = D_801B497C->unk50;
    s32 value = 0; // the match needs this local reused for the cleared value and the table index
    s32 i;

    // The match needs the pointer walk; indexing the array makes gcc clear it backwards.
    for (i = 0; i < D_801B497C_STRUCT_UNK50_COUNT; i++) {
        ptr->word = value;
        ptr++;
    }
    value = D_801B497C->unk18.bytes[0];
    D_801A1C48[value]();
    func_80193410();
    D_801B4980++;
}

void func_8019C504(void) {
    s16 flags = D_801B4964->unk4A;
    // The match needs the first table entry's index subtracted from the pointer, not from the index.
    u8 *ptr = &D_801A1FA8[flags & D_801B4964_STRUCT_UNK4A_MASK_1FF];
    // The match needs one local for the table byte, the byte offsets, the mode and the script values.
    s32 value = ptr[-FUNC_8019C504_OFFSET];
    func_8019C504_src src;
    u8 *dst;
    s32 shift;
    s32 size;
    s32 limit;
    s32 next;
    s32 i;

    D_801B4960->unkD0.words[5] = value;
    value = (value & FUNC_8019C504_MASK_F) * sizeof(D_801A1FB8_Struct);
    src.entry = GET_OFFSET(D_801A1FB8_Struct, D_801A1FB8, value);
    value = src.entry->unk0;
    shift = src.entry->unk1;
    size = src.entry->unk2;
    D_801B4960->unkD0.words[4] = src.entry->unk3;
    dst = (u8 *)D_801B497C + value;
    src.ptr = &D_801B4980[1];
    limit = size * FUNC_8019C504_COUNT;
    value = D_801B4960->unkD0.words[5] >> 4;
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
            if (value != D_801B4980_VALUE_7654) {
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
            if (value != D_801B4980_VALUE_7654) {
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
    D_801B4980 = src.ptr;
    value = D_801B4960->unkD0.words[4];
    if (value == 1) {
        D_801A1C48[D_801B497C->unk18.bytes[0]]();
        func_80193410();
    }
    if (value == 2) {
        func_8019DE40();
    }
}

void func_8019C958(void) {
    SVECTOR *pos = &D_801B4970->unk60[D_801B497C->unk18.bytes[3]]->pos;
    s32 value = D_801B4980[1];

    if (value != D_801B4980_VALUE_7654) {
        value += pos->vx;
        D_801B497C->unk50[3].word = value << 16;
    }
    value = D_801B4980[2];
    if (value != D_801B4980_VALUE_7654) {
        value += pos->vy;
        D_801B497C->unk50[4].word = value << 16;
    }
    value = D_801B4980[3];
    if (value != D_801B4980_VALUE_7654) {
        value += pos->vz;
        D_801B497C->unk50[5].word = value << 16;
    }
    D_801B497C->unk18.bytes[0] = 1;
    D_801A1C48[1]();
    D_801B4980 += 4;
}

void func_8019CA50(void) {
    D_801B497C_Struct *entry = D_801B497C;
    // The match needs a pointer to unkC; reading unkC, facing and unk10 from the slot changes the code.
    SVECTOR *angles = (SVECTOR *)&D_801B4970->unk60[entry->unk18.bytes[3]]->unkC;

    entry->unk50[0].word = angles->vx << 16;
    entry->unk50[1].word = angles->vy << 16;
    entry->unk50[2].word = angles->vz << 16;
    func_80193410();
    D_801B4980++;
}

void func_8019CAD0(void) {
    // The match needs the array in its own local; indexing it through D_801B4970 adds the offset of unk84 last.
    D_801B4970_Struct_Unk84 *base = D_801B4970->unk84;
    D_801B497C_Struct *entry = D_801B497C;
    SVECTOR *pos = &base[entry->unk18.bytes[3]].sv;

    entry->unk50[3].word = pos->vx << 16;
    entry->unk50[4].word = pos->vy << 16;
    entry->unk50[5].word = pos->vz << 16;
    D_801A1C48[entry->unk18.bytes[0]]();
    func_80193410();
    D_801B4980++;
}

void func_8019CB70(void) {
    s32 *ptr = D_801B497C->unk68.words;
    s32 i;

    // The match needs the pointer walk; indexing the array makes gcc clear it backwards.
    for (i = 0; i < D_801B497C_STRUCT_UNK68_COUNT; i++) {
        *ptr++ = 0;
    }
    func_8019DE40();
    D_801B4980++;
}

void func_8019CBC0(void) {
    D_801B497C_Struct *target = func_801911DC(D_801B4980[1]);
    s32 count = D_801B4980[2];
    D_801B497C_Struct *entry = D_801B497C;
    s32 delta; // the match needs one local reused for all three differences

    delta = target->unk50[3].word - entry->unk50[3].word;
    entry->unk68.words[3] = delta / count;
    delta = target->unk50[4].word - entry->unk50[4].word;
    entry->unk68.words[4] = delta / count;
    delta = target->unk50[5].word - entry->unk50[5].word;
    entry->unk68.words[5] = delta / count;
    D_801B4980 += 3;
}

void func_8019CCD0(void) {
    D_801B497C_Struct *target = func_801911DC(D_801B497C->unk14);
    s32 count = D_801B4980[1];
    D_801B497C_Struct *entry = D_801B497C;
    s32 delta; // the match needs one local reused for all three differences

    delta = target->unk50[3].word - entry->unk50[3].word;
    entry->unk68.words[3] = delta / count;
    delta = target->unk50[4].word - entry->unk50[4].word;
    entry->unk68.words[4] = delta / count;
    delta = target->unk50[5].word - entry->unk50[5].word;
    entry->unk68.words[5] = delta / count;
    D_801B4980 += 2;
}

void func_8019CDE0(void) {
    D_801B497C_Struct *entry = D_801B497C;
    BattleEffectSlot *slot = D_801B4970->unk60[entry->unk18.bytes[3]];
    s32 selector;

    slot->flags |= BATTLE_SLOT_FLAG_UNK1000;
    selector = (D_801B4964->unk4A >> 9) & 0xF;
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
        if (D_801B4964->unk4A & D_801B4964_STRUCT_UNK4A_FLAG_8000) {
            slot->unk024 = pos->vy;
        }
    }
    D_801B4980++;
}

void func_8019CE9C(void) {
    s32 *ptr = &D_801B497C->unk50[0].word;
    s32 index = D_801B4980[1];
    s32 value;

    // The match needs the index added in its own statement, and the value read before the test.
    ptr += index;
    value = *ptr;
    if (index > 0) {
        *ptr = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
        if (index < D_801B497C_STRUCT_UNK50_COUNT) {
            if (index >= 3) {
                D_801A1C48[D_801B497C->unk18.bytes[0]]();
            } else {
                func_80193410();
            }
        }
    }
    D_801B4980 += 2;
}

void func_8019CF44(void) {
    s32 *ptr = &D_801B497C->unk50[0].word;
    s32 index = D_801B4980[1];
    s32 value;

    // The match needs the index added in its own statement, and the value read before the test.
    ptr += index;
    value = *ptr;
    if (index < 0) {
        *ptr = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
        if (index < D_801B497C_STRUCT_UNK50_COUNT) {
            if (index >= 3) {
                D_801A1C48[D_801B497C->unk18.bytes[0]]();
            } else {
                func_80193410();
            }
        }
    }
    D_801B4980 += 2;
}

void func_8019CFEC(void) {
    // The match needs a plain s32 pointer; a pointer to the union makes gcc load D_801B497C only once.
    s32 *ptr = &D_801B497C->unk50[0].word;

    // The match needs the index added in its own statement, not inside the initializer.
    ptr += D_801B4980[1];
    *ptr = ~*ptr + 1; // written as a ones' complement plus one because -*ptr compiles to negu, not the original's nor and addiu
    D_801A1C48[D_801B497C->unk18.bytes[0]]();
    func_80193410();
    D_801B4980 += 2;
}

void func_8019D080(void) {
}

void func_8019D088(void) {
    D_801B497C->unkB0.parts.unk0 = D_801B4980[1];
    D_801B497C->unk18.bytes[0] = 7;
    D_801A1C48[D_801B497C->unk18.bytes[0]]();
    D_801B4980 += 2;
}

void func_8019D100(void) {
}

void func_8019D108(void) {
}

void func_8019D110(void) {
    D_801B497C_Struct *temp = D_801B497C;

    temp->unk18.bytes[0] = 0;
    temp->unk50[3].word = temp->unk94.vx << 16;
    temp->unk50[4].word = temp->unk94.vy << 16;
    temp->unk50[5].word = temp->unk94.vz << 16;
    D_801B4980++;
}

void func_8019D158(void) {
    D_801B497C_Struct *from = func_801911DC(D_801B4980[1]);
    D_801B497C_Struct *to = func_801911DC(D_801B4980[2]);
    D_801B497C_Struct *entry;
    s32 value; // the match needs this local reused for the first coordinate and the table index
    s32 y;
    s32 z;

    D_801B497C->unk18.bytes[0] = from->unk18.bytes[0];
    value = from->unk50[3].word;
    y = from->unk50[4].word;
    z = from->unk50[5].word;
    entry = D_801B497C;
    entry->unk50[3].word = (to->unk50[3].word - value) / 2 + value;
    entry->unk50[4].word = (to->unk50[4].word - y) / 2 + y;
    entry->unk50[5].word = (to->unk50[5].word - z) / 2 + z;
    D_801B4980 += 3;
    value = entry->unk18.bytes[0];
    D_801A1C48[value]();
}

void func_8019D250(void) {
    s32 value = D_801B4980[2]; // the match needs this local reused for the script values and the table index
    D_801B497C_Struct *entry = func_801911DC(value);
    s32 *src;
    s32 *dst;
    s32 bit;
    s32 i;

    // The match needs the difference stored before the test; comparing directly loads the constant instead.
    value = D_801B4964->unk4A - FUNC_8019D250_VALUE_61;
    if (value == 0) {
        src = &entry->unk50[0].word;
        dst = &D_801B497C->unk50[0].word;
    } else {
        src = entry->unk68.words;
        dst = D_801B497C->unk68.words;
    }
    bit = 1;
    value = D_801B4980[1];
    for (i = 0; i < D_801B497C_STRUCT_UNK50_COUNT; i++) {
        if (value & bit) {
            *dst = *src;
        }
        bit <<= 1;
        dst++;
        src++;
    }
    func_80193410();
    value = D_801B497C->unk18.bytes[0];
    D_801A1C48[value]();
    D_801B4980 += 3;
}

void func_8019D34C(void) {
    s32 value = D_801B4980[2]; // the match needs this local reused for both script values and the table index
    s16 *src = &func_801911DC(value)->unk8C.vx;
    D_801B497C_Struct_Unk50 *dst = D_801B497C->unk50;
    s32 bit = 1;
    s32 i;
    s32 j;

    value = D_801B4980[1];
    for (i = 0; i < FUNC_8019D34C_OUTER_COUNT; i++) {
        for (j = 0; j < FUNC_8019D34C_INNER_COUNT; j++) {
            if (value & bit) {
                dst->word = *src << 16;
            }
            bit <<= 1;
            dst++;
            src++;
        }
        src++; // skips the pad of the SVECTOR
    }
    func_80193410();
    value = D_801B497C->unk18.bytes[0];
    D_801A1C48[value]();
    D_801B4980 += 3;
}

void func_8019D430(void) {
}

void func_8019D438(void) {
}

void func_8019D440(void) {
    s32 value = D_801B497C->unk18.bytes[3]; // the match needs this local reused for the slot index and the script value
    BattleEffectSlot *slot = D_801B4970->unk60[value];
    s32 size;
    s32 angle;
    s32 pos;

    func_801921F8(&slot->unk060, D_801B4980[1], 4096, &slot->mtx);
    if (D_801B4964->unk4A & D_801B4964_STRUCT_UNK4A_FLAG_8000) {
        size = slot->unk026;
        value = D_801B4980[2];
        angle = D_801B4980[3] << 4;
        pos = (rcos(angle) * size) >> 4;
        pos = pos * value / 65536;
        pos += D_801B4960->unkF0.vec.vz;
        D_801B497C->unk50[5].word = pos << 16;
        pos = (rsin(angle) * size) >> 4;
        pos = pos * value / 65536;
        pos += D_801B4960->unkF0.vec.vx;
        D_801B497C->unk50[3].word = pos << 16;
        pos = D_801B4960->unkF0.vec.vy;
        D_801B497C->unk50[4].word = pos << 16;
        D_801B4980 += 4;
    } else {
        D_801B497C->unk50[3].word = D_801B4960->unkF0.vec.vx << 16;
        D_801B497C->unk50[4].word = D_801B4960->unkF0.vec.vy << 16;
        D_801B497C->unk50[5].word = D_801B4960->unkF0.vec.vz << 16;
        D_801B4980 += 2;
    }
    D_801A1C48[D_801B497C->unk18.bytes[0]]();
}

void func_8019D614(void) {
    s32 angle = D_801B4980[1];
    s32 x;
    s32 y;
    s32 z;
    s32 i;
    s32 value; // the match needs this local reused for the slot index and the flags
    s32 temp; // the match needs this local reused for the running x sum and the divisor

    y = 0;
    x = 0;
    for (i = 0, z = 0; i < D_801B4970->unk40.parts.unk1; i++) {
        BattleEffectSlot *slot;

        value = D_801B4970->unk48[i];
        slot = D_801B4970->unk60[value];
        func_801921F8(&slot->unk060, angle, 4096, &slot->mtx);
        temp = x;
        x = temp + D_801B4960->unkF0.vec.vx;
        y += D_801B4960->unkF0.vec.vy;
        z += D_801B4960->unkF0.vec.vz;
    }
    value = D_801B4964->unk4A >> 9;
    temp = D_801B4970->unk40.parts.unk1;
    if (value & (D_801B4964_STRUCT_UNK4A_FLAG_1000 >> 9)) {
        x /= temp;
        D_801B497C->unk50[3].word = x << 16;
    }
    if (value & (D_801B4964_STRUCT_UNK4A_FLAG_2000 >> 9)) {
        y /= temp;
        D_801B497C->unk50[4].word = y << 16;
    }
    if (value & (D_801B4964_STRUCT_UNK4A_FLAG_4000 >> 9)) {
        z /= temp;
        D_801B497C->unk50[5].word = z << 16;
    }
    D_801A1C48[D_801B497C->unk18.bytes[0]]();
    D_801B4980 += 2;
}

void func_8019D830(void) {
    s32 value = D_801B4980[1];

    D_801B497C->unk18.bytes[0] = value >> 8;
    D_801B497C->unkA0 = D_801B4980 + 2;
    D_801B4980 += (value & 0xF) + 2;
}

void func_8019D878(void) {
    // The match needs the flags sign-extended when loaded but not on every pass, so an s32 and a cast.
    s32 flags = (s16)D_801B4964->unk4A;
    BattleEffectSlot *slot = D_801B4970->unk60[D_801B497C->unk18.bytes[3]];
    s32 size = slot->unk026;
    s32 above;
    s32 below;
    s32 value; // the match needs this local reused for the script value and the product
    u8 *dst;
    s32 i;

    if (flags & D_801B4964_STRUCT_UNK4A_FLAG_200) {
        func_801921F8(&slot->unk060, 0, 4096, &slot->mtx);
        // unk036 is unsigned in the shared struct, but the original loads it sign-extended here.
        above = D_801B4960->unkF0.fields.unk4 - (s16)slot->unk036;
        below = slot->unk03C - D_801B4960->unkF0.fields.unk4;
        if (above < below) {
            above = below;
        }
        if (size < above) {
            size = above;
        }
    }
    value = D_801B4980[1];
    value = (value * size) << 8;
    dst = (u8 *)D_801B497C->unk50;
    /**
     * The match needs i to count bytes, with a signed limit; indexing the array makes gcc walk a pointer.
     * The address of each element is a byte address because of that, so the store casts it back to the
     * element's type.
     */
    for (i = 0; i < (s32)sizeof(D_801B497C->unk50); i += sizeof(D_801B497C_Struct_Unk50)) {
        if (flags & D_801B4964_STRUCT_UNK4A_FLAG_8000) {
            ((D_801B497C_Struct_Unk50 *)&dst[i])->word = value;
        }
        flags <<= 1;
    }
    D_801A1C48[D_801B497C->unk18.bytes[0]]();
    func_80193410();
    D_801B4980 += 2;
}

void func_8019D9C8(void) {
    // The match needs the flags sign-extended when loaded but not on every pass, so an s32 and a cast.
    s32 flags = (s16)D_801B4964->unk4A;
    // The tables hold byte offsets, and GET_OFFSET adds in the wrong order for the match.
    u8 *src = (u8 *)&func_801911DC(D_801B4980[1])->unk8C;
    u8 *dst = (u8 *)D_801B497C->unk50;
    s32 offset; // the match needs one local for both byte offsets
    s32 value;
    s32 i;

    for (i = 0; i < D_801B497C_STRUCT_UNK50_COUNT; i++) {
        if (flags & D_801B4964_STRUCT_UNK4A_FLAG_8000) {
            offset = D_801A1FD0[i];
            value = func_80191674(*(s16 *)&src[offset]) << 16;
            offset = D_801A1FC8[i];
            *(s32 *)&dst[offset] += value;
        }
        flags <<= 1;
    }
    D_801A1C48[D_801B497C->unk18.bytes[0]]();
    func_80193410();
    D_801B4980 += 2;
}

void func_8019DAEC(void) {
    s32 angle = func_80191674(4096);
    s32 radius = func_80191674(D_801B4980[2]) + D_801B4980[1];

    D_801B497C->unk50[5].word += (rcos(angle) * radius) << 4;
    radius = func_80191674(D_801B4980[4]) + D_801B4980[3];
    D_801B497C->unk50[3].word += (rsin(angle) * radius) << 4;
    D_801B4980 += 5;
}

void func_8019DBCC(void) {
    D_801B497C_Struct_Unk50 *src = D_801B497C->unk50;
    s32 *dst = D_801B497C->unk68.parts.unk0;
    // The match needs an s32 with the flags in its high half; an s16 is sign-extended again on every pass.
    s32 flags = D_801B4964->unk4A << 16;
    s32 scale = D_801B4980[1];
    s32 divisor = D_801B4980[2];
    s32 value;
    s32 i;

    // The match needs i to count bytes, with a signed limit; indexing the arrays makes gcc walk two pointers.
    for (i = 0; i < (s32)sizeof(D_801B497C->unk50); i += sizeof(*src)) {
        if (flags < 0) {
            value = ((D_801B497C_Struct_Unk50 *)((u8 *)src + i))->half.unk2;
            *(s32 *)((u8 *)dst + i) = ((value * scale - (value << 8)) << 8) / divisor;
        }
        flags <<= 1;
    }
    D_801B4980 += 3;
}

void func_8019DC80(void) {
}

void func_8019DC88(void) {
    u16 bits = D_801B4964->unk4A & D_801B4964_STRUCT_UNK4A_FLAG_200; // the match needs the bit in a u16 first
    s32 fromScript = bits;
    s32 frames = D_801B4980[1];
    s32 divisor = frames * (frames + 1);
    D_801B497C_Struct *target;
    D_801B497C_Struct *src;
    s16 *dst;
    u16 flags;
    s32 value;
    s32 i;

    if (fromScript) { // the original leaves target unset here; the loop steps it but never reads through it
        D_801B4980 += 2;
    } else {
        target = func_801911DC(D_801B4980[2]);
        D_801B4980 += 3;
    }
    src = D_801B497C;
    dst = D_801B497C->unk68.parts.unk18;
    flags = D_801B4964->unk4A;
    for (i = 0; i < D_801B497C_STRUCT_UNK50_COUNT; i++, flags <<= 1) {
        if (flags & D_801B4964_STRUCT_UNK4A_FLAG_8000) {
            if (fromScript) {
                value = src->unk68.words[0] * frames;
                value = (*D_801B4980 << 16) - value;
                value /= divisor;
                D_801B4980++;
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
        target = (D_801B497C_Struct *)((u8 *)target + sizeof(D_801B497C_Struct_Unk50));
        src = (D_801B497C_Struct *)((u8 *)src + sizeof(D_801B497C_Struct_Unk50));
    }
    func_8019DE40();
}

static void func_8019DE40(void) {
    s32 flags = 0;

    if (D_801B497C->unk68.parts.unk18[0] != 0) {
        flags |= D_801B497C_STRUCT_UNK1A_FLAG_1;
    }
    if (D_801B497C->unk68.parts.unk18[1] != 0) {
        flags |= D_801B497C_STRUCT_UNK1A_FLAG_1;
    }
    if (D_801B497C->unk68.parts.unk18[2] != 0) {
        flags |= D_801B497C_STRUCT_UNK1A_FLAG_1;
    }
    if (D_801B497C->unk68.parts.unk18[3] != 0) {
        flags |= D_801B497C_STRUCT_UNK1A_FLAG_8;
    }
    if (D_801B497C->unk68.parts.unk18[4] != 0) {
        flags |= D_801B497C_STRUCT_UNK1A_FLAG_8;
    }
    if (D_801B497C->unk68.parts.unk18[5] != 0) {
        flags |= D_801B497C_STRUCT_UNK1A_FLAG_8;
    }
    D_801B497C->unk18.bytes[2] = flags;
}

void func_8019DEBC(void) {
    s32 index = D_801B4980[1];
    s32 value;

    if (index == 0) {
        // The original also tests index 3, one past the end of unk0, so the last test reads unkC.
        for (index = 1; index < FUNC_8019DEBC_COUNT; index++) {
            if (D_801B497C->unk0[index] == 0) {
                // The match needs the goto; a break and a second test of index adds instructions.
                goto store;
            }
        }
    } else {
    store:
        // unk0 holds addresses as s32. The match needs the sum in a local, with the offset first.
        value = D_801B4980[2] + (s32)D_801B4980;
        D_801B497C->unk0[index] = PSX_KUSEG_AS(value, D_801B497C->unk0[D_801B4964->unk43]);
        D_801B4960->unkF0.fields.unk0.word = index;
        func_8019E3E8();
    }
    D_801B4980 += 3;
}

void func_8019DF64(void) {
    s32 index = D_801B4980[1];
    s32 value;

    if (index == 0) {
        // The original also tests index 3, one past the end of unk0, so the last test reads unkC.
        for (index = 1; index < FUNC_8019DEBC_COUNT; index++) {
            if (D_801B497C->unk0[index] == 0) {
                // The match needs the goto; a break and a second test of index adds instructions.
                goto store;
            }
        }
    } else {
    store:
        // unk0 holds addresses as s32. The match needs the sum in a local, with the offset first.
        value = PSX_KUSEG(D_801B4980[2] + (s32)D_801B4980);
        D_801B497C->unk0[index] = value;
        D_801B4960->unkF0.fields.unk0.word = index;
        func_8019E3E8();
    }
    D_801B4980 += 3;
}

void func_8019E018(void) {
    s32 index = D_801B4964->unk4A >> 14;

    if (index == 0) {
        D_801B497C->unk0[2] = 0;
        D_801B497C->unk0[1] = 0;
    } else {
        D_801B497C->unk0[index] = 0;
    }
    D_801B4980++;
}

void func_8019E074(void) {
    s32 value = D_801B4980[1];

    D_801B4980++;
    D_801B497C->unk12 = value;
}

void func_8019E098(void) {
    D_801B497C_Struct *entry;
    D_801B497C_Struct *current;
    func_8019E098_saved saved;
    func_8019E098_dst dst;
    s32 *src;
    u8 *list;
    s32 value;
    s32 i;
    s32 index;

    list = D_801B498C;
    saved.word = D_801B4970->unk38 - 1;
    value = list[saved.word];
    if (value == D_801B498C_VALUE_FF) { // when this fails, the original still stores entry at the end, unset
        i = 0;
        // Both loops use goto because gcc loads 0xFF only once, before the loop, in a while (1) loop, and copies
        // the test of a while loop to its end.
    find:
        value = list[i];
        if (value != D_801B498C_VALUE_FF) {
            i++;
            goto find;
        }
        index = 0;
        entry = D_801B4968->unk90;
    search:
        if (entry->unk0[0] != 0) {
            entry++;
            index++;
            goto search;
        }
        list[i] = index;
        // unk0 holds addresses as s32. The match needs the offset read into the local before the address is added.
        value = D_801B4980[1];
        value += (s32)D_801B4980;
        entry->unk0[0] = PSX_KUSEG_AS(value, D_801B497C->unk0[D_801B4964->unk43]);
        D_801B4970->unk18++;
        func_80190FB4(index);
        entry->unk50[3].word = D_801B497C->unk50[3].word;
        entry->unk50[4].word = D_801B497C->unk50[4].word;
        entry->unk50[5].word = D_801B497C->unk50[5].word;
        entry->unk50[0].word = D_801B497C->unk50[0].word;
        entry->unk50[1].word = D_801B497C->unk50[1].word;
        entry->unk50[2].word = D_801B497C->unk50[2].word;
        entry->unk18.bytes[0] = D_801B497C->unk18.bytes[0];
        entry->unk48 = D_801B497C->unk48;
        entry->unk18.bytes[3] = D_801B497C->unk18.bytes[3];
        // The match needs i cleared before the pointers are set, and the pointer walks.
        i = 0;
        src = D_801B497C->unkB0.words;
        dst.words = entry->unkB0.words;
        for (; i < D_801B497C_STRUCT_UNKB0_COUNT; i++) {
            *dst.words++ = *src++;
        }
        current = D_801B497C;
        entry->unk14 = current->unk12;
        entry->unk16 = current->unk14;
        // The match needs the cast for an unsigned load; func_801A0C0C needs the field to be signed.
        dst.word = (u16)D_801B4970->unk0;
        D_801B4970->unk0 = dst.word + 1;
        entry->unk12 = dst.word;
        D_801B497C = entry;
        saved.ptr = current;
        value = entry->unk18.bytes[0];
        D_801A1C48[value]();
        func_80193410();
        D_801B497C = saved.ptr;
    }
    D_801B4960->unkF0.fields.unkC.structPtr = entry;
    D_801B4980 += 2;
}

void func_8019E2A8(void) {
    func_8019E098();
    D_801B4960->unkF0.fields.unkC.structPtr->unk12 = *D_801B4980++;
}

void func_8019E2E8(void) {
    s32 remaining = D_801B4970->unk40.parts.unk1;
    s32 i;

    // The match needs the separate countdown; comparing i with the count adds instructions.
    for (i = 0; remaining > 0; i++) {
        remaining--;
        func_8019E098();
        D_801B4960->unkF0.fields.unkC.structPtr->unk18.bytes[3] = D_801B4970->unk48[i];
        D_801B4980 -= 2;
    }
    D_801B4980 += 2;
}

void func_8019E398(void) {
    D_801B497C_Struct *current;
    D_801B497C_Struct *previous;

    func_8019E098();
    current = D_801B4960->unkF0.fields.unkC.structPtr;
    previous = current - 1;
    current->unk14 = previous->unk12;
    current->unk16 = previous->unk14;
}

void func_8019E3E0(void) {
}

static void func_8019E3E8(void) {
    s32 index = D_801B4960->unkF0.fields.unk0.word;

    D_801B497C->unkC[index] = 0;
    D_801B497C->unk44[index] = 0;
}

void func_8019E414(void) {
    D_801B497C->unk18.bytes[0] = D_801B4980[1];
    D_801B497C->unkB0.parts.unk0 = D_801B4980[2];
    D_801A1C48[D_801B497C->unk18.bytes[0]]();
    D_801B4980 += 3;
}

void func_8019E494(void) {
    s32 value = D_801B4980[1]; // the match needs this local reused for the script value and the height difference
    s32 index;
    D_801B497C_Struct *target;

    D_801B497C->unk18.bytes[0] = value;
    index = D_801B4980[2];
    D_801B497C->unkB0.parts.unk0 = index;
    target = func_801911DC(index);
    if (value == FUNC_8019E494_VALUE_3) {
        D_801B497C->unk50[5].word =
            func_80192194(target->unk94.vx, target->unk94.vz, D_801B497C->unk94.vx, D_801B497C->unk94.vz) << 16;
        D_801B497C->unk50[3].word = D_801B4960->unkF0.fields.unkC.word << 16;
        value = D_801B497C->unk94.vy - target->unk94.vy;
        D_801B497C->unk50[4].word = value << 16;
    }
    D_801A1C48[D_801B497C->unk18.bytes[0]]();
    D_801B4980 += 3;
}

void func_8019E59C(void) {
}

void func_8019E5A4(void) {
    func_801917B8(D_801B4980[1]);
    D_801B497C->unk1E = 1;
    D_801B4980 += 2;
}

void func_8019E5F8(void) {
    func_8019E5A4();
    D_801B497C->unk1C = 0x16;
}

void func_8019E624(void) {
    func_8019E5A4();
    D_801B497C->unk1E = 2;
    D_801B497C->unkB8[0].word = *D_801B4980++;
}

void func_8019E66C(void) {
    func_8019E5A4();
    D_801B497C->unk1E = D_801B4964->unk4A >> 12;
}

void func_8019E6A4(void) {
    func_8019E5A4();
    D_801B497C->unk1E = 9;
}

void func_8019E6D0(void) {
    func_8019E5A4();
    D_801B497C->unk1C = 5;
}

void func_8019E6FC(void) {
    func_8019E5A4();
    D_801B497C->unk1C = 6;
}

void func_8019E728(void) {
    s32 mask = D_801B4964->unk4A >> 9;
    s32 value = D_801B497C->unkDE;

    // The match needs the result in a local; &= on the field gives other registers.
    value &= ~mask;
    D_801B497C->unkDE = value;
    D_801B4980++;
}

void func_8019E768(void) {
    s32 value = D_801B4964->unk4A >> 9;

    if (value & D_801B497C_STRUCT_UNKDE_MASK_3) {
        D_801B497C->unkDE = value;
    } else {
        D_801B497C->unkDE |= value;
    }
    D_801B4980++;
}

void func_8019E7C8(void) {
    s32 mask = D_801B4964->unk4A >> 9;
    s32 value = D_801B497C->unkDE;
    s16 *dest;

    // The match needs the result in a local, as in func_8019E728.
    value |= mask;
    D_801B497C->unkDE = value;
    // The match needs a pointer to the field; a direct store is moved after the D_801B4980 update.
    dest = &D_801B497C->unkB8[2].half[0];
    *dest = D_801B4980[1];
    D_801B4980 += 2;
}

void func_8019E80C(void) {
    D_801B497C->unkCA |= D_801B497C_STRUCT_UNKCA_FLAG_8000;
    D_801B4980++;
}

void func_8019E834(void) {
    D_801B497C->unkCA &= ~D_801B497C_STRUCT_UNKCA_FLAG_8000;
    D_801B4980++;
}

void func_8019E85C(void) {
    func_801910EC(D_801B4964->unk42);
    D_801B4980++;
}

void func_8019E898(void) {
    func_801910EC(D_801B4964->unk42);
    D_801B4980++;
}

void func_8019E8D4(void) {
    func_8019114C(D_801B4964->unk42);
    D_801B4980++;
}

void func_8019E910(void) {
    D_801B497C->unkCA = D_801B4980[1];
    D_801B4980 += 2;
}

void func_8019E934(void) {
}

void func_8019E93C(void) {
}

void func_8019E944(void) {
}

void func_8019E94C(void) {
    BattleEffectSlot *slot = D_801B4970->unk60[D_801B497C->unk18.bytes[3]];

    if (!(D_801B4964->unk4A & D_801B4964_STRUCT_UNK4A_FLAG_8000)) {
        slot->flags |= BATTLE_SLOT_FLAG_UNK20;
        D_801B4968->unk7C = func_800BC060(slot, D_801B4964->unk4C, 4, D_801B4968->unk7C);
    } else {
        slot->flags &= ~BATTLE_SLOT_FLAG_UNK20;
    }
    D_801B4980++;
}

void func_8019E9F8(void) {
    D_801B497C_Struct *source = func_801911DC(D_801B4980[1]);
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
    // The match needs a pointer to the field; a direct load is moved before the D_801B4980 update.
    dest = &D_801B497C->unkCC;
    D_801B4980 += 2;
    // The match needs the kept top byte in blue, as in func_8019EAD8.
    blue = *dest & D_801B497C_STRUCT_UNKCC_MASK_FF000000;
    *dest = color | blue;
}

void func_8019EAD8(void) {
    s32 color;
    s32 green;
    s32 blue;

    if (D_801B4964->unk4A & D_801B4964_STRUCT_UNK4A_FLAG_8000) {
        color = D_801B4980[1];
        D_801B4980 += 2;
        green = color << 8;
        blue = color << 16;
    } else {
        color = D_801B4980[1];
        green = D_801B4980[2];
        blue = D_801B4980[3];
        D_801B4980 += 4;
        green <<= 8;
        blue <<= 16;
    }
    color = color | green | blue;
    // The match needs the kept top byte in blue; a single expression gives other registers.
    blue = D_801B497C->unkCC & D_801B497C_STRUCT_UNKCC_MASK_FF000000;
    D_801B497C->unkCC = color | blue;
}

void func_8019EB64(void) {
    D_801B497C_Struct *source = func_801911DC(D_801B4980[1]);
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
    // The match needs a pointer to the field; a direct load is moved before the D_801B4980 update.
    dest = &D_801B497C->unkCC;
    D_801B4980 += 2;
    // The match needs the kept top byte in blue, as in func_8019EAD8.
    blue = *dest & D_801B497C_STRUCT_UNKCC_MASK_FF000000;
    *dest = color | blue;
}

void func_8019EC88(void) {
    s32 color;
    s32 green;
    s32 blue;

    color = D_801B497C->unk8C.vx;
    if (color > 0xFF) {
        color = 0xFF;
    } else if (color < 0) {
        color = 0;
    }
    green = D_801B497C->unk8C.vy;
    if (green > 0xFF) {
        green = 0xFF;
    } else if (green < 0) {
        green = 0;
    }
    blue = D_801B497C->unk8C.vz;
    if (blue > 0xFF) {
        blue = 0xFF;
    } else if (blue < 0) {
        blue = 0;
    }
    green <<= 8;
    blue <<= 16;
    color = color | green | blue;
    // The match needs the kept top byte in blue, as in func_8019EAD8.
    blue = D_801B497C->unkCC & D_801B497C_STRUCT_UNKCC_MASK_FF000000;
    D_801B497C->unkCC = color | blue;
    D_801B4980++;
}

void func_8019ED64(void) {
    s32 value = D_801B4964->unk4A >> 9;

    if (value < 4) {
        value <<= 5;
        value |= D_801B497C->unk8C.pad & D_801B497C_STRUCT_UNK92_MASK_19F;
        D_801B497C->unk8C.pad = value;
        D_801B497C->unkCC |= D_801B497C_STRUCT_UNKCC_FLAG_2000000;
    } else {
        value = D_801B497C->unk8C.pad;
        // The match needs the 16-bit mask; ~0x60 is loaded into a register instead.
        value &= D_801B497C_STRUCT_UNK92_MASK_FF9F;
        value |= D_801B497C_STRUCT_UNK92_FLAG_20;
        D_801B497C->unkCC &= ~D_801B497C_STRUCT_UNKCC_FLAG_2000000;
        D_801B497C->unk8C.pad = value;
    }
    D_801B4980++;
}

void func_8019EDF8(void) {
    s32 value = D_801B4980[1];
    s32 high;

    D_801B4980 += 2;
    // The match needs both parts split into locals; a single expression makes gcc load the value too late.
    high = (value & 0x1F0) << 2;
    value &= 0xF;
    D_801B497C->unk94.pad = D_801B4970->unk1C + value + high;
}

void func_8019EE40(void) {
    s16 value = D_801B4980[1];
    // The match needs this second local; shifting value itself fills the delay slot of the first call differently.
    s32 bank = value;
    s32 position;
    s32 offset; // The match needs this reused for the top four bits of unk4A.
    s32 *copy;
    D_801B497C_Struct *source;

    func_80191AA8(value & 0xFF);
    D_801B4960->unkF0.fields.unk0.word = D_801B4960->unkF0.fields.unkC.word;
    // The match needs copy; indexing D_801B58CC directly loads its address too late.
    copy = D_801B58CC;
    D_801B4960->unkF0.pointers.unk8 = (u16 *)&copy[(bank >> 8) * FUNC_8019F20C_COUNT];
    position = D_801B4980[2];
    offset = position & 0xFF;
    // The match needs this line before the store to unkC; after it, position gets another register.
    D_801B4960->unkF0.pointers.unk0 += offset;
    D_801B4960->unkF0.pointers.unkC = position;
    D_801B4960->unkF0.pointers.unk8 += offset;
    offset = D_801B4964->unk4A >> 12;
    switch (offset) {
    case 1:
        D_801B4960->unkF0.pointers.unk4 = D_801B4980[3];
        source = func_801911DC(D_801B4980[4]);
        func_80191C64(source->unk8C.vx, source->unk8C.vy, source->unk8C.vz);
        D_801B4980 += 5;
        break;
    case 2:
        D_801B4960->unkF0.pointers.unk4 = D_801B4980[3];
        func_80191C64(D_801B497C->unk8C.vx, D_801B497C->unk8C.vy, D_801B497C->unk8C.vz);
        D_801B4980 += 4;
        break;
    default:
        D_801B4960->unkF0.pointers.unk4 = 256;
        func_80191C64(D_801B497C->unk8C.vx, D_801B497C->unk8C.vy, D_801B497C->unk8C.vz);
        D_801B4980 += 3;
        break;
    }
}

void func_8019EFB8(void) {
}

void func_8019EFC0(void) {
}

void func_8019EFC8(void) {
    // The four bytes of the colour are read as one word.
    u32 color = *(u32 *)&D_800E3D10;
    SVECTOR *offset;
    s32 channel;
    s32 red;
    s32 green;
    s32 blue;
    u32 *dest;

    if (D_801B4964->unk4A >> 9) {
        offset = &D_801B497C->unk8C;
    } else {
        offset = &D_801B497C->unk94;
    }
    // The match needs channel shared by all three colours; separate expressions give other registers.
    channel = color & 0xFF;
    red = channel - 0x80;
    // The match needs the cast; without it this is a logical shift.
    channel = (s32)(color & 0xFF00) >> 8;
    green = channel - 0x80;
    channel = (color >> 16) & 0xFF;
    blue = channel - 0x80;
    D_801B4960->unkF0.fields.unk0.word = offset->vx + red;
    D_801B4960->unkF0.fields.unk4 = offset->vy + green;
    D_801B4960->unkF0.fields.unk8 = offset->vz + blue;
    func_801920C4();
    // The match needs a pointer to the field; a direct store is moved after the D_801B4980 update.
    dest = &D_801B4970->unk60[D_801B497C->unk18.bytes[3]]->unk028.word;
    *dest = D_801B4960->unkF0.fields.unkC.word;
    D_801B4980++;
}

void func_8019F0B0(void) {
    BattleTint *tint;
    s32 level;
    s32 color;
    s32 count;

    D_801B4960->unkF0.fields.unk0.word = D_801B497C->unk94.vx;
    D_801B4960->unkF0.fields.unk4 = D_801B497C->unk94.vy;
    D_801B4960->unkF0.fields.unk8 = D_801B497C->unk94.vz;
    func_801920C4();
    color = D_801B4960->unkF0.fields.unkC.word;
    level = D_801B497C->unk8C.vx << 4;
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
    D_801B4980++;
}

void func_8019F178(s32 arg0, s32 *arg1, s16 *arg2) {
    // The match needs these two sums done on integers; indexing arg2 swaps the operands of the add.
    D_801B497C->unkB8[0].ptr = (s16 *)(D_801B4980[1] * sizeof(s16) + (intrptr_t)arg2);
    D_801B497C->unkB8[1].ptr = (s16 *)(D_801B4980[2] * sizeof(s16) + (intrptr_t)arg2);
    // The match needs arg2 reused here; indexing D_801B58CC directly gives other registers.
    arg2 = (s16 *)D_801B58CC;
    D_801B497C->unkB8[2].ptr = &arg2[D_801B4980[3]];
    D_801B497C->unkB8[3].word = D_801B4980[4];
    func_80191188(29);
    D_801B4980 += 5;
}

void func_8019F204(void) {
}

void func_8019F20C(s32 arg0, s32 *arg1, s32 *arg2) {
    s16 *operands = D_801B4980;
    s32 *copy = D_801B58CC;
    s32 i;

    arg1 += operands[1] * FUNC_8019F20C_COUNT;
    arg2 += operands[2] * FUNC_8019F20C_COUNT;
    copy += operands[1] * FUNC_8019F20C_COUNT;
    // The match needs all three pointers walked; indexing them changes the registers.
    for (i = 0; i < FUNC_8019F20C_COUNT; i++) {
        s32 value = *arg2++;

        *copy = value;
        *arg1++ = value;
        copy++;
    }
    D_801B4980 += 3;
}

void func_8019F278(void) {
    if (D_801B5848 == 0) {
        s32 value = D_801B4964->unk4A; // The match needs this reused for the rectangle's index.

        if (value & D_801B4964_STRUCT_UNK4A_FLAG_8000) {
            value = D_801B4980[1];
            // The match needs the byte offset added first; indexing unk98 swaps the operands.
            func_800BB024(GET_OFFSET(RECT, D_801B4968->unk98, value * sizeof(RECT)), D_801B4968->unkB4);
            D_801B4980 += 2;
        } else if (value & D_801B4964_STRUCT_UNK4A_FLAG_4000) {
            value = D_801B4980[1];
            func_800BB024(GET_OFFSET(RECT, D_801B4968->unk98, value * sizeof(RECT)),
                          // The match needs the pointer added first; GET_OFFSET swaps the operands.
                          (u16 *)((u8 *)D_801B43FC[D_801B4980[2] & 0x7F] + (D_801B4980[3] << 12)));
            D_801B4980 += 4;
        } else if (value & D_801B4964_STRUCT_UNK4A_FLAG_2000) {
            // The rectangle is stored in the script itself.
            func_800BB024((RECT *)&D_801B4980[1], D_801B4968->unkB4);
            D_801B4980 += 5;
        } else {
            func_8019F5A4();
        }
    } else {
        D_801B4964->unk3E = D_801B497C->unkC8;
    }
}

static void func_8019F3C4(s32 arg0) {
    func_8019F630(arg0);
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019F3E4);

void func_8019F454(void) {
    D_801B4980 += 4;
}

void func_8019F46C(void) {
    D_801B4980 += 3;
}

void func_8019F484(void) {
    D_801B4980 += 5;
}

void func_8019F49C(void) {
}

void func_8019F4A4(void) {
    s32 value = D_801B4980[1];

    if (value != -1) {
        func_80191B14(value);
        D_801B497C->unk8C.pad = D_801B4960->unkF0.fields.unkC.word;
        D_801B497C->unk9E = D_801B4960->unkF0.fields.unk8;
        D_801B497C->unk94.pad = func_80191B8C(value);
    } else {
        D_801B497C->unk8C.pad = 0;
        D_801B497C->unk94.pad = 0;
        D_801B497C->unk9E = 0;
    }
    D_801B4980 += 2;
}

void func_8019F54C(void) {
    D_801B497C->unk8C.pad = D_801B4980[1];
    D_801B497C->unk94.pad = D_801B4980[2];
    D_801B4980 += 3;
}

void func_8019F57C(void) {
}

void func_8019F584(void) {
}

void func_8019F58C(void) {
}

void func_8019F594(void) {
}

void func_8019F59C(void) {
}

static s32 func_8019F5A4(void) {
    s32 result;

    func_801919E4(D_801B4980[1]);
    result = func_801918F0(D_801B4960->unkF0.fields.unk0.rectPtr, D_801B4960->unkF0.fields.unkC.halfPtr);
    if (result == 0) {
        D_801B4980 += 2;
    } else {
        D_801B4964->unk3E = D_801B497C->unkC8;
    }
    return result;
}

static s32 func_8019F630(s32 arg0) {
    if (D_801B5848 == 0) {
        func_80191AA8(D_801B4980[1]);
        arg0 = func_801918F0(D_801B4960->unkF0.fields.unk0.rectPtr, D_801B4960->unkF0.fields.unkC.halfPtr);
        if (arg0 == 0) {
            D_801B4980 += 2;
        } else {
            D_801B4964->unk3E = D_801B497C->unkC8;
        }
    } else {
        D_801B4964->unk3E = D_801B497C->unkC8;
    }
    return arg0;
}

void func_8019F6D0(void) {
    D_801B4B0C_Struct *matrix = func_80191324();
    s32 *src;
    s32 *dst;
    s16 *cell;

    RotMatrix(&D_801B497C->unk94, &matrix->mtx);
    // The match needs both translations copied through pointers.
    src = D_801B4B0C[0].mtx.t;
    dst = matrix->mtx.t;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    MulMatrix2(&D_801B4B0C[0].mtx, &matrix->mtx);
    // matrix is one of the slots 1 to 63 of D_801B4B0C, so matrix[2] is another slot of that array.
    // For slots 62 and 63 the original writes past its end. The match needs the store made through
    // a pointer; assigning the element directly lets gcc load D_801B4980 before the store.
    cell = &matrix[2].mtx.m[1][1];
    *cell = 0;
    D_801B4980 += 2;
}

void func_8019F754(void) {
    D_801B4B0C_Struct *matrix = func_80191324();
    s32 *last;
    s16 *cell;

    SetRotMatrix(&D_801B4B0C[0].mtx);
    SetTransMatrix(&D_801B4B0C[0].mtx);
    RotTrans(&D_801B497C->unk94, (VECTOR *)matrix->mtx.t, &D_801B4960->unkF0.fields.unk0.word);
    matrix->words[0] = D_801B4B0C[0].words[0];
    matrix->words[1] = D_801B4B0C[0].words[1];
    matrix->words[2] = D_801B4B0C[0].words[2];
    matrix->words[3] = D_801B4B0C[0].words[3];
    // The match needs these two stores made through pointers; assigning the fields directly lets gcc
    // load D_801B4968 and D_801B4980 before the stores.
    last = &matrix->words[4];
    *last = D_801B4B0C[0].words[4];
    cell = &matrix->parts.unk12;
    *cell = D_801B4968->unk2;
    D_801B4980 += 2;
}

void func_8019F828(void) {
    D_801B4B0C_Struct *matrix = func_80191324();
    // The match needs this read in its own statement, before D_801B497C is loaded.
    s32 mode = D_801B4964->unk4A >> 12;
    s32 *z;
    s16 *cell;

    MulMatrix0(&D_801B4B0C[0].mtx, func_80191440(&D_801B497C->unk8C, mode), &matrix->mtx);
    matrix->mtx.t[0] = D_801B497C->unk94.vx;
    matrix->mtx.t[1] = D_801B497C->unk94.vy;
    // The match needs these two stores made through pointers; assigning the fields directly lets gcc
    // load D_801B4968 and D_801B4980 before the stores.
    z = &matrix->mtx.t[2];
    *z = D_801B497C->unk94.vz;
    cell = &matrix->parts.unk12;
    *cell = D_801B4968->unk2;
    D_801B4980 += 2;
}

void func_8019F8E0(void) {
    D_801B4B0C_Struct *matrix = func_80191324();
    s16 *cell;

    SetRotMatrix(&D_801B4B0C[0].mtx);
    SetTransMatrix(&D_801B4B0C[0].mtx);
    RotTrans(&D_801B497C->unk94, (VECTOR *)matrix->mtx.t, &D_801B4960->unkF0.fields.unk0.word);
    MulMatrix0(&D_801B4B0C[0].mtx, func_80191440(&D_801B497C->unk8C, D_801B4964->unk4A >> 12), &matrix->mtx);
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801B4980 before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801B4980 += 2;
}

void func_8019F994(void) {
    D_801B4B0C_Struct *matrix = func_80191324();
    D_801B4B0C_Struct *entry = func_801913B4(D_801B4980[2]);
    D_801B4B0C_Struct *base = D_801B4B0C; // the match needs the address in a local
    s32 *dst;
    s16 *cell;

    RotMatrix(&D_801B497C->unk8C, &matrix->mtx);
    MulMatrix(&matrix->mtx, &base->mtx);
    MulMatrix(&matrix->mtx, &entry->mtx);
    // The match needs the translation written through a pointer.
    dst = matrix->mtx.t;
    dst[0] = D_801B497C->unk94.vx;
    dst[1] = D_801B497C->unk94.vy;
    dst[2] = D_801B497C->unk94.vz;
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801B4980 before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801B4980 += 3;
}

void func_8019FA68(void) {
    D_801B4B0C_Struct *matrix = func_80191324();
    // The match needs this read in its own statement, before D_801B497C is loaded.
    s32 mode = D_801B4964->unk4A >> 12;
    // The rotation is copied a word at a time, which a plain MATRIX has no fields for.
    D_801B4B0C_Struct *rotation = (D_801B4B0C_Struct *)func_80191440(&D_801B497C->unk8C, mode);
    s32 *dst;
    s16 *cell;

    matrix->words[0] = rotation->words[0];
    matrix->words[1] = rotation->words[1];
    matrix->words[2] = rotation->words[2];
    matrix->words[3] = rotation->words[3];
    // The match needs these three stores made through pointers; assigning the fields directly lets gcc
    // load D_801B497C, D_801B4968 and D_801B4980 before the stores.
    dst = &matrix->words[4];
    *dst = rotation->words[4];
    matrix->mtx.t[0] = D_801B497C->unk94.vx;
    matrix->mtx.t[1] = D_801B497C->unk94.vy;
    dst = &matrix->mtx.t[2];
    *dst = D_801B497C->unk94.vz;
    cell = &matrix->parts.unk12;
    *cell = D_801B4968->unk2;
    D_801B4980 += 2;
}

void func_8019FB48(void) {
    D_801B4B0C_Struct *matrix = func_80191324();
    s16 *cell;

    SetRotMatrix(&D_801B4B0C[0].mtx);
    SetTransMatrix(&D_801B4B0C[0].mtx);
    RotTrans(&D_801B497C->unk94, (VECTOR *)matrix->mtx.t, &D_801B4960->unkF0.fields.unk0.word);
    RotMatrix(&D_801B497C->unk8C, &matrix->mtx);
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801B4980 before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801B4980 += 2;
}

void func_8019FBD8(void) {
    D_801B4980 += 2;
}

void func_8019FBF0(void) {
    s32 index = D_801B4980[1];
    D_801B497C_Struct *target = func_801911DC(index);
    D_801B4B0C_Struct *matrix = func_80191324();
    func_8019FBF0_saved saved;
    MATRIX *parent;
    MATRIX *local;

    // func_80191324 works on the entry D_801B497C points at, so it is switched to target and back.
    saved.ptr = D_801B497C;
    D_801B497C = target;
    if (index == 0) {
        parent = &D_801B4B0C[0].mtx;
    } else {
        parent = &func_80191324()->mtx;
    }
    D_801B497C = saved.ptr;
    saved.word = D_801B4980[2];
    local = &matrix->mtx;
    if (saved.word != 0) {
        // The script holds a byte offset into the entry. GET_OFFSET adds the operands in the wrong order for the match.
        local = (MATRIX *)((u8 *)D_801B497C + saved.word);
    }
    CompMatrix(parent, local, &matrix->mtx);
    if (D_801B4964->unk4A & D_801B4964_STRUCT_UNK4A_FLAG_8000) {
        matrix->parts.unk12 = D_801B4968->unk2;
    } else {
        matrix->parts.unk12 = 0;
    }
    D_801B4980 += 3;
}

void func_8019FCE8(void) {
    D_801B497C_Struct *target = func_801911DC(D_801B4980[1]);
    D_801B497C_Struct *entry = D_801B497C;
    s16 *cell;
    s32 offset;
    MATRIX *src;
    MATRIX *dst;

    // func_80191324 works on the entry D_801B497C points at, so it is switched to target and back.
    D_801B497C = target;
    // The match needs both offsets read through a pointer; indexing D_801B4980 directly lets gcc read
    // them before the stores to D_801B497C.
    cell = &D_801B4980[2];
    offset = *cell;
    if (offset == 0) {
        src = &func_80191324()->mtx;
    } else {
        src = (MATRIX *)((u8 *)target + offset); // the script holds a byte offset into the entry
    }
    D_801B497C = entry;
    cell = &D_801B4980[3];
    offset = *cell;
    if (offset == 0) {
        dst = &func_80191324()->mtx;
    } else {
        dst = (MATRIX *)((u8 *)entry + offset);
    }
    func_801915C0(dst, src);
    D_801B4980 += 4;
}

void func_8019FDA4(void) {
    s32 value = D_801B4980[1];

    D_801B4980 += 2;
    D_801B497C->unk9C = value;
}

void func_8019FDC8(void) {
    D_801B497C_Struct *from;
    D_801B497C_Struct *to;
    D_801B4B0C_Struct *matrix;
    s16 *cell;

    if (D_801B4980[1] == 0) {
        from = D_801B497C;
    } else {
        from = func_801911DC(D_801B4980[1]);
    }
    if (D_801B4980[2] == 0) {
        to = D_801B497C;
    } else {
        to = func_801911DC(D_801B4980[2]);
    }
    matrix = func_80191324();
    func_801926E8(&from->unk94, &to->unk94, &matrix->mtx);
    if (D_801B4964->unk4A & D_801B4964_STRUCT_UNK4A_FLAG_1000) {
        matrix->mtx.t[0] = to->unk94.vx;
        matrix->mtx.t[1] = to->unk94.vy;
        matrix->mtx.t[2] = to->unk94.vz;
    } else {
        matrix->mtx.t[0] = from->unk94.vx;
        matrix->mtx.t[1] = from->unk94.vy;
        matrix->mtx.t[2] = from->unk94.vz;
    }
    CompMatrix(&D_801B4B0C[0].mtx, &matrix->mtx, &matrix->mtx);
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801B4980 before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801B4980 += 3;
}

void func_8019FF0C(void) {
    MATRIX *base = &D_801B4ACC.mtx;
    MATRIX *local = &D_801B4960->unk20.mtx;
    D_801B4B0C_Struct *result = D_801B554C;
    VECTOR *vec;

    result += D_801B4980[1];
    RotMatrix(&D_801B497C->unk8C, local);
    // The match needs these three calls wrapped in a do { } while (0).
    do {
        MulMatrix0(base, local, &result->mtx);
        SetRotMatrix(base);
        SetTransMatrix(base);
    } while (0);
    vec = (VECTOR *)result->mtx.t;
    RotTrans(&D_801B497C->unk94, vec, &D_801B4960->unkF0.vec.vx);
    // The match needs unk12 reached through vec, so the distance between the two is taken from the struct.
    *(s16 *)((u8 *)vec + (u32)&((D_801B4B0C_Struct *)0)->parts.unk12 - (u32)((D_801B4B0C_Struct *)0)->mtx.t) = 0;
    D_801B4980 += 2;
}

void func_8019FFE8(void) {
    D_801B4B0C_Struct *matrix = func_80191324();
    D_801B4B0C_Struct *base = D_801B554C;
    s16 *cell;

    // The match needs the index added in its own statement; indexing the array
    // directly makes gcc load the index before the address.
    base += D_801B4980[1];
    SetRotMatrix(&base->mtx);
    SetTransMatrix(&base->mtx);
    RotTrans(&D_801B497C->unk94, (VECTOR *)matrix->mtx.t, &D_801B4960->unkF0.fields.unk0.word);
    MulMatrix0(&base->mtx, func_80191440(&D_801B497C->unk8C, D_801B4964->unk4A >> 12), &matrix->mtx);
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801B4980 before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801B4980 += 3;
}

void func_801A00B4(void) {
}

void func_801A00BC(void) {
}

void func_801A00C4(void) {
}

void func_801A00CC(void) {
    s32 x = D_801B4980[1];
    s32 y = D_801B4980[2];
    s32 z = D_801B4980[3];
    s32 baseX = D_801B4ABC.vx;
    s32 baseY = D_801B4ABC.vy;
    s32 baseZ;
    D_801B497C_Struct *entry = D_801B497C;

    // The match needs the first two D_801B4ABC fields read before the first store and vz after it.
    entry->unk50[0].word = (x - baseX) << 16;
    baseZ = D_801B4ABC.vz;
    entry->unk50[1].word = (y - baseY) << 16;
    entry->unk50[2].word = (z - baseZ) << 16;
    func_80193410();
    D_801B4980 += 4;
}

#ifdef NON_MATCHING
void func_801A0154(void) {
    D_801B497C_Struct *entry = D_801B497C;
    D_801B497C_Struct *parent;
    // gte_ldtr copies whole registers, so the halfwords are widened here first.
    s32 x;
    s32 y;
    s32 z;

    D_801B497C = func_801911DC(D_801B4980[1]);
    parent = func_801911DC(D_801B497C->unk9C);
    SetRotMatrix(func_80191440(&parent->unk8C, D_801B4980[2]));
    x = parent->unk94.vx;
    y = parent->unk94.vy;
    z = parent->unk94.vz;
    gte_ldtr(x, y, z);
    RotTrans(&D_801B497C->unk94, &D_801B4960->unkF0.vec, &D_801B4960->unkF0.vec.pad);
    entry->unk50[3].word = D_801B4960->unkF0.vec.vx << 16;
    D_801B497C = entry;
    entry->unk50[4].word = D_801B4960->unkF0.vec.vy << 16;
    entry->unk50[5].word = D_801B4960->unkF0.vec.vz << 16;
    D_801A1C48[entry->unk18.bytes[0]]();
    D_801B4980 += 3;
}
#else
INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801A0154);
#endif

void func_801A0270(void) {
    D_801B497C_Struct *target;
    BattleEffectSlot *slot;
    struct EffectAttachment *attach;
    func_801A0270_parent parent;
    D_801B4B0C_Struct *matrix;
    s16 *cell;
    s32 offset;
    s32 joint;
    s32 length;
    s32 scale;
    s32 value; // the match needs this local reused for the top bits of unk4A and the table index

    if (D_801B4964->unk4A & D_801B4964_STRUCT_UNK4A_FLAG_400) {
        slot = D_801B4970->unk60[D_801B497C->unk18.bytes[3]];
        attach = &slot->unk060;
        parent.mtx = &slot->mtx;
    } else {
        target = func_801911DC(D_801B4980[1]);
        parent.block = target->unkB8[1].unkBCPtr;
        if (parent.block == NULL) {
            goto skip; // Putting the code at skip here and returning breaks the match.
        }
        attach = (struct EffectAttachment *)&parent.block->unk10; // the block ends before unk00C, which isn't read here
        parent.mtx = NULL;
    }
    if (D_801B4964->unk4A & D_801B4964_STRUCT_UNK4A_FLAG_800) {
        offset = D_801B4980[2];
        // The match needs this read through a pointer; indexing D_801B4980 lets gcc move it after the update.
        cell = &D_801B4980[3];
        length = *cell;
        D_801B4980 += 4;
        joint = offset & 0xFF;
        offset = (u16)offset >> 8;
        scale = length << 4;
    } else {
        offset = 0;
        scale = 4096;
        joint = D_801B497C->unk8C.vx;
        D_801B4980 += 2;
    }
    if (parent.mtx == NULL) {
        parent.view = &((func_801A0270_view *)D_801B4960)->unk60;
        // The match needs the same local for this source and the matrix written below, which is why it is cast.
        matrix = (D_801B4B0C_Struct *)D_801B54CC;
        parent.view->unk0.words[0] = matrix->words[0];
        parent.view->unk0.words[1] = matrix->words[1];
        parent.view->unk0.words[2] = matrix->words[2];
        parent.view->unk0.words[3] = matrix->words[3];
        // The match needs the last word stored through a cast; storing to words[4] lets gcc load D_801B497C first.
        *(s32 *)&parent.view->unk0.mtx.m[2][2] = matrix->words[4];
        parent.view->unk0.mtx.t[0] = D_801B497C->unk94.vx;
        parent.view->unk0.mtx.t[1] = D_801B497C->unk94.vy;
        parent.view->unk0.mtx.t[2] = D_801B497C->unk94.vz;
        parent.view->unk20.vx = target->unk8C.vx << 4;
        parent.view->unk20.vy = target->unk8C.vy << 4;
        parent.view->unk20.vz = target->unk8C.vz << 4;
        ScaleMatrix(parent.mtx, &parent.view->unk20);
    }
    func_800BC420(attach);
    parent.mtx = func_801921F8(attach, joint, scale, parent.mtx);
    value = D_801B4964->unk4A >> 12;
    switch (value) {
    case 2:
        if (offset == 0) {
            matrix = func_80191324();
        } else {
            // The match needs the pointer added first; GET_OFFSET swaps the operands.
            matrix = (D_801B4B0C_Struct *)((u8 *)D_801B497C + offset);
        }
        func_801915C0(&matrix->mtx, parent.mtx);
        matrix->mtx.t[0] = D_801B4960->unkF0.vec.vx;
        matrix->mtx.t[1] = D_801B4960->unkF0.vec.vy;
        matrix->mtx.t[2] = D_801B4960->unkF0.vec.vz;
        break;
    case 1:
        matrix = func_80191324();
        func_801915C0(&matrix->mtx, parent.mtx);
        matrix->mtx.t[0] = D_801B4960->unkF0.vec.vx;
        matrix->mtx.t[1] = D_801B4960->unkF0.vec.vy;
        matrix->mtx.t[2] = D_801B4960->unkF0.vec.vz;
        CompMatrix(&D_801B4B0C[0].mtx, &matrix->mtx, &matrix->mtx);
        matrix->parts.unk12 = 0;
        break;
    default:
        D_801B497C->unk50[3].word = D_801B4960->unkF0.vec.vx << 16;
        D_801B497C->unk50[4].word = D_801B4960->unkF0.vec.vy << 16;
        D_801B497C->unk50[5].word = D_801B4960->unkF0.vec.vz << 16;
        value = D_801B497C->unk18.bytes[0];
        D_801A1C48[value]();
        break;
    }
    return;

skip:
    if (D_801B4964->unk4A & D_801B4964_STRUCT_UNK4A_FLAG_800) {
        D_801B4980 += 4;
    } else {
        D_801B4980 += 2;
    }
}

void func_801A05E0(void) {
}

void func_801A05E8(void) {
}

void func_801A05F0(void) {
    D_801B497C->unkB8[1].ptr = NULL;
    D_801B497C->unkCC &= 0x2FFFFFF;
    D_801B497C->unkD8 = func_801916FC(D_801B4980[1]);
    func_80191188(1);
    D_801B4980 += 2;
}

void func_801A066C(void) {
    func_801A05F0();
    D_801B497C->unk1C = 2;
}

void func_801A0698(void) {
    s16 *dest;

    func_801A05F0();
    D_801B497C->unk1C = 9;
    // The match needs a pointer to the field; a direct store is moved after the D_801B4980 update.
    dest = &D_801B497C->unkB8[2].half[1];
    *dest = *D_801B4980++;
}

void func_801A06E0(void) {
    D_801B497C->unkCC = (D_801B497C->unkCC & D_801B497C_STRUCT_UNKCC_FLAG_2000000) | 0x808080;
    D_801B497C->unkD8 = func_801916FC(D_801B4980[2]);
    D_801B497C->unkB8[0].word = D_801B4980[3] << 4;
    D_801B497C->unkB8[1].ptr = NULL;
    func_80191188(D_801B4980[1]);
    D_801B4980 += 4;
}

void func_801A0778(void) {
    D_801B497C->unkB8[1].ptr = NULL;
    D_801B497C->unkCC &= 0x2FFFFFF;
    D_801B497C->unkD8 = func_801916FC(D_801B4980[1]);
    func_80191188(D_801B4964->unk4A >> 9);
    D_801B4980 += 2;
}

void func_801A0800(void) {
    D_801B497C->unkB8[1].ptr = D_801B4980 + 1;
    D_801B4980 += 4;
}

void func_801A0824(void) {
}

void func_801A082C(void) {
}

void func_801A0834(void) {
}

void func_801A083C(void) {
    D_801B497C_Struct *temp;

    D_801B497C->unkB8[0].word = D_801B4980[1];
    func_80191188(2);
    temp = D_801B497C;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801B4980 += 2;
}

void func_801A08A4(void) {
    func_801A083C();
    D_801B497C->unk1C = 3;
}

void func_801A08D0(void) {
    D_801B497C_Struct *temp;

    D_801B497C->unkB8[0].word = D_801B4980[1];
    func_8019114C(D_801B4964->unk42);
    temp = D_801B497C;
    temp->unk1C = 11;
    temp->unkCC = 0x40000000;
    D_801B4980 += 2;
}

void func_801A0948(void) {
    s32 index = D_801B4980[1];
    D_801B497C_Struct *source;
    D_801B497C_Struct *entry;
    s32 value;

    D_801B497C->unkB8[0].word = index;
    source = func_801911DC(index);
    func_8019114C(D_801B4964->unk42);
    entry = D_801B497C;
    entry->unk1C = 4;
    entry->unkCC = (entry->unkCC & D_801B497C_STRUCT_UNKCC_FLAG_2000000) | D_801B497C_STRUCT_UNKCC_FLAG_20000000;
    value = source->unk8C.vy;
    D_801B497C->unkB8[1].word = func_80191674(value);
    D_801B497C->unkB8[2].word = func_80191674(value);
    D_801B497C->unkB8[3].word = func_80191674(value);
    D_801B4980 += 2;
}

void func_801A0A10(void) {
    s32 red;
    s32 green;
    s32 blue;

    D_801B497C->unkB8[0].word = D_801B4980[1];
    red = D_801B4980[2];
    green = D_801B4980[3] << 8;
    blue = D_801B4980[4] << 16;
    D_801B497C->unkB8[1].word = red | green | blue;
    red = D_801B4980[5];
    green = D_801B4980[6] << 8;
    blue = D_801B4980[7] << 16;
    D_801B497C->unkB8[2].word = red | green | blue;
    D_801B497C->unkCC = (D_801B497C->unkCC & D_801B497C_STRUCT_UNKCC_FLAG_2000000) |
                        D_801B497C_STRUCT_UNKCC_FLAG_8000000 | D_801B497C_STRUCT_UNKCC_FLAG_10000000 |
                        D_801B497C_STRUCT_UNKCC_FLAG_20000000;
    D_801B497C->unk1C = 26;
    D_801B497C->unk18.bytes[0] = 0;
    func_8019114C(D_801B4964->unk42);
    D_801B4980 += 8;
}

void func_801A0ADC(void) {
}

void func_801A0AE4(void) {
    s32 value = D_801B4980[1];

    if (value == -1) {
        value = 0;
    }
    D_801B497C->unkE1 = value;
    D_801B4980 += 2;
}

void func_801A0B24(void) {
    SetFarColor(D_801B497C->unk8C.vx, D_801B497C->unk8C.vy, D_801B497C->unk8C.vz);
    SetFogNear(D_801B497C->unk94.vx, D_801B497C->unk94.vy);
    D_801B4980++;
}

void func_801A0B8C(void) {
    SetFarColor(D_801B497C->unk8C.vx, D_801B497C->unk8C.vy, D_801B497C->unk8C.vz);
    SetFogFar(D_801B497C->unk94.vx, D_801B497C->unk94.vy);
    D_801B4980++;
}

#ifdef NON_MATCHING
void func_801A0BF4(void) {
    D_801B4980 += 2;
}
#else
INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801A0BF4);
#endif

void func_801A0C0C(void) {
    s32 i;
    // The match needs value, word and dst to be reused for the unrelated steps below.
    s32 value;
    s32 *word;
    s32 *dst;
    s32 (*unkD8)[2];
    s32 (*unk120)[2];
    BattleEffectSlot *slot;

    word = &D_801B4978->unk8.word;
    *word = 0x80000000;
    D_801B4968->unk74.ptr = D_801B4968->unk70;
    word = (s32 *)D_801B43FC[1];
    value = word[7];
    D_801B497C = D_801B4968->unk90 = (D_801B497C_Struct *)((u8 *)word + value);
    dst = (s32 *)D_801B4A0C;
    word = (s32 *)D_801B498C;
    value = -1;
    // Both byte lists are filled a word at a time. The match needs i to count bytes.
    for (i = 0; i < D_801B4A0C_COUNT; i += sizeof(s32)) {
        *(s32 *)((u8 *)word + i) = *(s32 *)((u8 *)dst + i) = value;
    }
    D_801B498C[0] = 0;
    D_801B4970->unk18 = 1;
    // unk40 and unk14 are cleared through word because a direct store doesn't match.
    word = &D_801B4970->unk40.word;
    *word = 0;
    D_801B4970->unk0 = -0x8000;
    D_801B4970->unk2 = 0;
    D_801B4970->unk1A = 0;
    D_801B4978->unkC.word = 0x04000080;
    D_801B4970->unk38 = 8;
    word = &D_801B4970->unk14.word;
    *word = 0;
    D_801B4970->unk3A = 0;
    D_801B5848 = 0;
    D_801B5849 = 0xFF;
    D_801B4964->unk45 = 0;
    D_801B4968->unkA2 = 0;
    D_801B4970->unk168[2] = 0;
    D_801B4970->unk168[1] = 0;
    D_801B4970->unk168[0] = 0;
    // Indexing word here makes the compiler clear the array backwards.
    word = (s32 *)D_801B530C;
    for (i = 0; i < D_801B530C_COUNT / 2; i++) {
        *word++ = 0;
    }
    // Indexing D_801B497C or walking it with a struct pointer doesn't match.
    word = D_801B497C->unk0;
    for (i = 0; i < D_801B4970->unk38; i++) {
        *word = 0;
        word += sizeof(D_801B497C_Struct) / sizeof(s32);
    }
    func_80190FB4(0);
    D_801B497C->unk12 = 0;
    func_801A106C();
    // The match needs word for unk84 here, so its entries are indexed by hand.
    word = D_801B4970->unk84[0].words;
    unkD8 = D_801B4970->unkD8;
    unk120 = D_801B4970->unk120;
    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        slot = &D_800EF2D0[i];
        D_801B4970->unk60[i] = slot;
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
    D_801B497C->unk0[0] = (s32)D_801B4968->unk94;
}

static void func_801A0E38(void) {
    D_801B4978->unk0 = 1;
    func_801A0C0C();
}

void func_801A0E64(void) {
    func_801A0E64_value value;
    D_801B497C_Struct *entry;
    s32 *word;
    s32 i;

    if (D_801B4968->unkD0 < D_801B4968->unkD1) {
        value.ptr = D_801B4980;
        entry = D_801B497C;
        D_801B4968->unkD0++;
        func_801A0C0C();
        D_801B4980 = value.ptr;
        D_801B497C = entry;
        // The match needs the pointer stepped here; indexing it moves the load.
        value.word = *++value.ptr;
        // The offset is in bytes.
        D_801B4980 = (s16 *)((u8 *)D_801B4980 + value.word);
        D_801B4964->unk44 = 0;
        D_801B4964->unk3E = 0;
    } else {
        // The byte list is filled a word at a time. Indexing word here makes the compiler fill it backwards.
        word = (s32 *)D_801B498C;
        value.word = -1;
        for (i = 0; i < D_801B498C_COUNT / 4; i++) {
            *word++ = value.word;
        }
        // unk8 is cleared through word because a direct store doesn't match.
        word = &D_801B4978->unk8.word;
        *word = 0;
        D_801B4980 = NULL;
        D_801B497C->unk0[0] = D_801B497C->unk0[1] = D_801B497C->unk0[2] = 0;
        D_801B4964->unk3E = -1;
        D_801B4970->unk18 = 0;
        D_801B4970->unk1A = 4;
    }
}

void func_801A0F74(void) {
    s32 count = D_801B4970->unk1A;

    if (count > 0) {
        D_801B4970->unk1A = count - 1;
        return;
    }
    func_801A104C();
    if (D_801B4968->unk70 != NULL) {
        D_801B4968->unk74.ptr = NULL;
        D_801B4968->unk70 = NULL;
    }
}

void func_801A0FD8(void) {
    if (D_801B4968->unkD0 >= D_801B4968->unkD1) {
        // The offset is in bytes.
        D_801B4980 = (s16 *)((u8 *)D_801B4980 + D_801B4980[1]);
    } else {
        D_801B4968->unkD0++;
        func_801A106C();
        D_801B4980 += 2;
    }
}

static void func_801A104C(void) {
    s32 *unk8 = &D_801B4978->unk8.word; // a D_801B4978_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801B4978->unk0 = 0;
    D_801B4970->unk1A = 0;
}

static void func_801A106C(void) {
    EffectAnimSet *animSet;
    EffectAnim *anim;
    func_801A106C_result result;
    BattleEffectSlot *entry;
    SubEntry *part;
    s16 *dest;
    s32 i;
    s32 count;
    s32 seen;
    s32 value; // The match needs this reused for the byte offset and the bit.

    value = D_801B4968->unkD0;
    animSet = D_801B4968->unkC0;
    value *= sizeof(EffectAnim);
    anim = animSet->anims;
    anim = GET_OFFSET(EffectAnim, anim, value);
    D_801B4968->unkCC = anim;
    result.anim = anim;
    D_801B4970->unk44 = animSet->slot;
    D_801B4970->unk48[0] = animSet->anims->parts->half[0].unk0;
    for (i = 0, entry = D_800EF2D0, dest = D_801B4970->unk4E; i < D_800EF2D0_COUNT; entry++, dest++, i++) {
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
            D_801B4970->unk48[count] = result.word;
            seen |= value;
            D_801B4970->unkCC[result.word] = count;
            count++;
        }
    }
    D_801B497C->unk18.bytes[3] = D_801B4970->unk48[0];
    D_801B4970->unk40.parts.unk1 = count;
}

// The match needs the gotos here. With loops, gcc loads the globals' addresses before the loop, and with the code
// after run_script nested in its if, that code isn't placed at the end.
static void func_801A1178(void) {
    s32 value; // The match needs this reused for the list entry, the wait and the script halfword.
    s32 script;

    D_801B4964->unk3E = 0;
    D_801B4964->unk4C = D_801B4964->unk38;
    D_801B4964->unk44 = 0;
next_entry:
    value = D_801B498C[D_801B4964->unk44];
    if (value == D_801B498C_VALUE_FF) {
        return;
    }
    if (D_801B4964->unk45 == 0 || value & D_801B498C_FLAG_80) {
        D_801B4964->unk42 = value & ~D_801B498C_FLAG_80;
        // The match needs the byte offset added first; indexing swaps the operands.
        D_801B497C = GET_OFFSET(D_801B497C_Struct, D_801B4968->unk90,
                                D_801B4964->unk42 * sizeof(D_801B497C_Struct));
        D_801B4964->unk43 = 0;
        do {
            // unk0 holds addresses as s32.
            script = D_801B497C->unk0[D_801B4964->unk43];
            D_801B4980 = (s16 *)script;
            if (PSX_IS_PTR(script)) {
                goto run_script;
            }
        script_done:
            D_801B4964->unk43++;
        } while (D_801B4964->unk43 < D_801B497C_STRUCT_UNK0_COUNT);
    }
    D_801B4964->unk44++;
    goto next_entry;

run_script:
    value = D_801B497C->unkC[D_801B4964->unk43];
    if (value > 0) {
        value -= D_801B497C->unkC8;
        D_801B497C->unkC[D_801B4964->unk43] = value;
    } else {
    loop:
        value = *D_801B4980;
        D_801B4964->unk4A = value;
        // The match needs the mask in its own statement.
        value &= D_801B4964_STRUCT_UNK4A_MASK_1FF;
        D_801A1FD8[value]();
        if (D_801B4964->unk3E == 0) {
            goto loop;
        }
        value = D_801B4964->unk3E - D_801B497C->unkC8;
        D_801B497C->unkC[D_801B4964->unk43] += value;
        D_801B4964->unk3E = 0;
        D_801B497C->unk0[D_801B4964->unk43] = (s32)D_801B4980;
    }
    goto script_done;
}

void func_801A1370(void) {
    D_801B4964->unk3E = (D_801B4964->unk4A >> 9) << 7;
    D_801B4980++;
}

static void func_801A139C(void) {
    s32 i;
    s32 value; // The match needs this reused for unk42 and unk12.
    u16 *entry;

    if (D_801B4964->unk43 == 0) {
        D_801B497C->unk0[0] = 0;
        D_801B497C->unk0[1] = 0;
        D_801B497C->unk0[2] = 0;
        // The first two halfwords of unkC are cleared as one packed word.
        *(s32 *)D_801B497C->unkC = 0;
        value = D_801B4964->unk42;
        func_80191030(value);
        func_801910EC(value);
        D_801B4980 = NULL;
        D_801B4970->unk18--;
        D_801B4964->unk3E = D_801B497C->unkC8;
        D_801B4964->unk44--;
        value = D_801B497C->unk12;
        // The match needs the entries read as unsigned through a pointer walk; indexing the array doesn't match.
        entry = (u16 *)D_801B530C;
        for (i = 0; i < D_801B530C_COUNT; i++, entry++) {
            if (value == *entry) {
                *entry = 0;
                return;
            }
        }
    } else {
        D_801B4980 = NULL;
        D_801B4964->unk3E = -0x8000;
    }
}

void func_801A1498(void) {
    if (func_801911DC(D_801B4980[1]) == D_801B4968->unk90) {
        func_801A139C();
    } else {
        D_801B4964->unk3E = 0x80;
    }
}

void func_801A14FC(void) {
}

void func_801A1504(void) {
    if (D_801B4968->unk0 & D_801B4968_STRUCT_UNK0_FLAG_8000) {
        D_801B4980 += 2;
    } else {
        // The offset is in bytes.
        D_801B4980 = (s16 *)((u8 *)D_801B4980 + D_801B4980[1]);
    }
}

void func_801A155C(void) {
    if (D_801B4968->unk0 & D_801B4968_STRUCT_UNK0_FLAG_8000) {
        // The offset is in bytes.
        D_801B4980 = (s16 *)((u8 *)D_801B4980 + D_801B4980[1]);
    } else {
        D_801B4980 += 2;
    }
}

void func_801A15B4(void) {
    D_801B4980 += 2;
}

void func_801A15CC(void) {
    if (D_801B4968->unk0 & D_801B4968_STRUCT_UNK0_FLAG_2000) {
        D_801B4980 += 2;
    } else {
        // The offset is in bytes.
        D_801B4980 = (s16 *)((u8 *)D_801B4980 + D_801B4980[1]);
    }
}

void func_801A1624(void) {
    s32 value = func_801916CC(D_801B4980[1]) * D_801B497C->unkC8;

    D_801B4980 += 2;
    if (value != 0) {
        D_801B4964->unk3E = value;
    }
}

void func_801A1698(void) {
    s32 value = D_801B4980[1];

    value *= D_801B4970->unkCC[D_801B497C->unk18.bytes[3]];
    D_801B4980 += 2;
    D_801B4964->unk3E = value << 7;
}

void func_801A16E8(void) {
    D_801B4960->unkF0.fields.unk0.word = D_801B497C->unkB8[3].word;
    func_80191638();
    D_801B4980++;
}

// The match needs the gotos here. With loops, gcc loads the globals' addresses before the loop, and with the code
// after run_script nested in its if, that code isn't placed at the end.
static void func_801A172C(void) {
    s32 value; // The match needs this reused for the list entry, the wait and the script halfword.
    s32 script;

    D_801B4964->unk3E = 0;
    D_801B4964->unk44 = 0;
next_entry:
    value = D_801B498C[D_801B4964->unk44];
    if (value == D_801B498C_VALUE_FF) {
        return;
    }
    if (D_801B4964->unk45 == 0 || value & D_801B498C_FLAG_80) {
        D_801B4964->unk42 = value & ~D_801B498C_FLAG_80;
        // The match needs the byte offset added first; indexing swaps the operands.
        D_801B497C = GET_OFFSET(D_801B497C_Struct, D_801B4968->unk90,
                                D_801B4964->unk42 * sizeof(D_801B497C_Struct));
        D_801B4964->unk43 = 0;
        do {
            // unk0 holds addresses as s32.
            script = D_801B497C->unk0[D_801B4964->unk43];
            D_801B4980 = (s16 *)PSX_KUSEG_ADDR(script);
            if (PSX_IS_KUSEG(script)) {
                goto run_script;
            }
        script_done:
            D_801B4964->unk43++;
        } while (D_801B4964->unk43 < D_801B497C_STRUCT_UNK0_COUNT);
    }
    D_801B4964->unk44++;
    goto next_entry;

run_script:
    value = D_801B497C->unkC[D_801B4964->unk43];
    if (value > 0) {
        value -= D_801B497C->unkC8;
        D_801B497C->unkC[D_801B4964->unk43] = value;
    } else {
    loop:
        value = *D_801B4980;
        D_801B4964->unk4A = value;
        // The match needs the mask in its own statement.
        value &= D_801B4964_STRUCT_UNK4A_MASK_1FF;
        D_801A1FD8[value]();
        if (D_801B4964->unk3E == 0) {
            goto loop;
        }
        value = D_801B4964->unk3E - D_801B497C->unkC8;
        D_801B497C->unkC[D_801B4964->unk43] += value;
        D_801B4964->unk3E = 0;
        D_801B497C->unk0[D_801B4964->unk43] = PSX_KUSEG_AS((s32)D_801B4980, D_801B497C->unk0[D_801B4964->unk43]);
    }
    goto script_done;
}

void func_801A191C(void) {
    D_801B4968->unkA0 = 0x26F;
}
