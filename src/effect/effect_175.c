/**
 * @file effect_175.c
 * @brief Holy
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "effect.h"
#include "psxsdk/libgte.h"
#include "psxsdk/inline_c.h"
#include "battle/bc_object15.h"
#include "effect/effect_175.h"
#include "effect/gte_func_801ABBD8.h"
#include "psxsdk/libcd.h"
#include "battle/bc_object14.h"
#include "effect/lib/emit_mode.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object16.h"
#include "peripherals/vibration.h"
#include "psxsdk/libc.h"
#include "stage/stage.h"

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
} D_801D3964_Node; /* 0x24 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801D2B44_Node;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u8 pad04[0x18 - 0x04];
} D_801F26C4_Entry; /* 0x18 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801F1454_Entry; /* 0x18 */

#define D_801F1454_UNK0_FLAG_1 0x1

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
} func_801A36F4_work;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ MATRIX unk28;
} func_801A40BC_work;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
} D_801D29D4_Entry;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
} D_801D2A54_Entry;

// A corner of the grid the screen is cut into, or the middle of one of its cells.
typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801D3984_Entry; /* 0x10 */

#define D_801D3984_UNK4_PAD_FLAG_1 0x1
#define D_801D3984_UNK4_PAD_FLAG_2 0x2

typedef struct {
    /** 0x00 */ D_801D3984_Entry *unk0[3];
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
} D_801E76D4_Entry; /* 0x24 */

typedef struct {
    /** 0x00 */ D_801D3984_Entry *unk0[5];
} D_801E76B4_Struct;

// The packet is a POLY_FT3, but its corners and texture coordinates are written as whole words,
// which the SDK's separate fields can't express.
typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u32 unk18;
    /** 0x1C */ u32 unk1C;
} func_801A20E4_packet; /* 0x20 */

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ EffectPrimUV unk4;
} func_801A20E4_uv;

typedef struct {
    /** 0x00 */ u8 pad0[0x30];
    /** 0x30 */ s32 unk30;
    /** 0x34 */ u8 pad34[0x44 - 0x34];
    /** 0x44 */ SVECTOR unk44;
    /** 0x4C */ SVECTOR unk4C;
    /** 0x54 */ SVECTOR unk54;
    /** 0x5C */ u8 pad5C[0x64 - 0x5C];
    /** 0x64 */ MATRIX unk64;
    /** 0x84 */ MATRIX unk84;
    /** 0xA4 */ u8 padA4[0xB4 - 0xA4];
} func_801A2868_work;

#define D_801D2B24_COUNT 2
#define D_801D2B54_COUNT 100
#define D_801F1454_COUNT 100
#define D_801F1DB4_COUNT 80
#define D_801D29D4_COUNT 8
#define D_801D3984_ROWS 15
#define D_801D3984_COLUMNS 21
#define D_801D4D34_ROWS 14
#define D_801D4D34_COLUMNS 20
#define D_801E76D4_COLUMNS 80

extern u8 D_801A5CDC[];
extern u8 D_801A6A00[];
extern u8 D_801BF420[];
extern BattleSpriteAnim D_801CB840;
extern BattleSpriteAnim D_801CB8E8;
extern BattleSpriteAnim D_801CB95C;
extern BattleSpriteAnim D_801CBA38;
extern s32 D_801CBD6C[];
extern s32 D_801CC34C[];
extern s32 D_801CCBFC[];
extern s32 D_801CD114[];
extern s32 D_801CDAFC[];
extern s32 D_801D01CC[];
extern u8 D_801D26F4[];
extern s32 D_801D2990[12];
extern D_801D29D4_Entry D_801D29D4[D_801D29D4_COUNT];
extern u32 D_801D2A14[16];
extern D_801D2A54_Entry D_801D2A54[4];
extern POLY_F4 D_801D2AC4[2];
extern u16 D_801D2B14[2];
extern s32 D_801D2B20;
extern D_801D2B44_Node D_801D2B24[D_801D2B24_COUNT];
extern D_801D3964_Node D_801D2B54[D_801D2B54_COUNT];
extern D_801D3984_Entry D_801D3984[D_801D3984_ROWS][D_801D3984_COLUMNS];
extern D_801D3984_Entry D_801D4D34[D_801D4D34_ROWS][D_801D4D34_COLUMNS];
extern func_801A20E4_packet D_801D5EB4[D_801D4D34_ROWS * D_801E76D4_COLUMNS][2];
extern D_801E76B4_Struct D_801E76B4;
extern D_801E76D4_Entry D_801E76D4[D_801D4D34_ROWS][D_801E76D4_COLUMNS];
extern D_801F1454_Entry D_801F1454[D_801F1454_COUNT];
extern D_801F1454_Entry D_801F1DB4[D_801F1DB4_COUNT];
extern MATRIX D_801F2534[];
extern s32 D_801F26B4;
extern s32 D_801F26B8;
extern MATRIX D_801D2AF4;
extern EffectAnimSet *D_801D2B18;
extern s32 D_801D2B1C;
extern func_800B2A84_List D_801D2B44;
extern func_800B2A84_List D_801D3964;
extern u8 *D_801D3974;
extern u8 *D_801D3978;
extern D_801F26C4_Entry D_801F26C4[];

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
} func_801A130C_packet;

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
} func_801A0C7C_packet;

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
} func_801A0678_packet;

typedef union {
    /** 0x00 */ u32 word;
    /** 0x00 */ CVECTOR cv;
} func_801A1B2C_colour;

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
    /** 0x5C */ func_801A1B2C_colour unk5C[5];
    /** 0x70 */ s32 unk70;
    /** 0x74 */ s32 unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ s32 unk7C;
    /** 0x80 */ s32 unk80;
    /** 0x84 */ s32 unk84;
    /** 0x88 */ u32 unk88;
    /** 0x8C */ u32 unk8C;
} func_801A1B2C_arg0;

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
} func_801A1B2C_prim;

static s32 func_801A2E9C(D_801D3964_Node *arg0);

static MATRIX *func_801A4B8C(SVECTOR *arg0, s16 arg1, s32 arg2);

static func_801A1B2C_prim *func_801A016C(func_801A1B2C_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1B2C_prim *arg3);

static func_801A1B2C_prim *func_801A0678(func_801A1B2C_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1B2C_prim *arg3);

static func_801A1B2C_prim *func_801A0C7C(func_801A1B2C_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1B2C_prim *arg3);

static func_801A1B2C_prim *func_801A130C(func_801A1B2C_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1B2C_prim *arg3);

static func_801A1B2C_prim *func_801A1B2C(func_801A1B2C_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1B2C_prim *arg3);

static s32 func_801A314C(D_801D3964_Node *arg0);

static void func_801A20E4(void);

static void func_801A2620(void);

static void func_801A2868(s32 arg0, s32 arg1, s32 arg2);

static void func_801A34DC(s16 arg0);

static s32 func_801A35F4(D_801D3964_Node *arg0);

static s32 func_801A36F4(D_801D3964_Node *arg0);

static s32 func_801A3B88(D_801D3964_Node *arg0);

static s32 func_801A3E98(D_801D3964_Node *arg0);

static s32 func_801A40BC(D_801D3964_Node *arg0);

static s32 func_801A44E4(D_801D3964_Node *arg0);

static s32 func_801A4650(D_801D3964_Node *arg0);

static s32 func_801A4814(D_801D3964_Node *arg0);

static s32 func_801A498C(D_801D3964_Node *arg0);

s32 func_801A4C50(D_801D3964_Node *arg0);

s32 func_801A4F40(D_801D3964_Node *arg0);

static s32 func_801A508C(D_801D3964_Node *arg0);

static s32 func_801A5218(D_801D3964_Node *arg0);

static s32 func_801A5C20(D_801D2B44_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801D2B44_Node *task;
    D_801D3964_Node *node;
    s32 i;

    D_801D3974 = D_801A6A00;
    D_801D2B18 = arg0;
    D_801D2B1C = arg0->anims->parts->half[0].unk0;
    D_801D2B20 = arg0->slot;
    func_800B2A00(&D_801D2B44, D_801D2B24, sizeof(D_801D2B44_Node), D_801D2B24_COUNT);
    task = func_800B2A84(&D_801D2B44, func_801A5C20);
    task->unkC = 0;
    func_800B2A00(&D_801D3964, D_801D2B54, sizeof(D_801D3964_Node), D_801D2B54_COUNT);
    node = func_800B2A84(&D_801D3964, func_801A5218);
    node->unkC = 0;
    node->unkE = 0;
    node->unk20 = D_801D2B18->anims->parts->half[0].unk0;
    for (i = 0; i < D_801F1454_COUNT; i++) {
        D_801F1454[i].unk0 = 0;
    }
    for (i = 0; i < D_801F1DB4_COUNT; i++) {
        D_801F1DB4[i].unk0 = 0;
    }
    func_800BD594();
    if (!(D_801D2B18->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801A5CDC);
        func_800BB084(D_801A6A00);
    }
    return &D_801D2B44;
}

static func_801A1B2C_prim *func_801A016C(func_801A1B2C_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1B2C_prim *arg3) {
    EffectEmitTexTri *tri;
    func_801A1B2C_prim *prim;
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

static func_801A1B2C_prim *func_801A0678(func_801A1B2C_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1B2C_prim *arg3) {
    EffectEmitTexQuad *quad;
    func_801A0678_packet *prim;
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
    prim = (func_801A0678_packet *)arg3;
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
    return (func_801A1B2C_prim *)prim;
}

static func_801A1B2C_prim *func_801A0C7C(func_801A1B2C_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1B2C_prim *arg3) {
    EffectEmitGouraudTexTri *tri;
    func_801A0C7C_packet *prim;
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
    prim = (func_801A0C7C_packet *)arg3;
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
    return (func_801A1B2C_prim *)prim;
}

static func_801A1B2C_prim *func_801A130C(func_801A1B2C_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1B2C_prim *arg3) {
    EffectEmitGouraudTexQuad *quad;
    func_801A130C_packet *prim;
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
    prim = (func_801A130C_packet *)arg3;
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
    return (func_801A1B2C_prim *)prim;
}

static func_801A1B2C_prim *func_801A1B2C(func_801A1B2C_arg0 *arg0, u32 *arg1, s32 arg2, func_801A1B2C_prim *arg3) {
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
        arg3 = func_801A016C(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk28++;
    }
    if (*arg0->unk28 != 0) {
        arg3 = func_801A0678(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk28++;
    }
    arg0->unk28 += 2;
    if (*arg0->unk28 != 0) {
        arg3 = func_801A0C7C(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk28++;
    }
    if (*arg0->unk28 != 0) {
        arg3 = func_801A130C(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk28++;
    }
    return arg3;
}

void func_801A1DC4(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 1;
    }
}

void func_801A1DF4(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 0;
    }
}

void func_801A1E28(void) {
    RECT rect;
    VECTOR unused; // the original's stack frame has room for it
    s32 offsetX;
    s32 offsetY;
    func_8013E2E0_work *work;
    DR_ENV *env;
    DR_AREA *area;
    s32 i;

    rect.x = 576;
    rect.y = 256;
    rect.w = 320;
    rect.h = 232;
    env = (DR_ENV *)D_800FA5F0;
    SetDrawEnv(env, &D_800FA508[D_800E3F78 ^ 1]);
    AddPrim(&D_800FA5E8->unk4064[2], env);
    env++;
    D_800FA5F0 = (s32)env;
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
            D_800FA5F0 = func_800BB1B4(&FUNC_8013E0BC_ENTRIES[i].mesh, &work->unk28, &D_800FA5E8->unk0000[D_801D2A54[i].unk0], D_801D2A54[i].unk4, D_800FA5F0);
        }
    }
    func_800B36B8(sizeof(func_8013E2E0_work));
    SetGeomOffset(offsetX, offsetY);
    AddPrim(&D_800FA5E8->unk4064[264], &D_801D2AC4[D_800E3F78]);
    area = (DR_AREA *)D_800FA5F0;
    SetDrawArea(area, &rect);
    AddPrim(&D_800FA5E8->unk4064[264], area);
    area++;
    D_801D2B14[0] = rect.x;
    D_801D2B14[1] = rect.y;
    SetDrawOffset((DR_OFFSET *)area, D_801D2B14);
    AddPrim(&D_800FA5E8->unk4064[264], area);
    D_800FA5F0 = (s32)(area + 1);
}

static void func_801A20E4(void) {
    SVECTOR unused; // the original's stack frame has room for it
    func_801A20E4_uv uv[5];
    u32 word0;
    u32 word1;
    u32 word2;
    u32 word3;
    u32 word4;
    D_801D3984_Entry *corner;
    D_801D3984_Entry *middle;
    func_801A20E4_packet (*packet)[2];
    D_801E76D4_Entry *tri;
    s32 x;
    s32 y;
    s32 tpage;
    s32 offset;
    s32 i;
    s32 j;

    corner = D_801D3984[0];
    for (i = 0, y = -120; i < D_801D3984_ROWS; i++, y += 16) {
        for (j = 0, x = -168; j < D_801D3984_COLUMNS; corner++, j++, x += 16) {
            corner->unk4.vx = x;
            corner->unk4.vy = y;
            corner->unk4.vz = 0;
            corner->unk4.pad = 0;
            if (i == 0 || i == D_801D3984_ROWS - 1) {
                corner->unkE = 0;
                corner->unk4.pad |= D_801D3984_UNK4_PAD_FLAG_1;
            } else {
                corner->unkE = rand() % 12 - 6;
                corner->unk4.vy += corner->unkE;
            }
            if (j == 0 || j == D_801D3984_COLUMNS - 1) {
                corner->unkC = 0;
                corner->unk4.pad |= D_801D3984_UNK4_PAD_FLAG_2;
            } else {
                corner->unkC = rand() % 14 - 7;
                corner->unk4.vx += corner->unkC;
            }
            corner->unkC += 168 + x;
            corner->unkE += 120 + y;
        }
    }
    middle = D_801D4D34[0];
    for (i = 0, y = -120; i < D_801D4D34_ROWS; i++, y += 16) {
        for (j = 0, x = -168; j < D_801D4D34_COLUMNS; middle++, j++, x += 16) {
            middle->unk4.vx = x + 8;
            middle->unk4.vy = y + 8;
            middle->unk4.vz = 0;
            middle->unk4.pad = 0;
            middle->unkE = rand() % 6 - 3;
            middle->unk4.vy += middle->unkE;
            middle->unkC = rand() % 6 - 3;
            middle->unk4.vx += middle->unkC;
            middle->unkC += 176 + x;
            middle->unkE += 128 + y;
        }
    }
    corner = D_801D3984[0];
    middle = D_801D4D34[0];
    packet = D_801D5EB4;
    tri = D_801E76D4[0];
    for (i = 0; i < D_801D4D34_ROWS; i++) {
        for (j = 0; j < D_801D4D34_COLUMNS; j++) {
            D_801E76B4.unk0[0] = corner;
            D_801E76B4.unk0[1] = corner + 1;
            D_801E76B4.unk0[2] = corner + D_801D3984_COLUMNS;
            D_801E76B4.unk0[3] = corner + D_801D3984_COLUMNS + 1;
            D_801E76B4.unk0[4] = middle;
            corner++;
            middle++;
            if (D_801E76B4.unk0[0]->unkC > 160) {
                tpage = 0x1B;
                offset = -128;
            } else {
                tpage = 0x19;
                offset = 0;
            }
            uv[0].unk4.h.id = uv[1].unk4.h.id = uv[2].unk4.h.id = uv[3].unk4.h.id = uv[4].unk4.h.id = tpage | 0x120;
            uv[0].unk4.byte[0] = D_801E76B4.unk0[0]->unkC + offset;
            uv[0].unk4.byte[1] = D_801E76B4.unk0[0]->unkE;
            uv[1].unk4.byte[0] = D_801E76B4.unk0[1]->unkC + offset;
            uv[1].unk4.byte[1] = D_801E76B4.unk0[1]->unkE;
            uv[2].unk4.byte[0] = D_801E76B4.unk0[2]->unkC + offset;
            uv[2].unk4.byte[1] = D_801E76B4.unk0[2]->unkE;
            uv[3].unk4.byte[0] = D_801E76B4.unk0[3]->unkC + offset;
            uv[3].unk4.byte[1] = D_801E76B4.unk0[3]->unkE;
            uv[4].unk4.byte[0] = D_801E76B4.unk0[4]->unkC + offset;
            uv[4].unk4.byte[1] = D_801E76B4.unk0[4]->unkE;
            packet[0][0].tag = packet[0][1].tag = packet[1][0].tag = packet[1][1].tag = packet[2][0].tag = packet[2][1].tag = packet[3][0].tag = packet[3][1].tag = 7 << 24;
            packet[0][0].unk4 = packet[0][1].unk4 = packet[1][0].unk4 = packet[1][1].unk4 = packet[2][0].unk4 = packet[2][1].unk4 = packet[3][0].unk4 = packet[3][1].unk4 = 0x26808080;
            tri[0].unk0[0] = D_801E76B4.unk0[0];
            tri[0].unk0[1] = D_801E76B4.unk0[1];
            word0 = uv[0].unk4.word;
            tri[0].unk0[2] = D_801E76B4.unk0[4];
            packet[0][0].unkC = packet[0][1].unkC = word0;
            word1 = uv[1].unk4.word;
            packet[0][0].unk14 = packet[0][1].unk14 = word1;
            word4 = uv[4].unk4.word;
            packet[0][0].unk1C = packet[0][1].unk1C = word4;
            tri[1].unk0[0] = D_801E76B4.unk0[0];
            tri[1].unk0[1] = D_801E76B4.unk0[4];
            tri[1].unk0[2] = D_801E76B4.unk0[2];
            packet[1][0].unkC = packet[1][1].unkC = word0;
            packet[1][0].unk14 = packet[1][1].unk14 = word4;
            word2 = uv[2].unk4.word;
            packet[1][0].unk1C = packet[1][1].unk1C = word2;
            tri[2].unk0[0] = D_801E76B4.unk0[1];
            tri[2].unk0[1] = D_801E76B4.unk0[3];
            tri[2].unk0[2] = D_801E76B4.unk0[4];
            packet[2][0].unkC = packet[2][1].unkC = word1;
            word3 = uv[3].unk4.word;
            packet[2][0].unk14 = packet[2][1].unk14 = word3;
            packet[2][0].unk1C = packet[2][1].unk1C = word4;
            tri[3].unk0[0] = D_801E76B4.unk0[4];
            tri[3].unk0[1] = D_801E76B4.unk0[3];
            tri[3].unk0[2] = D_801E76B4.unk0[2];
            packet[3][0].unkC = packet[3][1].unkC = word4;
            packet[3][0].unk14 = packet[3][1].unk14 = word3;
            packet[3][0].unk1C = packet[3][1].unk1C = word2;
            packet += 4;
            tri += 4;
        }
        corner++;
    }
}

static void func_801A2620(void) {
    D_801E76D4_Entry *tri;
    s32 x;
    s32 y;
    s32 dist;
    s32 i;
    s32 j;

    tri = D_801E76D4[0];
    for (i = 0; i < D_801D4D34_ROWS; i++) {
        for (j = 0; j < D_801E76D4_COLUMNS; j++, tri++) {
            x = tri->unk0[0]->unk4.vx + tri->unk0[1]->unk4.vx + tri->unk0[2]->unk4.vx;
            y = tri->unk0[0]->unk4.vy + tri->unk0[1]->unk4.vy + tri->unk0[2]->unk4.vy;
            tri->unkC.vx = x / 3;
            tri->unkC.vy = y / 3;
            tri->unkC.vz = 0;
            dist = SquareRoot0(tri->unk0[0]->unkC * tri->unk0[0]->unkC + tri->unk0[0]->unkE * tri->unk0[0]->unkE);
            tri->unkC.pad = dist / 35;
            tri->unk14 = tri->unk16 = tri->unk18 = 0;
            tri->unk1A = ONE;
            tri->unk1C = rand() % 6 + 1;
            tri->unk1E = rand() % 25 + 4;
            tri->unk20 = -(rand() % 8 + 2);
            tri->unk22 = rand() % 352 + 320;
        }
    }
}

static void func_801A2844(MATRIX *arg0) {
    // The first eight elements are cleared as four packed words.
    *(s32 *)&arg0->m[0][0] = *(s32 *)&arg0->m[0][2] = *(s32 *)&arg0->m[1][1] = *(s32 *)&arg0->m[2][0] = 0;
    arg0->m[0][0] = arg0->m[1][1] = arg0->m[2][2] = ONE;
}

static void func_801A2868(s32 arg0, s32 arg1, s32 arg2) {
    func_801A2868_work *work;
    func_801A20E4_packet (*packets)[2];
    func_801A20E4_packet *packet;
    D_801E76D4_Entry *tri;
    MATRIX *m;
    s32 count;
    s32 i;
    s32 j;

    work = func_800B3698(sizeof(func_801A2868_work));
    func_801A2844(&work->unk84);
    work->unk84.t[0] = 8;
    work->unk84.t[1] = 4;
    work->unk84.t[2] = D_800FA500;
    SetRotMatrix(&work->unk84);
    SetTransMatrix(&work->unk84);
    for (i = 0; i < D_801D3984_ROWS; i++) {
        for (j = 0; j < D_801D3984_COLUMNS; j++) {
            gte_ldv0(&D_801D3984[i][j].unk4);
            gte_rtps();
            gte_stsxy(&D_801D3984[i][j].unk0);
        }
    }
    for (i = 0; i < D_801D4D34_ROWS; i++) {
        for (j = 0; j < D_801D4D34_COLUMNS; j++) {
            gte_ldv0(&D_801D4D34[i][j].unk4);
            gte_rtps();
            gte_stsxy(&D_801D4D34[i][j].unk0);
        }
    }
    count = 0;
    packets = D_801D5EB4;
    tri = D_801E76D4[0];
    work->unk30 = D_800FA500;
    for (i = 0; i < D_801D4D34_ROWS; i++) {
        for (j = 0; j < D_801E76D4_COLUMNS; j++, packets++, tri++) {
            if (tri->unkC.pad < 0) {
                continue;
            }
            if (tri->unkC.pad < arg0) {
                work->unk64.t[0] = tri->unkC.vx + tri->unk14;
                work->unk64.t[1] = tri->unkC.vy + tri->unk16;
                if (work->unk64.t[0] > 168 || work->unk64.t[1] < -116) {
                    tri->unkC.pad = -1;
                    continue;
                }
                work->unk64.t[0] += 8;
                work->unk64.t[1] += 4;
                work->unk64.t[2] = work->unk30;
                if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                    tri->unk14 += tri->unk1C;
                    tri->unk1C += tri->unk1C >> 2;
                    tri->unk16 += tri->unk1E;
                    tri->unk1E += tri->unk20 >> 1;
                    tri->unk1A -= tri->unk22;
                    if (tri->unk1A < 384) {
                        tri->unk1A = 384;
                    }
                }
                work->unk44 = tri->unk0[0]->unk4;
                work->unk44.vx -= tri->unkC.vx;
                work->unk44.vy -= tri->unkC.vy;
                work->unk4C = tri->unk0[1]->unk4;
                work->unk4C.vx -= tri->unkC.vx;
                work->unk4C.vy -= tri->unkC.vy;
                work->unk54 = tri->unk0[2]->unk4;
                work->unk54.vx -= tri->unkC.vx;
                work->unk54.vy -= tri->unkC.vy;
                func_801A2844(&work->unk64);
                m = &work->unk64;
                m->m[0][0] = work->unk64.m[1][1] = tri->unk1A;
                gte_SetRotMatrix(m);
                gte_SetTransMatrix(m);
                gte_ldv3(&work->unk44, &work->unk4C, &work->unk54);
                gte_rtpt();
                if (D_801F26B8 != 0) {
                    packet = &packets[0][arg1];
                    if (tri->unk1A == 384) {
                        // Here the packet becomes a POLY_F3, whose corners follow each other.
                        packet->tag = 4 << 24;
                        packet->unk4 = 0x20FFFFFF;
                        gte_stsxy3(&packet->unk8, &packet->unkC, &packet->unk10);
                    } else {
                        packet->unk4 = arg2 | 0x26000000;
                        gte_stsxy3(&packet->unk8, &packet->unk10, &packet->unk18);
                    }
                    addPrim(D_800FA5E8->unk4064, packet);
                } else if (tri->unk1A == 384) {
                    packet = (func_801A20E4_packet *)D_801D3978;
                    packet->tag = 4 << 24;
                    packet->unk4 = 0x20FFFFFF;
                    gte_stsxy3(&packet->unk8, &packet->unkC, &packet->unk10);
                    addPrim(D_800FA5E8->unk4064, packet);
                    packet++;
                    D_801D3978 = (u8 *)packet;
                }
            } else {
                packet = &packets[0][arg1];
                packet->unk4 = arg2 | 0x24000000;
                packet->unk8 = tri->unk0[0]->unk0;
                packet->unk10 = tri->unk0[1]->unk0;
                packet->unk18 = tri->unk0[2]->unk0;
                addPrim(&D_800FA5E8->unk4064[1], packet);
            }
            count++;
        }
    }
    if (count == 0) {
        D_801F26B4 = 0;
    }
    func_800B36B8(sizeof(func_801A2868_work));
}

static s32 func_801A2E9C(D_801D3964_Node *arg0) {
    u32 colour;
    s32 depth;

    colour = EFFECT_PRIM_CODE(0x32);
    depth = (arg0->unkC << 12) / arg0->unk18;
    gte_SetFarColor(D_800E3E80.r, D_800E3E80.g, D_800E3E80.b);
    gte_ldrgb(&colour);
    gte_lddp(depth);
    gte_dpcs();
    gte_strgb(&D_800EF2D0[arg0->unkE].unk02C);
    gte_SetFarColor(D_800E3D10.r / 2, D_800E3D10.g / 2, D_800E3D10.b / 2);
    colour = 0;
    gte_ldrgb(&colour);
    gte_dpcs();
    gte_strgb(&D_800EF2D0[arg0->unkE].unk028);
    D_800EF2D0[arg0->unkE].unk028.cv.cd = 2;
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        D_800EF2D0[arg0->unkE].flags &= ~BATTLE_SLOT_FLAG_UNK04;
        D_800EF2D0[arg0->unkE].flags |= BATTLE_SLOT_FLAG_UNK800;
    }
    arg0->unkC++;
    if (arg0->unkC < arg0->unk18) {
        return 0;
    }
    D_800EF2D0[arg0->unkE].unk7 = 0;
    *(u32 *)&D_800EF2D0[arg0->unkE].unk028.cv = *(u32 *)&D_800E3D10;
    D_800EF2D0[arg0->unkE].flags &= ~BATTLE_SLOT_FLAG_UNK800;
    D_800EF2D0[arg0->unkE].flags |= arg0->unk1A;
    return 2;
}

static s32 func_801A314C(D_801D3964_Node *arg0) {
    u32 colour;
    s32 depth;

    depth = ONE - (arg0->unkC << 12) / arg0->unk18;
    D_800EF2D0[arg0->unkE].unk7 = 0;
    colour = EFFECT_PRIM_CODE(0x32);
    gte_SetFarColor(D_800E3E80.r, D_800E3E80.g, D_800E3E80.b);
    gte_ldrgb(&colour);
    gte_lddp(depth);
    gte_dpcs();
    gte_strgb(&D_800EF2D0[arg0->unkE].unk02C);
    gte_SetFarColor(D_800E3D10.r / 2, D_800E3D10.g / 2, D_800E3D10.b / 2);
    colour = 0;
    gte_ldrgb(&colour);
    gte_dpcs();
    gte_strgb(&D_800EF2D0[arg0->unkE].unk028);
    D_800EF2D0[arg0->unkE].unk028.cv.cd = 2;
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        D_800EF2D0[arg0->unkE].flags |= BATTLE_SLOT_FLAG_UNK800;
    }
    arg0->unkC++;
    if (arg0->unkC < arg0->unk18) {
        return 0;
    }
    D_800EF2D0[arg0->unkE].flags |= BATTLE_SLOT_FLAG_UNK04;
    D_800EF2D0[arg0->unkE].flags &= ~BATTLE_SLOT_FLAG_UNK800;
    D_800EF2D0[arg0->unkE].flags |= arg0->unk1A;
    return 2;
}

void func_801A33E0(s16 arg0) {
    s32 i;
    s32 start;
    s32 end;
    D_801D3964_Node *node;

    if (D_801D2B1C >= 3) {
        start = 0;
        end = 3;
    } else {
        start = 3;
        end = 7;
    }
    for (i = start; i < end; i++) {
        if (D_801F26C4[i].unk0 != 0) {
            node = func_800B2A84(&D_801D3964, func_801A2E9C);
            node->unkC = 0;
            node->unkE = i;
            node->unk18 = arg0;
            node->unk1A = D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK800;
        }
    }
}

static void func_801A34DC(s16 arg0) {
    D_801D3964_Node *task;
    s32 first;
    s32 last;
    s32 i;

    if (D_801D2B1C >= 3) {
        first = 0;
        last = 3;
    } else {
        first = 3;
        last = 7;
    }
    for (i = first; i < last; i++) {
        if (!(D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) || (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK04)) {
            D_801F26C4[i].unk0 = 0;
        } else {
            D_801F26C4[i].unk0 = 1;
            task = func_800B2A84(&D_801D3964, func_801A314C);
            task->unkC = 0;
            task->unkE = i;
            task->unk18 = arg0;
            task->unk1A = D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK800;
        }
    }
}

static s32 func_801A35F4(D_801D3964_Node *arg0) {
    s32 level;

    if (arg0->unkC < 50 && D_801F26B4 != 0) {
        if (arg0->unkC < 10) {
            func_801A1E28();
        }
        level = arg0->unkC * 12 + 128;
        if (level >= 256) {
            level = 255;
        }
        level |= (level << 16) | (level << 8);
        func_801A2868(arg0->unkC, D_800E3F78, level);
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_801A1DF4();
    }
    if (arg0->unkC == 6) {
        func_801A34DC(6);
    }
    return ++arg0->unkC > 50 ? 2 : 0;
}

static s32 func_801A36F4(D_801D3964_Node *arg0) {
    BattleSpritePrim *prim;
    func_801A36F4_work *work;
    s32 angle; // the number of frames too, for the same reason
    s32 active;
    s32 i;
    s32 j; // the first loop's radius too: the match needs one variable for both
    s32 value;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    work = func_800B3698(sizeof(func_801A36F4_work));
    prim->anim = &D_801CBA38;
    prim->flags = 0;
    work->unk0 = arg0->unk10;
    active = 0;
    for (i = 0; i < D_801F1454_COUNT; i++) {
        if (D_801F1454[i].unk0 & D_801F1454_UNK0_FLAG_1) {
            prim->frame = D_801F1454[i].unk4;
            angle = D_801F1454[i].unk8.vz;
            j = D_801F1454[i].unk8.vx;
            work->unk8.vx = work->unk0.vx + ((j * rcos(angle)) >> 12);
            work->unk8.vy = D_801F1454[i].unk8.vy;
            work->unk8.vz = work->unk0.vz + ((j * rsin(angle)) >> 12);
            func_800C96E4(&work->unk8, D_801F1454[i].unk6, -(D_801F1454[i].unk6 >> 4));
            D_801D3978 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D3978);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801F1454[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801F1454[i].unk0 = 0;
                } else {
                    active++;
                    D_801F1454[i].unk8.vx -= D_801F1454[i].unk10.vx;
                    D_801F1454[i].unk8.vy += D_801F1454[i].unk10.vy;
                    D_801F1454[i].unk8.vz += D_801F1454[i].unk10.vz;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_801A36F4_work));
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 67) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < D_801F1454_COUNT; j++) {
                if (D_801F1454[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801F1454_COUNT) {
                break;
            }
            D_801F1454[j].unk0 = D_801F1454_UNK0_FLAG_1;
            D_801F1454[j].unk4 = 0;
            D_801F1454[j].unk6 = rand() % 768 + 0x180;
            D_801F1454[j].unk8.vx = rand() % 8000 + 600;
            value = rand() % 3000 - 200;
            D_801F1454[j].unk8.vy = -value;
            D_801F1454[j].unk8.vz = rand() % 4096;
            angle = rand() % 14 + 31;
            D_801F1454[j].unk10.vx = D_801F1454[j].unk8.vx / angle;
            D_801F1454[j].unk10.vy = (arg0->unk10.vy - D_801F1454[j].unk8.vy) / angle;
            D_801F1454[j].unk10.vz = -(rand() % 30 + 10);
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 31 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A3B88(D_801D3964_Node *arg0) {
    SVECTOR pos;
    BattleSpritePrim *prim;
    s32 angle;
    s32 value; // the radius, then the frame within a part of the movement

    value = arg0->unk10.pad + arg0->unk20;
    pos.vx = (value * rcos(arg0->unk18)) >> 12;
    pos.vy = 0;
    pos.vz = (value * rsin(arg0->unk18)) >> 12;
    ApplyMatrixSV(&D_801F2534[arg0->unkE], &pos, &pos);
    pos.vx += D_801F2534[arg0->unkE].t[0];
    pos.vy += D_801F2534[arg0->unkE].t[1];
    pos.vz += D_801F2534[arg0->unkE].t[2];
    func_800C96E4(&pos, arg0->unk1C, -(arg0->unk1C >> 4));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801CB95C;
    prim->frame = arg0->unkC & 7;
    prim->flags = 0;
    D_801D3978 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D3978);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    value = arg0->unkC;
    if (value < 6) {
        arg0->unk20 -= arg0->unk22;
        arg0->unk22 -= arg0->unk22 / 20;
    } else {
        value -= 6;
        if (value < 52) {
            if (value == 0) {
                arg0->unk22 = arg0->unk20;
            }
            arg0->unk1A += 120;
            arg0->unk20 = arg0->unk22 + ((rsin(arg0->unk1A) * 400) >> 12);
            arg0->unk18 += 60;
        } else {
            value -= 52;
            if (value < 16) {
                if (value == 0) {
                    arg0->unk22 = arg0->unk20;
                    arg0->unk1A = (arg0->unk10.pad + arg0->unk22) / 8;
                }
                angle = value << 7;
                if (value >= 8) {
                    arg0->unk22 -= arg0->unk1A;
                }
                arg0->unk20 = arg0->unk22 + ((rsin(angle) * 3000) >> 12);
                arg0->unk18 += 30;
            } else {
                value -= 16;
                if (value <= 0) {
                    arg0->unk20 = -arg0->unk10.pad;
                }
            }
        }
    }
    return ++arg0->unkC > 74 ? 2 : 0;
}

static s32 func_801A3E98(D_801D3964_Node *arg0) {
    SVECTOR rot;
    D_801D3964_Node *node;
    s32 start;
    s32 i; // the frame at the end too, which the match needs

    rot.vx = arg0->unk1C;
    rot.vy = 0;
    rot.vz = arg0->unk20;
    RotMatrix(&rot, &D_801F2534[arg0->unkE]);
    D_801F2534[arg0->unkE].t[0] = arg0->unk10.vx;
    D_801F2534[arg0->unkE].t[1] = arg0->unk10.vy;
    D_801F2534[arg0->unkE].t[2] = arg0->unk10.vz;
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        start = rand() % 4096;
        for (i = 0; i < 8; i++) {
            node = func_800B2A84(&D_801D3964, func_801A3B88);
            node->unkC = 0;
            node->unkE = arg0->unkE;
            node->unk10.pad = (D_800EF2D0[arg0->unk1A].unk026 * 275) >> 9;
            node->unk10.pad = node->unk10.pad * 3 / 4;
            node->unk18 = (start + i * 512) & 0xFFF;
            node->unk1A = 0x800;
            node->unk1C = 0xA00;
            node->unk1E = i;
            node->unk20 = 4000;
            node->unk22 = 600;
        }
    }
    i = arg0->unkC;
    if (i >= 6) {
        i -= 6;
        if (i < 52) {
            arg0->unk1C += arg0->unk1E;
            arg0->unk20 += arg0->unk22;
        }
    }
    return ++arg0->unkC > 74 ? 2 : 0;
}

static s32 func_801A40BC(D_801D3964_Node *arg0) {
    BattleSpritePrim *prim;
    func_801A40BC_work *work;
    s32 level;
    s32 active;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    work = func_800B3698(sizeof(func_801A40BC_work));
    active = 0;
    prim->anim = &D_801CB8E8;
    prim->flags = BATTLE_SPRITE_FLAG_COLOUR | BATTLE_SPRITE_FLAG_UV_INSET;
    work->unk0.vx = 0;
    work->unk0.vy = 0;
    work->unk0.vz = 450;
    RotMatrix(&work->unk0, &work->unk8);
    work->unk8.t[0] = 0;
    work->unk8.t[1] = 0;
    work->unk8.t[2] = D_800FA500;
    for (i = 0; i < D_801F1DB4_COUNT; i++) {
        if (D_801F1DB4[i].unk0 & D_801F1454_UNK0_FLAG_1) {
            level = D_801F1DB4[i].unk8.pad * 21;
            if (level > 128) {
                level = 128;
            }
            level |= (level << 16) | (level << 8);
            // The four colour bytes are written a word at a time.
            *(s32 *)&prim->colour = level;
            prim->frame = D_801F1DB4[i].unk4;
            // The first eight elements are cleared as four packed words.
            *(s32 *)&work->unk28.m[0][0] = *(s32 *)&work->unk28.m[0][2] = *(s32 *)&work->unk28.m[1][1] = *(s32 *)&work->unk28.m[2][0] = 0;
            work->unk28.t[0] = D_801F1DB4[i].unk8.vx;
            work->unk28.t[1] = D_801F1DB4[i].unk8.vy;
            work->unk28.t[2] = D_801F1DB4[i].unk8.vz;
            work->unk28.m[0][0] = work->unk28.m[1][1] = work->unk28.m[2][2] = D_801F1DB4[i].unk6;
            CompMatrix(&work->unk8, &work->unk28, &work->unk28);
            SetRotMatrix(&work->unk28);
            SetTransMatrix(&work->unk28);
            D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->unk4064, 14, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if (++D_801F1DB4[i].unk8.pad < D_801F1DB4[i].unk10.pad) {
                    active++;
                    D_801F1DB4[i].unk8.vy += D_801F1DB4[i].unk10.vy;
                    D_801F1DB4[i].unk10.vy += D_801F1DB4[i].unk10.vy >> 3;
                } else {
                    D_801F1DB4[i].unk0 = 0;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_801A40BC_work));
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 59) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < D_801F1DB4_COUNT; j++) {
                if (D_801F1DB4[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801F1DB4_COUNT) {
                break;
            }
            D_801F1DB4[j].unk0 = D_801F1454_UNK0_FLAG_1;
            D_801F1DB4[j].unk4 = rand() & 3;
            D_801F1DB4[j].unk6 = rand() % 144 + 0x80;
            D_801F1DB4[j].unk8.vx = rand() % 340 - 170;
            D_801F1DB4[j].unk8.vy = rand() % 350 - 50;
            D_801F1DB4[j].unk8.vz = 0;
            D_801F1DB4[j].unk8.pad = 0;
            D_801F1DB4[j].unk10.vy = -(rand() % 10 + 1);
            D_801F1DB4[j].unk10.pad = rand() % 10 + 10;
        }
    }
    if (++arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A44E4(D_801D3964_Node *arg0) {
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
    prim->dispatch = D_801CDAFC;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC < 8) {
        prim->depth = ONE - (arg0->unkC << 9);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801D3978 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D3978);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    return ++arg0->unkC > 57 ? 2 : 0;
}

static s32 func_801A4650(D_801D3964_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    u32 *ot;
    func_801A1B2C_arg0 *prim;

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
    prim = func_800B3698(sizeof(func_801A1B2C_arg0));
    prim->unk0 = D_801D01CC;
    prim->unk8.word = 0;
    prim->unk20 = 0x33;
    prim->unk24 = D_801D2A14[arg0->unk22 & 0xF];
    prim->unk10 = 0;
    prim->unk14 = arg0->unkC * arg0->unk20;
    prim->unk18.x = 0;
    prim->unk18.y = 128;
    prim->unk18.w = 64;
    prim->unk18.h = 128;
    if (arg0->unkC < 56) {
        prim->unkC = ONE - arg0->unkC * 73;
        prim->unk20 |= 0xC0;
    }
    ot = D_800FA5E8->ot;
    D_800FA5F0 = (s32)func_801A1B2C(prim, ot, 2, (func_801A1B2C_prim *)D_800FA5F0);
    func_800B36B8(sizeof(func_801A1B2C_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk22++;
    return ++arg0->unkC > 57 ? 2 : 0;
}

static s32 func_801A4814(D_801D3964_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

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
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801CD114;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 8) {
        prim->depth = (arg0->unkC - 8) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801D3978 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D3978);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 32;
    return ++arg0->unkC > 15 ? 2 : 0;
}

static s32 func_801A498C(D_801D3964_Node *arg0) {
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
    rot.vx = arg0->unk18;
    rot.vy = arg0->unk10.pad;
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
    prim->dispatch = D_801CCBFC;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC < 8) {
        prim->depth = ONE - (arg0->unkC << 9);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    } else if (arg0->unkC >= 16) {
        prim->depth = (arg0->unkC - 16) * 409;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801D3978 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D3978);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 12) {
        arg0->unk18 += arg0->unk1A;
        arg0->unk1A += arg0->unk1A >> 4;
    }
    return ++arg0->unkC > 25 ? 2 : 0;
}

static MATRIX *func_801A4B8C(SVECTOR *arg0, s16 arg1, s32 arg2) {
    DVECTOR sxy;

    D_801D2AF4.m[2][2] = arg1;
    D_801D2AF4.m[1][1] = arg1;
    D_801D2AF4.m[0][0] = arg1;
    SetRotMatrix(&D_800F02C8);
    SetTransMatrix(&D_800F02C8);
    gte_ldv0(arg0);
    gte_rtps();
    gte_stsxy(&sxy);
    D_801D2AF4.t[0] = sxy.vx - 160;
    D_801D2AF4.t[1] = sxy.vy - 108;
    D_801D2AF4.t[2] = D_800FA500 + arg2;
    SetRotMatrix(&D_801D2AF4);
    SetTransMatrix(&D_801D2AF4);
    return &D_801D2AF4;
}

#ifdef NON_MATCHING
s32 func_801A4C50(D_801D3964_Node *arg0) {
    SVECTOR pos;
    MATRIX m;
    VECTOR from;
    VECTOR to;
    VECTOR axis;
    BattleSpritePrim *prim;
    s32 dist;
    s32 i; // the colour too, which the match needs

    from.vx = 0;
    from.vy = 0;
    from.vz = -ONE;
    to.vx = D_800E3D70.vx - arg0->unk10.vx;
    to.vy = D_800E3D70.vy - arg0->unk10.vy;
    to.vz = D_800E3D70.vz - arg0->unk10.vz;
    VectorNormal(&to, &to);
    func_800C6F88(func_800C6EAC(&from, &to, &axis), &m, &axis);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801CB840;
    prim->flags = 0;
    if (arg0->unkC < 2) {
        i = arg0->unkC << 6;
        i = (i << 16) | (i << 8);
        *(s32 *)&prim->colour = i;
        prim->flags |= BATTLE_SPRITE_FLAG_COLOUR;
    } else if (arg0->unkC >= 16) {
        i = 128 - (arg0->unkC - 16) * 16;
        i = (i << 16) | (i << 8);
        *(s32 *)&prim->colour = i;
        prim->flags |= BATTLE_SPRITE_FLAG_COLOUR;
    }
    from.vx = -512 - arg0->unkC * 300;
    from.vy = -256 - arg0->unkC * 30;
    from.vz = arg0->unkC * 25 - 3584;
    VectorNormal(&from, &from);
    for (i = 0; i < D_801D29D4_COUNT; i++) {
        dist = (D_801D29D4[i].unk4 * 125) >> 8;
        pos.vx = (dist * from.vx) >> 12;
        pos.vy = (dist * from.vy) >> 12;
        pos.vz = (dist * from.vz) >> 12;
        ApplyMatrixSV(&m, &pos, &pos);
        pos.vx += m.t[0];
        pos.vy += m.t[1];
        pos.vz += m.t[2];
        func_801A4B8C(&pos, D_801D29D4[i].unk2, 0);
        prim->frame = D_801D29D4[i].unk0;
        D_801D3978 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D3978);
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    return ++arg0->unkC > 23 ? 2 : 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A4C50);
#endif

#ifdef NON_MATCHING
s32 func_801A4F40(D_801D3964_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR unused; // the original's stack frame has room for it
    MATRIX *view;
    BattleEffectPrim *prim;

    view = func_800C96E4(&arg0->unk10, arg0->unk1C, 0);
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &m);
    MulMatrix2(view, &m);
    SetRotMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801CC34C;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    prim->unk08.word = 0;
    D_801D3978 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 13, (s32)D_801D3978);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1C += arg0->unk1E;
    if (arg0->unk1C < 0) {
        arg0->unk1C = 0x7FFF;
    }
    arg0->unk1E += arg0->unk1E / 8;
    return ++arg0->unkC > 23 ? 2 : 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_175/nonmatchings/effect_175", func_801A4F40);
#endif

static s32 func_801A508C(D_801D3964_Node *arg0) {
    SVECTOR rot; // unused, like matrix and scale
    MATRIX matrix;
    VECTOR scale;
    MATRIX *m;
    BattleEffectPrim *prim;

    m = func_801A4B8C(&arg0->unk10, arg0->unk1C, 0);
    m->m[0][0] = arg0->unk1C;
    m->m[1][1] = ONE;
    SetRotMatrix(m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801CBD6C;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC < 4) {
        prim->depth = ONE - (arg0->unkC << 10);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    } else if (arg0->unkC >= 18) {
        prim->depth = (arg0->unkC - 18) * 682;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 14, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 8) {
        arg0->unk1C -= arg0->unk1E;
        arg0->unk1E -= arg0->unk1E / 6;
    }
    return ++arg0->unkC > 24 ? 2 : 0;
}

static s32 func_801A5218(D_801D3964_Node *arg0) {
    SVECTOR pos;
    D_801D3964_Node *node;
    D_801D3964_Node *other;
    D_801D3964_Node *again;
    s32 start;
    s32 angle; // the next target too, which the match needs
    s32 i;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_800C6DEC(&D_800EF2D0[arg0->unk20], &arg0->unk10);
        D_801F26B8 = 1;
        D_801F26B4 = 1;
    }
    if (arg0->unkC == 3) {
        func_801A20E4();
    }
    if (arg0->unkC == 4) {
        func_801A2620();
    }
    if (arg0->unkC == 5) {
        node = func_800B2A84(&D_801D3964, func_801A35F4);
        node->unkC = 0;
        D_801D2B1C = arg0->unk20;
    }
    if (arg0->unkC == 1) {
        node = func_800B2A84(&D_801D3964, func_801A36F4);
        node->unkC = 0;
        node->unk10 = arg0->unk10;
    }
    if (arg0->unkC == 6) {
        node = func_800B2A84(&D_801D3964, func_801A3E98);
        node->unkC = 0;
        node->unkE = 0;
        node->unk10 = arg0->unk10;
        node->unk1A = arg0->unk20;
        node->unk1C = 0;
        node->unk1E = rand() % 50 + 60;
        node->unk20 = 0;
        node->unk22 = rand() % 40 + 30;
        other = func_800B2A84(&D_801D3964, func_801A3E98);
        other->unkC = 0;
        other->unkE = 1;
        other->unk10 = arg0->unk10;
        other->unk1A = arg0->unk20;
        other->unk1C = 0;
        other->unk1E = -node->unk1E;
        other->unk20 = 0;
        other->unk22 = -node->unk22;
    }
    if (arg0->unkC == 16) {
        node = func_800B2A84(&D_801D3964, func_801A40BC);
        node->unkC = 0;
    }
    if (arg0->unkC == 30) {
        D_801F26B8 = 0;
        func_800BB084(D_801BF420);
    }
    if (arg0->unkC == 31) {
        node = func_800B2A84(&D_801D3964, func_801A44E4);
        node->unkC = 0;
        node->unk10 = arg0->unk10;
        node->unk10.vy += 500;
        node->unk1C = ONE;
        node->unk18 = rand() % 4096;
        node->unk1A = rand() % 20 + 30;
    }
    if (arg0->unkC == 31) {
        node = func_800B2A84(&D_801D3964, func_801A4650);
        node->unkC = 0;
        node->unk10 = arg0->unk10;
        node->unk10.vy += 600;
        node->unk1C = ONE;
        node->unk20 = 12;
        node->unk22 = 0;
        node = func_800B2A84(&D_801D3964, func_801A4650);
        node->unkC = 0;
        node->unk10 = arg0->unk10;
        node->unk10.vy += 600;
        node->unk1C = 0xF00;
        node->unk20 = 4;
        node->unk22 = 8;
    }
    if (arg0->unkC >= 31 && arg0->unkC < 74 && arg0->unkC % 6 == 1) {
        node = func_800B2A84(&D_801D3964, func_801A4814);
        node->unkC = 0;
        node->unk10 = arg0->unk10;
        node->unk10.vy += 1500;
        node->unk1C = node->unk1E = 682;
    }
    if (arg0->unkC == 45) {
        start = rand() % 4096;
        for (i = 0; i < 12; i++) {
            node = func_800B2A84(&D_801D3964, func_801A498C);
            node->unkC = 0;
            node->unkE = D_801D2990[i] * 3;
            angle = ((i << 12) / 12 + start) & 0xFFF;
            node->unk10.vx = arg0->unk10.vx + ((rcos(angle) * 2100) >> 12);
            node->unk10.vy = arg0->unk10.vy + 1400;
            node->unk10.vz = arg0->unk10.vz + ((rsin(angle) * 2100) >> 12);
            node->unk10.pad = 0xC00 - angle;
            node->unk18 = 0;
            node->unk1A = rand() % 30 + 30;
            node->unk1C = ONE;
        }
    }
    if (arg0->unkC == 66) {
        node = func_800B2A84(&D_801D3964, func_801A4C50);
        node->unkC = 0;
        node->unk10 = arg0->unk10;
    }
    if (arg0->unkC == 78) {
        node = func_800B2A84(&D_801D3964, func_801A4F40);
        node->unkC = 0;
        node->unk10 = arg0->unk10;
        node->unk18 = rand() % 4096;
        node->unk1A = 40;
        node->unk1C = 0;
        node->unk1E = 320;
        node = func_800B2A84(&D_801D3964, func_801A4F40);
        node->unkC = 0;
        node->unk10 = arg0->unk10;
        node->unk18 = rand() % 4096;
        node->unk1A = -40;
        node->unk1C = 0;
        node->unk1E = 640;
    }
    if (arg0->unkC == 90) {
        node = func_800B2A84(&D_801D3964, func_801A508C);
        node->unkC = 0;
        node->unk10 = arg0->unk10;
        node->unk1C = 0x3C00;
        node->unk1E = 0xA00;
        node->unk20 = node->unk1E * 6;
    }
    if (arg0->unkC >= 103) {
        if (arg0->unkC == 103) {
            func_801A1DC4();
            func_801A33E0(8);
        }
        func_800C6DB4(ONE - ((arg0->unkC - 103) << 9), 0);
    }
    if (arg0->unkC == 106) {
        func_800BFE1C(D_801D2B18->anims[arg0->unkE].parts);
    }
    if (arg0->unkC == 111) {
        angle = arg0->unkE + 1;
        if (D_801D2B18->anims->unk011 >= angle) {
            again = func_800B2A84(&D_801D3964, func_801A5218);
            again->unkC = 0;
            again->unkE = angle;
            again->unk20 = D_801D2B18->anims[angle].parts->half[0].unk0;
        }
    }
    if (arg0->unkC == 1) {
        func_800C6DEC(&D_800EF2D0[arg0->unk20], &pos);
        func_800C4784(D_801D26F4, 1, &pos);
    }
    if (++arg0->unkC < 112) {
        return 0;
    }
    if (arg0->unkE == D_801D2B18->anims->unk011) {
        func_800C6DB4(0, 0);
    }
    return 2;
}

static s32 func_801A5BC8(D_801D2B44_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801D3974, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

static s32 func_801A5C20(D_801D2B44_Node *arg0) {
    s32 count;
    D_801D2B44_Node *node;

    D_801D3978 = (arg0->unkC & 1) ? D_801D3974 + 0xC000 : D_801D3974;
    count = func_800B2B68(&D_801D3964);
    if (count == 0 && !(D_801D2B18->flags & EFFECT_ANIMSET_FLAG_UNK02)) {
        node = func_800B2A84(&D_801D2B44, func_801A5BC8);
        node->unkC = 0;
        node->unkE = 0;
    }
    arg0->unkC++;
    return (count == 0) * 2;
}
