/**
 * @file effect_315.c
 * @brief Fake President Death
 */
#include "common.h"
#include "effect.h"
#include "effect/effect_315.h"
#include "effect/lib/emit_mode.h"
#include "battle/bc_object16.h"
#include "psxsdk/inline_c.h"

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
} func_801A36C4_arg0;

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
} func_801A2514_packet;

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
} func_801A2B14_packet;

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
} func_801A305C_packet;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801DB238_Node;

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
} D_801DC058_Node;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ u8 pad16[0x18 - 0x16];
} D_801DC078_Entry;

typedef struct {
    /** 0x00 */ func_800BB1B4_arg1 unk0;
    /** 0x2C */ s32 unk2C;
    /** 0x30 */ s32 unk30;
    /** 0x34 */ s32 unk34;
    /** 0x38 */ s32 unk38;
    /** 0x3C */ s32 unk3C;
    /** 0x40 */ u8 pad40[0x74 - 0x40];
    /** 0x74 */ SVECTOR unk74;
    /** 0x7C */ MATRIX unk7C;
} func_801A4570_arg0;

typedef struct {
    /** 0x00 */ BattleEffectPrim unk0;
    /** 0x58 */ u32 unk58;
    /** 0x5C */ u32 unk5C;
} func_801A1DDC_arg0;

#define D_801DB178_COUNT 12
#define D_801DB1A8_COUNT 24
#define D_801DB218_COUNT 2
#define D_801DB248_COUNT 100
#define D_801DC078_COUNT 200

extern u8 D_801A74E8[];
extern u8 D_801A7624[];
extern s32 D_801D8798[];
extern s32 D_801D9048[];
extern s32 D_801D9508[];
extern s32 D_801D9DB0[];
extern u32 D_801DB178[D_801DB178_COUNT];
extern u32 D_801DB1A8[D_801DB1A8_COUNT];
extern EffectAnimSet *D_801DB208;
extern s32 D_801DB20C;
extern s32 D_801DB210;
extern D_801DB238_Node D_801DB218[D_801DB218_COUNT];
extern func_800B2A84_List D_801DB238;
extern D_801DC058_Node D_801DB248[D_801DB248_COUNT];
extern func_800B2A84_List D_801DC058;
extern u8 *D_801DC068;
extern s32 D_801DC06C; // a packet pointer, kept as the integer func_800CBC68 takes and returns
extern D_801DC078_Entry D_801DC078[D_801DC078_COUNT];

func_801A36C4_prim *func_801A0104(func_801A1DDC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);
func_801A36C4_prim *func_801A03EC(func_801A1DDC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);
func_801A36C4_prim *func_801A072C(func_801A1DDC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);
func_801A36C4_prim *func_801A0AC8(func_801A1DDC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);
func_801A36C4_prim *func_801A0EC8(func_801A1DDC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);
func_801A36C4_prim *func_801A11F0(func_801A1DDC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);
func_801A36C4_prim *func_801A1598(func_801A1DDC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);
func_801A36C4_prim *func_801A1974(func_801A1DDC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);
static func_801A36C4_prim *func_801A1DDC(func_801A1DDC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);
static func_801A36C4_prim *func_801A200C(func_801A36C4_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);
static func_801A36C4_prim *func_801A2514(func_801A36C4_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);
static func_801A36C4_prim *func_801A2B14(func_801A36C4_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);
static func_801A36C4_prim *func_801A305C(func_801A36C4_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);
static func_801A36C4_prim *func_801A36C4(func_801A36C4_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);
s32 func_801A41C0(EffectMesh *arg0, func_801A4570_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4);
static void func_801A4570(func_801A4570_arg0 *arg0, BattleEffectSlot *arg1);
static s32 func_801A55E8(D_801DC058_Node *arg0);
static s32 func_801A5784(D_801DC058_Node *arg0);
static s32 func_801A5950(D_801DC058_Node *arg0);
static s32 func_801A5B2C(D_801DC058_Node *arg0);
static s32 func_801A62A0(D_801DC058_Node *arg0);
static s32 func_801A6498(D_801DC058_Node *arg0);
static s32 func_801A6614(D_801DC058_Node *arg0);
static s32 func_801A6830(D_801DC058_Node *arg0);
s32 func_801A6A44(D_801DC058_Node *arg0);
static s32 func_801A73F4(D_801DB238_Node *arg0);
static s32 func_801A744C(D_801DB238_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801DB238_Node *task;
    D_801DC058_Node *node;
    s32 i;

    D_801DC068 = D_801A7624;
    D_801DB208 = arg0;
    D_801DB20C = arg0->anims->parts->half[0].unk0;
    D_801DB210 = arg0->slot;
    func_800B2A00(&D_801DB238, D_801DB218, sizeof(D_801DB238_Node), D_801DB218_COUNT);
    task = func_800B2A84(&D_801DB238, func_801A744C);
    task->unkC = 0;
    func_800B2A00(&D_801DC058, D_801DB248, sizeof(D_801DC058_Node), D_801DB248_COUNT);
    node = func_800B2A84(&D_801DC058, func_801A6A44);
    node->unkC = 0;
    for (i = 0; i < D_801DC078_COUNT; i++) {
        D_801DC078[i].unk0 = 0;
    }
    func_800C3BE0(D_801A74E8);
    func_800BB084(D_801A7624);
    return &D_801DB238;
}

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A0104);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A03EC);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A072C);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A0AC8);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A0EC8);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A11F0);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A1598);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A1974);

static func_801A36C4_prim *func_801A1DDC(func_801A1DDC_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3) {
    arg0->unk0.unk04 = arg0->unk0.dispatch + 2;
    arg0->unk0.unk20 = (s32 *)((u8 *)arg0->unk0.dispatch + *arg0->unk0.dispatch);
    if (!(arg0->unk0.flags & BATTLE_EFFECT_PRIM_FLAG_UNK1000)) {
        arg0->unk0.unk18 = 0;
    }
    gte_ldfcb(arg0->unk0.unk08.bytes.bgR, arg0->unk0.unk08.bytes.bgG, arg0->unk0.unk08.bytes.bgB);
    if (*arg0->unk0.unk20 != 0) {
        arg3 = func_801A0104(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk0.unk20++;
    }
    if (*arg0->unk0.unk20 != 0) {
        arg3 = func_801A03EC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk0.unk20++;
    }
    if (*arg0->unk0.unk20 != 0) {
        arg3 = func_801A072C(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk0.unk20++;
    }
    if (*arg0->unk0.unk20 != 0) {
        arg3 = func_801A0AC8(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk0.unk20++;
    }
    if (*arg0->unk0.unk20 != 0) {
        arg3 = func_801A0EC8(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk0.unk20++;
    }
    if (*arg0->unk0.unk20 != 0) {
        arg3 = func_801A11F0(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk0.unk20++;
    }
    if (*arg0->unk0.unk20 != 0) {
        arg3 = func_801A1598(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk0.unk20++;
    }
    if (*arg0->unk0.unk20 != 0) {
        arg3 = func_801A1974(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk0.unk20++;
    }
    return arg3;
}

static func_801A36C4_prim *func_801A200C(func_801A36C4_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3) {
    EffectEmitTexTri *tri;
    func_801A36C4_prim *prim;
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

static func_801A36C4_prim *func_801A2514(func_801A36C4_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3) {
    EffectEmitTexQuad *quad;
    func_801A2514_packet *prim;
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
    prim = (func_801A2514_packet *)arg3; // the packet buffer holds every kind of packet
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
    return (func_801A36C4_prim *)prim;
}

static func_801A36C4_prim *func_801A2B14(func_801A36C4_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3) {
    EffectEmitGouraudTexTri *tri;
    func_801A2B14_packet *prim;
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
    prim = (func_801A2B14_packet *)arg3; // the packet buffer holds both kinds of packet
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
    return (func_801A36C4_prim *)prim;
}

static func_801A36C4_prim *func_801A305C(func_801A36C4_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3) {
    EffectEmitGouraudTexQuad *quad;
    func_801A305C_packet *prim;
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
    prim = (func_801A305C_packet *)arg3; // the packet buffer holds every kind of packet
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
    return (func_801A36C4_prim *)prim;
}

static func_801A36C4_prim *func_801A36C4(func_801A36C4_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3) {
    RECT rect;

    arg0->unk4 = arg0->unk0 + 2;
    arg0->unk24 = (s32 *)((u8 *)arg0->unk0 + arg0->unk0[0]); // the first word is an offset in bytes
    rect.x = rect.y = 0;
    rect.w = rect.h = 0;
    arg0->unk74 = _get_tw(&arg0->unk18);
    arg0->unk78 = _get_tw(&rect);
    arg0->unk6C = arg0->unk10 % arg0->unk18.w;
    arg0->unk70 = arg0->unk14 % arg0->unk18.h;
    gte_SetFarColor(arg0->unk8.cv.r, arg0->unk8.cv.g, arg0->unk8.cv.b);
    arg0->unk24 += 2;
    if (*arg0->unk24 != 0) {
        arg3 = func_801A200C(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A2514(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    arg0->unk24 += 2;
    if (*arg0->unk24 != 0) {
        arg3 = func_801A2B14(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A305C(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    return arg3;
}

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A395C);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A3EF4);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A41C0);

static void func_801A4570(func_801A4570_arg0 *arg0, BattleEffectSlot *arg1) {
    struct EffectAttachment *attach = &arg1->unk060;

    if (!(arg1->flags & BATTLE_SLOT_FLAG_UNK20)) {
        D_800FA5F0 = func_800BC060(arg1, D_800FA5E8->unk4064, 16, D_800FA5F0);
    }
    CompMatrix(&D_800F02C8, &arg1->mtx, &arg0->unk7C);
    func_800BD1B4(attach, &arg1->mtx);
    arg0->unk0.unk18 = 320;
    arg0->unk0.unk14 = 0;
    arg0->unk0.unk16 = 0;
    arg0->unk0.unk1A = 216;

    // D_800F085C is a byte cursor reused here as this pointer type.
    arg0->unk0.unk04 = (func_800BB368_out *)D_800F085C;
    arg0->unk0.unk1C.word = arg1->unk028.word;
    arg0->unk0.unk20 = arg1->unk07C;
    arg0->unk0.unk28 = arg0->unk0.unk29 = arg0->unk0.unk2A = arg1->unk7;
    arg0->unk0.unk10 = D_800FA4FC;
    D_800FA5F0 = func_801A41C0(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800BC420(attach);
    if (arg1->unk078 != NULL && !(arg1->flags & BATTLE_SLOT_FLAG_UNK200)) {
        attach = arg1->unk078;
        arg0->unk0.unk20 = -1;
        func_800BD1B4(attach, &arg1->mtx);
        D_800FA5F0 = func_801A41C0(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
        func_800BC420(attach);
    }
}

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A4700);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A4DC0);

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A51D0);

static s32 func_801A55E8(D_801DC058_Node *arg0) {
    // never used, but the compiled code only matches the original with their stack space
    MATRIX unusedMtx;
    VECTOR unusedVec;
    func_801A4570_arg0 *work;
    s32 slot = arg0->unkE;

    if (arg0->unkC <= 64) {
        work = func_800B3698(sizeof(func_801A4570_arg0));
        if (arg0->unkC < 70) {
            work->unk2C = arg0->unkC * 4096 / 70;
        } else {
            work->unk2C = 4096;
        }
        work->unk30 = arg0->unk20;
        work->unk34 = 700;
        work->unk38 = 10;
        work->unk3C = arg0->unk22;
        work->unk74 = arg0->unk10;
        D_800EF2D0[slot].flags |= BATTLE_SLOT_FLAG_UNK04;
        func_801A4570(work, &D_800EF2D0[slot]);
        func_800B36B8(sizeof(func_801A4570_arg0));
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 70) {
        arg0->unk10.vy += arg0->unk22;
    }
    arg0->unkC++;
    if (arg0->unkC > 65) {
        D_800EF2D0[slot].flags |= BATTLE_SLOT_FLAG_UNK04;
        return 2;
    }
    return 0;
}

static s32 func_801A5784(D_801DC058_Node *arg0) {
    // never used, but the compiled code only matches the original with their stack space
    MATRIX unusedMtx;
    VECTOR unusedVec;
    func_801A4570_arg0 *work;
    s32 slot = arg0->unkE;

    if (arg0->unkC < 110) {
        D_800EF2D0[slot].pos.vx = arg0->unk10.vx;
        D_800EF2D0[slot].pos.vz = arg0->unk10.vz;
        work = func_800B3698(sizeof(func_801A4570_arg0));
        if (arg0->unkC < 30) {
            work->unk2C = 4096;
        } else {
            work->unk2C = 4096 - (arg0->unkC - 30) * 4096 / 80;
        }
        work->unk30 = arg0->unk20;
        work->unk34 = 900;
        work->unk38 = 11;
        work->unk3C = arg0->unk22;
        work->unk74 = arg0->unk10;
        D_800EF2D0[slot].flags |= BATTLE_SLOT_FLAG_UNK04;
        func_801A4570(work, &D_800EF2D0[slot]);
        func_800B36B8(sizeof(func_801A4570_arg0));
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 30) {
        arg0->unk10.vy += arg0->unk22;
    }
    arg0->unkC++;
    if (arg0->unkC > 110) {
        D_800EF2D0[slot].flags &= ~BATTLE_SLOT_FLAG_UNK04;
        return 2;
    }
    return 0;
}

static s32 func_801A5950(D_801DC058_Node *arg0) {
    SVECTOR rot;
    MATRIX mtx;
    VECTOR scale;
    BattleEffectPrim *prim;
    s32 head;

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
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801D9508;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 |
                  BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC == 0) {
        prim->depth = 2048;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    } else if (arg0->unkC >= 4) {
        prim->depth = (arg0->unkC - 4) * (4096 / 12);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = D_801DC06C;
    D_801DC06C = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 24;
    return (++arg0->unkC >= 16) * 2;
}

static s32 func_801A5B2C(D_801DC058_Node *arg0) {
    SVECTOR rot;
    MATRIX mtx;
    VECTOR scale;
    func_801A36C4_arg0 *work;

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
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    work = func_800B3698(sizeof(func_801A36C4_arg0));
    work->unk0 = D_801D9DB0;
    work->unk8.word = 0;
    work->unk20 = EFFECT_EMIT_SEMITRANS | EFFECT_EMIT_G_SEMITRANS | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    work->unk18.x = 0;
    work->unk18.y = 192;
    work->unk18.w = 128;
    work->unk18.h = 64;
    work->unk10 = arg0->unkC * 4;
    work->unk14 = 0;
    if (arg0->unkC < 16) {
        work->unkC = 4096 - arg0->unkC * 256;
        work->unk20 |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
    } else if (arg0->unkC >= 68) {
        work->unkC = (arg0->unkC - 68) * (4096 / 12);
        work->unk20 |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
    }
    D_801DC06C = (s32)func_801A36C4(work, D_800FA5E8->ot, 3, (func_801A36C4_prim *)D_801DC06C);
    func_800B36B8(sizeof(func_801A36C4_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk20 -= arg0->unk22;
    return (++arg0->unkC >= 80) * 2;
}

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A5D14);

static s32 func_801A62A0(D_801DC058_Node *arg0) {
    SVECTOR rot;
    MATRIX mtx;
    VECTOR scale;
    func_801A1DDC_arg0 *work;

    if (arg0->unkE > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unkE--;
    } else {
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
        CompMatrix(&D_800F02C8, &mtx, &mtx);
        SetRotMatrix(&mtx);
        SetTransMatrix(&mtx);
        work = func_800B3698(sizeof(func_801A1DDC_arg0));
        work->unk0.dispatch = D_801D9048;
        work->unk0.unk08.word = 0;
        work->unk0.flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 |
                           BATTLE_EFFECT_PRIM_FLAG_UNK20;
        work->unk58 = _get_mode(0, 1, getTPage(0, 1, 0, 0));
        work->unk5C = _get_mode(0, 1, getTPage(0, 1, 0, 0));
        if (arg0->unkC >= 8) {
            work->unk0.depth = (arg0->unkC - 8) * (4096 / 12);
            work->unk0.flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        }
        D_801DC06C = (s32)func_801A1DDC(work, D_800FA5E8->ot, 2, (func_801A36C4_prim *)D_801DC06C);
        func_800B36B8(sizeof(func_801A1DDC_arg0));
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unk20 += arg0->unk22;
        arg0->unk22 -= arg0->unk22 / 6;
        return (++arg0->unkC >= 20) * 2;
    }
    return 0;
}

static s32 func_801A6498(D_801DC058_Node *arg0) {
    SVECTOR rot;
    MATRIX mtx;
    VECTOR scale;
    BattleEffectPrim *prim;
    s32 head;

    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &mtx);
    mtx.t[0] = arg0->unk10.vx;
    mtx.t[1] = arg0->unk10.vy;
    mtx.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801D8798;
    prim->unk08.word = 0;
    prim->depth = 2048;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 |
                  BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    if (arg0->unkC < 16) {
        prim->depth = 4096 - arg0->unkC * 128;
    } else if (arg0->unkC >= 72) {
        prim->depth = (arg0->unkC - 72) * 128 + 2048;
    }
    head = D_801DC06C;
    D_801DC06C = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    return (++arg0->unkC >= 88) * 2;
}

static s32 func_801A6614(D_801DC058_Node *arg0) {
    s32 slot = arg0->unkE;
    s32 value;
    u32 *colour; // the compiled code only matches the original when the store goes through a pointer

    if (arg0->unkC < 4) {
        value = 4096 - arg0->unkC * 1024;
        gte_SetFarColor(D_800E3D10.r, D_800E3D10.g, D_800E3D10.b);
        gte_ldrgb(&D_801DB178[0]);
        gte_lddp(value);
        gte_dpcs();
        gte_strgb(&D_800EF2D0[slot].unk028);
    } else if (arg0->unkC >= 105) {
        value = (arg0->unkC - 105) * (4096 / 12);
        gte_SetFarColor(0, 0, 0);
        gte_ldrgb(&D_801DB178[arg0->unk1C]);
        gte_lddp(value);
        gte_dpcs();
        gte_strgb(&D_800EF2D0[slot].unk028);
    } else {
        value = (arg0->unkC - 4) % D_801DB178_COUNT;
        colour = &D_800EF2D0[slot].unk028.word;
        *colour = D_801DB178[value];
        arg0->unk1C = value;
    }
    D_800EF2D0[slot].flags |= BATTLE_SLOT_FLAG_UNK800;
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        if (arg0->unkC >= 117) {
            D_800EF2D0[slot].flags &= ~BATTLE_SLOT_FLAG_UNK800;
            return 2;
        }
    }
    return 0;
}

static s32 func_801A6830(D_801DC058_Node *arg0) {
    s32 slot = arg0->unkE;
    s32 value;
    u32 *colour; // the compiled code only matches the original when the store goes through a pointer

    if (arg0->unkC < 8) {
        value = 4096 - arg0->unkC * 512;
        gte_SetFarColor(0, 0, 0);
        gte_ldrgb(&D_801DB1A8[0]);
        gte_lddp(value);
        gte_dpcs();
        gte_strgb(&D_800EF2D0[slot].unk028);
    } else if (arg0->unkC >= 110) {
        value = (arg0->unkC - 110) * 512;
        gte_SetFarColor(D_800E3D10.r, D_800E3D10.g, D_800E3D10.b);
        gte_ldrgb(&D_801DB1A8[arg0->unk1C]);
        gte_lddp(value);
        gte_dpcs();
        gte_strgb(&D_800EF2D0[slot].unk028);
    } else {
        value = arg0->unkC % D_801DB1A8_COUNT;
        colour = &D_800EF2D0[slot].unk028.word;
        *colour = D_801DB1A8[value];
        arg0->unk1C = value;
    }
    D_800EF2D0[slot].flags |= BATTLE_SLOT_FLAG_UNK800;
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        if (arg0->unkC >= 118) {
            D_800EF2D0[slot].flags &= ~BATTLE_SLOT_FLAG_UNK800;
            return 2;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/ovl/effect_315/nonmatchings/effect_315", func_801A6A44);

static s32 func_801A73F4(D_801DB238_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801DC068, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

static s32 func_801A744C(D_801DB238_Node *arg0) {
    D_801DB238_Node *task;
    s32 count;

    D_801DC06C = (s32)((arg0->unkC & 1) ? D_801DC068 + 0xC000 : D_801DC068);
    count = func_800B2B68(&D_801DC058);
    if (count == 0) {
        task = func_800B2A84(&D_801DB238, func_801A73F4);
        task->unkC = 0;
        task->unkE = 0;
    }
    arg0->unkC++;
    return (count == 0) * 2;
}
