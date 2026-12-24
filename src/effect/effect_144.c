/**
 * @file effect_144.c
 * @brief Blizzard
 */
#include "common.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "battle/bc_object16.h"
#include "effect/effect_144.h"
#include "effect/lib/emit_mode.h"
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
    /** 0x2C */ u8 pad2C[0x68 - 0x2C];
    /** 0x68 */ MATRIX unk68;
    /** 0x88 */ u8 pad88[0xA8 - 0x88];
    /** 0xA8 */ RECT unkA8;
    /** 0xB0 */ RECT unkB0;
    /** 0xB8 */ u8 padB8[0xCC - 0xB8];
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

static u8 *func_801A0A90(func_801A0EDC_arg0 *arg0, u32 *arg1, s32 arg2, u8 *arg3);

static void func_801A0B40(func_801A0EDC_arg0 *arg0, s32 *arg1);

static void func_801A0EDC(func_801A0EDC_arg0 *arg0);

static s32 func_801A0F20(D_801CDFEC_Node *arg0);

static s32 func_801A10C4(D_801CDFEC_Node *arg0);

static s32 func_801A11D0(D_801CDFEC_Node *arg0);

static s32 func_801A12BC(D_801CDFEC_Node *arg0);

static s32 func_801A1410(D_801CDFEC_Node *arg0);

static s32 func_801A1F80(D_801CCABC_Node *arg0);

u8 *func_801A012C(func_801A0EDC_arg0 *arg0, u32 *arg1, s32 arg2, u8 *arg3);

s32 func_801A1698(D_801CDFEC_Node *arg0);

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

INCLUDE_ASM("asm/ovl/effect_144/nonmatchings/effect_144", func_801A012C);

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

INCLUDE_ASM("asm/ovl/effect_144/nonmatchings/effect_144", func_801A1698);

static s32 func_801A1F80(D_801CCABC_Node *arg0) {
    s32 done;

    D_801CE000 = (arg0->unkC & 1) ? D_801CDFFC + 0xC000 : D_801CDFFC;
    done = (func_800B2B68(&D_801CDFEC) == 0) * 2;
    arg0->unkC++;
    return done;
}
