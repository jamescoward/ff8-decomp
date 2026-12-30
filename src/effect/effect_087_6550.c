/**
 * @file effect_087_6550.c
 * @brief Angelo Strike
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "character.h"
#include "effect/lib/common.h"
#include "battle/bc_object11.h"
#include "psxsdk/libgpu.h"
#include "battle/bc_object14.h"
#include "effect/lib/rotz.h"
#include "effect/effect_087_6550.h"

extern SVECTOR D_801E31C0;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ s32 unk30;
} func_801A6550_scratch;

void MatrixNormal(MATRIX *m, MATRIX *n); // psxsdk/libgte.h has no prototype for it

// D_800EF738's second entry has other fields than a tint: a mesh, its attachment and a colour.
typedef struct {
    /** 0x00 */ union {
        u32 word;
        u16 half[2];
    } unk0;
    /** 0x04 */ EffectMesh unk4;
    /** 0x14 */ struct EffectAttachment unk14;
    /** 0x28 */ s32 unk28;
} func_801A6868_entry; /* 0x2C */

#define FUNC_801A6868_ENTRY_UNK0_FLAG_100 0x100

s32 func_801A6550(BattleEffectSlot *arg0, s32 arg1, s32 arg2, MATRIX *arg3) {
    SVECTOR pos;
    EffectSkeleton *skeleton;
    EffectJoint *joint;
    func_801A6550_scratch *scratch;

    if (!(arg0->flags & BATTLE_SLOT_FLAG_UNK02)) {

        pos.vx = arg0->pos.vx;
        pos.vy = arg0->pos.vy;
        pos.vz = arg0->pos.vz;
        return -1;
    }
    scratch = func_800B3698(sizeof(func_801A6550_scratch));
    skeleton = arg0->unk060.mesh->skeleton;
    joint = skeleton->joints;
    if (arg1 >= EFFECT_SKELETON_UNK_F0) {
        arg1 = skeleton->unk004[arg1 - EFFECT_SKELETON_UNK_F0];
        if (arg1 & EFFECT_SKELETON_FLAG_80) {
            arg2 = ONE;
            arg1 &= ~EFFECT_SKELETON_FLAG_80;
        }
    }
    joint += arg1;
    if (joint->unk000 >= 0) {
        D_801E31C0.vz = (joint->unk002 * arg2) >> 12;
    } else {
        D_801E31C0.vz = 0;
    }
    CompMatrix(&arg0->mtx, &joint->mtx, &scratch->unk0);
    SetRotMatrix(&scratch->unk0);
    SetTransMatrix(&scratch->unk0);
    RotTrans(&D_801E31C0, &scratch->unk20, &scratch->unk30);
    pos.vx = scratch->unk20.vx;
    pos.vy = scratch->unk20.vy;
    pos.vz = scratch->unk20.vz;
    MatrixNormal(&scratch->unk0, arg3);
    arg3->t[0] = pos.vx;
    arg3->t[1] = pos.vy;
    arg3->t[2] = pos.vz;
    func_800B36B8(sizeof(func_801A6550_scratch));
    return 0;
}

void func_801A66E4(void) {
    BattleEffectSlot *base;
    BattleEffectSlot *slot;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        // Same as slot = &D_800EF2D0[i], but the match needs it split into these three steps.
        base = D_800EF2D0;
        slot = base;
        slot += i;
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            g_effectPrimCursor = (void *)func_800BC060(slot, D_800FA5E8->ot, 4, (s32)g_effectPrimCursor);
        }
    }
}

void func_801A6770(s32 *arg0, func_801A6770_arg1 *arg1) {
    SVECTOR *vertex;
    s32 count;
    s16 x;
    s16 y;
    s16 z;
    s32 total;

    arg0++;
    total = *arg0;
    arg0 += 2;
    vertex = (SVECTOR *)arg0;
    count = total - 1; // the match needs the count to go down
    arg1->unk0 = arg1->unk6 = vertex->vx;
    arg1->unk2 = arg1->unk8 = vertex->vy;
    arg1->unk4 = arg1->unkA = vertex->vz;
    do {
        vertex++;
        x = vertex->vx;
        if (arg1->unk0 > x) {
            arg1->unk0 = x;
        } else if (arg1->unk6 < x) {
            arg1->unk6 = x;
        }
        y = vertex->vy;
        if (arg1->unk2 > y) {
            arg1->unk2 = y;
        } else if (arg1->unk8 < y) {
            arg1->unk8 = y;
        }
        z = vertex->vz;
        if (arg1->unk4 > z) {
            arg1->unk4 = z;
        } else if (arg1->unkA < z) {
            arg1->unkA = z;
        }
        count--;
    } while (count != 0);
}

#ifdef NON_MATCHING
void func_801A6868(SVECTOR *arg0, func_801A6770_arg1 *arg1) {
    u16 offset[2];
    MATRIX mtx;
    MATRIX unused; // never used, but the frame only has the original's size with it
    VECTOR scale;
    RECT rect;
    s32 offsetX;
    s32 offsetY;
    s32 size = 64;
    s32 minX = -arg1->unk0;
    s32 maxX = arg1->unk6;
    s32 width = minX + maxX;
    s32 columns = width / size;
    s32 rest = columns % size;
    s32 minZ = -arg1->unk4;
    s32 maxZ = arg1->unkA;
    s32 depth = minZ + maxZ;
    s32 rows;
    s32 x;
    s32 scaleX;
    s32 scaleZ;
    func_800BB1B4_arg1 *scratch;
    func_801A6868_entry *entries;
    struct EffectAttachment *attachment;
    DR_ENV *env;
    DR_MODE *mode;
    DR_AREA *area;
    DR_OFFSET *drawOffset;
    POLY_F4 *poly;

    rect.x = 768;
    rect.y = 384;
    rect.w = rect.h = size;
    rows = depth / size;
    if (rest) {
        columns++;
    }
    if (rows % size) {
        rows++;
    }
    minX -= maxX;
    minX /= 2;
    minX /= columns;
    minZ -= maxZ;
    minZ /= 2;
    minZ /= rows;
    effectMatrixIdentity(&mtx);
    effectMatrixRotX(&mtx, 1024);
    x = arg0->vx / columns;
    scaleX = (width << 12) / rect.w;
    scaleZ = (depth << 12) / rect.h;
    scaleX = 0x1000000 / scaleX;
    scaleZ = 0x1000000 / scaleZ;
    minX -= x;
    mtx.t[0] = minX;
    mtx.t[1] = arg0->vz / rows - minZ;
    mtx.t[2] = D_800FA500;
    scale.vx = scaleX;
    scale.vy = 0;
    scale.vz = scaleZ;
    ScaleMatrix(&mtx, &scale);
    env = (DR_ENV *)D_800FA5F0;
    D_800FA5F0 = (s32)(env + 1);
    SetDrawEnv(env, &D_800FA508[D_800E3F78 ^ 1]);
    AddPrim(D_800FA5E8->ot, env);
    ReadGeomOffset(&offsetX, &offsetY);
    SetGeomOffset(rect.w / 2, rect.h / 2);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    entries = (func_801A6868_entry *)D_800EF738;
    if (entries[1].unk0.word & FUNC_801A6868_ENTRY_UNK0_FLAG_100) {
        scratch = func_800B3698(sizeof(func_800BB1B4_arg1));
        attachment = &entries[1].unk14;
        scratch->unk14 = 0;
        scratch->unk16 = 0;
        scratch->unk18 = 320;
        scratch->unk1A = 216;
        scratch->unk1C.word = entries[1].unk28;
        scratch->unk24 = entries[1].unk0.half[1];
        scratch->unk20 = -1;
        scratch->unk04 = (func_800BB368_out *)D_800F085C;
        scratch->unk10 = D_800FA4FC;
        func_800BC420(attachment);
        func_800BD1B4(attachment, &mtx);
        D_800FA5F0 = func_800BB1B4(&entries[1].unk4, scratch, D_800FA5E8->ot, 16, D_800FA5F0);
        func_800B36B8(sizeof(func_800BB1B4_arg1));
    }
    SetGeomOffset(offsetX, offsetY);
    poly = (POLY_F4 *)D_800FA5F0;
    D_800FA5F0 = (s32)(poly + 1);
    setPolyF4(poly);
    setcode(poly, 0x2A);
    poly->r0 = poly->g0 = poly->b0 = 0;
    poly->x0 = poly->x2 = 0;
    poly->x1 = poly->x3 = 63;
    poly->y0 = poly->y1 = 0;
    poly->y2 = poly->y3 = 63;
    AddPrim(D_800FA5E8->ot, poly);
    mode = (DR_MODE *)D_800FA5F0;
    D_800FA5F0 = (s32)(mode + 1);
    SetDrawMode(mode, 0, 0, GetTPage(0, 1, 0, 0), NULL);
    AddPrim(D_800FA5E8->ot, mode);
    poly = (POLY_F4 *)D_800FA5F0;
    D_800FA5F0 = (s32)(poly + 1);
    setPolyF4(poly);
    poly->r0 = poly->g0 = poly->b0 = 0;
    poly->x0 = poly->x2 = 0;
    poly->x1 = poly->x3 = 63;
    poly->y0 = poly->y1 = 0;
    poly->y2 = poly->y3 = 63;
    AddPrim(D_800FA5E8->ot, poly);
    area = (DR_AREA *)D_800FA5F0;
    D_800FA5F0 = (s32)(area + 1);
    SetDrawArea(area, &rect);
    AddPrim(D_800FA5E8->ot, area);
    drawOffset = (DR_OFFSET *)D_800FA5F0;
    D_800FA5F0 = (s32)(drawOffset + 1);
    offset[1] = rect.y;
    offset[0] = rect.x;
    SetDrawOffset(drawOffset, offset);
    AddPrim(D_800FA5E8->ot, drawOffset);
}
#else
INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_6550", func_801A6868);
#endif
