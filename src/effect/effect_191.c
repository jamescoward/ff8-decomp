/**
 * @file effect_191.c
 * @brief Doomtrain Summon (Runaway Train)
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "snd_init.h"
#include "battle/bc_object10.h"
#include "effect/lib/emit_mode.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/effect_191.h"
#include "effect/gte_func_801ABBD8.h"
#include "peripherals/vibration.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb0;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ EffectPrimUV uv0;
    /** 0x10 */ u32 rgb1;
    /** 0x14 */ u16 x1;
    /** 0x16 */ u16 y1;
    /** 0x18 */ EffectPrimUV uv1;
    /** 0x1C */ u32 rgb2;
    /** 0x20 */ u16 x2;
    /** 0x22 */ u16 y2;
    /** 0x24 */ EffectPrimUV uv2;
} func_80190AA4_prim;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb0;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ EffectPrimUV uv0;
    /** 0x10 */ u32 rgb1;
    /** 0x14 */ u16 x1;
    /** 0x16 */ u16 y1;
    /** 0x18 */ EffectPrimUV uv1;
    /** 0x1C */ u32 rgb2;
    /** 0x20 */ u16 x2;
    /** 0x22 */ u16 y2;
    /** 0x24 */ EffectPrimUV uv2;
    /** 0x28 */ u32 rgb3;
    /** 0x2C */ u16 x3;
    /** 0x2E */ u16 y3;
    /** 0x30 */ EffectPrimUV uv3;
} func_80190FB4_prim;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ EffectPrimUV uv0;
    /** 0x10 */ u16 x1;
    /** 0x12 */ u16 y1;
    /** 0x14 */ EffectPrimUV uv1;
    /** 0x18 */ u16 x2;
    /** 0x1A */ u16 y2;
    /** 0x1C */ EffectPrimUV uv2;
    /** 0x20 */ u16 x3;
    /** 0x22 */ u16 y3;
    /** 0x24 */ EffectPrimUV uv3;
} func_801906B4_prim;

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ u32 *unk4;
    /** 0x08 */ CVECTOR unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u8 pad12[0x14 - 0x12];
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u8 pad16[0x18 - 0x16];
    /** 0x18 */ s32 unk18;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u32 unk20;
    /** 0x24 */ s32 *unk24;
    /** 0x28 */ s32 unk28;
    /** 0x2C */ u8 pad2C[0x30 - 0x2C];
    /** 0x30 */ s32 unk30;
    /** 0x34 */ u32 unk34;
    /** 0x38 */ u8 pad38[0x58 - 0x38];
    /** 0x58 */ CVECTOR unk58;
    /** 0x5C */ CVECTOR unk5C[4];
} func_801915C4_arg0; /* 0x6C */

static void *func_80190FB4(func_801915C4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

void *func_80190AA4(func_801915C4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

static void *func_801906B4(func_801915C4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

static void *func_80190320(func_801915C4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ EffectPrimUV uv0;
    /** 0x10 */ u16 x1;
    /** 0x12 */ u16 y1;
    /** 0x14 */ EffectPrimUV uv1;
    /** 0x18 */ u16 x2;
    /** 0x1A */ u16 y2;
    /** 0x1C */ EffectPrimUV uv2;
} func_80190320_prim;

extern u8 D_801A77D4[];

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ u8 pad06[0x2A];
} func_8019331C_joint;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 pad01[7];
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 pad0E[6];
    /** 0x14 */ func_8019331C_joint unk14[0];
} func_8019331C_skeleton;

typedef struct {
    /** 0x00 */ u8 pad00[4];
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ u8 pad10[0x20];
} func_80192DEC_joint;

typedef struct {
    /** 0x00 */ union {
        /** 0x00 */ u16 hw;
        /** 0x00 */ u8 b;
        struct {
            /** 0x00 */ u16 unk0_0 : 8;
            /** 0x01 */ s16 unk0_8 : 1;
        } bits;
    } unk0;
    /** 0x02 */ u8 pad02[6];
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u8 pad0E[2];
    /** 0x10 */ func_80192DEC_joint unk10[0];
} func_80192DEC_skeleton;

typedef struct {
    /** 0x00 */ u16 unk0_0 : 10;
    /** 0x01 */ u16 unk0_10 : 2;
} func_80192DEC_arg1;

void func_80192814(struct EffectAttachment *arg0);

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 unk2;
    /** 0x3 */ u8 unk3;
    /** 0x4 */ u8 unk4;
    /** 0x5 */ u8 unk5[1][2];
} func_801936F0_record;

s32 func_80192DEC(struct EffectAttachment *arg0, struct EffectAttachment_unk00C *arg1);

extern s16 D_801A8DF6[];

void func_8019331C(struct EffectAttachment *arg0, struct EffectAttachment_unk00C *arg1, s16 arg2);

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s16 *unk14;
    /** 0x18 */ MATRIX *unk18;
    /** 0x1C */ BattleEffectSlot *unk1C;
} func_801918C4_arg0;

#define FUNC_801918C4_FLAG_40 0x40
#define FUNC_801918C4_FLAG_80 0x80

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
} D_801A8E18_Struct; /* 0x6C */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ VECTOR unk10;
    /** 0x20 */ func_800C71D8_arg1 unk20;
} func_801918C4_work; /* 0x1B0 */

extern D_801A8E18_Struct D_801A8E18;
extern D_801A8E18_Struct D_801A8E88;
extern D_801A8E18_Struct *D_801A8EF4;
extern D_801A8E18_Struct *D_801A8EF8;
extern SVECTOR D_801A8F00;
extern SVECTOR D_801A8F08;

static s32 func_801918C4(func_801918C4_arg0 *arg0);

extern s32 D_801A8EFC;

extern func_800B2A84_List D_801A8668;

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
} D_801A8668_Node; /* 0x24 */

#define FUNC_80192814_COUNT 80

#define FUNC_80192814_UNK_100 0x100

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
    /** 0x10 */ EffectJoint entries[1];
} func_80192814_skeleton;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ MATRIX unk20;
    /** 0x40 */ VECTOR unk40;
    /** 0x50 */ SVECTOR unk50;
} func_80192814_work;

extern u8 D_801A77D0[];

typedef struct {
    /** 0x0 */ u8 *unk0;
    /** 0x4 */ s32 unk4;
} func_80192C3C_arg0;

s16 func_80192D78(func_80192C3C_arg0 *arg0);

s16 func_80192CB8(func_80192C3C_arg0 *arg0);

s16 func_80192C3C(func_80192C3C_arg0 *arg0);

s16 func_80192BC8(func_80192C3C_arg0 *arg0, s16 arg1);

#define D_801A7828_COUNT 2
#define D_801A7858_COUNT 100
#define D_801A74A8_COUNT 170
#define D_801A74AC_COUNT 170
#define D_801A74B0_COUNT 150
#define D_801A74B4_COUNT 120
#define D_801A74B8_COUNT 130
#define D_801A74BC_COUNT 590
#define D_801A88B8_COUNT 2
#define D_801A8958_COUNT 2
#define D_801A74A8_FLAG_1 0x1
#define D_801A74A8_FLAG_4 0x4

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801A7848_Node; /* 0x10 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801A74A8_Struct; /* 0x18 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
} D_801A88B8_Struct; /* 0x14 */

typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
} func_801934E0_arg2; /* 0x14 */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_80193608_work; /* 0x4C */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ VECTOR unk28;
    /** 0x38 */ VECTOR unk38;
} func_80195304_work; /* 0x48 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ MATRIX unk10;
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ VECTOR unk40;
} func_80195C68_work; /* 0x50 */

typedef struct {
    /** 0x00 */ u32 *unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ SVECTOR unk10[4];
    /** 0x30 */ u32 unk30;
    /** 0x34 */ EffectPrimUV unk34[4];
} func_8019BE70_work; /* 0x44 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ MATRIX unk28;
    /** 0x48 */ MATRIX unk48;
    /** 0x68 */ VECTOR unk68;
    /** 0x78 */ VECTOR unk78;
    /** 0x88 */ VECTOR unk88;
} func_8019C514_work; /* 0x98 */

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u8 pad2[0x4 - 0x2];
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
} D_801A8CD8_Struct; /* 0x24 */

extern BattleSpriteAnim D_8019E284;
extern BattleSpriteAnim D_8019E6E8;
extern BattleSpriteAnim D_8019EAF4;
extern s32 D_8019EDB0[];
extern SVECTOR D_801A1470[];
extern s32 D_801A1A00[];
extern s32 D_801A32BC[];
extern s32 D_801A3AF4[];
extern s32 D_801A4B88[];
extern s32 D_801A5178[];
extern s32 D_801A5C80[];
extern D_801A74A8_Struct *D_801A74A8;
extern D_801A74A8_Struct *D_801A74AC;
extern D_801A74A8_Struct *D_801A74B0;
extern D_801A74A8_Struct *D_801A74B4;
extern D_801A74A8_Struct *D_801A74B8;
extern D_801A74A8_Struct *D_801A74BC;
extern func_800BB368_out *D_801A74C0;
extern u32 D_801A74C4[];
extern s32 D_801A77D8[];
extern EffectAnimSet *D_801A7818;
extern s32 D_801A781C;
extern s32 D_801A7820;
extern D_801A7848_Node D_801A7828[D_801A7828_COUNT];
extern func_800B2A84_List D_801A7848;
extern D_801A8668_Node D_801A7858[D_801A7858_COUNT];
extern u8 *D_801A8678;
extern SVECTOR D_801A8680;
extern MATRIX D_801A8688;
extern MATRIX D_801A86A8;
extern MATRIX D_801A86C8;
extern s32 D_801A87DC;
extern MATRIX D_801A87F8;
extern MATRIX D_801A8818;
extern MATRIX D_801A8838;
extern MATRIX D_801A8858;
extern SVECTOR D_801A8878[];
extern D_801A88B8_Struct D_801A88B8[D_801A88B8_COUNT];
extern D_801A88B8_Struct D_801A8958[D_801A8958_COUNT];
extern SVECTOR D_801A89F8[];
extern SVECTOR D_801A8A48[];
extern SVECTOR D_801A8A98[];
extern SVECTOR D_801A8B58[];
extern s32 D_801A8C18;
extern s32 D_801A8C1C;
extern SVECTOR D_801A8C98[];
extern s32 D_801A8DD8[];
extern s32 D_801A8DF4;
extern BattleSpriteAnim D_8019E848;
extern BattleSpriteAnim D_8019E98C;
extern BattleSpriteAnim D_8019EA50;
extern s32 D_801A61A8[];
extern SVECTOR D_801A67C0[];
extern SVECTOR D_801A69C0[];
extern u8 D_801A6BB8[];
extern u8 D_801A6CEC[];
extern u8 D_801A6F24[];
extern u8 D_801A70E4[];
extern u8 D_801A71EC[];
extern u8 D_801A73BC[];
extern VECTOR D_801A755C;
extern u32 D_801A756C[];
extern s16 D_801A766C[];
extern MATRIX D_801A86E8;
extern BattleEffectSlot D_801A8708;
extern D_800F05F0_Entry D_801A87A8;
extern s32 D_801A87E0;
extern s16 *D_801A87E4;
extern u8 D_801A87E8;
extern D_801A8CD8_Struct D_801A8CD8[];
extern u8 D_801A8F10[];
extern u8 D_801B2F80[];
static s32 func_8019776C(D_801A8668_Node *arg0);
static s32 func_80198004(D_801A8668_Node *arg0);
static s32 func_8019876C(D_801A8668_Node *arg0);
static s32 func_8019903C(D_801A8668_Node *arg0);
static s32 func_80199C38(D_801A8668_Node *arg0);
static s32 func_8019A620(D_801A8668_Node *arg0);
static s32 func_8019DC00(D_801A8668_Node *arg0);
static s32 func_80195C68(D_801A8668_Node *arg0);
static s32 func_8019B2C0(D_801A8668_Node *arg0);
static s32 func_8019B604(D_801A8668_Node *arg0);
static s32 func_8019B8AC(D_801A8668_Node *arg0);
static s32 func_8019BE70(D_801A8668_Node *arg0);
static s32 func_8019C514(D_801A8668_Node *arg0);
static void func_8019CB5C(void);
static s32 func_8019CD28(D_801A8668_Node *arg0);
static void func_8019D0B4(void);
static s32 func_8019D4EC(D_801A8668_Node *arg0);
static s32 func_80194080(D_801A8668_Node *arg0);
static s32 func_801941D4(D_801A8668_Node *arg0);
static s32 func_80194324(D_801A8668_Node *arg0);
static s32 func_80194518(D_801A8668_Node *arg0);
static s32 func_801946C0(D_801A8668_Node *arg0);
static void func_801970F8(void);
static void func_8019714C(void);
static void func_801971A0(void);
static void func_801971F4(void);
static void func_8019724C(void);
static void func_80195808(void);
static void func_80195C18(void);
static void func_801966C0(void);
static void func_8019672C(void);
static void func_80193AEC(void);
static void func_80193B58(void);
static void func_80193BC4(void);
static void func_80193C7C(void);
static void func_80193D14(void);
static void func_80193DCC(void);
static void func_80193E90(void);
static void func_80193F24(void);
s32 func_801933F0(struct EffectAttachment *arg0, MATRIX *arg1, MATRIX *arg2);
static void func_801934E0(BattleEffectSlot *arg0, D_800F05F0_Entry *arg1, func_801934E0_arg2 *arg2, u16 arg3);
static void func_80193608(BattleEffectSlot *arg0, MATRIX *arg1);
static s32 func_801938AC(D_801A8668_Node *arg0);
static s32 func_80193978(D_801A8668_Node *arg0);
static void func_80193A64(void);
static void func_80193AA8(void);
static s32 func_8019481C(D_801A8668_Node *arg0);
static void func_80194B54(void);
static void func_80194FA0(void);
static s32 func_80194C30(D_801A8668_Node *arg0);
s32 func_80195304(D_801A8668_Node *arg0);
static s32 func_80195868(D_801A8668_Node *arg0);
static s32 func_801962EC(D_801A8668_Node *arg0);
static s32 func_8019679C(D_801A8668_Node *arg0);
static s32 func_801972A4(D_801A8668_Node *arg0);
static s32 func_80196BA4(D_801A8668_Node *arg0);
static void func_80196D30(void);
static s32 func_80196E14(D_801A8668_Node *arg0);
static void func_80197F08(void);
static void func_80197F88(void);
static void func_801986F4(void);
static void func_80198FCC(void);
static void func_80199B44(void);
static void func_80199BC0(void);
static void func_8019A5AC(void);
static void func_8019B254(void);
static s32 func_8019D48C(D_801A8668_Node *arg0);
static s32 func_8019E1E8(D_801A7848_Node *arg0);

func_800B2A84_List *func_80190000(EffectAnimSet *arg0) {
    SVECTOR rot;
    D_801A7848_Node *task;
    D_801A8668_Node *node;
    s32 i;

    D_801A8678 = D_801B2F80;
    // D_801A8678 is a byte buffer that holds several kinds of data, so the records in it need casts.
    D_801A74A8 = (D_801A74A8_Struct *)(D_801A8678 + 0x2E000);
    D_801A74AC = (D_801A74A8_Struct *)(D_801A8678 + 0x2F000);
    D_801A74B0 = (D_801A74A8_Struct *)(D_801A8678 + 0x30000);
    D_801A74B4 = (D_801A74A8_Struct *)(D_801A8678 + 0x31000);
    D_801A74B8 = (D_801A74A8_Struct *)(D_801A8678 + 0x32000);
    D_801A74BC = (D_801A74A8_Struct *)(D_801A8678 + 0x33000);
    D_801A74C0 = (func_800BB368_out *)(D_801A8678 + 0x37000);
    D_801A7818 = arg0;
    D_801A781C = arg0->anims->parts->half[0].unk0;
    D_801A7820 = arg0->slot;
    func_800B2A00(&D_801A7848, D_801A7828, sizeof(D_801A7848_Node), D_801A7828_COUNT);
    task = func_800B2A84(&D_801A7848, func_8019E1E8);
    task->unkC = 0;
    func_800B2A00(&D_801A8668, D_801A7858, sizeof(D_801A8668_Node), D_801A7858_COUNT);
    node = func_800B2A84(&D_801A8668, func_8019DC00);
    node->unkC = 0;
    for (i = 0; i < D_801A74A8_COUNT; i++) {
        D_801A74A8[i].unk0 = 0;
    }
    for (i = 0; i < D_801A74AC_COUNT; i++) {
        D_801A74AC[i].unk0 = 0;
    }
    for (i = 0; i < D_801A74B0_COUNT; i++) {
        D_801A74B0[i].unk0 = 0;
    }
    for (i = 0; i < D_801A74B4_COUNT; i++) {
        D_801A74B4[i].unk0 = 0;
    }
    for (i = 0; i < D_801A74B8_COUNT; i++) {
        D_801A74B8[i].unk0 = 0;
    }
    for (i = 0; i < D_801A74BC_COUNT; i++) {
        D_801A74BC[i].unk0 = 0;
    }
    func_800BB084(D_801B2F80);
    rot.vx = 0;
    rot.vy = D_800EF2D0[D_801A781C].facing + 2048;
    rot.vz = 0;
    RotMatrix(&rot, &D_801A8688);
    func_800B37E0(D_801A7818->unk002, &D_801A8680);
    D_801A8688.t[0] = 0;
    D_801A8688.t[1] = 0;
    D_801A8688.t[2] = D_801A8680.vz;
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    ApplyMatrixSV(&D_800EF2D0[D_801A781C].mtx, &rot, &rot);
    D_801A8688.t[0] += rot.vx;
    D_801A8688.t[1] += rot.vy;
    D_801A8688.t[2] += rot.vz;
    D_801A87DC = 0;
    return &D_801A7848;
}

static void *func_80190320(func_801915C4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitTexTri *tri;
    func_80190320_prim *prim;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    i = 0;
    prim = arg3;
    cursor = arg0->unk24;
    verts = arg0->unk4;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk24 = next;
    tri = (EffectEmitTexTri *)next;
    if (count > 0) {
        do {
            do {
                gte_ldv3(&verts[tri->idx0], &verts[tri->idx1],
                         &verts[(u16)tri->idx2uv2]);
            } while (0);
            gte_rtpt();
            setlen(prim, 7);
            colour = arg0->unk20 | EFFECT_PRIM_CODE(0x24);
            prim->rgb = colour;
            if (arg0->unk1C & EFFECT_EMIT_SEMITRANS) {
                prim->rgb = colour | EFFECT_PRIM_CODE(2);
            }
            if (arg0->unk1C & EFFECT_EMIT_OPAQUE) {
                prim->rgb &= ~EFFECT_PRIM_CODE(2);
            }
            prim->uv0.word = tri->uv0 + arg0->unk18;
            prim->uv1.word = tri->uv1 + arg0->unk18;
            prim->uv2.word = (tri->idx2uv2 >> 16) + arg0->unk18;
            gte_stflg(&arg0->unk34);
            if (!(arg0->unk34 & EFFECT_GTE_OUT_OF_RANGE)) {
                gte_nclip();
                if (arg0->unk1C & EFFECT_EMIT_TPAGE_ADD) {
                    prim->uv1.h.id = prim->uv1.h.id + arg0->unk10;
                } else if (arg0->unk1C & EFFECT_EMIT_TPAGE_SET) {
                    prim->uv1.h.id = arg0->unk10;
                }
                if (arg0->unk1C & EFFECT_EMIT_CLUT_ADD) {
                    prim->uv0.h.id = prim->uv0.h.id + arg0->unk14;
                } else if (arg0->unk1C & EFFECT_EMIT_CLUT_SET) {
                    prim->uv0.h.id = arg0->unk14;
                }
                reject = 0;
                gte_stopz(&arg0->unk28);
                if (arg0->unk28 != 0 &&
                    (arg0->unk28 >= 0 || (arg0->unk1C & EFFECT_EMIT_TWO_SIDED))) {
                    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                    gte_avsz3();
                    if (prim->x0 >= EFFECT_EMIT_CLIP_X) {
                        reject = EFFECT_CLIP_X0;
                    }
                    if (prim->x1 >= EFFECT_EMIT_CLIP_X) {
                        reject |= EFFECT_CLIP_X1;
                    }
                    if (prim->x2 >= EFFECT_EMIT_CLIP_X) {
                        reject |= EFFECT_CLIP_X2;
                    }
                    if (prim->y0 >= EFFECT_EMIT_CLIP_Y) {
                        reject |= EFFECT_CLIP_Y0;
                    }
                    if (prim->y1 >= EFFECT_EMIT_CLIP_Y) {
                        reject |= EFFECT_CLIP_Y1;
                    }
                    if (prim->y2 >= EFFECT_EMIT_CLIP_Y) {
                        reject |= EFFECT_CLIP_Y2;
                    }
                    if ((reject & EFFECT_CLIP_TRI_X) != EFFECT_CLIP_TRI_X &&
                        (reject & EFFECT_CLIP_TRI_Y) != EFFECT_CLIP_TRI_Y) {
                        gte_stotz(&arg0->unk30);
                        if (arg0->unk1C & EFFECT_EMIT_DEPTH_CUE) {
                            gte_ldrgb(&prim->rgb);
                            gte_lddp(arg0->unkC);
                            gte_dpcs();
                            gte_strgb(&prim->rgb);
                        }
                        addPrim(&arg1[arg0->unk30 >> arg2], prim);
                        prim++;
                    }
                }
            }
            do {
                i++;
            } while (0);
            tri++;
        } while (i < count);
    }
    arg0->unk24 = (s32 *)tri;
    return prim;
}

static void *func_801906B4(func_801915C4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitTexQuad *quad;
    func_801906B4_prim *prim;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    u32 colour;
    u32 uv;
    s32 count;
    s32 reject;
    s32 i;

    i = 0;
    prim = arg3;
    cursor = arg0->unk24;
    verts = arg0->unk4;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk24 = next;
    quad = (EffectEmitTexQuad *)next;
    if (count > 0) {
        do {
            gte_ldv3(&verts[quad->idx0], &verts[quad->idx1],
                     &verts[quad->idx2]);
            gte_rtpt();
            setlen(prim, 9);
            colour = arg0->unk20 | EFFECT_PRIM_CODE(0x2C);
            prim->rgb = colour;
            if (arg0->unk1C & EFFECT_EMIT_SEMITRANS) {
                prim->rgb = colour | EFFECT_PRIM_CODE(2);
            }
            if (arg0->unk1C & EFFECT_EMIT_OPAQUE) {
                prim->rgb &= ~EFFECT_PRIM_CODE(2);
            }
            prim->uv0.word = quad->uv0 + arg0->unk18;
            prim->uv1.word = quad->uv1 + arg0->unk18;
            uv = quad->uv23 + (arg0->unk18 + (arg0->unk18 << 16));
            prim->uv2.word = uv;
            prim->uv3.word = uv >> 16;
            gte_stflg(&arg0->unk34);
            if (!(arg0->unk34 & EFFECT_GTE_OUT_OF_RANGE)) {
                gte_nclip();
                if (arg0->unk1C & EFFECT_EMIT_TPAGE_ADD) {
                    prim->uv1.h.id = prim->uv1.h.id + arg0->unk10;
                } else if (arg0->unk1C & EFFECT_EMIT_TPAGE_SET) {
                    prim->uv1.h.id = arg0->unk10;
                }
                if (arg0->unk1C & EFFECT_EMIT_CLUT_ADD) {
                    prim->uv0.h.id = prim->uv0.h.id + arg0->unk14;
                } else if (arg0->unk1C & EFFECT_EMIT_CLUT_SET) {
                    prim->uv0.h.id = arg0->unk14;
                }
                reject = 0;
                gte_stopz(&arg0->unk28);
                if (arg0->unk28 != 0 &&
                    (arg0->unk28 >= 0 || (arg0->unk1C & EFFECT_EMIT_TWO_SIDED))) {
                    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                    gte_ldv0(&verts[quad->idx3]);
                    gte_rtps();
                    if (prim->x0 >= EFFECT_EMIT_CLIP_X) {
                        reject = EFFECT_CLIP_X0;
                    }
                    if (prim->x1 >= EFFECT_EMIT_CLIP_X) {
                        reject |= EFFECT_CLIP_X1;
                    }
                    if (prim->x2 >= EFFECT_EMIT_CLIP_X) {
                        reject |= EFFECT_CLIP_X2;
                    }
                    if (prim->y0 >= EFFECT_EMIT_CLIP_Y) {
                        reject |= EFFECT_CLIP_Y0;
                    }
                    if (prim->y1 >= EFFECT_EMIT_CLIP_Y) {
                        reject |= EFFECT_CLIP_Y1;
                    }
                    if (prim->y2 >= EFFECT_EMIT_CLIP_Y) {
                        reject |= EFFECT_CLIP_Y2;
                    }
                    gte_stsxy(&prim->x3);
                    gte_avsz4();
                    if (prim->x3 >= EFFECT_EMIT_CLIP_X) {
                        reject |= EFFECT_CLIP_X3;
                    }
                    if (prim->y3 >= EFFECT_EMIT_CLIP_Y) {
                        reject |= EFFECT_CLIP_Y3;
                    }
                    if ((reject & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X &&
                        (reject & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                        gte_stotz(&arg0->unk30);
                        if (arg0->unk1C & EFFECT_EMIT_DEPTH_CUE) {
                            gte_ldrgb(&prim->rgb);
                            gte_lddp(arg0->unkC);
                            gte_dpcs();
                            gte_strgb(&prim->rgb);
                        }
                        addPrim(&arg1[arg0->unk30 >> arg2], prim);
                        prim++;
                    }
                }
            }
            do {
                i++;
            } while (0);
            quad++;
        } while (i < count);
    }
    arg0->unk24 = (s32 *)quad;
    return prim;
}

#ifdef NON_MATCHING
void *func_80190AA4(func_801915C4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudTexTri *tri;
    func_80190AA4_prim *prim;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    i = 0;
    prim = arg3;
    cursor = arg0->unk24;
    verts = arg0->unk4;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk24 = next;
    tri = (EffectEmitGouraudTexTri *)next;
    if (count > 0) {
        do {
            do {
                gte_ldv3(&verts[tri->idx0], &verts[tri->idx1],
                         &verts[(u16)tri->idx2uv2]);
            } while (0);
            gte_rtpt();
            setlen(prim, 9);
            colour = tri->colour0;
            *(u32 *)&arg0->unk5C[0] = colour;
            if (arg0->unk1C & EFFECT_EMIT_G_SEMITRANS) {
                *(u32 *)&arg0->unk5C[0] = colour | EFFECT_PRIM_CODE(2);
            }
            if (arg0->unk1C & EFFECT_EMIT_G_OPAQUE) {
                *(u32 *)&arg0->unk5C[0] &= ~EFFECT_PRIM_CODE(2);
            }
            prim->uv0.word = tri->uv0 + arg0->unk18;
            prim->uv1.word = tri->uv1 + arg0->unk18;
            prim->uv2.word = (tri->idx2uv2 >> 16) + arg0->unk18;
            *(u32 *)&arg0->unk5C[1] = tri->colour1;
            *(u32 *)&arg0->unk5C[2] = tri->colour2;
            gte_stflg(&arg0->unk34);
            if (!(arg0->unk34 & EFFECT_GTE_OUT_OF_RANGE)) {
                gte_nclip();
                if (arg0->unk1C & EFFECT_EMIT_TPAGE_ADD) {
                    prim->uv1.h.id = prim->uv1.h.id + arg0->unk10;
                } else if (arg0->unk1C & EFFECT_EMIT_TPAGE_SET) {
                    prim->uv1.h.id = arg0->unk10;
                }
                if (arg0->unk1C & EFFECT_EMIT_CLUT_ADD) {
                    prim->uv0.h.id = prim->uv0.h.id + arg0->unk14;
                } else if (arg0->unk1C & EFFECT_EMIT_CLUT_SET) {
                    prim->uv0.h.id = arg0->unk14;
                }
                reject = 0;
                gte_stopz(&arg0->unk28);
                if (arg0->unk28 != 0 &&
                    (arg0->unk28 >= 0 || (arg0->unk1C & EFFECT_EMIT_G_TWO_SIDED))) {
                    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                    gte_avsz3();
                    if (prim->x0 >= EFFECT_EMIT_CLIP_X) {
                        reject = EFFECT_CLIP_X0;
                    }
                    if (prim->x1 >= EFFECT_EMIT_CLIP_X) {
                        reject |= EFFECT_CLIP_X1;
                    }
                    if (prim->x2 >= EFFECT_EMIT_CLIP_X) {
                        reject |= EFFECT_CLIP_X2;
                    }
                    if (prim->y0 >= EFFECT_EMIT_CLIP_Y) {
                        reject |= EFFECT_CLIP_Y0;
                    }
                    if (prim->y1 >= EFFECT_EMIT_CLIP_Y) {
                        reject |= EFFECT_CLIP_Y1;
                    }
                    if (prim->y2 >= EFFECT_EMIT_CLIP_Y) {
                        reject |= EFFECT_CLIP_Y2;
                    }
                    if ((reject & EFFECT_CLIP_TRI_X) != EFFECT_CLIP_TRI_X &&
                        (reject & EFFECT_CLIP_TRI_Y) != EFFECT_CLIP_TRI_Y) {
                        gte_stotz(&arg0->unk30);
                        *(u32 *)&arg0->unk58 = arg0->unk20;
                        arg0->unk5C[0].r = arg0->unk5C[0].r * arg0->unk58.r >> 7;
                        arg0->unk5C[0].g = arg0->unk5C[0].g * arg0->unk58.g >> 7;
                        arg0->unk5C[0].b = arg0->unk5C[0].b * arg0->unk58.b >> 7;
                        arg0->unk5C[1].r = arg0->unk5C[1].r * arg0->unk58.r >> 7;
                        arg0->unk5C[1].g = arg0->unk5C[1].g * arg0->unk58.g >> 7;
                        arg0->unk5C[1].b = arg0->unk5C[1].b * arg0->unk58.b >> 7;
                        arg0->unk5C[2].r = arg0->unk5C[2].r * arg0->unk58.r >> 7;
                        arg0->unk5C[2].g = arg0->unk5C[2].g * arg0->unk58.g >> 7;
                        arg0->unk5C[2].b = arg0->unk5C[2].b * arg0->unk58.b >> 7;
                        if (arg0->unk1C & EFFECT_EMIT_G_DEPTH_CUE) {
                            gte_ldrgb3(&arg0->unk5C[1], &arg0->unk5C[2], &arg0->unk5C[0]);
                            gte_lddp(arg0->unkC);
                            gte_dpct();
                            gte_strgb3(&prim->rgb1, &prim->rgb2, &prim->rgb0);
                        } else {
                            prim->rgb0 = *(u32 *)&arg0->unk5C[0];
                            prim->rgb1 = *(u32 *)&arg0->unk5C[1];
                            prim->rgb2 = *(u32 *)&arg0->unk5C[2];
                        }
                        addPrim(&arg1[arg0->unk30 >> arg2], prim);
                        prim++;
                    }
                }
            }
            do {
                i++;
            } while (0);
            tri++;
        } while (i < count);
    }
    arg0->unk24 = (s32 *)tri;
    return prim;
}
#else
INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80190AA4);
#endif

static void *func_80190FB4(func_801915C4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudTexQuad *quad;
    func_80190FB4_prim *prim;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    u32 colour;
    u32 uv;
    s32 count;
    s32 reject;
    s32 i;

    i = 0;
    prim = arg3;
    cursor = arg0->unk24;
    verts = arg0->unk4;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk24 = next;
    quad = (EffectEmitGouraudTexQuad *)next;
    if (count > 0) {
        do {
            gte_ldv3(&verts[quad->idx0], &verts[quad->idx1],
                     &verts[quad->idx2]);
            gte_rtpt();
            setlen(prim, 12);
            colour = quad->colour0;
            *(u32 *)&arg0->unk5C[0] = colour;
            if (arg0->unk1C & EFFECT_EMIT_G_SEMITRANS) {
                *(u32 *)&arg0->unk5C[0] = colour | EFFECT_PRIM_CODE(2);
            }
            if (arg0->unk1C & EFFECT_EMIT_G_OPAQUE) {
                *(u32 *)&arg0->unk5C[0] &= ~EFFECT_PRIM_CODE(2);
            }
            prim->uv0.word = quad->uv0 + arg0->unk18;
            prim->uv1.word = quad->uv1 + arg0->unk18;
            uv = quad->uv23 + (arg0->unk18 + (arg0->unk18 << 16));
            prim->uv2.word = uv;
            prim->uv3.word = uv >> 16;
            *(u32 *)&arg0->unk5C[1] = quad->colour1;
            *(u32 *)&arg0->unk5C[2] = quad->colour2;
            *(u32 *)&arg0->unk5C[3] = quad->colour3;
            gte_stflg(&arg0->unk34);
            if (!(arg0->unk34 & EFFECT_GTE_OUT_OF_RANGE)) {
                gte_nclip();
                if (arg0->unk1C & EFFECT_EMIT_TPAGE_ADD) {
                    prim->uv1.h.id = prim->uv1.h.id + arg0->unk10;
                } else if (arg0->unk1C & EFFECT_EMIT_TPAGE_SET) {
                    prim->uv1.h.id = arg0->unk10;
                }
                if (arg0->unk1C & EFFECT_EMIT_CLUT_ADD) {
                    prim->uv0.h.id = prim->uv0.h.id + arg0->unk14;
                } else if (arg0->unk1C & EFFECT_EMIT_CLUT_SET) {
                    prim->uv0.h.id = arg0->unk14;
                }
                reject = 0;
                gte_stopz(&arg0->unk28);
                if (arg0->unk28 != 0 &&
                    (arg0->unk28 >= 0 || (arg0->unk1C & EFFECT_EMIT_G_TWO_SIDED))) {
                    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                    gte_ldv0(&verts[quad->idx3]);
                    gte_rtps();
                    if (prim->x0 >= EFFECT_EMIT_CLIP_X) {
                        reject = EFFECT_CLIP_X0;
                    }
                    if (prim->x1 >= EFFECT_EMIT_CLIP_X) {
                        reject |= EFFECT_CLIP_X1;
                    }
                    if (prim->x2 >= EFFECT_EMIT_CLIP_X) {
                        reject |= EFFECT_CLIP_X2;
                    }
                    if (prim->y0 >= EFFECT_EMIT_CLIP_Y) {
                        reject |= EFFECT_CLIP_Y0;
                    }
                    if (prim->y1 >= EFFECT_EMIT_CLIP_Y) {
                        reject |= EFFECT_CLIP_Y1;
                    }
                    if (prim->y2 >= EFFECT_EMIT_CLIP_Y) {
                        reject |= EFFECT_CLIP_Y2;
                    }
                    gte_stsxy(&prim->x3);
                    gte_avsz4();
                    if (prim->x3 >= EFFECT_EMIT_CLIP_X) {
                        reject |= EFFECT_CLIP_X3;
                    }
                    if (prim->y3 >= EFFECT_EMIT_CLIP_Y) {
                        reject |= EFFECT_CLIP_Y3;
                    }
                    if ((reject & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X &&
                        (reject & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                        gte_stotz(&arg0->unk30);
                        *(u32 *)&arg0->unk58 = arg0->unk20;
                        arg0->unk5C[0].r = arg0->unk5C[0].r * arg0->unk58.r >> 7;
                        arg0->unk5C[0].g = arg0->unk5C[0].g * arg0->unk58.g >> 7;
                        arg0->unk5C[0].b = arg0->unk5C[0].b * arg0->unk58.b >> 7;
                        arg0->unk5C[1].r = arg0->unk5C[1].r * arg0->unk58.r >> 7;
                        arg0->unk5C[1].g = arg0->unk5C[1].g * arg0->unk58.g >> 7;
                        arg0->unk5C[1].b = arg0->unk5C[1].b * arg0->unk58.b >> 7;
                        arg0->unk5C[2].r = arg0->unk5C[2].r * arg0->unk58.r >> 7;
                        arg0->unk5C[2].g = arg0->unk5C[2].g * arg0->unk58.g >> 7;
                        arg0->unk5C[2].b = arg0->unk5C[2].b * arg0->unk58.b >> 7;
                        arg0->unk5C[3].r = arg0->unk5C[3].r * arg0->unk58.r >> 7;
                        arg0->unk5C[3].g = arg0->unk5C[3].g * arg0->unk58.g >> 7;
                        arg0->unk5C[3].b = arg0->unk5C[3].b * arg0->unk58.b >> 7;
                        if (arg0->unk1C & EFFECT_EMIT_G_DEPTH_CUE) {
                            gte_ldrgb3(&arg0->unk5C[1], &arg0->unk5C[2], &arg0->unk5C[3]);
                            gte_lddp(arg0->unkC);
                            gte_dpct();
                            gte_strgb3(&prim->rgb1, &prim->rgb2, &prim->rgb3);
                            gte_ldrgb(&arg0->unk5C[0]);
                            gte_dpcs();
                            gte_strgb(&prim->rgb0);
                        } else {
                            prim->rgb0 = *(u32 *)&arg0->unk5C[0];
                            prim->rgb1 = *(u32 *)&arg0->unk5C[1];
                            prim->rgb2 = *(u32 *)&arg0->unk5C[2];
                            prim->rgb3 = *(u32 *)&arg0->unk5C[3];
                        }
                        addPrim(&arg1[arg0->unk30 >> arg2], prim);
                        prim++;
                    }
                }
            }
            do {
                i++;
            } while (0);
            quad++;
        } while (i < count);
    }
    arg0->unk24 = (s32 *)quad;
    return prim;
}

void *func_801915C4(func_801915C4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    if (!(arg0->unk1C & EFFECT_EMIT_UNK2000)) {
        arg0->unk4 = (u32 *)(arg0->unk0 + 2);
    }
    arg0->unk24 = (s32 *)((u8 *)arg0->unk0 + arg0->unk0[0]);
    if (!(arg0->unk1C & EFFECT_EMIT_UNK1000)) {
        arg0->unk18 = 0;
    }
    gte_SetFarColor(arg0->unk8.r, arg0->unk8.g, arg0->unk8.b);

    arg0->unk24 += 2;
    if (*arg0->unk24 != 0) {
        arg3 = func_80190320(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801906B4(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }

    arg0->unk24 += 2;
    if (*arg0->unk24 != 0) {
        arg3 = func_80190AA4(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_80190FB4(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    return arg3;
}

static s32 func_80191748(s16 **arg0) {
    s32 value;

    value = *(*arg0)++;
    if (value < 0) {
        value = D_801A8DF6[-value];
    }
    return value;
}

void func_8019177C(s16 **arg0, SVECTOR *arg1) {
    arg1->vx = *(*arg0)++ * D_801A8EFC;
    arg1->vy = *(*arg0)++;
    arg1->vz = *(*arg0)++;
}

s32 func_801917CC(s32 arg0, s32 arg1) {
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

static s32 func_801918C4(func_801918C4_arg0 *arg0) {
    MATRIX m;
    VECTOR unused; // never used, but the stack frame only has the original's size with it
    func_801918C4_work *work;
    SVECTOR *other;
    VECTOR *delta;
    func_800C71D8_arg1 *points;
    s32 i;
    s32 count;
    s32 value;
    u16 command;

    work = func_800B3698(sizeof(func_801918C4_work));
    other = &work->unk8;
    delta = &work->unk10;
    points = &work->unk20;
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        if (arg0->unkC == 0) {
            D_801A8E18.unk2 = D_801A8E88.unk2 = 0;
        }
        while (D_801A8E18.unk2 == 0 || D_801A8E88.unk2 == 0) {
            command = *arg0->unk14++;
            if (command & FUNC_801918C4_FLAG_40) {
                D_801A8EF4 = &D_801A8E18;
                D_801A8EF8 = &D_801A8E88;
            } else {
                D_801A8EF4 = &D_801A8E88;
                D_801A8EF8 = &D_801A8E18;
            }
            D_801A8EF4->unk0 = command & ~(FUNC_801918C4_FLAG_40 | FUNC_801918C4_FLAG_80);
            switch (D_801A8EF4->unk0) {
            case 0:
                D_801A8EF4->unk2 = func_80191748(&arg0->unk14);
                break;
            case 1:
                func_8019177C(&arg0->unk14, &D_801A8EF4->unk10);
                break;
            case 2:
                D_801A8EF4->unk2 = func_80191748(&arg0->unk14);
                func_8019177C(&arg0->unk14, &work->unk0);
                D_801A8EF4->unk20.vx = (work->unk0.vx - D_801A8EF4->unk10.vx) / D_801A8EF4->unk2;
                D_801A8EF4->unk20.vy = (work->unk0.vy - D_801A8EF4->unk10.vy) / D_801A8EF4->unk2;
                D_801A8EF4->unk20.vz = (work->unk0.vz - D_801A8EF4->unk10.vz) / D_801A8EF4->unk2;
                break;
            case 3:
                D_801A8EF4->unk2 = func_80191748(&arg0->unk14);
                D_801A8EF4->unk28 = *arg0->unk14++;
                D_801A8EF4->unk8 = ONE / D_801A8EF4->unk2;
                D_801A8EF4->unk4 = 0;
                D_801A8EF4->unk18.vx = D_801A8EF4->unk10.vx;
                D_801A8EF4->unk18.vy = D_801A8EF4->unk10.vy;
                D_801A8EF4->unk18.vz = D_801A8EF4->unk10.vz;
                func_8019177C(&arg0->unk14, &work->unk0);
                D_801A8EF4->unk20.vx = work->unk0.vx - D_801A8EF4->unk10.vx;
                D_801A8EF4->unk20.vy = work->unk0.vy - D_801A8EF4->unk10.vy;
                D_801A8EF4->unk20.vz = work->unk0.vz - D_801A8EF4->unk10.vz;
                break;
            case 4:
                D_801A8EF4->unk2 = func_80191748(&arg0->unk14);
                // The script word goes through i because the code doesn't match with another local.
                i = *arg0->unk14++;
                D_801A8EF4->unk28 = i & 0xFFF0;
                D_801A8EF4->unk2A = i & 0xF;
                D_801A8EF4->unk8 = ONE / D_801A8EF4->unk2;
                D_801A8EF4->unk4 = 0;
                D_801A8EF4->unk2C[0] = D_801A8EF4->unk10;
                for (i = 1; i <= D_801A8EF4->unk2A; i++) {
                    func_8019177C(&arg0->unk14, &D_801A8EF4->unk2C[i]);
                }
                break;
            case 5:
                work->unk0.vx = D_801A8EF8->unk10.vx - D_801A8EF4->unk10.vx;
                work->unk0.vy = D_801A8EF8->unk10.vy - D_801A8EF4->unk10.vy;
                work->unk0.vz = D_801A8EF8->unk10.vz - D_801A8EF4->unk10.vz;
                value = work->unk0.vx * work->unk0.vx + work->unk0.vy * work->unk0.vy + work->unk0.vz * work->unk0.vz;
                D_801A8EF4->unk4 = SquareRoot0(value);
                D_801A8EF4->unk18 = D_801A8EF4->unk10;
                D_801A8EF4->unk2 = func_80191748(&arg0->unk14);
                func_8019177C(&arg0->unk14, &work->unk0);
                D_801A8EF4->unk20.vx = (work->unk0.vx - D_801A8EF4->unk10.vx) / D_801A8EF4->unk2;
                D_801A8EF4->unk20.vy = (work->unk0.vy - D_801A8EF4->unk10.vy) / D_801A8EF4->unk2;
                D_801A8EF4->unk20.vz = (work->unk0.vz - D_801A8EF4->unk10.vz) / D_801A8EF4->unk2;
                switch (D_801A8EF8->unk0) {
                case 2:
                    other->vx = D_801A8EF8->unk10.vx + D_801A8EF8->unk20.vx * D_801A8EF4->unk2;
                    other->vy = D_801A8EF8->unk10.vy + D_801A8EF8->unk20.vy * D_801A8EF4->unk2;
                    other->vz = D_801A8EF8->unk10.vz + D_801A8EF8->unk20.vz * D_801A8EF4->unk2;
                    break;
                case 3:
                    other->vx = D_801A8EF8->unk18.vx + D_801A8EF8->unk20.vx;
                    other->vy = D_801A8EF8->unk18.vy + D_801A8EF8->unk20.vy;
                    other->vz = D_801A8EF8->unk18.vz + D_801A8EF8->unk20.vz;
                    break;
                case 4:
                    *other = D_801A8EF4->unk2C[D_801A8EF4->unk2A];
                    break;
                default:
                    *other = D_801A8EF8->unk10;
                    break;
                }
                work->unk0.vx -= other->vx;
                work->unk0.vy -= other->vy;
                work->unk0.vz -= other->vz;
                value = work->unk0.vx * work->unk0.vx + work->unk0.vy * work->unk0.vy + work->unk0.vz * work->unk0.vz;
                D_801A8EF4->unk8 = (SquareRoot0(value) - D_801A8EF4->unk4) / D_801A8EF4->unk2;
                break;
            case 6:
                D_800FA500 = *arg0->unk14++;
                break;
            case 7:
                D_801A8EF4->unk2 = func_80191748(&arg0->unk14);
                D_801A8EF4->unk4 = *arg0->unk14++ - D_800FA500;
                D_801A8EF4->unk28 = D_800FA500;
                D_801A8EF4->unk8 = D_801A8EF4->unk2;
                break;
            case 8:
                D_800F02A0 = *arg0->unk14++ * D_801A8EFC;
                break;
            case 9:
                D_801A8EF4->unk2 = func_80191748(&arg0->unk14);
                D_801A8EF4->unk4 = *arg0->unk14++ * D_801A8EFC - D_800F02A0;
                D_801A8EF4->unk28 = D_800F02A0;
                D_801A8EF4->unk8 = D_801A8EF4->unk2;
                break;
            case 10:
                D_801A8EF4->unk10 = (command & FUNC_801918C4_FLAG_40) ? D_800E3D70 : D_800E3D78;
                TransposeMatrix(arg0->unk18, &m);
                D_801A8EF4->unk10.vx -= arg0->unk18->t[0];
                D_801A8EF4->unk10.vy -= arg0->unk18->t[1];
                D_801A8EF4->unk10.vz -= arg0->unk18->t[2];
                ApplyMatrixSV(&m, &D_801A8EF4->unk10, &D_801A8EF4->unk10);
                break;
            default:
                func_800B36B8(sizeof(func_801918C4_work));
                return 2;
            }
        }
        D_801A8EF4 = &D_801A8E18;
        D_801A8EF8 = &D_801A8E88;
        for (i = 0; i < 2; i++) {
            switch (D_801A8EF4->unk0) {
            case 0:
            case 1:
                break;
            case 2:
                D_801A8EF4->unk10.vx += D_801A8EF4->unk20.vx;
                D_801A8EF4->unk10.vy += D_801A8EF4->unk20.vy;
                D_801A8EF4->unk10.vz += D_801A8EF4->unk20.vz;
                break;
            case 3:
                D_801A8EF4->unk4 += D_801A8EF4->unk8;
                value = func_801917CC(D_801A8EF4->unk4, D_801A8EF4->unk28);
                D_801A8EF4->unk10.vx = D_801A8EF4->unk18.vx + (D_801A8EF4->unk20.vx * value >> 12);
                D_801A8EF4->unk10.vy = D_801A8EF4->unk18.vy + (D_801A8EF4->unk20.vy * value >> 12);
                D_801A8EF4->unk10.vz = D_801A8EF4->unk18.vz + (D_801A8EF4->unk20.vz * value >> 12);
                break;
            case 4:
                D_801A8EF4->unk4 += D_801A8EF4->unk8;
                value = func_801917CC(D_801A8EF4->unk4, D_801A8EF4->unk28);
                count = D_801A8EF4->unk2A + 1;
                func_800C7134(count, D_801A8EF4->unk2C, points->unk0);
                func_800C71D8(count, points, &D_801A8EF4->unk10, value);
                break;
            case 5:
                D_801A8EF4->unk18.vx += D_801A8EF4->unk20.vx;
                D_801A8EF4->unk18.vy += D_801A8EF4->unk20.vy;
                D_801A8EF4->unk18.vz += D_801A8EF4->unk20.vz;
                D_801A8EF4->unk4 += D_801A8EF4->unk8;
                delta->vx = D_801A8EF8->unk10.vx - D_801A8EF4->unk18.vx;
                delta->vy = D_801A8EF8->unk10.vy - D_801A8EF4->unk18.vy;
                delta->vz = D_801A8EF8->unk10.vz - D_801A8EF4->unk18.vz;
                VectorNormalS(delta, &work->unk0);
                D_801A8EF4->unk10.vx = D_801A8EF8->unk10.vx - (work->unk0.vx * D_801A8EF4->unk4 >> 12);
                D_801A8EF4->unk10.vy = D_801A8EF8->unk10.vy - (work->unk0.vy * D_801A8EF4->unk4 >> 12);
                D_801A8EF4->unk10.vz = D_801A8EF8->unk10.vz - (work->unk0.vz * D_801A8EF4->unk4 >> 12);
                break;
            case 7:
                count = D_801A8EF4->unk4 * (D_801A8EF4->unk8 - D_801A8EF4->unk2 + 1) / D_801A8EF4->unk8;
                D_800FA500 = D_801A8EF4->unk28 + count;
                break;
            case 9:
                count = D_801A8EF4->unk4 * (D_801A8EF4->unk8 - D_801A8EF4->unk2 + 1) / D_801A8EF4->unk8;
                D_800F02A0 = D_801A8EF4->unk28 + count;
                break;
            }
            D_801A8EF4->unk2--;
            D_801A8EF4 = &D_801A8E88;
            D_801A8EF8 = &D_801A8E18;
        }
    }
    D_801A8F00 = D_800E3D70;
    D_801A8F08 = D_800E3D78;
    ApplyMatrixSV(arg0->unk18, &D_801A8E18.unk10, &work->unk0);
    work->unk0.vx += arg0->unk18->t[0];
    work->unk0.vy += arg0->unk18->t[1];
    work->unk0.vz += arg0->unk18->t[2];
    ApplyMatrixSV(arg0->unk18, &D_801A8E88.unk10, other);
    other->vx += arg0->unk18->t[0];
    other->vy += arg0->unk18->t[1];
    other->vz += arg0->unk18->t[2];
    D_800E3D70 = work->unk0;
    D_800E3D78 = *other;
    func_800B36B8(sizeof(func_801918C4_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        // Returning here as well keeps the instructions the same as the original's.
        return 0;
    }
    return 0;
}

void func_801927A4(s16 *arg0, MATRIX *arg1, BattleEffectSlot *arg2) {
    func_801918C4_arg0 *task;

    task = func_800B2A84(&D_801A8668, func_801918C4);
    task->unkC = 0;
    task->unkE = 0;
    task->unk14 = arg0;
    task->unk18 = arg1;
    task->unk1C = arg2;
    D_801A8EFC = 1;
}

void func_80192814(struct EffectAttachment *arg0) {
    func_80192814_skeleton *skeleton;
    EffectJoint *joint;
    EffectJoint *parent;
    EffectJoint *entries;
    func_80192814_work *work;
    MATRIX matrices[FUNC_80192814_COUNT];
    VECTOR vectors[FUNC_80192814_COUNT];
    s16 scale;
    s32 i;
    s32 j;

    work = func_800B3698(sizeof(func_80192814_work));
    skeleton = (func_80192814_skeleton *)arg0->mesh->skeleton;
    entries = skeleton->entries;
    if (!(skeleton->unk0.hw & FUNC_80192814_UNK_100)) {
        for (i = 0; i < skeleton->unk0.b; i++) {
            joint = &entries[i];
            RotMatrixYXZ(&joint->unk004, &work->unk0);
            if (joint->unk000 == -1) {
                scale = skeleton->unk2;
                work->unk40.vz = scale;
                work->unk40.vy = scale;
                work->unk40.vx = scale;
                ScaleMatrix(&work->unk0, &work->unk40);
                joint->mtx = work->unk0;
                joint->mtx.t[0] = (skeleton->unk8 * skeleton->unk2) >> 8;
                joint->mtx.t[1] = (skeleton->unkA * skeleton->unk2) >> 8;
                joint->mtx.t[2] = (skeleton->unkC * skeleton->unk2) >> 8;
            } else {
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
            j = joint->unk000;
            if (j == -1) {
                scale = skeleton->unk2;
                work->unk40.vz = scale;
                work->unk40.vy = scale;
                work->unk40.vx = scale;
                func_800BC3B8(&work->unk0, &work->unk40, &matrices[i]);
                vectors[i].vx = joint->unk004.pad * 4;
                vectors[i].vy = joint->unk00C * 4;
                vectors[i].vz = joint->unk00E * 4;
                func_800BC3B8(&matrices[i], &vectors[i], &joint->mtx);
                joint->mtx.t[0] = (skeleton->unk8 * skeleton->unk2) >> 8;
                joint->mtx.t[1] = (skeleton->unkA * skeleton->unk2) >> 8;
                joint->mtx.t[2] = (skeleton->unkC * skeleton->unk2) >> 8;
            } else {
                parent = &entries[j];
                work->unk50.vx = 0;
                work->unk50.vy = 0;
                work->unk50.vz = parent->unk002;
                ApplyMatrix(&parent->mtx, &work->unk50, &work->unk40);
                joint->mtx.t[0] = work->unk40.vx + parent->mtx.t[0];
                joint->mtx.t[1] = work->unk40.vy + parent->mtx.t[1];
                joint->mtx.t[2] = work->unk40.vz + parent->mtx.t[2];
                MulMatrix0(&matrices[j], &work->unk0, &matrices[i]);
                vectors[i].vx = (vectors[j].vx * joint->unk004.pad) >> 10;
                vectors[i].vy = (vectors[j].vy * joint->unk00C) >> 10;
                vectors[i].vz = (vectors[j].vz * joint->unk00E) >> 10;
                func_800BC3B8(&matrices[i], &vectors[i], &joint->mtx);
            }
        }
    }
    func_800B36B8(sizeof(func_80192814_work));
}

s16 func_80192BC8(func_80192C3C_arg0 *arg0, s16 arg1) {
    u8 *ptr = arg0->unk0;
    s32 bitIndex = arg0->unk4;
    s32 next = bitIndex + arg1;
    s32 value = ((ptr[0] | (ptr[1] << 8) | (ptr[2] << 16)) >> bitIndex) & ~(-1 << arg1);

    arg0->unk0 = ptr + (next >> 3);
    arg0->unk4 = next & 7;

    // The cast is needed for the match; it sign-extends the field.
    return (s16)(value << (16 - arg1)) >> (16 - arg1);
}

s16 func_80192C3C(func_80192C3C_arg0 *arg0) {
    u8 *ptr = arg0->unk0;
    s32 bitIndex = arg0->unk4;
    s32 bits = ((ptr[0] | (ptr[1] << 8)) >> bitIndex) & 3;
    s32 nextIndex;

    if (bitIndex < 6) {
        nextIndex = bitIndex + 2;
    } else {
        arg0->unk0 = ptr + 1;
        nextIndex = (arg0->unk4 + 2) & 7;
    }
    arg0->unk4 = nextIndex;
    return func_80192BC8(arg0, D_801A77D0[bits]);
}

s16 func_80192CB8(func_80192C3C_arg0 *arg0) {
    u8 *ptr = arg0->unk0;
    s32 bitIndex = arg0->unk4;
    s32 bits = ptr[0] & (1 << bitIndex);
    s32 nextIndex;

    if (bitIndex < 7) {
        arg0->unk4 = bitIndex + 1;
    } else {
        arg0->unk0 = ptr + 1;
        arg0->unk4 = 0;
    }
    if (bits == 0) {
        return 0;
    }
    ptr = arg0->unk0;
    bitIndex = arg0->unk4;
    bits = ((ptr[0] | (ptr[1] << 8)) >> bitIndex) & 3;
    if (bitIndex < 6) {
        nextIndex = bitIndex + 2;
    } else {
        arg0->unk0 = ptr + 1;
        nextIndex = (arg0->unk4 + 2) & 7;
    }
    arg0->unk4 = nextIndex;
    return func_80192BC8(arg0, D_801A77D4[bits]);
}

s16 func_80192D78(func_80192C3C_arg0 *arg0) {
    u8 *ptr = arg0->unk0;
    s32 bitIndex = arg0->unk4;
    s32 bits = ptr[0] & (1 << bitIndex);

    if (bitIndex < 7) {
        arg0->unk4 = bitIndex + 1;
    } else {
        arg0->unk0 = ptr + 1;
        arg0->unk4 = 0;
    }
    if (bits == 0) {
        return 0x400;
    }
    return func_80192BC8(arg0, 16) + 0x400;
}

s32 func_80192DEC(struct EffectAttachment *arg0, struct EffectAttachment_unk00C *arg1) {
    func_80192DEC_skeleton *skeleton;
    func_80192DEC_joint *joints;
    func_80192C3C_arg0 *stream;
    EffectMesh *mesh;
    u8 *base;
    u8 *start;
    s32 i;
    s32 j;
    func_80192DEC_arg1 *state;

    if (arg1->unk6 >= arg1->unk7) {
        return 1;
    }
    stream = func_800B3698(8);
    mesh = arg0->mesh;
    base = mesh->unk008;
    start = base + ((u32 *)base)[arg1->unk0.b + 1];
    skeleton = (func_80192DEC_skeleton *)mesh->skeleton;
    stream->unk0 = start + arg1->unk0.half.unk2;
    stream->unk4 = arg1->unk4;
    joints = skeleton->unk10;
    for (i = 0; i < ((arg1->unk0.hw >> 9) & 1) + 1; i++) {
        if (!(arg1->unk0.hw & EFFECTATTACHMENT_UNK00C_UNK0_FLAG_100) || arg1->unk6 == 0) {
            skeleton->unk8 += func_80192C3C(stream);
            skeleton->unkA += func_80192C3C(stream);
            skeleton->unkC += func_80192C3C(stream);
            if (!((skeleton->unk0.bits.unk0_8 = func_80192BC8(stream, 1)) & 1)) {
                for (j = 0; j < skeleton->unk0.b; j++) {
                    joints[j].unk4 += func_80192CB8(stream);
                    joints[j].unk6 += func_80192CB8(stream);
                    joints[j].unk8 += func_80192CB8(stream);
                }
            } else {
                for (j = 0; j < skeleton->unk0.b; j++) {
                    joints[j].unk4 += func_80192CB8(stream);
                    joints[j].unk6 += func_80192CB8(stream);
                    joints[j].unk8 += func_80192CB8(stream);
                    joints[j].unkA = func_80192D78(stream);
                    joints[j].unkC = func_80192D78(stream);
                    joints[j].unkE = func_80192D78(stream);
                }
            }
        } else {
            skeleton->unk8 += func_80192C3C(stream) / 2;
            skeleton->unkA += func_80192C3C(stream) / 2;
            skeleton->unkC += func_80192C3C(stream) / 2;
            if (!((skeleton->unk0.bits.unk0_8 = func_80192BC8(stream, 1)) & 1)) {
                for (j = 0; j < skeleton->unk0.b; j++) {
                    joints[j].unk4 += func_80192CB8(stream) / 2;
                    joints[j].unk6 += func_80192CB8(stream) / 2;
                    joints[j].unk8 += func_80192CB8(stream) / 2;
                }
            } else {
                for (j = 0; j < skeleton->unk0.b; j++) {
                    joints[j].unk4 += func_80192CB8(stream) / 2;
                    joints[j].unk6 += func_80192CB8(stream) / 2;
                    joints[j].unk8 += func_80192CB8(stream) / 2;
                    joints[j].unkA = func_80192D78(stream);
                    joints[j].unkC = func_80192D78(stream);
                    joints[j].unkE = func_80192D78(stream);
                }
            }
        }
        arg1->unk6++;
        if (arg1->unk6 >= arg1->unk7) {
            break;
        }
    }
    if (!(arg1->unk0.hw & EFFECTATTACHMENT_UNK00C_UNK0_FLAG_100) ||
        (arg1->unk0.hw & (EFFECTATTACHMENT_UNK00C_UNK0_FLAG_100 | EFFECTATTACHMENT_UNK00C_UNK0_FLAG_400 | EFFECTATTACHMENT_UNK00C_UNK0_FLAG_800)) == EFFECTATTACHMENT_UNK00C_UNK0_FLAG_100) {
        arg1->unk0.half.unk2 = stream->unk0 - start;
        arg1->unk4 = stream->unk4;
    }
    state = (func_80192DEC_arg1 *)arg1;
    state->unk0_10 = (state->unk0_10 + 1) & 1;
    func_80192814(arg0);
    func_800B36B8(8);
    return 0;
}

void func_8019331C(struct EffectAttachment *arg0, struct EffectAttachment_unk00C *arg1, s16 arg2) {
    func_8019331C_skeleton *skeleton;
    func_8019331C_joint *joints;
    u8 *base;
    s32 offset;
    s32 i;

    base = arg0->mesh->unk008;
    offset = ((u32 *)base)[arg2 + 1];
    arg1->unk0.b = arg2;
    arg1->unk6 = 0;
    arg1->unk7 = base[offset];
    arg1->unk0.half.unk2 = 1;
    arg1->unk4 = 0;
    arg1->unk0.hw &= ~(EFFECTATTACHMENT_UNK00C_UNK0_FLAG_400 | EFFECTATTACHMENT_UNK00C_UNK0_FLAG_800);
    if (arg1->unk0.hw & EFFECTATTACHMENT_UNK00C_UNK0_FLAG_100) {
        arg1->unk7 = (arg1->unk7 - 1) * 2 + 1;
    }
    skeleton = (func_8019331C_skeleton *)arg0->mesh->skeleton;
    skeleton->unk8 = 0;
    skeleton->unkA = 0;
    skeleton->unkC = 0;
    for (i = 0; i < skeleton->unk0; i++) {
        joints = skeleton->unk14;
        joints[i].unk4 = 0;
        joints[i].unk2 = 0;
        joints[i].unk0 = 0;
    }
    func_80192DEC(arg0, arg1);
}

#ifdef NON_MATCHING
s32 func_801933F0(struct EffectAttachment *arg0, MATRIX *arg1, MATRIX *arg2) {
    EffectSkeleton *skeleton;
    MATRIX *mtx;
    s32 mask;
    s32 i;

    skeleton = arg0->mesh->skeleton;
    mask = 0;
    for (i = 0; i < skeleton->count; i++) {
        mtx = &skeleton->joints[i].mtx;
        CompMatrix(arg2, mtx, mtx);
        if (mtx->t[2] < -32000) {
            mtx->t[2] = -32000;
            mask |= D_801A77D8[i];
        } else if (mtx->t[2] > 32000) {
            mtx->t[2] = 32000;
            mask |= D_801A77D8[i];
        }
        CompMatrix(arg1, mtx, mtx);
    }
    return mask;
}
#else
INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_801933F0);
#endif

static void func_801934E0(BattleEffectSlot *arg0, D_800F05F0_Entry *arg1, func_801934E0_arg2 *arg2, u16 arg3) {
    EffectMesh *mesh = &arg1->unkC.mesh;

    arg0->flags = BATTLE_SLOT_FLAG_UNK02;
    arg0->unk028.word = 0x808080;
    arg0->unk7 = 0;
    arg0->unk060.unk001 = 0;
    arg0->unk060.unk000 = 0;
    arg0->unk060.mesh = arg0->unk060.unk008 = mesh;
    arg0->unk078 = NULL;
    arg0->unk07C = -1;
    arg0->unk084 = (u8 *)arg1;
    mesh->skeleton = (EffectSkeleton *)((u8 *)arg2 + arg2->unk4);
    mesh->parts = (u32 *)((u8 *)arg2 + arg2->unk8);
    mesh->unk008 = (u8 *)arg2 + arg2->unkC;
    arg1->unk2 = arg3;
    arg1->unk30 = (u8 *)arg2 + arg2->unk10;
}

static void func_80193564(BattleEffectSlot *arg0, s16 arg1) {
    func_8019331C(&arg0->unk060, &arg0->unk060.unk00C, arg1);
}

static void func_80193594(BattleEffectSlot *arg0) {
    if (func_80192DEC(&arg0->unk060, &arg0->unk060.unk00C) == 1 && !(arg0->flags & BATTLE_SLOT_FLAG_UNK01)) {
        func_8019331C(&arg0->unk060, &arg0->unk060.unk00C, arg0->unk060.unk00C.unk0.b);
    }
}

static void func_80193608(BattleEffectSlot *arg0, MATRIX *arg1) {
    struct EffectAttachment *attach;
    func_80193608_work *work = func_800B3698(sizeof(func_80193608_work));
    s32 mask;

    attach = &arg0->unk060;
    mask = func_801933F0(attach, arg1, &arg0->mtx);
    work->unk20.unk04 = D_801A74C0;
    work->unk20.unk18 = 320;
    work->unk20.unk14 = 0;
    work->unk20.unk16 = 0;
    work->unk20.unk1A = 216;
    work->unk20.unk10 = D_800FA4FC;
    *(s32 *)&work->unk20.unk1C.cv = *(s32 *)&arg0->unk028.cv;
    *(s32 *)&work->unk20.unk28 = 0;
    work->unk20.unk24 = 0;
    work->unk20.unk20 = arg0->unk07C ^ mask;
    D_800FA5F0 = func_800BB1B4(attach->mesh, &work->unk20, D_800FA5E8->ot, 4, D_800FA5F0);
    func_80192814(attach);
    func_800B36B8(sizeof(func_80193608_work));
}

static void func_801936F0(BattleEffectSlot *arg0, s32 arg1, s32 arg2) {
    RECT rect;
    D_800F05F0_Entry *entry = (D_800F05F0_Entry *)arg0->unk084;
    func_801936F0_record *record;
    u8 *offsets;
    u8 *pair;
    s32 page;
    s32 x;
    s32 y;
    s32 i;

    offsets = entry->unk30;
    if (offsets != NULL && offsets[arg1] != 0) {
        record = (func_801936F0_record *)(offsets + offsets[arg1]);
        pair = record->unk5[arg2];
        page = record->unk0;
        for (i = 0; i < 12; i++) {
            if ((entry->unk2 >> i) & 1) {
                page--;
                if (page == -1) {
                    page = i;
                    break;
                }
            }
        }
        x = 832 - page / 2 * 64;
        y = (page & 1) * 128;
        rect.x = pair[0] + x;
        rect.y = pair[1] + y + 256;
        rect.w = record->unk3;
        rect.h = record->unk4;
        func_800BB140(&rect, record->unk1 + x, record->unk2 + y + 256);
    }
}

static void func_801937F8(s32 (*arg0)(D_801A8668_Node *)) {
    D_801A8668_Node *task;

    task = func_800B2A84(&D_801A8668, arg0);
    task->unkC = 0;
    task->unkE = 0;
}

static void func_80193824(MATRIX *arg0) {
    // The first eight elements are cleared as four packed words.
    *(s32 *)&arg0->m[0][0] = *(s32 *)&arg0->m[0][2] = *(s32 *)&arg0->m[1][1] = *(s32 *)&arg0->m[2][0] = 0;
    arg0->m[0][0] = arg0->m[1][1] = arg0->m[2][2] = ONE;
}

void func_80193848(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 1;
    }
}

void func_80193878(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 0;
    }
}

static s32 func_801938AC(D_801A8668_Node *arg0) {
    func_800C6DB4(arg0->unk18 / arg0->unkE * arg0->unkC, 0);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC >= arg0->unkE) {
        if (arg0->unk1A != 0) {
            func_80193878();
        }
        return 2;
    }
    return 0;
}

static s32 func_80193978(D_801A8668_Node *arg0) {
    func_800C6DB4(arg0->unk18 - arg0->unk18 / arg0->unkE * arg0->unkC, 0);
    if (arg0->unkC == 0 && arg0->unk1A != 0) {
        func_80193848();
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC >= arg0->unkE) {
        func_800C6DB4(0, 0);
        return 2;
    }
    return 0;
}

static void func_80193A64(void) {
    D_801A8668_Node *task;

    task = func_800B2A84(&D_801A8668, func_801938AC);
    task->unkE = 16;
    task->unkC = 0;
    task->unk18 = 0x1000;
    task->unk1A = 1;
}

static void func_80193AA8(void) {
    D_801A8668_Node *task;

    task = func_800B2A84(&D_801A8668, func_80193978);
    task->unkE = 16;
    task->unkC = 0;
    task->unk18 = 0x1000;
    task->unk1A = 1;
}

static void func_80193AEC(void) {
    s32 i;

    for (i = 0; i < D_801A8DF4; i++) {
        D_800EF2D0[D_801A8DD8[i]].flags &= ~BATTLE_SLOT_FLAG_UNK04;
    }
}

static void func_80193B58(void) {
    s32 i;

    for (i = 0; i < D_801A8DF4; i++) {
        D_800EF2D0[D_801A8DD8[i]].flags |= BATTLE_SLOT_FLAG_UNK04;
    }
}

static void func_80193BC4(void) {
    BattleEffectSlot *slot;
    s32 index;
    s32 i;

    for (i = 0; i < D_801A8DF4; i++) {
        index = D_801A8DD8[i];
        slot = &D_800EF2D0[index];
        slot->pos = D_801A8878[index];
        // The four halfwords from unk094 on are copied as one vector.
        *(SVECTOR *)&slot->unk094 = D_801A8C98[index];
    }
}

static void func_80193C7C(void) {

    s32 index;
    s32 i;

    for (i = 0; i < D_801A8DF4; i++) {
        index = D_801A8DD8[i];
        D_801A8878[index] = D_800EF2D0[index].pos;
        D_800EF2D0[index].pos.vz -= 24000;
    }
}

static void func_80193D14(void) {

    BattleEffectSlot *slot;
    s32 index;
    s32 i;

    for (i = 0; i < D_801A8DF4; i++) {
        index = D_801A8DD8[i];
        D_801A8878[index] = D_800EF2D0[index].pos;
        slot = &D_800EF2D0[index];
        // The four halfwords from unk094 on are copied as one vector.
        D_801A8C98[index] = *(SVECTOR *)&slot->unk094;
    }
}

static void func_80193DCC(void) {
    BattleEffectSlot *slot;
    s32 index;
    s32 i;

    for (i = 0; i < D_801A7818->anims->unk010; i++) {
        index = D_801A7818->anims->parts[i].half[0].unk0;
        slot = &D_800EF2D0[index];
        // The four halfwords from unk094 on are copied as one vector.
        *(SVECTOR *)&slot->unk094 = D_801A8C98[index];
    }
}

static void func_80193E90(void) {
    s32 index;
    s32 i;

    for (i = 0; i < D_801A7818->anims->unk010; i++) {
        index = D_801A7818->anims->parts[i].half[0].unk0;
        D_800EF2D0[index].unk096 = 256;
    }
}

static void func_80193F24(void) {
    BattleEffectSlot *slot;
    BattleEffectSlot *other;
    s32 count;
    s32 index;
    s32 i;
    s32 j;
    s32 k;

    count = 0;
    for (i = 0; i < D_801A7818->anims->unk010; i++) {
        index = D_801A7818->anims->parts[i].half[0].unk0;
        for (j = 0; j < count; j++) {
            if (D_801A8DD8[j] == index) {
                break;
            }
        }
        if (j >= count) {
            D_801A8DD8[count] = index;
            count++;
            slot = &D_800EF2D0[index];
            other = slot->unk08C;
            if (other != NULL) {
                while (other != slot) {
                    if (other->flags & BATTLE_SLOT_FLAG_UNK02) {
                        for (k = 0; k < D_800EF2D0_COUNT; k++) {
                            if (&D_800EF2D0[k] == other) {
                                break;
                            }
                        }
                        if (k < D_800EF2D0_COUNT) {
                            D_801A8DD8[count] = k;
                            count++;
                        }
                    }
                    other = other->unk08C;
                }
            }
        }
    }
    D_801A8DF4 = count;
}

static s32 func_80194080(D_801A8668_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    MATRIX *base;
    BattleEffectPrim *prim;

    base = arg0->unkE != 0 ? &D_801A8858 : &D_801A8818;
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(base, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801A1A00;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    // The colour is cleared as one word; the match needs the cast.
    *(u32 *)&prim->unk08.cv = 0;
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= arg0->unk10.pad) * 2;
}

static s32 func_801941D4(D_801A8668_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    MATRIX *base;
    BattleEffectPrim *prim;

    base = arg0->unkE != 0 ? &D_801A8858 : &D_801A8818;
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(base, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801A32BC;
    // The colour is cleared as one word; the match needs the cast.
    *(u32 *)&prim->unk08.cv = 0;
    prim->flags = 0;
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 3, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= arg0->unk10.pad) * 2;
}

static s32 func_80194324(D_801A8668_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    MATRIX *base;
    BattleEffectPrim *prim;
    s32 frame;
    s32 value;
    s32 angle;

    base = arg0->unkE != 0 ? &D_801A8858 : &D_801A8818;
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = arg0->unk1C;
    scale.vy = scale.vz = arg0->unk20;
    ScaleMatrix(&m, &scale);
    CompMatrix(base, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801A3AF4;
    // The colour is cleared as one word; the match needs the cast.
    *(u32 *)&prim->unk08.cv = 0;
    prim->flags = 0;
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    // Each test below takes off the length of the phase before it, so frame counts from the start of its own phase.
    frame = arg0->unkC;
    if (frame < 25) {
    } else if ((frame -= 25) < 20) {
        arg0->unk18 -= arg0->unk1A;
    } else if ((frame -= 20) < 6) {
        value = rsin((frame << 10) / 6 + 1024) * 20 >> 12;
        angle = arg0->unk18;
        arg0->unk18 = !(arg0->unkC & 1) ? angle - value : angle + value;
    } else {
        arg0->unk18 = 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= arg0->unk10.pad) * 2;
}

static s32 func_80194518(D_801A8668_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    MATRIX *base;
    BattleEffectPrim *prim;

    base = arg0->unkE != 0 ? &D_801A8858 : &D_801A8818;
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(base, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801A5C80;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02;
    if (arg0->unkC == 0) {
        prim->depth = 0x800;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    } else if (arg0->unkC >= 2) {
        prim->depth = (arg0->unkC - 2) * 682;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 4, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 8) * 2;
}

static s32 func_801946C0(D_801A8668_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    MATRIX *base;
    BattleSpritePrim *prim;

    base = arg0->unkE != 0 ? &D_801A8858 : &D_801A8818;
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(base, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_8019EAF4;
    prim->frame = arg0->unkC & 7;
    prim->flags = 8;
    // The packet pointer is kept as the integer func_800CBC68 takes and returns.
    D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 3, (void *)D_800FA5F0);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= arg0->unk10.pad) * 2;
}

static s32 func_8019481C(D_801A8668_Node *arg0) {
    SVECTOR rot;
    VECTOR scale;
    MATRIX *base;
    MATRIX *view;
    D_801A8668_Node *task;
    s32 x; // a side and then the result, which the match needs
    s32 side;

    if (arg0->unkE != 0) {
        base = &D_801A8838;
        view = &D_801A8858;
    } else {
        base = &D_801A87F8;
        view = &D_801A8818;
    }
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        if (arg0->unkC == 0) {
            rot.vx = 0;
            rot.vy = arg0->unk18;
            rot.vz = 0;
            RotMatrixYXZ(&rot, base);
            base->t[0] = arg0->unk10.vx;
            base->t[1] = arg0->unk10.vy;
            base->t[2] = arg0->unk10.vz;
            scale.vx = scale.vy = scale.vz = arg0->unk1C;
            ScaleMatrix(base, &scale);
            task = func_800B2A84(&D_801A8668, func_80194080);
            task->unkC = 0;
            task->unkE = arg0->unkE;
            task->unk10.vx = 0;
            task->unk10.vy = 0;
            task->unk10.vz = 0;
            task->unk10.pad = arg0->unk10.pad;
            task->unk1C = 0x800;
            if (arg0->unk20 != 0) {
                task = func_800B2A84(&D_801A8668, func_801941D4);
                task->unkC = 0;
                task->unkE = arg0->unkE;
                task->unk10.vx = 0;
                task->unk10.vy = 0;
                task->unk10.vz = 0;
                task->unk10.pad = arg0->unk10.pad;
                task->unk1C = 0x800;
            }
            task = func_800B2A84(&D_801A8668, func_80194324);
            task->unkC = 0;
            task->unkE = arg0->unkE;
            task->unk10.vx = 520;
            task->unk10.vy = -550;
            task->unk10.vz = 460;
            task->unk10.pad = arg0->unk10.pad;
            task->unk1C = 0x600;
            task->unk20 = 0x600;
            if (arg0->unk1A != 0) {
                task->unk18 = -1024;
                task->unk1A = -51;
            } else {
                task->unk18 = 0;
                task->unk1A = 0;
            }
            if (arg0->unk20 != 0) {
                task = func_800B2A84(&D_801A8668, func_801946C0);
                task->unkC = 0;
                task->unkE = arg0->unkE;
                task->unk10.vx = 0;
                task->unk10.vy = -720;
                task->unk10.vz = -180;
                task->unk10.pad = arg0->unk10.pad;
                task->unk1C = 0x600;
            }
        }
        if (arg0->unkC % 7 == 0 && arg0->unk20 != 0 && arg0->unkC < 80) {
            side = arg0->unkC / 7 & 1 ? 180 : -180;
            x = side;
            task = func_800B2A84(&D_801A8668, func_80194518);
            task->unkC = 0;
            task->unkE = arg0->unkE;
            task->unk10.vx = x;
            task->unk10.vy = -1180;
            task->unk10.vz = -190;
            task->unk1C = 0x780;
            func_800C4A00(128, 0, 96);
        }
        arg0->unkC++;
    }
    CompMatrix(&D_801A86A8, base, view);
    x = (arg0->unkC > arg0->unk10.pad) * 2;
    return x;
}

static void func_80194B54(void) {
    D_801A8668_Node *task;

    task = func_800B2A84(&D_801A8668, func_8019481C);
    task->unkC = 0;
    task->unkE = 0;
    task->unk10.vx = 3200;
    task->unk10.vy = 0;
    task->unk10.vz = -3200;
    task->unk10.pad = 103;
    task->unk18 = -0x400;
    task->unk1A = 1;
    task->unk1C = 0x1000;
    task->unk20 = 1;
    task = func_800B2A84(&D_801A8668, func_8019481C);
    task->unkC = 0;
    task->unkE = 1;
    task->unk10.vx = -3200;
    task->unk10.vy = 0;
    task->unk10.vz = 3200;
    task->unk10.pad = 103;
    task->unk18 = 0x400;
    task->unk1A = 1;
    task->unk1C = 0x1000;
    task->unk20 = 0;
}

static s32 func_80194C30(D_801A8668_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    func_801915C4_arg0 *work;
    SVECTOR *from;
    SVECTOR *to;
    SVECTOR *out;
    s32 count;
    s32 ratio;
    s32 flags;
    s32 i;

    rot.vx = arg0->unk18;
    rot.vy = arg0->unk10.vx;
    rot.vz = arg0->unk10.vz;
    RotMatrixZYX(&rot, &m);
    m.t[0] = 0;
    m.t[1] = 0;
    m.t[2] = 288;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    work = func_800B3698(sizeof(func_801915C4_arg0));
    work->unk0 = D_8019EDB0;
    *(u32 *)&work->unk8 = 0;
    flags = arg0->unk1A != 0 ? 3 : 12;
    work->unk1C = flags | 0x20C0;
    work->unk20 = D_801A74C4[arg0->unk1E & 0x1F];
    work->unkC = (rsin(arg0->unk20) + ONE) / 2;
    gte_SetFarColor(0, 0, 0);
    gte_ldrgb(&work->unk20);
    gte_lddp(work->unkC);
    gte_dpcs();
    gte_strgb(&work->unk20);
    work->unkC = 0;
    if (arg0->unkC < 32) {
        work->unkC = ONE - (arg0->unkC << 7);
    } else if (arg0->unkC >= 372) {
        work->unkC = (arg0->unkC - 372) << 8;
    }
    from = (SVECTOR *)&D_8019EDB0[2];
    to = D_801A1470;
    // D_801A8678 is a byte buffer that holds several kinds of data, so the vectors in it need a cast.
    out = (SVECTOR *)(D_801A8678 + 0x37000);
    count = D_8019EDB0[1];
    ratio = (rsin(arg0->unk20 >> 2) + ONE) / 2;
    for (i = 0; i < count; i++, from++, to++, out++) {
        out->vx = from->vx + ((to->vx - from->vx) * ratio >> 12);
        out->vy = from->vy + ((to->vy - from->vy) * ratio >> 12);
        out->vz = from->vz + ((to->vz - from->vz) * ratio >> 12);
    }
    work->unk4 = (u32 *)(D_801A8678 + 0x37000);
    SetGeomScreen(288);
    // The packet pointer is kept as the integer func_800CBC68 takes and returns.
    D_800FA5F0 = (s32)func_801915C4(work, &D_800FA5E8->unk4064[5], 6, (void *)D_800FA5F0);
    SetGeomScreen(D_800FA500);
    func_800B36B8(sizeof(func_801915C4_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk10.vx += arg0->unk10.vy;
    arg0->unk10.vz += arg0->unk10.pad;
    arg0->unk1E++;
    arg0->unk20 += arg0->unk22;
    arg0->unkC++;
    return (arg0->unkC >= 388) * 2;
}

static void func_80194FA0(void) {
    D_801A8668_Node *task;

    task = func_800B2A84(&D_801A8668, func_80194C30);
    task->unkC = 0;
    task->unk10.vx = rand() % 4096;
    task->unk10.vy = rand() % 8 + 4;
    if (task->unk10.vx & 1) {
        task->unk10.vy = -task->unk10.vy;
    }
    task->unk10.vz = rand() % 4096;
    task->unk10.pad = rand() % 4 + 2;
    if (task->unk10.vz & 1) {
        task->unk10.pad = -task->unk10.pad;
    }
    task->unk18 = rand() % 4096;
    task->unk1A = 1;
    task->unk1C = 0xB80;
    task->unk1E = rand() % 32;
    task->unk20 = rand() % 4096;
    task->unk22 = rand() % 24 + 36;
    task = func_800B2A84(&D_801A8668, func_80194C30);
    task->unkC = 0;
    task->unk10.vx = rand() % 4096;
    task->unk10.vy = rand() % 8 + 4;
    if (task->unk10.vx & 1) {
        task->unk10.vy = -task->unk10.vy;
    }
    task->unk10.vz = rand() % 4096;
    task->unk10.pad = rand() % 4 + 2;
    if (task->unk10.vz & 1) {
        task->unk10.pad = -task->unk10.pad;
    }
    task->unk18 = rand() % 4096;
    task->unk1A = 1;
    task->unk1C = 0xC00;
    task->unk1E = rand() % 32;
    task->unk20 = rand() % 2048;
    task->unk22 = rand() % 40 + 60;
}

#ifdef NON_MATCHING
s32 func_80195304(D_801A8668_Node *arg0) {
    BattleSpritePrim *prim;
    func_80195304_work *work;
    VECTOR trans;
    s32 angle;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    work = func_800B3698(sizeof(func_80195304_work));
    prim->anim = &D_8019E284;
    prim->flags = 8;
    work->unk0.vx = 0;
    work->unk0.vy = 0;
    work->unk0.vz = 0;
    RotMatrixYXZ(&work->unk0, &work->unk8);
    work->unk8.t[0] = 0;
    work->unk8.t[1] = 0;
    work->unk8.t[2] = 0;
    CompMatrix(&D_801A86A8, &work->unk8, &work->unk8);
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    for (i = 0; i < D_801A74A8_COUNT; i++) {
        if (D_801A74A8[i].unk0 & arg0->unkE) {
            gte_ldv0(&D_801A74A8[i].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(D_801A74A8[i].unk6);
            prim->frame = D_801A74A8[i].unk4;
            gte_stlvl(&trans);
            gte_SetTransVector(&trans);
            // The packet pointer is kept as the integer func_800CBC68 takes and returns.
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801A74A8[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801A74A8[i].unk4 = 0;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_80195304_work));
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    work = func_800B3698(sizeof(func_80195304_work));
    if (arg0->unkC < 19) {
        for (i = 0; i < 1; i++) {
            for (j = 0; j < D_801A74A8_COUNT; j++) {
                if (D_801A74A8[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801A74A8_COUNT) {
                break;
            }
            angle = rsin(arg0->unk18) * 180 >> 12;
            D_801A74A8[j].unk0 = arg0->unkE;
            D_801A74A8[j].unk4 = 0;
            D_801A74A8[j].unk6 = arg0->unk1E;
            D_801A74A8[j].unk8 = arg0->unk10;
            D_801A74A8[j].unk8.vx += arg0->unk1C * rsin(angle - 1024) >> 12;
            D_801A74A8[j].unk8.vz += arg0->unk1C * rcos(angle - 1024) >> 12;
            j++;
            D_801A74A8[j].unk0 = arg0->unkE;
            D_801A74A8[j].unk4 = 0;
            D_801A74A8[j].unk6 = arg0->unk1E;
            D_801A74A8[j].unk8 = arg0->unk10;
            D_801A74A8[j].unk8.vx += arg0->unk1C * rsin(angle + 1024) >> 12;
            D_801A74A8[j].unk8.vz += arg0->unk1C * rcos(angle + 1024) >> 12;
            arg0->unk10.vx += rsin(angle) * 2000 >> 12;
            arg0->unk10.vy -= 20;
            arg0->unk10.vz += rcos(angle) * 2000 >> 12;
            arg0->unk18 += 160;
            arg0->unk1C += arg0->unk20;
            arg0->unk20 -= 1;
            arg0->unk1E -= 88;
        }
    }
    func_800B36B8(sizeof(func_80195304_work));
    arg0->unkC++;
    if (arg0->unkC < 18) {
        return 0;
    }
    for (i = 0; i < D_801A74A8_COUNT; i++) {
        if (D_801A74A8[i].unk0 & arg0->unkE) {
            D_801A74A8[i].unk0 = 0;
        }
    }
    return 2;
}
#else
INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80195304);
#endif

static void func_80195808(void) {
    D_801A8668_Node *task;

    task = func_800B2A84(&D_801A8668, func_80195304);
    task->unkC = 0;
    task->unkE = 1;
    task->unk10.vx = 0;
    task->unk10.vy = 0;
    task->unk10.vz = -2000;
    task->unk18 = 0;
    task->unk1C = 2000;
    task->unk1E = 0x1000;
    task->unk20 = -90;
}

static s32 func_80195868(D_801A8668_Node *arg0) {
    BattleSpritePrim *prim;
    func_80195304_work *work;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    work = func_800B3698(sizeof(func_80195304_work));
    prim->anim = &D_8019E284;
    prim->flags = 8;
    work->unk0.vx = 0;
    work->unk0.vy = 0;
    work->unk0.vz = 0;
    RotMatrixYXZ(&work->unk0, &work->unk8);
    work->unk8.t[0] = 0;
    work->unk8.t[1] = 0;
    work->unk8.t[2] = 0;
    CompMatrix(&D_801A86A8, &work->unk8, &work->unk8);
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    for (i = 0; i < D_801A74A8_COUNT; i++) {
        if (D_801A74A8[i].unk0 & arg0->unkE) {
            gte_ldv0(&D_801A74A8[i].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(D_801A74A8[i].unk6);
            prim->frame = D_801A74A8[i].unk4;
            gte_mvlvtr();
            // The packet pointer is kept as the integer func_800CBC68 takes and returns.
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801A74A8[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801A74A8[i].unk4 = 0;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_80195304_work));
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    work = func_800B3698(sizeof(func_80195304_work));
    if (arg0->unkC < 21) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < D_801A74A8_COUNT; j++) {
                if (D_801A74A8[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801A74A8_COUNT) {
                break;
            }
            D_801A74A8[j].unk0 = arg0->unkE;
            D_801A74A8[j].unk4 = 0;
            D_801A74A8[j].unk6 = arg0->unk1E;
            D_801A74A8[j].unk8 = arg0->unk10;
            D_801A74A8[j].unk8.vx -= 900;
            j++;
            D_801A74A8[j].unk0 = arg0->unkE;
            D_801A74A8[j].unk4 = 0;
            D_801A74A8[j].unk6 = arg0->unk1E;
            D_801A74A8[j].unk8 = arg0->unk10;
            D_801A74A8[j].unk8.vx += 900;
            arg0->unk10.vz += 1500;
            arg0->unk1E -= 16;
        }
    }
    func_800B36B8(sizeof(func_80195304_work));
    arg0->unkC++;
    if (arg0->unkC < 90) {
        return 0;
    }
    for (i = 0; i < D_801A74A8_COUNT; i++) {
        if (D_801A74A8[i].unk0 & arg0->unkE) {
            D_801A74A8[i].unk0 = 0;
        }
    }
    return 2;
}

static void func_80195C18(void) {
    D_801A8668_Node *task;

    task = func_800B2A84(&D_801A8668, func_80195868);
    task->unkC = 0;
    task->unkE = 2;
    task->unk10.vx = 0;
    task->unk10.vy = -200;
    task->unk10.vz = -30000;
    task->unk1E = 0x800;
}

static s32 func_80195C68(D_801A8668_Node *arg0) {
    BattleSpritePrim *prim;
    func_80195C68_work *work;
    EffectJoint *joint;
    s32 i;
    s32 j; // also the particle's size

    prim = func_800B3698(sizeof(BattleSpritePrim));
    work = func_800B3698(sizeof(func_80195C68_work));
    prim->anim = &D_8019E284;
    prim->flags = 8;
    work->unk0.vx = 0;
    work->unk0.vy = 0;
    work->unk0.vz = 0;
    RotMatrixYXZ(&work->unk0, &work->unk10);
    work->unk10.t[0] = 0;
    work->unk10.t[1] = 0;
    work->unk10.t[2] = 0;
    CompMatrix(&D_801A86A8, &work->unk10, &work->unk10);
    gte_SetLightMatrix(&work->unk10);
    gte_func_801ABBD8_ldbk(&work->unk10);
    for (i = 0; i < D_801A74A8_COUNT; i++) {
        if (D_801A74A8[i].unk0 & D_801A74A8_FLAG_1) {
            gte_ldv0(&D_801A74A8[i].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(D_801A74A8[i].unk6);
            prim->frame = D_801A74A8[i].unk4;
            gte_stlvnl(&work->unk40);
            VectorNormal(&work->unk40, &work->unk30);
            j = -(D_801A74A8[i].unk6 >> 4);
            work->unk40.vx += work->unk30.vx * j >> 12;
            work->unk40.vy += work->unk30.vy * j >> 12;
            work->unk40.vz += work->unk30.vz * j >> 12;
            gte_SetTransVector(&work->unk40);
            // The packet pointer is kept as the integer func_800CBC68 takes and returns.
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            gte_ldv0(&D_801A74AC[i].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(D_801A74AC[i].unk6);
            prim->frame = D_801A74AC[i].unk4;
            gte_stlvnl(&work->unk40);
            VectorNormal(&work->unk40, &work->unk30);
            j = -(D_801A74AC[i].unk6 >> 4);
            work->unk40.vx += work->unk30.vx * j >> 12;
            work->unk40.vy += work->unk30.vy * j >> 12;
            work->unk40.vz += work->unk30.vz * j >> 12;
            gte_SetTransVector(&work->unk40);
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801A74A8[i].unk4++;
                D_801A74AC[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801A74A8[i].unk4 = 0;
                    D_801A74AC[i].unk4 = 0;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_80195C68_work));
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    work = func_800B3698(sizeof(func_80195C68_work));
    if (arg0->unkC == 0) {
        joint = &D_801A8708.unk060.mesh->skeleton->joints[1];
        func_80193564(&D_801A8708, 1);
        for (i = 0; i < 119; i++) {
            for (j = 0; j < D_801A74A8_COUNT; j++) {
                if (D_801A74A8[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801A74A8_COUNT) {
                break;
            }
            CompMatrix(&D_801A8708.mtx, &joint->mtx, &work->unk10);
            work->unk8.vx = -1200;
            work->unk8.vy = 700;
            work->unk8.vz = 0;
            ApplyMatrixSV(&work->unk10, &work->unk8, &work->unk8);
            work->unk8.vx += work->unk10.t[0];
            work->unk8.vy += work->unk10.t[1];
            work->unk8.vz += work->unk10.t[2];
            D_801A74A8[j].unk0 = D_801A74A8_FLAG_1;
            D_801A74A8[j].unk4 = 0;
            D_801A74A8[j].unk6 = 0x180;
            D_801A74A8[j].unk8 = work->unk8;
            work->unk8.vx = 1200;
            work->unk8.vy = 700;
            work->unk8.vz = 0;
            ApplyMatrixSV(&work->unk10, &work->unk8, &work->unk8);
            work->unk8.vx += work->unk10.t[0];
            work->unk8.vy += work->unk10.t[1];
            work->unk8.vz += work->unk10.t[2];
            D_801A74AC[j].unk0 = D_801A74A8_FLAG_1;
            D_801A74AC[j].unk4 = 0;
            D_801A74AC[j].unk6 = 0x180;
            D_801A74AC[j].unk8 = work->unk8;
            func_80193594(&D_801A8708);
        }
        func_80193564(&D_801A8708, 1);
    }
    func_800B36B8(sizeof(func_80195C68_work));
    arg0->unkC++;
    if (arg0->unkC < 100) {
        return 0;
    }
    for (i = 0; i < D_801A74A8_COUNT; i++) {
        if (D_801A74A8[i].unk0 & D_801A74A8_FLAG_1) {
            D_801A74A8[i].unk0 = 0;
        }
        if (D_801A74AC[i].unk0 & D_801A74A8_FLAG_1) {
            D_801A74AC[i].unk0 = 0;
        }
    }
    return 2;
}

static s32 func_801962EC(D_801A8668_Node *arg0) {
    BattleSpritePrim *prim;
    func_80195304_work *work;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    work = func_800B3698(sizeof(func_80195304_work));
    prim->anim = &D_8019E284;
    prim->flags = 8;
    work->unk0.vx = 0;
    work->unk0.vy = 0;
    work->unk0.vz = 0;
    RotMatrixYXZ(&work->unk0, &work->unk8);
    work->unk8.t[0] = 0;
    work->unk8.t[1] = 0;
    work->unk8.t[2] = 0;
    CompMatrix(&D_801A86A8, &work->unk8, &work->unk8);
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    for (i = 0; i < D_801A74A8_COUNT; i++) {
        if (D_801A74A8[i].unk0 & D_801A74A8_FLAG_1) {
            gte_ldv0(&D_801A74A8[i].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(D_801A74A8[i].unk6);
            prim->frame = D_801A74A8[i].unk4;
            gte_mvlvtr();
            // The packet pointer is kept as the integer func_800CBC68 takes and returns.
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801A74A8[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801A74A8[i].unk4 = 0;
                } else {
                    D_801A74A8[i].unk8.vz += arg0->unk1E;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_80195304_work));
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    work = func_800B3698(sizeof(func_80195304_work));
    if (arg0->unkC == 0) {
        for (i = 0; i < arg0->unk10.pad; i++) {
            for (j = 0; j < D_801A74A8_COUNT; j++) {
                if (D_801A74A8[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801A74A8_COUNT) {
                break;
            }
            D_801A74A8[j].unk0 = D_801A74A8_FLAG_1;
            D_801A74A8[j].unk4 = 0;
            D_801A74A8[j].unk6 = arg0->unk20;
            D_801A74A8[j].unk8 = arg0->unk10;
            D_801A74A8[j].unk8.vx -= arg0->unk1C;
            j++;
            D_801A74A8[j].unk0 = D_801A74A8_FLAG_1;
            D_801A74A8[j].unk4 = 0;
            D_801A74A8[j].unk6 = arg0->unk20;
            D_801A74A8[j].unk8 = arg0->unk10;
            D_801A74A8[j].unk8.vx += arg0->unk1C;
            arg0->unk10.vz += arg0->unk22;
        }
    }
    func_800B36B8(sizeof(func_80195304_work));
    arg0->unkC++;
    if (arg0->unkC < arg0->unkE) {
        return 0;
    }
    for (i = 0; i < D_801A74A8_COUNT; i++) {
        if (D_801A74A8[i].unk0 & D_801A74A8_FLAG_1) {
            D_801A74A8[i].unk0 = 0;
        }
    }
    return 2;
}

static void func_801966C0(void) {
    D_801A8668_Node *task;

    task = func_800B2A84(&D_801A8668, func_801962EC);
    task->unkC = 0;
    task->unkE = 19;
    task->unk10.vx = 0;
    task->unk10.vy = -200;
    task->unk10.vz = 30000;
    task->unk10.pad = 30;
    task->unk1C = 900;
    task->unk1E = 0;
    task->unk20 = 0x800;
    task->unk22 = -2000;
}

static void func_8019672C(void) {
    D_801A8668_Node *task;

    task = func_800B2A84(&D_801A8668, func_801962EC);
    task->unkC = 0;
    task->unkE = 42;
    task->unk10.vx = 0;
    task->unk10.vy = -400;
    task->unk10.vz = 30000;
    task->unk10.pad = 20;
    task->unk1C = 2000;
    task->unk1E = 800;
    task->unk20 = 0x1400;
    task->unk22 = -3000;
}

static s32 func_8019679C(D_801A8668_Node *arg0) {
    BattleSpritePrim *prim;
    func_80195304_work *work;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    work = func_800B3698(sizeof(func_80195304_work));
    prim->anim = &D_8019E284;
    prim->flags = 8;
    if (arg0->unkC < 11) {
        prim->flags = 0x208;
    }
    work->unk0.vx = 0;
    work->unk0.vy = 0;
    work->unk0.vz = 0;
    RotMatrixYXZ(&work->unk0, &work->unk8);
    work->unk8.t[0] = 0;
    work->unk8.t[1] = 0;
    work->unk8.t[2] = 0;
    CompMatrix(&D_801A86A8, &work->unk8, &work->unk8);
    if (arg0->unkC >= 41) {
        i = 128 - ((arg0->unkC - 41) << 4);
        i |= (i << 8) | (i << 16);
        prim->flags |= 4;
        *(s32 *)&prim->colour = i;
    }
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    for (i = 0; i < D_801A74A8_COUNT; i++) {
        if (D_801A74A8[i].unk0 & D_801A74A8_FLAG_1) {
            gte_ldv0(&D_801A74A8[i].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(D_801A74A8[i].unk6);
            prim->frame = D_801A74A8[i].unk4;
            gte_mvlvtr();
            // The packet pointer is kept as the integer func_800CBC68 takes and returns.
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801A74A8[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801A74A8[i].unk4 = 0;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_80195304_work));
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    work = func_800B3698(sizeof(func_80195304_work));
    if (arg0->unkC == 0) {
        arg0->unk10.vx = 0;
        arg0->unk10.vy = -400;
        arg0->unk10.vz = 30000;
        for (i = 0; i < 20; i++) {
            for (j = 0; j < D_801A74A8_COUNT; j++) {
                if (D_801A74A8[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801A74A8_COUNT) {
                break;
            }
            D_801A74A8[j].unk0 = D_801A74A8_FLAG_1;
            D_801A74A8[j].unk4 = 0;
            D_801A74A8[j].unk6 = 0x1400;
            D_801A74A8[j].unk8 = arg0->unk10;
            D_801A74A8[j].unk8.vx -= 2000;
            j++;
            D_801A74A8[j].unk0 = D_801A74A8_FLAG_1;
            D_801A74A8[j].unk4 = 0;
            D_801A74A8[j].unk6 = 0x1400;
            D_801A74A8[j].unk8 = arg0->unk10;
            D_801A74A8[j].unk8.vx += 2000;
            arg0->unk10.vz -= 3000;
        }
    }
    func_800B36B8(sizeof(func_80195304_work));
    arg0->unkC++;
    if (arg0->unkC < 49) {
        return 0;
    }
    for (i = 0; i < D_801A74A8_COUNT; i++) {
        if (D_801A74A8[i].unk0 & D_801A74A8_FLAG_1) {
            D_801A74A8[i].unk0 = 0;
        }
    }
    return 2;
}

static s32 func_80196BA4(D_801A8668_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;
    s32 frame;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    frame = 19;
    if (arg0->unkC < 19) {
        frame = arg0->unkC;
    }
    scale.vx = scale.vy = arg0->unk1C * rsin(frame * 1760 / 19) >> 12;
    scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_801A86A8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801A4B88;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    // The colour is cleared as one word; the match needs the cast.
    *(u32 *)&prim->unk08.cv = 0;
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 22) * 2;
}

static void func_80196D30(void) {
    D_801A8668_Node *task;

    task = func_800B2A84(&D_801A8668, func_80196BA4);
    task->unkC = 0;
    task->unk10.vx = 0;
    task->unk10.vy = -1150;
    task->unk10.vz = -9750;
    ApplyMatrixSV(&D_801A86C8, &task->unk10, &task->unk10);
    task->unk10.vx += D_801A86C8.t[0];
    task->unk10.vy += D_801A86C8.t[1];
    task->unk10.vz += D_801A86C8.t[2];
    task->unk1C = 0xB00;
    D_801A8C18 = rand() % 4096;
    D_801A8C1C = 272;
}

static s32 func_80196E14(D_801A8668_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    MATRIX m2;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    CompMatrix(&D_801A86C8, &m, &m);
    m2 = m;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m2, &scale);
    CompMatrix(&D_801A86A8, &m2, &m2);
    SetRotMatrix(&m2);
    SetTransMatrix(&m2);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801A4B88;
    if (D_801A8C1C % 13 == 1) {
        prim->depth = 256;
    } else {
        prim->depth = (rsin(D_801A8C18) + ONE) / 2 * 2304 >> 12;
    }
    if (prim->depth < 0) {
        prim->depth = 0;
    }
    // The colour is cleared as one word; the match needs the cast.
    *(u32 *)&prim->unk08.cv = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 3, D_800FA5F0);
    scale.vx = scale.vy = scale.vz = arg0->unk1E;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_801A86A8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->dispatch = D_801A5178;
    prim->depth = 0;
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 3, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    D_801A8C18 += D_801A8C1C;
    D_801A8C1C += rand() % 64;
    arg0->unkC++;
    return (arg0->unkC >= arg0->unkE) * 2;
}

static void func_801970F8(void) {
    D_801A8668_Node *task;

    task = func_800B2A84(&D_801A8668, func_80196E14);
    task->unkC = 0;
    task->unkE = 33;
    task->unk10.vx = 0;
    task->unk10.vy = -1150;
    task->unk10.vz = -9700;
    task->unk1C = 0xF00;
    task->unk1E = 0xF00;
}

static void func_8019714C(void) {
    D_801A8668_Node *task;

    task = func_800B2A84(&D_801A8668, func_80196E14);
    task->unkC = 0;
    task->unkE = 99;
    task->unk10.vx = 0;
    task->unk10.vy = -1150;
    task->unk10.vz = -9700;
    task->unk1C = 0x1C00;
    task->unk1E = 0x1C00;
}

static void func_801971A0(void) {
    D_801A8668_Node *task;

    task = func_800B2A84(&D_801A8668, func_80196E14);
    task->unkC = 0;
    task->unkE = 18;
    task->unk10.vx = 0;
    task->unk10.vy = -1150;
    task->unk10.vz = -9700;
    task->unk1C = 0xF00;
    task->unk1E = 0xF00;
}

static void func_801971F4(void) {
    D_801A8668_Node *task;

    task = func_800B2A84(&D_801A8668, func_80196E14);
    task->unkC = 0;
    task->unkE = 52;
    task->unk10.vx = 0;
    task->unk10.vy = -1170;
    task->unk10.vz = -9700;
    task->unk1C = 0x1300;
    task->unk1E = 0x1000;
}

static void func_8019724C(void) {
    D_801A8668_Node *task;

    task = func_800B2A84(&D_801A8668, func_80196E14);
    task->unkC = 0;
    task->unkE = 10;
    task->unk10.vx = 0;
    task->unk10.vy = -1170;
    task->unk10.vz = -9700;
    task->unk1C = 0x1300;
    task->unk1E = 0x1000;
}

static s32 func_801972A4(D_801A8668_Node *arg0) {
    BattleSpritePrim *prim;
    func_80195304_work *work;
    s32 alive;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    work = func_800B3698(sizeof(func_80195304_work));
    alive = 0;
    prim->anim = &D_8019E6E8;
    prim->flags = 8;
    work->unk0.vx = 0;
    work->unk0.vy = 0;
    work->unk0.vz = 0;
    RotMatrixYXZ(&work->unk0, &work->unk8);
    work->unk8.t[0] = -180;
    work->unk8.t[1] = -1110;
    work->unk8.t[2] = -9300;
    CompMatrix(&D_801A86C8, &work->unk8, &work->unk8);
    CompMatrix(&D_801A86A8, &work->unk8, &work->unk8);
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    for (i = 0; i < D_801A74A8_COUNT; i++) {
        if (D_801A74A8[i].unk0 & D_801A74A8_FLAG_4) {
            gte_ldv0(&D_801A74A8[i].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(D_801A74A8[i].unk6);
            prim->frame = D_801A74A8[i].unk4;
            gte_mvlvtr();
            // The packet pointer is kept as the integer func_800CBC68 takes and returns.
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801A74A8[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801A74A8[i].unk0 = 0;
                } else {
                    alive++;
                    D_801A74A8[i].unk6 += D_801A74A8[i].unk6 >> 3;
                    D_801A74A8[i].unk8.vy += D_801A74A8[i].unk10.vy;
                    D_801A74A8[i].unk10.vy -= D_801A74A8[i].unk10.vy / 11;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_80195304_work));
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    work = func_800B3698(sizeof(func_80195304_work));
    if (arg0->unkC < 12) {
        for (i = 0; i < 7; i++) {
            for (j = 0; j < D_801A74A8_COUNT; j++) {
                if (D_801A74A8[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801A74A8_COUNT) {
                break;
            }
            D_801A74A8[j].unk0 = D_801A74A8_FLAG_4;
            D_801A74A8[j].unk4 = 0;
            D_801A74A8[j].unk6 = rand() % 144 + 144;
            D_801A74A8[j].unk8.vx = rand() % 30 - 15;
            D_801A74A8[j].unk8.vy = -(rand() % 40);
            D_801A74A8[j].unk8.vz = rand() % 30 - 15;
            D_801A74A8[j].unk10.vy = -(rand() % 240 + 115);
        }
    }
    func_800B36B8(sizeof(func_80195304_work));
    arg0->unkC++;
    if (arg0->unkC < 12 || alive != 0) {
        return 0;
    }
    for (i = 0; i < D_801A74A8_COUNT; i++) {
        if (D_801A74A8[i].unk0 & D_801A74A8_FLAG_4) {
            D_801A74A8[i].unk0 = 0;
        }
    }
    return 2;
}

static s32 func_8019776C(D_801A8668_Node *arg0) {
    BattleSpritePrim *prim;
    func_80195C68_work *work;
    func_800C71D8_arg1 *points;
    s32 count;
    s32 steps;
    s32 i;
    s32 j; // a free slot, and the depth the particle moves by

    prim = func_800B3698(sizeof(BattleSpritePrim));
    work = func_800B3698(sizeof(func_80195C68_work));
    work->unk8.vx = 0;
    work->unk8.vy = -1780;
    work->unk8.vz = -9300;
    ApplyMatrixSV(&D_801A86C8, &work->unk8, &work->unk8);
    work->unk8.vx += D_801A86C8.t[0];
    work->unk8.vy += D_801A86C8.t[1];
    work->unk8.vz += D_801A86C8.t[2];
    i = arg0->unkC % D_801A88B8_COUNT;
    D_801A88B8[i].unk0 = 1;
    D_801A88B8[i].unk4 = work->unk8;
    for (count = 0; count < D_801A88B8_COUNT; count++) {
        if (D_801A88B8[i].unk0 == 0) {
            break;
        }
        D_801A89F8[count] = D_801A88B8[i].unk4;
        i--;
        if (i < 0) {
            i = D_801A88B8_COUNT - 1;
        }
    }
    prim->anim = &D_8019E6E8;
    prim->flags = 12;
    // The colour is written as one word; the match needs the cast.
    *(u32 *)&prim->colour = 0x586880;
    work->unk10 = D_801A86A8;
    gte_SetLightMatrix(&work->unk10);
    gte_func_801ABBD8_ldbk(&work->unk10);
    for (i = 0; i < D_801A74B0_COUNT; i++) {
        if (D_801A74B0[i].unk0 & D_801A74A8_FLAG_1) {
            gte_ldv0(&D_801A74B0[i].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(D_801A74B0[i].unk6);
            prim->frame = D_801A74B0[i].unk4;
            gte_stlvnl(&work->unk40);
            VectorNormal(&work->unk40, &work->unk30);
            j = -(D_801A74B0[i].unk6 >> 4);
            work->unk40.vx += work->unk30.vx * j >> 12;
            work->unk40.vy += work->unk30.vy * j >> 12;
            work->unk40.vz += work->unk30.vz * j >> 12;
            gte_SetTransVector(&work->unk40);
            // The packet pointer is kept as the integer func_800CBC68 takes and returns.
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801A74B0[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801A74B0[i].unk0 = 0;
                } else {
                    D_801A74B0[i].unk6 += D_801A74B0[i].unk6 >> 5;
                    D_801A74B0[i].unk8.vy += D_801A74B0[i].unk10.vy;
                    D_801A74B0[i].unk10.vy -= D_801A74B0[i].unk10.vy >> 1;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_80195C68_work));
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < arg0->unkE && count >= 2) {
        points = func_800B3698(sizeof(func_800C71D8_arg1));
        func_800C7134(count, D_801A89F8, points->unk0);
        for (i = 0; i < 8; i++) {
            func_800C71D8(count, points, &D_801A8A98[i], (i << 12) / 7);
        }
        func_800B36B8(sizeof(func_800C71D8_arg1));
        steps = arg0->unkC < arg0->unk10.vy ? 1 : 7;
        for (i = 0; i < steps; i++) {
            for (j = 0; j < D_801A74B0_COUNT; j++) {
                if (D_801A74B0[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801A74B0_COUNT) {
                break;
            }
            D_801A74B0[j].unk0 = D_801A74A8_FLAG_1;
            D_801A74B0[j].unk4 = 0;
            D_801A74B0[j].unk6 = arg0->unk1C + rand() % arg0->unk1E;
            D_801A74B0[j].unk8 = D_801A8A98[i];
            D_801A74B0[j].unk8.vx += rand() % (arg0->unk20 * 2) - arg0->unk20;
            D_801A74B0[j].unk8.vy -= rand() % arg0->unk22;
            D_801A74B0[j].unk8.vz += rand() % (arg0->unk20 * 2) - arg0->unk20;
            D_801A74B0[j].unk10.vy = -(rand() % 130 + 65);
        }
    }
    arg0->unkC++;
    if (arg0->unkC < arg0->unkE) {
        return 0;
    }
    for (i = 0; i < D_801A74B0_COUNT; i++) {
        if (D_801A74B0[i].unk0 & D_801A74A8_FLAG_1) {
            D_801A74B0[i].unk0 = 0;
        }
    }
    return 2;
}

static void func_80197F08(void) {
    D_801A8668_Node *task;
    s32 i;

    task = func_800B2A84(&D_801A8668, func_8019776C);
    task->unkC = 0;
    task->unkE = 34;
    task->unk10.vy = 15;
    task->unk1C = 0x580;
    task->unk1E = 0x380;
    task->unk20 = 50;
    task->unk22 = 120;
    for (i = 0; i < D_801A88B8_COUNT; i++) {
        D_801A88B8[i].unk0 = 0;
    }
}

static void func_80197F88(void) {
    D_801A8668_Node *task;
    s32 i;

    task = func_800B2A84(&D_801A8668, func_8019776C);
    task->unkC = 0;
    task->unkE = 20;
    task->unk10.vy = 0;
    task->unk1C = 0x680;
    task->unk1E = 0x480;
    task->unk20 = 50;
    task->unk22 = 120;
    for (i = 0; i < D_801A88B8_COUNT; i++) {
        D_801A88B8[i].unk0 = 0;
    }
}

static s32 func_80198004(D_801A8668_Node *arg0) {
    BattleSpritePrim *prim;
    func_80195C68_work *work;
    func_800C71D8_arg1 *points;
    s32 count;
    s32 i;
    s32 j; // a free slot, and the depth the particle moves by

    work = func_800B3698(sizeof(func_80195C68_work));
    work->unk8.vx = 0;
    work->unk8.vy = -1780;
    work->unk8.vz = -9300;
    ApplyMatrixSV(&D_801A86C8, &work->unk8, &work->unk8);
    work->unk8.vx += D_801A86C8.t[0];
    work->unk8.vy += D_801A86C8.t[1];
    work->unk8.vz += D_801A86C8.t[2];
    i = arg0->unkC % D_801A88B8_COUNT;
    D_801A88B8[i].unk0 = 1;
    D_801A88B8[i].unk4 = work->unk8;
    func_800B36B8(sizeof(func_80195C68_work));
    for (count = 0; count < D_801A88B8_COUNT; count++) {
        if (D_801A88B8[i].unk0 == 0) {
            break;
        }
        D_801A89F8[count] = D_801A88B8[i].unk4;
        i--;
        if (i < 0) {
            i = D_801A88B8_COUNT - 1;
        }
    }
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < arg0->unkE && count >= 2) {
        points = func_800B3698(sizeof(func_800C71D8_arg1));
        func_800C7134(count, D_801A89F8, points->unk0);
        for (i = 0; i < 5; i++) {
            func_800C71D8(count, points, &D_801A8A98[i], i << 10);
        }
        func_800B36B8(sizeof(func_800C71D8_arg1));
        for (i = 0; i < 4; i++) {
            for (j = 0; j < D_801A74B0_COUNT; j++) {
                if (D_801A74B0[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801A74B0_COUNT) {
                break;
            }
            D_801A74B0[j].unk0 = D_801A74A8_FLAG_1;
            D_801A74B0[j].unk4 = 0;
            D_801A74B0[j].unk6 = arg0->unk1C + rand() % arg0->unk1E;
            D_801A74B0[j].unk8 = D_801A8A98[i];
            D_801A74B0[j].unk8.vx += rand() % (arg0->unk20 * 2) - arg0->unk20;
            D_801A74B0[j].unk8.vy -= rand() % arg0->unk22;
            D_801A74B0[j].unk8.vz += rand() % (arg0->unk20 * 2) - arg0->unk20;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    work = func_800B3698(sizeof(func_80195C68_work));
    prim->anim = &D_8019E6E8;
    prim->flags = 12;
    // The colour is written as one word; the match needs the cast.
    *(u32 *)&prim->colour = 0x586880;
    work->unk10 = D_801A86A8;
    gte_SetLightMatrix(&work->unk10);
    gte_func_801ABBD8_ldbk(&work->unk10);
    for (i = 0; i < D_801A74B0_COUNT; i++) {
        if (D_801A74B0[i].unk0 & D_801A74A8_FLAG_1) {
            gte_ldv0(&D_801A74B0[i].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(D_801A74B0[i].unk6);
            prim->frame = D_801A74B0[i].unk4;
            gte_stlvnl(&work->unk40);
            VectorNormal(&work->unk40, &work->unk30);
            j = -(D_801A74B0[i].unk6 >> 2);
            work->unk40.vx += work->unk30.vx * j >> 12;
            work->unk40.vy += work->unk30.vy * j >> 12;
            work->unk40.vz += work->unk30.vz * j >> 12;
            gte_SetTransVector(&work->unk40);
            // The packet pointer is kept as the integer func_800CBC68 takes and returns.
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801A74B0[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801A74B0[i].unk0 = 0;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_80195C68_work));
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC < arg0->unkE) {
        return 0;
    }
    for (i = 0; i < D_801A74B0_COUNT; i++) {
        if (D_801A74B0[i].unk0 & D_801A74A8_FLAG_1) {
            D_801A74B0[i].unk0 = 0;
        }
    }
    return 2;
}

static void func_801986F4(void) {
    D_801A8668_Node *task;
    s32 i;

    task = func_800B2A84(&D_801A8668, func_80198004);
    task->unkC = 0;
    task->unkE = 99;
    task->unk1C = 0x198;
    task->unk1E = 0x168;
    task->unk20 = 10;
    task->unk22 = 15;
    for (i = 0; i < D_801A88B8_COUNT; i++) {
        D_801A88B8[i].unk0 = 0;
    }
}

static s32 func_8019876C(D_801A8668_Node *arg0) {
    BattleSpritePrim *prim;
    func_80195C68_work *work;
    func_800C71D8_arg1 *points;
    s32 count;
    s32 steps;
    s32 alive;
    s32 i;
    s32 j; // a free slot, and the depth the particle moves by

    work = func_800B3698(sizeof(func_80195C68_work));
    work->unk8.vx = 0;
    work->unk8.vy = -1780;
    work->unk8.vz = -9300;
    ApplyMatrixSV(&D_801A86C8, &work->unk8, &work->unk8);
    work->unk8.vx += D_801A86C8.t[0];
    work->unk8.vy += D_801A86C8.t[1];
    work->unk8.vz += D_801A86C8.t[2];
    if (work->unk8.vz < -25000) {
        work->unk8.vz = -25000;
    }
    i = arg0->unkC % D_801A88B8_COUNT;
    D_801A88B8[i].unk0 = 1;
    D_801A88B8[i].unk4 = work->unk8;
    func_800B36B8(sizeof(func_80195C68_work));
    for (count = 0; count < D_801A88B8_COUNT; count++) {
        if (D_801A88B8[i].unk0 == 0) {
            break;
        }
        D_801A89F8[count] = D_801A88B8[i].unk4;
        i--;
        if (i < 0) {
            i = D_801A88B8_COUNT - 1;
        }
    }
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 59 && count >= 2) {
        points = func_800B3698(sizeof(func_800C71D8_arg1));
        func_800C7134(count, D_801A89F8, points->unk0);
        for (i = 0; i < 6; i++) {
            func_800C71D8(count, points, &D_801A8A98[i], (i << 12) / 5);
        }
        func_800B36B8(sizeof(func_800C71D8_arg1));
        steps = arg0->unkC >= 22 && arg0->unkC < 42 ? 2 : 5;
        for (i = 0; i < steps; i++) {
            for (j = 0; j < D_801A74B0_COUNT; j++) {
                if (D_801A74B0[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801A74B0_COUNT) {
                break;
            }
            D_801A74B0[j].unk0 = D_801A74A8_FLAG_1;
            D_801A74B0[j].unk4 = 0;
            D_801A74B0[j].unk6 = arg0->unk1C + rand() % arg0->unk1E;
            D_801A74B0[j].unk8 = D_801A8A98[i];
            D_801A74B0[j].unk8.vx += rand() % (arg0->unk20 * 2) - arg0->unk20;
            D_801A74B0[j].unk8.vy -= rand() % arg0->unk22;
            D_801A74B0[j].unk8.vz += rand() % (arg0->unk20 * 2) - arg0->unk20;
            D_801A74B0[j].unk10.vy = -(rand() % 300 + 160);
            if (arg0->unkC < 42) {
                D_801A74B0[j].unk10.vz = 500;
            } else {
                D_801A74B0[j].unk10.vz = 0;
            }
            if (steps == 2) {
                D_801A74B0[j].unk10.vy = D_801A74B0[j].unk10.vy * 2;
            }
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    work = func_800B3698(sizeof(func_80195C68_work));

    prim->anim = &D_8019E6E8;
    prim->flags = 12;
    // The colour is written as one word; the match needs the cast.
    *(u32 *)&prim->colour = 0x586880;
    alive = 0;
    work->unk10 = D_801A86A8;
    gte_SetLightMatrix(&work->unk10);
    gte_func_801ABBD8_ldbk(&work->unk10);
    for (i = 0; i < D_801A74B0_COUNT; i++) {
        if (D_801A74B0[i].unk0 & D_801A74A8_FLAG_1) {
            gte_ldv0(&D_801A74B0[i].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(D_801A74B0[i].unk6);
            prim->frame = D_801A74B0[i].unk4;
            gte_stlvnl(&work->unk40);
            VectorNormal(&work->unk40, &work->unk30);
            j = -(D_801A74B0[i].unk6 >> 4);
            work->unk40.vx += work->unk30.vx * j >> 12;
            work->unk40.vy += work->unk30.vy * j >> 12;
            work->unk40.vz += work->unk30.vz * j >> 12;
            gte_SetTransVector(&work->unk40);
            // The packet pointer is kept as the integer func_800CBC68 takes and returns.
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801A74B0[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801A74B0[i].unk0 = 0;
                } else {
                    alive++;
                    D_801A74B0[i].unk6 += D_801A74B0[i].unk6 >> 5;
                    D_801A74B0[i].unk8.vy += D_801A74B0[i].unk10.vy;
                    D_801A74B0[i].unk8.vz += D_801A74B0[i].unk10.vz;
                    D_801A74B0[i].unk10.vy -= D_801A74B0[i].unk10.vy >> 1;
                    D_801A74B0[i].unk10.vz += D_801A74B0[i].unk10.vz >> 2;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_80195C68_work));
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC < 59 || alive != 0) {
        return 0;
    }
    for (i = 0; i < D_801A74B0_COUNT; i++) {
        if (D_801A74B0[i].unk0 & D_801A74A8_FLAG_1) {
            D_801A74B0[i].unk0 = 0;
        }
    }
    return 2;
}

static void func_80198FCC(void) {
    D_801A8668_Node *task;
    s32 i;

    task = func_800B2A84(&D_801A8668, func_8019876C);
    task->unkC = 0;
    task->unk1C = 0x1200;
    task->unk1E = 0xB80;
    task->unk20 = 150;
    task->unk22 = 250;
    for (i = 0; i < D_801A88B8_COUNT; i++) {
        D_801A88B8[i].unk0 = 0;
    }
}

static s32 func_8019903C(D_801A8668_Node *arg0) {
    BattleSpritePrim *prim;
    func_80195C68_work *work;
    func_800C71D8_arg1 *points;
    s32 count;
    s32 steps;
    s32 i;
    s32 j; // a free slot, and the depth the particle moves by

    prim = func_800B3698(sizeof(BattleSpritePrim));
    work = func_800B3698(sizeof(func_80195C68_work));
    i = arg0->unkC % D_801A8958_COUNT;
    D_801A8958[i].unk0 = 1;
    work->unk8.vx = 1200;
    work->unk8.vy = 530;
    work->unk8.vz = -8500;
    ApplyMatrixSV(&D_801A86C8, &work->unk8, &work->unk0);
    work->unk0.vx += D_801A86C8.t[0];
    work->unk0.vy += D_801A86C8.t[1];
    work->unk0.vz += D_801A86C8.t[2];
    D_801A8958[i].unk4 = work->unk0;
    work->unk8.vx = -work->unk8.vx;
    ApplyMatrixSV(&D_801A86C8, &work->unk8, &work->unk0);
    work->unk0.vx += D_801A86C8.t[0];
    work->unk0.vy += D_801A86C8.t[1];
    work->unk0.vz += D_801A86C8.t[2];
    D_801A8958[i].unkC = work->unk0;
    for (count = 0; count < D_801A8958_COUNT; count++) {
        if (D_801A8958[i].unk0 == 0) {
            break;
        }
        D_801A89F8[count] = D_801A8958[i].unk4;
        D_801A8A48[count] = D_801A8958[i].unkC;
        i--;
        if (i < 0) {
            i = D_801A8958_COUNT - 1;
        }
    }
    prim->anim = &D_8019E6E8;
    prim->flags = 8;
    work->unk10 = D_801A86A8;
    gte_SetLightMatrix(&work->unk10);
    gte_func_801ABBD8_ldbk(&work->unk10);
    for (i = 0; i < D_801A74B4_COUNT; i++) {
        if (D_801A74B4[i].unk0 & D_801A74A8_FLAG_1) {
            gte_ldv0(&D_801A74B4[i].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(D_801A74B4[i].unk6);
            prim->frame = D_801A74B4[i].unk4 << 1;
            gte_stlvnl(&work->unk40);
            VectorNormal(&work->unk40, &work->unk30);
            j = -(D_801A74B4[i].unk6 >> 3);
            work->unk40.vx += work->unk30.vx * j >> 12;
            work->unk40.vy += work->unk30.vy * j >> 12;
            work->unk40.vz += work->unk30.vz * j >> 12;
            gte_SetTransVector(&work->unk40);
            // The packet pointer is kept as the integer func_800CBC68 takes and returns.
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801A74B4[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801A74B4[i].unk0 = 0;
                } else {
                    D_801A74B4[i].unk8.vx += D_801A74B4[i].unk10.vx;
                    D_801A74B4[i].unk8.vy += D_801A74B4[i].unk10.vy;
                    D_801A74B4[i].unk10.vx -= D_801A74B4[i].unk10.vx >> 1;
                    D_801A74B4[i].unk10.vy -= D_801A74B4[i].unk10.vy >> 1;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_80195C68_work));
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < arg0->unkE && count >= 2) {
        points = func_800B3698(sizeof(func_800C71D8_arg1));
        func_800C7134(count, D_801A89F8, points->unk0);
        for (i = 0; i < 8; i++) {
            func_800C71D8(count, points, &D_801A8A98[i], (i << 12) / 7);
        }
        func_800C7134(count, D_801A8A48, points->unk0);
        for (i = 0; i < 8; i++) {
            func_800C71D8(count, points, &D_801A8B58[i], (i << 12) / 7);
        }
        func_800B36B8(sizeof(func_800C71D8_arg1));
        steps = arg0->unkC < arg0->unk10.vy ? 2 : 7;
        for (i = 0; i < steps; i++) {
            for (j = 0; j < D_801A74B4_COUNT; j++) {
                if (D_801A74B4[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801A74B4_COUNT) {
                break;
            }
            D_801A74B4[j].unk0 = D_801A74A8_FLAG_1;
            D_801A74B4[j].unk4 = 0;
            D_801A74B4[j].unk6 = arg0->unk1C + rand() % arg0->unk1E;
            D_801A74B4[j].unk8 = D_801A8A98[i];
            D_801A74B4[j].unk8.vx += rand() % (arg0->unk20 * 2) - arg0->unk20;
            D_801A74B4[j].unk8.vy += rand() % (arg0->unk22 * 2) - arg0->unk22;
            D_801A74B4[j].unk8.vz += rand() % (arg0->unk20 * 2) - arg0->unk20;
            D_801A74B4[j].unk10.vx = rand() % 55 + 70;
            D_801A74B4[j].unk10.vy = rand() % 55 + 70;
            j++;
            D_801A74B4[j].unk0 = D_801A74A8_FLAG_1;
            D_801A74B4[j].unk4 = 0;
            D_801A74B4[j].unk6 = arg0->unk1C + rand() % arg0->unk1E;
            D_801A74B4[j].unk8 = D_801A8B58[i];
            D_801A74B4[j].unk8.vx += rand() % (arg0->unk20 * 2) - arg0->unk20;
            D_801A74B4[j].unk8.vy += rand() % (arg0->unk22 * 2) - arg0->unk22;
            D_801A74B4[j].unk8.vz += rand() % (arg0->unk20 * 2) - arg0->unk20;
            D_801A74B4[j].unk10.vx = -(rand() % 55 + 70);
            D_801A74B4[j].unk10.vy = rand() % 55 + 70;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < arg0->unkE) {
        return 0;
    }
    for (i = 0; i < D_801A74B4_COUNT; i++) {
        if (D_801A74B4[i].unk0 & D_801A74A8_FLAG_1) {
            D_801A74B4[i].unk0 = 0;
        }
    }
    return 2;
}

static void func_80199B44(void) {
    D_801A8668_Node *task;
    s32 i;

    task = func_800B2A84(&D_801A8668, func_8019903C);
    task->unkC = 0;
    task->unkE = 34;
    task->unk10.vy = 10;
    task->unk1C = 0x480;
    task->unk1E = 0x440;
    task->unk20 = 50;
    task->unk22 = 50;
    for (i = 0; i < D_801A8958_COUNT; i++) {
        D_801A8958[i].unk0 = 0;
    }
}

static void func_80199BC0(void) {
    D_801A8668_Node *task;
    s32 i;

    task = func_800B2A84(&D_801A8668, func_8019903C);
    task->unkC = 0;
    task->unkE = 20;
    task->unk10.vy = 0;
    task->unk1C = 0x480;
    task->unk1E = 0x440;
    task->unk20 = 50;
    task->unk22 = 50;
    for (i = 0; i < D_801A8958_COUNT; i++) {
        D_801A8958[i].unk0 = 0;
    }
}

static s32 func_80199C38(D_801A8668_Node *arg0) {
    BattleSpritePrim *prim;
    func_80195C68_work *work;
    func_800C71D8_arg1 *points;
    s32 count;
    s32 i;
    s32 j; // a free slot, and the depth the particle moves by

    work = func_800B3698(sizeof(func_80195C68_work));
    i = arg0->unkC % D_801A8958_COUNT;
    D_801A8958[i].unk0 = 1;
    work->unk8.vx = 1200;
    work->unk8.vy = 530;
    work->unk8.vz = -8500;
    ApplyMatrixSV(&D_801A86C8, &work->unk8, &work->unk0);
    work->unk0.vx += D_801A86C8.t[0];
    work->unk0.vy += D_801A86C8.t[1];
    work->unk0.vz += D_801A86C8.t[2];
    D_801A8958[i].unk4 = work->unk0;
    work->unk8.vx = -work->unk8.vx;
    ApplyMatrixSV(&D_801A86C8, &work->unk8, &work->unk0);
    work->unk0.vx += D_801A86C8.t[0];
    work->unk0.vy += D_801A86C8.t[1];
    work->unk0.vz += D_801A86C8.t[2];
    D_801A8958[i].unkC = work->unk0;
    func_800B36B8(sizeof(func_80195C68_work));
    for (count = 0; count < D_801A8958_COUNT; count++) {
        if (D_801A8958[i].unk0 == 0) {
            break;
        }
        D_801A89F8[count] = D_801A8958[i].unk4;
        D_801A8A48[count] = D_801A8958[i].unkC;
        i--;
        if (i < 0) {
            i = D_801A8958_COUNT - 1;
        }
    }
    if (arg0->unkC < arg0->unkE && count >= 2) {
        points = func_800B3698(sizeof(func_800C71D8_arg1));
        func_800C7134(count, D_801A89F8, points->unk0);
        for (i = 0; i < 5; i++) {
            func_800C71D8(count, points, &D_801A8A98[i], i << 10);
        }
        func_800C7134(count, D_801A8A48, points->unk0);
        for (i = 0; i < 5; i++) {
            func_800C71D8(count, points, &D_801A8B58[i], i << 10);
        }
        func_800B36B8(sizeof(func_800C71D8_arg1));
        for (i = 0; i < 4; i++) {
            for (j = 0; j < D_801A74B4_COUNT; j++) {
                if (D_801A74B4[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801A74B4_COUNT) {
                break;
            }
            D_801A74B4[j].unk0 = D_801A74A8_FLAG_1;
            D_801A74B4[j].unk4 = 0;
            D_801A74B4[j].unk6 = arg0->unk1C + rand() % arg0->unk1E;
            D_801A74B4[j].unk8 = D_801A8A98[i];
            D_801A74B4[j].unk8.vx += rand() % (arg0->unk20 * 2) - arg0->unk20;
            D_801A74B4[j].unk8.vy += rand() % (arg0->unk22 * 2) - arg0->unk22;
            D_801A74B4[j].unk8.vz += rand() % (arg0->unk20 * 2) - arg0->unk20;
            j++;
            D_801A74B4[j].unk0 = D_801A74A8_FLAG_1;
            D_801A74B4[j].unk4 = 0;
            D_801A74B4[j].unk6 = arg0->unk1C + rand() % arg0->unk1E;
            D_801A74B4[j].unk8 = D_801A8B58[i];
            D_801A74B4[j].unk8.vx += rand() % (arg0->unk20 * 2) - arg0->unk20;
            D_801A74B4[j].unk8.vy += rand() % (arg0->unk22 * 2) - arg0->unk22;
            D_801A74B4[j].unk8.vz += rand() % (arg0->unk20 * 2) - arg0->unk20;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    work = func_800B3698(sizeof(func_80195C68_work));
    prim->anim = &D_8019E6E8;
    prim->flags = 8;
    work->unk10 = D_801A86A8;
    gte_SetLightMatrix(&work->unk10);
    gte_func_801ABBD8_ldbk(&work->unk10);
    for (i = 0; i < D_801A74B4_COUNT; i++) {
        if (D_801A74B4[i].unk0 & D_801A74A8_FLAG_1) {
            gte_ldv0(&D_801A74B4[i].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(D_801A74B4[i].unk6);
            prim->frame = D_801A74B4[i].unk4 << 1;
            gte_stlvnl(&work->unk40);
            VectorNormal(&work->unk40, &work->unk30);
            j = -(D_801A74B4[i].unk6 >> 2);
            work->unk40.vx += work->unk30.vx * j >> 12;
            work->unk40.vy += work->unk30.vy * j >> 12;
            work->unk40.vz += work->unk30.vz * j >> 12;
            gte_SetTransVector(&work->unk40);
            // The packet pointer is kept as the integer func_800CBC68 takes and returns.
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801A74B4[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801A74B4[i].unk0 = 0;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_80195C68_work));
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC < arg0->unkE) {
        return 0;
    }
    for (i = 0; i < D_801A74B4_COUNT; i++) {
        if (D_801A74B4[i].unk0 & D_801A74A8_FLAG_1) {
            D_801A74B4[i].unk0 = 0;
        }
    }
    return 2;
}

static void func_8019A5AC(void) {
    D_801A8668_Node *task;
    s32 i;

    task = func_800B2A84(&D_801A8668, func_80199C38);
    task->unkC = 0;
    task->unkE = 99;
    task->unk1C = 0x168;
    task->unk1E = 0x148;
    task->unk20 = 8;
    task->unk22 = 8;
    for (i = 0; i < D_801A8958_COUNT; i++) {
        D_801A8958[i].unk0 = 0;
    }
}

static s32 func_8019A620(D_801A8668_Node *arg0) {
    BattleSpritePrim *prim;
    func_80195C68_work *work;
    func_800C71D8_arg1 *points;
    s32 count;
    s32 steps;
    s32 alive;
    s32 i;
    s32 j; // a free slot, and the depth the particle moves by

    work = func_800B3698(sizeof(func_80195C68_work));
    i = arg0->unkC % D_801A8958_COUNT;
    D_801A8958[i].unk0 = 1;
    work->unk8.vx = 1200;
    work->unk8.vy = 530;
    work->unk8.vz = -8500;
    ApplyMatrixSV(&D_801A86C8, &work->unk8, &work->unk0);
    work->unk0.vx += D_801A86C8.t[0];
    work->unk0.vy += D_801A86C8.t[1];
    work->unk0.vz += D_801A86C8.t[2];
    if (work->unk0.vz < -25000) {
        work->unk0.vz = -25000;
    }
    D_801A8958[i].unk4 = work->unk0;
    work->unk8.vx = -work->unk8.vx;
    ApplyMatrixSV(&D_801A86C8, &work->unk8, &work->unk0);
    work->unk0.vx += D_801A86C8.t[0];
    work->unk0.vy += D_801A86C8.t[1];
    work->unk0.vz += D_801A86C8.t[2];
    if (work->unk0.vz < -25000) {
        work->unk0.vz = -25000;
    }
    D_801A8958[i].unkC = work->unk0;
    func_800B36B8(sizeof(func_80195C68_work));
    for (count = 0; count < D_801A8958_COUNT; count++) {
        if (D_801A8958[i].unk0 == 0) {
            break;
        }
        D_801A89F8[count] = D_801A8958[i].unk4;
        D_801A8A48[count] = D_801A8958[i].unkC;
        i--;
        if (i < 0) {
            i = D_801A8958_COUNT - 1;
        }
    }
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 59 && count >= 2) {
        points = func_800B3698(sizeof(func_800C71D8_arg1));
        func_800C7134(count, D_801A89F8, points->unk0);
        for (i = 0; i < 6; i++) {
            func_800C71D8(count, points, &D_801A8A98[i], (i << 12) / 5);
        }
        func_800C7134(count, D_801A8A48, points->unk0);
        for (i = 0; i < 6; i++) {
            func_800C71D8(count, points, &D_801A8B58[i], (i << 12) / 5);
        }
        func_800B36B8(sizeof(func_800C71D8_arg1));
        steps = arg0->unkC >= 22 && arg0->unkC < 42 ? 2 : 5;
        for (i = 0; i < steps; i++) {
            for (j = 0; j < D_801A74B4_COUNT; j++) {
                if (D_801A74B4[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801A74B4_COUNT) {
                break;
            }
            D_801A74B4[j].unk0 = D_801A74A8_FLAG_1;
            D_801A74B4[j].unk4 = 0;
            D_801A74B4[j].unk6 = arg0->unk1C + rand() % arg0->unk1E;
            D_801A74B4[j].unk8 = D_801A8A98[i];
            D_801A74B4[j].unk8.vx += rand() % (arg0->unk20 * 2) - arg0->unk20;
            D_801A74B4[j].unk8.vy += rand() % (arg0->unk22 * 2) - arg0->unk22;
            D_801A74B4[j].unk8.vz += rand() % (arg0->unk20 * 2) - arg0->unk20;
            D_801A74B4[j].unk10.vx = rand() % 235 + 160;
            D_801A74B4[j].unk10.vy = rand() % 235 + 160;
            if (arg0->unkC < 42) {
                D_801A74B4[j].unk10.vz = 500;
            } else {
                D_801A74B4[j].unk10.vz = 0;
            }
            j++;
            D_801A74B4[j].unk0 = D_801A74A8_FLAG_1;
            D_801A74B4[j].unk4 = 0;
            D_801A74B4[j].unk6 = arg0->unk1C + rand() % arg0->unk1E;
            D_801A74B4[j].unk8 = D_801A8B58[i];
            D_801A74B4[j].unk8.vx += rand() % (arg0->unk20 * 2) - arg0->unk20;
            D_801A74B4[j].unk8.vy += rand() % (arg0->unk22 * 2) - arg0->unk22;
            D_801A74B4[j].unk8.vz += rand() % (arg0->unk20 * 2) - arg0->unk20;
            D_801A74B4[j].unk10.vx = -(rand() % 235 + 160);
            D_801A74B4[j].unk10.vy = rand() % 235 + 160;
            if (arg0->unkC < 42) {
                D_801A74B4[j].unk10.vz = 500;
            } else {
                D_801A74B4[j].unk10.vz = 0;
            }
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    work = func_800B3698(sizeof(func_80195C68_work));
    alive = 0;
    prim->anim = &D_8019E6E8;
    prim->flags = 8;
    work->unk10 = D_801A86A8;
    gte_SetLightMatrix(&work->unk10);
    gte_func_801ABBD8_ldbk(&work->unk10);
    for (i = 0; i < D_801A74B4_COUNT; i++) {
        if (D_801A74B4[i].unk0 & D_801A74A8_FLAG_1) {
            gte_ldv0(&D_801A74B4[i].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(D_801A74B4[i].unk6);
            prim->frame = D_801A74B4[i].unk4 << 1;
            gte_stlvnl(&work->unk40);
            VectorNormal(&work->unk40, &work->unk30);
            j = -(D_801A74B4[i].unk6 >> 2);
            work->unk40.vx += work->unk30.vx * j >> 12;
            work->unk40.vy += work->unk30.vy * j >> 12;
            work->unk40.vz += work->unk30.vz * j >> 12;
            gte_SetTransVector(&work->unk40);
            // The packet pointer is kept as the integer func_800CBC68 takes and returns.
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801A74B4[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801A74B4[i].unk0 = 0;
                } else {
                    alive++;
                    D_801A74B4[i].unk8.vx += D_801A74B4[i].unk10.vx;
                    D_801A74B4[i].unk8.vy += D_801A74B4[i].unk10.vy;
                    D_801A74B4[i].unk8.vz += D_801A74B4[i].unk10.vz;
                    D_801A74B4[i].unk10.vx -= D_801A74B4[i].unk10.vx >> 1;
                    D_801A74B4[i].unk10.vy -= D_801A74B4[i].unk10.vy >> 1;
                    D_801A74B4[i].unk10.vz += D_801A74B4[i].unk10.vz >> 2;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_80195C68_work));
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC < 59 || alive != 0) {
        return 0;
    }
    for (i = 0; i < D_801A74B4_COUNT; i++) {
        if (D_801A74B4[i].unk0 & D_801A74A8_FLAG_1) {
            D_801A74B4[i].unk0 = 0;
        }
    }
    return 2;
}

static void func_8019B254(void) {
    D_801A8668_Node *task;
    s32 i;

    task = func_800B2A84(&D_801A8668, func_8019A620);
    task->unkC = 0;
    task->unk1C = 0xC00;
    task->unk1E = 0x580;
    task->unk20 = 150;
    task->unk22 = 150;
    for (i = 0; i < D_801A8958_COUNT; i++) {
        D_801A8958[i].unk0 = 0;
    }
}

static s32 func_8019B2C0(D_801A8668_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;
    SVECTOR *from;
    SVECTOR *to;
    SVECTOR *out;
    s32 count;
    s32 ratio;
    s32 i;

    if (arg0->unkE > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unkE--;
        return 0;
    }
    i = arg0->unk10.vx >= 0 ? 100 : -100;
    rot.vx = 0;
    rot.vy = i;
    rot.vz = 1024;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = arg0->unk1C;
    scale.vz = arg0->unk20;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_801A86C8, &m, &m);
    CompMatrix(&D_801A86A8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801A61A8;
    // The colour is cleared as one word; the match needs the cast.
    *(u32 *)&prim->unk08.cv = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    count = arg0->unk10.pad - 8;
    if (arg0->unkC >= count) {
        prim->depth = (arg0->unkC - count) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    ratio = (arg0->unkC << 12) / 12;
    count = D_801A61A8[1];
    from = D_801A67C0;
    to = D_801A69C0;
    // D_801A8678 is a byte buffer that holds several kinds of data, so the vertices in it need casts.
    out = (SVECTOR *)(D_801A8678 + 0x37000);
    for (i = 0; i < count; i++, from++, to++, out++) {
        out->vx = from->vx + ((to->vx - from->vx) * ratio >> 12);
        out->vy = from->vy + ((to->vy - from->vy) * ratio >> 12);
        out->vz = from->vz + ((to->vz - from->vz) * ratio >> 12);
    }
    prim->unk04 = (s32 *)(D_801A8678 + 0x37000);
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 3, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C -= arg0->unk1E;
    arg0->unk20 += arg0->unk22;
    arg0->unk22 -= arg0->unk22 / 8;
    if (arg0->unk20 > 0x7000) {
        arg0->unk20 = 0x7000;
    }
    arg0->unkC++;
    if (arg0->unkC < arg0->unk10.pad && !(D_801A87DC & 2)) {
        return 0;
    }
    return 2;
}

static s32 func_8019B604(D_801A8668_Node *arg0) {
    D_801A8668_Node *task;
    s16 step;
    s32 count;
    s32 i;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 12) {
        step = arg0->unkC % 3;
        if (step == 1) {
            count = rand() % 2 + 1;
            for (i = 0; i < count; i++) {
                task = func_800B2A84(&D_801A8668, func_8019B2C0);
                task->unkC = 0;
                task->unkE = i + rand() % 4;
                task->unk10.vx = rand() % 400 + 1000;
                task->unk10.vy = rand() % 2000 - 1300;
                task->unk10.vz = -6000 - rand() % 3000;
                task->unk10.pad = 12;
                task->unk1C = rand() % 3072 + 0x480;
                task->unk1E = task->unk1C / 6;
                task->unk20 = task->unk22 = (rand() % 6144 + 0x680) / 2;
            }
        }
    }
    arg0->unkC++;
    return (arg0->unkC > 12) * 2;
}

static s32 func_8019B8AC(D_801A8668_Node *arg0) {
    BattleSpritePrim *prim;
    func_80195304_work *work;
    s32 alive;
    s32 angle;
    s32 i;
    s32 j;
    s32 value;

    work = func_800B3698(sizeof(func_80195304_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 2) {
        for (i = 0; i < 8; i++) {
            for (j = 0; j < D_801A74A8_COUNT; j++) {
                if (D_801A74A8[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801A74A8_COUNT) {
                break;
            }
            D_801A74A8[j].unk0 = arg0->unkE;
            D_801A74A8[j].unk4 = 0;
            D_801A74A8[j].unk6 = rand() % 3072 + 0x600;
            angle = rand() % 4096;
            value = arg0->unk1C + (rand() % ((arg0->unk1C >> 2) * 2) - (arg0->unk1C >> 2));
            D_801A74A8[j].unk8 = arg0->unk10;
            D_801A74A8[j].unk8.vx += value * rsin(angle) >> 12;
            D_801A74A8[j].unk8.vy = -(rand() % 200);
            D_801A74A8[j].unk8.vz += value * rcos(angle) >> 12;
            value = rand() % 190 + 120;
            D_801A74A8[j].unk10.vx = value * rsin(angle) >> 12;
            D_801A74A8[j].unk10.vz = value * rcos(angle) >> 12;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_8019E848;
    prim->flags = 12;
    // The colour is written as one word; the match needs the cast.
    *(u32 *)&prim->colour = 0x586880;
    alive = 0;
    work->unk8 = D_800F02C8;
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    for (j = 0; j < D_801A74A8_COUNT; j++) {
        if (D_801A74A8[j].unk0 & arg0->unkE) {
            gte_ldv0(&D_801A74A8[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(D_801A74A8[j].unk6);
            prim->frame = D_801A74A8[j].unk4;
            gte_stlvnl(&work->unk38);
            VectorNormal(&work->unk38, &work->unk28);
            i = -(D_801A74A8[j].unk6 >> 3);
            work->unk38.vx += work->unk28.vx * i >> 12;
            work->unk38.vy += work->unk28.vy * i >> 12;
            work->unk38.vz += work->unk28.vz * i >> 12;
            gte_SetTransVector(&work->unk38);
            // The packet pointer is kept as the integer func_800CBC68 takes and returns.
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801A74A8[j].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801A74A8[j].unk0 = 0;
                } else {
                    alive++;
                    D_801A74A8[j].unk8.vx += D_801A74A8[j].unk10.vx;
                    D_801A74A8[j].unk8.vz += D_801A74A8[j].unk10.vz;
                    D_801A74A8[j].unk10.vx -= D_801A74A8[j].unk10.vx >> 2;
                    D_801A74A8[j].unk10.vz -= D_801A74A8[j].unk10.vz >> 2;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_80195304_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (alive == 0) * 2;
}

static s32 func_8019BE70(D_801A8668_Node *arg0) {
    func_80195C68_work *work;
    func_8019BE70_work *draw;
    POLY_FT4 *prim;
    s32 alive;

    s32 i;
    s32 j;

    work = func_800B3698(sizeof(func_80195C68_work));
    draw = func_800B3698(sizeof(func_8019BE70_work));
    draw->unk34[0].h.id = 0x3EE4;
    draw->unk34[1].h.id = 0x36;
    draw->unk34[0].byte[0] = draw->unk34[2].byte[0] = 160;
    draw->unk34[0].byte[1] = draw->unk34[1].byte[1] = draw->unk34[1].byte[0] = draw->unk34[3].byte[0] = 192;
    draw->unk34[2].byte[1] = draw->unk34[3].byte[1] = 224;
    draw->unk30 = 0x2E808080;
    alive = 0;
    draw->unk10[0].vx = -256;
    draw->unk10[0].vy = -256;
    draw->unk10[1].vx = 256;
    draw->unk10[1].vy = -256;

    draw->unk10[2].vx = -256;
    draw->unk10[2].vy = 256;
    draw->unk10[0].vz = draw->unk10[1].vz = draw->unk10[2].vz = 0;
    work->unk10 = D_800F02C8;
    gte_SetLightMatrix(&work->unk10);
    gte_func_801ABBD8_ldbk(&work->unk10);
    draw->unk0 = D_800FA5E8->ot;
    if (D_801A87DC & 1) {
        draw->unk4 = 14;
    } else {
        draw->unk4 = 4;
    }
    prim = (POLY_FT4 *)D_800FA5F0; // the packet pointer is kept as the integer func_800CBC68 takes and returns
    for (i = 0; i < D_801A74BC_COUNT; i++) {
        if (D_801A74BC[i].unk0 & D_801A74A8_FLAG_1) {
            j = D_801A74BC[i].unk4;
            gte_ldv0(&D_801A74BC[i].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            // The colour with its code, and each texture corner with its id, is copied as one word.
            *(u32 *)&prim->r0 = D_801A756C[j];
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                j++;
                D_801A74BC[i].unk4 = j;
                if (j >= 64) {
                    D_801A74BC[i].unk0 = 0;
                } else {
                    D_801A74BC[i].unk8.vx += D_801A74BC[i].unk10.vx;
                    D_801A74BC[i].unk8.vy += D_801A74BC[i].unk10.vy;
                    D_801A74BC[i].unk8.vz += D_801A74BC[i].unk10.vz;
                }
            }
            gte_func_801ABBD8_ldrot(D_801A74BC[i].unk6);
            gte_mvlvtr();
            gte_ldv3(&draw->unk10[0], &draw->unk10[1], &draw->unk10[2]);
            gte_rtpt();
            prim->tag = EFFECT_PRIM_TAG(POLY_FT4);
            *(u32 *)&prim->u0 = draw->unk34[0].word;
            *(u32 *)&prim->u1 = draw->unk34[1].word;
            *(u32 *)&prim->u2 = draw->unk34[2].word;
            *(u32 *)&prim->u3 = draw->unk34[3].word;
            gte_stflg(&draw->unk8);
            if (!(draw->unk8 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                prim->x3 = prim->x1;
                prim->y3 = prim->y2;
                gte_stsz(&draw->unkC);
                addPrim(&draw->unk0[draw->unkC >> draw->unk4], prim);
                prim++;
                alive++;
            }
        }
    }
    D_800FA5F0 = (s32)prim;
    func_800B36B8(sizeof(func_8019BE70_work));
    func_800B36B8(sizeof(func_80195C68_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    work = func_800B3698(sizeof(func_80195C68_work));
    if (arg0->unkC < 308) {
        for (i = 0; i < 28; i++) {
            for (j = 0; j < D_801A74BC_COUNT; j++) {
                if (D_801A74BC[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801A74BC_COUNT) {
                break;
            }
            D_801A74BC[j].unk0 = D_801A74A8_FLAG_1;
            D_801A74BC[j].unk4 = 0;
            D_801A74BC[j].unk6 = rand() % 1536 + 0x600;
            D_801A74BC[j].unk8.vx = (rand() % 20000 - 10000) * 2;
            D_801A74BC[j].unk8.vy = rand() % 20000 - 10000;
            D_801A74BC[j].unk8.vz = (rand() % 20000 - 10000) * 2;
            D_801A74BC[j].unk10.vx = rand() % 48 - 24;
            D_801A74BC[j].unk10.vy = rand() % 48 - 24;
            D_801A74BC[j].unk10.vz = rand() % 48 - 24;
        }
    }
    func_800B36B8(sizeof(func_80195C68_work));
    arg0->unkC++;
    if (arg0->unkC < 308 || alive != 0) {
        return 0;
    }
    return 2;
}

static s32 func_8019C514(D_801A8668_Node *arg0) {
    BattleSpritePrim *prim;
    u32 *ot;
    func_8019C514_work *work;
    s32 alive;
    s32 value;
    s32 i;
    s32 j;

    if (arg0->unk10.pad > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unk10.pad--;
        return 0;
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    work = func_800B3698(sizeof(func_8019C514_work));
    alive = 0;
    prim->anim = &D_8019EA50;
    prim->flags = 0x208;
    if (arg0->unkC < 5) {
        func_800C96E4(&arg0->unk10, arg0->unk1C, -(arg0->unk1C >> 3));
        prim->frame = arg0->unkC;
        // The packet pointer is kept as the integer func_800CBC68 takes and returns.
        D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
    }
    prim->anim = &D_8019E98C;
    work->unk0.vx = 0;
    work->unk0.vy = 0;
    work->unk0.vz = 0;
    RotMatrixYXZ(&work->unk0, &work->unk8);
    work->unk8.t[0] = arg0->unk10.vx;
    work->unk8.t[1] = arg0->unk10.vy;
    work->unk8.t[2] = arg0->unk10.vz;
    CompMatrix(&D_801A86A8, &work->unk8, &work->unk8);
    SetRotMatrix(&work->unk8);
    SetTransMatrix(&work->unk8);
    work->unk68.vx = work->unk68.vz = ONE;
    for (i = 0; i < D_801A74B8_COUNT; i++) {
        if (D_801A74B8[i].unk0 == arg0->unkE) {
            func_80193824(&work->unk28);
            work->unk28.t[0] = D_801A74B8[i].unk8.vx;
            work->unk28.t[1] = D_801A74B8[i].unk8.vy;
            work->unk28.t[2] = D_801A74B8[i].unk8.vz;
            work->unk68.vy = D_801A74B8[i].unk6;
            ScaleMatrix(&work->unk28, &work->unk68);
            work->unk78.vx = D_801A74B8[i].unk10.vx;
            work->unk78.vy = D_801A74B8[i].unk10.vy;
            work->unk78.vz = D_801A74B8[i].unk10.vz;
            VectorNormal(&work->unk78, &work->unk78);
            value = func_800C6EAC(&D_801A755C, &work->unk78, &work->unk88);
            func_800C6F88(value, &work->unk48, &work->unk88);
            MulMatrix2(&work->unk48, &work->unk28);
            CompMatrix(&work->unk8, &work->unk28, &work->unk28);
            SetRotMatrix(&work->unk28);
            SetTransMatrix(&work->unk28);
            prim->frame = D_801A74B8[i].unk4;
            ot = D_800FA5E8->ot;
            D_800FA5F0 = (s32)func_800C9E10(prim, ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801A74B8[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801A74B8[i].unk0 = 0;
                } else {
                    alive++;
                    D_801A74B8[i].unk8.vx += D_801A74B8[i].unk10.vx;
                    D_801A74B8[i].unk8.vy += D_801A74B8[i].unk10.vy;
                    D_801A74B8[i].unk8.vz += D_801A74B8[i].unk10.vz;
                    D_801A74B8[i].unk10.vx -= D_801A74B8[i].unk10.vx >> 1;
                    D_801A74B8[i].unk10.vy -= D_801A74B8[i].unk10.vy >> 1;
                    D_801A74B8[i].unk10.vz -= D_801A74B8[i].unk10.vz >> 1;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_8019C514_work));
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    work = func_800B3698(sizeof(func_8019C514_work));
    if (arg0->unkC >= 0 && arg0->unkC < 5) {
        for (i = 0; i < 6; i++) {
            for (j = 0; j < D_801A74B8_COUNT; j++) {
                if (D_801A74B8[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801A74B8_COUNT) {
                break;
            }
            D_801A74B8[j].unk0 = arg0->unkE;
            D_801A74B8[j].unk4 = 0;
            D_801A74B8[j].unk6 = rand() % 4096 + 0x1400;
            work->unk68.vx = rand() % 4096 - 0x800;
            work->unk68.vy = rand() % 4096 - 0x800;
            work->unk68.vz = rand() % 4096 - 0x800;
            VectorNormal(&work->unk68, &work->unk68);
            value = rand() % 400 + 300;
            D_801A74B8[j].unk8.vx = value * work->unk68.vx >> 12;
            D_801A74B8[j].unk8.vy = value * work->unk68.vy >> 12;
            D_801A74B8[j].unk8.vz = value * work->unk68.vz >> 12;
            value = rand() % 260 + 220;
            D_801A74B8[j].unk10.vx = value * work->unk68.vx >> 12;
            D_801A74B8[j].unk10.vy = value * work->unk68.vy >> 12;
            D_801A74B8[j].unk10.vz = value * work->unk68.vz >> 12;
        }
    }
    func_800B36B8(sizeof(func_8019C514_work));
    arg0->unkC++;
    if (arg0->unkC < 4 || alive != 0) {
        return 0;
    }
    return 2;
}

static void func_8019CB5C(void) {
    D_801A8668_Node *task;
    s32 count;
    s32 i;

    count = rand() % 4 + 5;
    for (i = 0; i < count; i++) {
        task = func_800B2A84(&D_801A8668, func_8019C514);
        task->unkC = 0;
        task->unkE = 1 << (i + 1);
        task->unk10.vx = rand() % 1000 + 1000;
        task->unk10.vy = rand() % 1200 - 800;
        task->unk10.vz = rand() % 9000 - 4300;
        task->unk10.pad = i * 2 + rand() % 12;
        task->unk1C = rand() % 4096 + 0x1600;
    }
}

static s32 func_8019CD28(D_801A8668_Node *arg0) {
    SVECTOR pos;
    MATRIX m;
    BattleEffectSlot *slot;
    D_801A8CD8_Struct *entry;
    D_801A8668_Node *task;
    s32 index;

    index = arg0->unkE;
    D_800EF2D0[index].flags |= BATTLE_SLOT_FLAG_UNK20 | BATTLE_SLOT_FLAG_UNK1000;
    D_800EF2D0[index].unkC = arg0->unk18 * arg0->unkC / 16;
    D_800EF2D0[index].facing = ONE * arg0->unkC / 16;
    pos.vx = arg0->unk10.vx - D_801A8CD8[index].unkC.vx;
    pos.vy = arg0->unk10.vy - D_801A8CD8[index].unkC.vy;
    pos.vz = arg0->unk10.vz - D_801A8CD8[index].unkC.vz;
    // The four halfwords from unkC on are used as one vector.
    RotMatrixYXZ((SVECTOR *)&D_800EF2D0[index].unkC, &m);
    ApplyMatrixSV(&m, &pos, &pos);
    D_800EF2D0[index].pos.vx = arg0->unk10.vx - pos.vx;
    D_800EF2D0[index].pos.vy = arg0->unk10.vy - pos.vy;
    D_800EF2D0[index].pos.vz = arg0->unk10.vz - pos.vz;
    if (arg0->unkC < 16) {
        D_800EF2D0[index].pos.vx += D_801A8CD8[index].unk14.vx;
        D_800EF2D0[index].pos.vy += D_801A8CD8[index].unk14.vy;
        D_800EF2D0[index].pos.vz += D_801A8CD8[index].unk14.vz;
    } else if (arg0->unkC < 50) {
        if (arg0->unkC == 16) {
            arg0->unk20 = -9000;
            arg0->unk22 = 1125;
        }
        D_800EF2D0[index].pos.vy += arg0->unk20;
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 16) {
        D_801A8CD8[index].unk14.vx += D_801A8CD8[index].unk1C.vx;
        D_801A8CD8[index].unk14.vy += D_801A8CD8[index].unk1C.vy;
        D_801A8CD8[index].unk14.vz += D_801A8CD8[index].unk1C.vz;
    } else if (arg0->unkC >= 42) {
        arg0->unk20 += arg0->unk22;
    }
    arg0->unkC++;
    if (arg0->unkC < 50) {
        return 0;
    }
    D_800EF2D0[index].flags &= ~(BATTLE_SLOT_FLAG_UNK20 | BATTLE_SLOT_FLAG_UNK1000);
    D_800EF2D0[index].flags |= D_801A8CD8[index].unk0;
    slot = &D_800EF2D0[index];
    slot->pos = D_801A8CD8[index].unkC;
    *(SVECTOR *)&slot->unkC = D_801A8CD8[index].unk4;
    task = func_800B2A84(&D_801A8668, func_8019B8AC);
    task->unkC = 0;
    task->unkE = arg0->unk1A;
    task->unk10 = D_801A8CD8[index].unkC;
    task->unk1C = slot->unk026 * 125 >> 8;
    return 2;
}

static void func_8019D0B4(void) {
    SVECTOR base;
    VECTOR dir;
    D_801A8668_Node *task;

    BattleEffectSlot *slot;


    s32 index;
    s32 value;
    s32 i;

    func_800B37E0(D_801A7818->unk002, &base);
    for (i = 0; i < D_801A7818->anims->unk010; i++) {
        index = D_801A7818->anims->parts[i].half[0].unk0;
        task = func_800B2A84(&D_801A8668, func_8019CD28);
        task->unkC = 0;
        task->unkE = index;
        value = rand();
        slot = &D_800EF2D0[index];
        task->unk18 = (value % 2 + 1) << 12;
        task->unk1A = 1 << (i + 1);
        func_800B3960(slot, 241, 0, &task->unk10);

        D_801A8CD8[index].unk0 = slot->flags & (BATTLE_SLOT_FLAG_UNK20 | BATTLE_SLOT_FLAG_UNK1000);
        D_801A8CD8[index].unkC = slot->pos;
        // The four halfwords from unkC on are copied as one vector.
        D_801A8CD8[index].unk4 = *(SVECTOR *)&slot->unkC;
        dir.vx = task->unk10.vx - base.vx;
        dir.vy = task->unk10.vy - base.vy;
        dir.vz = task->unk10.vz - base.vz;
        if (dir.vz < 0) {
            dir.vz = -dir.vz;
        }
        VectorNormal(&dir, &dir);
        D_801A8CD8[index].unk14.vx = D_801A8CD8[index].unk14.vy = D_801A8CD8[index].unk14.vz = 0;
        D_801A8CD8[index].unk1C.vx = base.vx + (dir.vx * 15000 >> 12) + (rand() % 6000 - 3000);
        D_801A8CD8[index].unk1C.vy = base.vy + (dir.vy * 15000 >> 12) + (rand() % 6000 - 3000);
        D_801A8CD8[index].unk1C.vz = base.vz + (dir.vz * 15000 >> 12) + (rand() % 6000 - 3000);
        D_801A8CD8[index].unk1C.vx = (D_801A8CD8[index].unk1C.vx - task->unk10.vx) / 16;
        D_801A8CD8[index].unk1C.vy = (D_801A8CD8[index].unk1C.vy - task->unk10.vy) / 16;
        D_801A8CD8[index].unk1C.vz = (D_801A8CD8[index].unk1C.vz - task->unk10.vz) / 16;
    }
}

static s32 func_8019D48C(D_801A8668_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801A8678 + 0x10000, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

static s32 func_8019D4EC(D_801A8668_Node *arg0) {
    VECTOR scale;
    BattleEffectSlot *slot;
    s32 frame;

    if (arg0->unkC == 0) {
        func_80193824(&D_801A8708.mtx);
        D_801A8708.mtx.t[0] = D_801A8708.mtx.t[1] = 0;
        // D_801A8678 is a byte buffer that holds several kinds of data, so the records in it need casts.
        func_801934E0(&D_801A8708, &D_801A87A8, (func_801934E0_arg2 *)D_801A8678, 15);
        D_801A87E4 = &D_801A87A8.unkC.mesh.skeleton->unk002;
        arg0->unk1C = *D_801A87E4;
    }
    // Each test below takes off the length of the phase before it, so frame counts from the start of its own phase.
    frame = arg0->unkC;
    if (frame < 35) {
        *D_801A87E4 = arg0->unk1C / 4;
        D_801A8708.mtx.m[0][0] = D_801A8708.mtx.m[1][1] = D_801A8708.mtx.m[2][2] = 0x2000;
        D_801A8708.mtx.t[2] = 25000;
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            if (frame == 0) {
                func_80193564(&D_801A8708, 0);
            }
            if (frame == 1) {
                func_801937F8(func_801972A4);
            }
            if (frame == 14) {
                func_80196D30();
            }
        }
        func_80193608(&D_801A8708, &D_801A86A8);
    } else if ((frame -= 35) < 9) {
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            if (frame == 1) {
                func_801970F8();
            }
            if (frame == 0) {
                func_80197F08();
                func_80199B44();
            }
            D_801A8708.mtx.t[2] -= 400;
            func_80193594(&D_801A8708);
        }
        if (frame != 0) {
            func_80193608(&D_801A8708, &D_801A86A8);
        }
    } else if ((frame -= 9) < 25) {
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            D_801A8708.mtx.t[2] -= 600;
            func_80193594(&D_801A8708);
        }
        func_80193608(&D_801A8708, &D_801A86A8);
    } else if ((frame -= 25) < 100) {
        *D_801A87E4 = arg0->unk1C / 10;
        D_801A8708.mtx.m[0][0] = D_801A8708.mtx.m[1][1] = D_801A8708.mtx.m[2][2] = ONE;
        D_801A8708.mtx.t[2] = 0;
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            if (frame == 0) {
                func_80193564(&D_801A8708, 1);
            } else {
                func_80193594(&D_801A8708);
            }
            if (frame == 0) {
                func_801937F8(func_80195C68);
            }
            if (frame == 1) {
                func_8019714C();
                func_801986F4();
                func_8019A5AC();
            }
        }
        if (frame != 0) {
            func_80193608(&D_801A8708, &D_801A86A8);
        }
    } else if ((frame -= 100) < 20) {
        *D_801A87E4 = arg0->unk1C / 4;
        D_801A8708.mtx.m[0][0] = D_801A8708.mtx.m[1][1] = D_801A8708.mtx.m[2][2] = 0x2000;
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            if (frame == 0) {
                D_801A8708.mtx.t[2] = 29000;
                func_80193564(&D_801A8708, 0);
            }
            if (frame == 1) {
                func_80193AEC();
            }
            if (frame == 0) {
                func_80193C7C();
            }
            if (frame == 1) {
                func_801966C0();
            }
            if (frame == 19) {
                func_80193B58();
            }
            if (frame == 1) {
                func_801971A0();
            }
            if (frame == 0) {
                func_80197F88();
                func_80199BC0();
            }
            D_801A8708.mtx.t[2] -= 1000;
            func_80193594(&D_801A8708);
        }
        if (frame != 0) {
            func_80193608(&D_801A8708, &D_801A86A8);
            scale.vx = scale.vy = scale.vz = 0x800;
            ScaleMatrix(&D_800F02C8, &scale);
        }
    } else if ((frame -= 20) < 22) {
        *D_801A87E4 = arg0->unk1C / 4;
        D_801A8708.mtx.m[0][0] = D_801A8708.mtx.m[1][1] = D_801A8708.mtx.m[2][2] = 0x4000;
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            if (frame == 0) {
                D_801A8708.mtx.t[2] = 28000;
                func_80193594(&D_801A8708);
                func_8019672C();
            }
            if (frame == 1) {
                func_801971F4();
            }
            if (frame == 0) {
                func_80198FCC();
                func_8019B254();
            }
            if (frame == 4) {
                func_801937F8(func_8019B604);
            }
            D_801A8708.mtx.t[2] -= 800;
            func_80193594(&D_801A8708);
        }
        if (frame != 0) {
            func_80193608(&D_801A8708, &D_801A86A8);
        }
    } else if ((frame -= 22) < 31) {
        *D_801A87E4 = arg0->unk1C / 4;
        D_801A8708.mtx.m[0][0] = D_801A8708.mtx.m[1][1] = D_801A8708.mtx.m[2][2] = 0x4000;
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            if (frame == 0) {
                D_801A8708.mtx.t[2] = 32000;
                func_80193AEC();
                func_80193BC4();
                D_801A87DC |= 2;
            }
            if (frame == 20) {
                func_801937F8(func_8019679C);
            }
            if (frame >= 21) {
                D_801A8708.mtx.t[2] -= 1800;
            }
            func_80193594(&D_801A8708);
        }
        if (frame != 0) {
            func_80193608(&D_801A8708, &D_801A86A8);
        }
    } else if ((frame -= 31) < 40) {
        *D_801A87E4 = arg0->unk1C / 4;
        D_801A8708.mtx.m[0][0] = D_801A8708.mtx.m[1][1] = D_801A8708.mtx.m[2][2] = 0x4000;
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            if (frame == 0) {
                D_801A8708.mtx.t[2] = 28000;
                func_8019724C();
            }
            if (frame == 3) {
                func_8019D0B4();
            }
            if (frame == 2) {
                func_8019CB5C();
            }
            if (frame == 3) {
                func_800C6D3C(0, 1, 4, 128);
            }
            D_801A8708.mtx.t[2] -= 4800;
            func_80193594(&D_801A8708);
        }
        if (frame != 0) {
            func_80193608(&D_801A8708, &D_801A86A8);
        }
    } else if ((frame -= 40) < 4) {
        func_80193608(&D_801A8708, &D_801A86A8);
    }
    slot = &D_801A8708;
    CompMatrix(&slot->mtx, &slot->unk060.mesh->skeleton->joints[1].mtx, &D_801A86C8);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC < 279) {
        return 0;
    }
    D_801A87DC |= 1;
    return 2;
}

static s32 func_8019DC00(D_801A8668_Node *arg0) {
    s32 frame;

    D_801A86E8 = D_800F02C8;
    CompMatrix(&D_800F02C8, &D_801A8688, &D_801A86A8);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        if (D_800EEC5C & BATTLE_STATE_UNK001) { return 0;} if (func_800C5490() < 0) {
            return 0;
        }
    }
    if (arg0->unkC == 0) {
        func_801927A4(D_801A766C, &D_801A8688, &D_801A8708);
        func_80193F24();
        func_80193D14();
        func_800C49A8(D_801A8F10, &D_801A87E8);
        D_801A87E0 = startVibration(D_801A6BB8, 1, 128);
    }
    // Each test below takes off the length of the phase before it, so frame counts from the start of its own phase.
    frame = arg0->unkC;
    if (frame < 30) {
        if (frame == 4) {
            func_800C4764(D_801A6CEC, 0, 128);
        }
        if (frame == 5) {
            func_800C52D0(555, D_801A8678 + 0x10000);
        }
        if (frame == 15) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800BB084(D_801A8678 + 0x10000);
            func_800C52D0(556, D_801A8678);
        }
        if (frame == 1) {
            func_80194B54();
        }
        if (frame == 15) {
            func_80193A64();
        }
        if (frame == 20) {
            func_80194FA0();
            func_801937F8(func_8019BE70);
        }
    } else if ((frame -= 30) < 15) {
        if (frame == 0) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800C52D0(557, D_801A8678 + 0x10000);
        }
    } else if ((frame -= 15) < 15) {
    } else if ((frame -= 15) < 25) {
    } else if ((frame -= 25) < 18) {
        if (frame == 0) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800C52D0(558, D_801A8F10);
        }
        if (frame == 10) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800C49A8(D_801A8F10, &D_801A87E8);
        }
        if (frame == 0) {
            func_80195808();
        }
    } else if ((frame -= 18) < 20) {
        if (frame == 0) {
            func_80193B58();
            func_80195C18();
        }
    } else if ((frame -= 20) < 36) {
        if (frame == 1) {
            func_800C4A00(128, 0, 96);
            func_801937F8(func_8019D4EC);
        }
    } else if ((frame -= 36) < 9) {
        if (frame == 1) {
            func_800C4764(D_801A6F24, 0, 128);
        }
    } else if ((frame -= 9) < 25) {
        if (frame == 0) {
            func_800C52D0(559, D_801A8F10);
        }
        if (frame == 10) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800C49A8(D_801A8F10, &D_801A87E8);
        }
    } else if ((frame -= 25) < 100) {
    } else if ((frame -= 100) < 20) {
        if (frame == 1) {
            func_800C4764(D_801A70E4, 0, 128);
            func_800C4A00(128, 0, 96);
        }
        if (frame == 0) {
            func_800C52D0(560, D_801A8F10);
        }
    } else if ((frame -= 20) < 22) {
        if (frame == 0) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800C49A8(D_801A8F10, &D_801A87E8);
        }
    } else if ((frame -= 22) < 20) {
        if (frame == 1) {
            func_800C4764(D_801A71EC, 0, 128);
        }
        if (frame == 0) {
            func_800C4A00(128, 0, 96);
            func_800C52D0(561, D_801A8F10);
        }
    } else if ((frame -= 20) < 10) {
        if (frame == 0) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800C49A8(D_801A8F10, &D_801A87E8);
        }
    } else if ((frame -= 10) < 40) {
        if (frame == 1) {
            func_800C4A00(128, 0, 96);
        }
    } else if ((frame -= 40) < 18) {
        if (frame == 12) {
            func_800C4764(D_801A73BC, 0, 128);
        }
        if (frame == 0) {
            func_80193AA8();
            func_800BB084(D_801A8678 + 0x10000);
        }
        if (frame == 1) {
            func_801937F8(func_8019D48C);
        }
        if (frame == 15 && isVibrationPlaying(D_801A87E0) != 0) {
            stopVibration(D_801A87E0);
        }
    }
    if (arg0->unkC == 420) {
        func_800C00D8(D_801A7818->anims->parts, D_801A7818->anims->unk010);
    }
    arg0->unkC++;
    if (arg0->unkC < 424) {
        return 0;
    }
    func_80193848();
    func_80193AEC();
    func_800C6DB4(0, 0);
    return 2;
}

static s32 func_8019E1E8(D_801A7848_Node *arg0) {
    s32 done;

    done = func_800B2B68(&D_801A8668) == 0 ? 2 : 0;
    arg0->unkC++;
    return done;
}
