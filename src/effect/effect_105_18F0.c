/**
 * @file effect_105_18F0.c
 * @brief Thundaga
 */
#include "common.h"
#include "psxsdk/libgte.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_105.h"
#include "effect/effect_105_16DC.h"
#include "effect/effect_105_18F0.h"
#include "effect/lib/fill.h"
#include "effect/lib/interpolate.h"
#include "effect/lib/pose.h"
#include "battle/bc_object14.h"
#include "battle/bc_object16.h"
#include "stage/stage.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/inline_c.h"

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
    /** 0x6 */ s16 unk6;
    /** 0x8 */ s16 unk8;
    /** 0xA */ s16 unkA;
} func_801A2E5C_arg1;

typedef struct {
    /** 0x00 */ func_801A2E5C_arg1 unk0;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ u8 pad12[0x24 - 0x12];
} func_801A2F54_arg0;

// func_801A18F0 reads its request as this record instead of an EffectDrawRequest.
typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR *unk8;
    /** 0x0C */ VECTOR unkC;
    /** 0x1C */ u8 *unk1C;
    /** 0x20 */ u8 pad20[0x40 - 0x20];
} func_801A18F0_arg2;

#define FUNC_801A2698_SHARD_COUNT 310

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18[3];
    /** 0x30 */ u32 unk30[3];
    /** 0x3C */ s16 unk3C[9];
    /** 0x4E */ s16 unk4E;
} func_801A2698_shard;

/** How func_801A1CF8 sees an entry of D_800EF738 (BattleTint): the drawn model of a stage's part. */
typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ struct EffectMesh mesh;
    /** 0x14 */ func_8013E0BC_attachment unk14;
    /** 0x20 */ struct EffectAttachment_unk00C unk20;
    /** 0x28 */ CVECTOR tint;
} func_801A1CF8_entry;

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ s32 *unk4;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ MATRIX unk20;
    /** 0x40 */ SVECTOR unk40[3];
} func_801A2698_arg0;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
} func_801A29EC_record;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ func_801A29EC_record unk4[1];
} func_801A29EC_list;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u32 unk18;
} func_801A2ACC_record;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ func_801A2ACC_record unk4[1];
} func_801A2ACC_list;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ MATRIX unk20;
    /** 0x40 */ MATRIX unk40;
    /** 0x60 */ s32 unk60;
} func_801A2294_work;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ SVECTOR unk28;
    /** 0x30 */ SVECTOR unk30;
    /** 0x38 */ s32 *unk38;
} func_801A2CB4_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ BattleSpriteAnim *unk10;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ SVECTOR unk24;
} func_801A32A4_arg0;

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ s16 unkE;
    /** 0x010 */ BattleEffectSlot *unk10;
    /** 0x014 */ CVECTOR unk14;
    /** 0x018 */ s32 unk18;
    /** 0x01C */ s32 unk1C[538];
} func_801A34FC_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ func_801A34FC_arg0 *unk10;
    /** 0x14 */ u8 unk14;
    /** 0x15 */ u8 pad15[3];
    /** 0x18 */ s32 unk18;
} func_801A3BF4_arg0;

typedef struct {
    /** 0x00000 */ func_801A34FC_arg0 unk0[3];
    /** 0x0198C */ func_801A2CB4_arg0 unk198C[14];
    /** 0x01CD4 */ func_801A32A4_arg0 unk1CD4[32];
    /** 0x02254 */ SVECTOR unk2254[250];
    /** 0x02A24 */ func_801A2698_shard unk2A24[FUNC_801A2698_SHARD_COUNT];
    /** 0x08B04 */ u8 pad8B04[0x8C1C - 0x8B04];
    /** 0x08C1C */ u8 unk8C1C[2][0x18000];
} D_801B5FD8_Struct;

extern EffectPoseModel D_801A404C;
extern s32 D_801B1BE8[];
extern s32 D_801B1EF8[];
extern s32 D_801B1F70[];
extern s32 D_801B22C0[];
extern s32 D_801B2340[];
extern s32 D_801B2510[];
extern s32 D_801B2560[];
extern s32 D_801B27B8[];
extern s32 D_801B2818[];
extern s32 D_801B2B68[];
extern s32 D_801B2BE8[];
extern s32 D_801B2E50[];
extern s32 D_801B2EB0[];
extern s32 D_801B3108[];
extern s32 D_801B3168[];
extern s32 D_801B33C0[];
extern s32 D_801B3420[];
extern s32 D_801B3658[];
extern s32 D_801B36B8[];
extern s32 D_801B3B18[];
extern s32 D_801B3BB8[];
extern s32 D_801B3FD0[];
extern s32 D_801B4068[];
extern s32 D_801B4300[];
extern s32 D_801B4368[];
extern s32 D_801B45B8[];
extern s32 D_801B4618[];
extern s32 D_801B4978[];
extern BattleSpriteAnim D_801B49F8;
extern BattleSpriteAnim D_801B4C68;
extern u8 D_801B4DAC[];
extern u8 D_801B5CE8[];
extern func_800B2A84_List D_801B5F98;
extern func_800B2A84_List D_801B5FA8;
extern func_800B2A84_List D_801B5FB8;
extern func_800B2A84_List D_801B5FC8;
extern D_801B5FD8_Struct D_801B5FD8;
extern u8 D_801EF3F8[];
extern DR_ENV D_801EF418;
extern DR_AREA D_801EF458;
extern DR_OFFSET D_801EF468;
extern u16 D_801EF474[2];
extern s32 D_801EF478;
extern EffectAnimSet *D_801EF47C;
extern func_801A3BF4_arg0 D_801EF488;
extern u8 *D_801EF4A4;
extern u8 *D_801EF4A8;
extern D_801B5FD8_Struct *D_801EF4AC;
extern MATRIX D_801EF4B8;

void func_801A29EC(func_801A2698_arg0 *arg0);
void func_801A2ACC(func_801A2698_arg0 *arg0);
s32 func_801A32A4(func_801A32A4_arg0 *arg0);
s32 func_801A33B8(func_801A32A4_arg0 *arg0);
void func_801A346C(BattleEffectSlot *arg0, CVECTOR *arg1, s32 arg2, s32 arg3);
s32 func_801A34FC(func_801A34FC_arg0 *arg0);
static s32 func_801A3B94(func_801A32A4_arg0 *arg0);
s32 func_801A3BF4(func_801A3BF4_arg0 *arg0);

void func_801A18F0(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    func_801A18F0_arg2 *req = (func_801A18F0_arg2 *)arg2;
    func_801A0A38_arg0 *work;
    s32 *model;
    EffectVertexAnim *anim;
    SVECTOR *verts;
    MATRIX *view;
    MATRIX m;
    VECTOR scale;

    // The first two scale halves and the four colour bytes are read a word at a time.
    if ((*(s32 *)arg1->scale | arg1->scale[2]) == 0) {
        return;
    }
    if (arg1->depth >= ONE && *(u32 *)&arg1->colour == 0) {
        return;
    }
    work = func_800B3698(sizeof(func_801A0A38_arg0));
    model = (s32 *)arg0[0];
    anim = (EffectVertexAnim *)((u8 *)model + model[arg1->mesh + 2]);
    work->prim.dispatch = (s32 *)anim;
    if (arg1->frameA == arg1->frameB) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        work->prim.unk04 = (s32 *)verts;
    } else if (arg1->weight == 0) {
        if (arg1->frameA == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameA * anim->count];
        }
        work->prim.unk04 = (s32 *)verts;
    } else if (arg1->weight == ONE) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        work->prim.unk04 = (s32 *)verts;
    } else {
        effectInterpolateFrames((EffectVertexAnim *)work->prim.dispatch, arg1->frameA, arg1->frameB, arg1->weight, req->unk8);
        work->prim.unk04 = (s32 *)req->unk8;
    }
    RotMatrixYXZ((SVECTOR *)arg1->rot, &m);
    m.t[0] = req->unk0.vx + arg1->pos[0];
    m.t[1] = req->unk0.vy + arg1->pos[1];
    m.t[2] = req->unk0.vz + arg1->pos[2];
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_1000) {
        view = &D_801EF4B8;
    } else {
        view = &D_800F02C8;
    }
    ApplyMatrixLV(&D_800F02C8, (VECTOR *)m.t, (VECTOR *)m.t);
    MulMatrix2(view, &m);
    m.t[0] += D_800F02C8.t[0];
    m.t[1] += D_800F02C8.t[1];
    m.t[2] += D_800F02C8.t[2];
    if (*(s32 *)arg1->scale != ((ONE << 16) | ONE) || arg1->scale[2] != ONE) {
        scale.vx = arg1->scale[0];
        scale.vy = arg1->scale[1];
        scale.vz = arg1->scale[2];
        ScaleMatrix(&m, &scale);
    }
    work->prim.flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    ScaleMatrix(&m, &req->unkC);
    work->prim.depth = arg1->depth;
    if (work->prim.depth != 0) {
        work->prim.flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        work->prim.unk08.word = *(u32 *)&arg1->colour;
    }
    SetRotMatrix(&m);
    if (req->unk1C[arg1->index] == 0) {
        SetTransMatrix(&m);
        D_801EF4A4 = (u8 *)func_800CBC68(&work->prim, D_800FA5E8->ot, 2, (s32)D_801EF4A4);
    } else {
        m.t[2] -= 256;
        SetTransMatrix(&m);
        work->unk5C.x = work->unk5C.y = 0;
        work->unk5C.w = work->unk5C.h = 256;
        work->unk64.x = 0;
        work->unk64.y = 128;
        work->unk64.w = 0;
        work->unk64.h = 128;
        work->unk5A = arg0[1];
        if (work->unk5A >= 5) {
            work->unk5A = 4;
        }
        work->unk5A = (work->unk5A * 32) & 0x7F;
        D_801EF4A4 = func_801A0A38(work, D_800FA5E8->ot, 2, D_801EF4A4);
    }
    func_800B36B8(sizeof(func_801A0A38_arg0));
}

static void func_801A1C84(s16 arg0, MATRIX *arg1) {
    s16 sin;
    s16 cos;

    sin = rsin(arg0);
    cos = rcos(arg0);
    arg1->m[0][0] = ONE;
    arg1->m[0][1] = 0;
    arg1->m[0][2] = 0;
    arg1->m[1][0] = 0;
    arg1->m[1][1] = cos;
    arg1->m[1][2] = -sin;
    arg1->m[2][0] = 0;
    arg1->m[2][1] = sin;
    arg1->m[2][2] = cos;
}

void func_801A1CF8(SVECTOR *arg0, func_801A2E5C_arg1 *arg1) {
    MATRIX m;
    VECTOR scale;
    RECT area;
    s32 ofsX;
    s32 ofsY;
    s32 left = -arg1->unk0;
    s32 front = -arg1->unk4;
    s32 right = arg1->unk6;
    s32 back = arg1->unkA;
    s32 width;
    s32 depth;
    s32 x;
    s32 y;
    s32 cols;
    s32 rows;
    func_801A1CF8_entry *entries;
    POLY_F4 *clear;

    func_800C6DB4(0, 0);
    setRECT(&area, 704, 256, 128, 128);
    width = left + right;
    cols = width / area.w;
    depth = front + back;
    rows = depth / area.h;
    if (cols % area.w != 0) {
        cols++;
    }
    if (rows % area.h != 0) {
        rows++;
    }
    x = (left - right) / 2 / cols;
    y = (front - back) / 2 / rows;
    m.t[0] = x - arg0->vx / cols;
    m.t[1] = arg0->vz / rows - y;
    m.t[2] = D_800FA500;
    func_801A1C84(1024, &m);
    scale.vx = 0x1000000 / ((width << 12) / area.w);
    scale.vy = 0;
    scale.vz = 0x1000000 / ((depth << 12) / area.h);
    ScaleMatrix(&m, &scale);
    SetDrawEnv(&D_801EF418, &D_800FA508[D_800E3F78 ^ 1]);
    AddPrim(D_800FA5E8->ot, &D_801EF418);
    ReadGeomOffset(&ofsX, &ofsY);
    SetGeomOffset(area.w / 2, area.h / 2);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    entries = (func_801A1CF8_entry *)D_800EF738;
    if (entries[1].unk0 & 0x100) {
        func_800BB1B4_arg1 *work = func_800B3698(sizeof(func_800BB1B4_arg1));
        struct EffectAttachment *attachment = (struct EffectAttachment *)&entries[1].unk14;

        work->unk14 = 0;
        work->unk16 = 0;
        work->unk18 = 320;
        work->unk1A = 216;
        work->unk24 = entries[1].unk0 >> 16;
        *(s32 *)&work->unk1C = *(s32 *)&entries[1].tint;
        work->unk20 = -1;
        work->unk04 = (func_800BB368_out *)D_800F085C;
        work->unk10 = (s32)D_801EF4A8;
        *(s32 *)&work->unk28 = 0;
        func_800BC420(attachment);
        func_800BD1B4(attachment, &m);
        D_801EF4A4 = (u8 *)func_800BB1B4(&entries[1].mesh, work, D_800FA5E8->ot, 16, (s32)D_801EF4A4);
        func_800B36B8(sizeof(func_800BB1B4_arg1));
    }
    clear = (POLY_F4 *)D_801EF4A4;
    D_801EF4A4 = (u8 *)(clear + 1);
    setRGB0(clear, 0, 0, 0);
    setPolyF4(clear);
    setXY4(clear, 0, 0, 128, 0, 0, 128, 128, 128);
    AddPrim(D_800FA5E8->ot, clear);
    SetGeomOffset(ofsX, ofsY);
    SetDrawArea(&D_801EF458, &area);
    AddPrim(D_800FA5E8->ot, &D_801EF458);
    D_801EF474[0] = area.x;
    D_801EF474[1] = area.y;
    SetDrawOffset(&D_801EF468, D_801EF474);
    AddPrim(D_800FA5E8->ot, &D_801EF468);
}

s32 func_801A20D8(void) {
    func_801A2698_shard *shard;
    s32 live;
    s32 i;

    // The match needs the loop to count down.
    for (i = FUNC_801A2698_SHARD_COUNT, shard = D_801EF4AC->unk2A24, live = 0; i != 0; shard++, i--) {
        if (shard->unk0.pad != 0) {
            gte_SetRotMatrix(shard->unk3C);
            gte_ldv0(&shard->unk18[0]);
            gte_mvmva(1, 0, 0, 3, 0);
            gte_stsv(&shard->unk18[0]);
            gte_ldv0(&shard->unk18[1]);
            gte_mvmva(1, 0, 0, 3, 0);
            gte_stsv(&shard->unk18[1]);
            gte_ldv0(&shard->unk18[2]);
            gte_mvmva(1, 0, 0, 3, 0);
            gte_stsv(&shard->unk18[2]);
            shard->unk0.pad += shard->unk4E;
            if (shard->unk0.pad < 1025) {
                shard->unk0.pad = 0;
            } else {
                shard->unk0.vx += shard->unk8.vx >> 4;
                shard->unk0.vy += shard->unk8.vy >> 4;
                shard->unk0.vz += shard->unk8.vz >> 4;
                if (shard->unk0.vy >= 0) {
                    shard->unk8.vy = -shard->unk8.vy;
                }
                live++;
                shard->unk8.vx += shard->unk10.vx;
                shard->unk8.vy += shard->unk10.vy;
                shard->unk8.vz += shard->unk10.vz;
            }
        }
    }
    return live;
}

u8 *func_801A2294(u32 *arg0, s32 arg1, u8 *arg2) {
    s32 i = FUNC_801A2698_SHARD_COUNT;
    POLY_GT3 *prim = (POLY_GT3 *)arg2;
    func_801A2698_shard *shard = D_801EF4AC->unk2A24;
    func_801A2294_work *work = func_800B3698(sizeof(func_801A2294_work));

    work->unk0.m[0][1] = work->unk0.m[0][2] = work->unk0.m[1][0] = work->unk0.m[1][2] = work->unk0.m[2][0] = work->unk0.m[2][1] = 0;
    work->unk20 = D_800F02C8;
    // The match needs the loop to count down.
    for (; i != 0; shard++, i--) {
        if (shard->unk0.pad != 0) {
            work->unk0.m[0][0] = work->unk0.m[1][1] = work->unk0.m[2][2] = shard->unk0.pad;
            gte_SetRotMatrix(&work->unk0);
            work->unk0.t[0] = shard->unk0.vx;
            work->unk0.t[1] = shard->unk0.vy;
            work->unk0.t[2] = shard->unk0.vz;
            gte_MulMatrix0(&work->unk20, &work->unk0, &work->unk40);
            gte_SetTransMatrix(&work->unk20);
            gte_ldlv0(work->unk0.t);
            gte_rt();
            gte_stlvnl(work->unk40.t);
            gte_ldv3(&shard->unk18[0], &shard->unk18[1], &shard->unk18[2]);
            gte_SetRotMatrix(&work->unk40);
            gte_SetTransMatrix(&work->unk40);
            gte_rtpt();
            *(u32 *)&prim->r0 = shard->unk30[0];
            *(u32 *)&prim->r1 = shard->unk30[1];
            *(u32 *)&prim->r2 = shard->unk30[2];
            setlen(prim, 9);
            gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
            gte_avsz3();
            prim->clut = shard->unk8.pad;
            prim->tpage = shard->unk10.pad;
            *(u16 *)&prim->u0 = shard->unk18[0].pad;
            *(u16 *)&prim->u1 = shard->unk18[1].pad;
            *(u16 *)&prim->u2 = shard->unk18[2].pad;
            gte_stotz(&work->unk60);
            if (work->unk60 > 0) {
                addPrim(&arg0[work->unk60 >> arg1], prim);
                prim++;
            }
        }
    }
    func_800B36B8(sizeof(func_801A2294_work));
    return (u8 *)prim;
}

void func_801A2698(func_801A2698_arg0 *arg0, s32 arg1, s32 arg2, s32 arg3, u32 arg4, u32 arg5, u32 arg6, u16 arg7, u16 arg8, u16 arg9, u16 arg10, u16 arg11) {
    func_801A2698_shard *shard = D_801EF4AC->unk2A24;
    SVECTOR centre;
    SVECTOR rot;
    s32 i;

    // The match needs the loop to count down.
    for (i = FUNC_801A2698_SHARD_COUNT; i != 0; i--, shard++) {
        if (shard->unk0.pad == 0) {
            ApplyMatrixSV(&arg0->unk20, (SVECTOR *)&arg0->unk4[arg1], &arg0->unk40[0]);
            ApplyMatrixSV(&arg0->unk20, (SVECTOR *)&arg0->unk4[arg2], &arg0->unk40[1]);
            ApplyMatrixSV(&arg0->unk20, (SVECTOR *)&arg0->unk4[arg3], &arg0->unk40[2]);
            centre.vx = (arg0->unk40[0].vx + arg0->unk40[1].vx + arg0->unk40[2].vx) / 3;
            centre.vy = (arg0->unk40[0].vy + arg0->unk40[1].vy + arg0->unk40[2].vy) / 3;
            centre.vz = (arg0->unk40[0].vz + arg0->unk40[1].vz + arg0->unk40[2].vz) / 3;
            shard->unk0.vx = centre.vx + arg0->unk8.vx;
            shard->unk0.vy = centre.vy + arg0->unk8.vy;
            shard->unk0.vz = centre.vz + arg0->unk8.vz;
            shard->unk8.vx = arg0->unk10.vx + (centre.vx >> 1);
            shard->unk8.vy = arg0->unk10.vy + centre.vy;
            shard->unk8.vz = arg0->unk10.vz + (centre.vz >> 1);
            shard->unk8.pad = arg8;
            shard->unk10.vx = shard->unk10.vz = 0;
            shard->unk10.vy = arg0->unk18.vy;
            shard->unk10.pad = arg8;
            shard->unk18[0].vx = arg0->unk40[0].vx - centre.vx;
            shard->unk18[0].vy = arg0->unk40[0].vy - centre.vy;
            shard->unk18[0].vz = arg0->unk40[0].vz - centre.vz;
            shard->unk18[0].pad = arg9;
            shard->unk18[1].vx = arg0->unk40[1].vx - centre.vx;
            shard->unk18[1].vy = arg0->unk40[1].vy - centre.vy;
            shard->unk18[1].vz = arg0->unk40[1].vz - centre.vz;
            shard->unk18[1].pad = arg10;
            shard->unk18[2].vx = arg0->unk40[2].vx - centre.vx;
            shard->unk18[2].vy = arg0->unk40[2].vy - centre.vy;
            shard->unk18[2].vz = arg0->unk40[2].vz - centre.vz;
            shard->unk18[2].pad = arg11;
            shard->unk30[0] = arg4;
            ((u8 *)&shard->unk30[0])[3] = 0x34;
            shard->unk30[1] = arg5;
            shard->unk30[2] = arg6;
            rot.vx = (rand() - 0x4000) >> 7;
            rot.vy = (rand() - 0x4000) >> 7;
            rot.vz = (rand() - 0x4000) >> 7;
            RotMatrix(&rot, (MATRIX *)shard->unk3C);
            shard->unk0.pad = ONE;
            shard->unk4E = -100 - (rand() & 0x7F);
            break;
        }
    }
}

void func_801A29EC(func_801A2698_arg0 *arg0) {
    func_801A29EC_list *list = (func_801A29EC_list *)arg0->unk0;
    func_801A29EC_record *rec = list->unk4;
    func_801A29EC_record *p;
    s32 count = list->unk0;
    s32 i;

    arg0->unk0 = (s32 *)rec;
    // The match needs the record and the loop pointer in separate variables.
    p = rec;
    for (i = 0; i < count; i++) {
        func_801A2698(arg0, p->unk4, p->unk6, p->unk8, p->unk0, p->unk0, p->unk0, p->unkE, p->unk12, p->unkC, p->unk10, p->unkA);
        p++;
    }
    arg0->unk0 = (s32 *)p;
}

void func_801A2ACC(func_801A2698_arg0 *arg0) {
    func_801A2ACC_list *list = (func_801A2ACC_list *)arg0->unk0;
    func_801A2ACC_record *rec = list->unk4;
    func_801A2ACC_record *p;
    s32 count = list->unk0;
    s32 i;

    arg0->unk0 = (s32 *)rec;
    // The match needs the record and the loop pointer in separate variables.
    p = rec;
    for (i = 0; i < count; i++, p++) {
        func_801A2698(arg0, p->unk4, p->unk6, p->unk8, p->unk0, p->unk14, p->unk18, p->unkE, p->unk12, p->unkC, p->unk10, p->unkA);
    }
    arg0->unk0 = (s32 *)p;
}

void func_801A2BAC(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3, s32 *arg4) {
    func_801A2698_arg0 *work = func_800B3698(sizeof(func_801A2698_arg0));

    RotMatrix(arg3, &work->unk20);
    work->unk8 = *arg0;
    work->unk10 = *arg1;
    work->unk18 = *arg2;
    work->unk4 = arg4 + 2;
    work->unk0 = (s32 *)((u8 *)arg4 + *arg4) + 2;
    func_801A29EC(work);
    work->unk0 += 3;
    func_801A2ACC(work);
    func_800B36B8(sizeof(func_801A2698_arg0));
}

s32 func_801A2CB4(func_801A2CB4_arg0 *arg0) {
    MATRIX m;
    BattleEffectPrim *prim;

    RotMatrix(&arg0->unk28, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = arg0->unk38;
    prim->flags = 0;
    D_801EF4A4 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801EF4A4);
    func_800B36B8(sizeof(BattleEffectPrim));
    arg0->unkC--;
    if (arg0->unkC == 0) {
        func_801A2BAC(&arg0->unk10, &arg0->unk18, &arg0->unk20, &arg0->unk28, arg0->unk38);
        return 2;
    }
    arg0->unk10.vx += arg0->unk18.vx >> 4;
    arg0->unk10.vy += arg0->unk18.vy >> 4;
    arg0->unk10.vz += arg0->unk18.vz >> 4;
    arg0->unk18.vx += arg0->unk20.vx;
    arg0->unk18.vy += arg0->unk20.vy;
    arg0->unk18.vz += arg0->unk20.vz;
    arg0->unk28.vx += arg0->unk30.vx;
    arg0->unk28.vy += arg0->unk30.vy;
    arg0->unk28.vz += arg0->unk30.vz;
    return 0;
}

void func_801A2E5C(s32 *arg0, func_801A2E5C_arg1 *arg1) {
    SVECTOR *vertex;
    s32 count;
    s16 x;
    s16 y;
    s16 z;
    s32 total;

    arg0++;
    total = *arg0++;
    vertex = (SVECTOR *)arg0;
    count = total - 1; // the match needs the count to go down
    arg1->unk0 = arg1->unk6 = vertex->vx;
    arg1->unk2 = arg1->unk8 = vertex->vy;
    arg1->unk4 = arg1->unkA = vertex->vz;
    do {
        vertex++;
        x = vertex->vx;
        if (arg1->unk0 > x) {
            arg1->unk0 = x;
        } else if (arg1->unk6 < x) {
            arg1->unk6 = x;
        }
        y = vertex->vy;
        if (arg1->unk2 > y) {
            arg1->unk2 = y;
        } else if (arg1->unk8 < y) {
            arg1->unk8 = y;
        }
        z = vertex->vz;
        if (arg1->unk4 > z) {
            arg1->unk4 = z;
        } else if (arg1->unkA < z) {
            arg1->unkA = z;
        }
        count--;
    } while (count != 0);
}

void func_801A2F54(func_801A2F54_arg0 *arg0, s32 *arg1, func_801A2E5C_arg1 *arg2) {
    SVECTOR *vertex;
    s32 count;

    func_801A2E5C(arg1, &arg0->unk0);
    arg0->unkC = (arg0->unk0.unk0 + arg0->unk0.unk6) >> 1;
    arg0->unkE = (arg0->unk0.unk2 + arg0->unk0.unk8) >> 1;
    arg0->unk10 = (arg0->unk0.unk4 + arg0->unk0.unkA) >> 1;
    if (arg2->unk0 > arg0->unk0.unk0) {
        arg2->unk0 = arg0->unk0.unk0;
    } else if (arg2->unk6 < arg0->unk0.unk6) {
        arg2->unk6 = arg0->unk0.unk6;
    }
    if (arg2->unk2 > arg0->unk0.unk2) {
        arg2->unk2 = arg0->unk0.unk2;
    } else if (arg2->unk8 < arg0->unk0.unk8) {
        arg2->unk8 = arg0->unk0.unk8;
    }
    if (arg2->unk4 > arg0->unk0.unk4) {
        arg2->unk4 = arg0->unk0.unk4;
    } else if (arg2->unkA < arg0->unk0.unkA) {
        arg2->unkA = arg0->unk0.unkA;
    }
    arg1++;
    count = *arg1++;
    vertex = (SVECTOR *)arg1;
    do {
        vertex->vx -= arg0->unkC;
        vertex->vy -= arg0->unkE;
        vertex->vz -= arg0->unk10;
        vertex++;
        count--;
    } while (count != 0);
}

void func_801A30F8(SVECTOR *arg0, s32 *arg1, s32 *arg2, func_801A2E5C_arg1 *arg3) {
    func_801A2F54_arg0 bounds;
    func_801A2CB4_arg0 *task;
    SVECTOR *source;
    SVECTOR *vertex;
    s32 count;

    task = func_800B2A84(&D_801B5FA8, func_801A2CB4);
    if (task != NULL) {
        effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A2CB4_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
        count = arg1[1];
        vertex = (SVECTOR *)&arg1[2];
        source = (SVECTOR *)&arg2[2];
        do {
            gte_ldv0(source);
            gte_rt();
            gte_stsv(vertex);
            source++;
            count--;
            vertex++;
        } while (count != 0);
        func_801A2F54(&bounds, arg1, arg3);
        task->unkC = (rand() & 0xF) + 8;
        task->unk10.vx = arg0->vx + bounds.unkC;
        task->unk10.vy = arg0->vy + bounds.unkE;
        task->unk10.vz = arg0->vz + bounds.unk10;
        task->unk38 = arg1;
        task->unk20.vx = bounds.unkC >> 5;
        task->unk20.vz = bounds.unkC >> 5;
        task->unk20.vy = (rand() & 0x1F) + 30;
        task->unk18.vy = -1000 - (rand() & 0x3FF);
        task->unk28.vx = task->unk28.vy = task->unk28.vz = 0;
        task->unk30.vx = (rand() & 0x7F) - 64;
        task->unk30.vy = (rand() & 0x7F) - 64;
        task->unk30.vz = (rand() & 0x7F) - 64;
    }
}

s32 func_801A32A4(func_801A32A4_arg0 *arg0) {
    BattleSpritePrim *prim;
    s32 result;

    func_800C96E4(&arg0->unk14, arg0->unk14.pad, -(arg0->unk14.pad >> 2));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = arg0->unk10;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    D_801EF4A4 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801EF4A4);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk14.vx += arg0->unk1C.vx;
    arg0->unk14.vy += arg0->unk1C.vy;
    arg0->unk14.vz += arg0->unk1C.vz;
    arg0->unk1C.vx += arg0->unk24.vx;
    arg0->unk1C.vy += arg0->unk24.vy;
    arg0->unk1C.vz += arg0->unk24.vz;
    arg0->unkC++;
    result = arg0->unkC >= arg0->unkE ? 2 : 0;
    return result;
}

s32 func_801A33B8(func_801A32A4_arg0 *arg0) {
    BattleSpritePrim *prim;
    s32 result;

    func_800C96E4(&arg0->unk14, arg0->unk14.pad, -(arg0->unk14.pad >> 2));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = arg0->unk10;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    D_801EF4A4 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801EF4A4);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC++;
    result = arg0->unkC >= arg0->unkE ? 2 : 0;
    return result;
}

void func_801A346C(BattleEffectSlot *arg0, CVECTOR *arg1, s32 arg2, s32 arg3) {
    if (arg2 == arg3) {
        arg0->unk028.cv.r = arg0->unk028.cv.g = arg0->unk028.cv.b = 0xFF;
        return;
    }
    if (arg2 == arg3 + 1) {
        arg0->unk028.cv.r = (arg1->r + 0xFF) >> 1;
        arg0->unk028.cv.g = (arg1->g + 0xFF) >> 1;
        arg0->unk028.cv.b = (arg1->b + 0xFF) >> 1;
        return;
    }
    if (arg2 == arg3 + 2) {
        arg0->unk028.cv = *arg1;
    }
}

s32 func_801A34FC(func_801A34FC_arg0 *arg0) {
    func_801A18F0_arg2 req;
    SVECTOR sound;
    func_801A2E5C_arg1 bounds;
    MATRIX m;
    SVECTOR middle;
    s32 level;
    s32 i;
    s32 j;
    s32 angle;
    func_801A32A4_arg0 *puff;
    u32 time;

    func_800B3960(arg0->unk10, FUNC_800B3960_UNK_F1, 0, &req.unk0);
    req.unk0.vy = arg0->unk10->unk024;
    req.unkC.vx = req.unkC.vy = req.unkC.vz = arg0->unk18;
    req.unk8 = D_801EF4AC->unk2254;
    req.unk1C = D_801EF3F8;
    effectPoseWalk(arg0->unk1C, func_801A18F0, (EffectDrawRequest *)&req);
    func_801A346C(arg0->unk10, &arg0->unk14, arg0->unkC, 2);
    func_801A346C(arg0->unk10, &arg0->unk14, arg0->unkC, 30);
    func_801A346C(arg0->unk10, &arg0->unk14, arg0->unkC, 39);
    if (arg0->unkC < 4) {
        level = arg0->unkC << 9;
        if (D_801EF478 < level) {
            D_801EF478 = level;
        }
    } else if (arg0->unkC >= 61) {
        level = (64 - arg0->unkC) << 9;
        if (D_801EF478 < level) {
            D_801EF478 = level;
        }
    } else if (D_801EF478 < 2048) {
        D_801EF478 = 2048;
    }
    if (arg0->unkC == 0) {
        func_800C6DEC(arg0->unk10, &sound);
        func_800C4784(D_801B5CE8, 0x101, &sound);
    }
    if (arg0->unkC == 3) {
        func_800C6D3C(0, 1, 0, 128);
    } else if (arg0->unkC == 30) {
        func_800C6D3C(1, 1, 6, 128);
    } else if (arg0->unkC == 39) {
        func_800C6D3C(0, 1, 0, 80);
    }
    if (arg0->unkC == 28) {
        bounds.unk0 = bounds.unk2 = bounds.unk4 = 32767;
        bounds.unk6 = bounds.unk8 = bounds.unkA = -32767;
        m.m[0][1] = m.m[0][2] = m.m[1][0] = m.m[1][2] = m.m[2][0] = m.m[2][1] = 0;
        m.m[0][0] = m.m[1][1] = m.m[2][2] = arg0->unk18;
        m.t[0] = m.t[1] = m.t[2] = 0;
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        func_801A30F8(&req.unk0, D_801B1BE8, D_801B1EF8, &bounds);
        func_801A30F8(&req.unk0, D_801B1F70, D_801B22C0, &bounds);
        func_801A30F8(&req.unk0, D_801B2340, D_801B2510, &bounds);
        func_801A30F8(&req.unk0, D_801B2560, D_801B27B8, &bounds);
        func_801A30F8(&req.unk0, D_801B2818, D_801B2B68, &bounds);
        func_801A30F8(&req.unk0, D_801B2BE8, D_801B2E50, &bounds);
        func_801A30F8(&req.unk0, D_801B2EB0, D_801B3108, &bounds);
        func_801A30F8(&req.unk0, D_801B3168, D_801B33C0, &bounds);
        func_801A30F8(&req.unk0, D_801B3420, D_801B3658, &bounds);
        func_801A30F8(&req.unk0, D_801B36B8, D_801B3B18, &bounds);
        func_801A30F8(&req.unk0, D_801B3BB8, D_801B3FD0, &bounds);
        func_801A30F8(&req.unk0, D_801B4068, D_801B4300, &bounds);
        func_801A30F8(&req.unk0, D_801B4368, D_801B45B8, &bounds);
        func_801A30F8(&req.unk0, D_801B4618, D_801B4978, &bounds);
        func_801A1CF8(&req.unk0, &bounds);
    }
    time = arg0->unkC - 34;
    if (time < 8 && !(time & 1)) {
        angle = rand();
        // The match needs both loops to count down.
        for (i = 8; i != 0; i--, angle += 512) {
            puff = func_800B2A84(&D_801B5F98, func_801A32A4);
            if (puff != NULL) {
                effectFillWords((s32 *)&puff->unkC, 0, (sizeof(func_801A32A4_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
                puff->unk10 = &D_801B4C68;
                puff->unk14.vx = rcos(angle);
                puff->unk14.vz = rsin(angle);
                puff->unk14.vy = req.unk0.vy;
                puff->unk1C.vx = puff->unk14.vx >> 8;
                puff->unk1C.vz = puff->unk14.vz >> 8;
                puff->unk1C.vy = -256 - (rand() & 0x7F);
                puff->unk24.vx = -puff->unk1C.vx / 10;
                puff->unk24.vy = -puff->unk1C.vy / 10;
                puff->unk24.vz = -puff->unk1C.vz / 10;
                puff->unk14.vx = req.unk0.vx + (puff->unk14.vx >> 2);
                puff->unk14.vz = req.unk0.vz + (puff->unk14.vz >> 2);
                puff->unk14.pad = ONE;
                puff->unkE = 12;
            }
        }
    }
    time = arg0->unkC - 45;
    if (time < 12 && !(time & 1)) {
        j = 1;
        func_800C6DEC(arg0->unk10, &middle);
        for (; j != 0; j--) {
            puff = func_800B2A84(&D_801B5F98, func_801A33B8);
            if (puff != NULL) {
                effectFillWords((s32 *)&puff->unkC, 0, (sizeof(func_801A32A4_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
                puff->unk10 = &D_801B49F8;
                puff->unk14.vx = middle.vx + (rand() & 0x7FF) - 1024;
                puff->unk14.vy = middle.vy + (rand() & 0x7FF) - 1024;
                puff->unk14.vz = middle.vz + (rand() & 0x7FF) - 1024;
                puff->unk14.pad = ONE;
                puff->unkE = 15;
            }
        }
    }
    if (arg0->unkC >= 64) {
        func_800BFE1C(D_801EF47C->anims[arg0->unkE].parts);
        return 2;
    }
    arg0->unkC++;
    return 0;
}

static s32 func_801A3B94(func_801A32A4_arg0 *arg0) {
    if (arg0->unkC == 0) {
        func_800B2FF8(D_801EF4AC->unk8C1C[0], (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

s32 func_801A3BF4(func_801A3BF4_arg0 *arg0) {
    BattleEffectSlot *slot;
    func_801A34FC_arg0 *task;
    func_801A2698_shard *shard;
    s32 i;
    s32 shards;
    s32 live0;
    s32 live1;
    s32 live2;

    if (arg0->unk18 != 0) {
        arg0->unk18 = 0;
        D_801EF4A4 = D_801EF4AC->unk8C1C[0];
        D_801EF4A8 = D_801EF4AC->unk8C1C[1];
    } else {
        arg0->unk18 = 1;
        D_801EF4A4 = D_801EF4AC->unk8C1C[1];
        D_801EF4A8 = D_801EF4AC->unk8C1C[2];
    }
    D_801EF478 = 0;
    func_801A16DC(&D_800F02C8, &D_801EF4B8);
    if (arg0->unkC == 1) {
        if (arg0->unk14 == 0) {
            arg0->unk14 = 1;
            func_800B2A00(&D_801B5FB8, D_801EF4AC->unk0, sizeof(func_801A34FC_arg0), 3);
            func_800B2A00(&D_801B5FA8, D_801EF4AC->unk198C, sizeof(func_801A2CB4_arg0), 14);
            func_800B2A00(&D_801B5F98, D_801EF4AC->unk1CD4, sizeof(func_801A32A4_arg0), 32);
            // The match needs the loop to count down.
            for (i = FUNC_801A2698_SHARD_COUNT, shard = D_801EF4AC->unk2A24; i != 0; i--, shard++) {
                shard->unk0.pad = 0;
            }
        }
        if (arg0->unkE <= D_801EF47C->anims->unk011) {
            slot = &D_800EF2D0[D_801EF47C->anims[arg0->unkE].parts->half[0].unk0];
            task = func_800B2A84(&D_801B5FB8, func_801A34FC);
            if (task != NULL) {
                effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A34FC_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
                task->unkE = arg0->unkE;
                task->unk10 = slot;
                task->unk14 = slot->unk028.cv;
                task->unk18 = ((slot->unk026 >> 1) + 3718) >> 1;
                effectPoseInit(&D_801A404C, task->unk1C, sizeof(task->unk1C));
                arg0->unk10 = task;
                arg0->unkE++;
            }
        }
    }
    if (arg0->unk14 == 1) {
        shards = func_801A20D8();
        D_801EF4A4 = func_801A2294(D_800FA5E8->ot, 2, D_801EF4A4);
    } else {
        shards = 1;
    }
    live0 = func_800B2B68(&D_801B5FB8);
    live1 = func_800B2B68(&D_801B5FA8);
    live2 = func_800B2B68(&D_801B5F98);
    func_800C6DB4(D_801EF478, 0);
    if (arg0->unk14 == 1) {
        if (live0 == 0 && live1 == 0 && live2 == 0 && shards == 0 && arg0->unkE > D_801EF47C->anims->unk011) {
            func_801A32A4_arg0 *last;

            if (D_801EF47C->flags & EFFECT_ANIMSET_FLAG_UNK02) {
                return 2;
            }
            last = func_800B2A84(&D_801B5F98, func_801A3B94);
            effectFillWords((s32 *)&last->unkC, 0, (sizeof(func_801A32A4_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            arg0->unk14 = 2;
        }
    } else if (arg0->unk14 == 2 && live2 == 0) {
        return 2;
    }
    arg0->unkC++;
    if (arg0->unkC >= 46) {
        arg0->unkC = 0;
    }
    return 0;
}

func_800B2A84_List *func_801A3F94(EffectAnimSet *arg0) {
    func_801A3BF4_arg0 *task;

    D_801EF4AC = &D_801B5FD8;
    D_801EF47C = arg0;
    func_800B2A00(&D_801B5FC8, &D_801EF488, sizeof(func_801A3BF4_arg0), 1);
    task = func_800B2A84(&D_801B5FC8, func_801A3BF4);
    effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A3BF4_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801B4DAC);
        func_800BB084(&D_801B5FD8);
    }
    return &D_801B5FC8;
}
