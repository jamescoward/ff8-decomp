/**
 * @file effect_162.c
 * @brief Fated Circle
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect.h"
#include "effect/effect_162.h"
#include "effect/gte_ldv3_block.h"
#include "effect/lib/emit_common.h"
#include "effect/lib/emit_mode.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801B115C_unk078;

static void func_801B10A4(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

extern u8 *D_801E937C;

extern u8 *D_801E9378;

extern func_800B2A84_List D_801E9368;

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
} D_801E9368_Node;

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
} func_801B06D8_rec;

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
} func_801B06D8_packet;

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
} func_801B0B2C_rec;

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
} func_801B0B2C_packet;

#define D_801E8528_COUNT 2
#define D_801E8558_COUNT 100
#define D_801E93B8_COUNT 7
#define D_801E94C8_COUNT 32
#define D_801E96F8_COUNT 80
#define D_801E9E78_COUNT 40
#define D_801EA778_COUNT 168

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ s32 *unk4;
    /** 0x08 */ CVECTOR unk8;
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
    /** 0x38 */ SVECTOR unk38;
    /** 0x40 */ SVECTOR unk40;
    /** 0x48 */ SVECTOR unk48;
    /** 0x50 */ u8 pad50[0x58 - 0x50];
    /** 0x58 */ SVECTOR unk58;
    /** 0x60 */ SVECTOR unk60;
    /** 0x68 */ u8 pad68[0x6C - 0x68];
    /** 0x6C */ RECT unk6C;
    /** 0x74 */ s32 unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ s32 unk7C;
    /** 0x80 */ u8 pad80[0x88 - 0x80];
    /** 0x88 */ s32 unk88;
    /** 0x8C */ MATRIX unk8C;
    /** 0xAC */ MATRIX unkAC;
} func_801B0FBC_arg0; /* 0xCC */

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
} func_801B0140_packet; /* 0x30 */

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
} func_801B1348_work; /* 0x40 */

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
} func_801B1348_packet; /* 0x24 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801E8548_Node; /* 0x10 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
} D_801E93B8_entry; /* 0x14 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801E96F8_Entry; /* 0x18 */

// Which function's entry of D_801E96F8 it is, in its unk0.
#define D_801E96F8_UNK0_FLAG_1 0x1
#define D_801E96F8_UNK0_FLAG_2 0x2
#define D_801E96F8_UNK0_FLAG_4 0x4
#define D_801E96F8_UNK0_FLAG_8 0x8

#define D_801E9E78_UNK0_FLAG_1 0x1

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ EffectMesh unk4;
    /** 0x14 */ struct EffectAttachment unk14;
    /** 0x28 */ s32 unk28;
} func_801B42B4_entry; // how the function sees an entry of D_800EF738 (BattleTint)

#define FUNC_801B42B4_ENTRY_UNK0_FLAG_100 0x100

extern func_800B3B54_arg2 D_801B6234;
extern u8 D_801B78BC[];
extern u8 D_801B7AE8[];
extern BattleSpriteAnim D_801E0D08;
extern BattleSpriteAnim D_801E0EB4;
extern BattleSpriteAnim D_801E10C8;
extern BattleSpriteAnim D_801E1274;
extern BattleSpriteAnim D_801E14F0;
extern s32 D_801E169C[];
extern SVECTOR D_801E16A4[];
extern SVECTOR D_801E2AC4[];
extern s32 D_801E2DAC[];
extern s32 D_801E319C[];
extern s32 D_801E346C[];
extern s32 D_801E365C[];
extern s32 D_801E37DC[];
extern s32 D_801E5A54[];
extern s32 D_801E64EC[];
extern SVECTOR D_801E64F4[];
extern SVECTOR D_801E7A7C[];
extern u8 D_801E7FBC[];
extern u8 D_801E81E4[];
extern s32 *D_801E8418[];
extern s32 D_801E8438[];
extern s32 D_801E8458[];
extern DR_ENV D_801E84A0;
extern DR_ENV D_801E84B8;
extern DR_AREA D_801E84F8;
extern DR_OFFSET D_801E8508;
extern u16 D_801E8514[2];
extern EffectAnimSet *D_801E8518;
extern s32 D_801E851C;
extern s32 D_801E8520;
extern D_801E8548_Node D_801E8528[D_801E8528_COUNT];
extern func_800B2A84_List D_801E8548;
extern D_801E9368_Node D_801E8558[D_801E8558_COUNT];
extern EffectMesh D_801E9388;
extern s32 D_801E93A8;
extern s32 D_801E93AC;
extern s32 D_801E93B0;
extern s32 D_801E93B4;
extern D_801E93B8_entry D_801E93B8[D_801E93B8_COUNT];
extern SVECTOR D_801E9448[];
extern SVECTOR D_801E9488[];
extern SVECTOR D_801E94C8[D_801E94C8_COUNT];
extern SVECTOR D_801E95C8[D_801E94C8_COUNT];
extern SVECTOR D_801E96C8;
extern SVECTOR D_801E96D0;
extern VECTOR D_801E96D8;
extern VECTOR D_801E96E8;
extern D_801E96F8_Entry D_801E96F8[D_801E96F8_COUNT];
extern D_801E96F8_Entry D_801E9E78[D_801E9E78_COUNT];
extern SVECTOR D_801EA238[D_801EA778_COUNT];
extern SVECTOR D_801EA778[D_801EA778_COUNT];

static s32 func_801B61C8(D_801E9368_Node *arg0);

static void *func_801B0140(func_801B0FBC_arg0 *arg0, u32 *arg1, s32 arg2, u8 *arg3);
static void *func_801B05FC(func_801B0FBC_arg0 *arg0, u32 *arg1, s32 arg2, u8 *arg3);
static u8 *func_801B06D8(func_801B0FBC_arg0 *arg0, u32 *arg1, s32 arg2, u8 *arg3);
static u8 *func_801B0B2C(func_801B0FBC_arg0 *arg0, u32 *arg1, s32 arg2, u8 *arg3);
static void *func_801B0FBC(func_801B0FBC_arg0 *arg0, u32 *arg1, s32 arg2, u8 *arg3);
static s32 func_801B1348(D_801E9368_Node *arg0);
static s32 func_801B1A90(D_801E9368_Node *arg0);
static s32 func_801B1C80(D_801E9368_Node *arg0);
static s32 func_801B204C(D_801E9368_Node *arg0);
static s32 func_801B21D0(D_801E9368_Node *arg0);
static s32 func_801B22D8(D_801E9368_Node *arg0);
static s32 func_801B2830(D_801E9368_Node *arg0);
static s32 func_801B2CC8(D_801E9368_Node *arg0);
s32 func_801B3164(D_801E9368_Node *arg0);
static s32 func_801B37B4(D_801E9368_Node *arg0);
static s32 func_801B3A88(D_801E9368_Node *arg0);
static s32 func_801B3C50(D_801E9368_Node *arg0);
static s32 func_801B3EC8(D_801E9368_Node *arg0);
static s32 func_801B4114(D_801E9368_Node *arg0);
static void func_801B42B4(SVECTOR *arg0);
static s32 func_801B4760(D_801E9368_Node *arg0);
s32 func_801B4BA0(D_801E9368_Node *arg0);
static s32 func_801B4FC0(D_801E9368_Node *arg0);
static s32 func_801B53DC(D_801E8548_Node *arg0);
static void func_801B5440(SVECTOR *arg0, SVECTOR *arg1, s32 arg2, s32 arg3);
static void func_801B5550(s32 arg0);
static s32 func_801B556C(D_801E9368_Node *arg0);

func_800B2A84_List *func_801B0000(EffectAnimSet *arg0) {
    D_801E8548_Node *head;
    D_801E9368_Node *task;
    s32 i;

    D_801E9378 = D_801B7AE8;
    D_801E8518 = arg0;
    D_801E851C = arg0->anims->parts->half[0].unk0;
    D_801E8520 = arg0->slot;
    func_800B2A00(&D_801E8548, D_801E8528, sizeof(D_801E8548_Node), D_801E8528_COUNT);
    head = func_800B2A84(&D_801E8548, func_801B61C8);
    head->unkC = 0;
    func_800B2A00(&D_801E9368, D_801E8558, sizeof(D_801E9368_Node), D_801E8558_COUNT);
    task = func_800B2A84(&D_801E9368, func_801B556C);
    task->unkC = 0;
    D_801E93A8 = 170;
    D_801E93B0 = 0;
    D_801E93AC = 0;
    for (i = 0; i < D_801E96F8_COUNT; i++) {
        D_801E96F8[i].unk0 = 0;
    }
    for (i = 0; i < D_801E9E78_COUNT; i++) {
        D_801E9E78[i].unk0 = 0;
    }
    func_800C3BE0(D_801B78BC);
    func_800BB084(D_801B7AE8);
    return &D_801E8548;
}

static void *func_801B0140(func_801B0FBC_arg0 *arg0, u32 *arg1, s32 arg2, u8 *arg3) {
    EffectEmitGouraudTexTri *tri;
    func_801B0140_packet *prim;
    s32 *verts;
    s32 *cursor;
    s32 height;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk24;
    verts = arg0->unk4;
    prim = (func_801B0140_packet *)arg3;
    height = arg0->unk18.h;
    count = cursor[0];
    arg0->unk24 = cursor + 1;
    tri = (EffectEmitGouraudTexTri *)arg0->unk24;
    for (i = 0; i < count; i++, tri++) {
        gte_ldv3_block(&verts[tri->idx0], &verts[tri->idx1], &verts[(u16)tri->idx2uv2]);
        gte_rtpt();
        setlen(prim, 11);
        tri->colour0 |= EFFECT_PRIM_CODE(2);
        prim->unk8 = tri->colour0;
        prim->unk10.word = tri->uv0;
        prim->unk1C.word = tri->uv1;
        prim->unk28.word = tri->idx2uv2 >> 16;
        gte_stflg(&arg0->unk34);
        if (!(arg0->unk34 & EFFECT_GTE_OUT_OF_RANGE)) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk28);
            if (arg0->unk28 >= 0 || (arg0->unk20 & EFFECT_EMIT_G_TWO_SIDED)) {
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
                if ((reject & EFFECT_CLIP_TRI_X) != EFFECT_CLIP_TRI_X && (reject & EFFECT_CLIP_TRI_Y) != EFFECT_CLIP_TRI_Y) {
                    if (arg0->unk88 != 0) {
                        arg0->unk74 = prim->unk10.byte[1] + arg0->unk88;
                        arg0->unk78 = prim->unk1C.byte[1] + arg0->unk88;
                        arg0->unk7C = prim->unk28.byte[1] + arg0->unk88;
                        if (arg0->unk74 >= 256 || arg0->unk78 >= 256 || arg0->unk7C >= 256) {
                            arg0->unk74 -= height;
                            arg0->unk78 -= height;
                            arg0->unk7C -= height;
                        } else if (arg0->unk74 < 0 || arg0->unk78 < 0 || arg0->unk7C < 0) {
                            arg0->unk74 += height;
                            arg0->unk78 += height;
                            arg0->unk7C += height;
                        }
                        prim->unk10.byte[1] = arg0->unk74;
                        prim->unk1C.byte[1] = arg0->unk78;
                        prim->unk28.byte[1] = arg0->unk7C;
                    }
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
                    prim->unk4 = _get_tw(&arg0->unk18);
                    prim->unk2C = _get_tw(&arg0->unk6C);
                    addPrim(&arg1[arg0->unk30 >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk24 = (s32 *)tri;
    return prim;
}

static void *func_801B05FC(func_801B0FBC_arg0 *arg0, u32 *arg1, s32 arg2, u8 *arg3) {
    if (!(arg0->unk20 & BATTLE_EFFECT_PRIM_FLAG_UNK2000)) {
        arg0->unk4 = arg0->unk0 + 2;
    }
    arg0->unk24 = (s32 *)((u8 *)arg0->unk0 + arg0->unk0[0]);
    arg0->unk88 = arg0->unk14 % arg0->unk18.h;
    arg0->unk6C.x = arg0->unk6C.y = 0;
    arg0->unk6C.w = arg0->unk6C.h = 255;
    gte_SetFarColor(arg0->unk8.r, arg0->unk8.g, arg0->unk8.b);
    arg0->unk24 += 6;
    return func_801B0140(arg0, arg1, arg2, arg3);
}

static u8 *func_801B06D8(func_801B0FBC_arg0 *arg0, u32 *arg1, s32 arg2, u8 *arg3) {
    func_801B06D8_rec *rec;
    func_801B06D8_packet *prim;
    s32 *data;
    s32 *verts;
    s32 count;
    s32 i;
    s32 index;
    s32 clip;
    u32 color;

    data = arg0->unk24;
    count = *data;
    verts = arg0->unk4;
    arg0->unk24 = data + 1;
    // after the count, the list at unk20 holds func_801B06D8_rec records
    rec = (func_801B06D8_rec *)(data + 1);
    // arg3 is a byte cursor, because each drawer writes its own kind of packet through it
    prim = (func_801B06D8_packet *)arg3;
    for (i = 0; i < count; i++, rec++) {
        /**
         * Each index counts words, and an SVECTOR starts there. The match needs the first two copies
         * inside their own do-while blocks. gcc counts the uses of verts there as if they were in a
         * deeper loop, so verts gets its register before rec and i.
         **/
        index = rec->unk4;
        do {
            arg0->unk38 = *(SVECTOR *)&verts[index];
        } while (0);
        arg0->unk38.vx -= arg0->unk58.vx;
        arg0->unk38.vz -= arg0->unk58.vz;
        index = rec->unk6;
        do {
            arg0->unk40 = *(SVECTOR *)&verts[index];
        } while (0);
        arg0->unk40.vx -= arg0->unk58.vx;
        arg0->unk40.vz -= arg0->unk58.vz;
        index = rec->unk8.half[0];
        arg0->unk48 = *(SVECTOR *)&verts[index];
        arg0->unk48.vx -= arg0->unk58.vx;
        arg0->unk48.vz -= arg0->unk58.vz;
        arg0->unkAC.t[0] = arg0->unk58.vx;
        arg0->unkAC.t[1] = arg0->unk58.vy;
        arg0->unkAC.t[2] = arg0->unk58.vz;
        RotMatrix(&arg0->unk60, &arg0->unkAC);
        CompMatrix(&arg0->unk8C, &arg0->unkAC, &arg0->unkAC);
        gte_SetRotMatrix(&arg0->unkAC);
        gte_SetTransMatrix(&arg0->unkAC);
        gte_ldv3(&arg0->unk38, &arg0->unk40, &arg0->unk48);
        gte_rtpt();
        setlen(prim, 7);
        color = rec->unk0;
        prim->unk4 = color;
        if (arg0->unk20 & EFFECT_EMIT_SEMITRANS) {
            prim->unk4 = color | EFFECT_PRIM_CODE(2);
        }
        prim->unkC = rec->unkC;
        prim->unk14 = rec->unk10;
        prim->unk1C = rec->unk8.word >> 16;
        gte_stflg(&arg0->unk34);
        if (!(arg0->unk34 & EFFECT_GTE_OUT_OF_RANGE)) {
            gte_nclip();
            gte_stopz(&arg0->unk28);
            if (arg0->unk28 < 0) {
                continue;
            }
            gte_stsxy3(&prim->unk8, &prim->unk10, &prim->unk18);
            gte_avsz3();
            clip = 0;
            if (prim->unk8 >= EFFECT_EMIT_CLIP_X) {
                clip = EFFECT_CLIP_X0;
            }
            if (prim->unk10 >= EFFECT_EMIT_CLIP_X) {
                clip |= EFFECT_CLIP_X1;
            }
            if (prim->unk18 >= EFFECT_EMIT_CLIP_X) {
                clip |= EFFECT_CLIP_X2;
            }
            if (prim->unkA >= EFFECT_EMIT_CLIP_Y) {
                clip |= EFFECT_CLIP_Y0;
            }
            if (prim->unk12 >= EFFECT_EMIT_CLIP_Y) {
                clip |= EFFECT_CLIP_Y1;
            }
            if (prim->unk1A >= EFFECT_EMIT_CLIP_Y) {
                clip |= EFFECT_CLIP_Y2;
            }
            if ((clip & EFFECT_CLIP_TRI_X) != EFFECT_CLIP_TRI_X &&
                (clip & EFFECT_CLIP_TRI_Y) != EFFECT_CLIP_TRI_Y) {
                gte_stotz(&arg0->unk30);
                if (arg0->unk20 & EFFECT_EMIT_DEPTH_CUE) {
                    gte_ldrgb(&prim->unk4);
                    gte_lddp(arg0->unkC);
                    gte_dpcs();
                    gte_strgb(&prim->unk4);
                }
                addPrim(&arg1[arg0->unk30 >> arg2], prim);
                prim++;
            }
        }
    }
    arg0->unk24 = (s32 *)rec;
    return (u8 *)prim;
}

static u8 *func_801B0B2C(func_801B0FBC_arg0 *arg0, u32 *arg1, s32 arg2, u8 *arg3) {
    func_801B0B2C_rec *rec;
    func_801B0B2C_packet *prim;
    s32 *data;
    s32 *verts;
    s32 count;
    s32 i;
    s32 index;
    s32 clip;
    u32 color;

    data = arg0->unk24;
    count = *data;
    verts = arg0->unk4;
    arg0->unk24 = data + 1;
    // after the count, the list at unk20 holds func_801B0B2C_rec records
    rec = (func_801B0B2C_rec *)(data + 1);
    // arg3 is a byte cursor, because each drawer writes its own kind of packet through it
    prim = (func_801B0B2C_packet *)arg3;
    for (i = 0; i < count; i++, rec++) {
        /**
         * Each index counts words, and an SVECTOR starts there. The match needs the first copy inside
         * its own do-while block. gcc counts the use of verts there as if it was in a deeper loop, so
         * verts gets its register before i and the address mask in addPrim.
         **/
        index = rec->unk4;
        do {
            arg0->unk38 = *(SVECTOR *)&verts[index];
        } while (0);
        arg0->unk38.vx -= arg0->unk58.vx;
        arg0->unk38.vz -= arg0->unk58.vz;
        index = rec->unk6;
        arg0->unk40 = *(SVECTOR *)&verts[index];
        arg0->unk40.vx -= arg0->unk58.vx;
        arg0->unk40.vz -= arg0->unk58.vz;
        index = rec->unk8.half[0];
        arg0->unk48 = *(SVECTOR *)&verts[index];
        arg0->unk48.vx -= arg0->unk58.vx;
        arg0->unk48.vz -= arg0->unk58.vz;
        arg0->unkAC.t[0] = arg0->unk58.vx;
        arg0->unkAC.t[1] = arg0->unk58.vy;
        arg0->unkAC.t[2] = arg0->unk58.vz;
        RotMatrix(&arg0->unk60, &arg0->unkAC);
        CompMatrix(&arg0->unk8C, &arg0->unkAC, &arg0->unkAC);
        gte_SetRotMatrix(&arg0->unkAC);
        gte_SetTransMatrix(&arg0->unkAC);
        gte_ldv3(&arg0->unk38, &arg0->unk40, &arg0->unk48);
        gte_rtpt();
        setlen(prim, 9);
        color = rec->unk0;
        prim->unk4 = color;
        if (arg0->unk20 & EFFECT_EMIT_G_SEMITRANS) {
            prim->unk4 = color | EFFECT_PRIM_CODE(2);
        }
        prim->unkC = rec->unkC;
        prim->unk18 = rec->unk10;
        prim->unk24 = rec->unk8.word >> 16;
        gte_stflg(&arg0->unk34);
        if (!(arg0->unk34 & EFFECT_GTE_OUT_OF_RANGE)) {
            gte_nclip();
            gte_stopz(&arg0->unk28);
            if (arg0->unk28 < 0) {
                continue;
            }
            gte_stsxy3(&prim->unk8, &prim->unk14, &prim->unk20);
            gte_avsz3();
            clip = 0;
            if (prim->unk8 >= EFFECT_EMIT_CLIP_X) {
                clip = EFFECT_CLIP_X0;
            }
            if (prim->unk14 >= EFFECT_EMIT_CLIP_X) {
                clip |= EFFECT_CLIP_X1;
            }
            if (prim->unk20 >= EFFECT_EMIT_CLIP_X) {
                clip |= EFFECT_CLIP_X2;
            }
            if (prim->unkA >= EFFECT_EMIT_CLIP_Y) {
                clip |= EFFECT_CLIP_Y0;
            }
            if (prim->unk16 >= EFFECT_EMIT_CLIP_Y) {
                clip |= EFFECT_CLIP_Y1;
            }
            if (prim->unk22 >= EFFECT_EMIT_CLIP_Y) {
                clip |= EFFECT_CLIP_Y2;
            }
            if ((clip & EFFECT_CLIP_TRI_X) != EFFECT_CLIP_TRI_X &&
                (clip & EFFECT_CLIP_TRI_Y) != EFFECT_CLIP_TRI_Y) {
                gte_stotz(&arg0->unk30);
                if (arg0->unk20 & EFFECT_EMIT_G_DEPTH_CUE) {
                    gte_ldrgb3(&rec->unk14, &rec->unk18, &prim->unk4);
                    gte_lddp(arg0->unkC);
                    gte_dpct();
                    gte_strgb3(&prim->unk10, &prim->unk1C, &prim->unk4);
                } else {
                    prim->unk10 = rec->unk14;
                    prim->unk1C = rec->unk18;
                }
                addPrim(&arg1[arg0->unk30 >> arg2], prim);
                prim++;
            }
        }
    }
    arg0->unk24 = (s32 *)rec;
    return (u8 *)prim;
}

static void *func_801B0FBC(func_801B0FBC_arg0 *arg0, u32 *arg1, s32 arg2, u8 *arg3) {
    arg0->unk4 = arg0->unk0 + 2;
    arg0->unk24 = (s32 *)((u8 *)arg0->unk0 + arg0->unk0[0]); // unk0[0] is an offset in bytes
    gte_SetFarColor(arg0->unk8.r, arg0->unk8.g, arg0->unk8.b);
    arg0->unk24 += 2;
    if (*arg0->unk24 != 0) {
        arg3 = func_801B06D8(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    arg0->unk24 += 3;
    if (*arg0->unk24 != 0) {
        arg3 = func_801B0B2C(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    return arg3;
}

static void func_801B10A4(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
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

static void func_801B115C(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    MATRIX mtx;

    if (arg0->unk078 != NULL) {
        func_801B10A4(arg0->unk078, arg1, arg2, arg3);
        CompMatrix(&arg0->mtx, &((func_801B115C_unk078 *)arg0->unk078)->unk24, &mtx);
        ApplyMatrixLV(&mtx, arg2, arg2);
        VectorNormal(arg2, arg2);
        ApplyMatrixSV(&mtx, arg3, arg3);
        arg3->vx += mtx.t[0];
        arg3->vy += mtx.t[1];
        arg3->vz += mtx.t[2];
    }
}

static void func_801B1228(SVECTOR *arg0, SVECTOR *arg1, u32 arg2) {
    LINE_G2 *prim;
    s32 otz;

    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    prim = (LINE_G2 *)D_800FA5F0;
    gte_ldv3(arg0, arg1, arg1);
    gte_rtpt();
    *(u32 *)&prim->r0 = arg2;
    *(u32 *)&prim->r1 = arg2;
    setlen(prim, 4);
    setcode(prim, 0x52);
    gte_stsxy3(&prim->x0, &prim->x1, &prim->x1);
    gte_avsz3();
    gte_stotz(&otz);
    addPrim(&D_800FA5E8->ot[otz >> 2], prim);
    prim++;
    D_800FA5F0 = (s32)prim;
}

static s32 func_801B1348(D_801E9368_Node *arg0) {
    func_801B1348_work *work;
    func_800C71D8_arg1 *curve;
    func_801B1348_packet *prim;
    func_801B1348_packet *next;
    s32 count; // also holds the depth cue, which the match needs
    s32 i;
    s32 j;

    work = func_800B3698(sizeof(func_801B1348_work));
    func_801B115C(&D_800EF2D0[D_801E8520], 1, &work->unk30, &work->unk20);
    work->unk28.vx = work->unk20.vx + (work->unk30.vx * 666 >> 12);
    work->unk28.vy = work->unk20.vy + (work->unk30.vy * 666 >> 12);
    work->unk28.vz = work->unk20.vz + (work->unk30.vz * 666 >> 12);
    j = arg0->unkC % D_801E93B8_COUNT;
    D_801E93B8[j].unk0 = 1;
    D_801E93B8[j].unk4 = work->unk20;
    D_801E93B8[j].unkC = work->unk28;
    i = D_801E93A8 - 7;
    if (arg0->unkC < i) {
        count = D_801E93B8_COUNT;
    } else {
        count = 7 - (arg0->unkC - i);
    }
    for (i = 0; i < count; i++) {
        if (D_801E93B8[j].unk0 == 0) {
            break;
        }
        D_801E9448[i] = D_801E93B8[j].unk4;
        D_801E9488[i] = D_801E93B8[j].unkC;
        j--;
        if (j < 0) {
            j = D_801E93B8_COUNT - 1;
        }
    }
    if (i >= 2) {
        curve = func_800B3698(sizeof(func_800C71D8_arg1));
        func_800C7134(i, D_801E9448, curve->unk0);
        for (j = 0; j < D_801E94C8_COUNT; j++) {
            func_800C71D8(i, curve, &D_801E94C8[j], (j << 12) / (D_801E94C8_COUNT - 1));
        }
        func_800C7134(i, D_801E9488, curve->unk0);
        for (j = 0; j < D_801E94C8_COUNT; j++) {
            func_800C71D8(i, curve, &D_801E95C8[j], (j << 12) / (D_801E94C8_COUNT - 1));
        }
        func_800B36B8(sizeof(func_800C71D8_arg1));
        D_801E96C8 = D_801E95C8[0];
        D_801E96D8.vx = D_801E95C8[0].vx - D_801E95C8[1].vx;
        D_801E96D8.vy = D_801E95C8[0].vy - D_801E95C8[1].vy;
        D_801E96D8.vz = D_801E95C8[0].vz - D_801E95C8[1].vz;
        VectorNormal(&D_801E96D8, &D_801E96D8);
        D_801E96D0 = D_801E94C8[0];
        D_801E96E8.vx = D_801E96C8.vx - D_801E96D0.vx;
        D_801E96E8.vy = D_801E96C8.vy - D_801E96D0.vy;
        D_801E96E8.vz = D_801E96C8.vz - D_801E96D0.vz;
        VectorNormal(&D_801E96E8, &D_801E96E8);
        SetRotMatrix(&D_800F02C8);
        SetTransMatrix(&D_800F02C8);
        SetFarColor(0, 0, 0);
        work->unk14 = 0x3A903030; // POLY_G4 with the semi-transparency bit, and its colour
        work->unk1C = 0x3A903030;
        prim = (func_801B1348_packet *)D_801E937C; // the packet buffer holds every kind of packet
        next = prim + 1;
        for (j = 0; j < D_801E94C8_COUNT - 2; j++) {
            work->unk10 = work->unk14;
            prim->tag = 8 << 24;
            gte_ldv3(&D_801E94C8[j], &D_801E94C8[j + 1], &D_801E95C8[j]);
            gte_rtpt();
            gte_stflg(&work->unkC);
            if (!(work->unkC & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
                gte_stsxy3(&prim->unk8, &prim->unk10, &prim->unk18);
                gte_ldv0(&D_801E95C8[j + 1]);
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
        D_801E937C = (u8 *)next;
    }
    func_800B36B8(sizeof(func_801B1348_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= D_801E93A8 - 1) * 2;
}

static s32 func_801B1A90(D_801E9368_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrix(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vz = arg0->unk1C;
    scale.vy = (D_800EF2D0[D_801E8520].unk03C << 12) / -2000;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801E5A54;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 3) {
        prim->unk08.cv.r = prim->unk08.cv.g = prim->unk08.cv.b = 0;
        prim->depth = (arg0->unkC - 3) * 409;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801E937C = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801E937C);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1A -= arg0->unk1A >> 4;
    arg0->unkC++;
    return (arg0->unkC > 12) * 2;
}

static s32 func_801B1C80(D_801E9368_Node *arg0) {
    VECTOR dir;
    BattleSpritePrim *prim;
    s32 active;
    s32 speed;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801E10C8;
    prim->flags = 0;
    for (i = 0; i < D_801E96F8_COUNT; i++) {
        if (D_801E96F8[i].unk0 & D_801E96F8_UNK0_FLAG_1) {
            prim->frame = D_801E96F8[i].unk4;
            func_800C96E4(&D_801E96F8[i].unk8, D_801E96F8[i].unk6, -(D_801E96F8[i].unk6 >> 4));
            D_801E937C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801E937C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801E96F8[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801E96F8[i].unk0 = 0;
                } else {
                    active++;
                    D_801E96F8[i].unk8.vx += D_801E96F8[i].unk10.vx;
                    D_801E96F8[i].unk8.vz += D_801E96F8[i].unk10.vz;
                    D_801E96F8[i].unk10.vx -= D_801E96F8[i].unk10.vx >> 3;
                    D_801E96F8[i].unk10.vz -= D_801E96F8[i].unk10.vz >> 3;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 1 && arg0->unkC < 3) {
        for (i = 0; i < 10; i++) {
            for (j = 0; j < D_801E96F8_COUNT; j++) {
                if (D_801E96F8[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801E96F8_COUNT) {
                break;
            }
            D_801E96F8[j].unk0 = D_801E96F8_UNK0_FLAG_1;
            D_801E96F8[j].unk4 = 0;
            D_801E96F8[j].unk6 = rand() % 1280 + 0x900;
            D_801E96F8[j].unk8 = arg0->unk10;
            D_801E96F8[j].unk8.vx += rand() % 400 - 200;
            D_801E96F8[j].unk8.vz += rand() % 400 - 200;
            dir.vx = D_801E96F8[j].unk8.vx - arg0->unk10.vx;
            dir.vy = 0;
            dir.vz = D_801E96F8[j].unk8.vz - arg0->unk10.vz;
            VectorNormal(&dir, &dir);
            speed = rand() % 90 + 30;
            D_801E96F8[j].unk10.vx = speed * dir.vx >> 12;
            D_801E96F8[j].unk10.vy = 0;
            D_801E96F8[j].unk10.vz = speed * dir.vz >> 12;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 16 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801B204C(D_801E9368_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vz = arg0->unk1C;
    scale.vy = ONE;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801E37DC;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02;
    if (arg0->unkC >= 4) {
        prim->unk08.cv.r = prim->unk08.cv.g = prim->unk08.cv.b = 0;
        prim->depth = (arg0->unkC - 4) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801E937C = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801E937C);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 4;
    arg0->unkC++;
    return (arg0->unkC >= 12) * 2;
}

static s32 func_801B21D0(D_801E9368_Node *arg0) {
    SVECTOR unused1; // the original's stack frame has room for these three
    MATRIX unused2;
    VECTOR unused3;
    BattleEffectPrim *prim;

    func_800C96E4(&arg0->unk10, arg0->unk1C, -0x100);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801E2DAC;
    prim->flags = 0;
    if (arg0->unkC >= 28) {
        prim->unk08.word = 0;
        prim->depth = (arg0->unkC - 28) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801E937C = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801E937C);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E += arg0->unk1E >> 6;
    arg0->unkC++;
    return (arg0->unkC >= 36) * 2;
}

static s32 func_801B22D8(D_801E9368_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    MATRIX turn;
    VECTOR scale;
    VECTOR from; // the random direction of a new entry too
    VECTOR dir;
    VECTOR axis;
    BattleEffectPrim *prim;
    s32 active;
    s32 amount;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleEffectPrim));
    active = 0;
    prim->dispatch = D_801E319C;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02;
    prim->unk08.cv.r = prim->unk08.cv.g = prim->unk08.cv.b = 0;
    from.vx = 0;
    from.vy = -ONE;
    from.vz = 0;
    for (i = 0; i < D_801E96F8_COUNT; i++) {
        if (D_801E96F8[i].unk0 & D_801E96F8_UNK0_FLAG_2) {
            rot.vx = 0;
            rot.vy = 0;
            rot.vz = 0;
            RotMatrix(&rot, &m);
            m.t[0] = D_801E96F8[i].unk8.vx;
            m.t[1] = D_801E96F8[i].unk8.vy;
            m.t[2] = D_801E96F8[i].unk8.vz;
            dir.vx = D_801E96F8[i].unk10.vx;
            dir.vy = D_801E96F8[i].unk10.vy;
            dir.vz = D_801E96F8[i].unk10.vz;
            VectorNormal(&dir, &dir);
            func_800C6F88(func_800C6EAC(&from, &dir, &axis), &turn, &axis);
            MulMatrix2(&turn, &m);
            scale.vx = scale.vz = 0x400;
            scale.vy = D_801E96F8[i].unk6;
            ScaleMatrix(&m, &scale);
            CompMatrix(&D_800F02C8, &m, &m);
            SetRotMatrix(&m);
            SetTransMatrix(&m);
            if (D_801E96F8[i].unk4 >= 4) {
                prim->depth = (D_801E96F8[i].unk4 - 4) << 10;
                prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
            }
            D_801E937C = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801E937C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801E96F8[i].unk4++;
                if (D_801E96F8[i].unk4 < 8) {
                    active++;
                    D_801E96F8[i].unk6 -= D_801E96F8[i].unk6 >> 4;
                    D_801E96F8[i].unk8.vx += D_801E96F8[i].unk10.vx;
                    D_801E96F8[i].unk8.vy += D_801E96F8[i].unk10.vy;
                    D_801E96F8[i].unk8.vz += D_801E96F8[i].unk10.vz;
                } else {
                    D_801E96F8[i].unk0 = 0;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 15) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < D_801E96F8_COUNT; j++) {
                if (D_801E96F8[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801E96F8_COUNT) {
                break;
            }
            D_801E96F8[j].unk0 = D_801E96F8_UNK0_FLAG_2;
            D_801E96F8[j].unk4 = 0;
            D_801E96F8[j].unk6 = rand() % 1536 + 0x400;
            D_801E96F8[j].unk8 = arg0->unk10;
            from.vx = rand() % 4096 - 0x800;
            from.vy = rand() % 4096 - 0x800;
            from.vz = rand() % 4096 - 0x800;
            VectorNormal(&from, &from);
            amount = rand() % 800 + 800;
            D_801E96F8[j].unk8.vx += amount * from.vx >> 12;
            D_801E96F8[j].unk8.vy += amount * from.vy >> 12;
            D_801E96F8[j].unk8.vz += amount * from.vz >> 12;
            amount = rand() % 130 + 50;
            D_801E96F8[j].unk10.vx = -amount * from.vx >> 12;
            D_801E96F8[j].unk10.vy = -amount * from.vy >> 12;
            D_801E96F8[j].unk10.vz = -amount * from.vz >> 12;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 8 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801B2830(D_801E9368_Node *arg0) {
    VECTOR axis;
    SVECTOR pos;
    MATRIX turn;
    BattleSpritePrim *prim;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801E1274;
    prim->flags = 0;
    for (i = 0; i < D_801E9E78_COUNT; i++) {
        if (D_801E9E78[i].unk0 & D_801E9E78_UNK0_FLAG_1) {
            prim->frame = D_801E9E78[i].unk4;
            pos.vx = 0;
            pos.vy = 0;
            pos.vz = D_801E9E78[i].unk10.vx;
            axis.vx = D_801E9E78[i].unk8.vx;
            axis.vy = D_801E9E78[i].unk8.vy;
            axis.vz = D_801E9E78[i].unk8.vz;
            func_800C6F88(D_801E9E78[i].unk8.pad, &turn, &axis);
            ApplyMatrixSV(&turn, &pos, &pos);
            pos.vx += arg0->unk10.vx;
            pos.vy += arg0->unk10.vy;
            pos.vz += arg0->unk10.vz;
            func_800C96E4(&pos, D_801E9E78[i].unk6, -(D_801E9E78[i].unk6 >> 4));
            D_801E937C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801E937C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801E9E78[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801E9E78[i].unk0 = 0;
                } else {
                    D_801E9E78[i].unk8.pad += D_801E9E78[i].unk10.pad;
                    D_801E9E78[i].unk10.vx -= D_801E9E78[i].unk10.vy;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 5) {
        for (i = 0; i < 6; i++) {
            for (j = 0; j < D_801E9E78_COUNT; j++) {
                if (D_801E9E78[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801E9E78_COUNT) {
                break;
            }
            D_801E9E78[j].unk0 = D_801E9E78_UNK0_FLAG_1;
            D_801E9E78[j].unk4 = 0;
            D_801E9E78[j].unk6 = rand() % 512 + 0x180;
            D_801E9E78[j].unk8.vx = rand() % 4096 - 0x800;
            D_801E9E78[j].unk8.vy = rand() % 4096 - 0x800;
            D_801E9E78[j].unk8.vz = rand() % 4096 - 0x800;
            VectorNormalSS(&D_801E9E78[j].unk8, &D_801E9E78[j].unk8);
            D_801E9E78[j].unk8.pad = rand() % 4096;
            D_801E9E78[j].unk10.vx = rand() % 900 + 600;
            D_801E9E78[j].unk10.vy = D_801E9E78[j].unk10.vx / (rand() % 10 + 16);
            D_801E9E78[j].unk10.pad = rand() % 50 + 30;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 23) {
        return 0;
    }
    for (i = 0; i < D_801E9E78_COUNT; i++) {
        if (D_801E9E78[i].unk0 & D_801E9E78_UNK0_FLAG_1) {
            D_801E9E78[i].unk0 = 0;
        }
    }
    return 2;
}

static s32 func_801B2CC8(D_801E9368_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    MATRIX turn;
    VECTOR scale;
    VECTOR from;
    VECTOR dir;
    VECTOR axis;
    BattleEffectPrim *prim;
    s32 active;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleEffectPrim));
    active = 0;
    prim->dispatch = D_801E346C;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    prim->unk08.cv.r = prim->unk08.cv.g = prim->unk08.cv.b = 0;
    from.vx = 0;
    from.vy = -ONE;
    from.vz = 0;
    for (i = 0; i < D_801E96F8_COUNT; i++) {
        if (D_801E96F8[i].unk0 & D_801E96F8_UNK0_FLAG_4) {
            rot.vx = 0;
            rot.vy = 0;
            rot.vz = 0;
            RotMatrix(&rot, &m);
            m.t[0] = arg0->unk10.vx;
            m.t[1] = arg0->unk10.vy;
            m.t[2] = arg0->unk10.vz;
            dir.vx = D_801E96F8[i].unk8.vx;
            dir.vy = D_801E96F8[i].unk8.vy;
            dir.vz = D_801E96F8[i].unk8.vz;
            VectorNormal(&dir, &dir);
            func_800C6F88(func_800C6EAC(&from, &dir, &axis), &turn, &axis);
            MulMatrix2(&turn, &m);
            axis.vx ^= axis.vz;
            axis.vz ^= axis.vx;
            axis.vx ^= axis.vz;
            func_800C6F88(D_801E96F8[i].unk8.pad, &turn, &axis);
            MulMatrix2(&turn, &m);
            scale.vx = scale.vz = scale.vy = D_801E96F8[i].unk6;
            ScaleMatrix(&m, &scale);
            CompMatrix(&D_800F02C8, &m, &m);
            SetRotMatrix(&m);
            SetTransMatrix(&m);
            if (D_801E96F8[i].unk4 >= 4) {
                prim->depth = (D_801E96F8[i].unk4 - 4) << 10;
                prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
            }
            D_801E937C = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801E937C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801E96F8[i].unk4++;
                if (D_801E96F8[i].unk4 < 8) {
                    active++;
                    D_801E96F8[i].unk8.pad += D_801E96F8[i].unk10.pad;
                    D_801E96F8[i].unk6 += D_801E96F8[i].unk6 / 6;
                } else {
                    D_801E96F8[i].unk0 = 0;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 2) {
        for (i = 0; i < 10; i++) {
            for (j = 0; j < D_801E96F8_COUNT; j++) {
                if (D_801E96F8[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801E96F8_COUNT) {
                break;
            }
            D_801E96F8[j].unk0 = D_801E96F8_UNK0_FLAG_4;
            D_801E96F8[j].unk4 = 0;
            D_801E96F8[j].unk6 = rand() % 1536 + 0x400;
            D_801E96F8[j].unk8.vx = rand() % 4096 - 0x800;
            D_801E96F8[j].unk8.vy = rand() % 4096 - 0x800;
            D_801E96F8[j].unk8.vz = rand() % 4096 - 0x800;
            VectorNormalSS(&D_801E96F8[j].unk8, &D_801E96F8[j].unk8);
            D_801E96F8[j].unk8.pad = rand() % 4096;
            D_801E96F8[j].unk10.pad = rand() % 30 + 10;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 8 || active != 0) {
        return 0;
    }
    return 2;
}

#ifdef NON_MATCHING
s32 func_801B3164(D_801E9368_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    MATRIX turn;
    VECTOR scale;
    VECTOR from; // the direction of a new entry too
    VECTOR dir;
    VECTOR axis;
    VECTOR view;
    BattleEffectPrim *prim;
    s32 active;
    s32 speed;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleEffectPrim));
    active = 0;
    prim->dispatch = D_801E365C;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    prim->unk08.cv.r = prim->unk08.cv.g = prim->unk08.cv.b = 0;
    from.vx = -ONE;
    from.vy = 0;
    from.vz = 0;
    scale.vy = scale.vz = 1408;
    view.vx = D_800E3D78.vx - D_800E3D70.vx;
    view.vy = D_800E3D78.vy - D_800E3D70.vy;
    view.vz = D_800E3D78.vz - D_800E3D70.vz;
    VectorNormal(&view, &view);
    for (i = 0; i < D_801E96F8_COUNT; i++) {
        if (D_801E96F8[i].unk0 & D_801E96F8_UNK0_FLAG_8) {
            rot.vx = 0;
            rot.vy = 0;
            rot.vz = 0;
            RotMatrix(&rot, &m);
            m.t[0] = D_801E96F8[i].unk8.vx + (view.vx * 800 >> 12);
            m.t[1] = D_801E96F8[i].unk8.vy + (view.vy * 800 >> 12);
            m.t[2] = D_801E96F8[i].unk8.vz + (view.vz * 800 >> 12);
            dir.vx = D_801E96F8[i].unk10.vx;
            dir.vy = D_801E96F8[i].unk10.vy;
            dir.vz = D_801E96F8[i].unk10.vz;
            VectorNormal(&dir, &dir);
            func_800C6F88(func_800C6EAC(&from, &dir, &axis), &turn, &axis);
            MulMatrix2(&turn, &m);
            scale.vx = D_801E96F8[i].unk6;
            ScaleMatrix(&m, &scale);
            CompMatrix(&D_800F02C8, &m, &m);
            SetRotMatrix(&m);
            SetTransMatrix(&m);
            if (D_801E96F8[i].unk4 >= 1) {
                prim->depth = (D_801E96F8[i].unk4 - 1) << 11;
                prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
            }
            D_801E937C = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801E937C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801E96F8[i].unk4++;
                if (D_801E96F8[i].unk4 < 3) {
                    active++;
                    D_801E96F8[i].unk8.vx += D_801E96F8[i].unk10.vx;
                    D_801E96F8[i].unk8.vy += D_801E96F8[i].unk10.vy;
                    D_801E96F8[i].unk8.vz += D_801E96F8[i].unk10.vz;
                    D_801E96F8[i].unk10.vx += D_801E96F8[i].unk10.vx >> 4;
                    D_801E96F8[i].unk10.vy += D_801E96F8[i].unk10.vy >> 4;
                    D_801E96F8[i].unk10.vz += D_801E96F8[i].unk10.vz >> 4;
                } else {
                    D_801E96F8[i].unk0 = 0;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 11) {
        rot.vx = 0;
        rot.vy = 0;
        rot.vz = -2400;
        ApplyMatrixSV(&D_800EF2D0[D_801E8520].mtx, &rot, &rot);
        for (i = 0; i < 8; i++) {
            for (j = 0; j < D_801E96F8_COUNT; j++) {
                if (D_801E96F8[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801E96F8_COUNT) {
                break;
            }
            D_801E96F8[j].unk0 = D_801E96F8_UNK0_FLAG_8;
            D_801E96F8[j].unk4 = 0;
            D_801E96F8[j].unk6 = rand() % 5120 + 0x800;
            D_801E96F8[j].unk8.vx = arg0->unk10.vx + rot.vx;
            D_801E96F8[j].unk8.vy = arg0->unk10.vy + rot.vy;
            D_801E96F8[j].unk8.vz = arg0->unk10.vz + rot.vz;
            D_801E96F8[j].unk8.vx += rand() % 500 - 250;
            D_801E96F8[j].unk8.vy += rand() % 500 - 250;
            D_801E96F8[j].unk8.vz += rand() % 500 - 250;
            from.vx = arg0->unk10.vx - D_801E96F8[j].unk8.vx;
            from.vy = arg0->unk10.vy - D_801E96F8[j].unk8.vy;
            from.vz = arg0->unk10.vz - D_801E96F8[j].unk8.vz;
            VectorNormal(&from, &from);
            speed = rand() % 100 + 60;
            D_801E96F8[j].unk10.vx = speed * from.vx >> 12;
            D_801E96F8[j].unk10.vy = speed * from.vy >> 12;
            D_801E96F8[j].unk10.vz = speed * from.vz >> 12;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 3 || active != 0) {
        return 0;
    }
    return 2;
}
#else
INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B3164);
#endif

static s32 func_801B37B4(D_801E9368_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;
    SVECTOR *from;
    SVECTOR *to;
    SVECTOR *out;
    s32 amount;
    s32 i;

    rot.vx = 500;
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
    prim->dispatch = D_801E64EC;
    prim->unk08.cv.r = prim->unk08.cv.g = prim->unk08.cv.b = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC < 8) {
        prim->depth = ONE - (arg0->unkC << 9);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    } else if (arg0->unkC >= 12) {
        prim->depth = (arg0->unkC - 12) * 682;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    if (arg0->unkC >= 8) {
        prim->unk04 = (s32 *)D_801EA778;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK2000;
        amount = rsin((arg0->unkC - 8) * 56);
        from = D_801E64F4;
        to = D_801E7A7C;
        for (i = 0; i < D_801EA778_COUNT; i++, from++, to++) {
            D_801EA778[i].vx = from->vx + ((to->vx - from->vx) * amount >> 12);
            D_801EA778[i].vy = from->vy + ((to->vy - from->vy) * amount >> 12);
            D_801EA778[i].vz = from->vz + ((to->vz - from->vz) * amount >> 12);
        }
    }
    D_801E937C = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801E937C);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 8) {
        arg0->unk1C += arg0->unk1E >> 3;
    }
    arg0->unkC++;
    return (arg0->unkC >= 18) * 2;
}

static s32 func_801B3A88(D_801E9368_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    if (arg0->unkE > 0) {
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            arg0->unkE--;
        }
        return 0;
    }
    rot.vx = 41;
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
    prim->dispatch = D_801E64EC;
    prim->unk04 = (s32 *)D_801E7A7C;
    prim->unk08.cv.r = prim->unk08.cv.g = prim->unk08.cv.b = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 |
                  BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    if (arg0->unkC >= 14) {
        prim->depth = (arg0->unkC - 14) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801E937C = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801E937C);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unk1C += arg0->unk1E;
        arg0->unk1E += arg0->unk1E >> 3;
        arg0->unkC++;
        return (arg0->unkC >= 22) * 2;
    }
    return 0;
}

static s32 func_801B3C50(D_801E9368_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    func_801B0FBC_arg0 *mesh;
    SVECTOR *from;
    s32 time;
    s32 i;

    rot.vx = 0;
    rot.vy = 2048;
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
    mesh = func_800B3698(sizeof(func_801B0FBC_arg0));
    mesh->unk0 = D_801E169C;
    mesh->unk20 = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    mesh->unk18.x = 64;
    mesh->unk18.y = 0;
    mesh->unk18.w = 64;
    mesh->unk18.h = 128;
    mesh->unk14 = arg0->unkC * 10;
    if (arg0->unkC >= 32) {
        mesh->unk8.r = mesh->unk8.g = mesh->unk8.b = 0;
        mesh->unkC = (arg0->unkC - 32) << 9;
        mesh->unk20 |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    if (arg0->unkC >= 16) {
        time = arg0->unkC - 16;
        from = (SVECTOR *)&D_801E169C[2];
        for (i = 0; i < 93; i++, from++) {
            D_801EA778[i].vx = from->vx + D_801EA238[i].vx * time;
            D_801EA778[i].vy = from->vy + D_801EA238[i].vy * time;
            D_801EA778[i].vz = from->vz + D_801EA238[i].vz * time;
        }
        mesh->unk4 = (s32 *)D_801EA778;
        mesh->unk20 |= BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    }
    D_801E937C = func_801B05FC(mesh, D_800FA5E8->ot, 2, D_801E937C);
    func_800B36B8(sizeof(func_801B0FBC_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 4;
    arg0->unkC++;
    return (arg0->unkC >= 40) * 2;
}

static s32 func_801B3EC8(D_801E9368_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    func_801B0FBC_arg0 *mesh;

    if (arg0->unk1A > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unk1A--;
        return 0;
    }
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = ONE;
    ScaleMatrix(&m, &scale);
    mesh = func_800B3698(sizeof(func_801B0FBC_arg0));
    mesh->unk0 = D_801E8418[arg0->unkE];
    mesh->unk20 = 0;
    mesh->unk58.vx = D_801E8438[arg0->unkE];
    mesh->unk58.vy = 0;
    mesh->unk58.vz = D_801E8458[arg0->unkE];
    mesh->unk60.vx = arg0->unk1C;
    mesh->unk60.vy = arg0->unk20;
    mesh->unk60.vz = (u16)arg0->unkC * 2;
    CompMatrix(&D_800F02C8, &m, &mesh->unk8C);
    D_801E937C = func_801B0FBC(mesh, D_800FA5E8->ot, 2, D_801E937C);
    func_800B36B8(sizeof(func_801B0FBC_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk10.vy += arg0->unk10.pad;
    arg0->unk10.pad -= arg0->unk10.pad / 4;
    arg0->unk10.vz += arg0->unk18;
    if (arg0->unk18 < -150) {
        arg0->unk18 -= arg0->unk18 >> 5;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E += arg0->unk1E >> 4;
    arg0->unk20 += arg0->unk22;
    arg0->unk22 += arg0->unk22 >> 4;
    arg0->unkC++;
    return (arg0->unkC >= 30) * 2;
}

static s32 func_801B4114(D_801E9368_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    if (arg0->unk1A > 0) {
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            arg0->unk1A--;
        }
        return 0;
    }
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = 41;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vz = ONE;
    scale.vy = 0;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801E8418[arg0->unkE];
    prim->unk08.cv.r = prim->unk08.cv.g = prim->unk08.cv.b = 0;
    prim->depth = 0xC00;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    if (arg0->unkC >= 12) {
        prim->depth = 0xC00 - (arg0->unkC - 12) * 384;
    }
    D_801E937C = (u8 *)func_800CBC68(prim, &D_800FA5E8->unk4064[1], 13, (s32)D_801E937C);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        return (arg0->unkC >= 21) * 2;
    }
    return 0;
}

static void func_801B42B4(SVECTOR *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    RECT area;
    s32 ofsX;
    s32 ofsY;
    s32 left = 2259;
    s32 front = 1740;
    s32 right = 2619;
    s32 back = 2679;
    s32 width;
    s32 depth;
    s32 cols;
    s32 rows;
    s32 x;
    s32 y;
    func_800BB1B4_arg1 *work;
    func_801B42B4_entry *entries;

    setRECT(&area, 512, 256, 128, 256);
    width = left + right;
    depth = front + back;
    cols = width / area.w;
    rows = depth / area.h;
    if (cols % area.w != 0) {
        cols++;
    }
    if (rows % area.h != 0) {
        rows++;
    }
    x = (left - right) / 2 / cols;
    y = (front - back) / 2 / rows;
    rot.vx = 0x400;
    rot.vy = 0;
    rot.vz = 0;
    m.t[0] = x - arg0->vx / cols - 2;
    m.t[1] = arg0->vz / rows - y - 5;
    m.t[2] = D_800FA500;
    RotMatrix(&rot, &m);
    scale.vx = 0x1000000 / ((width << 12) / area.w);
    scale.vy = 0;
    scale.vz = 0x1000000 / ((depth << 12) / area.h);
    ScaleMatrix(&m, &scale);
    SetDrawEnv(&D_801E84B8, &D_800FA508[D_800E3F78 ^ 1]);
    AddPrim(D_800FA5E8->ot, &D_801E84B8);
    ReadGeomOffset(&ofsX, &ofsY);
    SetGeomOffset(area.w / 2, area.h / 2);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    work = func_800B3698(sizeof(func_800BB1B4_arg1));
    work->unk18 = 320;
    work->unk1A = 216;
    work->unk14 = 0;
    work->unk16 = 0;
    entries = (func_801B42B4_entry *)D_800EF738;
    work->unk24 = D_800EF738[1].level;
    *(s32 *)&work->unk1C = *(s32 *)&D_800EF738[1].r;
    work->unk10 = -1;
    work->unk20 = -1;
    work->unk04 = (func_800BB368_out *)D_800F085C;
    if (entries[1].unk0 & FUNC_801B42B4_ENTRY_UNK0_FLAG_100) {
        func_800BC420(&entries[1].unk14);
        func_800BD1B4(&entries[1].unk14, &m);
        D_801E937C = (u8 *)func_800BB1B4(&entries[1].unk4, work, D_800FA5E8->ot, 16, (s32)D_801E937C);
    }
    func_800B36B8(sizeof(func_800BB1B4_arg1));
    SetGeomOffset(ofsX, ofsY);
    AddPrim(D_800FA5E8->ot, &D_801E84A0);
    SetDrawArea(&D_801E84F8, &area);
    AddPrim(D_800FA5E8->ot, &D_801E84F8);
    D_801E8514[0] = area.x;
    D_801E8514[1] = area.y;
    SetDrawOffset(&D_801E8508, D_801E8514);
    AddPrim(D_800FA5E8->ot, &D_801E8508);
}

static s32 func_801B4760(D_801E9368_Node *arg0) {
    VECTOR dir;
    BattleSpritePrim *prim;
    s32 active;
    s32 speed;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801E0D08;
    prim->flags = 0;
    for (i = 0; i < D_801E9E78_COUNT; i++) {
        if (D_801E9E78[i].unk0 & D_801E9E78_UNK0_FLAG_1) {
            prim->frame = D_801E9E78[i].unk4;
            func_800C96E4(&D_801E9E78[i].unk8, D_801E9E78[i].unk6, -(D_801E9E78[i].unk6 >> 4));
            D_801E937C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801E937C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801E9E78[i].unk4++;
                if (D_801E9E78[i].unk4 >= 16) {
                    D_801E9E78[i].unk0 = 0;
                } else {
                    active++;
                    D_801E9E78[i].unk8.vx += D_801E9E78[i].unk10.vx;
                    D_801E9E78[i].unk8.vy += D_801E9E78[i].unk10.vy;
                    D_801E9E78[i].unk8.vz += D_801E9E78[i].unk10.vz;
                    D_801E9E78[i].unk10.vx -= D_801E9E78[i].unk10.vx >> 3;
                    D_801E9E78[i].unk10.vy -= D_801E9E78[i].unk10.vy >> 3;
                    D_801E9E78[i].unk10.vz -= D_801E9E78[i].unk10.vz >> 4;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 23) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < D_801E9E78_COUNT; j++) {
                if (D_801E9E78[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801E9E78_COUNT) {
                break;
            }
            D_801E9E78[j].unk0 = D_801E9E78_UNK0_FLAG_1;
            D_801E9E78[j].unk4 = 0;
            D_801E9E78[j].unk6 = rand() % 4096 + 0x900;
            D_801E9E78[j].unk8 = arg0->unk10;
            D_801E9E78[j].unk8.vx += rand() % 2000 - 1000;
            D_801E9E78[j].unk8.vy -= rand() % 125 + 200;
            D_801E9E78[j].unk8.vz -= rand() % 2000 + 300;
            dir.vx = D_801E9E78[j].unk8.vx - arg0->unk10.vx;
            dir.vy = D_801E9E78[j].unk8.vy - arg0->unk10.vy;
            dir.vz = D_801E9E78[j].unk8.vz - arg0->unk10.vz;
            VectorNormal(&dir, &dir);
            speed = rand() % 120 + 180;
            D_801E9E78[j].unk10.vx = speed * dir.vx >> 12;
            D_801E9E78[j].unk10.vy = speed * dir.vy >> 12;
            D_801E9E78[j].unk10.vz = speed * dir.vz >> 12;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 16 || active != 0) {
        return 0;
    }
    return 2;
}

#ifdef NON_MATCHING
s32 func_801B4BA0(D_801E9368_Node *arg0) {
    VECTOR dir;
    BattleSpritePrim *prim;
    s32 active;
    s32 speed;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801E14F0;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    for (i = 0; i < D_801E96F8_COUNT; i++) {
        if (D_801E96F8[i].unk0 & D_801E96F8_UNK0_FLAG_1) {
            prim->frame = D_801E96F8[i].unk4;
            func_800C96E4(&D_801E96F8[i].unk8, D_801E96F8[i].unk6, -(D_801E96F8[i].unk6 >> 4));
            D_801E937C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801E937C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801E96F8[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801E96F8[i].unk0 = 0;
                } else {
                    active++;
                    D_801E96F8[i].unk6 -= D_801E96F8[i].unk6 >> 5;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 7) {
        for (i = 0; i < 5; i++) {
            for (j = 0; j < D_801E96F8_COUNT; j++) {
                if (D_801E96F8[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801E96F8_COUNT) {
                break;
            }
            D_801E96F8[j].unk0 = D_801E96F8_UNK0_FLAG_1;
            D_801E96F8[j].unk4 = 0;
            D_801E96F8[j].unk6 = rand() % 3584 + 0x800;
            D_801E96F8[j].unk8 = arg0->unk10;
            D_801E96F8[j].unk8.vx += rand() % 1400 - 700;
            D_801E96F8[j].unk8.vy += rand() % 1400 - 700;
            D_801E96F8[j].unk8.vz += rand() % 1400 - 700;
            dir.vx = D_801E96F8[j].unk8.vx - arg0->unk10.vx;
            dir.vy = D_801E96F8[j].unk8.vy - arg0->unk10.vy;
            dir.vz = D_801E96F8[j].unk8.vz - arg0->unk10.vz;
            VectorNormal(&dir, &dir);
            speed = rand() % 190 + 150;
            D_801E96F8[j].unk10.vx = speed * dir.vx >> 12;
            D_801E96F8[j].unk10.vy = speed * dir.vy >> 12;
            D_801E96F8[j].unk10.vz = speed * dir.vz >> 12;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 16 || active != 0) {
        return 0;
    }
    return 2;
}
#else
INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B4BA0);
#endif

static s32 func_801B4FC0(D_801E9368_Node *arg0) {
    VECTOR unused; // the original's stack frame has room for it
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleSpritePrim *prim;
    s32 count;
    s32 spread;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801E0EB4;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    for (i = 0; i < D_801E96F8_COUNT; i++) {
        if (D_801E96F8[i].unk0 & D_801E96F8_UNK0_FLAG_2) {
            prim->frame = D_801E96F8[i].unk4;
            rot.vx = 0x400;
            rot.vy = 0;
            rot.vz = D_801E96F8[i].unk10.vz;
            RotMatrix(&rot, &m);
            m.t[0] = D_801E96F8[i].unk8.vx;
            m.t[1] = D_801E96F8[i].unk8.vy;
            m.t[2] = D_801E96F8[i].unk8.vz;
            scale.vx = scale.vy = D_801E96F8[i].unk6;
            ScaleMatrix(&m, &scale);
            CompMatrix(&D_800F02C8, &m, &m);
            SetRotMatrix(&m);
            SetTransMatrix(&m);
            D_801E937C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801E937C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801E96F8[i].unk4 -= 2;
                if (D_801E96F8[i].unk4 < 0) {
                    D_801E96F8[i].unk0 = 0;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 13) {
        count = arg0->unkC / 7 + 2;
        for (i = 0; i < count; i++) {
            for (j = 0; j < D_801E96F8_COUNT; j++) {
                if (D_801E96F8[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801E96F8_COUNT) {
                break;
            }
            D_801E96F8[j].unk0 = D_801E96F8_UNK0_FLAG_2;
            D_801E96F8[j].unk4 = 19;
            D_801E96F8[j].unk6 = rand() % 5120 + 0x900;
            D_801E96F8[j].unk8.vx = arg0->unk10.vx;
            D_801E96F8[j].unk8.vy = 0;
            D_801E96F8[j].unk8.vz = arg0->unk10.vz + 2200;
            spread = 300 + (arg0->unkC << 3) * (rand() % 190) + rand() % 70 * 30;
            D_801E96F8[j].unk8.vx += rand() % spread - (spread >> 1);
            D_801E96F8[j].unk8.vz += rand() % (spread >> 2) - (spread >> 3);
            D_801E96F8[j].unk10.vz = rand() % 2048;
        }
    }
    arg0->unk10.vz -= 580;
    arg0->unkC++;
    return (D_801E93B4 == 0) * 2;
}

static s32 func_801B53DC(D_801E8548_Node *arg0) {
    if (arg0->unkC == 2) {
        func_800B2FF8(D_801E9378 + 0x10000, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
        arg0->unkE = 0;
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

static void func_801B5440(SVECTOR *arg0, SVECTOR *arg1, s32 arg2, s32 arg3) {
    s32 i;

    for (i = 0; i < arg2; i++, arg0++, arg1++) {
        D_801EA238[i].vx = (arg1->vx - arg0->vx) / arg3;
        D_801EA238[i].vy = (arg1->vy - arg0->vy) / arg3;
        D_801EA238[i].vz = (arg1->vz - arg0->vz) / arg3;
    }
}

static void func_801B5550(s32 arg0) {
    D_801E93B0 = arg0;
    D_801E93AC++;
}

static s32 func_801B556C(D_801E9368_Node *arg0) {
    SVECTOR pos;
    D_801E9368_Node *task;
    D_801E9368_Node *other;
    D_801E8548_Node *loader;
    s32 slot;
    s32 size; // the match needs it
    s32 i;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        if ((D_800EEC5C & BATTLE_STATE_UNK001) || func_800C5490() < 0) {
            return 0;
        }
    }
    if (arg0->unkC == 1) {
        func_800B3B54(&D_800EF2D0[D_801E8520], &D_801E9388, &D_801B6234);
        func_800C2AB0(&D_800EF2D0[D_801E8520], 1);
    }
    if (arg0->unkC == 2) {
        task = func_800B2A84(&D_801E9368, func_801B1348);
        task->unkC = 0;
        for (i = 0; i < D_801E93B8_COUNT; i++) {
            D_801E93B8[i].unk0 = 0;
        }
    }
    if (arg0->unkC == 6) {
        func_800C6DEC(&D_800EF2D0[D_801E8520], &pos);
        pos.vy ^= pos.pad;
        pos.pad ^= pos.vy;
        pos.vy ^= pos.pad;
        task = func_800B2A84(&D_801E9368, func_801B1A90);
        task->unkC = 0;
        task->unk10 = pos;
        task->unk18 = rand() % 4096;
        task->unk1A = -(rand() % 40 + 50);
        task->unk1C = 0xD00;
        task = func_800B2A84(&D_801E9368, func_801B1C80);
        task->unkC = 0;
        task->unk10 = pos;
        task = func_800B2A84(&D_801E9368, func_801B204C);
        task->unkC = 0;
        task->unk10 = pos;
        task->unk1C = task->unk1E = 0x400;
    }
    if (arg0->unkC == 18) {
        pos = D_801E96D0;
        pos.vx += D_801E96E8.vx * 444 >> 12;
        pos.vy += D_801E96E8.vy * 444 >> 12;
        pos.vz += D_801E96E8.vz * 444 >> 12;
        arg0->unk10 = pos;
        task = func_800B2A84(&D_801E9368, func_801B21D0);
        task->unkC = 0;
        task->unk10 = pos;
        task->unk1C = 192;
        task->unk1E = 96;
        task = func_800B2A84(&D_801E9368, func_801B22D8);
        task->unkC = 0;
        task->unk10 = pos;
        task = func_800B2A84(&D_801E9368, func_801B2830);
        task->unkC = 0;
        task->unk10 = pos;
    }
    if (arg0->unkC == 31) {
        task = func_800B2A84(&D_801E9368, func_801B2CC8);
        task->unkC = 0;
        task->unk10 = arg0->unk10;
    }
    if (arg0->unkC == 40) {
        task = func_800B2A84(&D_801E9368, func_801B3164);
        task->unkC = 0;
        func_800B3960(&D_800EF2D0[D_801E8520], FUNC_800B3960_UNK_F0, 0, &task->unk10);
        pos.vx = 0;
        pos.vy = 0;
        pos.vz = 2600;
        ApplyMatrixSV(&D_800EF2D0[D_801E8520].mtx, &pos, &pos);
        task->unk10.vx += pos.vx;
        task->unk10.vy += pos.vy;
        task->unk10.vz += pos.vz;
    }
    if (arg0->unkC == 57) {
        task = func_800B2A84(&D_801E9368, func_801B37B4);
        task->unkC = 0;
        func_800C6DEC(&D_800EF2D0[D_801E8520], &task->unk10);
        task->unk18 = D_800EF2D0[D_801E8520].facing;
        size = 0x500;
        task->unk1C = size;
        task->unk1E = 213;
        other = func_800B2A84(&D_801E9368, func_801B3A88);
        other->unkC = 0;
        other->unkE = 22;
        func_800B37E0(D_801E8518->unk002, &other->unk10);
        other->unk10.vy = -1400;
        other->unk10.vz += 3000;
        other->unk18 = rand() % 4096;
        other->unk1C = 0x500;
        other->unk1E = 0x100;
    }
    if (arg0->unkC == 71) {
        func_800B37E0(D_801E8518->unk002, &arg0->unk10);
        arg0->unk10.vz -= 800;
        func_801B42B4(&arg0->unk10);
        func_800C52D0(537, D_801E9378 + 0x10000);
    }
    if (arg0->unkC == 93) {
        task = func_800B2A84(&D_801E9368, func_801B4FC0);
        task->unkC = 0;
        task->unk10 = arg0->unk10;
        D_801E93B4 = 1;
    }
    if (arg0->unkC == 110) {
        func_800C6D3C(0, 1, 10, 0xFF);
    }
    if (arg0->unkC == 108) {
        if (func_800C5490() < 0) {
            return 0;
        }
        func_800BB084(D_801E9378 + 0x10000);
        loader = func_800B2A84(&D_801E8548, func_801B53DC);
        loader->unkC = 0;
    }
    if (arg0->unkC == 111) {
        task = func_800B2A84(&D_801E9368, func_801B3C50);
        task->unkC = 0;
        task->unk10 = arg0->unk10;
        task->unk10.vz += 2300;
        task->unk1C = task->unk1E = 896;
        func_801B5440(D_801E16A4, D_801E2AC4, 93, 24);
        D_801E93B4 = 0;
    }
    if (arg0->unkC == 111) {
        for (i = 0; i < 8; i++) {
            task = func_800B2A84(&D_801E9368, func_801B3EC8);
            task->unkC = 0;
            task->unkE = i;
            task->unk10 = arg0->unk10;
            task->unk10.pad = -(rand() % 300 + 300);
            task->unk18 = -(rand() % 180 + 460);
            task->unk1A = rand() % 9 + i * (rand() % 3);
            task->unk1C = 0;
            task->unk1E = rand() % 25 + 20;
            task->unk20 = 0;
            task->unk22 = rand() % 30 + 35;
            if (task->unk1E & 0x801) {
                task->unk22 = -task->unk22;
            }
            other = func_800B2A84(&D_801E9368, func_801B4114);
            other->unkC = 0;
            other->unkE = i;
            other->unk10 = arg0->unk10;
            other->unk1A = task->unk1A;
        }
    }
    if (arg0->unkC == 111) {
        task = func_800B2A84(&D_801E9368, func_801B4760);
        task->unkC = 0;
        task->unk10 = arg0->unk10;
        task->unk10.vz += 2700;
    }
    if (arg0->unkC == 116) {
        for (i = 0; i < D_801E8518->anims->unk010; i++) {
            slot = D_801E8518->anims->parts[i].half[0].unk0;
            task = func_800B2A84(&D_801E9368, func_801B4BA0);
            task->unkC = 0;
            func_800C6DEC(&D_800EF2D0[slot], &task->unk10);
            task->unk1C = D_800EF2D0[slot].unk026 * 275 >> 9;
        }
    }
    if (arg0->unkC == 150) {
        func_800C00D8(D_801E8518->anims->parts, D_801E8518->anims->unk010);
    }
    if (arg0->unkC >= 162) {
        func_800C6DB4(0x800 - ((arg0->unkC - 162) << 8), 0);
    }
    if (arg0->unkC == 1) {
        func_800C4764(D_801E7FBC, 0x8000, 0x80);
    }
    if (arg0->unkC == 57) {
        func_800C4764(D_801E81E4, 0x8000, 0x80);
    }
    arg0->unkC++;
    if (arg0->unkC < 171) {
        return 0;
    }
    func_800C6DB4(0, 0);
    return 2;
}

static s32 func_801B61C8(D_801E9368_Node *arg0) {
    s32 done;

    D_801E937C = (arg0->unkC & 1) ? D_801E9378 + 0x8000 : D_801E9378;
    done = (func_800B2B68(&D_801E9368) == 0) * 2;
    arg0->unkC++;
    return done;
}
