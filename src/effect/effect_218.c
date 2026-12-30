#include "common.h"
#include "battle/bc_object11.h"
#include "effect/lib/emit_mode.h"
#include "psxsdk/libcd.h"
#include "battle/bc_object10.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object9.h"
#include "battle/bc_object5.h"
#include "effect/lib/emit_common.h"
#include "peripherals/vibration.h"
#include "psxsdk/libc.h"
#include "effect/gte_func_801ABBD8.h"
#include "psxsdk/inline_c.h"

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
} func_80191414_packet;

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
} func_80190D84_packet;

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
} func_80190780_packet;

typedef union {
    /** 0x00 */ u32 word;
    /** 0x00 */ CVECTOR cv;
} func_80191C34_colour;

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
    /** 0x5C */ func_80191C34_colour unk5C[5];
    /** 0x70 */ s32 unk70;
    /** 0x74 */ s32 unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ s32 unk7C;
    /** 0x80 */ s32 unk80;
    /** 0x84 */ s32 unk84;
    /** 0x88 */ u32 unk88;
    /** 0x8C */ u32 unk8C;
} func_80191C34_arg0;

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
} func_80191C34_prim;

static func_80191C34_prim *func_80191414(func_80191C34_arg0 *arg0, u32 *arg1, s32 arg2, func_80191C34_prim *arg3);

static func_80191C34_prim *func_80190D84(func_80191C34_arg0 *arg0, u32 *arg1, s32 arg2, func_80191C34_prim *arg3);

static func_80191C34_prim *func_80190780(func_80191C34_arg0 *arg0, u32 *arg1, s32 arg2, func_80191C34_prim *arg3);

static func_80191C34_prim *func_80190274(func_80191C34_arg0 *arg0, u32 *arg1, s32 arg2, func_80191C34_prim *arg3);
extern MATRIX D_801A6790;

typedef struct {
    /** 0x00 */ s32 *dispatch;
    /** 0x04 */ s32 *unk04;
    /** 0x08 */ union {
        /** 0x00 */ u32 word;
        /** 0x00 */ CVECTOR cv;
    } unk08;
    /** 0x0C */ s32 depth;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u8 pad12[0x14 - 0x12];
    /** 0x14 */ s32 cmd;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s32 flags;
    /** 0x20 */ s32 *unk20;
    /** 0x24 */ s32 unk24;
    /** 0x28 */ u8 pad28[0x2C - 0x28];
    /** 0x2C */ s32 unk2C;
    /** 0x30 */ s32 unk30;
    /** 0x34 */ SVECTOR unk34[4];
    /** 0x54 */ u8 pad54[0x58 - 0x54];
    /** 0x58 */ SVECTOR unk58;
} func_8019599C_arg0;

#define FUNC_801932BC_FLAG_1 0x1
#define FUNC_801932BC_FLAG_2 0x2
#define FUNC_801932BC_FLAG_4 0x4
#define FUNC_801932BC_FLAG_8 0x8
#define FUNC_801932BC_FLAG_10 0x10
#define FUNC_801932BC_FLAG_20 0x20
#define FUNC_801932BC_FLAG_40 0x40
#define FUNC_801932BC_FLAG_80 0x80
#define FUNC_801932BC_GTE_FLAG_20000 0x20000
#define FUNC_801932BC_GTE_FLAG_40000 0x40000
#define FUNC_801932BC_FLAG_2000000 0x2000000
#define FUNC_801932BC_SCREEN_WIDTH 320
#define FUNC_801932BC_SCREEN_HEIGHT 216

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 padA;
} func_801932BC_face;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
} func_801932BC_packet;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
} func_801936BC_rec;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
} func_801936BC_packet;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
} func_80194024_rec;

typedef union {
    u32 word;
    u16 half[2];
} func_80194024_uv;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ func_80194024_uv unkC;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ func_80194024_uv unk14;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
    /** 0x24 */ u32 unk24;
} func_80194024_packet;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ func_80194024_uv unk8;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
} func_80193B70_rec;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ func_80194024_uv unkC;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ func_80194024_uv unk14;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ u32 unk1C;
} func_80193B70_packet;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
} func_80194590_rec;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ s16 x0;
    /** 0x0A */ s16 y0;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ s16 x1;
    /** 0x12 */ s16 y1;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ s16 x2;
    /** 0x1A */ s16 y2;
} func_80194590_packet;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
} func_801949CC_rec;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ s16 x0;
    /** 0x0A */ s16 y0;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ s16 x1;
    /** 0x12 */ s16 y1;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ s16 x2;
    /** 0x1A */ s16 y2;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ s16 x3;
    /** 0x22 */ s16 y3;
} func_801949CC_packet;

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
} func_80194EE4_rec;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ func_80194024_uv unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ func_80194024_uv unk18;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
    /** 0x24 */ u32 unk24;
} func_80194EE4_packet;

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
} func_801953CC_rec;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ func_80194024_uv unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ func_80194024_uv unk18;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
    /** 0x24 */ u32 unk24;
    /** 0x28 */ u32 unk28;
    /** 0x2C */ u16 unk2C;
    /** 0x2E */ u16 unk2E;
    /** 0x30 */ u32 unk30;
} func_801953CC_packet;

extern func_800BB368_out *D_801A64A8;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_80191FF8_work;

typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
} func_80191ECC_arg2;

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 unk2;
    /** 0x3 */ u8 unk3;
    /** 0x4 */ u8 unk4;
    /** 0x5 */ u8 unk5[1][2];
} func_801920E8_record;

extern s16 D_801A7A86[];

extern u8 *D_801A76F8;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s16 *unk14;
    /** 0x18 */ MATRIX *unk18;
    /** 0x1C */ BattleEffectSlot *unk1C;
} func_8019236C_arg0;

extern s32 D_801A7B8C;

extern func_800B2A84_List D_801A76E8;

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
} D_801A76E8_Node;

extern func_800B2A84_List D_801A7688;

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
} D_801A7688_Node;

#define D_801A7908_COUNT 24
#define D_801A64A0_COUNT 200
#define D_801A64A4_COUNT 150
#define D_801A64AC_COUNT 8

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
    /** 0x6 */ s16 unk6;
} D_801A64AC_entry;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
} D_801A7908_entry;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801A64A0_entry;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ VECTOR unk28;
    /** 0x38 */ VECTOR unk38;
} func_80196B44_work;

extern BattleSpriteAnim D_8019A50C;
extern BattleSpriteAnim D_8019A5B4;
extern BattleSpriteAnim D_8019A760;
extern s32 D_8019A9E8[];
extern s32 D_8019C0D8[];
extern s32 D_8019D210[];
extern s32 D_8019EB58[];
extern s32 D_8019F800[];
extern s32 D_801A25B8[];
extern D_801A64A0_entry *D_801A64A0;
extern D_801A64AC_entry D_801A64AC[D_801A64AC_COUNT];
extern VECTOR D_801A64EC;
extern s32 *D_801A650C[D_801A7908_COUNT];
extern SVECTOR D_801A656C[D_801A7908_COUNT];
extern MATRIX D_801A7708;
extern MATRIX D_801A7728;
extern BattleEffectSlot D_801A7748;
extern D_801A7908_entry D_801A7908[D_801A7908_COUNT];
static MATRIX *func_80196130(SVECTOR *arg0, s16 arg1, s32 arg2);
s32 func_8019599C(func_8019599C_arg0 *arg0, u32 *arg1, s32 arg2, s32 arg3);
static func_80191C34_prim *func_80191C34(func_80191C34_arg0 *arg0, u32 *arg1, s32 arg2, func_80191C34_prim *arg3);

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
} D_801A64A4_entry;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ MATRIX unk28;
    /** 0x48 */ VECTOR unk48;
    /** 0x58 */ VECTOR unk58;
} func_801983A8_work;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x10 - 0xE];
} D_801A6848_Node;

#define D_801A6848_COUNT 2
#define D_801A6878_COUNT 100
#define D_801A7698_COUNT 2

extern s32 D_8019FEE8[];
extern s32 D_801A2E68[];
extern s32 D_801A3F58[];
extern s32 D_801A58C0[];
extern s32 D_801A5DD0[];
extern u8 D_801A5F90[];
extern u8 D_801A60C8[];
extern u8 D_801A62A4[];
extern u8 D_801A63FC[];
extern D_801A64A4_entry *D_801A64A4;
extern VECTOR D_801A64FC;
extern s16 D_801A662C[];
extern EffectAnimSet *D_801A6838;
extern s32 D_801A683C;
extern s32 D_801A6840;
extern D_801A6848_Node D_801A6848[D_801A6848_COUNT];
extern func_800B2A84_List D_801A6868;
extern D_801A7688_Node D_801A6878[D_801A6878_COUNT];
extern D_801A76E8_Node D_801A7698[D_801A7698_COUNT];
extern SVECTOR D_801A7700;
extern D_800F05F0_Entry D_801A77E8;
extern s32 D_801A781C;
extern s32 D_801A7820;
extern u8 D_801A7824;
extern BattleEffectSlot D_801A7828;
extern D_800F05F0_Entry D_801A78C8;
extern SVECTOR D_801A7B90;
extern u8 D_801A7BA0[];
extern u8 D_801B0950[];
extern u8 D_801B151C[];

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
} D_801A7AA8_Struct;

#define FUNC_8019236C_FLAG_40 0x40

#define FUNC_8019236C_FLAG_80 0x80

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ VECTOR unk10;
    /** 0x20 */ func_800C71D8_arg1 unk20;
} func_8019236C_work;

extern D_801A7AA8_Struct *D_801A7B84;
extern D_801A7AA8_Struct D_801A7AA8;
extern D_801A7AA8_Struct *D_801A7B88;
extern D_801A7AA8_Struct D_801A7B18;
extern SVECTOR D_801A7B98;

typedef struct {
    /** 0x00 */ u8 pad0[0x2C];
    /** 0x2C */ union {
        /** 0x00 */ s32 word;
        /** 0x00 */ u16 half[2];
    } unk2C;
    /** 0x30 */ EffectMesh unk30;
    /** 0x40 */ struct EffectAttachment unk40;
    /** 0x54 */ s32 unk54;
} func_80197888_model;

extern DR_MOVE D_801A67B0;
extern DR_ENV D_801A67C8;
extern DR_AREA D_801A6808;
extern DR_OFFSET D_801A6818;
extern DR_STP D_801A6828;
extern u16 D_801A6834[2];

static func_800B2A84_List *func_80190000(EffectAnimSet *arg0);
static s32 func_8019236C(func_8019236C_arg0 *arg0);
s32 func_801932BC(func_8019599C_arg0 *arg0, u32 *arg1, s32 arg2, s32 arg3);
static s32 func_801936BC(func_8019599C_arg0 *arg0, u32 *arg1, s32 arg2, s32 arg3);
s32 func_80193B70(func_8019599C_arg0 *arg0, u32 *arg1, s32 arg2, s32 arg3);
static s32 func_80194024(func_8019599C_arg0 *arg0, u32 *arg1, s32 arg2, s32 arg3);
s32 func_80194590(func_8019599C_arg0 *arg0, u32 *arg1, s32 arg2, s32 arg3);
static s32 func_801949CC(func_8019599C_arg0 *arg0, u32 *arg1, s32 arg2, s32 arg3);
s32 func_80194EE4(func_8019599C_arg0 *arg0, u32 *arg1, s32 arg2, s32 arg3);
static s32 func_801953CC(func_8019599C_arg0 *arg0, u32 *arg1, s32 arg2, s32 arg3);
static void func_80195CC0(u8 arg0, u8 arg1, u8 arg2, s32 arg3);
static s32 func_80195E38(D_801A7688_Node *arg0);
static s32 func_80195F04(D_801A7688_Node *arg0);
static void func_80196044(void);
static s32 func_801961F4(D_801A7688_Node *arg0);
static void func_801964E4(void);
static s32 func_8019658C(D_801A7688_Node *arg0);
static void func_801966EC(void);
static s32 func_80196798(D_801A7688_Node *arg0);
static s32 func_8019681C(D_801A7688_Node *arg0);
static void func_80196B08(void);
static s32 func_80196B44(D_801A7688_Node *arg0);
static s32 func_80197040(D_801A7688_Node *arg0);
static s32 func_801971D0(D_801A7688_Node *arg0);
static s32 func_801973D0(D_801A7688_Node *arg0);
static s32 func_801975C4(D_801A7688_Node *arg0);
static void func_80197668(void);
void func_80197888(SVECTOR *arg0);
static s32 func_80197DB4(D_801A7688_Node *arg0);
static s32 func_80197FA8(D_801A7688_Node *arg0);
static s32 func_801983A8(D_801A7688_Node *arg0);
static s32 func_801989C0(D_801A7688_Node *arg0);
static s32 func_80198D74(D_801A7688_Node *arg0);
static void func_80198F44(void);
static s32 func_80198FC0(D_801A7688_Node *arg0);
static s32 func_80199238(D_801A7688_Node *arg0);
static s32 func_801993B4(D_801A7688_Node *arg0);
static s32 func_801995A4(D_801A7688_Node *arg0);
static s32 func_80199A6C(D_801A76E8_Node *arg0);
static s32 func_80199B90(D_801A7688_Node *arg0);
static s32 func_8019A2A8(D_801A6848_Node *arg0);

static func_800B2A84_List *func_80190000(EffectAnimSet *arg0) {
    SVECTOR vec;
    D_801A6848_Node *root;
    D_801A7688_Node *task;
    s32 i;

    // D_801A76F8 is a byte buffer that holds several kinds of data, so the records in it need casts.
    D_801A76F8 = D_801B151C;
    D_801A64A0 = (D_801A64A0_entry *)(D_801A76F8 + 0x2D000);
    D_801A64A4 = (D_801A64A4_entry *)(D_801A76F8 + 0x2E800);
    D_801A64A8 = (func_800BB368_out *)(D_801A76F8 + 0x2F800);
    D_801A6838 = arg0;
    D_801A683C = arg0->anims->parts->half[0].unk0;
    D_801A6840 = arg0->slot;
    func_800B2A00(&D_801A6868, D_801A6848, sizeof(D_801A6848[0]), D_801A6848_COUNT);
    root = func_800B2A84(&D_801A6868, func_8019A2A8);
    root->unkC = 0;
    func_800B2A00(&D_801A7688, D_801A6878, sizeof(D_801A6878[0]), D_801A6878_COUNT);
    task = func_800B2A84(&D_801A7688, func_80199B90);
    task->unkC = 0;
    func_800B2A00(&D_801A76E8, D_801A7698, sizeof(D_801A7698[0]), D_801A7698_COUNT);
    for (i = 0; i < D_801A64A0_COUNT; i++) {
        D_801A64A0[i].unk0 = 0;
    }
    for (i = 0; i < D_801A64A4_COUNT; i++) {
        D_801A64A4[i].unk0 = 0;
    }
    func_800BB084(D_801B151C);
    vec.vx = 0;
    vec.vy = D_800EF2D0[D_801A683C].facing + 2048;
    vec.vz = 0;
    RotMatrix(&vec, &D_801A7708);
    func_800B37E0(D_801A6838->unk002, &D_801A7700);
    D_801A7708.t[0] = 0;
    D_801A7708.t[1] = 0;
    D_801A7708.t[2] = D_801A7700.vz;
    vec.vx = 0;
    vec.vy = 0;
    vec.vz = -4500;
    ApplyMatrixSV(&D_800EF2D0[D_801A683C].mtx, &vec, &vec);
    D_801A7708.t[0] += vec.vx;
    D_801A7708.t[1] += vec.vy;
    D_801A7708.t[2] += vec.vz;
    D_801A781C = 0;
    return &D_801A6868;
}

static func_80191C34_prim *func_80190274(func_80191C34_arg0 *arg0, u32 *arg1, s32 arg2, func_80191C34_prim *arg3) {
    EffectEmitTexTri *tri;
    func_80191C34_prim *prim;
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

static func_80191C34_prim *func_80190780(func_80191C34_arg0 *arg0, u32 *arg1, s32 arg2, func_80191C34_prim *arg3) {
    EffectEmitTexQuad *quad;
    func_80190780_packet *prim;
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
    prim = (func_80190780_packet *)arg3;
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
    return (func_80191C34_prim *)prim;
}

static func_80191C34_prim *func_80190D84(func_80191C34_arg0 *arg0, u32 *arg1, s32 arg2, func_80191C34_prim *arg3) {
    EffectEmitGouraudTexTri *tri;
    func_80190D84_packet *prim;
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
    prim = (func_80190D84_packet *)arg3;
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
    return (func_80191C34_prim *)prim;
}

static func_80191C34_prim *func_80191414(func_80191C34_arg0 *arg0, u32 *arg1, s32 arg2, func_80191C34_prim *arg3) {
    EffectEmitGouraudTexQuad *quad;
    func_80191414_packet *prim;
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
    prim = (func_80191414_packet *)arg3;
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
    return (func_80191C34_prim *)prim;
}

static func_80191C34_prim *func_80191C34(func_80191C34_arg0 *arg0, u32 *arg1, s32 arg2, func_80191C34_prim *arg3) {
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
        arg3 = func_80190274(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk28++;
    }
    if (*arg0->unk28 != 0) {
        arg3 = func_80190780(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk28++;
    }
    arg0->unk28 += 2;
    if (*arg0->unk28 != 0) {
        arg3 = func_80190D84(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk28++;
    }
    if (*arg0->unk28 != 0) {
        arg3 = func_80191414(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk28++;
    }
    return arg3;
}

static void func_80191ECC(BattleEffectSlot *arg0, D_800F05F0_Entry *arg1, func_80191ECC_arg2 *arg2, u16 arg3) {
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
    arg0->unk08C = NULL;
    mesh->skeleton = (EffectSkeleton *)((u8 *)arg2 + arg2->unk4);
    mesh->parts = (u32 *)((u8 *)arg2 + arg2->unk8);
    mesh->unk008 = (u8 *)arg2 + arg2->unkC;
    arg1->unk2 = arg3;
    arg1->unk30 = (u8 *)arg2 + arg2->unk10;
}

static void func_80191F54(BattleEffectSlot *arg0, s16 arg1) {
    func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg1);
}

static void func_80191F84(BattleEffectSlot *arg0) {
    if (func_800BCA3C(&arg0->unk060, &arg0->unk060.unk00C) == 1 && !(arg0->flags & BATTLE_SLOT_FLAG_UNK01)) {
        func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg0->unk060.unk00C.unk0.b);
    }
}

static void func_80191FF8(BattleEffectSlot *arg0, MATRIX *arg1) {
    struct EffectAttachment *attach;
    func_80191FF8_work *work = func_800B3698(sizeof(func_80191FF8_work));

    attach = &arg0->unk060;
    CompMatrix(arg1, &arg0->mtx, &work->unk0);
    func_800BD1B4(attach, &work->unk0);
    work->unk20.unk04 = D_801A64A8;
    work->unk20.unk18 = 320;
    work->unk20.unk14 = 0;
    work->unk20.unk16 = 0;
    work->unk20.unk1A = 216;
    work->unk20.unk10 = D_800FA4FC;
    work->unk20.unk1C.word = arg0->unk028.word;
    *(s32 *)&work->unk20.unk28 = 0;
    work->unk20.unk24 = 0;
    work->unk20.unk20 = arg0->unk07C;
    D_800FA5F0 = func_800BB1B4(attach->mesh, &work->unk20, D_800FA5E8->ot, 4, D_800FA5F0);
    func_800BC420(attach);
    func_800B36B8(sizeof(func_80191FF8_work));
}

static void func_801920E8(BattleEffectSlot *arg0, s32 arg1, s32 arg2) {
    RECT rect;
    D_800F05F0_Entry *entry = (D_800F05F0_Entry *)arg0->unk084;
    func_801920E8_record *record;
    u8 *offsets;
    u8 *pair;
    s32 page;
    s32 x;
    s32 y;
    s32 i;

    offsets = entry->unk30;
    if (offsets != NULL && offsets[arg1] != 0) {
        record = (func_801920E8_record *)(offsets + offsets[arg1]);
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

static s32 func_801921F0(s16 **arg0) {
    s32 value;

    value = *(*arg0)++;
    if (value < 0) {
        value = D_801A7A86[-value];
    }
    return value;
}

void func_80192224(s16 **arg0, SVECTOR *arg1) {
    arg1->vx = *(*arg0)++ * D_801A7B8C;
    arg1->vy = *(*arg0)++;
    arg1->vz = *(*arg0)++;
}

s32 func_80192274(s32 arg0, s32 arg1) {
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

static s32 func_8019236C(func_8019236C_arg0 *arg0) {
    MATRIX m;
    VECTOR unused; // never used, but the stack frame only has the original's size with it
    func_8019236C_work *work;
    SVECTOR *other;
    VECTOR *delta;
    func_800C71D8_arg1 *points;
    s32 i;
    s32 count;
    s32 value;
    u16 command;

    work = func_800B3698(sizeof(func_8019236C_work));
    other = &work->unk8;
    delta = &work->unk10;
    points = &work->unk20;
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        if (arg0->unkC == 0) {
            D_801A7AA8.unk2 = D_801A7B18.unk2 = 0;
        }
        while (D_801A7AA8.unk2 == 0 || D_801A7B18.unk2 == 0) {
            command = *arg0->unk14++;
            if (command & FUNC_8019236C_FLAG_40) {
                D_801A7B84 = &D_801A7AA8;
                D_801A7B88 = &D_801A7B18;
            } else {
                D_801A7B84 = &D_801A7B18;
                D_801A7B88 = &D_801A7AA8;
            }
            D_801A7B84->unk0 = command & ~(FUNC_8019236C_FLAG_40 | FUNC_8019236C_FLAG_80);
            switch (D_801A7B84->unk0) {
            case 0:
                D_801A7B84->unk2 = func_801921F0(&arg0->unk14);
                break;
            case 1:
                func_80192224(&arg0->unk14, &D_801A7B84->unk10);
                break;
            case 2:
                D_801A7B84->unk2 = func_801921F0(&arg0->unk14);
                func_80192224(&arg0->unk14, &work->unk0);
                D_801A7B84->unk20.vx = (work->unk0.vx - D_801A7B84->unk10.vx) / D_801A7B84->unk2;
                D_801A7B84->unk20.vy = (work->unk0.vy - D_801A7B84->unk10.vy) / D_801A7B84->unk2;
                D_801A7B84->unk20.vz = (work->unk0.vz - D_801A7B84->unk10.vz) / D_801A7B84->unk2;
                break;
            case 3:
                D_801A7B84->unk2 = func_801921F0(&arg0->unk14);
                D_801A7B84->unk28 = *arg0->unk14++;
                D_801A7B84->unk8 = ONE / D_801A7B84->unk2;
                D_801A7B84->unk4 = 0;
                D_801A7B84->unk18.vx = D_801A7B84->unk10.vx;
                D_801A7B84->unk18.vy = D_801A7B84->unk10.vy;
                D_801A7B84->unk18.vz = D_801A7B84->unk10.vz;
                func_80192224(&arg0->unk14, &work->unk0);
                D_801A7B84->unk20.vx = work->unk0.vx - D_801A7B84->unk10.vx;
                D_801A7B84->unk20.vy = work->unk0.vy - D_801A7B84->unk10.vy;
                D_801A7B84->unk20.vz = work->unk0.vz - D_801A7B84->unk10.vz;
                break;
            case 4:
                D_801A7B84->unk2 = func_801921F0(&arg0->unk14);
                // The script word goes through i because the code doesn't match with another local.
                i = *arg0->unk14++;
                D_801A7B84->unk28 = i & 0xFFF0;
                D_801A7B84->unk2A = i & 0xF;
                D_801A7B84->unk8 = ONE / D_801A7B84->unk2;
                D_801A7B84->unk4 = 0;
                D_801A7B84->unk2C[0] = D_801A7B84->unk10;
                for (i = 1; i <= D_801A7B84->unk2A; i++) {
                    func_80192224(&arg0->unk14, &D_801A7B84->unk2C[i]);
                }
                break;
            case 5:
                work->unk0.vx = D_801A7B88->unk10.vx - D_801A7B84->unk10.vx;
                work->unk0.vy = D_801A7B88->unk10.vy - D_801A7B84->unk10.vy;
                work->unk0.vz = D_801A7B88->unk10.vz - D_801A7B84->unk10.vz;
                value = work->unk0.vx * work->unk0.vx + work->unk0.vy * work->unk0.vy + work->unk0.vz * work->unk0.vz;
                D_801A7B84->unk4 = SquareRoot0(value);
                D_801A7B84->unk18 = D_801A7B84->unk10;
                D_801A7B84->unk2 = func_801921F0(&arg0->unk14);
                func_80192224(&arg0->unk14, &work->unk0);
                D_801A7B84->unk20.vx = (work->unk0.vx - D_801A7B84->unk10.vx) / D_801A7B84->unk2;
                D_801A7B84->unk20.vy = (work->unk0.vy - D_801A7B84->unk10.vy) / D_801A7B84->unk2;
                D_801A7B84->unk20.vz = (work->unk0.vz - D_801A7B84->unk10.vz) / D_801A7B84->unk2;
                switch (D_801A7B88->unk0) {
                case 2:
                    other->vx = D_801A7B88->unk10.vx + D_801A7B88->unk20.vx * D_801A7B84->unk2;
                    other->vy = D_801A7B88->unk10.vy + D_801A7B88->unk20.vy * D_801A7B84->unk2;
                    other->vz = D_801A7B88->unk10.vz + D_801A7B88->unk20.vz * D_801A7B84->unk2;
                    break;
                case 3:
                    other->vx = D_801A7B88->unk18.vx + D_801A7B88->unk20.vx;
                    other->vy = D_801A7B88->unk18.vy + D_801A7B88->unk20.vy;
                    other->vz = D_801A7B88->unk18.vz + D_801A7B88->unk20.vz;
                    break;
                case 4:
                    *other = D_801A7B84->unk2C[D_801A7B84->unk2A];
                    break;
                default:
                    *other = D_801A7B88->unk10;
                    break;
                }
                work->unk0.vx -= other->vx;
                work->unk0.vy -= other->vy;
                work->unk0.vz -= other->vz;
                value = work->unk0.vx * work->unk0.vx + work->unk0.vy * work->unk0.vy + work->unk0.vz * work->unk0.vz;
                D_801A7B84->unk8 = (SquareRoot0(value) - D_801A7B84->unk4) / D_801A7B84->unk2;
                break;
            case 6:
                D_800FA500 = *arg0->unk14++;
                break;
            case 7:
                D_801A7B84->unk2 = func_801921F0(&arg0->unk14);
                D_801A7B84->unk4 = *arg0->unk14++ - D_800FA500;
                D_801A7B84->unk28 = D_800FA500;
                D_801A7B84->unk8 = D_801A7B84->unk2;
                break;
            case 8:
                D_800F02A0 = *arg0->unk14++ * D_801A7B8C;
                break;
            case 9:
                D_801A7B84->unk2 = func_801921F0(&arg0->unk14);
                D_801A7B84->unk4 = *arg0->unk14++ * D_801A7B8C - D_800F02A0;
                D_801A7B84->unk28 = D_800F02A0;
                D_801A7B84->unk8 = D_801A7B84->unk2;
                break;
            case 10:
                D_801A7B84->unk10 = (command & FUNC_8019236C_FLAG_40) ? D_800E3D70 : D_800E3D78;
                TransposeMatrix(arg0->unk18, &m);
                D_801A7B84->unk10.vx -= arg0->unk18->t[0];
                D_801A7B84->unk10.vy -= arg0->unk18->t[1];
                D_801A7B84->unk10.vz -= arg0->unk18->t[2];
                ApplyMatrixSV(&m, &D_801A7B84->unk10, &D_801A7B84->unk10);
                break;
            default:
                func_800B36B8(sizeof(func_8019236C_work));
                return 2;
            }
        }
        D_801A7B84 = &D_801A7AA8;
        D_801A7B88 = &D_801A7B18;
        for (i = 0; i < 2; i++) {
            switch (D_801A7B84->unk0) {
            case 0:
            case 1:
                break;
            case 2:
                D_801A7B84->unk10.vx += D_801A7B84->unk20.vx;
                D_801A7B84->unk10.vy += D_801A7B84->unk20.vy;
                D_801A7B84->unk10.vz += D_801A7B84->unk20.vz;
                break;
            case 3:
                D_801A7B84->unk4 += D_801A7B84->unk8;
                value = func_80192274(D_801A7B84->unk4, D_801A7B84->unk28);
                D_801A7B84->unk10.vx = D_801A7B84->unk18.vx + (D_801A7B84->unk20.vx * value >> 12);
                D_801A7B84->unk10.vy = D_801A7B84->unk18.vy + (D_801A7B84->unk20.vy * value >> 12);
                D_801A7B84->unk10.vz = D_801A7B84->unk18.vz + (D_801A7B84->unk20.vz * value >> 12);
                break;
            case 4:
                D_801A7B84->unk4 += D_801A7B84->unk8;
                value = func_80192274(D_801A7B84->unk4, D_801A7B84->unk28);
                count = D_801A7B84->unk2A + 1;
                func_800C7134(count, D_801A7B84->unk2C, points->unk0);
                func_800C71D8(count, points, &D_801A7B84->unk10, value);
                break;
            case 5:
                D_801A7B84->unk18.vx += D_801A7B84->unk20.vx;
                D_801A7B84->unk18.vy += D_801A7B84->unk20.vy;
                D_801A7B84->unk18.vz += D_801A7B84->unk20.vz;
                D_801A7B84->unk4 += D_801A7B84->unk8;
                delta->vx = D_801A7B88->unk10.vx - D_801A7B84->unk18.vx;
                delta->vy = D_801A7B88->unk10.vy - D_801A7B84->unk18.vy;
                delta->vz = D_801A7B88->unk10.vz - D_801A7B84->unk18.vz;
                VectorNormalS(delta, &work->unk0);
                D_801A7B84->unk10.vx = D_801A7B88->unk10.vx - (work->unk0.vx * D_801A7B84->unk4 >> 12);
                D_801A7B84->unk10.vy = D_801A7B88->unk10.vy - (work->unk0.vy * D_801A7B84->unk4 >> 12);
                D_801A7B84->unk10.vz = D_801A7B88->unk10.vz - (work->unk0.vz * D_801A7B84->unk4 >> 12);
                break;
            case 7:
                count = D_801A7B84->unk4 * (D_801A7B84->unk8 - D_801A7B84->unk2 + 1) / D_801A7B84->unk8;
                D_800FA500 = D_801A7B84->unk28 + count;
                break;
            case 9:
                count = D_801A7B84->unk4 * (D_801A7B84->unk8 - D_801A7B84->unk2 + 1) / D_801A7B84->unk8;
                D_800F02A0 = D_801A7B84->unk28 + count;
                break;
            }
            D_801A7B84->unk2--;
            D_801A7B84 = &D_801A7B18;
            D_801A7B88 = &D_801A7AA8;
        }
    }
    D_801A7B90 = D_800E3D70;
    D_801A7B98 = D_800E3D78;
    ApplyMatrixSV(arg0->unk18, &D_801A7AA8.unk10, &work->unk0);
    work->unk0.vx += arg0->unk18->t[0];
    work->unk0.vy += arg0->unk18->t[1];
    work->unk0.vz += arg0->unk18->t[2];
    ApplyMatrixSV(arg0->unk18, &D_801A7B18.unk10, other);
    other->vx += arg0->unk18->t[0];
    other->vy += arg0->unk18->t[1];
    other->vz += arg0->unk18->t[2];
    D_800E3D70 = work->unk0;
    D_800E3D78 = *other;
    func_800B36B8(sizeof(func_8019236C_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        // Returning here as well keeps the instructions the same as the original's.
        return 0;
    }
    return 0;
}

void func_8019324C(s16 *arg0, MATRIX *arg1, BattleEffectSlot *arg2) {
    func_8019236C_arg0 *task;

    task = func_800B2A84(&D_801A7688, func_8019236C);
    task->unkC = 0;
    task->unkE = 0;
    task->unk14 = arg0;
    task->unk18 = arg1;
    task->unk1C = arg2;
    D_801A7B8C = 1;
}

#ifdef NON_MATCHING
s32 func_801932BC(func_8019599C_arg0 *arg0, u32 *arg1, s32 arg2, s32 arg3) {
    s32 *verts;
    func_801932BC_face *face;
    s32 i;
    func_801932BC_packet *packet;
    s32 count;
    s32 clip;

    count = *arg0->unk20;
    face = (func_801932BC_face *)++arg0->unk20;
    verts = arg0->unk04;
    // arg3 holds the packet's address as an integer, as the callers pass it.
    packet = (func_801932BC_packet *)arg3;
    for (i = 0; i < count; i++, face++) {
        // Each index counts words, and an SVECTOR starts there.
        arg0->unk34[0] = *(SVECTOR *)&verts[face->unk4];
        arg0->unk34[0].vx -= arg0->unk58.vx;
        arg0->unk34[0].vy -= arg0->unk58.vy;
        arg0->unk34[0].vz -= arg0->unk58.vz;
        arg0->unk34[1] = *(SVECTOR *)&verts[face->unk6];
        arg0->unk34[1].vx -= arg0->unk58.vx;
        arg0->unk34[1].vy -= arg0->unk58.vy;
        arg0->unk34[1].vz -= arg0->unk58.vz;
        arg0->unk34[2] = *(SVECTOR *)&verts[face->unk8];
        arg0->unk34[2].vx -= arg0->unk58.vx;
        arg0->unk34[2].vy -= arg0->unk58.vy;
        arg0->unk34[2].vz -= arg0->unk58.vz;
        gte_ldv3(&arg0->unk34[0], &arg0->unk34[1], &arg0->unk34[2]);
        gte_rtpt();
        setlen(packet, 4);
        packet->unk4 = face->unk0;
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK01) {
            packet->unk4 |= FUNC_801932BC_FLAG_2000000;
        }
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK04) {
            packet->unk4 &= ~FUNC_801932BC_FLAG_2000000;
        }
        gte_stflg(&arg0->unk30);
        if (arg0->unk30 & (FUNC_801932BC_GTE_FLAG_20000 | FUNC_801932BC_GTE_FLAG_40000)) {
            continue;
        }
        gte_nclip();
        clip = 0;
        gte_stopz(&arg0->unk24);
        if (arg0->unk24 == 0) {
            continue;
        }
        if (arg0->unk24 < 0 && !(arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK10)) {
            continue;
        }
        gte_stsxy3(&packet->unk8, &packet->unkC, &packet->unk10);
        gte_avsz3();
        if (packet->unk8 > FUNC_801932BC_SCREEN_WIDTH) {
            clip = FUNC_801932BC_FLAG_1;
        }
        if (packet->unkC > FUNC_801932BC_SCREEN_WIDTH) {
            clip |= FUNC_801932BC_FLAG_2;
        }
        if (packet->unk10 > FUNC_801932BC_SCREEN_WIDTH) {
            clip |= FUNC_801932BC_FLAG_4;
        }
        if (packet->unkA > FUNC_801932BC_SCREEN_HEIGHT) {
            clip |= FUNC_801932BC_FLAG_10;
        }
        if (packet->unkE > FUNC_801932BC_SCREEN_HEIGHT) {
            clip |= FUNC_801932BC_FLAG_20;
        }
        if (packet->unk12 > FUNC_801932BC_SCREEN_HEIGHT) {
            clip |= FUNC_801932BC_FLAG_40;
        }
        if ((clip & (FUNC_801932BC_FLAG_1 | FUNC_801932BC_FLAG_2 | FUNC_801932BC_FLAG_4)) ==
                (FUNC_801932BC_FLAG_1 | FUNC_801932BC_FLAG_2 | FUNC_801932BC_FLAG_4) ||
            (clip & (FUNC_801932BC_FLAG_10 | FUNC_801932BC_FLAG_20 | FUNC_801932BC_FLAG_40)) ==
                (FUNC_801932BC_FLAG_10 | FUNC_801932BC_FLAG_20 | FUNC_801932BC_FLAG_40)) {
            continue;
        }
        gte_stotz(&arg0->unk2C);
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK40) {
            gte_ldrgb(&packet->unk4);
            gte_lddp(arg0->depth);
            gte_dpcs();
            gte_strgb(&packet->unk4);
        }
        addPrim(&arg1[arg0->unk2C >> arg2], packet);
        packet++;
    }
    arg0->unk20 = (s32 *)face;
    return (s32)packet;
}
#else
INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_801932BC);
#endif

static s32 func_801936BC(func_8019599C_arg0 *arg0, u32 *arg1, s32 arg2, s32 arg3) {
    func_801936BC_rec *rec;
    func_801936BC_packet *packet;
    s32 *verts;
    s32 count;
    s32 i;
    s32 clip;

    count = *arg0->unk20;
    rec = (func_801936BC_rec *)++arg0->unk20;
    verts = arg0->unk04;
    // arg3 holds the packet's address as an integer, as the callers pass it.
    packet = (func_801936BC_packet *)arg3;
    for (i = 0; i < count; i++, rec++) {
        // Each index counts words, and an SVECTOR starts there.
        arg0->unk34[0] = *(SVECTOR *)&verts[rec->unk4];
        arg0->unk34[0].vx -= arg0->unk58.vx;
        arg0->unk34[0].vy -= arg0->unk58.vy;
        arg0->unk34[0].vz -= arg0->unk58.vz;
        arg0->unk34[1] = *(SVECTOR *)&verts[rec->unk6];
        arg0->unk34[1].vx -= arg0->unk58.vx;
        arg0->unk34[1].vy -= arg0->unk58.vy;
        arg0->unk34[1].vz -= arg0->unk58.vz;
        arg0->unk34[2] = *(SVECTOR *)&verts[rec->unk8];
        arg0->unk34[2].vx -= arg0->unk58.vx;
        arg0->unk34[2].vy -= arg0->unk58.vy;
        arg0->unk34[2].vz -= arg0->unk58.vz;
        arg0->unk34[3] = *(SVECTOR *)&verts[rec->unkA];
        arg0->unk34[3].vx -= arg0->unk58.vx;
        arg0->unk34[3].vy -= arg0->unk58.vy;
        arg0->unk34[3].vz -= arg0->unk58.vz;
        gte_ldv3(&arg0->unk34[0], &arg0->unk34[1], &arg0->unk34[2]);
        gte_rtpt();
        setlen(packet, 5);
        packet->unk4 = rec->unk0;
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK01) {
            packet->unk4 |= FUNC_801932BC_FLAG_2000000;
        }
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK04) {
            packet->unk4 &= ~FUNC_801932BC_FLAG_2000000;
        }
        gte_stflg(&arg0->unk30);
        if (arg0->unk30 & (FUNC_801932BC_GTE_FLAG_20000 | FUNC_801932BC_GTE_FLAG_40000)) {
            continue;
        }
        gte_nclip();
        clip = 0;
        gte_stopz(&arg0->unk24);
        if (arg0->unk24 == 0) {
            continue;
        }
        if (arg0->unk24 < 0 && !(arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK10)) {
            continue;
        }
        gte_stsxy3(&packet->unk8, &packet->unkC, &packet->unk10);
        gte_ldv0(&arg0->unk34[3]);
        gte_rtps();
        if (packet->unk8 > FUNC_801932BC_SCREEN_WIDTH) {
            clip = FUNC_801932BC_FLAG_1;
        }
        if (packet->unkC > FUNC_801932BC_SCREEN_WIDTH) {
            clip |= FUNC_801932BC_FLAG_2;
        }
        if (packet->unk10 > FUNC_801932BC_SCREEN_WIDTH) {
            clip |= FUNC_801932BC_FLAG_4;
        }
        if (packet->unkA > FUNC_801932BC_SCREEN_HEIGHT) {
            clip |= FUNC_801932BC_FLAG_10;
        }
        if (packet->unkE > FUNC_801932BC_SCREEN_HEIGHT) {
            clip |= FUNC_801932BC_FLAG_20;
        }
        if (packet->unk12 > FUNC_801932BC_SCREEN_HEIGHT) {
            clip |= FUNC_801932BC_FLAG_40;
        }
        gte_stsxy(&packet->unk14);
        gte_avsz4();
        if (packet->unk14 > FUNC_801932BC_SCREEN_WIDTH) {
            clip |= FUNC_801932BC_FLAG_8;
        }
        if (packet->unk16 > FUNC_801932BC_SCREEN_HEIGHT) {
            clip |= FUNC_801932BC_FLAG_80;
        }
        if ((clip & (FUNC_801932BC_FLAG_1 | FUNC_801932BC_FLAG_2 | FUNC_801932BC_FLAG_4 | FUNC_801932BC_FLAG_8)) ==
                (FUNC_801932BC_FLAG_1 | FUNC_801932BC_FLAG_2 | FUNC_801932BC_FLAG_4 | FUNC_801932BC_FLAG_8) ||
            (clip & (FUNC_801932BC_FLAG_10 | FUNC_801932BC_FLAG_20 | FUNC_801932BC_FLAG_40 | FUNC_801932BC_FLAG_80)) ==
                (FUNC_801932BC_FLAG_10 | FUNC_801932BC_FLAG_20 | FUNC_801932BC_FLAG_40 | FUNC_801932BC_FLAG_80)) {
            continue;
        }
        gte_stotz(&arg0->unk2C);
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK40) {
            gte_ldrgb(&packet->unk4);
            gte_lddp(arg0->depth);
            gte_dpcs();
            gte_strgb(&packet->unk4);
        }
        addPrim(&arg1[arg0->unk2C >> arg2], packet);
        packet++;
    }
    arg0->unk20 = (s32 *)rec;
    return (s32)packet;
}

#ifdef NON_MATCHING
s32 func_80193B70(func_8019599C_arg0 *arg0, u32 *arg1, s32 arg2, s32 arg3) {
    func_80193B70_rec *rec;
    func_80193B70_packet *p;
    s32 count;
    s32 i;
    s32 clip;
    u32 color;
    s32 *verts;
    s32 *data;

    data = arg0->unk20;
    count = *data;
    verts = arg0->unk04;
    arg0->unk20 = data + 1;
    rec = (func_80193B70_rec *)(data + 1);
    // arg3 holds the packet's address as an integer, as the callers pass it.
    p = (func_80193B70_packet *)arg3;
    for (i = 0; i < count; i++, rec++) {
        // Each index counts words, and an SVECTOR starts there.
        arg0->unk34[0] = *(SVECTOR *)&verts[rec->unk4];
        arg0->unk34[0].vx -= arg0->unk58.vx;
        arg0->unk34[0].vy -= arg0->unk58.vy;
        arg0->unk34[0].vz -= arg0->unk58.vz;
        arg0->unk34[1] = *(SVECTOR *)&verts[rec->unk6];
        arg0->unk34[1].vx -= arg0->unk58.vx;
        arg0->unk34[1].vy -= arg0->unk58.vy;
        arg0->unk34[1].vz -= arg0->unk58.vz;
        arg0->unk34[2] = *(SVECTOR *)&verts[rec->unk8.half[0]];
        arg0->unk34[2].vx -= arg0->unk58.vx;
        arg0->unk34[2].vy -= arg0->unk58.vy;
        arg0->unk34[2].vz -= arg0->unk58.vz;
        gte_ldv3(&arg0->unk34[0], &arg0->unk34[1], &arg0->unk34[2]);
        gte_rtpt();
        setlen(p, 7);
        color = rec->unk0;
        p->unk4 = color;
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK01) {
            p->unk4 = color | FUNC_801932BC_FLAG_2000000;
        }
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK04) {
            p->unk4 &= ~FUNC_801932BC_FLAG_2000000;
        }
        p->unkC.word = rec->unkC + arg0->unk18;
        p->unk14.word = rec->unk10 + arg0->unk18;
        p->unk1C = (rec->unk8.word >> 16) + arg0->unk18;
        gte_stflg(&arg0->unk30);
        if (!(arg0->unk30 & (FUNC_801932BC_GTE_FLAG_20000 | FUNC_801932BC_GTE_FLAG_40000))) {
            gte_nclip();
            if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK400) {
                p->unk14.half[1] += arg0->unk10;
            } else if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK100) {
                p->unk14.half[1] = arg0->unk10;
            }
            if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK800) {
                p->unkC.half[1] += arg0->cmd;
            } else if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK200) {
                p->unkC.half[1] = arg0->cmd;
            }
            clip = 0;
            gte_stopz(&arg0->unk24);
            if (arg0->unk24 != 0 && (arg0->unk24 >= 0 || (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK10))) {
                gte_stsxy3(&p->unk8, &p->unk10, &p->unk18);
                gte_avsz3();
                if (p->unk8 > FUNC_801932BC_SCREEN_WIDTH) {
                    clip = FUNC_801932BC_FLAG_1;
                }
                if (p->unk10 > FUNC_801932BC_SCREEN_WIDTH) {
                    clip |= FUNC_801932BC_FLAG_2;
                }
                if (p->unk18 > FUNC_801932BC_SCREEN_WIDTH) {
                    clip |= FUNC_801932BC_FLAG_4;
                }
                if (p->unkA > FUNC_801932BC_SCREEN_HEIGHT) {
                    clip |= FUNC_801932BC_FLAG_10;
                }
                if (p->unk12 > FUNC_801932BC_SCREEN_HEIGHT) {
                    clip |= FUNC_801932BC_FLAG_20;
                }
                if (p->unk1A > FUNC_801932BC_SCREEN_HEIGHT) {
                    clip |= FUNC_801932BC_FLAG_40;
                }
                if ((clip & (FUNC_801932BC_FLAG_1 | FUNC_801932BC_FLAG_2 | FUNC_801932BC_FLAG_4)) !=
                        (FUNC_801932BC_FLAG_1 | FUNC_801932BC_FLAG_2 | FUNC_801932BC_FLAG_4) &&
                    (clip & (FUNC_801932BC_FLAG_10 | FUNC_801932BC_FLAG_20 | FUNC_801932BC_FLAG_40)) !=
                        (FUNC_801932BC_FLAG_10 | FUNC_801932BC_FLAG_20 | FUNC_801932BC_FLAG_40)) {
                    gte_stotz(&arg0->unk2C);
                    if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK40) {
                        gte_ldrgb(&p->unk4);
                        gte_lddp(arg0->depth);
                        gte_dpcs();
                        gte_strgb(&p->unk4);
                    }
                    addPrim(&arg1[arg0->unk2C >> arg2], p);
                    p++;
                }
            }
        }
    }
    arg0->unk20 = (s32 *)rec;
    return (s32)p;
}
#else
INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80193B70);
#endif

static s32 func_80194024(func_8019599C_arg0 *arg0, u32 *arg1, s32 arg2, s32 arg3) {
    func_80194024_rec *rec;
    func_80194024_packet *p;
    s32 count;
    s32 i;
    s32 clip;
    u32 color;
    u32 uv;
    s32 *verts;
    s32 *data;

    data = arg0->unk20;
    count = *data;
    verts = arg0->unk04;
    arg0->unk20 = data + 1;
    rec = (func_80194024_rec *)(data + 1);
    // arg3 holds the packet's address as an integer, as the callers pass it.
    p = (func_80194024_packet *)arg3;
    for (i = 0; i < count; i++, rec++) {
        // Each index counts words, and an SVECTOR starts there.
        arg0->unk34[0] = *(SVECTOR *)&verts[rec->unk4];
        arg0->unk34[0].vx -= arg0->unk58.vx;
        arg0->unk34[0].vy -= arg0->unk58.vy;
        arg0->unk34[0].vz -= arg0->unk58.vz;
        arg0->unk34[1] = *(SVECTOR *)&verts[rec->unk6];
        arg0->unk34[1].vx -= arg0->unk58.vx;
        arg0->unk34[1].vy -= arg0->unk58.vy;
        arg0->unk34[1].vz -= arg0->unk58.vz;
        arg0->unk34[2] = *(SVECTOR *)&verts[rec->unk8];
        arg0->unk34[2].vx -= arg0->unk58.vx;
        arg0->unk34[2].vy -= arg0->unk58.vy;
        arg0->unk34[2].vz -= arg0->unk58.vz;
        arg0->unk34[3] = *(SVECTOR *)&verts[rec->unkA];
        arg0->unk34[3].vx -= arg0->unk58.vx;
        arg0->unk34[3].vy -= arg0->unk58.vy;
        arg0->unk34[3].vz -= arg0->unk58.vz;
        gte_ldv3(&arg0->unk34[0], &arg0->unk34[1], &arg0->unk34[2]);
        gte_rtpt();
        setlen(p, 9);
        color = rec->unk0;
        p->unk4 = color;
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK01) {
            p->unk4 = color | FUNC_801932BC_FLAG_2000000;
        }
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK04) {
            p->unk4 &= ~FUNC_801932BC_FLAG_2000000;
        }
        p->unkC.word = rec->unkC + arg0->unk18;
        p->unk14.word = rec->unk10 + arg0->unk18;
        uv = rec->unk14 + (arg0->unk18 + (arg0->unk18 << 16));
        p->unk1C = uv;
        p->unk24 = uv >> 16;
        gte_stflg(&arg0->unk30);
        if (!(arg0->unk30 & (FUNC_801932BC_GTE_FLAG_20000 | FUNC_801932BC_GTE_FLAG_40000))) {
            gte_nclip();
            if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK400) {
                p->unk14.half[1] += arg0->unk10;
            } else if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK100) {
                p->unk14.half[1] = arg0->unk10;
            }
            if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK800) {
                p->unkC.half[1] += arg0->cmd;
            } else if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK200) {
                p->unkC.half[1] = arg0->cmd;
            }
            clip = 0;
            gte_stopz(&arg0->unk24);
            if (arg0->unk24 != 0 && (arg0->unk24 >= 0 || (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK10))) {
                gte_stsxy3(&p->unk8, &p->unk10, &p->unk18);
                gte_ldv0(&arg0->unk34[3]);
                gte_rtps();
                if (p->unk8 > FUNC_801932BC_SCREEN_WIDTH) {
                    clip = FUNC_801932BC_FLAG_1;
                }
                if (p->unk10 > FUNC_801932BC_SCREEN_WIDTH) {
                    clip |= FUNC_801932BC_FLAG_2;
                }
                if (p->unk18 > FUNC_801932BC_SCREEN_WIDTH) {
                    clip |= FUNC_801932BC_FLAG_4;
                }
                if (p->unkA > FUNC_801932BC_SCREEN_HEIGHT) {
                    clip |= FUNC_801932BC_FLAG_10;
                }
                if (p->unk12 > FUNC_801932BC_SCREEN_HEIGHT) {
                    clip |= FUNC_801932BC_FLAG_20;
                }
                if (p->unk1A > FUNC_801932BC_SCREEN_HEIGHT) {
                    clip |= FUNC_801932BC_FLAG_40;
                }
                gte_stsxy(&p->unk20);
                gte_avsz4();
                if (p->unk20 > FUNC_801932BC_SCREEN_WIDTH) {
                    clip |= FUNC_801932BC_FLAG_8;
                }
                if (p->unk22 > FUNC_801932BC_SCREEN_HEIGHT) {
                    clip |= FUNC_801932BC_FLAG_80;
                }
                if ((clip & (FUNC_801932BC_FLAG_1 | FUNC_801932BC_FLAG_2 | FUNC_801932BC_FLAG_4 | FUNC_801932BC_FLAG_8)) !=
                        (FUNC_801932BC_FLAG_1 | FUNC_801932BC_FLAG_2 | FUNC_801932BC_FLAG_4 | FUNC_801932BC_FLAG_8) &&
                    (clip & (FUNC_801932BC_FLAG_10 | FUNC_801932BC_FLAG_20 | FUNC_801932BC_FLAG_40 | FUNC_801932BC_FLAG_80)) !=
                        (FUNC_801932BC_FLAG_10 | FUNC_801932BC_FLAG_20 | FUNC_801932BC_FLAG_40 | FUNC_801932BC_FLAG_80)) {
                    gte_stotz(&arg0->unk2C);
                    if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK40) {
                        gte_ldrgb(&p->unk4);
                        gte_lddp(arg0->depth);
                        gte_dpcs();
                        gte_strgb(&p->unk4);
                    }
                    addPrim(&arg1[arg0->unk2C >> arg2], p);
                    p++;
                }
            }
        }
    }
    arg0->unk20 = (s32 *)rec;
    return (s32)p;
}

#ifdef NON_MATCHING
s32 func_80194590(func_8019599C_arg0 *arg0, u32 *arg1, s32 arg2, s32 arg3) {
    func_80194590_rec *rec;
    func_80194590_packet *p;
    s32 count;
    s32 i;
    s32 clip;
    u32 color;
    s32 *verts;
    s32 *data;

    data = arg0->unk20;
    count = *data;
    verts = arg0->unk04;
    arg0->unk20 = data + 1;
    rec = (func_80194590_rec *)(data + 1);
    // arg3 holds the packet's address as an integer, as the callers pass it.
    p = (func_80194590_packet *)arg3;
    for (i = 0; i < count; i++, rec++) {
        // The do/while wrapper weighs verts higher in register allocation, which the match needs.
        // Each index counts words, and an SVECTOR starts there.
        arg0->unk34[0] = *(SVECTOR *)&verts[rec->unk4];
        arg0->unk34[0].vx -= arg0->unk58.vx;
        arg0->unk34[0].vy -= arg0->unk58.vy;
        arg0->unk34[0].vz -= arg0->unk58.vz;
        arg0->unk34[1] = *(SVECTOR *)&verts[rec->unk6];
        arg0->unk34[1].vx -= arg0->unk58.vx;
        arg0->unk34[1].vy -= arg0->unk58.vy;
        arg0->unk34[1].vz -= arg0->unk58.vz;
        arg0->unk34[2] = *(SVECTOR *)&verts[rec->unk8];
        arg0->unk34[2].vx -= arg0->unk58.vx;
        arg0->unk34[2].vy -= arg0->unk58.vy;
        arg0->unk34[2].vz -= arg0->unk58.vz;
        gte_ldv3(&arg0->unk34[0], &arg0->unk34[1], &arg0->unk34[2]);
        gte_rtpt();
        setlen(p, 6);
        color = rec->unk0;
        p->unk4 = color;
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK02) {
            p->unk4 = color | FUNC_801932BC_FLAG_2000000;
        }
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK08) {
            p->unk4 &= ~FUNC_801932BC_FLAG_2000000;
        }
        gte_stflg(&arg0->unk30);
        if (!(arg0->unk30 & (FUNC_801932BC_GTE_FLAG_20000 | FUNC_801932BC_GTE_FLAG_40000))) {
            gte_nclip();
            clip = 0;
            gte_stopz(&arg0->unk24);
            if (arg0->unk24 != 0 && (arg0->unk24 >= 0 || (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK20))) {
                gte_stsxy3(&p->x0, &p->x1, &p->x2);
                gte_avsz3();
                if ((u16)p->x0 > FUNC_801932BC_SCREEN_WIDTH) {
                    clip = FUNC_801932BC_FLAG_1;
                }
                if ((u16)p->x1 > FUNC_801932BC_SCREEN_WIDTH) {
                    clip |= FUNC_801932BC_FLAG_2;
                }
                if ((u16)p->x2 > FUNC_801932BC_SCREEN_WIDTH) {
                    clip |= FUNC_801932BC_FLAG_4;
                }
                if ((u16)p->y0 > FUNC_801932BC_SCREEN_HEIGHT) {
                    clip |= FUNC_801932BC_FLAG_10;
                }
                if ((u16)p->y1 > FUNC_801932BC_SCREEN_HEIGHT) {
                    clip |= FUNC_801932BC_FLAG_20;
                }
                if ((u16)p->y2 > FUNC_801932BC_SCREEN_HEIGHT) {
                    clip |= FUNC_801932BC_FLAG_40;
                }
                if ((clip & (FUNC_801932BC_FLAG_1 | FUNC_801932BC_FLAG_2 | FUNC_801932BC_FLAG_4)) !=
                        (FUNC_801932BC_FLAG_1 | FUNC_801932BC_FLAG_2 | FUNC_801932BC_FLAG_4) &&
                    (clip & (FUNC_801932BC_FLAG_10 | FUNC_801932BC_FLAG_20 | FUNC_801932BC_FLAG_40)) !=
                        (FUNC_801932BC_FLAG_10 | FUNC_801932BC_FLAG_20 | FUNC_801932BC_FLAG_40)) {
                    gte_stotz(&arg0->unk2C);
                    if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK80) {
                        gte_ldrgb3(&rec->unkC, &rec->unk10, &p->unk4);
                        gte_lddp(arg0->depth);
                        gte_dpct();
                        gte_strgb3(&p->unkC, &p->unk14, &p->unk4);
                    } else {
                        p->unkC = rec->unkC;
                        p->unk14 = rec->unk10;
                    }
                    addPrim(&arg1[arg0->unk2C >> arg2], p);
                    p++;
                }
            }
        }
    }
    arg0->unk20 = (s32 *)rec;
    return (s32)p;
}
#else
INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80194590);
#endif

static s32 func_801949CC(func_8019599C_arg0 *arg0, u32 *arg1, s32 arg2, s32 arg3) {
    func_801949CC_rec *rec;
    func_801949CC_packet *p;
    s32 count;
    s32 i;
    s32 clip;
    u32 color;
    s32 *verts;
    s32 *data;

    data = arg0->unk20;
    count = *data;
    verts = arg0->unk04;
    arg0->unk20 = data + 1;
    rec = (func_801949CC_rec *)(data + 1);
    // arg3 holds the packet's address as an integer, as the callers pass it.
    p = (func_801949CC_packet *)arg3;
    for (i = 0; i < count; i++, rec++) {
        // Each index counts words, and an SVECTOR starts there.
        arg0->unk34[0] = *(SVECTOR *)&verts[rec->unk4];
        arg0->unk34[0].vx -= arg0->unk58.vx;
        arg0->unk34[0].vy -= arg0->unk58.vy;
        arg0->unk34[0].vz -= arg0->unk58.vz;
        arg0->unk34[1] = *(SVECTOR *)&verts[rec->unk6];
        arg0->unk34[1].vx -= arg0->unk58.vx;
        arg0->unk34[1].vy -= arg0->unk58.vy;
        arg0->unk34[1].vz -= arg0->unk58.vz;
        arg0->unk34[2] = *(SVECTOR *)&verts[rec->unk8];
        arg0->unk34[2].vx -= arg0->unk58.vx;
        arg0->unk34[2].vy -= arg0->unk58.vy;
        arg0->unk34[2].vz -= arg0->unk58.vz;
        arg0->unk34[3] = *(SVECTOR *)&verts[rec->unkA];
        arg0->unk34[3].vx -= arg0->unk58.vx;
        arg0->unk34[3].vy -= arg0->unk58.vy;
        arg0->unk34[3].vz -= arg0->unk58.vz;
        gte_ldv3(&arg0->unk34[0], &arg0->unk34[1], &arg0->unk34[2]);
        gte_rtpt();
        setlen(p, 8);
        color = rec->unk0;
        p->unk4 = color;
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK02) {
            p->unk4 = color | FUNC_801932BC_FLAG_2000000;
        }
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK08) {
            p->unk4 &= ~FUNC_801932BC_FLAG_2000000;
        }
        gte_stflg(&arg0->unk30);
        if (!(arg0->unk30 & (FUNC_801932BC_GTE_FLAG_20000 | FUNC_801932BC_GTE_FLAG_40000))) {
            gte_nclip();
            clip = 0;
            gte_stopz(&arg0->unk24);
            if (arg0->unk24 != 0 && (arg0->unk24 >= 0 || (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK20))) {
                gte_stsxy3(&p->x0, &p->x1, &p->x2);
                gte_ldv0(&arg0->unk34[3]);
                gte_rtps();
                if ((u16)p->x0 > FUNC_801932BC_SCREEN_WIDTH) {
                    clip = FUNC_801932BC_FLAG_1;
                }
                if ((u16)p->x1 > FUNC_801932BC_SCREEN_WIDTH) {
                    clip |= FUNC_801932BC_FLAG_2;
                }
                if ((u16)p->x2 > FUNC_801932BC_SCREEN_WIDTH) {
                    clip |= FUNC_801932BC_FLAG_4;
                }
                if ((u16)p->y0 > FUNC_801932BC_SCREEN_HEIGHT) {
                    clip |= FUNC_801932BC_FLAG_10;
                }
                if ((u16)p->y1 > FUNC_801932BC_SCREEN_HEIGHT) {
                    clip |= FUNC_801932BC_FLAG_20;
                }
                if ((u16)p->y2 > FUNC_801932BC_SCREEN_HEIGHT) {
                    clip |= FUNC_801932BC_FLAG_40;
                }
                gte_stsxy(&p->x3);
                gte_avsz4();
                if ((u16)p->x3 > FUNC_801932BC_SCREEN_WIDTH) {
                    clip |= FUNC_801932BC_FLAG_8;
                }
                if ((u16)p->y3 > FUNC_801932BC_SCREEN_HEIGHT) {
                    clip |= FUNC_801932BC_FLAG_80;
                }
                if ((clip & (FUNC_801932BC_FLAG_1 | FUNC_801932BC_FLAG_2 | FUNC_801932BC_FLAG_4 | FUNC_801932BC_FLAG_8)) !=
                        (FUNC_801932BC_FLAG_1 | FUNC_801932BC_FLAG_2 | FUNC_801932BC_FLAG_4 | FUNC_801932BC_FLAG_8) &&
                    (clip & (FUNC_801932BC_FLAG_10 | FUNC_801932BC_FLAG_20 | FUNC_801932BC_FLAG_40 | FUNC_801932BC_FLAG_80)) !=
                        (FUNC_801932BC_FLAG_10 | FUNC_801932BC_FLAG_20 | FUNC_801932BC_FLAG_40 | FUNC_801932BC_FLAG_80)) {
                    gte_stotz(&arg0->unk2C);
                    if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK80) {
                        gte_ldrgb3(&rec->unkC, &rec->unk10, &rec->unk14);
                        gte_lddp(arg0->depth);
                        gte_dpct();
                        gte_strgb3(&p->unkC, &p->unk14, &p->unk1C);
                        gte_ldrgb(&p->unk4);
                        gte_dpcs();
                        gte_strgb(&p->unk4);
                    } else {
                        p->unkC = rec->unkC;
                        p->unk14 = rec->unk10;
                        p->unk1C = rec->unk14;
                    }
                    addPrim(&arg1[arg0->unk2C >> arg2], p);
                    p++;
                }
            }
        }
    }
    arg0->unk20 = (s32 *)rec;
    return (s32)p;
}

#ifdef NON_MATCHING
s32 func_80194EE4(func_8019599C_arg0 *arg0, u32 *arg1, s32 arg2, s32 arg3) {
    func_80194EE4_rec *rec;
    func_80194EE4_packet *p;
    s32 count;
    s32 i;
    s32 clip;
    u32 color;
    s32 *verts;
    s32 *data;

    data = arg0->unk20;
    count = *data;
    verts = arg0->unk04;
    arg0->unk20 = data + 1;
    rec = (func_80194EE4_rec *)(data + 1);
    // arg3 holds the packet's address as an integer, as the callers pass it.
    p = (func_80194EE4_packet *)arg3;
    for (i = 0; i < count; i++, rec++) {
        // Each index counts words, and an SVECTOR starts there.
        arg0->unk34[0] = *(SVECTOR *)&verts[rec->unk4];
        arg0->unk34[0].vx -= arg0->unk58.vx;
        arg0->unk34[0].vy -= arg0->unk58.vy;
        arg0->unk34[0].vz -= arg0->unk58.vz;
        arg0->unk34[1] = *(SVECTOR *)&verts[rec->unk6];
        arg0->unk34[1].vx -= arg0->unk58.vx;
        arg0->unk34[1].vy -= arg0->unk58.vy;
        arg0->unk34[1].vz -= arg0->unk58.vz;
        arg0->unk34[2] = *(SVECTOR *)&verts[rec->unk8];
        arg0->unk34[2].vx -= arg0->unk58.vx;
        arg0->unk34[2].vy -= arg0->unk58.vy;
        arg0->unk34[2].vz -= arg0->unk58.vz;
        gte_ldv3(&arg0->unk34[0], &arg0->unk34[1], &arg0->unk34[2]);
        gte_rtpt();
        setlen(p, 9);
        color = rec->unk0;
        p->unk4 = color;
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK02) {
            p->unk4 = color | FUNC_801932BC_FLAG_2000000;
        }
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK08) {
            p->unk4 &= ~FUNC_801932BC_FLAG_2000000;
        }
        p->unkC.word = rec->unkC + arg0->unk18;
        p->unk18.word = rec->unk10 + arg0->unk18;
        p->unk24 = rec->unkA + arg0->unk18;
        gte_stflg(&arg0->unk30);
        if (!(arg0->unk30 & (FUNC_801932BC_GTE_FLAG_20000 | FUNC_801932BC_GTE_FLAG_40000))) {
            gte_nclip();
            if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK400) {
                p->unk18.half[1] += arg0->unk10;
            } else if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK100) {
                p->unk18.half[1] = arg0->unk10;
            }
            if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK800) {
                p->unkC.half[1] += arg0->cmd;
            } else if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK200) {
                p->unkC.half[1] = arg0->cmd;
            }
            clip = 0;
            gte_stopz(&arg0->unk24);
            if (arg0->unk24 >= 0 || (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK20)) {
                gte_stsxy3(&p->unk8, &p->unk14, &p->unk20);
                gte_avsz3();
                if (p->unk8 > FUNC_801932BC_SCREEN_WIDTH) {
                    clip = FUNC_801932BC_FLAG_1;
                }
                if (p->unk14 > FUNC_801932BC_SCREEN_WIDTH) {
                    clip |= FUNC_801932BC_FLAG_2;
                }
                if (p->unk20 > FUNC_801932BC_SCREEN_WIDTH) {
                    clip |= FUNC_801932BC_FLAG_4;
                }
                if (p->unkA > FUNC_801932BC_SCREEN_HEIGHT) {
                    clip |= FUNC_801932BC_FLAG_10;
                }
                if (p->unk16 > FUNC_801932BC_SCREEN_HEIGHT) {
                    clip |= FUNC_801932BC_FLAG_20;
                }
                if (p->unk22 > FUNC_801932BC_SCREEN_HEIGHT) {
                    clip |= FUNC_801932BC_FLAG_40;
                }
                if ((clip & (FUNC_801932BC_FLAG_1 | FUNC_801932BC_FLAG_2 | FUNC_801932BC_FLAG_4)) !=
                        (FUNC_801932BC_FLAG_1 | FUNC_801932BC_FLAG_2 | FUNC_801932BC_FLAG_4) &&
                    (clip & (FUNC_801932BC_FLAG_10 | FUNC_801932BC_FLAG_20 | FUNC_801932BC_FLAG_40)) !=
                        (FUNC_801932BC_FLAG_10 | FUNC_801932BC_FLAG_20 | FUNC_801932BC_FLAG_40)) {
                    gte_stotz(&arg0->unk2C);
                    if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK80) {
                        gte_ldrgb3(&rec->unk14, &rec->unk18, &p->unk4);
                        gte_lddp(arg0->depth);
                        gte_dpct();
                        gte_strgb3(&p->unk10, &p->unk1C, &p->unk4);
                    } else {
                        p->unk10 = rec->unk14;
                        p->unk1C = rec->unk18;
                    }
                    addPrim(&arg1[arg0->unk2C >> arg2], p);
                    p++;
                }
            }
        }
    }
    arg0->unk20 = (s32 *)rec;
    return (s32)p;
}
#else
INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80194EE4);
#endif

static s32 func_801953CC(func_8019599C_arg0 *arg0, u32 *arg1, s32 arg2, s32 arg3) {
    func_801953CC_rec *rec;
    func_801953CC_packet *p;
    s32 count;
    s32 i;
    s32 clip;
    u32 color;
    u32 uv;
    s32 *verts;
    s32 *data;

    data = arg0->unk20;
    count = *data;
    verts = arg0->unk04;
    arg0->unk20 = data + 1;
    rec = (func_801953CC_rec *)(data + 1);
    // arg3 holds the packet's address as an integer, as the callers pass it.
    p = (func_801953CC_packet *)arg3;
    for (i = 0; i < count; i++, rec++) {
        // Each index counts words, and an SVECTOR starts there.
        arg0->unk34[0] = *(SVECTOR *)&verts[rec->unk4];
        arg0->unk34[0].vx -= arg0->unk58.vx;
        arg0->unk34[0].vy -= arg0->unk58.vy;
        arg0->unk34[0].vz -= arg0->unk58.vz;
        arg0->unk34[1] = *(SVECTOR *)&verts[rec->unk6];
        arg0->unk34[1].vx -= arg0->unk58.vx;
        arg0->unk34[1].vy -= arg0->unk58.vy;
        arg0->unk34[1].vz -= arg0->unk58.vz;
        arg0->unk34[2] = *(SVECTOR *)&verts[rec->unk8];
        arg0->unk34[2].vx -= arg0->unk58.vx;
        arg0->unk34[2].vy -= arg0->unk58.vy;
        arg0->unk34[2].vz -= arg0->unk58.vz;
        arg0->unk34[3] = *(SVECTOR *)&verts[rec->unkA];
        arg0->unk34[3].vx -= arg0->unk58.vx;
        arg0->unk34[3].vy -= arg0->unk58.vy;
        arg0->unk34[3].vz -= arg0->unk58.vz;
        gte_ldv3(&arg0->unk34[0], &arg0->unk34[1], &arg0->unk34[2]);
        gte_rtpt();
        setlen(p, 12);
        color = rec->unk0;
        p->unk4 = color;
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK02) {
            p->unk4 = color | FUNC_801932BC_FLAG_2000000;
        }
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK08) {
            p->unk4 &= ~FUNC_801932BC_FLAG_2000000;
        }
        p->unkC.word = rec->unkC + arg0->unk18;
        p->unk18.word = rec->unk10 + arg0->unk18;
        uv = rec->unk14 + (arg0->unk18 + (arg0->unk18 << 16));
        p->unk24 = uv;
        p->unk30 = uv >> 16;
        gte_stflg(&arg0->unk30);
        if (!(arg0->unk30 & (FUNC_801932BC_GTE_FLAG_20000 | FUNC_801932BC_GTE_FLAG_40000))) {
            gte_nclip();
            if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK400) {
                p->unk18.half[1] += arg0->unk10;
            } else if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK100) {
                p->unk18.half[1] = arg0->unk10;
            }
            if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK800) {
                p->unkC.half[1] += arg0->cmd;
            } else if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK200) {
                p->unkC.half[1] = arg0->cmd;
            }
            clip = 0;
            gte_stopz(&arg0->unk24);
            if (arg0->unk24 != 0 && (arg0->unk24 >= 0 || (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK20))) {
                gte_stsxy3(&p->unk8, &p->unk14, &p->unk20);
                gte_ldv0(&arg0->unk34[3]);
                gte_rtps();
                if (p->unk8 > FUNC_801932BC_SCREEN_WIDTH) {
                    clip = FUNC_801932BC_FLAG_1;
                }
                if (p->unk14 > FUNC_801932BC_SCREEN_WIDTH) {
                    clip |= FUNC_801932BC_FLAG_2;
                }
                if (p->unk20 > FUNC_801932BC_SCREEN_WIDTH) {
                    clip |= FUNC_801932BC_FLAG_4;
                }
                if (p->unkA > FUNC_801932BC_SCREEN_HEIGHT) {
                    clip |= FUNC_801932BC_FLAG_10;
                }
                if (p->unk16 > FUNC_801932BC_SCREEN_HEIGHT) {
                    clip |= FUNC_801932BC_FLAG_20;
                }
                if (p->unk22 > FUNC_801932BC_SCREEN_HEIGHT) {
                    clip |= FUNC_801932BC_FLAG_40;
                }
                gte_stsxy(&p->unk2C);
                gte_avsz4();
                if (p->unk2C > FUNC_801932BC_SCREEN_WIDTH) {
                    clip |= FUNC_801932BC_FLAG_8;
                }
                if (p->unk2E > FUNC_801932BC_SCREEN_HEIGHT) {
                    clip |= FUNC_801932BC_FLAG_80;
                }
                if ((clip & (FUNC_801932BC_FLAG_1 | FUNC_801932BC_FLAG_2 | FUNC_801932BC_FLAG_4 | FUNC_801932BC_FLAG_8)) !=
                        (FUNC_801932BC_FLAG_1 | FUNC_801932BC_FLAG_2 | FUNC_801932BC_FLAG_4 | FUNC_801932BC_FLAG_8) &&
                    (clip & (FUNC_801932BC_FLAG_10 | FUNC_801932BC_FLAG_20 | FUNC_801932BC_FLAG_40 | FUNC_801932BC_FLAG_80)) !=
                        (FUNC_801932BC_FLAG_10 | FUNC_801932BC_FLAG_20 | FUNC_801932BC_FLAG_40 | FUNC_801932BC_FLAG_80)) {
                    gte_stotz(&arg0->unk2C);
                    if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK80) {
                        gte_ldrgb3(&rec->unk18, &rec->unk1C, &rec->unk20);
                        gte_lddp(arg0->depth);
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
                    addPrim(&arg1[arg0->unk2C >> arg2], p);
                    p++;
                }
            }
        }
    }
    arg0->unk20 = (s32 *)rec;
    return (s32)p;
}

s32 func_8019599C(func_8019599C_arg0 *arg0, u32 *arg1, s32 arg2, s32 arg3) {
    if (!(arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK2000)) {
        arg0->unk04 = arg0->dispatch + 2;
    }
    arg0->unk20 = (s32 *)((u8 *)arg0->dispatch + *arg0->dispatch);
    if (!(arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK1000)) {
        arg0->unk18 = 0;
    }
    gte_ldfcb(arg0->unk08.cv.r, arg0->unk08.cv.g, arg0->unk08.cv.b);
    if (*arg0->unk20 != 0) {
        arg3 = func_801932BC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg3 = func_801936BC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg3 = func_80193B70(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg3 = func_80194024(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg3 = func_80194590(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg3 = func_801949CC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg3 = func_80194EE4(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg3 = func_801953CC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk20++;
    }
    return arg3;
}

static void func_80195BE0(s32 (*arg0)(D_801A7688_Node *)) {
    D_801A7688_Node *task;

    task = func_800B2A84(&D_801A7688, arg0);
    task->unkC = 0;
    task->unkE = 0;
}

static void func_80195C0C(s32 (*arg0)(D_801A76E8_Node *)) {
    D_801A76E8_Node *task;

    task = func_800B2A84(&D_801A76E8, arg0);
    task->unkC = 0;
    task->unkE = 0;
}

static void func_80195C38(MATRIX *arg0) {
    // The first eight elements are cleared as four packed words.
    *(s32 *)&arg0->m[0][0] = *(s32 *)&arg0->m[0][2] = *(s32 *)&arg0->m[1][1] = *(s32 *)&arg0->m[2][0] = 0;
    arg0->m[0][0] = arg0->m[1][1] = arg0->m[2][2] = ONE;
}

void func_80195C5C(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 1;
    }
}

void func_80195C8C(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 0;
    }
}

static void func_80195CC0(u8 arg0, u8 arg1, u8 arg2, s32 arg3) {
    TILE *tile;
    u32 *tpage;
    u32 colour = arg0 | (arg1 << 8) | (arg2 << 16) | 0x62000000;
    s32 pos = 0;
    u32 size = (8 << 16) | 160;
    s32 i;

    tile = (TILE *)D_800FA5F0; // D_800FA5F0 holds the address as a word
    for (i = 0; i < 27; i++) {
        // The words carry the primitive code, and x with y, and w with h.
        setlen(tile, 3);
        *(u32 *)&tile->r0 = colour;
        *(u32 *)&tile->x0 = pos;
        *(u32 *)&tile->w = size;
        addPrim(&D_800FA5E8->ot[arg3], tile);
        tile++;
        setlen(tile, 3);
        *(u32 *)&tile->r0 = colour;
        *(u32 *)&tile->x0 = pos | 160;
        *(u32 *)&tile->w = size;
        addPrim(&D_800FA5E8->ot[arg3], tile);
        tile++;
        pos += 8 << 16;
    }
    tpage = (u32 *)tile;
    tpage[0] = 1 << 24;
    tpage[1] = 0xE1000220;
    addPrim(&D_800FA5E8->ot[arg3], tpage);
    tpage += 2;
    D_800FA5F0 = (s32)tpage;
}

static s32 func_80195E38(D_801A7688_Node *arg0) {
    s32 shade;

    if (arg0->unkC < 4) {
        shade = (arg0->unkC * 255 / 4) & 0xFF;
    } else if (arg0->unkC >= 16) {
        shade = ~((arg0->unkC - 16) * 255 / 8) & 0xFF;
    } else {
        shade = 255;
    }
    func_80195CC0(shade, shade, shade, 0);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 24) * 2;
}

static s32 func_80195F04(D_801A7688_Node *arg0) {
    SVECTOR rot;
    MATRIX mtx;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0x400;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrix(&rot, &mtx);
    mtx.t[0] = 0;
    mtx.t[1] = 0;
    mtx.t[2] = D_800FA500;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&mtx, &scale);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801A25B8;
    prim->depth = arg0->unk20;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    prim->flags = (arg0->unkE != 0) ? (BATTLE_EFFECT_PRIM_FLAG_UNK04 | BATTLE_EFFECT_PRIM_FLAG_UNK08 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80) : (BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80);
    D_800FA5F0 = func_800CBC68(prim, &D_800FA5E8->unk4064[1], 14, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unkC++;
    return (arg0->unkC >= 61) * 2;
}

static void func_80196044(void) {
    D_801A7688_Node *task;

    task = func_800B2A84(&D_801A7688, func_80195F04);
    task->unkC = 0;
    task->unkE = 0;
    task->unk18 = rand() % 2048 - 0x400;
    task->unk1A = -16;
    task->unk1C = 0xC80;
    task->unk20 = 0x600;
    task = func_800B2A84(&D_801A7688, func_80195F04);
    task->unkC = 0;
    task->unkE = 1;
    task->unk18 = rand() % 512;
    task->unk1A = -8;
    task->unk1C = 0xC00;
    task->unk20 = 0xA00;
}

static MATRIX *func_80196130(SVECTOR *arg0, s16 arg1, s32 arg2) {
    DVECTOR sxy;

    D_801A6790.m[2][2] = arg1;
    D_801A6790.m[1][1] = arg1;
    D_801A6790.m[0][0] = arg1;
    SetRotMatrix(&D_800F02C8);
    SetTransMatrix(&D_800F02C8);
    gte_ldv0(arg0);
    gte_rtps();
    gte_stsxy(&sxy);
    D_801A6790.t[0] = sxy.vx - 160;
    D_801A6790.t[1] = sxy.vy - 108;
    D_801A6790.t[2] = D_800FA500 + arg2;
    SetRotMatrix(&D_801A6790);
    SetTransMatrix(&D_801A6790);
    return &D_801A6790;
}

static s32 func_801961F4(D_801A7688_Node *arg0) {
    SVECTOR pos;
    MATRIX mtx;
    VECTOR from;
    VECTOR dir;
    VECTOR axis;
    BattleSpritePrim *prim;
    s32 i; // also holds the angle and the shade, which the match needs
    s32 value;

    from.vx = 0;
    from.vy = 0;
    from.vz = -ONE;
    dir.vx = D_800E3D70.vx - arg0->unk10.vx;
    dir.vy = D_800E3D70.vy - arg0->unk10.vy;
    dir.vz = D_800E3D70.vz - arg0->unk10.vz;
    VectorNormal(&dir, &dir);
    i = func_800C6EAC(&from, &dir, &axis);
    func_800C6F88(i, &mtx, &axis);
    mtx.t[0] = arg0->unk10.vx;
    mtx.t[1] = arg0->unk10.vy;
    mtx.t[2] = arg0->unk10.vz;
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_8019A50C;
    prim->flags = 0;
    if (arg0->unkC < 2) {
        i = arg0->unkC << 6;
        i = (i << 16) | (i << 8);
        *(u32 *)&prim->colour = i;
        prim->flags |= BATTLE_SPRITE_FLAG_COLOUR;
    } else if (arg0->unkC >= 16) {
        i = 128 - (arg0->unkC - 16) * 16;
        i = (i << 16) | (i << 8);
        *(u32 *)&prim->colour = i;
        prim->flags |= BATTLE_SPRITE_FLAG_COLOUR;
    }
    from.vx = -512 - arg0->unkC * 800;
    from.vy = arg0->unkC * 400 - 256;
    from.vz = -3584 - arg0->unkC * 25;
    for (i = 0; i < D_801A64AC_COUNT; i++) {
        value = D_801A64AC[i].unk4 * 275 >> 9;
        pos.vx = value * from.vx >> 12;
        pos.vy = value * from.vy >> 12;
        pos.vz = value * from.vz >> 12;
        ApplyMatrixSV(&mtx, &pos, &pos);
        pos.vx += mtx.t[0];
        pos.vy += mtx.t[1];
        pos.vz += mtx.t[2];
        func_80196130(&pos, D_801A64AC[i].unk2, 0);
        prim->frame = D_801A64AC[i].unk0;
        D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 24) * 2;
}

static void func_801964E4(void) {
    D_801A7688_Node *task = func_800B2A84(&D_801A7688, func_801961F4);

    task->unkC = 0;
    task->unk10.vx = 0;
    task->unk10.vy = -10000;
    task->unk10.vz = 0;
    ApplyMatrixSV(&D_801A7708, &task->unk10, &task->unk10);
    task->unk10.vx += D_801A7708.t[0];
    task->unk10.vy += D_801A7708.t[1];
    task->unk10.vz += D_801A7708.t[2];
}

static s32 func_8019658C(D_801A7688_Node *arg0) {
    SVECTOR rot;
    MATRIX mtx;
    MATRIX out;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0x400;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrix(&rot, &mtx);
    mtx.t[0] = arg0->unk10.vx;
    mtx.t[1] = arg0->unk10.vy;
    mtx.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = rsin(arg0->unkC << 7) << 13 >> 12;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_801A7728, &mtx, &out);
    SetRotMatrix(&mtx);
    SetTransMatrix(&out);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    *(s32 *)&prim->unk08.cv = 0;
    prim->dispatch = D_8019C0D8;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unkC++;
    return (arg0->unkC >= 16) * 2;
}

static void func_801966EC(void) {
    D_801A7688_Node *task = func_800B2A84(&D_801A7688, func_8019658C);

    task->unkC = 0;
    task->unk10.vx = 0;
    task->unk10.vy = -10000;
    task->unk10.vz = 0;
    task->unk18 = rand() % 512;
    task->unk1A = rand() % 30 + 25;
}

static s32 func_80196798(D_801A7688_Node *arg0) {
    CVECTOR colour;

    colour.r = 0x70;
    colour.g = 0x80;
    colour.b = 0xF0;
    func_80195CC0(colour.r, colour.g, colour.b, 0x1000);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 20) * 2;
}

static s32 func_8019681C(D_801A7688_Node *arg0) {
    SVECTOR end;
    SVECTOR pos;
    SVECTOR pos2;
    MATRIX mtx;
    MATRIX unused; // the original's stack frame has room for it
    VECTOR scale;
    VECTOR dir;
    VECTOR axis;
    func_80191C34_arg0 *prim;
    s32 size;

    func_800B3960(&D_801A7748, 0x2E, 0xC00, &pos);
    func_800B3960(&D_801A7748, 0x34, 0xC00, &pos2);
    func_800B3960(&D_801A7748, 0xF0, 0, &end);
    pos.vx = (pos.vx + pos2.vx) / 2;
    pos.vy = (pos.vy + pos2.vy) / 2;
    pos.vz = (pos.vz + pos2.vz) / 2;
    dir.vx = end.vx - pos.vx;
    dir.vy = end.vy - pos.vy;
    dir.vz = end.vz - pos.vz;
    VectorNormal(&dir, &dir);
    func_800C6F88(func_800C6EAC(&D_801A64EC, &dir, &axis), &mtx, &axis);
    mtx.t[0] = end.vx + (dir.vx * 600 >> 12);
    mtx.t[1] = end.vy + (dir.vy * 600 >> 12);
    mtx.t[2] = end.vz + (dir.vz * 600 >> 12);
    size = D_801A7748.mtx.m[0][0];
    scale.vx = scale.vz = arg0->unk1C * size >> 12;
    scale.vy = arg0->unk20 * size >> 12;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_801A7728, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(func_80191C34_arg0));
    *(s32 *)&prim->unk8.cv = 0;
    prim->unk0 = D_8019A9E8;
    prim->unkC = 0x400;
    prim->unk20 = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    prim->unk18.x = 0;
    prim->unk18.y = 0;
    prim->unk18.w = 64;
    prim->unk18.h = 128;
    prim->unk10 = 0;
    prim->unk14 = -(arg0->unkC << 5);
    prim->unk24 = 0x808080;
    D_800FA5F0 = (s32)func_80191C34(prim, D_800FA5E8->ot, 2, (func_80191C34_prim *)D_800FA5F0);
    func_800B36B8(sizeof(func_80191C34_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 40) * 2;
}

static void func_80196B08(void) {
    D_801A7688_Node *task = func_800B2A84(&D_801A7688, func_8019681C);

    task->unkC = 0;
    task->unk1C = 0x2400;
    task->unk20 = 0x1E00;
}

static s32 func_80196B44(D_801A7688_Node *arg0) {
    BattleSpritePrim *prim;
    func_80196B44_work *work;
    s32 alive;
    s32 angle;
    s32 speed;
    s32 i;
    s32 j;
    D_801A64A0_entry *pool = D_801A64A0;

    work = func_800B3698(sizeof(func_80196B44_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 5) {
        for (i = 0; i < 8; i++) {
            for (j = 0; j < D_801A64A0_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801A64A0_COUNT) {
                break;
            }
            pool[j].unk0 = 1;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 3072 + 0xA00;
            angle = rand() % 4096;
            speed = rand() % 300 + 400;
            pool[j].unk8.vx = speed * rsin(angle) >> 12;
            pool[j].unk8.vy = -(rand() % 60);
            pool[j].unk8.vz = speed * rcos(angle) >> 12;
            speed = rand() % 120 + 40;
            pool[j].unk10.vx = speed * rsin(angle) >> 12;
            pool[j].unk10.vz = speed * rcos(angle) >> 12;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    alive = 0;
    prim->anim = &D_8019A5B4;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    work->unk8 = D_801A7728;
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    for (j = 0; j < D_801A64A0_COUNT; j++) {
        if (pool[j].unk0 & 1) {
            gte_ldv0(&pool[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(pool[j].unk6);
            prim->frame = pool[j].unk4;
            gte_stlvnl(&work->unk38);
            VectorNormal(&work->unk38, &work->unk28);
            i = -(pool[j].unk6 >> 3);
            work->unk38.vx += work->unk28.vx * i >> 12;
            work->unk38.vy += work->unk28.vy * i >> 12;
            work->unk38.vz += work->unk28.vz * i >> 12;
            gte_SetTransVector(&work->unk38);
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)prim->nextOffset < 0) {
                    pool[j].unk0 = 0;
                } else {
                    alive++;
                    pool[j].unk4++;
                    pool[j].unk8.vx += pool[j].unk10.vx;
                    pool[j].unk8.vz += pool[j].unk10.vz;
                    pool[j].unk10.vx -= pool[j].unk10.vx >> 3;
                    pool[j].unk10.vz -= pool[j].unk10.vz >> 3;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_80196B44_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return alive == 0 ? 2 : 0;
}

static s32 func_80197040(D_801A7688_Node *arg0) {
    SVECTOR rot;
    MATRIX mtx;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &mtx);
    mtx.t[0] = arg0->unk10.vx;
    mtx.t[1] = arg0->unk10.vy;
    mtx.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_801A7728, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_8019F800;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 6) {
        prim->depth = (arg0->unkC - 6) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 5;
    arg0->unkC++;
    return (arg0->unkC >= 14) * 2;
}

static s32 func_801971D0(D_801A7688_Node *arg0) {
    SVECTOR rot;
    MATRIX mtx;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &mtx);
    mtx.t[0] = arg0->unk10.vx;
    mtx.t[1] = arg0->unk10.vy;
    mtx.t[2] = arg0->unk10.vz;
    scale.vx = scale.vz = arg0->unk1C;
    scale.vy = arg0->unk20;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_801A7728, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_8019D210;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 10) {
        prim->depth = (arg0->unkC - 10) * (ONE / 12);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 6;
    arg0->unk20 += arg0->unk22;
    arg0->unk22 -= arg0->unk22 / 18;
    arg0->unkC++;
    return (arg0->unkC >= 22) * 2;
}

static s32 func_801973D0(D_801A7688_Node *arg0) {
    SVECTOR rot;
    MATRIX mtx;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &mtx);
    mtx.t[0] = arg0->unk10.vx;
    mtx.t[1] = arg0->unk10.vy;
    mtx.t[2] = arg0->unk10.vz;
    scale.vx = scale.vz = arg0->unk1C;
    scale.vy = arg0->unk20;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_801A7728, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_8019EB58;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 10) {
        prim->depth = (arg0->unkC - 10) * (ONE / 6);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 5;
    arg0->unk20 += arg0->unk22;
    arg0->unk22 -= arg0->unk22 / 8;
    arg0->unkC++;
    return (arg0->unkC >= 16) * 2;
}

static s32 func_801975C4(D_801A7688_Node *arg0) {
    s32 value = arg0->unkE * rsin((arg0->unkC << 7) + 0x400) >> 12;

    D_800F02C0.unk2 = (arg0->unkC & 1) ? value : -value;
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        return (arg0->unkC >= 8) * 2;
    }
    return 0;
}

static void func_80197668(void) {
    D_801A7688_Node *task;
    s32 i;

    task = func_800B2A84(&D_801A7688, func_80197040);
    task->unkC = 0;
    task->unk10.vx = task->unk10.vy = task->unk10.vz = 0;
    task->unk1C = task->unk1E = 0x900;
    for (i = 0; i < 2; i++) {
        task = func_800B2A84(&D_801A7688, func_801971D0);
        task->unkC = 0;
        task->unk10.vx = task->unk10.vy = task->unk10.vz = 0;
        task->unk18 = rand() % 2048 - 0x400;
        task->unk1A = -(rand() % 90 + 30);
        task->unk1C = task->unk1E = 0xB80;
        task->unk20 = task->unk22 = (rand() % 4096 + 0x1600) / 10;
    }
    task = func_800B2A84(&D_801A7688, func_801973D0);
    task->unkC = 0;
    task->unk10.vx = task->unk10.vy = task->unk10.vz = 0;
    task->unk18 = rand() % 1024 - 0x200;
    task->unk1A = rand() % 120 + 15;
    task->unk1C = task->unk1E = 0x740;
    task->unk20 = task->unk22 = 0x3AA;
    task = func_800B2A84(&D_801A7688, func_801975C4);
    task->unkC = 0;
    task->unkE = 40;
}

#ifdef NON_MATCHING
void func_80197888(SVECTOR *arg0) {
    SVECTOR rot;
    MATRIX mtx;
    MATRIX turn;
    VECTOR scale;
    RECT rect;
    s32 x;
    s32 y;
    func_800BB1B4_arg1 *prim;
    func_80197888_model *model;
    s32 columns;
    s32 rows;
    s32 row;

    rect.x = 576;
    rect.y = 256;
    rect.w = 128;
    rect.h = 256;
    columns = 0x10A4 / rect.h;
    rows = 0x820 / rect.w;
    if (columns % rect.h != 0) {
        columns++;
    }
    if (rows % rect.w != 0) {
        rows++;
    }
    rot.vx = 0x400;
    rot.vy = 0;
    rot.vz = 0;
    mtx.t[0] = 70 / columns - arg0->vx / columns;
    row = 60 / rows;
    mtx.t[1] = arg0->vz / rows - row;
    mtx.t[2] = D_800FA500;
    RotMatrix(&rot, &mtx);
    scale.vz = (ONE << 12) / ((0x10A4 << 12) / rect.h);
    scale.vy = 0;
    scale.vx = (ONE << 12) / ((0x820 << 12) / rect.w);
    ScaleMatrix(&mtx, &scale);
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = -0x400;
    RotMatrix(&rot, &turn);
    MulMatrix2(&turn, &mtx);
    ApplyMatrixLV(&turn, (VECTOR *)mtx.t, (VECTOR *)mtx.t);
    SetDrawEnv(&D_801A67C8, &D_800FA508[D_800E3F78 ^ 1]);
    AddPrim(D_800FA5E8->ot, &D_801A67C8);
    ReadGeomOffset(&x, &y);
    SetGeomOffset(rect.w / 2, rect.h / 2);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(func_800BB1B4_arg1));
    model = (func_80197888_model *)D_800EF738; // this function reads D_800EF738 as another record
    prim->unk18 = 320;
    prim->unk1A = 216;
    prim->unk14 = 0;
    prim->unk16 = 0;
    prim->unk1C.word = model->unk54;
    prim->unk24 = model->unk2C.half[1];
    prim->unk10 = -1;
    prim->unk20 = -1;
    prim->unk04 = (func_800BB368_out *)D_800F085C;
    if (model->unk2C.word & 0x100) {
        func_800BC420(&model->unk40);
        func_800BD1B4(&model->unk40, &mtx);
        D_800FA5F0 = func_800BB1B4(&model->unk30, prim, D_800FA5E8->ot, 16, D_800FA5F0);
    }
    func_800B36B8(sizeof(func_800BB1B4_arg1));
    SetGeomOffset(x, y);
    AddPrim(D_800FA5E8->ot, &D_801A67B0);
    SetDrawStp(&D_801A6828, 0);
    AddPrim(D_800FA5E8->ot, &D_801A6828);
    SetDrawArea(&D_801A6808, &rect);
    AddPrim(D_800FA5E8->ot, &D_801A6808);
    D_801A6834[0] = rect.x;
    D_801A6834[1] = rect.y;
    SetDrawOffset(&D_801A6818, D_801A6834);
    AddPrim(D_800FA5E8->ot, &D_801A6818);
}
#else
INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80197888);
#endif

static s32 func_80197DB4(D_801A7688_Node *arg0) {
    SVECTOR rot;
    MATRIX mtx;
    VECTOR scale;
    func_8019599C_arg0 *prim;
    D_801A7908_entry *entry;

    if (arg0->unk10.pad > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unk10.pad--;
        return 0;
    }
    entry = &D_801A7908[arg0->unkE];
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &mtx);
    mtx.t[0] = entry->unk0.vx;
    mtx.t[1] = entry->unk0.vy;
    mtx.t[2] = entry->unk0.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(func_8019599C_arg0));
    prim->dispatch = D_801A650C[arg0->unkE];
    *(s32 *)&prim->unk08.cv = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK04 | BATTLE_EFFECT_PRIM_FLAG_UNK08 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    prim->unk58 = D_801A656C[arg0->unkE];
    D_800FA5F0 = func_8019599C(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(func_8019599C_arg0));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        entry->unk0.vx += entry->unk8.vx;
        entry->unk0.vy += entry->unk8.vy;
        entry->unk0.vz += entry->unk8.vz;
        arg0->unkC++;
        return (arg0->unkC >= 46) * 2;
    }
    return 0;
}

static s32 func_80197FA8(D_801A7688_Node *arg0) {
    BattleSpritePrim *prim;
    func_80196B44_work *work;
    s32 alive;
    s32 i;
    s32 j;
    D_801A64A0_entry *pool = D_801A64A0;

    work = func_800B3698(sizeof(func_80196B44_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 19) {
        for (i = 0; i < 24; i++) {
            for (j = 0; j < D_801A64A0_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801A64A0_COUNT) {
                break;
            }
            pool[j].unk0 = 1;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 2560 + 0x600;
            pool[j].unk8 = D_801A7908[i].unk0;
            pool[j].unk8.vx += rand() % 1000 - 500;
            pool[j].unk8.vy += rand() % 1000 - 500;
            pool[j].unk8.vz += rand() % 1000 - 500;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_8019A760;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET | BATTLE_SPRITE_FLAG_COLOUR;
    *(u32 *)&prim->colour = 0x404040;
    alive = 0;
    work->unk8 = D_800F02C8;
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    for (j = 0; j < D_801A64A0_COUNT; j++) {
        if (pool[j].unk0 & 1) {
            gte_ldv0(&pool[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(pool[j].unk6);
            prim->frame = (pool[j].unk4 << 1) + 1;
            gte_mvlvtr();
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)prim->nextOffset < 0) {
                    pool[j].unk0 = 0;
                } else {
                    alive++;
                    pool[j].unk4++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_80196B44_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return alive == 0 ? 2 : 0;
}

static s32 func_801983A8(D_801A7688_Node *arg0) {
    BattleEffectPrim *prim;
    func_801983A8_work *work;
    s32 speed;
    s32 i;
    s32 j;
    D_801A64A4_entry *pool = D_801A64A4;

    work = func_800B3698(sizeof(func_801983A8_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 7) {
        for (i = 0; i < 24; i++) {
            for (j = 0; j < D_801A64A4_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801A64A4_COUNT) {
                break;
            }
            pool[j].unk0 = 1;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 1024 + 0x80;
            pool[j].unk8 = D_801A7908[i].unk0;
            pool[j].unk8.vx += rand() % 1400 - 700;
            pool[j].unk8.vy += rand() % 1400 - 700;
            pool[j].unk8.vz += rand() % 1400 - 700;
            work->unk0 = D_801A7908[i].unk8;
            VectorNormalSS(&work->unk0, &work->unk0);
            speed = rand() % 950 + 100;
            pool[j].unk10.vx = speed * work->unk0.vx >> 12;
            pool[j].unk10.vy = speed * work->unk0.vy >> 12;
            pool[j].unk10.vz = speed * work->unk0.vz >> 12;
            pool[j].unk18 = rand() % 1024;
            pool[j].unk1A = rand() % 67 + 30;
            if (pool[j].unk1A & 1) {
                pool[j].unk1A = -pool[j].unk1A;
            }
            pool[j].unk1C = rand() % 1024 - 0x200;
            pool[j].unk1E = rand() % 40 + 15;
        }
    }
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_8019FEE8;
    prim->unk08.word = 0;
    prim->flags = 0;
    work->unk8 = D_800F02C8;
    work->unk0.vy = 0;
    for (j = 0; j < D_801A64A4_COUNT; j++) {
        if (pool[j].unk0 & 1) {
            work->unk0.vx = pool[j].unk18;
            work->unk0.vz = pool[j].unk1C;
            RotMatrixYXZ(&work->unk0, &work->unk28);
            work->unk28.t[0] = pool[j].unk8.vx;
            work->unk28.t[1] = pool[j].unk8.vy;
            work->unk28.t[2] = pool[j].unk8.vz;
            work->unk48.vx = work->unk48.vy = work->unk48.vz = pool[j].unk6;
            ScaleMatrix(&work->unk28, &work->unk48);
            CompMatrix(&work->unk8, &work->unk28, &work->unk28);
            SetRotMatrix(&work->unk28);
            SetTransMatrix(&work->unk28);
            D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                pool[j].unk4++;
                pool[j].unk8.vx += pool[j].unk10.vx;
                pool[j].unk8.vy += pool[j].unk10.vy;
                pool[j].unk8.vz += pool[j].unk10.vz;
                pool[j].unk10.vx -= pool[j].unk10.vx >> 7;
                pool[j].unk10.vy -= pool[j].unk10.vy >> 7;
                pool[j].unk10.vz -= pool[j].unk10.vz >> 7;
                pool[j].unk18 += pool[j].unk1A;
                pool[j].unk1C += pool[j].unk1E;
            }
        }
    }
    func_800B36B8(sizeof(BattleEffectPrim));
    func_800B36B8(sizeof(func_801983A8_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC >= 45) {
        for (j = 0; j < D_801A64A4_COUNT; j++) {
            if (pool[j].unk0 & 1) {
                pool[j].unk0 = 0;
            }
        }
        return 2;
    }
    return 0;
}

static s32 func_801989C0(D_801A7688_Node *arg0) {
    SVECTOR target;
    SVECTOR pos;
    VECTOR dir;
    D_801A7688_Node *task;
    s32 i;
    s32 speed;

    if (arg0->unkC == 0) {
        arg0->unk10.vx = 0;
        arg0->unk10.vy = 0;
        arg0->unk10.vz = -700;
        ApplyMatrixSV(&D_801A7708, &arg0->unk10, &arg0->unk10);
        arg0->unk10.vx += D_801A7708.t[0];
        arg0->unk10.vy += D_801A7708.t[1];
        arg0->unk10.vz += D_801A7708.t[2];
        func_80197888(&arg0->unk10);
    }
    if (arg0->unkC == 15) {
        func_800B3960(&D_800EF2D0[D_801A683C], 0xF1, 0, &target);
        target.vy += 100;
        pos.vx = 0;
        pos.vy = 0;
        pos.vz = 0;
        ApplyMatrixSV(&D_801A7708, &pos, &pos);
        pos.vx += D_801A7708.t[0];
        pos.vy += D_801A7708.t[1];
        pos.vz += D_801A7708.t[2];
        for (i = 0; i < D_801A7908_COUNT; i++) {
            task = func_800B2A84(&D_801A7688, func_80197DB4);
            task->unkC = 0;
            task->unkE = i;
            task->unk10.pad = i / 4;
            D_801A7908[i].unk0 = arg0->unk10;
            D_801A7908[i].unk0.vx += D_801A656C[i].vx;
            D_801A7908[i].unk0.vy += D_801A656C[i].vy;
            D_801A7908[i].unk0.vz += D_801A656C[i].vz;
            task->unk1C = ONE;
            dir.vx = (s16)(D_801A7908[i].unk0.vx / 3) * 2;
            dir.vy = (target.vy + (rand() % 800 - 400)) * 2;
            dir.vz = target.vz - pos.vz;
            VectorNormal(&dir, &dir);
            speed = rand() % 350 + 250;
            D_801A7908[i].unk8.vx = speed * dir.vx >> 12;
            D_801A7908[i].unk8.vy = speed * dir.vy >> 12;
            D_801A7908[i].unk8.vz = speed * dir.vz >> 12;
        }
    }
    if (arg0->unkC == 16) {
        task = func_800B2A84(&D_801A7688, func_80197FA8);
        task->unkC = 0;
        task = func_800B2A84(&D_801A7688, func_801983A8);
        task->unkC = 0;
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 21) * 2;
}

static s32 func_80198D74(D_801A7688_Node *arg0) {
    SVECTOR rot;
    MATRIX mtx;
    VECTOR scale;
    u32 colour; // a CVECTOR
    func_80191C34_arg0 *prim;
    func_80191C34_prim *next;
    s32 value;

    rot.vx = 0;
    rot.vy = 0x800;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &mtx);
    mtx.t[0] = arg0->unk10.vx;
    mtx.t[1] = arg0->unk10.vy;
    mtx.t[2] = arg0->unk10.vz;
    scale.vx = 0xC00;
    scale.vy = 0x1E00;
    scale.vz = 0x1800;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(func_80191C34_arg0));
    prim->unk0 = D_801A2E68;
    prim->unk20 = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    prim->unk8.word = 0;
    prim->unk18.x = 64;
    prim->unk18.y = 128;
    prim->unk18.w = 64;
    prim->unk18.h = 128;
    prim->unk10 = 0;
    prim->unk14 = arg0->unkC * 24;
    value = (arg0->unkC << 12) / 18;
    colour = 0x808080;
    gte_SetFarColor(16, 16, 144);
    gte_ldrgb(&colour);
    gte_lddp(value);
    gte_dpcs();
    gte_strgb(&prim->unk24);
    next = func_80191C34(prim, D_800FA5E8->ot, 2, (func_80191C34_prim *)D_800FA5F0);
    D_800FA5F0 = (s32)next;
    func_800B36B8(sizeof(func_80191C34_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 18) * 2;
}

static void func_80198F44(void) {
    D_801A7688_Node *task = func_800B2A84(&D_801A7688, func_80198D74);

    task->unkC = 0;
    func_800C6DEC(&D_800EF2D0[D_801A683C], &task->unk10);
    task->unk10.vy = 0;
    task->unk10.vz += 400;
}

static s32 func_80198FC0(D_801A7688_Node *arg0) {
    SVECTOR unused; // the original's stack frame has room for it
    MATRIX mtx;
    VECTOR scale;
    VECTOR dir;
    VECTOR axis;
    func_80191C34_arg0 *prim;

    func_800B3960(&D_800EF2D0[D_801A683C], 0xF0, ONE, &arg0->unk10);
    dir.vx = D_801A7B90.vx - arg0->unk10.vx;
    dir.vy = D_801A7B90.vy - arg0->unk10.vy;
    dir.vz = D_801A7B90.vz - arg0->unk10.vz;
    VectorNormal(&dir, &dir);
    func_800C6F88(func_800C6EAC(&D_801A64FC, &dir, &axis), &mtx, &axis);
    mtx.t[0] = D_801A7B90.vx + (-(dir.vx * 2000) >> 12);
    mtx.t[1] = D_801A7B90.vy + (-(dir.vy * 2000) >> 12);
    mtx.t[2] = D_801A7B90.vz + (-(dir.vz * 2000) >> 12);
    scale.vx = scale.vy = 0x1800;
    scale.vz = 0x3400;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(func_80191C34_arg0));
    prim->unk0 = D_801A3F58;
    prim->unk20 = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    *(s32 *)&prim->unk8.cv = 0;
    prim->unk18.x = 64;
    prim->unk18.y = 128;
    prim->unk18.w = 64;
    prim->unk18.h = 128;
    prim->unk10 = 0;
    prim->unk14 = -(arg0->unkC * 24);
    prim->unk24 = 0x808080;
    D_800FA5F0 = (s32)func_80191C34(prim, D_800FA5E8->ot, 2, (func_80191C34_prim *)D_800FA5F0);
    func_800B36B8(sizeof(func_80191C34_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 22) * 2;
}

static s32 func_80199238(D_801A7688_Node *arg0) {
    SVECTOR rot;
    MATRIX mtx;
    VECTOR scale;
    func_80191C34_arg0 *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &mtx);
    mtx.t[0] = 0;
    mtx.t[1] = 0;
    mtx.t[2] = D_800FA500;
    scale.vx = scale.vy = scale.vz = 0xE00;
    ScaleMatrix(&mtx, &scale);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(func_80191C34_arg0));
    prim->unk0 = D_801A58C0;
    prim->unk20 = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    prim->unk8.word = 0;
    prim->unk18.x = 64;
    prim->unk18.y = 128;
    prim->unk18.w = 64;
    prim->unk18.h = 128;
    prim->unk10 = 0;
    prim->unk14 = -(arg0->unkC * 28) - 84;
    prim->unk24 = 0x808080;
    if (arg0->unkC >= 6) {
        prim->unkC = (arg0->unkC - 6) << 10;
        prim->unk20 |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_800FA5F0 = (s32)func_80191C34(prim, D_800FA5E8->ot, 14, (func_80191C34_prim *)D_800FA5F0);
    func_800B36B8(sizeof(func_80191C34_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= 10) * 2;
}

static s32 func_801993B4(D_801A7688_Node *arg0) {
    SVECTOR rot;
    MATRIX mtx;
    MATRIX bone;
    VECTOR scale;
    BattleEffectPrim *prim;
    BattleEffectSlot *slot;

    if (D_801A781C & 2) {
        return 2;
    }
    rot.vx = -0x400;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &mtx);
    mtx.t[0] = 0;
    mtx.t[1] = 0;
    mtx.t[2] = 0;
    scale.vx = scale.vy = scale.vz = 0x5400;
    ScaleMatrix(&mtx, &scale);
    slot = &D_801A7828;
    CompMatrix(&slot->mtx, &slot->unk060.mesh->skeleton->joints[1].mtx, &bone);
    CompMatrix(&bone, &mtx, &mtx);
    CompMatrix(&D_801A7728, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    if (arg0->unkC > 0 && !(D_801A781C & 4)) {
        prim = func_800B3698(sizeof(BattleEffectPrim));
        prim->dispatch = D_801A5DD0;
        prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
        *(s32 *)&prim->unk08.cv = 0;
        D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 3, D_800FA5F0);
        func_800B36B8(sizeof(BattleEffectPrim));
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return 0;
}

static s32 func_80199540(D_801A7688_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801A76F8 + 0x11000, (u8 *)&arg0->unkE);
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

static s32 func_801995A4(D_801A7688_Node *arg0) {
    SVECTOR unused[8]; // the original's stack frame has room for them
    u32 colour; // a CVECTOR
    s32 time;
    s32 value;

    if (arg0->unkC == 0) {
        func_80195C38(&D_801A7748.mtx);
        D_801A7748.mtx.m[0][0] = D_801A7748.mtx.m[1][1] = D_801A7748.mtx.m[2][2] = ONE;
        D_801A7748.mtx.t[0] = D_801A7748.mtx.t[1] = 0;
        D_801A7748.mtx.t[2] = 0;
        func_80191ECC(&D_801A7748, &D_801A77E8, (func_80191ECC_arg2 *)D_801A76F8, 15);
        D_801A7828.mtx = D_801A7748.mtx;
        func_80191ECC(&D_801A7828, &D_801A78C8, (func_80191ECC_arg2 *)D_801B0950, 16);
    }
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        time = arg0->unkC;
        if (time < 20) {
            if (time == 0) {
                func_80191F54(&D_801A7828, 0);
                func_80191F54(&D_801A7748, 0);
                D_801A7748.mtx.t[1] = -10000;
                arg0->unk1C = 0x140;
                arg0->unk20 = 80;
                arg0->unk22 = -8;
            }
            D_801A7748.mtx.t[1] += arg0->unk20;
            arg0->unk20 += arg0->unk20 >> 3;
            D_801A7748.mtx.t[2] += arg0->unk22;
            arg0->unk22 += arg0->unk22 >> 3;
            D_801A7748.mtx.m[0][0] = D_801A7748.mtx.m[1][1] = D_801A7748.mtx.m[2][2] = arg0->unk1C;
            arg0->unk1C += arg0->unk1C >> 3;
            if (time == 0) {
                func_80196B08();
            }
        } else if ((time -= 20) < 20) {
            if (time == 0) {
                D_801A7748.mtx.t[1] = -5000;
                D_801A7748.mtx.t[2] = 0;
            }
            D_801A7748.mtx.m[0][0] = D_801A7748.mtx.m[1][1] = D_801A7748.mtx.m[2][2] = ONE;
        } else if ((time -= 20) < 26) {
            if (time == 0) {
                func_80191F54(&D_801A7828, 1);
                func_80191F54(&D_801A7748, 1);
                D_801A7748.mtx.t[1] = 0;
            }
            if (time == 5) {
                func_80195BE0(func_80196B44);
                func_80197668();
            }
        } else if ((time -= 26) < 244) {
            if (time == 0) {
                func_80191F54(&D_801A7828, 2);
                func_80191F54(&D_801A7748, 2);
            }
        } else if ((time -= 244) < 21) {
            if (time == 0) {
                func_80191F54(&D_801A7828, 3);
                func_80191F54(&D_801A7748, 3);
                func_80195BE0(func_801989C0);
            }
            if (time == 15) {
                func_80195BE0(func_80199238);
            }
        } else if ((time -= 21) < 40) {
        } else if ((time -= 40) < 30) {
            if (time == 0) {
                func_80191F54(&D_801A7828, 4);
                func_80191F54(&D_801A7748, 4);
            }
        } else if ((time -= 30) < 125) {
            if (time == 0) {
                func_80191F54(&D_801A7828, 5);
                func_80191F54(&D_801A7748, 5);
            }
            if (time == 15) {
                D_801A7748.flags |= BATTLE_SLOT_FLAG_UNK08;
            }
            if (time == 105) {
                D_801A7748.flags &= ~BATTLE_SLOT_FLAG_UNK08;
            }
            if (time == 106) {
                D_801A781C |= 2;
            }
            if (time >= 109) {
                colour = 0x2606060;
                value = (time - 109) << 8;
                gte_SetFarColor(0, 0, 0);
                gte_ldrgb(&colour);
                gte_lddp(value);
                gte_dpcs();
                gte_strgb(&D_801A7748.unk028);
            }
        }
        arg0->unkC++;
        if (arg0->unkC >= 526) {
            D_801A781C |= 1;
            return 2;
        }
    }
    return 0;
}

static s32 func_80199A6C(D_801A76E8_Node *arg0) {
    D_801A7828.flags = D_801A7748.flags;
    if (!(D_801A7748.flags & BATTLE_SLOT_FLAG_UNK04)) {
        D_801A7828.mtx = D_801A7748.mtx;
        D_801A7828.unk028.word = D_801A7748.unk028.word;
        func_80191FF8(&D_801A7828, &D_801A7728);
        func_80191FF8(&D_801A7748, &D_801A7728);
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (!(D_801A7748.flags & BATTLE_SLOT_FLAG_UNK08)) {
        func_80191F84(&D_801A7828);
        func_80191F84(&D_801A7748);
    }
    arg0->unkC++;
    return (arg0->unkC >= 526) * 2;
}

static s32 func_80199B90(D_801A7688_Node *arg0) {
    s32 time;

    CompMatrix(&D_800F02C8, &D_801A7708, &D_801A7728);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        if ((D_800EEC5C & BATTLE_STATE_UNK001) || func_800C5490() < 0) {
            return 0;
        }
    }
    if (arg0->unkC == 0) {
        func_8019324C(D_801A662C, &D_801A7708, &D_801A7748);
        func_800C49A8(D_801A7BA0, &D_801A7824);
        D_801A7820 = startVibration(D_801A5F90, 1, 0x80);
    }
    time = arg0->unkC;
    if (time < 52) {
        if (time == 2) {
            func_800C4764(D_801A60C8, 0, 0x80);
            func_800C52D0(0x2C1, D_801A76F8 + 0x11000);
        }
        if (time == 16) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800BB084(D_801A76F8 + 0x11000);
            func_800C52D0(0x2C2, D_801A76F8);
        }
        if (time == 0) {
            func_80195BE0(func_80195E38);
        }
        if (time == 11) {
            func_80196044();
            func_80195C8C();
        }
        if (time == 24) {
            func_801964E4();
        }
        if (time == 32) {
            func_801966EC();
        }
    } else if ((time -= 52) < 20) {
        if (time == 0) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_80195C0C(func_80199A6C);
            func_80195BE0(func_801995A4);
            func_80195BE0(func_801993B4);
        }
    } else if ((time -= 20) < 20) {
        if (time == 0) {
            func_80195BE0(func_80196798);
        }
    } else if ((time -= 20) < 9) {
        if (time == 4) {
            func_800C4A00(0x80, 0, 0x60);
        }
        if (time == 0) {
            func_80195C5C();
        }
    } else if ((time -= 9) < 51) {
        if (time == 0) {
            func_800C52D0(0x2C3, D_801A76F8 + 0x11000);
        }
        if (time == 14) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800BB084(D_801A76F8 + 0x11000);
        }
        if (time == 15) {
            func_800C52D0(0x2C4, D_801A76F8 + 0x11000);
        }
        if (time == 25) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800BB084(D_801A76F8 + 0x11000);
        }
    } else if ((time -= 51) < 45) {
        if (time == 0) {
            func_800C52D0(0x2C5, D_801A7BA0);
        }
        if (time == 10) {
            if (func_800C5490() < 0) {
                return 0;
            }
            func_800C49A8(D_801A7BA0, &D_801A7824);
        }
        if (time == 0) {
            func_800AB3FC(D_801A683C, 0, 45);
        }
    } else if ((time -= 45) < 165) {
        if (time == 20) {
            func_800AB3FC(D_801A683C, 1, 45);
            D_801A7748.flags |= BATTLE_SLOT_FLAG_UNK08;
        }
        if (time == 65) {
            D_801A7748.flags &= ~BATTLE_SLOT_FLAG_UNK08;
        }
        if (time == 85) {
            func_800AB3FC(D_801A683C, 2, 45);
            D_801A7748.flags |= BATTLE_SLOT_FLAG_UNK08;
        }
        if (time == 130) {
            D_801A7748.flags &= ~BATTLE_SLOT_FLAG_UNK08;
        }
        if (time == 150) {
            func_800AB3FC(D_801A683C, 3, 15);
        }
    } else if ((time -= 165) < 21) {
        if (time == 4) {
            func_800C4764(D_801A62A4, 0, 0x80);
        }
        if (time == 14) {
            func_800C4A00(0x80, 0, 0x60);
        }
        if (time == 0) {
            D_801A7748.flags &= ~BATTLE_SLOT_FLAG_UNK08;
        }
        if (time >= 8 && time < 12) {
            D_801A781C |= 4;
        } else {
            D_801A781C &= ~4;
        }
    } else if ((time -= 21) < 18) {
        if (time == 0) {
            func_800C2AB0(&D_800EF2D0[D_801A683C], 0x37);
            D_800EF2D0[D_801A683C].flags |= BATTLE_SLOT_FLAG_UNK20;
            func_80198F44();
        }
    } else if ((time -= 18) < 22) {
        if (time == 0) {
            func_80195BE0(func_80198FC0);
            func_800AB3FC(D_801A683C, 5, 20);
        }
    } else if ((time -= 22) < 156) {
        if (time == 136) {
            func_800C4764(D_801A63FC, 0, 0x80);
        }
        if (time == 81) {
            func_800AB3FC(D_801A683C, 6, 45);
        }
        if (time == 153 && isVibrationPlaying(D_801A7820)) {
            stopVibration(D_801A7820);
        }
    }
    if (arg0->unkC == 383) {
        func_800BFE1C((SubEntry *)D_801A6838->anims->parts);
    }
    arg0->unkC++;
    if (arg0->unkC < 580) {
        return 0;
    }
    func_80195BE0(func_80199540);
    func_800C2AB0(&D_800EF2D0[D_801A683C], 1);
    D_800EF2D0[D_801A683C].flags |= BATTLE_SLOT_FLAG_UNK04;
    return 2;
}

static s32 func_8019A2A8(D_801A6848_Node *arg0) {
    s32 running;

    running = func_800B2B68(&D_801A7688) | func_800B2B68(&D_801A76E8);
    arg0->unkC++;
    return running == 0 ? 2 : 0;
}
