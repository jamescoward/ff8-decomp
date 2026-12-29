/**
 * @file effect_104.c
 * @brief Blizzaga
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object12b.h"
#include "effect/gte_func_801A459C.h"
#include "effect/lib/emit_common.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/inline_c.h"
#include "effect/effect_104_3048.h"
#include "effect/effect_104.h"

typedef struct {
    /** 0x00 */ u8 pad0[0x18];
} func_801A0130_entry;

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ func_801A0130_entry unk4[1];
} func_801A0130_block;

typedef struct {
    /** 0x00 */ u8 pad000[0xC];
    /** 0x0C */ func_801A0130_block *unkC;
} func_801A0130_arg0;

typedef struct {
    /** 0x0 */ u8 pad0[0xC];
} func_801A0050_entry;

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ func_801A0050_entry unk4[1];
} func_801A0050_block;

typedef struct {
    /** 0x00 */ u8 pad000[0xC];
    /** 0x0C */ func_801A0050_block *unkC;
} func_801A0050_arg0;

typedef struct {
    /** 0x0 */ u8 pad0[0xC];
} func_801A0020_entry; /* 0xC */

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ func_801A0020_entry unk4[1];
} func_801A0020_block;

typedef struct {
    /** 0x00 */ u8 pad000[0xC];
    /** 0x0C */ func_801A0020_block *unkC;
} func_801A0020_arg0;

typedef struct {
    /** 0x00 */ u8 pad0[0x18];
} func_801A00D0_entry; /* 0x18 */

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ func_801A00D0_entry unk4[1];
} func_801A00D0_block;

/* Same cursor as func_801A0020_arg0, but these entries are 0x18 bytes long. */
typedef struct {
    /** 0x00 */ u8 pad000[0xC];
    /** 0x0C */ func_801A00D0_block *unkC;
} func_801A00D0_arg0;

typedef struct {
    /** 0x00 */ u8 pad0[0x14];
} func_801A0100_entry; /* 0x14 */

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ func_801A0100_entry unk4[1];
} func_801A0100_block;

/* Same cursor as func_801A0020_arg0, but these entries are 0x14 bytes long. */
typedef struct {
    /** 0x00 */ u8 pad000[0xC];
    /** 0x0C */ func_801A0100_block *unkC;
} func_801A0100_arg0;

/* Same cursor as func_801A0020_arg0, but these entries are 0x14 bytes long. */
typedef struct {
    /** 0x00 */ u8 pad000[0xC];
    /** 0x0C */ func_801A0100_block *unkC;
    /** 0x10 */ func_801A0100_block *unk10;
} func_801A0080_arg0;

#define FUNC_801A2288_SCREEN_WIDTH 320
#define FUNC_801A2288_SCREEN_HEIGHT 216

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
} func_801A1020_packet;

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
} func_801A1650_rec;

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
} func_801A1650_packet;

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
} func_801A1BF0_rec;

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
} func_801A1BF0_packet;

#define FUNC_801A2C38_FLAG_1 0x1
#define FUNC_801A2C38_FLAG_2 0x2
#define FUNC_801A2C38_FLAG_4 0x4
#define FUNC_801A2C38_FLAG_8 0x8
#define FUNC_801A2C38_FLAG_10 0x10
#define FUNC_801A2C38_FLAG_100 0x100

// A projected vertex: its screen position, its depth and its FUNC_801A2C38 flags.
typedef struct {
    /** 0x00 */ DVECTOR unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ union {
        u8 b[2];
        u16 h;
    } unk6;
} func_801A2C38_vertex;

typedef struct {
    /** 0x00 */ void *unk0;
    /** 0x04 */ func_801A2C38_vertex *unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ CVECTOR unk1C;
    /** 0x20 */ s32 unk20;
    /** 0x24 */ func_801A2C38_vertex unk24[4];
    /** 0x44 */ s32 unk44;
    /** 0x48 */ u8 pad48[0x4];
    /** 0x4C */ s32 unk4C;
    /** 0x50 */ u8 pad50[0x4];
    /** 0x54 */ s16 unk54;
    /** 0x56 */ s16 unk56;
    /** 0x58 */ s16 unk58;
    /** 0x5A */ s16 unk5A;
    /** 0x5C */ RECT unk5C;
    /** 0x64 */ u16 unk64;
    /** 0x66 */ u16 unk66;
} func_801A2A34_arg1;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_801A2A34_arg1 unk20;
} func_801A2E1C_work;

static void *func_801A0160(func_801A0160_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

static void *func_801A2324(func_801A2A34_arg1 *arg0, u32 *arg1, s32 arg2, void *arg3);
static void *func_801A2A34(EffectMesh *arg0, func_801A2A34_arg1 *arg1, u32 *arg2, s32 arg3, void *arg4);
static void func_801A2C38(s16 **arg0, func_801A2C38_vertex **arg1, func_801A2A34_arg1 *arg2);

typedef struct {
    /** 0x00 */ u8 pad0[0x24];
} func_801A07C4_entry;

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ func_801A07C4_entry unk4[1];
} func_801A07C4_block;

typedef struct {
    /** 0x00 */ u8 pad000[0xC];
    /** 0x0C */ func_801A07C4_block *unkC;
} func_801A07C4_arg0;

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    return func_801A5A48(arg0);
}

static void *func_801A0020(func_801A0020_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    // The next block starts where the entries of this one end.
    arg0->unkC = (func_801A0020_block *)&arg0->unkC->unk4[arg0->unkC->unk0];
    return arg3;
}

static void *func_801A0050(func_801A0050_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {

    // The next block starts where the entries of this one end.
    arg0->unkC = (func_801A0050_block *)&arg0->unkC->unk4[arg0->unkC->unk0];
    return arg3;
}

static void *func_801A0080(func_801A0080_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    // The next block starts where the entries of this one end.
    arg0->unkC = (func_801A0100_block *)&arg0->unkC->unk4[arg0->unkC->unk0];
    arg0->unk10 = (func_801A0100_block *)&arg0->unk10->unk4[arg0->unk10->unk0];
    return arg3;
}

static void *func_801A00D0(func_801A00D0_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    // The next block starts where the entries of this one end.
    arg0->unkC = (func_801A00D0_block *)&arg0->unkC->unk4[arg0->unkC->unk0];
    return arg3;
}

static void *func_801A0100(func_801A0100_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    // The next block starts where the entries of this one end.
    arg0->unkC = (func_801A0100_block *)&arg0->unkC->unk4[arg0->unkC->unk0];
    return arg3;
}

static void *func_801A0130(func_801A0130_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {

    // The next block starts where the entries of this one end.
    arg0->unkC = (func_801A0130_block *)&arg0->unkC->unk4[arg0->unkC->unk0];
    return arg3;
}

static void *func_801A0160(func_801A0160_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_801A0160_rec *rec;
    EffectEmitTexTri *layer;
    func_801A1650_packet *p;
    func_801A1650_packet *poly;
    POLY_FT3 *ft3;
    POLY_F3 *f3;
    DR_TPAGE *mode;
    DR_TWIN *window;
    u32 *ot;
    s32 count;
    s32 i;
    s32 clip;
    s32 v0;
    s32 v1;
    s32 v2;
    s32 *data = arg0->unkC;
    s32 *layers = arg0->unk10;

    arg0->unk10 = layers + 1;
    layer = (EffectEmitTexTri *)(layers + 1);
    count = *data;
    arg0->unkC = data + 1;
    rec = (func_801A0160_rec *)(data + 1);
    p = arg3;
    for (i = 0; i < count; i++, rec++, layer++) {
        gte_ldv3(&arg0->unk8[rec->unk4], &arg0->unk8[rec->unk6], &arg0->unk8[rec->unk8]);
        gte_rtpt();
        setlen(p, 9);
        p->unk4 = *(u32 *)&rec->unk0;
        p->unkC.word = rec->unkC + arg0->unk14;
        p->unk18.word = rec->unk10 + arg0->unk14;
        p->unk24.word = rec->unkA + arg0->unk14;
        gte_stflg(&arg0->unk3C);
        if (arg0->unk3C & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        gte_nclip();
        clip = 0;
        gte_stopz(&arg0->unk30);
        if (arg0->unk30 < 0 && !(arg0->unk18 & FUNC_801A0160_FLAG_20) && rec->unk14.cd == 0) {
            continue;
        }
        gte_stsxy3(&p->unk8, &p->unk14, &p->unk20);
        gte_avsz3();
        if (p->unk8 > FUNC_801A2288_SCREEN_WIDTH) {
            clip |= EFFECT_CLIP_X0;
        }
        if (p->unk14 > FUNC_801A2288_SCREEN_WIDTH) {
            clip |= EFFECT_CLIP_X1;
        }
        if (p->unk20 > FUNC_801A2288_SCREEN_WIDTH) {
            clip |= EFFECT_CLIP_X2;
        }
        if (p->unkA > FUNC_801A2288_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y0;
        }
        if (p->unk16 > FUNC_801A2288_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y1;
        }
        if (p->unk22 > FUNC_801A2288_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y2;
        }
        if ((clip & EFFECT_CLIP_TRI_X) == EFFECT_CLIP_TRI_X ||
            (clip & EFFECT_CLIP_TRI_Y) == EFFECT_CLIP_TRI_Y) {
            continue;
        }
        gte_stotz(&arg0->unk38);
        p->unk10 = *(u32 *)&rec->unk14;
        p->unk1C = *(u32 *)&rec->unk18;
        poly = p;
        p++;
        ot = &arg1[arg0->unk38 >> arg2];
        if ((arg0->unk18 & FUNC_801A0160_FLAG_2000) && rec->unk18.cd != 0) {
            ft3 = (POLY_FT3 *)p;
            p = (func_801A1650_packet *)(ft3 + 1);
            *(u32 *)&ft3->x0 = *(u32 *)&poly->unk8;
            *(u32 *)&ft3->x1 = *(u32 *)&poly->unk14;
            *(u32 *)&ft3->x2 = *(u32 *)&poly->unk20;
            ft3->r0 = ft3->g0 = ft3->b0 = rec->unk18.cd;
            *(u32 *)&ft3->u0 = layer->uv0;
            *(u32 *)&ft3->u1 = layer->uv1;
            *(u32 *)&ft3->u2 = layer->idx2uv2 >> 16;
            if (arg0->unk18 & FUNC_801A0160_FLAG_20000) {
                window = (DR_TWIN *)p;
                p = (func_801A1650_packet *)(window + 1);
                setTexWindow(window, &arg0->unk20);
                addPrim(ot, window);
                v0 = ft3->v0 + arg0->unk1E;
                v1 = ft3->v1 + arg0->unk1E;
                v2 = ft3->v2 + arg0->unk1E;
                if ((v0 | v1 | v2) >= 256) {
                    ft3->v0 = v0 - arg0->unk28.h;
                    ft3->v1 = v1 - arg0->unk28.h;
                    ft3->v2 = v2 - arg0->unk28.h;
                } else {
                    ft3->v0 = v0;
                    ft3->v1 = v1;
                    ft3->v2 = v2;
                }
                setPolyFT3(ft3);
                setSemiTrans(ft3, 1);
                addPrim(ot, ft3);
                window = (DR_TWIN *)p;
                p = (func_801A1650_packet *)(window + 1);
                setTexWindow(window, &arg0->unk28);
                addPrim(ot, window);
            } else {
                setPolyFT3(ft3);
                setSemiTrans(ft3, 1);
                addPrim(ot, ft3);
            }
        }
        addPrim(ot, poly);
        if ((arg0->unk18 & FUNC_801A0160_FLAG_40) && rec->unk14.cd != 0) {
            f3 = (POLY_F3 *)p;
            p = (func_801A1650_packet *)(f3 + 1);
            *(u32 *)&f3->x0 = *(u32 *)&poly->unk8;
            *(u32 *)&f3->x1 = *(u32 *)&poly->unk14;
            *(u32 *)&f3->x2 = *(u32 *)&poly->unk20;
            f3->r0 = f3->g0 = f3->b0 = rec->unk14.cd;
            setPolyF3(f3);
            setSemiTrans(f3, 1);
            addPrim(ot, f3);
            mode = (DR_TPAGE *)p;
            p = (func_801A1650_packet *)(mode + 1);
            setDrawTPage(mode, 0, 1, getTPage(0, 2, 0, 0));
            addPrim(ot, mode);
        }
    }
    arg0->unkC = (s32 *)rec;
    arg0->unk10 = (s32 *)layer;
    return p;
}

static void *func_801A07C4(func_801A07C4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {

    // The next block starts where the entries of this one end.
    arg0->unkC = (func_801A07C4_block *)&arg0->unkC->unk4[arg0->unkC->unk0];
    return arg3;
}

void *func_801A07F4(func_801A0160_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    arg0->unkC = (s32 *)((u8 *)arg0->unk0 + *arg0->unk0);
    arg0->unk10 = (s32 *)((u8 *)arg0->unk4 + *arg0->unk4 + 8);
    if (!(arg0->unk18 & FUNC_801A0160_FLAG_1000)) {
        arg0->unk14 = 0;
    }
    if (*arg0->unkC != 0) {
        arg3 = func_801A0020((func_801A0020_arg0 *)arg0, arg1, arg2, arg3);
    } else {
        arg0->unkC++;
    }
    if (*arg0->unkC != 0) {
        arg3 = func_801A0050((func_801A0050_arg0 *)arg0, arg1, arg2, arg3);
    } else {
        arg0->unkC++;
    }
    if (*arg0->unkC != 0) {
        arg3 = func_801A0080((func_801A0080_arg0 *)arg0, arg1, arg2, arg3);
    } else {
        arg0->unkC++;
    }
    if (*arg0->unkC != 0) {
        arg3 = func_801A00D0((func_801A00D0_arg0 *)arg0, arg1, arg2, arg3);
    } else {
        arg0->unkC++;
    }
    if (*arg0->unkC != 0) {
        arg3 = func_801A0100((func_801A0100_arg0 *)arg0, arg1, arg2, arg3);
    } else {
        arg0->unkC++;
    }
    if (*arg0->unkC != 0) {
        arg3 = func_801A0130((func_801A0130_arg0 *)arg0, arg1, arg2, arg3);
    } else {
        arg0->unkC++;
    }
    if (*arg0->unkC != 0) {
        arg3 = func_801A0160(arg0, arg1, arg2, arg3);
    } else {
        arg0->unkC++;
    }
    if (*arg0->unkC != 0) {
        arg3 = func_801A07C4((func_801A07C4_arg0 *)arg0, arg1, arg2, arg3);
    } else {
        arg0->unkC++;
    }
    return arg3;
}

static u8 *func_801A0A08(BattleEffectPrim *arg0, u32 *arg1, u8 *arg2) {
    arg0->unk20 = arg0->unk20 + (*arg0->unk20 * 3 + 1);
    return arg2;
}

static u8 *func_801A0A38(BattleEffectPrim *arg0, u32 *arg1, u8 *arg2) {
    arg0->unk20 = arg0->unk20 + (*arg0->unk20 * 3 + 1);
    return arg2;
}

static u8 *func_801A0A68(BattleEffectPrim *arg0, u32 *arg1, u8 *arg2) {
    arg0->unk20 = arg0->unk20 + (*arg0->unk20 * 5 + 1);
    return arg2;
}

static u8 *func_801A0A98(BattleEffectPrim *arg0, u32 *arg1, u8 *arg2) {
    arg0->unk20 = arg0->unk20 + (*arg0->unk20 * 6 + 1);
    return arg2;
}

static u8 *func_801A0AC8(BattleEffectPrim *arg0, u32 *arg1, u8 *arg2) {
    arg0->unk20 = arg0->unk20 + (*arg0->unk20 * 5 + 1);
    return arg2;
}

static u8 *func_801A0AF8(BattleEffectPrim *arg0, u32 *arg1, u8 *arg2) {
    arg0->unk20 = arg0->unk20 + (*arg0->unk20 * 6 + 1);
    return arg2;
}

static u8 *func_801A0B28(BattleEffectPrim *arg0, u32 *arg1, u8 *arg2) {
    EffectEmitGouraudTexTri *rec;
    SVECTOR *out = (SVECTOR *)arg2;
    s32 *data = arg0->unk20;
    s32 count = *data;
    s32 i;

    arg0->unk20 = data + 1;
    rec = (EffectEmitGouraudTexTri *)(data + 1);
    for (i = 0; i < count; i++, rec++) {
        *out = *(SVECTOR *)&arg0->unk04[rec->idx0];
        rec->idx0 = ((s32)out - (s32)arg1) >> 2;
        out++;
        *out = *(SVECTOR *)&arg0->unk04[rec->idx1];
        rec->idx1 = ((s32)out - (s32)arg1) >> 2;
        out++;
        *out = *(SVECTOR *)&arg0->unk04[*(u16 *)&rec->idx2uv2];
        *(u16 *)&rec->idx2uv2 = ((s32)out - (s32)arg1) >> 2;
        out++;
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK01) {
            rec->colour0 |= 0x02000000;
        }
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK04) {
            rec->colour0 &= ~0x02000000;
        }
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK80) {
            gte_ldfcb(arg0->unk08.cv.r, arg0->unk08.cv.g, arg0->unk08.cv.b);
            gte_ldrgb3(&rec->colour1, &rec->colour2, &rec->colour0);
            gte_lddp(arg0->depth);
            gte_dpct();
            gte_strgb3(&rec->colour1, &rec->colour2, &rec->colour0);
        }
    }
    arg0->unk20 = (s32 *)rec;
    return (u8 *)out;
}

static u8 *func_801A0D10(BattleEffectPrim *arg0, u32 *arg1, u8 *arg2) {
    arg0->unk20 = arg0->unk20 + (*arg0->unk20 * 9 + 1);
    return arg2;
}

u8 *func_801A0D40(BattleEffectPrim *arg0, s32 *arg1, u8 *arg2) {
    u32 *start = (u32 *)arg2;

    arg0->unk04 = arg1 + 2;
    arg0->unk20 = (s32 *)((u8 *)arg0->dispatch + *arg0->dispatch);
    if (*arg0->unk20 != 0) {
        arg2 = func_801A0A08(arg0, start, arg2);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg2 = func_801A0A38(arg0, start, arg2);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg2 = func_801A0A68(arg0, start, arg2);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg2 = func_801A0A98(arg0, start, arg2);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg2 = func_801A0AC8(arg0, start, arg2);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg2 = func_801A0AF8(arg0, start, arg2);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg2 = func_801A0B28(arg0, start, arg2);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg2 = func_801A0D10(arg0, start, arg2);
    } else {
        arg0->unk20++;
    }
    return arg2;
}

void *func_801A0F04(s32 arg0, s32 *arg1, s32 *arg2) {
    s32 count;

    arg1 = (s32 *)((u8 *)arg1 + *arg1);
    count = *arg1++;
    // One pass: it leaves at the kind of record that was asked for.
    while (1) {
        if (arg0 == 0) {
            break;
        }
        arg1 += count * (sizeof(EffectEmitTri) / sizeof(s32));
        count = *arg1++;
        if (arg0 == 1) {
            break;
        }
        arg1 += count * (sizeof(EffectEmitQuad) / sizeof(s32));
        count = *arg1++;
        if (arg0 == 2) {
            break;
        }
        arg1 += count * (sizeof(EffectEmitTexTri) / sizeof(s32));
        count = *arg1++;
        if (arg0 == 3) {
            break;
        }
        arg1 += count * (sizeof(EffectEmitTexQuad) / sizeof(s32));
        count = *arg1++;
        if (arg0 == 4) {
            break;
        }
        arg1 += count * (sizeof(EffectEmitGouraudTri) / sizeof(s32));
        count = *arg1++;
        if (arg0 == 5) {
            break;
        }
        arg1 += count * (sizeof(EffectEmitGouraudQuad) / sizeof(s32));
        count = *arg1++;
        if (arg0 == 6) {
            break;
        }
        arg1 += count * (sizeof(EffectEmitGouraudTexTri) / sizeof(s32));
        count = *arg1++;
        if (arg0 == 7) {
            break;
        }
        if (arg2 != NULL) {
            *arg2 = 0;
        }
        return NULL;
    }
    if (arg2 != NULL) {
        *arg2 = count;
    }
    return arg1;
}

static void *func_801A1020(func_801A2288_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitTexQuad *rec;
    func_801A1020_packet *p;
    func_801A1020_packet *poly;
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
        arg0->unk40 = *(SVECTOR *)&verts[rec->idx1];
        arg0->unk48 = *(SVECTOR *)&verts[rec->idx2];
        arg0->unk50 = *(SVECTOR *)&verts[rec->idx3];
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
        if (p->unk8 > FUNC_801A2288_SCREEN_WIDTH) {
            clip = EFFECT_CLIP_X0;
        }
        if (p->unk10 > FUNC_801A2288_SCREEN_WIDTH) {
            clip |= EFFECT_CLIP_X1;
        }
        if (p->unk18 > FUNC_801A2288_SCREEN_WIDTH) {
            clip |= EFFECT_CLIP_X2;
        }
        if (p->unkA > FUNC_801A2288_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y0;
        }
        if (p->unk12 > FUNC_801A2288_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y1;
        }
        if (p->unk1A > FUNC_801A2288_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y2;
        }
        gte_stsxy(&p->unk20);
        gte_avsz4();
        if (p->unk20 > FUNC_801A2288_SCREEN_WIDTH) {
            clip |= EFFECT_CLIP_X3;
        }
        if (p->unk22 > FUNC_801A2288_SCREEN_HEIGHT) {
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
        p = (func_801A1020_packet *)(window + 1);
        ot = &arg1[arg0->unk30 >> arg2];
        setTexWindow(window, &arg0->unk10);
        addPrim(ot, window);
        addPrim(ot, poly);
        window = (DR_TWIN *)p;
        p = (func_801A1020_packet *)(window + 1);
        setTexWindow(window, &arg0->unk18);
        addPrim(ot, window);
    }
    arg0->unk24 = (s32 *)rec;
    return p;
}

static void *func_801A1650(func_801A2288_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_801A1650_rec *rec;
    func_801A1650_packet *p;
    func_801A1650_packet *poly;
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
    rec = (func_801A1650_rec *)(data + 1);
    p = arg3;
    for (i = 0; i < count; i++, rec++) {
        // The match needs the loop of one pass, or gcc gives verts and i each other's registers, and the
        // offset added first, as a word. Pointers are 32 bits wide here.
        do {
            vert = (SVECTOR *)(rec->unk4 * 4 + (u32)verts);
        } while (0);
        arg0->unk38 = *vert;
        arg0->unk40 = *(SVECTOR *)&verts[rec->unk6];
        arg0->unk48 = *(SVECTOR *)&verts[rec->unk8];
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
        if (p->unk8 > FUNC_801A2288_SCREEN_WIDTH) {
            clip = EFFECT_CLIP_X0;
        }
        if (p->unk14 > FUNC_801A2288_SCREEN_WIDTH) {
            clip |= EFFECT_CLIP_X1;
        }
        if (p->unk20 > FUNC_801A2288_SCREEN_WIDTH) {
            clip |= EFFECT_CLIP_X2;
        }
        if (p->unkA > FUNC_801A2288_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y0;
        }
        if (p->unk16 > FUNC_801A2288_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y1;
        }
        if (p->unk22 > FUNC_801A2288_SCREEN_HEIGHT) {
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
        p = (func_801A1650_packet *)(window + 1);
        ot = &arg1[arg0->unk30 >> arg2];
        setTexWindow(window, &arg0->unk10);
        addPrim(ot, window);
        addPrim(ot, poly);
        window = (DR_TWIN *)p;
        p = (func_801A1650_packet *)(window + 1);
        setTexWindow(window, &arg0->unk18);
        addPrim(ot, window);
    }
    arg0->unk24 = (s32 *)rec;
    return p;
}

static void *func_801A1BF0(func_801A2288_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_801A1BF0_rec *rec;
    func_801A1BF0_packet *p;
    func_801A1BF0_packet *poly;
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
    rec = (func_801A1BF0_rec *)(data + 1);
    p = arg3;
    for (i = 0; i < count; i++, rec++) {
        arg0->unk38 = *(SVECTOR *)&verts[rec->unk4];
        arg0->unk40 = *(SVECTOR *)&verts[rec->unk6];
        arg0->unk48 = *(SVECTOR *)&verts[rec->unk8];
        arg0->unk50 = *(SVECTOR *)&verts[rec->unkA];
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
        if (p->unk8 > FUNC_801A2288_SCREEN_WIDTH) {
            clip = EFFECT_CLIP_X0;
        }
        if (p->unk14 > FUNC_801A2288_SCREEN_WIDTH) {
            clip |= EFFECT_CLIP_X1;
        }
        if (p->unk20 > FUNC_801A2288_SCREEN_WIDTH) {
            clip |= EFFECT_CLIP_X2;
        }
        if (p->unkA > FUNC_801A2288_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y0;
        }
        if (p->unk16 > FUNC_801A2288_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y1;
        }
        if (p->unk22 > FUNC_801A2288_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y2;
        }
        gte_stsxy(&p->unk2C);
        gte_avsz4();
        if (p->unk2C > FUNC_801A2288_SCREEN_WIDTH) {
            clip |= EFFECT_CLIP_X3;
        }
        if (p->unk2E > FUNC_801A2288_SCREEN_HEIGHT) {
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
        p = (func_801A1BF0_packet *)(window + 1);
        ot = &arg1[arg0->unk30 >> arg2];
        setTexWindow(window, &arg0->unk10);
        addPrim(ot, window);
        addPrim(ot, poly);
        window = (DR_TWIN *)p;
        p = (func_801A1BF0_packet *)(window + 1);
        setTexWindow(window, &arg0->unk18);
        addPrim(ot, window);
    }
    arg0->unk24 = (s32 *)rec;
    return p;
}

void *func_801A2288(func_801A2288_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    s32 *words = arg0->unk0; // the match needs this second pointer into the file
    s32 *file = words;

    words += 2;
    arg0->unk20 = words;
    file = (s32 *)((u8 *)file + file[0]);
    arg0->unk24 = file + 3;
    arg3 = func_801A1020(arg0, arg1, arg2, arg3);
    arg0->unk24 += 2;
    arg3 = func_801A1650(arg0, arg1, arg2, arg3);
    return func_801A1BF0(arg0, arg1, arg2, arg3);
}

static void *func_801A2324(func_801A2A34_arg1 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectMeshTri *tri = arg0->unk0;
    EffectMeshQuad *quad;
    POLY_FT3 *ft3 = arg3;
    POLY_FT4 *ft4;
    func_801A2C38_vertex *verts = arg0->unk4;
    s32 i;
    u32 z0;
    u32 z1;
    u32 z2;
    u32 z3;

    for (i = 0; i < arg0->unk8; i++, tri++) {
        arg0->unk24[0] = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk24[1] = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk24[2] = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
        if ((arg0->unk24[0].unk6.b[0] | arg0->unk24[1].unk6.b[0] | arg0->unk24[2].unk6.b[0]) < 0x10 && !(arg0->unk24[0].unk6.b[0] & arg0->unk24[1].unk6.b[0] & arg0->unk24[2].unk6.b[0])) {
            gte_ldsxy3(*(s32 *)&arg0->unk24[0].unk0, *(s32 *)&arg0->unk24[1].unk0, *(s32 *)&arg0->unk24[2].unk0);
            gte_nclip();
            gte_stopz(&arg0->unk44);
            if (arg0->unk44 >= 0) {
                u32 code;

                z0 = arg0->unk24[0].unk4;
                z1 = arg0->unk24[1].unk4;
                z2 = arg0->unk24[2].unk4;
                gte_ldsz3(z0, z1, z2);
                gte_avsz3();
                ft3->tag = EFFECT_PRIM_TAG(POLY_FT3);
                // The match needs the code in a local first.
                code = ((tri->tpage & EFFECT_MESH_TPAGE_ABE) << 16) | EFFECT_PRIM_CODE(0x24);
                *(u32 *)&ft3->r0 = *(u32 *)&arg0->unk1C | code;
                *(u32 *)&ft3->x0 = *(u32 *)&arg0->unk24[0].unk0;
                *(u32 *)&ft3->x1 = *(u32 *)&arg0->unk24[1].unk0;
                *(u32 *)&ft3->x2 = *(u32 *)&arg0->unk24[2].unk0;
                *(u32 *)&ft3->u0 = tri->uv0;
                *(u32 *)&ft3->u1 = *(u32 *)&tri->uv1;
                *(u16 *)&ft3->u2 = tri->uv2;
                ft3->tpage &= ~EFFECT_MESH_TPAGE_ABE;
                if ((arg0->unk24[0].unk6.h | arg0->unk24[1].unk6.h | arg0->unk24[2].unk6.h) >= FUNC_801A2C38_FLAG_100) {
                    ft3->clut = arg0->unk66;
                    ft3->tpage = arg0->unk64;
                    if ((ft3->u0 | ft3->u1 | ft3->u2) >= arg0->unk5C.w) {
                        ft3->u0 -= arg0->unk5C.w;
                        if (ft3->u0 >= arg0->unk5C.w) {
                            ft3->u0 = 0;
                        }
                        ft3->u1 -= arg0->unk5C.w;
                        if (ft3->u1 >= arg0->unk5C.w) {
                            ft3->u1 = 0;
                        }
                        ft3->u2 -= arg0->unk5C.w;
                        if (ft3->u2 >= arg0->unk5C.w) {
                            ft3->u2 = 0;
                        }
                    }
                }
                gte_stotz(&arg0->unk4C);
                addPrim(&arg1[arg0->unk4C >> arg2], ft3);
                ft3++;
            }
        }
    }
    quad = (EffectMeshQuad *)tri;
    ft4 = (POLY_FT4 *)ft3;
    for (i = 0; i < arg0->unkA; i++, quad++) {
        arg0->unk24[0] = verts[quad->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk24[1] = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk24[2] = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
        arg0->unk24[3] = verts[quad->idx3 & EFFECT_MESH_INDEX_MASK];
        if ((arg0->unk24[0].unk6.b[0] | arg0->unk24[1].unk6.b[0] | arg0->unk24[2].unk6.b[0] | arg0->unk24[3].unk6.b[0]) < 0x10 && !(arg0->unk24[0].unk6.b[0] & arg0->unk24[1].unk6.b[0] & arg0->unk24[2].unk6.b[0] & arg0->unk24[3].unk6.b[0])) {
            gte_ldsxy3(*(s32 *)&arg0->unk24[0].unk0, *(s32 *)&arg0->unk24[1].unk0, *(s32 *)&arg0->unk24[2].unk0);
            gte_nclip();
            gte_stopz(&arg0->unk44);
            if (arg0->unk44 >= 0) {
                u32 code;

                z0 = arg0->unk24[0].unk4;
                z1 = arg0->unk24[1].unk4;
                z2 = arg0->unk24[2].unk4;
                z3 = arg0->unk24[3].unk4;
                gte_ldsz4(z0, z1, z2, z3);
                gte_avsz4();
                ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
                // The match needs the code in a local first.
                code = ((quad->tpage & EFFECT_MESH_TPAGE_ABE) << 16) | EFFECT_PRIM_CODE(0x2C);
                *(u32 *)&ft4->r0 = *(u32 *)&arg0->unk1C | code;
                *(u32 *)&ft4->x0 = *(u32 *)&arg0->unk24[0].unk0;
                *(u32 *)&ft4->x1 = *(u32 *)&arg0->unk24[1].unk0;
                *(u32 *)&ft4->x2 = *(u32 *)&arg0->unk24[2].unk0;
                *(u32 *)&ft4->x3 = *(u32 *)&arg0->unk24[3].unk0;
                *(u32 *)&ft4->u0 = quad->uv0;
                *(u32 *)&ft4->u1 = *(u32 *)&quad->uv1;
                *(u16 *)&ft4->u2 = quad->uv2;
                *(u16 *)&ft4->u3 = quad->uv3;
                ft4->tpage &= ~EFFECT_MESH_TPAGE_ABE;
                if ((arg0->unk24[0].unk6.h | arg0->unk24[1].unk6.h | arg0->unk24[2].unk6.h | arg0->unk24[3].unk6.h) >= FUNC_801A2C38_FLAG_100) {
                    ft4->clut = arg0->unk66;
                    ft4->tpage = arg0->unk64;
                    if ((ft4->u0 | ft4->u1 | ft4->u2 | ft4->u3) >= arg0->unk5C.w) {
                        ft4->u0 -= arg0->unk5C.w;
                        if (ft4->u0 >= arg0->unk5C.w) {
                            ft4->u0 = 0;
                        }
                        ft4->u1 -= arg0->unk5C.w;
                        if (ft4->u1 >= arg0->unk5C.w) {
                            ft4->u1 = 0;
                        }
                        ft4->u2 -= arg0->unk5C.w;
                        if (ft4->u2 >= arg0->unk5C.w) {
                            ft4->u2 = 0;
                        }
                        ft4->u3 -= arg0->unk5C.w;
                        if (ft4->u3 >= arg0->unk5C.w) {
                            ft4->u3 = 0;
                        }
                    }
                }
                gte_stotz(&arg0->unk4C);
                addPrim(&arg1[arg0->unk4C >> arg2], ft4);
                ft4++;
            }
        }
    }
    return ft4;
}

static void *func_801A2A34(EffectMesh *arg0, func_801A2A34_arg1 *arg1, u32 *arg2, s32 arg3, void *arg4) {
    s16 *stream;
    func_801A2C38_vertex *verts;
    u32 *parts = arg0->parts;
    EffectJoint *joints = arg0->skeleton->joints;
    s32 count = *parts++;
    s32 groups;
    s32 mask;
    s32 i;
    s32 j;
    MATRIX *joint;

    for (i = 0; i < count; i++) {
        stream = (s16 *)((u8 *)arg0->parts + *parts);
        parts++;
        mask = 1 << i;
        if (arg1->unk20 & mask) {
            verts = arg1->unk4;
            groups = *stream++;
            for (j = 0; j < groups; j++) {
                joint = &joints[*stream++].mtx;
                gte_SetRotMatrix(joint);
                gte_SetTransMatrix(joint);
                func_801A2C38(&stream, &verts, arg1);
            }
            // The faces start at the next word.
            stream = (s16 *)(((u32)stream + 3) & ~3);
            arg1->unk8 = *stream++;
            arg1->unkA = *stream++;
            arg1->unkC = *stream++;
            arg1->unkE = *stream++;
            arg1->unk10 = *stream++;
            arg1->unk12 = *stream++;
            arg1->unk0 = stream;
            arg4 = func_801A2324(arg1, arg2, arg3, arg4);
        }
    }
    return arg4;
}

static void func_801A2C38(s16 **arg0, func_801A2C38_vertex **arg1, func_801A2A34_arg1 *arg2) {
    func_801A2C38_vertex *out = *arg1;
    s16 *stream = *arg0;
    s32 count = *stream++;

    // The match needs the loop to count down.
    while (--count != -1) {
        gte_func_801A459C(stream);
        gte_rtps();
        stream += 3;
        gte_stsxy(&arg2->unk24[0].unk0);
        gte_stszotz(&arg2->unk24[0].unk4);
        if (arg2->unk24[0].unk4 == 0) {
            out->unk6.h = FUNC_801A2C38_FLAG_10;
        } else {
            gte_stsv(&arg2->unk24[2]);
            if (arg2->unk58 > ((SVECTOR *)&arg2->unk24[2])->vy) {
                arg2->unk58 = ((SVECTOR *)&arg2->unk24[2])->vy;
            } else if (((SVECTOR *)&arg2->unk24[2])->vy > arg2->unk5A) {
                arg2->unk5A = ((SVECTOR *)&arg2->unk24[2])->vy;
            }
            if (((SVECTOR *)&arg2->unk24[2])->vy >= arg2->unk54 && ((SVECTOR *)&arg2->unk24[2])->vy <= arg2->unk56) {
                arg2->unk24[0].unk6.h = FUNC_801A2C38_FLAG_100;
            } else {
                arg2->unk24[0].unk6.h = 0;
            }
            if (arg2->unk24[0].unk0.vx < arg2->unk14) {
                arg2->unk24[0].unk6.h |= FUNC_801A2C38_FLAG_1;
            } else if (arg2->unk24[0].unk0.vx >= arg2->unk18) {
                arg2->unk24[0].unk6.h |= FUNC_801A2C38_FLAG_2;
            }
            if (arg2->unk24[0].unk0.vy < arg2->unk16) {
                arg2->unk24[0].unk6.h |= FUNC_801A2C38_FLAG_4;
            } else if (arg2->unk24[0].unk0.vy >= arg2->unk1A) {
                arg2->unk24[0].unk6.h |= FUNC_801A2C38_FLAG_8;
            }
            *out = arg2->unk24[0];
        }
        out++;
    }
    *arg0 = stream;
    *arg1 = out;
}

void func_801A2E1C(BattleEffectSlot *arg0, s16 arg1, s16 arg2, s16 *arg3, s16 *arg4, RECT *arg5, s32 arg6, s32 arg7) {
    struct EffectAttachment *attach;
    struct EffectAttachment *second;
    func_801A2E1C_work *work;

    work = func_800B3698(sizeof(func_801A2E1C_work));
    work->unk20.unk5C = *arg5;
    work->unk20.unk58 = 32767;
    attach = &arg0->unk060;
    work->unk20.unk64 = arg6;
    work->unk20.unk66 = arg7;
    work->unk20.unk5A = -32767;
    work->unk20.unk54 = arg1;
    work->unk20.unk56 = arg2;
    CompMatrix(&D_800F02C8, &arg0->mtx, &work->unk0);
    D_800FA5F0 = func_800BC060(arg0, D_800FA5E8->unk4040, 0x10, D_800FA5F0);
    func_800BD1B4(attach, &work->unk0);
    work->unk20.unk14 = 0;
    work->unk20.unk16 = 0;
    work->unk20.unk18 = 320;
    work->unk20.unk1A = 216;
    work->unk20.unk4 = (func_801A2C38_vertex *)D_800F085C;
    *(u32 *)&work->unk20.unk1C = arg0->unk028.word;
    work->unk20.unk20 = arg0->unk07C;
    D_800FA5F0 = (s32)func_801A2A34(attach->mesh, &work->unk20, D_800FA5E8->ot, 0, (void *)D_800FA5F0);
    func_800BC420(attach);
    second = arg0->unk078;
    if (second != NULL) {
        work->unk20.unk20 = -1;
        func_800BD1B4(second, &work->unk0);
        D_800FA5F0 = (s32)func_801A2A34(second->mesh, &work->unk20, D_800FA5E8->ot, 0, (void *)D_800FA5F0);
        func_800BC420(second);
    }
    func_800B36B8(sizeof(func_801A2E1C_work));
    *arg3 = work->unk20.unk58;
    *arg4 = work->unk20.unk5A;
}

void func_801A2FF8(s32 *arg0, s32 *arg1, s32 arg2) {
    s32 i = arg2 - 1;

    if (arg2 != 0) {
        do {
            *arg0++ = *arg1++;
            i--;
        } while (i != -1);
    }
}
