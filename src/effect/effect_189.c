/**
 * @file effect_189.c
 * @brief Wall
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "psxsdk/libc.h"
#include "effect/effect_189.h"
#include "effect/gte_func_801A00DC.h"
#include "effect/gte_func_801A0774.h"
#include "effect/lib/emit_mode.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libcd.h"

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
} func_801A2F78_packet;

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
} func_801A2C50_packet;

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
} func_801A2174_packet;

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
} func_801A1E8C_packet;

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

typedef struct {
    /** 0x00 */ BattleEffectPrim unk0;
    /** 0x58 */ u32 unk58;
    /** 0x5C */ u32 unk5C;
} func_801A3B64_arg0;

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
} func_801A49D0_packet;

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
} func_801A4FD0_packet;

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
} func_801A5518_packet;

#define D_801B79C8_COUNT 2
#define D_801B79F8_COUNT 100
#define D_801D4828_COUNT 150
#define D_801D5638_COUNT 100
typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
} D_801B79C8_Node; /* 0x10 */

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
} D_801B79F8_Node; /* 0x24 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801D4828_Entry; /* 0x18 */

#define D_801D4828_UNK0_FLAG_1 0x1

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ MATRIX unk28;
    /** 0x48 */ VECTOR unk48;
    /** 0x58 */ u8 pad58[0x88 - 0x58];
} func_801A4BBC_work;

/**
 * An entry of D_800EF738 (BattleTint) as the model drawn from it. BattleTint can't hold these
 * fields: battle.h has no EffectMesh, and func_800B650C doesn't match with an EffectAttachment in it.
 **/
typedef struct {
    /** 0x00 */ u32 unk0 : 8;
    /** 0x01 */ u32 unk1_0 : 1;
    /** 0x01 */ u32 unk1_1 : 1;
    /** 0x01 */ u32 unk1_2 : 6;
    /** 0x02 */ u32 unk2 : 16;
    /** 0x04 */ EffectMesh unk4;
    /** 0x14 */ struct EffectAttachment unk14;
    /** 0x28 */ CVECTOR unk28;
} func_801A3D94_entry; /* 0x2C */

#define FUNC_801A3D94_ENTRIES ((func_801A3D94_entry *)D_800EF738)
#define FUNC_801A3D94_ATTACHMENT(i) (&FUNC_801A3D94_ENTRIES[i].unk14)

extern BattleSpriteAnim D_801B5934;
extern s32 D_801B5AE0[];
extern s32 D_801B5D98[];
extern s32 D_801B5E50[];
extern u8 D_801B7680[];
extern POLY_F4 D_801B7940;
extern DR_ENV D_801B7958;
extern DR_AREA D_801B7998;
extern DR_OFFSET D_801B79A8;
extern u16 D_801B79B4[2];

extern EffectAnimSet *D_801B79B8;
extern s32 D_801B79BC;
extern s32 D_801B79C0;
extern D_801B79C8_Node D_801B79C8[D_801B79C8_COUNT];
extern D_801B79F8_Node D_801B79F8[D_801B79F8_COUNT];
extern D_801D4828_Entry D_801D4828[D_801D4828_COUNT];
extern D_801D4828_Entry D_801D5638[D_801D5638_COUNT];
extern u8 D_801A563C[];
extern u8 D_801A5714[];

func_801A36C4_prim *func_801A36FC(func_801A3B64_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);

func_801A36C4_prim *func_801A3320(func_801A3B64_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);

func_801A36C4_prim *func_801A2F78(func_801A3B64_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);

func_801A36C4_prim *func_801A2C50(func_801A3B64_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);

func_801A36C4_prim *func_801A2850(func_801A3B64_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);

func_801A36C4_prim *func_801A24B4(func_801A3B64_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);

func_801A36C4_prim *func_801A2174(func_801A3B64_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);

func_801A36C4_prim *func_801A1E8C(func_801A3B64_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);

static void func_801A0114(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2);

extern MATRIX *D_801D6448;

#define D_801B7860_COUNT 56

extern s32 D_801B7860[D_801B7860_COUNT];

#define D_801B8818_SIZE 0xE000

extern u8 D_801B8818[2][D_801B8818_SIZE];
extern u8 *D_801D4818;
extern func_800B2A84_List D_801B8808;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_801A1DE8_arg0_unk58;

#define FUNC_801A1DE8_ARG0_UNK24_FLAG_2000 0x2000
#define FUNC_801A1DE8_ARG0_UNK2C_FLAG_1 0x1
#define FUNC_801A1DE8_ARG0_UNK2C_FLAG_2 0x2
#define FUNC_801A1DE8_ARG0_UNK2C_FLAG_4 0x4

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
    /** 0x58 */ func_801A1DE8_arg0_unk58 unk58[6];
    /** 0xB8 */ SVECTOR unkB8;
    /** 0xC0 */ u8 padC0[0xC8 - 0xC0];
    /** 0xC8 */ union {
        func_801A1DE8_arg0_unk58 *ptrs[D_801B7860_COUNT];
        MATRIX mtx;
    } unkC8;
} func_801A1DE8_arg0;

typedef struct {
    /** 0x00 */ struct EffectAttachment unk0;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801A1C38_unk078;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801B79E8_Node;

extern func_800B2A84_List D_801B79E8;

static void func_801A0300(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3);
static void func_801A04AC(func_801A1DE8_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3, SVECTOR *arg4);
static void func_801A05EC(func_801A1DE8_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3);
static void func_801A0700(func_801A1DE8_arg0 *arg0);
static void func_801A07F0(func_801A1DE8_arg0 *arg0);
static void func_801A093C(func_801A1DE8_arg0 *arg0);
static POLY_FT3 *func_801A10C4(func_801A1DE8_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3);
static void func_801A1C38(func_801A1DE8_arg0 *arg0, BattleEffectSlot *arg1);
static void func_801A1DE8(func_801A1DE8_arg0 *arg0, BattleEffectSlot *arg1, MATRIX *arg2);
static s32 func_801A5530(D_801B79E8_Node *arg0);
static s32 func_801A5588(D_801B79E8_Node *arg0);
s32 func_801A197C(EffectMesh *arg0, func_801A1DE8_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4);

static void func_801A0BFC(func_801A1DE8_arg0 *arg0);
POLY_FT3 *func_801A11E4(func_801A1DE8_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3);

static void func_801A3D94(SVECTOR *arg0);

static s32 func_801A4348(D_801B79F8_Node *arg0);

static s32 func_801A4618(D_801B79F8_Node *arg0);

static s32 func_801A47CC(D_801B79F8_Node *arg0);

static s32 func_801A4BBC(D_801B79F8_Node *arg0);

static s32 func_801A512C(D_801B79F8_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801B79C8_Node *root;
    D_801B79F8_Node *task;
    s32 i;

    D_801B79B8 = arg0;
    D_801B79BC = arg0->anims->parts->half[0].unk0;
    D_801B79C0 = arg0->slot;
    func_800B2A00(&D_801B79E8, D_801B79C8, sizeof(D_801B79C8_Node), D_801B79C8_COUNT);
    root = func_800B2A84(&D_801B79E8, func_801A5588);
    root->unkC = 0;
    func_800B2A00(&D_801B8808, D_801B79F8, sizeof(D_801B79F8_Node), D_801B79F8_COUNT);
    task = func_800B2A84(&D_801B8808, func_801A512C);
    task->unkC = 0;
    for (i = 0; i < D_801D4828_COUNT; i++) {
        D_801D4828[i].unk0 = 0;
    }
    for (i = 0; i < D_801D5638_COUNT; i++) {
        D_801D5638[i].unk0 = 0;
    }
    func_800C3BE0(D_801A563C);
    func_800BB084(D_801A5714);
    return &D_801B79E8;
}

static void func_801A0114(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2) {
    arg2->vx = arg0->vy * arg1->vz - arg1->vy * arg0->vz;
    arg2->vy = arg1->vx * arg0->vz - arg0->vx * arg1->vz;
    arg2->vz = arg0->vx * arg1->vy - arg1->vx * arg0->vy;
}

static void func_801A01A8(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
    SVECTOR edge1;
    SVECTOR edge2;

    edge1.vx = arg1->vx - arg0->vx;
    edge1.vy = arg1->vy - arg0->vy;
    edge1.vz = arg1->vz - arg0->vz;
    edge2.vx = arg2->vx - arg0->vx;
    edge2.vy = arg2->vy - arg0->vy;
    edge2.vz = arg2->vz - arg0->vz;
    func_801A0114(&edge1, &edge2, arg3);
    VectorNormalSS(arg3, arg3);
    arg3->pad = -((arg3->vx * arg0->vx + arg3->vy * arg0->vy + arg3->vz * arg0->vz) >> 12);
}

static void func_801A02AC(SVECTOR *arg0, SVECTOR *arg1) {
    arg1->pad = -((arg1->vx * arg0->vx + arg1->vy * arg0->vy + arg1->vz * arg0->vz) >> 12);
}

static void func_801A0300(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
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

static void func_801A04AC(func_801A1DE8_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3, SVECTOR *arg4) {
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

static void func_801A05EC(func_801A1DE8_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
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

static void func_801A0700(func_801A1DE8_arg0 *arg0) {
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

static void func_801A07F0(func_801A1DE8_arg0 *arg0) {
    s32 base;

    if (arg0->unk58[3].unk8 != 0) {
        func_801A0300(&arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unkB8, &arg0->unk58[3].unk0);
    }
    if (arg0->unk58[4].unk8 != 0) {
        func_801A0300(&arg0->unk58[1].unk0, &arg0->unk58[2].unk0, &arg0->unkB8, &arg0->unk58[4].unk0);
    }
    if (arg0->unk58[5].unk8 != 0) {
        func_801A0300(&arg0->unk58[2].unk0, &arg0->unk58[0].unk0, &arg0->unkB8, &arg0->unk58[5].unk0);
    }
    base = arg0->unk2C * 8;
    switch (arg0->unk2C) {
    case 1:
    case 2:
    case 4:
        if (arg0->unkC8.ptrs[base + 3]->unkC > 0) {
            func_801A05EC(arg0, &arg0->unkC8.ptrs[base]->unk0, &arg0->unkC8.ptrs[base + 1]->unk0, &arg0->unkC8.ptrs[base + 2]->unk0);
        } else {
            func_801A05EC(arg0, &arg0->unkC8.ptrs[base + 4]->unk0, &arg0->unkC8.ptrs[base + 5]->unk0, &arg0->unkC8.ptrs[base + 6]->unk0);
        }
        break;
    case 3:
    case 5:
    case 6:
        if (arg0->unkC8.ptrs[base + 3]->unkC > 0) {
            func_801A05EC(arg0, &arg0->unkC8.ptrs[base]->unk0, &arg0->unkC8.ptrs[base + 1]->unk0, &arg0->unkC8.ptrs[base + 2]->unk0);
        } else {
            func_801A04AC(arg0, &arg0->unkC8.ptrs[base + 4]->unk0, &arg0->unkC8.ptrs[base + 5]->unk0, &arg0->unkC8.ptrs[base + 6]->unk0, &arg0->unkC8.ptrs[base + 7]->unk0);
        }
        break;
    }
}

static void func_801A093C(func_801A1DE8_arg0 *arg0) {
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
                arg0->unk58[3].unk8 = FUNC_801A1DE8_ARG0_UNK2C_FLAG_1;
            }
            if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
                arg0->unk58[4].unk8 = FUNC_801A1DE8_ARG0_UNK2C_FLAG_2;
            }
            if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
                arg0->unk58[5].unk8 = FUNC_801A1DE8_ARG0_UNK2C_FLAG_4;
            }
            arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
            if (arg0->unk2C != 0) {
                func_801A07F0(arg0);
            } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
                func_801A05EC(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
            }
        }
    }
    arg0->unk28 = (s32 *)rec;
}

static void func_801A0BFC(func_801A1DE8_arg0 *arg0) {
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
                arg0->unk58[3].unk8 = FUNC_801A1DE8_ARG0_UNK2C_FLAG_1;
            }
            if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
                arg0->unk58[4].unk8 = FUNC_801A1DE8_ARG0_UNK2C_FLAG_2;
            }
            if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
                arg0->unk58[5].unk8 = FUNC_801A1DE8_ARG0_UNK2C_FLAG_4;
            }
            arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
            if (arg0->unk2C != 0) {
                func_801A07F0(arg0);
            } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
                func_801A05EC(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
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
                arg0->unk58[3].unk8 = FUNC_801A1DE8_ARG0_UNK2C_FLAG_1;
            }
            if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
                arg0->unk58[4].unk8 = FUNC_801A1DE8_ARG0_UNK2C_FLAG_2;
            }
            if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
                arg0->unk58[5].unk8 = FUNC_801A1DE8_ARG0_UNK2C_FLAG_4;
            }
            arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
            if (arg0->unk2C != 0) {
                func_801A07F0(arg0);
            } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
                func_801A05EC(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
            }
        }
    }
    arg0->unk28 = (s32 *)rec;
}

static POLY_FT3 *func_801A10C4(func_801A1DE8_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3) {
    func_801A1DE8_arg0_unk58 *base;
    s32 i;

    if (!(arg0->unk24 & FUNC_801A1DE8_ARG0_UNK24_FLAG_2000)) {
        arg0->unk20 = arg0->unk1C + 2;
    }
    arg0->unk28 = (s32 *)((u8 *)arg0->unk1C + arg0->unk1C[0]); // unk1C[0] is an offset in bytes
    gte_func_801A0774(&arg0->unkB8);
    base = arg0->unk58;
    for (i = 0; i < D_801B7860_COUNT; i++) {
        arg0->unkC8.ptrs[i] = &base[D_801B7860[i]];
    }
    arg0->unk3C = arg1;
    arg0->unk40 = arg2;
    arg0->unk44 = arg3;
    arg0->unk28 += 2;
    if (*arg0->unk28 != 0) {
        func_801A093C(arg0);
    } else {
        arg0->unk28++;
    }
    if (*arg0->unk28 != 0) {
        func_801A0BFC(arg0);
    } else {
        arg0->unk28++;
    }
    return arg0->unk44;
}

POLY_FT3 *func_801A11E4(func_801A1DE8_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3) {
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
            arg0->unk58[3].unk8 = FUNC_801A1DE8_ARG0_UNK2C_FLAG_1;
        }
        if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
            arg0->unk58[4].unk8 = FUNC_801A1DE8_ARG0_UNK2C_FLAG_2;
        }
        if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
            arg0->unk58[5].unk8 = FUNC_801A1DE8_ARG0_UNK2C_FLAG_4;
        }
        arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
        if (arg0->unk2C != 0) {
            func_801A07F0(arg0);
        } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
            func_801A05EC(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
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
            arg0->unk58[3].unk8 = FUNC_801A1DE8_ARG0_UNK2C_FLAG_1;
        }
        if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
            arg0->unk58[4].unk8 = FUNC_801A1DE8_ARG0_UNK2C_FLAG_2;
        }
        if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
            arg0->unk58[5].unk8 = FUNC_801A1DE8_ARG0_UNK2C_FLAG_4;
        }
        arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
        if (arg0->unk2C != 0) {
            func_801A07F0(arg0);
        } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
            func_801A05EC(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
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
            arg0->unk58[3].unk8 = FUNC_801A1DE8_ARG0_UNK2C_FLAG_1;
        }
        if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
            arg0->unk58[4].unk8 = FUNC_801A1DE8_ARG0_UNK2C_FLAG_2;
        }
        if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
            arg0->unk58[5].unk8 = FUNC_801A1DE8_ARG0_UNK2C_FLAG_4;
        }
        arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
        if (arg0->unk2C != 0) {
            func_801A07F0(arg0);
        } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
            func_801A05EC(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
        }
    }
    return arg0->unk44;
}

#ifdef NON_MATCHING
s32 func_801A197C(EffectMesh *arg0, func_801A1DE8_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4) {
    EffectJoint *joints;
    MATRIX *mtx;
    SVECTOR *out;
    SVECTOR next;
    u32 *offsets;
    s16 *cursor;
    s32 partCount;
    s32 jointCount;
    s32 vertCount;
    s32 i;
    s32 j;
    s32 k;

    gte_func_801A0774(&arg1->unkB8);
    for (i = 0; i < D_801B7860_COUNT; i++) {
        arg1->unkC8.ptrs[i] = &arg1->unk58[D_801B7860[i]];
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
                // Like the original, it reads the next vertex's x and y before it stores this one.
                next.vx = cursor[0];
                next.vy = cursor[1];
                next.vz = cursor[2];
                for (k = 0; k < vertCount; k++) {
                    gte_ldv0(&next);
                    gte_rt();
                    cursor += 3;
                    next.vx = cursor[0];
                    next.vy = cursor[1];
                    gte_stsv(out);
                    next.vz = cursor[2];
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
            gte_SetRotMatrix(D_801D6448);
            gte_SetTransMatrix(D_801D6448);
            // The packet pointer is passed around as a word.
            arg4 = (s32)func_801A11E4(arg1, arg2, arg3, (POLY_FT3 *)arg4);
        }
    }
    return arg4;
}
#else
INCLUDE_ASM("asm/ovl/effect_189/nonmatchings/effect_189", func_801A197C);
#endif

static void func_801A1C38(func_801A1DE8_arg0 *arg0, BattleEffectSlot *arg1) {
    struct EffectAttachment *attach = &arg1->unk060;
    MATRIX *mtx = &arg0->unkC8.mtx;

    if (!(arg1->flags & BATTLE_SLOT_FLAG_UNK20)) {
        D_800FA5F0 = func_800BC060(arg1, D_800FA5E8->unk4064, 16, D_800FA5F0);
    }
    *mtx = arg1->mtx;
    D_801D6448 = &D_800F02C8;
    func_800BD1B4(attach, mtx);
    // D_800F085C is a byte cursor reused here as this pointer type.
    arg0->unk4 = (SVECTOR *)D_800F085C;
    // Written as one word: the match needs the cast, or gcc loads D_800FA5F0 too early.
    *(s32 *)&arg0->unk10 = arg1->unk028.word;
    arg0->unk14 = arg1->unk07C;
    D_800FA5F0 = func_801A197C(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800BC420(attach);
    if (arg1->unk078 != NULL && !(arg1->flags & BATTLE_SLOT_FLAG_UNK200)) {
        attach = arg1->unk078;
        arg0->unk14 = -1;
        // A bug in the original: func_801A197C has already overwritten this matrix with pointers.
        CompMatrix(mtx, &((func_801A1C38_unk078 *)arg1->unk078)->unk24, mtx);
        func_800BD1B4(attach, mtx);
        D_800FA5F0 = func_801A197C(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
        func_800BC420(attach);
    }
}

static void func_801A1DE8(func_801A1DE8_arg0 *arg0, BattleEffectSlot *arg1, MATRIX *arg2) {
    struct EffectAttachment *attach = &arg1->unk060;

    func_800BD1B4(attach, &arg1->mtx);
    // Written as one word: the match needs the cast, or gcc loads D_800FA5F0 too early.
    *(s32 *)&arg0->unk10 = arg1->unk028.word;
    arg0->unk18 = 0;
    D_801D6448 = arg2;
    arg0->unk14 = arg1->unk07C;
    D_800FA5F0 = func_801A197C(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800BC420(attach);
}

func_801A36C4_prim *func_801A1E8C(func_801A3B64_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3) {
    EffectEmitTri *tri;
    func_801A1E8C_packet *prim;
    s32 *cursor;
    s32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk0.unk20;
    verts = arg0->unk0.unk04;
    prim = (func_801A1E8C_packet *)arg3;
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

func_801A36C4_prim *func_801A2174(func_801A3B64_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3) {
    EffectEmitQuad *quad;
    func_801A2174_packet *prim;
    s32 *cursor;
    s32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk0.unk20;
    verts = arg0->unk0.unk04;
    prim = (func_801A2174_packet *)arg3;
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

func_801A36C4_prim *func_801A24B4(func_801A3B64_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3) {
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

func_801A36C4_prim *func_801A2850(func_801A3B64_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3) {
    EffectEmitTexQuad *quad;
    func_801A49D0_packet *prim;
    s32 *cursor;
    s32 *verts;
    u32 colour;
    u32 uv;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk0.unk20;
    verts = arg0->unk0.unk04;
    prim = (func_801A49D0_packet *)arg3;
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

func_801A36C4_prim *func_801A2C50(func_801A3B64_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3) {
    EffectEmitGouraudTri *tri;
    func_801A2C50_packet *prim;
    s32 *cursor;
    s32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk0.unk20;
    verts = arg0->unk0.unk04;
    prim = (func_801A2C50_packet *)arg3;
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

func_801A36C4_prim *func_801A2F78(func_801A3B64_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3) {
    EffectEmitGouraudQuad *quad;
    func_801A2F78_packet *prim;
    s32 *cursor;
    s32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk0.unk20;
    verts = arg0->unk0.unk04;
    prim = (func_801A2F78_packet *)arg3;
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

func_801A36C4_prim *func_801A3320(func_801A3B64_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3) {
    EffectEmitGouraudTexTri *tri;
    func_801A4FD0_packet *prim;
    s32 *cursor;
    s32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk0.unk20;
    verts = arg0->unk0.unk04;
    prim = (func_801A4FD0_packet *)arg3;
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

func_801A36C4_prim *func_801A36FC(func_801A3B64_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3) {
    EffectEmitGouraudTexQuad *quad;
    func_801A5518_packet *prim;
    s32 *cursor;
    s32 *verts;
    u32 colour;
    u32 uv;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk0.unk20;
    verts = arg0->unk0.unk04;
    prim = (func_801A5518_packet *)arg3;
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

static func_801A36C4_prim *func_801A3B64(func_801A3B64_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3) {
    arg0->unk0.unk04 = arg0->unk0.dispatch + 2;
    arg0->unk0.unk20 = (s32 *)((u8 *)arg0->unk0.dispatch + *arg0->unk0.dispatch);
    if (!(arg0->unk0.flags & BATTLE_EFFECT_PRIM_FLAG_UNK1000)) {
        arg0->unk0.unk18 = 0;
    }
    gte_ldfcb(arg0->unk0.unk08.bytes.bgR, arg0->unk0.unk08.bytes.bgG, arg0->unk0.unk08.bytes.bgB);
    if (*arg0->unk0.unk20 != 0) {
        arg3 = func_801A1E8C(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk0.unk20++;
    }
    if (*arg0->unk0.unk20 != 0) {
        arg3 = func_801A2174(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk0.unk20++;
    }
    if (*arg0->unk0.unk20 != 0) {
        arg3 = func_801A24B4(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk0.unk20++;
    }
    if (*arg0->unk0.unk20 != 0) {
        arg3 = func_801A2850(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk0.unk20++;
    }
    if (*arg0->unk0.unk20 != 0) {
        arg3 = func_801A2C50(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk0.unk20++;
    }
    if (*arg0->unk0.unk20 != 0) {
        arg3 = func_801A2F78(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk0.unk20++;
    }
    if (*arg0->unk0.unk20 != 0) {
        arg3 = func_801A3320(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk0.unk20++;
    }
    if (*arg0->unk0.unk20 != 0) {
        arg3 = func_801A36FC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk0.unk20++;
    }
    return arg3;
}

static void func_801A3D94(SVECTOR *arg0) {
    SVECTOR rot;
    MATRIX matrix;
    VECTOR scale;
    RECT rect;
    s32 offsetX;
    s32 offsetY;
    func_800BB1B4_arg1 *scratch;
    s32 stepX;
    s32 stepY;
    s32 stepZ;
    s32 centerX;
    s32 centerZ;
    s32 z;
    s32 i;

    rect.x = 384;
    rect.y = 256;
    rect.w = 256;
    rect.h = 256;
    stepX = 4450 / rect.w;
    stepY = 875 / rect.h;
    stepZ = 2800 / rect.h;
    if (stepX % rect.w) {
        stepX++;
    }
    if (stepY % rect.h) {
        stepY++;
    }
    if (stepZ % rect.h) {
        stepZ++;
    }
    centerX = -35 / stepX;
    rot.vx = ONE / 4;
    rot.vy = 0;
    rot.vz = 0;
    matrix.t[0] = centerX - arg0->vx / stepX;
    stepZ /= stepY;
    z = arg0->vz / stepY;
    centerZ = -6 / stepY;
    matrix.t[1] = z / stepZ - centerZ;
    matrix.t[2] = 0x7FFF;
    RotMatrix(&rot, &matrix);
    scale.vx = ONE * ONE / (4450 * ONE / rect.w);
    scale.vy = ONE;
    scale.vz = ONE * ONE / (2800 * ONE / rect.h);
    ScaleMatrix(&matrix, &scale);
    SetDrawEnv(&D_801B7958, &D_800FA508[D_800E3F78 ^ 1]);
    AddPrim(D_800FA5E8->ot, &D_801B7958);
    ReadGeomOffset(&offsetX, &offsetY);
    SetGeomOffset(rect.w / 2, rect.h / 2);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    scratch = func_800B3698(sizeof(*scratch));
    scratch->unk18 = 320;
    scratch->unk1A = 216;
    scratch->unk14 = 0;
    scratch->unk16 = 0;
    // D_800F085C is a byte cursor reused here as this pointer type.
    scratch->unk04 = (func_800BB368_out *)D_800F085C;
    scratch->unk10 = -1;
    scratch->unk20 = -1;
    SetGeomScreen(0x7FFF);
    for (i = 1; i >= 0; i--) {
        // Two ifs, because the compiler merges the bits into one test when they are joined with &&.
        if (FUNC_801A3D94_ENTRIES[i].unk1_0) {
            if (FUNC_801A3D94_ENTRIES[i].unk1_1) {
                scratch->unk1C.cv = FUNC_801A3D94_ENTRIES[i].unk28;
                scratch->unk24 = FUNC_801A3D94_ENTRIES[i].unk2;
                func_800BC420(FUNC_801A3D94_ATTACHMENT(i));
                func_800BD1B4(FUNC_801A3D94_ATTACHMENT(i), &matrix);
                // func_800BB1B4 takes and returns the primitive pointer as an s32.
                D_801D4818 = (u8 *)func_800BB1B4(&FUNC_801A3D94_ENTRIES[i].unk4, scratch, D_800FA5E8->ot, 16,
                                                 (s32)D_801D4818);
            }
        }
    }
    SetGeomScreen(D_800FA500);
    func_800B36B8(sizeof(*scratch));
    SetGeomOffset(offsetX, offsetY);
    AddPrim(D_800FA5E8->ot, &D_801B7940);
    SetDrawArea(&D_801B7998, &rect);
    AddPrim(D_800FA5E8->ot, &D_801B7998);
    D_801B79B4[0] = rect.x;
    D_801B79B4[1] = rect.y;
    SetDrawOffset(&D_801B79A8, D_801B79B4);
    AddPrim(D_800FA5E8->ot, &D_801B79A8);
}

static s32 func_801A4348(D_801B79F8_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    func_801A1DE8_arg0 *work;
    func_801A3B64_arg0 *prim;
    s32 value; // the height of the point, then the shake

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
    if (arg0->unkC < 20) {
        work = func_800B3698(sizeof(func_801A1DE8_arg0));
        work->unk1C = D_801B5E50;
        work->unk24 = 0;
        value = arg0->unkC * 2013 / 20 - 2013;
        work->unk58[0].unk0.vx = 0;
        work->unk58[0].unk0.vy = value;
        work->unk58[0].unk0.vz = 0;
        work->unkB8.vx = 0;
        work->unkB8.vy = -ONE;
        work->unkB8.vz = 0;
        func_801A02AC(&work->unk58[0].unk0, &work->unkB8);
        D_801D4818 = (u8 *)func_801A10C4(work, D_800FA5E8->ot, 2, (POLY_FT3 *)D_801D4818);
        func_800B36B8(sizeof(func_801A1DE8_arg0));
    } else {
        prim = func_800B3698(sizeof(func_801A3B64_arg0));
        prim->unk0.dispatch = D_801B5E50;
        prim->unk0.unk08.word = 0;
        prim->unk0.flags = 0;
        prim->unk58 = 0xE1000020;
        prim->unk5C = 0xE1000220;
        if (arg0->unkC >= 48) {
            prim->unk0.depth = (arg0->unkC - 48) * 341;
            prim->unk0.flags |= BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 |
                                BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        }
        D_801D4818 = (u8 *)func_801A3B64(prim, D_800FA5E8->ot, 2, (func_801A36C4_prim *)D_801D4818);
        func_800B36B8(sizeof(func_801A3B64_arg0));
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 20) {
        arg0->unk10.vy -= arg0->unk22;
    } else {
        arg0->unk10.vy = 0;
    }
    if (arg0->unkC < 26) {
        value = (rsin((arg0->unkC << 11) / 26) * 40) >> 12;
        D_800F02C0.unk2 += arg0->unkC & 1 ? value : -value;
    }
    return ++arg0->unkC > 59 ? 2 : 0;
}

static s32 func_801A4618(D_801B79F8_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    if (arg0->unkE > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unkE--;
        return 0;
    }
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
    prim->dispatch = D_801B5AE0;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 16) {
        prim->depth = (arg0->unkC - 16) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801D4818 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D4818);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 6) {
        arg0->unk20 += arg0->unk22;
    }
    return ++arg0->unkC > 23 ? 2 : 0;
}

static s32 func_801A47CC(D_801B79F8_Node *arg0) {
    VECTOR dir;
    BattleSpritePrim *prim;
    s32 active;
    s32 i;
    s32 j;
    s32 value; // the angle around the point, then the speed

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801B5934;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    for (i = 0; i < D_801D4828_COUNT; i++) {
        if (D_801D4828[i].unk0 & D_801D4828_UNK0_FLAG_1) {
            prim->frame = D_801D4828[i].unk4;
            func_800C96E4(&D_801D4828[i].unk8, D_801D4828[i].unk6, -(D_801D4828[i].unk6 >> 4));
            D_801D4818 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D4818);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D4828[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801D4828[i].unk0 = 0;
                } else {
                    active++;
                    D_801D4828[i].unk8.vx += D_801D4828[i].unk10.vx;
                    D_801D4828[i].unk8.vz += D_801D4828[i].unk10.vz;
                    D_801D4828[i].unk10.vx -= D_801D4828[i].unk10.vx >> 4;
                    D_801D4828[i].unk10.vz -= D_801D4828[i].unk10.vz >> 4;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 57) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < D_801D4828_COUNT; j++) {
                if (D_801D4828[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801D4828_COUNT) {
                break;
            }
            D_801D4828[j].unk0 = D_801D4828_UNK0_FLAG_1;
            D_801D4828[j].unk4 = 0;
            D_801D4828[j].unk6 = rand() % 2560 + 0xA00;
            D_801D4828[j].unk8 = arg0->unk10;
            value = ((rand() % 24) << 12) / 24;
            D_801D4828[j].unk8.vx += (rcos(value) * 1800) >> 12;
            D_801D4828[j].unk8.vz += (((rsin(value) * 1800) >> 12) * 5) >> 4;
            dir.vx = D_801D4828[j].unk8.vx - arg0->unk10.vx;
            dir.vy = 0;
            dir.vz = D_801D4828[j].unk8.vz - arg0->unk10.vz;
            VectorNormal(&dir, &dir);
            value = rand() % 25 + 20;
            D_801D4828[j].unk10.vx = (value * dir.vx) >> 12;
            D_801D4828[j].unk10.vy = -100;
            D_801D4828[j].unk10.vz = (value * dir.vz) >> 12;
        }
    }
    if (++arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A4BBC(D_801B79F8_Node *arg0) {
    VECTOR dir; // unused
    BattleEffectPrim *prim;
    func_801A4BBC_work *work;
    s32 active;
    s32 angle;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleEffectPrim));
    work = func_800B3698(sizeof(func_801A4BBC_work));
    active = 0;
    prim->dispatch = D_801B5D98;
    prim->unk08.word = 0;
    prim->flags = 0;
    work->unk0.vy = 0;
    work->unk28 = D_800F02C8;
    for (i = 0; i < D_801D5638_COUNT; i++) {
        if (D_801D5638[i].unk0 & D_801D4828_UNK0_FLAG_1) {
            work->unk0.vx = D_801D5638[i].unk10.vy;
            work->unk0.vz = D_801D5638[i].unk10.pad;
            RotMatrixYXZ(&work->unk0, &work->unk8);
            work->unk8.t[0] = D_801D5638[i].unk8.vx;
            work->unk8.t[1] = D_801D5638[i].unk8.vy;
            work->unk8.t[2] = D_801D5638[i].unk8.vz;
            work->unk48.vx = work->unk48.vy = work->unk48.vz = D_801D5638[i].unk6;
            ScaleMatrix(&work->unk8, &work->unk48);
            CompMatrix(&work->unk28, &work->unk8, &work->unk8);
            SetRotMatrix(&work->unk8);
            SetTransMatrix(&work->unk8);
            D_801D4818 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D4818);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D5638[i].unk4++;
                if (D_801D5638[i].unk4 < 16) {
                    if (D_801D5638[i].unk4 >= 12) {
                        D_801D5638[i].unk6 -= D_801D5638[i].unk6 >> 3;
                    }
                    active++;
                    D_801D5638[i].unk8.vy += D_801D5638[i].unk8.pad;
                    D_801D5638[i].unk8.pad -= D_801D5638[i].unk8.pad >> 3;
                    D_801D5638[i].unk10.vy += D_801D5638[i].unk10.vx;
                    D_801D5638[i].unk10.pad += D_801D5638[i].unk10.vz;
                } else {
                    D_801D5638[i].unk0 = 0;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_801A4BBC_work));
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 25) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < D_801D5638_COUNT; j++) {
                if (D_801D5638[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801D5638_COUNT) {
                break;
            }
            D_801D5638[j].unk0 = D_801D4828_UNK0_FLAG_1;
            D_801D5638[j].unk4 = 0;
            D_801D5638[j].unk6 = rand() % 704 + 0x80;
            D_801D5638[j].unk8 = arg0->unk10;
            angle = ((rand() % 24) << 12) / 24;
            D_801D5638[j].unk8.vx += (rcos(angle) * 1800) >> 12;
            D_801D5638[j].unk8.vy = -(rand() % 200);
            D_801D5638[j].unk8.vz += (((rsin(angle) * 1800) >> 12) * 5) >> 4;
            D_801D5638[j].unk8.pad = -(rand() % 200 + 25);
            D_801D5638[j].unk10.vx = rand() % 120 + 60;
            if (D_801D5638[j].unk10.vx & 1) {
                D_801D5638[j].unk10.vx = -D_801D5638[j].unk10.vx;
            }
            D_801D5638[j].unk10.vz = rand() % 60 + 30;
            if (D_801D5638[j].unk10.vz & 1) {
                D_801D5638[j].unk10.vz = -D_801D5638[j].unk10.vz;
            }
            D_801D5638[j].unk10.vy = rand() % 4096;
            D_801D5638[j].unk10.pad = D_801D5638[j].unk10.vy >> 1;
        }
    }
    if (++arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A512C(D_801B79F8_Node *arg0) {
    SVECTOR vec;
    D_801B79F8_Node *node;
    s32 start;
    s32 angle;
    s32 i;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_800B37E0(D_801B79B8->unk002, &arg0->unk10);
        vec.vx = 0;
        vec.vy = 0;
        vec.vz = -1500;
        ApplyMatrixSV(&D_800EF2D0[D_801B79BC].mtx, &vec, &vec);
        arg0->unk10.vx += vec.vx;
        arg0->unk10.vy += vec.vy;
        arg0->unk10.vz += vec.vz;
        func_801A3D94(&arg0->unk10);
    }
    if (arg0->unkC == 1) {
        start = rand() % 4096;
        for (i = 0; i < 24; i++) {
            node = func_800B2A84(&D_801B8808, func_801A4618);
            node->unkC = 0;
            node->unkE = i + rand() % (32 - i);
            angle = ((i << 12) / 24 + start) & 0xFFF;
            node->unk10 = arg0->unk10;
            node->unk10.vx += (rcos(angle) * 2300) >> 12;
            node->unk10.vz += (((rsin(angle) * 2300) >> 12) * 5) >> 4;
            node->unk18 = 0xC00 - angle;
            node->unk1C = rand() % 4096 + 0x800;
            node->unk20 = 0;
            node->unk22 = 1450;
        }
    }
    if (arg0->unkC == 14) {
        node = func_800B2A84(&D_801B8808, func_801A47CC);
        node->unkC = 0;
        node->unk10 = arg0->unk10;
    }
    if (arg0->unkC == 14) {
        node = func_800B2A84(&D_801B8808, func_801A4BBC);
        node->unkC = 0;
        node->unk10 = arg0->unk10;
    }
    if (arg0->unkC == 16) {
        node = func_800B2A84(&D_801B8808, func_801A4348);
        node->unkC = 0;
        node->unk10.vx = arg0->unk10.vx;
        node->unk10.vy = 2013;
        node->unk10.vz = arg0->unk10.vz;
        node->unk1C = ONE;
        node->unk22 = node->unk10.vy / 20;
    }
    if (arg0->unkC == 65) {
        func_800C00D8(D_801B79B8->anims->parts, D_801B79B8->anims->unk010);
    }
    if (arg0->unkC == 1) {
        func_800C4764(D_801B7680, 0, 128);
    }
    return ++arg0->unkC > 70 ? 2 : 0;
}

static s32 func_801A5530(D_801B79E8_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801B8818[0], (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return arg0->unkE != 0 ? 2 : 0;
}

static s32 func_801A5588(D_801B79E8_Node *arg0) {
    D_801B79E8_Node *task;
    s32 count;

    D_801D4818 = (arg0->unkC & 1) ? D_801B8818[1] : D_801B8818[0];
    count = func_800B2B68(&D_801B8808);
    if (count == 0) {
        task = func_800B2A84(&D_801B79E8, func_801A5530);
        task->unkC = 0;
        task->unkE = 0;
    }
    arg0->unkC++;
    return count == 0 ? 2 : 0;
}
