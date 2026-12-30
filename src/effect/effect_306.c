/**
 * @file effect_306.c
 * @brief Degenerator (Quistis)
 */
#include "common.h"
#include "battle/bc_object11.h"
#include "effect/lib/emit_mode.h"
#include "battle/bc_object9.h"
#include "battle/bc_object16.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "effect/effect_306.h"
#include "psxsdk/inline_c.h"
#include "effect/gte_func_801A2144.h"
#include "psxsdk/libc.h"

#define D_801E5BA8_UNK0_FLAG_1 0x1

#define D_801A6CF0_SIZE 0x20000

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801E4D48_Node;

extern s32 D_801E3B34[];

#define D_801E5BA8_UNK0_FLAG_2 0x2

#define D_801E5BA8_COUNT 100

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801E5BA8_Entry;

extern D_801E5BA8_Entry D_801E5BA8[D_801E5BA8_COUNT];

extern BattleSpriteAnim D_801DFAF8;

extern s32 D_801E4D3C;

extern u32 D_801E4D08[];

extern s32 D_801E127C[];

extern s32 D_801DFC8C[];

extern BattleSpriteAnim D_801DF910;

#define D_801E7928_COUNT 32

#define D_801E6508_COUNT 5

extern MATRIX D_801E7928[D_801E7928_COUNT];

typedef struct {
    /** 0x000 */ s32 unk0;
    /** 0x004 */ MATRIX unk4[D_801E7928_COUNT];
} D_801E6508_Entry;

extern D_801E6508_Entry D_801E6508[D_801E6508_COUNT];

extern s32 D_801E4D40;

extern u32 D_801E4CF4[];

static void func_801A24BC(BattleEffectSlot *arg0);

static void func_801A2434(struct EffectAttachment *arg0, MATRIX *arg1);

static void func_801A23AC(struct EffectAttachment *arg0, MATRIX *arg1);

typedef struct {
    /** 0x00 */ func_800BB1B4_arg1 unk0;
    /** 0x2C */ s32 unk2C;
    /** 0x30 */ s32 unk30;
    /** 0x34 */ u8 pad34[0x38 - 0x34];
    /** 0x38 */ s32 unk38;
    /** 0x3C */ s32 unk3C;
    /** 0x40 */ u8 pad40[0x60 - 0x40];
    /** 0x60 */ SVECTOR unk60;
    /** 0x68 */ MATRIX unk68;
} func_801A1E68_arg0;

static void func_801A1E68(func_801A1E68_arg0 *arg0, BattleEffectSlot *arg1);

static s32 func_801A1B9C(EffectMesh *arg0, func_801A1E68_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4);

static void *func_801A152C(func_801A1E68_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801A24BC_work;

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
} func_801A0888_prim;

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
} func_801A0D98_prim;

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
} func_801A0498_prim;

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
} func_801A13A8_arg0;

void *func_801A13A8(func_801A13A8_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

static void *func_801A0D98(func_801A13A8_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

void *func_801A0888(func_801A13A8_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

static void *func_801A0498(func_801A13A8_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

static void *func_801A0104(func_801A13A8_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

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
} func_801A0104_prim;

extern s32 D_801E5B9C;

extern u8 *D_801E5B98;

extern func_800B2A84_List D_801E5B88;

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
} D_801E5B88_Node;

#define D_801E7D28_COUNT 7

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ u8 pad6[0x8 - 0x6];
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801E7D28_Entry;

extern D_801E7D28_Entry D_801E7D28[D_801E7D28_COUNT];

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ u8 pad14[0x9C - 0x14];
} func_801A3EF4_slot; // how the function sees a BattleEffectSlot

#define D_801E4D48_COUNT 2
#define D_801E4D78_COUNT 100

extern u8 D_801A4D94[];
extern func_800B3B54_arg2 D_801A517C;
extern u8 D_801A6CF0[];
extern s32 D_801E43E4[];
extern u8 D_801E4AD4[];
extern EffectAnimSet *D_801E4D38;
extern D_801E4D48_Node D_801E4D48[D_801E4D48_COUNT];
extern func_800B2A84_List D_801E4D68;
extern D_801E5B88_Node D_801E4D78[D_801E4D78_COUNT];
extern struct EffectMesh D_801E7DD8;
extern SVECTOR D_801E7DF8;
extern SVECTOR D_801E7E00;

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0);
static s32 func_801A2C10(D_801E5B88_Node *arg0);
static s32 func_801A2D88(D_801E5B88_Node *arg0);
static s32 func_801A2EFC(D_801E5B88_Node *arg0);
static s32 func_801A30D4(D_801E5B88_Node *arg0);
static s32 func_801A3200(D_801E5B88_Node *arg0);
static s32 func_801A3CE8(D_801E5B88_Node *arg0);
static s32 func_801A385C(D_801E5B88_Node *arg0);
static s32 func_801A35E0(D_801E5B88_Node *arg0);
void func_801A2D54(void);
void func_801A2D24(void);
static void func_801A3AE4(s16 arg0);
static s32 func_801A4198(D_801E4D48_Node *arg0);
static s32 func_801A4D28(D_801E5B88_Node *arg0);

static s32 func_801A2900(D_801E5B88_Node *arg0);
void func_801A3B84(s16 arg0);
static s32 func_801A3EF4(D_801E5B88_Node *arg0);
static s32 func_801A41FC(D_801E5B88_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801E4D48_Node *head;
    D_801E5B88_Node *task;
    s32 i;

    D_801E5B98 = D_801A6CF0;
    D_801E4D38 = arg0;
    D_801E4D3C = arg0->anims->parts->half[0].unk0;
    D_801E4D40 = arg0->slot;
    func_800B2A00(&D_801E4D68, D_801E4D48, sizeof(D_801E4D48_Node), D_801E4D48_COUNT);
    head = func_800B2A84(&D_801E4D68, func_801A4D28);
    head->unkC = 0;
    func_800B2A00(&D_801E5B88, D_801E4D78, sizeof(D_801E5B88_Node), D_801E4D78_COUNT);
    task = func_800B2A84(&D_801E5B88, func_801A41FC);
    task->unkC = 0;
    for (i = 0; i < D_801E5BA8_COUNT; i++) {
        D_801E5BA8[i].unk0 = 0;
    }
    func_800C3BE0(D_801A4D94);
    func_800BB084(D_801A6CF0);
    return &D_801E4D68;
}

static void *func_801A0104(func_801A13A8_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitTexTri *tri;
    func_801A0104_prim *prim;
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

static void *func_801A0498(func_801A13A8_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitTexQuad *quad;
    func_801A0498_prim *prim;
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
void *func_801A0888(func_801A13A8_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudTexTri *tri;
    func_801A0888_prim *prim;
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
INCLUDE_ASM("asm/ovl/effect_306/nonmatchings/effect_306", func_801A0888);
#endif

static void *func_801A0D98(func_801A13A8_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudTexQuad *quad;
    func_801A0D98_prim *prim;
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

void *func_801A13A8(func_801A13A8_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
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
        arg3 = func_801A0104(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A0498(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }

    arg0->unk24 += 2;
    if (*arg0->unk24 != 0) {
        arg3 = func_801A0888(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A0D98(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    return arg3;
}

static void *func_801A152C(func_801A1E68_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectMeshTri *tri = (EffectMeshTri *)arg0->unk0.unk00;
    EffectMeshQuad *quad;
    SVECTOR *verts = (SVECTOR *)arg0->unk0.unk04;
    POLY_FT3 *ft3 = arg3;
    POLY_FT4 *ft4;
    u32 uv1;
    u32 code;
    s32 uv23;
    s32 i;

    for (i = 0; i < arg0->unk0.unk08; i++, tri++) {
        gte_ldv3(&verts[tri->idx0 & EFFECT_MESH_INDEX_MASK], &verts[tri->idx1 & EFFECT_MESH_INDEX_MASK], &verts[tri->idx2 & EFFECT_MESH_INDEX_MASK]);
        gte_rtpt();
        ft3->tag = EFFECT_PRIM_TAG(POLY_FT3);
        uv1 = *(u32 *)&tri->uv1;
        code = (uv1 & (EFFECT_MESH_TPAGE_ABE << 16)) | EFFECT_PRIM_CODE(0x24);
        *(u32 *)&ft3->r0 = arg0->unk0.unk1C.word | code;
        *(u32 *)&ft3->u0 = tri->uv0;
        *(u32 *)&ft3->u1 = uv1 & 0x1FFFFFF;
        gte_stflg(&arg0->unk3C);
        if (arg0->unk3C & EFFECT_GTE_OUT_OF_RANGE) {
            continue;
        }
        gte_nclip();
        gte_stopz(&arg0->unk30);
        if (arg0->unk30 <= 0) {
            continue;
        }
        gte_stsxy3(&ft3->x0, &ft3->x1, &ft3->x2);
        gte_avsz3();

        *(s32 *)&ft3->u2 = *(s32 *)&tri->idx2 >> 16;
        gte_stotz(&arg0->unk38);
        addPrim(&arg1[arg0->unk38 >> arg2], ft3);
        ft3++;
    }
    quad = (EffectMeshQuad *)tri;
    ft4 = (POLY_FT4 *)ft3;
    for (i = 0; i < arg0->unk0.unk0A; i++, quad++) {
        gte_ldv3(&verts[quad->idx0 & EFFECT_MESH_INDEX_MASK], &verts[quad->idx1 & EFFECT_MESH_INDEX_MASK], &verts[quad->idx2 & EFFECT_MESH_INDEX_MASK]);
        gte_rtpt();
        ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
        uv1 = *(u32 *)&quad->uv1;
        code = (uv1 & (EFFECT_MESH_TPAGE_ABE << 16)) | EFFECT_PRIM_CODE(0x2C);
        *(u32 *)&ft4->r0 = arg0->unk0.unk1C.word | code;
        *(u32 *)&ft4->u0 = quad->uv0;
        *(u32 *)&ft4->u1 = uv1 & 0x1FFFFFF;
        gte_stflg(&arg0->unk3C);
        if (arg0->unk3C & EFFECT_GTE_OUT_OF_RANGE) {
            continue;
        }
        gte_nclip();
        gte_stopz(&arg0->unk30);
        if (arg0->unk30 <= 0) {
            continue;
        }
        gte_stsxy3(&ft4->x0, &ft4->x1, &ft4->x2);
        gte_ldv0(&verts[quad->idx3 & EFFECT_MESH_INDEX_MASK]);
        gte_rtps();
        uv23 = *(s32 *)&quad->uv2;
        *(s32 *)&ft4->u2 = uv23;
        *(s32 *)&ft4->u3 = uv23 >> 16;
        gte_stsxy(&ft4->x3);
        gte_avsz4();
        gte_stotz(&arg0->unk38);
        addPrim(&arg1[arg0->unk38 >> arg2], ft4);
        ft4++;
    }
    return ft4;
}

void *func_801A18D0(func_801A1E68_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectMeshTri *tri = (EffectMeshTri *)arg0->unk0.unk00;
    EffectMeshQuad *quad;
    SVECTOR *verts = (SVECTOR *)arg0->unk0.unk04;
    POLY_FT3 *ft3 = arg3;
    POLY_FT4 *ft4;
    s32 uv23;
    s32 i;

    for (i = 0; i < arg0->unk0.unk08; tri++, i++) {
        gte_ldv3(&verts[tri->idx0 & EFFECT_MESH_INDEX_MASK], &verts[tri->idx1 & EFFECT_MESH_INDEX_MASK], &verts[tri->idx2 & EFFECT_MESH_INDEX_MASK]);
        gte_rtpt();
        ft3->tag = EFFECT_PRIM_TAG(POLY_FT3);
        *(u32 *)&ft3->r0 = EFFECT_PRIM_CODE(0x24) | 0x808080;
        *(u32 *)&ft3->u0 = tri->uv0;
        *(u32 *)&ft3->u1 = *(u32 *)&tri->uv1;
        gte_stsxy3(&ft3->x0, &ft3->x1, &ft3->x2);
        gte_avsz3();

        *(s32 *)&ft3->u2 = *(s32 *)&tri->idx2 >> 16;
        gte_stotz(&arg0->unk38);
        addPrim(&arg1[arg0->unk38 >> arg2], ft3);
        ft3++;
    }
    quad = (EffectMeshQuad *)tri;
    ft4 = (POLY_FT4 *)ft3;
    for (i = 0; i < arg0->unk0.unk0A; quad++, i++) {
        gte_ldv3(&verts[quad->idx0 & EFFECT_MESH_INDEX_MASK], &verts[quad->idx1 & EFFECT_MESH_INDEX_MASK], &verts[quad->idx2 & EFFECT_MESH_INDEX_MASK]);
        gte_rtpt();
        ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
        *(u32 *)&ft4->r0 = EFFECT_PRIM_CODE(0x2C) | 0x808080;
        *(u32 *)&ft4->u0 = quad->uv0;
        *(u32 *)&ft4->u1 = *(u32 *)&quad->uv1;
        gte_stsxy3(&ft4->x0, &ft4->x1, &ft4->x2);
        gte_ldv0(&verts[quad->idx3 & EFFECT_MESH_INDEX_MASK]);
        gte_rtps();
        uv23 = *(s32 *)&quad->uv2;
        *(s32 *)&ft4->u2 = uv23;
        *(s32 *)&ft4->u3 = uv23 >> 16;
        gte_stsxy(&ft4->x3);
        gte_avsz4();
        gte_stotz(&arg0->unk38);
        addPrim(&arg1[arg0->unk38 >> arg2], ft4);
        ft4++;
    }
    return ft4;
}

static s32 func_801A1B9C(EffectMesh *arg0, func_801A1E68_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4) {
    u32 *offsets;
    EffectJoint *joints;
    MATRIX *mtx;
    s32 count;
    s16 *stream;
    SVECTOR *out;
    s32 i;
    s32 j;
    s32 jointCount;
    s32 n;

    joints = arg0->skeleton->joints;
    offsets = arg0->parts;
    count = *offsets++;
    for (i = 0; i < count; i++) {
        stream = (s16 *)((u8 *)arg0->parts + *offsets++);
        if (arg1->unk0.unk20 & (1 << i)) {
            jointCount = *stream++;

            out = (SVECTOR *)arg1->unk0.unk04;
            for (j = 0; j < jointCount; j++) {
                mtx = &joints[*stream++].mtx;
                gte_SetRotMatrix(mtx);
                gte_SetTransMatrix(mtx);
                n = *stream++;

                while (n > 0) {
                    gte_func_801A2144_ld(stream);
                    stream += 3;
                    gte_rt();
                    n--;
                    gte_func_801A2144_st(out);
                    out->vx += (arg1->unk60.vx - out->vx) * arg1->unk2C >> 12;
                    out->vy += (arg1->unk60.vy - out->vy) * arg1->unk2C >> 12;
                    out->vz += (arg1->unk60.vz - out->vz) * arg1->unk2C >> 12;
                    out++;
                }
            }

            stream = (s16 *)(((u32)stream + 3) & ~3);
            arg1->unk0.unk08 = *stream++;
            arg1->unk0.unk0A = *stream++;
            arg1->unk0.unk0C = *stream++;
            arg1->unk0.unk0E = *stream++;
            stream += 2;
            arg1->unk0.unk00 = stream;
            gte_SetRotMatrix(&D_800F02C8);
            gte_SetTransMatrix(&D_800F02C8);

            arg4 = (s32)func_801A152C(arg1, arg2, arg3, (void *)arg4);
        }
    }
    return arg4;
}

static void func_801A1E68(func_801A1E68_arg0 *arg0, BattleEffectSlot *arg1) {
    struct EffectAttachment *attach = &arg1->unk060;

    if (!(arg1->flags & BATTLE_SLOT_FLAG_UNK20)) {
        D_800FA5F0 = func_800BC060(arg1, D_800FA5E8->unk4064, 16, D_800FA5F0);
    }
    CompMatrix(&D_800F02C8, &arg1->mtx, &arg0->unk68);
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
    D_800FA5F0 = func_801A1B9C(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800BC420(attach);
    if (arg1->unk078 != NULL && !(arg1->flags & BATTLE_SLOT_FLAG_UNK200)) {
        attach = arg1->unk078;
        arg0->unk0.unk20 = -1;
        func_800BD1B4(attach, &arg1->mtx);
        D_800FA5F0 = func_801A1B9C(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
        func_800BC420(attach);
    }
}

static s32 func_801A1FF8(D_801E5B88_Node *arg0) {
    BattleSpritePrim *prim;
    s32 active;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801DFAF8;
    prim->flags = 0;
    for (i = 0; i < D_801E5BA8_COUNT; i++) {
        if (D_801E5BA8[i].unk0 & D_801E5BA8_UNK0_FLAG_1) {
            prim->frame = D_801E5BA8[i].unk4;
            func_800C96E4(&D_801E5BA8[i].unk8, D_801E5BA8[i].unk6, -(D_801E5BA8[i].unk6 >> 4));
            D_801E5B9C = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801E5B9C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801E5BA8[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801E5BA8[i].unk0 = 0;
                } else {
                    active++;
                    D_801E5BA8[i].unk8.vy += D_801E5BA8[i].unk10.vy;
                    D_801E5BA8[i].unk10.vy -= D_801E5BA8[i].unk10.vy >> 2;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 57) {
        func_800B3960(&D_800EF2D0[D_801E4D40], 26, 0x2000, &arg0->unk10);
        for (i = 0; i < 3; i++) {
            for (j = 0; j < D_801E5BA8_COUNT; j++) {
                if (D_801E5BA8[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801E5BA8_COUNT) {
                break;
            }
            D_801E5BA8[j].unk0 = D_801E5BA8_UNK0_FLAG_1;
            D_801E5BA8[j].unk4 = 0;
            D_801E5BA8[j].unk6 = rand() % 640 + 0x180;
            D_801E5BA8[j].unk8 = arg0->unk10;
            D_801E5BA8[j].unk8.vx = (s16)(D_801E5BA8[j].unk8.vx - 100) + rand() % 200;
            D_801E5BA8[j].unk8.vy = (s16)(D_801E5BA8[j].unk8.vy - 50) + rand() % 100;
            D_801E5BA8[j].unk8.vz = (s16)(D_801E5BA8[j].unk8.vz - 100) + rand() % 200;
            D_801E5BA8[j].unk10.vy = -(rand() % 80 + 40);
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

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
} func_801A2A94_arg0;

extern s32 D_801E477C[];

static s32 func_801A2A94(func_801A2A94_arg0 *arg0);

static void func_801A23AC(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        arg1[i] = joints[i].mtx;
    }
}

static void func_801A2434(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        joints[i].mtx = arg1[i];
    }
}

static void func_801A24BC(BattleEffectSlot *arg0) {
    func_801A24BC_work *work = func_800B3698(sizeof(func_801A24BC_work));
    struct EffectAttachment *attach = &arg0->unk060;
    s32 head;

    CompMatrix(&D_800F02C8, &arg0->mtx, &work->unk0);
    func_800BD1B4(attach, &work->unk0);
    work->unk20.unk18 = 320;
    work->unk20.unk14 = 0;
    work->unk20.unk16 = 0;
    work->unk20.unk1A = 216;

    work->unk20.unk04 = (func_800BB368_out *)D_800F085C;
    work->unk20.unk10 = D_800FA4FC;
    work->unk20.unk1C.word = arg0->unk028.word;
    work->unk20.unk20 = arg0->unk07C;
    work->unk20.unk28 = work->unk20.unk29 = work->unk20.unk2A = arg0->unk7;
    head = D_800FA5F0;
    D_800FA5F0 = func_800BB1B4(attach->mesh, &work->unk20, D_800FA5E8->ot, 4, head);
    func_800B36B8(sizeof(func_801A24BC_work));
}

static s32 func_801A25AC(D_801E5B88_Node *arg0) {
    u32 visible;
    u32 colour;
    s32 count;
    s32 pose;
    s32 i;

    pose = arg0->unkC % D_801E6508_COUNT;
    D_801E6508[pose].unk0 = 1;
    func_801A23AC(&D_800EF2D0[D_801E4D40].unk060, D_801E6508[pose].unk4);
    func_801A23AC(&D_800EF2D0[D_801E4D40].unk060, D_801E7928);
    visible = D_800EF2D0[D_801E4D40].unk07C;
    colour = *(u32 *)&D_800EF2D0[D_801E4D40].unk028.cv;
    D_800EF2D0[D_801E4D40].unk07C = 8;
    pose = arg0->unkC - 1;
    if (pose < 0) {
        pose = 0;
    } else {
        pose %= D_801E6508_COUNT;
    }
    if (arg0->unkC < 61) {
        count = 5;
    } else {
        count = 66 - arg0->unkC;
    }
    for (i = 0; i < count; i++) {
        if (D_801E6508[pose].unk0 == 0) {
            break;
        }
        func_801A2434(&D_800EF2D0[D_801E4D40].unk060, D_801E6508[pose].unk4);
        *(u32 *)&D_800EF2D0[D_801E4D40].unk028.cv = D_801E4CF4[i];
        func_801A24BC(&D_800EF2D0[D_801E4D40]);
        pose--;
        if (pose < 0) {
            pose = D_801E6508_COUNT - 1;
        }
    }
    func_801A2434(&D_800EF2D0[D_801E4D40].unk060, D_801E7928);
    D_800EF2D0[D_801E4D40].unk07C = visible;
    *(u32 *)&D_800EF2D0[D_801E4D40].unk028.cv = colour;
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC > 65) * 2;
}

static s32 func_801A2900(D_801E5B88_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;
    s32 head;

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
    prim->dispatch = D_801E43E4;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC < 4) {
        prim->depth = ONE - (arg0->unkC << 10);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    } else if (arg0->unkC >= 90) {
        prim->depth = (arg0->unkC - 90) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = D_801E5B9C;
    D_801E5B9C = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C -= arg0->unk1E;
    arg0->unkC++;
    return (arg0->unkC >= 98) * 2;
}

static s32 func_801A2A94(func_801A2A94_arg0 *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;
    s32 head;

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
    prim->dispatch = D_801E477C;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 2) {
        prim->depth = (arg0->unkC - 2) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = D_801E5B9C;
    D_801E5B9C = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 16;
    return ++arg0->unkC > 9 ? 2 : 0;
}

static s32 func_801A2C10(D_801E5B88_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleSpritePrim *prim;

    if (arg0->unkC & 1) {
        rot.vx = 0;
        rot.vy = 0;
        rot.vz = 0;
        RotMatrix(&rot, &m);
        m.t[0] = 0;
        m.t[1] = 0;
        m.t[2] = D_800FA500;
        scale.vx = scale.vy = scale.vz = 0x100;
        ScaleMatrix(&m, &scale);
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        prim = func_800B3698(sizeof(BattleSpritePrim));
        prim->anim = &D_801DF910;
        prim->frame = 0;
        prim->flags = 0;
        D_801E5B9C = (s32)func_800C9E10(prim, D_800FA5E8->ot, 14, (void *)D_801E5B9C);
        func_800B36B8(sizeof(BattleSpritePrim));
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC > 29) * 2;
}

void func_801A2D24(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 1;
    }
}

void func_801A2D54(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 0;
    }
}

static s32 func_801A2D88(D_801E5B88_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;
    s32 head;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = 0;
    m.t[1] = 0;
    m.t[2] = D_800FA500;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801DFC8C;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC < 8) {
        prim->depth = ONE - (arg0->unkC << 9);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    } else if (arg0->unkC >= 50) {
        prim->depth = (arg0->unkC - 50) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = D_801E5B9C;
    D_801E5B9C = func_800CBC68(prim, &D_800FA5E8->unk4064[1], -242, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unkC++;
    return (arg0->unkC > 57) * 2;
}

static s32 func_801A2EFC(D_801E5B88_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    func_801A13A8_arg0 *mesh;

    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = arg0->unk20;
    RotMatrix(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    mesh = func_800B3698(sizeof(func_801A13A8_arg0));
    mesh->unk0 = D_801E127C;
    *(u32 *)&mesh->unk8 = 0;
    mesh->unk1C = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    mesh->unk20 = D_801E4D08[arg0->unkC % 12];
    if (arg0->unkC < 4) {
        mesh->unkC = ONE - (arg0->unkC << 10);
        mesh->unk1C |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801E5B9C = (s32)func_801A13A8(mesh, D_800FA5E8->ot, 2, (void *)D_801E5B9C);
    func_800B36B8(sizeof(func_801A13A8_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1C -= arg0->unk1E;
    arg0->unkC++;
    return (arg0->unkC > 39) * 2;
}

static s32 func_801A30D4(D_801E5B88_Node *arg0) {
    func_801A1E68_arg0 *work;

    if (arg0->unkC < 30) {
        D_800EF2D0[D_801E4D3C].flags |= BATTLE_SLOT_FLAG_UNK04;
        work = func_800B3698(sizeof(func_801A1E68_arg0));
        work->unk2C = (arg0->unkC << 12) / 30;
        work->unk60 = arg0->unk10;
        func_801A1E68(work, &D_800EF2D0[D_801E4D3C]);
        func_800B36B8(sizeof(func_801A1E68_arg0));
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC > 30) * 2;
}

static s32 func_801A3200(D_801E5B88_Node *arg0) {
    BattleSpritePrim *prim;
    VECTOR dir;
    s32 amount;
    s32 active;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801DFAF8;
    prim->flags = 0;
    for (i = 0; i < D_801E5BA8_COUNT; i++) {
        if (D_801E5BA8[i].unk0 & D_801E5BA8_UNK0_FLAG_2) {
            prim->frame = D_801E5BA8[i].unk4;
            func_800C96E4(&D_801E5BA8[i].unk8, D_801E5BA8[i].unk6, -(D_801E5BA8[i].unk6 >> 4));
            D_801E5B9C = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801E5B9C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801E5BA8[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801E5BA8[i].unk0 = 0;
                } else {
                    active++;
                    D_801E5BA8[i].unk6 -= D_801E5BA8[i].unk6 >> 4;
                    D_801E5BA8[i].unk8.vx += D_801E5BA8[i].unk10.vx;
                    D_801E5BA8[i].unk8.vy += D_801E5BA8[i].unk10.vy;
                    D_801E5BA8[i].unk8.vz += D_801E5BA8[i].unk10.vz;
                    D_801E5BA8[i].unk10.vx -= D_801E5BA8[i].unk10.vx >> 2;
                    D_801E5BA8[i].unk10.vy -= D_801E5BA8[i].unk10.vy >> 2;
                    D_801E5BA8[i].unk10.vz -= D_801E5BA8[i].unk10.vz >> 2;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 3) {
        for (i = 0; i < 20; i++) {
            for (j = 0; j < D_801E5BA8_COUNT; j++) {
                if (D_801E5BA8[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801E5BA8_COUNT) {
                break;
            }
            D_801E5BA8[j].unk0 = D_801E5BA8_UNK0_FLAG_2;
            D_801E5BA8[j].unk4 = 0;
            D_801E5BA8[j].unk6 = rand() % 768 + 0x100;
            D_801E5BA8[j].unk8 = arg0->unk10;
            dir.vx = rand() % 4096 - 0x800;
            dir.vy = rand() % 4096 - 0x800;
            dir.vz = rand() % 4096 - 0x800;
            VectorNormal(&dir, &dir);
            amount = rand() % 200 + 170;
            D_801E5BA8[j].unk10.vx = amount * dir.vx >> 12;
            D_801E5BA8[j].unk10.vy = amount * dir.vy >> 12;
            D_801E5BA8[j].unk10.vz = amount * dir.vz >> 12;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A35E0(D_801E5B88_Node *arg0) {
    u32 colour;
    s32 depth;

    colour = EFFECT_PRIM_CODE(0x32);
    depth = (arg0->unkC << 12) / arg0->unk18;
    gte_SetFarColor(D_800E3E80.r, D_800E3E80.g, D_800E3E80.b);
    gte_ldrgb(&colour);
    gte_lddp(depth);
    gte_dpcs();
    gte_strgb(&D_800EF2D0[arg0->unkE].unk02C);
    gte_SetFarColor(D_800E3D10.r, D_800E3D10.g, D_800E3D10.b);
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
    *(u32 *)&D_800EF2D0[arg0->unkE].unk028.cv = *(u32 *)&D_800E3D10;
    D_800EF2D0[arg0->unkE].flags &= ~BATTLE_SLOT_FLAG_UNK800;
    D_800EF2D0[arg0->unkE].flags |= arg0->unk1A;
    return 2;
}

static s32 func_801A385C(D_801E5B88_Node *arg0) {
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
    gte_SetFarColor(D_800E3D10.r, D_800E3D10.g, D_800E3D10.b);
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

static void func_801A3AE4(s16 arg0) {
    D_801E5B88_Node *node;
    s32 i;

    for (i = 0; i < D_801E7D28_COUNT; i++) {
        if (D_801E7D28[i].unk0 != 0) {
            node = func_800B2A84(&D_801E5B88, func_801A35E0);
            node->unkC = 0;
            node->unkE = i;
            node->unk18 = arg0;
            node->unk1A = D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK800;
        }
    }
}

#ifdef NON_MATCHING
void func_801A3B84(s16 arg0) {
    D_801E5B88_Node *task;
    BattleEffectSlot *other;
    BattleEffectSlot *self;
    BattleEffectSlot *target;
    s32 found;
    s32 i;

    for (i = 0; i < D_801E7D28_COUNT; i++) {
        if (!(D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) || (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK04) || i == D_801E4D40) {
            D_801E7D28[i].unk0 = 0;
            continue;
        }
        if (i == D_801E4D3C) {
            D_801E7D28[i].unk0 = 0;
            continue;
        }
        if (D_800EF2D0[i].unk08C != NULL) {
            self = &D_800EF2D0[i];
            target = &D_800EF2D0[D_801E4D3C];
            found = 0;
            for (other = D_800EF2D0[i].unk08C; other != self; other = other->unk08C) {
                if ((other->flags & BATTLE_SLOT_FLAG_UNK02) && other == target) {
                    found = 1;
                    break;
                }
            }
            if (found != 0) {
                D_801E7D28[i].unk0 = 0;
                continue;
            }
        }
        D_801E7D28[i].unk0 = 1;
        task = func_800B2A84(&D_801E5B88, func_801A385C);
        task->unkC = 0;
        task->unkE = i;
        task->unk18 = arg0;
        task->unk1A = D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK800;
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_306/nonmatchings/effect_306", func_801A3B84);
#endif

static s32 func_801A3CE8(D_801E5B88_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;
    s32 head;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    ApplyMatrixLV(&D_800F02C8, (VECTOR *)m.t, (VECTOR *)m.t);
    m.t[0] += D_800F02C8.t[0];
    m.t[1] += D_800F02C8.t[1];
    m.t[2] += D_800F02C8.t[2];
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801E3B34;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC < 6) {
        prim->depth = ONE - arg0->unkC * 682;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    } else if (arg0->unkC >= 22) {
        prim->depth = (arg0->unkC - 22) * 682;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = D_801E5B9C;
    D_801E5B9C = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1C += arg0->unk1E;
    arg0->unkC++;
    return (arg0->unkC > 27) * 2;
}

static s32 func_801A3EF4(D_801E5B88_Node *arg0) {
    SVECTOR pos;
    MATRIX m;
    s32 index;

    index = arg0->unkE;
    if (arg0->unkC == 0) {
        D_801E7D28[index].unk4 = D_800EF2D0[index].flags & (BATTLE_SLOT_FLAG_UNK20 | BATTLE_SLOT_FLAG_UNK1000);
        D_801E7D28[index].unk10 = D_800EF2D0[index].pos;
        D_801E7D28[index].unk8 = ((func_801A3EF4_slot *)D_800EF2D0)[index].unkC;
    }
    D_800EF2D0[index].flags |= BATTLE_SLOT_FLAG_UNK20 | BATTLE_SLOT_FLAG_UNK1000;
    D_800EF2D0[index].unkC = arg0->unk18 * arg0->unkC / 30;
    D_800EF2D0[index].facing = (arg0->unkC << 12) / 30;
    pos.vx = arg0->unk10.vx - D_801E7D28[index].unk10.vx;
    pos.vy = arg0->unk10.vy - D_801E7D28[index].unk10.vy;
    pos.vz = arg0->unk10.vz - D_801E7D28[index].unk10.vz;
    RotMatrixYXZ((SVECTOR *)&D_800EF2D0[index].unkC, &m);
    ApplyMatrixSV(&m, &pos, &pos);
    D_800EF2D0[index].pos.vx = arg0->unk10.vx - pos.vx;
    D_800EF2D0[index].pos.vy = arg0->unk10.vy - pos.vy;
    D_800EF2D0[index].pos.vz = arg0->unk10.vz - pos.vz;
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC < 30) {
        return 0;
    }
    D_800EF2D0[index].flags &= ~(BATTLE_SLOT_FLAG_UNK20 | BATTLE_SLOT_FLAG_UNK1000);
    D_800EF2D0[index].flags |= D_801E7D28[index].unk4;
    D_800EF2D0[index].pos = D_801E7D28[index].unk10;
    ((func_801A3EF4_slot *)D_800EF2D0)[index].unkC = D_801E7D28[index].unk8;
    return 2;
}

static s32 func_801A4198(D_801E4D48_Node *arg0) {
    if (arg0->unkC == 1) {
        arg0->unkE = 0;
        func_800B2FF8(D_801E5B98 + D_801A6CF0_SIZE, (u8 *)&arg0->unkE);
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

static s32 func_801A41FC(D_801E5B88_Node *arg0) {
    SVECTOR pos;
    D_801E5B88_Node *task;
    D_801E4D48_Node *loader;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 1) {
        func_800B3B54(&D_800EF2D0[D_801E4D40], &D_801E7DD8, &D_801A517C);
        func_800C2AB0(&D_800EF2D0[D_801E4D40], 2);
    }
    if (arg0->unkC == 10) {
        func_800B3960(&D_800EF2D0[D_801E4D40], 25, 0x1000, &D_801E7DF8);
        func_800B3960(&D_800EF2D0[D_801E4D40], 26, 0x1000, &pos);
        D_801E7DF8.vx = (D_801E7DF8.vx + pos.vx) >> 1;
        D_801E7DF8.vy = (D_801E7DF8.vy + pos.vy) >> 1;
        D_801E7DF8.vz = (D_801E7DF8.vz + pos.vz) >> 1;
        pos.vx = 0;
        pos.vy = 0;
        pos.vz = -50;
        ApplyMatrixSV(&D_800EF2D0[D_801E4D40].mtx, &pos, &pos);
        D_801E7DF8.vx += pos.vx;
        D_801E7DF8.vy += pos.vy;
        D_801E7DF8.vz += pos.vz;
        task = func_800B2A84(&D_801E5B88, func_801A2900);
        task->unkC = 0;
        task->unk10 = D_801E7DF8;
        task->unk18 = D_800EF2D0[D_801E4D40].facing;
        task->unk1C = 0x700;
        task->unk1E = 15;
    }
    if (arg0->unkC >= 10 && arg0->unkC < 101 && arg0->unkC % 3 == 1) {
        task = func_800B2A84(&D_801E5B88, func_801A2A94);
        task->unkC = 0;
        task->unk10 = D_801E7DF8;
        task->unk18 = D_800EF2D0[D_801E4D40].facing;
        task->unk1C = task->unk1E = 0x1C0;
    }
    if (arg0->unkC == 10) {
        task = func_800B2A84(&D_801E5B88, func_801A2C10);
        task->unkC = 0;
        task->unk10 = D_801E7DF8;
    }
    if (arg0->unkC == 32) {
        task = func_800B2A84(&D_801E5B88, func_801A2D88);
        task->unkC = 0;
        task->unk18 = rand() % 4096;
        task->unk1A = 16;
        task->unk1C = 0x2E0;
        task = func_800B2A84(&D_801E5B88, func_801A2D88);
        task->unkC = 0;
        task->unk18 = rand() % 4096;
        task->unk1A = -32;
        task->unk1C = 0x360;
    }
    if (arg0->unkC == 42) {
        if (D_801E4D3C < 3) {
            func_800B3960(&D_800EF2D0[D_801E4D3C], FUNC_800B3960_UNK_F1, 0, &D_801E7E00);
        } else {
            func_800C6DEC(&D_800EF2D0[D_801E4D3C], &D_801E7E00);
        }
        task = func_800B2A84(&D_801E5B88, func_801A3CE8);
        task->unkC = 0;
        task->unk10 = D_801E7E00;
        task->unk18 = rand() % 4096;
        task->unk1A = 20;
        task->unk1C = D_800EF2D0[D_801E4D3C].unk026 * 0x800 >> 12;
        task->unk1E = task->unk1C / 18;
        task = func_800B2A84(&D_801E5B88, func_801A3CE8);
        task->unkC = 0;
        task->unk10 = D_801E7E00;
        task->unk18 = rand() % 4096;
        task->unk1A = -20;
        task->unk1C = D_800EF2D0[D_801E4D3C].unk026 * 0x800 >> 12;
        task->unk1E = task->unk1C / 18;
    }
    if (arg0->unkC == 62) {
        task = func_800B2A84(&D_801E5B88, func_801A2EFC);
        task->unkC = 0;
        task->unk10 = D_801E7E00;
        task->unk18 = rand() % 4096;
        task->unk1A = 40;
        task->unk1C = D_800EF2D0[D_801E4D3C].unk026 * 0x2000 >> 12;
        task->unk1E = task->unk1C / 40;
        task->unk20 = 0;
        task = func_800B2A84(&D_801E5B88, func_801A2EFC);
        task->unkC = 0;
        task->unk10 = D_801E7E00;
        task->unk18 = rand() % 4096;
        task->unk1A = 60;
        task->unk1C = D_800EF2D0[D_801E4D3C].unk026 * 0x2000 >> 12;
        task->unk1E = task->unk1C / 40;
        task->unk20 = 0x800;
    }
    if (arg0->unkC == 72 && !(D_801E4D38->anims->parts->half[0].unk3 & 4)) {
        task = func_800B2A84(&D_801E5B88, func_801A30D4);
        task->unkC = 0;
        task->unk10 = D_801E7E00;
        task = func_800B2A84(&D_801E5B88, func_801A3EF4);
        task->unkC = 0;
        task->unkE = D_801E4D3C;
        task->unk10 = D_801E7E00;
        task->unk18 = (rand() % 2 + 1) << 12;
    }
    if (arg0->unkC == 101 && !(D_801E4D38->anims->parts->half[0].unk3 & 4)) {
        task = func_800B2A84(&D_801E5B88, func_801A3200);
        task->unkC = 0;
        task->unk10 = D_801E7E00;
    }
    if (arg0->unkC == 117) {
        if (!(D_801E4D38->anims->parts->half[0].unk3 & 4)) {
            D_800EF2D0[D_801E4D3C].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
        func_800BFE1C(D_801E4D38->anims->parts);
    }
    if (arg0->unkC == 71) {
        loader = func_800B2A84(&D_801E4D68, func_801A4198);
        loader->unkC = 0;
    }
    if (arg0->unkC == 0) {
        func_801A3B84(8);
    }
    if (arg0->unkC <= 8) {
        func_800C6DB4(arg0->unkC << 8, 0);
    }
    if (arg0->unkC >= 10 && arg0->unkC < 26) {
        func_800C6DB4((arg0->unkC - 10) * 78 + 0x800, 0);
    }
    if (arg0->unkC == 26) {
        func_801A2D54();
    }
    if (arg0->unkC == 114) {
        func_801A2D24();
        func_801A3AE4(8);
    }
    if (arg0->unkC >= 114) {
        func_800C6DB4(ONE - ((arg0->unkC - 114) << 9), 0);
    }
    if (arg0->unkC == 1) {
        func_800C4764(D_801E4AD4, 0, 0x80);
    }
    arg0->unkC++;
    if (arg0->unkC < 123) {
        return 0;
    }
    func_800C6DB4(0, 0);
    return 2;
}

static s32 func_801A4D28(D_801E5B88_Node *arg0) {
    s32 done;

    D_801E5B9C = (s32)((arg0->unkC & 1) ? D_801E5B98 + 0xC000 : D_801E5B98);
    done = (func_800B2B68(&D_801E5B88) == 0) * 2;
    arg0->unkC++;
    return done;
}
