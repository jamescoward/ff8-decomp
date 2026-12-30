/**
 * @file effect_165.c
 * @brief Lion Heart
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "effect/lib/emit_mode.h"
#include "psxsdk/libcd.h"
#include "effect/gte_func_801A00DC.h"
#include "effect/gte_func_801A0774.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "effect.h"
#include "effect/effect_165.h"
#include "effect/gte_func_801ABBD8.h"
#include "effect/lib/emit_common.h"
#include "snd_init.h"
#include "psxsdk/inline_c.h"
#include "battle/bc_object16.h"
#include "psxsdk/libc.h"

#define FUNC_801B5608_POINTS 17

typedef struct {
    /** 0x000 */ float unk0[FUNC_801B5608_POINTS];
    /** 0x044 */ float unk44[FUNC_801B5608_POINTS];
    /** 0x088 */ float unk88[FUNC_801B5608_POINTS];
    /** 0x0CC */ float unkCC[49];
} func_801B5608_work;

static void func_801B5308(float *arg0, float *arg1, float *arg2, s16 arg3, s16 arg4, float *arg5);

static void func_801B5020(s32 arg0, float *arg1, float *arg2, float *arg3);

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
} func_801B1450_packet;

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
} func_801B0DC0_packet;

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
} func_801B07BC_packet;

typedef union {
    /** 0x00 */ u32 word;
    /** 0x00 */ CVECTOR cv;
} func_801B1C70_colour;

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
    /** 0x5C */ func_801B1C70_colour unk5C[5];
    /** 0x70 */ s32 unk70;
    /** 0x74 */ s32 unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ s32 unk7C;
    /** 0x80 */ s32 unk80;
    /** 0x84 */ s32 unk84;
    /** 0x88 */ u32 unk88;
    /** 0x8C */ u32 unk8C;
} func_801B1C70_arg0;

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
} func_801B1C70_prim;

static func_801B1C70_prim *func_801B1450(func_801B1C70_arg0 *arg0, u32 *arg1, s32 arg2, func_801B1C70_prim *arg3);

static func_801B1C70_prim *func_801B0DC0(func_801B1C70_arg0 *arg0, u32 *arg1, s32 arg2, func_801B1C70_prim *arg3);

static func_801B1C70_prim *func_801B07BC(func_801B1C70_arg0 *arg0, u32 *arg1, s32 arg2, func_801B1C70_prim *arg3);

static func_801B1C70_prim *func_801B02B0(func_801B1C70_arg0 *arg0, u32 *arg1, s32 arg2, func_801B1C70_prim *arg3);

#define D_801F1840_COUNT 6

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
} D_801F1840_Node;

extern D_801F1840_Node D_801F1840[D_801F1840_COUNT];

extern u8 *D_801F1780;

static void func_801B1F08(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2);

extern s16 D_801F402E[];

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801B5A50_unk078;

static void func_801B5998(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

extern u8 *D_801F1788;

extern u8 *D_801F1784;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s16 *unk14;
    /** 0x18 */ MATRIX *unk18;
    /** 0x1C */ BattleEffectSlot *unk1C;
} func_801B3DFC_arg0;

extern s32 D_801F4134;

extern func_800B2A84_List D_801F1770;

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
} D_801F1770_Node;

extern MATRIX *D_801F4028;

#define D_801F06EC_COUNT 56

extern s32 D_801F06EC[D_801F06EC_COUNT];

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_801B3BDC_arg0_unk58;

#define FUNC_801B3BDC_ARG0_UNK24_FLAG_2000 0x2000
#define FUNC_801B3BDC_ARG0_UNK2C_FLAG_1 0x1
#define FUNC_801B3BDC_ARG0_UNK2C_FLAG_2 0x2
#define FUNC_801B3BDC_ARG0_UNK2C_FLAG_4 0x4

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
    /** 0x58 */ func_801B3BDC_arg0_unk58 unk58[6];
    /** 0xB8 */ SVECTOR unkB8;
    /** 0xC0 */ u8 padC0[0xC8 - 0xC0];
    /** 0xC8 */ union {
        func_801B3BDC_arg0_unk58 *ptrs[D_801F06EC_COUNT];
        MATRIX mtx;
    } unkC8;
} func_801B3BDC_arg0;

typedef struct {
    /** 0x00 */ struct EffectAttachment unk0;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801B3A2C_unk078;

static void func_801B20F4(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3);
static void func_801B22A0(func_801B3BDC_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3, SVECTOR *arg4);
static void func_801B23E0(func_801B3BDC_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3);
static void func_801B24F4(func_801B3BDC_arg0 *arg0);
static void func_801B25E4(func_801B3BDC_arg0 *arg0);
static void func_801B2730(func_801B3BDC_arg0 *arg0);
static POLY_FT3 *func_801B2EB8(func_801B3BDC_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3);
static void func_801B3A2C(func_801B3BDC_arg0 *arg0, BattleEffectSlot *arg1);
static void func_801B3BDC(func_801B3BDC_arg0 *arg0, BattleEffectSlot *arg1, MATRIX *arg2);

static void func_801B29F0(func_801B3BDC_arg0 *arg0);
POLY_FT3 *func_801B2FD8(func_801B3BDC_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3);

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801F1B90_Entry; /* 0x18 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
} D_801F2E50_Entry; /* 0x20 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ VECTOR unk8;
    /** 0x18 */ s32 unk18;
} D_801F3D60_Entry; /* 0x1C */

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u8 pad2[0x4 - 0x2];
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ u8 pad14[0x28 - 0x14];
} D_801F3F10_Entry; /* 0x28 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801F0940_Node; /* 0x10 */

typedef struct {
    /** 0x00 */ SVECTOR rot;
    /** 0x08 */ MATRIX m;
    /** 0x28 */ MATRIX turn;
    /** 0x48 */ VECTOR dir;
    /** 0x58 */ VECTOR unk58;
} func_801B6554_work; /* 0x68 */

typedef struct {
    /** 0x00 */ SVECTOR rot;
    /** 0x08 */ MATRIX m;
    /** 0x28 */ VECTOR dir;
    /** 0x38 */ VECTOR pos;
} func_801B6E68_work; /* 0x48 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ MATRIX m;
    /** 0x30 */ VECTOR dir;
    /** 0x40 */ VECTOR pos;
} func_801B75BC_work; /* 0x50 */

typedef struct {
    /** 0x00 */ SVECTOR rot;
    /** 0x08 */ MATRIX m;
    /** 0x28 */ MATRIX turn;
    /** 0x48 */ VECTOR dir;
    /** 0x58 */ VECTOR axis;
    /** 0x68 */ VECTOR scale;
} func_801BBC0C_work; /* 0x78 */

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ u8 pad14[0x9C - 0x14];
} func_801B0000_slot; // how the function sees a BattleEffectSlot

typedef struct {
    /** 0x00 */ u8 pad0[0x8];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u8 pad18[0x4];
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ SVECTOR unk28;
    /** 0x30 */ VECTOR unk30;
} func_801B5B1C_work; /* 0x40 */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u32 unk18;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u32 unk20;
} func_801B5B1C_packet; /* 0x24 */

#define D_801F05B8_COUNT 15
#define D_801F06A4_COUNT 18
#define D_801F0940_COUNT 1
#define D_801F0960_COUNT 100
#define D_801F1940_COUNT 32
#define D_801F1B90_COUNT 200
#define D_801F2E50_COUNT 120
#define D_801F3D50_COUNT 500

extern func_800B3B54_arg2 D_801BE234;
extern u8 D_801C114C[];
extern BattleSpriteAnim D_801E248C;
extern BattleSpriteAnim D_801E2674;
extern BattleSpriteAnim D_801E27EC;
extern BattleSpriteAnim D_801E2980;
extern s32 D_801E2B14[];
extern s32 D_801E4E4C[];
extern s32 D_801E6E0C[];
extern s32 D_801E76DC[];
extern s32 D_801E885C[];
extern s32 D_801E8ACC[];
extern s32 D_801E8D4C[];
extern s32 D_801E8FE0[];
extern s32 D_801E9890[];
extern s32 D_801EA008[];
extern s32 D_801EA6F0[];
extern s32 D_801EADD8[];
extern s32 D_801EB2E8[];
extern s32 D_801EC090[];
extern s32 D_801ED220[];
extern s32 D_801EEE98[];
extern u8 D_801EFB80[];
extern u8 D_801EFE14[];
extern u8 D_801F024C[];
extern u8 D_801F04BC[];
extern VECTOR D_801F0588;
extern VECTOR D_801F0598;
extern VECTOR D_801F05A8;
extern s32 D_801F05B8[D_801F05B8_COUNT];
extern SVECTOR D_801F05F4[D_801F05B8_COUNT];
extern s32 D_801F066C[];
extern s32 D_801F06A4[D_801F06A4_COUNT];
extern s16 D_801F07CC[];
extern EffectAnimSet *D_801F0930;
extern s32 D_801F0934;
extern s32 D_801F0938;
extern D_801F0940_Node D_801F0940[D_801F0940_COUNT];
extern func_800B2A84_List D_801F0950;
extern D_801F1770_Node D_801F0960[D_801F0960_COUNT];
extern s32 D_801F178C;
extern s32 D_801F1790;
extern SVECTOR D_801F1798;
extern SVECTOR D_801F17A0;
extern SVECTOR D_801F17A8;
extern SVECTOR D_801F17B0;
extern MATRIX D_801F17C0;
extern MATRIX D_801F17E0;
extern SVECTOR D_801F1800;
extern SVECTOR D_801F1808;
extern SVECTOR D_801F1810;
extern SVECTOR D_801F1818;
extern EffectMesh D_801F1820;
extern SVECTOR D_801F18C0[];
extern SVECTOR D_801F1900[];
extern SVECTOR D_801F1940[D_801F1940_COUNT];
extern SVECTOR D_801F1A40[D_801F1940_COUNT];
extern SVECTOR D_801F1B40;
extern SVECTOR D_801F1B48;
extern SVECTOR D_801F1B50;
extern VECTOR D_801F1B60;
extern VECTOR D_801F1B70;
extern VECTOR D_801F1B80;
extern D_801F1B90_Entry D_801F1B90[D_801F1B90_COUNT];
extern D_801F2E50_Entry D_801F2E50[D_801F2E50_COUNT];
extern D_801F1B90_Entry *D_801F3D50;
extern D_801F3D60_Entry D_801F3D60[];
extern D_801F3F10_Entry D_801F3F10[];
extern SVECTOR D_801F4148;
extern SVECTOR D_801F4150;

func_800B2A84_List *func_801B0000(EffectAnimSet *arg0);
static s32 func_801BE158(D_801F1770_Node *arg0);

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ s16 unk28;
    /** 0x2A */ s16 unk2A;
    /** 0x2C */ SVECTOR unk2C[8];
} D_801F4050_Struct;

#define FUNC_801B3DFC_FLAG_40 0x40

#define FUNC_801B3DFC_FLAG_80 0x80

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ VECTOR unk10;
    /** 0x20 */ func_800C71D8_arg1 unk20;
} func_801B3DFC_work;

extern D_801F4050_Struct *D_801F412C;
extern D_801F4050_Struct D_801F4050;
extern D_801F4050_Struct *D_801F4130;
extern D_801F4050_Struct D_801F40C0;
extern SVECTOR D_801F4138;
extern SVECTOR D_801F4140;

s32 func_801B3770(EffectMesh *arg0, func_801B3BDC_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4);
static s32 func_801B3DFC(func_801B3DFC_arg0 *arg0);
static s32 func_801B4DDC(D_801F1770_Node *arg0);
static s32 func_801B4EAC(D_801F1770_Node *arg0);
static void func_801B4F98(void);
static void func_801B4FDC(void);
static s32 func_801B5B1C(D_801F1770_Node *arg0);
static void func_801B61D8(void);
static s32 func_801B62B8(D_801F1770_Node *arg0);
static void func_801B647C(void);
static s32 func_801B6554(D_801F1770_Node *arg0);
static s32 func_801B6918(D_801F1770_Node *arg0);
static s32 func_801B6E68(D_801F1770_Node *arg0);
static void func_801B74C8(void);
static s32 func_801B75BC(D_801F1770_Node *arg0);
static void func_801B7AB8(void);
static s32 func_801B7AF8(D_801F1770_Node *arg0);
static void func_801B7C3C(void);
static s32 func_801B7CA4(D_801F1770_Node *arg0);
static void func_801B80CC(void);
static s32 func_801B8134(D_801F1770_Node *arg0);
static void func_801B8684(void);
static s32 func_801B86EC(D_801F1770_Node *arg0);
static void func_801B88D8(void);
static s32 func_801B8A7C(D_801F1770_Node *arg0);
static s32 func_801B8F18(D_801F1770_Node *arg0);
static s32 func_801B9514(D_801F1770_Node *arg0);
static s32 func_801B9718(D_801F1770_Node *arg0);
static s32 func_801B9918(D_801F1770_Node *arg0);
static s32 func_801B9DC4(D_801F1770_Node *arg0);
static s32 func_801B9F40(D_801F1770_Node *arg0);
static s32 func_801BA560(D_801F1770_Node *arg0);
static void func_801BA6D8(void);
static void func_801BA7C8(void);
static s32 func_801BA8AC(D_801F1770_Node *arg0);
static s32 func_801BAA94(D_801F1770_Node *arg0);
static s32 func_801BABD8(D_801F1770_Node *arg0);
static void func_801BAD78(void);
static s32 func_801BAE1C(D_801F1770_Node *arg0);
static void func_801BB278(void);
static s32 func_801BB2E0(D_801F1770_Node *arg0);
static void func_801BB570(void);
static s32 func_801BB5E4(D_801F1770_Node *arg0);
static s32 func_801BB77C(D_801F1770_Node *arg0);
static s32 func_801BBC0C(D_801F1770_Node *arg0);
static s32 func_801BC168(D_801F1770_Node *arg0);
static s32 func_801BC2E0(D_801F1770_Node *arg0);
static void func_801BC6F4(void);
static s32 func_801BCAD8(D_801F1770_Node *arg0);
static s32 func_801BCFFC(D_801F1770_Node *arg0);
static s32 func_801BD194(D_801F1770_Node *arg0);
static s32 func_801BD258(D_801F1770_Node *arg0);
static void func_801BD688(void);
static s32 func_801BD830(D_801F1770_Node *arg0);

#ifdef NON_MATCHING
func_800B2A84_List *func_801B0000(EffectAnimSet *arg0) {
    VECTOR dir;
    VECTOR axis;
    D_801F1770_Node *task;
    s32 i;

    D_801F1780 = D_801C114C;
    D_801F1784 = PSX_RAM(u8, 0x801A0000);
    D_801F178C = 1;
    D_801F1790 = 0;
    D_801F3D50 = (D_801F1B90_Entry *)D_801C114C;
    D_801F0930 = arg0;
    D_801F0934 = arg0->anims->parts->half[0].unk0;
    D_801F0938 = arg0->slot;
    func_800B2A00(&D_801F0950, D_801F0940, sizeof(D_801F0940_Node), D_801F0940_COUNT);
    task = func_800B2A84(&D_801F0950, func_801BE158);
    task->unkC = 0;
    func_800B2A00(&D_801F1770, D_801F0960, sizeof(D_801F1770_Node), D_801F0960_COUNT);
    task = func_800B2A84(&D_801F1770, func_801BD830);
    task->unkC = 0;
    for (i = 0; i < D_801F1B90_COUNT; i++) {
        D_801F1B90[i].unk0 = 0;
    }
    for (i = 0; i < D_801F2E50_COUNT; i++) {
        D_801F2E50[i].unk0 = 0;
    }
    func_800BB084(D_801C114C);
    D_801F1800 = ((func_801B0000_slot *)&D_800EF2D0[D_801F0938])->unkC;
    func_800B3960(&D_800EF2D0[D_801F0938], FUNC_800B3960_UNK_F1, 0, &D_801F17A0);
    func_800B37E0(D_801F0930->unk002, &D_801F17A8);
    dir.vx = D_801F17A8.vx - D_801F17A0.vx;
    dir.vy = 0;
    dir.vz = D_801F17A8.vz - D_801F17A0.vz;
    VectorNormal(&dir, &dir);
    i = func_800C6EAC(&D_801F0588, &dir, &axis);
    func_800C6F88(i, &D_801F17C0, &axis);
    D_801F17C0.t[0] = D_801F17A0.vx;
    D_801F17C0.t[1] = 0;
    D_801F17C0.t[2] = D_801F17A0.vz;
    if (axis.vy < 0) {
        i = -i;
    }
    D_800EF2D0[D_801F0938].facing = i;
    return &D_801F0950;
}
#else
INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B0000);
#endif

static func_801B1C70_prim *func_801B02B0(func_801B1C70_arg0 *arg0, u32 *arg1, s32 arg2, func_801B1C70_prim *arg3) {
    EffectEmitTexTri *tri;
    func_801B1C70_prim *prim;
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

static func_801B1C70_prim *func_801B07BC(func_801B1C70_arg0 *arg0, u32 *arg1, s32 arg2, func_801B1C70_prim *arg3) {
    EffectEmitTexQuad *quad;
    func_801B07BC_packet *prim;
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
    prim = (func_801B07BC_packet *)arg3;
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
    return (func_801B1C70_prim *)prim;
}

static func_801B1C70_prim *func_801B0DC0(func_801B1C70_arg0 *arg0, u32 *arg1, s32 arg2, func_801B1C70_prim *arg3) {
    EffectEmitGouraudTexTri *tri;
    func_801B0DC0_packet *prim;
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
    prim = (func_801B0DC0_packet *)arg3;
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
    return (func_801B1C70_prim *)prim;
}

static func_801B1C70_prim *func_801B1450(func_801B1C70_arg0 *arg0, u32 *arg1, s32 arg2, func_801B1C70_prim *arg3) {
    EffectEmitGouraudTexQuad *quad;
    func_801B1450_packet *prim;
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
    prim = (func_801B1450_packet *)arg3;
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
    return (func_801B1C70_prim *)prim;
}

static func_801B1C70_prim *func_801B1C70(func_801B1C70_arg0 *arg0, u32 *arg1, s32 arg2, func_801B1C70_prim *arg3) {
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
        arg3 = func_801B02B0(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk28++;
    }
    if (*arg0->unk28 != 0) {
        arg3 = func_801B07BC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk28++;
    }
    arg0->unk28 += 2;
    if (*arg0->unk28 != 0) {
        arg3 = func_801B0DC0(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk28++;
    }
    if (*arg0->unk28 != 0) {
        arg3 = func_801B1450(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk28++;
    }
    return arg3;
}

static void func_801B1F08(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2) {
    arg2->vx = arg0->vy * arg1->vz - arg1->vy * arg0->vz;
    arg2->vy = arg1->vx * arg0->vz - arg0->vx * arg1->vz;
    arg2->vz = arg0->vx * arg1->vy - arg1->vx * arg0->vy;
}

static void func_801B1F9C(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
    SVECTOR edge1;
    SVECTOR edge2;

    edge1.vx = arg1->vx - arg0->vx;
    edge1.vy = arg1->vy - arg0->vy;
    edge1.vz = arg1->vz - arg0->vz;
    edge2.vx = arg2->vx - arg0->vx;
    edge2.vy = arg2->vy - arg0->vy;
    edge2.vz = arg2->vz - arg0->vz;
    func_801B1F08(&edge1, &edge2, arg3);
    VectorNormalSS(arg3, arg3);
    arg3->pad = -((arg3->vx * arg0->vx + arg3->vy * arg0->vy + arg3->vz * arg0->vz) >> 12);
}

static void func_801B20A0(SVECTOR *arg0, SVECTOR *arg1) {
    arg1->pad = -((arg1->vx * arg0->vx + arg1->vy * arg0->vy + arg1->vz * arg0->vz) >> 12);
}

static void func_801B20F4(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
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

static void func_801B22A0(func_801B3BDC_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3, SVECTOR *arg4) {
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

static void func_801B23E0(func_801B3BDC_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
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

static void func_801B24F4(func_801B3BDC_arg0 *arg0) {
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

static void func_801B25E4(func_801B3BDC_arg0 *arg0) {
    s32 base;

    if (arg0->unk58[3].unk8 != 0) {
        func_801B20F4(&arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unkB8, &arg0->unk58[3].unk0);
    }
    if (arg0->unk58[4].unk8 != 0) {
        func_801B20F4(&arg0->unk58[1].unk0, &arg0->unk58[2].unk0, &arg0->unkB8, &arg0->unk58[4].unk0);
    }
    if (arg0->unk58[5].unk8 != 0) {
        func_801B20F4(&arg0->unk58[2].unk0, &arg0->unk58[0].unk0, &arg0->unkB8, &arg0->unk58[5].unk0);
    }
    base = arg0->unk2C * 8;
    switch (arg0->unk2C) {
    case 1:
    case 2:
    case 4:
        if (arg0->unkC8.ptrs[base + 3]->unkC > 0) {
            func_801B23E0(arg0, &arg0->unkC8.ptrs[base]->unk0, &arg0->unkC8.ptrs[base + 1]->unk0, &arg0->unkC8.ptrs[base + 2]->unk0);
        } else {
            func_801B23E0(arg0, &arg0->unkC8.ptrs[base + 4]->unk0, &arg0->unkC8.ptrs[base + 5]->unk0, &arg0->unkC8.ptrs[base + 6]->unk0);
        }
        break;
    case 3:
    case 5:
    case 6:
        if (arg0->unkC8.ptrs[base + 3]->unkC > 0) {
            func_801B23E0(arg0, &arg0->unkC8.ptrs[base]->unk0, &arg0->unkC8.ptrs[base + 1]->unk0, &arg0->unkC8.ptrs[base + 2]->unk0);
        } else {
            func_801B22A0(arg0, &arg0->unkC8.ptrs[base + 4]->unk0, &arg0->unkC8.ptrs[base + 5]->unk0, &arg0->unkC8.ptrs[base + 6]->unk0, &arg0->unkC8.ptrs[base + 7]->unk0);
        }
        break;
    }
}

static void func_801B2730(func_801B3BDC_arg0 *arg0) {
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
                arg0->unk58[3].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_1;
            }
            if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
                arg0->unk58[4].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_2;
            }
            if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
                arg0->unk58[5].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_4;
            }
            arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
            if (arg0->unk2C != 0) {
                func_801B25E4(arg0);
            } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
                func_801B23E0(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
            }
        }
    }
    arg0->unk28 = (s32 *)rec;
}

static void func_801B29F0(func_801B3BDC_arg0 *arg0) {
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
                arg0->unk58[3].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_1;
            }
            if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
                arg0->unk58[4].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_2;
            }
            if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
                arg0->unk58[5].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_4;
            }
            arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
            if (arg0->unk2C != 0) {
                func_801B25E4(arg0);
            } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
                func_801B23E0(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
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
                arg0->unk58[3].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_1;
            }
            if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
                arg0->unk58[4].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_2;
            }
            if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
                arg0->unk58[5].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_4;
            }
            arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
            if (arg0->unk2C != 0) {
                func_801B25E4(arg0);
            } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
                func_801B23E0(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
            }
        }
    }
    arg0->unk28 = (s32 *)rec;
}

static POLY_FT3 *func_801B2EB8(func_801B3BDC_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3) {
    func_801B3BDC_arg0_unk58 *base;
    s32 i;

    if (!(arg0->unk24 & FUNC_801B3BDC_ARG0_UNK24_FLAG_2000)) {
        arg0->unk20 = arg0->unk1C + 2;
    }
    arg0->unk28 = (s32 *)((u8 *)arg0->unk1C + arg0->unk1C[0]); // unk1C[0] is an offset in bytes
    gte_func_801A0774(&arg0->unkB8);
    base = arg0->unk58;
    for (i = 0; i < D_801F06EC_COUNT; i++) {
        arg0->unkC8.ptrs[i] = &base[D_801F06EC[i]];
    }
    arg0->unk3C = arg1;
    arg0->unk40 = arg2;
    arg0->unk44 = arg3;
    arg0->unk28 += 2;
    if (*arg0->unk28 != 0) {
        func_801B2730(arg0);
    } else {
        arg0->unk28++;
    }
    if (*arg0->unk28 != 0) {
        func_801B29F0(arg0);
    } else {
        arg0->unk28++;
    }
    return arg0->unk44;
}

POLY_FT3 *func_801B2FD8(func_801B3BDC_arg0 *arg0, u32 *arg1, s32 arg2, POLY_FT3 *arg3) {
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
            arg0->unk58[3].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_1;
        }
        if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
            arg0->unk58[4].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_2;
        }
        if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
            arg0->unk58[5].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_4;
        }
        arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
        if (arg0->unk2C != 0) {
            func_801B25E4(arg0);
        } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
            func_801B23E0(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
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
            arg0->unk58[3].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_1;
        }
        if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
            arg0->unk58[4].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_2;
        }
        if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
            arg0->unk58[5].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_4;
        }
        arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
        if (arg0->unk2C != 0) {
            func_801B25E4(arg0);
        } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
            func_801B23E0(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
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
            arg0->unk58[3].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_1;
        }
        if (arg0->unk58[4].unkC != 0 && (arg0->unk58[4].unkC ^ arg0->unk58[5].unkC) < 0) {
            arg0->unk58[4].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_2;
        }
        if (arg0->unk58[5].unkC != 0 && (arg0->unk58[5].unkC ^ arg0->unk58[3].unkC) < 0) {
            arg0->unk58[5].unk8 = FUNC_801B3BDC_ARG0_UNK2C_FLAG_4;
        }
        arg0->unk2C = arg0->unk58[3].unk8 | arg0->unk58[4].unk8 | arg0->unk58[5].unk8;
        if (arg0->unk2C != 0) {
            func_801B25E4(arg0);
        } else if ((arg0->unk58[3].unkC | arg0->unk58[4].unkC | arg0->unk58[5].unkC) > 0) {
            func_801B23E0(arg0, &arg0->unk58[0].unk0, &arg0->unk58[1].unk0, &arg0->unk58[2].unk0);
        }
    }
    return arg0->unk44;
}

#ifdef NON_MATCHING
s32 func_801B3770(EffectMesh *arg0, func_801B3BDC_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4) {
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
    for (i = 0; i < D_801F06EC_COUNT; i++) {
        arg1->unkC8.ptrs[i] = &arg1->unk58[D_801F06EC[i]];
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
            gte_SetRotMatrix(D_801F4028);
            gte_SetTransMatrix(D_801F4028);
            // The packet pointer is passed around as a word.
            arg4 = (s32)func_801B2FD8(arg1, arg2, arg3, (POLY_FT3 *)arg4);
        }
    }
    return arg4;
}
#else
INCLUDE_ASM("asm/ovl/effect_165/nonmatchings/effect_165", func_801B3770);
#endif

static void func_801B3A2C(func_801B3BDC_arg0 *arg0, BattleEffectSlot *arg1) {
    struct EffectAttachment *attach = &arg1->unk060;
    MATRIX *mtx = &arg0->unkC8.mtx;

    if (!(arg1->flags & BATTLE_SLOT_FLAG_UNK20)) {
        D_800FA5F0 = func_800BC060(arg1, D_800FA5E8->unk4064, 16, D_800FA5F0);
    }
    *mtx = arg1->mtx;
    D_801F4028 = &D_800F02C8;
    func_800BD1B4(attach, mtx);
    // D_800F085C is a byte cursor reused here as this pointer type.
    arg0->unk4 = (SVECTOR *)D_800F085C;
    // Written as one word: the match needs the cast, or gcc loads D_800FA5F0 too early.
    *(s32 *)&arg0->unk10 = arg1->unk028.word;
    arg0->unk14 = arg1->unk07C;
    D_800FA5F0 = func_801B3770(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800BC420(attach);
    if (arg1->unk078 != NULL && !(arg1->flags & BATTLE_SLOT_FLAG_UNK200)) {
        attach = arg1->unk078;
        arg0->unk14 = -1;
        // A bug in the original: func_801B3770 has already overwritten this matrix with pointers.
        CompMatrix(mtx, &((func_801B3A2C_unk078 *)arg1->unk078)->unk24, mtx);
        func_800BD1B4(attach, mtx);
        D_800FA5F0 = func_801B3770(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
        func_800BC420(attach);
    }
}

static void func_801B3BDC(func_801B3BDC_arg0 *arg0, BattleEffectSlot *arg1, MATRIX *arg2) {
    struct EffectAttachment *attach = &arg1->unk060;

    func_800BD1B4(attach, &arg1->mtx);
    // Written as one word: the match needs the cast, or gcc loads D_800FA5F0 too early.
    *(s32 *)&arg0->unk10 = arg1->unk028.word;
    arg0->unk18 = 0;
    D_801F4028 = arg2;
    arg0->unk14 = arg1->unk07C;
    D_800FA5F0 = func_801B3770(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800BC420(attach);
}

static s32 func_801B3C80(s16 **arg0) {
    s32 value;

    value = *(*arg0)++;
    if (value < 0) {
        value = D_801F402E[-value];
    }
    return value;
}

void func_801B3CB4(s16 **arg0, SVECTOR *arg1) {
    arg1->vx = *(*arg0)++ * D_801F4134;
    arg1->vy = *(*arg0)++;
    arg1->vz = *(*arg0)++;
}

s32 func_801B3D04(s32 arg0, s32 arg1) {
    s32 start;
    s32 count;
    s32 i;

    start = arg0;
    if (arg1 > 0) {
        count = arg1 >> 8;
        for (i = 0; i < count; i++) {
            arg0 = rsin(arg0 / 4);
        }
    } else if (arg1 < 0) {
        arg1 = -arg1;
        count = arg1 >> 8;
        arg0 = ONE - arg0;
        for (i = 0; i < count; i++) {
            arg0 = rsin(arg0 / 4);
        }
        arg0 = ONE - arg0;
    } else {
        return arg0;
    }
    count = (arg1 & 0xFF) + 1;
    arg0 *= count;
    return (arg0 + start * (256 - count)) >> 8;
}

static s32 func_801B3DFC(func_801B3DFC_arg0 *arg0) {
    MATRIX m;
    VECTOR unused; // never used, but the stack frame only has the original's size with it
    func_801B3DFC_work *work;
    SVECTOR *other;
    VECTOR *delta;
    func_800C71D8_arg1 *points;
    s32 i;
    s32 count;
    s32 value;
    u16 command;

    work = func_800B3698(sizeof(func_801B3DFC_work));
    other = &work->unk8;
    delta = &work->unk10;
    points = &work->unk20;
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        if (arg0->unkC == 0) {
            D_801F4050.unk2 = D_801F40C0.unk2 = 0;
        }
        while (D_801F4050.unk2 == 0 || D_801F40C0.unk2 == 0) {
            command = *arg0->unk14++;
            if (command & FUNC_801B3DFC_FLAG_40) {
                D_801F412C = &D_801F4050;
                D_801F4130 = &D_801F40C0;
            } else {
                D_801F412C = &D_801F40C0;
                D_801F4130 = &D_801F4050;
            }
            D_801F412C->unk0 = command & ~(FUNC_801B3DFC_FLAG_40 | FUNC_801B3DFC_FLAG_80);
            switch (D_801F412C->unk0) {
            case 0:
                D_801F412C->unk2 = func_801B3C80(&arg0->unk14);
                break;
            case 1:
                func_801B3CB4(&arg0->unk14, &D_801F412C->unk10);
                break;
            case 2:
                D_801F412C->unk2 = func_801B3C80(&arg0->unk14);
                func_801B3CB4(&arg0->unk14, &work->unk0);
                D_801F412C->unk20.vx = (work->unk0.vx - D_801F412C->unk10.vx) / D_801F412C->unk2;
                D_801F412C->unk20.vy = (work->unk0.vy - D_801F412C->unk10.vy) / D_801F412C->unk2;
                D_801F412C->unk20.vz = (work->unk0.vz - D_801F412C->unk10.vz) / D_801F412C->unk2;
                break;
            case 3:
                D_801F412C->unk2 = func_801B3C80(&arg0->unk14);
                D_801F412C->unk28 = *arg0->unk14++;
                D_801F412C->unk8 = ONE / D_801F412C->unk2;
                D_801F412C->unk4 = 0;
                D_801F412C->unk18.vx = D_801F412C->unk10.vx;
                D_801F412C->unk18.vy = D_801F412C->unk10.vy;
                D_801F412C->unk18.vz = D_801F412C->unk10.vz;
                func_801B3CB4(&arg0->unk14, &work->unk0);
                D_801F412C->unk20.vx = work->unk0.vx - D_801F412C->unk10.vx;
                D_801F412C->unk20.vy = work->unk0.vy - D_801F412C->unk10.vy;
                D_801F412C->unk20.vz = work->unk0.vz - D_801F412C->unk10.vz;
                break;
            case 4:
                D_801F412C->unk2 = func_801B3C80(&arg0->unk14);
                // The script word goes through i because the code doesn't match with another local.
                i = *arg0->unk14++;
                D_801F412C->unk28 = i & 0xFFF0;
                D_801F412C->unk2A = i & 0xF;
                D_801F412C->unk8 = ONE / D_801F412C->unk2;
                D_801F412C->unk4 = 0;
                D_801F412C->unk2C[0] = D_801F412C->unk10;
                for (i = 1; i <= D_801F412C->unk2A; i++) {
                    func_801B3CB4(&arg0->unk14, &D_801F412C->unk2C[i]);
                }
                break;
            case 5:
                work->unk0.vx = D_801F4130->unk10.vx - D_801F412C->unk10.vx;
                work->unk0.vy = D_801F4130->unk10.vy - D_801F412C->unk10.vy;
                work->unk0.vz = D_801F4130->unk10.vz - D_801F412C->unk10.vz;
                value = work->unk0.vx * work->unk0.vx + work->unk0.vy * work->unk0.vy + work->unk0.vz * work->unk0.vz;
                D_801F412C->unk4 = SquareRoot0(value);
                D_801F412C->unk18 = D_801F412C->unk10;
                D_801F412C->unk2 = func_801B3C80(&arg0->unk14);
                func_801B3CB4(&arg0->unk14, &work->unk0);
                D_801F412C->unk20.vx = (work->unk0.vx - D_801F412C->unk10.vx) / D_801F412C->unk2;
                D_801F412C->unk20.vy = (work->unk0.vy - D_801F412C->unk10.vy) / D_801F412C->unk2;
                D_801F412C->unk20.vz = (work->unk0.vz - D_801F412C->unk10.vz) / D_801F412C->unk2;
                switch (D_801F4130->unk0) {
                case 2:
                    other->vx = D_801F4130->unk10.vx + D_801F4130->unk20.vx * D_801F412C->unk2;
                    other->vy = D_801F4130->unk10.vy + D_801F4130->unk20.vy * D_801F412C->unk2;
                    other->vz = D_801F4130->unk10.vz + D_801F4130->unk20.vz * D_801F412C->unk2;
                    break;
                case 3:
                    other->vx = D_801F4130->unk18.vx + D_801F4130->unk20.vx;
                    other->vy = D_801F4130->unk18.vy + D_801F4130->unk20.vy;
                    other->vz = D_801F4130->unk18.vz + D_801F4130->unk20.vz;
                    break;
                case 4:
                    *other = D_801F412C->unk2C[D_801F412C->unk2A];
                    break;
                default:
                    *other = D_801F4130->unk10;
                    break;
                }
                work->unk0.vx -= other->vx;
                work->unk0.vy -= other->vy;
                work->unk0.vz -= other->vz;
                value = work->unk0.vx * work->unk0.vx + work->unk0.vy * work->unk0.vy + work->unk0.vz * work->unk0.vz;
                D_801F412C->unk8 = (SquareRoot0(value) - D_801F412C->unk4) / D_801F412C->unk2;
                break;
            case 6:
                D_800FA500 = *arg0->unk14++;
                break;
            case 7:
                D_801F412C->unk2 = func_801B3C80(&arg0->unk14);
                D_801F412C->unk4 = *arg0->unk14++ - D_800FA500;
                D_801F412C->unk28 = D_800FA500;
                D_801F412C->unk8 = D_801F412C->unk2;
                break;
            case 8:
                D_800F02A0 = *arg0->unk14++ * D_801F4134;
                break;
            case 9:
                D_801F412C->unk2 = func_801B3C80(&arg0->unk14);
                D_801F412C->unk4 = *arg0->unk14++ * D_801F4134 - D_800F02A0;
                D_801F412C->unk28 = D_800F02A0;
                D_801F412C->unk8 = D_801F412C->unk2;
                break;
            case 10:
                D_801F412C->unk10 = (command & FUNC_801B3DFC_FLAG_40) ? D_800E3D70 : D_800E3D78;
                TransposeMatrix(arg0->unk18, &m);
                D_801F412C->unk10.vx -= arg0->unk18->t[0];
                D_801F412C->unk10.vy -= arg0->unk18->t[1];
                D_801F412C->unk10.vz -= arg0->unk18->t[2];
                ApplyMatrixSV(&m, &D_801F412C->unk10, &D_801F412C->unk10);
                break;
            default:
                func_800B36B8(sizeof(func_801B3DFC_work));
                return 2;
            }
        }
        D_801F412C = &D_801F4050;
        D_801F4130 = &D_801F40C0;
        for (i = 0; i < 2; i++) {
            switch (D_801F412C->unk0) {
            case 0:
            case 1:
                break;
            case 2:
                D_801F412C->unk10.vx += D_801F412C->unk20.vx;
                D_801F412C->unk10.vy += D_801F412C->unk20.vy;
                D_801F412C->unk10.vz += D_801F412C->unk20.vz;
                break;
            case 3:
                D_801F412C->unk4 += D_801F412C->unk8;
                value = func_801B3D04(D_801F412C->unk4, D_801F412C->unk28);
                D_801F412C->unk10.vx = D_801F412C->unk18.vx + (D_801F412C->unk20.vx * value >> 12);
                D_801F412C->unk10.vy = D_801F412C->unk18.vy + (D_801F412C->unk20.vy * value >> 12);
                D_801F412C->unk10.vz = D_801F412C->unk18.vz + (D_801F412C->unk20.vz * value >> 12);
                break;
            case 4:
                D_801F412C->unk4 += D_801F412C->unk8;
                value = func_801B3D04(D_801F412C->unk4, D_801F412C->unk28);
                count = D_801F412C->unk2A + 1;
                func_800C7134(count, D_801F412C->unk2C, points->unk0);
                func_800C71D8(count, points, &D_801F412C->unk10, value);
                break;
            case 5:
                D_801F412C->unk18.vx += D_801F412C->unk20.vx;
                D_801F412C->unk18.vy += D_801F412C->unk20.vy;
                D_801F412C->unk18.vz += D_801F412C->unk20.vz;
                D_801F412C->unk4 += D_801F412C->unk8;
                delta->vx = D_801F4130->unk10.vx - D_801F412C->unk18.vx;
                delta->vy = D_801F4130->unk10.vy - D_801F412C->unk18.vy;
                delta->vz = D_801F4130->unk10.vz - D_801F412C->unk18.vz;
                VectorNormalS(delta, &work->unk0);
                D_801F412C->unk10.vx = D_801F4130->unk10.vx - (work->unk0.vx * D_801F412C->unk4 >> 12);
                D_801F412C->unk10.vy = D_801F4130->unk10.vy - (work->unk0.vy * D_801F412C->unk4 >> 12);
                D_801F412C->unk10.vz = D_801F4130->unk10.vz - (work->unk0.vz * D_801F412C->unk4 >> 12);
                break;
            case 7:
                count = D_801F412C->unk4 * (D_801F412C->unk8 - D_801F412C->unk2 + 1) / D_801F412C->unk8;
                D_800FA500 = D_801F412C->unk28 + count;
                break;
            case 9:
                count = D_801F412C->unk4 * (D_801F412C->unk8 - D_801F412C->unk2 + 1) / D_801F412C->unk8;
                D_800F02A0 = D_801F412C->unk28 + count;
                break;
            }
            D_801F412C->unk2--;
            D_801F412C = &D_801F40C0;
            D_801F4130 = &D_801F4050;
        }
    }
    D_801F4138 = D_800E3D70;
    D_801F4140 = D_800E3D78;
    ApplyMatrixSV(arg0->unk18, &D_801F4050.unk10, &work->unk0);
    work->unk0.vx += arg0->unk18->t[0];
    work->unk0.vy += arg0->unk18->t[1];
    work->unk0.vz += arg0->unk18->t[2];
    ApplyMatrixSV(arg0->unk18, &D_801F40C0.unk10, other);
    other->vx += arg0->unk18->t[0];
    other->vy += arg0->unk18->t[1];
    other->vz += arg0->unk18->t[2];
    D_800E3D70 = work->unk0;
    D_800E3D78 = *other;
    func_800B36B8(sizeof(func_801B3DFC_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        // Returning here as well keeps the instructions the same as the original's.
        return 0;
    }
    return 0;
}

void func_801B4CDC(s16 *arg0, MATRIX *arg1, BattleEffectSlot *arg2) {
    func_801B3DFC_arg0 *task;

    task = func_800B2A84(&D_801F1770, func_801B3DFC);
    task->unkC = 0;
    task->unkE = 0;
    task->unk14 = arg0;
    task->unk18 = arg1;
    task->unk1C = arg2;
    D_801F4134 = 1;
}

static void func_801B4D4C(s32 (*arg0)(D_801F1770_Node *)) {
    D_801F1770_Node *task;

    task = func_800B2A84(&D_801F1770, arg0);
    task->unkC = 0;
    task->unkE = 0;
}

void func_801B4D78(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 1;
    }
}

void func_801B4DA8(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 0;
    }
}

static s32 func_801B4DDC(D_801F1770_Node *arg0) {
    func_800C6DB4(arg0->unk18 / arg0->unkE * arg0->unkC + 0x800, 0);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC < arg0->unkE) {
        return 0;
    }
    if (arg0->unk1A != 0) {
        func_801B4DA8();
    }
    return 2;
}

static s32 func_801B4EAC(D_801F1770_Node *arg0) {
    func_800C6DB4(arg0->unk18 - arg0->unk18 / arg0->unkE * arg0->unkC, 0);
    if (arg0->unkC == 0 && arg0->unk1A != 0) {
        func_801B4D78();
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC < arg0->unkE) {
        return 0;
    }
    func_800C6DB4(0, 0);
    return 2;
}

static void func_801B4F98(void) {
    D_801F1770_Node *task;

    task = func_800B2A84(&D_801F1770, func_801B4DDC);
    task->unkC = 0;
    task->unkE = 16;
    task->unk18 = 0x800;
    task->unk1A = 1;
}

static void func_801B4FDC(void) {
    D_801F1770_Node *task;

    task = func_800B2A84(&D_801F1770, func_801B4EAC);
    task->unkC = 0;
    task->unkE = 16;
    task->unk18 = 0x800;
    task->unk1A = 1;
}

static void func_801B5020(s32 arg0, float *arg1, float *arg2, float *arg3) {
    float *widths;
    float *slopes;
    float ratio;
    s32 i;

    widths = func_800B3698(FUNC_801B5608_POINTS * sizeof(float));
    slopes = &widths[arg0];
    arg3[0] = arg3[arg0 - 1] = 0;
    for (i = 0; i < arg0 - 1; i++) {
        widths[i] = arg1[i + 1] - arg1[i];
        slopes[i + 1] = (arg2[i + 1] - arg2[i]) / widths[i];
    }
    arg3[1] = slopes[2] - slopes[1] - widths[0] * arg3[0];
    slopes[1] = 2 * (arg1[2] - arg1[0]);
    for (i = 1; i < arg0 - 2; i++) {
        ratio = widths[i] / slopes[i];
        arg3[i + 1] = slopes[i + 2] - slopes[i + 1] - arg3[i] * ratio;
        slopes[i + 1] = 2 * (arg1[i + 2] - arg1[i]) - widths[i] * ratio;
    }
    arg3[arg0 - 2] -= widths[arg0 - 2] * arg3[arg0 - 1];
    for (i = arg0 - 2; i > 0; i--) {
        arg3[i] = (arg3[i] - widths[i] * arg3[i + 1]) / slopes[i];
    }
    func_800B36B8(FUNC_801B5608_POINTS * sizeof(float));
}

static void func_801B5308(float *arg0, float *arg1, float *arg2, s16 arg3, s16 arg4, float *arg5) {
    float from;
    float to;
    float b;
    float c;
    s32 last;

    to = arg1[arg3 + 1];
    arg4--;
    last = arg4;
    arg5[last] = to;
    from = arg1[arg3];
    *arg5++ = from;
    if (last < 2) {
        return;
    }
    c = arg0[arg3 + 1] - arg0[arg3];
    c = c * c;
    b = 2 * arg1[arg3] + arg1[arg3 + 1] - c * (2 * arg2[arg3] + arg2[arg3 + 1]);
    c = arg1[arg3] + 2 * arg1[arg3 + 1] - c * (arg2[arg3] + 2 * arg2[arg3 + 1]);
    to = (to + b - c - from) / last / last / last;
    c = (c - 2 * b + from * 3) / last / last;
    b = (b - from * 3) / last;
    b = b - (c - to);
    to = to * 6;
    c = c + (c - to);
    while (arg4 > 0) {
        c += to;
        b += c;
        from += b;
        *arg5++ = from;
        arg4--;
    }
}

static void func_801B5608(s32 arg0, SVECTOR *arg1, s32 arg2, SVECTOR *arg3) {
    func_801B5608_work *work;
    s32 last;
    s32 i;

    work = func_800B3698(sizeof(func_801B5608_work));
    last = arg0 - 1;
    for (i = 0; i < arg0; i++) {
        work->unk0[i] = i;
        work->unk44[i] = arg1[i].vx;
    }
    func_801B5020(arg0, work->unk0, work->unk44, work->unk88);
    for (i = 0; i < last; i++) {
        func_801B5308(work->unk0, work->unk44, work->unk88, i, arg2 / last + 1, &work->unkCC[arg2 / last * i]);
    }
    for (i = 0; i < arg2; i++) {
        arg3[i].vx = work->unkCC[i];
    }
    for (i = 0; i < arg0; i++) {
        work->unk44[i] = arg1[i].vy;
    }
    func_801B5020(arg0, work->unk0, work->unk44, work->unk88);
    for (i = 0; i < last; i++) {
        func_801B5308(work->unk0, work->unk44, work->unk88, i, arg2 / last + 1, &work->unkCC[arg2 / last * i]);
    }
    for (i = 0; i < arg2; i++) {
        arg3[i].vy = work->unkCC[i];
    }
    for (i = 0; i < arg0; i++) {
        work->unk44[i] = arg1[i].vz;
    }
    func_801B5020(arg0, work->unk0, work->unk44, work->unk88);
    for (i = 0; i < last; i++) {
        func_801B5308(work->unk0, work->unk44, work->unk88, i, arg2 / last + 1, &work->unkCC[arg2 / last * i]);
    }
    for (i = 0; i < arg2; i++) {
        arg3[i].vz = work->unkCC[i];
    }
    func_800B36B8(sizeof(func_801B5608_work));
}

static void func_801B5998(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    EffectJoint *joint;

    if (arg1 >= EFFECT_SKELETON_UNK_F0) {
        arg1 = skeleton->unk004[arg1 - EFFECT_SKELETON_UNK_F0];
    }
    joint = &joints[arg1];
    arg2->vx = arg2->vy = 0;
    arg2->vz = -ONE;
    ApplyMatrixLV(&joint->mtx, arg2, arg2);
    VectorNormal(arg2, arg2);
    arg3->vx = joint->mtx.t[0];
    arg3->vy = joint->mtx.t[1];
    arg3->vz = joint->mtx.t[2];
}

static void func_801B5A50(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    MATRIX mtx;

    if (arg0->unk078 != NULL) {
        func_801B5998(arg0->unk078, arg1, arg2, arg3);
        CompMatrix(&arg0->mtx, &((func_801B5A50_unk078 *)arg0->unk078)->unk24, &mtx);
        ApplyMatrixLV(&mtx, arg2, arg2);
        VectorNormal(arg2, arg2);
        ApplyMatrixSV(&mtx, arg3, arg3);
        arg3->vx += mtx.t[0];
        arg3->vy += mtx.t[1];
        arg3->vz += mtx.t[2];
    }
}

static s32 func_801B5B1C(D_801F1770_Node *arg0) {
    func_801B5B1C_work *work;
    func_801B5B1C_packet *prim;
    func_801B5B1C_packet *next;
    s32 count; // also holds the depth cue, which the match needs
    s32 i;
    s32 j;

    work = func_800B3698(sizeof(func_801B5B1C_work));
    func_801B5A50(&D_800EF2D0[D_801F0938], 1, &work->unk30, &work->unk20);
    work->unk28.vx = work->unk20.vx + (work->unk30.vx * 666 >> 12);
    work->unk28.vy = work->unk20.vy + (work->unk30.vy * 666 >> 12);
    work->unk28.vz = work->unk20.vz + (work->unk30.vz * 666 >> 12);
    j = arg0->unkC % D_801F1840_COUNT;
    D_801F1840[j].unk0 = 1;
    D_801F1840[j].unk4 = work->unk20;
    D_801F1840[j].unkC = work->unk28;
    if (arg0->unkC < 296) {
        count = D_801F1840_COUNT;
    } else {
        count = 302 - arg0->unkC;
    }
    for (i = 0; i < count; i++) {
        if (D_801F1840[j].unk0 == 0) {
            break;
        }
        D_801F18C0[i] = D_801F1840[j].unk4;
        D_801F1900[i] = D_801F1840[j].unkC;
        j--;
        if (j < 0) {
            j = D_801F1840_COUNT - 1;
        }
    }
    if (i >= 2) {
        func_801B5608(i, D_801F18C0, D_801F1940_COUNT, D_801F1940);
        func_801B5608(i, D_801F1900, D_801F1940_COUNT, D_801F1A40);
        D_801F1B40 = D_801F1A40[0];
        D_801F1B60.vx = D_801F1A40[0].vx - D_801F1A40[1].vx;
        D_801F1B60.vy = D_801F1A40[0].vy - D_801F1A40[1].vy;
        D_801F1B60.vz = D_801F1A40[0].vz - D_801F1A40[1].vz;
        VectorNormal(&D_801F1B60, &D_801F1B60);
        D_801F1B48 = D_801F1940[0];
        D_801F1B70.vx = D_801F1B40.vx - D_801F1B48.vx;
        D_801F1B70.vy = D_801F1B40.vy - D_801F1B48.vy;
        D_801F1B70.vz = D_801F1B40.vz - D_801F1B48.vz;
        VectorNormal(&D_801F1B70, &D_801F1B70);
        SetRotMatrix(&D_800F02C8);
        SetTransMatrix(&D_800F02C8);
        SetFarColor(0, 0, 0);
        work->unk14 = 0x3A903030; // POLY_G4 with the semi-transparency bit, and its colour
        work->unk1C = 0x3A903030;
        prim = (func_801B5B1C_packet *)D_801F1788; // the packet buffer holds every kind of packet
        next = prim + 1;
        for (j = 0; j < D_801F1940_COUNT - 2; j++) {
            work->unk10 = work->unk14;
            prim->tag = 8 << 24;
            gte_ldv3(&D_801F1940[j], &D_801F1940[j + 1], &D_801F1A40[j]);
            gte_rtpt();
            gte_stflg(&work->unkC);
            if (!(work->unkC & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
                gte_stsxy3(&prim->unk8, &prim->unk10, &prim->unk18);
                gte_ldv0(&D_801F1A40[j + 1]);
                gte_rtps();
                count = (j << 12) / 30;
                gte_stsxy(&prim->unk20);
                gte_avsz4();
                gte_stotz(&work->unk8);
                gte_lddp(count);
                gte_ldrgb(&work->unk1C);
                gte_dpcs();
                gte_strgb(&work->unk14);
                *(s32 *)&prim->unk4 = *(s32 *)&prim->unk14 = work->unk10;
                *(s32 *)&prim->unkC = *(s32 *)&prim->unk1C = work->unk14;
                addPrim(&D_800FA5E8->ot[work->unk8 >> 2], prim);
                next->tag = 8 << 24;
                next->unk4 = next->unkC = 0x3A000000;
                next->unk14 = work->unk10;
                next->unk1C = work->unk14;
                next->unk8 = prim->unk8;
                next->unk10 = prim->unk10;
                next->unk18 = prim->unk18;
                next->unk20 = prim->unk20;
                addPrim(&D_800FA5E8->ot[work->unk8 >> 2], next);
                prim += 2;
                next += 2;
            }
        }
        D_801F1788 = (u8 *)next;
    }
    func_800B36B8(sizeof(func_801B5B1C_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 301) * 2;
}

static void func_801B6188(void) {
    D_801F1770_Node *task;
    s32 i;

    task = func_800B2A84(&D_801F1770, func_801B5B1C);
    task->unkC = 0;
    for (i = 0; i < D_801F1840_COUNT; i++) {
        D_801F1840[i].unk0 = 0;
    }
}

static void func_801B61D8(void) {
    VECTOR dir;

    func_801B5A50(&D_800EF2D0[D_801F0938], 1, &dir, &D_801F1798);
    D_801F1798.vx += dir.vx * 380 >> 12;
    D_801F1798.vy += dir.vy * 380 >> 12;
    D_801F1798.vz += dir.vz * 380 >> 12;
}

static s32 func_801B62B8(D_801F1770_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    func_801B1C70_arg0 *mesh;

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
    mesh = func_800B3698(sizeof(func_801B1C70_arg0));
    mesh->unk0 = D_801EEE98;
    mesh->unk20 = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    mesh->unk8.word = 0;
    mesh->unk18.x = 64;
    mesh->unk18.y = 0;
    mesh->unk18.w = 64;
    mesh->unk18.h = 128;
    mesh->unk10 = 0;
    mesh->unk14 = arg0->unkC * 16;
    if (arg0->unkC < 8) {
        mesh->unkC = ONE - (arg0->unkC << 9);
        mesh->unk20 |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    mesh->unk24 = 0x808080;
    D_801F1788 = (u8 *)func_801B1C70(mesh, D_800FA5E8->ot, 2, (func_801B1C70_prim *)D_801F1788);
    func_800B36B8(sizeof(func_801B1C70_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk20 += arg0->unk22;
    arg0->unk22 -= arg0->unk22 / 32;
    arg0->unkC++;
    return (arg0->unkC >= 60) * 2;
}

static void func_801B647C(void) {
    D_801F1770_Node *task;

    func_800B3960(&D_800EF2D0[D_801F0938], FUNC_800B3960_UNK_F1, 0, &D_801F17B0);
    task = func_800B2A84(&D_801F1770, func_801B62B8);
    task->unkC = 0;
    task->unk10.vx = D_801F17B0.vx;
    task->unk10.vy = 0;
    task->unk10.vz = D_801F17B0.vz;
    task->unk18 = rand() % 4096;
    task->unk1C = 0x1800;
    task->unk20 = task->unk22 = 0x100;
}

static s32 func_801B6554(D_801F1770_Node *arg0) {
    func_801B6554_work *work;
    BattleEffectPrim *prim;
    s32 id;
    s32 j;
    D_801F1B90_Entry *entries = D_801F1B90;

    work = func_800B3698(sizeof(func_801B6554_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 49) {
        work->rot = arg0->unk10;
        if (arg0->unkC % 8 == 1) {
            for (j = 0; j < D_801F1B90_COUNT; j++) {
                if (entries[j].unk0 == 0) {
                    break;
                }
            }
            if (j < D_801F1B90_COUNT) {
                entries[j].unk0 = arg0->unkE;
                entries[j].unk4 = 0;
                entries[j].unk8 = work->rot;
                entries[j].unk10.vx = entries[j].unk10.vy = 0x600;
            }
        }
    }
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801EA6F0;
    prim->unk08.word = 0;
    work->m = D_800F02C8;
    id = arg0->unkE;
    work->rot.vx = work->rot.vy = work->rot.vz = 0;
    for (j = 0; j < D_801F1B90_COUNT; j++) {
        if (entries[j].unk0 == id) {
            RotMatrixYXZ(&work->rot, &work->turn);
            work->turn.t[0] = entries[j].unk8.vx;
            work->turn.t[1] = entries[j].unk8.vy;
            work->turn.t[2] = entries[j].unk8.vz;
            work->dir.vx = work->dir.vy = work->dir.vz = entries[j].unk10.vx;
            ScaleMatrix(&work->turn, &work->dir);
            CompMatrix(&work->m, &work->turn, &work->turn);
            SetRotMatrix(&work->turn);
            SetTransMatrix(&work->turn);
            prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
            if (entries[j].unk4 >= 4) {
                prim->depth = (entries[j].unk4 - 4) * 409;
                prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
            }
            D_801F1788 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801F1788);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if (entries[j].unk4 >= 14) {
                    entries[j].unk0 = 0;
                } else {
                    entries[j].unk4++;
                    entries[j].unk10.vx += entries[j].unk10.vy;
                    entries[j].unk10.vy -= entries[j].unk10.vy / 5;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleEffectPrim));
    func_800B36B8(sizeof(func_801B6554_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC < 58) {
        return 0;
    }
    for (j = 0; j < D_801F1B90_COUNT; j++) {
        if (entries[j].unk0 == id) {
            entries[j].unk0 = 0;
        }
    }
    return 2;
}

static s32 func_801B6918(D_801F1770_Node *arg0) {
    func_801B6554_work *work;
    BattleEffectPrim *prim;
    s32 id;
    s32 j;
    D_801F1B90_Entry *entries = D_801F1B90;

    work = func_800B3698(sizeof(func_801B6554_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 49) {
        work->rot = arg0->unk10;
        if (arg0->unkC % 10 == 2) {
            for (j = 0; j < D_801F1B90_COUNT; j++) {
                if (entries[j].unk0 == 0) {
                    break;
                }
            }
            if (j < D_801F1B90_COUNT) {
                entries[j].unk0 = arg0->unkE;
                entries[j].unk4 = 0;
                entries[j].unk8 = work->rot;
                entries[j].unk8.vy += rand() % 1200 - 600;
                entries[j].unk10.vx = entries[j].unk10.vz = (rand() % 1536 + 0x800) / 8;
                entries[j].unk10.vy = rand() % 1536 + 0x300;
                entries[j].unk8.pad = rand() % 2048;
                entries[j].unk10.pad = rand() % 60 + 20;
            }
        }
    }
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801ED220;
    prim->unk08.word = 0;
    work->m = D_800F02C8;
    id = arg0->unkE;
    work->rot.vx = work->rot.vz = 0;
    for (j = 0; j < D_801F1B90_COUNT; j++) {
        if (entries[j].unk0 == id) {
            work->rot.vy = entries[j].unk8.pad;
            RotMatrixYXZ(&work->rot, &work->turn);
            work->turn.t[0] = entries[j].unk8.vx;
            work->turn.t[1] = entries[j].unk8.vy;
            work->turn.t[2] = entries[j].unk8.vz;
            work->dir.vx = work->dir.vz = entries[j].unk10.vx;
            work->dir.vy = entries[j].unk10.vy;
            ScaleMatrix(&work->turn, &work->dir);
            CompMatrix(&work->m, &work->turn, &work->turn);
            SetRotMatrix(&work->turn);
            SetTransMatrix(&work->turn);
            prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
            if (entries[j].unk4 < 6) {
                prim->depth = ONE - entries[j].unk4 * 682;
                prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
            } else if (entries[j].unk4 >= 8) {
                prim->depth = (entries[j].unk4 - 8) * 409;
                prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
            }
            D_801F1788 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801F1788);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if (entries[j].unk4 >= 18) {
                    entries[j].unk0 = 0;
                } else {
                    entries[j].unk4++;
                    entries[j].unk10.vx += entries[j].unk10.vz;
                    entries[j].unk8.pad += entries[j].unk10.pad;
                    entries[j].unk10.vz -= entries[j].unk10.vz / 24;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleEffectPrim));
    func_800B36B8(sizeof(func_801B6554_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC < 58) {
        return 0;
    }
    for (j = 0; j < D_801F1B90_COUNT; j++) {
        if (entries[j].unk0 == id) {
            entries[j].unk0 = 0;
        }
    }
    return 2;
}

static s32 func_801B6E68(D_801F1770_Node *arg0) {
    func_801B6E68_work *work;
    BattleSpritePrim *prim;
    s32 id;
    s32 i;
    s32 j;
    D_801F1B90_Entry *entries = D_801F1B90;

    work = func_800B3698(sizeof(func_801B6E68_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 49) {
        if (arg0->unkC % 6 == 1) {
            for (j = 0; j < D_801F1B90_COUNT; j++) {
                if (entries[j].unk0 == 0) {
                    break;
                }
            }
            if (j < D_801F1B90_COUNT) {
                entries[j].unk0 = arg0->unkE;
                entries[j].unk4 = 0;
                entries[j].unk6 = rand() % 576 + 0x380;
                func_800B3960(&D_800EF2D0[D_801F0938], 0x13, 0x1000, &entries[j].unk8);
                entries[j].unk8.vx += rand() % 160 - 80;
                entries[j].unk8.vy += rand() % 160 - 80;
                entries[j].unk8.vz += rand() % 160 - 80;
            }
            for (j++; j < D_801F1B90_COUNT; j++) {
                if (entries[j].unk0 == 0) {
                    break;
                }
            }
            if (j < D_801F1B90_COUNT) {
                entries[j].unk0 = arg0->unkE;
                entries[j].unk4 = 0;
                entries[j].unk6 = rand() % 576 + 0x380;
                func_800B3960(&D_800EF2D0[D_801F0938], 0x14, 0x1000, &entries[j].unk8);
                entries[j].unk8.vx += rand() % 160 - 80;
                entries[j].unk8.vy += rand() % 160 - 80;
                entries[j].unk8.vz += rand() % 160 - 80;
            }
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801E2674;
    prim->flags = 0;
    work->m = D_800F02C8;
    gte_SetLightMatrix(&work->m);
    gte_func_801ABBD8_ldbk(&work->m);
    id = arg0->unkE;
    for (j = 0; j < D_801F1B90_COUNT; j++) {
        if (entries[j].unk0 == id) {
            gte_ldv0(&entries[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(entries[j].unk6);
            prim->frame = entries[j].unk4;
            gte_stlvnl(&work->pos);
            VectorNormal(&work->pos, &work->dir);
            i = -(entries[j].unk6 >> 3);
            work->pos.vx += work->dir.vx * i >> 12;
            work->pos.vy += work->dir.vy * i >> 12;
            work->pos.vz += work->dir.vz * i >> 12;
            gte_SetTransVector(&work->pos);
            D_801F1788 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801F1788);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)prim->nextOffset < 0) {
                    entries[j].unk0 = 0;
                } else {
                    entries[j].unk4++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801B6E68_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC < 58) {
        return 0;
    }
    for (j = 0; j < D_801F1B90_COUNT; j++) {
        if (entries[j].unk0 == id) {
            entries[j].unk0 = 0;
        }
    }
    return 2;
}

static void func_801B74C8(void) {
    D_801F1770_Node *task;

    task = func_800B2A84(&D_801F1770, func_801B6554);
    task->unkC = 0;
    task->unkE = D_801F178C++;
    task->unk10.vx = D_801F17B0.vx;
    task->unk10.vy = 0;
    task->unk10.vz = D_801F17B0.vz;
    task = func_800B2A84(&D_801F1770, func_801B6918);
    task->unkC = 0;
    task->unkE = D_801F178C++;
    task->unk10 = D_801F17B0;
    task = func_800B2A84(&D_801F1770, func_801B6E68);
    task->unkC = 0;
    task->unkE = D_801F178C++;
}

static s32 func_801B75BC(D_801F1770_Node *arg0) {
    func_801B75BC_work *work;
    BattleSpritePrim *prim;
    s32 id;
    s32 i;
    s32 j;
    D_801F1B90_Entry *entries = D_801F1B90;

    work = func_800B3698(sizeof(func_801B75BC_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 14) {
        for (j = 0; j < 1; j++) {
            for (j = 0; j < D_801F1B90_COUNT; j++) {
                if (entries[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801F1B90_COUNT) {
                break;
            }
            func_800B3960(&D_800EF2D0[D_801F0938], 0x13, 0xE00, &work->unk0);
            func_800B3960(&D_800EF2D0[D_801F0938], 0x13, 0xE00, &work->unk8);
            if (work->unk0.vy > work->unk8.vy) {
                work->unk0 = work->unk8;
            }
            if (work->unk0.vy >= -49) {
                entries[j].unk0 = arg0->unkE;
                entries[j].unk4 = 0;
                entries[j].unk6 = rand() % 576 + 0x380;
                entries[j].unk8 = work->unk0;
                entries[j].unk8.vx += rand() % 160 - 80;
                entries[j].unk8.vy += rand() % 160 - 80;
                entries[j].unk8.vz += rand() % 160 - 80;
            }
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801E2674;
    prim->flags = 0;
    work->m = D_800F02C8;
    gte_SetLightMatrix(&work->m);
    gte_func_801ABBD8_ldbk(&work->m);
    id = arg0->unkE;
    for (j = 0; j < D_801F1B90_COUNT; j++) {
        if (entries[j].unk0 == id) {
            gte_ldv0(&entries[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(entries[j].unk6);
            prim->frame = entries[j].unk4;
            gte_stlvnl(&work->pos);
            VectorNormal(&work->pos, &work->dir);
            i = -(entries[j].unk6 >> 3);
            work->pos.vx += work->dir.vx * i >> 12;
            work->pos.vy += work->dir.vy * i >> 12;
            work->pos.vz += work->dir.vz * i >> 12;
            gte_SetTransVector(&work->pos);
            D_801F1788 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801F1788);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)prim->nextOffset < 0) {
                    entries[j].unk0 = 0;
                } else {
                    entries[j].unk4++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801B75BC_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 14) * 2;
}

static void func_801B7AB8(void) {
    D_801F1770_Node *task;

    task = func_800B2A84(&D_801F1770, func_801B75BC);
    task->unkC = 0;
    task->unkE = D_801F178C++;
}

static s32 func_801B7AF8(D_801F1770_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    func_800C96E4(&arg0->unk10, 0, -(arg0->unk1C >> 3));
    SetRotMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801E6E0C;
    *(s32 *)&prim->unk08.cv = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    D_801F1788 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801F1788);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 16) {
        arg0->unk1C += arg0->unk1E;
        arg0->unk1E -= arg0->unk1E / 32;
    }
    arg0->unkC++;
    return (arg0->unkC >= 48) * 2;
}

static void func_801B7C3C(void) {
    D_801F1770_Node *task;

    func_801B61D8();
    task = func_800B2A84(&D_801F1770, func_801B7AF8);
    task->unkC = 0;
    task->unk10 = D_801F1798;
    task->unk1C = task->unk1E = 149;
}

static s32 func_801B7CA4(D_801F1770_Node *arg0) {
    func_801B6554_work *work;
    BattleEffectPrim *prim;
    s32 id;
    s32 j;
    D_801F1B90_Entry *entries = D_801F1B90;

    work = func_800B3698(sizeof(func_801B6554_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 35) {
        if (arg0->unkC % 3 == 1) {
            for (j = 0; j < D_801F1B90_COUNT; j++) {
                if (entries[j].unk0 == 0) {
                    break;
                }
            }
            if (j < D_801F1B90_COUNT) {
                entries[j].unk0 = arg0->unkE;
                entries[j].unk4 = 0;
                entries[j].unk6 = rand() % 12288 + 0x1000;
                entries[j].unk8.vz = 0;
                entries[j].unk8.pad = 0x80;
                entries[j].unk10.vz = rand() % 4096;
                entries[j].unk10.pad = rand() % 40 + 10;
                if (entries[j].unk10.pad & 1) {
                    entries[j].unk10.pad = -entries[j].unk10.pad;
                }
            }
        }
    }
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801E8D4C;
    prim->unk08.word = 0;
    work->rot.vx = 0;
    work->rot.vy = 0;
    work->rot.vz = 0;
    RotMatrixYXZ(&work->rot, &work->m);
    work->m.t[0] = arg0->unk10.vx;
    work->m.t[1] = arg0->unk10.vy;
    work->m.t[2] = arg0->unk10.vz;
    CompMatrix(&D_800F02C8, &work->m, &work->m);
    SetTransMatrix(&work->m);
    work->rot.vx = work->rot.vy = 0;
    id = arg0->unkE;
    work->dir.vy = 0x3000;
    work->dir.vz = 0;
    for (j = 0; j < D_801F1B90_COUNT; j++) {
        if (entries[j].unk0 == id) {
            work->rot.vz = entries[j].unk10.vz;
            RotMatrixYXZ(&work->rot, &work->turn);
            work->dir.vx = entries[j].unk6 * rsin(entries[j].unk8.vz) >> 12;
            ScaleMatrix(&work->turn, &work->dir);
            SetRotMatrix(&work->turn);
            prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
            if (entries[j].unk4 < 4) {
                prim->depth = ONE - entries[j].unk4 * 1024;
                prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
            } else if (entries[j].unk4 >= 10) {
                prim->depth = (entries[j].unk4 - 10) * 682;
                prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
            }
            D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if (entries[j].unk4 >= 16) {
                    entries[j].unk0 = 0;
                } else {
                    entries[j].unk4++;
                    entries[j].unk8.vz += entries[j].unk8.pad;
                    entries[j].unk10.vz += entries[j].unk10.pad;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleEffectPrim));
    func_800B36B8(sizeof(func_801B6554_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC < 44) {
        return 0;
    }
    for (j = 0; j < D_801F1B90_COUNT; j++) {
        if (entries[j].unk0 == id) {
            entries[j].unk0 = 0;
        }
    }
    return 2;
}

static void func_801B80CC(void) {
    D_801F1770_Node *task;

    task = func_800B2A84(&D_801F1770, func_801B7CA4);
    task->unkC = 0;
    task->unkE = D_801F178C++;
    task->unk10 = D_801F1798;
}

static s32 func_801B8134(D_801F1770_Node *arg0) {
    func_801B75BC_work *work;
    BattleSpritePrim *prim;
    s32 id;
    s32 angle;
    s32 i;
    s32 j;
    D_801F1B90_Entry *entries = D_801F1B90;

    work = func_800B3698(sizeof(func_801B75BC_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 51) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < D_801F1B90_COUNT; j++) {
                if (entries[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801F1B90_COUNT) {
                break;
            }
            entries[j].unk0 = arg0->unkE;
            entries[j].unk4 = 0;
            entries[j].unk6 = rand() % 384 + 0x200;
            id = rand() % 4096;
            angle = rand() % 600 + 700;
            entries[j].unk8.vz = id;
            entries[j].unk8.vx = angle;
            entries[j].unk8.vy = rand() % 1200 - 600;
            entries[j].unk10.vx = (angle - 300) / 16;
            entries[j].unk10.vz = rand() % 90 + 40;
            entries[j].unk10.vy = entries[j].unk8.vy / (rand() % 10 + 10);
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801E2980;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    work->unk0.vy = -0x80;
    work->unk0.vx = 0;
    work->unk0.vz = 0x200;
    RotMatrixYXZ(&work->unk0, &work->m);
    work->m.t[0] = arg0->unk10.vx;
    work->m.t[1] = arg0->unk10.vy;
    work->m.t[2] = arg0->unk10.vz;
    CompMatrix(&D_800F02C8, &work->m, &work->m);
    gte_SetLightMatrix(&work->m);
    gte_func_801ABBD8_ldbk(&work->m);
    id = arg0->unkE;
    for (j = 0; j < D_801F1B90_COUNT; j++) {
        if (entries[j].unk0 == id) {
            angle = entries[j].unk8.vz;
            i = entries[j].unk8.vx;
            work->unk8.vx = i * rcos(angle) >> 12;
            work->unk8.vy = entries[j].unk8.vy;
            work->unk8.vz = i * rsin(angle) >> 12;
            gte_ldv0(&work->unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(entries[j].unk6);
            prim->frame = entries[j].unk4 >> 1;
            gte_mvlvtr();
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (u8 *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)prim->nextOffset < 0) {
                    entries[j].unk0 = 0;
                } else {
                    entries[j].unk4++;
                    if (entries[j].unk4 < 17) {
                        entries[j].unk8.vx -= entries[j].unk10.vx;
                    }
                    entries[j].unk8.vz += entries[j].unk10.vz;
                    entries[j].unk10.vz += entries[j].unk10.vz >> 3;
                    entries[j].unk8.vy -= entries[j].unk10.vy;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801B75BC_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC < 44) {
        return 0;
    }
    for (j = 0; j < D_801F1B90_COUNT; j++) {
        if (entries[j].unk0 == id) {
            entries[j].unk0 = 0;
        }
    }
    return 2;
}

static void func_801B8684(void) {
    D_801F1770_Node *task;

    task = func_800B2A84(&D_801F1770, func_801B8134);
    task->unkC = 0;
    task->unkE = D_801F178C++;
    task->unk10 = D_801F1798;
}

static s32 func_801B86EC(D_801F1770_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0x200;
    rot.vy = arg0->unkE != 0 ? 0x300 : -0x300;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &m);
    MulMatrix2(&D_801F17C0, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801EADD8;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 4) {
        prim->depth = (arg0->unkC - 4) * 682;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801F1788 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801F1788);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 7;
    arg0->unkC++;
    return (arg0->unkC >= 10) * 2;
}

static void func_801B88D8(void) {
    D_801F1770_Node *task;

    task = func_800B2A84(&D_801F1770, func_801B86EC);
    task->unkC = 0;
    task->unkE = 0;
    task->unk10 = D_801F1798;
    task->unk18 = rand() % 4096;
    task->unk1A = rand() % 60 + 30;
    task->unk1C = task->unk1E = 0xC00;
    task = func_800B2A84(&D_801F1770, func_801B86EC);
    task->unkC = 0;
    task->unkE = 1;
    task->unk10 = D_801F1798;
    task->unk18 = rand() % 4096;
    task->unk1A = rand() % 60 + 30;
    task->unk1C = task->unk1E = 0xC00;
}

static s32 func_801B8A7C(D_801F1770_Node *arg0) {
    func_801B6E68_work *work;
    BattleSpritePrim *prim;
    s32 active;
    s32 id;
    s32 i;
    s32 j;
    D_801F1B90_Entry *entries = D_801F1B90;

    work = func_800B3698(sizeof(func_801B6E68_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC <= 0) {
        work->rot = arg0->unk10;
        for (i = 0; i < 3; i++) {
            for (j = 0; j < D_801F1B90_COUNT; j++) {
                if (entries[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801F1B90_COUNT) {
                break;
            }
            entries[j].unk0 = arg0->unkE;
            entries[j].unk4 = 0;
            entries[j].unk6 = rand() % 2560 + 0x600;
            entries[j].unk8 = work->rot;
            entries[j].unk8.vx += rand() % 600 - 300;
            entries[j].unk8.vy += rand() % 600 - 300;
            entries[j].unk8.vz += rand() % 600 - 300;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801E248C;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    active = 0;
    work->m = D_800F02C8;
    gte_SetLightMatrix(&work->m);
    gte_func_801ABBD8_ldbk(&work->m);
    id = arg0->unkE;
    for (j = 0; j < D_801F1B90_COUNT; j++) {
        if (entries[j].unk0 == id) {
            gte_ldv0(&entries[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(entries[j].unk6);
            prim->frame = entries[j].unk4;
            gte_stlvnl(&work->pos);
            VectorNormal(&work->pos, &work->dir);
            i = -(entries[j].unk6 >> 3);
            work->pos.vx += work->dir.vx * i >> 12;
            work->pos.vy += work->dir.vy * i >> 12;
            work->pos.vz += work->dir.vz * i >> 12;
            gte_SetTransVector(&work->pos);
            D_801F1788 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801F1788);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)prim->nextOffset < 0) {
                    entries[j].unk0 = 0;
                } else {
                    active++;
                    entries[j].unk4++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801B6E68_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (active == 0) * 2;
}

static s32 func_801B8F18(D_801F1770_Node *arg0) {
    func_801B6E68_work *work;
    BattleSpritePrim *prim;
    s32 active;
    s32 id;
    s32 i;
    s32 j;
    D_801F1B90_Entry *entries = D_801F1B90;

    work = func_800B3698(sizeof(func_801B6E68_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC <= 0) {
        work->rot = arg0->unk10;
        for (i = 0; i < 12; i++) {
            for (j = 0; j < D_801F1B90_COUNT; j++) {
                if (entries[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801F1B90_COUNT) {
                break;
            }
            entries[j].unk0 = arg0->unkE;
            entries[j].unk4 = 0;
            entries[j].unk6 = rand() % 1664 + 0x380;
            entries[j].unk8 = work->rot;
            work->dir.vx = rand() % 8192 - 0x1000;
            work->dir.vy = rand() % 8192 - 0x1000;
            work->dir.vz = rand() % 8192 - 0x1000;
            VectorNormal(&work->dir, &work->dir);
            id = rand() % 300 + 150;
            entries[j].unk8.vx += id * work->dir.vx >> 12;
            entries[j].unk8.vy += id * work->dir.vy >> 12;
            entries[j].unk8.vz += id * work->dir.vz >> 12;
            id = rand() % 350 + 150;
            entries[j].unk10.vx = id * work->dir.vx >> 12;
            entries[j].unk10.vy = id * work->dir.vy >> 12;
            entries[j].unk10.vz = id * work->dir.vz >> 12;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801E27EC;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    active = 0;
    work->m = D_800F02C8;
    gte_SetLightMatrix(&work->m);
    gte_func_801ABBD8_ldbk(&work->m);
    id = arg0->unkE;
    for (j = 0; j < D_801F1B90_COUNT; j++) {
        if (entries[j].unk0 == id) {
            gte_ldv0(&entries[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(entries[j].unk6);
            prim->frame = entries[j].unk4;
            gte_stlvnl(&work->pos);
            VectorNormal(&work->pos, &work->dir);
            i = -(entries[j].unk6 >> 3);
            work->pos.vx += work->dir.vx * i >> 12;
            work->pos.vy += work->dir.vy * i >> 12;
            work->pos.vz += work->dir.vz * i >> 12;
            gte_SetTransVector(&work->pos);
            D_801F1788 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801F1788);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)prim->nextOffset < 0) {
                    entries[j].unk0 = 0;
                } else {
                    active++;
                    entries[j].unk4++;
                    entries[j].unk8.vx += entries[j].unk10.vx;
                    entries[j].unk8.vy += entries[j].unk10.vy;
                    entries[j].unk8.vz += entries[j].unk10.vz;
                    entries[j].unk10.vx -= entries[j].unk10.vx >> 3;
                    entries[j].unk10.vy -= entries[j].unk10.vy >> 3;
                    entries[j].unk10.vz -= entries[j].unk10.vz >> 3;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801B6E68_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (active == 0) * 2;
}

static s32 func_801B9514(D_801F1770_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    MATRIX turn;
    VECTOR scale;
    VECTOR unused; // the original's stack frame has room for it
    VECTOR axis;
    BattleEffectPrim *prim;
    D_801F3D60_Entry *entry;

    entry = &D_801F3D60[arg0->unkE];
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &m);
    func_800C6F88(func_800C6EAC(&D_801F0588, &entry->unk8, &axis), &turn, &axis);
    MulMatrix2(&turn, &m);
    m.t[0] = entry->unk0.vx;
    m.t[1] = entry->unk0.vy;
    m.t[2] = entry->unk0.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801E9890;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 4) {
        prim->depth = (arg0->unkC - 4) * 682;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801F1788 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801F1788);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 4;
    arg0->unkC++;
    return (arg0->unkC >= 10) * 2;
}

static s32 func_801B9718(D_801F1770_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    MATRIX turn;
    VECTOR scale;
    VECTOR unused; // the original's stack frame has room for it
    VECTOR axis;
    BattleEffectPrim *prim;
    D_801F3D60_Entry *entry;

    entry = &D_801F3D60[arg0->unkE];
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &m);
    func_800C6F88(func_800C6EAC(&D_801F0588, &entry->unk8, &axis), &turn, &axis);
    MulMatrix2(&turn, &m);
    m.t[0] = entry->unk0.vx;
    m.t[1] = entry->unk0.vy;
    m.t[2] = entry->unk0.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801EA008;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 2) {
        prim->depth = (arg0->unkC - 2) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801F1788 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801F1788);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 24;
    arg0->unkC++;
    return (arg0->unkC >= 10) * 2;
}

static s32 func_801B9918(D_801F1770_Node *arg0) {
    func_801B6554_work *work;
    BattleEffectPrim *prim;
    D_801F3D60_Entry *entry;
    s32 active;
    s32 size;
    s32 id;
    s32 i;
    s32 j;
    D_801F2E50_Entry *entries;

    entry = &D_801F3D60[arg0->unk1A];
    entries = D_801F2E50;
    work = func_800B3698(sizeof(func_801B6554_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC <= 0) {
        for (i = 0; i < 12; i++) {
            for (j = 0; j < D_801F2E50_COUNT; j++) {
                if (entries[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801F2E50_COUNT) {
                break;
            }
            entries[j].unk0 = arg0->unkE;
            entries[j].unk4 = 0;
            entries[j].unk6 = rand() % 6144 + 0xC00;
            id = rand() % 4096;
            work->dir.vx = -rsin(id);
            work->dir.vy = rcos(id);
            size = rand() % 300 + 500;
            entries[j].unk8.vx = size * work->dir.vx >> 12;
            entries[j].unk8.vy = size * work->dir.vy >> 12;
            entries[j].unk8.vz = 0;
            size = rand() % 300 + 140;
            entries[j].unk10.vx = size * work->dir.vx >> 12;
            entries[j].unk10.vy = size * work->dir.vy >> 12;
            entries[j].unk10.vz = id;
        }
    }
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801E8ACC;
    prim->unk08.word = 0;
    active = 0;
    work->rot.vx = 0;
    work->rot.vy = 0;
    work->rot.vz = arg0->unk18;
    RotMatrixYXZ(&work->rot, &work->m);
    func_800C6F88(func_800C6EAC(&D_801F0588, &entry->unk8, &work->dir), &work->turn, &work->dir);
    MulMatrix2(&work->turn, &work->m);
    work->m.t[0] = entry->unk0.vx;
    work->m.t[1] = entry->unk0.vy;
    work->m.t[2] = entry->unk0.vz;
    CompMatrix(&D_800F02C8, &work->m, &work->m);
    id = arg0->unkE;
    work->rot.vx = work->rot.vy = 0;
    work->dir.vx = 0xC00;
    work->dir.vz = 0;
    for (j = 0; j < D_801F2E50_COUNT; j++) {
        if (entries[j].unk0 == id) {
            work->rot.vz = entries[j].unk10.vz;
            RotMatrixYXZ(&work->rot, &work->turn);
            work->turn.t[0] = entries[j].unk8.vx;
            work->turn.t[1] = entries[j].unk8.vy;
            work->turn.t[2] = entries[j].unk8.vz;
            work->dir.vy = entries[j].unk6;
            ScaleMatrix(&work->turn, &work->dir);
            CompMatrix(&work->m, &work->turn, &work->turn);
            SetRotMatrix(&work->turn);
            SetTransMatrix(&work->turn);
            prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
            if (entries[j].unk4 >= 4) {
                prim->depth = (entries[j].unk4 - 4) << 9;
                prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
            }
            D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if (entries[j].unk4 >= 12) {
                    entries[j].unk0 = 0;
                } else {
                    active++;
                    entries[j].unk4++;
                    entries[j].unk8.vx += entries[j].unk10.vx;
                    entries[j].unk8.vy += entries[j].unk10.vy;
                    entries[j].unk10.vx -= entries[j].unk10.vx >> 3;
                    entries[j].unk10.vy -= entries[j].unk10.vy >> 3;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleEffectPrim));
    func_800B36B8(sizeof(func_801B6554_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (active == 0) * 2;
}

static s32 func_801B9DC4(D_801F1770_Node *arg0) {
    s32 slot;
    s32 offset;

    slot = arg0->unkE;
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_800C6DEC(&D_800EF2D0[slot], &arg0->unk10);
        arg0->unk22 = arg0->unk1C - arg0->unk10.vy;
        arg0->unk20 = D_800EF2D0[slot].pos.vy;
    }
    if (arg0->unk22 > 0) {
        offset = -(arg0->unkC * 70);
    } else {
        offset = arg0->unk22 * rsin((arg0->unkC << 10) / arg0->unk1A) >> 12;
    }
    D_800EF2D0[slot].pos.vy = arg0->unk20 + offset;
    arg0->unkC++;
    return (arg0->unkC >= arg0->unk1A) * 2;
}

static s32 func_801B9F40(D_801F1770_Node *arg0) {
    SVECTOR pos;
    D_801F1770_Node *task;
    D_801F1770_Node *child;
    BattleEffectSlot *slot;
    BattleEffectSlot *other;
    s32 i;
    s32 j;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    for (i = 0; i < D_801F05B8_COUNT; i++) {
        if (D_801F05B8[i] < arg0->unkC) {
            continue;
        }
        if (arg0->unkC < D_801F05B8[i]) {
            break;
        }
        ApplyMatrixSV(&D_800EF2D0[D_801F0938].mtx, &D_801F05F4[i], &pos);
        pos.vx += D_801F1B40.vx;
        pos.vy += D_801F1B40.vy;
        pos.vz += D_801F1B40.vz;
        if (i >= 4) {
            pos.vx = (pos.vx + D_801F1B50.vx) >> 1;
            pos.vy = (pos.vy + D_801F1B50.vy) >> 1;
            pos.vz = (pos.vz + D_801F1B50.vz) >> 1;
        }
        D_801F3D60[i].unk0 = pos;
        D_801F3D60[i].unk8 = D_801F1B60;
        D_801F1B50 = pos;
        D_801F1B80 = D_801F1B60;
        task = func_800B2A84(&D_801F1770, func_801B8A7C);
        task->unkC = 0;
        task->unkE = D_801F178C++;
        task->unk10 = pos;
        task = func_800B2A84(&D_801F1770, func_801B8F18);
        task->unkC = 0;
        task->unkE = D_801F178C++;
        task->unk10 = pos;
        task = func_800B2A84(&D_801F1770, func_801B9514);
        task->unkC = 0;
        task->unkE = i;
        task->unk18 = rand() % 4096;
        task->unk1C = task->unk1E = (rand() % 2560 + 0xE00) / 3;
        task = func_800B2A84(&D_801F1770, func_801B9718);
        task->unkC = 0;
        task->unkE = i;
        task->unk18 = rand() % 4096;
        task->unk1E = (rand() % 3072 + 0xC00) / 3;
        task->unk1C = task->unk1E + 0x580;
        task = func_800B2A84(&D_801F1770, func_801B9918);
        task->unkC = 0;
        task->unk1A = i;
        task->unkE = D_801F178C++;
        if (i < 14) {
            D_800EF2D0[D_801F0934].flags |= BATTLE_SLOT_FLAG_UNK1000;
            task = func_800B2A84(&D_801F1770, func_801B9DC4);
            task->unkC = 0;
            task->unkE = D_801F0934;
            task->unk1A = i != 0 ? D_801F05B8[i + 1] - D_801F05B8[i] : 8;
            task->unk1C = D_801F066C[i] - 4000;
            slot = &D_800EF2D0[D_801F0934];
            other = slot->unk08C;
            if (other != NULL) {
                while (other != slot) {
                    if (other->flags & BATTLE_SLOT_FLAG_UNK02) {
                        for (j = 0; j < 7; j++) {
                            if (&D_800EF2D0[j] == other) {
                                break;
                            }
                        }
                        if (j < 7) {
                            D_800EF2D0[j].flags |= BATTLE_SLOT_FLAG_UNK1000;
                            child = func_800B2A84(&D_801F1770, func_801B9DC4);
                            child->unkC = 0;
                            child->unkE = j;
                            child->unk1A = task->unk1A;
                            child->unk1C = task->unk1C;
                        }
                    }
                    other = other->unk08C;
                }
            }
        }
        func_800BFE1C(&D_801F0930->anims->parts[D_801F1790++]);
    }
    arg0->unkC++;
    return (arg0->unkC >= 110) * 2;
}

static s32 func_801BA560(D_801F1770_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = 0;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vz = arg0->unk1C;
    scale.vy = arg0->unk20;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801EC090;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 2) {
        prim->depth = (arg0->unkC - 2) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk20 += arg0->unk22;
    arg0->unk22 -= arg0->unk22 / 4;
    arg0->unkC++;
    return (arg0->unkC >= 10) * 2;
}

static void func_801BA6D8(void) {
    D_801F1770_Node *task;

    task = func_800B2A84(&D_801F1770, func_801BA560);
    task->unkC = 0;
    func_800C6DEC(&D_800EF2D0[D_801F0934], &task->unk10);
    task->unk18 = rand() % 4096;
    task->unk1C = 0xE00;
    task->unk20 = task->unk22 = (rand() % 768 + 0x600) / 3;
}

static void func_801BA7C8(void) {
    D_801F1770_Node *task;

    task = func_800B2A84(&D_801F1770, func_801BA560);
    task->unkC = 0;
    func_800B3960(&D_800EF2D0[D_801F0938], FUNC_800B3960_UNK_F0, 0, &task->unk10);
    task->unk18 = rand() % 4096;
    task->unk1C = 0xC00;
    task->unk20 = task->unk22 = (rand() % 512 + 0x480) / 3;
}

static s32 func_801BA8AC(D_801F1770_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    func_801B1C70_arg0 *mesh;

    rot.vx = arg0->unk18;
    rot.vy = 0;
    rot.vz = arg0->unk1A;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = 0;
    m.t[1] = 0;
    m.t[2] = D_800FA500;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    mesh = func_800B3698(sizeof(func_801B1C70_arg0));
    mesh->unk0 = D_801E2B14;
    mesh->unk20 = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    mesh->unk8.word = 0;
    mesh->unk18.x = 0;
    mesh->unk18.y = 0;
    mesh->unk18.w = 64;
    mesh->unk18.h = 128;
    mesh->unk10 = 0;
    mesh->unk14 = arg0->unkC * arg0->unk20;
    if (arg0->unkC < 8) {
        mesh->unkC = ONE - arg0->unkC * 0x180;
    } else if (arg0->unkC >= 20) {
        mesh->unkC = (arg0->unkC - 20) * 0x180 + 0x400;
    } else {
        mesh->unkC = 0x400;
    }
    mesh->unk24 = D_801F06A4[arg0->unkC % D_801F06A4_COUNT];
    D_800FA5F0 = (s32)func_801B1C70(mesh, &D_800FA5E8->unk4064[1], 6, (func_801B1C70_prim *)D_800FA5F0);
    func_800B36B8(sizeof(func_801B1C70_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 28) * 2;
}

static s32 func_801BAA94(D_801F1770_Node *arg0) {
    D_801F1770_Node *task;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC % 12 == 1) {
        task = func_800B2A84(&D_801F1770, func_801BA8AC);
        task->unkC = 0;
        task->unk18 = rand() % 8 << 9;
        task->unk1A = rand() % 4 << 9;
        task->unk1C = 0x2000;
        task->unk20 = rand() % 16 + 6;
    }
    arg0->unkC++;
    return (arg0->unkC >= 99) * 2;
}

static s32 func_801BABD8(D_801F1770_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &m);
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    func_800C96E4(&arg0->unk10, 0x1000, -(arg0->unk1C >> 3));
    SetRotMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801E885C;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC < 8) {
        prim->depth = ONE - (arg0->unkC << 9);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    } else if (arg0->unkC >= 32) {
        prim->depth = (arg0->unkC - 32) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801F1788 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801F1788);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 32;
    arg0->unkC++;
    return (arg0->unkC >= 40) * 2;
}

static void func_801BAD78(void) {
    D_801F1770_Node *task;

    func_801B61D8();
    task = func_800B2A84(&D_801F1770, func_801BABD8);
    task->unkC = 0;
    task->unk10 = D_801F1798;
    task->unk18 = rand() % 4096;
    task->unk1A = 64;
    task->unk1C = task->unk1E = 149;
}

static s32 func_801BAE1C(D_801F1770_Node *arg0) {
    func_801B6554_work *work;
    BattleEffectPrim *prim;
    s32 active;
    s32 id;
    s32 j;
    D_801F2E50_Entry *entries = D_801F2E50;

    work = func_800B3698(sizeof(func_801B6554_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 13) {
        if (arg0->unkC % 4 == 0) {
            for (j = 0; j < D_801F2E50_COUNT; j++) {
                if (entries[j].unk0 == 0) {
                    break;
                }
            }
            if (j < D_801F2E50_COUNT) {
                entries[j].unk0 = arg0->unkE;
                entries[j].unk4 = 0;
                entries[j].unk8 = arg0->unk10;
                entries[j].unk6 = entries[j].unk8.pad = (rand() % 2048 + 0x1000) / 18;
                entries[j].unk10.vx = rand() % 4096;
                entries[j].unk10.vy = rand() % 32 + 16;
                if (entries[j].unk10.vy & 1) {
                    entries[j].unk10.vy = -entries[j].unk10.vy;
                }
                entries[j].unk10.vz = rand() % 4096;
                entries[j].unk10.pad = rand() % 32 + 16;
                if (entries[j].unk10.pad & 1) {
                    entries[j].unk10.pad = -entries[j].unk10.pad;
                }
            }
        }
    }
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801E76DC;
    prim->unk08.word = 0;
    active = 0;
    work->m = D_800F02C8;
    id = arg0->unkE;
    work->rot.vy = 0;
    for (j = 0; j < D_801F2E50_COUNT; j++) {
        if (entries[j].unk0 == id) {
            work->rot.vx = entries[j].unk10.vx;
            work->rot.vz = entries[j].unk10.vz;
            RotMatrixYXZ(&work->rot, &work->turn);
            work->turn.t[0] = entries[j].unk8.vx;
            work->turn.t[1] = entries[j].unk8.vy;
            work->turn.t[2] = entries[j].unk8.vz;
            work->dir.vx = work->dir.vy = work->dir.vz = entries[j].unk6;
            ScaleMatrix(&work->turn, &work->dir);
            CompMatrix(&work->m, &work->turn, &work->turn);
            SetRotMatrix(&work->turn);
            SetTransMatrix(&work->turn);
            prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
            if (entries[j].unk4 >= 16) {
                prim->depth = (entries[j].unk4 - 16) << 9;
                prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
            }
            D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if (entries[j].unk4 >= 24) {
                    entries[j].unk0 = 0;
                } else {
                    entries[j].unk4++;
                    entries[j].unk6 += entries[j].unk8.pad;
                    entries[j].unk8.pad -= entries[j].unk8.pad / 18;
                    active++;
                    entries[j].unk10.vx += entries[j].unk10.vy;
                    entries[j].unk10.vz += entries[j].unk10.pad;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleEffectPrim));
    func_800B36B8(sizeof(func_801B6554_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (active == 0) * 2;
}

static void func_801BB278(void) {
    D_801F1770_Node *task;

    task = func_800B2A84(&D_801F1770, func_801BAE1C);
    task->unkC = 0;
    task->unkE = D_801F178C++;
    task->unk10 = D_801F1798;
}

static s32 func_801BB2E0(D_801F1770_Node *arg0) {
    SVECTOR unused; // the original's stack frame has room for it
    MATRIX m;
    MATRIX unused2;
    VECTOR scale;
    VECTOR dir;
    VECTOR axis;
    DVECTOR sxy;
    BattleEffectPrim *prim;

    if (arg0->unkE > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unkE--;
        return 0;
    }
    if (arg0->unkC == 0) {
        func_801B61D8();
    }
    SetRotMatrix(&D_800F02C8);
    SetTransMatrix(&D_800F02C8);
    gte_ldv0(&arg0->unk10);
    gte_rtps();
    gte_stsxy(&sxy);
    dir.vx = sxy.vx;
    dir.vy = sxy.vy;
    dir.vz = 0;
    gte_ldv0(&D_801F1798);
    gte_rtps();
    gte_stsxy(&sxy);
    dir.vx -= sxy.vx;
    dir.vy -= sxy.vy;
    VectorNormal(&dir, &dir);
    func_800C6F88(func_800C6EAC(&D_801F0598, &dir, &axis), &m, &axis);
    m.t[0] = sxy.vx - 160;
    m.t[1] = sxy.vy - 108;
    m.t[2] = D_800FA500;
    scale.vx = arg0->unk1C;
    scale.vy = scale.vz = arg0->unk20;
    ScaleMatrix(&m, &scale);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801E8FE0;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 32) {
        prim->depth = (arg0->unkC - 32) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801F1788 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801F1788);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 16) {
        arg0->unk20 = (rsin((arg0->unkC << 10) / 15 + 0x400) * 0x2000 >> 12) + 0x80;
    } else {
        arg0->unk20 = 0x80;
    }
    arg0->unkC++;
    return (arg0->unkC >= 40) * 2;
}

static void func_801BB570(void) {
    D_801F1770_Node *task;

    func_801B61D8();
    task = func_800B2A84(&D_801F1770, func_801BB2E0);
    task->unkC = 0;
    task->unkE = 2;
    task->unk10 = D_801F1798;
    task->unk1C = 0x1000;
    task->unk20 = 0x2000;
}

static s32 func_801BB5E4(D_801F1770_Node *arg0) {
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
    prim->dispatch = D_801E4E4C;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 12) {
        prim->depth = (arg0->unkC - 12) * 682;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801F1788 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801F1788);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 4;
    arg0->unkC++;
    return (arg0->unkC >= 18) * 2;
}

static s32 func_801BB77C(D_801F1770_Node *arg0) {
    func_801B6E68_work *work;
    BattleSpritePrim *prim;
    s32 active;
    s32 id;
    s32 i;
    s32 j;
    D_801F1B90_Entry *entries = D_801F1B90;

    work = func_800B3698(sizeof(func_801B6E68_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 5) {
        work->rot = arg0->unk10;
        for (i = 0; i < 6; i++) {
            for (j = 0; j < D_801F1B90_COUNT; j++) {
                if (entries[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801F1B90_COUNT) {
                break;
            }
            entries[j].unk0 = arg0->unkE;
            entries[j].unk4 = 0;
            entries[j].unk6 = rand() % 4096 + 0xE00;
            entries[j].unk8 = work->rot;
            entries[j].unk8.vx += rand() % 2000 - 1000;
            entries[j].unk8.vy += rand() % 2000 - 1000;
            entries[j].unk8.vz += rand() % 2000 - 1000;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801E248C;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    active = 0;
    work->m = D_800F02C8;
    gte_SetLightMatrix(&work->m);
    gte_func_801ABBD8_ldbk(&work->m);
    id = arg0->unkE;
    for (j = 0; j < D_801F1B90_COUNT; j++) {
        if (entries[j].unk0 == id) {
            gte_ldv0(&entries[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(entries[j].unk6);
            prim->frame = entries[j].unk4;
            gte_stlvnl(&work->pos);
            VectorNormal(&work->pos, &work->dir);
            i = -(entries[j].unk6 >> 3);
            work->pos.vx += work->dir.vx * i >> 12;
            work->pos.vy += work->dir.vy * i >> 12;
            work->pos.vz += work->dir.vz * i >> 12;
            gte_SetTransVector(&work->pos);
            D_801F1788 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801F1788);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)prim->nextOffset < 0) {
                    entries[j].unk0 = 0;
                } else {
                    active++;
                    entries[j].unk4++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801B6E68_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (active == 0) * 2;
}

static s32 func_801BBC0C(D_801F1770_Node *arg0) {
    func_801BBC0C_work *work;
    BattleEffectPrim *prim;
    s32 active;
    s32 id;
    s32 i;
    s32 j;
    D_801F2E50_Entry *entries = D_801F2E50;

    work = func_800B3698(sizeof(func_801BBC0C_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 5) {
        for (i = 0; i < 8; i++) {
            for (j = 0; j < D_801F2E50_COUNT; j++) {
                if (entries[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801F2E50_COUNT) {
                break;
            }
            entries[j].unk0 = arg0->unkE;
            entries[j].unk4 = 0;
            entries[j].unk6 = rand() % 6144 + 0x1C00;
            work->dir.vx = rand() % 8192 - 0x1000;
            work->dir.vy = rand() % 8192 - 0x1000;
            work->dir.vz = rand() % 8192 - 0x1000;
            VectorNormal(&work->dir, &work->dir);
            id = rand() % 800 + 900;
            entries[j].unk8.vx = id * work->dir.vx >> 12;
            entries[j].unk8.vy = id * work->dir.vy >> 12;
            entries[j].unk8.vz = id * work->dir.vz >> 12;
            id = rand() % 450 + 250;
            entries[j].unk10.vx = id * work->dir.vx >> 12;
            entries[j].unk10.vy = id * work->dir.vy >> 12;
            entries[j].unk10.vz = id * work->dir.vz >> 12;
            entries[j].unk18.vx = work->dir.vx;
            entries[j].unk18.vy = work->dir.vy;
            entries[j].unk18.vz = work->dir.vz;
        }
    }
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801E8ACC;
    prim->unk08.word = 0;
    active = 0;
    work->rot.vx = 0;
    work->rot.vy = 0;
    work->rot.vz = 0;
    RotMatrixYXZ(&work->rot, &work->m);
    work->m.t[0] = arg0->unk10.vx;
    work->m.t[1] = arg0->unk10.vy;
    work->m.t[2] = arg0->unk10.vz;
    CompMatrix(&D_800F02C8, &work->m, &work->m);
    id = arg0->unkE;
    work->scale.vx = 0x2000;
    work->scale.vz = 0;
    for (j = 0; j < D_801F1B90_COUNT; j++) {
        if (entries[j].unk0 == id) {
            work->dir.vx = entries[j].unk18.vx;
            work->dir.vy = entries[j].unk18.vy;
            work->dir.vz = entries[j].unk18.vz;
            func_800C6F88(func_800C6EAC(&D_801F05A8, &work->dir, &work->axis), &work->turn, &work->axis);
            work->turn.t[0] = entries[j].unk8.vx;
            work->turn.t[1] = entries[j].unk8.vy;
            work->turn.t[2] = entries[j].unk8.vz;
            work->scale.vy = entries[j].unk6;
            ScaleMatrix(&work->turn, &work->scale);
            CompMatrix(&work->m, &work->turn, &work->turn);
            SetRotMatrix(&work->turn);
            SetTransMatrix(&work->turn);
            prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
            if (entries[j].unk4 >= 6) {
                prim->depth = (entries[j].unk4 - 6) * 682;
                prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
            }
            D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if (entries[j].unk4 >= 12) {
                    entries[j].unk0 = 0;
                } else {
                    active++;
                    entries[j].unk4++;
                    entries[j].unk8.vx += entries[j].unk10.vx;
                    entries[j].unk8.vy += entries[j].unk10.vy;
                    entries[j].unk8.vz += entries[j].unk10.vz;
                    entries[j].unk10.vx -= entries[j].unk10.vx >> 3;
                    entries[j].unk10.vy -= entries[j].unk10.vy >> 3;
                    entries[j].unk10.vz -= entries[j].unk10.vz >> 3;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleEffectPrim));
    func_800B36B8(sizeof(func_801BBC0C_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (active == 0) * 2;
}

static s32 func_801BC168(D_801F1770_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0x100;
    rot.vy = 0;
    rot.vz = 0x100;
    RotMatrixYXZ(&rot, &m);
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    D_801F1798.pad = arg0->unk1C * 425 >> 11;
    func_800C96E4(&arg0->unk10, 0x1000, 0);
    SetRotMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801EB2E8;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 16) {
        prim->depth = (arg0->unkC - 16) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 1, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 8;
    arg0->unkC++;
    return (arg0->unkC >= 24) * 2;
}

static s32 func_801BC2E0(D_801F1770_Node *arg0) {
    func_801B6E68_work *work;
    BattleSpritePrim *prim;
    D_801F1B90_Entry *entries = D_801F3D50;
    s32 active;
    s32 size;
    s32 id;
    s32 i;
    s32 j;

    work = func_800B3698(sizeof(func_801B6E68_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 25) {
        for (i = 0; i < 20; i++) {
            for (j = 0; j < D_801F3D50_COUNT; j++) {
                if (entries[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801F3D50_COUNT) {
                break;
            }
            entries[j].unk0 = arg0->unkE;
            entries[j].unk4 = 0;
            entries[j].unk6 = rand() % 1024 + 0x200;
            id = rand() % 4096;
            work->dir.vx = rsin(id);
            work->dir.vz = rcos(id);
            size = D_801F1798.pad - rand() % 100;
            entries[j].unk8.vx = size * work->dir.vx >> 12;
            entries[j].unk8.vy = rand() % 200 - 100;
            entries[j].unk8.vz = size * work->dir.vz >> 12;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801E27EC;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    work->rot.vx = 0x100;
    work->rot.vy = 0;
    work->rot.vz = 0x100;
    RotMatrixYXZ(&work->rot, &work->m);
    work->m.t[0] = arg0->unk10.vx;
    work->m.t[1] = arg0->unk10.vy;
    work->m.t[2] = arg0->unk10.vz;
    ApplyMatrixLV(&D_800F02C8, (VECTOR *)work->m.t, (VECTOR *)work->m.t);
    work->m.t[0] += D_800F02C8.t[0];
    work->m.t[1] += D_800F02C8.t[1];
    work->m.t[2] += D_800F02C8.t[2];
    active = 0;
    gte_SetLightMatrix(&work->m);
    gte_func_801ABBD8_ldbk(&work->m);
    id = arg0->unkE;
    for (j = 0; j < D_801F3D50_COUNT; j++) {
        if (entries[j].unk0 == id) {
            gte_ldv0(&entries[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(entries[j].unk6);
            prim->frame = entries[j].unk4;
            gte_mvlvtr();
            D_801F1788 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801F1788);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)prim->nextOffset < 0) {
                    entries[j].unk0 = 0;
                } else {
                    active++;
                    entries[j].unk4++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801B6E68_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (active == 0) * 2;
}

static void func_801BC6F4(void) {
    D_801F1770_Node *first;
    D_801F1770_Node *task;
    BattleEffectSlot *slot;
    BattleEffectSlot *other;
    s32 i;
    s32 j;

    first = func_800B2A84(&D_801F1770, func_801BB5E4);
    first->unkC = 0;
    func_800C6DEC(&D_800EF2D0[D_801F0934], &first->unk10);
    first->unk18 = rand() % 1024 - 0x200;
    first->unk1C = first->unk1E = (rand() % 4608 + 0x3000) / 3;
    task = func_800B2A84(&D_801F1770, func_801BB77C);
    task->unkC = 0;
    task->unkE = D_801F178C++;
    task->unk10 = first->unk10;
    task = func_800B2A84(&D_801F1770, func_801BBC0C);
    task->unkC = 0;
    task->unkE = D_801F178C++;
    task->unk10 = first->unk10;
    task = func_800B2A84(&D_801F1770, func_801BC168);
    task->unkC = 0;
    task->unk10 = first->unk10;
    task->unk1C = task->unk1E = (rand() % 3072 + 0x3000) / 4;
    task = func_800B2A84(&D_801F1770, func_801BC2E0);
    task->unkC = 0;
    task->unkE = D_801F178C++;
    task->unk10 = first->unk10;
    for (i = 0; i < D_801F3D50_COUNT; i++) {
        D_801F3D50[i].unk0 = 0;
    }
    D_801F3F10[D_801F0938].unk0 = D_800EF2D0[D_801F0938].flags & BATTLE_SLOT_FLAG_UNK20;
    D_801F3F10[D_801F0934].unk0 = D_800EF2D0[D_801F0934].flags & BATTLE_SLOT_FLAG_UNK20;
    D_800EF2D0[D_801F0938].flags |= BATTLE_SLOT_FLAG_UNK20;
    D_800EF2D0[D_801F0934].flags |= BATTLE_SLOT_FLAG_UNK20;
    slot = &D_800EF2D0[D_801F0934];
    other = slot->unk08C;
    if (other != NULL) {
        while (other != slot) {
            if (other->flags & BATTLE_SLOT_FLAG_UNK02) {
                for (j = 0; j < 7; j++) {
                    if (&D_800EF2D0[j] == other) {
                        break;
                    }
                }
                if (j < 7) {
                    D_801F3F10[j].unk0 = D_800EF2D0[j].flags & BATTLE_SLOT_FLAG_UNK20;
                    D_800EF2D0[j].flags |= BATTLE_SLOT_FLAG_UNK20;
                }
            }
            other = other->unk08C;
        }
    }
    func_800BFE1C(&D_801F0930->anims->parts[D_801F1790++]);
}

static s32 func_801BCAD8(D_801F1770_Node *arg0) {
    func_801B6E68_work *work;
    BattleSpritePrim *prim;
    s32 active;
    s32 size;
    s32 id;
    s32 i;
    s32 j;
    D_801F1B90_Entry *entries = D_801F1B90;

    work = func_800B3698(sizeof(func_801B6E68_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 4) {
        for (i = 0; i < 8; i++) {
            for (j = 0; j < D_801F1B90_COUNT; j++) {
                if (entries[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801F1B90_COUNT) {
                break;
            }
            entries[j].unk0 = arg0->unkE;
            entries[j].unk4 = 0;
            entries[j].unk6 = rand() % 2560 + 0x800;
            id = rand() % 4096;
            work->dir.vx = rsin(id);
            work->dir.vz = rcos(id);
            size = rand() % 200 + 400;
            entries[j].unk8.vx = size * work->dir.vx >> 12;
            entries[j].unk8.vy = -(rand() % 50);
            entries[j].unk8.vz = size * work->dir.vz >> 12;
            size = rand() % 280 + 120;
            entries[j].unk10.vx = size * work->dir.vx >> 12;
            entries[j].unk10.vz = size * work->dir.vz >> 12;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801E2674;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    active = 0;
    work->rot.vx = 0;
    work->rot.vy = 0;
    work->rot.vz = 0;
    RotMatrixYXZ(&work->rot, &work->m);
    work->m.t[0] = arg0->unk10.vx;
    work->m.t[1] = 0;
    work->m.t[2] = arg0->unk10.vz;
    CompMatrix(&D_800F02C8, &work->m, &work->m);
    gte_SetLightMatrix(&work->m);
    gte_func_801ABBD8_ldbk(&work->m);
    id = arg0->unkE;
    for (j = 0; j < D_801F1B90_COUNT; j++) {
        if (entries[j].unk0 == id) {
            gte_ldv0(&entries[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(entries[j].unk6);
            prim->frame = entries[j].unk4;
            gte_stlvnl(&work->pos);
            VectorNormal(&work->pos, &work->dir);
            i = -(entries[j].unk6 >> 3);
            work->pos.vx += work->dir.vx * i >> 12;
            work->pos.vy += work->dir.vy * i >> 12;
            work->pos.vz += work->dir.vz * i >> 12;
            gte_SetTransVector(&work->pos);
            D_801F1788 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801F1788);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)prim->nextOffset < 0) {
                    entries[j].unk0 = 0;
                } else {
                    active++;
                    entries[j].unk4++;
                    entries[j].unk8.vx += entries[j].unk10.vx;
                    entries[j].unk8.vz += entries[j].unk10.vz;
                    entries[j].unk10.vx -= entries[j].unk10.vx >> 3;
                    entries[j].unk10.vz -= entries[j].unk10.vz >> 3;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801B6E68_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (active == 0) * 2;
}

static s32 func_801BCFFC(D_801F1770_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = 0;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801EA6F0;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 6) {
        prim->depth = (arg0->unkC - 6) * 409;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801F1788 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801F1788);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 6;
    arg0->unkC++;
    return (arg0->unkC >= 16) * 2;
}

static s32 func_801BD194(D_801F1770_Node *arg0) {
    s32 offset;

    offset = rsin((arg0->unkC << 10) / 12 + 0x400) * 200 >> 12;
    D_800F02C0.unk2 = (arg0->unkC & 1) ? offset : -offset;
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        return (arg0->unkC >= 12) * 2;
    }
    return 0;
}

static s32 func_801BD258(D_801F1770_Node *arg0) {
    func_801B3BDC_arg0 *work;
    D_801F1770_Node *task;
    s32 slot;
    SVECTOR unused1; // the original's stack frame has room for these two
    MATRIX unused2;

    slot = arg0->unkE;
    if (arg0->unkC == 0) {
        func_800C6DEC(&D_800EF2D0[slot], &arg0->unk10);
        arg0->unk20 = arg0->unk10.vy;
        arg0->unk22 = arg0->unk10.vy / 8;
        D_801F3F10[slot].unk4 = ((func_801B0000_slot *)&D_800EF2D0[slot])->unkC;
    }
    if (arg0->unkC < 16) {
        work = func_800B3698(sizeof(func_801B3BDC_arg0));
        work->unk58[0].unk0.vx = 0;
        work->unk58[0].unk0.vy = 0;
        work->unk58[0].unk0.vz = 0;
        work->unkB8.vx = 0;
        work->unkB8.vy = -ONE;
        work->unkB8.vz = 0;
        func_801B20A0(&work->unk58[0].unk0, &work->unkB8);
        D_800EF2D0[slot].flags |= BATTLE_SLOT_FLAG_UNK04;
        func_801B3A2C(work, &D_800EF2D0[slot]);
        func_800B36B8(sizeof(func_801B3BDC_arg0));
    }
    if (arg0->unkC < 9) {
        D_800EF2D0[slot].unk10 = 0x800;
        D_800EF2D0[slot].pos.vy = arg0->unk20 + D_801F1810.vy;
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 9) {
        arg0->unk20 -= arg0->unk22;
    }
    if (arg0->unkC == 9) {
        task = func_800B2A84(&D_801F1770, func_801BD194);
        task->unkC = 0;
        task = func_800B2A84(&D_801F1770, func_801BCAD8);
        task->unkC = 0;
        task->unkE = D_801F178C++;
        task->unk10 = D_801F1808;
        task = func_800B2A84(&D_801F1770, func_801BCFFC);
        task->unkC = 0;
        task->unk10 = D_801F1808;
        task->unk1C = task->unk1E = (rand() % 2048 + 0x2000) / 4;
        D_800EF2D0[slot].flags &= ~BATTLE_SLOT_FLAG_UNK20;
        D_800EF2D0[slot].flags |= D_801F3F10[slot].unk0;
    }
    arg0->unkC++;
    if (arg0->unkC < 16) {
        return 0;
    }
    if (arg0->unkC == 16) {
        D_800EF2D0[slot].pos = D_801F3F10[slot].unkC;
        ((func_801B0000_slot *)&D_800EF2D0[slot])->unkC = D_801F3F10[slot].unk4;
        D_800EF2D0[slot].flags &= ~BATTLE_SLOT_FLAG_UNK1000;
        if (slot == D_801F0934) {
            func_800BFE1C(&D_801F0930->anims->parts[D_801F1790++]);
        }
        return 0;
    }
    D_800EF2D0[slot].flags &= ~BATTLE_SLOT_FLAG_UNK04;
    return 2;
}

static void func_801BD688(void) {
    D_801F1770_Node *task;
    BattleEffectSlot *slot;
    BattleEffectSlot *other;
    s32 j;

    task = func_800B2A84(&D_801F1770, func_801BD258);
    task->unkC = 0;
    task->unkE = D_801F0934;
    slot = &D_800EF2D0[D_801F0934];
    other = slot->unk08C;
    if (other != NULL) {
        while (other != slot) {
            if (other->flags & BATTLE_SLOT_FLAG_UNK02) {
                for (j = 0; j < 7; j++) {
                    if (&D_800EF2D0[j] == other) {
                        break;
                    }
                }
                if (j < 7) {
                    task = func_800B2A84(&D_801F1770, func_801BD258);
                    task->unkC = 0;
                    task->unkE = j;
                }
            }
            other = other->unk08C;
        }
    }
    D_800EF2D0[D_801F0938].flags &= ~BATTLE_SLOT_FLAG_UNK20;
    D_800EF2D0[D_801F0938].flags |= D_801F3F10[D_801F0938].unk0;
}

static s32 func_801BD7D8(D_801F1770_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801F1780, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

static s32 func_801BD830(D_801F1770_Node *arg0) {
    s32 frame;
    s32 i;
    s32 twice;

    CompMatrix(&D_800F02C8, &D_801F17C0, &D_801F17E0);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        if ((D_800EEC5C & BATTLE_STATE_UNK001) || func_800C5490() < 0) {
            return 0;
        }
    }
    if (arg0->unkC == 0) {
        sndCmd21(-1, 0);
        func_801B4CDC(D_801F07CC, &D_801F17C0, &D_800EF2D0[D_801F0938]);
        func_800BD594();
        func_800B3B54(&D_800EF2D0[D_801F0938], &D_801F1820, &D_801BE234);
        D_801F1808 = D_800EF2D0[D_801F0934].pos;
        D_801F1818 = D_800EF2D0[D_801F0938].pos;
        for (i = 0; i < 7; i++) {
            D_801F3F10[i].unkC = D_800EF2D0[i].pos;
        }
        func_800C6DEC(&D_800EF2D0[D_801F0934], &D_801F1810);
    }
    frame = arg0->unkC;
    if (frame < 78) {
        if (frame == 10) {
            func_800C4764(D_801EFB80, 0, 0x80);
        }
        if (frame == 0) {
            func_800C2AB0(&D_800EF2D0[D_801F0938], 1);
        }
        if (frame == 2) {
            func_800C52D0(540, D_801F1780);
        }
        if (frame == 14) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800BB084(D_801F1780);
        }
        if (frame == 15) {
            func_800C52D0(541, D_801F1780);
        }
        if (frame == 1) {
            func_801B6188();
        }
        if (frame == 8) {
            func_801B647C();
        }
        if (frame == 10) {
            func_801B74C8();
        }
        if (frame == 20) {
            func_801B7C3C();
        }
        if (frame == 24) {
            func_801B80CC();
        }
        if (frame == 26) {
            func_801B8684();
        }
        if (frame == 67) {
            func_800C6D3C(0, 1, 8, 0xFF);
        }
        if (frame == 68) {
            func_801B88D8();
        }
    } else if ((frame -= 78) < 13) {
        if (frame == 0) {
            func_800C2AB0(&D_800EF2D0[D_801F0938], 2);
            func_801B7AB8();
        }
        if (frame == 12) {
            func_800C6DEC(&D_800EF2D0[D_801F0938], &arg0->unk10);
            D_801F17C0.t[0] = arg0->unk10.vx;
            D_801F17C0.t[1] = arg0->unk10.vy;
            D_801F17C0.t[2] = arg0->unk10.vz;
        }
    } else if ((frame -= 13) < 12) {
        if (frame == 0) {
            func_801B4D4C(func_801B9F40);
        }
        if (frame == 9) {
            func_801BA6D8();
        }
    } else if ((frame -= 12) < 0) {
        // no frame gets here, but the match needs the test
    } else if (frame < 38) {
        if (frame == 16) {
            func_800C4764(D_801EFE14, 0, 0x80);
        }
        if (frame == 0) {
            D_800EF2D0[D_801F0938].flags &= ~BATTLE_SLOT_FLAG_UNK08;
        }
        if (frame >= 9 && frame < 14) {
            D_800EF2D0[D_801F0938].pos.vy -= 800;
        }
        if (frame == 8) {
            func_801BA7C8();
        }
    } else if ((frame -= 38) < 60) {
        if (frame == 21) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800BB084(D_801F1780);
        }
        if (frame == 0) {
            func_801B4F98();
        }
        if (frame == 20) {
            func_801B4D4C(func_801BAA94);
        }
    } else if ((frame -= 60) < 42) {
        if (frame == 1) {
            func_800C4764(D_801F024C, 0, 0x80);
        }
        if (frame == 0) {
            func_800C52D0(542, D_801F1780);
        }
        if (frame == 10) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800BB084(D_801F1780);
        }
        if (frame == 0) {
            func_801BAD78();
        }
        if (frame == 6) {
            func_801BB278();
        }
        if (frame == 40) {
            func_800C6D3C(0, 4, 8, 0xFF);
        }
        if (frame == 41) {
            D_801F17C0.t[0] = D_801F17A8.vx;
            D_801F17C0.t[2] = D_801F17A8.vz;
        }
    } else if ((frame -= 42) < 90) {
        if (frame == 0) {
            func_800C2AB0(&D_800EF2D0[D_801F0938], 3);
            func_800C6DEC(&D_800EF2D0[D_801F0938], &D_801F4150);
            func_800C6DEC(&D_800EF2D0[D_801F0934], &D_801F4148);
            i = D_801F4148.vz - D_801F4150.vz;
            twice = i * 2;
            if (i < -2200) {
                arg0->unk22 = (twice + 4400) / 16;
            } else {
                arg0->unk22 = 0;
            }
        }
        if (frame < 16) {
            D_800EF2D0[D_801F0938].pos.vz += arg0->unk22;
        }
        if (frame == 2) {
            func_801BB570();
        }
        if (frame == 45) {
            func_801BC6F4();
        }
        if (frame == 89) {
            D_801F17C0.t[0] = D_801F1818.vx;
            D_801F17C0.t[1] = D_801F1818.vy;
            D_801F17C0.t[2] = D_801F1818.vz;
        }
    } else if ((frame -= 90) < 37) {
        if (frame == 10) {
            func_800C4764(D_801F04BC, 0, 0x80);
        }
        if (frame == 0) {
            func_800C2AB0(&D_800EF2D0[D_801F0938], 4);
            D_800EF2D0[D_801F0938].pos = D_801F1818;
            func_800C6DB4(0, 0);
            func_801B4D78();
        }
        if (frame == 2) {
            func_801BD688();
            func_801B4D4C(func_801BD7D8);
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 371) {
        return 0;
    }
    func_801B4D78();
    func_800C6DB4(0, 0);
    return 2;
}

static s32 func_801BE158(D_801F1770_Node *arg0) {
    s32 done;

    D_801F1788 = (arg0->unkC & 1) ? D_801F1784 + 0x8000 : D_801F1784;
    done = (func_800B2B68(&D_801F1770) == 0) * 2;
    arg0->unkC++;
    return done;
}
