/**
 * @file effect_146.c
 * @brief Tornado
 */
#include "common.h"
#include "effect.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/inline_c.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object16.h"
#include "effect/effect_146.h"
#include "effect/gte_func_801A0774.h"

#define D_801CBCFC_COUNT 15
#define D_801CBECC_COUNT 2
#define D_801CBEFC_COUNT 100
#define D_801DCD2C_COUNT 60
#define D_801DD0EC_BUFFERS 2
#define D_801DD86C_COUNT 120
#define FUNC_801A3F80_COUNT 20
#define D_801DDDBC_ROWS 8
#define D_801DDDBC_COLUMNS 9
#define D_801DDEEC_COUNT 522
#define D_801DF76C_COUNT 17
#define D_801DF8CC_ROWS 16
#define D_801DF8CC_COLUMNS 16
#define D_801DF8CC_BUFFERS 2

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} func_801A5440_arg0;

#define FUNC_801A5440_ARG0_UNKC_FLAG_1 0x1

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
} func_801A4EA4_arg0;

#define FUNC_801A4EA4_ARG0_UNK1A_FLAG_1 0x1

typedef struct {
    /** 0x00 */ func_800BB1B4_arg1 unk0;
    /** 0x2C */ u32 *unk2C;
    /** 0x30 */ s32 *unk30;
    /** 0x34 */ s32 *unk34;
    /** 0x38 */ s32 *unk38;
    /** 0x3C */ s32 unk3C;
    /** 0x40 */ u8 pad40[0x44 - 0x40];
    /** 0x44 */ s32 unk44;
    /** 0x48 */ s32 unk48;
    /** 0x4C */ s32 unk4C;
    /** 0x50 */ s32 unk50;
    /** 0x54 */ s32 unk54;
    /** 0x58 */ s32 unk58;
    /** 0x5C */ s32 unk5C;
    /** 0x60 */ s32 unk60;
    /** 0x64 */ u8 pad64[0x68 - 0x64];
    /** 0x68 */ SVECTOR unk68[4];
    /** 0x88 */ u8 pad88[0x94 - 0x88];
    /** 0x94 */ s32 unk94;
    /** 0x98 */ u8 pad98[0xA4 - 0x98];
    /** 0xA4 */ s32 unkA4;
    /** 0xA8 */ u8 padA8[0xB4 - 0xA8];
    /** 0xB4 */ s32 unkB4;
    /** 0xB8 */ SVECTOR unkB8;
    /** 0xC0 */ u8 padC0[0xC8 - 0xC0];
} func_801A140C_arg0;

#define FUNC_801A140C_ARG0_UNK4C_FLAG_20000 0x20000
#define FUNC_801A140C_ARG0_UNK4C_FLAG_40000 0x40000

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 unk5;
    /** 0x06 */ u8 unk6;
    /** 0x07 */ u8 pad7[0x8 - 0x7];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 padC[0x18 - 0xC];
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s32 *unk1C;
    /** 0x20 */ s32 *unk20;
    /** 0x24 */ u8 pad24[0x38 - 0x24];
    /** 0x38 */ u32 *unk38;
    /** 0x3C */ u8 pad3C[0x40 - 0x3C];
    /** 0x40 */ s32 unk40;
    /** 0x44 */ u8 pad44[0x48 - 0x44];
    /** 0x48 */ s32 unk48;
    /** 0x4C */ u8 pad4C[0x50 - 0x4C];
    /** 0x50 */ s32 unk50;
    /** 0x54 */ s32 unk54;
    /** 0x58 */ SVECTOR unk58;
    /** 0x60 */ u8 pad60[0x6C - 0x60];
    /** 0x6C */ SVECTOR unk6C;
    /** 0x74 */ u8 pad74[0x80 - 0x74];
    /** 0x80 */ SVECTOR unk80;
    /** 0x88 */ u8 pad88[0xA0 - 0x88];
    /** 0xA0 */ s32 unkA0;
    /** 0xA4 */ u8 padA4[0xB4 - 0xA4];
    /** 0xB4 */ s32 unkB4;
    /** 0xB8 */ u8 padB8[0xC8 - 0xB8];
    /** 0xC8 */ s32 unkC8;
    /** 0xCC */ u8 padCC[0xD0 - 0xCC];
    /** 0xD0 */ SVECTOR unkD0;
    /** 0xD8 */ u8 padD8[0xE4 - 0xD8];
    /** 0xE4 */ SVECTOR unkE4;
    /** 0xEC */ u8 padEC[0xF8 - 0xEC];
    /** 0xF8 */ MATRIX unkF8;
    /** 0x118 */ MATRIX unk118;
} func_801A3060_scratch;

#define FUNC_801A3060_SCRATCH_UNK18_FLAG_1 0x1
#define FUNC_801A3060_SCRATCH_UNK18_FLAG_2 0x2
#define FUNC_801A3060_SCRATCH_UNK18_FLAG_40 0x40
#define FUNC_801A3060_SCRATCH_UNK18_FLAG_80 0x80
#define FUNC_801A3060_SCRATCH_UNK54_FLAG_20000 0x20000
#define FUNC_801A3060_SCRATCH_UNK54_FLAG_40000 0x40000

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ union {
        u32 word;
        u16 half[2];
    } unk8;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
} func_801A0878_rec;

// The packet has the shape of a POLY_FT3, but its colour and code, and each pair of texture
// coordinates, are written as one word, which the SDK's separate fields can't express.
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
} func_801A0878_packet;

#define FUNC_801A0878_PACKET_UNK4_FLAG_2000000 0x2000000
#define FUNC_801A0878_CLIP_FLAG_1 0x1
#define FUNC_801A0878_CLIP_FLAG_2 0x2
#define FUNC_801A0878_CLIP_FLAG_4 0x4
#define FUNC_801A0878_CLIP_FLAG_10 0x10
#define FUNC_801A0878_CLIP_FLAG_20 0x20
#define FUNC_801A0878_CLIP_FLAG_40 0x40
#define FUNC_801A0878_SCREEN_WIDTH 320
#define FUNC_801A0878_SCREEN_HEIGHT 216

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ union {
        u32 word;
        u16 half[2];
    } unk8;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u32 unk18;
} func_801A0CC0_rec;

// The packet has the shape of a POLY_GT3, but like func_801A0878_packet its colours and texture
// coordinates are written as whole words, which the SDK's separate fields can't express.
typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ u32 unk18;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
    /** 0x24 */ u32 unk24;
} func_801A0CC0_packet;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ union {
        s32 word;
        u16 half[2];
    } unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
} func_801A187C_tri;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ u32 unk8;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ u32 unk14;
} func_801A187C_quad;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ u32 unk4;
} func_801A187C_flatVertex;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
} func_801A187C_shadedVertex;

// The packets have the shapes of the SDK's POLY_FT3, POLY_FT4, POLY_GT3 and POLY_GT4, but the
// colours and texture coordinates are written as whole words, which the SDK's separate fields
// can't express.
typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ func_801A187C_shadedVertex unk4[4];
} func_801A187C_shadedPacket;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ func_801A187C_flatVertex unk8[4];
} func_801A187C_flatPacket;

typedef union {
    func_801A187C_shadedPacket shaded;
    func_801A187C_flatPacket flat;
    POLY_FT3 ft3;
    POLY_FT4 ft4;
    POLY_GT3 gt3;
    POLY_GT4 gt4;
} func_801A187C_packet;

#define FUNC_801A187C_VERTEX_MASK 0xFFF
#define FUNC_801A187C_CLIP_FLAG_8 0x8
#define FUNC_801A187C_CLIP_FLAG_80 0x80

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8[2][D_801DF8CC_COLUMNS + 1];
    /** 0x118 */ s32 unk118;
    /** 0x11C */ s32 unk11C;
} func_801A2890_scratch;

#define FUNC_801A2890_SCRATCH_UNK11C_FLAG_20000 0x20000
#define FUNC_801A2890_SCRATCH_UNK11C_FLAG_40000 0x40000

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
} func_801A2C98_scratch;

/**
 * An entry of D_800EF738 (BattleTint) as the model drawn from it. BattleTint can't hold these
 * fields: battle.h has no EffectMesh, and func_800B650C doesn't match with an EffectAttachment in it.
 **/
typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ int unk1_0 : 1; // the match needs int here, not s32 or u32
    /** 0x02 */ u16 unk2;
    /** 0x04 */ EffectMesh unk4;
    /** 0x14 */ struct EffectAttachment unk14;
    /** 0x28 */ CVECTOR unk28;
} func_801A3370_entry;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ SVECTOR unk8;
} D_801DCD2C_Struct;

typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u8 padA[0xC - 0xA];
} D_801DDEEC_unk4;

typedef struct D_801DDEEC_Struct {
    /** 0x00 */ struct D_801DDEEC_Struct *unk0;
    /** 0x04 */ D_801DDEEC_unk4 *unk4;
    /** 0x08 */ s32 unk8;
} D_801DDEEC_Struct;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ s32 unk10;
} D_801DF76C_Struct;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ SVECTOR unk8[D_801DD86C_COUNT];
} D_801C6004_Struct;

/**
 * func_801A4314 fills D_801DD0EC with two buffers of vertices. func_801A3F80 uses the same
 * memory as D_801DD86C_COUNT of these pairs instead.
 **/
typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
} func_801A3F80_entry;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u8 pad6[0x8 - 0x6];
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ s32 unk28;
    /** 0x2C */ s32 unk2C;
    /** 0x30 */ s32 unk30;
} D_801DDC2C_Struct;

// BattleEffectSlot has unkC, facing and unk10 as separate fields. func_801A4548 copies them as
// one SVECTOR, and a cast of a field's address doesn't match.
typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ u8 pad14[sizeof(BattleEffectSlot) - 0x14];
} func_801A4548_slot;

// The lists in D_801DDDBC end with the value 1 instead of NULL.
#define D_801DDEEC_UNK0_1 ((D_801DDEEC_Struct *)1)

extern u8 D_801A54B0[];
extern u8 D_801A5838[];
extern BattleSpriteAnim D_801C5E58;
extern D_801C6004_Struct D_801C6004;
extern SVECTOR D_801C6CF4[];
extern s32 D_801CAA3C[];
extern u8 D_801CBB10[];
extern u8 D_801CBC9C[];
extern s32 *D_801CBCFC[D_801CBCFC_COUNT];
extern s32 D_801CBD38[D_801CBCFC_COUNT];
extern s32 D_801CBD74[D_801CBCFC_COUNT];
extern s32 D_801CBDB0[D_801CBCFC_COUNT];
extern MATRIX D_801CBDEC;
extern POLY_F4 D_801CBE34;
extern DR_ENV D_801CBE4C;
extern DR_AREA D_801CBE8C;
extern DR_OFFSET D_801CBE9C;
extern DR_STP D_801CBEAC;
extern u16 D_801CBEB8[2];
extern EffectAnimSet *D_801CBEBC;
extern s32 D_801CBEC0;
extern s32 D_801CBEC4;
extern func_801A5440_arg0 D_801CBECC[D_801CBECC_COUNT];
extern func_800B2A84_List D_801CBEEC;
extern func_801A4EA4_arg0 D_801CBEFC[D_801CBEFC_COUNT];
extern func_800B2A84_List D_801CCD0C;
extern u8 D_801CCD1C[2][0x8000];
extern u8 *D_801DCD1C;
extern s32 D_801DCD20;
extern D_801DCD2C_Struct D_801DCD2C[D_801DCD2C_COUNT];
extern SVECTOR D_801DD0EC[D_801DD0EC_BUFFERS][D_801DD86C_COUNT];
extern SVECTOR D_801DD86C[D_801DD86C_COUNT];
extern D_801DDC2C_Struct D_801DDC2C[D_800EF2D0_COUNT];
extern s32 D_801DDD9C[D_800EF2D0_COUNT];
extern s32 D_801DDDB8;
extern D_801DDEEC_Struct *D_801DDDBC[D_801DDDBC_ROWS][D_801DDDBC_COLUMNS];
extern s32 D_801DDEDC;
extern D_801DDEEC_Struct D_801DDEEC[D_801DDEEC_COUNT];
extern D_801DF76C_Struct D_801DF76C[D_801DF76C_COUNT];
extern POLY_FT4 D_801DF8CC[D_801DF8CC_ROWS][D_801DF8CC_COLUMNS][D_801DF8CC_BUFFERS];
extern SVECTOR D_801E48CC;
extern SVECTOR D_801E48D4;

// A libgte function that include/psxsdk/libgte.h doesn't declare.
void ReadGeomOffset(s32 *ofx, s32 *ofy);

u8 *func_801A00DC(func_801A3060_scratch *arg0, u32 *arg1, s32 arg2, u8 *arg3);
u8 *func_801A041C(func_801A3060_scratch *arg0, u32 *arg1, s32 arg2, u8 *arg3);
static u8 *func_801A0774(func_801A3060_scratch *arg0, u32 *arg1, s32 arg2, u8 *arg3);
static u8 *func_801A0878(func_801A3060_scratch *arg0, u32 *arg1, s32 arg2, u8 *arg3);
static u8 *func_801A0CC0(func_801A3060_scratch *arg0, u32 *arg1, s32 arg2, u8 *arg3);
static u8 *func_801A1144(func_801A3060_scratch *arg0, u32 *arg1, s32 arg2, u8 *arg3);
static void func_801A122C(func_801A140C_arg0 *arg0, s32 *arg1);
static void func_801A140C(func_801A140C_arg0 *arg0);
void func_801A14B0(func_801A140C_arg0 *arg0, SVECTOR *arg1);
u8 *func_801A187C(func_801A140C_arg0 *arg0, u32 *arg1, s32 arg2, u8 *arg3);
s32 func_801A2144(EffectMesh *arg0, func_801A140C_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4);
static void func_801A2468(func_801A140C_arg0 *arg0);
static void func_801A2520(void);
static void func_801A2890(s32 arg0, s32 arg1);
static void func_801A2C98(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
static s32 func_801A3060(func_801A4EA4_arg0 *arg0);
static void func_801A3370(SVECTOR *arg0);
static s32 func_801A382C(func_801A4EA4_arg0 *arg0);
static s32 func_801A3944(func_801A4EA4_arg0 *arg0);
static s32 func_801A3BF0(func_801A4EA4_arg0 *arg0);
static s32 func_801A3F80(func_801A4EA4_arg0 *arg0);
static void func_801A4258(SVECTOR *arg0, SVECTOR *arg1);
static s32 func_801A4314(func_801A4EA4_arg0 *arg0);
static s32 func_801A4548(func_801A4EA4_arg0 *arg0);
static s32 func_801A4CB4(func_801A5440_arg0 *arg0);
static void func_801A4D10(SubEntry *arg0, s32 arg1, SVECTOR *arg2);
static s32 func_801A4EA4(func_801A4EA4_arg0 *arg0);
static s32 func_801A5440(func_801A5440_arg0 *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    func_801A5440_arg0 *root;
    func_801A4EA4_arg0 *task;

    D_801CBEBC = arg0;
    D_801CBEC0 = arg0->anims->parts->half[0].unk0;
    D_801CBEC4 = arg0->slot;
    func_800B2A00(&D_801CBEEC, D_801CBECC, sizeof(D_801CBECC[0]), D_801CBECC_COUNT);
    root = func_800B2A84(&D_801CBEEC, func_801A5440);
    root->unkC = 0;
    func_800B2A00(&D_801CCD0C, D_801CBEFC, sizeof(D_801CBEFC[0]), D_801CBEFC_COUNT);
    task = func_800B2A84(&D_801CCD0C, func_801A4EA4);
    task->unkC = 0;
    task->unkE = 0;
    func_800C3BE0(D_801A54B0);
    func_800BB084(D_801A5838);
    return &D_801CBEEC;
}

#ifdef NON_MATCHING
u8 *func_801A00DC(func_801A3060_scratch *arg0, u32 *arg1, s32 arg2, u8 *arg3) {
    func_801A0878_rec *rec;
    func_801A0878_packet *prim;
    s32 *data;
    s32 *verts;
    s32 count;
    s32 i;
    SVECTOR ir;

    data = arg0->unk20;
    count = *data;
    verts = arg0->unk1C;
    arg0->unk20 = data + 1;
    // after the count, the list at unk20 holds func_801A0878_rec records
    rec = (func_801A0878_rec *)(data + 1);
    // arg3 is a byte cursor, because each drawer writes its own kind of packet through it
    prim = (func_801A0878_packet *)arg3;
    for (i = 0; i < count; i++, rec++) {
        // each index counts words, and an SVECTOR starts there
        arg0->unk58 = *(SVECTOR *)&verts[rec->unk4];
        arg0->unk58.vy += arg0->unkE4.vy;
        arg0->unk6C = *(SVECTOR *)&verts[rec->unk6];
        arg0->unk6C.vy += arg0->unkE4.vy;
        arg0->unk80 = *(SVECTOR *)&verts[rec->unk8.half[0]];
        arg0->unk80.vy += arg0->unkE4.vy;
        gte_ldv3(&arg0->unk58, &arg0->unk6C, &arg0->unk80);
        gte_rtpt();
        setlen(prim, 7);
        prim->unk4 = rec->unk0;
        prim->unkC = rec->unkC;
        prim->unk14 = rec->unk10;
        prim->unk1C = rec->unk8.word >> 16;
        gte_stflg(&arg0->unk54);
        if (!(arg0->unk54 & (FUNC_801A3060_SCRATCH_UNK54_FLAG_20000 | FUNC_801A3060_SCRATCH_UNK54_FLAG_40000))) {
            gte_nclip();
            gte_stopz(&arg0->unk48);
            gte_stsxy3(&prim->unk8, &prim->unk10, &prim->unk18);
            gte_avsz3();
            gte_stotz(&arg0->unk50);
            gte_mvmva(1, 1, 0, 1, 0);
            // The asm stores IR1 alone, as a word. gte_stsv stores all three, and IR1 always fits in vx.
            gte_stsv(&ir);
            arg0->unkA0 = ir.vx;
            gte_mvmva(1, 1, 1, 1, 0);
            gte_stsv(&ir);
            arg0->unkB4 = ir.vx;
            gte_mvmva(1, 1, 2, 1, 0);
            gte_stsv(&ir);
            arg0->unkC8 = ir.vx;
            if ((arg0->unkA0 | arg0->unkB4 | arg0->unkC8) > 0) {
                addPrim(&arg1[arg0->unk50 >> arg2], prim);
            } else {
                addPrim(&arg0->unk38[arg0->unk50 >> arg0->unk40], prim);
            }
            prim++;
        }
    }
    arg0->unk20 = (s32 *)rec;
    return (u8 *)prim;
}
#else
INCLUDE_ASM("asm/ovl/effect_146/nonmatchings/effect_146", func_801A00DC);
#endif

#ifdef NON_MATCHING
u8 *func_801A041C(func_801A3060_scratch *arg0, u32 *arg1, s32 arg2, u8 *arg3) {
    func_801A0CC0_rec *rec;
    func_801A0CC0_packet *prim;
    s32 *data;
    s32 *verts;
    s32 count;
    s32 i;
    SVECTOR ir;

    data = arg0->unk20;
    count = *data;
    verts = arg0->unk1C;
    arg0->unk20 = data + 1;
    // after the count, the list at unk20 holds func_801A0CC0_rec records
    rec = (func_801A0CC0_rec *)(data + 1);
    // arg3 is a byte cursor, because each drawer writes its own kind of packet through it
    prim = (func_801A0CC0_packet *)arg3;
    for (i = 0; i < count; i++, rec++) {
        // each index counts words, and an SVECTOR starts there
        arg0->unk58 = *(SVECTOR *)&verts[rec->unk4];
        arg0->unk58.vy += arg0->unkE4.vy;
        arg0->unk6C = *(SVECTOR *)&verts[rec->unk6];
        arg0->unk6C.vy += arg0->unkE4.vy;
        arg0->unk80 = *(SVECTOR *)&verts[rec->unk8.half[0]];
        arg0->unk80.vy += arg0->unkE4.vy;
        gte_ldv3(&arg0->unk58, &arg0->unk6C, &arg0->unk80);
        gte_rtpt();
        setlen(prim, 9);
        prim->unk4 = rec->unk0;
        prim->unk10 = rec->unk14;
        prim->unk1C = rec->unk18;
        prim->unkC = rec->unkC;
        prim->unk18 = rec->unk10;
        prim->unk24 = rec->unk8.word >> 16;
        gte_stflg(&arg0->unk54);
        if (!(arg0->unk54 & (FUNC_801A3060_SCRATCH_UNK54_FLAG_20000 | FUNC_801A3060_SCRATCH_UNK54_FLAG_40000))) {
            gte_nclip();
            gte_stopz(&arg0->unk48);
            gte_stsxy3(&prim->unk8, &prim->unk14, &prim->unk20);
            gte_avsz3();
            gte_stotz(&arg0->unk50);
            gte_mvmva(1, 1, 0, 1, 0);
            // The asm stores IR1 alone, as a word. gte_stsv stores all three, and IR1 always fits in vx.
            gte_stsv(&ir);
            arg0->unkA0 = ir.vx;
            gte_mvmva(1, 1, 1, 1, 0);
            gte_stsv(&ir);
            arg0->unkB4 = ir.vx;
            gte_mvmva(1, 1, 2, 1, 0);
            gte_stsv(&ir);
            arg0->unkC8 = ir.vx;
            if ((arg0->unkA0 | arg0->unkB4 | arg0->unkC8) > 0) {
                addPrim(&arg1[arg0->unk50 >> arg2], prim);
            } else {
                addPrim(&arg0->unk38[arg0->unk50 >> arg0->unk40], prim);
            }
            prim++;
        }
    }
    arg0->unk20 = (s32 *)rec;
    return (u8 *)prim;
}
#else
INCLUDE_ASM("asm/ovl/effect_146/nonmatchings/effect_146", func_801A041C);
#endif

static u8 *func_801A0774(func_801A3060_scratch *arg0, u32 *arg1, s32 arg2, u8 *arg3) {
    arg0->unk1C = arg0->unk0 + 2;
    arg0->unk20 = (s32 *)((u8 *)arg0->unk0 + arg0->unk0[0]); // unk0[0] is an offset in bytes
    arg0->unk38 = &D_800FA5E8->unk4064[1];
    arg0->unk40 = 6;
    arg0->unkD0.vx = arg0->unkD0.vz = 0;
    arg0->unkD0.vy = -ONE;
    arg0->unkD0.pad = 150;
    gte_func_801A0774(&arg0->unkD0);
    arg0->unk20 += 2;
    if (*arg0->unk20 != 0) {
        arg3 = func_801A00DC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk20++;
    }
    arg0->unk20 += 3;
    if (*arg0->unk20 != 0) {
        arg3 = func_801A041C(arg0, arg1, arg2, arg3);
    }
    return arg3;
}

static u8 *func_801A0878(func_801A3060_scratch *arg0, u32 *arg1, s32 arg2, u8 *arg3) {
    func_801A0878_rec *rec;
    func_801A0878_packet *prim;
    s32 *data;
    s32 *verts;
    s32 count;
    s32 i;
    s32 index;
    s32 clip;
    u32 color;

    data = arg0->unk20;
    count = *data;
    verts = arg0->unk1C;
    arg0->unk20 = data + 1;
    // after the count, the list at unk20 holds func_801A0878_rec records
    rec = (func_801A0878_rec *)(data + 1);
    // arg3 is a byte cursor, because each drawer writes its own kind of packet through it
    prim = (func_801A0878_packet *)arg3;
    for (i = 0; i < count; i++, rec++) {
        /**
         * Each index counts words, and an SVECTOR starts there. The match needs the first two copies
         * inside their own do-while blocks. gcc counts the uses of verts there as if they were in a
         * deeper loop, so verts gets its register before rec and i.
         **/
        index = rec->unk4;
        do {
            arg0->unk58 = *(SVECTOR *)&verts[index];
        } while (0);
        arg0->unk58.vx -= arg0->unkD0.vx;
        arg0->unk58.vz -= arg0->unkD0.vz;
        index = rec->unk6;
        do {
            arg0->unk6C = *(SVECTOR *)&verts[index];
        } while (0);
        arg0->unk6C.vx -= arg0->unkD0.vx;
        arg0->unk6C.vz -= arg0->unkD0.vz;
        index = rec->unk8.half[0];
        arg0->unk80 = *(SVECTOR *)&verts[index];
        arg0->unk80.vx -= arg0->unkD0.vx;
        arg0->unk80.vz -= arg0->unkD0.vz;
        arg0->unk118.t[0] = arg0->unkD0.vx;
        arg0->unk118.t[1] = arg0->unkD0.vy;
        arg0->unk118.t[2] = arg0->unkD0.vz;
        RotMatrix(&arg0->unkE4, &arg0->unk118);
        CompMatrix(&arg0->unkF8, &arg0->unk118, &arg0->unk118);
        gte_SetRotMatrix(&arg0->unk118);
        gte_SetTransMatrix(&arg0->unk118);
        gte_ldv3(&arg0->unk58, &arg0->unk6C, &arg0->unk80);
        gte_rtpt();
        setlen(prim, 7);
        color = rec->unk0;
        prim->unk4 = color;
        if (arg0->unk18 & FUNC_801A3060_SCRATCH_UNK18_FLAG_1) {
            prim->unk4 = color | FUNC_801A0878_PACKET_UNK4_FLAG_2000000;
        }
        prim->unkC = rec->unkC;
        prim->unk14 = rec->unk10;
        prim->unk1C = rec->unk8.word >> 16;
        gte_stflg(&arg0->unk54);
        if (!(arg0->unk54 & (FUNC_801A3060_SCRATCH_UNK54_FLAG_20000 | FUNC_801A3060_SCRATCH_UNK54_FLAG_40000))) {
            gte_nclip();
            gte_stopz(&arg0->unk48);
            gte_stsxy3(&prim->unk8, &prim->unk10, &prim->unk18);
            gte_avsz3();
            clip = 0;
            if (prim->unk8 > FUNC_801A0878_SCREEN_WIDTH) {
                clip = FUNC_801A0878_CLIP_FLAG_1;
            }
            if (prim->unk10 > FUNC_801A0878_SCREEN_WIDTH) {
                clip |= FUNC_801A0878_CLIP_FLAG_2;
            }
            if (prim->unk18 > FUNC_801A0878_SCREEN_WIDTH) {
                clip |= FUNC_801A0878_CLIP_FLAG_4;
            }
            if (prim->unkA > FUNC_801A0878_SCREEN_HEIGHT) {
                clip |= FUNC_801A0878_CLIP_FLAG_10;
            }
            if (prim->unk12 > FUNC_801A0878_SCREEN_HEIGHT) {
                clip |= FUNC_801A0878_CLIP_FLAG_20;
            }
            if (prim->unk1A > FUNC_801A0878_SCREEN_HEIGHT) {
                clip |= FUNC_801A0878_CLIP_FLAG_40;
            }
            if ((clip & (FUNC_801A0878_CLIP_FLAG_1 | FUNC_801A0878_CLIP_FLAG_2 | FUNC_801A0878_CLIP_FLAG_4)) !=
                    (FUNC_801A0878_CLIP_FLAG_1 | FUNC_801A0878_CLIP_FLAG_2 | FUNC_801A0878_CLIP_FLAG_4) &&
                (clip & (FUNC_801A0878_CLIP_FLAG_10 | FUNC_801A0878_CLIP_FLAG_20 | FUNC_801A0878_CLIP_FLAG_40)) !=
                    (FUNC_801A0878_CLIP_FLAG_10 | FUNC_801A0878_CLIP_FLAG_20 | FUNC_801A0878_CLIP_FLAG_40)) {
                gte_stotz(&arg0->unk50);
                if (arg0->unk18 & FUNC_801A3060_SCRATCH_UNK18_FLAG_40) {
                    gte_ldrgb(&prim->unk4);
                    gte_lddp(arg0->unk8);
                    gte_dpcs();
                    gte_strgb(&prim->unk4);
                }
                addPrim(&arg1[arg0->unk50 >> arg2], prim);
                prim++;
            }
        }
    }
    arg0->unk20 = (s32 *)rec;
    return (u8 *)prim;
}

static u8 *func_801A0CC0(func_801A3060_scratch *arg0, u32 *arg1, s32 arg2, u8 *arg3) {
    func_801A0CC0_rec *rec;
    func_801A0CC0_packet *prim;
    s32 *data;
    s32 *verts;
    s32 count;
    s32 i;
    s32 index;
    s32 clip;
    u32 color;

    data = arg0->unk20;
    count = *data;
    verts = arg0->unk1C;
    arg0->unk20 = data + 1;
    // after the count, the list at unk20 holds func_801A0CC0_rec records
    rec = (func_801A0CC0_rec *)(data + 1);
    // arg3 is a byte cursor, because each drawer writes its own kind of packet through it
    prim = (func_801A0CC0_packet *)arg3;
    for (i = 0; i < count; i++, rec++) {
        /**
         * Each index counts words, and an SVECTOR starts there. The match needs the first copy inside
         * its own do-while block. gcc counts the use of verts there as if it was in a deeper loop, so
         * verts gets its register before i and the address mask in addPrim.
         **/
        index = rec->unk4;
        do {
            arg0->unk58 = *(SVECTOR *)&verts[index];
        } while (0);
        arg0->unk58.vx -= arg0->unkD0.vx;
        arg0->unk58.vz -= arg0->unkD0.vz;
        index = rec->unk6;
        arg0->unk6C = *(SVECTOR *)&verts[index];
        arg0->unk6C.vx -= arg0->unkD0.vx;
        arg0->unk6C.vz -= arg0->unkD0.vz;
        index = rec->unk8.half[0];
        arg0->unk80 = *(SVECTOR *)&verts[index];
        arg0->unk80.vx -= arg0->unkD0.vx;
        arg0->unk80.vz -= arg0->unkD0.vz;
        arg0->unk118.t[0] = arg0->unkD0.vx;
        arg0->unk118.t[1] = arg0->unkD0.vy;
        arg0->unk118.t[2] = arg0->unkD0.vz;
        RotMatrix(&arg0->unkE4, &arg0->unk118);
        CompMatrix(&arg0->unkF8, &arg0->unk118, &arg0->unk118);
        gte_SetRotMatrix(&arg0->unk118);
        gte_SetTransMatrix(&arg0->unk118);
        gte_ldv3(&arg0->unk58, &arg0->unk6C, &arg0->unk80);
        gte_rtpt();
        setlen(prim, 9);
        color = rec->unk0;
        prim->unk4 = color;
        if (arg0->unk18 & FUNC_801A3060_SCRATCH_UNK18_FLAG_2) {
            prim->unk4 = color | FUNC_801A0878_PACKET_UNK4_FLAG_2000000;
        }
        prim->unkC = rec->unkC;
        prim->unk18 = rec->unk10;
        prim->unk24 = rec->unk8.word >> 16;
        gte_stflg(&arg0->unk54);
        if (!(arg0->unk54 & (FUNC_801A3060_SCRATCH_UNK54_FLAG_20000 | FUNC_801A3060_SCRATCH_UNK54_FLAG_40000))) {
            gte_nclip();
            gte_stopz(&arg0->unk48);
            gte_stsxy3(&prim->unk8, &prim->unk14, &prim->unk20);
            gte_avsz3();
            clip = 0;
            if (prim->unk8 > FUNC_801A0878_SCREEN_WIDTH) {
                clip = FUNC_801A0878_CLIP_FLAG_1;
            }
            if (prim->unk14 > FUNC_801A0878_SCREEN_WIDTH) {
                clip |= FUNC_801A0878_CLIP_FLAG_2;
            }
            if (prim->unk20 > FUNC_801A0878_SCREEN_WIDTH) {
                clip |= FUNC_801A0878_CLIP_FLAG_4;
            }
            if (prim->unkA > FUNC_801A0878_SCREEN_HEIGHT) {
                clip |= FUNC_801A0878_CLIP_FLAG_10;
            }
            if (prim->unk16 > FUNC_801A0878_SCREEN_HEIGHT) {
                clip |= FUNC_801A0878_CLIP_FLAG_20;
            }
            if (prim->unk22 > FUNC_801A0878_SCREEN_HEIGHT) {
                clip |= FUNC_801A0878_CLIP_FLAG_40;
            }
            if ((clip & (FUNC_801A0878_CLIP_FLAG_1 | FUNC_801A0878_CLIP_FLAG_2 | FUNC_801A0878_CLIP_FLAG_4)) !=
                    (FUNC_801A0878_CLIP_FLAG_1 | FUNC_801A0878_CLIP_FLAG_2 | FUNC_801A0878_CLIP_FLAG_4) &&
                (clip & (FUNC_801A0878_CLIP_FLAG_10 | FUNC_801A0878_CLIP_FLAG_20 | FUNC_801A0878_CLIP_FLAG_40)) !=
                    (FUNC_801A0878_CLIP_FLAG_10 | FUNC_801A0878_CLIP_FLAG_20 | FUNC_801A0878_CLIP_FLAG_40)) {
                gte_stotz(&arg0->unk50);
                if (arg0->unk18 & FUNC_801A3060_SCRATCH_UNK18_FLAG_80) {
                    gte_ldrgb3(&rec->unk14, &rec->unk18, &prim->unk4);
                    gte_lddp(arg0->unk8);
                    gte_dpct();
                    gte_strgb3(&prim->unk10, &prim->unk1C, &prim->unk4);
                } else {
                    prim->unk10 = rec->unk14;
                    prim->unk1C = rec->unk18;
                }
                addPrim(&arg1[arg0->unk50 >> arg2], prim);
                prim++;
            }
        }
    }
    arg0->unk20 = (s32 *)rec;
    return (u8 *)prim;
}

static u8 *func_801A1144(func_801A3060_scratch *arg0, u32 *arg1, s32 arg2, u8 *arg3) {
    arg0->unk1C = arg0->unk0 + 2;
    arg0->unk20 = (s32 *)((u8 *)arg0->unk0 + arg0->unk0[0]); // unk0[0] is an offset in bytes
    gte_SetFarColor(arg0->unk4, arg0->unk5, arg0->unk6);
    arg0->unk20 += 2;
    if (*arg0->unk20 != 0) {
        arg3 = func_801A0878(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk20++;
    }
    arg0->unk20 += 3;
    if (*arg0->unk20 != 0) {
        arg3 = func_801A0CC0(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk20++;
    }
    return arg3;
}

static void func_801A122C(func_801A140C_arg0 *arg0, s32 *arg1) {
    s32 *data;
    s32 count;
    D_801DDEEC_unk4 *entry;
    D_801DDEEC_Struct *node;
    s32 i;
    s32 x;
    s32 z;

    data = arg0->unk38;
    count = data[0];
    arg0->unk38 = data + 1;
    // after the count, the list at unk38 holds D_801DDEEC_unk4 records
    entry = (D_801DDEEC_unk4 *)arg0->unk38;
    for (i = 0; i < count; i++, entry++) {
        // each index counts words, and an SVECTOR starts there
        arg0->unk68[0] = *(SVECTOR *)&arg1[entry->unk4];
        arg0->unk68[1] = *(SVECTOR *)&arg1[entry->unk6];
        arg0->unk68[2] = *(SVECTOR *)&arg1[entry->unk8];
        x = arg0->unk68[0].vx + arg0->unk68[1].vx + arg0->unk68[2].vx;
        z = arg0->unk68[0].vz + arg0->unk68[1].vz + arg0->unk68[2].vz;
        x /= 3;
        z /= 3;
        x += 2264;
        z += 2062;
        x /= 512;
        z /= 512;
        if (D_801DDDBC[z][x] != D_801DDEEC_UNK0_1) {
            D_801DDEEC[D_801DDEDC].unk0 = D_801DDDBC[z][x];
        }
        node = &D_801DDEEC[D_801DDEDC];
        D_801DDDBC[z][x] = node;
        node->unk4 = entry;
        D_801DDEDC++;
        node->unk8 = 0;
    }
    arg0->unk38 = (s32 *)entry;
}

static void func_801A140C(func_801A140C_arg0 *arg0) {
    s32 *data;
    s32 *cursor;
    s32 i;
    s32 j;

    D_801DDEDC = 0;
    for (i = 0; i < D_801DDDBC_ROWS; i++) {
        for (j = 0; j < D_801DDDBC_COLUMNS; j++) {
            D_801DDDBC[i][j] = D_801DDEEC_UNK0_1;
        }
    }
    for (i = 0; i < D_801DDEEC_COUNT; i++) {
        D_801DDEEC[i].unk0 = D_801DDEEC_UNK0_1;
    }
    // advancing a copy of the pointer, instead of data + 2, is needed for the match
    cursor = arg0->unk30;
    data = cursor;
    cursor += 2;
    arg0->unk34 = cursor;
    arg0->unk38 = (s32 *)((u8 *)data + data[0]); // data[0] is an offset in bytes
    func_801A122C(arg0, arg0->unk34);
}

void func_801A14B0(func_801A140C_arg0 *arg0, SVECTOR *arg1) {
    D_801DDEEC_Struct *next;
    D_801DDEEC_Struct *node;
    D_801DDEEC_unk4 *entry;
    s32 *verts;
    s32 x;
    s32 z;
    s32 i;
    s32 j;
    s32 left;
    s32 right;
    s32 top;
    s32 bottom;
    s32 height;

    x = arg1->vx - arg0->unkB8.vx;
    z = arg1->vz - arg0->unkB8.vz;
    verts = arg0->unk30 + 2;
    // the match needs i and j to hold this cell before they count the rows and columns around it
    i = x + 2264;
    j = z + 2062;
    i /= 512;
    j /= 512;
    left = i - 1;
    right = i + 2;
    top = j - 1;
    bottom = j + 2;
    left = CLAMP(left, 0, D_801DDDBC_COLUMNS - 1);
    right = CLAMP(right, 0, D_801DDDBC_COLUMNS - 1);
    top = CLAMP(top, 0, D_801DDDBC_ROWS - 1);
    bottom = CLAMP(bottom, 0, D_801DDDBC_ROWS - 1);
    arg0->unk60 = 0;
    for (i = top; i < bottom; i++) {
        for (j = left; j < right; j++) {
            next = D_801DDDBC[i][j];
            // written as one while loop over the list, this doesn't match
            if (next != D_801DDEEC_UNK0_1) {
                node = next;
                while (1) {
                    entry = node->unk4;
                    // each index counts words, and an SVECTOR starts there
                    arg0->unk68[2] = *(SVECTOR *)&verts[entry->unk4];
                    arg0->unk68[1] = *(SVECTOR *)&verts[entry->unk6];
                    arg0->unk68[0] = *(SVECTOR *)&verts[entry->unk8];
                    arg0->unk94 = (x - arg0->unk68[0].vx) * (arg0->unk68[0].vz - arg0->unk68[1].vz) +
                                  (z - arg0->unk68[0].vz) * (arg0->unk68[1].vx - arg0->unk68[0].vx);
                    arg0->unkA4 = (x - arg0->unk68[1].vx) * (arg0->unk68[1].vz - arg0->unk68[2].vz) +
                                  (z - arg0->unk68[1].vz) * (arg0->unk68[2].vx - arg0->unk68[1].vx);
                    arg0->unkB4 = (x - arg0->unk68[2].vx) * (arg0->unk68[2].vz - arg0->unk68[0].vz) +
                                  (z - arg0->unk68[2].vz) * (arg0->unk68[0].vx - arg0->unk68[2].vx);
                    if (arg0->unk94 == 0) {
                        arg0->unk94 = -1;
                    }
                    if (arg0->unkA4 == 0) {
                        arg0->unkA4 = -1;
                    }
                    if (arg0->unkB4 == 0) {
                        arg0->unkB4 = -1;
                    }
                    if ((arg0->unk94 & arg0->unkA4 & arg0->unkB4) < 0) {
                        height = (arg0->unk68[0].vy + arg0->unk68[1].vy + arg0->unk68[2].vy) / 3 * arg0->unk3C >> 12;
                        arg1->vy = height;
                        arg1->pad = (arg1->vy << 12) / 1465;
                        arg0->unk60++;
                        return;
                    }
                    next = node->unk0;
                    if (next == D_801DDEEC_UNK0_1) {
                        break;
                    }
                    node = next;
                }
            }
        }
    }
}

#ifdef NON_MATCHING
u8 *func_801A187C(func_801A140C_arg0 *arg0, u32 *arg1, s32 arg2, u8 *arg3) {
    func_801A187C_tri *tri;
    func_801A187C_quad *quad;
    func_801A187C_packet *prim;
    SVECTOR *verts;
    s32 i;
    s32 clip;
    s32 fade; // gte_lddp takes the whole register, so the pad has to be sign-extended first

    tri = (func_801A187C_tri *)arg0->unk0.unk00;
    verts = (SVECTOR *)arg0->unk0.unk04;
    prim = (func_801A187C_packet *)arg3;
    for (i = 0; i < arg0->unk0.unk0C; i++, tri++) {
        arg0->unk68[0] = verts[tri->unk0 & FUNC_801A187C_VERTEX_MASK];
        arg0->unk68[1] = verts[tri->unk2 & FUNC_801A187C_VERTEX_MASK];
        arg0->unk68[2] = verts[tri->unk4.half[0] & FUNC_801A187C_VERTEX_MASK];
        gte_ldv3(&arg0->unk68[0], &arg0->unk68[1], &arg0->unk68[2]);
        gte_rtpt();
        arg0->unk44 = (arg0->unk68[0].pad + arg0->unk68[1].pad + arg0->unk68[2].pad) / 3;
        if (arg0->unk44 != 0) {
            prim->shaded.tag = EFFECT_PRIM_TAG(POLY_GT3);
            prim->shaded.unk4[0].unk0 = tri->unk10;
            prim->shaded.unk4[0].unk8 = tri->unk8;
            prim->shaded.unk4[1].unk8 = tri->unkC;
            setcode(&prim->gt3, 0x34);
            gte_stsxy3(&prim->shaded.unk4[0].unk4, &prim->shaded.unk4[1].unk4, &prim->shaded.unk4[2].unk4);
            gte_avsz3();
            prim->shaded.unk4[2].unk8 = tri->unk4.word >> 16;
            gte_stotz(&arg0->unk48);
            gte_ldrgb(&prim->shaded.unk4[0].unk0);
            fade = arg0->unk68[0].pad;
            gte_lddp(fade);
            gte_dpcs();
            gte_strgb(&prim->shaded.unk4[0].unk0);
            fade = arg0->unk68[1].pad;
            gte_lddp(fade);
            gte_dpcs();
            gte_strgb(&prim->shaded.unk4[1].unk0);
            fade = arg0->unk68[2].pad;
            gte_lddp(fade);
            gte_dpcs();
            gte_strgb(&prim->shaded.unk4[2].unk0);
            addPrim(&arg1[arg0->unk48 >> arg2], prim);
            prim = (func_801A187C_packet *)(&prim->gt3 + 1);
        } else {
            prim->flat.tag = EFFECT_PRIM_TAG(POLY_FT3);
            prim->flat.unk4 = tri->unk10;
            prim->flat.unk8[0].unk4 = tri->unk8;
            prim->flat.unk8[1].unk4 = tri->unkC;
            gte_stflg(&arg0->unk4C);
            if (arg0->unk4C & (FUNC_801A140C_ARG0_UNK4C_FLAG_20000 | FUNC_801A140C_ARG0_UNK4C_FLAG_40000)) {
                continue;
            }
            gte_stsxy3(&prim->flat.unk8[0], &prim->flat.unk8[1], &prim->flat.unk8[2]);
            gte_avsz3();
            clip = 0;
            if (prim->flat.unk8[0].unk0 > FUNC_801A0878_SCREEN_WIDTH) {
                clip = FUNC_801A0878_CLIP_FLAG_1;
            }
            if (prim->flat.unk8[1].unk0 > FUNC_801A0878_SCREEN_WIDTH) {
                clip |= FUNC_801A0878_CLIP_FLAG_2;
            }
            if (prim->flat.unk8[2].unk0 > FUNC_801A0878_SCREEN_WIDTH) {
                clip |= FUNC_801A0878_CLIP_FLAG_4;
            }
            if (prim->flat.unk8[0].unk2 > FUNC_801A0878_SCREEN_HEIGHT) {
                clip |= FUNC_801A0878_CLIP_FLAG_10;
            }
            if (prim->flat.unk8[1].unk2 > FUNC_801A0878_SCREEN_HEIGHT) {
                clip |= FUNC_801A0878_CLIP_FLAG_20;
            }
            if (prim->flat.unk8[2].unk2 > FUNC_801A0878_SCREEN_HEIGHT) {
                clip |= FUNC_801A0878_CLIP_FLAG_40;
            }
            if ((clip & (FUNC_801A0878_CLIP_FLAG_1 | FUNC_801A0878_CLIP_FLAG_2 | FUNC_801A0878_CLIP_FLAG_4)) ==
                (FUNC_801A0878_CLIP_FLAG_1 | FUNC_801A0878_CLIP_FLAG_2 | FUNC_801A0878_CLIP_FLAG_4)) {
                continue;
            }
            if ((clip & (FUNC_801A0878_CLIP_FLAG_10 | FUNC_801A0878_CLIP_FLAG_20 | FUNC_801A0878_CLIP_FLAG_40)) ==
                (FUNC_801A0878_CLIP_FLAG_10 | FUNC_801A0878_CLIP_FLAG_20 | FUNC_801A0878_CLIP_FLAG_40)) {
                continue;
            }
            prim->flat.unk8[2].unk4 = tri->unk4.word >> 16;
            gte_stotz(&arg0->unk48);
            addPrim(&arg0->unk2C[arg0->unk48 >> 12], prim);
            prim = (func_801A187C_packet *)(&prim->ft3 + 1);
        }
    }
    quad = (func_801A187C_quad *)tri;
    for (i = 0; i < arg0->unk0.unk0E; i++, quad++) {
        arg0->unk68[0] = verts[quad->unk0[0] & FUNC_801A187C_VERTEX_MASK];
        arg0->unk68[1] = verts[quad->unk0[1] & FUNC_801A187C_VERTEX_MASK];
        arg0->unk68[2] = verts[quad->unk0[2] & FUNC_801A187C_VERTEX_MASK];
        arg0->unk68[3] = verts[quad->unk0[3] & FUNC_801A187C_VERTEX_MASK];
        gte_ldv3(&arg0->unk68[0], &arg0->unk68[1], &arg0->unk68[2]);
        gte_rtpt();
        arg0->unk44 = (arg0->unk68[0].pad + arg0->unk68[1].pad + arg0->unk68[2].pad + arg0->unk68[3].pad) / 4;
        if (arg0->unk44 != 0) {
            prim->shaded.tag = EFFECT_PRIM_TAG(POLY_GT4);
            prim->shaded.unk4[0].unk0 = quad->unk14;
            prim->shaded.unk4[0].unk8 = quad->unk8;
            prim->shaded.unk4[1].unk8 = quad->unkC;
            setcode(&prim->gt4, 0x3C);
            gte_stsxy3(&prim->shaded.unk4[0].unk4, &prim->shaded.unk4[1].unk4, &prim->shaded.unk4[2].unk4);
            gte_ldv0(&arg0->unk68[3]);
            gte_rtps();
            prim->shaded.unk4[2].unk8 = quad->unk10;
            prim->shaded.unk4[3].unk8 = quad->unk10 >> 16;
            gte_stsxy(&prim->shaded.unk4[3].unk4);
            gte_avsz4();
            gte_stotz(&arg0->unk48);
            gte_ldrgb(&prim->shaded.unk4[0].unk0);
            fade = arg0->unk68[0].pad;
            gte_lddp(fade);
            gte_dpcs();
            gte_strgb(&prim->shaded.unk4[0].unk0);
            fade = arg0->unk68[1].pad;
            gte_lddp(fade);
            gte_dpcs();
            gte_strgb(&prim->shaded.unk4[1].unk0);
            fade = arg0->unk68[2].pad;
            gte_lddp(fade);
            gte_dpcs();
            gte_strgb(&prim->shaded.unk4[2].unk0);
            fade = arg0->unk68[3].pad;
            gte_lddp(fade);
            gte_dpcs();
            gte_strgb(&prim->shaded.unk4[3].unk0);
            addPrim(&arg1[arg0->unk48 >> arg2], prim);
            prim = (func_801A187C_packet *)(&prim->gt4 + 1);
        } else {
            prim->flat.tag = EFFECT_PRIM_TAG(POLY_FT4);
            prim->flat.unk4 = quad->unk14;
            prim->flat.unk8[0].unk4 = quad->unk8;
            prim->flat.unk8[1].unk4 = quad->unkC;
            gte_stflg(&arg0->unk4C);
            if (arg0->unk4C & (FUNC_801A140C_ARG0_UNK4C_FLAG_20000 | FUNC_801A140C_ARG0_UNK4C_FLAG_40000)) {
                continue;
            }
            gte_stsxy3(&prim->flat.unk8[0], &prim->flat.unk8[1], &prim->flat.unk8[2]);
            gte_ldv0(&arg0->unk68[3]);
            gte_rtps();
            prim->flat.unk8[2].unk4 = quad->unk10;
            prim->flat.unk8[3].unk4 = quad->unk10 >> 16;
            clip = 0;
            if (prim->flat.unk8[0].unk0 > FUNC_801A0878_SCREEN_WIDTH) {
                clip = FUNC_801A0878_CLIP_FLAG_1;
            }
            if (prim->flat.unk8[1].unk0 > FUNC_801A0878_SCREEN_WIDTH) {
                clip |= FUNC_801A0878_CLIP_FLAG_2;
            }
            if (prim->flat.unk8[2].unk0 > FUNC_801A0878_SCREEN_WIDTH) {
                clip |= FUNC_801A0878_CLIP_FLAG_4;
            }
            if (prim->flat.unk8[0].unk2 > FUNC_801A0878_SCREEN_HEIGHT) {
                clip |= FUNC_801A0878_CLIP_FLAG_10;
            }
            if (prim->flat.unk8[1].unk2 > FUNC_801A0878_SCREEN_HEIGHT) {
                clip |= FUNC_801A0878_CLIP_FLAG_20;
            }
            if (prim->flat.unk8[2].unk2 > FUNC_801A0878_SCREEN_HEIGHT) {
                clip |= FUNC_801A0878_CLIP_FLAG_40;
            }
            gte_stsxy(&prim->flat.unk8[3]);
            gte_avsz4();
            if (prim->flat.unk8[3].unk0 > FUNC_801A0878_SCREEN_WIDTH) {
                clip |= FUNC_801A187C_CLIP_FLAG_8;
            }
            if (prim->flat.unk8[3].unk2 > FUNC_801A0878_SCREEN_HEIGHT) {
                clip |= FUNC_801A187C_CLIP_FLAG_80;
            }
            if ((clip & (FUNC_801A0878_CLIP_FLAG_1 | FUNC_801A0878_CLIP_FLAG_2 | FUNC_801A0878_CLIP_FLAG_4 |
                             FUNC_801A187C_CLIP_FLAG_8)) ==
                (FUNC_801A0878_CLIP_FLAG_1 | FUNC_801A0878_CLIP_FLAG_2 | FUNC_801A0878_CLIP_FLAG_4 |
                 FUNC_801A187C_CLIP_FLAG_8)) {
                continue;
            }
            if ((clip & (FUNC_801A0878_CLIP_FLAG_10 | FUNC_801A0878_CLIP_FLAG_20 | FUNC_801A0878_CLIP_FLAG_40 |
                             FUNC_801A187C_CLIP_FLAG_80)) ==
                (FUNC_801A0878_CLIP_FLAG_10 | FUNC_801A0878_CLIP_FLAG_20 | FUNC_801A0878_CLIP_FLAG_40 |
                 FUNC_801A187C_CLIP_FLAG_80)) {
                continue;
            }
            gte_stotz(&arg0->unk48);
            addPrim(&arg0->unk2C[arg0->unk48 >> 12], prim);
            prim = (func_801A187C_packet *)(&prim->ft4 + 1);
        }
    }
    return (u8 *)prim;
}
#else
INCLUDE_ASM("asm/ovl/effect_146/nonmatchings/effect_146", func_801A187C);
#endif

#ifdef NON_MATCHING
s32 func_801A2144(EffectMesh *arg0, func_801A140C_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4) {
    u32 *offsets;
    EffectJoint *joints;
    MATRIX *mtx;
    s32 count;
    s16 *stream;
    SVECTOR *out;
    SVECTOR vert;
    u8 *result;
    s32 i;
    s32 j;
    s32 jointCount;
    s32 k;
    s32 n;

    // arg4 and the return value are s32 because the caller keeps this pointer in D_800FA5F0, an s32.
    result = (u8 *)arg4;
    offsets = arg0->parts;
    count = *offsets++;
    joints = arg0->skeleton->joints;
    arg1->unk2C = &D_800FA5E8->unk4064[1];
    arg1->unk50 = arg1->unkB8.vx - 2264;
    arg1->unk54 = arg1->unkB8.vx + 2024;
    arg1->unk58 = arg1->unkB8.vz - 2062;
    arg1->unk5C = arg1->unkB8.vz + 2015;
    gte_SetFarColor(0, 0, 0);
    for (i = 0; i < count; i++) {
        stream = (s16 *)((u8 *)arg0->parts + *offsets++);
        // The buffer func_800BB1B4 fills with screen points holds rotated vertices here.
        out = (SVECTOR *)arg1->unk0.unk04;
        jointCount = *stream++;
        for (j = 0; j < jointCount; j++) {
            mtx = &joints[*stream++].mtx;
            gte_SetRotMatrix(mtx);
            gte_SetTransMatrix(mtx);
            n = *stream++;
            for (k = 0; k < n; k++) {
                vert.vx = *stream++;
                vert.vy = *stream++;
                vert.vz = *stream++;
                gte_ldv0(&vert);
                gte_rt();
                gte_stsv(out);
                out->pad = 0;
                if (out->vx >= arg1->unk50 && out->vx <= arg1->unk54 && out->vz >= arg1->unk58 &&
                    out->vz <= arg1->unk5C) {
                    func_801A14B0(arg1, out);
                }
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
        result = func_801A187C(arg1, arg2, arg3, result);
    }
    return (s32)result;
}
#else
INCLUDE_ASM("asm/ovl/effect_146/nonmatchings/effect_146", func_801A2144);
#endif

static void func_801A2468(func_801A140C_arg0 *arg0) {
    func_801A3370_entry *entry;

    arg0->unk0.unk18 = 320;
    arg0->unk0.unk14 = 0;
    arg0->unk0.unk16 = 0;
    arg0->unk0.unk1A = 216;
    entry = (func_801A3370_entry *)D_800EF738;
    arg0->unk0.unk24 = entry[1].unk2;
    // The colour is copied as one word; storing it through unk1C.word doesn't match.
    *(s32 *)&arg0->unk0.unk1C.cv = *(s32 *)&entry[1].unk28;
    // D_800F085C is a byte cursor reused here as this pointer type.
    arg0->unk0.unk04 = (func_800BB368_out *)D_800F085C;
    arg0->unk0.unk10 = D_800FA4FC;
    arg0->unk0.unk20 = -1;
    func_800BC420(&entry[1].unk14);
    D_800FA5F0 = func_801A2144(&entry[1].unk4, arg0, &D_800FA5E8->unk4064[1], 6, D_800FA5F0);
}

static void func_801A2520(void) {
    POLY_FT4 *prim;
    s32 i;
    s32 j;
    s32 k;
    s32 rows;
    s32 offset;
    u8 left;
    u8 right;
    s32 top;
    s32 bottom;

    rows = D_801DF8CC_ROWS / 2;
    for (i = 0; i < rows; i++) {
        offset = 255 / rows * i;
        bottom = 255 / rows + offset;
        top = 255 - offset;
        if (i == rows - 1) {
            bottom = 255;
        }
        bottom = 255 - bottom;
        left = 63;
        right = 0;
        for (j = 0; j < D_801DF8CC_COLUMNS; j++) {
            left ^= 63;
            right ^= 63;
            for (k = 0; k < D_801DF8CC_BUFFERS; k++) {
                prim = &D_801DF8CC[i][j][k];
                prim->tag = EFFECT_PRIM_TAG(POLY_FT4);
                *(u32 *)&prim->r0 = EFFECT_PRIM_CODE(0x2E) | 0x808080;
                prim->u0 = prim->u2 = left;
                prim->u1 = prim->u3 = right;
                prim->v0 = prim->v1 = bottom;
                prim->v2 = prim->v3 = top;
                prim->clut = getClut(320, 254);
                prim->tpage = getTPage(1, 1, 448, 256);
            }
            j++;
            for (k = 0; k < D_801DF8CC_BUFFERS; k++) {
                prim = &D_801DF8CC[i][j][k];
                prim->tag = EFFECT_PRIM_TAG(POLY_FT4);
                *(u32 *)&prim->r0 = EFFECT_PRIM_CODE(0x2E) | 0x808080;
                prim->u0 = prim->u2 = left + 64;
                prim->u1 = prim->u3 = right + 64;
                prim->v0 = prim->v1 = bottom;
                prim->v2 = prim->v3 = top;
                prim->clut = getClut(320, 254);
                prim->tpage = getTPage(1, 1, 448, 256);
            }
        }
    }
    for (i = 0; i < rows; i++) {
        offset = 255 / rows * i;
        bottom = 255 / rows + offset;
        top = 255 - offset;
        if (i == rows - 1) {
            bottom = 255;
        }
        bottom = 255 - bottom;
        left = 63;
        right = 0;
        for (j = 0; j < D_801DF8CC_COLUMNS; j++) {
            left ^= 63;
            right ^= 63;
            for (k = 0; k < D_801DF8CC_BUFFERS; k++) {
                prim = &D_801DF8CC[i + rows][j][k];
                prim->tag = EFFECT_PRIM_TAG(POLY_FT4);
                *(u32 *)&prim->r0 = EFFECT_PRIM_CODE(0x2E) | 0x808080;
                prim->u0 = prim->u2 = left;
                prim->u1 = prim->u3 = right;
                prim->v0 = prim->v1 = bottom;
                prim->v2 = prim->v3 = top;
                prim->clut = getClut(320, 255);
                prim->tpage = getTPage(1, 1, 384, 256);
            }
            j++;
            for (k = 0; k < D_801DF8CC_BUFFERS; k++) {
                prim = &D_801DF8CC[i + rows][j][k];
                prim->tag = EFFECT_PRIM_TAG(POLY_FT4);
                *(u32 *)&prim->r0 = EFFECT_PRIM_CODE(0x2E) | 0x808080;
                prim->u0 = prim->u2 = left + 64;
                prim->u1 = prim->u3 = right + 64;
                prim->v0 = prim->v1 = bottom;
                prim->v2 = prim->v3 = top;
                prim->clut = getClut(320, 255);
                prim->tpage = getTPage(1, 1, 384, 256);
            }
        }
    }
    for (i = 0; i < D_801DF76C_COUNT; i++) {
        D_801DF76C[i].unk0.vx = 0;
        D_801DF76C[i].unk0.vy = i * 5;
        D_801DF76C[i].unk0.vz = 0;
        D_801DF76C[i].unk10 = 1500;
    }
    D_801E48CC.vx = D_801E48CC.vy = D_801E48CC.vz = 0;
    D_801E48D4.vx = D_801E48D4.vy = D_801E48D4.vz = 0;
}

static void func_801A2890(s32 arg0, s32 arg1) {
    func_801A2890_scratch *scratch;
    POLY_FT4 *prim;
    s32 i;
    s32 j;
    s32 ring;
    s32 radius; // also holds the index of the previous ring, which the match needs
    u32 color;

    scratch = func_800B3698(sizeof(*scratch));
    color = arg1 | (arg1 << 8) | (arg1 << 16) | EFFECT_PRIM_CODE(0x2E);
    scratch->unk0 = D_801DF76C[0].unk0;
    radius = D_801DF76C[0].unk10;
    ring = 0;
    for (i = 0; i < D_801DF8CC_COLUMNS; i++) {
        scratch->unk8[ring][i].vx = scratch->unk0.vx + (radius * rsin(arg0 + i * 256) >> 12);
        scratch->unk8[ring][i].vy = scratch->unk0.vy;
        scratch->unk8[ring][i].vz = scratch->unk0.vz + (radius * rcos(arg0 + i * 256) >> 12);
    }
    scratch->unk8[ring][i] = scratch->unk8[ring][0];
    for (i = 1; i < D_801DF76C_COUNT; i++) {
        scratch->unk0 = D_801DF76C[i].unk0;
        ring ^= 1;
        radius = D_801DF76C[i].unk10;
        arg0 += 64;
        for (j = 0; j < D_801DF8CC_COLUMNS; j++) {
            scratch->unk8[ring][j].vx = scratch->unk0.vx + (radius * rsin(arg0 + j * 256) >> 12);
            scratch->unk8[ring][j].vy = scratch->unk0.vy;
            scratch->unk8[ring][j].vz = scratch->unk0.vz + (radius * rcos(arg0 + j * 256) >> 12);
        }
        scratch->unk8[ring][j] = scratch->unk8[ring][0];
        radius = ring ^ 1;
        for (j = 0; j < D_801DF8CC_COLUMNS; j++) {
            prim = &D_801DF8CC[i - 1][j][D_801DCD20];
            gte_ldv3(&scratch->unk8[ring][j], &scratch->unk8[ring][j + 1], &scratch->unk8[radius][j]);
            gte_rtpt();
            *(u32 *)&prim->r0 = color;
            gte_stflg(&scratch->unk11C);
            if (!(scratch->unk11C & (FUNC_801A2890_SCRATCH_UNK11C_FLAG_20000 | FUNC_801A2890_SCRATCH_UNK11C_FLAG_40000))) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_ldv0(&scratch->unk8[radius][j + 1]);
                gte_rtps();
                gte_stsxy(&prim->x3);
                gte_avsz4();
                gte_stotz(&scratch->unk118);
                addPrim(&D_800FA5E8->ot[scratch->unk118 >> 2], prim);
            }
        }
    }
    func_800B36B8(sizeof(*scratch));
}

static void func_801A2C98(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    func_801A2C98_scratch *scratch;
    s32 i;
    s32 j;
    s32 t;
    s32 wave;
    s32 roll;
    s16 base; // the match needs 16 bits

    scratch = func_800B3698(sizeof(*scratch));
    for (i = D_801DF76C_COUNT - 1; i >= 0; i--) {
        // written as i * ONE, the compiler folds it with the division and it doesn't match
        t = (i << 12) / (D_801DF76C_COUNT - 1);
        if (i > 0) {
            roll = rand();
            base = D_801DF76C[i - 1].unk8.vx - 64;
            D_801DF76C[i].unk8.vx = base + roll % 128;
            roll = rand();
            base = D_801DF76C[i - 1].unk8.vy - 64;
            D_801DF76C[i].unk8.vy = base + roll % 128;
            roll = rand();
            base = D_801DF76C[i - 1].unk8.vz - 64;
            D_801DF76C[i].unk8.vz = base + roll % 128;
        } else {
            D_801DF76C[i].unk8.vx = D_801E48CC.vx;
            D_801DF76C[i].unk8.vy = D_801E48CC.vy;
            D_801DF76C[i].unk8.vz = D_801E48CC.vz;
            roll = rand();
            base = D_801E48D4.vx - 256;
            D_801E48D4.vx = base + roll % 512;
            roll = rand();
            base = D_801E48D4.vy - 256;
            D_801E48D4.vy = base + roll % 512;
            roll = rand();
            base = D_801E48D4.vz - 256;
            D_801E48D4.vz = base + roll % 512;
            D_801E48CC.vx += rsin(D_801E48D4.vx) * 512 >> 12;
            D_801E48CC.vy += rsin(D_801E48D4.vy) * 512 >> 12;
            D_801E48CC.vz += rsin(D_801E48D4.vz) * 512 >> 12;
        }
        scratch->unk0.vx = rsin(D_801DF76C[i].unk8.vx) * 288 >> 12;
        scratch->unk0.vy = rsin(D_801DF76C[i].unk8.vy) * 288 >> 12;
        scratch->unk0.vz = rsin(D_801DF76C[i].unk8.vz) * 288 >> 12;
        RotMatrixYXZ(&scratch->unk0, &scratch->unk8);
        scratch->unk0.vx = arg2 * ((t * 3072 >> 12) + 1024) >> 12;
        scratch->unk0.vy = 0;
        scratch->unk0.vz = 0;
        ApplyMatrixSV(&scratch->unk8, &scratch->unk0, &scratch->unk0);
        D_801DF76C[i].unk0.vx = scratch->unk0.vx;
        D_801DF76C[i].unk0.vy = (scratch->unk0.vy >> 4) - (arg0 * t >> 12);
        D_801DF76C[i].unk0.vz = scratch->unk0.vz;
        wave = rsin((arg4 * t >> 12) + arg5);
        for (j = 0; j < 1; j++) {
            wave = rsin(wave >> 2);
        }
        D_801DF76C[i].unk10 = arg1 * (ONE - ((ONE - arg3) * wave >> 12)) >> 12;
    }
    func_800B36B8(sizeof(*scratch));
}

static s32 func_801A3060(func_801A4EA4_arg0 *arg0) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    func_801A3060_scratch *scratch;
    u8 *prim; // reading D_801DCD1C into a local before the calls is needed for the match
    s32 frame;

    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrix(&rot, &matrix);
    matrix.t[0] = arg0->unk10.vx;
    matrix.t[1] = arg0->unk10.vy;
    matrix.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = ONE;
    ScaleMatrix(&matrix, &scale);
    scratch = func_800B3698(sizeof(*scratch));
    if (arg0->unk10.vy < D_801CBD38[arg0->unkE]) {
        scratch->unk0 = D_801CBCFC[arg0->unkE];
        scratch->unk18 = 0;
        scratch->unkD0.vx = D_801CBD74[arg0->unkE];
        scratch->unkD0.vy = 0;
        scratch->unkD0.vz = D_801CBDB0[arg0->unkE];
        scratch->unkE4.vx = arg0->unk1C;
        scratch->unkE4.vy = 0;
        scratch->unkE4.vz = arg0->unk20;
        CompMatrix(&D_800F02C8, &matrix, &scratch->unkF8);
        prim = D_801DCD1C;
        D_801DCD1C = func_801A1144(scratch, D_800FA5E8->ot, 2, prim);
    } else {
        matrix.t[1] = 0;
        CompMatrix(&D_800F02C8, &matrix, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        scratch->unk0 = D_801CBCFC[arg0->unkE];
        scratch->unk18 = 0;
        scratch->unkE4.vy = arg0->unk10.vy;
        prim = D_801DCD1C;
        D_801DCD1C = func_801A0774(scratch, D_800FA5E8->ot, 2, prim);
    }
    func_800B36B8(sizeof(*scratch));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unk10.vy < D_801CBD38[arg0->unkE]) {
        arg0->unk1C += arg0->unk1E;
        arg0->unk20 += arg0->unk22;
    }
    frame = arg0->unkC;
    if (frame >= 4) {
        frame -= 4;
        if (frame < 2) {
            arg0->unk10.vy += arg0->unk10.pad;
        } else {
            frame -= 2;
            if (frame < 50) {
                if (frame == 0) {
                    arg0->unk10.pad >>= 1;
                }
                arg0->unk10.vy += arg0->unk10.pad;
                arg0->unk10.pad += arg0->unk10.pad / 16;
                if (arg0->unk10.vy < -5000) {
                    return 2;
                }
                arg0->unk18 -= arg0->unk10.pad >> 2;
            }
        }
    }
    arg0->unkC++;
    return (arg0->unkC > 59) * 2;
}

static void func_801A3370(SVECTOR *arg0) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    RECT rect;
    s32 offsetX;
    s32 offsetY;
    func_801A3370_entry *entry;
    struct EffectAttachment *attach;
    func_800BB1B4_arg1 *scratch;
    s32 stepX;
    s32 stepZ;
    s32 centerX;
    s32 centerZ;

    rect.x = 640;
    rect.y = 256;
    rect.w = 256;
    rect.h = 256;
    stepX = 4288 / rect.w;
    stepZ = 4077 / rect.h;
    if (stepX % rect.w) {
        stepX++;
    }
    if (stepZ % rect.h) {
        stepZ++;
    }
    centerX = 120 / stepX;
    centerZ = 23 / stepZ;
    rot.vx = ONE / 4;
    rot.vy = 0;
    rot.vz = 0;
    matrix.t[0] = centerX - arg0->vx / stepX;
    matrix.t[1] = arg0->vz / stepZ - centerZ;
    matrix.t[2] = D_800FA500;
    RotMatrix(&rot, &matrix);
    scale.vx = ONE * ONE / (4288 * ONE / rect.w);
    scale.vy = 0;
    scale.vz = ONE * ONE / (4077 * ONE / rect.h);
    ScaleMatrix(&matrix, &scale);
    SetDrawEnv(&D_801CBE4C, &D_800FA508[D_800E3F78 ^ 1]);
    AddPrim(D_800FA5E8->ot, &D_801CBE4C);
    ReadGeomOffset(&offsetX, &offsetY);
    SetGeomOffset(rect.w / 2, rect.h / 2);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    scratch = func_800B3698(sizeof(*scratch));
    scratch->unk18 = 320;
    scratch->unk1A = 216;
    scratch->unk14 = 0;
    scratch->unk16 = 0;
    entry = (func_801A3370_entry *)D_800EF738;
    scratch->unk24 = entry[1].unk2;
    // The colour is copied as one word; storing it through unk1C.word doesn't match.
    *(s32 *)&scratch->unk1C.cv = *(s32 *)&entry[1].unk28;
    // D_800F085C is a byte cursor reused here as this pointer type.
    scratch->unk04 = (func_800BB368_out *)D_800F085C;
    scratch->unk10 = -1;
    scratch->unk20 = -1;
    if (entry[1].unk1_0) {
        attach = &entry[1].unk14;
        func_800BC420(attach);
        func_800BD1B4(attach, &matrix);
        // func_800BB1B4 takes and returns the primitive pointer as an s32.
        D_801DCD1C = (u8 *)func_800BB1B4(&entry[1].unk4, scratch, D_800FA5E8->ot, 16,
                                         (s32)D_801DCD1C);
    }
    func_800B36B8(sizeof(*scratch));
    SetGeomOffset(offsetX, offsetY);
    AddPrim(D_800FA5E8->ot, &D_801CBE34);
    SetDrawStp(&D_801CBEAC, 0);
    AddPrim(D_800FA5E8->ot, &D_801CBEAC);
    SetDrawArea(&D_801CBE8C, &rect);
    AddPrim(D_800FA5E8->ot, &D_801CBE8C);
    D_801CBEB8[0] = rect.x;
    D_801CBEB8[1] = rect.y;
    SetDrawOffset(&D_801CBE9C, D_801CBEB8);
    AddPrim(D_800FA5E8->ot, &D_801CBE9C);
}

static s32 func_801A382C(func_801A4EA4_arg0 *arg0) {
    func_801A140C_arg0 *scratch;
    s32 frame;

    D_800EF738[1].unk001_1 = 0;
    if (arg0->unkC < 68) {
        scratch = func_800B3698(sizeof(*scratch));
        scratch->unk30 = D_801CAA3C;
        scratch->unkB8 = arg0->unk10;
        frame = arg0->unkC;
        if (frame >= 64) {
            frame -= 64;
            scratch->unk3C = ONE - frame * 1024;
        } else {
            scratch->unk3C = ONE;
        }
        func_801A2468(scratch);
        func_800B36B8(sizeof(*scratch));
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC > 68) {
        D_800EF738[1].unk001_1 = 1;
        return 2;
    }
    return 0;
}

static s32 func_801A3944(func_801A4EA4_arg0 *arg0) {
    MATRIX matrix;
    s32 frame;
    s32 t;
    s32 height;
    s32 radius;
    s32 sway;
    s32 level; // also holds the second argument of func_801A2890, which the match needs
    s32 phaseRange;
    s32 phase;
    s32 age;

    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        frame = arg0->unkC;
        if (frame < 40) {
            t = frame * ONE / 40;
            height = (t * 4920 >> 12) + 80;
            radius = (t * 1500 >> 12) + 1500;
            sway = (t * 900 >> 12) + 100;
            level = (t * -0x280 >> 12) + 0x900;
            phaseRange = 0x800;
            phase = (t * -0xD00 >> 12) + 0xD00;
        } else {
            frame -= 40;
            if (frame < 18) {
                height = 5000;
                radius = 3000;
                sway = 1000;
                level = 0x680;
                phaseRange = 0x800;
                phase = 0;
            } else {
                frame -= 18;
                if (frame < 18) { // always true: the task ends once unkC passes 75
                    t = frame * ONE / 18;
                    height = (t * 4000 >> 12) + 5000;
                    radius = (t * -2600 >> 12) + 3000;
                    sway = (t * -200 >> 12) + 1000;
                    level = (t * -0x680 >> 12) + 0x680;
                    phaseRange = (t * -0x300 >> 12) + 0x800;
                    phase = t * 0x300 >> 12;
                }
            }
        }
        func_801A2C98(height, radius, sway, level, phaseRange, phase);
    }
    D_801CBDEC.t[0] = arg0->unk10.vx;
    D_801CBDEC.t[1] = arg0->unk10.vy;
    D_801CBDEC.t[2] = arg0->unk10.vz;
    CompMatrix(&D_800F02C8, &D_801CBDEC, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    age = arg0->unkC;
    if (age < 16) {
        level = age * 8;
    } else if (age < 68) {
        level = 128;
    } else {
        level = 128 - (age - 68) * 16;
    }
    func_801A2890(arg0->unkC * 100, level);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC > 75) * 2;
}

static s32 func_801A3BF0(func_801A4EA4_arg0 *arg0) {
    SVECTOR unused; // the original's stack frame has room for it
    BattleSpritePrim *prim;
    s32 i;
    s32 j;
    s32 count;
    s32 angle;
    s32 radius;
    s16 scale; // the match needs unk4 read as 16 bits for this argument

    prim = func_800B3698(sizeof(*prim));
    prim->anim = &D_801C5E58;
    prim->flags = 0;
    for (i = 0; i < D_801DCD2C_COUNT; i++) {
        if (D_801DCD2C[i].unk0 >= 0) {
            prim->frame = D_801DCD2C[i].unk0;
            scale = D_801DCD2C[i].unk4;
            func_800C96E4(&D_801DCD2C[i].unk8, scale, -(D_801DCD2C[i].unk4 >> 3));
            D_801DCD1C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801DCD1C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801DCD2C[i].unk0++;
                if (D_801DCD2C[i].unk0 < 16) {
                    D_801DCD2C[i].unk4 -= 32;
                    D_801DCD2C[i].unk8.vy += D_801DCD2C[i].unk8.pad;
                    D_801DCD2C[i].unk8.pad += D_801DCD2C[i].unk8.pad >> 3;
                } else {
                    D_801DCD2C[i].unk0 = -1;
                }
            }
        }
    }
    func_800B36B8(sizeof(*prim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC > 0 && arg0->unkC <= 50) {
        if (arg0->unkC < 25) {
            count = 3;
        } else if (arg0->unkC < 38) {
            count = 2;
        } else {
            count = 1;
        }
        for (i = 0; i < count; i++) {
            for (j = 0; j < D_801DCD2C_COUNT; j++) {
                if (D_801DCD2C[j].unk0 < 0) {
                    break;
                }
            }
            if (j >= D_801DCD2C_COUNT) {
                break;
            }
            D_801DCD2C[j].unk0 = 0;
            D_801DCD2C[j].unk4 = rand() % 6144 + 2304;
            angle = rand() % ONE;
            radius = rand() % 1100 + 1900;
            D_801DCD2C[j].unk8.vx = arg0->unk10.vx + (rcos(angle) * radius >> 12);
            D_801DCD2C[j].unk8.vy = -(rand() % 140 + 40);
            D_801DCD2C[j].unk8.vz = arg0->unk10.vz + (rsin(angle) * radius >> 12);
            D_801DCD2C[j].unk8.pad = -(rand() % 50 + 20);
        }
    }
    arg0->unkC++;
    return (arg0->unkC > 69) * 2;
}

static s32 func_801A3F80(func_801A4EA4_arg0 *arg0) {
    SVECTOR unused; // the original's stack frame has room for it
    BattleSpritePrim *prim;
    func_801A3F80_entry *entries;
    SVECTOR *sprites;
    s32 i;
    s32 angle;
    s32 radius;
    s16 scale;

    prim = func_800B3698(sizeof(*prim));
    prim->anim = &D_801C5E58;
    prim->flags = 0;
    entries = (func_801A3F80_entry *)D_801DD0EC;
    sprites = D_801DD86C;
    entries += arg0->unkE;
    sprites += arg0->unkE;
    for (i = 0; i < FUNC_801A3F80_COUNT; i++) {
        if (sprites[i].pad >= 0) {
            prim->frame = sprites[i].pad;
            scale = sprites[i].vx;
            func_800C96E4(&entries[i].unk0, scale, -(scale >> 3));
            D_801DCD1C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801DCD1C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                sprites[i].pad++;
                if (sprites[i].pad < 16) {
                    entries[i].unk0.vx += entries[i].unk8.vx;
                    entries[i].unk0.vz += entries[i].unk8.vz;
                    entries[i].unk8.vx -= entries[i].unk8.vx >> 4;
                    entries[i].unk8.vz -= entries[i].unk8.vz >> 4;
                } else {
                    sprites[i].pad = -1;
                }
            }
        }
    }
    func_800B36B8(sizeof(*prim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        for (i = 0; i < FUNC_801A3F80_COUNT; i++) {
            sprites[i].pad = 0;
            sprites[i].vx = rand() % 6144 + 2304;
            entries[i].unk0.vx = arg0->unk10.vx;
            entries[i].unk0.vy = 0;
            entries[i].unk0.vz = arg0->unk10.vz;
            angle = rand() % ONE;
            radius = rand() % 160 + 90;
            entries[i].unk8.vx = rcos(angle) * radius >> 12;
            entries[i].unk8.vz = rsin(angle) * radius >> 12;
        }
    }
    arg0->unkC++;
    return (arg0->unkC > 16) * 2;
}

static void func_801A4258(SVECTOR *arg0, SVECTOR *arg1) {
    s32 i;

    // Indexing arg0 and arg1 with i doesn't match, so they are stepped instead.
    for (i = 0; i < D_801DD86C_COUNT; i++, arg0++, arg1++) {
        D_801DD86C[i].vx = (arg1->vx - arg0->vx) / 12;
        D_801DD86C[i].vy = (arg1->vy - arg0->vy) / 12;
        D_801DD86C[i].vz = (arg1->vz - arg0->vz) / 12;
    }
}

static s32 func_801A4314(func_801A4EA4_arg0 *arg0) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    BattleEffectPrim *prim;
    s32 i;
    s32 frame;
    s32 buffer;
    SVECTOR *verts;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix(&rot, &matrix);
    matrix.t[0] = arg0->unk10.vx;
    matrix.t[1] = arg0->unk10.vy;
    matrix.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&D_800F02C8, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    prim = func_800B3698(sizeof(*prim));
    prim->dispatch = &D_801C6004.unk0;
    prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
    prim->depth = arg0->unkC * (ONE / 12);
    if (arg0->unkC < 12) {
        frame = arg0->unkC;
        verts = D_801C6004.unk8;
        buffer = arg0->unkE;
        // Indexing D_801C6004.unk8 with i doesn't match, so it is stepped instead.
        for (i = 0; i < D_801DD86C_COUNT; i++, verts++) {
            D_801DD0EC[buffer][i].vx = verts->vx + D_801DD86C[i].vx * frame;
            D_801DD0EC[buffer][i].vy = verts->vy + D_801DD86C[i].vy * frame;
            D_801DD0EC[buffer][i].vz = verts->vz + D_801DD86C[i].vz * frame;
        }
        prim->unk04 = (s32 *)D_801DD0EC[buffer];
        // Setting flags once after the if/else doesn't match.
        prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80 | BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    } else {
        prim->unk04 = (s32 *)D_801C6CF4;
        prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80 | BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    }
    // func_800CBC68 takes and returns the primitive pointer as an s32.
    D_801DCD1C = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801DCD1C);
    func_800B36B8(sizeof(*prim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC > 12) * 2;
}

static s32 func_801A4548(func_801A4EA4_arg0 *arg0) {
    SVECTOR rot;
    SVECTOR pos;
    MATRIX matrix;
    VECTOR unused; // the original's stack frame has room for it
    D_801DDC2C_Struct *entry;
    func_801A4EA4_arg0 *task;
    SVECTOR *verts;
    s32 i;
    s32 j;

    if (arg0->unkC == 0) {
        for (i = 0; i < D_800EF2D0_COUNT; i++) {
            D_801DDC2C[i].unk0 = 1;
        }
        D_801DDDB8 = D_801CBEBC->anims[arg0->unkE].unk010;
        for (i = 0; i < D_801DDDB8; i++) {
            // Using j here, instead of a variable of its own, is needed for the match.
            j = D_801DDD9C[i] = D_801CBEBC->anims[arg0->unkE].parts[i].half[0].unk0;
            D_801DDC2C[j].unk0 = 0;
            D_801DDC2C[j].unk4 = D_800EF2D0[j].flags & (BATTLE_SLOT_FLAG_UNK20 | BATTLE_SLOT_FLAG_UNK1000);
            D_801DDC2C[j].unk18 = D_800EF2D0[j].pos;
            D_801DDC2C[j].unk8 = D_801DDC2C[j].unk18;
            D_801DDC2C[j].unk20 = ((func_801A4548_slot *)D_800EF2D0)[j].unkC;
            D_801DDC2C[j].unk10 = D_801DDC2C[j].unk20;
            D_801DDC2C[j].unk18.vx -= arg0->unk10.vx;
            D_801DDC2C[j].unk18.vz -= arg0->unk10.vz;
            D_801DDC2C[j].unk18.pad = -(rand() % 110 + 60);
            D_801DDC2C[j].unk20.pad = rand() % 40 + 15;
            D_801DDC2C[j].unk28 = 0;
            D_801DDC2C[j].unk2C = rand() % 60 + 20;
            func_800B3960(&D_800EF2D0[j], 0xF0, ONE, &pos);
            D_801DDC2C[j].unk30 = pos.vy;
            D_800EF2D0[j].flags |= BATTLE_SLOT_FLAG_UNK1000;
        }
    }
    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (D_801DDC2C[i].unk0 == 0) {
            entry = &D_801DDC2C[i];
            if (arg0->unkC < 72) {
                rot.vx = 0;
                rot.vy = entry->unk28;
                rot.vz = 0;
                RotMatrix(&rot, &matrix);
                ApplyMatrixSV(&matrix, &entry->unk18, &pos);
                pos.vx += arg0->unk10.vx;
                pos.vy = entry->unk18.vy;
                pos.vz += arg0->unk10.vz;
                pos.pad = entry->unk8.pad;
                D_800EF2D0[i].pos = pos;
                D_800EF2D0[i].facing = entry->unk20.vy;
            } else if (arg0->unkC < 82) {
                D_800EF2D0[i].pos.vx = entry->unk8.vx;
                D_800EF2D0[i].pos.vy = entry->unk18.vy;
                D_800EF2D0[i].pos.vz = entry->unk8.vz;
                D_800EF2D0[i].pos.vy += entry->unk30;
                D_800EF2D0[i].unkC = entry->unk10.vx;
                D_800EF2D0[i].facing = entry->unk10.vy;
                D_800EF2D0[i].unk10 = entry->unk10.vz + ONE / 2;
            } else {
                D_800EF2D0[i].pos = entry->unk8;
                ((func_801A4548_slot *)D_800EF2D0)[i].unkC = entry->unk10;
            }
        }
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (D_801DDC2C[i].unk0 == 0) {
            entry = &D_801DDC2C[i];
            if (arg0->unkC < 72) {
                if (arg0->unkC >= 26 && entry->unk18.vy > -12000) {
                    entry->unk18.vy += entry->unk18.pad;
                    entry->unk18.pad += entry->unk18.pad >> 5;
                }
                entry->unk20.vy += entry->unk20.pad;
                entry->unk20.pad += entry->unk20.pad >> 6;
                entry->unk28 += entry->unk2C;
                entry->unk2C += entry->unk2C >> 5;
                if (entry->unk18.vy < -200) {
                    D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK20;
                }
            } else if (arg0->unkC == 72) {
                entry->unk18.pad = -(entry->unk18.vy / 8);
                entry->unk18.vx = entry->unk8.vx;
                entry->unk18.vy += entry->unk18.pad;
                entry->unk18.vz = entry->unk8.vz;
            } else if (arg0->unkC >= 73 && arg0->unkC < 80) {
                entry->unk18.vy += entry->unk18.pad;
            } else if (arg0->unkC == 80) {
                task = func_800B2A84(&D_801CCD0C, func_801A3F80);
                task->unkC = 0;
                task->unkE = arg0->unk18;
                arg0->unk18 += 20;
                task->unk10 = entry->unk18;
                verts = D_801DD86C; // indexing D_801DD86C directly doesn't match
                for (j = task->unkE; j < arg0->unk18; j++) {
                    verts[j].pad = -1;
                }
                func_800C4784(D_801CBC9C, 0x8000, &entry->unk18);
            } else {
                D_800F02C0.unk2 += arg0->unkC & 1 ? -12 : 12;
            }
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 84) {
        return 0;
    }
    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (D_801DDC2C[i].unk0 == 0) {
            D_800EF2D0[i].flags &= ~(BATTLE_SLOT_FLAG_UNK20 | BATTLE_SLOT_FLAG_UNK1000);
            D_800EF2D0[i].flags |= D_801DDC2C[i].unk4;
        }
    }
    return 2;
}

static s32 func_801A4CB4(func_801A5440_arg0 *arg0) {
    if (arg0->unkC == 0) {
        arg0->unkE = 0;
        func_800B2FF8(D_801A5838, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return arg0->unkE != 0 ? 2 : 0;
}

static void func_801A4D10(SubEntry *arg0, s32 arg1, SVECTOR *arg2) {
    SVECTOR sum;
    SVECTOR pos;
    s32 i;

    sum.vx = sum.vy = sum.vz = 0;
    for (i = 0; i < arg1; i++) {
        func_800C6DEC(&D_800EF2D0[arg0[i].half[0].unk0], &pos);
        sum.vx += pos.vx;
        sum.vy += pos.vy;
        sum.vz += pos.vz;
    }
    sum.vx /= arg1;
    sum.vy /= arg1;
    sum.vz /= arg1;
    *arg2 = sum;
}

static s32 func_801A4EA4(func_801A4EA4_arg0 *arg0) {
    SVECTOR pos;
    func_801A4EA4_arg0 *task;
    func_801A4EA4_arg0 *nextTask;
    func_801A5440_arg0 *root;
    func_801A140C_arg0 *scratch;
    s32 i;
    s32 offset;
    s32 next;
    s16 frame;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_801A4D10(D_801CBEBC->anims[arg0->unkE].parts, D_801CBEBC->anims[arg0->unkE].unk010, &arg0->unk10);
        arg0->unk10.vy = 0;
        arg0->unk22 = 0;
        func_801A3370(&arg0->unk10);
        scratch = func_800B3698(sizeof(*scratch));
        scratch->unk30 = D_801CAA3C;
        func_801A140C(scratch);
        func_800B36B8(sizeof(*scratch));
        func_801A2520();
    }
    if (arg0->unkC == 18) {
        for (i = 0; i < 15; i++) {
            task = func_800B2A84(&D_801CCD0C, func_801A3060);
            task->unkC = 0;
            task->unkE = i;
            task->unk10 = arg0->unk10;
            offset = rand() % 140 + 50;
            task->unk10.pad = -(i + offset);
            task->unk18 = 0;
            task->unk1A = rand() % 10 + 5;
            task->unk1C = 0;
            task->unk1E = rand() % 40 + 20;
            task->unk20 = 0;
            task->unk22 = rand() % 60 + 30;
            if (task->unk1A & FUNC_801A4EA4_ARG0_UNK1A_FLAG_1) {
                task->unk22 = -task->unk22;
            }
        }
        task = func_800B2A84(&D_801CCD0C, func_801A382C);
        task->unkC = 0;
        task->unk10 = arg0->unk10;
    }
    if (arg0->unkC == 1) {
        task = func_800B2A84(&D_801CCD0C, func_801A3944);
        task->unkC = 0;
        task->unk10 = arg0->unk10;
        func_801A4258(D_801C6004.unk8, D_801C6CF4);
    }
    if (arg0->unkC == 1) {
        task = func_800B2A84(&D_801CCD0C, func_801A3BF0);
        task->unkC = 0;
        task->unk10 = arg0->unk10;
        for (i = 0; i < D_801DCD2C_COUNT; i++) {
            D_801DCD2C[i].unk0 = -1;
        }
    }
    if (arg0->unkC >= 2 && arg0->unkC <= 70 && arg0->unkC % 12 == 2) {
        arg0->unk22 ^= 1;
        task = func_800B2A84(&D_801CCD0C, func_801A4314);
        task->unkC = 0;
        task->unkE = arg0->unk22;
        task->unk10 = arg0->unk10;
        task->unk1C = 0x3000;
    }
    if (arg0->unkC == 1) {
        task = func_800B2A84(&D_801CCD0C, func_801A4548);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk10 = arg0->unk10;
        task->unk18 = 0;
    }
    if (arg0->unkE == D_801CBEBC->anims->unk011 && arg0->unkC == 78) {
        root = func_800B2A84(&D_801CBEEC, func_801A4CB4);
        root->unkC = 0;
    }
    if (arg0->unkC == 82) {
        func_800C00D8(D_801CBEBC->anims[arg0->unkE].parts, D_801CBEBC->anims[arg0->unkE].unk010);
    }
    if (arg0->unkC == 83) {
        next = arg0->unkE + 1;
        if (next <= D_801CBEBC->anims->unk011) {
            nextTask = func_800B2A84(&D_801CCD0C, func_801A4EA4);
            nextTask->unkC = 0;
            nextTask->unkE = next;
        }
    }
    if (arg0->unkC == 1) {
        func_801A4D10(D_801CBEBC->anims[arg0->unkE].parts, D_801CBEBC->anims[arg0->unkE].unk010, &pos);
        func_800C4784(D_801CBB10, 0, &pos);
    }
    frame = arg0->unkC + 1;
    arg0->unkC = frame;
    return (frame > 88) * 2;
}

static s32 func_801A5440(func_801A5440_arg0 *arg0) {
    s32 done;

    D_801DCD20 = arg0->unkC & FUNC_801A5440_ARG0_UNKC_FLAG_1;
    D_801DCD1C = D_801DCD20 ? D_801CCD1C[1] : D_801CCD1C[0];
    done = func_800B2B68(&D_801CCD0C) == 0 ? 2 : 0;
    arg0->unkC++;
    return done;
}
