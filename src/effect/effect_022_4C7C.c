#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/common.h"
#include "effect/lib/emit_common.h"
#include "effect/lib/particle.h"
#include "psxsdk/inline_c.h"
#include "effect/effect_022_4C7C.h"

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ s32 unk4;
} func_801A5528_work;

typedef struct {
    /** 0x00 */ MATRIX unk00;
    /** 0x20 */ SVECTOR unk20[3];
    /** 0x38 */ s32 unk38;
} func_801A4C7C_scratch;

typedef struct {
    /** 0x00 */ CVECTOR unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u32 unk18;
} func_801A4C7C_rec;

void func_801A4C7C(func_801A66D4_arg0 *arg0) {
    s32 otz;
    POLY_GT3 *p;
    u32 *ot;
    func_801A4C7C_scratch *s;
    SVECTOR *verts;
    s32 *data;
    func_801A4C7C_rec *rec;
    s32 count;
    s32 i;

    p = g_effectPrimCursor;
    ot = D_800FA5E8->ot;
    if (arg0->unk026 & EFFECT_FLAG_DONE) {
        return;
    }
    s = func_800B3698(sizeof(func_801A4C7C_scratch));
    RotMatrix(&arg0->unk044, &s->unk00);
    s->unk00.t[0] = arg0->unk01C.vx;
    s->unk00.t[1] = arg0->unk01C.vy;
    s->unk00.t[2] = arg0->unk01C.vz;
    ScaleMatrix(&s->unk00, &arg0->unk030);
    CompMatrix(&D_800F02C8, &s->unk00, &s->unk00);
    SetRotMatrix(&s->unk00);
    SetTransMatrix(&s->unk00);
    data = (s32 *)arg0->unk04C;
    verts = arg0->unk04C->points;
    data += data[0] / 4;
    data += 6;
    count = data[0];
    rec = (func_801A4C7C_rec *)(data + 1);
    for (i = 0; i < count; rec++, i++) {
        s->unk20[0] = verts[rec->unk4 >> 1];
        s->unk20[1] = verts[rec->unk6 >> 1];
        s->unk20[2] = verts[rec->unk8 >> 1];
        gte_ldv3c(&s->unk20[0]);
        gte_rtpt();
        gte_nclip();
        gte_stopz(&s->unk38);
        if (s->unk38 > 0) {
            gte_stsxy3_gt3(p);
            setPolyGT3(p);
            *(u32 *)&p->r0 = *(u32 *)&rec->unk0;
            *(u32 *)&p->r1 = rec->unk14;
            *(u32 *)&p->r2 = rec->unk18;
            p->code = rec->unk0.cd;
            *(u32 *)&p->u0 = rec->unkC;
            *(u32 *)&p->u1 = rec->unk10;
            *(u16 *)&p->u2 = rec->unkA;
            gte_avsz3();
            gte_stotz(&otz);
            otz >>= 2;
            addPrim(&ot[otz], p);
            p++;
        }
    }
    g_effectPrimCursor = p;
    func_800B36B8(sizeof(func_801A4C7C_scratch));
}

#ifdef NON_MATCHING
void func_801A4F6C(func_801A66D4_arg0 *arg0) {
    s32 otz;
    POLY_GT3 *p;
    u32 *ot;
    func_801A4C7C_scratch *s;
    MATRIX *m;
    SVECTOR *verts;
    s32 *data;
    func_801A4C7C_rec *rec;
    s32 count;
    s32 i;

    p = g_effectPrimCursor;
    ot = D_800FA5E8->ot;
    if (arg0->unk026 & EFFECT_FLAG_DONE) {
        return;
    }
    s = func_800B3698(sizeof(func_801A4C7C_scratch));
    RotMatrix(&arg0->unk044, &s->unk00);
    s->unk00.t[0] = arg0->unk01C.vx;
    s->unk00.t[1] = arg0->unk01C.vy;
    s->unk00.t[2] = arg0->unk01C.vz;
    ScaleMatrix(&s->unk00, &arg0->unk030);
    m = &s->unk00;
    data = (s32 *)arg0->unk04C;
    verts = arg0->unk04C->points;
    data += data[0] / 4;
    data += 6;
    count = data[0];
    rec = (func_801A4C7C_rec *)(data + 1);
    gte_SetLightMatrix(m);
    gte_ldbkdir(m->t[0], m->t[1], m->t[2]);
    m = &D_800F02C8;
    SetRotMatrix(m);
    SetTransMatrix(m);
    for (i = 0; i < count; rec++, i++) {
        s->unk20[0] = verts[rec->unk4 >> 1];
        s->unk20[1] = verts[rec->unk6 >> 1];
        s->unk20[2] = verts[rec->unk8 >> 1];
        gte_ldv0(&s->unk20[0]);
        gte_mvmva(1, 1, 0, 1, 0);
        gte_stsv(&s->unk20[0]);
        gte_ldv0(&s->unk20[1]);
        gte_mvmva(1, 1, 0, 1, 0);
        gte_stsv(&s->unk20[1]);
        gte_ldv0(&s->unk20[2]);
        gte_mvmva(1, 1, 0, 1, 0);
        gte_stsv(&s->unk20[2]);
        if (s->unk20[0].vy >= -255) {
            if (s->unk20[0].vy > 512) {
                s->unk20[0].vy = 512;
            }
            s->unk20[0].vx += (s->unk20[0].vx - arg0->unk01C.vx) * (s->unk20[0].vy + 256) / 512;
            s->unk20[0].vz += (s->unk20[0].vz - arg0->unk01C.vz) * (s->unk20[0].vy + 256) / 512;
            if (s->unk20[0].vy > 0) {
                s->unk20[0].vy = 0;
            }
        }
        if (s->unk20[1].vy >= -255) {
            if (s->unk20[1].vy > 512) {
                s->unk20[1].vy = 512;
            }
            s->unk20[1].vx += (s->unk20[1].vx - arg0->unk01C.vx) * (s->unk20[1].vy + 256) / 512;
            s->unk20[1].vz += (s->unk20[1].vz - arg0->unk01C.vz) * (s->unk20[1].vy + 256) / 512;
            if (s->unk20[1].vy > 0) {
                s->unk20[1].vy = 0;
            }
        }
        if (s->unk20[2].vy >= -255) {
            if (s->unk20[2].vy > 512) {
                s->unk20[2].vy = 512;
            }
            s->unk20[2].vx += (s->unk20[2].vx - arg0->unk01C.vx) * (s->unk20[2].vy + 256) / 512;
            s->unk20[2].vz += (s->unk20[2].vz - arg0->unk01C.vz) * (s->unk20[2].vy + 256) / 512;
            if (s->unk20[2].vy > 0) {
                s->unk20[2].vy = 0;
            }
        }
        gte_ldv3(&s->unk20[0], &s->unk20[1], &s->unk20[2]);
        gte_rtpt();
        gte_nclip();
        gte_stopz(&s->unk38);
        if (s->unk38 > 0) {
            gte_stsxy3_gt3(p);
            setPolyGT3(p);
            *(u32 *)&p->r0 = *(u32 *)&rec->unk0;
            *(u32 *)&p->r1 = rec->unk14;
            *(u32 *)&p->r2 = rec->unk18;
            p->code = rec->unk0.cd;
            *(u32 *)&p->u0 = rec->unkC;
            *(u32 *)&p->u1 = rec->unk10;
            *(u16 *)&p->u2 = rec->unkA;
            gte_avsz3();
            gte_stotz(&otz);
            otz >>= 2;
            addPrim(&ot[otz], p);
            p++;
        }
    }
    g_effectPrimCursor = p;
    func_800B36B8(sizeof(func_801A4C7C_scratch));
}
#else
INCLUDE_ASM("asm/ovl/effect_022/nonmatchings/effect_022_4C7C", func_801A4F6C);
#endif

void func_801A5528(EffectPointSet *arg0, EffectPointSet *arg1, EffectPointSet *arg2, s16 arg3) {
    SVECTOR *a = arg0->points;
    SVECTOR *b = arg1->points;
    SVECTOR *out = arg2->points;
    s32 count = arg0->count;
    func_801A5528_work *work = func_800B3698(sizeof(func_801A5528_work));
    s32 i;

    work->unk0 = ONE - arg3;
    work->unk4 = arg3;
    for (i = 0; i < count; i++) {
        gte_lddp(work->unk0);
        gte_ldsv(a);
        gte_gpf1();
        a++;
        gte_lddp(work->unk4);
        gte_ldsv(b);
        gte_gpl1();
        b++;
        gte_stsv(out);
        out++;
    }
    func_800B36B8(sizeof(func_801A5528_work));
}
