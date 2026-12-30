/**
 * @file effect_209.c
 * @brief "Sorceress" Spawn
 */
#include "common.h"
#include "battle/bc_object11.h"
#include "psxsdk/libcd.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "psxsdk/inline_c.h"
#include "effect/lib/emit_common.h"
#include "effect/lib/emit_mode.h"
#include "battle/bc_object14.h"
#include "stage/stage.h"
#include "stage/stage_137.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/effect_209.h"
#include "effect/gte_func_801A2144.h"
#include "peripherals/vibration.h"
#include "psxsdk/libc.h"

typedef struct {
    /** 0x00 */ func_800BB1B4_arg1 unk0;
    /** 0x2C */ s32 unk2C;
    /** 0x30 */ s32 unk30;
    /** 0x34 */ RECT unk34;
    /** 0x3C */ s32 unk3C;
    /** 0x40 */ u8 pad40[0x44 - 0x40];
    /** 0x44 */ s32 unk44;
    /** 0x48 */ s32 unk48;
    /** 0x4C */ SVECTOR unk4C[4];
    /** 0x6C */ u32 unk6C;
    /** 0x70 */ s32 unk70[4];
    /** 0x80 */ u8 pad80[0x88 - 0x80];
    /** 0x88 */ u32 unk88;
    /** 0x8C */ u32 unk8C;
    /** 0x90 */ MATRIX unk90;
} func_801A4A90_arg0;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
} D_801AD8BC_entry;

extern D_801AD8BC_entry D_801AD8BC[4];

extern u16 D_801AD8DC[2];

extern POLY_F4 D_801AD88C[2];

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
} D_801AD86C_entry;

extern D_801AD86C_entry D_801AD86C[4];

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
} func_801A31E0_packet;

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
} func_801A2B50_packet;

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
} func_801A254C_packet;

typedef union {
    /** 0x00 */ u32 word;
    /** 0x00 */ CVECTOR cv;
} func_801A3A00_colour;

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
    /** 0x5C */ func_801A3A00_colour unk5C[5];
    /** 0x70 */ s32 unk70;
    /** 0x74 */ s32 unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ s32 unk7C;
    /** 0x80 */ s32 unk80;
    /** 0x84 */ s32 unk84;
    /** 0x88 */ u32 unk88;
    /** 0x8C */ u32 unk8C;
} func_801A3A00_arg0;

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
} func_801A3A00_prim;

static func_801A3A00_prim *func_801A31E0(func_801A3A00_arg0 *arg0, u32 *arg1, s32 arg2, func_801A3A00_prim *arg3);

static func_801A3A00_prim *func_801A2B50(func_801A3A00_arg0 *arg0, u32 *arg1, s32 arg2, func_801A3A00_prim *arg3);

static func_801A3A00_prim *func_801A254C(func_801A3A00_arg0 *arg0, u32 *arg1, s32 arg2, func_801A3A00_prim *arg3);

static func_801A3A00_prim *func_801A2040(func_801A3A00_arg0 *arg0, u32 *arg1, s32 arg2, func_801A3A00_prim *arg3);

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ u32 unk18;
    /** 0x1C */ u16 unk1C;
    /** 0x1E */ u16 unk1E;
    /** 0x20 */ u32 unk20;
    /** 0x24 */ u16 unk24;
    /** 0x26 */ u16 unk26;
    /** 0x28 */ u32 unk28;
} func_801A1224_packet;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ u32 unk18;
    /** 0x1C */ u16 unk1C;
    /** 0x1E */ u16 unk1E;
    /** 0x20 */ u32 unk20;
} func_801A0EFC_packet;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ u32 unk1C;
} func_801A0420_packet;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ u32 unk18;
} func_801A0138_packet;

extern u8 *D_801AE740;

extern func_800B2A84_List D_801AE72C;

extern func_800B2A84_List D_801AD90C;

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
} D_801AE72C_Node;

typedef struct {
    /** 0x00 */ BattleEffectPrim unk0;
    /** 0x58 */ u32 unk58;
    /** 0x5C */ u32 unk5C;
} func_801A1E10_arg0;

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
} func_801A36C4_prim;

func_801A36C4_prim *func_801A1224(func_801A1E10_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);

func_801A36C4_prim *func_801A0EFC(func_801A1E10_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);

func_801A36C4_prim *func_801A0760(func_801A1E10_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);

func_801A36C4_prim *func_801A0420(func_801A1E10_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);

func_801A36C4_prim *func_801A0138(func_801A1E10_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801AD90C_Node;

static s32 func_801A78F8(D_801AD90C_Node *arg0);

extern u8 *D_801AE73C;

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
} func_801A0AFC_packet;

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
} func_801A15CC_packet;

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
} func_801A19A8_packet;

#define D_801AE74C_ROW_COUNT 28
#define D_801AE74C_COLUMN_COUNT 41

// A point of the grid: where it is on the screen, and in space. The pad says on which edges it lies.
typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ SVECTOR unk4;
} D_801AE74C_Entry; /* 0xC */

#define D_801AE74C_UNK4_PAD_FLAG_1 0x1
#define D_801AE74C_UNK4_PAD_FLAG_2 0x2

typedef struct {
    /** 0x00 */ D_801AE74C_Entry *unk0[4];
    /** 0x10 */ POLY_FT4 unk10[2];
} D_801B1D1C_Entry; /* 0x60 */

typedef struct {
    /** 0x0 */ SVECTOR unk0;
    /** 0x8 */ DVECTOR unk8;
} func_801A53C4_work;

// A primitive between two texture window commands, which the GPU gets as one packet.
typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ s32 unk1C;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ u8 pad22[0x24 - 0x22];
    /** 0x24 */ u32 unk24;
} func_801A3C98_tri; /* 0x28 */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ s32 unk1C;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ u8 pad22[0x24 - 0x22];
    /** 0x24 */ s32 unk24;
    /** 0x28 */ s16 unk28;
    /** 0x2A */ u8 pad2A[0x2C - 0x2A];
    /** 0x2C */ u32 unk2C;
} func_801A3C98_quad; /* 0x30 */

typedef union {
    POLY_FT3 ft3;
    POLY_FT4 ft4;
} func_801A3C98_packet;

#define D_801AD8EC_COUNT 2
#define D_801AD91C_COUNT 100

extern s32 D_801A823C[];
extern s32 D_801A96B4[];
extern s32 D_801AA7EC[];
extern s32 D_801AAFDC[];
extern u8 D_801A79EC[];
extern u8 D_801AD1C4[];
extern u8 D_801AD2F0[];
extern u8 D_801AD4E4[];
extern s32 *D_801AD774[];
extern u32 D_801AD7A4[];
extern u32 D_801AD7C4[];
extern u32 D_801AD824[];
extern EffectAnimSet *D_801AD8E0;
extern s32 D_801AD8E4;
extern s32 D_801AD8E8;
extern D_801AD90C_Node D_801AD8EC[D_801AD8EC_COUNT];
extern D_801AE72C_Node D_801AD91C[D_801AD91C_COUNT];
extern D_801AE74C_Entry D_801AE74C[D_801AE74C_ROW_COUNT][D_801AE74C_COLUMN_COUNT];
extern D_801B1D1C_Entry *D_801B1D1C;
extern CVECTOR D_801B1D20;
extern CVECTOR D_801B1D24;
extern CVECTOR D_801B1D28;
extern CVECTOR D_801B1D2C;
extern s32 D_801B1D30;
extern u8 D_801B1D34[];

static s32 func_801A7950(D_801AE72C_Node *arg0);

static func_801A36C4_prim *func_801A0AFC(func_801A1E10_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);
static func_801A36C4_prim *func_801A15CC(func_801A1E10_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);
static func_801A36C4_prim *func_801A19A8(func_801A1E10_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);
static void *func_801A3C98(func_801A4A90_arg0 *arg0, u32 *arg1, s32 arg2, func_801A3C98_packet *arg3);
s32 func_801A47E4(EffectMesh *arg0, func_801A4A90_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4);
static void func_801A51CC(void);
static void func_801A53C4(s32 arg0, s32 arg1);
static void func_801A567C(s32 arg0, s32 arg1);
static void func_801A582C(void);
static void func_801A58A8(s32 arg0);
static s32 func_801A59D0(D_801AE72C_Node *arg0);
static s32 func_801A5E1C(D_801AE72C_Node *arg0);
static s32 func_801A5FC4(D_801AE72C_Node *arg0);
static s32 func_801A61D4(D_801AE72C_Node *arg0);
static s32 func_801A63E4(D_801AE72C_Node *arg0);
static s32 func_801A659C(D_801AE72C_Node *arg0);
static s32 func_801A6788(D_801AE72C_Node *arg0);
static s32 func_801A692C(D_801AE72C_Node *arg0);
static s32 func_801A709C(D_801AE72C_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801AD90C_Node *head;
    D_801AE72C_Node *task;

    D_801AE73C = D_801B1D34;
    D_801B1D1C = (D_801B1D1C_Entry *)D_801B1D34;
    D_801AD8E0 = arg0;
    D_801AD8E4 = arg0->anims->parts->half[0].unk0;
    D_801AD8E8 = arg0->slot;
    func_800B2A00(&D_801AD90C, D_801AD8EC, sizeof(D_801AD90C_Node), D_801AD8EC_COUNT);
    head = func_800B2A84(&D_801AD90C, func_801A7950);
    head->unkC = 0;
    func_800B2A00(&D_801AE72C, D_801AD91C, sizeof(D_801AE72C_Node), D_801AD91C_COUNT);
    if (D_800EF2D0[D_801AD8E8].unk4 == 0x85) {
        task = func_800B2A84(&D_801AE72C, func_801A709C);
    } else {
        task = func_800B2A84(&D_801AE72C, func_801A692C);
    }
    task->unkC = 0;
    func_800C3BE0(D_801A79EC);
    func_800BB084(D_801B1D34);
    return &D_801AD90C;
}

func_801A36C4_prim *func_801A0138(func_801A1E10_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3) {
    EffectEmitTri *tri;
    func_801A0138_packet *prim;
    s32 *cursor;
    s32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk0.unk20;
    verts = arg0->unk0.unk04;
    prim = (func_801A0138_packet *)arg3;
    count = cursor[0];
    arg0->unk0.unk20 = cursor + 1;

    tri = (EffectEmitTri *)arg0->unk0.unk20;
    for (i = 0; i < count; i++, tri++) {

        do {
            gte_ldv3(&verts[tri->idx0], &verts[tri->idx1], &verts[tri->idx2]);
        } while (0);
        gte_rtpt();
        setlen(prim, 6);
        colour = tri->colour;
        prim->unk8 = colour;
        if (arg0->unk0.flags & EFFECT_EMIT_SEMITRANS) {
            prim->unk8 = colour | EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk0.flags & EFFECT_EMIT_OPAQUE) {
            prim->unk8 &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&arg0->unk0.unk30);
        if (!(arg0->unk0.unk30 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk0.unk24);
            if (arg0->unk0.unk24 != 0 && (arg0->unk0.unk24 >= 0 || (arg0->unk0.flags & EFFECT_EMIT_TWO_SIDED))) {
                gte_stsxy3(&prim->unkC, &prim->unk10, &prim->unk14);
                gte_avsz3();
                if (prim->unkC >= EFFECT_EMIT_CLIP_X) {
                    reject = EFFECT_CLIP_X0;
                }
                if (prim->unk10 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X1;
                }
                if (prim->unk14 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X2;
                }
                if (prim->unkE >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y0;
                }
                if (prim->unk12 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y1;
                }
                if (prim->unk16 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y2;
                }
                if ((reject & EFFECT_CLIP_TRI_X) != EFFECT_CLIP_TRI_X &&
                    (reject & EFFECT_CLIP_TRI_Y) != EFFECT_CLIP_TRI_Y) {
                    gte_stotz(&arg0->unk0.unk2C);
                    if (arg0->unk0.flags & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&prim->unk8);
                        gte_lddp(arg0->unk0.depth);
                        gte_dpcs();
                        gte_strgb(&prim->unk8);
                    }
                    prim->unk4 = arg0->unk58;
                    prim->unk18 = arg0->unk5C;
                    addPrim(&arg1[arg0->unk0.unk2C >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk0.unk20 = (s32 *)tri;
    return (func_801A36C4_prim *)prim;
}

func_801A36C4_prim *func_801A0420(func_801A1E10_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3) {
    EffectEmitQuad *quad;
    func_801A0420_packet *prim;
    s32 *cursor;
    s32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk0.unk20;
    verts = arg0->unk0.unk04;
    prim = (func_801A0420_packet *)arg3;
    count = cursor[0];
    arg0->unk0.unk20 = cursor + 1;

    quad = (EffectEmitQuad *)arg0->unk0.unk20;
    for (i = 0; i < count; i++, quad++) {
        gte_ldv3(&verts[quad->idx0], &verts[quad->idx1], &verts[quad->idx2]);
        gte_rtpt();
        setlen(prim, 7);
        colour = quad->colour;
        prim->unk8 = colour;
        if (arg0->unk0.flags & EFFECT_EMIT_SEMITRANS) {
            prim->unk8 = colour | EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk0.flags & EFFECT_EMIT_OPAQUE) {
            prim->unk8 &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&arg0->unk0.unk30);
        if (!(arg0->unk0.unk30 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk0.unk24);
            if (arg0->unk0.unk24 != 0 && (arg0->unk0.unk24 >= 0 || (arg0->unk0.flags & EFFECT_EMIT_TWO_SIDED))) {
                gte_stsxy3(&prim->unkC, &prim->unk10, &prim->unk14);
                gte_ldv0(&verts[quad->idx3]);
                gte_rtps();
                if (prim->unkC >= EFFECT_EMIT_CLIP_X) {
                    reject = EFFECT_CLIP_X0;
                }
                if (prim->unk10 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X1;
                }
                if (prim->unk14 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X2;
                }
                if (prim->unkE >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y0;
                }
                if (prim->unk12 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y1;
                }
                if (prim->unk16 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y2;
                }
                gte_stsxy(&prim->unk18);
                gte_avsz4();
                if (prim->unk18 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X3;
                }
                if (prim->unk1A >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y3;
                }
                if ((reject & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X &&
                    (reject & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                    gte_stotz(&arg0->unk0.unk2C);
                    if (arg0->unk0.flags & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&prim->unk8);
                        gte_lddp(arg0->unk0.depth);
                        gte_dpcs();
                        gte_strgb(&prim->unk8);
                    }
                    prim->unk4 = arg0->unk58;
                    prim->unk1C = arg0->unk5C;
                    addPrim(&arg1[arg0->unk0.unk2C >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk0.unk20 = (s32 *)quad;
    return (func_801A36C4_prim *)prim;
}

func_801A36C4_prim *func_801A0760(func_801A1E10_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3) {
    EffectEmitTexTri *tri;
    func_801A36C4_prim *prim;
    s32 *cursor;
    s32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk0.unk20;
    verts = arg0->unk0.unk04;
    prim = arg3;
    count = cursor[0];
    arg0->unk0.unk20 = cursor + 1;

    tri = (EffectEmitTexTri *)arg0->unk0.unk20;
    for (i = 0; i < count; i++, tri++) {

        do {
            gte_ldv3(&verts[tri->idx0], &verts[tri->idx1], &verts[(u16)tri->idx2uv2]);
        } while (0);
        gte_rtpt();
        setlen(prim, 9);
        colour = tri->colour;
        prim->unk8 = colour;
        if (arg0->unk0.flags & EFFECT_EMIT_SEMITRANS) {
            prim->unk8 = colour | EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk0.flags & EFFECT_EMIT_OPAQUE) {
            prim->unk8 &= ~EFFECT_PRIM_CODE(2);
        }
        prim->unk10.word = tri->uv0 + arg0->unk0.unk18;
        prim->unk18.word = tri->uv1 + arg0->unk0.unk18;
        prim->unk20.word = (tri->idx2uv2 >> 16) + arg0->unk0.unk18;
        gte_stflg(&arg0->unk0.unk30);
        if (!(arg0->unk0.unk30 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            if (arg0->unk0.flags & EFFECT_EMIT_TPAGE_ADD) {
                prim->unk18.h.id = prim->unk18.h.id + arg0->unk0.unk10;
            } else if (arg0->unk0.flags & EFFECT_EMIT_TPAGE_SET) {
                prim->unk18.h.id = arg0->unk0.unk10;
            }
            if (arg0->unk0.flags & EFFECT_EMIT_CLUT_ADD) {
                prim->unk10.h.id = prim->unk10.h.id + arg0->unk0.cmd;
            } else if (arg0->unk0.flags & EFFECT_EMIT_CLUT_SET) {
                prim->unk10.h.id = arg0->unk0.cmd;
            }
            reject = 0;
            gte_stopz(&arg0->unk0.unk24);
            if (arg0->unk0.unk24 != 0 && (arg0->unk0.unk24 >= 0 || (arg0->unk0.flags & EFFECT_EMIT_TWO_SIDED))) {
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
                    gte_stotz(&arg0->unk0.unk2C);
                    if (arg0->unk0.flags & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&prim->unk8);
                        gte_lddp(arg0->unk0.depth);
                        gte_dpcs();
                        gte_strgb(&prim->unk8);
                    }
                    prim->unk4 = arg0->unk58;
                    prim->unk24 = arg0->unk5C;
                    addPrim(&arg1[arg0->unk0.unk2C >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk0.unk20 = (s32 *)tri;
    return prim;
}

static func_801A36C4_prim *func_801A0AFC(func_801A1E10_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3) {
    EffectEmitTexQuad *quad;
    func_801A0AFC_packet *prim;
    s32 *cursor;
    s32 *verts;
    u32 colour;
    u32 uv;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk0.unk20;
    verts = arg0->unk0.unk04;
    prim = (func_801A0AFC_packet *)arg3;
    count = cursor[0];
    arg0->unk0.unk20 = cursor + 1;

    quad = (EffectEmitTexQuad *)arg0->unk0.unk20;
    for (i = 0; i < count; i++, quad++) {
        gte_ldv3(&verts[quad->idx0], &verts[quad->idx1], &verts[quad->idx2]);
        gte_rtpt();
        setlen(prim, 11);
        colour = quad->colour;
        prim->unk8 = colour;
        if (arg0->unk0.flags & EFFECT_EMIT_SEMITRANS) {
            prim->unk8 = colour | EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk0.flags & EFFECT_EMIT_OPAQUE) {
            prim->unk8 &= ~EFFECT_PRIM_CODE(2);
        }
        prim->unk10.word = quad->uv0 + arg0->unk0.unk18;
        prim->unk18.word = quad->uv1 + arg0->unk0.unk18;
        uv = quad->uv23 + (arg0->unk0.unk18 + (arg0->unk0.unk18 << 16));
        prim->unk20.word = uv;
        prim->unk28.word = uv >> 16;
        gte_stflg(&arg0->unk0.unk30);
        if (!(arg0->unk0.unk30 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            if (arg0->unk0.flags & EFFECT_EMIT_TPAGE_ADD) {
                prim->unk18.h.id = prim->unk18.h.id + arg0->unk0.unk10;
            } else if (arg0->unk0.flags & EFFECT_EMIT_TPAGE_SET) {
                prim->unk18.h.id = arg0->unk0.unk10;
            }
            if (arg0->unk0.flags & EFFECT_EMIT_CLUT_ADD) {
                prim->unk10.h.id = prim->unk10.h.id + arg0->unk0.cmd;
            } else if (arg0->unk0.flags & EFFECT_EMIT_CLUT_SET) {
                prim->unk10.h.id = arg0->unk0.cmd;
            }
            reject = 0;
            gte_stopz(&arg0->unk0.unk24);
            if (arg0->unk0.unk24 != 0 && (arg0->unk0.unk24 >= 0 || (arg0->unk0.flags & EFFECT_EMIT_TWO_SIDED))) {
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
                    gte_stotz(&arg0->unk0.unk2C);
                    if (arg0->unk0.flags & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&prim->unk8);
                        gte_lddp(arg0->unk0.depth);
                        gte_dpcs();
                        gte_strgb(&prim->unk8);
                    }
                    prim->unk4 = arg0->unk58;
                    prim->unk2C = arg0->unk5C;
                    addPrim(&arg1[arg0->unk0.unk2C >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk0.unk20 = (s32 *)quad;
    return (func_801A36C4_prim *)prim;
}

func_801A36C4_prim *func_801A0EFC(func_801A1E10_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3) {
    EffectEmitGouraudTri *tri;
    func_801A0EFC_packet *prim;
    s32 *cursor;
    s32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk0.unk20;
    verts = arg0->unk0.unk04;
    prim = (func_801A0EFC_packet *)arg3;
    count = cursor[0];
    arg0->unk0.unk20 = cursor + 1;

    tri = (EffectEmitGouraudTri *)arg0->unk0.unk20;
    for (i = 0; i < count; i++, tri++) {

        do {
            gte_ldv3(&verts[tri->idx0], &verts[tri->idx1], &verts[tri->idx2]);
            gte_rtpt();
            setlen(prim, 8);
            colour = tri->colour0;
            prim->unk8 = colour;
            if (arg0->unk0.flags & EFFECT_EMIT_G_SEMITRANS) {
                prim->unk8 = colour | EFFECT_PRIM_CODE(2);
            }
            if (arg0->unk0.flags & EFFECT_EMIT_G_OPAQUE) {
                prim->unk8 &= ~EFFECT_PRIM_CODE(2);
            }
            gte_stflg(&arg0->unk0.unk30);
        } while (0);
        if (!(arg0->unk0.unk30 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk0.unk24);
            if (arg0->unk0.unk24 != 0 && (arg0->unk0.unk24 >= 0 || (arg0->unk0.flags & EFFECT_EMIT_G_TWO_SIDED))) {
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
                    gte_stotz(&arg0->unk0.unk2C);
                    if (arg0->unk0.flags & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&tri->colour1, &tri->colour2, &prim->unk8);
                        gte_lddp(arg0->unk0.depth);
                        gte_dpct();
                        gte_strgb3(&prim->unk10, &prim->unk18, &prim->unk8);
                    } else {
                        prim->unk10 = tri->colour1;
                        prim->unk18 = tri->colour2;
                    }
                    prim->unk4 = arg0->unk58;
                    prim->unk20 = arg0->unk5C;
                    addPrim(&arg1[arg0->unk0.unk2C >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk0.unk20 = (s32 *)tri;
    return (func_801A36C4_prim *)prim;
}

func_801A36C4_prim *func_801A1224(func_801A1E10_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3) {
    EffectEmitGouraudQuad *quad;
    func_801A1224_packet *prim;
    s32 *cursor;
    s32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk0.unk20;
    verts = arg0->unk0.unk04;
    prim = (func_801A1224_packet *)arg3;
    count = cursor[0];
    arg0->unk0.unk20 = cursor + 1;

    quad = (EffectEmitGouraudQuad *)arg0->unk0.unk20;
    for (i = 0; i < count; i++, quad++) {

        do {
            gte_ldv3(&verts[quad->idx0], &verts[quad->idx1], &verts[quad->idx2]);
        } while (0);
        gte_rtpt();
        setlen(prim, 10);
        colour = quad->colour0;
        prim->unk8 = colour;
        if (arg0->unk0.flags & EFFECT_EMIT_G_SEMITRANS) {
            prim->unk8 = colour | EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk0.flags & EFFECT_EMIT_G_OPAQUE) {
            prim->unk8 &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&arg0->unk0.unk30);
        if (!(arg0->unk0.unk30 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk0.unk24);
            if (arg0->unk0.unk24 != 0 && (arg0->unk0.unk24 >= 0 || (arg0->unk0.flags & EFFECT_EMIT_G_TWO_SIDED))) {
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
                    gte_stotz(&arg0->unk0.unk2C);
                    if (arg0->unk0.flags & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&quad->colour1, &quad->colour2, &quad->colour3);
                        gte_lddp(arg0->unk0.depth);
                        gte_dpct();
                        gte_strgb3(&prim->unk10, &prim->unk18, &prim->unk20);
                        gte_ldrgb(&prim->unk8);
                        gte_dpcs();
                        gte_strgb(&prim->unk8);
                    } else {
                        prim->unk10 = quad->colour1;
                        prim->unk18 = quad->colour2;
                        prim->unk20 = quad->colour3;
                    }
                    prim->unk4 = arg0->unk58;
                    prim->unk28 = arg0->unk5C;
                    addPrim(&arg1[arg0->unk0.unk2C >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk0.unk20 = (s32 *)quad;
    return (func_801A36C4_prim *)prim;
}

static func_801A36C4_prim *func_801A15CC(func_801A1E10_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3) {
    EffectEmitGouraudTexTri *tri;
    func_801A15CC_packet *prim;
    s32 *cursor;
    s32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk0.unk20;
    verts = arg0->unk0.unk04;
    prim = (func_801A15CC_packet *)arg3;
    count = cursor[0];
    arg0->unk0.unk20 = cursor + 1;

    tri = (EffectEmitGouraudTexTri *)arg0->unk0.unk20;
    for (i = 0; i < count; i++, tri++) {

        do {
            gte_ldv3(&verts[tri->idx0], &verts[tri->idx1], &verts[(u16)tri->idx2uv2]);
        } while (0);
        gte_rtpt();
        setlen(prim, 11);
        colour = tri->colour0;
        prim->unk8 = colour;
        if (arg0->unk0.flags & EFFECT_EMIT_G_SEMITRANS) {
            prim->unk8 = colour | EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk0.flags & EFFECT_EMIT_G_OPAQUE) {
            prim->unk8 &= ~EFFECT_PRIM_CODE(2);
        }
        prim->unk10.word = tri->uv0 + arg0->unk0.unk18;
        prim->unk1C.word = tri->uv1 + arg0->unk0.unk18;
        prim->unk28.word = (tri->idx2uv2 >> 16) + arg0->unk0.unk18;
        gte_stflg(&arg0->unk0.unk30);
        if (!(arg0->unk0.unk30 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            if (arg0->unk0.flags & EFFECT_EMIT_TPAGE_ADD) {
                prim->unk1C.h.id = prim->unk1C.h.id + arg0->unk0.unk10;
            } else if (arg0->unk0.flags & EFFECT_EMIT_TPAGE_SET) {
                prim->unk1C.h.id = arg0->unk0.unk10;
            }
            if (arg0->unk0.flags & EFFECT_EMIT_CLUT_ADD) {
                prim->unk10.h.id = prim->unk10.h.id + arg0->unk0.cmd;
            } else if (arg0->unk0.flags & EFFECT_EMIT_CLUT_SET) {
                prim->unk10.h.id = arg0->unk0.cmd;
            }
            reject = 0;
            gte_stopz(&arg0->unk0.unk24);
            if (arg0->unk0.unk24 != 0 && (arg0->unk0.unk24 >= 0 || (arg0->unk0.flags & EFFECT_EMIT_G_TWO_SIDED))) {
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
                    gte_stotz(&arg0->unk0.unk2C);
                    if (arg0->unk0.flags & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&tri->colour1, &tri->colour2, &prim->unk8);
                        gte_lddp(arg0->unk0.depth);
                        gte_dpct();
                        gte_strgb3(&prim->unk14, &prim->unk20, &prim->unk8);
                    } else {
                        prim->unk14 = tri->colour1;
                        prim->unk20 = tri->colour2;
                    }
                    prim->unk4 = arg0->unk58;
                    prim->unk2C = arg0->unk5C;
                    addPrim(&arg1[arg0->unk0.unk2C >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk0.unk20 = (s32 *)tri;
    return (func_801A36C4_prim *)prim;
}

static func_801A36C4_prim *func_801A19A8(func_801A1E10_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3) {
    EffectEmitGouraudTexQuad *quad;
    func_801A19A8_packet *prim;
    s32 *cursor;
    s32 *verts;
    u32 colour;
    u32 uv;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk0.unk20;
    verts = arg0->unk0.unk04;
    prim = (func_801A19A8_packet *)arg3;
    count = cursor[0];
    arg0->unk0.unk20 = cursor + 1;

    quad = (EffectEmitGouraudTexQuad *)arg0->unk0.unk20;
    for (i = 0; i < count; i++, quad++) {
        gte_ldv3(&verts[quad->idx0], &verts[quad->idx1], &verts[quad->idx2]);
        gte_rtpt();
        setlen(prim, 14);
        colour = quad->colour0;
        prim->unk8 = colour;
        if (arg0->unk0.flags & EFFECT_EMIT_G_SEMITRANS) {
            prim->unk8 = colour | EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk0.flags & EFFECT_EMIT_G_OPAQUE) {
            prim->unk8 &= ~EFFECT_PRIM_CODE(2);
        }
        prim->unk10.word = quad->uv0 + arg0->unk0.unk18;
        prim->unk1C.word = quad->uv1 + arg0->unk0.unk18;
        uv = quad->uv23 + (arg0->unk0.unk18 + (arg0->unk0.unk18 << 16));
        prim->unk28.word = uv;
        prim->unk34.word = uv >> 16;
        gte_stflg(&arg0->unk0.unk30);
        if (!(arg0->unk0.unk30 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            if (arg0->unk0.flags & EFFECT_EMIT_TPAGE_ADD) {
                prim->unk1C.h.id = prim->unk1C.h.id + arg0->unk0.unk10;
            } else if (arg0->unk0.flags & EFFECT_EMIT_TPAGE_SET) {
                prim->unk1C.h.id = arg0->unk0.unk10;
            }
            if (arg0->unk0.flags & EFFECT_EMIT_CLUT_ADD) {
                prim->unk10.h.id = prim->unk10.h.id + arg0->unk0.cmd;
            } else if (arg0->unk0.flags & EFFECT_EMIT_CLUT_SET) {
                prim->unk10.h.id = arg0->unk0.cmd;
            }
            reject = 0;
            gte_stopz(&arg0->unk0.unk24);
            if (arg0->unk0.unk24 != 0 && (arg0->unk0.unk24 >= 0 || (arg0->unk0.flags & EFFECT_EMIT_G_TWO_SIDED))) {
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
                    gte_stotz(&arg0->unk0.unk2C);
                    if (arg0->unk0.flags & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&quad->colour1, &quad->colour2, &quad->colour3);
                        gte_lddp(arg0->unk0.depth);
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
                    prim->unk4 = arg0->unk58;
                    prim->unk38 = arg0->unk5C;
                    addPrim(&arg1[arg0->unk0.unk2C >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk0.unk20 = (s32 *)quad;
    return (func_801A36C4_prim *)prim;
}

static func_801A36C4_prim *func_801A1E10(func_801A1E10_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3) {
    arg0->unk0.unk04 = arg0->unk0.dispatch + 2;
    arg0->unk0.unk20 = (s32 *)((u8 *)arg0->unk0.dispatch + *arg0->unk0.dispatch);
    if (!(arg0->unk0.flags & BATTLE_EFFECT_PRIM_FLAG_UNK1000)) {
        arg0->unk0.unk18 = 0;
    }
    gte_ldfcb(arg0->unk0.unk08.bytes.bgR, arg0->unk0.unk08.bytes.bgG, arg0->unk0.unk08.bytes.bgB);
    if (*arg0->unk0.unk20 != 0) {
        arg3 = func_801A0138(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk0.unk20++;
    }
    if (*arg0->unk0.unk20 != 0) {
        arg3 = func_801A0420(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk0.unk20++;
    }
    if (*arg0->unk0.unk20 != 0) {
        arg3 = func_801A0760(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk0.unk20++;
    }
    if (*arg0->unk0.unk20 != 0) {
        arg3 = func_801A0AFC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk0.unk20++;
    }
    if (*arg0->unk0.unk20 != 0) {
        arg3 = func_801A0EFC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk0.unk20++;
    }
    if (*arg0->unk0.unk20 != 0) {
        arg3 = func_801A1224(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk0.unk20++;
    }
    if (*arg0->unk0.unk20 != 0) {
        arg3 = func_801A15CC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk0.unk20++;
    }
    if (*arg0->unk0.unk20 != 0) {
        arg3 = func_801A19A8(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk0.unk20++;
    }
    return arg3;
}

static func_801A3A00_prim *func_801A2040(func_801A3A00_arg0 *arg0, u32 *arg1, s32 arg2, func_801A3A00_prim *arg3) {
    EffectEmitTexTri *tri;
    func_801A3A00_prim *prim;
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

static func_801A3A00_prim *func_801A254C(func_801A3A00_arg0 *arg0, u32 *arg1, s32 arg2, func_801A3A00_prim *arg3) {
    EffectEmitTexQuad *quad;
    func_801A254C_packet *prim;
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
    prim = (func_801A254C_packet *)arg3;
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
    return (func_801A3A00_prim *)prim;
}

static func_801A3A00_prim *func_801A2B50(func_801A3A00_arg0 *arg0, u32 *arg1, s32 arg2, func_801A3A00_prim *arg3) {
    EffectEmitGouraudTexTri *tri;
    func_801A2B50_packet *prim;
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
    prim = (func_801A2B50_packet *)arg3;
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
    return (func_801A3A00_prim *)prim;
}

static func_801A3A00_prim *func_801A31E0(func_801A3A00_arg0 *arg0, u32 *arg1, s32 arg2, func_801A3A00_prim *arg3) {
    EffectEmitGouraudTexQuad *quad;
    func_801A31E0_packet *prim;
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
    prim = (func_801A31E0_packet *)arg3;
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
    return (func_801A3A00_prim *)prim;
}

static func_801A3A00_prim *func_801A3A00(func_801A3A00_arg0 *arg0, u32 *arg1, s32 arg2, func_801A3A00_prim *arg3) {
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
        arg3 = func_801A2040(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk28++;
    }
    if (*arg0->unk28 != 0) {
        arg3 = func_801A254C(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk28++;
    }
    arg0->unk28 += 2;
    if (*arg0->unk28 != 0) {
        arg3 = func_801A2B50(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk28++;
    }
    if (*arg0->unk28 != 0) {
        arg3 = func_801A31E0(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk28++;
    }
    return arg3;
}

static void *func_801A3C98(func_801A4A90_arg0 *arg0, u32 *arg1, s32 arg2, func_801A3C98_packet *arg3) {
    EffectMeshTri *tri = (EffectMeshTri *)arg0->unk0.unk00;
    EffectMeshQuad *quad;
    SVECTOR *verts = (SVECTOR *)arg0->unk0.unk04;
    func_801A3C98_tri *wrapped3;
    func_801A3C98_quad *wrapped4;
    func_801A3C98_packet *packet = arg3;
    s32 width = arg0->unk34.w;
    s32 height = arg0->unk34.h;
    s32 word;
    s32 colour;
    s32 depth;
    s32 i;

    for (i = 0; i < arg0->unk0.unk08; i++, tri++) {
        gte_ldv3(&verts[tri->idx0 & EFFECT_MESH_INDEX_MASK], &verts[tri->idx1 & EFFECT_MESH_INDEX_MASK], &verts[tri->idx2 & EFFECT_MESH_INDEX_MASK]);
        gte_rtpt();
        packet->ft3.tag = EFFECT_PRIM_TAG(POLY_FT3);
        word = *(s32 *)&tri->uv1;
        colour = (word & 0x2000000) | EFFECT_PRIM_CODE(0x24);
        *(u32 *)&packet->ft3.r0 = arg0->unk0.unk1C.word | colour;
        *(u32 *)&packet->ft3.u0 = tri->uv0;
        *(u32 *)&packet->ft3.u1 = word & 0x1FFFFFF;
        gte_stflg(&arg0->unk48);
        if (arg0->unk48 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        gte_nclip();
        gte_stopz(&arg0->unk3C);
        if (arg0->unk3C <= 0) {
            continue;
        }
        gte_stsxy3(&packet->ft3.x0, &packet->ft3.x1, &packet->ft3.x2);
        gte_avsz3();
        *(s32 *)&packet->ft3.u2 = (s16)tri->uv2;
        gte_stotz(&arg0->unk44);
        depth = arg0->unk44 >> arg2;
        addPrim(&arg1[depth], packet);
        arg0->unk4C[0] = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk4C[1] = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk4C[2] = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
        arg0->unk70[0] = (arg0->unk4C[0].vx + arg0->unk2C) / 8;
        arg0->unk70[1] = (arg0->unk4C[1].vx + arg0->unk2C) / 8;
        arg0->unk70[2] = (arg0->unk4C[2].vx + arg0->unk2C) / 8;
        arg0->unk4C[0].vz = arg0->unk70[0] & ~0xFF;
        arg0->unk4C[1].vz = arg0->unk70[1] & ~0xFF;
        arg0->unk4C[2].vz = arg0->unk70[2] & ~0xFF;
        if (arg0->unk4C[0].vz != arg0->unk4C[1].vz || arg0->unk4C[0].vz != arg0->unk4C[2].vz) {
            arg0->unk4C[0].pad &= ~0xFF;
            arg0->unk4C[0].pad |= (arg0->unk70[0] - width) & 0xFF;
            arg0->unk4C[1].pad &= ~0xFF;
            arg0->unk4C[1].pad |= (arg0->unk70[1] - width) & 0xFF;
            arg0->unk4C[2].pad &= ~0xFF;
            arg0->unk4C[2].pad |= (arg0->unk70[2] - width) & 0xFF;
        }
        arg0->unk70[0] = (arg0->unk4C[0].vy + arg0->unk30) / 8;
        arg0->unk70[1] = (arg0->unk4C[1].vy + arg0->unk30) / 8;
        arg0->unk70[2] = (arg0->unk4C[2].vy + arg0->unk30) / 8;
        arg0->unk4C[0].vz = arg0->unk70[0] & ~0xFF;
        arg0->unk4C[1].vz = arg0->unk70[1] & ~0xFF;
        arg0->unk4C[2].vz = arg0->unk70[2] & ~0xFF;
        if (arg0->unk4C[0].vz != arg0->unk4C[1].vz || arg0->unk4C[0].vz != arg0->unk4C[2].vz) {
            arg0->unk4C[0].pad &= 0xFF;
            arg0->unk4C[0].pad |= ((arg0->unk70[0] - height) & 0xFF) << 8;
            arg0->unk4C[1].pad &= 0xFF;
            arg0->unk4C[1].pad |= ((arg0->unk70[1] - height) & 0xFF) << 8;
            arg0->unk4C[2].pad &= 0xFF;
            arg0->unk4C[2].pad |= ((arg0->unk70[2] - height) & 0xFF) << 8;
        }
        if (depth > 0) {
            depth--;
        }
        wrapped3 = (func_801A3C98_tri *)(&packet->ft3 + 1);
        wrapped3->tag = EFFECT_PRIM_TAG(func_801A3C98_tri);
        wrapped3->unk8 = arg0->unk6C | EFFECT_PRIM_CODE(0x26);
        wrapped3->unk10 = arg0->unk4C[0].pad;
        wrapped3->unk18 = arg0->unk4C[1].pad;
        wrapped3->unk20 = arg0->unk4C[2].pad;
        wrapped3->unkC = *(s32 *)&packet->ft3.x0;
        wrapped3->unk14 = *(s32 *)&packet->ft3.x1;
        wrapped3->unk1C = *(s32 *)&packet->ft3.x2;
        wrapped3->unk12 = getClut(320, 253);
        wrapped3->unk1A = getTPage(1, 1, 384, 256);
        wrapped3->unk4 = arg0->unk88;
        wrapped3->unk24 = arg0->unk8C;
        addPrim(&arg1[depth], wrapped3);
        packet = (func_801A3C98_packet *)(wrapped3 + 1);
    }
    quad = (EffectMeshQuad *)tri;
    for (i = 0; i < arg0->unk0.unk0A; i++, quad++) {
        gte_ldv3(&verts[quad->idx0 & EFFECT_MESH_INDEX_MASK], &verts[quad->idx1 & EFFECT_MESH_INDEX_MASK], &verts[quad->idx2 & EFFECT_MESH_INDEX_MASK]);
        gte_rtpt();
        packet->ft4.tag = EFFECT_PRIM_TAG(POLY_FT4);
        word = *(s32 *)&quad->uv1;
        colour = (word & 0x2000000) | EFFECT_PRIM_CODE(0x2C);
        *(u32 *)&packet->ft4.r0 = arg0->unk0.unk1C.word | colour;
        *(u32 *)&packet->ft4.u0 = quad->uv0;
        *(u32 *)&packet->ft4.u1 = word & 0x1FFFFFF;
        gte_stflg(&arg0->unk48);
        if (arg0->unk48 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        gte_nclip();
        gte_stopz(&arg0->unk3C);
        if (arg0->unk3C <= 0) {
            continue;
        }
        gte_stsxy3(&packet->ft4.x0, &packet->ft4.x1, &packet->ft4.x2);
        gte_ldv0(&verts[quad->idx3 & EFFECT_MESH_INDEX_MASK]);
        gte_rtps();
        depth = *(s32 *)&quad->uv2;
        *(s32 *)&packet->ft4.u2 = depth;
        *(s32 *)&packet->ft4.u3 = depth >> 16;
        gte_stsxy(&packet->ft4.x3);
        gte_avsz4();
        gte_stotz(&arg0->unk44);
        depth = arg0->unk44 >> arg2;
        addPrim(&arg1[depth], packet);
        arg0->unk4C[0] = verts[quad->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk4C[1] = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk4C[2] = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
        arg0->unk4C[3] = verts[quad->idx3 & EFFECT_MESH_INDEX_MASK];
        arg0->unk70[0] = (arg0->unk4C[0].vx + arg0->unk2C) / 8;
        arg0->unk70[1] = (arg0->unk4C[1].vx + arg0->unk2C) / 8;
        arg0->unk70[2] = (arg0->unk4C[2].vx + arg0->unk2C) / 8;
        arg0->unk70[3] = (arg0->unk4C[3].vx + arg0->unk2C) / 8;
        arg0->unk4C[0].vz = arg0->unk70[0] & ~0xFF;
        arg0->unk4C[1].vz = arg0->unk70[1] & ~0xFF;
        arg0->unk4C[2].vz = arg0->unk70[2] & ~0xFF;
        arg0->unk4C[3].vz = arg0->unk70[3] & ~0xFF;
        if (arg0->unk4C[0].vz != arg0->unk4C[1].vz || arg0->unk4C[0].vz != arg0->unk4C[2].vz || arg0->unk4C[0].vz != arg0->unk4C[3].vz) {
            arg0->unk4C[0].pad &= ~0xFF;
            arg0->unk4C[0].pad |= (arg0->unk70[0] - width) & 0xFF;
            arg0->unk4C[1].pad &= ~0xFF;
            arg0->unk4C[1].pad |= (arg0->unk70[1] - width) & 0xFF;
            arg0->unk4C[2].pad &= ~0xFF;
            arg0->unk4C[2].pad |= (arg0->unk70[2] - width) & 0xFF;
            arg0->unk4C[3].pad &= ~0xFF;
            arg0->unk4C[3].pad |= (arg0->unk70[3] - width) & 0xFF;
        }
        arg0->unk70[0] = (arg0->unk4C[0].vy + arg0->unk30) / 8;
        arg0->unk70[1] = (arg0->unk4C[1].vy + arg0->unk30) / 8;
        arg0->unk70[2] = (arg0->unk4C[2].vy + arg0->unk30) / 8;
        arg0->unk70[3] = (arg0->unk4C[3].vy + arg0->unk30) / 8;
        arg0->unk4C[0].vz = arg0->unk70[0] & ~0xFF;
        arg0->unk4C[1].vz = arg0->unk70[1] & ~0xFF;
        arg0->unk4C[2].vz = arg0->unk70[2] & ~0xFF;
        arg0->unk4C[3].vz = arg0->unk70[3] & ~0xFF;
        if (arg0->unk4C[0].vz != arg0->unk4C[1].vz || arg0->unk4C[0].vz != arg0->unk4C[2].vz || arg0->unk4C[0].vz != arg0->unk4C[3].vz) {
            arg0->unk4C[0].pad &= 0xFF;
            arg0->unk4C[0].pad |= ((arg0->unk70[0] - height) & 0xFF) << 8;
            arg0->unk4C[1].pad &= 0xFF;
            arg0->unk4C[1].pad |= ((arg0->unk70[1] - height) & 0xFF) << 8;
            arg0->unk4C[2].pad &= 0xFF;
            arg0->unk4C[2].pad |= ((arg0->unk70[2] - height) & 0xFF) << 8;
            arg0->unk4C[3].pad &= 0xFF;
            arg0->unk4C[3].pad |= ((arg0->unk70[3] - height) & 0xFF) << 8;
        }
        if (depth > 0) {
            depth--;
        }
        wrapped4 = (func_801A3C98_quad *)(&packet->ft4 + 1);
        wrapped4->tag = EFFECT_PRIM_TAG(func_801A3C98_quad);
        wrapped4->unk8 = arg0->unk6C | EFFECT_PRIM_CODE(0x2E);
        wrapped4->unk10 = arg0->unk4C[0].pad;
        wrapped4->unk18 = arg0->unk4C[1].pad;
        wrapped4->unk20 = arg0->unk4C[2].pad;
        wrapped4->unk28 = arg0->unk4C[3].pad;
        wrapped4->unkC = *(s32 *)&packet->ft4.x0;
        wrapped4->unk14 = *(s32 *)&packet->ft4.x1;
        wrapped4->unk1C = *(s32 *)&packet->ft4.x2;
        wrapped4->unk24 = *(s32 *)&packet->ft4.x3;
        wrapped4->unk12 = getClut(320, 253);
        wrapped4->unk1A = getTPage(1, 1, 384, 256);
        wrapped4->unk4 = arg0->unk88;
        wrapped4->unk2C = arg0->unk8C;
        addPrim(&arg1[depth], wrapped4);
        packet = (func_801A3C98_packet *)(wrapped4 + 1);
    }
    return packet;
}

#ifdef NON_MATCHING
s32 func_801A47E4(EffectMesh *arg0, func_801A4A90_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4) {
    u32 *offsets;
    EffectJoint *joints;
    MATRIX *mtx;
    s16 *stream;
    SVECTOR *out;
    s32 count;
    s32 jointCount;
    s32 vertCount;
    s32 uv;
    s32 i;
    s32 j;

    joints = arg0->skeleton->joints;
    offsets = arg0->parts;
    count = *offsets++;
    for (i = 0; i < count; i++) {
        stream = (s16 *)((u8 *)arg0->parts + *offsets++);
        if (arg1->unk0.unk20 & (1 << i)) {
            // The buffer func_800BB1B4 fills with screen points holds rotated vertices here.
            out = (SVECTOR *)arg1->unk0.unk04;
            jointCount = *stream++;
            for (j = 0; j < jointCount; j++) {
                mtx = &joints[*stream++].mtx;
                gte_SetRotMatrix(mtx);
                gte_SetTransMatrix(mtx);
                vertCount = *stream++;
                // Counting down is needed for the match.
                while (vertCount > 0) {
                    gte_func_801A2144_ld(stream);
                    stream += 3;
                    gte_rt();
                    vertCount--;
                    gte_func_801A2144_st(out);
                    out->pad = ((out->vx + arg1->unk2C) / 8) & 0xFF;
                    // Read back as unsigned: the match needs it, or gcc reuses the value it just stored.
                    uv = ((out->vy + arg1->unk30) / 8) & 0xFF;
                    uv = *(u16 *)&out->pad | uv << 8;
                    out->pad = uv;
                    out++;
                }
            }
            // The address is rounded up as an integer; pointers are 32 bits wide here.
            stream = (s16 *)(((u32)stream + 3) & ~3);
            arg1->unk0.unk08 = *stream++;
            arg1->unk0.unk0A = *stream++;
            arg1->unk0.unk0C = *stream++;
            arg1->unk0.unk0E = *stream++;
            stream += 2;
            arg1->unk0.unk00 = stream;
            gte_SetRotMatrix(&D_800F02C8);
            gte_SetTransMatrix(&D_800F02C8);
            // The packet pointer is passed around as a word.
            arg4 = (s32)func_801A3C98(arg1, arg2, arg3, (void *)arg4);
        }
    }
    return arg4;
}
#else
INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A47E4);
#endif

static void func_801A4A90(func_801A4A90_arg0 *arg0, BattleEffectSlot *arg1) {
    struct EffectAttachment *attach;
    RECT window;

    window.x = window.y = 0;
    window.w = window.h = 0;
    arg0->unk88 = _get_tw(&arg0->unk34);
    arg0->unk8C = _get_tw(&window);
    attach = &arg1->unk060;
    if (!(arg1->flags & BATTLE_SLOT_FLAG_UNK20)) {
        D_800FA5F0 = func_800BC060(arg1, D_800FA5E8->unk4064, 0x10, D_800FA5F0);
    }
    CompMatrix(&D_800F02C8, &arg1->mtx, &arg0->unk90);
    func_800BD1B4(attach, &arg1->mtx);
    arg0->unk0.unk18 = 320;
    arg0->unk0.unk14 = 0;
    arg0->unk0.unk16 = 0;
    arg0->unk0.unk1A = 216;

    arg0->unk0.unk04 = (func_800BB368_out *)D_800F085C;
    arg0->unk0.unk1C.word = arg1->unk028.word;
    arg0->unk0.unk20 = arg1->unk07C;
    arg0->unk0.unk28 = arg0->unk0.unk29 = arg0->unk0.unk2A = arg1->unk7;
    arg0->unk0.unk10 = D_800FA4FC;
    D_800FA5F0 = func_801A47E4(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800BC420(attach);
    if (arg1->unk078 != NULL && !(arg1->flags & BATTLE_SLOT_FLAG_UNK200)) {
        attach = arg1->unk078;
        arg0->unk0.unk20 = -1;
        func_800BD1B4(attach, &arg0->unk90);
        D_800FA5F0 = func_800BB1B4(attach->mesh, &arg0->unk0, D_800FA5E8->ot, 4, D_800FA5F0);
        func_800BC420(attach);
    }
}

void func_801A4CE4(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 1;
    }
}

void func_801A4D14(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 0;
    }
}

static void func_801A4D48(CVECTOR arg0) {
    s32 i;

    D_800E3E80 = arg0;
    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].unk02C.cv = arg0;
        }
    }
}

void func_801A4DB4(void) {
    RECT rect;
    s32 offsetX;
    s32 offsetY;
    func_8013E2E0_work *work;
    DR_ENV *env;
    DR_AREA *area;
    s32 i;

    rect.x = 384;
    rect.y = 256;
    rect.w = 320;
    rect.h = 216;
    env = (DR_ENV *)D_801AE740;
    SetDrawEnv(env, &D_800FA508[D_800E3F78 ^ 1]);
    AddPrim(&D_800FA5E8->unk4064[2], env);
    env++;
    D_801AE740 = (u8 *)env;
    ReadGeomOffset(&offsetX, &offsetY);
    SetGeomOffset(rect.w / 2, rect.h / 2);
    work = func_800B3698(sizeof(func_8013E2E0_work));
    work->unk28.unk14 = 0;
    work->unk28.unk16 = 0;
    work->unk28.unk18 = 320;
    work->unk28.unk1A = 216;
    work->unk28.unk20 = -1;
    work->unk28.unk04 = (func_800BB368_out *)D_800F085C;
    work->unk28.unk10 = D_800FA4FC;
    for (i = 0; i < 4; i++) {
        func_800BC420(FUNC_8013E0BC_ATTACHMENT(i));
        func_800BD1B4(FUNC_8013E0BC_ATTACHMENT(i), &D_800F02C8);
        if (FUNC_8013E0BC_ENTRIES[i].unk1_0) {
            work->unk28.unk1C.cv = FUNC_8013E0BC_ENTRIES[i].tint;
            work->unk28.unk24 = FUNC_8013E0BC_ENTRIES[i].level;
            D_800FA5F0 = func_800BB1B4(&FUNC_8013E0BC_ENTRIES[i].mesh, &work->unk28, &D_800FA5E8->unk0000[D_801AD86C[i].unk0], D_801AD86C[i].unk4, D_800FA5F0);
        }
    }
    func_800B36B8(sizeof(func_8013E2E0_work));
    SetGeomOffset(offsetX, offsetY);
    AddPrim(&D_800FA5E8->unk4064[264], &D_801AD88C[D_800E3F78]);
    area = (DR_AREA *)D_801AE740;
    SetDrawArea(area, &rect);
    AddPrim(&D_800FA5E8->unk4064[264], area);
    area++;
    D_801AD8DC[0] = rect.x;
    D_801AD8DC[1] = rect.y;
    SetDrawOffset((DR_OFFSET *)area, D_801AD8DC);
    AddPrim(&D_800FA5E8->unk4064[264], area);
    D_801AE740 = (u8 *)(area + 1);
}

void func_801A5068(void) {
    func_800BB1B4_arg1 *work;
    s32 i;

    work = func_800B3698(sizeof(func_800BB1B4_arg1));
    work->unk18 = 320;
    work->unk1A = 216;
    work->unk14 = 0;
    work->unk16 = 0;
    work->unk20 = -1;
    work->unk04 = (func_800BB368_out *)D_800F085C;
    work->unk10 = D_800FA4FC;
    for (i = 0; i < 4; i++) {
        func_800BC420(FUNC_8013E0BC_ATTACHMENT(i));
        func_800BD1B4(FUNC_8013E0BC_ATTACHMENT(i), &D_800F02C8);
        if (FUNC_8013E0BC_ENTRIES[i].unk1_0) {
            work->unk1C.cv = FUNC_8013E0BC_ENTRIES[i].tint;
            work->unk24 = FUNC_8013E0BC_ENTRIES[i].level;
            D_800FA5F0 = func_800BB1B4(&FUNC_8013E0BC_ENTRIES[i].mesh, work, &D_800FA5E8->unk0000[D_801AD8BC[i].unk0], D_801AD8BC[i].unk4, D_800FA5F0);
        }
    }
    func_800B36B8(sizeof(func_800BB1B4_arg1));
}

static void func_801A51CC(void) {
    D_801AE74C_Entry *point;
    D_801B1D1C_Entry *cell;
    POLY_FT4 *poly;
    s32 x;
    s32 y;
    s32 u;
    s32 next;
    s32 tpage;
    s32 i;
    s32 j;

    point = &D_801AE74C[0][0];
    for (i = 0, y = -112; i < D_801AE74C_ROW_COUNT; i++, y += 8) {
        for (j = 0, x = -164; j < D_801AE74C_COLUMN_COUNT; j++, x += 8) {
            point->unk4.vx = x;
            point->unk4.vy = y;
            point->unk4.vz = 0;
            point->unk4.pad = 0;
            if (i == 0 || i == D_801AE74C_ROW_COUNT - 1) {
                point->unk4.pad = D_801AE74C_UNK4_PAD_FLAG_1;
            }
            if (j == 0 || j == D_801AE74C_COLUMN_COUNT - 1) {
                point->unk4.pad |= D_801AE74C_UNK4_PAD_FLAG_2;
            }
            point++;
        }
    }
    point = &D_801AE74C[0][0];
    cell = D_801B1D1C;
    for (i = 0, y = 0; i < D_801AE74C_ROW_COUNT - 1; i++, y = next) {
        for (j = 0, x = 0; j < D_801AE74C_COLUMN_COUNT - 1; j++, x += 8) {
            cell->unk0[0] = point;
            cell->unk0[1] = point + 1;
            cell->unk0[2] = point + D_801AE74C_COLUMN_COUNT;
            cell->unk0[3] = point + D_801AE74C_COLUMN_COUNT + 1;
            point++;
            tpage = x / 64;
            u = x - tpage * 64;
            tpage = (tpage + 25) | 0x120;
            poly = &cell->unk10[0];
            poly->tag = EFFECT_PRIM_TAG(POLY_FT4);
            *(u32 *)&poly->r0 = EFFECT_PRIM_CODE(0x2C) | 0x808080;
            poly->u0 = poly->u2 = u;
            next = x + 8;
            poly->u1 = poly->u3 = (next >= 320) ? u + 7 : u + 8;
            poly->v0 = poly->v1 = y;
            next = y + 8;
            poly->v2 = poly->v3 = (next >= 216) ? next - 1 : next;
            poly->tpage = tpage;
            poly = &cell->unk10[1];
            poly->tag = EFFECT_PRIM_TAG(POLY_FT4);
            *(u32 *)&poly->r0 = EFFECT_PRIM_CODE(0x2C) | 0x808080;
            poly->u0 = poly->u2 = u;
            next = x + 8;
            poly->u1 = poly->u3 = (next >= 320) ? u + 7 : u + 8;
            poly->v0 = poly->v1 = y;
            next = y + 8;
            poly->v2 = poly->v3 = (next >= 216) ? next - 1 : next;
            poly->tpage = tpage;
            cell++;
        }
        point++;
    }
}

static void func_801A53C4(s32 arg0, s32 arg1) {
    func_801A53C4_work *work;
    D_801AE74C_Entry *point;
    s32 phase;
    s32 amount;
    s32 range;
    s32 y;
    s32 height;
    s32 distance; // the point's x from the centre too: the match needs one variable for both
    s32 i;
    s32 j;

    work = func_800B3698(sizeof(func_801A53C4_work));
    func_800B3960(&D_800EF2D0[D_801AD8E8], 0xF1, 0, &work->unk0);
    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    gte_ldv0(&work->unk0);
    gte_rtps();
    gte_stsxy(&work->unk8);
    work->unk8.vx -= 164;
    work->unk8.vy -= 112;
    phase = arg0 * 385;
    amount = rsin((arg0 << 11) / arg1) * 500 >> 12;
    range = 600 - arg0 * 9;
    point = &D_801AE74C[0][0];
    for (i = 0; i < D_801AE74C_ROW_COUNT; i++) {
        for (j = 0; j < D_801AE74C_COLUMN_COUNT; j++, point++) {
            if (!(point->unk4.pad & (D_801AE74C_UNK4_PAD_FLAG_1 | D_801AE74C_UNK4_PAD_FLAG_2))) {
                distance = point->unk4.vx - work->unk8.vx;
                y = point->unk4.vy - work->unk8.vy;
                distance = SquareRoot0(distance * distance + y * y);
                height = amount * (range - distance) / range;
                point->unk4.vz = height * (rcos(distance * 96 - phase) - ONE) >> 13;
            }
        }
    }
    func_800B36B8(sizeof(func_801A53C4_work));
}

static void func_801A5658(MATRIX *arg0) {
    // The first eight elements are cleared as four packed words.
    *(s32 *)&arg0->m[0][0] = *(s32 *)&arg0->m[0][2] = *(s32 *)&arg0->m[1][1] = *(s32 *)&arg0->m[2][0] = 0;
    arg0->m[0][0] = arg0->m[1][1] = arg0->m[2][2] = ONE;
}

static void func_801A567C(s32 arg0, s32 arg1) {
    MATRIX m;
    D_801B1D1C_Entry *cell;
    POLY_FT4 *poly;
    s32 i;
    s32 j;

    func_801A5658(&m);
    m.t[1] = m.t[0] = 4;
    m.t[2] = 0x800;
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    SetGeomScreen(0x800);
    for (i = 0; i < D_801AE74C_ROW_COUNT; i++) {
        for (j = 0; j < D_801AE74C_COLUMN_COUNT; j++) {
            gte_ldv0(&D_801AE74C[i][j].unk4);
            gte_rtps();
            gte_stsxy(&D_801AE74C[i][j].unk0);
        }
    }
    SetGeomScreen(D_800FA500);
    cell = D_801B1D1C;
    for (i = 0; i < D_801AE74C_ROW_COUNT - 1; i++) {
        for (j = 0; j < D_801AE74C_COLUMN_COUNT - 1; cell++, j++) {
            poly = &cell->unk10[arg0];
            *(u32 *)&poly->r0 = arg1 | EFFECT_PRIM_CODE(0x2C);
            *(s32 *)&poly->x0 = cell->unk0[0]->unk0;
            *(s32 *)&poly->x1 = cell->unk0[1]->unk0;
            *(s32 *)&poly->x2 = cell->unk0[2]->unk0;
            *(s32 *)&poly->x3 = cell->unk0[3]->unk0;
            addPrim(&D_800FA5E8->unk4064[1], poly);
        }
    }
}

static void func_801A582C(void) {
    DR_MOVE *move = (DR_MOVE *)D_800FA5F0;

    SetDrawMove(move, &D_800FA5C0[D_800E3F78].disp, 576, 256);
    AddPrim(&D_800FA5E8->unk4064[3], move);
    move++;
    D_800FA5F0 = (s32)move;
}

static void func_801A58A8(s32 arg0) {
    SPRT *sprite = (SPRT *)D_800FA5F0;
    DR_TPAGE *page;
    s32 i;
    s32 j; // the draw mode's texture page too: the match needs one variable for both

    for (i = 0; i < 10; i++) {
        for (j = 0; j < 7; j++) {
            sprite->tag = EFFECT_PRIM_TAG(SPRT);
            *(s32 *)&sprite->r0 = arg0;
            sprite->x0 = i * 32;
            sprite->y0 = j * 32;
            if (i & 1) {
                sprite->u0 = 32;
            } else {
                sprite->u0 = 0;
            }
            sprite->v0 = j * 32;
            sprite->w = sprite->h = 32;
            addPrim(&D_800FA5E8->unk4064[1], sprite);
            sprite++;
        }
        page = (DR_TPAGE *)sprite;
        j = i / 2 + getTPage(2, 1, 576, 256);
        page->tag = EFFECT_PRIM_TAG(DR_TPAGE);
        page->code[0] = _get_mode(0, 1, j);
        addPrim(&D_800FA5E8->unk4064[1], page);
        page++;
        sprite = (SPRT *)page;
    }
    D_800FA5F0 = (s32)sprite;
}

static s32 func_801A59D0(D_801AE72C_Node *arg0) {
    CVECTOR ambient;
    CVECTOR light;
    u32 blend;
    s32 time;
    s32 start;
    s32 fade;
    s32 colour;

    if (arg0->unkC < 8) {
        colour = D_801AD7A4[arg0->unkC];
    } else {
        colour = D_801AD7C4[(arg0->unkC - 8) % 24];
    }
    if (arg0->unkC < 100) {
        time = arg0->unkC;
        if (time < 36) {
            func_801A582C();
            func_801A58A8(colour | EFFECT_PRIM_CODE(0x64));
            ambient = D_801B1D20;
            light = D_801B1D24;
            func_801A5068();
        } else if ((time = time - 36) < 2) {
            func_801A58A8(colour | EFFECT_PRIM_CODE(0x64));
            ambient = D_801B1D20;
            light = D_801B1D24;
            func_800C6DB4(ONE, 0);
        } else if ((time = start = arg0->unkC - 38) < 44) {
            if (time == 0) {
                func_801A51CC();
            }
            ambient = D_801B1D20;
            light = D_801B1D24;
            func_801A53C4(time, 60);
            func_801A567C(D_800E3F78, colour);
            func_800C6DB4(ONE, 0);
        } else if ((time = arg0->unkC - 82) < 16) {
            fade = time * 256;
            blend = colour | EFFECT_PRIM_CODE(2);
            gte_SetFarColor(0, 0, 0);
            gte_ldrgb(&blend);
            gte_lddp(fade);
            gte_dpcs();
            gte_strgb(&blend);
            gte_SetFarColor(D_801B1D28.r, D_801B1D28.g, D_801B1D28.b);
            gte_ldrgb(&D_801B1D20);
            gte_dpcs();
            gte_strgb(&ambient);
            gte_SetFarColor(D_801B1D2C.r, D_801B1D2C.g, D_801B1D2C.b);
            gte_ldrgb(&D_801B1D24);
            gte_dpcs();
            gte_strgb(&light);
            func_801A53C4(start, 60);
            func_801A567C(D_800E3F78, blend);
            fade = fade * 0xA00 >> 12;
            func_800C6DB4(ONE - fade, 0);
            func_801A5068();
        } else {
            ambient = D_801B1D28;
            light = D_801B1D2C;
            func_800C6DB4(0x600, 0);
            func_801A5068();
        }
        D_800E3D10 = ambient;
        func_801A4D48(light);
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_801A4D14();
    }
    if (arg0->unkC == 100) {
        func_801A4CE4();
    }
    arg0->unkC++;
    return (arg0->unkC > 100) * 2;
}

static s32 func_801A5E1C(D_801AE72C_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    func_801A1E10_arg0 *mesh;

    rot.vx = 0;
    rot.vy = 0;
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
    mesh = func_800B3698(sizeof(func_801A1E10_arg0));
    mesh->unk0.dispatch = D_801AA7EC;
    mesh->unk0.unk08.word = 0;
    mesh->unk0.flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    mesh->unk58 = _get_mode(0, 1, 0x40);
    mesh->unk5C = _get_mode(0, 1, 0x20);
    if (arg0->unkC >= 102) {
        mesh->unk0.depth = (arg0->unkC - 102) << 9;
        mesh->unk0.flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    // The packet cursor is a word in battle.bin and a pointer here. The match needs it read and written as one.
    *(func_801A36C4_prim **)&D_800FA5F0 = func_801A1E10(mesh, D_800FA5E8->ot, 2, *(func_801A36C4_prim **)&D_800FA5F0);
    func_800B36B8(sizeof(func_801A1E10_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 16) {
        arg0->unk1C += arg0->unk1E;
        arg0->unk1E -= arg0->unk1E / 8;
    }
    arg0->unkC++;
    return (arg0->unkC >= 110) * 2;
}

static s32 func_801A5FC4(D_801AE72C_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;
    s32 end;
    s32 start;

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
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801AD774[arg0->unkE];
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    end = (arg0->unk10.pad != 0) ? 55 : 110;
    start = end - 8;
    if (arg0->unkC >= start) {
        prim->depth = (arg0->unkC - start) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    if (arg0->unkC < 16) {
        arg0->unk1C += arg0->unk1E;
        arg0->unk1E -= arg0->unk1E / 8;
    }
    if (arg0->unkC < 32) {
        arg0->unk20 += arg0->unk22;
        arg0->unk22 -= arg0->unk22 / 8;
    }
    arg0->unkC++;
    return (arg0->unkC >= end) * 2;
}

static s32 func_801A61D4(D_801AE72C_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    func_801A3A00_arg0 *mesh;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    func_800B3960(&D_800EF2D0[D_801AD8E8], 0xF1, 0, &rot);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = rot.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    mesh = func_800B3698(sizeof(func_801A3A00_arg0));
    mesh->unk0 = D_801A823C;
    mesh->unkC = 0x600;
    mesh->unk8.word = 0;
    mesh->unk20 = 0xF3;
    mesh->unk18.x = 0;
    mesh->unk18.y = 0;
    mesh->unk18.w = 64;
    mesh->unk18.h = 128;
    mesh->unk10 = 0;
    mesh->unk14 = arg0->unkC * 8;
    mesh->unk24 = D_801AD824[arg0->unkC % 18];
    if (arg0->unkC >= 102) {
        mesh->unkC += (arg0->unkC - 102) * 320;
    }
    // The packet cursor is a word in battle.bin and a pointer here. The match needs it read and written as one.
    *(func_801A3A00_prim **)&D_800FA5F0 = func_801A3A00(mesh, D_800FA5E8->ot, 2, *(func_801A3A00_prim **)&D_800FA5F0);
    func_800B36B8(sizeof(func_801A3A00_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 110) * 2;
}

static s32 func_801A63E4(D_801AE72C_Node *arg0) {
    func_801A4A90_arg0 *work;
    s32 fade;

    if (arg0->unkC < 110) {
        if (arg0->unkC < 8) {
            fade = ONE - (arg0->unkC << 9);
        } else if (arg0->unkC >= 102) {
            fade = (arg0->unkC - 102) << 9;
        } else {
            fade = 0;
        }
        work = func_800B3698(sizeof(func_801A4A90_arg0));
        work->unk6C = 0x808080;
        gte_SetFarColor(0, 0, 0);
        gte_ldrgb(&work->unk6C);
        gte_lddp(fade);
        gte_dpcs();
        gte_strgb(&work->unk6C);
        work->unk34.x = 64;
        work->unk34.w = 64;
        work->unk34.y = 0;
        work->unk34.h = 128;
        work->unk2C = arg0->unkC * 4;
        work->unk30 = arg0->unkC * 16;
        D_800EF2D0[D_801AD8E8].flags |= BATTLE_SLOT_FLAG_UNK04;
        func_801A4A90(work, &D_800EF2D0[D_801AD8E8]);
        func_800B36B8(sizeof(func_801A4A90_arg0));
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC < 111) {
        return 0;
    }
    D_800EF2D0[D_801AD8E8].flags &= ~BATTLE_SLOT_FLAG_UNK04;
    D_800EF2D0[D_801AD8E8].flags |= arg0->unk1A;
    return 2;
}

static s32 func_801A659C(D_801AE72C_Node *arg0) {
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
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801A96B4;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC < 2) {
        prim->depth = ONE - (arg0->unkC << 11);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    } else if (arg0->unkC >= 8) {
        prim->depth = (arg0->unkC - 8) << 8;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 16;
    arg0->unk20 += arg0->unk22;
    arg0->unk22 -= arg0->unk22 / 16;
    arg0->unkC++;
    return (arg0->unkC >= 24) * 2;
}

static s32 func_801A6788(D_801AE72C_Node *arg0) {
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
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801AAFDC;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 4) {
        prim->depth = (arg0->unkC - 4) << 8;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1A -= arg0->unk1A >> 4;
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 16;
    arg0->unkC++;
    return (arg0->unkC >= 20) * 2;
}

static s32 func_801A692C(D_801AE72C_Node *arg0) {
    D_801AE72C_Node *task;
    s32 angle;
    s32 i;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        if ((D_800EEC5C & BATTLE_STATE_UNK001) || func_800C5490() < 0) {
            return 0;
        }
    }
    if (arg0->unkC == 0) {
        func_800C6DEC(&D_800EF2D0[D_801AD8E8], &arg0->unk10);
        arg0->unk10.vy -= 1800;
        D_801B1D20 = D_800E3D10;
        D_801B1D24 = D_800E3E80;
    }
    if (arg0->unkC == 2) {
        func_8013EB7C(D_801B1D34);
    }
    if (arg0->unkC == 52) {
        if (func_800C5490() < 0) {
            return 0;
        }
        func_8013EBBC(D_801B1D34);
        D_801B1D28 = D_800E3D10;
        D_801B1D2C = D_800E3E80;
    }
    if (arg0->unkC == 16) {
        task = func_800B2A84(&D_801AE72C, func_801A59D0);
        task->unkC = 0;
    }
    if (arg0->unkC == 0) {
        D_800EF2D0[D_801AD8E8].flags |= BATTLE_SLOT_FLAG_UNK08;
    }
    if (arg0->unkC == 20) {
        D_800EF2D0[D_801AD8E8].flags &= ~BATTLE_SLOT_FLAG_UNK08;
    }
    if (arg0->unkC == 1) {
        task = func_800B2A84(&D_801AE72C, func_801A5E1C);
        task->unkC = 0;
        task->unk10 = arg0->unk10;
        task->unk1C = task->unk1E = 938;
    }
    if (arg0->unkC == 1) {
        angle = rand() % 4096;
        for (i = 0; i < 12; i++) {
            task = func_800B2A84(&D_801AE72C, func_801A5FC4);
            task->unkC = 0;
            task->unkE = i;
            task->unk10 = arg0->unk10;
            task->unk10.pad = 0;
            task->unk18 = angle;
            task->unk1A = 30;
            task->unk1C = task->unk1E = 256;
            task->unk20 = task->unk22 = (rand() % 1024 + 0xC00) / 6;
        }
    }
    if (arg0->unkC == 1) {
        task = func_800B2A84(&D_801AE72C, func_801A61D4);
        task->unkC = 0;
        task->unk10 = arg0->unk10;
        task->unk1C = 0x1800;
    }
    if (arg0->unkC >= 30 && arg0->unkC < 101 && arg0->unkC % 10 == 1) {
        task = func_800B2A84(&D_801AE72C, func_801A659C);
        task->unkC = 0;
        func_800B3960(&D_800EF2D0[D_801AD8E8], 0xF1, 0, &task->unk10);
        task->unk10.vy += rand() % 600;
        task->unk18 = rand() % 2048;
        task->unk1A = -(rand() % 120 + 40);
        task->unk1C = task->unk1E = (rand() % 2048 + 0xE00) / 8;
        task->unk20 = task->unk22 = (rand() % 2048 + 0x600) / 8;
    }
    if (arg0->unkC == 115) {
        task = func_800B2A84(&D_801AE72C, func_801A6788);
        task->unkC = 0;
        func_800B3960(&D_800EF2D0[D_801AD8E8], 0xF1, 0, &task->unk10);
        task->unk10.vy = 0;
        task->unk18 = rand() % 4096;
        task->unk1A = rand() % 40 + 50;
        task->unk1C = task->unk1E = (rand() % 1024 + 0x2000) / 12;
    }
    if (arg0->unkC < 16) {
        func_800C6DB4(arg0->unkC * 96, 0);
    } else if (arg0->unkC >= 122) {
        func_800C6DB4(0x600 - (arg0->unkC - 122) * 192, 0);
    }
    if (arg0->unkC == 124) {
        func_800BFE1C(D_801AD8E0->anims->parts);
    }
    if (arg0->unkC == 1) {
        func_800C4764(D_801AD2F0, 0, 0x80);
    }
    arg0->unkC++;
    if (arg0->unkC < 131) {
        return 0;
    }
    func_800C6DB4(0, 0);
    return 2;
}

static s32 func_801A709C(D_801AE72C_Node *arg0) {
    D_801AE72C_Node *task;
    s32 angle;
    s32 i; // the size of the shaking too: the match needs one variable for both

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        if ((D_800EEC5C & BATTLE_STATE_UNK001) || func_800C5490() < 0) {
            return 0;
        }
    }
    if (arg0->unkC == 0) {
        func_800C6DEC(&D_800EF2D0[D_801AD8E8], &arg0->unk10);
        arg0->unk10.vy -= 1800;
        D_801B1D20 = D_800E3D10;
        D_801B1D24 = D_800E3E80;
        D_801B1D30 = startVibration(D_801AD1C4, 1, 0x80);
    }
    if (arg0->unkC == 2) {
        func_8013EB7C(D_801B1D34);
    }
    if (arg0->unkC == 52) {
        if (func_800C5490() < 0) {
            return 0;
        }
        func_8013EBBC(D_801B1D34);
        D_801B1D28 = D_800E3D10;
        D_801B1D2C = D_800E3E80;
    }
    if (arg0->unkC == 16) {
        task = func_800B2A84(&D_801AE72C, func_801A59D0);
        task->unkC = 0;
    }
    if (arg0->unkC == 0) {
        D_800EF2D0[D_801AD8E8].flags |= BATTLE_SLOT_FLAG_UNK08;
    }
    if (arg0->unkC == 65) {
        D_800EF2D0[D_801AD8E8].flags &= ~BATTLE_SLOT_FLAG_UNK08;
    }
    if (arg0->unkC == 1) {
        task = func_800B2A84(&D_801AE72C, func_801A5E1C);
        task->unkC = 0;
        task->unk10 = arg0->unk10;
        task->unk1C = task->unk1E = 938;
    }
    if (arg0->unkC == 1) {
        angle = rand() % 4096;
        for (i = 0; i < 12; i++) {
            task = func_800B2A84(&D_801AE72C, func_801A5FC4);
            task->unkC = 0;
            task->unkE = i;
            task->unk10 = arg0->unk10;
            task->unk10.pad = 1;
            task->unk18 = angle;
            task->unk1A = 30;
            task->unk1C = task->unk1E = 256;
            task->unk20 = task->unk22 = (rand() % 1024 + 0xC00) / 6;
        }
    }
    if (arg0->unkC >= 70 && arg0->unkC < 91 && arg0->unkC % 6 == 1) {
        task = func_800B2A84(&D_801AE72C, func_801A659C);
        task->unkC = 0;
        func_800B3960(&D_800EF2D0[D_801AD8E8], 0xF1, 0, &task->unk10);
        task->unk10.vy += rand() % 600;
        task->unk18 = rand() % 2048;
        task->unk1A = -(rand() % 120 + 40);
        task->unk1C = task->unk1E = (rand() % 2048 + 0xE00) / 8;
        task->unk20 = task->unk22 = (rand() % 2048 + 0x600) / 8;
    }
    if (arg0->unkC >= 93 && arg0->unkC < 111 && arg0->unkC % 6 == 0) {
        task = func_800B2A84(&D_801AE72C, func_801A6788);
        task->unkC = 0;
        func_800B3960(&D_800EF2D0[D_801AD8E8], 0xF1, 0, &task->unk10);
        task->unk10.vy = 0;
        task->unk18 = rand() % 4096;
        task->unk1A = (rand() % 40 + 50) * 2;
        task->unk1C = task->unk1E = (rand() % 1024 + 0x2000) / 4;
    }
    if (arg0->unkC == 22) {
        func_800C6D3C(0, 2, 4, 0xFF);
    }
    if (arg0->unkC == 28) {
        func_800C6D3C(0, 2, 4, 0xFF);
    }
    if (arg0->unkC == 50) {
        func_800C6D3C(0, 2, 8, 0xFF);
    }
    if (arg0->unkC >= 93 && arg0->unkC < 101) {
        i = (arg0->unkC - 40) << 7;
        i = rsin(i);
        i = i * 60 >> 12;
        D_800F02C0.unk2 = (arg0->unkC & 1) ? i : -i;
    }
    if (arg0->unkC < 16) {
        func_800C6DB4(arg0->unkC * 96, 0);
    } else if (arg0->unkC >= 122) {
        func_800C6DB4(0x600 - (arg0->unkC - 122) * 192, 0);
    }
    if (arg0->unkC == 124) {
        func_800BFE1C(D_801AD8E0->anims->parts);
    }
    if (arg0->unkC == 1) {
        func_800C4764(D_801AD4E4, 0, 0x80);
    }
    if (arg0->unkC == 127) {
        if (isVibrationPlaying(D_801B1D30)) {
            stopVibration(D_801B1D30);
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 131) {
        return 0;
    }
    func_800C6DB4(0, 0);
    return 2;
}

static s32 func_801A78F8(D_801AD90C_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801AE73C, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

static s32 func_801A7950(D_801AE72C_Node *arg0) {
    D_801AE72C_Node *task;
    s32 count;

    D_801AE740 = (arg0->unkC & 1) ? D_801AE73C + 0x10000 : D_801AE73C;
    count = func_800B2B68(&D_801AE72C);
    if (count == 0) {
        task = func_800B2A84(&D_801AD90C, func_801A78F8);
        task->unkC = 0;
        task->unkE = 0;
    }
    arg0->unkC++;
    return (count == 0) * 2;
}
