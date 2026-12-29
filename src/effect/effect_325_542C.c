/**
 * @file effect_325_542C.c
 * @brief Diablos Summon (Dark Messenger)
 */
#include "common.h"
#include "battle/bc_object14.h"
#include "effect/lib/rot.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_325_542C.h"
#include "battle/bc_object1.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "battle/bc_object16.h"
#include "battle/bc_object13.h"
#include "battle/bc_object11.h"
#include "battle/bc_object9.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object15.h"
#include "effect/lib/func_801A2ABC.h"
#include "effect/effect_325_2764.h"
#include "effect/gte_func_801A459C.h"
#include "psxsdk/libc.h"
#include "peripherals/vibration.h"

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
} func_80197DFC_vec;

typedef struct {
    /** 0x0 */ func_80197DFC_vec unk0;
    /** 0x6 */ func_80197DFC_vec unk6;
} func_80197DFC_arg0;

#define FUNC_80198F94_GTE_FLAGS 0x60000

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
} func_801961E4_depth;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s16 unk8[4];
    /** 0x10 */ s16 unk10[4];
} func_801961E4_colour;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_801961E4_anim;

typedef union {
    s32 *word;
    u16 *half;
    s16 *shalf;
    func_801961E4_colour *colour;
    func_801961E4_depth *depth;
    func_801961E4_anim *anim;
} func_801961E4_slot;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801961E4_depthKey;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4[2];
    /** 0x08 */ s32 unk8[3];
} func_801961E4_animKey;

typedef union {
    s32 *word;
    u16 *half;
    func_801961E4_depthKey *depth;
    func_801961E4_animKey *anim;
} func_801961E4_table;

static s32 *func_80195FD8(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5);

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_80196D50_work;

#define FUNC_80195F70_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_80195F70_arg1;

static void func_80195F70(s32 arg0, func_80195F70_arg1 *arg1, s32 *arg2);

#define FUNC_80195F08_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_80195F08_arg1;

static void func_80195F08(s32 arg0, func_80195F08_arg1 *arg1, s16 *arg2);

typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
} func_80196C44_arg2;

void func_80196824(void);

static void func_80196804(void);

extern s32 D_801A3DA0;

void func_80196884(s32 arg0);

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 *unk4;
} D_801A3E38_Entry;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ D_801A3E38_Entry unk8[0];
} D_801A3E38_Struct;

extern D_801A3E38_Struct *D_801A3E38;

void func_8019698C(void);

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ VECTOR unk8;
    /** 0x18 */ EffectTri *unk18;
    /** 0x1C */ u8 *unk1C;
    /** 0x20 */ u8 *unk20;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ s16 unk26;
    /** 0x28 */ s16 unk28;
    /** 0x2A */ u8 pad2A[0x2];
    /** 0x2C */ SVECTOR *unk2C;
} func_801956E4_arg2; /* 0x30 */

typedef struct {
    /** 0x0 */ DVECTOR unk0;
    /** 0x4 */ u16 unk4;
    /** 0x6 */ u8 unk6;
    /** 0x7 */ u8 unk7;
} func_8019784C_vertex;

typedef struct {
    /** 0x00 */ s16 *unk0;
    /** 0x04 */ func_8019784C_vertex *unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ u32 unk18;
    /** 0x1C */ func_8019784C_vertex unk1C[4];
    /** 0x3C */ s32 unk3C;
    /** 0x40 */ u8 pad40[0x4];
    /** 0x44 */ s32 unk44;
    /** 0x48 */ u8 pad48[0x4];
    /** 0x4C */ s32 unk4C;
    /** 0x50 */ s16 unk50;
    /** 0x52 */ s16 unk52;
    /** 0x54 */ s16 *unk54;
    /** 0x58 */ u32 *unk58;
    /** 0x5C */ s32 unk5C;
    /** 0x60 */ func_8019784C_vertex *unk60;
} func_8019769C_arg1; /* 0x64 */

typedef struct {
    /** 0x00 */ u16 unk0[3];
    /** 0x06 */ u16 unk6;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
} func_80196E48_triangle; /* 0x10 */

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
} func_80196E48_quad; /* 0x14 */

#define FUNC_80196E48_MASK_FFF 0xFFF
#define FUNC_80196E48_FLAG_200 0x200

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x10];
    /** 0x30 */ func_800BB1B4_arg1 unk30;
} func_80197B60_work; /* 0x5C */

typedef struct D_801A3DB4_Entry {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ union {
        s32 word;
        s16 half[2];
    } unk10;
    /** 0x14 */ struct D_801A3DB4_Entry *unk14;
} D_801A3DB4_Entry; /* 0x18 */

typedef struct {
    /** 0x00 */ D_801A3DB4_Entry *unk0;
    /** 0x04 */ D_801A3DB4_Entry *unk4;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ union {
        s32 word;
        s16 half[2];
    } unk28;
    /** 0x2C */ s16 unk2C;
    /** 0x2E */ s16 unk2E;
} D_801A3DB8_Entry; /* 0x30 */

typedef struct {
    /** 0x00 */ BattleSpriteAnim *unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ u8 unkA;
    /** 0x0B */ u8 unkB;
    /** 0x0C */ s8 unkC;
    /** 0x0D */ s8 unkD;
    /** 0x0E */ s8 unkE;
    /** 0x0F */ s8 unkF;
} D_801A3DB0_Entry; /* 0x10 */

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
} func_8019940C_entry;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ s32 unk18[1];
} D_801A3D4C_Node;

typedef struct {
    /** 0x0 */ BattleEffectSlot *unk0;
    /** 0x4 */ s16 unk4;
    /** 0x6 */ s16 unk6;
    /** 0x8 */ s16 unk8;
    /** 0xA */ s16 unkA;
} func_8019B0A4_target; /* 0xC */

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ u8 unkE;
    /** 0x00F */ u8 unkF;
    /** 0x010 */ s32 unk10;
    /** 0x014 */ u8 *unk14[16];
    /** 0x054 */ u8 *unk54[16];
    /** 0x094 */ func_8019B0A4_target unk94[10];
    /** 0x10C */ BattleEffectSlot unk10C;
    /** 0x1A8 */ BattleEffectSlot unk1A8;
    /** 0x244 */ EffectMesh unk244;
    /** 0x254 */ EffectMesh unk254;
    /** 0x264 */ s32 unk264[0x38];
    /** 0x344 */ s32 unk344[0x11A];
    /** 0x7AC */ s32 unk7AC[0x7A];
} D_801A3D5C_Node; /* 0x994 */

typedef struct {
    /** 0x0000 */ D_801A3D5C_Node unk0[1];
    /** 0x0994 */ func_8019940C_entry unk994[0x100];
    /** 0x0D94 */ SVECTOR unkD94[0x7D0];
    /** 0x4C14 */ D_801A3E38_Struct unk4C14;
    /** 0x4C1C */ D_801A3E38_Entry unk4C1C[8];
    /** 0x4C5C */ union {
        D_801A3DB4_Entry trail[0x200];
        D_801A3DB0_Entry sprite[0xA0];
    } unk4C5C;
    /** 0x7C5C */ D_801A3DB8_Entry unk7C5C[0x40];
    /** 0x885C */ u8 unk885C[2][0x7000];
    // The rest is where the files of the summon are read to.
    /** 0x1685C */ u8 unk1685C[0x2185C - 0x1685C];
    /** 0x2185C */ u8 unk2185C[0x31B5C - 0x2185C];
    /** 0x31B5C */ u8 unk31B5C[0x3505C - 0x31B5C];
    /** 0x3505C */ u8 unk3505C[0x35F7C - 0x3505C];
    /** 0x35F7C */ u8 unk35F7C[0x3704C - 0x35F7C];
    /** 0x3704C */ u8 unk3704C[0x3903C - 0x3704C];
    /** 0x3903C */ u8 unk3903C[0x397CC - 0x3903C];
    /** 0x397CC */ u8 unk397CC[0x3B02C - 0x397CC];
    /** 0x3B02C */ u8 unk3B02C[0x3B4E4 - 0x3B02C];
    /** 0x3B4E4 */ u8 unk3B4E4[0x3D01C - 0x3B4E4];
    /** 0x3D01C */ u8 unk3D01C[0x3F00C - 0x3D01C];
    /** 0x3F00C */ u8 unk3F00C[0x40FFC - 0x3F00C];
    /** 0x40FFC */ u8 unk40FFC[0x42620 - 0x40FFC];
    /** 0x42620 */ u8 unk42620[0x42E54 - 0x42620];
    /** 0x42E54 */ u8 unk42E54[0x42FEC - 0x42E54];
    /** 0x42FEC */ u8 unk42FEC[0x44FDC - 0x42FEC];
    /** 0x44FDC */ u8 unk44FDC[0x46FCC - 0x44FDC];
    /** 0x46FCC */ u8 unk46FCC[0x48FBC - 0x46FCC];
    /** 0x48FBC */ u8 unk48FBC[0x4AFAC - 0x48FBC];
    /** 0x4AFAC */ u8 unk4AFAC[0x4B558 - 0x4AFAC];
    /** 0x4B558 */ u8 unk4B558[0x4BBC4 - 0x4B558];
    /** 0x4BBC4 */ u8 unk4BBC4[0x4C244 - 0x4BBC4];
    /** 0x4C244 */ u8 unk4C244[0x4CF9C - 0x4C244];
    /** 0x4CF9C */ u8 unk4CF9C[0x4EF8C - 0x4CF9C];
    /** 0x4EF8C */ u8 unk4EF8C[0x51D40 - 0x4EF8C];
    /** 0x51D40 */ u8 unk51D40[1];
} D_801A3E14_Struct;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ DVECTOR unk8;
    /** 0x0C */ u8 padC[0x4];
    /** 0x10 */ CVECTOR unk10;
} func_80198028_arg0; /* 0x14 */

typedef struct {
    /** 0x00 */ u32 *unk0;
    /** 0x04 */ DVECTOR unk4;
    /** 0x08 */ u8 pad8[0x4];
    /** 0x0C */ CVECTOR unkC[4];
    /** 0x1C */ CVECTOR unk1C[4];
    /** 0x2C */ s32 unk2C;
    /** 0x30 */ func_80198028_arg0 unk30[0x20];
} func_80198238_arg0; /* 0x2B0 */

typedef struct {
    /** 0x00 */ u8 pad0[0x8];
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA[1];
} func_80199488_anim;

typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ u32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ u8 pad14[0x8];
    /** 0x1C */ D_801A3DB0_Entry *unk1C;
    /** 0x20 */ D_801A3DB0_Entry *unk20;
} func_80199A24_arg1; /* 0x24 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ SVECTOR unk8[1];
} func_80199D58_arg0;

typedef struct {
    /** 0x0 */ CVECTOR unk0;
    /** 0x4 */ s32 unk4;
    /** 0x8 */ s32 unk8;
} func_80199E10_prim;

typedef struct {
    /** 0x00 */ CVECTOR unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ CVECTOR unkC;
    /** 0x10 */ CVECTOR unk10;
} func_8019A038_prim;

typedef struct {
    /** 0x00 */ CVECTOR unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ CVECTOR unkC;
    /** 0x10 */ CVECTOR unk10;
    /** 0x14 */ CVECTOR unk14;
} func_8019A254_prim;

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ s32 *unk4;
    /** 0x08 */ s32 *unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
} func_80199E10_arg0; /* 0x14 */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_801A2ABC_arg0 unk20;
} func_8019A6E0_work; /* 0x8C */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ BattleEffectPrim unk20;
} func_8019B0A4_work; /* 0x78 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x2];
    /** 0x10 */ s16 unk10;
    /** 0x12 */ u8 pad12[0x2];
    /** 0x14 */ u32 unk14;
} func_8019AD3C_work; /* 0x18 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
} D_801A3D6C_Node; /* 0x10 */

#define D_801A3DAC_NONE 0
#define D_801A3DAC_2 2
#define D_801A3DAC_3 3

extern s32 D_8019DEF0;
extern s32 D_8019DEF4;
extern u8 D_8019DEF8[];
extern u8 D_8019DF00[];
extern u8 D_8019DF08[];
extern u8 D_8019DF10[];
extern u8 D_8019DF18[];
extern u8 D_8019DF28[];
extern u8 D_8019DF3C[];
extern u8 D_8019E000[];
extern u8 D_8019E164[];
extern u8 D_8019E2A8[];
extern u8 D_8019E3F4[];
extern u8 D_8019E518[];
extern u8 D_8019E5F8[];
extern BattleSpriteAnim D_8019E740;
extern BattleSpriteAnim D_8019E7B4;
extern BattleSpriteAnim D_8019E960;
extern s32 D_8019EB0C[];
extern u8 D_801A0524[];
extern EffectAnimSet *D_801A3D44;
extern BattleEffectSlot *D_801A3D48;
extern func_800B2A84_List D_801A3D4C;
extern func_800B2A84_List D_801A3D5C;
extern func_800B2A84_List D_801A3D6C;
extern D_801A3D6C_Node D_801A3D7C[1];
extern u8 *D_801A3D8C;
extern s32 D_801A3D90;
extern s32 D_801A3D94;
extern s32 D_801A3D98;
extern s32 D_801A3D9C;
extern s32 D_801A3DA4;
extern s32 D_801A3DA8;
extern s8 D_801A3DAC;
extern D_801A3DB0_Entry *D_801A3DB0;
extern D_801A3DB4_Entry *D_801A3DB4;
extern D_801A3DB8_Entry *D_801A3DB8;
extern s16 D_801A3DBC;
extern s16 D_801A3DBE;
extern s16 D_801A3DC0;
extern s16 D_801A3DC2;
extern SVECTOR D_801A3DC4[];
extern D_801A3E14_Struct *D_801A3E14;
extern MATRIX D_801A3E18;
extern u8 D_801A3E3C[128][128];
extern s16 D_801A7FB8[];
extern D_801A3E14_Struct D_801A8FBC;

#define FUNC_801956E4_FLAG_C 0xC

POLY_F4 *func_8019AF60(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4);
void func_801956E4(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);
static u8 *func_80196E48(func_8019769C_arg1 *arg0, u8 *arg1);
static u8 *func_8019769C(EffectMesh *arg0, func_8019769C_arg1 *arg1, u8 *arg2);
void func_8019784C(func_8019769C_arg1 *arg0);
void func_80197A68(BattleEffectSlot *arg0, s32 arg1, s16 arg2, s16 arg3, func_8019784C_vertex *arg4);
void func_80197B60(BattleEffectSlot *arg0, VECTOR *arg1);
static void func_80197D30(BattleEffectSlot *arg0, SVECTOR *arg1, SVECTOR *arg2);
static void func_80197EF4(s16 arg0, s16 arg1, s16 arg2);
static D_801A3DB4_Entry *func_80197FA4(void);
static D_801A3DB0_Entry *func_80199684(void);
static void func_80198028(func_80198028_arg0 *arg0, func_80198028_arg0 *arg1, DVECTOR *arg2, DVECTOR *arg3);
void func_80198238(func_80198238_arg0 *arg0, D_801A3DB4_Entry *arg1, s32 arg2);
void func_80198544(void);
void func_80198748(void);
static D_801A3DB4_Entry *func_80198DE0(D_801A3DB8_Entry *arg0);
static void func_80198F54(void);
void func_8019940C(s32 arg0, s32 arg1, MATRIX *arg2);
static void func_80199488(void);
void func_80199710(s32 arg0, s32 arg1, s32 arg2);
static void func_80199880(void);
static void func_8019990C(void);
static void func_8019998C(void);
static void func_80199A24(EffectMesh *arg0, func_80199A24_arg1 *arg1);
void func_80199C9C(BattleEffectSlot *arg0);
static void func_80199D58(func_80199D58_arg0 *arg0, func_80199D58_arg0 *arg1, s32 arg2, SVECTOR *arg3);
static void func_80199E10(func_80199E10_arg0 *arg0);
static void func_80199F24(func_80199E10_arg0 *arg0);
static void func_8019A038(func_80199E10_arg0 *arg0);
static void func_8019A254(func_80199E10_arg0 *arg0);
static void func_8019A4F4(s32 *arg0, s32 *arg1, s32 arg2, s32 *arg3);
void func_8019A6E0(s16 arg0, s16 arg1, s16 arg2, s32 *arg3, u8 **arg4, s32 arg5, s32 arg6, u8 **arg7, s32 arg8, s32 arg9);
static void func_8019A880(s16 arg0, s16 arg1, s16 arg2, s32 *arg3);
static void func_8019A988(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_8019AB20(D_801A3D4C_Node *arg0);
s32 func_8019ABFC(D_801A3D4C_Node *arg0);
static void func_8019ACBC(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u8 *arg4);
void func_8019AD3C(BattleEffectSlot *arg0, s16 *arg1);
static POLY_F4 *func_8019B01C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, POLY_F4 *arg6);
s32 func_8019D9C4(D_801A3D6C_Node *arg0);
s32 func_8019B0A4(D_801A3D5C_Node *arg0);

void func_8019542C(MATRIX *arg0, MATRIX *arg1) {
    VECTOR side;
    VECTOR up;
    VECTOR forward;

    up.vx = arg0->m[0][1];
    up.vy = arg0->m[1][1];
    up.vz = arg0->m[2][1];
    VectorNormal(&up, &up);
    arg1->m[0][1] = up.vx;
    arg1->m[1][1] = up.vy;
    arg1->m[2][1] = up.vz;
    side.vx = up.vy;
    side.vy = -up.vx;
    side.vz = 0;
    VectorNormal(&side, &side);
    arg1->m[0][0] = side.vx;
    arg1->m[1][0] = side.vy;
    arg1->m[2][0] = side.vz;
    OuterProduct12(&side, &up, &forward);
    VectorNormal(&forward, &forward);
    arg1->m[0][2] = forward.vx;
    arg1->m[1][2] = forward.vy;
    arg1->m[2][2] = forward.vz;
    arg1->t[0] = arg0->t[0];
    arg1->t[1] = arg0->t[1];
    arg1->t[2] = arg0->t[2];
}

void func_80195550(SVECTOR *arg0, MATRIX *arg1) {
    MATRIX ry;
    MATRIX rx;
    MATRIX rz;
    MATRIX yx;

    effectMatrixSetRotY(arg0->vy, &ry);
    effectMatrixSetRotX(arg0->vx, &rx);
    MulMatrix0(&ry, &rx, &yx);
    effectMatrixSetRotZ(arg0->vz, &rz);
    MulMatrix0(&yx, &rz, arg1);
}

void func_801955E0(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

void func_801956E4(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    func_801956E4_arg2 *req = (func_801956E4_arg2 *)arg2;
    func_801A2ABC_arg0 *prim;
    s32 *model;
    EffectVertexAnim *anim;
    SVECTOR *verts;
    MATRIX m;
    SVECTOR pos;
    VECTOR scale;
    MATRIX scaleMtx;

    // The first two scale halves and the four colour bytes are read a word at a time.
    if ((*(s32 *)arg1->scale | arg1->scale[2]) == 0) {
        return;
    }
    if (arg1->depth >= ONE && *(u32 *)&arg1->colour == 0) {
        return;
    }
    prim = func_800B3698(sizeof(func_801A2ABC_arg0));
    model = (s32 *)arg0[0];
    anim = (EffectVertexAnim *)((u8 *)model + model[arg1->mesh + 2]);
    prim->unk0 = (s32 *)anim;
    if (arg1->frameA == arg1->frameB) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->unk4 = (u32 *)verts;
    } else if (arg1->weight == 0) {
        if (arg1->frameA == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameA * anim->count];
        }
        prim->unk4 = (u32 *)verts;
    } else if (arg1->weight == ONE) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->unk4 = (u32 *)verts;
    } else {
        func_801955E0((EffectVertexAnim *)prim->unk0, arg1->frameA, arg1->frameB, arg1->weight, req->unk2C);
        prim->unk4 = (u32 *)req->unk2C;
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_40000) {
        func_80195550((SVECTOR *)arg1->rot, &m);
    } else {
        effectMatrixSetRotZXY((SVECTOR *)arg1->rot, &m);
    }
    if (req->unk8.pad != 0) {
        pos.vx = arg1->pos[0] * req->unk8.vx >> 12;
        pos.vy = arg1->pos[1] * req->unk8.vy >> 12;
        pos.vz = arg1->pos[2] * req->unk8.vz >> 12;
    } else {
        pos.vx = arg1->pos[0];
        pos.vy = arg1->pos[1];
        pos.vz = arg1->pos[2];
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_800) {
        ApplyMatrixSV(&m, &pos, &pos);
    }
    if (req->unk8.pad != 0) {
        ScaleMatrix(&m, &req->unk8);
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_1000) {
        gte_SetRotMatrix(&D_800F02C8);
        gte_ldv0(&req->unk0);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stlvnl(m.t);
        gte_SetRotMatrix(&D_801A3E18);
        gte_ldv0(&pos);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stlvnl(&scale);
        m.t[0] += scale.vx;
        m.t[1] += scale.vy;
        m.t[2] += scale.vz;
        MulMatrix2(&D_801A3E18, &m);
    } else if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_200) {
        gte_SetRotMatrix(&D_800F02C8);
        gte_ldv0(&req->unk0);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stlvnl(m.t);
        m.t[0] += pos.vx;
        m.t[1] += pos.vy;
        m.t[2] += pos.vz;
    } else {
        pos.vx += req->unk0.vx;
        pos.vy += req->unk0.vy;
        pos.vz += req->unk0.vz;
        gte_SetRotMatrix(&D_800F02C8);
        gte_ldv0(&pos);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stlvnl(m.t);
        MulMatrix2(&D_800F02C8, &m);
    }
    m.t[0] += D_800F02C8.t[0];
    m.t[1] += D_800F02C8.t[1];
    m.t[2] += D_800F02C8.t[2];
    if (*(s32 *)arg1->scale != ((ONE << 16) | ONE) || arg1->scale[2] != ONE) {
        if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_100) {
            scaleMtx.m[0][0] = arg1->scale[0];
            scaleMtx.m[1][1] = arg1->scale[1];
            scaleMtx.m[2][2] = arg1->scale[2];
            scaleMtx.m[1][2] = 0;
            scaleMtx.m[0][2] = 0;
            scaleMtx.m[2][1] = 0;
            scaleMtx.m[0][1] = 0;
            scaleMtx.m[2][0] = 0;
            scaleMtx.m[1][0] = 0;
            MulMatrix(&m, &scaleMtx);
        } else {
            scale.vx = arg1->scale[0];
            scale.vy = arg1->scale[1];
            scale.vz = arg1->scale[2];
            ScaleMatrix(&m, &scale);
        }
    }
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_4000) {
        prim->unk1C = EFFECT_EMIT_VERTS_SET;
    } else {
        prim->unk1C = EFFECT_EMIT_VERTS_SET | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_2000) {
        prim->unk1C |= FUNC_801956E4_FLAG_C;
    }
    prim->unkC = arg1->depth;
    if (prim->unkC != 0) {
        prim->unk1C |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
        *(u32 *)&prim->unk8 = *(u32 *)&arg1->colour;
    }
    prim->unk18 = req->unk24;
    prim->unk22 = 0;
    prim->unk20 = 0;
    prim->unk24.y = 0;
    prim->unk24.x = 0;
    prim->unk24.h = 256;
    prim->unk24.w = 256;
    switch (req->unk1C[arg1->mesh]) {
    case '0':
        break;
    case '1':
        prim->unk2C.x = 0;
        prim->unk2C.y = 128;
        prim->unk2C.h = 128;
        prim->unk2C.w = 256;
        prim->unk22 = req->unk26 & 0x7F;
        break;
    }
    if (req->unk28 != 0) {
        prim->unkC = req->unk28;
        *(s32 *)&prim->unk8 = 0;
        prim->unk1C |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
    }
    if (req->unk20[arg1->mesh] == '0') {
        req->unk18 = func_801A4FD4(prim, D_800FA5E8->ot, 2, req->unk18);
    } else {
        req->unk18 = func_80194FD4(prim, D_800FA5E8->ot, 2, req->unk18);
    }
    func_800B36B8(sizeof(func_801A2ABC_arg0));
}

static void func_80195D88(EffectPoseModel *arg0, s32 *arg1, s32 arg2) {
    EffectPoseParts *parts;
    EffectPosePart *part;
    s32 *offset;
    s32 *slot;
    s32 count;
    s32 flags;
    s32 i;

    effectFillWords(arg1, 0, arg2 >> 2);
    arg1[0] = (s32)arg0;
    slot = arg1 + 2;
    parts = (EffectPoseParts *)((u8 *)arg0 + arg0->partsOffset);
    count = parts->count;
    offset = parts->offsets;
    for (i = 0; i < count; i++) {
        part = (EffectPosePart *)((u8 *)parts + *offset++);
        flags = part->flags;
        if (flags & EFFECT_POSE_ACC0) {
            slot += 9;
        } else if (flags & EFFECT_POSE_VEL0) {
            slot += 6;
        } else if (flags & EFFECT_POSE_KEY0) {
            slot += 3;
        }
        if (flags & EFFECT_POSE_ACC1) {
            slot += 9;
        } else if (flags & EFFECT_POSE_VEL1) {
            slot += 6;
        } else if (flags & EFFECT_POSE_KEY1) {
            slot += 3;
        }
        if (flags & (EFFECT_POSE_SCALE_KEY | EFFECT_POSE_SCALE_VEL |
                     EFFECT_POSE_SCALE_ACC)) {
            slot[2] = ONE << 16;
            slot[1] = ONE << 16;
            slot[0] = ONE << 16;
        }
        if (flags & EFFECT_POSE_SCALE_ACC) {
            slot += 9;
        } else if (flags & EFFECT_POSE_SCALE_VEL) {
            slot += 6;
        } else if (flags & EFFECT_POSE_SCALE_KEY) {
            slot += 3;
        }
        if (flags & EFFECT_POSE_ACC3) {
            slot += 6;
        } else if (flags & EFFECT_POSE_VEL3) {
            slot += 4;
        } else if (flags & EFFECT_POSE_KEY3) {
            slot += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            slot += 3;
        }
        if (flags & EFFECT_POSE_ANIM) {
            slot += 4;
        }
    }
}

static void func_80195F08(s32 arg0, func_80195F08_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_80195F08_END) {
            return;
        }
        arg1++;
        recordId = arg1->unk0;
    }
    vec = &arg1->unk4;
    arg1++;
    if (recordId == arg0) {

        *arg2++ = vec->vx;
        *arg2++ = vec->vy;
        *arg2 = vec->vz;
    }
}

static void func_80195F70(s32 arg0, func_80195F70_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_80195F70_END) {
            return;
        }
        arg1++;
        recordId = arg1->unk0;
    }
    words = arg1->unk4;
    arg1++;
    if (recordId == arg0) {

        *arg2++ = *words++;
        *arg2++ = *words++;
        *arg2 = *words;
    }
}

static s32 *func_80195FD8(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5) {
    s32 *cursor = *arg2;
    s32 *vel;
    s32 *acc;
    s32 *pos;

    if (D_8019DF38 != 0) {
        if (arg0 & (EFFECT_POSE_KEY0 | EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
            pos = arg3;
            goto emit;
        }
    } else {
        if (arg0 & EFFECT_POSE_ACC0) {
            vel = arg3 + 3;
            acc = arg3 + 6;
            vel[0] += acc[0];
            vel[1] += acc[1];
            vel[2] += acc[2];
            goto move;
        }
        if (arg0 & EFFECT_POSE_VEL0) {
            vel = arg3 + 3;
move:
            arg3[0] += vel[0];
            arg3[1] += vel[1];
            arg3[2] += vel[2];
            pos = arg3;
            goto emit;
        }
        if (arg0 & EFFECT_POSE_KEY0) {
            pos = arg3;
emit:
            arg5[0] = pos[0] >> 16;
            arg5[1] = pos[1] >> 16;
            arg5[2] = pos[2] >> 16;
        }
    }
    if (arg0 & EFFECT_POSE_KEY0) {
        func_80195F70(arg4, (func_80195F70_arg1 *)(arg1 + *cursor++), arg3);
        arg5[0] = *arg3++ >> 16;
        arg5[1] = *arg3++ >> 16;
        arg5[2] = *arg3++ >> 16;
    } else if (arg0 & (EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_VEL0) {
        func_80195F70(arg4, (func_80195F70_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    } else if (arg0 & EFFECT_POSE_ACC0) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_ACC0) {
        func_80195F70(arg4, (func_80195F70_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    }
    *arg2 = cursor;
    return arg3;
}

static s32 func_801961E4(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2) {
    EffectPartPose part;
    s32 *cursor;
    EffectPoseParts *parts;
    s32 *offset;
    func_801961E4_table depthTab;
    func_801961E4_table animTab;
    u8 *entry;
    func_801961E4_slot slot;
    s16 *vel;
    s16 *acc;
    u16 *rgb;
    u16 frame;
    s32 count;
    s32 frames;
    u32 flags;
    s32 depthKey;
    s32 animKey;
    s32 level;
    s32 value;
    s32 limit;
    s32 i;

    parts = (EffectPoseParts *)((u8 *)arg0[0] + ((EffectPoseModel *)arg0[0])->partsOffset);
    frames = parts->unk004;
    if (arg0[1] >= frames) {
        return 0;
    }
    offset = parts->offsets;
    slot.word = arg0 + 2;
    count = parts->count;
    for (i = 0; i < count; i++) {
        effectFillWords((s32 *)&part, 0, sizeof(part) / sizeof(s32));
        entry = (u8 *)parts + *offset++;
        part.index = i;
        part.scale[2] = ONE;
        part.scale[1] = ONE;
        part.scale[0] = ONE;
        cursor = (s32 *)entry;
        part.unk004 = *cursor++;
        part.mesh = (u8)part.unk004;
        flags = *cursor++;
        slot.word = func_80195FD8(flags, entry, &cursor, slot.word, arg0[1], part.pos);
        slot.word = func_80195FD8(flags >> 3, entry, &cursor, slot.word, arg0[1], part.rot);
        slot.word = func_80195FD8(flags >> 6, entry, &cursor, slot.word, arg0[1], part.scale);

        if (D_8019DF38 != 0) {
            if (flags & (EFFECT_POSE_KEY3 | EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
                rgb = slot.colour->unk0;
                goto emit;
            }
        } else {
            if (flags & EFFECT_POSE_ACC3) {
                vel = slot.colour->unk8;
                acc = slot.colour->unk10;
                vel[0] += acc[0];
                vel[1] += acc[1];
                vel[2] += acc[2];
                goto ramp;
            }
            if (flags & EFFECT_POSE_VEL3) {
                vel = slot.colour->unk8;
ramp:
                rgb = slot.colour->unk0;
                level = rgb[0] + vel[0];
                if (level < 0) {
                    level = 0;
                } else if (level > 0xFFFF) {
                    level = 0xFFFF;
                }
                rgb[0] = level;
                level = rgb[1] + vel[1];
                if (level < 0) {
                    level = 0;
                } else if (level > 0xFFFF) {
                    level = 0xFFFF;
                }
                rgb[1] = level;
                level = rgb[2] + vel[2];
                if (level < 0) {
                    level = 0;
                } else if (level > 0xFFFF) {
                    level = 0xFFFF;
                }
                rgb[2] = level;
                goto emit;
            }
            if (flags & EFFECT_POSE_KEY3) {
                rgb = slot.colour->unk0;
emit:
                part.colour.r = rgb[0] >> 8;
                part.colour.g = rgb[1] >> 8;
                part.colour.b = rgb[2] >> 8;
                part.colour.cd = 0;
            }
        }
        if (flags & EFFECT_POSE_KEY3) {
            func_80195F08(arg0[1], (func_80195F08_arg1 *)(entry + *cursor++), slot.shalf);

            part.colour.r = *slot.half++ >> 8;
            part.colour.g = *slot.half++ >> 8;
            part.colour.b = *slot.half >> 8;
            part.colour.cd = 0;
            slot.word++;
        } else if (flags & (EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_VEL3) {
            func_80195F08(arg0[1], (func_80195F08_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        } else if (flags & EFFECT_POSE_ACC3) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_ACC3) {
            func_80195F08(arg0[1], (func_80195F08_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            if (D_8019DF38 == 0) {
                slot.depth->unk4 += slot.depth->unk8;
                slot.depth->unk0 += slot.depth->unk4;
                if (slot.depth->unk0 < 0) {
                    slot.depth->unk0 = 0;
                } else {

                    limit = ONE << 16;
                    if (slot.depth->unk0 > limit) {
                        slot.depth->unk0 = limit;
                    }
                }
            }
            depthTab.word = (s32 *)(entry + *cursor++);

            depthKey = *depthTab.word;
            while (depthKey < arg0[1]) {
                if (depthKey == FUNC_80195F08_END) {

                    goto noDepthKey;
                }
                depthTab.depth++;
                depthKey = depthTab.depth->unk0;
            }
            if (depthKey == arg0[1]) {
                depthTab.word = depthTab.depth->unk4;
                value = *depthTab.word++;
                *slot.word++ = value;
                part.depth = value >> 16;
                *slot.word++ = depthTab.word[0];
                *slot.word++ = depthTab.word[1];
            } else {
noDepthKey:
                part.depth = slot.depth->unk0 >> 16;
                slot.depth++;
            }
        }
        if (flags & EFFECT_POSE_ANIM) {
            if (D_8019DF38 == 0) {
                slot.anim->unk8 += slot.anim->unkC;
                slot.anim->unk4 += slot.anim->unk8;
                if (slot.anim->unk4 < 0) {
                    slot.anim->unk4 = 0;
                } else {
                    limit = ONE << 16;
                    if (slot.anim->unk4 > limit) {
                        slot.anim->unk4 = limit;
                    }
                }
            }
            animTab.word = (s32 *)(entry + *cursor++);
            animKey = *animTab.word;
            while (animKey < arg0[1]) {
                if (animKey == FUNC_80195F08_END) {
                    goto noAnimKey;
                }
                animTab.anim++;
                animKey = animTab.anim->unk0;
            }
            if (animKey == arg0[1]) {
                animTab.half = animTab.anim->unk4;
                frame = *animTab.half++;
                *slot.half++ = frame;
                part.frameA = frame;
                frame = *animTab.half++;
                *slot.half++ = frame;
                part.frameB = frame;
                value = *animTab.word++;
                *slot.word++ = value;
                part.weight = value >> 16;
                *slot.word++ = animTab.word[0];
                *slot.word++ = animTab.word[1];
            } else {
noAnimKey:
                part.frameA = *slot.half++;
                part.frameB = *slot.half++;
                part.weight = *slot.word >> 16;
                slot.word += 3;
            }
        }
        arg1(arg0, &part, arg2);
    }
    if (D_8019DF38 == 0) {
        arg0[1]++;
    }
    return frames - arg0[1];
}

static void func_80196804(void) {
    func_800C5338(0x1);
}

void func_80196824(void) {
    func_800C5338(0);
}

void func_80196844(D_801A3E38_Struct *arg0) {
    D_801A3E38 = arg0;
    D_801A3E38->unk0 = 0;
    D_801A3E38->unk1 = 0;
    D_801A3E38->unk3 = D_801A3E38->unk4 = 0;
    D_801A3E38->unk2 = 1;
    D_8019DF38 = 0;
}

void func_80196884(s32 arg0) {
    D_801A3E38_Entry *entry = &D_801A3E38->unk8[D_801A3E38->unk4];

    if (entry->unk0 < 3) {
        func_800BB084(entry->unk4);
        D_801A3E38->unk1 = entry->unk0;
    } else if (entry->unk0 < 5) {
        D_801A3E38->unk2 = 0;
        func_800C49A8(entry->unk4, &D_801A3E38->unk2);
        D_801A3E38->unk1 = entry->unk0 - 3;
    } else {
        D_801A3E38->unk1 = 0;
    }
    D_801A3E38->unk4++;
    D_801A3E38->unk0 = 0;
}

void func_80196954(s16 arg0, u8 *arg1, s16 arg2) {
    D_801A3E38_Struct *queue = D_801A3E38;
    D_801A3E38_Entry *entry = &queue->unk8[queue->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_8019698C(void) {
    D_801A3E38_Entry *entry;

    if (D_801A3E38->unk0 == 0) {
        if (D_801A3E38->unk4 < D_801A3E38->unk3) {
            entry = &D_801A3E38->unk8[D_801A3E38->unk4];
            if (D_801A3E38->unk1 != 0) {
                D_801A3E38->unk1--;
            } else {
                func_8009B5C4(entry->unk2, entry->unk4, 0, func_80196884);
                D_801A3E38->unk0 = 1;
            }
        } else if (D_801A3E38->unk1 != 0) {
            D_801A3E38->unk1--;
        }
    }
}

s32 func_80196A38(void) {
    if (D_801A3E38->unk3 != D_801A3E38->unk4 || D_801A3E38->unk0 != 0 || D_801A3E38->unk2 == 0 || D_801A3E38->unk1 != 0) {
        func_8019698C();
        func_80196804();
        D_8019DF38 = 1;
        return 1;
    }
    func_80196824();
    D_8019DF38 = 0;
    D_801A3E38->unk3 = D_801A3E38->unk4 = 0;
    D_801A3E38->unk2 = 1;
    return 0;
}

s32 func_80196AF0(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801A3E38->unk4 && D_801A3E38->unk2 != 0 && D_801A3E38->unk1 == 0) || arg0 + 1 < D_801A3E38->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_8019698C();
    }
    if (passed != 0) {
        func_80196824();
    } else {
        func_80196804();
    }
    D_8019DF38 = passed == 0;
    return passed;
}

s32 func_80196BB0(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801A3E38->unk4 && D_801A3E38->unk2 != 0 && D_801A3E38->unk1 == 0) || arg0 + 1 < D_801A3E38->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_8019698C();
    }
    return passed;
}

static void func_80196C44(BattleEffectSlot *arg0, EffectMesh *arg1, func_80196C44_arg2 *arg2) {
    arg0->flags = BATTLE_SLOT_FLAG_UNK02;
    arg0->unk07C = -1;
    arg0->unk08C = NULL;
    arg0->unk078 = NULL;
    arg0->unk060.unk001 = 0;
    arg0->unk060.unk000 = 0;
    arg0->unk060.mesh = arg0->unk060.unk008 = arg1;
    arg0->unk060.unk00C.unk0.bytes[1] = 0;
    arg0->unk028.word = 0x808080;
    arg1->skeleton = (EffectSkeleton *)((u8 *)arg2 + arg2->unk4);
    arg1->parts = (u32 *)((u8 *)arg2 + arg2->unk8);
    arg1->unk008 = (u8 *)arg2 + arg2->unkC;
    arg1->unk00C.u = (u16 *)((u8 *)arg2 + arg2->unk10);
}

static void func_80196CC0(BattleEffectSlot *arg0, s16 arg1) {
    func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg1);
}

static void func_80196CF0(BattleEffectSlot *arg0) {
    if (func_800BCA3C(&arg0->unk060, &arg0->unk060.unk00C) == 1) {
        func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg0->unk060.unk00C.unk0.b);
    }
}

static s32 func_80196D50(BattleEffectSlot *arg0, func_800BB368_out *arg1, u32 arg2, s32 arg3) {
    struct EffectAttachment *attachment;
    func_80196D50_work *work = func_800B3698(sizeof(func_80196D50_work));

    attachment = &arg0->unk060;
    CompMatrix(&D_800F02C8, &arg0->mtx, &work->unk0);
    func_800BD1B4(attachment, &work->unk0);
    work->unk20.unk04 = arg1;
    work->unk20.unk18 = 320;
    work->unk20.unk14 = 0;
    work->unk20.unk16 = 0;
    work->unk20.unk1A = 216;

    *(s32 *)&work->unk20.unk1C.cv = arg0->unk028.word;
    *(u32 *)&work->unk20.unk28 = 0;
    work->unk20.unk24 = 0;
    work->unk20.unk20 = arg0->unk07C;
    work->unk20.unk10 = arg3;

    arg2 = func_800BB1B4(attachment->mesh, &work->unk20, D_800FA5E8->ot, 4, arg2);
    func_800BC420(attachment);
    func_800B36B8(sizeof(func_80196D50_work));
    return arg2;
}

static u8 *func_80196E48(func_8019769C_arg1 *arg0, u8 *arg1) {
    func_80196E48_triangle *triangle = (func_80196E48_triangle *)arg0->unk0;
    func_80196E48_quad *quad;
    func_8019784C_vertex *vertices = arg0->unk4;
    POLY_FT3 *poly3 = (POLY_FT3 *)arg1;
    POLY_FT4 *poly4;
    POLY_GT3 *shaded3;
    POLY_GT4 *shaded4;
    s32 colour3; // the match needs the colour word in a local first, and one for each loop
    s32 colour4;
    s32 level;

    while (--arg0->unk8 != 0xFFFF) {
        arg0->unk1C[0] = vertices[triangle->unk0[0] & FUNC_80196E48_MASK_FFF];
        arg0->unk1C[1] = vertices[triangle->unk0[1] & FUNC_80196E48_MASK_FFF];
        arg0->unk1C[2] = vertices[triangle->unk0[2] & FUNC_80196E48_MASK_FFF];
        if ((arg0->unk1C[0].unk4 | arg0->unk1C[1].unk4 | arg0->unk1C[2].unk4) != 0 &&
            (arg0->unk1C[0].unk7 | arg0->unk1C[1].unk7 | arg0->unk1C[2].unk7) != 0 &&
            (arg0->unk1C[0].unk6 & arg0->unk1C[1].unk6 & arg0->unk1C[2].unk6) == 0) {
            gte_ldsxy3(*(s32 *)&arg0->unk1C[0].unk0, *(s32 *)&arg0->unk1C[1].unk0, *(s32 *)&arg0->unk1C[2].unk0);
            gte_nclip();
            gte_stopz(&arg0->unk3C);
            if (arg0->unk3C >= 0) {
                gte_ldsz3(arg0->unk1C[0].unk4, arg0->unk1C[1].unk4, arg0->unk1C[2].unk4);
                gte_avsz3();
                if ((arg0->unk1C[0].unk7 & arg0->unk1C[1].unk7 & arg0->unk1C[2].unk7) >= 0x40) {
                    poly3->tag = 7 << 24;
                    colour3 = ((triangle->unkE & FUNC_80196E48_FLAG_200) << 16) | 0x24000000;
                    *(s32 *)&poly3->r0 = arg0->unk14 | colour3;
                    *(s32 *)&poly3->x0 = *(s32 *)&arg0->unk1C[0].unk0;
                    *(s32 *)&poly3->x1 = *(s32 *)&arg0->unk1C[1].unk0;
                    *(s32 *)&poly3->x2 = *(s32 *)&arg0->unk1C[2].unk0;
                    *(s32 *)&poly3->u0 = triangle->unk8;
                    *(s32 *)&poly3->u1 = *(s32 *)&triangle->unkC;
                    *(u16 *)&poly3->u2 = triangle->unk6;
                    poly3->tpage &= ~FUNC_80196E48_FLAG_200;
                    gte_stotz(&arg0->unk44);
                    addPrim(&arg0->unk58[arg0->unk44 >> arg0->unk5C], poly3);
                    poly3++;
                } else {
                    shaded3 = (POLY_GT3 *)poly3;
                    poly3 = (POLY_FT3 *)(shaded3 + 1);
                    shaded3->tag = 9 << 24;
                    *(s32 *)&shaded3->x0 = *(s32 *)&arg0->unk1C[0].unk0;
                    *(s32 *)&shaded3->x1 = *(s32 *)&arg0->unk1C[1].unk0;
                    *(s32 *)&shaded3->x2 = *(s32 *)&arg0->unk1C[2].unk0;
                    *(s32 *)&shaded3->u0 = triangle->unk8;
                    *(s32 *)&shaded3->u1 = *(s32 *)&triangle->unkC;
                    *(u16 *)&shaded3->u2 = triangle->unk6;
                    level = arg0->unk1C[0].unk7;
                    level |= (level << 16) | (level << 8);
                    *(s32 *)&shaded3->r0 = level | 0x34000000;
                    level = arg0->unk1C[1].unk7;
                    level |= (level << 16) | (level << 8);
                    *(s32 *)&shaded3->r1 = level;
                    level = arg0->unk1C[2].unk7;
                    level |= (level << 16) | (level << 8);
                    *(s32 *)&shaded3->r2 = level;
                    shaded3->tpage &= ~FUNC_80196E48_FLAG_200;
                    gte_stotz(&arg0->unk44);
                    addPrim(&arg0->unk58[arg0->unk44 >> arg0->unk5C], shaded3);
                }
            }
        }
        triangle++;
    }
    quad = (func_80196E48_quad *)triangle;
    poly4 = (POLY_FT4 *)poly3;
    while (--arg0->unkA != 0xFFFF) {
        arg0->unk1C[0] = vertices[quad->unk0[0] & FUNC_80196E48_MASK_FFF];
        arg0->unk1C[1] = vertices[quad->unk0[1] & FUNC_80196E48_MASK_FFF];
        arg0->unk1C[2] = vertices[quad->unk0[2] & FUNC_80196E48_MASK_FFF];
        arg0->unk1C[3] = vertices[quad->unk0[3] & FUNC_80196E48_MASK_FFF];
        if ((arg0->unk1C[0].unk4 | arg0->unk1C[1].unk4 | arg0->unk1C[2].unk4 | arg0->unk1C[3].unk4) != 0 &&
            (arg0->unk1C[0].unk7 | arg0->unk1C[1].unk7 | arg0->unk1C[2].unk7 | arg0->unk1C[3].unk7) != 0 &&
            (arg0->unk1C[0].unk6 & arg0->unk1C[1].unk6 & arg0->unk1C[2].unk6 & arg0->unk1C[3].unk6) == 0) {
            gte_ldsxy3(*(s32 *)&arg0->unk1C[0].unk0, *(s32 *)&arg0->unk1C[1].unk0, *(s32 *)&arg0->unk1C[2].unk0);
            gte_nclip();
            gte_stopz(&arg0->unk3C);
            if (arg0->unk3C >= 0) {
                gte_ldsz4(arg0->unk1C[0].unk4, arg0->unk1C[1].unk4, arg0->unk1C[2].unk4, arg0->unk1C[3].unk4);
                gte_avsz4();
                if ((arg0->unk1C[0].unk7 & arg0->unk1C[1].unk7 & arg0->unk1C[2].unk7 & arg0->unk1C[3].unk7) >= 0x40) {
                    poly4->tag = 9 << 24;
                    colour4 = ((quad->unkE & FUNC_80196E48_FLAG_200) << 16) | 0x2C000000;
                    *(s32 *)&poly4->r0 = arg0->unk14 | colour4;
                    *(s32 *)&poly4->x0 = *(s32 *)&arg0->unk1C[0].unk0;
                    *(s32 *)&poly4->x1 = *(s32 *)&arg0->unk1C[1].unk0;
                    *(s32 *)&poly4->x2 = *(s32 *)&arg0->unk1C[2].unk0;
                    *(s32 *)&poly4->x3 = *(s32 *)&arg0->unk1C[3].unk0;
                    *(s32 *)&poly4->u0 = quad->unk8;
                    *(s32 *)&poly4->u1 = *(s32 *)&quad->unkC;
                    *(u16 *)&poly4->u2 = quad->unk10;
                    *(u16 *)&poly4->u3 = quad->unk12;
                    poly4->tpage &= ~FUNC_80196E48_FLAG_200;
                    gte_stotz(&arg0->unk44);
                    addPrim(&arg0->unk58[arg0->unk44 >> arg0->unk5C], poly4);
                    poly4++;
                } else {
                    shaded4 = (POLY_GT4 *)poly4;
                    poly4 = (POLY_FT4 *)(shaded4 + 1);
                    shaded4->tag = 12 << 24;
                    *(s32 *)&shaded4->x0 = *(s32 *)&arg0->unk1C[0].unk0;
                    *(s32 *)&shaded4->x1 = *(s32 *)&arg0->unk1C[1].unk0;
                    *(s32 *)&shaded4->x2 = *(s32 *)&arg0->unk1C[2].unk0;
                    *(s32 *)&shaded4->x3 = *(s32 *)&arg0->unk1C[3].unk0;
                    *(s32 *)&shaded4->u0 = quad->unk8;
                    *(s32 *)&shaded4->u1 = *(s32 *)&quad->unkC;
                    *(u16 *)&shaded4->u2 = quad->unk10;
                    *(u16 *)&shaded4->u3 = quad->unk12;
                    level = arg0->unk1C[0].unk7;
                    level |= (level << 16) | (level << 8);
                    *(s32 *)&shaded4->r0 = level | 0x3C000000;
                    level = arg0->unk1C[1].unk7;
                    level |= (level << 16) | (level << 8);
                    *(s32 *)&shaded4->r1 = level;
                    level = arg0->unk1C[2].unk7;
                    level |= (level << 16) | (level << 8);
                    *(s32 *)&shaded4->r2 = level;
                    level = arg0->unk1C[3].unk7;
                    level |= (level << 16) | (level << 8);
                    *(s32 *)&shaded4->r3 = level;
                    shaded4->tpage &= ~FUNC_80196E48_FLAG_200;
                    gte_stotz(&arg0->unk44);
                    addPrim(&arg0->unk58[arg0->unk44 >> arg0->unk5C], shaded4);
                }
            }
        }
        quad++;
    }
    return (u8 *)poly4;
}

static u8 *func_8019769C(EffectMesh *arg0, func_8019769C_arg1 *arg1, u8 *arg2) {
    u32 *part = arg0->parts;
    EffectJoint *joints = arg0->skeleton->joints;
    s32 parts = *part++;
    s32 i;
    s32 j;
    s32 count;
    s32 bit;
    MATRIX *mtx;

    for (i = 0; i < parts; i++) {
        arg1->unk54 = (s16 *)((u8 *)arg0->parts + *part++);
        bit = 1 << i;
        if (arg1->unk18 & bit) {
            arg1->unk60 = arg1->unk4;
            count = *arg1->unk54++;
            for (j = 0; j < count; j++) {
                mtx = &joints[*arg1->unk54++].mtx;
                gte_SetRotMatrix(mtx);
                gte_SetTransMatrix(mtx);
                func_8019784C(arg1);
            }
            arg1->unk54 = (s16 *)(((intrptr_t)arg1->unk54 + 3) & ~3); // round the address up to a word
            arg1->unk8 = *arg1->unk54++;
            arg1->unkA = *arg1->unk54;
            arg1->unk54 += 5;
            arg1->unk0 = arg1->unk54;
            arg2 = func_80196E48(arg1, arg2);
        }
    }
    return arg2;
}

#ifdef NON_MATCHING
void func_8019784C(func_8019769C_arg1 *arg0) {
    s16 *source = arg0->unk54;
    func_8019784C_vertex *vertex = arg0->unk60;
    s32 count = *source++;
    s32 i;
    s32 flags;
    s16 level;

    for (i = count - 1; i != -1; i--) {
        gte_func_801A459C(source);
        gte_rt();
        source += 3;
        vertex++;
        gte_stsv(vertex - 1);
    }
    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    vertex = arg0->unk60;
    for (i = count - 1; i != -1; i--) {
        gte_ldv0(vertex);
        gte_rtps();
        level = ((vertex->unk0.vy - arg0->unk4C) >> arg0->unk50) + (arg0->unk52 >> 1);
        if (level < 0) {
            level = 0;
        } else if (level > arg0->unk52) {
            level = arg0->unk52;
        }
        gte_stsxy(&arg0->unk1C[0].unk0);
        gte_stszotz((s32 *)&arg0->unk1C[0].unk4);
        if (arg0->unk1C[0].unk4 != 0) {
            flags = 0;
            if (arg0->unk1C[0].unk0.vx < arg0->unkC) {
                flags = 1;
            } else if (arg0->unk1C[0].unk0.vx >= arg0->unk10) {
                flags = 2;
            }
            if (arg0->unk1C[0].unk0.vy < arg0->unkE) {
                flags |= 4;
            } else if (arg0->unk1C[0].unk0.vy >= arg0->unk12) {
                flags |= 8;
            }
            vertex->unk6 = flags;
            vertex->unk7 = level;
            *(s32 *)&vertex->unk0 = *(s32 *)&arg0->unk1C[0].unk0;
            vertex->unk4 = arg0->unk1C[0].unk4;
        } else {
            vertex->unk4 = 0;
        }
        vertex++;
    }
    arg0->unk54 = source;
    arg0->unk60 = vertex;
}
#else
INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019784C);
#endif

#ifdef NON_MATCHING
void func_80197A68(BattleEffectSlot *arg0, s32 arg1, s16 arg2, s16 arg3, func_8019784C_vertex *arg4) {
    func_8019769C_arg1 *work = func_800B3698(sizeof(func_8019769C_arg1));
    struct EffectAttachment *attachment = &arg0->unk060;

    work->unk4C = arg1;
    work->unk50 = arg3;
    work->unk52 = arg2;
    work->unk4 = arg4;
    func_800BD1B4(attachment, &arg0->mtx);
    work->unk10 = 320;
    work->unkC = 0;
    work->unkE = 0;
    work->unk12 = 216;
    work->unk14 = arg0->unk028.word;
    work->unk5C = 0;
    work->unk18 = arg0->unk07C;
    work->unk58 = D_800FA5E8->ot;
    D_800FA5F0 = (s32)func_8019769C(attachment->mesh, work, (u8 *)D_800FA5F0);
    func_800BC420(attachment);
    func_800B36B8(sizeof(func_8019769C_arg1));
}
#else
INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80197A68);
#endif

#ifdef NON_MATCHING
void func_80197B60(BattleEffectSlot *arg0, VECTOR *arg1) {
    func_80197B60_work *work = func_800B3698(sizeof(func_80197B60_work));
    struct EffectAttachment *attachment = &arg0->unk060;
    struct EffectAttachment *other;

    D_800FA5F0 = func_800BC060(arg0, &D_800FA5E8->ot[4095], 16, D_800FA5F0);
    *(s32 *)&work->unk0.m[0][0] = *(s32 *)&arg0->mtx.m[0][0];
    *(s32 *)&work->unk0.m[0][2] = *(s32 *)&arg0->mtx.m[0][2];
    *(s32 *)&work->unk0.m[1][1] = *(s32 *)&arg0->mtx.m[1][1];
    *(s32 *)&work->unk0.m[2][0] = *(s32 *)&arg0->mtx.m[2][0];
    work->unk0.m[2][2] = arg0->mtx.m[2][2];
    work->unk0.t[0] = arg0->mtx.t[0];
    work->unk0.t[1] = arg0->mtx.t[1];
    work->unk0.t[2] = arg0->mtx.t[2];
    ScaleMatrix(&work->unk0, arg1);
    CompMatrix(&D_800F02C8, &work->unk0, &work->unk0);
    func_800BD1B4(attachment, &work->unk0);
    work->unk30.unk18 = 320;
    work->unk30.unk14 = 0;
    work->unk30.unk16 = 0;
    work->unk30.unk1A = 216;
    // D_800F085C is a byte cursor reused here as this pointer type.
    work->unk30.unk04 = (func_800BB368_out *)D_800F085C;
    work->unk30.unk1C.word = arg0->unk028.word;
    *(s32 *)&work->unk30.unk28 = 0;
    work->unk30.unk20 = arg0->unk07C;
    work->unk30.unk10 = D_800FA4FC;
    D_800FA5F0 = func_800BB1B4(attachment->mesh, &work->unk30, D_800FA5E8->ot, 4, D_800FA5F0);
    func_800BC420(attachment);
    other = arg0->unk078;
    if (other != NULL) {
        work->unk30.unk20 = -1;
        func_800BD1B4(other, &work->unk0);
        D_800FA5F0 = func_800BB1B4(other->mesh, &work->unk30, D_800FA5E8->ot, 4, D_800FA5F0);
        func_800BC420(other);
    }
    func_800B36B8(sizeof(func_80197B60_work));
}
#else
INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80197B60);
#endif

static void func_80197D30(BattleEffectSlot *arg0, SVECTOR *arg1, SVECTOR *arg2) {
    MATRIX m;
    EffectJoint *joints = arg0->unk060.mesh->skeleton->joints;

    CompMatrix(&arg0->mtx, &joints[arg1->pad].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg1);
    gte_rt();
    gte_stsv(arg2);
}

void func_80197DFC(func_80197DFC_arg0 *arg0, func_80197DFC_arg0 *arg1, s32 arg2) {
    gte_lddp(0x1000 - arg2);
    gte_ldsv(&arg0->unk0);
    gte_gpf1();
    gte_lddp(arg2);
    gte_ldsv(&arg1->unk0);
    gte_gpl1();
    gte_stsv(&D_800E3D78);
    gte_lddp(0x1000 - arg2);
    gte_ldsv(&arg0->unk6);
    gte_gpf1();
    gte_lddp(arg2);
    gte_ldsv(&arg1->unk6);
    gte_gpl1();
    gte_stsv(&D_800E3D70);
}

static void func_80197EF4(s16 arg0, s16 arg1, s16 arg2) {
    D_801A3DB4_Entry *point;
    D_801A3DB8_Entry *entry;
    s32 i;

    D_801A3DBC = 15 - arg0;
    D_801A3DBE = (1 << arg0) / 2;
    D_801A3DC0 = arg1;
    D_801A3DC2 = arg2;
    D_801A3DAC = 0;
    // The match needs both counts to go down.
    for (i = 0x200, point = D_801A3DB4 = D_801A3E14->unk4C5C.trail; i != 0; i--, point++) {
        point->unk0.pad = -1;
    }
    for (i = 0x40, entry = D_801A3DB8 = D_801A3E14->unk7C5C; i != 0; i--, entry++) {
        entry->unk0 = NULL;
    }
}

static D_801A3DB4_Entry *func_80197FA4(void) {
    D_801A3DB4_Entry *entry = D_801A3DB4;
    s32 i;

    if (entry->unk0.pad == -1) {
found:
        if (entry >= &D_801A3E14->unk4C5C.trail[0x200 - 1]) {
            D_801A3DB4 = D_801A3E14->unk4C5C.trail;
        } else {
            D_801A3DB4 = entry + 1;
        }
        return entry;
    }
    // The match needs the count to go down.
    for (i = 0x200, entry = D_801A3E14->unk4C5C.trail; i != 0; i--, entry++) {
        if (entry->unk0.pad == -1) {
            goto found;
        }
    }
    return NULL;
}

static void func_80198028(func_80198028_arg0 *arg0, func_80198028_arg0 *arg1, DVECTOR *arg2, DVECTOR *arg3) {
    s32 dx;
    s32 dy;
    s32 absY;
    s32 absX;
    s32 stepX;
    s32 stepY;
    s32 length;
    s32 push;

    if (arg0->unk0.vz < 0) {
        return;
    }
    if (arg1 != NULL) {
        if (arg1->unk0.vz < 0) {
            return;
        }
        dy = arg1->unk0.vx - arg0->unk0.vx;
        absY = dy < 0 ? -dy : dy;
        if (absY >= 128) {
            absY = 127;
        }
        dx = arg0->unk0.vy - arg1->unk0.vy;
        absX = dx < 0 ? -dx : dx;
        if (absX >= 128) {
            absX = 127;
        }
        length = D_801A3E3C[absX][absY];
        if (arg2 != NULL) {
            if (length == 0) {
                dx = arg3->vx = arg2->vx;
                dy = arg3->vy = arg2->vy;
            } else {
                stepX = (dx << 12) / length;
                stepY = (dy << 12) / length;
                dx = stepX + arg2->vx;
                dy = stepY + arg2->vy;
                arg3->vx = stepX;
                arg3->vy = stepY;
                if (dx == 0 && dy == 0) {
                    dx = stepX * 2;
                    dy = stepY * 2;
                }
                length = (dx * dx + dy * dy) >> 13;
                length = 0x4000 - length;
                dx = (dx * length) >> 13;
                dy = (dy * length) >> 13;
            }
        } else {
            if (length == 0) {
                arg0->unk0.vz = -1;
                return;
            }
            dx = (dx << 12) / length;
            dy = (dy << 12) / length;
            arg3->vx = dx;
            arg3->vy = dy;
        }
        push = arg1->unk0.pad / (arg0->unk0.vz + 0x80);
        dx = (dx * push) >> 12;
        dy = (dy * push) >> 12;
    } else {
        dx = dy = 0;
    }
    arg0->unk8.vx = arg0->unk0.vx + dx;
    arg0->unk0.vx -= dx;
    arg0->unk8.vy = arg0->unk0.vy + dy;
    arg0->unk0.vy -= dy;
}

#ifdef NON_MATCHING
void func_80198238(func_80198238_arg0 *arg0, D_801A3DB4_Entry *arg1, s32 arg2) {
    func_80198028_arg0 *point = arg0->unk30;
    func_80198028_arg0 *next;
    s16 *sine = D_801A7FB8;
    s32 step = 0x800 / arg2;
    POLY_GT4 *poly;
    s32 index;
    s32 t;
    s32 depth;
    s32 i;

    do {
        gte_ldv0(&arg1->unk0);
        gte_rtps();
        gte_stsxy(&point->unk0.vx);
        gte_stszotz((s32 *)&point->unk0.vz);
        point->unk0.pad = (arg1->unk0.pad * *sine) >> 12;
        sine += step;
        index = arg1->unk10.half[0] >> 12;
        t = arg1->unk10.half[0] & 0xFFF;
        gte_lddp(0x1000 - t);
        gte_ldcv(&arg0->unk1C[index]);
        gte_gpf1();
        gte_lddp(t);
        gte_ldcv(&arg0->unk1C[index + 1]);
        gte_gpl1();
        gte_stcv(&point->unk10);
        point++;
        arg1 = arg1->unk14;
    } while (arg1 != NULL);
    func_80198028(&arg0->unk30[0], &arg0->unk30[1], NULL, &arg0->unk4);
    // The original counts down.
    i = arg2 - 2;
    point = &arg0->unk30[1];
    while (--i != -1) {
        next = point + 1;
        func_80198028(point, next, &arg0->unk4, &arg0->unk4);
        point = next;
    }
    func_80198028(point, NULL, &arg0->unk4, NULL);
    point = arg0->unk30;
    i = arg2 - 1;
    while (--i != -1) {
        if (point[0].unk0.vz > 0 && point[1].unk0.vz > 0) {
            poly = (POLY_GT4 *)D_801A3D8C;
            D_801A3D8C = (u8 *)(poly + 1);
            *(s32 *)&poly->x0 = *(s32 *)&point[0].unk0.vx;
            *(s32 *)&poly->u0 = 0x3DD47048;
            *(s32 *)&poly->u1 = 0xB67078;
            *(u16 *)&poly->u2 = 0x7048;
            *(u16 *)&poly->u3 = 0x7078;
            *(s32 *)&poly->x1 = *(s32 *)&point[0].unk8;
            *(s32 *)&poly->x2 = *(s32 *)&point[1].unk0.vx;
            *(s32 *)&poly->x3 = *(s32 *)&point[1].unk8;
            *(s32 *)&poly->r0 = *(s32 *)&poly->r1 = *(s32 *)&point[0].unk10;
            *(s32 *)&poly->r2 = *(s32 *)&poly->r3 = *(s32 *)&point[1].unk10;
            setPolyGT4(poly);
            setSemiTrans(poly, 1);
            depth = ((point[0].unk0.vz + point[1].unk0.vz) >> 3) + arg0->unk2C;
            if (depth < 0) {
                depth = 0;
            }
            addPrim(&arg0->unk0[depth], poly);
        }
        point++;
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80198238);
#endif

#ifdef NON_MATCHING
void func_80198544(void) {
    D_801A3E14_Struct *data = D_801A3E14;
    func_80198238_arg0 *work = func_800B3698(sizeof(func_80198238_arg0));
    D_801A3DB8_Entry *entry;
    s32 i;
    s32 j;

    *(s32 *)&work->unkC[2] = 0x40F0;
    *(s32 *)&work->unkC[3] = 0x80F0F0;
    *(s32 *)&work->unkC[1] = 0x80F0F0;
    *(s32 *)&work->unkC[0] = 0;
    work->unk0 = D_800FA5E8->ot;
    work->unk2C = D_801A3DC2;
    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    entry = data->unk7C5C;
    // The original counts down.
    for (i = 0x40; i != 0; i--) {
        if (entry->unk0 != NULL && entry->unk2C >= 2) {
            if (entry->unk2E < ONE) {
                gte_lddp(entry->unk2E);
                j = 4;
                while (--j != -1) {
                    gte_ldcv(&work->unkC[j]);
                    gte_gpf1();
                    gte_stcv(&work->unk1C[j]);
                }
            } else {
                j = 4;
                while (--j != -1) {
                    *(s32 *)&work->unk1C[j] = *(s32 *)&work->unkC[j];
                }
            }
            func_80198238(work, entry->unk0, entry->unk2C);
        }
        entry++;
    }
    func_800B36B8(sizeof(func_80198238_arg0));
}
#else
INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80198544);
#endif

static s32 func_8019871C(void) {

    D_801A3DA0 = (D_801A3DA0 * 128 - D_801A3DA0 - D_801A3DA0 - D_801A3DA0 + 14) & 0x7FFF;
    return D_801A3DA0;
}

#ifdef NON_MATCHING
void func_80198748(void) {
    SVECTOR pos;
    SVECTOR unused; // The original leaves room for this on its stack.
    D_801A3DB8_Entry branch;
    D_801A3DB8_Entry *entry = D_801A3E14->unk7C5C;
    D_801A3DB4_Entry *point;
    D_801A3DB4_Entry *split;
    s32 base;
    s32 coord;
    s32 offset;
    s32 i;

    // The original counts down.
    for (i = 0x40; i != 0; i--, entry++) {
        if (entry->unk0 == NULL) {
            continue;
        }
        entry->unk2E -= 0x100;
        if (entry->unk2E <= 0) {
            D_801A3DB4 = point = entry->unk0;
            do {
                point->unk0.pad = -1;
                point = point->unk14;
            } while (point != NULL);
            entry->unk0 = NULL;
            goto release;
        }
        if (entry->unk10.pad < ONE) {
            entry->unk10.pad += entry->unk18.pad;
            entry->unk8.vx += entry->unk18.vx;
            entry->unk8.vy += entry->unk18.vy;
            entry->unk8.vz += entry->unk18.vz;
            entry->unk18.vx += (func_8019871C() >> D_801A3DBC) - D_801A3DBE;
            entry->unk18.vy += (func_8019871C() >> D_801A3DBC) - D_801A3DBE;
            entry->unk18.vz += (func_8019871C() >> D_801A3DBC) - D_801A3DBE;
            if (func_8019871C() < D_801A3DC0) {
                entry->unk8.vx += (func_8019871C() >> (D_801A3DBC - 2)) - (D_801A3DBE << 2);
                entry->unk8.vy += (func_8019871C() >> (D_801A3DBC - 2)) - (D_801A3DBE << 2);
                entry->unk8.vz += (func_8019871C() >> (D_801A3DBC - 2)) - (D_801A3DBE << 2);
            }
            if (entry->unk10.pad >= ONE) {
                entry->unk10.pad = ONE;
                pos = entry->unk10;
            } else {
                gte_lddp(ONE - entry->unk10.pad);
                gte_ldsv(&entry->unk8);
                gte_gpf1();
                gte_lddp(entry->unk10.pad);
                gte_ldsv(&entry->unk10);
                gte_gpl1();
                gte_stsv(&pos);
            }
            point = func_80197FA4();
            if (point == NULL) {
                entry->unk10.pad = ONE;
                return;
            }
            point->unk14 = NULL;
            point->unk0 = pos;
            point->unk0.pad = entry->unk8.pad;
            point->unk10.word = entry->unk28.word;
            entry->unk4->unk14 = point;
            entry->unk4 = point;
            gte_lddp(D_801A7FB8[entry->unk10.pad >> 1]);
            gte_ldsv(&entry->unk20);
            gte_gpf1();
            entry->unk2C++;
            gte_stsv(&point->unk8);
            if (entry->unk10.pad < 0xC00 && func_8019871C() < entry->unk20.pad << 13) {
                branch.unk8 = pos;
                branch.unk8.pad = entry->unk8.pad;
                base = entry->unk10.vx;
                if (func_8019871C() > 0x4000) {
                    offset = func_8019871C() & 0x1FF;
                    coord = base - 0x200;
                    coord -= offset;
                } else {
                    offset = func_8019871C() & 0x1FF;
                    coord = base + 0x200;
                    coord += offset;
                }
                branch.unk10.vx = coord;
                base = entry->unk10.vy;
                if (func_8019871C() > 0x4000) {
                    offset = func_8019871C() & 0x1FF;
                    coord = base - 0x200;
                    coord -= offset;
                } else {
                    offset = func_8019871C() & 0x1FF;
                    coord = base + 0x200;
                    coord += offset;
                }
                branch.unk10.vy = coord;
                base = entry->unk10.vz;
                if (func_8019871C() > 0x4000) {
                    offset = func_8019871C() & 0x1FF;
                    coord = base - 0x200;
                    coord -= offset;
                } else {
                    offset = func_8019871C() & 0x1FF;
                    coord = base + 0x200;
                    coord += offset;
                }
                branch.unk10.vz = coord;
                branch.unk10.pad = entry->unk10.pad;
                branch.unk18.vx = entry->unk18.vx + (func_8019871C() & 0x1FF) - 0x100;
                branch.unk18.vy = entry->unk18.vy + (func_8019871C() & 0x1FF) - 0x100;
                branch.unk18.vz = entry->unk18.vz + (func_8019871C() & 0x1FF) - 0x100;
                branch.unk18.pad = entry->unk18.pad;
                *(s32 *)&branch.unk20.vx = *(s32 *)&entry->unk20.vx;
                branch.unk20.vz = entry->unk20.vz;
                branch.unk20.pad = 0;
                branch.unk28.word = entry->unk28.word;
                branch.unk2E = entry->unk2E;
                split = func_80198DE0(&branch);
                if (split != NULL) {
                    split->unk8 = point->unk8;
                }
                entry->unk20.pad--;
            }
        }
        point = entry->unk0;
        do {
            point->unk10.half[0] += point->unk10.half[1];
            if (point->unk10.half[0] < 0) {
                point->unk10.half[0] = 0;
            }
            point->unk0.vx += point->unk8.vx;
            point->unk0.vy += point->unk8.vy;
            point->unk0.vz += point->unk8.vz;
            point = point->unk14;
        } while (point != NULL);
        while (1) {
            point = entry->unk0;
            if (point->unk10.half[0] > 0x400 || point->unk14->unk10.half[0] > 0x400) {
                break;
            }
            point->unk0.pad = -1;
            entry->unk0 = point->unk14;
            D_801A3DB4 = point;
            entry->unk2C--;
            if (entry->unk2C < 2) {
                entry->unk0 = NULL;
release:
                D_801A3DB8 = entry;
                break;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80198748);
#endif

static D_801A3DB4_Entry *func_80198DE0(D_801A3DB8_Entry *arg0) {
    D_801A3DB8_Entry *entry = D_801A3DB8;
    D_801A3DB4_Entry *point;
    s32 i;

    if (entry->unk0 == NULL) {
found:
        if (entry >= &D_801A3E14->unk7C5C[0x3F]) {
            D_801A3DB8 = D_801A3E14->unk7C5C;
        } else {
            D_801A3DB8 = entry + 1;
        }
        goto alloc;
    }
    // The match needs the count to go down.
    for (i = 0x40, entry = D_801A3E14->unk7C5C; i != 0; i--, entry++) {
        if (entry->unk0 == NULL) {
            goto found;
        }
    }
    return NULL;

alloc:
    point = func_80197FA4();
    if (point == NULL) {
        return NULL;
    }
    point->unk14 = NULL;
    *(s32 *)&point->unk0.vx = *(s32 *)&arg0->unk8.vx;
    *(s32 *)&point->unk0.vz = *(s32 *)&arg0->unk8.vz;
    *(s32 *)&point->unk8.vx = 0;
    *(s32 *)&point->unk8.vz = 0;
    point->unk10.word = arg0->unk28.word;
    entry->unk2C = 1;
    entry->unk0 = entry->unk4 = point;
    entry->unk28.word = arg0->unk28.word;
    *(s32 *)&entry->unk8.vx = *(s32 *)&arg0->unk8.vx;
    *(s32 *)&entry->unk8.vz = *(s32 *)&arg0->unk8.vz;
    *(s32 *)&entry->unk10.vx = *(s32 *)&arg0->unk10.vx;
    *(s32 *)&entry->unk10.vz = *(s32 *)&arg0->unk10.vz;
    *(s32 *)&entry->unk18.vx = *(s32 *)&arg0->unk18.vx;
    *(s32 *)&entry->unk18.vz = *(s32 *)&arg0->unk18.vz;
    *(s32 *)&entry->unk20.vx = *(s32 *)&arg0->unk20.vx;
    *(s32 *)&entry->unk20.vz = *(s32 *)&arg0->unk20.vz;
    D_801A3DAC = 2;
    entry->unk2E = arg0->unk2E;
    return point;
}

static void func_80198F54(void) {
    D_801A3DB0_Entry *entry;
    s32 i;

    // The match needs the count to go down.
    for (i = 0xA0, entry = D_801A3E14->unk4C5C.sprite; i != 0; i--, entry++) {
        entry->unkF = 0;
    }
    D_801A3DAC = 0;
    D_801A3DB0 = D_801A3E14->unk4C5C.sprite;
}

void *func_80198F94(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
    POLY_FT4 *p = arg3;
    POLY_FT4 *next;
    BattleSprite *sprite = arg0->sprites;
    s32 count = arg0->spriteCount;
    DR_TPAGE *tpage;
    s32 i;
    s32 flags;
    s32 w;
    s32 h;
    s32 uv;

    for (i = 0; i < count; i++, sprite++) {
        arg0->m.m[2][1] = 0;
        arg0->m.m[2][0] = 0;
        arg0->m.m[1][2] = 0;
        arg0->m.m[1][0] = 0;
        arg0->m.m[0][2] = 0;
        arg0->m.m[0][1] = 0;
        arg0->m.m[2][2] = ONE;
        flags = sprite->flags;
        arg0->m.m[0][0] = sprite->scaleX;
        arg0->m.m[1][0] = 0;
        arg0->m.m[0][1] = 0;
        arg0->m.m[1][1] = sprite->scaleY;
        w = sprite->w;
        h = sprite->h;
        arg0->corners[2].vx = -(w << 3);
        arg0->corners[0].vx = -(w << 3);
        arg0->corners[3].vx = w << 3;
        arg0->corners[1].vx = w << 3;
        arg0->corners[1].vy = -(h << 3);
        arg0->corners[0].vy = -(h << 3);
        arg0->corners[3].vy = h << 3;
        arg0->corners[2].vy = h << 3;
        arg0->m.t[0] = (sprite->x << 4) + (w << 3);
        arg0->m.t[1] = (sprite->y << 4) + (h << 3);
        arg0->m.t[2] = 0;
        gte_SetRotMatrix(&arg0->mtx);
        gte_ldclmv(&arg0->m.m[0][0]);
        gte_rtir();
        setlen(p, 9);
        p->r0 = sprite->shade;
        p->g0 = sprite->shade;
        p->b0 = sprite->shade;
        setcode(p, sprite->code);
        gte_stclmv(&arg0->m.m[0][0]);
        gte_ldclmv(&arg0->m.m[0][1]);
        gte_rtir();
        *(u32 *)&p->u0 = *(u32 *)&sprite->u;
        gte_stclmv(&arg0->m.m[0][1]);
        gte_ldclmv(&arg0->m.m[0][2]);
        gte_rtir();
        p->u2 = sprite->u;
        gte_stclmv(&arg0->m.m[0][2]);
        gte_SetTransMatrix(&arg0->mtx);
        gte_ldlv0(arg0->m.t);
        gte_rt();
        p->v1 = sprite->v;
        gte_stlvnl(arg0->m.t);
        gte_SetRotMatrix(&arg0->m);
        gte_SetTransMatrix(&arg0->m);
        gte_ldv3(&arg0->corners[0], &arg0->corners[1], &arg0->corners[2]);
        gte_rtpt();
        uv = sprite->u + w;
        if (uv > 0xFF) {
            uv = 0xFF;
        }
        p->u3 = uv;
        p->u1 = uv;
        gte_stflg(&arg0->gteFlag);
        if (!(arg0->gteFlag & FUNC_80198F94_GTE_FLAGS)) {
            p->tpage = flags & BATTLE_SPRITE_TPAGE_MASK;
            gte_stsxy3(&p->x0, &p->x1, &p->x2);
            gte_ldv0(&arg0->corners[3]);
            gte_rtps();
            uv = sprite->v + h;
            if (uv > 0xFF) {
                uv = 0xFF;
            }
            p->v3 = uv;
            p->v2 = uv;
            gte_stsxy(&p->x3);
            if (arg0->flags & BATTLE_SPRITE_FLAG_ADDITIVE) {
                next = p + 1;
                setlen(next, 1);
                tpage = (DR_TPAGE *)next;
                next = (POLY_FT4 *)(tpage + 1);
                tpage->code[0] = _get_mode(0, 1, getTPage(0, 1, 0, 0));
                addPrim(&arg1[arg2], tpage);
                addPrim(&arg1[arg2], p);
                p = next;
            } else {
                addPrim(&arg1[arg2], p);
                p++;
            }
        }
    }
    return p;
}

#ifdef NON_MATCHING
void func_8019940C(s32 arg0, s32 arg1, MATRIX *arg2) {
    func_8019940C_entry *entry = &D_801A3E14->unk994[arg0 & 0xFF];
    s32 *word = (s32 *)arg2;
    s32 x;
    s32 y;
    s32 i;

    // The original counts down.
    for (i = 5; i != 0; i--) {
        *word++ = 0;
    }
    x = (entry->unk2 * (u8)arg1) >> 7;
    y = (entry->unk0 * (u8)arg1) >> 7;
    arg2->m[2][2] = (u8)arg1 << 5;
    arg2->m[1][1] = arg2->m[0][0] = x;
    arg2->m[1][0] = -y;
    arg2->m[0][1] = y;
}
#else
INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019940C);
#endif

static void func_80199488(void) {
    BattleSpritePrim *work = func_800B3698(sizeof(BattleSpritePrim));
    D_801A3DB0_Entry *entry;
    func_80199488_anim *anim;
    s32 *word;
    s32 offset;
    s32 frame;
    s32 i;
    s32 j;

    work->corners[0].vz = work->corners[1].vz = work->corners[2].vz = work->corners[3].vz = 0;
    entry = D_801A3E14->unk4C5C.sprite;
    // The match needs both counts to go down.
    for (i = 0xA0; i != 0; entry++, i--) {
        if (entry->unkF != 0) {
            gte_SetRotMatrix(&D_800F02C8);
            gte_SetTransMatrix(&D_800F02C8);
            gte_ldv0(&entry->unk4);
            gte_rt();
            gte_stlvnl(work->mtx.t);
            if (entry->unkA == 0) {
                word = (s32 *)&work->mtx;
                for (j = 5; j != 0; j--) {
                    *word++ = 0;
                }
                work->mtx.m[0][0] = work->mtx.m[1][1] = work->mtx.m[2][2] = entry->unkB << 5;
            } else {
                func_8019940C(entry->unkA, entry->unkB, &work->mtx);
            }
            anim = (func_80199488_anim *)entry->unk0;
            work->anim = (BattleSpriteAnim *)anim;
            frame = (entry->unkF - 1) % anim->unk8 + 1;
            // The match needs a byte offset added to the address as a number.
            offset = (anim->unk8 - frame) * sizeof(s16);
            work->sprites = (BattleSprite *)((u8 *)anim + ((func_80199488_anim *)((intrptr_t)anim + offset))->unkA[0]);
            work->spriteCount = *(s32 *)work->sprites;
            if (work->spriteCount < 0) {
                work->spriteCount &= 0x7FFFFFFF;
                work->flags |= BATTLE_SPRITE_FLAG_ADDITIVE;
            }
            work->sprites = (BattleSprite *)((s32 *)work->sprites + 1);
            D_801A3D8C = func_80198F94(work, D_800FA5E8->ot, 2, D_801A3D8C);
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
}

static D_801A3DB0_Entry *func_80199684(void) {
    D_801A3DB0_Entry *entry = D_801A3DB0;
    s32 i;

    if (entry->unkF == 0) {
found:
        if (entry >= &D_801A3E14->unk4C5C.sprite[0xA0 - 1]) {
            D_801A3DB0 = D_801A3E14->unk4C5C.sprite;
        } else {
            D_801A3DB0 = entry + 1;
        }
        D_801A3DAC = 3;
        return entry;
    }
    // The match needs the count to go down.
    for (i = 0xA0, entry = D_801A3E14->unk4C5C.sprite; i != 0; i--, entry++) {
        if (entry->unkF == 0) {
            goto found;
        }
    }
    return NULL;
}

#ifdef NON_MATCHING
void func_80199710(s32 arg0, s32 arg1, s32 arg2) {
    D_801A3DB0_Entry *entry;
    s32 i;

    // The original counts down.
    for (i = arg0 - 1; i != -1; i--) {
        entry = func_80199684();
        if (entry == NULL) {
            return;
        }
        entry->unk0 = &D_8019E740;
        entry->unkF = (rand() & 7) + 20;
        entry->unkB = (rand() & 0xF) + 0x40;
        entry->unk4 = (rand() & 0x1FFF) - 0x1000;
        rand();
        entry->unkD = rsin(entry->unk4 >> 4);
        entry->unkA = -entry->unk4 >> 7;
        entry->unk6 = arg1 - entry->unkD;
        entry->unk8 = D_801A3D90 + 0x1000;
        entry->unkC = -(entry->unk4 / ((entry->unkF + 1) * 4));
        if (arg2 != 0) {
            entry->unkD = -(entry->unkD / ((entry->unkF + 1) * 4));
        } else {
            entry->unkD = 0x10;
        }
        entry->unkE = -(0x1000 / (entry->unkF * 4));
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80199710);
#endif

static void func_80199880(void) {
    D_801A3DB0_Entry *entry = D_801A3E14->unk4C5C.sprite;
    s32 i;

    // The match needs the count to go down.
    for (i = 0xA0; i != 0; i--, entry++) {
        if (entry->unkF != 0) {
            entry->unkF--;
            entry->unk4 += entry->unkC << 2;
            entry->unk6 += entry->unkD << 2;
            entry->unk8 += entry->unkE << 2;
            entry->unkB -= 2;
        }
    }
}

static void func_8019990C(void) {
    D_801A3DB0_Entry *entry = D_801A3E14->unk4C5C.sprite;
    s32 i;

    // The match needs the count to go down.
    for (i = 0xA0; i != 0; i--, entry++) {
        if (entry->unkF != 0) {
            entry->unkF--;
            entry->unk4 += entry->unkC << 2;
            entry->unk6 += entry->unkD << 2;
            entry->unk8 += entry->unkE << 2;
        }
    }
}

static void func_8019998C(void) {
    D_801A3DB0_Entry *entry = D_801A3E14->unk4C5C.sprite;
    s32 i;

    // The match needs the count to go down.
    for (i = 0xA0; i != 0; i--, entry++) {
        if (entry->unkF != 0) {
            entry->unkF--;
            entry->unk4 += entry->unkC << 2;
            entry->unk6 += entry->unkD << 2;
            entry->unk8 += entry->unkE << 2;
            entry->unkD -= 3;
            entry->unkB -= 2;
        }
    }
}

static void func_80199A24(EffectMesh *arg0, func_80199A24_arg1 *arg1) {
    u32 *part = arg0->parts;
    EffectJoint *joints = arg0->skeleton->joints;
    s32 parts = *part++;
    D_801A3DB0_Entry *entry;
    MATRIX *mtx;
    s16 *stream;
    s32 groups;
    s32 count;
    s32 step;
    s32 i;
    s32 j;

    for (i = 0; i < parts; i++) {
        stream = (s16 *)((u8 *)arg0->parts + *part++);
        if (arg1->unk4 & (1 << i)) {
            groups = *stream++;
            for (j = 0; j < groups; j++) {
                mtx = &joints[*stream++].mtx;
                gte_SetRotMatrix(mtx);
                gte_SetTransMatrix(mtx);
                count = *stream++;
                while (--count != -1) {
                    if ((arg1->unk8 & 7) == 0) {
                        entry = arg1->unk1C++;
                        gte_func_801A459C(stream);
                        gte_rt();
                        stream += 3;
                        gte_stsv(&entry->unk4);
                        step = arg1->unk8 >> 2;
                        entry->unk0 = &D_8019E740;
                        entry->unkA = (step & 0x1F) - 0x10;
                        entry->unkB = 0x40 - (step & 0xF);
                        entry->unkF = step % 3 + 0x40;
                        entry->unkC = (entry->unk4 - arg1->unkC.vx) >> 4;
                        entry->unkD = (entry->unk6 - arg1->unkC.vy) >> 4;
                        entry->unkE = (entry->unk8 - arg1->unkC.vz) >> 4;
                        if (arg1->unk1C >= arg1->unk20) {
                            return;
                        }
                    } else {
                        stream += 3;
                    }
                    arg1->unk8++;
                }
            }
        }
    }
}

#ifdef NON_MATCHING
void func_80199C9C(BattleEffectSlot *arg0) {
    func_80199A24_arg1 *work = func_800B3698(sizeof(func_80199A24_arg1));
    struct EffectAttachment *attachment = &arg0->unk060;

    work->unk8 = 0;
    work->unk1C = D_801A3E14->unk4C5C.sprite;
    work->unk20 = &D_801A3E14->unk4C5C.sprite[0xA0];
    work->unkC.vx = arg0->mtx.t[0];
    work->unkC.vy = arg0->mtx.t[1] - 0x200;
    work->unkC.vz = arg0->mtx.t[2];
    func_800BD1B4(attachment, &arg0->mtx);
    work->unk4 = arg0->unk07C;
    func_80199A24(attachment->mesh, work);
    func_800BC420(attachment);
    func_800B36B8(sizeof(func_80199A24_arg1));
    D_801A3DAC = 3;
}
#else
INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80199C9C);
#endif

static void func_80199D58(func_80199D58_arg0 *arg0, func_80199D58_arg0 *arg1, s32 arg2, SVECTOR *arg3) {
    SVECTOR *a = arg0->unk8;
    SVECTOR *b = arg1->unk8;
    s32 n;

    gte_lddp(arg2);
    n = arg0->unk4;
    // An ascending loop doesn't match.
    while (--n != -1) {
        gte_func_801A0370_ld(b, a);
        gte_gpf1();
        a++;
        b++;
        gte_func_801A0370_st(arg3);
    }
}

static void func_80199E10(func_80199E10_arg0 *arg0) {
    func_80199E10_prim *from;
    func_80199E10_prim *to;
    func_80199E10_prim *out;
    s32 count;
    s32 i;

    count = *arg0->unk8++ = *arg0->unk0++;
    to = (func_80199E10_prim *)++arg0->unk4;
    from = (func_80199E10_prim *)arg0->unk0;
    i = count;
    out = (func_80199E10_prim *)arg0->unk8;
    // The match needs the count to go down.
    while (--i != -1) {
        out->unk4 = from->unk4;
        out->unk8 = from->unk8;
        gte_lddp(arg0->unkC);
        gte_ldcv(&from->unk0);
        gte_gpf1();
        gte_lddp(arg0->unk10);
        gte_ldcv(&to->unk0);
        gte_gpl1();
        gte_stcv(&out->unk0);
        out->unk0.cd = from->unk0.cd;
        from++;
        to++;
        out++;
    }
    arg0->unk0 = (s32 *)from;
    arg0->unk4 = (s32 *)to;
    arg0->unk8 = (s32 *)out;
}

static void func_80199F24(func_80199E10_arg0 *arg0) {
    func_80199E10_prim *from;
    func_80199E10_prim *to;
    func_80199E10_prim *out;
    s32 count;
    s32 i;

    count = *arg0->unk8++ = *arg0->unk0++;
    to = (func_80199E10_prim *)++arg0->unk4;
    from = (func_80199E10_prim *)arg0->unk0;
    i = count;
    out = (func_80199E10_prim *)arg0->unk8;
    // The match needs the count to go down.
    while (--i != -1) {
        out->unk4 = from->unk4;
        out->unk8 = from->unk8;
        gte_lddp(arg0->unkC);
        gte_ldcv(&from->unk0);
        gte_gpf1();
        gte_lddp(arg0->unk10);
        gte_ldcv(&to->unk0);
        gte_gpl1();
        gte_stcv(&out->unk0);
        out->unk0.cd = from->unk0.cd;
        from++;
        to++;
        out++;
    }
    arg0->unk0 = (s32 *)from;
    arg0->unk4 = (s32 *)to;
    arg0->unk8 = (s32 *)out;
}

static void func_8019A038(func_80199E10_arg0 *arg0) {
    func_8019A038_prim *from;
    func_8019A038_prim *to;
    func_8019A038_prim *out;
    s32 count;
    s32 i;

    count = *arg0->unk8++ = *arg0->unk0++;
    to = (func_8019A038_prim *)++arg0->unk4;
    from = (func_8019A038_prim *)arg0->unk0;
    i = count;
    out = (func_8019A038_prim *)arg0->unk8;
    // The match needs the count to go down.
    while (--i != -1) {
        out->unk4 = from->unk4;
        out->unk8 = from->unk8;
        gte_lddp(arg0->unkC);
        gte_ldcv(&from->unk0);
        gte_gpf1();
        gte_lddp(arg0->unk10);
        gte_ldcv(&to->unk0);
        gte_gpl1();
        gte_stcv(&out->unk0);
        gte_lddp(arg0->unkC);
        gte_ldcv(&from->unkC);
        gte_gpf1();
        gte_lddp(arg0->unk10);
        gte_ldcv(&to->unkC);
        gte_gpl1();
        gte_stcv(&out->unkC);
        gte_lddp(arg0->unkC);
        gte_ldcv(&from->unk10);
        gte_gpf1();
        gte_lddp(arg0->unk10);
        gte_ldcv(&to->unk10);
        gte_gpl1();
        gte_stcv(&out->unk10);
        out->unk0.cd = from->unk0.cd;
        from++;
        to++;
        out++;
    }
    arg0->unk0 = (s32 *)from;
    arg0->unk4 = (s32 *)to;
    arg0->unk8 = (s32 *)out;
}

static void func_8019A254(func_80199E10_arg0 *arg0) {
    func_8019A254_prim *from;
    func_8019A254_prim *to;
    func_8019A254_prim *out;
    s32 count;
    s32 i;

    count = *arg0->unk8++ = *arg0->unk0++;
    to = (func_8019A254_prim *)++arg0->unk4;
    from = (func_8019A254_prim *)arg0->unk0;
    i = count;
    out = (func_8019A254_prim *)arg0->unk8;
    // The match needs the count to go down.
    while (--i != -1) {
        out->unk4 = from->unk4;
        out->unk8 = from->unk8;
        gte_lddp(arg0->unkC);
        gte_ldcv(&from->unk0);
        gte_gpf1();
        gte_lddp(arg0->unk10);
        gte_ldcv(&to->unk0);
        gte_gpl1();
        gte_stcv(&out->unk0);
        gte_lddp(arg0->unkC);
        gte_ldcv(&from->unkC);
        gte_gpf1();
        gte_lddp(arg0->unk10);
        gte_ldcv(&to->unkC);
        gte_gpl1();
        gte_stcv(&out->unkC);
        gte_lddp(arg0->unkC);
        gte_ldcv(&from->unk10);
        gte_gpf1();
        gte_lddp(arg0->unk10);
        gte_ldcv(&to->unk10);
        gte_gpl1();
        gte_stcv(&out->unk10);
        gte_lddp(arg0->unkC);
        gte_ldcv(&from->unk14);
        gte_gpf1();
        gte_lddp(arg0->unk10);
        gte_ldcv(&to->unk14);
        gte_gpl1();
        gte_stcv(&out->unk14);
        out->unk0.cd = from->unk0.cd;
        from++;
        to++;
        out++;
    }
    arg0->unk0 = (s32 *)from;
    arg0->unk4 = (s32 *)to;
    arg0->unk8 = (s32 *)out;
}

static void func_8019A4F4(s32 *arg0, s32 *arg1, s32 arg2, s32 *arg3) {
    func_80199E10_arg0 *work = func_800B3698(sizeof(func_80199E10_arg0));

    work->unkC = ONE - arg2;
    work->unk10 = arg2;
    work->unk0 = (s32 *)((u8 *)arg0 + arg0[0]); // arg0[0] and arg1[0] are offsets in bytes
    work->unk4 = (s32 *)((u8 *)arg1 + arg1[0]);
    *arg3++ = 8;
    *arg3++ = arg0[1];
    work->unk8 = arg3;
    if (*work->unk0 != 0) {
        func_80199E10(work);
    } else {
        work->unk0++;
        work->unk4++;
        *work->unk8++ = 0;
    }
    if (*work->unk0 != 0) {
        func_80199F24(work);
    } else {
        work->unk0++;
        work->unk4++;
        *work->unk8++ = 0;
    }
    work->unk0 += 2;
    work->unk4 += 2;
    work->unk8 += 2;
    if (*work->unk0 != 0) {
        func_8019A038(work);
    } else {
        work->unk0++;
        work->unk4++;
        *work->unk8++ = 0;
    }
    if (*work->unk0 != 0) {
        func_8019A254(work);
    } else {
        work->unk0++;
        work->unk4++;
        *work->unk8++ = 0;
    }
    func_800B36B8(sizeof(func_80199E10_arg0));
}

#ifdef NON_MATCHING
void func_8019A6E0(s16 arg0, s16 arg1, s16 arg2, s32 *arg3, u8 **arg4, s32 arg5, s32 arg6, u8 **arg7, s32 arg8,
                          s32 arg9) {
    func_8019A6E0_work *work;
    s32 frame;
    s32 frame2;

    frame = arg6 * arg5;
    func_80199D58((func_80199D58_arg0 *)arg4[frame >> 12], (func_80199D58_arg0 *)arg4[(frame >> 12) + 1], frame & 0xFFF,
                  D_801A3E14->unkD94);
    frame2 = arg9 * arg8;
    func_8019A4F4((s32 *)arg7[frame2 >> 12], (s32 *)arg7[(frame2 >> 12) + 1], frame2 & 0xFFF, arg3);
    work = func_800B3698(sizeof(func_8019A6E0_work));
    work->unk0.m[0][0] = work->unk0.m[1][1] = work->unk0.m[2][2] = ONE;
    work->unk0.m[0][1] = work->unk0.m[0][2] = work->unk0.m[1][0] = work->unk0.m[1][2] = work->unk0.m[2][0] =
        work->unk0.m[2][1] = 0;
    work->unk0.t[0] = arg0;
    work->unk0.t[1] = arg1;
    work->unk0.t[2] = arg2;
    CompMatrix(&D_800F02C8, &work->unk0, &work->unk0);
    SetRotMatrix(&work->unk0);
    SetTransMatrix(&work->unk0);
    *(s32 *)&work->unk20.unk20 = 0;
    work->unk20.unk0 = arg3;
    work->unk20.unk1C = EFFECT_EMIT_VERTS_SET;
    work->unk20.unk18 = 0;
    work->unk20.unk4 = (u32 *)D_801A3E14->unkD94;
    D_801A3D8C = (u8 *)func_801A4FD4(&work->unk20, D_800FA5E8->ot, 2, (EffectTri *)D_801A3D8C);
    func_800B36B8(sizeof(func_8019A6E0_work));
}
#else
INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019A6E0);
#endif

static void func_8019A880(s16 arg0, s16 arg1, s16 arg2, s32 *arg3) {
    func_8019A6E0_work *work = func_800B3698(sizeof(func_8019A6E0_work));

    work->unk0.m[0][0] = work->unk0.m[1][1] = work->unk0.m[2][2] = ONE;
    work->unk0.m[0][1] = work->unk0.m[0][2] = work->unk0.m[1][0] = work->unk0.m[1][2] = work->unk0.m[2][0] =
        work->unk0.m[2][1] = 0;
    work->unk0.t[0] = arg0;
    work->unk0.t[1] = arg1;
    work->unk0.t[2] = arg2;
    CompMatrix(&D_800F02C8, &work->unk0, &work->unk0);
    SetRotMatrix(&work->unk0);
    SetTransMatrix(&work->unk0);
    work->unk20.unk0 = arg3;
    work->unk20.unk1C = 0;
    *(s32 *)&work->unk20.unk20 = 0;
    work->unk20.unk18 = 0;
    D_801A3D8C = (u8 *)func_801A4FD4(&work->unk20, D_800FA5E8->ot, 2, (EffectTri *)D_801A3D8C);
    func_800B36B8(sizeof(func_8019A6E0_work));
}

static void func_8019A988(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_8019A6E0_work *work = func_800B3698(sizeof(func_8019A6E0_work));

    effectMatrixSetRotX(0, &work->unk0);
    work->unk0.t[0] = arg0;
    work->unk0.t[1] = arg1;
    work->unk0.t[2] = arg2;
    CompMatrix(&D_800F02C8, &work->unk0, &work->unk0);
    SetRotMatrix(&work->unk0);
    SetTransMatrix(&work->unk0);
    *(s32 *)&work->unk20.unk20 = 0;
    work->unk20.unk1C = 0;
    work->unk20.unk18 = 0;
    work->unk20.unk0 = (s32 *)D_801A3E14->unk397CC;
    D_800FA5F0 = (s32)func_801A4FD4(&work->unk20, D_800FA5E8->ot, 2, (EffectTri *)D_800FA5F0);
    work->unk20.unk24.x = work->unk20.unk24.y = 0;
    work->unk20.unk24.w = work->unk20.unk24.h = 256;
    work->unk20.unk0 = (s32 *)D_801A3E14->unk3505C;
    work->unk20.unk2C.y = 128;
    work->unk20.unk2C.h = 128;
    work->unk20.unk22 = arg3 & 0x7F;
    work->unk20.unk2C.x = 0;
    work->unk20.unk1C = EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    work->unk20.unk2C.w = 256;
    work->unk20.unk18 = -0x80;
    D_800FA5F0 = (s32)func_801A4FD4(&work->unk20, D_800FA5E8->ot, 2, (EffectTri *)D_800FA5F0);
    work->unk20.unk18 = -0x80;
    work->unk20.unk0 = (s32 *)D_801A3E14->unk35F7C;
    D_800FA5F0 = (s32)func_801A4FD4(&work->unk20, D_800FA5E8->ot, 2, (EffectTri *)D_800FA5F0);
    func_800B36B8(sizeof(func_8019A6E0_work));
}

s32 func_8019AB20(D_801A3D4C_Node *arg0) {
    func_801956E4_arg2 req;
    s32 more;

    req.unk0 = arg0->unkC;
    req.unk1C = (u8 *)&D_8019DEF0;
    req.unk2C = D_801A3E14->unkD94;
    req.unk8.pad = 0;
    req.unk20 = (u8 *)&D_8019DEF4;
    req.unk24 = arg0->unkC.pad;
    req.unk28 = 0;
    req.unk18 = (EffectTri *)D_800FA5F0;
    more = func_801961E4(arg0->unk18, func_801956E4, (EffectDrawRequest *)&req);
    D_800FA5F0 = (s32)req.unk18;
    if (more == 0) {
        return 2;
    }
    if (D_8019DF38 != 0) {
        return 0;
    }
    arg0->unkC.vy += 0x18;
    return 0;
}

#ifdef NON_MATCHING
s32 func_8019ABFC(D_801A3D4C_Node *arg0) {
    func_801956E4_arg2 req;
    s32 more;

    req.unk0 = arg0->unkC;
    req.unk8.pad = 1;
    req.unk1C = (u8 *)&D_8019DEF0;
    req.unk20 = (u8 *)&D_8019DEF0;
    req.unk2C = D_801A3E14->unkD94;
    req.unk8.vx = req.unk8.vy = req.unk8.vz = arg0->unk14;
    req.unk28 = 0;
    req.unk18 = (EffectTri *)D_800FA5F0;
    req.unk24 = arg0->unkC.pad;
    more = func_801961E4(arg0->unk18, func_801956E4, (EffectDrawRequest *)&req);
    D_800FA5F0 = (s32)req.unk18;
    if (more == 0) {
        return 2;
    }
    if (D_8019DF38 != 0) { // The original tests this too.
        return 0;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019ABFC);
#endif

static void func_8019ACBC(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u8 *arg4) {
    D_801A3D4C_Node *node = func_800B2A84(&D_801A3D4C, func_8019AB20);

    if (node != NULL) {
        node->unkC.vx = arg0;
        node->unkC.vy = arg1;
        node->unkC.vz = arg2;
        node->unkC.pad = arg3;
        func_80195D88((EffectPoseModel *)arg4, node->unk18, 0xD0);
    }
}

#ifdef NON_MATCHING
void func_8019AD3C(BattleEffectSlot *arg0, s16 *arg1) {
    func_8019AD3C_work *work;
    EffectJoint *joints;
    EffectMesh *mesh;
    u32 *part;
    s16 *stream;
    SVECTOR out;
    s32 parts;
    s32 groups;
    s32 count;
    s32 i;
    s32 j;

    func_800BD1B4(&arg0->unk060, &arg0->mtx);
    work = func_800B3698(sizeof(func_8019AD3C_work));
    work->unk4 = -0x10000;
    work->unk0 = 0x10000;
    work->unk14 = arg0->unk07C;
    joints = arg0->unk060.mesh->skeleton->joints;
    work->unk8 = 0;
    work->unkC = ONE;
    mesh = arg0->unk060.mesh;
    part = mesh->parts;
    parts = *part++;
    for (i = 0; i < parts; i++) {
        stream = (s16 *)((u8 *)mesh->parts + *part++);
        if (work->unk14 & (1 << i)) {
            groups = *stream++;
            for (j = 0; j < groups; j++) {
                MATRIX *mtx = &joints[*stream++].mtx;

                gte_SetRotMatrix(mtx);
                gte_SetTransMatrix(mtx);
                count = *stream++;
                while (--count != -1) {
                    gte_func_801A459C(stream);
                    gte_rtps();
                    stream += 3;
                    // The original stores only the second half, for which the SDK has no macro.
                    gte_stsv(&out);
                    work->unk10 = out.vy;
                    if (work->unk10 < work->unk0) {
                        work->unk0 = work->unk10;
                    }
                    if (work->unk10 > work->unk4) {
                        work->unk4 = work->unk10;
                    }
                }
            }
        }
    }
    arg1[0] = work->unk4;
    arg1[1] = work->unk0;
    func_800B36B8(sizeof(func_8019AD3C_work));
    func_800BC420(&arg0->unk060);
}
#else
INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019AD3C);
#endif

POLY_F4 *func_8019AF60(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
    arg4->x1 = arg4->x3 = 320;
    arg4->y2 = arg4->y3 = 216;
    setPolyF4(arg4);
    setSemiTrans(arg4, 1);
    arg4->y0 = arg4->y1 = arg4->x2 = arg4->x0 = 0;
    arg4->r0 = arg0 * arg3 >> 12;
    arg4->g0 = arg1 * arg3 >> 12;
    arg4->b0 = arg2 * arg3 >> 12;
    addPrim(&D_800FA5E8->frontOT[3], arg4);
    return arg4 + 1;
}

static POLY_F4 *func_8019B01C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, POLY_F4 *arg6) {
    s32 last;

    if (arg0 >= arg4) {
        last = arg4 - 1;
        return func_8019AF60(arg1, arg2, arg3, ONE - ((arg0 - last) << 12) / arg5, arg6);
    }
    return func_8019AF60(arg1, arg2, arg3, ((arg0 + 1) << 12) / arg4, arg6);
}

#ifdef NON_MATCHING
s32 func_8019B0A4(D_801A3D5C_Node *arg0) {
    func_801956E4_arg2 req;
    func_8019B0A4_work *work;
    func_8019A6E0_work *work2;
    func_8019B0A4_target *target;
    BattleEffectSlot *slot;
    D_801A3D4C_Node *node;
    D_801A3DB0_Entry *sprite;
    D_801A3DB8_Entry trail;
    SVECTOR pos;
    VECTOR scale;
    u8 *model;
    s32 frame;
    s32 frame2;
    s32 angle;
    s32 radius;
    s32 height;
    s32 side;
    s32 size;
    s32 speed;
    s32 sway;
    s32 t;
    s32 x;
    s32 z;
    s32 i;

    frame = arg0->unkC - 1;
    if (frame >= 0 && frame < 0x211) {
        if (frame < 8) {
            D_801A3DA4 = (frame << 9) + 0x100;
        } else if (frame >= 0x209) {
            D_801A3DA4 = ((0x210 - frame) << 9) + 0x100;
        } else {
            D_801A3DA4 = ONE;
            req.unk1C = D_8019DEF8;
            req.unk20 = D_8019DF00;
            req.unk24 = 0x200;
            req.unk0.vx = req.unk0.vy = 0;
            req.unk8.pad = 0;
            req.unk0.vz = D_801A3D9C;
            req.unk2C = D_801A3E14->unkD94;
            if (frame < 0x10) {
                req.unk28 = ((0x10 - frame) << 9) + 0x100;
            } else if (frame >= 0x201) {
                req.unk28 = ((frame - 0x201) << 9) + 0x100;
            } else {
                req.unk28 = 0;
            }
            req.unk18 = (EffectTri *)D_800FA5F0;
            func_801961E4(arg0->unk264, func_801956E4, (EffectDrawRequest *)&req);
            D_800FA5F0 = (s32)req.unk18;
        }
    }
    frame = arg0->unkC - 0x1F;
    if (frame >= 0 && frame < 60) {
        work2 = func_800B3698(sizeof(func_8019A6E0_work));
        work2->unk0.m[0][1] = work2->unk0.m[0][2] = work2->unk0.m[1][0] = 0;
        work2->unk0.m[1][2] = work2->unk0.m[2][0] = work2->unk0.m[2][1] = 0;
        work2->unk0.t[0] = 0;
        work2->unk0.m[0][0] = work2->unk0.m[1][1] = work2->unk0.m[2][2] = (frame << 12) / 60 + 0x22;
        work2->unk0.t[1] = frame >= 30 ? -0x2000 : -0x4000;
        work2->unk0.t[2] = D_801A3D90;
        CompMatrix(&D_800F02C8, &work2->unk0, &work2->unk0);
        SetRotMatrix(&work2->unk0);
        SetTransMatrix(&work2->unk0);
        *(s32 *)&work2->unk20.unk20 = 0;
        work2->unk20.unk0 = D_8019EB0C;
        work2->unk20.unk1C = 0;
        work2->unk20.unk18 = 0;
        D_801A3D8C = (u8 *)func_801A4FD4(&work2->unk20, D_800FA5E8->ot, 2, (EffectTri *)D_801A3D8C);
        func_800B36B8(sizeof(func_8019A6E0_work));
    }
    frame = arg0->unkC - 0x5B;
    if (frame >= 0 && frame < 12) {
        t = (frame << 12) / 12;
        if (frame == 0) {
            arg0->unk14[0] = arg0->unk14[2] = arg0->unk54[0] = arg0->unk54[2] = D_801A3E14->unk3505C;
            arg0->unk14[1] = arg0->unk54[1] = D_801A3E14->unk3704C;
        }
        func_8019A6E0(0, -0x2000, D_801A3D98, (s32 *)D_801A3E14->unk4C244, arg0->unk14, 2, t, arg0->unk54, 2, t);
    }
    frame = arg0->unkC - 0x67;
    if (frame >= 0 && frame < 100) {
        if (frame == 0 && D_8019DF38 == 0) {
            func_800B2A00(&D_801A3D4C, D_801A3E14->unk3505C, 0xE8, 16);
            func_8019ACBC(-500, -0x212C, D_801A3D98, -0x80, D_801A3E14->unk4AFAC);
            func_8019ACBC(-200, -0x212C, D_801A3D98, -0x80, D_801A3E14->unk4BBC4);
            func_8019ACBC(0, -0x212C, D_801A3D98, -0x80, D_801A3E14->unk4B558);
            func_8019ACBC(200, -0x212C, D_801A3D98, -0x80, D_801A3E14->unk4BBC4);
            func_8019ACBC(500, -0x212C, D_801A3D98, -0x80, D_801A3E14->unk4AFAC);
            arg0->unk14[0] = D_801A3E14->unk3903C;
            arg0->unk14[1] = D_801A3E14->unk3B02C;
            arg0->unk14[2] = D_801A3E14->unk3D01C;
            arg0->unk14[3] = D_801A3E14->unk3F00C;
            arg0->unk14[4] = D_801A3E14->unk40FFC;
            arg0->unk14[5] = D_801A3E14->unk42FEC;
            arg0->unk14[6] = D_801A3E14->unk44FDC;
            arg0->unk14[7] = D_801A3E14->unk46FCC;
            arg0->unk14[8] = D_801A3E14->unk48FBC;
        }
        func_8019A880(0, -0x2000, D_801A3D98, (s32 *)arg0->unk14[frame < 70 ? frame % 9 : 0]);
    }
    frame = arg0->unkC - 0xAD;
    if (frame >= 0 && frame < 30) {
        if (frame == 0) {
            func_80196CC0(&arg0->unk10C, 1);
        } else if (frame == 28) {
            func_80196CC0(&arg0->unk10C, 2);
        }
    }
    if (arg0->unkC == 0xCB && D_8019DF38 == 0) {
        arg0->unk10C.mtx.t[1] = -0x1880;
    }
    frame = arg0->unkC - 0xEE;
    if (frame >= 0 && frame < 60) {
        if (frame == 0 && D_8019DF38 == 0) {
            func_80196CC0(&arg0->unk10C, 3);
            arg0->unk14[0] = D_801A3E14->unk3505C;
            arg0->unk14[1] = D_801A3E14->unk3704C;
            arg0->unk14[2] = D_801A3E14->unk3903C;
            arg0->unk14[3] = D_801A3E14->unk3B02C;
            arg0->unk14[4] = D_801A3E14->unk3D01C;
            arg0->unk14[5] = D_801A3E14->unk3F00C;
            arg0->unk14[6] = D_801A3E14->unk40FFC;
            arg0->unk14[7] = D_801A3E14->unk42FEC;
            arg0->unk14[8] = D_801A3E14->unk44FDC;
            arg0->unk14[9] = D_801A3E14->unk46FCC;
            arg0->unk14[10] = D_801A3E14->unk48FBC;
            arg0->unk14[11] = D_801A3E14->unk4AFAC;
            arg0->unk14[12] = D_801A3E14->unk4CF9C;
        } else if (frame == 8 && D_8019DF38 == 0) {
            func_80196CC0(&arg0->unk10C, 4);
        }
        func_8019A880(90, -0x2258, D_801A3D98 - 160, (s32 *)arg0->unk14[frame % 13]);
    }
    frame = arg0->unkC - 0x10C;
    if (frame >= 0 && frame < 30 && D_8019DF38 == 0) {
        arg0->unk10C.mtx.t[1] -= 10;
    }
    if (frame >= 0 && frame < 60) {
        if (frame == 0) {
            func_80195D88((EffectPoseModel *)D_801A3E14->unk51D40, arg0->unk7AC, sizeof(arg0->unk7AC));
        }
        req.unk0.vx = 90;
        req.unk0.vy = -0x2384;
        req.unk0.vz = D_801A3D98 - 160;
        req.unk1C = (u8 *)&D_8019DEF0;
        req.unk20 = (u8 *)&D_8019DEF0;
        req.unk24 = -0x40;
        req.unk8.pad = 0;
        req.unk28 = 0;
        req.unk2C = D_801A3E14->unkD94;
        req.unk18 = (EffectTri *)D_800FA5F0;
        t = func_801961E4(arg0->unk7AC, func_801956E4, (EffectDrawRequest *)&req);
        D_800FA5F0 = (s32)req.unk18;
        if (t == 0) {
            func_80195D88((EffectPoseModel *)D_801A3E14->unk51D40, arg0->unk7AC, sizeof(arg0->unk7AC));
        }
    }
    frame = arg0->unkC - 0x12A;
    if (frame >= 0 && frame < 30) {
        if (frame == 0) {
            func_80195D88((EffectPoseModel *)D_801A3E14->unk4EF8C, arg0->unk344, 0x3C8);
        }
        req.unk0.vx = 74;
        req.unk0.vy = -0x28CA;
        req.unk0.vz = D_801A3D98 - 0xF2;
        req.unk1C = D_8019DF08;
        req.unk20 = D_8019DF10;
        req.unk8.pad = 0;
        req.unk24 = 0;
        req.unk28 = 0;
        req.unk2C = D_801A3E14->unkD94;
        req.unk18 = (EffectTri *)D_800FA5F0;
        func_801961E4(arg0->unk344, func_801956E4, (EffectDrawRequest *)&req);
        D_800FA5F0 = (s32)req.unk18;
    }
    frame = arg0->unkC - 0x148;
    if (frame >= 0 && frame < 40) {
        if (frame == 0) {
            func_80196CC0(&arg0->unk10C, 5);
            func_80196CC0(&arg0->unk1A8, 1);
        }
        if (frame >= 32) {
            work = func_800B3698(sizeof(func_8019B0A4_work));
            effectMatrixSetRotX(0x200, &work->unk0);
            t = (frame - 28) << 9;
            work->unk0.t[0] = 0;
            work->unk0.t[1] = t - 0x2400;
            work->unk0.t[2] = D_801A3D98 - t;
            CompMatrix(&D_800F02C8, &work->unk0, &work->unk0);
            SetRotMatrix(&work->unk0);
            SetTransMatrix(&work->unk0);
            work->unk20.flags = EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
            work->unk20.dispatch = (s32 *)D_801A3E14->unk35F7C;
            D_801A3D8C = (u8 *)func_800CBC68(&work->unk20, D_800FA5E8->ot, 2, (s32)D_801A3D8C);
            func_800B36B8(sizeof(func_8019B0A4_work));
        }
    }
    frame = arg0->unkC - 0x170;
    if (frame >= 0 && frame < 38) {
        t = (frame << 12) / 38;
        if (t >= 0x555) {
            height = (((t - 0x555) * 0x1AA) >> 11) * 4 - 0x7A8;
        } else {
            height = rsin(rsin(rsin((frame << 12) / 152) >> 2) >> 2) * 4 - 0x4100;
        }
        if (frame == 0) {
            for (i = 0; i < D_801A3D44->anims->unk010; i++) {
                target = &arg0->unk94[i];
                slot = target->unk0;
                func_8019AD3C(slot, &target->unk4);
                slot->flags |= 8;
            }
        }
        for (i = 0; i < D_801A3D44->anims->unk010; i++) {
            target = &arg0->unk94[i];
            slot = target->unk0;
            side = (slot->mtx.t[0] - D_801A3D94) >> 2;
            if (side < 0) {
                side = -side;
            }
            if (side > 0x400) {
                side = 0x400;
            }
            size = ((target->unk6 - target->unk4) * rcos(side)) >> 12;
            if (size < height) {
                scale.vy = (height << 12) / size;
                slot->mtx.t[1] = slot->pos.vy - target->unk4 * scale.vy / ONE;
            } else {
                scale.vy = ONE;
                slot->mtx.t[1] = slot->pos.vy - target->unk4;
            }
            scale.vx = scale.vz = ONE;
            func_80197B60(slot, &scale);
            slot->flags |= 4;
        }
        func_8019A988(D_801A3D94, height - 0x1000, D_801A3D90, frame * 16);
    }
    frame = arg0->unkC - 0x192;
    if (frame >= 0 && frame < 12) {
        D_801A3D8C = (u8 *)func_8019B01C(frame, 255, 255, 255, 4, 8, (POLY_F4 *)D_801A3D8C);
    }
    frame = arg0->unkC - 0x196;
    if (frame >= 0 && frame < 50) {
        if (frame == 0) {
            func_80195D88((EffectPoseModel *)D_801A3E14->unk3B4E4, arg0->unk344, sizeof(arg0->unk344));
        }
        req.unk1C = D_8019DF18;
        req.unk20 = D_8019DF28;
        req.unk26 = frame * 4;
        req.unk0.vx = D_801A3D94;
        req.unk0.vy = 0;
        req.unk0.vz = D_801A3D90;
        req.unk8.pad = 0;
        req.unk24 = 0;
        req.unk28 = 0;
        req.unk2C = D_801A3E14->unkD94;
        req.unk18 = (EffectTri *)D_800FA5F0;
        func_801961E4(arg0->unk344, func_801956E4, (EffectDrawRequest *)&req);
        D_800FA5F0 = (s32)req.unk18;
    }
    if (arg0->unkC == 0x1C8) {
        func_80196CC0(&arg0->unk10C, 6);
    }
    frame = arg0->unkC - 0x5C;
    if (frame >= 0 && frame < 0x212) {
        if (frame == 0) {
            arg0->unk10C.mtx.m[0][0] = arg0->unk10C.mtx.m[1][1] = arg0->unk10C.mtx.m[2][2] = ONE;
            arg0->unk10C.mtx.t[1] = -0x2000;
            arg0->unk10C.mtx.m[0][1] = arg0->unk10C.mtx.m[0][2] = arg0->unk10C.mtx.m[1][0] = 0;
            arg0->unk10C.mtx.m[1][2] = arg0->unk10C.mtx.m[2][0] = arg0->unk10C.mtx.m[2][1] = 0;
            arg0->unk10C.mtx.t[0] = 0;
            arg0->unk10C.mtx.t[2] = D_801A3D98;
            func_80196C44(&arg0->unk10C, &arg0->unk244, (func_80196C44_arg2 *)D_801A3E14->unk2185C);
            func_80196CC0(&arg0->unk10C, 0);
            arg0->unk10C.unk028.word = 0x808080;
        }
        if (D_8019DF38 == 0) {
            func_80196CF0(&arg0->unk10C);
        }
        frame2 = arg0->unkC - 0x10C;
        if (frame < 75) {
            func_80197A68(&arg0->unk10C, -0x2000, 0x80, 2, (func_8019784C_vertex *)D_801A3E14->unkD94);
        } else if (frame2 >= 0 && frame2 < 60) {
            func_80197A68(&arg0->unk10C, -0x22BC, 0x80, 0, (func_8019784C_vertex *)D_801A3E14->unkD94);
        } else if (frame < 0x115 || (arg0->unkC >= 0x1C8 && arg0->unkC < 0x1D6)) {
            D_800FA5F0 = func_80196D50(&arg0->unk10C, (func_800BB368_out *)D_801A3E14->unkD94, D_800FA5F0, D_800FA4FC);
        }
    }
    frame = arg0->unkC - 0x12A;
    if (frame >= 0 && frame < 70) {
        if (frame == 0) {
            arg0->unk1A8.mtx = arg0->unk10C.mtx;
            func_80196C44(&arg0->unk1A8, &arg0->unk254, (func_80196C44_arg2 *)D_801A3E14->unk31B5C);
            func_80196CC0(&arg0->unk1A8, 0);
        }
        if (D_8019DF38 == 0) {
            func_80196CF0(&arg0->unk1A8);
        }
        D_800FA5F0 = func_80196D50(&arg0->unk1A8, (func_800BB368_out *)D_801A3E14->unkD94, D_800FA5F0, D_800FA4FC);
    }
    if (D_8019DF38 == 0 && D_801A3DAC == 2) {
        func_80198748();
    }
    if (D_801A3DAC == 2) {
        func_80198544();
    } else if (D_801A3DAC == 3) {
        func_80199488();
    }

    if (arg0->unkC == 0) {
        func_80196954(0x2D7, D_801A3E14->unk1685C, 3);
        func_80196954(0x2D8, D_801A3E14->unk1685C, 2);
        func_80196954(0x2D9, D_801A3E14->unk2185C, 5);
        func_80196954(0x2DA, D_801A3E14->unk3505C, 5);
        func_80196954(0x2DB, D_801A3E14->unk1685C, 5);
    } else if (arg0->unkC == 0x20) {
        if (func_80196AF0(0) == 0) {
            return 0;
        }
        func_800C4A00(0x80, 1, 0x7F);
    } else if (arg0->unkC == 0x5B) {
        if (arg0->unkF == 0) {
            return 0;
        }
        func_800C4A00(0x80, 1, 0x7F);
        func_80196954(0x2DC, D_801A3E14->unk1685C, 5);
    } else if (arg0->unkC == 0xAD) {
        if (arg0->unkF == 0) {
            return 0;
        }
        func_800C4A00(0x80, 1, 0x7F);
        func_80196954(0x2DD, D_801A3E14->unk1685C, 5);
    } else if (arg0->unkC == 0xCB) {
        D_801A3D4C.unk4 = NULL;
        D_801A3D4C.unk0 = NULL;
        func_80196954(0x2DE, D_801A3E14->unk3505C, 5);
    } else if (arg0->unkC == 0xD6) {
        if (func_80196AF0(0) == 0) {
            return 0;
        }
        arg0->unkF = 0;
        func_800C49A8(D_801A3E14->unk1685C, &arg0->unkF);
    } else if (arg0->unkC == 0xED) {
        if (func_80196A38() != 0) {
            return 0;
        }
    } else if (arg0->unkC == 0x147) {
        func_80196954(0x2DF, D_801A3E14->unk3505C, 5);
    } else if (arg0->unkC == 0x167) {
        if (func_80196A38() != 0) {
            return 0;
        }
        func_800BB084(D_801A3E14->unk42E54);
        func_80196954(0x2E0, D_801A3E14->unk1685C, 3);
    } else if (arg0->unkC == 0x1B4) {
        if (func_80196A38() != 0) {
            return 0;
        }
        func_800C4A00(0x80, 1, 0x7F);
        func_80196954(0x2D7, D_801A3E14->unk1685C, 5);
    } else if (arg0->unkC == 0x57 || arg0->unkC == 0xA9 || arg0->unkC == 0x1D1) {
        if (func_80196A38() != 0) {
            return 0;
        }
        arg0->unkF = 0;
        func_800C49A8(D_801A3E14->unk1685C, &arg0->unkF);
    } else if (arg0->unkC == 0xDA || arg0->unkC == 0x1D5) {
        if (arg0->unkF == 0) {
            return 0;
        }
        func_800C4A00(0x80, 1, 0x7F);
    } else if (arg0->unkC == 0x1F4) {
        func_80196954(0x168, D_801A3E14->unk1685C, 1);
        func_80196954(0x169, D_801A3E14->unk1685C, 1);
        func_80196954(0x16A, D_801A3E14->unk1685C, 0);
    }
    func_8019698C();

    switch (arg0->unkC) {
    case 0:
        func_800C4764(D_8019DF3C, 1, 0x80);
        break;
    case 0x5B:
        func_800C4764(D_8019E000, 1, 0x80);
        break;
    case 0xEE:
        func_800C4764(D_8019E164, 1, 0x80);
        break;
    case 0x14D:
        func_800C4764(D_8019E2A8, 1, 0x80);
        break;
    case 0x192:
        func_800C4764(D_8019E3F4, 1, 0x80);
        break;
    case 0x1C8:
        func_800C4764(D_8019E518, 1, 0x80);
        break;
    }

    frame = arg0->unkC - 0x5C;
    if (frame >= 0 && frame < 75 && D_8019DF38 == 0) {
        if ((frame & 7) == 7) {
            func_80197D30(&arg0->unk10C, &D_801A3DC4[(rand() * 10) >> 15], &pos);
            switch ((rand() * 3) >> 15) {
            case 0:
                model = D_801A3E14->unk4AFAC;
                break;
            case 1:
                model = D_801A3E14->unk4B558;
                break;
            case 2:
                model = D_801A3E14->unk4BBC4;
                break;
            }
            func_8019ACBC(pos.vx, pos.vy, pos.vz, -0x80, model);
        }
        arg0->unk10C.mtx.t[1] += 0x20;
    }
    frame = arg0->unkC - 0xAD;
    if (frame >= 0 && frame < 30) {
        if (arg0->unkC == 0xB1 || arg0->unkC == 0xB2) {
            for (i = 31; i >= 0; i--) {
                sprite = func_80199684();
                if (sprite == NULL) {
                    break;
                }
                sprite->unkF = 16;
                sprite->unk0 = i & 1 ? &D_8019E960 : &D_8019E7B4;
                angle = rand() & 0x7FF;
                radius = (rand() & 0x1FF) + 0x200;
                sprite->unk4 = (rcos(angle) * radius) >> 12;
                sprite->unk6 = (rsin(angle) * radius) >> 12;
                sprite->unk8 = -radius / 4;
                sprite->unkC = sprite->unk4 / 64;
                sprite->unkD = sprite->unk6 / 64;
                sprite->unkE = sprite->unk8 / 16;
                sprite->unk6 -= 0x2000;
                sprite->unk8 += D_801A3D98;
                sprite->unkB = (rand() & 0x3F) + 0x10;
                sprite->unkA = angle / 16;
            }
        }
        func_8019990C();
    }
    frame = arg0->unkC - 0xEE;
    if (frame >= 0 && frame < 60) {
        if (frame == 0) {
            func_80197EF4(5, 0, -0x20);
        }
        if (frame >= 8) {
            func_800B3960(&arg0->unk10C, 0x21, 0, &pos);
            radius = (rand() & 0xFFF) + 0x400;
            angle = rand();
            x = rcos(angle) * radius;
            z = rsin(angle) * radius;
            trail.unk8.vx = pos.vx + (x >> 19);
            trail.unk8.vy = pos.vy + (rand() & 0xFF) - 0x80;
            trail.unk8.vz = pos.vz + (z >> 19);
            trail.unk8.pad = 1500;
            trail.unk10.vx = pos.vx + (x >> 15);
            trail.unk10.vy = pos.vy - radius / 8;
            trail.unk10.vz = pos.vz + (z >> 15);
            trail.unk10.pad = 0;
            trail.unk18.vx = -(x >> 19);
            trail.unk18.vy = -100;
            trail.unk18.vz = -(z >> 19);
            trail.unk18.pad = 0x100;
            trail.unk20.vx = ((rand() * 100) >> 15) - 50;
            trail.unk20.vy = ((rand() * 100) >> 15) - 50;
            trail.unk20.vz = ((rand() * 100) >> 15) - 50;
            trail.unk20.pad = 0;
            trail.unk28.half[0] = 0x3000;
            trail.unk28.half[1] = -0x200;
            trail.unk2E = ONE;
            func_80198DE0(&trail);
        }
    }
    frame = arg0->unkC - 0x12A;
    if (frame >= 0 && frame < 20) {
        if (frame == 0) {
            D_801A3DBC = 9;
            D_801A3DBE = 32;
            D_801A3DC0 = 0x800;
            D_801A3DC2 = -4;
        }
        func_800B3960(&arg0->unk10C, 0x21, 0, &pos);
        radius = (rand() & 0x3FF) + 3000;
        for (i = 0; i < 2; i++) {
            angle = rand();
            x = rcos(angle) * radius;
            z = rsin(angle) * radius;
            trail.unk8.vx = pos.vx + (x >> 20);
            trail.unk8.vy = pos.vy;
            trail.unk8.vz = pos.vz + (z >> 20);
            trail.unk8.pad = 3000;
            trail.unk10.vx = pos.vx + (x >> 12) + (x >> 16);
            trail.unk10.vy = pos.vy - (radius >> 1);
            trail.unk10.vz = pos.vz + (z >> 12) + (z >> 16);
            trail.unk10.pad = 0;
            trail.unk18.vx = x >> 18;
            trail.unk18.vy = 200;
            trail.unk18.vz = z >> 18;
            trail.unk18.pad = 0x200;
            trail.unk20.vx = ((rand() * 300) >> 15) - 150;
            trail.unk20.vy = ((rand() * 300) >> 15) - 150;
            trail.unk20.vz = ((rand() * 300) >> 15) - 150;
            trail.unk20.pad = 2;
            trail.unk28.half[0] = 0x3000;
            trail.unk28.half[1] = -0x200;
            trail.unk2E = ONE;
            func_80198DE0(&trail);
        }
    }
    frame = arg0->unkC - 0x178;
    if (frame >= 0 && frame < 30) {
        frame2 = arg0->unkC - 0x170;
        t = (frame2 << 12) / 38;
        if (frame == 0) {
            func_80197EF4(7, 0x1000, -0x100);
        }
        for (i = 0; i < 2; i++) {
            angle = rand();
            radius = (rand() & 0x3FF) + 0x400;
            x = rcos(angle) * radius / ONE;
            z = rsin(angle) * radius / ONE;
            trail.unk8.vx = D_801A3D94 + x;
            trail.unk8.vy = 0;
            trail.unk8.vz = D_801A3D90 + z;
            trail.unk8.pad = 6000;
            trail.unk10.vx = D_801A3D94 + x + (x >> 1);
            sway = rsin(radius / 4);
            if (t >= 0x555) {
                height = (((t - 0x555) * 0x1AA) >> 11) + 0xE56;
            } else {
                height = rsin(rsin(rsin((frame2 << 12) / 152) >> 2) >> 2);
            }
            trail.unk10.vy = height * 4 - sway - 0x4200;
            trail.unk10.vz = D_801A3D90 + z + (z >> 1);
            trail.unk10.pad = 0;
            speed = (rand() * t) >> 15;
            trail.unk18.vx = (speed * x) >> 12;
            trail.unk18.vy = 0;
            trail.unk18.vz = (speed * z) >> 12;
            trail.unk18.pad = 0x200;
            trail.unk20.vx = (rand() & 0xFF) - 0x80;
            trail.unk20.vy = (rand() & 0xFF) - 0x80;
            trail.unk20.vz = (rand() & 0xFF) - 0x80;
            trail.unk20.pad = 2;
            trail.unk28.half[0] = 0x3000;
            trail.unk28.half[1] = -0x200;
            trail.unk2E = ONE;
            func_80198DE0(&trail);
        }
    }
    frame = arg0->unkC - 0x196;
    if (frame >= 0 && frame < 16) {
        if (frame == 0) {
            func_80197EF4(7, 0x1000, 0);
        }
        radius = (frame << 12) / 30 / 4 + 3000;
        for (i = 0; i < 2; i++) {
            angle = rand();
            x = rcos(angle) * radius;
            z = rsin(angle) * radius;
            trail.unk8.vx = D_801A3D94 + (x >> 12);
            trail.unk8.vy = 0;
            trail.unk8.vz = D_801A3D90 + (z >> 12);
            trail.unk8.pad = 6000;
            trail.unk10.vx = trail.unk8.vx + (x >> 13);
            trail.unk10.vy = radius * -4;
            trail.unk10.vz = trail.unk8.vz + (z >> 13);
            trail.unk10.pad = 0;
            trail.unk18.vx = (rand() * (x >> 12)) >> 22;
            trail.unk18.vy = 0;
            trail.unk18.vz = (rand() * (z >> 12)) >> 22;
            trail.unk18.pad = 0x200;
            trail.unk20.vx = (rand() & 0xFF) - 0x80;
            trail.unk20.vy = (rand() & 0xFF) - 0x80;
            trail.unk20.vz = (rand() & 0xFF) - 0x80;
            trail.unk20.pad = 2;
            trail.unk28.half[0] = 0x3000;
            trail.unk28.half[1] = -0x200;
            trail.unk2E = ONE;
            func_80198DE0(&trail);
        }
    }
    frame = arg0->unkC - 0x1D2;
    if (frame >= 0 && frame < 8) {
        if (frame == 0) {
            func_800B2A00(&D_801A3D4C, D_801A3E14->unk3505C, 0xE8, 16);
        }
        for (i = 0; i < 2; i++) {
            node = func_800B2A84(&D_801A3D4C, func_8019ABFC);
            if (node != NULL) {
                func_800B3960(&arg0->unk10C, (rand() * arg0->unk10C.unk060.mesh->skeleton->count) >> 15, 0, &node->unkC);
                node->unkC.pad = -0x100;
                node->unk14 = (rand() & 0x7FF) + 0x800;
                func_80195D88((EffectPoseModel *)D_801A3E14->unk42620, node->unk18, 0xB8);
            }
        }
        arg0->unk10C.unk028.cv.r = arg0->unk10C.unk028.cv.g = arg0->unk10C.unk028.cv.b = 0x70 - frame * 16;
    }
    frame = arg0->unkC - 0x1D5;
    if (frame >= 0 && frame < 30) {
        if (frame == 0) {
            func_80198F54();
            func_80199C9C(&arg0->unk10C);
        }
        func_8019990C();
    }
    if (arg0->unkC == 0x1F3) {
        for (i = 0; i < D_801A3D44->anims->unk010; i++) {
            arg0->unk94[i].unk0->flags &= 0xFFF3;
        }
        D_801A3DAC = 0;
        func_800C00D8(D_801A3D44->anims->parts, D_801A3D44->anims->unk010);
    }

    frame = arg0->unkC;
    if (frame >= 0 && frame < 30) {
        if (frame == 0) {
            func_80198F54();
            D_800FA500 = 0x120;
            D_800F02A0 = 0;
            D_800E3D78.vx = 0;
            D_800E3D78.vy = -0xC5E;
            D_800E3D78.vz = D_801A3D90 - 0x4BF;
            D_800E3D70.vx = 0;
            D_800E3D70.vy = -0x704;
            D_800E3D70.vz = D_801A3D90 + 0x1E57;
        }
        if (frame >= 9) {
            func_80199710(4, -0xC00, 0);
            func_8019998C();
        }
    }
    frame = arg0->unkC - 0x1E;
    if (frame >= 0 && frame < 30) {
        if (frame == 0) {
            func_80198F54();
            D_800E3D78.vx = 0;
            D_800E3D78.vy = -0x4000;
            D_800E3D78.vz = D_801A3D90;
            D_800E3D70.vx = 0;
            D_800E3D70.vy = -0x4740;
            D_800E3D70.vz = D_801A3D90 + 0x13E8;
            for (i = 0; i < 19; i++) {
                func_80199710(4, -0x4000, 1);
                func_80199880();
            }
        }
        func_80199710(4, -0x4000, 1);
        func_80199880();
    }
    frame = arg0->unkC - 0x3c;
    if (frame >= 0 && frame < 30) {
        func_80197DFC_arg0 from = {{0x8FE, -0x650, D_801A3D90 - 0x837}, {-0x1AD, -0x2A63, D_801A3D90 + 0x6B6}};
        func_80197DFC_arg0 to = {{-0x560, -0x875, D_801A3D90 - 0xCAE}, {0x6EB, -0x2A9D, D_801A3D90 + 0x4EF}};

        if (frame == 0) {
            for (i = 0; i < 0xA0; i++) {
                if (D_801A3E14->unk4C5C.sprite[i].unkF != 0) {
                    D_801A3E14->unk4C5C.sprite[i].unk6 += 0x2000;
                }
            }
        }
        func_80199880();
        func_80197DFC(&from, &to, (frame << 12) / 30 + 0x44);
    }
    if (arg0->unkC == 0x5A) {
        func_80198F54();
        D_800E3D78.vx = 0;
        D_800E3D78.vy = -0x2013;
        D_800E3D78.vz = D_801A3D98 - 0xD6;
        D_800E3D70.vx = 0;
        D_800E3D70.vy = -0x1EFB;
        D_800E3D70.vz = D_801A3D98 - 0x62C;
    }
    frame = arg0->unkC - 0x7b;
    if (frame >= 0 && frame < 30) {
        func_80197DFC_arg0 from = {{0, -0x2013, D_801A3D98 - 0xD6}, {0, -0x1EFB, D_801A3D98 - 0x62C}};
        func_80197DFC_arg0 to = {{0, -0x1C4C, D_801A3D98 + 0x12C}, {0, -0x162E, D_801A3D98 - 0xC52}};

        func_80197DFC(&from, &to, (frame << 12) / 30 + 0x44);
    }
    if (arg0->unkC == 0x99) {
        D_800E3D78.vx = 0;
        D_800E3D78.vy = -0x1ACE;
        D_800E3D78.vz = D_801A3D98 + 0xD9;
        D_800E3D70.vx = 0;
        D_800E3D70.vy = -0x1A9B;
        D_800E3D70.vz = D_801A3D98 - 0x4AA;
    }
    frame = arg0->unkC - 0xaf;
    if (frame >= 0 && frame < 15) {
        func_80197DFC_arg0 from = {{0, -0x1ACE, D_801A3D98 + 0xD9}, {0, -0x1A9B, D_801A3D98 - 0x4AA}};
        func_80197DFC_arg0 to = {{0, -0x1D03, D_801A3D98 + 0xD1}, {0, -0x1BE6, D_801A3D98 - 0xCE8}};

        func_80197DFC(&from, &to, rsin(((frame << 12) / 15 + 0x88) / 4));
    }
    if (arg0->unkC == 0xCA) {
        func_80198F54();
        D_800E3D78.vx = -0xAF;
        D_800E3D78.vy = -0x1FAF;
        D_800E3D78.vz = D_801A3D98 - 0xF0;
        D_800E3D70.vx = 0x177;
        D_800E3D70.vy = -0x1FEA;
        D_800E3D70.vz = D_801A3D98 - 0x121;
    }
    frame = arg0->unkC - 0xd9;
    if (frame >= 0 && frame < 20) {
        func_80197DFC_arg0 from = {{-0xB0, -0x1FAD, D_801A3D98 - 0xF1}, {-0x1D7, -0x2625, D_801A3D98 + 0xB8}};
        func_80197DFC_arg0 to = {{-0xB0, -0x1FAD, D_801A3D98 - 0xF1}, {0x1CB, -0x25CD, D_801A3D98 + 0x7C}};

        func_80197DFC(&from, &to, 0x800 - rcos(((frame << 12) / 20 + 0x66) / 2) / 2);
    }
    if (arg0->unkC == 0xED) {
        D_800E3D78.vx = 0x27;
        D_800E3D78.vy = -0x2130;
        D_800E3D78.vz = D_801A3D98 - 0xEB;
        D_800E3D70.vx = -0x346;
        D_800E3D70.vy = -0x20C5;
        D_800E3D70.vz = D_801A3D98 - 0x48C;
    }
    frame = arg0->unkC - 0x104;
    if (frame >= 0 && frame < 17) {
        func_80197DFC_arg0 from = {{0x27, -0x2130, D_801A3D98 - 0xEB}, {-0x346, -0x20C5, D_801A3D98 - 0x48C}};
        func_80197DFC_arg0 to = {{0, -0x22A7, D_801A3D98 - 0x115}, {-0x119, -0x20F5, D_801A3D98 - 0x228}};

        func_80197DFC(&from, &to, frame << 8);
    }
    if (arg0->unkC == 0x129) {
        D_800F02A0 = -0x100;
        D_800E3D78.vx = -7;
        D_800E3D78.vy = -0x22AF;
        D_800E3D78.vz = D_801A3D98 - 0x109;
        D_800E3D70.vx = -0xF3;
        D_800E3D70.vy = -0x1A24;
        D_800E3D70.vz = D_801A3D98 - 0xEDF;
    }
    frame = arg0->unkC - 0x149;
    if (frame >= 0 && frame < 40) {
        func_80197DFC_arg0 from = {{0x3D, -0x21E2, D_801A3D98 - 0x97}, {0x1ED, -0x216F, D_801A3D98 - 0x70}};
        func_80197DFC_arg0 to = {{0xC9, -0x1CA1, D_801A3D98 - 0x6C7}, {0x651, -0x18EF, D_801A3D98 + 0x48C}};

        D_800F02A0 = 0;
        func_80197DFC(&from, &to, (frame << 12) / 40 + 0x66);
    }
    frame = arg0->unkC - 0x16f;
    if (frame >= 0 && frame < 38) {
        func_80197DFC_arg0 from = {{D_801A3D94, 0, D_801A3D90 + 0xEE4}, {D_801A3D94, -0x20E, D_801A3D90 + 0x2BBB}};
        func_80197DFC_arg0 to = {{D_801A3D94, -0x41D, D_801A3D98 - 0x1A9}, {D_801A3D94, -0x331, D_801A3D98 + 0xA30}};

        t = (frame << 12) / 38 + 0x35;
        if (t >= 0x555) {
            from.unk0.unk2 = (((t - 0x555) * 0x1AA) >> 11) * 4 - 0x7A8;
        } else {
            from.unk0.unk2 = rsin(rsin(rsin(t / 4) >> 2) >> 2) * 4 - 0x4100;
        }
        func_80197DFC(&from, &to, t);
    }
    if (arg0->unkC == 0x195) {
        D_800E3D78.vx = D_801A3D94 - 0x3EC;
        D_800E3D78.vy = -0xDD1;
        D_800E3D78.vz = D_801A3D90 + 0x27B;
        D_800E3D70.vx = D_801A3D94 - 0x1A91;
        D_800E3D70.vy = -0x3FF8;
        D_800E3D70.vz = D_801A3D90 + 0x2287;
    }
    if (arg0->unkC == 0x1C7) {
        D_800E3D78.vx = 0;
        D_800E3D78.vy = -0x1E92;
        D_800E3D78.vz = D_801A3D98;
        D_800E3D70.vx = 0xEB6;
        D_800E3D70.vy = -0x1E30;
        D_800E3D70.vz = D_801A3D98;
    }
    frame = arg0->unkC - 0x1d4;
    if (frame >= 0 && frame < 30) {
        func_80197DFC_arg0 from = {{0, -0x1E92, D_801A3D98}, {0xEB6, -0x1E30, D_801A3D98}};
        func_80197DFC_arg0 to = {{0, -0x1E93, D_801A3D98 - 1}, {0x24C4, -0x1821, D_801A3D98 - 0x18}};

        func_80197DFC(&from, &to, 0x800 - rcos(((frame << 12) / 30 + 0x44) / 2) / 2);
    }
    if (arg0->unkC == 0x1F2) {
        D_800E3D78.vx = D_801A3D94;
        D_800E3D78.vy = -0x30C;
        D_800E3D78.vz = D_801A3D90 - 0x470;
        D_800E3D70.vx = D_801A3D94;
        D_800E3D70.vy = -0x5D1;
        D_800E3D70.vz = D_801A3D90 + 0x2178;
    }
    if (arg0->unkC == 0x20E) {
        stopVibration(arg0->unk10);
    }
    arg0->unkC++;
    if (arg0->unkC < 0x212) {
        return 0;
    }
    if (arg0->unkC == 0x212) {
        for (i = 0; i < D_801A3D44->anims->unk010; i++) {
            arg0->unk94[i].unk0->flags &= 0xFFF3;
        }
    }
    if (func_80196BB0(2) == 0) {
        arg0->unkC = 0x222;
        return 0;
    }
    return 2;
}
#else
INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019B0A4);
#endif

s32 func_8019D9C4(D_801A3D6C_Node *arg0) {
    D_801A3D5C_Node *task;
    func_8019B0A4_target *target;
    s16 *entry;
    s32 angle;
    s32 tasks;
    s32 i;
    s32 j;

    if (arg0->unkE != 0) {
        D_801A3D8C = D_801A3E14->unk885C[0];
        arg0->unkE = 0;
    } else {
        D_801A3D8C = D_801A3E14->unk885C[1];
        arg0->unkE = 1;
    }
    D_801A3DA4 = 0;
    if (arg0->unkC == 2 && D_8019DF38 == 0 && arg0->unkF == 0) {
        arg0->unkF = 1;
        func_80198F54();
        func_800B2A00(&D_801A3D5C, D_801A3E14->unk0, sizeof(D_801A3D5C_Node), 1);
        task = func_800B2A84(&D_801A3D5C, func_8019B0A4);
        effectFillWords((s32 *)&task->unkC, 0, (sizeof(D_801A3D5C_Node) - sizeof(func_800B2A84_Node)) / 4);
        task->unk10 = startVibration(D_8019E5F8, 1, 0x80);
        func_80195D88((EffectPoseModel *)D_801A0524, task->unk264, sizeof(task->unk264));
        for (i = 0; i < D_801A3D44->anims->unk010; i++) {
            target = &task->unk94[i];
            target->unk0 = &D_800EF2D0[D_801A3D44->anims->parts[i].half[0].unk0];
            target->unk8 = 0;
            target->unkA = ONE;
        }
        func_80196844(&D_801A3E14->unk4C14);
        entry = &D_801A3E14->unk994[0].unk0;
        for (angle = 0; angle < ONE; angle += 0x10) {
            *entry++ = rsin(angle);
            *entry++ = rcos(angle);
        }
    }
    if (arg0->unkF != 0) {
        tasks = func_800B2B68(&D_801A3D5C);
        if (D_801A3D4C.unk0 != 0) {
            func_8019542C(&D_800F02C8, &D_801A3E18);
            func_800B2B68(&D_801A3D4C);
        }
    }
    if (D_801A3DA4 != D_801A3DA8) {
        func_800C6DB4(D_801A3DA4, 0);
        if (D_801A3DA4 >= ONE) {
            for (j = 0; j < 4; j++) {
                D_800EF738[j].unk001_1 = 0;
            }
        } else if (D_801A3DA8 >= ONE) {
            for (j = 0; j < 4; j++) {
                D_800EF738[j].unk001_1 = 1;
            }
        }
        D_801A3DA8 = D_801A3DA4;
    }
    if (D_8019DF38 != 0) {
        return 0;
    }
    if (arg0->unkF != 0 && tasks == 0) {
        func_800C6DB4(0, 0);
        return 2;
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_8019DD28(EffectAnimSet *arg0) {
    D_801A3D6C_Node *task;
    s32 count;
    s32 i;

    D_801A3DA0 = 0;
    func_800BB084(&D_801A8FBC);
    D_801A3E14 = &D_801A8FBC;
    D_801A3D44 = arg0;
    D_801A3D48 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A3D6C, D_801A3D7C, sizeof(D_801A3D6C_Node), 1);
    task = func_800B2A84(&D_801A3D6C, func_8019D9C4);
    effectFillWords((s32 *)&task->unkC, 0, 1);
    count = D_801A3D44->anims->unk010;
    D_801A3D90 = 0;
    D_801A3D94 = 0;
    for (i = 0; i < count; i++) {
        D_801A3D90 += D_800EF2D0[D_801A3D44->anims->parts[i].half[0].unk0].pos.vz;
        D_801A3D94 += D_800EF2D0[D_801A3D44->anims->parts[i].half[0].unk0].pos.vx;
    }
    D_801A3D90 /= count;
    D_801A3D94 /= count;
    D_801A3D98 = D_801A3D90 + 0xFA0;
    D_801A3D9C = D_801A3D90 + 0x7D0;
    return &D_801A3D6C;
}
