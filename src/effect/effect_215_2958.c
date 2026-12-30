/**
 * @file effect_215_2958.c
 * @brief My Final Heaven (Zell's Finisher)
 */
#include "common.h"
#include "effect/lib/func_801A0370.h"

#include "battle/bc_object9.h"
#include "effect/effect_215.h"
#include "effect/effect_215_2958.h"
#include "effect/effect_215_40E4.h"
#include "effect/lib/func_801A2ABC.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"
#include "psxsdk/inline_c.h"

void func_801A2B50(SVECTOR *arg0, MATRIX *arg1) {
    MATRIX ry;
    MATRIX rx;
    MATRIX rz;
    MATRIX yx;

    effectMatrixSetRotY(arg0->vy, &ry);
    effectMatrixSetRotX(arg0->vx, &rx);
    MulMatrix0(&ry, &rx, &yx);
    effectMatrixSetRotZ(arg0->vz, &rz);
    MulMatrix0(&yx, &rz, arg1);
}

void func_801A2BDC(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

void func_801A2CE0(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    func_801A2CE0_arg2 *req = (func_801A2CE0_arg2 *)arg2;
    func_801A2ABC_arg0 *prim;
    s32 *model;
    EffectVertexAnim *anim;
    SVECTOR *verts;
    MATRIX m;
    SVECTOR pos;
    VECTOR scale;
    MATRIX scaleMtx;

    // The first two scale halves and the four colour bytes are read a word at a time.
    if ((*(s32 *)arg1->scale | arg1->scale[2]) == 0) {
        return;
    }
    if (arg1->depth >= ONE && *(u32 *)&arg1->colour == 0) {
        return;
    }
    prim = func_800B3698(sizeof(func_801A2ABC_arg0));
    model = (s32 *)arg0[0];
    anim = (EffectVertexAnim *)((u8 *)model + model[arg1->mesh + 2]);
    prim->unk0 = (s32 *)anim;
    if (arg1->frameA == arg1->frameB) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->unk4 = (u32 *)verts;
    } else if (arg1->weight == 0) {
        if (arg1->frameA == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameA * anim->count];
        }
        prim->unk4 = (u32 *)verts;
    } else if (arg1->weight == ONE) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->unk4 = (u32 *)verts;
    } else {
        func_801A2BDC((EffectVertexAnim *)prim->unk0, arg1->frameA, arg1->frameB, arg1->weight, req->unk2C);
        prim->unk4 = (u32 *)req->unk2C;
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_40000) {
        func_801A2B50((SVECTOR *)arg1->rot, &m);
    } else {
        effectMatrixSetRotZXY((SVECTOR *)arg1->rot, &m);
    }
    pos.vx = arg1->pos[0];
    pos.vy = arg1->pos[1];
    pos.vz = arg1->pos[2];
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_200) {
        m.t[0] = pos.vx;
        m.t[1] = pos.vy;
        m.t[2] = pos.vz;
    } else {
        gte_SetRotMatrix(&req->unk0);
        gte_ldv0(&pos);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stlvnl(m.t);
        MulMatrix2(&req->unk0, &m);
    }
    m.t[0] += req->unk0.t[0];
    m.t[1] += req->unk0.t[1];
    m.t[2] += req->unk0.t[2];
    if (*(s32 *)arg1->scale != ((ONE << 16) | ONE) || arg1->scale[2] != ONE) {
        if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_100) {
            scaleMtx.m[0][0] = arg1->scale[0];
            scaleMtx.m[1][1] = arg1->scale[1];
            scaleMtx.m[2][2] = arg1->scale[2];
            scaleMtx.m[1][2] = 0;
            scaleMtx.m[0][2] = 0;
            scaleMtx.m[2][1] = 0;
            scaleMtx.m[0][1] = 0;
            scaleMtx.m[2][0] = 0;
            scaleMtx.m[1][0] = 0;
            MulMatrix(&m, &scaleMtx);
        } else {
            scale.vx = arg1->scale[0];
            scale.vy = arg1->scale[1];
            scale.vz = arg1->scale[2];
            ScaleMatrix(&m, &scale);
        }
    }
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->unk1C = EFFECT_EMIT_VERTS_SET | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    prim->unkC = arg1->depth;
    if (prim->unkC != 0) {
        prim->unk1C |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
        *(u32 *)&prim->unk8 = *(u32 *)&arg1->colour;
    }
    prim->unk18 = req->unk24;
    prim->unk20 = prim->unk22 = 0;
    prim->unk24.x = prim->unk24.y = 0;
    prim->unk24.w = prim->unk24.h = 0x100;
    switch (req->unk20[arg1->mesh]) {
    case '0':
        break;
    case '1':
        prim->unk2C.x = 0;
        prim->unk2C.y = 0;
        prim->unk2C.h = 128;
        prim->unk2C.w = 256;
        prim->unk22 = req->unk26 & 0x7F;
        break;
    case '2':
        prim->unk2C.x = 0;
        prim->unk2C.y = 0;
        prim->unk2C.h = 128;
        prim->unk2C.w = 256;
        prim->unk22 = -req->unk26 & 0x7F;
        break;
    case '3':
        prim->unk2C.x = 0;
        prim->unk2C.y = 128;
        prim->unk2C.h = 128;
        prim->unk2C.w = 256;
        prim->unk22 = req->unk26 & 0x7F;
        break;
    case '9':
        func_801A00F8((EffectVertexAnim *)prim->unk0, req->unk2C, req->unk26);
        prim->unk4 = (u32 *)req->unk2C;
        break;
    }
    if (req->unk28 != 0) {
        prim->unkC = req->unk28;
        *(u32 *)&prim->unk8 = 0;
        prim->unk1C |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
    }
    D_801C152C = func_801A4FD4(prim, D_800FA5E8->ot, 2, D_801C152C);
    func_800B36B8(sizeof(func_801A2ABC_arg0));
}

void func_801A3164(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    func_801A3164_arg2 *req = (func_801A3164_arg2 *)arg2;
    func_801A2ABC_arg0 *prim;
    s32 *model;
    EffectVertexAnim *anim;
    SVECTOR *verts;
    MATRIX *view;
    MATRIX screen;
    MATRIX m;
    SVECTOR pos;
    VECTOR offset;
    SVECTOR unused; // never used, but the stack frame only matches the original with it

    // The first two scale halves and the four colour bytes are read a word at a time.
    if ((*(s32 *)arg1->scale | arg1->scale[2]) == 0) {
        return;
    }
    if (arg1->depth >= ONE && *(u32 *)&arg1->colour == 0) {
        return;
    }
    prim = func_800B3698(sizeof(func_801A2ABC_arg0));
    model = (s32 *)arg0[0];
    anim = (EffectVertexAnim *)((u8 *)model + model[arg1->mesh + 2]);
    prim->unk0 = (s32 *)anim;
    if (arg1->frameA == arg1->frameB) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->unk4 = (u32 *)verts;
    } else if (arg1->weight == 0) {
        if (arg1->frameA == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameA * anim->count];
        }
        prim->unk4 = (u32 *)verts;
    } else if (arg1->weight == ONE) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->unk4 = (u32 *)verts;
    } else {
        func_801A2BDC((EffectVertexAnim *)prim->unk0, arg1->frameA, arg1->frameB, arg1->weight, req->unk14);
        prim->unk4 = (u32 *)req->unk14;
    }
    view = &D_800F02C8;
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_40000) {
        func_801A2B50((SVECTOR *)arg1->rot, &m);
    } else {
        effectMatrixSetRotZXY((SVECTOR *)arg1->rot, &m);
    }
    pos.vx = arg1->pos[0];
    pos.vy = arg1->pos[1];
    pos.vz = arg1->pos[2];
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_200) {
        offset.vx = pos.vx;
        offset.vy = pos.vy;
        offset.vz = pos.vz;
    } else {
        ApplyMatrix(view, &pos, &offset);
    }
    if (*(s32 *)arg1->scale != ((ONE << 16) | ONE) || arg1->scale[2] != ONE) {
        if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_100) {
            screen.m[0][0] = arg1->scale[0];
            screen.m[1][1] = arg1->scale[1];
            screen.m[2][2] = arg1->scale[2];
            screen.m[1][2] = 0;
            screen.m[0][2] = 0;
            screen.m[2][1] = 0;
            screen.m[0][1] = 0;
            screen.m[2][0] = 0;
            screen.m[1][0] = 0;
            MulMatrix(&m, &screen);
        } else {
            m.m[0][0] = m.m[0][0] * arg1->scale[0] >> 12;
            m.m[0][1] = m.m[0][1] * arg1->scale[0] >> 12;
            m.m[0][2] = m.m[0][2] * arg1->scale[0] >> 12;
            m.m[1][0] = m.m[1][0] * arg1->scale[1] >> 12;
            m.m[1][1] = m.m[1][1] * arg1->scale[1] >> 12;
            m.m[1][2] = m.m[1][2] * arg1->scale[1] >> 12;
            m.m[2][0] = m.m[2][0] * arg1->scale[2] >> 12;
            m.m[2][1] = m.m[2][1] * arg1->scale[2] >> 12;
            m.m[2][2] = m.m[2][2] * arg1->scale[2] >> 12;
        }
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_200) {
        // the first eight elements are copied two at a time, as words
        *(s32 *)&screen.m[0][0] = *(s32 *)&m.m[0][0];
        *(s32 *)&screen.m[0][2] = *(s32 *)&m.m[0][2];
        *(s32 *)&screen.m[1][1] = *(s32 *)&m.m[1][1];
        *(s32 *)&screen.m[2][0] = *(s32 *)&m.m[2][0];
        screen.m[2][2] = m.m[2][2];
    } else {
        MulMatrix0(view, &m, &screen);
    }
    ApplyMatrix(&D_800F02C8, &req->unk0, (VECTOR *)screen.t);
    screen.t[0] += offset.vx + view->t[0];
    screen.t[1] += offset.vy + view->t[1];
    screen.t[2] += offset.vz + view->t[2];
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    prim->unk1C = EFFECT_EMIT_VERTS_SET | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    prim->unkC = arg1->depth;
    if (prim->unkC != 0) {
        prim->unk1C |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
        *(u32 *)&prim->unk8 = *(u32 *)&arg1->colour;
    }
    prim->unk18 = req->unkC;
    prim->unk20 = prim->unk22 = 0;
    prim->unk24.x = prim->unk24.y = 0;
    prim->unk24.w = prim->unk24.h = 0x100;
    switch (req->unk8[arg1->mesh]) {
    case '0':
        break;
    case '1':
        prim->unk2C.x = 0;
        prim->unk2C.y = 0;
        prim->unk2C.h = 128;
        prim->unk2C.w = 256;
        prim->unk22 = req->unkE & 0x7F;
        break;
    case '2':
        prim->unk2C.x = 0;
        prim->unk2C.y = 0;
        prim->unk2C.h = 128;
        prim->unk2C.w = 256;
        prim->unk22 = -req->unkE & 0x7F;
        break;
    case '3':
        prim->unk2C.x = 0;
        prim->unk2C.y = 128;
        prim->unk2C.h = 128;
        prim->unk2C.w = 256;
        prim->unk22 = req->unkE & 0x7F;
        break;
    case '9':
        func_801A00F8((EffectVertexAnim *)prim->unk0, req->unk14, req->unkE);
        prim->unk4 = (u32 *)req->unk14;
        break;
    }
    if (req->unk10 != 0) {
        prim->unkC = req->unk10;
        *(u32 *)&prim->unk8 = 0;
        prim->unk1C |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
    }
    D_801C152C = func_801A4FD4(prim, D_800FA5E8->ot, 2, D_801C152C);
    func_800B36B8(sizeof(func_801A2ABC_arg0));
}
