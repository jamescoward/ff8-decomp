/**
 * @file effect_291_2990.c
 * @brief Pandemona Summon (Tornado Zone)
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object12.h"
#include "battle/bc_object15.h"
#include "effect/gte_func_801A459C.h"
#include "effect/lib/func_801A2ABC.h"
#include "peripherals/vibration.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgpu.h"
#include "battle/bc_object14.h"
#include "effect/lib/rot.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_291_2990.h"
#include "battle/bc_object1.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "battle/bc_object16.h"
#include "battle/bc_object13.h"
#include "battle/bc_object11.h"

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
} D_801B3C68_Entry;

extern D_801B3C68_Entry D_801B3C68[];

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ u8 unk20;
    /** 0x21 */ u8 unk21;
    /** 0x22 */ u8 unk22;
    /** 0x23 */ u8 pad23;
} func_80194B88_node;

typedef struct {
    /** 0x00 */ s32 words[4];
    /** 0x10 */ s16 unk10;
} func_80194424_rot;

extern EffectAnimSet *D_801B3BC4;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
} func_80193408_depth;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s16 unk8[4];
    /** 0x10 */ s16 unk10[4];
} func_80193408_colour;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_80193408_anim;

typedef union {
    s32 *word;
    u16 *half;
    s16 *shalf;
    func_80193408_colour *colour;
    func_80193408_depth *depth;
    func_80193408_anim *anim;
} func_80193408_slot;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_80193408_depthKey;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4[2];
    /** 0x08 */ s32 unk8[3];
} func_80193408_animKey;

typedef union {
    s32 *word;
    u16 *half;
    func_80193408_depthKey *depth;
    func_80193408_animKey *anim;
} func_80193408_table;

static s32 *func_801931FC(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5);

#define FUNC_80193194_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_80193194_arg1;

static void func_80193194(s32 arg0, func_80193194_arg1 *arg1, s32 *arg2);

#define FUNC_8019312C_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_8019312C_arg1;

static void func_8019312C(s32 arg0, func_8019312C_arg1 *arg1, s16 *arg2);

void func_80193A48(void);

static void func_80193A28(void);

void func_80193AA8(s32 arg0);

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 *unk4;
} D_801B3C64_Entry;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ D_801B3C64_Entry unk8[0];
} D_801B3C64_Struct;

extern D_801B3C64_Struct *D_801B3C64;

void func_80193BB0(void);

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ SVECTOR unk8[1];
} func_80196A1C_model;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
} func_8019406C_arg2;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ func_800BB1B4_arg1 unk30;
} func_80193E68_work; /* 0x5C */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
    /** 0x4C */ SVECTOR unk4C;
    /** 0x54 */ SVECTOR unk54;
} func_80194190_work; /* 0x5C */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ u16 unk22;
    /** 0x24 */ u8 *unk24;
    /** 0x28 */ SVECTOR *unk28;
} func_80192B24_arg2; /* 0x2C */

typedef struct {
    /** 0x00 */ BattleEffectSlot *unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ u8 unk1C;
    /** 0x1D */ u8 unk1D;
    /** 0x1E */ u8 unk1E;
    /** 0x1F */ u8 pad1F;
} func_801973D4_target; /* 0x20 */

typedef struct {
    /** 0x00 */ SVECTOR unk0; // its pad counts the frames left
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s8 unk14;
    /** 0x15 */ s8 unk15;
    /** 0x16 */ u8 unk16;
    /** 0x17 */ u8 pad17;
} func_801952B0_ret; /* 0x18 */

#define FUNC_801952B0_COUNT 128

typedef struct {
    /** 0x0000 */ func_800B2A84_Node node;
    /** 0x000C */ s16 unkC;
    /** 0x0010 */ s32 unk10;
    /** 0x0014 */ func_801973D4_target unk14[10];
    /** 0x0154 */ BattleEffectSlot unk154;
    /** 0x01F0 */ s32 unk1F0[0x22C / 4];
    /** 0x041C */ s32 unk41C[4];
    /** 0x042C */ func_801952B0_ret unk42C[FUNC_801952B0_COUNT];
    /** 0x102C */ func_801952B0_ret *unk102C;
} func_801973D4_arg0; /* 0x1030 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ func_801973D4_target *unkC;
    /** 0x10 */ s32 unk10[0x180 / 4];
} func_801947A0_arg0; /* 0x190 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ func_801973D4_target *unkC;
    /** 0x10 */ s32 unk10[0x8C / 4];
} func_80194864_arg0; /* 0x9C */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
} func_80194928_arg0; /* 0x1C */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s8 unk14;
    /** 0x15 */ s8 unk15;
    /** 0x16 */ s8 unk16;
    /** 0x17 */ u8 pad17;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
} func_80194A6C_arg0; /* 0x1C */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x2];
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s32 unk20;
    /** 0x24 */ func_80194B88_node unk24[30];
} func_80194FCC_arg0; /* 0x45C */

typedef struct {
    /** 0x00000 */ func_801947A0_arg0 unk0[4];
    /** 0x00640 */ func_80194864_arg0 unk640[12];
    /** 0x00D90 */ func_80194FCC_arg0 unkD90[3];
    /** 0x01AA4 */ func_80194928_arg0 unk1AA4[64];
    /** 0x021A4 */ func_801973D4_arg0 unk21A4[1];
    /** 0x031D4 */ SVECTOR unk31D4[0x800];
    /** 0x071D4 */ u8 unk71D4[2][0xE000];
    /** 0x231D4 */ D_801B3C64_Struct unk231D4;
    /** 0x231DC */ D_801B3C64_Entry unk231DC[8];
    /** 0x2321C */ u8 unk2321C[0x4];
    /** 0x23220 */ u8 unk23220[0x2786C - 0x23220];
    /** 0x2786C */ u8 unk2786C[0x2C074 - 0x2786C];
    /** 0x2C074 */ u8 unk2C074[0x2EAA0 - 0x2C074];
    /** 0x2EAA0 */ u8 unk2EAA0[0x30760 - 0x2EAA0];
    /** 0x30760 */ u8 unk30760[0x31220 - 0x30760];
    /** 0x31220 */ u8 unk31220[1];
} D_801B7C98_data;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_8019AB2C_arg0; /* 0x14 */

typedef struct {
    /** 0x00 */ u32 *unk0;
    /** 0x04 */ s32 *unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ u32 unk14;
} func_8019535C_arg0; /* 0x18 */

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u32 unk18;
} func_8019535C_rec; /* 0x1C */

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
} func_8019535C_packet; /* 0x28 */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ MATRIX unk20;
    /** 0x40 */ func_8019535C_arg0 unk40;
} func_80195678_work; /* 0x58 */

typedef struct {
    /** 0x00 */ func_80196A1C_model *unk0;
    /** 0x04 */ SVECTOR *unk4;
    /** 0x08 */ union {
        /** 0x00 */ u32 word;
        /** 0x00 */ u8 bytes[4];
    } unk8;
    /** 0x0C */ u8 padC[0x18 - 0xC];
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s32 unk1C;
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
    /** 0x24 */ RECT unk24;
    /** 0x2C */ RECT unk2C;
    /** 0x34 */ u8 *unk34;
    /** 0x38 */ s32 unk38;
    /** 0x3C */ u8 pad3C[0x4];
    /** 0x40 */ s32 unk40;
    /** 0x44 */ s32 unk44;
    /** 0x48 */ SVECTOR unk48;
    /** 0x50 */ u8 pad50[0x1C];
} func_801968D8_arg0; /* 0x6C */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_801968D8_arg0 unk20;
} func_80196A1C_work; /* 0x8C */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_801A2ABC_arg0 unk20;
} func_801973D4_work; /* 0x8C */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ func_801A2ABC_arg0 unk28;
} func_80196D8C_work; /* 0x94 */

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ u8 pad6[0x2];
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
} D_801B7C68_Entry; /* 0xC */

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
} func_80195DC8_rec;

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
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
    /** 0x24 */ u32 unk24;
} func_80195DC8_packet;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u32 unk18;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u32 unk20;
} func_801962C4_rec;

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
    /** 0x28 */ u32 unk28;
    /** 0x2C */ u16 unk2C;
    /** 0x2E */ u16 unk2E;
    /** 0x30 */ u32 unk30;
} func_801962C4_packet;

#define FUNC_80195DC8_SCREEN_HEIGHT 216
#define FUNC_80195DC8_SCREEN_WIDTH 320
#define FUNC_80195DC8_GTE_FLAG_40000 0x40000
#define FUNC_80195DC8_GTE_FLAG_20000 0x20000
#define FUNC_80195DC8_FLAG_80 0x80
#define FUNC_80195DC8_FLAG_40 0x40
#define FUNC_80195DC8_FLAG_20 0x20
#define FUNC_80195DC8_FLAG_10 0x10
#define FUNC_80195DC8_FLAG_8 0x8
#define FUNC_80195DC8_FLAG_4 0x4
#define FUNC_80195DC8_FLAG_2 0x2
#define FUNC_80195DC8_FLAG_1 0x1

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x2];
    /** 0x10 */ s16 unk10;
    /** 0x12 */ u8 pad12[0x2];
    /** 0x14 */ u32 unk14;
} func_80197190_work;

extern u8 D_8019B340[];
extern u8 D_8019B344[];
extern u8 D_8019B34C[];
extern u8 D_8019B354[];
extern s32 *D_8019B83C[];
extern func_80196A1C_model D_8019B84C;
extern func_80196A1C_model D_8019BFF4;
extern func_80196A1C_model D_8019C1DC;
extern func_80196A1C_model D_8019C6BC;
extern func_80196A1C_model D_8019FAE4;
extern func_80196A1C_model D_801A07EC;
extern func_80196A1C_model D_801A1754;
extern func_80196A1C_model D_801A1D6C;
extern func_80196A1C_model D_801A3454;
extern func_80196A1C_model D_801A3D6C;
extern func_80196A1C_model D_801A6E24;
extern func_80196A1C_model D_801A7A1C;
extern func_80196A1C_model D_801A8614;
extern func_80196A1C_model D_801A995C;
extern func_80196A1C_model D_801AA424;
extern BattleSpriteAnim D_801AB524;
extern BattleSpriteAnim D_801AB668;
extern EffectPoseModel D_801AB7AC;
extern EffectPoseModel D_801AC500;
extern EffectPoseModel D_801AD010;
extern u8 D_801B32AC[];
extern u8 D_801B34A4[];
extern u8 D_801B3648[];
extern u8 D_801B3860[];
extern u8 D_801B39AC[];
extern u8 D_801B3A74[];
extern BattleEffectSlot *D_801B3BC8;
extern func_800B2A84_List D_801B3BCC;
extern func_800B2A84_List D_801B3BDC;
extern func_800B2A84_List D_801B3BEC;
extern func_800B2A84_List D_801B3BFC;
extern func_800B2A84_List D_801B3C0C;
extern func_800B2A84_List D_801B3C1C;
extern func_8019AB2C_arg0 D_801B3C2C;
extern void *D_801B3C40;
extern s32 D_801B3C44;
extern s32 D_801B3C4C;
extern s32 D_801B3C50;
extern s32 D_801B3C54;
extern SVECTOR D_801B3C58;
extern D_801B7C98_data *D_801B3C60;
extern D_801B7C68_Entry D_801B7C68[];
extern D_801B7C98_data D_801B7C98;
extern u8 D_801E92B8[];

static void func_80193E68(BattleEffectSlot *arg0, SVECTOR *arg1, SVECTOR *arg2, VECTOR *arg3);
static void func_8019406C(BattleEffectSlot *arg0, D_800F05F0_Entry *arg1, func_8019406C_arg2 *arg2);
static s32 func_80194190(BattleEffectSlot *arg0, s32 arg1, SVECTOR *arg2, s32 arg3, s32 arg4);
static s32 func_801947A0(func_801947A0_arg0 *arg0);
static s32 func_80194864(func_80194864_arg0 *arg0);
static s32 func_80194928(func_80194928_arg0 *arg0);
static s32 func_80194A6C(func_80194A6C_arg0 *arg0);
static void *func_80194C4C(s32 *arg0, func_80194B88_node *arg1, s32 arg2, u32 *arg3, s32 arg4, void *arg5);
static s32 func_80194FCC(func_80194FCC_arg0 *arg0);
static void func_80195288(func_801973D4_arg0 *arg0);
static func_801952B0_ret *func_801952B0(func_801973D4_arg0 *arg0);
void *func_8019535C(func_8019535C_arg0 *arg0, u32 *arg1, s32 arg2, func_8019535C_packet *arg3);
static void *func_801955A8(func_8019535C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
void func_80195624(s32 arg0, MATRIX *arg1);
static void func_80195678(func_801973D4_arg0 *arg0);
static void func_80195A14(func_801973D4_arg0 *arg0);
static void func_80195AD8(func_801973D4_arg0 *arg0, s32 arg1, s32 arg2);
static void func_80195C28(func_801973D4_arg0 *arg0);
static void func_80195D10(func_801973D4_arg0 *arg0);
static void *func_80195DC8(func_801968D8_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
static void *func_801962C4(func_801968D8_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
static void *func_801968D8(func_801968D8_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
static void func_801969A8(s16 arg0, s16 arg1, s16 arg2, MATRIX *arg3);
static void func_80196D18(s16 arg0, s16 arg1, s16 arg2, MATRIX *arg3);
static void func_80196A1C(MATRIX *arg0, func_80196A1C_model *arg1, s32 arg2, s32 arg3, s32 arg4, s16 arg5, s16 arg6, s32 arg7, s32 arg8, s32 arg9);
void func_80196D8C(s32 arg0, func_80196A1C_model *arg1, func_80196A1C_model *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s16 arg7, s16 arg8, s32 arg9, s32 arg10, s32 arg11);
static void func_801970D4(func_80196A1C_model *arg0, func_80196A1C_model *arg1, s32 arg2);
void func_80197190(BattleEffectSlot *arg0, s16 *arg1);
static void func_8019AAE0(func_80196A1C_model *arg0);
static void func_8019AB08(func_80196A1C_model *arg0);
static s32 func_8019AB2C(func_8019AB2C_arg0 *arg0);
s32 func_801973D4(func_801973D4_arg0 *arg0);
static void func_80192B24(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);
static void func_801955B0(s32 arg0, s16 arg1, MATRIX *arg2);

void func_80192990(SVECTOR *arg0, MATRIX *arg1) {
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

void func_80192A20(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

static void func_80192B24(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    func_80192B24_arg2 *req = (func_80192B24_arg2 *)arg2;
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
        func_80192A20((EffectVertexAnim *)prim->unk0, arg1->frameA, arg1->frameB, arg1->weight, req->unk28);
        prim->unk4 = (u32 *)req->unk28;
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_40000) {
        func_80192990((SVECTOR *)arg1->rot, &m);
    } else {
        effectMatrixSetRotZXY((SVECTOR *)arg1->rot, &m);
    }
    pos.vx = arg1->pos[0];
    pos.vy = arg1->pos[1];
    pos.vz = arg1->pos[2];
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_800) {
        ApplyMatrixSV(&m, &pos, &pos);
    }
    // The match needs pos stored a second time.
    pos.vx = pos.vx;
    pos.vy = pos.vy;
    pos.vz = pos.vz;
    gte_SetRotMatrix(&req->unk0);
    gte_ldv0(&pos);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stlvnl(m.t);
    MulMatrix2(&req->unk0, &m);
    m.t[0] += req->unk0.t[0];
    m.t[1] += req->unk0.t[1];
    m.t[2] += req->unk0.t[2];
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
    prim->unk1C = EFFECT_EMIT_VERTS_SET | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    prim->unkC = arg1->depth;
    if (prim->unkC != 0) {
        prim->unk1C |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
        *(u32 *)&prim->unk8 = *(u32 *)&arg1->colour;
    }
    if (req->unk24 != NULL) {
        prim->unk24.x = prim->unk24.y = 0;
        prim->unk24.w = prim->unk24.h = 256;
        switch (req->unk24[arg1->mesh]) {
        case 1:
            prim->unk2C.x = 0;
            prim->unk2C.y = 128;
            prim->unk2C.w = 256;
            prim->unk2C.h = 128;
            prim->unk20 = 0;
            prim->unk22 = req->unk22 & 0x7F;
            break;
        case 2:
            prim->unk2C.x = 0;
            prim->unk2C.y = 0;
            prim->unk2C.w = 128;
            prim->unk2C.h = 256;
            prim->unk20 = req->unk22 & 0x7F;
            prim->unk22 = 0;
            break;
        case 3:
            prim->unk2C.x = 0;
            prim->unk2C.y = 0;
            prim->unk2C.w = 256;
            prim->unk2C.h = 128;
            prim->unk20 = 0;
            prim->unk22 = req->unk22 & 0x7F;
            break;
        case 4:
            prim->unk2C.x = 0;
            prim->unk2C.y = 128;
            prim->unk2C.w = 256;
            prim->unk2C.h = 128;
            prim->unk20 = 0;
            prim->unk22 = -req->unk22 & 0x7F;
            break;
        case 0:
            prim->unk22 = 0;
            prim->unk20 = 0;
            break;
        }
    } else {
        prim->unk22 = 0;
        prim->unk20 = 0;
    }
    prim->unk18 = req->unk20;
    D_801B3C40 = func_801A4FD4(prim, D_800FA5E8->ot, 2, D_801B3C40);
    func_800B36B8(sizeof(func_801A2ABC_arg0));
}

static void func_80192FAC(EffectPoseModel *arg0, s32 *arg1, s32 arg2) {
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

static void func_8019312C(s32 arg0, func_8019312C_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_8019312C_END) {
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

static void func_80193194(s32 arg0, func_80193194_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_80193194_END) {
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

static s32 *func_801931FC(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5) {
    s32 *cursor = *arg2;
    s32 *vel;
    s32 *acc;
    s32 *pos;

    if (D_8019B358 != 0) {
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
        func_80193194(arg4, (func_80193194_arg1 *)(arg1 + *cursor++), arg3);
        arg5[0] = *arg3++ >> 16;
        arg5[1] = *arg3++ >> 16;
        arg5[2] = *arg3++ >> 16;
    } else if (arg0 & (EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_VEL0) {
        func_80193194(arg4, (func_80193194_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    } else if (arg0 & EFFECT_POSE_ACC0) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_ACC0) {
        func_80193194(arg4, (func_80193194_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    }
    *arg2 = cursor;
    return arg3;
}

static s32 func_80193408(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2) {
    EffectPartPose part;
    s32 *cursor;
    EffectPoseParts *parts;
    s32 *offset;
    func_80193408_table depthTab;
    func_80193408_table animTab;
    u8 *entry;
    func_80193408_slot slot;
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
        slot.word = func_801931FC(flags, entry, &cursor, slot.word, arg0[1], part.pos);
        slot.word = func_801931FC(flags >> 3, entry, &cursor, slot.word, arg0[1], part.rot);
        slot.word = func_801931FC(flags >> 6, entry, &cursor, slot.word, arg0[1], part.scale);

        if (D_8019B358 != 0) {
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
            func_8019312C(arg0[1], (func_8019312C_arg1 *)(entry + *cursor++), slot.shalf);

            part.colour.r = *slot.half++ >> 8;
            part.colour.g = *slot.half++ >> 8;
            part.colour.b = *slot.half >> 8;
            part.colour.cd = 0;
            slot.word++;
        } else if (flags & (EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_VEL3) {
            func_8019312C(arg0[1], (func_8019312C_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        } else if (flags & EFFECT_POSE_ACC3) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_ACC3) {
            func_8019312C(arg0[1], (func_8019312C_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            if (D_8019B358 == 0) {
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
                if (depthKey == FUNC_8019312C_END) {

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
            if (D_8019B358 == 0) {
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
                if (animKey == FUNC_8019312C_END) {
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
    if (D_8019B358 == 0) {
        arg0[1]++;
    }
    return frames - arg0[1];
}

static void func_80193A28(void) {
    func_800C5338(0x1);
}

void func_80193A48(void) {
    func_800C5338(0);
}

void func_80193A68(D_801B3C64_Struct *arg0) {
    D_801B3C64 = arg0;
    D_801B3C64->unk0 = 0;
    D_801B3C64->unk1 = 0;
    D_801B3C64->unk3 = D_801B3C64->unk4 = 0;
    D_801B3C64->unk2 = 1;
    D_8019B358 = 0;
}

void func_80193AA8(s32 arg0) {
    D_801B3C64_Entry *entry = &D_801B3C64->unk8[D_801B3C64->unk4];

    if (entry->unk0 < 3) {
        func_800BB084(entry->unk4);
        D_801B3C64->unk1 = entry->unk0;
    } else if (entry->unk0 < 5) {
        D_801B3C64->unk2 = 0;
        func_800C49A8(entry->unk4, &D_801B3C64->unk2);
        D_801B3C64->unk1 = entry->unk0 - 3;
    } else {
        D_801B3C64->unk1 = 0;
    }
    D_801B3C64->unk4++;
    D_801B3C64->unk0 = 0;
}

void func_80193B78(s16 arg0, u8 *arg1, s16 arg2) {
    D_801B3C64_Struct *queue = D_801B3C64;
    D_801B3C64_Entry *entry = &queue->unk8[queue->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_80193BB0(void) {
    D_801B3C64_Entry *entry;

    if (D_801B3C64->unk0 == 0) {
        if (D_801B3C64->unk4 < D_801B3C64->unk3) {
            entry = &D_801B3C64->unk8[D_801B3C64->unk4];
            if (D_801B3C64->unk1 != 0) {
                D_801B3C64->unk1--;
            } else {
                func_8009B5C4(entry->unk2, entry->unk4, 0, func_80193AA8);
                D_801B3C64->unk0 = 1;
            }
        } else if (D_801B3C64->unk1 != 0) {
            D_801B3C64->unk1--;
        }
    }
}

s32 func_80193C5C(void) {
    if (D_801B3C64->unk3 != D_801B3C64->unk4 || D_801B3C64->unk0 != 0 || D_801B3C64->unk2 == 0 || D_801B3C64->unk1 != 0) {
        func_80193BB0();
        func_80193A28();
        D_8019B358 = 1;
        return 1;
    }
    func_80193A48();
    D_8019B358 = 0;
    D_801B3C64->unk3 = D_801B3C64->unk4 = 0;
    D_801B3C64->unk2 = 1;
    return 0;
}

s32 func_80193D14(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B3C64->unk4 && D_801B3C64->unk2 != 0 && D_801B3C64->unk1 == 0) || arg0 + 1 < D_801B3C64->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_80193BB0();
    }
    if (passed != 0) {
        func_80193A48();
    } else {
        func_80193A28();
    }
    D_8019B358 = passed == 0;
    return passed;
}

s32 func_80193DD4(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B3C64->unk4 && D_801B3C64->unk2 != 0 && D_801B3C64->unk1 == 0) || arg0 + 1 < D_801B3C64->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_80193BB0();
    }
    return passed;
}

static void func_80193E68(BattleEffectSlot *arg0, SVECTOR *arg1, SVECTOR *arg2, VECTOR *arg3) {
    func_80193E68_work *work = func_800B3698(sizeof(func_80193E68_work));
    struct EffectAttachment *attach = &arg0->unk060;
    struct EffectAttachment *other;

    D_800FA5F0 = func_800BC060(arg0, D_800FA5E8->unk4040, 0x10, D_800FA5F0);
    RotMatrixYXZ(arg1, &work->unk0);
    work->unk0.t[0] = arg2->vx;
    work->unk0.t[1] = arg2->vy;
    work->unk0.t[2] = arg2->vz;
    CompMatrix(&arg0->mtx, &work->unk0, &work->unk0);
    ScaleMatrix(&work->unk0, arg3);
    CompMatrix(&D_800F02C8, &work->unk0, &work->unk0);
    ApplyMatrix(&work->unk0, arg2, &work->unk20);
    work->unk0.t[0] -= work->unk20.vx;
    work->unk0.t[1] -= work->unk20.vy;
    work->unk0.t[2] -= work->unk20.vz;
    func_800BD1B4(attach, &work->unk0);
    work->unk30.unk18 = 320;
    work->unk30.unk14 = 0;
    work->unk30.unk16 = 0;
    work->unk30.unk1A = 216;
    // D_800F085C is a byte cursor reused here as this pointer type.
    work->unk30.unk04 = (func_800BB368_out *)D_800F085C;
    // Written through a cast, like unk28, because the match needs it.
    *(s32 *)&work->unk30.unk1C = arg0->unk028.word;
    *(s32 *)&work->unk30.unk28 = 0;
    work->unk30.unk20 = arg0->unk07C;
    work->unk30.unk10 = D_800FA4FC;
    D_800FA5F0 = func_800BB1B4(attach->mesh, &work->unk30, D_800FA5E8->ot, 4, D_800FA5F0);
    func_800BC420(attach);
    other = arg0->unk078;
    if (other != NULL) {
        work->unk30.unk20 = -1;
        func_800BD1B4(other, &work->unk0);
        D_800FA5F0 = func_800BB1B4(other->mesh, &work->unk30, D_800FA5E8->ot, 4, D_800FA5F0);
        func_800BC420(other);
    }
    func_800B36B8(sizeof(func_80193E68_work));
}

static void func_8019406C(BattleEffectSlot *arg0, D_800F05F0_Entry *arg1, func_8019406C_arg2 *arg2) {
    EffectMesh *mesh = (EffectMesh *)arg1;

    arg0->flags = BATTLE_SLOT_FLAG_UNK02;
    arg0->unk060.unk001 = 0;
    arg0->unk060.unk000 = 0;
    arg0->unk060.unk00C.unk0.bytes[1] = 0;
    *(s32 *)&arg0->unk028 = 0x808080;
    arg0->unk02C.word = 0x32808080;
    arg0->unk07C = -1;
    arg0->unk08C = NULL;
    arg0->unk078 = NULL;
    arg0->unk060.mesh = arg0->unk060.unk008 = mesh;
    D_801B3BC8->unk7 = 0;
    mesh->skeleton = (EffectSkeleton *)((u8 *)arg2 + arg2->unk4);
    mesh->parts = (u32 *)((u8 *)arg2 + arg2->unk8);
    mesh->unk008 = (u8 *)arg2 + arg2->unkC;
    mesh->unk00C.u = (u16 *)((u8 *)arg2 + arg2->unk10);
}

static void func_80194100(BattleEffectSlot *arg0, s16 arg1) {
    func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg1);
}

static void func_80194130(BattleEffectSlot *arg0) {
    if (func_800BCA3C(&arg0->unk060, &arg0->unk060.unk00C) == 1) {
        func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg0->unk060.unk00C.unk0.b);
    }
}

static s32 func_80194190(BattleEffectSlot *arg0, s32 arg1, SVECTOR *arg2, s32 arg3, s32 arg4) {
    func_80194190_work *work = func_800B3698(sizeof(func_80194190_work));
    struct EffectAttachment *attach = &arg0->unk060;
    EffectSkeleton *skeleton = attach->mesh->skeleton;
    EffectJoint *joint = skeleton->joints;
    s32 minX;
    s32 maxX;
    s32 minZ;
    s32 maxZ;
    s32 value;
    s32 count;

    minX = joint->mtx.t[0] - 500;
    maxX = joint->mtx.t[0] + 500;
    minZ = joint->mtx.t[2] - 500;
    maxZ = joint->mtx.t[2] + 500;
    // The first two halfwords are cleared as one word.
    *(s32 *)&work->unk4C = 0;
    gte_lddp(arg1);
    count = skeleton->count;
    // The match needs the loop to count down.
    while (--count != -1) {
        gte_SetRotMatrix(&joint->mtx);
        gte_SetTransMatrix(&joint->mtx);
        work->unk4C.vz = joint->unk002;
        gte_ldv0(&work->unk4C);
        gte_rt();
        gte_stsv(&work->unk54);
        gte_ldsv(&work->unk54);
        gte_gpf1();
        gte_stsv(&work->unk54);
        value = work->unk54.vx;
        if (value < minX) {
            minX = value;
        } else if (maxX < value) {
            maxX = value;
        }
        value = work->unk54.vz;
        if (value < minZ) {
            minZ = value;
        } else if (maxZ < value) {
            maxZ = value;
        }
        joint++;
    }
    arg0->unk034 = minX;
    arg0->unk03A = maxX;
    arg0->unk036 = arg0->unk03C = 0;
    arg0->unk038 = minZ;
    arg0->unk03E = maxZ;
    arg3 = func_800BC060(arg0, D_800FA5E8->unk4040, 16, arg3);
    CompMatrix(&D_800F02C8, &arg0->mtx, &work->unk0);
    func_800BD1B4(attach, &work->unk0);
    work->unk20.unk18 = 320;
    work->unk20.unk04 = (func_800BB368_out *)arg2;
    work->unk20.unk14 = 0;
    work->unk20.unk16 = 0;
    work->unk20.unk1A = 216;
    // Both are written through a cast because the match needs it.
    *(s32 *)&work->unk20.unk1C = arg0->unk028.word;
    *(s32 *)&work->unk20.unk28 = 0;
    work->unk20.unk24 = 0;
    work->unk20.unk20 = arg0->unk07C;
    work->unk20.unk10 = arg4;
    arg3 = func_800BB1B4(attach->mesh, &work->unk20, D_800FA5E8->ot, 4, arg3);
    func_800BC420(attach);
    func_800B36B8(sizeof(func_80194190_work));
    return arg3;
}

void func_80194424(MATRIX *arg0) {
    ((func_80194424_rot *)arg0)->words[0] = ((func_80194424_rot *)&D_800F02C8)->words[0];
    ((func_80194424_rot *)arg0)->words[1] = ((func_80194424_rot *)&D_800F02C8)->words[1];
    ((func_80194424_rot *)arg0)->words[2] = ((func_80194424_rot *)&D_800F02C8)->words[2];
    ((func_80194424_rot *)arg0)->words[3] = ((func_80194424_rot *)&D_800F02C8)->words[3];
    arg0->m[2][2] = D_800F02C8.m[2][2];
    ApplyMatrixLV(&D_800F02C8, (VECTOR *)arg0->t, (VECTOR *)arg0->t);
    arg0->t[0] += D_800F02C8.t[0];
    arg0->t[1] += D_800F02C8.t[1];
    arg0->t[2] += D_800F02C8.t[2];
}

void func_801944D0(s32 arg0, s32 arg1) {
    s32 dx;
    s32 dy;
    s32 dz;
    s32 sine;
    s32 cosine;

    dy = (D_800E3D70.vy - D_800E3D78.vy) * arg1 >> 12;
    dx = (D_800E3D70.vx - D_800E3D78.vx) * arg1 >> 12;
    dz = (D_800E3D70.vz - D_800E3D78.vz) * arg1 >> 12;
    D_800E3D70.vy = D_800E3D78.vy + dy;
    sine = rsin(arg0);
    cosine = rcos(arg0);
    D_800E3D70.vx = D_800E3D78.vx + ((dx * cosine - dz * sine) >> 12);
    D_800E3D70.vz = D_800E3D78.vz + ((dx * sine + dz * cosine) >> 12);
}

static void func_80194604(BattleEffectSlot *arg0, SVECTOR *arg1, SVECTOR *arg2) {
    MATRIX m;
    EffectJoint *joints = arg0->unk060.mesh->skeleton->joints;

    CompMatrix(&arg0->mtx, &joints[arg1->pad].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg1);
    gte_rt();
    gte_stsv(arg2);
}

void func_801946D0(BattleEffectSlot *arg0) {
    s32 slot = arg0 - D_800EF2D0;
    s32 i;

    for (i = 0; i < D_801B3BC4->anims->unk010; i++) {
        if (D_801B3BC4->anims->parts[i].half[0].unk0 == slot) {
            func_800BFE1C(&D_801B3BC4->anims->parts[i]);
        }
    }
}

static s32 func_801947A0(func_801947A0_arg0 *arg0) {
    func_80192B24_arg2 req;
    func_801973D4_target *target = arg0->unkC;
    BattleEffectSlot *slot = target->unk0;

    req.unk0.t[0] = slot->pos.vx;
    req.unk0.t[1] = slot->pos.vy + target->unk4;
    req.unk0.t[2] = slot->pos.vz;
    func_801955B0(0, slot->unk026 + 0x400, &req.unk0);
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk24 = NULL;
    req.unk20 = -0x80;
    req.unk28 = D_801B3C60->unk31D4;
    return func_80193408(arg0->unk10, func_80192B24, (EffectDrawRequest *)&req) == 0 ? 2 : 0;
}

static s32 func_80194864(func_80194864_arg0 *arg0) {
    func_80192B24_arg2 req;
    func_801973D4_target *target = arg0->unkC;
    BattleEffectSlot *slot = target->unk0;

    req.unk0.t[0] = slot->pos.vx;
    req.unk0.t[1] = slot->pos.vy + target->unk4;
    req.unk0.t[2] = slot->pos.vz;
    func_801955B0(0, slot->unk026 + 0x400, &req.unk0);
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk24 = NULL;
    req.unk20 = -0x80;
    req.unk28 = D_801B3C60->unk31D4;
    return func_80193408(arg0->unk10, func_80192B24, (EffectDrawRequest *)&req) == 0 ? 2 : 0;
}

static s32 func_80194928(func_80194928_arg0 *arg0) {
    SVECTOR pos;
    BattleSpritePrim *prim;
    void **head;
    D_801B3C68_Entry *entry = &D_801B3C68[arg0->unk10 & 0xFFF];

    pos.vx = entry->unk0 * arg0->unkE >> 12;
    pos.vz = arg0->unk14 + (entry->unk2 * arg0->unkE >> 12);
    pos.vy = 0;
    func_800C96E4(&pos, arg0->unk16, -(arg0->unk18 >> 2));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801B3C40;
    prim->anim = &D_801AB524;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_8019B358 != 0) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC >= 12) {
        return 2;
    }
    arg0->unk10 += arg0->unk12;
    return 0;
}

static s32 func_80194A6C(func_80194A6C_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unkC, arg0->unk18, -(arg0->unk1A >> 2));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801B3C40;
    prim->anim = &D_801AB668;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_8019B358 != 0) {
        return 0;
    }
    arg0->unkC.pad++;
    if (arg0->unkC.pad >= 12) {
        return 2;
    }
    arg0->unkC.vx += arg0->unk14 << 4;
    arg0->unkC.vy += arg0->unk15 << 4;
    arg0->unkC.vz += arg0->unk16 << 4;
    return 0;
}

s32 func_80194B88(s32 arg0, s32 arg1, func_80194B88_node *arg2, SVECTOR *arg3, SVECTOR *arg4, s32 arg5, s32 arg6, s32 arg7) {
    s32 i;

    if (arg1 < arg0) {
        // The nodes are copied word by word, last word first, because a struct copy doesn't match.
        // The loop has to count down for the match too.
        s32 *dst = (s32 *)&arg2[arg1 + 1];
        s32 *src = (s32 *)&arg2[arg1];

        for (i = arg1 * (sizeof(func_80194B88_node) / sizeof(s32)) - 1; i != -1; i--) {
            dst--;
            src--;
            *dst = *src;
        }
        arg1++;
    }
    arg2->unk0 = *arg3;
    arg2->unk8 = *arg4;
    arg2->unk20 = arg5;
    arg2->unk21 = arg6;
    arg2->unk22 = arg7;
    return arg1;
}

static void *func_80194C4C(s32 *arg0, func_80194B88_node *arg1, s32 arg2, u32 *arg3, s32 arg4, void *arg5) {
    POLY_GT4 *prim = arg5;
    func_80194B88_node *slice;
    func_80194B88_node *node;
    s32 count = *arg0;
    s32 i;
    u32 *ot;
    s32 unused[2]; // never used, but the stack frame only matches the original with it
    s32 clip0;
    s32 clip1;

    // The match needs all three loops to count down.
    if (D_8019B358 == 0) {
        i = count;
        slice = arg1;
        while (--i != -1) {
            s32 shade;
            s32 step = slice->unk21 + arg2;

            shade = slice->unk20;
            slice->unk21 = step;
            shade += (s8)step >> 3;
            if (shade < 0) {
                slice->unk20 = 0;
            } else {
                slice->unk20 = shade;
            }
            slice++;
        }
    }
    if (count < 2) {
        goto done;
    }
    node = &arg1[count - 1];
    slice = &arg1[count - 2];
    if (node->unk20 == 0 && slice->unk20 == 0) {
        count--;
        if (count < 2) {
            goto done;
        }
    }
    i = count;
    node = arg1;
    while (--i != -1) {
        gte_ldv0(&node->unk0);
        gte_rtps();
        gte_stsxy(&node->unk10);
        gte_stszotz((s32 *)&node->unk14);
        gte_ldv0(&node->unk8);
        gte_rtps();
        gte_stsxy(&node->unk18);
        gte_stszotz((s32 *)&node->unk1C);
        node++;
    }
    arg4 += 2;
    i = count - 1;
    for (node = arg1; --i != -1; node++) {
        POLY_GT4 *poly;
        s32 left;
        s32 right;

        if (node[0].unk14 <= 0 || node[0].unk1C <= 0 || node[1].unk14 <= 0 || node[1].unk1C <= 0) {
            continue;
        }
        poly = prim;
        prim++;
        left = node[0].unk22;
        *(u32 *)&poly->u0 = ((left + 0x80) << 8) | 0x3C940000;
        *(u32 *)&poly->u1 = ((left + 0x80) << 8) | 0xB6007F;
        *(u32 *)&poly->x0 = node[0].unk10;
        *(u32 *)&poly->x1 = node[0].unk18;
        gte_ldsxy3(node[0].unk10, node[0].unk18, node[1].unk10);
        gte_nclip();
        gte_stopz(&clip0);
        gte_ldsxy3(node[0].unk18, node[1].unk18, node[1].unk10);
        gte_nclip();
        gte_stopz(&clip1);
        clip0 = clip0 > 0;
        clip1 = clip1 > 0;
        right = (node[0].unk22 + 0x9F) << 8;
        if (clip0 == clip1) {
            *(u32 *)&poly->x2 = node[1].unk10;
            *(u32 *)&poly->x3 = node[1].unk18;
            *(u32 *)&poly->u2 = right;
            *(u32 *)&poly->u3 = right | 0x7F;
        } else {
            *(u32 *)&poly->x2 = node[1].unk18;
            *(u32 *)&poly->x3 = node[1].unk10;
            *(u32 *)&poly->u2 = right | 0x7F;
            *(u32 *)&poly->u3 = right;
        }
        *(u32 *)&poly->r0 = *(u32 *)&poly->r1 = (node[0].unk20 << 16) | (node[0].unk20 << 8) | node[0].unk20;
        *(u32 *)&poly->r2 = *(u32 *)&poly->r3 = (node[1].unk20 << 16) | (node[1].unk20 << 8) | node[1].unk20;
        setPolyGT4(poly);
        setSemiTrans(poly, 1);
        ot = &arg3[(node[0].unk14 + node[0].unk1C + node[1].unk14 + node[1].unk1C) >> arg4];
        addPrim(ot, poly);
    }
done:
    *arg0 = count;
    return prim;
}

static s32 func_80194FCC(func_80194FCC_arg0 *arg0) {
    MATRIX m;
    SVECTOR top;
    SVECTOR bottom;
    void **head;
    s32 frame;
    s32 radius;
    s32 part;
    s32 result;

    if (arg0->unkC < 21 && D_8019B358 == 0) {
        part = (arg0->unkC << 12) / 20;
        radius = (rsin(part << 1) >> 3) + ONE;
        top.vx = bottom.vx = rsin(arg0->unk12) * radius >> 14;
        top.vz = bottom.vz = rcos(arg0->unk12) * radius >> 14;
        arg0->unk12 += arg0->unk14;
        bottom.vy = arg0->unk10 + part;
        frame = arg0->unkC;
        if (frame < 8) {
            top.vy = bottom.vy - (frame << 6) - 0x20;
        } else if (frame >= 13) {
            top.vy = bottom.vy - ((20 - frame) << 6) - 0x20;
        } else {
            top.vy = bottom.vy - 0x200;
        }
        arg0->unk20 = func_80194B88(30, arg0->unk20, arg0->unk24, &top, &bottom, 16, 88, (3 - (arg0->unkC & 3)) * 32);
    }
    func_80196D18(arg0->unk16, arg0->unk1A, (arg0->unk1A >> 2) + 0xC00, &m);
    m.t[0] = m.t[1] = 0;
    m.t[2] = D_801B3C4C;
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    head = &D_801B3C40;
    *head = func_80194C4C(&arg0->unk20, arg0->unk24, -4, D_800FA5E8->ot, 2, *head);
    if (D_8019B358 != 0) {
        return 0;
    }
    arg0->unk16 += arg0->unk18;
    if (arg0->unkC >= 20) {
        if (arg0->unkC == 20) {
            arg0->unk1A = ONE;
            arg0->unk1C = 0x400;
            arg0->unk1E = -0x40;
        }
        arg0->unk1A += arg0->unk1C;
        arg0->unk1C += arg0->unk1E;
        if (arg0->unk1C < 0x40) {
            arg0->unk1C = 0x40;
        }
    }
    arg0->unkC++;
    result = 0;
    if (arg0->unkC >= 9) {
        result = arg0->unk20 < 2 ? 2 : 0;
    }
    return result;
}

static void func_80195288(func_801973D4_arg0 *arg0) {
    s32 i;

    // The match needs the loop to count down.
    for (i = 127; i != -1; i--) {
        arg0->unk42C[i].unk0.pad = 0;
    }
    arg0->unk102C = arg0->unk42C;
}

static func_801952B0_ret *func_801952B0(func_801973D4_arg0 *arg0) {
    func_801952B0_ret *entry = arg0->unk102C;
    s32 i;

    if (entry->unk0.pad == 0) {
found:
        if (entry >= &arg0->unk42C[FUNC_801952B0_COUNT - 1]) {
            arg0->unk102C = arg0->unk42C;
        } else {
            arg0->unk102C = entry + 1;
        }
        entry->unk16 = rand() & 3;
        entry->unk10 = rand();
        entry->unk12 = rand();
        entry->unk14 = rand();
        entry->unk15 = rand();
        return entry;
    }
    // The match needs the count to go down.
    for (entry = arg0->unk42C, i = FUNC_801952B0_COUNT; i != 0; i--, entry++) {
        if (entry->unk0.pad == 0) {
            goto found;
        }
    }
    return NULL;
}

#ifdef NON_MATCHING
void *func_8019535C(func_8019535C_arg0 *arg0, u32 *arg1, s32 arg2, func_8019535C_packet *arg3) {
    func_8019535C_rec *rec;
    u32 *verts = arg0->unk0;
    s32 *data = arg0->unk4;
    s32 count = *data;
    s32 clip;
    s32 i;

    arg0->unk4 = data + 1;
    rec = (func_8019535C_rec *)(data + 1);
    for (i = 0; i < count; i++, rec++) {
        gte_ldv3(&verts[rec->unk4], &verts[rec->unk6], &verts[rec->unk8]);
        gte_rtpt();
        setlen(arg3, 9);
        arg3->unk4 = rec->unk0;
        arg3->unkC = rec->unkC;
        arg3->unk18 = rec->unk10;
        arg3->unk24 = rec->unkA;
        gte_stflg(&arg0->unk14);
        if (!(arg0->unk14 & 0x60000)) {
            gte_nclip();
            gte_stsxy3(&arg3->unk8, &arg3->unk14, &arg3->unk20);
            arg3->unk10 = rec->unk14;
            arg3->unk1C = rec->unk18;
            gte_stopz(&arg0->unk8);
            if (arg0->unk8 >= 0) {
                gte_avsz3();
                clip = arg3->unk8 > 320;
                if (arg3->unk14 > 320) {
                    clip |= 2;
                }
                if (arg3->unk20 > 320) {
                    clip |= 4;
                }
                if (arg3->unkA > 216) {
                    clip |= 0x10;
                }
                if (arg3->unk16 > 216) {
                    clip |= 0x20;
                }
                if (arg3->unk22 > 216) {
                    clip |= 0x40;
                }
                if ((clip & 7) != 7 && (clip & 0x70) != 0x70) {
                    gte_stotz(&arg0->unk10);
                    addPrim(&arg1[arg0->unk10 >> arg2], arg3);
                    arg3++;
                }
            }
        }
    }
    arg0->unk4 = (s32 *)rec;
    return arg3;
}
#else
INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_8019535C);
#endif

static void *func_801955A8(func_8019535C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    return arg3;
}

static void func_801955B0(s32 arg0, s16 arg1, MATRIX *arg2) {
    D_801B3C68_Entry *entry;
    s32 *word = (s32 *)arg2;
    s32 x;
    s32 y;
    s32 i;

    for (i = 5; i != 0; i--) {
        *word++ = 0;
    }
    entry = &D_801B3C68[arg0 & 0xFFF];
    x = entry->unk2 * arg1;
    y = (entry->unk0 * arg1) >> 12;
    x >>= 12;
    arg2->m[0][0] = arg1;
    arg2->m[2][2] = arg2->m[1][1] = x;
    arg2->m[2][1] = -y;
    arg2->m[1][2] = y;
}

#ifdef NON_MATCHING
void func_80195624(s32 arg0, MATRIX *arg1) {
    s32 *word = (s32 *)arg1;
    s16 x;
    s16 y;
    s32 i;

    // The match needs the count to go down.
    for (i = 5; i != 0; i--) {
        *word++ = 0;
    }
    y = D_801B3C68[arg0 & 0xFFF].unk0;
    x = D_801B3C68[arg0 & 0xFFF].unk2;
    arg1->m[1][1] = ONE;
    arg1->m[2][0] = y;
    arg1->m[0][0] = x;
    arg1->m[0][2] = -y;
    arg1->m[2][2] = x;
}
#else
INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80195624);
#endif

static void func_80195678(func_801973D4_arg0 *arg0) {
    func_80195678_work *work = func_800B3698(sizeof(func_80195678_work));
    func_801952B0_ret *part = arg0->unk42C;
    s32 *model;
    s32 offset;
    s32 i;

    // The match needs the count to go down.
    for (i = FUNC_801952B0_COUNT - 1; i != -1; part++, i--) {
        if (part->unk0.pad != 0) {
            func_801955B0(part->unk10, part->unk8.pad, &work->unk0);
            func_80195624(part->unk12, &work->unk20);
            gte_MulMatrix0(&work->unk0, &work->unk20, &work->unk0);
            work->unk0.t[0] = part->unk0.vx;
            work->unk0.t[1] = part->unk0.vy;
            work->unk0.t[2] = part->unk0.vz;
            gte_MulMatrix0(&D_800F02C8, &work->unk0, &work->unk0);
            gte_SetTransMatrix(&D_800F02C8);
            gte_ldlv0(work->unk0.t);
            gte_rt();
            gte_stlvnl(work->unk0.t);
            gte_SetRotMatrix(&work->unk0);
            gte_SetTransMatrix(&work->unk0);
            model = D_8019B83C[part->unk16];
            offset = model[0];
            work->unk40.unk0 = (u32 *)&model[2];
            work->unk40.unk4 = (s32 *)((u8 *)model + offset + 0x18);
            D_801B3C40 = func_8019535C(&work->unk40, D_800FA5E8->ot, 2, D_801B3C40);
        }
    }
    func_800B36B8(sizeof(func_80195678_work));
}

static void func_80195A14(func_801973D4_arg0 *arg0) {
    func_801952B0_ret *part = arg0->unk42C;
    s32 i;

    // The match needs the count to go down.
    for (i = FUNC_801952B0_COUNT - 1; i != -1; i--) {
        if (part->unk0.pad != 0) {
            part->unk0.pad--;
            if (part->unk0.pad == 0) {
                arg0->unk102C = part;
            } else {
                part->unk10 += part->unk14 << 2;
                part->unk12 += part->unk15 << 2;
                part->unk0.vx += part->unk8.vx;
                part->unk0.vz += part->unk8.vz;
                part->unk0.vy += part->unk8.vy;
                part->unk8.vy -= 10;
            }
        }
        part++;
    }
}

static void func_80195AD8(func_801973D4_arg0 *arg0, s32 arg1, s32 arg2) {
    func_801952B0_ret *part = arg0->unk42C;
    s32 i;
    s16 angle;
    s16 radius;
    s32 x;
    s32 z;

    // The match needs the count to go down.
    for (i = FUNC_801952B0_COUNT - 1; i != -1; i--) {
        if (part->unk0.pad != 0) {
            part->unk0.pad--;
            if (part->unk0.pad == 0) {
                arg0->unk102C = part;
            } else {
                part->unk10 += part->unk14 << 2;
                part->unk12 += part->unk15 << 2;
                gte_ldv0(&part->unk8);
                gte_rt();
                angle = part->unk8.vy + ONE;
                // The table is read by halfwords: this is the first one of entry angle / 2.
                radius = ((s16 *)D_801B3C68)[angle & 0xFFE] * arg2 >> 12;
                x = D_801B3C68[(angle + arg1) & 0xFFF].unk0 * radius >> 12;
                z = D_801B3C68[(angle + arg1) & 0xFFF].unk2 * radius >> 12;
                gte_stsv(&part->unk0);
                part->unk0.vx += x;
                part->unk0.vz += z;
                part->unk8.vy -= 0x155;
            }
        }
        part++;
    }
}

static void func_80195C28(func_801973D4_arg0 *arg0) {
    func_801952B0_ret *part = arg0->unk42C;
    s32 i;

    // The match needs the count to go down.
    for (i = FUNC_801952B0_COUNT - 1; i != -1; i--) {
        if (part->unk0.pad != 0) {
            part->unk0.pad--;
            if (part->unk0.pad == 0) {
                arg0->unk102C = part;
            } else {
                part->unk10 += part->unk14 << 2;
                part->unk12 += part->unk15 << 2;
                part->unk0.vx += part->unk8.vx;
                part->unk0.vz += part->unk8.vz;
                part->unk0.vy += part->unk8.vy;
                part->unk8.vy += 20;
                if (part->unk0.vy >= 0) {
                    part->unk8.vy = -part->unk8.vy / 2;
                }
            }
        }
        part++;
    }
}

static void func_80195D10(func_801973D4_arg0 *arg0) {
    func_801952B0_ret *part = arg0->unk42C;
    s32 i;

    // The match needs the count to go down.
    for (i = FUNC_801952B0_COUNT - 1; i != -1; i--) {
        if (part->unk0.pad != 0) {
            part->unk0.pad--;
            if (part->unk0.pad == 0) {
                arg0->unk102C = part;
            } else {
                part->unk10 += part->unk14 << 2;
                part->unk12 += part->unk15 << 2;
                part->unk0.vx += part->unk8.vx;
                part->unk0.vz += part->unk8.vz;
                part->unk0.vy += part->unk8.vy;
            }
        }
        part++;
    }
}

static void *func_80195DC8(func_801968D8_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_80195DC8_rec *rec;
    func_80195DC8_packet *p;
    func_80195DC8_packet *poly;
    DR_TWIN *window;
    u32 *ot;
    s32 count;
    s32 i;
    s32 clip;
    u32 uv;
    s32 u0;
    s32 u1;
    s32 u2;
    s32 u3;
    s32 *verts;
    s32 *data;

    data = (s32 *)arg0->unk34;
    count = *data;
    verts = (s32 *)arg0->unk4;
    arg0->unk34 = (u8 *)(data + 1);
    rec = (func_80195DC8_rec *)(data + 1);
    p = arg3;
    for (i = 0; i < count; i++, rec++) {
        arg0->unk48 = *(SVECTOR *)&verts[rec->unk4];
        gte_ldv3(&arg0->unk48, &verts[rec->unk6], &verts[rec->unk8]);
        gte_rtpt();
        setlen(p, 9);
        p->unk4 = rec->unk0;
        p->unkC = rec->unkC;
        p->unk14 = rec->unk10;
        uv = rec->unk14;
        p->unk1C = uv;
        p->unk24 = uv >> 16;
        gte_stflg(&arg0->unk44);
        if (!(arg0->unk44 & (FUNC_80195DC8_GTE_FLAG_20000 | FUNC_80195DC8_GTE_FLAG_40000))) {
            gte_stsxy3(&p->unk8, &p->unk10, &p->unk18);
            gte_ldv0(&verts[rec->unkA]);
            gte_rtps();
            clip = p->unk8 > FUNC_80195DC8_SCREEN_WIDTH;
            if (p->unk10 > FUNC_80195DC8_SCREEN_WIDTH) {
                clip |= FUNC_80195DC8_FLAG_2;
            }
            if (p->unk18 > FUNC_80195DC8_SCREEN_WIDTH) {
                clip |= FUNC_80195DC8_FLAG_4;
            }
            if (p->unkA > FUNC_80195DC8_SCREEN_HEIGHT) {
                clip |= FUNC_80195DC8_FLAG_10;
            }
            if (p->unk12 > FUNC_80195DC8_SCREEN_HEIGHT) {
                clip |= FUNC_80195DC8_FLAG_20;
            }
            if (p->unk1A > FUNC_80195DC8_SCREEN_HEIGHT) {
                clip |= FUNC_80195DC8_FLAG_40;
            }
            gte_stsxy(&p->unk20);
            gte_avsz4();
            if (p->unk20 > FUNC_80195DC8_SCREEN_WIDTH) {
                clip |= FUNC_80195DC8_FLAG_8;
            }
            if (p->unk22 > FUNC_80195DC8_SCREEN_HEIGHT) {
                clip |= FUNC_80195DC8_FLAG_80;
            }
            if ((clip & (FUNC_80195DC8_FLAG_1 | FUNC_80195DC8_FLAG_2 | FUNC_80195DC8_FLAG_4 | FUNC_80195DC8_FLAG_8)) != (FUNC_80195DC8_FLAG_1 | FUNC_80195DC8_FLAG_2 | FUNC_80195DC8_FLAG_4 | FUNC_80195DC8_FLAG_8) &&
                (clip & (FUNC_80195DC8_FLAG_10 | FUNC_80195DC8_FLAG_20 | FUNC_80195DC8_FLAG_40 | FUNC_80195DC8_FLAG_80)) != (FUNC_80195DC8_FLAG_10 | FUNC_80195DC8_FLAG_20 | FUNC_80195DC8_FLAG_40 | FUNC_80195DC8_FLAG_80)) {
                gte_stotz(&arg0->unk40);
                if (arg0->unk48.pad != 0) {
                    gte_ldrgb(&p->unk4);
                    gte_lddp(arg0->unk48.pad);
                    gte_dpcs();
                    gte_strgb(&p->unk4);
                }
                ot = &arg1[arg0->unk40 >> arg2];
                if (arg0->unk20 != 0) {
                    u0 = *(u8 *)&p->unkC + arg0->unk20;
                    u1 = *(u8 *)&p->unk14 + arg0->unk20;
                    u2 = *(u8 *)&p->unk1C + arg0->unk20;
                    u3 = *(u8 *)&p->unk24 + arg0->unk20;
                    if ((u0 | u1 | u2 | u3) >= 256) {
                        *(u8 *)&p->unkC = u0 - arg0->unk2C.w;
                        *(u8 *)&p->unk14 = u1 - arg0->unk2C.w;
                        *(u8 *)&p->unk1C = u2 - arg0->unk2C.w;
                        *(u8 *)&p->unk24 = u3 - arg0->unk2C.w;
                    } else {
                        *(u8 *)&p->unkC = u0;
                        *(u8 *)&p->unk14 = u1;
                        *(u8 *)&p->unk1C = u2;
                        *(u8 *)&p->unk24 = u3;
                    }
                    poly = p;
                    p++;
                    window = (DR_TWIN *)p;
                    p = (func_80195DC8_packet *)(window + 1);
                    setTexWindow(window, &arg0->unk24);
                    addPrim(ot, window);
                    addPrim(ot, poly);
                    window = (DR_TWIN *)p;
                    p = (func_80195DC8_packet *)(window + 1);
                    setTexWindow(window, &arg0->unk2C);
                    addPrim(ot, window);
                } else {
                    addPrim(ot, p);
                    p++;
                }
            }
        }
    }
    arg0->unk34 = (u8 *)rec;
    return p;
}

static void *func_801962C4(func_801968D8_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_801962C4_rec *rec;
    func_801962C4_packet *p;
    func_801962C4_packet *poly;
    DR_TWIN *window;
    u32 *ot;
    s32 count;
    s32 i;
    s32 clip;
    u32 uv;
    s32 u0;
    s32 u1;
    s32 u2;
    s32 u3;
    s32 *verts;
    s32 *data;

    data = (s32 *)arg0->unk34;
    count = *data;
    verts = (s32 *)arg0->unk4;
    arg0->unk34 = (u8 *)(data + 1);
    rec = (func_801962C4_rec *)(data + 1);
    p = arg3;
    for (i = 0; i < count; i++, rec++) {
        arg0->unk48 = *(SVECTOR *)&verts[rec->unk4];
        gte_ldv3(&arg0->unk48, &verts[rec->unk6], &verts[rec->unk8]);
        gte_rtpt();
        setlen(p, 12);
        p->unk4 = rec->unk0;
        p->unkC = rec->unkC;
        p->unk18 = rec->unk10;
        uv = rec->unk14;
        p->unk24 = uv;
        p->unk30 = uv >> 16;
        gte_stflg(&arg0->unk44);
        if (!(arg0->unk44 & (FUNC_80195DC8_GTE_FLAG_20000 | FUNC_80195DC8_GTE_FLAG_40000))) {
            gte_stsxy3(&p->unk8, &p->unk14, &p->unk20);
            gte_ldv0(&verts[rec->unkA]);
            gte_rtps();
            clip = p->unk8 > FUNC_80195DC8_SCREEN_WIDTH;
            if (p->unk14 > FUNC_80195DC8_SCREEN_WIDTH) {
                clip |= FUNC_80195DC8_FLAG_2;
            }
            if (p->unk20 > FUNC_80195DC8_SCREEN_WIDTH) {
                clip |= FUNC_80195DC8_FLAG_4;
            }
            if (p->unkA > FUNC_80195DC8_SCREEN_HEIGHT) {
                clip |= FUNC_80195DC8_FLAG_10;
            }
            if (p->unk16 > FUNC_80195DC8_SCREEN_HEIGHT) {
                clip |= FUNC_80195DC8_FLAG_20;
            }
            if (p->unk22 > FUNC_80195DC8_SCREEN_HEIGHT) {
                clip |= FUNC_80195DC8_FLAG_40;
            }
            gte_stsxy(&p->unk2C);
            gte_avsz4();
            if (p->unk2C > FUNC_80195DC8_SCREEN_WIDTH) {
                clip |= FUNC_80195DC8_FLAG_8;
            }
            if (p->unk2E > FUNC_80195DC8_SCREEN_HEIGHT) {
                clip |= FUNC_80195DC8_FLAG_80;
            }
            if ((clip & (FUNC_80195DC8_FLAG_1 | FUNC_80195DC8_FLAG_2 | FUNC_80195DC8_FLAG_4 | FUNC_80195DC8_FLAG_8)) != (FUNC_80195DC8_FLAG_1 | FUNC_80195DC8_FLAG_2 | FUNC_80195DC8_FLAG_4 | FUNC_80195DC8_FLAG_8) &&
                (clip & (FUNC_80195DC8_FLAG_10 | FUNC_80195DC8_FLAG_20 | FUNC_80195DC8_FLAG_40 | FUNC_80195DC8_FLAG_80)) != (FUNC_80195DC8_FLAG_10 | FUNC_80195DC8_FLAG_20 | FUNC_80195DC8_FLAG_40 | FUNC_80195DC8_FLAG_80)) {
                gte_stotz(&arg0->unk40);
                if (arg0->unk48.pad != 0) {
                    gte_ldrgb3(&rec->unk18, &rec->unk1C, &rec->unk20);
                    gte_lddp(arg0->unk48.pad);
                    gte_dpct();
                    gte_strgb3(&p->unk10, &p->unk1C, &p->unk28);
                    gte_ldrgb(&p->unk4);
                    gte_dpcs();
                    gte_strgb(&p->unk4);
                } else {
                    p->unk10 = rec->unk18;
                    p->unk1C = rec->unk1C;
                    p->unk28 = rec->unk20;
                }
                ot = &arg1[arg0->unk40 >> arg2];
                if ((arg0->unk22 | arg0->unk20) != 0) {
                    if (arg0->unk20 != 0) {
                        u0 = *(u8 *)&p->unkC + arg0->unk20;
                        u1 = *(u8 *)&p->unk18 + arg0->unk20;
                        u2 = *(u8 *)&p->unk24 + arg0->unk20;
                        u3 = *(u8 *)&p->unk30 + arg0->unk20;
                        if ((u0 | u1 | u2 | u3) >= 256) {
                            *(u8 *)&p->unkC = u0 - arg0->unk2C.w;
                            *(u8 *)&p->unk18 = u1 - arg0->unk2C.w;
                            *(u8 *)&p->unk24 = u2 - arg0->unk2C.w;
                            *(u8 *)&p->unk30 = u3 - arg0->unk2C.w;
                        } else {
                            *(u8 *)&p->unkC = u0;
                            *(u8 *)&p->unk18 = u1;
                            *(u8 *)&p->unk24 = u2;
                            *(u8 *)&p->unk30 = u3;
                        }
                    } else if (arg0->unk22 != 0) {
                        u0 = ((u8 *)&p->unkC)[1] + arg0->unk22;
                        u1 = ((u8 *)&p->unk18)[1] + arg0->unk22;
                        u2 = ((u8 *)&p->unk24)[1] + arg0->unk22;
                        u3 = ((u8 *)&p->unk30)[1] + arg0->unk22;
                        if ((u0 | u1 | u2 | u3) >= 256) {
                            ((u8 *)&p->unkC)[1] = u0 - arg0->unk2C.h;
                            ((u8 *)&p->unk18)[1] = u1 - arg0->unk2C.h;
                            ((u8 *)&p->unk24)[1] = u2 - arg0->unk2C.h;
                            ((u8 *)&p->unk30)[1] = u3 - arg0->unk2C.h;
                        } else {
                            ((u8 *)&p->unkC)[1] = u0;
                            ((u8 *)&p->unk18)[1] = u1;
                            ((u8 *)&p->unk24)[1] = u2;
                            ((u8 *)&p->unk30)[1] = u3;
                        }
                    }
                    poly = p;
                    p++;
                    window = (DR_TWIN *)p;
                    p = (func_801962C4_packet *)(window + 1);
                    setTexWindow(window, &arg0->unk24);
                    addPrim(ot, window);
                    addPrim(ot, poly);
                    window = (DR_TWIN *)p;
                    p = (func_801962C4_packet *)(window + 1);
                    setTexWindow(window, &arg0->unk2C);
                    addPrim(ot, window);
                } else {
                    addPrim(ot, p);
                    p++;
                }
            }
        }
    }
    arg0->unk34 = (u8 *)rec;
    return p;
}

static void *func_801968D8(func_801968D8_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    arg0->unk34 = (u8 *)arg0->unk0 + arg0->unk0->unk0;
    gte_ldfcb(arg0->unk8.bytes[0], arg0->unk8.bytes[1], arg0->unk8.bytes[2]);
    arg0->unk34 += 0xC;
    if (*(s32 *)arg0->unk34 != 0) {
        arg3 = func_80195DC8(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk34 += 4;
    }
    arg0->unk34 += 0xC;
    if (*(s32 *)arg0->unk34 != 0) {
        arg3 = func_801962C4(arg0, arg1, arg2, arg3);
    }
    return arg3;
}

static void func_801969A8(s16 arg0, s16 arg1, s16 arg2, MATRIX *arg3) {
    D_801B3C68_Entry *entry;
    s32 *word = (s32 *)arg3;
    s32 x;
    s32 y;
    s32 i;

    // The match needs the count to go down.
    for (i = 5; i != 0; i--) {
        *word++ = 0;
    }
    entry = &D_801B3C68[arg0 & 0xFFF];
    x = entry->unk2 * arg1;
    y = (entry->unk0 * arg1) >> 12;
    x >>= 12;
    arg3->m[2][2] = arg2;
    arg3->m[1][1] = arg3->m[0][0] = x;
    arg3->m[1][0] = -y;
    arg3->m[0][1] = y;
}

static void func_80196A1C(MATRIX *arg0, func_80196A1C_model *arg1, s32 arg2, s32 arg3, s32 arg4, s16 arg5, s16 arg6, s32 arg7, s32 arg8, s32 arg9) {
    func_80196A1C_work *work;
    SVECTOR *in = arg1->unk8;
    s32 count = arg1->unk4;
    SVECTOR *out = D_801B3C60->unk31D4;
    s16 angle;
    s16 radius;
    s16 x;
    s16 y;
    s16 value;

    work = func_800B3698(sizeof(func_80196A1C_work));
    func_801969A8(arg2, arg5, arg6, &work->unk0);
    SetRotMatrix(&work->unk0);
    do {
        gte_ldv0(in);
        gte_mvmva(1, 0, 0, 3, 0);
        angle = in->pad;
        out->pad = angle;
        radius = ((s16 *)D_801B3C68)[angle & 0xFFE] * arg4 >> 12;
        x = D_801B3C68[(angle + arg3) & 0xFFF].unk0 * radius >> 12;
        y = D_801B3C68[(angle + arg3) & 0xFFF].unk2 * radius >> 12;
        in++;
        angle += arg9;
        value = angle;
        if (value < 0) {
            value = 0;
        } else if (value > ONE) {
            if (value > 2 * ONE) {
                value = 3 * ONE - angle;
            } else {
                value = ONE;
            }
        }
        out->pad = ONE - value;
        gte_stsv(out);
        out->vx += x;
        out->vy += y;
        count--;
        out++;
    } while (count != 0);
    CompMatrix(&D_800F02C8, arg0, &work->unk0);
    SetRotMatrix(&work->unk0);
    SetTransMatrix(&work->unk0);
    work->unk20.unk8.word = 0;
    work->unk20.unk24.x = work->unk20.unk24.y = 0;
    work->unk20.unk24.w = work->unk20.unk24.h = 256;
    switch (arg7) {
    case 0:
        work->unk20.unk2C.x = 0;
        work->unk20.unk2C.y = 0;
        work->unk20.unk2C.w = 128;
        work->unk20.unk2C.h = 256;
        work->unk20.unk20 = arg8 & 0x7F;
        work->unk20.unk22 = 0;
        break;
    case 1:
        work->unk20.unk2C.x = 0;
        work->unk20.unk2C.y = 128;
        work->unk20.unk2C.w = 256;
        work->unk20.unk2C.h = 128;
        work->unk20.unk20 = 0;
        work->unk20.unk22 = arg8 & 0x7F;
        break;
    case 2:
        work->unk20.unk22 = 0;
        work->unk20.unk20 = 0;
        break;
    }
    work->unk20.unk18 = 0;
    work->unk20.unk0 = arg1;
    work->unk20.unk4 = D_801B3C60->unk31D4;
    D_801B3C40 = func_801968D8(&work->unk20, D_800FA5E8->ot, 2, D_801B3C40);
    func_800B36B8(sizeof(func_80196A1C_work));
}

static void func_80196D18(s16 arg0, s16 arg1, s16 arg2, MATRIX *arg3) {
    D_801B3C68_Entry *entry;
    s32 cosine;
    s32 sine;
    s32 *word = (s32 *)arg3;
    s32 x;
    s32 y;
    s32 i;

    // The match needs the count to go down.
    for (i = 5; i != 0; i--) {
        *word++ = 0;
    }
    entry = &D_801B3C68[arg0 & 0xFFF];
    x = entry->unk0 * arg1;
    y = entry->unk2 * arg1;
    arg3->m[1][1] = arg2;
    sine = x >> 12;
    cosine = y >> 12;
    arg3->m[0][0] = cosine;
    arg3->m[2][0] = sine;
    arg3->m[2][2] = cosine;
    arg3->m[0][2] = -sine;
}

#ifdef NON_MATCHING
void func_80196D8C(s32 arg0, func_80196A1C_model *arg1, func_80196A1C_model *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s16 arg7, s16 arg8, s32 arg9, s32 arg10, s32 arg11) {
    func_80196D8C_work *work;
    SVECTOR *from = arg1->unk8;
    SVECTOR *to = arg2->unk8;
    SVECTOR *sum;
    s32 count = arg1->unk4;
    SVECTOR *out = D_801B3C60->unk31D4;
    s16 angle;
    s16 radius;
    s16 x;
    s16 z;

    work = func_800B3698(sizeof(func_80196D8C_work));
    func_80196D18(arg3, arg7, arg8, &work->unk0);
    SetRotMatrix(&work->unk0);
    gte_lddp(arg4);
    do {
        sum = &work->unk20;
        gte_func_801A0370_ld(to, from);
        // The original copies the pad inside the asm that loads the difference.
        sum->pad = from->pad;
        gte_gpf1();
        gte_func_801A0370_st(sum);
        from++;
        to++;
        gte_ldv0(&work->unk20);
        gte_mvmva(1, 0, 0, 3, 0);
        angle = work->unk20.pad;
        radius = ((s16 *)D_801B3C68)[angle & 0xFFE] * arg6 >> 12;
        x = D_801B3C68[(angle + arg5) & 0xFFF].unk0 * radius >> 12;
        z = D_801B3C68[(angle + arg5) & 0xFFF].unk2 * radius >> 12;
        gte_stsv(&work->unk20);
        out->vx = work->unk20.vx + x;
        out->vz = work->unk20.vz + z;
        out->vy = work->unk20.vy;
        out++;
        count--;
    } while (count != 0);
    work->unk0.t[0] = work->unk0.t[1] = 0;
    work->unk0.t[2] = arg0;
    func_80194424(&work->unk0);
    SetRotMatrix(&work->unk0);
    SetTransMatrix(&work->unk0);
    if (arg11 != 0) {
        work->unk28.unk1C = 0x20F0;
        work->unk28.unkC = arg11;
        *(s32 *)&work->unk28.unk8 = 0;
    } else {
        work->unk28.unk1C = 0x2030;
    }
    work->unk28.unk24.x = work->unk28.unk24.y = 0;
    work->unk28.unk24.w = work->unk28.unk24.h = 256;
    switch (arg9) {
    case 0:
        work->unk28.unk2C.x = 0;
        work->unk28.unk2C.y = 0;
        work->unk28.unk2C.w = 128;
        work->unk28.unk2C.h = 256;
        work->unk28.unk20 = arg10 & 0x7F;
        work->unk28.unk22 = 0;
        break;
    case 1:
        work->unk28.unk2C.x = 0;
        work->unk28.unk2C.y = 128;
        work->unk28.unk2C.w = 256;
        work->unk28.unk2C.h = 128;
        work->unk28.unk20 = 0;
        work->unk28.unk22 = arg10 & 0x7F;
        break;
    }
    work->unk28.unk18 = 0;
    work->unk28.unk0 = (s32 *)arg1;
    work->unk28.unk4 = (u32 *)D_801B3C60->unk31D4;
    D_801B3C40 = func_801A4FD4(&work->unk28, D_800FA5E8->ot, 2, D_801B3C40);
    func_800B36B8(sizeof(func_80196D8C_work));
}
#else
INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80196D8C);
#endif

// The original doesn't use arg2: IR0 still has the weight from before the call.
static void func_801970D4(func_80196A1C_model *arg0, func_80196A1C_model *arg1, s32 arg2) {
    // The two lists start behind the model's header, which is as long as a vector.
    SVECTOR *a = (SVECTOR *)arg0;
    SVECTOR *b = (SVECTOR *)arg1;
    s32 count = arg0->unk4;
    SVECTOR *out;

    a++;
    count--;
    out = D_801B3C60->unk31D4;
    b++;
    // An ascending loop doesn't match.
    for (; count != -1; count--) {
        gte_func_801A0370_ld(b, a);
        gte_gpf1();
        a++;
        b++;
        gte_func_801A0370_st(out);
    }
}

#ifdef NON_MATCHING
void func_80197190(BattleEffectSlot *arg0, s16 *arg1) {
    func_80197190_work *work;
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

    arg0->mtx.t[1] = 0;
    func_800BD1B4(&arg0->unk060, &arg0->mtx);
    arg0->mtx.t[1] = arg0->pos.vy;
    work = func_800B3698(sizeof(func_80197190_work));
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
    if (arg0->unk4 == 0x8E) {
        work->unk4 = 0;
    }
    arg1[0] = work->unk4;
    arg1[1] = work->unk0;
    func_800B36B8(sizeof(func_80197190_work));
    func_800BC420(&arg0->unk060);
}
#else
INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80197190);
#endif

#ifdef NON_MATCHING
s32 func_801973D4(func_801973D4_arg0 *arg0) {
    func_80192B24_arg2 req;
    BattleEffectSlot *slot;
    u32 frame;

    if (arg0->unkC < 8) {
        D_801B3C54 = arg0->unkC * 350;
    } else if (arg0->unkC >= 0x1D9) {
        D_801B3C54 = (0x1E0 - arg0->unkC) * 350;
    } else {
        D_801B3C54 = 0xAF0;
    }
    frame = arg0->unkC - 10;
    if (frame < 30) {
        func_801952B0_ret *part;
        func_80194928_arg0 *flare;
        s32 ratio;
        s32 i;

        if (frame == 0) {
            func_80192FAC(&D_801AB7AC, arg0->unk1F0, 0x12C);
        }
        if (frame >= 8) {
            req.unk0.t[0] = req.unk0.t[1] = 0;
            req.unk0.t[2] = D_801B3C4C;
            effectMatrixSetRotY(0x800, &req.unk0);
            CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
            req.unk24 = D_8019B340;
            req.unk22 = frame * 8;
            req.unk20 = 0;
            req.unk28 = D_801B3C60->unk31D4;
            func_80193408(arg0->unk1F0, func_80192B24, (EffectDrawRequest *)&req);
        }
        if (D_8019B358 == 0) {
            for (i = 4; i != 0; i--) {
                part = func_801952B0(arg0);
                if (part == NULL) {
                    break;
                }
                part->unk0.vx = (rand() & 0xFFF) - 0x800;
                part->unk0.vy = 1000;
                part->unk0.vz = D_801B3C4C + 1000;
                part->unk0.pad = 20;
                part->unk8.vx = 0;
                part->unk8.vy = -100;
                part->unk8.vz = -400;
                part->unk8.pad = 0x1000;
            }
            func_80195A14(arg0);
        }
        if (frame >= 15) {
            frame -= 14;
            ratio = (frame << 12) / 14;
            func_80196D8C(D_801B3C4C + 2000, &D_8019C6BC, &D_8019FAE4, frame << 6, 0, 0, 0, ratio, ratio + 0x1000, 0, frame << 5, ONE - (ratio >> 1));
            func_80196D8C(D_801B3C4C + 2000, &D_801A07EC, &D_801A1754, frame << 6, 0, 0, 0, ratio * 2, ratio + 0x1000, 1, frame << 5, ONE - (ratio >> 2));
            func_80196D8C(D_801B3C4C + 2000, &D_801A1D6C, &D_801A3454, frame << 6, 0, 0, 0, ratio * 2, ratio + 0x1000, 1, frame * 40, ONE - (ratio >> 2));
            if (D_8019B358 == 0) {
                for (i = frame >> 1; --i != -1;) {
                    flare = func_800B2A84(&D_801B3BFC, func_80194928);
                    if (flare == NULL) {
                        break;
                    }
                    flare->unk16 = 0x1000;
                    flare->unkC = 0;
                    flare->unk18 = 0x800;
                    flare->unk10 = rand();
                    flare->unk12 = 0x80;
                    flare->unkE = ratio >> 2;
                    flare->unk14 = D_801B3C4C + 2000;
                }
            }
        }
    }
    frame = arg0->unkC - 0x28;
    if (frame < 0x3C) {
        func_801973D4_work *work;
        func_801952B0_ret *part;
        func_80194928_arg0 *flare;
        s32 ratio;
        s32 angle;
        s32 i;
        MATRIX m;

        ratio = (frame << 12) / 60;
        if (frame == 0) {
            func_80195288(arg0);
        }
        if (D_8019B358 == 0) {
            for (i = 4; i != 0; i--) {
                part = func_801952B0(arg0);
                if (part == NULL) {
                    break;
                }
                angle = rand() & 0xFFF;
                part->unk8.vx = D_801B3C68[angle].unk0 >> 3;
                part->unk8.vz = D_801B3C68[angle].unk2 >> 3;
                part->unk0.pad = 12;
                part->unk8.vy = 0;
                part->unk8.pad = 0x1000;
            }
            for (i = frame >> 1; --i != -1;) {
                flare = func_800B2A84(&D_801B3BFC, func_80194928);
                if (flare == NULL) {
                    break;
                }
                flare->unk16 = 0x2000;
                flare->unkC = 0;
                flare->unk18 = 0x1000;
                flare->unk10 = rand();
                flare->unk12 = 0;
                flare->unkE = frame << 7;
                flare->unk14 = D_801B3C4C;
            }
            func_80196D18(frame << 6, (frame << 6) + 0x1000, 0x2000, &m);
            m.t[0] = m.t[1] = 0;
            m.t[2] = D_801B3C4C;
            SetRotMatrix(&m);
            SetTransMatrix(&m);
            func_80195AD8(arg0, frame << 7, (u32)ratio >> 1);
        }
        func_80196D8C(D_801B3C4C, &D_8019C6BC, &D_8019FAE4, frame << 6, ratio, frame << 7, ratio >> 2, (frame << 7) + 0x1000, 0x2000, 0, frame << 5, 0);
        func_80196D8C(D_801B3C4C, &D_801A07EC, &D_801A1754, frame << 6, ratio, (frame << 7) + 0x100, ratio >> 1, (frame << 8) + 0x1000, 0x2000, 1, frame << 5, 0);
        func_80196D8C(D_801B3C4C, &D_801A1D6C, &D_801A3454, frame << 6, ratio, (frame << 7) + 0x200, ratio >> 1, (frame << 8) + 0x1000, 0x2000, 1, frame * 40, 0);
        work = func_800B3698(sizeof(func_801973D4_work));
        func_801970D4(&D_8019B84C, &D_8019BFF4, ratio);
        func_80196D18(frame << 6, 0x2000, 0x1000, &work->unk0);
        work->unk0.t[0] = 0;
        work->unk0.t[1] = -0x2000;
        work->unk0.t[2] = D_801B3C4C;
        CompMatrix(&D_800F02C8, &work->unk0, &work->unk0);
        SetRotMatrix(&work->unk0);
        SetTransMatrix(&work->unk0);
        work->unk20.unk1C = 0x2030;
        work->unk20.unk22 = 0;
        work->unk20.unk20 = 0;
        work->unk20.unk18 = 0x100;
        work->unk20.unk0 = (s32 *)&D_8019B84C;
        work->unk20.unk4 = (u32 *)D_801B3C60->unk31D4;
        D_801B3C40 = func_801A4FD4(&work->unk20, D_800FA5E8->ot, 2, D_801B3C40);
        func_80196D18(frame * 100, 0x1388, 0x1000, &work->unk0);
        work->unk0.t[0] = 0;
        work->unk0.t[1] = -0x2000;
        work->unk0.t[2] = D_801B3C4C;
        CompMatrix(&D_800F02C8, &work->unk0, &work->unk0);
        SetRotMatrix(&work->unk0);
        SetTransMatrix(&work->unk0);
        work->unk20.unk18 = 0x80;
        work->unk20.unk0 = (s32 *)&D_8019B84C;
        work->unk20.unk4 = (u32 *)D_801B3C60->unk31D4;
        D_801B3C40 = func_801A4FD4(&work->unk20, D_800FA5E8->ot, 2, D_801B3C40);
        if (frame >= 0x2C) {
            work->unk0.t[0] = 0;
            work->unk0.t[1] = -0x2000;
            work->unk0.t[2] = D_801B3C4C;
            func_80194424(&work->unk0);
            SetRotMatrix(&work->unk0);
            SetTransMatrix(&work->unk0);
            work->unk20.unk1C = 0xF0;
            work->unk20.unkC = (0x3C - frame) << 8;
            *(s32 *)&work->unk20.unk8 = 0;
            work->unk20.unk18 = 0;
            work->unk20.unk0 = (s32 *)&D_8019C1DC;
            D_801B3C40 = func_801A4FD4(&work->unk20, D_800FA5E8->ot, 2, D_801B3C40);
        }
        func_800B36B8(sizeof(func_801973D4_work));
    }
    frame = arg0->unkC - 0x64;
    if (frame < 0x36) {
        func_801973D4_work *work;
        func_801952B0_ret *part;
        func_80194FCC_arg0 *ribbon;
        s32 fade;
        s32 angle;
        s32 i;

        if (D_8019B358 == 0) {
            if (frame < 0x19) {
                MATRIX m;

                arg0->unk154.mtx.t[1] = (s32)(frame << 13) / 24 - 0x2000;
                for (i = 4; i != 0; i--) {
                    part = func_801952B0(arg0);
                    if (part == NULL) {
                        break;
                    }
                    angle = rand() & 0xFFF;
                    part->unk8.vx = D_801B3C68[angle].unk0 >> 3;
                    part->unk8.vz = D_801B3C68[angle].unk2 >> 3;
                    part->unk0.pad = 12;
                    part->unk8.vy = 0;
                    part->unk8.pad = 0x1000;
                }
                func_80196D18(frame << 6, (frame << 6) + 0x1000, 0x2000, &m);
                m.t[0] = m.t[1] = 0;
                m.t[2] = D_801B3C4C;
                SetRotMatrix(&m);
                SetTransMatrix(&m);
                func_80195AD8(arg0, 0x3C, 0x800);
                if (frame == 0x18) {
                    part = arg0->unk42C;
                    for (i = 127; i != -1; i--) {
                        if (part->unk0.pad != 0) {
                            if (part->unk8.vy >= -0x400) {
                                part->unk0.pad = 0;
                                arg0->unk102C = part;
                            } else {
                                part->unk0.pad += 0x18;
                                part->unk8.vx = part->unk0.vx / 256;
                                part->unk8.vz = (part->unk0.vz - D_801B3C4C) / 256;
                                part->unk8.vy = (rand() & 0x7F) + 0x40;
                            }
                        }
                        part++;
                    }
                }
            } else {
                func_80195C28(arg0);
            }
            if (frame == 14) {
                for (i = 2; i != -1; i--) {
                    ribbon = func_800B2A84(&D_801B3BEC, func_80194FCC);
                    ribbon->unk1A = 0x1000;
                    ribbon->unk14 = 0xD2;
                    ribbon->unk18 = 0x40;
                    ribbon->unkC = 0;
                    ribbon->unk20 = 0;
                    ribbon->unk10 = i * 0x800 - 0x1770;
                    ribbon->unk12 = i * 0x555;
                    ribbon->unk16 = i * 0x555;
                    ribbon->unk1E = 0;
                    ribbon->unk1C = 0;
                    if (i & 1) {
                        ribbon->unk14 = -ribbon->unk14;
                        ribbon->unk18 = -ribbon->unk18;
                    }
                }
            }
        }
        fade = 0;
        if (frame >= 0x18) {
            fade = ((frame - 0x18) << 12) / 20;
        }
        if (fade <= ONE) {
            func_80196D8C(D_801B3C4C, &D_8019C6BC, &D_8019FAE4, frame << 6, ONE, 0, 0, 0x2E00, 0x2000, 0, frame << 5, fade);
            fade = 0;
            if (frame >= 0x18) {
                fade = ((frame - 0x18) << 12) / 30;
            }
            if (fade <= ONE) {
                func_80196D8C(D_801B3C4C, &D_801A07EC, &D_801A1754, frame << 6, ONE, 0, 0, -0x7800, 0x2000, 1, frame << 5, fade);
                func_80196D8C(D_801B3C4C, &D_801A1D6C, &D_801A3454, frame << 6, ONE, 0, 0, -0x7800, 0x2000, 1, frame * 40, fade);
                work = func_800B3698(sizeof(func_801973D4_work));
                if (fade != 0) {
                    work->unk20.unk1C = 0x20F0;
                    work->unk20.unkC = fade;
                    *(s32 *)&work->unk20.unk8 = 0;
                } else {
                    work->unk20.unk1C = 0x2030;
                }
                work->unk20.unk22 = 0;
                work->unk20.unk20 = 0;
                func_80196D18(frame << 6, 0x2000, 0x1000, &work->unk0);
                work->unk0.t[0] = 0;
                work->unk0.t[1] = -0x2000;
                work->unk0.t[2] = D_801B3C4C;
                CompMatrix(&D_800F02C8, &work->unk0, &work->unk0);
                SetRotMatrix(&work->unk0);
                SetTransMatrix(&work->unk0);
                work->unk20.unk18 = 0x100;
                work->unk20.unk4 = (u32 *)D_8019BFF4.unk8;
                work->unk20.unk0 = (s32 *)&D_8019B84C;
                D_801B3C40 = func_801A4FD4(&work->unk20, D_800FA5E8->ot, 2, D_801B3C40);
                func_80196D18(frame * 100, 0x1388, 0x1000, &work->unk0);
                work->unk0.t[0] = 0;
                work->unk0.t[1] = -0x2000;
                work->unk0.t[2] = D_801B3C4C;
                CompMatrix(&D_800F02C8, &work->unk0, &work->unk0);
                SetRotMatrix(&work->unk0);
                SetTransMatrix(&work->unk0);
                work->unk20.unk18 = 0x80;
                work->unk20.unk4 = (u32 *)D_8019BFF4.unk8;
                work->unk20.unk0 = (s32 *)&D_8019B84C;
                D_801B3C40 = func_801A4FD4(&work->unk20, D_800FA5E8->ot, 2, D_801B3C40);
                work->unk0.t[0] = 0;
                work->unk0.t[1] = -0x2000;
                work->unk0.t[2] = D_801B3C4C;
                func_80194424(&work->unk0);
                SetRotMatrix(&work->unk0);
                SetTransMatrix(&work->unk0);
                work->unk20.unk0 = (s32 *)&D_8019C1DC;
                work->unk20.unk18 = 0;
                work->unk20.unk1C &= ~0x2000;
                D_801B3C40 = func_801A4FD4(&work->unk20, D_800FA5E8->ot, 2, D_801B3C40);
                func_800B36B8(sizeof(func_801973D4_work));
            }
        }
    }
    frame = arg0->unkC - 0x90;
    if (frame < 0x1E) {
        if (frame == 0) {
            func_80192FAC(&D_801AC500, arg0->unk1F0, 0xE0);
        }
        req.unk0.t[0] = req.unk0.t[1] = 0;
        req.unk0.t[2] = D_801B3C4C;
        effectMatrixSetRotY(0x800, &req.unk0);
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk24 = NULL;
        req.unk20 = -0x80;
        req.unk28 = D_801B3C60->unk31D4;
        func_80193408(arg0->unk1F0, func_80192B24, (EffectDrawRequest *)&req);
    }
    if (arg0->unkC == 0x9A) {
        func_80195288(arg0);
    }
    frame = arg0->unkC - 0xB8;
    if (frame < 0x28) {
        func_801952B0_ret *part;
        s32 angle;
        s32 i;
        SVECTOR pos;

        if (frame == 0) {
            func_80192FAC((EffectPoseModel *)D_801B3C60->unk23220, arg0->unk1F0, 0x22C);
        }
        func_80194604(&arg0->unk154, &D_801B3C58, &pos);
        req.unk0.t[0] = pos.vx;
        req.unk0.t[1] = pos.vy;
        req.unk0.t[2] = pos.vz;
        func_80194424(&req.unk0);
        req.unk24 = D_8019B344;
        req.unk22 = frame * frame;
        req.unk20 = -0x80;
        req.unk28 = D_801B3C60->unk31D4;
        func_80193408(arg0->unk1F0, func_80192B24, (EffectDrawRequest *)&req);
        if (D_8019B358 == 0) {
            for (i = frame >> 3; --i != -1;) {
                part = func_801952B0(arg0);
                if (part == NULL) {
                    break;
                }
                angle = rand() & 0xFFF;
                part->unk8.vx = D_801B3C68[angle].unk0 >> 1;
                part->unk8.vy = D_801B3C68[angle].unk2 >> 1;
                part->unk0.vx = part->unk8.vx + pos.vx;
                part->unk0.vy = part->unk8.vy + pos.vy;
                part->unk0.vz = pos.vz - 0x1000;
                part->unk8.vx = -part->unk8.vx >> 3;
                part->unk8.vy = -part->unk8.vy >> 3;
                part->unk8.vz = 0x200;
                part->unk0.pad = 8;
                part->unk8.pad = 0x800;
            }
            func_80195D10(arg0);
        }
    }
    frame = arg0->unkC - 0xE0;
    if (frame < 0x1E) {
        func_801952B0_ret *part;
        func_801973D4_target *target;
        s32 i;
        VECTOR scale;

        if (frame == 0) {
            func_80195288(arg0);
            func_80192FAC(&D_801AD010, arg0->unk1F0, 0x1D8);
        }
        req.unk0.t[0] = req.unk0.t[1] = 0;
        req.unk0.t[2] = D_801B3C44 - 0x400;
        effectMatrixSetRotY(0x800, &req.unk0);
        scale.vx = scale.vy = ONE;
        scale.vz = 0x1400;
        ScaleMatrix(&req.unk0, &scale);
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk24 = D_8019B34C;
        req.unk22 = frame << 5;
        req.unk20 = -0x80;
        req.unk28 = D_801B3C60->unk31D4;
        func_80193408(arg0->unk1F0, func_80192B24, (EffectDrawRequest *)&req);
        if (D_8019B358 == 0) {
            for (i = 3; i != -1; i--) {
                part = func_801952B0(arg0);
                if (part == NULL) {
                    break;
                }
                part->unk0.vx = (rand() & 0xFFF) - 0x800;
                part->unk0.vy = -(rand() & 0x7FF);
                part->unk0.pad = 12;
                part->unk8.vz = 0x2AA;
                part->unk8.pad = 0x1000;
                part->unk8.vx = 0;
                part->unk8.vy = 0;
                part->unk0.vz = D_801B3C44 - 0x1000;
            }
            func_80195D10(arg0);
            for (i = 0; i < D_801B3BC4->anims->unk010; i++) {
                target = &arg0->unk14[i];
                target->unk0->pos.vz += frame;
                if (frame >= i * 2 + 15) {
                    target->unk0->pos.vz += frame << 5;
                    target->unk0->pos.vy -= frame << 3;
                }
            }
        }
    }
    frame = arg0->unkC - 0xFE;
    if (frame < 0x1E) {
        func_801973D4_work *work;
        func_801952B0_ret *part;
        func_801973D4_target *target;
        BattleEffectSlot *slot;
        func_80194A6C_arg0 *puff;
        s32 ratio;
        s32 angle;
        s32 i;
        SVECTOR pos;

        if (frame == 0) {
            func_80195288(arg0);
            func_80192FAC((EffectPoseModel *)D_801B3C60->unk23220, arg0->unk1F0, 0x8C);
        }
        func_80194604(&arg0->unk154, &D_801B3C58, &pos);
        req.unk0.t[0] = pos.vx;
        req.unk0.t[1] = pos.vy;
        req.unk0.t[2] = pos.vz;
        func_80194424(&req.unk0);
        req.unk24 = D_8019B354;
        req.unk22 = frame << 5;
        req.unk20 = 0x40;
        req.unk28 = D_801B3C60->unk31D4;
        func_80193408(arg0->unk1F0, func_80192B24, (EffectDrawRequest *)&req);
        work = func_800B3698(sizeof(func_801973D4_work));
        func_80196D18(0x800, 0x1000, 0x1000, &work->unk0);
        work->unk0.t[0] = -0x1F4;
        work->unk0.t[1] = 0;
        work->unk0.t[2] = D_801B3C44;
        CompMatrix(&D_800F02C8, &work->unk0, &work->unk0);
        SetRotMatrix(&work->unk0);
        SetTransMatrix(&work->unk0);
        work->unk20.unk1C = 0x2030;
        work->unk20.unk24.x = 0;
        work->unk20.unk24.y = 0;
        work->unk20.unk24.w = 256;
        work->unk20.unk24.h = 256;
        work->unk20.unk2C.x = 0;
        work->unk20.unk2C.y = 128;
        work->unk20.unk2C.w = 256;
        work->unk20.unk2C.h = 128;
        work->unk20.unk22 = 0;
        work->unk20.unk20 = 0;
        work->unk20.unk22 = (frame << 5) & 0x7F;
        work->unk20.unk18 = 0;
        work->unk20.unk4 = (u32 *)D_801AA424.unk8;
        work->unk20.unk0 = (s32 *)&D_801AA424;
        D_801B3C40 = func_801A4FD4(&work->unk20, D_800FA5E8->ot, 2, D_801B3C40);
        func_800B36B8(sizeof(func_801973D4_work));
        if (D_8019B358 == 0) {
            for (i = frame >> 2; --i != -1;) {
                part = func_801952B0(arg0);
                if (part == NULL) {
                    break;
                }
                angle = rand() & 0xFFF;
                part->unk8.vx = D_801B3C68[angle].unk0;
                part->unk8.vy = D_801B3C68[angle].unk2;
                part->unk0.vx = part->unk8.vx + pos.vx;
                part->unk0.vy = part->unk8.vy + pos.vy;
                part->unk0.vz = pos.vz - 0x1000;
                part->unk8.vx = -part->unk8.vx >> 3;
                part->unk8.vy = -part->unk8.vy >> 3;
                part->unk8.vz = 0x200;
                part->unk0.pad = 8;
                part->unk8.pad = 0x1000;
            }
            for (i = 3; i != -1; i--) {
                puff = func_800B2A84(&D_801B3BFC, func_80194A6C);
                if (puff == NULL) {
                    break;
                }
                puff->unk18 = 0x2000;
                puff->unkC.pad = 0;
                puff->unk1A = 0x1000;
                angle = (rand() & 0x1FFF) - 0x1000;
                puff->unkC.vx = angle;
                puff->unkC.vy = 0;
                puff->unk14 = -(s8)angle / 192;
                puff->unk16 = 20;
                puff->unk15 = 0;
                puff->unkC.vz = D_801B3C44;
            }
            func_80195D10(arg0);
            ratio = (frame << 12) / 20;
            for (i = 0; i < D_801B3BC4->anims->unk010; i++) {
                SVECTOR from;
                SVECTOR to;

                ratio -= 0x100;
                target = &arg0->unk14[i];
                if (ratio <= 0x1100) {
                    slot = target->unk0;
                    from.vx = target->unkC.vx;
                    from.vy = target->unkC.vy - 1000;
                    from.vz = target->unkC.vz;
                    to.vx = pos.vx;
                    to.vy = pos.vy - (target->unk4 + target->unk6) / 2;
                    to.vz = pos.vz;
                    if (i & 1) {
                        target->unk14.vz += 0x200;
                        target->unk14.vy += frame << 3;
                    } else {
                        target->unk14.vz -= 0x200;
                        target->unk14.vy -= frame << 3;
                    }
                    LoadAverageShort12(&from, &to, ONE - ratio, ratio, &slot->pos);
                    ratio = ONE - rcos(ratio >> 2);
                    if (ratio < 0) {
                        ratio = 0;
                    }
                    target->unkA = ratio * target->unk8 / ONE + ONE - ratio;
                } else {
                    target->unk1D = 0;
                }
            }
        }
    }
    frame = arg0->unkC - 0x11C;
    if (frame < 0x24) {
        func_801973D4_work *work;
        func_801952B0_ret *part;
        s32 i;
        SVECTOR pos;

        if (frame == 0) {
            part = arg0->unk42C;
            for (i = 127; i != -1; i--) {
                if (part->unk0.pad != 0) {
                    part->unk0.pad = 0x24;
                    part->unk8.pad = 0x800;
                    part->unk8.vx >>= 4;
                    part->unk8.vz >>= 4;
                }
                part++;
            }
            func_80192FAC((EffectPoseModel *)D_801B3C60->unk2786C, arg0->unk1F0, 0x11C);
        }
        func_80194604(&arg0->unk154, &D_801B3C58, &pos);
        req.unk0.t[0] = pos.vx;
        req.unk0.t[1] = pos.vy;
        req.unk0.t[2] = pos.vz;
        func_80194424(&req.unk0);
        req.unk24 = D_8019B354;
        req.unk22 = frame << 5;
        req.unk20 = 0x80;
        req.unk28 = D_801B3C60->unk31D4;
        func_80193408(arg0->unk1F0, func_80192B24, (EffectDrawRequest *)&req);
        work = func_800B3698(sizeof(func_801973D4_work));
        work->unk20.unkC = frame << 8;
        if (work->unk20.unkC < ONE) {
            func_80196D18(0x800, 0x1000, 0x1000, &work->unk0);
            work->unk0.t[0] = -0x1F4;
            work->unk0.t[1] = 0;
            work->unk0.t[2] = D_801B3C44;
            CompMatrix(&D_800F02C8, &work->unk0, &work->unk0);
            SetRotMatrix(&work->unk0);
            SetTransMatrix(&work->unk0);
            work->unk20.unk1C = 0x20F0;
            work->unk20.unk24.x = 0;
            work->unk20.unk24.y = 0;
            work->unk20.unk24.w = 256;
            work->unk20.unk24.h = 256;
            work->unk20.unk2C.x = 0;
            work->unk20.unk2C.y = 128;
            work->unk20.unk2C.w = 256;
            work->unk20.unk2C.h = 128;
            work->unk20.unk22 = 0;
            work->unk20.unk20 = 0;
            work->unk20.unk22 = (frame << 5) & 0x7F;
            *(s32 *)&work->unk20.unk8 = 0;
            work->unk20.unk18 = 0;
            work->unk20.unk4 = (u32 *)D_801AA424.unk8;
            work->unk20.unk0 = (s32 *)&D_801AA424;
            D_801B3C40 = func_801A4FD4(&work->unk20, D_800FA5E8->ot, 2, D_801B3C40);
        }
        func_800B36B8(sizeof(func_801973D4_work));
        if (D_8019B358 == 0) {
            func_80195C28(arg0);
        }
    }
    frame = arg0->unkC - 0x14F;
    if (frame < 0x2A) {
        func_801952B0_ret *part;
        func_801973D4_target *target;
        BattleEffectSlot *slot;
        s32 ratio;
        s32 level;
        s32 i;
        SVECTOR pos;
        VECTOR dir;
        MATRIX m;

        ratio = (frame << 12) / 42;
        if (frame == 0) {
            func_80195288(arg0);
            func_80192FAC((EffectPoseModel *)D_801B3C60->unk2C074, arg0->unk1F0, 0x1C0);
        }
        func_80194604(&arg0->unk154, &D_801B3C58, &pos);
        if (D_8019B358 == 0) {
            for (i = 4; i != 0; i--) {
                part = func_801952B0(arg0);
                if (part == NULL) {
                    break;
                }
                part->unk0.vx = (rand() & 0xFFF) - 0x800;
                part->unk0.vy = 0;
                part->unk0.pad = 12;
                part->unk8.vx = 0;
                part->unk0.vz = D_801B3C4C - 1000;
                part->unk8.vy = -(rand() & 0x40) - 0x20;
                part->unk8.vz = -400;
                part->unk8.pad = 0x1000;
            }
            func_80195A14(arg0);
            level = frame << 7;
            for (i = 0; i < D_801B3BC4->anims->unk010; i++) {
                SVECTOR from;
                SVECTOR to;

                level -= 0x100;
                target = &arg0->unk14[i];
                slot = target->unk0;
                if (level >= 0) {
                    if (i & 1) {
                        target->unk14.vz += 0x200;
                        target->unk14.vy += frame << 3;
                    } else {
                        target->unk14.vz -= 0x200;
                        target->unk14.vy -= frame << 3;
                    }
                    if (level < 0xC00) {
                        from.vx = target->unkC.vx >> 1;
                        from.vy = target->unkC.vy;
                        from.vz = target->unkC.vz;
                        to.vx = pos.vx;
                        to.vy = pos.vy - (target->unk4 + target->unk6) / 2;
                        to.vz = pos.vz;
                        LoadAverageShort12(&from, &to, level, ONE - level, &slot->pos);
                        level = rsin(level >> 2);
                        target->unkA = level + (ONE - level) * target->unk8 / ONE;
                        target->unk1D = 1;
                    } else {
                        slot->pos.vy -= 0x200;
                        target->unkA = ONE;
                    }
                }
            }
        }
        dir.vx = 0;
        dir.vy = -pos.vy;
        dir.vz = D_801B3C4C - D_801B3C44;
        func_800B51F8(&dir, &m);
        m.t[0] = pos.vx;
        m.t[1] = pos.vy;
        m.t[2] = pos.vz;
        CompMatrix(&D_800F02C8, &m, &req.unk0);
        req.unk24 = NULL;
        req.unk20 = -0x80;
        req.unk28 = D_801B3C60->unk31D4;
        func_80193408(arg0->unk1F0, func_80192B24, (EffectDrawRequest *)&req);
        level = frame * 372;
        if (level > 0x2000) {
            level = 0x2000;
        }
        func_80196A1C(&m, &D_801A3D6C, frame << 6, 0x1400, ratio >> 2, (frame << 9) + 0x800, 0x2000, 2, frame << 5, level);
        func_80196A1C(&m, &D_801A6E24, frame << 6, frame << 7, ratio >> 2, (frame << 9) + 0x800, 0x2000, 0, frame << 5, frame * 93 + 0x1000);
        func_80196A1C(&m, &D_801A7A1C, -frame << 6, frame << 7, ratio >> 2, (frame << 9) + 0x800, 0x2000, 1, frame << 5, frame * 93 + 0x1000);
        func_80196A1C(&m, &D_801A8614, frame << 6, frame << 7, ratio >> 2, (frame << 9) + 0x800, 0x2000, 2, frame << 5, frame * 93 + 0x1000);
    }
    frame = arg0->unkC - 0x179;
    if (frame < 0x28) {
        func_801973D4_work *work;
        func_801952B0_ret *part;
        func_801973D4_target *target;
        BattleEffectSlot *slot;
        D_801B7C68_Entry *entry;
        s32 level;
        s32 angle;
        s32 radius;
        s32 i;
        MATRIX m;

        if (frame == 0) {
            for (i = 0; i < D_801B3BC4->anims->unk010; i++) {
                target = &arg0->unk14[i];
                target->unk0->pos = target->unkC;
                target->unk14 = *(SVECTOR *)&target->unk0->unkC;
                if (i & 1) {
                    target->unk14.vz = 0x100;
                } else {
                    target->unk14.vz = -0x100;
                }
            }
            func_80195288(arg0);
        }
        if (D_8019B358 == 0) {
            for (i = 4; i != 0; i--) {
                part = func_801952B0(arg0);
                if (part == NULL) {
                    break;
                }
                angle = rand() & 0xFFF;
                part->unk8.vx = D_801B3C68[angle].unk0 >> 3;
                part->unk8.vz = D_801B3C68[angle].unk2 >> 3;
                part->unk0.pad = 12;
                part->unk8.vy = 0;
                part->unk8.pad = 0x1000;
            }
            func_80196D18(frame << 6, 0x5800, 0x2000, &m);
            m.t[0] = m.t[1] = 0;
            m.t[2] = D_801B3C44;
            SetRotMatrix(&m);
            SetTransMatrix(&m);
            func_80195AD8(arg0, 0x28, 0x800);
            for (i = 0; i < D_801B3BC4->anims->unk010; i++) {
                target = &arg0->unk14[i];
                slot = target->unk0;
                if (i & 1) {
                    target->unk14.vy += 0x100;
                } else {
                    target->unk14.vy -= 0x100;
                }
                if (target->unk0->unk4 == 0x8E) {
                    slot->pos.vy = -frame * 800 - i * 0x800;
                } else {
                    slot->pos.vy = -frame * 350 - i * 0x800;
                }
                radius = D_801B3C68[slot->pos.vy & 0x7FF].unk0 >> 2;
                angle = ((s16)(slot->pos.vy * 2) + (frame << 7)) & 0xFFF;
                slot->pos.vx = D_801B3C68[angle].unk0 * radius >> 12;
                slot->pos.vz = D_801B3C44 + (D_801B3C68[angle].unk2 * radius >> 12);
            }
        }
        if (frame < 0x19) {
            level = 0x2000;
        } else {
            level = (frame << 9) - 0x1000;
        }
        effectMatrixSetRotX(0x400, &m);
        m.t[0] = m.t[1] = 0;
        m.t[2] = D_801B3C44;
        func_80196A1C(&m, &D_801A3D6C, frame << 6, frame << 7, 0x400, 0x5800, 0x2000, 2, frame << 5, level);
        func_80196A1C(&m, &D_801A6E24, frame << 6, frame << 7, 0x400, 0x5800, 0x2000, 2, frame << 5, level);
        func_80196A1C(&m, &D_801A7A1C, -frame << 6, frame << 7, 0x400, 0x5800, 0x2000, 2, frame << 5, level);
        func_80196A1C(&m, &D_801A8614, frame << 6, frame << 7, 0x400, 0x5800, 0x2000, 2, frame << 5, level);
        work = func_800B3698(sizeof(func_801973D4_work));
        work->unk20.unk22 = 0;
        work->unk20.unk20 = 0;
        *(s32 *)&work->unk20.unk8 = 0;
        entry = &D_801B7C68[3];
        for (i = 3; i != -1; i--) {
            if (entry->unk8 < frame && frame < entry->unkA + 8) {
                if (frame < entry->unk8 + 8) {
                    work->unk20.unkC = ONE - ((frame - entry->unk8) << 9);
                    work->unk20.unk1C = 0xF0;
                } else if (entry->unkA < frame) {
                    work->unk20.unkC = (frame - entry->unkA) << 9;
                    work->unk20.unk1C = 0xF0;
                } else {
                    work->unk20.unk1C = 0x30;
                }
                func_80196D18(frame << 6, entry->unk0 + entry->unk2 * (frame - entry->unk8), entry->unk4, &work->unk0);
                work->unk0.t[0] = 0;
                work->unk0.t[1] = 0x400 - i * 2200;
                work->unk0.t[2] = D_801B3C44;
                CompMatrix(&D_800F02C8, &work->unk0, &work->unk0);
                SetRotMatrix(&work->unk0);
                SetTransMatrix(&work->unk0);
                work->unk20.unk18 = 0;
                work->unk20.unk0 = (s32 *)&D_801A995C;
                D_801B3C40 = func_801A4FD4(&work->unk20, D_800FA5E8->ot, 2, D_801B3C40);
            }
            entry--;
        }
        func_800B36B8(sizeof(func_801973D4_work));
    }
    frame = arg0->unkC - 0x1A1;
    if (frame < 0x17) {
        func_801952B0_ret *part;
        s32 i;

        if (frame == 0 && D_8019B358 == 0) {
            part = arg0->unk42C;
            for (i = 127; i != -1; i--) {
                if (part->unk0.pad != 0) {
                    part->unk0.pad += 0x28;
                    part->unk8.vx >>= 2;
                    part->unk8.vy >>= 2;
                    part->unk8.vz >>= 2;
                }
                part++;
            }
        }
        func_80195C28(arg0);
    }
    frame = arg0->unkC - 0x1B8;
    if (frame < 0x28) {
        func_801973D4_target *target;
        BattleEffectSlot *cur;
        func_801947A0_arg0 *fall;
        func_80194864_arg0 *dust;
        s32 i;

        if (frame == 0) {
            for (i = 0; i < D_801B3BC4->anims->unk010; i++) {
                target = &arg0->unk14[i];
                slot = target->unk0;
                target->unk14.vz += 0x800;
                slot->pos.vx = target->unkC.vx;
                slot->pos.vz = target->unkC.vz;
                slot->pos.vy -= target->unk4;
            }
        }
        if (D_8019B358 == 0) {
            for (i = 0; i < D_801B3BC4->anims->unk010; i++) {
                target = &arg0->unk14[i];
                slot = target->unk0;
                if (target->unk1C == 0) {
                    if (i & 1) {
                        target->unk14.vy += 0x100;
                    } else {
                        target->unk14.vy -= 0x100;
                    }
                    slot->pos.vy += 0x400;
                    if (slot->pos.vy >= -target->unk4) {
                        fall = func_800B2A84(&D_801B3BCC, func_801947A0);
                        if (fall != NULL) {
                            fall->unkC = target;
                            func_80192FAC((EffectPoseModel *)D_801B3C60->unk2EAA0, fall->unk10, sizeof(fall->unk10));
                        }
                        slot->pos.vy = -target->unk4;
                        target->unk14.vz = slot->unk10;
                        target->unk14.vy = slot->facing + 0x800;
                        func_801946D0(slot);
                        if (target->unk1E != 0) {
                            cur = slot;
                            while (1) {
                                if (cur->flags & BATTLE_SLOT_FLAG_UNK02) {
                                    cur->flags &= ~BATTLE_SLOT_FLAG_UNK04;
                                }
                                cur = cur->unk08C;
                                if (cur == slot || cur == NULL) {
                                    break;
                                }
                            }
                        } else {
                            slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
                        }
                        target->unk1C = 1;
                        if (i == 0) {
                            D_800F02C0.unk2 += 1000;
                        }
                    } else if ((frame & 3) == 0) {
                        dust = func_800B2A84(&D_801B3BDC, func_80194864);
                        if (dust != NULL) {
                            dust->unkC = target;
                            func_80192FAC((EffectPoseModel *)D_801B3C60->unk30760, dust->unk10, sizeof(dust->unk10));
                        }
                    }
                } else {
                    target->unk1C++;
                }
            }
            func_80195C28(arg0);
        }
    }
    if (frame < 0x5C8) {
        func_801973D4_target *target;
        s32 i;

        for (i = 0; i < D_801B3BC4->anims->unk010; i++) {
            target = &arg0->unk14[i];
            slot = target->unk0;
            if (target->unk1C != 0 && !(slot->unk074->unk2C & 0x40) && (slot->flags & BATTLE_SLOT_FLAG_UNK02)) {
                func_80197190(slot, &target->unk4);
                slot->pos.vy = -target->unk4;
                slot->mtx.t[1] = slot->pos.vy;
            }
        }
    }
    func_80195678(arg0);
    if (arg0->unkC >= 0xE0) {
        func_801973D4_target *target;
        BattleEffectSlot *slot;
        BattleEffectSlot *cur;
        s32 i;
        SVECTOR rot;

        rot.vx = rot.vz = 0;
        for (i = 0; i < D_801B3BC4->anims->unk010; i++) {
            target = &arg0->unk14[i];
            slot = target->unk0;
            if (target->unk1C == 0) {
                if (target->unk1D != 0 && (slot->flags & BATTLE_SLOT_FLAG_UNK02)) {
                    VECTOR scale;

                    rot.vy = (target->unk4 + target->unk6) >> 1;
                    scale.vx = scale.vy = scale.vz = target->unkA;
                    slot->mtx.t[0] = slot->pos.vx;
                    slot->mtx.t[1] = slot->pos.vy;
                    slot->mtx.t[2] = slot->pos.vz;
                    if (target->unk1E != 0) {
                        cur = slot;
                        while (1) {
                            if (cur->flags & BATTLE_SLOT_FLAG_UNK02) {
                                func_80193E68(cur, &target->unk14, &rot, &scale);
                            }
                            cur = cur->unk08C;
                            if (cur == slot || cur == NULL) {
                                break;
                            }
                        }
                    } else {
                        func_80193E68(slot, &target->unk14, &rot, &scale);
                    }
                }
                if (target->unk1E != 0) {
                    cur = slot;
                    while (1) {
                        if (cur->flags & BATTLE_SLOT_FLAG_UNK02) {
                            cur->flags |= BATTLE_SLOT_FLAG_UNK04;
                        }
                        cur = cur->unk08C;
                        if (cur == slot || cur == NULL) {
                            break;
                        }
                    }
                } else {
                    slot->flags |= BATTLE_SLOT_FLAG_UNK04;
                }
            }
        }
    }
    if ((u32)(arg0->unkC - 0x64) < 0x115 && (u32)(arg0->unkC - 0xE0) >= 0x1E) {
        D_800FA5F0 = func_80194190(&arg0->unk154, 0x2000, D_801B3C60->unk31D4, D_800FA5F0, D_800FA4FC);
    }
    if (arg0->unkC == 0) {
        func_80193B78(0x2CF, D_801B3C60->unk2321C, 2);
        func_80193B78(0x2D0, D_801B3C60->unk2321C, 1);
        func_80193B78(0x2D1, D_801B3C60->unk2321C, 3);
        func_80193B78(0x2D2, D_801B3C60->unk31220, 5);
    } else if (arg0->unkC == 0x63) {
        if (func_80193C5C() != 0) {
            return 0;
        }
        func_80193B78(0x2D3, D_801B3C60->unk2321C, 3);
        func_80193B78(0x2D4, D_801B3C60->unk23220, 5);
    } else if (arg0->unkC == 0xB7) {
        if (func_80193C5C() != 0) {
            return 0;
        }
    } else if (arg0->unkC == 0xE0) {
        func_80193B78(0x2D5, D_801B3C60->unk2321C, 3);
        func_80193B78(0x2D6, D_801B3C60->unk23220, 5);
    } else if (arg0->unkC == 0xFD) {
        if (func_80193C5C() != 0) {
            return 0;
        }
    } else if (arg0->unkC == 0x1E0) {
        if (D_801B3BCC.unk0 != NULL) {
            return 0;
        }
        func_80193B78(0x168, D_801B3C60->unk31220, 1);
        func_80193B78(0x169, D_801B3C60->unk31220, 1);
        func_80193B78(0x16A, D_801B3C60->unk31220, 1);
    }
    func_80193BB0();
    if ((u32)(arg0->unkC - 0x82) < 0xF7 && (u32)(arg0->unkC - 0xE0) >= 0x1E) {
        func_80194130(&arg0->unk154);
    }
    frame = arg0->unkC;
    if (frame < 0x28) {
        if (frame == 0) {
            func_800C4764(D_801B32AC, 1, 0x80);
            D_800F02A0 = 0;
            D_800FA500 = 240;
            D_800E3D78.vx = 0;
            D_800E3D78.vy = -900;
            D_800E3D78.vz = D_801B3C4C - 2000;
            D_800E3D70.vx = 0;
            D_800E3D70.vy = -1200;
            D_800E3D70.vz = D_801B3C4C - 200;
        }
        func_801944D0(0, ((0x28 - frame) << 3) + 0x1000);
        D_800E3D70.vy = -1200;
    }
    if (arg0->unkC == 0x27) {
        D_800FA500 = 288;
        D_800E3D78.vx = 0;
        D_800E3D78.vy = -2984;
        D_800E3D78.vz = D_801B3C4C - 2112;
        D_800E3D70.vx = -4096;
        D_800E3D70.vy = -1208;
        D_800E3D70.vz = D_801B3C4C - 9110;
    }
    frame = arg0->unkC - 0x28;
    if (frame < 0x3C) {
        func_801944D0(16, 0x1000);
    }
    if (arg0->unkC == 0x63) {
        BattleEffectSlot *slot;

        slot = &arg0->unk154;
        slot->mtx.m[0][0] = slot->mtx.m[1][1] = slot->mtx.m[2][2] = 0x1800;
        slot->mtx.m[0][1] = slot->mtx.m[0][2] = slot->mtx.m[1][0] = slot->mtx.m[1][2] = slot->mtx.m[2][0] = slot->mtx.m[2][1] = 0;
        slot->mtx.t[0] = 0;
        slot->mtx.t[1] = -0x2000;
        slot->mtx.t[2] = D_801B3C4C;
        slot->pos.vx = 0;
        slot->pos.vy = -0x2000;
        slot->pos.vz = D_801B3C4C;
        func_8019406C(slot, (D_800F05F0_Entry *)arg0->unk41C, (func_8019406C_arg2 *)D_801B3C60->unk31220);
        func_80194100(slot, 0);
        D_800E3D78.vx = 0;
        D_800E3D78.vy = -4511;
        D_800E3D78.vz = D_801B3C4C;
        D_800E3D70.vx = 0;
        D_800E3D70.vy = -1674;
        D_800E3D70.vz = D_801B3C4C - 2358;
        func_800C4764(D_801B34A4, 1, 0x80);
    }
    if (arg0->unkC == 0x6B) {
        func_800C4A00(0x80, 1, 0x7F);
    }
    if (arg0->unkC == 0x7B) {
        D_800E3D78.vx = -1170;
        D_800E3D78.vy = -5545;
        D_800E3D78.vz = D_801B3C4C - 1156;
        D_800E3D70.vx = 1529;
        D_800E3D70.vy = -4374;
        D_800E3D70.vz = D_801B3C4C + 2568;
    }
    frame = arg0->unkC - 0x7C;
    if (frame < 0x1E) {
        func_801944D0(0, 0x1054);
        D_800E3D78.vy += 0x82;
        frame = arg0->unkC - 0x90;
        if (frame < 6) {
            D_800F02C0.unk2 = rcos(frame * 341 + 0xAA) * 100 >> 12;
            if (frame & 1) {
                D_800F02C0.unk2 = -D_800F02C0.unk2;
            }
        }
    }
    if (arg0->unkC == 0x99) {
        D_800E3D78.vx = -532;
        D_800E3D78.vy = -2200;
        D_800E3D78.vz = D_801B3C4C - 234;
        D_800E3D70.vx = 1899;
        D_800E3D70.vy = -2121;
        D_800E3D70.vz = D_801B3C4C - 1367;
    }
    frame = arg0->unkC - 0x9A;
    if (frame < 10) {
        func_801944D0(-0x15, 0xFA0);
    } else if (frame == 10) {
        D_800E3D78.vx = -475;
        D_800E3D78.vy = -2524;
        D_800E3D78.vz = D_801B3C4C - 369;
        D_800E3D70.vx = -363;
        D_800E3D70.vy = -1397;
        D_800E3D70.vz = D_801B3C4C - 7373;
    }
    frame = arg0->unkC - 0xB7;
    if (frame < 0x29) {
        s32 level;
        SVECTOR from;
        SVECTOR to;

        level = (frame << 12) / 41;
        if (frame == 0) {
            func_800C4A00(0x80, 1, 0x7F);
        }
        level = ONE - rcos(level >> 2);
        level = ONE - rcos(level >> 2);
        from.vx = -475;
        from.vy = -2524;
        from.vz = D_801B3C4C - 369;
        to.vx = -412;
        to.vy = -3300;
        to.vz = D_801B3C4C + 1252;
        LoadAverageShort12(&from, &to, ONE - level, level, &D_800E3D78);
        from.vx = -363;
        from.vy = -1397;
        from.vz = D_801B3C4C - 7373;
        to.vx = -343;
        to.vy = -2199;
        to.vz = D_801B3C4C - 605;
        LoadAverageShort12(&from, &to, ONE - level, level, &D_800E3D70);
    }
    if (arg0->unkC == 0xDF) {
        func_800C4764(D_801B3648, 1, 0x80);
        D_800E3D78.vx = 847;
        D_800E3D78.vy = -1548;
        D_800E3D78.vz = D_801B3C44 + 592;
        D_800E3D70.vx = 5346;
        D_800E3D70.vy = -485;
        D_800E3D70.vz = D_801B3C44 + 2108;
    }
    frame = arg0->unkC - 0x9A;
    if (frame < 0x1E) {
        func_801944D0(0, 0x1000);
    }
    if (arg0->unkC == 0xFD) {
        D_800E3D78.vx = 0;
        D_800E3D78.vy = -2834;
        D_800E3D78.vz = D_801B3C4C;
        D_800E3D70.vx = -1302;
        D_800E3D70.vy = -335;
        D_800E3D70.vz = D_801B3C4C + 5260;
    }
    frame = arg0->unkC - 0xFE;
    if (frame < 0x1E) {
        func_801944D0(rsin((frame << 12) / 60) >> 8, 0xFA0);
        D_800E3D70.vy -= 200;
    }
    if (arg0->unkC == 0x11B) {
        D_800E3D78.vx = -315;
        D_800E3D78.vy = -1788;
        D_800E3D78.vz = D_801B3C44 + 5013;
        D_800E3D70.vx = -1385;
        D_800E3D70.vy = -711;
        D_800E3D70.vz = D_801B3C44 - 2658;
    }
    if (arg0->unkC == 0x13F) {
        D_800E3D78.vx = -115;
        D_800E3D78.vy = -2730;
        D_800E3D78.vz = D_801B3C4C + 633;
        D_800E3D70.vx = 345;
        D_800E3D70.vy = -3969;
        D_800E3D70.vz = D_801B3C4C - 491;
    }
    frame = arg0->unkC - 0x14E;
    if (frame < 0x2B) {
        s32 level;
        SVECTOR from;
        SVECTOR to;

        level = (frame << 12) / 43;
        if (frame == 0) {
            func_800C4A00(0x80, 1, 0x7F);
        }
        level = rsin(level >> 2);
        from.vx = -115;
        from.vy = -2730;
        from.vz = D_801B3C4C + 633;
        to.vx = -747;
        to.vy = -1662;
        to.vz = D_801B3C4C - 1941;
        LoadAverageShort12(&from, &to, ONE - level, level, &D_800E3D78);
        from.vx = 345;
        from.vy = -3969;
        from.vz = D_801B3C4C - 491;
        to.vx = 3454;
        to.vy = -348;
        to.vz = D_801B3C4C - 7851;
        LoadAverageShort12(&from, &to, ONE - level, level, &D_800E3D70);
    }
    if (arg0->unkC == 0x178) {
        func_800C4764(D_801B3860, 1, 0x80);
        D_800E3D78.vx = 0;
        D_800E3D78.vy = ((arg0->unk14[0].unk0->pos.vy + 0x1000) >> 2) - 0x1000;
        D_800E3D78.vz = D_801B3C44;
        D_800E3D70.vx = -888;
        D_800E3D70.vy = -3673;
        D_800E3D70.vz = D_801B3C44 - 7639;
    }
    frame = arg0->unkC - 0x179;
    if (frame < 0x28) {
        D_800E3D78.vy = ((arg0->unk14[0].unk0->pos.vy + 0x1000) >> 2) - 0x1000;
        func_801944D0(0x20, 0x1000);
    }
    frame = arg0->unkC - 0x1B8;
    if (frame < 0x28) {
        if (frame == 8) {
            func_800C4764(D_801B39AC, 1, 0x80);
        }
        if (arg0->unk14[0].unk1C < 3) {
            func_800C6DEC(arg0->unk14[0].unk0, &D_800E3D78);
            D_800E3D70.vy = (D_800E3D78.vy >> 2) - 1000;
            D_800E3D70.vz = D_800E3D78.vz;
            D_800E3D78.vy >>= 1;
            D_800E3D70.vx = D_800E3D78.vx + (arg0->unk14[0].unk0->unk026 >> 1) + 3000;
        }
    }
    if (arg0->unkC == 0x1DC) {
        stopVibration(arg0->unk10);
    }
    arg0->unkC++;
    if (arg0->unkC < 0x1E1) {
        return 0;
    }
    D_801B3C54 = 0;
    if (arg0->unkC < 0x1FE) {
        s32 i;

        for (i = 0; i < D_801B3BC4->anims->unk010; i++) {
            if (!(arg0->unk14[i].unk0->unk074->unk2C & 0x40)) {
                return 0;
            }
        }
    }
    if (func_80193DD4(2) != 0) {
        func_801973D4_target *target;
        s32 i;

        for (i = 0; i < D_801B3BC4->anims->unk010; i++) {
            target = &arg0->unk14[i];
            target->unk0->pos.vx = target->unkC.vx;
            target->unk0->pos.vy = target->unkC.vy;
            target->unk0->pos.vz = target->unkC.vz;
        }
        return 2;
    }
    arg0->unkC = 0x208;
    return 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_801973D4);
#endif

static void func_8019AAE0(func_80196A1C_model *arg0) {
    SVECTOR *vert = arg0->unk8;
    s32 count = arg0->unk4;

    do {
        vert->pad = vert->vy + ONE;
        vert++;
        count--;
    } while (count != 0);
}

static void func_8019AB08(func_80196A1C_model *arg0) {
    SVECTOR *vert = arg0->unk8;
    s32 count = arg0->unk4;

    do {
        vert->pad = vert->vz;
        vert++;
        count--;
    } while (count != 0);
}

static s32 func_8019AB2C(func_8019AB2C_arg0 *arg0) {
    func_801973D4_target swap;
    func_801973D4_arg0 *task;
    func_801973D4_target *target;
    func_801973D4_target *other;
    BattleEffectSlot *slot;
    s32 busy;
    s32 i;
    s32 j;
    s32 k;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801B3C40 = D_801B3C60->unk71D4[0];
    } else {
        arg0->unk10 = 1;
        D_801B3C40 = D_801B3C60->unk71D4[1];
    }
    D_801B3C54 = 0;
    if (arg0->unkC == 2 && D_8019B358 == 0) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801B3C0C, D_801B3C60->unk21A4, sizeof(func_801973D4_arg0), 1);
            func_800B2A00(&D_801B3BFC, D_801B3C60->unk1AA4, sizeof(func_80194928_arg0), 64);
            func_800B2A00(&D_801B3BEC, D_801B3C60->unkD90, sizeof(func_80194FCC_arg0), 3);
            func_800B2A00(&D_801B3BDC, D_801B3C60->unk640, sizeof(func_80194864_arg0), 12);
            func_800B2A00(&D_801B3BCC, D_801B3C60->unk0, sizeof(func_801947A0_arg0), 4);
            task = func_800B2A84(&D_801B3C0C, func_801973D4);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801973D4_arg0) - sizeof(func_800B2A84_Node)) / 4);
            task->unk10 = startVibration(D_801B3A74, 1, 0x80);
            task->unk102C = task->unk42C;
            for (i = 0; i < D_801B3BC4->anims->unk010; i++) {
                target = &task->unk14[i];
                target->unk0 = &D_800EF2D0[D_801B3BC4->anims->parts[i].half[0].unk0];
                target->unkC = target->unk0->pos;
                target->unk14 = *(SVECTOR *)&target->unk0->unkC;
                target->unk1D = 1;
                target->unkA = ONE;
                target->unk1C = 0;
                target->unk14.vy += 0x800;
                if (target->unk0->unk026 == 0) {
                    target->unk8 = 16;
                } else {
                    target->unk8 = 0x10000 / (target->unk0->unk026 + 0x400);
                }
                func_80197190(target->unk0, &target->unk4);
            }
            for (i = 0; i < D_801B3BC4->anims->unk010 - 1; i++) {
                for (j = i + 1; j < D_801B3BC4->anims->unk010; j++) {
                    if (task->unk14[i].unk0->pos.vx < task->unk14[j].unk0->pos.vx) {
                        swap = task->unk14[i];
                        task->unk14[i] = task->unk14[j];
                        task->unk14[j] = swap;
                    }
                }
            }
            for (i = 0; i < D_801B3BC4->anims->unk010; i++) {
                target = &task->unk14[i];
                slot = target->unk0;
                target->unk1E = 0;
                slot = slot->unk08C;
                if (slot != NULL) {
                    while (slot != target->unk0) {
                        if (slot == NULL) {
                            break;
                        }
                        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
                            for (k = 0; k < D_801B3BC4->anims->unk010; k++) {
                                other = &task->unk14[k];
                                if (other->unk0 == slot) {
                                    goto next;
                                }
                            }
                        }
                        slot = slot->unk08C;
                    }
                }
                target->unk1E = 1;
next:;
            }
            func_8019AAE0(&D_8019C6BC);
            func_8019AAE0(&D_801A07EC);
            func_8019AAE0(&D_801A1D6C);
            func_8019AB08(&D_801A3D6C);
            func_8019AB08(&D_801A6E24);
            func_8019AB08(&D_801A7A1C);
            func_8019AB08(&D_801A8614);
            func_80193A68(&D_801B3C60->unk231D4);
        }
    }
    if (arg0->unkF != 0) {
        busy = func_800B2B68(&D_801B3C0C);
        func_800B2B68(&D_801B3BFC);
        func_800B2B68(&D_801B3BEC);
        func_800B2B68(&D_801B3BDC);
        func_800B2B68(&D_801B3BCC);
    }
    func_800C6DB4(D_801B3C54, 0);
    if (D_8019B358 != 0) {
        return 0;
    }
    if (arg0->unkF != 0 && busy == 0) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_8019B1B8(EffectAnimSet *arg0) {
    func_8019AB2C_arg0 *task;
    s32 count;
    s32 i;

    D_801B3C50 = 0;
    func_800BB084(&D_801B7C98);
    func_800BB084(D_801E92B8);
    D_801B3C60 = &D_801B7C98;
    D_801B3BC4 = arg0;
    D_801B3BC8 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801B3C1C, &D_801B3C2C, sizeof(D_801B3C2C), 1);
    task = func_800B2A84(&D_801B3C1C, func_8019AB2C);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    count = D_801B3BC4->anims->unk010;
    D_801B3C44 = 0;
    for (i = 0; i < count; i++) {
        D_801B3C44 += D_800EF2D0[D_801B3BC4->anims->parts[i].half[0].unk0].pos.vz;
    }
    D_801B3C44 /= count;
    D_801B3C4C = D_801B3C44 + 4000;
    return &D_801B3C1C;
}
