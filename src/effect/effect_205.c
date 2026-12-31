/**
 * @file effect_205.c
 * @brief Brothers Summon (Brotherly Love)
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
#include "effect/effect_205.h"
#include "cd.h"
#include "snd_init.h"
#include "battle/bc_object17.h"
#include "battle/bc_object2.h"
#include "effect/gte_func_801934CC.h"
#include "btl_transition.h"
#include "peripherals/vibration.h"
#include "battle/bc_object12b.h"

#define FUNC_80195108_MODE 0xE1000040

#define FUNC_80195108_POINTS_COUNT 9

// func_801954A8 saves the start position of its target in the entry, where D_801B5528_Struct has padding and unkB8.
typedef struct {
    /** 0x00 */ u8 pad0[0xA8];
    /** 0xA8 */ SVECTOR unkA8;
    /** 0xB0 */ u8 padB0[0x10];
    /** 0xC0 */ SVECTOR unkC0;
} func_801954A8_entry;

// func_801954A8 lays the middle of D_801B550C_Struct out differently: its two matrices overlap the shared fields.
typedef struct {
    /** 0x00 */ u8 pad0[0x80];
    /** 0x80 */ SVECTOR unk80;
    /** 0x88 */ u8 pad88[0x14];
    /** 0x9C */ s32 unk9C;
    /** 0xA0 */ MATRIX unkA0;
    /** 0xC0 */ SVECTOR unkC0;
    /** 0xC8 */ u8 padC8[0x18];
    /** 0xE0 */ MATRIX unkE0;
} func_801954A8_view;

typedef struct {
    /** 0x00 */ u8 pad0[0xB0];
    /** 0xB0 */ union {
        SVECTOR points[FUNC_80195108_POINTS_COUNT];
        struct {
            /** 0x00 */ u8 pad0[0x20];
            /** 0x20 */ SVECTOR unk20;
            /** 0x28 */ SVECTOR unk28;
        } sv;
    } unkB0;
    /** 0xF8 */ u8 padF8[0x4];
    /** 0xFC */ s32 unkFC;
} func_80195108_view;

// A draw mode packet and a gouraud triangle in one.
typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s32 unk1C;
    /** 0x20 */ s32 unk20;
} func_80195108_prim;

#define D_801B552C_VALUE_7654 0x7654
#define D_801B5538_FLAG_80 0x80
#define D_801B5538_VALUE_FF 0xFF
#define D_801B55B8_VALUE_FF 0xFF
#define D_801B55B8_FLAG_80 0x80
#define FUNC_801919C4_CODE_F4 0x2A000000
#define FUNC_801911DC_VALUE_FFF0 0xFFF0
#define FUNC_801911DC_FLAG_4000 0x4000
#define FUNC_801911DC_MASK_3FFF 0x3FFF
#define FUNC_801911DC_MASK_3 0x3
#define FUNC_80191440_COUNT 6
#define FUNC_80191D54_FLAG_8000 0x8000
#define FUNC_80191D54_MASK_7F00 0x7F00
#define FUNC_80191D54_MASK_FF 0xFF
#define FUNC_80191D54_MASK_2FFFFFF 0x2FFFFFF
#define FUNC_80191D54_VALUE_2C000000 0x2C000000
#define FUNC_80191E8C_COUNT 12
#define FUNC_80192200_FLAG_8000 0x8000
#define FUNC_80192A18_MAX 10000
#define FUNC_80193EB4_COUNT 6
#define FUNC_80194980_MASK_FFF 0xFFF
#define FUNC_80195768_COUNT 0xFFF
#define FUNC_801973E0_SIZE 20
#define FUNC_801986D8_COUNT 4
#define FUNC_8019879C_COUNT 4
#define FUNC_80198D38_COUNT 3
#define FUNC_80198E88_SIZE 16
#define FUNC_80199BDC_COUNT 3
#define FUNC_8019A044_FLAG_8000 0x8000
#define FUNC_8019A044_MASK_7FFF 0x7FFF
#define FUNC_8019A0E8_FLAG_20 0x20
#define FUNC_8019A0E8_FLAG_80 0x80
#define FUNC_8019A0E8_MASK_1F 0x1F
#define FUNC_8019A0E8_MASK_7F 0x7F
#define FUNC_8019A0E8_MASK_7FFF 0x7FFF
#define FUNC_8019A0E8_VALUE_363 363
#define FUNC_8019A0E8_VALUE_FF 0xFF
#define FUNC_8019ABEC_MASK_3FFF 0x3FFF
#define FUNC_8019AECC_INDEX 3
#define FUNC_8019AECC_SCENE_63 63
#define FUNC_8019B0F8_COUNT 6
#define FUNC_8019B0F8_MASK_F 0xF
#define FUNC_8019B0F8_OFFSET 10
#define FUNC_8019BE44_VALUE_61 0x61
#define FUNC_8019BF40_OUTER_COUNT 2
#define FUNC_8019BF40_INNER_COUNT 3
#define FUNC_8019CAB0_COUNT 4
#define FUNC_8019D244_VALUE_3 3
#define FUNC_8019DFBC_COUNT 128
#define FUNC_8019E340_VALUE_808000 0x808000
#define FUNC_80192F30_POINTS_COUNT 9
#define FUNC_80192F30_MODE 0xE1000040
#define FUNC_80192F30_MASK_3FFC 0x3FFC
#define FUNC_80192F30_CODE_G3 0x32000000

// func_80192F30 builds the nine points of its shape at 0xB0, over fields that D_801B550C_Struct has there.
typedef struct {
    /** 0x00 */ u8 pad0[0xB0];
    /** 0xB0 */ union {
        SVECTOR points[FUNC_80192F30_POINTS_COUNT];
        struct {
            /** 0x00 */ u8 pad0[0x20];
            /** 0x20 */ SVECTOR unk20;
            /** 0x28 */ SVECTOR unk28;
        } sv;
    } unkB0;
    /** 0xF8 */ u8 padF8[0x4];
    /** 0xFC */ s32 unkFC;
} func_80192F30_view;

// A draw mode packet and a gouraud triangle in one.
typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s32 unk1C;
    /** 0x20 */ s32 unk20;
} func_80192F30_prim;

// The mesh and the attachment of a D_800EF738 entry, which BattleTint has as bytes.
typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ EffectMesh unk4;
    /** 0x14 */ struct EffectAttachment unk14;
    /** 0x28 */ u8 pad28[0x4];
} func_80191758_tint;

typedef struct {
    /** 0x000 */ D_801B550C_Struct unk0;
    /** 0x100 */ D_801B5510_Struct unk100;
    /** 0x150 */ u8 pad150[0x30];
} func_80190184_scratch;

/**
 * func_80191440, func_80193894, func_8019726C, func_801974A0 and func_80197610 lay the end of
 * D_801B550C_Struct out differently: their matrix at 0xE0 overlaps both unkD0 and unkF0, and at 0xC0 the matrix
 * of the first and the scale vector of the last two overlap unkD0, so no field of the shared struct can hold them.
 */
typedef struct {
    /** 0x00 */ u8 pad0[0xC0];
    /** 0xC0 */ D_801B550C_Struct_Unk20 unkC0[2];
} func_80197610_view;

/**
 * func_80192884 keeps four vectors in a row from 0xD0. The first two cover the memory where D_801B550C_Struct has the
 * matrix unkD0, and the last two that of unkF0.
 */
typedef struct {
    /** 0x00 */ u8 pad0[0xD0];
    /** 0xD0 */ VECTOR unkD0[4];
} func_80192884_view;

/**
 * func_80192A18 keeps three vectors in a row from 0xD0, the last one in unkF0. The first two cover the memory
 * where D_801B550C_Struct has the matrix unkD0.
 */
typedef struct {
    /** 0x00 */ u8 pad0[0xD0];
    /** 0xD0 */ VECTOR unkD0[3];
} func_80192A18_view;

typedef union {
    struct {
        /** 0x00 */ u8 pad0[0xD4];
        /** 0xD4 */ VECTOR unkD4;
    } vector;
    struct {
        /** 0x00 */ u8 pad0[0xE0];
        /** 0xE0 */ D_801B56B8_Struct unkE0;
    } matrix;
} func_801937C8_view;

// func_80193EB4 copies six words in a row from 0xB0, where D_801B5528_Struct has both unkB0 and unkB8.
typedef struct {
    /** 0x00 */ u8 pad0[0xB0];
    /** 0xB0 */ s32 unkB0[FUNC_80193EB4_COUNT];
} func_80193EB4_entry;

// func_80193EB4 keeps six words in a row from 0x30, where D_801B550C_Struct has the end of unk20, unk40 and unk44.
typedef struct {
    /** 0x00 */ u8 pad0[0x30];
    /** 0x30 */ s32 unk30[FUNC_80193EB4_COUNT];
} func_80193EB4_scratch;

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
} func_80194980_triangle;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
} func_80194980_quad;

// The match needs one local for both the compared value and the address of D_801B56B8; with two, the last
// address is loaded into another register.
typedef union {
    s32 word;
    D_801B56B8_Struct *matrix;
} func_80191324_value;

// The match needs one local for both the list searched and the entry returned; with two, the list's address is
// loaded into another register.
typedef union {
    u8 *list;
    D_801B56B8_Struct *matrix;
} func_801913B4_value;

// The match needs one local for both the word copied to and the matrix built there afterwards.
typedef union {
    s32 *words;
    MATRIX *mtx;
} func_80191440_matrix;

// The match needs one local for the words cleared at the start and the file read after them.
typedef union {
    s32 *words;
    D_801B4FA8_Struct *file;
} func_80190234_word;

// The match needs one local for both the file read and the matrix copied to; with two, the registers differ.
typedef union {
    D_801B4FA8_Struct *file;
    D_801B6078_Struct *matrix;
} func_80190234_data;

// The match needs one local for both the index passed in and the pointer returned.
typedef union {
    s32 word;
    u8 *ptr;
} func_80190B44_result;

typedef union {
    D_801B5528_Struct *ptr;
    s32 word;
} func_8019EC24_saved;

// The match needs one local for both the list index and the saved D_801B5528; with two, gcc merges the saved
// pointer with the local it is copied from.
typedef union {
    D_801B5528_Struct *ptr;
    s32 word;
} func_8019CC8C_saved;

// The match needs one local for both the copy's destination and the old value of the counter; with two, the
// copy's pointers swap registers.
typedef union {
    s32 *words;
    s32 word;
} func_8019CC8C_dst;

// The match needs one local for both the picked entry and the first byte of each of its parts.
typedef union {
    EffectAnim *anim;
    s32 word;
} func_801A0750_result;

// The match needs one local for the saved D_801B552C, the script's byte offset and the fill value; with separate
// ones, the registers differ.
typedef union {
    s16 *ptr;
    s32 word;
} func_801A0548_value;

// The match needs one local for both the table entry and the script pointer.
typedef union {
    D_801A163C_Struct *entry;
    s16 *ptr;
} func_8019B0F8_src;

// The match needs one local for the unk50 entry, the script pointer and the compared value; with separate ones,
// the registers differ.
typedef union {
    D_801B5528_Struct_Unk50 *entry;
    s16 *ptr;
    s32 word;
} func_8019A6BC_limit;

typedef struct {
    /** 0x00 */ D_801B56B8_Struct unk0;
    /** 0x20 */ VECTOR unk20;
} func_8019F2A4_view_Unk60;

// func_80194E20 and func_8019F2A4 build a matrix at 0x60, and func_8019F2A4 a scale vector at 0x80. The matrix covers
// the memory where D_801B550C_Struct has unk60, unk64 and unk6C.
typedef struct {
    /** 0x00 */ u8 pad0[0x60];
    /** 0x60 */ func_8019F2A4_view_Unk60 unk60;
} func_8019F2A4_view;

// The match needs one local for the block read from unkB8, the matrix built in D_801B550C and the matrix passed on.
typedef union {
    D_801B5528_Struct_UnkBC_Struct *block;
    func_8019F2A4_view_Unk60 *view;
    MATRIX *mtx;
} func_8019F2A4_parent;

// The match needs one local for the linked slot, the loop counter, the slot array and the slot index; with separate
// ones, the registers differ.
typedef union {
    BattleEffectSlot *ptr;
    s32 word;
} func_8019CFD4_value;

// The match needs one local for the file read, the vector found in it and the matrix built on the other path.
typedef union {
    s32 *words;
    SVECTOR *sv;
    MATRIX *mtx;
} func_8019F858_from;

// func_801947C0 builds a matrix at 0x80 from the one at 0xE0 and scales it by the vector at 0x60. D_801B550C_Struct
// has a pointer at 0x60, and its unk80, unk90, unkD0 and unkF0 each cover only part of a matrix.
typedef struct {
    /** 0x00 */ u8 pad0[0x60];
    /** 0x60 */ VECTOR unk60;
    /** 0x70 */ u8 pad70[0x10];
    /** 0x80 */ MATRIX unk80;
    /** 0xA0 */ u8 padA0[0x40];
    /** 0xE0 */ MATRIX unkE0;
} func_801947C0_view;

// The match needs one local for the file, the counter and the vectors written; separate ones change the registers.
typedef union {
    D_801B4FA8_Struct *file;
    s32 word;
    SVECTOR *vector;
} func_80199D98_value;

// The match needs one local for both the entry and the script pointer.
typedef union {
    D_801B5528_Struct *entry;
    s16 *args;
} func_80199D98_source;

#define FUNC_80195D8C_UNK90_FLAG_10 0x10
#define FUNC_80195D8C_CLIP_MASK 0x46
#define D_801A1314_COUNT 60
#define D_801A1404_COUNT 20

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
} func_80195D8C_mesh; /* 0x24 */

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ union {
        s32 word;
        struct {
            /** 0x0 */ u16 unk0;
            /** 0x2 */ u16 unk2;
        } half;
    } unk4;
} func_80195D8C_vertex;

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
    /** 0x68 */ func_80195D8C_mesh *unk68;
    /** 0x6C */ void *unk6C;
    /** 0x70 */ s32 unk70;
    /** 0x74 */ SVECTOR *unk74;
    /** 0x78 */ SVECTOR *unk78;
    /** 0x7C */ func_80195D8C_vertex *unk7C;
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
} func_80195D8C_view;

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
} func_80195D8C_part; /* 0x4 */

typedef struct {
    /** 0x00 */ u32 unk0[3];
    /** 0x0C */ u16 unkC[3];
    /** 0x12 */ u8 pad12[2];
} func_80196680_record; /* 0x14 */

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
} func_80196680_prim; /* 0x24 */

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4[4];
    /** 0x0C */ u16 unkC[4];
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
} func_80196E24_record; /* 0x18 */

typedef struct {
    /** 0x00 */ u32 unk0[4];
    /** 0x10 */ u16 unk10[4];
    /** 0x18 */ u16 unk18[4];
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
} func_80197008_record; /* 0x24 */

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
} func_801978A4_record; /* 0x14 */

typedef struct {
    /** 0x00 */ u8 pad0[0xE0];
    /** 0xE0 */ union {
        SVECTOR corners[4];
        s32 depths[2];
    } unkE0;
} func_801978A4_view;

extern void (*D_801A1314[D_801A1314_COUNT])(void);
extern u8 D_801A1404[D_801A1404_COUNT];

typedef struct {
    /** 0x00 */ u32 unk0[3];
    /** 0x0C */ u16 unkC[3];
    /** 0x12 */ u16 unk12[3];
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
} func_80196A18_record; /* 0x1C */

typedef struct {
    /** 0x00 */ u32 unk0[4];
    /** 0x10 */ u16 unk10[4];
} func_80196C44_record; /* 0x18 */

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
} func_80196C44_prim; /* 0x2C */

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4[3];
    /** 0x0A */ u16 unkA[3];
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
} func_80196844_record; /* 0x14 */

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
static void func_80191ED4(u16 *arg0, s32 arg1, s32 arg2);
void func_80191D54(s32 arg0);
static void func_80191F60(u16 *arg0, s32 arg1);
static void func_80191F80(s32 arg0);
static void func_80192044(s32 arg0);
void func_80192160(s32 arg0);
static void func_80192200(s32 arg0, s32 arg1, s32 arg2);
static void func_801915C0(MATRIX *arg0, MATRIX *arg1);
static void *func_80191604(s32 arg0);
static void func_80191638(void);
void func_801919C4(func_801919C4_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2);
static void func_801920B0(s32 arg0);
static s32 func_80192128(s32 arg0);
static void func_80192660(void);
static s32 func_80192730(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
RECT *func_80191E60(void);
static s32 func_80191E8C(RECT *arg0, u16 *arg1);
void func_80190FB4(s32 arg0);
static void func_80191030(s32 arg0);
void func_8019114C(s32 arg0);
D_801B5528_Struct *func_801911DC(s32 arg0);
static D_801B56B8_Struct *func_80191324(void);
static D_801B56B8_Struct *func_801913B4(s32 arg0);
MATRIX *func_80191440(SVECTOR *arg0, s32 arg1);
s32 func_80191674(s32 arg0);
s32 func_801916CC(s32 arg0);
static s32 *func_801916FC(s32 arg0);
D_801B5528_Struct_UnkD0 *func_80191D04(s32 arg0);
MATRIX *func_80192794(struct EffectAttachment *arg0, s32 arg1, s32 arg2, MATRIX *arg3);
s32 func_80192A18(VECTOR *arg0, MATRIX *arg1);
static s32 func_80192C84(SVECTOR *arg0, SVECTOR *arg1, MATRIX *arg2);
void func_80192F30(struct EffectAttachment *arg0, MATRIX *arg1, s32 arg2, s32 arg3, s32 arg4);
static void func_80193310(void);
static void func_801933BC(void);
static void func_8019365C(void);
void func_80193894(SVECTOR *arg0, SVECTOR *arg1, s32 arg2, s32 arg3);
static void func_80193B90(void);
void func_80198FE4(void);
D_801B5528_Struct_UnkBC_Struct *func_80194394(s32 arg0);
D_801B5528_Struct_UnkBC_Struct *func_8019446C(BattleEffectSlot *arg0);
s32 func_801944FC(D_801B5528_Struct_UnkBC_Struct *arg0);
void func_801945E0(D_801B5528_Struct_UnkBC_Struct *arg0);
void func_8019462C(D_801B5528_Struct_UnkBC_Struct *arg0);
void func_80195108(BattleEffectSlot *arg0, MATRIX *arg1, SVECTOR *arg2, s32 arg3);
void func_80195D8C(s16 *arg0);
void func_8019726C(u32 arg0);
void func_801978A4(void);
static void func_8019A2B0(s32 arg0);
static s32 func_8019E5D8(void);
static s32 func_8019E664(s32 arg0);
void func_80199B60(s32 arg0, s32 arg1);
static void func_8019CA34(void);
void func_8019CC8C(void);
static void func_8019D198(void);
void func_8019D354(void);
void func_8019F624(void);
void func_8019FF20(void);
void func_801A02F0(void);
static void func_801A0750(void);
static void func_801A0730(void);
static void func_801A085C(void);
static void func_801A0A80(void);
static void func_801A051C(void);
static void func_801A0E10(void);
void func_801A1000(void);
void RotTransSV(SVECTOR *v0, SVECTOR *v1, s32 *flag); // psxsdk/libgte.h has no prototype for it
void func_800B8FE4(s32 arg0); // bc_object10.h declares battle's own func_801A0000, which clashes with this file's
void func_800B9048(s32 a0); // bc_object10.h clashes here in the same way
void func_800B7D20(s32 arg0); // bc_object10.h clashes here in the same way

func_800B2A84_List *func_80190000(EffectAnimSet *arg0) {
    D_801B4FA8_Struct *data; // the match needs one local for both addresses

    func_80026CF0();
    data = &D_801A1B7C;
    D_801B4FA8[0] = data;
    data = &D_801B6480;
    D_801B4FA8[1] = data;
    func_8019008C(arg0);
    func_801A1000();
    func_801A051C();
    func_800B2A00(&D_801B4F98, &D_801B4F88, sizeof(D_801B4F88), 1);
    func_800B2A84(&D_801B4F98, func_80190BAC);
    return &D_801B4F98;
}

static void func_8019008C(EffectAnimSet *arg0) {
    func_80190184();
    D_801B5514->unkC0 = arg0;
    D_801B5514->unkBC = 0;
    func_801900DC();
    func_80190234();
    func_80190214();
}

static void func_801900DC(void) {
    D_801B5514->unk0 = 0x5C00;
}

static void func_801900F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

static void func_80190120(void) {
    if (D_801B5514->unk0 & D_801B5514_STRUCT_UNK0_FLAG_8000) {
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
    D_801B5510_Struct *entry;

    D_801B550C = scratch->unk100.unk0.unk0 = &scratch->unk0;
    entry = &scratch->unk100;
    D_801B5510 = entry->unk0.unk4 = entry;
    D_801B5514 = entry->unk0.unk8 = D_801A1294.unk8;
    D_801B5518 = entry->unk0.unkC = D_801A1294.unkC;
    D_801B551C = entry->unk0.unk10 = D_801A1294.unk10;
    D_801B5520 = entry->unk0.unk14 = D_801A1294.unk14;
    D_801B5524 = entry->unk0.unk18 = D_801A1294.unk18;
}

static void func_80190214(void) {
    func_800B36B8(0x180);
}

static void func_80190234(void) {
    func_80190234_word word;
    func_80190234_data data;
    D_801B6078_Struct *matrix;
    EffectAnim *anim;
    s16 *half;
    s32 i;

    func_80190F3C();
    word.words = D_801B5638.words;
    for (i = 0; i < D_801B5638_WORDS_COUNT; i++) {
        *word.words++ = 0;
    }
    // The match needs unk30 cleared through locals; direct stores don't match.
    word.words = D_801B5514->unk30.words;
    *word.words = 0;
    half = &D_801B5514->unk30.sv.vz;
    *half = 0;
    D_801B5514->unk2 = 512;
    D_801B5514->unk84 = PSX_RAM(u8, 0x803F4000);
    D_801B5514->unk8C = 0x4000;
    D_801B5510->unk40.half = 0;
    D_801B551C->unk1C = 0x3814;
    data.file = D_801B4FA8[0];
    // The match needs the pointer added first in these three; GET_OFFSET swaps the operands.
    D_801B5514->unk94 = (s16 *)((u8 *)data.file + data.file->unk4);
    D_801B5514->unkC4 = (s32 *)((u8 *)data.file + data.file->unk10);
    D_801B5514->unkC8 = (s32 *)((u8 *)data.file + data.file->unk18);
    word.file = &D_801A1060;
    // The match needs the first offset read through words; as unk0 the registers change.
    D_801B5514->unk98 = GET_OFFSET(D_801B5514_Struct_Unk9C, word.file, word.words[0]);
    D_801B5514->unk9C = GET_OFFSET(D_801B5514_Struct_Unk9C, word.file, word.file->unk4);
    D_801B5514->unkA4 = GET_OFFSET(s8, word.file, word.file->unk8);
    D_801B5514->unkA8 = GET_OFFSET(u8, word.file, word.file->unkC);
    D_801B5514->unkAC = GET_OFFSET(u8, word.file, word.file->unk10);
    D_801B5514->unkB0 = GET_OFFSET(u8, word.file, word.file->unk18);
    D_801B5668.vx = 256;
    D_801B5668.vy = 768;
    D_801B5668.vz = 0;
    D_801B5658.vy = 512;
    D_801B5658.vz = 0x4000;
    matrix = D_801B6078;
    D_801B550C->unkF0.fields.unk0.word = 0;
    D_801B550C->unkF0.fields.unk4 = 0;
    RotMatrix(&D_801B550C->unkF0.sv, &matrix->mtx);
    data.matrix = matrix + 1;
    matrix->mtx.t[0] = matrix->mtx.t[1] = matrix->mtx.t[2] = 0;
    for (i = 0; i < D_801B6078_COUNT - 1; i++) {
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
    D_801B5514->unk74.ptr = D_801B5514->unk70 = PSX_RAM(u8, 0x80400000);
    if (D_801B5514->unk0 & D_801B5514_STRUCT_UNK0_FLAG_400) {
        D_801B5520->unk10 = PSX_RAM(u8, 0x80300000);
        D_801B5520->unk14 = 0x4000;
        D_801B5514->unk78 = PSX_RAM(u8, 0x80380000);
        D_801B5514->unk80 = 0x20000;
        D_801B5514->unk84 = PSX_RAM(u8, 0x80310000);
        D_801B5514->unk8C = 0x4000;
    }
    D_801B5524->unk0 = D_801B5524->unk6 = 0;
    D_801B5524->unk8.half[0] = 0;
    // The first four bytes of each list are filled as one word.
    *(s32 *)D_801B55B8 = -1;
    *(s32 *)D_801B5538 = -1;
    anim = D_801B5514->unkC0->anims;
    D_801B5514->unkD0 = 0;
    D_801B5514->unkD1 = anim->unk011;
    D_801B63F4 = 0;
    D_801B63F5 = 0xFF;
}

static void func_80190500(void) {
    if (D_801B5514->unk0 & D_801B5514_STRUCT_UNK0_FLAG_8000) {
        SetGeomOffset(160, 112);
        SetGeomScreen(D_801B5514->unk2);
        SetGraphDebug(0);
        SetDefDrawEnv(&D_801B61F8[0], 0, 0, 320, 224);
        SetDefDrawEnv(&D_801B61F8[1], 320, 0, 320, 224);
        SetDefDispEnv(&D_801B62B8[0], 320, 0, 320, 224);
        SetDefDispEnv(&D_801B62B8[1], 0, 0, 320, 224);
        D_801B61F8[0].isbg = D_801B61F8[1].isbg = 1;
        D_801B62B8[0].screen.y = D_801B62B8[1].screen.y = 8;
        D_801B62B8[0].screen.h = D_801B62B8[1].screen.h = 224;
    }
}

s32 func_80190600(void) {
    return 0;
}

static void func_80190608(void) {
    s32 flags; // the match needs one local for both the tested bit and the word read after it

    flags = D_801B5514->unk4C & D_801B5514_STRUCT_UNK4C_FLAG_10;
    if (flags) {
        flags = D_801B5514->unk40;
        if (flags & D_801B5514_STRUCT_UNK40_FLAG_8000) {
            D_801B5668.vy += 32;
        }
        if (flags & D_801B5514_STRUCT_UNK40_FLAG_2000) {
            D_801B5668.vy -= 32;
        }
        if (flags & D_801B5514_STRUCT_UNK40_FLAG_1000) {
            D_801B5668.vx -= 32;
        }
        if (flags & D_801B5514_STRUCT_UNK40_FLAG_4000) {
            D_801B5668.vx += 32;
        }
        if (flags & D_801B5514_STRUCT_UNK40_FLAG_4) {
            D_801B5668.vz -= 32;
        }
        if (flags & D_801B5514_STRUCT_UNK40_FLAG_8) {
            D_801B5668.vz += 32;
        }
        if (flags & D_801B5514_STRUCT_UNK40_FLAG_1) {
            D_801B5658.vz -= 32;
        }
        if (flags & D_801B5514_STRUCT_UNK40_FLAG_2) {
            D_801B5658.vz += 32;
        }
    }
    flags = D_801B5514->unk4C & D_801B5514_STRUCT_UNK4C_FLAG_40;
    if (flags) {
        flags = D_801B5514->unk40;
        if (flags & D_801B5514_STRUCT_UNK40_FLAG_8000) {
            D_801B5658.vx -= 256;
        }
        if (flags & D_801B5514_STRUCT_UNK40_FLAG_2000) {
            D_801B5658.vx += 256;
        }
        if (flags & D_801B5514_STRUCT_UNK40_FLAG_1000) {
            D_801B5658.vy -= 256;
        }
        if (flags & D_801B5514_STRUCT_UNK40_FLAG_4000) {
            D_801B5658.vy += 256;
        }
        if (flags & D_801B5514_STRUCT_UNK40_FLAG_1) {
            D_801B5658.vz -= 256;
        }
        if (flags & D_801B5514_STRUCT_UNK40_FLAG_2) {
            D_801B5658.vz += 256;
        }
        if (flags & D_801B5514_STRUCT_UNK40_FLAG_4) {
            D_801B5658.vz -= 16;
        }
        if (flags & D_801B5514_STRUCT_UNK40_FLAG_8) {
            D_801B5658.vz += 16;
        }
    }
}

s32 func_80190850(void) {
    return D_801B5514->unk61 & D_801B5514_STRUCT_UNK61_FLAG_1;
}

void func_80190868(void) {
    // unkC4 starts with a table of byte offsets from its own start, so it is read as both types.
    u8 *sequence = (u8 *)D_801B5514->unkC4;
    s32 *entry = &D_801B5514->unkC4[D_801B5510->unk4A >> 9];

    // The match needs the offset added in its own statement, not inside the call.
    sequence += *entry;
    func_800C4764(sequence, D_801B552C[1], 0x80);
    D_801B552C += 2;
}

void func_801908D8(void) {
    if (D_801B63F4 == 0) {
        u8 *bank = func_80190B44((D_801B5510->unk4A >> 9) & 0xF);
        u8 *done = &D_801B5514->unkA3;

        if (D_801B5510->unk4A & D_801B5510_STRUCT_UNK4A_FLAG_8000) {
            D_800F1B7C = 0;
        }
        func_800C49A8(bank, done);
        D_801B552C++;
    } else {
        D_801B5510->unk3E = D_801B5528->unkC8;
    }
}

void func_8019098C(void) {
    if (D_801B5514->unkA3 == 0) {
        D_801B5510->unk3E = D_801B5528->unkC8;
    } else {
        D_801B552C++;
    }
}

void func_801909DC(void) {
    func_800C4A00(0x80, 1, D_801B5510->unk4A >> 9);
    D_801B552C++;
}

void func_80190A20(void) {
    s32 value = D_801B5510->unk4A;

    // The match needs the local assigned twice; otherwise gcc makes the shift unsigned.
    value >>= 9;
    sndCmd21(0, value & 0xF);
    D_801B552C++;
}

void func_80190A64(void) {
}

void func_80190A6C(void) {
}

void func_80190A74(void) {
    s32 value = D_801B552C[1];

    if (D_801B5510->unk4A & D_801B5510_STRUCT_UNK4A_FLAG_8000) {
        sndCmdC1(0, value, 0);
    } else {
        func_8009B0F8(value);
    }
    D_801B552C += 2;
}

void func_80190AD8(void) {
    if (D_801B5510->unk4A & D_801B5510_STRUCT_UNK4A_FLAG_8000) {
        sndDisableReverb(2);
        sndDisableReverb(3);
    } else {
        sndEnableReverb(2);
        sndEnableReverb(3);
    }
    D_801B552C++;
}

static u8 *func_80190B44(s32 arg0) {
    func_80190B44_result result;
    u8 *ptr; // The match needs one pointer for all three steps, which is why it is cast.
    s32 *table;
    s32 value; // The match needs this reused for the index and the table entry.

    result.word = arg0;
    ptr = &D_801B5514->unkB0[result.word];
    value = *ptr;
    if (value != D_801B5514_STRUCT_UNKB0_VALUE_FF) {
        ptr = (u8 *)D_801B4FA8[value];
        table = (s32 *)(ptr + ((D_801B4FA8_Struct *)ptr)->unk18);
        ptr = (u8 *)&table[result.word];
        value = *(s32 *)ptr;
        result.ptr = GET_OFFSET(u8, table, value);
    } else {
        result.ptr = D_801B5514->unkB8;
    }
    return result.ptr;
}

s32 func_80190BAC(func_800B2A84_Node *arg0) {
    D_801B5510_Struct *entry;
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
    D_801B5510->unk40.bytes[1] = ++D_801B5514->unk30.sv.vy & 1;
    rand();
    if (D_801B5514->unk0 & D_801B5514_STRUCT_UNK0_FLAG_400) {
        src.gfx = D_800FA5E8;
        D_801B5520->unk2C = &src.gfx->unk0000[3];
        D_801B5520->unk24 = 0;
    }
    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        D_801B5514->unk30.bytes[5] = -1;
    } else {
        D_801B5514->unk30.bytes[5] = 0;
    }
    D_801B5510->unk40.bytes[0] = D_801B5510->unk40.bytes[1];
    entry = D_801B5510;
    src.gfx = D_800FA5E8;
    entry->unk38 = src.gfx->ot;
    src.matrix = &D_800F02C8;
    dst = &D_801B56B8[0].mtx;
    /**
     * The matrix is copied a word at a time, which its fields don't allow. The match also needs t written through
     * a cast; storing to it directly lets gcc load D_801B5514 before the last stores.
     */
    *(u32 *)&dst->m[0][0] = word0 = *(u32 *)&src.matrix->m[0][0];
    *(u32 *)&dst->m[0][2] = word1 = *(u32 *)&src.matrix->m[0][2];
    *(u32 *)&dst->m[1][1] = word2 = *(u32 *)&src.matrix->m[1][1];
    *(u32 *)&dst->m[2][0] = word3 = *(u32 *)&src.matrix->m[2][0];
    // The match needs the cast for an unsigned load; it clears unk12 of D_801B56B8_Struct.
    *(u32 *)&dst->m[2][2] = word4 = (u16)src.matrix->m[2][2];
    *(u32 *)&dst->t[0] = word5 = src.matrix->t[0];
    *(u32 *)&dst->t[1] = word6 = src.matrix->t[1];
    *(u32 *)&dst->t[2] = word7 = src.matrix->t[2];
    dst = &D_801B5678.mtx;
    *(u32 *)&dst->m[0][0] = word0;
    *(u32 *)&dst->m[0][2] = word1;
    *(u32 *)&dst->m[1][1] = word2;
    *(u32 *)&dst->m[2][0] = word3;
    *(u32 *)&dst->m[2][2] = word4;
    *(u32 *)&dst->t[0] = word5;
    *(u32 *)&dst->t[1] = word6;
    *(u32 *)&dst->t[2] = word7;
    D_801B5514->unk7C = D_800FA5F0;
    D_801B5514->unkD8.ptr = D_801B5514->unkD4 + entry->unk40.bytes[1] * D_801B5514->unkDC;
    D_801B5514->unk88 = D_801B5514->unk84 + entry->unk40.bytes[0] * D_801B5514->unk8C;
    if (D_801B5514->unk0 & D_801B5514_STRUCT_UNK0_FLAG_8000) {
        ClearOTagR(entry->unk38, 4096);
        if (D_801B5514->unk0 & D_801B5514_STRUCT_UNK0_FLAG_8000) {
            func_80190608();
        }
    }
    D_801B5514->unkD2 = 0;
    if (D_801B5514->unk30.bytes[5] == 0) {
        func_801A085C();
        func_80193B90();
        func_801A0E10();
    }
    D_801B5510->unk46 = D_801B5520->unk4 = 0;
    func_80198FE4();
    SetGeomScreen(D_800FA500);
    D_800FA5F0 = D_801B5514->unk7C | D_800FA5F0_FLAG_80000000;
    func_80190214();
    return !(D_801B5524->unk8.half[1] & D_801B5524_STRUCT_UNKA_FLAG_8000) * 2;
}

static void func_80190E50(void) {
    func_80190214();
}

static void func_80190E70(void) {
    s32 *ptr = D_801A1268;
    s32 i;

    // The match needs the pointer walks; indexing the array makes gcc load D_801B550C before the second loop.
    for (i = 0; i < D_801A1268_COUNT; i++, ptr++) {
        if (*ptr == D_801B550C->unkF0.fields.unk0.word) {
            return;
        }
    }
    ptr = D_801A1268;
    for (i = 0; i < D_801A1268_COUNT; i++, ptr++) {
        if (*ptr == 0) {
            *ptr = D_801B550C->unkF0.fields.unk0.word;
            return;
        }
    }
}

void func_80190EF4(void) {
    s32 *ptr = D_801A1268;
    s32 i;

    // The match needs the pointer walk; indexing the array makes gcc load D_801B550C only once.
    for (i = 0; i < D_801A1268_COUNT; i++, ptr++) {
        if (*ptr == D_801B550C->unkF0.fields.unk0.word) {
            *ptr = 0;
            break;
        }
    }
}

static void func_80190F3C(void) {
    s32 *ptr = D_801A1268;
    s32 i;

    for (i = 0; i < D_801A1268_COUNT; i++) {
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
        D_801B550C->unk10++;
    }
}

void func_80190FB4(s32 arg0) {
    D_801B5528_Struct *entry;
    s32 *word;
    s32 i;

    // The match needs the byte offset added first; indexing unk90 swaps the operands.
    entry = GET_OFFSET(D_801B5528_Struct, D_801B5514->unk90, arg0 * sizeof(D_801B5528_Struct));
    word = &entry->unk0[1];
    // The match needs the signed limit and the pointer walk; indexing word makes gcc clear it backwards.
    for (i = 0; i < (s32)(sizeof(D_801B5528_Struct) / sizeof(s32)) - 1; i++) {
        *word++ = 0;
    }
    entry->unk18.word = 0x03000000;
    entry->unkCC = 0x808080;
    entry->unk8C.pad |= D_801B5528_STRUCT_UNK92_FLAG_20;
    entry->unkC8 = D_801B5524->unkC.half[0];
    entry->unkCA = D_801B5524->unkC.half[1];
    entry->unk94.pad = D_801B551C->unk1C;
}

static void func_80191030(s32 arg0) {
    s32 i;
    s32 j;
    s32 value; // The match needs this reused for the D_801B5EB8 entry; with a separate local, the registers differ.
    s32 current; // The match needs this reused for unk12; with a separate local, the registers differ.
    u8 next;
    u8 *list;
    s16 *entry;

    i = 0;
    value = arg0 & 0x7F;
    list = D_801B5538;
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
    if (next != D_801B5538_VALUE_FF) {
        list[i] = next;
        i = j;
        goto shift;
    }
    list[i] = D_801B5538_VALUE_FF;
    /**
     * The match needs i to count bytes; with an element index, gcc walks a pointer or shifts the index on each pass.
     * A separate local for the byte count changes the registers.
     * It also needs goto; in a for loop, gcc moves the code that clears the entry in front of the loop.
     */
    list = (u8 *)D_801B5EB8;
    i = 0;
    current = D_801B5514->unk90[arg0 & 0x7F].unk12;
find:
    entry = (s16 *)&list[i];
    value = *entry;
    if (current == value) {
        *entry = 0;
        return;
    }
    i += sizeof(D_801B5EB8[0]);
    if (i < (s32)sizeof(D_801B5EB8)) {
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
    list = D_801B55B8;

search:
    val = list[i];
    if (val == D_801B55B8_VALUE_FF) {
        return;
    }
    if ((val & ~D_801B55B8_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801B55B8_VALUE_FF) {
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
    list = D_801B55B8;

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

    D_801B5528->unk1C = arg0;
    newVal = D_801B5510->unk42;
    i = 0;
    list = D_801B55B8;
    // A while (1) loop lets gcc load 0xFF once before the loop, which the original doesn't do.
loop:
    val = list[i];
    if (val == D_801B55B8_VALUE_FF) {
        list[i] = newVal;
        return;
    }
    if ((val & ~D_801B55B8_FLAG_80) == newVal) {
        return;
    }
    i++;
    goto loop;
}

D_801B5528_Struct *func_801911DC(s32 arg0) {
    D_801B5528_Struct *entry;
    s8 *list;
    s32 i;
    s32 value;
    s32 index;
    s32 parent;

    value = arg0 & 0xFFFF;
    if (value >= FUNC_801911DC_VALUE_FFF0) {
        value = ~value & FUNC_801911DC_MASK_3;
        if (value == 0) {
            value = D_801B5528->unk14;
        } else if (value == 1) {
            value = D_801B5528->unk16;
        } else {
            // The match needs the list read as signed bytes, here and below.
            list = (s8 *)D_801B5538;
            i = 0;
            parent = D_801B5528->unk16;
            // Both loops use goto because gcc loads -1 only once, before the loop, in a while (1) loop.
        search:
            index = list[i];
            if (index == -1) {
                goto missing;
            }
            // The match needs the byte offset added first; indexing unk90 swaps the operands.
            entry = GET_OFFSET(D_801B5528_Struct, D_801B5514->unk90, (index & 0x7F) * sizeof(D_801B5528_Struct));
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
        value += D_801B5528->unk18.bytes[3];
    }
    list = (s8 *)D_801B5538;
    i = 0;
find:
    index = list[i];
    if (index == -1) {
        goto missing;
    }
    entry = GET_OFFSET(D_801B5528_Struct, D_801B5514->unk90, (index & 0x7F) * sizeof(D_801B5528_Struct));
    i++;
    if (entry->unk12 == value) {
        goto done;
    }
    goto find;
missing:
    entry = D_801B5514->unk90;
done:
    return entry;
}

static D_801B56B8_Struct *func_80191324(void) {
    s32 offset;
    func_80191324_value value;
    u8 *list;

    /**
     * The match needs offset to count bytes, set before the other two locals; with an index, the code differs.
     * It also needs the pointer added first; GET_OFFSET swaps the operands.
     */
    offset = sizeof(D_801B5EB8[0]);
    value.word = D_801B5528->unk12;
    list = (u8 *)D_801B5EB8;
    for (; offset < (s32)sizeof(D_801B5EB8); offset += sizeof(D_801B5EB8[0])) {
        if (*(u16 *)&list[offset] == value.word) {
            goto found;
        }
    }
    offset = sizeof(D_801B5EB8[0]);
    while (1) {
        if (*(u16 *)&list[offset] == 0) {
            break;
        }
        offset += sizeof(D_801B5EB8[0]);
        if (offset >= (s32)sizeof(D_801B5EB8)) {
            offset = sizeof(D_801B5EB8) - sizeof(D_801B5EB8[0]);
            break;
        }
    }
    *(u16 *)&list[offset] = D_801B5528->unk12;
found:
    offset *= sizeof(D_801B56B8_Struct) / sizeof(D_801B5EB8[0]);
    value.matrix = D_801B56B8;
    return GET_OFFSET(D_801B56B8_Struct, value.matrix, offset);
}

static D_801B56B8_Struct *func_801913B4(s32 arg0) {
    func_801913B4_value value;
    s32 offset;
    s32 unk12;

    unk12 = func_801911DC(arg0)->unk12;
    /**
     * The match needs offset to count bytes and to be set before the list; with an index, the code differs.
     * It also needs the pointer added first; GET_OFFSET swaps the operands.
     */
    for (offset = 0, value.list = (u8 *)D_801B5EB8; offset < (s32)sizeof(D_801B5EB8);
         offset += sizeof(D_801B5EB8[0])) {
        if (*(u16 *)&value.list[offset] == unk12) {
            goto found;
        }
    }
    offset = 0;
found:
    offset *= sizeof(D_801B56B8_Struct) / sizeof(D_801B5EB8[0]);
    // The match needs the address in value first; passing D_801B56B8 to GET_OFFSET changes the registers.
    value.matrix = D_801B56B8;
    value.matrix = GET_OFFSET(D_801B56B8_Struct, value.matrix, offset);
    if (value.matrix->parts.unk12 != 0) {
        SetGeomScreen(value.matrix->parts.unk12);
    } else {
        SetGeomScreen(D_800FA500);
    }
    return value.matrix;
}

MATRIX *func_80191440(SVECTOR *arg0, s32 arg1) {
    func_80197610_view *view;
    func_80191440_matrix x;
    MATRIX *y;
    MATRIX *z;
    D_801B550C_Struct_Unk20 *last;
    s32 *src;
    s32 i;

    if (arg1 != 0) {
        src = D_801B6078[0].words;
        x.words = D_801B550C->unkA0.words;
        last = &((func_80197610_view *)D_801B550C)->unkC0[1];
        // The match needs src and x walked, and both matrices of unkC0 reached from the second one.
        for (i = 0; i < FUNC_80191440_COUNT; i++, x.words++) {
            last[0].wordArray[i] = last[-1].wordArray[i] = *x.words = *src++;
        }
        view = (func_80197610_view *)D_801B550C;
        x.mtx = &D_801B550C->unkA0.mtx;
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
            RotMatrixYXZ(arg0, &((func_80197610_view *)D_801B550C)->unkC0[1].mtx);
            break;
        default:
            // The callers pass 0, 1, the top four bits of D_801B5510->unk4A (0 to 15) or a halfword from the
            // script at D_801B552C, so nothing in the code rules this path out.
            return; // the match needs the bare return: the original sets no return value here
        }
    } else {
        RotMatrix(arg0, &((func_80197610_view *)D_801B550C)->unkC0[1].mtx);
    }
    return &((func_80197610_view *)D_801B550C)->unkC0[1].mtx;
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

    ret = D_801B5514->unk74.ptr;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801B5514->unk74.ptr = ret + arg0;
    return ret;
}

static void func_80191638(void) {
    s32 value;

    value = D_801B5514->unk74.word - D_801B550C->unkF0.fields.unk0.word;
    if (value & 3) {
        value += 4;
        value &= ~3;
    }
    D_801B5514->unk74.word = value;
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
INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80191674);
#endif

#ifdef NON_MATCHING
s32 func_801916CC(s32 arg0) {
    return (u32)(rand() * arg0) >> 15;
}
#else
INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801916CC);
#endif

static s32 *func_801916FC(s32 arg0) {
    u8 *ptr; // The match needs one pointer for all three steps, which is why it is cast.
    s32 *table;

    ptr = &D_801B5514->unkAC[arg0];
    ptr = (u8 *)D_801B4FA8[*ptr];
    table = (s32 *)(ptr + ((D_801B4FA8_Struct *)ptr)->unkC);
    ptr = (u8 *)&table[arg0 + 1];
    return GET_OFFSET(s32, table, *(s32 *)ptr);
}

void func_80191748(void) {
}

void func_80191750(void) {
}

void func_80191758(func_801919C4_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2) {
    func_800BB1B4_arg1 *mesh;
    func_80191758_tint *tint;
    EffectMesh *tintMesh;
    u32 *ot;
    DRAWENV *source;
    DR_ENV *prim;
    DR_ENV *prim2;
    func_801919C4_arg0_Unk50 *env;
    struct EffectAttachment *attach;

    SetGeomScreen(256);
    RotMatrix(arg2, (MATRIX *)&D_801B550C->unkA0.words[4]);
    ((MATRIX *)&D_801B550C->unkA0.words[4])->t[0] = ~arg1->vx + 1;
    ((MATRIX *)&D_801B550C->unkA0.words[4])->t[1] = ~arg1->vz + 1;
    ((MATRIX *)&D_801B550C->unkA0.words[4])->t[2] = arg1->vy;
    D_801B550C->unkD0.words[5] = (s32)arg0->unk8;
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
    env->words[0] = D_801B550C->unkD0.words[0];
    env->words[1] = D_801B550C->unkD0.words[1];
    arg0->unk50.env.ofs[0] = D_801B550C->unkD0.sv.vx - 32;
    arg0->unk50.env.ofs[1] = D_801B550C->unkD0.sv.vy;
    env->env.isbg = 1;
    env->env.b0 = 8;
    prim = &arg0->unk50.env.dr_env;
    SetDrawEnv(prim, &env->env);
    prim2 = &arg0->unkAC;
    SetDrawEnv(prim2, source);
    ot = arg0->unk0;
    D_801B550C->unkD0.words[4] = (s32)ot;
    ClearOTagR(ot, 1024);
    AddPrim((u32 *)D_801B550C->unkD0.words[4] + 16, prim2);
    tint = (func_80191758_tint *)&D_800EF738[1];
    attach = &tint->unk14;
    tintMesh = &tint->unk4;
    func_800BC420(attach);
    func_800BD1B4(attach, (MATRIX *)&D_801B550C->unkA0.words[4]);
    D_801B550C->unkD0.words[5] =
        func_800BB1B4(tintMesh, mesh, (u32 *)D_801B550C->unkD0.words[4], 6, D_801B550C->unkD0.words[5]);
    AddPrim((u32 *)D_801B550C->unkD0.words[4] + 1008, prim);
    AddPrims(D_801B5510->unk38 + 960, prim, prim2);
}

#ifdef NON_MATCHING
void func_801919C4(func_801919C4_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2) {
    func_800BB1B4_arg1 *mesh;
    func_80191758_tint *tint;
    EffectMesh *tintMesh;
    u32 *ot;
    DRAWENV *source;
    DR_ENV *prim;
    DR_ENV *prim2;
    func_801919C4_arg0_Unk50 *env;
    struct EffectAttachment *attach;
    DR_AREA *area;
    DR_OFFSET *offset;
    POLY_F4 *poly;
    s32 red;

    SetGeomScreen(256);
    RotMatrix(arg2, (MATRIX *)&D_801B550C->unkA0.words[4]);
    ((MATRIX *)&D_801B550C->unkA0.words[4])->t[0] = ~arg1->vx + 1;
    ((MATRIX *)&D_801B550C->unkA0.words[4])->t[1] = ~arg1->vz + 1;
    ((MATRIX *)&D_801B550C->unkA0.words[4])->t[2] = arg1->vy;
    D_801B550C->unkD0.words[5] = (s32)arg0->unk8;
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
    env->words[0] = D_801B550C->unkD0.words[0];
    env->words[1] = D_801B550C->unkD0.words[1];
    arg0->unk50.env.ofs[0] = D_801B550C->unkD0.sv.vx - 32;
    arg0->unk50.env.ofs[1] = D_801B550C->unkD0.sv.vy;
    env->env.isbg = 1;
    prim = &arg0->unk50.env.dr_env;
    SetDrawEnv(prim, &env->env);
    prim2 = &arg0->unkAC;
    SetDrawEnv(prim2, source);
    ot = arg0->unk0;
    D_801B550C->unkD0.words[4] = (s32)ot;
    ClearOTagR(ot, 1024);
    AddPrim((u32 *)D_801B550C->unkD0.words[4] + 4, prim2);
    tint = (func_80191758_tint *)&D_800EF738[1];
    attach = &tint->unk14;
    tintMesh = &tint->unk4;
    func_800BC420(attach);
    func_800BD1B4(attach, (MATRIX *)&D_801B550C->unkA0.words[4]);
    D_801B550C->unkD0.words[5] =
        func_800BB1B4(tintMesh, mesh, (u32 *)D_801B550C->unkD0.words[4], 6, D_801B550C->unkD0.words[5]);
    AddPrim((u32 *)D_801B550C->unkD0.words[4] + 1008, prim);
    D_801B550C->unkA0.words[0] = 240 << 16;
    D_801B550C->unkA0.words[1] = (16 << 16) | 256;
    area = (DR_AREA *)D_801B5514->unk7C;
    SetDrawArea(area, (RECT *)&D_801B550C->unkA0);
    AddPrim((u32 *)D_801B550C->unkD0.words[4] + 1019, area);
    offset = (DR_OFFSET *)(area + 1);
    SetDrawOffset(offset, (u16 *)&D_801B550C->unkA0);
    AddPrim((u32 *)D_801B550C->unkD0.words[4] + 1018, offset);
    red = 80 - ((CVECTOR *)&D_800EF7E8)->r;
    if (red < 0) {
        red = 0;
    }
    poly = (POLY_F4 *)(offset + 1);
    setlen(poly, 5);
    *(s32 *)&poly->r0 = red | FUNC_801919C4_CODE_F4;
    setXYWH(poly, 1, 0, 255, 16);
    AddPrim((u32 *)D_801B550C->unkD0.words[4] + 1017, poly);
    D_801B5514->unk7C = (s32)(poly + 1);
    AddPrims(D_801B5510->unk38 + 4, area, prim2);
}
#else
INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801919C4);
#endif

D_801B5528_Struct_UnkD0 *func_80191D04(s32 arg0) {
    u8 *ptr; // The match needs one pointer for all three steps, which is why it is cast.
    s32 *table;

    ptr = &D_801B5514->unkAC[arg0];
    ptr = (u8 *)D_801B4FA8[*ptr];
    table = (s32 *)(ptr + ((D_801B4FA8_Struct *)ptr)->unkC);
    D_801B550C->unkF0.fields.unkC.wordPtr = table;
    ptr = (u8 *)&table[arg0 + 1];
    return GET_OFFSET(D_801B5528_Struct_UnkD0, table, *(s32 *)ptr);
}

#ifdef NON_MATCHING
void func_80191D54(s32 arg0) {
    D_801B5528_Struct_UnkD0 *records;
    s32 *table;
    s32 offset;

    D_801B5528->unkCC = (D_801B5528->unkCC & FUNC_80191D54_MASK_2FFFFFF) | FUNC_80191D54_VALUE_2C000000;
    if (!(arg0 & FUNC_80191D54_FLAG_8000)) {
        records = func_80191D04(arg0);
        offset = records->unk0;
        D_801B5528->unkCA &= ~D_801B5528_STRUCT_UNKCA_FLAG_8000;
    } else {
        records = func_80191D04((arg0 & FUNC_80191D54_MASK_7F00) >> 8);
        offset = records[arg0 & FUNC_80191D54_MASK_FF].unk0;
        D_801B5528->unkCA |= D_801B5528_STRUCT_UNKCA_FLAG_8000;
    }
    table = D_801B550C->unkF0.fields.unkC.wordPtr;
    D_801B5528->unkD0 = records;
    D_801B5528->unkD4 = records;
    D_801B5528->unkE4 = table;
    D_801B5528->unkDC = D_801B5528->unkCA;
    D_801B5528->unkD8 = GET_OFFSET(s32, table, offset);
    func_80191188(5);
}
#else
INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80191D54);
#endif

RECT *func_80191E60(void) {
    D_801B551C_Struct *p = D_801B551C;
    RECT *rect = D_801B6178;

    rect += p->unk40.parts.unk3++ & 0xF;
    return rect;
}

static s32 func_80191E8C(RECT *arg0, u16 *arg1) {
    if (D_801B5514->unkD2 < FUNC_80191E8C_COUNT) {
        D_801B5514->unkD2++;
        func_800BB024(arg0, arg1);
        return 0;
    }
    return 1;
}

static void func_80191ED4(u16 *arg0, s32 arg1, s32 arg2) {
    D_801B551C_Struct *p = D_801B551C;
    RECT *rect = D_801B6178;
    s32 value;
    s32 x;
    s32 y;
    s32 part; // The match needs one variable for both parts of arg1.

    rect += p->unk40.parts.unk3++ & 0xF;
    value = D_801B551C->unk1C; // The match needs D_801B551C loaded again here instead of using p.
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

static void func_80191F60(u16 *arg0, s32 arg1) {
    func_80191ED4(arg0, arg1, 0x100);
}

static void func_80191F80(s32 arg0) {
    D_801B5514_Struct_Unk9C *entry;
    s32 *ptr; // The match needs the same variable for the D_801B4FA8 entry and the table entry.
    s32 *table;
    s32 value; // The match needs this reused for the table entry and the first part of unk4.
    s32 part; // The match needs this reused for the index and the second part of unk4.
    s16 y;

    part = D_801B5514->unkA4[arg0] & 0x7F;
    D_801B550C->unkF0.fields.unk8 = D_801B5514->unkA4[arg0] & D_801B5514_STRUCT_UNKA4_FLAG_80;
    ptr = (s32 *)D_801B4FA8[part];
    // The match needs the pointer added first; GET_OFFSET swaps the operands.
    table = (s32 *)((u8 *)ptr + ((D_801B4FA8_Struct *)ptr)->unk14);
    ptr = &table[arg0];
    value = *ptr;
    D_801B550C->unkF0.fields.unkC.halfPtr = GET_OFFSET(u16, table, (value & 0xFFFFFF));
    // The match needs the byte offset added first; indexing unk98 swaps the operands.
    entry = GET_OFFSET(D_801B5514_Struct_Unk9C, D_801B5514->unk98, arg0 * sizeof(D_801B5514_Struct_Unk9C));
    D_801B550C->unkF0.fields.unk0.structPtr = entry;
    value = (entry->unk0 & 0xFC0) >> 6;
    y = entry->unk2 & D_801B5514_STRUCT_UNK9C_UNK2_FLAG_100;
    y >>= 4;
    part = y;
    D_801B550C->unkF0.fields.unk4 =
        (D_801B5528->unk8C.pad & 0x60) | value | part | D_801B550C->unkF0.fields.unk8;
}

static void func_80192044(s32 arg0) {
    s32 *ptr; // The match needs the same variable for the D_801B4FA8 entry and the table entry.
    s32 *table;
    s32 value;

    value = D_801B5514->unkA8[arg0];
    ptr = (s32 *)D_801B4FA8[value];
    // The match needs the pointer added first; GET_OFFSET swaps the operands.
    table = (s32 *)((u8 *)ptr + ((D_801B4FA8_Struct *)ptr)->unk8);
    ptr = &table[arg0];
    value = *ptr;
    D_801B550C->unkF0.fields.unkC.halfPtr = GET_OFFSET(u16, table, value);
    // The match needs the byte offset added first; indexing unk9C swaps the operands.
    D_801B550C->unkF0.fields.unk0.structPtr =
        GET_OFFSET(D_801B5514_Struct_Unk9C, D_801B5514->unk9C, arg0 * sizeof(D_801B5514_Struct_Unk9C));
}

static void func_801920B0(s32 arg0) {
    D_801B5514_Struct_Unk9C *entry;
    s32 flag;
    s32 x;
    s16 y;

    flag = D_801B5514->unkA4[arg0] & D_801B5514_STRUCT_UNKA4_FLAG_80;
    // The match needs the byte offset added first; indexing unk98 swaps the operands.
    entry = GET_OFFSET(D_801B5514_Struct_Unk9C, D_801B5514->unk98, arg0 * sizeof(D_801B5514_Struct_Unk9C));
    x = (entry->unk0 & 0xFC0) >> 6;
    y = entry->unk2 & D_801B5514_STRUCT_UNK9C_UNK2_FLAG_100;
    y >>= 4;
    D_801B550C->unkF0.fields.unkC.word = (D_801B5528->unk8C.pad & 0x60) | flag | x | y;
    D_801B550C->unkF0.fields.unk8 = 0;
}

static s32 func_80192128(s32 arg0) {
    return ((D_801B5514->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801B5514->unk9C[arg0].unk2 & 0x1FF) << 6);
}

void func_80192160(s32 arg0) {
    D_801B5514_Struct_Unk9C *entry;
    s32 window;
    s32 value; // The match needs this reused for each part instead of one expression.

    func_80191F80(arg0);
    entry = D_801B550C->unkF0.fields.unk0.structPtr;
    window = entry->unk0 & 0x38;
    window <<= 7;
    value = entry->unk2 & 0xF8;
    value <<= 12;
    window |= value;
    value = entry->unk4;
    if (D_801B550C->unkF0.fields.unk8 & D_801B550C_STRUCT_UNKF8_FLAG_80) {
        value *= 2;
    }
    value = ((~value + 1) & 0xF8) >> 3;
    window |= value;
    value = ((~entry->unk6 + 1) & 0xF8) << 2;
    window |= value;
    D_801B550C->unkF0.fields.unk8 = window | 0xE2000000; // GP0(E2h), the GPU's texture window command
}

static void func_80192200(s32 arg0, s32 arg1, s32 arg2) {
    s32 count;
    s16 *src;
    u16 *dst;
    s32 color;
    s32 red;
    s32 green;
    s32 blue;

    // The match needs both pointers loaded in each branch; loading them once after it drops the test.
    if (D_801B550C->unkF0.pointers.unk4 == 256) {
        count = 256;
        src = D_801B550C->unkF0.pointers.unk0;
        dst = D_801B550C->unkF0.pointers.unk8;
    } else {
        count = D_801B550C->unkF0.pointers.unk4;
        src = D_801B550C->unkF0.pointers.unk0;
        dst = D_801B550C->unkF0.pointers.unk8;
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
        color &= FUNC_80192200_FLAG_8000;
        color |= arg0 | arg1 | arg2;
        *dst = color;
        src++;
        dst++;
    }
    if (D_801B550C->unkF0.pointers.unk4 == 256) {
        func_80191F60(D_801B550C->unkF0.pointers.unk8, D_801B550C->unkF0.pointers.unkC);
    } else {
        func_80191ED4(D_801B550C->unkF0.pointers.unk8, D_801B550C->unkF0.pointers.unkC,
                      D_801B550C->unkF0.pointers.unk4);
    }
}

void func_80192360(void) {
    u32 color = D_801B550C->unkF0.fields.unk0.word;
    s32 red = color & 0xFF;
    s32 green = (s32)(color & 0xFF00) >> 8; // the match needs the cast for a signed shift
    s32 blue = (color >> 16) & 0xFF;

    color &= 0xFF000000;
    red = red * D_801B550C->unkF0.fields.unk4 / 256;
    if (red > 0xFF) {
        red = 0xFF;
    } else if (red <= 0) {
        red = 0;
    }
    green = green * D_801B550C->unkF0.fields.unk4 / 256;
    if (green > 0xFF) {
        green = 0xFF;
    } else if (green <= 0) {
        green = 0;
    }
    blue = blue * D_801B550C->unkF0.fields.unk4 / 256;
    if (blue > 0xFF) {
        blue = 0xFF;
    } else if (blue <= 0) {
        blue = 0;
    }
    green <<= 8;
    blue <<= 16;
    D_801B550C->unkF0.fields.unkC.word = red | green | blue | color;
}

void func_80192480(void) {
    u32 color;
    s32 red;
    s32 green;
    s32 blue;

    if (D_801B550C->unkF0.fields.unk4 >= 256) {
        D_801B550C->unkF0.fields.unk4 = 256;
    }
    if (D_801B550C->unkF0.fields.unk4 < 0) {
        D_801B550C->unkF0.fields.unk4 = 0;
    }
    color = D_801B550C->unkF0.fields.unk0.word;
    red = color & 0xFF;
    green = (s32)(color & 0xFF00) >> 8; // the match needs the cast for a signed shift
    blue = (color >> 16) & 0xFF;
    color &= 0xFF000000;
    red = red * D_801B550C->unkF0.fields.unk4 / 256;
    if (red > 0xFF) {
        red = 0xFF;
    } else if (red <= 0) {
        red = 0;
    }
    green = green * D_801B550C->unkF0.fields.unk4 / 256;
    if (green > 0xFF) {
        green = 0xFF;
    } else if (green <= 0) {
        green = 0;
    }
    blue = blue * D_801B550C->unkF0.fields.unk4 / 256;
    if (blue > 0xFF) {
        blue = 0xFF;
    } else if (blue <= 0) {
        blue = 0;
    }
    green <<= 8;
    blue <<= 16;
    D_801B550C->unkF0.fields.unkC.word = red | green | blue | color;
}

#ifdef NON_MATCHING
static u32 func_801925DC(u32 arg0, s32 arg1) {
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
INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801925DC);
#endif

static void func_80192660(void) {
    s32 red = D_801B550C->unkF0.fields.unk0.word;
    s32 green;
    s32 blue;

    if (red > 0xFF) {
        red = 0xFF;
    } else if (red < 0) {
        red = 0;
    }
    green = D_801B550C->unkF0.fields.unk4;
    if (green > 0xFF) {
        green = 0xFF;
    } else if (green < 0) {
        green = 0;
    }
    blue = D_801B550C->unkF0.fields.unk8;
    if (blue > 0xFF) {
        blue = 0xFF;
    } else if (blue < 0) {
        blue = 0;
    }
    D_801B550C->unkF0.fields.unk0.word = red;
    D_801B550C->unkF0.fields.unk4 = green;
    D_801B550C->unkF0.fields.unk8 = blue;
    D_801B550C->unkF0.fields.unkC.word = red | (green << 8) | (blue << 16);
}

void func_80192728(void) {
}

static s32 func_80192730(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 dx = arg2 - arg0;
    s32 dy = arg3 - arg1;

    D_801B550C->unkF0.fields.unkC.word = SquareRoot0(dy * dy + dx * dx);
    return ratan2(dx, dy) & 0xFFF;
}

MATRIX *func_80192794(struct EffectAttachment *arg0, s32 arg1, s32 arg2, MATRIX *arg3) {
    D_801B550C_Struct *scratch = D_801B550C;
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
    CompMatrix(arg3, &joint->mtx, &D_801B550C->unkD0.mtx);
    SetRotMatrix(&D_801B550C->unkD0.mtx);
    SetTransMatrix(&D_801B550C->unkD0.mtx);
    RotTrans(&D_801B550C->unkC0.sv, &D_801B550C->unkF0.vec, &D_801B550C->unkF0.vec.pad);
    return &D_801B550C->unkD0.mtx;
}

void func_80192884(SVECTOR *arg0, SVECTOR *arg1, MATRIX *arg2) {
    VECTOR *axis; // the original never sets it, and nothing calls this function
    VECTOR *axes = ((func_80192884_view *)D_801B550C)->unkD0;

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

s32 func_80192A18(VECTOR *arg0, MATRIX *arg1) {
    s32 ret;
    s32 x = arg0->vx;
    s32 y = arg0->vy;
    s32 z = arg0->vz;
    VECTOR *axes = ((func_80192A18_view *)D_801B550C)->unkD0;

    while (ABS(x) > FUNC_80192A18_MAX || ABS(y) > FUNC_80192A18_MAX || ABS(z) > FUNC_80192A18_MAX) {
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

s32 func_80192BC4(SVECTOR *arg0, SVECTOR *arg1, MATRIX *arg2) {
    s32 ret;

    D_801B550C->unkF0.vec.vx = arg1->vx - arg0->vx;
    D_801B550C->unkF0.vec.vy = arg1->vy - arg0->vy;
    D_801B550C->unkF0.vec.vz = arg1->vz - arg0->vz;
    ret = func_80192A18(&D_801B550C->unkF0.vec, arg2);
    D_801B550C->unkF0.vec.vx = -arg0->vx;
    D_801B550C->unkF0.vec.vy = -arg0->vy;
    D_801B550C->unkF0.vec.vz = -arg0->vz;
    // The translation words of the matrix are the first three words of a VECTOR.
    ApplyMatrixLV(arg2, &D_801B550C->unkF0.vec, (VECTOR *)arg2->t);
    return ret;
}

static s32 func_80192C84(SVECTOR *arg0, SVECTOR *arg1, MATRIX *arg2) {
    s32 angle;
    s32 ret;

    D_801B550C->unkF0.vec.vx = arg1->vx - arg0->vx;
    D_801B550C->unkF0.vec.vy = arg1->vy - arg0->vy;
    D_801B550C->unkF0.vec.vz = arg1->vz - arg0->vz;
    angle = (func_80192730(arg0->vx, arg0->vz, arg1->vx, arg1->vz) + 0x400) & 0xFFF;
    // Both negations below are written as a ones' complement plus one because a minus sign compiles to negu, not the
    // original's nor and addiu.
    if (angle < 0x800) {
        D_801B550C->unkF0.vec.vy = ~D_801B550C->unkF0.vec.vy + 1;
    }
    D_801B550C->unkF0.vec.vz = ~D_801B550C->unkF0.vec.vz + 1;
    ret = 0;
    angle = func_80192730(arg0->vy, arg0->vz, arg1->vy, arg1->vz);
    // The match needs two ifs; with && gcc merges the two comparisons into one.
    if (angle > 0x400) {
        if (angle < 0xC00) {
            ret = -1;
        }
    }
    func_80192A18(&D_801B550C->unkF0.vec, arg2);
    return ret;
}

void func_80192DB4(RECT *arg0, u16 *arg1) {
    RECT *rect = &D_801B63F8[D_801B63F6 & (D_801B63F8_COUNT - 1)];

    rect->x = arg0->x;
    rect->y = arg0->y;
    rect->w = arg0->w;
    rect->h = arg0->h;
    func_800BB024(rect, arg1);
    D_801B63F6++;
}

void func_80192E30(RECT *arg0, u16 *arg1) {
    RECT *rect = &D_801B63F8[D_801B63F6 & (D_801B63F8_COUNT - 1)];

    rect->x = arg0->x;
    rect->y = arg0->y;
    rect->w = arg0->w;
    rect->h = arg0->h;
    func_800BB0DC(rect, arg1);
    D_801B63F6++;
}

void func_80192EAC(RECT *arg0, s16 arg1, s16 arg2) {
    RECT *rect = &D_801B63F8[D_801B63F6 & (D_801B63F8_COUNT - 1)];

    rect->x = arg0->x;
    rect->y = arg0->y;
    rect->w = arg0->w;
    rect->h = arg0->h;
    func_800BB140(rect, arg1, arg2);
    D_801B63F6++;
}

#ifdef NON_MATCHING
void func_80192F30(struct EffectAttachment *arg0, MATRIX *arg1, s32 arg2, s32 arg3, s32 arg4) {
    func_80192F30_view *work = (func_80192F30_view *)D_801B550C;
    EffectSkeleton *skeleton;
    EffectJoint *joint;
    SVECTOR *points;
    func_80192F30_prim *prim;
    u32 *ot;
    s32 minX;
    s32 maxX;
    s32 minZ;
    s32 maxZ;
    s32 width;
    s32 depth;
    s32 width2;
    s32 depth2;
    s32 centre;
    s32 cosine;
    s32 colour;
    s32 i;

    if (arg1 != NULL) {
        func_800BC420(arg0);
        func_800BD1B4(arg0, arg1);
    }
    skeleton = arg0->mesh->skeleton;
    minX = skeleton->joints[0].mtx.t[0] - 500;
    maxX = skeleton->joints[0].mtx.t[0] + 500;
    minZ = skeleton->joints[0].mtx.t[2] - 500;
    maxZ = skeleton->joints[0].mtx.t[2] + 500;
    work->unkB0.sv.unk20.vx = 0;
    work->unkB0.sv.unk20.vy = 0;
    for (i = 1; i < skeleton->count; i++) {
        joint = &skeleton->joints[i];
        SetRotMatrix(&joint->mtx);
        SetTransMatrix(&joint->mtx);
        work->unkB0.sv.unk20.vz = joint->unk002;
        RotTransSV(&work->unkB0.sv.unk20, &work->unkB0.sv.unk28, &work->unkFC);
        if (work->unkB0.sv.unk28.vx < minX) {
            minX = work->unkB0.sv.unk28.vx;
        } else if (work->unkB0.sv.unk28.vx > maxX) {
            maxX = work->unkB0.sv.unk28.vx;
        }
        if (work->unkB0.sv.unk28.vz < minZ) {
            minZ = work->unkB0.sv.unk28.vz;
        } else if (work->unkB0.sv.unk28.vz > maxZ) {
            maxZ = work->unkB0.sv.unk28.vz;
        }
    }
    centre = (minX + maxX) / 2;
    width = maxX - centre;
    work->unkB0.sv.unk20.vx = centre;
    centre = (minZ + maxZ) / 2;
    depth = maxZ - centre;
    work->unkB0.sv.unk20.vy = 0;
    work->unkB0.sv.unk20.vz = centre;
    SetRotMatrix(&D_801B56B8[0].mtx);
    SetTransMatrix(&D_801B56B8[0].mtx);
    RotTransSV(&work->unkB0.sv.unk20, &work->unkB0.sv.unk28, &work->unkFC);
    // Without the casts gcc hands the macro the halves without their sign.
    gte_ldtr((s32)work->unkB0.sv.unk28.vx, (s32)work->unkB0.sv.unk28.vy, (s32)work->unkB0.sv.unk28.vz);
    cosine = rcos(0x200);
    width2 = (width * cosine) >> 12;
    depth2 = (depth * cosine) >> 12;
    points = work->unkB0.points;
    points[0].vx = 0;
    points[0].vy = arg3;
    points[0].vz = depth;
    points[1].vx = width2;
    points[1].vy = arg3;
    points[1].vz = depth2;
    points[2].vx = width;
    points[2].vy = arg3;
    points[2].vz = 0;
    points[3].vx = width2;
    points[3].vy = arg3;
    points[3].vz = -depth2;
    points[4].vx = 0;
    points[4].vy = arg3;
    points[4].vz = -depth;
    points[5].vx = -width2;
    points[5].vy = arg3;
    points[5].vz = -depth2;
    points[6].vx = -width;
    points[6].vy = arg3;
    points[6].vz = 0;
    points[7].vx = -width2;
    points[7].vy = arg3;
    points[7].vz = depth2;
    points[8].vx = 0;
    points[8].vy = arg3;
    points[8].vz = 0;
    for (i = 0; i < FUNC_80192F30_POINTS_COUNT; i++) {
        RotTransPers(&points[i], (s32 *)&points[i], &work->unkFC, &work->unkFC);
    }
    if (NormalClip(*(s32 *)&points[0], *(s32 *)&points[2], *(s32 *)&points[4]) > 0) {
        if (arg2 == -1) {
            ot = D_800FA5E8->unk4064;
        } else {
            ot = (u32 *)((u8 *)D_801B5510->unk4C + (arg2 & FUNC_80192F30_MASK_3FFC));
        }
        colour = arg4 & 0xFF;
        colour = colour | (colour << 8) | (colour << 16) | FUNC_80192F30_CODE_G3;
        prim = (func_80192F30_prim *)D_801B5514->unk7C;
        for (i = 0; i < 8; i++) {
            setlen(prim, 8);
            prim->unk8 = 0;
            prim->unk4 = FUNC_80192F30_MODE;
            prim->unkC = colour;
            prim->unk14 = 0;
            prim->unk1C = 0;
            prim->unk10 = *(s32 *)&points[8];
            prim->unk18 = *(s32 *)&points[i];
            prim->unk20 = *(s32 *)&points[(i + 1) & 7];
            AddPrim(ot, prim);
            prim++;
        }
        D_801B5514->unk7C = (s32)prim;
    }
    if (arg1 != NULL) {
        func_800BC420(arg0);
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80192F30);
#endif

static void func_80193310(void) {
    D_801B56B8_Struct *entry = func_801913B4(D_801B5528->unk9C);

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801B5528->unk94);
    gte_rt();
    gte_mvlvtr();
}

static void func_801933BC(void) {
    D_801B56B8_Struct *entry = func_801913B4(D_801B5528->unk9C);
    func_801937C8_view *view;
    D_801B56B8_Struct *matrix;

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801B5528->unk94);
    gte_rt();
    gte_mvlvtr();
    view = (func_801937C8_view *)D_801B550C;
    view->vector.unkD4.vx = D_801B5528->unk8C.vx << 4;
    view->vector.unkD4.vy = D_801B5528->unk8C.vy << 4;
    view->vector.unkD4.vz = D_801B5528->unk8C.vz << 4;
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

void func_80193528(void) {
    D_801B56B8_Struct *entry = func_801913B4(D_801B5528->unk9C);
    D_801B550C_Struct *unk5C;
    D_801B6078_Struct *matrix;

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801B5528->unk94);
    gte_rt();
    gte_mvlvtr();
    unk5C = D_801B550C;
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

static void func_8019365C(void) {
    D_801B56B8_Struct *entry = func_801913B4(D_801B5528->unk9C);
    func_801937C8_view *view;
    D_801B56B8_Struct *matrix;

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801B5638.sv[0]);
    gte_rt();
    gte_mvlvtr();
    view = (func_801937C8_view *)D_801B550C;
    view->vector.unkD4.vx = D_801B5528->unk8C.vx << 4;
    view->vector.unkD4.vy = D_801B5528->unk8C.vy << 4;
    view->vector.unkD4.vz = D_801B5528->unk8C.vz << 4;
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

void func_801937C8(SVECTOR *arg0, s32 arg1) {
    D_801B56B8_Struct *entry = func_801913B4(D_801B5528->unk9C);
    func_801937C8_view *transView; // using view for the RotTrans call too swaps a register and breaks the match
    func_801937C8_view *view;
    D_801B56B8_Struct *matrix;

    SetRotMatrix(&entry->mtx);
    SetTransMatrix(&entry->mtx);
    transView = (func_801937C8_view *)D_801B550C;
    RotTrans(arg0, (VECTOR *)transView->matrix.unkE0.mtx.t, &transView->vector.unkD4.vx);
    view = (func_801937C8_view *)D_801B550C;
    matrix = &view->matrix.unkE0;
    matrix->words[0] = entry->words[0];
    matrix->words[1] = entry->words[1];
    matrix->words[2] = entry->words[2];
    matrix->words[3] = entry->words[3];
    matrix->words[4] = entry->words[4];
    view->vector.unkD4.vx = view->vector.unkD4.vy = view->vector.unkD4.vz = arg1;
    ScaleMatrix(&matrix->mtx, &view->vector.unkD4);
}

void func_80193894(SVECTOR *arg0, SVECTOR *arg1, s32 arg2, s32 arg3) {
    D_801B56B8_Struct *entry;
    func_80197610_view *transView; // using view for the RotTrans call too swaps a register and breaks the match
    func_80197610_view *view;

    func_80191440(arg1, arg3);
    entry = func_801913B4(D_801B5528->unk9C);
    SetRotMatrix(&entry->mtx);
    SetTransMatrix(&entry->mtx);
    transView = (func_80197610_view *)D_801B550C;
    // The translation words of the matrix are the first three words of a VECTOR.
    RotTrans(arg0, (VECTOR *)transView->unkC0[1].mtx.t, &transView->unkC0[0].vec.vx);
    MulMatrix2(&entry->mtx, &((func_80197610_view *)D_801B550C)->unkC0[1].mtx);
    view = (func_80197610_view *)D_801B550C;
    view->unkC0[0].vec.vx = view->unkC0[0].vec.vy = view->unkC0[0].vec.vz = arg2;
    ScaleMatrix(&view->unkC0[1].mtx, &view->unkC0[0].vec);
    SetRotMatrix(&((func_80197610_view *)D_801B550C)->unkC0[1].mtx);
    SetTransMatrix(&((func_80197610_view *)D_801B550C)->unkC0[1].mtx);
}

void func_80193968(s32 arg0) {
    D_801B5528_Struct *entry = func_801911DC(arg0);
    D_801B56B8_Struct *matrix = func_801913B4(D_801B5528->unk9C);

    gte_SetRotMatrix(&matrix->mtx);
    gte_SetTransMatrix(&matrix->mtx);
    gte_ldv0(&entry->unk94);
    gte_rt();
    gte_mvlvtr();
}

void func_80193A14(void) {
    D_801B56B8_Struct *entry;

    D_801B5530 = D_801B5528->unkD8;
    D_801B550C->unk6C = *D_801B5530++;
    D_801B550C->unk64.word = D_801B5514->unk7C;
    entry = func_801913B4(D_801B5528->unk9C);
    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801B5528->unk94);
    gte_rt();
    gte_mvlvtr();
}

void func_80193AF8(void) {
    D_801B56B8_Struct *entry = func_801913B4(D_801B5528->unk9C);

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_func_801934CC();
    gte_rt();
    gte_mvlvtr();
}

// The match needs the goto here. With a loop, gcc loads the globals' addresses before it.
static void func_80193B90(void) {
    s32 value; // The match needs this reused for the list entry, the flags and the function index.
    s32 x;
    s32 y;
    s32 z;

    D_801B5510->unk44 = 0;
next_entry:
    value = D_801B5538[D_801B5510->unk44];
    if (value == D_801B5538_VALUE_FF) {
        return;
    }
    if (D_801B5510->unk45 == 0 || value & D_801B5538_FLAG_80) {
        D_801B5510->unk42 = value & ~D_801B5538_FLAG_80;
        // The match needs the byte offset added first; indexing swaps the operands.
        D_801B5528 = GET_OFFSET(D_801B5528_Struct, D_801B5514->unk90,
                                D_801B5510->unk42 * sizeof(D_801B5528_Struct));
        value = D_801B5528->unk18.bytes[2];
        if (value & D_801B5528_STRUCT_UNK1A_FLAG_1) {
            D_801B5528->unk68.parts.unk0[0] += D_801B5528->unk68.parts.unk18[0] << 12;
            D_801B5528->unk68.parts.unk0[1] += D_801B5528->unk68.parts.unk18[1] << 12;
            D_801B5528->unk68.parts.unk0[2] += D_801B5528->unk68.parts.unk18[2] << 12;
        }
        if (value & D_801B5528_STRUCT_UNK1A_FLAG_8) {
            D_801B5528->unk68.parts.unk0[3] += D_801B5528->unk68.parts.unk18[3] << 12;
            D_801B5528->unk68.parts.unk0[4] += D_801B5528->unk68.parts.unk18[4] << 12;
            D_801B5528->unk68.parts.unk0[5] += D_801B5528->unk68.parts.unk18[5] << 12;
        }
        D_801B5528->unk50[0].word += D_801B5528->unk68.parts.unk0[0];
        D_801B5528->unk50[1].word += D_801B5528->unk68.parts.unk0[1];
        D_801B5528->unk50[2].word += D_801B5528->unk68.parts.unk0[2];
        D_801B5528->unk50[3].word += D_801B5528->unk68.parts.unk0[3];
        D_801B5528->unk50[4].word += D_801B5528->unk68.parts.unk0[4];
        D_801B5528->unk50[5].word += D_801B5528->unk68.parts.unk0[5];
        value = D_801B5528->unk18.bytes[0];
        // The match needs all three read before the first is stored.
        x = D_801B5528->unk50[0].half.unk2;
        y = D_801B5528->unk50[1].half.unk2;
        z = D_801B5528->unk50[2].half.unk2;
        D_801B5528->unk8C.vx = x;
        D_801B5528->unk8C.vy = y;
        D_801B5528->unk8C.vz = z;
        D_801A12CC[value]();
    }
    D_801B5510->unk44++;
    goto next_entry;
}

void func_80193D84(void) {
    D_801B5528_Struct *temp = D_801B5528;
    s32 val52 = temp->unk50[0].half.unk2;
    s32 val56 = temp->unk50[1].half.unk2;
    s32 val5A = temp->unk50[2].half.unk2;

    temp->unk8C.vx = val52;
    temp->unk8C.vy = val56;
    temp->unk8C.vz = val5A;
}

void func_80193DAC(void) {
    D_801B5528_Struct *temp = D_801B5528;
    s32 val5E = temp->unk50[3].half.unk2;
    s32 val62 = temp->unk50[4].half.unk2;
    s32 val66 = temp->unk50[5].half.unk2;

    temp->unk94.vx = val5E;
    temp->unk94.vy = val62;
    temp->unk94.vz = val66;
}

void func_80193DD4(void) {
    D_801B5528_Struct *src = func_801911DC(*PSX_NULLABLE(D_801B5528->unkA0));
    D_801B5528_Struct *dst = D_801B5528;

    dst->unk94.vx = src->unk94.vx;
    dst->unk94.vy = src->unk94.vy;
    dst->unk94.vz = src->unk94.vz;
}

void func_80193E38(void) {
    D_801B5528_Struct *src = func_801911DC(*PSX_NULLABLE(D_801B5528->unkA0));
    D_801B5528_Struct *dst = D_801B5528;
    s32 val5E = dst->unk50[3].half.unk2;
    s32 val62 = dst->unk50[4].half.unk2;
    s32 val66 = dst->unk50[5].half.unk2;

    dst->unk94.vx = src->unk94.vx + val5E;
    dst->unk94.vy = src->unk94.vy + val62;
    dst->unk94.vz = src->unk94.vz + val66;
}

void func_80193EB4(void) {
    D_801B5528_Struct *entry = func_801911DC(D_801B5528->unkB0.parts.unk0);
    s32 *src = ((func_80193EB4_entry *)entry)->unkB0;
    s32 *cur;
    s32 *saved;
    s32 i;

    D_801B550C->unk20.words.unk0 = D_801B5528->unk50[3].word;
    D_801B550C->unk20.words.unk4 = D_801B5528->unk50[4].word;
    D_801B550C->unk20.words.unk8 = D_801B5528->unk50[5].word;
    // Indexing the arrays in the two loops swaps registers and breaks the match.
    cur = ((func_80193EB4_entry *)D_801B5528)->unkB0;
    saved = ((func_80193EB4_scratch *)D_801B550C)->unk30;
    for (i = 0; i < FUNC_80193EB4_COUNT; i++) {
        *saved = *cur;
        *cur = *src++;
        saved++;
        cur++;
    }
    D_801B5528->unk50[3].word += entry->unk50[3].word;
    D_801B5528->unk50[4].word += entry->unk50[4].word;
    D_801B5528->unk50[5].word += entry->unk50[5].word;
    D_801A12CC[entry->unk18.bytes[0]]();
    D_801B5528->unk50[3].word = D_801B550C->unk20.words.unk0;
    D_801B5528->unk50[4].word = D_801B550C->unk20.words.unk4;
    D_801B5528->unk50[5].word = D_801B550C->unk20.words.unk8;
    cur = ((func_80193EB4_entry *)D_801B5528)->unkB0;
    saved = ((func_80193EB4_scratch *)D_801B550C)->unk30;
    for (i = 0; i < FUNC_80193EB4_COUNT; i++) {
        *cur++ = *saved++;
    }
}

void func_80193FFC(void) {
    D_801B5528_Struct *src = func_801911DC(D_801B5528->unkB0.parts.unk0);
    s32 angle = D_801B5528->unk50[5].half.unk2;
    s32 offset;
    s32 val62;

    offset = rcos(angle) >> 4;
    offset *= D_801B5528->unk50[3].word >> 8;
    D_801B5528->unk94.vz = src->unk94.vz + (offset >> 16);
    offset = rsin(angle) >> 4;
    offset *= D_801B5528->unk50[3].word >> 8;
    val62 = D_801B5528->unk50[4].half.unk2;
    D_801B5528->unk94.vx = src->unk94.vx + (offset >> 16);
    D_801B5528->unk94.vy = src->unk94.vy + val62;
}

void func_801940CC(void) {
}

void func_801940D4(void) {
}

void func_801940DC(void) {
    s16 *args = PSX_NULLABLE(D_801B5528->unkA0);
    D_801B5528_Struct *from = func_801911DC(args[0]);
    D_801B5528_Struct *to = func_801911DC(args[1]);
    D_801B5528_Struct *dst;
    s32 delta;
    s32 offset;

    delta = to->unk94.vx - from->unk94.vx;
    dst = D_801B5528;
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

void func_801941E8(void) {
}

void func_801941F0(void) {
    D_801B5528_Struct *temp = D_801B5528;
    EffectSkeleton *skeleton = D_801B551C->unk60[temp->unk18.bytes[3]]->unk060.mesh->skeleton;
    s32 flags = *PSX_NULLABLE(temp->unkA0);
    s32 scale = skeleton->unk002;
    s32 value;

    value = temp->unk50[3].half.unk2;
    if (flags & D_801B5528_STRUCT_UNKA0_FLAG_1000) {
        temp->unk94.vx = value + skeleton->unk008 * scale / 256;
    } else {
        temp->unk94.vx = value;
    }
    value = temp->unk50[4].half.unk2;
    if (flags & D_801B5528_STRUCT_UNKA0_FLAG_800) {
        temp->unk94.vy = value + skeleton->unk00A * scale / 256;
    } else {
        temp->unk94.vy = value;
    }
    value = temp->unk50[5].half.unk2;
    if (flags & D_801B5528_STRUCT_UNKA0_FLAG_400) {
        temp->unk94.vz = value + skeleton->unk00C * scale / 256;
    } else {
        temp->unk94.vz = value;
    }
}

void func_801942EC(void) {
    D_801B5528_Struct *temp = D_801B5528;
    s32 val52 = temp->unk50[0].half.unk2;
    s32 val56 = temp->unk50[1].half.unk2;
    s32 val5A = temp->unk50[2].half.unk2;

    temp->unk8C.vx = val52;
    temp->unk8C.vy = val56;
    temp->unk8C.vz = val5A;
}

void func_80194314(void) {
}

void func_8019431C(void) {
}

void func_80194324(void) {
}

void func_8019432C(void) {
}

void func_80194334(void) {
}

void func_8019433C(void) {
}

void func_80194344(void) {
}

void func_8019434C(void) {
}

void func_80194354(void) {
}

void func_8019435C(void) {
}

void func_80194364(void) {
}

void func_8019436C(void) {
}

void func_80194374(void) {
}

void func_8019437C(void) {
}

void func_80194384(void) {
}

void func_8019438C(void) {
}

D_801B5528_Struct_UnkBC_Struct *func_80194394(s32 arg0) {
    s32 *data = func_801916FC(arg0 & 0xFF);
    D_801B5528_Struct_UnkBC_Struct *block = func_80191604(sizeof(D_801B5528_Struct_UnkBC_Struct));
    D_801B5528_Struct_UnkBC_Struct_Unk10 *attach = &block->unk10;
    EffectMesh *mesh = &block->unk30;
    struct EffectAttachment_unk00C *state;
    D_801B5528_Struct_UnkBC_Struct_Unk40 *entry;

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

D_801B5528_Struct_UnkBC_Struct *func_8019446C(BattleEffectSlot *arg0) {
    D_801B5528_Struct_UnkBC_Struct *block = func_80191604(sizeof(D_801B5528_Struct_UnkBC_Struct));
    D_801B5528_Struct_UnkBC_Struct_Unk40 *entry;
    struct EffectAttachment_unk00C *state;

    block->unkC = arg0;
    // The match needs this address taken before the call.
    state = &block->unk20;
    func_8019462C(block);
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
s32 func_801944FC(D_801B5528_Struct_UnkBC_Struct *arg0) {
    struct EffectAttachment *attach = (struct EffectAttachment *)&arg0->unk10;
    struct EffectAttachment_unk00C *state = &arg0->unk20;

    if (D_801B5510->unk45 == 0 && !(arg0->unk2 & D_801B5528_STRUCT_UNKBC_UNK2_FLAG_1) &&
        (arg0->unk0 == 0 || !(arg0->unk2 & D_801B5528_STRUCT_UNKBC_UNK2_FLAG_2))) {
        if (arg0->unk0 != 0) {
            if (func_800BCA3C(attach, state) == 1) {
                func_800BCF6C(attach, state, arg0->unk8.bytes[1]);
            }
            arg0->unk0++;
        }
    } else {
        func_800BC420(attach);
    }
    func_800BD1B4(attach, (MATRIX *)&D_801B550C->unkD0.words[4]);
    if (arg0->unk0 == 0) {
        arg0->unk0++;
    }
}

void func_801945E0(D_801B5528_Struct_UnkBC_Struct *arg0) {
    func_801933BC();
    arg0->unk2 &= ~D_801B5528_STRUCT_UNKBC_UNK2_FLAG_2;
    func_801944FC(arg0);
    arg0->unk2 |= D_801B5528_STRUCT_UNKBC_UNK2_FLAG_2;
}

void func_8019462C(D_801B5528_Struct_UnkBC_Struct *arg0) {
    BattleEffectSlot *slot = arg0->unkC;

    memcpy(&arg0->unk10, &slot->unk060, sizeof(arg0->unk10));
    arg0->unk30 = *slot->unk060.mesh;
}

void func_8019467C(void) {
    D_801B5528->unkB8[1].unkBCPtr = func_80194394(D_801B552C[1]);
    func_80191188(3);
    D_801B552C += 2;
}

void func_801946D4(void) {
    s16 *args = D_801B552C;
    s32 flags = args[1];
    D_801B5528_Struct_UnkBC_Struct *entry = D_801B5528->unkB8[1].unkBCPtr;

    switch (D_801B5510->unk4A >> 12) {
    case 1:
        entry->unk7C = &args[1];
        D_801B552C += 3;
        entry->unk2 |= D_801B5528_STRUCT_UNKBC_UNK2_FLAG_4;
        break;
    case 8:
        D_801B552C += 2;
        entry->unk2 |= flags;
        break;
    case 0:
        D_801B552C += 2;
        flags = ~flags; // The match needs this as its own statement; written inline, the registers differ.
        entry->unk2 &= flags;
        break;
    }
}

void func_8019477C(void) {
    func_801945E0(D_801B5528->unkB8[1].unkBCPtr);
    D_801B552C++;
}

void func_801947B8(void) {
}

void func_801947C0(void) {
    D_801B5528_Struct_UnkBC_Struct *entry;
    struct EffectAttachment *attach;
    func_800BB1B4_arg1 *arg;
    D_801B5528_Struct *parent;
    func_801947C0_view *view;
    func_801947C0_view *scaleView; // using view for the scaling too swaps registers and breaks the match
    // The match needs these two locals shared by both calls, so value holds a pointer first and a number later.
    s32 value;
    s32 last;

    func_801933BC();
    func_801944FC(D_801B5528->unkB8[1].unkBCPtr);
    entry = D_801B5528->unkB8[1].unkBCPtr;
    arg = &entry->unk40.arg;
    arg->unk04 = D_801B5514->unk74.structPtr;
    value = (s32)D_801B5510->unk4C;
    last = D_801B5514->unk7C;
    D_801B5514->unk7C = func_800BB1B4(&entry->unk30, arg, (u32 *)value, 4, last);
    attach = (struct EffectAttachment *)&entry->unk10;
    if (entry->unk2 & D_801B5528_STRUCT_UNKBC_UNK2_FLAG_4) {
        parent = func_801911DC(D_801B5528->unk9C);
        func_80191440(&parent->unk8C, 0);
        view = (func_801947C0_view *)D_801B550C;
        func_801915C0(&view->unk80, &view->unkE0);
        scaleView = (func_801947C0_view *)D_801B550C;
        scaleView->unk60.vx = D_801B5528->unk8C.vx << 4;
        scaleView->unk60.vy = D_801B5528->unk8C.vy << 4;
        scaleView->unk60.vz = D_801B5528->unk8C.vz << 4;
        ScaleMatrix(&scaleView->unk80, &scaleView->unk60);
        view = (func_801947C0_view *)D_801B550C;
        view->unk80.t[0] = parent->unk94.vx;
        view->unk80.t[1] = parent->unk94.vy;
        view->unk80.t[2] = parent->unk94.vz;
        value = entry->unk7C[0];
        last = entry->unk7C[1];
        func_80192F30(attach, &view->unk80, value, last, 128);
    }
}

void func_80194938(void) {
}

void func_80194940(void) {
    D_801B552C += 4;
}

void func_80194958(void) {
}

void func_80194960(void) {
}

void func_80194968(void) {
}

void func_80194970(void) {
}

void func_80194978(void) {
}

static void func_80194980(D_801B5528_Struct_UnkBC_Struct *arg0, s16 *arg1, s32 arg2) {
    s32 count;
    u8 *colours;
    func_800BB1B4_arg1 *mesh;
    func_80194980_quad *quad;
    func_800BB368_out *vertices;
    func_80194980_triangle *triangle;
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
    triangle = (func_80194980_triangle *)mesh->unk00;
    count = mesh->unk08;
    vertices = mesh->unk04;
    poly3 = (POLY_GT3 *)D_801B5514->unk7C;
    colours = D_801B5514->unk74.ptr + index0 * sizeof(s16);
    // The match needs both loops to count down.
    for (; count > 0; count--) {
        // The indices are turned into byte offsets into the vertices, and later into the colours.
        index0 = (triangle->unk0[0] & FUNC_80194980_MASK_FFF) * sizeof(*vertices);
        index1 = (triangle->unk0[1] & FUNC_80194980_MASK_FFF) * sizeof(*vertices);
        index2 = (triangle->unk0[2] & FUNC_80194980_MASK_FFF) * sizeof(*vertices);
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
            AddPrim(GET_OFFSET(u32, D_801B5510->unk4C, depth), poly3);
            poly3++;
        }
        triangle++;
    }
    count = mesh->unk0A;
    poly4 = (POLY_GT4 *)poly3;
    quad = (func_80194980_quad *)triangle;
    for (; count > 0; count--) {
        index0 = (quad->unk0[0] & FUNC_80194980_MASK_FFF) * sizeof(*vertices);
        index1 = (quad->unk0[1] & FUNC_80194980_MASK_FFF) * sizeof(*vertices);
        index2 = (quad->unk0[2] & FUNC_80194980_MASK_FFF) * sizeof(*vertices);
        index3 = (quad->unk0[3] & FUNC_80194980_MASK_FFF) * sizeof(*vertices);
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
            AddPrim(GET_OFFSET(u32, D_801B5510->unk4C, depth), poly4);
            poly4++;
        }
        quad++;
    }
    D_801B5514->unk7C = (s32)poly4;
}

void func_80194E20(void) {
    BattleEffectSlot *slot = D_801B551C->unk60[D_801B5528->unk18.bytes[3]];
    struct EffectAttachment *attach;
    SVECTOR *sv;
    SVECTOR *offset;
    SVECTOR *base;
    s32 x;
    s32 y;
    s32 z;

    if (D_801B5528->unkB8[3].word == 0) {
        D_801B5528->unkB8[3].word = -1;
        slot->flags |= BATTLE_SLOT_FLAG_UNK1000;
        D_801B550C->unkC0.sv.vx = slot->mtx.t[0] - slot->pos.vx;
        D_801B550C->unkC0.sv.vy = slot->mtx.t[1] - slot->pos.vy;
        D_801B550C->unkC0.sv.vz = slot->mtx.t[2] - slot->pos.vz;
        // The match needs the array's address taken first and the index added to it afterwards.
        sv = &D_801B551C->unkD8[0].sv;
        sv += D_801B5528->unk18.bytes[3];
        // Written as a ones' complement plus one because -sv->vx compiles to negu, not the original's nor and addiu.
        D_801B550C->unkD0.sv.vx = ~sv->vx + 1;
        D_801B550C->unkD0.sv.vy = ~sv->vy + 1;
        D_801B550C->unkD0.sv.vz = ~sv->vz + 1;
        RotMatrixYXZ(&D_801B550C->unkD0.sv, &((func_8019F2A4_view *)D_801B550C)->unk60.unk0.mtx);
        SetRotMatrix(&((func_8019F2A4_view *)D_801B550C)->unk60.unk0.mtx);
        SetTransMatrix(&D_801B5638.mtx);
        // This vector covers two entries of unkB8, so no member of that union can hold it.
        offset = (SVECTOR *)&D_801B5528->unkB8[1];
        RotTransSV(&D_801B550C->unkC0.sv, offset, &D_801B550C->unkF0.vec.pad);
    }
    sv = &D_801B551C->unkD8[0].sv;
    sv += D_801B5528->unk18.bytes[3];
    offset = (SVECTOR *)&D_801B5528->unkB8[1];
    RotMatrixYXZ(sv, &((func_8019F2A4_view *)D_801B550C)->unk60.unk0.mtx);
    ApplyMatrix(&((func_8019F2A4_view *)D_801B550C)->unk60.unk0.mtx, offset,
                (VECTOR *)((func_8019F2A4_view *)D_801B550C)->unk60.unk0.mtx.t);
    attach = &slot->unk060;
    func_800BC420(attach);
    func_80192794(attach, EFFECT_SKELETON_UNK_F0 + 1, 4096, &((func_8019F2A4_view *)D_801B550C)->unk60.unk0.mtx);
    x = D_801B550C->unkF0.vec.vx;
    y = D_801B550C->unkF0.vec.vy;
    z = D_801B550C->unkF0.vec.vz;
    slot->unkC = D_801B550C->unkD0.sv.vx = sv->vx + D_801B5528->unk8C.vx;
    slot->facing = D_801B550C->unkD0.sv.vy = sv->vy + D_801B5528->unk8C.vy;
    slot->unk10 = D_801B550C->unkD0.sv.vz = sv->vz + D_801B5528->unk8C.vz;
    RotMatrixYXZ(&D_801B550C->unkD0.sv, &((func_8019F2A4_view *)D_801B550C)->unk60.unk0.mtx);
    ApplyMatrix(&((func_8019F2A4_view *)D_801B550C)->unk60.unk0.mtx, offset,
                (VECTOR *)((func_8019F2A4_view *)D_801B550C)->unk60.unk0.mtx.t);
    func_80192794(attach, EFFECT_SKELETON_UNK_F0 + 1, 4096, &((func_8019F2A4_view *)D_801B550C)->unk60.unk0.mtx);
    x = D_801B550C->unkF0.vec.vx - x;
    y = D_801B550C->unkF0.vec.vy - y;
    z = D_801B550C->unkF0.vec.vz - z;
    base = &D_801B551C->unk84[0].sv;
    base += D_801B5528->unk18.bytes[3];
    sv = &D_801B550C->unk50;
    slot->pos.vx = sv->vx = D_801B5528->unk94.vx + (base->vx - x);
    slot->pos.vy = sv->vy = D_801B5528->unk94.vy + (base->vy - y);
    slot->pos.vz = sv->vz = D_801B5528->unk94.vz + (base->vz - z);
    func_80195108(slot, &((func_8019F2A4_view *)D_801B550C)->unk60.unk0.mtx, sv, 4096);
}

#ifdef NON_MATCHING
void func_80195108(BattleEffectSlot *arg0, MATRIX *arg1, SVECTOR *arg2, s32 arg3) {
    func_80195108_view *work = (func_80195108_view *)D_801B550C;
    struct EffectAttachment *attach = &arg0->unk060;
    EffectSkeleton *skeleton;
    EffectJoint *joint;
    SVECTOR *points;
    func_80195108_prim *prim;
    u32 *ot;
    s32 minX;
    s32 maxX;
    s32 minZ;
    s32 maxZ;
    s32 width;
    s32 depth;
    s32 width2;
    s32 depth2;
    s32 centre;
    s32 cosine;
    s32 colour;
    s32 i;

    arg0->flags |= BATTLE_SLOT_FLAG_UNK20;
    func_800BC420(attach);
    func_800BD1B4(attach, arg1);
    skeleton = attach->mesh->skeleton;
    minX = skeleton->joints[0].mtx.t[0] - 500;
    maxX = skeleton->joints[0].mtx.t[0] + 500;
    minZ = skeleton->joints[0].mtx.t[2] - 500;
    maxZ = skeleton->joints[0].mtx.t[2] + 500;
    work->unkB0.sv.unk20.vx = 0;
    work->unkB0.sv.unk20.vy = 0;
    for (i = 1; i < skeleton->count; i++) {
        joint = &skeleton->joints[i];
        SetRotMatrix(&joint->mtx);
        SetTransMatrix(&joint->mtx);
        work->unkB0.sv.unk20.vz = joint->unk002;
        RotTransSV(&work->unkB0.sv.unk20, &work->unkB0.sv.unk28, &work->unkFC);
        if (work->unkB0.sv.unk28.vx < minX) {
            minX = work->unkB0.sv.unk28.vx;
        } else if (work->unkB0.sv.unk28.vx > maxX) {
            maxX = work->unkB0.sv.unk28.vx;
        }
        if (work->unkB0.sv.unk28.vz < minZ) {
            minZ = work->unkB0.sv.unk28.vz;
        } else if (work->unkB0.sv.unk28.vz > maxZ) {
            maxZ = work->unkB0.sv.unk28.vz;
        }
    }
    centre = (minX + maxX) / 2;
    width = maxX - centre;
    work->unkB0.sv.unk20.vx = arg2->vx + centre;
    centre = (minZ + maxZ) / 2;
    depth = maxZ - centre;
    work->unkB0.sv.unk20.vy = 0;
    work->unkB0.sv.unk20.vz = arg2->vz + centre;
    SetRotMatrix(&D_801B56B8[0].mtx);
    SetTransMatrix(&D_801B56B8[0].mtx);
    RotTransSV(&work->unkB0.sv.unk20, &work->unkB0.sv.unk28, &work->unkFC);
    // Without the casts gcc hands the macro the halves without their sign.
    gte_ldtr((s32)work->unkB0.sv.unk28.vx, (s32)work->unkB0.sv.unk28.vy, (s32)work->unkB0.sv.unk28.vz);
    cosine = rcos(0x200);
    width2 = (width * cosine) >> 12;
    depth2 = (depth * cosine) >> 12;
    points = work->unkB0.points;
    points[0].vx = 0;
    points[0].vy = 0;
    points[0].vz = depth;
    points[1].vx = width2;
    points[1].vy = 0;
    points[1].vz = depth2;
    points[2].vx = width;
    points[2].vy = 0;
    points[2].vz = 0;
    points[3].vx = width2;
    points[3].vy = 0;
    points[3].vz = -depth2;
    points[4].vx = 0;
    points[4].vy = 0;
    points[4].vz = -depth;
    points[5].vx = -width2;
    points[5].vy = 0;
    points[5].vz = -depth2;
    points[6].vx = -width;
    points[6].vy = 0;
    points[6].vz = 0;
    points[7].vx = -width2;
    points[7].vy = 0;
    points[7].vz = depth2;
    points[8].vx = 0;
    points[8].vy = 0;
    points[8].vz = 0;
    for (i = 0; i < FUNC_80195108_POINTS_COUNT; i++) {
        RotTransPers(&points[i], (s32 *)&points[i], &work->unkFC, &work->unkFC);
    }
    if (NormalClip(*(s32 *)&points[0], *(s32 *)&points[2], *(s32 *)&points[4]) > 0) {
        ot = D_800FA5E8->unk4064;
        colour = arg0->unk02C.word;
        prim = (func_80195108_prim *)D_801B5514->unk7C;
        for (i = 0; i < 8; i++) {
            setlen(prim, 8);
            prim->unk8 = 0;
            prim->unk4 = FUNC_80195108_MODE;
            prim->unkC = colour;
            prim->unk14 = 0;
            prim->unk1C = 0;
            prim->unk10 = *(s32 *)&points[8];
            prim->unk18 = *(s32 *)&points[i];
            prim->unk20 = *(s32 *)&points[(i + 1) & 7];
            AddPrim(ot, prim);
            prim++;
        }
        D_801B5514->unk7C = (s32)prim;
    }
    func_800BC420(attach);
}
#else
INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80195108);
#endif

#ifdef NON_MATCHING
void func_801954A8(void) {
    BattleEffectSlot *slot = D_801B551C->unk60[D_801B5528->unk18.bytes[3]];
    D_801B5528_Struct *target;
    D_801B5528_Struct_UnkBC_Struct *block;
    func_801954A8_entry *entry;
    func_801954A8_view *view;
    func_800BB1B4_arg1 *arg;
    SVECTOR *base;
    u32 *ot;
    s32 packet;

    if (D_801B5528->unkB8[1].unkBCPtr == NULL) {
        slot->flags |= BATTLE_SLOT_FLAG_UNK04;
        target = func_801911DC(D_801B5528->unkB8[0].ptr[0]);
        entry = (func_801954A8_entry *)D_801B5528;
        *(s32 *)&entry->unkC0.vx = *(s32 *)&target->unk94.vx;
        entry->unkC0.vz = target->unk94.vz;
        *(s32 *)&entry->unkA8.vx = *(s32 *)&target->unk8C.vx;
        entry->unkA8.vz = target->unk94.vz;
        D_801B5528->unkB8[1].unkBCPtr = func_8019446C(slot);
    }
    target = func_801911DC(D_801B5528->unkB8[0].ptr[0]);
    entry = (func_801954A8_entry *)D_801B5528;
    view = (func_801954A8_view *)D_801B550C;
    base = &D_801B551C->unkD8[D_801B5528->unk18.bytes[3]].sv;
    view->unk80.vx = base->vx + (target->unk8C.vx - entry->unkA8.vx);
    view->unk80.vy = base->vy + (target->unk8C.vy - entry->unkA8.vy);
    view->unk80.vz = base->vz + (target->unk94.vz - entry->unkA8.vz);
    func_80191440(&view->unk80, 1);
    base = &D_801B551C->unk84[D_801B5528->unk18.bytes[3]].sv;
    entry = (func_801954A8_entry *)D_801B5528;
    RotMatrix(&target->unk8C, &((func_801954A8_view *)D_801B550C)->unkA0);
    gte_ldtr((s32)target->unk94.vx, (s32)target->unk94.vy, (s32)target->unk94.vz);
    SetRotMatrix(&((func_801954A8_view *)D_801B550C)->unkA0);
    view = (func_801954A8_view *)D_801B550C;
    view->unkC0.vx = base->vx - entry->unkC0.vx;
    view->unkC0.vy = base->vy - entry->unkC0.vy;
    view->unkC0.vz = base->vz - entry->unkC0.vz;
    RotTrans(&view->unkC0, (VECTOR *)view->unkE0.t, &view->unk9C);
    view = (func_801954A8_view *)D_801B550C;
    CompMatrix(&D_801B56B8[0].mtx, &view->unkE0, &view->unkE0);
    block = D_801B5528->unkB8[1].unkBCPtr;
    func_8019462C(block);
    func_800BD1B4((struct EffectAttachment *)&block->unk10, &((func_801954A8_view *)D_801B550C)->unkE0);
    arg = &block->unk40.arg;
    ot = D_801B5510->unk4C;
    packet = D_801B5514->unk7C;
    arg->unk04 = D_801B5514->unk74.structPtr;
    D_801B5514->unk7C = func_800BB1B4(&block->unk30, arg, ot, 4, packet);
    func_800BC420((struct EffectAttachment *)&block->unk10);
}
#else
INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801954A8);
#endif

void func_80195748(void) {
}

void func_80195750(void) {
}

void func_80195758(void) {
}

void func_80195760(void) {
}

static void func_80195768(s32 arg0, u32 *arg1) {
    if (arg0 < FUNC_80195768_COUNT) {
        link_func_801A3F88((u32 *)(arg0 * 4 + (s32)D_801B5510->unk4C), arg1);
    }
}

void func_801957CC(void) {
}

void func_801957D4(void) {
}

void func_801957DC(void) {
}

void func_801957E4(void) {
}

void func_801957EC(void) {
}

void func_801957F4(void) {
}

void func_801957FC(void) {
}

void func_80195804(void) {
}

void func_8019580C(void) {
}

void func_80195814(void) {
}

void func_8019581C(void) {
}

void func_80195824(void) {
}

void func_8019582C(void) {
}

void func_80195834(void) {
}

void func_8019583C(void) {
}

void func_80195844(void) {
}

void func_8019584C(void) {
}

void func_80195854(void) {
}

void func_8019585C(void) {
}

void func_80195864(void) {
}

void func_8019586C(void) {
}

void func_80195874(void) {
}

void func_8019587C(void) {
}

void func_80195884(void) {
}

void func_8019588C(void) {
}

void func_80195894(void) {
    D_801B5528->unk18.bytes[0] = 0;
    D_801B5528->unk48 = 0;
    func_80191188(4);
    D_801B552C++;
}

void func_801958D8(void) {
    POLY_F4 *poly;
    DR_MODE *mode;
    s32 depth = 0;
    s32 red;
    s32 green;
    s32 blue;
    u32 colour;

    if (D_801B5528->unkDE & 0x60) {
        depth = D_801B5528->unkB8[2].word;
    }
    ((func_80195D8C_view *)D_801B550C)->unkF0.word = getTPage(0, 1, 0, 0);
    red = D_801B5528->unk94.vx;
    green = D_801B5528->unk94.vy;
    blue = D_801B5528->unk94.vz;
    if (red < 0) {
        red = -red;
        ((func_80195D8C_view *)D_801B550C)->unkF0.word = getTPage(0, 2, 0, 0);
        if (red > 255) {
            red = 255;
        }
    } else if (red > 255) {
        red = 255;
    }
    if (green < 0) {
        green = -green;
        ((func_80195D8C_view *)D_801B550C)->unkF0.word = getTPage(0, 2, 0, 0);
        if (green > 255) {
            green = 255;
        }
    } else if (green > 255) {
        green = 255;
    }
    if (blue < 0) {
        blue = -blue;
        ((func_80195D8C_view *)D_801B550C)->unkF0.word = getTPage(0, 2, 0, 0);
        if (blue > 255) {
            blue = 255;
        }
    } else if (blue > 255) {
        blue = 255;
    }
    green <<= 8;
    blue <<= 16;
    poly = (POLY_F4 *)D_801B5514->unk7C;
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
    link_func_801A3F88(&D_801B5510->unk4C[depth], poly);
    poly++;
    mode = (DR_MODE *)poly;
    SetDrawMode(mode, 0, 0, ((func_80195D8C_view *)D_801B550C)->unkF0.word, NULL);
    link_func_801A3F88(&D_801B5510->unk4C[0], mode);
    mode++;
    D_801B5514->unk7C = (s32)mode;
}

void func_80195AE0(void) {
}

void func_80195AE8(void) {
}

void func_80195AF0(void) {
}

void func_80195AF8(void) {
}

void func_80195B00(void) {
    D_801B550C->unk48 = 0;
    D_801B550C->unk44.word = 0;
    D_801B550C->unk40 = 0;
    D_801B550C->unk4C = D_801B5528->unkB8[1].ptr;
    func_80193310();
    func_80195D8C(NULL);
}

void func_80195B48(void) {
    D_801B550C->unk4C = D_801B5528->unkB8[1].ptr;
    D_801B550C->unk48 = 0;
    D_801B550C->unk44.word = 0;
    D_801B550C->unk40 = 0;
    func_801933BC();
    func_80195D8C(NULL);
}

void func_80195B90(void) {
    s16 *dest;

    D_801B550C->unk4C = D_801B5528->unkB8[1].ptr;
    D_801B550C->unk48 = 0;
    D_801B550C->unk44.word = 0;
    D_801B550C->unk40 = 0;
    func_8019365C();
    dest = D_801B550C->unk20.half;
    dest[0] = D_801B5528->unk94.vx;
    dest[1] = D_801B5528->unk94.vy;
    dest[2] = D_801B5528->unk94.vz;
    dest[3] = D_801B5528->unkB8[2].half[1];
    func_80195D8C(dest);
}

void func_80195C18(void) {
    MATRIX *matrix;
    D_801B550C_Struct *unk5C;

    SetRotMatrix(&D_801B56B8[0].mtx);
    SetTransMatrix(&D_801B56B8[0].mtx);
    gte_ldv0(&D_801B5528->unk94);
    gte_rt();
    gte_mvlvtr();
    matrix = &D_801B550C->unk20.mtx;
    RotMatrix(&D_801B5528->unk8C, matrix);
    MulMatrix2(&D_801B56B8[0].mtx, matrix);
    SetRotMatrix(matrix);
    unk5C = D_801B550C;
    unk5C->unk40 = unk5C->unk44.word = unk5C->unk48 = D_801B5528->unkB8[0].word;
    unk5C->unk4C = D_801B5528->unkB8[1].ptr;
    func_80195D8C(NULL);
}

void func_80195CFC(void) {
    D_801B5528_Struct *src = D_801B5528;
    SVECTOR *rotation = &D_801B550C->unk90.sv;

    rotation->vx = src->unk8C.vx;
    rotation->vy = src->unk8C.vy;
    rotation->vz = 0;
    func_80193894(&src->unk94, rotation, src->unk8C.vz * 16, 0);
    D_801B550C->unk48 = 0;
    D_801B550C->unk44.word = 0;
    D_801B550C->unk40 = 0;
    D_801B550C->unk4C = D_801B5528->unkB8[1].ptr;
    func_80195D8C(NULL);
}

void func_80195D84(void) {
}

#ifdef NON_MATCHING
void func_80195D8C(s16 *arg0) {
    func_80195D8C_view *view = (func_80195D8C_view *)D_801B550C;
    func_80195D8C_mesh *mesh;
    func_80195D8C_mesh *mesh0;
    func_80195D8C_mesh *mesh1;
    func_80195D8C_vertex *out;
    D_801B5528_Struct *entry;
    SVECTOR *source;
    SVECTOR *from;
    SVECTOR *to;
    SVECTOR *cues;
    SVECTOR *result;
    SVECTOR vert;
    s16 *part;
    func_80195D8C_part *group;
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

    view->unk60 = (void *)D_801B5514->unk7C;
    view->unk50 = D_801B5528->unk8C.pad | 0xE1000200;
    view->unk54 = D_801B5528->unk94.pad;
    view->unk84 = D_801B5528->unkCC & FUNC_80191D54_MASK_2FFFFFF;
    view->unk8C = view->unk84 & D_801B5528_STRUCT_UNKCC_FLAG_2000000;
    view->unk5C = D_801B5510->unk4C;
    view->unk90 = D_801B5528->unkDE;
    view->unk94 = D_801B5528->unkB8[2].half[0];
    view->unk98 = (u16)D_801B5528->unk9E;
    mesh = (func_80195D8C_mesh *)D_801B5528->unkD8;
    view->unk68 = mesh;
    view->unk6C = GET_OFFSET(void, mesh, mesh->unk8);
    view->unk74 = GET_OFFSET(SVECTOR, mesh, mesh->unk14);
    view->unk78 = GET_OFFSET(SVECTOR, mesh, mesh->unk1C);
    view->unk7C = (func_80195D8C_vertex *)D_801B5514->unk74.word;
    view->unk80 = (SVECTOR *)&view->unk7C[mesh->unk18];
    view->unk88 = &view->unk80[mesh->unk20];
    if (view->unk4C != NULL) {
        part = view->unk4C;
        entry = func_801911DC(part[0]);
        mesh0 = (func_80195D8C_mesh *)func_801916FC(part[1]);
        mesh1 = (func_80195D8C_mesh *)func_801916FC(part[2]);
        view = (func_80195D8C_view *)D_801B550C;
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
        view = (func_80195D8C_view *)D_801B550C;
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
    view = (func_80195D8C_view *)D_801B550C;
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
        if (!(D_801B5528->unk4C & 0x2)) {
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
    if (D_801B5528->unkE1 != 0) {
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
        view = (func_80195D8C_view *)D_801B550C;
        group = view->unk6C;
        if (group->unk2 == -1) {
            break;
        }
        view->unk70 = group->unk2;
        view->unk6C = group + 1;
        type = group->unk0;
        view->unk58 = (u8 *)view->unk6C + D_801A1404[type] * view->unk70;
        if (D_801B5528->unk4C & 0x2) {
            type += 20;
        }
        if (D_801B5528->unk4C & 0x4) {
            type += 40;
        }
        D_801A1314[type]();
        view = (func_80195D8C_view *)D_801B550C;
        view->unk6C = view->unk58;
    }
    D_801B5514->unk7C = (s32)view->unk60;
}
#else
INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80195D8C);
#endif

void func_80196648(void) {
}

void func_80196650(void) {
}

void func_80196658(void) {
}

void func_80196660(void) {
}

void func_80196668(void) {
}

void func_80196670(void) {
}

void func_80196678(void) {
}

#ifdef NON_MATCHING
void func_80196680(void) {
    func_80195D8C_view *view;
    func_80195D8C_vertex *verts[3];
    func_80196680_record *record;
    func_80196680_prim *poly;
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

    func_8019726C(((func_80195D8C_view *)D_801B550C)->unk84);
    view = (func_80195D8C_view *)D_801B550C;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_80195D8C_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 3; i++) {
            verts[i] = GET_OFFSET(func_80195D8C_vertex, view->unk7C, record->unkC[i]);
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
        if ((flags >> 16) & FUNC_80195D8C_CLIP_MASK) {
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
        poly = (func_80196680_prim *)PSX_LINK_ADDR(poly) + 1;
    } while (record++, --count > 0);
    view->unk60 = poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80196680);
#endif

#ifdef NON_MATCHING
void func_80196844(void) {
    func_80195D8C_view *view;
    func_80195D8C_vertex *verts[3];
    s32 xy[3];
    func_80196844_record *record;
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

    func_8019726C(((func_80195D8C_view *)D_801B550C)->unk84);
    view = (func_80195D8C_view *)D_801B550C;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_80195D8C_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 3; i++) {
            verts[i] = GET_OFFSET(func_80195D8C_vertex, view->unk7C, record->unkA[i]);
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
        if ((flags >> 16) & FUNC_80195D8C_CLIP_MASK) {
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
INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80196844);
#endif

#ifdef NON_MATCHING
void func_80196A18(void) {
    func_80195D8C_view *view;
    func_80195D8C_vertex *verts[3];
    s32 xy[3];
    func_80196A18_record *record;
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

    func_8019726C(((func_80195D8C_view *)D_801B550C)->unk84);
    view = (func_80195D8C_view *)D_801B550C;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_80195D8C_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 3; i++) {
            verts[i] = GET_OFFSET(func_80195D8C_vertex, view->unk7C, record->unk12[i]);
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
        if ((flags >> 16) & FUNC_80195D8C_CLIP_MASK) {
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
INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80196A18);
#endif

void func_80196C0C(void) {
}

void func_80196C14(void) {
}

void func_80196C1C(void) {
}

void func_80196C24(void) {
}

void func_80196C2C(void) {
}

void func_80196C34(void) {
}

void func_80196C3C(void) {
}

#ifdef NON_MATCHING
void func_80196C44(void) {
    func_80195D8C_view *view;
    func_80195D8C_vertex *verts[4];
    s32 xy[4];
    func_80196C44_record *record;
    func_80196C44_prim *poly;
    u32 *ot;
    u32 *table;
    s32 bothSides;
    s32 count;
    s32 clip;
    s32 flags;
    s32 depth;
    u32 colour;
    s32 i;

    func_8019726C(((func_80195D8C_view *)D_801B550C)->unk84);
    view = (func_80195D8C_view *)D_801B550C;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_80195D8C_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 4; i++) {
            verts[i] = GET_OFFSET(func_80195D8C_vertex, view->unk7C, record->unk10[i]);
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
        if ((flags >> 16) & FUNC_80195D8C_CLIP_MASK) {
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
        poly = (func_80196C44_prim *)PSX_LINK_ADDR(poly) + 1;
    } while (record++, --count > 0);
    view->unk60 = poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80196C44);
#endif

#ifdef NON_MATCHING
void func_80196E24(void) {
    func_80195D8C_view *view;
    func_80195D8C_vertex *verts[4];
    func_80196E24_record *record;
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

    func_8019726C(((func_80195D8C_view *)D_801B550C)->unk84);
    view = (func_80195D8C_view *)D_801B550C;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_80195D8C_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 4; i++) {
            verts[i] = GET_OFFSET(func_80195D8C_vertex, view->unk7C, record->unkC[i]);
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
        if ((flags >> 16) & FUNC_80195D8C_CLIP_MASK) {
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
INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80196E24);
#endif

#ifdef NON_MATCHING
void func_80197008(void) {
    func_80195D8C_view *view;
    func_80195D8C_vertex *verts[4];
    func_80197008_record *record;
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

    func_8019726C(((func_80195D8C_view *)D_801B550C)->unk84);
    view = (func_80195D8C_view *)D_801B550C;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_80195D8C_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 4; i++) {
            verts[i] = GET_OFFSET(func_80195D8C_vertex, view->unk7C, record->unk18[i]);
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
        if ((flags >> 16) & FUNC_80195D8C_CLIP_MASK) {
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
INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80197008);
#endif

void func_80197234(void) {
}

void func_8019723C(void) {
}

void func_80197244(void) {
}

void func_8019724C(void) {
}

void func_80197254(void) {
}

void func_8019725C(void) {
}

void func_80197264(void) {
}

void func_8019726C(u32 arg0) {
    func_80197610_view *view = (func_80197610_view *)D_801B550C;
    func_80197610_view *vectorView; // reusing view for the last block swaps two registers and breaks the match

    view->unkC0[1].wordArray[0] = ONE;
    view->unkC0[1].wordArray[1] = ONE << 16;
    view->unkC0[1].wordArray[2] = 0;
    view->unkC0[1].wordArray[3] = ONE;
    view->unkC0[1].wordArray[4] = 0;
    SetLightMatrix(&view->unkC0[1].mtx);
    view = (func_80197610_view *)D_801B550C;
    view->unkC0[1].wordArray[0] = (arg0 & 0xFF) << 5;
    view->unkC0[1].wordArray[1] = (arg0 & 0xFF00) << 13;
    view->unkC0[1].wordArray[3] = ((arg0 >> 16) & 0xFF) << 5;
    SetColorMatrix(&view->unkC0[1].mtx);
    SetBackColor(0, 0, 0);
    vectorView = (func_80197610_view *)D_801B550C;
    vectorView->unkC0[1].wordArray[0] = (ONE << 16) | ONE;
    vectorView->unkC0[1].wordArray[1] = ONE;
    gte_ldv0(&vectorView->unkC0[1]);
}

void func_8019732C(void) {
}

void func_80197334(void) {
}

void func_8019733C(void) {
}

void func_80197344(void) {
}

void func_8019734C(void) {
}

void func_80197354(void) {
}

void func_8019735C(void) {
}

void func_80197364(void) {
}

void func_8019736C(void) {
}

void func_80197374(void) {
}

void func_8019737C(void) {
}

void func_80197384(void) {
}

void func_8019738C(void) {
}

void func_80197394(void) {
}

void func_8019739C(void) {
}

void func_801973A4(void) {
    D_801B6078_Struct *matrices = D_801B6078; // indexing the array directly swaps two registers and breaks the match

    SetRotMatrix(&matrices[D_801B5528->unkDE & D_801B5528_STRUCT_UNKDE_MASK_3].mtx);
}

void func_801973E0(void) {
    D_801B6078_Struct *src = D_801B6078;
    D_801B6078_Struct *dst;
    s32 i;

    // The match needs the index added in its own statement; &matrices[...] as in func_801973A4 reorders the loads.
    src += D_801B5528->unkDE & D_801B5528_STRUCT_UNKDE_MASK_3;
    dst = &D_801B550C->unkD0;
    /**
     * Copies the rotation a word at a time, without the translation. The match needs i to count bytes:
     * indexing an s32 array, in a union or through s32 pointers, makes gcc walk two pointers instead.
     */
    for (i = 0; i < FUNC_801973E0_SIZE; i += sizeof(s32)) {
        *(s32 *)&dst->bytes[i] = *(s32 *)&src->bytes[i];
    }
    D_801B550C->unkF0.vec.vx = D_801B550C->unkF0.vec.vy = D_801B550C->unkF0.vec.vz = D_801B5528->unkB8[0].word << 4;
    ScaleMatrix(&dst->mtx, &D_801B550C->unkF0.vec);
    SetRotMatrix(&dst->mtx);
}

void func_80197488(void) {
}

void func_80197490(void) {
}

void func_80197498(void) {
}

void func_801974A0(void) {
    func_80197610_view *view = (func_80197610_view *)D_801B550C;
    D_801B56B8_Struct *entry = func_801913B4(D_801B5528->unk9C);
    D_801B550C_Struct_Unk20 *unkC0 = &view->unkC0[0];
    // Using view here breaks the match: D_801B550C has to be read again after the call.
    MATRIX *matrix = &((func_80197610_view *)D_801B550C)->unkC0[1].mtx;

    unkC0->parts.unk10.vx = D_801B5528->unk8C.vx << 4;
    unkC0->parts.unk10.vy = D_801B5528->unk8C.vy << 4;
    unkC0->parts.unk10.vz = ONE;
    unkC0->parts.unk0.vx = 0x400;
    unkC0->parts.unk0.vy = 0;
    unkC0->parts.unk0.vz = D_801B5528->unk8C.vz;
    RotMatrix(&unkC0->parts.unk0, matrix);
    MulMatrix2(&entry->mtx, matrix);
    ScaleMatrix(matrix, &unkC0->parts.unk10);
    SetRotMatrix(matrix);
}

void func_8019755C(void) {
    D_801B550C_Struct *unk5C = D_801B550C;
    D_801B56B8_Struct *entry = func_801913B4(D_801B5528->unk9C);
    D_801B550C_Struct_Unk20 *unk20 = &unk5C->unk20;
    MATRIX *matrix;

    unk20->parts.unk10.vx = D_801B5528->unk8C.vx << 4;
    unk20->parts.unk10.vy = D_801B5528->unk8C.vx << 4;
    unk20->parts.unk10.vz = ONE;
    unk20->parts.unk0.vx = 0;
    unk20->parts.unk0.vy = D_801B5528->unk8C.vy;
    unk20->parts.unk0.vz = D_801B5528->unk8C.vz;
    matrix = func_80191440(&unk20->parts.unk0, 1);
    MulMatrix2(&entry->mtx, matrix);
    ScaleMatrix(matrix, &unk20->parts.unk10);
    SetRotMatrix(matrix);
}

void func_80197610(void) {
    func_80197610_view *view = (func_80197610_view *)D_801B550C;
    D_801B550C_Struct_Unk20 *unkC0 = &view->unkC0[0];
    MATRIX *matrix;
    // Holds the matrix pointer too: the match needs one variable for the scale values and the pointer.
    s32 value;

    value = D_801B5528->unk8C.vx << 4;
    unkC0->parts.unk10.vx = value;
    value = D_801B5528->unk8C.vy << 4;
    unkC0->parts.unk10.vy = value;
    unkC0->parts.unk10.vz = ONE;
    unkC0->parts.unk0.vx = 0;
    unkC0->parts.unk0.vy = 0;
    unkC0->parts.unk0.vz = D_801B5528->unk8C.vz;
    matrix = &view->unkC0[1].mtx;
    value = (s32)&D_801B6078[D_801B5528->unkDE & D_801B5528_STRUCT_UNKDE_MASK_3];
    RotMatrix(&unkC0->parts.unk0, matrix);
    MulMatrix2((MATRIX *)value, matrix);
    ScaleMatrix(matrix, &unkC0->parts.unk10);
    SetRotMatrix(matrix);
}

void func_801976C8(void) {
    D_801B5528_Struct_UnkD0 *entry;
    D_801B56B8_Struct *matrix;
    s32 value; // The match needs one variable for all of its values, the D_801A1418 index too.

    if (D_801B5510->unk45 == 0) {
        value = D_801B5528->unkCA;
        if (value >= 0) {
            D_801B5528->unkDC -= value;
            if (D_801B5528->unkDC <= 0) {
                entry = D_801B5528->unkD0;
                value = entry->unk0;
                D_801B5528->unkD8 = GET_OFFSET(s32, D_801B5528->unkE4, value);
                D_801B5528->unkDC += entry->unk4;
                value = entry->unk6;
                if (value != 0) {
                    if (value == 1) {
                        D_801B5528->unk1C = 0;
                        func_801910EC(D_801B5510->unk42);
                        D_801B550C->unk0--;
                        return;
                    }
                    if (value == 2) {
                        entry = D_801B5528->unkD4 - 1;
                    }
                }
                D_801B5528->unkD0 = entry + 1;
            }
        }
    }
    matrix = func_801913B4(D_801B5528->unk9C);
    SetRotMatrix(&matrix->mtx);
    SetTransMatrix(&matrix->mtx);
    gte_ldv0(&D_801B5528->unk94);
    gte_rt();
    gte_mvlvtr();
    value = D_801B5528->unk1E;
    D_801A1418[value]();
    D_801B550C->unk90.words.unk0 = D_801B5528->unkD8;
    D_801B550C->unk90.words.unk4 = D_801B5528->unk8C.pad;
    D_801B550C->unk90.words.unk8 = D_801B5528->unkCC;
    D_801B550C->unk90.words.unkC = D_801B5528->unk94.pad;
    func_801978A4();
}

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
} func_801978A4_corners;

void func_801978A4(void) {
    func_801978A4_corners *corners = (func_801978A4_corners *)((func_801978A4_view *)D_801B550C)->unkE0.corners;
    POLY_FT4 *poly = (POLY_FT4 *)D_801B5514->unk7C;
    func_801978A4_record *record;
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

    record = (func_801978A4_record *)D_801B550C->unk90.words.unk0;
    count = *(s32 *)record;
    record = (func_801978A4_record *)((s32 *)record + 1);
    corners->unk10.vz = corners->unk18.vz = corners->unk0.vz = corners->unk8.vz = 0;
    // The original's loop ends on 0, so a count below 0 wouldn't stop it either.
    for (; count != 0; count--) {
        value = record->unk10;
        if (value == 128) {
            colour = D_801B550C->unk90.words.unk8 | 0x2C000000;
        } else if (D_801B5528->unkDE & 0x8) {
            colour = D_801B550C->unk90.words.unk8 | 0x2C000000;
        } else {
            wide = value << 8;
            wide |= value;
            wide <<= 8;
            wide |= value;
            size = D_801B5528->unkCC;
            value = size & D_801B5528_STRUCT_UNKCC_FLAG_2000000;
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
        gte_stotz(&((func_801978A4_view *)D_801B550C)->unkE0.depths[0]);
        gte_ldv0(&corners->unk18);
        gte_rtps();
        gte_stsxy(&poly->x3);
        gte_stszotz(&((func_801978A4_view *)D_801B550C)->unkE0.depths[1]);
        sum = ((func_801978A4_view *)D_801B550C)->unkE0.depths[0] + ((func_801978A4_view *)D_801B550C)->unkE0.depths[1];
        value = sum / 2 >> 2;
        link_func_801A3F88(&D_801B5510->unk4C[value], poly);
        if (D_801B5528->unkDE & 0x4) {
            value = poly->tpage = D_801B550C->unk90.sv.vz;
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
    D_801B5514->unk7C = (s32)poly;
}

void func_80197C08(void) {
}

void func_80197C10(void) {
}

void func_80197C18(void) {
    s32 count = D_801B552C[1];
    D_801B5528_Struct_UnkB8_Struct *block;
    D_801B550C_Struct_Unk44 *record;

    block = func_80191604(count * sizeof(D_801B550C_Struct_Unk44) + sizeof(D_801B5528_Struct_UnkB8_Struct));
    D_801B5528->unkB8[0].structPtr = block;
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
    D_801B552C += 2;
}

void func_80197CC4(void) {
    D_801B5528_Struct *source;
    D_801B5528_Struct_UnkB8_Struct *block;
    D_801B550C_Struct_Unk44 *record;
    D_801B550C_Struct_Unk44_Words *words;
    s32 index; // The match needs this reused as the byte counter of the loop that clears words.
    s32 value; // The match needs one variable for both of the script's halfwords.
    s32 color;

    if (D_801B5510->unk4A & D_801B5510_STRUCT_UNK4A_FLAG_1000) {
        value = D_801B552C[1];
        source = func_801911DC(value);
        if (source == D_801B5514->unk90) {
            goto end; // Repeating the last statement here and returning breaks the match.
        }
        D_801B552C++;
    } else {
        source = D_801B5528;
    }
    block = source->unkB8[0].structPtr;
    index = block->unk2;
    block->unk2 = index + 1;
    index %= block->unk0;
    block->unk8 = source->unk18.bytes[0];
    // The match needs the byte offset added first; indexing unk10 adds the header size to the index instead.
    record = GET_OFFSET(D_801B5528_Struct_UnkB8_Struct, block, index * sizeof(D_801B550C_Struct_Unk44))->unk10;
    record->unk0 = 1;
    record->unk2 = 0;
    value = D_801B552C[1];
    record->unk4 = GET_OFFSET(s16, D_801B552C, value);
    D_801B550C->unk20.words.unk18 = 0;
    D_801B550C->unk20.words.unk1C = 0;
    // The match needs index to count bytes; indexing the words makes gcc count down by one instead of four.
    words = &record->unk10.wordArrays.unk10;
    for (index = 0; index < (s32)sizeof(*words); index += sizeof(s32)) {
        *(s32 *)&words->bytes[index] = 0;
    }
    record->unk10.words.unk4.words[0] = D_801B5528->unk94.vx << 8;
    record->unk10.words.unk4.words[1] = D_801B5528->unk94.vy << 8;
    record->unk10.words.unk4.words[2] = D_801B5528->unk94.vz << 8;
    record->unk40 = source->unk8C.pad;
    record->unk48 = source->unk94.pad;
    // The match needs unkCC read in its own statement, before the two stores.
    color = source->unkCC;
    record->unk3C.word = 0;
    record->unk37 = 1;
    record->unk38.word =
        color & (D_801B5528_STRUCT_UNKCC_FLAG_2000000 | D_801B5528_STRUCT_UNKCC_MASK_FFFFFF);
end:
    D_801B552C += 2;
}

void func_80197E7C(void) {
    D_801B5528_Struct_UnkB8_Struct *block;
    D_801B550C_Struct_Unk44 *record;
    D_801B5528_Struct_UnkD0 *entry;
    D_801B6078_Struct *matrices;
    // Holds two of the record's pointers and the matrix pointer too: the match needs one variable for all of them.
    s32 value;

    D_801B5510->unk3E = 0;
    D_801B550C->unk20.words.unk18 = 0;
    D_801B550C->unk20.words.unk1C = 0;
    D_801B550C->unk20.words.unk4 = D_801B5528->unkC8;
    D_801B550C->unk20.words.unk8 = D_801B5528->unkCA;
    D_801B550C->unk20.words.unk10 = func_801913B4(D_801B5528->unk9C);
    block = D_801B5528->unkB8[0].structPtr;
    record = block->unk10;
    D_801B550C->unk44.ptr = record;
    D_801B550C->unk20.words.unk0 = block->unk0;
    D_801B550C->unk20.words.unk14 = block->unk8;
    for (; D_801B550C->unk20.words.unk0 > 0; record++, D_801B550C->unk44.ptr = record, D_801B550C->unk20.words.unk0--) {
        D_801B550C->unk40 = 0;
        value = (s32)record->unk4;
        if (value != 0) {
            D_801B552C = (s16 *)value;
            if (D_801B5510->unk45 != 0) {
                value = (s32)record->unk30;
                if (value == 0) {
                    continue;
                }
                D_801A1444[record->unk37]();
            } else {
                value = record->unk2;
                if (value > 0) {
                    value -= D_801B550C->unk20.words.unk4;
                    record->unk2 = value;
                } else {
                // The match needs the goto; with a do-while gcc loads the address of D_801A1458 before the loop.
                loop:
                    value = *D_801B552C;
                    D_801B5510->unk4A = value;
                    // The match needs the mask in its own statement.
                    value &= D_801B5510_STRUCT_UNK4A_MASK_FF;
                    D_801A1458[value]();
                    if (D_801B5510->unk3E == 0) {
                        goto loop;
                    }
                    value = D_801B5510->unk3E - D_801B550C->unk20.words.unk4;
                    record->unk2 += value;
                    D_801B5510->unk3E = 0;
                    record->unk4 = D_801B552C;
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
                D_801A1444[record->unk37]();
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
                        value -= D_801B550C->unk20.words.unk8;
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
                value = (s32)&D_801B550C->unk20.words.unk10->mtx;
                SetRotMatrix((MATRIX *)value);
                SetTransMatrix((MATRIX *)value);
                gte_ldv0(&D_801B550C->unkA0.sv);
                gte_rt();
                gte_mvlvtr();
                value = record->unk10.unk0.words[0] >> 4;
                D_801B550C->unkA0.words[1] = D_801B550C->unkA0.words[3] = D_801B550C->unkA0.words[4] = 0;
                D_801B550C->unkA0.words[0] = D_801B550C->unkA0.words[2] = value;
                SetRotMatrix(&D_801B550C->unkA0.mtx);
                if (D_801B550C->unk40 != 0) {
                    // The match needs this local; without it gcc adds the element's offset to the symbol.
                    matrices = D_801B6078;
                    SetMulRotMatrix(&matrices[1].mtx);
                }
                D_801B550C->unk90.words.unk0 = record->unk30;
                D_801B550C->unk90.words.unk4 = record->unk40;
                D_801B550C->unk90.words.unk8 = record->unk38.word;
                D_801B550C->unk90.words.unkC = record->unk48;
                func_801978A4();
            }
        }
    }
}

void func_80198328(void) {
    D_801B550C_Struct_Unk44 *unk44;

    unk44 = D_801B550C->unk44.ptr;
    D_801B550C->unkA0.sv.vx = (unk44->unk10.words.unk4.words[0] >> 8) - D_801B550C->unk20.words.unk18;
    D_801B550C->unkA0.sv.vy = unk44->unk10.words.unk4.words[1] >> 8;
    D_801B550C->unkA0.sv.vz = (unk44->unk10.words.unk4.words[2] >> 8) - D_801B550C->unk20.words.unk1C;
}

void func_80198378(void) {
    D_801B550C_Struct_Unk44 *unk44 = D_801B550C->unk44.ptr;
    s32 angle = (unk44->unk10.words.unk4.words[2] >> 4) & 0xFFF;
    s32 radius = unk44->unk10.words.unk4.words[0] >> 4;
    s32 z = (rcos(angle) * radius) >> 16;
    s32 x = (rsin(angle) * radius) >> 16;

    D_801B550C->unkA0.sv.vx = unk44->unk42[0] + x - D_801B550C->unk20.words.unk18;
    D_801B550C->unkA0.sv.vy = unk44->unk42[1] + (unk44->unk10.words.unk4.words[1] >> 8);
    D_801B550C->unkA0.sv.vz = unk44->unk42[2] + z - D_801B550C->unk20.words.unk1C;
}

void func_8019843C(void) {
    D_801B550C_Struct_Unk44 *unk44 = D_801B550C->unk44.ptr;
    D_801B5528_Struct *entry = func_801911DC(D_801B5528->unkB0.parts.unk6);
    s32 angle = (unk44->unk10.words.unk4.words[1] >> 4) & 0xFFF;
    // Holds the z offset first and the radius later: the match needs one variable for both.
    s32 value = (rsin(angle) * entry->unk94.vz) >> 12;
    s32 x;
    s32 y;

    D_801B550C->unkA0.sv.vz = unk44->unk42[2] + value;
    value = rcos(angle) * entry->unk94.vz;
    angle = (unk44->unk10.words.unk4.words[2] >> 4) & 0xFFF;
    x = (value * entry->unk94.vx / entry->unk94.vz) >> 4;
    x = (rcos(angle) * x) >> 20;
    D_801B550C->unkA0.sv.vx = unk44->unk42[0] + x - D_801B550C->unk20.words.unk18;
    y = (value * entry->unk94.vy / entry->unk94.vz) >> 4;
    y = (rsin(angle) * y) >> 20;
    D_801B550C->unkA0.sv.vy = unk44->unk42[1] + y - D_801B550C->unk20.words.unk1C;
}

void func_801985F0(void) {
    D_801B550C_Struct_Unk44 *unk44;

    unk44 = D_801B550C->unk44.ptr;
    unk44->unk0 = 0;
    D_801B552C = NULL;
    D_801B5510->unk3E = D_801B550C->unk20.half[2];
    unk44->unk30 = NULL;
    unk44->unk8 = NULL;
}

void func_80198628(void) {
    D_801B5510->unk3E = (D_801B5510->unk4A >> 8) << 7;
    D_801B552C++;
}

void func_80198654(void) {

    D_801B552C = (s16 *)((u8 *)D_801B552C + D_801B552C[1]);
}

void func_80198674(void) {
    s32 value = D_801B5510->unk4A >> 8;
    D_801B550C_Struct_Unk44 *unk44 = D_801B550C->unk44.ptr;

    unk44->unk2 += func_80191674(value) << 7;
    D_801B552C++;
}

void func_801986D8(void) {
    s16 flags = D_801B5510->unk4A;
    D_801B550C_Struct_Unk44 *unk44 = D_801B550C->unk44.ptr;
    // Holds the flag bits first and each source value later: the match needs one variable for both.
    s32 value = flags & (D_801B5510_STRUCT_UNK4A_FLAG_100 | D_801B5510_STRUCT_UNK4A_FLAG_200);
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
        if (value == D_801B5510_STRUCT_UNK4A_FLAG_100) {
            dst = unk44->unk10.halfArrays.unk10.bytes;
        } else {
            dst = unk44->unk10.halfArrays.unk18.bytes;
        }
        size = sizeof(s16);
        shift = 0;
    }
    // The match needs the limit in a local.
    limit = size * FUNC_801986D8_COUNT;
    src = &D_801B552C[1];
    for (i = 0; i < limit; i += size) {
        if (flags < 0) {
            value = *src;
            if (value != D_801B552C_VALUE_7654) {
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
    D_801B552C = src;
}

void func_8019879C(void) {
    s16 flags = D_801B5510->unk4A;
    D_801B550C_Struct_Unk44 *unk44 = D_801B550C->unk44.ptr;
    s32 bits = flags & (D_801B5510_STRUCT_UNK4A_FLAG_100 | D_801B5510_STRUCT_UNK4A_FLAG_200);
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
        if (bits == D_801B5510_STRUCT_UNK4A_FLAG_100) {
            dst = unk44->unk10.halfArrays.unk10.bytes;
        } else {
            dst = unk44->unk10.halfArrays.unk18.bytes;
        }
        size = sizeof(s16);
        shift = 0;
    }
    // The match needs the limit in a local.
    limit = size * FUNC_8019879C_COUNT;
    src = &D_801B552C[1];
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
    D_801B552C = src;
}

void func_801988D4(void) {
    s32 i;
    s16 *src = &D_801B552C[1];
    u8 *dst = D_801B550C->unk44.ptr->unk10.unk0.bytes;
    s16 flags = D_801B5510->unk4A;
    s32 value;

    for (i = 0; i < 16; i += sizeof(s32)) {
        if (flags < 0) {
            value = *src;
            if (value != D_801B552C_VALUE_7654) {
                *(s32 *)&dst[i] += value << 8;
            }
            src++;
        }
        flags <<= 1;
    }
    D_801B552C = src;
}

void func_80198950(void) {
    D_801B550C_Struct_Unk44 *unk44 = D_801B550C->unk44.ptr;

    unk44->unk42[0] = 0;
    unk44->unk42[1] = 0;
    unk44->unk42[2] = 0;
    D_801A1444[unk44->unk37]();
    unk44->unk42[0] = D_801B550C->unkA0.sv.vx + D_801B550C->unk20.words.unk18;
    unk44->unk42[1] = D_801B550C->unkA0.sv.vy;
    unk44->unk42[2] = D_801B550C->unkA0.sv.vz + D_801B550C->unk20.words.unk1C;
    D_801B552C++;
}

void func_801989F8(void) {
    D_801B550C->unk44.ptr->unk37 = 2;
    D_801B552C++;
}

void func_80198A28(void) {
    D_801B550C->unk44.ptr->unk37 = 3;
    D_801B5528->unkB0.parts.unk6 = D_801B552C[1];
    D_801B552C += 2;
}

void func_80198A60(void) {
    s32 value = D_801B5510->unk4A;
    D_801B550C_Struct_Unk44 *unk44 = D_801B550C->unk44.ptr;
    D_801B5528_Struct_UnkD0 *record;
    s32 *table;
    // The match needs this local; without it gcc drops the mask.
    s32 low = (value & 0xFF) - 7;

    unk44->unk4A = low;
    // The match needs the pointer to pass through the local that holds the parameter and the offset.
    value = (s32)func_80191D04(value >> 8);
    record = (D_801B5528_Struct_UnkD0 *)value;
    // The match needs the table read before the stores.
    table = D_801B550C->unkF0.fields.unkC.wordPtr;
    unk44->unk8 = record;
    unk44->unkC = record;
    unk44->unk4C = table;
    value = record->unk0;
    unk44->unk30 = GET_OFFSET(s32, D_801B550C->unkF0.fields.unkC.wordPtr, value);
    unk44->unk34 = D_801B5528->unkCA;
    D_801B552C++;
}

void func_80198B00(void) {
    D_801B550C_Struct_Unk44 *unk44 = D_801B550C->unk44.ptr;
    s32 value;

    unk44->unk38.bytes[0] = D_801B5510->unk4A >> 8;
    // The match needs the cast and the local assigned twice; otherwise gcc makes the shift unsigned.
    value = (u16)D_801B552C[1];
    unk44->unk38.bytes[1] = value;
    value >>= 8;
    unk44->unk38.bytes[2] = value;
    D_801B552C += 2;
}

void func_80198B54(void) {
    D_801B550C_Struct_Unk44 *unk44 = D_801B550C->unk44.ptr;
    s32 value;

    unk44->unk3C.bytes[0] = D_801B5510->unk4A >> 8;
    // The match needs the cast and the local assigned twice; otherwise gcc makes the shift unsigned.
    value = (u16)D_801B552C[1];
    unk44->unk3C.bytes[1] = value;
    value >>= 8;
    unk44->unk3C.bytes[2] = value;
    D_801B552C += 2;
}

void func_80198BA8(void) {
    D_801B550C_Struct_Unk44 *unk44 = D_801B550C->unk44.ptr;
    // The match needs the cast; without it gcc loads the value sign-extended.
    D_801B5528_Struct *target = func_801911DC((u16)D_801B552C[1]);

    unk44->unk10.words.unk4.words[2] =
        func_80192730(unk44->unk10.words.unk4.words[0], unk44->unk10.words.unk4.words[2], target->unk94.vx << 8,
                      target->unk94.vz << 8)
        << 4;
    D_801B552C += 2;
}

void func_80198C20(void) {
    s32 value;

    value = func_80191674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801B552C[1] < value) {
        D_801B552C += 3;
    } else {
        // The offset is in bytes.
        value = D_801B552C[2];
        D_801B552C = (s16 *)((u8 *)D_801B552C + value);
    }
}

void func_80198C7C(void) {
    s32 value = D_801B5510->unk4A >> 8;
    D_801B550C_Struct_Unk44 *unk44 = D_801B550C->unk44.ptr;
    D_801B5528_Struct_UnkD0 *record;

    if (value & (D_801B5510_STRUCT_UNK4A_FLAG_8000 >> 8)) {
        value = func_801916CC(value & (D_801B5510_STRUCT_UNK4A_MASK_7F00 >> 8));
    }
    record = &unk44->unkC[value];
    unk44->unk8 = record;
    // The match needs the offset in the same local as the index.
    value = record->unk0;
    unk44->unk30 = GET_OFFSET(s32, unk44->unk4C, value);
    unk44->unk34 = record->unk4;
    D_801B552C++;
}

void func_80198D10(void) {
    D_801B550C->unk44.ptr->unk34 = 0x7F80;
    D_801B552C++;
}

void func_80198D38(void) {
    s16 *src = &func_801911DC(D_801B552C[1])->unk94.vx;
    s32 *dst = D_801B550C->unk44.ptr->unk10.words.unk4.words;
    s16 flags = D_801B5510->unk4A << 1;
    s32 i;

    // The match needs flags shifted in the loop header; at the end of the body it lands before the pointer steps.
    for (i = 0; i < FUNC_80198D38_COUNT; i++, flags <<= 1) {
        if (flags < 0 && src[i] != 0) {
            dst[i] += func_80191674(src[i]) << 8;
        }
    }
    D_801B552C += 2;
}

void func_80198E08(void) {
    s32 value = D_801B5510->unk4A >> 8;
    D_801B550C_Struct_Unk44 *unk44 = D_801B550C->unk44.ptr;

    func_801920B0(value);
    unk44->unk40 = D_801B550C->unkF0.fields.unkC.word;
    unk44->unk48 = func_80192128(value);
    D_801B552C++;
}

void func_80198E88(void) {
    D_801B550C_Struct_Unk44 *unk44 = D_801B550C->unk44.ptr;
    D_801B5528_Struct *target = func_801911DC(D_801B552C[1]);
    s16 flags = D_801B5510->unk4A;
    s16 *src = &target->unk94.vx;
    D_801B550C_Struct_Unk44_Words *dst;
    s32 i;

    if (flags & D_801B5510_STRUCT_UNK4A_FLAG_8000) {
        dst = &unk44->unk10.unk0;
        src = &target->unk8C.vx;
    } else {
        dst = &unk44->unk10.words.unk4;
        flags <<= 1;
    }
    // The match needs i to count bytes; indexing dst->words makes gcc walk two pointers.
    for (i = 0; i < FUNC_80198E88_SIZE; i += sizeof(s32)) {
        if (flags < 0) {
            *(s32 *)&dst->bytes[i] = *src << 8;
        }
        src++;
        flags <<= 1;
    }
    D_801B552C += 2;
}

void func_80198F48(void) {
    D_801B550C_Struct_Unk44 *unk44 = D_801B550C->unk44.ptr;
    D_801B5528_Struct *target = func_801911DC(D_801B552C[1]);
    s16 *dst = unk44->unk10.halves.unk12;
    s16 flags = D_801B5510->unk4A << 1;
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
    D_801B552C += 2;
}

void func_80198FDC(void) {
}

void func_80198FE4(void) {
    u8 *list; // The match needs the local; indexing D_801B55B8 directly changes the registers.

    D_801B550C->unk0 = 0;
    D_801B550C->unk4 = D_801B5514->unk7C;
    list = D_801B55B8;
    while (list[D_801B550C->unk0] != D_801B55B8_VALUE_FF) {
        D_801B5510->unk42 = list[D_801B550C->unk0];
        // The match needs the byte offset added first, here and for unk38; indexing swaps the operands.
        D_801B5528 = GET_OFFSET(D_801B5528_Struct, D_801B5514->unk90,
                                D_801B5510->unk42 * sizeof(D_801B5528_Struct));
        D_801B5510->unk4C = GET_OFFSET(u32, D_801B5510->unk38,
                                        (D_801B5528->unk48 & D_801B5528_STRUCT_UNK48_MASK_FFF) * sizeof(u32));
        if (D_801B5528->unk4C & D_801B5528_STRUCT_UNK4C_FLAG_1) {
            D_801B550C->unk4 = D_801B5514->unk7C;
            D_801B5514->unk7C = D_801B5514->unkD8.word | D_801B5514_STRUCT_UNK7C_FLAG_80000000;
            D_801A14B8[D_801B5528->unk1C]();
            D_801B5514->unkD8.word = D_801B5514->unk7C;
            D_801B5514->unk7C = D_801B550C->unk4;
        } else {
            D_801B5514->unk7C |= D_801B5514_STRUCT_UNK7C_FLAG_80000000;
            D_801A14B8[D_801B5528->unk1C]();
        }
        D_801B550C->unk0++;
    }
}

void func_8019919C(void) {
    D_801B552C++;
}

void func_801991B4(void) {

    D_801B552C = (s16 *)((u8 *)D_801B552C + D_801B552C[1]);
}

void func_801991D4(void) {
    s32 index = D_801B5528->unk44[D_801B5510->unk43]++;
    // The compiled code only matches the original with both values read before the store.
    s16 *next = D_801B552C + 2;
    s32 value = D_801B552C[1];

    D_801B5528->unk24[D_801B5510->unk43][index] = next;
    // The offset is in bytes.
    D_801B552C = (s16 *)((u8 *)D_801B552C + value);
}

void func_8019923C(void) {
    s32 index = --D_801B5528->unk44[D_801B5510->unk43];

    D_801B552C = D_801B5528->unk24[D_801B5510->unk43][index];
}

void func_80199298(void) {
    s32 value = D_801B552C[1];

    D_801B5528->unk20[D_801B5510->unk4A >> 14] = value;
    D_801B552C += 2;
}

void func_801992D8(void) {
    D_801B552C += 2;
}

void func_801992F0(void) {
    D_801B552C += 2;
}

void func_80199308(void) {
    // The compiled code only matches the original with both values read first.
    s32 index = D_801B552C[1];
    s32 value = D_801B552C[2];

    D_801B551C->unk14.bytes[index] = value;
    D_801B552C += 3;
}

void func_8019933C(void) {
    s32 value = --D_801B5528->unk20[D_801B5510->unk4A >> 14];

    if (value != 0) {
        // The offset is in bytes.
        value = D_801B552C[1];
        D_801B552C = (s16 *)((u8 *)D_801B552C + value);
    } else {
        D_801B552C += 2;
    }
}

void func_8019939C(void) {
    s32 index = D_801B552C[1]; // the compiled code only matches the original with the index read first

    if (--D_801B551C->unk14.bytes[index] != 0) {
        // The offset is in bytes.
        D_801B552C = (s16 *)((u8 *)D_801B552C + D_801B552C[2]);
    } else {
        D_801B552C += 3;
    }
}

void func_801993FC(void) {
    D_801B5528->unk12 = D_801B552C[1];
    D_801B552C += 2;
}

void func_80199420(void) {
    D_801B5528->unk12 = D_801B552C[1] + D_801B5528->unk18.bytes[3];
    D_801B552C += 2;
}

void func_8019944C(void) {
    s32 value;

    value = func_80191674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801B552C[1] < value) {
        D_801B552C += 3;
    } else {
        // The offset is in bytes.
        value = D_801B552C[2];
        D_801B552C = (s16 *)((u8 *)D_801B552C + value);
    }
}

void func_801994A8(void) {
}

void func_801994B0(void) {
}

void func_801994B8(void) {
    u16 value = D_801B5510->unk4A;

    if (value & D_801B5510_STRUCT_UNK4A_FLAG_8000) {
        D_801B5528->unk18.bytes[3] = D_801B5514->unkC0->slot;
    } else if (value & D_801B5510_STRUCT_UNK4A_FLAG_1000) {
        D_801B5528->unk18.bytes[3] = D_801B552C[1];
        D_801B552C++;
    } else {
        D_801B5528->unk18.bytes[3] = D_801B551C->unk48[0];
    }
    D_801B552C++;
}

void func_80199560(void) {
    D_801B552C++;
}

void func_80199578(void) {
    D_801B5524->unk6 = D_801B552C[1];
    D_801B552C += 2;
}

void func_801995A8(void) {
    D_801B5528->unk48 = D_801B552C[1];
    D_801B552C += 2;
}

void func_801995CC(void) {
}

void func_801995D4(void) {
    s32 count;

    func_80191188(D_801B552C[1]);
    count = D_801B552C[2]; // the compiled code only matches the original with the count read before the stores
    D_801B5528->unkB8[0].ptr = D_801B552C + 3;
    D_801B5528->unkB8[1].ptr = NULL;
    D_801B5528->unkB8[2].word = 0;
    D_801B5528->unkB8[3].word = 0;
    D_801B552C += count + 3;
}

void func_8019963C(void) {
    s32 count;

    func_80191188(D_801B552C[1]);
    count = D_801B552C[2]; // the compiled code only matches the original with the count read before the stores
    D_801B5528->unkB8[0].ptr = D_801B552C + 3;
    D_801B5528->unkB8[1].ptr = NULL;
    D_801B552C += count + 3;
}

void func_8019969C(void) {
}

void func_801996A4(void) {
}

void func_801996AC(void) {
    EffectAnim *anim = D_801B5514->unkCC;
    SubEntry *part = anim->parts;
    s32 count = anim->unk010;
    // The match needs one local for the byte searched for, the part's unk3 and the offset, and one for the part's
    // unk0 and unk2; with more, gcc picks other registers.
    s32 value = D_801B5528->unk18.bytes[3];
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
    switch (D_801B5510->unk4A >> 9) {
    case 4:
        if (D_800ED148.entities[D_801B5528->unk18.bytes[3]].flagsBackup & BATTLE_ENTITY_FLAG_BIT_13) {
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
    value = D_801B552C[1];
    D_801B552C = (s16 *)((u8 *)D_801B552C + value);
    return;

skip:
    D_801B552C += 2;
}

void func_801997EC(void) {
    EffectAnimSet *animSet = D_801B5514->unkC0;
    s32 value;
    u8 flags;

    // The match needs the goto: a return or a second copy of either ending compiles to other branches.
    switch (D_801B5510->unk4A >> 9) {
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
        value = D_801B5514->unkD0;
        if (value == D_801B5514->unkD1) {
            goto skip;
        }
        break;
    default:
        if (D_801B5514->unkD0 == 0) {
            goto skip;
        }
        break;
    }
    // The offset is in bytes.
    value = D_801B552C[1];
    D_801B552C = (s16 *)((u8 *)D_801B552C + value);
    return;

skip:
    D_801B552C += 2;
}

void func_801998E0(void) {
    s16 *p = D_801B552C;
    s32 value = p[1];

    p += 2;
    D_801B552C = p;
    value <<= 16;
    D_801B5514->unk74.ptr = D_801B5514->unk70 + value;
}

void func_80199910(void) {
    s32 unused[2]; // never used, but the match needs its stack space
    D_801B5510_Struct *entry;
    s32 value = (u16)D_801B552C[1]; // the low half must not be sign-extended
    s32 flags;
    u8 *base;

    // The match needs the cast; without it gcc loads the high half as signed.
    value |= (u16)D_801B552C[2] << 16;
    // The match needs D_801B5510 loaded into the same local here and below.
    entry = D_801B5510;
    flags = entry->unk4A;
    if (flags & D_801B5510_STRUCT_UNK4A_FLAG_8000) {
        base = (u8 *)D_801B4FA8[1];
        base += ((D_801B4FA8_Struct *)base)->unk1C;
    } else {
        base = D_801A0000; // the offset counts from here, though this overlay is loaded at 0x80190000
    }
    // The match needs the shifted bits stored back before the switch.
    flags = (flags & D_801B5510_STRUCT_UNK4A_MASK_7000) >> 12;
    switch (flags) {
    case 1:
        D_801B5514->unkB8 = GET_OFFSET(u8, base, value);
        break;
    case 2:
        D_801B5514->unkD4 = GET_OFFSET(u8, base, value);
        entry = D_801B5510;
        value = D_801B552C[3] << 7;
        D_801B5514->unkDC = value;
        D_801B5514->unkD8.ptr = D_801B5514->unkD4 + entry->unk40.bytes[1] * value;
        break;
    default:
        D_801B5514->unk70 = D_801B5514->unk74.ptr = GET_OFFSET(u8, base, value);
        break;
    }
    D_801B552C += 4;
}

void func_80199A10(void) {
    EffectAnim *anim = D_801B5514->unkCC;
    SubEntry *part = anim->parts;
    s32 count = (s8)anim->unk010; // The original reads this byte as signed, unlike the shared type.
    s32 value;
    s32 i;
    s32 j;
    u8 *list;

    // The match needs the gotos: with the calls inside the loops, gcc orders the branches differently. It also needs
    // the part loops to count down and step the pointer, as in the other effects' copies of this search.
    switch (D_801B5510->unk4A >> 12) {
    case 8:
        func_800C00D8(part, count);
        break;
    case 1:
        i = D_801B551C->unk17A;
        if (i != 0) {
            list = D_801B551C->unk174;
            // The list is walked from its last entry to its first.
            for (; i > 0; i--) {
                value = *(list + i - 1); // the match needs this form; list[i - 1] swaps the operands of the addition
                part = anim->parts;
                for (j = count; j > 0; j--, part++) {
                    if (value == part->half[0].unk0) {
                        goto foundListed;
                    }
                }
                continue;
            foundListed:
                func_800BFE1C(part);
            }
            break;
        }
        // An empty list is handled like the other values.
    default:
        value = D_801B5528->unk18.bytes[3];
        for (; count > 0; count--, part++) {
            if (value == part->half[0].unk0) {
                goto found;
            }
        }
        break;
    found:
        func_800BFE1C(part);
        break;
    }
    D_801B552C++;
}

void func_80199B58(void) {
}

void func_80199B60(s32 arg0, s32 arg1) {
    BattleEffectSlot *slot = &D_800EF2D0[arg0];
    s16 *entry = &D_801B551C->unk4E[arg0];
    s32 i;

    // The match needs both arrays walked by pointer in this order, and the entry read into an s32 first.
    for (i = 0; i < arg1; entry++, i++, slot++) {
        s32 value = *entry;

        if (!(value & D_801B551C_STRUCT_UNK4E_FLAG_4)) {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_80199BDC(void) {
    s32 side = 0;
    s32 first;
    s32 count;
    s32 mode;
    s32 value;
    BattleEffectSlot *slot;

    value = D_801B5514->unk90->unk18.bytes[3];
    if (value < FUNC_80199BDC_COUNT) {
        side = -1;
    }
    // The match needs the flag in the same local as the byte above.
    value = BATTLE_SLOT_FLAG_UNK04;
    mode = D_801B552C[1];
    switch (mode) {
    case 5:
        // The match needs this loop and the two below to count down and step the pointer.
        for (slot = D_800EF2D0, count = D_800EF2D0_COUNT; count > 0; count--, slot++) {
            slot->flags |= value;
        }
        break;
    case 4:
        func_80199B60(0, D_800EF2D0_COUNT);
        break;
    case 3:
        if (side == 0) {
            first = 0;
            count = FUNC_80199BDC_COUNT;
        } else {
            first = FUNC_80199BDC_COUNT;
            count = D_800EF2D0_COUNT - FUNC_80199BDC_COUNT;
        }
        for (slot = &D_800EF2D0[first]; count > 0; count--, slot++) {
            slot->flags |= value;
        }
        break;
    case 2:
        if (side == 0) {
            first = 0;
            count = FUNC_80199BDC_COUNT;
        } else {
            first = FUNC_80199BDC_COUNT;
            count = D_800EF2D0_COUNT - FUNC_80199BDC_COUNT;
        }
        func_80199B60(first, count);
        break;
    case 1:
        if (side != 0) {
            first = 0;
            count = FUNC_80199BDC_COUNT;
        } else {
            first = FUNC_80199BDC_COUNT;
            count = D_800EF2D0_COUNT - FUNC_80199BDC_COUNT;
        }
        for (slot = &D_800EF2D0[first]; count > 0; count--, slot++) {
            slot->flags |= value;
        }
        break;
    default:
        if (side != 0) {
            first = 0;
            count = FUNC_80199BDC_COUNT;
        } else {
            first = FUNC_80199BDC_COUNT;
            count = D_800EF2D0_COUNT - FUNC_80199BDC_COUNT;
        }
        func_80199B60(first, count);
        break;
    }
    D_801B552C += 2;
}

void func_80199D90(void) {
}

void func_80199D98(void) {
    func_80199D98_value value;
    s32 xy;
    u16 z;
    s32 targetXy;
    u16 targetZ;
    s32 id;
    func_80199D98_source source;
    D_801B5528_Struct *target;

    switch (D_801B5510->unk4A >> 12) {
    case 8:
        func_800BD594();
        break;
    case 1:
        value.file = D_801B4FA8[0];
        func_800C3BE0((u8 *)value.file + value.file->unk20);
        break;
    case 2:
        value.file = D_801B4FA8[0];
        id = ((u8 *)D_801B552C)[2];
        D_801B551C->unk168[id] =
            startVibration((u8 *)value.file + value.file->unk24, ((u8 *)D_801B552C)[3] + 1, 0x80);
        break;
    case 3:
        for (value.word = 0; value.word < D_801B551C_STRUCT_UNK168_COUNT; value.word++) {
            id = D_801B551C->unk168[value.word];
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
        if (!(D_801B5524->unk8.half[0] & D_801B5524_STRUCT_UNK8_FLAG_2000)) {
            source.entry = D_801B5528;
            value.vector = &D_800E3D70;
            // The match needs vx and vy copied as one word, here and below.
            xy = *(s32 *)&source.entry->unk94.vx;
            z = source.entry->unk94.vz;
            *(s32 *)&value.vector->vx = xy;
            value.vector->vz = z;
            D_800FA500 = source.entry->unk8C.vx;
            D_800F02A0 = source.entry->unk8C.vy;
            source.args = D_801B552C + 1;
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
    D_801B552C += 2;
}

void func_80199FFC(void) {
    // The match needs a pointer to the field, stepped separately; indexing drops the D_801B552C reload.
    s16 **dest = &D_801B5528->unkB8[0].ptr;

    dest += D_801B552C[1];
    *dest = D_801B552C + 3;
    D_801B552C += D_801B552C[2] + 3;
}

void func_8019A044(void) {
    s32 value = D_801B552C[1];

    if (value & FUNC_8019A044_FLAG_8000) {
        // The match needs the mask and the complement as separate steps on the same local.
        value &= FUNC_8019A044_MASK_7FFF;
        value = ~value;
        D_801B5524->unk8.half[0] &= value;
    } else {
        value &= FUNC_8019A044_MASK_7FFF;
        D_801B5524->unk8.half[0] |= value;
    }
    D_801B552C += 2;
}

void func_8019A0AC(void) {
    D_801B5528_Struct *temp = D_801B5528;
    s16 val96;
    s16 val98;

    D_801B552C++;
    D_800F02C0.unk0 = temp->unk94.vx;
    // The match needs both values read before either is stored.
    val96 = temp->unk94.vy;
    val98 = temp->unk94.vz;
    D_800F02C0.unk2 = val96;
    D_800F02C0.unk4 = val98;
}

void func_8019A0E8(void) {
    // The match needs one local for the opcode word, the index and the offsets into the table.
    u32 word;
    // The match needs one local for the file number and the script word read again at the end.
    s32 file;
    s32 entry;
    // The match needs the table offset in a local for both its first and its last use.
    s32 offset;
    u8 *dst;
    u8 *base;

    if (D_801B63F4 != 0) {
        D_801B5510->unk3E = D_801B5528->unkC8;
        return;
    }
    word = D_801B5510->unk4A;
    D_801B63F4 = 0xFF;
    if (word & D_801B5510_STRUCT_UNK4A_FLAG_8000) {
        word &= FUNC_8019A0E8_MASK_7FFF;
        file = word >> 9;
        dst = D_801B5514->unkB8;
        if (file & FUNC_8019A0E8_FLAG_20) {
            file &= FUNC_8019A0E8_MASK_1F;
            file += FUNC_8019A0E8_VALUE_363;
            // The match needs this goto; an else around the three lines at the end of the branches
            // makes gcc keep D_801B5514 in a register.
            goto load;
        }
    } else {
        file = word >> 9;
        entry = (u16)D_801B552C[1]; // the high byte must not be sign-extended
        word = entry & 0xFF;
        entry >>= 8;
        if (word == FUNC_8019A0E8_VALUE_FF) {
            dst = D_801B5514->unkB8;
        } else if (word & FUNC_8019A0E8_FLAG_80) {
            dst = (u8 *)D_801B4FA8[word & FUNC_8019A0E8_MASK_7F];
            entry <<= 12; // the match needs this as its own step
            dst += entry;
        } else {
            dst = (u8 *)D_801B4FA8[word];
            if ((entry & 0xFF) != FUNC_8019A0E8_VALUE_FF) {
                // The match needs each step of the lookup on its own.
                base = (u8 *)&D_801A1060;
                offset = D_801A1060.unk1C;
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
    file += D_801B5514->unkA2;
    D_801B4FA8[file] = (D_801B4FA8_Struct *)dst;
    file += D_801B5514->unkA0;
load:
    D_801B5514->unkB4 = (u16 *)dst;
    file &= 0xFFFF; // the match needs this as its own step
    func_8009B5C4(file, dst, 0, func_8019A2B0);
    file = (s16)D_801B5510->unk4A; // the sign bit is the flag tested above
    if (file > 0) {
        D_801B552C += 2;
    } else {
        D_801B552C++;
    }
}

static void func_8019A2B0(s32 arg0) {
    D_801B63F4 = 0;
}

void func_8019A2BC(void) {
    // The script holds a single byte at this position.
    D_801B5514->unkA2 = ((u8 *)D_801B552C)[2];
    D_801B552C += 2;
}

void func_8019A2EC(void) {
    if (D_801B63F5 == 0) {
        D_801B5510->unk3E = D_801B5528->unkC8;
    } else {
        func_800B2FF8(D_801B5514->unkB8, &D_801B63F5);
        D_801B552C++;
    }
}

void func_8019A35C(void) {
    if (D_801B63F4 == 0 && D_801B63F5 != 0) {
        D_801B552C++;
    } else {
        D_801B5510->unk3E = D_801B5528->unkC8;
    }
}

void func_8019A3BC(void) {
    // The match needs one local reused for the script word and then the index.
    s32 value = D_801B5510->unk4A;

    if (value & D_801B5510_STRUCT_UNK4A_FLAG_8000) {
        D_801B5510->unk45 = -1;
    }
    if (value & D_801B5510_STRUCT_UNK4A_FLAG_4000) {
        D_801B5510->unk45 = 0;
    }
    value = D_801B5510->unk44;
    D_801B5538[value] |= D_801B5538_FLAG_80;
    D_801B552C++;
}

void func_8019A434(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801B552C++;
}

void func_8019A458(void) {
    // The match needs these four reads made up front, in this order.
    s32 index = D_801B5528->unk18.bytes[3];
    BattleEffectSlot *slot = D_801B551C->unk60[index];
    s32 flags = D_801B552C[1];
    s32 value = D_801B551C->unk4E[index];

    switch (D_801B5510->unk4A >> 12) {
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
    D_801B552C += 2;
}

void func_8019A518(void) {
    BattleEffectSlot *slot = D_801B551C->unk60[D_801B5528->unk18.bytes[3]];
    s32 value = D_801B552C[1];

    if (D_801B5510->unk4A >> 9 ? slot->unk026 < value : slot->unk026 > value) {
        // The offset is in bytes.
        value = D_801B552C[2];
        D_801B552C = (s16 *)((u8 *)D_801B552C + value);
    } else {
        D_801B552C += 3;
    }
}

void func_8019A5B4(void) {
    BattleTint *tint = D_800EF738;
    // The match needs the count set once before the branch, and loops that count down and walk a pointer.
    s32 count = 4;

    if (D_801B5510->unk4A & D_801B5510_STRUCT_UNK4A_FLAG_8000) {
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
    D_801B552C++;
}

void func_8019A62C(void) {
    // The script holds a byte offset into the struct, and the value there is a byte or a halfword.
    u8 *dest = (u8 *)D_801B5528;
    s32 value;

    dest += D_801B552C[1];
    // The match needs the value in a local and the D_801B552C update in both branches.
    if (D_801B5510->unk4A >> 9 == 1) {
        value = D_801B552C[2];
        *(s16 *)dest = value;
        D_801B552C += 3;
    } else {
        value = D_801B552C[2];
        *dest = value;
        D_801B552C += 3;
    }
}

void func_8019A68C(void) {
    D_801B552C += 2;
}

void func_8019A6A4(void) {
    D_801B552C += 3;
}

void func_8019A6BC(void) {
    s32 flags = D_801B5510->unk4A;
    s32 value;
    func_8019A6BC_limit limit;

    /**
     * Bits 12 to 14 are an index into unk50, whose entries are four bytes, so shifting by 10 gives a byte offset.
     * The match needs this single shift; shifting by 12 and then indexing or scaling makes it unsigned.
     */
    value = (flags & D_801B5510_STRUCT_UNK4A_MASK_7000) >> 10;
    limit.entry = D_801B5528->unk50;
    limit.entry = GET_OFFSET(D_801B5528_Struct_Unk50, limit.entry, value);
    value = limit.entry->half.unk2;
    limit.ptr = D_801B552C;
    limit.word = limit.ptr[1];
    if (flags & D_801B5510_STRUCT_UNK4A_FLAG_8000) {
        limit.word = limit.word < value;
    } else {
        limit.word = value < limit.word;
    }
    if (limit.word) {
        D_801B552C += 3;
    } else {
        // The offset is in bytes.
        D_801B552C = (s16 *)((u8 *)D_801B552C + D_801B552C[2]);
    }
}

void func_8019A748(void) {
    s32 end = D_801B552C[1];
    s32 start = D_801B551C->unk38;
    s32 count = end - start;
    D_801B5528_Struct *entry;

    if (count > 0) {
        entry = &D_801B5514->unk90[start];
        // The match needs the loop to count down and walk a pointer.
        for (; count > 0; count--) {
            entry->unk0[0] = 0;
            entry++;
        }
        D_801B551C->unk38 = end;
    }
    D_801B552C += 2;
}

void func_8019A7BC(void) {
    EffectAnimSet *animSet;

    switch (D_801B5510->unk4A >> 12) {
    case 3:
        func_800D056C(0);
        D_801B552C++;
        break;
    case 2:
        func_800B8FE4(D_801B552C[1]);
        D_801B552C += 2;
        break;
    case 1:
        func_800B9048(D_801B552C[1]);
        D_801B552C += 2;
        break;
    default:
        animSet = D_801B5514->unkC0;
        animSet->unk00B = D_801B552C[1] + 1;
        animSet->unk009 = D_801B552C[2];
        D_801B552C += 3;
        break;
    }
}

void func_8019A8CC(void) {
    BattleEffectSlot *slot = D_801B551C->unk60[D_801B5528->unk18.bytes[3]];
    s32 parts = D_801B552C[1];

    if (D_801B5510->unk4A & D_801B5510_STRUCT_UNK4A_FLAG_8000) {
        // The match needs the inverted mask stored back into the local.
        parts = ~parts;
        slot->unk07C &= parts;
    } else {
        slot->unk07C |= parts;
    }
    D_801B552C += 2;
}

void func_8019A948(void) {
}

void func_8019A950(void) {
    if (g_battleConfig.battleSceneId == D_801B552C[1]) {
        D_801B552C = (s16 *)((u8 *)D_801B552C + D_801B552C[2]);
    } else {
        D_801B552C += 3;
    }
}

void func_8019A988(void) {
    if (D_800EF738[0].unk000 == D_801B552C[1]) {
        D_801B552C = (s16 *)((u8 *)D_801B552C + D_801B552C[2]);
    } else {
        D_801B552C += 3;
    }
}

#ifdef NON_MATCHING
void func_8019A9C0(void) {
    s16 *script = D_801B552C;
    D_801B551C_Struct *value = D_801B5510->unk0.unk10;
    s32 mask = script[1];

    switch (D_801B5510->unk4A >> 12) {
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
            D_801B5510->unk3E = D_801B5528->unkC8;
        } else {
            script += 2;
        }
        break;
    case 5:
        if (value->unk2 & mask) {
            script += 2;
        } else {
            D_801B5510->unk3E = D_801B5528->unkC8;
        }
        break;
    }
    D_801B552C = script;
}
#else
INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019A9C0);
#endif

static void func_8019AAD0(void) {
    s32 value = D_801B5528->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801B552C[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801B5510->unk4A >> 12) {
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
        D_801B5528->unk4A = value;
        break;
    default:
        value |= mask;
        D_801B5528->unk4A = value;
        break;
    jump:
        value = D_801B552C[2];
        D_801B552C = (s16 *)((u8 *)D_801B552C + value);
        return;
    skip:
        D_801B552C += 3;
        return;
    set_unk3E:
        D_801B5510->unk3E = D_801B5528->unkC8;
        return;
    }
    D_801B552C += 2;
}

void func_8019ABEC(void) {
    D_801B5528_Struct *target = func_801911DC(D_801B552C[1]);
    s32 bits = D_801B552C[2] & FUNC_8019ABEC_MASK_3FFF;

    bits &= target->unk4A;
    if (D_801B5510->unk4A & D_801B5510_STRUCT_UNK4A_FLAG_1000 ? bits != 0 : bits == 0) {
        D_801B5510->unk3E = D_801B5528->unkC8;
    } else {
        D_801B552C += 3;
    }
}

void func_8019AC98(void) {
    D_801B552C += 2;
}

void func_8019ACB0(void) {
    // The match needs both variables reused for an address and then a number, so both are integers.
    intrptr_t value = D_801B552C[1];
    intrptr_t limit = (intrptr_t)&D_801B5528->unk8C.vx;

    value += limit; // the script holds a byte offset from unk8C
    value = *(s16 *)value;
    limit = D_801B552C[2];
    if (limit >= value) {
        D_801B5510->unk3E = D_801B5528->unkC8;
    } else {
        D_801B552C += 3;
    }
}

void func_8019AD04(void) {
    // The match needs both variables reused for an address and then a number, so both are integers.
    intrptr_t value = D_801B552C[1];
    intrptr_t limit = (intrptr_t)&D_801B5528->unk8C.vx;

    value += limit; // the script holds a byte offset from unk8C
    value = *(s16 *)value;
    limit = D_801B552C[2];
    if (value >= limit) {
        D_801B5510->unk3E = D_801B5528->unkC8;
    } else {
        D_801B552C += 3;
    }
}

void func_8019AD58(void) {
    s32 offset = D_801B552C[1]; // the script holds a byte offset from unk8C
    u8 *other = (u8 *)func_801911DC(D_801B552C[2]);
    D_801B5528_Struct *entry = D_801B5528;
    // The match needs this variable reused for an address and then a number, so it is an integer.
    intrptr_t value = (intrptr_t)entry;

    other += offset;
    value += offset;
    value = ((D_801B5528_Struct *)value)->unk8C.vx;
    if (value >= ((D_801B5528_Struct *)other)->unk8C.vx) {
        D_801B5510->unk3E = entry->unkC8;
    } else {
        D_801B552C += 3;
    }
}

void func_8019ADE0(void) {
    u8 *base = (u8 *)D_801B5528;
    s16 *script = D_801B552C;
    s32 value = script[1]; // the match needs this local reused for both offsets and the value
    s32 max;

    base += value; // the script holds a byte offset from unk8C
    value = ((D_801B5528_Struct *)base)->unk8C.vx;
    max = script[3]; // the match needs this read before the first comparison
    if (value >= script[2] && value <= max) {
        // The offset is in bytes.
        value = script[4];
        D_801B552C = (s16 *)((u8 *)script + value);
    } else {
        D_801B552C += 5;
    }
}

void func_8019AE4C(void) {
    s32 mask = D_801B552C[1];

    if (D_801B5510->unk4A & D_801B5510_STRUCT_UNK4A_FLAG_8000) {
        mask = ~mask;
        D_801B5528->unk4C &= mask;
    }
    D_801B552C += 2;
    D_801B5528->unk4C |= mask;
}

void func_8019AEAC(void) {
}

void func_8019AEB4(void) {
    D_801B552C++;
}

void func_8019AECC(void) {
    BattleEffectSlot *slot;
    SVECTOR *dst;
    s16 *first;
    s16 *last;

    if (g_battleConfig.battleSceneId == FUNC_8019AECC_SCENE_63) {
        switch (D_801B5510->unk4A >> 12) {
        case 0:
            if (D_801B551C->unk48[0] == FUNC_8019AECC_INDEX) {
                D_801B647C = 0;
            } else {
                D_801B647C = 1;
                D_801B551C->unk40.parts.unk1 = 4;
                D_801B551C->unk48[3] = FUNC_8019AECC_INDEX;
                slot = &D_800EF2D0[FUNC_8019AECC_INDEX];
                // unk84 holds positions, never a pointer. The original uses vx and vy of the first one as an address,
                // which is NULL when both are 0.
                dst = PSX_NULLABLE(D_801B551C->unk84[0].svPtr);
                // The match needs this as its own statement; in one with the load, the offset is folded into the stores.
                dst += FUNC_8019AECC_INDEX;
                // The match needs a pointer for this store; with dst->vx, D_801B551C isn't loaded again below.
                first = &dst->vx;
                *first = slot->pos.vx;
                dst->vy = slot->pos.vy;
                // The match needs a pointer for this store too; with dst->vz, the two stores below swap places.
                last = &dst->vz;
                *last = slot->pos.vz;
                D_801B551C->unk4E[FUNC_8019AECC_INDEX] = slot->flags;
                D_801B551C->unk60[FUNC_8019AECC_INDEX] = slot;
            }
            break;
        case 1:
            if (D_801B647C != 0 && D_801B5528->unk18.bytes[3] == FUNC_8019AECC_INDEX) {
                // The offset is in bytes.
                D_801B552C = (s16 *)((u8 *)D_801B552C + D_801B552C[1]);
                return;
            }
            break;
        default:
            return;
        }
    }
    D_801B552C += 2;
}

void func_8019B004(void) {
    D_801B5528->unk18.bytes[0] = D_801B552C[1];
    D_801A12CC[D_801B5528->unk18.bytes[0]]();
    D_801B552C += 2;
}

void func_8019B078(void) {
    D_801B5528_Struct_Unk50 *ptr = D_801B5528->unk50;
    s32 value = 0; // the match needs this local reused for the cleared value and the table index
    s32 i;

    // The match needs the pointer walk; indexing the array makes gcc clear it backwards.
    for (i = 0; i < D_801B5528_STRUCT_UNK50_COUNT; i++) {
        ptr->word = value;
        ptr++;
    }
    value = D_801B5528->unk18.bytes[0];
    D_801A12CC[value]();
    func_80193D84();
    D_801B552C++;
}

void func_8019B0F8(void) {
    s16 flags = D_801B5510->unk4A;
    // The match needs the first table entry's index subtracted from the pointer, not from the index.
    u8 *ptr = &D_801A162C[flags & D_801B5510_STRUCT_UNK4A_MASK_1FF];
    // The match needs one local for the table byte, the byte offsets, the mode and the script values.
    s32 value = ptr[-FUNC_8019B0F8_OFFSET];
    func_8019B0F8_src src;
    u8 *dst;
    s32 shift;
    s32 size;
    s32 limit;
    s32 next;
    s32 i;

    D_801B550C->unkD0.words[5] = value;
    value = (value & FUNC_8019B0F8_MASK_F) * sizeof(D_801A163C_Struct);
    src.entry = GET_OFFSET(D_801A163C_Struct, D_801A163C, value);
    value = src.entry->unk0;
    shift = src.entry->unk1;
    size = src.entry->unk2;
    D_801B550C->unkD0.words[4] = src.entry->unk3;
    dst = (u8 *)D_801B5528 + value;
    src.ptr = &D_801B552C[1];
    limit = size * FUNC_8019B0F8_COUNT;
    value = D_801B550C->unkD0.words[5] >> 4;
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
            if (value != D_801B552C_VALUE_7654) {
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
            if (value != D_801B552C_VALUE_7654) {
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
    D_801B552C = src.ptr;
    value = D_801B550C->unkD0.words[4];
    if (value == 1) {
        D_801A12CC[D_801B5528->unk18.bytes[0]]();
        func_80193D84();
    }
    if (value == 2) {
        func_8019CA34();
    }
}

void func_8019B54C(void) {
    SVECTOR *pos = &D_801B551C->unk60[D_801B5528->unk18.bytes[3]]->pos;
    s32 value = D_801B552C[1];

    if (value != D_801B552C_VALUE_7654) {
        value += pos->vx;
        D_801B5528->unk50[3].word = value << 16;
    }
    value = D_801B552C[2];
    if (value != D_801B552C_VALUE_7654) {
        value += pos->vy;
        D_801B5528->unk50[4].word = value << 16;
    }
    value = D_801B552C[3];
    if (value != D_801B552C_VALUE_7654) {
        value += pos->vz;
        D_801B5528->unk50[5].word = value << 16;
    }
    D_801B5528->unk18.bytes[0] = 1;
    D_801A12CC[1]();
    D_801B552C += 4;
}

void func_8019B644(void) {
    D_801B5528_Struct *entry = D_801B5528;
    // The match needs a pointer to unkC; reading unkC, facing and unk10 from the slot changes the code.
    SVECTOR *angles = (SVECTOR *)&D_801B551C->unk60[entry->unk18.bytes[3]]->unkC;

    entry->unk50[0].word = angles->vx << 16;
    entry->unk50[1].word = angles->vy << 16;
    entry->unk50[2].word = angles->vz << 16;
    func_80193D84();
    D_801B552C++;
}

void func_8019B6C4(void) {
    // The match needs the array in its own local; indexing it through D_801B551C adds the offset of unk84 last.
    D_801B551C_Struct_Unk84 *base = D_801B551C->unk84;
    D_801B5528_Struct *entry = D_801B5528;
    SVECTOR *pos = &base[entry->unk18.bytes[3]].sv;

    entry->unk50[3].word = pos->vx << 16;
    entry->unk50[4].word = pos->vy << 16;
    entry->unk50[5].word = pos->vz << 16;
    D_801A12CC[entry->unk18.bytes[0]]();
    func_80193D84();
    D_801B552C++;
}

void func_8019B764(void) {
    s32 *ptr = D_801B5528->unk68.words;
    s32 i;

    // The match needs the pointer walk; indexing the array makes gcc clear it backwards.
    for (i = 0; i < D_801B5528_STRUCT_UNK68_COUNT; i++) {
        *ptr++ = 0;
    }
    func_8019CA34();
    D_801B552C++;
}

void func_8019B7B4(void) {
    D_801B5528_Struct *target = func_801911DC(D_801B552C[1]);
    s32 count = D_801B552C[2];
    D_801B5528_Struct *entry = D_801B5528;
    s32 delta; // the match needs one local reused for all three differences

    delta = target->unk50[3].word - entry->unk50[3].word;
    entry->unk68.words[3] = delta / count;
    delta = target->unk50[4].word - entry->unk50[4].word;
    entry->unk68.words[4] = delta / count;
    delta = target->unk50[5].word - entry->unk50[5].word;
    entry->unk68.words[5] = delta / count;
    D_801B552C += 3;
}

void func_8019B8C4(void) {
    D_801B5528_Struct *target = func_801911DC(D_801B5528->unk14);
    s32 count = D_801B552C[1];
    D_801B5528_Struct *entry = D_801B5528;
    s32 delta; // the match needs one local reused for all three differences

    delta = target->unk50[3].word - entry->unk50[3].word;
    entry->unk68.words[3] = delta / count;
    delta = target->unk50[4].word - entry->unk50[4].word;
    entry->unk68.words[4] = delta / count;
    delta = target->unk50[5].word - entry->unk50[5].word;
    entry->unk68.words[5] = delta / count;
    D_801B552C += 2;
}

void func_8019B9D4(void) {
    D_801B5528_Struct *entry = D_801B5528;
    BattleEffectSlot *slot = D_801B551C->unk60[entry->unk18.bytes[3]];
    s32 selector;

    slot->flags |= BATTLE_SLOT_FLAG_UNK1000;
    selector = (D_801B5510->unk4A >> 9) & 0xF;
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
        if (D_801B5510->unk4A & D_801B5510_STRUCT_UNK4A_FLAG_8000) {
            slot->unk024 = pos->vy;
        }
    }
    D_801B552C++;
}

void func_8019BA90(void) {
    s32 *ptr = &D_801B5528->unk50[0].word;
    s32 index = D_801B552C[1];
    s32 value;

    // The match needs the index added in its own statement, and the value read before the test.
    ptr += index;
    value = *ptr;
    if (index > 0) {
        *ptr = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
        if (index < D_801B5528_STRUCT_UNK50_COUNT) {
            if (index >= 3) {
                D_801A12CC[D_801B5528->unk18.bytes[0]]();
            } else {
                func_80193D84();
            }
        }
    }
    D_801B552C += 2;
}

void func_8019BB38(void) {
    s32 *ptr = &D_801B5528->unk50[0].word;
    s32 index = D_801B552C[1];
    s32 value;

    // The match needs the index added in its own statement, and the value read before the test.
    ptr += index;
    value = *ptr;
    if (index < 0) {
        *ptr = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
        if (index < D_801B5528_STRUCT_UNK50_COUNT) {
            if (index >= 3) {
                D_801A12CC[D_801B5528->unk18.bytes[0]]();
            } else {
                func_80193D84();
            }
        }
    }
    D_801B552C += 2;
}

void func_8019BBE0(void) {
    // The match needs a plain s32 pointer; a pointer to the union makes gcc load D_801B5528 only once.
    s32 *ptr = &D_801B5528->unk50[0].word;

    // The match needs the index added in its own statement, not inside the initializer.
    ptr += D_801B552C[1];
    *ptr = ~*ptr + 1; // written as a ones' complement plus one because -*ptr compiles to negu, not the original's nor and addiu
    D_801A12CC[D_801B5528->unk18.bytes[0]]();
    func_80193D84();
    D_801B552C += 2;
}

void func_8019BC74(void) {
}

void func_8019BC7C(void) {
    D_801B5528->unkB0.parts.unk0 = D_801B552C[1];
    D_801B5528->unk18.bytes[0] = 7;
    D_801A12CC[D_801B5528->unk18.bytes[0]]();
    D_801B552C += 2;
}

void func_8019BCF4(void) {
}

void func_8019BCFC(void) {
}

void func_8019BD04(void) {
    D_801B5528_Struct *temp = D_801B5528;

    temp->unk18.bytes[0] = 0;
    temp->unk50[3].word = temp->unk94.vx << 16;
    temp->unk50[4].word = temp->unk94.vy << 16;
    temp->unk50[5].word = temp->unk94.vz << 16;
    D_801B552C++;
}

void func_8019BD4C(void) {
    D_801B5528_Struct *from = func_801911DC(D_801B552C[1]);
    D_801B5528_Struct *to = func_801911DC(D_801B552C[2]);
    D_801B5528_Struct *entry;
    s32 value; // the match needs this local reused for the first coordinate and the table index
    s32 y;
    s32 z;

    D_801B5528->unk18.bytes[0] = from->unk18.bytes[0];
    value = from->unk50[3].word;
    y = from->unk50[4].word;
    z = from->unk50[5].word;
    entry = D_801B5528;
    entry->unk50[3].word = (to->unk50[3].word - value) / 2 + value;
    entry->unk50[4].word = (to->unk50[4].word - y) / 2 + y;
    entry->unk50[5].word = (to->unk50[5].word - z) / 2 + z;
    D_801B552C += 3;
    value = entry->unk18.bytes[0];
    D_801A12CC[value]();
}

void func_8019BE44(void) {
    s32 value = D_801B552C[2]; // the match needs this local reused for the script values and the table index
    D_801B5528_Struct *entry = func_801911DC(value);
    s32 *src;
    s32 *dst;
    s32 bit;
    s32 i;

    // The match needs the difference stored before the test; comparing directly loads the constant instead.
    value = D_801B5510->unk4A - FUNC_8019BE44_VALUE_61;
    if (value == 0) {
        src = &entry->unk50[0].word;
        dst = &D_801B5528->unk50[0].word;
    } else {
        src = entry->unk68.words;
        dst = D_801B5528->unk68.words;
    }
    bit = 1;
    value = D_801B552C[1];
    for (i = 0; i < D_801B5528_STRUCT_UNK50_COUNT; i++) {
        if (value & bit) {
            *dst = *src;
        }
        bit <<= 1;
        dst++;
        src++;
    }
    func_80193D84();
    value = D_801B5528->unk18.bytes[0];
    D_801A12CC[value]();
    D_801B552C += 3;
}

void func_8019BF40(void) {
    s32 value = D_801B552C[2]; // the match needs this local reused for both script values and the table index
    s16 *src = &func_801911DC(value)->unk8C.vx;
    D_801B5528_Struct_Unk50 *dst = D_801B5528->unk50;
    s32 bit = 1;
    s32 i;
    s32 j;

    value = D_801B552C[1];
    for (i = 0; i < FUNC_8019BF40_OUTER_COUNT; i++) {
        for (j = 0; j < FUNC_8019BF40_INNER_COUNT; j++) {
            if (value & bit) {
                dst->word = *src << 16;
            }
            bit <<= 1;
            dst++;
            src++;
        }
        src++; // skips the pad of the SVECTOR
    }
    func_80193D84();
    value = D_801B5528->unk18.bytes[0];
    D_801A12CC[value]();
    D_801B552C += 3;
}

void func_8019C024(void) {
}

void func_8019C02C(void) {
}

void func_8019C034(void) {
    s32 value = D_801B5528->unk18.bytes[3]; // the match needs this local reused for the slot index and the script value
    BattleEffectSlot *slot = D_801B551C->unk60[value];
    s32 size;
    s32 angle;
    s32 pos;

    func_80192794(&slot->unk060, D_801B552C[1], 4096, &slot->mtx);
    if (D_801B5510->unk4A & D_801B5510_STRUCT_UNK4A_FLAG_8000) {
        size = slot->unk026;
        value = D_801B552C[2];
        angle = D_801B552C[3] << 4;
        pos = (rcos(angle) * size) >> 4;
        pos = pos * value / 65536;
        pos += D_801B550C->unkF0.vec.vz;
        D_801B5528->unk50[5].word = pos << 16;
        pos = (rsin(angle) * size) >> 4;
        pos = pos * value / 65536;
        pos += D_801B550C->unkF0.vec.vx;
        D_801B5528->unk50[3].word = pos << 16;
        pos = D_801B550C->unkF0.vec.vy;
        D_801B5528->unk50[4].word = pos << 16;
        D_801B552C += 4;
    } else {
        D_801B5528->unk50[3].word = D_801B550C->unkF0.vec.vx << 16;
        D_801B5528->unk50[4].word = D_801B550C->unkF0.vec.vy << 16;
        D_801B5528->unk50[5].word = D_801B550C->unkF0.vec.vz << 16;
        D_801B552C += 2;
    }
    D_801A12CC[D_801B5528->unk18.bytes[0]]();
}

void func_8019C208(void) {
    s32 angle = D_801B552C[1];
    s32 x;
    s32 y;
    s32 z;
    s32 i;
    s32 value; // the match needs this local reused for the slot index and the flags
    s32 temp; // the match needs this local reused for the running x sum and the divisor

    y = 0;
    x = 0;
    for (i = 0, z = 0; i < D_801B551C->unk40.parts.unk1; i++) {
        BattleEffectSlot *slot;

        value = D_801B551C->unk48[i];
        slot = D_801B551C->unk60[value];
        func_80192794(&slot->unk060, angle, 4096, &slot->mtx);
        temp = x;
        x = temp + D_801B550C->unkF0.vec.vx;
        y += D_801B550C->unkF0.vec.vy;
        z += D_801B550C->unkF0.vec.vz;
    }
    value = D_801B5510->unk4A >> 9;
    temp = D_801B551C->unk40.parts.unk1;
    if (value & (D_801B5510_STRUCT_UNK4A_FLAG_1000 >> 9)) {
        x /= temp;
        D_801B5528->unk50[3].word = x << 16;
    }
    if (value & (D_801B5510_STRUCT_UNK4A_FLAG_2000 >> 9)) {
        y /= temp;
        D_801B5528->unk50[4].word = y << 16;
    }
    if (value & (D_801B5510_STRUCT_UNK4A_FLAG_4000 >> 9)) {
        z /= temp;
        D_801B5528->unk50[5].word = z << 16;
    }
    D_801A12CC[D_801B5528->unk18.bytes[0]]();
    D_801B552C += 2;
}

void func_8019C424(void) {
    s32 value = D_801B552C[1];

    D_801B5528->unk18.bytes[0] = value >> 8;
    D_801B5528->unkA0 = D_801B552C + 2;
    D_801B552C += (value & 0xF) + 2;
}

void func_8019C46C(void) {
    // The match needs the flags sign-extended when loaded but not on every pass, so an s32 and a cast.
    s32 flags = (s16)D_801B5510->unk4A;
    BattleEffectSlot *slot = D_801B551C->unk60[D_801B5528->unk18.bytes[3]];
    s32 size = slot->unk026;
    s32 above;
    s32 below;
    s32 value; // the match needs this local reused for the script value and the product
    u8 *dst;
    s32 i;

    if (flags & D_801B5510_STRUCT_UNK4A_FLAG_200) {
        func_80192794(&slot->unk060, 0, 4096, &slot->mtx);
        // unk036 is unsigned in the shared struct, but the original loads it sign-extended here.
        above = D_801B550C->unkF0.fields.unk4 - (s16)slot->unk036;
        below = slot->unk03C - D_801B550C->unkF0.fields.unk4;
        if (above < below) {
            above = below;
        }
        if (size < above) {
            size = above;
        }
    }
    value = D_801B552C[1];
    value = (value * size) << 8;
    dst = (u8 *)D_801B5528->unk50;
    /**
     * The match needs i to count bytes, with a signed limit; indexing the array makes gcc walk a pointer.
     * The address of each element is a byte address because of that, so the store casts it back to the
     * element's type.
     */
    for (i = 0; i < (s32)sizeof(D_801B5528->unk50); i += sizeof(D_801B5528_Struct_Unk50)) {
        if (flags & D_801B5510_STRUCT_UNK4A_FLAG_8000) {
            ((D_801B5528_Struct_Unk50 *)&dst[i])->word = value;
        }
        flags <<= 1;
    }
    D_801A12CC[D_801B5528->unk18.bytes[0]]();
    func_80193D84();
    D_801B552C += 2;
}

void func_8019C5BC(void) {
    // The match needs the flags sign-extended when loaded but not on every pass, so an s32 and a cast.
    s32 flags = (s16)D_801B5510->unk4A;
    // The tables hold byte offsets, and GET_OFFSET adds in the wrong order for the match.
    u8 *src = (u8 *)&func_801911DC(D_801B552C[1])->unk8C;
    u8 *dst = (u8 *)D_801B5528->unk50;
    s32 offset; // the match needs one local for both byte offsets
    s32 value;
    s32 i;

    for (i = 0; i < D_801B5528_STRUCT_UNK50_COUNT; i++) {
        if (flags & D_801B5510_STRUCT_UNK4A_FLAG_8000) {
            offset = D_801A1654[i];
            value = func_80191674(*(s16 *)&src[offset]) << 16;
            offset = D_801A164C[i];
            *(s32 *)&dst[offset] += value;
        }
        flags <<= 1;
    }
    D_801A12CC[D_801B5528->unk18.bytes[0]]();
    func_80193D84();
    D_801B552C += 2;
}

void func_8019C6E0(void) {
    s32 angle = func_80191674(4096);
    s32 radius = func_80191674(D_801B552C[2]) + D_801B552C[1];

    D_801B5528->unk50[5].word += (rcos(angle) * radius) << 4;
    radius = func_80191674(D_801B552C[4]) + D_801B552C[3];
    D_801B5528->unk50[3].word += (rsin(angle) * radius) << 4;
    D_801B552C += 5;
}

void func_8019C7C0(void) {
    D_801B5528_Struct_Unk50 *src = D_801B5528->unk50;
    s32 *dst = D_801B5528->unk68.parts.unk0;
    // The match needs an s32 with the flags in its high half; an s16 is sign-extended again on every pass.
    s32 flags = D_801B5510->unk4A << 16;
    s32 scale = D_801B552C[1];
    s32 divisor = D_801B552C[2];
    s32 value;
    s32 i;

    // The match needs i to count bytes, with a signed limit; indexing the arrays makes gcc walk two pointers.
    for (i = 0; i < (s32)sizeof(D_801B5528->unk50); i += sizeof(*src)) {
        if (flags < 0) {
            value = ((D_801B5528_Struct_Unk50 *)((u8 *)src + i))->half.unk2;
            *(s32 *)((u8 *)dst + i) = ((value * scale - (value << 8)) << 8) / divisor;
        }
        flags <<= 1;
    }
    D_801B552C += 3;
}

void func_8019C874(void) {
}

void func_8019C87C(void) {
    u16 bits = D_801B5510->unk4A & D_801B5510_STRUCT_UNK4A_FLAG_200; // the match needs the bit in a u16 first
    s32 fromScript = bits;
    s32 frames = D_801B552C[1];
    s32 divisor = frames * (frames + 1);
    D_801B5528_Struct *target;
    D_801B5528_Struct *src;
    s16 *dst;
    u16 flags;
    s32 value;
    s32 i;

    if (fromScript) { // the original leaves target unset here; the loop steps it but never reads through it
        D_801B552C += 2;
    } else {
        target = func_801911DC(D_801B552C[2]);
        D_801B552C += 3;
    }
    src = D_801B5528;
    dst = D_801B5528->unk68.parts.unk18;
    flags = D_801B5510->unk4A;
    for (i = 0; i < D_801B5528_STRUCT_UNK50_COUNT; i++, flags <<= 1) {
        if (flags & D_801B5510_STRUCT_UNK4A_FLAG_8000) {
            if (fromScript) {
                value = src->unk68.words[0] * frames;
                value = (*D_801B552C << 16) - value;
                value /= divisor;
                D_801B552C++;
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
        target = (D_801B5528_Struct *)((u8 *)target + sizeof(D_801B5528_Struct_Unk50));
        src = (D_801B5528_Struct *)((u8 *)src + sizeof(D_801B5528_Struct_Unk50));
    }
    func_8019CA34();
}

static void func_8019CA34(void) {
    s32 flags = 0;

    if (D_801B5528->unk68.parts.unk18[0] != 0) {
        flags |= D_801B5528_STRUCT_UNK1A_FLAG_1;
    }
    if (D_801B5528->unk68.parts.unk18[1] != 0) {
        flags |= D_801B5528_STRUCT_UNK1A_FLAG_1;
    }
    if (D_801B5528->unk68.parts.unk18[2] != 0) {
        flags |= D_801B5528_STRUCT_UNK1A_FLAG_1;
    }
    if (D_801B5528->unk68.parts.unk18[3] != 0) {
        flags |= D_801B5528_STRUCT_UNK1A_FLAG_8;
    }
    if (D_801B5528->unk68.parts.unk18[4] != 0) {
        flags |= D_801B5528_STRUCT_UNK1A_FLAG_8;
    }
    if (D_801B5528->unk68.parts.unk18[5] != 0) {
        flags |= D_801B5528_STRUCT_UNK1A_FLAG_8;
    }
    D_801B5528->unk18.bytes[2] = flags;
}

void func_8019CAB0(void) {
    s32 index = D_801B552C[1];
    s32 value;

    if (index == 0) {
        // The original also tests index 3, one past the end of unk0, so the last test reads unkC.
        for (index = 1; index < FUNC_8019CAB0_COUNT; index++) {
            if (D_801B5528->unk0[index] == 0) {
                // The match needs the goto; a break and a second test of index adds instructions.
                goto store;
            }
        }
    } else {
    store:
        // unk0 holds addresses as s32. The match needs the sum in a local, with the offset first.
        value = D_801B552C[2] + (s32)D_801B552C;
        D_801B5528->unk0[index] = PSX_KUSEG_AS(value, D_801B5528->unk0[D_801B5510->unk43]);
        D_801B550C->unkF0.fields.unk0.word = index;
        func_8019D198();
    }
    D_801B552C += 3;
}

void func_8019CB58(void) {
    s32 index = D_801B552C[1];
    s32 value;

    if (index == 0) {
        // The original also tests index 3, one past the end of unk0, so the last test reads unkC.
        for (index = 1; index < FUNC_8019CAB0_COUNT; index++) {
            if (D_801B5528->unk0[index] == 0) {
                // The match needs the goto; a break and a second test of index adds instructions.
                goto store;
            }
        }
    } else {
    store:
        // unk0 holds addresses as s32. The match needs the sum in a local, with the offset first.
        value = PSX_KUSEG(D_801B552C[2] + (s32)D_801B552C);
        D_801B5528->unk0[index] = value;
        D_801B550C->unkF0.fields.unk0.word = index;
        func_8019D198();
    }
    D_801B552C += 3;
}

void func_8019CC0C(void) {
    s32 index = D_801B5510->unk4A >> 14;

    if (index == 0) {
        D_801B5528->unk0[2] = 0;
        D_801B5528->unk0[1] = 0;
    } else {
        D_801B5528->unk0[index] = 0;
    }
    D_801B552C++;
}

void func_8019CC68(void) {
    s32 value = D_801B552C[1];

    D_801B552C++;
    D_801B5528->unk12 = value;
}

void func_8019CC8C(void) {
    D_801B5528_Struct *entry;
    D_801B5528_Struct *current;
    func_8019CC8C_saved saved;
    func_8019CC8C_dst dst;
    s32 *src;
    u8 *list;
    s32 value;
    s32 i;
    s32 index;

    list = D_801B5538;
    saved.word = D_801B551C->unk38 - 1;
    value = list[saved.word];
    if (value == D_801B5538_VALUE_FF) { // when this fails, the original still stores entry at the end, unset
        i = 0;
        // Both loops use goto because gcc loads 0xFF only once, before the loop, in a while (1) loop, and copies
        // the test of a while loop to its end.
    find:
        value = list[i];
        if (value != D_801B5538_VALUE_FF) {
            i++;
            goto find;
        }
        index = 0;
        entry = D_801B5514->unk90;
    search:
        if (entry->unk0[0] != 0) {
            entry++;
            index++;
            goto search;
        }
        list[i] = index;
        // unk0 holds addresses as s32. The match needs the offset read into the local before the address is added.
        value = D_801B552C[1];
        value += (s32)D_801B552C;
        entry->unk0[0] = PSX_KUSEG_AS(value, D_801B5528->unk0[D_801B5510->unk43]);
        D_801B551C->unk18++;
        func_80190FB4(index);
        entry->unk50[3].word = D_801B5528->unk50[3].word;
        entry->unk50[4].word = D_801B5528->unk50[4].word;
        entry->unk50[5].word = D_801B5528->unk50[5].word;
        entry->unk50[0].word = D_801B5528->unk50[0].word;
        entry->unk50[1].word = D_801B5528->unk50[1].word;
        entry->unk50[2].word = D_801B5528->unk50[2].word;
        entry->unk18.bytes[0] = D_801B5528->unk18.bytes[0];
        entry->unk48 = D_801B5528->unk48;
        entry->unk18.bytes[3] = D_801B5528->unk18.bytes[3];
        // The match needs i cleared before the pointers are set, and the pointer walks.
        i = 0;
        src = D_801B5528->unkB0.words;
        dst.words = entry->unkB0.words;
        for (; i < D_801B5528_STRUCT_UNKB0_COUNT; i++) {
            *dst.words++ = *src++;
        }
        current = D_801B5528;
        entry->unk14 = current->unk12;
        entry->unk16 = current->unk14;
        // The match needs the cast for an unsigned load; func_801A02F0 needs the field to be signed.
        dst.word = (u16)D_801B551C->unk0;
        D_801B551C->unk0 = dst.word + 1;
        entry->unk12 = dst.word;
        D_801B5528 = entry;
        saved.ptr = current;
        value = entry->unk18.bytes[0];
        D_801A12CC[value]();
        func_80193D84();
        D_801B5528 = saved.ptr;
    }
    D_801B550C->unkF0.fields.unkC.structPtr = entry;
    D_801B552C += 2;
}

void func_8019CE9C(void) {
    func_8019CC8C();
    D_801B550C->unkF0.fields.unkC.structPtr->unk12 = *D_801B552C++;
}

void func_8019CEDC(void) {
    s32 remaining = D_801B551C->unk40.parts.unk1;
    s32 i;

    // The match needs the separate countdown; comparing i with the count adds instructions.
    for (i = 0; remaining > 0; i++) {
        remaining--;
        func_8019CC8C();
        D_801B550C->unkF0.fields.unkC.structPtr->unk18.bytes[3] = D_801B551C->unk48[i];
        D_801B552C -= 2;
    }
    D_801B552C += 2;
}

void func_8019CF8C(void) {
    D_801B5528_Struct *current;
    D_801B5528_Struct *previous;

    func_8019CC8C();
    current = D_801B550C->unkF0.fields.unkC.structPtr;
    previous = current - 1;
    current->unk14 = previous->unk12;
    current->unk16 = previous->unk14;
}

void func_8019CFD4(void) {
    BattleEffectSlot *slot;
    func_8019CFD4_value value;
    s32 index;

    switch (D_801B5510->unk4A >> 12) {
    case 0:
        index = D_801B5528->unk18.bytes[3];
        slot = D_801B551C->unk60[index];
        value.ptr = slot->unk08C;
        if (value.ptr != NULL) {
            D_801B551C->unk174[0] = index;
            D_801B551C->unk17A = 1;
            // The match needs the byte offset divided as unsigned in its own statement; subtracting the slot pointers
            // divides as signed.
            slot = func_800B36E8(slot);
            value.ptr = D_800EF2D0;
            value.word = (u8 *)slot - (u8 *)value.ptr;
            value.word /= sizeof(BattleEffectSlot);
            D_801B5528->unk18.bytes[3] = value.word;
            D_801B551C->unk48[0] = value.word;
            D_801B551C->unk40.parts.unk1 = 1;
        } else {
            D_801B551C->unk17A = 0;
        }
        D_801B552C++;
        break;
    case 1:
        slot = D_801B551C->unk60[D_801B5528->unk18.bytes[3]];
        value.ptr = slot->unk08C;
        if (value.ptr != NULL) {
            // The match needs the loop to count down.
            for (value.word = D_801B551C->unk17A = D_801B551C->unk40.parts.unk1; value.word > 0; value.word--) {
                D_801B551C->unk174[value.word - 1] = D_801B551C->unk48[value.word - 1];
            }
            slot = func_800B36E8(slot);
            value.ptr = D_800EF2D0;
            value.word = (u8 *)slot - (u8 *)value.ptr;
            value.word /= sizeof(BattleEffectSlot);
            D_801B5528->unk18.bytes[3] = value.word;
            D_801B551C->unk48[0] = value.word;
            D_801B551C->unk40.parts.unk1 = 1;
        } else {
            D_801B551C->unk17A = 0;
        }
        D_801B552C++;
        break;
    }
}

static void func_8019D198(void) {
    s32 index = D_801B550C->unkF0.fields.unk0.word;

    D_801B5528->unkC[index] = 0;
    D_801B5528->unk44[index] = 0;
}

void func_8019D1C4(void) {
    D_801B5528->unk18.bytes[0] = D_801B552C[1];
    D_801B5528->unkB0.parts.unk0 = D_801B552C[2];
    D_801A12CC[D_801B5528->unk18.bytes[0]]();
    D_801B552C += 3;
}

void func_8019D244(void) {
    s32 value = D_801B552C[1]; // the match needs this local reused for the script value and the height difference
    s32 index;
    D_801B5528_Struct *target;

    D_801B5528->unk18.bytes[0] = value;
    index = D_801B552C[2];
    D_801B5528->unkB0.parts.unk0 = index;
    target = func_801911DC(index);
    if (value == FUNC_8019D244_VALUE_3) {
        D_801B5528->unk50[5].word =
            func_80192730(target->unk94.vx, target->unk94.vz, D_801B5528->unk94.vx, D_801B5528->unk94.vz) << 16;
        D_801B5528->unk50[3].word = D_801B550C->unkF0.fields.unkC.word << 16;
        value = D_801B5528->unk94.vy - target->unk94.vy;
        D_801B5528->unk50[4].word = value << 16;
    }
    D_801A12CC[D_801B5528->unk18.bytes[0]]();
    D_801B552C += 3;
}

void func_8019D34C(void) {
}

void func_8019D354(void) {
    func_80191D54(D_801B552C[1]);
    D_801B5528->unk1E = 1;
    D_801B552C += 2;
}

void func_8019D3A8(void) {
    func_8019D354();
    D_801B5528->unk1C = 0x16;
}

void func_8019D3D4(void) {
    func_8019D354();
    D_801B5528->unk1E = 2;
    D_801B5528->unkB8[0].word = *D_801B552C++;
}

void func_8019D41C(void) {
    func_8019D354();
    D_801B5528->unk1E = D_801B5510->unk4A >> 12;
}

void func_8019D454(void) {
    func_8019D354();
    D_801B5528->unk1E = 9;
}

void func_8019D480(void) {
    func_8019D354();
    D_801B5528->unk1C = 5;
}

void func_8019D4AC(void) {
    func_8019D354();
    D_801B5528->unk1C = 6;
}

void func_8019D4D8(void) {
    s32 mask = D_801B5510->unk4A >> 9;
    s32 value = D_801B5528->unkDE;

    // The match needs the result in a local; &= on the field gives other registers.
    value &= ~mask;
    D_801B5528->unkDE = value;
    D_801B552C++;
}

void func_8019D518(void) {
    s32 value = D_801B5510->unk4A >> 9;

    if (value & D_801B5528_STRUCT_UNKDE_MASK_3) {
        D_801B5528->unkDE = value;
    } else {
        D_801B5528->unkDE |= value;
    }
    D_801B552C++;
}

void func_8019D578(void) {
    s32 mask = D_801B5510->unk4A >> 9;
    s32 value = D_801B5528->unkDE;
    s16 *dest;

    // The match needs the result in a local, as in func_8019D4D8.
    value |= mask;
    D_801B5528->unkDE = value;
    // The match needs a pointer to the field; a direct store is moved after the D_801B552C update.
    dest = &D_801B5528->unkB8[2].half[0];
    *dest = D_801B552C[1];
    D_801B552C += 2;
}

void func_8019D5BC(void) {
    D_801B5528->unkCA |= D_801B5528_STRUCT_UNKCA_FLAG_8000;
    D_801B552C++;
}

void func_8019D5E4(void) {
    D_801B5528->unkCA &= ~D_801B5528_STRUCT_UNKCA_FLAG_8000;
    D_801B552C++;
}

void func_8019D60C(void) {
    func_801910EC(D_801B5510->unk42);
    D_801B552C++;
}

void func_8019D648(void) {
    func_801910EC(D_801B5510->unk42);
    D_801B552C++;
}

void func_8019D684(void) {
    func_8019114C(D_801B5510->unk42);
    D_801B552C++;
}

void func_8019D6C0(void) {
    D_801B5528->unkCA = D_801B552C[1];
    D_801B552C += 2;
}

void func_8019D6E4(void) {
}

void func_8019D6EC(void) {
}

void func_8019D6F4(void) {
}

void func_8019D6FC(void) {
    BattleEffectSlot *slot = D_801B551C->unk60[D_801B5528->unk18.bytes[3]];

    if (!(D_801B5510->unk4A & D_801B5510_STRUCT_UNK4A_FLAG_8000)) {
        slot->flags |= BATTLE_SLOT_FLAG_UNK20;
        D_801B5514->unk7C = func_800BC060(slot, D_801B5510->unk4C, 4, D_801B5514->unk7C);
    } else {
        slot->flags &= ~BATTLE_SLOT_FLAG_UNK20;
    }
    D_801B552C++;
}

void func_8019D7A8(void) {
    D_801B5528_Struct *source = func_801911DC(D_801B552C[1]);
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
    // The match needs a pointer to the field; a direct load is moved before the D_801B552C update.
    dest = &D_801B5528->unkCC;
    D_801B552C += 2;
    // The match needs the kept top byte in blue, as in func_8019D888.
    blue = *dest & D_801B5528_STRUCT_UNKCC_MASK_FF000000;
    *dest = color | blue;
}

void func_8019D888(void) {
    s32 color;
    s32 green;
    s32 blue;

    if (D_801B5510->unk4A & D_801B5510_STRUCT_UNK4A_FLAG_8000) {
        color = D_801B552C[1];
        D_801B552C += 2;
        green = color << 8;
        blue = color << 16;
    } else {
        color = D_801B552C[1];
        green = D_801B552C[2];
        blue = D_801B552C[3];
        D_801B552C += 4;
        green <<= 8;
        blue <<= 16;
    }
    color = color | green | blue;
    // The match needs the kept top byte in blue; a single expression gives other registers.
    blue = D_801B5528->unkCC & D_801B5528_STRUCT_UNKCC_MASK_FF000000;
    D_801B5528->unkCC = color | blue;
}

void func_8019D914(void) {
    D_801B5528_Struct *source = func_801911DC(D_801B552C[1]);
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
    // The match needs a pointer to the field; a direct load is moved before the D_801B552C update.
    dest = &D_801B5528->unkCC;
    D_801B552C += 2;
    // The match needs the kept top byte in blue, as in func_8019D888.
    blue = *dest & D_801B5528_STRUCT_UNKCC_MASK_FF000000;
    *dest = color | blue;
}

void func_8019DA38(void) {
    s32 color;
    s32 green;
    s32 blue;

    color = D_801B5528->unk8C.vx;
    if (color > 0xFF) {
        color = 0xFF;
    } else if (color < 0) {
        color = 0;
    }
    green = D_801B5528->unk8C.vy;
    if (green > 0xFF) {
        green = 0xFF;
    } else if (green < 0) {
        green = 0;
    }
    blue = D_801B5528->unk8C.vz;
    if (blue > 0xFF) {
        blue = 0xFF;
    } else if (blue < 0) {
        blue = 0;
    }
    green <<= 8;
    blue <<= 16;
    color = color | green | blue;
    // The match needs the kept top byte in blue, as in func_8019D888.
    blue = D_801B5528->unkCC & D_801B5528_STRUCT_UNKCC_MASK_FF000000;
    D_801B5528->unkCC = color | blue;
    D_801B552C++;
}

void func_8019DB14(void) {
    s32 value = D_801B5510->unk4A >> 9;

    if (value < 4) {
        value <<= 5;
        value |= D_801B5528->unk8C.pad & D_801B5528_STRUCT_UNK92_MASK_19F;
        D_801B5528->unk8C.pad = value;
        D_801B5528->unkCC |= D_801B5528_STRUCT_UNKCC_FLAG_2000000;
    } else {
        value = D_801B5528->unk8C.pad;
        // The match needs the 16-bit mask; ~0x60 is loaded into a register instead.
        value &= D_801B5528_STRUCT_UNK92_MASK_FF9F;
        value |= D_801B5528_STRUCT_UNK92_FLAG_20;
        D_801B5528->unkCC &= ~D_801B5528_STRUCT_UNKCC_FLAG_2000000;
        D_801B5528->unk8C.pad = value;
    }
    D_801B552C++;
}

void func_8019DBA8(void) {
    s32 value = D_801B552C[1];
    s32 high;

    D_801B552C += 2;
    // The match needs both parts split into locals; a single expression makes gcc load the value too late.
    high = (value & 0x1F0) << 2;
    value &= 0xF;
    D_801B5528->unk94.pad = D_801B551C->unk1C + value + high;
}

void func_8019DBF0(void) {
    s16 value = D_801B552C[1];
    // The match needs this second local; shifting value itself fills the delay slot of the first call differently.
    s32 bank = value;
    s32 position;
    s32 offset; // The match needs this reused for the top four bits of unk4A.
    s32 *copy;
    D_801B5528_Struct *source;

    func_80192044(value & 0xFF);
    D_801B550C->unkF0.fields.unk0.word = D_801B550C->unkF0.fields.unkC.word;
    // The match needs copy; indexing D_801B6478 directly loads its address too late.
    copy = D_801B6478;
    D_801B550C->unkF0.pointers.unk8 = (u16 *)&copy[(bank >> 8) * FUNC_8019DFBC_COUNT];
    position = D_801B552C[2];
    offset = position & 0xFF;
    // The match needs this line before the store to unkC; after it, position gets another register.
    D_801B550C->unkF0.pointers.unk0 += offset;
    D_801B550C->unkF0.pointers.unkC = position;
    D_801B550C->unkF0.pointers.unk8 += offset;
    offset = D_801B5510->unk4A >> 12;
    switch (offset) {
    case 1:
        D_801B550C->unkF0.pointers.unk4 = D_801B552C[3];
        source = func_801911DC(D_801B552C[4]);
        func_80192200(source->unk8C.vx, source->unk8C.vy, source->unk8C.vz);
        D_801B552C += 5;
        break;
    case 2:
        D_801B550C->unkF0.pointers.unk4 = D_801B552C[3];
        func_80192200(D_801B5528->unk8C.vx, D_801B5528->unk8C.vy, D_801B5528->unk8C.vz);
        D_801B552C += 4;
        break;
    default:
        D_801B550C->unkF0.pointers.unk4 = 256;
        func_80192200(D_801B5528->unk8C.vx, D_801B5528->unk8C.vy, D_801B5528->unk8C.vz);
        D_801B552C += 3;
        break;
    }
}

void func_8019DD68(void) {
}

void func_8019DD70(void) {
}

void func_8019DD78(void) {
    // The four bytes of the colour are read as one word.
    u32 color = *(u32 *)&D_800E3D10;
    SVECTOR *offset;
    s32 channel;
    s32 red;
    s32 green;
    s32 blue;
    u32 *dest;

    if (D_801B5510->unk4A >> 9) {
        offset = &D_801B5528->unk8C;
    } else {
        offset = &D_801B5528->unk94;
    }
    // The match needs channel shared by all three colours; separate expressions give other registers.
    channel = color & 0xFF;
    red = channel - 0x80;
    // The match needs the cast; without it this is a logical shift.
    channel = (s32)(color & 0xFF00) >> 8;
    green = channel - 0x80;
    channel = (color >> 16) & 0xFF;
    blue = channel - 0x80;
    D_801B550C->unkF0.fields.unk0.word = offset->vx + red;
    D_801B550C->unkF0.fields.unk4 = offset->vy + green;
    D_801B550C->unkF0.fields.unk8 = offset->vz + blue;
    func_80192660();
    // The match needs a pointer to the field; a direct store is moved after the D_801B552C update.
    dest = &D_801B551C->unk60[D_801B5528->unk18.bytes[3]]->unk028.word;
    *dest = D_801B550C->unkF0.fields.unkC.word;
    D_801B552C++;
}

void func_8019DE60(void) {
    BattleTint *tint;
    s32 level;
    s32 color;
    s32 count;

    D_801B550C->unkF0.fields.unk0.word = D_801B5528->unk94.vx;
    D_801B550C->unkF0.fields.unk4 = D_801B5528->unk94.vy;
    D_801B550C->unkF0.fields.unk8 = D_801B5528->unk94.vz;
    func_80192660();
    color = D_801B550C->unkF0.fields.unkC.word;
    level = D_801B5528->unk8C.vx << 4;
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
    D_801B552C++;
}

void func_8019DF28(s32 arg0, s32 *arg1, s16 *arg2) {
    // The match needs these two sums done on integers; indexing arg2 swaps the operands of the add.
    D_801B5528->unkB8[0].ptr = (s16 *)(D_801B552C[1] * sizeof(s16) + (intrptr_t)arg2);
    D_801B5528->unkB8[1].ptr = (s16 *)(D_801B552C[2] * sizeof(s16) + (intrptr_t)arg2);
    // The match needs arg2 reused here; indexing D_801B6478 directly gives other registers.
    arg2 = (s16 *)D_801B6478;
    D_801B5528->unkB8[2].ptr = &arg2[D_801B552C[3]];
    D_801B5528->unkB8[3].word = D_801B552C[4];
    func_80191188(29);
    D_801B552C += 5;
}

void func_8019DFB4(void) {
}

void func_8019DFBC(s32 arg0, s32 *arg1, s32 *arg2) {
    s16 *operands = D_801B552C;
    s32 *copy = D_801B6478;
    s32 i;

    arg1 += operands[1] * FUNC_8019DFBC_COUNT;
    arg2 += operands[2] * FUNC_8019DFBC_COUNT;
    copy += operands[1] * FUNC_8019DFBC_COUNT;
    // The match needs all three pointers walked; indexing them changes the registers.
    for (i = 0; i < FUNC_8019DFBC_COUNT; i++) {
        s32 value = *arg2++;

        *copy = value;
        *arg1++ = value;
        copy++;
    }
    D_801B552C += 3;
}

void func_8019E028(void) {
    if (D_801B63F4 == 0) {
        s32 value = D_801B5510->unk4A; // The match needs this reused for the rectangle's index.

        if (value & D_801B5510_STRUCT_UNK4A_FLAG_8000) {
            value = D_801B552C[1];
            // The match needs the byte offset added first; indexing unk98 swaps the operands.
            func_800BB024(GET_OFFSET(RECT, D_801B5514->unk98, value * sizeof(RECT)), D_801B5514->unkB4);
            D_801B552C += 2;
        } else if (value & D_801B5510_STRUCT_UNK4A_FLAG_4000) {
            value = D_801B552C[1];
            func_800BB024(GET_OFFSET(RECT, D_801B5514->unk98, value * sizeof(RECT)),
                          // The match needs the pointer added first; GET_OFFSET swaps the operands.
                          (u16 *)((u8 *)D_801B4FA8[D_801B552C[2] & 0x7F] + (D_801B552C[3] << 12)));
            D_801B552C += 4;
        } else if (value & D_801B5510_STRUCT_UNK4A_FLAG_2000) {
            // The rectangle is stored in the script itself.
            func_800BB024((RECT *)&D_801B552C[1], D_801B5514->unkB4);
            D_801B552C += 5;
        } else {
            func_8019E5D8();
        }
    } else {
        D_801B5510->unk3E = D_801B5528->unkC8;
    }
}

static void func_8019E174(s32 arg0) {
    func_8019E664(arg0);
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019E194);

void func_8019E204(void) {
    D_801B552C += 4;
}

void func_8019E21C(void) {
    D_801B552C += 3;
}

void func_8019E234(void) {
    func_801919C4_arg0 *work;
    func_800BB368_out **vertices; // the match needs the store through a pointer

    if (D_801B5520->unk30 == 0) {
        D_801B550C->unkD0.sv.vx = D_801B552C[1];
        D_801B550C->unkD0.sv.vy = D_801B552C[2];
        D_801B550C->unkD0.sv.vz = D_801B552C[3];
        D_801B550C->unkD0.sv.pad = D_801B552C[4];
        work = D_801B5514->unk74.blockPtr;
        work->unk0 = NULL;
        work->unk4 = 0;
        work->unk0 = D_801B5514->unk74.blockPtr->unkEC;
        work->unk8 = D_801B5514->unk74.blockPtr->unk10EC;
        work->unkC = sizeof(func_801919C4_arg0);
        D_801B5528->unkB8[3].word = sizeof(func_801919C4_arg0);
        func_80191604(work->unkC);
        vertices = &work->unk10.unk04;
        *vertices = D_801B5514->unk74.structPtr;
        func_80191758(work, &D_801B5528->unk94, &D_801B5528->unk8C);
    }
    D_801B552C += 5;
}

void func_8019E340(void) {
    s32 value; // The match needs this reused for the color byte and the block size.
    s32 temp; // The match needs one local for both the kept flag and the block size; separate ones swap registers.

    if (D_801B5510->unk4A & D_801B5510_STRUCT_UNK4A_FLAG_1000) {
        // The word holds a packed color and only its red byte is wanted, so it needs the cast.
        value = ((CVECTOR *)&D_800EF7E8)->r;
        value = (80 - value) * 2 / 3;
        D_801B552C++;
        value = 127 - value;
        temp = D_801B5528->unkCC & D_801B5528_STRUCT_UNKCC_FLAG_2000000;
        D_801B5528->unkCC = value | temp | FUNC_8019E340_VALUE_808000;
        return;
    }
    if (D_801B5520->unk30 == 0) {
        func_801919C4_arg0 *block;
        func_800BB368_out **out;

        D_801B550C->unkD0.sv.vx = D_801B552C[1];
        D_801B550C->unkD0.sv.vy = D_801B552C[2];
        D_801B550C->unkD0.sv.vz = D_801B552C[3];
        D_801B550C->unkD0.sv.pad = D_801B552C[4];
        block = D_801B5514->unk74.blockPtr;
        block->unk0 = NULL;
        block->unk4 = 0;
        block->unk0 = D_801B5514->unk74.blockPtr->unkEC;
        block->unk8 = D_801B5514->unk74.blockPtr->unk10EC;
        value = block->unkC = sizeof(func_801919C4_arg0);
        D_801B5528->unkB8[3].word = value;
        temp = block->unkC;
        func_80191604(temp);
        // unk74 now points just past the block, at the memory for the transformed points.
        // The match needs a pointer to the field; a direct store is moved past later loads.
        out = &block->unk10.unk04;
        *out = D_801B5514->unk74.structPtr;
        func_801919C4(block, &D_801B5528->unk94, &D_801B5528->unk8C);
    }
    D_801B552C += 5;
}

void func_8019E4D8(void) {
    s32 value = D_801B552C[1];

    if (value != -1) {
        func_801920B0(value);
        D_801B5528->unk8C.pad = D_801B550C->unkF0.fields.unkC.word;
        D_801B5528->unk9E = D_801B550C->unkF0.fields.unk8;
        D_801B5528->unk94.pad = func_80192128(value);
    } else {
        D_801B5528->unk8C.pad = 0;
        D_801B5528->unk94.pad = 0;
        D_801B5528->unk9E = 0;
    }
    D_801B552C += 2;
}

void func_8019E580(void) {
    D_801B5528->unk8C.pad = D_801B552C[1];
    D_801B5528->unk94.pad = D_801B552C[2];
    D_801B552C += 3;
}

void func_8019E5B0(void) {
}

void func_8019E5B8(void) {
}

void func_8019E5C0(void) {
}

void func_8019E5C8(void) {
}

void func_8019E5D0(void) {
}

static s32 func_8019E5D8(void) {
    s32 result;

    func_80191F80(D_801B552C[1]);
    result = func_80191E8C(D_801B550C->unkF0.fields.unk0.rectPtr, D_801B550C->unkF0.fields.unkC.halfPtr);
    if (result == 0) {
        D_801B552C += 2;
    } else {
        D_801B5510->unk3E = D_801B5528->unkC8;
    }
    return result;
}

static s32 func_8019E664(s32 arg0) {
    if (D_801B63F4 == 0) {
        func_80192044(D_801B552C[1]);
        arg0 = func_80191E8C(D_801B550C->unkF0.fields.unk0.rectPtr, D_801B550C->unkF0.fields.unkC.halfPtr);
        if (arg0 == 0) {
            D_801B552C += 2;
        } else {
            D_801B5510->unk3E = D_801B5528->unkC8;
        }
    } else {
        D_801B5510->unk3E = D_801B5528->unkC8;
    }
    return arg0;
}

void func_8019E704(void) {
    D_801B56B8_Struct *matrix = func_80191324();
    s32 *src;
    s32 *dst;
    s16 *cell;

    RotMatrix(&D_801B5528->unk94, &matrix->mtx);
    // The match needs both translations copied through pointers.
    src = D_801B56B8[0].mtx.t;
    dst = matrix->mtx.t;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    MulMatrix2(&D_801B56B8[0].mtx, &matrix->mtx);
    // matrix is one of the slots 1 to 63 of D_801B56B8, so matrix[2] is another slot of that array.
    // For slots 62 and 63 the original writes past its end. The match needs the store made through
    // a pointer; assigning the element directly lets gcc load D_801B552C before the store.
    cell = &matrix[2].mtx.m[1][1];
    *cell = 0;
    D_801B552C += 2;
}

void func_8019E788(void) {
    D_801B56B8_Struct *matrix = func_80191324();
    s32 *last;
    s16 *cell;

    SetRotMatrix(&D_801B56B8[0].mtx);
    SetTransMatrix(&D_801B56B8[0].mtx);
    RotTrans(&D_801B5528->unk94, (VECTOR *)matrix->mtx.t, &D_801B550C->unkF0.fields.unk0.word);
    matrix->words[0] = D_801B56B8[0].words[0];
    matrix->words[1] = D_801B56B8[0].words[1];
    matrix->words[2] = D_801B56B8[0].words[2];
    matrix->words[3] = D_801B56B8[0].words[3];
    // The match needs these two stores made through pointers; assigning the fields directly lets gcc
    // load D_801B5514 and D_801B552C before the stores.
    last = &matrix->words[4];
    *last = D_801B56B8[0].words[4];
    cell = &matrix->parts.unk12;
    *cell = D_801B5514->unk2;
    D_801B552C += 2;
}

void func_8019E85C(void) {
    D_801B56B8_Struct *matrix = func_80191324();
    // The match needs this read in its own statement, before D_801B5528 is loaded.
    s32 mode = D_801B5510->unk4A >> 12;
    s32 *z;
    s16 *cell;

    MulMatrix0(&D_801B56B8[0].mtx, func_80191440(&D_801B5528->unk8C, mode), &matrix->mtx);
    matrix->mtx.t[0] = D_801B5528->unk94.vx;
    matrix->mtx.t[1] = D_801B5528->unk94.vy;
    // The match needs these two stores made through pointers; assigning the fields directly lets gcc
    // load D_801B5514 and D_801B552C before the stores.
    z = &matrix->mtx.t[2];
    *z = D_801B5528->unk94.vz;
    cell = &matrix->parts.unk12;
    *cell = D_801B5514->unk2;
    D_801B552C += 2;
}

void func_8019E914(void) {
    D_801B56B8_Struct *matrix = func_80191324();
    s16 *cell;

    SetRotMatrix(&D_801B56B8[0].mtx);
    SetTransMatrix(&D_801B56B8[0].mtx);
    RotTrans(&D_801B5528->unk94, (VECTOR *)matrix->mtx.t, &D_801B550C->unkF0.fields.unk0.word);
    MulMatrix0(&D_801B56B8[0].mtx, func_80191440(&D_801B5528->unk8C, D_801B5510->unk4A >> 12), &matrix->mtx);
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801B552C before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801B552C += 2;
}

void func_8019E9C8(void) {
    D_801B56B8_Struct *matrix = func_80191324();
    D_801B56B8_Struct *entry = func_801913B4(D_801B552C[2]);
    D_801B56B8_Struct *base = D_801B56B8; // the match needs the address in a local
    s32 *dst;
    s16 *cell;

    RotMatrix(&D_801B5528->unk8C, &matrix->mtx);
    MulMatrix(&matrix->mtx, &base->mtx);
    MulMatrix(&matrix->mtx, &entry->mtx);
    // The match needs the translation written through a pointer.
    dst = matrix->mtx.t;
    dst[0] = D_801B5528->unk94.vx;
    dst[1] = D_801B5528->unk94.vy;
    dst[2] = D_801B5528->unk94.vz;
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801B552C before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801B552C += 3;
}

void func_8019EA9C(void) {
    D_801B56B8_Struct *matrix = func_80191324();
    // The match needs this read in its own statement, before D_801B5528 is loaded.
    s32 mode = D_801B5510->unk4A >> 12;
    // The rotation is copied a word at a time, which a plain MATRIX has no fields for.
    D_801B56B8_Struct *rotation = (D_801B56B8_Struct *)func_80191440(&D_801B5528->unk8C, mode);
    s32 *dst;
    s16 *cell;

    matrix->words[0] = rotation->words[0];
    matrix->words[1] = rotation->words[1];
    matrix->words[2] = rotation->words[2];
    matrix->words[3] = rotation->words[3];
    // The match needs these three stores made through pointers; assigning the fields directly lets gcc
    // load D_801B5528, D_801B5514 and D_801B552C before the stores.
    dst = &matrix->words[4];
    *dst = rotation->words[4];
    matrix->mtx.t[0] = D_801B5528->unk94.vx;
    matrix->mtx.t[1] = D_801B5528->unk94.vy;
    dst = &matrix->mtx.t[2];
    *dst = D_801B5528->unk94.vz;
    cell = &matrix->parts.unk12;
    *cell = D_801B5514->unk2;
    D_801B552C += 2;
}

void func_8019EB7C(void) {
    D_801B56B8_Struct *matrix = func_80191324();
    s16 *cell;

    SetRotMatrix(&D_801B56B8[0].mtx);
    SetTransMatrix(&D_801B56B8[0].mtx);
    RotTrans(&D_801B5528->unk94, (VECTOR *)matrix->mtx.t, &D_801B550C->unkF0.fields.unk0.word);
    RotMatrix(&D_801B5528->unk8C, &matrix->mtx);
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801B552C before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801B552C += 2;
}

void func_8019EC0C(void) {
    D_801B552C += 2;
}

void func_8019EC24(void) {
    s32 index = D_801B552C[1];
    D_801B5528_Struct *target = func_801911DC(index);
    D_801B56B8_Struct *matrix = func_80191324();
    func_8019EC24_saved saved;
    MATRIX *parent;
    MATRIX *local;

    // func_80191324 works on the entry D_801B5528 points at, so it is switched to target and back.
    saved.ptr = D_801B5528;
    D_801B5528 = target;
    if (index == 0) {
        parent = &D_801B56B8[0].mtx;
    } else {
        parent = &func_80191324()->mtx;
    }
    D_801B5528 = saved.ptr;
    saved.word = D_801B552C[2];
    local = &matrix->mtx;
    if (saved.word != 0) {
        // The script holds a byte offset into the entry. GET_OFFSET adds the operands in the wrong order for the match.
        local = (MATRIX *)((u8 *)D_801B5528 + saved.word);
    }
    CompMatrix(parent, local, &matrix->mtx);
    if (D_801B5510->unk4A & D_801B5510_STRUCT_UNK4A_FLAG_8000) {
        matrix->parts.unk12 = D_801B5514->unk2;
    } else {
        matrix->parts.unk12 = 0;
    }
    D_801B552C += 3;
}

void func_8019ED1C(void) {
    D_801B5528_Struct *target = func_801911DC(D_801B552C[1]);
    D_801B5528_Struct *entry = D_801B5528;
    s16 *cell;
    s32 offset;
    MATRIX *src;
    MATRIX *dst;

    // func_80191324 works on the entry D_801B5528 points at, so it is switched to target and back.
    D_801B5528 = target;
    // The match needs both offsets read through a pointer; indexing D_801B552C directly lets gcc read
    // them before the stores to D_801B5528.
    cell = &D_801B552C[2];
    offset = *cell;
    if (offset == 0) {
        src = &func_80191324()->mtx;
    } else {
        src = (MATRIX *)((u8 *)target + offset); // the script holds a byte offset into the entry
    }
    D_801B5528 = entry;
    cell = &D_801B552C[3];
    offset = *cell;
    if (offset == 0) {
        dst = &func_80191324()->mtx;
    } else {
        dst = (MATRIX *)((u8 *)entry + offset);
    }
    func_801915C0(dst, src);
    D_801B552C += 4;
}

void func_8019EDD8(void) {
    s32 value = D_801B552C[1];

    D_801B552C += 2;
    D_801B5528->unk9C = value;
}

void func_8019EDFC(void) {
    D_801B5528_Struct *from;
    D_801B5528_Struct *to;
    D_801B56B8_Struct *matrix;
    s16 *cell;

    if (D_801B552C[1] == 0) {
        from = D_801B5528;
    } else {
        from = func_801911DC(D_801B552C[1]);
    }
    if (D_801B552C[2] == 0) {
        to = D_801B5528;
    } else {
        to = func_801911DC(D_801B552C[2]);
    }
    matrix = func_80191324();
    func_80192C84(&from->unk94, &to->unk94, &matrix->mtx);
    if (D_801B5510->unk4A & D_801B5510_STRUCT_UNK4A_FLAG_1000) {
        matrix->mtx.t[0] = to->unk94.vx;
        matrix->mtx.t[1] = to->unk94.vy;
        matrix->mtx.t[2] = to->unk94.vz;
    } else {
        matrix->mtx.t[0] = from->unk94.vx;
        matrix->mtx.t[1] = from->unk94.vy;
        matrix->mtx.t[2] = from->unk94.vz;
    }
    CompMatrix(&D_801B56B8[0].mtx, &matrix->mtx, &matrix->mtx);
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801B552C before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801B552C += 3;
}

void func_8019EF40(void) {
    MATRIX *base = &D_801B5678.mtx;
    MATRIX *local = &D_801B550C->unk20.mtx;
    D_801B56B8_Struct *result = D_801B60F8;
    VECTOR *vec;

    result += D_801B552C[1];
    RotMatrix(&D_801B5528->unk8C, local);
    // The match needs these three calls wrapped in a do { } while (0).
    do {
        MulMatrix0(base, local, &result->mtx);
        SetRotMatrix(base);
        SetTransMatrix(base);
    } while (0);
    vec = (VECTOR *)result->mtx.t;
    RotTrans(&D_801B5528->unk94, vec, &D_801B550C->unkF0.vec.vx);
    // The match needs unk12 reached through vec, so the distance between the two is taken from the struct.
    *(s16 *)((u8 *)vec + (u32)&((D_801B56B8_Struct *)0)->parts.unk12 - (u32)((D_801B56B8_Struct *)0)->mtx.t) = 0;
    D_801B552C += 2;
}

void func_8019F01C(void) {
    D_801B56B8_Struct *matrix = func_80191324();
    D_801B56B8_Struct *base = D_801B60F8;
    s16 *cell;

    // The match needs the index added in its own statement; indexing the array
    // directly makes gcc load the index before the address.
    base += D_801B552C[1];
    SetRotMatrix(&base->mtx);
    SetTransMatrix(&base->mtx);
    RotTrans(&D_801B5528->unk94, (VECTOR *)matrix->mtx.t, &D_801B550C->unkF0.fields.unk0.word);
    MulMatrix0(&base->mtx, func_80191440(&D_801B5528->unk8C, D_801B5510->unk4A >> 12), &matrix->mtx);
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801B552C before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801B552C += 3;
}

void func_8019F0E8(void) {
}

void func_8019F0F0(void) {
}

void func_8019F0F8(void) {
}

void func_8019F100(void) {
    s32 x = D_801B552C[1];
    s32 y = D_801B552C[2];
    s32 z = D_801B552C[3];
    s32 baseX = D_801B5668.vx;
    s32 baseY = D_801B5668.vy;
    s32 baseZ;
    D_801B5528_Struct *entry = D_801B5528;

    // The match needs the first two D_801B5668 fields read before the first store and vz after it.
    entry->unk50[0].word = (x - baseX) << 16;
    baseZ = D_801B5668.vz;
    entry->unk50[1].word = (y - baseY) << 16;
    entry->unk50[2].word = (z - baseZ) << 16;
    func_80193D84();
    D_801B552C += 4;
}

#ifdef NON_MATCHING
void func_8019F188(void) {
    D_801B5528_Struct *entry = D_801B5528;
    D_801B5528_Struct *parent;
    // gte_ldtr copies whole registers, so the halfwords are widened here first.
    s32 x;
    s32 y;
    s32 z;

    D_801B5528 = func_801911DC(D_801B552C[1]);
    parent = func_801911DC(D_801B5528->unk9C);
    SetRotMatrix(func_80191440(&parent->unk8C, D_801B552C[2]));
    x = parent->unk94.vx;
    y = parent->unk94.vy;
    z = parent->unk94.vz;
    gte_ldtr(x, y, z);
    RotTrans(&D_801B5528->unk94, &D_801B550C->unkF0.vec, &D_801B550C->unkF0.vec.pad);
    entry->unk50[3].word = D_801B550C->unkF0.vec.vx << 16;
    D_801B5528 = entry;
    entry->unk50[4].word = D_801B550C->unkF0.vec.vy << 16;
    entry->unk50[5].word = D_801B550C->unkF0.vec.vz << 16;
    D_801A12CC[entry->unk18.bytes[0]]();
    D_801B552C += 3;
}
#else
INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019F188);
#endif

void func_8019F2A4(void) {
    D_801B5528_Struct *target;
    BattleEffectSlot *slot;
    struct EffectAttachment *attach;
    func_8019F2A4_parent parent;
    D_801B56B8_Struct *matrix;
    s16 *cell;
    s32 offset;
    s32 joint;
    s32 length;
    s32 scale;
    s32 value; // the match needs this local reused for the top bits of unk4A and the table index

    if (D_801B5510->unk4A & D_801B5510_STRUCT_UNK4A_FLAG_400) {
        slot = D_801B551C->unk60[D_801B5528->unk18.bytes[3]];
        attach = &slot->unk060;
        parent.mtx = &slot->mtx;
    } else {
        target = func_801911DC(D_801B552C[1]);
        parent.block = target->unkB8[1].unkBCPtr;
        if (parent.block == NULL) {
            goto skip; // Putting the code at skip here and returning breaks the match.
        }
        attach = (struct EffectAttachment *)&parent.block->unk10; // the block ends before unk00C, which isn't read here
        parent.mtx = NULL;
    }
    if (D_801B5510->unk4A & D_801B5510_STRUCT_UNK4A_FLAG_800) {
        offset = D_801B552C[2];
        // The match needs this read through a pointer; indexing D_801B552C lets gcc move it after the update.
        cell = &D_801B552C[3];
        length = *cell;
        D_801B552C += 4;
        joint = offset & 0xFF;
        offset = (u16)offset >> 8;
        scale = length << 4;
    } else {
        offset = 0;
        scale = 4096;
        joint = D_801B5528->unk8C.vx;
        D_801B552C += 2;
    }
    if (parent.mtx == NULL) {
        parent.view = &((func_8019F2A4_view *)D_801B550C)->unk60;
        // The match needs the same local for this source and the matrix written below, which is why it is cast.
        matrix = (D_801B56B8_Struct *)D_801B6078;
        parent.view->unk0.words[0] = matrix->words[0];
        parent.view->unk0.words[1] = matrix->words[1];
        parent.view->unk0.words[2] = matrix->words[2];
        parent.view->unk0.words[3] = matrix->words[3];
        // The match needs the last word stored through a cast; storing to words[4] lets gcc load D_801B5528 first.
        *(s32 *)&parent.view->unk0.mtx.m[2][2] = matrix->words[4];
        parent.view->unk0.mtx.t[0] = D_801B5528->unk94.vx;
        parent.view->unk0.mtx.t[1] = D_801B5528->unk94.vy;
        parent.view->unk0.mtx.t[2] = D_801B5528->unk94.vz;
        parent.view->unk20.vx = target->unk8C.vx << 4;
        parent.view->unk20.vy = target->unk8C.vy << 4;
        parent.view->unk20.vz = target->unk8C.vz << 4;
        ScaleMatrix(parent.mtx, &parent.view->unk20);
    }
    func_800BC420(attach);
    parent.mtx = func_80192794(attach, joint, scale, parent.mtx);
    value = D_801B5510->unk4A >> 12;
    switch (value) {
    case 2:
        if (offset == 0) {
            matrix = func_80191324();
        } else {
            // The match needs the pointer added first; GET_OFFSET swaps the operands.
            matrix = (D_801B56B8_Struct *)((u8 *)D_801B5528 + offset);
        }
        func_801915C0(&matrix->mtx, parent.mtx);
        matrix->mtx.t[0] = D_801B550C->unkF0.vec.vx;
        matrix->mtx.t[1] = D_801B550C->unkF0.vec.vy;
        matrix->mtx.t[2] = D_801B550C->unkF0.vec.vz;
        break;
    case 1:
        matrix = func_80191324();
        func_801915C0(&matrix->mtx, parent.mtx);
        matrix->mtx.t[0] = D_801B550C->unkF0.vec.vx;
        matrix->mtx.t[1] = D_801B550C->unkF0.vec.vy;
        matrix->mtx.t[2] = D_801B550C->unkF0.vec.vz;
        CompMatrix(&D_801B56B8[0].mtx, &matrix->mtx, &matrix->mtx);
        matrix->parts.unk12 = 0;
        break;
    default:
        D_801B5528->unk50[3].word = D_801B550C->unkF0.vec.vx << 16;
        D_801B5528->unk50[4].word = D_801B550C->unkF0.vec.vy << 16;
        D_801B5528->unk50[5].word = D_801B550C->unkF0.vec.vz << 16;
        value = D_801B5528->unk18.bytes[0];
        D_801A12CC[value]();
        break;
    }
    return;

skip:
    if (D_801B5510->unk4A & D_801B5510_STRUCT_UNK4A_FLAG_800) {
        D_801B552C += 4;
    } else {
        D_801B552C += 2;
    }
}

void func_8019F614(void) {
}

void func_8019F61C(void) {
}

void func_8019F624(void) {
    D_801B5528->unkB8[1].ptr = NULL;
    D_801B5528->unkCC &= 0x2FFFFFF;
    D_801B5528->unkD8 = func_801916FC(D_801B552C[1]);
    func_80191188(1);
    D_801B552C += 2;
}

void func_8019F6A0(void) {
    func_8019F624();
    D_801B5528->unk1C = 2;
}

void func_8019F6CC(void) {
    s16 *dest;

    func_8019F624();
    D_801B5528->unk1C = 9;
    // The match needs a pointer to the field; a direct store is moved after the D_801B552C update.
    dest = &D_801B5528->unkB8[2].half[1];
    *dest = *D_801B552C++;
}

void func_8019F714(void) {
    D_801B5528->unkCC = (D_801B5528->unkCC & D_801B5528_STRUCT_UNKCC_FLAG_2000000) | 0x808080;
    D_801B5528->unkD8 = func_801916FC(D_801B552C[2]);
    D_801B5528->unkB8[0].word = D_801B552C[3] << 4;
    D_801B5528->unkB8[1].ptr = NULL;
    func_80191188(D_801B552C[1]);
    D_801B552C += 4;
}

void func_8019F7AC(void) {
    D_801B5528->unkB8[1].ptr = NULL;
    D_801B5528->unkCC &= 0x2FFFFFF;
    D_801B5528->unkD8 = func_801916FC(D_801B552C[1]);
    func_80191188(D_801B5510->unk4A >> 9);
    D_801B552C += 2;
}

void func_8019F834(void) {
    D_801B5528->unkB8[1].ptr = D_801B552C + 1;
    D_801B552C += 4;
}

void func_8019F858(void) {
    D_801B5528_Struct *entry;
    D_801B5528_Struct *saved;
    s16 *args;
    s32 *file;
    func_8019F858_from from;
    SVECTOR *to;
    s32 x;
    s32 y;
    s32 z;

    D_801B550C->unk60 = D_801B5528;
    D_801B5528 = func_801911DC(D_801B552C[1]);
    if (!(D_801B5510->unk4A & D_801B5510_STRUCT_UNK4A_FLAG_8000)) {
        args = D_801B5528->unkB8[1].ptr;
        entry = func_801911DC(args[0]);
        from.words = func_801916FC(args[1]);
        file = func_801916FC(args[2]);
        from.sv = GET_OFFSET(SVECTOR, from.words, from.words[5]);
        to = GET_OFFSET(SVECTOR, file, file[5]);
        // The match needs the index scaled to bytes in x and the pointer added first; indexing from or using
        // GET_OFFSET changes the code.
        x = D_801B552C[2] * sizeof(SVECTOR);
        from.sv = (SVECTOR *)((u8 *)from.sv + x);
        to = (SVECTOR *)((u8 *)to + x);
        x = to->vx - from.sv->vx;
        D_801B550C->unkD0.words[4] = x * entry->unk94.vx / 256 + from.sv->vx;
        x = to->vy - from.sv->vy;
        D_801B550C->unkD0.words[5] = x * entry->unk94.vy / 256 + from.sv->vy;
        x = to->vz - from.sv->vz;
        D_801B550C->unkD0.words[6] = x * entry->unk94.vz / 256 + from.sv->vz;
        x = D_801B5528->unk8C.vx << 4;
        D_801B550C->unkD0.words[4] = D_801B550C->unkD0.words[4] * x / 4096;
        x = D_801B5528->unk8C.vy << 4;
        D_801B550C->unkD0.words[5] = D_801B550C->unkD0.words[5] * x / 4096;
        x = D_801B5528->unk8C.vz << 4;
        D_801B550C->unkD0.words[6] = D_801B550C->unkD0.words[6] * x / 4096;
        entry = func_801911DC(D_801B5528->unk9C);
        x = (D_801B550C->unkD0.words[4] + entry->unk94.vx) << 16;
        // The match needs this update between the first two sums.
        D_801B552C += 3;
        y = (D_801B550C->unkD0.words[5] + entry->unk94.vy) << 16;
        z = (D_801B550C->unkD0.words[6] + entry->unk94.vz) << 16;
    } else {
        entry = func_801911DC(D_801B5528->unk9C);
        from.mtx = func_80191440(&entry->unk8C, D_801B552C[3]);
        D_801B550C->unk80.vx = D_801B5528->unk8C.vx << 4;
        D_801B550C->unk80.vy = D_801B5528->unk8C.vy << 4;
        D_801B550C->unk80.vz = D_801B5528->unk8C.vz << 4;
        ScaleMatrix(from.mtx, &D_801B550C->unk80);
        from.mtx->t[0] = entry->unk94.vx;
        from.mtx->t[1] = entry->unk94.vy;
        from.mtx->t[2] = entry->unk94.vz;
        SetRotMatrix(from.mtx);
        SetTransMatrix(from.mtx);
        RotTrans(&D_801B5528->unk94, (VECTOR *)from.mtx->t, &D_801B550C->unk80.vx);
        SetTransMatrix(from.mtx);
        file = D_801B5528->unkD8;
        from.sv = GET_OFFSET(SVECTOR, file, file[5]);
        // The byte offset is needed here for the same reason as above.
        x = D_801B552C[2] * sizeof(SVECTOR);
        RotTrans((SVECTOR *)((u8 *)from.sv + x), &D_801B550C->unkF0.vec, &D_801B550C->unkF0.vec.pad);
        D_801B552C += 4;
        x = D_801B550C->unkF0.vec.vx << 16;
        y = D_801B550C->unkF0.vec.vy << 16;
        z = D_801B550C->unkF0.vec.vz << 16;
    }
    saved = D_801B550C->unk60;
    D_801B5528 = saved;
    saved->unk50[3].word = x;
    saved->unk50[4].word = y;
    saved->unk50[5].word = z;
    // The match needs x reused for the table index.
    x = saved->unk18.bytes[0];
    D_801A12CC[x]();
}

#ifdef NON_MATCHING
void func_8019FBE4(void) {
    struct EffectAttachment_unk00C *state;

    switch (D_801B5510->unk4A >> 9) {
    case 0:
        func_800C2AB0(D_801B551C->unk60[D_801B5528->unk18.bytes[3]], D_801B552C[1]);
        D_801B552C += 2;
        break;
    case 2:
        state = &D_801B551C->unk60[D_801B5528->unk18.bytes[3]]->unk060.unk00C;
        if (state->unk6 == state->unk7) {
            D_801B552C = GET_OFFSET(s16, D_801B552C, D_801B552C[1]);
        } else {
            D_801B552C += 2;
        }
        break;
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019FBE4);
#endif

void func_8019FCD4(void) {
    s32 *file;
    SVECTOR *vertex;
    s32 i;
    s32 value;
    s32 minX;
    s32 minY;
    s32 minZ;
    s32 maxX;
    s32 maxY;
    s32 maxZ;

    minX = minY = minZ = 0x7FFF;
    file = func_801916FC(D_801B552C[1]);
    maxX = maxY = maxZ = -0x8000;
    vertex = GET_OFFSET(SVECTOR, file, file[5]);
    // The match needs both loops to count down.
    for (i = file[6]; i > 0; vertex++, i--) {
        if (vertex->vx < minX) {
            minX = vertex->vx;
        }
        if (vertex->vx > maxX) {
            maxX = vertex->vx;
        }
        if (vertex->vy < minY) {
            minY = vertex->vy;
        }
        if (vertex->vy > maxY) {
            maxY = vertex->vy;
        }
        if (vertex->vz < minZ) {
            minZ = vertex->vz;
        }
        if (vertex->vz > maxZ) {
            maxZ = vertex->vz;
        }
    }
    // The match needs value to be reused for the half range and the scaled centre.
    value = (maxX - minX) / 2;
    minX += value;
    value = minX * D_801B552C[2] / 256;
    D_801B5528->unk50[3].word += value << 16;
    value = (maxY - minY) / 2;
    minY += value;
    value = minY * D_801B552C[3] / 256;
    D_801B5528->unk50[4].word += value << 16;
    value = (maxZ - minZ) / 2;
    minZ += value;
    value = minZ * D_801B552C[4] / 256;
    D_801B5528->unk50[5].word += value << 16;
    D_801A12CC[D_801B5528->unk18.bytes[0]]();
    vertex = GET_OFFSET(SVECTOR, file, file[5]);
    for (i = file[6]; i > 0; vertex++, i--) {
        vertex->vx -= minX;
        vertex->vy -= minY;
        vertex->vz -= minZ;
    }
    D_801B552C += 5;
}

void func_8019FF20(void) {
    D_801B5528_Struct *temp;

    D_801B5528->unkB8[0].word = D_801B552C[1];
    func_80191188(2);
    temp = D_801B5528;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801B552C += 2;
}

void func_8019FF88(void) {
    func_8019FF20();
    D_801B5528->unk1C = 3;
}

void func_8019FFB4(void) {
    D_801B5528_Struct *temp;

    D_801B5528->unkB8[0].word = D_801B552C[1];
    func_8019114C(D_801B5510->unk42);
    temp = D_801B5528;
    temp->unk1C = 11;
    temp->unkCC = 0x40000000;
    D_801B552C += 2;
}

void func_801A002C(void) {
    s32 index = D_801B552C[1];
    D_801B5528_Struct *source;
    D_801B5528_Struct *entry;
    s32 value;

    D_801B5528->unkB8[0].word = index;
    source = func_801911DC(index);
    func_8019114C(D_801B5510->unk42);
    entry = D_801B5528;
    entry->unk1C = 4;
    entry->unkCC = (entry->unkCC & D_801B5528_STRUCT_UNKCC_FLAG_2000000) | D_801B5528_STRUCT_UNKCC_FLAG_20000000;
    value = source->unk8C.vy;
    D_801B5528->unkB8[1].word = func_80191674(value);
    D_801B5528->unkB8[2].word = func_80191674(value);
    D_801B5528->unkB8[3].word = func_80191674(value);
    D_801B552C += 2;
}

void func_801A00F4(void) {
    s32 red;
    s32 green;
    s32 blue;

    D_801B5528->unkB8[0].word = D_801B552C[1];
    red = D_801B552C[2];
    green = D_801B552C[3] << 8;
    blue = D_801B552C[4] << 16;
    D_801B5528->unkB8[1].word = red | green | blue;
    red = D_801B552C[5];
    green = D_801B552C[6] << 8;
    blue = D_801B552C[7] << 16;
    D_801B5528->unkB8[2].word = red | green | blue;
    D_801B5528->unkCC = (D_801B5528->unkCC & D_801B5528_STRUCT_UNKCC_FLAG_2000000) |
                        D_801B5528_STRUCT_UNKCC_FLAG_8000000 | D_801B5528_STRUCT_UNKCC_FLAG_10000000 |
                        D_801B5528_STRUCT_UNKCC_FLAG_20000000;
    D_801B5528->unk1C = 26;
    D_801B5528->unk18.bytes[0] = 0;
    func_8019114C(D_801B5510->unk42);
    D_801B552C += 8;
}

void func_801A01C0(void) {
}

void func_801A01C8(void) {
    s32 value = D_801B552C[1];

    if (value == -1) {
        value = 0;
    }
    D_801B5528->unkE1 = value;
    D_801B552C += 2;
}

void func_801A0208(void) {
    SetFarColor(D_801B5528->unk8C.vx, D_801B5528->unk8C.vy, D_801B5528->unk8C.vz);
    SetFogNear(D_801B5528->unk94.vx, D_801B5528->unk94.vy);
    D_801B552C++;
}

void func_801A0270(void) {
    SetFarColor(D_801B5528->unk8C.vx, D_801B5528->unk8C.vy, D_801B5528->unk8C.vz);
    SetFogFar(D_801B5528->unk94.vx, D_801B5528->unk94.vy);
    D_801B552C++;
}

#ifdef NON_MATCHING
void func_801A02D8(void) {
    D_801B552C += 2;
}
#else
INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801A02D8);
#endif

void func_801A02F0(void) {
    s32 i;
    // The match needs value, word and dst to be reused for the unrelated steps below.
    s32 value;
    s32 *word;
    s32 *dst;
    D_801B551C_Struct_Unk84 *unkD8;
    s32 (*unk120)[2];
    BattleEffectSlot *slot;

    word = &D_801B5524->unk8.word;
    *word = 0x80000000;
    D_801B5514->unk74.ptr = D_801B5514->unk70;
    word = (s32 *)D_801B4FA8[1];
    value = word[7];
    D_801B5528 = D_801B5514->unk90 = (D_801B5528_Struct *)((u8 *)word + value);
    dst = (s32 *)D_801B55B8;
    word = (s32 *)D_801B5538;
    value = -1;
    // Both byte lists are filled a word at a time. The match needs i to count bytes.
    for (i = 0; i < D_801B55B8_COUNT; i += sizeof(s32)) {
        *(s32 *)((u8 *)word + i) = *(s32 *)((u8 *)dst + i) = value;
    }
    D_801B5538[0] = 0;
    D_801B551C->unk18 = 1;
    // unk40 and unk14 are cleared through word because a direct store doesn't match.
    word = &D_801B551C->unk40.word;
    *word = 0;
    D_801B551C->unk0 = -0x8000;
    D_801B551C->unk2 = 0;
    D_801B551C->unk1A = 0;
    D_801B5524->unkC.word = 0x04000080;
    D_801B551C->unk38 = 8;
    word = &D_801B551C->unk14.word;
    *word = 0;
    D_801B551C->unk3A = 0;
    D_801B63F4 = 0;
    D_801B63F5 = 0xFF;
    D_801B5510->unk45 = 0;
    D_801B5514->unkA2 = 0;
    D_801B551C->unk168[2] = 0;
    D_801B551C->unk168[1] = 0;
    D_801B551C->unk168[0] = 0;
    // Indexing word here makes the compiler clear the array backwards.
    word = (s32 *)D_801B5EB8;
    for (i = 0; i < D_801B5EB8_COUNT / 2; i++) {
        *word++ = 0;
    }
    // Indexing D_801B5528 or walking it with a struct pointer doesn't match.
    word = D_801B5528->unk0;
    for (i = 0; i < D_801B551C->unk38; i++) {
        *word = 0;
        word += sizeof(D_801B5528_Struct) / sizeof(s32);
    }
    func_80190FB4(0);
    D_801B5528->unk12 = 0;
    func_801A0750();
    // The match needs word for unk84 here, so its entries are indexed by hand.
    word = D_801B551C->unk84[0].words;
    unkD8 = D_801B551C->unkD8;
    unk120 = D_801B551C->unk120;
    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        slot = &D_800EF2D0[i];
        D_801B551C->unk60[i] = slot;
        // Each pair of halfwords is copied as one word.
        dst = &word[i * 2];
        dst[0] = *(s32 *)&slot->pos.vx;
        dst[1] = *(s32 *)&slot->pos.vz;
        dst = unk120[i];
        dst[0] = *(s32 *)&slot->unk094;
        dst[1] = *(s32 *)&slot->unk098;
        dst = unkD8[i].words;
        dst[0] = *(s32 *)&slot->unkC;
        dst[1] = *(s32 *)&slot->unk10;
    }
    // unk0 holds addresses as s32.
    D_801B5528->unk0[0] = (s32)D_801B5514->unk94;
}

static void func_801A051C(void) {
    D_801B5524->unk0 = 1;
    func_801A02F0();
}

void func_801A0548(void) {
    func_801A0548_value value;
    D_801B5528_Struct *entry;
    s32 *word;
    s32 i;

    if (D_801B5514->unkD0 < D_801B5514->unkD1) {
        value.ptr = D_801B552C;
        entry = D_801B5528;
        D_801B5514->unkD0++;
        func_801A02F0();
        D_801B552C = value.ptr;
        D_801B5528 = entry;
        // The match needs the pointer stepped here; indexing it moves the load.
        value.word = *++value.ptr;
        // The offset is in bytes.
        D_801B552C = (s16 *)((u8 *)D_801B552C + value.word);
        D_801B5510->unk44 = 0;
        D_801B5510->unk3E = 0;
    } else {
        // The byte list is filled a word at a time. Indexing word here makes the compiler fill it backwards.
        word = (s32 *)D_801B5538;
        value.word = -1;
        for (i = 0; i < D_801B5538_COUNT / 4; i++) {
            *word++ = value.word;
        }
        // unk8 is cleared through word because a direct store doesn't match.
        word = &D_801B5524->unk8.word;
        *word = 0;
        D_801B552C = NULL;
        D_801B5528->unk0[0] = D_801B5528->unk0[1] = D_801B5528->unk0[2] = 0;
        D_801B5510->unk3E = -1;
        D_801B551C->unk18 = 0;
        D_801B551C->unk1A = 4;
    }
}

void func_801A0658(void) {
    s32 count = D_801B551C->unk1A;

    if (count > 0) {
        D_801B551C->unk1A = count - 1;
        return;
    }
    func_801A0730();
    if (D_801B5514->unk70 != NULL) {
        D_801B5514->unk74.ptr = NULL;
        D_801B5514->unk70 = NULL;
    }
}

void func_801A06BC(void) {
    if (D_801B5514->unkD0 >= D_801B5514->unkD1) {
        // The offset is in bytes.
        D_801B552C = (s16 *)((u8 *)D_801B552C + D_801B552C[1]);
    } else {
        D_801B5514->unkD0++;
        func_801A0750();
        D_801B552C += 2;
    }
}

static void func_801A0730(void) {
    s32 *unk8 = &D_801B5524->unk8.word; // a D_801B5524_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801B5524->unk0 = 0;
    D_801B551C->unk1A = 0;
}

static void func_801A0750(void) {
    EffectAnimSet *animSet;
    EffectAnim *anim;
    func_801A0750_result result;
    BattleEffectSlot *entry;
    SubEntry *part;
    s16 *dest;
    s32 i;
    s32 count;
    s32 seen;
    s32 value; // The match needs this reused for the byte offset and the bit.

    value = D_801B5514->unkD0;
    animSet = D_801B5514->unkC0;
    value *= sizeof(EffectAnim);
    anim = animSet->anims;
    anim = GET_OFFSET(EffectAnim, anim, value);
    D_801B5514->unkCC = anim;
    result.anim = anim;
    D_801B551C->unk44 = animSet->slot;
    D_801B551C->unk48[0] = animSet->anims->parts->half[0].unk0;
    for (i = 0, entry = D_800EF2D0, dest = D_801B551C->unk4E; i < D_800EF2D0_COUNT; entry++, dest++, i++) {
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
            D_801B551C->unk48[count] = result.word;
            seen |= value;
            D_801B551C->unkCC[result.word] = count;
            count++;
        }
    }
    D_801B5528->unk18.bytes[3] = D_801B551C->unk48[0];
    D_801B551C->unk40.parts.unk1 = count;
}

// The match needs the gotos here. With loops, gcc loads the globals' addresses before the loop, and with the code
// after run_script nested in its if, that code isn't placed at the end.
static void func_801A085C(void) {
    s32 value; // The match needs this reused for the list entry, the wait and the script halfword.
    s32 script;

    D_801B5510->unk3E = 0;
    D_801B5510->unk4C = D_801B5510->unk38;
    D_801B5510->unk44 = 0;
next_entry:
    value = D_801B5538[D_801B5510->unk44];
    if (value == D_801B5538_VALUE_FF) {
        return;
    }
    if (D_801B5510->unk45 == 0 || value & D_801B5538_FLAG_80) {
        D_801B5510->unk42 = value & ~D_801B5538_FLAG_80;
        // The match needs the byte offset added first; indexing swaps the operands.
        D_801B5528 = GET_OFFSET(D_801B5528_Struct, D_801B5514->unk90,
                                D_801B5510->unk42 * sizeof(D_801B5528_Struct));
        D_801B5510->unk43 = 0;
        do {
            // unk0 holds addresses as s32.
            script = D_801B5528->unk0[D_801B5510->unk43];
            D_801B552C = (s16 *)script;
            if (PSX_IS_PTR(script)) {
                goto run_script;
            }
        script_done:
            D_801B5510->unk43++;
        } while (D_801B5510->unk43 < D_801B5528_STRUCT_UNK0_COUNT);
    }
    D_801B5510->unk44++;
    goto next_entry;

run_script:
    value = D_801B5528->unkC[D_801B5510->unk43];
    if (value > 0) {
        value -= D_801B5528->unkC8;
        D_801B5528->unkC[D_801B5510->unk43] = value;
    } else {
    loop:
        value = *D_801B552C;
        D_801B5510->unk4A = value;
        // The match needs the mask in its own statement.
        value &= D_801B5510_STRUCT_UNK4A_MASK_1FF;
        D_801A165C[value]();
        if (D_801B5510->unk3E == 0) {
            goto loop;
        }
        value = D_801B5510->unk3E - D_801B5528->unkC8;
        D_801B5528->unkC[D_801B5510->unk43] += value;
        D_801B5510->unk3E = 0;
        D_801B5528->unk0[D_801B5510->unk43] = (s32)D_801B552C;
    }
    goto script_done;
}

void func_801A0A54(void) {
    D_801B5510->unk3E = (D_801B5510->unk4A >> 9) << 7;
    D_801B552C++;
}

static void func_801A0A80(void) {
    s32 i;
    s32 value; // The match needs this reused for unk42 and unk12.
    u16 *entry;

    if (D_801B5510->unk43 == 0) {
        D_801B5528->unk0[0] = 0;
        D_801B5528->unk0[1] = 0;
        D_801B5528->unk0[2] = 0;
        // The first two halfwords of unkC are cleared as one packed word.
        *(s32 *)D_801B5528->unkC = 0;
        value = D_801B5510->unk42;
        func_80191030(value);
        func_801910EC(value);
        D_801B552C = NULL;
        D_801B551C->unk18--;
        D_801B5510->unk3E = D_801B5528->unkC8;
        D_801B5510->unk44--;
        value = D_801B5528->unk12;
        // The match needs the entries read as unsigned through a pointer walk; indexing the array doesn't match.
        entry = (u16 *)D_801B5EB8;
        for (i = 0; i < D_801B5EB8_COUNT; i++, entry++) {
            if (value == *entry) {
                *entry = 0;
                return;
            }
        }
    } else {
        D_801B552C = NULL;
        D_801B5510->unk3E = -0x8000;
    }
}

void func_801A0B7C(void) {
    if (func_801911DC(D_801B552C[1]) == D_801B5514->unk90) {
        func_801A0A80();
    } else {
        D_801B5510->unk3E = 0x80;
    }
}

void func_801A0BE0(void) {
}

void func_801A0BE8(void) {
    if (D_801B5514->unk0 & D_801B5514_STRUCT_UNK0_FLAG_8000) {
        D_801B552C += 2;
    } else {
        // The offset is in bytes.
        D_801B552C = (s16 *)((u8 *)D_801B552C + D_801B552C[1]);
    }
}

void func_801A0C40(void) {
    if (D_801B5514->unk0 & D_801B5514_STRUCT_UNK0_FLAG_8000) {
        // The offset is in bytes.
        D_801B552C = (s16 *)((u8 *)D_801B552C + D_801B552C[1]);
    } else {
        D_801B552C += 2;
    }
}

void func_801A0C98(void) {
    D_801B552C += 2;
}

void func_801A0CB0(void) {
    if (D_801B5514->unk0 & D_801B5514_STRUCT_UNK0_FLAG_2000) {
        D_801B552C += 2;
    } else {
        // The offset is in bytes.
        D_801B552C = (s16 *)((u8 *)D_801B552C + D_801B552C[1]);
    }
}

void func_801A0D08(void) {
    s32 value = func_801916CC(D_801B552C[1]) * D_801B5528->unkC8;

    D_801B552C += 2;
    if (value != 0) {
        D_801B5510->unk3E = value;
    }
}

void func_801A0D7C(void) {
    s32 value = D_801B552C[1];

    value *= D_801B551C->unkCC[D_801B5528->unk18.bytes[3]];
    D_801B552C += 2;
    D_801B5510->unk3E = value << 7;
}

void func_801A0DCC(void) {
    D_801B550C->unkF0.fields.unk0.word = D_801B5528->unkB8[3].word;
    func_80191638();
    D_801B552C++;
}

// The match needs the gotos here. With loops, gcc loads the globals' addresses before the loop, and with the code
// after run_script nested in its if, that code isn't placed at the end.
static void func_801A0E10(void) {
    s32 value; // The match needs this reused for the list entry, the wait and the script halfword.
    s32 script;

    D_801B5510->unk3E = 0;
    D_801B5510->unk44 = 0;
next_entry:
    value = D_801B5538[D_801B5510->unk44];
    if (value == D_801B5538_VALUE_FF) {
        return;
    }
    if (D_801B5510->unk45 == 0 || value & D_801B5538_FLAG_80) {
        D_801B5510->unk42 = value & ~D_801B5538_FLAG_80;
        // The match needs the byte offset added first; indexing swaps the operands.
        D_801B5528 = GET_OFFSET(D_801B5528_Struct, D_801B5514->unk90,
                                D_801B5510->unk42 * sizeof(D_801B5528_Struct));
        D_801B5510->unk43 = 0;
        do {
            // unk0 holds addresses as s32.
            script = D_801B5528->unk0[D_801B5510->unk43];
            D_801B552C = (s16 *)PSX_KUSEG_ADDR(script);
            if (PSX_IS_KUSEG(script)) {
                goto run_script;
            }
        script_done:
            D_801B5510->unk43++;
        } while (D_801B5510->unk43 < D_801B5528_STRUCT_UNK0_COUNT);
    }
    D_801B5510->unk44++;
    goto next_entry;

run_script:
    value = D_801B5528->unkC[D_801B5510->unk43];
    if (value > 0) {
        value -= D_801B5528->unkC8;
        D_801B5528->unkC[D_801B5510->unk43] = value;
    } else {
    loop:
        value = *D_801B552C;
        D_801B5510->unk4A = value;
        // The match needs the mask in its own statement.
        value &= D_801B5510_STRUCT_UNK4A_MASK_1FF;
        D_801A165C[value]();
        if (D_801B5510->unk3E == 0) {
            goto loop;
        }
        value = D_801B5510->unk3E - D_801B5528->unkC8;
        D_801B5528->unkC[D_801B5510->unk43] += value;
        D_801B5510->unk3E = 0;
        D_801B5528->unk0[D_801B5510->unk43] = PSX_KUSEG_AS((s32)D_801B552C, D_801B5528->unk0[D_801B5510->unk43]);
    }
    goto script_done;
}

void func_801A1000(void) {
    D_801B5514->unkA0 = 0x27D;
}
