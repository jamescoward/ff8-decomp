/**
 * @file effect_278_20E0.c
 * @brief Carbuncle Summon (Ruby Light)
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect.h"
#include "effect/lib/func_801A0020.h"
#include "effect/lib/interpolate.h"
#include "psxsdk/inline_c.h"
#include "battle/bc_object14.h"
#include "effect/lib/rot.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_278_20E0.h"
#include "battle/bc_object1.h"
#include "effect/gte_func_801A459C.h"
#include "effect/lib/fill.h"
#include "effect/lib/emit_common.h"
#include "psxsdk/libc.h"
#include "peripherals/vibration.h"

// psxsdk/libgte.h has no prototype for it.
void ReadGeomOffset(s32 *ofx, s32 *ofy);

typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ s16 *unk4;
    /** 0x08 */ MATRIX *unk8;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} func_801A36BC_arg0;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
} func_801A3078_arg2;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
} func_801A6BA4_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x2];
    /** 0x10 */ BattleEffectSlot *unk10;
    /** 0x14 */ MATRIX unk14;
    /** 0x34 */ MATRIX unk34;
    /** 0x54 */ SVECTOR unk54;
    /** 0x5C */ SVECTOR unk5C;
    /** 0x64 */ s32 unk64[42];
} func_801A4E14_arg0_unk18;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ u8 pad16[0x18 - 0x16];
    /** 0x18 */ func_801A4E14_arg0_unk18 *unk18;
} func_801A4E14_arg0;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801A3184_work;

typedef struct func_801A56A4_node {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ struct func_801A56A4_node *unk4;
    /** 0x08 */ s32 (*unk8)(struct func_801A56A4_node *);
} func_801A56A4_node;

// A list like func_800B2A84_List, with the pool its nodes come from.
typedef struct {
    /** 0x00 */ func_801A56A4_node *unk0;
    /** 0x04 */ func_801A56A4_node *unk4;
    /** 0x08 */ func_801A56A4_node *unk8;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801B8B78_List;

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ CVECTOR unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ RECT unk10;
    /** 0x18 */ RECT unk18;
    /** 0x20 */ s32 *unk20;
    /** 0x24 */ s32 *unk24;
    /** 0x28 */ u8 pad28[0x8];
    /** 0x30 */ s32 unk30;
    /** 0x34 */ s32 unk34;
    /** 0x38 */ SVECTOR unk38;
    /** 0x40 */ SVECTOR unk40;
    /** 0x48 */ SVECTOR unk48;
    /** 0x50 */ SVECTOR unk50;
    /** 0x58 */ u8 pad58[0x4];
    /** 0x5C */ s16 unk5C;
    /** 0x5E */ s16 unk5E;
} func_801A4CD8_arg0;

// How func_801A623C sees an entry of D_800EF738 (BattleTint).
typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ int unk1_0 : 1; // int keeps the test the same as the original's, as in effect_146
    /** 0x02 */ u8 pad2[0x2];
    /** 0x04 */ EffectMesh unk4;
    /** 0x14 */ struct EffectAttachment unk14;
    /** 0x28 */ u8 pad28[0x4];
} func_801A623C_entry;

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
} func_801A388C_packet;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u32 unk18;
} func_801A3F6C_rec;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ EffectPrimUV unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ EffectPrimUV unk18;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
    /** 0x24 */ EffectPrimUV unk24;
} func_801A3F6C_packet;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u32 unk18;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u32 unk20;
} func_801A4590_rec;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ EffectPrimUV unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ EffectPrimUV unk18;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
    /** 0x24 */ EffectPrimUV unk24;
    /** 0x28 */ u32 unk28;
    /** 0x2C */ u16 unk2C;
    /** 0x2E */ u16 unk2E;
    /** 0x30 */ EffectPrimUV unk30;
} func_801A4590_packet;

#define FUNC_801A4CD8_SCREEN_WIDTH 320
#define FUNC_801A4CD8_SCREEN_HEIGHT 216

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ SVECTOR unk8[1];
} func_801A6144_arg0;

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
    /** 0x6 */ s16 unk6;
    /** 0x8 */ s16 unk8;
    /** 0xA */ s16 unkA;
} func_801A6144_arg1;

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ s32 unk4;
    /** 0x8 */ s32 unk8;
} func_801A284C_arg3;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ BattleSprite unk4[1];
} func_801A5498_frame;

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ u8 *unk4;
} D_801B8C44_Struct_Unk8;

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 unk2;
    /** 0x3 */ u8 unk3;
    /** 0x4 */ u8 unk4;
    /** 0x5 */ u8 pad5[0x3];
    /** 0x8 */ D_801B8C44_Struct_Unk8 unk8[8];
} D_801B8C44_Struct;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
} func_801A6CA8_arg0;

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ s16 unkE;
    /** 0x010 */ s32 unk10;
    /** 0x014 */ BattleEffectSlot *unk14[3];
    /** 0x020 */ BattleEffectSlot unk20;
    /** 0x0BC */ EffectMesh unkBC;
    /** 0x0CC */ s32 unkCC[325];
} func_801A6D64_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A78F4_arg0;

typedef struct {
    /** 0x0000 */ s16 unk0;
    /** 0x0002 */ s16 unk2;
    /** 0x0004 */ func_801A4E14_arg0 unk4[256];
    /** 0x1C04 */ func_801A4E14_arg0 unk1C04[24];
    /** 0x1EA4 */ func_801A4E14_arg0 unk1EA4[9];
    /** 0x1FA0 */ func_801A4E14_arg0_unk18 unk1FA0[3];
    /** 0x22C4 */ func_801A6BA4_arg0 unk22C4[8];
    /** 0x23A4 */ func_801A6CA8_arg0 unk23A4[64];
    /** 0x28A4 */ func_801A6D64_arg0 unk28A4[1];
    /** 0x2E84 */ SVECTOR unk2E84[512];
    /** 0x3E84 */ D_801B8C44_Struct unk3E84;
    /** 0x3ECC */ u8 unk3ECC[2][0x10000];
    /** 0x23ECC */ u8 unk23ECC[0];
} D_801B8C40_Struct;

#define FUNC_801A2A58_RAMP_MAX 0x10000000

extern s32 D_801A8004;
extern BattleSpriteAnim D_801ADF0C;
extern BattleSpritePrim *D_801B8B68;
extern D_801B8B78_List D_801B8B78;
extern func_800B2A84_List D_801B8B88;
extern func_800B2A84_List D_801B8B98;
extern func_800B2A84_List D_801B8BA8;
extern func_800B2A84_List D_801B8BB8;
extern func_800B2A84_List D_801B8BC8;
extern func_800B2A84_List D_801B8BD8;
extern void *D_801B8C10;
extern s32 D_801B8C14;
extern s32 D_801B0B7C[];
extern s32 D_801B2D4C[];
extern s32 D_801B367C[];
extern s32 D_801B6D00[];
extern u8 D_801B8540[];
extern u8 D_801B869C[];
extern u8 D_801B87FC[];
extern u8 D_801B88F8[];
extern s32 D_801B8C1C;
extern s32 D_801B8C20;
extern s32 D_801B8C24;
extern u8 D_801B8C28;
extern func_801A6144_arg1 D_801B8C2C;
extern SVECTOR D_801B8C38;
extern func_801A6144_arg0 D_801B1D7C;
extern SVECTOR D_801B29B4[];
extern u8 D_801B8A28[];
extern func_801A3078_arg2 D_801A8008;
extern D_801B8C40_Struct *D_801B8C40;
extern DVECTOR D_801B8C48[];
extern BattleSpriteAnim D_801AE0B8;
extern BattleSpriteAnim D_801AE1E4;
extern BattleSpriteAnim D_801AE370;
extern s32 D_801AE4FC[];
extern SVECTOR D_801AE504[];
extern EffectAnimSet *D_801B8B70;
extern s32 D_801B04F4[];
extern s32 D_801B041C[];

extern s32 D_801B8B6C;

void func_801A32FC(s32 arg0);

extern D_801B8C44_Struct *D_801B8C44;
extern BattleEffectSlot *D_801B8B74;
extern func_800B2A84_List D_801B8BE8;
extern func_801A78F4_arg0 D_801B8BF8;
extern D_801B8C40_Struct D_801BCC48;
extern u8 D_801E6C68[];

s32 func_801A56A4(void);
void func_801A5A28(BattleEffectSlot *arg0);
s32 func_801A6CA8(func_801A6CA8_arg0 *arg0);
void func_801A623C(SVECTOR *arg0, func_801A6144_arg1 *arg1);
s32 func_801A6D64(func_801A6D64_arg0 *arg0);
s32 func_801A78F4(func_801A78F4_arg0 *arg0);
void func_801A36BC(func_801A36BC_arg0 *arg0, struct EffectAttachment *arg1);
void func_801A3798(BattleEffectSlot *arg0, s16 arg1, s16 arg2, SVECTOR *arg3);
void func_801A3404(void);
s32 func_801A663C(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3);
s32 func_801A697C(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3);
void func_801A277C(s32 arg0, s32 *arg1, s16 *arg2);
void func_801A27E4(s32 arg0, s32 *arg1, s32 *arg2);
void *func_801A388C(func_801A4CD8_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
void *func_801A3F6C(func_801A4CD8_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
void *func_801A4590(func_801A4CD8_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
void *func_801A4CD8(func_801A4CD8_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
void func_801A6144(s32 *arg0, func_801A6144_arg1 *arg1);
void func_801A25FC(s32 *arg0, s32 *arg1, s32 arg2);
s32 *func_801A284C(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5);
static s32 func_801A4E14(func_801A4E14_arg0 *arg0);
void *func_801A4FE0(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3);
static s32 func_801A5498(func_801A4E14_arg0 *arg0);
static s32 func_801A57F4(func_801A4E14_arg0 *arg0);
s32 func_801A2A58(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2);
static s32 func_801A5AF8(func_801A4E14_arg0_unk18 *arg0);
void func_801A69B4(s32 arg0);

void func_801A20E0(SVECTOR *arg0, MATRIX *arg1) {
    MATRIX ry;
    MATRIX rx;
    MATRIX rz;
    MATRIX yx;

    effectMatrixSetRotY(arg0->vy, &ry);
    effectMatrixSetRotX(arg0->vx, &rx);
    MulMatrix0(&ry, &rx, &yx);
    effectMatrixSetRotZ(arg0->vz, &rz);
    MulMatrix0(&yx, &rz, arg1);
}

void func_801A2170(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

void func_801A2274(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    func_801A2274_arg2 *req = (func_801A2274_arg2 *)arg2;
    EffectPrimBuild *prim;
    s32 *model;
    EffectVertexAnim *anim;
    SVECTOR *verts;
    MATRIX m;
    SVECTOR pos;
    VECTOR scale;
    MATRIX scaleMtx;

    // The first two scale halves and the four colour bytes are read a word at a time.
    if ((*(s32 *)arg1->scale | arg1->scale[2]) == 0) {
        return;
    }
    if (arg1->depth >= ONE && *(u32 *)&arg1->colour == 0) {
        return;
    }
    prim = func_800B3698(sizeof(EffectPrimBuild));
    model = (s32 *)arg0[0];
    anim = (EffectVertexAnim *)((u8 *)model + model[arg1->mesh + 2]);
    prim->stream = (s32 *)anim;
    if (arg1->frameA == arg1->frameB) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->verts = (u32 *)verts;
    } else if (arg1->weight == 0) {
        if (arg1->frameA == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameA * anim->count];
        }
        prim->verts = (u32 *)verts;
    } else if (arg1->weight == ONE) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->verts = (u32 *)verts;
    } else {
        func_801A2170((EffectVertexAnim *)prim->stream, arg1->frameA, arg1->frameB, arg1->weight, req->unk24);
        prim->verts = (u32 *)req->unk24;
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_40000) {
        func_801A20E0((SVECTOR *)arg1->rot, &m);
    } else {
        effectMatrixSetRotZXY((SVECTOR *)arg1->rot, &m);
    }
    pos.vx = arg1->pos[0];
    pos.vy = arg1->pos[1];
    pos.vz = arg1->pos[2];
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_200) {
        m.t[0] = pos.vx;
        m.t[1] = pos.vy;
        m.t[2] = pos.vz;
    } else {
        // The match needs pos stored a second time.
        pos.vx = pos.vx;
        pos.vy = pos.vy;
        pos.vz = pos.vz;
        gte_SetRotMatrix(&req->unk0);
        gte_ldv0(&pos);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stlvnl(m.t);
        MulMatrix2(&req->unk0, &m);
    }
    m.t[0] += req->unk0.t[0];
    m.t[1] += req->unk0.t[1];
    m.t[2] += req->unk0.t[2];
    if (*(s32 *)arg1->scale != ((ONE << 16) | ONE) || arg1->scale[2] != ONE) {
        if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_100) {
            scaleMtx.m[0][0] = arg1->scale[0];
            scaleMtx.m[1][1] = arg1->scale[1];
            scaleMtx.m[2][2] = arg1->scale[2];
            scaleMtx.m[1][2] = 0;
            scaleMtx.m[0][2] = 0;
            scaleMtx.m[2][1] = 0;
            scaleMtx.m[0][1] = 0;
            scaleMtx.m[2][0] = 0;
            scaleMtx.m[1][0] = 0;
            MulMatrix(&m, &scaleMtx);
        } else {
            scale.vx = arg1->scale[0];
            scale.vy = arg1->scale[1];
            scale.vz = arg1->scale[2];
            ScaleMatrix(&m, &scale);
        }
    }
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->flags = EFFECT_EMIT_VERTS_SET | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    prim->depth = arg1->depth;
    if (prim->depth != 0) {
        prim->flags |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
        *(u32 *)&prim->color = *(u32 *)&arg1->colour;
    }
    prim->unk018 = req->unk20;
    D_801B8C0C = func_801A1C88(prim, D_800FA5E8->ot, 2, D_801B8C0C);
    func_800B36B8(sizeof(EffectPrimBuild));
}

void func_801A25FC(s32 *arg0, s32 *arg1, s32 arg2) {
    s32 *out;
    s32 *model; // the match needs this copy of arg0
    s32 *offset;
    s32 count;
    s32 flags;
    s32 i;

    effectFillWords(arg1, 0, arg2 >> 2);
    out = arg1 + 2;
    arg1[0] = (s32)arg0; // the table keeps addresses as words
    arg0 = (s32 *)((u8 *)arg0 + arg0[1]);
    model = arg0;
    count = model[0];
    offset = model + 2;
    for (i = 0; i < count; i++) {
        flags = ((s32 *)((u8 *)model + *offset))[1];
        offset++;
        if (flags & EFFECT_POSE_ACC0) {
            out += 9;
        } else if (flags & EFFECT_POSE_VEL0) {
            out += 6;
        } else if (flags & EFFECT_POSE_KEY0) {
            out += 3;
        }
        if (flags & EFFECT_POSE_ACC1) {
            out += 9;
        } else if (flags & EFFECT_POSE_VEL1) {
            out += 6;
        } else if (flags & EFFECT_POSE_KEY1) {
            out += 3;
        }
        if (flags & (EFFECT_POSE_SCALE_KEY | EFFECT_POSE_SCALE_VEL | EFFECT_POSE_SCALE_ACC)) {
            out[2] = ONE << 16;
            out[1] = ONE << 16;
            out[0] = ONE << 16;
        }
        if (flags & EFFECT_POSE_SCALE_ACC) {
            out += 9;
        } else if (flags & EFFECT_POSE_SCALE_VEL) {
            out += 6;
        } else if (flags & EFFECT_POSE_SCALE_KEY) {
            out += 3;
        }
        if (flags & EFFECT_POSE_ACC3) {
            out += 6;
        } else if (flags & EFFECT_POSE_VEL3) {
            out += 4;
        } else if (flags & EFFECT_POSE_KEY3) {
            out += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            out += 3;
        }
        if (flags & EFFECT_POSE_ANIM) {
            out += 4;
        }
    }
}

void func_801A277C(s32 arg0, s32 *arg1, s16 *arg2) {
    s32 key = arg1[0];

    while (key < arg0) {
        if (key == -1) {
            return;
        }
        arg1 += 3;
        key = arg1[0];
    }
    if (key == arg0) {
        arg1++;
        *arg2++ = ((s16 *)arg1)[0];
        arg2[0] = ((s16 *)arg1)[1];
        arg2[1] = ((s16 *)arg1)[2];
    }
}

void func_801A27E4(s32 arg0, s32 *arg1, s32 *arg2) {
    s32 key = arg1[0];

    while (key < arg0) {
        if (key == -1) {
            return;
        }
        arg1 += 4;
        key = arg1[0];
    }
    if (key == arg0) {
        arg1++;
        *arg2++ = *arg1++;
        arg2[0] = arg1[0];
        arg2[1] = arg1[1];
    }
}

s32 *func_801A284C(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5) {
    s32 *offset = *arg2;
    func_801A284C_arg3 *first;
    func_801A284C_arg3 *second;
    func_801A284C_arg3 *third;

    // The match needs the jumps between the branches, which share the second sum and the stores.
    if (D_801A8004 != 0) {
        if (arg0 & (EFFECT_POSE_KEY0 | EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
            first = (func_801A284C_arg3 *)arg3;
            goto store;
        }
    } else {
        if (arg0 & EFFECT_POSE_ACC0) {
            second = (func_801A284C_arg3 *)(arg3 + 3);
            third = (func_801A284C_arg3 *)(arg3 + 6);
            second->unk0 += third->unk0;
            second->unk4 += third->unk4;
            second->unk8 += third->unk8;
            goto add;
        }
        if (arg0 & EFFECT_POSE_VEL0) {
            second = (func_801A284C_arg3 *)(arg3 + 3);
        add:
            ((func_801A284C_arg3 *)arg3)->unk0 += second->unk0;
            ((func_801A284C_arg3 *)arg3)->unk4 += second->unk4;
            ((func_801A284C_arg3 *)arg3)->unk8 += second->unk8;
            first = (func_801A284C_arg3 *)arg3;
            goto store;
        }
        if (arg0 & EFFECT_POSE_KEY0) {
            first = (func_801A284C_arg3 *)arg3;
        store:
            arg5[0] = first->unk0 >> 16;
            arg5[1] = first->unk4 >> 16;
            arg5[2] = first->unk8 >> 16;
        }
    }
    if (arg0 & EFFECT_POSE_KEY0) {
        func_801A27E4(arg4, (s32 *)(arg1 + *offset++), arg3);
        arg5[0] = *arg3++ >> 16;
        arg5[1] = *arg3++ >> 16;
        arg5[2] = *arg3++ >> 16;
    } else if (arg0 & (EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_VEL0) {
        func_801A27E4(arg4, (s32 *)(arg1 + *offset++), arg3);
        arg3 += 3;
    } else if (arg0 & EFFECT_POSE_ACC0) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_ACC0) {
        func_801A27E4(arg4, (s32 *)(arg1 + *offset++), arg3);
        arg3 += 3;
    }
    *arg2 = offset;
    return arg3;
}

s32 func_801A2A58(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2) {
    EffectPartPose part;
    s32 *cursor;
    s32 *script;
    s32 *offsets;
    s32 *depthTab;
    u8 *entry;
    s32 *slot;
    u16 *vel;
    u16 *rgb;
    u16 frame;
    u16 *acc;
    s32 count;
    s32 frames;
    u32 flags;
    s32 depthKey;
    s32 i;
    s32 v;
    s32 *animTab;
    s32 animKey;
    s32 value;
    s32 limit;

    // The match needs the jumps between the colour branches and the two key lookups, as in effectPoseWalk.
    script = (s32 *)((u8 *)arg0[0] + ((s32 *)arg0[0])[1]);
    frames = script[1];
    if (arg0[1] >= frames) {
        return 0;
    }
    offsets = script + 2;
    slot = arg0 + 2;
    count = script[0];
    for (i = 0; i < count; i++) {
        effectFillWords((s32 *)&part, 0, sizeof(part) / sizeof(s32));
        entry = (u8 *)script + *offsets++;
        part.index = i;
        part.scale[2] = ONE;
        part.scale[1] = ONE;
        part.scale[0] = ONE;
        cursor = (s32 *)entry;
        part.unk004 = *cursor++;
        part.mesh = (u8)part.unk004;
        flags = *cursor++;
        slot = func_801A284C(flags, entry, &cursor, slot, arg0[1], part.pos);
        slot = func_801A284C(flags >> 3, entry, &cursor, slot, arg0[1], part.rot);
        slot = func_801A284C(flags >> 6, entry, &cursor, slot, arg0[1], part.scale);
        if (D_801A8004 != 0) {
            if (flags & (EFFECT_POSE_KEY3 | EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
                rgb = (u16 *)slot;
                goto emit;
            }
        } else {
            if (flags & EFFECT_POSE_ACC3) {
                vel = (u16 *)slot + 4;
                acc = (u16 *)slot + 8;
                vel[0] += acc[0];
                vel[1] += acc[1];
                vel[2] += acc[2];
                goto ramp;
            }
            if (flags & EFFECT_POSE_VEL3) {
                vel = (u16 *)slot + 4;
            ramp:
                rgb = (u16 *)slot;
                v = rgb[0] + (s16)vel[0];
                if (v < 0) {
                    v = 0;
                } else if (v > 0xFFFF) {
                    v = 0xFFFF;
                }
                rgb[0] = v;
                v = rgb[1] + (s16)vel[1];
                if (v < 0) {
                    v = 0;
                } else if (v > 0xFFFF) {
                    v = 0xFFFF;
                }
                rgb[1] = v;
                v = rgb[2] + (s16)vel[2];
                if (v < 0) {
                    v = 0;
                } else if (v > 0xFFFF) {
                    v = 0xFFFF;
                }
                rgb[2] = v;
                goto emit;
            }
            if (flags & EFFECT_POSE_KEY3) {
                rgb = (u16 *)slot;
            emit:
                part.colour.r = rgb[0] >> 8;
                part.colour.g = rgb[1] >> 8;
                part.colour.b = rgb[2] >> 8;
                part.colour.cd = 0;
            }
        }
        if (flags & EFFECT_POSE_KEY3) {
            func_801A277C(arg0[1], (s32 *)(entry + *cursor++), (s16 *)slot);
            part.colour.r = *(u16 *)slot >> 8;
            slot = (s32 *)((u16 *)slot + 1);
            part.colour.g = *(u16 *)slot >> 8;
            slot = (s32 *)((u16 *)slot + 1);
            part.colour.b = *(u16 *)slot >> 8;
            part.colour.cd = 0;
            slot++;
        } else if (flags & (EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
            slot += 2;
        }
        if (flags & EFFECT_POSE_VEL3) {
            func_801A277C(arg0[1], (s32 *)(entry + *cursor++), (s16 *)slot);
            slot += 2;
        } else if (flags & EFFECT_POSE_ACC3) {
            slot += 2;
        }
        if (flags & EFFECT_POSE_ACC3) {
            func_801A277C(arg0[1], (s32 *)(entry + *cursor++), (s16 *)slot);
            slot += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            if (D_801A8004 == 0) {
                slot[1] += slot[2];
                slot[0] += slot[1];
                if (slot[0] < 0) {
                    slot[0] = 0;
                } else {
                    limit = FUNC_801A2A58_RAMP_MAX;
                    if (slot[0] > limit) {
                        slot[0] = limit;
                    }
                }
            }
            depthTab = (s32 *)(entry + *cursor++);
            depthKey = *depthTab;
            while (depthKey < arg0[1]) {
                if (depthKey == -1) {
                    goto noDepthKey;
                }
                depthTab += 4;
                depthKey = *depthTab;
            }
            if (depthKey == arg0[1]) {
                depthTab++;
                value = *depthTab++;
                *slot++ = value;
                part.depth = value >> 16;
                *slot++ = *depthTab;
                *slot++ = depthTab[1];
            } else {
            noDepthKey:
                value = ((s16 *)slot)[1];
                part.depth = value;
                slot += 3;
            }
        }
        if (flags & EFFECT_POSE_ANIM) {
            if (D_801A8004 == 0) {
                slot[2] += slot[3];
                slot[1] += slot[2];
                if (slot[1] < 0) {
                    slot[1] = 0;
                } else {
                    limit = FUNC_801A2A58_RAMP_MAX;
                    if (slot[1] > limit) {
                        slot[1] = limit;
                    }
                }
            }
            animTab = (s32 *)(entry + *cursor++);
            animKey = *animTab;
            while (animKey < arg0[1]) {
                if (animKey == -1) {
                    goto noAnimKey;
                }
                animTab += 5;
                animKey = *animTab;
            }
            if (animKey == arg0[1]) {
                animTab++;
                frame = *(u16 *)animTab;
                *(u16 *)slot = frame;
                part.frameA = frame;
                slot = (s32 *)((u16 *)slot + 1);
                animTab = (s32 *)((u16 *)animTab + 1);
                frame = *(u16 *)animTab;
                *(u16 *)slot = frame;
                part.frameB = frame;
                slot = (s32 *)((u16 *)slot + 1);
                animTab = (s32 *)((u16 *)animTab + 1);
                value = *animTab++;
                *slot++ = value;
                part.weight = value >> 16;
                *slot++ = *animTab;
                *slot++ = animTab[1];
            } else {
            noAnimKey:
                part.frameA = *(u16 *)slot;
                slot = (s32 *)((u16 *)slot + 1);
                part.frameB = *(u16 *)slot;
                slot = (s32 *)((u16 *)slot + 1);
                value = ((s16 *)slot)[1];
                part.weight = value;
                slot += 3;
            }
        }
        arg1(arg0, &part, arg2);
    }
    if (D_801A8004 == 0) {
        arg0[1]++;
    }
    return frames - arg0[1];
}

void func_801A3078(BattleEffectSlot *arg0, EffectMesh *arg1, func_801A3078_arg2 *arg2) {
    arg0->flags = 2;
    arg0->unk07C = -1;
    arg0->unk08C = NULL;
    arg0->unk078 = NULL;
    arg0->unk060.unk001 = 0;
    arg0->unk060.unk000 = 0;
    arg0->unk060.unk008 = arg1;
    arg0->unk060.mesh = arg1;
    *((u8 *)&arg0->unk060.unk00C + 1) = 0;
    arg0->unk028.word = 0x808080;
    arg1->skeleton = (EffectSkeleton *)((u8 *)arg2 + arg2->unk4);
    arg1->parts = (u32 *)((u8 *)arg2 + arg2->unk8);
    arg1->unk008 = (u8 *)arg2 + arg2->unkC;
    arg1->unk00C.u = (u16 *)((u8 *)arg2 + arg2->unk10);
}

void func_801A30F4(BattleEffectSlot *arg0, s16 arg1) {
    func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg1);
}

void func_801A3124(BattleEffectSlot *arg0) {
    struct EffectAttachment *attach = &arg0->unk060;
    struct EffectAttachment_unk00C *state = &arg0->unk060.unk00C;

    if (func_800BCA3C(attach, state) == 1) {
        func_800BCF6C(attach, state, arg0->unk060.unk00C.unk0.b);
    }
}

s32 func_801A3184(BattleEffectSlot *arg0, func_800BB368_out *arg1, u32 arg2, s32 arg3) {
    struct EffectAttachment *attachment;
    func_801A3184_work *work = func_800B3698(sizeof(func_801A3184_work));

    attachment = &arg0->unk060;
    CompMatrix(&D_800F02C8, &arg0->mtx, &work->unk0);
    func_800BD1B4(attachment, &work->unk0);
    work->unk20.unk04 = arg1;
    work->unk20.unk18 = 320;
    work->unk20.unk14 = 0;
    work->unk20.unk16 = 0;
    work->unk20.unk1A = 216;

    // The match needs the store through a cast; assigning unk1C.word moves it.
    *(s32 *)&work->unk20.unk1C = arg0->unk028.word;
    *(u32 *)&work->unk20.unk28 = 0; // the original clears all four bytes at once
    work->unk20.unk24 = 0;
    work->unk20.unk20 = arg0->unk07C;
    work->unk20.unk10 = arg3;

    arg2 = func_800BB1B4(attachment->mesh, &work->unk20, D_800FA5E8->ot, 4, arg2);
    func_800BC420(attachment);
    func_800B36B8(sizeof(func_801A3184_work));
    return arg2;
}

static void func_801A327C(void) {
    func_800C5338(0x1);
}

void func_801A329C(void) {
    func_800C5338(0);
}

void func_801A32BC(D_801B8C44_Struct *arg0) {
    D_801B8C44 = arg0;
    arg0->unk0 = 0;
    D_801B8C44->unk1 = 0;
    D_801B8C44->unk3 = D_801B8C44->unk4 = 0;
    D_801B8C44->unk2 = 1;
    D_801A8004 = 0;
}

void func_801A32FC(s32 arg0) {
    D_801B8C44_Struct_Unk8 *entry = &D_801B8C44->unk8[D_801B8C44->unk4];

    if (entry->unk0 < 3) {
        func_800BB084(entry->unk4);
        D_801B8C44->unk1 = entry->unk0;
    } else if (entry->unk0 < 5) {
        D_801B8C44->unk2 = 0;
        func_800C49A8(entry->unk4, &D_801B8C44->unk2);
        D_801B8C44->unk1 = entry->unk0 - 3;
    } else {
        D_801B8C44->unk1 = 0;
    }
    D_801B8C44->unk4++;
    D_801B8C44->unk0 = 0;
}

void func_801A33CC(s16 arg0, u8 *arg1, s16 arg2) {
    D_801B8C44_Struct *list = D_801B8C44;
    D_801B8C44_Struct_Unk8 *entry = &list->unk8[list->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_801A3404(void) {
    D_801B8C44_Struct_Unk8 *entry;

    if (D_801B8C44->unk0 != 0) {
        return;
    }
    if (D_801B8C44->unk4 < D_801B8C44->unk3) {
        entry = &D_801B8C44->unk8[D_801B8C44->unk4];
        if (D_801B8C44->unk1 != 0) {
            D_801B8C44->unk1--;
        } else {
            func_8009B5C4(entry->unk2, entry->unk4, 0, func_801A32FC);
            D_801B8C44->unk0 = 1;
        }
    } else if (D_801B8C44->unk1 != 0) {
        D_801B8C44->unk1--;
    }
}

s32 func_801A34B0(void) {
    if (D_801B8C44->unk3 != D_801B8C44->unk4 || D_801B8C44->unk0 != 0 || D_801B8C44->unk2 == 0 || D_801B8C44->unk1 != 0) {
        func_801A3404();
        func_801A327C();
        D_801A8004 = 1;
        return 1;
    }
    func_801A329C();
    D_801A8004 = 0;
    D_801B8C44->unk3 = D_801B8C44->unk4 = 0;
    D_801B8C44->unk2 = 1;
    return 0;
}

s32 func_801A3568(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801B8C44->unk4 && D_801B8C44->unk2 != 0 && D_801B8C44->unk1 == 0) || arg0 + 1 < D_801B8C44->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A3404();
    }
    if (ready != 0) {
        func_801A329C();
    } else {
        func_801A327C();
    }
    D_801A8004 = ready == 0;
    return ready;
}

static s32 func_801A3628(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801B8C44->unk4 && D_801B8C44->unk2 != 0 && D_801B8C44->unk1 == 0) || arg0 + 1 < D_801B8C44->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A3404();
    }
    return ready;
}

void func_801A36BC(func_801A36BC_arg0 *arg0, struct EffectAttachment *arg1) {
    EffectMesh *mesh = arg1->mesh;
    EffectJoint *joints = mesh->skeleton->joints;
    u32 *offset = mesh->parts;
    s32 groupCount;
    s32 vertexCount;

    // the match needs offset moved in its own statement, indexing mesh->parts gives other loads
    offset += arg0->unkC + 1;
    arg0->unk4 = (s16 *)((u8 *)mesh->parts + *offset);
    groupCount = *arg0->unk4++;
    // the match needs the loop to count down and to end on -1
    while (--groupCount != -1) {
        arg0->unk8 = &joints[*arg0->unk4++].mtx;
        vertexCount = *arg0->unk4++;
        // a vertex is three s16
        if (arg0->unkE < vertexCount) {
            arg0->unk4 += arg0->unkE * 3;
            return;
        }
        arg0->unkE -= vertexCount;
        arg0->unk4 += vertexCount * 3;
    }
}

void func_801A3798(BattleEffectSlot *arg0, s16 arg1, s16 arg2, SVECTOR *arg3) {
    struct EffectAttachment *attachment;
    func_801A36BC_arg0 *work = func_800B3698(sizeof(func_801A36BC_arg0));

    attachment = &arg0->unk060;
    work->unkC = arg1;
    work->unkE = arg2;
    func_800BD1B4(attachment, &arg0->mtx);
    func_801A36BC(work, attachment);
    SetRotMatrix(work->unk8);
    SetTransMatrix(work->unk8);
    gte_func_801A459C(work->unk4);
    gte_rt();
    gte_stsv(arg3);
    func_800BC420(attachment);
    func_800B36B8(sizeof(func_801A36BC_arg0));
}

void *func_801A388C(func_801A4CD8_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitTexQuad *rec;
    func_801A388C_packet *p;
    func_801A388C_packet *poly;
    DR_TWIN *window;
    u32 *ot;
    s32 count;
    s32 i;
    s32 clip;
    u32 uv;
    s32 u0;
    s32 u1;
    s32 u2;
    s32 u3;
    s32 v0;
    s32 v1;
    s32 v2;
    s32 v3;
    s32 *verts;
    s32 *data;

    data = arg0->unk24;
    count = *data;
    verts = arg0->unk20;
    arg0->unk24 = data + 1;
    rec = (EffectEmitTexQuad *)(data + 1);
    p = arg3;
    for (i = 0; i < count; i++, rec++) {
        arg0->unk38 = *(SVECTOR *)&verts[rec->idx0];
        if (arg0->unk38.vz < arg0->unk5C || arg0->unk38.vz > arg0->unk5E) {
            continue;
        }
        arg0->unk40 = *(SVECTOR *)&verts[rec->idx1];
        if (arg0->unk40.vz < arg0->unk5C || arg0->unk40.vz > arg0->unk5E) {
            continue;
        }
        arg0->unk48 = *(SVECTOR *)&verts[rec->idx2];
        if (arg0->unk48.vz < arg0->unk5C || arg0->unk48.vz > arg0->unk5E) {
            continue;
        }
        arg0->unk50 = *(SVECTOR *)&verts[rec->idx3];
        if (arg0->unk50.vz < arg0->unk5C || arg0->unk50.vz > arg0->unk5E) {
            continue;
        }
        gte_ldv3(&arg0->unk38, &arg0->unk40, &arg0->unk48);
        gte_rtpt();
        setlen(p, 9);
        p->unk4 = rec->colour;
        p->unkC.word = rec->uv0;
        p->unk14.word = rec->uv1;
        uv = rec->uv23;
        p->unk1C.word = uv;
        p->unk24.word = uv >> 16;
        gte_stflg(&arg0->unk34);
        if (arg0->unk34 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        clip = 0;
        gte_stsxy3(&p->unk8, &p->unk10, &p->unk18);
        gte_ldv0(&arg0->unk50);
        gte_rtps();
        if (p->unk8 > FUNC_801A4CD8_SCREEN_WIDTH) {
            clip = EFFECT_CLIP_X0;
        }
        if (p->unk10 > FUNC_801A4CD8_SCREEN_WIDTH) {
            clip |= EFFECT_CLIP_X1;
        }
        if (p->unk18 > FUNC_801A4CD8_SCREEN_WIDTH) {
            clip |= EFFECT_CLIP_X2;
        }
        if (p->unkA > FUNC_801A4CD8_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y0;
        }
        if (p->unk12 > FUNC_801A4CD8_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y1;
        }
        if (p->unk1A > FUNC_801A4CD8_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y2;
        }
        gte_stsxy(&p->unk20);
        gte_avsz4();
        if (p->unk20 > FUNC_801A4CD8_SCREEN_WIDTH) {
            clip |= EFFECT_CLIP_X3;
        }
        if (p->unk22 > FUNC_801A4CD8_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y3;
        }
        if ((clip & EFFECT_CLIP_QUAD_X) == EFFECT_CLIP_QUAD_X ||
            (clip & EFFECT_CLIP_QUAD_Y) == EFFECT_CLIP_QUAD_Y) {
            continue;
        }
        gte_stotz(&arg0->unk30);
        if (arg0->unk8 != 0) {
            gte_ldfcb(arg0->unk4.r, arg0->unk4.g, arg0->unk4.b);
            gte_ldrgb(&p->unk4);
            gte_lddp(arg0->unk8);
            gte_dpcs();
            gte_strgb(&p->unk4);
        }
        u0 = p->unkC.byte[0] + arg0->unkC;
        u1 = p->unk14.byte[0] + arg0->unkC;
        u2 = p->unk1C.byte[0] + arg0->unkC;
        u3 = p->unk24.byte[0] + arg0->unkC;
        if ((u0 | u1 | u2 | u3) >= 256) {
            p->unkC.byte[0] = u0 - arg0->unk18.w;
            p->unk14.byte[0] = u1 - arg0->unk18.w;
            p->unk1C.byte[0] = u2 - arg0->unk18.w;
            p->unk24.byte[0] = u3 - arg0->unk18.w;
        } else {
            p->unkC.byte[0] = u0;
            p->unk14.byte[0] = u1;
            p->unk1C.byte[0] = u2;
            p->unk24.byte[0] = u3;
        }
        v0 = p->unkC.byte[1] + arg0->unkE;
        v1 = p->unk14.byte[1] + arg0->unkE;
        v2 = p->unk1C.byte[1] + arg0->unkE;
        v3 = p->unk24.byte[1] + arg0->unkE;
        if ((v0 | v1 | v2 | v3) >= 256) {
            p->unkC.byte[1] = v0 - arg0->unk18.h;
            p->unk14.byte[1] = v1 - arg0->unk18.h;
            p->unk1C.byte[1] = v2 - arg0->unk18.h;
            p->unk24.byte[1] = v3 - arg0->unk18.h;
        } else {
            p->unkC.byte[1] = v0;
            p->unk14.byte[1] = v1;
            p->unk1C.byte[1] = v2;
            p->unk24.byte[1] = v3;
        }
        poly = p;
        p++;
        window = (DR_TWIN *)p;
        p = (func_801A388C_packet *)(window + 1);
        ot = &arg1[arg0->unk30 >> arg2];
        setTexWindow(window, &arg0->unk10);
        addPrim(ot, window);
        addPrim(ot, poly);
        window = (DR_TWIN *)p;
        p = (func_801A388C_packet *)(window + 1);
        setTexWindow(window, &arg0->unk18);
        addPrim(ot, window);
    }
    arg0->unk24 = (s32 *)rec;
    return p;
}

void *func_801A3F6C(func_801A4CD8_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_801A3F6C_rec *rec;
    func_801A3F6C_packet *p;
    func_801A3F6C_packet *poly;
    DR_TWIN *window;
    u32 *ot;
    s32 count;
    s32 i;
    s32 clip;
    s32 u0;
    s32 u1;
    s32 u2;
    s32 v0;
    s32 v1;
    s32 v2;
    s32 *verts;
    SVECTOR *vert;
    s32 *data;

    data = arg0->unk24;
    count = *data;
    verts = arg0->unk20;
    arg0->unk24 = data + 1;
    rec = (func_801A3F6C_rec *)(data + 1);
    p = arg3;
    for (i = 0; i < count; i++, rec++) {
        // The match needs the loop of one pass, or gcc gives verts and i each other's registers, and the
        // offset added first, as a word. Pointers are 32 bits wide here.
        do {
            vert = (SVECTOR *)(rec->unk4 * 4 + (u32)verts);
        } while (0);
        arg0->unk38 = *vert;
        if (arg0->unk38.vz < arg0->unk5C || arg0->unk38.vz > arg0->unk5E) {
            continue;
        }
        arg0->unk40 = *(SVECTOR *)&verts[rec->unk6];
        if (arg0->unk40.vz < arg0->unk5C || arg0->unk40.vz > arg0->unk5E) {
            continue;
        }
        arg0->unk48 = *(SVECTOR *)&verts[rec->unk8];
        if (arg0->unk48.vz < arg0->unk5C || arg0->unk48.vz > arg0->unk5E) {
            continue;
        }
        gte_ldv3(&arg0->unk38, &arg0->unk40, &arg0->unk48);
        gte_rtpt();
        setlen(p, 9);
        p->unk4 = rec->unk0;
        p->unkC.word = rec->unkC;
        p->unk18.word = rec->unk10;
        p->unk24.word = rec->unkA;
        gte_stflg(&arg0->unk34);
        if (arg0->unk34 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        clip = 0;
        gte_stsxy3(&p->unk8, &p->unk14, &p->unk20);
        gte_avsz3();
        if (p->unk8 > FUNC_801A4CD8_SCREEN_WIDTH) {
            clip = EFFECT_CLIP_X0;
        }
        if (p->unk14 > FUNC_801A4CD8_SCREEN_WIDTH) {
            clip |= EFFECT_CLIP_X1;
        }
        if (p->unk20 > FUNC_801A4CD8_SCREEN_WIDTH) {
            clip |= EFFECT_CLIP_X2;
        }
        if (p->unkA > FUNC_801A4CD8_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y0;
        }
        if (p->unk16 > FUNC_801A4CD8_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y1;
        }
        if (p->unk22 > FUNC_801A4CD8_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y2;
        }
        if ((clip & EFFECT_CLIP_TRI_X) == EFFECT_CLIP_TRI_X ||
            (clip & EFFECT_CLIP_TRI_Y) == EFFECT_CLIP_TRI_Y) {
            continue;
        }
        gte_stotz(&arg0->unk30);
        if (arg0->unk8 != 0) {
            gte_ldfcb(arg0->unk4.r, arg0->unk4.g, arg0->unk4.b);
            gte_ldrgb3(&rec->unk14, &rec->unk18, &p->unk4);
            gte_lddp(arg0->unk8);
            gte_dpct();
            gte_strgb3(&p->unk10, &p->unk1C, &p->unk4);
        } else {
            p->unk10 = rec->unk14;
            p->unk1C = rec->unk18;
        }
        u0 = p->unkC.byte[0] + arg0->unkC;
        u1 = p->unk18.byte[0] + arg0->unkC;
        u2 = p->unk24.byte[0] + arg0->unkC;
        if ((u0 | u1 | u2) >= 256) {
            p->unkC.byte[0] = u0 - arg0->unk18.w;
            p->unk18.byte[0] = u1 - arg0->unk18.w;
            p->unk24.byte[0] = u2 - arg0->unk18.w;
        } else {
            p->unkC.byte[0] = u0;
            p->unk18.byte[0] = u1;
            p->unk24.byte[0] = u2;
        }
        v0 = p->unkC.byte[1] + arg0->unkE;
        v1 = p->unk18.byte[1] + arg0->unkE;
        v2 = p->unk24.byte[1] + arg0->unkE;
        if ((v0 | v1 | v2) >= 256) {
            p->unkC.byte[1] = v0 - arg0->unk18.h;
            p->unk18.byte[1] = v1 - arg0->unk18.h;
            p->unk24.byte[1] = v2 - arg0->unk18.h;
        } else {
            p->unkC.byte[1] = v0;
            p->unk18.byte[1] = v1;
            p->unk24.byte[1] = v2;
        }
        poly = p;
        p++;
        window = (DR_TWIN *)p;
        p = (func_801A3F6C_packet *)(window + 1);
        ot = &arg1[arg0->unk30 >> arg2];
        setTexWindow(window, &arg0->unk10);
        addPrim(ot, window);
        addPrim(ot, poly);
        window = (DR_TWIN *)p;
        p = (func_801A3F6C_packet *)(window + 1);
        setTexWindow(window, &arg0->unk18);
        addPrim(ot, window);
    }
    arg0->unk24 = (s32 *)rec;
    return p;
}

void *func_801A4590(func_801A4CD8_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_801A4590_rec *rec;
    func_801A4590_packet *p;
    func_801A4590_packet *poly;
    DR_TWIN *window;
    u32 *ot;
    s32 count;
    s32 i;
    s32 clip;
    u32 uv;
    s32 u0;
    s32 u1;
    s32 u2;
    s32 u3;
    s32 v0;
    s32 v1;
    s32 v2;
    s32 v3;
    s32 *verts;
    s32 *data;

    data = arg0->unk24;
    count = *data;
    verts = arg0->unk20;
    arg0->unk24 = data + 1;
    rec = (func_801A4590_rec *)(data + 1);
    p = arg3;
    for (i = 0; i < count; i++, rec++) {
        arg0->unk38 = *(SVECTOR *)&verts[rec->unk4];
        if (arg0->unk38.vz < arg0->unk5C || arg0->unk38.vz > arg0->unk5E) {
            continue;
        }
        arg0->unk40 = *(SVECTOR *)&verts[rec->unk6];
        if (arg0->unk40.vz < arg0->unk5C || arg0->unk40.vz > arg0->unk5E) {
            continue;
        }
        arg0->unk48 = *(SVECTOR *)&verts[rec->unk8];
        if (arg0->unk48.vz < arg0->unk5C || arg0->unk48.vz > arg0->unk5E) {
            continue;
        }
        arg0->unk50 = *(SVECTOR *)&verts[rec->unkA];
        if (arg0->unk50.vz < arg0->unk5C || arg0->unk50.vz > arg0->unk5E) {
            continue;
        }
        gte_ldv3(&arg0->unk38, &arg0->unk40, &arg0->unk48);
        gte_rtpt();
        setlen(p, 12);
        p->unk4 = rec->unk0;
        p->unkC.word = rec->unkC;
        p->unk18.word = rec->unk10;
        uv = rec->unk14;
        p->unk24.word = uv;
        p->unk30.word = uv >> 16;
        gte_stflg(&arg0->unk34);
        if (arg0->unk34 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        clip = 0;
        gte_stsxy3(&p->unk8, &p->unk14, &p->unk20);
        gte_ldv0(&arg0->unk50);
        gte_rtps();
        if (p->unk8 > FUNC_801A4CD8_SCREEN_WIDTH) {
            clip = EFFECT_CLIP_X0;
        }
        if (p->unk14 > FUNC_801A4CD8_SCREEN_WIDTH) {
            clip |= EFFECT_CLIP_X1;
        }
        if (p->unk20 > FUNC_801A4CD8_SCREEN_WIDTH) {
            clip |= EFFECT_CLIP_X2;
        }
        if (p->unkA > FUNC_801A4CD8_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y0;
        }
        if (p->unk16 > FUNC_801A4CD8_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y1;
        }
        if (p->unk22 > FUNC_801A4CD8_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y2;
        }
        gte_stsxy(&p->unk2C);
        gte_avsz4();
        if (p->unk2C > FUNC_801A4CD8_SCREEN_WIDTH) {
            clip |= EFFECT_CLIP_X3;
        }
        if (p->unk2E > FUNC_801A4CD8_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y3;
        }
        if ((clip & EFFECT_CLIP_QUAD_X) == EFFECT_CLIP_QUAD_X ||
            (clip & EFFECT_CLIP_QUAD_Y) == EFFECT_CLIP_QUAD_Y) {
            continue;
        }
        gte_stotz(&arg0->unk30);
        if (arg0->unk8 != 0) {
            gte_ldfcb(arg0->unk4.r, arg0->unk4.g, arg0->unk4.b);
            gte_ldrgb3(&rec->unk18, &rec->unk1C, &rec->unk20);
            gte_lddp(arg0->unk8);
            gte_dpct();
            gte_strgb3(&p->unk10, &p->unk1C, &p->unk28);
            gte_ldrgb(&p->unk4);
            gte_dpcs();
            gte_strgb(&p->unk4);
        } else {
            p->unk10 = rec->unk18;
            p->unk1C = rec->unk1C;
            p->unk28 = rec->unk20;
        }
        u0 = p->unkC.byte[0] + arg0->unkC;
        u1 = p->unk18.byte[0] + arg0->unkC;
        u2 = p->unk24.byte[0] + arg0->unkC;
        u3 = p->unk30.byte[0] + arg0->unkC;
        if ((u0 | u1 | u2 | u3) >= 256) {
            p->unkC.byte[0] = u0 - arg0->unk18.w;
            p->unk18.byte[0] = u1 - arg0->unk18.w;
            p->unk24.byte[0] = u2 - arg0->unk18.w;
            p->unk30.byte[0] = u3 - arg0->unk18.w;
        } else {
            p->unkC.byte[0] = u0;
            p->unk18.byte[0] = u1;
            p->unk24.byte[0] = u2;
            p->unk30.byte[0] = u3;
        }
        v0 = p->unkC.byte[1] + arg0->unkE;
        v1 = p->unk18.byte[1] + arg0->unkE;
        v2 = p->unk24.byte[1] + arg0->unkE;
        v3 = p->unk30.byte[1] + arg0->unkE;
        if ((v0 | v1 | v2 | v3) >= 256) {
            p->unkC.byte[1] = v0 - arg0->unk18.h;
            p->unk18.byte[1] = v1 - arg0->unk18.h;
            p->unk24.byte[1] = v2 - arg0->unk18.h;
            p->unk30.byte[1] = v3 - arg0->unk18.h;
        } else {
            p->unkC.byte[1] = v0;
            p->unk18.byte[1] = v1;
            p->unk24.byte[1] = v2;
            p->unk30.byte[1] = v3;
        }
        poly = p;
        p++;
        window = (DR_TWIN *)p;
        p = (func_801A4590_packet *)(window + 1);
        ot = &arg1[arg0->unk30 >> arg2];
        setTexWindow(window, &arg0->unk10);
        addPrim(ot, window);
        addPrim(ot, poly);
        window = (DR_TWIN *)p;
        p = (func_801A4590_packet *)(window + 1);
        setTexWindow(window, &arg0->unk18);
        addPrim(ot, window);
    }
    arg0->unk24 = (s32 *)rec;
    return p;
}

void *func_801A4CD8(func_801A4CD8_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    s32 *words = arg0->unk0; // the match needs this second pointer into the file
    s32 *file = words;

    words += 2;
    arg0->unk20 = words;
    file = (s32 *)((u8 *)file + file[0]);
    arg0->unk24 = file + 3;
    arg3 = func_801A388C(arg0, arg1, arg2, arg3);
    arg0->unk24 += 2;
    arg3 = func_801A3F6C(arg0, arg1, arg2, arg3);
    return func_801A4590(arg0, arg1, arg2, arg3);
}

void func_801A4D74(s16 arg0, MATRIX *arg1, s16 arg2) {
    s32 sine = rsin(arg0) * arg2 >> 12;
    s32 cosine = rcos(arg0) * arg2 >> 12;

    arg1->m[0][0] = cosine;
    arg1->m[0][1] = 0;
    arg1->m[0][2] = sine;
    arg1->m[1][0] = 0;
    arg1->m[1][1] = arg2;
    arg1->m[1][2] = 0;
    arg1->m[2][0] = -sine;
    arg1->m[2][1] = 0;
    arg1->m[2][2] = cosine;
}

static s32 func_801A4E14(func_801A4E14_arg0 *arg0) {
    SVECTOR pos;
    VECTOR trans;
    MATRIX mtx;
    BattleEffectPrim *prim;
    s16 scale;

    prim = func_800B3698(sizeof(BattleEffectPrim));
    pos.vx = pos.vy = 0;
    pos.vz = arg0->unkE;
    SetRotMatrix(&arg0->unk18->unk34);
    SetTransMatrix(&arg0->unk18->unk34);
    gte_ldv0(&pos);
    gte_rt();
    gte_stlvnl(&trans);
    // SetTransMatrix only reads t, the last member, so this points it at a matrix whose t is trans.
    SetTransMatrix((MATRIX *)((u8 *)&trans - (sizeof(MATRIX) - sizeof(mtx.t))));
    scale = arg0->unk10;
    mtx.m[0][1] = mtx.m[0][2] = mtx.m[1][0] = mtx.m[1][2] = mtx.m[2][0] = mtx.m[2][1] = 0;
    mtx.m[0][0] = mtx.m[1][1] = mtx.m[2][2] = scale;
    MulMatrix(&mtx, &arg0->unk18->unk34);
    SetRotMatrix(&mtx);
    prim->dispatch = D_801B04F4;
    prim->depth = rsin(arg0->unkC * 1024 / 20);
    prim->unk08.cv.r = prim->unk08.cv.g = prim->unk08.cv.b = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 |
                  BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    D_801B8C0C = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801B8C0C);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_801A8004 != 0) {
        return 0;
    }
    if (arg0->unkC >= 20) {
        return 2;
    }
    arg0->unk12 += arg0->unk14;
    if (arg0->unk12 < 16) {
        arg0->unk12 = 16;
    }
    arg0->unk10 += arg0->unk12;
    arg0->unkC++;
    return 0;
}

void *func_801A4FE0(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
    BattleSprite *sprite = arg0->sprites;
    s32 count = arg0->spriteCount;
    POLY_FT4 *p = arg3;
    s32 i;
    s32 flags;
    s32 w;
    s32 h;
    s32 uv;

    for (i = 0; i < count; i++, sprite++) {
        arg0->m.m[2][1] = 0;
        arg0->m.m[2][0] = 0;
        arg0->m.m[1][2] = 0;
        arg0->m.m[1][0] = 0;
        arg0->m.m[0][2] = 0;
        arg0->m.m[0][1] = 0;
        arg0->m.m[2][2] = ONE;
        flags = sprite->flags;
        arg0->m.m[0][0] = sprite->scaleX;
        // The match needs these two cleared again.
        arg0->m.m[1][0] = 0;
        arg0->m.m[0][1] = 0;
        arg0->m.m[1][1] = sprite->scaleY;
        w = sprite->w;
        h = sprite->h;
        arg0->corners[2].vx = -(w << 3);
        arg0->corners[0].vx = -(w << 3);
        arg0->corners[3].vx = w << 3;
        arg0->corners[1].vx = w << 3;
        arg0->corners[1].vy = -(h << 3);
        arg0->corners[0].vy = -(h << 3);
        arg0->corners[3].vy = h << 3;
        arg0->corners[2].vy = h << 3;
        arg0->m.t[0] = (sprite->x << 4) + (w << 3);
        arg0->m.t[1] = (sprite->y << 4) + (h << 3);
        arg0->m.t[2] = 0;
        gte_SetRotMatrix(&arg0->mtx);
        gte_ldclmv(&arg0->m.m[0][0]);
        gte_rtir();
        setlen(p, 9);
        // The sprite's first two words are laid out like the packet's colour and texture words.
        *(u32 *)&p->r0 = *(u32 *)&sprite->w;
        gte_stclmv(&arg0->m.m[0][0]);
        gte_ldclmv(&arg0->m.m[0][1]);
        gte_rtir();
        *(u32 *)&p->u0 = *(u32 *)&sprite->u;
        gte_stclmv(&arg0->m.m[0][1]);
        gte_ldclmv(&arg0->m.m[0][2]);
        gte_rtir();
        p->u2 = sprite->u;
        gte_stclmv(&arg0->m.m[0][2]);
        gte_SetTransMatrix(&arg0->mtx);
        gte_ldlv0(arg0->m.t);
        gte_rt();
        p->v1 = sprite->v;
        gte_stlvnl(arg0->m.t);
        gte_SetRotMatrix(&arg0->m);
        gte_SetTransMatrix(&arg0->m);
        gte_ldv3(&arg0->corners[0], &arg0->corners[1], &arg0->corners[2]);
        gte_rtpt();
        uv = sprite->u + w;
        if (uv > 0xFF) {
            uv = 0xFF;
        }
        p->u3 = uv;
        p->u1 = uv;
        p->clut += arg0->clutRow[(u16)flags >> BATTLE_SPRITE_CLUT_ROW_SHIFT] << 6;
        gte_stflg(&arg0->gteFlag);
        if (!(arg0->gteFlag & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            p->tpage = flags & BATTLE_SPRITE_TPAGE_MASK;
            gte_stsxy3(&p->x0, &p->x1, &p->x2);
            gte_ldv0(&arg0->corners[3]);
            gte_rtps();
            uv = sprite->v + h;
            if (uv > 0xFF) {
                uv = 0xFF;
            }
            p->v3 = uv;
            p->v2 = uv;
            gte_stsxy(&p->x3);
            addPrim(&arg1[arg2], p);
            p++;
        }
    }
    return p;
}

void func_801A53EC(SVECTOR *arg0, SVECTOR *arg1, s32 arg2) {
    DVECTOR *turn = &D_801B8C48[arg2 & 0xFFF];
    s32 cosine = turn->vy;
    s32 sine = -turn->vx;

    arg1->vx = (arg0->vx * cosine - arg0->vy * sine) >> 12;
    arg1->vy = (arg0->vx * sine + arg0->vy * cosine) >> 12;
    arg1->vz = arg0->vz;
}

s32 func_801A546C(void) {

    return D_801B8B6C = (D_801B8B6C * 128 - D_801B8B6C - D_801B8B6C - D_801B8B6C + 14) & 0x7FFF;
}

static s32 func_801A5498(func_801A4E14_arg0 *arg0) {
    SVECTOR out;
    SVECTOR pos;
    BattleSpritePrim *prim = D_801B8B68;
    BattleSpriteAnim *anim;
    u16 *offsets;
    func_801A5498_frame *frame;

    if (arg0->unk18->unkC >= 35) {
        if (arg0->unk14 == 0) {
            arg0->unk14 = (func_801A546C() & 0x3F) + 128;
        } else {
            arg0->unk14 -= 16;
            if (arg0->unk14 <= 0) {
                arg0->unk14 = 1;
            }
        }
        pos = arg0->unk18->unk54;
        arg0->unk12 += arg0->unk14;
        pos.vz = arg0->unk12;
        func_801A53EC(&pos, &out, arg0->unkE);
    } else {
        func_801A53EC(&arg0->unk18->unk54, &out, arg0->unkE);
        arg0->unk12 = arg0->unk18->unk54.vz;
    }
    gte_SetRotMatrix(&arg0->unk18->unk34);
    gte_SetTransMatrix(&arg0->unk18->unk34);
    gte_ldv0(&out);
    gte_rt();
    gte_stlvnl(prim->mtx.t);
    prim->mtx.m[0][0] = prim->mtx.m[1][1] = prim->mtx.m[2][2] = arg0->unk10;
    anim = prim->anim;
    offsets = anim->offsets; // the code only matches with this local
    // Frames are stored as byte offsets from the start of the animation.
    frame = (func_801A5498_frame *)((u8 *)anim + offsets[arg0->unkC]);
    // The code only matches when sprites first holds the frame itself, and the
    // address of the first sprite is then taken from it with a cast.
    prim->sprites = (BattleSprite *)frame;
    prim->spriteCount = frame->unk0;
    prim->sprites = ((func_801A5498_frame *)prim->sprites)->unk4;
    D_801B8C0C = func_801A4FE0(prim, D_800FA5E8->ot, 2, D_801B8C0C);
    if (D_801A8004 != 0) {
        return 0;
    }
    if (arg0->unkC >= 15) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

s32 func_801A56A4(void) {
    func_801A56A4_node *node = D_801B8B78.unk0;
    func_801A56A4_node *last = NULL;
    s32 count = 0;

    while (node != NULL) {
        if (node->unk8(node) & 2) {
            node->unk0 = 0;
            if (last != NULL) {
                last->unk4 = node->unk4;
            } else {
                D_801B8B78.unk0 = node->unk4;
            }
        } else {
            last = node;
            count++;
        }
        node = node->unk4;
    }
    D_801B8B78.unk4 = last;
    return count;
}

s32 func_801A5754(void) {
    BattleSpritePrim *work;
    s32 count;

    work = func_800B3698(sizeof(BattleSpritePrim));
    work->anim = &D_801ADF0C;
    work->mtx.m[0][1] = work->mtx.m[0][2] = work->mtx.m[1][0] = work->mtx.m[1][2] = work->mtx.m[2][0] = work->mtx.m[2][1] = 0;
    work->corners[0].vz = work->corners[1].vz = work->corners[2].vz = work->corners[3].vz = 0;
    D_801B8B68 = work;
    work->clutRow[0] = D_801ADF0C.clutRow[0];
    work->clutRow[1] = D_801ADF0C.clutRow[1];
    work->clutRow[2] = D_801ADF0C.clutRow[2];
    work->clutRow[3] = D_801ADF0C.clutRow[3];
    count = func_801A56A4();
    func_800B36B8(sizeof(BattleSpritePrim));
    return count;
}

static s32 func_801A57F4(func_801A4E14_arg0 *arg0) {
    SVECTOR out;
    MATRIX mtx;
    MATRIX rot;
    MATRIX scale;
    BattleEffectPrim *prim;

    prim = func_800B3698(sizeof(BattleEffectPrim));
    func_801A53EC(&arg0->unk18->unk54, &out, arg0->unk10);
    SetRotMatrix(&arg0->unk18->unk34);
    SetTransMatrix(&arg0->unk18->unk34);
    gte_ldv0(&out);
    gte_rt();
    gte_stlvnl(mtx.t);
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 |
                  BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    prim->unk08.cv.r = prim->unk08.cv.g = prim->unk08.cv.b = 0;
    if (arg0->unkC > 10) {
        prim->depth = (arg0->unkC - 10) * ONE / 6;
        scale.m[0][0] = ONE - prim->depth;
        prim->depth = (prim->depth >> 1) + ONE / 2;
    } else {
        scale.m[0][0] = ONE;
        prim->depth = ONE / 2;
    }
    scale.m[1][1] = scale.m[2][2] = ONE;
    scale.m[0][1] = scale.m[0][2] = scale.m[1][0] = scale.m[1][2] = scale.m[2][0] = scale.m[2][1] = 0;
    effectMatrixSetRotZ(arg0->unk10, &rot);
    MulMatrix(&rot, &scale);
    MulMatrix2(&arg0->unk18->unk34, &rot);
    effectMatrixSetRotX(-arg0->unkE, &mtx);
    MulMatrix2(&rot, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim->dispatch = D_801B041C;
    D_801B8C0C = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801B8C0C);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_801A8004 != 0) {
        return 0;
    }
    if (arg0->unkC >= 16) {
        return 2;
    }
    arg0->unk10 += arg0->unk12;
    arg0->unkE += arg0->unk14;
    arg0->unkC++;
    return 0;
}

void func_801A5A28(BattleEffectSlot *arg0) {
    s32 slot = arg0 - D_800EF2D0;
    s32 i;

    for (i = 0; i < D_801B8B70->anims->unk010; i++) {
        if (D_801B8B70->anims->parts[i].half[0].unk0 == slot) {
            func_800BFE1C(&D_801B8B70->anims->parts[i]);
        }
    }
}

static s32 func_801A5AF8(func_801A4E14_arg0_unk18 *arg0) {
    func_801A2274_arg2 req;
    MATRIX unused; // the original stack frame has room for it
    func_801A6CA8_arg0 *smoke;
    func_801A4E14_arg0 *task;
    func_801A4CD8_arg0 *work;
    SVECTOR *from;
    SVECTOR *to;
    void **head;
    s32 scale;
    s32 index;
    s32 step;
    s32 angle;
    func_801A56A4_node *node;
    s32 i;
    s32 j;
    u32 time;

    if (arg0->unkC < 21) {
        effectMatrixSetRotY(0, &req.unk0);
        req.unk0.t[0] = arg0->unk5C.vx;
        req.unk0.t[1] = arg0->unk5C.vy;
        req.unk0.t[2] = arg0->unk5C.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk20 = 0;
        req.unk24 = D_801B8C40->unk2E84;
        func_801A2A58(arg0->unk64, func_801A2274, (EffectDrawRequest *)&req);
        smoke = func_800B2A84(&D_801B8BC8, func_801A6CA8);
        if (smoke != NULL) {
            func_800B3960(arg0->unk10, (func_801A546C() * arg0->unk10->unk060.mesh->skeleton->count) >> 15, 0, &smoke->unkC);
            smoke->unkC.pad = 0;
        }
    }
    scale = arg0->unk10->unk026 * 4;
    if (scale > 0x1000) {
        scale = 0x1000;
    }
    func_801A4D74(arg0->unk10->facing, &arg0->unk14, scale);
    CompMatrix(&D_800F02C8, &arg0->unk14, &arg0->unk34);
    time = arg0->unkC - 15;
    if (time < 20) {
        step = (-(time << 12) + (time << 16)) / 20;
        index = step >> 12;
        if (time == 0) {
            angle = func_801A546C();
            // The match needs the count to go down.
            for (i = 8; i != 0; i--) {
                task = func_800B2A84(&D_801B8B88, func_801A57F4);
                if (task != NULL) {
                    effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
                    task->unkE = 0x400;
                    task->unk18 = arg0;
                    task->unk10 = angle;
                    task->unk12 = 0x10;
                    if (func_801A546C() & 1) {
                        task->unk12 = -task->unk12;
                    }
                    angle += 0x200;
                    task->unk14 = -37 - (func_801A546C() & 0x1F);
                }
            }
        }
        step &= 0xFFF;
        from = &D_801AE504[index];
        to = from + 1;
        arg0->unk54.vy = from->vy + (((to->vy - from->vy) * step) >> 12);
        arg0->unk54.vz = from->vz + (((to->vz - from->vz) * step) >> 12);
        arg0->unk54.vx = 0;
        step = func_801A546C();
        if (D_801A8004 == 0) {
            // The match needs the count to go down.
            for (i = 8; i != 0; i--) {
                // func_800B2A84 written out, for the list that has its own pool; the match needs the jump out of the search.
                node = D_801B8B78.unk8;
                for (j = 0; j < D_801B8B78.unkE; j++) {
                    if (!(node->unk0 & FUNC_800B2A38_FLAG_1)) {
                        node->unk0 |= FUNC_800B2A38_FLAG_1;
                        node->unk2 = 0;
                        node->unk4 = NULL;
                        node->unk8 = (s32 (*)(func_801A56A4_node *))func_801A5498;
                        if (D_801B8B78.unk4 != NULL) {
                            D_801B8B78.unk4->unk4 = node;
                        } else {
                            D_801B8B78.unk0 = node;
                        }
                        D_801B8B78.unk4 = node;
                        task = (func_801A4E14_arg0 *)node;
                        goto found;
                    }
                    node = (func_801A56A4_node *)((u8 *)node + D_801B8B78.unkC);
                }
                task = NULL;
            found:
                if (task != NULL) {
                    task->unkE = step;
                    step += 0x155;
                    task->unkC = task->unk12 = task->unk14 = 0;
                    task->unk18 = arg0;
                    task->unk10 = (func_801A546C() & 0x3FF) + 0x200;
                }
            }
        }
    }
    time = arg0->unkC - 20;
    if (time < 35) {
        work = func_800B3698(sizeof(func_801A4CD8_arg0));
        work->unk0 = D_801AE4FC;
        work->unk10.w = work->unk10.h = 0x100;
        work->unk10.x = work->unk10.y = 0;
        work->unk18.w = 0x40;
        work->unk18.x = work->unk18.y = 0;
        work->unk18.h = 0x80;
        work->unkC = 0;
        work->unkE = -((u16)arg0->unkC * 8) & 0x7F;
        work->unk5C = D_801B8C40->unk0;
        work->unk4.r = work->unk4.g = work->unk4.b = 0;
        if (time < 21) {
            work->unk5E = D_801B8C40->unk0 + D_801B8C40->unk2 * (time + 1) / 20;
            work->unk8 = 0;
        } else {
            work->unk5E = D_801B8C40->unk0 + D_801B8C40->unk2;
            work->unk8 = ((time - 20) << 12) / 15;
        }
        SetRotMatrix(&arg0->unk34);
        SetTransMatrix(&arg0->unk34);
        head = &D_801B8C0C;
        *head = func_801A4CD8(work, D_800FA5E8->ot, 2, *head);
        if (D_801A8004 == 0 && time < 18 && time % 6 == 0) {
            task = func_800B2A84(&D_801B8B98, func_801A4E14);
            if (task != NULL) {
                effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
                task->unk18 = arg0;
                task->unkE = (work->unk5E * scale) >> 12;
                task->unk10 = 0x800;
                task->unk12 = 0x100;
                task->unk14 = -8;
            }
        }
        func_800B36B8(sizeof(func_801A4CD8_arg0));
    }
    if (D_801A8004 != 0) {
        return 0;
    }
    if (arg0->unkC == 50) {
        func_801A5A28(arg0->unk10);
    }
    if (arg0->unkC >= 55) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

void func_801A60DC(void) {
    D_800EF2D0[0].flags |= BATTLE_SLOT_FLAG_UNK04;
    D_800EF2D0[1].flags |= BATTLE_SLOT_FLAG_UNK04;
    D_800EF2D0[2].flags |= BATTLE_SLOT_FLAG_UNK04;
}

void func_801A6110(void) {
    D_800EF2D0[0].flags &= ~BATTLE_SLOT_FLAG_UNK04;
    D_800EF2D0[1].flags &= ~BATTLE_SLOT_FLAG_UNK04;
    D_800EF2D0[2].flags &= ~BATTLE_SLOT_FLAG_UNK04;
}

void func_801A6144(s32 *arg0, func_801A6144_arg1 *arg1) {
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

#ifdef NON_MATCHING
void func_801A623C(SVECTOR *arg0, func_801A6144_arg1 *arg1) {
    u16 offset[2];
    MATRIX mtx;
    MATRIX unused; // the original stack frame has room for it
    VECTOR scale;
    RECT rect;
    s32 offsetX;
    s32 offsetY;
    void *prim;
    POLY_F4 *poly;
    func_800BB1B4_arg1 *work;
    func_801A623C_entry *entry;
    s32 left = -arg1->unk0;
    s32 right = arg1->unk6;
    s32 top = -arg1->unk4;
    s32 bottom = arg1->unkA;
    s32 width;
    s32 height;
    s32 columns;
    s32 rows;
    s32 x;
    s32 z;

    func_800C6DB4(0, 0);
    width = left + right;
    height = top + bottom;
    rect.x = 0x2C0;
    rect.y = 0x100;
    rect.w = 0x80;
    rect.h = 0x100;
    columns = width / rect.w;
    rows = height / rect.h;
    if (columns % rect.w != 0) {
        columns++;
    }
    if (rows % rect.h != 0) {
        rows++;
    }
    x = (left - right) / 2 / columns;
    z = (top - bottom) / 2 / rows;
    mtx.t[0] = x - arg0->vx / columns;
    mtx.t[1] = arg0->vz / rows - z;
    mtx.t[2] = D_800FA500;
    effectMatrixSetRotX(-0x400, &mtx);
    scale.vx = 0x1000000 / ((width << 12) / rect.w);
    scale.vy = 0;
    scale.vz = 0x1000000 / ((height << 12) / rect.h);
    ScaleMatrix(&mtx, &scale);
    prim = D_801B8C0C;
    D_801B8C0C = (DR_ENV *)prim + 1;
    SetDrawEnv(prim, &D_800FA508[D_800E3F78 ^ 1]);
    AddPrim(D_800FA5E8->ot, prim);
    ReadGeomOffset(&offsetX, &offsetY);
    SetGeomOffset(rect.w / 2, rect.h / 2);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    entry = (func_801A623C_entry *)D_800EF738;
    if (entry[1].unk1_0) {
        work = func_800B3698(sizeof(func_800BB1B4_arg1));
        work->unk18 = 320;
        work->unk14 = 0;
        work->unk16 = 0;
        work->unk1A = 216;
        work->unk24 = D_800EF738[1].level;
        // The colour is copied as one word; storing it through unk1C.word moves the instructions further from the original.
        *(s32 *)&work->unk1C = *(s32 *)&D_800EF738[1].r;
        work->unk20 = -1;
        work->unk04 = (func_800BB368_out *)D_800F085C;
        *(s32 *)&work->unk28 = 0; // the original clears all four bytes at once
        work->unk10 = (s32)D_801B8C10;
        func_800BC420(&entry[1].unk14);
        func_800BD1B4(&entry[1].unk14, &mtx);
        D_801B8C0C = (void *)func_800BB1B4(&entry[1].unk4, work, D_800FA5E8->ot, 16, (s32)D_801B8C0C);
        func_800B36B8(sizeof(func_800BB1B4_arg1));
    }
    poly = D_801B8C0C;
    D_801B8C0C = poly + 1;
    setRGB0(poly, 0, 0, 0);
    setPolyF4(poly);
    setXY4(poly, 0, 0, 0x80, 0, 0, 0x100, 0x80, 0x100);
    AddPrim(D_800FA5E8->ot, poly);
    SetGeomOffset(offsetX, offsetY);
    prim = D_801B8C0C;
    D_801B8C0C = (DR_AREA *)prim + 1;
    SetDrawArea(prim, &rect);
    AddPrim(D_800FA5E8->ot, prim);
    prim = D_801B8C0C;
    offset[0] = rect.x;
    offset[1] = rect.y;
    D_801B8C0C = (DR_OFFSET *)prim + 1;
    SetDrawOffset(prim, offset);
    AddPrim(D_800FA5E8->ot, prim);
}
#else
INCLUDE_ASM("asm/ovl/effect_278/nonmatchings/effect_278_20E0", func_801A623C);
#endif

s32 func_801A663C(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3) {
    EffectEmitTexQuad *rec;
    func_801A388C_packet *p;
    func_801A388C_packet *poly;
    DR_TPAGE *mode;
    u32 *ot;
    s32 count;
    s32 i;
    s32 clip;
    u32 uv;
    s32 *verts;
    s32 *data;

    data = arg0->unk20;
    count = *data;
    verts = arg0->unk04;
    arg0->unk20 = data + 1;
    rec = (EffectEmitTexQuad *)(data + 1);
    p = (func_801A388C_packet *)arg3;
    arg0->unk08.cv.cd = 0x2C; // the code byte of every quad's colour word
    for (i = 0; i < count; i++, rec++) {
        gte_ldv3(&verts[rec->idx0], &verts[rec->idx1], &verts[rec->idx2]);
        gte_rtpt();
        setlen(p, 9);
        p->unk4 = arg0->unk08.word;
        p->unkC.word = rec->uv0;
        p->unk14.word = rec->uv1;
        uv = rec->uv23;
        p->unk1C.word = uv;
        p->unk24.word = uv >> 16;
        gte_stflg(&arg0->unk30);
        if (arg0->unk30 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        clip = 0;
        gte_stsxy3(&p->unk8, &p->unk10, &p->unk18);
        gte_ldv0(&verts[rec->idx3]);
        gte_rtps();
        if (p->unk8 > FUNC_801A4CD8_SCREEN_WIDTH) {
            clip = EFFECT_CLIP_X0;
        }
        if (p->unk10 > FUNC_801A4CD8_SCREEN_WIDTH) {
            clip |= EFFECT_CLIP_X1;
        }
        if (p->unk18 > FUNC_801A4CD8_SCREEN_WIDTH) {
            clip |= EFFECT_CLIP_X2;
        }
        if (p->unkA > FUNC_801A4CD8_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y0;
        }
        if (p->unk12 > FUNC_801A4CD8_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y1;
        }
        if (p->unk1A > FUNC_801A4CD8_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y2;
        }
        gte_stsxy(&p->unk20);
        gte_avsz4();
        if (p->unk20 > FUNC_801A4CD8_SCREEN_WIDTH) {
            clip |= EFFECT_CLIP_X3;
        }
        if (p->unk22 > FUNC_801A4CD8_SCREEN_HEIGHT) {
            clip |= EFFECT_CLIP_Y3;
        }
        if ((clip & EFFECT_CLIP_QUAD_X) == EFFECT_CLIP_QUAD_X ||
            (clip & EFFECT_CLIP_QUAD_Y) == EFFECT_CLIP_QUAD_Y) {
            continue;
        }
        gte_stotz(&arg0->unk2C);
        arg0->unk2C -= 128;
        if (arg0->unk2C < 0) {
            arg0->unk2C = 0;
        }
        poly = p;
        p++;
        mode = (DR_TPAGE *)p;
        p = (func_801A388C_packet *)(mode + 1);
        ot = &arg1[arg0->unk2C >> arg2];
        setDrawTPage(mode, 1, 1, 0x20);
        addPrim(ot, mode);
        addPrim(ot, poly);
        mode = (DR_TPAGE *)p;
        p = (func_801A388C_packet *)(mode + 1);
        setDrawTPage(mode, 1, 0, 0x20);
        addPrim(ot, mode);
    }
    arg0->unk20 = (s32 *)rec;
    return (s32)p;
}

s32 func_801A697C(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3) {
    s32 *file = arg0->dispatch;

    file = (s32 *)((u8 *)file + file[0]);
    arg0->unk20 = file + 3;
    return func_801A663C(arg0, arg1, arg2, arg3);
}

void func_801A69B4(s32 arg0) {
    SVECTOR *source = D_801B1D7C.unk8;
    SVECTOR *target = D_801B29B4;
    SVECTOR *out = D_801B8C40->unk2E84;
    s32 count = D_801B1D7C.unk4;
    s32 rest = 0x1000 - arg0;

    // The match needs the count to go down.
    while (--count != -1) {
        gte_lddp(rest);
        gte_ldsv(source);
        gte_gpf1();
        gte_lddp(arg0);
        gte_ldsv(target);
        gte_gpl1();
        gte_stsv(out);
        out++;
        source++;
        target++;
    }
}

void func_801A6A70(s32 arg0, s32 arg1) {
    s32 dx;
    s32 dy;
    s32 dz;
    s32 sine;
    s32 cosine;

    dy = (D_800E3D70.vy - D_800E3D78.vy) * arg1 >> 12;
    dx = (D_800E3D70.vx - D_800E3D78.vx) * arg1 >> 12;
    dz = (D_800E3D70.vz - D_800E3D78.vz) * arg1 >> 12;
    D_800E3D70.vy = D_800E3D78.vy + dy;
    sine = rsin(arg0);
    cosine = rcos(arg0);
    D_800E3D70.vx = D_800E3D78.vx + ((dx * cosine - dz * sine) >> 12);
    D_800E3D70.vz = D_800E3D78.vz + ((dx * sine + dz * cosine) >> 12);
}

s32 func_801A6BA4(func_801A6BA4_arg0 *arg0) {
    BattleSpritePrim *prim;
    BattleSpriteAnim *anim;
    void **head;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unkC, 0x800, -0x200);
    if (arg0->unk1A != 0) {
        anim = &D_801AE370;
    } else {
        anim = &D_801AE1E4;
    }
    head = &D_801B8C0C;
    prim->anim = anim;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_801A8004 != 0) {
        return 0;
    }
    arg0->unkC.vx += arg0->unk14;
    arg0->unkC.vy += arg0->unk16;
    arg0->unkC.vz += arg0->unk18;
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 14 ? 2 : 0;
}

s32 func_801A6CA8(func_801A6CA8_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unkC, 0x400, -0x100);
    head = &D_801B8C0C;
    prim->anim = &D_801AE0B8;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_801A8004 != 0) {
        return 0;
    }
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 11 ? 2 : 0;
}

s32 func_801A6D64(func_801A6D64_arg0 *arg0) {
    func_801A2274_arg2 req;
    SVECTOR pos;
    SVECTOR unused; // the original stack frame has room for it
    MATRIX mtx;
    BattleEffectPrim *prim;
    func_801A6CA8_arg0 *smoke;
    func_801A4E14_arg0_unk18 *beam;
    func_801A6BA4_arg0 *spark;
    s32 weight;
    s32 step;
    s32 index;
    s32 angle;
    s32 zoom;
    s32 height;
    s32 i;
    s32 j;
    u32 time;

    if (arg0->unkC < 8) {
        D_801B8C24 = arg0->unkC << 8;
    } else if (arg0->unkC >= 276) {
        D_801B8C24 = (283 - arg0->unkC) << 8;
    } else {
        D_801B8C24 = 0x800;
    }
    time = arg0->unkC - 36;
    if (time < 200 && (arg0->unkC < 146 || arg0->unkC > 214)) {
        if (D_801A8004 == 0) {
            func_801A3124(&arg0->unk20);
        }
        D_800FA5F0 = func_801A3184(&arg0->unk20, (func_800BB368_out *)D_801B8C40->unk2E84, D_800FA5F0, D_800FA4FC);
    }
    time = arg0->unkC - 1;
    if (time < 263 && (arg0->unkC < 145 || arg0->unkC > 230)) {
        prim = func_800B3698(sizeof(BattleEffectPrim));
        if ((u32)(D_800EF738[0].unk000 - 44) < 3) {
            func_801A623C(&D_801B8C38, &D_801B8C2C);
        }
        effectMatrixSetRotY(0, &mtx);
        mtx.t[0] = mtx.t[1] = 0;
        mtx.t[2] = D_801B8C1C - 200;
        CompMatrix(&D_800F02C8, &mtx, &mtx);
        SetTransMatrix(&mtx);
        SetRotMatrix(&mtx);
        prim->dispatch = (s32 *)&D_801B1D7C;
        prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK2000 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK10;
        prim->unk08.cv.r = prim->unk08.cv.g = prim->unk08.cv.b = (0x1000 - D_801B8C24) * 128 >> 12;
        if (time < 15) {
            prim->unk04 = (s32 *)D_801B1D7C.unk8;
            D_800FA5F0 = func_801A697C(prim, D_800FA5E8->ot, 2, D_800FA5F0);
        } else if (time < 35) {
            weight = ((time - 15) << 12) / 20;
        blend: // the match needs the second fade to jump here
            func_801A69B4(weight);
            prim->unk04 = (s32 *)D_801B8C40->unk2E84;
            D_800FA5F0 = func_801A697C(prim, D_800FA5E8->ot, 2, D_800FA5F0);
            mtx.m[0][0] = mtx.m[1][1] = mtx.m[2][2] = weight;
            mtx.m[0][1] = mtx.m[0][2] = mtx.m[1][0] = mtx.m[1][2] = mtx.m[2][0] = mtx.m[2][1] = 0;
            mtx.t[0] = mtx.t[1] = 0;
            mtx.t[2] = D_801B8C1C - 200;
            CompMatrix(&D_800F02C8, &mtx, &mtx);
            SetTransMatrix(&mtx);
            SetRotMatrix(&mtx);
            prim->dispatch = D_801B0B7C;
            prim->unk04 = D_801B0B7C + 2;
            prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK2000;
            D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
        } else if (arg0->unkC >= 247) {
            weight = 0x1000 - ((arg0->unkC - 247) << 9);
            if (weight < 0) {
                weight = 0;
            }
            goto blend;
        } else {
            prim->unk04 = (s32 *)D_801B29B4;
            D_800FA5F0 = func_801A697C(prim, D_800FA5E8->ot, 2, D_800FA5F0);
            prim->dispatch = D_801B0B7C;
            prim->unk04 = D_801B0B7C + 2;
            prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK2000;
            D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
        }
        func_800B36B8(sizeof(BattleEffectPrim));
    }
    time = arg0->unkC - 110;
    if (time < 36) {
        if (time == 0) {
            func_801A25FC(D_801B367C, arg0->unkCC, sizeof(arg0->unkCC));
        }
        effectMatrixSetRotX(0xA00, &req.unk0);
        func_801A3798(&arg0->unk20, 0, 0xB0, &pos);
        req.unk0.t[0] = pos.vx;
        req.unk0.t[1] = pos.vy;
        req.unk0.t[2] = pos.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk20 = -0x100;
        req.unk24 = D_801B8C40->unk2E84;
        func_801A2A58(arg0->unkCC, func_801A2274, (EffectDrawRequest *)&req);
    }
    time = arg0->unkC - 145;
    if (time < 32) {
        if (time == 0) {
            func_801A25FC(D_801B6D00, arg0->unkCC, 0x3D8);
        }
        effectMatrixSetRotX(0, &req.unk0);
        req.unk0.t[0] = 0;
        req.unk0.t[1] = 0;
        req.unk0.t[2] = 0x1000;
        req.unk20 = -0x200;
        req.unk24 = D_801B8C40->unk2E84;
        func_801A2A58(arg0->unkCC, func_801A2274, (EffectDrawRequest *)&req);
    }
    if (arg0->unkC == 150) {
        if (func_801A34B0() != 0) {
            return 0;
        }
        func_801A33CC(0x2CD, D_801B8C40->unk23ECC, 1);
        func_801A33CC(0x2CE, D_801B8C40->unk23ECC, 0);
    }
    func_801A3404();
    if (arg0->unkC == 1) {
        func_800C4764(D_801B8540, 0, 0x80);
    } else if (arg0->unkC == 86) {
        func_800C4764(D_801B869C, 0, 0x80);
    } else if (arg0->unkC == 145) {
        func_800C4764(D_801B87FC, 0, 0x80);
    } else if (arg0->unkC == 215) {
        func_800C4764(D_801B88F8, 0, 0x80);
    }
    time = arg0->unkC - 86;
    if (time < 24 || (arg0->unkC >= 219 && arg0->unkC <= 230)) {
        // The match needs the count to go down.
        for (i = 4; i != 0; i--) {
            smoke = func_800B2A84(&D_801B8BC8, func_801A6CA8);
            if (smoke != NULL) {
                func_800B3960(&arg0->unk20, (func_801A546C() * arg0->unk20.unk060.mesh->skeleton->count) >> 15, 0, &smoke->unkC);
                smoke->unkC.pad = 0;
            }
        }
    }
    time = arg0->unkC - 145;
    if (time < 12 && (time & 3) == 0) {
        step = (time >> 2) + 1;
        index = arg0->unkE - step;
        if (index >= 0) {
            beam = func_800B2A84(&D_801B8BA8, func_801A5AF8);
            if (beam != NULL) {
                effectFillWords((s32 *)&beam->unkC, 0, (sizeof(*beam) - sizeof(beam->node)) / sizeof(s32));
                beam->unk10 = arg0->unk14[index];
                func_800C6DEC(beam->unk10, &beam->unk5C);
                beam->unk14.t[0] = beam->unk5C.vx;
                beam->unk14.t[1] = beam->unk5C.vy;
                beam->unk14.t[2] = beam->unk5C.vz;
                beam->unk5C.vy = 0;
                func_801A25FC(D_801B2D4C, beam->unk64, sizeof(beam->unk64));
            }
        }
    }
    time = arg0->unkC - 231;
    if (time < 4) {
        if (time == 0 && func_801A34B0() != 0) {
            return 0;
        }
        spark = func_800B2A84(&D_801B8BB8, func_801A6BA4);
        if (spark != NULL) {
            spark->unkC.vx = (func_801A546C() & 0x7F) - 0x40;
            spark->unkC.vz = (func_801A546C() & 0x7F) - 0x40;
            spark->unkC.vy = 0;
            spark->unkC.pad = 0;
            spark->unk14 = spark->unkC.vx >> 2;
            spark->unk18 = spark->unkC.vz >> 2;
            spark->unk16 = -(func_801A546C() & 0x1F) - 0x40;
            spark->unk1A = func_801A546C() & 1;
            spark->unkC.vz += D_801B8C1C;
        }
    }
    time = arg0->unkC - 36;
    if (time < 200) {
        if (time == 74) {
            func_801A30F4(&arg0->unk20, 1);
        } else if (time == 100) {
            func_801A30F4(&arg0->unk20, 2);
        }
    }
    if (arg0->unkC == 263) {
        func_800B2FF8(D_801B8C40->unk3ECC[0], &D_801B8C28);
    }
    time = arg0->unkC - 1;
    if (time < 36) {
        angle = (time << 12) / 36;
        if (time == 0) {
            func_800BD594();
            D_800F02A0 = 0;
            D_800FA500 = 0x120;
            D_800E3D78.vx = 0;
            D_800E3D78.vy = 0;
            D_800E3D78.vz = D_801B8C1C;
            D_800E3D70.vx = 0;
            D_800E3D70.vy = -4000;
            D_800E3D70.vz = D_801B8C1C + 3000;
        }
        if (time == 1) {
            for (j = 3; j < 7; j++) {
                if (D_800EF2D0[j].flags & BATTLE_SLOT_FLAG_UNK02) {
                    D_800EF2D0[j].pos.vz += D_801B8C20;
                }
            }
            func_801A60DC();
        }
        func_801A6A70(rcos(angle) >> 6, 0xFAA);
        D_800E3D70.vy += 50;
    }
    time = arg0->unkC - 86;
    if (time < 24) {
        if (time < 6) {
            func_801A3798(&arg0->unk20, 0, 0xB0, &D_800E3D78);
        }
        func_801A6A70(-0x20, 0xFA0);
        D_800E3D70.vy -= 30;
    }
    time = arg0->unkC - 110;
    if (time < 36) {
        if (time >= 12) {
            zoom = 0x1000 - (arg0->unkC - 121) * 0x1000 / 25;
            height = D_800E3D70.vy;
            func_801A6A70(zoom >> 5, zoom / 8 + 0x1000);
            D_800E3D70.vy = height;
        }
    }
    time = arg0->unkC - 145;
    if (time < 32) {
        if (time == 0) {
            func_801A6110();
            D_800E3D78.vx = 0x17E;
            D_800E3D78.vy = -0x9C;
            D_800E3D78.vz = D_801B8C14 - 0x227;
            D_800E3D70.vx = -0xAA9;
            D_800E3D70.vy = -0x985;
            D_800E3D70.vz = D_801B8C14 - 0xB6C;
        }
    }
    time = arg0->unkC - 215;
    if (time < 16) {
        func_801A3798(&arg0->unk20, 0, 0xB0, &D_800E3D78);
        if (time == 0) {
            func_801A60DC();
            arg0->unk20.mtx.t[1] = 0;
            D_800E3D70.vx = 0;
            D_800E3D70.vy = D_800E3D78.vy;
            D_800E3D70.vz = D_801B8C1C + 2000;
        }
        func_801A6A70(0, 0xFA0);
    }
    if (arg0->unkC == 231) {
        D_800E3D78.vx = 0;
        D_800E3D78.vy = -300;
        D_800E3D78.vz = D_801B8C1C;
        D_800E3D70.vx = 0;
        D_800E3D70.vy = -600;
        D_800E3D70.vz = D_801B8C1C + 2000;
    }
    time = arg0->unkC - 247;
    if (time < 283) {
        func_801A6A70(rsin((time << 11) / 16) >> 7, 0x1036);
        D_800E3D78.vy -= 50;
        D_800E3D70.vy -= 30;
    }
    if (arg0->unkC == 279) {
        stopVibration(arg0->unk10);
    }
    arg0->unkC++;
    if (arg0->unkC >= 283) {
        D_801B8C24 = 0;
        return 2;
    }
    return 0;
}

s32 func_801A78F4(func_801A78F4_arg0 *arg0) {
    func_801A6D64_arg0 *task;
    s32 tasks;
    s32 i;

    if (arg0->unk10) {
        arg0->unk10 = 0;
        D_801B8C0C = D_801B8C40->unk3ECC[0];
        D_801B8C10 = D_801B8C40->unk3ECC[1];
    } else {
        arg0->unk10 = 1;
        D_801B8C0C = D_801B8C40->unk3ECC[1];
        D_801B8C10 = D_801B8C40->unk23ECC;
    }
    D_801B8C24 = 0;
    if (arg0->unkC == 2 && D_801A8004 == 0) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801B8B78, D_801B8C40->unk4, sizeof(D_801B8C40->unk4[0]), 256);
            func_800B2A00(&D_801B8B88, D_801B8C40->unk1C04, sizeof(D_801B8C40->unk1C04[0]), 24);
            func_800B2A00(&D_801B8B98, D_801B8C40->unk1EA4, sizeof(D_801B8C40->unk1EA4[0]), 9);
            func_800B2A00(&D_801B8BA8, D_801B8C40->unk1FA0, sizeof(D_801B8C40->unk1FA0[0]), 3);
            func_800B2A00(&D_801B8BB8, D_801B8C40->unk22C4, sizeof(D_801B8C40->unk22C4[0]), 8);
            func_800B2A00(&D_801B8BC8, D_801B8C40->unk23A4, sizeof(D_801B8C40->unk23A4[0]), 64);
            func_800B2A00(&D_801B8BD8, D_801B8C40->unk28A4, sizeof(D_801B8C40->unk28A4[0]), 1);
            D_801B8C38.vx = D_801B8C38.vy = 0;
            D_801B8C38.vz = D_801B8C1C - 200;
            D_801B8C2C.unk0 = D_801B8C2C.unk2 = D_801B8C2C.unk4 = 0x7FFF;
            D_801B8C2C.unk6 = D_801B8C2C.unk8 = D_801B8C2C.unkA = -0x7FFF;
            func_801A6144((s32 *)&D_801B1D7C, &D_801B8C2C);
            func_801A623C(&D_801B8C38, &D_801B8C2C);
            task = func_800B2A84(&D_801B8BD8, func_801A6D64);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
            task->unk10 = startVibration(D_801B8A28, 1, 0x80);
            func_801A3078(&task->unk20, &task->unkBC, &D_801A8008);
            func_801A30F4(&task->unk20, 0);
            effectMatrixSetRotY(0x800, &task->unk20.mtx);
            task->unk20.pos.vx = task->unk20.mtx.t[0] = 0;
            task->unk20.pos.vy = task->unk20.mtx.t[1] = -20;
            task->unk20.pos.vz = task->unk20.mtx.t[2] = D_801B8C1C;
            task->unkE = D_801B8B70->anims->unk010;
            for (i = 0; i < task->unkE; i++) {
                task->unk14[i] = &D_800EF2D0[D_801B8B70->anims->parts[i].half[0].unk0];
            }
            D_801B8C2C.unk0 = D_801B8C2C.unk2 = D_801B8C2C.unk4 = 0x7FFF;
            D_801B8C2C.unk6 = D_801B8C2C.unk8 = D_801B8C2C.unkA = -0x7FFF;
            func_801A6144(D_801AE4FC, &D_801B8C2C);
            D_801B8C40->unk0 = D_801B8C2C.unk4;
            D_801B8C40->unk2 = D_801B8C2C.unkA - D_801B8C2C.unk4;
            D_801B8C40->unk2 += D_801B8C40->unk2 >> 4;
            func_801A32BC(&D_801B8C40->unk3E84);
        }
    }
    if (arg0->unkF) {
        tasks = func_800B2B68(&D_801B8BD8);
        func_800B2B68(&D_801B8BC8);
        func_800B2B68(&D_801B8BB8);
        func_800B2B68(&D_801B8BA8);
        func_800B2B68(&D_801B8B88);
        func_800B2B68(&D_801B8B98);
        func_801A5754();
    }
    func_800C6DB4(D_801B8C24, 0);
    if (D_801A8004 != 0) {
        return 0;
    }
    if (arg0->unkF && tasks == 0 && D_801B8C28 != 0) {
        func_801A6110();
        for (i = 3; i < 7; i++) {
            if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
                D_800EF2D0[i].pos.vz -= D_801B8C20;
            }
        }
        return 2;
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A7DB8(EffectAnimSet *arg0) {
    func_801A78F4_arg0 *task;
    s32 count;
    s32 i;
    s32 j;
    s32 z;

    D_801B8B6C = rand();
    func_800BB084(&D_801BCC48);
    func_800BB084(D_801E6C68);
    D_801B8C40 = &D_801BCC48;
    D_801B8B70 = arg0;
    D_801B8B74 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801B8BE8, &D_801B8BF8, sizeof(D_801B8BF8), 1);
    task = func_800B2A84(&D_801B8BE8, func_801A78F4);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    count = D_801B8B70->anims->unk010;
    D_801B8C14 = 0;
    for (i = 0; i < count; i++) {
        D_801B8C14 += D_800EF2D0[D_801B8B70->anims->parts[i].half[0].unk0].pos.vz;
    }
    D_801B8C14 /= count;
    D_801B8C1C = D_801B8C14 - 2000;
    D_801B8C20 = -0x7FFF;
    for (j = 3; j < D_800EF2D0_COUNT; j++) {
        if (D_800EF2D0[j].flags & BATTLE_SLOT_FLAG_UNK02) {
            z = D_800EF2D0[j].pos.vz + D_800EF2D0[j].unk026 / 2;
            if (D_801B8C20 < z) {
                D_801B8C20 = z;
            }
        }
    }
    if (D_801B8C20 > D_801B8C1C - 1500) {
        D_801B8C20 += 1500;
        D_801B8C20 = D_801B8C1C - D_801B8C20;
    } else {
        D_801B8C20 = 0;
    }
    if (g_battleConfig.battleSceneId == 63) {
        D_801B8C20 = 0;
        D_801B8C1C = D_801B8C14;
    }
    return &D_801B8BE8;
}
