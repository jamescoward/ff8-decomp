/**
 * @file effect_011_0D38.c
 * @brief Storm Breath
 */
#include "common.h"
#include "effect/effect_011_0D38.h"
#include "battle/bc_object10.h"
#include "battle/bc_object16.h"
#include "effect/lib/emit.h"
#include "effect/lib/fill.h"
#include "effect/lib/interpolate.h"
#include "effect/lib/pose.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ s16 unkE;
    /** 0x010 */ BattleEffectSlot *unk10[3];
    /** 0x01C */ u8 unk1C[3];
    /** 0x01F */ u8 pad1F;
    /** 0x020 */ s16 unk20;
    /** 0x022 */ s16 unk22;
    /** 0x024 */ s16 unk24;
    /** 0x026 */ s16 unk26;
    /** 0x028 */ s16 unk28;
    /** 0x02A */ s16 unk2A;
    /** 0x02C */ s16 unk2C;
    /** 0x02E */ u8 pad2E[2];
    /** 0x030 */ s32 unk30;
    /** 0x034 */ SVECTOR unk34;
    /** 0x03C */ SVECTOR unk3C;
    /** 0x044 */ MATRIX unk44;
    /** 0x064 */ s32 unk64[296];
} func_801A2688_arg0;

typedef struct {
    /** 0x00 */ MATRIX *unk0;
    /** 0x04 */ u32 *unk4;
    /** 0x08 */ SVECTOR *unk8;
    /** 0x0C */ u8 padC[4];
} func_801A2688_request; // the stack frame has no room for the last word of EffectDrawRequest

#define D_801A3A10_COUNT 308

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[2];
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
} func_801A227C_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ func_801A2688_arg0 *unk10;
} func_801A2090_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[2];
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ SVECTOR unk28;
} func_801A1EB0_arg0;

typedef struct {
    /** 0x0000 */ u8 pad0[0x1D4];
    /** 0x01D4 */ func_801A1EB0_arg0 unk1D4[16];
    /** 0x04D4 */ func_801A2090_arg0 unk4D4[16];
    /** 0x0614 */ func_801A227C_arg0 unk614[128];
    /** 0x1614 */ func_801A2688_arg0 unk1614;
    /** 0x1B18 */ SVECTOR unk1B18[D_801A3A10_COUNT];
    /** 0x24B8 */ SVECTOR unk24B8[64];
    /** 0x26B8 */ u8 unk26B8[2][0x10000];
} D_801A9F44_data;

extern D_801A9F44_data *D_801D2FD0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3510_arg0;

extern func_801A3510_arg0 D_801D2FB8;

extern BattleEffectSlot *D_801D2FAC;

extern EffectAnimSet *D_801D2FA8;

extern D_801A9F44_data D_801A9F44;

extern func_800B2A84_List D_801A9F34;

extern func_800B2A84_List D_801A9F24;

extern func_800B2A84_List D_801A9F14;

extern func_800B2A84_List D_801A9F04;

extern func_800B2A84_List D_801A9EF4;

extern SVECTOR D_801A3A10[D_801A3A10_COUNT];

extern u8 D_801A9D6C[];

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
} func_801A1A8C_arg0;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} func_801A1B14_arg1;

typedef struct {
    /** 0x00 */ u8 pad0[0x20];
    /** 0x20 */ func_801A1B14_arg1 unk20;
} func_801A1E24_scratch;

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
} func_801A1074_packet;

typedef struct {
    /** 0x00 */ u8 pad0[0x8];
    /** 0x08 */ s32 unk8[1]; // byte offsets from the start of this struct
} func_801A0D38_model;

typedef struct {
    /** 0x00 */ func_801A0D38_model *unk0;
} func_801A0D38_arg0;

static void func_801A0D38(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);
static void func_801A0F8C(s16 arg0, MATRIX *arg1);
static void func_801A1000(s16 arg0, MATRIX *arg1);
static void *func_801A1074(func_801A1A8C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
static void *func_801A154C(func_801A1A8C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
static void *func_801A1A8C(func_801A1A8C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
static s32 func_801A1B14(EffectMesh *arg0, func_801A1B14_arg1 *arg1);
static void func_801A1C8C(BattleEffectSlot *arg0, s32 arg1, SVECTOR *arg2);
static s32 func_801A1D8C(EffectMesh *arg0, func_801A1B14_arg1 *arg1);
static s32 func_801A1E24(BattleEffectSlot *arg0);
s32 func_801A2688(func_801A2688_arg0 *arg0);
static s32 func_801A3510(func_801A3510_arg0 *arg0);

extern void *D_801D2FCC;

extern BattleSpriteAnim D_801A64E8;

extern BattleSpriteAnim D_801A6648;

extern BattleSpriteAnim D_801A6724;

extern BattleSpriteAnim D_801A6868;

extern s32 D_801A5F90[];

extern s32 D_801A62F8[];

extern s32 D_801A3A08[];

extern EffectPoseModel D_801A69AC;

extern EffectPoseModel D_801A76B8;

extern u8 D_801A9C58[];

extern MATRIX D_801D2F50;

extern u32 D_801D2F74[];

extern u32 D_801D2F9C[];

static s32 func_801A1EB0(func_801A1EB0_arg0 *arg0);
static s32 func_801A25A4(func_801A227C_arg0 *arg0);

static void func_801A0D38(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    // EffectPartFn fixes the parameter type, but the pose state starts with a pointer to the model.
    func_801A0D38_arg0 *pose = (func_801A0D38_arg0 *)arg0;
    BattleEffectPrim *prim;
    func_801A0D38_model *model;
    EffectVertexAnim *anim;
    SVECTOR *verts;
    MATRIX m;
    VECTOR scale;

    // The first two scale halves and the four colour bytes are read a word at a time.
    if ((*(s32 *)arg1->scale | arg1->scale[2]) == 0) {
        return;
    }
    if (arg1->depth >= ONE && *(u32 *)&arg1->colour == 0) {
        return;
    }
    prim = func_800B3698(sizeof(BattleEffectPrim));
    model = pose->unk0;
    anim = (EffectVertexAnim *)((u8 *)model + model->unk8[arg1->mesh]);
    prim->dispatch = (s32 *)anim;
    if (arg1->frameA == arg1->frameB) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->unk04 = (s32 *)verts;
    } else if (arg1->weight == 0) {
        if (arg1->frameA == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameA * anim->count];
        }
        prim->unk04 = (s32 *)verts;
    } else if (arg1->weight == ONE) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->unk04 = (s32 *)verts;
    } else {
        // The match needs anim read back from the primitive here.
        effectInterpolateFrames((EffectVertexAnim *)prim->dispatch, arg1->frameA, arg1->frameB, arg1->weight,
                                arg2->unk08);
        prim->unk04 = arg2->unk08;
    }
    RotMatrixYXZ((SVECTOR *)arg1->rot, &m);
    m.t[0] = arg1->pos[0];
    m.t[1] = arg1->pos[1];
    m.t[2] = arg1->pos[2];
    CompMatrix(arg2->m, &m, &m);
    if (*(s32 *)arg1->scale != ((ONE << 16) | ONE) || arg1->scale[2] != ONE) {
        scale.vx = arg1->scale[0];
        scale.vy = arg1->scale[1];
        scale.vz = arg1->scale[2];
        ScaleMatrix(&m, &scale);
    }
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->flags = (u16)arg2->colours[arg1->index] | BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    prim->depth = arg1->depth;
    if (prim->depth != 0) {
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        prim->unk08.word = *(u32 *)&arg1->colour;
    }
    D_801D2FCC = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D2FCC);
    func_800B36B8(sizeof(BattleEffectPrim));
}

static void func_801A0F8C(s16 arg0, MATRIX *arg1) {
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

static void func_801A1000(s16 arg0, MATRIX *arg1) {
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

static void *func_801A1074(func_801A1A8C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitTexQuad *entry;
    func_801A1074_packet *quad;
    func_801A1074_packet *prim;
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
                quad = (func_801A1074_packet *)(twin + 1);
                ot = &arg1[arg0->unk30 >> arg2];
                setTexWindow(twin, &arg0->unk10);
                addPrim(ot, twin);
                addPrim(ot, prim);
                twin = (DR_TWIN *)quad;
                quad = (func_801A1074_packet *)(twin + 1);
                setTexWindow(twin, &arg0->unk18);
                addPrim(ot, twin);
            }
        }
    }
    arg0->unk24 = (s32 *)entry;
    return quad;
}

static void *func_801A154C(func_801A1A8C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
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

static void *func_801A1A8C(func_801A1A8C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    s32 *words = arg0->unk0; // the match needs this second pointer into the file
    s32 *file = words;

    words += 2;
    arg0->unk20 = words;
    file = (s32 *)((u8 *)file + file[0]); // the first word is an offset in bytes
    arg0->unk24 = file + 3;
    arg3 = func_801A1074(arg0, arg1, arg2, arg3);
    arg0->unk24 += 3;
    return func_801A154C(arg0, arg1, arg2, arg3);
}

static s32 func_801A1B14(EffectMesh *arg0, func_801A1B14_arg1 *arg1) {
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

static void func_801A1C8C(BattleEffectSlot *arg0, s32 arg1, SVECTOR *arg2) {
    func_801A1E24_scratch *scratch;
    struct EffectAttachment *attachment;
    struct EffectAttachment *model;
    s32 found;

    scratch = func_800B3698(sizeof(func_801A1E24_scratch));
    model = &arg0->unk060;
    scratch->unk20.unk4 = arg1;
    scratch->unk20.unk0 = arg0->unk07C;
    func_800BD1B4(model, &arg0->mtx);
    found = func_801A1B14(model->mesh, &scratch->unk20);
    func_800BC420(model);
    if (found == 0) {
        attachment = arg0->unk078;
        if (attachment != NULL) {
            scratch->unk20.unk0 = 0xFFFFFFFF;
            func_800BD1B4(attachment, &arg0->mtx);
            func_801A1B14(attachment->mesh, &scratch->unk20);
            func_800BC420(attachment);
        }
    }
    *arg2 = scratch->unk20.unk8;
    func_800B36B8(sizeof(func_801A1E24_scratch));
}

static s32 func_801A1D8C(EffectMesh *arg0, func_801A1B14_arg1 *arg1) {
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
        if (arg1->unk0 & (1 << i)) {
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

static s32 func_801A1E24(BattleEffectSlot *arg0) {
    func_801A1E24_scratch *scratch;
    struct EffectAttachment *attachment;
    s32 count;

    scratch = func_800B3698(sizeof(func_801A1E24_scratch));
    scratch->unk20.unk0 = arg0->unk07C;
    count = func_801A1D8C(arg0->unk060.mesh, &scratch->unk20);
    attachment = arg0->unk078;
    if (attachment != NULL) {
        scratch->unk20.unk0 = 0xFFFFFFFF;
        count += func_801A1D8C(attachment->mesh, &scratch->unk20);
    }
    func_800B36B8(sizeof(func_801A1E24_scratch));
    return count;
}

static s32 func_801A1EB0(func_801A1EB0_arg0 *arg0) {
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
    prim->dispatch = D_801A62F8;
    prim->flags = 0;
    D_801D2FCC = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D2FCC);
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

s32 func_801A2090(func_801A2090_arg0 *arg0) {
    SVECTOR pos;
    VECTOR unused; // never used, but the stack frame only matches with it
    MATRIX mtx;
    VECTOR trans;
    func_801A2688_arg0 *parent;
    BattleEffectPrim *prim;
    s16 angle;
    s16 radius;
    s16 scale;

    parent = arg0->unk10;
    prim = func_800B3698(sizeof(BattleEffectPrim));
    angle = arg0->unkE + parent->unk2A;
    radius = rsin(arg0->unkE >> 1) >> 3;
    pos.vx = (rcos(angle) * radius) >> 12;
    pos.vy = -(rsin(angle) * radius) >> 12;
    pos.vz = (arg0->unkE * parent->unk30) >> 12;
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
    prim->dispatch = D_801A5F90;
    D_801D2FCC = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D2FCC);
    func_800B36B8(sizeof(BattleEffectPrim));
    arg0->unkE += 0x80;
    return arg0->unkE >= ONE ? 2 : 0;
}

s32 func_801A227C(func_801A227C_arg0 *arg0) {
    void **head;
    BattleSpritePrim *prim;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    head = &D_801D2FCC;
    prim->anim = &D_801A64E8;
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

s32 func_801A2360(func_801A227C_arg0 *arg0) {
    SVECTOR pos;
    void **head;
    BattleSpritePrim *prim;
    s32 weight;
    s32 rest;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    weight = (arg0->unkC << 12) / 12;
    rest = ONE - weight;
    gte_lddp(weight);
    gte_ldsv(&D_801D2FD0->unk1614.unk34);
    gte_gpf1();
    gte_lddp(rest);
    gte_ldsv(&arg0->unk10);
    gte_gpl1();
    gte_stsv(&pos);
    func_800C96E4(&pos, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    head = &D_801D2FCC;
    prim->anim = &D_801A6868;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC++;
    return arg0->unkC > 11 ? 2 : 0;
}

s32 func_801A24C0(func_801A227C_arg0 *arg0) {
    void **head;
    BattleSpritePrim *prim;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    head = &D_801D2FCC;
    prim->anim = &D_801A6724;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk10.vx += arg0->unk18.vx;
    arg0->unk10.vy += arg0->unk18.vy;
    arg0->unk10.vz += arg0->unk18.vz;
    arg0->unkC++;
    return arg0->unkC > 11 ? 2 : 0;
}

static s32 func_801A25A4(func_801A227C_arg0 *arg0) {
    void **head;
    BattleSpritePrim *prim;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    head = &D_801D2FCC;
    prim->anim = &D_801A6648;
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

s32 func_801A2688(func_801A2688_arg0 *arg0) {
    MATRIX m;
    u32 frame;
    s32 dx;
    s32 dy;
    s32 dz;

    // The match needs every loop in this function to count down.
    func_800B3960(D_801D2FAC, 0x1D, 0x400, &arg0->unk34);
    if (arg0->unkC == 8) {
        func_800C4784(D_801A9C58, 0, &arg0->unk34);
    }
    frame = arg0->unkC - 25;
    if (frame < 50) {
        VECTOR dir;
        MATRIX scale;
        MATRIX view;
        SVECTOR from;
        SVECTOR to;
        SVECTOR target;
        func_801A1A8C_arg0 *prim;
        SVECTOR *src;
        SVECTOR *dst;
        s32 i;
        s16 phase;
        s16 angle;
        s32 radius;
        s32 sin;

        prim = func_800B3698(sizeof(func_801A1A8C_arg0));
        dst = D_801A3A10;
        src = D_801D2FD0->unk1B18;
        func_801A1000(arg0->unk28, &m);
        SetRotMatrix(&m);
        SetTransMatrix(&D_801D2F50);
        for (i = D_801A3A10_COUNT; i != 0; src++, dst++, i--) {
            gte_ldv0(src);
            gte_rt();
            gte_stsv(dst);
            phase = src->pad;
            angle = phase + arg0->unk2A;
            radius = rsin(phase >> 1) >> 3;
            dst->vx += (rcos(angle) * radius) >> 12;
            dst->vy -= (rsin(angle) * radius) >> 12;
        }
        func_800B3960(arg0->unk10[arg0->unk20], FUNC_800B3960_UNK_F1, 0, &from);
        func_800B3960(arg0->unk10[arg0->unk22], FUNC_800B3960_UNK_F1, 0, &to);
        target.vx = from.vx + (((to.vx - from.vx) * arg0->unk24) >> 12);
        target.vy = from.vy + (((to.vy - from.vy) * arg0->unk24) >> 12);
        target.vz = from.vz + (((to.vz - from.vz) * arg0->unk24) >> 12);
        if (frame >= 5) {
            arg0->unk24 += arg0->unk26;
            if (arg0->unk24 >= ONE) {
                func_800BFE1C(&D_801D2FA8->anims->parts[arg0->unk1C[arg0->unk20]]);
                if (arg0->unk20 != arg0->unk22) {
                    arg0->unk2C = func_801A1E24(arg0->unk10[arg0->unk22]);
                }
                arg0->unk24 -= ONE;
                arg0->unk20 = arg0->unk22;
                arg0->unk22++;
                if (arg0->unk22 >= arg0->unkE) {
                    arg0->unk22 = arg0->unkE - 1;
                }
            }
        }
        dx = target.vx - arg0->unk34.vx;
        dy = target.vy - arg0->unk34.vy;
        dz = target.vz - arg0->unk34.vz;
        scale.m[2][2] = arg0->unk30 = SquareRoot0(dx * dx + dy * dy + dz * dz);
        if (frame < 8) {
            sin = rsin((frame << 10) / 8);
            scale.m[2][2] = (scale.m[2][2] * sin) >> 12;
            prim->unk8 = ONE - sin;
            *(s32 *)&prim->unk4 = 0; // the four colour bytes are cleared in one store
        } else if (frame >= 43) {
            prim->unk8 = rsin(((frame - 42) << 10) / 8);
            *(s32 *)&prim->unk4 = 0;
        } else {
            prim->unk8 = 0;
        }
        scale.m[0][0] = scale.m[1][1] = ONE;
        scale.m[0][1] = scale.m[0][2] = scale.m[1][0] = scale.m[1][2] = scale.m[2][0] = scale.m[2][1] = 0;
        dir.vx = -dx;
        dir.vy = -dy;
        dir.vz = dz;
        func_800B51F8(&dir, &arg0->unk44);
        m = arg0->unk44;
        MulMatrix(&m, &scale);
        m.t[0] = arg0->unk34.vx;
        m.t[1] = arg0->unk34.vy;
        m.t[2] = arg0->unk34.vz;
        CompMatrix(&D_800F02C8, &m, &view);
        SetRotMatrix(&view);
        SetTransMatrix(&view);
        prim->unk10.x = prim->unk10.y = 0;
        prim->unk10.w = prim->unk10.h = 0x100;
        prim->unk18.x = prim->unk18.y = 0;
        prim->unk18.w = 0x80;
        prim->unk18.h = 0x100;
        prim->unkC = (frame * 16) & 0x7F;
        prim->unk0 = D_801A3A08;
        D_801D2FCC = func_801A1A8C(prim, D_800FA5E8->ot, 2, D_801D2FCC);
        func_800B36B8(sizeof(func_801A1A8C_arg0));
    }
    frame = arg0->unkC;
    if (frame < 24) {
        if (frame == 0) {
            effectPoseInit(&D_801A76B8, arg0->unk64, sizeof(arg0->unk64));
        }
        // The stack frame only matches with these locals in a block of their own.
        {
            SVECTOR rot;
            MATRIX local;
            func_801A2688_request req;
            MATRIX view;
            func_801A227C_arg0 *task;
            s32 angle;
            s32 i;

            rot.vy = D_801D2FAC->facing + 0x800;
            rot.vx = -0x80;
            rot.vz = 0;
            RotMatrix(&rot, &local);
            local.t[0] = arg0->unk34.vx;
            local.t[1] = arg0->unk34.vy;
            local.t[2] = arg0->unk34.vz;
            CompMatrix(&D_800F02C8, &local, &view);
            req.unk0 = &view;
            req.unk4 = D_801D2F74;
            req.unk8 = D_801D2FD0->unk24B8;
            effectPoseWalk(arg0->unk64, func_801A0D38, (EffectDrawRequest *)&req);
            rand();
            angle = rand();
            SetRotMatrix(&local);
            SetTransMatrix(&local);
            for (i = 2; i != 0; i--) {
                task = func_800B2A84(&D_801A9F14, func_801A2360);
                if (task != NULL) {
                    SVECTOR offset;

                    effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
                    offset.vx = rcos(angle) >> 2;
                    offset.vy = rsin(angle) >> 2;
                    offset.vz = (rand() & 0x3FF) + 0x400;
                    gte_ldv0(&offset);
                    gte_rt();
                    gte_stsv(&task->unk10);
                    angle += 0x800;
                    task->unk10.pad = (rand() & 0x3FF) + 0x800;
                }
            }
        }
    }
    if (arg0->unkC >= 29) {
        func_801A2688_request req;
        MATRIX view;

        view = arg0->unk44;
        if (arg0->unkC == 29) {
            arg0->unk3C = arg0->unk34;
            effectPoseInit(&D_801A69AC, arg0->unk64, 0x140);
        }
        view.t[0] = arg0->unk3C.vx;
        view.t[1] = arg0->unk3C.vy;
        view.t[2] = arg0->unk3C.vz;
        CompMatrix(&D_800F02C8, &view, &view);
        req.unk0 = &view;
        req.unk4 = D_801D2F9C;
        req.unk8 = D_801D2FD0->unk24B8;
        effectPoseWalk(arg0->unk64, func_801A0D38, (EffectDrawRequest *)&req);
    }
    frame = arg0->unkC - 35;
    if (frame < 30) {
        func_801A227C_arg0 *task;
        s32 index;
        s32 i;

        index = (rand() * arg0->unk2C) >> 16;
        for (i = 2; i != 0; i--) {
            task = func_800B2A84(&D_801A9F14, func_801A25A4);
            if (task != NULL) {
                effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
                func_801A1C8C(arg0->unk10[arg0->unk20], index, &task->unk10);
                task->unk10.pad = (rand() & 0x7FF) + 0xC00;
                task->unk18.vx = (dx << 7) / arg0->unk30;
                task->unk18.vy = 0;
                task->unk18.vz = (dz << 7) / arg0->unk30;
                index += arg0->unk2C >> 1;
            }
        }
    }
    frame = arg0->unkC - 30;
    if (frame < 40) {
        SVECTOR *src;
        func_801A227C_arg0 *task;
        func_801A1EB0_arg0 *debris;
        s32 i;

        src = D_801A3A10;
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        for (i = D_801A3A10_COUNT; i != 0; src++, i--) {
            SVECTOR pos;

            gte_ldv0(src);
            gte_rt();
            gte_stsv(&pos);
            if (pos.vy >= 0) {
                if (rand() < 0x800) {
                    task = func_800B2A84(&D_801A9F14, func_801A227C);
                    if (task != NULL) {
                        effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
                        task->unk10 = pos;
                        task->unk10.pad = (rand() & 0x7FF) + 0x800;
                        task->unk18.vx = (dx << 7) / arg0->unk30;
                        task->unk18.vy = -50;
                        task->unk18.vz = (dz << 7) / arg0->unk30;
                    }
                }
                if (frame < 30 && rand() < 0x800) {
                    debris = func_800B2A84(&D_801A9EF4, func_801A1EB0);
                    if (debris != NULL) {
                        effectFillWords((s32 *)&debris->unkC, 0,
                                        (sizeof(*debris) - sizeof(debris->node)) / sizeof(s32));
                        debris->unk10 = pos;
                        debris->unk10.pad = (rand() & 0x7FF) + 0x800;
                        debris->unk18.vx = (dx << 6) / arg0->unk30;
                        debris->unk18.vy = -(rand() & 0x7F) - 0x80;
                        debris->unk18.vz = (dz << 6) / arg0->unk30;
                        debris->unk28.vx = (rand() & 0x3FF) - 0x200;
                        debris->unk28.vy = (rand() & 0x3FF) - 0x200;
                        debris->unk28.vz = (rand() & 0x3FF) - 0x200;
                    }
                }
            }
        }
    }
    frame = arg0->unkC - 20;
    if (frame < 5) {
        MATRIX local;
        func_801A227C_arg0 *task;
        s32 angle;
        s32 i;

        func_801A0F8C(D_801D2FAC->facing, &local);
        local.t[0] = arg0->unk34.vx;
        local.t[1] = arg0->unk34.vy;
        local.t[2] = arg0->unk34.vz;
        SetRotMatrix(&local);
        SetTransMatrix(&local);
        angle = rand();
        for (i = 2; i != 0; i--) {
            task = func_800B2A84(&D_801A9F14, func_801A24C0);
            if (task != NULL) {
                SVECTOR offset;

                effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
                offset.vx = rcos(angle) >> 2;
                offset.vy = rsin(angle) >> 2;
                offset.vz = 0x100;
                gte_ldv0(&offset);
                gte_rt();
                gte_stsv(&task->unk18);
                offset.vx >>= 3;
                offset.vy >>= 3;
                offset.vz = 0;
                gte_ldv0(&offset);
                gte_rt();
                gte_stsv(&task->unk10);
                angle += 0x800;
                task->unk10.pad = (rand() & 0x7FF) + 0x800;
                task->unk18.vx = (task->unk10.vx - task->unk18.vx) >> 4;
                task->unk18.vy = (task->unk10.vy - task->unk18.vy) >> 4;
                task->unk18.vz = (task->unk10.vz - task->unk18.vz) >> 4;
            }
        }
    }
    frame = arg0->unkC - 25;
    if (frame < 40) {
        MATRIX local;
        func_801A227C_arg0 *task;
        s32 angle;
        s32 i;

        func_801A0F8C(D_801D2FAC->facing, &local);
        local.t[0] = arg0->unk34.vx;
        local.t[1] = arg0->unk34.vy;
        local.t[2] = arg0->unk34.vz;
        SetRotMatrix(&local);
        SetTransMatrix(&local);
        angle = rand();
        for (i = 2; i != 0; i--) {
            task = func_800B2A84(&D_801A9F14, func_801A24C0);
            if (task != NULL) {
                SVECTOR offset;

                effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
                offset.vx = rcos(angle) >> 2;
                offset.vy = rsin(angle) >> 2;
                offset.vz = 0x400;
                gte_ldv0(&offset);
                gte_rt();
                gte_stsv(&task->unk18);
                offset.vx >>= 3;
                offset.vy >>= 3;
                offset.vz = 0;
                gte_ldv0(&offset);
                gte_rt();
                gte_stsv(&task->unk10);
                angle += 0x800;
                task->unk10.pad = (rand() & 0x7FF) + 0x800;
                task->unk18.vx = (task->unk10.vx - task->unk18.vx) >> 4;
                task->unk18.vy = (task->unk10.vy - task->unk18.vy) >> 4;
                task->unk18.vz = (task->unk10.vz - task->unk18.vz) >> 4;
            }
        }
    }
    frame = arg0->unkC - 25;
    if (frame < 17 && (frame & 3) == 0) {
        func_801A2090_arg0 *task;

        task = func_800B2A84(&D_801A9F04, func_801A2090);
        if (task != NULL) {
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
            task->unk10 = arg0;
        }
    }
    arg0->unk28 -= 100;
    arg0->unk2A += 100;
    if (arg0->unkC >= 75) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

static s32 func_801A3510(func_801A3510_arg0 *arg0) {
    VECTOR unused; // never used, but the stack frame only matches with it
    func_801A2688_arg0 *task;
    SVECTOR *src;
    SVECTOR *dst;
    BattleEffectSlot *slotA;
    BattleEffectSlot *slotB;
    s32 countA;
    s32 countB;
    s32 countC;
    s32 countD;
    s32 min;
    s32 max;
    s32 i;
    s32 j;
    u8 index;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801D2FCC = D_801D2FD0->unk26B8[0];
    } else {
        arg0->unk10 = 1;
        D_801D2FCC = D_801D2FD0->unk26B8[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            // The match needs this loop and the next one to count down.
            src = D_801A3A10;
            min = max = src->vz;
            src++;
            for (i = D_801A3A10_COUNT - 1; i != 0; src++, i--) {
                if (src->vz < min) {
                    min = src->vz;
                } else if (src->vz > max) {
                    max = src->vz;
                }
            }
            max -= min;
            src = D_801A3A10;
            dst = D_801D2FD0->unk1B18;
            for (i = D_801A3A10_COUNT; i != 0; src++, dst++, i--) {
                *dst = *src;
                dst->pad = (dst->vz << 12) / max;
            }
            func_800B2A00(&D_801A9F24, &D_801D2FD0->unk1614, sizeof(D_801D2FD0->unk1614), 1);
            func_800B2A00(&D_801A9F14, D_801D2FD0->unk614, sizeof(D_801D2FD0->unk614[0]), 128);
            func_800B2A00(&D_801A9F04, D_801D2FD0->unk4D4, sizeof(D_801D2FD0->unk4D4[0]), 16);
            func_800B2A00(&D_801A9EF4, D_801D2FD0->unk1D4, sizeof(D_801D2FD0->unk1D4[0]), 16);
        }
        task = func_800B2A84(&D_801A9F24, func_801A2688);
        if (task != NULL) {
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
            task->unkE = D_801D2FA8->anims->unk010;
            for (i = 0; i < task->unkE; i++) {
                task->unk1C[i] = i;
                task->unk10[i] = &D_800EF2D0[D_801D2FA8->anims->parts[i].half[0].unk0];
            }
            for (i = 0; i < task->unkE - 1; i++) {
                for (j = i + 1; j < task->unkE; j++) {
                    slotA = task->unk10[i];
                    slotB = task->unk10[j];
                    if (slotA->pos.vx < slotB->pos.vx) {
                        task->unk10[i] = slotB;
                        task->unk10[j] = slotA;
                        index = task->unk1C[i];
                        task->unk1C[i] = task->unk1C[j];
                        task->unk1C[j] = index;
                    }
                }
            }
            if (task->unkE > 1) {
                task->unk22 = 1;
            } else {
                task->unk22 = 0;
            }
            task->unk26 = (task->unkE << 12) / 40;
            task->unk2C = func_801A1E24(task->unk10[0]);
        }
    }
    countA = func_800B2B68(&D_801A9F24);
    countB = func_800B2B68(&D_801A9F14);
    countC = func_800B2B68(&D_801A9F04);
    countD = func_800B2B68(&D_801A9EF4);
    if (arg0->unkF != 0 && countA == 0 && countB == 0 && countC == 0 && countD == 0) {
        return 2;
    }
    arg0->unkC++;
    if (arg0->unkC >= 10) {
        arg0->unkC = 10;
    }
    return 0;
}

func_800B2A84_List *func_801A3938(EffectAnimSet *arg0) {
    func_801A3510_arg0 *task;

    func_800BB084(&D_801A9F44);
    D_801D2FD0 = &D_801A9F44;
    D_801D2FA8 = arg0;
    D_801D2FAC = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A9F34, &D_801D2FB8, sizeof(D_801D2FB8), 1);
    task = func_800B2A84(&D_801A9F34, func_801A3510);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801A9D6C);
    return &D_801A9F34;
}
