#include "common.h"
#include "effect.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/inline_c.h"
#include "effect/lib/emit.h"
#include "effect/lib/func_801A29E8.h"

#define EFFECT_REJECT_FLAG_UNK01 0x1
#define EFFECT_REJECT_FLAG_UNK02 0x2
#define EFFECT_REJECT_FLAG_UNK04 0x4
#define EFFECT_REJECT_FLAG_UNK08 0x8
#define EFFECT_REJECT_FLAG_UNK10 0x10
#define EFFECT_REJECT_FLAG_UNK20 0x20
#define EFFECT_REJECT_FLAG_UNK40 0x40
#define EFFECT_REJECT_FLAG_UNK80 0x80

#define EFFECT_LIMIT_UNK321 321
#define EFFECT_LIMIT_UNK217 217

#define BATTLE_SPRITE_UV_MAX 0xFF

#define EFFECT_GTE_FLAG_UNK20000 0x20000
#define EFFECT_GTE_FLAG_UNK40000 0x40000

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ u16 x1;
    /** 0x0E */ u16 y1;
    /** 0x10 */ u16 x2;
    /** 0x12 */ u16 y2;
    /** 0x14 */ u16 x3;
    /** 0x16 */ u16 y3;
} func_801A2CD0_prim; /* 0x18 */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb0;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ u32 rgb1;
    /** 0x10 */ u16 x1;
    /** 0x12 */ u16 y1;
    /** 0x14 */ u32 rgb2;
    /** 0x18 */ u16 x2;
    /** 0x1A */ u16 y2;
} func_801A3BB0_prim; /* 0x1C */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb0;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ u32 rgb1;
    /** 0x10 */ u16 x1;
    /** 0x12 */ u16 y1;
    /** 0x14 */ u32 rgb2;
    /** 0x18 */ u16 x2;
    /** 0x1A */ u16 y2;
    /** 0x1C */ u32 rgb3;
    /** 0x20 */ u16 x3;
    /** 0x22 */ u16 y3;
} func_801A3ED4_prim; /* 0x24 */

typedef union {
    u32 word;
    u8 byte[4];
} func_801A3010_uv; /* 0x4 */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ func_801A3010_uv uv0;
    /** 0x10 */ u16 x1;
    /** 0x12 */ u16 y1;
    /** 0x14 */ func_801A3010_uv uv1;
    /** 0x18 */ u16 x2;
    /** 0x1A */ u16 y2;
    /** 0x1C */ func_801A3010_uv uv2;
} func_801A3010_prim; /* 0x20 */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ func_801A3010_uv uv0;
    /** 0x10 */ u16 x1;
    /** 0x12 */ u16 y1;
    /** 0x14 */ func_801A3010_uv uv1;
    /** 0x18 */ u16 x2;
    /** 0x1A */ u16 y2;
    /** 0x1C */ func_801A3010_uv uv2;
    /** 0x20 */ u16 x3;
    /** 0x22 */ u16 y3;
    /** 0x24 */ func_801A3010_uv uv3;
} func_801A3590_prim; /* 0x28 */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb0;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ func_801A3010_uv uv0;
    /** 0x10 */ u32 rgb1;
    /** 0x14 */ u16 x1;
    /** 0x16 */ u16 y1;
    /** 0x18 */ func_801A3010_uv uv1;
    /** 0x1C */ u32 rgb2;
    /** 0x20 */ u16 x2;
    /** 0x22 */ u16 y2;
    /** 0x24 */ func_801A3010_uv uv2;
} func_801A4278_prim; /* 0x28 */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb0;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ func_801A3010_uv uv0;
    /** 0x10 */ u32 rgb1;
    /** 0x14 */ u16 x1;
    /** 0x16 */ u16 y1;
    /** 0x18 */ func_801A3010_uv uv1;
    /** 0x1C */ u32 rgb2;
    /** 0x20 */ u16 x2;
    /** 0x22 */ u16 y2;
    /** 0x24 */ func_801A3010_uv uv2;
    /** 0x28 */ u32 rgb3;
    /** 0x2C */ u16 x3;
    /** 0x2E */ u16 y3;
    /** 0x30 */ func_801A3010_uv uv3;
} func_801A4838_prim; /* 0x34 */

static EffectTri *func_801A29E8(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A2CD0(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A3010(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A3590(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A3BB0(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A3ED4(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A4278(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A4838(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);

static EffectTri *func_801A29E8(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    func_801A29E8_entry *tri;
    EffectTri *prim;
    s32 *cursor;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk2C.word;
    verts = arg0->unk4;
    prim = arg3;
    count = cursor[0];
    arg0->unk2C.word = cursor + 1;
    tri = arg0->unk2C.entry;
    for (i = 0; i < count; i++, tri++) {
        // The do/while (0) does nothing, but the compiled code only matches the original with it.
        do {
            gte_ldv3(&verts[tri->unk4], &verts[tri->unk6], &verts[tri->unk8]);
        } while (0);
        gte_rtpt();
        setlen(prim, 4);
        prim->rgb = tri->unk0;
        if (arg0->unk14 & EFFECT_EMIT_SEMITRANS) {
            prim->rgb |= EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk14 & EFFECT_EMIT_OPAQUE) {
            prim->rgb &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&arg0->unk3C);
        if (!(arg0->unk3C & (EFFECT_GTE_FLAG_UNK20000 | EFFECT_GTE_FLAG_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk30);
            if (arg0->unk30 >= 0 || (arg0->unk14 & EFFECT_EMIT_TWO_SIDED)) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_avsz3();
                if (prim->x0 >= EFFECT_LIMIT_UNK321) {
                    reject = EFFECT_REJECT_FLAG_UNK01;
                }
                if (prim->x1 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK02;
                }
                if (prim->x2 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK04;
                }
                if (prim->y0 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK10;
                }
                if (prim->y1 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK20;
                }
                if (prim->y2 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK40;
                }
                if ((reject & (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04)) !=
                        (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04) &&
                    (reject & (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40)) !=
                        (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40)) {
                    gte_stotz(&arg0->unk38);
                    if (arg0->unk14 & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&prim->rgb);
                        gte_lddp(arg0->unkC);
                        gte_dpcs();
                        gte_strgb(&prim->rgb);
                    }
                    arg0->unk38 += arg0->unk10;
                    if (arg0->unk38 < 0) {
                        arg0->unk38 = 0;
                    }
                    addPrim(&arg1[arg0->unk38 >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk2C.entry = tri;
    return prim;
}

static EffectTri *func_801A2CD0(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    func_801A29E8_entry *quad;
    func_801A2CD0_prim *prim;
    s32 *cursor;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk2C.word;
    verts = arg0->unk4;
    prim = (func_801A2CD0_prim *)arg3;
    count = cursor[0];
    arg0->unk2C.word = cursor + 1;
    quad = arg0->unk2C.entry;
    for (i = 0; i < count; i++, quad++) {
        gte_ldv3(&verts[quad->unk4], &verts[quad->unk6], &verts[quad->unk8]);
        gte_rtpt();
        setlen(prim, 5);
        prim->rgb = quad->unk0;
        if (arg0->unk14 & EFFECT_EMIT_SEMITRANS) {
            prim->rgb |= EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk14 & EFFECT_EMIT_OPAQUE) {
            prim->rgb &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&arg0->unk3C);
        if (!(arg0->unk3C & (EFFECT_GTE_FLAG_UNK20000 | EFFECT_GTE_FLAG_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk30);
            if (arg0->unk30 >= 0 || (arg0->unk14 & EFFECT_EMIT_TWO_SIDED)) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_ldv0(&verts[quad->unkA]);
                gte_rtps();
                if (prim->x0 >= EFFECT_LIMIT_UNK321) {
                    reject = EFFECT_REJECT_FLAG_UNK01;
                }
                if (prim->x1 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK02;
                }
                if (prim->x2 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK04;
                }
                if (prim->y0 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK10;
                }
                if (prim->y1 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK20;
                }
                if (prim->y2 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK40;
                }
                gte_stsxy(&prim->x3);
                gte_avsz4();
                if (prim->x3 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK08;
                }
                if (prim->y3 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK80;
                }
                if ((reject & (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04 |
                               EFFECT_REJECT_FLAG_UNK08)) !=
                        (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04 |
                         EFFECT_REJECT_FLAG_UNK08) &&
                    (reject & (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40 |
                               EFFECT_REJECT_FLAG_UNK80)) !=
                        (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40 |
                         EFFECT_REJECT_FLAG_UNK80)) {
                    gte_stotz(&arg0->unk38);
                    if (arg0->unk14 & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&prim->rgb);
                        gte_lddp(arg0->unkC);
                        gte_dpcs();
                        gte_strgb(&prim->rgb);
                    }
                    arg0->unk38 += arg0->unk10;
                    if (arg0->unk38 < 0) {
                        arg0->unk38 = 0;
                    }
                    addPrim(&arg1[arg0->unk38 >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk2C.entry = quad;
    return (EffectTri *)prim;
}

static EffectTri *func_801A3010(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitTexTri *tri;
    func_801A3010_prim *prim;
    func_801A3010_prim *poly;
    DR_TWIN *twin;
    u32 *ot;
    s32 *cursor;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;
    s32 uv0;
    s32 uv1;
    s32 uv2;

    cursor = arg0->unk2C.word;
    verts = arg0->unk4;
    prim = (func_801A3010_prim *)arg3;
    count = cursor[0];
    arg0->unk2C.word = cursor + 1;
    tri = arg0->unk2C.texTri;
    for (i = 0; i < count; i++, tri++) {
        // The do/while (0) does nothing, but the compiled code only matches the original with it.
        do {
            gte_ldv3(&verts[tri->idx0], &verts[tri->idx1], &verts[(u16)tri->idx2uv2]);
        } while (0);
        gte_rtpt();
        setlen(prim, 7);
        prim->rgb = tri->colour;
        if (arg0->unk14 & EFFECT_EMIT_SEMITRANS) {
            prim->rgb |= EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk14 & EFFECT_EMIT_OPAQUE) {
            prim->rgb &= ~EFFECT_PRIM_CODE(2);
        }
        prim->uv0.word = tri->uv0;
        prim->uv1.word = tri->uv1;
        prim->uv2.word = tri->idx2uv2 >> 16;
        gte_stflg(&arg0->unk3C);
        if (!(arg0->unk3C & (EFFECT_GTE_FLAG_UNK20000 | EFFECT_GTE_FLAG_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk30);
            if (arg0->unk30 >= 0 || (arg0->unk14 & EFFECT_EMIT_TWO_SIDED)) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_avsz3();
                if (prim->x0 >= EFFECT_LIMIT_UNK321) {
                    reject = EFFECT_REJECT_FLAG_UNK01;
                }
                if (prim->x1 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK02;
                }
                if (prim->x2 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK04;
                }
                if (prim->y0 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK10;
                }
                if (prim->y1 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK20;
                }
                if (prim->y2 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK40;
                }
                if ((reject & (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04)) !=
                        (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04) &&
                    (reject & (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40)) !=
                        (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40)) {
                    gte_stotz(&arg0->unk38);
                    if (arg0->unk14 & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&prim->rgb);
                        gte_lddp(arg0->unkC);
                        gte_dpcs();
                        gte_strgb(&prim->rgb);
                    }
                    arg0->unk38 += arg0->unk10;
                    if (arg0->unk38 < 0) {
                        arg0->unk38 = 0;
                    }
                    ot = &arg1[arg0->unk38 >> arg2];
                    if ((arg0->unk1A | arg0->unk18) != 0) {
                        if (arg0->unk18 != 0) {
                            uv0 = prim->uv0.byte[0] + arg0->unk18;
                            uv1 = prim->uv1.byte[0] + arg0->unk18;
                            uv2 = prim->uv2.byte[0] + arg0->unk18;
                            if ((uv0 | uv1 | uv2) > BATTLE_SPRITE_UV_MAX) {
                                prim->uv0.byte[0] = uv0 - arg0->unk24.w;
                                prim->uv1.byte[0] = uv1 - arg0->unk24.w;
                                prim->uv2.byte[0] = uv2 - arg0->unk24.w;
                            } else {
                                prim->uv0.byte[0] = uv0;
                                prim->uv1.byte[0] = uv1;
                                prim->uv2.byte[0] = uv2;
                            }
                        }
                        if (arg0->unk1A != 0) {
                            uv0 = prim->uv0.byte[1] + arg0->unk1A;
                            uv1 = prim->uv1.byte[1] + arg0->unk1A;
                            uv2 = prim->uv2.byte[1] + arg0->unk1A;
                            if ((uv0 | uv1 | uv2) > BATTLE_SPRITE_UV_MAX) {
                                prim->uv0.byte[1] = uv0 - arg0->unk24.h;
                                prim->uv1.byte[1] = uv1 - arg0->unk24.h;
                                prim->uv2.byte[1] = uv2 - arg0->unk24.h;
                            } else {
                                prim->uv0.byte[1] = uv0;
                                prim->uv1.byte[1] = uv1;
                                prim->uv2.byte[1] = uv2;
                            }
                        }
                        poly = prim++;
                        twin = (DR_TWIN *)prim;
                        prim = (func_801A3010_prim *)(twin + 1);
                        setTexWindow(twin, &arg0->unk1C);
                        addPrim(ot, twin);
                        addPrim(ot, poly);
                        twin = (DR_TWIN *)prim;
                        prim = (func_801A3010_prim *)(twin + 1);
                        setTexWindow(twin, &arg0->unk24);
                        addPrim(ot, twin);
                    } else {
                        addPrim(ot, prim);
                        prim++;
                    }
                }
            }
        }
    }
    arg0->unk2C.texTri = tri;
    return (EffectTri *)prim;
}

static EffectTri *func_801A3590(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitTexQuad *quad;
    func_801A3590_prim *prim;
    func_801A3590_prim *poly;
    DR_TWIN *twin;
    u32 *ot;
    s32 *cursor;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;
    s32 uv0;
    s32 uv1;
    s32 uv2;
    s32 uv3;

    cursor = arg0->unk2C.word;
    verts = arg0->unk4;
    prim = (func_801A3590_prim *)arg3;
    count = cursor[0];
    arg0->unk2C.word = cursor + 1;
    quad = arg0->unk2C.texQuad;
    for (i = 0; i < count; i++, quad++) {
        gte_ldv3(&verts[quad->idx0], &verts[quad->idx1], &verts[quad->idx2]);
        gte_rtpt();
        setlen(prim, 9);
        prim->rgb = quad->colour;
        if (arg0->unk14 & EFFECT_EMIT_SEMITRANS) {
            prim->rgb |= EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk14 & EFFECT_EMIT_OPAQUE) {
            prim->rgb &= ~EFFECT_PRIM_CODE(2);
        }
        prim->uv0.word = quad->uv0;
        prim->uv1.word = quad->uv1;
        prim->uv2.word = quad->uv23;
        prim->uv3.word = prim->uv2.word >> 16;
        gte_stflg(&arg0->unk3C);
        if (!(arg0->unk3C & (EFFECT_GTE_FLAG_UNK20000 | EFFECT_GTE_FLAG_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk30);
            if (arg0->unk30 >= 0 || (arg0->unk14 & EFFECT_EMIT_TWO_SIDED)) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_ldv0(&verts[quad->idx3]);
                gte_rtps();
                if (prim->x0 >= EFFECT_LIMIT_UNK321) {
                    reject = EFFECT_REJECT_FLAG_UNK01;
                }
                if (prim->x1 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK02;
                }
                if (prim->x2 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK04;
                }
                if (prim->y0 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK10;
                }
                if (prim->y1 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK20;
                }
                if (prim->y2 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK40;
                }
                gte_stsxy(&prim->x3);
                gte_avsz4();
                if (prim->x3 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK08;
                }
                if (prim->y3 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK80;
                }
                if ((reject & (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04 |
                               EFFECT_REJECT_FLAG_UNK08)) !=
                        (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04 |
                         EFFECT_REJECT_FLAG_UNK08) &&
                    (reject & (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40 |
                               EFFECT_REJECT_FLAG_UNK80)) !=
                        (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40 |
                         EFFECT_REJECT_FLAG_UNK80)) {
                    gte_stotz(&arg0->unk38);
                    if (arg0->unk14 & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&prim->rgb);
                        gte_lddp(arg0->unkC);
                        gte_dpcs();
                        gte_strgb(&prim->rgb);
                    }
                    arg0->unk38 += arg0->unk10;
                    if (arg0->unk38 < 0) {
                        arg0->unk38 = 0;
                    }
                    ot = &arg1[arg0->unk38 >> arg2];
                    if ((arg0->unk1A | arg0->unk18) != 0) {
                        if (arg0->unk18 != 0) {
                            uv0 = prim->uv0.byte[0] + arg0->unk18;
                            uv1 = prim->uv1.byte[0] + arg0->unk18;
                            uv2 = prim->uv2.byte[0] + arg0->unk18;
                            uv3 = prim->uv3.byte[0] + arg0->unk18;
                            if ((uv0 | uv1 | uv2 | uv3) > BATTLE_SPRITE_UV_MAX) {
                                prim->uv0.byte[0] = uv0 - arg0->unk24.w;
                                prim->uv1.byte[0] = uv1 - arg0->unk24.w;
                                prim->uv2.byte[0] = uv2 - arg0->unk24.w;
                                prim->uv3.byte[0] = uv3 - arg0->unk24.w;
                            } else {
                                prim->uv0.byte[0] = uv0;
                                prim->uv1.byte[0] = uv1;
                                prim->uv2.byte[0] = uv2;
                                prim->uv3.byte[0] = uv3;
                            }
                        }
                        if (arg0->unk1A != 0) {
                            uv0 = prim->uv0.byte[1] + arg0->unk1A;
                            uv1 = prim->uv1.byte[1] + arg0->unk1A;
                            uv2 = prim->uv2.byte[1] + arg0->unk1A;
                            uv3 = prim->uv3.byte[1] + arg0->unk1A;
                            if ((uv0 | uv1 | uv2 | uv3) > BATTLE_SPRITE_UV_MAX) {
                                prim->uv0.byte[1] = uv0 - arg0->unk24.h;
                                prim->uv1.byte[1] = uv1 - arg0->unk24.h;
                                prim->uv2.byte[1] = uv2 - arg0->unk24.h;
                                prim->uv3.byte[1] = uv3 - arg0->unk24.h;
                            } else {
                                prim->uv0.byte[1] = uv0;
                                prim->uv1.byte[1] = uv1;
                                prim->uv2.byte[1] = uv2;
                                prim->uv3.byte[1] = uv3;
                            }
                        }
                        poly = prim++;
                        twin = (DR_TWIN *)prim;
                        prim = (func_801A3590_prim *)(twin + 1);
                        setTexWindow(twin, &arg0->unk1C);
                        addPrim(ot, twin);
                        addPrim(ot, poly);
                        twin = (DR_TWIN *)prim;
                        prim = (func_801A3590_prim *)(twin + 1);
                        setTexWindow(twin, &arg0->unk24);
                        addPrim(ot, twin);
                    } else {
                        addPrim(ot, prim);
                        prim++;
                    }
                }
            }
        }
    }
    arg0->unk2C.texQuad = quad;
    return (EffectTri *)prim;
}

static EffectTri *func_801A3BB0(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    func_801A3BB0_entry *tri;
    func_801A3BB0_prim *prim;
    s32 *cursor;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk2C.word;
    verts = arg0->unk4;
    prim = (func_801A3BB0_prim *)arg3;
    count = cursor[0];
    arg0->unk2C.word = cursor + 1;
    tri = arg0->unk2C.entry14;
    for (i = 0; i < count; i++, tri++) {
        // The do/while (0) does nothing, but the compiled code only matches the original with it.
        do {
            gte_ldv3(&verts[tri->unk4], &verts[tri->unk6], &verts[tri->unk8]);
        } while (0);
        gte_rtpt();
        setlen(prim, 6);
        prim->rgb0 = tri->unk0;
        if (arg0->unk14 & EFFECT_EMIT_G_SEMITRANS) {
            prim->rgb0 |= EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk14 & EFFECT_EMIT_G_OPAQUE) {
            prim->rgb0 &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&arg0->unk3C);
        if (!(arg0->unk3C & (EFFECT_GTE_FLAG_UNK20000 | EFFECT_GTE_FLAG_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk30);
            if (arg0->unk30 >= 0 || (arg0->unk14 & EFFECT_EMIT_G_TWO_SIDED)) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_avsz3();
                if (prim->x0 >= EFFECT_LIMIT_UNK321) {
                    reject = EFFECT_REJECT_FLAG_UNK01;
                }
                if (prim->x1 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK02;
                }
                if (prim->x2 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK04;
                }
                if (prim->y0 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK10;
                }
                if (prim->y1 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK20;
                }
                if (prim->y2 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK40;
                }
                if ((reject & (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04)) !=
                        (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04) &&
                    (reject & (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40)) !=
                        (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40)) {
                    gte_stotz(&arg0->unk38);
                    if (arg0->unk14 & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&tri->unkC, &tri->unk10, &prim->rgb0);
                        gte_lddp(arg0->unkC);
                        gte_dpct();
                        gte_strgb3(&prim->rgb1, &prim->rgb2, &prim->rgb0);
                    } else {
                        prim->rgb1 = tri->unkC;
                        prim->rgb2 = tri->unk10;
                    }
                    arg0->unk38 += arg0->unk10;
                    if (arg0->unk38 < 0) {
                        arg0->unk38 = 0;
                    }
                    addPrim(&arg1[arg0->unk38 >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk2C.entry14 = tri;
    return (EffectTri *)prim;
}

static EffectTri *func_801A3ED4(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    func_801A3ED4_entry *quad;
    func_801A3ED4_prim *prim;
    s32 *cursor;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk2C.word;
    verts = arg0->unk4;
    prim = (func_801A3ED4_prim *)arg3;
    count = cursor[0];
    arg0->unk2C.word = cursor + 1;
    quad = arg0->unk2C.entry18;
    for (i = 0; i < count; i++, quad++) {
        gte_ldv3(&verts[quad->unk4], &verts[quad->unk6], &verts[quad->unk8]);
        gte_rtpt();
        setlen(prim, 8);
        prim->rgb0 = quad->unk0;
        if (arg0->unk14 & EFFECT_EMIT_G_SEMITRANS) {
            prim->rgb0 |= EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk14 & EFFECT_EMIT_G_OPAQUE) {
            prim->rgb0 &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&arg0->unk3C);
        if (!(arg0->unk3C & (EFFECT_GTE_FLAG_UNK20000 | EFFECT_GTE_FLAG_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk30);
            if (arg0->unk30 >= 0 || (arg0->unk14 & EFFECT_EMIT_G_TWO_SIDED)) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_ldv0(&verts[quad->unkA]);
                gte_rtps();
                if (prim->x0 >= EFFECT_LIMIT_UNK321) {
                    reject = EFFECT_REJECT_FLAG_UNK01;
                }
                if (prim->x1 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK02;
                }
                if (prim->x2 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK04;
                }
                if (prim->y0 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK10;
                }
                if (prim->y1 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK20;
                }
                if (prim->y2 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK40;
                }
                gte_stsxy(&prim->x3);
                gte_avsz4();
                if (prim->x3 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK08;
                }
                if (prim->y3 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK80;
                }
                if ((reject & (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04 |
                               EFFECT_REJECT_FLAG_UNK08)) !=
                        (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04 |
                         EFFECT_REJECT_FLAG_UNK08) &&
                    (reject & (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40 |
                               EFFECT_REJECT_FLAG_UNK80)) !=
                        (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40 |
                         EFFECT_REJECT_FLAG_UNK80)) {
                    gte_stotz(&arg0->unk38);
                    if (arg0->unk14 & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&quad->unkC, &quad->unk10, &quad->unk14);
                        gte_lddp(arg0->unkC);
                        gte_dpct();
                        gte_strgb3(&prim->rgb1, &prim->rgb2, &prim->rgb3);
                        gte_ldrgb(&prim->rgb0);
                        gte_dpcs();
                        gte_strgb(&prim->rgb0);
                    } else {
                        prim->rgb1 = quad->unkC;
                        prim->rgb2 = quad->unk10;
                        prim->rgb3 = quad->unk14;
                    }
                    arg0->unk38 += arg0->unk10;
                    if (arg0->unk38 < 0) {
                        arg0->unk38 = 0;
                    }
                    addPrim(&arg1[arg0->unk38 >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk2C.entry18 = quad;
    return (EffectTri *)prim;
}

static EffectTri *func_801A4278(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitGouraudTexTri *tri;
    func_801A4278_prim *prim;
    func_801A4278_prim *poly;
    DR_TWIN *twin;
    u32 *ot;
    s32 *cursor;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;
    s32 uv0;
    s32 uv1;
    s32 uv2;

    cursor = arg0->unk2C.word;
    verts = arg0->unk4;
    prim = (func_801A4278_prim *)arg3;
    count = cursor[0];
    arg0->unk2C.word = cursor + 1;
    tri = arg0->unk2C.gouraudTexTri;
    // A for loop here gives i and verts each other's registers.
    i = 0;
    if (count > 0) {
        do {
            gte_ldv3(&verts[tri->idx0], &verts[tri->idx1], &verts[(u16)tri->idx2uv2]);
            gte_rtpt();
            setlen(prim, 9);
            prim->rgb0 = tri->colour0;
            if (arg0->unk14 & EFFECT_EMIT_G_SEMITRANS) {
                prim->rgb0 |= EFFECT_PRIM_CODE(2);
            }
            if (arg0->unk14 & EFFECT_EMIT_G_OPAQUE) {
                prim->rgb0 &= ~EFFECT_PRIM_CODE(2);
            }
            prim->uv0.word = tri->uv0;
            prim->uv1.word = tri->uv1;
            prim->uv2.word = tri->idx2uv2 >> 16;
            gte_stflg(&arg0->unk3C);
            if (!(arg0->unk3C & (EFFECT_GTE_FLAG_UNK20000 | EFFECT_GTE_FLAG_UNK40000))) {
                gte_nclip();
                reject = 0;
                gte_stopz(&arg0->unk30);
                if (arg0->unk30 >= 0 || (arg0->unk14 & EFFECT_EMIT_G_TWO_SIDED)) {
                    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                    gte_avsz3();
                    if (prim->x0 >= EFFECT_LIMIT_UNK321) {
                        reject = EFFECT_REJECT_FLAG_UNK01;
                    }
                    if (prim->x1 >= EFFECT_LIMIT_UNK321) {
                        reject |= EFFECT_REJECT_FLAG_UNK02;
                    }
                    if (prim->x2 >= EFFECT_LIMIT_UNK321) {
                        reject |= EFFECT_REJECT_FLAG_UNK04;
                    }
                    if (prim->y0 >= EFFECT_LIMIT_UNK217) {
                        reject |= EFFECT_REJECT_FLAG_UNK10;
                    }
                    if (prim->y1 >= EFFECT_LIMIT_UNK217) {
                        reject |= EFFECT_REJECT_FLAG_UNK20;
                    }
                    if (prim->y2 >= EFFECT_LIMIT_UNK217) {
                        reject |= EFFECT_REJECT_FLAG_UNK40;
                    }
                    if ((reject & (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04)) !=
                            (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04) &&
                        (reject & (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40)) !=
                            (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40)) {
                        gte_stotz(&arg0->unk38);
                        if (arg0->unk14 & EFFECT_EMIT_G_DEPTH_CUE) {
                            gte_ldrgb3(&tri->colour1, &tri->colour2, &prim->rgb0);
                            gte_lddp(arg0->unkC);
                            gte_dpct();
                            gte_strgb3(&prim->rgb1, &prim->rgb2, &prim->rgb0);
                        } else {
                            prim->rgb1 = tri->colour1;
                            prim->rgb2 = tri->colour2;
                        }
                        arg0->unk38 += arg0->unk10;
                        if (arg0->unk38 < 0) {
                            arg0->unk38 = 0;
                        }
                        ot = &arg1[arg0->unk38 >> arg2];
                        if ((arg0->unk1A | arg0->unk18) != 0) {
                            if (arg0->unk18 != 0) {
                                uv0 = prim->uv0.byte[0] + arg0->unk18;
                                uv1 = prim->uv1.byte[0] + arg0->unk18;
                                uv2 = prim->uv2.byte[0] + arg0->unk18;
                                if ((uv0 | uv1 | uv2) > BATTLE_SPRITE_UV_MAX) {
                                    prim->uv0.byte[0] = uv0 - arg0->unk24.w;
                                    prim->uv1.byte[0] = uv1 - arg0->unk24.w;
                                    prim->uv2.byte[0] = uv2 - arg0->unk24.w;
                                } else {
                                    prim->uv0.byte[0] = uv0;
                                    prim->uv1.byte[0] = uv1;
                                    prim->uv2.byte[0] = uv2;
                                }
                            }
                            if (arg0->unk1A != 0) {
                                uv0 = prim->uv0.byte[1] + arg0->unk1A;
                                uv1 = prim->uv1.byte[1] + arg0->unk1A;
                                uv2 = prim->uv2.byte[1] + arg0->unk1A;
                                if ((uv0 | uv1 | uv2) > BATTLE_SPRITE_UV_MAX) {
                                    prim->uv0.byte[1] = uv0 - arg0->unk24.h;
                                    prim->uv1.byte[1] = uv1 - arg0->unk24.h;
                                    prim->uv2.byte[1] = uv2 - arg0->unk24.h;
                                } else {
                                    prim->uv0.byte[1] = uv0;
                                    prim->uv1.byte[1] = uv1;
                                    prim->uv2.byte[1] = uv2;
                                }
                            }
                            poly = prim++;
                            twin = (DR_TWIN *)prim;
                            prim = (func_801A4278_prim *)(twin + 1);
                            setTexWindow(twin, &arg0->unk1C);
                            addPrim(ot, twin);
                            addPrim(ot, poly);
                            twin = (DR_TWIN *)prim;
                            prim = (func_801A4278_prim *)(twin + 1);
                            setTexWindow(twin, &arg0->unk24);
                            addPrim(ot, twin);
                        } else {
                            addPrim(ot, prim);
                            prim++;
                        }
                    }
                }
            }
            i++;
            tri++;
        } while (i < count);
    }
    arg0->unk2C.gouraudTexTri = tri;
    return (EffectTri *)prim;
}

static EffectTri *func_801A4838(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitGouraudTexQuad *quad;
    func_801A4838_prim *prim;
    func_801A4838_prim *poly;
    DR_TWIN *twin;
    u32 *ot;
    s32 *cursor;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;
    s32 uv0;
    s32 uv1;
    s32 uv2;
    s32 uv3;

    cursor = arg0->unk2C.word;
    verts = arg0->unk4;
    prim = (func_801A4838_prim *)arg3;
    count = cursor[0];
    arg0->unk2C.word = cursor + 1;
    quad = arg0->unk2C.gouraudTexQuad;
    for (i = 0; i < count; i++, quad++) {
        gte_ldv3(&verts[quad->idx0], &verts[quad->idx1], &verts[quad->idx2]);
        gte_rtpt();
        setlen(prim, 12);
        prim->rgb0 = quad->colour0;
        if (arg0->unk14 & EFFECT_EMIT_G_SEMITRANS) {
            prim->rgb0 |= EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk14 & EFFECT_EMIT_G_OPAQUE) {
            prim->rgb0 &= ~EFFECT_PRIM_CODE(2);
        }
        prim->uv0.word = quad->uv0;
        prim->uv1.word = quad->uv1;
        prim->uv2.word = quad->uv23;
        prim->uv3.word = prim->uv2.word >> 16;
        gte_stflg(&arg0->unk3C);
        if (!(arg0->unk3C & (EFFECT_GTE_FLAG_UNK20000 | EFFECT_GTE_FLAG_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk30);
            if (arg0->unk30 >= 0 || (arg0->unk14 & EFFECT_EMIT_G_TWO_SIDED)) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_ldv0(&verts[quad->idx3]);
                gte_rtps();
                if (prim->x0 >= EFFECT_LIMIT_UNK321) {
                    reject = EFFECT_REJECT_FLAG_UNK01;
                }
                if (prim->x1 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK02;
                }
                if (prim->x2 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK04;
                }
                if (prim->y0 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK10;
                }
                if (prim->y1 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK20;
                }
                if (prim->y2 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK40;
                }
                gte_stsxy(&prim->x3);
                gte_avsz4();
                if (prim->x3 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK08;
                }
                if (prim->y3 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK80;
                }
                if ((reject & (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04 |
                               EFFECT_REJECT_FLAG_UNK08)) !=
                        (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04 |
                         EFFECT_REJECT_FLAG_UNK08) &&
                    (reject & (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40 |
                               EFFECT_REJECT_FLAG_UNK80)) !=
                        (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40 |
                         EFFECT_REJECT_FLAG_UNK80)) {
                    gte_stotz(&arg0->unk38);
                    if (arg0->unk14 & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&quad->colour1, &quad->colour2, &quad->colour3);
                        gte_lddp(arg0->unkC);
                        gte_dpct();
                        gte_strgb3(&prim->rgb1, &prim->rgb2, &prim->rgb3);
                        gte_ldrgb(&prim->rgb0);
                        gte_dpcs();
                        gte_strgb(&prim->rgb0);
                    } else {
                        prim->rgb1 = quad->colour1;
                        prim->rgb2 = quad->colour2;
                        prim->rgb3 = quad->colour3;
                    }
                    arg0->unk38 += arg0->unk10;
                    if (arg0->unk38 < 0) {
                        arg0->unk38 = 0;
                    }
                    ot = &arg1[arg0->unk38 >> arg2];
                    if ((arg0->unk1A | arg0->unk18) != 0) {
                        if (arg0->unk18 != 0) {
                            uv0 = prim->uv0.byte[0] + arg0->unk18;
                            uv1 = prim->uv1.byte[0] + arg0->unk18;
                            uv2 = prim->uv2.byte[0] + arg0->unk18;
                            uv3 = prim->uv3.byte[0] + arg0->unk18;
                            if ((uv0 | uv1 | uv2 | uv3) > BATTLE_SPRITE_UV_MAX) {
                                prim->uv0.byte[0] = uv0 - arg0->unk24.w;
                                prim->uv1.byte[0] = uv1 - arg0->unk24.w;
                                prim->uv2.byte[0] = uv2 - arg0->unk24.w;
                                prim->uv3.byte[0] = uv3 - arg0->unk24.w;
                            } else {
                                prim->uv0.byte[0] = uv0;
                                prim->uv1.byte[0] = uv1;
                                prim->uv2.byte[0] = uv2;
                                prim->uv3.byte[0] = uv3;
                            }
                        }
                        if (arg0->unk1A != 0) {
                            uv0 = prim->uv0.byte[1] + arg0->unk1A;
                            uv1 = prim->uv1.byte[1] + arg0->unk1A;
                            uv2 = prim->uv2.byte[1] + arg0->unk1A;
                            uv3 = prim->uv3.byte[1] + arg0->unk1A;
                            if ((uv0 | uv1 | uv2 | uv3) > BATTLE_SPRITE_UV_MAX) {
                                prim->uv0.byte[1] = uv0 - arg0->unk24.h;
                                prim->uv1.byte[1] = uv1 - arg0->unk24.h;
                                prim->uv2.byte[1] = uv2 - arg0->unk24.h;
                                prim->uv3.byte[1] = uv3 - arg0->unk24.h;
                            } else {
                                prim->uv0.byte[1] = uv0;
                                prim->uv1.byte[1] = uv1;
                                prim->uv2.byte[1] = uv2;
                                prim->uv3.byte[1] = uv3;
                            }
                        }
                        poly = prim++;
                        twin = (DR_TWIN *)prim;
                        prim = (func_801A4838_prim *)(twin + 1);
                        setTexWindow(twin, &arg0->unk1C);
                        addPrim(ot, twin);
                        addPrim(ot, poly);
                        twin = (DR_TWIN *)prim;
                        prim = (func_801A4838_prim *)(twin + 1);
                        setTexWindow(twin, &arg0->unk24);
                        addPrim(ot, twin);
                    } else {
                        addPrim(ot, prim);
                        prim++;
                    }
                }
            }
        }
    }
    arg0->unk2C.gouraudTexQuad = quad;
    return (EffectTri *)prim;
}

EffectTri *func_801A4EC0(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    if (!(arg0->unk14 & EFFECT_EMIT_VERTS_SET)) {
        arg0->unk4 = (u32 *)(arg0->unk0 + 2);
    }
    arg0->unk2C.word = (s32 *)((u8 *)arg0->unk0 + arg0->unk0[0]);
    gte_SetFarColor(arg0->unk8.r, arg0->unk8.g, arg0->unk8.b);
    if (*arg0->unk2C.word != 0) {
        arg3 = func_801A29E8(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk2C.word++;
    }
    if (*arg0->unk2C.word != 0) {
        arg3 = func_801A2CD0(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk2C.word++;
    }
    if (*arg0->unk2C.word != 0) {
        arg3 = func_801A3010(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk2C.word++;
    }
    if (*arg0->unk2C.word != 0) {
        arg3 = func_801A3590(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk2C.word++;
    }
    if (*arg0->unk2C.word != 0) {
        arg3 = func_801A3BB0(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk2C.word++;
    }
    if (*arg0->unk2C.word != 0) {
        arg3 = func_801A3ED4(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk2C.word++;
    }
    if (*arg0->unk2C.word != 0) {
        arg3 = func_801A4278(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk2C.word++;
    }
    if (*arg0->unk2C.word != 0) {
        arg3 = func_801A4838(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk2C.word++;
    }
    return arg3;
}
