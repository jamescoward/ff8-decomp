/**
 * @file effect_200.c
 * @brief No Mercy
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_200.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object14.h"
#include "effect/lib/emit_mode.h"
#include "effect/gte_func_801ABBD8.h"
#include "psxsdk/libcd.h"
#include "psxsdk/libc.h"
#include "psxsdk/inline_c.h"

extern void *D_801B52B8;

extern s32 D_801B3D4C;

extern func_800B2A84_List D_801B3D74;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801B3D74_Node;

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ s32 *unk4;
    /** 0x08 */ u8 unk8;
    /** 0x09 */ u8 unk9;
    /** 0x0A */ u8 unkA;
    /** 0x0B */ u8 padB[0xC - 0xB];
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ RECT unk18;
    /** 0x20 */ s32 unk20;
    /** 0x24 */ s32 *unk24;
    /** 0x28 */ s32 unk28;
    /** 0x2C */ u8 pad2C[0x30 - 0x2C];
    /** 0x30 */ s32 unk30;
    /** 0x34 */ s32 unk34;
    /** 0x38 */ u8 pad38[0x5C - 0x38];
    /** 0x5C */ s32 unk5C;
    /** 0x60 */ s32 unk60;
    /** 0x64 */ s32 unk64;
    /** 0x68 */ s32 unk68;
    /** 0x6C */ s32 unk6C;
    /** 0x70 */ s32 unk70;
    /** 0x74 */ u32 unk74;
    /** 0x78 */ u32 unk78;
} func_801A1920_arg0;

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
} func_801A1920_prim;

extern s16 D_801B7252[];

extern u8 *D_801B52B4;

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801A6E20_unk078;

static void func_801A6D68(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s16 *unk14;
    /** 0x18 */ MATRIX *unk18;
    /** 0x1C */ BattleEffectSlot *unk1C;
} func_801A41D0_arg0;

s32 func_801A41D0(func_801A41D0_arg0 *arg0);

extern s32 D_801B7358;

extern func_800B2A84_List D_801B52A4;
extern s32 D_801B3C80[7];
extern EffectAnimSet *D_801B3D44;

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
} D_801B52A4_Node;

#define D_801B5344_COUNT 6

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
} D_801B5344_Node;

extern D_801B5344_Node D_801B5344[D_801B5344_COUNT];

s32 func_801A6EEC(D_801B52A4_Node *arg0);
s32 func_801A8B04(D_801B52A4_Node *arg0);
s32 func_801A75A8(D_801B52A4_Node *arg0);
s32 func_801A8928(D_801B52A4_Node *arg0);
s32 func_801A5A1C(D_801B52A4_Node *arg0);
s32 func_801A5E90(D_801B52A4_Node *arg0);

static s32 func_801AAE7C(D_801B52A4_Node *arg0);
static void func_801A7558(void);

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
} func_801A0770_packet;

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
} func_801A0D70_packet;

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
} func_801A12B8_packet;

static func_801A1920_prim *func_801A0268(func_801A1920_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1920_prim *arg3);
static func_801A1920_prim *func_801A0770(func_801A1920_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1920_prim *arg3);
static func_801A1920_prim *func_801A0D70(func_801A1920_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1920_prim *arg3);
static func_801A1920_prim *func_801A12B8(func_801A1920_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1920_prim *arg3);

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
} func_801A3E10_arg0; /* 0x6C */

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
} func_801A21C0_prim; /* 0x20 */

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
} func_801A2554_prim; /* 0x28 */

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
} func_801A32F0_prim; /* 0x28 */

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
} func_801A3800_prim; /* 0x34 */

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
} D_801B7274_Struct;

extern D_801B7274_Struct D_801B7274;
extern D_801B7274_Struct D_801B72E4;
extern D_801B7274_Struct *D_801B7350;
extern D_801B7274_Struct *D_801B7354;
extern SVECTOR D_801B735C;
extern SVECTOR D_801B7364;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ VECTOR unk10;
    /** 0x20 */ func_800C71D8_arg1 unk20;
} func_801A41D0_work;

// Bits of a command word of the script func_801A41D0 runs.
#define FUNC_801A41D0_FLAG_40 0x40
#define FUNC_801A41D0_FLAG_80 0x80

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ u16 x1;
    /** 0x0E */ u16 y1;
    /** 0x10 */ u16 x2;
    /** 0x12 */ u16 y2;
} func_801A1BB8_prim; /* 0x14 */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ u16 x1;
    /** 0x0E */ u16 y1;
    /** 0x10 */ u16 x2;
    /** 0x12 */ u16 y2;
    /** 0x14 */ u16 x3;
    /** 0x16 */ u16 y3;
} func_801A1E90_prim; /* 0x18 */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb0;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ u32 rgb1;
    /** 0x10 */ u16 x1;
    /** 0x12 */ u16 y1;
    /** 0x14 */ u32 rgb2;
    /** 0x18 */ u16 x2;
    /** 0x1A */ u16 y2;
} func_801A2944_prim; /* 0x1C */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb0;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ u32 rgb1;
    /** 0x10 */ u16 x1;
    /** 0x12 */ u16 y1;
    /** 0x14 */ u32 rgb2;
    /** 0x18 */ u16 x2;
    /** 0x1A */ u16 y2;
    /** 0x1C */ u32 rgb3;
    /** 0x20 */ u16 x3;
    /** 0x22 */ u16 y3;
} func_801A2DA0_prim; /* 0x24 */

extern BattleSpriteAnim D_801B32E8;
extern BattleSpriteAnim D_801B3494;
extern BattleSpriteAnim D_801B3640;

void *func_801A2944(func_801A3E10_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
void *func_801A32F0(func_801A3E10_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

#define D_801B5674_COUNT 100

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ u8 pad16[0x18 - 0x16];
} D_801B5674_Entry;

#define D_801B5FD4_UNK30_COUNT 64

typedef struct {
    /** 0x000 */ SVECTOR unk0[2];
    /** 0x010 */ SVECTOR unk10[4];
    /** 0x030 */ SVECTOR unk30[D_801B5FD4_UNK30_COUNT];
    /** 0x230 */ MATRIX unk230;
} D_801B5FD4_Entry;

// BattleEffectSlot has three halfwords and padding at 0x0C, which func_801A0000 copies as one SVECTOR.
typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ u8 pad14[0x9C - 0x14];
} func_801A0000_slot;

#define FUNC_801A69D8_POINTS 17

typedef struct {
    /** 0x000 */ float unk0[FUNC_801A69D8_POINTS];
    /** 0x044 */ float unk44[FUNC_801A69D8_POINTS];
    /** 0x088 */ float unk88[FUNC_801A69D8_POINTS];
    /** 0x0CC */ float unkCC[49];
} func_801A69D8_work;

typedef struct {
    /** 0x00 */ u8 pad0[0x8];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u8 pad18[0x1C - 0x18];
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ SVECTOR unk28;
    /** 0x30 */ VECTOR unk30;
} func_801A6EEC_work;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ MATRIX unk28;
    /** 0x48 */ VECTOR unk48;
    /** 0x58 */ u8 pad58[0x68 - 0x58];
} func_801A7ADC_work;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ VECTOR unk28;
    /** 0x38 */ VECTOR unk38;
} func_801A8400_work;

#define FUNC_801A6EEC_COUNT 32

extern func_800B3B54_arg2 D_801AAFD4;
extern BattleSpriteAnim D_801AD5FC;
extern BattleSpriteAnim D_801AD740;
extern BattleSpriteAnim D_801ADAA0;
extern s32 D_801ADC18[];
extern s32 D_801AF398[];
extern s32 D_801AFA70[];
extern s32 D_801B0AE8[];
extern s32 D_801B1170[];
extern s32 D_801B1E58[];
extern s32 D_801B20C8[];
extern s32 D_801B2378[];
extern s32 D_801B2B30[];
extern u8 D_801B37EC[];
extern u8 D_801B38C8[];
extern VECTOR D_801B3C50;
extern u32 D_801B3C60[];
extern s16 D_801B3C9C[];
extern s32 D_801B3D48;
extern u8 D_801B3D54[];
extern u8 D_801B3D84[];
extern SVECTOR D_801B52BC;
extern SVECTOR D_801B52C4;
extern SVECTOR D_801B52CC;
extern MATRIX D_801B52D4;
extern MATRIX D_801B52F4;
extern SVECTOR D_801B5314;
extern struct EffectMesh D_801B5324;
extern SVECTOR D_801B53C4[];
extern SVECTOR D_801B5404[];
extern SVECTOR D_801B5444[];
extern SVECTOR D_801B5544[];
extern SVECTOR D_801B5644;
extern SVECTOR D_801B564C;
extern VECTOR D_801B5654;
extern VECTOR D_801B5664;
extern D_801B5674_Entry D_801B5674[D_801B5674_COUNT];
extern D_801B5FD4_Entry D_801B5FD4[];
extern u8 D_801B736C[];

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0);
static s32 func_801A5120(D_801B52A4_Node *arg0);
static s32 func_801A52A8(D_801B52A4_Node *arg0);
static s32 func_801AA8CC(D_801B52A4_Node *arg0);
static s32 func_801AAEE0(D_801B3D74_Node *arg0);

#ifdef NON_MATCHING
func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    VECTOR dir;
    VECTOR axis;
    D_801B3D74_Node *root;
    D_801B52A4_Node *task;
    s32 i; // also holds the angle, which the match needs

    D_801B52B4 = D_801B736C;
    D_801B3D44 = arg0;
    D_801B3D48 = arg0->anims->parts->half[0].unk0;
    D_801B3D4C = arg0->slot;
    func_800B2A00(&D_801B3D74, D_801B3D54, sizeof(D_801B3D74_Node), 2);
    root = func_800B2A84(&D_801B3D74, func_801AAEE0);
    root->unkC = 0;
    func_800B2A00(&D_801B52A4, D_801B3D84, sizeof(D_801B52A4_Node), 150);
    task = func_800B2A84(&D_801B52A4, func_801AA8CC);
    task->unkC = 0;
    for (i = 0; i < D_801B5674_COUNT; i++) {
        D_801B5674[i].unk0 = 0;
    }
    func_800BB084(D_801B736C);
    D_801B5314 = ((func_801A0000_slot *)D_800EF2D0)[D_801B3D4C].unkC;
    func_800B3960(&D_800EF2D0[D_801B3D4C], 0xF1, 0, &D_801B52C4);
    func_800B37E0(D_801B3D44->unk002, &D_801B52CC);
    dir.vx = D_801B52CC.vx - D_801B52C4.vx;
    dir.vy = 0;
    dir.vz = D_801B52CC.vz - D_801B52C4.vz;
    VectorNormal(&dir, &dir);
    i = func_800C6EAC(&D_801B3C50, &dir, &axis);
    func_800C6F88(i, &D_801B52D4, &axis);
    D_801B52D4.t[0] = D_801B52C4.vx;
    D_801B52D4.t[1] = 0;
    D_801B52D4.t[2] = D_801B52C4.vz;
    if (axis.vy < 0) {
        i = -i;
    }
    D_800EF2D0[D_801B3D4C].facing = i;
    return &D_801B3D74;
}
#else
INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A0000);
#endif

static func_801A1920_prim *func_801A0268(func_801A1920_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1920_prim *arg3) {
    EffectEmitTexTri *tri;
    func_801A1920_prim *prim;
    s32 *cursor;
    s32 *verts;
    u32 colour;
    s32 width;
    s32 height;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk24;
    verts = arg0->unk4;
    prim = arg3;
    width = arg0->unk18.w;
    height = arg0->unk18.h;
    count = cursor[0];
    arg0->unk24 = cursor + 1;
    // after the count, the list at unk24 holds EffectEmitTexTri records
    tri = (EffectEmitTexTri *)arg0->unk24;
    for (i = 0; i < count; i++, tri++) {
        // The do/while (0) does nothing, but the compiled code only matches the original with it.
        do {
            gte_ldv3(&verts[tri->idx0], &verts[tri->idx1], &verts[(u16)tri->idx2uv2]);
        } while (0);
        gte_rtpt();
        setlen(prim, 9);
        colour = tri->colour;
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
        gte_stflg(&arg0->unk34);
        if (!(arg0->unk34 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            if (arg0->unk6C != 0) {
                arg0->unk5C = prim->unk10.byte[0] + arg0->unk6C;
                arg0->unk60 = prim->unk18.byte[0] + arg0->unk6C;
                arg0->unk64 = prim->unk20.byte[0] + arg0->unk6C;
                if (arg0->unk5C >= 256 || arg0->unk60 >= 256 || arg0->unk64 >= 256) {
                    arg0->unk5C -= width;
                    arg0->unk60 -= width;
                    arg0->unk64 -= width;
                } else if (arg0->unk5C < 0 || arg0->unk60 < 0 || arg0->unk64 < 0) {
                    arg0->unk5C += width;
                    arg0->unk60 += width;
                    arg0->unk64 += width;
                }
                prim->unk10.byte[0] = arg0->unk5C;
                prim->unk18.byte[0] = arg0->unk60;
                prim->unk20.byte[0] = arg0->unk64;
            }
            if (arg0->unk70 != 0) {
                arg0->unk5C = prim->unk10.byte[1] + arg0->unk70;
                arg0->unk60 = prim->unk18.byte[1] + arg0->unk70;
                arg0->unk64 = prim->unk20.byte[1] + arg0->unk70;
                if (arg0->unk5C >= 256 || arg0->unk60 >= 256 || arg0->unk64 >= 256) {
                    arg0->unk5C -= height;
                    arg0->unk60 -= height;
                    arg0->unk64 -= height;
                } else if (arg0->unk5C < 0 || arg0->unk60 < 0 || arg0->unk64 < 0) {
                    arg0->unk5C += height;
                    arg0->unk60 += height;
                    arg0->unk64 += height;
                }
                prim->unk10.byte[1] = arg0->unk5C;
                prim->unk18.byte[1] = arg0->unk60;
                prim->unk20.byte[1] = arg0->unk64;
            }
            reject = 0;
            gte_stopz(&arg0->unk28);
            if (arg0->unk28 != 0 && (arg0->unk28 >= 0 || (arg0->unk20 & EFFECT_EMIT_TWO_SIDED))) {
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
                    gte_stotz(&arg0->unk30);
                    if (arg0->unk20 & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&prim->unk8);
                        gte_lddp(arg0->unkC);
                        gte_dpcs();
                        gte_strgb(&prim->unk8);
                    }
                    prim->unk4 = arg0->unk74;
                    prim->unk24 = arg0->unk78;
                    addPrim(&arg1[arg0->unk30 >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk24 = (s32 *)tri;
    return prim;
}

static func_801A1920_prim *func_801A0770(func_801A1920_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1920_prim *arg3) {
    EffectEmitTexQuad *quad;
    func_801A0770_packet *prim;
    s32 *cursor;
    s32 *verts;
    u32 colour;
    u32 uv;
    s32 width;
    s32 height;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk24;
    verts = arg0->unk4;
    prim = (func_801A0770_packet *)arg3; // the packet buffer holds every kind of packet
    width = arg0->unk18.w;
    height = arg0->unk18.h;
    count = cursor[0];
    arg0->unk24 = cursor + 1;
    // after the count, the list at unk24 holds EffectEmitTexQuad records
    quad = (EffectEmitTexQuad *)arg0->unk24;
    for (i = 0; i < count; i++, quad++) {
        gte_ldv3(&verts[quad->idx0], &verts[quad->idx1], &verts[quad->idx2]);
        gte_rtpt();
        setlen(prim, 11);
        colour = quad->colour;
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
        gte_stflg(&arg0->unk34);
        if (!(arg0->unk34 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            if (arg0->unk6C != 0) {
                arg0->unk5C = prim->unk10.byte[0] + arg0->unk6C;
                arg0->unk60 = prim->unk18.byte[0] + arg0->unk6C;
                arg0->unk64 = prim->unk20.byte[0] + arg0->unk6C;
                arg0->unk68 = prim->unk28.byte[0] + arg0->unk6C;
                if (arg0->unk5C >= 256 || arg0->unk60 >= 256 || arg0->unk64 >= 256 || arg0->unk68 >= 256) {
                    arg0->unk5C -= width;
                    arg0->unk60 -= width;
                    arg0->unk64 -= width;
                    arg0->unk68 -= width;
                } else if (arg0->unk5C < 0 || arg0->unk60 < 0 || arg0->unk64 < 0 || arg0->unk68 < 0) {
                    arg0->unk5C += width;
                    arg0->unk60 += width;
                    arg0->unk64 += width;
                    arg0->unk68 += width;
                }
                prim->unk10.byte[0] = arg0->unk5C;
                prim->unk18.byte[0] = arg0->unk60;
                prim->unk20.byte[0] = arg0->unk64;
                prim->unk28.byte[0] = arg0->unk68;
            }
            if (arg0->unk70 != 0) {
                arg0->unk5C = prim->unk10.byte[1] + arg0->unk70;
                arg0->unk60 = prim->unk18.byte[1] + arg0->unk70;
                arg0->unk64 = prim->unk20.byte[1] + arg0->unk70;
                arg0->unk68 = prim->unk28.byte[1] + arg0->unk70;
                if (arg0->unk5C >= 256 || arg0->unk60 >= 256 || arg0->unk64 >= 256 || arg0->unk68 >= 256) {
                    arg0->unk5C -= height;
                    arg0->unk60 -= height;
                    arg0->unk64 -= height;
                    arg0->unk68 -= height;
                } else if (arg0->unk5C < 0 || arg0->unk60 < 0 || arg0->unk64 < 0 || arg0->unk68 < 0) {
                    arg0->unk5C += height;
                    arg0->unk60 += height;
                    arg0->unk64 += height;
                    arg0->unk68 += height;
                }
                prim->unk10.byte[1] = arg0->unk5C;
                prim->unk18.byte[1] = arg0->unk60;
                prim->unk20.byte[1] = arg0->unk64;
                prim->unk28.byte[1] = arg0->unk68;
            }
            reject = 0;
            gte_stopz(&arg0->unk28);
            if (arg0->unk28 != 0 && (arg0->unk28 >= 0 || (arg0->unk20 & EFFECT_EMIT_TWO_SIDED))) {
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
                    gte_stotz(&arg0->unk30);
                    if (arg0->unk20 & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&prim->unk8);
                        gte_lddp(arg0->unkC);
                        gte_dpcs();
                        gte_strgb(&prim->unk8);
                    }
                    prim->unk4 = arg0->unk74;
                    prim->unk2C = arg0->unk78;
                    addPrim(&arg1[arg0->unk30 >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk24 = (s32 *)quad;
    return (func_801A1920_prim *)prim;
}

static func_801A1920_prim *func_801A0D70(func_801A1920_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1920_prim *arg3) {
    EffectEmitGouraudTexTri *tri;
    func_801A0D70_packet *prim;
    s32 *cursor;
    s32 *verts;
    u32 colour;
    s32 width;
    s32 height;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk24;
    verts = arg0->unk4;
    prim = (func_801A0D70_packet *)arg3; // the packet buffer holds both kinds of packet
    width = arg0->unk18.w;
    height = arg0->unk18.h;
    count = cursor[0];
    arg0->unk24 = cursor + 1;
    // after the count, the list at unk24 holds EffectEmitGouraudTexTri records
    tri = (EffectEmitGouraudTexTri *)arg0->unk24;
    for (i = 0; i < count; i++, tri++) {
        // The do/while (0) does nothing, but the compiled code only matches the original with it.
        do {
            gte_ldv3(&verts[tri->idx0], &verts[tri->idx1], &verts[(u16)tri->idx2uv2]);
        } while (0);
        gte_rtpt();
        setlen(prim, 11);
        colour = tri->colour0;
        prim->unk8 = colour;
        if (arg0->unk20 & EFFECT_EMIT_G_SEMITRANS) {
            prim->unk8 = colour | EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk20 & EFFECT_EMIT_G_OPAQUE) {
            prim->unk8 &= ~EFFECT_PRIM_CODE(2);
        }
        prim->unk10.word = tri->uv0;
        prim->unk1C.word = tri->uv1;
        prim->unk28.word = tri->idx2uv2 >> 16;
        gte_stflg(&arg0->unk34);
        if (!(arg0->unk34 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            if (arg0->unk6C != 0) {
                arg0->unk5C = prim->unk10.byte[0] + arg0->unk6C;
                arg0->unk60 = prim->unk1C.byte[0] + arg0->unk6C;
                arg0->unk64 = prim->unk28.byte[0] + arg0->unk6C;
                if (arg0->unk5C >= 256 || arg0->unk60 >= 256 || arg0->unk64 >= 256) {
                    arg0->unk5C -= width;
                    arg0->unk60 -= width;
                    arg0->unk64 -= width;
                } else if (arg0->unk5C < 0 || arg0->unk60 < 0 || arg0->unk64 < 0) {
                    arg0->unk5C += width;
                    arg0->unk60 += width;
                    arg0->unk64 += width;
                }
                prim->unk10.byte[0] = arg0->unk5C;
                prim->unk1C.byte[0] = arg0->unk60;
                prim->unk28.byte[0] = arg0->unk64;
            }
            if (arg0->unk70 != 0) {
                arg0->unk5C = prim->unk10.byte[1] + arg0->unk70;
                arg0->unk60 = prim->unk1C.byte[1] + arg0->unk70;
                arg0->unk64 = prim->unk28.byte[1] + arg0->unk70;
                if (arg0->unk5C >= 256 || arg0->unk60 >= 256 || arg0->unk64 >= 256) {
                    arg0->unk5C -= height;
                    arg0->unk60 -= height;
                    arg0->unk64 -= height;
                } else if (arg0->unk5C < 0 || arg0->unk60 < 0 || arg0->unk64 < 0) {
                    arg0->unk5C += height;
                    arg0->unk60 += height;
                    arg0->unk64 += height;
                }
                prim->unk10.byte[1] = arg0->unk5C;
                prim->unk1C.byte[1] = arg0->unk60;
                prim->unk28.byte[1] = arg0->unk64;
            }
            reject = 0;
            gte_stopz(&arg0->unk28);
            if (arg0->unk28 != 0 && (arg0->unk28 >= 0 || (arg0->unk20 & EFFECT_EMIT_G_TWO_SIDED))) {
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
                    gte_stotz(&arg0->unk30);
                    if (arg0->unk20 & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&tri->colour1, &tri->colour2, &prim->unk8);
                        gte_lddp(arg0->unkC);
                        gte_dpct();
                        gte_strgb3(&prim->unk14, &prim->unk20, &prim->unk8);
                    } else {
                        prim->unk14 = tri->colour1;
                        prim->unk20 = tri->colour2;
                    }
                    prim->unk4 = arg0->unk74;
                    prim->unk2C = arg0->unk78;
                    addPrim(&arg1[arg0->unk30 >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk24 = (s32 *)tri;
    return (func_801A1920_prim *)prim;
}

static func_801A1920_prim *func_801A12B8(func_801A1920_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1920_prim *arg3) {
    EffectEmitGouraudTexQuad *quad;
    func_801A12B8_packet *prim;
    s32 *cursor;
    s32 *verts;
    u32 colour;
    u32 uv;
    s32 width;
    s32 height;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk24;
    verts = arg0->unk4;
    prim = (func_801A12B8_packet *)arg3; // the packet buffer holds every kind of packet
    width = arg0->unk18.w;
    height = arg0->unk18.h;
    count = cursor[0];
    arg0->unk24 = cursor + 1;
    // after the count, the list at unk24 holds EffectEmitGouraudTexQuad records
    quad = (EffectEmitGouraudTexQuad *)arg0->unk24;
    for (i = 0; i < count; i++, quad++) {
        gte_ldv3(&verts[quad->idx0], &verts[quad->idx1], &verts[quad->idx2]);
        gte_rtpt();
        setlen(prim, 14);
        colour = quad->colour0;
        prim->unk8 = colour;
        if (arg0->unk20 & EFFECT_EMIT_G_SEMITRANS) {
            prim->unk8 = colour | EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk20 & EFFECT_EMIT_G_OPAQUE) {
            prim->unk8 &= ~EFFECT_PRIM_CODE(2);
        }
        prim->unk10.word = quad->uv0;
        prim->unk1C.word = quad->uv1;
        uv = quad->uv23;
        prim->unk28.word = uv;
        prim->unk34.word = uv >> 16;
        gte_stflg(&arg0->unk34);
        if (!(arg0->unk34 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            if (arg0->unk6C != 0) {
                arg0->unk5C = prim->unk10.byte[0] + arg0->unk6C;
                arg0->unk60 = prim->unk1C.byte[0] + arg0->unk6C;
                arg0->unk64 = prim->unk28.byte[0] + arg0->unk6C;
                arg0->unk68 = prim->unk34.byte[0] + arg0->unk6C;
                if (arg0->unk5C >= 256 || arg0->unk60 >= 256 || arg0->unk64 >= 256 || arg0->unk68 >= 256) {
                    arg0->unk5C -= width;
                    arg0->unk60 -= width;
                    arg0->unk64 -= width;
                    arg0->unk68 -= width;
                } else if (arg0->unk5C < 0 || arg0->unk60 < 0 || arg0->unk64 < 0 || arg0->unk68 < 0) {
                    arg0->unk5C += width;
                    arg0->unk60 += width;
                    arg0->unk64 += width;
                    arg0->unk68 += width;
                }
                prim->unk10.byte[0] = arg0->unk5C;
                prim->unk1C.byte[0] = arg0->unk60;
                prim->unk28.byte[0] = arg0->unk64;
                prim->unk34.byte[0] = arg0->unk68;
            }
            if (arg0->unk70 != 0) {
                arg0->unk5C = prim->unk10.byte[1] + arg0->unk70;
                arg0->unk60 = prim->unk1C.byte[1] + arg0->unk70;
                arg0->unk64 = prim->unk28.byte[1] + arg0->unk70;
                arg0->unk68 = prim->unk34.byte[1] + arg0->unk70;
                if (arg0->unk5C >= 256 || arg0->unk60 >= 256 || arg0->unk64 >= 256 || arg0->unk68 >= 256) {
                    arg0->unk5C -= height;
                    arg0->unk60 -= height;
                    arg0->unk64 -= height;
                    arg0->unk68 -= height;
                } else if (arg0->unk5C < 0 || arg0->unk60 < 0 || arg0->unk64 < 0 || arg0->unk68 < 0) {
                    arg0->unk5C += height;
                    arg0->unk60 += height;
                    arg0->unk64 += height;
                    arg0->unk68 += height;
                }
                prim->unk10.byte[1] = arg0->unk5C;
                prim->unk1C.byte[1] = arg0->unk60;
                prim->unk28.byte[1] = arg0->unk64;
                prim->unk34.byte[1] = arg0->unk68;
            }
            reject = 0;
            gte_stopz(&arg0->unk28);
            if (arg0->unk28 != 0 && (arg0->unk28 >= 0 || (arg0->unk20 & EFFECT_EMIT_G_TWO_SIDED))) {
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
                    gte_stotz(&arg0->unk30);
                    if (arg0->unk20 & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&quad->colour1, &quad->colour2, &quad->colour3);
                        gte_lddp(arg0->unkC);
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
                    prim->unk4 = arg0->unk74;
                    prim->unk38 = arg0->unk78;
                    addPrim(&arg1[arg0->unk30 >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk24 = (s32 *)quad;
    return (func_801A1920_prim *)prim;
}

static func_801A1920_prim *func_801A1920(func_801A1920_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1920_prim *arg3) {
    RECT rect;

    arg0->unk4 = arg0->unk0 + 2;
    arg0->unk24 = (s32 *)((u8 *)arg0->unk0 + arg0->unk0[0]); // the first word is an offset in bytes
    rect.x = rect.y = 0;
    rect.w = rect.h = 0;
    arg0->unk74 = _get_tw(&arg0->unk18);
    arg0->unk78 = _get_tw(&rect);
    arg0->unk6C = arg0->unk10 % arg0->unk18.w;
    arg0->unk70 = arg0->unk14 % arg0->unk18.h;
    gte_SetFarColor(arg0->unk8, arg0->unk9, arg0->unkA);
    arg0->unk24 += 2;
    if (*arg0->unk24 != 0) {
        arg3 = func_801A0268(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A0770(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    arg0->unk24 += 2;
    if (*arg0->unk24 != 0) {
        arg3 = func_801A0D70(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A12B8(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    return arg3;
}

static void *func_801A1BB8(func_801A3E10_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitTri *tri;
    func_801A1BB8_prim *prim;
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
    tri = (EffectEmitTri *)next;
    if (count > 0) {
        do {
            do {
                gte_ldv3(&verts[tri->idx0], &verts[tri->idx1],
                         &verts[tri->idx2]);
            } while (0);
            gte_rtpt();
            setlen(prim, 4);
            colour = arg0->unk20 | EFFECT_PRIM_CODE(0x20);
            prim->rgb = colour;
            if (arg0->unk1C & EFFECT_EMIT_SEMITRANS) {
                prim->rgb = colour | EFFECT_PRIM_CODE(2);
            }
            if (arg0->unk1C & EFFECT_EMIT_OPAQUE) {
                prim->rgb &= ~EFFECT_PRIM_CODE(2);
            }
            gte_stflg(&arg0->unk34);
            if (!(arg0->unk34 & EFFECT_GTE_OUT_OF_RANGE)) {
                gte_nclip();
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

static void *func_801A1E90(func_801A3E10_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitQuad *quad;
    func_801A1E90_prim *prim;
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
    quad = (EffectEmitQuad *)next;
    if (count > 0) {
        do {
            gte_ldv3(&verts[quad->idx0], &verts[quad->idx1],
                     &verts[quad->idx2]);
            gte_rtpt();
            setlen(prim, 5);
            colour = arg0->unk20 | EFFECT_PRIM_CODE(0x28);
            prim->rgb = colour;
            if (arg0->unk1C & EFFECT_EMIT_SEMITRANS) {
                prim->rgb = colour | EFFECT_PRIM_CODE(2);
            }
            if (arg0->unk1C & EFFECT_EMIT_OPAQUE) {
                prim->rgb &= ~EFFECT_PRIM_CODE(2);
            }
            gte_stflg(&arg0->unk34);
            if (!(arg0->unk34 & EFFECT_GTE_OUT_OF_RANGE)) {
                gte_nclip();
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

static void *func_801A21C0(func_801A3E10_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitTexTri *tri;
    func_801A21C0_prim *prim;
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

static void *func_801A2554(func_801A3E10_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitTexQuad *quad;
    func_801A2554_prim *prim;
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
void *func_801A2944(func_801A3E10_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudTri *tri;
    func_801A2944_prim *prim;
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
    tri = (EffectEmitGouraudTri *)next;
    if (count > 0) {
        do {
            do {
                gte_ldv3(&verts[tri->idx0], &verts[tri->idx1],
                         &verts[tri->idx2]);
            } while (0);
            gte_rtpt();
            setlen(prim, 6);
            colour = tri->colour0;
            *(u32 *)&arg0->unk5C[0] = colour;
            if (arg0->unk1C & EFFECT_EMIT_G_SEMITRANS) {
                *(u32 *)&arg0->unk5C[0] = colour | EFFECT_PRIM_CODE(2);
            }
            if (arg0->unk1C & EFFECT_EMIT_G_OPAQUE) {
                *(u32 *)&arg0->unk5C[0] &= ~EFFECT_PRIM_CODE(2);
            }
            *(u32 *)&arg0->unk5C[1] = tri->colour1;
            *(u32 *)&arg0->unk5C[2] = tri->colour2;
            gte_stflg(&arg0->unk34);
            if (!(arg0->unk34 & EFFECT_GTE_OUT_OF_RANGE)) {
                gte_nclip();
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
INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A2944);
#endif

static void *func_801A2DA0(func_801A3E10_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudQuad *quad;
    func_801A2DA0_prim *prim;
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
    quad = (EffectEmitGouraudQuad *)next;
    if (count > 0) {
        do {
            gte_ldv3(&verts[quad->idx0], &verts[quad->idx1],
                     &verts[quad->idx2]);
            gte_rtpt();
            setlen(prim, 8);
            colour = quad->colour0;
            *(u32 *)&arg0->unk5C[0] = colour;
            if (arg0->unk1C & EFFECT_EMIT_G_SEMITRANS) {
                *(u32 *)&arg0->unk5C[0] = colour | EFFECT_PRIM_CODE(2);
            }
            if (arg0->unk1C & EFFECT_EMIT_G_OPAQUE) {
                *(u32 *)&arg0->unk5C[0] &= ~EFFECT_PRIM_CODE(2);
            }
            *(u32 *)&arg0->unk5C[1] = quad->colour1;
            *(u32 *)&arg0->unk5C[2] = quad->colour2;
            *(u32 *)&arg0->unk5C[3] = quad->colour3;
            gte_stflg(&arg0->unk34);
            if (!(arg0->unk34 & EFFECT_GTE_OUT_OF_RANGE)) {
                gte_nclip();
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

#ifdef NON_MATCHING
void *func_801A32F0(func_801A3E10_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudTexTri *tri;
    func_801A32F0_prim *prim;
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
            gte_ldv3(&verts[tri->idx0], &verts[tri->idx1],
                     &verts[(u16)tri->idx2uv2]);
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
INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A32F0);
#endif

static void *func_801A3800(func_801A3E10_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudTexQuad *quad;
    func_801A3800_prim *prim;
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

void *func_801A3E10(func_801A3E10_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    if (!(arg0->unk1C & EFFECT_EMIT_UNK2000)) {
        arg0->unk4 = (u32 *)(arg0->unk0 + 2);
    }
    arg0->unk24 = (s32 *)((u8 *)arg0->unk0 + arg0->unk0[0]);
    if (!(arg0->unk1C & EFFECT_EMIT_UNK1000)) {
        arg0->unk18 = 0;
    }
    gte_SetFarColor(arg0->unk8.r, arg0->unk8.g, arg0->unk8.b);
    if (*arg0->unk24 != 0) {
        arg3 = func_801A1BB8(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A1E90(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A21C0(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A2554(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A2944(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A2DA0(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A32F0(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A3800(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    return arg3;
}

static s32 func_801A4054(s16 **arg0) {
    s32 value;

    value = *(*arg0)++;
    if (value < 0) {
        value = D_801B7252[-value];
    }
    return value;
}

void func_801A4088(s16 **arg0, SVECTOR *arg1) {
    arg1->vx = *(*arg0)++ * D_801B7358;
    arg1->vy = *(*arg0)++;
    arg1->vz = *(*arg0)++;
}

s32 func_801A40D8(s32 arg0, s32 arg1) {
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

s32 func_801A41D0(func_801A41D0_arg0 *arg0) {
    MATRIX m;
    VECTOR unused; // never used, but the stack frame only has the original's size with it
    func_801A41D0_work *work;
    SVECTOR *other;
    VECTOR *delta;
    func_800C71D8_arg1 *points;
    s32 i;
    s32 count;
    s32 value;
    u16 command;

    work = func_800B3698(sizeof(func_801A41D0_work));
    other = &work->unk8;
    delta = &work->unk10;
    points = &work->unk20;
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        if (arg0->unkC == 0) {
            D_801B7274.unk2 = D_801B72E4.unk2 = 0;
        }
        while (D_801B7274.unk2 == 0 || D_801B72E4.unk2 == 0) {
            command = *arg0->unk14++;
            if (command & FUNC_801A41D0_FLAG_40) {
                D_801B7350 = &D_801B7274;
                D_801B7354 = &D_801B72E4;
            } else {
                D_801B7350 = &D_801B72E4;
                D_801B7354 = &D_801B7274;
            }
            D_801B7350->unk0 = command & ~(FUNC_801A41D0_FLAG_40 | FUNC_801A41D0_FLAG_80);
            switch (D_801B7350->unk0) {
            case 0:
                D_801B7350->unk2 = func_801A4054(&arg0->unk14);
                break;
            case 1:
                func_801A4088(&arg0->unk14, &D_801B7350->unk10);
                break;
            case 2:
                D_801B7350->unk2 = func_801A4054(&arg0->unk14);
                func_801A4088(&arg0->unk14, &work->unk0);
                D_801B7350->unk20.vx = (work->unk0.vx - D_801B7350->unk10.vx) / D_801B7350->unk2;
                D_801B7350->unk20.vy = (work->unk0.vy - D_801B7350->unk10.vy) / D_801B7350->unk2;
                D_801B7350->unk20.vz = (work->unk0.vz - D_801B7350->unk10.vz) / D_801B7350->unk2;
                break;
            case 3:
                D_801B7350->unk2 = func_801A4054(&arg0->unk14);
                D_801B7350->unk28 = *arg0->unk14++;
                D_801B7350->unk8 = ONE / D_801B7350->unk2;
                D_801B7350->unk4 = 0;
                D_801B7350->unk18.vx = D_801B7350->unk10.vx;
                D_801B7350->unk18.vy = D_801B7350->unk10.vy;
                D_801B7350->unk18.vz = D_801B7350->unk10.vz;
                func_801A4088(&arg0->unk14, &work->unk0);
                D_801B7350->unk20.vx = work->unk0.vx - D_801B7350->unk10.vx;
                D_801B7350->unk20.vy = work->unk0.vy - D_801B7350->unk10.vy;
                D_801B7350->unk20.vz = work->unk0.vz - D_801B7350->unk10.vz;
                break;
            case 4:
                D_801B7350->unk2 = func_801A4054(&arg0->unk14);
                // The script word goes through i because the code doesn't match with another local.
                i = *arg0->unk14++;
                D_801B7350->unk28 = i & 0xFFF0;
                D_801B7350->unk2A = i & 0xF;
                D_801B7350->unk8 = ONE / D_801B7350->unk2;
                D_801B7350->unk4 = 0;
                D_801B7350->unk2C[0] = D_801B7350->unk10;
                for (i = 1; i <= D_801B7350->unk2A; i++) {
                    func_801A4088(&arg0->unk14, &D_801B7350->unk2C[i]);
                }
                break;
            case 5:
                work->unk0.vx = D_801B7354->unk10.vx - D_801B7350->unk10.vx;
                work->unk0.vy = D_801B7354->unk10.vy - D_801B7350->unk10.vy;
                work->unk0.vz = D_801B7354->unk10.vz - D_801B7350->unk10.vz;
                value = work->unk0.vx * work->unk0.vx + work->unk0.vy * work->unk0.vy + work->unk0.vz * work->unk0.vz;
                D_801B7350->unk4 = SquareRoot0(value);
                D_801B7350->unk18 = D_801B7350->unk10;
                D_801B7350->unk2 = func_801A4054(&arg0->unk14);
                func_801A4088(&arg0->unk14, &work->unk0);
                D_801B7350->unk20.vx = (work->unk0.vx - D_801B7350->unk10.vx) / D_801B7350->unk2;
                D_801B7350->unk20.vy = (work->unk0.vy - D_801B7350->unk10.vy) / D_801B7350->unk2;
                D_801B7350->unk20.vz = (work->unk0.vz - D_801B7350->unk10.vz) / D_801B7350->unk2;
                switch (D_801B7354->unk0) {
                case 2:
                    other->vx = D_801B7354->unk10.vx + D_801B7354->unk20.vx * D_801B7350->unk2;
                    other->vy = D_801B7354->unk10.vy + D_801B7354->unk20.vy * D_801B7350->unk2;
                    other->vz = D_801B7354->unk10.vz + D_801B7354->unk20.vz * D_801B7350->unk2;
                    break;
                case 3:
                    other->vx = D_801B7354->unk18.vx + D_801B7354->unk20.vx;
                    other->vy = D_801B7354->unk18.vy + D_801B7354->unk20.vy;
                    other->vz = D_801B7354->unk18.vz + D_801B7354->unk20.vz;
                    break;
                case 4:
                    *other = D_801B7350->unk2C[D_801B7350->unk2A];
                    break;
                default:
                    *other = D_801B7354->unk10;
                    break;
                }
                work->unk0.vx -= other->vx;
                work->unk0.vy -= other->vy;
                work->unk0.vz -= other->vz;
                value = work->unk0.vx * work->unk0.vx + work->unk0.vy * work->unk0.vy + work->unk0.vz * work->unk0.vz;
                D_801B7350->unk8 = (SquareRoot0(value) - D_801B7350->unk4) / D_801B7350->unk2;
                break;
            case 6:
                D_800FA500 = *arg0->unk14++;
                break;
            case 7:
                D_801B7350->unk2 = func_801A4054(&arg0->unk14);
                D_801B7350->unk4 = *arg0->unk14++ - D_800FA500;
                D_801B7350->unk28 = D_800FA500;
                D_801B7350->unk8 = D_801B7350->unk2;
                break;
            case 8:
                D_800F02A0 = *arg0->unk14++ * D_801B7358;
                break;
            case 9:
                D_801B7350->unk2 = func_801A4054(&arg0->unk14);
                D_801B7350->unk4 = *arg0->unk14++ * D_801B7358 - D_800F02A0;
                D_801B7350->unk28 = D_800F02A0;
                D_801B7350->unk8 = D_801B7350->unk2;
                break;
            case 10:
                D_801B7350->unk10 = (command & FUNC_801A41D0_FLAG_40) ? D_800E3D70 : D_800E3D78;
                TransposeMatrix(arg0->unk18, &m);
                D_801B7350->unk10.vx -= arg0->unk18->t[0];
                D_801B7350->unk10.vy -= arg0->unk18->t[1];
                D_801B7350->unk10.vz -= arg0->unk18->t[2];
                ApplyMatrixSV(&m, &D_801B7350->unk10, &D_801B7350->unk10);
                break;
            default:
                func_800B36B8(sizeof(func_801A41D0_work));
                return 2;
            }
        }
        D_801B7350 = &D_801B7274;
        D_801B7354 = &D_801B72E4;
        for (i = 0; i < 2; i++) {
            switch (D_801B7350->unk0) {
            case 0:
            case 1:
                break;
            case 2:
                D_801B7350->unk10.vx += D_801B7350->unk20.vx;
                D_801B7350->unk10.vy += D_801B7350->unk20.vy;
                D_801B7350->unk10.vz += D_801B7350->unk20.vz;
                break;
            case 3:
                D_801B7350->unk4 += D_801B7350->unk8;
                value = func_801A40D8(D_801B7350->unk4, D_801B7350->unk28);
                D_801B7350->unk10.vx = D_801B7350->unk18.vx + (D_801B7350->unk20.vx * value >> 12);
                D_801B7350->unk10.vy = D_801B7350->unk18.vy + (D_801B7350->unk20.vy * value >> 12);
                D_801B7350->unk10.vz = D_801B7350->unk18.vz + (D_801B7350->unk20.vz * value >> 12);
                break;
            case 4:
                D_801B7350->unk4 += D_801B7350->unk8;
                value = func_801A40D8(D_801B7350->unk4, D_801B7350->unk28);
                count = D_801B7350->unk2A + 1;
                func_800C7134(count, D_801B7350->unk2C, points->unk0);
                func_800C71D8(count, points, &D_801B7350->unk10, value);
                break;
            case 5:
                D_801B7350->unk18.vx += D_801B7350->unk20.vx;
                D_801B7350->unk18.vy += D_801B7350->unk20.vy;
                D_801B7350->unk18.vz += D_801B7350->unk20.vz;
                D_801B7350->unk4 += D_801B7350->unk8;
                delta->vx = D_801B7354->unk10.vx - D_801B7350->unk18.vx;
                delta->vy = D_801B7354->unk10.vy - D_801B7350->unk18.vy;
                delta->vz = D_801B7354->unk10.vz - D_801B7350->unk18.vz;
                VectorNormalS(delta, &work->unk0);
                D_801B7350->unk10.vx = D_801B7354->unk10.vx - (work->unk0.vx * D_801B7350->unk4 >> 12);
                D_801B7350->unk10.vy = D_801B7354->unk10.vy - (work->unk0.vy * D_801B7350->unk4 >> 12);
                D_801B7350->unk10.vz = D_801B7354->unk10.vz - (work->unk0.vz * D_801B7350->unk4 >> 12);
                break;
            case 7:
                count = D_801B7350->unk4 * (D_801B7350->unk8 - D_801B7350->unk2 + 1) / D_801B7350->unk8;
                D_800FA500 = D_801B7350->unk28 + count;
                break;
            case 9:
                count = D_801B7350->unk4 * (D_801B7350->unk8 - D_801B7350->unk2 + 1) / D_801B7350->unk8;
                D_800F02A0 = D_801B7350->unk28 + count;
                break;
            }
            D_801B7350->unk2--;
            D_801B7350 = &D_801B72E4;
            D_801B7354 = &D_801B7274;
        }
    }
    D_801B735C = D_800E3D70;
    D_801B7364 = D_800E3D78;
    ApplyMatrixSV(arg0->unk18, &D_801B7274.unk10, &work->unk0);
    work->unk0.vx += arg0->unk18->t[0];
    work->unk0.vy += arg0->unk18->t[1];
    work->unk0.vz += arg0->unk18->t[2];
    ApplyMatrixSV(arg0->unk18, &D_801B72E4.unk10, other);
    other->vx += arg0->unk18->t[0];
    other->vy += arg0->unk18->t[1];
    other->vz += arg0->unk18->t[2];
    D_800E3D70 = work->unk0;
    D_800E3D78 = *other;
    func_800B36B8(sizeof(func_801A41D0_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        // Returning here as well keeps the instructions the same as the original's.
        return 0;
    }
    return 0;
}

void func_801A50B0(s16 *arg0, MATRIX *arg1, BattleEffectSlot *arg2) {
    func_801A41D0_arg0 *task;

    task = func_800B2A84(&D_801B52A4, func_801A41D0);
    task->unkC = 0;
    task->unkE = 0;
    task->unk14 = arg0;
    task->unk18 = arg1;
    task->unk1C = arg2;
    D_801B7358 = 1;
}

static s32 func_801A5120(D_801B52A4_Node *arg0) {
    BattleSpritePrim *prim;
    void *head;
    u32 frame;

    if (arg0->unkE > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unkE--;
    } else {
        func_800C96E4(&arg0->unk10, arg0->unk20, -(arg0->unk20 >> 3));
        prim = func_800B3698(sizeof(BattleSpritePrim));
        prim->anim = func_800C94B8(5);
        prim->frame = 9 - arg0->unkC;
        prim->clutRow[0] = 4;
        prim->flags = BATTLE_SPRITE_FLAG_KEEP_CLUT0;
        head = D_801B52B8;
        D_801B52B8 = func_800C9E10(prim, D_800FA5E8->ot, 2, head);
        func_800B36B8(sizeof(BattleSpritePrim));
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        frame = (u16)arg0->unkC - 1;
        arg0->unk10.vx += arg0->unk18;
        arg0->unk18 -= arg0->unk18 >> 4;
        arg0->unkC = frame;
        arg0->unk10.vy += arg0->unk1A;
        arg0->unk1A += arg0->unk1A >> 4;
        arg0->unk10.vz += arg0->unk1C;
        arg0->unk1C -= arg0->unk1C >> 4;
        arg0->unk20 -= 0x40;
        // bit 15 is set once the counter wraps below zero; this moves it to bit 1, which reads as the 2 that ends the task.
        return (frame >> 14) & 2;
    }
    return 0;
}

static s32 func_801A52A8(D_801B52A4_Node *arg0) {
    BattleSpritePrim *prim;
    void **head;

    if (arg0->unkE > 0) {
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            arg0->unkE--;
        }
        return 0;
    }
    func_800C96E4(&arg0->unk10, arg0->unk1C, -(arg0->unk1C >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801B52B8; // going through a pointer is needed for the match
    prim->anim = &D_801B3640;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unk10.vy += arg0->unk10.pad;
        arg0->unk10.pad += arg0->unk10.pad >> 5;
        arg0->unk1C -= arg0->unk1C >> 6;
        arg0->unkC++;
        return (arg0->unkC > 15) * 2;
    }
    return 0;
}

static s32 func_801A53E0(D_801B52A4_Node *arg0) {
    BattleSpritePrim *prim;
    D_801B52A4_Node *spark;
    D_801B52A4_Node *ember;
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    s32 i;
    s32 shade;
    s16 frame;
    void *head;

    if (arg0->unkE > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unkE--;
        return 0;
    }
    func_800C96E4(&arg0->unk10, arg0->unk1C, -(arg0->unk1C >> 4));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801B32E8;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    head = D_801B52B8;
    D_801B52B8 = func_800C9E10(prim, D_800FA5E8->ot, 2, head);

    rot.vx = ONE / 4;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.pad;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = arg0->unk1C;
    scale.vz = ONE;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);

    // The height, its fraction of the range and the shade are one variable: split, the height takes a0 away from the prim below.
    shade = arg0->unk10.vy;
    if (shade < -2000) {
        shade = -2000;
    }
    shade = shade * ONE / -2000;
    shade = 160 - shade * 160 / ONE;
    prim->anim = &D_801B3494;
    prim->frame = arg0->unkC;
    prim->colour.b = shade;
    prim->colour.g = shade;
    prim->colour.r = shade;
    prim->flags = BATTLE_SPRITE_FLAG_COLOUR | BATTLE_SPRITE_FLAG_UV_INSET;
    head = D_801B52B8;
    D_801B52B8 = func_800C9E10(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        for (i = 0; i < 4; i++) {
            spark = func_800B2A84(&D_801B52A4, func_801A52A8);
            spark->unkC = 0;
            spark->unkE = i + rand() % 6;
            spark->unk10 = arg0->unk10;
            spark->unk10.vx += -150 + rand() % 300;
            spark->unk10.vy -= rand() % 100;
            spark->unk10.vz += -150 + rand() % 300;
            spark->unk10.pad = -(rand() % 30 + 20);
            spark->unk1C = rand() % 1280 + 2560;
        }
        for (i = 0; i < 10; i++) {
            ember = func_800B2A84(&D_801B52A4, func_801A5120);
            ember->unkC = rand() % 4 + 5;
            ember->unkE = i + rand() % 4;
            ember->unk10 = arg0->unk10;
            ember->unk10.vx += -200 + rand() % 400;
            ember->unk10.vy -= rand() % 200;
            ember->unk10.vz += -200 + rand() % 400;
            ember->unk18 = rand() % 80 - 40;
            ember->unk1A = -(rand() % 50 + 20);
            ember->unk1C = rand() % 80 - 40;
            ember->unk20 = rand() % 1536 + 2304;
        }
    }
    frame = arg0->unkC + 1;
    arg0->unkC = frame;
    return (frame > 15) * 2;
}

s32 func_801A5A1C(D_801B52A4_Node *arg0) {
    SVECTOR at;
    D_801B52A4_Node *next;
    D_801B52A4_Node *burst;
    EffectAnim *anims;
    EffectAnimSet *set;
    BattleEffectSlot *slots;
    s32 spread;
    s32 seat;
    s32 part;
    s32 slot;
    s32 i;
    s16 frame;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unk22 == 12) {
        anims = D_801B3D44->anims;
        seat = arg0->unkE + 1;
        if (seat <= anims->unk011) {
            if (anims[seat].unk010 >= 2) {
                next = func_800B2A84(&D_801B52A4, func_801A5A1C);
                next->unkC = 0;
                next->unkE = seat;
                next->unk22 = 0;
            } else {
                next = func_800B2A84(&D_801B52A4, func_801A5E90);
                set = D_801B3D44;
                next->unkC = 0;
                next->unkE = seat;
                // The wrap weights the entry offset's last use: unwrapped, seat takes s0 and the offset s1.
                do {
                    next->unk20 = set->anims[seat].parts->half[0].unk0;
                    next->unk22 = 0;
                } while (0);
            }
        }
    }
    arg0->unk22++;
    if (arg0->unkC == 1) {
        for (part = 0; part < D_801B3D44->anims[arg0->unkE].unk010; part++) {
            slot = D_801B3D44->anims[arg0->unkE].parts[part].half[0].unk0;
            slots = D_800EF2D0;
            spread = slots[slot].unk026 * 175 >> 8;
            if (spread > 1000) {
                spread = 1000;
            }
            func_800C6DEC(&slots[slot], &at);
            for (i = 0; i < 3; i++) {
                burst = func_800B2A84(&D_801B52A4, func_801A53E0);
                burst->unkC = 0;
                burst->unkE = i * 2 + rand() % 6;
                burst->unk10 = at;
                burst->unk10.vx += rand() % spread - (spread >> 1);
                burst->unk10.vy += rand() % spread - (spread >> 1);
                burst->unk10.vz += rand() % spread - (spread >> 1);
                burst->unk10.pad = D_800EF2D0[slot].unk024;
                if (burst->unk10.pad - 550 < burst->unk10.vy) {
                    burst->unk10.vy += -500 - rand() % 300;
                }
                burst->unk1C = rand() % 1536 + 3328;
            }
        }
    }
    frame = arg0->unkC + 1;
    arg0->unkC = frame;
    return (frame > 21) * 2;
}

s32 func_801A5E90(D_801B52A4_Node *arg0) {
    SVECTOR at;
    D_801B52A4_Node *next;
    D_801B52A4_Node *burst;
    EffectAnim *anims;
    EffectAnimSet *set;
    BattleEffectSlot *slots;
    s32 spread;
    s32 seat;
    s32 i;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unk22 == 12) {
        anims = D_801B3D44->anims;
        seat = arg0->unkE + 1;
        if (seat <= anims->unk011) {
            if (anims[seat].unk010 >= 2) {
                next = func_800B2A84(&D_801B52A4, func_801A5A1C);
                next->unkC = 0;
                next->unkE = seat;
                next->unk22 = 0;
            } else {
                next = func_800B2A84(&D_801B52A4, func_801A5E90);
                set = D_801B3D44;
                next->unkC = 0;
                next->unkE = seat;
                // The wrap weights the entry offset's last use: unwrapped, seat takes s0 and the offset s1.
                do {
                    next->unk20 = set->anims[seat].parts->half[0].unk0;
                    next->unk22 = 0;
                } while (0);
            }
        }
    }
    arg0->unk22++;
    if (D_801B3C80[arg0->unk20] == 0) {
        if (arg0->unkC == 0) {
            return 0;
        }
    } else if (arg0->unkC == 0) {
        D_801B3C80[arg0->unk20] = 0;
    }
    if (arg0->unkC == 1) {
        slots = D_800EF2D0;
        spread = slots[arg0->unk20].unk026 * 175 >> 8;
        if (spread > 1000) {
            spread = 1000;
        }
        func_800C6DEC(&slots[arg0->unk20], &at);
        for (i = 0; i < 4; i++) {
            burst = func_800B2A84(&D_801B52A4, func_801A53E0);
            burst->unkC = 0;
            burst->unkE = i * 2 + rand() % 6;
            burst->unk10 = at;
            burst->unk10.vx += rand() % spread - (spread >> 1);
            burst->unk10.vy += rand() % spread - (spread >> 1);
            burst->unk10.vz += rand() % spread - (spread >> 1);
            burst->unk10.pad = D_800EF2D0[arg0->unk20].unk024;
            if (burst->unk10.pad - 550 < burst->unk10.vy) {
                burst->unk10.vy += -500 - rand() % 300;
            }
            burst->unk1C = rand() % 1536 + 3328;
        }
    }
    arg0->unkC++;
    if (arg0->unkC <= 21) {
        return 0;
    }
    D_801B3C80[arg0->unk20] = 1;
    return 2;
}

void func_801A62D4(void) {
    D_801B52A4_Node *task;
    s32 i;

    for (i = 0; i < 7; i++) {
        D_801B3C80[i] = 1;
    }
    if (D_801B3D44->anims->unk010 >= 2) {
        task = func_800B2A84(&D_801B52A4, func_801A5A1C);
        task->unkC = 0;
        task->unkE = 0;
        task->unk22 = 0;
    } else {
        task = func_800B2A84(&D_801B52A4, func_801A5E90);
        task->unkC = 0;
        task->unkE = 0;
        task->unk20 = D_801B3D44->anims->parts->half[0].unk0;
        task->unk22 = 0;
    }
}

static void func_801A63A0(s32 (*arg0)(D_801B52A4_Node *)) {
    D_801B52A4_Node *task;

    task = func_800B2A84(&D_801B52A4, arg0);
    task->unkC = 0;
    task->unkE = 0;
}

static void func_801A63CC(MATRIX *arg0) {
    // The first eight elements are cleared as four packed words.
    *(s32 *)&arg0->m[0][0] = *(s32 *)&arg0->m[0][2] = *(s32 *)&arg0->m[1][1] = *(s32 *)&arg0->m[2][0] = 0;
    arg0->m[0][0] = arg0->m[1][1] = arg0->m[2][2] = ONE;
}

static void func_801A63F0(s32 arg0, float *arg1, float *arg2, float *arg3) {
    float *widths;
    float *slopes;
    float ratio;
    s32 i;

    widths = func_800B3698(FUNC_801A69D8_POINTS * sizeof(float));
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
    func_800B36B8(FUNC_801A69D8_POINTS * sizeof(float));
}

static void func_801A66D8(float *arg0, float *arg1, float *arg2, s16 arg3, s16 arg4, float *arg5) {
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

static void func_801A69D8(s32 arg0, SVECTOR *arg1, s32 arg2, SVECTOR *arg3) {
    func_801A69D8_work *work;
    s32 last;
    s32 i;

    work = func_800B3698(sizeof(func_801A69D8_work));
    last = arg0 - 1;
    for (i = 0; i < arg0; i++) {
        work->unk0[i] = i;
        work->unk44[i] = arg1[i].vx;
    }
    func_801A63F0(arg0, work->unk0, work->unk44, work->unk88);
    for (i = 0; i < last; i++) {
        func_801A66D8(work->unk0, work->unk44, work->unk88, i, arg2 / last + 1, &work->unkCC[arg2 / last * i]);
    }
    for (i = 0; i < arg2; i++) {
        arg3[i].vx = work->unkCC[i];
    }
    for (i = 0; i < arg0; i++) {
        work->unk44[i] = arg1[i].vy;
    }
    func_801A63F0(arg0, work->unk0, work->unk44, work->unk88);
    for (i = 0; i < last; i++) {
        func_801A66D8(work->unk0, work->unk44, work->unk88, i, arg2 / last + 1, &work->unkCC[arg2 / last * i]);
    }
    for (i = 0; i < arg2; i++) {
        arg3[i].vy = work->unkCC[i];
    }
    for (i = 0; i < arg0; i++) {
        work->unk44[i] = arg1[i].vz;
    }
    func_801A63F0(arg0, work->unk0, work->unk44, work->unk88);
    for (i = 0; i < last; i++) {
        func_801A66D8(work->unk0, work->unk44, work->unk88, i, arg2 / last + 1, &work->unkCC[arg2 / last * i]);
    }
    for (i = 0; i < arg2; i++) {
        arg3[i].vz = work->unkCC[i];
    }
    func_800B36B8(sizeof(func_801A69D8_work));
}

static void func_801A6D68(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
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

static void func_801A6E20(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    MATRIX mtx;

    if (arg0->unk078 != NULL) {
        func_801A6D68(arg0->unk078, arg1, arg2, arg3);
        CompMatrix(&arg0->mtx, &((func_801A6E20_unk078 *)arg0->unk078)->unk24, &mtx);
        ApplyMatrixLV(&mtx, arg2, arg2);
        VectorNormal(arg2, arg2);
        ApplyMatrixSV(&mtx, arg3, arg3);
        arg3->vx += mtx.t[0];
        arg3->vy += mtx.t[1];
        arg3->vz += mtx.t[2];
    }
}

s32 func_801A6EEC(D_801B52A4_Node *arg0) {
    func_801A6EEC_work *work;
    POLY_G4 *poly;
    POLY_G4 *shade;
    s32 limit;
    s32 count;
    s32 shift;
    s32 i; // also holds an index before the loop, which the match needs

    work = func_800B3698(sizeof(func_801A6EEC_work));
    func_801A6E20(&D_800EF2D0[D_801B3D4C], 1, &work->unk30, &work->unk20);
    work->unk28.vx = work->unk20.vx + (work->unk30.vx * 737 >> 12);
    work->unk28.vy = work->unk20.vy + (work->unk30.vy * 737 >> 12);
    work->unk28.vz = work->unk20.vz + (work->unk30.vz * 737 >> 12);
    i = arg0->unkC % D_801B5344_COUNT;
    D_801B5344[i].unk0 = 1;
    D_801B5344[i].unk4 = work->unk20;
    D_801B5344[i].unkC = work->unk28;
    if (arg0->unkC < 147) {
        limit = 6;
    } else {
        limit = 153 - arg0->unkC;
    }
    for (count = 0; count < limit; count++) {
        if (D_801B5344[i].unk0 == 0) {
            break;
        }
        D_801B53C4[count] = D_801B5344[i].unk4;
        D_801B5404[count] = D_801B5344[i].unkC;
        i--;
        if (i < 0) {
            i = D_801B5344_COUNT - 1;
        }
    }
    if (count >= 2) {
        func_801A69D8(count, D_801B53C4, FUNC_801A6EEC_COUNT, D_801B5444);
        func_801A69D8(count, D_801B5404, FUNC_801A6EEC_COUNT, D_801B5544);
        D_801B5644 = D_801B5544[0];
        D_801B5654.vx = D_801B5544[0].vx - D_801B5544[1].vx;
        D_801B5654.vy = D_801B5544[0].vy - D_801B5544[1].vy;
        D_801B5654.vz = D_801B5544[0].vz - D_801B5544[1].vz;
        VectorNormal(&D_801B5654, &D_801B5654);
        shift = 2;
        D_801B564C = D_801B5444[0];
        D_801B5664.vx = D_801B5644.vx - D_801B564C.vx;
        D_801B5664.vy = D_801B5644.vy - D_801B564C.vy;
        D_801B5664.vz = D_801B5644.vz - D_801B564C.vz;
        VectorNormal(&D_801B5664, &D_801B5664);
        SetRotMatrix(&D_800F02C8);
        SetTransMatrix(&D_800F02C8);
        SetFarColor(0, 0, 0);
        poly = D_801B52B8;
        shade = poly + 1;
        // a packed colour whose code byte is a semi-transparent POLY_G4's
        work->unk1C = work->unk14 = 0x3A185820;
        for (i = 0; i < FUNC_801A6EEC_COUNT - 2; i++) {
            work->unk10 = work->unk14;
            poly->tag = EFFECT_PRIM_TAG(POLY_G4);
            gte_ldv3(&D_801B5444[i], &D_801B5444[i + 1], &D_801B5544[i]);
            gte_rtpt();
            gte_stflg(&work->unkC);
            if (!(work->unkC & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
                gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
                gte_ldv0(&D_801B5544[i + 1]);
                gte_rtps();
                limit = (i << 12) / 30;
                gte_stsxy(&poly->x3);
                gte_avsz4();
                gte_stotz(&work->unk8);
                gte_lddp(limit);
                gte_ldrgb(&work->unk1C);
                gte_dpcs();
                gte_strgb(&work->unk14);
                // each colour and its code are one word
                *(u32 *)&poly->r0 = *(u32 *)&poly->r2 = work->unk10;
                *(u32 *)&poly->r1 = *(u32 *)&poly->r3 = work->unk14;
                addPrim(&D_800FA5E8->ot[work->unk8 >> shift], poly);
                shade->tag = EFFECT_PRIM_TAG(POLY_G4);
                *(u32 *)&shade->r0 = *(u32 *)&shade->r1 = EFFECT_PRIM_CODE(0x3A);
                *(u32 *)&shade->r2 = work->unk10;
                *(u32 *)&shade->r3 = work->unk14;
                *(u32 *)&shade->x0 = *(u32 *)&poly->x0;
                *(u32 *)&shade->x1 = *(u32 *)&poly->x1;
                *(u32 *)&shade->x2 = *(u32 *)&poly->x2;
                *(u32 *)&shade->x3 = *(u32 *)&poly->x3;
                addPrim(&D_800FA5E8->ot[work->unk8 >> shift], shade);
                poly += 2;
                shade += 2;
            }
        }
        D_801B52B8 = shade;
    }
    func_800B36B8(sizeof(func_801A6EEC_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        return (arg0->unkC > 151) * 2;
    }
    return 0;
}

static void func_801A7558(void) {
    D_801B52A4_Node *task;
    s32 i;

    task = func_800B2A84(&D_801B52A4, func_801A6EEC);
    task->unkC = 0;
    for (i = 0; i < D_801B5344_COUNT; i++) {
        D_801B5344[i].unk0 = 0;
    }
}

s32 func_801A75A8(D_801B52A4_Node *arg0) {
    SVECTOR angle;
    MATRIX m;
    VECTOR scale;
    func_801A1920_arg0 *prim;

    angle.vx = 0;
    angle.vy = arg0->unk18;
    angle.vz = 0;
    RotMatrixYXZ(&angle, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vz = arg0->unk1C;
    scale.vy = arg0->unk20;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(func_801A1920_arg0));
    prim->unk0 = D_801B1170;
    prim->unk20 = EFFECT_EMIT_SEMITRANS | EFFECT_EMIT_G_SEMITRANS | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    *(s32 *)&prim->unk8 = 0; // three colour bytes and a spare one
    prim->unk18.x = 0;
    prim->unk18.y = 128;
    prim->unk18.w = 64;
    prim->unk18.h = 128;
    prim->unk10 = 0;
    prim->unk14 = arg0->unkC * 8;
    if (arg0->unkC < 8) {
        prim->unkC = ONE - (arg0->unkC << 9);
        prim->unk20 |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
    } else if (arg0->unkC >= 32) {
        prim->unkC = (arg0->unkC - 32) << 9;
        prim->unk20 |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
    }
    D_801B52B8 = func_801A1920(prim, D_800FA5E8->ot, 2, D_801B52B8);
    func_800B36B8(sizeof(func_801A1920_arg0));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        return (arg0->unkC > 39) * 2;
    }
    return 0;
}

void func_801A7760(void) {
    D_801B52A4_Node *task;

    task = func_800B2A84(&D_801B52A4, func_801A75A8);
    task->unkC = 0;
    func_800C6DEC(&D_800EF2D0[D_801B3D4C], &task->unk10);
    task->unk10.vy = 0;
    task->unk18 = rand() % 2048;
    task->unk1C = 3584;
    task->unk20 = 6912;
}

s32 func_801A7804(D_801B52A4_Node *arg0) {
    SVECTOR angle;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    angle.vx = 0;
    angle.vy = 64;
    angle.vz = arg0->unk18;
    RotMatrixYXZ(&angle, &m);
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    func_800C96E4(&arg0->unk10, arg0->unk1C, -(arg0->unk1C >> 3));
    SetRotMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801ADC18;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 10) {
        prim->depth = (arg0->unkC - 10) * 682;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801B52B8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801B52B8);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unk18 += arg0->unk1A;
        arg0->unk1C += arg0->unk1E;
        arg0->unk1E -= arg0->unk1E / 12;
        arg0->unkC++;
        return (arg0->unkC > 15) * 2;
    }
    return 0;
}

static void func_801A79A8(void) {
    D_801B52A4_Node *task;

    D_801B52BC.vx = D_801B564C.vx + (D_801B5664.vx * 400 >> 12);
    D_801B52BC.vy = D_801B564C.vy + (D_801B5664.vy * 400 >> 12);
    D_801B52BC.vz = D_801B564C.vz + (D_801B5664.vz * 400 >> 12);
    task = func_800B2A84(&D_801B52A4, func_801A7804);
    task->unkC = 0;
    task->unk10 = D_801B52BC;
    task->unk18 = rand() % 1024;
    task->unk1A = 40;
    task->unk1C = task->unk1E = 384;
}

s32 func_801A7ADC(D_801B52A4_Node *arg0) {
    D_801B5674_Entry *entries = D_801B5674;
    func_801A7ADC_work *work;
    func_801A3E10_arg0 *prim;
    s32 active;
    s32 i;
    s32 j;

    work = func_800B3698(sizeof(func_801A7ADC_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 17) {
        for (j = 0; j < 1; j++) {
            for (i = 0; i < D_801B5674_COUNT; i++) {
                if (entries[i].unk0 == 0) {
                    break;
                }
            }
            if (i >= D_801B5674_COUNT) {
                break;
            }
            entries[i].unk0 = 1;
            entries[i].unk4 = 0;
            entries[i].unk6 = rand() % 6144 + 1024;
            entries[i].unk8.vx = rand() % 8;
            entries[i].unk8.vy = 0;
            entries[i].unk8.vz = rand() % 4096;
            entries[i].unk12 = -(rand() % 24 + 8);
            entries[i].unk14 = rand() % 40 + 10;
            if (entries[i].unk8.vz & 1) {
                entries[i].unk14 = -entries[i].unk14;
            }
        }
    }
    prim = func_800B3698(sizeof(func_801A3E10_arg0));
    active = 0;
    prim->unk0 = D_801AF398;
    *(s32 *)&prim->unk8 = 0; // cleared as one word
    func_800C96E4(&D_801B52BC, ONE, 0);
    work->unk0.vx = work->unk0.vy = 0;
    work->unk48.vy = work->unk48.vz = ONE;
    for (i = 0; i < D_801B5674_COUNT; i++) {
        if (entries[i].unk0 & 1) {
            work->unk0.vz = entries[i].unk8.vz;
            RotMatrixYXZ(&work->unk0, &work->unk28);
            work->unk48.vx = entries[i].unk6;
            ScaleMatrix(&work->unk28, &work->unk48);
            SetRotMatrix(&work->unk28);
            prim->unk1C = EFFECT_EMIT_SEMITRANS | EFFECT_EMIT_G_SEMITRANS | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
            if (entries[i].unk4 < 6) {
                prim->unkC = ONE - entries[i].unk4 * 682;
                prim->unk1C |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
            } else if (entries[i].unk4 >= 10) {
                prim->unkC = (entries[i].unk4 - 10) * 682;
                prim->unk1C |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
            }
            prim->unk20 = D_801B3C60[entries[i].unk8.vx];
            D_801B52B8 = func_801A3E10(prim, D_800FA5E8->ot, 2, D_801B52B8);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if (entries[i].unk4 >= 16) {
                    entries[i].unk0 = 0;
                } else {
                    entries[i].unk4++;
                    entries[i].unk8.vx++;
                    if (entries[i].unk8.vx >= 8) {
                        entries[i].unk8.vx = 0;
                    }
                    active++;
                    entries[i].unk8.vy += entries[i].unk12;
                    entries[i].unk8.vz += entries[i].unk14;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_801A3E10_arg0));
    func_800B36B8(sizeof(func_801A7ADC_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        return (active == 0) * 2;
    }
    return 0;
}

s32 func_801A7EFC(D_801B52A4_Node *arg0) {
    SVECTOR angle;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    if (arg0->unkE == 0) {
        if (arg0->unkC >= 30 && arg0->unkC < 36) {
            D_801B52BC.vx = D_801B564C.vx + (D_801B5664.vx * 400 >> 12);
            D_801B52BC.vy = D_801B564C.vy + (D_801B5664.vy * 400 >> 12);
            D_801B52BC.vz = D_801B564C.vz + (D_801B5664.vz * 400 >> 12);
        }
    }
    angle.vx = arg0->unk18;
    angle.vy = 0;
    angle.vz = arg0->unk20;
    RotMatrixYXZ(&angle, &m);
    m.t[0] = D_801B52BC.vx;
    m.t[1] = D_801B52BC.vy;
    m.t[2] = D_801B52BC.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = (arg0->unkE & 1) ? D_801B2B30 : D_801B2378;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC < 12) {
        prim->depth = ONE - arg0->unkC * 341;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801B52B8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801B52B8);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unk18 += arg0->unk1A;
        arg0->unk1C += arg0->unk1E;
        arg0->unk20 += arg0->unk22;
        arg0->unk1E -= arg0->unk1E / 18;
        arg0->unkC++;
        return (arg0->unkC > 36) * 2;
    }
    return 0;
}

static void func_801A81A0(void) {
    D_801B52A4_Node *task;

    task = func_800B2A84(&D_801B52A4, func_801A7EFC);
    task->unkC = 0;
    task->unkE = 0;
    task->unk18 = rand() % 2048;
    task->unk1A = rand() % 60 + 40;
    if (task->unk1A & 1) {
        task->unk1A = -task->unk1A;
    }
    task->unk1C = task->unk1E = 56;
    task->unk20 = rand() % 4096;
    task->unk22 = rand() % 70 + 30;
    if (task->unk22 & 1) {
        task->unk22 = -task->unk22;
    }
    task = func_800B2A84(&D_801B52A4, func_801A7EFC);
    task->unkC = 0;
    task->unkE = 1;
    task->unk18 = rand() % 2048;
    task->unk1A = rand() % 60 + 40;
    if (task->unk1A & 1) {
        task->unk1A = -task->unk1A;
    }
    task->unk1C = task->unk1E = 56;
    task->unk20 = rand() % 4096;
    task->unk22 = rand() % 70 + 30;
    if (task->unk22 & 1) {
        task->unk22 = -task->unk22;
    }
}

s32 func_801A8400(D_801B52A4_Node *arg0) {
    D_801B5674_Entry *entries = D_801B5674;
    func_801A8400_work *work;
    BattleSpritePrim *prim;
    s32 active;
    s32 i;
    s32 j; // also holds an offset in the second loop, which the match needs
    s32 count;
    s32 size;
    s32 reach;
    s32 extra;
    s32 extraReach;
    s32 offset;

    work = func_800B3698(sizeof(func_801A8400_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 20) {
        count = arg0->unkC / 12 + 1;
        size = arg0->unkC * 6;
        reach = arg0->unkC * 10;
        for (j = 0; j < count; j++) {
            for (i = 0; i < D_801B5674_COUNT; i++) {
                if (entries[i].unk0 == 0) {
                    break;
                }
            }
            if (i >= D_801B5674_COUNT) {
                break;
            }
            entries[i].unk0 = 2;
            entries[i].unk4 = 0;
            extra = rand() % 896 + 256;
            entries[i].unk6 = size + extra;
            work->unk28.vx = rand() % 8192 - 4096;
            work->unk28.vy = rand() % 8192 - 4096;
            work->unk28.vz = rand() % 8192 - 4096;
            VectorNormal(&work->unk28, &work->unk28);
            extraReach = rand() % 40 + 20;
            offset = reach + extraReach;
            entries[i].unk8 = D_801B52BC;
            entries[i].unk8.vx += offset * work->unk28.vx >> 12;
            entries[i].unk8.vy += offset * work->unk28.vy >> 12;
            entries[i].unk8.vz += offset * work->unk28.vz >> 12;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801AD5FC;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    work->unk8 = D_800F02C8;
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    for (i = 0; i < D_801B5674_COUNT; i++) {
        if (entries[i].unk0 & 2) {
            gte_ldv0(&entries[i].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(entries[i].unk6);
            prim->frame = entries[i].unk4;
            gte_stlvnl(&work->unk38);
            VectorNormal(&work->unk38, &work->unk28);
            j = -(entries[i].unk6 >> 3);
            work->unk38.vx += work->unk28.vx * j >> 12;
            work->unk38.vy += work->unk28.vy * j >> 12;
            work->unk38.vz += work->unk28.vz * j >> 12;
            gte_SetTransVector(&work->unk38);
            D_801B52B8 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801B52B8);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)prim->nextOffset < 0) {
                    entries[i].unk0 = 0;
                } else {
                    active++;
                    entries[i].unk4++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801A8400_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        return (active == 0) * 2;
    }
    return 0;
}

s32 func_801A8928(D_801B52A4_Node *arg0) {
    SVECTOR angle;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    angle.vx = 0;
    angle.vy = 0;
    angle.vz = 0;
    RotMatrixYXZ(&angle, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_801B52F4, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801AFA70;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 8) {
        prim->depth = (arg0->unkC - 8) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801B52B8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801B52B8);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unk1C += arg0->unk1E;
        arg0->unk1E -= arg0->unk1E / 6;
        arg0->unkC++;
        return (arg0->unkC > 15) * 2;
    }
    return 0;
}

void func_801A8AB4(void) {
    D_801B52A4_Node *task;

    task = func_800B2A84(&D_801B52A4, func_801A8928);
    task->unk10.vx = -310;
    task->unk10.vy = -200;
    task->unk10.vz = -350;
    task->unkC = 0;
    task->unk1E = 1280;
    task->unk1C = 1280;
}

#ifdef NON_MATCHING
s32 func_801A8B04(D_801B52A4_Node *arg0) {
    SVECTOR angle;
    MATRIX m;
    VECTOR scale;
    D_801B5FD4_Entry *path;
    BattleEffectPrim *prim;

    if (arg0->unk10.pad > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unk10.pad--;
        return 0;
    }
    path = &D_801B5FD4[arg0->unkE];
    angle.vx = arg0->unk18;
    angle.vy = 0;
    angle.vz = 0;
    RotMatrixYXZ(&angle, &m);
    MulMatrix2(&path->unk230, &m);
    m.t[0] = path->unk30[arg0->unk20].vx;
    m.t[1] = path->unk30[arg0->unk20].vy;
    m.t[2] = path->unk30[arg0->unk20].vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801B1E58;
    prim->unk08.word = 0;
    prim->depth = arg0->unk10.vz * 768;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    D_801B52B8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801B52B8);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk20 += arg0->unk22;
    if (arg0->unkC >= 5 && arg0->unk22 < 6) {
        arg0->unk22 += 2;
    }
    arg0->unkC++;
    return (arg0->unk20 >= D_801B5FD4_UNK30_COUNT) * 2;
}
#else
INCLUDE_ASM("asm/ovl/effect_200/nonmatchings/effect_200", func_801A8B04);
#endif

s32 func_801A8D24(D_801B52A4_Node *arg0) {
    s32 flag;
    D_801B5FD4_Entry *path;
    D_801B5674_Entry *entries;
    func_801A7ADC_work *work;
    BattleEffectPrim *prim;
    s32 active;
    s32 size;
    s32 extra;
    s32 i;
    s32 j;

    path = &D_801B5FD4[arg0->unkE];
    flag = arg0->unkE + 0x20;
    entries = D_801B5674;
    work = func_800B3698(sizeof(func_801A7ADC_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 9 && !(arg0->unkC & 1)) {
        for (j = 0; j < 4; j++) {
            for (i = 0; i < D_801B5674_COUNT; i++) {
                if (entries[i].unk0 == 0) {
                    break;
                }
            }
            if (i >= D_801B5674_COUNT) {
                break;
            }
            size = arg0->unkC << 8;
            entries[i].unk0 = flag;
            entries[i].unk4 = 0;
            extra = rand() % 768 + 1536;
            entries[i].unk8.vy = 1536;
            entries[i].unk8.vx = entries[i].unk10 = (size + extra) / 3;
            entries[i].unk8.pad = arg0->unk20;
        }
    }
    prim = func_800B3698(sizeof(BattleEffectPrim));
    active = 0;
    prim->dispatch = D_801B20C8;
    prim->unk08.word = 0;
    work->unk8 = path->unk230;
    work->unk8.t[0] = 0;
    work->unk8.t[1] = 0;
    work->unk8.t[2] = 0;
    CompMatrix(&D_800F02C8, &work->unk8, &work->unk8);
    for (i = 0; i < D_801B5674_COUNT; i++) {
        if (entries[i].unk0 == flag) {
            func_801A63CC(&work->unk28);
            size = entries[i].unk8.pad;
            work->unk28.t[0] = path->unk30[size].vx;
            work->unk28.t[1] = 0;
            work->unk28.t[2] = path->unk30[size].vz;
            work->unk48.vx = entries[i].unk8.vy;
            work->unk48.vy = work->unk48.vz = entries[i].unk8.vx;
            ScaleMatrix(&work->unk28, &work->unk48);
            CompMatrix(&work->unk8, &work->unk28, &work->unk28);
            SetRotMatrix(&work->unk28);
            SetTransMatrix(&work->unk28);
            prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
            if (entries[i].unk4 >= 0) {
                prim->depth = entries[i].unk4 * 682;
                prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
            }
            D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if (entries[i].unk4 >= 6) {
                    entries[i].unk0 = 0;
                } else {
                    entries[i].unk4++;
                    entries[i].unk8.vx += entries[i].unk10;
                    entries[i].unk10 -= entries[i].unk10 / 4;
                    active++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleEffectPrim));
    func_800B36B8(sizeof(func_801A7ADC_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unk20 += arg0->unk22;
        if (arg0->unkC >= 5 && arg0->unk22 < 6) {
            arg0->unk22++;
        }
        arg0->unkC++;
        return (active == 0) * 2;
    }
    return 0;
}

static void func_801A9128(void) {
    SVECTOR target;
    VECTOR dir;
    VECTOR axis;
    D_801B5FD4_Entry *path;
    func_800C71D8_arg1 *points;
    D_801B52A4_Node *task;
    s32 i;
    s32 j; // also holds a distance before the loops, which the match needs

    D_801B52BC.vx = -400;
    D_801B52BC.vy = -500;
    D_801B52BC.vz = -500;
    ApplyMatrixSV(&D_801B52D4, &D_801B52BC, &D_801B52BC);
    D_801B52BC.vx += D_801B52D4.t[0];
    D_801B52BC.vy += D_801B52D4.t[1];
    D_801B52BC.vz += D_801B52D4.t[2];
    for (i = 0; i < D_801B3D44->anims->unk010; i++) {
        path = &D_801B5FD4[i];
        func_800C6DEC(&D_800EF2D0[D_801B3D44->anims->parts[i].half[0].unk0], &target);
        dir.vx = target.vx - D_801B52BC.vx;
        dir.vy = 0;
        dir.vz = target.vz - D_801B52BC.vz;
        VectorNormal(&dir, &dir);
        path->unk0[0] = D_801B52BC;
        path->unk0[1] = target;
        path->unk10[0] = D_801B52BC;
        path->unk10[1] = target;
        path->unk10[1].vy = 0;
        j = rand() % 1000 + 1500;
        path->unk10[2].vx = target.vx + (j * dir.vx >> 12);
        path->unk10[2].vz = target.vz + (j * dir.vz >> 12);
        path->unk10[2].vy = target.vy + (-1500 - rand() % 1000);
        path->unk10[3].vx = path->unk10[2].vx + (j * dir.vx >> 12);
        path->unk10[3].vz = path->unk10[2].vz + (j * dir.vz >> 12);
        path->unk10[3].vy = path->unk10[2].vy + (-1500 - rand() % 1000);
        points = func_800B3698(sizeof(func_800C71D8_arg1));
        func_800C7134(4, path->unk10, points->unk0);
        for (j = 0; j < D_801B5FD4_UNK30_COUNT; j++) {
            func_800C71D8(4, points, &path->unk30[j], (j << 12) / (D_801B5FD4_UNK30_COUNT - 1));
        }
        func_800B36B8(sizeof(func_800C71D8_arg1));
        func_800C6F88(func_800C6EAC(&D_801B3C50, &dir, &axis), &path->unk230, &axis);
        for (j = 0; j < 4; j++) {
            task = func_800B2A84(&D_801B52A4, func_801A8B04);
            task->unkC = 0;
            task->unkE = i;
            task->unk10.vz = task->unk10.pad = j;
            task->unk18 = rand() % 2048;
            task->unk1A = rand() % 60 + 180;
            task->unk1C = 0x800;
            task->unk20 = 1;
            task->unk22 = 2;
        }
        task = func_800B2A84(&D_801B52A4, func_801A8D24);
        task->unkC = 0;
        task->unkE = i;
        task->unk20 = 1;
        task->unk22 = 2;
    }
}

s32 func_801A95F8(D_801B52A4_Node *arg0) {
    SVECTOR angle;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    angle.vx = arg0->unk18;
    angle.vy = arg0->unk1A;
    angle.vz = 0;
    RotMatrixYXZ(&angle, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801ADC18;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 6) {
        prim->depth = (arg0->unkC - 6) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801B52B8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801B52B8);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unk1C += arg0->unk1E;
        arg0->unk1E -= arg0->unk1E / 4;
        arg0->unkC++;
        return (arg0->unkC > 13) * 2;
    }
    return 0;
}

static void func_801A9778(void) {
    D_801B52A4_Node *task;
    s32 slot;
    s32 i;

    for (i = 0; i < D_801B3D44->anims->unk010; i++) {
        slot = D_801B3D44->anims->parts[i].half[0].unk0;
        task = func_800B2A84(&D_801B52A4, func_801A95F8);
        task->unkC = 0;
        func_800C6DEC(&D_800EF2D0[slot], &task->unk10);
        task->unk18 = rand() % 2048;
        task->unk1A = rand() % 1024 - 512;
        task->unk1C = task->unk1E = (rand() % 3072 + 4608) / 3;
    }
}

s32 func_801A9908(D_801B52A4_Node *arg0) {
    s32 flag = arg0->unkE + 0x40;
    D_801B5674_Entry *entries = D_801B5674;
    func_801A8400_work *work;
    BattleSpritePrim *prim;
    s32 active;
    s32 i;
    s32 j; // also holds an offset in the second loop, which the match needs
    s32 joints;
    s32 joint;

    work = func_800B3698(sizeof(func_801A8400_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 8) {
        joints = D_800EF2D0[arg0->unk1A].unk060.mesh->skeleton->count;
        for (j = 0; j < 2; j++) {
            for (i = 0; i < D_801B5674_COUNT; i++) {
                if (entries[i].unk0 == 0) {
                    break;
                }
            }
            if (i >= D_801B5674_COUNT) {
                break;
            }
            entries[i].unk0 = flag;
            entries[i].unk4 = 0;
            entries[i].unk6 = rand() % 3840 + 768;
            if (joints != 0) {
                joint = rand() % joints;
            } else {
                joint = 0;
            }
            func_800B3960(&D_800EF2D0[arg0->unk1A], joint, rand() % 4096, &entries[i].unk8);
            entries[i].unk8.vx += rand() % 800 - 400;
            entries[i].unk8.vy += rand() % 800 - 400;
            entries[i].unk8.vz += rand() % 800 - 400;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801AD740;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    work->unk8 = D_800F02C8;
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    j = -arg0->unk18;
    for (i = 0; i < D_801B5674_COUNT; i++) {
        if (entries[i].unk0 == flag) {
            gte_ldv0(&entries[i].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(entries[i].unk6);
            prim->frame = entries[i].unk4;
            gte_stlvnl(&work->unk38);
            VectorNormal(&work->unk38, &work->unk28);
            work->unk38.vx += work->unk28.vx * j >> 12;
            work->unk38.vy += work->unk28.vy * j >> 12;
            work->unk38.vz += work->unk28.vz * j >> 12;
            gte_SetTransVector(&work->unk38);
            D_801B52B8 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801B52B8);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)prim->nextOffset < 0) {
                    entries[i].unk0 = 0;
                } else {
                    active++;
                    entries[i].unk4++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801A8400_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        return (active == 0) * 2;
    }
    return 0;
}

s32 func_801A9E4C(D_801B52A4_Node *arg0) {
    s32 flag = arg0->unkE + 0x80;
    D_801B5674_Entry *entries = D_801B5674;
    func_801A8400_work *work;
    BattleSpritePrim *prim;
    s32 active;
    s32 i;
    s32 j; // also holds an offset in the second loop, which the match needs
    s32 joints;
    s32 joint;

    work = func_800B3698(sizeof(func_801A8400_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 7) {
        joints = D_800EF2D0[arg0->unk1A].unk060.mesh->skeleton->count;
        work->unk0 = arg0->unk10;
        for (j = 0; j < 3; j++) {
            for (i = 0; i < D_801B5674_COUNT; i++) {
                if (entries[i].unk0 == 0) {
                    break;
                }
            }
            if (i >= D_801B5674_COUNT) {
                break;
            }
            entries[i].unk0 = flag;
            entries[i].unk4 = 0;
            entries[i].unk6 = rand() % 1024 + 768;
            if (joints != 0) {
                joint = rand() % joints;
            } else {
                joint = 0;
            }
            func_800B3960(&D_800EF2D0[arg0->unk1A], joint, rand() % 4096, &entries[i].unk8);
            work->unk28.vx = entries[i].unk8.vx - work->unk0.vx;
            work->unk28.vy = entries[i].unk8.vy - work->unk0.vy;
            work->unk28.vz = entries[i].unk8.vz - work->unk0.vz;
            VectorNormal(&work->unk28, &work->unk28);
            joint = rand() % 280 + 220;
            entries[i].unk10 = joint * work->unk28.vx >> 12;
            entries[i].unk12 = joint * work->unk28.vy >> 12;
            entries[i].unk14 = joint * work->unk28.vz >> 12;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801ADAA0;
    prim->flags = 0;
    work->unk8 = D_800F02C8;
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    j = -arg0->unk18;
    for (i = 0; i < D_801B5674_COUNT; i++) {
        if (entries[i].unk0 == flag) {
            gte_ldv0(&entries[i].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(entries[i].unk6);
            prim->frame = entries[i].unk4;
            gte_stlvnl(&work->unk38);
            VectorNormal(&work->unk38, &work->unk28);
            work->unk38.vx += work->unk28.vx * j >> 12;
            work->unk38.vy += work->unk28.vy * j >> 12;
            work->unk38.vz += work->unk28.vz * j >> 12;
            gte_SetTransVector(&work->unk38);
            D_801B52B8 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801B52B8);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if ((s16)prim->nextOffset < 0) {
                    entries[i].unk0 = 0;
                } else {
                    active++;
                    entries[i].unk4++;
                    entries[i].unk8.vx += entries[i].unk10;
                    entries[i].unk8.vy += entries[i].unk12;
                    entries[i].unk8.vz += entries[i].unk14;
                    entries[i].unk10 -= entries[i].unk10 >> 2;
                    entries[i].unk12 -= entries[i].unk12 >> 2;
                    entries[i].unk14 -= entries[i].unk14 >> 2;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801A8400_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        return (active == 0) * 2;
    }
    return 0;
}

s32 func_801AA3F4(D_801B52A4_Node *arg0) {
    SVECTOR angle;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    angle.vx = 0;
    angle.vy = arg0->unk18;
    angle.vz = 0;
    RotMatrixYXZ(&angle, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801B0AE8;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 8) {
        prim->depth = (arg0->unkC - 8) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801B52B8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801B52B8);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unk18 += arg0->unk1A;
        arg0->unk1A -= arg0->unk1A >> 4;
        arg0->unk1C += arg0->unk1E;
        arg0->unk1E -= arg0->unk1E / 8;
        arg0->unkC++;
        return (arg0->unkC > 15) * 2;
    }
    return 0;
}

static void func_801AA598(void) {
    BattleEffectSlot *slots;
    BattleEffectSlot *target;
    D_801B52A4_Node *sparks;
    D_801B52A4_Node *task;
    s32 slot;
    s32 size;
    s32 i;

    for (i = 0; i < D_801B3D44->anims->unk010; i++) {
        slot = D_801B3D44->anims->parts[i].half[0].unk0;
        slots = D_800EF2D0;
        target = &slots[slot];
        size = target->unk026 * 125 >> 8;
        sparks = func_800B2A84(&D_801B52A4, func_801A9908);
        sparks->unkC = 0;
        sparks->unkE = i;
        sparks->unk18 = size;
        sparks->unk1A = slot;
        sparks = func_800B2A84(&D_801B52A4, func_801A9E4C);
        sparks->unkC = 0;
        sparks->unkE = i;
        func_800C6DEC(target, &sparks->unk10);
        sparks->unk18 = size;
        sparks->unk1A = slot;
        task = func_800B2A84(&D_801B52A4, func_801AA3F4);
        task->unkC = 0;
        task->unk10 = sparks->unk10;
        task->unk18 = rand() % 2048;
        task->unk1A = rand() % 120 + 50;
        task->unk1C = task->unk1E = (rand() % 2560 + 1536) / 4;
        task->unk20 = rand() % 1024 + 1280;
    }
}

void func_801AA800(void) {
    s32 i;

    for (i = 0; i < D_801B3D44->anims->unk010; i++) {
        func_800C2AB0(&D_800EF2D0[D_801B3D44->anims->parts[i].half[0].unk0], 5);
    }
}

static s32 func_801AA8CC(D_801B52A4_Node *arg0) {
    s32 time;

    CompMatrix(&D_800F02C8, &D_801B52D4, &D_801B52F4);
    if ((D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && ((D_800EEC5C & BATTLE_STATE_UNK001) || func_800C5490() < 0)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_801A50B0(D_801B3C9C, &D_801B52D4, &D_800EF2D0[D_801B3D4C]);
        func_800BD594();
    }
    time = arg0->unkC;
    if (time < 10) {
        if (time == 6) {
            func_800C4764(D_801B37EC, 0, 0x80);
        }
        if (time == 3) {
            func_800B3B54(&D_800EF2D0[D_801B3D4C], &D_801B5324, &D_801AAFD4);
            func_800C2AB0(&D_800EF2D0[D_801B3D4C], 4);
        }
        if (time == 4) {
            func_801A62D4();
        }
        if (time == 6) {
            func_801AA800();
        }
    } else {
        time -= 10;
        if (time < 11) {
            if (time == 0) {
                func_800C2AB0(&D_800EF2D0[D_801B3D4C], 5);
            }
        } else {
            time -= 11;
            if (time < 43) {
                if (time == 14) {
                    func_800C4764(D_801B38C8, 0, 0x80);
                }
                if (time == 0) {
                    func_800C2AB0(&D_800EF2D0[D_801B3D4C], 1);
                }
                if (time == 10) {
                    func_800C52D0(0x232, D_801B52B4 + 0x1C000);
                }
                if (time == 24) {
                    if (func_800C5490() < 0) {
                        return 0;
                    }
                    func_800BB084(D_801B52B4 + 0x1C000);
                }
                if (time == 25) {
                    func_800C52D0(0x233, D_801B52B4 + 0x1C000);
                }
                if (time == 40) {
                    if (func_800C5490() < 0) {
                        return 0;
                    }
                    func_800BB084(D_801B52B4 + 0x1C000);
                }
                if (time == 0) {
                    func_801A7558();
                }
            } else {
                time -= 43;
                if (time < 50) {
                    if (time == 0) {
                        func_800C2AB0(&D_800EF2D0[D_801B3D4C], 2);
                    }
                    if (time == 1) {
                        func_801A7760();
                    }
                    if (time == 8) {
                        func_801A79A8();
                    }
                    if (time == 16) {
                        func_801A63A0(func_801A7ADC);
                    }
                    if (time == 20) {
                        func_801A81A0();
                    }
                    if (time == 26) {
                        func_801A63A0(func_801A8400);
                    }
                } else {
                    time -= 50;
                    if (time < 25) {
                        if (time == 0) {
                            func_800C2AB0(&D_800EF2D0[D_801B3D4C], 3);
                            func_800C52D0(0x234, D_801B52B4 + 0x1C000);
                        }
                        if (time == 8) {
                            if (func_800C5490() < 0) {
                                return 0;
                            }
                            func_800BB084(D_801B52B4 + 0x1C000);
                        }
                        if (time == 5) {
                            func_800C6D3C(0, 1, 6, 0xFF);
                            func_801A8AB4();
                        }
                        if (time == 6) {
                            func_801A9128();
                        }
                        if (time == 14) {
                            func_801A9778();
                        }
                    } else {
                        time -= 25;
                        if (time < 35) {
                            if (time == 0) {
                                func_800C2AB0(&D_800EF2D0[D_801B3D4C], 6);
                                func_801AA598();
                            }
                            if (time == 2) {
                                func_800C00D8(D_801B3D44->anims->parts, D_801B3D44->anims->unk010);
                            }
                        }
                    }
                }
            }
        }
    }
    if (arg0->unkC < 9) {
        func_800C6DB4(arg0->unkC << 8, 0);
    } else if (arg0->unkC >= 166) {
        func_800C6DB4(2048 - ((arg0->unkC - 166) << 8), 0);
    }
    arg0->unkC++;
    if (arg0->unkC <= 174) {
        return 0;
    }
    func_800C6DB4(0, 0);
    return 2;
}

static s32 func_801AAE7C(D_801B52A4_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801B52B4 + 0x1C000, (u8 *)&arg0->unkE);
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

static s32 func_801AAEE0(D_801B3D74_Node *arg0) {
    D_801B3D74_Node *task;
    s32 count;

    D_801B52B8 = (arg0->unkC & 1) ? D_801B52B4 + 0xE000 : D_801B52B4;
    count = func_800B2B68(&D_801B52A4);
    if (count == 0) {
        task = func_800B2A84(&D_801B3D74, func_801AAE7C);
        task->unkC = 0;
        task->unkE = 0;
    }
    arg0->unkC++;
    return (count == 0) * 2;
}
