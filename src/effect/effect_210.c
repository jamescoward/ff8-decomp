/**
 * @file effect_210.c
 * @brief Bloodfest
 */
#include "common.h"
#include "effect.h"
#include "effect/effect_210_4BA0.h"
#include "effect/effect_210.h"
#include "psxsdk/libc.h"
#include "battle/bc_object14.h"
#include "psxsdk/libgte.h"
#include "effect/gte_func_801A459C.h"
#include "battle.h"
#include "psxsdk/inline_c.h"

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
} func_801A1B3C_entry; /* 0x14 */

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x010 */ func_801A1B3C_entry unk10[7];
    /** 0x09C */ SVECTOR unk9C[8];
    /** 0x0DC */ SVECTOR unkDC[8];
    /** 0x11C */ SVECTOR unk11C[32];
    /** 0x21C */ SVECTOR unk21C[32];
    /** 0x31C */ SVECTOR unk31C;
    /** 0x324 */ SVECTOR unk324;
    /** 0x32C */ VECTOR unk32C;
    /** 0x33C */ VECTOR unk33C;
} func_801A1B3C_arg0; /* 0x34C */

typedef struct {
    /** 0x00 */ u8 pad0[0x8];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u8 pad18[0x4];
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ SVECTOR unk28;
    /** 0x30 */ VECTOR unk30;
} func_801A1B3C_work; /* 0x40 */

typedef struct {
    /** 0x0 */ VECTOR unk0[25];
} func_801A1B3C_spline; /* 0x190 */

extern func_800B2A84_List D_801BCB08;

static void func_801A19CC(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

extern BattleSpriteAnim D_801BCD68;

extern BattleSpriteAnim D_801BCBBC;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ u8 pad18[0x4];
    /** 0x1C */ s16 unk1C;
} func_801A10C0_arg0;

static s32 func_801A10C0(func_801A10C0_arg0 *arg0);

extern BattleSpriteAnim D_801BCF14;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ u8 pad18[0x4];
    /** 0x1C */ s16 unk1C;
} func_801A0F90_arg0;

static s32 func_801A0F90(func_801A0F90_arg0 *arg0);

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ s16 unk20;
} func_801A0E10_arg0;

static s32 func_801A0E10(func_801A0E10_arg0 *arg0);

extern func_800B2A84_List D_801BD0C0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ u8 pad10[0x10];
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
} func_801A16F4_arg0;

static s32 func_801A16F4(func_801A16F4_arg0 *arg0);

#define FUNC_801A07B8_FLAG_1 0x1
#define FUNC_801A07B8_FLAG_2 0x2
#define FUNC_801A07B8_FLAG_4 0x4
#define FUNC_801A07B8_FLAG_8 0x8
#define FUNC_801A07B8_FLAG_10 0x10

// A projected vertex: its screen position, its depth and which screen edges it is outside of.
typedef struct {
    /** 0x00 */ DVECTOR unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ union {
        /** 0x00 */ u16 half;
        /** 0x00 */ u8 byte[2];
    } unk6;
} func_801A07B8_vertex;

typedef struct {
    /** 0x00 */ s16 *unk0;
    /** 0x04 */ func_801A07B8_vertex *unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ union {
        /** 0x00 */ u32 word;
        /** 0x00 */ CVECTOR cv;
    } unk14;
    /** 0x18 */ u32 unk18;
    /** 0x1C */ func_801A07B8_vertex unk1C[4];
    /** 0x3C */ s32 unk3C;
    /** 0x40 */ u8 pad40[0x44 - 0x40];
    /** 0x44 */ s32 unk44;
    /** 0x48 */ u8 pad48[0x4C - 0x48];
    /** 0x4C */ func_801A0900_arg1 *unk4C;
    /** 0x50 */ MATRIX *unk50;
} func_801A0020_arg0; /* 0x54 */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_801A0020_arg0 unk20;
} func_801A0900_work; /* 0x74 */

static void *func_801A0020(func_801A0020_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
static void func_801A07B8(s16 **arg0, func_801A07B8_vertex **arg1, func_801A0020_arg0 *arg2);

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    return func_801A8DE4(arg0);
}

static void *func_801A0020(func_801A0020_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectMeshTri *tri = (EffectMeshTri *)arg0->unk0;
    EffectMeshQuad *quad;
    s32 unused[5]; // never used, but the stack frame only matches the original with it
    POLY_FT3 *ft3 = arg3;
    POLY_FT4 *ft4;
    func_801A07B8_vertex *verts = arg0->unk4;

    while (--arg0->unk8 != 0xFFFF) {
        arg0->unk1C[0] = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
        if (arg0->unk1C[0].unk6.half < FUNC_801A07B8_FLAG_10) {
            arg0->unk1C[1] = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
            if (arg0->unk1C[1].unk6.half < FUNC_801A07B8_FLAG_10) {
                arg0->unk1C[2] = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
                if (arg0->unk1C[2].unk6.half < FUNC_801A07B8_FLAG_10 && !(arg0->unk1C[0].unk6.byte[0] & arg0->unk1C[1].unk6.byte[0] & arg0->unk1C[2].unk6.byte[0])) {
                    gte_ldsxy3(*(s32 *)&arg0->unk1C[0].unk0, *(s32 *)&arg0->unk1C[1].unk0, *(s32 *)&arg0->unk1C[2].unk0);
                    gte_nclip();
                    gte_stopz(&arg0->unk3C);
                    if (arg0->unk3C >= 0) {
                        gte_ldsz3(arg0->unk1C[0].unk4, arg0->unk1C[1].unk4, arg0->unk1C[2].unk4);
                        gte_avsz3();
                        ft3->tag = EFFECT_PRIM_TAG(POLY_FT3);
                        *(u32 *)&ft3->r0 = arg0->unk14.word | EFFECT_PRIM_CODE(0x26);
                        *(u32 *)&ft3->x0 = *(u32 *)&arg0->unk1C[0].unk0;
                        *(u32 *)&ft3->x1 = *(u32 *)&arg0->unk1C[1].unk0;
                        *(u32 *)&ft3->x2 = *(u32 *)&arg0->unk1C[2].unk0;
                        *(u32 *)&ft3->u0 = tri->uv0;
                        *(u32 *)&ft3->u1 = *(u32 *)&tri->uv1;
                        *(u16 *)&ft3->u2 = tri->uv2;
                        ft3->tpage &= ~EFFECT_MESH_TPAGE_ABE;
                        gte_stotz(&arg0->unk44);
                        addPrim(&arg1[arg0->unk44 >> arg2], ft3);
                        ft3++;
                    }
                }
            }
        }
        tri++;
    }
    quad = (EffectMeshQuad *)tri;
    ft4 = (POLY_FT4 *)ft3;
    while (--arg0->unkA != 0xFFFF) {
        arg0->unk1C[0] = verts[quad->idx0 & EFFECT_MESH_INDEX_MASK];
        if (arg0->unk1C[0].unk6.half < FUNC_801A07B8_FLAG_10) {
            arg0->unk1C[1] = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
            if (arg0->unk1C[1].unk6.half < FUNC_801A07B8_FLAG_10) {
                arg0->unk1C[2] = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
                if (arg0->unk1C[2].unk6.half < FUNC_801A07B8_FLAG_10) {
                    arg0->unk1C[3] = verts[quad->idx3 & EFFECT_MESH_INDEX_MASK];
                    if (arg0->unk1C[3].unk6.half < FUNC_801A07B8_FLAG_10 && !(arg0->unk1C[0].unk6.byte[0] & arg0->unk1C[1].unk6.byte[0] & arg0->unk1C[2].unk6.byte[0] & arg0->unk1C[3].unk6.byte[0])) {
                        gte_ldsxy3(*(s32 *)&arg0->unk1C[0].unk0, *(s32 *)&arg0->unk1C[1].unk0, *(s32 *)&arg0->unk1C[2].unk0);
                        gte_nclip();
                        gte_stopz(&arg0->unk3C);
                        if (arg0->unk3C >= 0) {
                            gte_ldsz4(arg0->unk1C[0].unk4, arg0->unk1C[1].unk4, arg0->unk1C[2].unk4, arg0->unk1C[3].unk4);
                            gte_avsz4();
                            ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
                            *(u32 *)&ft4->r0 = arg0->unk14.word | EFFECT_PRIM_CODE(0x2E);
                            *(u32 *)&ft4->x0 = *(u32 *)&arg0->unk1C[0].unk0;
                            *(u32 *)&ft4->x1 = *(u32 *)&arg0->unk1C[1].unk0;
                            *(u32 *)&ft4->x2 = *(u32 *)&arg0->unk1C[2].unk0;
                            *(u32 *)&ft4->x3 = *(u32 *)&arg0->unk1C[3].unk0;
                            *(u32 *)&ft4->u0 = quad->uv0;
                            *(u32 *)&ft4->u1 = *(u32 *)&quad->uv1;
                            *(u16 *)&ft4->u2 = quad->uv2;
                            *(u16 *)&ft4->u3 = quad->uv3;
                            ft4->tpage &= ~EFFECT_MESH_TPAGE_ABE;
                            gte_stotz(&arg0->unk44);
                            addPrim(&arg1[arg0->unk44 >> arg2], ft4);
                            ft4++;
                        }
                    }
                }
            }
        }
        quad++;
    }
    return ft4;
}

static void func_801A05A0(EffectMesh *arg0, func_801A0020_arg0 *arg1, u32 *arg2, s32 arg3) {
    s16 *stream;
    func_801A07B8_vertex *out;
    u32 *part = arg0->parts;
    s32 parts = *part++;
    s32 groups;
    s32 count;
    s32 slot;
    s32 i;
    s32 j;
    MATRIX *mtx;

    for (i = 0; i < parts; i++) {
        stream = (s16 *)((u8 *)arg0->parts + *part++);
        if (arg1->unk18 & (1 << i)) {
            out = arg1->unk4;
            groups = *stream++;
            for (j = 0; j < groups; j++) {
                slot = arg1->unk4C->unk5[*stream++];
                if (slot >= 0) {
                    mtx = &arg1->unk50[slot + 1];
                    gte_SetRotMatrix(mtx);
                    gte_SetTransMatrix(mtx);
                    func_801A07B8(&stream, &out, arg1);
                } else {
                    count = *stream++;
                    stream += count * 3;
                    // The match needs the loop to count down.
                    while (--count != -1) {
                        out->unk6.half = FUNC_801A07B8_FLAG_10;
                        out++;
                    }
                }
            }
            stream = (s16 *)(((intrptr_t)stream + 3) & ~3);
            arg1->unk8 = *stream++;
            arg1->unkA = *stream++;
            stream += 4;
            arg1->unk0 = stream;
            D_801BCAE8 = func_801A0020(arg1, arg2, arg3, D_801BCAE8);
        }
    }
}

static void func_801A07B8(s16 **arg0, func_801A07B8_vertex **arg1, func_801A0020_arg0 *arg2) {
    func_801A07B8_vertex *out = *arg1;
    s16 *stream = *arg0;
    s32 count;

    count = *stream++;
    // The match needs the loop to count down.
    while (--count != -1) {
        gte_func_801A459C(stream);
        gte_rtps();
        stream += 3;
        gte_stsxy(&arg2->unk1C[0].unk0);
        gte_stszotz(&arg2->unk1C[0].unk4);
        if (arg2->unk1C[0].unk4 == 0) {
            out->unk6.half = FUNC_801A07B8_FLAG_10;
        } else {
            arg2->unk1C[0].unk6.half = 0;
            if (arg2->unk1C[0].unk0.vx < arg2->unkC) {
                arg2->unk1C[0].unk6.half = FUNC_801A07B8_FLAG_1;
            } else if (arg2->unk1C[0].unk0.vx >= arg2->unk10) {
                arg2->unk1C[0].unk6.half = FUNC_801A07B8_FLAG_2;
            }
            if (arg2->unk1C[0].unk0.vy < arg2->unkE) {
                arg2->unk1C[0].unk6.half |= FUNC_801A07B8_FLAG_4;
            } else if (arg2->unk1C[0].unk0.vy >= arg2->unk12) {
                arg2->unk1C[0].unk6.half |= FUNC_801A07B8_FLAG_8;
            }
            *out = arg2->unk1C[0];
        }
        out++;
    }
    *arg0 = stream;
    *arg1 = out;
}

void func_801A0900(BattleEffectSlot *arg0, func_801A0900_arg1 *arg1) {
    func_801A0900_work *work = func_800B3698(sizeof(func_801A0900_work));
    struct EffectAttachment *attach = &arg0->unk060;
    s32 shade;
    s32 i;
    s32 j;

    work->unk20.unk10 = 320;
    work->unk20.unkC = 0;
    work->unk20.unkE = 0;
    work->unk20.unk12 = 216;
    // D_800F085C is a byte cursor reused here as this pointer type.
    work->unk20.unk4 = (func_801A07B8_vertex *)D_800F085C;
    work->unk20.unk18 = arg0->unk07C;
    CompMatrix(&D_800F02C8, &arg0->mtx, &work->unk0);
    work->unk20.unk4C = arg1;
    for (i = 0; i < arg1->unk1; i++) {
        shade = (2 - i) << 10;
        shade += shade >> 1;
        gte_lddp(shade);
        gte_ldcv(&arg0->unk028.cv);
        gte_gpf1();
        gte_stcv(&work->unk20.unk14.cv);
        work->unk20.unk14.cv.cd = 0;
        work->unk20.unk50 = arg1->unk88[(arg1->unk3 - i) & 1].unk0;
        for (j = 0; j < arg1->unk4; j++) {
            gte_MulMatrix0(&work->unk0, &work->unk20.unk50[j], &work->unk20.unk50[j + 1]);
            gte_SetTransMatrix(&work->unk0);
            gte_ldlv0(work->unk20.unk50[j].t);
            gte_rt();
            gte_stlvnl(work->unk20.unk50[j + 1].t);
        }
        func_801A05A0(attach->mesh, &work->unk20, D_800FA5E8->ot, 0);
    }
    func_800B36B8(sizeof(func_801A0900_work));
    if (D_801A8EE4 == 0) {
        if (arg1->unk0 == 0 && arg1->unk1 != 0) {
            arg1->unk1--;
        }
        arg1->unk0 = 0;
    }
}

#ifdef NON_MATCHING
void func_801A0C44(func_801A0900_arg1 *arg0, s32 arg1, ...) {
    s32 *joint = __builtin_next_arg(arg1); // the original steps on from &arg1, which only finds the rest on the PS1
    s32 i;

    arg0->unk0 = arg0->unk1 = arg0->unk2 = arg0->unk3 = 0;
    arg0->unk4 = arg1;
    for (i = 0; i < 128; i++) {
        arg0->unk5[i] = -1;
    }
    for (i = 0; i < arg1; i++) {
        arg0->unk5[*joint++] = i;
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_210/nonmatchings/effect_210", func_801A0C44);
#endif

void func_801A0CD0(BattleEffectSlot *arg0, func_801A0900_arg1 *arg1) {
    EffectSkeleton *skeleton;
    EffectJoint *joints;
    MATRIX *out;
    s32 *src;
    s32 *dst;
    s32 i;
    s32 k;

    out = arg1->unk88[arg1->unk2].unk0;
    arg1->unk0 = 1;
    arg1->unk3 = arg1->unk2++;
    if (arg1->unk2 >= 2) {
        arg1->unk2 = 0;
    }
    if (++arg1->unk1 >= 3) {
        arg1->unk1 = 2;
    }
    skeleton = arg0->unk060.mesh->skeleton;
    joints = skeleton->joints;
    for (i = 0; i < skeleton->count; i++) {
        if (arg1->unk5[i] >= 0) {
            k = 8;
            src = (s32 *)&joints[i].mtx;
            dst = (s32 *)&out[arg1->unk5[i]];
            do {
                *dst++ = *src++;
            } while (--k != 0);
        }
    }
}

void func_801A0DA8(BattleEffectSlot *arg0) {
    func_801A16F4_arg0 *task = func_800B2A84(&D_801BD0C0, func_801A16F4);

    task->unkC = 0;
    task->unkE = 0;
    task->unk22 = 0;
    task->unk20 = arg0 - D_800EF2D0;
}

static s32 func_801A0E10(func_801A0E10_arg0 *arg0) {
    BattleSpritePrim *prim;
    void *head;
    u32 frame;

    if (arg0->unkE > 0) {
        if (D_801A8EE4 != 0) {
            return 0;
        }
        arg0->unkE--;
    } else {
        func_800C96E4(&arg0->unk10, arg0->unk20, -(arg0->unk20 >> 3));
        prim = func_800B3698(sizeof(BattleSpritePrim));
        prim->anim = func_800C94B8(5);
        prim->frame = 9 - arg0->unkC;
        prim->clutRow[0] = 4;
        prim->flags = BATTLE_SPRITE_FLAG_KEEP_CLUT0;
        head = D_801BCAE8;
        D_801BCAE8 = func_800C9E10(prim, D_800FA5E8->ot, 2, head);
        func_800B36B8(sizeof(BattleSpritePrim));
        if (D_801A8EE4 != 0) {
            return 0;
        }
        frame = arg0->unkC - 1;
        arg0->unk10.vx += arg0->unk18.vx;
        arg0->unk18.vx -= arg0->unk18.vx >> 4;
        arg0->unkC = frame;
        arg0->unk10.vy += arg0->unk18.vy;
        arg0->unk18.vy += arg0->unk18.vy >> 4;
        arg0->unk10.vz += arg0->unk18.vz;
        arg0->unk18.vz -= arg0->unk18.vz >> 4;
        arg0->unk20 -= 0x40;
        return (frame >> 14) & 2;
    }
    return 0;
}

static s32 func_801A0F90(func_801A0F90_arg0 *arg0) {
    BattleSpritePrim *prim;
    s16 frame;
    void *head;

    if (arg0->unkE > 0) {
        if (D_801A8EE4 != 0) {
            return 0;
        }
        arg0->unkE--;
    } else {
        func_800C96E4(&arg0->unk10, arg0->unk1C, -(arg0->unk1C >> 3));
        prim = func_800B3698(sizeof(BattleSpritePrim));
        prim->anim = &D_801BCF14;
        prim->frame = arg0->unkC;
        prim->flags = 0;
        head = D_801BCAE8;
        D_801BCAE8 = func_800C9E10(prim, D_800FA5E8->ot, 2, head);
        func_800B36B8(sizeof(BattleSpritePrim));
        if (D_801A8EE4 != 0) {
            return 0;
        }
        frame = arg0->unkC + 1;
        arg0->unk10.vy += arg0->unk10.pad;
        arg0->unk10.pad += arg0->unk10.pad >> 5;
        arg0->unk1C -= arg0->unk1C >> 6;
        arg0->unkC = frame;
        return (frame > 15) * 2;
    }
    return 0;
}

static s32 func_801A10C0(func_801A10C0_arg0 *arg0) {
    BattleSpritePrim *prim;
    func_801A0F90_arg0 *spark;
    func_801A0E10_arg0 *ember;
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    s32 i;
    s32 shade;
    s16 frame;
    void *head;

    if (arg0->unkE > 0) {
        if (D_801A8EE4 != 0) {
            return 0;
        }
        arg0->unkE--;
        return 0;
    }
    func_800C96E4(&arg0->unk10, arg0->unk1C, -(arg0->unk1C >> 4));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801BCBBC;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    head = D_801BCAE8;
    D_801BCAE8 = func_800C9E10(prim, D_800FA5E8->ot, 2, head);

    rot.vx = ONE / 4;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.pad;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = arg0->unk1C;
    scale.vz = ONE;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    shade = arg0->unk10.vy;
    if (shade < -2000) {
        shade = -2000;
    }
    shade = shade * ONE / -2000;
    shade = 160 - shade * 160 / ONE;
    prim->anim = &D_801BCD68;
    prim->frame = arg0->unkC;
    prim->colour.b = shade;
    prim->colour.g = shade;
    prim->colour.r = shade;
    prim->flags = BATTLE_SPRITE_FLAG_COLOUR | BATTLE_SPRITE_FLAG_UV_INSET;
    head = D_801BCAE8;
    D_801BCAE8 = func_800C9E10(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_801A8EE4 != 0) {
        return 0;
    }
    if (arg0->unkC == 0) {
        for (i = 0; i < 4; i++) {
            spark = func_800B2A84(&D_801BD0C0, func_801A0F90);
            spark->unkC = 0;
            spark->unkE = i + rand() % 6;
            spark->unk10 = arg0->unk10;
            spark->unk10.vx += -150 + rand() % 300;
            spark->unk10.vy -= rand() % 100;
            spark->unk10.vz += -150 + rand() % 300;
            spark->unk10.pad = -(rand() % 30 + 20);
            spark->unk1C = rand() % 1280 + 2560;
        }
        for (i = 0; i < 10; i++) {
            ember = func_800B2A84(&D_801BD0C0, func_801A0E10);
            ember->unkC = rand() % 4 + 5;
            ember->unkE = i + rand() % 4;
            ember->unk10 = arg0->unk10;
            ember->unk10.vx += -200 + rand() % 400;
            ember->unk10.vy -= rand() % 200;
            ember->unk10.vz += -200 + rand() % 400;
            ember->unk18.vx = rand() % 80 - 40;
            ember->unk18.vy = -(rand() % 50 + 20);
            ember->unk18.vz = rand() % 80 - 40;
            ember->unk20 = rand() % 1536 + 2304;
        }
    }
    frame = arg0->unkC + 1;
    arg0->unkC = frame;
    return (frame > 15) * 2;
}

static s32 func_801A16F4(func_801A16F4_arg0 *arg0) {
    SVECTOR pos;
    func_801A10C0_arg0 *burst;
    s32 range;
    s32 i;

    if (D_801A8EE4 != 0) {
        return 0;
    }
    if (arg0->unkC == 1) {
        range = D_800EF2D0[arg0->unk20].unk026 * 175 >> 8;
        if (range > 1000) {
            range = 1000;
        }
        func_800C6DEC(&D_800EF2D0[arg0->unk20], &pos);
        for (i = 0; i < 4; i++) {
            burst = func_800B2A84(&D_801BD0C0, func_801A10C0);
            burst->unkC = 0;
            burst->unkE = i * 2 + rand() % 6;
            burst->unk10 = pos;
            burst->unk10.vx += rand() % range - (range >> 1);
            burst->unk10.vy += rand() % range - (range >> 1);
            burst->unk10.vz += rand() % range - (range >> 1);
            burst->unk10.pad = D_800EF2D0[arg0->unk20].unk024;
            if (burst->unk10.vy > burst->unk10.pad - 550) {
                burst->unk10.vy += -500 - rand() % 300;
            }
            burst->unk1C = rand() % 1536 + 3328;
        }
    }
    if (arg0->unkC == 6) {
        func_800C6DEC(&D_800EF2D0[arg0->unk20], &pos);
    }
    return (++arg0->unkC > 21) * 2;
}

static void func_801A19CC(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    EffectJoint *joint;

    if (arg1 >= EFFECT_SKELETON_UNK_F0) {
        arg1 = skeleton->unk004[arg1 - EFFECT_SKELETON_UNK_F0];
    }
    joint = &joints[arg1];
    arg2->vx = arg2->vy = 0;
    arg2->vz = -ONE;
    ApplyMatrixLV(&joint->mtx, arg2, arg2);
    VectorNormal(arg2, arg2);
    arg3->vx = joint->mtx.t[0];
    arg3->vy = joint->mtx.t[1];
    arg3->vz = joint->mtx.t[2];
}

void func_801A1A84(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    func_801A19CC(&arg0->unk060, arg1, arg2, arg3);
    ApplyMatrixLV(&arg0->mtx, arg2, arg2);
    VectorNormal(arg2, arg2);
    ApplyMatrixSV(&arg0->mtx, arg3, arg3);
    arg3->vx += arg0->mtx.t[0];
    arg3->vy += arg0->mtx.t[1];
    arg3->vz += arg0->mtx.t[2];
}

static s32 func_801A1B3C(func_801A1B3C_arg0 *arg0) {
    func_801A1B3C_work *work = func_800B3698(sizeof(func_801A1B3C_work));
    VECTOR *spline;
    POLY_G4 *quad;
    POLY_G4 *second;
    s32 points;
    s32 count;
    s32 shift;
    s32 i;

    func_801A1A84(&D_800EF2D0[4], 1, &work->unk30, &work->unk20);
    work->unk28.vx = work->unk20.vx + ((work->unk30.vx * 777) >> 12);
    work->unk28.vy = work->unk20.vy + ((work->unk30.vy * 777) >> 12);
    work->unk28.vz = work->unk20.vz + ((work->unk30.vz * 777) >> 12);
    i = arg0->unkC % 7;
    arg0->unk10[i].unk0 = 1;
    arg0->unk10[i].unk4 = work->unk20;
    arg0->unk10[i].unkC = work->unk28;
    if (arg0->unkC > 52) {
        count = 60 - arg0->unkC;
    } else {
        count = 7;
    }
    for (points = 0; points < count; points++) {
        if (arg0->unk10[i].unk0 == 0) {
            break;
        }
        arg0->unk9C[points] = arg0->unk10[i].unk4;
        arg0->unkDC[points] = arg0->unk10[i].unkC;
        if (--i < 0) {
            i = 6;
        }
    }
    if (points >= 2) {
        spline = func_800B3698(sizeof(func_801A1B3C_spline));
        func_800C7134(points, arg0->unk9C, spline);
        for (i = 0; i < 32; i++) {
            func_800C71D8(points, (func_800C71D8_arg1 *)spline, &arg0->unk11C[i], (i << 12) / 31);
        }
        func_800C7134(points, arg0->unkDC, spline);
        for (i = 0; i < 32; i++) {
            func_800C71D8(points, (func_800C71D8_arg1 *)spline, &arg0->unk21C[i], (i << 12) / 31);
        }
        func_800B36B8(sizeof(func_801A1B3C_spline));
        arg0->unk31C = arg0->unk21C[0];
        arg0->unk32C.vx = arg0->unk21C[0].vx - arg0->unk21C[1].vx;
        arg0->unk32C.vy = arg0->unk21C[0].vy - arg0->unk21C[1].vy;
        arg0->unk32C.vz = arg0->unk21C[0].vz - arg0->unk21C[1].vz;
        VectorNormal(&arg0->unk32C, &arg0->unk32C);
        shift = 2;
        i = 0;
        arg0->unk324 = arg0->unk11C[0];
        arg0->unk33C.vx = arg0->unk31C.vx - arg0->unk324.vx;
        arg0->unk33C.vy = arg0->unk31C.vy - arg0->unk324.vy;
        arg0->unk33C.vz = arg0->unk31C.vz - arg0->unk324.vz;
        VectorNormal(&arg0->unk33C, &arg0->unk33C);
        SetRotMatrix(&D_800F02C8);
        SetTransMatrix(&D_800F02C8);
        SetFarColor(0, 0, 0);
        quad = D_801BCAE8;
        second = quad + 1;
        work->unk1C = work->unk14 = 0x3A185820;
        for (; i < 30; i++) {
            work->unk10 = work->unk14;
            quad->tag = 0x8000000;
            gte_ldv3(&arg0->unk11C[i], &arg0->unk11C[i + 1], &arg0->unk21C[i]);
            gte_rtpt();
            gte_stflg(&work->unkC);
            if (!(work->unkC & 0x60000)) {
                gte_stsxy3(&quad->x0, &quad->x1, &quad->x2);
                gte_ldv0(&arg0->unk21C[i + 1]);
                gte_rtps();
                count = (i << 12) / 30;
                gte_stsxy(&quad->x3);
                gte_avsz4();
                gte_stotz(&work->unk8);
                gte_lddp(count);
                gte_ldrgb(&work->unk1C);
                gte_dpcs();
                gte_strgb(&work->unk14);
                *(u32 *)&quad->r0 = *(u32 *)&quad->r2 = work->unk10;
                *(u32 *)&quad->r1 = *(u32 *)&quad->r3 = work->unk14;
                addPrim(&D_800FA5E8->ot[work->unk8 >> shift], quad);
                second->tag = 0x8000000;
                *(u32 *)&second->r0 = *(u32 *)&second->r1 = 0x3A000000;
                *(u32 *)&second->r2 = work->unk10;
                *(u32 *)&second->r3 = work->unk14;
                *(s32 *)&second->x0 = *(s32 *)&quad->x0;
                *(s32 *)&second->x1 = *(s32 *)&quad->x1;
                *(s32 *)&second->x2 = *(s32 *)&quad->x2;
                *(s32 *)&second->x3 = *(s32 *)&quad->x3;
                addPrim(&D_800FA5E8->ot[work->unk8 >> shift], second);
                quad += 2;
                second += 2;
            }
        }
        D_801BCAE8 = second;
    }
    func_800B36B8(sizeof(func_801A1B3C_work));
    if (D_801A8EE4 != 0) {
        return 0;
    }
    return (++arg0->unkC > 58) * 2;
}

void func_801A21E8(void) {
    func_801A1B3C_arg0 *task = func_800B2A84(&D_801BCB08, func_801A1B3C);
    s32 i;

    task->unkC = 0;
    for (i = 0; i < 7; i++) {
        task->unk10[i].unk0 = 0;
    }
}
