/**
 * @file effect_106.c
 * @brief Reflect
 */
#include "common.h"
#include "effect.h"
#include "effect/effect_106.h"
#include "effect/effect_106_152C.h"
#include "effect/lib/emit_common.h"
#include "psxsdk/inline_c.h"

#define FUNC_801A146C_SCREEN_WIDTH 320
#define FUNC_801A146C_SCREEN_HEIGHT 216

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
} func_801A0020_packet;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u32 unk18;
} func_801A0700_rec;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ EffectPrimUV unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ EffectPrimUV unk18;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
    /** 0x24 */ EffectPrimUV unk24;
} func_801A0700_packet;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u32 unk18;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u32 unk20;
} func_801A0D24_rec;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ EffectPrimUV unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ EffectPrimUV unk18;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
    /** 0x24 */ EffectPrimUV unk24;
    /** 0x28 */ u32 unk28;
    /** 0x2C */ u16 unk2C;
    /** 0x2E */ u16 unk2E;
    /** 0x30 */ EffectPrimUV unk30;
} func_801A0D24_packet;

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    return func_801A2A80(arg0);
}

static void *func_801A0020(func_801A146C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitTexQuad *rec;
    func_801A0020_packet *p;
    func_801A0020_packet *poly;
    DR_TWIN *window;
    u32 *ot;
    s32 count;
    s32 i;
    s32 clip;
    u32 uv;
    s32 u0;
    s32 u1;
    s32 u2;
    s32 u3;
    s32 v0;
    s32 v1;
    s32 v2;
    s32 v3;
    s32 *verts;
    s32 *data;

    data = arg0->unk24;
    count = *data;
    verts = arg0->unk20;
    arg0->unk24 = data + 1;
    rec = (EffectEmitTexQuad *)(data + 1);
    p = arg3;
    for (i = 0; i < count; i++, rec++) {
        arg0->unk38 = *(SVECTOR *)&verts[rec->idx0];
        if (arg0->unk38.vz < arg0->unk5C || arg0->unk38.vz > arg0->unk5E) {
            continue;
        }
        arg0->unk40 = *(SVECTOR *)&verts[rec->idx1];
        if (arg0->unk40.vz < arg0->unk5C || arg0->unk40.vz > arg0->unk5E) {
            continue;
        }
        arg0->unk48 = *(SVECTOR *)&verts[rec->idx2];
        if (arg0->unk48.vz < arg0->unk5C || arg0->unk48.vz > arg0->unk5E) {
            continue;
        }
        arg0->unk50 = *(SVECTOR *)&verts[rec->idx3];
        if (arg0->unk50.vz < arg0->unk5C || arg0->unk50.vz > arg0->unk5E) {
            continue;
        }
        gte_ldv3(&arg0->unk38, &arg0->unk40, &arg0->unk48);
        gte_rtpt();
        setlen(p, 9);
        p->unk4 = rec->colour;
        p->unkC.word = rec->uv0;
        p->unk14.word = rec->uv1;
        uv = rec->uv23;
        p->unk1C.word = uv;
        p->unk24.word = uv >> 16;
        gte_stflg(&arg0->unk34);
        if (arg0->unk34 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        clip = 0;
        gte_stsxy3(&p->unk8, &p->unk10, &p->unk18);
        gte_ldv0(&arg0->unk50);
        gte_rtps();
        if (p->unk8 > FUNC_801A146C_SCREEN_WIDTH) {
            clip = EFFECT_CLIP_X0;
        }
        if (p->unk10 > FUNC_801A146C_SCREEN_WIDTH) {
            clip |= EFFECT_CLIP_X1;
        }
        if (p->unk18 > FUNC_801A146C_SCREEN_WIDTH) {
            clip |= EFFECT_CLIP_X2;
        }
        if (p->unkA > FUNC_801A146C_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y0;
        }
        if (p->unk12 > FUNC_801A146C_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y1;
        }
        if (p->unk1A > FUNC_801A146C_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y2;
        }
        gte_stsxy(&p->unk20);
        gte_avsz4();
        if (p->unk20 > FUNC_801A146C_SCREEN_WIDTH) {
            clip |= EFFECT_CLIP_X3;
        }
        if (p->unk22 > FUNC_801A146C_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y3;
        }
        if ((clip & EFFECT_CLIP_QUAD_X) == EFFECT_CLIP_QUAD_X ||
            (clip & EFFECT_CLIP_QUAD_Y) == EFFECT_CLIP_QUAD_Y) {
            continue;
        }
        gte_stotz(&arg0->unk30);
        if (arg0->unk8 != 0) {
            gte_ldfcb(arg0->unk4.r, arg0->unk4.g, arg0->unk4.b);
            gte_ldrgb(&p->unk4);
            gte_lddp(arg0->unk8);
            gte_dpcs();
            gte_strgb(&p->unk4);
        }
        u0 = p->unkC.byte[0] + arg0->unkC;
        u1 = p->unk14.byte[0] + arg0->unkC;
        u2 = p->unk1C.byte[0] + arg0->unkC;
        u3 = p->unk24.byte[0] + arg0->unkC;
        if ((u0 | u1 | u2 | u3) >= 256) {
            p->unkC.byte[0] = u0 - arg0->unk18.w;
            p->unk14.byte[0] = u1 - arg0->unk18.w;
            p->unk1C.byte[0] = u2 - arg0->unk18.w;
            p->unk24.byte[0] = u3 - arg0->unk18.w;
        } else {
            p->unkC.byte[0] = u0;
            p->unk14.byte[0] = u1;
            p->unk1C.byte[0] = u2;
            p->unk24.byte[0] = u3;
        }
        v0 = p->unkC.byte[1] + arg0->unkE;
        v1 = p->unk14.byte[1] + arg0->unkE;
        v2 = p->unk1C.byte[1] + arg0->unkE;
        v3 = p->unk24.byte[1] + arg0->unkE;
        if ((v0 | v1 | v2 | v3) >= 256) {
            p->unkC.byte[1] = v0 - arg0->unk18.h;
            p->unk14.byte[1] = v1 - arg0->unk18.h;
            p->unk1C.byte[1] = v2 - arg0->unk18.h;
            p->unk24.byte[1] = v3 - arg0->unk18.h;
        } else {
            p->unkC.byte[1] = v0;
            p->unk14.byte[1] = v1;
            p->unk1C.byte[1] = v2;
            p->unk24.byte[1] = v3;
        }
        poly = p;
        p++;
        window = (DR_TWIN *)p;
        p = (func_801A0020_packet *)(window + 1);
        ot = &arg1[arg0->unk30 >> arg2];
        setTexWindow(window, &arg0->unk10);
        addPrim(ot, window);
        addPrim(ot, poly);
        window = (DR_TWIN *)p;
        p = (func_801A0020_packet *)(window + 1);
        setTexWindow(window, &arg0->unk18);
        addPrim(ot, window);
    }
    arg0->unk24 = (s32 *)rec;
    return p;
}


static void *func_801A0700(func_801A146C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_801A0700_rec *rec;
    func_801A0700_packet *p;
    func_801A0700_packet *poly;
    DR_TWIN *window;
    u32 *ot;
    s32 count;
    s32 i;
    s32 clip;
    s32 u0;
    s32 u1;
    s32 u2;
    s32 v0;
    s32 v1;
    s32 v2;
    s32 *verts;
    SVECTOR *vert;
    s32 *data;

    data = arg0->unk24;
    count = *data;
    verts = arg0->unk20;
    arg0->unk24 = data + 1;
    rec = (func_801A0700_rec *)(data + 1);
    p = arg3;
    for (i = 0; i < count; i++, rec++) {
        // The match needs the loop of one pass, or gcc gives verts and i each other's registers, and the
        // offset added first, as a word. Pointers are 32 bits wide here.
        do {
            vert = (SVECTOR *)(rec->unk4 * 4 + (u32)verts);
        } while (0);
        arg0->unk38 = *vert;
        if (arg0->unk38.vz < arg0->unk5C || arg0->unk38.vz > arg0->unk5E) {
            continue;
        }
        arg0->unk40 = *(SVECTOR *)&verts[rec->unk6];
        if (arg0->unk40.vz < arg0->unk5C || arg0->unk40.vz > arg0->unk5E) {
            continue;
        }
        arg0->unk48 = *(SVECTOR *)&verts[rec->unk8];
        if (arg0->unk48.vz < arg0->unk5C || arg0->unk48.vz > arg0->unk5E) {
            continue;
        }
        gte_ldv3(&arg0->unk38, &arg0->unk40, &arg0->unk48);
        gte_rtpt();
        setlen(p, 9);
        p->unk4 = rec->unk0;
        p->unkC.word = rec->unkC;
        p->unk18.word = rec->unk10;
        p->unk24.word = rec->unkA;
        gte_stflg(&arg0->unk34);
        if (arg0->unk34 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        clip = 0;
        gte_stsxy3(&p->unk8, &p->unk14, &p->unk20);
        gte_avsz3();
        if (p->unk8 > FUNC_801A146C_SCREEN_WIDTH) {
            clip = EFFECT_CLIP_X0;
        }
        if (p->unk14 > FUNC_801A146C_SCREEN_WIDTH) {
            clip |= EFFECT_CLIP_X1;
        }
        if (p->unk20 > FUNC_801A146C_SCREEN_WIDTH) {
            clip |= EFFECT_CLIP_X2;
        }
        if (p->unkA > FUNC_801A146C_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y0;
        }
        if (p->unk16 > FUNC_801A146C_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y1;
        }
        if (p->unk22 > FUNC_801A146C_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y2;
        }
        if ((clip & EFFECT_CLIP_TRI_X) == EFFECT_CLIP_TRI_X ||
            (clip & EFFECT_CLIP_TRI_Y) == EFFECT_CLIP_TRI_Y) {
            continue;
        }
        gte_stotz(&arg0->unk30);
        if (arg0->unk8 != 0) {
            gte_ldfcb(arg0->unk4.r, arg0->unk4.g, arg0->unk4.b);
            gte_ldrgb3(&rec->unk14, &rec->unk18, &p->unk4);
            gte_lddp(arg0->unk8);
            gte_dpct();
            gte_strgb3(&p->unk10, &p->unk1C, &p->unk4);
        } else {
            p->unk10 = rec->unk14;
            p->unk1C = rec->unk18;
        }
        u0 = p->unkC.byte[0] + arg0->unkC;
        u1 = p->unk18.byte[0] + arg0->unkC;
        u2 = p->unk24.byte[0] + arg0->unkC;
        if ((u0 | u1 | u2) >= 256) {
            p->unkC.byte[0] = u0 - arg0->unk18.w;
            p->unk18.byte[0] = u1 - arg0->unk18.w;
            p->unk24.byte[0] = u2 - arg0->unk18.w;
        } else {
            p->unkC.byte[0] = u0;
            p->unk18.byte[0] = u1;
            p->unk24.byte[0] = u2;
        }
        v0 = p->unkC.byte[1] + arg0->unkE;
        v1 = p->unk18.byte[1] + arg0->unkE;
        v2 = p->unk24.byte[1] + arg0->unkE;
        if ((v0 | v1 | v2) >= 256) {
            p->unkC.byte[1] = v0 - arg0->unk18.h;
            p->unk18.byte[1] = v1 - arg0->unk18.h;
            p->unk24.byte[1] = v2 - arg0->unk18.h;
        } else {
            p->unkC.byte[1] = v0;
            p->unk18.byte[1] = v1;
            p->unk24.byte[1] = v2;
        }
        poly = p;
        p++;
        window = (DR_TWIN *)p;
        p = (func_801A0700_packet *)(window + 1);
        ot = &arg1[arg0->unk30 >> arg2];
        setTexWindow(window, &arg0->unk10);
        addPrim(ot, window);
        addPrim(ot, poly);
        window = (DR_TWIN *)p;
        p = (func_801A0700_packet *)(window + 1);
        setTexWindow(window, &arg0->unk18);
        addPrim(ot, window);
    }
    arg0->unk24 = (s32 *)rec;
    return p;
}


static void *func_801A0D24(func_801A146C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_801A0D24_rec *rec;
    func_801A0D24_packet *p;
    func_801A0D24_packet *poly;
    DR_TWIN *window;
    u32 *ot;
    s32 count;
    s32 i;
    s32 clip;
    u32 uv;
    s32 u0;
    s32 u1;
    s32 u2;
    s32 u3;
    s32 v0;
    s32 v1;
    s32 v2;
    s32 v3;
    s32 *verts;
    s32 *data;

    data = arg0->unk24;
    count = *data;
    verts = arg0->unk20;
    arg0->unk24 = data + 1;
    rec = (func_801A0D24_rec *)(data + 1);
    p = arg3;
    for (i = 0; i < count; i++, rec++) {
        arg0->unk38 = *(SVECTOR *)&verts[rec->unk4];
        if (arg0->unk38.vz < arg0->unk5C || arg0->unk38.vz > arg0->unk5E) {
            continue;
        }
        arg0->unk40 = *(SVECTOR *)&verts[rec->unk6];
        if (arg0->unk40.vz < arg0->unk5C || arg0->unk40.vz > arg0->unk5E) {
            continue;
        }
        arg0->unk48 = *(SVECTOR *)&verts[rec->unk8];
        if (arg0->unk48.vz < arg0->unk5C || arg0->unk48.vz > arg0->unk5E) {
            continue;
        }
        arg0->unk50 = *(SVECTOR *)&verts[rec->unkA];
        if (arg0->unk50.vz < arg0->unk5C || arg0->unk50.vz > arg0->unk5E) {
            continue;
        }
        gte_ldv3(&arg0->unk38, &arg0->unk40, &arg0->unk48);
        gte_rtpt();
        setlen(p, 12);
        p->unk4 = rec->unk0;
        p->unkC.word = rec->unkC;
        p->unk18.word = rec->unk10;
        uv = rec->unk14;
        p->unk24.word = uv;
        p->unk30.word = uv >> 16;
        gte_stflg(&arg0->unk34);
        if (arg0->unk34 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        clip = 0;
        gte_stsxy3(&p->unk8, &p->unk14, &p->unk20);
        gte_ldv0(&arg0->unk50);
        gte_rtps();
        if (p->unk8 > FUNC_801A146C_SCREEN_WIDTH) {
            clip = EFFECT_CLIP_X0;
        }
        if (p->unk14 > FUNC_801A146C_SCREEN_WIDTH) {
            clip |= EFFECT_CLIP_X1;
        }
        if (p->unk20 > FUNC_801A146C_SCREEN_WIDTH) {
            clip |= EFFECT_CLIP_X2;
        }
        if (p->unkA > FUNC_801A146C_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y0;
        }
        if (p->unk16 > FUNC_801A146C_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y1;
        }
        if (p->unk22 > FUNC_801A146C_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y2;
        }
        gte_stsxy(&p->unk2C);
        gte_avsz4();
        if (p->unk2C > FUNC_801A146C_SCREEN_WIDTH) {
            clip |= EFFECT_CLIP_X3;
        }
        if (p->unk2E > FUNC_801A146C_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y3;
        }
        if ((clip & EFFECT_CLIP_QUAD_X) == EFFECT_CLIP_QUAD_X ||
            (clip & EFFECT_CLIP_QUAD_Y) == EFFECT_CLIP_QUAD_Y) {
            continue;
        }
        gte_stotz(&arg0->unk30);
        if (arg0->unk8 != 0) {
            gte_ldfcb(arg0->unk4.r, arg0->unk4.g, arg0->unk4.b);
            gte_ldrgb3(&rec->unk18, &rec->unk1C, &rec->unk20);
            gte_lddp(arg0->unk8);
            gte_dpct();
            gte_strgb3(&p->unk10, &p->unk1C, &p->unk28);
            gte_ldrgb(&p->unk4);
            gte_dpcs();
            gte_strgb(&p->unk4);
        } else {
            p->unk10 = rec->unk18;
            p->unk1C = rec->unk1C;
            p->unk28 = rec->unk20;
        }
        u0 = p->unkC.byte[0] + arg0->unkC;
        u1 = p->unk18.byte[0] + arg0->unkC;
        u2 = p->unk24.byte[0] + arg0->unkC;
        u3 = p->unk30.byte[0] + arg0->unkC;
        if ((u0 | u1 | u2 | u3) >= 256) {
            p->unkC.byte[0] = u0 - arg0->unk18.w;
            p->unk18.byte[0] = u1 - arg0->unk18.w;
            p->unk24.byte[0] = u2 - arg0->unk18.w;
            p->unk30.byte[0] = u3 - arg0->unk18.w;
        } else {
            p->unkC.byte[0] = u0;
            p->unk18.byte[0] = u1;
            p->unk24.byte[0] = u2;
            p->unk30.byte[0] = u3;
        }
        v0 = p->unkC.byte[1] + arg0->unkE;
        v1 = p->unk18.byte[1] + arg0->unkE;
        v2 = p->unk24.byte[1] + arg0->unkE;
        v3 = p->unk30.byte[1] + arg0->unkE;
        if ((v0 | v1 | v2 | v3) >= 256) {
            p->unkC.byte[1] = v0 - arg0->unk18.h;
            p->unk18.byte[1] = v1 - arg0->unk18.h;
            p->unk24.byte[1] = v2 - arg0->unk18.h;
            p->unk30.byte[1] = v3 - arg0->unk18.h;
        } else {
            p->unkC.byte[1] = v0;
            p->unk18.byte[1] = v1;
            p->unk24.byte[1] = v2;
            p->unk30.byte[1] = v3;
        }
        poly = p;
        p++;
        window = (DR_TWIN *)p;
        p = (func_801A0D24_packet *)(window + 1);
        ot = &arg1[arg0->unk30 >> arg2];
        setTexWindow(window, &arg0->unk10);
        addPrim(ot, window);
        addPrim(ot, poly);
        window = (DR_TWIN *)p;
        p = (func_801A0D24_packet *)(window + 1);
        setTexWindow(window, &arg0->unk18);
        addPrim(ot, window);
    }
    arg0->unk24 = (s32 *)rec;
    return p;
}


void *func_801A146C(func_801A146C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    s32 *words = arg0->unk0; // the match needs this second pointer into the file
    s32 *file = words;

    words += 2;
    arg0->unk20 = words;
    file = (s32 *)((u8 *)file + file[0]);
    arg0->unk24 = file + 3;
    arg3 = func_801A0020(arg0, arg1, arg2, arg3);
    arg0->unk24 += 2;
    arg3 = func_801A0700(arg0, arg1, arg2, arg3);
    return func_801A0D24(arg0, arg1, arg2, arg3);
}
