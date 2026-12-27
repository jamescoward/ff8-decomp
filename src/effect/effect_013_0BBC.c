/**
 * @file effect_013_0BBC.c
 * @brief Dark Mist/Poison Mist
 */
#include "common.h"
#include "psxsdk/libgpu.h"
#include "effect/effect_013_0BBC.h"
#include "effect/lib/common.h"

extern MATRIX D_801DE880[];

static void func_801A0DAC(s32 *arg0);
static void func_801A0D00(EffectSkeletonRef *ref, EffectPose *pose);
static void func_801A1194(EffectRender *arg0, SVECTOR *arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7);

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_0BBC", func_801A0BBC);

static void func_801A0D00(EffectSkeletonRef *ref, EffectPose *pose) {
    MATRIX *offset = D_801DE880;
    EffectSkeleton *skeleton = ref->mesh->skeleton;
    EffectJoint *joint = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        CompMatrix(&pose->world, &joint->mtx, offset);
        CompMatrix(&pose->view, &joint->mtx, &joint->mtx);
        joint++;
        offset++;
    }
}

static void func_801A0DAC(s32 *arg0) {
    s32 *base;
    s32 count;
    s32 i;

    base = arg0;
    count = *arg0;
    // indexing arg0 instead of advancing it does not match
    for (i = 0; i < count; i++) {
        arg0++;
        // the entries are 32-bit and have the table's own address subtracted from them
        *arg0 -= (s32)base;
    }
}

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_0BBC", func_801A0DEC);

void func_801A10D8(EffectRender *arg0, s32 *arg1, EffectRenderPart *arg2, EffectMeshVertex *arg3, BattleEffectSlot *arg4, s32 arg5) {
    arg0->unk00C = &D_800FA5F0;
    arg0->unk000 = arg1;
    arg0->part = arg2;
    arg0->unk010 = &g_effectPrimCursor;
    arg0->unk0B4.vx = 0;
    arg0->unk0B4.vy = 0;
    arg0->unk0B4.vz = 0;
    arg0->r = 0x80;
    arg0->g = 0x80;
    arg0->b = 0x80;
    arg0->scale = 0x2000;
    arg0->unk0D2 = 1;
    arg0->unk0CE = 0;
    arg0->unk0F2 = 0;
    arg0->unk0A4.vx = 0;
    arg0->unk0A4.vy = 0;
    arg0->unk0A4.vz = 0;
    arg0->unk0AC.vx = 0;
    arg0->unk0AC.vy = 0;
    arg0->unk0AC.vz = 0;
    arg0->unk0BC.vx = 0;
    arg0->unk0BC.vy = 0;
    arg0->unk0BC.vz = 0;
    arg0->slot = arg4;
    arg0->unk0DA = arg5;
    arg2->unk018 = 0x140;
    arg2->unk004 = arg3;
    arg2->unk014 = 0;
    arg2->unk016 = 0;
    arg2->unk01A = 0;
    arg2->r = 0x80;
    arg2->g = 0x80;
    arg2->b = 0x80;
    arg2->unk020 = -1;
    arg2->unk024 = 0;
}

static void func_801A1194(EffectRender *arg0, SVECTOR *arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7) {
    POLY_FT3 poly;

    arg0->unk0DC = arg1->vx;
    arg0->unk0DE = arg1->vy;
    arg0->unk0E0 = arg1->vz;
    setPolyFT3(&poly);
    setSemiTrans(&poly, 1);
    setShadeTex(&poly, 1);
    poly.tpage = getTPage(1, 1, arg2, arg3);
    poly.clut = getClut(arg4, arg5);
    arg0->tpage = poly.tpage;
    arg0->clut = poly.clut;
    arg0->unk0E4 = arg6;
    arg0->unk0E6 = arg7;
    // The u coordinate within the page, doubled for the 8bpp texture.
    arg0->unk0E8 = (arg2 - (arg2 & ~0x3F)) * 2;
    arg0->unk0EA = arg3 & 0xFF;
}

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_0BBC", func_801A125C);

INCLUDE_ASM("asm/ovl/effect_013/nonmatchings/effect_013_0BBC", func_801A19D0);
