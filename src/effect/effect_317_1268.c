/**
 * @file effect_317_1268.c
 * @brief Acid (Quistis)
 */
#include "common.h"
#include "effect/effect_317_1268.h"
#include "effect/lib/fill.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"
#include "effect.h"
#include "effect/effect_317_024C.h"
#include "effect/gte_func_801A459C.h"

typedef struct {
    /** 0x00 */ DVECTOR unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u8 unk6[2];
} func_801A135C_vertex;

typedef struct {
    /** 0x00 */ void *unk0;
    /** 0x04 */ func_801A135C_vertex *unk4;
    /** 0x08 */ func_801A135C_vertex *unk8;
    /** 0x0C */ u8 *unkC;
    /** 0x10 */ s16 *unk10;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ u16 unk1C;
    /** 0x1E */ u16 unk1E;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ s16 unk26;
    /** 0x28 */ CVECTOR unk28;
    /** 0x2C */ s32 unk2C;
    /** 0x30 */ func_801A135C_vertex unk30[4];
    /** 0x50 */ s32 unk50;
    /** 0x54 */ u8 pad54[0x4];
    /** 0x58 */ s32 unk58;
    /** 0x5C */ u8 pad5C[0x4];
    /** 0x60 */ s16 unk60;
    /** 0x62 */ u8 pad62[0x2];
} func_801A135C_arg0;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_801A135C_arg0 unk20;
} func_801A1CEC_work;

typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ s16 *unk4;
    /** 0x08 */ s8 *unk8;
} func_801A1E54_arg0;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR *unk8;
    /** 0x0C */ s32 unkC;
} func_801A2CEC_req;

#define D_801A6A34_SIZE 128
extern u8 D_801A6A34[D_801A6A34_SIZE][D_801A6A34_SIZE];

extern BattleSpriteAnim D_801A620C;
extern BattleSpriteAnim D_801A636C;
extern BattleSpriteAnim D_801A6518;

extern u8 D_801A6938[];
extern EffectPoseModel D_801A5094;
extern func_800B3B54_arg2 D_801A3520;

extern SVECTOR D_801AAA54;
extern func_800B2A84_List D_801AAA5C;
extern func_800B2A84_List D_801AAA6C;
extern func_800B2A84_List D_801AAA7C;
extern SVECTOR D_801AAA9C;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
} func_801A20F0_arg0;

typedef struct func_801A2364_ret {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ DVECTOR unk10;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ u8 pad16[0x2];
    /** 0x18 */ DVECTOR unk18;
    /** 0x1C */ u8 pad1C[0x4];
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
    /** 0x24 */ struct func_801A2364_ret *unk24;
} func_801A2364_ret;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ func_801A2364_ret *unk10;
    /** 0x14 */ func_801A2364_ret *unk14;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ MATRIX unk28;
    /** 0x48 */ s16 unk48;
    /** 0x4A */ s16 unk4A;
    /** 0x4C */ s16 unk4C;
    /** 0x4E */ u8 pad4E[0x2];
} func_801A27F0_arg0;

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ s16 unkE;
    /** 0x010 */ BattleEffectSlot *unk10;
    /** 0x014 */ s16 unk14;
    /** 0x016 */ SVECTOR unk16;
    /** 0x01E */ u8 pad1E[0x2];
    /** 0x020 */ s32 unk20[146];
} func_801A2CEC_arg0;

#define D_801AAAA4_UNK1708_COUNT 256

typedef struct {
    /** 0x00000 */ func_801A20F0_arg0 unk0[128];
    /** 0x01000 */ func_801A27F0_arg0 unk1000[8];
    /** 0x01280 */ func_801A2CEC_arg0 unk1280;
    /** 0x014E8 */ struct EffectMesh unk14E8[2];
    /** 0x01508 */ SVECTOR unk1508[64];
    /** 0x01708 */ func_801A2364_ret unk1708[D_801AAAA4_UNK1708_COUNT];
    /** 0x03F08 */ u8 unk3F08[0x800];
    /** 0x04708 */ u8 unk4708[2][0x10000];
} D_801AAAA4_data;

extern D_801AAAA4_data *D_801D34E8;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3184_arg0;

extern func_801A3184_arg0 D_801D34D4;

extern BattleEffectSlot *D_801D34CC;

extern EffectAnimSet *D_801D34C8;

extern D_801AAAA4_data D_801AAAA4;

extern func_800B2A84_List D_801AAA8C;

extern u8 D_801A6610[];

s32 func_801A3184(func_801A3184_arg0 *arg0);

static void *func_801A135C(func_801A135C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
static s32 func_801A1890(EffectMesh *arg0, func_801A135C_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4);
static void func_801A1AE8(func_801A135C_arg0 *arg0);
static void func_801A1C68(func_801A135C_arg0 *arg0);
static void func_801A1CEC(BattleEffectSlot *arg0, s32 arg1);
void func_801A1E54(func_801A1E54_arg0 *arg0);
static void func_801A1F2C(func_801A1E54_arg0 *arg0, struct EffectAttachment *arg1);
static void func_801A203C(BattleEffectSlot *arg0);
static void func_801A23E0(func_801A2364_ret *arg0, func_801A2364_ret *arg1, DVECTOR *arg2, DVECTOR *arg3);
static void func_801A25F4(func_801A2364_ret *arg0, s32 arg1);
static s32 func_801A20F0(func_801A20F0_arg0 *arg0);
static s32 func_801A21A0(func_801A20F0_arg0 *arg0);
static s32 func_801A227C(func_801A20F0_arg0 *arg0);
static func_801A2364_ret *func_801A2364(SVECTOR *arg0, s32 arg1);
static s32 func_801A27F0(func_801A27F0_arg0 *arg0);
static func_801A2364_ret *func_801A2B80(SVECTOR *arg0, SVECTOR *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
static s32 func_801A2CEC(func_801A2CEC_arg0 *arg0);

void func_801A1268(SVECTOR *arg0, SVECTOR *arg1) {
    MATRIX m;
    EffectJoint *joints = D_801D34CC->unk060.mesh->skeleton->joints;

    func_800BC420(&D_801D34CC->unk060);
    CompMatrix(&D_801D34CC->mtx, &joints[arg0->pad].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stsv(arg1);
}

static void *func_801A135C(func_801A135C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectMeshTri *tri = arg0->unk0;
    EffectMeshQuad *quad;
    POLY_FT3 *ft3 = arg3;
    POLY_FT4 *ft4;
    func_801A135C_vertex *verts = arg0->unk4;

    while (--arg0->unk14 != 0xFFFF) {
        arg0->unk30[0] = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk30[1] = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk30[2] = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
        if ((arg0->unk30[0].unk6[0] | arg0->unk30[1].unk6[0] | arg0->unk30[2].unk6[0]) < 0x10 && !(arg0->unk30[0].unk6[0] & arg0->unk30[1].unk6[0] & arg0->unk30[2].unk6[0])) {
            gte_ldsxy3(*(s32 *)&arg0->unk30[0].unk0, *(s32 *)&arg0->unk30[1].unk0, *(s32 *)&arg0->unk30[2].unk0);
            gte_nclip();
            gte_stopz(&arg0->unk50);
            if (arg0->unk50 >= 0) {
                u32 code;

                gte_ldsz3(arg0->unk30[0].unk4, arg0->unk30[1].unk4, arg0->unk30[2].unk4);
                gte_avsz3();
                ft3->tag = EFFECT_PRIM_TAG(POLY_FT3);
                // The match needs the code in a local first.
                code = ((tri->tpage & EFFECT_MESH_TPAGE_ABE) << 16) | EFFECT_PRIM_CODE(0x24);
                *(u32 *)&ft3->r0 = *(u32 *)&arg0->unk28 | code;
                *(u32 *)&ft3->x0 = *(u32 *)&arg0->unk30[0].unk0;
                *(u32 *)&ft3->x1 = *(u32 *)&arg0->unk30[1].unk0;
                *(u32 *)&ft3->x2 = *(u32 *)&arg0->unk30[2].unk0;
                *(u32 *)&ft3->u0 = tri->uv0;
                *(u32 *)&ft3->u1 = *(u32 *)&tri->uv1;
                *(u16 *)&ft3->u2 = tri->uv2;
                ft3->tpage &= ~EFFECT_MESH_TPAGE_ABE;
                gte_stotz(&arg0->unk58);
                addPrim(&arg1[arg0->unk58 >> arg2], ft3);
                ft3++;
            }
        }
        tri++;
    }
    quad = (EffectMeshQuad *)tri;
    ft4 = (POLY_FT4 *)ft3;
    while (--arg0->unk16 != 0xFFFF) {
        arg0->unk30[0] = verts[quad->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk30[1] = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk30[2] = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
        arg0->unk30[3] = verts[quad->idx3 & EFFECT_MESH_INDEX_MASK];
        if ((arg0->unk30[0].unk6[0] | arg0->unk30[1].unk6[0] | arg0->unk30[2].unk6[0] | arg0->unk30[3].unk6[0]) < 0x10 && !(arg0->unk30[0].unk6[0] & arg0->unk30[1].unk6[0] & arg0->unk30[2].unk6[0] & arg0->unk30[3].unk6[0])) {
            gte_ldsxy3(*(s32 *)&arg0->unk30[0].unk0, *(s32 *)&arg0->unk30[1].unk0, *(s32 *)&arg0->unk30[2].unk0);
            gte_nclip();
            gte_stopz(&arg0->unk50);
            if (arg0->unk50 >= 0) {
                u32 code;

                gte_ldsz4(arg0->unk30[0].unk4, arg0->unk30[1].unk4, arg0->unk30[2].unk4, arg0->unk30[3].unk4);
                gte_avsz4();
                ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
                code = ((quad->tpage & EFFECT_MESH_TPAGE_ABE) << 16) | EFFECT_PRIM_CODE(0x2C);
                *(u32 *)&ft4->r0 = *(u32 *)&arg0->unk28 | code;
                *(u32 *)&ft4->x0 = *(u32 *)&arg0->unk30[0].unk0;
                *(u32 *)&ft4->x1 = *(u32 *)&arg0->unk30[1].unk0;
                *(u32 *)&ft4->x2 = *(u32 *)&arg0->unk30[2].unk0;
                *(u32 *)&ft4->x3 = *(u32 *)&arg0->unk30[3].unk0;
                *(u32 *)&ft4->u0 = quad->uv0;
                *(u32 *)&ft4->u1 = *(u32 *)&quad->uv1;
                *(u16 *)&ft4->u2 = quad->uv2;
                *(u16 *)&ft4->u3 = quad->uv3;
                ft4->tpage &= ~EFFECT_MESH_TPAGE_ABE;
                gte_stotz(&arg0->unk58);
                addPrim(&arg1[arg0->unk58 >> arg2], ft4);
                ft4++;
            }
        }
        quad++;
    }
    return ft4;
}

static s32 func_801A1890(EffectMesh *arg0, func_801A135C_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4) {
    EffectJoint *joints = arg0->skeleton->joints;
    u32 *parts = arg0->parts;
    s32 count = *parts++;
    s32 groups;
    s32 mask;
    s32 i;
    s32 j;
    MATRIX *joint;

    for (i = 0; i < count; i++) {
        arg1->unk10 = (s16 *)((u8 *)arg0->parts + *parts++);
        mask = 1 << i;
        if (arg1->unk2C & mask) {
            arg1->unk8 = arg1->unk4;
            groups = *arg1->unk10++;
            for (j = 0; j < groups; j++) {
                joint = &joints[*arg1->unk10++].mtx;
                gte_SetRotMatrix(joint);
                gte_SetTransMatrix(joint);
                func_801A1C68(arg1);
                gte_SetRotMatrix(&D_800F02C8);
                gte_SetTransMatrix(&D_800F02C8);
                func_801A1AE8(arg1);
            }
            // The address is rounded up as an integer; pointers are 32 bits wide here.
            arg1->unk10 = (s16 *)(((s32)arg1->unk10 + 3) & ~3);
            arg1->unk14 = *arg1->unk10++;
            arg1->unk16 = *arg1->unk10++;
            arg1->unk18 = *arg1->unk10++;
            arg1->unk1A = *arg1->unk10++;
            arg1->unk1C = *arg1->unk10++;
            arg1->unk1E = *arg1->unk10++;
            arg1->unk0 = arg1->unk10;
            arg4 = (s32)func_801A135C(arg1, arg2, arg3, (void *)arg4);
        }
    }
    return arg4;
}

static void func_801A1AE8(func_801A135C_arg0 *arg0) {
    s16 *stream = arg0->unk10;
    func_801A135C_vertex *out = arg0->unk8;
    s32 count = *stream++;
    SVECTOR unused; // never used, but the stack frame only matches the original with it

    while (--count != -1) {
        out->unk0.vy += (*arg0->unkC++ * arg0->unk60) >> 10;
        gte_ldv0(out);
        gte_rtps();
        stream += 3;
        gte_stsxy(&arg0->unk30[0].unk0);
        gte_stszotz(&arg0->unk30[0].unk4);
        if (arg0->unk30[0].unk4 == 0) {
            *(u16 *)out->unk6 = 0x10;
        } else {
            if (arg0->unk30[0].unk0.vx < arg0->unk20) {
                *(u16 *)arg0->unk30[0].unk6 |= 1;
            } else if (arg0->unk30[0].unk0.vx >= arg0->unk24) {
                *(u16 *)arg0->unk30[0].unk6 |= 2;
            }
            if (arg0->unk30[0].unk0.vy < arg0->unk22) {
                *(u16 *)arg0->unk30[0].unk6 |= 4;
            } else if (arg0->unk30[0].unk0.vy >= arg0->unk26) {
                *(u16 *)arg0->unk30[0].unk6 |= 8;
            }
            *out = arg0->unk30[0];
        }
        out++;
    }
    arg0->unk10 = stream;
    arg0->unk8 = out;
}

static void func_801A1C68(func_801A135C_arg0 *arg0) {
    s16 *stream = arg0->unk10;
    SVECTOR *out = (SVECTOR *)arg0->unk8;
    s32 count = *stream++;
    SVECTOR unused; // never used, but the stack frame only matches the original with it

    while (--count != -1) {
        gte_func_801A459C(stream);
        gte_rt();
        stream += 3;
        gte_stsv(out);
        out++;
    }
}

static void func_801A1CEC(BattleEffectSlot *arg0, s32 arg1) {
    func_801A1CEC_work *work = func_800B3698(sizeof(func_801A1CEC_work));
    struct EffectAttachment *attach;
    struct EffectAttachment *second;

    work->unk20.unk60 = arg1;
    attach = &arg0->unk060;
    work->unk20.unkC = D_801D34E8->unk3F08;
    D_800FA5F0 = func_800BC060(arg0, D_800FA5E8->unk4040, 0x10, D_800FA5F0);
    func_800BD1B4(attach, &arg0->mtx);
    work->unk20.unk20 = 0;
    work->unk20.unk22 = 0;
    work->unk20.unk24 = 320;
    work->unk20.unk26 = 216;
    work->unk20.unk4 = (func_801A135C_vertex *)D_800F085C;
    *(u32 *)&work->unk20.unk28 = arg0->unk028.word;
    work->unk20.unk2C = arg0->unk07C;
    D_800FA5F0 = func_801A1890(attach->mesh, &work->unk20, D_800FA5E8->ot, 0, D_800FA5F0);
    func_800BC420(attach);
    second = arg0->unk078;
    if (second != NULL) {
        work->unk20.unk2C = -1;
        func_800BD1B4(second, &arg0->mtx);
        D_800FA5F0 = func_801A1890(second->mesh, &work->unk20, D_800FA5E8->ot, 0, D_800FA5F0);
        func_800BC420(second);
    }
    func_800B36B8(sizeof(func_801A1CEC_work));
}

#ifdef NON_MATCHING
void func_801A1E54(func_801A1E54_arg0 *arg0) {
    s16 *stream = arg0->unk4;
    s8 *out = arg0->unk8;
    s32 count = *stream++;
    SVECTOR v;

    while (--count != -1) {
        gte_func_801A459C(stream);
        gte_rt();
        stream += 3;
        gte_stsv(&v);
        *out++ = -(v.vy * ((rand() & 0x1F) + 0x10) >> 10);
    }
    arg0->unk4 = stream;
    arg0->unk8 = out;
}
#else
INCLUDE_ASM("asm/ovl/effect_317/nonmatchings/effect_317_1268", func_801A1E54);
#endif

static void func_801A1F2C(func_801A1E54_arg0 *arg0, struct EffectAttachment *arg1) {
    EffectMesh *mesh = arg1->mesh;
    u32 *parts = mesh->parts;
    s32 count = *parts++;
    EffectJoint *joints = mesh->skeleton->joints;
    s32 groups;
    s32 i;
    MATRIX *joint;

    for (i = 0; i < count; i++) {
        arg0->unk4 = (s16 *)((u8 *)mesh->parts + *parts++);
        groups = *arg0->unk4++;
        while (--groups != -1) {
            joint = &joints[*arg0->unk4++].mtx;
            SetRotMatrix(joint);
            SetTransMatrix(joint);
            func_801A1E54(arg0);
        }
    }
}

static void func_801A203C(BattleEffectSlot *arg0) {
    func_801A1E54_arg0 *work = func_800B3698(sizeof(func_801A1E54_arg0));
    struct EffectAttachment *attach = &arg0->unk060;
    struct EffectAttachment *second;

    work->unk8 = (s8 *)D_801D34E8->unk3F08;
    func_800BD1B4(attach, &arg0->mtx);
    func_801A1F2C(work, attach);
    func_800BC420(attach);
    second = arg0->unk078;
    if (second != NULL) {
        func_800BD1B4(second, &arg0->mtx);
        func_801A1F2C(work, second);
        func_800BC420(second);
    }
    func_800B36B8(sizeof(func_801A1E54_arg0));
}

static s32 func_801A20F0(func_801A20F0_arg0 *arg0) {
    BattleSpritePrim *prim;
    void *head; // never used, but the compiled code only matches the original with it

    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801A636C;
    head = D_801D34C4;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    D_801D34C4 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D34C4);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC++;
    return arg0->unkC >= 16 ? 2 : 0;
}

static s32 func_801A21A0(func_801A20F0_arg0 *arg0) {
    BattleSpritePrim *prim;
    void *head; // never used, but the compiled code only matches the original with it

    func_800C96E4(&arg0->unk10, arg0->unk10.pad, 0);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801A6518;
    head = D_801D34C4;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    D_801D34C4 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D34C4);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk10.vx += arg0->unk18.vx;
    arg0->unk10.vy += arg0->unk18.vy;
    arg0->unk10.vz += arg0->unk18.vz;
    arg0->unk18.vy += 16;
    arg0->unkC++;
    return arg0->unkC >= 9 ? 2 : 0;
}

static s32 func_801A227C(func_801A20F0_arg0 *arg0) {
    BattleSpritePrim *prim;
    void *head; // never used, but the compiled code only matches the original with it

    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801A620C;
    head = D_801D34C4;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    D_801D34C4 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D34C4);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk18.vy++;
    arg0->unk10.vx += arg0->unk18.vx;
    arg0->unk10.vy += arg0->unk18.vy;
    arg0->unk10.vz += arg0->unk18.vz;
    arg0->unkC++;
    return arg0->unkC >= 13 ? 2 : 0;
}

static func_801A2364_ret *func_801A2364(SVECTOR *arg0, s32 arg1) {
    func_801A2364_ret *point = D_801D34E8->unk1708;
    func_801A2364_ret *result;
    s32 i = D_801AAAA4_UNK1708_COUNT;

    // The match needs the count to go down, and the goto.
    do {
        i--;
        if (point->unk0.pad == -1) {
            goto found;
        }
        point++;
    } while (i != 0);
    return NULL;

found:
    point->unk0 = *arg0;
    result = point;
    result->unk0.pad = arg1;
    result->unk8.pad = 10;
    result->unk20 = 0x800;
    result->unk24 = NULL;
    return result;
}

static void func_801A23E0(func_801A2364_ret *arg0, func_801A2364_ret *arg1, DVECTOR *arg2, DVECTOR *arg3) {
    s32 x;
    s32 y;
    s32 absDy;
    s32 absDx;
    s32 length;
    s32 dirX;
    s32 dirY;
    s32 scale;

    if (arg0->unk14 < 0) {
        return;
    }
    if (arg1 != NULL) {
        if (arg1->unk14 < 0) {
            return;
        }
        y = arg1->unk10.vx - arg0->unk10.vx;
        absDx = y;
        if (absDx < 0) {
            absDx = -absDx;
        }
        if (absDx > D_801A6A34_SIZE - 1) {
            absDx = D_801A6A34_SIZE - 1;
        }
        x = arg0->unk10.vy - arg1->unk10.vy;
        absDy = x;
        if (absDy < 0) {
            absDy = -absDy;
        }
        if (absDy > D_801A6A34_SIZE - 1) {
            absDy = D_801A6A34_SIZE - 1;
        }
        length = D_801A6A34[absDy][absDx];
        if (arg2 != NULL) {
            if (length == 0) {
                x = arg3->vx = arg2->vx;
                y = arg3->vy = arg2->vy;
            } else {
                dirX = (x << 12) / length;
                dirY = (y << 12) / length;
                x = dirX + arg2->vx;
                y = dirY + arg2->vy;
                arg3->vx = dirX;
                arg3->vy = dirY;
                if (x == 0 && y == 0) {
                    x = dirX * 2;
                    y = dirY * 2;
                }
                // the match needs length reused here, and the subtraction in its own statement
                length = (x * x + y * y) >> 13;
                length = ONE * 4 - length;
                x = (x * length) >> 13;
                y = (y * length) >> 13;
            }
        } else {
            if (length == 0) {
                arg0->unk14 = -1;
                return;
            }
            x = (x << 12) / length;
            y = (y << 12) / length;
            arg3->vx = x;
            arg3->vy = y;
        }
        scale = arg1->unk0.pad * 32 / (arg0->unk14 + 512);
        x = (x * scale) >> 12;
        y = (y * scale) >> 12;
    } else {
        x = y = 0;
    }
    arg0->unk18.vx = arg0->unk10.vx + x;
    arg0->unk10.vx -= x;
    arg0->unk18.vy = arg0->unk10.vy + y;
    arg0->unk10.vy -= y;
}

static void func_801A25F4(func_801A2364_ret *arg0, s32 arg1) {
    DVECTOR dir;
    func_801A2364_ret *entry;
    func_801A2364_ret *next;
    POLY_GT4 *prim;
    u32 *ot;
    s32 color;
    s32 i;

    entry = arg0;
    func_801A23E0(entry, entry->unk24, NULL, &dir);
    entry = entry->unk24;
    // the match needs both loops to count down and to end on i != -1
    for (i = arg1 - 3; i != -1; i--) {
        func_801A23E0(entry, entry->unk24, &dir, &dir);
        entry = entry->unk24;
    }
    func_801A23E0(entry, NULL, &dir, NULL);

    entry = arg0;
    for (i = arg1 - 2; i != -1; i--) {
        next = entry->unk24;
        if (entry->unk14 > 0 && next->unk14 > 0) {
            prim = D_801D34C4;
            D_801D34C4 = prim + 1;
            // x and y are copied as one word, and u, v and the CLUT or texture page are stored as one
            *(s32 *)&prim->x0 = *(s32 *)&entry->unk10;
            *(s32 *)&prim->x1 = *(s32 *)&entry->unk18;
            *(u32 *)&prim->u0 = (getClut(320, 244) << 16) | (224 << 8) | 72;
            *(u32 *)&prim->u1 = (getTPage(1, 1, 640, 256) << 16) | (224 << 8) | 120;
            // the match needs these two signed, u16 loads the constants with another instruction
            *(s16 *)&prim->u2 = (224 << 8) | 72;
            *(s16 *)&prim->u3 = (224 << 8) | 120;
            *(s32 *)&prim->x2 = *(s32 *)&next->unk10;
            *(s32 *)&prim->x3 = *(s32 *)&next->unk18;
            color = entry->unk20 >> 4;
            // r, g, b and code in one store
            *(u32 *)&prim->r0 = *(u32 *)&prim->r1 = (color << 16) | (color << 8) | color;
            color = next->unk20 >> 4;
            *(u32 *)&prim->r2 = *(u32 *)&prim->r3 = (color << 16) | (color << 8) | color;
            setPolyGT4(prim);
            setSemiTrans(prim, 1);
            ot = &D_800FA5E8->ot[(entry->unk14 + next->unk14) >> 3];
            addPrim(ot, prim);
        }
        entry = next;
    }
}

static s32 func_801A27F0(func_801A27F0_arg0 *arg0) {
    SVECTOR pos;
    SVECTOR offset;
    func_801A20F0_arg0 *spark;
    func_801A2364_ret *point;
    s32 step;
    s32 i;

    // The match needs this loop to count down.
    for (i = 2; i != 0; i--) {
        if (arg0->unk18.pad < ONE) {
            arg0->unk18.pad += arg0->unk20.pad;
            LoadAverageShort12(&arg0->unk18, &arg0->unk20, ONE - arg0->unk18.pad, arg0->unk18.pad, &pos);
            step = (s16)rsin(arg0->unk18.pad >> 1);
            pos.vy -= step >> 2;
            offset.vx = rsin(arg0->unk4A) * (step >> 4) >> 12;
            offset.vy = rcos(arg0->unk4A) * (step >> 4) >> 12;
            offset.vz = 0;
            ApplyMatrixSV(&arg0->unk28, &offset, &offset);
            arg0->unk4A += 0x100;
            pos.vx += offset.vx;
            pos.vy += offset.vy;
            pos.vz += offset.vz;
            if (arg0->unk18.pad >= ONE && arg0->unk48 >= 0) {
                spark = func_800B2A84(&D_801AAA5C, func_801A20F0);
                if (spark != NULL) {
                    spark->unkC = 0;
                    spark->unk10 = pos;
                    spark->unk10.pad = arg0->unk4C << 4;
                }
            }
            point = func_801A2364(&pos, arg0->unk4C);
            if (point == NULL) {
                arg0->unk18.pad = ONE;
            } else {
                arg0->unkE++;
                arg0->unk14->unk24 = point;
                arg0->unk14 = point;
                point->unk8.vx = offset.vx >> 3;
                point->unk8.vy = offset.vy >> 3;
                point->unk8.vz = offset.vz >> 3;
            }
        }
        point = arg0->unk10;
        do {
            if (point->unk20 > 0) {
                if (point->unk20 > 0x400) {
                    point->unk20 -= 0x100;
                } else {
                    point->unk20 -= 0x80;
                }
                if (point->unk20 <= 0) {
                    point->unk20 = 0;
                }
            }
            point = point->unk24;
        } while (point != NULL);
    }
    SetRotMatrix(&D_800F02C8);
    SetTransMatrix(&D_800F02C8);
    point = arg0->unk10;
    do {
        gte_ldv0(&point->unk0);
        gte_rtps();
        gte_stsxy(&point->unk10);
        gte_stszotz(&point->unk14);
        point = point->unk24;
    } while (point != NULL);
    if (arg0->unkE > 1) {
        func_801A25F4(arg0->unk10, arg0->unkE);
    }
    point = arg0->unk10;
    do {
        point->unk0.vx += point->unk8.vx;
        point->unk0.vy += point->unk8.vy;
        point->unk0.vz += point->unk8.vz;
        point = point->unk24;
    } while (point != NULL);
    // The match needs the goto here: gcc would load the -1 before a loop.
again:
    point = arg0->unk10;
    if (point->unk20 == 0 && point->unk24->unk20 == 0) {
        point->unk0.pad = -1;
        arg0->unk10 = point->unk24;
        arg0->unkE--;
        if (arg0->unkE >= 2) {
            goto again;
        }
        return 2;
    }
    return 0;
}

static func_801A2364_ret *func_801A2B80(SVECTOR *arg0, SVECTOR *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    VECTOR dir;
    func_801A2364_ret *point;
    func_801A27F0_arg0 *task;
    func_801A2364_ret *result;

    point = func_801A2364(arg0, arg5);
    if (point == NULL) {
        result = NULL;
    } else {
        task = func_800B2A84(&D_801AAA6C, func_801A27F0);
        if (task == NULL) {
            point->unk0.pad = -1;
            result = NULL;
        } else {
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A27F0_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            task->unkC = 0;
            task->unk18 = *arg0;
            task->unk20 = *arg1;
            task->unk18.pad = arg3;
            task->unk20.pad = arg4;
            task->unk10 = task->unk14 = point;
            task->unkE = 1;
            task->unk4A = arg6;
            task->unk48 = arg2;
            task->unk4C = arg5;
            dir.vx = arg1->vx - arg0->vx;
            dir.vy = arg1->vy - arg0->vy;
            dir.vz = arg1->vz - arg0->vz;
            func_800B51F8(&dir, &task->unk28);
            result = point;
        }
    }
    return result;
}

static s32 func_801A2CEC(func_801A2CEC_arg0 *arg0) {
    func_801A2CEC_req req;
    SVECTOR unused;
    SVECTOR from;
    SVECTOR to;
    func_801A20F0_arg0 *spark;
    func_801A2364_ret *point;
    u32 time;
    s16 angle;
    s16 speed;
    s32 i;
    s32 j;

    if (arg0->unkC >= 25) {
        req.unk0 = arg0->unk16;
        req.unk8 = D_801D34E8->unk1508;
        effectPoseWalk(arg0->unk20, func_801A0474, (EffectDrawRequest *)&req);
    }
    time = arg0->unkC - 33;
    if (time < 40) {
        arg0->unk10->flags |= BATTLE_SLOT_FLAG_UNK04;
        func_801A1CEC(arg0->unk10, rsin((time << 11) / 40));
    } else {
        arg0->unk10->flags &= ~BATTLE_SLOT_FLAG_UNK04;
    }
    if (arg0->unkC == 10) {
        func_800C4764(D_801A6938, 0, 0x80);
    }
    time = arg0->unkC - 18;
    if (time == 0) {
        // The match needs both loops to count down.
        for (i = 3; i != 0; i--) {
            func_801A1268(&D_801AAA9C, &from);
            func_800C6DEC(D_801D34CC, &unused);
            func_800B3960(arg0->unk10, rand() * arg0->unk10->unk060.mesh->skeleton->count >> 15, 0, &to);
            point = func_801A2B80(&from, &to, arg0->unk10 - D_800EF2D0, 0, 160, 150, i * 0x555);
            if (point != NULL) {
                point->unk8 = D_801AAA54;
            }
        }
    }
    time = arg0->unkC - 18;
    if (time < 2) {
        for (j = 8; j != 0; j--) {
            spark = func_800B2A84(&D_801AAA5C, func_801A21A0);
            if (spark != NULL) {
                func_801A1268(&D_801AAA9C, &spark->unk10);
                spark->unkC = 0;
                spark->unk10.pad = (rand() & 0x3FF) + 0x400;
                angle = arg0->unk14 + (rand() & 0x3FF) - 0x200;
                speed = (rand() & 0x3F) + 0x40;
                spark->unk18.vx = rsin(angle) * speed >> 12;
                spark->unk18.vz = rcos(angle) * speed >> 12;
                spark->unk18.vy = -(rand() & 0x3F) - 0x20;
            }
        }
    }
    time = arg0->unkC - 33;
    if (time < 20 && !(time & 1)) {
        spark = func_800B2A84(&D_801AAA5C, func_801A227C);
        if (spark != NULL) {
            func_800B3960(arg0->unk10, rand() * arg0->unk10->unk060.mesh->skeleton->count >> 15, 0, &spark->unk10);
            spark->unkC = 0;
            spark->unk10.pad = (rand() & 0x7FF) + 0x800;
            if (time >= 10) {
                spark->unk10.pad = spark->unk10.pad * (30 - time) / 20;
            }
            angle = arg0->unk14 + (rand() & 0x3FF) - 0x200;
            speed = rand() & 0x1F;
            spark->unk18.vx = rsin(angle) * speed >> 12;
            spark->unk18.vz = rcos(angle) * speed >> 12;
            spark->unk18.vy = -(rand() & 0x1F) - 0x10;
        }
    }
    if (arg0->unkC == 57) {
        func_800BFE1C(D_801D34C8->anims[arg0->unkE].parts);
    }
    if (arg0->unkC > 72) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

s32 func_801A3184(func_801A3184_arg0 *arg0) {
    s32 unused[4]; // never used, but the stack frame only matches the original with it
    SVECTOR pos;
    func_801A2CEC_arg0 *task;
    s32 i;
    s32 running;
    s32 trails;
    s32 sparks;
    func_801A2364_ret *point;
    u8 animIndex;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801D34C4 = D_801D34E8->unk4708[0];
    } else {
        arg0->unk10 = 1;
        D_801D34C4 = D_801D34E8->unk4708[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801AAA7C, &D_801D34E8->unk1280, sizeof(D_801D34E8->unk1280), 1);
            func_800B2A00(&D_801AAA6C, D_801D34E8->unk1000, sizeof(D_801D34E8->unk1000[0]), 8);
            func_800B2A00(&D_801AAA5C, D_801D34E8->unk0, sizeof(D_801D34E8->unk0[0]), 128);
            point = D_801D34E8->unk1708;
            // The match needs this loop to count down.
            for (i = D_801AAAA4_UNK1708_COUNT; i != 0; i--) {
                point->unk0.pad = -1;
                point++;
            }
        }
        if (arg0->unkE <= D_801D34C8->anims->unk011) {
            task = func_800B2A84(&D_801AAA7C, func_801A2CEC);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A2CEC_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            animIndex = arg0->unkE;
            task->unkE = animIndex;
            task->unk10 = &D_800EF2D0[D_801D34C8->anims[animIndex].parts->half[0].unk0];
            func_800C6DEC(task->unk10, &task->unk16);
            func_800C6DEC(D_801D34CC, &pos);
            task->unk14 = ratan2(task->unk16.vx - pos.vx, task->unk16.vz - pos.vz);
            effectPoseInit(&D_801A5094, task->unk20, sizeof(task->unk20));
            arg0->unkE++;
            func_801A203C(task->unk10);
        }
        func_800B3B54(D_801D34CC, D_801D34E8->unk14E8, &D_801A3520);
        func_800C2AB0(D_801D34CC, 3);
    }
    if (arg0->unkF != 0) {
        func_801A024C(&D_800F02C8, &D_801AAA34);
        running = func_800B2B68(&D_801AAA7C);
        trails = func_800B2B68(&D_801AAA6C);
        sparks = func_800B2B68(&D_801AAA5C);
        if (arg0->unkF != 0 && running == 0 && trails == 0 && sparks == 0) {
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A3450(EffectAnimSet *arg0) {
    func_801A3184_arg0 *task;

    func_800BB084(&D_801AAAA4);
    D_801D34E8 = &D_801AAAA4;
    D_801D34C8 = arg0;
    D_801D34CC = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801AAA8C, &D_801D34D4, sizeof(D_801D34D4), 1);
    task = func_800B2A84(&D_801AAA8C, func_801A3184);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801A6610);
    return &D_801AAA8C;
}
