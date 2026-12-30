/**
 * @file effect_128_1268.c
 * @brief Gastric Juice
 */
#include "common.h"
#include "effect/effect_128_1268.h"
#include "effect/lib/fill.h"
#include "psxsdk/inline_c.h"
#include "effect/lib/pose.h"
#include "effect/gte_func_801A459C.h"
#include "effect/effect_128_024C.h"
#include "battle/bc_object10.h"
#include "psxsdk/libc.h"

extern func_800B2A84_List D_801A8C5C;

typedef struct func_801A2270_ret {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ DVECTOR unk10;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ u8 pad16[0x2];
    /** 0x18 */ DVECTOR unk18;
    /** 0x1C */ u8 pad1C[0x4];
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
    /** 0x24 */ struct func_801A2270_ret *unk24;
} func_801A2270_ret;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ func_801A2270_ret *unk10;
    /** 0x14 */ func_801A2270_ret *unk14;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ MATRIX unk28;
    /** 0x48 */ s16 unk48;
    /** 0x4A */ s16 unk4A;
    /** 0x4C */ s16 unk4C;
    /** 0x4E */ u8 pad4E[0x2];
} func_801A26FC_arg0;

s32 func_801A26FC(func_801A26FC_arg0 *arg0);

static func_801A2270_ret *func_801A2270(SVECTOR *arg0, s32 arg1);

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

void func_801A22EC(func_801A2364_ret *arg0, func_801A2364_ret *arg1, DVECTOR *arg2, DVECTOR *arg3);

extern BattleSpriteAnim D_801A459C;

extern BattleSpriteAnim D_801A46FC;

extern BattleSpriteAnim D_801A48A8;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
} func_801A1FFC_arg0;

typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ s16 *unk4;
    /** 0x08 */ u8 *unk8;
} func_801A1D60_arg0;

void func_801A1D60(func_801A1D60_arg0 *arg0);

typedef struct {
    /** 0x00 */ DVECTOR unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u8 unk6[2];
} func_801A1268_vertex;

typedef struct {
    /** 0x00 */ void *unk0;
    /** 0x04 */ func_801A1268_vertex *unk4;
    /** 0x08 */ func_801A1268_vertex *unk8;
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
    /** 0x30 */ func_801A1268_vertex unk30[4];
    /** 0x50 */ s32 unk50;
    /** 0x54 */ u8 pad54[0x4];
    /** 0x58 */ s32 unk58;
    /** 0x5C */ u8 pad5C[0x4];
    /** 0x60 */ s16 unk60;
    /** 0x62 */ u8 pad62[0x2];
} func_801A1268_arg0;

static void func_801A1B74(func_801A1268_arg0 *arg0);

static void func_801A19F4(func_801A1268_arg0 *arg0);

static void *func_801A1268(func_801A1268_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

static void func_801A1F48(BattleEffectSlot *arg0);

#define D_801A8C8C_UNK16E8_COUNT 256

typedef struct {
    /** 0x0000 */ func_801A1FFC_arg0 unk0[128];
    /** 0x1000 */ func_801A26FC_arg0 unk1000[8];
    /** 0x1280 */ u8 unk1280[0x268];
    /** 0x14E8 */ EffectMesh unk14E8[2];
    /** 0x1508 */ SVECTOR unk1508[60];
    /** 0x16E8 */ func_801A2270_ret unk16E8[D_801A8C8C_UNK16E8_COUNT];
    /** 0x3EE8 */ u8 unk3EE8[0x800];
    /** 0x46E8 */ u8 unk46E8[2][0x10000];
} D_801A8C8C_data;

extern D_801A8C8C_data *D_801D16D0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A30A0_arg0;

extern func_801A30A0_arg0 D_801D16BC;

extern BattleEffectSlot *D_801D16B4;

extern EffectAnimSet *D_801D16B0;

extern D_801A8C8C_data D_801A8C8C;

extern func_800B2A84_List D_801A8C7C;

extern u8 D_801A49A0[];

s32 func_801A30A0(func_801A30A0_arg0 *arg0);

static void *func_801A1268(func_801A1268_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectMeshTri *tri = arg0->unk0;
    EffectMeshQuad *quad;
    POLY_FT3 *ft3 = arg3;
    POLY_FT4 *ft4;
    func_801A1268_vertex *verts = arg0->unk4;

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

static s32 func_801A179C(EffectMesh *arg0, func_801A1268_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4) {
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
                func_801A1B74(arg1);
                gte_SetRotMatrix(&D_800F02C8);
                gte_SetTransMatrix(&D_800F02C8);
                func_801A19F4(arg1);
            }

            arg1->unk10 = (s16 *)(((s32)arg1->unk10 + 3) & ~3);
            arg1->unk14 = *arg1->unk10++;
            arg1->unk16 = *arg1->unk10++;
            arg1->unk18 = *arg1->unk10++;
            arg1->unk1A = *arg1->unk10++;
            arg1->unk1C = *arg1->unk10++;
            arg1->unk1E = *arg1->unk10++;
            arg1->unk0 = arg1->unk10;
            arg4 = (s32)func_801A1268(arg1, arg2, arg3, (void *)arg4);
        }
    }
    return arg4;
}

static void func_801A19F4(func_801A1268_arg0 *arg0) {
    s16 *stream = arg0->unk10;
    func_801A1268_vertex *out = arg0->unk8;
    s32 count = *stream++;
    SVECTOR unused;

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

static void func_801A1B74(func_801A1268_arg0 *arg0) {
    s16 *stream = arg0->unk10;
    SVECTOR *out = (SVECTOR *)arg0->unk8;
    s32 count = *stream++;
    SVECTOR unused;

    while (--count != -1) {
        gte_func_801A459C(stream);
        gte_rt();
        stream += 3;
        gte_stsv(out);
        out++;
    }
}

INCLUDE_ASM("asm/ovl/effect_128/nonmatchings/effect_128_1268", func_801A1BF8);

#ifdef NON_MATCHING
void func_801A1D60(func_801A1D60_arg0 *arg0) {
    s16 *stream = arg0->unk4;
    u8 *out = arg0->unk8;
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
INCLUDE_ASM("asm/ovl/effect_128/nonmatchings/effect_128_1268", func_801A1D60);
#endif

static void func_801A1E38(func_801A1D60_arg0 *arg0, struct EffectAttachment *arg1) {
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
            func_801A1D60(arg0);
        }
    }
}

static void func_801A1F48(BattleEffectSlot *arg0) {
    func_801A1D60_arg0 *work = func_800B3698(sizeof(func_801A1D60_arg0));
    struct EffectAttachment *attach = &arg0->unk060;
    struct EffectAttachment *second;

    work->unk8 = D_801D16D0->unk3EE8;
    func_800BD1B4(attach, &arg0->mtx);
    func_801A1E38(work, attach);
    func_800BC420(attach);
    second = arg0->unk078;
    if (second != NULL) {
        func_800BD1B4(second, &arg0->mtx);
        func_801A1E38(work, second);
        func_800BC420(second);
    }
    func_800B36B8(sizeof(func_801A1D60_arg0));
}

static s32 func_801A1FFC(func_801A1FFC_arg0 *arg0) {
    BattleSpritePrim *prim;
    void *head;

    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801A46FC;
    head = D_801D16AC;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    D_801D16AC = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D16AC);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC++;
    return arg0->unkC >= 16 ? 2 : 0;
}

static s32 func_801A20AC(func_801A1FFC_arg0 *arg0) {
    BattleSpritePrim *prim;
    void *head;

    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801A48A8;
    head = D_801D16AC;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    D_801D16AC = func_800C9E10(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk10.vx += arg0->unk18.vx;
    arg0->unk10.vy += arg0->unk18.vy;
    arg0->unk10.vz += arg0->unk18.vz;
    arg0->unkC++;
    return arg0->unkC >= 9 ? 2 : 0;
}

static s32 func_801A2188(func_801A1FFC_arg0 *arg0) {
    BattleSpritePrim *prim;
    void *head;

    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801A459C;
    head = D_801D16AC;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    D_801D16AC = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D16AC);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk18.vy++;
    arg0->unk10.vx += arg0->unk18.vx;
    arg0->unk10.vy += arg0->unk18.vy;
    arg0->unk10.vz += arg0->unk18.vz;
    arg0->unkC++;
    return arg0->unkC >= 13 ? 2 : 0;
}

static func_801A2270_ret *func_801A2270(SVECTOR *arg0, s32 arg1) {
    func_801A2270_ret *point = D_801D16D0->unk16E8;
    s32 i = D_801A8C8C_UNK16E8_COUNT;

    // The match needs the count to go down, and the goto: with the entry filled inside the loop, the code differs.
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
    point->unk0.pad = arg1;
    point->unk8.pad = 10;
    point->unk20 = 0x800;
    point->unk24 = NULL;
    return point;
}

INCLUDE_ASM("asm/ovl/effect_128/nonmatchings/effect_128_1268", func_801A22EC);

static void func_801A2500(func_801A2364_ret *arg0, s32 arg1) {
    DVECTOR dir;
    func_801A2364_ret *entry;
    func_801A2364_ret *next;
    POLY_GT4 *prim;
    u32 *ot;
    s32 color;
    s32 i;

    entry = arg0;
    func_801A22EC(entry, entry->unk24, NULL, &dir);
    entry = entry->unk24;

    for (i = arg1 - 3; i != -1; i--) {
        func_801A22EC(entry, entry->unk24, &dir, &dir);
        entry = entry->unk24;
    }
    func_801A22EC(entry, NULL, &dir, NULL);

    entry = arg0;
    for (i = arg1 - 2; i != -1; i--) {
        next = entry->unk24;
        if (entry->unk14 > 0 && next->unk14 > 0) {
            prim = D_801D16AC;
            D_801D16AC = prim + 1;

            *(s32 *)&prim->x0 = *(s32 *)&entry->unk10;
            *(s32 *)&prim->x1 = *(s32 *)&entry->unk18;
            *(u32 *)&prim->u0 = (getClut(320, 244) << 16) | (224 << 8) | 72;
            *(u32 *)&prim->u1 = (getTPage(1, 1, 640, 256) << 16) | (224 << 8) | 120;

            *(s16 *)&prim->u2 = (224 << 8) | 72;
            *(s16 *)&prim->u3 = (224 << 8) | 120;
            *(s32 *)&prim->x2 = *(s32 *)&next->unk10;
            *(s32 *)&prim->x3 = *(s32 *)&next->unk18;
            color = entry->unk20 >> 4;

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

INCLUDE_ASM("asm/ovl/effect_128/nonmatchings/effect_128_1268", func_801A26FC);

static func_801A2270_ret *func_801A2A8C(SVECTOR *arg0, SVECTOR *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    VECTOR dir;
    func_801A2270_ret *point;
    func_801A26FC_arg0 *task;
    func_801A2270_ret *result;

    point = func_801A2270(arg0, arg5);
    if (point == NULL) {
        result = NULL;
    } else {
        task = func_800B2A84(&D_801A8C5C, func_801A26FC);
        if (task == NULL) {
            point->unk0.pad = -1;
            result = NULL;
        } else {
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A26FC_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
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

INCLUDE_ASM("asm/ovl/effect_128/nonmatchings/effect_128_1268", func_801A2BF8);

INCLUDE_ASM("asm/ovl/effect_128/nonmatchings/effect_128_1268", func_801A30A0);

func_800B2A84_List *func_801A3354(EffectAnimSet *arg0) {
    func_801A30A0_arg0 *task;

    func_800BB084(&D_801A8C8C);
    D_801D16D0 = &D_801A8C8C;
    D_801D16B0 = arg0;
    D_801D16B4 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A8C7C, &D_801D16BC, sizeof(D_801D16BC), 1);
    task = func_800B2A84(&D_801A8C7C, func_801A30A0);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801A49A0);
    return &D_801A8C7C;
}
