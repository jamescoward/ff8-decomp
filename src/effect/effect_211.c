/**
 * @file effect_211.c
 * @brief Adel Death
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
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "effect/effect_211.h"
#include "cd.h"
#include "snd_init.h"
#include "effect.h"
#include "btl_transition.h"
#include "battle/bc_object17.h"
#include "battle/bc_object2.h"
#include "effect/gte_func_801934CC.h"
#include "peripherals/vibration.h"
#include "effect/gte_func_801A459C.h"

#define FUNC_801A4FFC_MASK_FFF 0xFFF

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
} func_801A4658_work;

#define FUNC_801A4658_UNK_100 0x100

// EffectSkeleton's count is a byte, and func_801A4658 also reads it with the byte after it as one halfword.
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
} func_801A4658_skeleton;

#define D_801E849C_VALUE_7654 0x7654
#define D_801E84A8_FLAG_80 0x80
#define D_801E84A8_VALUE_FF 0xFF
#define D_801E8528_VALUE_FF 0xFF
#define D_801E8528_FLAG_80 0x80
#define FUNC_801A2E5C_FLAG_8000 0x8000
#define FUNC_801A299C_FLAG_8000 0x8000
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
#define FUNC_801A3E64_COUNT 6
#define FUNC_801A5874_MASK_FFF 0xFFF
#define FUNC_801A6BCC_MASK_FFF 0xFFF
#define FUNC_801A7DD8_CODE 0x6A000000
#define FUNC_801A82F8_CODE_FT3 0x24000000
#define FUNC_801A82F8_CODE_FT4 0x2C000000
#define FUNC_801A8620_TPAGE_FLAG_20 0x20
#define FUNC_801A8620_CODE_FT3 0x26000000
#define FUNC_801A8620_CODE_FT4 0x2E000000
#define FUNC_801A5D44_COUNT 0xFFF
#define FUNC_801AAC7C_SIZE 20
#define FUNC_801ABF74_COUNT 4
#define FUNC_801AC038_COUNT 4
#define FUNC_801AC5D4_COUNT 3
#define FUNC_801AC724_SIZE 16
#define FUNC_801AD2F8_VALUE_8 8
#define FUNC_801AD420_COUNT 3
#define FUNC_801AD888_FLAG_8000 0x8000
#define FUNC_801AD888_MASK_7FFF 0x7FFF
#define FUNC_801AD92C_FLAG_20 0x20
#define FUNC_801AD92C_FLAG_80 0x80
#define FUNC_801AD92C_MASK_1F 0x1F
#define FUNC_801AD92C_MASK_7F 0x7F
#define FUNC_801AD92C_MASK_7FFF 0x7FFF
#define FUNC_801AD92C_VALUE_363 363
#define FUNC_801AD92C_VALUE_FF 0xFF
#define FUNC_801AE3D0_MASK_3FFF 0x3FFF
#define FUNC_801AE7A4_COUNT 6
#define FUNC_801AE7A4_MASK_F 0xF
#define FUNC_801AE7A4_OFFSET 10
#define FUNC_801AF4F0_VALUE_61 0x61
#define FUNC_801AF5EC_OUTER_COUNT 2
#define FUNC_801AF5EC_INNER_COUNT 3
#define FUNC_801B015C_COUNT 4
#define FUNC_801B0734_VALUE_3 3
#define FUNC_801B14AC_COUNT 128

typedef struct {
    /** 0x000 */ D_801E847C_Struct unk0;
    /** 0x100 */ D_801E8480_Struct unk100;
    /** 0x150 */ u8 pad150[0x30];
} func_801A0184_scratch;

/**
 * func_801A1440, func_801A3844, func_801AAB08, func_801AAD3C and func_801AAEAC lay the end of
 * D_801E847C_Struct out differently: their matrix at 0xE0 overlaps both unkD0 and unkF0, and at 0xC0 the matrix
 * of the first and the scale vector of the last two overlap unkD0, so no field of the shared struct can hold them.
 */
typedef struct {
    /** 0x00 */ u8 pad0[0xC0];
    /** 0xC0 */ D_801E847C_Struct_Unk20 unkC0[2];
} func_801AAEAC_view;

/**
 * func_801A22E8 keeps four vectors in a row from 0xD0. The first two cover the memory where D_801E847C_Struct has the
 * matrix unkD0, and the last two that of unkF0.
 */
typedef struct {
    /** 0x00 */ u8 pad0[0xD0];
    /** 0xD0 */ VECTOR unkD0[4];
} func_801A22E8_view;

/**
 * func_801A247C keeps three vectors in a row from 0xD0, the last one in unkF0. The first two cover the memory
 * where D_801E847C_Struct has the matrix unkD0.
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
        /** 0xE0 */ D_801E8628_Struct unkE0;
    } matrix;
} func_801A3778_view;

typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ s32 *unk4;
} func_801A4F34_arg0;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ u8 pad6[0x2];
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u8 unkC;
    /** 0x0D */ u8 padD;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ u16 unk1E;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ u16 unk22;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 unk26;
    /** 0x28 */ s16 unk28;
    /** 0x2A */ u16 unk2A;
    /** 0x2C */ s16 unk2C;
    /** 0x2E */ u16 unk2E;
    /** 0x30 */ u16 unk30;
    /** 0x32 */ u8 unk32;
    /** 0x33 */ u8 pad33;
    /** 0x34 */ u16 unk34;
    /** 0x36 */ s16 unk36;
    /** 0x38 */ u16 unk38;
    /** 0x3A */ s16 unk3A;
    /** 0x3C */ u16 unk3C;
    /** 0x3E */ s16 unk3E;
    /** 0x40 */ u16 unk40;
    /** 0x42 */ s16 unk42;
    /** 0x44 */ u16 unk44;
    /** 0x46 */ s16 unk46;
    /** 0x48 */ u16 unk48;
    /** 0x4A */ s16 unk4A;
} func_801A7348_entry;

// The match needs one local for the vertices read, the index and the average; with several, the registers differ.
typedef union {
    SVECTOR *vertex;
    s32 word;
} func_801A6F40_value;

typedef union {
    s16 *stream;
    SVECTOR *vertex;
} func_801A7714_value;
// The match needs func_801A6240 and func_801A7714 to read D_801E847C as a struct member in their inner loops; gcc moves a plain read above
// the stores before it.
typedef struct {
    /** 0x00 */ D_801E847C_Struct *unk0;
} func_801A7714_view;

// func_801A6C8C and func_801A6F40 keep up to four vectors in a row from 0xC0, where D_801E847C_Struct has unkC0,
// padding and the start of the matrix unkD0.
typedef struct {
    /** 0x00 */ u8 pad0[0xC0];
    /** 0xC0 */ SVECTOR unkC0[4];
} func_801A6C8C_scratch;

// The match needs one local for the test, the index and the address of the byte cleared; with several, the registers
// differ.
typedef union {
    u16 *record;
    s32 index;
    s8 *flag;
} func_801A7AEC_value;

// The match needs one local for both the script pointer and the copy's destination, and one for both the entry
// and the copy's source; with separate ones, the registers differ.
typedef union {
    s16 *ptr;
    u16 *halfPtr;
    D_801E8484_Struct_Unk9C *entry;
} func_801A42CC_ptr;

// func_801A3E64 copies six words in a row from 0xB0, where D_801E8498_Struct has both unkB0 and unkB8.
typedef struct {
    /** 0x00 */ u8 pad0[0xB0];
    /** 0xB0 */ s32 unkB0[FUNC_801A3E64_COUNT];
} func_801A3E64_entry;

// func_801A3E64 keeps six words in a row from 0x30, where D_801E847C_Struct has the end of unk20, unk40 and unk44.
typedef struct {
    /** 0x00 */ u8 pad0[0x30];
    /** 0x30 */ s32 unk30[FUNC_801A3E64_COUNT];
} func_801A3E64_scratch;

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
} func_801A5874_triangle;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
} func_801A5874_quad;

// The match needs one local for both the compared value and the address of D_801E8628; with two, the last
// address is loaded into another register.
typedef union {
    s32 word;
    D_801E8628_Struct *matrix;
} func_801A1324_value;

// The match needs one local for both the list searched and the entry returned; with two, the list's address is
// loaded into another register.
typedef union {
    u8 *list;
    D_801E8628_Struct *matrix;
} func_801A13B4_value;

// The match needs one local for both the word copied to and the matrix built there afterwards.
typedef union {
    s32 *words;
    MATRIX *mtx;
} func_801A1440_matrix;

// The match needs one local for the words cleared at the start and the file read after them.
typedef union {
    s32 *words;
    D_801E7F18_Struct *file;
} func_801A0234_word;

// The match needs one local for both the file read and the matrix copied to; with two, the registers differ.
typedef union {
    D_801E7F18_Struct *file;
    D_801E8FE8_Struct *matrix;
} func_801A0234_data;

// The match needs one local for both the index passed in and the pointer returned.
typedef union {
    s32 word;
    u8 *ptr;
} func_801A0B44_result;

typedef union {
    D_801E8498_Struct *ptr;
    s32 word;
} func_801B1F4C_saved;

// The match needs one local for both the list index and the saved D_801E8498; with two, gcc merges the saved
// pointer with the local it is copied from.
typedef union {
    D_801E8498_Struct *ptr;
    s32 word;
} func_801B0338_saved;

// The match needs one local for both the copy's destination and the old value of the counter; with two, the
// copy's pointers swap registers.
typedef union {
    s32 *words;
    s32 word;
} func_801B0338_dst;

// The match needs one local for both the picked entry and the first byte of each of its parts.
typedef union {
    EffectAnim *anim;
    s32 word;
} func_801B33C8_result;

// The match needs one local for the saved D_801E849C, the script's byte offset and the fill value; with separate
// ones, the registers differ.
typedef union {
    s16 *ptr;
    s32 word;
} func_801B31C0_value;

// The match needs one local for both the table entry and the script pointer.
typedef union {
    D_801B423C_Struct *entry;
    s16 *ptr;
} func_801AE7A4_src;

// The match needs one local for the unk50 entry, the script pointer and the compared value; with separate ones,
// the registers differ.
typedef union {
    D_801E8498_Struct_Unk50 *entry;
    s16 *ptr;
    s32 word;
} func_801ADF00_limit;

typedef struct {
    /** 0x00 */ D_801E8628_Struct unk0;
    /** 0x20 */ VECTOR unk20;
} func_801B25CC_view_Unk60;

// func_801B25CC builds a matrix at 0x60 and a scale vector at 0x80, where D_801E847C_Struct has unk64 and unk6C.
typedef struct {
    /** 0x00 */ u8 pad0[0x60];
    /** 0x60 */ func_801B25CC_view_Unk60 unk60;
} func_801B25CC_view;

// The match needs one local for the block read from unkB8, the matrix built in D_801E847C and the matrix passed on.
typedef union {
    D_801E8498_Struct_UnkBC_Struct *block;
    func_801B25CC_view_Unk60 *view;
    MATRIX *mtx;
} func_801B25CC_parent;

// The match needs one local for the file, the counter and the vectors written; separate ones change the registers.
typedef union {
    D_801E7F18_Struct *file;
    s32 word;
    SVECTOR *vector;
} func_801AD5DC_value;

// The match needs one local for both the entry and the script pointer.
typedef union {
    D_801E8498_Struct *entry;
    s16 *args;
} func_801AD5DC_source;

// The match needs one local for the address of the colour and then of the vector.
typedef union {
    s32 *word;
    SVECTOR *sv;
} func_801A7DD8_source;

#define FUNC_801A9498_UNK90_FLAG_10 0x10
#define FUNC_801A9498_CLIP_MASK 0x46
#define D_801B3F14_COUNT 60
#define D_801B4004_COUNT 20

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
} func_801A9498_mesh; /* 0x24 */

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ union {
        s32 word;
        struct {
            /** 0x0 */ u16 unk0;
            /** 0x2 */ u16 unk2;
        } half;
    } unk4;
} func_801A9498_vertex;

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
    /** 0x68 */ func_801A9498_mesh *unk68;
    /** 0x6C */ void *unk6C;
    /** 0x70 */ s32 unk70;
    /** 0x74 */ SVECTOR *unk74;
    /** 0x78 */ SVECTOR *unk78;
    /** 0x7C */ func_801A9498_vertex *unk7C;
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
} func_801A9498_view;

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
} func_801A9498_part; /* 0x4 */

typedef struct {
    /** 0x00 */ u32 unk0[3];
    /** 0x0C */ u16 unkC[3];
    /** 0x12 */ u8 pad12[2];
} func_801A9D8C_record; /* 0x14 */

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
} func_801A9D8C_prim; /* 0x24 */

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4[4];
    /** 0x0C */ u16 unkC[4];
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
} func_801AA6C0_record; /* 0x18 */

typedef struct {
    /** 0x00 */ u32 unk0[4];
    /** 0x10 */ u16 unk10[4];
    /** 0x18 */ u16 unk18[4];
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
} func_801AA8A4_record; /* 0x24 */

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
} func_801AB140_record; /* 0x14 */

typedef struct {
    /** 0x00 */ u8 pad0[0xE0];
    /** 0xE0 */ union {
        SVECTOR corners[4];
        s32 depths[2];
    } unkE0;
} func_801AB140_view;

extern void (*D_801B3F14[D_801B3F14_COUNT])(void);
extern u8 D_801B4004[D_801B4004_COUNT];

typedef struct {
    /** 0x00 */ u32 unk0[3];
    /** 0x0C */ u16 unkC[3];
    /** 0x12 */ u16 unk12[3];
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
} func_801AA124_record; /* 0x1C */

typedef struct {
    /** 0x00 */ u32 unk0[4];
    /** 0x10 */ u16 unk10[4];
} func_801AA4E0_record; /* 0x18 */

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
} func_801AA4E0_prim; /* 0x2C */

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4[3];
    /** 0x0A */ u16 unkA[3];
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
} func_801A9F50_record; /* 0x14 */

#define FUNC_801A4A48_MASK_FFF 0xFFF

typedef struct {
    /** 0x0 */ u32 unk0;
    /** 0x4 */ u16 unk4[4];
} func_801AA348_record; /* 0x0C */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s32 unk1C;
} func_801AA348_prim; /* 0x20 */

// func_801A4A48 keeps its own values where D_801E847C_Struct has matrices and vectors.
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
} func_801A4A48_view;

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
D_801E8498_Struct *func_801A11DC(s32 arg0);
static D_801E8628_Struct *func_801A1324(void);
static D_801E8628_Struct *func_801A13B4(s32 arg0);
MATRIX *func_801A1440(SVECTOR *arg0, s32 arg1);
s32 func_801A1674(s32 arg0);
s32 func_801A16CC(s32 arg0);
static s32 *func_801A16FC(s32 arg0);
D_801E8498_Struct_UnkD0 *func_801A1768(s32 arg0);
MATRIX *func_801A21F8(struct EffectAttachment *arg0, s32 arg1, s32 arg2, MATRIX *arg3);
s32 func_801A247C(VECTOR *arg0, MATRIX *arg1);
static s32 func_801A26E8(SVECTOR *arg0, SVECTOR *arg1, MATRIX *arg2);
static void func_801A32C0(void);
static void func_801A336C(void);
static void func_801A360C(void);
void func_801A3844(SVECTOR *arg0, SVECTOR *arg1, s32 arg2, s32 arg3);
static void func_801A3B40(void);
void func_801AC880(void);
D_801E8498_Struct_UnkBC_Struct *func_801A5378(s32 arg0);
D_801E8498_Struct_UnkBC_Struct *func_801A5450(BattleEffectSlot *arg0);
s32 func_801A54E0(D_801E8498_Struct_UnkBC_Struct *arg0);
void func_801A55C4(D_801E8498_Struct_UnkBC_Struct *arg0);
void func_801A5610(D_801E8498_Struct_UnkBC_Struct *arg0);
void func_801A49C0(s16 *arg0, func_800BB368_out *arg1);
s32 func_801A4A48(func_800BB1B4_arg1 *arg0, u32 *arg1, s32 arg2, s32 arg3);
s32 func_801A61F8(s16 *arg0);
void func_801A4FFC(struct EffectAttachment *arg0, SVECTOR *arg1);
void func_801A5D44(s32 arg0, u32 *arg1);
void func_801A6240(void);
static s32 func_801A6BCC(u16 *arg0);
static s32 func_801A6C20(u16 *arg0);
void func_801A6C8C(D_801E8498_Struct_UnkC0_Struct_Unk20 *arg0, u16 *arg1, s8 *arg2);
void func_801A6F40(D_801E8498_Struct_UnkC0_Struct_Unk20 *arg0, u16 *arg1, s8 *arg2);
void func_801A7274(func_801A7348_entry *arg0, D_801E8498_Struct_UnkC0_Struct_Unk20 *arg1);
s32 func_801A7348(D_801E8498_Struct_UnkC0_Struct_Unk20 *arg0, u16 *arg1, s8 *arg2, s32 arg3);
void func_801A73FC(D_801E8498_Struct_UnkC0_Struct_Unk20 *arg0);
static void func_801A75BC(D_801E8498_Struct_UnkC0_Struct_Unk20 *arg0);
void func_801A7714(struct EffectAttachment *arg0, D_801E8498_Struct_UnkC0_Struct_Unk18 *arg1);
void func_801A7AEC(void);
void func_801A7DD8(void);
static void func_801A8104(void);
void func_801A82F8(void);
void func_801A8620(void);
SVECTOR *func_801A8A70(SVECTOR *arg0);
void func_801A9498(s16 *arg0);
void func_801AAB08(u32 arg0);
void func_801AB140(void);
static void func_801ADAF4(s32 arg0);
static s32 func_801B1900(void);
static s32 func_801B198C(s32 arg0);
void func_801AD3A4(s32 arg0, s32 arg1);
static void func_801B00E0(void);
void func_801B0338(void);
static void func_801B0688(void);
void func_801B0844(void);
void func_801B294C(void);
void func_801B2B98(void);
void func_801B2F68(void);
static void func_801B33C8(void);
static void func_801B33A8(void);
static void func_801B34D4(void);
static void func_801B36F8(void);
static void func_801B3194(void);
static void func_801B3A88(void);
static void func_801B3C78(void);

void NormalColorCol(SVECTOR *v0, CVECTOR *v1, CVECTOR *v2); // psxsdk/libgte.h has no prototype for it
void RotTransSV(SVECTOR *v0, SVECTOR *v1, s32 *flag); // psxsdk/libgte.h has no prototype for it
void func_800B8FE4(s32 arg0); // bc_object10.h declares battle's own func_801A0000, which clashes with this file's
void func_800B9048(s32 a0); // bc_object10.h clashes here in the same way
void func_800B7D20(s32 arg0); // bc_object10.h clashes here in the same way

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801E7F18_Struct *data; // the match needs one local for both addresses

    func_80026CF0();
    data = &D_801B477C;
    D_801E7F18[0] = data;
    data = &D_801BEA80;
    D_801E7F18[1] = data;
    func_801A008C(arg0);
    func_801B3C78();
    func_801B3194();
    func_800B2A00(&D_801E7F08, &D_801E7EF8, sizeof(D_801E7EF8), 1);
    func_800B2A84(&D_801E7F08, func_801A0BAC);
    return &D_801E7F08;
}

static void func_801A008C(EffectAnimSet *arg0) {
    func_801A0184();
    D_801E8484->unkC0 = arg0;
    D_801E8484->unkBC = 0;
    func_801A00DC();
    func_801A0234();
    func_801A0214();
}

static void func_801A00DC(void) {
    D_801E8484->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

static void func_801A0120(void) {
    if (D_801E8484->unk0 & D_801E8484_STRUCT_UNK0_FLAG_8000) {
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
    D_801E8480_Struct *entry;

    D_801E847C = scratch->unk100.unk0.unk0 = &scratch->unk0;
    entry = &scratch->unk100;
    D_801E8480 = entry->unk0.unk4 = entry;
    D_801E8484 = entry->unk0.unk8 = D_801B3E9C.unk8;
    D_801E8488 = entry->unk0.unkC = D_801B3E9C.unkC;
    D_801E848C = entry->unk0.unk10 = D_801B3E9C.unk10;
    D_801E8490 = entry->unk0.unk14 = D_801B3E9C.unk14;
    D_801E8494 = entry->unk0.unk18 = D_801B3E9C.unk18;
}

static void func_801A0214(void) {
    func_800B36B8(0x180);
}

static void func_801A0234(void) {
    func_801A0234_word word;
    func_801A0234_data data;
    D_801E8FE8_Struct *matrix;
    EffectAnim *anim;
    s16 *half;
    s32 i;

    func_801A0F3C();
    word.words = D_801E85A8.words;
    for (i = 0; i < D_801E85A8_WORDS_COUNT; i++) {
        *word.words++ = 0;
    }
    // The match needs unk30 cleared through locals; direct stores don't match.
    word.words = D_801E8484->unk30.words;
    *word.words = 0;
    half = &D_801E8484->unk30.sv.vz;
    *half = 0;
    D_801E8484->unk2 = 512;
    D_801E8484->unk84 = PSX_RAM(u8, 0x803F4000);
    D_801E8484->unk8C = 0x4000;
    D_801E8480->unk40.half = 0;
    D_801E848C->unk1C = 0x3814;
    data.file = D_801E7F18[0];
    // The match needs the pointer added first in these three; GET_OFFSET swaps the operands.
    D_801E8484->unk94 = (s16 *)((u8 *)data.file + data.file->unk4);
    D_801E8484->unkC4 = (s32 *)((u8 *)data.file + data.file->unk10);
    D_801E8484->unkC8 = (s32 *)((u8 *)data.file + data.file->unk18);
    word.file = &D_801B3D38;
    // The match needs the first offset read through words; as unk0 the registers change.
    D_801E8484->unk98 = GET_OFFSET(D_801E8484_Struct_Unk9C, word.file, word.words[0]);
    D_801E8484->unk9C = GET_OFFSET(D_801E8484_Struct_Unk9C, word.file, word.file->unk4);
    D_801E8484->unkA4 = GET_OFFSET(s8, word.file, word.file->unk8);
    D_801E8484->unkA8 = GET_OFFSET(u8, word.file, word.file->unkC);
    D_801E8484->unkAC = GET_OFFSET(u8, word.file, word.file->unk10);
    D_801E8484->unkB0 = GET_OFFSET(u8, word.file, word.file->unk18);
    D_801E85D8.vx = 256;
    D_801E85D8.vy = 768;
    D_801E85D8.vz = 0;
    D_801E85C8.vy = 512;
    D_801E85C8.vz = 0x4000;
    matrix = D_801E8FE8;
    D_801E847C->unkF0.fields.unk0.word = 0;
    D_801E847C->unkF0.fields.unk4 = 0;
    RotMatrix(&D_801E847C->unkF0.sv, &matrix->mtx);
    data.matrix = matrix + 1;
    matrix->mtx.t[0] = matrix->mtx.t[1] = matrix->mtx.t[2] = 0;
    for (i = 0; i < D_801E8FE8_COUNT - 1; i++) {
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
    D_801E8484->unk74.ptr = D_801E8484->unk70 = PSX_RAM(u8, 0x80400000);
    if (D_801E8484->unk0 & D_801E8484_STRUCT_UNK0_FLAG_400) {
        D_801E8490->unk10 = PSX_RAM(u8, 0x80300000);
        D_801E8490->unk14 = 0x4000;
        D_801E8484->unk78 = PSX_RAM(u8, 0x80380000);
        D_801E8484->unk80 = 0x20000;
        D_801E8484->unk84 = PSX_RAM(u8, 0x80310000);
        D_801E8484->unk8C = 0x4000;
    }
    D_801E8494->unk0 = D_801E8494->unk6 = 0;
    D_801E8494->unk8.half[0] = 0;
    // The first four bytes of each list are filled as one word.
    *(s32 *)D_801E8528 = -1;
    *(s32 *)D_801E84A8 = -1;
    anim = D_801E8484->unkC0->anims;
    D_801E8484->unkD0 = 0;
    D_801E8484->unkD1 = anim->unk011;
    D_801E9364 = 0;
    D_801E9365 = 0xFF;
}

static void func_801A0500(void) {
    if (D_801E8484->unk0 & D_801E8484_STRUCT_UNK0_FLAG_8000) {
        SetGeomOffset(160, 112);
        SetGeomScreen(D_801E8484->unk2);
        SetGraphDebug(0);
        SetDefDrawEnv(&D_801E9168[0], 0, 0, 320, 224);
        SetDefDrawEnv(&D_801E9168[1], 320, 0, 320, 224);
        SetDefDispEnv(&D_801E9228[0], 320, 0, 320, 224);
        SetDefDispEnv(&D_801E9228[1], 0, 0, 320, 224);
        D_801E9168[0].isbg = D_801E9168[1].isbg = 1;
        D_801E9228[0].screen.y = D_801E9228[1].screen.y = 8;
        D_801E9228[0].screen.h = D_801E9228[1].screen.h = 224;
    }
}

s32 func_801A0600(void) {
    return 0;
}

static void func_801A0608(void) {
    s32 flags; // the match needs one local for both the tested bit and the word read after it

    flags = D_801E8484->unk4C & D_801E8484_STRUCT_UNK4C_FLAG_10;
    if (flags) {
        flags = D_801E8484->unk40;
        if (flags & D_801E8484_STRUCT_UNK40_FLAG_8000) {
            D_801E85D8.vy += 32;
        }
        if (flags & D_801E8484_STRUCT_UNK40_FLAG_2000) {
            D_801E85D8.vy -= 32;
        }
        if (flags & D_801E8484_STRUCT_UNK40_FLAG_1000) {
            D_801E85D8.vx -= 32;
        }
        if (flags & D_801E8484_STRUCT_UNK40_FLAG_4000) {
            D_801E85D8.vx += 32;
        }
        if (flags & D_801E8484_STRUCT_UNK40_FLAG_4) {
            D_801E85D8.vz -= 32;
        }
        if (flags & D_801E8484_STRUCT_UNK40_FLAG_8) {
            D_801E85D8.vz += 32;
        }
        if (flags & D_801E8484_STRUCT_UNK40_FLAG_1) {
            D_801E85C8.vz -= 32;
        }
        if (flags & D_801E8484_STRUCT_UNK40_FLAG_2) {
            D_801E85C8.vz += 32;
        }
    }
    flags = D_801E8484->unk4C & D_801E8484_STRUCT_UNK4C_FLAG_40;
    if (flags) {
        flags = D_801E8484->unk40;
        if (flags & D_801E8484_STRUCT_UNK40_FLAG_8000) {
            D_801E85C8.vx -= 256;
        }
        if (flags & D_801E8484_STRUCT_UNK40_FLAG_2000) {
            D_801E85C8.vx += 256;
        }
        if (flags & D_801E8484_STRUCT_UNK40_FLAG_1000) {
            D_801E85C8.vy -= 256;
        }
        if (flags & D_801E8484_STRUCT_UNK40_FLAG_4000) {
            D_801E85C8.vy += 256;
        }
        if (flags & D_801E8484_STRUCT_UNK40_FLAG_1) {
            D_801E85C8.vz -= 256;
        }
        if (flags & D_801E8484_STRUCT_UNK40_FLAG_2) {
            D_801E85C8.vz += 256;
        }
        if (flags & D_801E8484_STRUCT_UNK40_FLAG_4) {
            D_801E85C8.vz -= 16;
        }
        if (flags & D_801E8484_STRUCT_UNK40_FLAG_8) {
            D_801E85C8.vz += 16;
        }
    }
}

s32 func_801A0850(void) {
    return D_801E8484->unk61 & D_801E8484_STRUCT_UNK61_FLAG_1;
}

void func_801A0868(void) {
    // unkC4 starts with a table of byte offsets from its own start, so it is read as both types.
    u8 *sequence = (u8 *)D_801E8484->unkC4;
    s32 *entry = &D_801E8484->unkC4[D_801E8480->unk4A >> 9];

    // The match needs the offset added in its own statement, not inside the call.
    sequence += *entry;
    func_800C4764(sequence, D_801E849C[1], 0x80);
    D_801E849C += 2;
}

void func_801A08D8(void) {
    if (D_801E9364 == 0) {
        u8 *bank = func_801A0B44((D_801E8480->unk4A >> 9) & 0xF);
        u8 *done = &D_801E8484->unkA3;

        if (D_801E8480->unk4A & D_801E8480_STRUCT_UNK4A_FLAG_8000) {
            D_800F1B7C = 0;
        }
        func_800C49A8(bank, done);
        D_801E849C++;
    } else {
        D_801E8480->unk3E = D_801E8498->unkC8;
    }
}

void func_801A098C(void) {
    if (D_801E8484->unkA3 == 0) {
        D_801E8480->unk3E = D_801E8498->unkC8;
    } else {
        D_801E849C++;
    }
}

void func_801A09DC(void) {
    func_800C4A00(0x80, 1, D_801E8480->unk4A >> 9);
    D_801E849C++;
}

void func_801A0A20(void) {
    s32 value = D_801E8480->unk4A;

    // The match needs the local assigned twice; otherwise gcc makes the shift unsigned.
    value >>= 9;
    sndCmd21(0, value & 0xF);
    D_801E849C++;
}

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

void func_801A0A74(void) {
    s32 value = D_801E849C[1];

    if (D_801E8480->unk4A & D_801E8480_STRUCT_UNK4A_FLAG_8000) {
        sndCmdC1(0, value, 0);
    } else {
        func_8009B0F8(value);
    }
    D_801E849C += 2;
}

void func_801A0AD8(void) {
    if (D_801E8480->unk4A & D_801E8480_STRUCT_UNK4A_FLAG_8000) {
        sndDisableReverb(2);
        sndDisableReverb(3);
    } else {
        sndEnableReverb(2);
        sndEnableReverb(3);
    }
    D_801E849C++;
}

static u8 *func_801A0B44(s32 arg0) {
    func_801A0B44_result result;
    u8 *ptr; // The match needs one pointer for all three steps, which is why it is cast.
    s32 *table;
    s32 value; // The match needs this reused for the index and the table entry.

    result.word = arg0;
    ptr = &D_801E8484->unkB0[result.word];
    value = *ptr;
    if (value != D_801E8484_STRUCT_UNKB0_VALUE_FF) {
        ptr = (u8 *)D_801E7F18[value];
        table = (s32 *)(ptr + ((D_801E7F18_Struct *)ptr)->unk18);
        ptr = (u8 *)&table[result.word];
        value = *(s32 *)ptr;
        result.ptr = GET_OFFSET(u8, table, value);
    } else {
        result.ptr = D_801E8484->unkB8;
    }
    return result.ptr;
}

s32 func_801A0BAC(func_800B2A84_Node *arg0) {
    D_801E8480_Struct *entry;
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
    D_801E8480->unk40.bytes[1] = ++D_801E8484->unk30.sv.vy & 1;
    rand();
    if (D_801E8484->unk0 & D_801E8484_STRUCT_UNK0_FLAG_400) {
        src.gfx = D_800FA5E8;
        D_801E8490->unk2C = &src.gfx->unk0000[3];
        D_801E8490->unk24 = 0;
    }
    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        D_801E8484->unk30.bytes[5] = -1;
    } else {
        D_801E8484->unk30.bytes[5] = 0;
    }
    D_801E8480->unk40.bytes[0] = D_801E8480->unk40.bytes[1];
    entry = D_801E8480;
    src.gfx = D_800FA5E8;
    entry->unk38 = src.gfx->ot;
    src.matrix = &D_800F02C8;
    dst = &D_801E8628[0].mtx;
    /**
     * The matrix is copied a word at a time, which its fields don't allow. The match also needs t written through
     * a cast; storing to it directly lets gcc load D_801E8484 before the last stores.
     */
    *(u32 *)&dst->m[0][0] = word0 = *(u32 *)&src.matrix->m[0][0];
    *(u32 *)&dst->m[0][2] = word1 = *(u32 *)&src.matrix->m[0][2];
    *(u32 *)&dst->m[1][1] = word2 = *(u32 *)&src.matrix->m[1][1];
    *(u32 *)&dst->m[2][0] = word3 = *(u32 *)&src.matrix->m[2][0];
    // The match needs the cast for an unsigned load; it clears unk12 of D_801E8628_Struct.
    *(u32 *)&dst->m[2][2] = word4 = (u16)src.matrix->m[2][2];
    *(u32 *)&dst->t[0] = word5 = src.matrix->t[0];
    *(u32 *)&dst->t[1] = word6 = src.matrix->t[1];
    *(u32 *)&dst->t[2] = word7 = src.matrix->t[2];
    dst = &D_801E85E8.mtx;
    *(u32 *)&dst->m[0][0] = word0;
    *(u32 *)&dst->m[0][2] = word1;
    *(u32 *)&dst->m[1][1] = word2;
    *(u32 *)&dst->m[2][0] = word3;
    *(u32 *)&dst->m[2][2] = word4;
    *(u32 *)&dst->t[0] = word5;
    *(u32 *)&dst->t[1] = word6;
    *(u32 *)&dst->t[2] = word7;
    D_801E8484->unk7C = D_800FA5F0;
    D_801E8484->unkD8.ptr = D_801E8484->unkD4 + entry->unk40.bytes[1] * D_801E8484->unkDC;
    D_801E8484->unk88 = D_801E8484->unk84 + entry->unk40.bytes[0] * D_801E8484->unk8C;
    if (D_801E8484->unk0 & D_801E8484_STRUCT_UNK0_FLAG_8000) {
        ClearOTagR(entry->unk38, 4096);
        if (D_801E8484->unk0 & D_801E8484_STRUCT_UNK0_FLAG_8000) {
            func_801A0608();
        }
    }
    D_801E8484->unkD2 = 0;
    if (D_801E8484->unk30.bytes[5] == 0) {
        func_801B34D4();
        func_801A3B40();
        func_801B3A88();
    }
    D_801E8480->unk46 = D_801E8490->unk4 = 0;
    func_801AC880();
    SetGeomScreen(D_800FA500);
    D_800FA5F0 = D_801E8484->unk7C | D_800FA5F0_FLAG_80000000;
    func_801A0214();
    return !(D_801E8494->unk8.half[1] & D_801E8494_STRUCT_UNKA_FLAG_8000) * 2;
}

static void func_801A0E50(void) {
    func_801A0214();
}

static void func_801A0E70(void) {
    s32 *ptr = D_801B3E70;
    s32 i;

    // The match needs the pointer walks; indexing the array makes gcc load D_801E847C before the second loop.
    for (i = 0; i < D_801B3E70_COUNT; i++, ptr++) {
        if (*ptr == D_801E847C->unkF0.fields.unk0.word) {
            return;
        }
    }
    ptr = D_801B3E70;
    for (i = 0; i < D_801B3E70_COUNT; i++, ptr++) {
        if (*ptr == 0) {
            *ptr = D_801E847C->unkF0.fields.unk0.word;
            return;
        }
    }
}

void func_801A0EF4(void) {
    s32 *ptr = D_801B3E70;
    s32 i;

    // The match needs the pointer walk; indexing the array makes gcc load D_801E847C only once.
    for (i = 0; i < D_801B3E70_COUNT; i++, ptr++) {
        if (*ptr == D_801E847C->unkF0.fields.unk0.word) {
            *ptr = 0;
            break;
        }
    }
}

static void func_801A0F3C(void) {
    s32 *ptr = D_801B3E70;
    s32 i;

    for (i = 0; i < D_801B3E70_COUNT; i++) {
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
        D_801E847C->unk10++;
    }
}

void func_801A0FB4(s32 arg0) {
    D_801E8498_Struct *entry;
    s32 *word;
    s32 i;

    // The match needs the byte offset added first; indexing unk90 swaps the operands.
    entry = GET_OFFSET(D_801E8498_Struct, D_801E8484->unk90, arg0 * sizeof(D_801E8498_Struct));
    word = &entry->unk0[1];
    // The match needs the signed limit and the pointer walk; indexing word makes gcc clear it backwards.
    for (i = 0; i < (s32)(sizeof(D_801E8498_Struct) / sizeof(s32)) - 1; i++) {
        *word++ = 0;
    }
    entry->unk18.word = 0x03000000;
    entry->unkCC = 0x808080;
    entry->unk8C.pad |= D_801E8498_STRUCT_UNK92_FLAG_20;
    entry->unkC8 = D_801E8494->unkC.half[0];
    entry->unkCA = D_801E8494->unkC.half[1];
    entry->unk94.pad = D_801E848C->unk1C;
}

static void func_801A1030(s32 arg0) {
    s32 i;
    s32 j;
    s32 value; // The match needs this reused for the D_801E8E28 entry; with a separate local, the registers differ.
    s32 current; // The match needs this reused for unk12; with a separate local, the registers differ.
    u8 next;
    u8 *list;
    s16 *entry;

    i = 0;
    value = arg0 & 0x7F;
    list = D_801E84A8;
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
    if (next != D_801E84A8_VALUE_FF) {
        list[i] = next;
        i = j;
        goto shift;
    }
    list[i] = D_801E84A8_VALUE_FF;
    /**
     * The match needs i to count bytes; with an element index, gcc walks a pointer or shifts the index on each pass.
     * A separate local for the byte count changes the registers.
     * It also needs goto; in a for loop, gcc moves the code that clears the entry in front of the loop.
     */
    list = (u8 *)D_801E8E28;
    i = 0;
    current = D_801E8484->unk90[arg0 & 0x7F].unk12;
find:
    entry = (s16 *)&list[i];
    value = *entry;
    if (current == value) {
        *entry = 0;
        return;
    }
    i += sizeof(D_801E8E28[0]);
    if (i < (s32)sizeof(D_801E8E28)) {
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
    list = D_801E8528;

search:
    val = list[i];
    if (val == D_801E8528_VALUE_FF) {
        return;
    }
    if ((val & ~D_801E8528_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801E8528_VALUE_FF) {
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
    list = D_801E8528;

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

    D_801E8498->unk1C = arg0;
    newVal = D_801E8480->unk42;
    i = 0;
    list = D_801E8528;
    // A while (1) loop lets gcc load 0xFF once before the loop, which the original doesn't do.
loop:
    val = list[i];
    if (val == D_801E8528_VALUE_FF) {
        list[i] = newVal;
        return;
    }
    if ((val & ~D_801E8528_FLAG_80) == newVal) {
        return;
    }
    i++;
    goto loop;
}

D_801E8498_Struct *func_801A11DC(s32 arg0) {
    D_801E8498_Struct *entry;
    s8 *list;
    s32 i;
    s32 value;
    s32 index;
    s32 parent;

    value = arg0 & 0xFFFF;
    if (value >= FUNC_801A11DC_VALUE_FFF0) {
        value = ~value & FUNC_801A11DC_MASK_3;
        if (value == 0) {
            value = D_801E8498->unk14;
        } else if (value == 1) {
            value = D_801E8498->unk16;
        } else {
            // The match needs the list read as signed bytes, here and below.
            list = (s8 *)D_801E84A8;
            i = 0;
            parent = D_801E8498->unk16;
            // Both loops use goto because gcc loads -1 only once, before the loop, in a while (1) loop.
        search:
            index = list[i];
            if (index == -1) {
                goto missing;
            }
            // The match needs the byte offset added first; indexing unk90 swaps the operands.
            entry = GET_OFFSET(D_801E8498_Struct, D_801E8484->unk90, (index & 0x7F) * sizeof(D_801E8498_Struct));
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
        value += D_801E8498->unk18.bytes[3];
    }
    list = (s8 *)D_801E84A8;
    i = 0;
find:
    index = list[i];
    if (index == -1) {
        goto missing;
    }
    entry = GET_OFFSET(D_801E8498_Struct, D_801E8484->unk90, (index & 0x7F) * sizeof(D_801E8498_Struct));
    i++;
    if (entry->unk12 == value) {
        goto done;
    }
    goto find;
missing:
    entry = D_801E8484->unk90;
done:
    return entry;
}

static D_801E8628_Struct *func_801A1324(void) {
    s32 offset;
    func_801A1324_value value;
    u8 *list;

    /**
     * The match needs offset to count bytes, set before the other two locals; with an index, the code differs.
     * It also needs the pointer added first; GET_OFFSET swaps the operands.
     */
    offset = sizeof(D_801E8E28[0]);
    value.word = D_801E8498->unk12;
    list = (u8 *)D_801E8E28;
    for (; offset < (s32)sizeof(D_801E8E28); offset += sizeof(D_801E8E28[0])) {
        if (*(u16 *)&list[offset] == value.word) {
            goto found;
        }
    }
    offset = sizeof(D_801E8E28[0]);
    while (1) {
        if (*(u16 *)&list[offset] == 0) {
            break;
        }
        offset += sizeof(D_801E8E28[0]);
        if (offset >= (s32)sizeof(D_801E8E28)) {
            offset = sizeof(D_801E8E28) - sizeof(D_801E8E28[0]);
            break;
        }
    }
    *(u16 *)&list[offset] = D_801E8498->unk12;
found:
    offset *= sizeof(D_801E8628_Struct) / sizeof(D_801E8E28[0]);
    value.matrix = D_801E8628;
    return GET_OFFSET(D_801E8628_Struct, value.matrix, offset);
}

static D_801E8628_Struct *func_801A13B4(s32 arg0) {
    func_801A13B4_value value;
    s32 offset;
    s32 unk12;

    unk12 = func_801A11DC(arg0)->unk12;
    /**
     * The match needs offset to count bytes and to be set before the list; with an index, the code differs.
     * It also needs the pointer added first; GET_OFFSET swaps the operands.
     */
    for (offset = 0, value.list = (u8 *)D_801E8E28; offset < (s32)sizeof(D_801E8E28);
         offset += sizeof(D_801E8E28[0])) {
        if (*(u16 *)&value.list[offset] == unk12) {
            goto found;
        }
    }
    offset = 0;
found:
    offset *= sizeof(D_801E8628_Struct) / sizeof(D_801E8E28[0]);
    // The match needs the address in value first; passing D_801E8628 to GET_OFFSET changes the registers.
    value.matrix = D_801E8628;
    value.matrix = GET_OFFSET(D_801E8628_Struct, value.matrix, offset);
    if (value.matrix->parts.unk12 != 0) {
        SetGeomScreen(value.matrix->parts.unk12);
    } else {
        SetGeomScreen(D_800FA500);
    }
    return value.matrix;
}

MATRIX *func_801A1440(SVECTOR *arg0, s32 arg1) {
    func_801AAEAC_view *view;
    func_801A1440_matrix x;
    MATRIX *y;
    MATRIX *z;
    D_801E847C_Struct_Unk20 *last;
    s32 *src;
    s32 i;

    if (arg1 != 0) {
        src = D_801E8FE8[0].words;
        x.words = D_801E847C->unkA0.words;
        last = &((func_801AAEAC_view *)D_801E847C)->unkC0[1];
        // The match needs src and x walked, and both matrices of unkC0 reached from the second one.
        for (i = 0; i < FUNC_801A1440_COUNT; i++, x.words++) {
            last[0].wordArray[i] = last[-1].wordArray[i] = *x.words = *src++;
        }
        view = (func_801AAEAC_view *)D_801E847C;
        x.mtx = &D_801E847C->unkA0.mtx;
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
            RotMatrixYXZ(arg0, &((func_801AAEAC_view *)D_801E847C)->unkC0[1].mtx);
            break;
        default:
            // The callers pass 0, 1, the top four bits of D_801E8480->unk4A (0 to 15) or a halfword from the
            // script at D_801E849C, so nothing in the code rules this path out.
            return; // the match needs the bare return: the original sets no return value here
        }
    } else {
        RotMatrix(arg0, &((func_801AAEAC_view *)D_801E847C)->unkC0[1].mtx);
    }
    return &((func_801AAEAC_view *)D_801E847C)->unkC0[1].mtx;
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

    ret = D_801E8484->unk74.ptr;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801E8484->unk74.ptr = ret + arg0;
    return ret;
}

static void func_801A1638(void) {
    s32 value;

    value = D_801E8484->unk74.word - D_801E847C->unkF0.fields.unk0.word;
    if (value & 3) {
        value += 4;
        value &= ~3;
    }
    D_801E8484->unk74.word = value;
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
INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A1674);
#endif

#ifdef NON_MATCHING
s32 func_801A16CC(s32 arg0) {
    return (u32)(rand() * arg0) >> 15;
}
#else
INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A16CC);
#endif

static s32 *func_801A16FC(s32 arg0) {
    u8 *ptr; // The match needs one pointer for all three steps, which is why it is cast.
    s32 *table;

    ptr = &D_801E8484->unkAC[arg0];
    ptr = (u8 *)D_801E7F18[*ptr];
    table = (s32 *)(ptr + ((D_801E7F18_Struct *)ptr)->unkC);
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

D_801E8498_Struct_UnkD0 *func_801A1768(s32 arg0) {
    u8 *ptr; // The match needs one pointer for all three steps, which is why it is cast.
    s32 *table;

    ptr = &D_801E8484->unkAC[arg0];
    ptr = (u8 *)D_801E7F18[*ptr];
    table = (s32 *)(ptr + ((D_801E7F18_Struct *)ptr)->unkC);
    D_801E847C->unkF0.fields.unkC.wordPtr = table;
    ptr = (u8 *)&table[arg0 + 1];
    return GET_OFFSET(D_801E8498_Struct_UnkD0, table, *(s32 *)ptr);
}

#ifdef NON_MATCHING
void func_801A17B8(s32 arg0) {
    D_801E8498_Struct_UnkD0 *records;
    s32 *table;
    s32 offset;

    D_801E8498->unkCC = (D_801E8498->unkCC & FUNC_801A17B8_MASK_2FFFFFF) | FUNC_801A17B8_VALUE_2C000000;
    if (!(arg0 & FUNC_801A17B8_FLAG_8000)) {
        records = func_801A1768(arg0);
        offset = records->unk0;
        D_801E8498->unkCA &= ~D_801E8498_STRUCT_UNKCA_FLAG_8000;
    } else {
        records = func_801A1768((arg0 & FUNC_801A17B8_MASK_7F00) >> 8);
        offset = records[arg0 & FUNC_801A17B8_MASK_FF].unk0;
        D_801E8498->unkCA |= D_801E8498_STRUCT_UNKCA_FLAG_8000;
    }
    table = D_801E847C->unkF0.fields.unkC.wordPtr;
    D_801E8498->unkD0 = records;
    D_801E8498->unkD4 = records;
    D_801E8498->unkE4 = table;
    D_801E8498->unkDC = D_801E8498->unkCA;
    D_801E8498->unkD8 = GET_OFFSET(s32, table, offset);
    func_801A1188(5);
}
#else
INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A17B8);
#endif

RECT *func_801A18C4(void) {
    D_801E848C_Struct *p = D_801E848C;
    RECT *rect = D_801E90E8;

    rect += p->unk40.parts.unk3++ & 0xF;
    return rect;
}

static s32 func_801A18F0(RECT *arg0, u16 *arg1) {
    if (D_801E8484->unkD2 < FUNC_801A18F0_COUNT) {
        D_801E8484->unkD2++;
        func_800BB024(arg0, arg1);
        return 0;
    }
    return 1;
}

static void func_801A1938(u16 *arg0, s32 arg1, s32 arg2) {
    D_801E848C_Struct *p = D_801E848C;
    RECT *rect = D_801E90E8;
    s32 value;
    s32 x;
    s32 y;
    s32 part; // The match needs one variable for both parts of arg1.

    rect += p->unk40.parts.unk3++ & 0xF;
    value = D_801E848C->unk1C; // The match needs D_801E848C loaded again here instead of using p.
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
    D_801E8484_Struct_Unk9C *entry;
    s32 *ptr; // The match needs the same variable for the D_801E7F18 entry and the table entry.
    s32 *table;
    s32 value; // The match needs this reused for the table entry and the first part of unk4.
    s32 part; // The match needs this reused for the index and the second part of unk4.
    s16 y;

    part = D_801E8484->unkA4[arg0] & 0x7F;
    D_801E847C->unkF0.fields.unk8 = D_801E8484->unkA4[arg0] & D_801E8484_STRUCT_UNKA4_FLAG_80;
    ptr = (s32 *)D_801E7F18[part];
    // The match needs the pointer added first; GET_OFFSET swaps the operands.
    table = (s32 *)((u8 *)ptr + ((D_801E7F18_Struct *)ptr)->unk14);
    ptr = &table[arg0];
    value = *ptr;
    D_801E847C->unkF0.fields.unkC.halfPtr = GET_OFFSET(u16, table, (value & 0xFFFFFF));
    // The match needs the byte offset added first; indexing unk98 swaps the operands.
    entry = GET_OFFSET(D_801E8484_Struct_Unk9C, D_801E8484->unk98, arg0 * sizeof(D_801E8484_Struct_Unk9C));
    D_801E847C->unkF0.fields.unk0.structPtr = entry;
    value = (entry->unk0 & 0xFC0) >> 6;
    y = entry->unk2 & D_801E8484_STRUCT_UNK9C_UNK2_FLAG_100;
    y >>= 4;
    part = y;
    D_801E847C->unkF0.fields.unk4 =
        (D_801E8498->unk8C.pad & 0x60) | value | part | D_801E847C->unkF0.fields.unk8;
}

static void func_801A1AA8(s32 arg0) {
    s32 *ptr; // The match needs the same variable for the D_801E7F18 entry and the table entry.
    s32 *table;
    s32 value;

    value = D_801E8484->unkA8[arg0];
    ptr = (s32 *)D_801E7F18[value];
    // The match needs the pointer added first; GET_OFFSET swaps the operands.
    table = (s32 *)((u8 *)ptr + ((D_801E7F18_Struct *)ptr)->unk8);
    ptr = &table[arg0];
    value = *ptr;
    D_801E847C->unkF0.fields.unkC.halfPtr = GET_OFFSET(u16, table, value);
    // The match needs the byte offset added first; indexing unk9C swaps the operands.
    D_801E847C->unkF0.fields.unk0.structPtr =
        GET_OFFSET(D_801E8484_Struct_Unk9C, D_801E8484->unk9C, arg0 * sizeof(D_801E8484_Struct_Unk9C));
}

static void func_801A1B14(s32 arg0) {
    D_801E8484_Struct_Unk9C *entry;
    s32 flag;
    s32 x;
    s16 y;

    flag = D_801E8484->unkA4[arg0] & D_801E8484_STRUCT_UNKA4_FLAG_80;
    // The match needs the byte offset added first; indexing unk98 swaps the operands.
    entry = GET_OFFSET(D_801E8484_Struct_Unk9C, D_801E8484->unk98, arg0 * sizeof(D_801E8484_Struct_Unk9C));
    x = (entry->unk0 & 0xFC0) >> 6;
    y = entry->unk2 & D_801E8484_STRUCT_UNK9C_UNK2_FLAG_100;
    y >>= 4;
    D_801E847C->unkF0.fields.unkC.word = (D_801E8498->unk8C.pad & 0x60) | flag | x | y;
    D_801E847C->unkF0.fields.unk8 = 0;
}

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801E8484->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801E8484->unk9C[arg0].unk2 & 0x1FF) << 6);
}

void func_801A1BC4(s32 arg0) {
    D_801E8484_Struct_Unk9C *entry;
    s32 window;
    s32 value; // The match needs this reused for each part instead of one expression.

    func_801A19E4(arg0);
    entry = D_801E847C->unkF0.fields.unk0.structPtr;
    window = entry->unk0 & 0x38;
    window <<= 7;
    value = entry->unk2 & 0xF8;
    value <<= 12;
    window |= value;
    value = entry->unk4;
    if (D_801E847C->unkF0.fields.unk8 & D_801E847C_STRUCT_UNKF8_FLAG_80) {
        value *= 2;
    }
    value = ((~value + 1) & 0xF8) >> 3;
    window |= value;
    value = ((~entry->unk6 + 1) & 0xF8) << 2;
    window |= value;
    D_801E847C->unkF0.fields.unk8 = window | 0xE2000000; // GP0(E2h), the GPU's texture window command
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
    if (D_801E847C->unkF0.pointers.unk4 == 256) {
        count = 256;
        src = D_801E847C->unkF0.pointers.unk0;
        dst = D_801E847C->unkF0.pointers.unk8;
    } else {
        count = D_801E847C->unkF0.pointers.unk4;
        src = D_801E847C->unkF0.pointers.unk0;
        dst = D_801E847C->unkF0.pointers.unk8;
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
    if (D_801E847C->unkF0.pointers.unk4 == 256) {
        func_801A19C4(D_801E847C->unkF0.pointers.unk8, D_801E847C->unkF0.pointers.unkC);
    } else {
        func_801A1938(D_801E847C->unkF0.pointers.unk8, D_801E847C->unkF0.pointers.unkC,
                      D_801E847C->unkF0.pointers.unk4);
    }
}

void func_801A1DC4(void) {
    u32 color = D_801E847C->unkF0.fields.unk0.word;
    s32 red = color & 0xFF;
    s32 green = (s32)(color & 0xFF00) >> 8; // the match needs the cast for a signed shift
    s32 blue = (color >> 16) & 0xFF;

    color &= 0xFF000000;
    red = red * D_801E847C->unkF0.fields.unk4 / 256;
    if (red > 0xFF) {
        red = 0xFF;
    } else if (red <= 0) {
        red = 0;
    }
    green = green * D_801E847C->unkF0.fields.unk4 / 256;
    if (green > 0xFF) {
        green = 0xFF;
    } else if (green <= 0) {
        green = 0;
    }
    blue = blue * D_801E847C->unkF0.fields.unk4 / 256;
    if (blue > 0xFF) {
        blue = 0xFF;
    } else if (blue <= 0) {
        blue = 0;
    }
    green <<= 8;
    blue <<= 16;
    D_801E847C->unkF0.fields.unkC.word = red | green | blue | color;
}

void func_801A1EE4(void) {
    u32 color;
    s32 red;
    s32 green;
    s32 blue;

    if (D_801E847C->unkF0.fields.unk4 >= 256) {
        D_801E847C->unkF0.fields.unk4 = 256;
    }
    if (D_801E847C->unkF0.fields.unk4 < 0) {
        D_801E847C->unkF0.fields.unk4 = 0;
    }
    color = D_801E847C->unkF0.fields.unk0.word;
    red = color & 0xFF;
    green = (s32)(color & 0xFF00) >> 8; // the match needs the cast for a signed shift
    blue = (color >> 16) & 0xFF;
    color &= 0xFF000000;
    red = red * D_801E847C->unkF0.fields.unk4 / 256;
    if (red > 0xFF) {
        red = 0xFF;
    } else if (red <= 0) {
        red = 0;
    }
    green = green * D_801E847C->unkF0.fields.unk4 / 256;
    if (green > 0xFF) {
        green = 0xFF;
    } else if (green <= 0) {
        green = 0;
    }
    blue = blue * D_801E847C->unkF0.fields.unk4 / 256;
    if (blue > 0xFF) {
        blue = 0xFF;
    } else if (blue <= 0) {
        blue = 0;
    }
    green <<= 8;
    blue <<= 16;
    D_801E847C->unkF0.fields.unkC.word = red | green | blue | color;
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
INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A2040);
#endif

static void func_801A20C4(void) {
    s32 red = D_801E847C->unkF0.fields.unk0.word;
    s32 green;
    s32 blue;

    if (red > 0xFF) {
        red = 0xFF;
    } else if (red < 0) {
        red = 0;
    }
    green = D_801E847C->unkF0.fields.unk4;
    if (green > 0xFF) {
        green = 0xFF;
    } else if (green < 0) {
        green = 0;
    }
    blue = D_801E847C->unkF0.fields.unk8;
    if (blue > 0xFF) {
        blue = 0xFF;
    } else if (blue < 0) {
        blue = 0;
    }
    D_801E847C->unkF0.fields.unk0.word = red;
    D_801E847C->unkF0.fields.unk4 = green;
    D_801E847C->unkF0.fields.unk8 = blue;
    D_801E847C->unkF0.fields.unkC.word = red | (green << 8) | (blue << 16);
}

void func_801A218C(void) {
}

static s32 func_801A2194(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 dx = arg2 - arg0;
    s32 dy = arg3 - arg1;

    D_801E847C->unkF0.fields.unkC.word = SquareRoot0(dy * dy + dx * dx);
    return ratan2(dx, dy) & 0xFFF;
}

MATRIX *func_801A21F8(struct EffectAttachment *arg0, s32 arg1, s32 arg2, MATRIX *arg3) {
    D_801E847C_Struct *scratch = D_801E847C;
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
    CompMatrix(arg3, &joint->mtx, &D_801E847C->unkD0.mtx);
    SetRotMatrix(&D_801E847C->unkD0.mtx);
    SetTransMatrix(&D_801E847C->unkD0.mtx);
    RotTrans(&D_801E847C->unkC0.sv, &D_801E847C->unkF0.vec, &D_801E847C->unkF0.vec.pad);
    return &D_801E847C->unkD0.mtx;
}

void func_801A22E8(SVECTOR *arg0, SVECTOR *arg1, MATRIX *arg2) {
    VECTOR *axis; // the original never sets it, and nothing calls this function
    VECTOR *axes = ((func_801A22E8_view *)D_801E847C)->unkD0;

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
    VECTOR *axes = ((func_801A247C_view *)D_801E847C)->unkD0;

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

    D_801E847C->unkF0.vec.vx = arg1->vx - arg0->vx;
    D_801E847C->unkF0.vec.vy = arg1->vy - arg0->vy;
    D_801E847C->unkF0.vec.vz = arg1->vz - arg0->vz;
    ret = func_801A247C(&D_801E847C->unkF0.vec, arg2);
    D_801E847C->unkF0.vec.vx = -arg0->vx;
    D_801E847C->unkF0.vec.vy = -arg0->vy;
    D_801E847C->unkF0.vec.vz = -arg0->vz;
    // The translation words of the matrix are the first three words of a VECTOR.
    ApplyMatrixLV(arg2, &D_801E847C->unkF0.vec, (VECTOR *)arg2->t);
    return ret;
}

static s32 func_801A26E8(SVECTOR *arg0, SVECTOR *arg1, MATRIX *arg2) {
    s32 angle;
    s32 ret;

    D_801E847C->unkF0.vec.vx = arg1->vx - arg0->vx;
    D_801E847C->unkF0.vec.vy = arg1->vy - arg0->vy;
    D_801E847C->unkF0.vec.vz = arg1->vz - arg0->vz;
    angle = (func_801A2194(arg0->vx, arg0->vz, arg1->vx, arg1->vz) + 0x400) & 0xFFF;
    // Both negations below are written as a ones' complement plus one because a minus sign compiles to negu, not the
    // original's nor and addiu.
    if (angle < 0x800) {
        D_801E847C->unkF0.vec.vy = ~D_801E847C->unkF0.vec.vy + 1;
    }
    D_801E847C->unkF0.vec.vz = ~D_801E847C->unkF0.vec.vz + 1;
    ret = 0;
    angle = func_801A2194(arg0->vy, arg0->vz, arg1->vy, arg1->vz);
    // The match needs two ifs; with && gcc merges the two comparisons into one.
    if (angle > 0x400) {
        if (angle < 0xC00) {
            ret = -1;
        }
    }
    func_801A247C(&D_801E847C->unkF0.vec, arg2);
    return ret;
}

void func_801A2818(RECT *arg0, u16 *arg1) {
    RECT *rect = &D_801E9368[D_801E9366 & (D_801E9368_COUNT - 1)];

    rect->x = arg0->x;
    rect->y = arg0->y;
    rect->w = arg0->w;
    rect->h = arg0->h;
    func_800BB024(rect, arg1);
    D_801E9366++;
}

void func_801A2894(RECT *arg0, u16 *arg1) {
    RECT *rect = &D_801E9368[D_801E9366 & (D_801E9368_COUNT - 1)];

    rect->x = arg0->x;
    rect->y = arg0->y;
    rect->w = arg0->w;
    rect->h = arg0->h;
    func_800BB0DC(rect, arg1);
    D_801E9366++;
}

void func_801A2910(RECT *arg0, s16 arg1, s16 arg2) {
    RECT *rect = &D_801E9368[D_801E9366 & (D_801E9368_COUNT - 1)];

    rect->x = arg0->x;
    rect->y = arg0->y;
    rect->w = arg0->w;
    rect->h = arg0->h;
    func_800BB140(rect, arg1, arg2);
    D_801E9366++;
}

void func_801A2994(void) {
}

void func_801A299C(s16 *arg0, func_801A2E5C_entry *arg1, s32 arg2) {
    func_801A2E5C_entry *entry = arg1;
    s32 red;
    s32 green;
    s32 blue;
    s32 max; // the match needs this to hold the colour first
    s32 min;
    s32 range;
    s32 value;
    s32 sum;
    s32 saturation;
    s32 hue;

    // The match needs the loop to count down.
    for (; arg2 > 0; arg2--) {
        max = *arg0;
        red = max & 0x1F;
        green = (max & 0x3E0) >> 5;
        blue = (max & 0x7C00) >> 10;
        entry->unk6 = max & FUNC_801A299C_FLAG_8000;
        max = green;
        if (red >= green) {
            max = red;
        }
        if (max < blue) {
            max = blue;
        }
        min = green;
        if (green >= red) {
            min = red;
        }
        if (blue < min) {
            min = blue;
        }
        sum = max + min;
        value = sum / 2;
        range = max - min;
        if (range == 0) {
            saturation = 0;
            hue = saturation;
        } else {
            if (value <= 16) {
                saturation = (range << 8) / sum;
            } else {
                saturation = (range << 8) / (64 - sum);
            }
            if (red == max) {
                hue = (green - blue) * 128 / range;
            } else if (green == max) {
                hue = (blue - red) * 128 / range + 0x100;
            } else {
                hue = (red - green) * 128 / range + 0x200;
            }
        }
        arg0++;
        entry->unk0 = hue;
        entry->unk2 = value;
        entry->unk4 = saturation;
        entry++;
    }
}

void func_801A2B88(func_801A2E5C_entry *arg0, s16 *arg1, s32 arg2) {
    func_801A2E5C_entry *entry = arg0;
    s16 *out = arg1;
    s32 start = D_801E847C->unkF0.fields.unk0.word;
    s32 ratio = D_801E847C->unkF0.fields.unk4;
    s32 lightnessOffset = D_801E847C->unkF0.fields.unk8;
    s32 saturationOffset = D_801E847C->unkF0.fields.unkC.word;
    s32 target = start % 0x300;
    s32 hue;
    s32 lightness; // also holds the smallest colour value, which the match needs
    s32 saturation;
    s32 range;
    s32 max; // also holds the entry's flag bit, which the match needs
    s32 angle;
    s32 red;
    s32 green;
    s32 blue;

    if (ratio > 0x100) {
        ratio = 0x100;
    } else if (hue < 0) { // nothing calls this function, and the original tests hue before it is ever set
        ratio = 0;
    }
    // The match needs the loop to count down.
    for (; arg2 > 0; arg2--) {
        hue = entry->unk0;
        hue += (target - hue) * ratio / 256;
        if (hue >= 0x300) {
            hue -= 0x300;
        } else if (hue < 0) {
            hue += 0x300;
        }
        lightness = entry->unk2 + lightnessOffset;
        if (lightness > 32) {
            lightness = 32;
        } else if (lightness < 0) {
            lightness = 0;
        }
        saturation = entry->unk4 + saturationOffset;
        if (saturation > 0x100) {
            saturation = 0x100;
        } else if (saturation < 0) {
            saturation = 0;
        }
        // This value is overwritten before it is used, but the compiled code only matches the original with it.
        if (lightness <= 16) {
            max = lightness * (0x100 - saturation) / 256;
        }
        range = (32 - lightness) * saturation / 256;
        max = range + lightness;
        angle = hue + 0x100;
        lightness -= range;
        if (angle > 0x300) {
            angle -= 0x300;
        }
        if (angle < 128) {
            red = lightness + (max - lightness) * angle / 256;
        } else if (angle < 384) {
            red = max;
        } else if (angle < 640) {
            red = lightness + (max - lightness) * (640 - angle) / 256;
        } else {
            red = lightness;
        }
        angle = hue;
        if (angle < 128) {
            green = lightness + (max - lightness) * angle / 256;
        } else if (angle < 384) {
            green = max;
        } else if (angle < 640) {
            green = lightness + (max - lightness) * (640 - angle) / 256;
        } else {
            green = lightness;
        }
        angle = hue - 0x100;
        if (angle < 0) {
            angle += 0x300;
        }
        if (angle < 128) {
            blue = lightness + (max - lightness) * angle / 256;
        } else if (angle < 384) {
            blue = max;
        } else if (angle < 640) {
            blue = lightness + (max - lightness) * (640 - angle) / 256;
        } else {
            blue = lightness;
        }
        red &= 0x1F;
        green = (green & 0x1F) << 5;
        blue = (blue & 0x1F) << 10;
        max = (u16)entry->unk6;
        *out = red | green | blue | max;
        entry++;
        out++;
    }
}

void func_801A2E5C(s16 *arg0, func_801A2E5C_entry *arg1, s32 arg2) {
    func_801A2E5C_entry *entry = arg1;
    s32 red;
    s32 green;
    s32 blue;
    s32 max; // the match needs this to hold the colour first
    s32 min;
    s32 range;
    s32 value;
    s32 saturation;
    s32 hue;

    // The match needs the loop to count down.
    for (; arg2 > 0; arg2--) {
        max = *arg0;
        red = max & 0x1F;
        green = (max & 0x3E0) >> 5;
        blue = (max & 0x7C00) >> 10;
        entry->unk6 = max & FUNC_801A2E5C_FLAG_8000;
        max = green;
        if (red >= green) {
            max = red;
        }
        if (max < blue) {
            max = blue;
        }
        min = green;
        if (green >= red) {
            min = red;
        }
        if (blue < min) {
            min = blue;
        }
        value = max;
        range = value - min;
        if (range == 0) {
            saturation = 0;
            hue = saturation;
        } else {
            if (value == 0) {
                saturation = 0;
            } else {
                saturation = (range << 8) / value;
            }
            if (red == max) {
                hue = (green - blue) * 128 / range;
            } else if (green == max) {
                hue = (blue - red) * 128 / range + 0x100;
            } else {
                hue = (red - green) * 128 / range + 0x200;
            }
        }
        arg0++;
        entry->unk0 = hue;
        entry->unk2 = saturation;
        entry->unk4 = value;
        entry++;
    }
}

void func_801A2FFC(func_801A2E5C_entry *arg0, s16 *arg1, s32 arg2) {
    func_801A2E5C_entry *entry = arg0;
    s16 *out = arg1;
    s32 ratio = D_801E847C->unkF0.fields.unk4;
    s32 saturationOffset = D_801E847C->unkF0.fields.unk8;
    s32 valueOffset = D_801E847C->unkF0.fields.unkC.word;
    s32 hue;
    s32 start = D_801E847C->unkF0.fields.unk0.word;
    s32 target = start % 0x300;
    s32 saturation;
    s32 value;
    s32 low;
    s32 sector;
    s32 fraction;
    s32 falling;
    s32 rising;
    s32 red;
    s32 green;
    s32 blue;

    if (ratio > 0x100) {
        ratio = 0x100;
    } else if (ratio < 0) {
        ratio = 0;
    }
    // The match needs the loop to count down.
    for (; arg2 > 0; arg2--) {
        hue = entry->unk0;
        if (hue < target) {
            low = target - hue;
            if (low >= 0x180) {
                hue += 0x300;
            }
        } else {
            low = hue - target;
            if (low >= 0x180) {
                target += 0x300;
            }
        }
        hue += (target - hue) * ratio / 256;
        if (hue >= 0x300) {
            hue -= 0x300;
        } else if (hue < 0) {
            hue += 0x300;
        }
        saturation = entry->unk2 + saturationOffset;
        if (saturation > 0x100) {
            saturation = 0x100;
        } else if (saturation < 0) {
            saturation = 0;
        }
        value = entry->unk4 + valueOffset;
        if (value > 32) {
            value = 32;
        } else if (value < 0) {
            value = 0;
        }
        sector = hue / 128;
        fraction = hue - sector * 128;
        low = value * (0x100 - saturation) / 0x100;
        falling = value * (0x8000 - saturation * fraction) / 0x8000;
        rising = value * (0x8000 - saturation * (128 - fraction)) / 0x8000;
        if (sector == 0) {
            red = value;
            green = rising;
            blue = low;
        } else if (sector == 1) {
            red = falling;
            green = value;
            blue = low;
        } else if (sector == 2) {
            red = low;
            green = value;
            blue = rising;
        } else if (sector == 3) {
            red = low;
            green = falling;
            blue = value;
        } else if (sector == 4) {
            red = rising;
            green = low;
            blue = value;
        } else if (sector == 5) {
            red = value;
            green = low;
            blue = falling;
        }
        red &= 0x1F;
        green = (green & 0x1F) << 5;
        blue = (blue & 0x1F) << 10;
        low = (u16)entry->unk6;
        *out = red | green | blue | low;
        entry++;
        out++;
    }
}

static void func_801A32C0(void) {
    D_801E8628_Struct *entry = func_801A13B4(D_801E8498->unk9C);

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801E8498->unk94);
    gte_rt();
    gte_mvlvtr();
}

static void func_801A336C(void) {
    D_801E8628_Struct *entry = func_801A13B4(D_801E8498->unk9C);
    func_801A3778_view *view;
    D_801E8628_Struct *matrix;

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801E8498->unk94);
    gte_rt();
    gte_mvlvtr();
    view = (func_801A3778_view *)D_801E847C;
    view->vector.unkD4.vx = D_801E8498->unk8C.vx << 4;
    view->vector.unkD4.vy = D_801E8498->unk8C.vy << 4;
    view->vector.unkD4.vz = D_801E8498->unk8C.vz << 4;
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

void func_801A34D8(void) {
    D_801E8628_Struct *entry = func_801A13B4(D_801E8498->unk9C);
    D_801E847C_Struct *unk5C;
    D_801E8FE8_Struct *matrix;

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801E8498->unk94);
    gte_rt();
    gte_mvlvtr();
    unk5C = D_801E847C;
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

static void func_801A360C(void) {
    D_801E8628_Struct *entry = func_801A13B4(D_801E8498->unk9C);
    func_801A3778_view *view;
    D_801E8628_Struct *matrix;

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801E85A8.sv[0]);
    gte_rt();
    gte_mvlvtr();
    view = (func_801A3778_view *)D_801E847C;
    view->vector.unkD4.vx = D_801E8498->unk8C.vx << 4;
    view->vector.unkD4.vy = D_801E8498->unk8C.vy << 4;
    view->vector.unkD4.vz = D_801E8498->unk8C.vz << 4;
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

void func_801A3778(SVECTOR *arg0, s32 arg1) {
    D_801E8628_Struct *entry = func_801A13B4(D_801E8498->unk9C);
    func_801A3778_view *transView; // using view for the RotTrans call too swaps a register and breaks the match
    func_801A3778_view *view;
    D_801E8628_Struct *matrix;

    SetRotMatrix(&entry->mtx);
    SetTransMatrix(&entry->mtx);
    transView = (func_801A3778_view *)D_801E847C;
    RotTrans(arg0, (VECTOR *)transView->matrix.unkE0.mtx.t, &transView->vector.unkD4.vx);
    view = (func_801A3778_view *)D_801E847C;
    matrix = &view->matrix.unkE0;
    matrix->words[0] = entry->words[0];
    matrix->words[1] = entry->words[1];
    matrix->words[2] = entry->words[2];
    matrix->words[3] = entry->words[3];
    matrix->words[4] = entry->words[4];
    view->vector.unkD4.vx = view->vector.unkD4.vy = view->vector.unkD4.vz = arg1;
    ScaleMatrix(&matrix->mtx, &view->vector.unkD4);
}

void func_801A3844(SVECTOR *arg0, SVECTOR *arg1, s32 arg2, s32 arg3) {
    D_801E8628_Struct *entry;
    func_801AAEAC_view *transView; // using view for the RotTrans call too swaps a register and breaks the match
    func_801AAEAC_view *view;

    func_801A1440(arg1, arg3);
    entry = func_801A13B4(D_801E8498->unk9C);
    SetRotMatrix(&entry->mtx);
    SetTransMatrix(&entry->mtx);
    transView = (func_801AAEAC_view *)D_801E847C;
    // The translation words of the matrix are the first three words of a VECTOR.
    RotTrans(arg0, (VECTOR *)transView->unkC0[1].mtx.t, &transView->unkC0[0].vec.vx);
    MulMatrix2(&entry->mtx, &((func_801AAEAC_view *)D_801E847C)->unkC0[1].mtx);
    view = (func_801AAEAC_view *)D_801E847C;
    view->unkC0[0].vec.vx = view->unkC0[0].vec.vy = view->unkC0[0].vec.vz = arg2;
    ScaleMatrix(&view->unkC0[1].mtx, &view->unkC0[0].vec);
    SetRotMatrix(&((func_801AAEAC_view *)D_801E847C)->unkC0[1].mtx);
    SetTransMatrix(&((func_801AAEAC_view *)D_801E847C)->unkC0[1].mtx);
}

void func_801A3918(s32 arg0) {
    D_801E8498_Struct *entry = func_801A11DC(arg0);
    D_801E8628_Struct *matrix = func_801A13B4(D_801E8498->unk9C);

    gte_SetRotMatrix(&matrix->mtx);
    gte_SetTransMatrix(&matrix->mtx);
    gte_ldv0(&entry->unk94);
    gte_rt();
    gte_mvlvtr();
}

void func_801A39C4(void) {
    D_801E8628_Struct *entry;

    D_801E84A0 = D_801E8498->unkD8;
    D_801E847C->unk6C = *D_801E84A0++;
    D_801E847C->unk64.word = D_801E8484->unk7C;
    entry = func_801A13B4(D_801E8498->unk9C);
    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801E8498->unk94);
    gte_rt();
    gte_mvlvtr();
}

void func_801A3AA8(void) {
    D_801E8628_Struct *entry = func_801A13B4(D_801E8498->unk9C);

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_func_801934CC();
    gte_rt();
    gte_mvlvtr();
}

// The match needs the goto here. With a loop, gcc loads the globals' addresses before it.
static void func_801A3B40(void) {
    s32 value; // The match needs this reused for the list entry, the flags and the function index.
    s32 x;
    s32 y;
    s32 z;

    D_801E8480->unk44 = 0;
next_entry:
    value = D_801E84A8[D_801E8480->unk44];
    if (value == D_801E84A8_VALUE_FF) {
        return;
    }
    if (D_801E8480->unk45 == 0 || value & D_801E84A8_FLAG_80) {
        D_801E8480->unk42 = value & ~D_801E84A8_FLAG_80;
        // The match needs the byte offset added first; indexing swaps the operands.
        D_801E8498 = GET_OFFSET(D_801E8498_Struct, D_801E8484->unk90,
                                D_801E8480->unk42 * sizeof(D_801E8498_Struct));
        value = D_801E8498->unk18.bytes[2];
        if (value & D_801E8498_STRUCT_UNK1A_FLAG_1) {
            D_801E8498->unk68.parts.unk0[0] += D_801E8498->unk68.parts.unk18[0] << 12;
            D_801E8498->unk68.parts.unk0[1] += D_801E8498->unk68.parts.unk18[1] << 12;
            D_801E8498->unk68.parts.unk0[2] += D_801E8498->unk68.parts.unk18[2] << 12;
        }
        if (value & D_801E8498_STRUCT_UNK1A_FLAG_8) {
            D_801E8498->unk68.parts.unk0[3] += D_801E8498->unk68.parts.unk18[3] << 12;
            D_801E8498->unk68.parts.unk0[4] += D_801E8498->unk68.parts.unk18[4] << 12;
            D_801E8498->unk68.parts.unk0[5] += D_801E8498->unk68.parts.unk18[5] << 12;
        }
        D_801E8498->unk50[0].word += D_801E8498->unk68.parts.unk0[0];
        D_801E8498->unk50[1].word += D_801E8498->unk68.parts.unk0[1];
        D_801E8498->unk50[2].word += D_801E8498->unk68.parts.unk0[2];
        D_801E8498->unk50[3].word += D_801E8498->unk68.parts.unk0[3];
        D_801E8498->unk50[4].word += D_801E8498->unk68.parts.unk0[4];
        D_801E8498->unk50[5].word += D_801E8498->unk68.parts.unk0[5];
        value = D_801E8498->unk18.bytes[0];
        // The match needs all three read before the first is stored.
        x = D_801E8498->unk50[0].half.unk2;
        y = D_801E8498->unk50[1].half.unk2;
        z = D_801E8498->unk50[2].half.unk2;
        D_801E8498->unk8C.vx = x;
        D_801E8498->unk8C.vy = y;
        D_801E8498->unk8C.vz = z;
        D_801B3ECC[value]();
    }
    D_801E8480->unk44++;
    goto next_entry;
}

void func_801A3D34(void) {
    D_801E8498_Struct *temp = D_801E8498;
    s32 val52 = temp->unk50[0].half.unk2;
    s32 val56 = temp->unk50[1].half.unk2;
    s32 val5A = temp->unk50[2].half.unk2;

    temp->unk8C.vx = val52;
    temp->unk8C.vy = val56;
    temp->unk8C.vz = val5A;
}

void func_801A3D5C(void) {
    D_801E8498_Struct *temp = D_801E8498;
    s32 val5E = temp->unk50[3].half.unk2;
    s32 val62 = temp->unk50[4].half.unk2;
    s32 val66 = temp->unk50[5].half.unk2;

    temp->unk94.vx = val5E;
    temp->unk94.vy = val62;
    temp->unk94.vz = val66;
}

void func_801A3D84(void) {
    D_801E8498_Struct *src = func_801A11DC(*D_801E8498->unkA0);
    D_801E8498_Struct *dst = D_801E8498;

    dst->unk94.vx = src->unk94.vx;
    dst->unk94.vy = src->unk94.vy;
    dst->unk94.vz = src->unk94.vz;
}

void func_801A3DE8(void) {
    D_801E8498_Struct *src = func_801A11DC(*D_801E8498->unkA0);
    D_801E8498_Struct *dst = D_801E8498;
    s32 val5E = dst->unk50[3].half.unk2;
    s32 val62 = dst->unk50[4].half.unk2;
    s32 val66 = dst->unk50[5].half.unk2;

    dst->unk94.vx = src->unk94.vx + val5E;
    dst->unk94.vy = src->unk94.vy + val62;
    dst->unk94.vz = src->unk94.vz + val66;
}

void func_801A3E64(void) {
    D_801E8498_Struct *entry = func_801A11DC(D_801E8498->unkB0.parts.unk0);
    s32 *src = ((func_801A3E64_entry *)entry)->unkB0;
    s32 *cur;
    s32 *saved;
    s32 i;

    D_801E847C->unk20.words.unk0 = D_801E8498->unk50[3].word;
    D_801E847C->unk20.words.unk4 = D_801E8498->unk50[4].word;
    D_801E847C->unk20.words.unk8 = D_801E8498->unk50[5].word;
    // Indexing the arrays in the two loops swaps registers and breaks the match.
    cur = ((func_801A3E64_entry *)D_801E8498)->unkB0;
    saved = ((func_801A3E64_scratch *)D_801E847C)->unk30;
    for (i = 0; i < FUNC_801A3E64_COUNT; i++) {
        *saved = *cur;
        *cur = *src++;
        saved++;
        cur++;
    }
    D_801E8498->unk50[3].word += entry->unk50[3].word;
    D_801E8498->unk50[4].word += entry->unk50[4].word;
    D_801E8498->unk50[5].word += entry->unk50[5].word;
    D_801B3ECC[entry->unk18.bytes[0]]();
    D_801E8498->unk50[3].word = D_801E847C->unk20.words.unk0;
    D_801E8498->unk50[4].word = D_801E847C->unk20.words.unk4;
    D_801E8498->unk50[5].word = D_801E847C->unk20.words.unk8;
    cur = ((func_801A3E64_entry *)D_801E8498)->unkB0;
    saved = ((func_801A3E64_scratch *)D_801E847C)->unk30;
    for (i = 0; i < FUNC_801A3E64_COUNT; i++) {
        *cur++ = *saved++;
    }
}

void func_801A3FAC(void) {
    D_801E8498_Struct *src = func_801A11DC(D_801E8498->unkB0.parts.unk0);
    s32 angle = D_801E8498->unk50[5].half.unk2;
    s32 offset;
    s32 val62;

    offset = rcos(angle) >> 4;
    offset *= D_801E8498->unk50[3].word >> 8;
    D_801E8498->unk94.vz = src->unk94.vz + (offset >> 16);
    offset = rsin(angle) >> 4;
    offset *= D_801E8498->unk50[3].word >> 8;
    val62 = D_801E8498->unk50[4].half.unk2;
    D_801E8498->unk94.vx = src->unk94.vx + (offset >> 16);
    D_801E8498->unk94.vy = src->unk94.vy + val62;
}

void func_801A407C(void) {
}

void func_801A4084(void) {
}

void func_801A408C(void) {
    s16 *args = D_801E8498->unkA0;
    D_801E8498_Struct *from = func_801A11DC(args[0]);
    D_801E8498_Struct *to = func_801A11DC(args[1]);
    D_801E8498_Struct *dst;
    s32 delta;
    s32 offset;

    delta = to->unk94.vx - from->unk94.vx;
    dst = D_801E8498;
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

void func_801A4198(void) {
}

void func_801A41A0(void) {
    D_801E8498_Struct *temp = D_801E8498;
    EffectSkeleton *skeleton = D_801E848C->unk60[temp->unk18.bytes[3]]->unk060.mesh->skeleton;
    s32 flags = *temp->unkA0;
    s32 scale = skeleton->unk002;
    s32 value;

    value = temp->unk50[3].half.unk2;
    if (flags & D_801E8498_STRUCT_UNKA0_FLAG_1000) {
        temp->unk94.vx = value + skeleton->unk008 * scale / 256;
    } else {
        temp->unk94.vx = value;
    }
    value = temp->unk50[4].half.unk2;
    if (flags & D_801E8498_STRUCT_UNKA0_FLAG_800) {
        temp->unk94.vy = value + skeleton->unk00A * scale / 256;
    } else {
        temp->unk94.vy = value;
    }
    value = temp->unk50[5].half.unk2;
    if (flags & D_801E8498_STRUCT_UNKA0_FLAG_400) {
        temp->unk94.vz = value + skeleton->unk00C * scale / 256;
    } else {
        temp->unk94.vz = value;
    }
}

void func_801A429C(void) {
    D_801E8498_Struct *temp = D_801E8498;
    s32 val52 = temp->unk50[0].half.unk2;
    s32 val56 = temp->unk50[1].half.unk2;
    s32 val5A = temp->unk50[2].half.unk2;

    temp->unk8C.vx = val52;
    temp->unk8C.vy = val56;
    temp->unk8C.vz = val5A;
}

void func_801A42C4(void) {
}

void func_801A42CC(void) {
    func_801A42CC_ptr dst;
    func_801A42CC_ptr src;
    s16 *rect; // The match needs the RECT filled through this; storing to its fields moves a later load up.
    s32 count;
    s32 offset; // The match needs one local for both byte offsets.

    dst.ptr = D_801E8498->unkB8[0].ptr;
    func_801A19E4(dst.ptr[0]);
    D_801E847C->unk64.halfPtr = D_801E847C->unkF0.fields.unkC.halfPtr;
    src.entry = D_801E847C->unkF0.fields.unk0.structPtr;
    if (D_801E8498->unkB8[1].halfPtr == NULL) {
        count = src.entry->unk4;
        D_801E8498->unkB8[1].halfPtr = func_801A1604(count * src.entry->unk6 * sizeof(u16));
    }
    D_801E847C->unk80.halfPtr = D_801E847C->unk60.halfPtr = D_801E8498->unkB8[1].halfPtr;

    D_801E847C->unk68 = func_801A18C4();
    rect = &D_801E847C->unk68->x;
    *rect++ = dst.ptr[1];
    *rect++ = dst.ptr[2];
    count = D_801E847C->unk78 = *rect++ = src.entry->unk4;
    D_801E847C->unk7C = *rect = src.entry->unk6;
    D_801E847C->unk6C = count - 1;
    D_801E847C->unk70 = D_801E8498->unk94.vx & D_801E847C->unk6C;
    D_801E847C->unk84.word = count * sizeof(u16);

    while (D_801E847C->unk7C > 0) {
        dst.halfPtr = D_801E847C->unk60.halfPtr;
        src.halfPtr = D_801E847C->unk64.halfPtr;
        offset = D_801E847C->unk70 * sizeof(u16);
        // The match needs the pointer added first in these three; GET_OFFSET swaps the operands.
        dst.halfPtr = (u16 *)((u8 *)dst.halfPtr + offset);
        // The match needs both copy loops to count down.
        for (count = D_801E847C->unk78 - D_801E847C->unk70; count > 0; count--) {
            *dst.halfPtr++ = *src.halfPtr++;
        }
        dst.halfPtr = D_801E847C->unk60.halfPtr;
        for (count = D_801E847C->unk70; count > 0; count--) {
            *dst.halfPtr++ = *src.halfPtr++;
        }
        offset = D_801E847C->unk84.word;
        D_801E847C->unk60.halfPtr = (u16 *)((u8 *)D_801E847C->unk60.halfPtr + offset);
        D_801E847C->unk7C--;
        D_801E847C->unk64.halfPtr = (u16 *)((u8 *)D_801E847C->unk64.halfPtr + offset);
    }
    func_800BB024(D_801E847C->unk68, D_801E847C->unk80.halfPtr);
}

void func_801A44C8(void) {
}

void func_801A44D0(void) {
    s16 *args = D_801E8498->unkB8[0].ptr;
    D_801E8484_Struct_Unk9C *entry;
    RECT *rect;
    s16 *dst; // The match needs rect filled through this; storing to its fields moves a later load up.
    s32 x;
    s32 y;
    s32 offset; // The match needs this product in a local; written inline, the two loads swap.

    func_801A19E4(args[0]);
    D_801E847C->unk64.halfPtr = D_801E847C->unkF0.fields.unkC.halfPtr;
    entry = D_801E847C->unkF0.fields.unk0.structPtr;
    x = args[1];
    y = args[2];
    D_801E847C->unk78 = entry->unk4;
    D_801E847C->unk7C = entry->unk6;
    D_801E847C->unk70 = D_801E8498->unk94.vy;
    D_801E847C->unk70 &= D_801E847C->unk7C - 1;

    rect = func_801A18C4();
    dst = &rect->x;
    *dst++ = x;
    *dst++ = y;
    *dst++ = D_801E847C->unk78;
    *dst = D_801E847C->unk7C - D_801E847C->unk70;
    offset = D_801E847C->unk70 * sizeof(u16);
    // The match needs the byte offset added first; indexing unk64 swaps the operands.
    func_800BB024(rect, GET_OFFSET(u16, D_801E847C->unk64.halfPtr, D_801E847C->unk78 * offset));

    if (D_801E847C->unk70 != 0) {
        rect = func_801A18C4();
        dst = &rect->x;
        *dst++ = x;
        *dst++ = D_801E847C->unk7C - D_801E847C->unk70 + y;
        *dst++ = D_801E847C->unk78;
        *dst = D_801E847C->unk70;
        func_800BB024(rect, D_801E847C->unk64.halfPtr);
    }
}

void func_801A4630(void) {
}

void func_801A4638(void) {
}

void func_801A4640(void) {
}

void func_801A4648(void) {
}

void func_801A4650(void) {
}

void func_801A4658(struct EffectAttachment *arg0) {
    func_801A4658_skeleton *skeleton;
    EffectJoint *joint;
    EffectJoint *parent;
    EffectJoint *entries;
    func_801A4658_work *work;
    s16 scale;
    s32 i;

    work = func_800B3698(sizeof(func_801A4658_work));
    skeleton = (func_801A4658_skeleton *)arg0->mesh->skeleton;
    entries = skeleton->entries;
    if (!(skeleton->unk0.hw & FUNC_801A4658_UNK_100)) {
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
    func_800B36B8(sizeof(func_801A4658_work));
}

void func_801A4944(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joint = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        CompMatrix(arg1, &joint->mtx, &joint->mtx);
        joint++;
    }
}

#ifdef NON_MATCHING
void func_801A49C0(s16 *arg0, func_800BB368_out *arg1) {
    D_801E847C_Struct *scratch = D_801E847C;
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
INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A49C0);
#endif

#ifdef NON_MATCHING
s32 func_801A4A48(func_800BB1B4_arg1 *arg0, u32 *arg1, s32 arg2, s32 arg3) {
    func_801A4A48_view *view = (func_801A4A48_view *)D_801E847C;
    func_800BB368_out *verts[4];
    func_801A5874_triangle *triangle;
    func_801A5874_quad *quad;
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
    bothSides = D_801E8498->unkDE;
    view->unkE0 = arg1;
    view->unkFC = bothSides;
    view->unkE4 = arg0->unk04;
    view->unkE8 = (D_801E8498->unkCC & FUNC_801A17B8_MASK_2FFFFFF) | 0x24000000;
    view->unkD0 = arg0->unk08;
    view->unkD2 = arg0->unk0A;
    view = (func_801A4A48_view *)D_801E847C;
    poly3 = view->unkF4;
    triangle = view->unkF0;
    table = view->unkE0;
    count = view->unkD0;
    bothSides = view->unkFC;
    // Each loop runs at least once, as in the original.
    do {
        for (i = 0; i < 3; i++) {
            verts[i] = &view->unkE4[triangle->unk0[i] & FUNC_801A4A48_MASK_FFF];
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
    view->unkE8 = (view->unkE8 & FUNC_801A17B8_MASK_2FFFFFF) | 0x2C000000;
    quad = (func_801A5874_quad *)triangle;
    poly4 = (POLY_FT4 *)poly3;
    count = view->unkD2;
    do {
        for (i = 0; i < 4; i++) {
            verts[i] = &view->unkE4[quad->unk0[i] & FUNC_801A4A48_MASK_FFF];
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
INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A4A48);
#endif

s32 func_801A4D7C(EffectMesh *arg0, func_800BB1B4_arg1 *arg1, u32 *arg2, s32 arg3, s32 arg4) {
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
                func_801A49C0(data, points);
                data = (s16 *)D_801E847C->unkF0.fields.unk8;
                points = (func_800BB368_out *)D_801E847C->unkF0.fields.unkC.word;
            }
            data = (s16 *)(((intrptr_t)data + 3) & ~3);
            arg1->unk08 = *data++;
            arg1->unk0A = *data;
            data += 5;
            arg1->unk0C = 0;
            arg1->unk0E = 0;
            arg1->unk00 = data;
            arg1->unk10 = -1;
            arg4 = func_801A4A48(arg1, arg2, arg3, arg4);
        }
    }
    return arg4;
}

s32 func_801A4F34(EffectMesh *arg0) {
    s32 total = 0;
    u32 *list;
    s16 *data;
    s32 count;
    s32 parts;
    s32 size;
    s32 i;
    s32 j;

    D_801E847C->unkF0.fields.unkC.word = 0;
    D_801E847C->unkF0.fields.unk8 = 0;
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
        D_801E847C->unkF0.fields.unkC.word += size;
        D_801E847C->unkF0.fields.unk8 += *data;
    }
    return total;
}

#ifdef NON_MATCHING
void func_801A4FFC(struct EffectAttachment *arg0, SVECTOR *arg1) {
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
    size = func_801A4F34(mesh);
    points = (SVECTOR *)D_801E8484->unk74.ptr + size;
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
            VECTOR *edge = (VECTOR *)&D_801E847C->unkD0.words[4];

            vertex0 = &points[prim[0] & FUNC_801A4FFC_MASK_FFF];
            vertex1 = &points[prim[1] & FUNC_801A4FFC_MASK_FFF];
            vertex2 = &points[prim[2] & FUNC_801A4FFC_MASK_FFF];
            edge->vx = vertex1->vx - vertex0->vx;
            edge->vy = vertex1->vy - vertex0->vy;
            edge->vz = vertex1->vz - vertex0->vz;
            D_801E847C->unkF0.vec.vx = vertex2->vx - vertex0->vx;
            D_801E847C->unkF0.vec.vy = vertex2->vy - vertex0->vy;
            D_801E847C->unkF0.vec.vz = vertex2->vz - vertex0->vz;
            OuterProduct12(edge, &D_801E847C->unkF0.vec, &D_801E847C->unkF0.vec);
            VectorNormalS(&D_801E847C->unkF0.vec, arg1++);
            prim += 8;
        }
        for (; quads > 0; quads--) {
            VECTOR *edge = (VECTOR *)&D_801E847C->unkD0.words[4];

            vertex0 = &points[prim[0] & FUNC_801A4FFC_MASK_FFF];
            vertex1 = &points[prim[1] & FUNC_801A4FFC_MASK_FFF];
            vertex2 = &points[prim[2] & FUNC_801A4FFC_MASK_FFF];
            edge->vx = vertex1->vx - vertex0->vx;
            edge->vy = vertex1->vy - vertex0->vy;
            edge->vz = vertex1->vz - vertex0->vz;
            D_801E847C->unkF0.vec.vx = vertex2->vx - vertex0->vx;
            D_801E847C->unkF0.vec.vy = vertex2->vy - vertex0->vy;
            D_801E847C->unkF0.vec.vz = vertex2->vz - vertex0->vz;
            OuterProduct12(edge, &D_801E847C->unkF0.vec, &D_801E847C->unkF0.vec);
            VectorNormalS(&D_801E847C->unkF0.vec, arg1++);
            prim += 10;
        }
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A4FFC);
#endif

D_801E8498_Struct_UnkBC_Struct *func_801A5378(s32 arg0) {
    s32 *data = func_801A16FC(arg0 & 0xFF);
    D_801E8498_Struct_UnkBC_Struct *block = func_801A1604(sizeof(D_801E8498_Struct_UnkBC_Struct));
    D_801E8498_Struct_UnkBC_Struct_Unk10 *attach = &block->unk10;
    EffectMesh *mesh = &block->unk30;
    struct EffectAttachment_unk00C *state;
    D_801E8498_Struct_UnkBC_Struct_Unk40 *entry;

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

D_801E8498_Struct_UnkBC_Struct *func_801A5450(BattleEffectSlot *arg0) {
    D_801E8498_Struct_UnkBC_Struct *block = func_801A1604(sizeof(D_801E8498_Struct_UnkBC_Struct));
    D_801E8498_Struct_UnkBC_Struct_Unk40 *entry;
    struct EffectAttachment_unk00C *state;

    block->unkC = arg0;
    // The match needs this address taken before the call.
    state = &block->unk20;
    func_801A5610(block);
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
s32 func_801A54E0(D_801E8498_Struct_UnkBC_Struct *arg0) {
    struct EffectAttachment *attach = (struct EffectAttachment *)&arg0->unk10;
    struct EffectAttachment_unk00C *state = &arg0->unk20;

    if (D_801E8480->unk45 == 0 && !(arg0->unk2 & D_801E8498_STRUCT_UNKBC_UNK2_FLAG_1) &&
        (arg0->unk0 == 0 || !(arg0->unk2 & D_801E8498_STRUCT_UNKBC_UNK2_FLAG_2))) {
        if (arg0->unk0 != 0) {
            if (func_800BCA3C(attach, state) == 1) {
                func_800BCF6C(attach, state, arg0->unk8.bytes[1]);
            }
            arg0->unk0++;
        }
    } else {
        func_800BC420(attach);
    }
    func_800BD1B4(attach, (MATRIX *)&D_801E847C->unkD0.words[4]);
    if (arg0->unk0 == 0) {
        arg0->unk0++;
    }
}

void func_801A55C4(D_801E8498_Struct_UnkBC_Struct *arg0) {
    func_801A336C();
    arg0->unk2 &= ~D_801E8498_STRUCT_UNKBC_UNK2_FLAG_2;
    func_801A54E0(arg0);
    arg0->unk2 |= D_801E8498_STRUCT_UNKBC_UNK2_FLAG_2;
}

void func_801A5610(D_801E8498_Struct_UnkBC_Struct *arg0) {
    BattleEffectSlot *slot = arg0->unkC;

    memcpy(&arg0->unk10, &slot->unk060, sizeof(arg0->unk10));
    arg0->unk30 = *slot->unk060.mesh;
}

void func_801A5660(void) {
    D_801E8498->unkB8[1].unkBCPtr = func_801A5378(D_801E849C[1]);
    func_801A1188(3);
    D_801E849C += 2;
}

void func_801A56B8(void) {
    s16 *args = D_801E849C;
    s32 flags = args[1];
    D_801E8498_Struct_UnkBC_Struct *entry = D_801E8498->unkB8[1].unkBCPtr;

    switch (D_801E8480->unk4A >> 12) {
    case 1:
        entry->unk7C = &args[1];
        D_801E849C += 3;
        entry->unk2 |= D_801E8498_STRUCT_UNKBC_UNK2_FLAG_4;
        break;
    case 8:
        D_801E849C += 2;
        entry->unk2 |= flags;
        break;
    case 0:
        D_801E849C += 2;
        flags = ~flags; // The match needs this as its own statement; written inline, the registers differ.
        entry->unk2 &= flags;
        break;
    }
}

void func_801A5760(void) {
    func_801A55C4(D_801E8498->unkB8[1].unkBCPtr);
    D_801E849C++;
}

void func_801A579C(void) {
}

void func_801A57A4(void) {
    D_801E8498_Struct_UnkBC_Struct *entry;
    func_800BB1B4_arg1 *arg;
    EffectMesh *mesh;
    u32 *ot;

    func_801A336C();
    func_801A54E0(D_801E8498->unkB8[1].unkBCPtr);
    entry = D_801E8498->unkB8[1].unkBCPtr;
    mesh = &entry->unk30;
    arg = &entry->unk40.arg;
    arg->unk04 = D_801E8484->unk74.structPtr;
    ot = D_801E8480->unk4C;
    D_801E8484->unk7C = func_800BB1B4(mesh, arg, ot, 4, D_801E8484->unk7C);
}

void func_801A582C(void) {
}

void func_801A5834(void) {
    D_801E849C += 4;
}

void func_801A584C(void) {
}

void func_801A5854(void) {
}

void func_801A585C(void) {
}

void func_801A5864(void) {
}

void func_801A586C(void) {
}

static void func_801A5874(D_801E8498_Struct_UnkBC_Struct *arg0, s16 *arg1, s32 arg2) {
    s32 count;
    u8 *colours;
    func_800BB1B4_arg1 *mesh;
    func_801A5874_quad *quad;
    func_800BB368_out *vertices;
    func_801A5874_triangle *triangle;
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
    triangle = (func_801A5874_triangle *)mesh->unk00;
    count = mesh->unk08;
    vertices = mesh->unk04;
    poly3 = (POLY_GT3 *)D_801E8484->unk7C;
    colours = D_801E8484->unk74.ptr + index0 * sizeof(s16);
    // The match needs both loops to count down.
    for (; count > 0; count--) {
        // The indices are turned into byte offsets into the vertices, and later into the colours.
        index0 = (triangle->unk0[0] & FUNC_801A5874_MASK_FFF) * sizeof(*vertices);
        index1 = (triangle->unk0[1] & FUNC_801A5874_MASK_FFF) * sizeof(*vertices);
        index2 = (triangle->unk0[2] & FUNC_801A5874_MASK_FFF) * sizeof(*vertices);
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
            AddPrim(GET_OFFSET(u32, D_801E8480->unk4C, depth), poly3);
            poly3++;
        }
        triangle++;
    }
    count = mesh->unk0A;
    poly4 = (POLY_GT4 *)poly3;
    quad = (func_801A5874_quad *)triangle;
    for (; count > 0; count--) {
        index0 = (quad->unk0[0] & FUNC_801A5874_MASK_FFF) * sizeof(*vertices);
        index1 = (quad->unk0[1] & FUNC_801A5874_MASK_FFF) * sizeof(*vertices);
        index2 = (quad->unk0[2] & FUNC_801A5874_MASK_FFF) * sizeof(*vertices);
        index3 = (quad->unk0[3] & FUNC_801A5874_MASK_FFF) * sizeof(*vertices);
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
            AddPrim(GET_OFFSET(u32, D_801E8480->unk4C, depth), poly4);
            poly4++;
        }
        quad++;
    }
    D_801E8484->unk7C = (s32)poly4;
}

void func_801A5D14(void) {
}

void func_801A5D1C(void) {
}

void func_801A5D24(void) {
}

void func_801A5D2C(void) {
}

void func_801A5D34(void) {
}

void func_801A5D3C(void) {
}

#ifdef NON_MATCHING
void func_801A5D44(s32 arg0, u32 *arg1) {
    if (arg0 < FUNC_801A5D44_COUNT) {
        addPrim(&D_801E8480->unk4C[arg0], arg1);
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A5D44);
#endif

void func_801A5DA8(void) {
    func_801A7348_entry *entry;
    D_801E8498_Struct_UnkC0_Struct *pool;
    D_801E8498_Struct_UnkC0_Struct *current;
    D_801E8498_Struct_UnkBC_Struct *block;
    D_801E847C_Struct_Unk8C *record;
    D_801E8498_Struct_UnkC0_Struct_Unk20 *particle;
    struct EffectAttachment *attach;
    s8 *data; // the match needs one local for everything allocated and for the flags read
    s32 size;
    s32 i;
    s32 count;

    if (D_801E8498->unkB8[1].word == 0) {
        entry = (func_801A7348_entry *)D_801E8498->unkB8[0].ptr;
        D_801E8498->unkB8[1].unkBCPtr = func_801A5450(D_801E848C->unk60[D_801E8498->unk18.bytes[3]]);
        size = entry->unkA;
        pool = func_801A1604(size * sizeof(D_801E8498_Struct_UnkC0_Struct_Unk20) + sizeof(D_801E8498_Struct_UnkC0_Struct));
        D_801E8498->unkB8[2].unkC0Ptr = pool;
        pool->unk0 = 0;
        pool->unk2 = size - 1;
        pool->unk6 = 0;
        pool->unk8 = GET_OFFSET(s32, entry, entry->unk0);
        pool->unkC = GET_OFFSET(s32, entry, entry->unk2);
        pool->unk10 = GET_OFFSET(s16, entry, entry->unk4);
        if (entry->unk2E != 0) {
            pool->unk1C = 0;
            i = entry->unk2E;
            record = func_801A1604(i * sizeof(D_801E847C_Struct_Unk8C));
            D_801E8498->unkA0 = (s16 *)record;
            // The match needs the loops below to count down.
            for (; i > 0; i--) {
                record->unk18 = 0;
                record++;
            }
        }
        block = D_801E8498->unkB8[1].unkBCPtr;
        func_801A4F34(&block->unk30);
        size = D_801E847C->unkF0.vec.pad + D_801E847C->unkF0.vec.vz;
        pool->unk4 = size;
        size = (size + 4) & ~3;
        data = func_801A1604(size);
        D_801E8498->unkB8[3].ptr = (s16 *)data;
        for (i = 0; i < size; i += sizeof(s32)) {
            *(s32 *)&data[i] = 0;
        }
        for (i = pool->unk2 + 1, particle = pool->unk20; i > 0; i--) {
            particle->unk0 = NULL;
            particle++;
        }
        if (entry->unk8 == 5) {
            pool->unk18 = func_801A1604(pool->unk4 * sizeof(D_801E8498_Struct_UnkC0_Struct_Unk18));
            func_801A7714((struct EffectAttachment *)&block->unk10, pool->unk18);
        }
        if (D_801E8498->unkE1 != 0) {
            data = func_801A1604(pool->unk4 * sizeof(SVECTOR));
            attach = (struct EffectAttachment *)&block->unk10;
            pool->unk14 = (SVECTOR *)data;
            func_801A4FFC(attach, (SVECTOR *)data);
        } else {
            pool->unk14 = NULL;
        }
        D_801E848C->unk60[D_801E8498->unk18.bytes[3]]->flags |= BATTLE_SLOT_FLAG_UNK04;
    }
    D_801E847C->unk90.words.unk0 = (s32 *)D_801E8498->unkB8[0].ptr;
    D_801E847C->unk80.structPtr = D_801E8498->unkB8[1].unkBCPtr;
    current = D_801E8498->unkB8[2].unkC0Ptr;
    D_801E847C->unk84.structPtr = current;
    D_801E847C->unk88 = (s8 *)D_801E8498->unkB8[3].ptr;
    D_801E847C->unk8C = (D_801E847C_Struct_Unk8C *)D_801E8498->unkA0;
    pool = current;
    D_801E847C->unk48.wordPtr = pool->unk8;
    D_801E847C->unk4C.wordPtr = pool->unkC;
    func_801A5610(D_801E8498->unkB8[1].unkBCPtr);
    block = D_801E847C->unk80.structPtr;
    attach = (struct EffectAttachment *)&block->unk10;
    func_800BC420(attach);
    if (D_801E8480->unk45 == 0) {
        entry = (func_801A7348_entry *)D_801E847C->unk90.words.unk0;
        D_801E847C->unk50 = entry->unk8;
        D_801E847C->unk54 = D_801E8498->unk94.vx;
        D_801E847C->unk58 = D_801E8498->unk94.vz;
        D_801E847C->unk5C = 0;
        size = D_801E8498->unk94.vz;
        pool = D_801E847C->unk84.structPtr;
        if (size != 0) {
            i = pool->unk4;
            data = D_801E847C->unk88;
            for (count = 0; i > 0; i--) {
                if (*data == 0) {
                    count++;
                }
                data++;
            }
            size = count / (size + 1);
            if (size == 0) {
                size = 1;
            }
        } else {
            size = 0x7FFF;
        }
        D_801E847C->unk40 = D_801E847C->unk44.word = size;
        D_801E847C->unkF0.fields.unk0.word = D_801E8498->unk94.vy;
        func_801A6240();
        func_801A7AEC();
    }
    block = D_801E847C->unk80.structPtr;
    attach = (struct EffectAttachment *)&block->unk10;
    func_801A360C();
    func_800BD1B4(attach, (MATRIX *)&D_801E847C->unkD0.words[4]);
    block->unk40.arg.unk04 = D_801E8484->unk74.structPtr;
    func_801A8104();
    func_801A7DD8();
    block->unk0++;
}

s32 func_801A61F8(s16 *arg0) {
    D_801E8498_Struct_UnkC0_Struct *entry;

    D_801E8498->unkB8[0].ptr = arg0;
    entry = D_801E8498->unkB8[2].unkC0Ptr;
    entry->unk8 = GET_OFFSET(s32, arg0, arg0[0]);
    entry->unkC = GET_OFFSET(s32, arg0, arg0[1]);
    entry->unk10 = GET_OFFSET(s16, arg0, arg0[2]);
    return 0x4C;
}

void func_801A6240(void) {
    EffectJoint *joints;
    s32 *parts;
    s32 i;
    s32 partCount;
    s32 count;
    D_801E8498_Struct_UnkC0_Struct *pool;
    D_801E8498_Struct_UnkC0_Struct_Unk18 *angles;
    EffectMesh *mesh;
    s8 *flags;
    D_801E8498_Struct_UnkC0_Struct_Unk20 *particle;
    s16 *stream;
    s16 *source2;
    SVECTOR *vertices;
    SVECTOR *source;
    MATRIX *matrix;
    u16 *face;
    s32 total;
    s32 coord;
    s32 used;
    s32 limit;
    s32 j;

    flags = D_801E847C->unk88;
    pool = D_801E847C->unk84.structPtr;
    D_801E847C->unkD0.words[5] = D_801E847C->unkF0.fields.unk0.word;
    angles = pool->unk18;
    mesh = &D_801E847C->unk80.structPtr->unk30;
    parts = (s32 *)mesh->parts;
    joints = mesh->skeleton->joints;
    partCount = *parts++;
    for (i = 0; i < partCount; i++) {
        stream = (s16 *)((u8 *)mesh->parts + *parts++);
        count = *stream++;
        vertices = D_801E8484->unk74.svPtr;
        source = &D_801E847C->unkF0.sv;
        for (j = 0; j < count; j++) {
            matrix = &joints[*stream++].mtx;
            SetRotMatrix(matrix);
            SetTransMatrix(matrix);
            total = *stream++;
            // The match needs the loops below to count down.
            for (source2 = stream; total > 0; total--) {
                coord = source2[0];
                source->vx = coord;
                coord = source2[1];
                source->vy = coord;
                coord = source2[2];
                source->vz = coord;
                RotTransSV(source, vertices, &((func_801A7714_view *)&D_801E847C)->unk0->unkF0.vec.pad);
                vertices++;
                source2 += 3;
            }
            stream = source2;
        }
        stream = (s16 *)(((u32)stream + 3) & ~3);
        D_801E847C->unkD0.words[6] = *stream++;
        D_801E847C->unkD0.words[7] = *stream;
        stream += 5;
        face = (u16 *)stream;
        switch (D_801E847C->unk50) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 6:
            pool = D_801E847C->unk84.structPtr;
            limit = D_801E847C->unkD0.words[5] * 3;
            D_801E847C->unkD0.words[4] = pool->unk2 + 1;
            used = pool->unk6;
            particle = pool->unk20;
            for (total = D_801E847C->unkD0.words[6]; total > 0; total--) {
                if (*flags == 0) {
                    if (func_801A6BCC(face) < limit) {
                        if (used >= D_801E847C->unkD0.words[4]) {
                            goto done;
                        }
                        while (particle->unk0 != NULL) {
                            particle++;
                        }
                        func_801A6C8C(particle, face, flags);
                        particle++;
                        used++;
                    } else {
                        if (used >= D_801E847C->unkD0.words[4]) {
                            goto done;
                        }
                        while (particle->unk0 != NULL) {
                            particle++;
                        }
                        if (func_801A7348(particle, face, flags, 0) == 1) {
                            particle++;
                            used++;
                        }
                    }
                }
                flags++;
                face += 8;
            }
            pool->unk6 = used;
            // The match needs this written as a sum; a multiplication by 4 swaps two registers.
            limit = D_801E847C->unkD0.words[5] * 3 + D_801E847C->unkD0.words[5];
            for (total = D_801E847C->unkD0.words[7]; total > 0; total--) {
                if (*flags == 0) {
                    if (func_801A6C20(face) < limit) {
                        if (used >= D_801E847C->unkD0.words[4]) {
                            goto done;
                        }
                        while (particle->unk0 != NULL) {
                            particle++;
                        }
                        func_801A6F40(particle, face, flags);
                        particle++;
                        used++;
                    } else {
                        if (used >= D_801E847C->unkD0.words[4]) {
                            goto done;
                        }
                        while (particle->unk0 != NULL) {
                            particle++;
                        }
                        if (func_801A7348(particle, face, flags, 1) == 1) {
                            particle++;
                            used++;
                        }
                    }
                }
                flags++;
                face += 10;
            }
            pool->unk6 = used;
            break;
        case 5:
            limit = D_801E8498->unk94.vy;
            pool = D_801E847C->unk84.structPtr;
            D_801E847C->unkD0.words[4] = pool->unk2 + 1;
            used = pool->unk6;
            particle = pool->unk20;
            for (total = D_801E847C->unkD0.words[6]; total > 0; total--) {
                if (*flags == 0) {
                    if (angles->unk2 > limit) {
                        if (used >= D_801E847C->unkD0.words[4]) {
                            goto done;
                        }
                        while (particle->unk0 != NULL) {
                            particle++;
                        }
                        func_801A6C8C(particle, face, flags);
                        particle++;
                        used++;
                    } else {
                        if (used >= D_801E847C->unkD0.words[4]) {
                            goto done;
                        }
                        while (particle->unk0 != NULL) {
                            particle++;
                        }
                        if (func_801A7348(particle, face, flags, 0) == 1) {
                            particle++;
                            used++;
                        }
                    }
                }
                angles++;
                flags++;
                face += 8;
            }
            pool->unk6 = used;
            for (total = D_801E847C->unkD0.words[7]; total > 0; total--) {
                if (*flags == 0) {
                    if (angles->unk2 > limit) {
                        if (used >= D_801E847C->unkD0.words[4]) {
                            goto done;
                        }
                        while (particle->unk0 != NULL) {
                            particle++;
                        }
                        func_801A6F40(particle, face, flags);
                        particle++;
                        used++;
                    } else {
                        if (used >= D_801E847C->unkD0.words[4]) {
                            goto done;
                        }
                        while (particle->unk0 != NULL) {
                            particle++;
                        }
                        if (func_801A7348(particle, face, flags, 1) == 1) {
                            particle++;
                            used++;
                        }
                    }
                }
                angles++;
                flags++;
                face += 10;
            }
            pool->unk6 = used;
            break;
        case 7:
            pool = D_801E847C->unk84.structPtr;
            limit = D_801E847C->unkD0.words[5] * 3;
            D_801E847C->unkD0.words[4] = pool->unk2 + 1;
            used = pool->unk6;
            particle = pool->unk20;
            for (total = D_801E847C->unkD0.words[6]; total > 0; total--) {
                if (*flags == 0) {
                    if (func_801A6BCC(face) > limit) {
                        if (used >= D_801E847C->unkD0.words[4]) {
                            goto done;
                        }
                        while (particle->unk0 != NULL) {
                            particle++;
                        }
                        func_801A6C8C(particle, face, flags);
                        particle++;
                        used++;
                    } else {
                        if (used >= D_801E847C->unkD0.words[4]) {
                            goto done;
                        }
                        while (particle->unk0 != NULL) {
                            particle++;
                        }
                        if (func_801A7348(particle, face, flags, 0) == 1) {
                            particle++;
                            used++;
                        }
                    }
                }
                flags++;
                face += 8;
            }
            pool->unk6 = used;
            limit = D_801E847C->unkD0.words[5] * 3 + D_801E847C->unkD0.words[5];
            for (total = D_801E847C->unkD0.words[7]; total > 0; total--) {
                if (*flags == 0) {
                    if (func_801A6C20(face) > limit) {
                        if (used >= D_801E847C->unkD0.words[4]) {
                            goto done;
                        }
                        while (particle->unk0 != NULL) {
                            particle++;
                        }
                        func_801A6F40(particle, face, flags);
                        particle++;
                        used++;
                    } else {
                        if (used >= D_801E847C->unkD0.words[4]) {
                            goto done;
                        }
                        while (particle->unk0 != NULL) {
                            particle++;
                        }
                        if (func_801A7348(particle, face, flags, 1) == 1) {
                            particle++;
                            used++;
                        }
                    }
                }
                flags++;
                face += 10;
            }
            pool->unk6 = used;
            break;
        case 4:
            break;
        }
    }
done:
    pool->unk6 = used;
}

static s32 func_801A6BCC(u16 *arg0) {
    SVECTOR *vertices = D_801E8484->unk74.svPtr;
    SVECTOR *vertex0;
    SVECTOR *vertex1;
    SVECTOR *vertex2;
    s32 sum;

    vertex0 = &vertices[arg0[0] & FUNC_801A6BCC_MASK_FFF];
    sum = vertex0->vy;
    vertex1 = &vertices[arg0[1] & FUNC_801A6BCC_MASK_FFF];
    sum += vertex1->vy;
    vertex2 = &vertices[arg0[2] & FUNC_801A6BCC_MASK_FFF];
    sum += vertex2->vy;
    return sum;
}

static s32 func_801A6C20(u16 *arg0) {
    SVECTOR *vertices = D_801E8484->unk74.svPtr;
    SVECTOR *vertex0;
    SVECTOR *vertex1;
    SVECTOR *vertex2;
    SVECTOR *vertex3;
    s32 sum;

    vertex0 = &vertices[arg0[0] & FUNC_801A6BCC_MASK_FFF];
    sum = vertex0->vy;
    vertex1 = &vertices[arg0[1] & FUNC_801A6BCC_MASK_FFF];
    sum += vertex1->vy;
    vertex2 = &vertices[arg0[2] & FUNC_801A6BCC_MASK_FFF];
    sum += vertex2->vy;
    vertex3 = &vertices[arg0[3] & FUNC_801A6BCC_MASK_FFF];
    sum += vertex3->vy;
    return sum;
}

void func_801A6C8C(D_801E8498_Struct_UnkC0_Struct_Unk20 *arg0, u16 *arg1, s8 *arg2) {
    func_801A7348_entry *entry = (func_801A7348_entry *)D_801E847C->unk90.words.unk0;
    func_801A6C8C_scratch *scratch;
    SVECTOR *vertices;
    SVECTOR *vertex;
    s32 center;
    s32 value; // the match needs the 16-bit fields set through a 32-bit local
    s32 count;

    arg0->unk26 = 0;
    arg0->unk0 = arg1;
    *arg2 = 1;
    center = arg2 - D_801E847C->unk88;
    arg0->unk30 = center;
    arg0->unk2E = entry->unkC;
    func_801A7274(entry, arg0);
    vertices = D_801E8484->unk74.svPtr;
    scratch = (func_801A6C8C_scratch *)D_801E847C;
    vertex = &vertices[arg1[0] & FUNC_801A6BCC_MASK_FFF];
    scratch->unkC0[0].vx = vertex->vx;
    scratch->unkC0[0].vy = vertex->vy;
    scratch->unkC0[0].vz = vertex->vz;
    vertex = &vertices[arg1[1] & FUNC_801A6BCC_MASK_FFF];
    scratch->unkC0[1].vx = vertex->vx;
    scratch->unkC0[1].vy = vertex->vy;
    scratch->unkC0[1].vz = vertex->vz;
    vertex = &vertices[arg1[2] & FUNC_801A6BCC_MASK_FFF];
    scratch->unkC0[2].vx = vertex->vx;
    scratch->unkC0[2].vy = vertex->vy;
    scratch->unkC0[2].vz = vertex->vz;
    center = (scratch->unkC0[0].vx + scratch->unkC0[1].vx + scratch->unkC0[2].vx) / 3;
    arg0->unk4 = center << 8;
    value = scratch->unkC0[0].vx - center;
    arg0->unk10 = value;
    value = scratch->unkC0[1].vx - center;
    arg0->unk18 = value;
    value = scratch->unkC0[2].vx - center;
    arg0->unk20 = value;
    center = (scratch->unkC0[0].vy + scratch->unkC0[1].vy + scratch->unkC0[2].vy) / 3;
    arg0->unk8 = center << 8;
    value = scratch->unkC0[0].vy - center;
    arg0->unk12 = value;
    value = scratch->unkC0[1].vy - center;
    arg0->unk1A = value;
    value = scratch->unkC0[2].vy - center;
    arg0->unk22 = value;
    center = (scratch->unkC0[0].vz + scratch->unkC0[1].vz + scratch->unkC0[2].vz) / 3;
    arg0->unkC = center << 8;
    value = scratch->unkC0[0].vz - center;
    arg0->unk14 = value;
    value = scratch->unkC0[1].vz - center;
    arg0->unk1C = value;
    value = scratch->unkC0[2].vz - center;
    arg0->unk24 = value;
    arg0->unk32 = func_801A2194(0, 0, arg0->unk4 >> 8, arg0->unkC >> 8);
    arg0->unk36 = D_801E847C->unkF0.fields.unkC.word;
    arg0->unk34 = entry->unk2A + func_801A1674(entry->unk2C);
    // The match needs the loop to count down.
    for (count = entry->unk30; count > 0; count--) {
        func_801A73FC(arg0);
    }
    func_801A75BC(arg0);
}

void func_801A6F40(D_801E8498_Struct_UnkC0_Struct_Unk20 *arg0, u16 *arg1, s8 *arg2) {
    func_801A7348_entry *entry = (func_801A7348_entry *)D_801E847C->unk90.words.unk0;
    func_801A6C8C_scratch *scratch;
    SVECTOR *vertices;
    func_801A6F40_value shared;
    s32 value; // the match needs the 16-bit fields set through a 32-bit local
    s32 count;

    arg0->unk26 = 1;
    arg0->unk0 = arg1;
    *arg2 = 1;
    shared.word = arg2 - D_801E847C->unk88;
    arg0->unk30 = shared.word;
    arg0->unk2E = entry->unkC;
    func_801A7274(entry, arg0);
    vertices = D_801E8484->unk74.svPtr;
    scratch = (func_801A6C8C_scratch *)D_801E847C;
    shared.word = (arg1[0] & FUNC_801A6BCC_MASK_FFF) * sizeof(SVECTOR);
    shared.vertex = (SVECTOR *)((intrptr_t)vertices + shared.word);
    scratch->unkC0[0].vx = shared.vertex->vx;
    scratch->unkC0[0].vy = shared.vertex->vy;
    scratch->unkC0[0].vz = shared.vertex->vz;
    shared.word = (arg1[1] & FUNC_801A6BCC_MASK_FFF) * sizeof(SVECTOR);
    shared.vertex = (SVECTOR *)((intrptr_t)vertices + shared.word);
    scratch->unkC0[1].vx = shared.vertex->vx;
    scratch->unkC0[1].vy = shared.vertex->vy;
    scratch->unkC0[1].vz = shared.vertex->vz;
    shared.word = (arg1[2] & FUNC_801A6BCC_MASK_FFF) * sizeof(SVECTOR);
    shared.vertex = (SVECTOR *)((intrptr_t)vertices + shared.word);
    scratch->unkC0[2].vx = shared.vertex->vx;
    scratch->unkC0[2].vy = shared.vertex->vy;
    scratch->unkC0[2].vz = shared.vertex->vz;
    shared.word = (arg1[3] & FUNC_801A6BCC_MASK_FFF) * sizeof(SVECTOR);
    shared.vertex = (SVECTOR *)((intrptr_t)vertices + shared.word);
    scratch->unkC0[3].vx = shared.vertex->vx;
    scratch->unkC0[3].vy = shared.vertex->vy;
    scratch->unkC0[3].vz = shared.vertex->vz;
    shared.word = (scratch->unkC0[0].vx + scratch->unkC0[1].vx + scratch->unkC0[2].vx + scratch->unkC0[3].vx) / 4;
    arg0->unk4 = shared.word << 8;
    value = scratch->unkC0[0].vx - shared.word;
    arg0->unk10 = value;
    value = scratch->unkC0[1].vx - shared.word;
    arg0->unk18 = value;
    value = scratch->unkC0[2].vx - shared.word;
    arg0->unk20 = value;
    value = scratch->unkC0[3].vx - shared.word;
    arg0->unk28 = value;
    shared.word = (scratch->unkC0[0].vy + scratch->unkC0[1].vy + scratch->unkC0[2].vy + scratch->unkC0[3].vy) / 4;
    arg0->unk8 = shared.word << 8;
    value = scratch->unkC0[0].vy - shared.word;
    arg0->unk12 = value;
    value = scratch->unkC0[1].vy - shared.word;
    arg0->unk1A = value;
    value = scratch->unkC0[2].vy - shared.word;
    arg0->unk22 = value;
    value = scratch->unkC0[3].vy - shared.word;
    arg0->unk2A = value;
    shared.word = (scratch->unkC0[0].vz + scratch->unkC0[1].vz + scratch->unkC0[2].vz + scratch->unkC0[3].vz) / 4;
    arg0->unkC = shared.word << 8;
    value = scratch->unkC0[0].vz - shared.word;
    arg0->unk14 = value;
    value = scratch->unkC0[1].vz - shared.word;
    arg0->unk1C = value;
    value = scratch->unkC0[2].vz - shared.word;
    arg0->unk24 = value;
    value = scratch->unkC0[3].vz - shared.word;
    arg0->unk2C = value;
    arg0->unk32 = func_801A2194(0, 0, arg0->unk4 >> 8, arg0->unkC >> 8);
    arg0->unk36 = D_801E847C->unkF0.fields.unkC.word;
    arg0->unk34 = entry->unk2A + func_801A1674(entry->unk2C);
    // The match needs the loop to count down.
    for (count = entry->unk30; count > 0; count--) {
        func_801A73FC(arg0);
    }
    func_801A75BC(arg0);
}

void func_801A7274(func_801A7348_entry *arg0, D_801E8498_Struct_UnkC0_Struct_Unk20 *arg1) {
    arg1->unk3C = arg0->unk12 + func_801A1674(arg0->unk14);
    arg1->unk3E = arg0->unk16 + func_801A1674(arg0->unk18);
    arg1->unk16 = arg0->unk1A + func_801A1674(arg0->unk1C);
    arg1->unk1E = arg0->unk1E + func_801A1674(arg0->unk20);
    arg1->unk40 = arg0->unk22 + func_801A1674(arg0->unk24);
    arg1->unk42 = arg0->unk26 + func_801A1674(arg0->unk28);
}

s32 func_801A7348(D_801E8498_Struct_UnkC0_Struct_Unk20 *arg0, u16 *arg1, s8 *arg2, s32 arg3) {
    func_801A7348_entry *entry = (func_801A7348_entry *)D_801E847C->unk90.words.unk0;
    s32 result = 0;
    s32 count;

    if (entry->unk2E != 0 && --D_801E847C->unk44.word <= 0) {
        result = 1;
        D_801E847C->unk44.word = D_801E847C->unk40;
        if (arg3 == 0) {
            func_801A6C8C(arg0, arg1, arg2);
        } else {
            func_801A6F40(arg0, arg1, arg2);
        }
        for (count = entry->unk30; count > 0; count--) {
            func_801A73FC(arg0);
        }
    }
    return result;
}

void func_801A73FC(D_801E8498_Struct_UnkC0_Struct_Unk20 *arg0) {
    func_801A7348_entry *entry = (func_801A7348_entry *)D_801E847C->unk90.words.unk0;
    D_801E847C_Struct_Unk8C *record;
    s32 value; // the match needs one local for both the counter and the x distance
    s32 index;
    s32 angle;
    s32 distance;

    value = D_801E847C->unk84.structPtr->unk1C;
    D_801E847C->unk84.structPtr->unk1C = value + 1;
    index = value % entry->unk2E;
    // The match needs the byte offset added first; indexing unk8C swaps the operands.
    record = GET_OFFSET(D_801E847C_Struct_Unk8C, D_801E847C->unk8C, index * sizeof(D_801E847C_Struct_Unk8C));
    record->unk18 = 1;
    record->unk19 = entry->unk32;
    record->unk0 = arg0->unk4;
    record->unk4 = arg0->unk8;
    record->unk8 = arg0->unkC;
    record->unkC = entry->unk34 + func_801A1674(entry->unk36);
    record->unkE = entry->unk38 + func_801A1674(entry->unk3A);
    record->unk10 = entry->unk3C + func_801A1674(entry->unk3E);
    record->unk12 = entry->unk40 + func_801A1674(entry->unk42);
    record->unk14 = entry->unk44 + func_801A1674(entry->unk46);
    record->unk16 = entry->unk48 + func_801A1674(entry->unk4A);
    if (entry->unk8 == 6) {
        value = record->unk0 >> 8;
        angle = func_801A2194(0, 0, value, record->unk8 >> 8);
        distance = D_801E847C->unkF0.fields.unkC.word;
        record->unk8 = angle << 4;
        record->unk0 = distance << 8;
    }
}

static void func_801A75BC(D_801E8498_Struct_UnkC0_Struct_Unk20 *arg0) {
    func_801A7348_entry *entry = (func_801A7348_entry *)D_801E847C->unk90.words.unk0;
    D_801E8498_Struct_UnkC0_Struct *pool = D_801E847C->unk84.structPtr;
    s32 index = entry->unkE;
    D_801E8498_Struct *target;
    D_801E8498_Struct_UnkB8_Struct *block;
    D_801E847C_Struct_Unk44 *slot;
    D_801E847C_Struct_Unk44_Words *words;
    s32 step;
    s32 i;

    if (index != 0 && func_801A16CC(0x100) <= entry->unk10) {
        target = func_801A11DC(index);
        block = target->unkB8[0].structPtr;
        i = block->unk2;
        step = i + 1;
        i = i % block->unk0;
        block->unk8 = 1;
        block->unk2 = step;
        slot = GET_OFFSET(D_801E8498_Struct_UnkB8_Struct, block, i * sizeof(D_801E847C_Struct_Unk44))->unk10;
        slot->unk0 = 1;
        slot->unk2 = 0;
        slot->unk4 = pool->unk10;
        slot->unk10.words.unk4.words[0] = arg0->unk4;
        slot->unk10.words.unk4.words[1] = arg0->unk8;
        slot->unk10.words.unk4.words[2] = arg0->unkC;
        words = &slot->unk10.wordArrays.unk10;
        for (i = 0; i < 16; i += 4) {
            *(s32 *)&words->bytes[i] = 0;
        }
        slot->unk40 = target->unk8C.pad;
        slot->unk48 = target->unk94.pad;
        slot->unk38.word = target->unkCC & 0x2FFFFFF;
        slot->unk3C.word = 0;
        slot->unk37 = 1;
    }
}

void func_801A7714(struct EffectAttachment *arg0, D_801E8498_Struct_UnkC0_Struct_Unk18 *arg1) {
    EffectMesh *mesh;
    EffectJoint *joints;
    s32 partCount;
    s32 i;
    s32 *parts;
    s16 *stream;
    SVECTOR *vertices;
    SVECTOR *source;
    func_801A7714_value value;
    MATRIX *matrix;
    u16 *face;
    s32 count;
    s32 total;
    s32 coord;
    s32 z;
    s32 j;

    func_800BC420(arg0);
    func_801A21F8(arg0, 0xF1, 0x1000, &D_801E8FE8[0].mtx);
    D_801E847C->unkD0.sv.vx = D_801E847C->unkF0.vec.vx;
    D_801E847C->unkD0.sv.vy = D_801E847C->unkF0.vec.vy;
    D_801E847C->unkD0.sv.vz = D_801E847C->unkF0.vec.vz;
    mesh = arg0->mesh;
    parts = (s32 *)mesh->parts;
    joints = mesh->skeleton->joints;
    partCount = *parts++;
    for (i = 0; i < partCount; i++) {
        stream = (s16 *)((u8 *)mesh->parts + *parts++);
        count = *stream++;
        vertices = D_801E8484->unk74.svPtr;
        source = &D_801E847C->unkF0.sv;
        for (j = 0; j < count; j++) {
            matrix = &joints[*stream++].mtx;
            SetRotMatrix(matrix);
            SetTransMatrix(matrix);
            total = *stream++;
            // The match needs the loops below to count down.
            for (value.stream = stream; total > 0; total--) {
                coord = value.stream[0];
                source->vx = coord;
                coord = value.stream[1];
                source->vy = coord;
                coord = value.stream[2];
                source->vz = coord;
                RotTransSV(source, vertices, &((func_801A7714_view *)&D_801E847C)->unk0->unkF0.vec.pad);
                vertices++;
                value.stream += 3;
            }
            stream = value.stream;
        }
        stream = (s16 *)(((u32)stream + 3) & ~3);
        D_801E847C->unkD0.words[6] = *stream++;
        D_801E847C->unkD0.words[7] = *stream;
        stream += 5;
        func_80026CF0();
        face = (u16 *)stream;
        vertices = D_801E8484->unk74.svPtr;
        for (; D_801E847C->unkD0.words[6] > 0; D_801E847C->unkD0.words[6]--) {
            value.vertex = GET_OFFSET(SVECTOR, vertices, (face[0] & FUNC_801A6BCC_MASK_FFF) * sizeof(SVECTOR));
            total = value.vertex->vx;
            z = value.vertex->vz;
            value.vertex = GET_OFFSET(SVECTOR, vertices, (face[1] & FUNC_801A6BCC_MASK_FFF) * sizeof(SVECTOR));
            total += value.vertex->vx;
            z += value.vertex->vz;
            value.vertex = GET_OFFSET(SVECTOR, vertices, (face[2] & FUNC_801A6BCC_MASK_FFF) * sizeof(SVECTOR));
            total += value.vertex->vx;
            z += value.vertex->vz;
            arg1->unk0 = func_801A2194(D_801E847C->unkD0.sv.vx, D_801E847C->unkD0.sv.vz, total / 3, z / 3);
            arg1->unk2 = D_801E847C->unkF0.fields.unkC.word;
            arg1++;
            face += 8;
        }
        for (; D_801E847C->unkD0.words[7] > 0; D_801E847C->unkD0.words[7]--) {
            value.vertex = GET_OFFSET(SVECTOR, vertices, (face[0] & FUNC_801A6BCC_MASK_FFF) * sizeof(SVECTOR));
            total = value.vertex->vx;
            z = value.vertex->vz;
            value.vertex = GET_OFFSET(SVECTOR, vertices, (face[1] & FUNC_801A6BCC_MASK_FFF) * sizeof(SVECTOR));
            total += value.vertex->vx;
            z += value.vertex->vz;
            value.vertex = GET_OFFSET(SVECTOR, vertices, (face[2] & FUNC_801A6BCC_MASK_FFF) * sizeof(SVECTOR));
            total += value.vertex->vx;
            z += value.vertex->vz;
            value.vertex = GET_OFFSET(SVECTOR, vertices, (face[3] & FUNC_801A6BCC_MASK_FFF) * sizeof(SVECTOR));
            total += value.vertex->vx;
            z += value.vertex->vz;
            total /= 4;
            z /= 4;
            arg1->unk0 = func_801A2194(D_801E847C->unkD0.sv.vx, D_801E847C->unkD0.sv.vz, total, z);
            arg1->unk2 = D_801E847C->unkF0.fields.unkC.word;
            arg1++;
            face += 10;
        }
        stream = (s16 *)face;
    }
}

void func_801A7AEC(void) {
    D_801E8498_Struct_UnkC0_Struct *pool = D_801E8498->unkB8[2].unkC0Ptr;
    func_801A7348_entry *entry = (func_801A7348_entry *)D_801E8498->unkB8[0].ptr;
    D_801E8498_Struct_UnkC0_Struct_Unk20 *particle = pool->unk20;
    s32 count = pool->unk2 + 1;
    func_801A7AEC_value value;

    switch (entry->unk8) {
    case 0:
    case 5:
    case 6:
    case 7:
        // The match needs the loops below to count down.
        for (; count > 0; particle++, count--) {
            value.record = particle->unk0;
            if (value.record != NULL) {
                particle->unk16 += particle->unk1E;
                particle->unk8 += particle->unk16 << 4;
                particle->unk32 += particle->unk34;
                if (particle->unk2E-- <= 0) {
                    particle->unk0 = NULL;
                    pool->unk6--;
                    value.index = particle->unk30;
                    value.flag = GET_OFFSET(s8, D_801E847C->unk88, value.index);
                    *value.flag = -1;
                }
            }
        }
        break;
    case 1:
    case 3:
        for (; count > 0; particle++, count--) {
            value.record = particle->unk0;
            if (value.record != NULL) {
                particle->unk3C += particle->unk3E;
                particle->unk4 += particle->unk3C << 4;
                particle->unk40 += particle->unk42;
                particle->unkC += particle->unk40 << 4;
                particle->unk16 += particle->unk1E;
                particle->unk8 += particle->unk16 << 4;
                if (particle->unk8 > 0) {
                    particle->unk1E = 0;
                    particle->unk16 = 0;
                    particle->unk3E = 0;
                    particle->unk3C = 0;
                    particle->unk42 = 0;
                    particle->unk40 = 0;
                }
                if (particle->unk2E-- <= 0) {
                    particle->unk0 = NULL;
                    pool->unk6--;
                    value.index = particle->unk30;
                    value.flag = GET_OFFSET(s8, D_801E847C->unk88, value.index);
                    *value.flag = -1;
                }
            }
        }
        break;
    case 2:
        for (; count > 0; particle++, count--) {
            value.record = particle->unk0;
            if (value.record != NULL) {
                particle->unk3C += particle->unk3E;
                particle->unk4 += particle->unk3C << 4;
                particle->unk16 += particle->unk1E;
                particle->unk8 += particle->unk16 << 4;
                particle->unk40 += particle->unk42;
                particle->unkC += particle->unk40 << 4;
                if (particle->unk2E-- <= 0) {
                    particle->unk0 = NULL;
                    pool->unk6--;
                    value.index = particle->unk30;
                    value.flag = GET_OFFSET(s8, D_801E847C->unk88, value.index);
                    *value.flag = -1;
                }
            }
        }
        break;
    case 4:
        break;
    }
}

void func_801A7DD8(void) {
    func_801A7348_entry *entry = (func_801A7348_entry *)D_801E847C->unk90.words.unk0;
    D_801E847C_Struct_Unk8C *record = D_801E847C->unk8C;
    TILE_1 *tile = (TILE_1 *)D_801E8484->unkD8.ptr;
    D_801E847C_Struct *scratch;
    func_801A7DD8_source source;
    s32 angle; // also holds the colour and the depth, which the match needs
    s32 radius;
    s32 count;

    // The match needs the loop to count down.
    for (count = entry->unk2E; count > 0; record++, count--) {
        if (record->unk18 == 0) {
            continue;
        }
        switch (entry->unk8) {
        case 0:
        case 2:
        case 5:
        case 6:
        case 7:
            record->unk19--;
            if (record->unk19 < 0) {
                record->unk18 = 0;
                continue;
            }
            record->unkC += record->unkE;
            record->unk0 += (s16)record->unkC << 4;
            record->unk10 += record->unk12;
            record->unk4 += (s16)record->unk10 << 4;
            record->unk14 += record->unk16;
            record->unk8 += (s16)record->unk14 << 4;
            break;
        case 1:
        case 3:
            record->unk19--;
            if (record->unk19 < 0) {
                record->unk18 = 0;
                continue;
            }
            record->unkC += record->unkE;
            record->unk0 += (s16)record->unkC << 4;
            record->unk14 += record->unk16;
            record->unk8 += (s16)record->unk14 << 4;
            record->unk10 += record->unk12;
            record->unk4 += (s16)record->unk10 << 4;
            if (record->unk4 > 0) {
                record->unk12 = 0;
                record->unk10 = 0;
            }
            break;
        case 4:
            break;
        }
        setPrimLen(tile, 2);
        scratch = D_801E847C;
        source.word = scratch->unk4C.wordPtr;
        source.word += record->unk19;
        angle = *source.word;
        *(s32 *)&tile->r0 = angle | FUNC_801A7DD8_CODE;
        source.sv = &scratch->unkF0.sv;
        if (entry->unk8 == 6) {
            angle = record->unk8 >> 4;
            radius = record->unk0 >> 8;
            source.sv->vx = radius * rsin(angle) >> 12;
            source.sv->vz = radius * rcos(angle) >> 12;
            source.sv->vy = record->unk4 >> 8;
        } else {
            source.sv->vx = record->unk0 >> 8;
            source.sv->vy = record->unk4 >> 8;
            source.sv->vz = record->unk8 >> 8;
        }
        angle = RotTransPers(source.sv, (s32 *)&tile->x0, &D_801E847C->unkF0.vec.pad,
                             &D_801E847C->unkF0.vec.pad);
        func_801A5D44(angle >> 2, (u32 *)tile);
        tile++;
    }
    D_801E8484->unkD8.ptr = (u8 *)tile;
}

static void func_801A8104(void) {
    D_801E8498_Struct_UnkBC_Struct *block = D_801E847C->unk80.structPtr;
    SVECTOR *normals = D_801E847C->unk84.structPtr->unk14;
    EffectMesh *mesh = &block->unk30;
    func_800BB1B4_arg1 *arg = &block->unk40.arg;
    s16 *stream;
    func_800BB368_out *out;
    EffectJoint *joints;
    s32 *parts;
    s32 partCount;
    s32 count;
    s32 i;
    s32 j;
    MATRIX *matrix;

    D_801E847C->unk60.word = 0;
    parts = (s32 *)mesh->parts;
    partCount = *parts++;
    joints = mesh->skeleton->joints;
    SetFarColor(arg->unk1C.byte.unk1C, arg->unk1C.byte.unk1D, arg->unk1C.byte.unk1E);
    for (i = 0; i < partCount; i++) {
        stream = (s16 *)((u8 *)mesh->parts + *parts++);
        if (arg->unk20 & (1 << i)) {
            out = arg->unk04;
            count = *stream++;
            for (j = 0; j < count; j++) {
                matrix = &joints[*stream++].mtx;
                SetRotMatrix(matrix);
                SetTransMatrix(matrix);
                func_800BB368(&stream, &out);
            }
            stream = (s16 *)(((u32)stream + 3) & ~3);
            arg->unk08 = *stream++;
            arg->unk0A = *stream++;
            arg->unk0C = *stream++;
            arg->unk0E = *stream;
            stream += 3;
            arg->unk00 = stream;
            if (D_801E8498->unkE1 != 0) {
                normals = func_801A8A70(normals);
            } else {
                func_801A82F8();
            }
            func_801A8620();
        }
    }
}

void func_801A82F8(void) {
    s8 *flags = D_801E847C->unk88;
    func_800BB1B4_arg1 *mesh = &D_801E847C->unk80.structPtr->unk40.arg;
    func_801A5874_triangle *triangle;
    func_801A5874_quad *quad;
    POLY_FT3 *poly3;
    POLY_FT4 *poly4;
    func_800BB368_out *vertices;
    s32 count;
    s32 depth;
    s32 value;

    triangle = (func_801A5874_triangle *)mesh->unk00;
    count = mesh->unk08;
    vertices = mesh->unk04;
    poly3 = (POLY_FT3 *)D_801E8484->unk7C;
    // The match needs both loops to count down.
    for (; count > 0; count--) {
        if (*flags == 0) {
            value = (triangle->unk0[0] & FUNC_801A6BCC_MASK_FFF) * sizeof(*vertices);
            *(s32 *)&poly3->x0 = ((func_800BB368_out *)((u8 *)vertices + value))->unk0;
            depth = (u16)((func_800BB368_out *)((u8 *)vertices + value))->unk4;
            value = (triangle->unk0[1] & FUNC_801A6BCC_MASK_FFF) * sizeof(*vertices);
            *(s32 *)&poly3->x1 = ((func_800BB368_out *)((u8 *)vertices + value))->unk0;
            depth += (u16)((func_800BB368_out *)((u8 *)vertices + value))->unk4;
            value = (triangle->unk0[2] & FUNC_801A6BCC_MASK_FFF) * sizeof(*vertices);
            *(s32 *)&poly3->x2 = ((func_800BB368_out *)((u8 *)vertices + value))->unk0;
            depth += (u16)((func_800BB368_out *)((u8 *)vertices + value))->unk4;
            // The original ignores the result.
            NormalClip(*(s32 *)&poly3->x0, *(s32 *)&poly3->x1, *(s32 *)&poly3->x2);
            setPrimLen(poly3, 7);
            value = mesh->unk1C.word & 0xFFFFFF;
            *(s32 *)&poly3->r0 = value | FUNC_801A82F8_CODE_FT3;
            *(u16 *)&poly3->u0 = triangle->unk8;
            *(u16 *)&poly3->u1 = triangle->unkC;
            *(u16 *)&poly3->u2 = triangle->unk6;
            poly3->tpage = triangle->unkE;
            poly3->clut = triangle->unkA;
            depth /= 3;
            func_801A5D44(depth >> 4, (u32 *)poly3);
            poly3++;
        }
        triangle++;
        flags++;
    }
    count = mesh->unk0A;
    quad = (func_801A5874_quad *)triangle;
    poly4 = (POLY_FT4 *)poly3;
    for (; count > 0; count--) {
        if (*flags == 0) {
            value = (quad->unk0[0] & FUNC_801A6BCC_MASK_FFF) * sizeof(*vertices);
            *(s32 *)&poly4->x0 = ((func_800BB368_out *)((u8 *)vertices + value))->unk0;
            depth = (u16)((func_800BB368_out *)((u8 *)vertices + value))->unk4;
            value = (quad->unk0[1] & FUNC_801A6BCC_MASK_FFF) * sizeof(*vertices);
            *(s32 *)&poly4->x1 = ((func_800BB368_out *)((u8 *)vertices + value))->unk0;
            depth += (u16)((func_800BB368_out *)((u8 *)vertices + value))->unk4;
            value = (quad->unk0[2] & FUNC_801A6BCC_MASK_FFF) * sizeof(*vertices);
            *(s32 *)&poly4->x2 = ((func_800BB368_out *)((u8 *)vertices + value))->unk0;
            depth += (u16)((func_800BB368_out *)((u8 *)vertices + value))->unk4;
            value = (quad->unk0[3] & FUNC_801A6BCC_MASK_FFF) * sizeof(*vertices);
            *(s32 *)&poly4->x3 = ((func_800BB368_out *)((u8 *)vertices + value))->unk0;
            depth += (u16)((func_800BB368_out *)((u8 *)vertices + value))->unk4;
            // The original ignores the result.
            NormalClip(*(s32 *)&poly4->x0, *(s32 *)&poly4->x1, *(s32 *)&poly4->x2);
            setPrimLen(poly4, 9);
            value = mesh->unk1C.word & 0xFFFFFF;
            *(s32 *)&poly4->r0 = value | FUNC_801A82F8_CODE_FT4;
            *(u16 *)&poly4->u0 = quad->unk8;
            *(u16 *)&poly4->u1 = quad->unkC;
            *(u16 *)&poly4->u2 = quad->unk10;
            *(u16 *)&poly4->u3 = quad->unk12;
            poly4->tpage = quad->unkE;
            poly4->clut = quad->unkA;
            depth = depth / 4 >> 4;
            func_801A5D44(depth, (u32 *)poly4);
            poly4++;
        }
        quad++;
        flags++;
    }
    D_801E8484->unk7C = (s32)poly4;
    D_801E847C->unk88 = flags;
}

#ifdef NON_MATCHING
void func_801A8620(void) {
    u8 *prim = (u8 *)D_801E8484->unk7C;
    D_801E8498_Struct_UnkC0_Struct *pool = D_801E847C->unk84.structPtr;
    D_801E8498_Struct_UnkC0_Struct_Unk20 *particle;
    func_801A5874_triangle *triangle;
    func_801A5874_quad *quad;
    POLY_FT3 *poly3;
    POLY_FT4 *poly4;
    s32 x;
    s32 y;
    s32 z;
    s32 depth;
    s32 count;
    s32 i;

    func_801A360C();
    particle = pool->unk20;
    count = pool->unk2 + 1;
    for (i = 0; i < count; i++, particle++) {
        if (particle->unk0 != NULL) {
            x = particle->unk4 >> 8;
            y = particle->unk8 >> 8;
            z = particle->unkC >> 8;
            if (particle->unk26 == 0) {
                triangle = (func_801A5874_triangle *)particle->unk0;
                poly3 = (POLY_FT3 *)prim;
                D_801E847C->unkF0.sv.vx = particle->unk10 + x;
                D_801E847C->unkF0.sv.vy = particle->unk12 + y;
                D_801E847C->unkF0.sv.vz = particle->unk14 + z;
                depth = RotTransPers(&D_801E847C->unkF0.sv, (s32 *)&poly3->x0, &D_801E847C->unkF0.vec.pad,
                                      &D_801E847C->unkF0.vec.pad);
                D_801E847C->unkF0.sv.vx = particle->unk18 + x;
                D_801E847C->unkF0.sv.vy = particle->unk1A + y;
                D_801E847C->unkF0.sv.vz = particle->unk1C + z;
                depth += RotTransPers(&D_801E847C->unkF0.sv, (s32 *)&poly3->x1, &D_801E847C->unkF0.vec.pad,
                                      &D_801E847C->unkF0.vec.pad);
                D_801E847C->unkF0.sv.vx = particle->unk20 + x;
                D_801E847C->unkF0.sv.vy = particle->unk22 + y;
                D_801E847C->unkF0.sv.vz = particle->unk24 + z;
                depth += RotTransPers(&D_801E847C->unkF0.sv, (s32 *)&poly3->x2, &D_801E847C->unkF0.vec.pad,
                                      &D_801E847C->unkF0.vec.pad);
                setlen(poly3, 7);
                *(s32 *)&poly3->r0 = D_801E847C->unk48.wordPtr[particle->unk2E] | FUNC_801A8620_CODE_FT3;
                *(u16 *)&poly3->u0 = triangle->unk8;
                *(u16 *)&poly3->u1 = triangle->unkC;
                *(u16 *)&poly3->u2 = triangle->unk6;
                poly3->tpage = triangle->unkE | FUNC_801A8620_TPAGE_FLAG_20;
                poly3->clut = triangle->unkA;
                func_801A5D44(depth / 3 >> 2, (u32 *)poly3);
                prim = (u8 *)(poly3 + 1);
            } else {
                quad = (func_801A5874_quad *)particle->unk0;
                poly4 = (POLY_FT4 *)prim;
                D_801E847C->unkF0.sv.vx = particle->unk10 + x;
                D_801E847C->unkF0.sv.vy = particle->unk12 + y;
                D_801E847C->unkF0.sv.vz = particle->unk14 + z;
                depth = RotTransPers(&D_801E847C->unkF0.sv, (s32 *)&poly4->x0, &D_801E847C->unkF0.vec.pad,
                                      &D_801E847C->unkF0.vec.pad);
                D_801E847C->unkF0.sv.vx = particle->unk18 + x;
                D_801E847C->unkF0.sv.vy = particle->unk1A + y;
                D_801E847C->unkF0.sv.vz = particle->unk1C + z;
                depth += RotTransPers(&D_801E847C->unkF0.sv, (s32 *)&poly4->x1, &D_801E847C->unkF0.vec.pad,
                                      &D_801E847C->unkF0.vec.pad);
                D_801E847C->unkF0.sv.vx = particle->unk20 + x;
                D_801E847C->unkF0.sv.vy = particle->unk22 + y;
                D_801E847C->unkF0.sv.vz = particle->unk24 + z;
                depth += RotTransPers(&D_801E847C->unkF0.sv, (s32 *)&poly4->x2, &D_801E847C->unkF0.vec.pad,
                                      &D_801E847C->unkF0.vec.pad);
                D_801E847C->unkF0.sv.vx = particle->unk28 + x;
                D_801E847C->unkF0.sv.vy = particle->unk2A + y;
                D_801E847C->unkF0.sv.vz = particle->unk2C + z;
                depth += RotTransPers(&D_801E847C->unkF0.sv, (s32 *)&poly4->x3, &D_801E847C->unkF0.vec.pad,
                                      &D_801E847C->unkF0.vec.pad);
                setlen(poly4, 9);
                *(s32 *)&poly4->r0 = D_801E847C->unk48.wordPtr[particle->unk2E] | FUNC_801A8620_CODE_FT4;
                *(u16 *)&poly4->u0 = quad->unk8;
                *(u16 *)&poly4->u1 = quad->unkC;
                *(u16 *)&poly4->u2 = quad->unk10;
                *(u16 *)&poly4->u3 = quad->unk12;
                poly4->tpage = quad->unkE | FUNC_801A8620_TPAGE_FLAG_20;
                poly4->clut = quad->unkA;
                func_801A5D44(depth / 4 >> 2, (u32 *)poly4);
                prim = (u8 *)(poly4 + 1);
            }
        }
    }
    D_801E8484->unk7C = (s32)prim;
}
#else
INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A8620);
#endif

SVECTOR *func_801A8A70(SVECTOR *arg0) {
    s8 *flags = D_801E847C->unk88;
    func_800BB1B4_arg1 *mesh = &D_801E847C->unk80.structPtr->unk40.arg;
    func_801A5874_triangle *triangle;
    func_801A5874_quad *quad;
    POLY_FT3 *poly3;
    POLY_FT4 *poly4;
    func_800BB368_out *vertices;
    s32 count;
    s32 depth;
    s32 value;

    triangle = (func_801A5874_triangle *)mesh->unk00;
    count = mesh->unk08;
    vertices = mesh->unk04;
    poly3 = (POLY_FT3 *)D_801E8484->unk7C;
    // The match needs both loops to count down.
    for (; count > 0; count--) {
        if (*flags == 0) {
            value = (triangle->unk0[0] & FUNC_801A6BCC_MASK_FFF) * sizeof(*vertices);
            *(s32 *)&poly3->x0 = ((func_800BB368_out *)((u8 *)vertices + value))->unk0;
            depth = (u16)((func_800BB368_out *)((u8 *)vertices + value))->unk4;
            value = (triangle->unk0[1] & FUNC_801A6BCC_MASK_FFF) * sizeof(*vertices);
            *(s32 *)&poly3->x1 = ((func_800BB368_out *)((u8 *)vertices + value))->unk0;
            depth += (u16)((func_800BB368_out *)((u8 *)vertices + value))->unk4;
            value = (triangle->unk0[2] & FUNC_801A6BCC_MASK_FFF) * sizeof(*vertices);
            *(s32 *)&poly3->x2 = ((func_800BB368_out *)((u8 *)vertices + value))->unk0;
            depth += (u16)((func_800BB368_out *)((u8 *)vertices + value))->unk4;
            // The original ignores the result.
            NormalClip(*(s32 *)&poly3->x0, *(s32 *)&poly3->x1, *(s32 *)&poly3->x2);
            setPrimLen(poly3, 7);
            NormalColorCol(arg0, &mesh->unk1C.cv, (CVECTOR *)&D_801E847C->unkF0.vec.pad);
            value = D_801E847C->unkF0.vec.pad & 0xFFFFFF;
            *(s32 *)&poly3->r0 = value | FUNC_801A82F8_CODE_FT3;
            *(u16 *)&poly3->u0 = triangle->unk8;
            *(u16 *)&poly3->u1 = triangle->unkC;
            *(u16 *)&poly3->u2 = triangle->unk6;
            poly3->tpage = triangle->unkE;
            poly3->clut = triangle->unkA;
            depth /= 3;
            func_801A5D44(depth >> 4, (u32 *)poly3);
            poly3++;
        }
        triangle++;
        flags++;
        arg0++;
    }
    count = mesh->unk0A;
    quad = (func_801A5874_quad *)triangle;
    poly4 = (POLY_FT4 *)poly3;
    for (; count > 0; count--) {
        if (*flags == 0) {
            value = (quad->unk0[0] & FUNC_801A6BCC_MASK_FFF) * sizeof(*vertices);
            *(s32 *)&poly4->x0 = ((func_800BB368_out *)((u8 *)vertices + value))->unk0;
            depth = (u16)((func_800BB368_out *)((u8 *)vertices + value))->unk4;
            value = (quad->unk0[1] & FUNC_801A6BCC_MASK_FFF) * sizeof(*vertices);
            *(s32 *)&poly4->x1 = ((func_800BB368_out *)((u8 *)vertices + value))->unk0;
            depth += (u16)((func_800BB368_out *)((u8 *)vertices + value))->unk4;
            value = (quad->unk0[2] & FUNC_801A6BCC_MASK_FFF) * sizeof(*vertices);
            *(s32 *)&poly4->x2 = ((func_800BB368_out *)((u8 *)vertices + value))->unk0;
            depth += (u16)((func_800BB368_out *)((u8 *)vertices + value))->unk4;
            value = (quad->unk0[3] & FUNC_801A6BCC_MASK_FFF) * sizeof(*vertices);
            *(s32 *)&poly4->x3 = ((func_800BB368_out *)((u8 *)vertices + value))->unk0;
            depth += (u16)((func_800BB368_out *)((u8 *)vertices + value))->unk4;
            // The original ignores the result.
            NormalClip(*(s32 *)&poly4->x0, *(s32 *)&poly4->x1, *(s32 *)&poly4->x2);
            setPrimLen(poly4, 9);
            NormalColorCol(arg0, &mesh->unk1C.cv, (CVECTOR *)&D_801E847C->unkF0.vec.pad);
            value = D_801E847C->unkF0.vec.pad & 0xFFFFFF;
            *(s32 *)&poly4->r0 = value | FUNC_801A82F8_CODE_FT4;
            *(u16 *)&poly4->u0 = quad->unk8;
            *(u16 *)&poly4->u1 = quad->unkC;
            *(u16 *)&poly4->u2 = quad->unk10;
            *(u16 *)&poly4->u3 = quad->unk12;
            poly4->tpage = quad->unkE;
            poly4->clut = quad->unkA;
            depth = depth / 4 >> 4;
            func_801A5D44(depth, (u32 *)poly4);
            poly4++;
        }
        quad++;
        flags++;
        arg0++;
    }
    D_801E8484->unk7C = (s32)poly4;
    D_801E847C->unk88 = flags;
    return arg0;
}

void func_801A8DFC(void) {
}

void func_801A8E04(void) {
}

void func_801A8E0C(void) {
}

void func_801A8E14(void) {
}

void func_801A8E1C(void) {
}

void func_801A8E24(void) {
}

void func_801A8E2C(void) {
}

void func_801A8E34(void) {
}

void func_801A8E3C(void) {
}

void func_801A8E44(void) {
}

void func_801A8E4C(void) {
}

void func_801A8E54(void) {
}

void func_801A8E5C(void) {
}

void func_801A8E64(void) {
}

void func_801A8E6C(void) {
}

void func_801A8E74(void) {
}

void func_801A8E7C(void) {
}

void func_801A8E84(void) {
}

void func_801A8E8C(void) {
}

void func_801A8E94(void) {
}

void func_801A8E9C(void) {
}

void func_801A8EA4(void) {
}

void func_801A8EAC(void) {
    s16 *rect;
    func_801A2E5C_entry *entries;
    s32 count;

    if (D_801E8498->unkB8[1].entryPtr == NULL) {
        rect = D_801E8498->unkB8[0].ptr;
        count = rect[2] * rect[3];
        entries = func_801A1604(count * sizeof(func_801A2E5C_entry));
        D_801E8498->unkB8[1].entryPtr = entries;
        func_801A2E5C(D_801E8498->unkB8[3].ptr, entries, count);
    }
    rect = D_801E8498->unkB8[0].ptr;
    count = rect[2] * rect[3];
    D_801E847C->unkF0.fields.unk0.word = D_801E8498->unk94.vx;
    D_801E847C->unkF0.fields.unk8 = D_801E8498->unk94.vy;
    D_801E847C->unkF0.fields.unkC.word = D_801E8498->unk94.vz;
    D_801E847C->unkF0.fields.unk4 = D_801E8498->unk8C.vx;
    func_801A2FFC(D_801E8498->unkB8[1].entryPtr, D_801E8498->unkB8[3].ptr, count);
    func_801A2818((RECT *)rect, (u16 *)D_801E8498->unkB8[3].ptr);
}

void func_801A8F98(void) {
}

void func_801A8FA0(void) {
    D_801E8498->unk18.bytes[0] = 0;
    D_801E8498->unk48 = 0;
    func_801A1188(4);
    D_801E849C++;
}

#ifdef NON_MATCHING
void func_801A8FE4(void) {
    POLY_F4 *poly;
    DR_MODE *mode;
    s32 depth = 0;
    s32 red;
    s32 green;
    s32 blue;
    u32 colour;

    if (D_801E8498->unkDE & 0x60) {
        depth = D_801E8498->unkB8[2].word;
    }
    ((func_801A9498_view *)D_801E847C)->unkF0.word = getTPage(0, 1, 0, 0);
    red = D_801E8498->unk94.vx;
    green = D_801E8498->unk94.vy;
    blue = D_801E8498->unk94.vz;
    if (red < 0) {
        red = -red;
        ((func_801A9498_view *)D_801E847C)->unkF0.word = getTPage(0, 2, 0, 0);
    }
    if (red > 255) {
        red = 255;
    }
    if (green < 0) {
        green = -green;
        ((func_801A9498_view *)D_801E847C)->unkF0.word = getTPage(0, 2, 0, 0);
    }
    if (green > 255) {
        green = 255;
    }
    if (blue < 0) {
        blue = -blue;
        ((func_801A9498_view *)D_801E847C)->unkF0.word = getTPage(0, 2, 0, 0);
    }
    if (blue > 255) {
        blue = 255;
    }
    poly = (POLY_F4 *)D_801E8484->unk7C;
    setlen(poly, 5);
    colour = red | (green << 8) | (blue << 16);
    if (colour == 0) {
        return;
    }
    *(u32 *)&poly->r0 = colour | 0x2A000000;
    setXYWH(poly, 0, 0, 320, 256);
    addPrim(&D_801E8480->unk4C[depth], poly);
    mode = (DR_MODE *)((POLY_F4 *)PSX_LINK_ADDR(poly) + 1);
    SetDrawMode(mode, 0, 0, ((func_801A9498_view *)D_801E847C)->unkF0.word, NULL);
    addPrim(&D_801E8480->unk4C[0], mode);
    D_801E8484->unk7C = (s32)(mode + 1);
}
#else
INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A8FE4);
#endif

void func_801A91EC(void) {
}

void func_801A91F4(void) {
}

void func_801A91FC(void) {
}

void func_801A9204(void) {
}

void func_801A920C(void) {
    D_801E847C->unk48.word = 0;
    D_801E847C->unk44.word = 0;
    D_801E847C->unk40 = 0;
    D_801E847C->unk4C.ptr = D_801E8498->unkB8[1].ptr;
    func_801A32C0();
    func_801A9498(NULL);
}

void func_801A9254(void) {
    D_801E847C->unk4C.ptr = D_801E8498->unkB8[1].ptr;
    D_801E847C->unk48.word = 0;
    D_801E847C->unk44.word = 0;
    D_801E847C->unk40 = 0;
    func_801A336C();
    func_801A9498(NULL);
}

void func_801A929C(void) {
    s16 *dest;

    D_801E847C->unk4C.ptr = D_801E8498->unkB8[1].ptr;
    D_801E847C->unk48.word = 0;
    D_801E847C->unk44.word = 0;
    D_801E847C->unk40 = 0;
    func_801A360C();
    dest = D_801E847C->unk20.half;
    dest[0] = D_801E8498->unk94.vx;
    dest[1] = D_801E8498->unk94.vy;
    dest[2] = D_801E8498->unk94.vz;
    dest[3] = D_801E8498->unkB8[2].half[1];
    func_801A9498(dest);
}

void func_801A9324(void) {
    MATRIX *matrix;
    D_801E847C_Struct *unk5C;

    SetRotMatrix(&D_801E8628[0].mtx);
    SetTransMatrix(&D_801E8628[0].mtx);
    gte_ldv0(&D_801E8498->unk94);
    gte_rt();
    gte_mvlvtr();
    matrix = &D_801E847C->unk20.mtx;
    RotMatrix(&D_801E8498->unk8C, matrix);
    MulMatrix2(&D_801E8628[0].mtx, matrix);
    SetRotMatrix(matrix);
    unk5C = D_801E847C;
    unk5C->unk40 = unk5C->unk44.word = unk5C->unk48.word = D_801E8498->unkB8[0].word;
    unk5C->unk4C.ptr = D_801E8498->unkB8[1].ptr;
    func_801A9498(NULL);
}

void func_801A9408(void) {
    D_801E8498_Struct *src = D_801E8498;
    SVECTOR *rotation = &D_801E847C->unk90.sv;

    rotation->vx = src->unk8C.vx;
    rotation->vy = src->unk8C.vy;
    rotation->vz = 0;
    func_801A3844(&src->unk94, rotation, src->unk8C.vz * 16, 0);
    D_801E847C->unk48.word = 0;
    D_801E847C->unk44.word = 0;
    D_801E847C->unk40 = 0;
    D_801E847C->unk4C.ptr = D_801E8498->unkB8[1].ptr;
    func_801A9498(NULL);
}

void func_801A9490(void) {
}

#ifdef NON_MATCHING
void func_801A9498(s16 *arg0) {
    func_801A9498_view *view = (func_801A9498_view *)D_801E847C;
    func_801A9498_mesh *mesh;
    func_801A9498_mesh *mesh0;
    func_801A9498_mesh *mesh1;
    func_801A9498_vertex *out;
    D_801E8498_Struct *entry;
    SVECTOR *source;
    SVECTOR *from;
    SVECTOR *to;
    SVECTOR *cues;
    SVECTOR *result;
    SVECTOR vert;
    s16 *part;
    func_801A9498_part *group;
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

    view->unk60 = (void *)D_801E8484->unk7C;
    view->unk50 = D_801E8498->unk8C.pad | 0xE1000200;
    view->unk54 = D_801E8498->unk94.pad;
    view->unk84 = D_801E8498->unkCC & FUNC_801A17B8_MASK_2FFFFFF;
    view->unk8C = view->unk84 & D_801E8498_STRUCT_UNKCC_FLAG_2000000;
    view->unk5C = D_801E8480->unk4C;
    view->unk90 = D_801E8498->unkDE;
    view->unk94 = D_801E8498->unkB8[2].half[0];
    view->unk98 = (u16)D_801E8498->unk9E;
    mesh = (func_801A9498_mesh *)D_801E8498->unkD8;
    view->unk68 = mesh;
    view->unk6C = GET_OFFSET(void, mesh, mesh->unk8);
    view->unk74 = GET_OFFSET(SVECTOR, mesh, mesh->unk14);
    view->unk78 = GET_OFFSET(SVECTOR, mesh, mesh->unk1C);
    view->unk7C = (func_801A9498_vertex *)D_801E8484->unk74.word;
    view->unk80 = (SVECTOR *)&view->unk7C[mesh->unk18];
    view->unk88 = &view->unk80[mesh->unk20];
    if (view->unk4C != NULL) {
        part = view->unk4C;
        entry = func_801A11DC(part[0]);
        mesh0 = (func_801A9498_mesh *)func_801A16FC(part[1]);
        mesh1 = (func_801A9498_mesh *)func_801A16FC(part[2]);
        view = (func_801A9498_view *)D_801E847C;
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
        view = (func_801A9498_view *)D_801E847C;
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
    view = (func_801A9498_view *)D_801E847C;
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
        if (!(D_801E8498->unk4C & 0x2)) {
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
    if (D_801E8498->unkE1 != 0) {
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
        view = (func_801A9498_view *)D_801E847C;
        group = view->unk6C;
        if (group->unk2 == -1) {
            break;
        }
        view->unk70 = group->unk2;
        view->unk6C = group + 1;
        type = group->unk0;
        view->unk58 = (u8 *)view->unk6C + D_801B4004[type] * view->unk70;
        if (D_801E8498->unk4C & 0x2) {
            type += 20;
        }
        if (D_801E8498->unk4C & 0x4) {
            type += 40;
        }
        D_801B3F14[type]();
        view = (func_801A9498_view *)D_801E847C;
        view->unk6C = view->unk58;
    }
    D_801E8484->unk7C = (s32)view->unk60;
}
#else
INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A9498);
#endif

void func_801A9D54(void) {
}

void func_801A9D5C(void) {
}

void func_801A9D64(void) {
}

void func_801A9D6C(void) {
}

void func_801A9D74(void) {
}

void func_801A9D7C(void) {
}

void func_801A9D84(void) {
}

#ifdef NON_MATCHING
void func_801A9D8C(void) {
    func_801A9498_view *view;
    func_801A9498_vertex *verts[3];
    func_801A9D8C_record *record;
    func_801A9D8C_prim *poly;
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

    func_801AAB08(((func_801A9498_view *)D_801E847C)->unk84);
    view = (func_801A9498_view *)D_801E847C;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_801A9498_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 3; i++) {
            verts[i] = GET_OFFSET(func_801A9498_vertex, view->unk7C, record->unkC[i]);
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
        if ((flags >> 16) & FUNC_801A9498_CLIP_MASK) {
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
        poly = (func_801A9D8C_prim *)PSX_LINK_ADDR(poly) + 1;
    } while (record++, --count > 0);
    view->unk60 = poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A9D8C);
#endif

#ifdef NON_MATCHING
void func_801A9F50(void) {
    func_801A9498_view *view;
    func_801A9498_vertex *verts[3];
    s32 xy[3];
    func_801A9F50_record *record;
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

    func_801AAB08(((func_801A9498_view *)D_801E847C)->unk84);
    view = (func_801A9498_view *)D_801E847C;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_801A9498_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 3; i++) {
            verts[i] = GET_OFFSET(func_801A9498_vertex, view->unk7C, record->unkA[i]);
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
        if ((flags >> 16) & FUNC_801A9498_CLIP_MASK) {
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
INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A9F50);
#endif

#ifdef NON_MATCHING
void func_801AA124(void) {
    func_801A9498_view *view;
    func_801A9498_vertex *verts[3];
    s32 xy[3];
    func_801AA124_record *record;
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

    func_801AAB08(((func_801A9498_view *)D_801E847C)->unk84);
    view = (func_801A9498_view *)D_801E847C;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_801A9498_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 3; i++) {
            verts[i] = GET_OFFSET(func_801A9498_vertex, view->unk7C, record->unk12[i]);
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
        if ((flags >> 16) & FUNC_801A9498_CLIP_MASK) {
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
INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AA124);
#endif

void func_801AA318(void) {
}

void func_801AA320(void) {
}

void func_801AA328(void) {
}

void func_801AA330(void) {
}

void func_801AA338(void) {
}

void func_801AA340(void) {
}

#ifdef NON_MATCHING
void func_801AA348(void) {
    func_801A9498_view *view;
    func_801A9498_vertex *verts[4];
    func_801AA348_record *record;
    func_801AA348_prim *poly;
    u32 *ot;
    s32 xy[4];
    u32 *table;
    s32 bothSides;
    s32 count;
    s32 clip;
    s32 flags;
    s32 depth;
    u32 colour;
    s32 i;

    func_801AAB08(((func_801A9498_view *)D_801E847C)->unk84);
    view = (func_801A9498_view *)D_801E847C;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_801A9498_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 4; i++) {
            verts[i] = GET_OFFSET(func_801A9498_vertex, view->unk7C, record->unk4[i]);
            xy[i] = verts[i]->unk0;
        }
        poly->unk10 = xy[0];
        poly->unk14 = xy[1];
        poly->unk18 = xy[2];
        poly->unk1C = xy[3];
        if (!bothSides) {
            gte_ldsxy3(xy[0], xy[1], xy[2]);
            gte_nclip();
            gte_stopz(&clip);
            if (clip < 0) {
                continue;
            }
        }
        flags = verts[0]->unk4.word | verts[1]->unk4.word | verts[2]->unk4.word | verts[3]->unk4.word;
        if ((flags >> 16) & FUNC_801A9498_CLIP_MASK) {
            continue;
        }
        depth = verts[0]->unk4.word + verts[1]->unk4.word + verts[2]->unk4.word + verts[3]->unk4.word;
        ot = &table[((depth >> 2) & 0x3FFC) >> 2];
        setlen(poly, 7);
        poly->unk8 = 0;
        colour = record->unk0 | 0x28000000 | view->unk8C;
        gte_ldrgb(&colour);
        gte_nccs();
        gte_strgb(&poly->unkC);
        poly->unk4 = view->unk50;
        addPrim(ot, poly);
        poly = (func_801AA348_prim *)PSX_LINK_ADDR(poly) + 1;
    } while (record++, --count > 0);
    view->unk60 = poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AA348);
#endif

#ifdef NON_MATCHING
void func_801AA4E0(void) {
    func_801A9498_view *view;
    func_801A9498_vertex *verts[4];
    s32 xy[4];
    func_801AA4E0_record *record;
    func_801AA4E0_prim *poly;
    u32 *ot;
    u32 *table;
    s32 bothSides;
    s32 count;
    s32 clip;
    s32 flags;
    s32 depth;
    u32 colour;
    s32 i;

    func_801AAB08(((func_801A9498_view *)D_801E847C)->unk84);
    view = (func_801A9498_view *)D_801E847C;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_801A9498_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 4; i++) {
            verts[i] = GET_OFFSET(func_801A9498_vertex, view->unk7C, record->unk10[i]);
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
        if ((flags >> 16) & FUNC_801A9498_CLIP_MASK) {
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
        poly = (func_801AA4E0_prim *)PSX_LINK_ADDR(poly) + 1;
    } while (record++, --count > 0);
    view->unk60 = poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AA4E0);
#endif

#ifdef NON_MATCHING
void func_801AA6C0(void) {
    func_801A9498_view *view;
    func_801A9498_vertex *verts[4];
    func_801AA6C0_record *record;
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

    func_801AAB08(((func_801A9498_view *)D_801E847C)->unk84);
    view = (func_801A9498_view *)D_801E847C;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_801A9498_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 4; i++) {
            verts[i] = GET_OFFSET(func_801A9498_vertex, view->unk7C, record->unkC[i]);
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
        if ((flags >> 16) & FUNC_801A9498_CLIP_MASK) {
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
INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AA6C0);
#endif

#ifdef NON_MATCHING
void func_801AA8A4(void) {
    func_801A9498_view *view;
    func_801A9498_vertex *verts[4];
    func_801AA8A4_record *record;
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

    func_801AAB08(((func_801A9498_view *)D_801E847C)->unk84);
    view = (func_801A9498_view *)D_801E847C;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_801A9498_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 4; i++) {
            verts[i] = GET_OFFSET(func_801A9498_vertex, view->unk7C, record->unk18[i]);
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
        if ((flags >> 16) & FUNC_801A9498_CLIP_MASK) {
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
INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AA8A4);
#endif

void func_801AAAD0(void) {
}

void func_801AAAD8(void) {
}

void func_801AAAE0(void) {
}

void func_801AAAE8(void) {
}

void func_801AAAF0(void) {
}

void func_801AAAF8(void) {
}

void func_801AAB00(void) {
}

void func_801AAB08(u32 arg0) {
    func_801AAEAC_view *view = (func_801AAEAC_view *)D_801E847C;
    func_801AAEAC_view *vectorView; // reusing view for the last block swaps two registers and breaks the match

    view->unkC0[1].wordArray[0] = ONE;
    view->unkC0[1].wordArray[1] = ONE << 16;
    view->unkC0[1].wordArray[2] = 0;
    view->unkC0[1].wordArray[3] = ONE;
    view->unkC0[1].wordArray[4] = 0;
    SetLightMatrix(&view->unkC0[1].mtx);
    view = (func_801AAEAC_view *)D_801E847C;
    view->unkC0[1].wordArray[0] = (arg0 & 0xFF) << 5;
    view->unkC0[1].wordArray[1] = (arg0 & 0xFF00) << 13;
    view->unkC0[1].wordArray[3] = ((arg0 >> 16) & 0xFF) << 5;
    SetColorMatrix(&view->unkC0[1].mtx);
    SetBackColor(0, 0, 0);
    vectorView = (func_801AAEAC_view *)D_801E847C;
    vectorView->unkC0[1].wordArray[0] = (ONE << 16) | ONE;
    vectorView->unkC0[1].wordArray[1] = ONE;
    gte_ldv0(&vectorView->unkC0[1]);
}

void func_801AABC8(void) {
}

void func_801AABD0(void) {
}

void func_801AABD8(void) {
}

void func_801AABE0(void) {
}

void func_801AABE8(void) {
}

void func_801AABF0(void) {
}

void func_801AABF8(void) {
}

void func_801AAC00(void) {
}

void func_801AAC08(void) {
}

void func_801AAC10(void) {
}

void func_801AAC18(void) {
}

void func_801AAC20(void) {
}

void func_801AAC28(void) {
}

void func_801AAC30(void) {
}

void func_801AAC38(void) {
}

void func_801AAC40(void) {
    D_801E8FE8_Struct *matrices = D_801E8FE8; // indexing the array directly swaps two registers and breaks the match

    SetRotMatrix(&matrices[D_801E8498->unkDE & D_801E8498_STRUCT_UNKDE_MASK_3].mtx);
}

void func_801AAC7C(void) {
    D_801E8FE8_Struct *src = D_801E8FE8;
    D_801E8FE8_Struct *dst;
    s32 i;

    // The match needs the index added in its own statement; &matrices[...] as in func_801AAC40 reorders the loads.
    src += D_801E8498->unkDE & D_801E8498_STRUCT_UNKDE_MASK_3;
    dst = &D_801E847C->unkD0;
    /**
     * Copies the rotation a word at a time, without the translation. The match needs i to count bytes:
     * indexing an s32 array, in a union or through s32 pointers, makes gcc walk two pointers instead.
     */
    for (i = 0; i < FUNC_801AAC7C_SIZE; i += sizeof(s32)) {
        *(s32 *)&dst->bytes[i] = *(s32 *)&src->bytes[i];
    }
    D_801E847C->unkF0.vec.vx = D_801E847C->unkF0.vec.vy = D_801E847C->unkF0.vec.vz = D_801E8498->unkB8[0].word << 4;
    ScaleMatrix(&dst->mtx, &D_801E847C->unkF0.vec);
    SetRotMatrix(&dst->mtx);
}

void func_801AAD24(void) {
}

void func_801AAD2C(void) {
}

void func_801AAD34(void) {
}

void func_801AAD3C(void) {
    func_801AAEAC_view *view = (func_801AAEAC_view *)D_801E847C;
    D_801E8628_Struct *entry = func_801A13B4(D_801E8498->unk9C);
    D_801E847C_Struct_Unk20 *unkC0 = &view->unkC0[0];
    // Using view here breaks the match: D_801E847C has to be read again after the call.
    MATRIX *matrix = &((func_801AAEAC_view *)D_801E847C)->unkC0[1].mtx;

    unkC0->parts.unk10.vx = D_801E8498->unk8C.vx << 4;
    unkC0->parts.unk10.vy = D_801E8498->unk8C.vy << 4;
    unkC0->parts.unk10.vz = ONE;
    unkC0->parts.unk0.vx = 0x400;
    unkC0->parts.unk0.vy = 0;
    unkC0->parts.unk0.vz = D_801E8498->unk8C.vz;
    RotMatrix(&unkC0->parts.unk0, matrix);
    MulMatrix2(&entry->mtx, matrix);
    ScaleMatrix(matrix, &unkC0->parts.unk10);
    SetRotMatrix(matrix);
}

void func_801AADF8(void) {
    D_801E847C_Struct *unk5C = D_801E847C;
    D_801E8628_Struct *entry = func_801A13B4(D_801E8498->unk9C);
    D_801E847C_Struct_Unk20 *unk20 = &unk5C->unk20;
    MATRIX *matrix;

    unk20->parts.unk10.vx = D_801E8498->unk8C.vx << 4;
    unk20->parts.unk10.vy = D_801E8498->unk8C.vx << 4;
    unk20->parts.unk10.vz = ONE;
    unk20->parts.unk0.vx = 0;
    unk20->parts.unk0.vy = D_801E8498->unk8C.vy;
    unk20->parts.unk0.vz = D_801E8498->unk8C.vz;
    matrix = func_801A1440(&unk20->parts.unk0, 1);
    MulMatrix2(&entry->mtx, matrix);
    ScaleMatrix(matrix, &unk20->parts.unk10);
    SetRotMatrix(matrix);
}

void func_801AAEAC(void) {
    func_801AAEAC_view *view = (func_801AAEAC_view *)D_801E847C;
    D_801E847C_Struct_Unk20 *unkC0 = &view->unkC0[0];
    MATRIX *matrix;
    // Holds the matrix pointer too: the match needs one variable for the scale values and the pointer.
    s32 value;

    value = D_801E8498->unk8C.vx << 4;
    unkC0->parts.unk10.vx = value;
    value = D_801E8498->unk8C.vy << 4;
    unkC0->parts.unk10.vy = value;
    unkC0->parts.unk10.vz = ONE;
    unkC0->parts.unk0.vx = 0;
    unkC0->parts.unk0.vy = 0;
    unkC0->parts.unk0.vz = D_801E8498->unk8C.vz;
    matrix = &view->unkC0[1].mtx;
    value = (s32)&D_801E8FE8[D_801E8498->unkDE & D_801E8498_STRUCT_UNKDE_MASK_3];
    RotMatrix(&unkC0->parts.unk0, matrix);
    MulMatrix2((MATRIX *)value, matrix);
    ScaleMatrix(matrix, &unkC0->parts.unk10);
    SetRotMatrix(matrix);
}

void func_801AAF64(void) {
    D_801E8498_Struct_UnkD0 *entry;
    D_801E8628_Struct *matrix;
    s32 value; // The match needs one variable for all of its values, the D_801B4018 index too.

    if (D_801E8480->unk45 == 0) {
        value = D_801E8498->unkCA;
        if (value >= 0) {
            D_801E8498->unkDC -= value;
            if (D_801E8498->unkDC <= 0) {
                entry = D_801E8498->unkD0;
                value = entry->unk0;
                D_801E8498->unkD8 = GET_OFFSET(s32, D_801E8498->unkE4, value);
                D_801E8498->unkDC += entry->unk4;
                value = entry->unk6;
                if (value != 0) {
                    if (value == 1) {
                        D_801E8498->unk1C = 0;
                        func_801A10EC(D_801E8480->unk42);
                        D_801E847C->unk0--;
                        return;
                    }
                    if (value == 2) {
                        entry = D_801E8498->unkD4 - 1;
                    }
                }
                D_801E8498->unkD0 = entry + 1;
            }
        }
    }
    matrix = func_801A13B4(D_801E8498->unk9C);
    SetRotMatrix(&matrix->mtx);
    SetTransMatrix(&matrix->mtx);
    gte_ldv0(&D_801E8498->unk94);
    gte_rt();
    gte_mvlvtr();
    value = D_801E8498->unk1E;
    D_801B4018[value]();
    D_801E847C->unk90.words.unk0 = D_801E8498->unkD8;
    D_801E847C->unk90.words.unk4 = D_801E8498->unk8C.pad;
    D_801E847C->unk90.words.unk8 = D_801E8498->unkCC;
    D_801E847C->unk90.words.unkC = D_801E8498->unk94.pad;
    func_801AB140();
}

#ifdef NON_MATCHING
void func_801AB140(void) {
    func_801AB140_view *view = (func_801AB140_view *)D_801E847C;
    SVECTOR *corners = view->unkE0.corners;
    s32 *words = D_801E847C->unk90.words.unk0;
    POLY_FT4 *poly = (POLY_FT4 *)D_801E8484->unk7C;
    // The original writes the colours and texture coordinates through a pointer of its own.
    POLY_FT4 *attributes = poly;
    func_801AB140_record *record;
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
    record = (func_801AB140_record *)words;
    corners[0].vz = corners[1].vz = corners[2].vz = corners[3].vz = 0;
    // The original's loop ends on 0, so a count below 0 wouldn't stop it either.
    for (; count != 0; count--, record++) {
        if (record->unk10 == 128 || (D_801E8498->unkDE & 0x8)) {
            colour = D_801E847C->unk90.words.unk8;
        } else {
            colour = (record->unk10 << 16) | (record->unk10 << 8) | record->unk10;
            colour |= D_801E8498->unkCC & D_801E8498_STRUCT_UNKCC_FLAG_2000000;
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
        ot = &D_801E8480->unk4C[depth];
        addPrim(ot, poly);
        poly = (POLY_FT4 *)PSX_LINK_ADDR(poly);
        tpage = D_801E8498->unkDE & 0x4 ? D_801E847C->unk90.words.unk4 : record->unk12;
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
    D_801E8484->unk7C = (s32)poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AB140);
#endif

void func_801AB4A4(void) {
}

void func_801AB4AC(void) {
}

void func_801AB4B4(void) {
    s32 count = D_801E849C[1];
    D_801E8498_Struct_UnkB8_Struct *block;
    D_801E847C_Struct_Unk44 *record;

    block = func_801A1604(count * sizeof(D_801E847C_Struct_Unk44) + sizeof(D_801E8498_Struct_UnkB8_Struct));
    D_801E8498->unkB8[0].structPtr = block;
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
    D_801E849C += 2;
}

void func_801AB560(void) {
    D_801E8498_Struct *source;
    D_801E8498_Struct_UnkB8_Struct *block;
    D_801E847C_Struct_Unk44 *record;
    D_801E847C_Struct_Unk44_Words *words;
    s32 index; // The match needs this reused as the byte counter of the loop that clears words.
    s32 value; // The match needs one variable for both of the script's halfwords.
    s32 color;

    if (D_801E8480->unk4A & D_801E8480_STRUCT_UNK4A_FLAG_1000) {
        value = D_801E849C[1];
        source = func_801A11DC(value);
        if (source == D_801E8484->unk90) {
            goto end; // Repeating the last statement here and returning breaks the match.
        }
        D_801E849C++;
    } else {
        source = D_801E8498;
    }
    block = source->unkB8[0].structPtr;
    index = block->unk2;
    block->unk2 = index + 1;
    index %= block->unk0;
    block->unk8 = source->unk18.bytes[0];
    // The match needs the byte offset added first; indexing unk10 adds the header size to the index instead.
    record = GET_OFFSET(D_801E8498_Struct_UnkB8_Struct, block, index * sizeof(D_801E847C_Struct_Unk44))->unk10;
    record->unk0 = 1;
    record->unk2 = 0;
    value = D_801E849C[1];
    record->unk4 = GET_OFFSET(s16, D_801E849C, value);
    D_801E847C->unk20.words.unk18 = 0;
    D_801E847C->unk20.words.unk1C = 0;
    // The match needs index to count bytes; indexing the words makes gcc count down by one instead of four.
    words = &record->unk10.wordArrays.unk10;
    for (index = 0; index < (s32)sizeof(*words); index += sizeof(s32)) {
        *(s32 *)&words->bytes[index] = 0;
    }
    record->unk10.words.unk4.words[0] = D_801E8498->unk94.vx << 8;
    record->unk10.words.unk4.words[1] = D_801E8498->unk94.vy << 8;
    record->unk10.words.unk4.words[2] = D_801E8498->unk94.vz << 8;
    record->unk40 = source->unk8C.pad;
    record->unk48 = source->unk94.pad;
    // The match needs unkCC read in its own statement, before the two stores.
    color = source->unkCC;
    record->unk3C.word = 0;
    record->unk37 = 1;
    record->unk38.word =
        color & (D_801E8498_STRUCT_UNKCC_FLAG_2000000 | D_801E8498_STRUCT_UNKCC_MASK_FFFFFF);
end:
    D_801E849C += 2;
}

void func_801AB718(void) {
    D_801E8498_Struct_UnkB8_Struct *block;
    D_801E847C_Struct_Unk44 *record;
    D_801E8498_Struct_UnkD0 *entry;
    D_801E8FE8_Struct *matrices;
    // Holds two of the record's pointers and the matrix pointer too: the match needs one variable for all of them.
    s32 value;

    D_801E8480->unk3E = 0;
    D_801E847C->unk20.words.unk18 = 0;
    D_801E847C->unk20.words.unk1C = 0;
    D_801E847C->unk20.words.unk4 = D_801E8498->unkC8;
    D_801E847C->unk20.words.unk8 = D_801E8498->unkCA;
    D_801E847C->unk20.words.unk10 = func_801A13B4(D_801E8498->unk9C);
    block = D_801E8498->unkB8[0].structPtr;
    record = block->unk10;
    D_801E847C->unk44.ptr = record;
    D_801E847C->unk20.words.unk0 = block->unk0;
    D_801E847C->unk20.words.unk14 = block->unk8;
    for (; D_801E847C->unk20.words.unk0 > 0; record++, D_801E847C->unk44.ptr = record, D_801E847C->unk20.words.unk0--) {
        D_801E847C->unk40 = 0;
        value = (s32)record->unk4;
        if (value != 0) {
            D_801E849C = (s16 *)value;
            if (D_801E8480->unk45 != 0) {
                value = (s32)record->unk30;
                if (value == 0) {
                    continue;
                }
                D_801B4044[record->unk37]();
            } else {
                value = record->unk2;
                if (value > 0) {
                    value -= D_801E847C->unk20.words.unk4;
                    record->unk2 = value;
                } else {
                // The match needs the goto; with a do-while gcc loads the address of D_801B4058 before the loop.
                loop:
                    value = *D_801E849C;
                    D_801E8480->unk4A = value;
                    // The match needs the mask in its own statement.
                    value &= D_801E8480_STRUCT_UNK4A_MASK_FF;
                    D_801B4058[value]();
                    if (D_801E8480->unk3E == 0) {
                        goto loop;
                    }
                    value = D_801E8480->unk3E - D_801E847C->unk20.words.unk4;
                    record->unk2 += value;
                    D_801E8480->unk3E = 0;
                    record->unk4 = D_801E849C;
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
                D_801B4044[record->unk37]();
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
                        value -= D_801E847C->unk20.words.unk8;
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
                value = (s32)&D_801E847C->unk20.words.unk10->mtx;
                SetRotMatrix((MATRIX *)value);
                SetTransMatrix((MATRIX *)value);
                gte_ldv0(&D_801E847C->unkA0.sv);
                gte_rt();
                gte_mvlvtr();
                value = record->unk10.unk0.words[0] >> 4;
                D_801E847C->unkA0.words[1] = D_801E847C->unkA0.words[3] = D_801E847C->unkA0.words[4] = 0;
                D_801E847C->unkA0.words[0] = D_801E847C->unkA0.words[2] = value;
                SetRotMatrix(&D_801E847C->unkA0.mtx);
                if (D_801E847C->unk40 != 0) {
                    // The match needs this local; without it gcc adds the element's offset to the symbol.
                    matrices = D_801E8FE8;
                    SetMulRotMatrix(&matrices[1].mtx);
                }
                D_801E847C->unk90.words.unk0 = record->unk30;
                D_801E847C->unk90.words.unk4 = record->unk40;
                D_801E847C->unk90.words.unk8 = record->unk38.word;
                D_801E847C->unk90.words.unkC = record->unk48;
                func_801AB140();
            }
        }
    }
}

void func_801ABBC4(void) {
    D_801E847C_Struct_Unk44 *unk44;

    unk44 = D_801E847C->unk44.ptr;
    D_801E847C->unkA0.sv.vx = (unk44->unk10.words.unk4.words[0] >> 8) - D_801E847C->unk20.words.unk18;
    D_801E847C->unkA0.sv.vy = unk44->unk10.words.unk4.words[1] >> 8;
    D_801E847C->unkA0.sv.vz = (unk44->unk10.words.unk4.words[2] >> 8) - D_801E847C->unk20.words.unk1C;
}

void func_801ABC14(void) {
    D_801E847C_Struct_Unk44 *unk44 = D_801E847C->unk44.ptr;
    s32 angle = (unk44->unk10.words.unk4.words[2] >> 4) & 0xFFF;
    s32 radius = unk44->unk10.words.unk4.words[0] >> 4;
    s32 z = (rcos(angle) * radius) >> 16;
    s32 x = (rsin(angle) * radius) >> 16;

    D_801E847C->unkA0.sv.vx = unk44->unk42[0] + x - D_801E847C->unk20.words.unk18;
    D_801E847C->unkA0.sv.vy = unk44->unk42[1] + (unk44->unk10.words.unk4.words[1] >> 8);
    D_801E847C->unkA0.sv.vz = unk44->unk42[2] + z - D_801E847C->unk20.words.unk1C;
}

void func_801ABCD8(void) {
    D_801E847C_Struct_Unk44 *unk44 = D_801E847C->unk44.ptr;
    D_801E8498_Struct *entry = func_801A11DC(D_801E8498->unkB0.parts.unk6);
    s32 angle = (unk44->unk10.words.unk4.words[1] >> 4) & 0xFFF;
    // Holds the z offset first and the radius later: the match needs one variable for both.
    s32 value = (rsin(angle) * entry->unk94.vz) >> 12;
    s32 x;
    s32 y;

    D_801E847C->unkA0.sv.vz = unk44->unk42[2] + value;
    value = rcos(angle) * entry->unk94.vz;
    angle = (unk44->unk10.words.unk4.words[2] >> 4) & 0xFFF;
    x = (value * entry->unk94.vx / entry->unk94.vz) >> 4;
    x = (rcos(angle) * x) >> 20;
    D_801E847C->unkA0.sv.vx = unk44->unk42[0] + x - D_801E847C->unk20.words.unk18;
    y = (value * entry->unk94.vy / entry->unk94.vz) >> 4;
    y = (rsin(angle) * y) >> 20;
    D_801E847C->unkA0.sv.vy = unk44->unk42[1] + y - D_801E847C->unk20.words.unk1C;
}

void func_801ABE8C(void) {
    D_801E847C_Struct_Unk44 *unk44;

    unk44 = D_801E847C->unk44.ptr;
    unk44->unk0 = 0;
    D_801E849C = NULL;
    D_801E8480->unk3E = D_801E847C->unk20.half[2];
    unk44->unk30 = NULL;
    unk44->unk8 = NULL;
}

void func_801ABEC4(void) {
    D_801E8480->unk3E = (D_801E8480->unk4A >> 8) << 7;
    D_801E849C++;
}

void func_801ABEF0(void) {

    D_801E849C = (s16 *)((u8 *)D_801E849C + D_801E849C[1]);
}

void func_801ABF10(void) {
    s32 value = D_801E8480->unk4A >> 8;
    D_801E847C_Struct_Unk44 *unk44 = D_801E847C->unk44.ptr;

    unk44->unk2 += func_801A1674(value) << 7;
    D_801E849C++;
}

void func_801ABF74(void) {
    s16 flags = D_801E8480->unk4A;
    D_801E847C_Struct_Unk44 *unk44 = D_801E847C->unk44.ptr;
    // Holds the flag bits first and each source value later: the match needs one variable for both.
    s32 value = flags & (D_801E8480_STRUCT_UNK4A_FLAG_100 | D_801E8480_STRUCT_UNK4A_FLAG_200);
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
        if (value == D_801E8480_STRUCT_UNK4A_FLAG_100) {
            dst = unk44->unk10.halfArrays.unk10.bytes;
        } else {
            dst = unk44->unk10.halfArrays.unk18.bytes;
        }
        size = sizeof(s16);
        shift = 0;
    }
    // The match needs the limit in a local.
    limit = size * FUNC_801ABF74_COUNT;
    src = &D_801E849C[1];
    for (i = 0; i < limit; i += size) {
        if (flags < 0) {
            value = *src;
            if (value != D_801E849C_VALUE_7654) {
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
    D_801E849C = src;
}

void func_801AC038(void) {
    s16 flags = D_801E8480->unk4A;
    D_801E847C_Struct_Unk44 *unk44 = D_801E847C->unk44.ptr;
    s32 bits = flags & (D_801E8480_STRUCT_UNK4A_FLAG_100 | D_801E8480_STRUCT_UNK4A_FLAG_200);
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
        if (bits == D_801E8480_STRUCT_UNK4A_FLAG_100) {
            dst = unk44->unk10.halfArrays.unk10.bytes;
        } else {
            dst = unk44->unk10.halfArrays.unk18.bytes;
        }
        size = sizeof(s16);
        shift = 0;
    }
    // The match needs the limit in a local.
    limit = size * FUNC_801AC038_COUNT;
    src = &D_801E849C[1];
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
    D_801E849C = src;
}

void func_801AC170(void) {
    s32 i;
    s16 *src = &D_801E849C[1];
    u8 *dst = D_801E847C->unk44.ptr->unk10.unk0.bytes;
    s16 flags = D_801E8480->unk4A;
    s32 value;

    for (i = 0; i < 16; i += sizeof(s32)) {
        if (flags < 0) {
            value = *src;
            if (value != D_801E849C_VALUE_7654) {
                *(s32 *)&dst[i] += value << 8;
            }
            src++;
        }
        flags <<= 1;
    }
    D_801E849C = src;
}

void func_801AC1EC(void) {
    D_801E847C_Struct_Unk44 *unk44 = D_801E847C->unk44.ptr;

    unk44->unk42[0] = 0;
    unk44->unk42[1] = 0;
    unk44->unk42[2] = 0;
    D_801B4044[unk44->unk37]();
    unk44->unk42[0] = D_801E847C->unkA0.sv.vx + D_801E847C->unk20.words.unk18;
    unk44->unk42[1] = D_801E847C->unkA0.sv.vy;
    unk44->unk42[2] = D_801E847C->unkA0.sv.vz + D_801E847C->unk20.words.unk1C;
    D_801E849C++;
}

void func_801AC294(void) {
    D_801E847C->unk44.ptr->unk37 = 2;
    D_801E849C++;
}

void func_801AC2C4(void) {
    D_801E847C->unk44.ptr->unk37 = 3;
    D_801E8498->unkB0.parts.unk6 = D_801E849C[1];
    D_801E849C += 2;
}

void func_801AC2FC(void) {
    s32 value = D_801E8480->unk4A;
    D_801E847C_Struct_Unk44 *unk44 = D_801E847C->unk44.ptr;
    D_801E8498_Struct_UnkD0 *record;
    s32 *table;
    // The match needs this local; without it gcc drops the mask.
    s32 low = (value & 0xFF) - 7;

    unk44->unk4A = low;
    // The match needs the pointer to pass through the local that holds the parameter and the offset.
    value = (s32)func_801A1768(value >> 8);
    record = (D_801E8498_Struct_UnkD0 *)value;
    // The match needs the table read before the stores.
    table = D_801E847C->unkF0.fields.unkC.wordPtr;
    unk44->unk8 = record;
    unk44->unkC = record;
    unk44->unk4C = table;
    value = record->unk0;
    unk44->unk30 = GET_OFFSET(s32, D_801E847C->unkF0.fields.unkC.wordPtr, value);
    unk44->unk34 = D_801E8498->unkCA;
    D_801E849C++;
}

void func_801AC39C(void) {
    D_801E847C_Struct_Unk44 *unk44 = D_801E847C->unk44.ptr;
    s32 value;

    unk44->unk38.bytes[0] = D_801E8480->unk4A >> 8;
    // The match needs the cast and the local assigned twice; otherwise gcc makes the shift unsigned.
    value = (u16)D_801E849C[1];
    unk44->unk38.bytes[1] = value;
    value >>= 8;
    unk44->unk38.bytes[2] = value;
    D_801E849C += 2;
}

void func_801AC3F0(void) {
    D_801E847C_Struct_Unk44 *unk44 = D_801E847C->unk44.ptr;
    s32 value;

    unk44->unk3C.bytes[0] = D_801E8480->unk4A >> 8;
    // The match needs the cast and the local assigned twice; otherwise gcc makes the shift unsigned.
    value = (u16)D_801E849C[1];
    unk44->unk3C.bytes[1] = value;
    value >>= 8;
    unk44->unk3C.bytes[2] = value;
    D_801E849C += 2;
}

void func_801AC444(void) {
    D_801E847C_Struct_Unk44 *unk44 = D_801E847C->unk44.ptr;
    // The match needs the cast; without it gcc loads the value sign-extended.
    D_801E8498_Struct *target = func_801A11DC((u16)D_801E849C[1]);

    unk44->unk10.words.unk4.words[2] =
        func_801A2194(unk44->unk10.words.unk4.words[0], unk44->unk10.words.unk4.words[2], target->unk94.vx << 8,
                      target->unk94.vz << 8)
        << 4;
    D_801E849C += 2;
}

void func_801AC4BC(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801E849C[1] < value) {
        D_801E849C += 3;
    } else {
        // The offset is in bytes.
        value = D_801E849C[2];
        D_801E849C = (s16 *)((u8 *)D_801E849C + value);
    }
}

void func_801AC518(void) {
    s32 value = D_801E8480->unk4A >> 8;
    D_801E847C_Struct_Unk44 *unk44 = D_801E847C->unk44.ptr;
    D_801E8498_Struct_UnkD0 *record;

    if (value & (D_801E8480_STRUCT_UNK4A_FLAG_8000 >> 8)) {
        value = func_801A16CC(value & (D_801E8480_STRUCT_UNK4A_MASK_7F00 >> 8));
    }
    record = &unk44->unkC[value];
    unk44->unk8 = record;
    // The match needs the offset in the same local as the index.
    value = record->unk0;
    unk44->unk30 = GET_OFFSET(s32, unk44->unk4C, value);
    unk44->unk34 = record->unk4;
    D_801E849C++;
}

void func_801AC5AC(void) {
    D_801E847C->unk44.ptr->unk34 = 0x7F80;
    D_801E849C++;
}

void func_801AC5D4(void) {
    s16 *src = &func_801A11DC(D_801E849C[1])->unk94.vx;
    s32 *dst = D_801E847C->unk44.ptr->unk10.words.unk4.words;
    s16 flags = D_801E8480->unk4A << 1;
    s32 i;

    // The match needs flags shifted in the loop header; at the end of the body it lands before the pointer steps.
    for (i = 0; i < FUNC_801AC5D4_COUNT; i++, flags <<= 1) {
        if (flags < 0 && src[i] != 0) {
            dst[i] += func_801A1674(src[i]) << 8;
        }
    }
    D_801E849C += 2;
}

void func_801AC6A4(void) {
    s32 value = D_801E8480->unk4A >> 8;
    D_801E847C_Struct_Unk44 *unk44 = D_801E847C->unk44.ptr;

    func_801A1B14(value);
    unk44->unk40 = D_801E847C->unkF0.fields.unkC.word;
    unk44->unk48 = func_801A1B8C(value);
    D_801E849C++;
}

void func_801AC724(void) {
    D_801E847C_Struct_Unk44 *unk44 = D_801E847C->unk44.ptr;
    D_801E8498_Struct *target = func_801A11DC(D_801E849C[1]);
    s16 flags = D_801E8480->unk4A;
    s16 *src = &target->unk94.vx;
    D_801E847C_Struct_Unk44_Words *dst;
    s32 i;

    if (flags & D_801E8480_STRUCT_UNK4A_FLAG_8000) {
        dst = &unk44->unk10.unk0;
        src = &target->unk8C.vx;
    } else {
        dst = &unk44->unk10.words.unk4;
        flags <<= 1;
    }
    // The match needs i to count bytes; indexing dst->words makes gcc walk two pointers.
    for (i = 0; i < FUNC_801AC724_SIZE; i += sizeof(s32)) {
        if (flags < 0) {
            *(s32 *)&dst->bytes[i] = *src << 8;
        }
        src++;
        flags <<= 1;
    }
    D_801E849C += 2;
}

void func_801AC7E4(void) {
    D_801E847C_Struct_Unk44 *unk44 = D_801E847C->unk44.ptr;
    D_801E8498_Struct *target = func_801A11DC(D_801E849C[1]);
    s16 *dst = unk44->unk10.halves.unk12;
    s16 flags = D_801E8480->unk4A << 1;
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
    D_801E849C += 2;
}

void func_801AC878(void) {
}

void func_801AC880(void) {
    u8 *list; // The match needs the local; indexing D_801E8528 directly changes the registers.

    D_801E847C->unk0 = 0;
    D_801E847C->unk4 = D_801E8484->unk7C;
    list = D_801E8528;
    while (list[D_801E847C->unk0] != D_801E8528_VALUE_FF) {
        D_801E8480->unk42 = list[D_801E847C->unk0];
        // The match needs the byte offset added first, here and for unk38; indexing swaps the operands.
        D_801E8498 = GET_OFFSET(D_801E8498_Struct, D_801E8484->unk90,
                                D_801E8480->unk42 * sizeof(D_801E8498_Struct));
        D_801E8480->unk4C = GET_OFFSET(u32, D_801E8480->unk38,
                                        (D_801E8498->unk48 & D_801E8498_STRUCT_UNK48_MASK_FFF) * sizeof(u32));
        if (D_801E8498->unk4C & D_801E8498_STRUCT_UNK4C_FLAG_1) {
            D_801E847C->unk4 = D_801E8484->unk7C;
            D_801E8484->unk7C = D_801E8484->unkD8.word | D_801E8484_STRUCT_UNK7C_FLAG_80000000;
            D_801B40B8[D_801E8498->unk1C]();
            D_801E8484->unkD8.word = D_801E8484->unk7C;
            D_801E8484->unk7C = D_801E847C->unk4;
        } else {
            D_801E8484->unk7C |= D_801E8484_STRUCT_UNK7C_FLAG_80000000;
            D_801B40B8[D_801E8498->unk1C]();
        }
        D_801E847C->unk0++;
    }
}

void func_801ACA38(void) {
    D_801E849C++;
}

void func_801ACA50(void) {

    D_801E849C = (s16 *)((u8 *)D_801E849C + D_801E849C[1]);
}

void func_801ACA70(void) {
    s32 index = D_801E8498->unk44[D_801E8480->unk43]++;
    // The compiled code only matches the original with both values read before the store.
    s16 *next = D_801E849C + 2;
    s32 value = D_801E849C[1];

    D_801E8498->unk24[D_801E8480->unk43][index] = next;
    // The offset is in bytes.
    D_801E849C = (s16 *)((u8 *)D_801E849C + value);
}

void func_801ACAD8(void) {
    s32 index = --D_801E8498->unk44[D_801E8480->unk43];

    D_801E849C = D_801E8498->unk24[D_801E8480->unk43][index];
}

void func_801ACB34(void) {
    s32 value = D_801E849C[1];

    D_801E8498->unk20[D_801E8480->unk4A >> 14] = value;
    D_801E849C += 2;
}

void func_801ACB74(void) {
    D_801E849C += 2;
}

void func_801ACB8C(void) {
    D_801E849C += 2;
}

void func_801ACBA4(void) {
    // The compiled code only matches the original with both values read first.
    s32 index = D_801E849C[1];
    s32 value = D_801E849C[2];

    D_801E848C->unk14.bytes[index] = value;
    D_801E849C += 3;
}

void func_801ACBD8(void) {
    s32 value = --D_801E8498->unk20[D_801E8480->unk4A >> 14];

    if (value != 0) {
        // The offset is in bytes.
        value = D_801E849C[1];
        D_801E849C = (s16 *)((u8 *)D_801E849C + value);
    } else {
        D_801E849C += 2;
    }
}

void func_801ACC38(void) {
    s32 index = D_801E849C[1]; // the compiled code only matches the original with the index read first

    if (--D_801E848C->unk14.bytes[index] != 0) {
        // The offset is in bytes.
        D_801E849C = (s16 *)((u8 *)D_801E849C + D_801E849C[2]);
    } else {
        D_801E849C += 3;
    }
}

void func_801ACC98(void) {
    D_801E8498->unk12 = D_801E849C[1];
    D_801E849C += 2;
}

void func_801ACCBC(void) {
    D_801E8498->unk12 = D_801E849C[1] + D_801E8498->unk18.bytes[3];
    D_801E849C += 2;
}

void func_801ACCE8(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801E849C[1] < value) {
        D_801E849C += 3;
    } else {
        // The offset is in bytes.
        value = D_801E849C[2];
        D_801E849C = (s16 *)((u8 *)D_801E849C + value);
    }
}

void func_801ACD44(void) {
}

void func_801ACD4C(void) {
}

void func_801ACD54(void) {
    u16 value = D_801E8480->unk4A;

    if (value & D_801E8480_STRUCT_UNK4A_FLAG_8000) {
        D_801E8498->unk18.bytes[3] = D_801E8484->unkC0->slot;
    } else if (value & D_801E8480_STRUCT_UNK4A_FLAG_1000) {
        D_801E8498->unk18.bytes[3] = D_801E849C[1];
        D_801E849C++;
    } else {
        D_801E8498->unk18.bytes[3] = D_801E848C->unk48[0];
    }
    D_801E849C++;
}

void func_801ACDFC(void) {
    D_801E849C++;
}

void func_801ACE14(void) {
    D_801E8494->unk6 = D_801E849C[1];
    D_801E849C += 2;
}

void func_801ACE44(void) {
    D_801E8498->unk48 = D_801E849C[1];
    D_801E849C += 2;
}

void func_801ACE68(void) {
}

void func_801ACE70(void) {
    s32 count;

    func_801A1188(D_801E849C[1]);
    count = D_801E849C[2]; // the compiled code only matches the original with the count read before the stores
    D_801E8498->unkB8[0].ptr = D_801E849C + 3;
    D_801E8498->unkB8[1].ptr = NULL;
    D_801E8498->unkB8[2].word = 0;
    D_801E8498->unkB8[3].word = 0;
    D_801E849C += count + 3;
}

void func_801ACED8(void) {
    s32 count;

    func_801A1188(D_801E849C[1]);
    count = D_801E849C[2]; // the compiled code only matches the original with the count read before the stores
    D_801E8498->unkB8[0].ptr = D_801E849C + 3;
    D_801E8498->unkB8[1].ptr = NULL;
    D_801E849C += count + 3;
}

void func_801ACF38(void) {
    s32 size;

    if (D_801E849C[1] == 0) {
        size = func_801A61F8(&D_801E849C[2]);
        D_801E849C = (s16 *)((u8 *)D_801E849C + size) + 2;
    }
}

void func_801ACF8C(void) {
}

void func_801ACF94(void) {
    EffectAnim *anim = D_801E8484->unkCC;
    SubEntry *part = anim->parts;
    s32 count = anim->unk010;
    // The match needs one local for the byte searched for, the part's unk3 and the offset, and one for the part's
    // unk0 and unk2; with more, gcc picks other registers.
    s32 value = D_801E8498->unk18.bytes[3];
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
    switch (D_801E8480->unk4A >> 9) {
    case 4:
        if (D_800ED148.entities[D_801E8498->unk18.bytes[3]].flagsBackup & BATTLE_ENTITY_FLAG_BIT_13) {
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
    value = D_801E849C[1];
    D_801E849C = (s16 *)((u8 *)D_801E849C + value);
    return;

skip:
    D_801E849C += 2;
}

void func_801AD0D4(void) {
    EffectAnimSet *animSet = D_801E8484->unkC0;
    s32 value;
    u8 flags;

    // The match needs the goto: a return or a second copy of either ending compiles to other branches.
    switch (D_801E8480->unk4A >> 9) {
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
        value = D_801E8484->unkD0;
        if (value == D_801E8484->unkD1) {
            goto skip;
        }
        break;
    default:
        if (D_801E8484->unkD0 == 0) {
            goto skip;
        }
        break;
    }
    // The offset is in bytes.
    value = D_801E849C[1];
    D_801E849C = (s16 *)((u8 *)D_801E849C + value);
    return;

skip:
    D_801E849C += 2;
}

void func_801AD1C8(void) {
    s16 *p = D_801E849C;
    s32 value = p[1];

    p += 2;
    D_801E849C = p;
    value <<= 16;
    D_801E8484->unk74.ptr = D_801E8484->unk70 + value;
}

void func_801AD1F8(void) {
    s32 unused[2]; // never used, but the match needs its stack space
    D_801E8480_Struct *entry;
    s32 value = (u16)D_801E849C[1]; // the low half must not be sign-extended
    s32 flags;
    u8 *base;

    // The match needs the cast; without it gcc loads the high half as signed.
    value |= (u16)D_801E849C[2] << 16;
    // The match needs D_801E8480 loaded into the same local here and below.
    entry = D_801E8480;
    flags = entry->unk4A;
    if (flags & D_801E8480_STRUCT_UNK4A_FLAG_8000) {
        base = (u8 *)D_801E7F18[1];
        base += ((D_801E7F18_Struct *)base)->unk1C;
    } else {
        base = (u8 *)func_801A0000; // the start of this overlay, which the offset counts from
    }
    // The match needs the shifted bits stored back before the switch.
    flags = (flags & D_801E8480_STRUCT_UNK4A_MASK_7000) >> 12;
    switch (flags) {
    case 1:
        D_801E8484->unkB8 = GET_OFFSET(u8, base, value);
        break;
    case 2:
        D_801E8484->unkD4 = GET_OFFSET(u8, base, value);
        entry = D_801E8480;
        value = D_801E849C[3] << 7;
        D_801E8484->unkDC = value;
        D_801E8484->unkD8.ptr = D_801E8484->unkD4 + entry->unk40.bytes[1] * value;
        break;
    default:
        D_801E8484->unk70 = D_801E8484->unk74.ptr = GET_OFFSET(u8, base, value);
        break;
    }
    D_801E849C += 4;
}

void func_801AD2F8(void) {
    EffectAnim *anim = D_801E8484->unkCC;
    SubEntry *part = anim->parts;
    s32 count = (s8)anim->unk010; // The original reads this byte as signed, unlike the shared type.
    s32 value;

    if (D_801E8480->unk4A >> 12 == FUNC_801AD2F8_VALUE_8) {
        func_800C00D8(part, count);
    } else {
        value = D_801E8498->unk18.bytes[3];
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
    D_801E849C++;
}

void func_801AD39C(void) {
}

void func_801AD3A4(s32 arg0, s32 arg1) {
    BattleEffectSlot *slot = &D_800EF2D0[arg0];
    s16 *entry = &D_801E848C->unk4E[arg0];
    s32 i;

    // The match needs both arrays walked by pointer in this order, and the entry read into an s32 first.
    for (i = 0; i < arg1; entry++, i++, slot++) {
        s32 value = *entry;

        if (!(value & D_801E848C_STRUCT_UNK4E_FLAG_4)) {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801AD420(void) {
    s32 side = 0;
    s32 first;
    s32 count;
    s32 mode;
    s32 value;
    BattleEffectSlot *slot;

    value = D_801E8484->unk90->unk18.bytes[3];
    if (value < FUNC_801AD420_COUNT) {
        side = -1;
    }
    // The match needs the flag in the same local as the byte above.
    value = BATTLE_SLOT_FLAG_UNK04;
    mode = D_801E849C[1];
    switch (mode) {
    case 5:
        // The match needs this loop and the two below to count down and step the pointer.
        for (slot = D_800EF2D0, count = D_800EF2D0_COUNT; count > 0; count--, slot++) {
            slot->flags |= value;
        }
        break;
    case 4:
        func_801AD3A4(0, D_800EF2D0_COUNT);
        break;
    case 3:
        if (side == 0) {
            first = 0;
            count = FUNC_801AD420_COUNT;
        } else {
            first = FUNC_801AD420_COUNT;
            count = D_800EF2D0_COUNT - FUNC_801AD420_COUNT;
        }
        for (slot = &D_800EF2D0[first]; count > 0; count--, slot++) {
            slot->flags |= value;
        }
        break;
    case 2:
        if (side == 0) {
            first = 0;
            count = FUNC_801AD420_COUNT;
        } else {
            first = FUNC_801AD420_COUNT;
            count = D_800EF2D0_COUNT - FUNC_801AD420_COUNT;
        }
        func_801AD3A4(first, count);
        break;
    case 1:
        if (side != 0) {
            first = 0;
            count = FUNC_801AD420_COUNT;
        } else {
            first = FUNC_801AD420_COUNT;
            count = D_800EF2D0_COUNT - FUNC_801AD420_COUNT;
        }
        for (slot = &D_800EF2D0[first]; count > 0; count--, slot++) {
            slot->flags |= value;
        }
        break;
    default:
        if (side != 0) {
            first = 0;
            count = FUNC_801AD420_COUNT;
        } else {
            first = FUNC_801AD420_COUNT;
            count = D_800EF2D0_COUNT - FUNC_801AD420_COUNT;
        }
        func_801AD3A4(first, count);
        break;
    }
    D_801E849C += 2;
}

void func_801AD5D4(void) {
}

void func_801AD5DC(void) {
    func_801AD5DC_value value;
    s32 xy;
    u16 z;
    s32 targetXy;
    u16 targetZ;
    s32 id;
    func_801AD5DC_source source;
    D_801E8498_Struct *target;

    switch (D_801E8480->unk4A >> 12) {
    case 8:
        func_800BD594();
        break;
    case 1:
        value.file = D_801E7F18[0];
        func_800C3BE0((u8 *)value.file + value.file->unk20);
        break;
    case 2:
        value.file = D_801E7F18[0];
        id = ((u8 *)D_801E849C)[2];
        D_801E848C->unk168[id] =
            startVibration((u8 *)value.file + value.file->unk24, ((u8 *)D_801E849C)[3] + 1, 0x80);
        break;
    case 3:
        for (value.word = 0; value.word < D_801E848C_STRUCT_UNK168_COUNT; value.word++) {
            id = D_801E848C->unk168[value.word];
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
        if (!(D_801E8494->unk8.half[0] & D_801E8494_STRUCT_UNK8_FLAG_2000)) {
            source.entry = D_801E8498;
            value.vector = &D_800E3D70;
            // The match needs vx and vy copied as one word, here and below.
            xy = *(s32 *)&source.entry->unk94.vx;
            z = source.entry->unk94.vz;
            *(s32 *)&value.vector->vx = xy;
            value.vector->vz = z;
            D_800FA500 = source.entry->unk8C.vx;
            D_800F02A0 = source.entry->unk8C.vy;
            source.args = D_801E849C + 1;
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
    D_801E849C += 2;
}

void func_801AD840(void) {
    // The match needs a pointer to the field, stepped separately; indexing drops the D_801E849C reload.
    s16 **dest = &D_801E8498->unkB8[0].ptr;

    dest += D_801E849C[1];
    *dest = D_801E849C + 3;
    D_801E849C += D_801E849C[2] + 3;
}

void func_801AD888(void) {
    s32 value = D_801E849C[1];

    if (value & FUNC_801AD888_FLAG_8000) {
        // The match needs the mask and the complement as separate steps on the same local.
        value &= FUNC_801AD888_MASK_7FFF;
        value = ~value;
        D_801E8494->unk8.half[0] &= value;
    } else {
        value &= FUNC_801AD888_MASK_7FFF;
        D_801E8494->unk8.half[0] |= value;
    }
    D_801E849C += 2;
}

void func_801AD8F0(void) {
    D_801E8498_Struct *temp = D_801E8498;
    s16 val96;
    s16 val98;

    D_801E849C++;
    D_800F02C0.unk0 = temp->unk94.vx;
    // The match needs both values read before either is stored.
    val96 = temp->unk94.vy;
    val98 = temp->unk94.vz;
    D_800F02C0.unk2 = val96;
    D_800F02C0.unk4 = val98;
}

void func_801AD92C(void) {
    // The match needs one local for the opcode word, the index and the offsets into the table.
    u32 word;
    // The match needs one local for the file number and the script word read again at the end.
    s32 file;
    s32 entry;
    // The match needs the table offset in a local for both its first and its last use.
    s32 offset;
    u8 *dst;
    u8 *base;

    if (D_801E9364 != 0) {
        D_801E8480->unk3E = D_801E8498->unkC8;
        return;
    }
    word = D_801E8480->unk4A;
    D_801E9364 = 0xFF;
    if (word & D_801E8480_STRUCT_UNK4A_FLAG_8000) {
        word &= FUNC_801AD92C_MASK_7FFF;
        file = word >> 9;
        dst = D_801E8484->unkB8;
        if (file & FUNC_801AD92C_FLAG_20) {
            file &= FUNC_801AD92C_MASK_1F;
            file += FUNC_801AD92C_VALUE_363;
            // The match needs this goto; an else around the three lines at the end of the branches
            // makes gcc keep D_801E8484 in a register.
            goto load;
        }
    } else {
        file = word >> 9;
        entry = (u16)D_801E849C[1]; // the high byte must not be sign-extended
        word = entry & 0xFF;
        entry >>= 8;
        if (word == FUNC_801AD92C_VALUE_FF) {
            dst = D_801E8484->unkB8;
        } else if (word & FUNC_801AD92C_FLAG_80) {
            dst = (u8 *)D_801E7F18[word & FUNC_801AD92C_MASK_7F];
            entry <<= 12; // the match needs this as its own step
            dst += entry;
        } else {
            dst = (u8 *)D_801E7F18[word];
            if ((entry & 0xFF) != FUNC_801AD92C_VALUE_FF) {
                // The match needs each step of the lookup on its own.
                base = (u8 *)&D_801B3D38;
                offset = D_801B3D38.unk1C;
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
    file += D_801E8484->unkA2;
    D_801E7F18[file] = (D_801E7F18_Struct *)dst;
    file += D_801E8484->unkA0;
load:
    D_801E8484->unkB4 = (u16 *)dst;
    file &= 0xFFFF; // the match needs this as its own step
    func_8009B5C4(file, dst, 0, func_801ADAF4);
    file = (s16)D_801E8480->unk4A; // the sign bit is the flag tested above
    if (file > 0) {
        D_801E849C += 2;
    } else {
        D_801E849C++;
    }
}

static void func_801ADAF4(s32 arg0) {
    D_801E9364 = 0;
}

void func_801ADB00(void) {
    // The script holds a single byte at this position.
    D_801E8484->unkA2 = ((u8 *)D_801E849C)[2];
    D_801E849C += 2;
}

void func_801ADB30(void) {
    if (D_801E9365 == 0) {
        D_801E8480->unk3E = D_801E8498->unkC8;
    } else {
        func_800B2FF8(D_801E8484->unkB8, &D_801E9365);
        D_801E849C++;
    }
}

void func_801ADBA0(void) {
    if (D_801E9364 == 0 && D_801E9365 != 0) {
        D_801E849C++;
    } else {
        D_801E8480->unk3E = D_801E8498->unkC8;
    }
}

void func_801ADC00(void) {
    // The match needs one local reused for the script word and then the index.
    s32 value = D_801E8480->unk4A;

    if (value & D_801E8480_STRUCT_UNK4A_FLAG_8000) {
        D_801E8480->unk45 = -1;
    }
    if (value & D_801E8480_STRUCT_UNK4A_FLAG_4000) {
        D_801E8480->unk45 = 0;
    }
    value = D_801E8480->unk44;
    D_801E84A8[value] |= D_801E84A8_FLAG_80;
    D_801E849C++;
}

void func_801ADC78(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801E849C++;
}

void func_801ADC9C(void) {
    // The match needs these four reads made up front, in this order.
    s32 index = D_801E8498->unk18.bytes[3];
    BattleEffectSlot *slot = D_801E848C->unk60[index];
    s32 flags = D_801E849C[1];
    s32 value = D_801E848C->unk4E[index];

    switch (D_801E8480->unk4A >> 12) {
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
    D_801E849C += 2;
}

void func_801ADD5C(void) {
    BattleEffectSlot *slot = D_801E848C->unk60[D_801E8498->unk18.bytes[3]];
    s32 value = D_801E849C[1];

    if (D_801E8480->unk4A >> 9 ? slot->unk026 < value : slot->unk026 > value) {
        // The offset is in bytes.
        value = D_801E849C[2];
        D_801E849C = (s16 *)((u8 *)D_801E849C + value);
    } else {
        D_801E849C += 3;
    }
}

void func_801ADDF8(void) {
    BattleTint *tint = D_800EF738;
    // The match needs the count set once before the branch, and loops that count down and walk a pointer.
    s32 count = 4;

    if (D_801E8480->unk4A & D_801E8480_STRUCT_UNK4A_FLAG_8000) {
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
    D_801E849C++;
}

void func_801ADE70(void) {
    // The script holds a byte offset into the struct, and the value there is a byte or a halfword.
    u8 *dest = (u8 *)D_801E8498;
    s32 value;

    dest += D_801E849C[1];
    // The match needs the value in a local and the D_801E849C update in both branches.
    if (D_801E8480->unk4A >> 9 == 1) {
        value = D_801E849C[2];
        *(s16 *)dest = value;
        D_801E849C += 3;
    } else {
        value = D_801E849C[2];
        *dest = value;
        D_801E849C += 3;
    }
}

void func_801ADED0(void) {
    D_801E849C += 2;
}

void func_801ADEE8(void) {
    D_801E849C += 3;
}

void func_801ADF00(void) {
    s32 flags = D_801E8480->unk4A;
    s32 value;
    func_801ADF00_limit limit;

    /**
     * Bits 12 to 14 are an index into unk50, whose entries are four bytes, so shifting by 10 gives a byte offset.
     * The match needs this single shift; shifting by 12 and then indexing or scaling makes it unsigned.
     */
    value = (flags & D_801E8480_STRUCT_UNK4A_MASK_7000) >> 10;
    limit.entry = D_801E8498->unk50;
    limit.entry = GET_OFFSET(D_801E8498_Struct_Unk50, limit.entry, value);
    value = limit.entry->half.unk2;
    limit.ptr = D_801E849C;
    limit.word = limit.ptr[1];
    if (flags & D_801E8480_STRUCT_UNK4A_FLAG_8000) {
        limit.word = limit.word < value;
    } else {
        limit.word = value < limit.word;
    }
    if (limit.word) {
        D_801E849C += 3;
    } else {
        // The offset is in bytes.
        D_801E849C = (s16 *)((u8 *)D_801E849C + D_801E849C[2]);
    }
}

void func_801ADF8C(void) {
    s32 end = D_801E849C[1];
    s32 start = D_801E848C->unk38;
    s32 count = end - start;
    D_801E8498_Struct *entry;

    if (count > 0) {
        entry = &D_801E8484->unk90[start];
        // The match needs the loop to count down and walk a pointer.
        for (; count > 0; count--) {
            entry->unk0[0] = 0;
            entry++;
        }
        D_801E848C->unk38 = end;
    }
    D_801E849C += 2;
}

void func_801AE000(void) {
    EffectAnimSet *animSet;

    switch (D_801E8480->unk4A >> 12) {
    case 3:
        func_800D056C(0);
        D_801E849C++;
        break;
    case 2:
        func_800B8FE4(D_801E849C[1]);
        D_801E849C += 2;
        break;
    case 1:
        func_800B9048(D_801E849C[1]);
        D_801E849C += 2;
        break;
    default:
        animSet = D_801E8484->unkC0;
        animSet->unk00B = D_801E849C[1] + 1;
        animSet->unk009 = D_801E849C[2];
        D_801E849C += 3;
        break;
    }
}

void func_801AE110(void) {
    BattleEffectSlot *slot = D_801E848C->unk60[D_801E8498->unk18.bytes[3]];
    s32 parts = D_801E849C[1];

    if (D_801E8480->unk4A & D_801E8480_STRUCT_UNK4A_FLAG_8000) {
        // The match needs the inverted mask stored back into the local.
        parts = ~parts;
        slot->unk07C &= parts;
    } else {
        slot->unk07C |= parts;
    }
    D_801E849C += 2;
}

void func_801AE18C(void) {
}

void func_801AE194(void) {
}

void func_801AE19C(void) {
}

#ifdef NON_MATCHING
void func_801AE1A4(void) {
    s16 *script = D_801E849C;
    D_801E848C_Struct *value = D_801E8480->unk0.unk10;
    s32 mask = script[1];

    switch (D_801E8480->unk4A >> 12) {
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
            D_801E8480->unk3E = D_801E8498->unkC8;
        } else {
            script += 2;
        }
        break;
    case 5:
        if (value->unk2 & mask) {
            script += 2;
        } else {
            D_801E8480->unk3E = D_801E8498->unkC8;
        }
        break;
    }
    D_801E849C = script;
}
#else
INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AE1A4);
#endif

static void func_801AE2B4(void) {
    s32 value = D_801E8498->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801E849C[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801E8480->unk4A >> 12) {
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
        D_801E8498->unk4A = value;
        break;
    default:
        value |= mask;
        D_801E8498->unk4A = value;
        break;
    jump:
        value = D_801E849C[2];
        D_801E849C = (s16 *)((u8 *)D_801E849C + value);
        return;
    skip:
        D_801E849C += 3;
        return;
    set_unk3E:
        D_801E8480->unk3E = D_801E8498->unkC8;
        return;
    }
    D_801E849C += 2;
}

void func_801AE3D0(void) {
    D_801E8498_Struct *target = func_801A11DC(D_801E849C[1]);
    s32 bits = D_801E849C[2] & FUNC_801AE3D0_MASK_3FFF;

    bits &= target->unk4A;
    if (D_801E8480->unk4A & D_801E8480_STRUCT_UNK4A_FLAG_1000 ? bits != 0 : bits == 0) {
        D_801E8480->unk3E = D_801E8498->unkC8;
    } else {
        D_801E849C += 3;
    }
}

void func_801AE47C(void) {
    D_801E849C += 2;
}

void func_801AE494(void) {
    // The match needs both variables reused for an address and then a number, so both are integers.
    intrptr_t value = D_801E849C[1];
    intrptr_t limit = (intrptr_t)&D_801E8498->unk8C.vx;

    value += limit; // the script holds a byte offset from unk8C
    value = *(s16 *)value;
    limit = D_801E849C[2];
    if (limit >= value) {
        D_801E8480->unk3E = D_801E8498->unkC8;
    } else {
        D_801E849C += 3;
    }
}

void func_801AE4E8(void) {
    // The match needs both variables reused for an address and then a number, so both are integers.
    intrptr_t value = D_801E849C[1];
    intrptr_t limit = (intrptr_t)&D_801E8498->unk8C.vx;

    value += limit; // the script holds a byte offset from unk8C
    value = *(s16 *)value;
    limit = D_801E849C[2];
    if (value >= limit) {
        D_801E8480->unk3E = D_801E8498->unkC8;
    } else {
        D_801E849C += 3;
    }
}

void func_801AE53C(void) {
    s32 offset = D_801E849C[1]; // the script holds a byte offset from unk8C
    u8 *other = (u8 *)func_801A11DC(D_801E849C[2]);
    D_801E8498_Struct *entry = D_801E8498;
    // The match needs this variable reused for an address and then a number, so it is an integer.
    intrptr_t value = (intrptr_t)entry;

    other += offset;
    value += offset;
    value = ((D_801E8498_Struct *)value)->unk8C.vx;
    if (value >= ((D_801E8498_Struct *)other)->unk8C.vx) {
        D_801E8480->unk3E = entry->unkC8;
    } else {
        D_801E849C += 3;
    }
}

void func_801AE5C4(void) {
    u8 *base = (u8 *)D_801E8498;
    s16 *script = D_801E849C;
    s32 value = script[1]; // the match needs this local reused for both offsets and the value
    s32 max;

    base += value; // the script holds a byte offset from unk8C
    value = ((D_801E8498_Struct *)base)->unk8C.vx;
    max = script[3]; // the match needs this read before the first comparison
    if (value >= script[2] && value <= max) {
        // The offset is in bytes.
        value = script[4];
        D_801E849C = (s16 *)((u8 *)script + value);
    } else {
        D_801E849C += 5;
    }
}

void func_801AE630(void) {
    s32 mask = D_801E849C[1];

    if (D_801E8480->unk4A & D_801E8480_STRUCT_UNK4A_FLAG_8000) {
        mask = ~mask;
        D_801E8498->unk4C &= mask;
    }
    D_801E849C += 2;
    D_801E8498->unk4C |= mask;
}

void func_801AE690(void) {
}

void func_801AE698(void) {
    D_801E849C++;
}

void func_801AE6B0(void) {
    D_801E8498->unk18.bytes[0] = D_801E849C[1];
    D_801B3ECC[D_801E8498->unk18.bytes[0]]();
    D_801E849C += 2;
}

void func_801AE724(void) {
    D_801E8498_Struct_Unk50 *ptr = D_801E8498->unk50;
    s32 value = 0; // the match needs this local reused for the cleared value and the table index
    s32 i;

    // The match needs the pointer walk; indexing the array makes gcc clear it backwards.
    for (i = 0; i < D_801E8498_STRUCT_UNK50_COUNT; i++) {
        ptr->word = value;
        ptr++;
    }
    value = D_801E8498->unk18.bytes[0];
    D_801B3ECC[value]();
    func_801A3D34();
    D_801E849C++;
}

void func_801AE7A4(void) {
    s16 flags = D_801E8480->unk4A;
    // The match needs the first table entry's index subtracted from the pointer, not from the index.
    u8 *ptr = &D_801B422C[flags & D_801E8480_STRUCT_UNK4A_MASK_1FF];
    // The match needs one local for the table byte, the byte offsets, the mode and the script values.
    s32 value = ptr[-FUNC_801AE7A4_OFFSET];
    func_801AE7A4_src src;
    u8 *dst;
    s32 shift;
    s32 size;
    s32 limit;
    s32 next;
    s32 i;

    D_801E847C->unkD0.words[5] = value;
    value = (value & FUNC_801AE7A4_MASK_F) * sizeof(D_801B423C_Struct);
    src.entry = GET_OFFSET(D_801B423C_Struct, D_801B423C, value);
    value = src.entry->unk0;
    shift = src.entry->unk1;
    size = src.entry->unk2;
    D_801E847C->unkD0.words[4] = src.entry->unk3;
    dst = (u8 *)D_801E8498 + value;
    src.ptr = &D_801E849C[1];
    limit = size * FUNC_801AE7A4_COUNT;
    value = D_801E847C->unkD0.words[5] >> 4;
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
            if (value != D_801E849C_VALUE_7654) {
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
            if (value != D_801E849C_VALUE_7654) {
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
    D_801E849C = src.ptr;
    value = D_801E847C->unkD0.words[4];
    if (value == 1) {
        D_801B3ECC[D_801E8498->unk18.bytes[0]]();
        func_801A3D34();
    }
    if (value == 2) {
        func_801B00E0();
    }
}

void func_801AEBF8(void) {
    SVECTOR *pos = &D_801E848C->unk60[D_801E8498->unk18.bytes[3]]->pos;
    s32 value = D_801E849C[1];

    if (value != D_801E849C_VALUE_7654) {
        value += pos->vx;
        D_801E8498->unk50[3].word = value << 16;
    }
    value = D_801E849C[2];
    if (value != D_801E849C_VALUE_7654) {
        value += pos->vy;
        D_801E8498->unk50[4].word = value << 16;
    }
    value = D_801E849C[3];
    if (value != D_801E849C_VALUE_7654) {
        value += pos->vz;
        D_801E8498->unk50[5].word = value << 16;
    }
    D_801E8498->unk18.bytes[0] = 1;
    D_801B3ECC[1]();
    D_801E849C += 4;
}

void func_801AECF0(void) {
    D_801E8498_Struct *entry = D_801E8498;
    // The match needs a pointer to unkC; reading unkC, facing and unk10 from the slot changes the code.
    SVECTOR *angles = (SVECTOR *)&D_801E848C->unk60[entry->unk18.bytes[3]]->unkC;

    entry->unk50[0].word = angles->vx << 16;
    entry->unk50[1].word = angles->vy << 16;
    entry->unk50[2].word = angles->vz << 16;
    func_801A3D34();
    D_801E849C++;
}

void func_801AED70(void) {
    // The match needs the array in its own local; indexing it through D_801E848C adds the offset of unk84 last.
    D_801E848C_Struct_Unk84 *base = D_801E848C->unk84;
    D_801E8498_Struct *entry = D_801E8498;
    SVECTOR *pos = &base[entry->unk18.bytes[3]].sv;

    entry->unk50[3].word = pos->vx << 16;
    entry->unk50[4].word = pos->vy << 16;
    entry->unk50[5].word = pos->vz << 16;
    D_801B3ECC[entry->unk18.bytes[0]]();
    func_801A3D34();
    D_801E849C++;
}

void func_801AEE10(void) {
    s32 *ptr = D_801E8498->unk68.words;
    s32 i;

    // The match needs the pointer walk; indexing the array makes gcc clear it backwards.
    for (i = 0; i < D_801E8498_STRUCT_UNK68_COUNT; i++) {
        *ptr++ = 0;
    }
    func_801B00E0();
    D_801E849C++;
}

void func_801AEE60(void) {
    D_801E8498_Struct *target = func_801A11DC(D_801E849C[1]);
    s32 count = D_801E849C[2];
    D_801E8498_Struct *entry = D_801E8498;
    s32 delta; // the match needs one local reused for all three differences

    delta = target->unk50[3].word - entry->unk50[3].word;
    entry->unk68.words[3] = delta / count;
    delta = target->unk50[4].word - entry->unk50[4].word;
    entry->unk68.words[4] = delta / count;
    delta = target->unk50[5].word - entry->unk50[5].word;
    entry->unk68.words[5] = delta / count;
    D_801E849C += 3;
}

void func_801AEF70(void) {
    D_801E8498_Struct *target = func_801A11DC(D_801E8498->unk14);
    s32 count = D_801E849C[1];
    D_801E8498_Struct *entry = D_801E8498;
    s32 delta; // the match needs one local reused for all three differences

    delta = target->unk50[3].word - entry->unk50[3].word;
    entry->unk68.words[3] = delta / count;
    delta = target->unk50[4].word - entry->unk50[4].word;
    entry->unk68.words[4] = delta / count;
    delta = target->unk50[5].word - entry->unk50[5].word;
    entry->unk68.words[5] = delta / count;
    D_801E849C += 2;
}

void func_801AF080(void) {
    D_801E8498_Struct *entry = D_801E8498;
    BattleEffectSlot *slot = D_801E848C->unk60[entry->unk18.bytes[3]];
    s32 selector;

    slot->flags |= BATTLE_SLOT_FLAG_UNK1000;
    selector = (D_801E8480->unk4A >> 9) & 0xF;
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
        if (D_801E8480->unk4A & D_801E8480_STRUCT_UNK4A_FLAG_8000) {
            slot->unk024 = pos->vy;
        }
    }
    D_801E849C++;
}

void func_801AF13C(void) {
    s32 *ptr = &D_801E8498->unk50[0].word;
    s32 index = D_801E849C[1];
    s32 value;

    // The match needs the index added in its own statement, and the value read before the test.
    ptr += index;
    value = *ptr;
    if (index > 0) {
        *ptr = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
        if (index < D_801E8498_STRUCT_UNK50_COUNT) {
            if (index >= 3) {
                D_801B3ECC[D_801E8498->unk18.bytes[0]]();
            } else {
                func_801A3D34();
            }
        }
    }
    D_801E849C += 2;
}

void func_801AF1E4(void) {
    s32 *ptr = &D_801E8498->unk50[0].word;
    s32 index = D_801E849C[1];
    s32 value;

    // The match needs the index added in its own statement, and the value read before the test.
    ptr += index;
    value = *ptr;
    if (index < 0) {
        *ptr = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
        if (index < D_801E8498_STRUCT_UNK50_COUNT) {
            if (index >= 3) {
                D_801B3ECC[D_801E8498->unk18.bytes[0]]();
            } else {
                func_801A3D34();
            }
        }
    }
    D_801E849C += 2;
}

void func_801AF28C(void) {
    // The match needs a plain s32 pointer; a pointer to the union makes gcc load D_801E8498 only once.
    s32 *ptr = &D_801E8498->unk50[0].word;

    // The match needs the index added in its own statement, not inside the initializer.
    ptr += D_801E849C[1];
    *ptr = ~*ptr + 1; // written as a ones' complement plus one because -*ptr compiles to negu, not the original's nor and addiu
    D_801B3ECC[D_801E8498->unk18.bytes[0]]();
    func_801A3D34();
    D_801E849C += 2;
}

void func_801AF320(void) {
}

void func_801AF328(void) {
    D_801E8498->unkB0.parts.unk0 = D_801E849C[1];
    D_801E8498->unk18.bytes[0] = 7;
    D_801B3ECC[D_801E8498->unk18.bytes[0]]();
    D_801E849C += 2;
}

void func_801AF3A0(void) {
}

void func_801AF3A8(void) {
}

void func_801AF3B0(void) {
    D_801E8498_Struct *temp = D_801E8498;

    temp->unk18.bytes[0] = 0;
    temp->unk50[3].word = temp->unk94.vx << 16;
    temp->unk50[4].word = temp->unk94.vy << 16;
    temp->unk50[5].word = temp->unk94.vz << 16;
    D_801E849C++;
}

void func_801AF3F8(void) {
    D_801E8498_Struct *from = func_801A11DC(D_801E849C[1]);
    D_801E8498_Struct *to = func_801A11DC(D_801E849C[2]);
    D_801E8498_Struct *entry;
    s32 value; // the match needs this local reused for the first coordinate and the table index
    s32 y;
    s32 z;

    D_801E8498->unk18.bytes[0] = from->unk18.bytes[0];
    value = from->unk50[3].word;
    y = from->unk50[4].word;
    z = from->unk50[5].word;
    entry = D_801E8498;
    entry->unk50[3].word = (to->unk50[3].word - value) / 2 + value;
    entry->unk50[4].word = (to->unk50[4].word - y) / 2 + y;
    entry->unk50[5].word = (to->unk50[5].word - z) / 2 + z;
    D_801E849C += 3;
    value = entry->unk18.bytes[0];
    D_801B3ECC[value]();
}

void func_801AF4F0(void) {
    s32 value = D_801E849C[2]; // the match needs this local reused for the script values and the table index
    D_801E8498_Struct *entry = func_801A11DC(value);
    s32 *src;
    s32 *dst;
    s32 bit;
    s32 i;

    // The match needs the difference stored before the test; comparing directly loads the constant instead.
    value = D_801E8480->unk4A - FUNC_801AF4F0_VALUE_61;
    if (value == 0) {
        src = &entry->unk50[0].word;
        dst = &D_801E8498->unk50[0].word;
    } else {
        src = entry->unk68.words;
        dst = D_801E8498->unk68.words;
    }
    bit = 1;
    value = D_801E849C[1];
    for (i = 0; i < D_801E8498_STRUCT_UNK50_COUNT; i++) {
        if (value & bit) {
            *dst = *src;
        }
        bit <<= 1;
        dst++;
        src++;
    }
    func_801A3D34();
    value = D_801E8498->unk18.bytes[0];
    D_801B3ECC[value]();
    D_801E849C += 3;
}

void func_801AF5EC(void) {
    s32 value = D_801E849C[2]; // the match needs this local reused for both script values and the table index
    s16 *src = &func_801A11DC(value)->unk8C.vx;
    D_801E8498_Struct_Unk50 *dst = D_801E8498->unk50;
    s32 bit = 1;
    s32 i;
    s32 j;

    value = D_801E849C[1];
    for (i = 0; i < FUNC_801AF5EC_OUTER_COUNT; i++) {
        for (j = 0; j < FUNC_801AF5EC_INNER_COUNT; j++) {
            if (value & bit) {
                dst->word = *src << 16;
            }
            bit <<= 1;
            dst++;
            src++;
        }
        src++; // skips the pad of the SVECTOR
    }
    func_801A3D34();
    value = D_801E8498->unk18.bytes[0];
    D_801B3ECC[value]();
    D_801E849C += 3;
}

void func_801AF6D0(void) {
}

void func_801AF6D8(void) {
}

void func_801AF6E0(void) {
    s32 value = D_801E8498->unk18.bytes[3]; // the match needs this local reused for the slot index and the script value
    BattleEffectSlot *slot = D_801E848C->unk60[value];
    s32 size;
    s32 angle;
    s32 pos;

    func_801A21F8(&slot->unk060, D_801E849C[1], 4096, &slot->mtx);
    if (D_801E8480->unk4A & D_801E8480_STRUCT_UNK4A_FLAG_8000) {
        size = slot->unk026;
        value = D_801E849C[2];
        angle = D_801E849C[3] << 4;
        pos = (rcos(angle) * size) >> 4;
        pos = pos * value / 65536;
        pos += D_801E847C->unkF0.vec.vz;
        D_801E8498->unk50[5].word = pos << 16;
        pos = (rsin(angle) * size) >> 4;
        pos = pos * value / 65536;
        pos += D_801E847C->unkF0.vec.vx;
        D_801E8498->unk50[3].word = pos << 16;
        pos = D_801E847C->unkF0.vec.vy;
        D_801E8498->unk50[4].word = pos << 16;
        D_801E849C += 4;
    } else {
        D_801E8498->unk50[3].word = D_801E847C->unkF0.vec.vx << 16;
        D_801E8498->unk50[4].word = D_801E847C->unkF0.vec.vy << 16;
        D_801E8498->unk50[5].word = D_801E847C->unkF0.vec.vz << 16;
        D_801E849C += 2;
    }
    D_801B3ECC[D_801E8498->unk18.bytes[0]]();
}

void func_801AF8B4(void) {
    s32 angle = D_801E849C[1];
    s32 x;
    s32 y;
    s32 z;
    s32 i;
    s32 value; // the match needs this local reused for the slot index and the flags
    s32 temp; // the match needs this local reused for the running x sum and the divisor

    y = 0;
    x = 0;
    for (i = 0, z = 0; i < D_801E848C->unk40.parts.unk1; i++) {
        BattleEffectSlot *slot;

        value = D_801E848C->unk48[i];
        slot = D_801E848C->unk60[value];
        func_801A21F8(&slot->unk060, angle, 4096, &slot->mtx);
        temp = x;
        x = temp + D_801E847C->unkF0.vec.vx;
        y += D_801E847C->unkF0.vec.vy;
        z += D_801E847C->unkF0.vec.vz;
    }
    value = D_801E8480->unk4A >> 9;
    temp = D_801E848C->unk40.parts.unk1;
    if (value & (D_801E8480_STRUCT_UNK4A_FLAG_1000 >> 9)) {
        x /= temp;
        D_801E8498->unk50[3].word = x << 16;
    }
    if (value & (D_801E8480_STRUCT_UNK4A_FLAG_2000 >> 9)) {
        y /= temp;
        D_801E8498->unk50[4].word = y << 16;
    }
    if (value & (D_801E8480_STRUCT_UNK4A_FLAG_4000 >> 9)) {
        z /= temp;
        D_801E8498->unk50[5].word = z << 16;
    }
    D_801B3ECC[D_801E8498->unk18.bytes[0]]();
    D_801E849C += 2;
}

void func_801AFAD0(void) {
    s32 value = D_801E849C[1];

    D_801E8498->unk18.bytes[0] = value >> 8;
    D_801E8498->unkA0 = D_801E849C + 2;
    D_801E849C += (value & 0xF) + 2;
}

void func_801AFB18(void) {
    // The match needs the flags sign-extended when loaded but not on every pass, so an s32 and a cast.
    s32 flags = (s16)D_801E8480->unk4A;
    BattleEffectSlot *slot = D_801E848C->unk60[D_801E8498->unk18.bytes[3]];
    s32 size = slot->unk026;
    s32 above;
    s32 below;
    s32 value; // the match needs this local reused for the script value and the product
    u8 *dst;
    s32 i;

    if (flags & D_801E8480_STRUCT_UNK4A_FLAG_200) {
        func_801A21F8(&slot->unk060, 0, 4096, &slot->mtx);
        // unk036 is unsigned in the shared struct, but the original loads it sign-extended here.
        above = D_801E847C->unkF0.fields.unk4 - (s16)slot->unk036;
        below = slot->unk03C - D_801E847C->unkF0.fields.unk4;
        if (above < below) {
            above = below;
        }
        if (size < above) {
            size = above;
        }
    }
    value = D_801E849C[1];
    value = (value * size) << 8;
    dst = (u8 *)D_801E8498->unk50;
    /**
     * The match needs i to count bytes, with a signed limit; indexing the array makes gcc walk a pointer.
     * The address of each element is a byte address because of that, so the store casts it back to the
     * element's type.
     */
    for (i = 0; i < (s32)sizeof(D_801E8498->unk50); i += sizeof(D_801E8498_Struct_Unk50)) {
        if (flags & D_801E8480_STRUCT_UNK4A_FLAG_8000) {
            ((D_801E8498_Struct_Unk50 *)&dst[i])->word = value;
        }
        flags <<= 1;
    }
    D_801B3ECC[D_801E8498->unk18.bytes[0]]();
    func_801A3D34();
    D_801E849C += 2;
}

void func_801AFC68(void) {
    // The match needs the flags sign-extended when loaded but not on every pass, so an s32 and a cast.
    s32 flags = (s16)D_801E8480->unk4A;
    // The tables hold byte offsets, and GET_OFFSET adds in the wrong order for the match.
    u8 *src = (u8 *)&func_801A11DC(D_801E849C[1])->unk8C;
    u8 *dst = (u8 *)D_801E8498->unk50;
    s32 offset; // the match needs one local for both byte offsets
    s32 value;
    s32 i;

    for (i = 0; i < D_801E8498_STRUCT_UNK50_COUNT; i++) {
        if (flags & D_801E8480_STRUCT_UNK4A_FLAG_8000) {
            offset = D_801B4254[i];
            value = func_801A1674(*(s16 *)&src[offset]) << 16;
            offset = D_801B424C[i];
            *(s32 *)&dst[offset] += value;
        }
        flags <<= 1;
    }
    D_801B3ECC[D_801E8498->unk18.bytes[0]]();
    func_801A3D34();
    D_801E849C += 2;
}

void func_801AFD8C(void) {
    s32 angle = func_801A1674(4096);
    s32 radius = func_801A1674(D_801E849C[2]) + D_801E849C[1];

    D_801E8498->unk50[5].word += (rcos(angle) * radius) << 4;
    radius = func_801A1674(D_801E849C[4]) + D_801E849C[3];
    D_801E8498->unk50[3].word += (rsin(angle) * radius) << 4;
    D_801E849C += 5;
}

void func_801AFE6C(void) {
    D_801E8498_Struct_Unk50 *src = D_801E8498->unk50;
    s32 *dst = D_801E8498->unk68.parts.unk0;
    // The match needs an s32 with the flags in its high half; an s16 is sign-extended again on every pass.
    s32 flags = D_801E8480->unk4A << 16;
    s32 scale = D_801E849C[1];
    s32 divisor = D_801E849C[2];
    s32 value;
    s32 i;

    // The match needs i to count bytes, with a signed limit; indexing the arrays makes gcc walk two pointers.
    for (i = 0; i < (s32)sizeof(D_801E8498->unk50); i += sizeof(*src)) {
        if (flags < 0) {
            value = ((D_801E8498_Struct_Unk50 *)((u8 *)src + i))->half.unk2;
            *(s32 *)((u8 *)dst + i) = ((value * scale - (value << 8)) << 8) / divisor;
        }
        flags <<= 1;
    }
    D_801E849C += 3;
}

void func_801AFF20(void) {
}

void func_801AFF28(void) {
    u16 bits = D_801E8480->unk4A & D_801E8480_STRUCT_UNK4A_FLAG_200; // the match needs the bit in a u16 first
    s32 fromScript = bits;
    s32 frames = D_801E849C[1];
    s32 divisor = frames * (frames + 1);
    D_801E8498_Struct *target;
    D_801E8498_Struct *src;
    s16 *dst;
    u16 flags;
    s32 value;
    s32 i;

    if (fromScript) { // the original leaves target unset here; the loop steps it but never reads through it
        D_801E849C += 2;
    } else {
        target = func_801A11DC(D_801E849C[2]);
        D_801E849C += 3;
    }
    src = D_801E8498;
    dst = D_801E8498->unk68.parts.unk18;
    flags = D_801E8480->unk4A;
    for (i = 0; i < D_801E8498_STRUCT_UNK50_COUNT; i++, flags <<= 1) {
        if (flags & D_801E8480_STRUCT_UNK4A_FLAG_8000) {
            if (fromScript) {
                value = src->unk68.words[0] * frames;
                value = (*D_801E849C << 16) - value;
                value /= divisor;
                D_801E849C++;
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
        target = (D_801E8498_Struct *)((u8 *)target + sizeof(D_801E8498_Struct_Unk50));
        src = (D_801E8498_Struct *)((u8 *)src + sizeof(D_801E8498_Struct_Unk50));
    }
    func_801B00E0();
}

static void func_801B00E0(void) {
    s32 flags = 0;

    if (D_801E8498->unk68.parts.unk18[0] != 0) {
        flags |= D_801E8498_STRUCT_UNK1A_FLAG_1;
    }
    if (D_801E8498->unk68.parts.unk18[1] != 0) {
        flags |= D_801E8498_STRUCT_UNK1A_FLAG_1;
    }
    if (D_801E8498->unk68.parts.unk18[2] != 0) {
        flags |= D_801E8498_STRUCT_UNK1A_FLAG_1;
    }
    if (D_801E8498->unk68.parts.unk18[3] != 0) {
        flags |= D_801E8498_STRUCT_UNK1A_FLAG_8;
    }
    if (D_801E8498->unk68.parts.unk18[4] != 0) {
        flags |= D_801E8498_STRUCT_UNK1A_FLAG_8;
    }
    if (D_801E8498->unk68.parts.unk18[5] != 0) {
        flags |= D_801E8498_STRUCT_UNK1A_FLAG_8;
    }
    D_801E8498->unk18.bytes[2] = flags;
}

void func_801B015C(void) {
    s32 index = D_801E849C[1];
    s32 value;

    if (index == 0) {
        // The original also tests index 3, one past the end of unk0, so the last test reads unkC.
        for (index = 1; index < FUNC_801B015C_COUNT; index++) {
            if (D_801E8498->unk0[index] == 0) {
                // The match needs the goto; a break and a second test of index adds instructions.
                goto store;
            }
        }
    } else {
    store:
        // unk0 holds addresses as s32. The match needs the sum in a local, with the offset first.
        value = D_801E849C[2] + (s32)D_801E849C;
        D_801E8498->unk0[index] = PSX_KUSEG_AS(value, D_801E8498->unk0[D_801E8480->unk43]);
        D_801E847C->unkF0.fields.unk0.word = index;
        func_801B0688();
    }
    D_801E849C += 3;
}

void func_801B0204(void) {
    s32 index = D_801E849C[1];
    s32 value;

    if (index == 0) {
        // The original also tests index 3, one past the end of unk0, so the last test reads unkC.
        for (index = 1; index < FUNC_801B015C_COUNT; index++) {
            if (D_801E8498->unk0[index] == 0) {
                // The match needs the goto; a break and a second test of index adds instructions.
                goto store;
            }
        }
    } else {
    store:
        // unk0 holds addresses as s32. The match needs the sum in a local, with the offset first.
        value = PSX_KUSEG(D_801E849C[2] + (s32)D_801E849C);
        D_801E8498->unk0[index] = value;
        D_801E847C->unkF0.fields.unk0.word = index;
        func_801B0688();
    }
    D_801E849C += 3;
}

void func_801B02B8(void) {
    s32 index = D_801E8480->unk4A >> 14;

    if (index == 0) {
        D_801E8498->unk0[2] = 0;
        D_801E8498->unk0[1] = 0;
    } else {
        D_801E8498->unk0[index] = 0;
    }
    D_801E849C++;
}

void func_801B0314(void) {
    s32 value = D_801E849C[1];

    D_801E849C++;
    D_801E8498->unk12 = value;
}

void func_801B0338(void) {
    D_801E8498_Struct *entry;
    D_801E8498_Struct *current;
    func_801B0338_saved saved;
    func_801B0338_dst dst;
    s32 *src;
    u8 *list;
    s32 value;
    s32 i;
    s32 index;

    list = D_801E84A8;
    saved.word = D_801E848C->unk38 - 1;
    value = list[saved.word];
    if (value == D_801E84A8_VALUE_FF) { // when this fails, the original still stores entry at the end, unset
        i = 0;
        // Both loops use goto because gcc loads 0xFF only once, before the loop, in a while (1) loop, and copies
        // the test of a while loop to its end.
    find:
        value = list[i];
        if (value != D_801E84A8_VALUE_FF) {
            i++;
            goto find;
        }
        index = 0;
        entry = D_801E8484->unk90;
    search:
        if (entry->unk0[0] != 0) {
            entry++;
            index++;
            goto search;
        }
        list[i] = index;
        // unk0 holds addresses as s32. The match needs the offset read into the local before the address is added.
        value = D_801E849C[1];
        value += (s32)D_801E849C;
        entry->unk0[0] = PSX_KUSEG_AS(value, D_801E8498->unk0[D_801E8480->unk43]);
        D_801E848C->unk18++;
        func_801A0FB4(index);
        entry->unk50[3].word = D_801E8498->unk50[3].word;
        entry->unk50[4].word = D_801E8498->unk50[4].word;
        entry->unk50[5].word = D_801E8498->unk50[5].word;
        entry->unk50[0].word = D_801E8498->unk50[0].word;
        entry->unk50[1].word = D_801E8498->unk50[1].word;
        entry->unk50[2].word = D_801E8498->unk50[2].word;
        entry->unk18.bytes[0] = D_801E8498->unk18.bytes[0];
        entry->unk48 = D_801E8498->unk48;
        entry->unk18.bytes[3] = D_801E8498->unk18.bytes[3];
        // The match needs i cleared before the pointers are set, and the pointer walks.
        i = 0;
        src = D_801E8498->unkB0.words;
        dst.words = entry->unkB0.words;
        for (; i < D_801E8498_STRUCT_UNKB0_COUNT; i++) {
            *dst.words++ = *src++;
        }
        current = D_801E8498;
        entry->unk14 = current->unk12;
        entry->unk16 = current->unk14;
        // The match needs the cast for an unsigned load; func_801B2F68 needs the field to be signed.
        dst.word = (u16)D_801E848C->unk0;
        D_801E848C->unk0 = dst.word + 1;
        entry->unk12 = dst.word;
        D_801E8498 = entry;
        saved.ptr = current;
        value = entry->unk18.bytes[0];
        D_801B3ECC[value]();
        func_801A3D34();
        D_801E8498 = saved.ptr;
    }
    D_801E847C->unkF0.fields.unkC.structPtr = entry;
    D_801E849C += 2;
}

void func_801B0548(void) {
    func_801B0338();
    D_801E847C->unkF0.fields.unkC.structPtr->unk12 = *D_801E849C++;
}

void func_801B0588(void) {
    s32 remaining = D_801E848C->unk40.parts.unk1;
    s32 i;

    // The match needs the separate countdown; comparing i with the count adds instructions.
    for (i = 0; remaining > 0; i++) {
        remaining--;
        func_801B0338();
        D_801E847C->unkF0.fields.unkC.structPtr->unk18.bytes[3] = D_801E848C->unk48[i];
        D_801E849C -= 2;
    }
    D_801E849C += 2;
}

void func_801B0638(void) {
    D_801E8498_Struct *current;
    D_801E8498_Struct *previous;

    func_801B0338();
    current = D_801E847C->unkF0.fields.unkC.structPtr;
    previous = current - 1;
    current->unk14 = previous->unk12;
    current->unk16 = previous->unk14;
}

void func_801B0680(void) {
}

static void func_801B0688(void) {
    s32 index = D_801E847C->unkF0.fields.unk0.word;

    D_801E8498->unkC[index] = 0;
    D_801E8498->unk44[index] = 0;
}

void func_801B06B4(void) {
    D_801E8498->unk18.bytes[0] = D_801E849C[1];
    D_801E8498->unkB0.parts.unk0 = D_801E849C[2];
    D_801B3ECC[D_801E8498->unk18.bytes[0]]();
    D_801E849C += 3;
}

void func_801B0734(void) {
    s32 value = D_801E849C[1]; // the match needs this local reused for the script value and the height difference
    s32 index;
    D_801E8498_Struct *target;

    D_801E8498->unk18.bytes[0] = value;
    index = D_801E849C[2];
    D_801E8498->unkB0.parts.unk0 = index;
    target = func_801A11DC(index);
    if (value == FUNC_801B0734_VALUE_3) {
        D_801E8498->unk50[5].word =
            func_801A2194(target->unk94.vx, target->unk94.vz, D_801E8498->unk94.vx, D_801E8498->unk94.vz) << 16;
        D_801E8498->unk50[3].word = D_801E847C->unkF0.fields.unkC.word << 16;
        value = D_801E8498->unk94.vy - target->unk94.vy;
        D_801E8498->unk50[4].word = value << 16;
    }
    D_801B3ECC[D_801E8498->unk18.bytes[0]]();
    D_801E849C += 3;
}

void func_801B083C(void) {
}

void func_801B0844(void) {
    func_801A17B8(D_801E849C[1]);
    D_801E8498->unk1E = 1;
    D_801E849C += 2;
}

void func_801B0898(void) {
    func_801B0844();
    D_801E8498->unk1C = 0x16;
}

void func_801B08C4(void) {
    func_801B0844();
    D_801E8498->unk1E = 2;
    D_801E8498->unkB8[0].word = *D_801E849C++;
}

void func_801B090C(void) {
    func_801B0844();
    D_801E8498->unk1E = D_801E8480->unk4A >> 12;
}

void func_801B0944(void) {
    func_801B0844();
    D_801E8498->unk1E = 9;
}

void func_801B0970(void) {
    func_801B0844();
    D_801E8498->unk1C = 5;
}

void func_801B099C(void) {
    func_801B0844();
    D_801E8498->unk1C = 6;
}

void func_801B09C8(void) {
    s32 mask = D_801E8480->unk4A >> 9;
    s32 value = D_801E8498->unkDE;

    // The match needs the result in a local; &= on the field gives other registers.
    value &= ~mask;
    D_801E8498->unkDE = value;
    D_801E849C++;
}

void func_801B0A08(void) {
    s32 value = D_801E8480->unk4A >> 9;

    if (value & D_801E8498_STRUCT_UNKDE_MASK_3) {
        D_801E8498->unkDE = value;
    } else {
        D_801E8498->unkDE |= value;
    }
    D_801E849C++;
}

void func_801B0A68(void) {
    s32 mask = D_801E8480->unk4A >> 9;
    s32 value = D_801E8498->unkDE;
    s16 *dest;

    // The match needs the result in a local, as in func_801B09C8.
    value |= mask;
    D_801E8498->unkDE = value;
    // The match needs a pointer to the field; a direct store is moved after the D_801E849C update.
    dest = &D_801E8498->unkB8[2].half[0];
    *dest = D_801E849C[1];
    D_801E849C += 2;
}

void func_801B0AAC(void) {
    D_801E8498->unkCA |= D_801E8498_STRUCT_UNKCA_FLAG_8000;
    D_801E849C++;
}

void func_801B0AD4(void) {
    D_801E8498->unkCA &= ~D_801E8498_STRUCT_UNKCA_FLAG_8000;
    D_801E849C++;
}

void func_801B0AFC(void) {
    func_801A10EC(D_801E8480->unk42);
    D_801E849C++;
}

void func_801B0B38(void) {
    func_801A10EC(D_801E8480->unk42);
    D_801E849C++;
}

void func_801B0B74(void) {
    func_801A114C(D_801E8480->unk42);
    D_801E849C++;
}

void func_801B0BB0(void) {
    D_801E8498->unkCA = D_801E849C[1];
    D_801E849C += 2;
}

void func_801B0BD4(void) {
}

void func_801B0BDC(void) {
}

void func_801B0BE4(void) {
}

void func_801B0BEC(void) {
    BattleEffectSlot *slot = D_801E848C->unk60[D_801E8498->unk18.bytes[3]];

    if (!(D_801E8480->unk4A & D_801E8480_STRUCT_UNK4A_FLAG_8000)) {
        slot->flags |= BATTLE_SLOT_FLAG_UNK20;
        D_801E8484->unk7C = func_800BC060(slot, D_801E8480->unk4C, 4, D_801E8484->unk7C);
    } else {
        slot->flags &= ~BATTLE_SLOT_FLAG_UNK20;
    }
    D_801E849C++;
}

void func_801B0C98(void) {
    D_801E8498_Struct *source = func_801A11DC(D_801E849C[1]);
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
    // The match needs a pointer to the field; a direct load is moved before the D_801E849C update.
    dest = &D_801E8498->unkCC;
    D_801E849C += 2;
    // The match needs the kept top byte in blue, as in func_801B0D78.
    blue = *dest & D_801E8498_STRUCT_UNKCC_MASK_FF000000;
    *dest = color | blue;
}

void func_801B0D78(void) {
    s32 color;
    s32 green;
    s32 blue;

    if (D_801E8480->unk4A & D_801E8480_STRUCT_UNK4A_FLAG_8000) {
        color = D_801E849C[1];
        D_801E849C += 2;
        green = color << 8;
        blue = color << 16;
    } else {
        color = D_801E849C[1];
        green = D_801E849C[2];
        blue = D_801E849C[3];
        D_801E849C += 4;
        green <<= 8;
        blue <<= 16;
    }
    color = color | green | blue;
    // The match needs the kept top byte in blue; a single expression gives other registers.
    blue = D_801E8498->unkCC & D_801E8498_STRUCT_UNKCC_MASK_FF000000;
    D_801E8498->unkCC = color | blue;
}

void func_801B0E04(void) {
    D_801E8498_Struct *source = func_801A11DC(D_801E849C[1]);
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
    // The match needs a pointer to the field; a direct load is moved before the D_801E849C update.
    dest = &D_801E8498->unkCC;
    D_801E849C += 2;
    // The match needs the kept top byte in blue, as in func_801B0D78.
    blue = *dest & D_801E8498_STRUCT_UNKCC_MASK_FF000000;
    *dest = color | blue;
}

void func_801B0F28(void) {
    s32 color;
    s32 green;
    s32 blue;

    color = D_801E8498->unk8C.vx;
    if (color > 0xFF) {
        color = 0xFF;
    } else if (color < 0) {
        color = 0;
    }
    green = D_801E8498->unk8C.vy;
    if (green > 0xFF) {
        green = 0xFF;
    } else if (green < 0) {
        green = 0;
    }
    blue = D_801E8498->unk8C.vz;
    if (blue > 0xFF) {
        blue = 0xFF;
    } else if (blue < 0) {
        blue = 0;
    }
    green <<= 8;
    blue <<= 16;
    color = color | green | blue;
    // The match needs the kept top byte in blue, as in func_801B0D78.
    blue = D_801E8498->unkCC & D_801E8498_STRUCT_UNKCC_MASK_FF000000;
    D_801E8498->unkCC = color | blue;
    D_801E849C++;
}

void func_801B1004(void) {
    s32 value = D_801E8480->unk4A >> 9;

    if (value < 4) {
        value <<= 5;
        value |= D_801E8498->unk8C.pad & D_801E8498_STRUCT_UNK92_MASK_19F;
        D_801E8498->unk8C.pad = value;
        D_801E8498->unkCC |= D_801E8498_STRUCT_UNKCC_FLAG_2000000;
    } else {
        value = D_801E8498->unk8C.pad;
        // The match needs the 16-bit mask; ~0x60 is loaded into a register instead.
        value &= D_801E8498_STRUCT_UNK92_MASK_FF9F;
        value |= D_801E8498_STRUCT_UNK92_FLAG_20;
        D_801E8498->unkCC &= ~D_801E8498_STRUCT_UNKCC_FLAG_2000000;
        D_801E8498->unk8C.pad = value;
    }
    D_801E849C++;
}

void func_801B1098(void) {
    s32 value = D_801E849C[1];
    s32 high;

    D_801E849C += 2;
    // The match needs both parts split into locals; a single expression makes gcc load the value too late.
    high = (value & 0x1F0) << 2;
    value &= 0xF;
    D_801E8498->unk94.pad = D_801E848C->unk1C + value + high;
}

void func_801B10E0(void) {
    s16 value = D_801E849C[1];
    // The match needs this second local; shifting value itself fills the delay slot of the first call differently.
    s32 bank = value;
    s32 position;
    s32 offset; // The match needs this reused for the top four bits of unk4A.
    s32 *copy;
    D_801E8498_Struct *source;

    func_801A1AA8(value & 0xFF);
    D_801E847C->unkF0.fields.unk0.word = D_801E847C->unkF0.fields.unkC.word;
    // The match needs copy; indexing D_801E93E8 directly loads its address too late.
    copy = D_801E93E8;
    D_801E847C->unkF0.pointers.unk8 = (u16 *)&copy[(bank >> 8) * FUNC_801B14AC_COUNT];
    position = D_801E849C[2];
    offset = position & 0xFF;
    // The match needs this line before the store to unkC; after it, position gets another register.
    D_801E847C->unkF0.pointers.unk0 += offset;
    D_801E847C->unkF0.pointers.unkC = position;
    D_801E847C->unkF0.pointers.unk8 += offset;
    offset = D_801E8480->unk4A >> 12;
    switch (offset) {
    case 1:
        D_801E847C->unkF0.pointers.unk4 = D_801E849C[3];
        source = func_801A11DC(D_801E849C[4]);
        func_801A1C64(source->unk8C.vx, source->unk8C.vy, source->unk8C.vz);
        D_801E849C += 5;
        break;
    case 2:
        D_801E847C->unkF0.pointers.unk4 = D_801E849C[3];
        func_801A1C64(D_801E8498->unk8C.vx, D_801E8498->unk8C.vy, D_801E8498->unk8C.vz);
        D_801E849C += 4;
        break;
    default:
        D_801E847C->unkF0.pointers.unk4 = 256;
        func_801A1C64(D_801E8498->unk8C.vx, D_801E8498->unk8C.vy, D_801E8498->unk8C.vz);
        D_801E849C += 3;
        break;
    }
}

void func_801B1258(void) {
}

void func_801B1260(void) {
}

void func_801B1268(void) {
    // The four bytes of the colour are read as one word.
    u32 color = *(u32 *)&D_800E3D10;
    SVECTOR *offset;
    s32 channel;
    s32 red;
    s32 green;
    s32 blue;
    u32 *dest;

    if (D_801E8480->unk4A >> 9) {
        offset = &D_801E8498->unk8C;
    } else {
        offset = &D_801E8498->unk94;
    }
    // The match needs channel shared by all three colours; separate expressions give other registers.
    channel = color & 0xFF;
    red = channel - 0x80;
    // The match needs the cast; without it this is a logical shift.
    channel = (s32)(color & 0xFF00) >> 8;
    green = channel - 0x80;
    channel = (color >> 16) & 0xFF;
    blue = channel - 0x80;
    D_801E847C->unkF0.fields.unk0.word = offset->vx + red;
    D_801E847C->unkF0.fields.unk4 = offset->vy + green;
    D_801E847C->unkF0.fields.unk8 = offset->vz + blue;
    func_801A20C4();
    // The match needs a pointer to the field; a direct store is moved after the D_801E849C update.
    dest = &D_801E848C->unk60[D_801E8498->unk18.bytes[3]]->unk028.word;
    *dest = D_801E847C->unkF0.fields.unkC.word;
    D_801E849C++;
}

void func_801B1350(void) {
    BattleTint *tint;
    s32 level;
    s32 color;
    s32 count;

    D_801E847C->unkF0.fields.unk0.word = D_801E8498->unk94.vx;
    D_801E847C->unkF0.fields.unk4 = D_801E8498->unk94.vy;
    D_801E847C->unkF0.fields.unk8 = D_801E8498->unk94.vz;
    func_801A20C4();
    color = D_801E847C->unkF0.fields.unkC.word;
    level = D_801E8498->unk8C.vx << 4;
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
    D_801E849C++;
}

void func_801B1418(s32 arg0, s32 *arg1, s16 *arg2) {
    // The match needs these two sums done on integers; indexing arg2 swaps the operands of the add.
    D_801E8498->unkB8[0].ptr = (s16 *)(D_801E849C[1] * sizeof(s16) + (intrptr_t)arg2);
    D_801E8498->unkB8[1].ptr = (s16 *)(D_801E849C[2] * sizeof(s16) + (intrptr_t)arg2);
    // The match needs arg2 reused here; indexing D_801E93E8 directly gives other registers.
    arg2 = (s16 *)D_801E93E8;
    D_801E8498->unkB8[2].ptr = &arg2[D_801E849C[3]];
    D_801E8498->unkB8[3].word = D_801E849C[4];
    func_801A1188(29);
    D_801E849C += 5;
}

void func_801B14A4(void) {
}

void func_801B14AC(s32 arg0, s32 *arg1, s32 *arg2) {
    s16 *operands = D_801E849C;
    s32 *copy = D_801E93E8;
    s32 i;

    arg1 += operands[1] * FUNC_801B14AC_COUNT;
    arg2 += operands[2] * FUNC_801B14AC_COUNT;
    copy += operands[1] * FUNC_801B14AC_COUNT;
    // The match needs all three pointers walked; indexing them changes the registers.
    for (i = 0; i < FUNC_801B14AC_COUNT; i++) {
        s32 value = *arg2++;

        *copy = value;
        *arg1++ = value;
        copy++;
    }
    D_801E849C += 3;
}

void func_801B1518(void) {
    if (D_801E9364 == 0) {
        s32 value = D_801E8480->unk4A; // The match needs this reused for the rectangle's index.

        if (value & D_801E8480_STRUCT_UNK4A_FLAG_8000) {
            value = D_801E849C[1];
            // The match needs the byte offset added first; indexing unk98 swaps the operands.
            func_800BB024(GET_OFFSET(RECT, D_801E8484->unk98, value * sizeof(RECT)), D_801E8484->unkB4);
            D_801E849C += 2;
        } else if (value & D_801E8480_STRUCT_UNK4A_FLAG_4000) {
            value = D_801E849C[1];
            func_800BB024(GET_OFFSET(RECT, D_801E8484->unk98, value * sizeof(RECT)),
                          // The match needs the pointer added first; GET_OFFSET swaps the operands.
                          (u16 *)((u8 *)D_801E7F18[D_801E849C[2] & 0x7F] + (D_801E849C[3] << 12)));
            D_801E849C += 4;
        } else if (value & D_801E8480_STRUCT_UNK4A_FLAG_2000) {
            // The rectangle is stored in the script itself.
            func_800BB024((RECT *)&D_801E849C[1], D_801E8484->unkB4);
            D_801E849C += 5;
        } else {
            func_801B1900();
        }
    } else {
        D_801E8480->unk3E = D_801E8498->unkC8;
    }
}

static void func_801B1664(s32 arg0) {
    func_801B198C(arg0);
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B1684);

void func_801B16F4(void) {
    D_801E849C += 4;
}

void func_801B170C(void) {
    D_801E849C += 3;
}

void func_801B1724(void) {
    D_801E849C += 5;
}

void func_801B173C(void) {
}

void func_801B1744(void) {
    s32 value = D_801E849C[1];

    if (value != -1) {
        func_801A1B14(value);
        D_801E8498->unk8C.pad = D_801E847C->unkF0.fields.unkC.word;
        D_801E8498->unk9E = D_801E847C->unkF0.fields.unk8;
        D_801E8498->unk94.pad = func_801A1B8C(value);
    } else {
        D_801E8498->unk8C.pad = 0;
        D_801E8498->unk94.pad = 0;
        D_801E8498->unk9E = 0;
    }
    D_801E849C += 2;
}

void func_801B17EC(void) {
    D_801E8498->unk8C.pad = D_801E849C[1];
    D_801E8498->unk94.pad = D_801E849C[2];
    D_801E849C += 3;
}

void func_801B181C(void) {
}

void func_801B1824(void) {
    RECT *rect;
    u16 *pixels;
    s32 value;

    if (D_801E8480->unk4A & D_801E8480_STRUCT_UNK4A_FLAG_8000) {
        // The match needs the script walked here; indexing it moves the second load down.
        s16 *script = D_801E849C + 1;

        value = *script++;
        // The match needs the pointer added first; GET_OFFSET swaps the operands.
        rect = (RECT *)((u8 *)D_801E849C + value);
        value = *script << 4;
        pixels = (u16 *)func_801A0000; // the start of this overlay, which the offset counts from
        pixels = GET_OFFSET(u16, pixels, value);
        D_801E849C += 3;
    } else {
        value = D_801E849C[3]; // The match needs the width in the local used above.
        // The rectangle is stored in the script itself.
        rect = (RECT *)&D_801E849C[1];
        pixels = func_801A1604(value * D_801E849C[4] * sizeof(u16));
        D_801E8498->unkB8[3].halfPtr = pixels;
        D_801E849C += 5;
    }
    func_801A2894(rect, pixels);
}

void func_801B18E8(void) {
}

void func_801B18F0(void) {
}

void func_801B18F8(void) {
}

static s32 func_801B1900(void) {
    s32 result;

    func_801A19E4(D_801E849C[1]);
    result = func_801A18F0(D_801E847C->unkF0.fields.unk0.rectPtr, D_801E847C->unkF0.fields.unkC.halfPtr);
    if (result == 0) {
        D_801E849C += 2;
    } else {
        D_801E8480->unk3E = D_801E8498->unkC8;
    }
    return result;
}

static s32 func_801B198C(s32 arg0) {
    if (D_801E9364 == 0) {
        func_801A1AA8(D_801E849C[1]);
        arg0 = func_801A18F0(D_801E847C->unkF0.fields.unk0.rectPtr, D_801E847C->unkF0.fields.unkC.halfPtr);
        if (arg0 == 0) {
            D_801E849C += 2;
        } else {
            D_801E8480->unk3E = D_801E8498->unkC8;
        }
    } else {
        D_801E8480->unk3E = D_801E8498->unkC8;
    }
    return arg0;
}

void func_801B1A2C(void) {
    D_801E8628_Struct *matrix = func_801A1324();
    s32 *src;
    s32 *dst;
    s16 *cell;

    RotMatrix(&D_801E8498->unk94, &matrix->mtx);
    // The match needs both translations copied through pointers.
    src = D_801E8628[0].mtx.t;
    dst = matrix->mtx.t;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    MulMatrix2(&D_801E8628[0].mtx, &matrix->mtx);
    // matrix is one of the slots 1 to 63 of D_801E8628, so matrix[2] is another slot of that array.
    // For slots 62 and 63 the original writes past its end. The match needs the store made through
    // a pointer; assigning the element directly lets gcc load D_801E849C before the store.
    cell = &matrix[2].mtx.m[1][1];
    *cell = 0;
    D_801E849C += 2;
}

void func_801B1AB0(void) {
    D_801E8628_Struct *matrix = func_801A1324();
    s32 *last;
    s16 *cell;

    SetRotMatrix(&D_801E8628[0].mtx);
    SetTransMatrix(&D_801E8628[0].mtx);
    RotTrans(&D_801E8498->unk94, (VECTOR *)matrix->mtx.t, &D_801E847C->unkF0.fields.unk0.word);
    matrix->words[0] = D_801E8628[0].words[0];
    matrix->words[1] = D_801E8628[0].words[1];
    matrix->words[2] = D_801E8628[0].words[2];
    matrix->words[3] = D_801E8628[0].words[3];
    // The match needs these two stores made through pointers; assigning the fields directly lets gcc
    // load D_801E8484 and D_801E849C before the stores.
    last = &matrix->words[4];
    *last = D_801E8628[0].words[4];
    cell = &matrix->parts.unk12;
    *cell = D_801E8484->unk2;
    D_801E849C += 2;
}

void func_801B1B84(void) {
    D_801E8628_Struct *matrix = func_801A1324();
    // The match needs this read in its own statement, before D_801E8498 is loaded.
    s32 mode = D_801E8480->unk4A >> 12;
    s32 *z;
    s16 *cell;

    MulMatrix0(&D_801E8628[0].mtx, func_801A1440(&D_801E8498->unk8C, mode), &matrix->mtx);
    matrix->mtx.t[0] = D_801E8498->unk94.vx;
    matrix->mtx.t[1] = D_801E8498->unk94.vy;
    // The match needs these two stores made through pointers; assigning the fields directly lets gcc
    // load D_801E8484 and D_801E849C before the stores.
    z = &matrix->mtx.t[2];
    *z = D_801E8498->unk94.vz;
    cell = &matrix->parts.unk12;
    *cell = D_801E8484->unk2;
    D_801E849C += 2;
}

void func_801B1C3C(void) {
    D_801E8628_Struct *matrix = func_801A1324();
    s16 *cell;

    SetRotMatrix(&D_801E8628[0].mtx);
    SetTransMatrix(&D_801E8628[0].mtx);
    RotTrans(&D_801E8498->unk94, (VECTOR *)matrix->mtx.t, &D_801E847C->unkF0.fields.unk0.word);
    MulMatrix0(&D_801E8628[0].mtx, func_801A1440(&D_801E8498->unk8C, D_801E8480->unk4A >> 12), &matrix->mtx);
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801E849C before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801E849C += 2;
}

void func_801B1CF0(void) {
    D_801E8628_Struct *matrix = func_801A1324();
    D_801E8628_Struct *entry = func_801A13B4(D_801E849C[2]);
    D_801E8628_Struct *base = D_801E8628; // the match needs the address in a local
    s32 *dst;
    s16 *cell;

    RotMatrix(&D_801E8498->unk8C, &matrix->mtx);
    MulMatrix(&matrix->mtx, &base->mtx);
    MulMatrix(&matrix->mtx, &entry->mtx);
    // The match needs the translation written through a pointer.
    dst = matrix->mtx.t;
    dst[0] = D_801E8498->unk94.vx;
    dst[1] = D_801E8498->unk94.vy;
    dst[2] = D_801E8498->unk94.vz;
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801E849C before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801E849C += 3;
}

void func_801B1DC4(void) {
    D_801E8628_Struct *matrix = func_801A1324();
    // The match needs this read in its own statement, before D_801E8498 is loaded.
    s32 mode = D_801E8480->unk4A >> 12;
    // The rotation is copied a word at a time, which a plain MATRIX has no fields for.
    D_801E8628_Struct *rotation = (D_801E8628_Struct *)func_801A1440(&D_801E8498->unk8C, mode);
    s32 *dst;
    s16 *cell;

    matrix->words[0] = rotation->words[0];
    matrix->words[1] = rotation->words[1];
    matrix->words[2] = rotation->words[2];
    matrix->words[3] = rotation->words[3];
    // The match needs these three stores made through pointers; assigning the fields directly lets gcc
    // load D_801E8498, D_801E8484 and D_801E849C before the stores.
    dst = &matrix->words[4];
    *dst = rotation->words[4];
    matrix->mtx.t[0] = D_801E8498->unk94.vx;
    matrix->mtx.t[1] = D_801E8498->unk94.vy;
    dst = &matrix->mtx.t[2];
    *dst = D_801E8498->unk94.vz;
    cell = &matrix->parts.unk12;
    *cell = D_801E8484->unk2;
    D_801E849C += 2;
}

void func_801B1EA4(void) {
    D_801E8628_Struct *matrix = func_801A1324();
    s16 *cell;

    SetRotMatrix(&D_801E8628[0].mtx);
    SetTransMatrix(&D_801E8628[0].mtx);
    RotTrans(&D_801E8498->unk94, (VECTOR *)matrix->mtx.t, &D_801E847C->unkF0.fields.unk0.word);
    RotMatrix(&D_801E8498->unk8C, &matrix->mtx);
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801E849C before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801E849C += 2;
}

void func_801B1F34(void) {
    D_801E849C += 2;
}

void func_801B1F4C(void) {
    s32 index = D_801E849C[1];
    D_801E8498_Struct *target = func_801A11DC(index);
    D_801E8628_Struct *matrix = func_801A1324();
    func_801B1F4C_saved saved;
    MATRIX *parent;
    MATRIX *local;

    // func_801A1324 works on the entry D_801E8498 points at, so it is switched to target and back.
    saved.ptr = D_801E8498;
    D_801E8498 = target;
    if (index == 0) {
        parent = &D_801E8628[0].mtx;
    } else {
        parent = &func_801A1324()->mtx;
    }
    D_801E8498 = saved.ptr;
    saved.word = D_801E849C[2];
    local = &matrix->mtx;
    if (saved.word != 0) {
        // The script holds a byte offset into the entry. GET_OFFSET adds the operands in the wrong order for the match.
        local = (MATRIX *)((u8 *)D_801E8498 + saved.word);
    }
    CompMatrix(parent, local, &matrix->mtx);
    if (D_801E8480->unk4A & D_801E8480_STRUCT_UNK4A_FLAG_8000) {
        matrix->parts.unk12 = D_801E8484->unk2;
    } else {
        matrix->parts.unk12 = 0;
    }
    D_801E849C += 3;
}

void func_801B2044(void) {
    D_801E8498_Struct *target = func_801A11DC(D_801E849C[1]);
    D_801E8498_Struct *entry = D_801E8498;
    s16 *cell;
    s32 offset;
    MATRIX *src;
    MATRIX *dst;

    // func_801A1324 works on the entry D_801E8498 points at, so it is switched to target and back.
    D_801E8498 = target;
    // The match needs both offsets read through a pointer; indexing D_801E849C directly lets gcc read
    // them before the stores to D_801E8498.
    cell = &D_801E849C[2];
    offset = *cell;
    if (offset == 0) {
        src = &func_801A1324()->mtx;
    } else {
        src = (MATRIX *)((u8 *)target + offset); // the script holds a byte offset into the entry
    }
    D_801E8498 = entry;
    cell = &D_801E849C[3];
    offset = *cell;
    if (offset == 0) {
        dst = &func_801A1324()->mtx;
    } else {
        dst = (MATRIX *)((u8 *)entry + offset);
    }
    func_801A15C0(dst, src);
    D_801E849C += 4;
}

void func_801B2100(void) {
    s32 value = D_801E849C[1];

    D_801E849C += 2;
    D_801E8498->unk9C = value;
}

void func_801B2124(void) {
    D_801E8498_Struct *from;
    D_801E8498_Struct *to;
    D_801E8628_Struct *matrix;
    s16 *cell;

    if (D_801E849C[1] == 0) {
        from = D_801E8498;
    } else {
        from = func_801A11DC(D_801E849C[1]);
    }
    if (D_801E849C[2] == 0) {
        to = D_801E8498;
    } else {
        to = func_801A11DC(D_801E849C[2]);
    }
    matrix = func_801A1324();
    func_801A26E8(&from->unk94, &to->unk94, &matrix->mtx);
    if (D_801E8480->unk4A & D_801E8480_STRUCT_UNK4A_FLAG_1000) {
        matrix->mtx.t[0] = to->unk94.vx;
        matrix->mtx.t[1] = to->unk94.vy;
        matrix->mtx.t[2] = to->unk94.vz;
    } else {
        matrix->mtx.t[0] = from->unk94.vx;
        matrix->mtx.t[1] = from->unk94.vy;
        matrix->mtx.t[2] = from->unk94.vz;
    }
    CompMatrix(&D_801E8628[0].mtx, &matrix->mtx, &matrix->mtx);
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801E849C before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801E849C += 3;
}

void func_801B2268(void) {
    MATRIX *base = &D_801E85E8.mtx;
    MATRIX *local = &D_801E847C->unk20.mtx;
    D_801E8628_Struct *result = D_801E9068;
    VECTOR *vec;

    result += D_801E849C[1];
    RotMatrix(&D_801E8498->unk8C, local);
    // The match needs these three calls wrapped in a do { } while (0).
    do {
        MulMatrix0(base, local, &result->mtx);
        SetRotMatrix(base);
        SetTransMatrix(base);
    } while (0);
    vec = (VECTOR *)result->mtx.t;
    RotTrans(&D_801E8498->unk94, vec, &D_801E847C->unkF0.vec.vx);
    // The match needs unk12 reached through vec, so the distance between the two is taken from the struct.
    *(s16 *)((u8 *)vec + (u32)&((D_801E8628_Struct *)0)->parts.unk12 - (u32)((D_801E8628_Struct *)0)->mtx.t) = 0;
    D_801E849C += 2;
}

void func_801B2344(void) {
    D_801E8628_Struct *matrix = func_801A1324();
    D_801E8628_Struct *base = D_801E9068;
    s16 *cell;

    // The match needs the index added in its own statement; indexing the array
    // directly makes gcc load the index before the address.
    base += D_801E849C[1];
    SetRotMatrix(&base->mtx);
    SetTransMatrix(&base->mtx);
    RotTrans(&D_801E8498->unk94, (VECTOR *)matrix->mtx.t, &D_801E847C->unkF0.fields.unk0.word);
    MulMatrix0(&base->mtx, func_801A1440(&D_801E8498->unk8C, D_801E8480->unk4A >> 12), &matrix->mtx);
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801E849C before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801E849C += 3;
}

void func_801B2410(void) {
}

void func_801B2418(void) {
}

void func_801B2420(void) {
}

void func_801B2428(void) {
    s32 x = D_801E849C[1];
    s32 y = D_801E849C[2];
    s32 z = D_801E849C[3];
    s32 baseX = D_801E85D8.vx;
    s32 baseY = D_801E85D8.vy;
    s32 baseZ;
    D_801E8498_Struct *entry = D_801E8498;

    // The match needs the first two D_801E85D8 fields read before the first store and vz after it.
    entry->unk50[0].word = (x - baseX) << 16;
    baseZ = D_801E85D8.vz;
    entry->unk50[1].word = (y - baseY) << 16;
    entry->unk50[2].word = (z - baseZ) << 16;
    func_801A3D34();
    D_801E849C += 4;
}

#ifdef NON_MATCHING
void func_801B24B0(void) {
    D_801E8498_Struct *entry = D_801E8498;
    D_801E8498_Struct *parent;
    // gte_ldtr copies whole registers, so the halfwords are widened here first.
    s32 x;
    s32 y;
    s32 z;

    D_801E8498 = func_801A11DC(D_801E849C[1]);
    parent = func_801A11DC(D_801E8498->unk9C);
    SetRotMatrix(func_801A1440(&parent->unk8C, D_801E849C[2]));
    x = parent->unk94.vx;
    y = parent->unk94.vy;
    z = parent->unk94.vz;
    gte_ldtr(x, y, z);
    RotTrans(&D_801E8498->unk94, &D_801E847C->unkF0.vec, &D_801E847C->unkF0.vec.pad);
    entry->unk50[3].word = D_801E847C->unkF0.vec.vx << 16;
    D_801E8498 = entry;
    entry->unk50[4].word = D_801E847C->unkF0.vec.vy << 16;
    entry->unk50[5].word = D_801E847C->unkF0.vec.vz << 16;
    D_801B3ECC[entry->unk18.bytes[0]]();
    D_801E849C += 3;
}
#else
INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B24B0);
#endif

void func_801B25CC(void) {
    D_801E8498_Struct *target;
    BattleEffectSlot *slot;
    struct EffectAttachment *attach;
    func_801B25CC_parent parent;
    D_801E8628_Struct *matrix;
    s16 *cell;
    s32 offset;
    s32 joint;
    s32 length;
    s32 scale;
    s32 value; // the match needs this local reused for the top bits of unk4A and the table index

    if (D_801E8480->unk4A & D_801E8480_STRUCT_UNK4A_FLAG_400) {
        slot = D_801E848C->unk60[D_801E8498->unk18.bytes[3]];
        attach = &slot->unk060;
        parent.mtx = &slot->mtx;
    } else {
        target = func_801A11DC(D_801E849C[1]);
        parent.block = target->unkB8[1].unkBCPtr;
        if (parent.block == NULL) {
            goto skip; // Putting the code at skip here and returning breaks the match.
        }
        attach = (struct EffectAttachment *)&parent.block->unk10; // the block ends before unk00C, which isn't read here
        parent.mtx = NULL;
    }
    if (D_801E8480->unk4A & D_801E8480_STRUCT_UNK4A_FLAG_800) {
        offset = D_801E849C[2];
        // The match needs this read through a pointer; indexing D_801E849C lets gcc move it after the update.
        cell = &D_801E849C[3];
        length = *cell;
        D_801E849C += 4;
        joint = offset & 0xFF;
        offset = (u16)offset >> 8;
        scale = length << 4;
    } else {
        offset = 0;
        scale = 4096;
        joint = D_801E8498->unk8C.vx;
        D_801E849C += 2;
    }
    if (parent.mtx == NULL) {
        parent.view = &((func_801B25CC_view *)D_801E847C)->unk60;
        // The match needs the same local for this source and the matrix written below, which is why it is cast.
        matrix = (D_801E8628_Struct *)D_801E8FE8;
        parent.view->unk0.words[0] = matrix->words[0];
        parent.view->unk0.words[1] = matrix->words[1];
        parent.view->unk0.words[2] = matrix->words[2];
        parent.view->unk0.words[3] = matrix->words[3];
        // The match needs the last word stored through a cast; storing to words[4] lets gcc load D_801E8498 first.
        *(s32 *)&parent.view->unk0.mtx.m[2][2] = matrix->words[4];
        parent.view->unk0.mtx.t[0] = D_801E8498->unk94.vx;
        parent.view->unk0.mtx.t[1] = D_801E8498->unk94.vy;
        parent.view->unk0.mtx.t[2] = D_801E8498->unk94.vz;
        parent.view->unk20.vx = target->unk8C.vx << 4;
        parent.view->unk20.vy = target->unk8C.vy << 4;
        parent.view->unk20.vz = target->unk8C.vz << 4;
        ScaleMatrix(parent.mtx, &parent.view->unk20);
    }
    func_800BC420(attach);
    parent.mtx = func_801A21F8(attach, joint, scale, parent.mtx);
    value = D_801E8480->unk4A >> 12;
    switch (value) {
    case 2:
        if (offset == 0) {
            matrix = func_801A1324();
        } else {
            // The match needs the pointer added first; GET_OFFSET swaps the operands.
            matrix = (D_801E8628_Struct *)((u8 *)D_801E8498 + offset);
        }
        func_801A15C0(&matrix->mtx, parent.mtx);
        matrix->mtx.t[0] = D_801E847C->unkF0.vec.vx;
        matrix->mtx.t[1] = D_801E847C->unkF0.vec.vy;
        matrix->mtx.t[2] = D_801E847C->unkF0.vec.vz;
        break;
    case 1:
        matrix = func_801A1324();
        func_801A15C0(&matrix->mtx, parent.mtx);
        matrix->mtx.t[0] = D_801E847C->unkF0.vec.vx;
        matrix->mtx.t[1] = D_801E847C->unkF0.vec.vy;
        matrix->mtx.t[2] = D_801E847C->unkF0.vec.vz;
        CompMatrix(&D_801E8628[0].mtx, &matrix->mtx, &matrix->mtx);
        matrix->parts.unk12 = 0;
        break;
    default:
        D_801E8498->unk50[3].word = D_801E847C->unkF0.vec.vx << 16;
        D_801E8498->unk50[4].word = D_801E847C->unkF0.vec.vy << 16;
        D_801E8498->unk50[5].word = D_801E847C->unkF0.vec.vz << 16;
        value = D_801E8498->unk18.bytes[0];
        D_801B3ECC[value]();
        break;
    }
    return;

skip:
    if (D_801E8480->unk4A & D_801E8480_STRUCT_UNK4A_FLAG_800) {
        D_801E849C += 4;
    } else {
        D_801E849C += 2;
    }
}

void func_801B293C(void) {
}

void func_801B2944(void) {
}

void func_801B294C(void) {
    D_801E8498->unkB8[1].ptr = NULL;
    D_801E8498->unkCC &= 0x2FFFFFF;
    D_801E8498->unkD8 = func_801A16FC(D_801E849C[1]);
    func_801A1188(1);
    D_801E849C += 2;
}

void func_801B29C8(void) {
    func_801B294C();
    D_801E8498->unk1C = 2;
}

void func_801B29F4(void) {
    s16 *dest;

    func_801B294C();
    D_801E8498->unk1C = 9;
    // The match needs a pointer to the field; a direct store is moved after the D_801E849C update.
    dest = &D_801E8498->unkB8[2].half[1];
    *dest = *D_801E849C++;
}

void func_801B2A3C(void) {
    D_801E8498->unkCC = (D_801E8498->unkCC & D_801E8498_STRUCT_UNKCC_FLAG_2000000) | 0x808080;
    D_801E8498->unkD8 = func_801A16FC(D_801E849C[2]);
    D_801E8498->unkB8[0].word = D_801E849C[3] << 4;
    D_801E8498->unkB8[1].ptr = NULL;
    func_801A1188(D_801E849C[1]);
    D_801E849C += 4;
}

void func_801B2AD4(void) {
    D_801E8498->unkB8[1].ptr = NULL;
    D_801E8498->unkCC &= 0x2FFFFFF;
    D_801E8498->unkD8 = func_801A16FC(D_801E849C[1]);
    func_801A1188(D_801E8480->unk4A >> 9);
    D_801E849C += 2;
}

void func_801B2B5C(void) {
    D_801E8498->unkB8[1].ptr = D_801E849C + 1;
    D_801E849C += 4;
}

void func_801B2B80(void) {
}

void func_801B2B88(void) {
}

void func_801B2B90(void) {
}

void func_801B2B98(void) {
    D_801E8498_Struct *temp;

    D_801E8498->unkB8[0].word = D_801E849C[1];
    func_801A1188(2);
    temp = D_801E8498;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801E849C += 2;
}

void func_801B2C00(void) {
    func_801B2B98();
    D_801E8498->unk1C = 3;
}

void func_801B2C2C(void) {
    D_801E8498_Struct *temp;

    D_801E8498->unkB8[0].word = D_801E849C[1];
    func_801A114C(D_801E8480->unk42);
    temp = D_801E8498;
    temp->unk1C = 11;
    temp->unkCC = 0x40000000;
    D_801E849C += 2;
}

void func_801B2CA4(void) {
    s32 index = D_801E849C[1];
    D_801E8498_Struct *source;
    D_801E8498_Struct *entry;
    s32 value;

    D_801E8498->unkB8[0].word = index;
    source = func_801A11DC(index);
    func_801A114C(D_801E8480->unk42);
    entry = D_801E8498;
    entry->unk1C = 4;
    entry->unkCC = (entry->unkCC & D_801E8498_STRUCT_UNKCC_FLAG_2000000) | D_801E8498_STRUCT_UNKCC_FLAG_20000000;
    value = source->unk8C.vy;
    D_801E8498->unkB8[1].word = func_801A1674(value);
    D_801E8498->unkB8[2].word = func_801A1674(value);
    D_801E8498->unkB8[3].word = func_801A1674(value);
    D_801E849C += 2;
}

void func_801B2D6C(void) {
    s32 red;
    s32 green;
    s32 blue;

    D_801E8498->unkB8[0].word = D_801E849C[1];
    red = D_801E849C[2];
    green = D_801E849C[3] << 8;
    blue = D_801E849C[4] << 16;
    D_801E8498->unkB8[1].word = red | green | blue;
    red = D_801E849C[5];
    green = D_801E849C[6] << 8;
    blue = D_801E849C[7] << 16;
    D_801E8498->unkB8[2].word = red | green | blue;
    D_801E8498->unkCC = (D_801E8498->unkCC & D_801E8498_STRUCT_UNKCC_FLAG_2000000) |
                        D_801E8498_STRUCT_UNKCC_FLAG_8000000 | D_801E8498_STRUCT_UNKCC_FLAG_10000000 |
                        D_801E8498_STRUCT_UNKCC_FLAG_20000000;
    D_801E8498->unk1C = 26;
    D_801E8498->unk18.bytes[0] = 0;
    func_801A114C(D_801E8480->unk42);
    D_801E849C += 8;
}

void func_801B2E38(void) {
}

void func_801B2E40(void) {
    s32 value = D_801E849C[1];

    if (value == -1) {
        value = 0;
    }
    D_801E8498->unkE1 = value;
    D_801E849C += 2;
}

void func_801B2E80(void) {
    SetFarColor(D_801E8498->unk8C.vx, D_801E8498->unk8C.vy, D_801E8498->unk8C.vz);
    SetFogNear(D_801E8498->unk94.vx, D_801E8498->unk94.vy);
    D_801E849C++;
}

void func_801B2EE8(void) {
    SetFarColor(D_801E8498->unk8C.vx, D_801E8498->unk8C.vy, D_801E8498->unk8C.vz);
    SetFogFar(D_801E8498->unk94.vx, D_801E8498->unk94.vy);
    D_801E849C++;
}

#ifdef NON_MATCHING
void func_801B2F50(void) {
    D_801E849C += 2;
}
#else
INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B2F50);
#endif

void func_801B2F68(void) {
    s32 i;
    // The match needs value, word and dst to be reused for the unrelated steps below.
    s32 value;
    s32 *word;
    s32 *dst;
    s32 (*unkD8)[2];
    s32 (*unk120)[2];
    BattleEffectSlot *slot;

    word = &D_801E8494->unk8.word;
    *word = 0x80000000;
    D_801E8484->unk74.ptr = D_801E8484->unk70;
    word = (s32 *)D_801E7F18[1];
    value = word[7];
    D_801E8498 = D_801E8484->unk90 = (D_801E8498_Struct *)((u8 *)word + value);
    dst = (s32 *)D_801E8528;
    word = (s32 *)D_801E84A8;
    value = -1;
    // Both byte lists are filled a word at a time. The match needs i to count bytes.
    for (i = 0; i < D_801E8528_COUNT; i += sizeof(s32)) {
        *(s32 *)((u8 *)word + i) = *(s32 *)((u8 *)dst + i) = value;
    }
    D_801E84A8[0] = 0;
    D_801E848C->unk18 = 1;
    // unk40 and unk14 are cleared through word because a direct store doesn't match.
    word = &D_801E848C->unk40.word;
    *word = 0;
    D_801E848C->unk0 = -0x8000;
    D_801E848C->unk2 = 0;
    D_801E848C->unk1A = 0;
    D_801E8494->unkC.word = 0x04000080;
    D_801E848C->unk38 = 8;
    word = &D_801E848C->unk14.word;
    *word = 0;
    D_801E848C->unk3A = 0;
    D_801E9364 = 0;
    D_801E9365 = 0xFF;
    D_801E8480->unk45 = 0;
    D_801E8484->unkA2 = 0;
    D_801E848C->unk168[2] = 0;
    D_801E848C->unk168[1] = 0;
    D_801E848C->unk168[0] = 0;
    // Indexing word here makes the compiler clear the array backwards.
    word = (s32 *)D_801E8E28;
    for (i = 0; i < D_801E8E28_COUNT / 2; i++) {
        *word++ = 0;
    }
    // Indexing D_801E8498 or walking it with a struct pointer doesn't match.
    word = D_801E8498->unk0;
    for (i = 0; i < D_801E848C->unk38; i++) {
        *word = 0;
        word += sizeof(D_801E8498_Struct) / sizeof(s32);
    }
    func_801A0FB4(0);
    D_801E8498->unk12 = 0;
    func_801B33C8();
    // The match needs word for unk84 here, so its entries are indexed by hand.
    word = D_801E848C->unk84[0].words;
    unkD8 = D_801E848C->unkD8;
    unk120 = D_801E848C->unk120;
    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        slot = &D_800EF2D0[i];
        D_801E848C->unk60[i] = slot;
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
    D_801E8498->unk0[0] = (s32)D_801E8484->unk94;
}

static void func_801B3194(void) {
    D_801E8494->unk0 = 1;
    func_801B2F68();
}

void func_801B31C0(void) {
    func_801B31C0_value value;
    D_801E8498_Struct *entry;
    s32 *word;
    s32 i;

    if (D_801E8484->unkD0 < D_801E8484->unkD1) {
        value.ptr = D_801E849C;
        entry = D_801E8498;
        D_801E8484->unkD0++;
        func_801B2F68();
        D_801E849C = value.ptr;
        D_801E8498 = entry;
        // The match needs the pointer stepped here; indexing it moves the load.
        value.word = *++value.ptr;
        // The offset is in bytes.
        D_801E849C = (s16 *)((u8 *)D_801E849C + value.word);
        D_801E8480->unk44 = 0;
        D_801E8480->unk3E = 0;
    } else {
        // The byte list is filled a word at a time. Indexing word here makes the compiler fill it backwards.
        word = (s32 *)D_801E84A8;
        value.word = -1;
        for (i = 0; i < D_801E84A8_COUNT / 4; i++) {
            *word++ = value.word;
        }
        // unk8 is cleared through word because a direct store doesn't match.
        word = &D_801E8494->unk8.word;
        *word = 0;
        D_801E849C = NULL;
        D_801E8498->unk0[0] = D_801E8498->unk0[1] = D_801E8498->unk0[2] = 0;
        D_801E8480->unk3E = -1;
        D_801E848C->unk18 = 0;
        D_801E848C->unk1A = 4;
    }
}

void func_801B32D0(void) {
    s32 count = D_801E848C->unk1A;

    if (count > 0) {
        D_801E848C->unk1A = count - 1;
        return;
    }
    func_801B33A8();
    if (D_801E8484->unk70 != NULL) {
        D_801E8484->unk74.ptr = NULL;
        D_801E8484->unk70 = NULL;
    }
}

void func_801B3334(void) {
    if (D_801E8484->unkD0 >= D_801E8484->unkD1) {
        // The offset is in bytes.
        D_801E849C = (s16 *)((u8 *)D_801E849C + D_801E849C[1]);
    } else {
        D_801E8484->unkD0++;
        func_801B33C8();
        D_801E849C += 2;
    }
}

static void func_801B33A8(void) {
    s32 *unk8 = &D_801E8494->unk8.word; // a D_801E8494_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801E8494->unk0 = 0;
    D_801E848C->unk1A = 0;
}

static void func_801B33C8(void) {
    EffectAnimSet *animSet;
    EffectAnim *anim;
    func_801B33C8_result result;
    BattleEffectSlot *entry;
    SubEntry *part;
    s16 *dest;
    s32 i;
    s32 count;
    s32 seen;
    s32 value; // The match needs this reused for the byte offset and the bit.

    value = D_801E8484->unkD0;
    animSet = D_801E8484->unkC0;
    value *= sizeof(EffectAnim);
    anim = animSet->anims;
    anim = GET_OFFSET(EffectAnim, anim, value);
    D_801E8484->unkCC = anim;
    result.anim = anim;
    D_801E848C->unk44 = animSet->slot;
    D_801E848C->unk48[0] = animSet->anims->parts->half[0].unk0;
    for (i = 0, entry = D_800EF2D0, dest = D_801E848C->unk4E; i < D_800EF2D0_COUNT; entry++, dest++, i++) {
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
            D_801E848C->unk48[count] = result.word;
            seen |= value;
            D_801E848C->unkCC[result.word] = count;
            count++;
        }
    }
    D_801E8498->unk18.bytes[3] = D_801E848C->unk48[0];
    D_801E848C->unk40.parts.unk1 = count;
}

// The match needs the gotos here. With loops, gcc loads the globals' addresses before the loop, and with the code
// after run_script nested in its if, that code isn't placed at the end.
static void func_801B34D4(void) {
    s32 value; // The match needs this reused for the list entry, the wait and the script halfword.
    s32 script;

    D_801E8480->unk3E = 0;
    D_801E8480->unk4C = D_801E8480->unk38;
    D_801E8480->unk44 = 0;
next_entry:
    value = D_801E84A8[D_801E8480->unk44];
    if (value == D_801E84A8_VALUE_FF) {
        return;
    }
    if (D_801E8480->unk45 == 0 || value & D_801E84A8_FLAG_80) {
        D_801E8480->unk42 = value & ~D_801E84A8_FLAG_80;
        // The match needs the byte offset added first; indexing swaps the operands.
        D_801E8498 = GET_OFFSET(D_801E8498_Struct, D_801E8484->unk90,
                                D_801E8480->unk42 * sizeof(D_801E8498_Struct));
        D_801E8480->unk43 = 0;
        do {
            // unk0 holds addresses as s32.
            script = D_801E8498->unk0[D_801E8480->unk43];
            D_801E849C = (s16 *)script;
            if (PSX_IS_PTR(script)) {
                goto run_script;
            }
        script_done:
            D_801E8480->unk43++;
        } while (D_801E8480->unk43 < D_801E8498_STRUCT_UNK0_COUNT);
    }
    D_801E8480->unk44++;
    goto next_entry;

run_script:
    value = D_801E8498->unkC[D_801E8480->unk43];
    if (value > 0) {
        value -= D_801E8498->unkC8;
        D_801E8498->unkC[D_801E8480->unk43] = value;
    } else {
    loop:
        value = *D_801E849C;
        D_801E8480->unk4A = value;
        // The match needs the mask in its own statement.
        value &= D_801E8480_STRUCT_UNK4A_MASK_1FF;
        D_801B425C[value]();
        if (D_801E8480->unk3E == 0) {
            goto loop;
        }
        value = D_801E8480->unk3E - D_801E8498->unkC8;
        D_801E8498->unkC[D_801E8480->unk43] += value;
        D_801E8480->unk3E = 0;
        D_801E8498->unk0[D_801E8480->unk43] = (s32)D_801E849C;
    }
    goto script_done;
}

void func_801B36CC(void) {
    D_801E8480->unk3E = (D_801E8480->unk4A >> 9) << 7;
    D_801E849C++;
}

static void func_801B36F8(void) {
    s32 i;
    s32 value; // The match needs this reused for unk42 and unk12.
    u16 *entry;

    if (D_801E8480->unk43 == 0) {
        D_801E8498->unk0[0] = 0;
        D_801E8498->unk0[1] = 0;
        D_801E8498->unk0[2] = 0;
        // The first two halfwords of unkC are cleared as one packed word.
        *(s32 *)D_801E8498->unkC = 0;
        value = D_801E8480->unk42;
        func_801A1030(value);
        func_801A10EC(value);
        D_801E849C = NULL;
        D_801E848C->unk18--;
        D_801E8480->unk3E = D_801E8498->unkC8;
        D_801E8480->unk44--;
        value = D_801E8498->unk12;
        // The match needs the entries read as unsigned through a pointer walk; indexing the array doesn't match.
        entry = (u16 *)D_801E8E28;
        for (i = 0; i < D_801E8E28_COUNT; i++, entry++) {
            if (value == *entry) {
                *entry = 0;
                return;
            }
        }
    } else {
        D_801E849C = NULL;
        D_801E8480->unk3E = -0x8000;
    }
}

void func_801B37F4(void) {
    if (func_801A11DC(D_801E849C[1]) == D_801E8484->unk90) {
        func_801B36F8();
    } else {
        D_801E8480->unk3E = 0x80;
    }
}

void func_801B3858(void) {
}

void func_801B3860(void) {
    if (D_801E8484->unk0 & D_801E8484_STRUCT_UNK0_FLAG_8000) {
        D_801E849C += 2;
    } else {
        // The offset is in bytes.
        D_801E849C = (s16 *)((u8 *)D_801E849C + D_801E849C[1]);
    }
}

void func_801B38B8(void) {
    if (D_801E8484->unk0 & D_801E8484_STRUCT_UNK0_FLAG_8000) {
        // The offset is in bytes.
        D_801E849C = (s16 *)((u8 *)D_801E849C + D_801E849C[1]);
    } else {
        D_801E849C += 2;
    }
}

void func_801B3910(void) {
    D_801E849C += 2;
}

void func_801B3928(void) {
    if (D_801E8484->unk0 & D_801E8484_STRUCT_UNK0_FLAG_2000) {
        D_801E849C += 2;
    } else {
        // The offset is in bytes.
        D_801E849C = (s16 *)((u8 *)D_801E849C + D_801E849C[1]);
    }
}

void func_801B3980(void) {
    s32 value = func_801A16CC(D_801E849C[1]) * D_801E8498->unkC8;

    D_801E849C += 2;
    if (value != 0) {
        D_801E8480->unk3E = value;
    }
}

void func_801B39F4(void) {
    s32 value = D_801E849C[1];

    value *= D_801E848C->unkCC[D_801E8498->unk18.bytes[3]];
    D_801E849C += 2;
    D_801E8480->unk3E = value << 7;
}

void func_801B3A44(void) {
    D_801E847C->unkF0.fields.unk0.word = D_801E8498->unkB8[3].word;
    func_801A1638();
    D_801E849C++;
}

// The match needs the gotos here. With loops, gcc loads the globals' addresses before the loop, and with the code
// after run_script nested in its if, that code isn't placed at the end.
static void func_801B3A88(void) {
    s32 value; // The match needs this reused for the list entry, the wait and the script halfword.
    s32 script;

    D_801E8480->unk3E = 0;
    D_801E8480->unk44 = 0;
next_entry:
    value = D_801E84A8[D_801E8480->unk44];
    if (value == D_801E84A8_VALUE_FF) {
        return;
    }
    if (D_801E8480->unk45 == 0 || value & D_801E84A8_FLAG_80) {
        D_801E8480->unk42 = value & ~D_801E84A8_FLAG_80;
        // The match needs the byte offset added first; indexing swaps the operands.
        D_801E8498 = GET_OFFSET(D_801E8498_Struct, D_801E8484->unk90,
                                D_801E8480->unk42 * sizeof(D_801E8498_Struct));
        D_801E8480->unk43 = 0;
        do {
            // unk0 holds addresses as s32.
            script = D_801E8498->unk0[D_801E8480->unk43];
            D_801E849C = (s16 *)PSX_KUSEG_ADDR(script);
            if (PSX_IS_KUSEG(script)) {
                goto run_script;
            }
        script_done:
            D_801E8480->unk43++;
        } while (D_801E8480->unk43 < D_801E8498_STRUCT_UNK0_COUNT);
    }
    D_801E8480->unk44++;
    goto next_entry;

run_script:
    value = D_801E8498->unkC[D_801E8480->unk43];
    if (value > 0) {
        value -= D_801E8498->unkC8;
        D_801E8498->unkC[D_801E8480->unk43] = value;
    } else {
    loop:
        value = *D_801E849C;
        D_801E8480->unk4A = value;
        // The match needs the mask in its own statement.
        value &= D_801E8480_STRUCT_UNK4A_MASK_1FF;
        D_801B425C[value]();
        if (D_801E8480->unk3E == 0) {
            goto loop;
        }
        value = D_801E8480->unk3E - D_801E8498->unkC8;
        D_801E8498->unkC[D_801E8480->unk43] += value;
        D_801E8480->unk3E = 0;
        D_801E8498->unk0[D_801E8480->unk43] = PSX_KUSEG_AS((s32)D_801E849C, D_801E8498->unk0[D_801E8480->unk43]);
    }
    goto script_done;
}

static void func_801B3C78(void) {
    D_801E8484->unkA0 = 563;
}
