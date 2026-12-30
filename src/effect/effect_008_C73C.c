/**
 * @file effect_008_C73C.c
 * @brief Doom
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "effect.h"
#include "effect/lib/aim.h"
#include "effect/lib/common.h"
#include "effect/lib/entity.h"
#include "effect/lib/rotz.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libgpu.h"
#include "effect/effect_008_C73C.h"

extern s16 D_801DE63C[];

extern s16 D_801DE644[];

extern s16 D_801DE674[];

extern SVECTOR D_801E73BC[FUNC_801AC73C_ROWS][FUNC_801AC73C_COLUMNS];

extern SVECTOR D_801E75DC[FUNC_801AC73C_ROWS][FUNC_801AC73C_COLUMNS];

extern SVECTOR D_801E77FC[FUNC_801AC73C_ROWS][FUNC_801AC73C_COLUMNS];

extern CVECTOR D_801E7A1C[][FUNC_801AC73C_COLUMNS];

void func_801AC73C(SVECTOR *arg0, s16 arg1) {
    MATRIX mtx;
    SVECTOR *point;
    SVECTOR *out;
    s32 i;
    s32 j;
    s16 step;

    effectZeroWords(D_801DE638, sizeof(D_801DE638_Struct));
    D_801DE638->unk48.r = 96;
    D_801DE638->unk48.g = 0;
    D_801DE638->unk48.b = 32;
    D_801DE638->unk44.r = 48;
    D_801DE638->unk44.g = 0;
    D_801DE638->unk44.b = 16;
    D_801DE638->unk40.r = 0;
    D_801DE638->unk40.g = 0;
    D_801DE638->unk40.b = 0;
    D_801DE638->unk30 = *arg0;
    func_800B3960(&D_800EF2D0[arg1], FUNC_800B3960_UNK_F1, 0, &D_801DE638->unk38);
    {
        VECTOR delta;

        delta.vx = D_801DE638->unk38.vx - D_801DE638->unk30.vx;
        delta.vy = D_801DE638->unk38.vy - D_801DE638->unk30.vy;
        delta.vz = D_801DE638->unk38.vz - D_801DE638->unk30.vz;
        D_801DE638->unk4C = SquareRoot0(delta.vx * delta.vx + delta.vy * delta.vy + delta.vz * delta.vz);
    }
    D_801DE638->unk20.vx = ONE;
    D_801DE638->unk20.vy = ONE;
    D_801DE638->unk20.vz = D_801DE638->unk4C;
    {
        SVECTOR up;
        SVECTOR dir;

        up.vx = 0;
        up.vy = ONE;
        up.vz = 0;
        dir.vx = D_801DE638->unk38.vx - D_801DE638->unk30.vx;
        dir.vy = D_801DE638->unk38.vy - D_801DE638->unk30.vy;
        dir.vz = D_801DE638->unk38.vz - D_801DE638->unk30.vz;
        effectMatrixAim(&D_801DE638->unk0, &dir, &up);
    }
    D_801DE638->unk0.t[0] = D_801DE638->unk30.vx;
    D_801DE638->unk0.t[1] = D_801DE638->unk30.vy;
    D_801DE638->unk0.t[2] = D_801DE638->unk30.vz;
    point = &D_801E73BC[0][0];
    step = 240;
    for (i = 0; i < FUNC_801AC73C_ROWS; i++) {
        for (j = 0; j < FUNC_801AC73C_COLUMNS; j++) {
            point->vx = D_801DE63C[j];
            point->vy = 0;
            point->vz = i * step;
            point++;
        }
    }
    point = &D_801E73BC[0][0];
    out = &D_801E75DC[0][0];
    effectMatrixIdentity(&mtx);
    effectMatrixRotZ(&mtx, 0);
    for (i = 0; i < FUNC_801AC73C_ROWS; i++) {
        for (j = 0; j < FUNC_801AC73C_COLUMNS; j++) {
            ApplyMatrixSV(&mtx, point, out);
            out->vy += D_801DE644[i];
            point++;
            out++;
        }
    }
    point = &D_801E73BC[0][0];
    out = &D_801E77FC[0][0];
    effectMatrixIdentity(&mtx);
    effectMatrixRotZ(&mtx, 1024);
    for (i = 0; i < FUNC_801AC73C_ROWS; i++) {
        for (j = 0; j < FUNC_801AC73C_COLUMNS; j++) {
            ApplyMatrixSV(&mtx, point, out);
            out->vy += D_801DE644[i] * D_801DE638->unk20.vz / 4096;
            point++;
            out++;
        }
    }
}

void func_801ACADC(SVECTOR *arg0, s16 arg1) {
    MATRIX mtx;
    SVECTOR pos;
    SVECTOR unused; // never used, but the frame only has the original's size with it

    pos.vx = 0;
    pos.vy = D_801DE644[arg1] * D_801DE638->unk20.vz / 4096;
    pos.vz = arg1 * 240;
    effectMatrixIdentity(&mtx);
    mtx = D_801DE638->unk0;
    ScaleMatrix(&mtx, &D_801DE638->unk20);
    ApplyMatrixSV(&mtx, &pos, arg0);
    arg0->vx += D_801DE638->unk30.vx;
    arg0->vy += D_801DE638->unk30.vy;
    arg0->vz += D_801DE638->unk30.vz;
}

static void func_801ACC18(SVECTOR *arg0) {
    MATRIX mtx;
    CVECTOR colour;
    CVECTOR step;
    s32 depth;
    u32 *ot = (u32 *)D_800FA5E8;
    POLY_G4 *poly = (POLY_G4 *)D_800FA5F0;
    CVECTOR *shade = D_801E7A1C[D_801DE638->unk50];
    s32 i;
    s32 j;

    colour.r = 0;
    colour.g = 0;
    colour.b = 0;
    step.r = 6;
    step.g = 0;
    step.b = 2;
    for (i = D_801DE638->unk50; i < D_801DE638->unk52 + 1; i++) {
        for (j = 0; j < FUNC_801AC73C_COLUMNS; j++) {
            if (j == 0 || j == FUNC_801AC73C_COLUMNS - 1) {
                shade->r = 0;
                shade->g = 0;
                shade->b = 0;
            } else {
                *shade = colour;
            }
            shade++;
        }
        colour.r += step.r;
        colour.g += step.g;
        colour.b += step.b;
    }
    mtx = D_801DE638->unk0;
    ScaleMatrix(&mtx, &D_801DE638->unk20);
    gte_MulMatrix0(&D_800F02C8, &mtx, &mtx);
    gte_SetTransMatrix(&D_800F02C8);
    gte_ldlv0(mtx.t);
    gte_rt();
    gte_stlvnl(mtx.t);
    gte_SetRotMatrix(&mtx);
    gte_SetTransMatrix(&mtx);
    shade = D_801E7A1C[D_801DE638->unk50];
    arg0 += D_801DE638->unk50 * FUNC_801AC73C_COLUMNS;
    for (i = D_801DE638->unk50; i < D_801DE638->unk52; i++) {
        for (j = 0; j < FUNC_801AC73C_COLUMNS - 1; j++) {
            setPolyG4(poly);
            setcode(poly, 0x3A);
            gte_ldv3(&arg0[0], &arg0[1], &arg0[4]);
            gte_rtpt();
            gte_stsxy3_ft3(poly);
            gte_ldv0(&arg0[5]);
            gte_rtps();
            gte_stsxy(&poly->x3);
            poly->r0 = shade[0].r;
            poly->g0 = shade[0].g;
            poly->b0 = shade[0].b;
            poly->r1 = shade[1].r;
            poly->g1 = shade[1].g;
            poly->b1 = shade[1].b;
            poly->r2 = shade[4].r;
            poly->g2 = shade[4].g;
            poly->b2 = shade[4].b;
            poly->r3 = shade[5].r;
            poly->g3 = shade[5].g;
            poly->b3 = shade[5].b;
            gte_avsz4();
            gte_stotz(&depth);
            depth >>= 2;
            addPrim(&ot[depth], poly);
            poly++;
            arg0++;
            shade++;
        }
        arg0++;
        shade++;
    }
    D_800FA5F0 = (s32)poly;
}

s32 func_801AD124(void) {
    if (D_801DE674[D_801DE638->unk54 * 2] == D_801DE674_END) {
        return 0;
    }
    D_801DE638->unk50 = D_801DE674[D_801DE638->unk54 * 2];
    D_801DE638->unk52 = D_801DE674[D_801DE638->unk54 * 2 + 1];
    func_801ACC18(&D_801E75DC[0][0]);
    func_801ACC18(&D_801E77FC[0][0]);
    D_801DE638->unk54++;
    return 1;
}
