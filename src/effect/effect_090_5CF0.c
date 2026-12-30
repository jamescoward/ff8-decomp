/**
 * @file effect_090_5CF0.c
 * @brief Tonberry Summon (Chef's Knife)
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object14.h"
#include "effect.h"
#include "effect/lib/common.h"
#include "effect/effect_090_5CF0.h"

extern SVECTOR D_8019E1D4;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ s32 unk30;
} func_80195CF0_scratch;

void MatrixNormal(MATRIX *m, MATRIX *n); // psxsdk/libgte.h has no prototype for it

extern DR_ENV D_801A5A38[2];
extern DR_ENV D_801A5AB8[2];
extern DRAWENV D_801A5B38[2];
extern DRAWENV D_801A5BF8[2];

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
} func_80195F7C_arg1;

// An entry of D_800EF738 (BattleTint) as the model drawn from it. BattleTint cannot
// hold these fields: it has no EffectMesh or EffectAttachment and its colour is bytes.
typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ int unk1_0 : 1;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ EffectMesh unk4;
    /** 0x14 */ struct EffectAttachment unk14;
    /** 0x28 */ CVECTOR unk28;
} func_80195F7C_entry;

static void func_801965BC(SVECTOR *arg0, func_80195F7C_arg1 *arg1);

s32 func_80195CF0(BattleEffectSlot *arg0, s32 arg1, s32 arg2, MATRIX *arg3) {
    SVECTOR pos;
    EffectSkeleton *skeleton;
    EffectJoint *joint;
    func_80195CF0_scratch *scratch;

    if (!(arg0->flags & BATTLE_SLOT_FLAG_UNK02)) {

        pos.vx = arg0->pos.vx;
        pos.vy = arg0->pos.vy;
        pos.vz = arg0->pos.vz;
        return -1;
    }
    scratch = func_800B3698(sizeof(func_80195CF0_scratch));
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
        D_8019E1D4.vz = (joint->unk002 * arg2) >> 12;
    } else {
        D_8019E1D4.vz = 0;
    }
    CompMatrix(&arg0->mtx, &joint->mtx, &scratch->unk0);
    SetRotMatrix(&scratch->unk0);
    SetTransMatrix(&scratch->unk0);
    RotTrans(&D_8019E1D4, &scratch->unk20, &scratch->unk30);
    pos.vx = scratch->unk20.vx;
    pos.vy = scratch->unk20.vy;
    pos.vz = scratch->unk20.vz;
    MatrixNormal(&scratch->unk0, arg3);
    arg3->t[0] = pos.vx;
    arg3->t[1] = pos.vy;
    arg3->t[2] = pos.vz;
    func_800B36B8(sizeof(func_80195CF0_scratch));
    return 0;
}

void func_80195E84(s32 *arg0, func_80195E84_arg1 *arg1) {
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

void func_80195F7C(SVECTOR *arg0, func_80195F7C_arg1 *arg1) {
    SVECTOR unusedPos; // the original stack frame has room for it
    MATRIX m;
    MATRIX unused; // the original stack frame has room for it
    VECTOR scale;
    RECT area;
    s32 ofsX;
    s32 ofsY;
    DR_ENV *env;
    s32 left = -arg1->unk0;
    s32 front = -arg1->unk4;
    s32 right = arg1->unk6;
    s32 back = arg1->unkA;
    s32 width = left + right;
    s32 depth = front + back;
    s32 x;
    s32 y;
    s32 cols;
    s32 rows;
    s32 index;
    DR_ENV *clearEnv;
    DRAWENV *drawEnv;
    DRAWENV *copyEnv;
    func_80195F7C_entry *entries;
    func_800BB1B4_arg1 *work;

    index = (D_800E3F78 + 1) & 1;
    env = &D_801A5A38[index];
    clearEnv = &D_801A5AB8[index];
    drawEnv = &D_801A5B38[index];
    copyEnv = &D_801A5BF8[index];
    *copyEnv = D_800FA508[index];
    *drawEnv = *copyEnv;
    drawEnv->clip.x = 384;
    drawEnv->clip.y = 256;
    drawEnv->clip.w = 128;
    drawEnv->clip.h = 256;
    drawEnv->ofs[0] = 384;
    drawEnv->ofs[1] = 256;
    drawEnv->isbg = 1;
    drawEnv->r0 = 0;
    drawEnv->g0 = 0;
    drawEnv->b0 = 0;
    copyEnv->isbg = 0;
    SetDrawEnv(clearEnv, copyEnv);
    AddPrim(D_800FA5E8->ot, clearEnv);
    setRECT(&area, 384, 256, 128, 256);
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
    effectMatrixIdentity(&m);
    effectMatrixRotX(&m, 0x400);
    m.t[0] = x - arg0->vx / cols;
    m.t[1] = arg0->vz / rows - y;
    m.t[2] = D_800FA500;
    scale.vx = 0x1000000 / ((width << 12) / area.w);
    scale.vy = 0;
    scale.vz = 0x1000000 / ((depth << 12) / area.h);
    ScaleMatrix(&m, &scale);
    ReadGeomOffset(&ofsX, &ofsY);
    SetGeomOffset(area.w / 2, area.h / 2);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    entries = (func_80195F7C_entry *)D_800EF738;
    if (entries[1].unk1_0) {
        work = func_800B3698(sizeof(func_800BB1B4_arg1));
        work->unk18 = 320;
        work->unk14 = 0;
        work->unk16 = 0;
        work->unk1A = 216;
        work->unk24 = entries[1].unk2;
        // The colour is copied as one word; storing it through unk1C.word doesn't match.
        *(s32 *)&work->unk1C.cv = *(s32 *)&entries[1].unk28;
        work->unk20 = -1;
        work->unk04 = (func_800BB368_out *)D_800F085C; // D_800F085C is a byte cursor reused here as this pointer type
        work->unk10 = D_800FA4FC;
        func_800BC420(&entries[1].unk14);
        func_800BD1B4(&entries[1].unk14, &m);
        D_800FA5F0 = func_800BB1B4(&entries[1].unk4, work, D_800FA5E8->ot, 16, D_800FA5F0);
        func_800B36B8(sizeof(func_800BB1B4_arg1));
    }
    SetGeomOffset(ofsX, ofsY);
    SetDrawEnv(env, drawEnv);
    AddPrim(D_800FA5E8->ot, env);
}

static void func_801965BC(SVECTOR *arg0, func_80195F7C_arg1 *arg1) {
    u16 ofs[2];
    MATRIX m;
    MATRIX unused; // the original's stack frame has room for it
    VECTOR scale;
    RECT area;
    s32 ofsX;
    s32 ofsY;
    s32 left = -arg1->unk0;
    s32 front = -arg1->unk4;
    s32 right = arg1->unk6;
    s32 back = arg1->unkA;
    s32 width;
    s32 depth;
    s32 x;
    s32 y;
    s32 cols;
    s32 rows;
    func_80195F7C_entry *entries;
    struct EffectAttachment *attach;
    func_800BB1B4_arg1 *work;
    POLY_F4 *quad;
    DR_MODE *mode;
    DR_AREA *areaPrim;
    DR_OFFSET *offsetPrim;
    DR_ENV *env;

    setRECT(&area, 384, 256, 128, 256);
    width = left + right;
    cols = width / area.w;
    depth = front + back;
    rows = depth / area.h;
    if (cols % area.w != 0) {
        cols++;
    }
    if (rows % area.h != 0) {
        rows++;
    }
    x = (left - right) / 2 / cols;
    y = (front - back) / 2 / rows;
    effectMatrixIdentity(&m);
    effectMatrixRotX(&m, 1024);
    m.t[0] = x - arg0->vx / cols;
    m.t[1] = arg0->vz / rows - y;
    m.t[2] = D_800FA500;
    scale.vx = 0x1000000 / ((width << 12) / area.w);
    scale.vy = 0;
    scale.vz = 0x1000000 / ((depth << 12) / area.h);
    ScaleMatrix(&m, &scale);
    env = (DR_ENV *)D_800FA5F0;
    D_800FA5F0 = (s32)(env + 1);
    SetDrawEnv(env, &D_800FA508[D_800E3F78 ^ 1]);
    AddPrim(D_800FA5E8->ot, env);
    ReadGeomOffset(&ofsX, &ofsY);
    SetGeomOffset(area.w / 2, area.h / 2);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    entries = (func_80195F7C_entry *)D_800EF738;
    if (entries[1].unk1_0) {
        work = func_800B3698(sizeof(*work));
        work->unk18 = 320;
        attach = &entries[1].unk14;
        work->unk14 = 0;
        work->unk16 = 0;
        work->unk1A = 216;
        work->unk24 = entries[1].unk2;
        *(s32 *)&work->unk1C.cv = *(s32 *)&entries[1].unk28;
        work->unk20 = -1;
        work->unk04 = (func_800BB368_out *)D_800F085C;
        work->unk10 = D_800FA4FC;
        func_800BC420(attach);
        func_800BD1B4(attach, &m);
        D_800FA5F0 = func_800BB1B4(&entries[1].unk4, work, D_800FA5E8->ot, 16, D_800FA5F0);
        func_800B36B8(sizeof(*work));
    }
    SetGeomOffset(ofsX, ofsY);
    quad = (POLY_F4 *)D_800FA5F0;
    D_800FA5F0 = (s32)(quad + 1);
    setPolyF4(quad);
    setSemiTrans(quad, 1);
    // The match needs the primitive's fields stored in this order.
    quad->b0 = 0;
    quad->g0 = 0;
    quad->r0 = 0;
    quad->x2 = 0;
    quad->x0 = 0;
    quad->x3 = 127;
    quad->x1 = 127;
    quad->y1 = 0;
    quad->y0 = 0;
    quad->y3 = 255;
    quad->y2 = 255;
    AddPrim(D_800FA5E8->ot, quad);
    mode = (DR_MODE *)D_800FA5F0;
    D_800FA5F0 = (s32)(mode + 1);
    SetDrawMode(mode, 0, 0, GetTPage(0, 1, 0, 0), NULL);
    AddPrim(D_800FA5E8->ot, mode);
    quad = (POLY_F4 *)D_800FA5F0;
    D_800FA5F0 = (s32)(quad + 1);
    setPolyF4(quad);
    quad->b0 = 0;
    quad->g0 = 0;
    quad->r0 = 0;
    quad->x2 = 0;
    quad->x0 = 0;
    quad->x3 = 127;
    quad->x1 = 127;
    quad->y1 = 0;
    quad->y0 = 0;
    quad->y3 = 255;
    quad->y2 = 255;
    AddPrim(D_800FA5E8->ot, quad);
    areaPrim = (DR_AREA *)D_800FA5F0;
    D_800FA5F0 = (s32)(areaPrim + 1);
    SetDrawArea(areaPrim, &area);
    AddPrim(D_800FA5E8->ot, areaPrim);
    ofs[0] = area.x;
    ofs[1] = area.y;
    offsetPrim = (DR_OFFSET *)D_800FA5F0;
    D_800FA5F0 = (s32)(offsetPrim + 1);
    SetDrawOffset(offsetPrim, ofs);
    AddPrim(D_800FA5E8->ot, offsetPrim);
}

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_5CF0", func_80196BF8);
