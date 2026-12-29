/**
 * @file effect_119.c
 * @brief Stop
 */
#include "common.h"
#include "effect.h"
#include "effect/effect_119.h"
#include "effect/effect_119_1FD8.h"
#include "effect/lib/emit_mode.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"

static void *func_801A0000(EffectAnimSet *arg0) {
    return func_801A38E4(arg0);
}

static func_801A0020_arg1 *func_801A0020(func_801A0020_arg0 *arg0, func_801A0020_arg1 *arg1) {
    EffectEmitTexTri *face;
    s32 *cursor = arg0->unk20;
    u32 *verts = arg0->unk4;
    s32 *next;
    s32 count;
    s32 i;

    count = cursor[0];
    next = cursor + 1;
    arg0->unk20 = next;
    face = (EffectEmitTexTri *)next;
    for (i = 0; i < count; i++, face++, arg1++) {
        gte_ldv0(&verts[face->idx0]);
        gte_rt();
        gte_stsv(&arg0->unk34[0]);
        gte_ldv0(&verts[face->idx1]);
        gte_rt();
        gte_stsv(&arg0->unk34[1]);
        gte_ldv0(&verts[(u16)face->idx2uv2]);
        gte_rt();
        gte_stsv(&arg0->unk34[2]);
        arg1->unk0.vx = (arg0->unk34[0].vx + arg0->unk34[1].vx + arg0->unk34[2].vx) / 3;
        arg1->unk0.vy = (arg0->unk34[0].vy + arg0->unk34[1].vy + arg0->unk34[2].vy) / 3;
        arg1->unk0.vz = (arg0->unk34[0].vz + arg0->unk34[1].vz + arg0->unk34[2].vz) / 3;
        arg1->unk0.pad = 0;
        arg1->unk18[0].vx = arg0->unk34[0].vx - arg1->unk0.vx;
        arg1->unk18[0].vy = arg0->unk34[0].vy - arg1->unk0.vy;
        arg1->unk18[0].vz = arg0->unk34[0].vz - arg1->unk0.vz;
        arg1->unk18[1].vx = arg0->unk34[1].vx - arg1->unk0.vx;
        arg1->unk18[1].vy = arg0->unk34[1].vy - arg1->unk0.vy;
        arg1->unk18[1].vz = arg0->unk34[1].vz - arg1->unk0.vz;
        arg1->unk18[2].vx = arg0->unk34[2].vx - arg1->unk0.vx;
        arg1->unk18[2].vy = arg0->unk34[2].vy - arg1->unk0.vy;
        arg1->unk18[2].vz = arg0->unk34[2].vz - arg1->unk0.vz;
    }
    arg0->unk20 = (s32 *)face;
    return arg1;
}

static func_801A0020_arg1 *func_801A0260(func_801A0020_arg0 *arg0, func_801A0020_arg1 *arg1) {
    EffectEmitTexQuad *face;
    s32 *cursor = arg0->unk20;
    u32 *verts = arg0->unk4;
    s32 *next;
    s32 count;
    s32 i;

    count = cursor[0];
    next = cursor + 1;
    arg0->unk20 = next;
    face = (EffectEmitTexQuad *)next;
    for (i = 0; i < count; i++, face++, arg1++) {
        gte_ldv0(&verts[face->idx0]);
        gte_rt();
        gte_stsv(&arg0->unk34[0]);
        gte_ldv0(&verts[face->idx1]);
        gte_rt();
        gte_stsv(&arg0->unk34[1]);
        gte_ldv0(&verts[face->idx2]);
        gte_rt();
        gte_stsv(&arg0->unk34[2]);
        gte_ldv0(&verts[face->idx3]);
        gte_rt();
        gte_stsv(&arg0->unk34[3]);
        arg1->unk0.vx = (arg0->unk34[0].vx + arg0->unk34[1].vx + arg0->unk34[2].vx + arg0->unk34[3].vx) / 4;
        arg1->unk0.vy = (arg0->unk34[0].vy + arg0->unk34[1].vy + arg0->unk34[2].vy + arg0->unk34[3].vy) / 4;
        arg1->unk0.vz = (arg0->unk34[0].vz + arg0->unk34[1].vz + arg0->unk34[2].vz + arg0->unk34[3].vz) / 4;
        arg1->unk0.pad = 1;
        arg1->unk18[0].vx = arg0->unk34[0].vx - arg1->unk0.vx;
        arg1->unk18[0].vy = arg0->unk34[0].vy - arg1->unk0.vy;
        arg1->unk18[0].vz = arg0->unk34[0].vz - arg1->unk0.vz;
        arg1->unk18[1].vx = arg0->unk34[1].vx - arg1->unk0.vx;
        arg1->unk18[1].vy = arg0->unk34[1].vy - arg1->unk0.vy;
        arg1->unk18[1].vz = arg0->unk34[1].vz - arg1->unk0.vz;
        arg1->unk18[2].vx = arg0->unk34[2].vx - arg1->unk0.vx;
        arg1->unk18[2].vy = arg0->unk34[2].vy - arg1->unk0.vy;
        arg1->unk18[2].vz = arg0->unk34[2].vz - arg1->unk0.vz;
        arg1->unk18[3].vx = arg0->unk34[3].vx - arg1->unk0.vx;
        arg1->unk18[3].vy = arg0->unk34[3].vy - arg1->unk0.vy;
        arg1->unk18[3].vz = arg0->unk34[3].vz - arg1->unk0.vz;
    }
    arg0->unk20 = (s32 *)face;
    return arg1;
}

static func_801A0020_arg1 *func_801A053C(func_801A0020_arg0 *arg0, func_801A0020_arg1 *arg1) {
    EffectEmitGouraudTexTri *face;
    s32 *cursor = arg0->unk20;
    u32 *verts = arg0->unk4;
    s32 *next;
    s32 count;
    s32 i;

    count = cursor[0];
    next = cursor + 1;
    arg0->unk20 = next;
    face = (EffectEmitGouraudTexTri *)next;
    for (i = 0; i < count; i++, face++, arg1++) {
        gte_ldv0(&verts[face->idx0]);
        gte_rt();
        gte_stsv(&arg0->unk34[0]);
        gte_ldv0(&verts[face->idx1]);
        gte_rt();
        gte_stsv(&arg0->unk34[1]);
        gte_ldv0(&verts[(u16)face->idx2uv2]);
        gte_rt();
        gte_stsv(&arg0->unk34[2]);
        arg1->unk0.vx = (arg0->unk34[0].vx + arg0->unk34[1].vx + arg0->unk34[2].vx) / 3;
        arg1->unk0.vy = (arg0->unk34[0].vy + arg0->unk34[1].vy + arg0->unk34[2].vy) / 3;
        arg1->unk0.vz = (arg0->unk34[0].vz + arg0->unk34[1].vz + arg0->unk34[2].vz) / 3;
        arg1->unk0.pad = 0;
        arg1->unk18[0].vx = arg0->unk34[0].vx - arg1->unk0.vx;
        arg1->unk18[0].vy = arg0->unk34[0].vy - arg1->unk0.vy;
        arg1->unk18[0].vz = arg0->unk34[0].vz - arg1->unk0.vz;
        arg1->unk18[1].vx = arg0->unk34[1].vx - arg1->unk0.vx;
        arg1->unk18[1].vy = arg0->unk34[1].vy - arg1->unk0.vy;
        arg1->unk18[1].vz = arg0->unk34[1].vz - arg1->unk0.vz;
        arg1->unk18[2].vx = arg0->unk34[2].vx - arg1->unk0.vx;
        arg1->unk18[2].vy = arg0->unk34[2].vy - arg1->unk0.vy;
        arg1->unk18[2].vz = arg0->unk34[2].vz - arg1->unk0.vz;
    }
    arg0->unk20 = (s32 *)face;
    return arg1;
}

static func_801A0020_arg1 *func_801A077C(func_801A0020_arg0 *arg0, func_801A0020_arg1 *arg1) {
    EffectEmitGouraudTexQuad *face;
    s32 *cursor = arg0->unk20;
    u32 *verts = arg0->unk4;
    s32 *next;
    s32 count;
    s32 i;

    count = cursor[0];
    next = cursor + 1;
    arg0->unk20 = next;
    face = (EffectEmitGouraudTexQuad *)next;
    for (i = 0; i < count; i++, face++, arg1++) {
        gte_ldv0(&verts[face->idx0]);
        gte_rt();
        gte_stsv(&arg0->unk34[0]);
        gte_ldv0(&verts[face->idx1]);
        gte_rt();
        gte_stsv(&arg0->unk34[1]);
        gte_ldv0(&verts[face->idx2]);
        gte_rt();
        gte_stsv(&arg0->unk34[2]);
        gte_ldv0(&verts[face->idx3]);
        gte_rt();
        gte_stsv(&arg0->unk34[3]);
        arg1->unk0.vx = (arg0->unk34[0].vx + arg0->unk34[1].vx + arg0->unk34[2].vx + arg0->unk34[3].vx) / 4;
        arg1->unk0.vy = (arg0->unk34[0].vy + arg0->unk34[1].vy + arg0->unk34[2].vy + arg0->unk34[3].vy) / 4;
        arg1->unk0.vz = (arg0->unk34[0].vz + arg0->unk34[1].vz + arg0->unk34[2].vz + arg0->unk34[3].vz) / 4;
        arg1->unk0.pad = 1;
        arg1->unk18[0].vx = arg0->unk34[0].vx - arg1->unk0.vx;
        arg1->unk18[0].vy = arg0->unk34[0].vy - arg1->unk0.vy;
        arg1->unk18[0].vz = arg0->unk34[0].vz - arg1->unk0.vz;
        arg1->unk18[1].vx = arg0->unk34[1].vx - arg1->unk0.vx;
        arg1->unk18[1].vy = arg0->unk34[1].vy - arg1->unk0.vy;
        arg1->unk18[1].vz = arg0->unk34[1].vz - arg1->unk0.vz;
        arg1->unk18[2].vx = arg0->unk34[2].vx - arg1->unk0.vx;
        arg1->unk18[2].vy = arg0->unk34[2].vy - arg1->unk0.vy;
        arg1->unk18[2].vz = arg0->unk34[2].vz - arg1->unk0.vz;
        arg1->unk18[3].vx = arg0->unk34[3].vx - arg1->unk0.vx;
        arg1->unk18[3].vy = arg0->unk34[3].vy - arg1->unk0.vy;
        arg1->unk18[3].vz = arg0->unk34[3].vz - arg1->unk0.vz;
    }
    arg0->unk20 = (s32 *)face;
    return arg1;
}

void func_801A0A58(func_801A0020_arg0 *arg0, func_801A0020_arg1 *arg1, s32 arg2, SVECTOR *arg3) {
    func_801A0020_arg1 *shard = arg1;

    arg0->unk20 = (s32 *)((u8 *)arg0->unk0 + arg0->unk0[0]) + 2;
    if (*arg0->unk20 != 0) {
        shard = func_801A0020(arg0, shard);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        shard = func_801A0260(arg0, shard);
    } else {
        arg0->unk20++;
    }
    arg0->unk20 += 2;
    if (*arg0->unk20 != 0) {
        shard = func_801A053C(arg0, shard);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        func_801A077C(arg0, shard);
    } else {
        arg0->unk20++;
    }
    do {
        arg1->unk8.vx = (arg1->unk0.vx - arg3->vx) >> 4;
        arg1->unk8.vy = (arg1->unk0.vy - arg3->vy) >> 4;
        arg1->unk8.vz = (arg1->unk0.vz - arg3->vz) >> 4;
        arg1->unk8.pad = 0;
        arg1->unk10.vx = (rand() - 0x4000) >> 8;
        arg1->unk10.vy = (rand() - 0x4000) >> 8;
        arg1->unk10.vz = (rand() - 0x4000) >> 8;
        arg1->unk10.pad = 0;
        arg1++;
    } while (--arg2 != 0);
}
