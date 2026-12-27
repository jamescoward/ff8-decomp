/**
 * @file effect_110_0044.c
 * @brief Biggs + Wedge 1st Death
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_110_0044.h"
#include "battle/bc_object16.h"
#include "effect/lib/fill.h"
#include "effect/lib/emit.h"
#include "battle/bc_object5.h"
#include "battle/bc_object10.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "psxsdk/libc.h"
#include "psxsdk/inline_c.h"

#define D_801A255C_COUNT 308
#define FUNC_801A18CC_LENGTH 70

extern void *D_801CE434;

extern s32 D_801A4ADC[];

extern s32 D_801A4E44[];

extern BattleSpriteAnim D_801A5034;

extern BattleSpriteAnim D_801A5194;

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
} func_801A012C_packet;

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ CVECTOR unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u8 padE[0x2];
    /** 0x10 */ RECT unk10;
    /** 0x18 */ RECT unk18;
    /** 0x20 */ s32 *unk20;
    /** 0x24 */ s32 *unk24;
    /** 0x28 */ u8 pad28[0x8];
    /** 0x30 */ s32 unk30;
    /** 0x34 */ s32 unk34;
    /** 0x38 */ u8 pad38[0x5C - 0x38];
} func_801A0B44_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[2];
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
} func_801A1334_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[2];
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ SVECTOR unk28;
} func_801A0F68_arg0;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} func_801A0BCC_arg1;

typedef struct {
    /** 0x00 */ u8 pad0[0x20];
    /** 0x20 */ func_801A0BCC_arg1 unk20;
} func_801A0EDC_scratch;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A2128_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ BattleEffectSlot *unk10[3];
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ s16 unk26;
    /** 0x28 */ s32 unk28;
    /** 0x2C */ s32 unk2C;
    /** 0x30 */ s32 unk30;
    /** 0x34 */ SVECTOR unk34;
    /** 0x3C */ SVECTOR unk3C;
    /** 0x44 */ MATRIX unk44;
} func_801A18CC_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ func_801A18CC_arg0 *unk10;
} func_801A1148_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ func_801A18CC_arg0 *unk10;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ u8 pad18[0x1C - 0x18];
    /** 0x1C */ BattleEffectSlot *unk1C;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ s16 unk26;
    /** 0x28 */ s16 unk28;
    /** 0x2A */ u8 pad2A[0x2C - 0x2A];
} func_801A14FC_arg0;

typedef struct {
    /** 0x0000 */ func_801A14FC_arg0 unk0[2];
    /** 0x0058 */ func_801A0F68_arg0 unk58[16];
    /** 0x0358 */ func_801A1148_arg0 unk358[16];
    /** 0x0498 */ func_801A1334_arg0 unk498[128];
    /** 0x1498 */ func_801A18CC_arg0 unk1498;
    /** 0x14FC */ SVECTOR unk14FC[D_801A255C_COUNT];
    /** 0x1E9C */ u8 unk1E9C[2][0x10000];
} D_801A53D8_data;

extern s32 D_801A2554[];

extern SVECTOR D_801A255C[D_801A255C_COUNT];

extern u8 D_801A5270[];

extern D_801A53D8_data D_801A53D8;

extern D_801A53D8_data *D_801CE438;

extern func_800B2A84_List D_801A5378;

extern func_800B2A84_List D_801A5388;

extern func_800B2A84_List D_801A5398;

extern func_800B2A84_List D_801A53A8;

extern func_800B2A84_List D_801A53B8;

extern func_800B2A84_List D_801A53C8;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ VECTOR unk8;
} D_801CE3F8_data;

extern D_801CE3F8_data D_801CE3F8;

extern func_801A2128_arg0 D_801CE420;

extern EffectAnimSet *D_801CE410;

static void func_801A0044(s16 arg0, MATRIX *arg1);
static void func_801A00B8(s16 arg0, MATRIX *arg1);
void *func_801A012C(func_801A0B44_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
void *func_801A0604(func_801A0B44_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
static void *func_801A0B44(func_801A0B44_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
static s32 func_801A0BCC(EffectMesh *arg0, func_801A0BCC_arg1 *arg1);
static void func_801A0D44(BattleEffectSlot *arg0, s32 arg1, SVECTOR *arg2);
static s32 func_801A0E44(EffectMesh *arg0, u32 *arg1);
static s32 func_801A0EDC(BattleEffectSlot *arg0);
s32 func_801A0F68(func_801A0F68_arg0 *arg0);
s32 func_801A1148(func_801A1148_arg0 *arg0);
s32 func_801A1334(func_801A1334_arg0 *arg0);
static s32 func_801A1418(func_801A1334_arg0 *arg0);
s32 func_801A14FC(func_801A14FC_arg0 *arg0);
static void func_801A1818(func_801A18CC_arg0 *arg0, s32 arg1);
s32 func_801A18CC(func_801A18CC_arg0 *arg0);
s32 func_801A2128(func_801A2128_arg0 *arg0);

static void func_801A0044(s16 arg0, MATRIX *arg1) {
    s16 sin;
    s16 cos;

    sin = rsin(arg0);
    cos = rcos(arg0);
    arg1->m[0][0] = cos;
    arg1->m[0][1] = 0;
    arg1->m[0][2] = sin;
    arg1->m[1][0] = 0;
    arg1->m[1][1] = ONE;
    arg1->m[1][2] = 0;
    arg1->m[2][0] = -sin;
    arg1->m[2][1] = 0;
    arg1->m[2][2] = cos;
}

static void func_801A00B8(s16 arg0, MATRIX *arg1) {
    s16 sin;
    s16 cos;

    sin = rsin(arg0);
    cos = rcos(arg0);
    arg1->m[0][0] = cos;
    arg1->m[0][1] = -sin;
    arg1->m[0][2] = 0;
    arg1->m[1][0] = sin;
    arg1->m[1][1] = cos;
    arg1->m[1][2] = 0;
    arg1->m[2][0] = 0;
    arg1->m[2][1] = 0;
    arg1->m[2][2] = ONE;
}

void *func_801A012C(func_801A0B44_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitTexQuad *entry;
    func_801A012C_packet *quad;
    func_801A012C_packet *prim;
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

    cursor = arg0->unk24;
    count = *cursor;
    verts = arg0->unk20;
    next = cursor + 1;
    arg0->unk24 = next;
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
        gte_stflg(&arg0->unk34);
        if (!(arg0->unk34 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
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
                gte_stotz(&arg0->unk30);
                if (arg0->unk8 != 0) {
                    gte_SetFarColor(arg0->unk4.r, arg0->unk4.g, arg0->unk4.b);
                    gte_ldrgb(&quad->unk4);
                    gte_lddp(arg0->unk8);
                    gte_dpcs();
                    gte_strgb(&quad->unk4);
                }
                u0 = quad->unkC.byte[0] + arg0->unkC;
                u1 = quad->unk14.byte[0] + arg0->unkC;
                u2 = quad->unk1C.byte[0] + arg0->unkC;
                u3 = quad->unk24.byte[0] + arg0->unkC;
                if ((u0 | u1 | u2 | u3) > 0xFF) {
                    quad->unkC.byte[0] = u0 - arg0->unk18.w;
                    quad->unk14.byte[0] = u1 - arg0->unk18.w;
                    quad->unk1C.byte[0] = u2 - arg0->unk18.w;
                    quad->unk24.byte[0] = u3 - arg0->unk18.w;
                } else {
                    quad->unkC.byte[0] = u0;
                    quad->unk14.byte[0] = u1;
                    quad->unk1C.byte[0] = u2;
                    quad->unk24.byte[0] = u3;
                }
                prim = quad;
                quad++;
                twin = (DR_TWIN *)quad;
                quad = (func_801A012C_packet *)(twin + 1);
                ot = &arg1[arg0->unk30 >> arg2];
                setTexWindow(twin, &arg0->unk10);
                addPrim(ot, twin);
                addPrim(ot, prim);
                twin = (DR_TWIN *)quad;
                quad = (func_801A012C_packet *)(twin + 1);
                setTexWindow(twin, &arg0->unk18);
                addPrim(ot, twin);
            }
        }
    }
    arg0->unk24 = (s32 *)entry;
    return quad;
}

void *func_801A0604(func_801A0B44_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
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

    cursor = arg0->unk24;
    verts = arg0->unk20;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk24 = next;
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
        gte_stflg(&arg0->unk34);
        if (!(arg0->unk34 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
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
                gte_stotz(&arg0->unk30);
                if (arg0->unk8 != 0) {
                    gte_ldfcb(arg0->unk4.r, arg0->unk4.g, arg0->unk4.b);
                    gte_ldrgb3(&entry->colour1, &entry->colour2, &entry->colour3);
                    gte_lddp(arg0->unk8);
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
                u0 = quad->uv0.byte[0] + arg0->unkC;
                u1 = quad->uv1.byte[0] + arg0->unkC;
                u2 = quad->uv2.byte[0] + arg0->unkC;
                u3 = quad->uv3.byte[0] + arg0->unkC;
                if ((u0 | u1 | u2 | u3) > 0xFF) {
                    quad->uv0.byte[0] = u0 - arg0->unk18.w;
                    quad->uv1.byte[0] = u1 - arg0->unk18.w;
                    quad->uv2.byte[0] = u2 - arg0->unk18.w;
                    quad->uv3.byte[0] = u3 - arg0->unk18.w;
                } else {
                    quad->uv0.byte[0] = u0;
                    quad->uv1.byte[0] = u1;
                    quad->uv2.byte[0] = u2;
                    quad->uv3.byte[0] = u3;
                }
                ot = &arg1[arg0->unk30 >> arg2];
                prim = quad;
                quad++;
                twin = (DR_TWIN *)quad;
                quad = (EffectGouraudTexQuad *)(twin + 1);
                setTexWindow(twin, &arg0->unk10);
                addPrim(ot, twin);
                addPrim(ot, prim);
                twin = (DR_TWIN *)quad;
                quad = (EffectGouraudTexQuad *)(twin + 1);
                setTexWindow(twin, &arg0->unk18);
                addPrim(ot, twin);
            }
        }
    }
    arg0->unk24 = (s32 *)entry;
    return quad;
}

static void *func_801A0B44(func_801A0B44_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    s32 *words = arg0->unk0; // the match needs this second pointer into the file
    s32 *file = words;

    words += 2;
    arg0->unk20 = words;
    file = (s32 *)((u8 *)file + file[0]); // the first word is an offset in bytes
    arg0->unk24 = file + 3;
    arg3 = func_801A012C(arg0, arg1, arg2, arg3);
    arg0->unk24 += 3;
    return func_801A0604(arg0, arg1, arg2, arg3);
}

static s32 func_801A0BCC(EffectMesh *arg0, func_801A0BCC_arg1 *arg1) {
    EffectJoint *joints;
    MATRIX *mtx;
    u32 *list;
    s16 *data;
    s32 count;
    s32 groups;
    s32 joint;
    s32 size;
    s32 i;
    s32 j;

    joints = arg0->skeleton->joints;
    list = arg0->parts;
    count = *list++;
    for (i = 0; i < count; i++) {
        data = (s16 *)((u8 *)arg0->parts + *list++);
        if (arg1->unk0 & (1 << i)) {
            groups = *data++;
            for (j = 0; j < groups; j++) {
                joint = *data++;
                size = *data++;
                mtx = &joints[joint].mtx;
                arg1->unk4 -= size;
                if (arg1->unk4 <= 0) {
                    arg1->unk4 = -arg1->unk4;
                    data += arg1->unk4 * 3;
                    SetRotMatrix(mtx);
                    SetTransMatrix(mtx);
                    arg1->unk10.vx = *data++;
                    arg1->unk10.vy = *data++;
                    arg1->unk10.vz = *data++;
                    gte_ldv0(&arg1->unk10);
                    gte_rt();
                    gte_stsv(&arg1->unk8);
                    return 1;
                }
                data += size * 3;
            }
        }
    }
    return 0;
}

static void func_801A0D44(BattleEffectSlot *arg0, s32 arg1, SVECTOR *arg2) {
    func_801A0EDC_scratch *scratch;
    struct EffectAttachment *attachment;
    struct EffectAttachment *model;
    s32 found;

    scratch = func_800B3698(sizeof(func_801A0EDC_scratch));
    model = &arg0->unk060;
    scratch->unk20.unk4 = arg1;
    scratch->unk20.unk0 = arg0->unk07C;
    func_800BD1B4(model, &arg0->mtx);
    found = func_801A0BCC(model->mesh, &scratch->unk20);
    func_800BC420(model);
    if (found == 0) {
        attachment = arg0->unk078;
        if (attachment != NULL) {
            scratch->unk20.unk0 = 0xFFFFFFFF;
            func_800BD1B4(attachment, &arg0->mtx);
            func_801A0BCC(attachment->mesh, &scratch->unk20);
            func_800BC420(attachment);
        }
    }
    *arg2 = scratch->unk20.unk8;
    func_800B36B8(sizeof(func_801A0EDC_scratch));
}

static s32 func_801A0E44(EffectMesh *arg0, u32 *arg1) {
    s32 total = 0;
    u32 *list;
    s16 *data;
    s32 count;
    s32 groups;
    s32 size;
    s32 i;
    s32 j;

    list = arg0->parts;
    count = *list++;
    for (i = 0; i < count; i++) {
        data = (s16 *)((u8 *)arg0->parts + *list++);
        if (*arg1 & (1 << i)) {
            groups = *data++;
            for (j = 0; j < groups; j++) {
                data++;
                size = *data++;
                data += size * 3;
                total += size;
            }
        }
    }
    return total;
}

static s32 func_801A0EDC(BattleEffectSlot *arg0) {
    func_801A0EDC_scratch *scratch;
    struct EffectAttachment *attachment;
    s32 count;

    scratch = func_800B3698(sizeof(func_801A0EDC_scratch));
    scratch->unk20.unk0 = arg0->unk07C;
    count = func_801A0E44(arg0->unk060.mesh, &scratch->unk20.unk0);
    attachment = arg0->unk078;
    if (attachment != NULL) {
        scratch->unk20.unk0 = 0xFFFFFFFF;
        count += func_801A0E44(attachment->mesh, &scratch->unk20.unk0);
    }
    func_800B36B8(sizeof(func_801A0EDC_scratch));
    return count;
}

s32 func_801A0F68(func_801A0F68_arg0 *arg0) {
    MATRIX mtx;
    VECTOR scale;
    BattleEffectPrim *prim;

    prim = func_800B3698(sizeof(BattleEffectPrim));
    RotMatrix(&arg0->unk20, &mtx);
    if (arg0->unkC > 21) {
        scale.vx = scale.vy = scale.vz = ONE - ((arg0->unkC - 22) << 12) / 12;
        ScaleMatrix(&mtx, &scale);
    }
    mtx.t[0] = arg0->unk10.vx;
    mtx.t[1] = arg0->unk10.vy;
    mtx.t[2] = arg0->unk10.vz;
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim->dispatch = D_801A4E44;
    prim->flags = 0;
    D_801CE434 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801CE434);
    func_800B36B8(sizeof(BattleEffectPrim));
    arg0->unk18.vy += 20;
    arg0->unk10.vx += arg0->unk18.vx;
    arg0->unk10.vy += arg0->unk18.vy;
    arg0->unk10.vz += arg0->unk18.vz;
    if (arg0->unk10.vy >= 0 && arg0->unk18.vy > 0) {
        arg0->unk18.vy = -arg0->unk18.vy - 20;
        arg0->unk28.vx = -arg0->unk28.vx;
        arg0->unk28.vy = -arg0->unk28.vy;
        arg0->unk28.vz = -arg0->unk28.vz;
    }
    arg0->unk20.vx += arg0->unk28.vx;
    arg0->unk20.vy += arg0->unk28.vy;
    arg0->unk20.vz += arg0->unk28.vz;
    arg0->unkC++;
    return arg0->unkC > 29 ? 2 : 0;
}

s32 func_801A1148(func_801A1148_arg0 *arg0) {
    SVECTOR pos;
    VECTOR unused; // never used, but the stack frame only matches with it
    MATRIX mtx;
    VECTOR trans;
    func_801A18CC_arg0 *parent;
    BattleEffectPrim *prim;
    s16 angle;
    s16 radius;
    s16 scale;

    parent = arg0->unk10;
    prim = func_800B3698(sizeof(BattleEffectPrim));
    angle = arg0->unkE + parent->unk26;
    radius = rsin(arg0->unkE >> 1) >> 3;
    pos.vx = (rcos(angle) * radius) >> 12;
    pos.vy = -(rsin(angle) * radius) >> 12;
    pos.vz = (arg0->unkE * parent->unk28) >> 12;
    SetRotMatrix(&parent->unk44);
    trans.vx = parent->unk34.vx;
    trans.vy = parent->unk34.vy;
    trans.vz = parent->unk34.vz;
    // SetTransMatrix only reads the matrix's t, so it gets the address that puts t on trans
    SetTransMatrix((MATRIX *)((u8 *)&trans - (u32)&((MATRIX *)NULL)->t));
    gte_ldv0(&pos);
    gte_rt();
    gte_stlvnl(mtx.t);
    scale = arg0->unkE + 0x400;
    mtx.m[2][2] = ONE;
    mtx.m[0][1] = mtx.m[0][2] = mtx.m[1][0] = mtx.m[1][2] = mtx.m[2][0] = mtx.m[2][1] = 0;
    mtx.m[0][0] = mtx.m[1][1] = scale;
    MulMatrix2(&parent->unk44, &mtx);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    prim->dispatch = D_801A4ADC;
    D_801CE434 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801CE434);
    func_800B36B8(sizeof(BattleEffectPrim));
    arg0->unkE += 0x80;
    return arg0->unkE >= ONE ? 2 : 0;
}

s32 func_801A1334(func_801A1334_arg0 *arg0) {
    void **head;
    BattleSpritePrim *prim;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    head = &D_801CE434;
    prim->anim = &D_801A5034;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk10.vx += arg0->unk18.vx;
    arg0->unk10.vy += arg0->unk18.vy;
    arg0->unk10.vz += arg0->unk18.vz;
    arg0->unkC++;
    return arg0->unkC > 12 ? 2 : 0;
}

static s32 func_801A1418(func_801A1334_arg0 *arg0) {
    void **head;
    BattleSpritePrim *prim;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    head = &D_801CE434;
    prim->anim = &D_801A5194;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk10.vx += arg0->unk18.vx;
    arg0->unk10.vy += arg0->unk18.vy;
    arg0->unk10.vz += arg0->unk18.vz;
    arg0->unkC++;
    return arg0->unkC > 7 ? 2 : 0;
}

s32 func_801A14FC(func_801A14FC_arg0 *arg0) {
    func_801A1334_arg0 *task;
    s32 index;
    s32 i;

    if (arg0->unk22 != 0) {
        arg0->unk22--;
        return 0;
    }
    if (arg0->unkC == 0) {
        switch (arg0->unk20) {
        case 0:
            func_800C2AB0(arg0->unk1C, 5);
            arg0->unkE = 10;
            break;
        case 1:
            func_800C2AB0(arg0->unk1C, 5);
            arg0->unkE = 10;
            break;
        }
        switch (arg0->unk1C - D_800EF2D0) {
        case 3:
            func_800AB488(3, 10);
            break;
        case 4:
            func_800AB488(4, 1);
            break;
        }
    }
    if (arg0->unk14 == 0) {
        arg0->unk1C->flags |= BATTLE_SLOT_FLAG_UNK08;
    } else {
        arg0->unk14--;
    }
    if (arg0->unkE == 0) {
        arg0->unk1C->unkC += 160;
    } else {
        index = (rand() * arg0->unk16) >> 16;
        // The match needs the count to go down.
        for (i = 2; i != 0; i--) {
            task = func_800B2A84(&D_801A53A8, func_801A1418);
            if (task != NULL) {
                effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
                func_801A0D44(arg0->unk1C, index, &task->unk10);
                task->unk10.pad = (rand() & 0x7FF) + 0xC00;
                task->unk18.vx = (arg0->unk10->unk2C << 7) / arg0->unk10->unk28;
                task->unk18.vy = 0;
                task->unk18.vz = (arg0->unk10->unk30 << 7) / arg0->unk10->unk28;
                index += arg0->unk16 >> 1;
            }
        }
        if (--arg0->unkE == 0) {
            arg0->unk28 = 256;
            arg0->unk26 = -200;
            switch (arg0->unk20) {
            case 0:
                arg0->unk24 = 100;
                break;
            case 1:
                arg0->unk24 = -100;
                break;
            }
        }
    }
    arg0->unk1C->pos.vx += arg0->unk24;
    arg0->unk1C->pos.vy += arg0->unk26;
    arg0->unk1C->pos.vz += arg0->unk28;
    arg0->unk1C->flags |= BATTLE_SLOT_FLAG_UNK1000;
    arg0->unkC++;
    if (arg0->unkC >= 50) {
        arg0->unk1C->flags |= BATTLE_SLOT_FLAG_UNK04;
        arg0->unk1C->flags &= ~BATTLE_SLOT_FLAG_UNK1000;
        return 2;
    }
    return 0;
}

static void func_801A1818(func_801A18CC_arg0 *arg0, s32 arg1) {
    func_801A14FC_arg0 *task;

    task = func_800B2A84(&D_801A5378, func_801A14FC);
    if (task != NULL) {
        effectFillWords((s32 *)&task->unkC, 0, 8); // clears unkC to the end of the struct as words
        task->unk10 = arg0;
        task->unk1C = arg0->unk10[arg1];
        task->unk16 = func_801A0EDC(task->unk1C);
        task->unk28 = 8;
        task->unk20 = arg1;
        switch (arg1) {
            case 0:
                task->unk22 = 10;
                task->unk14 = 15;
                break;
            case 1:
                task->unk22 = 2;
                task->unk14 = 15;
                break;
        }
    }
}

s32 func_801A18CC(func_801A18CC_arg0 *arg0) {
    MATRIX mtx;
    VECTOR dir;
    MATRIX scale;
    MATRIX view;
    SVECTOR from;
    SVECTOR to;
    SVECTOR pos;
    func_801A0B44_arg0 *work;
    SVECTOR *src;
    SVECTOR *dst;
    SVECTOR *ground;
    func_801A1334_arg0 *spark;
    func_801A0F68_arg0 *piece;
    func_801A1148_arg0 *ring;
    void **head;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 radius;
    s16 angle;
    s32 level;
    u32 time;
    s32 i;
    s32 j;

    time = arg0->unkC;
    arg0->unk34.vy = -4000;
    arg0->unk34.vz = -4000;
    if (time < FUNC_801A18CC_LENGTH) {
        work = func_800B3698(sizeof(func_801A0B44_arg0));
        if (time == 0) {
            func_800C4784(D_801A5270, 0, &D_801CE3F8.unk0);
        }
        src = D_801CE438->unk14FC;
        dst = D_801A255C;
        func_801A00B8(arg0->unk24, &mtx);
        SetRotMatrix(&mtx);
        // SetTransMatrix only reads the matrix's t, so it gets the address that puts t on unk8
        SetTransMatrix((MATRIX *)((u8 *)&D_801CE3F8.unk8 - (u32)&((MATRIX *)NULL)->t));
        // The match needs this loop and the one below to count down.
        for (i = D_801A255C_COUNT; i != 0; src++, i--, dst++) {
            gte_ldv0(src);
            gte_rt();
            gte_stsv(dst);
            angle = src->pad + arg0->unk26;
            radius = rsin(src->pad >> 1) >> 3;
            dst->vx += (rcos(angle) * radius) >> 12;
            dst->vy -= (rsin(angle) * radius) >> 12;
        }
        if (time >= 15) {
            arg0->unk20 += arg0->unk22;
            if (arg0->unk20 >= ONE) {
                arg0->unk20 -= ONE;
                if (arg0->unk1C != arg0->unk1E) {
                    arg0->unk3C = arg0->unk10[arg0->unk1E]->pos;
                    func_801A1818(arg0, arg0->unk1E);
                }
                arg0->unk1C = arg0->unk1E;
                arg0->unk1E++;
                if (arg0->unk1E >= arg0->unkE) {
                    arg0->unk1E = arg0->unkE - 1;
                }
            }
        }
        if (arg0->unk1C == 1) {
            pos.vx = (arg0->unk10[arg0->unk1E]->pos.vx + arg0->unk3C.vx) >> 1;
            pos.vy = (arg0->unk10[arg0->unk1E]->pos.vy + arg0->unk3C.vy) >> 1;
            pos.vz = (arg0->unk10[arg0->unk1E]->pos.vz + arg0->unk3C.vz) >> 1;
        } else {
            from = arg0->unk10[arg0->unk1C]->pos;
            to = arg0->unk10[arg0->unk1E]->pos;
            pos.vx = from.vx + (((to.vx - from.vx) * arg0->unk20) >> 12);
            pos.vy = from.vy + (((to.vy - from.vy) * arg0->unk20) >> 12);
            pos.vz = from.vz + (((to.vz - from.vz) * arg0->unk20) >> 12);
        }
        arg0->unk34.vx = pos.vx;
        arg0->unk2C = dx = pos.vx - arg0->unk34.vx;
        dy = pos.vy - arg0->unk34.vy;
        arg0->unk30 = dz = pos.vz - arg0->unk34.vz;
        scale.m[2][2] = arg0->unk28 = SquareRoot0(dx * dx + dy * dy + dz * dz);
        if (time < 8) {
            level = rsin((time << 10) / 8);
            scale.m[2][2] = (scale.m[2][2] * level) >> 12;
            work->unk8 = ONE - level;
            *(s32 *)&work->unk4 = 0;
        } else if (time >= 63) {
            work->unk8 = rsin(((time - 62) << 10) / 8);
            *(s32 *)&work->unk4 = 0;
        } else {
            work->unk8 = 0;
        }
        scale.m[0][0] = scale.m[1][1] = ONE;
        scale.m[0][1] = scale.m[0][2] = scale.m[1][0] = scale.m[1][2] = scale.m[2][0] = scale.m[2][1] = 0;
        dir.vx = -dx;
        dir.vy = -dy;
        dir.vz = dz;
        func_800B51F8(&dir, &arg0->unk44);
        mtx = arg0->unk44;
        MulMatrix(&mtx, &scale);
        mtx.t[0] = arg0->unk34.vx;
        mtx.t[1] = arg0->unk34.vy;
        mtx.t[2] = arg0->unk34.vz;
        CompMatrix(&D_800F02C8, &mtx, &view);
        SetRotMatrix(&view);
        SetTransMatrix(&view);
        work->unk10.x = work->unk10.y = 0;
        work->unk10.w = work->unk10.h = 256;
        work->unk18.x = work->unk18.y = 0;
        work->unk18.w = 128;
        work->unk18.h = 256;
        work->unkC = (time * 16) & 0x7F;
        work->unk0 = D_801A2554;
        head = &D_801CE434;
        *head = func_801A0B44(work, D_800FA5E8->ot, 2, *head);
        func_800B36B8(sizeof(func_801A0B44_arg0));
    }
    time = arg0->unkC - 5;
    if (time < 60) {
        ground = D_801A255C;
        SetRotMatrix(&mtx);
        SetTransMatrix(&mtx);
        for (j = D_801A255C_COUNT; j != 0; j--, ground++) {
            gte_ldv0(ground);
            gte_rt();
            gte_stsv(&from);
            if (from.vy < 0) {
                continue;
            }
            if (rand() < 2048) {
                spark = func_800B2A84(&D_801A53A8, func_801A1334);
                if (spark != NULL) {
                    effectFillWords((s32 *)&spark->unkC, 0, (sizeof(*spark) - sizeof(spark->node)) / sizeof(s32));
                    spark->unk10 = from;
                    spark->unk10.pad = (rand() & 0x7FF) + 0x800;
                    spark->unk18.vx = (dx << 7) / arg0->unk28;
                    spark->unk18.vy = -50;
                    spark->unk18.vz = (dz << 7) / arg0->unk28;
                }
            }
            if (time < 50 && rand() < 2048) {
                piece = func_800B2A84(&D_801A5388, func_801A0F68);
                if (piece != NULL) {
                    effectFillWords((s32 *)&piece->unkC, 0, (sizeof(*piece) - sizeof(piece->node)) / sizeof(s32));
                    piece->unk10 = from;
                    piece->unk10.pad = (rand() & 0x7FF) + 0x800;
                    piece->unk18.vx = (dx << 6) / arg0->unk28;
                    piece->unk18.vy = -(rand() & 0x7F) - 128;
                    piece->unk18.vz = (dz << 6) / arg0->unk28;
                    piece->unk28.vx = (rand() & 0x3FF) - 0x200;
                    piece->unk28.vy = (rand() & 0x3FF) - 0x200;
                    piece->unk28.vz = (rand() & 0x3FF) - 0x200;
                }
            }
        }
    }
    time = arg0->unkC;
    if (time < 37 && (time & 3) == 0) {
        ring = func_800B2A84(&D_801A5398, func_801A1148);
        if (ring != NULL) {
            effectFillWords((s32 *)&ring->unkC, 0, (sizeof(*ring) - sizeof(ring->node)) / sizeof(s32));
            ring->unk10 = arg0;
        }
    }
    arg0->unk24 -= 100;
    arg0->unk26 += 100;
    if (arg0->unkC >= FUNC_801A18CC_LENGTH) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

s32 func_801A2128(func_801A2128_arg0 *arg0) {
    VECTOR unused; // never used, but the stack frame only matches with it
    func_801A18CC_arg0 *task;
    SVECTOR *src;
    SVECTOR *dst;
    s32 min;
    s32 max;
    s32 countA;
    s32 countB;
    s32 countC;
    s32 countD;
    s32 countE;
    s32 i;
    s32 j;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801CE434 = D_801CE438->unk1E9C[0];
    } else {
        arg0->unk10 = 1;
        D_801CE434 = D_801CE438->unk1E9C[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;

            // The match needs this loop and the next one to count down.
            src = D_801A255C;
            min = max = src->vz;
            src++;
            for (i = D_801A255C_COUNT - 1; i != 0; src++, i--) {
                if (src->vz < min) {
                    min = src->vz;
                } else if (src->vz > max) {
                    max = src->vz;
                }
            }
            max -= min;
            src = D_801A255C;
            dst = D_801CE438->unk14FC;
            for (i = D_801A255C_COUNT; i != 0; src++, dst++, i--) {
                *dst = *src;
                dst->pad = (dst->vz << 12) / max;
            }
            func_800B2A00(&D_801A53B8, &D_801CE438->unk1498, sizeof(D_801CE438->unk1498), 1);
            func_800B2A00(&D_801A53A8, D_801CE438->unk498, sizeof(D_801CE438->unk498[0]), 128);
            func_800B2A00(&D_801A5398, D_801CE438->unk358, sizeof(D_801CE438->unk358[0]), 16);
            func_800B2A00(&D_801A5388, D_801CE438->unk58, sizeof(D_801CE438->unk58[0]), 16);
            func_800B2A00(&D_801A5378, D_801CE438->unk0, sizeof(D_801CE438->unk0[0]), 2);
        }
        task = func_800B2A84(&D_801A53B8, func_801A18CC);
        if (task != NULL) {
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
            task->unk1E = 1;
            task->unkE = D_801CE410->anims->unk010;
            for (j = 0; j < task->unkE; j++) {
                task->unk10[j] = &D_800EF2D0[D_801CE410->anims->parts[j].half[0].unk0];
            }
            task->unk22 = (task->unkE << 12) / 60;
            func_801A1818(task, 0);
        }
    }
    countA = func_800B2B68(&D_801A53B8);
    countB = func_800B2B68(&D_801A53A8);
    countC = func_800B2B68(&D_801A5398);
    countD = func_800B2B68(&D_801A5388);
    countE = func_800B2B68(&D_801A5378);
    if (arg0->unkF != 0 && countA == 0 && countB == 0 && countC == 0 && countD == 0 && countE == 0) {
        return 2;
    }
    arg0->unkC++;
    if (arg0->unkC >= 10) {
        arg0->unkC = 10;
    }
    return 0;
}

func_800B2A84_List *func_801A24BC(EffectAnimSet *arg0) {
    func_801A2128_arg0 *task;

    func_800BB084(&D_801A53D8);
    // the image is in VRAM now, so its memory is reused
    D_801CE438 = &D_801A53D8;
    D_801CE410 = arg0;
    func_800B2A00(&D_801A53C8, &D_801CE420, sizeof(D_801CE420), 1);
    task = func_800B2A84(&D_801A53C8, func_801A2128);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    return &D_801A53C8;
}
