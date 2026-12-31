/**
 * @file effect_202.c
 * @brief Bahamut Summon (Mega Flare)
 */
#include "effect/tail_func_801A5744.h"
#include "effect/link_func_801A3F88.h"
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
#include "effect/effect_202.h"
#include "cd.h"
#include "snd_init.h"
#include "battle/bc_object17.h"
#include "battle/bc_object2.h"
#include "effect/gte_func_801934CC.h"
#include "btl_transition.h"
#include "peripherals/vibration.h"
#include "battle/bc_object12b.h"
#include "effect/gte_func_801A459C.h"

#define FUNC_80198ADC_CODE_68000000 0x68000000
#define FUNC_80198ADC_FLAG_1 0x1
#define FUNC_80198ADC_MASK_3FFC 0x3FFC
#define FUNC_80198E78_VALUE_3C000000 0x3C000000
#define FUNC_80198E78_VALUE_3C808080 0x3C808080

// The match needs one local for both the script pointer and the vertices.
typedef union {
    s16 *ptr;
    D_801BBE08_Struct_Unk74_Vertex *vertex;
} func_80198E78_data;

typedef struct {
    /** 0x00 */ u8 pad0[0xC0];
    /** 0xC0 */ D_801BBE00_Struct_Unk20 unkC0[2];
} func_801966B0_view;

typedef union {
    s32 word;
    s16 *ptr;
} func_801966B0_index;

// The match needs one local for the file, the counter and the vectors written; separate ones change the registers.
typedef union {
    D_801BB89C_Struct *file;
    s32 word;
    SVECTOR *vector;
} func_8019BE7C_value;

// The match needs one local for both the entry and the script pointer.
typedef union {
    D_801BBE1C_Struct *entry;
    s16 *args;
} func_8019BE7C_source;

void func_80195D8C(u32 arg0, u32 arg1, CVECTOR *arg2);
void func_80196D4C(s32 arg0, D_801BBE1C_Struct_UnkBC_Struct2 *arg1, D_801BBE08_Struct_Unk74_Struct *arg2, s32 arg3);

u32 func_8019229C(u32 arg0, s32 arg1);

#define FUNC_801A17B8_VALUE_2C000000 0x2C000000

#define FUNC_80196D4C_VALUE_3C000000 0x3C000000

typedef union {
    s32 word;
    u32 *ptr;
} func_80196D4C_offset;

typedef union {
    s32 word;
    POLY_FT4 *ft4;
    POLY_GT4 *gt4;
} func_80196D4C_prim;

#define FUNC_80195D8C_VALUE_38000000 0x38000000

#define FUNC_80195D8C_MASK_2FFFFFF 0x2FFFFFF

#define FUNC_80195D8C_CODE_G4 0x3A

#define D_801BBE20_VALUE_7654 0x7654
#define D_801BBE2C_FLAG_80 0x80
#define D_801BBE2C_VALUE_FF 0xFF
#define D_801BBEAC_VALUE_FF 0xFF
#define D_801BBEAC_FLAG_80 0x80
#define FUNC_801911DC_VALUE_FFF0 0xFFF0
#define FUNC_801911DC_FLAG_4000 0x4000
#define FUNC_801911DC_MASK_3FFF 0x3FFF
#define FUNC_801911DC_MASK_3 0x3
#define FUNC_80191440_COUNT 6
#define FUNC_80191A14_FLAG_8000 0x8000
#define FUNC_80191A14_MASK_7F00 0x7F00
#define FUNC_80191A14_MASK_FF 0xFF
#define FUNC_80191A14_MASK_2FFFFFF 0x2FFFFFF
#define FUNC_80191A14_VALUE_2C000000 0x2C000000
#define FUNC_80199C20_CODE_FT4 0x2C000000
#define FUNC_80191B4C_COUNT 12
#define FUNC_80191EC0_FLAG_8000 0x8000
#define FUNC_801926D8_MAX 10000
#define FUNC_8019379C_COUNT 6
#define FUNC_801944C4_MASK_FFF 0xFFF
#define FUNC_80194994_COUNT 0xFFF
#define FUNC_801993F8_SIZE 20
#define FUNC_8019A860_COUNT 4
#define FUNC_8019A924_COUNT 4
#define FUNC_8019AEC0_COUNT 3
#define FUNC_8019B010_SIZE 16
#define FUNC_8019BB98_VALUE_8 8
#define FUNC_8019BCC0_COUNT 3
#define FUNC_8019C128_FLAG_8000 0x8000
#define FUNC_8019C128_MASK_7FFF 0x7FFF
#define FUNC_8019C1CC_FLAG_20 0x20
#define FUNC_8019C1CC_FLAG_80 0x80
#define FUNC_8019C1CC_MASK_1F 0x1F
#define FUNC_8019C1CC_MASK_7F 0x7F
#define FUNC_8019C1CC_MASK_7FFF 0x7FFF
#define FUNC_8019C1CC_VALUE_363 363
#define FUNC_8019C1CC_VALUE_FF 0xFF
#define FUNC_8019CC70_MASK_3FFF 0x3FFF
#define FUNC_8019D044_COUNT 6
#define FUNC_8019D044_MASK_F 0xF
#define FUNC_8019D044_OFFSET 10
#define FUNC_8019DD90_VALUE_61 0x61
#define FUNC_8019DE8C_OUTER_COUNT 2
#define FUNC_8019DE8C_INNER_COUNT 3
#define FUNC_8019E9FC_COUNT 4
#define FUNC_8019EFD4_VALUE_3 3
#define FUNC_8019FD4C_COUNT 128

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ s16 unk4;
} func_801962C0_point;

typedef union {
    s32 word;
    u32 *ot;
} func_801962C0_depth;

// The mesh and the attachment of a D_800EF738 entry, which BattleTint has as bytes.
typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ EffectMesh unk4;
    /** 0x14 */ struct EffectAttachment unk14;
    /** 0x28 */ u8 pad28[0x4];
} func_80191758_tint;

typedef struct {
    /** 0x000 */ D_801BBE00_Struct unk0;
    /** 0x100 */ D_801BBE04_Struct unk100;
    /** 0x150 */ u8 pad150[0x30];
} func_80190184_scratch;

/**
 * func_80191440, func_8019317C, func_801989FC, func_801994B8 and func_80199628 lay the end of
 * D_801BBE00_Struct out differently: their matrix at 0xE0 overlaps both unkD0 and unkF0, and at 0xC0 the matrix
 * of the first and the scale vector of the last two overlap unkD0, so no field of the shared struct can hold them.
 */
typedef struct {
    /** 0x00 */ u8 pad0[0xC0];
    /** 0xC0 */ D_801BBE00_Struct_Unk20 unkC0[2];
} func_80199628_view;

/**
 * func_80192544 keeps four vectors in a row from 0xD0. The first two cover the memory where D_801BBE00_Struct has the
 * matrix unkD0, and the last two that of unkF0.
 */
typedef struct {
    /** 0x00 */ u8 pad0[0xD0];
    /** 0xD0 */ VECTOR unkD0[4];
} func_80192544_view;

/**
 * func_801926D8 keeps three vectors in a row from 0xD0, the last one in unkF0. The first two cover the memory
 * where D_801BBE00_Struct has the matrix unkD0.
 */
typedef struct {
    /** 0x00 */ u8 pad0[0xD0];
    /** 0xD0 */ VECTOR unkD0[3];
} func_801926D8_view;

// The match needs func_80195BD0 to read D_801BBE00 as a struct member; gcc moves a plain read above the stores
// before it.
typedef struct {
    /** 0x00 */ D_801BBE00_Struct *unk0;
} func_80195BD0_view;

typedef union {
    struct {
        /** 0x00 */ u8 pad0[0xD4];
        /** 0xD4 */ VECTOR unkD4;
    } vector;
    struct {
        /** 0x00 */ u8 pad0[0xE0];
        /** 0xE0 */ D_801BBFAC_Struct unkE0;
    } matrix;
} func_801930B0_view;

// func_8019379C copies six words in a row from 0xB0, where D_801BBE1C_Struct has both unkB0 and unkB8.
typedef struct {
    /** 0x00 */ u8 pad0[0xB0];
    /** 0xB0 */ s32 unkB0[FUNC_8019379C_COUNT];
} func_8019379C_entry;

// func_8019379C keeps six words in a row from 0x30, where D_801BBE00_Struct has the end of unk20, unk40 and unk44.
typedef struct {
    /** 0x00 */ u8 pad0[0x30];
    /** 0x30 */ s32 unk30[FUNC_8019379C_COUNT];
} func_8019379C_scratch;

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
} func_801944C4_triangle;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
} func_801944C4_quad;

// The match needs one local for both the compared value and the address of D_801BBFAC; with two, the last
// address is loaded into another register.
typedef union {
    s32 word;
    D_801BBFAC_Struct *matrix;
} func_80191324_value;

// The match needs one local for both the list searched and the entry returned; with two, the list's address is
// loaded into another register.
typedef union {
    u8 *list;
    D_801BBFAC_Struct *matrix;
} func_801913B4_value;

// The match needs one local for both the word copied to and the matrix built there afterwards.
typedef union {
    s32 *words;
    MATRIX *mtx;
} func_80191440_matrix;

// The match needs one local for the words cleared at the start and the file read after them.
typedef union {
    s32 *words;
    D_801BB89C_Struct *file;
} func_80190234_word;

// The match needs one local for both the file read and the matrix copied to; with two, the registers differ.
typedef union {
    D_801BB89C_Struct *file;
    D_801BC96C_Struct *matrix;
} func_80190234_data;

// The match needs one local for both the index passed in and the pointer returned.
typedef union {
    s32 word;
    u8 *ptr;
} func_80190B44_result;

typedef union {
    D_801BBE1C_Struct *ptr;
    s32 word;
} func_801A0824_saved;

// The match needs one local for both the list index and the saved D_801BBE1C; with two, gcc merges the saved
// pointer with the local it is copied from.
typedef union {
    D_801BBE1C_Struct *ptr;
    s32 word;
} func_8019EBD8_saved;

// The match needs one local for both the copy's destination and the old value of the counter; with two, the
// copy's pointers swap registers.
typedef union {
    s32 *words;
    s32 word;
} func_8019EBD8_dst;

// The match needs one local for both the picked entry and the first byte of each of its parts.
typedef union {
    EffectAnim *anim;
    s32 word;
} func_801A1D88_result;

// The match needs one local for the saved D_801BBE20, the script's byte offset and the fill value; with separate
// ones, the registers differ.
typedef union {
    s16 *ptr;
    s32 word;
} func_801A1B80_value;

// The match needs one local for both the table entry and the script pointer.
typedef union {
    D_801A2F94_Struct *entry;
    s16 *ptr;
} func_8019D044_src;

// The match needs one local for the unk50 entry, the script pointer and the compared value; with separate ones,
// the registers differ.
typedef union {
    D_801BBE1C_Struct_Unk50 *entry;
    s16 *ptr;
    s32 word;
} func_8019C7A0_limit;

typedef struct {
    /** 0x00 */ D_801BBFAC_Struct unk0;
    /** 0x20 */ VECTOR unk20;
} func_801A0EA4_view_Unk60;

// func_801A0EA4 builds a matrix at 0x60 and a scale vector at 0x80, where D_801BBE00_Struct has unk64 and unk6C.
typedef struct {
    /** 0x00 */ u8 pad0[0x60];
    /** 0x60 */ func_801A0EA4_view_Unk60 unk60;
} func_801A0EA4_view;

// The match needs one local for the block read from unkB8, the matrix built in D_801BBE00 and the matrix passed on.
typedef union {
    D_801BBE1C_Struct_UnkBC_Struct *block;
    func_801A0EA4_view_Unk60 *view;
    MATRIX *mtx;
} func_801A0EA4_parent;

// The match needs one local for both the script pointer and the copy's destination, and one for both the entry
// and the copy's source; with separate ones, the registers differ.
typedef union {
    s16 *ptr;
    u16 *halfPtr;
    D_801BBE08_Struct_Unk9C *entry;
} func_80193C04_ptr;

#define FUNC_80194A78_POINTS 9
#define FUNC_80194A78_SIDES 8
#define FUNC_80194A78_UNK10_FLAG_1 0x1
#define FUNC_80194A78_UNKCC_FLAG_2000000 0x2000000
#define FUNC_80194A78_VALUE_38000000 0x38000000
#define FUNC_80194A78_VALUE_E1000000 0xE1000000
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
} func_80194A78_unkB8;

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
    /** 0x20 */ SVECTOR unk20[0][FUNC_80194A78_POINTS];
} func_80194A78_unkBC;

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ union {
        s32 word;
        u16 half;
    } unk4;
} func_80194A78_vertex;

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ s32 unk4;
} func_80194A78_colour;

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
} func_80194A78_prim;

typedef struct {
    /** 0x00 */ u8 pad0[0x60];
    /** 0x60 */ s32 unk60;
    /** 0x64 */ s32 unk64;
    /** 0x68 */ SVECTOR *unk68;
    /** 0x6C */ SVECTOR *unk6C;
    /** 0x70 */ func_80194A78_vertex *unk70;
    /** 0x74 */ func_80194A78_vertex *unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ s32 unk7C;
    /** 0x80 */ s32 unk80;
    /** 0x84 */ func_80194A78_colour *unk84;
    /** 0x88 */ s32 unk88;
    /** 0x8C */ u8 pad8C[0x4];
    /** 0x90 */ s32 unk90;
    /** 0x94 */ s32 unk94;
    /** 0x98 */ D_801BBE1C_Struct *unk98;
    /** 0x9C */ D_801BBE1C_Struct *unk9C;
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
} func_80194A78_view;

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ union {
        s32 word;
        struct {
            /** 0x0 */ u16 unk0;
            /** 0x2 */ u16 unk2;
        } half;
    } unk4;
} func_8019751C_vertex;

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
} func_8019751C_mesh;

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
    /** 0x68 */ func_8019751C_mesh *unk68;
    /** 0x6C */ void *unk6C;
    /** 0x70 */ s32 unk70;
    /** 0x74 */ SVECTOR *unk74;
    /** 0x78 */ SVECTOR *unk78;
    /** 0x7C */ func_8019751C_vertex *unk7C;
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
} func_8019751C_view;

typedef struct {
    /** 0x00 */ u32 unk0[3];
    /** 0x0C */ u16 unkC[3];
    /** 0x12 */ u8 pad12[2];
} func_80197E10_record;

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
} func_80197E10_prim;

#define FUNC_8019751C_CLIP_MASK 0x46
#define FUNC_8019751C_UNK90_FLAG_10 0x10

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4[3];
    /** 0x0A */ u16 unkA[3];
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
} func_80197FD4_record;

typedef struct {
    /** 0x00 */ u32 unk0[3];
    /** 0x0C */ u16 unkC[3];
    /** 0x12 */ u16 unk12[3];
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
} func_801981A8_record;

typedef struct {
    /** 0x00 */ u32 unk0[4];
    /** 0x10 */ u16 unk10[4];
} func_801983D4_record;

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
} func_801983D4_prim;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4[4];
    /** 0x0C */ u16 unkC[4];
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
} func_801985B4_record;

typedef struct {
    /** 0x00 */ u32 unk0[4];
    /** 0x10 */ u16 unk10[4];
    /** 0x18 */ u16 unk18[4];
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
} func_80198798_record;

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
} func_801998BC_record;

typedef struct {
    /** 0x00 */ u8 pad0[0xE0];
    /** 0xE0 */ union {
        SVECTOR corners[4];
        s32 depths[2];
    } unkE0;
} func_801998BC_view;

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
static void func_80191B94(u16 *arg0, s32 arg1, s32 arg2);
void func_80191A14(s32 arg0);
static void func_80191C20(u16 *arg0, s32 arg1);
static void func_80191C40(s32 arg0);
static void func_80191D04(s32 arg0);
void func_80191E20(s32 arg0);
static void func_80191EC0(s32 arg0, s32 arg1, s32 arg2);
static void func_801915C0(MATRIX *arg0, MATRIX *arg1);
static void *func_80191604(s32 arg0);
static void func_80191638(void);
static void func_80191D70(s32 arg0);
static s32 func_80191DE8(s32 arg0);
static void func_80192320(void);
static s32 func_801923F0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
RECT *func_80191B20(void);
static s32 func_80191B4C(RECT *arg0, u16 *arg1);
void func_80190FB4(s32 arg0);
static void func_80191030(s32 arg0);
void func_8019114C(s32 arg0);
D_801BBE1C_Struct *func_801911DC(s32 arg0);
static D_801BBFAC_Struct *func_80191324(void);
static D_801BBFAC_Struct *func_801913B4(s32 arg0);
MATRIX *func_80191440(SVECTOR *arg0, s32 arg1);
s32 func_80191674(s32 arg0);
s32 func_801916CC(s32 arg0);
static s32 *func_801916FC(s32 arg0);
D_801BBE1C_Struct_UnkD0 *func_801919C4(s32 arg0);
MATRIX *func_80192454(struct EffectAttachment *arg0, s32 arg1, s32 arg2, MATRIX *arg3);
s32 func_801926D8(VECTOR *arg0, MATRIX *arg1);
static s32 func_80192944(SVECTOR *arg0, SVECTOR *arg1, MATRIX *arg2);
static void func_80192BF8(void);
static void func_80192CA4(void);
static void func_80192F44(void);
void func_8019317C(SVECTOR *arg0, SVECTOR *arg1, s32 arg2, s32 arg3);
static void func_80193478(void);
void func_8019B16C(void);
void func_80195908(s32 arg0, u32 *arg1);
void func_8019596C(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2);
static s32 func_80195AAC(s32 arg0, s32 arg1, s32 arg2);
s32 func_80195B3C(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2);
void func_80195BD0(s32 arg0, s32 arg1, SVECTOR *arg2, s32 arg3);
D_801BBE1C_Struct_UnkBC_Struct *func_80193FC8(s32 arg0);
D_801BBE1C_Struct_UnkBC_Struct *func_801940A0(BattleEffectSlot *arg0);
s32 func_80194130(D_801BBE1C_Struct_UnkBC_Struct *arg0);
void func_80194214(D_801BBE1C_Struct_UnkBC_Struct *arg0);
void func_80194260(D_801BBE1C_Struct_UnkBC_Struct *arg0);
void func_8019751C(s16 *arg0);
void func_801989FC(u32 arg0);
void func_801998BC(void);
static void func_8019C394(s32 arg0);
static s32 func_801A01D8(void);
static s32 func_801A0264(s32 arg0);
void func_8019BC44(s32 arg0, s32 arg1);
static void func_8019E980(void);
void func_8019EBD8(void);
static void func_8019EF28(void);
void func_8019F0E4(void);
void func_801A1224(void);
void func_801A1558(void);
void func_801A1928(void);
static void func_801A1D88(void);
static void func_801A1D68(void);
static void func_801A1E94(void);
static void func_801A20B8(void);
static void func_801A1B54(void);
static void func_801A2448(void);
void RotTransSV(SVECTOR *v0, SVECTOR *v1, s32 *flag); // psxsdk/libgte.h has no prototype for it
s32 RotColorDpq(SVECTOR *v0, SVECTOR *v1, CVECTOR *v2, s32 *sxy, CVECTOR *v3,
                s32 *flag); // psxsdk/libgte.h has no prototype for it
void func_801A2638(void);
void func_800B8FE4(s32 arg0); // bc_object10.h declares battle's own func_801A0000, which clashes with this file's
void func_800B9048(s32 a0); // bc_object10.h clashes here in the same way
void func_800B7D20(s32 arg0); // bc_object10.h clashes here in the same way

func_800B2A84_List *func_80190000(EffectAnimSet *arg0) {
    D_801BB89C_Struct *data; // the match needs one local for both addresses

    func_80026CF0();
    data = &D_801A34D4;
    D_801BB89C[0] = data;
    data = &D_801BCD70;
    D_801BB89C[1] = data;
    func_8019008C(arg0);
    func_801A2638();
    func_801A1B54();
    func_800B2A00(&D_801BB88C, &D_801BB87C, sizeof(D_801BB87C), 1);
    func_800B2A84(&D_801BB88C, func_80190BAC);
    return &D_801BB88C;
}

static void func_8019008C(EffectAnimSet *arg0) {
    func_80190184();
    D_801BBE08->unkC0 = arg0;
    D_801BBE08->unkBC = 0;
    func_801900DC();
    func_80190234();
    func_80190214();
}

static void func_801900DC(void) {
    D_801BBE08->unk0 = 0x5C00;
}

static void func_801900F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

static void func_80190120(void) {
    if (D_801BBE08->unk0 & D_801BBE08_STRUCT_UNK0_FLAG_8000) {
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
    D_801BBE04_Struct *entry;

    D_801BBE00 = scratch->unk100.unk0.unk0 = &scratch->unk0;
    entry = &scratch->unk100;
    D_801BBE04 = entry->unk0.unk4 = entry;
    D_801BBE08 = entry->unk0.unk8 = D_801A2BF4.unk8;
    D_801BBE0C = entry->unk0.unkC = D_801A2BF4.unkC;
    D_801BBE10 = entry->unk0.unk10 = D_801A2BF4.unk10;
    D_801BBE14 = entry->unk0.unk14 = D_801A2BF4.unk14;
    D_801BBE18 = entry->unk0.unk18 = D_801A2BF4.unk18;
}

static void func_80190214(void) {
    func_800B36B8(0x180);
}

static void func_80190234(void) {
    func_80190234_word word;
    func_80190234_data data;
    D_801BC96C_Struct *matrix;
    EffectAnim *anim;
    s16 *half;
    s32 i;

    func_80190F3C();
    word.words = D_801BBF2C.words;
    for (i = 0; i < D_801BBF2C_WORDS_COUNT; i++) {
        *word.words++ = 0;
    }
    // The match needs unk30 cleared through locals; direct stores don't match.
    word.words = D_801BBE08->unk30.words;
    *word.words = 0;
    half = &D_801BBE08->unk30.sv.vz;
    *half = 0;
    D_801BBE08->unk2 = 512;
    D_801BBE08->unk84 = PSX_RAM(u8, 0x803F4000);
    D_801BBE08->unk8C = 0x4000;
    D_801BBE04->unk40.half = 0;
    D_801BBE10->unk1C = 0x3814;
    data.file = D_801BB89C[0];
    // The match needs the pointer added first in these three; GET_OFFSET swaps the operands.
    D_801BBE08->unk94 = (s16 *)((u8 *)data.file + data.file->unk4);
    D_801BBE08->unkC4 = (s32 *)((u8 *)data.file + data.file->unk10);
    D_801BBE08->unkC8 = (s32 *)((u8 *)data.file + data.file->unk18);
    word.file = &D_801A2698;
    // The match needs the first offset read through words; as unk0 the registers change.
    D_801BBE08->unk98 = GET_OFFSET(D_801BBE08_Struct_Unk9C, word.file, word.words[0]);
    D_801BBE08->unk9C = GET_OFFSET(D_801BBE08_Struct_Unk9C, word.file, word.file->unk4);
    D_801BBE08->unkA4 = GET_OFFSET(s8, word.file, word.file->unk8);
    D_801BBE08->unkA8 = GET_OFFSET(u8, word.file, word.file->unkC);
    D_801BBE08->unkAC = GET_OFFSET(u8, word.file, word.file->unk10);
    D_801BBE08->unkB0 = GET_OFFSET(u8, word.file, word.file->unk18);
    D_801BBF5C.vx = 256;
    D_801BBF5C.vy = 768;
    D_801BBF5C.vz = 0;
    D_801BBF4C.vy = 512;
    D_801BBF4C.vz = 0x4000;
    matrix = D_801BC96C;
    D_801BBE00->unkF0.fields.unk0.word = 0;
    D_801BBE00->unkF0.fields.unk4 = 0;
    RotMatrix(&D_801BBE00->unkF0.sv, &matrix->mtx);
    data.matrix = matrix + 1;
    matrix->mtx.t[0] = matrix->mtx.t[1] = matrix->mtx.t[2] = 0;
    for (i = 0; i < D_801BC96C_COUNT - 1; i++) {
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
    D_801BBE08->unk74.ptr = D_801BBE08->unk70 = PSX_RAM(u8, 0x80400000);
    if (D_801BBE08->unk0 & D_801BBE08_STRUCT_UNK0_FLAG_400) {
        D_801BBE14->unk10 = PSX_RAM(u8, 0x80300000);
        D_801BBE14->unk14 = 0x4000;
        D_801BBE08->unk78 = PSX_RAM(u8, 0x80380000);
        D_801BBE08->unk80 = 0x20000;
        D_801BBE08->unk84 = PSX_RAM(u8, 0x80310000);
        D_801BBE08->unk8C = 0x4000;
    }
    D_801BBE18->unk0 = D_801BBE18->unk6 = 0;
    D_801BBE18->unk8.half[0] = 0;
    // The first four bytes of each list are filled as one word.
    *(s32 *)D_801BBEAC = -1;
    *(s32 *)D_801BBE2C = -1;
    anim = D_801BBE08->unkC0->anims;
    D_801BBE08->unkD0 = 0;
    D_801BBE08->unkD1 = anim->unk011;
    D_801BCCE8 = 0;
    D_801BCCE9 = 0xFF;
}

static void func_80190500(void) {
    if (D_801BBE08->unk0 & D_801BBE08_STRUCT_UNK0_FLAG_8000) {
        SetGeomOffset(160, 112);
        SetGeomScreen(D_801BBE08->unk2);
        SetGraphDebug(0);
        SetDefDrawEnv(&D_801BCAEC[0], 0, 0, 320, 224);
        SetDefDrawEnv(&D_801BCAEC[1], 320, 0, 320, 224);
        SetDefDispEnv(&D_801BCBAC[0], 320, 0, 320, 224);
        SetDefDispEnv(&D_801BCBAC[1], 0, 0, 320, 224);
        D_801BCAEC[0].isbg = D_801BCAEC[1].isbg = 1;
        D_801BCBAC[0].screen.y = D_801BCBAC[1].screen.y = 8;
        D_801BCBAC[0].screen.h = D_801BCBAC[1].screen.h = 224;
    }
}

s32 func_80190600(void) {
    return 0;
}

static void func_80190608(void) {
    s32 flags; // the match needs one local for both the tested bit and the word read after it

    flags = D_801BBE08->unk4C & D_801BBE08_STRUCT_UNK4C_FLAG_10;
    if (flags) {
        flags = D_801BBE08->unk40;
        if (flags & D_801BBE08_STRUCT_UNK40_FLAG_8000) {
            D_801BBF5C.vy += 32;
        }
        if (flags & D_801BBE08_STRUCT_UNK40_FLAG_2000) {
            D_801BBF5C.vy -= 32;
        }
        if (flags & D_801BBE08_STRUCT_UNK40_FLAG_1000) {
            D_801BBF5C.vx -= 32;
        }
        if (flags & D_801BBE08_STRUCT_UNK40_FLAG_4000) {
            D_801BBF5C.vx += 32;
        }
        if (flags & D_801BBE08_STRUCT_UNK40_FLAG_4) {
            D_801BBF5C.vz -= 32;
        }
        if (flags & D_801BBE08_STRUCT_UNK40_FLAG_8) {
            D_801BBF5C.vz += 32;
        }
        if (flags & D_801BBE08_STRUCT_UNK40_FLAG_1) {
            D_801BBF4C.vz -= 32;
        }
        if (flags & D_801BBE08_STRUCT_UNK40_FLAG_2) {
            D_801BBF4C.vz += 32;
        }
    }
    flags = D_801BBE08->unk4C & D_801BBE08_STRUCT_UNK4C_FLAG_40;
    if (flags) {
        flags = D_801BBE08->unk40;
        if (flags & D_801BBE08_STRUCT_UNK40_FLAG_8000) {
            D_801BBF4C.vx -= 256;
        }
        if (flags & D_801BBE08_STRUCT_UNK40_FLAG_2000) {
            D_801BBF4C.vx += 256;
        }
        if (flags & D_801BBE08_STRUCT_UNK40_FLAG_1000) {
            D_801BBF4C.vy -= 256;
        }
        if (flags & D_801BBE08_STRUCT_UNK40_FLAG_4000) {
            D_801BBF4C.vy += 256;
        }
        if (flags & D_801BBE08_STRUCT_UNK40_FLAG_1) {
            D_801BBF4C.vz -= 256;
        }
        if (flags & D_801BBE08_STRUCT_UNK40_FLAG_2) {
            D_801BBF4C.vz += 256;
        }
        if (flags & D_801BBE08_STRUCT_UNK40_FLAG_4) {
            D_801BBF4C.vz -= 16;
        }
        if (flags & D_801BBE08_STRUCT_UNK40_FLAG_8) {
            D_801BBF4C.vz += 16;
        }
    }
}

s32 func_80190850(void) {
    return D_801BBE08->unk61 & D_801BBE08_STRUCT_UNK61_FLAG_1;
}

void func_80190868(void) {
    // unkC4 starts with a table of byte offsets from its own start, so it is read as both types.
    u8 *sequence = (u8 *)D_801BBE08->unkC4;
    s32 *entry = &D_801BBE08->unkC4[D_801BBE04->unk4A >> 9];

    // The match needs the offset added in its own statement, not inside the call.
    sequence += *entry;
    func_800C4764(sequence, D_801BBE20[1], 0x80);
    D_801BBE20 += 2;
}

void func_801908D8(void) {
    if (D_801BCCE8 == 0) {
        u8 *bank = func_80190B44((D_801BBE04->unk4A >> 9) & 0xF);
        u8 *done = &D_801BBE08->unkA3;

        if (D_801BBE04->unk4A & D_801BBE04_STRUCT_UNK4A_FLAG_8000) {
            D_800F1B7C = 0;
        }
        func_800C49A8(bank, done);
        D_801BBE20++;
    } else {
        D_801BBE04->unk3E = D_801BBE1C->unkC8;
    }
}

void func_8019098C(void) {
    if (D_801BBE08->unkA3 == 0) {
        D_801BBE04->unk3E = D_801BBE1C->unkC8;
    } else {
        D_801BBE20++;
    }
}

void func_801909DC(void) {
    func_800C4A00(0x80, 1, D_801BBE04->unk4A >> 9);
    D_801BBE20++;
}

void func_80190A20(void) {
    s32 value = D_801BBE04->unk4A;

    // The match needs the local assigned twice; otherwise gcc makes the shift unsigned.
    value >>= 9;
    sndCmd21(0, value & 0xF);
    D_801BBE20++;
}

void func_80190A64(void) {
}

void func_80190A6C(void) {
}

void func_80190A74(void) {
    s32 value = D_801BBE20[1];

    if (D_801BBE04->unk4A & D_801BBE04_STRUCT_UNK4A_FLAG_8000) {
        sndCmdC1(0, value, 0);
    } else {
        func_8009B0F8(value);
    }
    D_801BBE20 += 2;
}

void func_80190AD8(void) {
    if (D_801BBE04->unk4A & D_801BBE04_STRUCT_UNK4A_FLAG_8000) {
        sndDisableReverb(2);
        sndDisableReverb(3);
    } else {
        sndEnableReverb(2);
        sndEnableReverb(3);
    }
    D_801BBE20++;
}

static u8 *func_80190B44(s32 arg0) {
    func_80190B44_result result;
    u8 *ptr; // The match needs one pointer for all three steps, which is why it is cast.
    s32 *table;
    s32 value; // The match needs this reused for the index and the table entry.

    result.word = arg0;
    ptr = &D_801BBE08->unkB0[result.word];
    value = *ptr;
    if (value != D_801BBE08_STRUCT_UNKB0_VALUE_FF) {
        ptr = (u8 *)D_801BB89C[value];
        table = (s32 *)(ptr + ((D_801BB89C_Struct *)ptr)->unk18);
        ptr = (u8 *)&table[result.word];
        value = *(s32 *)ptr;
        result.ptr = GET_OFFSET(u8, table, value);
    } else {
        result.ptr = D_801BBE08->unkB8;
    }
    return result.ptr;
}

s32 func_80190BAC(func_800B2A84_Node *arg0) {
    D_801BBE04_Struct *entry;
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
    D_801BBE04->unk40.bytes[1] = ++D_801BBE08->unk30.sv.vy & 1;
    rand();
    if (D_801BBE08->unk0 & D_801BBE08_STRUCT_UNK0_FLAG_400) {
        src.gfx = D_800FA5E8;
        D_801BBE14->unk2C = &src.gfx->unk0000[3];
        D_801BBE14->unk24 = 0;
    }
    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        D_801BBE08->unk30.bytes[5] = -1;
    } else {
        D_801BBE08->unk30.bytes[5] = 0;
    }
    D_801BBE04->unk40.bytes[0] = D_801BBE04->unk40.bytes[1];
    entry = D_801BBE04;
    src.gfx = D_800FA5E8;
    entry->unk38 = src.gfx->ot;
    src.matrix = &D_800F02C8;
    dst = &D_801BBFAC[0].mtx;
    /**
     * The matrix is copied a word at a time, which its fields don't allow. The match also needs t written through
     * a cast; storing to it directly lets gcc load D_801BBE08 before the last stores.
     */
    *(u32 *)&dst->m[0][0] = word0 = *(u32 *)&src.matrix->m[0][0];
    *(u32 *)&dst->m[0][2] = word1 = *(u32 *)&src.matrix->m[0][2];
    *(u32 *)&dst->m[1][1] = word2 = *(u32 *)&src.matrix->m[1][1];
    *(u32 *)&dst->m[2][0] = word3 = *(u32 *)&src.matrix->m[2][0];
    // The match needs the cast for an unsigned load; it clears unk12 of D_801BBFAC_Struct.
    *(u32 *)&dst->m[2][2] = word4 = (u16)src.matrix->m[2][2];
    *(u32 *)&dst->t[0] = word5 = src.matrix->t[0];
    *(u32 *)&dst->t[1] = word6 = src.matrix->t[1];
    *(u32 *)&dst->t[2] = word7 = src.matrix->t[2];
    dst = &D_801BBF6C.mtx;
    *(u32 *)&dst->m[0][0] = word0;
    *(u32 *)&dst->m[0][2] = word1;
    *(u32 *)&dst->m[1][1] = word2;
    *(u32 *)&dst->m[2][0] = word3;
    *(u32 *)&dst->m[2][2] = word4;
    *(u32 *)&dst->t[0] = word5;
    *(u32 *)&dst->t[1] = word6;
    *(u32 *)&dst->t[2] = word7;
    D_801BBE08->unk7C = D_800FA5F0;
    D_801BBE08->unkD8.ptr = D_801BBE08->unkD4 + entry->unk40.bytes[1] * D_801BBE08->unkDC;
    D_801BBE08->unk88 = D_801BBE08->unk84 + entry->unk40.bytes[0] * D_801BBE08->unk8C;
    if (D_801BBE08->unk0 & D_801BBE08_STRUCT_UNK0_FLAG_8000) {
        ClearOTagR(entry->unk38, 4096);
        if (D_801BBE08->unk0 & D_801BBE08_STRUCT_UNK0_FLAG_8000) {
            func_80190608();
        }
    }
    D_801BBE08->unkD2 = 0;
    if (D_801BBE08->unk30.bytes[5] == 0) {
        func_801A1E94();
        func_80193478();
        func_801A2448();
    }
    D_801BBE04->unk46 = D_801BBE14->unk4 = 0;
    func_8019B16C();
    SetGeomScreen(D_800FA500);
    D_800FA5F0 = D_801BBE08->unk7C | D_800FA5F0_FLAG_80000000;
    func_80190214();
    return !(D_801BBE18->unk8.half[1] & D_801BBE18_STRUCT_UNKA_FLAG_8000) * 2;
}

static void func_80190E50(void) {
    func_80190214();
}

static void func_80190E70(void) {
    s32 *ptr = D_801A2BC8;
    s32 i;

    // The match needs the pointer walks; indexing the array makes gcc load D_801BBE00 before the second loop.
    for (i = 0; i < D_801A2BC8_COUNT; i++, ptr++) {
        if (*ptr == D_801BBE00->unkF0.fields.unk0.word) {
            return;
        }
    }
    ptr = D_801A2BC8;
    for (i = 0; i < D_801A2BC8_COUNT; i++, ptr++) {
        if (*ptr == 0) {
            *ptr = D_801BBE00->unkF0.fields.unk0.word;
            return;
        }
    }
}

void func_80190EF4(void) {
    s32 *ptr = D_801A2BC8;
    s32 i;

    // The match needs the pointer walk; indexing the array makes gcc load D_801BBE00 only once.
    for (i = 0; i < D_801A2BC8_COUNT; i++, ptr++) {
        if (*ptr == D_801BBE00->unkF0.fields.unk0.word) {
            *ptr = 0;
            break;
        }
    }
}

static void func_80190F3C(void) {
    s32 *ptr = D_801A2BC8;
    s32 i;

    for (i = 0; i < D_801A2BC8_COUNT; i++) {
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
        D_801BBE00->unk10++;
    }
}

void func_80190FB4(s32 arg0) {
    D_801BBE1C_Struct *entry;
    s32 *word;
    s32 i;

    // The match needs the byte offset added first; indexing unk90 swaps the operands.
    entry = GET_OFFSET(D_801BBE1C_Struct, D_801BBE08->unk90, arg0 * sizeof(D_801BBE1C_Struct));
    word = &entry->unk0[1];
    // The match needs the signed limit and the pointer walk; indexing word makes gcc clear it backwards.
    for (i = 0; i < (s32)(sizeof(D_801BBE1C_Struct) / sizeof(s32)) - 1; i++) {
        *word++ = 0;
    }
    entry->unk18.word = 0x03000000;
    entry->unkCC = 0x808080;
    entry->unk8C.pad |= D_801BBE1C_STRUCT_UNK92_FLAG_20;
    entry->unkC8 = D_801BBE18->unkC.half[0];
    entry->unkCA = D_801BBE18->unkC.half[1];
    entry->unk94.pad = D_801BBE10->unk1C;
}

static void func_80191030(s32 arg0) {
    s32 i;
    s32 j;
    s32 value; // The match needs this reused for the D_801BC7AC entry; with a separate local, the registers differ.
    s32 current; // The match needs this reused for unk12; with a separate local, the registers differ.
    u8 next;
    u8 *list;
    s16 *entry;

    i = 0;
    value = arg0 & 0x7F;
    list = D_801BBE2C;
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
    if (next != D_801BBE2C_VALUE_FF) {
        list[i] = next;
        i = j;
        goto shift;
    }
    list[i] = D_801BBE2C_VALUE_FF;
    /**
     * The match needs i to count bytes; with an element index, gcc walks a pointer or shifts the index on each pass.
     * A separate local for the byte count changes the registers.
     * It also needs goto; in a for loop, gcc moves the code that clears the entry in front of the loop.
     */
    list = (u8 *)D_801BC7AC;
    i = 0;
    current = D_801BBE08->unk90[arg0 & 0x7F].unk12;
find:
    entry = (s16 *)&list[i];
    value = *entry;
    if (current == value) {
        *entry = 0;
        return;
    }
    i += sizeof(D_801BC7AC[0]);
    if (i < (s32)sizeof(D_801BC7AC)) {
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
    list = D_801BBEAC;

search:
    val = list[i];
    if (val == D_801BBEAC_VALUE_FF) {
        return;
    }
    if ((val & ~D_801BBEAC_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801BBEAC_VALUE_FF) {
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
    list = D_801BBEAC;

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

    D_801BBE1C->unk1C = arg0;
    newVal = D_801BBE04->unk42;
    i = 0;
    list = D_801BBEAC;
    // A while (1) loop lets gcc load 0xFF once before the loop, which the original doesn't do.
loop:
    val = list[i];
    if (val == D_801BBEAC_VALUE_FF) {
        list[i] = newVal;
        return;
    }
    if ((val & ~D_801BBEAC_FLAG_80) == newVal) {
        return;
    }
    i++;
    goto loop;
}

D_801BBE1C_Struct *func_801911DC(s32 arg0) {
    D_801BBE1C_Struct *entry;
    s8 *list;
    s32 i;
    s32 value;
    s32 index;
    s32 parent;

    value = arg0 & 0xFFFF;
    if (value >= FUNC_801911DC_VALUE_FFF0) {
        value = ~value & FUNC_801911DC_MASK_3;
        if (value == 0) {
            value = D_801BBE1C->unk14;
        } else if (value == 1) {
            value = D_801BBE1C->unk16;
        } else {
            // The match needs the list read as signed bytes, here and below.
            list = (s8 *)D_801BBE2C;
            i = 0;
            parent = D_801BBE1C->unk16;
            // Both loops use goto because gcc loads -1 only once, before the loop, in a while (1) loop.
        search:
            index = list[i];
            if (index == -1) {
                goto missing;
            }
            // The match needs the byte offset added first; indexing unk90 swaps the operands.
            entry = GET_OFFSET(D_801BBE1C_Struct, D_801BBE08->unk90, (index & 0x7F) * sizeof(D_801BBE1C_Struct));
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
        value += D_801BBE1C->unk18.bytes[3];
    }
    list = (s8 *)D_801BBE2C;
    i = 0;
find:
    index = list[i];
    if (index == -1) {
        goto missing;
    }
    entry = GET_OFFSET(D_801BBE1C_Struct, D_801BBE08->unk90, (index & 0x7F) * sizeof(D_801BBE1C_Struct));
    i++;
    if (entry->unk12 == value) {
        goto done;
    }
    goto find;
missing:
    entry = D_801BBE08->unk90;
done:
    return entry;
}

static D_801BBFAC_Struct *func_80191324(void) {
    s32 offset;
    func_80191324_value value;
    u8 *list;

    /**
     * The match needs offset to count bytes, set before the other two locals; with an index, the code differs.
     * It also needs the pointer added first; GET_OFFSET swaps the operands.
     */
    offset = sizeof(D_801BC7AC[0]);
    value.word = D_801BBE1C->unk12;
    list = (u8 *)D_801BC7AC;
    for (; offset < (s32)sizeof(D_801BC7AC); offset += sizeof(D_801BC7AC[0])) {
        if (*(u16 *)&list[offset] == value.word) {
            goto found;
        }
    }
    offset = sizeof(D_801BC7AC[0]);
    while (1) {
        if (*(u16 *)&list[offset] == 0) {
            break;
        }
        offset += sizeof(D_801BC7AC[0]);
        if (offset >= (s32)sizeof(D_801BC7AC)) {
            offset = sizeof(D_801BC7AC) - sizeof(D_801BC7AC[0]);
            break;
        }
    }
    *(u16 *)&list[offset] = D_801BBE1C->unk12;
found:
    offset *= sizeof(D_801BBFAC_Struct) / sizeof(D_801BC7AC[0]);
    value.matrix = D_801BBFAC;
    return GET_OFFSET(D_801BBFAC_Struct, value.matrix, offset);
}

static D_801BBFAC_Struct *func_801913B4(s32 arg0) {
    func_801913B4_value value;
    s32 offset;
    s32 unk12;

    unk12 = func_801911DC(arg0)->unk12;
    /**
     * The match needs offset to count bytes and to be set before the list; with an index, the code differs.
     * It also needs the pointer added first; GET_OFFSET swaps the operands.
     */
    for (offset = 0, value.list = (u8 *)D_801BC7AC; offset < (s32)sizeof(D_801BC7AC);
         offset += sizeof(D_801BC7AC[0])) {
        if (*(u16 *)&value.list[offset] == unk12) {
            goto found;
        }
    }
    offset = 0;
found:
    offset *= sizeof(D_801BBFAC_Struct) / sizeof(D_801BC7AC[0]);
    // The match needs the address in value first; passing D_801BBFAC to GET_OFFSET changes the registers.
    value.matrix = D_801BBFAC;
    value.matrix = GET_OFFSET(D_801BBFAC_Struct, value.matrix, offset);
    if (value.matrix->parts.unk12 != 0) {
        SetGeomScreen(value.matrix->parts.unk12);
    } else {
        SetGeomScreen(D_800FA500);
    }
    return value.matrix;
}

MATRIX *func_80191440(SVECTOR *arg0, s32 arg1) {
    func_80199628_view *view;
    func_80191440_matrix x;
    MATRIX *y;
    MATRIX *z;
    D_801BBE00_Struct_Unk20 *last;
    s32 *src;
    s32 i;

    if (arg1 != 0) {
        src = D_801BC96C[0].words;
        x.words = D_801BBE00->unkA0.words;
        last = &((func_80199628_view *)D_801BBE00)->unkC0[1];
        // The match needs src and x walked, and both matrices of unkC0 reached from the second one.
        for (i = 0; i < FUNC_80191440_COUNT; i++, x.words++) {
            last[0].wordArray[i] = last[-1].wordArray[i] = *x.words = *src++;
        }
        view = (func_80199628_view *)D_801BBE00;
        x.mtx = &D_801BBE00->unkA0.mtx;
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
            RotMatrixYXZ(arg0, &((func_80199628_view *)D_801BBE00)->unkC0[1].mtx);
            break;
        default:
            // The callers pass 0, 1, the top four bits of D_801BBE04->unk4A (0 to 15) or a halfword from the
            // script at D_801BBE20, so nothing in the code rules this path out.
            return; // the match needs the bare return: the original sets no return value here
        }
    } else {
        RotMatrix(arg0, &((func_80199628_view *)D_801BBE00)->unkC0[1].mtx);
    }
    return &((func_80199628_view *)D_801BBE00)->unkC0[1].mtx;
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

    ret = D_801BBE08->unk74.ptr;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801BBE08->unk74.ptr = ret + arg0;
    return ret;
}

static void func_80191638(void) {
    s32 value;

    value = D_801BBE08->unk74.word - D_801BBE00->unkF0.fields.unk0.word;
    if (value & 3) {
        value += 4;
        value &= ~3;
    }
    D_801BBE08->unk74.word = value;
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
INCLUDE_ASM("asm/ovl/effect_202/nonmatchings/effect_202", func_80191674);
#endif

#ifdef NON_MATCHING
s32 func_801916CC(s32 arg0) {
    return (u32)(rand() * arg0) >> 15;
}
#else
INCLUDE_ASM("asm/ovl/effect_202/nonmatchings/effect_202", func_801916CC);
#endif

static s32 *func_801916FC(s32 arg0) {
    u8 *ptr; // The match needs one pointer for all three steps, which is why it is cast.
    s32 *table;

    ptr = &D_801BBE08->unkAC[arg0];
    ptr = (u8 *)D_801BB89C[*ptr];
    table = (s32 *)(ptr + ((D_801BB89C_Struct *)ptr)->unkC);
    ptr = (u8 *)&table[arg0 + 1];
    return GET_OFFSET(s32, table, *(s32 *)ptr);
}

void func_80191748(void) {
}

void func_80191750(void) {
}

void func_80191758(func_80191758_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2) {
    func_800BB1B4_arg1 *mesh;
    func_80191758_tint *tint;
    EffectMesh *tintMesh;
    u32 *ot;
    DRAWENV *source;
    DR_ENV *prim;
    DR_ENV *prim2;
    func_80191758_arg0_Unk50 *env;
    struct EffectAttachment *attach;

    SetGeomScreen(256);
    RotMatrix(arg2, (MATRIX *)&D_801BBE00->unkA0.words[4]);
    ((MATRIX *)&D_801BBE00->unkA0.words[4])->t[0] = ~arg1->vx + 1;
    ((MATRIX *)&D_801BBE00->unkA0.words[4])->t[1] = ~arg1->vz + 1;
    ((MATRIX *)&D_801BBE00->unkA0.words[4])->t[2] = arg1->vy;
    D_801BBE00->unkD0.words[5] = (s32)arg0->unk8;
    mesh = &arg0->unk10;
    // The match needs the casts on these four; plain stores let gcc read D_800E3F78 before them.
    *(u32 *)&mesh->unk18 = (256 << 16) | 320;
    *(u32 *)&mesh->unk1C = 0x808080;
    *(u32 *)&mesh->unk28 = 0;
    *(u32 *)&mesh->unk10 = -1;
    mesh->unk14 = 0;
    mesh->unk16 = 0;
    mesh->unk24 = 0;
    mesh->unk20 = -1;
    source = &D_800FA508[(D_800E3F78 + 1) & 1];
    // Only the first seven words of the DRAWENV are copied.
    env = &arg0->unk50;
    env->words[0] = ((s32 *)source)[0];
    env->words[1] = ((s32 *)source)[1];
    env->words[2] = ((s32 *)source)[2];
    env->words[3] = ((s32 *)source)[3];
    env->words[4] = ((s32 *)source)[4];
    env->words[5] = ((s32 *)source)[5];
    env->words[6] = ((s32 *)source)[6];
    env->words[0] = D_801BBE00->unkD0.words[0];
    env->words[1] = D_801BBE00->unkD0.words[1];
    arg0->unk50.env.ofs[0] = D_801BBE00->unkD0.sv.vx - 32;
    arg0->unk50.env.ofs[1] = D_801BBE00->unkD0.sv.vy;
    env->env.isbg = 1;
    prim = &arg0->unk50.env.dr_env;
    SetDrawEnv(prim, &env->env);
    prim2 = &arg0->unkAC;
    SetDrawEnv(prim2, source);
    ot = arg0->unk0;
    D_801BBE00->unkD0.words[4] = (s32)ot;
    ClearOTagR(ot, 1024);
    AddPrim((u32 *)D_801BBE00->unkD0.words[4] + 16, prim2);
    tint = (func_80191758_tint *)&D_800EF738[1];
    attach = &tint->unk14;
    tintMesh = &tint->unk4;
    func_800BC420(attach);
    func_800BD1B4(attach, (MATRIX *)&D_801BBE00->unkA0.words[4]);
    D_801BBE00->unkD0.words[5] =
        func_800BB1B4(tintMesh, mesh, (u32 *)D_801BBE00->unkD0.words[4], 6, D_801BBE00->unkD0.words[5]);
    AddPrim((u32 *)D_801BBE00->unkD0.words[4] + 1008, prim);
    AddPrims(D_801BBE04->unk38 + 960, prim, prim2);
}

void func_801919BC(void) {
}

D_801BBE1C_Struct_UnkD0 *func_801919C4(s32 arg0) {
    u8 *ptr; // The match needs one pointer for all three steps, which is why it is cast.
    s32 *table;

    ptr = &D_801BBE08->unkAC[arg0];
    ptr = (u8 *)D_801BB89C[*ptr];
    table = (s32 *)(ptr + ((D_801BB89C_Struct *)ptr)->unkC);
    D_801BBE00->unkF0.fields.unkC.wordPtr = table;
    ptr = (u8 *)&table[arg0 + 1];
    return GET_OFFSET(D_801BBE1C_Struct_UnkD0, table, *(s32 *)ptr);
}

#ifdef NON_MATCHING
void func_80191A14(s32 arg0) {
    D_801BBE1C_Struct_UnkD0 *records;
    s32 *table;
    s32 offset;

    D_801BBE1C->unkCC = (D_801BBE1C->unkCC & FUNC_80191A14_MASK_2FFFFFF) | FUNC_80191A14_VALUE_2C000000;
    if (!(arg0 & FUNC_80191A14_FLAG_8000)) {
        records = func_801919C4(arg0);
        offset = records->unk0;
        D_801BBE1C->unkCA &= ~D_801BBE1C_STRUCT_UNKCA_FLAG_8000;
    } else {
        records = func_801919C4((arg0 & FUNC_80191A14_MASK_7F00) >> 8);
        offset = records[arg0 & FUNC_80191A14_MASK_FF].unk0;
        D_801BBE1C->unkCA |= D_801BBE1C_STRUCT_UNKCA_FLAG_8000;
    }
    table = D_801BBE00->unkF0.fields.unkC.wordPtr;
    D_801BBE1C->unkD0 = records;
    D_801BBE1C->unkD4 = records;
    D_801BBE1C->unkE4 = table;
    D_801BBE1C->unkDC = D_801BBE1C->unkCA;
    D_801BBE1C->unkD8 = GET_OFFSET(s32, table, offset);
    func_80191188(5);
}
#else
INCLUDE_ASM("asm/ovl/effect_202/nonmatchings/effect_202", func_80191A14);
#endif

RECT *func_80191B20(void) {
    D_801BBE10_Struct *p = D_801BBE10;
    RECT *rect = D_801BCA6C;

    rect += p->unk40.parts.unk3++ & 0xF;
    return rect;
}

static s32 func_80191B4C(RECT *arg0, u16 *arg1) {
    if (D_801BBE08->unkD2 < FUNC_80191B4C_COUNT) {
        D_801BBE08->unkD2++;
        func_800BB024(arg0, arg1);
        return 0;
    }
    return 1;
}

static void func_80191B94(u16 *arg0, s32 arg1, s32 arg2) {
    D_801BBE10_Struct *p = D_801BBE10;
    RECT *rect = D_801BCA6C;
    s32 value;
    s32 x;
    s32 y;
    s32 part; // The match needs one variable for both parts of arg1.

    rect += p->unk40.parts.unk3++ & 0xF;
    value = D_801BBE10->unk1C; // The match needs D_801BBE10 loaded again here instead of using p.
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

static void func_80191C20(u16 *arg0, s32 arg1) {
    func_80191B94(arg0, arg1, 0x100);
}

static void func_80191C40(s32 arg0) {
    D_801BBE08_Struct_Unk9C *entry;
    s32 *ptr; // The match needs the same variable for the D_801BB89C entry and the table entry.
    s32 *table;
    s32 value; // The match needs this reused for the table entry and the first part of unk4.
    s32 part; // The match needs this reused for the index and the second part of unk4.
    s16 y;

    part = D_801BBE08->unkA4[arg0] & 0x7F;
    D_801BBE00->unkF0.fields.unk8 = D_801BBE08->unkA4[arg0] & D_801BBE08_STRUCT_UNKA4_FLAG_80;
    ptr = (s32 *)D_801BB89C[part];
    // The match needs the pointer added first; GET_OFFSET swaps the operands.
    table = (s32 *)((u8 *)ptr + ((D_801BB89C_Struct *)ptr)->unk14);
    ptr = &table[arg0];
    value = *ptr;
    D_801BBE00->unkF0.fields.unkC.halfPtr = GET_OFFSET(u16, table, (value & 0xFFFFFF));
    // The match needs the byte offset added first; indexing unk98 swaps the operands.
    entry = GET_OFFSET(D_801BBE08_Struct_Unk9C, D_801BBE08->unk98, arg0 * sizeof(D_801BBE08_Struct_Unk9C));
    D_801BBE00->unkF0.fields.unk0.structPtr = entry;
    value = (entry->unk0 & 0xFC0) >> 6;
    y = entry->unk2 & D_801BBE08_STRUCT_UNK9C_UNK2_FLAG_100;
    y >>= 4;
    part = y;
    D_801BBE00->unkF0.fields.unk4 =
        (D_801BBE1C->unk8C.pad & 0x60) | value | part | D_801BBE00->unkF0.fields.unk8;
}

static void func_80191D04(s32 arg0) {
    s32 *ptr; // The match needs the same variable for the D_801BB89C entry and the table entry.
    s32 *table;
    s32 value;

    value = D_801BBE08->unkA8[arg0];
    ptr = (s32 *)D_801BB89C[value];
    // The match needs the pointer added first; GET_OFFSET swaps the operands.
    table = (s32 *)((u8 *)ptr + ((D_801BB89C_Struct *)ptr)->unk8);
    ptr = &table[arg0];
    value = *ptr;
    D_801BBE00->unkF0.fields.unkC.halfPtr = GET_OFFSET(u16, table, value);
    // The match needs the byte offset added first; indexing unk9C swaps the operands.
    D_801BBE00->unkF0.fields.unk0.structPtr =
        GET_OFFSET(D_801BBE08_Struct_Unk9C, D_801BBE08->unk9C, arg0 * sizeof(D_801BBE08_Struct_Unk9C));
}

static void func_80191D70(s32 arg0) {
    D_801BBE08_Struct_Unk9C *entry;
    s32 flag;
    s32 x;
    s16 y;

    flag = D_801BBE08->unkA4[arg0] & D_801BBE08_STRUCT_UNKA4_FLAG_80;
    // The match needs the byte offset added first; indexing unk98 swaps the operands.
    entry = GET_OFFSET(D_801BBE08_Struct_Unk9C, D_801BBE08->unk98, arg0 * sizeof(D_801BBE08_Struct_Unk9C));
    x = (entry->unk0 & 0xFC0) >> 6;
    y = entry->unk2 & D_801BBE08_STRUCT_UNK9C_UNK2_FLAG_100;
    y >>= 4;
    D_801BBE00->unkF0.fields.unkC.word = (D_801BBE1C->unk8C.pad & 0x60) | flag | x | y;
    D_801BBE00->unkF0.fields.unk8 = 0;
}

static s32 func_80191DE8(s32 arg0) {
    return ((D_801BBE08->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801BBE08->unk9C[arg0].unk2 & 0x1FF) << 6);
}

void func_80191E20(s32 arg0) {
    D_801BBE08_Struct_Unk9C *entry;
    s32 window;
    s32 value; // The match needs this reused for each part instead of one expression.

    func_80191C40(arg0);
    entry = D_801BBE00->unkF0.fields.unk0.structPtr;
    window = entry->unk0 & 0x38;
    window <<= 7;
    value = entry->unk2 & 0xF8;
    value <<= 12;
    window |= value;
    value = entry->unk4;
    if (D_801BBE00->unkF0.fields.unk8 & D_801BBE00_STRUCT_UNKF8_FLAG_80) {
        value *= 2;
    }
    value = ((~value + 1) & 0xF8) >> 3;
    window |= value;
    value = ((~entry->unk6 + 1) & 0xF8) << 2;
    window |= value;
    D_801BBE00->unkF0.fields.unk8 = window | 0xE2000000; // GP0(E2h), the GPU's texture window command
}

static void func_80191EC0(s32 arg0, s32 arg1, s32 arg2) {
    s32 count;
    s16 *src;
    u16 *dst;
    s32 color;
    s32 red;
    s32 green;
    s32 blue;

    // The match needs both pointers loaded in each branch; loading them once after it drops the test.
    if (D_801BBE00->unkF0.pointers.unk4 == 256) {
        count = 256;
        src = D_801BBE00->unkF0.pointers.unk0;
        dst = D_801BBE00->unkF0.pointers.unk8;
    } else {
        count = D_801BBE00->unkF0.pointers.unk4;
        src = D_801BBE00->unkF0.pointers.unk0;
        dst = D_801BBE00->unkF0.pointers.unk8;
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
        color &= FUNC_80191EC0_FLAG_8000;
        color |= arg0 | arg1 | arg2;
        *dst = color;
        src++;
        dst++;
    }
    if (D_801BBE00->unkF0.pointers.unk4 == 256) {
        func_80191C20(D_801BBE00->unkF0.pointers.unk8, D_801BBE00->unkF0.pointers.unkC);
    } else {
        func_80191B94(D_801BBE00->unkF0.pointers.unk8, D_801BBE00->unkF0.pointers.unkC,
                      D_801BBE00->unkF0.pointers.unk4);
    }
}

void func_80192020(void) {
    u32 color = D_801BBE00->unkF0.fields.unk0.word;
    s32 red = color & 0xFF;
    s32 green = (s32)(color & 0xFF00) >> 8; // the match needs the cast for a signed shift
    s32 blue = (color >> 16) & 0xFF;

    color &= 0xFF000000;
    red = red * D_801BBE00->unkF0.fields.unk4 / 256;
    if (red > 0xFF) {
        red = 0xFF;
    } else if (red <= 0) {
        red = 0;
    }
    green = green * D_801BBE00->unkF0.fields.unk4 / 256;
    if (green > 0xFF) {
        green = 0xFF;
    } else if (green <= 0) {
        green = 0;
    }
    blue = blue * D_801BBE00->unkF0.fields.unk4 / 256;
    if (blue > 0xFF) {
        blue = 0xFF;
    } else if (blue <= 0) {
        blue = 0;
    }
    green <<= 8;
    blue <<= 16;
    D_801BBE00->unkF0.fields.unkC.word = red | green | blue | color;
}

void func_80192140(void) {
    u32 color;
    s32 red;
    s32 green;
    s32 blue;

    if (D_801BBE00->unkF0.fields.unk4 >= 256) {
        D_801BBE00->unkF0.fields.unk4 = 256;
    }
    if (D_801BBE00->unkF0.fields.unk4 < 0) {
        D_801BBE00->unkF0.fields.unk4 = 0;
    }
    color = D_801BBE00->unkF0.fields.unk0.word;
    red = color & 0xFF;
    green = (s32)(color & 0xFF00) >> 8; // the match needs the cast for a signed shift
    blue = (color >> 16) & 0xFF;
    color &= 0xFF000000;
    red = red * D_801BBE00->unkF0.fields.unk4 / 256;
    if (red > 0xFF) {
        red = 0xFF;
    } else if (red <= 0) {
        red = 0;
    }
    green = green * D_801BBE00->unkF0.fields.unk4 / 256;
    if (green > 0xFF) {
        green = 0xFF;
    } else if (green <= 0) {
        green = 0;
    }
    blue = blue * D_801BBE00->unkF0.fields.unk4 / 256;
    if (blue > 0xFF) {
        blue = 0xFF;
    } else if (blue <= 0) {
        blue = 0;
    }
    green <<= 8;
    blue <<= 16;
    D_801BBE00->unkF0.fields.unkC.word = red | green | blue | color;
}

#ifdef NON_MATCHING
u32 func_8019229C(u32 arg0, s32 arg1) {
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
INCLUDE_ASM("asm/ovl/effect_202/nonmatchings/effect_202", func_8019229C);
#endif

static void func_80192320(void) {
    s32 red = D_801BBE00->unkF0.fields.unk0.word;
    s32 green;
    s32 blue;

    if (red > 0xFF) {
        red = 0xFF;
    } else if (red < 0) {
        red = 0;
    }
    green = D_801BBE00->unkF0.fields.unk4;
    if (green > 0xFF) {
        green = 0xFF;
    } else if (green < 0) {
        green = 0;
    }
    blue = D_801BBE00->unkF0.fields.unk8;
    if (blue > 0xFF) {
        blue = 0xFF;
    } else if (blue < 0) {
        blue = 0;
    }
    D_801BBE00->unkF0.fields.unk0.word = red;
    D_801BBE00->unkF0.fields.unk4 = green;
    D_801BBE00->unkF0.fields.unk8 = blue;
    D_801BBE00->unkF0.fields.unkC.word = red | (green << 8) | (blue << 16);
}

void func_801923E8(void) {
}

static s32 func_801923F0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 dx = arg2 - arg0;
    s32 dy = arg3 - arg1;

    D_801BBE00->unkF0.fields.unkC.word = SquareRoot0(dy * dy + dx * dx);
    return ratan2(dx, dy) & 0xFFF;
}

MATRIX *func_80192454(struct EffectAttachment *arg0, s32 arg1, s32 arg2, MATRIX *arg3) {
    D_801BBE00_Struct *scratch = D_801BBE00;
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
    CompMatrix(arg3, &joint->mtx, &D_801BBE00->unkD0.mtx);
    SetRotMatrix(&D_801BBE00->unkD0.mtx);
    SetTransMatrix(&D_801BBE00->unkD0.mtx);
    RotTrans(&D_801BBE00->unkC0.sv, &D_801BBE00->unkF0.vec, &D_801BBE00->unkF0.vec.pad);
    return &D_801BBE00->unkD0.mtx;
}

void func_80192544(SVECTOR *arg0, SVECTOR *arg1, MATRIX *arg2) {
    VECTOR *axis; // the original never sets it, and nothing calls this function
    VECTOR *axes = ((func_80192544_view *)D_801BBE00)->unkD0;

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

s32 func_801926D8(VECTOR *arg0, MATRIX *arg1) {
    s32 ret;
    s32 x = arg0->vx;
    s32 y = arg0->vy;
    s32 z = arg0->vz;
    VECTOR *axes = ((func_801926D8_view *)D_801BBE00)->unkD0;

    while (ABS(x) > FUNC_801926D8_MAX || ABS(y) > FUNC_801926D8_MAX || ABS(z) > FUNC_801926D8_MAX) {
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

s32 func_80192884(SVECTOR *arg0, SVECTOR *arg1, MATRIX *arg2) {
    s32 ret;

    D_801BBE00->unkF0.vec.vx = arg1->vx - arg0->vx;
    D_801BBE00->unkF0.vec.vy = arg1->vy - arg0->vy;
    D_801BBE00->unkF0.vec.vz = arg1->vz - arg0->vz;
    ret = func_801926D8(&D_801BBE00->unkF0.vec, arg2);
    D_801BBE00->unkF0.vec.vx = -arg0->vx;
    D_801BBE00->unkF0.vec.vy = -arg0->vy;
    D_801BBE00->unkF0.vec.vz = -arg0->vz;
    // The translation words of the matrix are the first three words of a VECTOR.
    ApplyMatrixLV(arg2, &D_801BBE00->unkF0.vec, (VECTOR *)arg2->t);
    return ret;
}

static s32 func_80192944(SVECTOR *arg0, SVECTOR *arg1, MATRIX *arg2) {
    s32 angle;
    s32 ret;

    D_801BBE00->unkF0.vec.vx = arg1->vx - arg0->vx;
    D_801BBE00->unkF0.vec.vy = arg1->vy - arg0->vy;
    D_801BBE00->unkF0.vec.vz = arg1->vz - arg0->vz;
    angle = (func_801923F0(arg0->vx, arg0->vz, arg1->vx, arg1->vz) + 0x400) & 0xFFF;
    // Both negations below are written as a ones' complement plus one because a minus sign compiles to negu, not the
    // original's nor and addiu.
    if (angle < 0x800) {
        D_801BBE00->unkF0.vec.vy = ~D_801BBE00->unkF0.vec.vy + 1;
    }
    D_801BBE00->unkF0.vec.vz = ~D_801BBE00->unkF0.vec.vz + 1;
    ret = 0;
    angle = func_801923F0(arg0->vy, arg0->vz, arg1->vy, arg1->vz);
    // The match needs two ifs; with && gcc merges the two comparisons into one.
    if (angle > 0x400) {
        if (angle < 0xC00) {
            ret = -1;
        }
    }
    func_801926D8(&D_801BBE00->unkF0.vec, arg2);
    return ret;
}

void func_80192A74(RECT *arg0, u16 *arg1) {
    RECT *rect = &D_801BCCEC[D_801BCCEA & (D_801BCCEC_COUNT - 1)];

    rect->x = arg0->x;
    rect->y = arg0->y;
    rect->w = arg0->w;
    rect->h = arg0->h;
    func_800BB024(rect, arg1);
    D_801BCCEA++;
}

void func_80192AF0(RECT *arg0, u16 *arg1) {
    RECT *rect = &D_801BCCEC[D_801BCCEA & (D_801BCCEC_COUNT - 1)];

    rect->x = arg0->x;
    rect->y = arg0->y;
    rect->w = arg0->w;
    rect->h = arg0->h;
    func_800BB0DC(rect, arg1);
    D_801BCCEA++;
}

void func_80192B6C(RECT *arg0, s16 arg1, s16 arg2) {
    RECT *rect = &D_801BCCEC[D_801BCCEA & (D_801BCCEC_COUNT - 1)];

    rect->x = arg0->x;
    rect->y = arg0->y;
    rect->w = arg0->w;
    rect->h = arg0->h;
    func_800BB140(rect, arg1, arg2);
    D_801BCCEA++;
}

void func_80192BF0(void) {
}

static void func_80192BF8(void) {
    D_801BBFAC_Struct *entry = func_801913B4(D_801BBE1C->unk9C);

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801BBE1C->unk94);
    gte_rt();
    gte_mvlvtr();
}

static void func_80192CA4(void) {
    D_801BBFAC_Struct *entry = func_801913B4(D_801BBE1C->unk9C);
    func_801930B0_view *view;
    D_801BBFAC_Struct *matrix;

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801BBE1C->unk94);
    gte_rt();
    gte_mvlvtr();
    view = (func_801930B0_view *)D_801BBE00;
    view->vector.unkD4.vx = D_801BBE1C->unk8C.vx << 4;
    view->vector.unkD4.vy = D_801BBE1C->unk8C.vy << 4;
    view->vector.unkD4.vz = D_801BBE1C->unk8C.vz << 4;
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

void func_80192E10(void) {
    D_801BBFAC_Struct *entry = func_801913B4(D_801BBE1C->unk9C);
    D_801BBE00_Struct *unk5C;
    D_801BC96C_Struct *matrix;

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801BBE1C->unk94);
    gte_rt();
    gte_mvlvtr();
    unk5C = D_801BBE00;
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

static void func_80192F44(void) {
    D_801BBFAC_Struct *entry = func_801913B4(D_801BBE1C->unk9C);
    func_801930B0_view *view;
    D_801BBFAC_Struct *matrix;

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801BBF2C.sv[0]);
    gte_rt();
    gte_mvlvtr();
    view = (func_801930B0_view *)D_801BBE00;
    view->vector.unkD4.vx = D_801BBE1C->unk8C.vx << 4;
    view->vector.unkD4.vy = D_801BBE1C->unk8C.vy << 4;
    view->vector.unkD4.vz = D_801BBE1C->unk8C.vz << 4;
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

void func_801930B0(SVECTOR *arg0, s32 arg1) {
    D_801BBFAC_Struct *entry = func_801913B4(D_801BBE1C->unk9C);
    func_801930B0_view *transView; // using view for the RotTrans call too swaps a register and breaks the match
    func_801930B0_view *view;
    D_801BBFAC_Struct *matrix;

    SetRotMatrix(&entry->mtx);
    SetTransMatrix(&entry->mtx);
    transView = (func_801930B0_view *)D_801BBE00;
    RotTrans(arg0, (VECTOR *)transView->matrix.unkE0.mtx.t, &transView->vector.unkD4.vx);
    view = (func_801930B0_view *)D_801BBE00;
    matrix = &view->matrix.unkE0;
    matrix->words[0] = entry->words[0];
    matrix->words[1] = entry->words[1];
    matrix->words[2] = entry->words[2];
    matrix->words[3] = entry->words[3];
    matrix->words[4] = entry->words[4];
    view->vector.unkD4.vx = view->vector.unkD4.vy = view->vector.unkD4.vz = arg1;
    ScaleMatrix(&matrix->mtx, &view->vector.unkD4);
}

void func_8019317C(SVECTOR *arg0, SVECTOR *arg1, s32 arg2, s32 arg3) {
    D_801BBFAC_Struct *entry;
    func_80199628_view *transView; // using view for the RotTrans call too swaps a register and breaks the match
    func_80199628_view *view;

    func_80191440(arg1, arg3);
    entry = func_801913B4(D_801BBE1C->unk9C);
    SetRotMatrix(&entry->mtx);
    SetTransMatrix(&entry->mtx);
    transView = (func_80199628_view *)D_801BBE00;
    // The translation words of the matrix are the first three words of a VECTOR.
    RotTrans(arg0, (VECTOR *)transView->unkC0[1].mtx.t, &transView->unkC0[0].vec.vx);
    MulMatrix2(&entry->mtx, &((func_80199628_view *)D_801BBE00)->unkC0[1].mtx);
    view = (func_80199628_view *)D_801BBE00;
    view->unkC0[0].vec.vx = view->unkC0[0].vec.vy = view->unkC0[0].vec.vz = arg2;
    ScaleMatrix(&view->unkC0[1].mtx, &view->unkC0[0].vec);
    SetRotMatrix(&((func_80199628_view *)D_801BBE00)->unkC0[1].mtx);
    SetTransMatrix(&((func_80199628_view *)D_801BBE00)->unkC0[1].mtx);
}

void func_80193250(s32 arg0) {
    D_801BBE1C_Struct *entry = func_801911DC(arg0);
    D_801BBFAC_Struct *matrix = func_801913B4(D_801BBE1C->unk9C);

    gte_SetRotMatrix(&matrix->mtx);
    gte_SetTransMatrix(&matrix->mtx);
    gte_ldv0(&entry->unk94);
    gte_rt();
    gte_mvlvtr();
}

void func_801932FC(void) {
    D_801BBFAC_Struct *entry;

    D_801BBE24 = D_801BBE1C->unkD8;
    D_801BBE00->unk6C = *D_801BBE24++;
    D_801BBE00->unk64.word = D_801BBE08->unk7C;
    entry = func_801913B4(D_801BBE1C->unk9C);
    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801BBE1C->unk94);
    gte_rt();
    gte_mvlvtr();
}

void func_801933E0(void) {
    D_801BBFAC_Struct *entry = func_801913B4(D_801BBE1C->unk9C);

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_func_801934CC();
    gte_rt();
    gte_mvlvtr();
}

// The match needs the goto here. With a loop, gcc loads the globals' addresses before it.
static void func_80193478(void) {
    s32 value; // The match needs this reused for the list entry, the flags and the function index.
    s32 x;
    s32 y;
    s32 z;

    D_801BBE04->unk44 = 0;
next_entry:
    value = D_801BBE2C[D_801BBE04->unk44];
    if (value == D_801BBE2C_VALUE_FF) {
        return;
    }
    if (D_801BBE04->unk45 == 0 || value & D_801BBE2C_FLAG_80) {
        D_801BBE04->unk42 = value & ~D_801BBE2C_FLAG_80;
        // The match needs the byte offset added first; indexing swaps the operands.
        D_801BBE1C = GET_OFFSET(D_801BBE1C_Struct, D_801BBE08->unk90,
                                D_801BBE04->unk42 * sizeof(D_801BBE1C_Struct));
        value = D_801BBE1C->unk18.bytes[2];
        if (value & D_801BBE1C_STRUCT_UNK1A_FLAG_1) {
            D_801BBE1C->unk68.parts.unk0[0] += D_801BBE1C->unk68.parts.unk18[0] << 12;
            D_801BBE1C->unk68.parts.unk0[1] += D_801BBE1C->unk68.parts.unk18[1] << 12;
            D_801BBE1C->unk68.parts.unk0[2] += D_801BBE1C->unk68.parts.unk18[2] << 12;
        }
        if (value & D_801BBE1C_STRUCT_UNK1A_FLAG_8) {
            D_801BBE1C->unk68.parts.unk0[3] += D_801BBE1C->unk68.parts.unk18[3] << 12;
            D_801BBE1C->unk68.parts.unk0[4] += D_801BBE1C->unk68.parts.unk18[4] << 12;
            D_801BBE1C->unk68.parts.unk0[5] += D_801BBE1C->unk68.parts.unk18[5] << 12;
        }
        D_801BBE1C->unk50[0].word += D_801BBE1C->unk68.parts.unk0[0];
        D_801BBE1C->unk50[1].word += D_801BBE1C->unk68.parts.unk0[1];
        D_801BBE1C->unk50[2].word += D_801BBE1C->unk68.parts.unk0[2];
        D_801BBE1C->unk50[3].word += D_801BBE1C->unk68.parts.unk0[3];
        D_801BBE1C->unk50[4].word += D_801BBE1C->unk68.parts.unk0[4];
        D_801BBE1C->unk50[5].word += D_801BBE1C->unk68.parts.unk0[5];
        value = D_801BBE1C->unk18.bytes[0];
        // The match needs all three read before the first is stored.
        x = D_801BBE1C->unk50[0].half.unk2;
        y = D_801BBE1C->unk50[1].half.unk2;
        z = D_801BBE1C->unk50[2].half.unk2;
        D_801BBE1C->unk8C.vx = x;
        D_801BBE1C->unk8C.vy = y;
        D_801BBE1C->unk8C.vz = z;
        D_801A2C24[value]();
    }
    D_801BBE04->unk44++;
    goto next_entry;
}

void func_8019366C(void) {
    D_801BBE1C_Struct *temp = D_801BBE1C;
    s32 val52 = temp->unk50[0].half.unk2;
    s32 val56 = temp->unk50[1].half.unk2;
    s32 val5A = temp->unk50[2].half.unk2;

    temp->unk8C.vx = val52;
    temp->unk8C.vy = val56;
    temp->unk8C.vz = val5A;
}

void func_80193694(void) {
    D_801BBE1C_Struct *temp = D_801BBE1C;
    s32 val5E = temp->unk50[3].half.unk2;
    s32 val62 = temp->unk50[4].half.unk2;
    s32 val66 = temp->unk50[5].half.unk2;

    temp->unk94.vx = val5E;
    temp->unk94.vy = val62;
    temp->unk94.vz = val66;
}

void func_801936BC(void) {
    D_801BBE1C_Struct *src = func_801911DC(*PSX_NULLABLE(D_801BBE1C->unkA0));
    D_801BBE1C_Struct *dst = D_801BBE1C;

    dst->unk94.vx = src->unk94.vx;
    dst->unk94.vy = src->unk94.vy;
    dst->unk94.vz = src->unk94.vz;
}

void func_80193720(void) {
    D_801BBE1C_Struct *src = func_801911DC(*PSX_NULLABLE(D_801BBE1C->unkA0));
    D_801BBE1C_Struct *dst = D_801BBE1C;
    s32 val5E = dst->unk50[3].half.unk2;
    s32 val62 = dst->unk50[4].half.unk2;
    s32 val66 = dst->unk50[5].half.unk2;

    dst->unk94.vx = src->unk94.vx + val5E;
    dst->unk94.vy = src->unk94.vy + val62;
    dst->unk94.vz = src->unk94.vz + val66;
}

void func_8019379C(void) {
    D_801BBE1C_Struct *entry = func_801911DC(D_801BBE1C->unkB0.parts.unk0);
    s32 *src = ((func_8019379C_entry *)entry)->unkB0;
    s32 *cur;
    s32 *saved;
    s32 i;

    D_801BBE00->unk20.words.unk0 = D_801BBE1C->unk50[3].word;
    D_801BBE00->unk20.words.unk4 = D_801BBE1C->unk50[4].word;
    D_801BBE00->unk20.words.unk8 = D_801BBE1C->unk50[5].word;
    // Indexing the arrays in the two loops swaps registers and breaks the match.
    cur = ((func_8019379C_entry *)D_801BBE1C)->unkB0;
    saved = ((func_8019379C_scratch *)D_801BBE00)->unk30;
    for (i = 0; i < FUNC_8019379C_COUNT; i++) {
        *saved = *cur;
        *cur = *src++;
        saved++;
        cur++;
    }
    D_801BBE1C->unk50[3].word += entry->unk50[3].word;
    D_801BBE1C->unk50[4].word += entry->unk50[4].word;
    D_801BBE1C->unk50[5].word += entry->unk50[5].word;
    D_801A2C24[entry->unk18.bytes[0]]();
    D_801BBE1C->unk50[3].word = D_801BBE00->unk20.words.unk0;
    D_801BBE1C->unk50[4].word = D_801BBE00->unk20.words.unk4;
    D_801BBE1C->unk50[5].word = D_801BBE00->unk20.words.unk8;
    cur = ((func_8019379C_entry *)D_801BBE1C)->unkB0;
    saved = ((func_8019379C_scratch *)D_801BBE00)->unk30;
    for (i = 0; i < FUNC_8019379C_COUNT; i++) {
        *cur++ = *saved++;
    }
}

void func_801938E4(void) {
    D_801BBE1C_Struct *src = func_801911DC(D_801BBE1C->unkB0.parts.unk0);
    s32 angle = D_801BBE1C->unk50[5].half.unk2;
    s32 offset;
    s32 val62;

    offset = rcos(angle) >> 4;
    offset *= D_801BBE1C->unk50[3].word >> 8;
    D_801BBE1C->unk94.vz = src->unk94.vz + (offset >> 16);
    offset = rsin(angle) >> 4;
    offset *= D_801BBE1C->unk50[3].word >> 8;
    val62 = D_801BBE1C->unk50[4].half.unk2;
    D_801BBE1C->unk94.vx = src->unk94.vx + (offset >> 16);
    D_801BBE1C->unk94.vy = src->unk94.vy + val62;
}

void func_801939B4(void) {
}

void func_801939BC(void) {
}

void func_801939C4(void) {
    s16 *args = PSX_NULLABLE(D_801BBE1C->unkA0);
    D_801BBE1C_Struct *from = func_801911DC(args[0]);
    D_801BBE1C_Struct *to = func_801911DC(args[1]);
    D_801BBE1C_Struct *dst;
    s32 delta;
    s32 offset;

    delta = to->unk94.vx - from->unk94.vx;
    dst = D_801BBE1C;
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

void func_80193AD0(void) {
}

void func_80193AD8(void) {
    D_801BBE1C_Struct *temp = D_801BBE1C;
    EffectSkeleton *skeleton = D_801BBE10->unk60[temp->unk18.bytes[3]]->unk060.mesh->skeleton;
    s32 flags = *PSX_NULLABLE(temp->unkA0);
    s32 scale = skeleton->unk002;
    s32 value;

    value = temp->unk50[3].half.unk2;
    if (flags & D_801BBE1C_STRUCT_UNKA0_FLAG_1000) {
        temp->unk94.vx = value + skeleton->unk008 * scale / 256;
    } else {
        temp->unk94.vx = value;
    }
    value = temp->unk50[4].half.unk2;
    if (flags & D_801BBE1C_STRUCT_UNKA0_FLAG_800) {
        temp->unk94.vy = value + skeleton->unk00A * scale / 256;
    } else {
        temp->unk94.vy = value;
    }
    value = temp->unk50[5].half.unk2;
    if (flags & D_801BBE1C_STRUCT_UNKA0_FLAG_400) {
        temp->unk94.vz = value + skeleton->unk00C * scale / 256;
    } else {
        temp->unk94.vz = value;
    }
}

void func_80193BD4(void) {
    D_801BBE1C_Struct *temp = D_801BBE1C;
    s32 val52 = temp->unk50[0].half.unk2;
    s32 val56 = temp->unk50[1].half.unk2;
    s32 val5A = temp->unk50[2].half.unk2;

    temp->unk8C.vx = val52;
    temp->unk8C.vy = val56;
    temp->unk8C.vz = val5A;
}

void func_80193BFC(void) {
}

void func_80193C04(void) {
    func_80193C04_ptr dst;
    func_80193C04_ptr src;
    s16 *rect; // The match needs the RECT filled through this; storing to its fields moves a later load up.
    s32 count;
    s32 offset; // The match needs one local for both byte offsets.

    dst.ptr = D_801BBE1C->unkB8[0].ptr;
    func_80191C40(dst.ptr[0]);
    D_801BBE00->unk64.halfPtr = D_801BBE00->unkF0.fields.unkC.halfPtr;
    src.entry = D_801BBE00->unkF0.fields.unk0.structPtr;
    if (D_801BBE1C->unkB8[1].halfPtr == NULL) {
        count = src.entry->unk4;
        D_801BBE1C->unkB8[1].halfPtr = func_80191604(count * src.entry->unk6 * sizeof(u16));
    }
    D_801BBE00->unk80.halfPtr = D_801BBE00->unk60.halfPtr = D_801BBE1C->unkB8[1].halfPtr;

    D_801BBE00->unk68.rectPtr = func_80191B20();
    rect = &D_801BBE00->unk68.rectPtr->x;
    *rect++ = dst.ptr[1];
    *rect++ = dst.ptr[2];
    count = D_801BBE00->unk78 = *rect++ = src.entry->unk4;
    D_801BBE00->unk7C = *rect = src.entry->unk6;
    D_801BBE00->unk6C = count - 1;
    D_801BBE00->unk70 = D_801BBE1C->unk94.vx & D_801BBE00->unk6C;
    D_801BBE00->unk84 = count * sizeof(u16);

    while (D_801BBE00->unk7C > 0) {
        dst.halfPtr = D_801BBE00->unk60.halfPtr;
        src.halfPtr = D_801BBE00->unk64.halfPtr;
        offset = D_801BBE00->unk70 * sizeof(u16);
        // The match needs the pointer added first in these three; GET_OFFSET swaps the operands.
        dst.halfPtr = (u16 *)((u8 *)dst.halfPtr + offset);
        // The match needs both copy loops to count down.
        for (count = D_801BBE00->unk78 - D_801BBE00->unk70; count > 0; count--) {
            *dst.halfPtr++ = *src.halfPtr++;
        }
        dst.halfPtr = D_801BBE00->unk60.halfPtr;
        for (count = D_801BBE00->unk70; count > 0; count--) {
            *dst.halfPtr++ = *src.halfPtr++;
        }
        offset = D_801BBE00->unk84;
        D_801BBE00->unk60.halfPtr = (u16 *)((u8 *)D_801BBE00->unk60.halfPtr + offset);
        D_801BBE00->unk7C--;
        D_801BBE00->unk64.halfPtr = (u16 *)((u8 *)D_801BBE00->unk64.halfPtr + offset);
    }
    func_800BB024(D_801BBE00->unk68.rectPtr, D_801BBE00->unk80.halfPtr);
}

void func_80193E00(void) {
}

void func_80193E08(void) {
    s16 *args = D_801BBE1C->unkB8[0].ptr;
    D_801BBE08_Struct_Unk9C *entry;
    RECT *rect;
    s16 *dst; // The match needs rect filled through this; storing to its fields moves a later load up.
    s32 x;
    s32 y;
    s32 offset; // The match needs this product in a local; written inline, the two loads swap.

    func_80191C40(args[0]);
    D_801BBE00->unk64.halfPtr = D_801BBE00->unkF0.fields.unkC.halfPtr;
    entry = D_801BBE00->unkF0.fields.unk0.structPtr;
    x = args[1];
    y = args[2];
    D_801BBE00->unk78 = entry->unk4;
    D_801BBE00->unk7C = entry->unk6;
    D_801BBE00->unk70 = D_801BBE1C->unk94.vy;
    D_801BBE00->unk70 &= D_801BBE00->unk7C - 1;

    rect = func_80191B20();
    dst = &rect->x;
    *dst++ = x;
    *dst++ = y;
    *dst++ = D_801BBE00->unk78;
    *dst = D_801BBE00->unk7C - D_801BBE00->unk70;
    offset = D_801BBE00->unk70 * sizeof(u16);
    // The match needs the byte offset added first; indexing unk64 swaps the operands.
    func_800BB024(rect, GET_OFFSET(u16, D_801BBE00->unk64.halfPtr, D_801BBE00->unk78 * offset));

    if (D_801BBE00->unk70 != 0) {
        rect = func_80191B20();
        dst = &rect->x;
        *dst++ = x;
        *dst++ = D_801BBE00->unk7C - D_801BBE00->unk70 + y;
        *dst++ = D_801BBE00->unk78;
        *dst = D_801BBE00->unk70;
        func_800BB024(rect, D_801BBE00->unk64.halfPtr);
    }
}

void func_80193F68(void) {
}

void func_80193F70(void) {
}

void func_80193F78(void) {
}

void func_80193F80(void) {
}

void func_80193F88(void) {
}

void func_80193F90(void) {
}

void func_80193F98(void) {
}

void func_80193FA0(void) {
}

void func_80193FA8(void) {
}

void func_80193FB0(void) {
}

void func_80193FB8(void) {
}

void func_80193FC0(void) {
}

D_801BBE1C_Struct_UnkBC_Struct *func_80193FC8(s32 arg0) {
    s32 *data = func_801916FC(arg0 & 0xFF);
    D_801BBE1C_Struct_UnkBC_Struct *block = func_80191604(sizeof(D_801BBE1C_Struct_UnkBC_Struct));
    D_801BBE1C_Struct_UnkBC_Struct_Unk10 *attach = &block->unk10;
    EffectMesh *mesh = &block->unk30;
    struct EffectAttachment_unk00C *state;
    D_801BBE1C_Struct_UnkBC_Struct_Unk40 *entry;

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

D_801BBE1C_Struct_UnkBC_Struct *func_801940A0(BattleEffectSlot *arg0) {
    D_801BBE1C_Struct_UnkBC_Struct *block = func_80191604(sizeof(D_801BBE1C_Struct_UnkBC_Struct));
    D_801BBE1C_Struct_UnkBC_Struct_Unk40 *entry;
    struct EffectAttachment_unk00C *state;

    block->unkC = arg0;
    // The match needs this address taken before the call.
    state = &block->unk20;
    func_80194260(block);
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
s32 func_80194130(D_801BBE1C_Struct_UnkBC_Struct *arg0) {
    struct EffectAttachment *attach = (struct EffectAttachment *)&arg0->unk10;
    struct EffectAttachment_unk00C *state = &arg0->unk20;

    if (D_801BBE04->unk45 == 0 && !(arg0->unk2 & D_801BBE1C_STRUCT_UNKBC_UNK2_FLAG_1) &&
        (arg0->unk0 == 0 || !(arg0->unk2 & D_801BBE1C_STRUCT_UNKBC_UNK2_FLAG_2))) {
        if (arg0->unk0 != 0) {
            if (func_800BCA3C(attach, state) == 1) {
                func_800BCF6C(attach, state, arg0->unk8.bytes[1]);
            }
            arg0->unk0++;
        }
    } else {
        func_800BC420(attach);
    }
    func_800BD1B4(attach, (MATRIX *)&D_801BBE00->unkD0.words[4]);
    if (arg0->unk0 == 0) {
        arg0->unk0++;
    }
}

void func_80194214(D_801BBE1C_Struct_UnkBC_Struct *arg0) {
    func_80192CA4();
    arg0->unk2 &= ~D_801BBE1C_STRUCT_UNKBC_UNK2_FLAG_2;
    func_80194130(arg0);
    arg0->unk2 |= D_801BBE1C_STRUCT_UNKBC_UNK2_FLAG_2;
}

void func_80194260(D_801BBE1C_Struct_UnkBC_Struct *arg0) {
    BattleEffectSlot *slot = arg0->unkC;

    memcpy(&arg0->unk10, &slot->unk060, sizeof(arg0->unk10));
    arg0->unk30 = *slot->unk060.mesh;
}

void func_801942B0(void) {
    D_801BBE1C->unkB8[1].unkBCPtr = func_80193FC8(D_801BBE20[1]);
    func_80191188(3);
    D_801BBE20 += 2;
}

void func_80194308(void) {
    s16 *args = D_801BBE20;
    s32 flags = args[1];
    D_801BBE1C_Struct_UnkBC_Struct *entry = D_801BBE1C->unkB8[1].unkBCPtr;

    switch (D_801BBE04->unk4A >> 12) {
    case 1:
        entry->unk7C = &args[1];
        D_801BBE20 += 3;
        entry->unk2 |= D_801BBE1C_STRUCT_UNKBC_UNK2_FLAG_4;
        break;
    case 8:
        D_801BBE20 += 2;
        entry->unk2 |= flags;
        break;
    case 0:
        D_801BBE20 += 2;
        flags = ~flags; // The match needs this as its own statement; written inline, the registers differ.
        entry->unk2 &= flags;
        break;
    }
}

void func_801943B0(void) {
    func_80194214(D_801BBE1C->unkB8[1].unkBCPtr);
    D_801BBE20++;
}

void func_801943EC(void) {
}

void func_801943F4(void) {
    D_801BBE1C_Struct_UnkBC_Struct *entry;
    func_800BB1B4_arg1 *arg;
    EffectMesh *mesh;
    u32 *ot;

    func_80192CA4();
    func_80194130(D_801BBE1C->unkB8[1].unkBCPtr);
    entry = D_801BBE1C->unkB8[1].unkBCPtr;
    mesh = &entry->unk30;
    arg = &entry->unk40.arg;
    arg->unk04 = D_801BBE08->unk74.structPtr;
    ot = D_801BBE04->unk4C;
    D_801BBE08->unk7C = func_800BB1B4(mesh, arg, ot, 4, D_801BBE08->unk7C);
}

void func_8019447C(void) {
}

void func_80194484(void) {
    D_801BBE20 += 4;
}

void func_8019449C(void) {
}

void func_801944A4(void) {
}

void func_801944AC(void) {
}

void func_801944B4(void) {
}

void func_801944BC(void) {
}

static void func_801944C4(D_801BBE1C_Struct_UnkBC_Struct *arg0, s16 *arg1, s32 arg2) {
    s32 count;
    u8 *colours;
    func_800BB1B4_arg1 *mesh;
    func_801944C4_quad *quad;
    func_800BB368_out *vertices;
    func_801944C4_triangle *triangle;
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
    triangle = (func_801944C4_triangle *)mesh->unk00;
    count = mesh->unk08;
    vertices = mesh->unk04;
    poly3 = (POLY_GT3 *)D_801BBE08->unk7C;
    colours = D_801BBE08->unk74.ptr + index0 * sizeof(s16);
    // The match needs both loops to count down.
    for (; count > 0; count--) {
        // The indices are turned into byte offsets into the vertices, and later into the colours.
        index0 = (triangle->unk0[0] & FUNC_801944C4_MASK_FFF) * sizeof(*vertices);
        index1 = (triangle->unk0[1] & FUNC_801944C4_MASK_FFF) * sizeof(*vertices);
        index2 = (triangle->unk0[2] & FUNC_801944C4_MASK_FFF) * sizeof(*vertices);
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
            AddPrim(GET_OFFSET(u32, D_801BBE04->unk4C, depth), poly3);
            poly3++;
        }
        triangle++;
    }
    count = mesh->unk0A;
    poly4 = (POLY_GT4 *)poly3;
    quad = (func_801944C4_quad *)triangle;
    for (; count > 0; count--) {
        index0 = (quad->unk0[0] & FUNC_801944C4_MASK_FFF) * sizeof(*vertices);
        index1 = (quad->unk0[1] & FUNC_801944C4_MASK_FFF) * sizeof(*vertices);
        index2 = (quad->unk0[2] & FUNC_801944C4_MASK_FFF) * sizeof(*vertices);
        index3 = (quad->unk0[3] & FUNC_801944C4_MASK_FFF) * sizeof(*vertices);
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
            AddPrim(GET_OFFSET(u32, D_801BBE04->unk4C, depth), poly4);
            poly4++;
        }
        quad++;
    }
    D_801BBE08->unk7C = (s32)poly4;
}

void func_80194964(void) {
}

void func_8019496C(void) {
}

void func_80194974(void) {
}

void func_8019497C(void) {
}

void func_80194984(void) {
}

void func_8019498C(void) {
}

static void func_80194994(s32 arg0, u32 *arg1) {
    if (arg0 < FUNC_80194994_COUNT) {
        link_func_801A3F88((u32 *)(arg0 * 4 + (s32)D_801BBE04->unk4C), arg1);
    }
}

void func_801949F8(void) {
}

void func_80194A00(void) {
}

void func_80194A08(void) {
}

void func_80194A10(void) {
}

void func_80194A18(void) {
}

void func_80194A20(void) {
}

void func_80194A28(void) {
}

void func_80194A30(void) {
}

void func_80194A38(void) {
}

void func_80194A40(void) {
}

void func_80194A48(void) {
}

void func_80194A50(void) {
}

void func_80194A58(void) {
}

void func_80194A60(void) {
}

void func_80194A68(void) {
}

void func_80194A70(void) {
}

#ifdef NON_MATCHING
void func_80194A78(void) {
    func_80194A78_view *view;
    func_80194A78_unkB8 *source;
    func_80194A78_unkBC *block = (func_80194A78_unkBC *)D_801BBE1C->unkB8[1].word;
    func_80194A78_prim *prim;
    func_80194A78_vertex *verts;
    func_80194A78_vertex *ends[2];
    func_80194A78_colour *colours;
    // As in the original, target isn't set for a ring that exists and gets no new points.
    D_801BBE1C_Struct *target;
    D_801BBE1C_Struct *other;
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
        source = (func_80194A78_unkB8 *)D_801BBE1C->unkB8[0].word;
        count = source->unk8;
        block = func_80191604(count * sizeof(block->unk20[0]) + sizeof(func_80194A78_unkBC));
        D_801BBE1C->unkB8[1].word = (s32)block;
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
        ((func_80194A78_view *)D_801BBE00)->unk98 = target;
        x = D_801BBE1C->unk94.vx;
        y = D_801BBE1C->unk94.vy;
        z = D_801BBE1C->unk94.vz;
        from = block->unk20[0];
        from[0].vx = x;
        from[0].vy = y;
        from[0].vz = z;
        to = block->unk20[1];
        // The points' pads hold the ring's two angles.
        if (block->unk10 & FUNC_80194A78_UNK10_FLAG_1) {
            angle = func_801923F0(x, z, x + (D_801BBE1C->unk68.parts.unk0[3] >> 16),
                                  z + (D_801BBE1C->unk68.parts.unk0[5] >> 16));
            to[0].pad = angle & 0xFFF;
            from[0].pad = angle & 0xFFF;
            angle = func_801923F0(y, z, y + (D_801BBE1C->unk68.parts.unk0[4] >> 16),
                                  z + (D_801BBE1C->unk68.parts.unk0[5] >> 16));
        } else {
            angle = func_801923F0(x, z, x + source->unk2, z + source->unk6);
            to[0].pad = angle & 0xFFF;
            from[0].pad = angle & 0xFFF;
            angle = func_801923F0(y, z, y + source->unk4, z + source->unk6);
        }
        to[1].pad = angle & 0xFFF;
        from[1].pad = angle & 0xFFF;
        x = rsin(angle);
        ((func_80194A78_view *)D_801BBE00)->unkD0.vy = x;
        angle = from[0].pad;
        x = rcos(angle);
        ((func_80194A78_view *)D_801BBE00)->unkD0.vz = x;
        x = rsin(angle);
        ((func_80194A78_view *)D_801BBE00)->unkD0.vx = x;
        view = (func_80194A78_view *)D_801BBE00;
        side = func_80192944(D_801BBF2C.sv, &view->unkD0, &view->unkA0);
        SetRotMatrix(&((func_80194A78_view *)D_801BBE00)->unkA0);
        x = from[0].vx;
        y = from[0].vy;
        z = from[0].vz;
        gte_ldtr(x, y, z);
        func_80195BD0(D_801BBE1C->unk8C.vz, 0, from, side);
        width = 0;
        if (!(block->unk10 & FUNC_80194A78_UNK10_FLAG_1)) {
            width = D_801BBE1C->unk8C.vx;
        }
        func_80195BD0(D_801BBE1C->unk8C.vz, width, to, side);
        view = (func_80194A78_view *)D_801BBE00;
        view->unk68 = from;
        view->unk6C = to;
        view->unk80 = block->unk0;
        view->unk78 = block->unk4;
        other = func_801911DC(block->unk8);
        ((func_80194A78_view *)D_801BBE00)->unk9C = other;
    } else {
        other = func_801911DC(block->unk6);
        ((func_80194A78_view *)D_801BBE00)->unk98 = other;
        other = func_801911DC(block->unk8);
        ((func_80194A78_view *)D_801BBE00)->unk9C = other;
        if (D_801BBE04->unk45 == 0) {
            if (D_801BBE1C->unk8C.vx < 0) {
                if (D_801BBE1C->unk8C.vx != -2) {
                    count = block->unkE + 1;
                    block->unkE = count;
                    if ((count & 0xFFFF) >= block->unk2) {
                        return;
                    }
                }
                ((func_80194A78_view *)D_801BBE00)->unk6C =
                    ((func_80194A78_unkBC *)D_801BBE1C->unkB8[1].word)->unk20[(u32)block->unk0 % block->unk2];
            } else {
                count = block->unk4 + 1;
                block->unk0++;
                if (count < block->unk2) {
                    block->unk4 = count;
                }
                block = (func_80194A78_unkBC *)D_801BBE1C->unkB8[1].word;
                view = (func_80194A78_view *)D_801BBE00;
                count = block->unk0;
                view->unk80 = count;
                limit = block->unk2;
                target = view->unk98;
                view->unk6C = block->unk20[count % limit];
                to = view->unk6C;
                view->unk68 = block->unk20[(count - 1) % limit];
                view->unk78 = block->unk4;
                from = view->unk68;
                if (block->unk10 & FUNC_80194A78_UNK10_FLAG_1) {
                    width = func_80195B3C(&D_801BBE1C->unk94, from, to);
                    ((func_80194A78_view *)D_801BBE00)->unk94 = width;
                } else {
                    func_8019596C(&target->unk94, from, to);
                }
                view = (func_80194A78_view *)D_801BBE00;
                side = func_80192944(D_801BBF2C.sv, &view->unkE0, &view->unkA0);
                SetRotMatrix(&((func_80194A78_view *)D_801BBE00)->unkA0);
                x = from[0].vx;
                y = from[0].vy;
                z = from[0].vz;
                gte_ldtr(x, y, z);
                if (block->unk10 & FUNC_80194A78_UNK10_FLAG_1) {
                    func_80195BD0(D_801BBE1C->unk8C.vz, ((func_80194A78_view *)D_801BBE00)->unk94, to, side);
                    x = D_801BBE1C->unk94.vx - to[0].vx;
                    y = D_801BBE1C->unk94.vy - to[0].vy;
                    z = D_801BBE1C->unk94.vz - to[0].vz;
                    for (i = 0; i < FUNC_80194A78_POINTS; i++) {
                        to[i].vx += x;
                        to[i].vy += y;
                        to[i].vz += z;
                    }
                } else {
                    func_80195BD0(D_801BBE1C->unk8C.vz, D_801BBE1C->unk8C.vx, to, side);
                    x = to[0].vx;
                    D_801BBE1C->unk94.vx = x;
                    D_801BBE1C->unk50[3].word = x << 16;
                    y = to[0].vy;
                    D_801BBE1C->unk94.vy = y;
                    D_801BBE1C->unk50[4].word = y << 16;
                    z = to[0].vz;
                    D_801BBE1C->unk94.vz = z;
                    D_801BBE1C->unk50[5].word = z << 16;
                    x = target->unk94.vx - x;
                    y = target->unk94.vy - y;
                    z = target->unk94.vz - z;
                    if (target->unk8C.vy >= SquareRoot0(x * x + y * y + z * z)) {
                        D_801BBE1C->unk4A |= 1;
                    } else {
                        D_801BBE1C->unk4A &= 0xFFFE;
                    }
                }
            }
        }
    }

    block = (func_80194A78_unkBC *)D_801BBE1C->unkB8[1].word;
    if (block->unk10 & FUNC_80194A78_UNK10_FLAG_1) {
        width = D_801BBE1C->unk8C.vy;
    } else {
        width = target->unk8C.vx;
    }
    view = (func_80194A78_view *)D_801BBE00;
    view->unk90 = width << 4;
    target = view->unk9C;
    inner = target->unk94.vx | (target->unk94.vy << 8) | (target->unk94.vz << 16) | FUNC_80194A78_UNKCC_FLAG_2000000;
    outer = target->unk8C.vx | (target->unk8C.vy << 8) | (target->unk8C.vz << 16) | FUNC_80194A78_UNKCC_FLAG_2000000;
    colours = (func_80194A78_colour *)(D_801BBE08->unk74.ptr + 0x100);
    view->unk84 = colours;
    view->unkF0 = block->unkA;
    view->unkF4 = block->unkC;
    view->unkF8 = block->unk2;
    func_80195D8C(inner, outer, (CVECTOR *)colours);
    func_801933E0();
    from = ((func_80194A78_unkBC *)D_801BBE1C->unkB8[1].word)->unk20[(u32)block->unk0 % block->unk2];
    prim = (func_80194A78_prim *)D_801BBE08->unk7C;
    ((func_80194A78_view *)D_801BBE00)->unk6C = from;
    verts = (func_80194A78_vertex *)D_801BBE08->unk74.ptr;
    for (i = 0; i < FUNC_80194A78_POINTS; i++, from++, verts++) {
        view = (func_80194A78_view *)D_801BBE00;
        verts->unk4.word = RotTransPers(from, &verts->unk0, &view->unkFC, &view->unkFC);
    }
    view = (func_80194A78_view *)D_801BBE00;
    view->unk7C = 0;
    view->unk60 = (D_801BBE1C->unkCC & FUNC_80194A78_UNKCC_FLAG_2000000) | FUNC_80194A78_VALUE_38000000;
    view->unk64 = D_801BBE1C->unk8C.pad | FUNC_80194A78_VALUE_E1000000;
    view->unk88 = block->unk4;
    colours = view->unk84;
    count = block->unkE;
    if (count != 0) {
        colours += count;
        view->unk88 = block->unk4 - count;
    }
    while (1) {
        view = (func_80194A78_view *)D_801BBE00;
        step = view->unk7C + 1;
        view->unk7C = step;
        if (view->unk88 < step) {
            break;
        }
        from = ((func_80194A78_unkBC *)D_801BBE1C->unkB8[1].word)->unk20[(block->unk0 - step) % block->unk2];
        view->unk68 = from;
        // The two halves of the buffer take turns as the near and the far ring.
        verts = (func_80194A78_vertex *)D_801BBE08->unk74.ptr;
        if (step & 1) {
            view->unk74 = verts;
            view->unk70 = verts + 16;
            verts += 16;
        } else {
            view->unk70 = verts;
            view->unk74 = verts + 16;
        }
        for (i = 0; i < FUNC_80194A78_POINTS; i++, from++, verts++) {
            gte_func_801A459C(from);
            gte_rtps();
            gte_stsxy(&verts->unk0);
            gte_stsz(&a);
            verts->unk4.half = a;
        }
        view = (func_80194A78_view *)D_801BBE00;
        ends[0] = view->unk74;
        ends[1] = view->unk70;
        // Points 1 to 4 and 5 to 8 are two crosses around point 0: each has two outer faces and two inner ones.
        for (i = 0; i < FUNC_80194A78_SIDES; i++) {
            view = (func_80194A78_view *)D_801BBE00;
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
            func_80195908(ends[0][a].unk4.half + ends[0][b].unk4.half + ends[1][a].unk4.half + ends[1][b].unk4.half, &prim->tag);
            prim++;
        }
        colours++;
    }
    D_801BBE08->unk7C = (s32)prim;
}
#else
INCLUDE_ASM("asm/ovl/effect_202/nonmatchings/effect_202", func_80194A78);
#endif

void func_80195908(s32 arg0, u32 *arg1) {
    link_func_801A3F88((u32 *)((arg0 / 4 >> 4) * 4 + (s32)D_801BBE04->unk4C), arg1);
}

void func_8019596C(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2) {
    s32 x = arg1->vx;
    s32 targetX = arg0->vx;
    s32 z = arg1->vz;
    s32 targetZ = arg0->vz;
    s32 y = arg1->vy;
    s32 targetY = arg0->vy;
    D_801BBE00_Struct *scratch;
    SVECTOR *delta;
    SVECTOR *pos;
    s32 step;
    s32 angle;

    arg2[0].pad = func_80195AAC(arg1[0].pad, func_801923F0(x, z, targetX, targetZ), D_801BBE1C->unk8C.vy);
    arg2[1].pad = func_80195AAC(arg1[1].pad, func_801923F0(y, z, targetY, targetZ), D_801BBE1C->unk8C.vy);
    scratch = D_801BBE00;
    delta = &((func_80199628_view *)scratch)->unkC0[1].parts.unk0;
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

static s32 func_80195AAC(s32 arg0, s32 arg1, s32 arg2) {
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

s32 func_80195B3C(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2) {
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
    D_801BBE00_Struct *scratch = D_801BBE00;
    SVECTOR *pos = &scratch->unkF0.sv;
    SVECTOR *delta;

    pos->vx = x0;
    pos->vy = y0;
    pos->vz = z0;
    delta = &((func_80199628_view *)scratch)->unkC0[1].parts.unk0;
    delta->vx = dx;
    delta->vy = dy;
    delta->vz = dz;
    x1 = dx * dx;
    y1 = dy * dy;
    z1 = dz * dz;
    return SquareRoot0(x1 + y1 + z1);
}

void func_80195BD0(s32 arg0, s32 arg1, SVECTOR *arg2, s32 arg3) {
    func_80195BD0_view *view = (func_80195BD0_view *)&D_801BBE00;
    D_801BBE00_Struct *scratch = view->unk0;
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
void func_80195D8C(u32 arg0, u32 arg1, CVECTOR *arg2) {
    CVECTOR *from;
    SVECTOR colour;
    u32 code = FUNC_80195D8C_CODE_G4 << 24;
    s32 count;
    s32 weight;
    s32 step;
    u32 inner;
    u32 outer;

    // The original loads the colour register straight from a register, for which the SDK has no macro.
    gte_ldrgb(&code);
    D_801BBE00->unkD0.words[4] = (arg0 & FUNC_80195D8C_MASK_2FFFFFF) | FUNC_80195D8C_VALUE_38000000;
    D_801BBE00->unkD0.words[5] = (arg1 & FUNC_80195D8C_MASK_2FFFFFF) | FUNC_80195D8C_VALUE_38000000;
    from = (CVECTOR *)&D_801BBE00->unkD0.words[4];
    count = D_801BBE00->unkF0.vec.vx;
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
            arg2[0].cd = FUNC_80195D8C_CODE_G4;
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
            arg2[1].cd = FUNC_80195D8C_CODE_G4;
            arg2 += 2;
            weight += step;
        }
    }
    count = D_801BBE00->unkF0.vec.vy - D_801BBE00->unkF0.vec.vx;
    inner = D_801BBE00->unkD0.words[4];
    outer = D_801BBE00->unkD0.words[5];
    for (; count > 0; count--) {
        *(u32 *)&arg2[0] = inner;
        *(u32 *)&arg2[1] = outer;
        arg2 += 2;
    }
    count = D_801BBE00->unkF0.vec.vz - D_801BBE00->unkF0.vec.vy;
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
            arg2[0].cd = FUNC_80195D8C_CODE_G4;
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
            arg2[1].cd = FUNC_80195D8C_CODE_G4;
            arg2 += 2;
            weight -= step;
        }
    }
    for (count = D_801BBE00->unkF0.vec.vz; count > 0; count--) {
        *(u32 *)&arg2[0] = FUNC_80195D8C_CODE_G4 << 24;
        *(u32 *)&arg2[1] = FUNC_80195D8C_CODE_G4 << 24;
        arg2 += 2;
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_202/nonmatchings/effect_202", func_80195D8C);
#endif

void func_80196034(void) {
}

void func_8019603C(void) {
}

void func_80196044(void) {
}

void func_8019604C(void) {
}

void func_80196054(void) {
}

void func_8019605C(void) {
}

void func_80196064(void) {
}

void func_8019606C(void) {
}

void func_80196074(void) {
    D_801BBE1C->unk18.bytes[0] = 0;
    D_801BBE1C->unk48 = 0;
    func_80191188(4);
    D_801BBE20++;
}

void func_801960B8(void) {
    POLY_F4 *poly;
    DR_MODE *mode;
    s32 depth = 0;
    s32 red;
    s32 green;
    s32 blue;
    u32 colour;

    if (D_801BBE1C->unkDE & 0x60) {
        depth = D_801BBE1C->unkB8[2].word;
    }
    ((func_8019751C_view *)D_801BBE00)->unkF0.word = getTPage(0, 1, 0, 0);
    red = D_801BBE1C->unk94.vx;
    green = D_801BBE1C->unk94.vy;
    blue = D_801BBE1C->unk94.vz;
    if (red < 0) {
        red = -red;
        ((func_8019751C_view *)D_801BBE00)->unkF0.word = getTPage(0, 2, 0, 0);
        if (red > 255) {
            red = 255;
        }
    } else if (red > 255) {
        red = 255;
    }
    if (green < 0) {
        green = -green;
        ((func_8019751C_view *)D_801BBE00)->unkF0.word = getTPage(0, 2, 0, 0);
        if (green > 255) {
            green = 255;
        }
    } else if (green > 255) {
        green = 255;
    }
    if (blue < 0) {
        blue = -blue;
        ((func_8019751C_view *)D_801BBE00)->unkF0.word = getTPage(0, 2, 0, 0);
        if (blue > 255) {
            blue = 255;
        }
    } else if (blue > 255) {
        blue = 255;
    }
    green <<= 8;
    blue <<= 16;
    poly = (POLY_F4 *)D_801BBE08->unk7C;
    setPrimLen(poly, 5);
    colour = red | green | blue;
    if (colour == 0) {
        return;
    }
    colour |= 0x2A000000;
    *(u32 *)&poly->r0 = colour;
    *(s32 *)&poly->x0 = 0;
    *(s32 *)&poly->x1 = 320;
    *(s32 *)&poly->x2 = 256 << 16;
    *(s32 *)&poly->x3 = (256 << 16) | 320;
    link_func_801A3F88(&D_801BBE04->unk4C[depth], poly);
    poly++;
    mode = (DR_MODE *)poly;
    SetDrawMode(mode, 0, 0, ((func_8019751C_view *)D_801BBE00)->unkF0.word, NULL);
    link_func_801A3F88(&D_801BBE04->unk4C[0], mode);
    mode++;
    D_801BBE08->unk7C = (s32)mode;
}

#ifdef NON_MATCHING
void func_801962C0(void) {
    func_801962C0_point *point;
    func_801962C0_depth depth;
    POLY_FT4 *poly;
    POLY_FT4 *poly2;
    s32 radius;
    s32 step;
    s32 angle;
    s32 color;
    s32 v;
    s32 i;

    depth.word = D_801BBE1C->unkB8[0].ptr[0];
    func_80191D70(depth.word);
    D_801BBE00->unk68.word = D_801BBE00->unkF0.fields.unkC.word;
    D_801BBE00->unk6C = func_80191DE8(depth.word);
    if (D_801BBE1C->unkDE & D_801BBE1C_STRUCT_UNKDE_FLAG_20) {
        D_801BBE00->unk64.word = D_801BBE1C->unkB8[2].word;
    } else {
        D_801BBE00->unk64.word = -1;
    }
    func_80192F44();
    point = (func_801962C0_point *)D_801BBE08->unk74.structPtr;
    D_801BBE00->unkC0.sv.vz = 2048;
    step = D_801BBE1C->unk94.vz;
    angle = D_801BBE1C->unk94.vy << 4;
    radius = D_801BBE1C->unk94.vx;
    for (i = 0; i < 127; i++) {
        D_801BBE00->unkC0.sv.vy = (rsin(angle) * radius) >> 12;
        D_801BBE00->unkC0.sv.vx = -2032;
        point[0].unk4 = RotTransPers(&D_801BBE00->unkC0.sv, &point[0].unk0, &D_801BBE00->unkF0.fields.unk8,
                                     &D_801BBE00->unkF0.fields.unkC.word);
        D_801BBE00->unkC0.sv.vx = 0;
        point[1].unk4 = RotTransPers(&D_801BBE00->unkC0.sv, &point[1].unk0, &D_801BBE00->unkF0.fields.unk8,
                                     &D_801BBE00->unkF0.fields.unkC.word);
        D_801BBE00->unkC0.sv.vx = 2032;
        point[2].unk4 = RotTransPers(&D_801BBE00->unkC0.sv, &point[2].unk0, &D_801BBE00->unkF0.fields.unk8,
                                     &D_801BBE00->unkF0.fields.unkC.word);
        point += 3;
        D_801BBE00->unkC0.sv.vz -= 32;
        angle += step;
    }
    v = 1;
    poly = (POLY_FT4 *)D_801BBE08->unk7C;
    point = (func_801962C0_point *)D_801BBE08->unk74.structPtr;
    color = D_801BBE1C->unkCC | FUNC_80191A14_VALUE_2C000000;
    for (i = 0; i < 126; i++) {
        setlen(poly, 9);
        poly2 = poly + 1;
        setlen(poly2, 9);
        *(s32 *)&poly->r0 = *(s32 *)&poly2->r0 = color;
        poly->tpage = poly2->tpage = D_801BBE00->unk68.word;
        poly->clut = poly2->clut = D_801BBE00->unk6C;
        poly->u0 = poly->u2 = 0;
        poly->u1 = poly->u3 = 127;
        poly2->u0 = poly2->u2 = 0;
        poly2->u1 = poly2->u3 = 127;
        poly->v0 = poly->v1 = poly2->v0 = poly2->v1 = v;
        poly->v2 = poly->v3 = poly2->v2 = poly2->v3 = v + 2;
        *(s32 *)&poly->x0 = point[0].unk0;
        *(s32 *)&poly->x1 = point[1].unk0;
        *(s32 *)&poly->x2 = point[3].unk0;
        *(s32 *)&poly->x3 = point[4].unk0;
        *(s32 *)&poly2->x0 = point[2].unk0;
        *(s32 *)&poly2->x1 = point[1].unk0;
        *(s32 *)&poly2->x2 = point[5].unk0;
        *(s32 *)&poly2->x3 = point[4].unk0;
        if (D_801BBE00->unk64.word < 0) {
            depth.word = point[0].unk4 + point[1].unk4 + point[3].unk4 + point[4].unk4;
            depth.word = (depth.word / 4 >> 2) * sizeof(u32);
            AddPrim(GET_OFFSET(u32, D_801BBE04->unk4C, depth.word), poly);
            depth.word = point[1].unk4 + point[2].unk4 + point[4].unk4 + point[5].unk4;
            depth.word = (depth.word / 4 >> 2) * sizeof(u32);
            AddPrim(GET_OFFSET(u32, D_801BBE04->unk4C, depth.word), poly2);
        } else {
            depth.word = (D_801BBE00->unk64.word >> 2) * sizeof(u32);
            depth.ot = GET_OFFSET(u32, D_801BBE04->unk4C, depth.word);
            AddPrim(depth.ot, poly);
            AddPrim(depth.ot, poly2);
        }
        poly += 2;
        point += 3;
        v += 2;
    }
    D_801BBE08->unk7C = (s32)poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_202/nonmatchings/effect_202", func_801962C0);
#endif

void func_801966A8(void) {
}

void func_801966B0(void) {
    D_801BBE1C_Struct_UnkBC_Struct2 *block;
    D_801BBE08_Struct_Unk74_Struct *record;
    SVECTOR *point;
    s16 *src;
    s16 *to;
    func_801966B0_index index;
    s16 *toList;
    s32 *file;
    s32 value;
    s32 other;
    s32 i;
    s32 count;
    s32 xScale;
    s32 yScale;
    s32 zScale;
    s32 scale;
    s32 limit;
    SVECTOR unused;

    if (D_801BBE1C->unkB8[1].unkBCPtr2 == NULL) {
        src = D_801BBE1C->unkB8[0].ptr;
        value = src[1];
        block = func_80191604(value * sizeof(SVECTOR) + sizeof(D_801BBE1C_Struct_UnkBC_Struct2));
        D_801BBE1C->unkB8[1].unkBCPtr2 = block;
        block->unk4 = value;
        value = src[0];
        func_80191D70(value);
        block->unk8 = D_801BBE00->unkF0.fields.unkC.word;
        block->unkA = func_80191DE8(value);
        block->unk18 = src[4];
        file = func_801916FC(src[2]);

        block->unkC = (s16 *)((u8 *)file + file[5]);
        block->unk14 = file[6];
        file = func_801916FC(src[3]);
        block->unk10 = (s16 *)((u8 *)file + file[5]);
        block->unk16 = file[6];
        D_801BBE00->unk74 = src[7];
        block->unk1A = src[5];
        block->unk1B = src[6];
        block->unk2 = 0;
        if (D_801BBE00->unk74 & D_801BBE00_STRUCT_UNK74_FLAG_1) {
            D_801BBE00->unk78 = ~((block->unk14 << 8) / block->unk4) + 1;
            D_801BBE00->unk7C = ~((block->unk16 << 8) / block->unk4) + 1;
            D_801BBE00->unk80.word = (block->unk14 - 1) << 8;
            D_801BBE00->unk84 = (block->unk16 - 1) << 8;
        } else {
            D_801BBE00->unk78 = (block->unk14 << 8) / block->unk4;
            D_801BBE00->unk7C = (block->unk16 << 8) / block->unk4;
            D_801BBE00->unk80.word = 0;
            D_801BBE00->unk84 = 0;
        }
        D_801BBE00->unk88 = 0;
        D_801BBE00->unk8C = (D_801BBE1C->unk94.vy << 8) / block->unk4;
        point = block->unk20;
        index.ptr = block->unkC;
        toList = block->unk10;
        D_801BBE00->unkF0.fields.unk0.word = block->unk18;
        xScale = func_801916CC(256);
        yScale = func_801916CC(256);
        zScale = func_801916CC(256);

        for (i = block->unk4; i > 0; i--) {
            value = (D_801BBE00->unk80.word >> 8) * sizeof(SVECTOR);
            src = (s16 *)((u8 *)index.ptr + value);
            value = (D_801BBE00->unk84 >> 8) * sizeof(SVECTOR);
            to = (s16 *)((u8 *)toList + value);
            value = src[0];
            other = to[0];
            other = xScale * (other - value) / 256;
            point->vx = value + other;
            value = src[1];
            other = to[1];
            other = yScale * (other - value) / 256;
            point->vy = value + other + (D_801BBE00->unk88 >> 8);
            value = src[2];
            other = to[2];
            other = zScale * (other - value) / 256;
            point->vz = value + other;
            point->pad = D_801BBE00->unkF0.fields.unk0.word;
            point++;
            D_801BBE00->unk80.word += D_801BBE00->unk78;
            D_801BBE00->unk84 += D_801BBE00->unk7C;
            D_801BBE00->unk88 += D_801BBE00->unk8C;
        }
    }
    block = D_801BBE1C->unkB8[1].unkBCPtr2;
    point = block->unk20;
    D_801BBE00->unk60.svPtr = point;
    record = D_801BBE08->unk74.unk74Ptr;
    func_80192F44();
    i = block->unk4;
    D_801BBE00->unk64.word = i;
    D_801BBE00->unkC0.sv.vz = 0;
    D_801BBE00->unkC0.sv.vy = 0;

    limit = D_801BBE1C->unk94.vx;
    index.word = block->unk4 - 1;
    count = limit + 1;
    if (count > i) {
        count = i;
    }
    for (; i > 0; i--) {
        point = GET_OFFSET(SVECTOR, D_801BBE00->unk60.halfPtr, index.word % block->unk4 * sizeof(SVECTOR));
        SetRotMatrix(&((func_801966B0_view *)D_801BBE00)->unkC0[1].mtx);
        SetTransMatrix(&((func_801966B0_view *)D_801BBE00)->unkC0[1].mtx);
        value = RotTransPers(point, &record->unk0.word, &D_801BBE00->unk90.words.unk8, &D_801BBE00->unk90.words.unkC);
        record->unk4 = value;
        RotTrans(point, (VECTOR *)((func_801966B0_view *)D_801BBE00)->unkC0[0].mtx.t, &D_801BBE00->unk90.words.unkC);
        SetRotMatrix(&D_801BC96C[0].mtx);
        SetTransMatrix(&((func_801966B0_view *)D_801BBE00)->unkC0[0].mtx);
        D_801BBE00->unkC0.sv.vx = point->pad;
        RotTransPers(&D_801BBE00->unkC0.sv, &D_801BBE00->unk90.words.unk4, &D_801BBE00->unk90.words.unk8,
                     &D_801BBE00->unk90.words.unkC);
        record->unk10 = D_801BBE00->unk90.halves.unk4.half[0] - record->unk0.half[0];
        if (i < 5) {
            scale = i - 1;
            scale <<= 6;
            record->unk14 = func_8019229C(D_801BBE1C->unkCC, scale);
        } else {
            if (count >= i) {
                value = count - i;
            }
            if (value < 4) {
                record->unk14 = func_8019229C(D_801BBE1C->unkCC, value << 6);
            } else {
                record->unk14 = D_801BBE1C->unkCC;
            }
        }
        index.word--;
        record++;
    }
    i = D_801BBE1C->unk94.vx + 1;
    if (block->unk4 < i) {
        i = block->unk4;
    }
    value = (block->unk4 - i) * sizeof(D_801BBE08_Struct_Unk74_Struct);
    func_80196D4C(i, block, GET_OFFSET(D_801BBE08_Struct_Unk74_Struct, D_801BBE08->unk74.unk74Ptr, value),
                  D_801BBE1C->unk94.vz * block->unk1B);
}

void func_80196D4C(s32 arg0, D_801BBE1C_Struct_UnkBC_Struct2 *arg1, D_801BBE08_Struct_Unk74_Struct *arg2, s32 arg3) {
    POLY_FT4 *poly;
    POLY_GT4 *quad;
    func_80196D4C_prim prim;
    s32 previous;
    func_80196D4C_prim next;
    s32 normal;
    func_80196D4C_offset x;
    s32 y;
    s32 count;

    D_801BBE00->unkF0.fields.unk0.unk74Ptr = arg2;
    prim.word = func_801923F0(arg2[0].unk0.half[1], arg2[0].unk0.half[0], arg2[1].unk0.half[1], arg2[1].unk0.half[0]);
    normal = prim.word + 0x400;
    next.word = arg2->unk10;
    x.word = next.word * rcos(normal) >> 12;
    y = next.word * rsin(normal) >> 12;
    previous = prim.word;
    arg2->unk8.half[0] = arg2->unk0.half[0] + x.word;
    arg2->unk8.half[1] = arg2->unk0.half[1] + y;
    arg2->unkC.half[0] = arg2->unk0.half[0] - x.word;
    arg2->unkC.half[1] = arg2->unk0.half[1] - y;
    arg2++;
    for (count = arg0 - 1; count >= 2; count--) {
        next.word = previous + 0x800;
        prim.word = func_801923F0(arg2[0].unk0.half[1], arg2[0].unk0.half[0], arg2[1].unk0.half[1],
                                  arg2[1].unk0.half[0]);
        previous = prim.word;
        normal = func_801971F4(previous, next.word, normal);
        prim.word = arg2->unk10;
        x.word = prim.word * rcos(normal) >> 12;
        y = prim.word * rsin(normal) >> 12;
        arg2->unk8.half[0] = arg2->unk0.half[0] + x.word;
        arg2->unk8.half[1] = arg2->unk0.half[1] + y;
        arg2->unkC.half[0] = arg2->unk0.half[0] - x.word;
        arg2->unkC.half[1] = arg2->unk0.half[1] - y;
        arg2++;
    }
    prim.word = arg2->unk10;
    x.word = prim.word * rcos(normal) >> 12;
    y = prim.word * rsin(normal) >> 12;
    arg2->unk8.half[0] = arg2->unk0.half[0] + x.word;
    arg2->unk8.half[1] = arg2->unk0.half[1] + y;
    arg2->unkC.half[0] = arg2->unk0.half[0] - x.word;
    arg2->unkC.half[1] = arg2->unk0.half[1] - y;

    poly = (POLY_FT4 *)D_801BBE08->unk7C;
    D_801BBE00->unk68.word = arg1->unk8;
    D_801BBE00->unk6C = arg1->unkA;
    arg3 &= 0xFF;
    D_801BBE00->unkF0.fields.unk4 = arg1->unk1A - 1;
    D_801BBE00->unkF0.fields.unk8 = arg1->unk1B;
    arg2 = D_801BBE00->unkF0.fields.unk0.unk74Ptr;
    for (count = arg0 - 1; count > 0; count--) {
        if (arg2[0].unk14 == arg2[1].unk14) {
            setPrimLen(poly, 9);
            poly->tpage = D_801BBE00->unk68.word;
            poly->clut = D_801BBE00->unk6C;
            *(s32 *)&poly->r0 = arg2[0].unk14 | FUNC_801A17B8_VALUE_2C000000;
            *(s32 *)&poly->x0 = arg2[0].unk8.word;
            *(s32 *)&poly->x1 = arg2[0].unkC.word;
            *(s32 *)&poly->x2 = arg2[1].unk8.word;
            *(s32 *)&poly->x3 = arg2[1].unkC.word;
            poly->u0 = poly->u2 = 1;
            poly->u1 = poly->u3 = D_801BBE00->unkF0.fields.unk4;
            poly->v0 = poly->v1 = arg3;
            arg3 += D_801BBE00->unkF0.fields.unk8;
            if (arg3 >= 0x100) {
                arg3 = 0;
                poly->v2 = poly->v3 = 0xFF;
            } else {
                poly->v2 = poly->v3 = arg3;
            }
            prim.ft4 = poly;
            next.ft4 = prim.ft4 + 1;
        } else {
            quad = (POLY_GT4 *)poly;
            setPrimLen(quad, 12);
            quad->tpage = D_801BBE00->unk68.word;
            quad->clut = D_801BBE00->unk6C;
            *(s32 *)&quad->r0 = *(s32 *)&quad->r1 = arg2[0].unk14 | FUNC_80196D4C_VALUE_3C000000;
            *(s32 *)&quad->r2 = *(s32 *)&quad->r3 = arg2[1].unk14;
            *(s32 *)&quad->x0 = arg2[0].unk8.word;
            *(s32 *)&quad->x1 = arg2[0].unkC.word;
            *(s32 *)&quad->x2 = arg2[1].unk8.word;
            *(s32 *)&quad->x3 = arg2[1].unkC.word;
            quad->u0 = quad->u2 = 1;
            quad->u1 = quad->u3 = D_801BBE00->unkF0.fields.unk4;
            quad->v0 = quad->v1 = arg3;
            arg3 += D_801BBE00->unkF0.fields.unk8;
            if (arg3 >= 0x100) {
                arg3 = 0;
                quad->v2 = quad->v3 = 0xFF;
            } else {
                quad->v2 = quad->v3 = arg3;
            }
            prim.gt4 = quad;
            next.gt4 = prim.gt4 + 1;
        }
        x.word = ((arg2[0].unk4 + arg2[1].unk4) / 2 >> 2) * sizeof(*D_801BBE04->unk4C);
        x.ptr = GET_OFFSET(u32, D_801BBE04->unk4C, x.word);
        AddPrim(x.ptr, prim.ft4);
        D_801BBE00->unk70++;
        arg2++;
        poly = next.ft4;
    }
    D_801BBE08->unk7C = (s32)poly;
}

s32 func_801971F4(s32 arg0, s32 arg1, s32 arg2) {
    s32 range; // the match needs this to hold the value being swapped too
    s32 middle;
    s32 angle;

    arg0 &= 0xFFF;
    arg1 &= 0xFFF;
    if (arg1 < arg0) {
        range = arg1;
        arg1 = arg0;
        arg0 = range;
    }
    range = arg1 - arg0;
    if (range < 0x800) {
        range /= 2;
        middle = range + arg0;
    } else {
        range = 0x1000 - range;
        range /= 2;
        middle = range + arg1;
    }
    angle = middle & 0xFFF;
    if (arg2 < angle) {
        range = arg2;
        arg2 = angle;
        angle = range;
    }
    range = arg2 - angle;
    if (range >= 0x400) {
        if (range < 0xC00) {
            middle += 0x800;
        }
    }
    return middle & 0xFFF;
}

void func_80197288(void) {
}

void func_80197290(void) {
    D_801BBE00->unk48 = 0;
    D_801BBE00->unk44.word = 0;
    D_801BBE00->unk40 = 0;
    D_801BBE00->unk4C = D_801BBE1C->unkB8[1].ptr;
    func_80192BF8();
    func_8019751C(NULL);
}

void func_801972D8(void) {
    D_801BBE00->unk4C = D_801BBE1C->unkB8[1].ptr;
    D_801BBE00->unk48 = 0;
    D_801BBE00->unk44.word = 0;
    D_801BBE00->unk40 = 0;
    func_80192CA4();
    func_8019751C(NULL);
}

void func_80197320(void) {
    s16 *dest;

    D_801BBE00->unk4C = D_801BBE1C->unkB8[1].ptr;
    D_801BBE00->unk48 = 0;
    D_801BBE00->unk44.word = 0;
    D_801BBE00->unk40 = 0;
    func_80192F44();
    dest = D_801BBE00->unk20.half;
    dest[0] = D_801BBE1C->unk94.vx;
    dest[1] = D_801BBE1C->unk94.vy;
    dest[2] = D_801BBE1C->unk94.vz;
    dest[3] = D_801BBE1C->unkB8[2].half[1];
    func_8019751C(dest);
}

void func_801973A8(void) {
    MATRIX *matrix;
    D_801BBE00_Struct *unk5C;

    SetRotMatrix(&D_801BBFAC[0].mtx);
    SetTransMatrix(&D_801BBFAC[0].mtx);
    gte_ldv0(&D_801BBE1C->unk94);
    gte_rt();
    gte_mvlvtr();
    matrix = &D_801BBE00->unk20.mtx;
    RotMatrix(&D_801BBE1C->unk8C, matrix);
    MulMatrix2(&D_801BBFAC[0].mtx, matrix);
    SetRotMatrix(matrix);
    unk5C = D_801BBE00;
    unk5C->unk40 = unk5C->unk44.word = unk5C->unk48 = D_801BBE1C->unkB8[0].word;
    unk5C->unk4C = D_801BBE1C->unkB8[1].ptr;
    func_8019751C(NULL);
}

void func_8019748C(void) {
    D_801BBE1C_Struct *src = D_801BBE1C;
    SVECTOR *rotation = &D_801BBE00->unk90.sv;

    rotation->vx = src->unk8C.vx;
    rotation->vy = src->unk8C.vy;
    rotation->vz = 0;
    func_8019317C(&src->unk94, rotation, src->unk8C.vz * 16, 0);
    D_801BBE00->unk48 = 0;
    D_801BBE00->unk44.word = 0;
    D_801BBE00->unk40 = 0;
    D_801BBE00->unk4C = D_801BBE1C->unkB8[1].ptr;
    func_8019751C(NULL);
}

void func_80197514(void) {
}

#ifdef NON_MATCHING
void func_8019751C(s16 *arg0) {
    func_8019751C_view *view = (func_8019751C_view *)D_801BBE00;
    func_8019751C_mesh *mesh;
    func_8019751C_mesh *mesh0;
    func_8019751C_mesh *mesh1;
    func_8019751C_vertex *out;
    D_801BBE1C_Struct *entry;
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

    view->unk60 = (void *)D_801BBE08->unk7C;
    view->unk50 = D_801BBE1C->unk8C.pad | 0xE1000200;
    view->unk54 = D_801BBE1C->unk94.pad;
    view->unk84 = D_801BBE1C->unkCC & FUNC_80191A14_MASK_2FFFFFF;
    view->unk8C = view->unk84 & D_801BBE1C_STRUCT_UNKCC_FLAG_2000000;
    view->unk5C = D_801BBE04->unk4C;
    view->unk90 = D_801BBE1C->unkDE;
    view->unk94 = D_801BBE1C->unkB8[2].half[0];
    view->unk98 = (u16)D_801BBE1C->unk9E;
    mesh = (func_8019751C_mesh *)D_801BBE1C->unkD8;
    view->unk68 = mesh;
    view->unk6C = GET_OFFSET(void, mesh, mesh->unk8);
    view->unk74 = GET_OFFSET(SVECTOR, mesh, mesh->unk14);
    view->unk78 = GET_OFFSET(SVECTOR, mesh, mesh->unk1C);
    view->unk7C = (func_8019751C_vertex *)D_801BBE08->unk74.word;
    view->unk80 = (SVECTOR *)&view->unk7C[mesh->unk18];
    view->unk88 = &view->unk80[mesh->unk20];
    if (view->unk4C != NULL) {
        part = view->unk4C;
        entry = func_801911DC(part[0]);
        mesh0 = (func_8019751C_mesh *)func_801916FC(part[1]);
        mesh1 = (func_8019751C_mesh *)func_801916FC(part[2]);
        view = (func_8019751C_view *)D_801BBE00;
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
        view = (func_8019751C_view *)D_801BBE00;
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
    view = (func_8019751C_view *)D_801BBE00;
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
        if (!(D_801BBE1C->unk4C & 0x2)) {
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
    if (D_801BBE1C->unkE1 != 0) {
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
        view = (func_8019751C_view *)D_801BBE00;
        part = view->unk6C;
        if (part[1] == -1) {
            break;
        }
        type = part[0];
        view->unk70 = part[1];
        view->unk6C = part + 2;
        view->unk58 = (u8 *)view->unk6C + D_801A2D5C[type] * view->unk70;
        if (D_801BBE1C->unk4C & 0x2) {
            type += 20;
        }
        if (D_801BBE1C->unk4C & 0x4) {
            type += 40;
        }
        D_801A2C6C[type]();
        view = (func_8019751C_view *)D_801BBE00;
        view->unk6C = view->unk58;
    }
    D_801BBE08->unk7C = (s32)view->unk60;
}
#else
INCLUDE_ASM("asm/ovl/effect_202/nonmatchings/effect_202", func_8019751C);
#endif

void func_80197DD8(void) {
}

void func_80197DE0(void) {
}

void func_80197DE8(void) {
}

void func_80197DF0(void) {
}

void func_80197DF8(void) {
}

void func_80197E00(void) {
}

void func_80197E08(void) {
}

#ifdef NON_MATCHING
void func_80197E10(void) {
    func_8019751C_view *view;
    func_8019751C_vertex *verts[3];
    func_80197E10_record *record;
    func_80197E10_prim *poly;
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

    func_801989FC(((func_8019751C_view *)D_801BBE00)->unk84);
    view = (func_8019751C_view *)D_801BBE00;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_8019751C_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 3; i++) {
            verts[i] = GET_OFFSET(func_8019751C_vertex, view->unk7C, record->unkC[i]);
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
        if ((flags >> 16) & FUNC_8019751C_CLIP_MASK) {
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
        poly = (func_80197E10_prim *)PSX_LINK_ADDR(poly) + 1;
    } while (record++, --count > 0);
    view->unk60 = poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_202/nonmatchings/effect_202", func_80197E10);
#endif

#ifdef NON_MATCHING
void func_80197FD4(void) {
    func_8019751C_view *view;
    func_8019751C_vertex *verts[3];
    func_80197FD4_record *record;
    POLY_FT3 *poly;
    u32 *ot;
    s32 xy[3];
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
    s32 i;

    func_801989FC(((func_8019751C_view *)D_801BBE00)->unk84);
    view = (func_8019751C_view *)D_801BBE00;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_8019751C_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 3; i++) {
            verts[i] = GET_OFFSET(func_8019751C_vertex, view->unk7C, record->unkA[i]);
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
        if ((flags >> 16) & FUNC_8019751C_CLIP_MASK) {
            continue;
        }
        depth = ((verts[0]->unk4.word + verts[1]->unk4.word + verts[2]->unk4.word) & 0xFFFF) / 3;
        ot = &table[(depth & 0x3FFC) >> 2];
        setlen(poly, 7);
        clut = view->unk54;
        poly->tpage = view->unk50 | record->unk12;
        uv0 = record->unk4[0];
        poly->clut = record->unk10 + clut;
        offset = view->unk98;
        uv1 = record->unk4[1];
        uv2 = record->unk4[2];
        *(u16 *)&poly->u0 = uv0 + offset;
        *(u16 *)&poly->u1 = uv1 + offset;
        *(u16 *)&poly->u2 = uv2 + offset;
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
INCLUDE_ASM("asm/ovl/effect_202/nonmatchings/effect_202", func_80197FD4);
#endif

#ifdef NON_MATCHING
void func_801981A8(void) {
    func_8019751C_view *view;
    func_8019751C_vertex *verts[3];
    func_801981A8_record *record;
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

    func_801989FC(((func_8019751C_view *)D_801BBE00)->unk84);
    view = (func_8019751C_view *)D_801BBE00;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    bothSides = view->unk90 & FUNC_8019751C_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 3; i++) {
            verts[i] = GET_OFFSET(func_8019751C_vertex, view->unk7C, record->unk12[i]);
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
        if ((flags >> 16) & FUNC_8019751C_CLIP_MASK) {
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
INCLUDE_ASM("asm/ovl/effect_202/nonmatchings/effect_202", func_801981A8);
#endif

void func_8019839C(void) {
}

void func_801983A4(void) {
}

void func_801983AC(void) {
}

void func_801983B4(void) {
}

void func_801983BC(void) {
}

void func_801983C4(void) {
}

void func_801983CC(void) {
}

#ifdef NON_MATCHING
void func_801983D4(void) {
    func_8019751C_view *view;
    func_8019751C_vertex *verts[4];
    func_801983D4_record *record;
    func_801983D4_prim *poly;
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

    func_801989FC(((func_8019751C_view *)D_801BBE00)->unk84);
    view = (func_8019751C_view *)D_801BBE00;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_8019751C_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 4; i++) {
            verts[i] = GET_OFFSET(func_8019751C_vertex, view->unk7C, record->unk10[i]);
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
        if ((flags >> 16) & FUNC_8019751C_CLIP_MASK) {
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
        poly = (func_801983D4_prim *)PSX_LINK_ADDR(poly) + 1;
    } while (record++, --count > 0);
    view->unk60 = poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_202/nonmatchings/effect_202", func_801983D4);
#endif

#ifdef NON_MATCHING
void func_801985B4(void) {
    func_8019751C_view *view;
    func_8019751C_vertex *verts[4];
    func_801985B4_record *record;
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

    func_801989FC(((func_8019751C_view *)D_801BBE00)->unk84);
    view = (func_8019751C_view *)D_801BBE00;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_8019751C_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 4; i++) {
            verts[i] = GET_OFFSET(func_8019751C_vertex, view->unk7C, record->unkC[i]);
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
        if ((flags >> 16) & FUNC_8019751C_CLIP_MASK) {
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
INCLUDE_ASM("asm/ovl/effect_202/nonmatchings/effect_202", func_801985B4);
#endif

#ifdef NON_MATCHING
void func_80198798(void) {
    func_8019751C_view *view;
    func_8019751C_vertex *verts[4];
    func_80198798_record *record;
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

    func_801989FC(((func_8019751C_view *)D_801BBE00)->unk84);
    view = (func_8019751C_view *)D_801BBE00;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_8019751C_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 4; i++) {
            verts[i] = GET_OFFSET(func_8019751C_vertex, view->unk7C, record->unk18[i]);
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
        if ((flags >> 16) & FUNC_8019751C_CLIP_MASK) {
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
INCLUDE_ASM("asm/ovl/effect_202/nonmatchings/effect_202", func_80198798);
#endif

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
}

void func_801989F4(void) {
}

void func_801989FC(u32 arg0) {
    func_80199628_view *view = (func_80199628_view *)D_801BBE00;
    func_80199628_view *vectorView; // reusing view for the last block swaps two registers and breaks the match

    view->unkC0[1].wordArray[0] = ONE;
    view->unkC0[1].wordArray[1] = ONE << 16;
    view->unkC0[1].wordArray[2] = 0;
    view->unkC0[1].wordArray[3] = ONE;
    view->unkC0[1].wordArray[4] = 0;
    SetLightMatrix(&view->unkC0[1].mtx);
    view = (func_80199628_view *)D_801BBE00;
    view->unkC0[1].wordArray[0] = (arg0 & 0xFF) << 5;
    view->unkC0[1].wordArray[1] = (arg0 & 0xFF00) << 13;
    view->unkC0[1].wordArray[3] = ((arg0 >> 16) & 0xFF) << 5;
    SetColorMatrix(&view->unkC0[1].mtx);
    SetBackColor(0, 0, 0);
    vectorView = (func_80199628_view *)D_801BBE00;
    vectorView->unkC0[1].wordArray[0] = (ONE << 16) | ONE;
    vectorView->unkC0[1].wordArray[1] = ONE;
    gte_ldv0(&vectorView->unkC0[1]);
}

void func_80198ABC(void) {
}

void func_80198AC4(void) {
}

void func_80198ACC(void) {
}

void func_80198AD4(void) {
}

#ifdef NON_MATCHING
void func_80198ADC(void) {
    func_80198ADC_block *block;
    func_80198ADC_entry *entry;
    func_800BB368_out *point;
    TILE_1 *tile;
    u32 *ot;
    s16 *args;
    s32 count;
    s32 value;
    s32 color;
    s32 red;
    s32 green;
    s32 blue;
    s32 x;
    s32 y;
    s32 z;
    s32 spread;

    if (D_801BBE1C->unkB8[1].blockPtr == NULL) {
        args = D_801BBE1C->unkB8[0].ptr;
        count = args[0];
        block = func_80191604(count * sizeof(func_80198ADC_entry) | sizeof(func_80198ADC_block));
        D_801BBE1C->unkB8[1].blockPtr = block;
        block->unk2 = count;
        color = D_801BBE1C->unkCC;
        red = color & 0xFF;
        green = (color & 0xFF00) >> 8;
        blue = ((u32)color >> 16) & 0xFF;
        entry = block->unk4;
        x = args[1];
        y = args[2];
        z = args[3];
        spread = args[4];
        D_801BBE00->unkF0.vec.vx = args[5];
        for (; count > 0; count--) {
            entry->unk0.pad = 0;
            entry->unkC.half = 0;
            entry->unk0.vx = func_80191674(x);
            entry->unk0.vy = func_80191674(y);
            entry->unk0.vz = func_80191674(z);
            value = func_80191674(spread) + red;
            value |= (func_80191674(spread) + green) << 8;
            value |= (func_80191674(spread) + blue) << 16;
            entry->unk8 = value | FUNC_80198ADC_CODE_68000000;
            if (func_801916CC(256) < D_801BBE00->unkF0.vec.vx) {
                entry->unk0.pad |= FUNC_80198ADC_FLAG_1;
                value = func_80191674(64);
                if (value > 0) {
                    entry->unkC.bytes[0] = value;
                } else {
                    entry->unkC.bytes[1] = ~value;
                }
            }
            entry++;
        }
    }
    block = D_801BBE1C->unkB8[1].blockPtr;
    entry = block->unk4;
    D_801BBE00->unk60.svPtr = &entry->unk0;
    block->unk0++;
    value = (u16)D_801BBE1C->unkB8[2].half[0];
    if (value == 0) {
        D_801BBE00->unk64.word = 0;
    } else {
        D_801BBE00->unk64.word = (s32)GET_OFFSET(u32, D_801BBE04->unk4C, (value & FUNC_80198ADC_MASK_3FFC));
    }
    func_80192BF8();
    point = D_801BBE08->unk74.structPtr;
    for (count = block->unk2; count > 0; count--) {
        gte_ldv0(&entry->unk0);
        gte_rtps();
        gte_stsxy(&point->unk0);
        gte_stszotz(&point->unk4);
        entry++;
        point++;
    }
    count = block->unk2;
    entry = (func_80198ADC_entry *)D_801BBE00->unk60.svPtr;
    tile = (TILE_1 *)D_801BBE08->unk7C;
    point = D_801BBE08->unk74.structPtr;
    for (; count > 0; count--) {
        if (entry->unk0.pad & FUNC_80198ADC_FLAG_1) {
            if (entry->unkC.bytes[0] == 0) {
                value = --entry->unkC.bytes[1];
                if (value <= 0) {
                    entry->unkC.bytes[0] = func_801916CC(64);
                    entry->unkC.bytes[1] = 0;
                }
                goto next;
            }
            value = --entry->unkC.bytes[0];
            if (value <= 0) {
                entry->unkC.bytes[1] = func_801916CC(64);
                entry->unkC.bytes[0] = 0;
            }
        }
        setlen(tile, 2);
        *(s32 *)&tile->r0 = entry->unk8;
        *(s32 *)&tile->x0 = point->unk0;
        ot = (u32 *)D_801BBE00->unk64.word;
        if (ot == NULL) {
            ot = &D_801BBE04->unk4C[(s16)point->unk4 >> 2];
        }
        AddPrim(ot, tile);
        tile++;
    next:
        entry++;
        point++;
    }
    D_801BBE08->unk7C = (s32)tile;
}
#else
INCLUDE_ASM("asm/ovl/effect_202/nonmatchings/effect_202", func_80198ADC);
#endif

#ifdef NON_MATCHING
void func_80198E78(void) {
    func_80198E78_data data;
    D_801BBE1C_Struct *source;
    D_801BBE08_Struct_Unk74_Vertex *next;
    POLY_GT4 *poly;
    s32 i;
    s32 j;
    s32 value;
    s32 u;
    s32 v;
    s32 code;

    data.ptr = D_801BBE1C->unkB8[0].ptr;
    D_801BBE00->unk60.word = data.ptr[2];
    D_801BBE00->unk64.word = data.ptr[3];
    value = data.ptr[1];
    func_80191D70(value);
    D_801BBE00->unk68.word = D_801BBE00->unkF0.fields.unkC.word;
    D_801BBE00->unk6C = func_80191DE8(value);
    value = ~((D_801BBE00->unk60.word / 2) << 4) + 1;
    D_801BBE00->unk70 = value - ((D_801BBE1C->unk94.vz >> 4) & 0xF0);
    value = ~((D_801BBE00->unk64.word / 2) << 4) + 1;
    D_801BBE00->unk74 = value - ((D_801BBE1C->unk94.vx >> 4) & 0xF0);
    D_801BBE00->unk78 = (D_801BBE00->unk60.word + 1) * sizeof(D_801BBE08_Struct_Unk74_Vertex);
    source = func_801911DC(data.ptr[0]);
    if (D_801BBE1C->unkDE & D_801BBE1C_STRUCT_UNKDE_FLAG_20) {
        D_801BBE00->unk7C = D_801BBE1C->unkB8[2].word;
    } else {
        D_801BBE00->unk7C = -1;
    }
    value = D_801BBE1C->unk8C.vy;
    D_801BBE1C->unk8C.vy = ONE;
    func_80192F44();
    D_801BBE1C->unk8C.vy = value;
    func_801989FC(D_801BBE1C->unkCC);
    SetFogNearFar(data.ptr[4], data.ptr[5], 512);
    code = source->unkCC;
    value = code & 0xFF;
    SetFarColor(value, (u32)(code & 0xFF00) >> 8, (code >> 16) & 0xFF);
    data.vertex = D_801BBE08->unk74.vertexPtr;
    v = D_801BBE1C->unk94.vx & 0xFF;
    value = (D_801BBE00->unk64.word / 2) << 8;
    i = D_801BBE00->unk64.word;
    v -= value;
    D_801BBE00->unkC0.sv.vx = v;
    D_801BBE00->unkC0.sv.vy = 0;
    u = D_801BBE1C->unk94.vz & 0xFF;
    value = (D_801BBE00->unk60.word / 2) << 8;
    u -= value;
    D_801BBE00->unkC8.vx = D_801BBE1C->unk94.vy << 4;
    D_801BBE00->unkC8.vy = 0;
    D_801BBE00->unkC8.vz = 0;
    D_801BBE00->unkD0.color.unk10.word = FUNC_80198E78_VALUE_3C808080;
    code = (D_801BBE1C->unkCC & D_801BBE1C_STRUCT_UNKCC_FLAG_2000000) | FUNC_80198E78_VALUE_3C000000;
    for (; i >= 0; i--) {
        D_801BBE00->unkC0.sv.vz = u;
        for (j = D_801BBE00->unk60.word; j >= 0; j--) {
            data.vertex->unk4 = RotColorDpq(&D_801BBE00->unkC0.sv, &D_801BBE00->unkC8,
                                            &D_801BBE00->unkD0.color.unk10.color, &data.vertex->unk0,
                                            &data.vertex->unk8.color, &D_801BBE00->unkF0.fields.unkC.word);
            data.vertex->unk8.word |= code;
            data.vertex++;
            D_801BBE00->unkC0.sv.vz += 256;
        }
        D_801BBE00->unkC0.sv.vx += 256;
    }
    poly = (POLY_GT4 *)D_801BBE08->unk7C;
    data.vertex = D_801BBE08->unk74.vertexPtr;
    v = D_801BBE00->unk74;
    next = (D_801BBE08_Struct_Unk74_Vertex *)((u8 *)data.vertex + D_801BBE00->unk78);
    for (i = D_801BBE00->unk64.word; i > 0; i--) {
        u = D_801BBE00->unk70;
        for (j = D_801BBE00->unk60.word; j > 0; j--) {
            setlen(poly, 12);
            *(s32 *)&poly->r0 = data.vertex[0].unk8.word;
            *(s32 *)&poly->r1 = data.vertex[1].unk8.word;
            *(s32 *)&poly->r2 = next[0].unk8.word;
            *(s32 *)&poly->r3 = next[1].unk8.word;
            poly->tpage = D_801BBE00->unk68.word;
            poly->clut = D_801BBE00->unk6C;
            value = u + 16;
            poly->u0 = poly->u2 = u;
            u = value;
            if (!(value & 0xF0)) {
                value = 255;
            }
            poly->u1 = poly->u3 = value;
            value = v + 16;
            poly->v0 = poly->v1 = v;
            if (!(value & 0xF0)) {
                value = 255;
            }
            poly->v2 = poly->v3 = value;
            *(s32 *)&poly->x0 = data.vertex[0].unk0;
            *(s32 *)&poly->x1 = data.vertex[1].unk0;
            *(s32 *)&poly->x2 = next[0].unk0;
            *(s32 *)&poly->x3 = next[1].unk0;
            value = D_801BBE00->unk7C;
            if (D_801BBE00->unk7C < 0) {
                value = data.vertex[0].unk4 + data.vertex[1].unk4 + next[0].unk4 + next[1].unk4;
                value /= 4;
            }
            value = (value >> 2) * sizeof(u32);
            AddPrim(GET_OFFSET(u32, D_801BBE04->unk4C, value), poly);
            data.vertex++;
            next++;
            poly++;
        }
        v += 16;
        data.vertex++;
        next++;
    }
    D_801BBE08->unk7C = (s32)poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_202/nonmatchings/effect_202", func_80198E78);
#endif

void func_80199374(void) {
}

void func_8019937C(void) {
}

void func_80199384(void) {
}

void func_8019938C(void) {
}

void func_80199394(void) {
}

void func_8019939C(void) {
}

void func_801993A4(void) {
}

void func_801993AC(void) {
}

void func_801993B4(void) {
}

void func_801993BC(void) {
    D_801BC96C_Struct *matrices = D_801BC96C; // indexing the array directly swaps two registers and breaks the match

    SetRotMatrix(&matrices[D_801BBE1C->unkDE & D_801BBE1C_STRUCT_UNKDE_MASK_3].mtx);
}

void func_801993F8(void) {
    D_801BC96C_Struct *src = D_801BC96C;
    D_801BC96C_Struct *dst;
    s32 i;

    // The match needs the index added in its own statement; &matrices[...] as in func_801993BC reorders the loads.
    src += D_801BBE1C->unkDE & D_801BBE1C_STRUCT_UNKDE_MASK_3;
    dst = &D_801BBE00->unkD0;
    /**
     * Copies the rotation a word at a time, without the translation. The match needs i to count bytes:
     * indexing an s32 array, in a union or through s32 pointers, makes gcc walk two pointers instead.
     */
    for (i = 0; i < FUNC_801993F8_SIZE; i += sizeof(s32)) {
        *(s32 *)&dst->bytes[i] = *(s32 *)&src->bytes[i];
    }
    D_801BBE00->unkF0.vec.vx = D_801BBE00->unkF0.vec.vy = D_801BBE00->unkF0.vec.vz = D_801BBE1C->unkB8[0].word << 4;
    ScaleMatrix(&dst->mtx, &D_801BBE00->unkF0.vec);
    SetRotMatrix(&dst->mtx);
}

void func_801994A0(void) {
}

void func_801994A8(void) {
}

void func_801994B0(void) {
}

void func_801994B8(void) {
    func_80199628_view *view = (func_80199628_view *)D_801BBE00;
    D_801BBFAC_Struct *entry = func_801913B4(D_801BBE1C->unk9C);
    D_801BBE00_Struct_Unk20 *unkC0 = &view->unkC0[0];
    // Using view here breaks the match: D_801BBE00 has to be read again after the call.
    MATRIX *matrix = &((func_80199628_view *)D_801BBE00)->unkC0[1].mtx;

    unkC0->parts.unk10.vx = D_801BBE1C->unk8C.vx << 4;
    unkC0->parts.unk10.vy = D_801BBE1C->unk8C.vy << 4;
    unkC0->parts.unk10.vz = ONE;
    unkC0->parts.unk0.vx = 0x400;
    unkC0->parts.unk0.vy = 0;
    unkC0->parts.unk0.vz = D_801BBE1C->unk8C.vz;
    RotMatrix(&unkC0->parts.unk0, matrix);
    MulMatrix2(&entry->mtx, matrix);
    ScaleMatrix(matrix, &unkC0->parts.unk10);
    SetRotMatrix(matrix);
}

void func_80199574(void) {
    D_801BBE00_Struct *unk5C = D_801BBE00;
    D_801BBFAC_Struct *entry = func_801913B4(D_801BBE1C->unk9C);
    D_801BBE00_Struct_Unk20 *unk20 = &unk5C->unk20;
    MATRIX *matrix;

    unk20->parts.unk10.vx = D_801BBE1C->unk8C.vx << 4;
    unk20->parts.unk10.vy = D_801BBE1C->unk8C.vx << 4;
    unk20->parts.unk10.vz = ONE;
    unk20->parts.unk0.vx = 0;
    unk20->parts.unk0.vy = D_801BBE1C->unk8C.vy;
    unk20->parts.unk0.vz = D_801BBE1C->unk8C.vz;
    matrix = func_80191440(&unk20->parts.unk0, 1);
    MulMatrix2(&entry->mtx, matrix);
    ScaleMatrix(matrix, &unk20->parts.unk10);
    SetRotMatrix(matrix);
}

void func_80199628(void) {
    func_80199628_view *view = (func_80199628_view *)D_801BBE00;
    D_801BBE00_Struct_Unk20 *unkC0 = &view->unkC0[0];
    MATRIX *matrix;
    // Holds the matrix pointer too: the match needs one variable for the scale values and the pointer.
    s32 value;

    value = D_801BBE1C->unk8C.vx << 4;
    unkC0->parts.unk10.vx = value;
    value = D_801BBE1C->unk8C.vy << 4;
    unkC0->parts.unk10.vy = value;
    unkC0->parts.unk10.vz = ONE;
    unkC0->parts.unk0.vx = 0;
    unkC0->parts.unk0.vy = 0;
    unkC0->parts.unk0.vz = D_801BBE1C->unk8C.vz;
    matrix = &view->unkC0[1].mtx;
    value = (s32)&D_801BC96C[D_801BBE1C->unkDE & D_801BBE1C_STRUCT_UNKDE_MASK_3];
    RotMatrix(&unkC0->parts.unk0, matrix);
    MulMatrix2((MATRIX *)value, matrix);
    ScaleMatrix(matrix, &unkC0->parts.unk10);
    SetRotMatrix(matrix);
}

void func_801996E0(void) {
    D_801BBE1C_Struct_UnkD0 *entry;
    D_801BBFAC_Struct *matrix;
    s32 value; // The match needs one variable for all of its values, the D_801A2D70 index too.

    if (D_801BBE04->unk45 == 0) {
        value = D_801BBE1C->unkCA;
        if (value >= 0) {
            D_801BBE1C->unkDC -= value;
            if (D_801BBE1C->unkDC <= 0) {
                entry = D_801BBE1C->unkD0;
                value = entry->unk0;
                D_801BBE1C->unkD8 = GET_OFFSET(s32, D_801BBE1C->unkE4, value);
                D_801BBE1C->unkDC += entry->unk4;
                value = entry->unk6;
                if (value != 0) {
                    if (value == 1) {
                        D_801BBE1C->unk1C = 0;
                        func_801910EC(D_801BBE04->unk42);
                        D_801BBE00->unk0--;
                        return;
                    }
                    if (value == 2) {
                        entry = D_801BBE1C->unkD4 - 1;
                    }
                }
                D_801BBE1C->unkD0 = entry + 1;
            }
        }
    }
    matrix = func_801913B4(D_801BBE1C->unk9C);
    SetRotMatrix(&matrix->mtx);
    SetTransMatrix(&matrix->mtx);
    gte_ldv0(&D_801BBE1C->unk94);
    gte_rt();
    gte_mvlvtr();
    value = D_801BBE1C->unk1E;
    D_801A2D70[value]();
    D_801BBE00->unk90.words.unk0 = D_801BBE1C->unkD8;
    D_801BBE00->unk90.words.unk4 = D_801BBE1C->unk8C.pad;
    D_801BBE00->unk90.words.unk8 = D_801BBE1C->unkCC;
    D_801BBE00->unk90.words.unkC = D_801BBE1C->unk94.pad;
    func_801998BC();
}

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
} func_801998BC_corners;

void func_801998BC(void) {
    func_801998BC_corners *corners = (func_801998BC_corners *)((func_801998BC_view *)D_801BBE00)->unkE0.corners;
    POLY_FT4 *poly = (POLY_FT4 *)D_801BBE08->unk7C;
    func_801998BC_record *record;
    s32 count;
    s32 size;
    s32 sum;
    s32 wide;
    s32 high;
    s32 width;
    s32 height;
    s32 scaled;
    s32 value;
    s32 colour;

    record = (func_801998BC_record *)D_801BBE00->unk90.words.unk0;
    count = *(s32 *)record;
    record = (func_801998BC_record *)((s32 *)record + 1);
    corners->unk10.vz = corners->unk18.vz = corners->unk0.vz = corners->unk8.vz = 0;
    // The original's loop ends on 0, so a count below 0 wouldn't stop it either.
    for (; count != 0; count--) {
        value = record->unk10;
        if (value == 128) {
            colour = D_801BBE00->unk90.words.unk8 | 0x2C000000;
        } else if (D_801BBE1C->unkDE & 0x8) {
            colour = D_801BBE00->unk90.words.unk8 | 0x2C000000;
        } else {
            wide = value << 8;
            wide |= value;
            wide <<= 8;
            wide |= value;
            size = D_801BBE1C->unkCC;
            value = size & D_801BBE1C_STRUCT_UNKCC_FLAG_2000000;
            colour = value | wide | 0x2C000000;
        }
        *(s32 *)&poly->r0 = colour;
        poly->clut = record->unkE;
        width = record->unkC;
        value = record->unkA;
        height = width & 0xFF00;
        width &= 0xFF;
        *(u16 *)&poly->u0 = value;
        *(u16 *)&poly->u1 = value + width;
        *(u16 *)&poly->u2 = value + height;
        *(u16 *)&poly->u3 = value + width + height;
        wide = width * 16;
        scaled = record->unk4 * wide;
        value = record->unk0 + (s32)((u32)wide / 2);
        size = scaled / ONE;
        value -= size / 2;
        corners->unk8.vx = corners->unk18.vx = value + size;
        corners->unk0.vx = corners->unk10.vx = value;
        height = (height >> 8) * 16;
        high = record->unk6 * height;
        value = record->unk2 + height / 2;
        size = high / ONE;
        value -= size / 2;
        corners->unk10.vy = corners->unk18.vy = value + size;
        corners->unk0.vy = corners->unk8.vy = value;
        corners->unk0.vz = corners->unk8.vz = corners->unk10.vz = corners->unk18.vz = 0;
        gte_ldv3(&corners->unk0, &corners->unk8, &corners->unk10);
        gte_rtpt();
        gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
        gte_avsz3();
        gte_stotz(&((func_801998BC_view *)D_801BBE00)->unkE0.depths[0]);
        gte_ldv0(&corners->unk18);
        gte_rtps();
        gte_stsxy(&poly->x3);
        gte_stszotz(&((func_801998BC_view *)D_801BBE00)->unkE0.depths[1]);
        sum = ((func_801998BC_view *)D_801BBE00)->unkE0.depths[0] + ((func_801998BC_view *)D_801BBE00)->unkE0.depths[1];
        value = sum / 2 >> 2;
        link_func_801A3F88(&D_801BBE04->unk4C[value], poly);
        if (D_801BBE1C->unkDE & 0x4) {
            value = poly->tpage = D_801BBE00->unk90.sv.vz;
        } else {
            value = poly->tpage = record->unk12;
        }
        value &= 0x60;
        if (value == getTPage(0, 1, 0, 0)) {
            setPrimLen(poly, 9);
            poly++;
        } else {
            // A draw mode command follows in the same packet.
            tail_func_801A5744(poly);
            poly = (POLY_FT4 *)((u32 *)(poly + 1) + 1);
        }
        record++;
    }
    D_801BBE08->unk7C = (s32)poly;
}

#ifdef NON_MATCHING
void func_80199C20(void) {
    POLY_FT4 *poly = (POLY_FT4 *)D_801BBE08->unk7C;
    D_801BBE1C_Struct *entry = D_801BBE1C;
    s16 *args = entry->unkB8[0].ptr;
    s32 depth;
    s32 width;
    s32 height;
    s32 u;
    s32 v;

    setlen(poly, 9);
    *(s32 *)&poly->r0 = entry->unkCC | FUNC_80199C20_CODE_FT4;
    poly->tpage = entry->unk8C.pad;
    poly->clut = entry->unk94.pad;
    func_80192BF8();
    depth = RotTransPers(&D_801BBF2C.sv[0], (s32 *)&D_801BBE00->unkD0, &D_801BBE00->unkF0.pointers.unkC,
                         &D_801BBE00->unkF0.pointers.unkC) >> 4;
    width = args[2] / 2;
    height = args[3] / 2;
    poly->x0 = poly->x2 = D_801BBE00->unkD0.sv.vx - width;
    poly->x1 = poly->x3 = D_801BBE00->unkD0.sv.vx + width;
    poly->y0 = poly->y1 = D_801BBE00->unkD0.sv.vy - height;
    poly->y2 = poly->y3 = D_801BBE00->unkD0.sv.vy + height;
    u = args[0];
    v = args[1];
    poly->u0 = poly->u2 = u;
    poly->v0 = poly->v1 = v;
    poly->u1 = poly->u3 = u + width * 2;
    poly->v2 = poly->v3 = v + height * 2;
    AddPrim(D_801BBE04->unk4C + depth, poly);
    D_801BBE08->unk7C = (s32)(poly + 1);
}
#else
INCLUDE_ASM("asm/ovl/effect_202/nonmatchings/effect_202", func_80199C20);
#endif

void func_80199D98(void) {
}

void func_80199DA0(void) {
    s32 count = D_801BBE20[1];
    D_801BBE1C_Struct_UnkB8_Struct *block;
    D_801BBE00_Struct_Unk44 *record;

    block = func_80191604(count * sizeof(D_801BBE00_Struct_Unk44) + sizeof(D_801BBE1C_Struct_UnkB8_Struct));
    D_801BBE1C->unkB8[0].structPtr = block;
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
    D_801BBE20 += 2;
}

void func_80199E4C(void) {
    D_801BBE1C_Struct *source;
    D_801BBE1C_Struct_UnkB8_Struct *block;
    D_801BBE00_Struct_Unk44 *record;
    D_801BBE00_Struct_Unk44_Words *words;
    s32 index; // The match needs this reused as the byte counter of the loop that clears words.
    s32 value; // The match needs one variable for both of the script's halfwords.
    s32 color;

    if (D_801BBE04->unk4A & D_801BBE04_STRUCT_UNK4A_FLAG_1000) {
        value = D_801BBE20[1];
        source = func_801911DC(value);
        if (source == D_801BBE08->unk90) {
            goto end; // Repeating the last statement here and returning breaks the match.
        }
        D_801BBE20++;
    } else {
        source = D_801BBE1C;
    }
    block = source->unkB8[0].structPtr;
    index = block->unk2;
    block->unk2 = index + 1;
    index %= block->unk0;
    block->unk8 = source->unk18.bytes[0];
    // The match needs the byte offset added first; indexing unk10 adds the header size to the index instead.
    record = GET_OFFSET(D_801BBE1C_Struct_UnkB8_Struct, block, index * sizeof(D_801BBE00_Struct_Unk44))->unk10;
    record->unk0 = 1;
    record->unk2 = 0;
    value = D_801BBE20[1];
    record->unk4 = GET_OFFSET(s16, D_801BBE20, value);
    D_801BBE00->unk20.words.unk18 = 0;
    D_801BBE00->unk20.words.unk1C = 0;
    // The match needs index to count bytes; indexing the words makes gcc count down by one instead of four.
    words = &record->unk10.wordArrays.unk10;
    for (index = 0; index < (s32)sizeof(*words); index += sizeof(s32)) {
        *(s32 *)&words->bytes[index] = 0;
    }
    record->unk10.words.unk4.words[0] = D_801BBE1C->unk94.vx << 8;
    record->unk10.words.unk4.words[1] = D_801BBE1C->unk94.vy << 8;
    record->unk10.words.unk4.words[2] = D_801BBE1C->unk94.vz << 8;
    record->unk40 = source->unk8C.pad;
    record->unk48 = source->unk94.pad;
    // The match needs unkCC read in its own statement, before the two stores.
    color = source->unkCC;
    record->unk3C.word = 0;
    record->unk37 = 1;
    record->unk38.word =
        color & (D_801BBE1C_STRUCT_UNKCC_FLAG_2000000 | D_801BBE1C_STRUCT_UNKCC_MASK_FFFFFF);
end:
    D_801BBE20 += 2;
}

void func_8019A004(void) {
    D_801BBE1C_Struct_UnkB8_Struct *block;
    D_801BBE00_Struct_Unk44 *record;
    D_801BBE1C_Struct_UnkD0 *entry;
    D_801BC96C_Struct *matrices;
    // Holds two of the record's pointers and the matrix pointer too: the match needs one variable for all of them.
    s32 value;

    D_801BBE04->unk3E = 0;
    D_801BBE00->unk20.words.unk18 = 0;
    D_801BBE00->unk20.words.unk1C = 0;
    D_801BBE00->unk20.words.unk4 = D_801BBE1C->unkC8;
    D_801BBE00->unk20.words.unk8 = D_801BBE1C->unkCA;
    D_801BBE00->unk20.words.unk10 = func_801913B4(D_801BBE1C->unk9C);
    block = D_801BBE1C->unkB8[0].structPtr;
    record = block->unk10;
    D_801BBE00->unk44.ptr = record;
    D_801BBE00->unk20.words.unk0 = block->unk0;
    D_801BBE00->unk20.words.unk14 = block->unk8;
    for (; D_801BBE00->unk20.words.unk0 > 0; record++, D_801BBE00->unk44.ptr = record, D_801BBE00->unk20.words.unk0--) {
        D_801BBE00->unk40 = 0;
        value = (s32)record->unk4;
        if (value != 0) {
            D_801BBE20 = (s16 *)value;
            if (D_801BBE04->unk45 != 0) {
                value = (s32)record->unk30;
                if (value == 0) {
                    continue;
                }
                D_801A2D9C[record->unk37]();
            } else {
                value = record->unk2;
                if (value > 0) {
                    value -= D_801BBE00->unk20.words.unk4;
                    record->unk2 = value;
                } else {
                // The match needs the goto; with a do-while gcc loads the address of D_801A2DB0 before the loop.
                loop:
                    value = *D_801BBE20;
                    D_801BBE04->unk4A = value;
                    // The match needs the mask in its own statement.
                    value &= D_801BBE04_STRUCT_UNK4A_MASK_FF;
                    D_801A2DB0[value]();
                    if (D_801BBE04->unk3E == 0) {
                        goto loop;
                    }
                    value = D_801BBE04->unk3E - D_801BBE00->unk20.words.unk4;
                    record->unk2 += value;
                    D_801BBE04->unk3E = 0;
                    record->unk4 = D_801BBE20;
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
                D_801A2D9C[record->unk37]();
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
                        value -= D_801BBE00->unk20.words.unk8;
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
                value = (s32)&D_801BBE00->unk20.words.unk10->mtx;
                SetRotMatrix((MATRIX *)value);
                SetTransMatrix((MATRIX *)value);
                gte_ldv0(&D_801BBE00->unkA0.sv);
                gte_rt();
                gte_mvlvtr();
                value = record->unk10.unk0.words[0] >> 4;
                D_801BBE00->unkA0.words[1] = D_801BBE00->unkA0.words[3] = D_801BBE00->unkA0.words[4] = 0;
                D_801BBE00->unkA0.words[0] = D_801BBE00->unkA0.words[2] = value;
                SetRotMatrix(&D_801BBE00->unkA0.mtx);
                if (D_801BBE00->unk40 != 0) {
                    // The match needs this local; without it gcc adds the element's offset to the symbol.
                    matrices = D_801BC96C;
                    SetMulRotMatrix(&matrices[1].mtx);
                }
                D_801BBE00->unk90.words.unk0 = record->unk30;
                D_801BBE00->unk90.words.unk4 = record->unk40;
                D_801BBE00->unk90.words.unk8 = record->unk38.word;
                D_801BBE00->unk90.words.unkC = record->unk48;
                func_801998BC();
            }
        }
    }
}

void func_8019A4B0(void) {
    D_801BBE00_Struct_Unk44 *unk44;

    unk44 = D_801BBE00->unk44.ptr;
    D_801BBE00->unkA0.sv.vx = (unk44->unk10.words.unk4.words[0] >> 8) - D_801BBE00->unk20.words.unk18;
    D_801BBE00->unkA0.sv.vy = unk44->unk10.words.unk4.words[1] >> 8;
    D_801BBE00->unkA0.sv.vz = (unk44->unk10.words.unk4.words[2] >> 8) - D_801BBE00->unk20.words.unk1C;
}

void func_8019A500(void) {
    D_801BBE00_Struct_Unk44 *unk44 = D_801BBE00->unk44.ptr;
    s32 angle = (unk44->unk10.words.unk4.words[2] >> 4) & 0xFFF;
    s32 radius = unk44->unk10.words.unk4.words[0] >> 4;
    s32 z = (rcos(angle) * radius) >> 16;
    s32 x = (rsin(angle) * radius) >> 16;

    D_801BBE00->unkA0.sv.vx = unk44->unk42[0] + x - D_801BBE00->unk20.words.unk18;
    D_801BBE00->unkA0.sv.vy = unk44->unk42[1] + (unk44->unk10.words.unk4.words[1] >> 8);
    D_801BBE00->unkA0.sv.vz = unk44->unk42[2] + z - D_801BBE00->unk20.words.unk1C;
}

void func_8019A5C4(void) {
    D_801BBE00_Struct_Unk44 *unk44 = D_801BBE00->unk44.ptr;
    D_801BBE1C_Struct *entry = func_801911DC(D_801BBE1C->unkB0.parts.unk6);
    s32 angle = (unk44->unk10.words.unk4.words[1] >> 4) & 0xFFF;
    // Holds the z offset first and the radius later: the match needs one variable for both.
    s32 value = (rsin(angle) * entry->unk94.vz) >> 12;
    s32 x;
    s32 y;

    D_801BBE00->unkA0.sv.vz = unk44->unk42[2] + value;
    value = rcos(angle) * entry->unk94.vz;
    angle = (unk44->unk10.words.unk4.words[2] >> 4) & 0xFFF;
    x = (value * entry->unk94.vx / entry->unk94.vz) >> 4;
    x = (rcos(angle) * x) >> 20;
    D_801BBE00->unkA0.sv.vx = unk44->unk42[0] + x - D_801BBE00->unk20.words.unk18;
    y = (value * entry->unk94.vy / entry->unk94.vz) >> 4;
    y = (rsin(angle) * y) >> 20;
    D_801BBE00->unkA0.sv.vy = unk44->unk42[1] + y - D_801BBE00->unk20.words.unk1C;
}

void func_8019A778(void) {
    D_801BBE00_Struct_Unk44 *unk44;

    unk44 = D_801BBE00->unk44.ptr;
    unk44->unk0 = 0;
    D_801BBE20 = NULL;
    D_801BBE04->unk3E = D_801BBE00->unk20.half[2];
    unk44->unk30 = NULL;
    unk44->unk8 = NULL;
}

void func_8019A7B0(void) {
    D_801BBE04->unk3E = (D_801BBE04->unk4A >> 8) << 7;
    D_801BBE20++;
}

void func_8019A7DC(void) {

    D_801BBE20 = (s16 *)((u8 *)D_801BBE20 + D_801BBE20[1]);
}

void func_8019A7FC(void) {
    s32 value = D_801BBE04->unk4A >> 8;
    D_801BBE00_Struct_Unk44 *unk44 = D_801BBE00->unk44.ptr;

    unk44->unk2 += func_80191674(value) << 7;
    D_801BBE20++;
}

void func_8019A860(void) {
    s16 flags = D_801BBE04->unk4A;
    D_801BBE00_Struct_Unk44 *unk44 = D_801BBE00->unk44.ptr;
    // Holds the flag bits first and each source value later: the match needs one variable for both.
    s32 value = flags & (D_801BBE04_STRUCT_UNK4A_FLAG_100 | D_801BBE04_STRUCT_UNK4A_FLAG_200);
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
        if (value == D_801BBE04_STRUCT_UNK4A_FLAG_100) {
            dst = unk44->unk10.halfArrays.unk10.bytes;
        } else {
            dst = unk44->unk10.halfArrays.unk18.bytes;
        }
        size = sizeof(s16);
        shift = 0;
    }
    // The match needs the limit in a local.
    limit = size * FUNC_8019A860_COUNT;
    src = &D_801BBE20[1];
    for (i = 0; i < limit; i += size) {
        if (flags < 0) {
            value = *src;
            if (value != D_801BBE20_VALUE_7654) {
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
    D_801BBE20 = src;
}

void func_8019A924(void) {
    s16 flags = D_801BBE04->unk4A;
    D_801BBE00_Struct_Unk44 *unk44 = D_801BBE00->unk44.ptr;
    s32 bits = flags & (D_801BBE04_STRUCT_UNK4A_FLAG_100 | D_801BBE04_STRUCT_UNK4A_FLAG_200);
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
        if (bits == D_801BBE04_STRUCT_UNK4A_FLAG_100) {
            dst = unk44->unk10.halfArrays.unk10.bytes;
        } else {
            dst = unk44->unk10.halfArrays.unk18.bytes;
        }
        size = sizeof(s16);
        shift = 0;
    }
    // The match needs the limit in a local.
    limit = size * FUNC_8019A924_COUNT;
    src = &D_801BBE20[1];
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
    D_801BBE20 = src;
}

void func_8019AA5C(void) {
    s32 i;
    s16 *src = &D_801BBE20[1];
    u8 *dst = D_801BBE00->unk44.ptr->unk10.unk0.bytes;
    s16 flags = D_801BBE04->unk4A;
    s32 value;

    for (i = 0; i < 16; i += sizeof(s32)) {
        if (flags < 0) {
            value = *src;
            if (value != D_801BBE20_VALUE_7654) {
                *(s32 *)&dst[i] += value << 8;
            }
            src++;
        }
        flags <<= 1;
    }
    D_801BBE20 = src;
}

void func_8019AAD8(void) {
    D_801BBE00_Struct_Unk44 *unk44 = D_801BBE00->unk44.ptr;

    unk44->unk42[0] = 0;
    unk44->unk42[1] = 0;
    unk44->unk42[2] = 0;
    D_801A2D9C[unk44->unk37]();
    unk44->unk42[0] = D_801BBE00->unkA0.sv.vx + D_801BBE00->unk20.words.unk18;
    unk44->unk42[1] = D_801BBE00->unkA0.sv.vy;
    unk44->unk42[2] = D_801BBE00->unkA0.sv.vz + D_801BBE00->unk20.words.unk1C;
    D_801BBE20++;
}

void func_8019AB80(void) {
    D_801BBE00->unk44.ptr->unk37 = 2;
    D_801BBE20++;
}

void func_8019ABB0(void) {
    D_801BBE00->unk44.ptr->unk37 = 3;
    D_801BBE1C->unkB0.parts.unk6 = D_801BBE20[1];
    D_801BBE20 += 2;
}

void func_8019ABE8(void) {
    s32 value = D_801BBE04->unk4A;
    D_801BBE00_Struct_Unk44 *unk44 = D_801BBE00->unk44.ptr;
    D_801BBE1C_Struct_UnkD0 *record;
    s32 *table;
    // The match needs this local; without it gcc drops the mask.
    s32 low = (value & 0xFF) - 7;

    unk44->unk4A = low;
    // The match needs the pointer to pass through the local that holds the parameter and the offset.
    value = (s32)func_801919C4(value >> 8);
    record = (D_801BBE1C_Struct_UnkD0 *)value;
    // The match needs the table read before the stores.
    table = D_801BBE00->unkF0.fields.unkC.wordPtr;
    unk44->unk8 = record;
    unk44->unkC = record;
    unk44->unk4C = table;
    value = record->unk0;
    unk44->unk30 = GET_OFFSET(s32, D_801BBE00->unkF0.fields.unkC.wordPtr, value);
    unk44->unk34 = D_801BBE1C->unkCA;
    D_801BBE20++;
}

void func_8019AC88(void) {
    D_801BBE00_Struct_Unk44 *unk44 = D_801BBE00->unk44.ptr;
    s32 value;

    unk44->unk38.bytes[0] = D_801BBE04->unk4A >> 8;
    // The match needs the cast and the local assigned twice; otherwise gcc makes the shift unsigned.
    value = (u16)D_801BBE20[1];
    unk44->unk38.bytes[1] = value;
    value >>= 8;
    unk44->unk38.bytes[2] = value;
    D_801BBE20 += 2;
}

void func_8019ACDC(void) {
    D_801BBE00_Struct_Unk44 *unk44 = D_801BBE00->unk44.ptr;
    s32 value;

    unk44->unk3C.bytes[0] = D_801BBE04->unk4A >> 8;
    // The match needs the cast and the local assigned twice; otherwise gcc makes the shift unsigned.
    value = (u16)D_801BBE20[1];
    unk44->unk3C.bytes[1] = value;
    value >>= 8;
    unk44->unk3C.bytes[2] = value;
    D_801BBE20 += 2;
}

void func_8019AD30(void) {
    D_801BBE00_Struct_Unk44 *unk44 = D_801BBE00->unk44.ptr;
    // The match needs the cast; without it gcc loads the value sign-extended.
    D_801BBE1C_Struct *target = func_801911DC((u16)D_801BBE20[1]);

    unk44->unk10.words.unk4.words[2] =
        func_801923F0(unk44->unk10.words.unk4.words[0], unk44->unk10.words.unk4.words[2], target->unk94.vx << 8,
                      target->unk94.vz << 8)
        << 4;
    D_801BBE20 += 2;
}

void func_8019ADA8(void) {
    s32 value;

    value = func_80191674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801BBE20[1] < value) {
        D_801BBE20 += 3;
    } else {
        // The offset is in bytes.
        value = D_801BBE20[2];
        D_801BBE20 = (s16 *)((u8 *)D_801BBE20 + value);
    }
}

void func_8019AE04(void) {
    s32 value = D_801BBE04->unk4A >> 8;
    D_801BBE00_Struct_Unk44 *unk44 = D_801BBE00->unk44.ptr;
    D_801BBE1C_Struct_UnkD0 *record;

    if (value & (D_801BBE04_STRUCT_UNK4A_FLAG_8000 >> 8)) {
        value = func_801916CC(value & (D_801BBE04_STRUCT_UNK4A_MASK_7F00 >> 8));
    }
    record = &unk44->unkC[value];
    unk44->unk8 = record;
    // The match needs the offset in the same local as the index.
    value = record->unk0;
    unk44->unk30 = GET_OFFSET(s32, unk44->unk4C, value);
    unk44->unk34 = record->unk4;
    D_801BBE20++;
}

void func_8019AE98(void) {
    D_801BBE00->unk44.ptr->unk34 = 0x7F80;
    D_801BBE20++;
}

void func_8019AEC0(void) {
    s16 *src = &func_801911DC(D_801BBE20[1])->unk94.vx;
    s32 *dst = D_801BBE00->unk44.ptr->unk10.words.unk4.words;
    s16 flags = D_801BBE04->unk4A << 1;
    s32 i;

    // The match needs flags shifted in the loop header; at the end of the body it lands before the pointer steps.
    for (i = 0; i < FUNC_8019AEC0_COUNT; i++, flags <<= 1) {
        if (flags < 0 && src[i] != 0) {
            dst[i] += func_80191674(src[i]) << 8;
        }
    }
    D_801BBE20 += 2;
}

void func_8019AF90(void) {
    s32 value = D_801BBE04->unk4A >> 8;
    D_801BBE00_Struct_Unk44 *unk44 = D_801BBE00->unk44.ptr;

    func_80191D70(value);
    unk44->unk40 = D_801BBE00->unkF0.fields.unkC.word;
    unk44->unk48 = func_80191DE8(value);
    D_801BBE20++;
}

void func_8019B010(void) {
    D_801BBE00_Struct_Unk44 *unk44 = D_801BBE00->unk44.ptr;
    D_801BBE1C_Struct *target = func_801911DC(D_801BBE20[1]);
    s16 flags = D_801BBE04->unk4A;
    s16 *src = &target->unk94.vx;
    D_801BBE00_Struct_Unk44_Words *dst;
    s32 i;

    if (flags & D_801BBE04_STRUCT_UNK4A_FLAG_8000) {
        dst = &unk44->unk10.unk0;
        src = &target->unk8C.vx;
    } else {
        dst = &unk44->unk10.words.unk4;
        flags <<= 1;
    }
    // The match needs i to count bytes; indexing dst->words makes gcc walk two pointers.
    for (i = 0; i < FUNC_8019B010_SIZE; i += sizeof(s32)) {
        if (flags < 0) {
            *(s32 *)&dst->bytes[i] = *src << 8;
        }
        src++;
        flags <<= 1;
    }
    D_801BBE20 += 2;
}

void func_8019B0D0(void) {
    D_801BBE00_Struct_Unk44 *unk44 = D_801BBE00->unk44.ptr;
    D_801BBE1C_Struct *target = func_801911DC(D_801BBE20[1]);
    s16 *dst = unk44->unk10.halves.unk12;
    s16 flags = D_801BBE04->unk4A << 1;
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
    D_801BBE20 += 2;
}

void func_8019B164(void) {
}

void func_8019B16C(void) {
    u8 *list; // The match needs the local; indexing D_801BBEAC directly changes the registers.

    D_801BBE00->unk0 = 0;
    D_801BBE00->unk4 = D_801BBE08->unk7C;
    list = D_801BBEAC;
    while (list[D_801BBE00->unk0] != D_801BBEAC_VALUE_FF) {
        D_801BBE04->unk42 = list[D_801BBE00->unk0];
        // The match needs the byte offset added first, here and for unk38; indexing swaps the operands.
        D_801BBE1C = GET_OFFSET(D_801BBE1C_Struct, D_801BBE08->unk90,
                                D_801BBE04->unk42 * sizeof(D_801BBE1C_Struct));
        D_801BBE04->unk4C = GET_OFFSET(u32, D_801BBE04->unk38,
                                        (D_801BBE1C->unk48 & D_801BBE1C_STRUCT_UNK48_MASK_FFF) * sizeof(u32));
        if (D_801BBE1C->unk4C & D_801BBE1C_STRUCT_UNK4C_FLAG_1) {
            D_801BBE00->unk4 = D_801BBE08->unk7C;
            D_801BBE08->unk7C = D_801BBE08->unkD8.word | D_801BBE08_STRUCT_UNK7C_FLAG_80000000;
            D_801A2E10[D_801BBE1C->unk1C]();
            D_801BBE08->unkD8.word = D_801BBE08->unk7C;
            D_801BBE08->unk7C = D_801BBE00->unk4;
        } else {
            D_801BBE08->unk7C |= D_801BBE08_STRUCT_UNK7C_FLAG_80000000;
            D_801A2E10[D_801BBE1C->unk1C]();
        }
        D_801BBE00->unk0++;
    }
}

void func_8019B324(void) {
    D_801BBE20++;
}

void func_8019B33C(void) {

    D_801BBE20 = (s16 *)((u8 *)D_801BBE20 + D_801BBE20[1]);
}

void func_8019B35C(void) {
    s32 index = D_801BBE1C->unk44[D_801BBE04->unk43]++;
    // The compiled code only matches the original with both values read before the store.
    s16 *next = D_801BBE20 + 2;
    s32 value = D_801BBE20[1];

    D_801BBE1C->unk24[D_801BBE04->unk43][index] = next;
    // The offset is in bytes.
    D_801BBE20 = (s16 *)((u8 *)D_801BBE20 + value);
}

void func_8019B3C4(void) {
    s32 index = --D_801BBE1C->unk44[D_801BBE04->unk43];

    D_801BBE20 = D_801BBE1C->unk24[D_801BBE04->unk43][index];
}

void func_8019B420(void) {
    s32 value = D_801BBE20[1];

    D_801BBE1C->unk20[D_801BBE04->unk4A >> 14] = value;
    D_801BBE20 += 2;
}

void func_8019B460(void) {
    D_801BBE20 += 2;
}

void func_8019B478(void) {
    D_801BBE20 += 2;
}

void func_8019B490(void) {
    // The compiled code only matches the original with both values read first.
    s32 index = D_801BBE20[1];
    s32 value = D_801BBE20[2];

    D_801BBE10->unk14.bytes[index] = value;
    D_801BBE20 += 3;
}

void func_8019B4C4(void) {
    s32 value = --D_801BBE1C->unk20[D_801BBE04->unk4A >> 14];

    if (value != 0) {
        // The offset is in bytes.
        value = D_801BBE20[1];
        D_801BBE20 = (s16 *)((u8 *)D_801BBE20 + value);
    } else {
        D_801BBE20 += 2;
    }
}

void func_8019B524(void) {
    s32 index = D_801BBE20[1]; // the compiled code only matches the original with the index read first

    if (--D_801BBE10->unk14.bytes[index] != 0) {
        // The offset is in bytes.
        D_801BBE20 = (s16 *)((u8 *)D_801BBE20 + D_801BBE20[2]);
    } else {
        D_801BBE20 += 3;
    }
}

void func_8019B584(void) {
    D_801BBE1C->unk12 = D_801BBE20[1];
    D_801BBE20 += 2;
}

void func_8019B5A8(void) {
    D_801BBE1C->unk12 = D_801BBE20[1] + D_801BBE1C->unk18.bytes[3];
    D_801BBE20 += 2;
}

void func_8019B5D4(void) {
    s32 value;

    value = func_80191674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801BBE20[1] < value) {
        D_801BBE20 += 3;
    } else {
        // The offset is in bytes.
        value = D_801BBE20[2];
        D_801BBE20 = (s16 *)((u8 *)D_801BBE20 + value);
    }
}

void func_8019B630(void) {
}

void func_8019B638(void) {
}

void func_8019B640(void) {
    u16 value = D_801BBE04->unk4A;

    if (value & D_801BBE04_STRUCT_UNK4A_FLAG_8000) {
        D_801BBE1C->unk18.bytes[3] = D_801BBE08->unkC0->slot;
    } else if (value & D_801BBE04_STRUCT_UNK4A_FLAG_1000) {
        D_801BBE1C->unk18.bytes[3] = D_801BBE20[1];
        D_801BBE20++;
    } else {
        D_801BBE1C->unk18.bytes[3] = D_801BBE10->unk48[0];
    }
    D_801BBE20++;
}

void func_8019B6E8(void) {
    D_801BBE20++;
}

void func_8019B700(void) {
    D_801BBE18->unk6 = D_801BBE20[1];
    D_801BBE20 += 2;
}

void func_8019B730(void) {
    D_801BBE1C->unk48 = D_801BBE20[1];
    D_801BBE20 += 2;
}

void func_8019B754(void) {
}

void func_8019B75C(void) {
    s32 count;

    func_80191188(D_801BBE20[1]);
    count = D_801BBE20[2]; // the compiled code only matches the original with the count read before the stores
    D_801BBE1C->unkB8[0].ptr = D_801BBE20 + 3;
    D_801BBE1C->unkB8[1].ptr = NULL;
    D_801BBE1C->unkB8[2].word = 0;
    D_801BBE1C->unkB8[3].word = 0;
    D_801BBE20 += count + 3;
}

void func_8019B7C4(void) {
    s32 count;

    func_80191188(D_801BBE20[1]);
    count = D_801BBE20[2]; // the compiled code only matches the original with the count read before the stores
    D_801BBE1C->unkB8[0].ptr = D_801BBE20 + 3;
    D_801BBE1C->unkB8[1].ptr = NULL;
    D_801BBE20 += count + 3;
}

void func_8019B824(void) {
}

void func_8019B82C(void) {
}

void func_8019B834(void) {
    EffectAnim *anim = D_801BBE08->unkCC;
    SubEntry *part = anim->parts;
    s32 count = anim->unk010;
    // The match needs one local for the byte searched for, the part's unk3 and the offset, and one for the part's
    // unk0 and unk2; with more, gcc picks other registers.
    s32 value = D_801BBE1C->unk18.bytes[3];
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
    switch (D_801BBE04->unk4A >> 9) {
    case 4:
        if (D_800ED148.entities[D_801BBE1C->unk18.bytes[3]].flagsBackup & BATTLE_ENTITY_FLAG_BIT_13) {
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
    value = D_801BBE20[1];
    D_801BBE20 = (s16 *)((u8 *)D_801BBE20 + value);
    return;

skip:
    D_801BBE20 += 2;
}

void func_8019B974(void) {
    EffectAnimSet *animSet = D_801BBE08->unkC0;
    s32 value;
    u8 flags;

    // The match needs the goto: a return or a second copy of either ending compiles to other branches.
    switch (D_801BBE04->unk4A >> 9) {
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
        value = D_801BBE08->unkD0;
        if (value == D_801BBE08->unkD1) {
            goto skip;
        }
        break;
    default:
        if (D_801BBE08->unkD0 == 0) {
            goto skip;
        }
        break;
    }
    // The offset is in bytes.
    value = D_801BBE20[1];
    D_801BBE20 = (s16 *)((u8 *)D_801BBE20 + value);
    return;

skip:
    D_801BBE20 += 2;
}

void func_8019BA68(void) {
    s16 *p = D_801BBE20;
    s32 value = p[1];

    p += 2;
    D_801BBE20 = p;
    value <<= 16;
    D_801BBE08->unk74.ptr = D_801BBE08->unk70 + value;
}

void func_8019BA98(void) {
    s32 unused[2]; // never used, but the match needs its stack space
    D_801BBE04_Struct *entry;
    s32 value = (u16)D_801BBE20[1]; // the low half must not be sign-extended
    s32 flags;
    u8 *base;

    // The match needs the cast; without it gcc loads the high half as signed.
    value |= (u16)D_801BBE20[2] << 16;
    // The match needs D_801BBE04 loaded into the same local here and below.
    entry = D_801BBE04;
    flags = entry->unk4A;
    if (flags & D_801BBE04_STRUCT_UNK4A_FLAG_8000) {
        base = (u8 *)D_801BB89C[1];
        base += ((D_801BB89C_Struct *)base)->unk1C;
    } else {
        base = D_801A0000; // the offset counts from here, though this overlay is loaded at 0x80190000
    }
    // The match needs the shifted bits stored back before the switch.
    flags = (flags & D_801BBE04_STRUCT_UNK4A_MASK_7000) >> 12;
    switch (flags) {
    case 1:
        D_801BBE08->unkB8 = GET_OFFSET(u8, base, value);
        break;
    case 2:
        D_801BBE08->unkD4 = GET_OFFSET(u8, base, value);
        entry = D_801BBE04;
        value = D_801BBE20[3] << 7;
        D_801BBE08->unkDC = value;
        D_801BBE08->unkD8.ptr = D_801BBE08->unkD4 + entry->unk40.bytes[1] * value;
        break;
    default:
        D_801BBE08->unk70 = D_801BBE08->unk74.ptr = GET_OFFSET(u8, base, value);
        break;
    }
    D_801BBE20 += 4;
}

void func_8019BB98(void) {
    EffectAnim *anim = D_801BBE08->unkCC;
    SubEntry *part = anim->parts;
    s32 count = (s8)anim->unk010; // The original reads this byte as signed, unlike the shared type.
    s32 value;

    if (D_801BBE04->unk4A >> 12 == FUNC_8019BB98_VALUE_8) {
        func_800C00D8(part, count);
    } else {
        value = D_801BBE1C->unk18.bytes[3];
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
    D_801BBE20++;
}

void func_8019BC3C(void) {
}

void func_8019BC44(s32 arg0, s32 arg1) {
    BattleEffectSlot *slot = &D_800EF2D0[arg0];
    s16 *entry = &D_801BBE10->unk4E[arg0];
    s32 i;

    // The match needs both arrays walked by pointer in this order, and the entry read into an s32 first.
    for (i = 0; i < arg1; entry++, i++, slot++) {
        s32 value = *entry;

        if (!(value & D_801BBE10_STRUCT_UNK4E_FLAG_4)) {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_8019BCC0(void) {
    s32 side = 0;
    s32 first;
    s32 count;
    s32 mode;
    s32 value;
    BattleEffectSlot *slot;

    value = D_801BBE08->unk90->unk18.bytes[3];
    if (value < FUNC_8019BCC0_COUNT) {
        side = -1;
    }
    // The match needs the flag in the same local as the byte above.
    value = BATTLE_SLOT_FLAG_UNK04;
    mode = D_801BBE20[1];
    switch (mode) {
    case 5:
        // The match needs this loop and the two below to count down and step the pointer.
        for (slot = D_800EF2D0, count = D_800EF2D0_COUNT; count > 0; count--, slot++) {
            slot->flags |= value;
        }
        break;
    case 4:
        func_8019BC44(0, D_800EF2D0_COUNT);
        break;
    case 3:
        if (side == 0) {
            first = 0;
            count = FUNC_8019BCC0_COUNT;
        } else {
            first = FUNC_8019BCC0_COUNT;
            count = D_800EF2D0_COUNT - FUNC_8019BCC0_COUNT;
        }
        for (slot = &D_800EF2D0[first]; count > 0; count--, slot++) {
            slot->flags |= value;
        }
        break;
    case 2:
        if (side == 0) {
            first = 0;
            count = FUNC_8019BCC0_COUNT;
        } else {
            first = FUNC_8019BCC0_COUNT;
            count = D_800EF2D0_COUNT - FUNC_8019BCC0_COUNT;
        }
        func_8019BC44(first, count);
        break;
    case 1:
        if (side != 0) {
            first = 0;
            count = FUNC_8019BCC0_COUNT;
        } else {
            first = FUNC_8019BCC0_COUNT;
            count = D_800EF2D0_COUNT - FUNC_8019BCC0_COUNT;
        }
        for (slot = &D_800EF2D0[first]; count > 0; count--, slot++) {
            slot->flags |= value;
        }
        break;
    default:
        if (side != 0) {
            first = 0;
            count = FUNC_8019BCC0_COUNT;
        } else {
            first = FUNC_8019BCC0_COUNT;
            count = D_800EF2D0_COUNT - FUNC_8019BCC0_COUNT;
        }
        func_8019BC44(first, count);
        break;
    }
    D_801BBE20 += 2;
}

void func_8019BE74(void) {
}

void func_8019BE7C(void) {
    func_8019BE7C_value value;
    s32 xy;
    u16 z;
    s32 targetXy;
    u16 targetZ;
    s32 id;
    func_8019BE7C_source source;
    D_801BBE1C_Struct *target;

    switch (D_801BBE04->unk4A >> 12) {
    case 8:
        func_800BD594();
        break;
    case 1:
        value.file = D_801BB89C[0];
        func_800C3BE0((u8 *)value.file + value.file->unk20);
        break;
    case 2:
        value.file = D_801BB89C[0];
        id = ((u8 *)D_801BBE20)[2];
        D_801BBE10->unk168[id] =
            startVibration((u8 *)value.file + value.file->unk24, ((u8 *)D_801BBE20)[3] + 1, 0x80);
        break;
    case 3:
        for (value.word = 0; value.word < D_801BBE10_STRUCT_UNK168_COUNT; value.word++) {
            id = D_801BBE10->unk168[value.word];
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
        if (!(D_801BBE18->unk8.half[0] & D_801BBE18_STRUCT_UNK8_FLAG_2000)) {
            source.entry = D_801BBE1C;
            value.vector = &D_800E3D70;
            // The match needs vx and vy copied as one word, here and below.
            xy = *(s32 *)&source.entry->unk94.vx;
            z = source.entry->unk94.vz;
            *(s32 *)&value.vector->vx = xy;
            value.vector->vz = z;
            D_800FA500 = source.entry->unk8C.vx;
            D_800F02A0 = source.entry->unk8C.vy;
            source.args = D_801BBE20 + 1;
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
    D_801BBE20 += 2;
}

void func_8019C0E0(void) {
    // The match needs a pointer to the field, stepped separately; indexing drops the D_801BBE20 reload.
    s16 **dest = &D_801BBE1C->unkB8[0].ptr;

    dest += D_801BBE20[1];
    *dest = D_801BBE20 + 3;
    D_801BBE20 += D_801BBE20[2] + 3;
}

void func_8019C128(void) {
    s32 value = D_801BBE20[1];

    if (value & FUNC_8019C128_FLAG_8000) {
        // The match needs the mask and the complement as separate steps on the same local.
        value &= FUNC_8019C128_MASK_7FFF;
        value = ~value;
        D_801BBE18->unk8.half[0] &= value;
    } else {
        value &= FUNC_8019C128_MASK_7FFF;
        D_801BBE18->unk8.half[0] |= value;
    }
    D_801BBE20 += 2;
}

void func_8019C190(void) {
    D_801BBE1C_Struct *temp = D_801BBE1C;
    s16 val96;
    s16 val98;

    D_801BBE20++;
    D_800F02C0.unk0 = temp->unk94.vx;
    // The match needs both values read before either is stored.
    val96 = temp->unk94.vy;
    val98 = temp->unk94.vz;
    D_800F02C0.unk2 = val96;
    D_800F02C0.unk4 = val98;
}

void func_8019C1CC(void) {
    // The match needs one local for the opcode word, the index and the offsets into the table.
    u32 word;
    // The match needs one local for the file number and the script word read again at the end.
    s32 file;
    s32 entry;
    // The match needs the table offset in a local for both its first and its last use.
    s32 offset;
    u8 *dst;
    u8 *base;

    if (D_801BCCE8 != 0) {
        D_801BBE04->unk3E = D_801BBE1C->unkC8;
        return;
    }
    word = D_801BBE04->unk4A;
    D_801BCCE8 = 0xFF;
    if (word & D_801BBE04_STRUCT_UNK4A_FLAG_8000) {
        word &= FUNC_8019C1CC_MASK_7FFF;
        file = word >> 9;
        dst = D_801BBE08->unkB8;
        if (file & FUNC_8019C1CC_FLAG_20) {
            file &= FUNC_8019C1CC_MASK_1F;
            file += FUNC_8019C1CC_VALUE_363;
            // The match needs this goto; an else around the three lines at the end of the branches
            // makes gcc keep D_801BBE08 in a register.
            goto load;
        }
    } else {
        file = word >> 9;
        entry = (u16)D_801BBE20[1]; // the high byte must not be sign-extended
        word = entry & 0xFF;
        entry >>= 8;
        if (word == FUNC_8019C1CC_VALUE_FF) {
            dst = D_801BBE08->unkB8;
        } else if (word & FUNC_8019C1CC_FLAG_80) {
            dst = (u8 *)D_801BB89C[word & FUNC_8019C1CC_MASK_7F];
            entry <<= 12; // the match needs this as its own step
            dst += entry;
        } else {
            dst = (u8 *)D_801BB89C[word];
            if ((entry & 0xFF) != FUNC_8019C1CC_VALUE_FF) {
                // The match needs each step of the lookup on its own.
                base = (u8 *)&D_801A2698;
                offset = D_801A2698.unk1C;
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
    file += D_801BBE08->unkA2;
    D_801BB89C[file] = (D_801BB89C_Struct *)dst;
    file += D_801BBE08->unkA0;
load:
    D_801BBE08->unkB4 = (u16 *)dst;
    file &= 0xFFFF; // the match needs this as its own step
    func_8009B5C4(file, dst, 0, func_8019C394);
    file = (s16)D_801BBE04->unk4A; // the sign bit is the flag tested above
    if (file > 0) {
        D_801BBE20 += 2;
    } else {
        D_801BBE20++;
    }
}

static void func_8019C394(s32 arg0) {
    D_801BCCE8 = 0;
}

void func_8019C3A0(void) {
    // The script holds a single byte at this position.
    D_801BBE08->unkA2 = ((u8 *)D_801BBE20)[2];
    D_801BBE20 += 2;
}

void func_8019C3D0(void) {
    if (D_801BCCE9 == 0) {
        D_801BBE04->unk3E = D_801BBE1C->unkC8;
    } else {
        func_800B2FF8(D_801BBE08->unkB8, &D_801BCCE9);
        D_801BBE20++;
    }
}

void func_8019C440(void) {
    if (D_801BCCE8 == 0 && D_801BCCE9 != 0) {
        D_801BBE20++;
    } else {
        D_801BBE04->unk3E = D_801BBE1C->unkC8;
    }
}

void func_8019C4A0(void) {
    // The match needs one local reused for the script word and then the index.
    s32 value = D_801BBE04->unk4A;

    if (value & D_801BBE04_STRUCT_UNK4A_FLAG_8000) {
        D_801BBE04->unk45 = -1;
    }
    if (value & D_801BBE04_STRUCT_UNK4A_FLAG_4000) {
        D_801BBE04->unk45 = 0;
    }
    value = D_801BBE04->unk44;
    D_801BBE2C[value] |= D_801BBE2C_FLAG_80;
    D_801BBE20++;
}

void func_8019C518(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801BBE20++;
}

void func_8019C53C(void) {
    // The match needs these four reads made up front, in this order.
    s32 index = D_801BBE1C->unk18.bytes[3];
    BattleEffectSlot *slot = D_801BBE10->unk60[index];
    s32 flags = D_801BBE20[1];
    s32 value = D_801BBE10->unk4E[index];

    switch (D_801BBE04->unk4A >> 12) {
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
    D_801BBE20 += 2;
}

void func_8019C5FC(void) {
    BattleEffectSlot *slot = D_801BBE10->unk60[D_801BBE1C->unk18.bytes[3]];
    s32 value = D_801BBE20[1];

    if (D_801BBE04->unk4A >> 9 ? slot->unk026 < value : slot->unk026 > value) {
        // The offset is in bytes.
        value = D_801BBE20[2];
        D_801BBE20 = (s16 *)((u8 *)D_801BBE20 + value);
    } else {
        D_801BBE20 += 3;
    }
}

void func_8019C698(void) {
    BattleTint *tint = D_800EF738;
    // The match needs the count set once before the branch, and loops that count down and walk a pointer.
    s32 count = 4;

    if (D_801BBE04->unk4A & D_801BBE04_STRUCT_UNK4A_FLAG_8000) {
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
    D_801BBE20++;
}

void func_8019C710(void) {
    // The script holds a byte offset into the struct, and the value there is a byte or a halfword.
    u8 *dest = (u8 *)D_801BBE1C;
    s32 value;

    dest += D_801BBE20[1];
    // The match needs the value in a local and the D_801BBE20 update in both branches.
    if (D_801BBE04->unk4A >> 9 == 1) {
        value = D_801BBE20[2];
        *(s16 *)dest = value;
        D_801BBE20 += 3;
    } else {
        value = D_801BBE20[2];
        *dest = value;
        D_801BBE20 += 3;
    }
}

void func_8019C770(void) {
    D_801BBE20 += 2;
}

void func_8019C788(void) {
    D_801BBE20 += 3;
}

void func_8019C7A0(void) {
    s32 flags = D_801BBE04->unk4A;
    s32 value;
    func_8019C7A0_limit limit;

    /**
     * Bits 12 to 14 are an index into unk50, whose entries are four bytes, so shifting by 10 gives a byte offset.
     * The match needs this single shift; shifting by 12 and then indexing or scaling makes it unsigned.
     */
    value = (flags & D_801BBE04_STRUCT_UNK4A_MASK_7000) >> 10;
    limit.entry = D_801BBE1C->unk50;
    limit.entry = GET_OFFSET(D_801BBE1C_Struct_Unk50, limit.entry, value);
    value = limit.entry->half.unk2;
    limit.ptr = D_801BBE20;
    limit.word = limit.ptr[1];
    if (flags & D_801BBE04_STRUCT_UNK4A_FLAG_8000) {
        limit.word = limit.word < value;
    } else {
        limit.word = value < limit.word;
    }
    if (limit.word) {
        D_801BBE20 += 3;
    } else {
        // The offset is in bytes.
        D_801BBE20 = (s16 *)((u8 *)D_801BBE20 + D_801BBE20[2]);
    }
}

void func_8019C82C(void) {
    s32 end = D_801BBE20[1];
    s32 start = D_801BBE10->unk38;
    s32 count = end - start;
    D_801BBE1C_Struct *entry;

    if (count > 0) {
        entry = &D_801BBE08->unk90[start];
        // The match needs the loop to count down and walk a pointer.
        for (; count > 0; count--) {
            entry->unk0[0] = 0;
            entry++;
        }
        D_801BBE10->unk38 = end;
    }
    D_801BBE20 += 2;
}

void func_8019C8A0(void) {
    EffectAnimSet *animSet;

    switch (D_801BBE04->unk4A >> 12) {
    case 3:
        func_800D056C(0);
        D_801BBE20++;
        break;
    case 2:
        func_800B8FE4(D_801BBE20[1]);
        D_801BBE20 += 2;
        break;
    case 1:
        func_800B9048(D_801BBE20[1]);
        D_801BBE20 += 2;
        break;
    default:
        animSet = D_801BBE08->unkC0;
        animSet->unk00B = D_801BBE20[1] + 1;
        animSet->unk009 = D_801BBE20[2];
        D_801BBE20 += 3;
        break;
    }
}

void func_8019C9B0(void) {
    BattleEffectSlot *slot = D_801BBE10->unk60[D_801BBE1C->unk18.bytes[3]];
    s32 parts = D_801BBE20[1];

    if (D_801BBE04->unk4A & D_801BBE04_STRUCT_UNK4A_FLAG_8000) {
        // The match needs the inverted mask stored back into the local.
        parts = ~parts;
        slot->unk07C &= parts;
    } else {
        slot->unk07C |= parts;
    }
    D_801BBE20 += 2;
}

void func_8019CA2C(void) {
}

void func_8019CA34(void) {
}

void func_8019CA3C(void) {
}

#ifdef NON_MATCHING
void func_8019CA44(void) {
    s16 *script = D_801BBE20;
    D_801BBE10_Struct *value = D_801BBE04->unk0.unk10;
    s32 mask = script[1];

    switch (D_801BBE04->unk4A >> 12) {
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
            D_801BBE04->unk3E = D_801BBE1C->unkC8;
        } else {
            script += 2;
        }
        break;
    case 5:
        if (value->unk2 & mask) {
            script += 2;
        } else {
            D_801BBE04->unk3E = D_801BBE1C->unkC8;
        }
        break;
    }
    D_801BBE20 = script;
}
#else
INCLUDE_ASM("asm/ovl/effect_202/nonmatchings/effect_202", func_8019CA44);
#endif

static void func_8019CB54(void) {
    s32 value = D_801BBE1C->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801BBE20[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801BBE04->unk4A >> 12) {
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
        D_801BBE1C->unk4A = value;
        break;
    default:
        value |= mask;
        D_801BBE1C->unk4A = value;
        break;
    jump:
        value = D_801BBE20[2];
        D_801BBE20 = (s16 *)((u8 *)D_801BBE20 + value);
        return;
    skip:
        D_801BBE20 += 3;
        return;
    set_unk3E:
        D_801BBE04->unk3E = D_801BBE1C->unkC8;
        return;
    }
    D_801BBE20 += 2;
}

void func_8019CC70(void) {
    D_801BBE1C_Struct *target = func_801911DC(D_801BBE20[1]);
    s32 bits = D_801BBE20[2] & FUNC_8019CC70_MASK_3FFF;

    bits &= target->unk4A;
    if (D_801BBE04->unk4A & D_801BBE04_STRUCT_UNK4A_FLAG_1000 ? bits != 0 : bits == 0) {
        D_801BBE04->unk3E = D_801BBE1C->unkC8;
    } else {
        D_801BBE20 += 3;
    }
}

void func_8019CD1C(void) {
    D_801BBE20 += 2;
}

void func_8019CD34(void) {
    // The match needs both variables reused for an address and then a number, so both are integers.
    intrptr_t value = D_801BBE20[1];
    intrptr_t limit = (intrptr_t)&D_801BBE1C->unk8C.vx;

    value += limit; // the script holds a byte offset from unk8C
    value = *(s16 *)value;
    limit = D_801BBE20[2];
    if (limit >= value) {
        D_801BBE04->unk3E = D_801BBE1C->unkC8;
    } else {
        D_801BBE20 += 3;
    }
}

void func_8019CD88(void) {
    // The match needs both variables reused for an address and then a number, so both are integers.
    intrptr_t value = D_801BBE20[1];
    intrptr_t limit = (intrptr_t)&D_801BBE1C->unk8C.vx;

    value += limit; // the script holds a byte offset from unk8C
    value = *(s16 *)value;
    limit = D_801BBE20[2];
    if (value >= limit) {
        D_801BBE04->unk3E = D_801BBE1C->unkC8;
    } else {
        D_801BBE20 += 3;
    }
}

void func_8019CDDC(void) {
    s32 offset = D_801BBE20[1]; // the script holds a byte offset from unk8C
    u8 *other = (u8 *)func_801911DC(D_801BBE20[2]);
    D_801BBE1C_Struct *entry = D_801BBE1C;
    // The match needs this variable reused for an address and then a number, so it is an integer.
    intrptr_t value = (intrptr_t)entry;

    other += offset;
    value += offset;
    value = ((D_801BBE1C_Struct *)value)->unk8C.vx;
    if (value >= ((D_801BBE1C_Struct *)other)->unk8C.vx) {
        D_801BBE04->unk3E = entry->unkC8;
    } else {
        D_801BBE20 += 3;
    }
}

void func_8019CE64(void) {
    u8 *base = (u8 *)D_801BBE1C;
    s16 *script = D_801BBE20;
    s32 value = script[1]; // the match needs this local reused for both offsets and the value
    s32 max;

    base += value; // the script holds a byte offset from unk8C
    value = ((D_801BBE1C_Struct *)base)->unk8C.vx;
    max = script[3]; // the match needs this read before the first comparison
    if (value >= script[2] && value <= max) {
        // The offset is in bytes.
        value = script[4];
        D_801BBE20 = (s16 *)((u8 *)script + value);
    } else {
        D_801BBE20 += 5;
    }
}

void func_8019CED0(void) {
    s32 mask = D_801BBE20[1];

    if (D_801BBE04->unk4A & D_801BBE04_STRUCT_UNK4A_FLAG_8000) {
        mask = ~mask;
        D_801BBE1C->unk4C &= mask;
    }
    D_801BBE20 += 2;
    D_801BBE1C->unk4C |= mask;
}

void func_8019CF30(void) {
}

void func_8019CF38(void) {
    D_801BBE20++;
}

void func_8019CF50(void) {
    D_801BBE1C->unk18.bytes[0] = D_801BBE20[1];
    D_801A2C24[D_801BBE1C->unk18.bytes[0]]();
    D_801BBE20 += 2;
}

void func_8019CFC4(void) {
    D_801BBE1C_Struct_Unk50 *ptr = D_801BBE1C->unk50;
    s32 value = 0; // the match needs this local reused for the cleared value and the table index
    s32 i;

    // The match needs the pointer walk; indexing the array makes gcc clear it backwards.
    for (i = 0; i < D_801BBE1C_STRUCT_UNK50_COUNT; i++) {
        ptr->word = value;
        ptr++;
    }
    value = D_801BBE1C->unk18.bytes[0];
    D_801A2C24[value]();
    func_8019366C();
    D_801BBE20++;
}

void func_8019D044(void) {
    s16 flags = D_801BBE04->unk4A;
    // The match needs the first table entry's index subtracted from the pointer, not from the index.
    u8 *ptr = &D_801A2F84[flags & D_801BBE04_STRUCT_UNK4A_MASK_1FF];
    // The match needs one local for the table byte, the byte offsets, the mode and the script values.
    s32 value = ptr[-FUNC_8019D044_OFFSET];
    func_8019D044_src src;
    u8 *dst;
    s32 shift;
    s32 size;
    s32 limit;
    s32 next;
    s32 i;

    D_801BBE00->unkD0.words[5] = value;
    value = (value & FUNC_8019D044_MASK_F) * sizeof(D_801A2F94_Struct);
    src.entry = GET_OFFSET(D_801A2F94_Struct, D_801A2F94, value);
    value = src.entry->unk0;
    shift = src.entry->unk1;
    size = src.entry->unk2;
    D_801BBE00->unkD0.words[4] = src.entry->unk3;
    dst = (u8 *)D_801BBE1C + value;
    src.ptr = &D_801BBE20[1];
    limit = size * FUNC_8019D044_COUNT;
    value = D_801BBE00->unkD0.words[5] >> 4;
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
            if (value != D_801BBE20_VALUE_7654) {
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
            if (value != D_801BBE20_VALUE_7654) {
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
    D_801BBE20 = src.ptr;
    value = D_801BBE00->unkD0.words[4];
    if (value == 1) {
        D_801A2C24[D_801BBE1C->unk18.bytes[0]]();
        func_8019366C();
    }
    if (value == 2) {
        func_8019E980();
    }
}

void func_8019D498(void) {
    SVECTOR *pos = &D_801BBE10->unk60[D_801BBE1C->unk18.bytes[3]]->pos;
    s32 value = D_801BBE20[1];

    if (value != D_801BBE20_VALUE_7654) {
        value += pos->vx;
        D_801BBE1C->unk50[3].word = value << 16;
    }
    value = D_801BBE20[2];
    if (value != D_801BBE20_VALUE_7654) {
        value += pos->vy;
        D_801BBE1C->unk50[4].word = value << 16;
    }
    value = D_801BBE20[3];
    if (value != D_801BBE20_VALUE_7654) {
        value += pos->vz;
        D_801BBE1C->unk50[5].word = value << 16;
    }
    D_801BBE1C->unk18.bytes[0] = 1;
    D_801A2C24[1]();
    D_801BBE20 += 4;
}

void func_8019D590(void) {
    D_801BBE1C_Struct *entry = D_801BBE1C;
    // The match needs a pointer to unkC; reading unkC, facing and unk10 from the slot changes the code.
    SVECTOR *angles = (SVECTOR *)&D_801BBE10->unk60[entry->unk18.bytes[3]]->unkC;

    entry->unk50[0].word = angles->vx << 16;
    entry->unk50[1].word = angles->vy << 16;
    entry->unk50[2].word = angles->vz << 16;
    func_8019366C();
    D_801BBE20++;
}

void func_8019D610(void) {
    // The match needs the array in its own local; indexing it through D_801BBE10 adds the offset of unk84 last.
    D_801BBE10_Struct_Unk84 *base = D_801BBE10->unk84;
    D_801BBE1C_Struct *entry = D_801BBE1C;
    SVECTOR *pos = &base[entry->unk18.bytes[3]].sv;

    entry->unk50[3].word = pos->vx << 16;
    entry->unk50[4].word = pos->vy << 16;
    entry->unk50[5].word = pos->vz << 16;
    D_801A2C24[entry->unk18.bytes[0]]();
    func_8019366C();
    D_801BBE20++;
}

void func_8019D6B0(void) {
    s32 *ptr = D_801BBE1C->unk68.words;
    s32 i;

    // The match needs the pointer walk; indexing the array makes gcc clear it backwards.
    for (i = 0; i < D_801BBE1C_STRUCT_UNK68_COUNT; i++) {
        *ptr++ = 0;
    }
    func_8019E980();
    D_801BBE20++;
}

void func_8019D700(void) {
    D_801BBE1C_Struct *target = func_801911DC(D_801BBE20[1]);
    s32 count = D_801BBE20[2];
    D_801BBE1C_Struct *entry = D_801BBE1C;
    s32 delta; // the match needs one local reused for all three differences

    delta = target->unk50[3].word - entry->unk50[3].word;
    entry->unk68.words[3] = delta / count;
    delta = target->unk50[4].word - entry->unk50[4].word;
    entry->unk68.words[4] = delta / count;
    delta = target->unk50[5].word - entry->unk50[5].word;
    entry->unk68.words[5] = delta / count;
    D_801BBE20 += 3;
}

void func_8019D810(void) {
    D_801BBE1C_Struct *target = func_801911DC(D_801BBE1C->unk14);
    s32 count = D_801BBE20[1];
    D_801BBE1C_Struct *entry = D_801BBE1C;
    s32 delta; // the match needs one local reused for all three differences

    delta = target->unk50[3].word - entry->unk50[3].word;
    entry->unk68.words[3] = delta / count;
    delta = target->unk50[4].word - entry->unk50[4].word;
    entry->unk68.words[4] = delta / count;
    delta = target->unk50[5].word - entry->unk50[5].word;
    entry->unk68.words[5] = delta / count;
    D_801BBE20 += 2;
}

void func_8019D920(void) {
    D_801BBE1C_Struct *entry = D_801BBE1C;
    BattleEffectSlot *slot = D_801BBE10->unk60[entry->unk18.bytes[3]];
    s32 selector;

    slot->flags |= BATTLE_SLOT_FLAG_UNK1000;
    selector = (D_801BBE04->unk4A >> 9) & 0xF;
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
        if (D_801BBE04->unk4A & D_801BBE04_STRUCT_UNK4A_FLAG_8000) {
            slot->unk024 = pos->vy;
        }
    }
    D_801BBE20++;
}

void func_8019D9DC(void) {
    s32 *ptr = &D_801BBE1C->unk50[0].word;
    s32 index = D_801BBE20[1];
    s32 value;

    // The match needs the index added in its own statement, and the value read before the test.
    ptr += index;
    value = *ptr;
    if (index > 0) {
        *ptr = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
        if (index < D_801BBE1C_STRUCT_UNK50_COUNT) {
            if (index >= 3) {
                D_801A2C24[D_801BBE1C->unk18.bytes[0]]();
            } else {
                func_8019366C();
            }
        }
    }
    D_801BBE20 += 2;
}

void func_8019DA84(void) {
    s32 *ptr = &D_801BBE1C->unk50[0].word;
    s32 index = D_801BBE20[1];
    s32 value;

    // The match needs the index added in its own statement, and the value read before the test.
    ptr += index;
    value = *ptr;
    if (index < 0) {
        *ptr = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
        if (index < D_801BBE1C_STRUCT_UNK50_COUNT) {
            if (index >= 3) {
                D_801A2C24[D_801BBE1C->unk18.bytes[0]]();
            } else {
                func_8019366C();
            }
        }
    }
    D_801BBE20 += 2;
}

void func_8019DB2C(void) {
    // The match needs a plain s32 pointer; a pointer to the union makes gcc load D_801BBE1C only once.
    s32 *ptr = &D_801BBE1C->unk50[0].word;

    // The match needs the index added in its own statement, not inside the initializer.
    ptr += D_801BBE20[1];
    *ptr = ~*ptr + 1; // written as a ones' complement plus one because -*ptr compiles to negu, not the original's nor and addiu
    D_801A2C24[D_801BBE1C->unk18.bytes[0]]();
    func_8019366C();
    D_801BBE20 += 2;
}

void func_8019DBC0(void) {
}

void func_8019DBC8(void) {
    D_801BBE1C->unkB0.parts.unk0 = D_801BBE20[1];
    D_801BBE1C->unk18.bytes[0] = 7;
    D_801A2C24[D_801BBE1C->unk18.bytes[0]]();
    D_801BBE20 += 2;
}

void func_8019DC40(void) {
}

void func_8019DC48(void) {
}

void func_8019DC50(void) {
    D_801BBE1C_Struct *temp = D_801BBE1C;

    temp->unk18.bytes[0] = 0;
    temp->unk50[3].word = temp->unk94.vx << 16;
    temp->unk50[4].word = temp->unk94.vy << 16;
    temp->unk50[5].word = temp->unk94.vz << 16;
    D_801BBE20++;
}

void func_8019DC98(void) {
    D_801BBE1C_Struct *from = func_801911DC(D_801BBE20[1]);
    D_801BBE1C_Struct *to = func_801911DC(D_801BBE20[2]);
    D_801BBE1C_Struct *entry;
    s32 value; // the match needs this local reused for the first coordinate and the table index
    s32 y;
    s32 z;

    D_801BBE1C->unk18.bytes[0] = from->unk18.bytes[0];
    value = from->unk50[3].word;
    y = from->unk50[4].word;
    z = from->unk50[5].word;
    entry = D_801BBE1C;
    entry->unk50[3].word = (to->unk50[3].word - value) / 2 + value;
    entry->unk50[4].word = (to->unk50[4].word - y) / 2 + y;
    entry->unk50[5].word = (to->unk50[5].word - z) / 2 + z;
    D_801BBE20 += 3;
    value = entry->unk18.bytes[0];
    D_801A2C24[value]();
}

void func_8019DD90(void) {
    s32 value = D_801BBE20[2]; // the match needs this local reused for the script values and the table index
    D_801BBE1C_Struct *entry = func_801911DC(value);
    s32 *src;
    s32 *dst;
    s32 bit;
    s32 i;

    // The match needs the difference stored before the test; comparing directly loads the constant instead.
    value = D_801BBE04->unk4A - FUNC_8019DD90_VALUE_61;
    if (value == 0) {
        src = &entry->unk50[0].word;
        dst = &D_801BBE1C->unk50[0].word;
    } else {
        src = entry->unk68.words;
        dst = D_801BBE1C->unk68.words;
    }
    bit = 1;
    value = D_801BBE20[1];
    for (i = 0; i < D_801BBE1C_STRUCT_UNK50_COUNT; i++) {
        if (value & bit) {
            *dst = *src;
        }
        bit <<= 1;
        dst++;
        src++;
    }
    func_8019366C();
    value = D_801BBE1C->unk18.bytes[0];
    D_801A2C24[value]();
    D_801BBE20 += 3;
}

void func_8019DE8C(void) {
    s32 value = D_801BBE20[2]; // the match needs this local reused for both script values and the table index
    s16 *src = &func_801911DC(value)->unk8C.vx;
    D_801BBE1C_Struct_Unk50 *dst = D_801BBE1C->unk50;
    s32 bit = 1;
    s32 i;
    s32 j;

    value = D_801BBE20[1];
    for (i = 0; i < FUNC_8019DE8C_OUTER_COUNT; i++) {
        for (j = 0; j < FUNC_8019DE8C_INNER_COUNT; j++) {
            if (value & bit) {
                dst->word = *src << 16;
            }
            bit <<= 1;
            dst++;
            src++;
        }
        src++; // skips the pad of the SVECTOR
    }
    func_8019366C();
    value = D_801BBE1C->unk18.bytes[0];
    D_801A2C24[value]();
    D_801BBE20 += 3;
}

void func_8019DF70(void) {
}

void func_8019DF78(void) {
}

void func_8019DF80(void) {
    s32 value = D_801BBE1C->unk18.bytes[3]; // the match needs this local reused for the slot index and the script value
    BattleEffectSlot *slot = D_801BBE10->unk60[value];
    s32 size;
    s32 angle;
    s32 pos;

    func_80192454(&slot->unk060, D_801BBE20[1], 4096, &slot->mtx);
    if (D_801BBE04->unk4A & D_801BBE04_STRUCT_UNK4A_FLAG_8000) {
        size = slot->unk026;
        value = D_801BBE20[2];
        angle = D_801BBE20[3] << 4;
        pos = (rcos(angle) * size) >> 4;
        pos = pos * value / 65536;
        pos += D_801BBE00->unkF0.vec.vz;
        D_801BBE1C->unk50[5].word = pos << 16;
        pos = (rsin(angle) * size) >> 4;
        pos = pos * value / 65536;
        pos += D_801BBE00->unkF0.vec.vx;
        D_801BBE1C->unk50[3].word = pos << 16;
        pos = D_801BBE00->unkF0.vec.vy;
        D_801BBE1C->unk50[4].word = pos << 16;
        D_801BBE20 += 4;
    } else {
        D_801BBE1C->unk50[3].word = D_801BBE00->unkF0.vec.vx << 16;
        D_801BBE1C->unk50[4].word = D_801BBE00->unkF0.vec.vy << 16;
        D_801BBE1C->unk50[5].word = D_801BBE00->unkF0.vec.vz << 16;
        D_801BBE20 += 2;
    }
    D_801A2C24[D_801BBE1C->unk18.bytes[0]]();
}

void func_8019E154(void) {
    s32 angle = D_801BBE20[1];
    s32 x;
    s32 y;
    s32 z;
    s32 i;
    s32 value; // the match needs this local reused for the slot index and the flags
    s32 temp; // the match needs this local reused for the running x sum and the divisor

    y = 0;
    x = 0;
    for (i = 0, z = 0; i < D_801BBE10->unk40.parts.unk1; i++) {
        BattleEffectSlot *slot;

        value = D_801BBE10->unk48[i];
        slot = D_801BBE10->unk60[value];
        func_80192454(&slot->unk060, angle, 4096, &slot->mtx);
        temp = x;
        x = temp + D_801BBE00->unkF0.vec.vx;
        y += D_801BBE00->unkF0.vec.vy;
        z += D_801BBE00->unkF0.vec.vz;
    }
    value = D_801BBE04->unk4A >> 9;
    temp = D_801BBE10->unk40.parts.unk1;
    if (value & (D_801BBE04_STRUCT_UNK4A_FLAG_1000 >> 9)) {
        x /= temp;
        D_801BBE1C->unk50[3].word = x << 16;
    }
    if (value & (D_801BBE04_STRUCT_UNK4A_FLAG_2000 >> 9)) {
        y /= temp;
        D_801BBE1C->unk50[4].word = y << 16;
    }
    if (value & (D_801BBE04_STRUCT_UNK4A_FLAG_4000 >> 9)) {
        z /= temp;
        D_801BBE1C->unk50[5].word = z << 16;
    }
    D_801A2C24[D_801BBE1C->unk18.bytes[0]]();
    D_801BBE20 += 2;
}

void func_8019E370(void) {
    s32 value = D_801BBE20[1];

    D_801BBE1C->unk18.bytes[0] = value >> 8;
    D_801BBE1C->unkA0 = D_801BBE20 + 2;
    D_801BBE20 += (value & 0xF) + 2;
}

void func_8019E3B8(void) {
    // The match needs the flags sign-extended when loaded but not on every pass, so an s32 and a cast.
    s32 flags = (s16)D_801BBE04->unk4A;
    BattleEffectSlot *slot = D_801BBE10->unk60[D_801BBE1C->unk18.bytes[3]];
    s32 size = slot->unk026;
    s32 above;
    s32 below;
    s32 value; // the match needs this local reused for the script value and the product
    u8 *dst;
    s32 i;

    if (flags & D_801BBE04_STRUCT_UNK4A_FLAG_200) {
        func_80192454(&slot->unk060, 0, 4096, &slot->mtx);
        // unk036 is unsigned in the shared struct, but the original loads it sign-extended here.
        above = D_801BBE00->unkF0.fields.unk4 - (s16)slot->unk036;
        below = slot->unk03C - D_801BBE00->unkF0.fields.unk4;
        if (above < below) {
            above = below;
        }
        if (size < above) {
            size = above;
        }
    }
    value = D_801BBE20[1];
    value = (value * size) << 8;
    dst = (u8 *)D_801BBE1C->unk50;
    /**
     * The match needs i to count bytes, with a signed limit; indexing the array makes gcc walk a pointer.
     * The address of each element is a byte address because of that, so the store casts it back to the
     * element's type.
     */
    for (i = 0; i < (s32)sizeof(D_801BBE1C->unk50); i += sizeof(D_801BBE1C_Struct_Unk50)) {
        if (flags & D_801BBE04_STRUCT_UNK4A_FLAG_8000) {
            ((D_801BBE1C_Struct_Unk50 *)&dst[i])->word = value;
        }
        flags <<= 1;
    }
    D_801A2C24[D_801BBE1C->unk18.bytes[0]]();
    func_8019366C();
    D_801BBE20 += 2;
}

void func_8019E508(void) {
    // The match needs the flags sign-extended when loaded but not on every pass, so an s32 and a cast.
    s32 flags = (s16)D_801BBE04->unk4A;
    // The tables hold byte offsets, and GET_OFFSET adds in the wrong order for the match.
    u8 *src = (u8 *)&func_801911DC(D_801BBE20[1])->unk8C;
    u8 *dst = (u8 *)D_801BBE1C->unk50;
    s32 offset; // the match needs one local for both byte offsets
    s32 value;
    s32 i;

    for (i = 0; i < D_801BBE1C_STRUCT_UNK50_COUNT; i++) {
        if (flags & D_801BBE04_STRUCT_UNK4A_FLAG_8000) {
            offset = D_801A2FAC[i];
            value = func_80191674(*(s16 *)&src[offset]) << 16;
            offset = D_801A2FA4[i];
            *(s32 *)&dst[offset] += value;
        }
        flags <<= 1;
    }
    D_801A2C24[D_801BBE1C->unk18.bytes[0]]();
    func_8019366C();
    D_801BBE20 += 2;
}

void func_8019E62C(void) {
    s32 angle = func_80191674(4096);
    s32 radius = func_80191674(D_801BBE20[2]) + D_801BBE20[1];

    D_801BBE1C->unk50[5].word += (rcos(angle) * radius) << 4;
    radius = func_80191674(D_801BBE20[4]) + D_801BBE20[3];
    D_801BBE1C->unk50[3].word += (rsin(angle) * radius) << 4;
    D_801BBE20 += 5;
}

void func_8019E70C(void) {
    D_801BBE1C_Struct_Unk50 *src = D_801BBE1C->unk50;
    s32 *dst = D_801BBE1C->unk68.parts.unk0;
    // The match needs an s32 with the flags in its high half; an s16 is sign-extended again on every pass.
    s32 flags = D_801BBE04->unk4A << 16;
    s32 scale = D_801BBE20[1];
    s32 divisor = D_801BBE20[2];
    s32 value;
    s32 i;

    // The match needs i to count bytes, with a signed limit; indexing the arrays makes gcc walk two pointers.
    for (i = 0; i < (s32)sizeof(D_801BBE1C->unk50); i += sizeof(*src)) {
        if (flags < 0) {
            value = ((D_801BBE1C_Struct_Unk50 *)((u8 *)src + i))->half.unk2;
            *(s32 *)((u8 *)dst + i) = ((value * scale - (value << 8)) << 8) / divisor;
        }
        flags <<= 1;
    }
    D_801BBE20 += 3;
}

void func_8019E7C0(void) {
}

void func_8019E7C8(void) {
    u16 bits = D_801BBE04->unk4A & D_801BBE04_STRUCT_UNK4A_FLAG_200; // the match needs the bit in a u16 first
    s32 fromScript = bits;
    s32 frames = D_801BBE20[1];
    s32 divisor = frames * (frames + 1);
    D_801BBE1C_Struct *target;
    D_801BBE1C_Struct *src;
    s16 *dst;
    u16 flags;
    s32 value;
    s32 i;

    if (fromScript) { // the original leaves target unset here; the loop steps it but never reads through it
        D_801BBE20 += 2;
    } else {
        target = func_801911DC(D_801BBE20[2]);
        D_801BBE20 += 3;
    }
    src = D_801BBE1C;
    dst = D_801BBE1C->unk68.parts.unk18;
    flags = D_801BBE04->unk4A;
    for (i = 0; i < D_801BBE1C_STRUCT_UNK50_COUNT; i++, flags <<= 1) {
        if (flags & D_801BBE04_STRUCT_UNK4A_FLAG_8000) {
            if (fromScript) {
                value = src->unk68.words[0] * frames;
                value = (*D_801BBE20 << 16) - value;
                value /= divisor;
                D_801BBE20++;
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
        target = (D_801BBE1C_Struct *)((u8 *)target + sizeof(D_801BBE1C_Struct_Unk50));
        src = (D_801BBE1C_Struct *)((u8 *)src + sizeof(D_801BBE1C_Struct_Unk50));
    }
    func_8019E980();
}

static void func_8019E980(void) {
    s32 flags = 0;

    if (D_801BBE1C->unk68.parts.unk18[0] != 0) {
        flags |= D_801BBE1C_STRUCT_UNK1A_FLAG_1;
    }
    if (D_801BBE1C->unk68.parts.unk18[1] != 0) {
        flags |= D_801BBE1C_STRUCT_UNK1A_FLAG_1;
    }
    if (D_801BBE1C->unk68.parts.unk18[2] != 0) {
        flags |= D_801BBE1C_STRUCT_UNK1A_FLAG_1;
    }
    if (D_801BBE1C->unk68.parts.unk18[3] != 0) {
        flags |= D_801BBE1C_STRUCT_UNK1A_FLAG_8;
    }
    if (D_801BBE1C->unk68.parts.unk18[4] != 0) {
        flags |= D_801BBE1C_STRUCT_UNK1A_FLAG_8;
    }
    if (D_801BBE1C->unk68.parts.unk18[5] != 0) {
        flags |= D_801BBE1C_STRUCT_UNK1A_FLAG_8;
    }
    D_801BBE1C->unk18.bytes[2] = flags;
}

void func_8019E9FC(void) {
    s32 index = D_801BBE20[1];
    s32 value;

    if (index == 0) {
        // The original also tests index 3, one past the end of unk0, so the last test reads unkC.
        for (index = 1; index < FUNC_8019E9FC_COUNT; index++) {
            if (D_801BBE1C->unk0[index] == 0) {
                // The match needs the goto; a break and a second test of index adds instructions.
                goto store;
            }
        }
    } else {
    store:
        // unk0 holds addresses as s32. The match needs the sum in a local, with the offset first.
        value = D_801BBE20[2] + (s32)D_801BBE20;
        D_801BBE1C->unk0[index] = PSX_KUSEG_AS(value, D_801BBE1C->unk0[D_801BBE04->unk43]);
        D_801BBE00->unkF0.fields.unk0.word = index;
        func_8019EF28();
    }
    D_801BBE20 += 3;
}

void func_8019EAA4(void) {
    s32 index = D_801BBE20[1];
    s32 value;

    if (index == 0) {
        // The original also tests index 3, one past the end of unk0, so the last test reads unkC.
        for (index = 1; index < FUNC_8019E9FC_COUNT; index++) {
            if (D_801BBE1C->unk0[index] == 0) {
                // The match needs the goto; a break and a second test of index adds instructions.
                goto store;
            }
        }
    } else {
    store:
        // unk0 holds addresses as s32. The match needs the sum in a local, with the offset first.
        value = PSX_KUSEG(D_801BBE20[2] + (s32)D_801BBE20);
        D_801BBE1C->unk0[index] = value;
        D_801BBE00->unkF0.fields.unk0.word = index;
        func_8019EF28();
    }
    D_801BBE20 += 3;
}

void func_8019EB58(void) {
    s32 index = D_801BBE04->unk4A >> 14;

    if (index == 0) {
        D_801BBE1C->unk0[2] = 0;
        D_801BBE1C->unk0[1] = 0;
    } else {
        D_801BBE1C->unk0[index] = 0;
    }
    D_801BBE20++;
}

void func_8019EBB4(void) {
    s32 value = D_801BBE20[1];

    D_801BBE20++;
    D_801BBE1C->unk12 = value;
}

void func_8019EBD8(void) {
    D_801BBE1C_Struct *entry;
    D_801BBE1C_Struct *current;
    func_8019EBD8_saved saved;
    func_8019EBD8_dst dst;
    s32 *src;
    u8 *list;
    s32 value;
    s32 i;
    s32 index;

    list = D_801BBE2C;
    saved.word = D_801BBE10->unk38 - 1;
    value = list[saved.word];
    if (value == D_801BBE2C_VALUE_FF) { // when this fails, the original still stores entry at the end, unset
        i = 0;
        // Both loops use goto because gcc loads 0xFF only once, before the loop, in a while (1) loop, and copies
        // the test of a while loop to its end.
    find:
        value = list[i];
        if (value != D_801BBE2C_VALUE_FF) {
            i++;
            goto find;
        }
        index = 0;
        entry = D_801BBE08->unk90;
    search:
        if (entry->unk0[0] != 0) {
            entry++;
            index++;
            goto search;
        }
        list[i] = index;
        // unk0 holds addresses as s32. The match needs the offset read into the local before the address is added.
        value = D_801BBE20[1];
        value += (s32)D_801BBE20;
        entry->unk0[0] = PSX_KUSEG_AS(value, D_801BBE1C->unk0[D_801BBE04->unk43]);
        D_801BBE10->unk18++;
        func_80190FB4(index);
        entry->unk50[3].word = D_801BBE1C->unk50[3].word;
        entry->unk50[4].word = D_801BBE1C->unk50[4].word;
        entry->unk50[5].word = D_801BBE1C->unk50[5].word;
        entry->unk50[0].word = D_801BBE1C->unk50[0].word;
        entry->unk50[1].word = D_801BBE1C->unk50[1].word;
        entry->unk50[2].word = D_801BBE1C->unk50[2].word;
        entry->unk18.bytes[0] = D_801BBE1C->unk18.bytes[0];
        entry->unk48 = D_801BBE1C->unk48;
        entry->unk18.bytes[3] = D_801BBE1C->unk18.bytes[3];
        // The match needs i cleared before the pointers are set, and the pointer walks.
        i = 0;
        src = D_801BBE1C->unkB0.words;
        dst.words = entry->unkB0.words;
        for (; i < D_801BBE1C_STRUCT_UNKB0_COUNT; i++) {
            *dst.words++ = *src++;
        }
        current = D_801BBE1C;
        entry->unk14 = current->unk12;
        entry->unk16 = current->unk14;
        // The match needs the cast for an unsigned load; func_801A1928 needs the field to be signed.
        dst.word = (u16)D_801BBE10->unk0;
        D_801BBE10->unk0 = dst.word + 1;
        entry->unk12 = dst.word;
        D_801BBE1C = entry;
        saved.ptr = current;
        value = entry->unk18.bytes[0];
        D_801A2C24[value]();
        func_8019366C();
        D_801BBE1C = saved.ptr;
    }
    D_801BBE00->unkF0.fields.unkC.structPtr = entry;
    D_801BBE20 += 2;
}

void func_8019EDE8(void) {
    func_8019EBD8();
    D_801BBE00->unkF0.fields.unkC.structPtr->unk12 = *D_801BBE20++;
}

void func_8019EE28(void) {
    s32 remaining = D_801BBE10->unk40.parts.unk1;
    s32 i;

    // The match needs the separate countdown; comparing i with the count adds instructions.
    for (i = 0; remaining > 0; i++) {
        remaining--;
        func_8019EBD8();
        D_801BBE00->unkF0.fields.unkC.structPtr->unk18.bytes[3] = D_801BBE10->unk48[i];
        D_801BBE20 -= 2;
    }
    D_801BBE20 += 2;
}

void func_8019EED8(void) {
    D_801BBE1C_Struct *current;
    D_801BBE1C_Struct *previous;

    func_8019EBD8();
    current = D_801BBE00->unkF0.fields.unkC.structPtr;
    previous = current - 1;
    current->unk14 = previous->unk12;
    current->unk16 = previous->unk14;
}

void func_8019EF20(void) {
}

static void func_8019EF28(void) {
    s32 index = D_801BBE00->unkF0.fields.unk0.word;

    D_801BBE1C->unkC[index] = 0;
    D_801BBE1C->unk44[index] = 0;
}

void func_8019EF54(void) {
    D_801BBE1C->unk18.bytes[0] = D_801BBE20[1];
    D_801BBE1C->unkB0.parts.unk0 = D_801BBE20[2];
    D_801A2C24[D_801BBE1C->unk18.bytes[0]]();
    D_801BBE20 += 3;
}

void func_8019EFD4(void) {
    s32 value = D_801BBE20[1]; // the match needs this local reused for the script value and the height difference
    s32 index;
    D_801BBE1C_Struct *target;

    D_801BBE1C->unk18.bytes[0] = value;
    index = D_801BBE20[2];
    D_801BBE1C->unkB0.parts.unk0 = index;
    target = func_801911DC(index);
    if (value == FUNC_8019EFD4_VALUE_3) {
        D_801BBE1C->unk50[5].word =
            func_801923F0(target->unk94.vx, target->unk94.vz, D_801BBE1C->unk94.vx, D_801BBE1C->unk94.vz) << 16;
        D_801BBE1C->unk50[3].word = D_801BBE00->unkF0.fields.unkC.word << 16;
        value = D_801BBE1C->unk94.vy - target->unk94.vy;
        D_801BBE1C->unk50[4].word = value << 16;
    }
    D_801A2C24[D_801BBE1C->unk18.bytes[0]]();
    D_801BBE20 += 3;
}

void func_8019F0DC(void) {
}

void func_8019F0E4(void) {
    func_80191A14(D_801BBE20[1]);
    D_801BBE1C->unk1E = 1;
    D_801BBE20 += 2;
}

void func_8019F138(void) {
    func_8019F0E4();
    D_801BBE1C->unk1C = 0x16;
}

void func_8019F164(void) {
    func_8019F0E4();
    D_801BBE1C->unk1E = 2;
    D_801BBE1C->unkB8[0].word = *D_801BBE20++;
}

void func_8019F1AC(void) {
    func_8019F0E4();
    D_801BBE1C->unk1E = D_801BBE04->unk4A >> 12;
}

void func_8019F1E4(void) {
    func_8019F0E4();
    D_801BBE1C->unk1E = 9;
}

void func_8019F210(void) {
    func_8019F0E4();
    D_801BBE1C->unk1C = 5;
}

void func_8019F23C(void) {
    func_8019F0E4();
    D_801BBE1C->unk1C = 6;
}

void func_8019F268(void) {
    s32 mask = D_801BBE04->unk4A >> 9;
    s32 value = D_801BBE1C->unkDE;

    // The match needs the result in a local; &= on the field gives other registers.
    value &= ~mask;
    D_801BBE1C->unkDE = value;
    D_801BBE20++;
}

void func_8019F2A8(void) {
    s32 value = D_801BBE04->unk4A >> 9;

    if (value & D_801BBE1C_STRUCT_UNKDE_MASK_3) {
        D_801BBE1C->unkDE = value;
    } else {
        D_801BBE1C->unkDE |= value;
    }
    D_801BBE20++;
}

void func_8019F308(void) {
    s32 mask = D_801BBE04->unk4A >> 9;
    s32 value = D_801BBE1C->unkDE;
    s16 *dest;

    // The match needs the result in a local, as in func_8019F268.
    value |= mask;
    D_801BBE1C->unkDE = value;
    // The match needs a pointer to the field; a direct store is moved after the D_801BBE20 update.
    dest = &D_801BBE1C->unkB8[2].half[0];
    *dest = D_801BBE20[1];
    D_801BBE20 += 2;
}

void func_8019F34C(void) {
    D_801BBE1C->unkCA |= D_801BBE1C_STRUCT_UNKCA_FLAG_8000;
    D_801BBE20++;
}

void func_8019F374(void) {
    D_801BBE1C->unkCA &= ~D_801BBE1C_STRUCT_UNKCA_FLAG_8000;
    D_801BBE20++;
}

void func_8019F39C(void) {
    func_801910EC(D_801BBE04->unk42);
    D_801BBE20++;
}

void func_8019F3D8(void) {
    func_801910EC(D_801BBE04->unk42);
    D_801BBE20++;
}

void func_8019F414(void) {
    func_8019114C(D_801BBE04->unk42);
    D_801BBE20++;
}

void func_8019F450(void) {
    D_801BBE1C->unkCA = D_801BBE20[1];
    D_801BBE20 += 2;
}

void func_8019F474(void) {
}

void func_8019F47C(void) {
}

void func_8019F484(void) {
}

void func_8019F48C(void) {
    BattleEffectSlot *slot = D_801BBE10->unk60[D_801BBE1C->unk18.bytes[3]];

    if (!(D_801BBE04->unk4A & D_801BBE04_STRUCT_UNK4A_FLAG_8000)) {
        slot->flags |= BATTLE_SLOT_FLAG_UNK20;
        D_801BBE08->unk7C = func_800BC060(slot, D_801BBE04->unk4C, 4, D_801BBE08->unk7C);
    } else {
        slot->flags &= ~BATTLE_SLOT_FLAG_UNK20;
    }
    D_801BBE20++;
}

void func_8019F538(void) {
    D_801BBE1C_Struct *source = func_801911DC(D_801BBE20[1]);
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
    // The match needs a pointer to the field; a direct load is moved before the D_801BBE20 update.
    dest = &D_801BBE1C->unkCC;
    D_801BBE20 += 2;
    // The match needs the kept top byte in blue, as in func_8019F618.
    blue = *dest & D_801BBE1C_STRUCT_UNKCC_MASK_FF000000;
    *dest = color | blue;
}

void func_8019F618(void) {
    s32 color;
    s32 green;
    s32 blue;

    if (D_801BBE04->unk4A & D_801BBE04_STRUCT_UNK4A_FLAG_8000) {
        color = D_801BBE20[1];
        D_801BBE20 += 2;
        green = color << 8;
        blue = color << 16;
    } else {
        color = D_801BBE20[1];
        green = D_801BBE20[2];
        blue = D_801BBE20[3];
        D_801BBE20 += 4;
        green <<= 8;
        blue <<= 16;
    }
    color = color | green | blue;
    // The match needs the kept top byte in blue; a single expression gives other registers.
    blue = D_801BBE1C->unkCC & D_801BBE1C_STRUCT_UNKCC_MASK_FF000000;
    D_801BBE1C->unkCC = color | blue;
}

void func_8019F6A4(void) {
    D_801BBE1C_Struct *source = func_801911DC(D_801BBE20[1]);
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
    // The match needs a pointer to the field; a direct load is moved before the D_801BBE20 update.
    dest = &D_801BBE1C->unkCC;
    D_801BBE20 += 2;
    // The match needs the kept top byte in blue, as in func_8019F618.
    blue = *dest & D_801BBE1C_STRUCT_UNKCC_MASK_FF000000;
    *dest = color | blue;
}

void func_8019F7C8(void) {
    s32 color;
    s32 green;
    s32 blue;

    color = D_801BBE1C->unk8C.vx;
    if (color > 0xFF) {
        color = 0xFF;
    } else if (color < 0) {
        color = 0;
    }
    green = D_801BBE1C->unk8C.vy;
    if (green > 0xFF) {
        green = 0xFF;
    } else if (green < 0) {
        green = 0;
    }
    blue = D_801BBE1C->unk8C.vz;
    if (blue > 0xFF) {
        blue = 0xFF;
    } else if (blue < 0) {
        blue = 0;
    }
    green <<= 8;
    blue <<= 16;
    color = color | green | blue;
    // The match needs the kept top byte in blue, as in func_8019F618.
    blue = D_801BBE1C->unkCC & D_801BBE1C_STRUCT_UNKCC_MASK_FF000000;
    D_801BBE1C->unkCC = color | blue;
    D_801BBE20++;
}

void func_8019F8A4(void) {
    s32 value = D_801BBE04->unk4A >> 9;

    if (value < 4) {
        value <<= 5;
        value |= D_801BBE1C->unk8C.pad & D_801BBE1C_STRUCT_UNK92_MASK_19F;
        D_801BBE1C->unk8C.pad = value;
        D_801BBE1C->unkCC |= D_801BBE1C_STRUCT_UNKCC_FLAG_2000000;
    } else {
        value = D_801BBE1C->unk8C.pad;
        // The match needs the 16-bit mask; ~0x60 is loaded into a register instead.
        value &= D_801BBE1C_STRUCT_UNK92_MASK_FF9F;
        value |= D_801BBE1C_STRUCT_UNK92_FLAG_20;
        D_801BBE1C->unkCC &= ~D_801BBE1C_STRUCT_UNKCC_FLAG_2000000;
        D_801BBE1C->unk8C.pad = value;
    }
    D_801BBE20++;
}

void func_8019F938(void) {
    s32 value = D_801BBE20[1];
    s32 high;

    D_801BBE20 += 2;
    // The match needs both parts split into locals; a single expression makes gcc load the value too late.
    high = (value & 0x1F0) << 2;
    value &= 0xF;
    D_801BBE1C->unk94.pad = D_801BBE10->unk1C + value + high;
}

void func_8019F980(void) {
    s16 value = D_801BBE20[1];
    // The match needs this second local; shifting value itself fills the delay slot of the first call differently.
    s32 bank = value;
    s32 position;
    s32 offset; // The match needs this reused for the top four bits of unk4A.
    s32 *copy;
    D_801BBE1C_Struct *source;

    func_80191D04(value & 0xFF);
    D_801BBE00->unkF0.fields.unk0.word = D_801BBE00->unkF0.fields.unkC.word;
    // The match needs copy; indexing D_801BCD6C directly loads its address too late.
    copy = D_801BCD6C;
    D_801BBE00->unkF0.pointers.unk8 = (u16 *)&copy[(bank >> 8) * FUNC_8019FD4C_COUNT];
    position = D_801BBE20[2];
    offset = position & 0xFF;
    // The match needs this line before the store to unkC; after it, position gets another register.
    D_801BBE00->unkF0.pointers.unk0 += offset;
    D_801BBE00->unkF0.pointers.unkC = position;
    D_801BBE00->unkF0.pointers.unk8 += offset;
    offset = D_801BBE04->unk4A >> 12;
    switch (offset) {
    case 1:
        D_801BBE00->unkF0.pointers.unk4 = D_801BBE20[3];
        source = func_801911DC(D_801BBE20[4]);
        func_80191EC0(source->unk8C.vx, source->unk8C.vy, source->unk8C.vz);
        D_801BBE20 += 5;
        break;
    case 2:
        D_801BBE00->unkF0.pointers.unk4 = D_801BBE20[3];
        func_80191EC0(D_801BBE1C->unk8C.vx, D_801BBE1C->unk8C.vy, D_801BBE1C->unk8C.vz);
        D_801BBE20 += 4;
        break;
    default:
        D_801BBE00->unkF0.pointers.unk4 = 256;
        func_80191EC0(D_801BBE1C->unk8C.vx, D_801BBE1C->unk8C.vy, D_801BBE1C->unk8C.vz);
        D_801BBE20 += 3;
        break;
    }
}

void func_8019FAF8(void) {
}

void func_8019FB00(void) {
}

void func_8019FB08(void) {
    // The four bytes of the colour are read as one word.
    u32 color = *(u32 *)&D_800E3D10;
    SVECTOR *offset;
    s32 channel;
    s32 red;
    s32 green;
    s32 blue;
    u32 *dest;

    if (D_801BBE04->unk4A >> 9) {
        offset = &D_801BBE1C->unk8C;
    } else {
        offset = &D_801BBE1C->unk94;
    }
    // The match needs channel shared by all three colours; separate expressions give other registers.
    channel = color & 0xFF;
    red = channel - 0x80;
    // The match needs the cast; without it this is a logical shift.
    channel = (s32)(color & 0xFF00) >> 8;
    green = channel - 0x80;
    channel = (color >> 16) & 0xFF;
    blue = channel - 0x80;
    D_801BBE00->unkF0.fields.unk0.word = offset->vx + red;
    D_801BBE00->unkF0.fields.unk4 = offset->vy + green;
    D_801BBE00->unkF0.fields.unk8 = offset->vz + blue;
    func_80192320();
    // The match needs a pointer to the field; a direct store is moved after the D_801BBE20 update.
    dest = &D_801BBE10->unk60[D_801BBE1C->unk18.bytes[3]]->unk028.word;
    *dest = D_801BBE00->unkF0.fields.unkC.word;
    D_801BBE20++;
}

void func_8019FBF0(void) {
    BattleTint *tint;
    s32 level;
    s32 color;
    s32 count;

    D_801BBE00->unkF0.fields.unk0.word = D_801BBE1C->unk94.vx;
    D_801BBE00->unkF0.fields.unk4 = D_801BBE1C->unk94.vy;
    D_801BBE00->unkF0.fields.unk8 = D_801BBE1C->unk94.vz;
    func_80192320();
    color = D_801BBE00->unkF0.fields.unkC.word;
    level = D_801BBE1C->unk8C.vx << 4;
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
    D_801BBE20++;
}

void func_8019FCB8(s32 arg0, s32 *arg1, s16 *arg2) {
    // The match needs these two sums done on integers; indexing arg2 swaps the operands of the add.
    D_801BBE1C->unkB8[0].ptr = (s16 *)(D_801BBE20[1] * sizeof(s16) + (intrptr_t)arg2);
    D_801BBE1C->unkB8[1].ptr = (s16 *)(D_801BBE20[2] * sizeof(s16) + (intrptr_t)arg2);
    // The match needs arg2 reused here; indexing D_801BCD6C directly gives other registers.
    arg2 = (s16 *)D_801BCD6C;
    D_801BBE1C->unkB8[2].ptr = &arg2[D_801BBE20[3]];
    D_801BBE1C->unkB8[3].word = D_801BBE20[4];
    func_80191188(29);
    D_801BBE20 += 5;
}

void func_8019FD44(void) {
}

void func_8019FD4C(s32 arg0, s32 *arg1, s32 *arg2) {
    s16 *operands = D_801BBE20;
    s32 *copy = D_801BCD6C;
    s32 i;

    arg1 += operands[1] * FUNC_8019FD4C_COUNT;
    arg2 += operands[2] * FUNC_8019FD4C_COUNT;
    copy += operands[1] * FUNC_8019FD4C_COUNT;
    // The match needs all three pointers walked; indexing them changes the registers.
    for (i = 0; i < FUNC_8019FD4C_COUNT; i++) {
        s32 value = *arg2++;

        *copy = value;
        *arg1++ = value;
        copy++;
    }
    D_801BBE20 += 3;
}

void func_8019FDB8(void) {
    if (D_801BCCE8 == 0) {
        s32 value = D_801BBE04->unk4A; // The match needs this reused for the rectangle's index.

        if (value & D_801BBE04_STRUCT_UNK4A_FLAG_8000) {
            value = D_801BBE20[1];
            // The match needs the byte offset added first; indexing unk98 swaps the operands.
            func_800BB024(GET_OFFSET(RECT, D_801BBE08->unk98, value * sizeof(RECT)), D_801BBE08->unkB4);
            D_801BBE20 += 2;
        } else if (value & D_801BBE04_STRUCT_UNK4A_FLAG_4000) {
            value = D_801BBE20[1];
            func_800BB024(GET_OFFSET(RECT, D_801BBE08->unk98, value * sizeof(RECT)),
                          // The match needs the pointer added first; GET_OFFSET swaps the operands.
                          (u16 *)((u8 *)D_801BB89C[D_801BBE20[2] & 0x7F] + (D_801BBE20[3] << 12)));
            D_801BBE20 += 4;
        } else if (value & D_801BBE04_STRUCT_UNK4A_FLAG_2000) {
            // The rectangle is stored in the script itself.
            func_800BB024((RECT *)&D_801BBE20[1], D_801BBE08->unkB4);
            D_801BBE20 += 5;
        } else {
            func_801A01D8();
        }
    } else {
        D_801BBE04->unk3E = D_801BBE1C->unkC8;
    }
}

static void func_8019FF04(s32 arg0) {
    func_801A0264(arg0);
}

INCLUDE_ASM("asm/ovl/effect_202/nonmatchings/effect_202", func_8019FF24);

void func_8019FF94(void) {
    D_801BBE20 += 4;
}

void func_8019FFAC(void) {
    D_801BBE20 += 3;
}

void func_8019FFC4(void) {
    func_80191758_arg0 *work;
    func_800BB368_out **vertices; // the match needs the store through a pointer

    if (D_801BBE14->unk30 == 0) {
        D_801BBE00->unkD0.sv.vx = D_801BBE20[1];
        D_801BBE00->unkD0.sv.vy = D_801BBE20[2];
        D_801BBE00->unkD0.sv.vz = D_801BBE20[3];
        D_801BBE00->unkD0.sv.pad = D_801BBE20[4];
        work = D_801BBE08->unk74.blockPtr;
        work->unk0 = NULL;
        work->unk4 = 0;
        work->unk0 = D_801BBE08->unk74.blockPtr->unkEC;
        work->unk8 = D_801BBE08->unk74.blockPtr->unk10EC;
        work->unkC = sizeof(func_80191758_arg0);
        D_801BBE1C->unkB8[3].word = sizeof(func_80191758_arg0);
        func_80191604(work->unkC);
        vertices = &work->unk10.unk04;
        *vertices = D_801BBE08->unk74.structPtr;
        func_80191758(work, &D_801BBE1C->unk94, &D_801BBE1C->unk8C);
    }
    D_801BBE20 += 5;
}

void func_801A00D0(void) {
}

void func_801A00D8(void) {
    s32 value = D_801BBE20[1];

    if (value != -1) {
        func_80191D70(value);
        D_801BBE1C->unk8C.pad = D_801BBE00->unkF0.fields.unkC.word;
        D_801BBE1C->unk9E = D_801BBE00->unkF0.fields.unk8;
        D_801BBE1C->unk94.pad = func_80191DE8(value);
    } else {
        D_801BBE1C->unk8C.pad = 0;
        D_801BBE1C->unk94.pad = 0;
        D_801BBE1C->unk9E = 0;
    }
    D_801BBE20 += 2;
}

void func_801A0180(void) {
    D_801BBE1C->unk8C.pad = D_801BBE20[1];
    D_801BBE1C->unk94.pad = D_801BBE20[2];
    D_801BBE20 += 3;
}

void func_801A01B0(void) {
}

void func_801A01B8(void) {
}

void func_801A01C0(void) {
}

void func_801A01C8(void) {
}

void func_801A01D0(void) {
}

static s32 func_801A01D8(void) {
    s32 result;

    func_80191C40(D_801BBE20[1]);
    result = func_80191B4C(D_801BBE00->unkF0.fields.unk0.rectPtr, D_801BBE00->unkF0.fields.unkC.halfPtr);
    if (result == 0) {
        D_801BBE20 += 2;
    } else {
        D_801BBE04->unk3E = D_801BBE1C->unkC8;
    }
    return result;
}

static s32 func_801A0264(s32 arg0) {
    if (D_801BCCE8 == 0) {
        func_80191D04(D_801BBE20[1]);
        arg0 = func_80191B4C(D_801BBE00->unkF0.fields.unk0.rectPtr, D_801BBE00->unkF0.fields.unkC.halfPtr);
        if (arg0 == 0) {
            D_801BBE20 += 2;
        } else {
            D_801BBE04->unk3E = D_801BBE1C->unkC8;
        }
    } else {
        D_801BBE04->unk3E = D_801BBE1C->unkC8;
    }
    return arg0;
}

void func_801A0304(void) {
    D_801BBFAC_Struct *matrix = func_80191324();
    s32 *src;
    s32 *dst;
    s16 *cell;

    RotMatrix(&D_801BBE1C->unk94, &matrix->mtx);
    // The match needs both translations copied through pointers.
    src = D_801BBFAC[0].mtx.t;
    dst = matrix->mtx.t;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    MulMatrix2(&D_801BBFAC[0].mtx, &matrix->mtx);
    // matrix is one of the slots 1 to 63 of D_801BBFAC, so matrix[2] is another slot of that array.
    // For slots 62 and 63 the original writes past its end. The match needs the store made through
    // a pointer; assigning the element directly lets gcc load D_801BBE20 before the store.
    cell = &matrix[2].mtx.m[1][1];
    *cell = 0;
    D_801BBE20 += 2;
}

void func_801A0388(void) {
    D_801BBFAC_Struct *matrix = func_80191324();
    s32 *last;
    s16 *cell;

    SetRotMatrix(&D_801BBFAC[0].mtx);
    SetTransMatrix(&D_801BBFAC[0].mtx);
    RotTrans(&D_801BBE1C->unk94, (VECTOR *)matrix->mtx.t, &D_801BBE00->unkF0.fields.unk0.word);
    matrix->words[0] = D_801BBFAC[0].words[0];
    matrix->words[1] = D_801BBFAC[0].words[1];
    matrix->words[2] = D_801BBFAC[0].words[2];
    matrix->words[3] = D_801BBFAC[0].words[3];
    // The match needs these two stores made through pointers; assigning the fields directly lets gcc
    // load D_801BBE08 and D_801BBE20 before the stores.
    last = &matrix->words[4];
    *last = D_801BBFAC[0].words[4];
    cell = &matrix->parts.unk12;
    *cell = D_801BBE08->unk2;
    D_801BBE20 += 2;
}

void func_801A045C(void) {
    D_801BBFAC_Struct *matrix = func_80191324();
    // The match needs this read in its own statement, before D_801BBE1C is loaded.
    s32 mode = D_801BBE04->unk4A >> 12;
    s32 *z;
    s16 *cell;

    MulMatrix0(&D_801BBFAC[0].mtx, func_80191440(&D_801BBE1C->unk8C, mode), &matrix->mtx);
    matrix->mtx.t[0] = D_801BBE1C->unk94.vx;
    matrix->mtx.t[1] = D_801BBE1C->unk94.vy;
    // The match needs these two stores made through pointers; assigning the fields directly lets gcc
    // load D_801BBE08 and D_801BBE20 before the stores.
    z = &matrix->mtx.t[2];
    *z = D_801BBE1C->unk94.vz;
    cell = &matrix->parts.unk12;
    *cell = D_801BBE08->unk2;
    D_801BBE20 += 2;
}

void func_801A0514(void) {
    D_801BBFAC_Struct *matrix = func_80191324();
    s16 *cell;

    SetRotMatrix(&D_801BBFAC[0].mtx);
    SetTransMatrix(&D_801BBFAC[0].mtx);
    RotTrans(&D_801BBE1C->unk94, (VECTOR *)matrix->mtx.t, &D_801BBE00->unkF0.fields.unk0.word);
    MulMatrix0(&D_801BBFAC[0].mtx, func_80191440(&D_801BBE1C->unk8C, D_801BBE04->unk4A >> 12), &matrix->mtx);
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801BBE20 before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801BBE20 += 2;
}

void func_801A05C8(void) {
    D_801BBFAC_Struct *matrix = func_80191324();
    D_801BBFAC_Struct *entry = func_801913B4(D_801BBE20[2]);
    D_801BBFAC_Struct *base = D_801BBFAC; // the match needs the address in a local
    s32 *dst;
    s16 *cell;

    RotMatrix(&D_801BBE1C->unk8C, &matrix->mtx);
    MulMatrix(&matrix->mtx, &base->mtx);
    MulMatrix(&matrix->mtx, &entry->mtx);
    // The match needs the translation written through a pointer.
    dst = matrix->mtx.t;
    dst[0] = D_801BBE1C->unk94.vx;
    dst[1] = D_801BBE1C->unk94.vy;
    dst[2] = D_801BBE1C->unk94.vz;
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801BBE20 before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801BBE20 += 3;
}

void func_801A069C(void) {
    D_801BBFAC_Struct *matrix = func_80191324();
    // The match needs this read in its own statement, before D_801BBE1C is loaded.
    s32 mode = D_801BBE04->unk4A >> 12;
    // The rotation is copied a word at a time, which a plain MATRIX has no fields for.
    D_801BBFAC_Struct *rotation = (D_801BBFAC_Struct *)func_80191440(&D_801BBE1C->unk8C, mode);
    s32 *dst;
    s16 *cell;

    matrix->words[0] = rotation->words[0];
    matrix->words[1] = rotation->words[1];
    matrix->words[2] = rotation->words[2];
    matrix->words[3] = rotation->words[3];
    // The match needs these three stores made through pointers; assigning the fields directly lets gcc
    // load D_801BBE1C, D_801BBE08 and D_801BBE20 before the stores.
    dst = &matrix->words[4];
    *dst = rotation->words[4];
    matrix->mtx.t[0] = D_801BBE1C->unk94.vx;
    matrix->mtx.t[1] = D_801BBE1C->unk94.vy;
    dst = &matrix->mtx.t[2];
    *dst = D_801BBE1C->unk94.vz;
    cell = &matrix->parts.unk12;
    *cell = D_801BBE08->unk2;
    D_801BBE20 += 2;
}

void func_801A077C(void) {
    D_801BBFAC_Struct *matrix = func_80191324();
    s16 *cell;

    SetRotMatrix(&D_801BBFAC[0].mtx);
    SetTransMatrix(&D_801BBFAC[0].mtx);
    RotTrans(&D_801BBE1C->unk94, (VECTOR *)matrix->mtx.t, &D_801BBE00->unkF0.fields.unk0.word);
    RotMatrix(&D_801BBE1C->unk8C, &matrix->mtx);
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801BBE20 before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801BBE20 += 2;
}

void func_801A080C(void) {
    D_801BBE20 += 2;
}

void func_801A0824(void) {
    s32 index = D_801BBE20[1];
    D_801BBE1C_Struct *target = func_801911DC(index);
    D_801BBFAC_Struct *matrix = func_80191324();
    func_801A0824_saved saved;
    MATRIX *parent;
    MATRIX *local;

    // func_80191324 works on the entry D_801BBE1C points at, so it is switched to target and back.
    saved.ptr = D_801BBE1C;
    D_801BBE1C = target;
    if (index == 0) {
        parent = &D_801BBFAC[0].mtx;
    } else {
        parent = &func_80191324()->mtx;
    }
    D_801BBE1C = saved.ptr;
    saved.word = D_801BBE20[2];
    local = &matrix->mtx;
    if (saved.word != 0) {
        // The script holds a byte offset into the entry. GET_OFFSET adds the operands in the wrong order for the match.
        local = (MATRIX *)((u8 *)D_801BBE1C + saved.word);
    }
    CompMatrix(parent, local, &matrix->mtx);
    if (D_801BBE04->unk4A & D_801BBE04_STRUCT_UNK4A_FLAG_8000) {
        matrix->parts.unk12 = D_801BBE08->unk2;
    } else {
        matrix->parts.unk12 = 0;
    }
    D_801BBE20 += 3;
}

void func_801A091C(void) {
    D_801BBE1C_Struct *target = func_801911DC(D_801BBE20[1]);
    D_801BBE1C_Struct *entry = D_801BBE1C;
    s16 *cell;
    s32 offset;
    MATRIX *src;
    MATRIX *dst;

    // func_80191324 works on the entry D_801BBE1C points at, so it is switched to target and back.
    D_801BBE1C = target;
    // The match needs both offsets read through a pointer; indexing D_801BBE20 directly lets gcc read
    // them before the stores to D_801BBE1C.
    cell = &D_801BBE20[2];
    offset = *cell;
    if (offset == 0) {
        src = &func_80191324()->mtx;
    } else {
        src = (MATRIX *)((u8 *)target + offset); // the script holds a byte offset into the entry
    }
    D_801BBE1C = entry;
    cell = &D_801BBE20[3];
    offset = *cell;
    if (offset == 0) {
        dst = &func_80191324()->mtx;
    } else {
        dst = (MATRIX *)((u8 *)entry + offset);
    }
    func_801915C0(dst, src);
    D_801BBE20 += 4;
}

void func_801A09D8(void) {
    s32 value = D_801BBE20[1];

    D_801BBE20 += 2;
    D_801BBE1C->unk9C = value;
}

void func_801A09FC(void) {
    D_801BBE1C_Struct *from;
    D_801BBE1C_Struct *to;
    D_801BBFAC_Struct *matrix;
    s16 *cell;

    if (D_801BBE20[1] == 0) {
        from = D_801BBE1C;
    } else {
        from = func_801911DC(D_801BBE20[1]);
    }
    if (D_801BBE20[2] == 0) {
        to = D_801BBE1C;
    } else {
        to = func_801911DC(D_801BBE20[2]);
    }
    matrix = func_80191324();
    func_80192944(&from->unk94, &to->unk94, &matrix->mtx);
    if (D_801BBE04->unk4A & D_801BBE04_STRUCT_UNK4A_FLAG_1000) {
        matrix->mtx.t[0] = to->unk94.vx;
        matrix->mtx.t[1] = to->unk94.vy;
        matrix->mtx.t[2] = to->unk94.vz;
    } else {
        matrix->mtx.t[0] = from->unk94.vx;
        matrix->mtx.t[1] = from->unk94.vy;
        matrix->mtx.t[2] = from->unk94.vz;
    }
    CompMatrix(&D_801BBFAC[0].mtx, &matrix->mtx, &matrix->mtx);
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801BBE20 before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801BBE20 += 3;
}

void func_801A0B40(void) {
    MATRIX *base = &D_801BBF6C.mtx;
    MATRIX *local = &D_801BBE00->unk20.mtx;
    D_801BBFAC_Struct *result = D_801BC9EC;
    VECTOR *vec;

    result += D_801BBE20[1];
    RotMatrix(&D_801BBE1C->unk8C, local);
    // The match needs these three calls wrapped in a do { } while (0).
    do {
        MulMatrix0(base, local, &result->mtx);
        SetRotMatrix(base);
        SetTransMatrix(base);
    } while (0);
    vec = (VECTOR *)result->mtx.t;
    RotTrans(&D_801BBE1C->unk94, vec, &D_801BBE00->unkF0.vec.vx);
    // The match needs unk12 reached through vec, so the distance between the two is taken from the struct.
    *(s16 *)((u8 *)vec + (u32)&((D_801BBFAC_Struct *)0)->parts.unk12 - (u32)((D_801BBFAC_Struct *)0)->mtx.t) = 0;
    D_801BBE20 += 2;
}

void func_801A0C1C(void) {
    D_801BBFAC_Struct *matrix = func_80191324();
    D_801BBFAC_Struct *base = D_801BC9EC;
    s16 *cell;

    // The match needs the index added in its own statement; indexing the array
    // directly makes gcc load the index before the address.
    base += D_801BBE20[1];
    SetRotMatrix(&base->mtx);
    SetTransMatrix(&base->mtx);
    RotTrans(&D_801BBE1C->unk94, (VECTOR *)matrix->mtx.t, &D_801BBE00->unkF0.fields.unk0.word);
    MulMatrix0(&base->mtx, func_80191440(&D_801BBE1C->unk8C, D_801BBE04->unk4A >> 12), &matrix->mtx);
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801BBE20 before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801BBE20 += 3;
}

void func_801A0CE8(void) {
}

void func_801A0CF0(void) {
}

void func_801A0CF8(void) {
}

void func_801A0D00(void) {
    s32 x = D_801BBE20[1];
    s32 y = D_801BBE20[2];
    s32 z = D_801BBE20[3];
    s32 baseX = D_801BBF5C.vx;
    s32 baseY = D_801BBF5C.vy;
    s32 baseZ;
    D_801BBE1C_Struct *entry = D_801BBE1C;

    // The match needs the first two D_801BBF5C fields read before the first store and vz after it.
    entry->unk50[0].word = (x - baseX) << 16;
    baseZ = D_801BBF5C.vz;
    entry->unk50[1].word = (y - baseY) << 16;
    entry->unk50[2].word = (z - baseZ) << 16;
    func_8019366C();
    D_801BBE20 += 4;
}

#ifdef NON_MATCHING
void func_801A0D88(void) {
    D_801BBE1C_Struct *entry = D_801BBE1C;
    D_801BBE1C_Struct *parent;
    // gte_ldtr copies whole registers, so the halfwords are widened here first.
    s32 x;
    s32 y;
    s32 z;

    D_801BBE1C = func_801911DC(D_801BBE20[1]);
    parent = func_801911DC(D_801BBE1C->unk9C);
    SetRotMatrix(func_80191440(&parent->unk8C, D_801BBE20[2]));
    x = parent->unk94.vx;
    y = parent->unk94.vy;
    z = parent->unk94.vz;
    gte_ldtr(x, y, z);
    RotTrans(&D_801BBE1C->unk94, &D_801BBE00->unkF0.vec, &D_801BBE00->unkF0.vec.pad);
    entry->unk50[3].word = D_801BBE00->unkF0.vec.vx << 16;
    D_801BBE1C = entry;
    entry->unk50[4].word = D_801BBE00->unkF0.vec.vy << 16;
    entry->unk50[5].word = D_801BBE00->unkF0.vec.vz << 16;
    D_801A2C24[entry->unk18.bytes[0]]();
    D_801BBE20 += 3;
}
#else
INCLUDE_ASM("asm/ovl/effect_202/nonmatchings/effect_202", func_801A0D88);
#endif

void func_801A0EA4(void) {
    D_801BBE1C_Struct *target;
    BattleEffectSlot *slot;
    struct EffectAttachment *attach;
    func_801A0EA4_parent parent;
    D_801BBFAC_Struct *matrix;
    s16 *cell;
    s32 offset;
    s32 joint;
    s32 length;
    s32 scale;
    s32 value; // the match needs this local reused for the top bits of unk4A and the table index

    if (D_801BBE04->unk4A & D_801BBE04_STRUCT_UNK4A_FLAG_400) {
        slot = D_801BBE10->unk60[D_801BBE1C->unk18.bytes[3]];
        attach = &slot->unk060;
        parent.mtx = &slot->mtx;
    } else {
        target = func_801911DC(D_801BBE20[1]);
        parent.block = target->unkB8[1].unkBCPtr;
        if (parent.block == NULL) {
            goto skip; // Putting the code at skip here and returning breaks the match.
        }
        attach = (struct EffectAttachment *)&parent.block->unk10; // the block ends before unk00C, which isn't read here
        parent.mtx = NULL;
    }
    if (D_801BBE04->unk4A & D_801BBE04_STRUCT_UNK4A_FLAG_800) {
        offset = D_801BBE20[2];
        // The match needs this read through a pointer; indexing D_801BBE20 lets gcc move it after the update.
        cell = &D_801BBE20[3];
        length = *cell;
        D_801BBE20 += 4;
        joint = offset & 0xFF;
        offset = (u16)offset >> 8;
        scale = length << 4;
    } else {
        offset = 0;
        scale = 4096;
        joint = D_801BBE1C->unk8C.vx;
        D_801BBE20 += 2;
    }
    if (parent.mtx == NULL) {
        parent.view = &((func_801A0EA4_view *)D_801BBE00)->unk60;
        // The match needs the same local for this source and the matrix written below, which is why it is cast.
        matrix = (D_801BBFAC_Struct *)D_801BC96C;
        parent.view->unk0.words[0] = matrix->words[0];
        parent.view->unk0.words[1] = matrix->words[1];
        parent.view->unk0.words[2] = matrix->words[2];
        parent.view->unk0.words[3] = matrix->words[3];
        // The match needs the last word stored through a cast; storing to words[4] lets gcc load D_801BBE1C first.
        *(s32 *)&parent.view->unk0.mtx.m[2][2] = matrix->words[4];
        parent.view->unk0.mtx.t[0] = D_801BBE1C->unk94.vx;
        parent.view->unk0.mtx.t[1] = D_801BBE1C->unk94.vy;
        parent.view->unk0.mtx.t[2] = D_801BBE1C->unk94.vz;
        parent.view->unk20.vx = target->unk8C.vx << 4;
        parent.view->unk20.vy = target->unk8C.vy << 4;
        parent.view->unk20.vz = target->unk8C.vz << 4;
        ScaleMatrix(parent.mtx, &parent.view->unk20);
    }
    func_800BC420(attach);
    parent.mtx = func_80192454(attach, joint, scale, parent.mtx);
    value = D_801BBE04->unk4A >> 12;
    switch (value) {
    case 2:
        if (offset == 0) {
            matrix = func_80191324();
        } else {
            // The match needs the pointer added first; GET_OFFSET swaps the operands.
            matrix = (D_801BBFAC_Struct *)((u8 *)D_801BBE1C + offset);
        }
        func_801915C0(&matrix->mtx, parent.mtx);
        matrix->mtx.t[0] = D_801BBE00->unkF0.vec.vx;
        matrix->mtx.t[1] = D_801BBE00->unkF0.vec.vy;
        matrix->mtx.t[2] = D_801BBE00->unkF0.vec.vz;
        break;
    case 1:
        matrix = func_80191324();
        func_801915C0(&matrix->mtx, parent.mtx);
        matrix->mtx.t[0] = D_801BBE00->unkF0.vec.vx;
        matrix->mtx.t[1] = D_801BBE00->unkF0.vec.vy;
        matrix->mtx.t[2] = D_801BBE00->unkF0.vec.vz;
        CompMatrix(&D_801BBFAC[0].mtx, &matrix->mtx, &matrix->mtx);
        matrix->parts.unk12 = 0;
        break;
    default:
        D_801BBE1C->unk50[3].word = D_801BBE00->unkF0.vec.vx << 16;
        D_801BBE1C->unk50[4].word = D_801BBE00->unkF0.vec.vy << 16;
        D_801BBE1C->unk50[5].word = D_801BBE00->unkF0.vec.vz << 16;
        value = D_801BBE1C->unk18.bytes[0];
        D_801A2C24[value]();
        break;
    }
    return;

skip:
    if (D_801BBE04->unk4A & D_801BBE04_STRUCT_UNK4A_FLAG_800) {
        D_801BBE20 += 4;
    } else {
        D_801BBE20 += 2;
    }
}

void func_801A1214(void) {
}

void func_801A121C(void) {
}

void func_801A1224(void) {
    D_801BBE1C->unkB8[1].ptr = NULL;
    D_801BBE1C->unkCC &= 0x2FFFFFF;
    D_801BBE1C->unkD8 = func_801916FC(D_801BBE20[1]);
    func_80191188(1);
    D_801BBE20 += 2;
}

void func_801A12A0(void) {
    func_801A1224();
    D_801BBE1C->unk1C = 2;
}

void func_801A12CC(void) {
    s16 *dest;

    func_801A1224();
    D_801BBE1C->unk1C = 9;
    // The match needs a pointer to the field; a direct store is moved after the D_801BBE20 update.
    dest = &D_801BBE1C->unkB8[2].half[1];
    *dest = *D_801BBE20++;
}

void func_801A1314(void) {
    D_801BBE1C->unkCC = (D_801BBE1C->unkCC & D_801BBE1C_STRUCT_UNKCC_FLAG_2000000) | 0x808080;
    D_801BBE1C->unkD8 = func_801916FC(D_801BBE20[2]);
    D_801BBE1C->unkB8[0].word = D_801BBE20[3] << 4;
    D_801BBE1C->unkB8[1].ptr = NULL;
    func_80191188(D_801BBE20[1]);
    D_801BBE20 += 4;
}

void func_801A13AC(void) {
    D_801BBE1C->unkB8[1].ptr = NULL;
    D_801BBE1C->unkCC &= 0x2FFFFFF;
    D_801BBE1C->unkD8 = func_801916FC(D_801BBE20[1]);
    func_80191188(D_801BBE04->unk4A >> 9);
    D_801BBE20 += 2;
}

void func_801A1434(void) {
    D_801BBE1C->unkB8[1].ptr = D_801BBE20 + 1;
    D_801BBE20 += 4;
}

void func_801A1458(void) {
}

#ifdef NON_MATCHING
void func_801A1460(void) {
    struct EffectAttachment_unk00C *state;

    switch (D_801BBE04->unk4A >> 9) {
    case 0:
        func_800C2AB0(D_801BBE10->unk60[D_801BBE1C->unk18.bytes[3]], D_801BBE20[1]);
        D_801BBE20 += 2;
        break;
    case 2:
        state = &D_801BBE10->unk60[D_801BBE1C->unk18.bytes[3]]->unk060.unk00C;
        if (state->unk6 == state->unk7) {
            D_801BBE20 = GET_OFFSET(s16, D_801BBE20, D_801BBE20[1]);
        } else {
            D_801BBE20 += 2;
        }
        break;
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_202/nonmatchings/effect_202", func_801A1460);
#endif

void func_801A1550(void) {
}

void func_801A1558(void) {
    D_801BBE1C_Struct *temp;

    D_801BBE1C->unkB8[0].word = D_801BBE20[1];
    func_80191188(2);
    temp = D_801BBE1C;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801BBE20 += 2;
}

void func_801A15C0(void) {
    func_801A1558();
    D_801BBE1C->unk1C = 3;
}

void func_801A15EC(void) {
    D_801BBE1C_Struct *temp;

    D_801BBE1C->unkB8[0].word = D_801BBE20[1];
    func_8019114C(D_801BBE04->unk42);
    temp = D_801BBE1C;
    temp->unk1C = 11;
    temp->unkCC = 0x40000000;
    D_801BBE20 += 2;
}

void func_801A1664(void) {
    s32 index = D_801BBE20[1];
    D_801BBE1C_Struct *source;
    D_801BBE1C_Struct *entry;
    s32 value;

    D_801BBE1C->unkB8[0].word = index;
    source = func_801911DC(index);
    func_8019114C(D_801BBE04->unk42);
    entry = D_801BBE1C;
    entry->unk1C = 4;
    entry->unkCC = (entry->unkCC & D_801BBE1C_STRUCT_UNKCC_FLAG_2000000) | D_801BBE1C_STRUCT_UNKCC_FLAG_20000000;
    value = source->unk8C.vy;
    D_801BBE1C->unkB8[1].word = func_80191674(value);
    D_801BBE1C->unkB8[2].word = func_80191674(value);
    D_801BBE1C->unkB8[3].word = func_80191674(value);
    D_801BBE20 += 2;
}

void func_801A172C(void) {
    s32 red;
    s32 green;
    s32 blue;

    D_801BBE1C->unkB8[0].word = D_801BBE20[1];
    red = D_801BBE20[2];
    green = D_801BBE20[3] << 8;
    blue = D_801BBE20[4] << 16;
    D_801BBE1C->unkB8[1].word = red | green | blue;
    red = D_801BBE20[5];
    green = D_801BBE20[6] << 8;
    blue = D_801BBE20[7] << 16;
    D_801BBE1C->unkB8[2].word = red | green | blue;
    D_801BBE1C->unkCC = (D_801BBE1C->unkCC & D_801BBE1C_STRUCT_UNKCC_FLAG_2000000) |
                        D_801BBE1C_STRUCT_UNKCC_FLAG_8000000 | D_801BBE1C_STRUCT_UNKCC_FLAG_10000000 |
                        D_801BBE1C_STRUCT_UNKCC_FLAG_20000000;
    D_801BBE1C->unk1C = 26;
    D_801BBE1C->unk18.bytes[0] = 0;
    func_8019114C(D_801BBE04->unk42);
    D_801BBE20 += 8;
}

void func_801A17F8(void) {
}

void func_801A1800(void) {
    s32 value = D_801BBE20[1];

    if (value == -1) {
        value = 0;
    }
    D_801BBE1C->unkE1 = value;
    D_801BBE20 += 2;
}

void func_801A1840(void) {
    SetFarColor(D_801BBE1C->unk8C.vx, D_801BBE1C->unk8C.vy, D_801BBE1C->unk8C.vz);
    SetFogNear(D_801BBE1C->unk94.vx, D_801BBE1C->unk94.vy);
    D_801BBE20++;
}

void func_801A18A8(void) {
    SetFarColor(D_801BBE1C->unk8C.vx, D_801BBE1C->unk8C.vy, D_801BBE1C->unk8C.vz);
    SetFogFar(D_801BBE1C->unk94.vx, D_801BBE1C->unk94.vy);
    D_801BBE20++;
}

#ifdef NON_MATCHING
void func_801A1910(void) {
    D_801BBE20 += 2;
}
#else
INCLUDE_ASM("asm/ovl/effect_202/nonmatchings/effect_202", func_801A1910);
#endif

void func_801A1928(void) {
    s32 i;
    // The match needs value, word and dst to be reused for the unrelated steps below.
    s32 value;
    s32 *word;
    s32 *dst;
    s32 (*unkD8)[2];
    s32 (*unk120)[2];
    BattleEffectSlot *slot;

    word = &D_801BBE18->unk8.word;
    *word = 0x80000000;
    D_801BBE08->unk74.ptr = D_801BBE08->unk70;
    word = (s32 *)D_801BB89C[1];
    value = word[7];
    D_801BBE1C = D_801BBE08->unk90 = (D_801BBE1C_Struct *)((u8 *)word + value);
    dst = (s32 *)D_801BBEAC;
    word = (s32 *)D_801BBE2C;
    value = -1;
    // Both byte lists are filled a word at a time. The match needs i to count bytes.
    for (i = 0; i < D_801BBEAC_COUNT; i += sizeof(s32)) {
        *(s32 *)((u8 *)word + i) = *(s32 *)((u8 *)dst + i) = value;
    }
    D_801BBE2C[0] = 0;
    D_801BBE10->unk18 = 1;
    // unk40 and unk14 are cleared through word because a direct store doesn't match.
    word = &D_801BBE10->unk40.word;
    *word = 0;
    D_801BBE10->unk0 = -0x8000;
    D_801BBE10->unk2 = 0;
    D_801BBE10->unk1A = 0;
    D_801BBE18->unkC.word = 0x04000080;
    D_801BBE10->unk38 = 8;
    word = &D_801BBE10->unk14.word;
    *word = 0;
    D_801BBE10->unk3A = 0;
    D_801BCCE8 = 0;
    D_801BCCE9 = 0xFF;
    D_801BBE04->unk45 = 0;
    D_801BBE08->unkA2 = 0;
    D_801BBE10->unk168[2] = 0;
    D_801BBE10->unk168[1] = 0;
    D_801BBE10->unk168[0] = 0;
    // Indexing word here makes the compiler clear the array backwards.
    word = (s32 *)D_801BC7AC;
    for (i = 0; i < D_801BC7AC_COUNT / 2; i++) {
        *word++ = 0;
    }
    // Indexing D_801BBE1C or walking it with a struct pointer doesn't match.
    word = D_801BBE1C->unk0;
    for (i = 0; i < D_801BBE10->unk38; i++) {
        *word = 0;
        word += sizeof(D_801BBE1C_Struct) / sizeof(s32);
    }
    func_80190FB4(0);
    D_801BBE1C->unk12 = 0;
    func_801A1D88();
    // The match needs word for unk84 here, so its entries are indexed by hand.
    word = D_801BBE10->unk84[0].words;
    unkD8 = D_801BBE10->unkD8;
    unk120 = D_801BBE10->unk120;
    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        slot = &D_800EF2D0[i];
        D_801BBE10->unk60[i] = slot;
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
    D_801BBE1C->unk0[0] = (s32)D_801BBE08->unk94;
}

static void func_801A1B54(void) {
    D_801BBE18->unk0 = 1;
    func_801A1928();
}

void func_801A1B80(void) {
    func_801A1B80_value value;
    D_801BBE1C_Struct *entry;
    s32 *word;
    s32 i;

    if (D_801BBE08->unkD0 < D_801BBE08->unkD1) {
        value.ptr = D_801BBE20;
        entry = D_801BBE1C;
        D_801BBE08->unkD0++;
        func_801A1928();
        D_801BBE20 = value.ptr;
        D_801BBE1C = entry;
        // The match needs the pointer stepped here; indexing it moves the load.
        value.word = *++value.ptr;
        // The offset is in bytes.
        D_801BBE20 = (s16 *)((u8 *)D_801BBE20 + value.word);
        D_801BBE04->unk44 = 0;
        D_801BBE04->unk3E = 0;
    } else {
        // The byte list is filled a word at a time. Indexing word here makes the compiler fill it backwards.
        word = (s32 *)D_801BBE2C;
        value.word = -1;
        for (i = 0; i < D_801BBE2C_COUNT / 4; i++) {
            *word++ = value.word;
        }
        // unk8 is cleared through word because a direct store doesn't match.
        word = &D_801BBE18->unk8.word;
        *word = 0;
        D_801BBE20 = NULL;
        D_801BBE1C->unk0[0] = D_801BBE1C->unk0[1] = D_801BBE1C->unk0[2] = 0;
        D_801BBE04->unk3E = -1;
        D_801BBE10->unk18 = 0;
        D_801BBE10->unk1A = 4;
    }
}

void func_801A1C90(void) {
    s32 count = D_801BBE10->unk1A;

    if (count > 0) {
        D_801BBE10->unk1A = count - 1;
        return;
    }
    func_801A1D68();
    if (D_801BBE08->unk70 != NULL) {
        D_801BBE08->unk74.ptr = NULL;
        D_801BBE08->unk70 = NULL;
    }
}

void func_801A1CF4(void) {
    if (D_801BBE08->unkD0 >= D_801BBE08->unkD1) {
        // The offset is in bytes.
        D_801BBE20 = (s16 *)((u8 *)D_801BBE20 + D_801BBE20[1]);
    } else {
        D_801BBE08->unkD0++;
        func_801A1D88();
        D_801BBE20 += 2;
    }
}

static void func_801A1D68(void) {
    s32 *unk8 = &D_801BBE18->unk8.word; // a D_801BBE18_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801BBE18->unk0 = 0;
    D_801BBE10->unk1A = 0;
}

static void func_801A1D88(void) {
    EffectAnimSet *animSet;
    EffectAnim *anim;
    func_801A1D88_result result;
    BattleEffectSlot *entry;
    SubEntry *part;
    s16 *dest;
    s32 i;
    s32 count;
    s32 seen;
    s32 value; // The match needs this reused for the byte offset and the bit.

    value = D_801BBE08->unkD0;
    animSet = D_801BBE08->unkC0;
    value *= sizeof(EffectAnim);
    anim = animSet->anims;
    anim = GET_OFFSET(EffectAnim, anim, value);
    D_801BBE08->unkCC = anim;
    result.anim = anim;
    D_801BBE10->unk44 = animSet->slot;
    D_801BBE10->unk48[0] = animSet->anims->parts->half[0].unk0;
    for (i = 0, entry = D_800EF2D0, dest = D_801BBE10->unk4E; i < D_800EF2D0_COUNT; entry++, dest++, i++) {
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
            D_801BBE10->unk48[count] = result.word;
            seen |= value;
            D_801BBE10->unkCC[result.word] = count;
            count++;
        }
    }
    D_801BBE1C->unk18.bytes[3] = D_801BBE10->unk48[0];
    D_801BBE10->unk40.parts.unk1 = count;
}

// The match needs the gotos here. With loops, gcc loads the globals' addresses before the loop, and with the code
// after run_script nested in its if, that code isn't placed at the end.
static void func_801A1E94(void) {
    s32 value; // The match needs this reused for the list entry, the wait and the script halfword.
    s32 script;

    D_801BBE04->unk3E = 0;
    D_801BBE04->unk4C = D_801BBE04->unk38;
    D_801BBE04->unk44 = 0;
next_entry:
    value = D_801BBE2C[D_801BBE04->unk44];
    if (value == D_801BBE2C_VALUE_FF) {
        return;
    }
    if (D_801BBE04->unk45 == 0 || value & D_801BBE2C_FLAG_80) {
        D_801BBE04->unk42 = value & ~D_801BBE2C_FLAG_80;
        // The match needs the byte offset added first; indexing swaps the operands.
        D_801BBE1C = GET_OFFSET(D_801BBE1C_Struct, D_801BBE08->unk90,
                                D_801BBE04->unk42 * sizeof(D_801BBE1C_Struct));
        D_801BBE04->unk43 = 0;
        do {
            // unk0 holds addresses as s32.
            script = D_801BBE1C->unk0[D_801BBE04->unk43];
            D_801BBE20 = (s16 *)script;
            if (PSX_IS_PTR(script)) {
                goto run_script;
            }
        script_done:
            D_801BBE04->unk43++;
        } while (D_801BBE04->unk43 < D_801BBE1C_STRUCT_UNK0_COUNT);
    }
    D_801BBE04->unk44++;
    goto next_entry;

run_script:
    value = D_801BBE1C->unkC[D_801BBE04->unk43];
    if (value > 0) {
        value -= D_801BBE1C->unkC8;
        D_801BBE1C->unkC[D_801BBE04->unk43] = value;
    } else {
    loop:
        value = *D_801BBE20;
        D_801BBE04->unk4A = value;
        // The match needs the mask in its own statement.
        value &= D_801BBE04_STRUCT_UNK4A_MASK_1FF;
        D_801A2FB4[value]();
        if (D_801BBE04->unk3E == 0) {
            goto loop;
        }
        value = D_801BBE04->unk3E - D_801BBE1C->unkC8;
        D_801BBE1C->unkC[D_801BBE04->unk43] += value;
        D_801BBE04->unk3E = 0;
        D_801BBE1C->unk0[D_801BBE04->unk43] = (s32)D_801BBE20;
    }
    goto script_done;
}

void func_801A208C(void) {
    D_801BBE04->unk3E = (D_801BBE04->unk4A >> 9) << 7;
    D_801BBE20++;
}

static void func_801A20B8(void) {
    s32 i;
    s32 value; // The match needs this reused for unk42 and unk12.
    u16 *entry;

    if (D_801BBE04->unk43 == 0) {
        D_801BBE1C->unk0[0] = 0;
        D_801BBE1C->unk0[1] = 0;
        D_801BBE1C->unk0[2] = 0;
        // The first two halfwords of unkC are cleared as one packed word.
        *(s32 *)D_801BBE1C->unkC = 0;
        value = D_801BBE04->unk42;
        func_80191030(value);
        func_801910EC(value);
        D_801BBE20 = NULL;
        D_801BBE10->unk18--;
        D_801BBE04->unk3E = D_801BBE1C->unkC8;
        D_801BBE04->unk44--;
        value = D_801BBE1C->unk12;
        // The match needs the entries read as unsigned through a pointer walk; indexing the array doesn't match.
        entry = (u16 *)D_801BC7AC;
        for (i = 0; i < D_801BC7AC_COUNT; i++, entry++) {
            if (value == *entry) {
                *entry = 0;
                return;
            }
        }
    } else {
        D_801BBE20 = NULL;
        D_801BBE04->unk3E = -0x8000;
    }
}

void func_801A21B4(void) {
    if (func_801911DC(D_801BBE20[1]) == D_801BBE08->unk90) {
        func_801A20B8();
    } else {
        D_801BBE04->unk3E = 0x80;
    }
}

void func_801A2218(void) {
}

void func_801A2220(void) {
    if (D_801BBE08->unk0 & D_801BBE08_STRUCT_UNK0_FLAG_8000) {
        D_801BBE20 += 2;
    } else {
        // The offset is in bytes.
        D_801BBE20 = (s16 *)((u8 *)D_801BBE20 + D_801BBE20[1]);
    }
}

void func_801A2278(void) {
    if (D_801BBE08->unk0 & D_801BBE08_STRUCT_UNK0_FLAG_8000) {
        // The offset is in bytes.
        D_801BBE20 = (s16 *)((u8 *)D_801BBE20 + D_801BBE20[1]);
    } else {
        D_801BBE20 += 2;
    }
}

void func_801A22D0(void) {
    D_801BBE20 += 2;
}

void func_801A22E8(void) {
    if (D_801BBE08->unk0 & D_801BBE08_STRUCT_UNK0_FLAG_2000) {
        D_801BBE20 += 2;
    } else {
        // The offset is in bytes.
        D_801BBE20 = (s16 *)((u8 *)D_801BBE20 + D_801BBE20[1]);
    }
}

void func_801A2340(void) {
    s32 value = func_801916CC(D_801BBE20[1]) * D_801BBE1C->unkC8;

    D_801BBE20 += 2;
    if (value != 0) {
        D_801BBE04->unk3E = value;
    }
}

void func_801A23B4(void) {
    s32 value = D_801BBE20[1];

    value *= D_801BBE10->unkCC[D_801BBE1C->unk18.bytes[3]];
    D_801BBE20 += 2;
    D_801BBE04->unk3E = value << 7;
}

void func_801A2404(void) {
    D_801BBE00->unkF0.fields.unk0.word = D_801BBE1C->unkB8[3].word;
    func_80191638();
    D_801BBE20++;
}

// The match needs the gotos here. With loops, gcc loads the globals' addresses before the loop, and with the code
// after run_script nested in its if, that code isn't placed at the end.
static void func_801A2448(void) {
    s32 value; // The match needs this reused for the list entry, the wait and the script halfword.
    s32 script;

    D_801BBE04->unk3E = 0;
    D_801BBE04->unk44 = 0;
next_entry:
    value = D_801BBE2C[D_801BBE04->unk44];
    if (value == D_801BBE2C_VALUE_FF) {
        return;
    }
    if (D_801BBE04->unk45 == 0 || value & D_801BBE2C_FLAG_80) {
        D_801BBE04->unk42 = value & ~D_801BBE2C_FLAG_80;
        // The match needs the byte offset added first; indexing swaps the operands.
        D_801BBE1C = GET_OFFSET(D_801BBE1C_Struct, D_801BBE08->unk90,
                                D_801BBE04->unk42 * sizeof(D_801BBE1C_Struct));
        D_801BBE04->unk43 = 0;
        do {
            // unk0 holds addresses as s32.
            script = D_801BBE1C->unk0[D_801BBE04->unk43];
            D_801BBE20 = (s16 *)PSX_KUSEG_ADDR(script);
            if (PSX_IS_KUSEG(script)) {
                goto run_script;
            }
        script_done:
            D_801BBE04->unk43++;
        } while (D_801BBE04->unk43 < D_801BBE1C_STRUCT_UNK0_COUNT);
    }
    D_801BBE04->unk44++;
    goto next_entry;

run_script:
    value = D_801BBE1C->unkC[D_801BBE04->unk43];
    if (value > 0) {
        value -= D_801BBE1C->unkC8;
        D_801BBE1C->unkC[D_801BBE04->unk43] = value;
    } else {
    loop:
        value = *D_801BBE20;
        D_801BBE04->unk4A = value;
        // The match needs the mask in its own statement.
        value &= D_801BBE04_STRUCT_UNK4A_MASK_1FF;
        D_801A2FB4[value]();
        if (D_801BBE04->unk3E == 0) {
            goto loop;
        }
        value = D_801BBE04->unk3E - D_801BBE1C->unkC8;
        D_801BBE1C->unkC[D_801BBE04->unk43] += value;
        D_801BBE04->unk3E = 0;
        D_801BBE1C->unk0[D_801BBE04->unk43] = PSX_KUSEG_AS((s32)D_801BBE20, D_801BBE1C->unk0[D_801BBE04->unk43]);
    }
    goto script_done;
}

void func_801A2638(void) {
    D_801BBE08->unkA0 = 0x23E;
}
