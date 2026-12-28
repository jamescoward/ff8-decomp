#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/gte_func_8019A970.h"
#include "effect/gte_func_801A0774.h"
#include "effect/gte_func_801A2144.h"
#include "effect/gte_func_801ABBD8.h"
#include "effect/lib/emit_mode.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"
#include "effect/effect_148.h"

#define D_801B94C0_COUNT 1
#define D_801B94E0_COUNT 100
#define D_801CA390_COUNT 60
#define D_801CA840_COUNT 60
#define D_801CACF0_COUNT 30

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
} D_801B94C0_Node; /* 0x10 */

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
} D_801B94E0_Node; /* 0x24 */

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ s32 *unk4;
    /** 0x08 */ union {
        /** 0x00 */ s32 word;
        /** 0x00 */ CVECTOR cv;
    } unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ RECT unk18;
    /** 0x20 */ s32 unk20;
    /** 0x24 */ s32 *unk24;
    /** 0x28 */ s32 unk28;
    /** 0x2C */ u8 pad2C[0x30 - 0x2C];
    /** 0x30 */ s32 unk30;
    /** 0x34 */ s32 unk34;
    /** 0x38 */ u8 pad38[0x5C - 0x38];
    /** 0x5C */ s32 unk5C;
    /** 0x60 */ s32 unk60;
    /** 0x64 */ s32 unk64;
    /** 0x68 */ s32 unk68;
    /** 0x6C */ s32 unk6C;
    /** 0x70 */ s32 unk70;
    /** 0x74 */ u32 unk74;
    /** 0x78 */ u32 unk78;
} func_801A1E30_arg0;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ EffectPrimUV unk10;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ EffectPrimUV unk18;
    /** 0x1C */ u16 unk1C;
    /** 0x1E */ u16 unk1E;
    /** 0x20 */ EffectPrimUV unk20;
    /** 0x24 */ u32 unk24;
} func_801A0D90_packet;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ EffectPrimUV unk10;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ EffectPrimUV unk18;
    /** 0x1C */ u16 unk1C;
    /** 0x1E */ u16 unk1E;
    /** 0x20 */ EffectPrimUV unk20;
    /** 0x24 */ u16 unk24;
    /** 0x26 */ u16 unk26;
    /** 0x28 */ EffectPrimUV unk28;
    /** 0x2C */ u32 unk2C;
} func_801A11A4_packet;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ EffectPrimUV unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ EffectPrimUV unk1C;
    /** 0x20 */ u32 unk20;
    /** 0x24 */ u16 unk24;
    /** 0x26 */ u16 unk26;
    /** 0x28 */ EffectPrimUV unk28;
    /** 0x2C */ u32 unk2C;
    /** 0x30 */ u16 unk30;
    /** 0x32 */ u16 unk32;
    /** 0x34 */ EffectPrimUV unk34;
    /** 0x38 */ u32 unk38;
} func_801A18E8_packet;

typedef struct {
    /** 0x00 */ func_800BB1B4_arg1 unk0;
    /** 0x2C */ s32 unk2C;
    /** 0x30 */ s32 unk30;
    /** 0x34 */ s32 unk34;
    /** 0x38 */ s32 unk38;
    /** 0x3C */ s32 unk3C;
    /** 0x40 */ s32 unk40;
    /** 0x44 */ s32 unk44;
    /** 0x48 */ u8 pad48[0x4C - 0x48];
    /** 0x4C */ s32 unk4C;
    /** 0x50 */ s32 unk50;
    /** 0x54 */ SVECTOR unk54;
    /** 0x5C */ u8 pad5C[0x74 - 0x5C];
    /** 0x74 */ SVECTOR unk74;
    /** 0x7C */ SVECTOR unk7C;
    /** 0x84 */ MATRIX unk84;
} func_801A0BFC_arg0; /* 0xA4 */

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ u8 pad12[0x14 - 0x12];
} D_801CA390_Entry; /* 0x14 */

extern u8 *D_800F085C; // bc_object10.h declares battle's own func_801A0000, which clashes with the function here
extern BattleSpriteAnim D_801B54C4;
extern BattleSpriteAnim D_801B55A0;
extern BattleSpriteAnim D_801B5768;
extern s32 D_801B5930[];
extern s32 D_801B7920[];
extern s32 D_801B86C8[];
extern u8 D_801B92C8[];
extern MATRIX D_801B9490;
extern EffectAnimSet *D_801B94B0;
extern s32 D_801B94B4;
extern s32 D_801B94B8;
extern D_801B94C0_Node D_801B94C0[D_801B94C0_COUNT];
extern func_800B2A84_List D_801B94D0;
extern D_801B94E0_Node D_801B94E0[D_801B94E0_COUNT];
extern func_800B2A84_List D_801BA2F0;

#define D_801BA300_HALF 0x8000

extern u8 D_801BA300[];
extern void *D_801CA300;
extern SVECTOR D_801CA308;
extern SVECTOR D_801CA310[];
extern MATRIX D_801CA330[];
extern D_801CA390_Entry D_801CA390[D_801CA390_COUNT];
extern D_801CA390_Entry D_801CA840[D_801CA840_COUNT];
extern D_801CA390_Entry D_801CACF0[D_801CACF0_COUNT];
extern u8 D_801A3B84[];
extern u8 D_801A48A4[];

void *func_801A04D0(func_801A0BFC_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
s32 func_801A079C(EffectMesh *arg0, func_801A0BFC_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4);
s32 func_801A28CC(D_801B94E0_Node *arg0);
s32 func_801A2D10(D_801B94E0_Node *arg0);
static s32 func_801A35D4(D_801B94E0_Node *arg0);
static s32 func_801A3B18(D_801B94C0_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801B94C0_Node *root;
    D_801B94E0_Node *task;

    D_801B94B0 = arg0;
    D_801B94B4 = arg0->anims->parts->half[0].unk0;
    D_801B94B8 = arg0->slot;
    func_800B2A00(&D_801B94D0, D_801B94C0, sizeof(D_801B94C0_Node), D_801B94C0_COUNT);
    root = func_800B2A84(&D_801B94D0, func_801A3B18);
    root->unkC = 0;
    func_800B2A00(&D_801BA2F0, D_801B94E0, sizeof(D_801B94E0_Node), D_801B94E0_COUNT);
    task = func_800B2A84(&D_801BA2F0, func_801A35D4);
    task->unkC = 0;
    task->unkE = 0;
    task->unk20 = D_801B94B0->anims->parts->half[0].unk0;
    task->unk22 = D_801B94B0->anims->unk000;
    if (!(D_801B94B0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801A3B84);
        func_800BB084(D_801A48A4);
    }
    return &D_801B94D0;
}

static void *func_801A012C(func_801A0BFC_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectMeshTri *tri = (EffectMeshTri *)arg0->unk0.unk00;
    EffectMeshQuad *quad;
    SVECTOR *verts = (SVECTOR *)arg0->unk0.unk04;
    POLY_FT3 *ft3 = arg3;
    POLY_FT4 *ft4;
    u32 uv1;
    u32 code;
    s32 uv23;
    s32 i;

    for (i = 0; i < arg0->unk0.unk08; i++, tri++) {
        gte_ldv3(&verts[tri->idx0 & EFFECT_MESH_INDEX_MASK], &verts[tri->idx1 & EFFECT_MESH_INDEX_MASK], &verts[tri->idx2 & EFFECT_MESH_INDEX_MASK]);
        gte_rtpt();
        ft3->tag = EFFECT_PRIM_TAG(POLY_FT3);
        uv1 = *(u32 *)&tri->uv1;
        code = (uv1 & (EFFECT_MESH_TPAGE_ABE << 16)) | EFFECT_PRIM_CODE(0x24);
        *(u32 *)&ft3->r0 = arg0->unk0.unk1C.word | code;
        *(u32 *)&ft3->u0 = tri->uv0;
        *(u32 *)&ft3->u1 = uv1 & 0x1FFFFFF;
        gte_stflg(&arg0->unk50);
        if (arg0->unk50 & EFFECT_GTE_OUT_OF_RANGE) {
            continue;
        }
        gte_nclip();
        gte_stopz(&arg0->unk44);
        if (arg0->unk44 <= 0) {
            continue;
        }
        gte_stsxy3(&ft3->x0, &ft3->x1, &ft3->x2);
        gte_avsz3();
        // Read through the word at idx2: the match needs it, or gcc bases the record pointer on uv2.
        *(s32 *)&ft3->u2 = *(s32 *)&tri->idx2 >> 16;
        gte_stotz(&arg0->unk4C);
        addPrim(&arg1[arg0->unk4C >> arg2], ft3);
        ft3++;
    }
    quad = (EffectMeshQuad *)tri;
    ft4 = (POLY_FT4 *)ft3;
    for (i = 0; i < arg0->unk0.unk0A; i++, quad++) {
        gte_ldv3(&verts[quad->idx0 & EFFECT_MESH_INDEX_MASK], &verts[quad->idx1 & EFFECT_MESH_INDEX_MASK], &verts[quad->idx2 & EFFECT_MESH_INDEX_MASK]);
        gte_rtpt();
        ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
        uv1 = *(u32 *)&quad->uv1;
        code = (uv1 & (EFFECT_MESH_TPAGE_ABE << 16)) | EFFECT_PRIM_CODE(0x2C);
        *(u32 *)&ft4->r0 = arg0->unk0.unk1C.word | code;
        *(u32 *)&ft4->u0 = quad->uv0;
        *(u32 *)&ft4->u1 = uv1 & 0x1FFFFFF;
        gte_stflg(&arg0->unk50);
        if (arg0->unk50 & EFFECT_GTE_OUT_OF_RANGE) {
            continue;
        }
        gte_nclip();
        gte_stopz(&arg0->unk44);
        if (arg0->unk44 <= 0) {
            continue;
        }
        gte_stsxy3(&ft4->x0, &ft4->x1, &ft4->x2);
        gte_ldv0(&verts[quad->idx3 & EFFECT_MESH_INDEX_MASK]);
        gte_rtps();
        uv23 = *(s32 *)&quad->uv2;
        *(s32 *)&ft4->u2 = uv23;
        *(s32 *)&ft4->u3 = uv23 >> 16;
        gte_stsxy(&ft4->x3);
        gte_avsz4();
        gte_stotz(&arg0->unk4C);
        addPrim(&arg1[arg0->unk4C >> arg2], ft4);
        ft4++;
    }
    return ft4;
}

void *func_801A04D0(func_801A0BFC_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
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
        gte_stotz(&arg0->unk4C);
        addPrim(&arg1[arg0->unk4C >> arg2], ft3);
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
        gte_stotz(&arg0->unk4C);
        addPrim(&arg1[arg0->unk4C >> arg2], ft4);
        ft4++;
    }
    return ft4;
}

#ifdef NON_MATCHING
s32 func_801A079C(EffectMesh *arg0, func_801A0BFC_arg0 *arg1, u32 *arg2, s32 arg3, s32 arg4) {
    u32 *offsets;
    EffectJoint *joints;
    MATRIX *mtx;
    s32 count;
    s16 *stream;
    SVECTOR *out;
    s32 i;
    s32 j;
    s32 jointCount;
    s32 n;
    s32 dist;
    VECTOR mac;

    gte_func_801A0774(&arg1->unk74);
    joints = arg0->skeleton->joints;
    offsets = arg0->parts;
    count = *offsets++;
    for (i = 0; i < count; i++) {
        stream = (s16 *)((u8 *)arg0->parts + *offsets++);
        if (arg1->unk0.unk20 & (1 << i)) {
            jointCount = *stream++;
            // The buffer func_800BB1B4 fills with screen points holds rotated vertices here.
            out = (SVECTOR *)arg1->unk0.unk04;
            for (j = 0; j < jointCount; j++) {
                mtx = &joints[*stream++].mtx;
                gte_SetRotMatrix(mtx);
                gte_SetTransMatrix(mtx);
                n = *stream++;
                // Counting down is needed for the match.
                while (n > 0) {
                    gte_func_801A2144_ld(stream);
                    stream += 3;
                    gte_rt();
                    n--;
                    gte_func_801A2144_st(out);
                    gte_mvmva(1, 1, 3, 3, 0);
                    arg1->unk54.vx = out->vx - arg1->unk7C.vx;
                    arg1->unk54.vy = out->vy - arg1->unk7C.vy;
                    arg1->unk54.vz = out->vz - arg1->unk7C.vz;
                    dist = arg1->unk54.vx * arg1->unk54.vx + arg1->unk54.vy * arg1->unk54.vy +
                           arg1->unk54.vz * arg1->unk54.vz;
                    if (dist < arg1->unk40) {
                        if (dist < 640000) {
                            dist = 640000;
                        }
                        dist = (dist << 12) / arg1->unk40 * arg1->unk3C >> 9;
                        gte_stlvnl(&mac);
                        // The do/while (0) keeps gcc from moving the store past the division.
                        do {
                            arg1->unk2C = mac.vx << 12;
                        } while (0);
                        arg1->unk38 = (arg1->unk30 - arg1->unk2C) / arg1->unk34 * dist >> 12;
                        if (arg1->unk38 < 0) {
                            arg1->unk38 = -arg1->unk38;
                        }
                        if (arg1->unk38 > 15000) {
                            arg1->unk38 = 15000;
                        }
                        out->vx -= arg1->unk38 * arg1->unk74.vx >> 12;
                        out->vy -= arg1->unk38 * arg1->unk74.vy >> 12;
                        out->vz -= arg1->unk38 * arg1->unk74.vz >> 12;
                        if (out->vy > 0) {
                            out->vy = 0;
                        }
                    }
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
            arg4 = (s32)func_801A012C(arg1, arg2, arg3, (void *)arg4);
        }
    }
    return arg4;
}
#else
INCLUDE_ASM("asm/ovl/effect_148/nonmatchings/effect_148", func_801A079C);
#endif

static void func_801A0BFC(func_801A0BFC_arg0 *arg0, BattleEffectSlot *arg1) {
    struct EffectAttachment *attach = &arg1->unk060;

    if (!(arg1->flags & BATTLE_SLOT_FLAG_UNK20)) {
        D_800FA5F0 = func_800BC060(arg1, D_800FA5E8->unk4064, 0x10, D_800FA5F0);
    }
    CompMatrix(&D_800F02C8, &arg1->mtx, &arg0->unk84);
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
    D_800FA5F0 = func_801A079C(attach->mesh, arg0, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800BC420(attach);
    if (arg1->unk078 != NULL && !(arg1->flags & BATTLE_SLOT_FLAG_UNK200)) {
        attach = arg1->unk078;
        arg0->unk0.unk20 = -1;
        func_800BD1B4(attach, &arg0->unk84);
        D_800FA5F0 = func_800BB1B4(attach->mesh, &arg0->unk0, D_800FA5E8->ot, 4, D_800FA5F0);
        func_800BC420(attach);
    }
}

static func_801A0D90_packet *func_801A0D90(func_801A1E30_arg0 *arg0, u32 *arg1, s32 arg2, func_801A0D90_packet *arg3) {
    EffectEmitTexTri *tri;
    func_801A0D90_packet *prim;
    s32 *cursor;
    s32 *verts;
    s32 width;
    s32 height;
    s32 count;
    s32 i;

    cursor = arg0->unk24;
    verts = arg0->unk4;
    prim = arg3;
    width = arg0->unk18.w;
    height = arg0->unk18.h;
    count = cursor[0];
    arg0->unk24 = cursor + 1;
    // after the count, the list at unk24 holds EffectEmitTexTri records
    tri = (EffectEmitTexTri *)arg0->unk24;
    for (i = 0; i < count; i++, tri++) {
        // The do/while (0) does nothing, but the compiled code only matches the original with it.
        do {
            gte_ldv3(&verts[tri->idx0], &verts[tri->idx1], &verts[(u16)tri->idx2uv2]);
        } while (0);
        gte_rtpt();
        setlen(prim, 9);
        prim->unk8 = tri->colour;
        prim->unk10.word = tri->uv0;
        prim->unk18.word = tri->uv1;
        prim->unk20.word = tri->idx2uv2 >> 16;
        gte_stflg(&arg0->unk34);
        if (!(arg0->unk34 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            if (arg0->unk6C != 0) {
                arg0->unk5C = prim->unk10.byte[0] + arg0->unk6C;
                arg0->unk60 = prim->unk18.byte[0] + arg0->unk6C;
                arg0->unk64 = prim->unk20.byte[0] + arg0->unk6C;
                if (arg0->unk5C >= 256 || arg0->unk60 >= 256 || arg0->unk64 >= 256) {
                    arg0->unk5C -= width;
                    arg0->unk60 -= width;
                    arg0->unk64 -= width;
                } else if (arg0->unk5C < 0 || arg0->unk60 < 0 || arg0->unk64 < 0) {
                    arg0->unk5C += width;
                    arg0->unk60 += width;
                    arg0->unk64 += width;
                }
                prim->unk10.byte[0] = arg0->unk5C;
                prim->unk18.byte[0] = arg0->unk60;
                prim->unk20.byte[0] = arg0->unk64;
            }
            gte_stopz(&arg0->unk28);
            if (arg0->unk28 >= 0 || (arg0->unk20 & EFFECT_EMIT_TWO_SIDED)) {
                gte_stsxy3(&prim->unkC, &prim->unk14, &prim->unk1C);
                gte_avsz3();
                if (arg0->unk70 != 0) {
                    arg0->unk5C = prim->unk10.byte[1] + arg0->unk70;
                    arg0->unk60 = prim->unk18.byte[1] + arg0->unk70;
                    arg0->unk64 = prim->unk20.byte[1] + arg0->unk70;
                    if (arg0->unk5C >= 256 || arg0->unk60 >= 256 || arg0->unk64 >= 256) {
                        arg0->unk5C -= height;
                        arg0->unk60 -= height;
                        arg0->unk64 -= height;
                    } else if (arg0->unk5C < 0 || arg0->unk60 < 0 || arg0->unk64 < 0) {
                        arg0->unk5C += height;
                        arg0->unk60 += height;
                        arg0->unk64 += height;
                    }
                    prim->unk10.byte[1] = arg0->unk5C;
                    prim->unk18.byte[1] = arg0->unk60;
                    prim->unk20.byte[1] = arg0->unk64;
                }
                gte_stotz(&arg0->unk30);
                if (arg0->unk20 & EFFECT_EMIT_DEPTH_CUE) {
                    gte_ldrgb(&prim->unk8);
                    gte_lddp(arg0->unkC);
                    gte_dpcs();
                    gte_strgb(&prim->unk8);
                }
                prim->unk4 = arg0->unk74;
                prim->unk24 = arg0->unk78;
                addPrim(&arg1[arg0->unk30 >> arg2], prim);
                prim++;
            }
        }
    }
    arg0->unk24 = (s32 *)tri;
    return prim;
}

static func_801A0D90_packet *func_801A11A4(func_801A1E30_arg0 *arg0, u32 *arg1, s32 arg2, func_801A0D90_packet *arg3) {
    EffectEmitTexQuad *quad;
    func_801A11A4_packet *prim;
    s32 *cursor;
    s32 *verts;
    u32 uv;
    s32 width;
    s32 height;
    s32 count;
    s32 i;

    cursor = arg0->unk24;
    verts = arg0->unk4;
    prim = (func_801A11A4_packet *)arg3; // the packet buffer holds every kind of packet
    width = arg0->unk18.w;
    height = arg0->unk18.h;
    count = cursor[0];
    arg0->unk24 = cursor + 1;
    // after the count, the list at unk24 holds EffectEmitTexQuad records
    quad = (EffectEmitTexQuad *)arg0->unk24;
    for (i = 0; i < count; i++, quad++) {
        gte_ldv3(&verts[quad->idx0], &verts[quad->idx1], &verts[quad->idx2]);
        gte_rtpt();
        setlen(prim, 11);
        prim->unk8 = quad->colour;
        prim->unk10.word = quad->uv0;
        prim->unk18.word = quad->uv1;
        uv = quad->uv23;
        prim->unk20.word = uv;
        prim->unk28.word = uv >> 16;
        gte_stflg(&arg0->unk34);
        if (!(arg0->unk34 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            if (arg0->unk6C != 0) {
                arg0->unk5C = prim->unk10.byte[0] + arg0->unk6C;
                arg0->unk60 = prim->unk18.byte[0] + arg0->unk6C;
                arg0->unk64 = prim->unk20.byte[0] + arg0->unk6C;
                arg0->unk68 = prim->unk28.byte[0] + arg0->unk6C;
                if (arg0->unk5C >= 256 || arg0->unk60 >= 256 || arg0->unk64 >= 256 || arg0->unk68 >= 256) {
                    arg0->unk5C -= width;
                    arg0->unk60 -= width;
                    arg0->unk64 -= width;
                    arg0->unk68 -= width;
                } else if (arg0->unk5C < 0 || arg0->unk60 < 0 || arg0->unk64 < 0 || arg0->unk68 < 0) {
                    arg0->unk5C += width;
                    arg0->unk60 += width;
                    arg0->unk64 += width;
                    arg0->unk68 += width;
                }
                prim->unk10.byte[0] = arg0->unk5C;
                prim->unk18.byte[0] = arg0->unk60;
                prim->unk20.byte[0] = arg0->unk64;
                prim->unk28.byte[0] = arg0->unk68;
            }
            gte_stopz(&arg0->unk28);
            if (arg0->unk28 >= 0 || (arg0->unk20 & EFFECT_EMIT_TWO_SIDED)) {
                gte_stsxy3(&prim->unkC, &prim->unk14, &prim->unk1C);
                gte_ldv0(&verts[quad->idx3]);
                gte_rtps();
                if (arg0->unk70 != 0) {
                    arg0->unk5C = prim->unk10.byte[1] + arg0->unk70;
                    arg0->unk60 = prim->unk18.byte[1] + arg0->unk70;
                    arg0->unk64 = prim->unk20.byte[1] + arg0->unk70;
                    arg0->unk68 = prim->unk28.byte[1] + arg0->unk70;
                    if (arg0->unk5C >= 256 || arg0->unk60 >= 256 || arg0->unk64 >= 256 || arg0->unk68 >= 256) {
                        arg0->unk5C -= height;
                        arg0->unk60 -= height;
                        arg0->unk64 -= height;
                        arg0->unk68 -= height;
                    } else if (arg0->unk5C < 0 || arg0->unk60 < 0 || arg0->unk64 < 0 || arg0->unk68 < 0) {
                        arg0->unk5C += height;
                        arg0->unk60 += height;
                        arg0->unk64 += height;
                        arg0->unk68 += height;
                    }
                    prim->unk10.byte[1] = arg0->unk5C;
                    prim->unk18.byte[1] = arg0->unk60;
                    prim->unk20.byte[1] = arg0->unk64;
                    prim->unk28.byte[1] = arg0->unk68;
                }
                gte_stsxy(&prim->unk24);
                gte_avsz4();
                gte_stotz(&arg0->unk30);
                if (arg0->unk20 & EFFECT_EMIT_DEPTH_CUE) {
                    gte_ldrgb(&prim->unk8);
                    gte_lddp(arg0->unkC);
                    gte_dpcs();
                    gte_strgb(&prim->unk8);
                }
                prim->unk4 = arg0->unk74;
                prim->unk2C = arg0->unk78;
                addPrim(&arg1[arg0->unk30 >> arg2], prim);
                prim++;
            }
        }
    }
    arg0->unk24 = (s32 *)quad;
    return (func_801A0D90_packet *)prim;
}

static func_801A0D90_packet *func_801A1684(func_801A1E30_arg0 *arg0, u32 *arg1, s32 arg2, func_801A0D90_packet *arg3) {
    EffectEmitGouraudQuad *quad;
    POLY_G4 *prim;
    s32 *cursor;
    s32 *verts;
    s32 count;
    s32 i;

    cursor = arg0->unk24;
    verts = arg0->unk4;
    prim = (POLY_G4 *)arg3; // the packet buffer holds every kind of packet
    count = cursor[0];
    arg0->unk24 = cursor + 1;
    // after the count, the list at unk24 holds EffectEmitGouraudQuad records
    quad = (EffectEmitGouraudQuad *)arg0->unk24;
    for (i = 0; i < count; i++, quad++) {
        gte_ldv3(&verts[quad->idx0], &verts[quad->idx1], &verts[quad->idx2]);
        gte_rtpt();
        setlen(prim, 8);
        *(u32 *)&prim->r0 = quad->colour0;
        gte_stflg(&arg0->unk34);
        if (!(arg0->unk34 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            gte_stopz(&arg0->unk28);
            if (arg0->unk28 >= 0 || (arg0->unk20 & EFFECT_EMIT_G_TWO_SIDED)) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_ldv0(&verts[quad->idx3]);
                gte_rtps();
                gte_stsxy(&prim->x3);
                gte_avsz4();
                gte_stotz(&arg0->unk30);
                if (arg0->unk20 & EFFECT_EMIT_G_DEPTH_CUE) {
                    gte_ldrgb3(&quad->colour1, &quad->colour2, &quad->colour3);
                    gte_lddp(arg0->unkC);
                    gte_dpct();
                    gte_strgb3(&prim->r1, &prim->r2, &prim->r3);
                    gte_ldrgb(&prim->r0);
                    gte_dpcs();
                    gte_strgb(&prim->r0);
                } else {
                    *(u32 *)&prim->r1 = quad->colour1;
                    *(u32 *)&prim->r2 = quad->colour2;
                    *(u32 *)&prim->r3 = quad->colour3;
                }
                addPrim(&arg1[arg0->unk30 >> arg2], prim);
                prim++;
            }
        }
    }
    arg0->unk24 = (s32 *)quad;
    return (func_801A0D90_packet *)prim;
}

static func_801A0D90_packet *func_801A18E8(func_801A1E30_arg0 *arg0, u32 *arg1, s32 arg2, func_801A0D90_packet *arg3) {
    EffectEmitGouraudTexQuad *quad;
    func_801A18E8_packet *prim;
    s32 *cursor;
    s32 *verts;
    u32 uv;
    s32 width;
    s32 height;
    s32 count;
    s32 i;

    cursor = arg0->unk24;
    verts = arg0->unk4;
    prim = (func_801A18E8_packet *)arg3; // the packet buffer holds every kind of packet
    width = arg0->unk18.w;
    height = arg0->unk18.h;
    count = cursor[0];
    arg0->unk24 = cursor + 1;
    // after the count, the list at unk24 holds EffectEmitGouraudTexQuad records
    quad = (EffectEmitGouraudTexQuad *)arg0->unk24;
    for (i = 0; i < count; i++, quad++) {
        gte_ldv3(&verts[quad->idx0], &verts[quad->idx1], &verts[quad->idx2]);
        gte_rtpt();
        setlen(prim, 14);
        prim->unk8 = quad->colour0;
        prim->unk10.word = quad->uv0;
        prim->unk1C.word = quad->uv1;
        uv = quad->uv23;
        prim->unk28.word = uv;
        prim->unk34.word = uv >> 16;
        gte_stflg(&arg0->unk34);
        if (!(arg0->unk34 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            if (arg0->unk6C != 0) {
                arg0->unk5C = prim->unk10.byte[0] + arg0->unk6C;
                arg0->unk60 = prim->unk1C.byte[0] + arg0->unk6C;
                arg0->unk64 = prim->unk28.byte[0] + arg0->unk6C;
                arg0->unk68 = prim->unk34.byte[0] + arg0->unk6C;
                if (arg0->unk5C >= 256 || arg0->unk60 >= 256 || arg0->unk64 >= 256 || arg0->unk68 >= 256) {
                    arg0->unk5C -= width;
                    arg0->unk60 -= width;
                    arg0->unk64 -= width;
                    arg0->unk68 -= width;
                } else if (arg0->unk5C < 0 || arg0->unk60 < 0 || arg0->unk64 < 0 || arg0->unk68 < 0) {
                    arg0->unk5C += width;
                    arg0->unk60 += width;
                    arg0->unk64 += width;
                    arg0->unk68 += width;
                }
                prim->unk10.byte[0] = arg0->unk5C;
                prim->unk1C.byte[0] = arg0->unk60;
                prim->unk28.byte[0] = arg0->unk64;
                prim->unk34.byte[0] = arg0->unk68;
            }
            gte_stopz(&arg0->unk28);
            if (arg0->unk28 >= 0 || (arg0->unk20 & EFFECT_EMIT_G_TWO_SIDED)) {
                gte_stsxy3(&prim->unkC, &prim->unk18, &prim->unk24);
                gte_ldv0(&verts[quad->idx3]);
                gte_rtps();
                if (arg0->unk70 != 0) {
                    arg0->unk5C = prim->unk10.byte[1] + arg0->unk70;
                    arg0->unk60 = prim->unk1C.byte[1] + arg0->unk70;
                    arg0->unk64 = prim->unk28.byte[1] + arg0->unk70;
                    arg0->unk68 = prim->unk34.byte[1] + arg0->unk70;
                    if (arg0->unk5C >= 256 || arg0->unk60 >= 256 || arg0->unk64 >= 256 || arg0->unk68 >= 256) {
                        arg0->unk5C -= height;
                        arg0->unk60 -= height;
                        arg0->unk64 -= height;
                        arg0->unk68 -= height;
                    } else if (arg0->unk5C < 0 || arg0->unk60 < 0 || arg0->unk64 < 0 || arg0->unk68 < 0) {
                        arg0->unk5C += height;
                        arg0->unk60 += height;
                        arg0->unk64 += height;
                        arg0->unk68 += height;
                    }
                    prim->unk10.byte[1] = arg0->unk5C;
                    prim->unk1C.byte[1] = arg0->unk60;
                    prim->unk28.byte[1] = arg0->unk64;
                    prim->unk34.byte[1] = arg0->unk68;
                }
                gte_stsxy(&prim->unk30);
                gte_avsz4();
                gte_stotz(&arg0->unk30);
                if (arg0->unk20 & EFFECT_EMIT_G_DEPTH_CUE) {
                    gte_ldrgb3(&quad->colour1, &quad->colour2, &quad->colour3);
                    gte_lddp(arg0->unkC);
                    gte_dpct();
                    gte_strgb3(&prim->unk14, &prim->unk20, &prim->unk2C);
                    gte_ldrgb(&prim->unk8);
                    gte_dpcs();
                    gte_strgb(&prim->unk8);
                } else {
                    prim->unk14 = quad->colour1;
                    prim->unk20 = quad->colour2;
                    prim->unk2C = quad->colour3;
                }
                prim->unk4 = arg0->unk74;
                prim->unk38 = arg0->unk78;
                addPrim(&arg1[arg0->unk30 >> arg2], prim);
                prim++;
            }
        }
    }
    arg0->unk24 = (s32 *)quad;
    return (func_801A0D90_packet *)prim;
}

static func_801A0D90_packet *func_801A1E30(func_801A1E30_arg0 *arg0, u32 *arg1, s32 arg2, func_801A0D90_packet *arg3) {
    RECT rect;

    arg0->unk4 = arg0->unk0 + 2;
    arg0->unk24 = (s32 *)((u8 *)arg0->unk0 + arg0->unk0[0]); // the first word is an offset in bytes
    rect.x = rect.y = 0;
    rect.w = rect.h = 0;
    arg0->unk74 = _get_tw(&arg0->unk18);
    arg0->unk78 = _get_tw(&rect);
    arg0->unk6C = arg0->unk10 % arg0->unk18.w;
    arg0->unk70 = arg0->unk14 % arg0->unk18.h;
    gte_SetFarColor(arg0->unk8.cv.r, arg0->unk8.cv.g, arg0->unk8.cv.b);
    arg0->unk24 += 2;
    if (*arg0->unk24 != 0) {
        arg3 = func_801A0D90(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801A11A4(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    arg0->unk24++;
    if (*arg0->unk24 != 0) {
        arg3 = func_801A1684(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    arg0->unk24++;
    return func_801A18E8(arg0, arg1, arg2, arg3);
}

static s32 func_801A20AC(D_801B94E0_Node *arg0) {
    MATRIX unused; // never used, but the match needs its room on the stack
    MATRIX mtx;
    VECTOR from;
    VECTOR dir;
    VECTOR axis;
    SVECTOR start;
    SVECTOR pos;
    func_801A0BFC_arg0 *work;

    D_800EF2D0[arg0->unk18].flags |= BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08;
    start = D_801CA308;
    pos = D_801CA310[arg0->unkE];
    pos.vy += 500;
    if (pos.vy > 0) {
        pos.vy = 0;
    }
    from.vx = 0;
    from.vy = 0;
    from.vz = -ONE;
    dir.vx = start.vx - pos.vx;
    dir.vy = 0;
    dir.vz = start.vz - pos.vz;
    VectorNormal(&dir, &dir);
    func_800C6F88(func_800C6EAC(&from, &dir, &axis), &mtx, &axis);
    axis.vx = start.vx - pos.vx;
    axis.vy = start.vy - pos.vy;
    axis.vz = start.vz - pos.vz;
    VectorNormal(&axis, &axis);
    from.vx = axis.vx;
    from.vy = axis.vy;
    from.vz = axis.vz;
    work = func_800B3698(sizeof(func_801A0BFC_arg0));
    work->unk40 = 6250000;
    work->unk7C = D_801CA310[arg0->unkE];
    work->unk74.vx = from.vx;
    work->unk74.vy = from.vy;
    work->unk74.vz = from.vz;
    work->unk74.pad = -((pos.vx * from.vx + pos.vy * from.vy + pos.vz * from.vz) >> 12);
    work->unk30 = pos.vx * work->unk74.vx + pos.vy * work->unk74.vy + pos.vz * work->unk74.vz;
    work->unk34 = -(work->unk74.vy << 12) >> 12;
    if (work->unk34 == 0) {
        work->unk34 = 1;
    }
    if (arg0->unkC < 28) {
        work->unk3C = arg0->unkC * 81;
    } else {
        work->unk3C = 27 * 81;
        work->unk3C -= work->unk3C / 6 * (arg0->unkC - 28);
    }
    if (arg0->unkC < 34) {
        func_801A0BFC(work, &D_800EF2D0[arg0->unk18]);
    }
    func_800B36B8(sizeof(func_801A0BFC_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC < 35) {
        return 0;
    }
    D_800EF2D0[arg0->unk18].flags &= ~(BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08);
    D_800EF2D0[arg0->unk18].flags |= arg0->unk1A;
    return 2;
}

static s32 func_801A24A0(D_801B94E0_Node *arg0) {
    SVECTOR angle; // never used like scale, but the match needs their room on the stack
    MATRIX mtx;
    VECTOR scale;
    func_801A1E30_arg0 *prim;

    D_801B9490.m[0][0] = arg0->unk1C;
    D_801B9490.m[1][1] = arg0->unk1C;
    D_801B9490.m[2][2] = arg0->unk1C;
    D_801B9490.t[0] = 0;
    D_801B9490.t[1] = 0;
    D_801B9490.t[2] = 0;
    CompMatrix(&D_801CA330[arg0->unkE], &D_801B9490, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(func_801A1E30_arg0));
    prim->unk0 = D_801B86C8;
    prim->unk20 = EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    prim->unk10 = 0;
    prim->unk14 = -(arg0->unkC * 12);
    prim->unk18.x = 0;
    prim->unk18.y = 128;
    prim->unk18.w = 128;
    prim->unk18.h = 128;
    prim->unk8.cv.r = prim->unk8.cv.g = prim->unk8.cv.b = 0;
    if (arg0->unkC < 8) {
        prim->unkC = ONE - arg0->unkC * (ONE / 8);
        prim->unk20 |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
    } else if (arg0->unkC >= 65) {
        prim->unkC = (arg0->unkC - 65) * (ONE / 8);
        prim->unk20 |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
    }
    D_801CA300 = func_801A1E30(prim, D_800FA5E8->ot, 2, D_801CA300);
    func_800B36B8(sizeof(func_801A1E30_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unkC++;
    return (arg0->unkC > 72) * 2;
}

static s32 func_801A2648(D_801B94E0_Node *arg0) {
    SVECTOR angle; // never used like scale, but the match needs their room on the stack
    MATRIX mtx;
    VECTOR scale;
    func_801A1E30_arg0 *prim;

    D_801B9490.m[0][0] = arg0->unk1C;
    D_801B9490.m[1][1] = arg0->unk1C;
    D_801B9490.m[2][2] = 0x4000;
    D_801B9490.t[0] = 0;
    D_801B9490.t[1] = 0;
    D_801B9490.t[2] = 0;
    CompMatrix(&D_801CA330[arg0->unkE], &D_801B9490, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(func_801A1E30_arg0));
    prim->unk0 = D_801B5930;
    prim->unk20 = EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    prim->unk10 = arg0->unkC * 24;
    prim->unk14 = 0;
    prim->unk18.x = 0;
    prim->unk18.y = 0;
    prim->unk18.w = 128;
    prim->unk18.h = 128;
    prim->unk8.cv.r = prim->unk8.cv.g = prim->unk8.cv.b = 0;
    if (arg0->unkC < 6) {
        prim->unkC = ONE - arg0->unkC * (ONE / 6);
        prim->unk20 |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
    } else if (arg0->unkC >= 32) {
        prim->unkC = (arg0->unkC - 32) * (ONE / 8);
        prim->unk20 |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
    }
    D_801CA300 = func_801A1E30(prim, D_800FA5E8->ot, 2, D_801CA300);
    D_801B9490.m[2][2] = arg0->unk1C;
    CompMatrix(&D_801CA330[arg0->unkE], &D_801B9490, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim->unk0 = D_801B7920;
    prim->unk10 = 0;
    prim->unk14 = arg0->unkC * 8;
    prim->unk18.x = 64;
    prim->unk18.y = 0;
    prim->unk18.w = 64;
    prim->unk18.h = 128;
    D_801CA300 = func_801A1E30(prim, D_800FA5E8->ot, 2, D_801CA300);
    func_800B36B8(sizeof(func_801A1E30_arg0));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0) {
        arg0->unk1C += arg0->unk1E;
        arg0->unk1E -= arg0->unk1E >> 3;
    }
    arg0->unkC++;
    return (arg0->unkC > 39) * 2;
}

#ifdef NON_MATCHING
s32 func_801A28CC(D_801B94E0_Node *arg0) {
    SVECTOR dir;
    VECTOR point;
    BattleSpritePrim *prim;
    s32 speed;
    s32 step;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801B5768;
    prim->flags = 0;
    gte_SetRotMatrix(&D_801B9490);
    gte_SetLightMatrix(&D_801CA330[arg0->unkE]);
    gte_func_801ABBD8_ldbk(&D_801CA330[arg0->unkE]);
    for (i = 0; i < D_801CA390_COUNT; i++) {
        if (D_801CA390[i].unk0 >= 0) {
            gte_ldv0(&D_801CA390[i].unk4);
            gte_mvmva(1, 1, 0, 1, 0);
            prim->frame = D_801CA390[i].unk0;
            gte_func_8019A970(D_801CA390[i].unk2);
            gte_stlvl(&point);
            gte_SetTransVector(&point);
            D_801CA300 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CA300);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801CA390[i].unk0++;
                if (D_801CA390[i].unk0 < 17) {
                    D_801CA390[i].unk4.vx += D_801CA390[i].unkC;
                    D_801CA390[i].unk4.vy += D_801CA390[i].unkE;
                    D_801CA390[i].unk4.vz += D_801CA390[i].unk10;
                } else {
                    D_801CA390[i].unk0 = -1;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 1 && arg0->unkC < 29) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < D_801CA390_COUNT; j++) {
                if (D_801CA390[j].unk0 < 0) {
                    break;
                }
            }
            if (j >= D_801CA390_COUNT) {
                break;
            }
            D_801CA390[j].unk0 = 0;
            D_801CA390[j].unk2 = rand() % 1024 + 0x400;
            dir.vx = rand() % 4096 - 0x800;
            dir.vy = rand() % 4096 - 0x800;
            dir.vz = rand() % 2048;
            VectorNormalSS(&dir, &dir);
            speed = rand() % 2800 + 4200;
            D_801CA390[j].unk4.vx = dir.vx * speed >> 12;
            D_801CA390[j].unk4.vy = dir.vy * speed >> 12;
            D_801CA390[j].unk4.vz = (dir.vz * speed >> 12) - 500;
            step = -(speed / 17);
            D_801CA390[j].unkC = dir.vx * step >> 12;
            D_801CA390[j].unkE = dir.vy * step >> 12;
            D_801CA390[j].unk10 = dir.vz * step >> 12;
        }
    }
    arg0->unkC++;
    return (arg0->unkC > 59) * 2;
}

#else
INCLUDE_ASM("asm/ovl/effect_148/nonmatchings/effect_148", func_801A28CC);
#endif

#ifdef NON_MATCHING
s32 func_801A2D10(D_801B94E0_Node *arg0) {
    SVECTOR dir;
    VECTOR point;
    BattleSpritePrim *prim;
    s32 speed;
    s32 spread;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801B55A0;
    prim->flags = 0;
    gte_SetRotMatrix(&D_801B9490);
    gte_SetLightMatrix(&D_801CA330[arg0->unkE]);
    gte_func_801ABBD8_ldbk(&D_801CA330[arg0->unkE]);
    for (i = 0; i < D_801CA840_COUNT; i++) {
        if (D_801CA840[i].unk0 >= 0) {
            gte_ldv0(&D_801CA840[i].unk4);
            gte_mvmva(1, 1, 0, 1, 0);
            prim->frame = D_801CA840[i].unk0;
            gte_func_8019A970(D_801CA840[i].unk2);
            gte_stlvl(&point);
            gte_SetTransVector(&point);
            D_801CA300 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CA300);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801CA840[i].unk0++;
                if (D_801CA840[i].unk0 >= 17) {
                    D_801CA840[i].unk0 = 1;
                }
                if (arg0->unkC < 35) {
                    D_801CA840[i].unk4.vx += D_801CA840[i].unkC;
                    D_801CA840[i].unk4.vy += D_801CA840[i].unkE;
                    D_801CA840[i].unk4.vz += D_801CA840[i].unk10;
                } else {
                    if (arg0->unkC == 35) {
                        D_801CA840[i].unkC <<= 4;
                        D_801CA840[i].unkE <<= 4;
                        D_801CA840[i].unk10 <<= 4;
                    }
                    D_801CA840[i].unk4.vx -= D_801CA840[i].unkC;
                    D_801CA840[i].unk4.vy -= D_801CA840[i].unkE;
                    D_801CA840[i].unk4.vz -= D_801CA840[i].unk10;
                    D_801CA840[i].unkC -= D_801CA840[i].unkC >> 3;
                    D_801CA840[i].unkE -= D_801CA840[i].unkE >> 3;
                    D_801CA840[i].unk10 -= D_801CA840[i].unk10 >> 3;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 1 && arg0->unkC < 19) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < D_801CA840_COUNT; j++) {
                if (D_801CA840[j].unk0 < 0) {
                    break;
                }
            }
            if (j >= D_801CA840_COUNT) {
                break;
            }
            D_801CA840[j].unk0 = 0;
            D_801CA840[j].unk2 = rand() % 512 + 0x200;
            dir.vx = rand() % 4096 - 0x800;
            dir.vy = rand() % 4096 - 0x800;
            dir.vz = rand() % 1024 - 0x200;
            VectorNormalSS(&dir, &dir);
            speed = rand() % 500 + 700;
            spread = (arg0->unkC * 2 + i + rand() % 24) * 550 - 3300;
            D_801CA840[j].unk4.vx = dir.vx * speed >> 12;
            D_801CA840[j].unk4.vy = dir.vy * speed >> 12;
            D_801CA840[j].unk4.vz = (dir.vz * speed >> 12) - spread;
            speed = rand() % 40 + 15;
            if (speed & 1) {
                speed = -speed;
            }
            D_801CA840[j].unkC = dir.vx * speed >> 12;
            D_801CA840[j].unkE = dir.vy * speed >> 12;
            D_801CA840[j].unk10 = dir.vz * speed >> 12;
        }
    }
    arg0->unkC++;
    return (arg0->unkC > 59) * 2;
}

#else
INCLUDE_ASM("asm/ovl/effect_148/nonmatchings/effect_148", func_801A2D10);
#endif

static s32 func_801A3288(D_801B94E0_Node *arg0) {
    SVECTOR dir;
    VECTOR unused; // never used, but the match needs its room on the stack
    SVECTOR turn;
    MATRIX mtx;
    VECTOR scale;
    BattleSpritePrim *prim;
    s32 angle;
    s32 radius;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801B54C4;
    prim->flags = 0;
    turn.vx = 0;
    turn.vy = -0x400;
    turn.vz = 0;
    for (i = 0; i < D_801CACF0_COUNT; i++) {
        if (D_801CACF0[i].unk0 >= 0) {
            prim->frame = D_801CACF0[i].unk0;
            turn.vz = D_801CACF0[i].unk4.pad;
            RotMatrixZYX(&turn, &mtx);
            mtx.t[0] = D_801CACF0[i].unk4.vx;
            mtx.t[1] = D_801CACF0[i].unk4.vy;
            mtx.t[2] = D_801CACF0[i].unk4.vz;
            scale.vx = scale.vy = scale.vz = D_801CACF0[i].unk2;
            scale.vz *= 2;
            ScaleMatrix(&mtx, &scale);
            CompMatrix(&D_801CA330[arg0->unkE], &mtx, &mtx);
            SetRotMatrix(&mtx);
            SetTransMatrix(&mtx);
            D_801CA300 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CA300);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801CACF0[i].unk0++;
                if (D_801CACF0[i].unk0 >= 8) {
                    D_801CACF0[i].unk0 = -1;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 12 && arg0->unkC < 31) {
        for (i = 0; i < 1; i++) {
            for (j = 0; j < D_801CACF0_COUNT; j++) {
                if (D_801CACF0[j].unk0 < 0) {
                    break;
                }
            }
            if (j >= D_801CACF0_COUNT) {
                break;
            }
            D_801CACF0[j].unk0 = 0;
            D_801CACF0[j].unk2 = rand() % 4096 + 0x2000;
            angle = rand() % 4096;
            dir.vx = rcos(angle);
            dir.vy = rsin(angle);
            dir.vz = 0;
            radius = rand() % 600 + 1900;
            D_801CACF0[j].unk4.vx = dir.vx * radius >> 12;
            D_801CACF0[j].unk4.vy = dir.vy * radius >> 12;
            radius = (i * 16 + rand() % 32) * 400 + 800;
            D_801CACF0[j].unk4.vz = -radius;
            D_801CACF0[j].unk4.pad = angle;
        }
    }
    arg0->unkC++;
    return (arg0->unkC > 49) * 2;
}

static s32 func_801A35D4(D_801B94E0_Node *arg0) {
    VECTOR scale;
    VECTOR from;
    VECTOR dir;
    VECTOR axis;
    D_801B94E0_Node *node;
    D_801B94E0_Node *next;
    s32 count;
    s32 i;

    from.vx = 0;
    from.vy = 0;
    from.vz = -ONE;
    dir.vx = D_801CA310[arg0->unkE].vx - D_801CA308.vx;
    dir.vy = D_801CA310[arg0->unkE].vy - D_801CA308.vy;
    dir.vz = D_801CA310[arg0->unkE].vz - D_801CA308.vz;
    VectorNormal(&dir, &dir);
    func_800C6F88(func_800C6EAC(&from, &dir, &axis), &D_801CA330[arg0->unkE], &axis);
    D_801CA330[arg0->unkE].t[0] = D_801CA308.vx + (dir.vx * 900 >> 12);
    D_801CA330[arg0->unkE].t[1] = D_801CA308.vy + (dir.vy * 900 >> 12);
    D_801CA330[arg0->unkE].t[2] = D_801CA308.vz + (dir.vz * 900 >> 12);
    scale.vx = scale.vy = scale.vz = 0x600;
    ScaleMatrix(&D_801CA330[arg0->unkE], &scale);
    CompMatrix(&D_800F02C8, &D_801CA330[arg0->unkE], &D_801CA330[arg0->unkE]);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_800C6DEC(&D_800EF2D0[arg0->unk20], &D_801CA310[arg0->unkE]);
        func_800C6DEC(&D_800EF2D0[arg0->unk22], &D_801CA308);
        if (D_801CA310[arg0->unkE].vy > D_801CA308.vy && arg0->unk22 < 3) {
            D_801CA310[arg0->unkE].vy = D_801CA308.vy;
        }
    }
    if (arg0->unkC == 40) {
        node = func_800B2A84(&D_801BA2F0, func_801A20AC);
        node->unkC = 0;
        node->unkE = arg0->unkE;
        node->unk18 = arg0->unk20;
        node->unk1A = D_800EF2D0[arg0->unk20].flags & (BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08);
    }
    if (arg0->unkC == 1) {
        node = func_800B2A84(&D_801BA2F0, func_801A24A0);
        node->unkC = 0;
        node->unkE = arg0->unkE;
        node->unk1C = 0xC00;
        node->unk1E = 0x80;
        node = func_800B2A84(&D_801BA2F0, func_801A28CC);
        node->unkC = 0;
        node->unkE = arg0->unkE;
        for (i = 0; i < D_801CA390_COUNT; i++) {
            D_801CA390[i].unk0 = -1;
        }
        node = func_800B2A84(&D_801BA2F0, func_801A2D10);
        node->unkC = 0;
        node->unkE = arg0->unkE;
        for (i = 0; i < D_801CA840_COUNT; i++) {
            D_801CA840[i].unk0 = -1;
        }
    }
    if (arg0->unkC == 35) {
        node = func_800B2A84(&D_801BA2F0, func_801A2648);
        node->unkC = 0;
        node->unkE = arg0->unkE;
        node->unk1C = 0x300;
        node->unk1E = 0x600;
    }
    if (arg0->unkC == 35) {
        func_800C6D3C(0, 1, 8, 0xFF);
    }
    if (arg0->unkC == 80) {
        func_800BFE1C(D_801B94B0->anims[arg0->unkE].parts);
    }
    if (arg0->unkC == 85) {
        count = arg0->unkE + 1;
        if (count <= D_801B94B0->anims->unk011) {
            next = func_800B2A84(&D_801BA2F0, func_801A35D4);
            next->unkC = 0;
            next->unkE = count;
            next->unk20 = D_801B94B0->anims[count].parts->half[0].unk0;
            next->unk22 = D_801B94B0->anims[count].unk000;
        }
    }
    if (arg0->unkC == 1) {
        func_800C4764(D_801B92C8, 0, 0x80);
    }
    arg0->unkC++;
    return (arg0->unkC > 90) * 2;
}

static s32 func_801A3B18(D_801B94C0_Node *arg0) {
    s32 active;

    D_801CA300 = (arg0->unkC & 1) ? D_801BA300 + D_801BA300_HALF : D_801BA300;
    active = func_800B2B68(&D_801BA2F0);
    arg0->unkC++;
    return (active == 0) * 2;
}
