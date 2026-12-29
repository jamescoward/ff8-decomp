/**
 * @file effect_119_1FD8.c
 * @brief Stop
 */
#include "common.h"
#include "effect/effect_119_1FD8.h"
#include "effect/lib/fill.h"
#include "effect/effect_119_0E24.h"
#include "effect/lib/emit.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libgpu.h"
#include "battle/bc_object14.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A370C_arg0;

extern func_801A370C_arg0 D_801E62B0;

extern EffectAnimSet *D_801E62A4;

extern D_801E62C4_Struct D_801ADC34;

extern func_800B2A84_List D_801ADC24;

extern u8 D_801ACC78[];

s32 func_801A370C(func_801A370C_arg0 *arg0);

typedef struct {
    /** 0x00 */ CVECTOR unk0;
    /** 0x04 */ s32 *unk4;
    /** 0x08 */ func_801A0020_arg1 *unk8;
    /** 0x0C */ void *unkC;
    /** 0x10 */ u32 *unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ u8 pad18[0x20 - 0x18];
    /** 0x20 */ s32 unk20;
    /** 0x24 */ s32 unk24;
    /** 0x28 */ SVECTOR unk28;
    /** 0x30 */ SVECTOR unk30[4];
} func_801A2228_arg0; /* 0x50 */

// A posed model, whose offsets of its meshes are counted from its start.
typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC[8];
} D_801A39D0_Struct;

extern D_801A39D0_Struct D_801A39D0;

// D_801A39D0.unkC[n] doesn't match, so the offset is read through a pointer.
#define D_801A39D0_PART(n) ((s32 *)((u8 *)&D_801A39D0 + *(D_801A39D0.unkC + (n))))

extern func_800B2A84_List D_801ADC14;

extern u8 D_801ADAA8[];

s32 func_801A1FD8(u8 *arg0, u8 *arg1) {
    s32 done = 1;
    s32 left;

    left = arg0[0] - arg1[0];
    if (left <= 0) {
        arg0[0] = 0;
    } else {
        arg0[0] = left;
        done = 0;
    }
    left = arg0[1] - arg1[1];
    if (left <= 0) {
        arg0[1] = 0;
    } else {
        arg0[1] = left;
        done = 0;
    }
    left = arg0[2] - arg1[2];
    if (left <= 0) {
        arg0[2] = 0;
    } else {
        arg0[2] = left;
        done = 0;
    }
    return done;
}

static void func_801A2058(func_801A0020_arg1 *arg0, s32 arg1) {
    MATRIX m;

    do {
        arg0->unk0.vx += arg0->unk8.vx;
        arg0->unk0.vy += arg0->unk8.vy;
        arg0->unk0.vz += arg0->unk8.vz;
        RotMatrix(&arg0->unk10, &m);
        m.t[0] = m.t[1] = m.t[2] = 0;
        gte_SetRotMatrix(&m);
        gte_SetTransMatrix(&m);
        gte_ldv0(&arg0->unk18[0]);
        gte_rt();
        gte_stsv(&arg0->unk18[0]);
        gte_ldv0(&arg0->unk18[1]);
        gte_rt();
        gte_stsv(&arg0->unk18[1]);
        gte_ldv0(&arg0->unk18[2]);
        gte_rt();
        gte_stsv(&arg0->unk18[2]);
        if (arg0->unk0.pad != 0) {
            gte_ldv0(&arg0->unk18[3]);
            gte_rt();
            gte_stsv(&arg0->unk18[3]);
        }
        arg0->unk8.pad += 256;
        if (arg0->unk8.pad > ONE) {
            arg0->unk8.pad = ONE;
        }
        arg0++;
    } while (--arg1 != 0);
}

static void func_801A2228(func_801A2228_arg0 *arg0) {
    EffectEmitTexTri *face;
    EffectTexTri *prim = (EffectTexTri *)arg0->unkC;
    s32 *cursor = arg0->unk4;
    s32 *next;
    u32 *ot;
    s32 count;
    s32 reject;
    s32 i;

    count = cursor[0];
    next = cursor + 1;
    arg0->unk4 = next;
    face = (EffectEmitTexTri *)next;
    for (i = 0; i < count; i++, face++) {
        arg0->unk28 = arg0->unk8->unk0;
        arg0->unk30[0] = arg0->unk8->unk18[0];
        arg0->unk30[1] = arg0->unk8->unk18[1];
        arg0->unk30[2] = arg0->unk8->unk18[2];
        arg0->unk30[0].vx += arg0->unk28.vx;
        arg0->unk30[0].vy += arg0->unk28.vy;
        arg0->unk30[0].vz += arg0->unk28.vz;
        arg0->unk30[1].vx += arg0->unk28.vx;
        arg0->unk30[1].vy += arg0->unk28.vy;
        arg0->unk30[1].vz += arg0->unk28.vz;
        arg0->unk30[2].vx += arg0->unk28.vx;
        arg0->unk30[2].vy += arg0->unk28.vy;
        arg0->unk30[2].vz += arg0->unk28.vz;
        gte_ldv3(&arg0->unk30[0], &arg0->unk30[1], &arg0->unk30[2]);
        gte_rtpt();
        setlen(prim, 7);
        prim->rgb = face->colour;
        prim->uv0.word = face->uv0;
        prim->uv1.word = face->uv1;
        prim->uv2.word = face->idx2uv2 >> 16;
        gte_stflg(&arg0->unk24);
        if (!(arg0->unk24 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
            gte_avsz3();
            reject = 0;
            if (prim->x0 >= EFFECT_EMIT_CLIP_X) {
                reject = EFFECT_CLIP_X0;
            }
            if (prim->x1 >= EFFECT_EMIT_CLIP_X) {
                reject |= EFFECT_CLIP_X1;
            }
            if (prim->x2 >= EFFECT_EMIT_CLIP_X) {
                reject |= EFFECT_CLIP_X2;
            }
            if (prim->y0 >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y0;
            }
            if (prim->y1 >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y1;
            }
            if (prim->y2 >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y2;
            }
            if ((reject & EFFECT_CLIP_TRI_X) != EFFECT_CLIP_TRI_X && (reject & EFFECT_CLIP_TRI_Y) != EFFECT_CLIP_TRI_Y) {
                gte_stotz(&arg0->unk20);
                if (arg0->unk8->unk8.pad != 0) {
                    gte_SetFarColor(arg0->unk0.r, arg0->unk0.g, arg0->unk0.b);
                    gte_ldrgb(&prim->rgb);
                    gte_lddp((u16)arg0->unk8->unk8.pad);
                    gte_dpcs();
                    gte_strgb(&prim->rgb);
                }
                ot = &arg0->unk10[arg0->unk20 >> arg0->unk14];
                addPrim(ot, prim);
                prim++;
            }
        }
        arg0->unk8++;
    }
    arg0->unk4 = (s32 *)face;
    arg0->unkC = prim;
}

static void func_801A25F4(func_801A2228_arg0 *arg0) {
    EffectEmitTexQuad *face;
    EffectTexQuad *prim = (EffectTexQuad *)arg0->unkC;
    s32 *cursor = arg0->unk4;
    s32 *next;
    u32 *ot;
    u32 uvs;
    s32 count;
    s32 reject;
    s32 i;

    count = cursor[0];
    next = cursor + 1;
    arg0->unk4 = next;
    face = (EffectEmitTexQuad *)next;
    for (i = 0; i < count; i++, face++) {
        arg0->unk28 = arg0->unk8->unk0;
        arg0->unk30[0] = arg0->unk8->unk18[0];
        arg0->unk30[1] = arg0->unk8->unk18[1];
        arg0->unk30[2] = arg0->unk8->unk18[2];
        arg0->unk30[3] = arg0->unk8->unk18[3];
        arg0->unk30[0].vx += arg0->unk28.vx;
        arg0->unk30[0].vy += arg0->unk28.vy;
        arg0->unk30[0].vz += arg0->unk28.vz;
        arg0->unk30[1].vx += arg0->unk28.vx;
        arg0->unk30[1].vy += arg0->unk28.vy;
        arg0->unk30[1].vz += arg0->unk28.vz;
        arg0->unk30[2].vx += arg0->unk28.vx;
        arg0->unk30[2].vy += arg0->unk28.vy;
        arg0->unk30[2].vz += arg0->unk28.vz;
        arg0->unk30[3].vx += arg0->unk28.vx;
        arg0->unk30[3].vy += arg0->unk28.vy;
        arg0->unk30[3].vz += arg0->unk28.vz;
        gte_ldv3(&arg0->unk30[0], &arg0->unk30[1], &arg0->unk30[2]);
        gte_rtpt();
        setlen(prim, 9);
        prim->rgb = face->colour;
        prim->uv0.word = face->uv0;
        prim->uv1.word = face->uv1;
        uvs = face->uv23;
        prim->uv2.word = uvs;
        prim->uv3.word = uvs >> 16;
        gte_stflg(&arg0->unk24);
        if (!(arg0->unk24 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
            gte_ldv0(&arg0->unk30[3]);
            gte_rtps();
            reject = 0;
            if (prim->x0 >= EFFECT_EMIT_CLIP_X) {
                reject = EFFECT_CLIP_X0;
            }
            if (prim->x1 >= EFFECT_EMIT_CLIP_X) {
                reject |= EFFECT_CLIP_X1;
            }
            if (prim->x2 >= EFFECT_EMIT_CLIP_X) {
                reject |= EFFECT_CLIP_X2;
            }
            if (prim->y0 >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y0;
            }
            if (prim->y1 >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y1;
            }
            if (prim->y2 >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y2;
            }
            gte_stsxy(&prim->x3);
            gte_avsz4();
            if (prim->x3 >= EFFECT_EMIT_CLIP_X) {
                reject |= EFFECT_CLIP_X3;
            }
            if (prim->y3 >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y3;
            }
            if ((reject & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X && (reject & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                gte_stotz(&arg0->unk20);
                if (arg0->unk8->unk8.pad != 0) {
                    gte_SetFarColor(arg0->unk0.r, arg0->unk0.g, arg0->unk0.b);
                    gte_ldrgb(&prim->rgb);
                    gte_lddp((u16)arg0->unk8->unk8.pad);
                    gte_dpcs();
                    gte_strgb(&prim->rgb);
                }
                ot = &arg0->unk10[arg0->unk20 >> arg0->unk14];
                addPrim(ot, prim);
                prim++;
            }
        }
        arg0->unk8++;
    }
    arg0->unk4 = (s32 *)face;
    arg0->unkC = prim;
}

static void func_801A2A68(func_801A2228_arg0 *arg0) {
    EffectEmitGouraudTexTri *face;
    EffectGouraudTexTri *prim = (EffectGouraudTexTri *)arg0->unkC;
    s32 *cursor = arg0->unk4;
    s32 *next;
    u32 *ot;
    s32 count;
    s32 reject;
    s32 i;

    count = cursor[0];
    next = cursor + 1;
    arg0->unk4 = next;
    face = (EffectEmitGouraudTexTri *)next;
    for (i = 0; i < count; i++, face++) {
        arg0->unk28 = arg0->unk8->unk0;
        arg0->unk30[0] = arg0->unk8->unk18[0];
        arg0->unk30[1] = arg0->unk8->unk18[1];
        arg0->unk30[2] = arg0->unk8->unk18[2];
        arg0->unk30[0].vx += arg0->unk28.vx;
        arg0->unk30[0].vy += arg0->unk28.vy;
        arg0->unk30[0].vz += arg0->unk28.vz;
        arg0->unk30[1].vx += arg0->unk28.vx;
        arg0->unk30[1].vy += arg0->unk28.vy;
        arg0->unk30[1].vz += arg0->unk28.vz;
        arg0->unk30[2].vx += arg0->unk28.vx;
        arg0->unk30[2].vy += arg0->unk28.vy;
        arg0->unk30[2].vz += arg0->unk28.vz;
        gte_ldv3(&arg0->unk30[0], &arg0->unk30[1], &arg0->unk30[2]);
        gte_rtpt();
        setlen(prim, 9);
        prim->rgb0 = face->colour0;
        prim->uv0.word = face->uv0;
        prim->uv1.word = face->uv1;
        prim->uv2.word = face->idx2uv2 >> 16;
        gte_stflg(&arg0->unk24);
        if (!(arg0->unk24 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
            gte_avsz3();
            reject = 0;
            if (prim->x0 >= EFFECT_EMIT_CLIP_X) {
                reject = EFFECT_CLIP_X0;
            }
            if (prim->x1 >= EFFECT_EMIT_CLIP_X) {
                reject |= EFFECT_CLIP_X1;
            }
            if (prim->x2 >= EFFECT_EMIT_CLIP_X) {
                reject |= EFFECT_CLIP_X2;
            }
            if (prim->y0 >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y0;
            }
            if (prim->y1 >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y1;
            }
            if (prim->y2 >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y2;
            }
            if ((reject & EFFECT_CLIP_TRI_X) != EFFECT_CLIP_TRI_X && (reject & EFFECT_CLIP_TRI_Y) != EFFECT_CLIP_TRI_Y) {
                gte_stotz(&arg0->unk20);
                if (arg0->unk8->unk8.pad != 0) {
                    gte_SetFarColor(arg0->unk0.r, arg0->unk0.g, arg0->unk0.b);
                    gte_ldrgb3(&face->colour1, &face->colour2, &prim->rgb0);
                    gte_lddp((u16)arg0->unk8->unk8.pad);
                    gte_dpct();
                    gte_strgb3(&prim->rgb1, &prim->rgb2, &prim->rgb0);
                } else {
                    prim->rgb1 = face->colour1;
                    prim->rgb2 = face->colour2;
                }
                ot = &arg0->unk10[arg0->unk20 >> arg0->unk14];
                addPrim(ot, prim);
                prim++;
            }
        }
        arg0->unk8++;
    }
    arg0->unk4 = (s32 *)face;
    arg0->unkC = prim;
}

static void func_801A2E70(func_801A2228_arg0 *arg0) {
    EffectEmitGouraudTexQuad *face;
    EffectGouraudTexQuad *prim = (EffectGouraudTexQuad *)arg0->unkC;
    s32 *cursor = arg0->unk4;
    s32 *next;
    u32 *ot;
    u32 uvs;
    s32 count;
    s32 reject;
    s32 i;

    count = cursor[0];
    next = cursor + 1;
    arg0->unk4 = next;
    face = (EffectEmitGouraudTexQuad *)next;
    for (i = 0; i < count; i++, face++) {
        arg0->unk28 = arg0->unk8->unk0;
        arg0->unk30[0] = arg0->unk8->unk18[0];
        arg0->unk30[1] = arg0->unk8->unk18[1];
        arg0->unk30[2] = arg0->unk8->unk18[2];
        arg0->unk30[3] = arg0->unk8->unk18[3];
        arg0->unk30[0].vx += arg0->unk28.vx;
        arg0->unk30[0].vy += arg0->unk28.vy;
        arg0->unk30[0].vz += arg0->unk28.vz;
        arg0->unk30[1].vx += arg0->unk28.vx;
        arg0->unk30[1].vy += arg0->unk28.vy;
        arg0->unk30[1].vz += arg0->unk28.vz;
        arg0->unk30[2].vx += arg0->unk28.vx;
        arg0->unk30[2].vy += arg0->unk28.vy;
        arg0->unk30[2].vz += arg0->unk28.vz;
        arg0->unk30[3].vx += arg0->unk28.vx;
        arg0->unk30[3].vy += arg0->unk28.vy;
        arg0->unk30[3].vz += arg0->unk28.vz;
        gte_ldv3(&arg0->unk30[0], &arg0->unk30[1], &arg0->unk30[2]);
        gte_rtpt();
        setlen(prim, 12);
        prim->rgb0 = face->colour0;
        prim->uv0.word = face->uv0;
        prim->uv1.word = face->uv1;
        uvs = face->uv23;
        prim->uv2.word = uvs;
        prim->uv3.word = uvs >> 16;
        gte_stflg(&arg0->unk24);
        if (!(arg0->unk24 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
            gte_ldv0(&arg0->unk30[3]);
            gte_rtps();
            reject = 0;
            if (prim->x0 >= EFFECT_EMIT_CLIP_X) {
                reject = EFFECT_CLIP_X0;
            }
            if (prim->x1 >= EFFECT_EMIT_CLIP_X) {
                reject |= EFFECT_CLIP_X1;
            }
            if (prim->x2 >= EFFECT_EMIT_CLIP_X) {
                reject |= EFFECT_CLIP_X2;
            }
            if (prim->y0 >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y0;
            }
            if (prim->y1 >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y1;
            }
            if (prim->y2 >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y2;
            }
            gte_stsxy(&prim->x3);
            gte_avsz4();
            if (prim->x3 >= EFFECT_EMIT_CLIP_X) {
                reject |= EFFECT_CLIP_X3;
            }
            if (prim->y3 >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y3;
            }
            if ((reject & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X && (reject & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                gte_stotz(&arg0->unk20);
                if (arg0->unk8->unk8.pad != 0) {
                    gte_SetFarColor(arg0->unk0.r, arg0->unk0.g, arg0->unk0.b);
                    gte_ldrgb3(&face->colour1, &face->colour2, &face->colour3);
                    gte_lddp((u16)arg0->unk8->unk8.pad);
                    gte_dpct();
                    gte_strgb3(&prim->rgb1, &prim->rgb2, &prim->rgb3);
                    gte_ldrgb(&prim->rgb0);
                    gte_dpcs();
                    gte_strgb(&prim->rgb0);
                } else {
                    prim->rgb1 = face->colour1;
                    prim->rgb2 = face->colour2;
                    prim->rgb3 = face->colour3;
                }
                ot = &arg0->unk10[arg0->unk20 >> arg0->unk14];
                addPrim(ot, prim);
                prim++;
            }
        }
        arg0->unk8++;
    }
    arg0->unk4 = (s32 *)face;
    arg0->unkC = prim;
}

static void func_801A334C(func_801A0020_arg1 *arg0, s32 *arg1) {
    func_801A2228_arg0 *work = func_800B3698(sizeof(func_801A2228_arg0));

    *(s32 *)&work->unk0 = 0;
    work->unk14 = 2;
    work->unk8 = arg0;
    work->unkC = D_801E62A0;
    work->unk10 = D_800FA5E8->ot;
    work->unk4 = (s32 *)((u8 *)arg1 + arg1[0]) + 2;
    if (*work->unk4 != 0) {
        func_801A2228(work);
    } else {
        work->unk4++;
    }
    if (*work->unk4 != 0) {
        func_801A25F4(work);
    } else {
        work->unk4++;
    }
    work->unk4 += 2;
    if (*work->unk4 != 0) {
        func_801A2A68(work);
    } else {
        work->unk4++;
    }
    if (*work->unk4 != 0) {
        func_801A2E70(work);
    } else {
        work->unk4++;
    }
    D_801E62A0 = work->unkC;
    func_800B36B8(sizeof(func_801A2228_arg0));
}

static s32 func_801A3494(func_801A3494_arg0 *arg0) {
    func_801A1048_arg2 req;
    s32 reach;

    if (arg0->unkC == 0) {
        func_800C4784(D_801ADAA8, 1, &arg0->unk14);
    }
    if (arg0->unkC >= 0) {
        effectMatrixSetRotY(-arg0->unk10->facing, &req.unk2C);
        reach = arg0->unk10->unk026 + 0x1000;
        req.unk24.vx = req.unk2C.t[0] = arg0->unk14.vx - ((rsin(arg0->unk10->facing) * reach) >> 15);
        req.unk24.vz = req.unk2C.t[2] = arg0->unk14.vz - ((rcos(arg0->unk10->facing) * reach) >> 15);
        req.unk24.vy = req.unk2C.t[1] = arg0->unk14.vy;
        CompMatrix(&D_800F02C8, &req.unk2C, &req.unk0);
        req.unk20 = D_801E62C4->unkF0C;
        effectPoseWalk(arg0->unk1C, func_801A1048, (EffectDrawRequest *)&req);
        if (arg0->unkC == 50) {
            func_800C6D3C(0, 1, 0, 128);
        }
        if (arg0->unkC >= 53) {
            func_801A2058(D_801E62C4->unk15FC, D_801E62C4_SHARD_COUNT);
            SetRotMatrix(&D_800F02C8);
            SetTransMatrix(&D_800F02C8);
            func_801A334C(D_801E62C4->unk15FC, D_801A39D0_PART(0));
            func_801A334C(D_801E62C4->unk1C54, D_801A39D0_PART(1));
            func_801A334C(D_801E62C4->unk2CF4, D_801A39D0_PART(3));
            func_801A334C(D_801E62C4->unk5FB4, D_801A39D0_PART(4));
            func_801A334C(D_801E62C4->unk6B14, D_801A39D0_PART(5));
            func_801A334C(D_801E62C4->unk71A4, D_801A39D0_PART(6));
            func_801A334C(D_801E62C4->unk79BC, D_801A39D0_PART(7));
        }
    }
    if (arg0->unkC == 53) {
        func_800BFE1C(D_801E62A4->anims[arg0->unkE].parts);
    }
    if (arg0->unkC >= 70) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

s32 func_801A370C(func_801A370C_arg0 *arg0) {
    VECTOR unused; // never used, but the stack frame only matches the original with it
    func_801A3494_arg0 *task;
    s32 live;
    u8 index;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801E62A0 = D_801E62C4->unk866C[0];
    } else {
        arg0->unk10 = 1;
        D_801E62A0 = D_801E62C4->unk866C[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801ADC14, D_801E62C4->unk0, sizeof(func_801A3494_arg0), D_801E62C4_UNK0_COUNT);
        }
        if (arg0->unkE <= D_801E62A4->anims->unk011) {
            task = func_800B2A84(&D_801ADC14, func_801A3494);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A3494_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            index = arg0->unkE;
            task->unkE = index;
            task->unk10 = &D_800EF2D0[D_801E62A4->anims[index].parts->half[0].unk0];
            func_800C6DEC(task->unk10, &task->unk14);
            effectPoseInit((EffectPoseModel *)&D_801A39D0, task->unk1C, sizeof(task->unk1C));
            arg0->unkE++;
        }
    }
    live = func_800B2B68(&D_801ADC14);
    if (arg0->unkF != 0 && live == 0) {
        return 2;
    }
    arg0->unkC++;
    if (arg0->unkC >= 20) {
        arg0->unkC = 0;
    }
    return 0;
}

func_800B2A84_List *func_801A38E4(EffectAnimSet *arg0) {
    func_801A370C_arg0 *task;

    D_801E62C4 = &D_801ADC34;
    D_801E62A4 = arg0;
    func_800B2A00(&D_801ADC24, &D_801E62B0, sizeof(func_801A370C_arg0), 1);
    task = func_800B2A84(&D_801ADC24, func_801A370C);
    effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A370C_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801ACC78);
        func_800BB084(&D_801ADC34);
    }
    return &D_801ADC24;
}
