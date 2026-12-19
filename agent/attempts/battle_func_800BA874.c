#include "common.h"
#include "battle.h"
#include "cpu.h"
#include "effect.h"
#include "snd_init.h"
#include "psxsdk/libapi.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object1.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "battle/bc_object17.h"

/**
 * The match needs the word and byte loads of this field, so the bit numbers in the
 * FUNC_800B7C48_ENTRY_UNK0_* defines count from bit 0 of the whole word.
 */
typedef struct {
    /** 0x000 */ union {
        /** 0x000 */ struct {
            /** 0x000 */ s8 unk0;
            /** 0x001 */ u8 unk1;
            /** 0x002 */ func_800B717C_arg1 unk2;
        } fields;
        /** 0x000 */ u32 word;
        /** 0x000 */ u16 half[2];
        /** 0x000 */ u8 byte[4];
    } unk0;
    /** 0x004 */ s16 unk4;
    /** 0x006 */ s16 unk6;
    /** 0x008 */ s16 unk8;
    /** 0x00A */ s16 unkA;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ s16 unkE;
    /** 0x010 */ s16 *unk10;
    /** 0x014 */ union {
        /** 0x014 */ SVECTOR sv;
        /** 0x014 */ s16 half[4];
    } unk14;
    /** 0x01C */ union {
        /** 0x01C */ SVECTOR sv;
        /** 0x01C */ s16 half[4];
    } unk1C;
    /** 0x024 */ s16 unk24[32];
    /** 0x064 */ s16 unk64[32];
    /** 0x0A4 */ s16 unkA4[32];
    /** 0x0E4 */ s16 unkE4[32];
    /** 0x124 */ u8 unk124[32];
    /** 0x144 */ s16 unk144[32];
    /** 0x184 */ s16 unk184[32];
    /** 0x1C4 */ s16 unk1C4[32];
    /** 0x204 */ u8 unk204[32];
    /** 0x224 */ float unk224[32];
    /** 0x2A4 */ float unk2A4[32];
    /** 0x324 */ float unk324[32];
    /** 0x3A4 */ float unk3A4[32];
    /** 0x424 */ float unk424[32];
    /** 0x4A4 */ float unk4A4[32];
} func_800B7C48_entry;

typedef struct D_800E3DA8_entry {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ u8 unk10;
    /** 0x11 */ u8 unk11;
} D_800E3DA8_entry;

extern D_800E3DA8_entry *D_800E3DA8;

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} func_800B9078_arg0;

typedef struct func_800B8BEC_arg0 {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ u8 unk10;
    /** 0x11 */ u8 unk11;
} func_800B8BEC_arg0;

typedef struct func_800B4E54_handler {
    /** 0x00 */ u8 pad0[0xD];
    /** 0x0D */ u8 unkD;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 padF[1];
    /** 0x10 */ func_800B4E54_arg0 *unk10;
} func_800B4E54_handler;

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ u16 unk4;
} func_800B5FD0_arg0;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ union {
        /** 0x08 */ s32 word;
        /** 0x08 */ func_800B5FD0_arg0 arg;
    } unk8;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
} func_800B6100_scratch;

#define FUNC_800B9078_DONE 2
#define FUNC_800B8754_ENTRY_UNK1_LOW 0x0F
#define FUNC_800B8754_ENTRY_UNK1_HIGH 0xF0
#define FUNC_800B8314_RANGE_A_FIRST 1
#define FUNC_800B8314_RANGE_A_LAST 14
#define FUNC_800B8314_RANGE_B_FIRST 101
#define FUNC_800B8314_RANGE_B_LAST 119
#define FUNC_800B8314_RANGE_C_FIRST 1001
#define FUNC_800B8314_RANGE_C_LAST 1003
#define FUNC_800B8BEC_STRIP_COUNT 10
#define FUNC_800B8BEC_STRIP_WIDTH 32
#define FUNC_800B8BEC_STRIP_HEIGHT 216
#define FUNC_800B8E2C_WIDTH 320
#define FUNC_800B8E2C_HEIGHT 216

static s32 func_800B9078(func_800B9078_arg0 *arg0);
static s32 func_800B8BEC(func_800B8BEC_arg0 *arg0);
static s32 func_800B8E2C(D_800E3DA8_entry *arg0);
static s32 func_800B4E54(func_800B4E54_arg0 *arg0);
s32 func_800B4A74(func_800B4E54_handler *arg0);
s32 func_800B4BAC(func_800B4E54_handler *arg0);

#define D_800EF828_COUNT 2
#define D_800F0290_CLEAR_COUNT 8
#define D_800EF728_COUNT 256
#define D_800EF728_FILL 0xC210
#define D_800EEC5C_FLAG_20 0x20
#define FUNC_800B51F8_UNK10001 10001
#define FUNC_800B6AF4_ARG3_UNKFB 0xFB
#define FUNC_800B4BAC_C52D0_ARG0_UNK2FE 0x2FE
#define FUNC_800B4BAC_B330C_ARG0_UNK3 3
#define FUNC_800B4BAC_B32E0_ARG1_UNK7F 0x7F
#define FUNC_800B4BAC_C2AB0_ARG1_UNK1 1
#define FUNC_800B4BAC_C2AB0_ARG1_UNK12 0x12
#define FUNC_800B4BAC_UNK10_UNK1_FF 0xFF
#define FUNC_800B5FD0_ARG1_UNK_NEG1111 (-1111)
#define FUNC_800B5FD0_TEXT_UNK24 24
#define FUNC_800B6334_UNK2_FLAG_8 0x8
#define D_800EEC5C_FLAG_400 0x400
#define D_800F02F4_FLAG_2000 0x2000
#define FUNC_800B6100_FLAG_20000 0x20000
#define FUNC_800B6100_FLAG_40000 0x40000

extern func_800B2A84_List *D_800EF72C;
extern s32 D_800EF734;
extern s32 D_800EF7E8;
extern u16 *D_800EF728;
extern RECT D_800E3D5C;
extern RECT D_800E3D68;
extern u8 D_800E3D2C[];
extern u8 D_800E3D3C[];
extern u8 D_800F05C8[];
extern func_800B8798_arg0 D_800F02F8;
extern func_800B88A0_arg0 D_800F0308;
extern func_800B8754_entry D_800F0408[];
extern u8 *D_800E3DA0;
extern u8 D_800E3DA4;
extern u8 D_800E3DA5;
extern u8 D_800E3DA6;
extern s16 D_800F02EA;
extern s16 D_800F02B8;
extern s16 D_800FA500;
extern SVECTOR D_800E3D80;
extern SVECTOR D_800E3D88;
extern u8 D_800F0578[];
extern u8 *D_800F082C;
extern func_800B2A84_List D_800F0830;
extern u8 D_800F0840[];
extern u8 D_800F1668[];
extern u16 D_800F0854;
extern u16 D_800F0856;
extern u8 D_800F0858;
extern u16 D_800F0868[];
extern func_800B9BF8_data D_801E8000[];
extern func_800B2A84_List D_800F0278;
extern u8 D_800EF7F8[];
extern func_800B7C48_entry D_800EF828[D_800EF828_COUNT];
extern func_800B7C48_entry *D_800F0288;
extern s32 D_800F02F0;
extern s16 D_800F02E8;
extern s8 D_800F02EC;

static s32 func_800B8314(void);
void func_800B7D58(s16 *arg0, s16 *arg1, float *arg2, s32 arg3);
s32 func_800B7FD4(s16 arg0, s16 *arg1, s16 *arg2, float *arg3, s32 arg4);
void func_800BABC0(u8 *arg0, u32 arg1);
s32 func_800B8B60(func_800B88A0_arg0 *a0, func_800B8A98_Node **a1);
static void func_800B8810(func_800B8798_arg0 *arg0);
void func_800B5748(BattleEffectSlot *arg0, s32 arg1);
static void func_800B59CC(BattleEffectSlot *arg0, s32 arg1);
static void func_800B6858(s32 arg0);
static s32 func_800B555C(u16 arg0, u32 arg1);
static func_800B7C48_vec *func_800B8248(s16 arg0, s16 *arg1, s16 *arg2, s16 *arg3, s16 *arg4, s32 arg5,
                                         float *arg6, float *arg7, float *arg8, func_800B7C48_vec *arg9);

// Private typedefs/structs
typedef struct func_800B5B48_arg0 {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ BattleEffectSlot *unkC;
    /** 0x10 */ s32 unk10;
} func_800B5B48_arg0;

static s32 func_800B5B48(func_800B5B48_arg0 *arg0);

typedef struct func_800B49D8_arg0 {
    /** 0x00 */ u8 pad0[0x10];
    /** 0x10 */ struct func_800B49D8_entry *unk10;
} func_800B49D8_arg0;

typedef struct func_800B49D8_entry {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 pad2[2];
    /** 0x04 */ void (*unk4)(s16);
    /** 0x08 */ s16 unk8;
} func_800B49D8_entry;

void func_800B5CB8(BattleEffectSlot *arg0);
static void func_800B5EC8(BattleEffectSlot *arg0);
static void func_800B5FD0(func_800B5FD0_arg0 *arg0, s32 arg1, u32 arg2);
void func_800B6100(BattleEffectSlot *arg0);
static void func_800B6270(BattleEffectSlot *arg0);

typedef struct func_800B789C_node {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ func_800B7C48_entry *unkC;
} func_800B789C_node;

typedef struct {
    /** 0x0 */ union {
        /** 0x0 */ SVECTOR sv;
        /** 0x0 */ func_800B7C48_vec vec;
        /** 0x0 */ s16 half[4];
    } unk0;
    /** 0x8 */ union {
        /** 0x8 */ SVECTOR sv;
        /** 0x8 */ func_800B7C48_vec vec;
        /** 0x8 */ s16 half[4];
    } unk8;
} func_800B724C_vec;

typedef struct func_800B6954_work {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ MATRIX unk18;
} func_800B6954_work;

typedef struct func_800B6AF4_work {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
} func_800B6AF4_work;

typedef struct func_800B6C98_work {
    /** 0x00 */ union {
        SVECTOR sv;
        s16 half[4];
    } unk0;
    /** 0x08 */ union {
        SVECTOR sv;
        s16 half[4];
    } unk8;
} func_800B6C98_work;

#define FUNC_800B6DBC_UNK200 0x200

#define FUNC_800B7C48_ENTRY_UNK0_BIT16 0x1
#define FUNC_800B7C48_ENTRY_UNK0_BITS17_MASK 0x3E0000
#define FUNC_800B7C48_ENTRY_UNK0_BITS17_15 0x1E0000
#define FUNC_800B7C48_ENTRY_UNK0_BITS22_SHIFT 22
#define FUNC_800B7C48_ENTRY_UNK0_BITS22_MASK 0x3
#define FUNC_800B7C48_ENTRY_UNK0_BITS24_MASK 0x3

s32 func_800B724C(func_800B789C_node *arg0);

func_800B8A98_Node *func_800B88A0(func_800B88A0_arg0 *arg0);
func_800B8A98_Node *func_800B890C(func_800B88A0_arg0 *arg0);
s32 func_800B8944(func_800B88A0_arg0 *arg0, func_800B8A98_Node **arg1, s32 arg2);
s32 func_800B89F4(func_800B88A0_arg0 *arg0, func_800B8A98_Node **arg1, s32 arg2, s32 arg3);
s32 func_800B8A98(func_800B88A0_arg0 *arg0, func_800B8A98_Node **arg1, s32 arg2);
func_800B8754_entry *func_800B8B28(func_800B88A0_arg0 *a0, func_800B8A98_Node **a1, s32 a2);

static func_800B8754_entry *func_800B8754(func_800B8798_arg0 *arg0);
static void func_800B8B98(func_800B88A0_arg0 *arg0, func_800B8A98_Node **arg1);

typedef struct D_800F05F0_Entry {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ union {
        /** 0x08 */ s32 word;
        /** 0x08 */ u8 *ptr;
    } unk8;
    /** 0x0C */ union {
        struct {
            /** 0x0C */ u8 *unkC;
            /** 0x10 */ u8 *unk10;
            /** 0x14 */ u8 *unk14;
            /** 0x18 */ u8 *unk18;
        } ptr;
        /** 0x0C */ EffectMesh mesh;
    } unkC;
    /** 0x1C */ u8 *unk1C[2];
    /** 0x24 */ u8 unk24;
    /** 0x25 */ u8 pad25[0x3];
    /** 0x28 */ u8 *unk28;
    /** 0x2C */ u8 *unk2C;
    /** 0x30 */ u8 *unk30;
} D_800F05F0_Entry;

typedef struct func_800B9BF8_slot {
    /** 0x00 */ u8 pad0[0x64];
    /** 0x64 */ EffectMesh *unk64;
    /** 0x68 */ u8 pad68[0x81 - 0x68];
    /** 0x81 */ u8 unk81;
    /** 0x82 */ u8 pad82[0x84 - 0x82];
    /** 0x84 */ D_800F05F0_Entry *unk84;
} func_800B9BF8_slot;

#define D_800F05F0_COUNT 11

extern D_800F05F0_Entry D_800F05F0[D_800F05F0_COUNT];
extern D_800F05F0_Entry *D_800F05E0;
extern D_800F05F0_Entry *D_800F05E4;
extern D_800F05F0_Entry *D_800F05E8;
extern u8 D_800E3E7C[];

// Each effect slot owns two bits of D_800F05F0_Entry.unk2, starting at bit slot * 2.
#define D_800F05F0_UNK2_FLAG_1 0x1
#define D_800F05F0_UNK2_FLAG_2 0x2

typedef struct func_800B96EC_arg1 {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 pad2[2];
    /** 0x4 */ u8 **unk4;
} func_800B96EC_arg1;

typedef struct func_800B9518_arg0 {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ s32 unk4;
} func_800B9518_arg0;

/**
 * EffectMeshTri and EffectMeshQuad read these bytes as whole words and halfwords.
 * func_800B921C changes single bytes inside them, so it has its own views.
 */
typedef struct func_800B921C_tri {
    /** 0x00 */ u8 pad0[0x7];
    /** 0x07 */ u8 unk7;
    /** 0x08 */ u8 pad8;
    /** 0x09 */ u8 unk9;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u8 padC;
    /** 0x0D */ u8 unkD;
    /** 0x0E */ u16 unkE;
} func_800B921C_tri;

typedef struct func_800B921C_quad {
    /** 0x00 */ u8 pad0[0x9];
    /** 0x09 */ u8 unk9;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u8 padC;
    /** 0x0D */ u8 unkD;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u8 pad10;
    /** 0x11 */ u8 unk11;
    /** 0x12 */ u8 pad12;
    /** 0x13 */ u8 unk13;
} func_800B921C_quad;

typedef struct func_800B921C_table {
    /** 0x00 */ u16 unk0[8];
    /** 0x10 */ u16 unk10[8];
} func_800B921C_table;

#define FUNC_800B921C_ENTRY_COUNT 6
// Halfwords after the triangle and quad counts that func_800B921C doesn't use.
#define FUNC_800B921C_HEADER_SKIP 4

// CLUTs in VRAM rows 0xE0 to 0xEF, left of x 0x100, are moved into one of the free slots.
#define FUNC_800B9518_CLUT_Y 0xE0
#define FUNC_800B9518_CLUT_ROWS 16
#define FUNC_800B9518_CLUT_X_END 0x100
#define FUNC_800B9518_CLUT_SIZE 512
#define FUNC_800B9518_SLOT_COUNT 15
// Each effect slot has two VRAM rows of 256 colours.
#define FUNC_800B5748_ROW_COLORS 256
#define FUNC_800B5748_SLOT_ROWS 2
#define FUNC_800B5748_SLOT_COLORS (FUNC_800B5748_ROW_COLORS * FUNC_800B5748_SLOT_ROWS)
// Only the first slots keep a copy of their CLUT in D_800F0868.
#define FUNC_800B9518_COPIED_SLOTS 6
// The first slots place their image in pairs, one above the other.
#define FUNC_800B9518_PAIRED_SLOTS 12
#define FUNC_800B9518_IMAGE_X 0x280
// Texture pages are 64 VRAM pixels wide.
#define FUNC_800B9518_IMAGE_TPAGE (FUNC_800B9518_IMAGE_X / 64)
// The high bit of a texture v coordinate selects the lower 128 rows of the page.
#define FUNC_800B9518_LOWER_HALF 0x80

// The loaded file holds byte offsets from its own start.
#define FUNC_801A0000_DATA(offset) ((void *)((u8 *)&func_801A0000 + (offset)))
// The part's command stream starts two words into the copied data.
#define FUNC_800BA640_HEADER_SIZE 8
#define FUNC_800BA640_DONE 2
#define FUNC_800BA874_UNK_8E 0x8E

static void func_800B921C(func_800B921C_arg0 *arg0, u8 *arg1);
static u16 func_800B9518(func_800B9518_arg0 *arg0, func_800B921C_arg0 *arg1, u16 arg2);

static D_800F05F0_Entry *func_800B96EC(D_800F05F0_Entry *arg0, func_800B96EC_arg1 *arg1);
static void func_800B6AF4(s16 *arg0, s16 *arg1, s16 *arg2, u8 arg3, s16 *arg4, s16 *arg5, s16 *arg6);
static void func_800B6C98(s16 *arg0, u8 arg1, u8 arg2, s32 arg3, SVECTOR *arg4);
static s16 *func_800B6DBC(s16 *arg0, func_800B7C48_entry *arg1);
static void func_800B81B4(s16 *arg0, s16 *arg1, s16 *arg2, s16 *arg3, s32 arg4, float *arg5, float *arg6,
                          float *arg7);

typedef struct func_800B6764_arg0 {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 pad4[4];
    /** 0x08 */ s16 unk8;
} func_800B6764_arg0;

typedef struct func_800B6764_handler {
    /** 0x00 */ u8 pad0[0xD];
    /** 0x0D */ u8 unkD;
    /** 0x0E */ u8 padE[2];
    /** 0x10 */ func_800B6764_arg0 *unk10;
} func_800B6764_handler;

s32 func_800B6584(func_800B6764_handler *arg0);
s32 func_800B66E0(func_800B6764_handler *arg0);

typedef struct func_800BAAC8_entry {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ u8 unkC;
    /** 0x0D */ u8 unkD;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ BattleEntity *unk10;
} func_800BAAC8_entry;

typedef struct func_800BA2D0_data {
    /** 0x0000 */ u8 pad0[0x18];
    /** 0x0018 */ u8 *unk18;
    /** 0x001C */ u8 pad1C[0x2020 - 0x1C];
    /** 0x2020 */ u8 unk2020[0x1000];
} func_800BA2D0_data;

typedef struct func_800B97D8_buffer {
    /** 0x00 */ u8 pad0[4];
    /** 0x04 */ s32 unk04[11];
} func_800B97D8_buffer;

typedef struct func_800B97D8_slot {
    /** 0x00 */ u8 pad0[0x60];
    /** 0x60 */ func_800B96EC_arg1 unk60;
    /** 0x68 */ u8 pad68[0x84 - 0x68];
    /** 0x84 */ D_800F05F0_Entry *unk84;
} func_800B97D8_slot;

typedef struct func_800B97D8_arg2 {
    /** 0x00 */ u8 **unk0;
    /** 0x04 */ u8 **unk4;
} func_800B97D8_arg2;

typedef struct func_800B97D8_arg0 {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ u8 unkC;
    /** 0x0D */ u8 unkD;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ func_800B97D8_arg2 *unk10;
} func_800B97D8_arg0;

s32 func_800B9BF8(func_800BAAC8_entry *arg0);
s32 func_800B9F34(func_800BAAC8_entry *arg0);
s32 func_800B97D8(func_800BAAC8_entry *arg0);
s32 func_800BA2D0(func_800BAAC8_entry *arg0);
s32 func_800BA640(func_800BAAC8_entry *arg0);
s32 func_800BA874(func_800BAAC8_entry *arg0);

s32 func_800B49D8(func_800B49D8_arg0 *arg0) {
    func_800B49D8_entry *entry;
    BattleEffectSlot *slot;

    entry = arg0->unk10;
    slot = &D_800EF2D0[entry->unk8];
    if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
        if (func_800C5A34(slot, 0x1A, 0x40) != 0) {
            return 0;
        }
    }
    if (entry->unk4 != NULL) {
        entry->unk4(entry->unk8);
    }
    entry->unk1 = 0xFF;
    return 2;
}

s32 func_800B4A74(func_800B4E54_handler *arg0) {
    BattleEffectSlot *slot;
    s32 unk8;
    s32 i;

    switch (arg0->unkD) {
    case 0:
        if (func_800C5A94(0x101A, 0x40) != 0) {
            break;
        }
        arg0->unkD++;
    case 1:
        D_800EEC5C |= BATTLE_STATE_UNK080;
        arg0->unkD++;
        break;
    case 2:
        func_800C4900(0x15, 0, 0x80);
        for (i = 0; i < FUNC_800B4BAC_SLOT_COUNT; i++) {
            slot = &D_800EF2D0[i];
            if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
                unk8 = slot->unk8;
                if (!(unk8 & (BATTLE_SLOT_UNK8_FLAG_UNK02 | BATTLE_SLOT_UNK8_FLAG_UNK08 | BATTLE_SLOT_UNK8_FLAG_UNK10 |
                              BATTLE_SLOT_UNK8_FLAG_UNK1000))) {
                    func_800B5C10(slot, unk8 & BATTLE_SLOT_UNK8_FLAG_UNK400);
                    func_800C2AB0(slot, 0x11);
                }
            }
        }
        arg0->unk10->unk1 = 0xFF;
        return 2;
    }
    return 0;
}

#ifdef NON_MATCHING
s32 func_800B4BAC(func_800B4E54_handler *arg0) {
    BattleEffectSlot *slot;
    func_800B4BAC_buffer *buffer;
    EffectMesh *mesh;
    s32 unk8;
    s32 i;
    s32 j;

    switch (arg0->unkD) {
    case 0:
        func_800C52D0(FUNC_800B4BAC_C52D0_ARG0_UNK2FE, &func_801A0000);
        arg0->unkD++;
        break;
    case 1:
        if (D_800F1B90 >= 0) {
            func_800B330C(FUNC_800B4BAC_B330C_ARG0_UNK3);
            arg0->unkD++;
        }
        break;
    case 2:
        buffer = &func_801A0000;
        func_800B3270((func_800B3270_arg0 *)((u8 *)buffer + buffer->unk04[0]), &arg0->unkE);
        arg0->unkD++;
        break;
    case 3:
        if (arg0->unkE != 0) {
            func_800B32E0(0, FUNC_800B4BAC_B32E0_ARG1_UNK7F);
            buffer = &func_801A0000;
            mesh = (EffectMesh *)((u8 *)buffer + buffer->unk04[8]);
            for (i = 0; i < FUNC_800B4BAC_SLOT_COUNT; i++) {
                slot = &D_800EF2D0[i];
                if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
                    unk8 = slot->unk8;
                    if (!(unk8 & (BATTLE_SLOT_UNK8_FLAG_UNK02 | BATTLE_SLOT_UNK8_FLAG_UNK08 |
                                  BATTLE_SLOT_UNK8_FLAG_UNK10))) {
                        func_800B5C10(slot, unk8 & BATTLE_SLOT_UNK8_FLAG_UNK400);
                        for (j = 0; j < FUNC_800B4BAC_ENTRY_COUNT; j++) {
                            if (slot->unk4 == D_800E3D20[j].unk0) {
                                mesh = func_800B3B54(slot, mesh,
                                                     (func_800B3B54_arg2 *)((u8 *)buffer +
                                                                           buffer->unk04[D_800E3D20[j].unk1]));
                                func_800C2AB0(slot, FUNC_800B4BAC_C2AB0_ARG1_UNK1);
                                break;
                            }
                        }
                        if (j == FUNC_800B4BAC_ENTRY_COUNT) {
                            func_800C2AB0(slot, FUNC_800B4BAC_C2AB0_ARG1_UNK12);
                        }
                    }
                }
            }
            func_800C5188((u8 *)buffer + buffer->unk04[1]);
            arg0->unk10->unk1 = FUNC_800B4BAC_UNK10_UNK1_FF;
            return 2;
        }
        break;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object10", func_800B4BAC);
#endif

/**
 * @brief Set or clear a bit in an entity's flags word and update state.
 *
 * Takes the entity at D_800EF2D0[a0]. Creates a bitmask
 * from 1 << a1. Loads the word at entity+8, clears the bit. If a2 is
 * nonzero, sets the bit instead. Calls func_800B5C10 to update the
 * entity, then func_800B56B8 to finalize.
 *
 * @param a0 Entity index into D_800EF2D0.
 * @param a1 Bit position to modify.
 * @param a2 If nonzero, set the bit; if zero, clear it.
 */
void func_800B4DE8(s32 arg0, s32 arg1, s32 arg2) {
    BattleEffectSlot* effectSlot;
    s32 mask;
    s32 var_a1;

    effectSlot = &D_800EF2D0[arg0];
    mask = 1 << arg1;
    var_a1 = effectSlot->unk8 & ~mask;

    if (arg2 != 0) {
        var_a1 |= mask;
    }

    func_800B5C10(effectSlot, var_a1);
    func_800B56B8(effectSlot);
}

static s32 func_800B4E54(func_800B4E54_arg0 *arg0) {
    func_800B4E54_handler *handler;
    BattleEffectSlot *slot;
    s32 flags;
    s32 mask;
    s32 i;

    switch (arg0->unk2) {
    case 102:
        handler = func_800B853C(func_800B42B4);
        handler->unkD = 0;
        handler->unk10 = arg0;
        return FUNC_800B4E54_RESULT_8;
    case 103:
        func_800B44D8(arg0);
        return FUNC_800B4E54_RESULT_15;
    case 104:
        return func_800BF5C4(arg0);
    case 105:
        slot = &D_800EF2D0[arg0->unk8];
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK10;
            handler = func_800B853C(func_800B4920);
            handler->unkD = 0;
            handler->unk10 = arg0;
            return FUNC_800B4E54_RESULT_8;
        }
        return FUNC_800B4E54_RESULT_15;
    case 101:
    default:
        break;
    case 106:
        func_800B5C10(&D_800EF2D0[arg0->unk8], 0);
        func_800C2AB0(&D_800EF2D0[arg0->unk8], 3);
        return FUNC_800B4E54_RESULT_15;
    case 110:
        func_800B4DE8(arg0->unk8, 0x17, 1);
        return FUNC_800B4E54_RESULT_15;
    case 114:
        func_800B4DE8(arg0->unk8, 0x17, 0);
        return FUNC_800B4E54_RESULT_15;
    case 111:
        func_800C2AB0(&D_800EF2D0[arg0->unk8], arg0->unkA.unkA);
        return FUNC_800B4E54_RESULT_15;
    case 112:
        return func_800C5B88(arg0);
    case 108:
        for (i = 0; i < 3; i++) {
            slot = &D_800EF2D0[i];
            if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
                func_800B4DE8(i, 0x18, 1);
            } else {
                slot->unk8 |= BATTLE_SLOT_UNK8_FLAG_UNK1000000;
            }
        }
        return FUNC_800B4E54_RESULT_15;
    case 109:
        for (i = 0; i < 3; i++) {
            slot = &D_800EF2D0[i];
            if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
                func_800B4DE8(i, 0x18, 0);
            } else {
                slot->unk8 &= ~BATTLE_SLOT_UNK8_FLAG_UNK1000000;
            }
        }
        return FUNC_800B4E54_RESULT_15;
    case 116:
        handler = func_800B853C(func_800B4A74);
        handler->unkD = 0;
        handler->unk10 = arg0;
        return FUNC_800B4E54_RESULT_8;
    case 113:
        handler = func_800B853C(func_800B49D8);
        handler->unk10 = arg0;
        return FUNC_800B4E54_RESULT_8;
    case 115:
        handler = func_800B853C(func_800B4BAC);
        handler->unk10 = arg0;
        return FUNC_800B4E54_RESULT_8;
    case 117:
        slot = &D_800EF2D0[arg0->unk8];
        func_800B5C70(slot, arg0->unk4->statusBackup, arg0->unk4->flagsBackup);
        func_800B56B8(slot);
        return FUNC_800B4E54_RESULT_15;
    case 118:
    case 119:
        slot = &D_800EF2D0[arg0->unk8];
        flags = slot->unk8;
        if (arg0->unk2 == 118) {
            mask = func_800B555C(1 << arg0->unkA.byte[0], 0);
        } else {
            mask = func_800B555C(0, 1 << arg0->unkA.byte[0]);
        }
        flags &= ~mask;
        if (arg0->unkA.byte[1] != 0) {
            flags |= mask;
        }
        func_800B5C10(slot, flags);
        func_800B56B8(slot);
        return FUNC_800B4E54_RESULT_15;
    }
    return FUNC_800B4E54_RESULT_15;
}

s32 func_800B51F8(VECTOR *arg0, MATRIX *arg1) {
    // The declaration order is what puts the three vectors at the stack offsets the original uses.
    VECTOR perp;
    VECTOR cross;
    VECTOR vec;
    s32 length;

    vec.vx = arg0->vx;
    vec.vy = arg0->vy;
    vec.vz = arg0->vz;
    length = 1;
    while (ABS(vec.vx) >= FUNC_800B51F8_UNK10001 || ABS(vec.vy) >= FUNC_800B51F8_UNK10001 || ABS(vec.vz) >= FUNC_800B51F8_UNK10001) {
        vec.vx = (vec.vx & 1) + vec.vx / 2;
        vec.vy = (vec.vy & 1) + vec.vy / 2;
        vec.vz = (vec.vz & 1) + vec.vz / 2;
        length *= 2;
    }
    length *= SquareRoot0(VectorNormal(&vec, &vec));
    perp.vx = vec.vz;
    perp.vy = 0;
    perp.vz = -vec.vx;
    VectorNormal(&perp, &perp);
    OuterProduct12(&vec, &perp, &cross);
    VectorNormal(&cross, &cross);
    arg1->m[0][0] = perp.vx;
    arg1->m[0][1] = perp.vy;
    arg1->m[0][2] = perp.vz;
    arg1->m[1][0] = cross.vx;
    arg1->m[1][1] = cross.vy;
    arg1->m[1][2] = cross.vz;
    arg1->m[2][0] = vec.vx;
    arg1->m[2][1] = vec.vy;
    arg1->m[2][2] = vec.vz;
    return length;
}

s32 func_800B53F8(SVECTOR *arg0, SVECTOR *arg1, MATRIX *arg2) {
    VECTOR delta;
    s32 ret;

    delta.vx = arg1->vx - arg0->vx;
    delta.vy = arg1->vy - arg0->vy;
    delta.vz = arg1->vz - arg0->vz;
    ret = func_800B51F8(&delta, arg2);
    delta.vx = -arg0->vx;
    delta.vy = -arg0->vy;
    delta.vz = -arg0->vz;
    // The translation words of the matrix are the first three words of a VECTOR.
    ApplyMatrixLV(arg2, &delta, (VECTOR *)arg2->t);
    return ret;
}

/**
 * @brief Compute 3D vector differences and initialize transformation data.
 *
 * Computes differences of 3 words at offsets 0x14, 0x18, 0x1C between
 * a1 and a0, stores them in a2 at the same offsets. Then calls three
 * transformation functions to finalize the setup.
 *
 * @param a0 Source position data.
 * @param a1 Target position data.
 * @param a2 Output delta structure.
 */
void func_800B54A0(MATRIX* arg0, MATRIX* arg1, MATRIX* arg2) {
    arg2->t[0] = arg1->t[0] - arg0->t[0];
    arg2->t[1] = arg1->t[1] - arg0->t[1];
    arg2->t[2] = arg1->t[2] - arg0->t[2];
    
    TransposeMatrix(arg0, arg2);
    ApplyMatrixLV(arg2, arg2->t, arg2->t);
    MulMatrix(arg2, arg1);
}

/**
 * @brief Compute coordinate differences and call ratan2.
 *
 * @param a0 First vector.
 * @param a1 Second vector.
 * @return Result of ratan2(dx, dy).
 */
s32 func_800B5528(SVECTOR *a0, SVECTOR *a1) {
    s32 dx = a0->vx - a1->vx;
    s32 dy = a0->vz - a1->vz;
    return ratan2(dx, dy);
}

static s32 func_800B555C(u16 arg0, u32 arg1) {
    s32 result;
    s32 i;

    result = 0;
    for (i = 0; i < 16; i++) {
        if ((arg0 >> i) & 1) {
            if (D_800E3D2C[i] != 0xFF) {
                result |= 1 << D_800E3D2C[i];
            }
        }
    }
    for (i = 0; i < 32; i++) {
        if (arg1 & (1 << i)) {
            if (D_800E3D3C[i] != 0xFF) {
                result |= 1 << D_800E3D3C[i];
            }
        }
    }
    return result;
}

s32 func_800B5604(BattleEffectSlot* arg0) {
    s32 mask;
    s32 ret;

    if (arg0->unk4 < 0x10) {
        mask = arg0->unk8;
        ret = 1;
        
        if (mask & 2) {
            ret = 3;
        } 
        
        else if (!(mask & 0x1000)) {
            if (mask & 0x01000000) {
                ret = 0x10;
            }
            
            else if (mask & 0x800000) {
                ret = 0x13;
            }
            
            else if (mask & 0x200000) {
                ret = 0x1D;
            }
            
            else if (mask & 0x41021) {
                   ret = 2;
            }
        }
        
        else {
            ret = 2;
        }
    } 
    
    else {
        ret = arg0->unk074->unk2;
    }
    
    return ret;
}

/**
 * @brief Update entity render state based on computed attribute.
 *
 * If entity byte at offset 4 is >= 16, returns immediately. Otherwise
 * calls func_800B5604 to compute the current attribute. Loads the
 * entity's render pointer at offset 0x74 and compares byte[3] and
 * byte[0] against the computed attribute:
 * - If byte[3] is non-zero and byte[0] matches, clears byte[3].
 * - If byte[3] is non-zero and byte[0] differs, sets byte[3] to attribute.
 * - If byte[3] is zero and byte[0] differs, calls func_800C2B88.
 *
 * @param a0 Pointer to entity structure.
 */
void func_800B56B8(BattleEffectSlot *a0) {
    EffectStruct *ptr;
    s32 attr;

    if (a0->unk4 >= 0x10) {
        return;
    }
    attr = func_800B5604(a0);
    ptr = a0->unk074;
    if (ptr->unk3 != 0) {
        if (ptr->unk0 == attr) {
            ptr->unk3 = 0;
        } else {
            ptr->unk3 = attr;
        }
    } else {
        if (ptr->unk0 != attr) {
            func_800C2B88(a0, attr);
        }
    }
}

void func_800B5748(BattleEffectSlot *arg0, s32 arg1) {
    u16 *dst;
    u16 *src;
    u16 color;
    s32 i;
    s32 level;
    s32 angle;
    s32 green;
    s32 red;
    s32 blue;
    RECT unused; // never used, but the match needs its stack space

    // D_800FA5F0 stays an s32 because other battle code adds byte counts to it and subtracts it from an address.
    // The buffer start is read from D_800FA5F0 again below, because keeping it in a local breaks the match.
    dst = (u16 *)D_800FA5F0;
    if (arg1 & BATTLE_SLOT_UNK8_FLAG_UNK10) {
        src = D_800F0868 + (arg0 - D_800EF2D0) * FUNC_800B5748_SLOT_COLORS;
        for (i = 0; i < FUNC_800B5748_SLOT_COLORS; i++) {
            color = *src++;
            red = color & 0x1F;
            green = color >> 4;
            blue = (color >> 10) & 0x1F;
            level = (blue + red + (green & 0x3E)) / 5 + 5;
            *dst++ = (level << 10) | ((level << 5) | 0x8000) | level;
        }
        D_800E3D5C.y = (arg0 - D_800EF2D0) * FUNC_800B5748_SLOT_ROWS + FUNC_800B9518_CLUT_Y;
        ((u16 *)D_800FA5F0)[0] = 0;
        ((u16 *)D_800FA5F0)[FUNC_800B5748_ROW_COLORS] = 0;
        func_800BB024(&D_800E3D5C, (u16 *)D_800FA5F0);
        D_800FA5F0 = (s32)dst;
    } else if (arg1 & BATTLE_SLOT_UNK8_FLAG_UNK400) {
        src = D_800F0868 + (arg0 - D_800EF2D0) * FUNC_800B5748_SLOT_COLORS;
        for (i = 0; i < FUNC_800B5748_SLOT_COLORS; i++) {
            color = *src++;
            red = color & 0x1F;
            green = color >> 4;
            blue = (color >> 10) & 0x1F;
            angle = ((blue + red + (green & 0x3E)) << 12) / 124;
            green = (angle * 25) >> 12;
            blue = (rsin(angle / 2) * 10) >> 12;
            *dst++ = (blue << 10) | ((green << 5) | 0x8000);
        }
        D_800E3D5C.y = (arg0 - D_800EF2D0) * FUNC_800B5748_SLOT_ROWS + FUNC_800B9518_CLUT_Y;
        ((u16 *)D_800FA5F0)[0] = 0;
        ((u16 *)D_800FA5F0)[FUNC_800B5748_ROW_COLORS] = 0;
        func_800BB024(&D_800E3D5C, (u16 *)D_800FA5F0);
        D_800FA5F0 = (s32)dst;
    } else {
        D_800E3D5C.y = (arg0 - D_800EF2D0) * FUNC_800B5748_SLOT_ROWS + FUNC_800B9518_CLUT_Y;
        func_800BB024(&D_800E3D5C, D_800F0868 + (arg0 - D_800EF2D0) * FUNC_800B5748_SLOT_COLORS);
    }
}

static void func_800B59CC(BattleEffectSlot *arg0, s32 arg1) {
    s32 flags;
    s32 newBits;
    s32 oldBits;
    s32 i;
    s32 mask;

    flags = arg1;
    newBits = (arg0->unk8 ^ flags) & flags;
    oldBits = (arg0->unk8 ^ flags) & ~flags;
    for (i = 0; i < 32; i++) {
        mask = 1 << i;
        if (newBits & mask) {
            arg0->unk088[i] = 0;
        }
    }
    if (newBits & (BATTLE_SLOT_UNK8_FLAG_UNK02 | BATTLE_SLOT_UNK8_FLAG_UNK08)) {
        flags &= ~BATTLE_SLOT_UNK8_FLAG_UNK800000;
    }
    if (newBits & BATTLE_SLOT_UNK8_FLAG_UNK400000) {
        if (arg0->unk4 < 0x10) {
            arg0->flags &= ~BATTLE_SLOT_FLAG_UNK02;
        } else {
            arg0->flags |= BATTLE_SLOT_FLAG_UNK10;
            func_800C63D4(arg0, 5);
            flags &= ~BATTLE_SLOT_UNK8_FLAG_UNK400000;
        }
    }
    if (arg0->unk4 < 0x10) {
        if ((newBits | oldBits) & (BATTLE_SLOT_UNK8_FLAG_UNK10 | BATTLE_SLOT_UNK8_FLAG_UNK400)) {
            func_800B5748(arg0, flags);
        }
        if (oldBits & BATTLE_SLOT_UNK8_FLAG_UNK02) {
            func_800C550C(arg0, 0, 0);
            arg0->flags |= BATTLE_SLOT_FLAG_UNK400;
        }
        if (newBits & BATTLE_SLOT_UNK8_FLAG_UNK1000) {
            func_800C550C(arg0, 0, 1);
        } else if (oldBits & BATTLE_SLOT_UNK8_FLAG_UNK1000) {
            func_800C550C(arg0, 0, 0);
        }
    }
    arg0->unk8 = flags;
}

static s32 func_800B5B48(func_800B5B48_arg0 *arg0) {
    BattleEffectSlot *slot;
    BattleEffectSlot *end;
    s32 mask;
    s32 val;

    slot = arg0->unkC;
    func_800B59CC(slot, arg0->unk10);
    mask = BATTLE_SLOT_UNK8_FLAG_UNK10 | BATTLE_SLOT_UNK8_FLAG_UNK20 | BATTLE_SLOT_UNK8_FLAG_UNK40 |
           BATTLE_SLOT_UNK8_FLAG_UNK80 | BATTLE_SLOT_UNK8_FLAG_UNK100 | BATTLE_SLOT_UNK8_FLAG_UNK400 |
           BATTLE_SLOT_UNK8_FLAG_UNK1000 | BATTLE_SLOT_UNK8_FLAG_UNK2000 | BATTLE_SLOT_UNK8_FLAG_UNK20000 |
           BATTLE_SLOT_UNK8_FLAG_UNK40000 | BATTLE_SLOT_UNK8_FLAG_UNK80000 | BATTLE_SLOT_UNK8_FLAG_UNK100000 |
           BATTLE_SLOT_UNK8_FLAG_UNK2000000;
    if (slot->unk02 & BATTLE_SLOT_UNK02_FLAG_UNK40) {
        mask = BATTLE_SLOT_UNK8_FLAG_UNK20 | BATTLE_SLOT_UNK8_FLAG_UNK40 | BATTLE_SLOT_UNK8_FLAG_UNK80 |
               BATTLE_SLOT_UNK8_FLAG_UNK100 | BATTLE_SLOT_UNK8_FLAG_UNK1000 | BATTLE_SLOT_UNK8_FLAG_UNK2000 |
               BATTLE_SLOT_UNK8_FLAG_UNK80000;
    }
    val = arg0->unk10 & ~mask;
    end = slot;
    // Reading unkC again instead of using end is needed for the match.
    slot = arg0->unkC->unk08C;
    while (1) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            func_800B59CC(slot, (slot->unk8 & mask) | val);
        }
        slot = slot->unk08C;
        if (slot == end) {
            break;
        }
        if (slot == NULL) {
            break;
        }
    }
    return 2;
}

/**
 * @brief Register entity callback or call initialization routine.
 *
 * If the entity's word at offset 0x8C is zero, calls func_800B59CC.
 * Otherwise registers func_800B5B48 as a callback via func_800B2C58,
 * storing the entity pointer and a1 into the result structure.
 *
 * @param a0 Entity pointer.
 * @param a1 Value to store at result offset 0x10.
 */
void func_800B5C10(BattleEffectSlot *a0, s32 a1) {
    if (a0->unk08C == NULL) {
        func_800B59CC(a0, a1);
    } else {
        u8 *result = func_800B2C58(func_800B5B48);
        *(s32 *)(result + 0xC) = (s32)a0;
        *(s32 *)(result + 0x10) = a1;
    }
}

/**
 * @brief Compute sprite attributes and apply to entity.
 *
 * Calls func_800B555C with a 16-bit truncated a1 and a2, then
 * combines the result with bits 24-25 from the entity's word at +8,
 * and passes it to func_800B5C10.
 *
 * @param a0 Entity pointer.
 * @param a1 Sprite parameter (truncated to 16-bit).
 * @param a2 Second sprite parameter.
 */
void func_800B5C70(BattleEffectSlot *a0, s32 a1, s32 a2) {
    s32 result = func_800B555C((u16)a1, a2);
    s32 val = a0->unk8 & 0x01800000;
    func_800B5C10(a0, val | result);
}

void func_800B5CB8(BattleEffectSlot *arg0) {
    s32 angle;

    if (arg0->unk8 & BATTLE_SLOT_UNK8_FLAG_UNK10) {
        if (arg0->unk4 < 16) {
            arg0->unk028.cv = D_800E3D10;
        } else {
            arg0->unk028.cv.r = 255;
            arg0->unk028.cv.g = 255;
            arg0->unk028.cv.b = 255;
        }
    } else if (arg0->unk8 & BATTLE_SLOT_UNK8_FLAG_UNK100000) {
        arg0->unk028.cv.r = D_800E3D10.r;
        arg0->unk028.cv.g = D_800E3D10.g;
        arg0->unk028.cv.b = D_800E3D10.b;
        arg0->unk028.cv.cd = 2;
        arg0->unk7 = 0;
    } else if (arg0->unk8 & (BATTLE_SLOT_UNK8_FLAG_UNK100 | BATTLE_SLOT_UNK8_FLAG_UNK400 | BATTLE_SLOT_UNK8_FLAG_UNK20000 | BATTLE_SLOT_UNK8_FLAG_UNK40000 | BATTLE_SLOT_UNK8_FLAG_UNK2000000)) {
        if (arg0->unk8 & BATTLE_SLOT_UNK8_FLAG_UNK400) {
            if (arg0->unk4 < 16) {
                arg0->unk028.cv = D_800E3D10;
                return;
            }
            angle = arg0->unk088[10]++;
            SetFarColor(0, 64, 0);
        } else if (arg0->unk8 & BATTLE_SLOT_UNK8_FLAG_UNK100) {
            angle = arg0->unk088[18]++;
            SetFarColor(192, 32, 32);
        } else if (arg0->unk8 & BATTLE_SLOT_UNK8_FLAG_UNK20000) {
            angle = arg0->unk088[17]++;
            SetFarColor(255, 192, 0);
        } else if (arg0->unk8 & BATTLE_SLOT_UNK8_FLAG_UNK40000) {
            angle = arg0->unk088[18]++;
            SetFarColor(32, 32, 32);
        } else if (arg0->unk8 & BATTLE_SLOT_UNK8_FLAG_UNK2000000) { // The original tests this last flag too and leaves angle unset if it is clear.
            angle = arg0->unk088[25]++;
            SetFarColor(160, 96, 192);
        }
        angle = ((angle << 7) - 1024) & 0xF80;
        DpqColor(&D_800E3D10, (rsin(angle) + 4096) / 4 + 2048, &arg0->unk028.cv);
        arg0->unk028.cv.cd = 0;
    }
}

static void func_800B5EC8(BattleEffectSlot *arg0) {
    s32 differs;
    u8 angle;

    if (arg0->unk02 & FUNC_800B6334_UNK2_FLAG_8) {
        return;
    }
    if (arg0->unk4 < 16) {
        if (arg0->unk074->unk0 == 19) {
            return;
        }
        differs = arg0->unk074->unk0 != arg0->unk074->unk2;
        /**
         * Value 16 returns when unk0 and unk2 are equal, every other value when they differ.
         * Nested ifs, flipping differs in its own statement, or a ternary into a local all
         * test once after the branches join, but the original tests each branch on its own,
         * and only this ternary compared against 0 compiles that way.
         */
        if ((arg0->unk074->unk0 == 16 ? differs ^ 1 : differs) != 0) {
            return;
        }
    } else if (arg0->unk074->unk0 != arg0->unk074->unk2 && arg0->unk074->unk0 != 8) {
        return;
    }
    if (arg0->unk8 & BATTLE_SLOT_UNK8_FLAG_UNK800) {
        angle = arg0->unk088[11];
        arg0->unk088[11] = angle + 1;
        RotMatrixY(angle << 8, &arg0->mtx);
    } else if (arg0->unk8 & BATTLE_SLOT_UNK8_FLAG_UNK04) {
        RotMatrixY(2048, &arg0->mtx);
    }
}

static void func_800B5FD0(func_800B5FD0_arg0 *arg0, s32 arg1, u32 arg2) {
    u8 text[3];
    u8 *digit;
    s32 pos;

    if (arg1 == FUNC_800B5FD0_ARG1_UNK_NEG1111) {
        return;
    }
    if (arg1 < 0) {
        arg1 = 0;
    }
    arg1 = (arg1 + 10) / 30;
    digit = text;
    if (arg1 >= 10) {
        pos = (arg0->unk2 << 16) | ((arg0->unk0 - 8) & 0xFFFF);
        *digit++ = arg1 / 10 + FUNC_800B5FD0_TEXT_UNK24;
        arg1 %= 10;
    } else {
        pos = (arg0->unk2 << 16) | ((arg0->unk0 - 4) & 0xFFFF);
    }
    digit[0] = arg1 + FUNC_800B5FD0_TEXT_UNK24;
    digit[1] = 0;
    func_800D0D54(&D_800FA5E8->ot[(arg0->unk4 >> 2) - 8], pos, text, arg2);
    func_800D0D54(D_800FA5E8->unk0000, pos, text, arg2 | FUNC_800D0D54_ARG3_FLAG_4000000);
}

void func_800B6100(BattleEffectSlot *arg0) {
    func_800B6100_scratch *scratch;
    SVECTOR unused; // never used, but the compiled code only matches the original with it

    scratch = func_800B3698(sizeof(func_800B6100_scratch));
    func_800B3960(arg0, 0xF0, 0x1000, &scratch->unk0);
    func_800B6A9C();
    scratch->unk8.arg.unk4 = RotTransPers(&scratch->unk0, &scratch->unk8.word, &scratch->unk10, &scratch->unk14);
    scratch->unk8.arg.unk2 -= 8;
    if (!(scratch->unk10 & (FUNC_800B6100_FLAG_20000 | FUNC_800B6100_FLAG_40000))) {
        if (arg0->unk8 & BATTLE_SLOT_UNK8_FLAG_UNK2000) {
            func_800B5FD0(&scratch->unk8.arg, D_800ED148.entities[arg0 - D_800EF2D0].perBit[12], 0xFFFFFF);
            scratch->unk8.arg.unk2 -= 8;
        }
        if (arg0->unk8 & BATTLE_SLOT_UNK8_FLAG_UNK80000) {
            func_800B5FD0(&scratch->unk8.arg, D_800ED148.entities[arg0 - D_800EF2D0].perBit[10], 0xFF);
        }
    }
    func_800B36B8(sizeof(func_800B6100_scratch));
}

static void func_800B6270(BattleEffectSlot *arg0) {
    u8 angle;

    if (arg0->unk02 & FUNC_800B6334_UNK2_FLAG_8) {
        return;
    }
    if (arg0->unk074->unk0 != arg0->unk074->unk2 && arg0->unk074->unk0 != 8) {
        return;
    }
    if (!(arg0->unk8 & BATTLE_SLOT_UNK8_FLAG_UNK200)) {
        return;
    }
    angle = arg0->unk088[9];
    arg0->unk088[9] = angle + 1;
    arg0->pos.pad = (-((rsin(angle << 8) + 0x1000) / 2 * 100) >> 12) - 200;
}

void func_800B6334(BattleEffectSlot *arg0) {
    s32 i;

    arg0->pos.pad = 0;
    if (!(arg0->flags & BATTLE_SLOT_FLAG_UNK800)) {
        if (arg0->unk8 & (BATTLE_SLOT_UNK8_FLAG_UNK10 | BATTLE_SLOT_UNK8_FLAG_UNK100 | BATTLE_SLOT_UNK8_FLAG_UNK400 | BATTLE_SLOT_UNK8_FLAG_UNK20000 | BATTLE_SLOT_UNK8_FLAG_UNK40000 | BATTLE_SLOT_UNK8_FLAG_UNK100000 | BATTLE_SLOT_UNK8_FLAG_UNK2000000)) {
            func_800B5CB8(arg0);
        } else {
            arg0->unk028.cv = D_800E3D10;
        }
    }
    if (!(arg0->flags & BATTLE_SLOT_FLAG_UNK2000) && (arg0->unk8 & (BATTLE_SLOT_UNK8_FLAG_UNK800 | BATTLE_SLOT_UNK8_FLAG_UNK04))) {
        func_800B5EC8(arg0);
    }
    if (!(arg0->flags & BATTLE_SLOT_FLAG_UNK1000) && (arg0->unk8 & BATTLE_SLOT_UNK8_FLAG_UNK200)) {
        func_800B6270(arg0);
    }
    if (!(D_800EEC5C & (D_800EEC5C_FLAG_400 | BATTLE_STATE_UNK010))) {
        // The original tests flags and unk02 with one word load.
        if (!(*(u32 *)&arg0->flags & (BATTLE_SLOT_FLAG_UNK4000 | BATTLE_SLOT_FLAG_UNK04)) && (arg0->unk8 & (BATTLE_SLOT_UNK8_FLAG_UNK2000 | BATTLE_SLOT_UNK8_FLAG_UNK80000))) {
            func_800B6100(arg0);
        }
        if (arg0->unk8 & (BATTLE_SLOT_UNK8_FLAG_UNK20 | BATTLE_SLOT_UNK8_FLAG_UNK40 | BATTLE_SLOT_UNK8_FLAG_UNK80 | BATTLE_SLOT_UNK8_FLAG_UNK100 | BATTLE_SLOT_UNK8_FLAG_UNK1000)) {
            if (!(arg0->flags & BATTLE_SLOT_FLAG_UNK04)) {
                for (i = 0; i < 32; i++) {
                    if (arg0->unk8 & (BATTLE_SLOT_UNK8_FLAG_UNK20 | BATTLE_SLOT_UNK8_FLAG_UNK40 | BATTLE_SLOT_UNK8_FLAG_UNK80 | BATTLE_SLOT_UNK8_FLAG_UNK100 | BATTLE_SLOT_UNK8_FLAG_UNK1000) & (1 << i)) {
                        arg0->unk088[i] = func_800C9628(arg0, i, arg0->unk088[i]);
                    }
                }
            }
        }
    }
}

/**
 * @brief Call func_800B2B68 if D_800EF72C pointer is non-null.
 *
 * Reads the pointer stored in D_800EF72C and calls func_800B2B68
 * with it if non-zero.
 */
void func_800B64E0(void) {
    func_800B2A84_List *pool = D_800EF72C;
    if (pool != NULL) {
        func_800B2B68(pool);
    }
}

void func_800B650C(void) {
    s32 i;
    u8 *byte;

    D_800EF72C = NULL;
    D_800EF734 = 0;
    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_0 = 0;
        D_800EF738[i].unk001_1 = 0;
        D_800EF738[i].unk001_2 = 0;
        D_800EF738[i].unk018 = D_800EF738[i].unk004;
        D_800EF738[i].level = 0;
        // The match needs the address in a local: a direct store shares the entry's base register.
        byte = &D_800EF738[i].unk021;
        *byte = 0;
    }
    D_800EF7E8 = 0;
}

s32 func_800B6584(func_800B6764_handler *arg0) {
    func_800B6764_arg0 *entry;
    s32 i;

    entry = arg0->unk10;
    switch (arg0->unkD) {
    case 0:
        FlushInstructionCache();
        func_800C5304(entry->unk8, func_8013E000);
        D_800EF738[0].unk000 = entry->unk8;
        arg0->unkD++;
        break;
    case 1:
        if (D_800F1B90 >= 0) {
            func_8013E000(0);
            func_80099FA0();
            D_800EEC5C |= BATTLE_STATE_UNK008;
            func_8013E000(1);
            D_800EF728 = (u16 *)D_800FA5F0; // D_800FA5F0 holds a pointer in a word
            D_800EF728[0] = 0;
            for (i = 1; i < D_800EF728_COUNT; i++) {
                D_800EF728[i] = D_800EF728_FILL;
            }
            D_800FA5F0 += D_800EF728_COUNT * sizeof(u16);
            func_800BB024(&D_800E3D68, D_800EF728);
            arg0->unkD++;
        }
        break;
    case 2:
        arg0->unkD++;
        break;
    case 3:
        entry->unk1 = 0xFF;
        return 2;
    }
    return 0;
}

s32 func_800B66E0(func_800B6764_handler *arg0) {
    func_800B6764_arg0 *entry;

    entry = arg0->unk10;
    switch (arg0->unkD) {
    case 0:
        D_800EF72C = func_8013E000(2);
        arg0->unkD++;
    case 1:
        entry->unk1 = 0xFF;
        func_800B8F4C(0xF);
        return 2;
    default:
        return 0;
    }
}

s32 func_800B6764(func_800B6764_arg0 *arg0) {
    func_800B6764_handler *handler;

    switch (arg0->unk2) {
    case 0x3EA:
        handler = func_800B853C(func_800B6584);
        break;
    case 0x3EB:
        handler = func_800B853C(func_800B66E0);
        break;
    }
    // The original has no default case, so any other value writes through an unset handler.
    handler->unkD = 0;
    handler->unk10 = arg0;
    return 8;
}

void func_800B67D4(void) {
    D_800E3D80 = D_800E3D70;
    D_800E3D88 = D_800E3D78;
    D_800F02EA = D_800FA500;
    D_800F02B8 = D_800F02A0;
}

static void func_800B6858(s32 arg0) {
    VECTOR *vec;

    vec = func_800B3698(sizeof(VECTOR));
    vec->vx = D_800E3D70.vx - D_800E3D78.vx;
    vec->vy = D_800E3D70.vy - D_800E3D78.vy;
    vec->vz = D_800E3D70.vz - D_800E3D78.vz;
    VectorNormal(vec, vec);
    D_800E3D70.vx += (vec->vx * arg0) >> 12;
    D_800E3D70.vy += (vec->vy * arg0) >> 12;
    D_800E3D70.vz += (vec->vz * arg0) >> 12;
    func_800B36B8(sizeof(VECTOR));
}

void func_800B6954(void) {
    func_800B6954_work *work;

    if (D_800F02A0 != 0) {
        work = func_800B3698(0x38);
        work->unk0.vy = 0;
        work->unk0.vx = 0;
        work->unk0.vz = D_800F02A0;
        RotMatrixYXZ(&work->unk0, &work->unk18);
        ApplyMatrixSV(&work->unk18, &D_800E3D70, &work->unk8);
        ApplyMatrixSV(&work->unk18, &D_800E3D78, &work->unk10);
        D_800F02F0 = func_800B53F8(&work->unk8, &work->unk10, &D_800F02C8);
        MulMatrix0(&D_800F02C8, &work->unk18, &D_800F02C8);
        func_800B36B8(0x38);
    } else {
        D_800F02F0 = func_800B53F8(&D_800E3D70, &D_800E3D78, &D_800F02C8);
    }
    D_800F02C8.t[0] += D_800F02C0.unk0;
    D_800F02C8.t[1] += D_800F02C0.unk2;
    D_800F02C8.t[2] += D_800F02C0.unk4;
    D_800F02C0.unk4 = 0;
    D_800F02C0.unk2 = 0;
    D_800F02C0.unk0 = 0;
}

/**
 * @brief Call func_800B3650 with D_800F02C8 as the argument.
 */
void func_800B6A9C(void) {
    func_800B3650(&D_800F02C8);
}

/**
 * @brief Compose @c D_800F02C8 with @p a0 via stack buffer and submit.
 *
 * @param a0 Right-hand matrix passed to @c CompMatrix.
 */
static void func_800B6AC0(MATRIX *a0) {
    MATRIX m;
    CompMatrix(&D_800F02C8, a0, &m);
    func_800B3650(&m);
}

static void func_800B6AF4(s16 *arg0, s16 *arg1, s16 *arg2, u8 arg3, s16 *arg4, s16 *arg5, s16 *arg6) {
    func_800B6AF4_work *work;
    MATRIX *mtx;

    if (arg3 == FUNC_800B6AF4_ARG3_UNKFB) {
        *arg4 = *arg0;
        *arg5 = *arg1;
        *arg6 = *arg2;
        return;
    }
    work = func_800B3698(sizeof(func_800B6AF4_work));
    mtx = func_800C0AE4(arg3, &work->unk8);
    if (mtx != NULL) {
        if (!(D_800EEC5C & D_800EEC5C_FLAG_20)) {
            work->unk0.vx = *arg0;
        } else {
            work->unk0.vx = -*arg0;
        }
        work->unk0.vy = *arg1;
        work->unk0.vz = *arg2;
        ApplyMatrixSV(mtx, &work->unk0, &work->unk0);
        *arg4 = work->unk0.vx + mtx->t[0];
        *arg5 = work->unk0.vy + mtx->t[1];
        *arg6 = work->unk0.vz + mtx->t[2];
    } else {
        *arg4 = *arg0;
        *arg5 = *arg1;
        if (!(D_800EEC5C & D_800EEC5C_FLAG_20)) {
            *arg6 = *arg2;
        } else {
            *arg6 = -*arg2;
        }
    }
    func_800B36B8(sizeof(func_800B6AF4_work));
}

static void func_800B6C98(s16 *arg0, u8 arg1, u8 arg2, s32 arg3, SVECTOR *arg4) {
    func_800B6C98_work *work;

    work = func_800B3698(sizeof(func_800B6C98_work));
    func_800B6AF4(arg0, arg0 + 1, arg0 + 2, arg1, work->unk0.half, &work->unk0.half[1], &work->unk0.half[2]);
    func_800B6AF4(arg0, arg0 + 1, arg0 + 2, arg2, work->unk8.half, &work->unk8.half[1], &work->unk8.half[2]);
    LoadAverageShort12(&work->unk0.sv, &work->unk8.sv, 0x1000 - arg3, arg3, arg4);
    func_800B36B8(sizeof(func_800B6C98_work));
}

/**
 * @brief Decode a compressed index value.
 *
 * If bit 12 of a0 is set, uses the lower 12 bits as an index into the
 * D_800F0290 halfword table. Otherwise sign-extends a0 to 16 bits.
 *
 * @param a0 Compressed value with bit 12 as format flag.
 * @return Decoded signed 16-bit value.
 */
s16 func_800B6D88(s32 a0) {
    if (a0 & 0x1000) {
        return D_800F0290[a0 & 0xFFF];
    }
    return (s16)a0;
}

static s16 *func_800B6DBC(s16 *arg0, func_800B7C48_entry *arg1) {
    s16 count;
    s32 total;
    s32 mode;
    u16 v;

    if (*arg0 == -1) {
        return NULL;
    }
    count = total = 0;
    arg1->unk0.half[1] = *arg0++;

    mode = arg1->unk0.word >> FUNC_800B7C48_ENTRY_UNK0_BITS22_SHIFT & FUNC_800B7C48_ENTRY_UNK0_BITS22_MASK;
    switch (mode) {
    case 1:
        arg1->unk6 = FUNC_800B6DBC_UNK200;
        arg1->unk4 = FUNC_800B6DBC_UNK200;
        break;
    case 2:
        v = *arg0++;
        arg1->unk6 = v;
        arg1->unk4 = v;
        break;
    case 3:
        arg1->unk4 = *arg0++;
        arg1->unk6 = *arg0++;
        break;
    }

    switch (arg1->unk0.byte[3] & FUNC_800B7C48_ENTRY_UNK0_BITS24_MASK) {
    case 0:
        v = D_800F02A0;
        arg1->unkA = v;
        arg1->unk8 = v;
        break;
    case 1:
        arg1->unkA = 0;
        arg1->unk8 = 0;
        break;
    case 2:
        v = *arg0++;
        arg1->unkA = v;
        arg1->unk8 = v;
        break;
    case 3:
        arg1->unk8 = *arg0++;
        arg1->unkA = *arg0++;
        break;
    }

    switch (arg1->unk0.half[1] & FUNC_800B7C48_ENTRY_UNK0_BIT16) {
    case 0:
        while (*arg0 >= 0) {
            arg1->unk24[count] = total;
            total += (u16)*arg0++ << 4; // the cast is needed for the match
            arg1->unk124[count] = *arg0++;
            arg1->unk64[count] = *arg0++;
            arg1->unkA4[count] = *arg0++;
            arg1->unkE4[count] = *arg0++;
            arg1->unk204[count] = *arg0++;
            arg1->unk144[count] = *arg0++;
            arg1->unk184[count] = *arg0++;
            arg1->unk1C4[count] = *arg0++;
            count++;
        }
        break;
    case 1:
        while (*arg0 >= 0) {
            arg1->unk24[count] = total;
            total += (u16)*arg0++ << 4; // the cast is needed for the match
            func_800B6AF4(arg0 + 1, arg0 + 2, arg0 + 3, arg0[0], &arg1->unk64[count], &arg1->unkA4[count],
                          &arg1->unkE4[count]);
            func_800B6AF4(arg0 + 5, arg0 + 6, arg0 + 7, arg0[4], &arg1->unk144[count], &arg1->unk184[count],
                          &arg1->unk1C4[count]);
            arg0 += 8;
            arg1->unk204[count] = FUNC_800B6AF4_ARG3_UNKFB;
            arg1->unk124[count] = FUNC_800B6AF4_ARG3_UNKFB;
            count++;
        }
        break;
    }

    if (count >= 3) {
        func_800B81B4(arg1->unk24, arg1->unk64, arg1->unkA4, arg1->unkE4, count, arg1->unk224, arg1->unk2A4,
                      arg1->unk324);
        func_800B81B4(arg1->unk24, arg1->unk144, arg1->unk184, arg1->unk1C4, count, arg1->unk3A4, arg1->unk424,
                      arg1->unk4A4);
    }
    if ((arg1->unk0.word & FUNC_800B7C48_ENTRY_UNK0_BITS17_MASK) == FUNC_800B7C48_ENTRY_UNK0_BITS17_15) {
        func_800B67D4();
    }
    arg1->unk0.fields.unk1 = count;
    arg1->unkE = total;
    arg1->unkC = 0;
    return arg0 + 1;
}

s32 func_800B717C(s32 arg0, func_800B717C_arg1 arg1) {
    s32 result = arg0;
    s32 i;

    if (arg1.unk1 > 0) {
        for (i = 0; i < arg1.unk1; i++) {
            result = rsin(result / 4);
        }
        return result;
    } else if (arg1.unk1 < 0) {
        // the loop counts down to match the original
        for (i = 0; i > arg1.unk1; i--) {
            result = ONE - rcos(result / 4);
        }
    }
    return result;
}

#ifdef NON_MATCHING
s32 func_800B724C(func_800B789C_node *arg0) {
    func_800B7C48_entry *entry;
    func_800B724C_vec *out;
    s32 i;
    s32 j;
    s16 lower;
    s32 t;
    s32 frame;

    entry = arg0->unkC;
    while (entry->unkC >= entry->unkE) {
        entry->unk10 = func_800B6DBC(entry->unk10, entry);
        if (entry->unk10 == NULL) {
            D_800F02F4.hw &= ~(1 << entry->unk0.fields.unk0);
            entry->unk0.fields.unk0 = -1;
            return 2;
        }
    }
    out = func_800B3698(sizeof(func_800B724C_vec));
    switch (entry->unk0.fields.unk1) {
    case 1:
        if (!entry->unk0.fields.unk2.unk0 || entry->unkC == 0) {
            func_800B6AF4(entry->unk64, entry->unkA4, entry->unkE4, entry->unk124[0],
                          entry->unk14.half, entry->unk14.half + 1, entry->unk14.half + 2);
            func_800B6AF4(entry->unk144, entry->unk184, entry->unk1C4, entry->unk204[0],
                          entry->unk1C.half, entry->unk1C.half + 1, entry->unk1C.half + 2);
        }
        break;
    case 2:
        if (entry->unkC < entry->unk24[1]) {
            t = func_800B717C((entry->unkC << 12) / entry->unk24[1], entry->unk0.fields.unk2);
            out->unk0.vec.unk0 = entry->unk64[0] + ((entry->unk64[1] - entry->unk64[0]) * t >> 12);
            out->unk0.vec.unk2 = entry->unkA4[0] + ((entry->unkA4[1] - entry->unkA4[0]) * t >> 12);
            out->unk0.vec.unk4 = entry->unkE4[0] + ((entry->unkE4[1] - entry->unkE4[0]) * t >> 12);
            if (entry->unk124[0] != entry->unk124[1]) {
                func_800B6C98(out->unk0.half, entry->unk124[0], entry->unk124[1], t, &entry->unk14.sv);
            } else {
                func_800B6AF4(out->unk0.half, out->unk0.half + 1, out->unk0.half + 2, entry->unk124[0],
                              entry->unk14.half, entry->unk14.half + 1, entry->unk14.half + 2);
            }
            out->unk0.vec.unk0 = entry->unk144[0] + ((entry->unk144[1] - entry->unk144[0]) * t >> 12);
            out->unk0.vec.unk2 = entry->unk184[0] + ((entry->unk184[1] - entry->unk184[0]) * t >> 12);
            out->unk0.vec.unk4 = entry->unk1C4[0] + ((entry->unk1C4[1] - entry->unk1C4[0]) * t >> 12);
            if (entry->unk204[0] != entry->unk204[1]) {
                func_800B6C98(out->unk0.half, entry->unk204[0], entry->unk204[1], t, &entry->unk1C.sv);
            } else {
                func_800B6AF4(out->unk0.half, out->unk0.half + 1, out->unk0.half + 2, entry->unk204[0],
                              entry->unk1C.half, entry->unk1C.half + 1, entry->unk1C.half + 2);
            }
        } else {
            out->unk0.vec.unk0 = entry->unk64[1];
            out->unk0.vec.unk2 = entry->unkA4[1];
            out->unk0.vec.unk4 = entry->unkE4[1];
            func_800B6AF4(out->unk0.half, out->unk0.half + 1, out->unk0.half + 2, entry->unk124[1],
                          entry->unk14.half, entry->unk14.half + 1, entry->unk14.half + 2);
            out->unk0.vec.unk0 = entry->unk144[1];
            out->unk0.vec.unk2 = entry->unk184[1];
            out->unk0.vec.unk4 = entry->unk1C4[1];
            func_800B6AF4(out->unk0.half, out->unk0.half + 1, out->unk0.half + 2, entry->unk204[1],
                          entry->unk1C.half, entry->unk1C.half + 1, entry->unk1C.half + 2);
        }
        break;
    default:
        t = func_800B717C((entry->unkC << 12) / entry->unkE, entry->unk0.fields.unk2);
        frame = entry->unkE * t >> 12;
        i = entry->unk0.fields.unk1 - 1;
        if (frame < entry->unk24[i]) {
            func_800B8248(frame, entry->unk24, entry->unk64, entry->unkA4, entry->unkE4,
                          entry->unk0.fields.unk1, entry->unk224, entry->unk2A4, entry->unk324, &out->unk0.vec);
            func_800B8248(frame, entry->unk24, entry->unk144, entry->unk184, entry->unk1C4,
                          entry->unk0.fields.unk1, entry->unk3A4, entry->unk424, entry->unk4A4, &out->unk8.vec);
            j = 0;
            while (frame >= entry->unk24[j]) {
                j++;
            }
            lower = entry->unk24[j - 1];
            t = ((frame - lower) << 12) / (entry->unk24[j] - lower);
            if (entry->unk124[j] != entry->unk124[j - 1]) {
                func_800B6C98(out->unk0.half, entry->unk124[j - 1], entry->unk124[j], t, &entry->unk14.sv);
            } else {
                func_800B6AF4(out->unk0.half, out->unk0.half + 1, out->unk0.half + 2, entry->unk124[j],
                              entry->unk14.half, entry->unk14.half + 1, entry->unk14.half + 2);
            }
            if (entry->unk204[j] != entry->unk204[j - 1]) {
                func_800B6C98(out->unk8.half, entry->unk204[j - 1], entry->unk204[j], t, &entry->unk1C.sv);
            } else {
                func_800B6AF4(out->unk8.half, out->unk8.half + 1, out->unk8.half + 2, entry->unk204[j],
                              entry->unk1C.half, entry->unk1C.half + 1, entry->unk1C.half + 2);
            }
        } else {
            func_800B6AF4(&entry->unk64[i], &entry->unkA4[i], &entry->unkE4[i], entry->unk124[i],
                          entry->unk14.half, entry->unk14.half + 1, entry->unk14.half + 2);
            func_800B6AF4(&entry->unk144[i], &entry->unk184[i], &entry->unk1C4[i], entry->unk204[i],
                          entry->unk1C.half, entry->unk1C.half + 1, entry->unk1C.half + 2);
        }
        break;
    }
    if (!(D_800EEC5C & (BATTLE_STATE_UNK100 | BATTLE_STATE_UNK001))) {
        entry->unkC += 16;
    }
    t = (entry->unkC << 12) / entry->unkE;
    D_800FA500 = entry->unk4 + ((entry->unk6 - entry->unk4) * t >> 12);
    D_800F02A0 = entry->unk8 + ((entry->unkA - entry->unk8) * t >> 12);
    func_800B36B8(sizeof(func_800B724C_vec));
    return 0;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object10", func_800B724C);
#endif

void func_800B789C(u16 *arg0, s32 arg1) {
    func_800B789C_node *task;
    func_800B7C48_entry *entry;
    s16 *base;
    s32 idx;
    s32 i;

    if (arg0 != NULL) {
        idx = (arg1 >> 4) & 0xF;
        if (idx < *arg0) {
            arg1 &= 7;
            // arg0 holds a halfword count, then byte offsets to halfword tables.
            base = (s16 *)((u8 *)arg0 + arg0[idx + 1]);
            if ((D_800F02F4.hw & 0xFF00) == 0) {
                D_800EF724 |= D_800EF724_FLAG_8000;
            }
            task = func_800B2A84(&D_800F0278, func_800B724C);
            if (task != NULL) {
                entry = D_800EF828;
                for (i = 0; i < D_800EF828_COUNT; i++) {
                    if (entry->unk0.fields.unk0 == -1) {
                        break;
                    }
                    entry++;
                }
                task->unkC = entry;
                entry->unk0.fields.unk0 = arg1;
                D_800F0288 = entry;
                entry->unkE = 0;
                entry->unkC = 0;
                D_800F02E8 = 0;
                entry->unk10 = base + base[arg1];
                D_800F02F4.hw |= 1 << arg1;
            }
        }
    }
}

void func_800B79B8(void) {
    if (!(D_800EEC5C & (BATTLE_STATE_UNK100 | BATTLE_STATE_UNK001))) {
        func_800C3B6C();
    }
    func_800B2B68(&D_800F0278);
    if (D_800F02F4.hw != 0 && !(D_800EF724 & D_800EF724_FLAG_8000) && func_800CECC8() == 1) {
        D_800F02E8 = 0x1000;
    }
    if (D_800F02E8 == 0) {
        if (D_800F02F4.hw & ~D_800F02F4_FLAG_2000) {
            D_800F02B0 = D_800F0288->unk14.sv;
            D_800E3D70 = D_800F02B0;
            D_800F02A8 = D_800F0288->unk1C.sv;
            D_800E3D78 = D_800F02A8;
        }
    } else if (D_800F02E8 < 0x1000) {
        LoadAverageShort12(&D_800F0288->unk14.sv, &D_800E3D80, 0x1000 - D_800F02E8, D_800F02E8, &D_800E3D70);
        LoadAverageShort12(&D_800F0288->unk1C.sv, &D_800E3D88, 0x1000 - D_800F02E8, D_800F02E8, &D_800E3D78);
        D_800FA500 = D_800F0288->unk6 + ((D_800F02EA - D_800F0288->unk6) * D_800F02E8 >> 12);
    } else {
        D_800E3D70 = D_800E3D80;
        D_800E3D78 = D_800E3D88;
        D_800F02E8 = 0;
        D_800FA500 = D_800F02EA;
        D_800F02A0 = D_800F02B8;
    }
}

void func_800B7C48(void) {
    s32 i;

    func_800C3C00();
    func_800B2A00(&D_800F0278, D_800EF7F8, 16, 2);
    for (i = 0; i < D_800EF828_COUNT; i++) {
        D_800EF828[i].unk0.fields.unk0 = -1;
    }
    for (i = 0; i < D_800F0290_CLEAR_COUNT; i++) {
        D_800F0290[i] = 0;
    }
    D_800F02F4.hw = 0;
    D_800F0288 = NULL;
    D_800F02E8 = 0x1000;
    D_800F1A1C = 0;
    D_800F1A24 = 0;
    D_800F1A2C = 0;
    // Stored from the last field to the first because the forward order does not match.
    D_800F02C0.unk4 = 0;
    D_800F02C0.unk2 = 0;
    D_800F02C0.unk0 = 0;
    D_800F02A0 = 0;
    D_800F02EC = 1;
}

/** @brief Raise @ref BATTLE_STATE_UNK100 when @p on, lower it otherwise. */
void func_800B7D20(s32 on) {
    if (on != 0) {
        D_800EEC5C |= BATTLE_STATE_UNK100;
    } else {
        D_800EEC5C &= ~BATTLE_STATE_UNK100;
    }
}

void func_800B7D58(s16 *arg0, s16 *arg1, float *arg2, s32 arg3) {
    float h[32];
    float d[32];
    float t;
    s32 i;

    arg2[0] = 0;
    arg2[arg3 - 1] = 0;
    for (i = 0; i < arg3 - 1; i++) {
        h[i] = arg0[i + 1] - arg0[i];
        d[i + 1] = (arg1[i + 1] - arg1[i]) / h[i];
    }
    arg2[1] = d[2] - d[1] - h[0] * arg2[0];
    d[1] = (arg0[2] - arg0[0]) * 2;
    for (i = 1; i < arg3 - 2; i++) {
        t = h[i] / d[i];
        arg2[i + 1] = d[i + 2] - d[i + 1] - arg2[i] * t;
        d[i + 1] = (arg0[i + 2] - arg0[i]) * 2 - h[i] * t;
    }
    arg2[arg3 - 2] = arg2[arg3 - 2] - h[arg3 - 2] * arg2[arg3 - 1];
    for (i = arg3 - 2; i > 0; i--) {
        arg2[i] = (arg2[i] - h[i] * arg2[i + 1]) / d[i];
    }
}

s32 func_800B7FD4(s16 arg0, s16 *arg1, s16 *arg2, float *arg3, s32 arg4) {
    s32 low;
    s32 high;
    s32 mid;
    float dx;
    float t;
    float z0;
    float z1;
    float res;

    low = 0;
    high = arg4 - 1;
    while (low < high) {
        mid = (low + high) / 2;
        if (arg1[mid] < arg0) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    if (low > 0) {
        low--;
    }
    dx = arg1[low + 1] - arg1[low];
    t = arg0 - arg1[low];
    z1 = arg3[low + 1];
    z0 = arg3[low];
    res = ((z1 - z0) * t / dx + z0 * 3.0f) * t;
    res = (res + ((arg2[low + 1] - arg2[low]) / dx - (z0 + z0 + z1) * dx)) * t;
    return res + arg2[low];
}

static void func_800B81B4(s16 *arg0, s16 *arg1, s16 *arg2, s16 *arg3, s32 arg4, float *arg5, float *arg6,
                          float *arg7) {
    func_800B7D58(arg0, arg1, arg5, arg4);
    func_800B7D58(arg0, arg2, arg6, arg4);
    func_800B7D58(arg0, arg3, arg7, arg4);
}

static func_800B7C48_vec *func_800B8248(s16 arg0, s16 *arg1, s16 *arg2, s16 *arg3, s16 *arg4, s32 arg5,
                                         float *arg6, float *arg7, float *arg8, func_800B7C48_vec *arg9) {
    arg9->unk0 = func_800B7FD4(arg0, arg1, arg2, arg6, arg5);
    arg9->unk2 = func_800B7FD4(arg0, arg1, arg3, arg7, arg5);
    arg9->unk4 = func_800B7FD4(arg0, arg1, arg4, arg8, arg5);
    return arg9;
}

static s32 func_800B8314(void) {
    func_800B8754_entry *entry;
    s32 count;
    s32 i;
    u8 result;

    count = func_800B872C(&D_800F02F8);
    for (i = 0; i < count; i++) {
        entry = func_800B87E4(&D_800F02F8);
        result = entry->unk1 & FUNC_800B8754_ENTRY_UNK1_LOW;
        if (*D_800E3DA0 < entry->unk1) {
            if (result == 0) {
                /**
                 * The fields from offset 8 on are laid out differently for each
                 * range of unk2, so each handler reads the record through its own
                 * view of it.
                 */
                if (entry->unk2 >= FUNC_800B8314_RANGE_A_FIRST && entry->unk2 <= FUNC_800B8314_RANGE_A_LAST) {
                    result = func_800B28C8(entry);
                } else if (entry->unk2 >= FUNC_800B8314_RANGE_B_FIRST && entry->unk2 <= FUNC_800B8314_RANGE_B_LAST) {
                    result = func_800B4E54((func_800B4E54_arg0 *)entry);
                } else if (entry->unk2 >= FUNC_800B8314_RANGE_C_FIRST && entry->unk2 <= FUNC_800B8314_RANGE_C_LAST) {
                    result = func_800B6764((func_800B6764_arg0 *)entry);
                }
                D_800E3DA0++;
            }
            if (result == FUNC_800B4E54_RESULT_15) {
                func_800B8838(&D_800F02F8);
                D_800E3DA4 = 0;
                D_800E3DA5 = 0;
                D_800E3DA0--;
            } else {
                *D_800E3DA0 = entry->unk1 & FUNC_800B8754_ENTRY_UNK1_HIGH;
                entry->unk1 = (entry->unk1 & FUNC_800B8754_ENTRY_UNK1_HIGH) | (result & FUNC_800B8754_ENTRY_UNK1_LOW);
                D_800E3DA4 = entry->unk2;
                D_800E3DA5 = entry->unk0;
            }
        }
        if (result != FUNC_800B4E54_RESULT_15) {
            func_800B8810(&D_800F02F8);
        }
    }
    return 0;
}

/**
 * @brief Initialize sound system buffers and register playback handler.
 *
 * Calls func_800B86C0 to set up the primary audio buffer, func_800B2A00
 * to initialize D_800F05C8 with D_800F0578 entries, and func_800B2A84 to
 * register func_800B8314 as the playback callback.
 *
 * @return Pointer to D_800F05C8 buffer.
 */
u8 *func_800B84C8(void) {
    u8 *buf;
    func_800B86C0(&D_800F02F8, &D_800F0308, D_800F0408, 0x1E);
    buf = D_800F05C8;
    func_800B2A00(buf, D_800F0578, 0x14, 4);
    func_800B2A84(buf, func_800B8314);
    return buf;
}

/**
 * @brief Allocate from D_800F05C8 and clear byte at offset 0xD.
 *
 * @param task Per-frame step installed on the new task.
 */
void *func_800B853C(void *task) {
    u8 *result = func_800B2A84(D_800F05C8, task);
    result[0xD] = 0;
    return result;
}

SoundCmd *func_800B8564(s16 arg0, u8 arg1, BattleEntity *arg2) {
    func_800B8754_entry *entry;
    s32 count;
    s32 i;

    if (arg0 == 0x6B) {
        count = func_800B872C(&D_800F02F8);
        for (i = 0; i < count; i++) {
            entry = func_800B87E4(&D_800F02F8);
            if (entry->unk2 >= FUNC_800B8314_RANGE_B_FIRST && entry->unk2 <= FUNC_800B8314_RANGE_B_LAST &&
                (entry->unk1 & 0xF) == 0 && entry->unk1 <= arg1) {
                func_800B8838(&D_800F02F8);
            } else {
                func_800B8810(&D_800F02F8);
            }
        }
        return NULL;
    }
    entry = func_800B8798(&D_800F02F8, arg1 & 0xF0);
    if (entry != NULL) {
        entry->unk2 = arg0;
        entry->unk4.entity = arg2;
        entry->unk0 = D_800E3DA6++;
    } else {
        StopCallback();
        ResetGraph(0);
        SetDispMask(1);
        SystemError(0x59, 2);
    }
    // When no entry was free the original still returns the address of unk8 in a NULL entry.
    return &PSX_NULLABLE(entry)->unk8.cmd;
}

/**
 * @brief Initialize a linked list structure and clear data entries.
 *
 * Sets up the header fields (head pointer, zero field, data pointer,
 * count), calls func_800B8870 to initialize the list, then clears
 * byte at offset 1 for each entry (stride 0xC).
 *
 * @param a0 Pointer to the list header structure.
 * @param a1 Head pointer to store and pass to func_800B8870.
 * @param a2 Data array pointer.
 * @param a3 Number of entries.
 */
void func_800B86C0(func_800B8798_arg0 *a0, func_800B88A0_arg0 *a1, func_800B8754_entry *a2, s32 a3) {
    func_800B8754_entry *ptr;
    s32 i;

    a0->unk0 = a1;
    a0->unk4 = NULL;
    a0->unk8 = a2;
    a0->unkC = a3;
    func_800B8870(a1, a3);
    if (a3 > 0) {
        i = 0;
        ptr = a2;
        do {
            ptr->unk1 = 0;
            i++;
            ptr++;
        } while (i < a3);
    }
}


int func_800B872C(func_800B8798_arg0 *arg0) {
    return func_800B8B60(arg0->unk0, &arg0->unk4);
}


static func_800B8754_entry *func_800B8754(func_800B8798_arg0 *arg0) {
    func_800B8754_entry *entry;
    s32 count;
    s32 i;

    count = arg0->unkC;
    i = 0;
    if (count > 0) {
        entry = arg0->unk8;
        // The count check has to sit at the bottom of the loop for the match.
        do {
            if (entry->unk1 == 0) {
                return entry;
            }
            i++;
            entry++;
        } while (i < count);
    }
    return NULL;
}

/**
 * @brief Check availability and register entity with tag byte.
 *
 * Calls func_800B8754 to check availability. If non-zero, calls
 * func_800B8944 with the word at a0, a0+4, and the return value,
 * then stores a1 as a byte at offset 1 of the result.
 *
 * @param a0 Pointer to entity data.
 * @param a1 Tag byte to store at result offset 1.
 */
void *func_800B8798(func_800B8798_arg0 *a0, s32 a1) {
    u8 *result;

    result = (u8 *)func_800B8754(a0);
    if (result != NULL) {
        result = (u8 *)func_800B8944(a0->unk0, &a0->unk4, (s32)result); // The list node keeps the entry pointer in an integer field.
        result[1] = a1;
    }
    return result;
}

/**
 * @brief Unpack a pointer pair and call func_800B8B28 with mode 1.
 *
 * @param a0 Pointer to a structure with a word at +0 and data at +4.
 */
func_800B8754_entry *func_800B87E4(func_800B8798_arg0 *a0) {
    return func_800B8B28(a0->unk0, &a0->unk4, 1);
}

/**
 * @brief Unpack a pointer pair and call func_800B8B98.
 *
 * @param a0 Pointer to a structure with a word at +0 and data at +4.
 */
static void func_800B8810(func_800B8798_arg0 *arg0) {
    func_800B8B98(arg0->unk0, &arg0->unk4);
}

/**
 * @brief Unpack a pointer pair, call func_800B8A98, and clear result byte.
 *
 * @param a0 Pointer to a structure with a word at +0 and data at +4.
 */
void func_800B8838(func_800B8798_arg0 *a0) {
    u8 *result = (u8 *)func_800B8A98(a0->unk0, &a0->unk4, 1);
    if (result != NULL) {
        result[1] = 0;
    }
}

/**
 * @brief Initialize a linked list array structure.
 *
 * Clears the head, stores count, then zeroes the data field of each entry (stride 8).
 *
 * @param a0 Pointer to the list structure.
 * @param count Number of entries to initialize.
 */
void func_800B8870(func_800B88A0_arg0 *a0, s32 count) {
    s32 i = 1;
    func_800B8A98_Node *node;

    a0->unk0 = 0;
    a0->unk4 = count;
    if (count > 0) {
        node = a0->unk8;
        do {
            node->unk4 = 0;
            i++;
            node++;
        } while (i <= count);
    }
}

func_800B8A98_Node *func_800B88A0(func_800B88A0_arg0 *arg0) {
    func_800B8A98_Node *node;
    s32 count;
    s32 i;

    count = arg0->unk4;
    // Counting from 1 instead of 0 is needed for the match.
    for (i = 1; i <= count; i++) {
        node = &arg0->unk8[i - 1];
        if (node->unk4 == 0) {
            return node;
        }
    }
    return NULL;
}

/**
 * @brief Walk a linked list, following count links.
 *
 * @param node Starting node pointer.
 * @param count Number of links to follow.
 * @return The node reached after traversal, or NULL if a null link is hit.
 */
func_800B8A98_Node *func_800B88E0(func_800B8A98_Node *node, s32 count) {
    s32 i = 0;
    if (count <= 0) goto end;
loop:
    if (node == NULL) goto end;
    node = node->unk0;
    i++;
    if (i < count) goto loop;
end:
    return node;
}

/**
 * @brief Allocate a linked list node and initialize it.
 *
 * Calls func_800B88A0 to allocate. If successful, clears the first word
 * (next pointer) and sets the second word to 1 (active flag).
 *
 * @return Pointer to the allocated node, or NULL if allocation failed.
 */
func_800B8A98_Node *func_800B890C(func_800B88A0_arg0 *arg0) {
    func_800B8A98_Node *node = func_800B88A0(arg0);
    if (node != NULL) {
        node->unk0 = NULL;
        node->unk4 = 1;
    }
    return node;
}

s32 func_800B8944(func_800B88A0_arg0 *arg0, func_800B8A98_Node **arg1, s32 arg2) {
    func_800B8A98_Node *node;
    func_800B8A98_Node *tail;

    if (*arg1 == NULL) {
        *arg1 = func_800B890C(arg0);
        if (*arg1 == NULL) {
            return 0;
        }
    }
    node = func_800B88A0(arg0);
    if (node != NULL) {
        tail = *arg1;
        while (tail->unk0 != NULL) {
            tail = tail->unk0;
        }
        node->unk0 = NULL;
        node->unk4 = arg2;
        tail->unk0 = node;
        return arg2;
    }
    return 0;
}

s32 func_800B89F4(func_800B88A0_arg0 *arg0, func_800B8A98_Node **arg1, s32 arg2, s32 arg3) {
    func_800B8A98_Node *node;
    func_800B8A98_Node *prev;

    if (*arg1 == NULL) {
        *arg1 = func_800B890C(arg0);
        if (*arg1 == NULL) {
            return 0;
        }
    }
    node = func_800B88A0(arg0);
    if (node != NULL) {
        prev = func_800B88E0(*arg1, arg2 - 1);
        node->unk0 = prev->unk0;
        node->unk4 = arg3;
        prev->unk0 = node;
        return arg3;
    }
    return 0;
}

s32 func_800B8A98(func_800B88A0_arg0 *arg0, func_800B8A98_Node **arg1, s32 arg2) {
    func_800B8A98_Node *prev;
    func_800B8A98_Node *victim;
    s32 result;

    prev = func_800B88E0(*arg1, arg2 - 1);
    if (prev != NULL) {
        victim = prev->unk0;
        if (victim != NULL) {
            prev->unk0 = victim->unk0;
            result = victim->unk4;
            victim->unk4 = 0;
        }
        // The original leaves the result unset when that node has nothing after it.
    } else {
        result = 0;
    }
    if ((*arg1)->unk0 == NULL) {
        (*arg1)->unk4 = 0;
        *arg1 = NULL;
    }
    return result;
}

/**
 * @brief Look up entity via func_800B88E0 and return field at +4.
 *
 * Dereferences a1 as a pointer to get the search key, calls func_800B88E0
 * with that key and a2 as arguments. If a match is found, returns the
 * word at offset 4 of the result; otherwise returns 0.
 *
 * @param a0 Unused (passed from caller context).
 * @param a1 Pointer to search key word.
 * @param a2 Mode parameter for func_800B88E0.
 * @return Word at result+4 if found, or 0.
 */
func_800B8754_entry *func_800B8B28(func_800B88A0_arg0 *a0, func_800B8A98_Node **a1, s32 a2) {
    func_800B8A98_Node *result = func_800B88E0(*a1, a2);
    if (result != NULL) {
        return (func_800B8754_entry *)result->unk4;
    }
    return NULL;
}

s32 func_800B8B60(func_800B88A0_arg0 *a0, func_800B8A98_Node **a1) {
    s32 count = 0;
    func_800B8A98_Node *node = *a1;
    if (node == NULL) {
        return count;
    }
    node = node->unk0;
    if (node == NULL) {
        return count;
    }
    do {
        node = node->unk0;
        count++;
    } while (node != NULL);
    return count;
}

static void func_800B8B98(func_800B88A0_arg0 *arg0, func_800B8A98_Node **arg1) {
    func_800B8A98_Node *head;
    func_800B8A98_Node *next;
    func_800B8A98_Node *tail;

    head = *arg1;
    if (head != NULL) {
        next = head->unk0;
        if (next != NULL) {
            head->unk0 = next->unk0;
            next->unk0 = NULL;
            tail = *arg1;
            while (tail->unk0 != NULL) {
                tail = tail->unk0;
            }
            tail->unk0 = next;
        }
    }
}

static s32 func_800B8BEC(func_800B8BEC_arg0 *arg0) {
    POLY_FT4 *prim;
    s32 i;
    s32 level;
    s32 color;

    level = arg0->unk10 + (((arg0->unk11 - arg0->unk10) * ((arg0->unkC << 12) / arg0->unkE)) >> 12);
    D_800F05D8 = level;
    color = (level << 8) | 0x2C000000;
    // From here on level holds the packed colour word. A separate local for it doesn't match.
    level = level | color | (level << 16);
    // D_800FA5F0 keeps the prim list head in a word, which relies on 32-bit pointers.
    prim = (POLY_FT4 *)D_800FA5F0;
    for (i = 0; i < FUNC_800B8BEC_STRIP_COUNT; i++) {
        /**
         * The match needs whole-word stores here instead of setPolyFT4 and setRGB0.
         * The tag word is the POLY_FT4 length of 9 words with a null link, and the colour
         * word packs the grey level into r0, g0 and b0 with the POLY_FT4 code 0x2C on top.
         */
        prim->tag = 0x09000000;
        *(u32 *)&prim->r0 = level;
        prim->x2 = i * FUNC_800B8BEC_STRIP_WIDTH;
        prim->x0 = i * FUNC_800B8BEC_STRIP_WIDTH;
        prim->y1 = 0;
        prim->y0 = 0;
        prim->x3 = i * FUNC_800B8BEC_STRIP_WIDTH + FUNC_800B8BEC_STRIP_WIDTH;
        prim->x1 = i * FUNC_800B8BEC_STRIP_WIDTH + FUNC_800B8BEC_STRIP_WIDTH;
        prim->y3 = FUNC_800B8BEC_STRIP_HEIGHT;
        prim->y2 = FUNC_800B8BEC_STRIP_HEIGHT;
        if (i & 1) {
            prim->u2 = FUNC_800B8BEC_STRIP_WIDTH;
        } else {
            prim->u2 = 0;
        }
        prim->u0 = prim->u2;
        prim->v1 = 0;
        prim->v0 = 0;
        if (!(i & 1)) {
            prim->u3 = FUNC_800B8BEC_STRIP_WIDTH;
        } else {
            prim->u3 = FUNC_800B8BEC_STRIP_WIDTH * 2;
        }
        prim->u1 = prim->u3;
        prim->v3 = FUNC_800B8BEC_STRIP_HEIGHT;
        prim->v2 = FUNC_800B8BEC_STRIP_HEIGHT;
        prim->tpage = GetTPage(2, 0, D_800FA508[D_800E3F78 ^ 1].clip.x + i * FUNC_800B8BEC_STRIP_WIDTH, 0);
        AddPrim(&D_800FA5E8->unk0000[1], prim);
        prim++;
    }
    D_800FA5F0 = (s32)prim;
    if (arg0->unk11 != 0 && arg0->unkC == 5) {
        func_8009A3F4();
    }
    if (arg0->unkC++ >= arg0->unkE) {
        if (arg0->unk11 == 0) {
            // The callee ignores its argument.
            func_800C674C(0);
        }
        return 2;
    }
    return 0;
}

static s32 func_800B8E2C(D_800E3DA8_entry *arg0) {
    TILE *prim;
    s32 level;
    s32 color;

    level = arg0->unk10 + (((arg0->unk11 - arg0->unk10) * ((arg0->unkC << 12) / arg0->unkE)) >> 12);
    // D_800FA5F0 keeps the prim list head in a word, which relies on 32-bit pointers.
    prim = (TILE *)D_800FA5F0;
    prim->x0 = 0;
    prim->y0 = 0;
    /**
     * The match needs whole-word stores here instead of setTile, setSemiTrans and setRGB0.
     * The tag word is the TILE length of 3 words with a null link, and the colour word packs
     * the grey level into r0, g0 and b0 with the semi-transparent TILE code 0x62 on top.
     */
    prim->tag = 0x03000000;
    prim->w = FUNC_800B8E2C_WIDTH;
    color = level | (level << 8) | (level << 16);
    // The finished colour word goes back into level. Storing the expression directly doesn't match.
    level = color | 0x62000000;
    *(u32 *)&prim->r0 = level;
    prim->h = FUNC_800B8E2C_HEIGHT;
    AddPrim(&D_800FA5E8->unk0000[3], prim);
    prim++;
    D_800FA5F0 = (s32)prim;
    if (arg0->unkC < arg0->unkE) {
        arg0->unkC++;
        if (arg0->unkC >= arg0->unkE && arg0->unk11 == 0) {
            D_800E3DA8 = NULL;
            return 2;
        }
    }
    return 0;
}

/**
 * @brief Allocate handler for func_800B8BEC and store initial params.
 *
 * Registers func_800B8BEC as callback via func_800B2C58. If allocation
 * succeeds, clears halfword at +0xC, stores a0 at +0xE, clears +0x10,
 * and sets +0x11 to 0x80.
 *
 * @param a0 Value stored as halfword at handler offset 0xE.
 */
void func_800B8F4C(s32 a0) {
    u8 *result = func_800B2C58(func_800B8BEC);
    if (result != 0) {
        *(u16 *)(result + 0xC) = 0;
        *(u16 *)(result + 0xE) = a0;
        *(u8 *)(result + 0x10) = 0;
        *(u8 *)(result + 0x11) = 0x80;
    }
}

/**
 * @brief Allocate handler for func_800B8BEC with inverted byte layout.
 *
 * Same as func_800B8F4C but with +0x10 set to 0x80 and +0x11 cleared.
 *
 * @param a0 Value stored as halfword at handler offset 0xE.
 */
void func_800B8F98(s32 a0) {
    u8 *result = func_800B2C58(func_800B8BEC);
    if (result != 0) {
        *(u16 *)(result + 0xC) = 0;
        *(u16 *)(result + 0xE) = a0;
        *(u8 *)(result + 0x10) = 0x80;
        *(u8 *)(result + 0x11) = 0;
    }
}

void func_800B8FE4(s32 arg0) {
    D_800E3DA8_entry *entry;
    D_800E3DA8_entry *entry2;

    if (D_800E3DA8 == NULL) {
        entry = func_800B2C58(func_800B8E2C);
        D_800E3DA8 = entry;
        entry->unkC = 1;
        entry->unk10 = 0;
        entry2 = D_800E3DA8;
        entry->unkE = arg0;
        entry2->unk11 = 0xFF;
    }
}


/**
 * @brief Initialize sound entry fields if D_800E3DA8 pointer is non-null.
 *
 * Loads the pointer from D_800E3DA8. If non-null, sets byte at +0x10
 * to 0xFF, clears halfword at +0xC, stores a0 as halfword at +0xE,
 * and clears byte at +0x11 (re-reading the pointer for the last store).
 *
 * @param a0 Value to store at entry offset 0xE.
 */
void func_800B9048(s32 a0) {
    D_800E3DA8_entry *entry = D_800E3DA8;
    if (entry != NULL) {
        D_800E3DA8_entry *entry2;
        entry->unk10 = 0xFF;
        entry2 = D_800E3DA8;
        entry->unkC = 0;
        entry->unkE = a0;
        entry2->unk11 = 0;
    }
}

static s32 func_800B9078(func_800B9078_arg0 *arg0) {
    s16 level;
    s32 i;
    s32 angle;

    angle = (arg0->unkC << 12) / arg0->unkE;
    angle = (ONE - angle) / 4;
    level = rsin(angle);
    for (i = 0; i < 4; i++) {
        D_800EF738[i].level = level;
    }
    return (arg0->unkC++ >= arg0->unkE) ? FUNC_800B9078_DONE : 0;
}

/**
 * @brief Black out the screen tint and start the task that animates it.
 *
 * @param a0 Stored at offset 0xE of the task's storage.
 *
 * @note The colour stores are volatile: without it the three bytes are merged
 *       into one halfword and a byte.
 */
void func_800B9114(s32 a0) {
    BattleTint *tint;
    s32 i = 0;
    tint = D_800EF738;
    for (; i < 4; i++) {
        *(volatile u8 *)&tint->r = 0;
        *(volatile u8 *)&tint->g = 0;
        *(volatile u8 *)&tint->b = 0;
        tint++;
    }
    {
        u8 *result = func_800B2C58(func_800B9078);
        *(u16 *)(result + 0xC) = 0;
        *(u16 *)(result + 0xE) = a0;
    }
}

/**
 * @brief Update max frame count and recompute buffer address.
 *
 * Reads the word at a0-4. If it exceeds D_800F0854, updates D_800F0854
 * and recomputes D_800F085C as D_80170000 minus the new value times 8.
 *
 * @param a0 Pointer (the word at a0-4 is the frame count).
 */
void func_800B9174(u8 *a0) {
    s32 val = *(s32 *)(a0 - 4);
    if (D_800F0854 < val) {
        D_800F0854 = val;
        D_800F085C = (u8 *)D_80170000 - D_800F0854 * 8;
    }
}

/**
 * @brief Align a size up to 4 bytes and store to D_800F082C.
 *
 * @param size Byte count to align.
 */
void func_800B91B4(s32 size) {
    D_800F082C = (u8 *)((size + 3) & ~3); // The aligned byte count serves as the next block's address.
}

/**
 * @brief Compute the difference between D_800F085C and D_800F082C.
 *
 * @return D_800F085C - D_800F082C.
 */
s32 func_800B91CC(void) {
    return D_800F085C - D_800F082C;
}

/**
 * @brief Find the first free slot in D_800F05F0 array.
 *
 * Scans 11 entries at stride 0x34 in D_800F05F0. Returns a pointer to the
 * first entry where byte at offset 1 is zero, or NULL if all occupied.
 *
 * @return Pointer to free slot, or 0 if none found.
 */
D_800F05F0_Entry *func_800B91E4(void) {
    s32 i;

    for (i = 0; i < D_800F05F0_COUNT; i++) {
        if (D_800F05F0[i].unk1 == 0) {
            return &D_800F05F0[i];
        }
    }
    return NULL;
}

static void func_800B921C(func_800B921C_arg0 *arg0, u8 *arg1) {
    /**
     * The count and the offsets are read through one walking pointer, and base is taken from it.
     * Reading them as arg0->unk0 and arg0->unk4[i] changes the register allocation.
     */
    s32 *words = &arg0->unk0;
    u8 *base;
    func_800B921C_table table;
    u8 lowerHalf[8];
    s32 i;
    s32 j;
    s32 count;
    s16 *stream;
    s16 groups;
    s16 n;
    s16 tris;
    s16 quads;
    func_800B921C_tri *tri;
    func_800B921C_quad *quad;
    u16 clut;
    u16 y;
    u16 x;
    s32 row;

    for (i = 0; i < FUNC_800B921C_ENTRY_COUNT; i++) {
        table.unk0[i] = (*arg1 + FUNC_800B9518_CLUT_Y) << 6;
        if (*arg1 < FUNC_800B9518_PAIRED_SLOTS) {
            table.unk10[i] = *arg1 / 2 + FUNC_800B9518_IMAGE_TPAGE;
            lowerHalf[i] = (*arg1 & 1) << 7;
        } else {
            // The u16 cast keeps the constant 0xFFFE instead of -2, which the match needs.
            table.unk10[i] = *arg1 + (u16)(FUNC_800B9518_IMAGE_TPAGE - FUNC_800B9518_PAIRED_SLOTS);
            lowerHalf[i] = FUNC_800B9518_LOWER_HALF;
        }
        arg1++;
    }
    base = (u8 *)words;
    count = *words++;
    for (i = 0; i < count; i++) {
        stream = (s16 *)(base + *words++);
        groups = *stream++;
        for (j = 0; j < groups; j++) {
            stream++;
            n = *stream++;
            stream += n * 3;
        }
        // The address is rounded up as an integer; pointers are 32 bits wide here.
        stream = (s16 *)(((u32)stream + 3) & ~3);
        tris = *stream++;
        quads = *stream++;
        stream += FUNC_800B921C_HEADER_SKIP;
        tri = (func_800B921C_tri *)stream;
        for (j = 0; j < tris; j++) {
            s32 idx; // Each loop needs its own, or the register allocation changes.

            clut = tri->unkA;
            row = clut >> 6;
            y = row;
            x = (clut & 0x3F) << 4;
            if (x < FUNC_800B9518_CLUT_X_END && y >= FUNC_800B9518_CLUT_Y &&
                y < FUNC_800B9518_CLUT_Y + FUNC_800B9518_CLUT_ROWS) {
                idx = row - FUNC_800B9518_CLUT_Y;
                tri->unkA = table.unk0[idx] | (clut & 0x803F);
                tri->unkE = table.unk10[idx] | (tri->unkE & 0xFFE0);
                tri->unk9 = lowerHalf[idx] | (tri->unk9 & 0x7F);
                tri->unkD = lowerHalf[idx] | (tri->unkD & 0x7F);
                tri->unk7 = lowerHalf[idx] | (tri->unk7 & 0x7F);
            }
            tri++;
        }
        quad = (func_800B921C_quad *)tri;
        for (j = 0; j < quads; j++) {
            s32 idx;

            clut = quad->unkA;
            row = clut >> 6;
            y = row;
            x = (clut & 0x3F) << 4;
            if (x < FUNC_800B9518_CLUT_X_END && y >= FUNC_800B9518_CLUT_Y &&
                y < FUNC_800B9518_CLUT_Y + FUNC_800B9518_CLUT_ROWS) {
                idx = row - FUNC_800B9518_CLUT_Y;
                quad->unkA = table.unk0[idx] | (clut & 0x803F);
                quad->unkE = table.unk10[idx] | (quad->unkE & 0xFFE0);
                quad->unk9 = lowerHalf[idx] | (quad->unk9 & 0x7F);
                quad->unkD = lowerHalf[idx] | (quad->unkD & 0x7F);
                quad->unk11 = lowerHalf[idx] | (quad->unk11 & 0x7F);
                quad->unk13 = lowerHalf[idx] | (quad->unk13 & 0x7F);
            }
            quad++;
        }
    }
}

static u16 func_800B9518(func_800B9518_arg0 *arg0, func_800B921C_arg0 *arg1, u16 arg2) {
    Tim *tim;
    TimSection *section; // the CLUT section, then the image section after it
    s32 count;
    s32 i;
    u16 used;
    s32 slot;
    u8 table[8];

    used = 0;
    count = arg0->unk0;
    tim = (Tim *)((u8 *)arg0 + arg0->unk4); // unk4 is a byte offset from arg0 to the first TIM
    for (i = 0; i < count; i++) {
        section = &tim->clut;
        if (section->rect.x < FUNC_800B9518_CLUT_X_END && section->rect.y >= FUNC_800B9518_CLUT_Y &&
            section->rect.y < FUNC_800B9518_CLUT_Y + FUNC_800B9518_CLUT_ROWS) {
            for (slot = 0; slot < FUNC_800B9518_SLOT_COUNT; slot++) {
                if (!((arg2 | used) >> slot & 1)) {
                    used |= 1 << slot;
                    break;
                }
            }
            table[section->rect.y - FUNC_800B9518_CLUT_Y] = slot;
            section->rect.y = slot + FUNC_800B9518_CLUT_Y;
            if (slot < FUNC_800B9518_COPIED_SLOTS) {
                func_800B3574(D_800F0868 + slot * (FUNC_800B9518_CLUT_SIZE / 2), section->data, FUNC_800B9518_CLUT_SIZE);
            }
            // One variable for both sections, because a second local changes the register allocation.
            section = (TimSection *)((u8 *)section + section->len);
            if (slot < FUNC_800B9518_PAIRED_SLOTS) {
                section->rect.x = (section->rect.x & 0x3F) + (slot / 2 << 6) + FUNC_800B9518_IMAGE_X;
                section->rect.y = (section->rect.y & 0x7F) + ((slot & 1) << 7);
            } else {
                section->rect.x =
                    (section->rect.x & 0x3F) + ((slot - FUNC_800B9518_PAIRED_SLOTS) << 6) + FUNC_800B9518_IMAGE_X;
                section->rect.y = (section->rect.y & 0x7F) + 0x80;
            }
        }
        tim = func_800BB084(tim);
    }
    func_800B921C(arg1, table);
    return used;
}

static D_800F05F0_Entry *func_800B96EC(D_800F05F0_Entry *arg0, func_800B96EC_arg1 *arg1) {
    D_800F05F0_Entry *entry;

    entry = func_800B91E4();
    *entry = *arg0;
    entry->unk1 = 3;
    func_800B3574(D_800F082C, arg0->unkC.ptr.unkC, arg0->unk4);
    entry->unkC.ptr.unkC = D_800F082C;
    D_800F082C = (u8 *)(((u32)D_800F082C + arg0->unk4 + 3) & ~3); // The pointer goes through an integer to mask it; pointers are 32 bits wide.
    arg1->unk0 = entry->unk0;
    arg1->unk1 = 2;
    arg1->unk4 = &entry->unkC.ptr.unkC;
    return entry;
}

#ifdef NON_MATCHING
s32 func_800B97D8(func_800BAAC8_entry *arg0_) {
    func_800B97D8_arg0 *arg0 = (func_800B97D8_arg0 *)arg0_;
    func_800B97D8_buffer *buffer;
    func_800B97D8_slot *slot;
    D_800F05F0_Entry *entry;
    u8 *dst;
    s32 i;

    switch (arg0->unkD) {
    case 0:
        for (i = 0; i < D_800F05F0_COUNT; i++) {
            if (D_800F05F0[i].unk1 == 3 && D_800F05F0[i].unk0 == arg0->unkC) {
                slot = (func_800B97D8_slot *)&D_800EF2D0[arg0->unkF];
                entry = func_800B96EC(&D_800F05F0[i], &slot->unk60);
                D_800F05E0 = entry;
                slot->unk84 = entry;
                arg0->unk10->unk0 = &entry->unk1C[0];
                arg0->unk10->unk4 = &entry->unk1C[1];
                return 2;
            }
        }
        func_800C52D0(arg0->unkC + 0x96, &func_801A0000);
        arg0->unkD++;
        break;
    case 1:
        if (D_800F1B90 >= 0) {
            buffer = (func_800B97D8_buffer *)&func_801A0000;
            D_800F05E0 = func_800B91E4();
            D_800F05E0->unk1 = 3;
            D_800F05E0->unk0 = arg0->unkC;
            D_800F05E0->unk2 = func_800B9518((func_800B9518_arg0 *)((u8 *)buffer + buffer->unk04[10]),
                                             (func_800B921C_arg0 *)((u8 *)buffer + buffer->unk04[1]),
                                             D_800F0856);
            D_800F0856 |= D_800F05E0->unk2;
            D_800F05E0->unk24 = 0xFF;
            if (buffer->unk04[10] != buffer->unk04[9]) {
                for (i = 0; i < 3; i++) {
                    if (!((D_800F0858 >> i) & 1)) {
                        D_800F0858 |= 1 << i;
                        D_800F05E0->unk24 = i;
                        func_80014190((SndBankDesc *)((u8 *)buffer + buffer->unk04[9]), i, 0);
                        break;
                    }
                }
            }
            arg0->unkD++;
        }
        break;
    case 2:
        if (sndGetEngineState() != 0) {
            return 0;
        }
        buffer = (func_800B97D8_buffer *)&func_801A0000;
        func_800B3574(D_800F082C, (u8 *)buffer + buffer->unk04[0], buffer->unk04[9] - buffer->unk04[0]);
        dst = D_800F082C;
        D_800F05E0->unk4 = buffer->unk04[1] - buffer->unk04[0];
        D_800F05E0->unkC.ptr.unkC = dst;
        D_800F05E0->unk8.word = buffer->unk04[9] - buffer->unk04[1];
        dst += buffer->unk04[1] - buffer->unk04[0];
        D_800F05E0->unkC.ptr.unk10 = dst;
        dst += buffer->unk04[2] - buffer->unk04[1];
        D_800F05E0->unkC.ptr.unk14 = dst;
        func_800B9174(dst);
        dst += buffer->unk04[3] - buffer->unk04[2];
        D_800F05E0->unk30 = dst;
        dst += buffer->unk04[4] - buffer->unk04[3];
        D_800F05E0->unkC.ptr.unk18 = dst;
        dst += buffer->unk04[5] - buffer->unk04[4];
        D_800F05E0->unk2C = dst;
        if (buffer->unk04[6] == buffer->unk04[5]) {
            D_800F05E0->unk2C = NULL;
        }
        dst += buffer->unk04[6] - buffer->unk04[5];
        D_800F05E0->unk1C[0] = dst;
        dst += buffer->unk04[7] - buffer->unk04[6];
        D_800F05E0->unk1C[1] = dst;
        dst += buffer->unk04[8] - buffer->unk04[7];
        D_800F05E0->unk28 = dst;
        dst += buffer->unk04[9] - buffer->unk04[8];
        D_800F082C = dst;
        slot = (func_800B97D8_slot *)&D_800EF2D0[arg0->unkF];
        slot->unk84 = D_800F05E0;
        slot->unk60.unk4 = &D_800F05E0->unkC.ptr.unkC;
        arg0->unk10->unk0 = &D_800F05E0->unk1C[0];
        arg0->unk10->unk4 = &D_800F05E0->unk1C[1];
        return 2;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object10", func_800B97D8);
#endif

#ifdef NON_MATCHING
s32 func_800B9BF8(func_800BAAC8_entry *arg0) {
    func_800B9BF8_slot *slot;
    D_800F05F0_Entry *entry;
    func_800B4BAC_buffer *buffer;
    s32 *offset;
    u8 *dst;
    s32 i;

    slot = (func_800B9BF8_slot *)&D_800EF2D0[arg0->unkF];
    switch (arg0->unkD) {
    case 0:
        func_800C52D0(D_800E3E24[arg0->unkC][slot->unk81], &func_801A0000);
        arg0->unkD++;
        break;
    case 1:
        if (D_800F1B90 >= 0) {
            func_800B9518((func_800B9518_arg0 *)((u8 *)&func_801A0000 + func_801A0000.unk04[5]),
                          (func_800B921C_arg0 *)((u8 *)&func_801A0000 + func_801A0000.unk04[1]),
                          ~((D_800F05F0_UNK2_FLAG_1 | D_800F05F0_UNK2_FLAG_2) << (arg0->unkF * 2)) & 0xFFFF);
            arg0->unkD++;
        }
        break;
    case 2:
        entry = func_800B91E4();
        for (i = 0; i < D_800F05F0_COUNT; i++) {
            if (D_800F05F0[i].unk1 == 1 && D_800F05F0[i].unk0 == arg0->unkC) {
                entry = &D_800F05F0[i];
                break;
            }
        }
        entry->unk0 = arg0->unkC;
        entry->unk1 = 1;
        entry->unk2 = (D_800F05F0_UNK2_FLAG_1 | D_800F05F0_UNK2_FLAG_2) << (arg0->unkF * 2);
        slot->unk64 = &entry->unkC.mesh;
        slot->unk84 = entry;
        offset = &func_801A0000.unk04[0];
        buffer = &func_801A0000;
        dst = D_80170000[arg0->unkF].unk0;
        func_800B3574(dst, (u8 *)buffer + *offset, buffer->unk04[5] - *offset);
        entry->unkC.ptr.unkC = dst;
        dst += buffer->unk04[1] - *offset;
        entry->unkC.ptr.unk10 = dst;
        dst += buffer->unk04[2] - buffer->unk04[1];
        entry->unkC.ptr.unk14 = dst;
        func_800B9174(dst);
        dst += buffer->unk04[3] - buffer->unk04[2];
        entry->unk30 = dst;
        if (buffer->unk04[4] == buffer->unk04[3]) {
            entry->unk30 = NULL;
        }
        dst += buffer->unk04[4] - buffer->unk04[3];
        entry->unk2C = dst;
        entry->unk8.ptr = dst + (buffer->unk04[5] - buffer->unk04[4]);
        func_800B3574(D_800F0860[arg0->unkF].unk20, (u8 *)buffer + buffer->unk04[6],
                      buffer->unk04[7] - buffer->unk04[6]);
        D_800F0860[arg0->unkF].unk0.unk008 = D_800F0860[arg0->unkF].unk20;
        if (buffer->unk04[7] == buffer->unk04[6]) {
            D_800F0860[arg0->unkF].unk0.unk008 = NULL;
        }
        return 2;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object10", func_800B9BF8);
#endif

#ifdef NON_MATCHING
s32 func_800B9F34(func_800BAAC8_entry *arg0) {
    func_800B9BF8_slot *slot;
    D_800F05F0_Entry *entry;
    func_800B4BAC_buffer *buffer;
    s32 *offset;
    u8 *dst;
    s32 i;

    slot = (func_800B9BF8_slot *)&D_800EF2D0[arg0->unkF];
    switch (arg0->unkD) {
    case 0:
        func_800C52D0(D_800E3E24[arg0->unkC][slot->unk81], &func_801A0000);
        arg0->unkD++;
        break;
    case 1:
        if (D_800F1B90 >= 0) {
            func_800B9518(FUNC_801A0000_DATA(func_801A0000.unk04[8]), FUNC_801A0000_DATA(func_801A0000.unk04[1]),
                          ~((D_800F05F0_UNK2_FLAG_1 | D_800F05F0_UNK2_FLAG_2) << (arg0->unkF * 2)) & 0xFFFF);
            arg0->unkD++;
        }
        break;
    case 2:
        if (func_801A0000.unk04[8] != func_801A0000.unk04[7]) {
            func_80014094(FUNC_801A0000_DATA(func_801A0000.unk04[7]), arg0->unkF, 0);
        }
        arg0->unkD++;
        break;
    case 3:
        if (sndGetEngineState() != 0) {
            break;
        }
        entry = func_800B91E4();
        for (i = 0; i < D_800F05F0_COUNT; i++) {
            if (D_800F05F0[i].unk1 == 1 && D_800F05F0[i].unk0 == arg0->unkC) {
                entry = &D_800F05F0[i];
                break;
            }
        }
        entry->unk0 = arg0->unkC;
        entry->unk1 = 1;
        entry->unk2 = (D_800F05F0_UNK2_FLAG_1 | D_800F05F0_UNK2_FLAG_2) << (arg0->unkF * 2);
        slot->unk64 = &entry->unkC.mesh;
        slot->unk84 = entry;
        offset = &func_801A0000.unk04[0];
        buffer = &func_801A0000;
        dst = D_80170000[arg0->unkF].unk0;
        func_800B3574(dst, (u8 *)buffer + *offset, buffer->unk04[7] - *offset);
        entry->unkC.ptr.unkC = dst;
        dst += buffer->unk04[1] - *offset;
        entry->unkC.ptr.unk10 = dst;
        dst += buffer->unk04[2] - buffer->unk04[1];
        entry->unkC.ptr.unk14 = dst;
        func_800B9174(dst);
        dst += buffer->unk04[3] - buffer->unk04[2];
        entry->unk30 = dst;
        if (buffer->unk04[4] == buffer->unk04[3]) {
            entry->unk30 = NULL;
        }
        dst += buffer->unk04[4] - buffer->unk04[3];
        entry->unk2C = dst;
        dst += buffer->unk04[5] - buffer->unk04[4];
        entry->unkC.ptr.unk18 = dst;
        dst += buffer->unk04[6] - buffer->unk04[5];
        entry->unk28 = dst;
        func_800B3574(D_800F0860[arg0->unkF].unk20, (u8 *)buffer + buffer->unk04[9],
                      buffer->unk04[10] - buffer->unk04[9]);
        D_800F0860[arg0->unkF].unk0.unk008 = D_800F0860[arg0->unkF].unk20;
        if (buffer->unk04[10] == buffer->unk04[9]) {
            D_800F0860[arg0->unkF].unk0.unk008 = NULL;
        }
        return 2;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object10", func_800B9F34);
#endif

#ifdef NON_MATCHING
s32 func_800BA2D0(func_800BAAC8_entry *arg0) {
    BattleEffectSlot *slot;
    func_800BA2D0_data *data;
    D_800F05F0_Entry *entry2;
    D_800F05F0_Entry *entry1;
    func_800B4BAC_buffer *buffer;
    s32 *offset;
    u8 *dst;
    s32 i;

    slot = &D_800EF2D0[arg0->unkF];
    switch (arg0->unkD) {
    case 0:
        func_800C52D0(D_800E3E50[arg0->unkC][slot->unk080], &func_801A0000);
        arg0->unkD++;
        break;
    case 1:
        if (D_800F1B90 >= 0) {
            func_800B9518((func_800B9518_arg0 *)((u8 *)&func_801A0000 + func_801A0000.unk04[6]),
                          (func_800B921C_arg0 *)((u8 *)&func_801A0000 + func_801A0000.unk04[1]),
                          ~(1 << (arg0->unkF + 12)) & 0xFFFF);
            if (func_801A0000.unk04[6] != func_801A0000.unk04[5]) {
                func_80014094((SndBankDesc *)((u8 *)&func_801A0000 + func_801A0000.unk04[5]), arg0->unkF, 0);
            }
            arg0->unkD++;
        }
        break;
    case 2:
        if (sndGetEngineState() != 0) {
            return 0;
        }
        entry2 = func_800B91E4();
        for (i = 0; i < D_800F05F0_COUNT; i++) {
            if (D_800F05F0[i].unk1 == 2 && D_800F05F0[i].unk0 == arg0->unkC) {
                entry2 = &D_800F05F0[i];
                break;
            }
        }
        for (i = 0; i < D_800F05F0_COUNT; i++) {
            if (D_800F05F0[i].unk1 == 1 && D_800F05F0[i].unk0 == arg0->unkC) {
                entry1 = &D_800F05F0[i];
                break;
            }
        }
        entry2->unk0 = arg0->unkC;
        entry2->unk1 = 2;
        entry1->unk24 = arg0->unkF;
        slot->unk078->mesh = &entry2->unkC.mesh;
        offset = &func_801A0000.unk04[0];
        buffer = &func_801A0000;
        dst = entry1->unk8.ptr;
        func_800B3574(dst, (u8 *)buffer + *offset, buffer->unk04[5] - *offset);
        entry2->unkC.ptr.unkC = dst;
        dst += buffer->unk04[1] - *offset;
        entry2->unkC.ptr.unk10 = dst;
        dst += buffer->unk04[2] - buffer->unk04[1];
        entry2->unkC.ptr.unk14 = dst;
        func_800B9174(dst);
        dst += buffer->unk04[3] - buffer->unk04[2];
        entry1->unkC.ptr.unk18 = dst;
        dst += buffer->unk04[4] - buffer->unk04[3];
        entry1->unk28 = dst;
        data = (func_800BA2D0_data *)D_800F0860;
        func_800B3574(data[arg0->unkF].unk2020, (u8 *)buffer + buffer->unk04[7],
                      buffer->unk04[8] - buffer->unk04[7]);
        data[arg0->unkF].unk18 = data[arg0->unkF].unk2020;
        if (buffer->unk04[8] == buffer->unk04[7]) {
            data[arg0->unkF].unk18 = NULL;
        }
        return 2;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object10", func_800BA2D0);
#endif

s32 func_800BA640(func_800BAAC8_entry *arg0) {
    D_800F05F0_Entry *entry;
    s32 *offset;
    s32 *field;
    u8 *dst;
    s32 i;

    switch (arg0->unkD) {
    case 0:
        func_800C52D0(D_800E3E50[arg0->unkC][D_800EF2D0[arg0->unkF].unk080], &func_801A0000);
        arg0->unkD++;
        break;
    case 1:
        if (D_800F1B90 >= 0) {
            // field[-1] is unk04[3]. Reading it through a pointer local is odd, but the original code only comes out of that form.
            field = &func_801A0000.unk04[4];
            func_800B9518(FUNC_801A0000_DATA(*field), FUNC_801A0000_DATA(func_801A0000.unk04[0]),
                          ~(1 << (arg0->unkF + FUNC_800B9518_PAIRED_SLOTS)) & 0xFFFF);
            if (*field != func_801A0000.unk04[3]) {
                func_80014094(FUNC_801A0000_DATA(field[-1]), arg0->unkF, 0);
            }
            arg0->unkD++;
        }
        break;
    case 2:
        if (sndGetEngineState() != 0) {
            break;
        }
        for (i = 0; i < D_800F05F0_COUNT; i++) { // The original reads entry without setting it when no slot matches.
            if (D_800F05F0[i].unk1 == 1 && D_800F05F0[i].unk0 == arg0->unkC) {
                entry = &D_800F05F0[i];
                break;
            }
        }
        // Reading unk04[0] through a pointer local is odd, but the original code only comes out of that form.
        offset = &func_801A0000.unk04[0];
        dst = entry->unk8.ptr;
        func_800B3574(dst, FUNC_801A0000_DATA(*offset), func_801A0000.unk04[3] - *offset);
        // parts holds byte offsets from the start of the parts array, not pointers.
        entry->unkC.mesh.parts[2] = dst + FUNC_800BA640_HEADER_SIZE - (u8 *)entry->unkC.mesh.parts;
        entry->unk24 = arg0->unkF;
        dst += func_801A0000.unk04[1] - *offset;
        entry->unkC.ptr.unk18 = dst;
        dst += func_801A0000.unk04[2] - func_801A0000.unk04[1];
        entry->unk28 = dst;
        return FUNC_800BA640_DONE;
    }
    return 0;
}

s32 func_800BA874(func_800BAAC8_entry *arg0) {
    func_800B4BAC_buffer *buffer;
    u8 *dst;
    s32 i;

    switch (arg0->unkD) {
    case 0:
        func_800C52D0(arg0->unkC + 0x96, &func_801A0000);
        arg0->unkD++;
        break;
    case 1:
        if (D_800F1B90 >= 0) {
            D_800F05E4 = func_800B91E4();
            D_800F05E4->unk1 = 3;
            D_800F05E4->unk0 = arg0->unkC;
            D_800F05E4->unk2 = 0;
            D_800F05E4->unk24 = 0xFF;
            buffer = &func_801A0000;
            func_800B3574(D_800F082C, (u8 *)buffer + buffer->unk04[0], buffer->unk04[2] - buffer->unk04[0]);
            D_800F05E4->unk4 = 0;
            D_800F05E4->unk8.word = 0;
            for (i = 0; i < D_800F05F0_COUNT; i++) {
                if (D_800F05F0[i].unk1 == 3 && D_800F05F0[i].unk0 == FUNC_800BA874_UNK_8E) {
                    D_800F05E8 = &D_800F05F0[i];
                }
            }
            D_800F05E4->unkC.ptr.unkC = D_800F05E8->unkC.ptr.unkC;
            D_800F05E4->unkC.ptr.unk10 = D_800E3E7C;
            D_800F05E4->unkC.ptr.unk14 = D_800F05E8->unkC.ptr.unk14;
            D_800F05E4->unk30 = NULL;
            D_800F05E4->unkC.ptr.unk18 = D_800F05E8->unkC.ptr.unk18;
            D_800F05E4->unk2C = D_800F05E8->unk2C;
            dst = D_800F082C;
            D_800F05E4->unk1C[0] = dst;
            dst += buffer->unk04[1] - buffer->unk04[0];
            D_800F05E4->unk1C[1] = dst;
            dst += buffer->unk04[2] - buffer->unk04[1];
            D_800F082C = dst;
            // unk084 is a byte pointer in the shared slot struct.
            D_800EF2D0[arg0->unkF].unk084 = (u8 *)D_800F05E4;
            D_800EF2D0[arg0->unkF].unk060.mesh = &D_800F05E4->unkC.mesh;
            // The two copied blocks are untyped bytes until the entity points at them.
            arg0->unk10->entityData = (BattleEntityData **)&D_800F05E4->unk1C[0];
            arg0->unk10->monsterAiSection = (Unk4Struct **)&D_800F05E4->unk1C[1];
            return 2;
        }
        break;
    }
    return 0;
}

/**
 * @brief Call func_800B2B68 with D_800F0830.
 */
s32 func_800BAAA4(void) {
    return func_800B2B68(&D_800F0830);
}

void func_800BAAC8(s32 arg0, s32 arg1, BattleEntity *arg2) {
    func_800BAAC8_entry *entry;
    s32 (*handler)(func_800BAAC8_entry *node);

    func_800B2A00(&D_800F0830, D_800F0840, 0x14, 1);
    if (arg0 < 0x10) {
        if (arg0 != 7) {
            handler = func_800B9BF8;
        } else {
            handler = func_800B9F34;
        }
    } else if (arg0 < 0x1000) {
        if (arg0 == 0x8F) {
            handler = func_800BA874;
        } else {
            handler = func_800B97D8;
        }
    } else {
        arg0 -= 0x1000;
        if (arg0 == 7) {
            return;
        }
        if (arg0 != 1 && arg0 != 9) {
            handler = func_800BA2D0;
        } else {
            handler = func_800BA640;
        }
    }
    entry = func_800B2A84(&D_800F0830, handler);
    entry->unkC = arg0;
    entry->unkF = arg1;
    entry->unkE = 0;
    entry->unkD = 0;
    entry->unk10 = arg2;
}

void func_800BABC0(u8 *arg0, u32 arg1) {
    s32 i;
    s32 j;

    func_800B3574(arg0, arg0 + arg1, D_800F082C - arg0 - arg1);
    for (i = 0; i < D_800F05F0_COUNT; i++) {
        if (D_800F05F0[i].unk1 == 3) {
            if (arg0 < D_800F05F0[i].unkC.ptr.unkC) {
                D_800F05F0[i].unkC.ptr.unkC -= arg1;
            }
            if (arg0 < D_800F05F0[i].unkC.ptr.unk10) {
                D_800F05F0[i].unkC.ptr.unk10 -= arg1;
            }
            if (arg0 < D_800F05F0[i].unkC.ptr.unk14) {
                D_800F05F0[i].unkC.ptr.unk14 -= arg1;
            }
            if (arg0 < D_800F05F0[i].unkC.ptr.unk18) {
                D_800F05F0[i].unkC.ptr.unk18 -= arg1;
            }
            for (j = 0; j < 2; j++) {
                if (arg0 < D_800F05F0[i].unk1C[j]) {
                    D_800F05F0[i].unk1C[j] -= arg1;
                }
            }
            if (arg0 < D_800F05F0[i].unk28) {
                D_800F05F0[i].unk28 -= arg1;
            }
            if (arg0 < D_800F05F0[i].unk2C) {
                D_800F05F0[i].unk2C -= arg1;
            }
            if (arg0 < D_800F05F0[i].unk30) {
                D_800F05F0[i].unk30 -= arg1 / 2 * 2;
            }
        }
    }
    D_800F082C -= arg1;
}

void func_800BAD28(EffectMesh *arg0) {
    D_800F05F0_Entry *entry;
    D_800F05F0_Entry *scan;
    s32 i;

    entry = D_800F05F0;
    for (i = 0; i < D_800F05F0_COUNT; i++) {
        if (&entry->unkC.mesh == arg0) {
            break;
        }
        // The match needs the pointer walk; indexing rebuilds the pointer after the loop.
        entry++;
    }
    if (entry->unk1 != 3) {
        return;
    }
    func_800BABC0(entry->unkC.ptr.unkC, entry->unk4);
    entry->unk1 = 0;
    for (i = 0; i < D_800F05F0_COUNT; i++) {
        scan = &D_800F05F0[i];
        if (scan->unk1 == 3 && scan->unk0 == entry->unk0) {
            return;
        }
    }
    func_800BABC0(entry->unkC.ptr.unk10, entry->unk8.word);
    D_800F0856 &= ~entry->unk2;
    if (entry->unk24 != 0xFF) {
        D_800F0858 &= ~(1 << entry->unk24);
    }
}

/**
 * @brief Clear the active byte of entries matching a given ID.
 *
 * Iterates 11 entries at stride 0x34 from D_800F05F0. If an entry's
 * first byte matches a0 or a0 + 0x1000, clears byte[1] of that entry.
 *
 * @param a0 ID to match against (also checks a0 + 0x1000).
 */
void func_800BAE28(s32 a0) {
    D_800F05F0_Entry *entry = D_800F05F0;
    s32 i = 0;
    s32 match2 = a0 + 0x1000;

    do {
        if (entry->unk0 == a0 || entry->unk0 == match2) {
            entry->unk1 = 0;
        }
        i++;
        entry++;
    } while (i < D_800F05F0_COUNT);
}

void func_800BAE6C(void) {
    s32 i;

    // The buffer starts where func_8013E000's code sits, so that code memory is reused as data.
    D_800F082C = (u8 *)func_8013E000;
    D_800F085C = (u8 *)D_80170000;
    for (i = 0; i < D_800F05F0_COUNT; i++) {
        D_800F05F0[i].unk1 = 0;
    }
    D_800F0854 = 0;
    D_800F0856 = 0x3F;
    D_800F0858 = 0;
    D_800F0860 = D_801E8000;
}

/**
 * @brief Clear the global D_800F1668 to zero.
 */
void func_800BAEDC(void) {
    *(s32 *)D_800F1668 = 0;
}
