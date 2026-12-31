/**
 * @file effect_223.c
 * @brief Meteor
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
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "effect/effect_223.h"
#include "cd.h"
#include "snd_init.h"
#include "btl_transition.h"
#include "effect.h"
#include "battle/bc_object17.h"
#include "battle/bc_object2.h"
#include "effect/gte_func_801934CC.h"
#include "peripherals/vibration.h"
#include "battle/bc_object14.h"

// The match needs one local for both the entry and the list of parts.
typedef union {
    D_801BFD94_Struct *entry;
    SubEntry *parts;
} func_801A57A0_source;

typedef struct {
    /** 0x00 */ u8 pad0[0x60];
    /** 0x60 */ s32 unk60;
    /** 0x64 */ s32 unk64;
    /** 0x68 */ u8 pad68[0x18];
    /** 0x80 */ s32 unk80;
    /** 0x84 */ s32 unk84;
    /** 0x88 */ u8 pad88[0x8];
    /** 0x90 */ s32 unk90;
    /** 0x94 */ s32 unk94;
} func_801A5588_scratch;

#define FUNC_801A5588_CODE_FT4 0x2E000000
#define FUNC_801A5588_MASK_3C0 0x3C0
#define FUNC_801A5588_FLAG_100 0x100
#define FUNC_801A5588_TPAGE_FLAG_100 0x100
#define D_801BFD98_VALUE_7654 0x7654
#define D_801BFDA4_FLAG_80 0x80
#define D_801BFDA4_VALUE_FF 0xFF
#define D_801BFE24_VALUE_FF 0xFF
#define D_801BFE24_FLAG_80 0x80
#define FUNC_801A11DC_VALUE_FFF0 0xFFF0
#define FUNC_801A11DC_FLAG_4000 0x4000
#define FUNC_801A11DC_MASK_3FFF 0x3FFF
#define FUNC_801A11DC_MASK_3 0x3
#define FUNC_801A1440_COUNT 6
#define FUNC_801A17B8_FLAG_8000 0x8000
#define FUNC_801A17B8_MASK_7F00 0x7F00
#define FUNC_801A17B8_MASK_FF 0xFF
#define FUNC_801A17B8_MASK_2FFFFFF 0x2FFFFFF
#define FUNC_801A17B8_VALUE_2C000000 0x2C000000
#define FUNC_801A18F0_COUNT 12
#define FUNC_801A1C64_FLAG_8000 0x8000
#define FUNC_801A247C_MAX 10000
#define FUNC_801A3540_COUNT 6
#define FUNC_801A4E64_MASK_FFF 0xFFF
#define FUNC_801A5334_COUNT 0xFFF
#define FUNC_801A75AC_SIZE 20
#define FUNC_801A88A4_COUNT 4
#define FUNC_801A8968_COUNT 4
#define FUNC_801A8F04_COUNT 3
#define FUNC_801A9054_SIZE 16
#define FUNC_801A9BDC_VALUE_8 8
#define FUNC_801A9D04_COUNT 3
#define FUNC_801AA16C_FLAG_8000 0x8000
#define FUNC_801AA16C_MASK_7FFF 0x7FFF
#define FUNC_801AA210_FLAG_20 0x20
#define FUNC_801AA210_FLAG_80 0x80
#define FUNC_801AA210_MASK_1F 0x1F
#define FUNC_801AA210_MASK_7F 0x7F
#define FUNC_801AA210_MASK_7FFF 0x7FFF
#define FUNC_801AA210_VALUE_363 363
#define FUNC_801AA210_VALUE_FF 0xFF
#define FUNC_801AACB4_MASK_3FFF 0x3FFF
#define FUNC_801AB088_COUNT 6
#define FUNC_801AB088_MASK_F 0xF
#define FUNC_801AB088_OFFSET 10
#define FUNC_801ABDD4_VALUE_61 0x61
#define FUNC_801ABED0_OUTER_COUNT 2
#define FUNC_801ABED0_INNER_COUNT 3
#define FUNC_801ACA40_COUNT 4
#define FUNC_801AD018_VALUE_3 3
#define FUNC_801ADD90_COUNT 128

typedef struct {
    /** 0x000 */ D_801BFD78_Struct unk0;
    /** 0x100 */ D_801BFD7C_Struct unk100;
    /** 0x150 */ u8 pad150[0x30];
} func_801A0184_scratch;

/**
 * func_801A1440, func_801A2F20, func_801A7438, func_801A766C and func_801A77DC lay the end of
 * D_801BFD78_Struct out differently: their matrix at 0xE0 overlaps both unkD0 and unkF0, and at 0xC0 the matrix
 * of the first and the scale vector of the last two overlap unkD0, so no field of the shared struct can hold them.
 */
typedef struct {
    /** 0x00 */ u8 pad0[0xC0];
    /** 0xC0 */ D_801BFD78_Struct_Unk20 unkC0[2];
} func_801A77DC_view;

/**
 * func_801A22E8 keeps four vectors in a row from 0xD0. The first two cover the memory where D_801BFD78_Struct has the
 * matrix unkD0, and the last two that of unkF0.
 */
typedef struct {
    /** 0x00 */ u8 pad0[0xD0];
    /** 0xD0 */ VECTOR unkD0[4];
} func_801A22E8_view;

/**
 * func_801A247C keeps three vectors in a row from 0xD0, the last one in unkF0. The first two cover the memory
 * where D_801BFD78_Struct has the matrix unkD0.
 */
typedef struct {
    /** 0x00 */ u8 pad0[0xD0];
    /** 0xD0 */ VECTOR unkD0[3];
} func_801A247C_view;

typedef union {
    struct {
        /** 0x00 */ u8 pad0[0xD4];
        /** 0xD4 */ VECTOR unkD4;
    } vector;
    struct {
        /** 0x00 */ u8 pad0[0xE0];
        /** 0xE0 */ D_801BFF24_Struct unkE0;
    } matrix;
} func_801A2E54_view;

// func_801A3540 copies six words in a row from 0xB0, where D_801BFD94_Struct has both unkB0 and unkB8.
typedef struct {
    /** 0x00 */ u8 pad0[0xB0];
    /** 0xB0 */ s32 unkB0[FUNC_801A3540_COUNT];
} func_801A3540_entry;

// func_801A3540 keeps six words in a row from 0x30, where D_801BFD78_Struct has the end of unk20, unk40 and unk44.
typedef struct {
    /** 0x00 */ u8 pad0[0x30];
    /** 0x30 */ s32 unk30[FUNC_801A3540_COUNT];
} func_801A3540_scratch;

// The match needs one local for both the graphics buffer and the matrix copied from; with two, the registers differ.
typedef union {
    BattleGfx *gfx;
    MATRIX *matrix;
} func_801A0BAC_src;

typedef struct {
    /** 0x0 */ u16 unk0[3];
    /** 0x6 */ u16 unk6;
    /** 0x8 */ u16 unk8;
    /** 0xA */ u16 unkA;
    /** 0xC */ u16 unkC;
    /** 0xE */ u16 unkE;
} func_801A4E64_triangle;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
} func_801A4E64_quad;

// The match needs one local for both the compared value and the address of D_801BFF24; with two, the last
// address is loaded into another register.
typedef union {
    s32 word;
    D_801BFF24_Struct *matrix;
} func_801A1324_value;

// The match needs one local for both the list searched and the entry returned; with two, the list's address is
// loaded into another register.
typedef union {
    u8 *list;
    D_801BFF24_Struct *matrix;
} func_801A13B4_value;

// The match needs one local for both the word copied to and the matrix built there afterwards.
typedef union {
    s32 *words;
    MATRIX *mtx;
} func_801A1440_matrix;

// The match needs one local for the words cleared at the start and the file read after them.
typedef union {
    s32 *words;
    D_801BF814_Struct *file;
} func_801A0234_word;

// The match needs one local for both the file read and the matrix copied to; with two, the registers differ.
typedef union {
    D_801BF814_Struct *file;
    D_801C08E4_Struct *matrix;
} func_801A0234_data;

// The match needs one local for both the index passed in and the pointer returned.
typedef union {
    s32 word;
    u8 *ptr;
} func_801A0B44_result;

typedef union {
    D_801BFD94_Struct *ptr;
    s32 word;
} func_801AE9C4_saved;

// The match needs one local for both the list index and the saved D_801BFD94; with two, gcc merges the saved
// pointer with the local it is copied from.
typedef union {
    D_801BFD94_Struct *ptr;
    s32 word;
} func_801ACC1C_saved;

// The match needs one local for both the copy's destination and the old value of the counter; with two, the
// copy's pointers swap registers.
typedef union {
    s32 *words;
    s32 word;
} func_801ACC1C_dst;

// The match needs one local for both the picked entry and the first byte of each of its parts.
typedef union {
    EffectAnim *anim;
    s32 word;
} func_801AFE40_result;

// The match needs one local for the saved D_801BFD98, the script's byte offset and the fill value; with separate
// ones, the registers differ.
typedef union {
    s16 *ptr;
    s32 word;
} func_801AFC38_value;

// The match needs one local for both the table entry and the script pointer.
typedef union {
    D_801B0C30_Struct *entry;
    s16 *ptr;
} func_801AB088_src;

// The match needs one local for the unk50 entry, the script pointer and the compared value; with separate ones,
// the registers differ.
typedef union {
    D_801BFD94_Struct_Unk50 *entry;
    s16 *ptr;
    s32 word;
} func_801AA7E4_limit;

typedef struct {
    /** 0x00 */ D_801BFF24_Struct unk0;
    /** 0x20 */ VECTOR unk20;
} func_801AF044_view_Unk60;

// func_801AF044 builds a matrix at 0x60 and a scale vector at 0x80, where D_801BFD78_Struct has unk64 and unk6C.
typedef struct {
    /** 0x00 */ u8 pad0[0x60];
    /** 0x60 */ func_801AF044_view_Unk60 unk60;
} func_801AF044_view;

// The match needs one local for the block read from unkB8, the matrix built in D_801BFD78 and the matrix passed on.
typedef union {
    D_801BFD94_Struct_UnkBC_Struct *block;
    func_801AF044_view_Unk60 *view;
    MATRIX *mtx;
} func_801AF044_parent;

// The match needs one local for both the script pointer and the copy's destination, and one for both the entry
// and the copy's source; with separate ones, the registers differ.
typedef union {
    s16 *ptr;
    u16 *halfPtr;
    D_801BFD80_Struct_Unk9C *entry;
} func_801A39A8_ptr;

// The match needs one local for the file, the counter and the vectors written; separate ones change the registers.
typedef union {
    D_801BF814_Struct *file;
    s32 word;
    SVECTOR *vector;
} func_801A9EC0_value;

// The match needs one local for both the entry and the script pointer.
typedef union {
    D_801BFD94_Struct *entry;
    s16 *args;
} func_801A9EC0_source;

// A POLY_GT4 between two texture window commands, all in one packet.
typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ POLY_GT4 unk8;
    /** 0x3C */ u32 unk3C;
    /** 0x40 */ s32 unk40;
} func_801A3D14_prim;

// func_801A3D14 fills most of the scratch block with its own values. D_801BFD78_Struct has pointers of other
// types at 0x30, 0x40, 0x60, 0x68 and 0x90 and a matrix across 0xE0, so its fields can't hold them.
typedef struct {
    /** 0x00 */ u8 pad0[0x20];
    /** 0x20 */ s32 unk20;
    /** 0x24 */ s32 unk24;
    /** 0x28 */ s32 unk28;
    /** 0x2C */ s32 unk2C;
    /** 0x30 */ s32 unk30;
    /** 0x34 */ s32 unk34;
    /** 0x38 */ s32 unk38;
    /** 0x3C */ s32 unk3C;
    /** 0x40 */ s32 *unk40;
    /** 0x44 */ u8 pad44[0xC];
    /** 0x50 */ s32 unk50;
    /** 0x54 */ s32 unk54;
    /** 0x58 */ u32 unk58;
    /** 0x5C */ s32 unk5C;
    /** 0x60 */ func_801A3D14_prim *unk60;
    /** 0x64 */ s32 unk64;
    /** 0x68 */ s32 unk68;
    /** 0x6C */ s32 unk6C;
    /** 0x70 */ s32 unk70;
    /** 0x74 */ s32 unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ s32 unk7C;
    /** 0x80 */ u8 pad80[0x4];
    /** 0x84 */ s32 unk84;
    /** 0x88 */ s32 unk88;
    /** 0x8C */ s32 unk8C;
    /** 0x90 */ s32 unk90;
    /** 0x94 */ s32 unk94;
    /** 0x98 */ s32 unk98;
    /** 0x9C */ s32 unk9C;
    /** 0xA0 */ union {
        s32 words[3];
        s16 half[6];
    } unkA0;
    /** 0xAC */ u16 unkAC;
    /** 0xAE */ u8 padAE[0x2];
    /** 0xB0 */ s16 unkB0;
    /** 0xB2 */ s16 unkB2;
    /** 0xB4 */ s16 unkB4;
    /** 0xB6 */ s16 unkB6;
    /** 0xB8 */ s16 unkB8;
    /** 0xBA */ s16 unkBA;
    /** 0xBC */ s32 unkBC;
    /** 0xC0 */ SVECTOR unkC0;
    /** 0xC8 */ u8 padC8[0x18];
    /** 0xE0 */ s32 *unkE0;
    /** 0xE4 */ s32 unkE4;
    /** 0xE8 */ u8 padE8[0x8];
    /** 0xF0 */ union {
        s32 word;
        D_801BFD80_Struct_Unk9C *structPtr;
    } unkF0;
    /** 0xF4 */ s32 unkF4;
    /** 0xF8 */ s32 unkF8;
    /** 0xFC */ s32 unkFC;
} func_801A3D14_scratch;

// The match needs one local for both the depth and the ordering table entry it picks.
typedef union {
    s32 word;
    u32 *ptr;
} func_801A3D14_sum;

// The match needs one local for the step, the compared texture coordinate and the packet.
typedef union {
    s32 word;
    func_801A3D14_prim *prim;
} func_801A3D14_value;

#define FUNC_801A3D14_FLAG_10 0x10
#define FUNC_801A3D14_FLAG_1 0x1
#define FUNC_801A3D14_CODE 0x3C000000
#define FUNC_801A3D14_DEPTHS_SIZE 0x200 // bytes in each of the two buffers of depths

#define FUNC_801A5DCC_UNK90_FLAG_10 0x10
#define FUNC_801A5DCC_CLIP_MASK 0x46
#define D_801B0908_COUNT 60
#define D_801B09F8_COUNT 20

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
} func_801A5DCC_mesh; /* 0x24 */

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ union {
        s32 word;
        struct {
            /** 0x0 */ u16 unk0;
            /** 0x2 */ u16 unk2;
        } half;
    } unk4;
} func_801A5DCC_vertex;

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
    /** 0x68 */ func_801A5DCC_mesh *unk68;
    /** 0x6C */ void *unk6C;
    /** 0x70 */ s32 unk70;
    /** 0x74 */ SVECTOR *unk74;
    /** 0x78 */ SVECTOR *unk78;
    /** 0x7C */ func_801A5DCC_vertex *unk7C;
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
} func_801A5DCC_view;

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
} func_801A5DCC_part; /* 0x4 */

typedef struct {
    /** 0x00 */ u32 unk0[3];
    /** 0x0C */ u16 unkC[3];
    /** 0x12 */ u8 pad12[2];
} func_801A684C_record; /* 0x14 */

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
} func_801A684C_prim; /* 0x24 */

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4[4];
    /** 0x0C */ u16 unkC[4];
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
} func_801A6FF0_record; /* 0x18 */

typedef struct {
    /** 0x00 */ u32 unk0[4];
    /** 0x10 */ u16 unk10[4];
    /** 0x18 */ u16 unk18[4];
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
} func_801A71D4_record; /* 0x24 */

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
} func_801A7A70_record; /* 0x14 */

typedef struct {
    /** 0x00 */ u8 pad0[0xE0];
    /** 0xE0 */ union {
        SVECTOR corners[4];
        s32 depths[2];
    } unkE0;
} func_801A7A70_view;

extern void (*D_801B0908[D_801B0908_COUNT])(void);
extern u8 D_801B09F8[D_801B09F8_COUNT];

typedef struct {
    /** 0x0 */ u32 unk0;
    /** 0x4 */ u16 unk4[3];
    /** 0xA */ u8 padA[2];
} func_801A66B8_record; /* 0xC */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ s32 unk18;
} func_801A66B8_prim; /* 0x1C */

typedef struct {
    /** 0x00 */ u32 unk0[3];
    /** 0x0C */ u16 unkC[3];
    /** 0x12 */ u16 unk12[3];
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
} func_801A6BE4_record; /* 0x1C */

typedef struct {
    /** 0x00 */ u32 unk0[4];
    /** 0x10 */ u16 unk10[4];
} func_801A6E10_record; /* 0x18 */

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
} func_801A6E10_prim; /* 0x2C */

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4[3];
    /** 0x0A */ u16 unkA[3];
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
} func_801A6A10_record; /* 0x14 */

static void func_801A008C(EffectAnimSet *arg0);
static void func_801A00DC(void);
static void func_801A00F0(void);
static void func_801A0120(void);
static void func_801A0184(void);
static void func_801A0214(void);
static void func_801A0234(void);
static void func_801A0500(void);
static void func_801A0608(void);
static u8 *func_801A0B44(s32 arg0);
s32 func_801A0BAC(func_800B2A84_Node *arg0);
static void func_801A0E70(void);
static void func_801A0F3C(void);
static void func_801A1938(u16 *arg0, s32 arg1, s32 arg2);
void func_801A17B8(s32 arg0);
static void func_801A19C4(u16 *arg0, s32 arg1);
static void func_801A19E4(s32 arg0);
static void func_801A1AA8(s32 arg0);
void func_801A1BC4(s32 arg0);
static void func_801A1C64(s32 arg0, s32 arg1, s32 arg2);
static void func_801A15C0(MATRIX *arg0, MATRIX *arg1);
static void *func_801A1604(s32 arg0);
static void func_801A1638(void);
static void func_801A1B14(s32 arg0);
static s32 func_801A1B8C(s32 arg0);
static void func_801A20C4(void);
static s32 func_801A2194(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
RECT *func_801A18C4(void);
static s32 func_801A18F0(RECT *arg0, u16 *arg1);
void func_801A0FB4(s32 arg0);
static void func_801A1030(s32 arg0);
void func_801A114C(s32 arg0);
D_801BFD94_Struct *func_801A11DC(s32 arg0);
static D_801BFF24_Struct *func_801A1324(void);
static D_801BFF24_Struct *func_801A13B4(s32 arg0);
MATRIX *func_801A1440(SVECTOR *arg0, s32 arg1);
s32 func_801A1674(s32 arg0);
s32 func_801A16CC(s32 arg0);
static s32 *func_801A16FC(s32 arg0);
D_801BFD94_Struct_UnkD0 *func_801A1768(s32 arg0);
MATRIX *func_801A21F8(struct EffectAttachment *arg0, s32 arg1, s32 arg2, MATRIX *arg3);
s32 func_801A247C(VECTOR *arg0, MATRIX *arg1);
static s32 func_801A26E8(SVECTOR *arg0, SVECTOR *arg1, MATRIX *arg2);
static void func_801A299C(void);
static void func_801A2A48(void);
static void func_801A2CE8(void);
void func_801A2F20(SVECTOR *arg0, SVECTOR *arg1, s32 arg2, s32 arg3);
static void func_801A321C(void);
void func_801A4BAC(void);
void func_801A91B0(void);
void func_801A5DCC(s16 *arg0);
void func_801A7438(u32 arg0);
void func_801A7A70(void);
static void func_801AA3D8(s32 arg0);
static s32 func_801AE378(void);
static s32 func_801AE404(s32 arg0);
void func_801A9C88(s32 arg0, s32 arg1);
static void func_801AC9C4(void);
void func_801ACC1C(void);
static void func_801ACF6C(void);
void func_801AD128(void);
void func_801AF3C4(void);
void func_801AF610(void);
void func_801AF9E0(void);
static void func_801AFE40(void);
static void func_801AFE20(void);
static void func_801AFF4C(void);
static void func_801B0170(void);
static void func_801AFC0C(void);
static void func_801B0500(void);
static void func_801B06F0(void);

void func_800B8FE4(s32 arg0); // bc_object10.h declares battle's own func_801A0000, which clashes with this file's
void func_800B9048(s32 a0); // bc_object10.h clashes here in the same way
void func_800B7D20(s32 arg0); // bc_object10.h clashes here in the same way

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801BF814_Struct *data; // the match needs one local for both addresses

    func_80026CF0();
    data = &D_801B1170;
    D_801BF814[0] = data;
    data = &D_801C14E4;
    D_801BF814[1] = data;
    func_801A008C(arg0);
    func_801B06F0();
    func_801AFC0C();
    func_800B2A00(&D_801BF804, &D_801BF7F4, sizeof(D_801BF7F4), 1);
    func_800B2A84(&D_801BF804, func_801A0BAC);
    return &D_801BF804;
}

static void func_801A008C(EffectAnimSet *arg0) {
    func_801A0184();
    D_801BFD80->unkC0 = arg0;
    D_801BFD80->unkBC = 0;
    func_801A00DC();
    func_801A0234();
    func_801A0214();
}

static void func_801A00DC(void) {
    D_801BFD80->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

static void func_801A0120(void) {
    if (D_801BFD80->unk0 & D_801BFD80_STRUCT_UNK0_FLAG_8000) {
        ResetCallback();
        PadInit(0);
        ResetGraph(0);
        InitGeom();
        srand(1);
    }
    func_801A0234();
}

static void func_801A0184(void) {
    func_801A0184_scratch *scratch = func_800B3698(sizeof(func_801A0184_scratch));
    D_801BFD7C_Struct *entry;

    D_801BFD78 = scratch->unk100.unk0.unk0 = &scratch->unk0;
    entry = &scratch->unk100;
    D_801BFD7C = entry->unk0.unk4 = entry;
    D_801BFD80 = entry->unk0.unk8 = D_801B0890.unk8;
    D_801BFD84 = entry->unk0.unkC = D_801B0890.unkC;
    D_801BFD88 = entry->unk0.unk10 = D_801B0890.unk10;
    D_801BFD8C = entry->unk0.unk14 = D_801B0890.unk14;
    D_801BFD90 = entry->unk0.unk18 = D_801B0890.unk18;
}

static void func_801A0214(void) {
    func_800B36B8(0x180);
}

static void func_801A0234(void) {
    func_801A0234_word word;
    func_801A0234_data data;
    D_801C08E4_Struct *matrix;
    EffectAnim *anim;
    s16 *half;
    s32 i;

    func_801A0F3C();
    word.words = D_801BFEA4.words;
    for (i = 0; i < D_801BFEA4_WORDS_COUNT; i++) {
        *word.words++ = 0;
    }
    // The match needs unk30 cleared through locals; direct stores don't match.
    word.words = D_801BFD80->unk30.words;
    *word.words = 0;
    half = &D_801BFD80->unk30.sv.vz;
    *half = 0;
    D_801BFD80->unk2 = 512;
    D_801BFD80->unk84 = PSX_RAM(u8, 0x803F4000);
    D_801BFD80->unk8C = 0x4000;
    D_801BFD7C->unk40.half = 0;
    D_801BFD88->unk1C = 0x3814;
    data.file = D_801BF814[0];
    // The match needs the pointer added first in these three; GET_OFFSET swaps the operands.
    D_801BFD80->unk94 = (s16 *)((u8 *)data.file + data.file->unk4);
    D_801BFD80->unkC4 = (s32 *)((u8 *)data.file + data.file->unk10);
    D_801BFD80->unkC8 = (s32 *)((u8 *)data.file + data.file->unk18);
    word.file = &D_801B0750;
    // The match needs the first offset read through words; as unk0 the registers change.
    D_801BFD80->unk98 = GET_OFFSET(D_801BFD80_Struct_Unk9C, word.file, word.words[0]);
    D_801BFD80->unk9C = GET_OFFSET(D_801BFD80_Struct_Unk9C, word.file, word.file->unk4);
    D_801BFD80->unkA4 = GET_OFFSET(s8, word.file, word.file->unk8);
    D_801BFD80->unkA8 = GET_OFFSET(u8, word.file, word.file->unkC);
    D_801BFD80->unkAC = GET_OFFSET(u8, word.file, word.file->unk10);
    D_801BFD80->unkB0 = GET_OFFSET(u8, word.file, word.file->unk18);
    D_801BFED4.vx = 256;
    D_801BFED4.vy = 768;
    D_801BFED4.vz = 0;
    D_801BFEC4.vy = 512;
    D_801BFEC4.vz = 0x4000;
    matrix = D_801C08E4;
    D_801BFD78->unkF0.fields.unk0.word = 0;
    D_801BFD78->unkF0.fields.unk4 = 0;
    RotMatrix(&D_801BFD78->unkF0.sv, &matrix->mtx);
    data.matrix = matrix + 1;
    matrix->mtx.t[0] = matrix->mtx.t[1] = matrix->mtx.t[2] = 0;
    for (i = 0; i < D_801C08E4_COUNT - 1; i++) {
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
    D_801BFD80->unk74.ptr = D_801BFD80->unk70 = PSX_RAM(u8, 0x80400000);
    if (D_801BFD80->unk0 & D_801BFD80_STRUCT_UNK0_FLAG_400) {
        D_801BFD8C->unk10 = PSX_RAM(u8, 0x80300000);
        D_801BFD8C->unk14 = 0x4000;
        D_801BFD80->unk78 = PSX_RAM(u8, 0x80380000);
        D_801BFD80->unk80 = 0x20000;
        D_801BFD80->unk84 = PSX_RAM(u8, 0x80310000);
        D_801BFD80->unk8C = 0x4000;
    }
    D_801BFD90->unk0 = D_801BFD90->unk6 = 0;
    D_801BFD90->unk8.half[0] = 0;
    // The first four bytes of each list are filled as one word.
    *(s32 *)D_801BFE24 = -1;
    *(s32 *)D_801BFDA4 = -1;
    anim = D_801BFD80->unkC0->anims;
    D_801BFD80->unkD0 = 0;
    D_801BFD80->unkD1 = anim->unk011;
    D_801C0C60 = 0;
    D_801C0C61 = 0xFF;
}

static void func_801A0500(void) {
    if (D_801BFD80->unk0 & D_801BFD80_STRUCT_UNK0_FLAG_8000) {
        SetGeomOffset(160, 112);
        SetGeomScreen(D_801BFD80->unk2);
        SetGraphDebug(0);
        SetDefDrawEnv(&D_801C0A64[0], 0, 0, 320, 224);
        SetDefDrawEnv(&D_801C0A64[1], 320, 0, 320, 224);
        SetDefDispEnv(&D_801C0B24[0], 320, 0, 320, 224);
        SetDefDispEnv(&D_801C0B24[1], 0, 0, 320, 224);
        D_801C0A64[0].isbg = D_801C0A64[1].isbg = 1;
        D_801C0B24[0].screen.y = D_801C0B24[1].screen.y = 8;
        D_801C0B24[0].screen.h = D_801C0B24[1].screen.h = 224;
    }
}

s32 func_801A0600(void) {
    return 0;
}

static void func_801A0608(void) {
    s32 flags; // the match needs one local for both the tested bit and the word read after it

    flags = D_801BFD80->unk4C & D_801BFD80_STRUCT_UNK4C_FLAG_10;
    if (flags) {
        flags = D_801BFD80->unk40;
        if (flags & D_801BFD80_STRUCT_UNK40_FLAG_8000) {
            D_801BFED4.vy += 32;
        }
        if (flags & D_801BFD80_STRUCT_UNK40_FLAG_2000) {
            D_801BFED4.vy -= 32;
        }
        if (flags & D_801BFD80_STRUCT_UNK40_FLAG_1000) {
            D_801BFED4.vx -= 32;
        }
        if (flags & D_801BFD80_STRUCT_UNK40_FLAG_4000) {
            D_801BFED4.vx += 32;
        }
        if (flags & D_801BFD80_STRUCT_UNK40_FLAG_4) {
            D_801BFED4.vz -= 32;
        }
        if (flags & D_801BFD80_STRUCT_UNK40_FLAG_8) {
            D_801BFED4.vz += 32;
        }
        if (flags & D_801BFD80_STRUCT_UNK40_FLAG_1) {
            D_801BFEC4.vz -= 32;
        }
        if (flags & D_801BFD80_STRUCT_UNK40_FLAG_2) {
            D_801BFEC4.vz += 32;
        }
    }
    flags = D_801BFD80->unk4C & D_801BFD80_STRUCT_UNK4C_FLAG_40;
    if (flags) {
        flags = D_801BFD80->unk40;
        if (flags & D_801BFD80_STRUCT_UNK40_FLAG_8000) {
            D_801BFEC4.vx -= 256;
        }
        if (flags & D_801BFD80_STRUCT_UNK40_FLAG_2000) {
            D_801BFEC4.vx += 256;
        }
        if (flags & D_801BFD80_STRUCT_UNK40_FLAG_1000) {
            D_801BFEC4.vy -= 256;
        }
        if (flags & D_801BFD80_STRUCT_UNK40_FLAG_4000) {
            D_801BFEC4.vy += 256;
        }
        if (flags & D_801BFD80_STRUCT_UNK40_FLAG_1) {
            D_801BFEC4.vz -= 256;
        }
        if (flags & D_801BFD80_STRUCT_UNK40_FLAG_2) {
            D_801BFEC4.vz += 256;
        }
        if (flags & D_801BFD80_STRUCT_UNK40_FLAG_4) {
            D_801BFEC4.vz -= 16;
        }
        if (flags & D_801BFD80_STRUCT_UNK40_FLAG_8) {
            D_801BFEC4.vz += 16;
        }
    }
}

s32 func_801A0850(void) {
    return D_801BFD80->unk61 & D_801BFD80_STRUCT_UNK61_FLAG_1;
}

void func_801A0868(void) {
    // unkC4 starts with a table of byte offsets from its own start, so it is read as both types.
    u8 *sequence = (u8 *)D_801BFD80->unkC4;
    s32 *entry = &D_801BFD80->unkC4[D_801BFD7C->unk4A >> 9];

    // The match needs the offset added in its own statement, not inside the call.
    sequence += *entry;
    func_800C4764(sequence, D_801BFD98[1], 0x80);
    D_801BFD98 += 2;
}

void func_801A08D8(void) {
    if (D_801C0C60 == 0) {
        u8 *bank = func_801A0B44((D_801BFD7C->unk4A >> 9) & 0xF);
        u8 *done = &D_801BFD80->unkA3;

        if (D_801BFD7C->unk4A & D_801BFD7C_STRUCT_UNK4A_FLAG_8000) {
            D_800F1B7C = 0;
        }
        func_800C49A8(bank, done);
        D_801BFD98++;
    } else {
        D_801BFD7C->unk3E = D_801BFD94->unkC8;
    }
}

void func_801A098C(void) {
    if (D_801BFD80->unkA3 == 0) {
        D_801BFD7C->unk3E = D_801BFD94->unkC8;
    } else {
        D_801BFD98++;
    }
}

void func_801A09DC(void) {
    func_800C4A00(0x80, 1, D_801BFD7C->unk4A >> 9);
    D_801BFD98++;
}

void func_801A0A20(void) {
    s32 value = D_801BFD7C->unk4A;

    // The match needs the local assigned twice; otherwise gcc makes the shift unsigned.
    value >>= 9;
    sndCmd21(0, value & 0xF);
    D_801BFD98++;
}

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

void func_801A0A74(void) {
    s32 value = D_801BFD98[1];

    if (D_801BFD7C->unk4A & D_801BFD7C_STRUCT_UNK4A_FLAG_8000) {
        sndCmdC1(0, value, 0);
    } else {
        func_8009B0F8(value);
    }
    D_801BFD98 += 2;
}

void func_801A0AD8(void) {
    if (D_801BFD7C->unk4A & D_801BFD7C_STRUCT_UNK4A_FLAG_8000) {
        sndDisableReverb(2);
        sndDisableReverb(3);
    } else {
        sndEnableReverb(2);
        sndEnableReverb(3);
    }
    D_801BFD98++;
}

static u8 *func_801A0B44(s32 arg0) {
    func_801A0B44_result result;
    u8 *ptr; // The match needs one pointer for all three steps, which is why it is cast.
    s32 *table;
    s32 value; // The match needs this reused for the index and the table entry.

    result.word = arg0;
    ptr = &D_801BFD80->unkB0[result.word];
    value = *ptr;
    if (value != D_801BFD80_STRUCT_UNKB0_VALUE_FF) {
        ptr = (u8 *)D_801BF814[value];
        table = (s32 *)(ptr + ((D_801BF814_Struct *)ptr)->unk18);
        ptr = (u8 *)&table[result.word];
        value = *(s32 *)ptr;
        result.ptr = GET_OFFSET(u8, table, value);
    } else {
        result.ptr = D_801BFD80->unkB8;
    }
    return result.ptr;
}

s32 func_801A0BAC(func_800B2A84_Node *arg0) {
    D_801BFD7C_Struct *entry;
    func_801A0BAC_src src;
    MATRIX *dst;
    s32 word0;
    s32 word1;
    s32 word2;
    s32 word3;
    s32 word4;
    s32 word5;
    s32 word6;
    s32 word7;

    func_801A0184();
    D_801BFD7C->unk40.bytes[1] = ++D_801BFD80->unk30.sv.vy & 1;
    rand();
    if (D_801BFD80->unk0 & D_801BFD80_STRUCT_UNK0_FLAG_400) {
        src.gfx = D_800FA5E8;
        D_801BFD8C->unk2C = &src.gfx->unk0000[3];
        D_801BFD8C->unk24 = 0;
    }
    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        D_801BFD80->unk30.bytes[5] = -1;
    } else {
        D_801BFD80->unk30.bytes[5] = 0;
    }
    D_801BFD7C->unk40.bytes[0] = D_801BFD7C->unk40.bytes[1];
    entry = D_801BFD7C;
    src.gfx = D_800FA5E8;
    entry->unk38 = src.gfx->ot;
    src.matrix = &D_800F02C8;
    dst = &D_801BFF24[0].mtx;
    /**
     * The matrix is copied a word at a time, which its fields don't allow. The match also needs t written through
     * a cast; storing to it directly lets gcc load D_801BFD80 before the last stores.
     */
    *(u32 *)&dst->m[0][0] = word0 = *(u32 *)&src.matrix->m[0][0];
    *(u32 *)&dst->m[0][2] = word1 = *(u32 *)&src.matrix->m[0][2];
    *(u32 *)&dst->m[1][1] = word2 = *(u32 *)&src.matrix->m[1][1];
    *(u32 *)&dst->m[2][0] = word3 = *(u32 *)&src.matrix->m[2][0];
    // The match needs the cast for an unsigned load; it clears unk12 of D_801BFF24_Struct.
    *(u32 *)&dst->m[2][2] = word4 = (u16)src.matrix->m[2][2];
    *(u32 *)&dst->t[0] = word5 = src.matrix->t[0];
    *(u32 *)&dst->t[1] = word6 = src.matrix->t[1];
    *(u32 *)&dst->t[2] = word7 = src.matrix->t[2];
    dst = &D_801BFEE4.mtx;
    *(u32 *)&dst->m[0][0] = word0;
    *(u32 *)&dst->m[0][2] = word1;
    *(u32 *)&dst->m[1][1] = word2;
    *(u32 *)&dst->m[2][0] = word3;
    *(u32 *)&dst->m[2][2] = word4;
    *(u32 *)&dst->t[0] = word5;
    *(u32 *)&dst->t[1] = word6;
    *(u32 *)&dst->t[2] = word7;
    D_801BFD80->unk7C = D_800FA5F0;
    D_801BFD80->unkD8.ptr = D_801BFD80->unkD4 + entry->unk40.bytes[1] * D_801BFD80->unkDC;
    D_801BFD80->unk88 = D_801BFD80->unk84 + entry->unk40.bytes[0] * D_801BFD80->unk8C;
    if (D_801BFD80->unk0 & D_801BFD80_STRUCT_UNK0_FLAG_8000) {
        ClearOTagR(entry->unk38, 4096);
        if (D_801BFD80->unk0 & D_801BFD80_STRUCT_UNK0_FLAG_8000) {
            func_801A0608();
        }
    }
    D_801BFD80->unkD2 = 0;
    if (D_801BFD80->unk30.bytes[5] == 0) {
        func_801AFF4C();
        func_801A321C();
        func_801B0500();
    }
    D_801BFD7C->unk46 = D_801BFD8C->unk4 = 0;
    func_801A91B0();
    SetGeomScreen(D_800FA500);
    D_800FA5F0 = D_801BFD80->unk7C | D_800FA5F0_FLAG_80000000;
    func_801A0214();
    return !(D_801BFD90->unk8.half[1] & D_801BFD90_STRUCT_UNKA_FLAG_8000) * 2;
}

static void func_801A0E50(void) {
    func_801A0214();
}

static void func_801A0E70(void) {
    s32 *ptr = D_801B0864;
    s32 i;

    // The match needs the pointer walks; indexing the array makes gcc load D_801BFD78 before the second loop.
    for (i = 0; i < D_801B0864_COUNT; i++, ptr++) {
        if (*ptr == D_801BFD78->unkF0.fields.unk0.word) {
            return;
        }
    }
    ptr = D_801B0864;
    for (i = 0; i < D_801B0864_COUNT; i++, ptr++) {
        if (*ptr == 0) {
            *ptr = D_801BFD78->unkF0.fields.unk0.word;
            return;
        }
    }
}

void func_801A0EF4(void) {
    s32 *ptr = D_801B0864;
    s32 i;

    // The match needs the pointer walk; indexing the array makes gcc load D_801BFD78 only once.
    for (i = 0; i < D_801B0864_COUNT; i++, ptr++) {
        if (*ptr == D_801BFD78->unkF0.fields.unk0.word) {
            *ptr = 0;
            break;
        }
    }
}

static void func_801A0F3C(void) {
    s32 *ptr = D_801B0864;
    s32 i;

    for (i = 0; i < D_801B0864_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

void func_801A0F70(s32 arg0) {
    SystemError(0x6F, arg0);
    while (1) {
        D_801BFD78->unk10++;
    }
}

void func_801A0FB4(s32 arg0) {
    D_801BFD94_Struct *entry;
    s32 *word;
    s32 i;

    // The match needs the byte offset added first; indexing unk90 swaps the operands.
    entry = GET_OFFSET(D_801BFD94_Struct, D_801BFD80->unk90, arg0 * sizeof(D_801BFD94_Struct));
    word = &entry->unk0[1];
    // The match needs the signed limit and the pointer walk; indexing word makes gcc clear it backwards.
    for (i = 0; i < (s32)(sizeof(D_801BFD94_Struct) / sizeof(s32)) - 1; i++) {
        *word++ = 0;
    }
    entry->unk18.word = 0x03000000;
    entry->unkCC = 0x808080;
    entry->unk8C.pad |= D_801BFD94_STRUCT_UNK92_FLAG_20;
    entry->unkC8 = D_801BFD90->unkC.half[0];
    entry->unkCA = D_801BFD90->unkC.half[1];
    entry->unk94.pad = D_801BFD88->unk1C;
}

static void func_801A1030(s32 arg0) {
    s32 i;
    s32 j;
    s32 value; // The match needs this reused for the D_801C0724 entry; with a separate local, the registers differ.
    s32 current; // The match needs this reused for unk12; with a separate local, the registers differ.
    u8 next;
    u8 *list;
    s16 *entry;

    i = 0;
    value = arg0 & 0x7F;
    list = D_801BFDA4;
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
    if (next != D_801BFDA4_VALUE_FF) {
        list[i] = next;
        i = j;
        goto shift;
    }
    list[i] = D_801BFDA4_VALUE_FF;
    /**
     * The match needs i to count bytes; with an element index, gcc walks a pointer or shifts the index on each pass.
     * A separate local for the byte count changes the registers.
     * It also needs goto; in a for loop, gcc moves the code that clears the entry in front of the loop.
     */
    list = (u8 *)D_801C0724;
    i = 0;
    current = D_801BFD80->unk90[arg0 & 0x7F].unk12;
find:
    entry = (s16 *)&list[i];
    value = *entry;
    if (current == value) {
        *entry = 0;
        return;
    }
    i += sizeof(D_801C0724[0]);
    if (i < (s32)sizeof(D_801C0724)) {
        goto find;
    }
}

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801BFE24;

search:
    val = list[i];
    if (val == D_801BFE24_VALUE_FF) {
        return;
    }
    if ((val & ~D_801BFE24_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801BFE24_VALUE_FF) {
        list[i] = next;
        return;
    }
    list[i] = next;
    i = j;
    j++;
    goto shift;
}

void func_801A114C(s32 arg0) {
    s32 i;
    u8 val;
    u8 *list;

    i = 0;
    list = D_801BFE24;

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

void func_801A1188(s32 arg0) {
    s32 i;
    u8 val;
    u8 newVal;
    u8 *list;

    D_801BFD94->unk1C = arg0;
    newVal = D_801BFD7C->unk42;
    i = 0;
    list = D_801BFE24;
    // A while (1) loop lets gcc load 0xFF once before the loop, which the original doesn't do.
loop:
    val = list[i];
    if (val == D_801BFE24_VALUE_FF) {
        list[i] = newVal;
        return;
    }
    if ((val & ~D_801BFE24_FLAG_80) == newVal) {
        return;
    }
    i++;
    goto loop;
}

D_801BFD94_Struct *func_801A11DC(s32 arg0) {
    D_801BFD94_Struct *entry;
    s8 *list;
    s32 i;
    s32 value;
    s32 index;
    s32 parent;

    value = arg0 & 0xFFFF;
    if (value >= FUNC_801A11DC_VALUE_FFF0) {
        value = ~value & FUNC_801A11DC_MASK_3;
        if (value == 0) {
            value = D_801BFD94->unk14;
        } else if (value == 1) {
            value = D_801BFD94->unk16;
        } else {
            // The match needs the list read as signed bytes, here and below.
            list = (s8 *)D_801BFDA4;
            i = 0;
            parent = D_801BFD94->unk16;
            // Both loops use goto because gcc loads -1 only once, before the loop, in a while (1) loop.
        search:
            index = list[i];
            if (index == -1) {
                goto missing;
            }
            // The match needs the byte offset added first; indexing unk90 swaps the operands.
            entry = GET_OFFSET(D_801BFD94_Struct, D_801BFD80->unk90, (index & 0x7F) * sizeof(D_801BFD94_Struct));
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
    } else if (arg0 & FUNC_801A11DC_FLAG_4000) {
        value = arg0 & FUNC_801A11DC_MASK_3FFF;
        value += D_801BFD94->unk18.bytes[3];
    }
    list = (s8 *)D_801BFDA4;
    i = 0;
find:
    index = list[i];
    if (index == -1) {
        goto missing;
    }
    entry = GET_OFFSET(D_801BFD94_Struct, D_801BFD80->unk90, (index & 0x7F) * sizeof(D_801BFD94_Struct));
    i++;
    if (entry->unk12 == value) {
        goto done;
    }
    goto find;
missing:
    entry = D_801BFD80->unk90;
done:
    return entry;
}

static D_801BFF24_Struct *func_801A1324(void) {
    s32 offset;
    func_801A1324_value value;
    u8 *list;

    /**
     * The match needs offset to count bytes, set before the other two locals; with an index, the code differs.
     * It also needs the pointer added first; GET_OFFSET swaps the operands.
     */
    offset = sizeof(D_801C0724[0]);
    value.word = D_801BFD94->unk12;
    list = (u8 *)D_801C0724;
    for (; offset < (s32)sizeof(D_801C0724); offset += sizeof(D_801C0724[0])) {
        if (*(u16 *)&list[offset] == value.word) {
            goto found;
        }
    }
    offset = sizeof(D_801C0724[0]);
    while (1) {
        if (*(u16 *)&list[offset] == 0) {
            break;
        }
        offset += sizeof(D_801C0724[0]);
        if (offset >= (s32)sizeof(D_801C0724)) {
            offset = sizeof(D_801C0724) - sizeof(D_801C0724[0]);
            break;
        }
    }
    *(u16 *)&list[offset] = D_801BFD94->unk12;
found:
    offset *= sizeof(D_801BFF24_Struct) / sizeof(D_801C0724[0]);
    value.matrix = D_801BFF24;
    return GET_OFFSET(D_801BFF24_Struct, value.matrix, offset);
}

static D_801BFF24_Struct *func_801A13B4(s32 arg0) {
    func_801A13B4_value value;
    s32 offset;
    s32 unk12;

    unk12 = func_801A11DC(arg0)->unk12;
    /**
     * The match needs offset to count bytes and to be set before the list; with an index, the code differs.
     * It also needs the pointer added first; GET_OFFSET swaps the operands.
     */
    for (offset = 0, value.list = (u8 *)D_801C0724; offset < (s32)sizeof(D_801C0724);
         offset += sizeof(D_801C0724[0])) {
        if (*(u16 *)&value.list[offset] == unk12) {
            goto found;
        }
    }
    offset = 0;
found:
    offset *= sizeof(D_801BFF24_Struct) / sizeof(D_801C0724[0]);
    // The match needs the address in value first; passing D_801BFF24 to GET_OFFSET changes the registers.
    value.matrix = D_801BFF24;
    value.matrix = GET_OFFSET(D_801BFF24_Struct, value.matrix, offset);
    if (value.matrix->parts.unk12 != 0) {
        SetGeomScreen(value.matrix->parts.unk12);
    } else {
        SetGeomScreen(D_800FA500);
    }
    return value.matrix;
}

MATRIX *func_801A1440(SVECTOR *arg0, s32 arg1) {
    func_801A77DC_view *view;
    func_801A1440_matrix x;
    MATRIX *y;
    MATRIX *z;
    D_801BFD78_Struct_Unk20 *last;
    s32 *src;
    s32 i;

    if (arg1 != 0) {
        src = D_801C08E4[0].words;
        x.words = D_801BFD78->unkA0.words;
        last = &((func_801A77DC_view *)D_801BFD78)->unkC0[1];
        // The match needs src and x walked, and both matrices of unkC0 reached from the second one.
        for (i = 0; i < FUNC_801A1440_COUNT; i++, x.words++) {
            last[0].wordArray[i] = last[-1].wordArray[i] = *x.words = *src++;
        }
        view = (func_801A77DC_view *)D_801BFD78;
        x.mtx = &D_801BFD78->unkA0.mtx;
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
            RotMatrixYXZ(arg0, &((func_801A77DC_view *)D_801BFD78)->unkC0[1].mtx);
            break;
        default:
            // The callers pass 0, 1, the top four bits of D_801BFD7C->unk4A (0 to 15) or a halfword from the
            // script at D_801BFD98, so nothing in the code rules this path out.
            return; // the match needs the bare return: the original sets no return value here
        }
    } else {
        RotMatrix(arg0, &((func_801A77DC_view *)D_801BFD78)->unkC0[1].mtx);
    }
    return &((func_801A77DC_view *)D_801BFD78)->unkC0[1].mtx;
}

static void func_801A15C0(MATRIX *arg0, MATRIX *arg1) {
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

static void *func_801A1604(s32 arg0) {
    u8 *ret;

    ret = D_801BFD80->unk74.ptr;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801BFD80->unk74.ptr = ret + arg0;
    return ret;
}

static void func_801A1638(void) {
    s32 value;

    value = D_801BFD80->unk74.word - D_801BFD78->unkF0.fields.unk0.word;
    if (value & 3) {
        value += 4;
        value &= ~3;
    }
    D_801BFD80->unk74.word = value;
}

#ifdef NON_MATCHING
s32 func_801A1674(s32 arg0) {
    s32 value = rand();

    if (value & 1) {
        return -((u32)(value * arg0) >> 15);
    }
    return (u32)(value * arg0) >> 15;
}
#else
INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A1674);
#endif

#ifdef NON_MATCHING
s32 func_801A16CC(s32 arg0) {
    return (u32)(rand() * arg0) >> 15;
}
#else
INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A16CC);
#endif

static s32 *func_801A16FC(s32 arg0) {
    u8 *ptr; // The match needs one pointer for all three steps, which is why it is cast.
    s32 *table;

    ptr = &D_801BFD80->unkAC[arg0];
    ptr = (u8 *)D_801BF814[*ptr];
    table = (s32 *)(ptr + ((D_801BF814_Struct *)ptr)->unkC);
    ptr = (u8 *)&table[arg0 + 1];
    return GET_OFFSET(s32, table, *(s32 *)ptr);
}

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

D_801BFD94_Struct_UnkD0 *func_801A1768(s32 arg0) {
    u8 *ptr; // The match needs one pointer for all three steps, which is why it is cast.
    s32 *table;

    ptr = &D_801BFD80->unkAC[arg0];
    ptr = (u8 *)D_801BF814[*ptr];
    table = (s32 *)(ptr + ((D_801BF814_Struct *)ptr)->unkC);
    D_801BFD78->unkF0.fields.unkC.wordPtr = table;
    ptr = (u8 *)&table[arg0 + 1];
    return GET_OFFSET(D_801BFD94_Struct_UnkD0, table, *(s32 *)ptr);
}

#ifdef NON_MATCHING
void func_801A17B8(s32 arg0) {
    D_801BFD94_Struct_UnkD0 *records;
    s32 *table;
    s32 offset;

    D_801BFD94->unkCC = (D_801BFD94->unkCC & FUNC_801A17B8_MASK_2FFFFFF) | FUNC_801A17B8_VALUE_2C000000;
    if (!(arg0 & FUNC_801A17B8_FLAG_8000)) {
        records = func_801A1768(arg0);
        offset = records->unk0;
        D_801BFD94->unkCA &= ~D_801BFD94_STRUCT_UNKCA_FLAG_8000;
    } else {
        records = func_801A1768((arg0 & FUNC_801A17B8_MASK_7F00) >> 8);
        offset = records[arg0 & FUNC_801A17B8_MASK_FF].unk0;
        D_801BFD94->unkCA |= D_801BFD94_STRUCT_UNKCA_FLAG_8000;
    }
    table = D_801BFD78->unkF0.fields.unkC.wordPtr;
    D_801BFD94->unkD0 = records;
    D_801BFD94->unkD4 = records;
    D_801BFD94->unkE4 = table;
    D_801BFD94->unkDC = D_801BFD94->unkCA;
    D_801BFD94->unkD8 = GET_OFFSET(s32, table, offset);
    func_801A1188(5);
}
#else
INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A17B8);
#endif

RECT *func_801A18C4(void) {
    D_801BFD88_Struct *p = D_801BFD88;
    RECT *rect = D_801C09E4;

    rect += p->unk40.parts.unk3++ & 0xF;
    return rect;
}

static s32 func_801A18F0(RECT *arg0, u16 *arg1) {
    if (D_801BFD80->unkD2 < FUNC_801A18F0_COUNT) {
        D_801BFD80->unkD2++;
        func_800BB024(arg0, arg1);
        return 0;
    }
    return 1;
}

static void func_801A1938(u16 *arg0, s32 arg1, s32 arg2) {
    D_801BFD88_Struct *p = D_801BFD88;
    RECT *rect = D_801C09E4;
    s32 value;
    s32 x;
    s32 y;
    s32 part; // The match needs one variable for both parts of arg1.

    rect += p->unk40.parts.unk3++ & 0xF;
    value = D_801BFD88->unk1C; // The match needs D_801BFD88 loaded again here instead of using p.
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

static void func_801A19C4(u16 *arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 0x100);
}

static void func_801A19E4(s32 arg0) {
    D_801BFD80_Struct_Unk9C *entry;
    s32 *ptr; // The match needs the same variable for the D_801BF814 entry and the table entry.
    s32 *table;
    s32 value; // The match needs this reused for the table entry and the first part of unk4.
    s32 part; // The match needs this reused for the index and the second part of unk4.
    s16 y;

    part = D_801BFD80->unkA4[arg0] & 0x7F;
    D_801BFD78->unkF0.fields.unk8 = D_801BFD80->unkA4[arg0] & D_801BFD80_STRUCT_UNKA4_FLAG_80;
    ptr = (s32 *)D_801BF814[part];
    // The match needs the pointer added first; GET_OFFSET swaps the operands.
    table = (s32 *)((u8 *)ptr + ((D_801BF814_Struct *)ptr)->unk14);
    ptr = &table[arg0];
    value = *ptr;
    D_801BFD78->unkF0.fields.unkC.halfPtr = GET_OFFSET(u16, table, (value & 0xFFFFFF));
    // The match needs the byte offset added first; indexing unk98 swaps the operands.
    entry = GET_OFFSET(D_801BFD80_Struct_Unk9C, D_801BFD80->unk98, arg0 * sizeof(D_801BFD80_Struct_Unk9C));
    D_801BFD78->unkF0.fields.unk0.structPtr = entry;
    value = (entry->unk0 & 0xFC0) >> 6;
    y = entry->unk2 & D_801BFD80_STRUCT_UNK9C_UNK2_FLAG_100;
    y >>= 4;
    part = y;
    D_801BFD78->unkF0.fields.unk4 =
        (D_801BFD94->unk8C.pad & 0x60) | value | part | D_801BFD78->unkF0.fields.unk8;
}

static void func_801A1AA8(s32 arg0) {
    s32 *ptr; // The match needs the same variable for the D_801BF814 entry and the table entry.
    s32 *table;
    s32 value;

    value = D_801BFD80->unkA8[arg0];
    ptr = (s32 *)D_801BF814[value];
    // The match needs the pointer added first; GET_OFFSET swaps the operands.
    table = (s32 *)((u8 *)ptr + ((D_801BF814_Struct *)ptr)->unk8);
    ptr = &table[arg0];
    value = *ptr;
    D_801BFD78->unkF0.fields.unkC.halfPtr = GET_OFFSET(u16, table, value);
    // The match needs the byte offset added first; indexing unk9C swaps the operands.
    D_801BFD78->unkF0.fields.unk0.structPtr =
        GET_OFFSET(D_801BFD80_Struct_Unk9C, D_801BFD80->unk9C, arg0 * sizeof(D_801BFD80_Struct_Unk9C));
}

static void func_801A1B14(s32 arg0) {
    D_801BFD80_Struct_Unk9C *entry;
    s32 flag;
    s32 x;
    s16 y;

    flag = D_801BFD80->unkA4[arg0] & D_801BFD80_STRUCT_UNKA4_FLAG_80;
    // The match needs the byte offset added first; indexing unk98 swaps the operands.
    entry = GET_OFFSET(D_801BFD80_Struct_Unk9C, D_801BFD80->unk98, arg0 * sizeof(D_801BFD80_Struct_Unk9C));
    x = (entry->unk0 & 0xFC0) >> 6;
    y = entry->unk2 & D_801BFD80_STRUCT_UNK9C_UNK2_FLAG_100;
    y >>= 4;
    D_801BFD78->unkF0.fields.unkC.word = (D_801BFD94->unk8C.pad & 0x60) | flag | x | y;
    D_801BFD78->unkF0.fields.unk8 = 0;
}

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801BFD80->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801BFD80->unk9C[arg0].unk2 & 0x1FF) << 6);
}

void func_801A1BC4(s32 arg0) {
    D_801BFD80_Struct_Unk9C *entry;
    s32 window;
    s32 value; // The match needs this reused for each part instead of one expression.

    func_801A19E4(arg0);
    entry = D_801BFD78->unkF0.fields.unk0.structPtr;
    window = entry->unk0 & 0x38;
    window <<= 7;
    value = entry->unk2 & 0xF8;
    value <<= 12;
    window |= value;
    value = entry->unk4;
    if (D_801BFD78->unkF0.fields.unk8 & D_801BFD78_STRUCT_UNKF8_FLAG_80) {
        value *= 2;
    }
    value = ((~value + 1) & 0xF8) >> 3;
    window |= value;
    value = ((~entry->unk6 + 1) & 0xF8) << 2;
    window |= value;
    D_801BFD78->unkF0.fields.unk8 = window | 0xE2000000; // GP0(E2h), the GPU's texture window command
}

static void func_801A1C64(s32 arg0, s32 arg1, s32 arg2) {
    s32 count;
    s16 *src;
    u16 *dst;
    s32 color;
    s32 red;
    s32 green;
    s32 blue;

    // The match needs both pointers loaded in each branch; loading them once after it drops the test.
    if (D_801BFD78->unkF0.pointers.unk4 == 256) {
        count = 256;
        src = D_801BFD78->unkF0.pointers.unk0;
        dst = D_801BFD78->unkF0.pointers.unk8;
    } else {
        count = D_801BFD78->unkF0.pointers.unk4;
        src = D_801BFD78->unkF0.pointers.unk0;
        dst = D_801BFD78->unkF0.pointers.unk8;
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
        color &= FUNC_801A1C64_FLAG_8000;
        color |= arg0 | arg1 | arg2;
        *dst = color;
        src++;
        dst++;
    }
    if (D_801BFD78->unkF0.pointers.unk4 == 256) {
        func_801A19C4(D_801BFD78->unkF0.pointers.unk8, D_801BFD78->unkF0.pointers.unkC);
    } else {
        func_801A1938(D_801BFD78->unkF0.pointers.unk8, D_801BFD78->unkF0.pointers.unkC,
                      D_801BFD78->unkF0.pointers.unk4);
    }
}

void func_801A1DC4(void) {
    u32 color = D_801BFD78->unkF0.fields.unk0.word;
    s32 red = color & 0xFF;
    s32 green = (s32)(color & 0xFF00) >> 8; // the match needs the cast for a signed shift
    s32 blue = (color >> 16) & 0xFF;

    color &= 0xFF000000;
    red = red * D_801BFD78->unkF0.fields.unk4 / 256;
    if (red > 0xFF) {
        red = 0xFF;
    } else if (red <= 0) {
        red = 0;
    }
    green = green * D_801BFD78->unkF0.fields.unk4 / 256;
    if (green > 0xFF) {
        green = 0xFF;
    } else if (green <= 0) {
        green = 0;
    }
    blue = blue * D_801BFD78->unkF0.fields.unk4 / 256;
    if (blue > 0xFF) {
        blue = 0xFF;
    } else if (blue <= 0) {
        blue = 0;
    }
    green <<= 8;
    blue <<= 16;
    D_801BFD78->unkF0.fields.unkC.word = red | green | blue | color;
}

void func_801A1EE4(void) {
    u32 color;
    s32 red;
    s32 green;
    s32 blue;

    if (D_801BFD78->unkF0.fields.unk4 >= 256) {
        D_801BFD78->unkF0.fields.unk4 = 256;
    }
    if (D_801BFD78->unkF0.fields.unk4 < 0) {
        D_801BFD78->unkF0.fields.unk4 = 0;
    }
    color = D_801BFD78->unkF0.fields.unk0.word;
    red = color & 0xFF;
    green = (s32)(color & 0xFF00) >> 8; // the match needs the cast for a signed shift
    blue = (color >> 16) & 0xFF;
    color &= 0xFF000000;
    red = red * D_801BFD78->unkF0.fields.unk4 / 256;
    if (red > 0xFF) {
        red = 0xFF;
    } else if (red <= 0) {
        red = 0;
    }
    green = green * D_801BFD78->unkF0.fields.unk4 / 256;
    if (green > 0xFF) {
        green = 0xFF;
    } else if (green <= 0) {
        green = 0;
    }
    blue = blue * D_801BFD78->unkF0.fields.unk4 / 256;
    if (blue > 0xFF) {
        blue = 0xFF;
    } else if (blue <= 0) {
        blue = 0;
    }
    green <<= 8;
    blue <<= 16;
    D_801BFD78->unkF0.fields.unkC.word = red | green | blue | color;
}

#ifdef NON_MATCHING
static u32 func_801A2040(u32 arg0, s32 arg1) {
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
INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A2040);
#endif

static void func_801A20C4(void) {
    s32 red = D_801BFD78->unkF0.fields.unk0.word;
    s32 green;
    s32 blue;

    if (red > 0xFF) {
        red = 0xFF;
    } else if (red < 0) {
        red = 0;
    }
    green = D_801BFD78->unkF0.fields.unk4;
    if (green > 0xFF) {
        green = 0xFF;
    } else if (green < 0) {
        green = 0;
    }
    blue = D_801BFD78->unkF0.fields.unk8;
    if (blue > 0xFF) {
        blue = 0xFF;
    } else if (blue < 0) {
        blue = 0;
    }
    D_801BFD78->unkF0.fields.unk0.word = red;
    D_801BFD78->unkF0.fields.unk4 = green;
    D_801BFD78->unkF0.fields.unk8 = blue;
    D_801BFD78->unkF0.fields.unkC.word = red | (green << 8) | (blue << 16);
}

void func_801A218C(void) {
}

static s32 func_801A2194(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 dx = arg2 - arg0;
    s32 dy = arg3 - arg1;

    D_801BFD78->unkF0.fields.unkC.word = SquareRoot0(dy * dy + dx * dx);
    return ratan2(dx, dy) & 0xFFF;
}

MATRIX *func_801A21F8(struct EffectAttachment *arg0, s32 arg1, s32 arg2, MATRIX *arg3) {
    D_801BFD78_Struct *scratch = D_801BFD78;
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
    CompMatrix(arg3, &joint->mtx, &D_801BFD78->unkD0.mtx);
    SetRotMatrix(&D_801BFD78->unkD0.mtx);
    SetTransMatrix(&D_801BFD78->unkD0.mtx);
    RotTrans(&D_801BFD78->unkC0.sv, &D_801BFD78->unkF0.vec, &D_801BFD78->unkF0.vec.pad);
    return &D_801BFD78->unkD0.mtx;
}

void func_801A22E8(SVECTOR *arg0, SVECTOR *arg1, MATRIX *arg2) {
    VECTOR *axis; // the original never sets it, and nothing calls this function
    VECTOR *axes = ((func_801A22E8_view *)D_801BFD78)->unkD0;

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

s32 func_801A247C(VECTOR *arg0, MATRIX *arg1) {
    s32 ret;
    s32 x = arg0->vx;
    s32 y = arg0->vy;
    s32 z = arg0->vz;
    VECTOR *axes = ((func_801A247C_view *)D_801BFD78)->unkD0;

    while (ABS(x) > FUNC_801A247C_MAX || ABS(y) > FUNC_801A247C_MAX || ABS(z) > FUNC_801A247C_MAX) {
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

s32 func_801A2628(SVECTOR *arg0, SVECTOR *arg1, MATRIX *arg2) {
    s32 ret;

    D_801BFD78->unkF0.vec.vx = arg1->vx - arg0->vx;
    D_801BFD78->unkF0.vec.vy = arg1->vy - arg0->vy;
    D_801BFD78->unkF0.vec.vz = arg1->vz - arg0->vz;
    ret = func_801A247C(&D_801BFD78->unkF0.vec, arg2);
    D_801BFD78->unkF0.vec.vx = -arg0->vx;
    D_801BFD78->unkF0.vec.vy = -arg0->vy;
    D_801BFD78->unkF0.vec.vz = -arg0->vz;
    // The translation words of the matrix are the first three words of a VECTOR.
    ApplyMatrixLV(arg2, &D_801BFD78->unkF0.vec, (VECTOR *)arg2->t);
    return ret;
}

static s32 func_801A26E8(SVECTOR *arg0, SVECTOR *arg1, MATRIX *arg2) {
    s32 angle;
    s32 ret;

    D_801BFD78->unkF0.vec.vx = arg1->vx - arg0->vx;
    D_801BFD78->unkF0.vec.vy = arg1->vy - arg0->vy;
    D_801BFD78->unkF0.vec.vz = arg1->vz - arg0->vz;
    angle = (func_801A2194(arg0->vx, arg0->vz, arg1->vx, arg1->vz) + 0x400) & 0xFFF;
    // Both negations below are written as a ones' complement plus one because a minus sign compiles to negu, not the
    // original's nor and addiu.
    if (angle < 0x800) {
        D_801BFD78->unkF0.vec.vy = ~D_801BFD78->unkF0.vec.vy + 1;
    }
    D_801BFD78->unkF0.vec.vz = ~D_801BFD78->unkF0.vec.vz + 1;
    ret = 0;
    angle = func_801A2194(arg0->vy, arg0->vz, arg1->vy, arg1->vz);
    // The match needs two ifs; with && gcc merges the two comparisons into one.
    if (angle > 0x400) {
        if (angle < 0xC00) {
            ret = -1;
        }
    }
    func_801A247C(&D_801BFD78->unkF0.vec, arg2);
    return ret;
}

void func_801A2818(RECT *arg0, u16 *arg1) {
    RECT *rect = &D_801C0C64[D_801C0C62 & (D_801C0C64_COUNT - 1)];

    rect->x = arg0->x;
    rect->y = arg0->y;
    rect->w = arg0->w;
    rect->h = arg0->h;
    func_800BB024(rect, arg1);
    D_801C0C62++;
}

void func_801A2894(RECT *arg0, u16 *arg1) {
    RECT *rect = &D_801C0C64[D_801C0C62 & (D_801C0C64_COUNT - 1)];

    rect->x = arg0->x;
    rect->y = arg0->y;
    rect->w = arg0->w;
    rect->h = arg0->h;
    func_800BB0DC(rect, arg1);
    D_801C0C62++;
}

void func_801A2910(RECT *arg0, s16 arg1, s16 arg2) {
    RECT *rect = &D_801C0C64[D_801C0C62 & (D_801C0C64_COUNT - 1)];

    rect->x = arg0->x;
    rect->y = arg0->y;
    rect->w = arg0->w;
    rect->h = arg0->h;
    func_800BB140(rect, arg1, arg2);
    D_801C0C62++;
}

void func_801A2994(void) {
}

static void func_801A299C(void) {
    D_801BFF24_Struct *entry = func_801A13B4(D_801BFD94->unk9C);

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801BFD94->unk94);
    gte_rt();
    gte_mvlvtr();
}

static void func_801A2A48(void) {
    D_801BFF24_Struct *entry = func_801A13B4(D_801BFD94->unk9C);
    func_801A2E54_view *view;
    D_801BFF24_Struct *matrix;

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801BFD94->unk94);
    gte_rt();
    gte_mvlvtr();
    view = (func_801A2E54_view *)D_801BFD78;
    view->vector.unkD4.vx = D_801BFD94->unk8C.vx << 4;
    view->vector.unkD4.vy = D_801BFD94->unk8C.vy << 4;
    view->vector.unkD4.vz = D_801BFD94->unk8C.vz << 4;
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

void func_801A2BB4(void) {
    D_801BFF24_Struct *entry = func_801A13B4(D_801BFD94->unk9C);
    D_801BFD78_Struct *unk5C;
    D_801C08E4_Struct *matrix;

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801BFD94->unk94);
    gte_rt();
    gte_mvlvtr();
    unk5C = D_801BFD78;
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

static void func_801A2CE8(void) {
    D_801BFF24_Struct *entry = func_801A13B4(D_801BFD94->unk9C);
    func_801A2E54_view *view;
    D_801BFF24_Struct *matrix;

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801BFEA4.sv[0]);
    gte_rt();
    gte_mvlvtr();
    view = (func_801A2E54_view *)D_801BFD78;
    view->vector.unkD4.vx = D_801BFD94->unk8C.vx << 4;
    view->vector.unkD4.vy = D_801BFD94->unk8C.vy << 4;
    view->vector.unkD4.vz = D_801BFD94->unk8C.vz << 4;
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

void func_801A2E54(SVECTOR *arg0, s32 arg1) {
    D_801BFF24_Struct *entry = func_801A13B4(D_801BFD94->unk9C);
    func_801A2E54_view *transView; // using view for the RotTrans call too swaps a register and breaks the match
    func_801A2E54_view *view;
    D_801BFF24_Struct *matrix;

    SetRotMatrix(&entry->mtx);
    SetTransMatrix(&entry->mtx);
    transView = (func_801A2E54_view *)D_801BFD78;
    RotTrans(arg0, (VECTOR *)transView->matrix.unkE0.mtx.t, &transView->vector.unkD4.vx);
    view = (func_801A2E54_view *)D_801BFD78;
    matrix = &view->matrix.unkE0;
    matrix->words[0] = entry->words[0];
    matrix->words[1] = entry->words[1];
    matrix->words[2] = entry->words[2];
    matrix->words[3] = entry->words[3];
    matrix->words[4] = entry->words[4];
    view->vector.unkD4.vx = view->vector.unkD4.vy = view->vector.unkD4.vz = arg1;
    ScaleMatrix(&matrix->mtx, &view->vector.unkD4);
}

void func_801A2F20(SVECTOR *arg0, SVECTOR *arg1, s32 arg2, s32 arg3) {
    D_801BFF24_Struct *entry;
    func_801A77DC_view *transView; // using view for the RotTrans call too swaps a register and breaks the match
    func_801A77DC_view *view;

    func_801A1440(arg1, arg3);
    entry = func_801A13B4(D_801BFD94->unk9C);
    SetRotMatrix(&entry->mtx);
    SetTransMatrix(&entry->mtx);
    transView = (func_801A77DC_view *)D_801BFD78;
    // The translation words of the matrix are the first three words of a VECTOR.
    RotTrans(arg0, (VECTOR *)transView->unkC0[1].mtx.t, &transView->unkC0[0].vec.vx);
    MulMatrix2(&entry->mtx, &((func_801A77DC_view *)D_801BFD78)->unkC0[1].mtx);
    view = (func_801A77DC_view *)D_801BFD78;
    view->unkC0[0].vec.vx = view->unkC0[0].vec.vy = view->unkC0[0].vec.vz = arg2;
    ScaleMatrix(&view->unkC0[1].mtx, &view->unkC0[0].vec);
    SetRotMatrix(&((func_801A77DC_view *)D_801BFD78)->unkC0[1].mtx);
    SetTransMatrix(&((func_801A77DC_view *)D_801BFD78)->unkC0[1].mtx);
}

void func_801A2FF4(s32 arg0) {
    D_801BFD94_Struct *entry = func_801A11DC(arg0);
    D_801BFF24_Struct *matrix = func_801A13B4(D_801BFD94->unk9C);

    gte_SetRotMatrix(&matrix->mtx);
    gte_SetTransMatrix(&matrix->mtx);
    gte_ldv0(&entry->unk94);
    gte_rt();
    gte_mvlvtr();
}

void func_801A30A0(void) {
    D_801BFF24_Struct *entry;

    D_801BFD9C = D_801BFD94->unkD8;
    D_801BFD78->unk6C = *D_801BFD9C++;
    D_801BFD78->unk64.word = D_801BFD80->unk7C;
    entry = func_801A13B4(D_801BFD94->unk9C);
    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801BFD94->unk94);
    gte_rt();
    gte_mvlvtr();
}

void func_801A3184(void) {
    D_801BFF24_Struct *entry = func_801A13B4(D_801BFD94->unk9C);

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_func_801934CC();
    gte_rt();
    gte_mvlvtr();
}

// The match needs the goto here. With a loop, gcc loads the globals' addresses before it.
static void func_801A321C(void) {
    s32 value; // The match needs this reused for the list entry, the flags and the function index.
    s32 x;
    s32 y;
    s32 z;

    D_801BFD7C->unk44 = 0;
next_entry:
    value = D_801BFDA4[D_801BFD7C->unk44];
    if (value == D_801BFDA4_VALUE_FF) {
        return;
    }
    if (D_801BFD7C->unk45 == 0 || value & D_801BFDA4_FLAG_80) {
        D_801BFD7C->unk42 = value & ~D_801BFDA4_FLAG_80;
        // The match needs the byte offset added first; indexing swaps the operands.
        D_801BFD94 = GET_OFFSET(D_801BFD94_Struct, D_801BFD80->unk90,
                                D_801BFD7C->unk42 * sizeof(D_801BFD94_Struct));
        value = D_801BFD94->unk18.bytes[2];
        if (value & D_801BFD94_STRUCT_UNK1A_FLAG_1) {
            D_801BFD94->unk68.parts.unk0[0] += D_801BFD94->unk68.parts.unk18[0] << 12;
            D_801BFD94->unk68.parts.unk0[1] += D_801BFD94->unk68.parts.unk18[1] << 12;
            D_801BFD94->unk68.parts.unk0[2] += D_801BFD94->unk68.parts.unk18[2] << 12;
        }
        if (value & D_801BFD94_STRUCT_UNK1A_FLAG_8) {
            D_801BFD94->unk68.parts.unk0[3] += D_801BFD94->unk68.parts.unk18[3] << 12;
            D_801BFD94->unk68.parts.unk0[4] += D_801BFD94->unk68.parts.unk18[4] << 12;
            D_801BFD94->unk68.parts.unk0[5] += D_801BFD94->unk68.parts.unk18[5] << 12;
        }
        D_801BFD94->unk50[0].word += D_801BFD94->unk68.parts.unk0[0];
        D_801BFD94->unk50[1].word += D_801BFD94->unk68.parts.unk0[1];
        D_801BFD94->unk50[2].word += D_801BFD94->unk68.parts.unk0[2];
        D_801BFD94->unk50[3].word += D_801BFD94->unk68.parts.unk0[3];
        D_801BFD94->unk50[4].word += D_801BFD94->unk68.parts.unk0[4];
        D_801BFD94->unk50[5].word += D_801BFD94->unk68.parts.unk0[5];
        value = D_801BFD94->unk18.bytes[0];
        // The match needs all three read before the first is stored.
        x = D_801BFD94->unk50[0].half.unk2;
        y = D_801BFD94->unk50[1].half.unk2;
        z = D_801BFD94->unk50[2].half.unk2;
        D_801BFD94->unk8C.vx = x;
        D_801BFD94->unk8C.vy = y;
        D_801BFD94->unk8C.vz = z;
        D_801B08C0[value]();
    }
    D_801BFD7C->unk44++;
    goto next_entry;
}

void func_801A3410(void) {
    D_801BFD94_Struct *temp = D_801BFD94;
    s32 val52 = temp->unk50[0].half.unk2;
    s32 val56 = temp->unk50[1].half.unk2;
    s32 val5A = temp->unk50[2].half.unk2;

    temp->unk8C.vx = val52;
    temp->unk8C.vy = val56;
    temp->unk8C.vz = val5A;
}

void func_801A3438(void) {
    D_801BFD94_Struct *temp = D_801BFD94;
    s32 val5E = temp->unk50[3].half.unk2;
    s32 val62 = temp->unk50[4].half.unk2;
    s32 val66 = temp->unk50[5].half.unk2;

    temp->unk94.vx = val5E;
    temp->unk94.vy = val62;
    temp->unk94.vz = val66;
}

void func_801A3460(void) {
    D_801BFD94_Struct *src = func_801A11DC(*PSX_NULLABLE(D_801BFD94->unkA0));
    D_801BFD94_Struct *dst = D_801BFD94;

    dst->unk94.vx = src->unk94.vx;
    dst->unk94.vy = src->unk94.vy;
    dst->unk94.vz = src->unk94.vz;
}

void func_801A34C4(void) {
    D_801BFD94_Struct *src = func_801A11DC(*PSX_NULLABLE(D_801BFD94->unkA0));
    D_801BFD94_Struct *dst = D_801BFD94;
    s32 val5E = dst->unk50[3].half.unk2;
    s32 val62 = dst->unk50[4].half.unk2;
    s32 val66 = dst->unk50[5].half.unk2;

    dst->unk94.vx = src->unk94.vx + val5E;
    dst->unk94.vy = src->unk94.vy + val62;
    dst->unk94.vz = src->unk94.vz + val66;
}

void func_801A3540(void) {
    D_801BFD94_Struct *entry = func_801A11DC(D_801BFD94->unkB0.parts.unk0);
    s32 *src = ((func_801A3540_entry *)entry)->unkB0;
    s32 *cur;
    s32 *saved;
    s32 i;

    D_801BFD78->unk20.words.unk0 = D_801BFD94->unk50[3].word;
    D_801BFD78->unk20.words.unk4 = D_801BFD94->unk50[4].word;
    D_801BFD78->unk20.words.unk8 = D_801BFD94->unk50[5].word;
    // Indexing the arrays in the two loops swaps registers and breaks the match.
    cur = ((func_801A3540_entry *)D_801BFD94)->unkB0;
    saved = ((func_801A3540_scratch *)D_801BFD78)->unk30;
    for (i = 0; i < FUNC_801A3540_COUNT; i++) {
        *saved = *cur;
        *cur = *src++;
        saved++;
        cur++;
    }
    D_801BFD94->unk50[3].word += entry->unk50[3].word;
    D_801BFD94->unk50[4].word += entry->unk50[4].word;
    D_801BFD94->unk50[5].word += entry->unk50[5].word;
    D_801B08C0[entry->unk18.bytes[0]]();
    D_801BFD94->unk50[3].word = D_801BFD78->unk20.words.unk0;
    D_801BFD94->unk50[4].word = D_801BFD78->unk20.words.unk4;
    D_801BFD94->unk50[5].word = D_801BFD78->unk20.words.unk8;
    cur = ((func_801A3540_entry *)D_801BFD94)->unkB0;
    saved = ((func_801A3540_scratch *)D_801BFD78)->unk30;
    for (i = 0; i < FUNC_801A3540_COUNT; i++) {
        *cur++ = *saved++;
    }
}

void func_801A3688(void) {
    D_801BFD94_Struct *src = func_801A11DC(D_801BFD94->unkB0.parts.unk0);
    s32 angle = D_801BFD94->unk50[5].half.unk2;
    s32 offset;
    s32 val62;

    offset = rcos(angle) >> 4;
    offset *= D_801BFD94->unk50[3].word >> 8;
    D_801BFD94->unk94.vz = src->unk94.vz + (offset >> 16);
    offset = rsin(angle) >> 4;
    offset *= D_801BFD94->unk50[3].word >> 8;
    val62 = D_801BFD94->unk50[4].half.unk2;
    D_801BFD94->unk94.vx = src->unk94.vx + (offset >> 16);
    D_801BFD94->unk94.vy = src->unk94.vy + val62;
}

void func_801A3758(void) {
}

void func_801A3760(void) {
}

void func_801A3768(void) {
    s16 *args = PSX_NULLABLE(D_801BFD94->unkA0);
    D_801BFD94_Struct *from = func_801A11DC(args[0]);
    D_801BFD94_Struct *to = func_801A11DC(args[1]);
    D_801BFD94_Struct *dst;
    s32 delta;
    s32 offset;

    delta = to->unk94.vx - from->unk94.vx;
    dst = D_801BFD94;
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

void func_801A3874(void) {
}

void func_801A387C(void) {
    D_801BFD94_Struct *temp = D_801BFD94;
    EffectSkeleton *skeleton = D_801BFD88->unk60[temp->unk18.bytes[3]]->unk060.mesh->skeleton;
    s32 flags = *PSX_NULLABLE(temp->unkA0);
    s32 scale = skeleton->unk002;
    s32 value;

    value = temp->unk50[3].half.unk2;
    if (flags & D_801BFD94_STRUCT_UNKA0_FLAG_1000) {
        temp->unk94.vx = value + skeleton->unk008 * scale / 256;
    } else {
        temp->unk94.vx = value;
    }
    value = temp->unk50[4].half.unk2;
    if (flags & D_801BFD94_STRUCT_UNKA0_FLAG_800) {
        temp->unk94.vy = value + skeleton->unk00A * scale / 256;
    } else {
        temp->unk94.vy = value;
    }
    value = temp->unk50[5].half.unk2;
    if (flags & D_801BFD94_STRUCT_UNKA0_FLAG_400) {
        temp->unk94.vz = value + skeleton->unk00C * scale / 256;
    } else {
        temp->unk94.vz = value;
    }
}

void func_801A3978(void) {
    D_801BFD94_Struct *temp = D_801BFD94;
    s32 val52 = temp->unk50[0].half.unk2;
    s32 val56 = temp->unk50[1].half.unk2;
    s32 val5A = temp->unk50[2].half.unk2;

    temp->unk8C.vx = val52;
    temp->unk8C.vy = val56;
    temp->unk8C.vz = val5A;
}

void func_801A39A0(void) {
}

void func_801A39A8(void) {
    func_801A39A8_ptr dst;
    func_801A39A8_ptr src;
    s16 *rect; // The match needs the RECT filled through this; storing to its fields moves a later load up.
    s32 count;
    s32 offset; // The match needs one local for both byte offsets.

    dst.ptr = D_801BFD94->unkB8[0].ptr;
    func_801A19E4(dst.ptr[0]);
    D_801BFD78->unk64.halfPtr = D_801BFD78->unkF0.fields.unkC.halfPtr;
    src.entry = D_801BFD78->unkF0.fields.unk0.structPtr;
    if (D_801BFD94->unkB8[1].halfPtr == NULL) {
        count = src.entry->unk4;
        D_801BFD94->unkB8[1].halfPtr = func_801A1604(count * src.entry->unk6 * sizeof(u16));
    }
    D_801BFD78->unk80 = D_801BFD78->unk60 = D_801BFD94->unkB8[1].halfPtr;

    D_801BFD78->unk68 = func_801A18C4();
    rect = &D_801BFD78->unk68->x;
    *rect++ = dst.ptr[1];
    *rect++ = dst.ptr[2];
    count = D_801BFD78->unk78 = *rect++ = src.entry->unk4;
    D_801BFD78->unk7C = *rect = src.entry->unk6;
    D_801BFD78->unk6C = count - 1;
    D_801BFD78->unk70 = D_801BFD94->unk94.vx & D_801BFD78->unk6C;
    D_801BFD78->unk84 = count * sizeof(u16);

    while (D_801BFD78->unk7C > 0) {
        dst.halfPtr = D_801BFD78->unk60;
        src.halfPtr = D_801BFD78->unk64.halfPtr;
        offset = D_801BFD78->unk70 * sizeof(u16);
        // The match needs the pointer added first in these three; GET_OFFSET swaps the operands.
        dst.halfPtr = (u16 *)((u8 *)dst.halfPtr + offset);
        // The match needs both copy loops to count down.
        for (count = D_801BFD78->unk78 - D_801BFD78->unk70; count > 0; count--) {
            *dst.halfPtr++ = *src.halfPtr++;
        }
        dst.halfPtr = D_801BFD78->unk60;
        for (count = D_801BFD78->unk70; count > 0; count--) {
            *dst.halfPtr++ = *src.halfPtr++;
        }
        offset = D_801BFD78->unk84;
        D_801BFD78->unk60 = (u16 *)((u8 *)D_801BFD78->unk60 + offset);
        D_801BFD78->unk7C--;
        D_801BFD78->unk64.halfPtr = (u16 *)((u8 *)D_801BFD78->unk64.halfPtr + offset);
    }
    func_800BB024(D_801BFD78->unk68, D_801BFD78->unk80);
}

void func_801A3BA4(void) {
}

void func_801A3BAC(void) {
    s16 *args = D_801BFD94->unkB8[0].ptr;
    D_801BFD80_Struct_Unk9C *entry;
    RECT *rect;
    s16 *dst; // The match needs rect filled through this; storing to its fields moves a later load up.
    s32 x;
    s32 y;
    s32 offset; // The match needs this product in a local; written inline, the two loads swap.

    func_801A19E4(args[0]);
    D_801BFD78->unk64.halfPtr = D_801BFD78->unkF0.fields.unkC.halfPtr;
    entry = D_801BFD78->unkF0.fields.unk0.structPtr;
    x = args[1];
    y = args[2];
    D_801BFD78->unk78 = entry->unk4;
    D_801BFD78->unk7C = entry->unk6;
    D_801BFD78->unk70 = D_801BFD94->unk94.vy;
    D_801BFD78->unk70 &= D_801BFD78->unk7C - 1;

    rect = func_801A18C4();
    dst = &rect->x;
    *dst++ = x;
    *dst++ = y;
    *dst++ = D_801BFD78->unk78;
    *dst = D_801BFD78->unk7C - D_801BFD78->unk70;
    offset = D_801BFD78->unk70 * sizeof(u16);
    // The match needs the byte offset added first; indexing unk64 swaps the operands.
    func_800BB024(rect, GET_OFFSET(u16, D_801BFD78->unk64.halfPtr, D_801BFD78->unk78 * offset));

    if (D_801BFD78->unk70 != 0) {
        rect = func_801A18C4();
        dst = &rect->x;
        *dst++ = x;
        *dst++ = D_801BFD78->unk7C - D_801BFD78->unk70 + y;
        *dst++ = D_801BFD78->unk78;
        *dst = D_801BFD78->unk70;
        func_800BB024(rect, D_801BFD78->unk64.halfPtr);
    }
}

void func_801A3D0C(void) {
}

#ifdef NON_MATCHING
void func_801A3D14(void) {
    func_801A3D14_scratch *scratch;
    func_801A3D14_value temp;
    func_801A3D14_prim *next;
    s16 *prevDepths;
    func_801A3D14_prim *cur;
    func_801A3D14_prim *prev;
    s32 radius;
    s32 radiusStep;
    s32 angle;
    s32 angleStep;
    s32 heightStep;
    s32 height;
    s32 texU;
    s16 *depths;
    s32 count;
    s16 *args;
    s16 *fade;
    D_801BFD94_Struct *entry;
    D_801BFD94_Struct *wave;
    D_801BFD80_Struct_Unk9C *texture;
    s32 value;
    func_801A3D14_sum sum;
    s32 xy;
    s32 depth;
    s32 prevDepth;

    scratch = (func_801A3D14_scratch *)D_801BFD78;
    if (D_801BFD94->unkB8[3].word == 0) {
        D_801BFD94->unkB8[3].word = -1;
        if (D_801BFD94->unkB8[1].ptr == NULL) {
            D_801BFD94->unkB8[1].ptr = &D_801BFEA4.sv[0].vx;
        }
    }
    args = D_801BFD94->unkB8[0].ptr;
    fade = D_801BFD94->unkB8[1].ptr;
    func_801A2FF4(args[3]);
    entry = func_801A11DC(args[3]);
    scratch->unkF0.word = args[4];
    if (scratch->unkF0.word == 0) {
        wave = NULL;
    } else {
        wave = func_801A11DC(scratch->unkF0.word);
    }
    scratch->unkE0 = (s32 *)(D_801BFD80->unk74.ptr + 2 * FUNC_801A3D14_DEPTHS_SIZE);
    func_801A1BC4(args[5]);
    scratch->unkE4 = scratch->unkF8;
    texture = scratch->unkF0.structPtr;
    value = texture->unk4;
    if (scratch->unkF4 & D_801BFD78_STRUCT_UNKF8_FLAG_80) {
        value *= 2;
    }
    scratch->unk30 = value;
    scratch->unk34 = texture->unk6;
    scratch->unk50 = D_801BFD94->unk8C.pad;
    scratch->unk54 = D_801BFD94->unk94.pad;
    scratch->unk58 = D_801BFD94->unkCC | FUNC_801A3D14_CODE;
    scratch->unk5C = 0;
    scratch->unk60 = (func_801A3D14_prim *)D_801BFD80->unk7C;
    scratch->unk98 = 0;
    scratch->unk9C = 0;
    scratch->unk64 = args[0];
    scratch->unk68 = entry->unk8C.vz << 16;
    scratch->unk6C = 0x10000000 / scratch->unk64;
    scratch->unk70 = args[2];
    scratch->unk74 = D_801BFD94->unk8C.vy;
    scratch->unk7C = D_801BFD94->unk8C.vz << 8;
    value = D_801BFD94->unk94.vx << 8;
    value -= scratch->unk7C;
    scratch->unk78 = value / scratch->unk70;
    scratch->unk20 = D_801BFD94->unk8C.vx << 16;
    scratch->unk24 = (scratch->unk30 << 16) / scratch->unk70;
    scratch->unk28 = 0;
    scratch->unk2C = args[1];
    scratch->unk84 = D_801BFD94->unk94.vy << 8;
    scratch->unk88 = D_801BFD94->unk94.vz << 8;
    scratch->unkAC = args[6];
    scratch->unkB0 = fade[0];
    scratch->unkB2 = fade[1];
    scratch->unkB4 = fade[2];
    scratch->unkB6 = fade[3];
    scratch->unkB8 = 0;
    scratch->unkBA = 256;
    if (wave == NULL) {
        scratch->unkA0.words[0] = 0;
        scratch->unkA0.words[1] = 0;
        scratch->unkA0.words[2] = 0;
    } else {
        scratch->unkA0.half[0] = wave->unk94.vx << 8;
        scratch->unkA0.half[1] = wave->unk94.vy;
        scratch->unkA0.half[2] = wave->unk94.vz;
        scratch->unkA0.half[3] = wave->unk8C.vx;
        scratch->unkA0.half[4] = wave->unk8C.vy;
        scratch->unkA0.half[5] = wave->unk8C.vz;
    }
    scratch->unk90 = entry->unk8C.vx << 16;
    scratch->unk94 = entry->unk8C.vy << 12;
    if (!(scratch->unkAC & FUNC_801A3D14_FLAG_1)) {
        scratch->unk8C = entry->unk94.vz << 16;
        // The original never sets count here, so it tests whatever the stack held. Every script command that draws
        // this sets the flag, and either value of count picks one of two valid buffers.
        count = 0;
    } else {
        temp.word = scratch->unk94;
        value = scratch->unk90;
        sum.word = 0;
        for (count = scratch->unk70; count > 1; count--) {
            value += temp.word;
            sum.word += value;
        }
        scratch->unk8C = (entry->unk94.vz << 16) - sum.word;
    }

    cur = scratch->unk60;
    radius = scratch->unk7C;
    radiusStep = scratch->unk78;
    angle = scratch->unk68;
    angleStep = scratch->unk84;
    height = scratch->unk8C;
    heightStep = scratch->unk90;
    scratch->unk40 = scratch->unkE0;
    texU = scratch->unk20;
    if (count == 0) {
        depths = (s16 *)D_801BFD80->unk74.ptr;
    } else {
        depths = (s16 *)(D_801BFD80->unk74.ptr + FUNC_801A3D14_DEPTHS_SIZE);
    }
    value = angle >> 16;
    scratch->unkC0.vx = (rcos(value) * (radius >> 4)) >> 16;
    scratch->unkC0.vy = (rsin(value) * (radius >> 4)) >> 16;
    if (wave == NULL) {
        scratch->unkC0.vz = height >> 16;
        *scratch->unk40 = height >> 16;
    } else {
        value = (rsin(scratch->unkA0.half[3] * 16) * scratch->unkA0.half[0]) >> 4;
        scratch->unkC0.vz = (value + height) >> 16;
        *scratch->unk40 = (value + height) >> 16;
        scratch->unkA0.half[1] += scratch->unkA0.half[2];
        scratch->unkA0.half[0] += scratch->unkA0.half[1];
        scratch->unkA0.half[4] += scratch->unkA0.half[5];
        scratch->unkA0.half[3] += scratch->unkA0.half[4];
    }
    if (scratch->unkAC & FUNC_801A3D14_FLAG_10) {
        value = scratch->unkC0.vy;
        scratch->unkC0.vy = scratch->unkC0.vz;
        scratch->unkC0.vz = value;
    }
    scratch->unk40++;
    *depths = RotTransPers(&scratch->unkC0, (s32 *)&cur->unk8.x0, &scratch->unkFC, &scratch->unkFC);
    value = texU >> 16;
    value %= scratch->unk30;
    value += scratch->unk98;
    cur->unk8.u0 = cur->unk8.u2 = value;
    cur->unk8.v0 = cur->unk8.v1 = scratch->unk28 + scratch->unk9C;
    func_801A4BAC();
    *(s32 *)&cur->unk8.r0 = *(s32 *)&cur->unk8.r2 = scratch->unkBC;
    next = cur + 1;
    scratch->unk5C++;
    for (count = scratch->unk70; count > 0; count--) {
        radiusStep += scratch->unk74;
        radius += radiusStep;
        angleStep += scratch->unk88;
        angle += angleStep;
        heightStep += scratch->unk94;
        height += heightStep;
        texU += scratch->unk24;
        value = angle >> 16;
        scratch->unkC0.vx = (rcos(value) * (radius >> 4)) >> 16;
        scratch->unkC0.vy = (rsin(value) * (radius >> 4)) >> 16;
        if (wave == NULL) {
            scratch->unkC0.vz = height >> 16;
            *scratch->unk40 = height >> 16;
        } else {
            value = (rsin(scratch->unkA0.half[3] * 16) * scratch->unkA0.half[0]) >> 4;
            scratch->unkC0.vz = (value + height) >> 16;
            *scratch->unk40 = (value + height) >> 16;
            scratch->unkA0.half[1] += scratch->unkA0.half[2];
            scratch->unkA0.half[0] += scratch->unkA0.half[1];
            scratch->unkA0.half[4] += scratch->unkA0.half[5];
            scratch->unkA0.half[3] += scratch->unkA0.half[4];
        }
        if (scratch->unkAC & FUNC_801A3D14_FLAG_10) {
            value = scratch->unkC0.vy;
            scratch->unkC0.vy = scratch->unkC0.vz;
            scratch->unkC0.vz = value;
        }
        scratch->unk40++;
        *depths = RotTransPers(&scratch->unkC0, (s32 *)&next->unk8.x0, &scratch->unkFC, &scratch->unkFC);
        *(s32 *)&cur->unk8.x1 = *(s32 *)&next->unk8.x0;
        func_801A4BAC();
        *(s32 *)&cur->unk8.r1 = *(s32 *)&cur->unk8.r3 = scratch->unkBC;
        *(s32 *)&next->unk8.r0 = *(s32 *)&next->unk8.r2 = scratch->unkBC;
        value = texU >> 16;
        value %= scratch->unk30;
        if (value != 0) {
            value += scratch->unk98;
            temp.word = cur->unk8.u0;
            if (temp.word < value) {
                cur->unk8.u1 = cur->unk8.u3 = value;
                next->unk8.u0 = next->unk8.u2 = value;
            } else {
                next->unk8.u0 = next->unk8.u2 = value;
                cur->unk8.u1 = cur->unk8.u3 = scratch->unk30 + value;
            }
        } else {
            next->unk8.u0 = next->unk8.u2 = scratch->unk98;
            cur->unk8.u1 = cur->unk8.u3 = scratch->unk98 + scratch->unk30;
        }
        next->unk8.v0 = next->unk8.v1 = cur->unk8.v0;
        cur++;
        next++;
        scratch->unk5C++;
    }

    for (; scratch->unk64 > 0; scratch->unk64--) {
        radius = scratch->unk7C;
        radiusStep = scratch->unk78;
        prev = cur - scratch->unk70;
        angleStep = scratch->unk84;
        scratch->unk40 = scratch->unkE0;
        scratch->unk28 += scratch->unk2C;
        scratch->unk68 += scratch->unk6C;
        angle = scratch->unk68;
        value = scratch->unk64 & 1;
        if (value == 0) {
            depths = (s16 *)(D_801BFD80->unk74.ptr + FUNC_801A3D14_DEPTHS_SIZE);
            prevDepths = (s16 *)D_801BFD80->unk74.ptr;
        } else {
            prevDepths = (s16 *)(D_801BFD80->unk74.ptr + FUNC_801A3D14_DEPTHS_SIZE);
            depths = (s16 *)D_801BFD80->unk74.ptr;
        }
        value = angle >> 16;
        scratch->unkC0.vx = (rcos(value) * (radius >> 4)) >> 16;
        scratch->unkC0.vy = (rsin(value) * (radius >> 4)) >> 16;
        scratch->unkC0.vz = *scratch->unk40;
        if (scratch->unkAC & FUNC_801A3D14_FLAG_10) {
            value = scratch->unkC0.vy;
            scratch->unkC0.vy = scratch->unkC0.vz;
            scratch->unkC0.vz = value;
        }
        scratch->unk40++;
        *depths = RotTransPers(&scratch->unkC0, (s32 *)&cur->unk8.x0, &scratch->unkFC, &scratch->unkFC);
        *(s32 *)&prev->unk8.x2 = *(s32 *)&cur->unk8.x0;
        *(s32 *)&cur->unk8.r0 = *(s32 *)&cur->unk8.r2 = *(s32 *)&prev->unk8.r0;
        *(s32 *)&cur->unk8.r1 = *(s32 *)&cur->unk8.r3 = *(s32 *)&prev->unk8.r1;
        cur->unk8.u0 = cur->unk8.u2 = prev->unk8.u0;
        cur->unk8.u1 = cur->unk8.u3 = prev->unk8.u1;
        value = scratch->unk28 % scratch->unk34;
        if (value != 0) {
            value += scratch->unk9C;
            prev->unk8.v2 = prev->unk8.v3 = value;
            cur->unk8.v0 = cur->unk8.v1 = value;
            scratch->unk38 = scratch->unk3C = value;
        } else {
            cur->unk8.v0 = cur->unk8.v1 = scratch->unk9C;
            prev->unk8.v2 = prev->unk8.v3 = scratch->unk9C + scratch->unk34;
            scratch->unk38 = scratch->unk9C;
            scratch->unk3C = scratch->unk9C + scratch->unk34;
        }
        next = cur;
        for (count = scratch->unk70; count > 0; count--) {
            setPrimLen(prev, 16);
            prev->unk8.tag = 0;
            prev->unk3C = 0xE2000000;
            prev->unk40 = 0;
            prev->unk8.tpage = scratch->unk50;
            prev->unk8.clut = scratch->unk54;
            prev->unk4 = scratch->unkE4;
            radiusStep += scratch->unk74;
            radius += radiusStep;
            angleStep += scratch->unk88;
            angle += angleStep;
            value = angle >> 16;
            scratch->unkC0.vx = (rcos(value) * (radius >> 4)) >> 16;
            scratch->unkC0.vy = (rsin(value) * (radius >> 4)) >> 16;
            scratch->unkC0.vz = *scratch->unk40;
            next++;
            if (scratch->unkAC & FUNC_801A3D14_FLAG_10) {
                value = scratch->unkC0.vy;
                scratch->unkC0.vy = scratch->unkC0.vz;
                scratch->unkC0.vz = value;
            }
            scratch->unk40++;
            value = RotTransPers(&scratch->unkC0, (s32 *)&next->unk8.x0, &scratch->unkFC, &scratch->unkFC);
            depth = *depths++;
            prevDepth = *prevDepths++;
            *depths = value;
            sum.word = depth + prevDepth;
            sum.word += value + *prevDepths;
            sum.word /= 4;
            xy = *(s32 *)&next->unk8.x0;
            *(s32 *)&prev->unk8.x3 = *(s32 *)&cur->unk8.x1 = xy;
            *(s32 *)&cur->unk8.r0 = *(s32 *)&cur->unk8.r2 = *(s32 *)&prev->unk8.r0;
            *(s32 *)&cur->unk8.r1 = *(s32 *)&cur->unk8.r3 = *(s32 *)&prev->unk8.r1;
            sum.word >>= 2;
            next->unk8.v0 = next->unk8.v1 = scratch->unk38;
            temp.prim = prev;
            temp.prim->unk8.v2 = temp.prim->unk8.v3 = scratch->unk3C;
            prev = temp.prim + 1;
            next->unk8.u0 = next->unk8.u2 = prev->unk8.u0;
            *(s32 *)&prev->unk8.x2 = xy;
            next->unk8.u1 = next->unk8.u3 = prev->unk8.u1;
            cur++;
            if (sum.word > 0) {
                if (sum.word < 4095) {
                    sum.word *= sizeof(u32);
                    sum.word += (s32)D_801BFD7C->unk4C;
                    addPrim(sum.ptr, temp.prim);
                }
            }
        }
    }
    D_801BFD80->unk7C = (s32)(temp.prim + 1);
}
#else
INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A3D14);
#endif

void func_801A4BAC(void) {
    u32 top;
    s32 red;
    s32 green;
    s32 blue;

    D_801BFD78->unkA0.fields.unk1C = D_801BFD78->unk58;
    top = D_801BFD78->unk58 & 0xFF000000;
    if (D_801BFD78->unkA0.fields.unk16 != 0 && D_801BFD78->unkA0.fields.unk14 <= D_801BFD78->unk5C) {
        if (D_801BFD78->unkA0.fields.unk1A <= 0) {
            D_801BFD78->unkA0.fields.unk1C = top;
        } else {
            red = D_801BFD78->unk58 & 0xFF;
            green = (s32)(D_801BFD78->unk58 & 0xFF00) >> 8; // the match needs the cast for a signed shift
            blue = (D_801BFD78->unk58 >> 16) & 0xFF;
            red = red * D_801BFD78->unkA0.fields.unk1A / 256;
            green = (green * D_801BFD78->unkA0.fields.unk1A / 256) << 8;
            blue = (blue * D_801BFD78->unkA0.fields.unk1A / 256) << 16;
            D_801BFD78->unkA0.fields.unk1C = red | green | blue | top;
        }
        D_801BFD78->unkA0.fields.unk1A += D_801BFD78->unkA0.fields.unk16;
    } else if (D_801BFD78->unkA0.fields.unk12 != 0) {
        if (D_801BFD78->unkA0.fields.unk10 >= D_801BFD78->unk5C) {
            D_801BFD78->unkA0.fields.unk1C = top;
        } else {
            if (D_801BFD78->unkA0.fields.unk18 >= 256) {
                D_801BFD78->unkA0.fields.unk1C = D_801BFD78->unk58;
            } else {
                red = D_801BFD78->unk58 & 0xFF;
                green = (s32)(D_801BFD78->unk58 & 0xFF00) >> 8; // the match needs the cast for a signed shift
                blue = (D_801BFD78->unk58 >> 16) & 0xFF;
                red = red * D_801BFD78->unkA0.fields.unk18 / 256;
                green = (green * D_801BFD78->unkA0.fields.unk18 / 256) << 8;
                blue = (blue * D_801BFD78->unkA0.fields.unk18 / 256) << 16;
                D_801BFD78->unkA0.fields.unk1C = red | green | blue | top;
            }
            D_801BFD78->unkA0.fields.unk18 += D_801BFD78->unkA0.fields.unk12;
        }
    }
}

void func_801A4D84(void) {
}

void func_801A4D8C(void) {
}

void func_801A4D94(void) {
}

void func_801A4D9C(void) {
}

void func_801A4DA4(void) {
}

void func_801A4DAC(void) {
}

void func_801A4DB4(void) {
}

void func_801A4DBC(void) {
}

void func_801A4DC4(void) {
}

void func_801A4DCC(void) {
}

void func_801A4DD4(void) {
}

void func_801A4DDC(void) {
}

void func_801A4DE4(void) {
}

void func_801A4DEC(void) {
}

void func_801A4DF4(void) {
}

void func_801A4DFC(void) {
}

void func_801A4E04(void) {
}

void func_801A4E0C(void) {
}

void func_801A4E14(void) {
}

void func_801A4E1C(void) {
}

void func_801A4E24(void) {
    D_801BFD98 += 4;
}

void func_801A4E3C(void) {
}

void func_801A4E44(void) {
}

void func_801A4E4C(void) {
}

void func_801A4E54(void) {
}

void func_801A4E5C(void) {
}

static void func_801A4E64(D_801BFD94_Struct_UnkBC_Struct *arg0, s16 *arg1, s32 arg2) {
    s32 count;
    u8 *colours;
    func_800BB1B4_arg1 *mesh;
    func_801A4E64_quad *quad;
    func_800BB368_out *vertices;
    func_801A4E64_triangle *triangle;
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
    triangle = (func_801A4E64_triangle *)mesh->unk00;
    count = mesh->unk08;
    vertices = mesh->unk04;
    poly3 = (POLY_GT3 *)D_801BFD80->unk7C;
    colours = D_801BFD80->unk74.ptr + index0 * sizeof(s16);
    // The match needs both loops to count down.
    for (; count > 0; count--) {
        // The indices are turned into byte offsets into the vertices, and later into the colours.
        index0 = (triangle->unk0[0] & FUNC_801A4E64_MASK_FFF) * sizeof(*vertices);
        index1 = (triangle->unk0[1] & FUNC_801A4E64_MASK_FFF) * sizeof(*vertices);
        index2 = (triangle->unk0[2] & FUNC_801A4E64_MASK_FFF) * sizeof(*vertices);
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
            AddPrim(GET_OFFSET(u32, D_801BFD7C->unk4C, depth), poly3);
            poly3++;
        }
        triangle++;
    }
    count = mesh->unk0A;
    poly4 = (POLY_GT4 *)poly3;
    quad = (func_801A4E64_quad *)triangle;
    for (; count > 0; count--) {
        index0 = (quad->unk0[0] & FUNC_801A4E64_MASK_FFF) * sizeof(*vertices);
        index1 = (quad->unk0[1] & FUNC_801A4E64_MASK_FFF) * sizeof(*vertices);
        index2 = (quad->unk0[2] & FUNC_801A4E64_MASK_FFF) * sizeof(*vertices);
        index3 = (quad->unk0[3] & FUNC_801A4E64_MASK_FFF) * sizeof(*vertices);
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
            AddPrim(GET_OFFSET(u32, D_801BFD7C->unk4C, depth), poly4);
            poly4++;
        }
        quad++;
    }
    D_801BFD80->unk7C = (s32)poly4;
}

void func_801A5304(void) {
}

void func_801A530C(void) {
}

void func_801A5314(void) {
}

void func_801A531C(void) {
}

void func_801A5324(void) {
}

void func_801A532C(void) {
}

static void func_801A5334(s32 arg0, u32 *arg1) {
    if (arg0 < FUNC_801A5334_COUNT) {
        link_func_801A3F88((u32 *)(arg0 * 4 + (s32)D_801BFD7C->unk4C), arg1);
    }
}

void func_801A5398(void) {
}

void func_801A53A0(void) {
}

void func_801A53A8(void) {
}

void func_801A53B0(void) {
}

void func_801A53B8(void) {
}

void func_801A53C0(void) {
}

void func_801A53C8(void) {
}

void func_801A53D0(void) {
}

void func_801A53D8(void) {
}

void func_801A53E0(void) {
}

void func_801A53E8(void) {
}

void func_801A53F0(void) {
}

void func_801A53F8(void) {
}

void func_801A5400(void) {
}

void func_801A5408(void) {
}

void func_801A5410(void) {
}

void func_801A5418(void) {
}

void func_801A5420(void) {
    DR_STP *stp = (DR_STP *)D_801BFD80->unk7C;
    DR_MOVE *move;
    DRAWENV *env = &D_800FA508[D_800E3F78];
    s32 x;
    s32 y;
    s32 i;

    SetDrawStp(stp, 0);
    AddPrim(&D_801BFD7C->unk4C[1], stp);
    move = (DR_MOVE *)(stp + 1);
    x = D_801BFD78->unkF0.fields.unk0.word;
    y = D_801BFD78->unkF0.fields.unk4;
    D_801BFD78->unkF0.rects.unk8.rect.x = env->clip.x;
    D_801BFD78->unkF0.rects.unk8.rect.y = env->clip.y;
    D_801BFD78->unkF0.rects.unk8.words[1] = (224 << 16) | 64;
    for (i = 0; i < 5; i++) {
        SetDrawMove(move, &D_801BFD78->unkF0.rects.unk8.rect, x, y);
        x += 64;
        AddPrim(&D_801BFD7C->unk4C[1], move);
        move++;
        D_801BFD78->unkF0.rects.unk8.words[0] += 64;
    }
    stp = (DR_STP *)move;
    SetDrawStp(stp, 1);
    AddPrim(&D_801BFD7C->unk4C[1], stp);
    stp++;
    D_801BFD80->unk7C = (s32)stp;
}

#ifdef NON_MATCHING
void func_801A5588(void) {
    func_801A5588_scratch *scratch = (func_801A5588_scratch *)D_801BFD78;
    s16 *position = D_801BFD94->unkB8[0].ptr;
    POLY_FT4 *poly;
    s32 y;
    s32 i;

    scratch->unk90 = position[0];
    scratch->unk94 = position[1];
    if (D_801BFD94->unkB8[3].word == 0) {
        D_801BFD94->unkB8[3].word = -1;
    } else {
        poly = (POLY_FT4 *)D_801BFD80->unk7C;
        scratch->unk80 = ((scratch->unk90 & FUNC_801A5588_MASK_3C0) >> 6) | ((position[1] & FUNC_801A5588_FLAG_100) >> 4) | D_801BFD94->unk8C.pad | FUNC_801A5588_TPAGE_FLAG_100;
        scratch->unk84 = D_801BFD94->unkCC | FUNC_801A5588_CODE_FT4;
        scratch->unk60 = D_801BFD94->unk94.vx;
        scratch->unk64 = D_801BFD94->unk94.vy;
        for (i = 0; i < 5; i++) {
            setlen(poly, 9);
            *(s32 *)&poly->r0 = scratch->unk84;
            poly->tpage = scratch->unk80;
            poly->x0 = poly->x2 = scratch->unk60 + i * 64;
            poly->x1 = poly->x3 = scratch->unk60 + 64 + i * 64;
            poly->y0 = poly->y1 = scratch->unk64;
            y = scratch->unk64 + 224;
            setUV4(poly, 0, 0, 64, 0, 0, 224, 64, 224);
            poly->y2 = poly->y3 = y;
            AddPrim(&D_801BFD7C->unk4C[2], poly);
            scratch->unk80++;
            poly++;
        }
        D_801BFD80->unk7C = (s32)poly;
    }
    D_801BFD78->unkF0.fields.unk0.word = scratch->unk90;
    D_801BFD78->unkF0.fields.unk4 = scratch->unk94;
    func_801A5420();
}
#else
INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A5588);
#endif

void func_801A5778(void) {
}

void func_801A5780(void) {
}

void func_801A5788(void) {
}

void func_801A5790(void) {
}

void func_801A5798(void) {
}

void func_801A57A0(void) {
    s32 value; // the match needs one local for both the frame count and the limit worked out from it
    s32 index;
    func_801A57A0_source source;
    s32 count;
    EffectAnim *anim;

    source.entry = D_801BFD94;
    if (source.entry->unkB8[1].word == 0) {
        value = source.entry->unkB8[0].ptr[0];
        source.entry->unkB8[2].word = 0;
        source.entry->unkB8[0].word = value;
        anim = D_801BFD80->unkCC;
        source.entry->unkB8[3].word = anim->unk010;
    }
    index = D_801BFD94->unkB8[2].word;
    count = D_801BFD94->unkB8[3].word;
    if (index < count) {
        // The match needs value worked out in three steps.
        value = index + 1;
        value *= D_801BFD94->unkB8[0].word;
        value /= count + 1;
        anim = D_801BFD80->unkCC;
        source.parts = anim->parts;
        if (D_801BFD94->unkB8[1].word >= value) {
            func_800BFE1C(&source.parts[index]);
            D_801BFD94->unkB8[2].word++;
        }
        D_801BFD94->unkB8[1].word++;
    }
}

void func_801A58D4(void) {
    D_801BFD94->unk18.bytes[0] = 0;
    D_801BFD94->unk48 = 0;
    func_801A1188(4);
    D_801BFD98++;
}

void func_801A5918(void) {
    POLY_F4 *poly;
    DR_MODE *mode;
    s32 depth = 0;
    s32 red;
    s32 green;
    s32 blue;
    u32 colour;

    if (D_801BFD94->unkDE & 0x60) {
        depth = D_801BFD94->unkB8[2].word;
    }
    ((func_801A5DCC_view *)D_801BFD78)->unkF0.word = getTPage(0, 1, 0, 0);
    red = D_801BFD94->unk94.vx;
    green = D_801BFD94->unk94.vy;
    blue = D_801BFD94->unk94.vz;
    if (red < 0) {
        red = -red;
        ((func_801A5DCC_view *)D_801BFD78)->unkF0.word = getTPage(0, 2, 0, 0);
        if (red > 255) {
            red = 255;
        }
    } else if (red > 255) {
        red = 255;
    }
    if (green < 0) {
        green = -green;
        ((func_801A5DCC_view *)D_801BFD78)->unkF0.word = getTPage(0, 2, 0, 0);
        if (green > 255) {
            green = 255;
        }
    } else if (green > 255) {
        green = 255;
    }
    if (blue < 0) {
        blue = -blue;
        ((func_801A5DCC_view *)D_801BFD78)->unkF0.word = getTPage(0, 2, 0, 0);
        if (blue > 255) {
            blue = 255;
        }
    } else if (blue > 255) {
        blue = 255;
    }
    green <<= 8;
    blue <<= 16;
    poly = (POLY_F4 *)D_801BFD80->unk7C;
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
    link_func_801A3F88(&D_801BFD7C->unk4C[depth], poly);
    poly++;
    mode = (DR_MODE *)poly;
    SetDrawMode(mode, 0, 0, ((func_801A5DCC_view *)D_801BFD78)->unkF0.word, NULL);
    link_func_801A3F88(&D_801BFD7C->unk4C[0], mode);
    mode++;
    D_801BFD80->unk7C = (s32)mode;
}

void func_801A5B20(void) {
}

void func_801A5B28(void) {
}

void func_801A5B30(void) {
}

void func_801A5B38(void) {
}

void func_801A5B40(void) {
    D_801BFD78->unk48 = 0;
    D_801BFD78->unk44.word = 0;
    D_801BFD78->unk40 = 0;
    D_801BFD78->unk4C = D_801BFD94->unkB8[1].ptr;
    func_801A299C();
    func_801A5DCC(NULL);
}

void func_801A5B88(void) {
    D_801BFD78->unk4C = D_801BFD94->unkB8[1].ptr;
    D_801BFD78->unk48 = 0;
    D_801BFD78->unk44.word = 0;
    D_801BFD78->unk40 = 0;
    func_801A2A48();
    func_801A5DCC(NULL);
}

void func_801A5BD0(void) {
    s16 *dest;

    D_801BFD78->unk4C = D_801BFD94->unkB8[1].ptr;
    D_801BFD78->unk48 = 0;
    D_801BFD78->unk44.word = 0;
    D_801BFD78->unk40 = 0;
    func_801A2CE8();
    dest = D_801BFD78->unk20.half;
    dest[0] = D_801BFD94->unk94.vx;
    dest[1] = D_801BFD94->unk94.vy;
    dest[2] = D_801BFD94->unk94.vz;
    dest[3] = D_801BFD94->unkB8[2].half[1];
    func_801A5DCC(dest);
}

void func_801A5C58(void) {
    MATRIX *matrix;
    D_801BFD78_Struct *unk5C;

    SetRotMatrix(&D_801BFF24[0].mtx);
    SetTransMatrix(&D_801BFF24[0].mtx);
    gte_ldv0(&D_801BFD94->unk94);
    gte_rt();
    gte_mvlvtr();
    matrix = &D_801BFD78->unk20.mtx;
    RotMatrix(&D_801BFD94->unk8C, matrix);
    MulMatrix2(&D_801BFF24[0].mtx, matrix);
    SetRotMatrix(matrix);
    unk5C = D_801BFD78;
    unk5C->unk40 = unk5C->unk44.word = unk5C->unk48 = D_801BFD94->unkB8[0].word;
    unk5C->unk4C = D_801BFD94->unkB8[1].ptr;
    func_801A5DCC(NULL);
}

void func_801A5D3C(void) {
    D_801BFD94_Struct *src = D_801BFD94;
    SVECTOR *rotation = &D_801BFD78->unk90.sv;

    rotation->vx = src->unk8C.vx;
    rotation->vy = src->unk8C.vy;
    rotation->vz = 0;
    func_801A2F20(&src->unk94, rotation, src->unk8C.vz * 16, 0);
    D_801BFD78->unk48 = 0;
    D_801BFD78->unk44.word = 0;
    D_801BFD78->unk40 = 0;
    D_801BFD78->unk4C = D_801BFD94->unkB8[1].ptr;
    func_801A5DCC(NULL);
}

void func_801A5DC4(void) {
}

#ifdef NON_MATCHING
void func_801A5DCC(s16 *arg0) {
    func_801A5DCC_view *view = (func_801A5DCC_view *)D_801BFD78;
    func_801A5DCC_mesh *mesh;
    func_801A5DCC_mesh *mesh0;
    func_801A5DCC_mesh *mesh1;
    func_801A5DCC_vertex *out;
    D_801BFD94_Struct *entry;
    SVECTOR *source;
    SVECTOR *from;
    SVECTOR *to;
    SVECTOR *cues;
    SVECTOR *result;
    SVECTOR vert;
    s16 *part;
    func_801A5DCC_part *group;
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

    view->unk60 = (void *)D_801BFD80->unk7C;
    view->unk50 = D_801BFD94->unk8C.pad | 0xE1000200;
    view->unk54 = D_801BFD94->unk94.pad;
    view->unk84 = D_801BFD94->unkCC & FUNC_801A17B8_MASK_2FFFFFF;
    view->unk8C = view->unk84 & D_801BFD94_STRUCT_UNKCC_FLAG_2000000;
    view->unk5C = D_801BFD7C->unk4C;
    view->unk90 = D_801BFD94->unkDE;
    view->unk94 = D_801BFD94->unkB8[2].half[0];
    view->unk98 = (u16)D_801BFD94->unk9E;
    mesh = (func_801A5DCC_mesh *)D_801BFD94->unkD8;
    view->unk68 = mesh;
    view->unk6C = GET_OFFSET(void, mesh, mesh->unk8);
    view->unk74 = GET_OFFSET(SVECTOR, mesh, mesh->unk14);
    view->unk78 = GET_OFFSET(SVECTOR, mesh, mesh->unk1C);
    view->unk7C = (func_801A5DCC_vertex *)D_801BFD80->unk74.word;
    view->unk80 = (SVECTOR *)&view->unk7C[mesh->unk18];
    view->unk88 = &view->unk80[mesh->unk20];
    if (view->unk4C != NULL) {
        part = view->unk4C;
        entry = func_801A11DC(part[0]);
        mesh0 = (func_801A5DCC_mesh *)func_801A16FC(part[1]);
        mesh1 = (func_801A5DCC_mesh *)func_801A16FC(part[2]);
        view = (func_801A5DCC_view *)D_801BFD78;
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
        view = (func_801A5DCC_view *)D_801BFD78;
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
    view = (func_801A5DCC_view *)D_801BFD78;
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
        if (!(D_801BFD94->unk4C & 0x2)) {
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
    if (D_801BFD94->unkE1 != 0) {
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
        view = (func_801A5DCC_view *)D_801BFD78;
        group = view->unk6C;
        if (group->unk2 == -1) {
            break;
        }
        view->unk70 = group->unk2;
        view->unk6C = group + 1;
        type = group->unk0;
        view->unk58 = (u8 *)view->unk6C + D_801B09F8[type] * view->unk70;
        if (D_801BFD94->unk4C & 0x2) {
            type += 20;
        }
        if (D_801BFD94->unk4C & 0x4) {
            type += 40;
        }
        D_801B0908[type]();
        view = (func_801A5DCC_view *)D_801BFD78;
        view->unk6C = view->unk58;
    }
    D_801BFD80->unk7C = (s32)view->unk60;
}
#else
INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A5DCC);
#endif

void func_801A6688(void) {
}

void func_801A6690(void) {
}

void func_801A6698(void) {
}

void func_801A66A0(void) {
}

void func_801A66A8(void) {
}

void func_801A66B0(void) {
}

#ifdef NON_MATCHING
void func_801A66B8(void) {
    func_801A5DCC_view *view;
    func_801A5DCC_vertex *verts[3];
    s32 xy[3];
    func_801A66B8_record *record;
    func_801A66B8_prim *poly;
    u32 *ot;
    u32 *table;
    s32 bothSides;
    s32 count;
    s32 clip;
    s32 flags;
    s32 depth;
    u32 colour;
    s32 i;

    func_801A7438(((func_801A5DCC_view *)D_801BFD78)->unk84);
    view = (func_801A5DCC_view *)D_801BFD78;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_801A5DCC_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 3; i++) {
            verts[i] = GET_OFFSET(func_801A5DCC_vertex, view->unk7C, record->unk4[i]);
            xy[i] = verts[i]->unk0;
        }
        poly->unk10 = xy[0];
        poly->unk14 = xy[1];
        poly->unk18 = xy[2];
        if (!bothSides) {
            gte_ldsxy3(xy[0], xy[1], xy[2]);
            gte_nclip();
            gte_stopz(&clip);
            if (clip < 0) {
                continue;
            }
        }
        flags = verts[0]->unk4.word | verts[1]->unk4.word | verts[2]->unk4.word;
        if ((flags >> 16) & FUNC_801A5DCC_CLIP_MASK) {
            continue;
        }
        depth = ((verts[0]->unk4.word + verts[1]->unk4.word + verts[2]->unk4.word) & 0xFFFF) / 3;
        ot = &table[(depth & 0x3FFC) >> 2];
        setlen(poly, 6);
        poly->unk8 = 0;
        colour = record->unk0 | 0x20000000 | view->unk8C;
        gte_ldrgb(&colour);
        gte_nccs();
        poly->unk4 = view->unk50;
        gte_strgb(&poly->unkC);
        addPrim(ot, poly);
        poly = (func_801A66B8_prim *)PSX_LINK_ADDR(poly) + 1;
    } while (record++, --count > 0);
    view->unk60 = poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A66B8);
#endif

#ifdef NON_MATCHING
void func_801A684C(void) {
    func_801A5DCC_view *view;
    func_801A5DCC_vertex *verts[3];
    func_801A684C_record *record;
    func_801A684C_prim *poly;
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

    func_801A7438(((func_801A5DCC_view *)D_801BFD78)->unk84);
    view = (func_801A5DCC_view *)D_801BFD78;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_801A5DCC_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 3; i++) {
            verts[i] = GET_OFFSET(func_801A5DCC_vertex, view->unk7C, record->unkC[i]);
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
        if ((flags >> 16) & FUNC_801A5DCC_CLIP_MASK) {
            continue;
        }
        depth = ((verts[0]->unk4.word + verts[1]->unk4.word + verts[2]->unk4.word) & 0xFFFF) / 3;
        ot = &table[(depth & 0x3FFC) >> 2];
        setlen(poly, 8);
        poly->unk8 = 0;
        colour = record->unk0[0] | 0x30000000 | view->unk8C;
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
        addPrim(ot, poly);
        poly = (func_801A684C_prim *)PSX_LINK_ADDR(poly) + 1;
    } while (record++, --count > 0);
    view->unk60 = poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A684C);
#endif

#ifdef NON_MATCHING
void func_801A6A10(void) {
    func_801A5DCC_view *view;
    func_801A5DCC_vertex *verts[3];
    s32 xy[3];
    func_801A6A10_record *record;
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

    func_801A7438(((func_801A5DCC_view *)D_801BFD78)->unk84);
    view = (func_801A5DCC_view *)D_801BFD78;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_801A5DCC_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 3; i++) {
            verts[i] = GET_OFFSET(func_801A5DCC_vertex, view->unk7C, record->unkA[i]);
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
        if ((flags >> 16) & FUNC_801A5DCC_CLIP_MASK) {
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
INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A6A10);
#endif

#ifdef NON_MATCHING
void func_801A6BE4(void) {
    func_801A5DCC_view *view;
    func_801A5DCC_vertex *verts[3];
    s32 xy[3];
    func_801A6BE4_record *record;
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

    func_801A7438(((func_801A5DCC_view *)D_801BFD78)->unk84);
    view = (func_801A5DCC_view *)D_801BFD78;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_801A5DCC_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 3; i++) {
            verts[i] = GET_OFFSET(func_801A5DCC_vertex, view->unk7C, record->unk12[i]);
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
        if ((flags >> 16) & FUNC_801A5DCC_CLIP_MASK) {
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
INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A6BE4);
#endif

void func_801A6DD8(void) {
}

void func_801A6DE0(void) {
}

void func_801A6DE8(void) {
}

void func_801A6DF0(void) {
}

void func_801A6DF8(void) {
}

void func_801A6E00(void) {
}

void func_801A6E08(void) {
}

#ifdef NON_MATCHING
void func_801A6E10(void) {
    func_801A5DCC_view *view;
    func_801A5DCC_vertex *verts[4];
    s32 xy[4];
    func_801A6E10_record *record;
    func_801A6E10_prim *poly;
    u32 *ot;
    u32 *table;
    s32 bothSides;
    s32 count;
    s32 clip;
    s32 flags;
    s32 depth;
    u32 colour;
    s32 i;

    func_801A7438(((func_801A5DCC_view *)D_801BFD78)->unk84);
    view = (func_801A5DCC_view *)D_801BFD78;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_801A5DCC_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 4; i++) {
            verts[i] = GET_OFFSET(func_801A5DCC_vertex, view->unk7C, record->unk10[i]);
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
        if ((flags >> 16) & FUNC_801A5DCC_CLIP_MASK) {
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
        poly = (func_801A6E10_prim *)PSX_LINK_ADDR(poly) + 1;
    } while (record++, --count > 0);
    view->unk60 = poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A6E10);
#endif

#ifdef NON_MATCHING
void func_801A6FF0(void) {
    func_801A5DCC_view *view;
    func_801A5DCC_vertex *verts[4];
    func_801A6FF0_record *record;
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

    func_801A7438(((func_801A5DCC_view *)D_801BFD78)->unk84);
    view = (func_801A5DCC_view *)D_801BFD78;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_801A5DCC_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 4; i++) {
            verts[i] = GET_OFFSET(func_801A5DCC_vertex, view->unk7C, record->unkC[i]);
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
        if ((flags >> 16) & FUNC_801A5DCC_CLIP_MASK) {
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
INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A6FF0);
#endif

#ifdef NON_MATCHING
void func_801A71D4(void) {
    func_801A5DCC_view *view;
    func_801A5DCC_vertex *verts[4];
    func_801A71D4_record *record;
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

    func_801A7438(((func_801A5DCC_view *)D_801BFD78)->unk84);
    view = (func_801A5DCC_view *)D_801BFD78;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_801A5DCC_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 4; i++) {
            verts[i] = GET_OFFSET(func_801A5DCC_vertex, view->unk7C, record->unk18[i]);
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
        if ((flags >> 16) & FUNC_801A5DCC_CLIP_MASK) {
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
INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A71D4);
#endif

void func_801A7400(void) {
}

void func_801A7408(void) {
}

void func_801A7410(void) {
}

void func_801A7418(void) {
}

void func_801A7420(void) {
}

void func_801A7428(void) {
}

void func_801A7430(void) {
}

void func_801A7438(u32 arg0) {
    func_801A77DC_view *view = (func_801A77DC_view *)D_801BFD78;
    func_801A77DC_view *vectorView; // reusing view for the last block swaps two registers and breaks the match

    view->unkC0[1].wordArray[0] = ONE;
    view->unkC0[1].wordArray[1] = ONE << 16;
    view->unkC0[1].wordArray[2] = 0;
    view->unkC0[1].wordArray[3] = ONE;
    view->unkC0[1].wordArray[4] = 0;
    SetLightMatrix(&view->unkC0[1].mtx);
    view = (func_801A77DC_view *)D_801BFD78;
    view->unkC0[1].wordArray[0] = (arg0 & 0xFF) << 5;
    view->unkC0[1].wordArray[1] = (arg0 & 0xFF00) << 13;
    view->unkC0[1].wordArray[3] = ((arg0 >> 16) & 0xFF) << 5;
    SetColorMatrix(&view->unkC0[1].mtx);
    SetBackColor(0, 0, 0);
    vectorView = (func_801A77DC_view *)D_801BFD78;
    vectorView->unkC0[1].wordArray[0] = (ONE << 16) | ONE;
    vectorView->unkC0[1].wordArray[1] = ONE;
    gte_ldv0(&vectorView->unkC0[1]);
}

void func_801A74F8(void) {
}

void func_801A7500(void) {
}

void func_801A7508(void) {
}

void func_801A7510(void) {
}

void func_801A7518(void) {
}

void func_801A7520(void) {
}

void func_801A7528(void) {
}

void func_801A7530(void) {
}

void func_801A7538(void) {
}

void func_801A7540(void) {
}

void func_801A7548(void) {
}

void func_801A7550(void) {
}

void func_801A7558(void) {
}

void func_801A7560(void) {
}

void func_801A7568(void) {
}

void func_801A7570(void) {
    D_801C08E4_Struct *matrices = D_801C08E4; // indexing the array directly swaps two registers and breaks the match

    SetRotMatrix(&matrices[D_801BFD94->unkDE & D_801BFD94_STRUCT_UNKDE_MASK_3].mtx);
}

void func_801A75AC(void) {
    D_801C08E4_Struct *src = D_801C08E4;
    D_801C08E4_Struct *dst;
    s32 i;

    // The match needs the index added in its own statement; &matrices[...] as in func_801A7570 reorders the loads.
    src += D_801BFD94->unkDE & D_801BFD94_STRUCT_UNKDE_MASK_3;
    dst = &D_801BFD78->unkD0;
    /**
     * Copies the rotation a word at a time, without the translation. The match needs i to count bytes:
     * indexing an s32 array, in a union or through s32 pointers, makes gcc walk two pointers instead.
     */
    for (i = 0; i < FUNC_801A75AC_SIZE; i += sizeof(s32)) {
        *(s32 *)&dst->bytes[i] = *(s32 *)&src->bytes[i];
    }
    D_801BFD78->unkF0.vec.vx = D_801BFD78->unkF0.vec.vy = D_801BFD78->unkF0.vec.vz = D_801BFD94->unkB8[0].word << 4;
    ScaleMatrix(&dst->mtx, &D_801BFD78->unkF0.vec);
    SetRotMatrix(&dst->mtx);
}

void func_801A7654(void) {
}

void func_801A765C(void) {
}

void func_801A7664(void) {
}

void func_801A766C(void) {
    func_801A77DC_view *view = (func_801A77DC_view *)D_801BFD78;
    D_801BFF24_Struct *entry = func_801A13B4(D_801BFD94->unk9C);
    D_801BFD78_Struct_Unk20 *unkC0 = &view->unkC0[0];
    // Using view here breaks the match: D_801BFD78 has to be read again after the call.
    MATRIX *matrix = &((func_801A77DC_view *)D_801BFD78)->unkC0[1].mtx;

    unkC0->parts.unk10.vx = D_801BFD94->unk8C.vx << 4;
    unkC0->parts.unk10.vy = D_801BFD94->unk8C.vy << 4;
    unkC0->parts.unk10.vz = ONE;
    unkC0->parts.unk0.vx = 0x400;
    unkC0->parts.unk0.vy = 0;
    unkC0->parts.unk0.vz = D_801BFD94->unk8C.vz;
    RotMatrix(&unkC0->parts.unk0, matrix);
    MulMatrix2(&entry->mtx, matrix);
    ScaleMatrix(matrix, &unkC0->parts.unk10);
    SetRotMatrix(matrix);
}

void func_801A7728(void) {
    D_801BFD78_Struct *unk5C = D_801BFD78;
    D_801BFF24_Struct *entry = func_801A13B4(D_801BFD94->unk9C);
    D_801BFD78_Struct_Unk20 *unk20 = &unk5C->unk20;
    MATRIX *matrix;

    unk20->parts.unk10.vx = D_801BFD94->unk8C.vx << 4;
    unk20->parts.unk10.vy = D_801BFD94->unk8C.vx << 4;
    unk20->parts.unk10.vz = ONE;
    unk20->parts.unk0.vx = 0;
    unk20->parts.unk0.vy = D_801BFD94->unk8C.vy;
    unk20->parts.unk0.vz = D_801BFD94->unk8C.vz;
    matrix = func_801A1440(&unk20->parts.unk0, 1);
    MulMatrix2(&entry->mtx, matrix);
    ScaleMatrix(matrix, &unk20->parts.unk10);
    SetRotMatrix(matrix);
}

void func_801A77DC(void) {
    func_801A77DC_view *view = (func_801A77DC_view *)D_801BFD78;
    D_801BFD78_Struct_Unk20 *unkC0 = &view->unkC0[0];
    MATRIX *matrix;
    // Holds the matrix pointer too: the match needs one variable for the scale values and the pointer.
    s32 value;

    value = D_801BFD94->unk8C.vx << 4;
    unkC0->parts.unk10.vx = value;
    value = D_801BFD94->unk8C.vy << 4;
    unkC0->parts.unk10.vy = value;
    unkC0->parts.unk10.vz = ONE;
    unkC0->parts.unk0.vx = 0;
    unkC0->parts.unk0.vy = 0;
    unkC0->parts.unk0.vz = D_801BFD94->unk8C.vz;
    matrix = &view->unkC0[1].mtx;
    value = (s32)&D_801C08E4[D_801BFD94->unkDE & D_801BFD94_STRUCT_UNKDE_MASK_3];
    RotMatrix(&unkC0->parts.unk0, matrix);
    MulMatrix2((MATRIX *)value, matrix);
    ScaleMatrix(matrix, &unkC0->parts.unk10);
    SetRotMatrix(matrix);
}

void func_801A7894(void) {
    D_801BFD94_Struct_UnkD0 *entry;
    D_801BFF24_Struct *matrix;
    s32 value; // The match needs one variable for all of its values, the D_801B0A0C index too.

    if (D_801BFD7C->unk45 == 0) {
        value = D_801BFD94->unkCA;
        if (value >= 0) {
            D_801BFD94->unkDC -= value;
            if (D_801BFD94->unkDC <= 0) {
                entry = D_801BFD94->unkD0;
                value = entry->unk0;
                D_801BFD94->unkD8 = GET_OFFSET(s32, D_801BFD94->unkE4, value);
                D_801BFD94->unkDC += entry->unk4;
                value = entry->unk6;
                if (value != 0) {
                    if (value == 1) {
                        D_801BFD94->unk1C = 0;
                        func_801A10EC(D_801BFD7C->unk42);
                        D_801BFD78->unk0--;
                        return;
                    }
                    if (value == 2) {
                        entry = D_801BFD94->unkD4 - 1;
                    }
                }
                D_801BFD94->unkD0 = entry + 1;
            }
        }
    }
    matrix = func_801A13B4(D_801BFD94->unk9C);
    SetRotMatrix(&matrix->mtx);
    SetTransMatrix(&matrix->mtx);
    gte_ldv0(&D_801BFD94->unk94);
    gte_rt();
    gte_mvlvtr();
    value = D_801BFD94->unk1E;
    D_801B0A0C[value]();
    D_801BFD78->unk90.words.unk0 = D_801BFD94->unkD8;
    D_801BFD78->unk90.words.unk4 = D_801BFD94->unk8C.pad;
    D_801BFD78->unk90.words.unk8 = D_801BFD94->unkCC;
    D_801BFD78->unk90.words.unkC = D_801BFD94->unk94.pad;
    func_801A7A70();
}

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
} func_801A7A70_corners;

void func_801A7A70(void) {
    func_801A7A70_corners *corners = (func_801A7A70_corners *)((func_801A7A70_view *)D_801BFD78)->unkE0.corners;
    POLY_FT4 *poly = (POLY_FT4 *)D_801BFD80->unk7C;
    func_801A7A70_record *record;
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

    record = (func_801A7A70_record *)D_801BFD78->unk90.words.unk0;
    count = *(s32 *)record;
    record = (func_801A7A70_record *)((s32 *)record + 1);
    corners->unk10.vz = corners->unk18.vz = corners->unk0.vz = corners->unk8.vz = 0;
    // The original's loop ends on 0, so a count below 0 wouldn't stop it either.
    for (; count != 0; count--) {
        value = record->unk10;
        if (value == 128) {
            colour = D_801BFD78->unk90.words.unk8 | 0x2C000000;
        } else if (D_801BFD94->unkDE & 0x8) {
            colour = D_801BFD78->unk90.words.unk8 | 0x2C000000;
        } else {
            wide = value << 8;
            wide |= value;
            wide <<= 8;
            wide |= value;
            size = D_801BFD94->unkCC;
            value = size & D_801BFD94_STRUCT_UNKCC_FLAG_2000000;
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
        gte_stotz(&((func_801A7A70_view *)D_801BFD78)->unkE0.depths[0]);
        gte_ldv0(&corners->unk18);
        gte_rtps();
        gte_stsxy(&poly->x3);
        gte_stszotz(&((func_801A7A70_view *)D_801BFD78)->unkE0.depths[1]);
        sum = ((func_801A7A70_view *)D_801BFD78)->unkE0.depths[0] + ((func_801A7A70_view *)D_801BFD78)->unkE0.depths[1];
        value = sum / 2 >> 2;
        link_func_801A3F88(&D_801BFD7C->unk4C[value], poly);
        if (D_801BFD94->unkDE & 0x4) {
            value = poly->tpage = D_801BFD78->unk90.sv.vz;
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
    D_801BFD80->unk7C = (s32)poly;
}

void func_801A7DD4(void) {
}

void func_801A7DDC(void) {
}

void func_801A7DE4(void) {
    s32 count = D_801BFD98[1];
    D_801BFD94_Struct_UnkB8_Struct *block;
    D_801BFD78_Struct_Unk44 *record;

    block = func_801A1604(count * sizeof(D_801BFD78_Struct_Unk44) + sizeof(D_801BFD94_Struct_UnkB8_Struct));
    D_801BFD94->unkB8[0].structPtr = block;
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
    func_801A1188(6);
    D_801BFD98 += 2;
}

void func_801A7E90(void) {
    D_801BFD94_Struct *source;
    D_801BFD94_Struct_UnkB8_Struct *block;
    D_801BFD78_Struct_Unk44 *record;
    D_801BFD78_Struct_Unk44_Words *words;
    s32 index; // The match needs this reused as the byte counter of the loop that clears words.
    s32 value; // The match needs one variable for both of the script's halfwords.
    s32 color;

    if (D_801BFD7C->unk4A & D_801BFD7C_STRUCT_UNK4A_FLAG_1000) {
        value = D_801BFD98[1];
        source = func_801A11DC(value);
        if (source == D_801BFD80->unk90) {
            goto end; // Repeating the last statement here and returning breaks the match.
        }
        D_801BFD98++;
    } else {
        source = D_801BFD94;
    }
    block = source->unkB8[0].structPtr;
    index = block->unk2;
    block->unk2 = index + 1;
    index %= block->unk0;
    block->unk8 = source->unk18.bytes[0];
    // The match needs the byte offset added first; indexing unk10 adds the header size to the index instead.
    record = GET_OFFSET(D_801BFD94_Struct_UnkB8_Struct, block, index * sizeof(D_801BFD78_Struct_Unk44))->unk10;
    record->unk0 = 1;
    record->unk2 = 0;
    value = D_801BFD98[1];
    record->unk4 = GET_OFFSET(s16, D_801BFD98, value);
    D_801BFD78->unk20.words.unk18 = 0;
    D_801BFD78->unk20.words.unk1C = 0;
    // The match needs index to count bytes; indexing the words makes gcc count down by one instead of four.
    words = &record->unk10.wordArrays.unk10;
    for (index = 0; index < (s32)sizeof(*words); index += sizeof(s32)) {
        *(s32 *)&words->bytes[index] = 0;
    }
    record->unk10.words.unk4.words[0] = D_801BFD94->unk94.vx << 8;
    record->unk10.words.unk4.words[1] = D_801BFD94->unk94.vy << 8;
    record->unk10.words.unk4.words[2] = D_801BFD94->unk94.vz << 8;
    record->unk40 = source->unk8C.pad;
    record->unk48 = source->unk94.pad;
    // The match needs unkCC read in its own statement, before the two stores.
    color = source->unkCC;
    record->unk3C.word = 0;
    record->unk37 = 1;
    record->unk38.word =
        color & (D_801BFD94_STRUCT_UNKCC_FLAG_2000000 | D_801BFD94_STRUCT_UNKCC_MASK_FFFFFF);
end:
    D_801BFD98 += 2;
}

void func_801A8048(void) {
    D_801BFD94_Struct_UnkB8_Struct *block;
    D_801BFD78_Struct_Unk44 *record;
    D_801BFD94_Struct_UnkD0 *entry;
    D_801C08E4_Struct *matrices;
    // Holds two of the record's pointers and the matrix pointer too: the match needs one variable for all of them.
    s32 value;

    D_801BFD7C->unk3E = 0;
    D_801BFD78->unk20.words.unk18 = 0;
    D_801BFD78->unk20.words.unk1C = 0;
    D_801BFD78->unk20.words.unk4 = D_801BFD94->unkC8;
    D_801BFD78->unk20.words.unk8 = D_801BFD94->unkCA;
    D_801BFD78->unk20.words.unk10 = func_801A13B4(D_801BFD94->unk9C);
    block = D_801BFD94->unkB8[0].structPtr;
    record = block->unk10;
    D_801BFD78->unk44.ptr = record;
    D_801BFD78->unk20.words.unk0 = block->unk0;
    D_801BFD78->unk20.words.unk14 = block->unk8;
    for (; D_801BFD78->unk20.words.unk0 > 0; record++, D_801BFD78->unk44.ptr = record, D_801BFD78->unk20.words.unk0--) {
        D_801BFD78->unk40 = 0;
        value = (s32)record->unk4;
        if (value != 0) {
            D_801BFD98 = (s16 *)value;
            if (D_801BFD7C->unk45 != 0) {
                value = (s32)record->unk30;
                if (value == 0) {
                    continue;
                }
                D_801B0A38[record->unk37]();
            } else {
                value = record->unk2;
                if (value > 0) {
                    value -= D_801BFD78->unk20.words.unk4;
                    record->unk2 = value;
                } else {
                // The match needs the goto; with a do-while gcc loads the address of D_801B0A4C before the loop.
                loop:
                    value = *D_801BFD98;
                    D_801BFD7C->unk4A = value;
                    // The match needs the mask in its own statement.
                    value &= D_801BFD7C_STRUCT_UNK4A_MASK_FF;
                    D_801B0A4C[value]();
                    if (D_801BFD7C->unk3E == 0) {
                        goto loop;
                    }
                    value = D_801BFD7C->unk3E - D_801BFD78->unk20.words.unk4;
                    record->unk2 += value;
                    D_801BFD7C->unk3E = 0;
                    record->unk4 = D_801BFD98;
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
                D_801B0A38[record->unk37]();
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
                        value -= D_801BFD78->unk20.words.unk8;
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
                value = (s32)&D_801BFD78->unk20.words.unk10->mtx;
                SetRotMatrix((MATRIX *)value);
                SetTransMatrix((MATRIX *)value);
                gte_ldv0(&D_801BFD78->unkA0.sv);
                gte_rt();
                gte_mvlvtr();
                value = record->unk10.unk0.words[0] >> 4;
                D_801BFD78->unkA0.words[1] = D_801BFD78->unkA0.words[3] = D_801BFD78->unkA0.words[4] = 0;
                D_801BFD78->unkA0.words[0] = D_801BFD78->unkA0.words[2] = value;
                SetRotMatrix(&D_801BFD78->unkA0.mtx);
                if (D_801BFD78->unk40 != 0) {
                    // The match needs this local; without it gcc adds the element's offset to the symbol.
                    matrices = D_801C08E4;
                    SetMulRotMatrix(&matrices[1].mtx);
                }
                D_801BFD78->unk90.words.unk0 = record->unk30;
                D_801BFD78->unk90.words.unk4 = record->unk40;
                D_801BFD78->unk90.words.unk8 = record->unk38.word;
                D_801BFD78->unk90.words.unkC = record->unk48;
                func_801A7A70();
            }
        }
    }
}

void func_801A84F4(void) {
    D_801BFD78_Struct_Unk44 *unk44;

    unk44 = D_801BFD78->unk44.ptr;
    D_801BFD78->unkA0.sv.vx = (unk44->unk10.words.unk4.words[0] >> 8) - D_801BFD78->unk20.words.unk18;
    D_801BFD78->unkA0.sv.vy = unk44->unk10.words.unk4.words[1] >> 8;
    D_801BFD78->unkA0.sv.vz = (unk44->unk10.words.unk4.words[2] >> 8) - D_801BFD78->unk20.words.unk1C;
}

void func_801A8544(void) {
    D_801BFD78_Struct_Unk44 *unk44 = D_801BFD78->unk44.ptr;
    s32 angle = (unk44->unk10.words.unk4.words[2] >> 4) & 0xFFF;
    s32 radius = unk44->unk10.words.unk4.words[0] >> 4;
    s32 z = (rcos(angle) * radius) >> 16;
    s32 x = (rsin(angle) * radius) >> 16;

    D_801BFD78->unkA0.sv.vx = unk44->unk42[0] + x - D_801BFD78->unk20.words.unk18;
    D_801BFD78->unkA0.sv.vy = unk44->unk42[1] + (unk44->unk10.words.unk4.words[1] >> 8);
    D_801BFD78->unkA0.sv.vz = unk44->unk42[2] + z - D_801BFD78->unk20.words.unk1C;
}

void func_801A8608(void) {
    D_801BFD78_Struct_Unk44 *unk44 = D_801BFD78->unk44.ptr;
    D_801BFD94_Struct *entry = func_801A11DC(D_801BFD94->unkB0.parts.unk6);
    s32 angle = (unk44->unk10.words.unk4.words[1] >> 4) & 0xFFF;
    // Holds the z offset first and the radius later: the match needs one variable for both.
    s32 value = (rsin(angle) * entry->unk94.vz) >> 12;
    s32 x;
    s32 y;

    D_801BFD78->unkA0.sv.vz = unk44->unk42[2] + value;
    value = rcos(angle) * entry->unk94.vz;
    angle = (unk44->unk10.words.unk4.words[2] >> 4) & 0xFFF;
    x = (value * entry->unk94.vx / entry->unk94.vz) >> 4;
    x = (rcos(angle) * x) >> 20;
    D_801BFD78->unkA0.sv.vx = unk44->unk42[0] + x - D_801BFD78->unk20.words.unk18;
    y = (value * entry->unk94.vy / entry->unk94.vz) >> 4;
    y = (rsin(angle) * y) >> 20;
    D_801BFD78->unkA0.sv.vy = unk44->unk42[1] + y - D_801BFD78->unk20.words.unk1C;
}

void func_801A87BC(void) {
    D_801BFD78_Struct_Unk44 *unk44;

    unk44 = D_801BFD78->unk44.ptr;
    unk44->unk0 = 0;
    D_801BFD98 = NULL;
    D_801BFD7C->unk3E = D_801BFD78->unk20.half[2];
    unk44->unk30 = NULL;
    unk44->unk8 = NULL;
}

void func_801A87F4(void) {
    D_801BFD7C->unk3E = (D_801BFD7C->unk4A >> 8) << 7;
    D_801BFD98++;
}

void func_801A8820(void) {

    D_801BFD98 = (s16 *)((u8 *)D_801BFD98 + D_801BFD98[1]);
}

void func_801A8840(void) {
    s32 value = D_801BFD7C->unk4A >> 8;
    D_801BFD78_Struct_Unk44 *unk44 = D_801BFD78->unk44.ptr;

    unk44->unk2 += func_801A1674(value) << 7;
    D_801BFD98++;
}

void func_801A88A4(void) {
    s16 flags = D_801BFD7C->unk4A;
    D_801BFD78_Struct_Unk44 *unk44 = D_801BFD78->unk44.ptr;
    // Holds the flag bits first and each source value later: the match needs one variable for both.
    s32 value = flags & (D_801BFD7C_STRUCT_UNK4A_FLAG_100 | D_801BFD7C_STRUCT_UNK4A_FLAG_200);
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
        if (value == D_801BFD7C_STRUCT_UNK4A_FLAG_100) {
            dst = unk44->unk10.halfArrays.unk10.bytes;
        } else {
            dst = unk44->unk10.halfArrays.unk18.bytes;
        }
        size = sizeof(s16);
        shift = 0;
    }
    // The match needs the limit in a local.
    limit = size * FUNC_801A88A4_COUNT;
    src = &D_801BFD98[1];
    for (i = 0; i < limit; i += size) {
        if (flags < 0) {
            value = *src;
            if (value != D_801BFD98_VALUE_7654) {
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
    D_801BFD98 = src;
}

void func_801A8968(void) {
    s16 flags = D_801BFD7C->unk4A;
    D_801BFD78_Struct_Unk44 *unk44 = D_801BFD78->unk44.ptr;
    s32 bits = flags & (D_801BFD7C_STRUCT_UNK4A_FLAG_100 | D_801BFD7C_STRUCT_UNK4A_FLAG_200);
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
        if (bits == D_801BFD7C_STRUCT_UNK4A_FLAG_100) {
            dst = unk44->unk10.halfArrays.unk10.bytes;
        } else {
            dst = unk44->unk10.halfArrays.unk18.bytes;
        }
        size = sizeof(s16);
        shift = 0;
    }
    // The match needs the limit in a local.
    limit = size * FUNC_801A8968_COUNT;
    src = &D_801BFD98[1];
    for (i = 0; i < limit; i += size) {
        if (flags < 0) {
            value = *src;
            if (value != 0) {
                value = func_801A1674(value);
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
    D_801BFD98 = src;
}

void func_801A8AA0(void) {
    s32 i;
    s16 *src = &D_801BFD98[1];
    u8 *dst = D_801BFD78->unk44.ptr->unk10.unk0.bytes;
    s16 flags = D_801BFD7C->unk4A;
    s32 value;

    for (i = 0; i < 16; i += sizeof(s32)) {
        if (flags < 0) {
            value = *src;
            if (value != D_801BFD98_VALUE_7654) {
                *(s32 *)&dst[i] += value << 8;
            }
            src++;
        }
        flags <<= 1;
    }
    D_801BFD98 = src;
}

void func_801A8B1C(void) {
    D_801BFD78_Struct_Unk44 *unk44 = D_801BFD78->unk44.ptr;

    unk44->unk42[0] = 0;
    unk44->unk42[1] = 0;
    unk44->unk42[2] = 0;
    D_801B0A38[unk44->unk37]();
    unk44->unk42[0] = D_801BFD78->unkA0.sv.vx + D_801BFD78->unk20.words.unk18;
    unk44->unk42[1] = D_801BFD78->unkA0.sv.vy;
    unk44->unk42[2] = D_801BFD78->unkA0.sv.vz + D_801BFD78->unk20.words.unk1C;
    D_801BFD98++;
}

void func_801A8BC4(void) {
    D_801BFD78->unk44.ptr->unk37 = 2;
    D_801BFD98++;
}

void func_801A8BF4(void) {
    D_801BFD78->unk44.ptr->unk37 = 3;
    D_801BFD94->unkB0.parts.unk6 = D_801BFD98[1];
    D_801BFD98 += 2;
}

void func_801A8C2C(void) {
    s32 value = D_801BFD7C->unk4A;
    D_801BFD78_Struct_Unk44 *unk44 = D_801BFD78->unk44.ptr;
    D_801BFD94_Struct_UnkD0 *record;
    s32 *table;
    // The match needs this local; without it gcc drops the mask.
    s32 low = (value & 0xFF) - 7;

    unk44->unk4A = low;
    // The match needs the pointer to pass through the local that holds the parameter and the offset.
    value = (s32)func_801A1768(value >> 8);
    record = (D_801BFD94_Struct_UnkD0 *)value;
    // The match needs the table read before the stores.
    table = D_801BFD78->unkF0.fields.unkC.wordPtr;
    unk44->unk8 = record;
    unk44->unkC = record;
    unk44->unk4C = table;
    value = record->unk0;
    unk44->unk30 = GET_OFFSET(s32, D_801BFD78->unkF0.fields.unkC.wordPtr, value);
    unk44->unk34 = D_801BFD94->unkCA;
    D_801BFD98++;
}

void func_801A8CCC(void) {
    D_801BFD78_Struct_Unk44 *unk44 = D_801BFD78->unk44.ptr;
    s32 value;

    unk44->unk38.bytes[0] = D_801BFD7C->unk4A >> 8;
    // The match needs the cast and the local assigned twice; otherwise gcc makes the shift unsigned.
    value = (u16)D_801BFD98[1];
    unk44->unk38.bytes[1] = value;
    value >>= 8;
    unk44->unk38.bytes[2] = value;
    D_801BFD98 += 2;
}

void func_801A8D20(void) {
    D_801BFD78_Struct_Unk44 *unk44 = D_801BFD78->unk44.ptr;
    s32 value;

    unk44->unk3C.bytes[0] = D_801BFD7C->unk4A >> 8;
    // The match needs the cast and the local assigned twice; otherwise gcc makes the shift unsigned.
    value = (u16)D_801BFD98[1];
    unk44->unk3C.bytes[1] = value;
    value >>= 8;
    unk44->unk3C.bytes[2] = value;
    D_801BFD98 += 2;
}

void func_801A8D74(void) {
    D_801BFD78_Struct_Unk44 *unk44 = D_801BFD78->unk44.ptr;
    // The match needs the cast; without it gcc loads the value sign-extended.
    D_801BFD94_Struct *target = func_801A11DC((u16)D_801BFD98[1]);

    unk44->unk10.words.unk4.words[2] =
        func_801A2194(unk44->unk10.words.unk4.words[0], unk44->unk10.words.unk4.words[2], target->unk94.vx << 8,
                      target->unk94.vz << 8)
        << 4;
    D_801BFD98 += 2;
}

void func_801A8DEC(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801BFD98[1] < value) {
        D_801BFD98 += 3;
    } else {
        // The offset is in bytes.
        value = D_801BFD98[2];
        D_801BFD98 = (s16 *)((u8 *)D_801BFD98 + value);
    }
}

void func_801A8E48(void) {
    s32 value = D_801BFD7C->unk4A >> 8;
    D_801BFD78_Struct_Unk44 *unk44 = D_801BFD78->unk44.ptr;
    D_801BFD94_Struct_UnkD0 *record;

    if (value & (D_801BFD7C_STRUCT_UNK4A_FLAG_8000 >> 8)) {
        value = func_801A16CC(value & (D_801BFD7C_STRUCT_UNK4A_MASK_7F00 >> 8));
    }
    record = &unk44->unkC[value];
    unk44->unk8 = record;
    // The match needs the offset in the same local as the index.
    value = record->unk0;
    unk44->unk30 = GET_OFFSET(s32, unk44->unk4C, value);
    unk44->unk34 = record->unk4;
    D_801BFD98++;
}

void func_801A8EDC(void) {
    D_801BFD78->unk44.ptr->unk34 = 0x7F80;
    D_801BFD98++;
}

void func_801A8F04(void) {
    s16 *src = &func_801A11DC(D_801BFD98[1])->unk94.vx;
    s32 *dst = D_801BFD78->unk44.ptr->unk10.words.unk4.words;
    s16 flags = D_801BFD7C->unk4A << 1;
    s32 i;

    // The match needs flags shifted in the loop header; at the end of the body it lands before the pointer steps.
    for (i = 0; i < FUNC_801A8F04_COUNT; i++, flags <<= 1) {
        if (flags < 0 && src[i] != 0) {
            dst[i] += func_801A1674(src[i]) << 8;
        }
    }
    D_801BFD98 += 2;
}

void func_801A8FD4(void) {
    s32 value = D_801BFD7C->unk4A >> 8;
    D_801BFD78_Struct_Unk44 *unk44 = D_801BFD78->unk44.ptr;

    func_801A1B14(value);
    unk44->unk40 = D_801BFD78->unkF0.fields.unkC.word;
    unk44->unk48 = func_801A1B8C(value);
    D_801BFD98++;
}

void func_801A9054(void) {
    D_801BFD78_Struct_Unk44 *unk44 = D_801BFD78->unk44.ptr;
    D_801BFD94_Struct *target = func_801A11DC(D_801BFD98[1]);
    s16 flags = D_801BFD7C->unk4A;
    s16 *src = &target->unk94.vx;
    D_801BFD78_Struct_Unk44_Words *dst;
    s32 i;

    if (flags & D_801BFD7C_STRUCT_UNK4A_FLAG_8000) {
        dst = &unk44->unk10.unk0;
        src = &target->unk8C.vx;
    } else {
        dst = &unk44->unk10.words.unk4;
        flags <<= 1;
    }
    // The match needs i to count bytes; indexing dst->words makes gcc walk two pointers.
    for (i = 0; i < FUNC_801A9054_SIZE; i += sizeof(s32)) {
        if (flags < 0) {
            *(s32 *)&dst->bytes[i] = *src << 8;
        }
        src++;
        flags <<= 1;
    }
    D_801BFD98 += 2;
}

void func_801A9114(void) {
    D_801BFD78_Struct_Unk44 *unk44 = D_801BFD78->unk44.ptr;
    D_801BFD94_Struct *target = func_801A11DC(D_801BFD98[1]);
    s16 *dst = unk44->unk10.halves.unk12;
    s16 flags = D_801BFD7C->unk4A << 1;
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
    D_801BFD98 += 2;
}

void func_801A91A8(void) {
}

void func_801A91B0(void) {
    u8 *list; // The match needs the local; indexing D_801BFE24 directly changes the registers.

    D_801BFD78->unk0 = 0;
    D_801BFD78->unk4 = D_801BFD80->unk7C;
    list = D_801BFE24;
    while (list[D_801BFD78->unk0] != D_801BFE24_VALUE_FF) {
        D_801BFD7C->unk42 = list[D_801BFD78->unk0];
        // The match needs the byte offset added first, here and for unk38; indexing swaps the operands.
        D_801BFD94 = GET_OFFSET(D_801BFD94_Struct, D_801BFD80->unk90,
                                D_801BFD7C->unk42 * sizeof(D_801BFD94_Struct));
        D_801BFD7C->unk4C = GET_OFFSET(u32, D_801BFD7C->unk38,
                                        (D_801BFD94->unk48 & D_801BFD94_STRUCT_UNK48_MASK_FFF) * sizeof(u32));
        if (D_801BFD94->unk4C & D_801BFD94_STRUCT_UNK4C_FLAG_1) {
            D_801BFD78->unk4 = D_801BFD80->unk7C;
            D_801BFD80->unk7C = D_801BFD80->unkD8.word | D_801BFD80_STRUCT_UNK7C_FLAG_80000000;
            D_801B0AAC[D_801BFD94->unk1C]();
            D_801BFD80->unkD8.word = D_801BFD80->unk7C;
            D_801BFD80->unk7C = D_801BFD78->unk4;
        } else {
            D_801BFD80->unk7C |= D_801BFD80_STRUCT_UNK7C_FLAG_80000000;
            D_801B0AAC[D_801BFD94->unk1C]();
        }
        D_801BFD78->unk0++;
    }
}

void func_801A9368(void) {
    D_801BFD98++;
}

void func_801A9380(void) {

    D_801BFD98 = (s16 *)((u8 *)D_801BFD98 + D_801BFD98[1]);
}

void func_801A93A0(void) {
    s32 index = D_801BFD94->unk44[D_801BFD7C->unk43]++;
    // The compiled code only matches the original with both values read before the store.
    s16 *next = D_801BFD98 + 2;
    s32 value = D_801BFD98[1];

    D_801BFD94->unk24[D_801BFD7C->unk43][index] = next;
    // The offset is in bytes.
    D_801BFD98 = (s16 *)((u8 *)D_801BFD98 + value);
}

void func_801A9408(void) {
    s32 index = --D_801BFD94->unk44[D_801BFD7C->unk43];

    D_801BFD98 = D_801BFD94->unk24[D_801BFD7C->unk43][index];
}

void func_801A9464(void) {
    s32 value = D_801BFD98[1];

    D_801BFD94->unk20[D_801BFD7C->unk4A >> 14] = value;
    D_801BFD98 += 2;
}

void func_801A94A4(void) {
    D_801BFD98 += 2;
}

void func_801A94BC(void) {
    D_801BFD98 += 2;
}

void func_801A94D4(void) {
    // The compiled code only matches the original with both values read first.
    s32 index = D_801BFD98[1];
    s32 value = D_801BFD98[2];

    D_801BFD88->unk14.bytes[index] = value;
    D_801BFD98 += 3;
}

void func_801A9508(void) {
    s32 value = --D_801BFD94->unk20[D_801BFD7C->unk4A >> 14];

    if (value != 0) {
        // The offset is in bytes.
        value = D_801BFD98[1];
        D_801BFD98 = (s16 *)((u8 *)D_801BFD98 + value);
    } else {
        D_801BFD98 += 2;
    }
}

void func_801A9568(void) {
    s32 index = D_801BFD98[1]; // the compiled code only matches the original with the index read first

    if (--D_801BFD88->unk14.bytes[index] != 0) {
        // The offset is in bytes.
        D_801BFD98 = (s16 *)((u8 *)D_801BFD98 + D_801BFD98[2]);
    } else {
        D_801BFD98 += 3;
    }
}

void func_801A95C8(void) {
    D_801BFD94->unk12 = D_801BFD98[1];
    D_801BFD98 += 2;
}

void func_801A95EC(void) {
    D_801BFD94->unk12 = D_801BFD98[1] + D_801BFD94->unk18.bytes[3];
    D_801BFD98 += 2;
}

void func_801A9618(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801BFD98[1] < value) {
        D_801BFD98 += 3;
    } else {
        // The offset is in bytes.
        value = D_801BFD98[2];
        D_801BFD98 = (s16 *)((u8 *)D_801BFD98 + value);
    }
}

void func_801A9674(void) {
}

void func_801A967C(void) {
}

void func_801A9684(void) {
    u16 value = D_801BFD7C->unk4A;

    if (value & D_801BFD7C_STRUCT_UNK4A_FLAG_8000) {
        D_801BFD94->unk18.bytes[3] = D_801BFD80->unkC0->slot;
    } else if (value & D_801BFD7C_STRUCT_UNK4A_FLAG_1000) {
        D_801BFD94->unk18.bytes[3] = D_801BFD98[1];
        D_801BFD98++;
    } else {
        D_801BFD94->unk18.bytes[3] = D_801BFD88->unk48[0];
    }
    D_801BFD98++;
}

void func_801A972C(void) {
    D_801BFD98++;
}

void func_801A9744(void) {
    D_801BFD90->unk6 = D_801BFD98[1];
    D_801BFD98 += 2;
}

void func_801A9774(void) {
    D_801BFD94->unk48 = D_801BFD98[1];
    D_801BFD98 += 2;
}

void func_801A9798(void) {
}

void func_801A97A0(void) {
    s32 count;

    func_801A1188(D_801BFD98[1]);
    count = D_801BFD98[2]; // the compiled code only matches the original with the count read before the stores
    D_801BFD94->unkB8[0].ptr = D_801BFD98 + 3;
    D_801BFD94->unkB8[1].ptr = NULL;
    D_801BFD94->unkB8[2].word = 0;
    D_801BFD94->unkB8[3].word = 0;
    D_801BFD98 += count + 3;
}

void func_801A9808(void) {
    s32 count;

    func_801A1188(D_801BFD98[1]);
    count = D_801BFD98[2]; // the compiled code only matches the original with the count read before the stores
    D_801BFD94->unkB8[0].ptr = D_801BFD98 + 3;
    D_801BFD94->unkB8[1].ptr = NULL;
    D_801BFD98 += count + 3;
}

void func_801A9868(void) {
}

void func_801A9870(void) {
}

void func_801A9878(void) {
    EffectAnim *anim = D_801BFD80->unkCC;
    SubEntry *part = anim->parts;
    s32 count = anim->unk010;
    // The match needs one local for the byte searched for, the part's unk3 and the offset, and one for the part's
    // unk0 and unk2; with more, gcc picks other registers.
    s32 value = D_801BFD94->unk18.bytes[3];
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
    switch (D_801BFD7C->unk4A >> 9) {
    case 4:
        if (D_800ED148.entities[D_801BFD94->unk18.bytes[3]].flagsBackup & BATTLE_ENTITY_FLAG_BIT_13) {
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
    value = D_801BFD98[1];
    D_801BFD98 = (s16 *)((u8 *)D_801BFD98 + value);
    return;

skip:
    D_801BFD98 += 2;
}

void func_801A99B8(void) {
    EffectAnimSet *animSet = D_801BFD80->unkC0;
    s32 value;
    u8 flags;

    // The match needs the goto: a return or a second copy of either ending compiles to other branches.
    switch (D_801BFD7C->unk4A >> 9) {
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
        value = D_801BFD80->unkD0;
        if (value == D_801BFD80->unkD1) {
            goto skip;
        }
        break;
    default:
        if (D_801BFD80->unkD0 == 0) {
            goto skip;
        }
        break;
    }
    // The offset is in bytes.
    value = D_801BFD98[1];
    D_801BFD98 = (s16 *)((u8 *)D_801BFD98 + value);
    return;

skip:
    D_801BFD98 += 2;
}

void func_801A9AAC(void) {
    s16 *p = D_801BFD98;
    s32 value = p[1];

    p += 2;
    D_801BFD98 = p;
    value <<= 16;
    D_801BFD80->unk74.ptr = D_801BFD80->unk70 + value;
}

void func_801A9ADC(void) {
    s32 unused[2]; // never used, but the match needs its stack space
    D_801BFD7C_Struct *entry;
    s32 value = (u16)D_801BFD98[1]; // the low half must not be sign-extended
    s32 flags;
    u8 *base;

    // The match needs the cast; without it gcc loads the high half as signed.
    value |= (u16)D_801BFD98[2] << 16;
    // The match needs D_801BFD7C loaded into the same local here and below.
    entry = D_801BFD7C;
    flags = entry->unk4A;
    if (flags & D_801BFD7C_STRUCT_UNK4A_FLAG_8000) {
        base = (u8 *)D_801BF814[1];
        base += ((D_801BF814_Struct *)base)->unk1C;
    } else {
        base = (u8 *)func_801A0000; // the start of this overlay, which the offset counts from
    }
    // The match needs the shifted bits stored back before the switch.
    flags = (flags & D_801BFD7C_STRUCT_UNK4A_MASK_7000) >> 12;
    switch (flags) {
    case 1:
        D_801BFD80->unkB8 = GET_OFFSET(u8, base, value);
        break;
    case 2:
        D_801BFD80->unkD4 = GET_OFFSET(u8, base, value);
        entry = D_801BFD7C;
        value = D_801BFD98[3] << 7;
        D_801BFD80->unkDC = value;
        D_801BFD80->unkD8.ptr = D_801BFD80->unkD4 + entry->unk40.bytes[1] * value;
        break;
    default:
        D_801BFD80->unk70 = D_801BFD80->unk74.ptr = GET_OFFSET(u8, base, value);
        break;
    }
    D_801BFD98 += 4;
}

void func_801A9BDC(void) {
    EffectAnim *anim = D_801BFD80->unkCC;
    SubEntry *part = anim->parts;
    s32 count = (s8)anim->unk010; // The original reads this byte as signed, unlike the shared type.
    s32 value;

    if (D_801BFD7C->unk4A >> 12 == FUNC_801A9BDC_VALUE_8) {
        func_800C00D8(part, count);
    } else {
        value = D_801BFD94->unk18.bytes[3];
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
    D_801BFD98++;
}

void func_801A9C80(void) {
}

void func_801A9C88(s32 arg0, s32 arg1) {
    BattleEffectSlot *slot = &D_800EF2D0[arg0];
    s16 *entry = &D_801BFD88->unk4E[arg0];
    s32 i;

    // The match needs both arrays walked by pointer in this order, and the entry read into an s32 first.
    for (i = 0; i < arg1; entry++, i++, slot++) {
        s32 value = *entry;

        if (!(value & D_801BFD88_STRUCT_UNK4E_FLAG_4)) {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A9D04(void) {
    s32 side = 0;
    s32 first;
    s32 count;
    s32 mode;
    s32 value;
    BattleEffectSlot *slot;

    value = D_801BFD80->unk90->unk18.bytes[3];
    if (value < FUNC_801A9D04_COUNT) {
        side = -1;
    }
    // The match needs the flag in the same local as the byte above.
    value = BATTLE_SLOT_FLAG_UNK04;
    mode = D_801BFD98[1];
    switch (mode) {
    case 5:
        // The match needs this loop and the two below to count down and step the pointer.
        for (slot = D_800EF2D0, count = D_800EF2D0_COUNT; count > 0; count--, slot++) {
            slot->flags |= value;
        }
        break;
    case 4:
        func_801A9C88(0, D_800EF2D0_COUNT);
        break;
    case 3:
        if (side == 0) {
            first = 0;
            count = FUNC_801A9D04_COUNT;
        } else {
            first = FUNC_801A9D04_COUNT;
            count = D_800EF2D0_COUNT - FUNC_801A9D04_COUNT;
        }
        for (slot = &D_800EF2D0[first]; count > 0; count--, slot++) {
            slot->flags |= value;
        }
        break;
    case 2:
        if (side == 0) {
            first = 0;
            count = FUNC_801A9D04_COUNT;
        } else {
            first = FUNC_801A9D04_COUNT;
            count = D_800EF2D0_COUNT - FUNC_801A9D04_COUNT;
        }
        func_801A9C88(first, count);
        break;
    case 1:
        if (side != 0) {
            first = 0;
            count = FUNC_801A9D04_COUNT;
        } else {
            first = FUNC_801A9D04_COUNT;
            count = D_800EF2D0_COUNT - FUNC_801A9D04_COUNT;
        }
        for (slot = &D_800EF2D0[first]; count > 0; count--, slot++) {
            slot->flags |= value;
        }
        break;
    default:
        if (side != 0) {
            first = 0;
            count = FUNC_801A9D04_COUNT;
        } else {
            first = FUNC_801A9D04_COUNT;
            count = D_800EF2D0_COUNT - FUNC_801A9D04_COUNT;
        }
        func_801A9C88(first, count);
        break;
    }
    D_801BFD98 += 2;
}

void func_801A9EB8(void) {
}

void func_801A9EC0(void) {
    func_801A9EC0_value value;
    s32 xy;
    u16 z;
    s32 targetXy;
    u16 targetZ;
    s32 id;
    func_801A9EC0_source source;
    D_801BFD94_Struct *target;

    switch (D_801BFD7C->unk4A >> 12) {
    case 8:
        func_800BD594();
        break;
    case 1:
        value.file = D_801BF814[0];
        func_800C3BE0((u8 *)value.file + value.file->unk20);
        break;
    case 2:
        value.file = D_801BF814[0];
        id = ((u8 *)D_801BFD98)[2];
        D_801BFD88->unk168[id] =
            startVibration((u8 *)value.file + value.file->unk24, ((u8 *)D_801BFD98)[3] + 1, 0x80);
        break;
    case 3:
        for (value.word = 0; value.word < D_801BFD88_STRUCT_UNK168_COUNT; value.word++) {
            id = D_801BFD88->unk168[value.word];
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
        if (!(D_801BFD90->unk8.half[0] & D_801BFD90_STRUCT_UNK8_FLAG_2000)) {
            source.entry = D_801BFD94;
            value.vector = &D_800E3D70;
            // The match needs vx and vy copied as one word, here and below.
            xy = *(s32 *)&source.entry->unk94.vx;
            z = source.entry->unk94.vz;
            *(s32 *)&value.vector->vx = xy;
            value.vector->vz = z;
            D_800FA500 = source.entry->unk8C.vx;
            D_800F02A0 = source.entry->unk8C.vy;
            source.args = D_801BFD98 + 1;
            // The match needs the address set before the call.
            value.vector = &D_800E3D78;
            target = func_801A11DC(*source.args);
            targetXy = *(s32 *)&target->unk94.vx;
            targetZ = target->unk94.vz;
            *(s32 *)&value.vector->vx = targetXy;
            value.vector->vz = targetZ;
        }
        break;
    }
    D_801BFD98 += 2;
}

void func_801AA124(void) {
    // The match needs a pointer to the field, stepped separately; indexing drops the D_801BFD98 reload.
    s16 **dest = &D_801BFD94->unkB8[0].ptr;

    dest += D_801BFD98[1];
    *dest = D_801BFD98 + 3;
    D_801BFD98 += D_801BFD98[2] + 3;
}

void func_801AA16C(void) {
    s32 value = D_801BFD98[1];

    if (value & FUNC_801AA16C_FLAG_8000) {
        // The match needs the mask and the complement as separate steps on the same local.
        value &= FUNC_801AA16C_MASK_7FFF;
        value = ~value;
        D_801BFD90->unk8.half[0] &= value;
    } else {
        value &= FUNC_801AA16C_MASK_7FFF;
        D_801BFD90->unk8.half[0] |= value;
    }
    D_801BFD98 += 2;
}

void func_801AA1D4(void) {
    D_801BFD94_Struct *temp = D_801BFD94;
    s16 val96;
    s16 val98;

    D_801BFD98++;
    D_800F02C0.unk0 = temp->unk94.vx;
    // The match needs both values read before either is stored.
    val96 = temp->unk94.vy;
    val98 = temp->unk94.vz;
    D_800F02C0.unk2 = val96;
    D_800F02C0.unk4 = val98;
}

void func_801AA210(void) {
    // The match needs one local for the opcode word, the index and the offsets into the table.
    u32 word;
    // The match needs one local for the file number and the script word read again at the end.
    s32 file;
    s32 entry;
    // The match needs the table offset in a local for both its first and its last use.
    s32 offset;
    u8 *dst;
    u8 *base;

    if (D_801C0C60 != 0) {
        D_801BFD7C->unk3E = D_801BFD94->unkC8;
        return;
    }
    word = D_801BFD7C->unk4A;
    D_801C0C60 = 0xFF;
    if (word & D_801BFD7C_STRUCT_UNK4A_FLAG_8000) {
        word &= FUNC_801AA210_MASK_7FFF;
        file = word >> 9;
        dst = D_801BFD80->unkB8;
        if (file & FUNC_801AA210_FLAG_20) {
            file &= FUNC_801AA210_MASK_1F;
            file += FUNC_801AA210_VALUE_363;
            // The match needs this goto; an else around the three lines at the end of the branches
            // makes gcc keep D_801BFD80 in a register.
            goto load;
        }
    } else {
        file = word >> 9;
        entry = (u16)D_801BFD98[1]; // the high byte must not be sign-extended
        word = entry & 0xFF;
        entry >>= 8;
        if (word == FUNC_801AA210_VALUE_FF) {
            dst = D_801BFD80->unkB8;
        } else if (word & FUNC_801AA210_FLAG_80) {
            dst = (u8 *)D_801BF814[word & FUNC_801AA210_MASK_7F];
            entry <<= 12; // the match needs this as its own step
            dst += entry;
        } else {
            dst = (u8 *)D_801BF814[word];
            if ((entry & 0xFF) != FUNC_801AA210_VALUE_FF) {
                // The match needs each step of the lookup on its own.
                base = (u8 *)&D_801B0750;
                offset = D_801B0750.unk1C;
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
    file += D_801BFD80->unkA2;
    D_801BF814[file] = (D_801BF814_Struct *)dst;
    file += D_801BFD80->unkA0;
load:
    D_801BFD80->unkB4 = (u16 *)dst;
    file &= 0xFFFF; // the match needs this as its own step
    func_8009B5C4(file, dst, 0, func_801AA3D8);
    file = (s16)D_801BFD7C->unk4A; // the sign bit is the flag tested above
    if (file > 0) {
        D_801BFD98 += 2;
    } else {
        D_801BFD98++;
    }
}

static void func_801AA3D8(s32 arg0) {
    D_801C0C60 = 0;
}

void func_801AA3E4(void) {
    // The script holds a single byte at this position.
    D_801BFD80->unkA2 = ((u8 *)D_801BFD98)[2];
    D_801BFD98 += 2;
}

void func_801AA414(void) {
    if (D_801C0C61 == 0) {
        D_801BFD7C->unk3E = D_801BFD94->unkC8;
    } else {
        func_800B2FF8(D_801BFD80->unkB8, &D_801C0C61);
        D_801BFD98++;
    }
}

void func_801AA484(void) {
    if (D_801C0C60 == 0 && D_801C0C61 != 0) {
        D_801BFD98++;
    } else {
        D_801BFD7C->unk3E = D_801BFD94->unkC8;
    }
}

void func_801AA4E4(void) {
    // The match needs one local reused for the script word and then the index.
    s32 value = D_801BFD7C->unk4A;

    if (value & D_801BFD7C_STRUCT_UNK4A_FLAG_8000) {
        D_801BFD7C->unk45 = -1;
    }
    if (value & D_801BFD7C_STRUCT_UNK4A_FLAG_4000) {
        D_801BFD7C->unk45 = 0;
    }
    value = D_801BFD7C->unk44;
    D_801BFDA4[value] |= D_801BFDA4_FLAG_80;
    D_801BFD98++;
}

void func_801AA55C(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801BFD98++;
}

void func_801AA580(void) {
    // The match needs these four reads made up front, in this order.
    s32 index = D_801BFD94->unk18.bytes[3];
    BattleEffectSlot *slot = D_801BFD88->unk60[index];
    s32 flags = D_801BFD98[1];
    s32 value = D_801BFD88->unk4E[index];

    switch (D_801BFD7C->unk4A >> 12) {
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
    D_801BFD98 += 2;
}

void func_801AA640(void) {
    BattleEffectSlot *slot = D_801BFD88->unk60[D_801BFD94->unk18.bytes[3]];
    s32 value = D_801BFD98[1];

    if (D_801BFD7C->unk4A >> 9 ? slot->unk026 < value : slot->unk026 > value) {
        // The offset is in bytes.
        value = D_801BFD98[2];
        D_801BFD98 = (s16 *)((u8 *)D_801BFD98 + value);
    } else {
        D_801BFD98 += 3;
    }
}

void func_801AA6DC(void) {
    BattleTint *tint = D_800EF738;
    // The match needs the count set once before the branch, and loops that count down and walk a pointer.
    s32 count = 4;

    if (D_801BFD7C->unk4A & D_801BFD7C_STRUCT_UNK4A_FLAG_8000) {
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
    D_801BFD98++;
}

void func_801AA754(void) {
    // The script holds a byte offset into the struct, and the value there is a byte or a halfword.
    u8 *dest = (u8 *)D_801BFD94;
    s32 value;

    dest += D_801BFD98[1];
    // The match needs the value in a local and the D_801BFD98 update in both branches.
    if (D_801BFD7C->unk4A >> 9 == 1) {
        value = D_801BFD98[2];
        *(s16 *)dest = value;
        D_801BFD98 += 3;
    } else {
        value = D_801BFD98[2];
        *dest = value;
        D_801BFD98 += 3;
    }
}

void func_801AA7B4(void) {
    D_801BFD98 += 2;
}

void func_801AA7CC(void) {
    D_801BFD98 += 3;
}

void func_801AA7E4(void) {
    s32 flags = D_801BFD7C->unk4A;
    s32 value;
    func_801AA7E4_limit limit;

    /**
     * Bits 12 to 14 are an index into unk50, whose entries are four bytes, so shifting by 10 gives a byte offset.
     * The match needs this single shift; shifting by 12 and then indexing or scaling makes it unsigned.
     */
    value = (flags & D_801BFD7C_STRUCT_UNK4A_MASK_7000) >> 10;
    limit.entry = D_801BFD94->unk50;
    limit.entry = GET_OFFSET(D_801BFD94_Struct_Unk50, limit.entry, value);
    value = limit.entry->half.unk2;
    limit.ptr = D_801BFD98;
    limit.word = limit.ptr[1];
    if (flags & D_801BFD7C_STRUCT_UNK4A_FLAG_8000) {
        limit.word = limit.word < value;
    } else {
        limit.word = value < limit.word;
    }
    if (limit.word) {
        D_801BFD98 += 3;
    } else {
        // The offset is in bytes.
        D_801BFD98 = (s16 *)((u8 *)D_801BFD98 + D_801BFD98[2]);
    }
}

void func_801AA870(void) {
    s32 end = D_801BFD98[1];
    s32 start = D_801BFD88->unk38;
    s32 count = end - start;
    D_801BFD94_Struct *entry;

    if (count > 0) {
        entry = &D_801BFD80->unk90[start];
        // The match needs the loop to count down and walk a pointer.
        for (; count > 0; count--) {
            entry->unk0[0] = 0;
            entry++;
        }
        D_801BFD88->unk38 = end;
    }
    D_801BFD98 += 2;
}

void func_801AA8E4(void) {
    EffectAnimSet *animSet;

    switch (D_801BFD7C->unk4A >> 12) {
    case 3:
        func_800D056C(0);
        D_801BFD98++;
        break;
    case 2:
        func_800B8FE4(D_801BFD98[1]);
        D_801BFD98 += 2;
        break;
    case 1:
        func_800B9048(D_801BFD98[1]);
        D_801BFD98 += 2;
        break;
    default:
        animSet = D_801BFD80->unkC0;
        animSet->unk00B = D_801BFD98[1] + 1;
        animSet->unk009 = D_801BFD98[2];
        D_801BFD98 += 3;
        break;
    }
}

void func_801AA9F4(void) {
    BattleEffectSlot *slot = D_801BFD88->unk60[D_801BFD94->unk18.bytes[3]];
    s32 parts = D_801BFD98[1];

    if (D_801BFD7C->unk4A & D_801BFD7C_STRUCT_UNK4A_FLAG_8000) {
        // The match needs the inverted mask stored back into the local.
        parts = ~parts;
        slot->unk07C &= parts;
    } else {
        slot->unk07C |= parts;
    }
    D_801BFD98 += 2;
}

void func_801AAA70(void) {
}

void func_801AAA78(void) {
}

void func_801AAA80(void) {
}

#ifdef NON_MATCHING
void func_801AAA88(void) {
    s16 *script = D_801BFD98;
    D_801BFD88_Struct *value = D_801BFD7C->unk0.unk10;
    s32 mask = script[1];

    switch (D_801BFD7C->unk4A >> 12) {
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
            D_801BFD7C->unk3E = D_801BFD94->unkC8;
        } else {
            script += 2;
        }
        break;
    case 5:
        if (value->unk2 & mask) {
            script += 2;
        } else {
            D_801BFD7C->unk3E = D_801BFD94->unkC8;
        }
        break;
    }
    D_801BFD98 = script;
}
#else
INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AAA88);
#endif

static void func_801AAB98(void) {
    s32 value = D_801BFD94->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801BFD98[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801BFD7C->unk4A >> 12) {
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
        D_801BFD94->unk4A = value;
        break;
    default:
        value |= mask;
        D_801BFD94->unk4A = value;
        break;
    jump:
        value = D_801BFD98[2];
        D_801BFD98 = (s16 *)((u8 *)D_801BFD98 + value);
        return;
    skip:
        D_801BFD98 += 3;
        return;
    set_unk3E:
        D_801BFD7C->unk3E = D_801BFD94->unkC8;
        return;
    }
    D_801BFD98 += 2;
}

void func_801AACB4(void) {
    D_801BFD94_Struct *target = func_801A11DC(D_801BFD98[1]);
    s32 bits = D_801BFD98[2] & FUNC_801AACB4_MASK_3FFF;

    bits &= target->unk4A;
    if (D_801BFD7C->unk4A & D_801BFD7C_STRUCT_UNK4A_FLAG_1000 ? bits != 0 : bits == 0) {
        D_801BFD7C->unk3E = D_801BFD94->unkC8;
    } else {
        D_801BFD98 += 3;
    }
}

void func_801AAD60(void) {
    D_801BFD98 += 2;
}

void func_801AAD78(void) {
    // The match needs both variables reused for an address and then a number, so both are integers.
    intrptr_t value = D_801BFD98[1];
    intrptr_t limit = (intrptr_t)&D_801BFD94->unk8C.vx;

    value += limit; // the script holds a byte offset from unk8C
    value = *(s16 *)value;
    limit = D_801BFD98[2];
    if (limit >= value) {
        D_801BFD7C->unk3E = D_801BFD94->unkC8;
    } else {
        D_801BFD98 += 3;
    }
}

void func_801AADCC(void) {
    // The match needs both variables reused for an address and then a number, so both are integers.
    intrptr_t value = D_801BFD98[1];
    intrptr_t limit = (intrptr_t)&D_801BFD94->unk8C.vx;

    value += limit; // the script holds a byte offset from unk8C
    value = *(s16 *)value;
    limit = D_801BFD98[2];
    if (value >= limit) {
        D_801BFD7C->unk3E = D_801BFD94->unkC8;
    } else {
        D_801BFD98 += 3;
    }
}

void func_801AAE20(void) {
    s32 offset = D_801BFD98[1]; // the script holds a byte offset from unk8C
    u8 *other = (u8 *)func_801A11DC(D_801BFD98[2]);
    D_801BFD94_Struct *entry = D_801BFD94;
    // The match needs this variable reused for an address and then a number, so it is an integer.
    intrptr_t value = (intrptr_t)entry;

    other += offset;
    value += offset;
    value = ((D_801BFD94_Struct *)value)->unk8C.vx;
    if (value >= ((D_801BFD94_Struct *)other)->unk8C.vx) {
        D_801BFD7C->unk3E = entry->unkC8;
    } else {
        D_801BFD98 += 3;
    }
}

void func_801AAEA8(void) {
    u8 *base = (u8 *)D_801BFD94;
    s16 *script = D_801BFD98;
    s32 value = script[1]; // the match needs this local reused for both offsets and the value
    s32 max;

    base += value; // the script holds a byte offset from unk8C
    value = ((D_801BFD94_Struct *)base)->unk8C.vx;
    max = script[3]; // the match needs this read before the first comparison
    if (value >= script[2] && value <= max) {
        // The offset is in bytes.
        value = script[4];
        D_801BFD98 = (s16 *)((u8 *)script + value);
    } else {
        D_801BFD98 += 5;
    }
}

void func_801AAF14(void) {
    s32 mask = D_801BFD98[1];

    if (D_801BFD7C->unk4A & D_801BFD7C_STRUCT_UNK4A_FLAG_8000) {
        mask = ~mask;
        D_801BFD94->unk4C &= mask;
    }
    D_801BFD98 += 2;
    D_801BFD94->unk4C |= mask;
}

void func_801AAF74(void) {
}

void func_801AAF7C(void) {
    D_801BFD98++;
}

void func_801AAF94(void) {
    D_801BFD94->unk18.bytes[0] = D_801BFD98[1];
    D_801B08C0[D_801BFD94->unk18.bytes[0]]();
    D_801BFD98 += 2;
}

void func_801AB008(void) {
    D_801BFD94_Struct_Unk50 *ptr = D_801BFD94->unk50;
    s32 value = 0; // the match needs this local reused for the cleared value and the table index
    s32 i;

    // The match needs the pointer walk; indexing the array makes gcc clear it backwards.
    for (i = 0; i < D_801BFD94_STRUCT_UNK50_COUNT; i++) {
        ptr->word = value;
        ptr++;
    }
    value = D_801BFD94->unk18.bytes[0];
    D_801B08C0[value]();
    func_801A3410();
    D_801BFD98++;
}

void func_801AB088(void) {
    s16 flags = D_801BFD7C->unk4A;
    // The match needs the first table entry's index subtracted from the pointer, not from the index.
    u8 *ptr = &D_801B0C20[flags & D_801BFD7C_STRUCT_UNK4A_MASK_1FF];
    // The match needs one local for the table byte, the byte offsets, the mode and the script values.
    s32 value = ptr[-FUNC_801AB088_OFFSET];
    func_801AB088_src src;
    u8 *dst;
    s32 shift;
    s32 size;
    s32 limit;
    s32 next;
    s32 i;

    D_801BFD78->unkD0.words[5] = value;
    value = (value & FUNC_801AB088_MASK_F) * sizeof(D_801B0C30_Struct);
    src.entry = GET_OFFSET(D_801B0C30_Struct, D_801B0C30, value);
    value = src.entry->unk0;
    shift = src.entry->unk1;
    size = src.entry->unk2;
    D_801BFD78->unkD0.words[4] = src.entry->unk3;
    dst = (u8 *)D_801BFD94 + value;
    src.ptr = &D_801BFD98[1];
    limit = size * FUNC_801AB088_COUNT;
    value = D_801BFD78->unkD0.words[5] >> 4;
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
            if (value != D_801BFD98_VALUE_7654) {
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
            if (value != D_801BFD98_VALUE_7654) {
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
                value = func_801A1674(value);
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
    value = func_801A1674(*src.ptr);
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
            func_801A1674(value);
            next = src.ptr[1];
            if (next < 0) {
                value = ~value + 1; // -value compiles to negu, not the original's nor and addiu
            }
            value += func_801A1674(next);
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
    D_801BFD98 = src.ptr;
    value = D_801BFD78->unkD0.words[4];
    if (value == 1) {
        D_801B08C0[D_801BFD94->unk18.bytes[0]]();
        func_801A3410();
    }
    if (value == 2) {
        func_801AC9C4();
    }
}

void func_801AB4DC(void) {
    SVECTOR *pos = &D_801BFD88->unk60[D_801BFD94->unk18.bytes[3]]->pos;
    s32 value = D_801BFD98[1];

    if (value != D_801BFD98_VALUE_7654) {
        value += pos->vx;
        D_801BFD94->unk50[3].word = value << 16;
    }
    value = D_801BFD98[2];
    if (value != D_801BFD98_VALUE_7654) {
        value += pos->vy;
        D_801BFD94->unk50[4].word = value << 16;
    }
    value = D_801BFD98[3];
    if (value != D_801BFD98_VALUE_7654) {
        value += pos->vz;
        D_801BFD94->unk50[5].word = value << 16;
    }
    D_801BFD94->unk18.bytes[0] = 1;
    D_801B08C0[1]();
    D_801BFD98 += 4;
}

void func_801AB5D4(void) {
    D_801BFD94_Struct *entry = D_801BFD94;
    // The match needs a pointer to unkC; reading unkC, facing and unk10 from the slot changes the code.
    SVECTOR *angles = (SVECTOR *)&D_801BFD88->unk60[entry->unk18.bytes[3]]->unkC;

    entry->unk50[0].word = angles->vx << 16;
    entry->unk50[1].word = angles->vy << 16;
    entry->unk50[2].word = angles->vz << 16;
    func_801A3410();
    D_801BFD98++;
}

void func_801AB654(void) {
    // The match needs the array in its own local; indexing it through D_801BFD88 adds the offset of unk84 last.
    D_801BFD88_Struct_Unk84 *base = D_801BFD88->unk84;
    D_801BFD94_Struct *entry = D_801BFD94;
    SVECTOR *pos = &base[entry->unk18.bytes[3]].sv;

    entry->unk50[3].word = pos->vx << 16;
    entry->unk50[4].word = pos->vy << 16;
    entry->unk50[5].word = pos->vz << 16;
    D_801B08C0[entry->unk18.bytes[0]]();
    func_801A3410();
    D_801BFD98++;
}

void func_801AB6F4(void) {
    s32 *ptr = D_801BFD94->unk68.words;
    s32 i;

    // The match needs the pointer walk; indexing the array makes gcc clear it backwards.
    for (i = 0; i < D_801BFD94_STRUCT_UNK68_COUNT; i++) {
        *ptr++ = 0;
    }
    func_801AC9C4();
    D_801BFD98++;
}

void func_801AB744(void) {
    D_801BFD94_Struct *target = func_801A11DC(D_801BFD98[1]);
    s32 count = D_801BFD98[2];
    D_801BFD94_Struct *entry = D_801BFD94;
    s32 delta; // the match needs one local reused for all three differences

    delta = target->unk50[3].word - entry->unk50[3].word;
    entry->unk68.words[3] = delta / count;
    delta = target->unk50[4].word - entry->unk50[4].word;
    entry->unk68.words[4] = delta / count;
    delta = target->unk50[5].word - entry->unk50[5].word;
    entry->unk68.words[5] = delta / count;
    D_801BFD98 += 3;
}

void func_801AB854(void) {
    D_801BFD94_Struct *target = func_801A11DC(D_801BFD94->unk14);
    s32 count = D_801BFD98[1];
    D_801BFD94_Struct *entry = D_801BFD94;
    s32 delta; // the match needs one local reused for all three differences

    delta = target->unk50[3].word - entry->unk50[3].word;
    entry->unk68.words[3] = delta / count;
    delta = target->unk50[4].word - entry->unk50[4].word;
    entry->unk68.words[4] = delta / count;
    delta = target->unk50[5].word - entry->unk50[5].word;
    entry->unk68.words[5] = delta / count;
    D_801BFD98 += 2;
}

void func_801AB964(void) {
    D_801BFD94_Struct *entry = D_801BFD94;
    BattleEffectSlot *slot = D_801BFD88->unk60[entry->unk18.bytes[3]];
    s32 selector;

    slot->flags |= BATTLE_SLOT_FLAG_UNK1000;
    selector = (D_801BFD7C->unk4A >> 9) & 0xF;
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
        if (D_801BFD7C->unk4A & D_801BFD7C_STRUCT_UNK4A_FLAG_8000) {
            slot->unk024 = pos->vy;
        }
    }
    D_801BFD98++;
}

void func_801ABA20(void) {
    s32 *ptr = &D_801BFD94->unk50[0].word;
    s32 index = D_801BFD98[1];
    s32 value;

    // The match needs the index added in its own statement, and the value read before the test.
    ptr += index;
    value = *ptr;
    if (index > 0) {
        *ptr = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
        if (index < D_801BFD94_STRUCT_UNK50_COUNT) {
            if (index >= 3) {
                D_801B08C0[D_801BFD94->unk18.bytes[0]]();
            } else {
                func_801A3410();
            }
        }
    }
    D_801BFD98 += 2;
}

void func_801ABAC8(void) {
    s32 *ptr = &D_801BFD94->unk50[0].word;
    s32 index = D_801BFD98[1];
    s32 value;

    // The match needs the index added in its own statement, and the value read before the test.
    ptr += index;
    value = *ptr;
    if (index < 0) {
        *ptr = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
        if (index < D_801BFD94_STRUCT_UNK50_COUNT) {
            if (index >= 3) {
                D_801B08C0[D_801BFD94->unk18.bytes[0]]();
            } else {
                func_801A3410();
            }
        }
    }
    D_801BFD98 += 2;
}

void func_801ABB70(void) {
    // The match needs a plain s32 pointer; a pointer to the union makes gcc load D_801BFD94 only once.
    s32 *ptr = &D_801BFD94->unk50[0].word;

    // The match needs the index added in its own statement, not inside the initializer.
    ptr += D_801BFD98[1];
    *ptr = ~*ptr + 1; // written as a ones' complement plus one because -*ptr compiles to negu, not the original's nor and addiu
    D_801B08C0[D_801BFD94->unk18.bytes[0]]();
    func_801A3410();
    D_801BFD98 += 2;
}

void func_801ABC04(void) {
}

void func_801ABC0C(void) {
    D_801BFD94->unkB0.parts.unk0 = D_801BFD98[1];
    D_801BFD94->unk18.bytes[0] = 7;
    D_801B08C0[D_801BFD94->unk18.bytes[0]]();
    D_801BFD98 += 2;
}

void func_801ABC84(void) {
}

void func_801ABC8C(void) {
}

void func_801ABC94(void) {
    D_801BFD94_Struct *temp = D_801BFD94;

    temp->unk18.bytes[0] = 0;
    temp->unk50[3].word = temp->unk94.vx << 16;
    temp->unk50[4].word = temp->unk94.vy << 16;
    temp->unk50[5].word = temp->unk94.vz << 16;
    D_801BFD98++;
}

void func_801ABCDC(void) {
    D_801BFD94_Struct *from = func_801A11DC(D_801BFD98[1]);
    D_801BFD94_Struct *to = func_801A11DC(D_801BFD98[2]);
    D_801BFD94_Struct *entry;
    s32 value; // the match needs this local reused for the first coordinate and the table index
    s32 y;
    s32 z;

    D_801BFD94->unk18.bytes[0] = from->unk18.bytes[0];
    value = from->unk50[3].word;
    y = from->unk50[4].word;
    z = from->unk50[5].word;
    entry = D_801BFD94;
    entry->unk50[3].word = (to->unk50[3].word - value) / 2 + value;
    entry->unk50[4].word = (to->unk50[4].word - y) / 2 + y;
    entry->unk50[5].word = (to->unk50[5].word - z) / 2 + z;
    D_801BFD98 += 3;
    value = entry->unk18.bytes[0];
    D_801B08C0[value]();
}

void func_801ABDD4(void) {
    s32 value = D_801BFD98[2]; // the match needs this local reused for the script values and the table index
    D_801BFD94_Struct *entry = func_801A11DC(value);
    s32 *src;
    s32 *dst;
    s32 bit;
    s32 i;

    // The match needs the difference stored before the test; comparing directly loads the constant instead.
    value = D_801BFD7C->unk4A - FUNC_801ABDD4_VALUE_61;
    if (value == 0) {
        src = &entry->unk50[0].word;
        dst = &D_801BFD94->unk50[0].word;
    } else {
        src = entry->unk68.words;
        dst = D_801BFD94->unk68.words;
    }
    bit = 1;
    value = D_801BFD98[1];
    for (i = 0; i < D_801BFD94_STRUCT_UNK50_COUNT; i++) {
        if (value & bit) {
            *dst = *src;
        }
        bit <<= 1;
        dst++;
        src++;
    }
    func_801A3410();
    value = D_801BFD94->unk18.bytes[0];
    D_801B08C0[value]();
    D_801BFD98 += 3;
}

void func_801ABED0(void) {
    s32 value = D_801BFD98[2]; // the match needs this local reused for both script values and the table index
    s16 *src = &func_801A11DC(value)->unk8C.vx;
    D_801BFD94_Struct_Unk50 *dst = D_801BFD94->unk50;
    s32 bit = 1;
    s32 i;
    s32 j;

    value = D_801BFD98[1];
    for (i = 0; i < FUNC_801ABED0_OUTER_COUNT; i++) {
        for (j = 0; j < FUNC_801ABED0_INNER_COUNT; j++) {
            if (value & bit) {
                dst->word = *src << 16;
            }
            bit <<= 1;
            dst++;
            src++;
        }
        src++; // skips the pad of the SVECTOR
    }
    func_801A3410();
    value = D_801BFD94->unk18.bytes[0];
    D_801B08C0[value]();
    D_801BFD98 += 3;
}

void func_801ABFB4(void) {
}

void func_801ABFBC(void) {
}

void func_801ABFC4(void) {
    s32 value = D_801BFD94->unk18.bytes[3]; // the match needs this local reused for the slot index and the script value
    BattleEffectSlot *slot = D_801BFD88->unk60[value];
    s32 size;
    s32 angle;
    s32 pos;

    func_801A21F8(&slot->unk060, D_801BFD98[1], 4096, &slot->mtx);
    if (D_801BFD7C->unk4A & D_801BFD7C_STRUCT_UNK4A_FLAG_8000) {
        size = slot->unk026;
        value = D_801BFD98[2];
        angle = D_801BFD98[3] << 4;
        pos = (rcos(angle) * size) >> 4;
        pos = pos * value / 65536;
        pos += D_801BFD78->unkF0.vec.vz;
        D_801BFD94->unk50[5].word = pos << 16;
        pos = (rsin(angle) * size) >> 4;
        pos = pos * value / 65536;
        pos += D_801BFD78->unkF0.vec.vx;
        D_801BFD94->unk50[3].word = pos << 16;
        pos = D_801BFD78->unkF0.vec.vy;
        D_801BFD94->unk50[4].word = pos << 16;
        D_801BFD98 += 4;
    } else {
        D_801BFD94->unk50[3].word = D_801BFD78->unkF0.vec.vx << 16;
        D_801BFD94->unk50[4].word = D_801BFD78->unkF0.vec.vy << 16;
        D_801BFD94->unk50[5].word = D_801BFD78->unkF0.vec.vz << 16;
        D_801BFD98 += 2;
    }
    D_801B08C0[D_801BFD94->unk18.bytes[0]]();
}

void func_801AC198(void) {
    s32 angle = D_801BFD98[1];
    s32 x;
    s32 y;
    s32 z;
    s32 i;
    s32 value; // the match needs this local reused for the slot index and the flags
    s32 temp; // the match needs this local reused for the running x sum and the divisor

    y = 0;
    x = 0;
    for (i = 0, z = 0; i < D_801BFD88->unk40.parts.unk1; i++) {
        BattleEffectSlot *slot;

        value = D_801BFD88->unk48[i];
        slot = D_801BFD88->unk60[value];
        func_801A21F8(&slot->unk060, angle, 4096, &slot->mtx);
        temp = x;
        x = temp + D_801BFD78->unkF0.vec.vx;
        y += D_801BFD78->unkF0.vec.vy;
        z += D_801BFD78->unkF0.vec.vz;
    }
    value = D_801BFD7C->unk4A >> 9;
    temp = D_801BFD88->unk40.parts.unk1;
    if (value & (D_801BFD7C_STRUCT_UNK4A_FLAG_1000 >> 9)) {
        x /= temp;
        D_801BFD94->unk50[3].word = x << 16;
    }
    if (value & (D_801BFD7C_STRUCT_UNK4A_FLAG_2000 >> 9)) {
        y /= temp;
        D_801BFD94->unk50[4].word = y << 16;
    }
    if (value & (D_801BFD7C_STRUCT_UNK4A_FLAG_4000 >> 9)) {
        z /= temp;
        D_801BFD94->unk50[5].word = z << 16;
    }
    D_801B08C0[D_801BFD94->unk18.bytes[0]]();
    D_801BFD98 += 2;
}

void func_801AC3B4(void) {
    s32 value = D_801BFD98[1];

    D_801BFD94->unk18.bytes[0] = value >> 8;
    D_801BFD94->unkA0 = D_801BFD98 + 2;
    D_801BFD98 += (value & 0xF) + 2;
}

void func_801AC3FC(void) {
    // The match needs the flags sign-extended when loaded but not on every pass, so an s32 and a cast.
    s32 flags = (s16)D_801BFD7C->unk4A;
    BattleEffectSlot *slot = D_801BFD88->unk60[D_801BFD94->unk18.bytes[3]];
    s32 size = slot->unk026;
    s32 above;
    s32 below;
    s32 value; // the match needs this local reused for the script value and the product
    u8 *dst;
    s32 i;

    if (flags & D_801BFD7C_STRUCT_UNK4A_FLAG_200) {
        func_801A21F8(&slot->unk060, 0, 4096, &slot->mtx);
        // unk036 is unsigned in the shared struct, but the original loads it sign-extended here.
        above = D_801BFD78->unkF0.fields.unk4 - (s16)slot->unk036;
        below = slot->unk03C - D_801BFD78->unkF0.fields.unk4;
        if (above < below) {
            above = below;
        }
        if (size < above) {
            size = above;
        }
    }
    value = D_801BFD98[1];
    value = (value * size) << 8;
    dst = (u8 *)D_801BFD94->unk50;
    /**
     * The match needs i to count bytes, with a signed limit; indexing the array makes gcc walk a pointer.
     * The address of each element is a byte address because of that, so the store casts it back to the
     * element's type.
     */
    for (i = 0; i < (s32)sizeof(D_801BFD94->unk50); i += sizeof(D_801BFD94_Struct_Unk50)) {
        if (flags & D_801BFD7C_STRUCT_UNK4A_FLAG_8000) {
            ((D_801BFD94_Struct_Unk50 *)&dst[i])->word = value;
        }
        flags <<= 1;
    }
    D_801B08C0[D_801BFD94->unk18.bytes[0]]();
    func_801A3410();
    D_801BFD98 += 2;
}

void func_801AC54C(void) {
    // The match needs the flags sign-extended when loaded but not on every pass, so an s32 and a cast.
    s32 flags = (s16)D_801BFD7C->unk4A;
    // The tables hold byte offsets, and GET_OFFSET adds in the wrong order for the match.
    u8 *src = (u8 *)&func_801A11DC(D_801BFD98[1])->unk8C;
    u8 *dst = (u8 *)D_801BFD94->unk50;
    s32 offset; // the match needs one local for both byte offsets
    s32 value;
    s32 i;

    for (i = 0; i < D_801BFD94_STRUCT_UNK50_COUNT; i++) {
        if (flags & D_801BFD7C_STRUCT_UNK4A_FLAG_8000) {
            offset = D_801B0C48[i];
            value = func_801A1674(*(s16 *)&src[offset]) << 16;
            offset = D_801B0C40[i];
            *(s32 *)&dst[offset] += value;
        }
        flags <<= 1;
    }
    D_801B08C0[D_801BFD94->unk18.bytes[0]]();
    func_801A3410();
    D_801BFD98 += 2;
}

void func_801AC670(void) {
    s32 angle = func_801A1674(4096);
    s32 radius = func_801A1674(D_801BFD98[2]) + D_801BFD98[1];

    D_801BFD94->unk50[5].word += (rcos(angle) * radius) << 4;
    radius = func_801A1674(D_801BFD98[4]) + D_801BFD98[3];
    D_801BFD94->unk50[3].word += (rsin(angle) * radius) << 4;
    D_801BFD98 += 5;
}

void func_801AC750(void) {
    D_801BFD94_Struct_Unk50 *src = D_801BFD94->unk50;
    s32 *dst = D_801BFD94->unk68.parts.unk0;
    // The match needs an s32 with the flags in its high half; an s16 is sign-extended again on every pass.
    s32 flags = D_801BFD7C->unk4A << 16;
    s32 scale = D_801BFD98[1];
    s32 divisor = D_801BFD98[2];
    s32 value;
    s32 i;

    // The match needs i to count bytes, with a signed limit; indexing the arrays makes gcc walk two pointers.
    for (i = 0; i < (s32)sizeof(D_801BFD94->unk50); i += sizeof(*src)) {
        if (flags < 0) {
            value = ((D_801BFD94_Struct_Unk50 *)((u8 *)src + i))->half.unk2;
            *(s32 *)((u8 *)dst + i) = ((value * scale - (value << 8)) << 8) / divisor;
        }
        flags <<= 1;
    }
    D_801BFD98 += 3;
}

void func_801AC804(void) {
}

void func_801AC80C(void) {
    u16 bits = D_801BFD7C->unk4A & D_801BFD7C_STRUCT_UNK4A_FLAG_200; // the match needs the bit in a u16 first
    s32 fromScript = bits;
    s32 frames = D_801BFD98[1];
    s32 divisor = frames * (frames + 1);
    D_801BFD94_Struct *target;
    D_801BFD94_Struct *src;
    s16 *dst;
    u16 flags;
    s32 value;
    s32 i;

    if (fromScript) { // the original leaves target unset here; the loop steps it but never reads through it
        D_801BFD98 += 2;
    } else {
        target = func_801A11DC(D_801BFD98[2]);
        D_801BFD98 += 3;
    }
    src = D_801BFD94;
    dst = D_801BFD94->unk68.parts.unk18;
    flags = D_801BFD7C->unk4A;
    for (i = 0; i < D_801BFD94_STRUCT_UNK50_COUNT; i++, flags <<= 1) {
        if (flags & D_801BFD7C_STRUCT_UNK4A_FLAG_8000) {
            if (fromScript) {
                value = src->unk68.words[0] * frames;
                value = (*D_801BFD98 << 16) - value;
                value /= divisor;
                D_801BFD98++;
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
        target = (D_801BFD94_Struct *)((u8 *)target + sizeof(D_801BFD94_Struct_Unk50));
        src = (D_801BFD94_Struct *)((u8 *)src + sizeof(D_801BFD94_Struct_Unk50));
    }
    func_801AC9C4();
}

static void func_801AC9C4(void) {
    s32 flags = 0;

    if (D_801BFD94->unk68.parts.unk18[0] != 0) {
        flags |= D_801BFD94_STRUCT_UNK1A_FLAG_1;
    }
    if (D_801BFD94->unk68.parts.unk18[1] != 0) {
        flags |= D_801BFD94_STRUCT_UNK1A_FLAG_1;
    }
    if (D_801BFD94->unk68.parts.unk18[2] != 0) {
        flags |= D_801BFD94_STRUCT_UNK1A_FLAG_1;
    }
    if (D_801BFD94->unk68.parts.unk18[3] != 0) {
        flags |= D_801BFD94_STRUCT_UNK1A_FLAG_8;
    }
    if (D_801BFD94->unk68.parts.unk18[4] != 0) {
        flags |= D_801BFD94_STRUCT_UNK1A_FLAG_8;
    }
    if (D_801BFD94->unk68.parts.unk18[5] != 0) {
        flags |= D_801BFD94_STRUCT_UNK1A_FLAG_8;
    }
    D_801BFD94->unk18.bytes[2] = flags;
}

void func_801ACA40(void) {
    s32 index = D_801BFD98[1];
    s32 value;

    if (index == 0) {
        // The original also tests index 3, one past the end of unk0, so the last test reads unkC.
        for (index = 1; index < FUNC_801ACA40_COUNT; index++) {
            if (D_801BFD94->unk0[index] == 0) {
                // The match needs the goto; a break and a second test of index adds instructions.
                goto store;
            }
        }
    } else {
    store:
        // unk0 holds addresses as s32. The match needs the sum in a local, with the offset first.
        value = D_801BFD98[2] + (s32)D_801BFD98;
        D_801BFD94->unk0[index] = PSX_KUSEG_AS(value, D_801BFD94->unk0[D_801BFD7C->unk43]);
        D_801BFD78->unkF0.fields.unk0.word = index;
        func_801ACF6C();
    }
    D_801BFD98 += 3;
}

void func_801ACAE8(void) {
    s32 index = D_801BFD98[1];
    s32 value;

    if (index == 0) {
        // The original also tests index 3, one past the end of unk0, so the last test reads unkC.
        for (index = 1; index < FUNC_801ACA40_COUNT; index++) {
            if (D_801BFD94->unk0[index] == 0) {
                // The match needs the goto; a break and a second test of index adds instructions.
                goto store;
            }
        }
    } else {
    store:
        // unk0 holds addresses as s32. The match needs the sum in a local, with the offset first.
        value = PSX_KUSEG(D_801BFD98[2] + (s32)D_801BFD98);
        D_801BFD94->unk0[index] = value;
        D_801BFD78->unkF0.fields.unk0.word = index;
        func_801ACF6C();
    }
    D_801BFD98 += 3;
}

void func_801ACB9C(void) {
    s32 index = D_801BFD7C->unk4A >> 14;

    if (index == 0) {
        D_801BFD94->unk0[2] = 0;
        D_801BFD94->unk0[1] = 0;
    } else {
        D_801BFD94->unk0[index] = 0;
    }
    D_801BFD98++;
}

void func_801ACBF8(void) {
    s32 value = D_801BFD98[1];

    D_801BFD98++;
    D_801BFD94->unk12 = value;
}

void func_801ACC1C(void) {
    D_801BFD94_Struct *entry;
    D_801BFD94_Struct *current;
    func_801ACC1C_saved saved;
    func_801ACC1C_dst dst;
    s32 *src;
    u8 *list;
    s32 value;
    s32 i;
    s32 index;

    list = D_801BFDA4;
    saved.word = D_801BFD88->unk38 - 1;
    value = list[saved.word];
    if (value == D_801BFDA4_VALUE_FF) { // when this fails, the original still stores entry at the end, unset
        i = 0;
        // Both loops use goto because gcc loads 0xFF only once, before the loop, in a while (1) loop, and copies
        // the test of a while loop to its end.
    find:
        value = list[i];
        if (value != D_801BFDA4_VALUE_FF) {
            i++;
            goto find;
        }
        index = 0;
        entry = D_801BFD80->unk90;
    search:
        if (entry->unk0[0] != 0) {
            entry++;
            index++;
            goto search;
        }
        list[i] = index;
        // unk0 holds addresses as s32. The match needs the offset read into the local before the address is added.
        value = D_801BFD98[1];
        value += (s32)D_801BFD98;
        entry->unk0[0] = PSX_KUSEG_AS(value, D_801BFD94->unk0[D_801BFD7C->unk43]);
        D_801BFD88->unk18++;
        func_801A0FB4(index);
        entry->unk50[3].word = D_801BFD94->unk50[3].word;
        entry->unk50[4].word = D_801BFD94->unk50[4].word;
        entry->unk50[5].word = D_801BFD94->unk50[5].word;
        entry->unk50[0].word = D_801BFD94->unk50[0].word;
        entry->unk50[1].word = D_801BFD94->unk50[1].word;
        entry->unk50[2].word = D_801BFD94->unk50[2].word;
        entry->unk18.bytes[0] = D_801BFD94->unk18.bytes[0];
        entry->unk48 = D_801BFD94->unk48;
        entry->unk18.bytes[3] = D_801BFD94->unk18.bytes[3];
        // The match needs i cleared before the pointers are set, and the pointer walks.
        i = 0;
        src = D_801BFD94->unkB0.words;
        dst.words = entry->unkB0.words;
        for (; i < D_801BFD94_STRUCT_UNKB0_COUNT; i++) {
            *dst.words++ = *src++;
        }
        current = D_801BFD94;
        entry->unk14 = current->unk12;
        entry->unk16 = current->unk14;
        // The match needs the cast for an unsigned load; func_801AF9E0 needs the field to be signed.
        dst.word = (u16)D_801BFD88->unk0;
        D_801BFD88->unk0 = dst.word + 1;
        entry->unk12 = dst.word;
        D_801BFD94 = entry;
        saved.ptr = current;
        value = entry->unk18.bytes[0];
        D_801B08C0[value]();
        func_801A3410();
        D_801BFD94 = saved.ptr;
    }
    D_801BFD78->unkF0.fields.unkC.structPtr = entry;
    D_801BFD98 += 2;
}

void func_801ACE2C(void) {
    func_801ACC1C();
    D_801BFD78->unkF0.fields.unkC.structPtr->unk12 = *D_801BFD98++;
}

void func_801ACE6C(void) {
    s32 remaining = D_801BFD88->unk40.parts.unk1;
    s32 i;

    // The match needs the separate countdown; comparing i with the count adds instructions.
    for (i = 0; remaining > 0; i++) {
        remaining--;
        func_801ACC1C();
        D_801BFD78->unkF0.fields.unkC.structPtr->unk18.bytes[3] = D_801BFD88->unk48[i];
        D_801BFD98 -= 2;
    }
    D_801BFD98 += 2;
}

void func_801ACF1C(void) {
    D_801BFD94_Struct *current;
    D_801BFD94_Struct *previous;

    func_801ACC1C();
    current = D_801BFD78->unkF0.fields.unkC.structPtr;
    previous = current - 1;
    current->unk14 = previous->unk12;
    current->unk16 = previous->unk14;
}

void func_801ACF64(void) {
}

static void func_801ACF6C(void) {
    s32 index = D_801BFD78->unkF0.fields.unk0.word;

    D_801BFD94->unkC[index] = 0;
    D_801BFD94->unk44[index] = 0;
}

void func_801ACF98(void) {
    D_801BFD94->unk18.bytes[0] = D_801BFD98[1];
    D_801BFD94->unkB0.parts.unk0 = D_801BFD98[2];
    D_801B08C0[D_801BFD94->unk18.bytes[0]]();
    D_801BFD98 += 3;
}

void func_801AD018(void) {
    s32 value = D_801BFD98[1]; // the match needs this local reused for the script value and the height difference
    s32 index;
    D_801BFD94_Struct *target;

    D_801BFD94->unk18.bytes[0] = value;
    index = D_801BFD98[2];
    D_801BFD94->unkB0.parts.unk0 = index;
    target = func_801A11DC(index);
    if (value == FUNC_801AD018_VALUE_3) {
        D_801BFD94->unk50[5].word =
            func_801A2194(target->unk94.vx, target->unk94.vz, D_801BFD94->unk94.vx, D_801BFD94->unk94.vz) << 16;
        D_801BFD94->unk50[3].word = D_801BFD78->unkF0.fields.unkC.word << 16;
        value = D_801BFD94->unk94.vy - target->unk94.vy;
        D_801BFD94->unk50[4].word = value << 16;
    }
    D_801B08C0[D_801BFD94->unk18.bytes[0]]();
    D_801BFD98 += 3;
}

void func_801AD120(void) {
}

void func_801AD128(void) {
    func_801A17B8(D_801BFD98[1]);
    D_801BFD94->unk1E = 1;
    D_801BFD98 += 2;
}

void func_801AD17C(void) {
    func_801AD128();
    D_801BFD94->unk1C = 0x16;
}

void func_801AD1A8(void) {
    func_801AD128();
    D_801BFD94->unk1E = 2;
    D_801BFD94->unkB8[0].word = *D_801BFD98++;
}

void func_801AD1F0(void) {
    func_801AD128();
    D_801BFD94->unk1E = D_801BFD7C->unk4A >> 12;
}

void func_801AD228(void) {
    func_801AD128();
    D_801BFD94->unk1E = 9;
}

void func_801AD254(void) {
    func_801AD128();
    D_801BFD94->unk1C = 5;
}

void func_801AD280(void) {
    func_801AD128();
    D_801BFD94->unk1C = 6;
}

void func_801AD2AC(void) {
    s32 mask = D_801BFD7C->unk4A >> 9;
    s32 value = D_801BFD94->unkDE;

    // The match needs the result in a local; &= on the field gives other registers.
    value &= ~mask;
    D_801BFD94->unkDE = value;
    D_801BFD98++;
}

void func_801AD2EC(void) {
    s32 value = D_801BFD7C->unk4A >> 9;

    if (value & D_801BFD94_STRUCT_UNKDE_MASK_3) {
        D_801BFD94->unkDE = value;
    } else {
        D_801BFD94->unkDE |= value;
    }
    D_801BFD98++;
}

void func_801AD34C(void) {
    s32 mask = D_801BFD7C->unk4A >> 9;
    s32 value = D_801BFD94->unkDE;
    s16 *dest;

    // The match needs the result in a local, as in func_801AD2AC.
    value |= mask;
    D_801BFD94->unkDE = value;
    // The match needs a pointer to the field; a direct store is moved after the D_801BFD98 update.
    dest = &D_801BFD94->unkB8[2].half[0];
    *dest = D_801BFD98[1];
    D_801BFD98 += 2;
}

void func_801AD390(void) {
    D_801BFD94->unkCA |= D_801BFD94_STRUCT_UNKCA_FLAG_8000;
    D_801BFD98++;
}

void func_801AD3B8(void) {
    D_801BFD94->unkCA &= ~D_801BFD94_STRUCT_UNKCA_FLAG_8000;
    D_801BFD98++;
}

void func_801AD3E0(void) {
    func_801A10EC(D_801BFD7C->unk42);
    D_801BFD98++;
}

void func_801AD41C(void) {
    func_801A10EC(D_801BFD7C->unk42);
    D_801BFD98++;
}

void func_801AD458(void) {
    func_801A114C(D_801BFD7C->unk42);
    D_801BFD98++;
}

void func_801AD494(void) {
    D_801BFD94->unkCA = D_801BFD98[1];
    D_801BFD98 += 2;
}

void func_801AD4B8(void) {
}

void func_801AD4C0(void) {
}

void func_801AD4C8(void) {
}

void func_801AD4D0(void) {
    BattleEffectSlot *slot = D_801BFD88->unk60[D_801BFD94->unk18.bytes[3]];

    if (!(D_801BFD7C->unk4A & D_801BFD7C_STRUCT_UNK4A_FLAG_8000)) {
        slot->flags |= BATTLE_SLOT_FLAG_UNK20;
        D_801BFD80->unk7C = func_800BC060(slot, D_801BFD7C->unk4C, 4, D_801BFD80->unk7C);
    } else {
        slot->flags &= ~BATTLE_SLOT_FLAG_UNK20;
    }
    D_801BFD98++;
}

void func_801AD57C(void) {
    D_801BFD94_Struct *source = func_801A11DC(D_801BFD98[1]);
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
    // The match needs a pointer to the field; a direct load is moved before the D_801BFD98 update.
    dest = &D_801BFD94->unkCC;
    D_801BFD98 += 2;
    // The match needs the kept top byte in blue, as in func_801AD65C.
    blue = *dest & D_801BFD94_STRUCT_UNKCC_MASK_FF000000;
    *dest = color | blue;
}

void func_801AD65C(void) {
    s32 color;
    s32 green;
    s32 blue;

    if (D_801BFD7C->unk4A & D_801BFD7C_STRUCT_UNK4A_FLAG_8000) {
        color = D_801BFD98[1];
        D_801BFD98 += 2;
        green = color << 8;
        blue = color << 16;
    } else {
        color = D_801BFD98[1];
        green = D_801BFD98[2];
        blue = D_801BFD98[3];
        D_801BFD98 += 4;
        green <<= 8;
        blue <<= 16;
    }
    color = color | green | blue;
    // The match needs the kept top byte in blue; a single expression gives other registers.
    blue = D_801BFD94->unkCC & D_801BFD94_STRUCT_UNKCC_MASK_FF000000;
    D_801BFD94->unkCC = color | blue;
}

void func_801AD6E8(void) {
    D_801BFD94_Struct *source = func_801A11DC(D_801BFD98[1]);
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
    // The match needs a pointer to the field; a direct load is moved before the D_801BFD98 update.
    dest = &D_801BFD94->unkCC;
    D_801BFD98 += 2;
    // The match needs the kept top byte in blue, as in func_801AD65C.
    blue = *dest & D_801BFD94_STRUCT_UNKCC_MASK_FF000000;
    *dest = color | blue;
}

void func_801AD80C(void) {
    s32 color;
    s32 green;
    s32 blue;

    color = D_801BFD94->unk8C.vx;
    if (color > 0xFF) {
        color = 0xFF;
    } else if (color < 0) {
        color = 0;
    }
    green = D_801BFD94->unk8C.vy;
    if (green > 0xFF) {
        green = 0xFF;
    } else if (green < 0) {
        green = 0;
    }
    blue = D_801BFD94->unk8C.vz;
    if (blue > 0xFF) {
        blue = 0xFF;
    } else if (blue < 0) {
        blue = 0;
    }
    green <<= 8;
    blue <<= 16;
    color = color | green | blue;
    // The match needs the kept top byte in blue, as in func_801AD65C.
    blue = D_801BFD94->unkCC & D_801BFD94_STRUCT_UNKCC_MASK_FF000000;
    D_801BFD94->unkCC = color | blue;
    D_801BFD98++;
}

void func_801AD8E8(void) {
    s32 value = D_801BFD7C->unk4A >> 9;

    if (value < 4) {
        value <<= 5;
        value |= D_801BFD94->unk8C.pad & D_801BFD94_STRUCT_UNK92_MASK_19F;
        D_801BFD94->unk8C.pad = value;
        D_801BFD94->unkCC |= D_801BFD94_STRUCT_UNKCC_FLAG_2000000;
    } else {
        value = D_801BFD94->unk8C.pad;
        // The match needs the 16-bit mask; ~0x60 is loaded into a register instead.
        value &= D_801BFD94_STRUCT_UNK92_MASK_FF9F;
        value |= D_801BFD94_STRUCT_UNK92_FLAG_20;
        D_801BFD94->unkCC &= ~D_801BFD94_STRUCT_UNKCC_FLAG_2000000;
        D_801BFD94->unk8C.pad = value;
    }
    D_801BFD98++;
}

void func_801AD97C(void) {
    s32 value = D_801BFD98[1];
    s32 high;

    D_801BFD98 += 2;
    // The match needs both parts split into locals; a single expression makes gcc load the value too late.
    high = (value & 0x1F0) << 2;
    value &= 0xF;
    D_801BFD94->unk94.pad = D_801BFD88->unk1C + value + high;
}

void func_801AD9C4(void) {
    s16 value = D_801BFD98[1];
    // The match needs this second local; shifting value itself fills the delay slot of the first call differently.
    s32 bank = value;
    s32 position;
    s32 offset; // The match needs this reused for the top four bits of unk4A.
    s32 *copy;
    D_801BFD94_Struct *source;

    func_801A1AA8(value & 0xFF);
    D_801BFD78->unkF0.fields.unk0.word = D_801BFD78->unkF0.fields.unkC.word;
    // The match needs copy; indexing D_801C0CE4 directly loads its address too late.
    copy = D_801C0CE4;
    D_801BFD78->unkF0.pointers.unk8 = (u16 *)&copy[(bank >> 8) * FUNC_801ADD90_COUNT];
    position = D_801BFD98[2];
    offset = position & 0xFF;
    // The match needs this line before the store to unkC; after it, position gets another register.
    D_801BFD78->unkF0.pointers.unk0 += offset;
    D_801BFD78->unkF0.pointers.unkC = position;
    D_801BFD78->unkF0.pointers.unk8 += offset;
    offset = D_801BFD7C->unk4A >> 12;
    switch (offset) {
    case 1:
        D_801BFD78->unkF0.pointers.unk4 = D_801BFD98[3];
        source = func_801A11DC(D_801BFD98[4]);
        func_801A1C64(source->unk8C.vx, source->unk8C.vy, source->unk8C.vz);
        D_801BFD98 += 5;
        break;
    case 2:
        D_801BFD78->unkF0.pointers.unk4 = D_801BFD98[3];
        func_801A1C64(D_801BFD94->unk8C.vx, D_801BFD94->unk8C.vy, D_801BFD94->unk8C.vz);
        D_801BFD98 += 4;
        break;
    default:
        D_801BFD78->unkF0.pointers.unk4 = 256;
        func_801A1C64(D_801BFD94->unk8C.vx, D_801BFD94->unk8C.vy, D_801BFD94->unk8C.vz);
        D_801BFD98 += 3;
        break;
    }
}

void func_801ADB3C(void) {
}

void func_801ADB44(void) {
}

void func_801ADB4C(void) {
    // The four bytes of the colour are read as one word.
    u32 color = *(u32 *)&D_800E3D10;
    SVECTOR *offset;
    s32 channel;
    s32 red;
    s32 green;
    s32 blue;
    u32 *dest;

    if (D_801BFD7C->unk4A >> 9) {
        offset = &D_801BFD94->unk8C;
    } else {
        offset = &D_801BFD94->unk94;
    }
    // The match needs channel shared by all three colours; separate expressions give other registers.
    channel = color & 0xFF;
    red = channel - 0x80;
    // The match needs the cast; without it this is a logical shift.
    channel = (s32)(color & 0xFF00) >> 8;
    green = channel - 0x80;
    channel = (color >> 16) & 0xFF;
    blue = channel - 0x80;
    D_801BFD78->unkF0.fields.unk0.word = offset->vx + red;
    D_801BFD78->unkF0.fields.unk4 = offset->vy + green;
    D_801BFD78->unkF0.fields.unk8 = offset->vz + blue;
    func_801A20C4();
    // The match needs a pointer to the field; a direct store is moved after the D_801BFD98 update.
    dest = &D_801BFD88->unk60[D_801BFD94->unk18.bytes[3]]->unk028.word;
    *dest = D_801BFD78->unkF0.fields.unkC.word;
    D_801BFD98++;
}

void func_801ADC34(void) {
    BattleTint *tint;
    s32 level;
    s32 color;
    s32 count;

    D_801BFD78->unkF0.fields.unk0.word = D_801BFD94->unk94.vx;
    D_801BFD78->unkF0.fields.unk4 = D_801BFD94->unk94.vy;
    D_801BFD78->unkF0.fields.unk8 = D_801BFD94->unk94.vz;
    func_801A20C4();
    color = D_801BFD78->unkF0.fields.unkC.word;
    level = D_801BFD94->unk8C.vx << 4;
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
    D_801BFD98++;
}

void func_801ADCFC(s32 arg0, s32 *arg1, s16 *arg2) {
    // The match needs these two sums done on integers; indexing arg2 swaps the operands of the add.
    D_801BFD94->unkB8[0].ptr = (s16 *)(D_801BFD98[1] * sizeof(s16) + (intrptr_t)arg2);
    D_801BFD94->unkB8[1].ptr = (s16 *)(D_801BFD98[2] * sizeof(s16) + (intrptr_t)arg2);
    // The match needs arg2 reused here; indexing D_801C0CE4 directly gives other registers.
    arg2 = (s16 *)D_801C0CE4;
    D_801BFD94->unkB8[2].ptr = &arg2[D_801BFD98[3]];
    D_801BFD94->unkB8[3].word = D_801BFD98[4];
    func_801A1188(29);
    D_801BFD98 += 5;
}

void func_801ADD88(void) {
}

void func_801ADD90(s32 arg0, s32 *arg1, s32 *arg2) {
    s16 *operands = D_801BFD98;
    s32 *copy = D_801C0CE4;
    s32 i;

    arg1 += operands[1] * FUNC_801ADD90_COUNT;
    arg2 += operands[2] * FUNC_801ADD90_COUNT;
    copy += operands[1] * FUNC_801ADD90_COUNT;
    // The match needs all three pointers walked; indexing them changes the registers.
    for (i = 0; i < FUNC_801ADD90_COUNT; i++) {
        s32 value = *arg2++;

        *copy = value;
        *arg1++ = value;
        copy++;
    }
    D_801BFD98 += 3;
}

void func_801ADDFC(void) {
    if (D_801C0C60 == 0) {
        s32 value = D_801BFD7C->unk4A; // The match needs this reused for the rectangle's index.

        if (value & D_801BFD7C_STRUCT_UNK4A_FLAG_8000) {
            value = D_801BFD98[1];
            // The match needs the byte offset added first; indexing unk98 swaps the operands.
            func_800BB024(GET_OFFSET(RECT, D_801BFD80->unk98, value * sizeof(RECT)), D_801BFD80->unkB4);
            D_801BFD98 += 2;
        } else if (value & D_801BFD7C_STRUCT_UNK4A_FLAG_4000) {
            value = D_801BFD98[1];
            func_800BB024(GET_OFFSET(RECT, D_801BFD80->unk98, value * sizeof(RECT)),
                          // The match needs the pointer added first; GET_OFFSET swaps the operands.
                          (u16 *)((u8 *)D_801BF814[D_801BFD98[2] & 0x7F] + (D_801BFD98[3] << 12)));
            D_801BFD98 += 4;
        } else if (value & D_801BFD7C_STRUCT_UNK4A_FLAG_2000) {
            // The rectangle is stored in the script itself.
            func_800BB024((RECT *)&D_801BFD98[1], D_801BFD80->unkB4);
            D_801BFD98 += 5;
        } else {
            func_801AE378();
        }
    } else {
        D_801BFD7C->unk3E = D_801BFD94->unkC8;
    }
}

static void func_801ADF48(s32 arg0) {
    func_801AE404(arg0);
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801ADF68);

void func_801ADFD8(void) {
    D_801BFD98 += 4;
}

void func_801ADFF0(void) {
    D_801BFD98 += 3;
}

void func_801AE008(void) {
    D_801BFD98 += 5;
}

void func_801AE020(void) {
}

void func_801AE028(void) {
    s32 value = D_801BFD98[1];

    if (value != -1) {
        func_801A1B14(value);
        D_801BFD94->unk8C.pad = D_801BFD78->unkF0.fields.unkC.word;
        D_801BFD94->unk9E = D_801BFD78->unkF0.fields.unk8;
        D_801BFD94->unk94.pad = func_801A1B8C(value);
    } else {
        D_801BFD94->unk8C.pad = 0;
        D_801BFD94->unk94.pad = 0;
        D_801BFD94->unk9E = 0;
    }
    D_801BFD98 += 2;
}

void func_801AE0D0(void) {
    D_801BFD94->unk8C.pad = D_801BFD98[1];
    D_801BFD94->unk94.pad = D_801BFD98[2];
    D_801BFD98 += 3;
}

void func_801AE100(void) {
    D_801BFD78->unkF0.fields.unk0.word = D_801BFD98[1];
    D_801BFD78->unkF0.fields.unk4 = D_801BFD98[2];
    func_801A5420();
    D_801BFD98 += 3;
}

void func_801AE158(void) {
    RECT *rect;
    u16 *pixels;
    s32 value; // The match needs one local for the byte offsets and the rectangle's width.

    if (D_801BFD7C->unk4A & D_801BFD7C_STRUCT_UNK4A_FLAG_8000) {
        s16 *operands = D_801BFD98;
        s16 *next = &operands[1]; // The match needs the operands read by walking a pointer.
        s32 block;

        pixels = (u16 *)func_801A0000; // the start of this overlay, which the offset counts from
        value = *next++;
        block = *next++;
        D_801BFD98 = next;
        // The match needs the pointer added first; GET_OFFSET swaps the operands.
        rect = (RECT *)((u8 *)operands + value);
        value = block << 4;
        pixels = GET_OFFSET(u16, pixels, value);
    } else {
        // The rectangle is stored in the script itself.
        rect = (RECT *)&D_801BFD98[1];
        // The match needs the size read through D_801BFD98; reading it through rect changes the loads.
        value = D_801BFD98[3];
        pixels = func_801A1604(value * D_801BFD98[4] * sizeof(u16));
        D_801BFD94->unkB8[3].halfPtr = pixels;
        D_801BFD98 += 5;
    }
    func_801A2894(rect, pixels);
}

// When the flag isn't set, the original passes on whatever $v1 and $a3 hold.
void func_801AE21C(s32 arg0, s32 arg1, s32 arg2, u16 *arg3) {
    RECT *rect;

    if (D_801BFD7C->unk4A & D_801BFD7C_STRUCT_UNK4A_FLAG_8000) {
        s16 *operands = D_801BFD98;
        s16 *next = &operands[1]; // The match needs the operands read by walking a pointer.
        s32 value;
        s32 block;

        arg3 = (u16 *)func_801A0000; // the start of this overlay, which the offset counts from
        value = *next++;
        block = *next++;
        D_801BFD98 = next;
        // The match needs the pointer added first; GET_OFFSET swaps the operands.
        rect = (RECT *)((u8 *)operands + value);
        value = block << 4;
        arg3 = GET_OFFSET(u16, arg3, value);
    }
    func_801A2818(rect, arg3);
}

void func_801AE284(void) {
}

void func_801AE28C(void) {
    RECT *rect;
    u8 *src;
    u8 *dst;
    s32 size;
    s32 i;

    func_801A19E4(D_801BFD98[1]);
    rect = D_801BFD78->unkF0.fields.unk0.rectPtr;
    size = rect->w * rect->h * sizeof(u16);
    src = (u8 *)D_801BFD78->unkF0.fields.unkC.halfPtr;
    // The match needs the start of this overlay, which the offset counts from, in dst first.
    dst = (u8 *)func_801A0000;
    dst = GET_OFFSET(u8, dst, (D_801BFD98[2] << 4));
    // The casts are needed for the match; comparing the pointers themselves is unsigned.
    if ((intrptr_t)src < (intrptr_t)dst) {
        // Copies backwards because the two blocks can overlap. The original never copies the first word here.
        // The match needs size reused as the index.
        for (size -= sizeof(s32); size > 0; size -= sizeof(s32)) {
            *(s32 *)&dst[size] = *(s32 *)&src[size];
        }
    } else {
        for (i = 0; i < size; i += sizeof(s32)) {
            *(s32 *)&dst[i] = *(s32 *)&src[i];
        }
    }
    D_801BFD98 += 3;
}

static s32 func_801AE378(void) {
    s32 result;

    func_801A19E4(D_801BFD98[1]);
    result = func_801A18F0(D_801BFD78->unkF0.fields.unk0.rectPtr, D_801BFD78->unkF0.fields.unkC.halfPtr);
    if (result == 0) {
        D_801BFD98 += 2;
    } else {
        D_801BFD7C->unk3E = D_801BFD94->unkC8;
    }
    return result;
}

static s32 func_801AE404(s32 arg0) {
    if (D_801C0C60 == 0) {
        func_801A1AA8(D_801BFD98[1]);
        arg0 = func_801A18F0(D_801BFD78->unkF0.fields.unk0.rectPtr, D_801BFD78->unkF0.fields.unkC.halfPtr);
        if (arg0 == 0) {
            D_801BFD98 += 2;
        } else {
            D_801BFD7C->unk3E = D_801BFD94->unkC8;
        }
    } else {
        D_801BFD7C->unk3E = D_801BFD94->unkC8;
    }
    return arg0;
}

void func_801AE4A4(void) {
    D_801BFF24_Struct *matrix = func_801A1324();
    s32 *src;
    s32 *dst;
    s16 *cell;

    RotMatrix(&D_801BFD94->unk94, &matrix->mtx);
    // The match needs both translations copied through pointers.
    src = D_801BFF24[0].mtx.t;
    dst = matrix->mtx.t;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    MulMatrix2(&D_801BFF24[0].mtx, &matrix->mtx);
    // matrix is one of the slots 1 to 63 of D_801BFF24, so matrix[2] is another slot of that array.
    // For slots 62 and 63 the original writes past its end. The match needs the store made through
    // a pointer; assigning the element directly lets gcc load D_801BFD98 before the store.
    cell = &matrix[2].mtx.m[1][1];
    *cell = 0;
    D_801BFD98 += 2;
}

void func_801AE528(void) {
    D_801BFF24_Struct *matrix = func_801A1324();
    s32 *last;
    s16 *cell;

    SetRotMatrix(&D_801BFF24[0].mtx);
    SetTransMatrix(&D_801BFF24[0].mtx);
    RotTrans(&D_801BFD94->unk94, (VECTOR *)matrix->mtx.t, &D_801BFD78->unkF0.fields.unk0.word);
    matrix->words[0] = D_801BFF24[0].words[0];
    matrix->words[1] = D_801BFF24[0].words[1];
    matrix->words[2] = D_801BFF24[0].words[2];
    matrix->words[3] = D_801BFF24[0].words[3];
    // The match needs these two stores made through pointers; assigning the fields directly lets gcc
    // load D_801BFD80 and D_801BFD98 before the stores.
    last = &matrix->words[4];
    *last = D_801BFF24[0].words[4];
    cell = &matrix->parts.unk12;
    *cell = D_801BFD80->unk2;
    D_801BFD98 += 2;
}

void func_801AE5FC(void) {
    D_801BFF24_Struct *matrix = func_801A1324();
    // The match needs this read in its own statement, before D_801BFD94 is loaded.
    s32 mode = D_801BFD7C->unk4A >> 12;
    s32 *z;
    s16 *cell;

    MulMatrix0(&D_801BFF24[0].mtx, func_801A1440(&D_801BFD94->unk8C, mode), &matrix->mtx);
    matrix->mtx.t[0] = D_801BFD94->unk94.vx;
    matrix->mtx.t[1] = D_801BFD94->unk94.vy;
    // The match needs these two stores made through pointers; assigning the fields directly lets gcc
    // load D_801BFD80 and D_801BFD98 before the stores.
    z = &matrix->mtx.t[2];
    *z = D_801BFD94->unk94.vz;
    cell = &matrix->parts.unk12;
    *cell = D_801BFD80->unk2;
    D_801BFD98 += 2;
}

void func_801AE6B4(void) {
    D_801BFF24_Struct *matrix = func_801A1324();
    s16 *cell;

    SetRotMatrix(&D_801BFF24[0].mtx);
    SetTransMatrix(&D_801BFF24[0].mtx);
    RotTrans(&D_801BFD94->unk94, (VECTOR *)matrix->mtx.t, &D_801BFD78->unkF0.fields.unk0.word);
    MulMatrix0(&D_801BFF24[0].mtx, func_801A1440(&D_801BFD94->unk8C, D_801BFD7C->unk4A >> 12), &matrix->mtx);
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801BFD98 before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801BFD98 += 2;
}

void func_801AE768(void) {
    D_801BFF24_Struct *matrix = func_801A1324();
    D_801BFF24_Struct *entry = func_801A13B4(D_801BFD98[2]);
    D_801BFF24_Struct *base = D_801BFF24; // the match needs the address in a local
    s32 *dst;
    s16 *cell;

    RotMatrix(&D_801BFD94->unk8C, &matrix->mtx);
    MulMatrix(&matrix->mtx, &base->mtx);
    MulMatrix(&matrix->mtx, &entry->mtx);
    // The match needs the translation written through a pointer.
    dst = matrix->mtx.t;
    dst[0] = D_801BFD94->unk94.vx;
    dst[1] = D_801BFD94->unk94.vy;
    dst[2] = D_801BFD94->unk94.vz;
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801BFD98 before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801BFD98 += 3;
}

void func_801AE83C(void) {
    D_801BFF24_Struct *matrix = func_801A1324();
    // The match needs this read in its own statement, before D_801BFD94 is loaded.
    s32 mode = D_801BFD7C->unk4A >> 12;
    // The rotation is copied a word at a time, which a plain MATRIX has no fields for.
    D_801BFF24_Struct *rotation = (D_801BFF24_Struct *)func_801A1440(&D_801BFD94->unk8C, mode);
    s32 *dst;
    s16 *cell;

    matrix->words[0] = rotation->words[0];
    matrix->words[1] = rotation->words[1];
    matrix->words[2] = rotation->words[2];
    matrix->words[3] = rotation->words[3];
    // The match needs these three stores made through pointers; assigning the fields directly lets gcc
    // load D_801BFD94, D_801BFD80 and D_801BFD98 before the stores.
    dst = &matrix->words[4];
    *dst = rotation->words[4];
    matrix->mtx.t[0] = D_801BFD94->unk94.vx;
    matrix->mtx.t[1] = D_801BFD94->unk94.vy;
    dst = &matrix->mtx.t[2];
    *dst = D_801BFD94->unk94.vz;
    cell = &matrix->parts.unk12;
    *cell = D_801BFD80->unk2;
    D_801BFD98 += 2;
}

void func_801AE91C(void) {
    D_801BFF24_Struct *matrix = func_801A1324();
    s16 *cell;

    SetRotMatrix(&D_801BFF24[0].mtx);
    SetTransMatrix(&D_801BFF24[0].mtx);
    RotTrans(&D_801BFD94->unk94, (VECTOR *)matrix->mtx.t, &D_801BFD78->unkF0.fields.unk0.word);
    RotMatrix(&D_801BFD94->unk8C, &matrix->mtx);
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801BFD98 before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801BFD98 += 2;
}

void func_801AE9AC(void) {
    D_801BFD98 += 2;
}

void func_801AE9C4(void) {
    s32 index = D_801BFD98[1];
    D_801BFD94_Struct *target = func_801A11DC(index);
    D_801BFF24_Struct *matrix = func_801A1324();
    func_801AE9C4_saved saved;
    MATRIX *parent;
    MATRIX *local;

    // func_801A1324 works on the entry D_801BFD94 points at, so it is switched to target and back.
    saved.ptr = D_801BFD94;
    D_801BFD94 = target;
    if (index == 0) {
        parent = &D_801BFF24[0].mtx;
    } else {
        parent = &func_801A1324()->mtx;
    }
    D_801BFD94 = saved.ptr;
    saved.word = D_801BFD98[2];
    local = &matrix->mtx;
    if (saved.word != 0) {
        // The script holds a byte offset into the entry. GET_OFFSET adds the operands in the wrong order for the match.
        local = (MATRIX *)((u8 *)D_801BFD94 + saved.word);
    }
    CompMatrix(parent, local, &matrix->mtx);
    if (D_801BFD7C->unk4A & D_801BFD7C_STRUCT_UNK4A_FLAG_8000) {
        matrix->parts.unk12 = D_801BFD80->unk2;
    } else {
        matrix->parts.unk12 = 0;
    }
    D_801BFD98 += 3;
}

void func_801AEABC(void) {
    D_801BFD94_Struct *target = func_801A11DC(D_801BFD98[1]);
    D_801BFD94_Struct *entry = D_801BFD94;
    s16 *cell;
    s32 offset;
    MATRIX *src;
    MATRIX *dst;

    // func_801A1324 works on the entry D_801BFD94 points at, so it is switched to target and back.
    D_801BFD94 = target;
    // The match needs both offsets read through a pointer; indexing D_801BFD98 directly lets gcc read
    // them before the stores to D_801BFD94.
    cell = &D_801BFD98[2];
    offset = *cell;
    if (offset == 0) {
        src = &func_801A1324()->mtx;
    } else {
        src = (MATRIX *)((u8 *)target + offset); // the script holds a byte offset into the entry
    }
    D_801BFD94 = entry;
    cell = &D_801BFD98[3];
    offset = *cell;
    if (offset == 0) {
        dst = &func_801A1324()->mtx;
    } else {
        dst = (MATRIX *)((u8 *)entry + offset);
    }
    func_801A15C0(dst, src);
    D_801BFD98 += 4;
}

void func_801AEB78(void) {
    s32 value = D_801BFD98[1];

    D_801BFD98 += 2;
    D_801BFD94->unk9C = value;
}

void func_801AEB9C(void) {
    D_801BFD94_Struct *from;
    D_801BFD94_Struct *to;
    D_801BFF24_Struct *matrix;
    s16 *cell;

    if (D_801BFD98[1] == 0) {
        from = D_801BFD94;
    } else {
        from = func_801A11DC(D_801BFD98[1]);
    }
    if (D_801BFD98[2] == 0) {
        to = D_801BFD94;
    } else {
        to = func_801A11DC(D_801BFD98[2]);
    }
    matrix = func_801A1324();
    func_801A26E8(&from->unk94, &to->unk94, &matrix->mtx);
    if (D_801BFD7C->unk4A & D_801BFD7C_STRUCT_UNK4A_FLAG_1000) {
        matrix->mtx.t[0] = to->unk94.vx;
        matrix->mtx.t[1] = to->unk94.vy;
        matrix->mtx.t[2] = to->unk94.vz;
    } else {
        matrix->mtx.t[0] = from->unk94.vx;
        matrix->mtx.t[1] = from->unk94.vy;
        matrix->mtx.t[2] = from->unk94.vz;
    }
    CompMatrix(&D_801BFF24[0].mtx, &matrix->mtx, &matrix->mtx);
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801BFD98 before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801BFD98 += 3;
}

void func_801AECE0(void) {
    MATRIX *base = &D_801BFEE4.mtx;
    MATRIX *local = &D_801BFD78->unk20.mtx;
    D_801BFF24_Struct *result = D_801C0964;
    VECTOR *vec;

    result += D_801BFD98[1];
    RotMatrix(&D_801BFD94->unk8C, local);
    // The match needs these three calls wrapped in a do { } while (0).
    do {
        MulMatrix0(base, local, &result->mtx);
        SetRotMatrix(base);
        SetTransMatrix(base);
    } while (0);
    vec = (VECTOR *)result->mtx.t;
    RotTrans(&D_801BFD94->unk94, vec, &D_801BFD78->unkF0.vec.vx);
    // The match needs unk12 reached through vec, so the distance between the two is taken from the struct.
    *(s16 *)((u8 *)vec + (u32)&((D_801BFF24_Struct *)0)->parts.unk12 - (u32)((D_801BFF24_Struct *)0)->mtx.t) = 0;
    D_801BFD98 += 2;
}

void func_801AEDBC(void) {
    D_801BFF24_Struct *matrix = func_801A1324();
    D_801BFF24_Struct *base = D_801C0964;
    s16 *cell;

    // The match needs the index added in its own statement; indexing the array
    // directly makes gcc load the index before the address.
    base += D_801BFD98[1];
    SetRotMatrix(&base->mtx);
    SetTransMatrix(&base->mtx);
    RotTrans(&D_801BFD94->unk94, (VECTOR *)matrix->mtx.t, &D_801BFD78->unkF0.fields.unk0.word);
    MulMatrix0(&base->mtx, func_801A1440(&D_801BFD94->unk8C, D_801BFD7C->unk4A >> 12), &matrix->mtx);
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801BFD98 before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801BFD98 += 3;
}

void func_801AEE88(void) {
}

void func_801AEE90(void) {
}

void func_801AEE98(void) {
}

void func_801AEEA0(void) {
    s32 x = D_801BFD98[1];
    s32 y = D_801BFD98[2];
    s32 z = D_801BFD98[3];
    s32 baseX = D_801BFED4.vx;
    s32 baseY = D_801BFED4.vy;
    s32 baseZ;
    D_801BFD94_Struct *entry = D_801BFD94;

    // The match needs the first two D_801BFED4 fields read before the first store and vz after it.
    entry->unk50[0].word = (x - baseX) << 16;
    baseZ = D_801BFED4.vz;
    entry->unk50[1].word = (y - baseY) << 16;
    entry->unk50[2].word = (z - baseZ) << 16;
    func_801A3410();
    D_801BFD98 += 4;
}

#ifdef NON_MATCHING
void func_801AEF28(void) {
    D_801BFD94_Struct *entry = D_801BFD94;
    D_801BFD94_Struct *parent;
    // gte_ldtr copies whole registers, so the halfwords are widened here first.
    s32 x;
    s32 y;
    s32 z;

    D_801BFD94 = func_801A11DC(D_801BFD98[1]);
    parent = func_801A11DC(D_801BFD94->unk9C);
    SetRotMatrix(func_801A1440(&parent->unk8C, D_801BFD98[2]));
    x = parent->unk94.vx;
    y = parent->unk94.vy;
    z = parent->unk94.vz;
    gte_ldtr(x, y, z);
    RotTrans(&D_801BFD94->unk94, &D_801BFD78->unkF0.vec, &D_801BFD78->unkF0.vec.pad);
    entry->unk50[3].word = D_801BFD78->unkF0.vec.vx << 16;
    D_801BFD94 = entry;
    entry->unk50[4].word = D_801BFD78->unkF0.vec.vy << 16;
    entry->unk50[5].word = D_801BFD78->unkF0.vec.vz << 16;
    D_801B08C0[entry->unk18.bytes[0]]();
    D_801BFD98 += 3;
}
#else
INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AEF28);
#endif

void func_801AF044(void) {
    D_801BFD94_Struct *target;
    BattleEffectSlot *slot;
    struct EffectAttachment *attach;
    func_801AF044_parent parent;
    D_801BFF24_Struct *matrix;
    s16 *cell;
    s32 offset;
    s32 joint;
    s32 length;
    s32 scale;
    s32 value; // the match needs this local reused for the top bits of unk4A and the table index

    if (D_801BFD7C->unk4A & D_801BFD7C_STRUCT_UNK4A_FLAG_400) {
        slot = D_801BFD88->unk60[D_801BFD94->unk18.bytes[3]];
        attach = &slot->unk060;
        parent.mtx = &slot->mtx;
    } else {
        target = func_801A11DC(D_801BFD98[1]);
        parent.block = target->unkB8[1].unkBCPtr;
        if (parent.block == NULL) {
            goto skip; // Putting the code at skip here and returning breaks the match.
        }
        attach = (struct EffectAttachment *)&parent.block->unk10; // the block ends before unk00C, which isn't read here
        parent.mtx = NULL;
    }
    if (D_801BFD7C->unk4A & D_801BFD7C_STRUCT_UNK4A_FLAG_800) {
        offset = D_801BFD98[2];
        // The match needs this read through a pointer; indexing D_801BFD98 lets gcc move it after the update.
        cell = &D_801BFD98[3];
        length = *cell;
        D_801BFD98 += 4;
        joint = offset & 0xFF;
        offset = (u16)offset >> 8;
        scale = length << 4;
    } else {
        offset = 0;
        scale = 4096;
        joint = D_801BFD94->unk8C.vx;
        D_801BFD98 += 2;
    }
    if (parent.mtx == NULL) {
        parent.view = &((func_801AF044_view *)D_801BFD78)->unk60;
        // The match needs the same local for this source and the matrix written below, which is why it is cast.
        matrix = (D_801BFF24_Struct *)D_801C08E4;
        parent.view->unk0.words[0] = matrix->words[0];
        parent.view->unk0.words[1] = matrix->words[1];
        parent.view->unk0.words[2] = matrix->words[2];
        parent.view->unk0.words[3] = matrix->words[3];
        // The match needs the last word stored through a cast; storing to words[4] lets gcc load D_801BFD94 first.
        *(s32 *)&parent.view->unk0.mtx.m[2][2] = matrix->words[4];
        parent.view->unk0.mtx.t[0] = D_801BFD94->unk94.vx;
        parent.view->unk0.mtx.t[1] = D_801BFD94->unk94.vy;
        parent.view->unk0.mtx.t[2] = D_801BFD94->unk94.vz;
        parent.view->unk20.vx = target->unk8C.vx << 4;
        parent.view->unk20.vy = target->unk8C.vy << 4;
        parent.view->unk20.vz = target->unk8C.vz << 4;
        ScaleMatrix(parent.mtx, &parent.view->unk20);
    }
    func_800BC420(attach);
    parent.mtx = func_801A21F8(attach, joint, scale, parent.mtx);
    value = D_801BFD7C->unk4A >> 12;
    switch (value) {
    case 2:
        if (offset == 0) {
            matrix = func_801A1324();
        } else {
            // The match needs the pointer added first; GET_OFFSET swaps the operands.
            matrix = (D_801BFF24_Struct *)((u8 *)D_801BFD94 + offset);
        }
        func_801A15C0(&matrix->mtx, parent.mtx);
        matrix->mtx.t[0] = D_801BFD78->unkF0.vec.vx;
        matrix->mtx.t[1] = D_801BFD78->unkF0.vec.vy;
        matrix->mtx.t[2] = D_801BFD78->unkF0.vec.vz;
        break;
    case 1:
        matrix = func_801A1324();
        func_801A15C0(&matrix->mtx, parent.mtx);
        matrix->mtx.t[0] = D_801BFD78->unkF0.vec.vx;
        matrix->mtx.t[1] = D_801BFD78->unkF0.vec.vy;
        matrix->mtx.t[2] = D_801BFD78->unkF0.vec.vz;
        CompMatrix(&D_801BFF24[0].mtx, &matrix->mtx, &matrix->mtx);
        matrix->parts.unk12 = 0;
        break;
    default:
        D_801BFD94->unk50[3].word = D_801BFD78->unkF0.vec.vx << 16;
        D_801BFD94->unk50[4].word = D_801BFD78->unkF0.vec.vy << 16;
        D_801BFD94->unk50[5].word = D_801BFD78->unkF0.vec.vz << 16;
        value = D_801BFD94->unk18.bytes[0];
        D_801B08C0[value]();
        break;
    }
    return;

skip:
    if (D_801BFD7C->unk4A & D_801BFD7C_STRUCT_UNK4A_FLAG_800) {
        D_801BFD98 += 4;
    } else {
        D_801BFD98 += 2;
    }
}

void func_801AF3B4(void) {
}

void func_801AF3BC(void) {
}

void func_801AF3C4(void) {
    D_801BFD94->unkB8[1].ptr = NULL;
    D_801BFD94->unkCC &= 0x2FFFFFF;
    D_801BFD94->unkD8 = func_801A16FC(D_801BFD98[1]);
    func_801A1188(1);
    D_801BFD98 += 2;
}

void func_801AF440(void) {
    func_801AF3C4();
    D_801BFD94->unk1C = 2;
}

void func_801AF46C(void) {
    s16 *dest;

    func_801AF3C4();
    D_801BFD94->unk1C = 9;
    // The match needs a pointer to the field; a direct store is moved after the D_801BFD98 update.
    dest = &D_801BFD94->unkB8[2].half[1];
    *dest = *D_801BFD98++;
}

void func_801AF4B4(void) {
    D_801BFD94->unkCC = (D_801BFD94->unkCC & D_801BFD94_STRUCT_UNKCC_FLAG_2000000) | 0x808080;
    D_801BFD94->unkD8 = func_801A16FC(D_801BFD98[2]);
    D_801BFD94->unkB8[0].word = D_801BFD98[3] << 4;
    D_801BFD94->unkB8[1].ptr = NULL;
    func_801A1188(D_801BFD98[1]);
    D_801BFD98 += 4;
}

void func_801AF54C(void) {
    D_801BFD94->unkB8[1].ptr = NULL;
    D_801BFD94->unkCC &= 0x2FFFFFF;
    D_801BFD94->unkD8 = func_801A16FC(D_801BFD98[1]);
    func_801A1188(D_801BFD7C->unk4A >> 9);
    D_801BFD98 += 2;
}

void func_801AF5D4(void) {
    D_801BFD94->unkB8[1].ptr = D_801BFD98 + 1;
    D_801BFD98 += 4;
}

void func_801AF5F8(void) {
}

void func_801AF600(void) {
}

void func_801AF608(void) {
}

void func_801AF610(void) {
    D_801BFD94_Struct *temp;

    D_801BFD94->unkB8[0].word = D_801BFD98[1];
    func_801A1188(2);
    temp = D_801BFD94;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801BFD98 += 2;
}

void func_801AF678(void) {
    func_801AF610();
    D_801BFD94->unk1C = 3;
}

void func_801AF6A4(void) {
    D_801BFD94_Struct *temp;

    D_801BFD94->unkB8[0].word = D_801BFD98[1];
    func_801A114C(D_801BFD7C->unk42);
    temp = D_801BFD94;
    temp->unk1C = 11;
    temp->unkCC = 0x40000000;
    D_801BFD98 += 2;
}

void func_801AF71C(void) {
    s32 index = D_801BFD98[1];
    D_801BFD94_Struct *source;
    D_801BFD94_Struct *entry;
    s32 value;

    D_801BFD94->unkB8[0].word = index;
    source = func_801A11DC(index);
    func_801A114C(D_801BFD7C->unk42);
    entry = D_801BFD94;
    entry->unk1C = 4;
    entry->unkCC = (entry->unkCC & D_801BFD94_STRUCT_UNKCC_FLAG_2000000) | D_801BFD94_STRUCT_UNKCC_FLAG_20000000;
    value = source->unk8C.vy;
    D_801BFD94->unkB8[1].word = func_801A1674(value);
    D_801BFD94->unkB8[2].word = func_801A1674(value);
    D_801BFD94->unkB8[3].word = func_801A1674(value);
    D_801BFD98 += 2;
}

void func_801AF7E4(void) {
    s32 red;
    s32 green;
    s32 blue;

    D_801BFD94->unkB8[0].word = D_801BFD98[1];
    red = D_801BFD98[2];
    green = D_801BFD98[3] << 8;
    blue = D_801BFD98[4] << 16;
    D_801BFD94->unkB8[1].word = red | green | blue;
    red = D_801BFD98[5];
    green = D_801BFD98[6] << 8;
    blue = D_801BFD98[7] << 16;
    D_801BFD94->unkB8[2].word = red | green | blue;
    D_801BFD94->unkCC = (D_801BFD94->unkCC & D_801BFD94_STRUCT_UNKCC_FLAG_2000000) |
                        D_801BFD94_STRUCT_UNKCC_FLAG_8000000 | D_801BFD94_STRUCT_UNKCC_FLAG_10000000 |
                        D_801BFD94_STRUCT_UNKCC_FLAG_20000000;
    D_801BFD94->unk1C = 26;
    D_801BFD94->unk18.bytes[0] = 0;
    func_801A114C(D_801BFD7C->unk42);
    D_801BFD98 += 8;
}

void func_801AF8B0(void) {
}

void func_801AF8B8(void) {
    s32 value = D_801BFD98[1];

    if (value == -1) {
        value = 0;
    }
    D_801BFD94->unkE1 = value;
    D_801BFD98 += 2;
}

void func_801AF8F8(void) {
    SetFarColor(D_801BFD94->unk8C.vx, D_801BFD94->unk8C.vy, D_801BFD94->unk8C.vz);
    SetFogNear(D_801BFD94->unk94.vx, D_801BFD94->unk94.vy);
    D_801BFD98++;
}

void func_801AF960(void) {
    SetFarColor(D_801BFD94->unk8C.vx, D_801BFD94->unk8C.vy, D_801BFD94->unk8C.vz);
    SetFogFar(D_801BFD94->unk94.vx, D_801BFD94->unk94.vy);
    D_801BFD98++;
}

#ifdef NON_MATCHING
void func_801AF9C8(void) {
    D_801BFD98 += 2;
}
#else
INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AF9C8);
#endif

void func_801AF9E0(void) {
    s32 i;
    // The match needs value, word and dst to be reused for the unrelated steps below.
    s32 value;
    s32 *word;
    s32 *dst;
    s32 (*unkD8)[2];
    s32 (*unk120)[2];
    BattleEffectSlot *slot;

    word = &D_801BFD90->unk8.word;
    *word = 0x80000000;
    D_801BFD80->unk74.ptr = D_801BFD80->unk70;
    word = (s32 *)D_801BF814[1];
    value = word[7];
    D_801BFD94 = D_801BFD80->unk90 = (D_801BFD94_Struct *)((u8 *)word + value);
    dst = (s32 *)D_801BFE24;
    word = (s32 *)D_801BFDA4;
    value = -1;
    // Both byte lists are filled a word at a time. The match needs i to count bytes.
    for (i = 0; i < D_801BFE24_COUNT; i += sizeof(s32)) {
        *(s32 *)((u8 *)word + i) = *(s32 *)((u8 *)dst + i) = value;
    }
    D_801BFDA4[0] = 0;
    D_801BFD88->unk18 = 1;
    // unk40 and unk14 are cleared through word because a direct store doesn't match.
    word = &D_801BFD88->unk40.word;
    *word = 0;
    D_801BFD88->unk0 = -0x8000;
    D_801BFD88->unk2 = 0;
    D_801BFD88->unk1A = 0;
    D_801BFD90->unkC.word = 0x04000080;
    D_801BFD88->unk38 = 8;
    word = &D_801BFD88->unk14.word;
    *word = 0;
    D_801BFD88->unk3A = 0;
    D_801C0C60 = 0;
    D_801C0C61 = 0xFF;
    D_801BFD7C->unk45 = 0;
    D_801BFD80->unkA2 = 0;
    D_801BFD88->unk168[2] = 0;
    D_801BFD88->unk168[1] = 0;
    D_801BFD88->unk168[0] = 0;
    // Indexing word here makes the compiler clear the array backwards.
    word = (s32 *)D_801C0724;
    for (i = 0; i < D_801C0724_COUNT / 2; i++) {
        *word++ = 0;
    }
    // Indexing D_801BFD94 or walking it with a struct pointer doesn't match.
    word = D_801BFD94->unk0;
    for (i = 0; i < D_801BFD88->unk38; i++) {
        *word = 0;
        word += sizeof(D_801BFD94_Struct) / sizeof(s32);
    }
    func_801A0FB4(0);
    D_801BFD94->unk12 = 0;
    func_801AFE40();
    // The match needs word for unk84 here, so its entries are indexed by hand.
    word = D_801BFD88->unk84[0].words;
    unkD8 = D_801BFD88->unkD8;
    unk120 = D_801BFD88->unk120;
    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        slot = &D_800EF2D0[i];
        D_801BFD88->unk60[i] = slot;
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
    D_801BFD94->unk0[0] = (s32)D_801BFD80->unk94;
}

static void func_801AFC0C(void) {
    D_801BFD90->unk0 = 1;
    func_801AF9E0();
}

void func_801AFC38(void) {
    func_801AFC38_value value;
    D_801BFD94_Struct *entry;
    s32 *word;
    s32 i;

    if (D_801BFD80->unkD0 < D_801BFD80->unkD1) {
        value.ptr = D_801BFD98;
        entry = D_801BFD94;
        D_801BFD80->unkD0++;
        func_801AF9E0();
        D_801BFD98 = value.ptr;
        D_801BFD94 = entry;
        // The match needs the pointer stepped here; indexing it moves the load.
        value.word = *++value.ptr;
        // The offset is in bytes.
        D_801BFD98 = (s16 *)((u8 *)D_801BFD98 + value.word);
        D_801BFD7C->unk44 = 0;
        D_801BFD7C->unk3E = 0;
    } else {
        // The byte list is filled a word at a time. Indexing word here makes the compiler fill it backwards.
        word = (s32 *)D_801BFDA4;
        value.word = -1;
        for (i = 0; i < D_801BFDA4_COUNT / 4; i++) {
            *word++ = value.word;
        }
        // unk8 is cleared through word because a direct store doesn't match.
        word = &D_801BFD90->unk8.word;
        *word = 0;
        D_801BFD98 = NULL;
        D_801BFD94->unk0[0] = D_801BFD94->unk0[1] = D_801BFD94->unk0[2] = 0;
        D_801BFD7C->unk3E = -1;
        D_801BFD88->unk18 = 0;
        D_801BFD88->unk1A = 4;
    }
}

void func_801AFD48(void) {
    s32 count = D_801BFD88->unk1A;

    if (count > 0) {
        D_801BFD88->unk1A = count - 1;
        return;
    }
    func_801AFE20();
    if (D_801BFD80->unk70 != NULL) {
        D_801BFD80->unk74.ptr = NULL;
        D_801BFD80->unk70 = NULL;
    }
}

void func_801AFDAC(void) {
    if (D_801BFD80->unkD0 >= D_801BFD80->unkD1) {
        // The offset is in bytes.
        D_801BFD98 = (s16 *)((u8 *)D_801BFD98 + D_801BFD98[1]);
    } else {
        D_801BFD80->unkD0++;
        func_801AFE40();
        D_801BFD98 += 2;
    }
}

static void func_801AFE20(void) {
    s32 *unk8 = &D_801BFD90->unk8.word; // a D_801BFD90_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801BFD90->unk0 = 0;
    D_801BFD88->unk1A = 0;
}

static void func_801AFE40(void) {
    EffectAnimSet *animSet;
    EffectAnim *anim;
    func_801AFE40_result result;
    BattleEffectSlot *entry;
    SubEntry *part;
    s16 *dest;
    s32 i;
    s32 count;
    s32 seen;
    s32 value; // The match needs this reused for the byte offset and the bit.

    value = D_801BFD80->unkD0;
    animSet = D_801BFD80->unkC0;
    value *= sizeof(EffectAnim);
    anim = animSet->anims;
    anim = GET_OFFSET(EffectAnim, anim, value);
    D_801BFD80->unkCC = anim;
    result.anim = anim;
    D_801BFD88->unk44 = animSet->slot;
    D_801BFD88->unk48[0] = animSet->anims->parts->half[0].unk0;
    for (i = 0, entry = D_800EF2D0, dest = D_801BFD88->unk4E; i < D_800EF2D0_COUNT; entry++, dest++, i++) {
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
            D_801BFD88->unk48[count] = result.word;
            seen |= value;
            D_801BFD88->unkCC[result.word] = count;
            count++;
        }
    }
    D_801BFD94->unk18.bytes[3] = D_801BFD88->unk48[0];
    D_801BFD88->unk40.parts.unk1 = count;
}

// The match needs the gotos here. With loops, gcc loads the globals' addresses before the loop, and with the code
// after run_script nested in its if, that code isn't placed at the end.
static void func_801AFF4C(void) {
    s32 value; // The match needs this reused for the list entry, the wait and the script halfword.
    s32 script;

    D_801BFD7C->unk3E = 0;
    D_801BFD7C->unk4C = D_801BFD7C->unk38;
    D_801BFD7C->unk44 = 0;
next_entry:
    value = D_801BFDA4[D_801BFD7C->unk44];
    if (value == D_801BFDA4_VALUE_FF) {
        return;
    }
    if (D_801BFD7C->unk45 == 0 || value & D_801BFDA4_FLAG_80) {
        D_801BFD7C->unk42 = value & ~D_801BFDA4_FLAG_80;
        // The match needs the byte offset added first; indexing swaps the operands.
        D_801BFD94 = GET_OFFSET(D_801BFD94_Struct, D_801BFD80->unk90,
                                D_801BFD7C->unk42 * sizeof(D_801BFD94_Struct));
        D_801BFD7C->unk43 = 0;
        do {
            // unk0 holds addresses as s32.
            script = D_801BFD94->unk0[D_801BFD7C->unk43];
            D_801BFD98 = (s16 *)script;
            if (PSX_IS_PTR(script)) {
                goto run_script;
            }
        script_done:
            D_801BFD7C->unk43++;
        } while (D_801BFD7C->unk43 < D_801BFD94_STRUCT_UNK0_COUNT);
    }
    D_801BFD7C->unk44++;
    goto next_entry;

run_script:
    value = D_801BFD94->unkC[D_801BFD7C->unk43];
    if (value > 0) {
        value -= D_801BFD94->unkC8;
        D_801BFD94->unkC[D_801BFD7C->unk43] = value;
    } else {
    loop:
        value = *D_801BFD98;
        D_801BFD7C->unk4A = value;
        // The match needs the mask in its own statement.
        value &= D_801BFD7C_STRUCT_UNK4A_MASK_1FF;
        D_801B0C50[value]();
        if (D_801BFD7C->unk3E == 0) {
            goto loop;
        }
        value = D_801BFD7C->unk3E - D_801BFD94->unkC8;
        D_801BFD94->unkC[D_801BFD7C->unk43] += value;
        D_801BFD7C->unk3E = 0;
        D_801BFD94->unk0[D_801BFD7C->unk43] = (s32)D_801BFD98;
    }
    goto script_done;
}

void func_801B0144(void) {
    D_801BFD7C->unk3E = (D_801BFD7C->unk4A >> 9) << 7;
    D_801BFD98++;
}

static void func_801B0170(void) {
    s32 i;
    s32 value; // The match needs this reused for unk42 and unk12.
    u16 *entry;

    if (D_801BFD7C->unk43 == 0) {
        D_801BFD94->unk0[0] = 0;
        D_801BFD94->unk0[1] = 0;
        D_801BFD94->unk0[2] = 0;
        // The first two halfwords of unkC are cleared as one packed word.
        *(s32 *)D_801BFD94->unkC = 0;
        value = D_801BFD7C->unk42;
        func_801A1030(value);
        func_801A10EC(value);
        D_801BFD98 = NULL;
        D_801BFD88->unk18--;
        D_801BFD7C->unk3E = D_801BFD94->unkC8;
        D_801BFD7C->unk44--;
        value = D_801BFD94->unk12;
        // The match needs the entries read as unsigned through a pointer walk; indexing the array doesn't match.
        entry = (u16 *)D_801C0724;
        for (i = 0; i < D_801C0724_COUNT; i++, entry++) {
            if (value == *entry) {
                *entry = 0;
                return;
            }
        }
    } else {
        D_801BFD98 = NULL;
        D_801BFD7C->unk3E = -0x8000;
    }
}

void func_801B026C(void) {
    if (func_801A11DC(D_801BFD98[1]) == D_801BFD80->unk90) {
        func_801B0170();
    } else {
        D_801BFD7C->unk3E = 0x80;
    }
}

void func_801B02D0(void) {
}

void func_801B02D8(void) {
    if (D_801BFD80->unk0 & D_801BFD80_STRUCT_UNK0_FLAG_8000) {
        D_801BFD98 += 2;
    } else {
        // The offset is in bytes.
        D_801BFD98 = (s16 *)((u8 *)D_801BFD98 + D_801BFD98[1]);
    }
}

void func_801B0330(void) {
    if (D_801BFD80->unk0 & D_801BFD80_STRUCT_UNK0_FLAG_8000) {
        // The offset is in bytes.
        D_801BFD98 = (s16 *)((u8 *)D_801BFD98 + D_801BFD98[1]);
    } else {
        D_801BFD98 += 2;
    }
}

void func_801B0388(void) {
    D_801BFD98 += 2;
}

void func_801B03A0(void) {
    if (D_801BFD80->unk0 & D_801BFD80_STRUCT_UNK0_FLAG_2000) {
        D_801BFD98 += 2;
    } else {
        // The offset is in bytes.
        D_801BFD98 = (s16 *)((u8 *)D_801BFD98 + D_801BFD98[1]);
    }
}

void func_801B03F8(void) {
    s32 value = func_801A16CC(D_801BFD98[1]) * D_801BFD94->unkC8;

    D_801BFD98 += 2;
    if (value != 0) {
        D_801BFD7C->unk3E = value;
    }
}

void func_801B046C(void) {
    s32 value = D_801BFD98[1];

    value *= D_801BFD88->unkCC[D_801BFD94->unk18.bytes[3]];
    D_801BFD98 += 2;
    D_801BFD7C->unk3E = value << 7;
}

void func_801B04BC(void) {
    D_801BFD78->unkF0.fields.unk0.word = D_801BFD94->unkB8[3].word;
    func_801A1638();
    D_801BFD98++;
}

// The match needs the gotos here. With loops, gcc loads the globals' addresses before the loop, and with the code
// after run_script nested in its if, that code isn't placed at the end.
static void func_801B0500(void) {
    s32 value; // The match needs this reused for the list entry, the wait and the script halfword.
    s32 script;

    D_801BFD7C->unk3E = 0;
    D_801BFD7C->unk44 = 0;
next_entry:
    value = D_801BFDA4[D_801BFD7C->unk44];
    if (value == D_801BFDA4_VALUE_FF) {
        return;
    }
    if (D_801BFD7C->unk45 == 0 || value & D_801BFDA4_FLAG_80) {
        D_801BFD7C->unk42 = value & ~D_801BFDA4_FLAG_80;
        // The match needs the byte offset added first; indexing swaps the operands.
        D_801BFD94 = GET_OFFSET(D_801BFD94_Struct, D_801BFD80->unk90,
                                D_801BFD7C->unk42 * sizeof(D_801BFD94_Struct));
        D_801BFD7C->unk43 = 0;
        do {
            // unk0 holds addresses as s32.
            script = D_801BFD94->unk0[D_801BFD7C->unk43];
            D_801BFD98 = (s16 *)PSX_KUSEG_ADDR(script);
            if (PSX_IS_KUSEG(script)) {
                goto run_script;
            }
        script_done:
            D_801BFD7C->unk43++;
        } while (D_801BFD7C->unk43 < D_801BFD94_STRUCT_UNK0_COUNT);
    }
    D_801BFD7C->unk44++;
    goto next_entry;

run_script:
    value = D_801BFD94->unkC[D_801BFD7C->unk43];
    if (value > 0) {
        value -= D_801BFD94->unkC8;
        D_801BFD94->unkC[D_801BFD7C->unk43] = value;
    } else {
    loop:
        value = *D_801BFD98;
        D_801BFD7C->unk4A = value;
        // The match needs the mask in its own statement.
        value &= D_801BFD7C_STRUCT_UNK4A_MASK_1FF;
        D_801B0C50[value]();
        if (D_801BFD7C->unk3E == 0) {
            goto loop;
        }
        value = D_801BFD7C->unk3E - D_801BFD94->unkC8;
        D_801BFD94->unkC[D_801BFD7C->unk43] += value;
        D_801BFD7C->unk3E = 0;
        D_801BFD94->unk0[D_801BFD7C->unk43] = PSX_KUSEG_AS((s32)D_801BFD98, D_801BFD94->unk0[D_801BFD7C->unk43]);
    }
    goto script_done;
}

static void func_801B06F0(void) {
    D_801BFD80->unkA0 = 563;
}
