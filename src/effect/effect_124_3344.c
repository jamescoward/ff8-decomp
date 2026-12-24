/**
 * @file effect_124_3344.c
 * @brief Flare
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgte.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libgpu.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "effect/effect_124_20E0.h"
#include "effect/effect_124_3344.h"
#include "effect/gte_func_801A459C.h"

#define FUNC_801A3A7C_FLAG_1 0x1
#define FUNC_801A3A7C_FLAG_2 0x2
#define FUNC_801A3A7C_FLAG_4 0x4
#define FUNC_801A3A7C_FLAG_8 0x8
#define FUNC_801A3A7C_FLAG_10 0x10

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A4774_arg0;

// A projected vertex: its screen position, its depth and which screen edges it is outside of.
typedef struct {
    /** 0x00 */ DVECTOR unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u8 unk6[2];
} func_801A3A7C_vertex;

typedef struct {
    /** 0x00 */ void *unk0;
    /** 0x04 */ func_801A3A7C_vertex *unk4;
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
    /** 0x24 */ func_801A3A7C_vertex unk24[4];
    /** 0x44 */ s32 unk44;
    /** 0x48 */ u8 pad48[0x4];
    /** 0x4C */ s32 unk4C;
    /** 0x50 */ u8 pad50[0x4];
    /** 0x54 */ u16 *unk54;
    /** 0x58 */ s16 unk58;
    /** 0x5A */ s16 unk5A;
    /** 0x5C */ s16 unk5C;
    /** 0x5E */ s16 unk5E;
    /** 0x60 */ s16 unk60;
    /** 0x62 */ s16 unk62;
} func_801A3878_arg1;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_801A3878_arg1 unk20;
} func_801A3D6C_work;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ SVECTOR unk12;
    /** 0x1A */ SVECTOR unk1A;
    /** 0x22 */ SVECTOR unk22;
    /** 0x2A */ u8 pad2A[0x2];
} func_801A3F20_arg0;

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ s16 unkE;
    /** 0x010 */ BattleEffectSlot *unk10;
    /** 0x014 */ SVECTOR unk14;
    /** 0x01C */ SVECTOR unk1C;
    /** 0x024 */ CVECTOR unk24;
    /** 0x028 */ s32 unk28;
    /** 0x02C */ s32 unk2C[668];
    /** 0xA9C */ s32 unkA9C[42];
} func_801A4164_arg0;

// The original uses the same stack space for a projected point and for a rotation.
typedef union {
    func_801A3A7C_vertex vertex;
    SVECTOR rot;
} func_801A4164_pos;

typedef struct {
    /** 0x0000 */ func_801A4164_arg0 unk0[3];
    /** 0x21CC */ func_801A3F20_arg0 unk21CC[64];
    /** 0x2CCC */ SVECTOR unk2CCC[126];
    /** 0x30BC */ u8 unk30BC[2][0x18000];
} D_801B73E0_Struct;

extern BattleSpriteAnim D_801A4B20;
extern EffectPoseModel D_801A4B48;
extern EffectPoseModel D_801AE500;
extern u8 D_801AFDD8[];
extern u8 D_801AFFAC[][128];
extern u16 D_801B3FAC[][128];
extern s16 D_801B53AC[];
extern CVECTOR D_801B73AC;
extern func_800B2A84_List D_801B73B0;
extern func_800B2A84_List D_801B73C0;
extern s32 D_801D0004;
extern u8 D_801AEFFC[];
extern func_800B2A84_List D_801B73D0;
extern D_801B73E0_Struct D_801B73E0;
extern EffectAnimSet *D_801D0008;
extern func_801A4774_arg0 D_801D0010;
extern D_801B73E0_Struct *D_801D0024;

void *func_801A3344(func_801A3878_arg1 *arg0, u32 *arg1, s32 arg2, void *arg3);
void *func_801A3878(EffectMesh *arg0, func_801A3878_arg1 *arg1, u32 *arg2, s32 arg3, void *arg4);
void func_801A3A7C(s16 **arg0, func_801A3A7C_vertex **arg1, func_801A3878_arg1 *arg2);
s32 func_801A3D6C(BattleEffectSlot *arg0, s16 arg1, s16 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
s32 func_801A3F20(func_801A3F20_arg0 *arg0);
s32 func_801A4164(func_801A4164_arg0 *arg0);
s32 func_801A4774(func_801A4774_arg0 *arg0);

void *func_801A3344(func_801A3878_arg1 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectMeshTri *tri = arg0->unk0;
    EffectMeshQuad *quad;
    POLY_FT3 *ft3 = arg3;
    POLY_FT4 *ft4;
    func_801A3A7C_vertex *verts = arg0->unk4;

    while (--arg0->unk8 != 0xFFFF) {
        arg0->unk24[0] = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk24[1] = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk24[2] = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
        if ((arg0->unk24[0].unk6[0] | arg0->unk24[1].unk6[0] | arg0->unk24[2].unk6[0]) < 0x10 && !(arg0->unk24[0].unk6[0] & arg0->unk24[1].unk6[0] & arg0->unk24[2].unk6[0])) {
            gte_ldsxy3(*(s32 *)&arg0->unk24[0].unk0, *(s32 *)&arg0->unk24[1].unk0, *(s32 *)&arg0->unk24[2].unk0);
            gte_nclip();
            gte_stopz(&arg0->unk44);
            if (arg0->unk44 >= 0) {
                u32 code;

                gte_ldsz3(arg0->unk24[0].unk4, arg0->unk24[1].unk4, arg0->unk24[2].unk4);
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
                gte_stotz(&arg0->unk4C);
                addPrim(&arg1[arg0->unk4C >> arg2], ft3);
                ft3++;
            }
        }
        tri++;
    }
    quad = (EffectMeshQuad *)tri;
    ft4 = (POLY_FT4 *)ft3;
    while (--arg0->unkA != 0xFFFF) {
        arg0->unk24[0] = verts[quad->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk24[1] = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk24[2] = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
        arg0->unk24[3] = verts[quad->idx3 & EFFECT_MESH_INDEX_MASK];
        if ((arg0->unk24[0].unk6[0] | arg0->unk24[1].unk6[0] | arg0->unk24[2].unk6[0] | arg0->unk24[3].unk6[0]) < 0x10 && !(arg0->unk24[0].unk6[0] & arg0->unk24[1].unk6[0] & arg0->unk24[2].unk6[0] & arg0->unk24[3].unk6[0])) {
            gte_ldsxy3(*(s32 *)&arg0->unk24[0].unk0, *(s32 *)&arg0->unk24[1].unk0, *(s32 *)&arg0->unk24[2].unk0);
            gte_nclip();
            gte_stopz(&arg0->unk44);
            if (arg0->unk44 >= 0) {
                u32 code;

                gte_ldsz4(arg0->unk24[0].unk4, arg0->unk24[1].unk4, arg0->unk24[2].unk4, arg0->unk24[3].unk4);
                gte_avsz4();
                ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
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
                gte_stotz(&arg0->unk4C);
                addPrim(&arg1[arg0->unk4C >> arg2], ft4);
                ft4++;
            }
        }
        quad++;
    }
    return ft4;
}

void *func_801A3878(EffectMesh *arg0, func_801A3878_arg1 *arg1, u32 *arg2, s32 arg3, void *arg4) {
    s16 *stream;
    func_801A3A7C_vertex *verts;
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
                func_801A3A7C(&stream, &verts, arg1);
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
            arg4 = func_801A3344(arg1, arg2, arg3, arg4);
        }
    }
    return arg4;
}

void func_801A3A7C(s16 **arg0, func_801A3A7C_vertex **arg1, func_801A3878_arg1 *arg2) {
    func_801A3A7C_vertex *out = *arg1;
    s16 *stream = *arg0;
    s32 count;
    s16 dx;
    s16 dy;
    s16 distX;
    s16 distY;
    s32 range;
    s32 scale;
    s32 wave;

    count = *stream++;
    // The match needs the loop to count down.
    while (--count != -1) {
        gte_func_801A459C(stream);
        gte_rtps();
        stream += 3;
        gte_stsxy(&arg2->unk24[0].unk0);
        gte_stszotz(&arg2->unk24[0].unk4);
        if (arg2->unk24[0].unk4 == 0) {
            // Both bytes of unk6 are stored as one halfword.
            *(s16 *)out->unk6 = FUNC_801A3A7C_FLAG_10;
        } else {
            dy = arg2->unk24[0].unk0.vy - arg2->unk5C;
            dx = arg2->unk24[0].unk0.vx - arg2->unk5A;
            distX = abs(dx);
            if (distX >= 128) {
                distX = 128;
            }
            distY = abs(dy);
            if (distY >= 128) {
                distY = 128;
            }
            if (arg2->unk5E < distX) {
                arg2->unk5E = distX;
            }
            if (arg2->unk5E < distY) {
                arg2->unk5E = distY;
            }
            range = D_801AFFAC[distY][distX];
            if (range != 0 && range < arg2->unk58) {
                scale = arg2->unk54[(range << 7) / arg2->unk58];
                wave = (D_801B53AC[((dy << 6) + arg2->unk60) & 0xFFF] * arg2->unk62) >> 12;
                arg2->unk24[0].unk0.vx = arg2->unk5A + (((dx * scale) >> 12) + ((arg2->unk58 * wave) >> 14));
                arg2->unk24[0].unk0.vy = arg2->unk5C + ((dy * scale) >> 12);
            }
            if (arg2->unk24[0].unk0.vx < arg2->unk14) {
                *(u16 *)&arg2->unk24[0].unk6 |= FUNC_801A3A7C_FLAG_1;
            } else if (arg2->unk24[0].unk0.vx >= arg2->unk18) {
                *(u16 *)&arg2->unk24[0].unk6 |= FUNC_801A3A7C_FLAG_2;
            }
            if (arg2->unk24[0].unk0.vy < arg2->unk16) {
                *(u16 *)&arg2->unk24[0].unk6 |= FUNC_801A3A7C_FLAG_4;
            } else if (arg2->unk24[0].unk0.vy >= arg2->unk1A) {
                *(u16 *)&arg2->unk24[0].unk6 |= FUNC_801A3A7C_FLAG_8;
            }
            *out = arg2->unk24[0];
        }
        out++;
    }
    *arg0 = stream;
    *arg1 = out;
}

s32 func_801A3D6C(BattleEffectSlot *arg0, s16 arg1, s16 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    struct EffectAttachment *attach;
    struct EffectAttachment *second;
    func_801A3D6C_work *work;

    work = func_800B3698(sizeof(func_801A3D6C_work));
    work->unk20.unk5A = arg1;
    work->unk20.unk5C = arg2;
    work->unk20.unk58 = arg3;
    work->unk20.unk5E = 0;
    work->unk20.unk62 = arg5 >> 2;
    attach = &arg0->unk060;
    work->unk20.unk60 = arg6;
    work->unk20.unk54 = D_801B3FAC[arg4];
    CompMatrix(&D_800F02C8, &arg0->mtx, &work->unk0);
    D_800FA5F0 = func_800BC060(arg0, D_800FA5E8->unk4040, 0x10, D_800FA5F0);
    func_800BD1B4(attach, &work->unk0);
    work->unk20.unk14 = 0;
    work->unk20.unk16 = 0;
    work->unk20.unk18 = 320;
    work->unk20.unk1A = 216;
    work->unk20.unk4 = (func_801A3A7C_vertex *)D_800F085C;
    *(u32 *)&work->unk20.unk1C = arg0->unk028.word;
    work->unk20.unk20 = arg0->unk07C;
    D_800FA5F0 = (s32)func_801A3878(attach->mesh, &work->unk20, D_800FA5E8->ot, 0, (void *)D_800FA5F0);
    func_800BC420(attach);
    second = arg0->unk078;
    if (second != NULL) {
        work->unk20.unk20 = -1;
        func_800BD1B4(second, &work->unk0);
        D_800FA5F0 = (s32)func_801A3878(second->mesh, &work->unk20, D_800FA5E8->ot, 0, (void *)D_800FA5F0);
        func_800BC420(second);
    }
    func_800B36B8(sizeof(func_801A3D6C_work));
    return work->unk20.unk5E;
}

s32 func_801A3F20(func_801A3F20_arg0 *arg0) {
    SVECTOR pos;
    SVECTOR offset;
    MATRIX m;
    BattleSpritePrim *prim;
    void **head;
    s32 frame = arg0->unk22.pad;
    u32 time = frame - arg0->unk10;

    if (time < 9) {
        time = 8 - time;
        arg0->unkC = time * arg0->unkE >> 3;
    }
    if (frame >= 41) {
        arg0->unkC += arg0->unkE >> 2;
        arg0->unkE = arg0->unkE > 0x200 ? arg0->unkE - (arg0->unkE >> 2) : 0x200;
        if (frame >= 56) {
            arg0->unk1A.pad -= 32;
            if (arg0->unk1A.pad <= 0) {
                return 2;
            }
            prim = func_800B3698(sizeof(BattleSpritePrim));
            goto fade;
        }
    }
    if (arg0->unkC <= 0) {
        goto step;
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    if (arg0->unk1A.pad < 128) {
        arg0->unk1A.pad += 8;
fade:
        prim->colour.r = prim->colour.g = prim->colour.b = arg0->unk1A.pad;
        prim->flags = 4;
    } else {
        prim->flags = 0;
    }
    RotMatrix(&arg0->unk1A, &m);
    offset.vx = offset.vy = 0;
    offset.vz = arg0->unkC;
    ApplyMatrixSV(&m, &offset, &pos);
    pos.vx += arg0->unk12.vx;
    pos.vy += arg0->unk12.vy;
    pos.vz += arg0->unk12.vz;
    func_800C96E4(&pos, arg0->unk12.pad, -(arg0->unk12.pad >> 2));
    head = &D_801D0000;
    prim->anim = &D_801A4B20;
    prim->frame = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
step:
    arg0->unk1A.vx += arg0->unk22.vx;
    arg0->unk1A.vy += arg0->unk22.vy;
    arg0->unk1A.vz += arg0->unk22.vz;
    arg0->unk22.pad++;
    return 0;
}

s32 func_801A4164(func_801A4164_arg0 *arg0) {
    func_801A2398_arg2 req;
    func_801A4164_pos pos;
    SVECTOR offset;
    MATRIX m;
    func_801A3F20_arg0 *part;
    BattleEffectSlot *slot;
    s32 done;
    u32 time;
    s32 wave;
    s32 i;
    s16 frame;
    s32 level;

    if (arg0->unkC == 0) {
        func_800C4784(D_801AFDD8, 1, &arg0->unk14);
    }
    if (arg0->unkC < 8) {
        level = arg0->unkC << 8;
        if (D_801D0004 < level) {
            D_801D0004 = level;
        }
    } else if (arg0->unkC >= 77) {
        level = (80 - arg0->unkC) << 9;
        if (D_801D0004 < level) {
            D_801D0004 = level;
        }
    } else if (D_801D0004 < 0x800) {
        D_801D0004 = 0x800;
    }
    if (arg0->unkC == 39) {
        func_800C6D3C(0, 1, 0, 0x60);
    } else if (arg0->unkC == 41) {
        D_801D0004 = 0x400;
        func_800C6D3C(0, 1, 1, 0xC0);
    }
    arg0->unk10->flags |= BATTLE_SLOT_FLAG_UNK800;
    frame = arg0->unkC;
    time = frame - 4;
    if (time < 32) {
        LoadAverageCol((u8 *)&D_801B73AC, (u8 *)&arg0->unk24, time << 7, ONE - (time << 7), (u8 *)&arg0->unk10->unk028);
    } else {
        time = frame - 72;
        if (time < 9) {
            LoadAverageCol((u8 *)&D_801B73AC, (u8 *)&arg0->unk24, ONE - (time << 9), time << 9, (u8 *)&arg0->unk10->unk028);
        } else if (frame >= 4 && frame <= 72) {
            arg0->unk10->unk028.cv = D_801B73AC;
        } else {
            arg0->unk10->unk028.cv = arg0->unk24;
        }
    }
    req.unk1C = D_801D0024->unk2CCC;
    req.unk8.vx = req.unk8.vy = req.unk8.vz = (arg0->unk10->unk026 >> 1) + 0x800;
    req.unk8.pad = 1;
    req.unk0 = arg0->unk14;
    req.unk18 = -(arg0->unk10->unk026 + 0x800) >> 3;
    done = effectPoseWalk(arg0->unk2C, func_801A2398, (EffectDrawRequest *)&req);
    req.unk0.vx = arg0->unk14.vx;
    req.unk0.vz = arg0->unk14.vz;
    req.unk0.vy = arg0->unk10->unk024;
    req.unk18 = 0;
    done |= effectPoseWalk(arg0->unkA9C, func_801A2398, (EffectDrawRequest *)&req);
    time = arg0->unkC - 40;
    if (time == 40) {
        arg0->unk10->flags &= ~BATTLE_SLOT_FLAG_UNK04;
        slot = arg0->unk10;
        do {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK08;
            slot = slot->unk08C;
        } while (slot != NULL && slot != arg0->unk10);
    } else if (time < 40) {
        SetRotMatrix(&D_800F02C8);
        SetTransMatrix(&D_800F02C8);
        gte_ldv0(&arg0->unk14);
        gte_rtps();
        gte_stsxy(&pos.vertex.unk0);
        gte_stszotz(&pos.vertex.unk4);
        if (pos.vertex.unk4 != 0) {
            wave = time;
            if ((s32)time >= 20) {
                wave = 39 - time;
            }
            arg0->unk28 = func_801A3D6C(arg0->unk10, pos.vertex.unk0.vx, pos.vertex.unk0.vy, arg0->unk28, wave, rsin((time << 11) / 40), time << 9);
            arg0->unk10->flags |= BATTLE_SLOT_FLAG_UNK04;
            slot = arg0->unk10;
            do {
                slot->flags |= BATTLE_SLOT_FLAG_UNK08;
                slot = slot->unk08C;
            } while (slot != NULL && slot != arg0->unk10);
        } else {
            arg0->unk10->flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slot = arg0->unk10;
            do {
                slot->flags &= ~BATTLE_SLOT_FLAG_UNK08;
                slot = slot->unk08C;
            } while (slot != NULL && slot != arg0->unk10);
        }
    }
    if (arg0->unkC == 80) {
        func_800BFE1C(D_801D0008->anims[arg0->unkE].parts);
    }
    time = arg0->unkC;
    if (time < 8) {
        // The match needs the count to go down.
        i = 6;
        do {
            part = func_800B2A84(&D_801B73B0, func_801A3F20);
            if (part == NULL) {
                break;
            }
            effectFillWords((s32 *)&part->unkC, 0, (sizeof(func_801A3F20_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            part->unk10 = ((rand() * 20) >> 15) + 4 - time;
            part->unkE = part->unkC = req.unk8.vx - (req.unk8.vx >> 2);
            part->unk12 = arg0->unk14;
            part->unk12.pad = 1200;
            pos.rot.vx = rand();
            pos.rot.vy = rand();
            pos.rot.vz = rand();
            RotMatrix(&pos.rot, &m);
            offset.vx = offset.vy = 0;
            offset.vz = 50;
            ApplyMatrixSV(&m, &offset, &part->unk22);
            part->unk1A.vx = rand();
            part->unk1A.vy = rand();
            part->unk1A.vz = rand();
        } while (--i != 0);
    }
    if (!done) {
        arg0->unk10->flags &= ~BATTLE_SLOT_FLAG_UNK800;
        return 2;
    }
    arg0->unkC++;
    return 0;
}

s32 func_801A4774(func_801A4774_arg0 *arg0) {
    EffectAnim *anims;
    BattleEffectSlot *slot;
    func_801A4164_arg0 *task;
    s32 unused[4]; // the original reserves this stack space
    CVECTOR colour;
    s32 running;
    s32 parts;
    s32 i;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801D0000 = D_801D0024->unk30BC[0];
    } else {
        arg0->unk10 = 1;
        D_801D0000 = D_801D0024->unk30BC[1];
    }
    D_801D0004 = 0;
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801B73C0, D_801D0024->unk0, sizeof(D_801D0024->unk0[0]), 3);
            func_800B2A00(&D_801B73B0, D_801D0024->unk21CC, sizeof(D_801D0024->unk21CC[0]), 64);
        }
        anims = D_801D0008->anims;
        if (arg0->unkE <= anims->unk011) {
            slot = &D_800EF2D0[anims[arg0->unkE].parts->half[0].unk0];
            colour = slot->unk028.cv;
            for (i = 0, task = D_801D0024->unk0; i < 3; i++, task++) {
                if ((task->node.unk0 & FUNC_800B2A38_FLAG_1) && task->unk10 == slot) {
                    if (task->unkC < 61) {
                        arg0->unkC = 0;
                        goto run;
                    }
                    colour = task->unk24;
                }
            }
            task = func_800B2A84(&D_801B73C0, func_801A4164);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A4164_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            task->unkE = arg0->unkE;
            task->unk10 = slot;
            task->unk24 = colour;
            func_800C6DEC(task->unk10, &task->unk14);
            func_800B3960(task->unk10, 240, 0, &task->unk1C);
            effectPoseInit(&D_801A4B48, task->unk2C, sizeof(task->unk2C));
            effectPoseInit(&D_801AE500, task->unkA9C, sizeof(task->unkA9C));
            arg0->unkE++;
        }
    }
run:
    func_801A20E0(&D_800F02C8, &D_801AFF8C);
    running = func_800B2B68(&D_801B73C0);
    parts = func_800B2B68(&D_801B73B0);
    func_800C6DB4(D_801D0004, 0);
    if (arg0->unkF != 0 && running == 0 && parts == 0) {
        return 2;
    }
    arg0->unkC++;
    if (arg0->unkC >= 10) {
        arg0->unkC = 0;
    }
    return 0;
}

func_800B2A84_List *func_801A4A68(EffectAnimSet *arg0) {
    func_801A4774_arg0 *task;

    D_801D0024 = &D_801B73E0;
    D_801D0008 = arg0;
    func_800B2A00(&D_801B73D0, &D_801D0010, sizeof(D_801D0010), 1);
    task = func_800B2A84(&D_801B73D0, func_801A4774);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801AEFFC);
        func_800BB084(&D_801B73E0);
    }
    return &D_801B73D0;
}
