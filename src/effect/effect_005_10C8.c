/**
 * @file effect_005_10C8.c
 * @brief Phoenix Down
 */
#include "common.h"
#include "effect.h"
#include "psxsdk/libc.h"
#include "effect/lib/common.h"
#include "effect/lib/entity.h"
#include "effect/effect_005_10C8.h"

s32 func_801A10C8(EffectSpark *spark) {
    u32 *ot = D_800FA5E8->ot;
    POLY_G3 *prim = g_effectPrimCursor;
    POLY_G4 *quad;
    DR_MODE *mode;
    void *next;
    MATRIX m;
    SVECTOR pts[5];
    SVECTOR out[5];
    DVECTOR sxy[5];
    s32 otz;
    s32 i;

    effectSlotAnchor1((EffectEntity *)spark, &spark->pos);
    spark->pos.vy = effectModelCentreY((EffectEntity *)spark);
    switch (spark->pc) {
    case 0:
        spark->unk038 = 0;
        spark->unk03A = 0;
        spark->unk054 = spark->unk056;
        spark->unk030.vy = rand() & EFFECT_MESH_INDEX_MASK;
        spark->unk030.vx = rand() & EFFECT_MESH_INDEX_MASK;
        spark->unk030.vz = rand() & EFFECT_MESH_INDEX_MASK;
        spark->unk048 = spark->unk049 = spark->unk04A = 0;
        spark->unk044 = spark->unk045 = spark->unk046 = 0;
        spark->pc++;
        break;
    case 1:
        spark->unk038 += spark->unk03C;
        spark->unk03A += spark->unk03E;
        spark->unk044 += spark->r;
        spark->unk045 += spark->g;
        spark->unk046 += spark->b;
        spark->unk048 += spark->unk050;
        spark->unk049 += spark->unk051;
        spark->unk04A += spark->unk052;
        spark->unk054--;
        if (spark->unk054 <= 0) {
            spark->unk054 = spark->unk056;
            spark->pc++;
        }
        break;
    case 2:
        spark->unk038 -= spark->unk040;
        spark->unk03A -= spark->unk042;
        spark->unk044 -= spark->r;
        spark->unk045 -= spark->g;
        spark->unk046 -= spark->b;
        spark->unk048 -= spark->unk050;
        spark->unk049 -= spark->unk051;
        spark->unk04A -= spark->unk052;
        spark->unk054--;
        if (spark->unk054 <= 0) {
            spark->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
            spark->pc++;
        }
        break;
    }
    spark->unk030.vy = (spark->unk030.vy + spark->unk058) & EFFECT_MESH_INDEX_MASK;
    if (!(spark->flags & EFFECT_FLAG_DONE)) {
        RotMatrixYXZ(&spark->unk030, &m);
        pts[0].vx = 0;
        pts[0].vy = 0;
        pts[0].vz = 0;
        pts[1].vx = spark->unk038 / 2;
        pts[1].vy = spark->unk03A / 2;
        pts[1].vz = 0;
        pts[2].vx = spark->unk038 / 2;
        pts[2].vy = -spark->unk03A / 2;
        pts[2].vz = 0;
        pts[3].vx = spark->unk038;
        pts[3].vy = spark->unk03A;
        pts[3].vz = 0;
        pts[4].vx = spark->unk038;
        pts[4].vy = -spark->unk03A;
        pts[4].vz = 0;
        for (i = 0; i < 5; i++) {
            ApplyMatrixSV(&m, &pts[i], &out[i]);
            out[i].vx += spark->pos.vx;
            out[i].vy += spark->pos.vy;
            out[i].vz += spark->pos.vz;
        }
        gte_SetTransMatrix(&D_800F02C8);
        gte_SetRotMatrix(&D_800F02C8);
        gte_ldv3(&out[0], &out[1], &out[2]);
        gte_rtpt();
        gte_stsxy3(&sxy[0], &sxy[1], &sxy[2]);
        gte_avsz3();
        gte_stotz(&otz);
        otz = otz >> 2;
        gte_ldv3(&out[2], &out[3], &out[4]);
        gte_rtpt();
        gte_stsxy3(&sxy[2], &sxy[3], &sxy[4]);
        setPolyG3(prim);
        setSemiTrans(prim, 1);
        prim->r0 = spark->unk044;
        prim->g0 = spark->unk045;
        prim->b0 = spark->unk046;
        prim->r1 = spark->unk048;
        prim->g1 = spark->unk049;
        prim->b1 = spark->unk04A;
        prim->r2 = spark->unk048;
        prim->g2 = spark->unk049;
        prim->b2 = spark->unk04A;
        prim->x0 = sxy[0].vx;
        prim->y0 = sxy[0].vy;
        prim->x1 = sxy[1].vx;
        prim->y1 = sxy[1].vy;
        prim->x2 = sxy[2].vx;
        prim->y2 = sxy[2].vy;
        AddPrim(&ot[otz], prim);
        quad = (POLY_G4 *)(prim + 1);
        setPolyG4(quad);
        setSemiTrans(quad, 1);
        quad->r0 = spark->unk048;
        quad->g0 = spark->unk049;
        quad->b0 = spark->unk04A;
        quad->r1 = spark->unk048;
        quad->g1 = spark->unk049;
        quad->b1 = spark->unk04A;
        quad->r3 = quad->g3 = quad->b3 = 0;
        quad->r2 = quad->g2 = quad->b2 = 0;
        quad->x0 = sxy[1].vx;
        quad->y0 = sxy[1].vy;
        quad->x1 = sxy[2].vx;
        quad->y1 = sxy[2].vy;
        quad->x2 = sxy[3].vx;
        quad->y2 = sxy[3].vy;
        quad->x3 = sxy[4].vx;
        quad->y3 = sxy[4].vy;
        AddPrim(&ot[otz], quad);
        mode = (DR_MODE *)(quad + 1);
        SetDrawMode(mode, 0, 0, GetTPage(0, 1, 0x280, 0), NULL);
        AddPrim(&ot[otz], mode);
        next = mode + 1;
        g_effectPrimCursor = next;
    }
    spark->unk024++;
    if (spark->flags & EFFECT_FLAG_STOP) {
        if (spark->wait == 0) {
            effectReleaseWait((EffectEntity *)spark);
            return 2;
        }
    }
    return 0;
}
