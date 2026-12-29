/**
 * @file effect_272.c
 * @brief LV Down
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_272_45A4.h"
#include "effect/effect_272.h"
#include "effect/lib/emit.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/inline_c.h"

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ EffectPrimUV unkC;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ EffectPrimUV unk14;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ EffectPrimUV unk1C;
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
    /** 0x24 */ EffectPrimUV unk24;
} func_801A075C_packet;

typedef struct {
    /** 0x0 */ s32 unk0[3];
    /** 0xC */ s32 unkC[1];
} func_801A11AC_block;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
} func_801A037C_packet;

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    return func_801A4BAC(arg0);
}

static void *func_801A0020(func_801A11AC_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitTexQuad *rec;
    func_801A075C_packet *p;
    func_801A075C_packet *poly;
    DR_TPAGE *tpage;
    u32 *ot;
    s32 count;
    s32 i;
    s32 clip;
    u32 uv;
    s32 *verts;
    s32 *data;

    data = arg0->unk34;
    count = *data;
    verts = arg0->unk4;
    arg0->unk34 = data + 1;
    rec = (EffectEmitTexQuad *)(data + 1);
    p = arg3;
    for (i = 0; i < count; i++, rec++) {
        gte_ldv3(&verts[rec->idx0], &verts[rec->idx1], &verts[rec->idx2]);
        gte_rtpt();
        setlen(p, 9);
        p->unk4 = rec->colour;
        p->unkC.word = rec->uv0;
        p->unk14.word = rec->uv1;
        uv = rec->uv23;
        p->unk1C.word = uv;
        p->unk24.word = uv >> 16;
        gte_stflg(&arg0->unk44);
        if (!(arg0->unk44 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            clip = 0;
            gte_stsxy3(&p->unk8, &p->unk10, &p->unk18);
            gte_ldv0(&verts[rec->idx3]);
            gte_rtps();
            if (p->unk8 >= EFFECT_EMIT_CLIP_X) {
                clip = EFFECT_CLIP_X0;
            }
            if (p->unk10 >= EFFECT_EMIT_CLIP_X) {
                clip |= EFFECT_CLIP_X1;
            }
            if (p->unk18 >= EFFECT_EMIT_CLIP_X) {
                clip |= EFFECT_CLIP_X2;
            }
            if (p->unkA >= EFFECT_EMIT_CLIP_Y) {
                clip |= EFFECT_CLIP_Y0;
            }
            if (p->unk12 >= EFFECT_EMIT_CLIP_Y) {
                clip |= EFFECT_CLIP_Y1;
            }
            if (p->unk1A >= EFFECT_EMIT_CLIP_Y) {
                clip |= EFFECT_CLIP_Y2;
            }
            gte_stsxy(&p->unk20);
            gte_avsz4();
            if (p->unk20 >= EFFECT_EMIT_CLIP_X) {
                clip |= EFFECT_CLIP_X3;
            }
            if (p->unk22 >= EFFECT_EMIT_CLIP_Y) {
                clip |= EFFECT_CLIP_Y3;
            }
            if ((clip & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X &&
                (clip & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                gte_stotz(&arg0->unk40);
                if (arg0->unkC != 0) {
                    gte_ldfcb(arg0->unk8.r, arg0->unk8.g, arg0->unk8.b);
                    gte_ldrgb(&p->unk4);
                    gte_lddp(arg0->unkC);
                    gte_dpcs();
                    gte_strgb(&p->unk4);
                }
                arg0->unk40 += arg0->unk18;
                if (arg0->unk40 < 0) {
                    arg0->unk40 = 0;
                }
                poly = p;
                p++;
                tpage = (DR_TPAGE *)p;
                p = (func_801A075C_packet *)(tpage + 1);
                ot = &arg1[arg0->unk40 >> arg2];
                setDrawTPage(tpage, 0, 1, getTPage(0, 1, 0, 0));
                addPrim(ot, tpage);
                addPrim(ot, poly);
            }
        }
    }
    arg0->unk34 = (s32 *)rec;
    return p;
}

static void *func_801A037C(func_801A11AC_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudQuad *rec;
    func_801A037C_packet *p;
    func_801A037C_packet *poly;
    DR_TPAGE *tpage;
    u32 *ot;
    s32 count;
    s32 i;
    s32 clip;
    s32 *verts;
    s32 *data;

    data = arg0->unk34;
    count = *data;
    verts = arg0->unk4;
    arg0->unk34 = data + 1;
    rec = (EffectEmitGouraudQuad *)(data + 1);
    p = arg3;
    for (i = 0; i < count; i++, rec++) {
        gte_ldv3(&verts[rec->idx0], &verts[rec->idx1], &verts[rec->idx2]);
        gte_rtpt();
        setlen(p, 8);
        p->unk4 = rec->colour0;
        gte_stflg(&arg0->unk44);
        if (!(arg0->unk44 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            clip = 0;
            gte_stsxy3(&p->unk8, &p->unk10, &p->unk18);
            gte_ldv0(&verts[rec->idx3]);
            gte_rtps();
            if (p->unk8 >= EFFECT_EMIT_CLIP_X) {
                clip = EFFECT_CLIP_X0;
            }
            if (p->unk10 >= EFFECT_EMIT_CLIP_X) {
                clip |= EFFECT_CLIP_X1;
            }
            if (p->unk18 >= EFFECT_EMIT_CLIP_X) {
                clip |= EFFECT_CLIP_X2;
            }
            if (p->unkA >= EFFECT_EMIT_CLIP_Y) {
                clip |= EFFECT_CLIP_Y0;
            }
            if (p->unk12 >= EFFECT_EMIT_CLIP_Y) {
                clip |= EFFECT_CLIP_Y1;
            }
            if (p->unk1A >= EFFECT_EMIT_CLIP_Y) {
                clip |= EFFECT_CLIP_Y2;
            }
            gte_stsxy(&p->unk20);
            gte_avsz4();
            if (p->unk20 >= EFFECT_EMIT_CLIP_X) {
                clip |= EFFECT_CLIP_X3;
            }
            if (p->unk22 >= EFFECT_EMIT_CLIP_Y) {
                clip |= EFFECT_CLIP_Y3;
            }
            if ((clip & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X &&
                (clip & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                gte_stotz(&arg0->unk40);
                p->unkC = rec->colour1;
                p->unk14 = rec->colour2;
                p->unk1C = rec->colour3;
                arg0->unk40 += arg0->unk18;
                if (arg0->unk40 < 0) {
                    arg0->unk40 = 0;
                }
                poly = p;
                p++;
                tpage = (DR_TPAGE *)p;
                p = (func_801A037C_packet *)(tpage + 1);
                ot = &arg1[arg0->unk40 >> arg2];
                setDrawTPage(tpage, 0, 1, getTPage(0, 1, 0, 0));
                addPrim(ot, tpage);
                addPrim(ot, poly);
                tpage = (DR_TPAGE *)p;
                p = (func_801A037C_packet *)(tpage + 1);
                setDrawTPage(tpage, 0, 1, getTPage(0, 2, 0, 0));
                addPrim(ot, tpage);
            }
        }
    }
    arg0->unk34 = (s32 *)rec;
    return p;
}

void *func_801A06B0(func_801A11AC_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_801A11AC_block *block = (func_801A11AC_block *)((u8 *)arg0->unk0 + *arg0->unk0);
    s32 *data;

    arg0->unk34 = block->unkC;
    if (block->unkC[0] != 0) {
        arg3 = func_801A0020(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk34 = block->unkC + 1;
    }
    data = arg0->unk34;
    arg0->unk34 = data + 1;
    if (data[1] != 0) {
        arg3 = func_801A037C(arg0, arg1, arg2, arg3);
    }
    return arg3;
}

static void *func_801A075C(func_801A11AC_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitTexQuad *entry;
    func_801A075C_packet *quad;
    func_801A075C_packet *prim;
    DR_TWIN *twin;
    u32 *ot;
    s32 *cursor;
    s32 *next;
    s32 *verts;
    s32 count;
    s32 reject;
    s32 i;
    u32 uv;
    s32 u0;
    s32 u1;
    s32 u2;
    s32 u3;

    cursor = arg0->unk34;
    count = *cursor;
    verts = arg0->unk4;
    next = cursor + 1;
    arg0->unk34 = next;
    entry = (EffectEmitTexQuad *)next;
    quad = arg3;
    for (i = 0; i < count; i++, entry++) {
        gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[entry->idx2]);
        gte_rtpt();
        setlen(quad, 9);
        quad->unk4 = entry->colour;
        quad->unkC.word = entry->uv0;
        quad->unk14.word = entry->uv1;
        uv = entry->uv23;
        quad->unk1C.word = uv;
        quad->unk24.word = uv >> 16;
        gte_stflg(&arg0->unk44);
        if (!(arg0->unk44 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            reject = 0;
            gte_stsxy3(&quad->unk8, &quad->unk10, &quad->unk18);
            gte_ldv0(&verts[entry->idx3]);
            gte_rtps();
            if (quad->unk8 >= EFFECT_EMIT_CLIP_X) {
                reject = EFFECT_CLIP_X0;
            }
            if (quad->unk10 >= EFFECT_EMIT_CLIP_X) {
                reject |= EFFECT_CLIP_X1;
            }
            if (quad->unk18 >= EFFECT_EMIT_CLIP_X) {
                reject |= EFFECT_CLIP_X2;
            }
            if (quad->unkA >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y0;
            }
            if (quad->unk12 >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y1;
            }
            if (quad->unk1A >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y2;
            }
            gte_stsxy(&quad->unk20);
            gte_avsz4();
            if (quad->unk20 >= EFFECT_EMIT_CLIP_X) {
                reject |= EFFECT_CLIP_X3;
            }
            if (quad->unk22 >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y3;
            }
            if ((reject & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X &&
                (reject & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                gte_stotz(&arg0->unk40);
                if (arg0->unkC != 0) {
                    gte_SetFarColor(arg0->unk8.r, arg0->unk8.g, arg0->unk8.b);
                    gte_ldrgb(&quad->unk4);
                    gte_lddp(arg0->unkC);
                    gte_dpcs();
                    gte_strgb(&quad->unk4);
                }
                u0 = quad->unkC.byte[1] + arg0->unk22;
                u1 = quad->unk14.byte[1] + arg0->unk22;
                u2 = quad->unk1C.byte[1] + arg0->unk22;
                u3 = quad->unk24.byte[1] + arg0->unk22;
                if ((u0 | u1 | u2 | u3) > 0xFF) {
                    quad->unkC.byte[1] = u0 - arg0->unk2C.h;
                    quad->unk14.byte[1] = u1 - arg0->unk2C.h;
                    quad->unk1C.byte[1] = u2 - arg0->unk2C.h;
                    quad->unk24.byte[1] = u3 - arg0->unk2C.h;
                } else {
                    quad->unkC.byte[1] = u0;
                    quad->unk14.byte[1] = u1;
                    quad->unk1C.byte[1] = u2;
                    quad->unk24.byte[1] = u3;
                }
                arg0->unk40 += arg0->unk18;
                if (arg0->unk40 < 0) {
                    arg0->unk40 = 0;
                }
                prim = quad;
                quad++;
                twin = (DR_TWIN *)quad;
                quad = (func_801A075C_packet *)(twin + 1);
                ot = &arg1[arg0->unk40 >> arg2];
                setTexWindow(twin, &arg0->unk24);
                addPrim(ot, twin);
                addPrim(ot, prim);
                twin = (DR_TWIN *)quad;
                quad = (func_801A075C_packet *)(twin + 1);
                setTexWindow(twin, &arg0->unk2C);
                addPrim(ot, twin);
            }
        }
    }
    arg0->unk34 = (s32 *)entry;
    return quad;
}

static void *func_801A0C50(func_801A11AC_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudTexQuad *entry;
    EffectGouraudTexQuad *quad;
    EffectGouraudTexQuad *prim;
    DR_TWIN *twin;
    u32 *ot;
    s32 *cursor;
    s32 *next;
    s32 *verts;
    s32 count;
    s32 reject;
    s32 i;
    s32 u0;
    s32 u1;
    s32 u2;
    s32 u3;

    cursor = arg0->unk34;
    verts = arg0->unk4;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk34 = next;
    entry = (EffectEmitGouraudTexQuad *)next;
    for (i = 0, quad = arg3; i < count; i++, entry++) {
        gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[entry->idx2]);
        gte_rtpt();
        setlen(quad, 12);
        quad->rgb0 = entry->colour0;
        quad->uv0.word = entry->uv0;
        quad->uv1.word = entry->uv1;
        quad->uv2.word = entry->uv23;
        quad->uv3.word = quad->uv2.word >> 16;
        gte_stflg(&arg0->unk44);
        if (!(arg0->unk44 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            reject = 0;
            gte_stsxy3(&quad->x0, &quad->x1, &quad->x2);
            gte_ldv0(&verts[entry->idx3]);
            gte_rtps();
            if (quad->x0 >= EFFECT_EMIT_CLIP_X) {
                reject = EFFECT_CLIP_X0;
            }
            if (quad->x1 >= EFFECT_EMIT_CLIP_X) {
                reject |= EFFECT_CLIP_X1;
            }
            if (quad->x2 >= EFFECT_EMIT_CLIP_X) {
                reject |= EFFECT_CLIP_X2;
            }
            if (quad->y0 >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y0;
            }
            if (quad->y1 >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y1;
            }
            if (quad->y2 >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y2;
            }
            gte_stsxy(&quad->x3);
            gte_avsz4();
            if (quad->x3 >= EFFECT_EMIT_CLIP_X) {
                reject |= EFFECT_CLIP_X3;
            }
            if (quad->y3 >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y3;
            }
            if ((reject & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X &&
                (reject & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                gte_stotz(&arg0->unk40);
                if (arg0->unkC != 0) {
                    gte_ldfcb(arg0->unk8.r, arg0->unk8.g, arg0->unk8.b);
                    gte_ldrgb3(&entry->colour1, &entry->colour2, &entry->colour3);
                    gte_lddp(arg0->unkC);
                    gte_dpct();
                    gte_strgb3(&quad->rgb1, &quad->rgb2, &quad->rgb3);
                    gte_ldrgb(&quad->rgb0);
                    gte_dpcs();
                    gte_strgb(&quad->rgb0);
                } else {
                    quad->rgb1 = entry->colour1;
                    quad->rgb2 = entry->colour2;
                    quad->rgb3 = entry->colour3;
                }
                u0 = quad->uv0.byte[1] + arg0->unk22;
                u1 = quad->uv1.byte[1] + arg0->unk22;
                u2 = quad->uv2.byte[1] + arg0->unk22;
                u3 = quad->uv3.byte[1] + arg0->unk22;
                if ((u0 | u1 | u2 | u3) > 0xFF) {
                    quad->uv0.byte[1] = u0 - arg0->unk2C.h;
                    quad->uv1.byte[1] = u1 - arg0->unk2C.h;
                    quad->uv2.byte[1] = u2 - arg0->unk2C.h;
                    quad->uv3.byte[1] = u3 - arg0->unk2C.h;
                } else {
                    quad->uv0.byte[1] = u0;
                    quad->uv1.byte[1] = u1;
                    quad->uv2.byte[1] = u2;
                    quad->uv3.byte[1] = u3;
                }
                arg0->unk40 += arg0->unk18;
                if (arg0->unk40 < 0) {
                    arg0->unk40 = 0;
                }
                ot = &arg1[arg0->unk40 >> arg2];
                prim = quad;
                quad++;
                twin = (DR_TWIN *)quad;
                quad = (EffectGouraudTexQuad *)(twin + 1);
                setTexWindow(twin, &arg0->unk24);
                addPrim(ot, twin);
                addPrim(ot, prim);
                twin = (DR_TWIN *)quad;
                quad = (EffectGouraudTexQuad *)(twin + 1);
                setTexWindow(twin, &arg0->unk2C);
                addPrim(ot, twin);
            }
        }
    }
    arg0->unk34 = (s32 *)entry;
    return quad;
}

void *func_801A11AC(func_801A11AC_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_801A11AC_block *block = (func_801A11AC_block *)((u8 *)arg0->unk0 + *arg0->unk0);

    arg0->unk34 = block->unkC;
    arg3 = func_801A075C(arg0, arg1, arg2, arg3);
    arg0->unk34 += 3;
    return func_801A0C50(arg0, arg1, arg2, arg3);
}
