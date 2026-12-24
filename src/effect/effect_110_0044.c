/**
 * @file effect_110_0044.c
 * @brief Biggs + Wedge 1st Death
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_110_0044.h"

extern void *D_801CE434;

extern BattleSpriteAnim D_801A5034;

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ CVECTOR unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u8 padE[0x2];
    /** 0x10 */ RECT unk10;
    /** 0x18 */ RECT unk18;
    /** 0x20 */ s32 *unk20;
    /** 0x24 */ s32 *unk24;
    /** 0x28 */ u8 pad28[0x8];
    /** 0x30 */ s32 unk30;
    /** 0x34 */ s32 unk34;
    /** 0x38 */ u8 pad38[0x5C - 0x38];
} func_801A0B44_arg0;

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[2];
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
} func_801A1334_arg0;

typedef struct {
    /** 0x00 */ u8 pad0[0x20];
    /** 0x20 */ u32 unk20;
    /** 0x24 */ u8 pad24[0x38 - 0x24];
} func_801A0EDC_scratch;

static void func_801A0044(s16 arg0, MATRIX *arg1);
static void func_801A00B8(s16 arg0, MATRIX *arg1);
void *func_801A012C(func_801A0B44_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
void *func_801A0604(func_801A0B44_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
static void *func_801A0B44(func_801A0B44_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
static s32 func_801A0E44(EffectMesh *arg0, u32 *arg1);
static s32 func_801A0EDC(BattleEffectSlot *arg0);

static void func_801A0044(s16 arg0, MATRIX *arg1) {
    s16 sin;
    s16 cos;

    sin = rsin(arg0);
    cos = rcos(arg0);
    arg1->m[0][0] = cos;
    arg1->m[0][1] = 0;
    arg1->m[0][2] = sin;
    arg1->m[1][0] = 0;
    arg1->m[1][1] = ONE;
    arg1->m[1][2] = 0;
    arg1->m[2][0] = -sin;
    arg1->m[2][1] = 0;
    arg1->m[2][2] = cos;
}

static void func_801A00B8(s16 arg0, MATRIX *arg1) {
    s16 sin;
    s16 cos;

    sin = rsin(arg0);
    cos = rcos(arg0);
    arg1->m[0][0] = cos;
    arg1->m[0][1] = -sin;
    arg1->m[0][2] = 0;
    arg1->m[1][0] = sin;
    arg1->m[1][1] = cos;
    arg1->m[1][2] = 0;
    arg1->m[2][0] = 0;
    arg1->m[2][1] = 0;
    arg1->m[2][2] = ONE;
}

INCLUDE_ASM("asm/ovl/effect_110/nonmatchings/effect_110_0044", func_801A012C);

INCLUDE_ASM("asm/ovl/effect_110/nonmatchings/effect_110_0044", func_801A0604);

static void *func_801A0B44(func_801A0B44_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    s32 *words = arg0->unk0; // the match needs this second pointer into the file
    s32 *file = words;

    words += 2;
    arg0->unk20 = words;
    file = (s32 *)((u8 *)file + file[0]); // the first word is an offset in bytes
    arg0->unk24 = file + 3;
    arg3 = func_801A012C(arg0, arg1, arg2, arg3);
    arg0->unk24 += 3;
    return func_801A0604(arg0, arg1, arg2, arg3);
}

INCLUDE_ASM("asm/ovl/effect_110/nonmatchings/effect_110_0044", func_801A0BCC);

INCLUDE_ASM("asm/ovl/effect_110/nonmatchings/effect_110_0044", func_801A0D44);

static s32 func_801A0E44(EffectMesh *arg0, u32 *arg1) {
    s32 total = 0;
    u32 *list;
    s16 *data;
    s32 count;
    s32 groups;
    s32 size;
    s32 i;
    s32 j;

    list = arg0->parts;
    count = *list++;
    for (i = 0; i < count; i++) {
        data = (s16 *)((u8 *)arg0->parts + *list++);
        if (*arg1 & (1 << i)) {
            groups = *data++;
            for (j = 0; j < groups; j++) {
                data++;
                size = *data++;
                data += size * 3;
                total += size;
            }
        }
    }
    return total;
}

static s32 func_801A0EDC(BattleEffectSlot *arg0) {
    func_801A0EDC_scratch *scratch;
    struct EffectAttachment *attachment;
    s32 count;

    scratch = func_800B3698(sizeof(func_801A0EDC_scratch));
    scratch->unk20 = arg0->unk07C;
    count = func_801A0E44(arg0->unk060.mesh, &scratch->unk20);
    attachment = arg0->unk078;
    if (attachment != NULL) {
        scratch->unk20 = 0xFFFFFFFF;
        count += func_801A0E44(attachment->mesh, &scratch->unk20);
    }
    func_800B36B8(sizeof(func_801A0EDC_scratch));
    return count;
}

INCLUDE_ASM("asm/ovl/effect_110/nonmatchings/effect_110_0044", func_801A0F68);

INCLUDE_ASM("asm/ovl/effect_110/nonmatchings/effect_110_0044", func_801A1148);

s32 func_801A1334(func_801A1334_arg0 *arg0) {
    void **head;
    BattleSpritePrim *prim;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    head = &D_801CE434;
    prim->anim = &D_801A5034;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk10.vx += arg0->unk18.vx;
    arg0->unk10.vy += arg0->unk18.vy;
    arg0->unk10.vz += arg0->unk18.vz;
    arg0->unkC++;
    return arg0->unkC > 12 ? 2 : 0;
}

INCLUDE_ASM("asm/ovl/effect_110/nonmatchings/effect_110_0044", func_801A1418);

INCLUDE_ASM("asm/ovl/effect_110/nonmatchings/effect_110_0044", func_801A14FC);

INCLUDE_ASM("asm/ovl/effect_110/nonmatchings/effect_110_0044", func_801A1818);

INCLUDE_ASM("asm/ovl/effect_110/nonmatchings/effect_110_0044", func_801A18CC);

INCLUDE_ASM("asm/ovl/effect_110/nonmatchings/effect_110_0044", func_801A2128);

INCLUDE_ASM("asm/ovl/effect_110/nonmatchings/effect_110_0044", func_801A24BC);
