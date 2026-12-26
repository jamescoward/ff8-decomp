/**
 * @file effect_144.c
 * @brief Blizzard
 */
#include "common.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object16.h"
#include "effect/effect_144.h"
#include "effect/lib/emit_mode.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"

extern void *D_801CE000;

extern BattleSpriteAnim D_801CB1E4;

extern BattleSpriteAnim D_801CB2D8;

extern s32 D_801CBC3C[];

extern u8 *D_801CDFFC;

extern func_800B2A84_List D_801CDFEC;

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
} D_801CDFEC_Node;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
} D_801CCABC_Node;

#define D_801CCAAC_COUNT 1
#define D_801CCACC_COUNT 150

extern EffectAnimSet *D_801CCA9C;

extern s32 D_801CCAA0;

extern s32 D_801CCAA4;

extern D_801CCABC_Node D_801CCAAC[];

extern func_800B2A84_List D_801CCABC;

extern D_801CDFEC_Node D_801CCACC[];

extern u8 D_801A1FEC[];

extern u8 D_801A29C4[];

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
} D_801CE00C_Entry;

#define D_801CE00C_COUNT 80

extern s32 D_801CB484[];

extern s32 D_801CC174[];

extern u8 D_801CC92C[];

extern D_801CE00C_Entry D_801CE00C[][D_801CE00C_COUNT];

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ s32 *unk4;
    /** 0x08 */ CVECTOR unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ u8 pad14[0x18 - 0x14];
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s32 *unk1C;
    /** 0x20 */ s32 *unk20;
    /** 0x24 */ s32 *unk24;
    /** 0x28 */ D_801CE00C_Entry *unk28;
    /** 0x2C */ s32 unk2C;
    /** 0x30 */ u8 pad30[0x34 - 0x30];
    /** 0x34 */ s32 unk34;
    /** 0x38 */ s32 unk38;
    /** 0x3C */ SVECTOR unk3C[3];
    /** 0x54 */ u8 pad54[0x58 - 0x54];
    /** 0x58 */ SVECTOR unk58;
    /** 0x60 */ SVECTOR unk60;
    /** 0x68 */ MATRIX unk68;
    /** 0x88 */ MATRIX unk88;
    /** 0xA8 */ RECT unkA8;
    /** 0xB0 */ RECT unkB0;
    /** 0xB8 */ s32 unkB8[3];
    /** 0xC4 */ u8 padC4[0xCC - 0xC4];
    /** 0xCC */ s32 unkCC;
} func_801A0EDC_arg0;

#define FUNC_801A0EDC_ARG0_UNK18_FLAG_1 0x1
#define FUNC_801A0EDC_ARG0_UNK18_FLAG_2 0x2
#define FUNC_801A0EDC_ARG0_UNK18_FLAG_40 0x40
#define FUNC_801A0EDC_ARG0_UNK18_FLAG_80 0x80

typedef struct {
    /** 0x00 */ u8 pad0[0x4 - 0x0];
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u8 padA[0x14 - 0xA];
} func_801A0B40_Entry;

typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
} func_801A012C_tri; /* 0x14 */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s32 unk1C;
} func_801A012C_prim; /* 0x20 */

// The words hold u, v and a CLUT or texture page.
typedef union {
    s32 word;
    u8 byte[4];
} func_801A012C_uv;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ func_801A012C_uv unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ func_801A012C_uv unk18;
    /** 0x1C */ s32 unk1C;
    /** 0x20 */ func_801A012C_uv unk20;
    /** 0x24 */ u32 unk24;
} func_801A012C_layer; /* 0x28 */

static u8 *func_801A0A90(func_801A0EDC_arg0 *arg0, u32 *arg1, s32 arg2, u8 *arg3);

static void func_801A0B40(func_801A0EDC_arg0 *arg0, s32 *arg1);

static void func_801A0EDC(func_801A0EDC_arg0 *arg0);

static s32 func_801A0F20(D_801CDFEC_Node *arg0);

static s32 func_801A10C4(D_801CDFEC_Node *arg0);

static s32 func_801A11D0(D_801CDFEC_Node *arg0);

static s32 func_801A12BC(D_801CDFEC_Node *arg0);

static s32 func_801A1410(D_801CDFEC_Node *arg0);

static s32 func_801A1F80(D_801CCABC_Node *arg0);

static u8 *func_801A012C(func_801A0EDC_arg0 *arg0, u32 *arg1, s32 arg2, u8 *arg3);

static s32 func_801A1698(D_801CDFEC_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801CCABC_Node *root;
    D_801CDFEC_Node *task;

    D_801CDFFC = D_801A29C4;
    D_801CCA9C = arg0;
    D_801CCAA0 = arg0->anims->parts->half[0].unk0;
    D_801CCAA4 = arg0->slot;
    func_800B2A00(&D_801CCABC, D_801CCAAC, sizeof(D_801CCAAC[0]), D_801CCAAC_COUNT);
    root = func_800B2A84(&D_801CCABC, func_801A1F80);
    root->unkC = 0;
    func_800B2A00(&D_801CDFEC, D_801CCACC, sizeof(D_801CCACC[0]), D_801CCACC_COUNT);
    task = func_800B2A84(&D_801CDFEC, func_801A1698);
    task->unkC = 0;
    task->unkE = 0;
    task->unk20 = D_801CCA9C->anims->parts->half[0].unk0;
    if (!(D_801CCA9C->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801A1FEC);
        func_800BB084(D_801A29C4);
    }
    return &D_801CCABC;
}

static u8 *func_801A012C(func_801A0EDC_arg0 *arg0, u32 *arg1, s32 arg2, u8 *arg3) {
    s32 count;
    s32 i;
    s32 time;
    func_801A012C_tri *tri;
    D_801CE00C_Entry *entry;
    func_801A012C_prim *prim;
    s32 *verts;
    s32 height;
    func_801A012C_tri *layerTri;
    func_801A012C_layer *layer;
    s32 value; // the match needs one local for the speed, the shade and the depth

    prim = (func_801A012C_prim *)arg3;
    i = 0;
    entry = arg0->unk28;
    count = *arg0->unk20;
    arg0->unk20++;
    arg0->unk24++;
    tri = (func_801A012C_tri *)arg0->unk20;
    layerTri = (func_801A012C_tri *)arg0->unk24;
    time = arg0->unk10;
    verts = arg0->unk1C;
    height = arg0->unkB0.h;
    for (; i < count; i++, tri++, layerTri++, entry++) {
        if (time < entry->unk0.pad) {
            continue;
        }
        if (entry->unk8.pad < entry->unk10.pad) {
            arg0->unk58 = entry->unk0;
            arg0->unk3C[0] = *(SVECTOR *)&verts[tri->unk4];
            arg0->unk3C[0].vx -= arg0->unk58.vx;
            arg0->unk3C[0].vy -= arg0->unk58.vy;
            arg0->unk3C[0].vz -= arg0->unk58.vz;
            arg0->unk3C[1] = *(SVECTOR *)&verts[tri->unk6];
            arg0->unk3C[1].vx -= arg0->unk58.vx;
            arg0->unk3C[1].vy -= arg0->unk58.vy;
            arg0->unk3C[1].vz -= arg0->unk58.vz;
            arg0->unk3C[2] = *(SVECTOR *)&verts[tri->unk8];
            arg0->unk3C[2].vx -= arg0->unk58.vx;
            arg0->unk3C[2].vy -= arg0->unk58.vy;
            arg0->unk3C[2].vz -= arg0->unk58.vz;
            arg0->unk2C = rcos(entry->unk8.vy);
            arg0->unk34 = rsin(entry->unk8.vy);
            arg0->unk60.vx = ((entry->unk18.vx * arg0->unk2C) >> 12) + ((entry->unk18.vz * -arg0->unk34) >> 12);
            arg0->unk60.vz = ((entry->unk18.vx * arg0->unk34) >> 12) + ((entry->unk18.vz * arg0->unk2C) >> 12);
            value = entry->unk18.pad;
            arg0->unk88.t[0] = (value * arg0->unk60.vx) >> 12;
            arg0->unk88.t[1] = arg0->unk58.vy;
            arg0->unk88.t[2] = (value * arg0->unk60.vz) >> 12;
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                entry->unk8.vx -= entry->unk10.vx;
                entry->unk8.vy -= entry->unk10.vy;
                entry->unk8.vz -= entry->unk10.vz;
                entry->unk8.pad++;
                entry->unk18.pad -= entry->unk18.vy;
            }
            RotMatrix(&entry->unk8, &arg0->unk88);
            CompMatrix(&arg0->unk68, &arg0->unk88, &arg0->unk88);
            gte_SetRotMatrix(&arg0->unk88);
            gte_SetTransMatrix(&arg0->unk88);
            value = 128 / entry->unk10.pad * entry->unk8.pad;
            value = value | (value << 8) | (value << 16) | 0x26000000;
            prim->unk4 = value;
        } else {
            arg0->unk3C[0] = *(SVECTOR *)&verts[tri->unk4];
            arg0->unk3C[1] = *(SVECTOR *)&verts[tri->unk6];
            // The do/while (0) makes gcc count this use of verts as one loop deeper, so verts is given its
            // register first, as in the original.
            do {
                arg0->unk3C[2] = *(SVECTOR *)&verts[tri->unk8];
            } while (0);
            gte_SetRotMatrix(&arg0->unk68);
            gte_SetTransMatrix(&arg0->unk68);
            prim->unk4 = 0x24808080;
        }
        gte_ldv3(&arg0->unk3C[0], &arg0->unk3C[1], &arg0->unk3C[2]);
        gte_rtpt();
        setlen(prim, 7);
        if (arg0->unk18 & FUNC_801A0EDC_ARG0_UNK18_FLAG_1) {
            prim->unk4 |= 0x2000000;
        }
        prim->unkC = tri->unkC;
        prim->unk14 = tri->unk10;
        // Read through the word at unk8: the match needs it, or gcc bases the record pointer on unkA.
        prim->unk1C = *(u32 *)&tri->unk8 >> 16;
        gte_stflg(&arg0->unk38);
        if (arg0->unk38 & EFFECT_GTE_OUT_OF_RANGE) {
            continue;
        }
        gte_stsxy3(&prim->unk8, &prim->unk10, &prim->unk18);
        gte_avsz3();
        gte_stotz(&arg0->unk34);
        if (arg0->unk18 & FUNC_801A0EDC_ARG0_UNK18_FLAG_40) {
            gte_ldfcb(arg0->unk8.r, arg0->unk8.g, arg0->unk8.b);
            gte_ldrgb(&prim->unk4);
            gte_lddp(arg0->unkC);
            gte_dpcs();
            gte_strgb(&prim->unk4);
        }
        value = arg0->unk34 >> arg2;
        addPrim(&arg1[value], prim);
        if (entry->unk8.pad < entry->unk10.pad) {
            prim++;
            continue;
        }
        layer = (func_801A012C_layer *)(prim + 1);
        if (value > 0) {
            value--;
        }
        setlen(layer, 9);
        layer->unkC = prim->unk8;
        layer->unk14 = prim->unk10;
        layer->unk1C = prim->unk18;
        layer->unk8 = prim->unk4 | 0x2000000;
        layer->unk10.word = layerTri->unkC;
        layer->unk18.word = layerTri->unk10;
        layer->unk20.word = layerTri->unkA;
        if (arg0->unkCC != 0) {
            arg0->unkB8[0] = layer->unk10.byte[1] + arg0->unkCC;
            arg0->unkB8[1] = layer->unk18.byte[1] + arg0->unkCC;
            arg0->unkB8[2] = layer->unk20.byte[1] + arg0->unkCC;
            if (arg0->unkB8[0] >= 256 || arg0->unkB8[1] >= 256 || arg0->unkB8[2] >= 256) {
                arg0->unkB8[0] -= height;
                arg0->unkB8[1] -= height;
                arg0->unkB8[2] -= height;
            } else if (arg0->unkB8[0] < 0 || arg0->unkB8[1] < 0 || arg0->unkB8[2] < 0) {
                arg0->unkB8[0] += height;
                arg0->unkB8[1] += height;
                arg0->unkB8[2] += height;
            }
            layer->unk10.byte[1] = arg0->unkB8[0];
            layer->unk18.byte[1] = arg0->unkB8[1];
            layer->unk20.byte[1] = arg0->unkB8[2];
        }
        layer->unk4 = _get_tw(&arg0->unkB0);
        layer->unk24 = _get_tw(&arg0->unkA8);
        prim = (func_801A012C_prim *)(layer + 1);
        addPrim(&arg1[value], layer);
    }
    arg0->unk20 = (s32 *)tri;
    arg0->unk28 = entry;
    return (u8 *)prim;
}

static u8 *func_801A0A90(func_801A0EDC_arg0 *arg0, u32 *arg1, s32 arg2, u8 *arg3) {
    s32 *first;
    s32 *second;
    s32 *cursor;

    // advancing a copy of the pointer, instead of first + 2, is needed for the match
    cursor = arg0->unk0;
    first = cursor;
    cursor += 2;
    arg0->unk1C = cursor;
    arg0->unk20 = (s32 *)((u8 *)first + first[0]); // first[0] is an offset in bytes
    second = arg0->unk4;
    arg0->unk24 = (s32 *)((u8 *)second + second[0]); // second[0] is an offset in bytes
    arg0->unkA8.x = arg0->unkA8.y = 0;
    arg0->unkA8.w = arg0->unkA8.h = 0;
    arg0->unkB0.x = 0;
    arg0->unkB0.y = 128;
    arg0->unkB0.w = 128;
    arg0->unkB0.h = 128;
    arg0->unkCC %= 128;
    arg0->unk20 += 2;
    arg0->unk24 += 2;
    return func_801A012C(arg0, arg1, arg2, arg3);
}

static void func_801A0B40(func_801A0EDC_arg0 *arg0, s32 *arg1) {
    s32 count;
    s32 i;
    func_801A0B40_Entry *record;
    D_801CE00C_Entry *entry;
    SVECTOR *vertex;
    s32 *data;
    s32 x;
    s32 y;
    s32 z;
    s32 random;
    s32 frames;
    s32 length;
    s32 distance;

    data = arg0->unk20;
    count = data[0];
    arg0->unk20 = data + 1;
    record = (func_801A0B40_Entry *)(data + 1);
    entry = arg0->unk28;
    for (i = 0; i < count; i++, record++, entry++) {
        // unk4, unk6 and unk8 count words, not vertices
        vertex = (SVECTOR *)&arg1[record->unk4];
        x = vertex->vx;
        y = vertex->vy;
        z = vertex->vz;
        vertex = (SVECTOR *)&arg1[record->unk6];
        x += vertex->vx;
        y += vertex->vy;
        z += vertex->vz;
        vertex = (SVECTOR *)&arg1[record->unk8];
        x += vertex->vx;
        y += vertex->vy;
        z += vertex->vz;
        random = rand();
        frames = 8 - (y + 2288) * 8 / 3958;
        frames += random % 3;
        x /= 3;
        entry->unk0.vx = x;
        entry->unk0.vy = y / 3;
        z /= 3;
        entry->unk0.vz = z;
        entry->unk0.pad = frames;
        entry->unk10.vx = (random & 7) << 5;
        entry->unk8.vy = random % 1000 + 1000;
        entry->unk10.vz = ((random >> 3) & 7) << 4;
        entry->unk8.pad = 0;
        if (random & 0x800) {
            entry->unk10.vx = -entry->unk10.vx;
        }
        if (random & 0x4080) {
            entry->unk10.vz = -entry->unk10.vz;
        }
        frames = random % 8 + 12;
        entry->unk10.pad = frames;
        entry->unk8.vx = entry->unk10.vx * frames;
        entry->unk8.vz = entry->unk10.vz * frames;
        entry->unk10.vy = entry->unk8.vy / frames;
        entry->unk18.vx = x;
        entry->unk18.vy = 0;
        entry->unk18.vz = z;
        length = SquareRoot0(VectorNormalSS(&entry->unk18, &entry->unk18));
        distance = random % 5000 + 3500;
        entry->unk18.pad = length + distance;
        entry->unk18.vy = distance / frames;
    }
    arg0->unk20 = (s32 *)record;
    arg0->unk28 = entry;
}

static void func_801A0EDC(func_801A0EDC_arg0 *arg0) {
    s32 *data;
    s32 *cursor;

    // advancing a copy of the pointer, instead of data + 2, is needed for the match
    cursor = arg0->unk0;
    data = cursor;
    cursor += 2;
    arg0->unk1C = cursor;
    arg0->unk20 = (s32 *)((u8 *)data + data[0]) + 2; // data[0] is an offset in bytes
    func_801A0B40(arg0, arg0->unk1C);
}

static s32 func_801A0F20(D_801CDFEC_Node *arg0) {
    SVECTOR angle;
    MATRIX mtx;
    VECTOR scale;
    BattleEffectPrim *prim;

    angle.vz = angle.vy = angle.vx = 0;
    RotMatrix(&angle, &mtx);
    mtx.t[0] = arg0->unk10.vx;
    mtx.t[1] = arg0->unk10.vy;
    mtx.t[2] = arg0->unk10.vz;
    scale.vx = scale.vz = arg0->unk1C;
    scale.vy = ONE;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801CBC3C;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02;
    if (arg0->unkC >= 8) {
        prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
        prim->depth = (arg0->unkC - 8) * (ONE / 6);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    // func_800CBC68 takes and returns the primitive pointer as an s32.
    D_801CE000 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801CE000);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E >> 3;
    arg0->unkC++;
    return (arg0->unkC > 13) * 2;
}

static s32 func_801A10C4(D_801CDFEC_Node *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unk10, arg0->unk20, -(arg0->unk20 >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801CE000; // going through a pointer is needed for the match
    prim->anim = &D_801CB2D8;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk10.vx += arg0->unk18;
    arg0->unk10.vz += arg0->unk1C;
    arg0->unk18 -= arg0->unk18 >> 4;
    arg0->unk1C -= arg0->unk1C >> 4;
    arg0->unkC++;
    return (arg0->unkC > 15) * 2;
}

static s32 func_801A11D0(D_801CDFEC_Node *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unk10, arg0->unk1C, -(arg0->unk1C >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801CE000; // going through a pointer is needed for the match
    prim->anim = &D_801CB2D8;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk10.vy += arg0->unk10.pad;
    arg0->unk10.pad += arg0->unk10.pad >> 6;
    arg0->unkC++;
    return (arg0->unkC > 15) * 2;
}

static s32 func_801A12BC(D_801CDFEC_Node *arg0) {
    BattleSpritePrim *prim;
    void **head;

    if (arg0->unkE > 0) {
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            arg0->unkE--;
        }
        return 0;
    }
    func_800C96E4(&arg0->unk10, arg0->unk1C, -(arg0->unk1C >> 5));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801CB1E4;
    prim->frame = (arg0->unkC > 4) ? 4 : arg0->unkC;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    if (arg0->unkC > 3) {
        prim->colour.r = prim->colour.g = prim->colour.b = 128 - (arg0->unkC - 4) * 32;
        prim->flags |= BATTLE_SPRITE_FLAG_COLOUR;
    }
    head = &D_801CE000; // going through a pointer is needed for the match
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        return (arg0->unkC > 7) * 2;
    }
    return 0;
}

static s32 func_801A1410(D_801CDFEC_Node *arg0) {
    SVECTOR angle;
    MATRIX mtx;
    VECTOR scale;
    func_801A0EDC_arg0 *work;

    angle.vx = 0;
    angle.vy = arg0->unk18;
    angle.vz = 0;
    RotMatrix(&angle, &mtx);
    mtx.t[0] = arg0->unk10.vx;
    mtx.t[1] = arg0->unk10.vy;
    mtx.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&mtx, &scale);
    work = func_800B3698(sizeof(func_801A0EDC_arg0));
    work->unk0 = D_801CB484;
    work->unk4 = D_801CC174;
    work->unk10 = arg0->unkC;
    work->unk18 = 0;
    work->unk28 = D_801CE00C[arg0->unkE];
    CompMatrix(&D_800F02C8, &mtx, &work->unk68);
    work->unkCC = arg0->unkC * 8;
    if (arg0->unkC >= 40) {
        work->unk8.r = work->unk8.g = work->unk8.b = 0;
        work->unkC = (arg0->unkC - 40) * (ONE / 8);
        work->unk18 |= FUNC_801A0EDC_ARG0_UNK18_FLAG_1 | FUNC_801A0EDC_ARG0_UNK18_FLAG_2 |
                       FUNC_801A0EDC_ARG0_UNK18_FLAG_40 | FUNC_801A0EDC_ARG0_UNK18_FLAG_80;
    }
    D_801CE000 = func_801A0A90(work, D_800FA5E8->ot, 2, D_801CE000);
    func_800B36B8(sizeof(func_801A0EDC_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 28) {
        arg0->unk18 += arg0->unk1A;
        arg0->unk1A -= arg0->unk1A / 10;
    } else if (arg0->unkC >= 28 && arg0->unkC < 33) {
        arg0->unk10.vy -= arg0->unk20;
        arg0->unk20 -= arg0->unk20 / 10;
    } else if (arg0->unkC >= 35 && arg0->unkC < 37) {
        arg0->unk10.vy -= arg0->unk10.pad;
    }
    if (arg0->unkC == 37) {
        D_800F02C0.unk2 += 32;
    }
    arg0->unkC++;
    return (arg0->unkC > 47) * 2;
}

static s32 func_801A1698(D_801CDFEC_Node *arg0) {
    VECTOR dir;
    SVECTOR pan;
    func_801A0EDC_arg0 *work;
    D_801CDFEC_Node *task;
    D_801CDFEC_Node *next;
    s32 count;
    s32 i;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_800B3960(&D_800EF2D0[arg0->unk20], 0xF0, 0x1000, &arg0->unk10);
        arg0->unk10.pad = D_800EF2D0[arg0->unk20].unk024;
        work = func_800B3698(sizeof(func_801A0EDC_arg0));
        work->unk0 = D_801CB484;
        work->unk18 = 0;
        work->unk28 = D_801CE00C[arg0->unkE];
        func_801A0EDC(work);
        func_800B36B8(sizeof(func_801A0EDC_arg0));
    }
    if (arg0->unkC == 1) {
        task = func_800B2A84(&D_801CDFEC, func_801A1410);
        task->unkC = 0;
        task->unkE = arg0->unkE;
        task->unk10 = arg0->unk10;
        task->unk10.vy -= 900;
        task->unk18 = rand() % 4096;
        task->unk1A = rand() % 300 + 600;
        task->unk1C = 1462;
        task->unk20 = 80;
        task->unk10.pad = task->unk10.vy - arg0->unk10.pad - 400;
        task->unk10.pad = (s16)(task->unk10.pad + ((task->unk1C * 835) >> 11)) / 2;
    }
    if (arg0->unkC >= 2 && arg0->unkC < 28 && (arg0->unkC & 1)) {
        for (i = 0; i < 1; i++) {
            task = func_800B2A84(&D_801CDFEC, func_801A12BC);
            task->unkC = 0;
            task->unkE = rand() % 4;
            task->unk10 = arg0->unk10;
            task->unk10.vy -= 1000;
            task->unk10.vx += rand() % 1000 - 500;
            task->unk10.vy += rand() % 1000 - 500;
            task->unk10.vz += rand() % 1000 - 500;
            task->unk1C = rand() % 1024 + 1024;
        }
    }
    if (arg0->unkC >= 18 && arg0->unkC < 33) {
        count = arg0->unkC / 16 + 1;
        for (i = 0; i < count; i++) {
            task = func_800B2A84(&D_801CDFEC, func_801A11D0);
            task->unkC = 0;
            task->unk10 = arg0->unk10;
            task->unk10.vy -= 600;
            task->unk10.vx += rand() % 1000 - 500;
            task->unk10.vy += rand() % 1000 - 500;
            task->unk10.vz += rand() % 1000 - 500;
            task->unk10.pad = rand() % 30 + 25;
            task->unk1C = rand() % 2304 + 1536;
        }
    }
    if (arg0->unkC >= 37 && arg0->unkC < 40) {
        for (i = 0; i < 20; i++) {
            task = func_800B2A84(&D_801CDFEC, func_801A10C4);
            task->unkC = 0;
            task->unk10.vx = arg0->unk10.vx;
            task->unk10.vy = arg0->unk10.pad;
            task->unk10.vz = arg0->unk10.vz;
            dir.vx = rand() % 4096 - 2048;
            dir.vy = 0;
            dir.vz = rand() % 4096 - 2048;
            VectorNormal(&dir, &dir);
            count = rand() % 350 + 400;
            task->unk10.vx += (count * dir.vx) >> 12;
            task->unk10.vz += (count * dir.vz) >> 12;
            count = rand() % 40 + 30;
            task->unk18 = (count * dir.vx) >> 12;
            task->unk1C = (count * dir.vz) >> 12;
            task->unk20 = rand() % 1536 + 2304;
        }
    }
    if (arg0->unkC == 37) {
        task = func_800B2A84(&D_801CDFEC, func_801A0F20);
        task->unkC = 0;
        task->unk10.vx = arg0->unk10.vx;
        task->unk10.vy = arg0->unk10.pad;
        task->unk10.vz = arg0->unk10.vz;
        task->unk1E = task->unk1C = 637;
    }
    if (arg0->unkC == 37) {
        func_800BFE1C(D_801CCA9C->anims[arg0->unkE].parts);
    }
    if (arg0->unkC == 28) {
        count = arg0->unkE + 1;
        if (count <= D_801CCA9C->anims->unk011) {
            next = func_800B2A84(&D_801CDFEC, func_801A1698);
            next->unkC = 0;
            next->unkE = count;
            next->unk20 = D_801CCA9C->anims[count].parts->half[0].unk0;
        }
    }
    if (arg0->unkC == 1) {
        func_800C6DEC(&D_800EF2D0[arg0->unk20], &pan);
        func_800C4784(D_801CC92C, 256, &pan);
    }
    arg0->unkC++;
    return (arg0->unkC > 44) * 2;
}

static s32 func_801A1F80(D_801CCABC_Node *arg0) {
    s32 done;

    D_801CE000 = (arg0->unkC & 1) ? D_801CDFFC + 0xC000 : D_801CDFFC;
    done = (func_800B2B68(&D_801CDFEC) == 0) * 2;
    arg0->unkC++;
    return done;
}
