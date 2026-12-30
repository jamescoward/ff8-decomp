#include "common.h"
#include "battle.h"
#include "effect.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/libgte.h"
#include "psxsdk/inline_c.h"
#include "battle/bc_object9.h"
#include "effect/gte_func_801A459C.h"
#include "effect/lib/func_801A3EA4.h"

#define FUNC_801A3D5C_FLAG_1 0x1
#define FUNC_801A3D5C_FLAG_2 0x2
#define FUNC_801A3D5C_FLAG_4 0x4
#define FUNC_801A3D5C_FLAG_8 0x8
#define FUNC_801A3D5C_FLAG_10 0x10

// A projected vertex: its screen position, its depth and which screen edges it is outside of.
typedef struct {
    /** 0x00 */ DVECTOR unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ union {
        /** 0x00 */ u16 half;
        /** 0x00 */ u8 byte[2];
    } unk6;
} func_801A3D5C_vertex;

typedef struct {
    /** 0x00 */ s16 *unk0;
    /** 0x04 */ func_801A3D5C_vertex *unk4;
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
    /** 0x1C */ func_801A3D5C_vertex unk1C[4];
    /** 0x3C */ s32 unk3C;
    /** 0x40 */ u8 pad40[0x44 - 0x40];
    /** 0x44 */ s32 unk44;
    /** 0x48 */ u8 pad48[0x4C - 0x48];
    /** 0x4C */ func_801A3EA4_arg1 *unk4C;
    /** 0x50 */ MATRIX *unk50;
} func_801A35C4_arg0; /* 0x54 */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_801A35C4_arg0 unk20;
} func_801A3EA4_work; /* 0x74 */

static void *func_801A35C4(func_801A35C4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
static void func_801A3D5C(s16 **arg0, func_801A3D5C_vertex **arg1, func_801A35C4_arg0 *arg2);

static void *func_801A35C4(func_801A35C4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectMeshTri *tri = (EffectMeshTri *)arg0->unk0;
    EffectMeshQuad *quad;
    s32 unused[5]; // never used, but the stack frame only matches the original with it
    POLY_FT3 *ft3 = arg3;
    POLY_FT4 *ft4;
    func_801A3D5C_vertex *verts = arg0->unk4;

    while (--arg0->unk8 != 0xFFFF) {
        arg0->unk1C[0] = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
        if (arg0->unk1C[0].unk6.half < FUNC_801A3D5C_FLAG_10) {
            arg0->unk1C[1] = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
            if (arg0->unk1C[1].unk6.half < FUNC_801A3D5C_FLAG_10) {
                arg0->unk1C[2] = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
                if (arg0->unk1C[2].unk6.half < FUNC_801A3D5C_FLAG_10 && !(arg0->unk1C[0].unk6.byte[0] & arg0->unk1C[1].unk6.byte[0] & arg0->unk1C[2].unk6.byte[0])) {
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
        if (arg0->unk1C[0].unk6.half < FUNC_801A3D5C_FLAG_10) {
            arg0->unk1C[1] = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
            if (arg0->unk1C[1].unk6.half < FUNC_801A3D5C_FLAG_10) {
                arg0->unk1C[2] = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
                if (arg0->unk1C[2].unk6.half < FUNC_801A3D5C_FLAG_10) {
                    arg0->unk1C[3] = verts[quad->idx3 & EFFECT_MESH_INDEX_MASK];
                    if (arg0->unk1C[3].unk6.half < FUNC_801A3D5C_FLAG_10 && !(arg0->unk1C[0].unk6.byte[0] & arg0->unk1C[1].unk6.byte[0] & arg0->unk1C[2].unk6.byte[0] & arg0->unk1C[3].unk6.byte[0])) {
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

static void func_801A3B44(EffectMesh *arg0, func_801A35C4_arg0 *arg1, u32 *arg2, s32 arg3) {
    s16 *stream;
    func_801A3D5C_vertex *out;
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
                    mtx = &arg1->unk50[slot + EFFECT_FUNC_801A3EA4_COUNT];
                    gte_SetRotMatrix(mtx);
                    gte_SetTransMatrix(mtx);
                    func_801A3D5C(&stream, &out, arg1);
                } else {
                    count = *stream++;
                    stream += count * 3;
                    // The match needs the loop to count down.
                    while (--count != -1) {
                        out->unk6.half = FUNC_801A3D5C_FLAG_10;
                        out++;
                    }
                }
            }
            stream = (s16 *)(((intrptr_t)stream + 3) & ~3);
            arg1->unk8 = *stream++;
            arg1->unkA = *stream++;
            stream += 4;
            arg1->unk0 = stream;
            // The head holds an address as a word.
            EFFECT_FUNC_801A3EA4_HEAD = (s32)func_801A35C4(arg1, arg2, arg3, (void *)EFFECT_FUNC_801A3EA4_HEAD);
        }
    }
}

static void func_801A3D5C(s16 **arg0, func_801A3D5C_vertex **arg1, func_801A35C4_arg0 *arg2) {
    func_801A3D5C_vertex *out = *arg1;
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
            out->unk6.half = FUNC_801A3D5C_FLAG_10;
        } else {
            arg2->unk1C[0].unk6.half = 0;
            if (arg2->unk1C[0].unk0.vx < arg2->unkC) {
                arg2->unk1C[0].unk6.half = FUNC_801A3D5C_FLAG_1;
            } else if (arg2->unk1C[0].unk0.vx >= arg2->unk10) {
                arg2->unk1C[0].unk6.half = FUNC_801A3D5C_FLAG_2;
            }
            if (arg2->unk1C[0].unk0.vy < arg2->unkE) {
                arg2->unk1C[0].unk6.half |= FUNC_801A3D5C_FLAG_4;
            } else if (arg2->unk1C[0].unk0.vy >= arg2->unk12) {
                arg2->unk1C[0].unk6.half |= FUNC_801A3D5C_FLAG_8;
            }
            *out = arg2->unk1C[0];
        }
        out++;
    }
    *arg0 = stream;
    *arg1 = out;
}

void func_801A3EA4(BattleEffectSlot *arg0, func_801A3EA4_arg1 *arg1) {
    func_801A3EA4_work *work = func_800B3698(sizeof(func_801A3EA4_work));
    struct EffectAttachment *attach = &arg0->unk060;
    s32 shade;
    s32 i;
    s32 j;

    work->unk20.unk10 = 320;
    work->unk20.unkC = 0;
    work->unk20.unkE = 0;
    work->unk20.unk12 = 216;
    // D_800F085C is a byte cursor reused here as this pointer type.
    work->unk20.unk4 = (func_801A3D5C_vertex *)D_800F085C;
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
            gte_MulMatrix0(&work->unk0, &work->unk20.unk50[j], &work->unk20.unk50[j + EFFECT_FUNC_801A3EA4_COUNT]);
            gte_SetTransMatrix(&work->unk0);
            gte_ldlv0(work->unk20.unk50[j].t);
            gte_rt();
            gte_stlvnl(work->unk20.unk50[j + EFFECT_FUNC_801A3EA4_COUNT].t);
        }
        func_801A3B44(attach->mesh, &work->unk20, D_800FA5E8->ot, 0);
    }
    func_800B36B8(sizeof(func_801A3EA4_work));
    if (arg1->unk0 == 0 && arg1->unk1 != 0) {
        arg1->unk1--;
    }
    arg1->unk0 = 0;
}
