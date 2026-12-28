#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "effect/gte_func_801A2144.h"
#include "effect/lib/emit_common.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"
#include "effect/effect_179.h"

#define D_801C6490_COUNT 1
#define D_801C64B0_COUNT 100
#define D_801D72E0_COUNT 100

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801C6490_Node;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
} D_801C64B0_Node;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801D72E0_Entry;

#define D_801D72E0_UNK0_FLAG_1 0x1

typedef struct {
    /** 0x00 */ func_800BB1B4_arg1 unk0;
    /** 0x2C */ s32 unk2C;
    /** 0x30 */ s32 unk30;
    /** 0x34 */ RECT unk34;
    /** 0x3C */ s32 unk3C;
    /** 0x40 */ u8 pad40[0x44 - 0x40];
    /** 0x44 */ s32 unk44;
    /** 0x48 */ s32 unk48;
    /** 0x4C */ SVECTOR unk4C[4];
    /** 0x6C */ u32 unk6C;
    /** 0x70 */ s32 unk70[4];
    /** 0x80 */ u8 pad80[0x88 - 0x80];
    /** 0x88 */ u32 unk88;
    /** 0x8C */ u32 unk8C;
    /** 0x90 */ MATRIX unk90;
} func_801A0F60_arg0; /* 0xB0 */

// A primitive between two texture window commands, which the GPU gets as one packet.
typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ s32 unk1C;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ u8 pad22[0x24 - 0x22];
    /** 0x24 */ u32 unk24;
} func_801A00F4_tri; /* 0x28 */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ s32 unk1C;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ u8 pad22[0x24 - 0x22];
    /** 0x24 */ s32 unk24;
    /** 0x28 */ s16 unk28;
    /** 0x2A */ u8 pad2A[0x2C - 0x2A];
    /** 0x2C */ u32 unk2C;
} func_801A00F4_quad; /* 0x30 */

typedef union {
    POLY_FT3 ft3;
    POLY_FT4 ft4;
} func_801A00F4_packet;

extern EffectAnimSet *D_801C6480;
extern s32 D_801C6484;
extern s32 D_801C6488;
extern D_801C6490_Node D_801C6490[D_801C6490_COUNT];
extern func_800B2A84_List D_801C64A0;
extern D_801C64B0_Node D_801C64B0[D_801C64B0_COUNT];
extern func_800B2A84_List D_801C72C0;
extern D_801D72E0_Entry D_801D72E0[D_801D72E0_COUNT];
extern CVECTOR D_801C6460[8];
extern BattleSpriteAnim D_801C610C;
extern u8 D_801C6374[];

#define D_801C72D0_HALF 0x8000

extern u8 D_801C72D0[];
extern void *D_801D72D0;
extern u8 D_801A19B4[];
extern u8 D_801A1AEC[];

s32 func_801A1948(D_801C6490_Node *arg0);
s32 func_801A17DC(D_801C64B0_Node *arg0);
s32 func_801A11B4(D_801C64B0_Node *arg0);
s32 func_801A1398(D_801C64B0_Node *arg0);
s32 func_801A0CBC(EffectMesh *arg0, func_801A0F60_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801C6490_Node *task;
    D_801C64B0_Node *node;
    s32 i;

    D_801C6480 = arg0;
    D_801C6484 = arg0->anims->parts->half[0].unk0;
    D_801C6488 = arg0->slot;
    func_800B2A00(&D_801C64A0, D_801C6490, sizeof(D_801C6490_Node), D_801C6490_COUNT);
    task = func_800B2A84(&D_801C64A0, func_801A1948);
    task->unkC = 0;
    func_800B2A00(&D_801C72C0, D_801C64B0, sizeof(D_801C64B0_Node), D_801C64B0_COUNT);
    node = func_800B2A84(&D_801C72C0, func_801A17DC);
    node->unkC = 0;
    for (i = 0; i < D_801D72E0_COUNT; i++) {
        D_801D72E0[i].unk0 = 0;
    }
    func_800C3BE0(D_801A19B4);
    func_800BB084(D_801A1AEC);
    return &D_801C64A0;
}

void *func_801A00F4(func_801A0F60_arg0 *arg0, u32 *arg1, s32 arg2, func_801A00F4_packet *arg3) {
    EffectMeshTri *tri = (EffectMeshTri *)arg0->unk0.unk00;
    EffectMeshQuad *quad;
    SVECTOR *verts = (SVECTOR *)arg0->unk0.unk04;
    func_801A00F4_tri *wrapped3;
    func_801A00F4_quad *wrapped4;
    func_801A00F4_packet *packet = arg3;
    s32 height = arg0->unk34.h;
    s32 depth;
    s32 i;

    for (i = 0; i < arg0->unk0.unk08; i++, tri++) {
        gte_ldv3(&verts[tri->idx0 & EFFECT_MESH_INDEX_MASK], &verts[tri->idx1 & EFFECT_MESH_INDEX_MASK], &verts[tri->idx2 & EFFECT_MESH_INDEX_MASK]);
        gte_rtpt();
        packet->ft3.tag = EFFECT_PRIM_TAG(POLY_FT3);
        *(u32 *)&packet->ft3.r0 = arg0->unk0.unk1C.word | EFFECT_PRIM_CODE(0x24);
        *(u32 *)&packet->ft3.u0 = tri->uv0;
        *(u32 *)&packet->ft3.u1 = *(u32 *)&tri->uv1;
        gte_stflg(&arg0->unk48);
        if (arg0->unk48 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        gte_nclip();
        gte_stopz(&arg0->unk3C);
        if (arg0->unk3C <= 0) {
            continue;
        }
        gte_stsxy3(&packet->ft3.x0, &packet->ft3.x1, &packet->ft3.x2);
        gte_avsz3();
        *(s32 *)&packet->ft3.u2 = (s16)tri->uv2;
        gte_stotz(&arg0->unk44);
        depth = arg0->unk44 >> arg2;
        addPrim(&arg1[depth], packet);
        arg0->unk4C[0] = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk4C[1] = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk4C[2] = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
        arg0->unk70[0] = (arg0->unk4C[0].vy + arg0->unk30) / 3;
        arg0->unk70[1] = (arg0->unk4C[1].vy + arg0->unk30) / 3;
        arg0->unk70[2] = (arg0->unk4C[2].vy + arg0->unk30) / 3;
        arg0->unk4C[0].vz = arg0->unk70[0] & ~0xFF;
        arg0->unk4C[1].vz = arg0->unk70[1] & ~0xFF;
        arg0->unk4C[2].vz = arg0->unk70[2] & ~0xFF;
        if (arg0->unk4C[0].vz != arg0->unk4C[1].vz || arg0->unk4C[0].vz != arg0->unk4C[2].vz) {
            arg0->unk4C[0].pad &= 0xFF;
            arg0->unk4C[0].pad |= ((arg0->unk70[0] - height) & 0xFF) << 8;
            arg0->unk4C[1].pad &= 0xFF;
            arg0->unk4C[1].pad |= ((arg0->unk70[1] - height) & 0xFF) << 8;
            arg0->unk4C[2].pad &= 0xFF;
            arg0->unk4C[2].pad |= ((arg0->unk70[2] - height) & 0xFF) << 8;
        }
        if (depth > 0) {
            depth--;
        }
        wrapped3 = (func_801A00F4_tri *)(&packet->ft3 + 1);
        wrapped3->tag = EFFECT_PRIM_TAG(func_801A00F4_tri);
        wrapped3->unk8 = arg0->unk6C | EFFECT_PRIM_CODE(0x26);
        wrapped3->unk10 = arg0->unk4C[0].pad;
        wrapped3->unk18 = arg0->unk4C[1].pad;
        wrapped3->unk20 = arg0->unk4C[2].pad;
        wrapped3->unkC = *(s32 *)&packet->ft3.x0;
        wrapped3->unk14 = *(s32 *)&packet->ft3.x1;
        wrapped3->unk1C = *(s32 *)&packet->ft3.x2;
        wrapped3->unk12 = getClut(320, 253);
        wrapped3->unk1A = getTPage(1, 1, 640, 256);
        wrapped3->unk4 = arg0->unk88;
        wrapped3->unk24 = arg0->unk8C;
        addPrim(&arg1[depth], wrapped3);
        packet = (func_801A00F4_packet *)(wrapped3 + 1);
    }
    quad = (EffectMeshQuad *)tri;
    for (i = 0; i < arg0->unk0.unk0A; i++, quad++) {
        gte_ldv3(&verts[quad->idx0 & EFFECT_MESH_INDEX_MASK], &verts[quad->idx1 & EFFECT_MESH_INDEX_MASK], &verts[quad->idx2 & EFFECT_MESH_INDEX_MASK]);
        gte_rtpt();
        packet->ft4.tag = EFFECT_PRIM_TAG(POLY_FT4);
        *(u32 *)&packet->ft4.r0 = arg0->unk0.unk1C.word | EFFECT_PRIM_CODE(0x2C);
        *(u32 *)&packet->ft4.u0 = quad->uv0;
        *(u32 *)&packet->ft4.u1 = *(u32 *)&quad->uv1;
        gte_stflg(&arg0->unk48);
        if (arg0->unk48 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        gte_nclip();
        gte_stopz(&arg0->unk3C);
        if (arg0->unk3C <= 0) {
            continue;
        }
        gte_stsxy3(&packet->ft4.x0, &packet->ft4.x1, &packet->ft4.x2);
        gte_ldv0(&verts[quad->idx3 & EFFECT_MESH_INDEX_MASK]);
        gte_rtps();
        depth = *(s32 *)&quad->uv2;
        *(s32 *)&packet->ft4.u2 = depth;
        *(s32 *)&packet->ft4.u3 = depth >> 16;
        gte_stsxy(&packet->ft4.x3);
        gte_avsz4();
        gte_stotz(&arg0->unk44);
        depth = arg0->unk44 >> arg2;
        addPrim(&arg1[depth], packet);
        arg0->unk4C[0] = verts[quad->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk4C[1] = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk4C[2] = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
        arg0->unk4C[3] = verts[quad->idx3 & EFFECT_MESH_INDEX_MASK];
        arg0->unk70[0] = (arg0->unk4C[0].vy + arg0->unk30) / 3;
        arg0->unk70[1] = (arg0->unk4C[1].vy + arg0->unk30) / 3;
        arg0->unk70[2] = (arg0->unk4C[2].vy + arg0->unk30) / 3;
        arg0->unk70[3] = (arg0->unk4C[3].vy + arg0->unk30) / 3;
        arg0->unk4C[0].vz = arg0->unk70[0] & ~0xFF;
        arg0->unk4C[1].vz = arg0->unk70[1] & ~0xFF;
        arg0->unk4C[2].vz = arg0->unk70[2] & ~0xFF;
        arg0->unk4C[3].vz = arg0->unk70[3] & ~0xFF;
        if (arg0->unk4C[0].vz != arg0->unk4C[1].vz || arg0->unk4C[0].vz != arg0->unk4C[2].vz || arg0->unk4C[0].vz != arg0->unk4C[3].vz) {
            arg0->unk4C[0].pad &= 0xFF;
            arg0->unk4C[0].pad |= ((arg0->unk70[0] - height) & 0xFF) << 8;
            arg0->unk4C[1].pad &= 0xFF;
            arg0->unk4C[1].pad |= ((arg0->unk70[1] - height) & 0xFF) << 8;
            arg0->unk4C[2].pad &= 0xFF;
            arg0->unk4C[2].pad |= ((arg0->unk70[2] - height) & 0xFF) << 8;
            arg0->unk4C[3].pad &= 0xFF;
            arg0->unk4C[3].pad |= ((arg0->unk70[3] - height) & 0xFF) << 8;
        }
        if (depth > 0) {
            depth--;
        }
        wrapped4 = (func_801A00F4_quad *)(&packet->ft4 + 1);
        wrapped4->tag = EFFECT_PRIM_TAG(func_801A00F4_quad);
        wrapped4->unk8 = arg0->unk6C | EFFECT_PRIM_CODE(0x2E);
        wrapped4->unk10 = arg0->unk4C[0].pad;
        wrapped4->unk18 = arg0->unk4C[1].pad;
        wrapped4->unk20 = arg0->unk4C[2].pad;
        wrapped4->unk28 = arg0->unk4C[3].pad;
        wrapped4->unkC = *(s32 *)&packet->ft4.x0;
        wrapped4->unk14 = *(s32 *)&packet->ft4.x1;
        wrapped4->unk1C = *(s32 *)&packet->ft4.x2;
        wrapped4->unk24 = *(s32 *)&packet->ft4.x3;
        wrapped4->unk12 = getClut(320, 253);
        wrapped4->unk1A = getTPage(1, 1, 640, 256);
        wrapped4->unk4 = arg0->unk88;
        wrapped4->unk2C = arg0->unk8C;
        addPrim(&arg1[depth], wrapped4);
        packet = (func_801A00F4_packet *)(wrapped4 + 1);
    }
    return packet;
}

void *func_801A09F0(func_801A0F60_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectMeshTri *tri = (EffectMeshTri *)arg0->unk0.unk00;
    EffectMeshQuad *quad;
    SVECTOR *verts = (SVECTOR *)arg0->unk0.unk04;
    POLY_FT3 *ft3 = arg3;
    POLY_FT4 *ft4;
    s32 uv23;
    s32 i;

    for (i = 0; i < arg0->unk0.unk08; tri++, i++) {
        gte_ldv3(&verts[tri->idx0 & EFFECT_MESH_INDEX_MASK], &verts[tri->idx1 & EFFECT_MESH_INDEX_MASK], &verts[tri->idx2 & EFFECT_MESH_INDEX_MASK]);
        gte_rtpt();
        ft3->tag = EFFECT_PRIM_TAG(POLY_FT3);
        *(u32 *)&ft3->r0 = EFFECT_PRIM_CODE(0x24) | 0x808080;
        *(u32 *)&ft3->u0 = tri->uv0;
        *(u32 *)&ft3->u1 = *(u32 *)&tri->uv1;
        gte_stsxy3(&ft3->x0, &ft3->x1, &ft3->x2);
        gte_avsz3();
        // Read through the word at idx2: the match needs it, or gcc bases the record pointer on uv2.
        *(s32 *)&ft3->u2 = *(s32 *)&tri->idx2 >> 16;
        gte_stotz(&arg0->unk44);
        addPrim(&arg1[arg0->unk44 >> arg2], ft3);
        ft3++;
    }
    quad = (EffectMeshQuad *)tri;
    ft4 = (POLY_FT4 *)ft3;
    for (i = 0; i < arg0->unk0.unk0A; quad++, i++) {
        gte_ldv3(&verts[quad->idx0 & EFFECT_MESH_INDEX_MASK], &verts[quad->idx1 & EFFECT_MESH_INDEX_MASK], &verts[quad->idx2 & EFFECT_MESH_INDEX_MASK]);
        gte_rtpt();
        ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
        *(u32 *)&ft4->r0 = EFFECT_PRIM_CODE(0x2C) | 0x808080;
        *(u32 *)&ft4->u0 = quad->uv0;
        *(u32 *)&ft4->u1 = *(u32 *)&quad->uv1;
        gte_stsxy3(&ft4->x0, &ft4->x1, &ft4->x2);
        gte_ldv0(&verts[quad->idx3 & EFFECT_MESH_INDEX_MASK]);
        gte_rtps();
        uv23 = *(s32 *)&quad->uv2;
        *(s32 *)&ft4->u2 = uv23;
        *(s32 *)&ft4->u3 = uv23 >> 16;
        gte_stsxy(&ft4->x3);
        gte_avsz4();
        gte_stotz(&arg0->unk44);
        addPrim(&arg1[arg0->unk44 >> arg2], ft4);
        ft4++;
    }
    return ft4;
}

s32 func_801A0CBC(EffectMesh *arg0, func_801A0F60_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4) {
    u32 *offsets;
    EffectJoint *joints;
    MATRIX *mtx;
    s16 *stream;
    SVECTOR *out;
    s32 count;
    s32 jointCount;
    s32 vertCount;
    s32 i;
    s32 j;
    s32 uv;

    joints = arg0->skeleton->joints;
    offsets = arg0->parts;
    count = *offsets++;
    for (i = 0; i < count; i++) {
        stream = (s16 *)((u8 *)arg0->parts + *offsets++);
        if (arg1->unk0.unk20 & (1 << i)) {
            // The buffer func_800BB1B4 fills with screen points holds rotated vertices here.
            out = (SVECTOR *)arg1->unk0.unk04;
            jointCount = *stream++;
            for (j = 0; j < jointCount; j++) {
                mtx = &joints[*stream++].mtx;
                gte_SetRotMatrix(mtx);
                gte_SetTransMatrix(mtx);
                vertCount = *stream++;
                // Counting down is needed for the match.
                while (vertCount > 0) {
                    gte_func_801A2144_ld(stream);
                    stream += 3;
                    gte_rt();
                    vertCount--;
                    gte_func_801A2144_st(out);
                    out->pad = (u8)out->vx;
                    // Read back as unsigned: the match needs it, or gcc reuses the value it just stored.
                    uv = *(u16 *)&out->pad | (((out->vy + arg1->unk30) / 3) & 0xFF) << 8;
                    out->pad = uv;
                    out++;
                }
            }
            // The address is rounded up as an integer; pointers are 32 bits wide here.
            stream = (s16 *)(((u32)stream + 3) & ~3);
            arg1->unk0.unk08 = *stream++;
            arg1->unk0.unk0A = *stream++;
            arg1->unk0.unk0C = *stream++;
            arg1->unk0.unk0E = *stream++;
            stream += 2;
            arg1->unk0.unk00 = stream;
            gte_SetRotMatrix(&D_800F02C8);
            gte_SetTransMatrix(&D_800F02C8);
            // The packet pointer is passed around as a word.
            arg4 = (s32)func_801A00F4(arg1, arg2, arg3, (void *)arg4);
        }
    }
    return arg4;
}

static void func_801A0F60(func_801A0F60_arg0 *arg0, BattleEffectSlot *arg1) {
    struct EffectAttachment *attach;
    RECT window;

    window.x = window.y = 0;
    window.w = window.h = 0;
    arg0->unk88 = _get_tw(&arg0->unk34);
    arg0->unk8C = _get_tw(&window);
    attach = &arg1->unk060;
    if (!(arg1->flags & BATTLE_SLOT_FLAG_UNK20)) {
        D_800FA5F0 = func_800BC060(arg1, D_800FA5E8->unk4064, 0x10, D_800FA5F0);
    }
    CompMatrix(&D_800F02C8, &arg1->mtx, &arg0->unk90);
    func_800BD1B4(attach, &arg1->mtx);
    arg0->unk0.unk18 = 320;
    arg0->unk0.unk14 = 0;
    arg0->unk0.unk16 = 0;
    arg0->unk0.unk1A = 216;
    // D_800F085C is a byte cursor reused here as this pointer type.
    arg0->unk0.unk04 = (func_800BB368_out *)D_800F085C;
    arg0->unk0.unk1C.word = arg1->unk028.word;
    arg0->unk0.unk20 = arg1->unk07C;
    arg0->unk0.unk28 = arg0->unk0.unk29 = arg0->unk0.unk2A = arg1->unk7;
    arg0->unk0.unk10 = D_800FA4FC;
    D_800FA5F0 = func_801A0CBC(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800BC420(attach);
    if (arg1->unk078 != NULL && !(arg1->flags & BATTLE_SLOT_FLAG_UNK200)) {
        attach = arg1->unk078;
        arg0->unk0.unk20 = -1;
        func_800BD1B4(attach, &arg0->unk90);
        D_800FA5F0 = func_800BB1B4(attach->mesh, &arg0->unk0, D_800FA5E8->ot, 4, D_800FA5F0);
        func_800BC420(attach);
    }
}

s32 func_801A11B4(D_801C64B0_Node *arg0) {
    func_801A0F60_arg0 *work;
    s32 fade;

    if (arg0->unkC < 30) {
        if (arg0->unkC < 4) {
            fade = ONE - (arg0->unkC << 10);
        } else if (arg0->unkC < 22) {
            fade = 0;
        } else {
            fade = (arg0->unkC - 22) << 9;
        }
        work = func_800B3698(sizeof(func_801A0F60_arg0));
        gte_SetFarColor(0, 0, 0);
        gte_ldrgb(&D_801C6460[arg0->unkC % 8]);
        gte_lddp(fade);
        gte_dpcs();
        gte_strgb(&work->unk6C);
        work->unk34.x = 0;
        work->unk34.y = 128;
        work->unk34.w = 64;
        work->unk34.h = 128;
        work->unk2C = 0;
        work->unk30 = arg0->unkC * 72;
        D_800EF2D0[D_801C6488].flags |= BATTLE_SLOT_FLAG_UNK04;
        func_801A0F60(work, &D_800EF2D0[D_801C6488]);
        func_800B36B8(sizeof(func_801A0F60_arg0));
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC < 31) {
        return 0;
    }
    D_800EF2D0[D_801C6488].flags &= ~BATTLE_SLOT_FLAG_UNK04;
    D_800EF2D0[D_801C6488].flags |= arg0->unk1A;
    return 2;
}

s32 func_801A1398(D_801C64B0_Node *arg0) {
    BattleSpritePrim *prim;
    s32 active;
    s32 joints;
    s32 joint;
    s32 along;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801C610C;
    prim->flags = BATTLE_SPRITE_FLAG_SCALE;
    prim->scale.vz = ONE;
    for (i = 0; i < D_801D72E0_COUNT; i++) {
        if (D_801D72E0[i].unk0 & D_801D72E0_UNK0_FLAG_1) {
            prim->frame = D_801D72E0[i].unk4;
            prim->scale.vx = D_801D72E0[i].unk10.vx;
            prim->scale.vy = D_801D72E0[i].unk10.vy;
            func_800C96E4(&D_801D72E0[i].unk8, D_801D72E0[i].unk6, -(D_801D72E0[i].unk6 >> 4));
            D_801D72D0 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D72D0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D72E0[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801D72E0[i].unk0 = 0;
                } else {
                    active++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 23) {
        joints = D_800EF2D0[D_801C6488].unk060.mesh->skeleton->count;
        for (i = 0; i < 3; i++) {
            for (j = 0; j < D_801D72E0_COUNT; j++) {
                if (D_801D72E0[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801D72E0_COUNT) {
                break;
            }
            D_801D72E0[j].unk0 = D_801D72E0_UNK0_FLAG_1;
            D_801D72E0[j].unk4 = 0;
            // The match needs the cast, or gcc adds the 0x200 to the random number first.
            D_801D72E0[j].unk6 = rand() % 1696 + (s16)((arg0->unkC << 3) + 0x200);
            joint = rand() % joints;
            along = rand() % 4096;
            func_800B3960(&D_800EF2D0[D_801C6488], joint, along, &D_801D72E0[j].unk8);
            D_801D72E0[j].unk8.vx += rand() % 440 - 220;
            D_801D72E0[j].unk8.vy += rand() % 440 - 220;
            D_801D72E0[j].unk8.vz += rand() % 440 - 220;
            D_801D72E0[j].unk10.vx = (D_801D72E0[j].unk8.vx & 1) ? ONE : -ONE;
            D_801D72E0[j].unk10.vy = (D_801D72E0[j].unk8.vy & 1) ? ONE : -ONE;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

s32 func_801A17DC(D_801C64B0_Node *arg0) {
    D_801C64B0_Node *node;
    SVECTOR pos;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 1) {
        node = func_800B2A84(&D_801C72C0, func_801A11B4);
        node->unkC = 0;
        node->unk1A = D_800EF2D0[D_801C6488].flags & BATTLE_SLOT_FLAG_UNK04;
    }
    if (arg0->unkC == 1) {
        node = func_800B2A84(&D_801C72C0, func_801A1398);
        node->unkC = 0;
    }
    if (arg0->unkC == 35) {
        func_800BFE1C(D_801C6480->anims->parts);
    }
    if (arg0->unkC == 1) {
        func_800C6DEC(&D_800EF2D0[D_801C6488], &pos);
        func_800C4784(D_801C6374, 0, &pos);
    }
    arg0->unkC++;
    return (arg0->unkC > 40) * 2;
}

s32 func_801A1948(D_801C6490_Node *arg0) {
    s32 done;

    D_801D72D0 = (arg0->unkC & 1) ? D_801C72D0 + D_801C72D0_HALF : D_801C72D0;
    done = (func_800B2B68(&D_801C72C0) == 0) * 2;
    arg0->unkC++;
    return done;
}
