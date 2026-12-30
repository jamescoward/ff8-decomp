/**
 * @file effect_320_542C.c
 * @brief Dark Flare
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object16.h"
#include "effect/effect_320.h"
#include "effect/effect_320_542C.h"
#include "effect/effect_320_6408.h"
#include "effect/lib/func_801A0370.h"
#include "effect/lib/func_801A2ABC.h"
#include "effect/lib/rot.h"
#include "psxsdk/inline_c.h"

void func_801A542C(SVECTOR *arg0, MATRIX *arg1) {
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

void func_801A54BC(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

void func_801A55C0(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    func_801A55C0_arg2 *req = (func_801A55C0_arg2 *)arg2;
    func_801A2ABC_arg0 *prim;
    s32 *model;
    EffectVertexAnim *anim;
    SVECTOR *verts;
    MATRIX m;
    SVECTOR pos;
    VECTOR scale;
    MATRIX scaling;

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
        func_801A54BC((EffectVertexAnim *)prim->unk0, arg1->frameA, arg1->frameB, arg1->weight, req->unk2C);
        prim->unk4 = (u32 *)req->unk2C;
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_40000) {
        func_801A542C((SVECTOR *)arg1->rot, &m);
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
        // The match needs pos stored a second time.
        pos.vx = pos.vx;
        pos.vy = pos.vy;
        pos.vz = pos.vz;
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
            scaling.m[0][0] = arg1->scale[0];
            scaling.m[1][1] = arg1->scale[1];
            scaling.m[2][2] = arg1->scale[2];
            scaling.m[1][0] = scaling.m[2][0] = scaling.m[0][1] = scaling.m[2][1] = scaling.m[0][2] = scaling.m[1][2] = 0;
            MulMatrix(&m, &scaling);
        } else {
            scale.vx = arg1->scale[0];
            scale.vy = arg1->scale[1];
            scale.vz = arg1->scale[2];
            ScaleMatrix(&m, &scale);
        }
    }
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->unk1C = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    prim->unkC = arg1->depth;
    if (prim->unkC != 0) {
        prim->unk1C |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        *(u32 *)&prim->unk8 = *(u32 *)&arg1->colour;
    }
    prim->unk18 = req->unk28;
    prim->unk20 = prim->unk22 = 0;
    prim->unk24.x = prim->unk24.y = 0;
    prim->unk24.w = prim->unk24.h = 256;
    // The two tables are strings with a digit for each mesh.
    switch (req->unk20[arg1->mesh]) {
    case '0':
        break;
    case '1':
        prim->unk2C.x = prim->unk2C.y = 0;
        prim->unk2C.h = 128;
        prim->unk2C.w = 256;
        prim->unk22 = req->unk2A & 0x7F;
        break;
    case '2':
        prim->unk2C.x = 0;
        prim->unk2C.y = 128;
        prim->unk2C.h = 128;
        prim->unk2C.w = 256;
        prim->unk22 = req->unk2A & 0x7F;
        break;
    }
    if (req->unk24[arg1->mesh] == '0') {
        D_801B1358 = func_801A2538(prim, D_800FA5E8->ot, 2, D_801B1358);
    } else {
        D_801B1358 = func_801A4FD4(prim, D_800FA5E8->ot, 2, D_801B1358);
    }
    func_800B36B8(sizeof(func_801A2ABC_arg0));
}
