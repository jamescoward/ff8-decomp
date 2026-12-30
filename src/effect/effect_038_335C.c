/**
 * @file effect_038_335C.c
 * @brief Quake
 */

#include "common.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/libgte.h"
#include "psxsdk/inline_c.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "effect/lib/common.h"
#include "effect/effect_038_335C.h"
#include "effect/effect_038_67C0.h"

LINE_F2 *func_801A335C(LINE_F2 *arg0) {
    POLY_FT4 *poly = (POLY_FT4 *)arg0 - 1;
    LINE_F2 *line;
    u32 *ot = D_800FA5E8->ot;

    line = &arg0[0];
    setLineF2(line);
    setRGB0(line, 255, 0, 0);
    line->x0 = poly->x0;
    line->y0 = poly->y0;
    line->x1 = poly->x1;
    line->y1 = poly->y1;
    AddPrim(ot, line);
    line = &arg0[1];
    setLineF2(line);
    setRGB0(line, 255, 0, 0);
    line->x0 = poly->x1;
    line->y0 = poly->y1;
    line->x1 = poly->x3;
    line->y1 = poly->y3;
    AddPrim(ot, line);
    line = &arg0[2];
    setLineF2(line);
    setRGB0(line, 255, 0, 0);
    line->x0 = poly->x3;
    line->y0 = poly->y3;
    line->x1 = poly->x2;
    line->y1 = poly->y2;
    AddPrim(ot, line);
    line = &arg0[3];
    setLineF2(line);
    setRGB0(line, 255, 0, 0);
    line->x0 = poly->x2;
    line->y0 = poly->y2;
    line->x1 = poly->x0;
    line->y1 = poly->y0;
    AddPrim(ot, line);
    return &arg0[4];
}

s16 func_801A34F0(s16 arg0, s16 arg1) {
    s16 x = arg0 * -1;

    if (x <= -D_801B1832) {
        x = -D_801B1832;
    } else if (x >= D_801B1832 - 1) {
        x = D_801B1832 - 1;
    }
    x = (s16)(x + D_801B1832) / (D_801B1832 / 16);
    arg1 -= D_801B1830;
    if (arg1 <= -D_801B1834) {
        arg1 = -D_801B1834;
    } else if (arg1 >= D_801B1834 - 1) {
        arg1 = D_801B1834 - 1;
    }
    arg1 = (s16)(arg1 + D_801B1834) / (D_801B1834 / 16);
    return D_801A9FB4[arg1][x];
}

static s16 func_801A3674(s16 arg0, s16 arg1) {
    s16 x = arg0 * -1;

    if (x <= -D_801B1832) {
        x = -D_801B1832;
    } else if (x >= D_801B1832 - 1) {
        x = D_801B1832 - 1;
    }
    x = (s16)(x + D_801B1832) / (D_801B1832 / 16);
    arg1 -= D_801B1830;
    if (arg1 <= -D_801B1834) {
        arg1 = -D_801B1834;
    } else if (arg1 >= D_801B1834 - 1) {
        arg1 = D_801B1834 - 1;
    }
    arg1 = (s16)(arg1 + D_801B1834) / (D_801B1834 / 16);
    return D_801AA3B4[arg1][x];
}

LINE_F2 *func_801A37F8(LINE_F2 *arg0) {
    POLY_FT3 *poly = (POLY_FT3 *)arg0 - 1;
    LINE_F2 *line;
    u32 *ot = D_800FA5E8->ot;

    line = &arg0[0];
    setLineF2(line);
    setRGB0(line, 255, 0, 0);
    line->x0 = poly->x0;
    line->y0 = poly->y0;
    line->x1 = poly->x1;
    line->y1 = poly->y1;
    AddPrim(ot, line);
    line = &arg0[1];
    setLineF2(line);
    setRGB0(line, 255, 0, 0);
    line->x0 = poly->x1;
    line->y0 = poly->y1;
    line->x1 = poly->x2;
    line->y1 = poly->y2;
    AddPrim(ot, line);
    line = &arg0[2];
    setLineF2(line);
    setRGB0(line, 255, 0, 0);
    line->x0 = poly->x2;
    line->y0 = poly->y2;
    line->x1 = poly->x0;
    line->y1 = poly->y0;
    AddPrim(ot, line);
    return &arg0[3];
}

static void func_801A3940(s16 arg0, SVECTOR *arg1, func_801A3940_arg2 *arg2) {
    D_801B177C_entry *cell = &D_801B177C[arg0];
    s32 v0;
    s32 v1;
    s32 v2;
    s32 v3;

    cell->unk6E = 2;
    v0 = arg2->unk00[0] & EFFECT_MESH_INDEX_MASK;
    v1 = arg2->unk00[1] & EFFECT_MESH_INDEX_MASK;
    v2 = arg2->unk00[2] & EFFECT_MESH_INDEX_MASK;
    v3 = arg2->unk00[3] & EFFECT_MESH_INDEX_MASK;
    cell->unk34[4] = arg0 + 400;
    cell->unk34[0] = D_801B1824 + v0;
    cell->unk34[1] = D_801B1824 + v1;
    cell->unk34[2] = D_801B1824 + v2;
    cell->unk34[3] = D_801B1824 + v3;
    cell->unk00[0].vx = arg1[v0].vx;
    cell->unk00[0].vy = arg1[v0].vy;
    cell->unk00[0].vz = arg1[v0].vz;
    cell->unk00[1].vx = arg1[v1].vx;
    cell->unk00[1].vy = arg1[v1].vy;
    cell->unk00[1].vz = arg1[v1].vz;
    cell->unk00[2].vx = arg1[v2].vx;
    cell->unk00[2].vy = arg1[v2].vy;
    cell->unk00[2].vz = arg1[v2].vz;
    cell->unk00[3].vx = arg1[v3].vx;
    cell->unk00[3].vy = arg1[v3].vy;
    cell->unk00[3].vz = arg1[v3].vz;
    cell->unk00[4].vx = (cell->unk00[0].vx + cell->unk00[1].vx + cell->unk00[2].vx + cell->unk00[3].vx) / 4;
    cell->unk00[4].vy = (cell->unk00[0].vy + cell->unk00[1].vy + cell->unk00[2].vy + cell->unk00[3].vy) / 4;
    cell->unk00[4].vz = (cell->unk00[0].vz + cell->unk00[1].vz + cell->unk00[2].vz + cell->unk00[3].vz) / 4;
    cell->unk64[0] = arg2->unk08;
    cell->unk69[0] = arg2->unk09;
    cell->unk64[1] = arg2->unk0C;
    cell->unk69[1] = arg2->unk0D;
    cell->unk64[2] = arg2->unk10;
    cell->unk69[2] = arg2->unk11;
    cell->unk64[3] = arg2->unk12;
    cell->unk69[3] = arg2->unk13;
    cell->unk64[4] = (cell->unk64[0] + cell->unk64[1] + cell->unk64[2] + cell->unk64[3]) / 4;
    cell->unk69[4] = (cell->unk69[0] + cell->unk69[1] + cell->unk69[2] + cell->unk69[3]) / 4;
    cell->unk32 = arg2->unk0A;
    cell->unk30 = arg2->unk0E;
    cell->unk28.cv.r = arg2->unk14;
    cell->unk28.cv.g = arg2->unk15;
    cell->unk28.cv.b = arg2->unk16;
    cell->unk28.cv.cd = 0x24;
    cell->unk2C.cv.r = arg2->unk14 * 3 / 5;
    cell->unk2C.cv.g = arg2->unk15 * 3 / 5;
    cell->unk2C.cv.b = arg2->unk16 * 3 / 5;
    cell->unk2C.cv.cd = 0x2C;
}

static void func_801A3C44(s16 arg0, SVECTOR *arg1, func_801A3C44_arg2 *arg2) {
    D_801B177C_entry *cell = &D_801B177C[arg0];
    s32 v0;
    s32 v1;
    s32 v2;

    cell->unk6E = 1;
    v0 = arg2->unk00[0] & EFFECT_MESH_INDEX_MASK;
    v1 = arg2->unk00[1] & EFFECT_MESH_INDEX_MASK;
    v2 = arg2->unk00[2] & EFFECT_MESH_INDEX_MASK;
    cell->unk34[3] = arg0 + 400;
    cell->unk34[0] = D_801B1824 + v0;
    cell->unk34[1] = D_801B1824 + v1;
    cell->unk34[2] = D_801B1824 + v2;
    cell->unk00[0].vx = arg1[v0].vx;
    cell->unk00[0].vy = arg1[v0].vy;
    cell->unk00[0].vz = arg1[v0].vz;
    cell->unk00[1].vx = arg1[v1].vx;
    cell->unk00[1].vy = arg1[v1].vy;
    cell->unk00[1].vz = arg1[v1].vz;
    cell->unk00[2].vx = arg1[v2].vx;
    cell->unk00[2].vy = arg1[v2].vy;
    cell->unk00[2].vz = arg1[v2].vz;
    cell->unk00[3].vx = (cell->unk00[0].vx + cell->unk00[1].vx + cell->unk00[2].vx) / 3;
    cell->unk00[3].vy = (cell->unk00[0].vy + cell->unk00[1].vy + cell->unk00[2].vy) / 3;
    cell->unk00[3].vz = (cell->unk00[0].vz + cell->unk00[1].vz + cell->unk00[2].vz) / 3;
    cell->unk64[0] = arg2->unk08;
    cell->unk69[0] = arg2->unk09;
    cell->unk64[1] = arg2->unk0C;
    cell->unk69[1] = arg2->unk0D;
    cell->unk64[2] = arg2->unk06;
    cell->unk69[2] = arg2->unk07;
    cell->unk64[3] = (cell->unk64[0] + cell->unk64[1] + cell->unk64[2]) / 3;
    cell->unk69[3] = (cell->unk69[0] + cell->unk69[1] + cell->unk69[2]) / 3;
    cell->unk32 = arg2->unk0A;
    cell->unk30 = arg2->unk0E;
    cell->unk28.cv.r = arg2->unk10;
    cell->unk28.cv.g = arg2->unk11;
    cell->unk28.cv.b = arg2->unk12;
    cell->unk28.cv.cd = 0x24;
    cell->unk2C.cv.r = arg2->unk10 * 3 / 5;
    cell->unk2C.cv.g = arg2->unk11 * 3 / 5;
    cell->unk2C.cv.b = arg2->unk12 * 3 / 5;
    cell->unk2C.cv.cd = 0x2C;
}

static s32 func_801A3ECC(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6) {
    s32 found = 0;
    D_801B177C_entry *own = &D_801B177C[arg0];
    D_801B177C_entry *cell = &D_801B177C[arg1];
    s32 bit = 1 << arg6;
    s32 count;
    s32 i;
    s32 a;
    s32 b;
    s32 c;
    s16 lo;
    s16 hi;
    s16 temp;

    switch (cell->unk6E) {
    case 1:
        count = 3;
        break;
    case 2:
        count = 4;
        break;
    default:
        count = 0;
        break;
    }
    for (i = 0; i < count; i++) {
        if (arg2 != cell->unk58[i]) {
            if (cell->unk6E == 1) {
                switch (i) {
                case 0:
                default:
                    a = 0;
                    b = 1;
                    c = 3;
                    break;
                case 1:
                    a = 1;
                    b = 2;
                    c = 3;
                    break;
                case 2:
                    a = 2;
                    b = 0;
                    c = 3;
                    break;
                }
            } else {
                switch (i) {
                case 0:
                default:
                    a = 0;
                    b = 1;
                    c = 4;
                    break;
                case 1:
                    a = 1;
                    b = 3;
                    c = 4;
                    break;
                case 2:
                    a = 3;
                    b = 2;
                    c = 4;
                    break;
                case 3:
                    a = 2;
                    b = 0;
                    c = 4;
                    break;
                }
            }
            lo = cell->unk34[a];
            hi = cell->unk34[b];
            if (hi < lo) {
                temp = lo;
                lo = hi;
                hi = temp;
            }
            if (arg3 == lo && arg4 == hi) {
                own->unk60[arg5] |= bit;
                cell->unk60[i] |= 1;
                found = 1;
            }
            lo = cell->unk34[b];
            hi = cell->unk34[c];
            if (hi < lo) {
                temp = lo;
                lo = hi;
                hi = temp;
            }
            if (arg3 == lo && arg4 == hi) {
                own->unk60[arg5] |= bit;
                cell->unk60[i] |= 2;
                found = 1;
            }
            lo = cell->unk34[c];
            hi = cell->unk34[a];
            if (hi < lo) {
                temp = lo;
                lo = hi;
                hi = temp;
            }
            if (arg3 == lo && arg4 == hi) {
                own->unk60[arg5] |= bit;
                cell->unk60[i] |= 4;
                found = 1;
            }
        }
    }
    return found;
}

static void func_801A41BC(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    D_801B177C_entry *cell = &D_801B177C[arg0];
    s32 bit = 1 << arg4;
    s16 count1 = D_801B1780[cell->unk34[arg1]].unk2;
    s16 count2 = D_801B1780[cell->unk34[arg2]].unk2;
    s16 lo;
    s16 hi;
    s16 temp;
    s16 inner;
    s16 tile;
    s32 i;

    if (count1 < 2 || count2 < 2 || (cell->unk60[arg3] & bit)) {
        return;
    }
    tile = cell->unk58[arg3];
    lo = cell->unk34[arg1];
    hi = cell->unk34[arg2];
    if (hi < lo) {
        temp = lo;
        lo = hi;
        hi = temp;
    }
    if (cell->unk6E == 1 && hi == 3) {
        inner = 1;
    } else if (cell->unk6E == 2 && hi == 4) {
        inner = 1;
    } else {
        inner = 0;
    }
    if (inner == 1) {
        func_801A3ECC(arg0, arg0, tile, lo, hi, arg3, arg4);
        return;
    }
    for (i = 0; i < D_801B182E; i++) {
        if (func_801A3ECC(arg0, i, tile, lo, hi, arg3, arg4) == 1) {
            break;
        }
    }
}

static void func_801A43F4(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    s32 turn = arg0 % 16;

    if (D_801B183E == turn) {
        func_801A41BC(arg0, arg3, arg2, arg1, 0);
        func_801A41BC(arg0, arg4, arg3, arg1, 1);
        func_801A41BC(arg0, arg2, arg4, arg1, 2);
    }
}

static void func_801A44E0(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    D_801B177C_entry *cell = &D_801B177C[arg0];
    s16 x = (cell->unk00[arg2].vx + cell->unk00[arg3].vx + cell->unk00[arg4].vx) / 3;
    s16 z = (cell->unk00[arg2].vz + cell->unk00[arg3].vz + cell->unk00[arg4].vz) / 3;
    s16 tile;
    u16 bit;
    s32 index;
    s32 i;

    tile = cell->unk58[arg1] = func_801A34F0(x, z);
    cell->unk5C[arg1] = func_801A3674(x, z);
    for (i = 0; i < 5; i++) {
        bit = 1 << tile;
        index = cell->unk34[arg2];
        if (!(D_801B1780[index].unk0 & bit)) {
            D_801B1780[index].unk0 |= bit;
            D_801B1780[index].unk2++;
        }
        index = cell->unk34[arg3];
        if (!(D_801B1780[index].unk0 & bit)) {
            D_801B1780[index].unk0 |= bit;
            D_801B1780[index].unk2++;
        }
        index = cell->unk34[arg4];
        if (!(D_801B1780[index].unk0 & bit)) {
            D_801B1780[index].unk0 |= bit;
            D_801B1780[index].unk2++;
        }
    }
}

static inline s16 func_801A46FC_offscreen(POLY_FT4 *prim) {
    s32 result = 1;

    if ((prim->x0 > 0 && prim->x0 < 320) || (prim->x1 > 0 && prim->x1 < 320) ||
        (prim->x2 > 0 && prim->x2 < 320) || (prim->x3 > 0 && prim->x3 < 320) ||
        (prim->y0 > 0 && prim->y0 < 240) || (prim->y1 > 0 && prim->y1 < 240) ||
        (prim->y2 > 0 && prim->y2 < 240) || (prim->y3 > 0 && prim->y3 < 240)) {
        result = 0;
    }
    return result;
}

static void *func_801A46FC(D_801B177C_entry *arg0, void *arg1, SVECTOR *arg2, SVECTOR *arg3, s16 arg4, s16 arg5,
                           s16 arg6, s16 arg7) {
    POLY_FT4 *prim = arg1;
    u32 *ot = D_800FA5E8->ot;
    SVECTOR v[4];
    MATRIX m;
    MATRIX *mp;
    SVECTOR offset;
    SVECTOR out;
    POLY_FT4 *src;
    s32 nclip;
    u32 otz;

    if (D_801B1828 > arg0->unk5C[arg6]) {
        v[0] = v[1] = *arg2;
        v[2] = v[3] = *arg3;
        // The match needs the matrix read through a pointer.
    mp = &m;
        effectMatrixIdentity(mp);
        effectMatrixRotY(mp, ratan2(arg2->vx - arg3->vx, arg2->vz - arg3->vz) & 0xFFF);
        gte_SetRotMatrix(&D_800F02C8);
        gte_SetTransMatrix(&D_800F02C8);
        offset.vx = -0xC0;
        offset.vy = 0;
        offset.vz = 0;
        gte_SetLightMatrix(mp);
        gte_ldbkdir(mp->t[0], mp->t[1], mp->t[2]);
        gte_ldv0(&offset);
        gte_mvmva(1, 1, 0, 1, 0);
        gte_stsv(&out);
        v[0].vx += out.vx;
        v[0].vz += out.vz;
        v[1].vx -= out.vx;
        v[1].vz -= out.vz;
        v[2].vx += out.vx;
        v[2].vz += out.vz;
        v[3].vx -= out.vx;
        v[3].vz -= out.vz;
        gte_ldv3(&v[0], &v[1], &v[2]);
        gte_rtpt();
        gte_nclip();
        gte_stopz(&nclip);
        if (nclip > 0) {
            src = &D_801B1754;
            gte_stsxy3_ft3(prim);
            gte_ldv0(&v[3]);
            gte_rtps();
            gte_stsxy(&prim->x3);
            if (!func_801A46FC_offscreen(prim)) {
                gte_avsz4();
                gte_stotz(&otz);
                *(u32 *)prim = *(u32 *)src;
                otz >>= 2;
                prim->code = src->code;
                *(u32 *)&prim->u0 = *(u32 *)&src->u0;
                *(u32 *)&prim->u1 = *(u32 *)&src->u1;
                *(u32 *)&prim->u2 = *(u32 *)&src->u2;
                *(u32 *)&prim->u3 = *(u32 *)&src->u3;
                prim->clut = 0x3C54;
                prim->r0 = prim->g0 = prim->b0 = D_801A9FA4[arg0->unk40[arg6][arg7]];
                addPrim(&ot[otz], prim);
                prim++;
            }
        }
    }
    return prim;
}

static void *func_801A4BD0(D_801B177C_entry *arg0, void *arg1, SVECTOR *arg2, SVECTOR *arg3, s16 arg4, s16 arg5,
                           s16 arg6, s16 arg7) {
    POLY_FT4 *prim = arg1;
    u32 *ot = D_800FA5E8->ot;
    SVECTOR v[4];
    POLY_FT4 *src;
    s32 nclip;
    u32 otz;

    if (D_801B182A == 0) {
        return prim;
    }
    if (arg0->unk40[arg6][arg7] > 12) {
        return prim;
    }
    v[0] = v[2] = *arg2;
    v[1] = v[3] = *arg3;
    v[0].vy += D_801A9F88[arg0->unk40[arg6][arg7]];
    v[1].vy += D_801A9F88[arg0->unk40[arg6][arg7]];
    arg0->unk40[arg6][arg7]++;
    gte_ldv3(&v[0], &v[1], &v[2]);
    gte_rtpt();
    gte_nclip();
    gte_stopz(&nclip);
    if (nclip > 0) {
        gte_stsxy3_ft3(prim);
        gte_ldv0(&v[3]);
        gte_rtps();
        gte_stsxy(&prim->x3);
        if (!func_801A46FC_offscreen(prim)) {
            src = &D_801B1724;
            gte_avsz4();
            gte_stotz(&otz);
            *(u32 *)prim = *(u32 *)src;
            otz >>= 2;
            prim->code = src->code;
            *(u32 *)&prim->u0 = *(u32 *)&src->u0;
            *(u32 *)&prim->u1 = *(u32 *)&src->u1;
            *(u32 *)&prim->u2 = *(u32 *)&src->u2;
            *(u32 *)&prim->u3 = *(u32 *)&src->u3;
            prim->r0 = prim->g0 = prim->b0 = D_801A9FA4[arg0->unk40[arg6][arg7]];
            addPrim(&ot[otz], prim);
            prim++;
            if (D_801B171E < 90) {
                func_801A80E0(&v[0], &v[2], &arg0->unk4C[arg6][arg7]);
            }
        }
    }
    return prim;
}

static void *func_801A4F8C(D_801B177C_entry *arg0, void *arg1, u32 *arg2, SVECTOR *arg3, SVECTOR *arg4, s16 arg5,
                           s16 arg6, s16 arg7) {
    POLY_FT4 *prim = arg1;
    func_801A4F8C_work *work = func_800B3698(sizeof(func_801A4F8C_work));
    s32 nclip;
    u32 otz;

    work->unk00[0] = work->unk00[2] = *arg3;
    work->unk00[1] = work->unk00[3] = *arg4;
    work->unk00[2].vy += 0x10;
    work->unk00[2].vy -= arg7;
    work->unk00[3].vy += 0x10;
    work->unk00[3].vy -= arg7;
    gte_ldv3(&work->unk00[0], &work->unk00[1], &work->unk00[2]);
    gte_rtpt();
    gte_nclip();
    gte_stopz(&nclip);
    if (nclip > 0) {
        gte_stsxy3_ft3(prim);
        gte_ldv0(&work->unk00[3]);
        gte_rtps();
        gte_stsxy(&prim->x3);
        if (!func_801A46FC_offscreen(prim)) {
            gte_avsz4();
            gte_stotz(&otz);
            otz >>= 2;
            setPolyFT4(prim);
            prim->u0 = prim->u2 = arg0->unk64[arg5];
            prim->v0 = prim->v2 = arg0->unk69[arg5];
            prim->u1 = prim->u3 = arg0->unk64[arg6];
            prim->v1 = prim->v3 = arg0->unk69[arg6];
            prim->clut = arg0->unk32;
            prim->tpage = arg0->unk30;
            *(u32 *)&prim->r0 = arg0->unk2C.word;
            addPrim(&arg2[otz], prim);
            prim++;
        }
    }
    func_800B36B8(sizeof(func_801A4F8C_work));
    return prim;
}

static inline s16 func_801A52F0_offscreen(POLY_FT3 *prim) {
    s32 result = 1;

    if ((prim->x0 > 0 && prim->x0 < 320) || (prim->x1 > 0 && prim->x1 < 320) ||
        (prim->x2 > 0 && prim->x2 < 320) || (prim->y0 > 0 && prim->y0 < 240) ||
        (prim->y1 > 0 && prim->y1 < 240) || (prim->y2 > 0 && prim->y2 < 240)) {
        result = 0;
    }
    return result;
}

static void *func_801A52F0(s16 arg0, s16 arg1, void *arg2, SVECTOR *arg3, s16 arg4, s16 arg5, s16 arg6) {
    POLY_FT3 *prim = arg2;
    D_801B177C_entry *cell = &D_801B177C[arg0];
    u32 *ot = D_800FA5E8->ot;
    s16 height = 0;
    func_801A52F0_work *work = func_800B3698(sizeof(func_801A52F0_work));
    s32 nclip;
    u32 otz;

    if (D_801B1826 >= 3) {
        work->unk00[0] = cell->unk00[arg4];
        work->unk00[1] = cell->unk00[arg5];
        work->unk00[2] = cell->unk00[arg6];
        height = D_801B1784[cell->unk58[arg1]].unk2;
        work->unk00[0].vy += height;
        work->unk00[1].vy += height;
        work->unk00[2].vy += height;
    }
    if (D_801B1826 >= 5) {
        gte_ldv3(&work->unk00[0], &work->unk00[1], &work->unk00[2]);
        gte_rtpt();
        gte_nclip();
        gte_stopz(&nclip);
        if (nclip > 0) {
            gte_stsxy3_ft3(prim);
            if (!func_801A52F0_offscreen(prim)) {
                gte_avsz3();
                gte_stotz(&otz);
                otz >>= 2;
                setPolyFT3(prim);
                prim->u0 = cell->unk64[arg4];
                prim->v0 = cell->unk69[arg4];
                prim->u1 = cell->unk64[arg5];
                prim->v1 = cell->unk69[arg5];
                prim->u2 = cell->unk64[arg6];
                prim->v2 = cell->unk69[arg6];
                prim->clut = cell->unk32;
                prim->tpage = cell->unk30;
                *(u32 *)&prim->r0 = cell->unk28.word;
                addPrim(&ot[otz], prim);
                prim++;
            }
        }
    }
    if (D_801B1826 >= 5) {
        if (cell->unk60[arg1] & 1) {
            prim = func_801A4F8C(cell, prim, ot, &work->unk00[1], &work->unk00[0], arg5, arg4, height);
        }
        if (cell->unk60[arg1] & 2) {
            prim = func_801A4F8C(cell, prim, ot, &work->unk00[2], &work->unk00[1], arg6, arg5, height);
        }
        if (cell->unk60[arg1] & 4) {
            prim = func_801A4F8C(cell, prim, ot, &work->unk00[0], &work->unk00[2], arg4, arg6, height);
        }
    }
    if (D_801B1826 == 3 || D_801B1826 == 4) {
        if (cell->unk60[arg1] & 1) {
            prim = func_801A46FC(cell, prim, &work->unk00[1], &work->unk00[0], arg5, arg4, arg1, 0);
        }
        if (cell->unk60[arg1] & 2) {
            prim = func_801A46FC(cell, prim, &work->unk00[2], &work->unk00[1], arg6, arg5, arg1, 1);
        }
        if (cell->unk60[arg1] & 4) {
            prim = func_801A46FC(cell, prim, &work->unk00[0], &work->unk00[2], arg4, arg6, arg1, 2);
        }
    }
    if (D_801B1826 == 4) {
        if (cell->unk60[arg1] & 1) {
            prim = func_801A4BD0(cell, prim, &work->unk00[1], &work->unk00[0], arg5, arg4, arg1, 0);
        }
        if (cell->unk60[arg1] & 2) {
            prim = func_801A4BD0(cell, prim, &work->unk00[2], &work->unk00[1], arg6, arg5, arg1, 1);
        }
        if (cell->unk60[arg1] & 4) {
            prim = func_801A4BD0(cell, prim, &work->unk00[0], &work->unk00[2], arg4, arg6, arg1, 2);
        }
    }
    func_800B36B8(sizeof(func_801A52F0_work));
    return prim;
}

static void func_801A5A10(D_801B1784_entry *arg0) {
    arg0->unkA = 0;
    arg0->unk2 = 0;
    arg0->unk4 = 0;
    arg0->unkC = 0;
    switch (arg0->unk0) {
    case 0:
        arg0->unk6 = 0;
        arg0->unk8 = 0;
        break;
    case 6:
    case 9:
        arg0->unk6 = (rand() & 0x7F) + 0x100;
        arg0->unk8 = (rand() & 0x3FF) + 0x400;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 7:
    case 8:
        arg0->unk6 = (rand() & 0x7F) + 0x100;
        arg0->unk8 = (rand() & 0x3FF) + 0x100;
        break;
    case 5:
        arg0->unk6 = (rand() & 0x7F) + 0x100;
        arg0->unk8 = (rand() & 0xFF) + 0x100;
        break;
    }
}

static void func_801A5AE4(void) {
    D_801B1784_entry *entry = D_801B1784;
    s32 i;

    for (i = 0; i < D_801B1784_COUNT; i++, entry++) {
        entry->unk0 = i;
        func_801A5A10(entry);
    }
}

static void func_801A5B34(void) {
    D_801B1784_entry *entry = D_801B1784;
    s32 i;

    for (i = 0; i < D_801B1784_COUNT; i++) {
        switch (entry->unkA) {
        case 0:
            entry->unk4 += entry->unk6;
            if (entry->unk4 > 0x400) {
                entry->unk4 = 0x400;
                entry->unkA++;
            }
            entry->unk2 = -(rsin(entry->unk4) * entry->unk8) / 4096;
            break;
        case 1:
            entry->unkC += 0x60;
            entry->unk2 += entry->unkC;
            if (entry->unk2 >= 0) {
                func_801A5A10(entry);
            }
            break;
        }
        entry++;
    }
}

static s32 func_801A5C40(void) {
    s32 done = 1;
    D_801B1784_entry *entry = D_801B1784;
    s32 i;

    for (i = 0; i < D_801B1784_COUNT; i++, entry++) {
        if (entry->unk2 != 0) {
            entry->unkC += 0x60;
            entry->unk2 += entry->unkC;
            if (entry->unk2 >= 0) {
                entry->unk2 = 0;
            } else {
                done = 0;
            }
        }
    }
    return done;
}

void *func_801A5CA8(EffectMesh *arg0, func_800BB1B4_arg1 *arg1, void *arg2) {
    func_801A5CA8_work *work;
    void *prim;
    SVECTOR *buffer;
    EffectJoint *joints;
    u32 *offsets;
    s32 count;
    s16 cell;
    MATRIX *m;
    SVECTOR *verts;
    s16 *stream;
    func_801A3C44_arg2 *tri;
    func_801A3940_arg2 *quad;
    s32 groups;
    s32 n;
    s32 i;
    s32 j;
    s32 k;
    s32 triCount;
    s32 quadCount;
    s32 amount;

    prim = arg2;
    joints = arg0->skeleton->joints;
    offsets = arg0->parts;
    buffer = (SVECTOR *)arg1->unk04;
    cell = 0;
    count = *offsets;
    work = func_800B3698(sizeof(func_801A5CA8_work));
    offsets++;
    work->unk08 = -1;
    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    for (i = 0; i < count; i++) {
        verts = buffer;
        stream = (s16 *)((u8 *)arg0->parts + *offsets++);
        if ((work->unk08 >> i) & 1) {
            n = 0;
            groups = *stream++;
            for (j = 0; j < groups; j++) {
                if (D_801B1826 == 0) {
                    m = &joints[*stream++].mtx;
                    gte_SetLightMatrix(m);
                    gte_ldbkdir(m->t[0], m->t[1], m->t[2]);
                    n = *stream++;
                    for (k = 0; k < n; k++) {
                        work->unk00.vx = *stream++;
                        work->unk00.vy = *stream++;
                        work->unk00.vz = *stream++;
                        gte_ldv0(&work->unk00);
                        gte_mvmva(1, 1, 0, 1, 0);
                        gte_stsv(&work->unk00);
                        verts->vx = work->unk00.vx;
                        verts->vy = work->unk00.vy;
                        verts->vz = work->unk00.vz;
                        verts++;
                    }
                } else {
                    stream++;
                    n = *stream++;
                    stream += n * 3;
                }
            }
            // The address is rounded up as an integer; pointers are 32 bits wide here.
            stream = (s16 *)(((u32)stream + 3) & ~3);
            stream += 2;
            D_801B1824 = n;
            triCount = *stream++;
            quadCount = *stream++;
            stream += 2;
            verts = buffer;
            tri = (func_801A3C44_arg2 *)stream;
            for (j = 0; j < triCount; j++) {
                cell++;
                if (D_801B1826 == 0) {
                    func_801A3C44(cell, verts, tri);
                    func_801A44E0(cell, 0, 0, 1, 3);
                    func_801A44E0(cell, 1, 1, 2, 3);
                    func_801A44E0(cell, 2, 2, 0, 3);
                } else if (D_801B1826 == 1) {
                    func_801A43F4(cell, 0, 0, 1, 3);
                    func_801A43F4(cell, 1, 1, 2, 3);
                    func_801A43F4(cell, 2, 2, 0, 3);
                }
                prim = func_801A52F0(cell, 0, prim, verts, 0, 1, 3);
                prim = func_801A52F0(cell, 1, prim, verts, 1, 2, 3);
                prim = func_801A52F0(cell, 2, prim, verts, 2, 0, 3);
                tri++;
            }
            quad = (func_801A3940_arg2 *)tri;
            for (j = 0; j < quadCount; j++) {
                cell++;
                if (D_801B1826 == 0) {
                    func_801A3940(cell, verts, quad);
                    func_801A44E0(cell, 0, 0, 1, 4);
                    func_801A44E0(cell, 1, 1, 3, 4);
                    func_801A44E0(cell, 2, 3, 2, 4);
                    func_801A44E0(cell, 3, 2, 0, 4);
                } else if (D_801B1826 == 1) {
                    func_801A43F4(cell, 0, 0, 1, 4);
                    func_801A43F4(cell, 1, 1, 3, 4);
                    func_801A43F4(cell, 2, 3, 2, 4);
                    func_801A43F4(cell, 3, 2, 0, 4);
                }
                prim = func_801A52F0(cell, 0, prim, verts, 0, 1, 4);
                prim = func_801A52F0(cell, 1, prim, verts, 1, 3, 4);
                prim = func_801A52F0(cell, 2, prim, verts, 3, 2, 4);
                prim = func_801A52F0(cell, 3, prim, verts, 2, 0, 4);
                quad++;
            }
        }
    }
    func_800B36B8(sizeof(func_801A5CA8_work));
    switch (D_801B1826) {
    case 0:
        D_801B182E = cell;
        D_801B183E = 0;
        D_801B1826 = 1;
        break;
    case 1:
        D_801B183E++;
        if (D_801B183E > 16) {
            D_801B1826 = 2;
        }
        break;
    case 2:
        if (D_801B1840 == 1) {
            D_801B1826 = 3;
        }
        break;
    case 3:
        D_801B1828++;
        if (D_801B1828 > 13) {
            D_801B1826 = 4;
        }
        break;
    case 4:
        D_801B182A++;
        if (D_801B182A > 12) {
            func_801A5AE4();
            D_801B1826 = 5;
        }
        break;
    case 5:
        D_800EF738[1].unk001_1 = 0;
        func_801A5B34();
        D_801B182C++;
        if (D_801B182C > 40) {
            D_801B1826 = 6;
        }
        if (D_801B1718 < 30) {
            func_801A729C();
            func_801A729C();
            func_801A729C();
            func_801A729C();
            func_801A729C();
            func_801A729C();
        }
        if (D_801B171A < 10) {
            if (D_801B182C < 34) {
                amount = 6;
            } else if (D_801B182C < 37) {
                amount = 5;
            } else {
                amount = 4;
            }
            func_801A7C1C(amount);
        }
        if (D_801B171C < 13) {
            func_801A7D94();
        }
        break;
    case 6:
        if (func_801A5C40() == 1) {
            D_800EF738[1].unk001_1 = 1;
            D_801B1826 = 7;
        }
        break;
    case 7:
        break;
    }
    return prim;
}

void func_801A6538(EffectEntity *entity) {
    s32 i;
    s32 size;
    u8 *p;

    D_801B1714 = entity;
    if (entity->unk02D < 3) {
        D_801B1720 = 1;
    } else {
        D_801B1720 = 0;
    }
    D_801B1830 = 0;
    D_801B1832 = 0x2000;
    D_801B1834 = 0x2000;
    D_801B1836 = -D_801B1832;
    D_801B1838 = D_801B1832;
    D_801B183A = -D_801B1834;
    D_801B183C = -D_801B183A;
    D_801B1826 = 0;
    D_801B1840 = 0;
    D_801B1828 = 0;
    D_801B182A = 0;
    D_801B182C = 0;
    D_801B1718 = 0;
    D_801B171A = 0;
    D_801B171C = 0;
    D_801B171E = 0;
    p = (u8 *)D_801B177C;
    size = D_801B177C_COUNT * sizeof(D_801B177C_entry);
    for (i = 0; i < size; i++) {
        *p++ = 0;
    }
    p = (u8 *)D_801B1780;
    size = D_801B1780_COUNT * sizeof(D_801B1780_entry);
    for (i = 0; i < size; i++) {
        *p++ = 0;
    }
    setPolyFT4(&D_801B1754);
    D_801B1754.u2 = 0;
    D_801B1754.u0 = 0;
    D_801B1754.v1 = 0;
    D_801B1754.v0 = 0;
    D_801B1754.u3 = 31;
    D_801B1754.u1 = 31;
    D_801B1754.v3 = 127;
    D_801B1754.v2 = 127;
    setSemiTrans(&D_801B1754, 1);
    D_801B1754.tpage = 0xB9;
    setlen(&D_801B1724, 9);
    // The match needs this code and the two 255s below computed from values set before.
    D_801B1724.code = D_801B1754.code & ~2;
    D_801B1724.u2 = 0;
    D_801B1724.u0 = 0;
    D_801B1724.v1 = 0;
    D_801B1724.v0 = 0;
    D_801B1724.u3 = 127;
    D_801B1724.u1 = 127;
    D_801B1724.v3 = D_801B1724.v1 - 1;
    D_801B1724.v2 = D_801B1724.v0 - 1;
    setSemiTrans(&D_801B1724, 1);
    D_801B1724.tpage = 0xBA;
    D_801B1724.clut = 0x3C14;
}
