/**
 * @file effect_095_C708.c
 * @brief Siren Summon (Silent Voice)
 */
#include "common.h"
#include "effect/effect_095_C708.h"
#include "effect/effect_095_4804.h"
#include "effect.h"
#include "effect/lib/step.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "battle/bc_object11.h"
#include "effect/lib/func_801A0370.h"
#include "effect/lib/func_801A520C.h"
#include "effect/effect_095_B568.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "battle/bc_object16.h"
#include "battle/bc_object14.h"
#include "effect/lib/tint.h"
#include "effect/lib/common.h"
#include "battle/bc_object10.h"
#include "effect/effect_095.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/rotz.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "psxsdk/libetc.h"
#include "psxsdk/libc.h"
#include "battle/bc_object12.h"
#include "battle.h"
#include "peripherals/vibration.h"
#include "effect/lib/heading.h"
#include "effect/lib/func_801A29E8.h"
#include "effect/effect_095_6220.h"
#include "effect/effect_095_1DA4.h"
#include "effect/lib/rot.h"
#include "battle/bc_object1.h"

typedef struct func_801A0178_arg0 {
    /** 0x00 */ s16 *unk0;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ s16 unk26;
    /** 0x28 */ s16 unk28;
    /** 0x2A */ s16 unk2A;
    /** 0x2C */ s16 unk2C;
    /** 0x2E */ s16 unk2E;
    /** 0x30 */ s16 unk30;
    /** 0x32 */ s16 unk32;
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ s16 unk3A;
    /** 0x3C */ s16 unk3C;
    /** 0x3E */ s16 unk3E;
    /** 0x40 */ s16 unk40;
    /** 0x42 */ s16 unk42;
    /** 0x44 */ s16 unk44;
    /** 0x46 */ u8 pad46[2];
} func_801A0178_arg0;

extern func_801A0178_arg0 D_801C35C8;

extern func_801A0178_arg0 D_801C34F0;

extern func_801A0178_arg0 D_801C3610;

extern func_801A0178_arg0 D_801C3658;

extern s16 D_801C36A0[];

extern s16 D_801C36B8[];

extern EffectTintStep D_801C36C0[];

extern u8 D_801A912C[];

extern u8 D_801A92E8[];

extern u8 D_801A93C4[];

extern u8 D_801A95A0[];

extern u8 D_801D3B90[];

extern func_800BB368_out D_801C68F0;

extern func_801A0178_arg0 D_801C3538;

typedef struct {
    /** 0x00 */ POLY_GT4 unk00;
    /** 0x34 */ u8 pad34[0x3C - 0x34];
    /** 0x3C */ SVECTOR unk3C;
    /** 0x44 */ CVECTOR unk44;
    /** 0x48 */ CVECTOR unk48;
    /** 0x4C */ CVECTOR unk4C;
    /** 0x50 */ RECT unk50;
    /** 0x58 */ RECT unk58;
    /** 0x60 */ u32 unk60[3];
    /** 0x6C */ u32 unk6C[3];
    /** 0x78 */ u32 unk78[3];
    /** 0x84 */ u32 unk84[3];
    /** 0x90 */ u32 unk90[3];
    /** 0x9C */ u32 unk9C[3];
    /** 0xA8 */ u32 unkA8[3];
    /** 0xB4 */ u32 unkB4[3];
    /** 0xC0 */ s32 unkC0;
    /** 0xC4 */ s32 unkC4;
    /** 0xC8 */ s32 unkC8;
    /** 0xCC */ s16 unkCC;
    /** 0xCE */ s16 unkCE;
    /** 0xD0 */ s16 unkD0;
    /** 0xD2 */ u8 padD2[2];
} D_801D34D0_Struct; /* 0xD4 */

extern D_801D34D0_Struct D_801D34D0[];

extern SVECTOR D_801D3820[];

extern SVECTOR D_801D3980[];

extern CVECTOR D_801D3AE0[];

s32 func_801A580C(D_801D34D0_Struct *arg0);

void func_801A54BC(EffectEntity *entity, D_801D34D0_Struct *arg1, s16 arg2);

void func_801A5908(EffectEntity *entity, D_801D34D0_Struct *arg1);

void func_801A0178(func_801A0178_arg0 *arg0, SVECTOR *arg1, s16 arg2);

void func_8019ED98(s32 arg0);

void func_801A0170(void);

s32 func_801A06C8(D_801C3288_unk0 *arg0, s16 *arg1);

void func_8019F9FC(void);

extern SVECTOR D_801C3E10[];
void func_801A2FA4(EffectEntity *entity);
void func_801A3020(EffectEntity *entity);

static s32 func_801A05D0(D_801C3288_unk0 *arg0, s16 *arg1);

#define FUNC_801A05D0_END 0x7FFF

#define FUNC_801A0534_VALUE_7FFE 0x7FFE

s32 func_801A187C(EffectEntity *entity);

#define FUNC_801A4A14_FLAG_1 0x1

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 unk5[1][2];
} func_801A1C34_record;

// The task keeps four positions and four velocities from 0x6C on, where EffectEntity has separate fields.
typedef struct {
    /** 0x00 */ u8 pad0[0x6C];
    /** 0x6C */ SVECTOR unk6C[4];
    /** 0x8C */ SVECTOR unk8C[4];
} func_801A2438_arg0; /* 0xAC */

typedef struct {
    /** 0x00 */ s16 **unk0;
    /** 0x04 */ s16 **unk4;
    /** 0x08 */ s16 **unk8;
    /** 0x0C */ s16 **unkC;
} func_801A0758_arg0;

extern func_801A0758_arg0 D_801C34E0;

/**
 * The 0x534-byte task that func_8019D7E8 spawns keeps a model pointer, a word and an s16 at 0x74, 0x78 and 0x82, where
 * EffectEntity has two s16s and padding. From 0x94 to its end it is a pose buffer, where EffectEntity has an
 * attachment and other fields.
 */
typedef struct {
    /** 0x00 */ u8 pad00[0x74];
    /** 0x74 */ EffectPoseModel *unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ u8 pad7C[0x80 - 0x7C];
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x94 - 0x84];
    /** 0x94 */ s32 unk94[296];
} func_8019DABC_arg0;

static s32 func_8019D1C8(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2);

void func_8019C80C(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

s32 func_8019D860(func_801A745C_arg0 *arg0);

void func_801A1460(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801A1978_scratch;

s32 func_801A1978(func_801A1788_arg0 *arg0, func_800BB368_out *arg1, s32 arg2);

#define FUNC_801A0C50_XY(x, y) ((x) | ((y) << 16))

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u32 xy0;
    /** 0x0C */ u32 xy1;
    /** 0x10 */ u32 xy2;
    /** 0x14 */ u32 xy3;
} func_801A0C50_prim;

#define FUNC_801A08C8_XY(x, y) ((x) | ((y) << 16))

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u32 xy0;
    /** 0x0C */ u32 xy1;
    /** 0x10 */ u32 xy2;
    /** 0x14 */ u32 xy3;
} func_801A08C8_prim;

static void func_8019ED2C(s32 arg0);

void func_801A0F84(EffectEntity *entity);

static void func_801A0F64(EffectEntity *entity);

void func_801A0F0C(EffectEntity *entity);

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
} func_8019D1C8_depth;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s16 unk8[4];
    /** 0x10 */ s16 unk10[4];
} func_8019D1C8_colour;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_8019D1C8_anim;

typedef union {
    s32 *word;
    u16 *half;
    s16 *shalf;
    func_8019D1C8_colour *colour;
    func_8019D1C8_depth *depth;
    func_8019D1C8_anim *anim;
} func_8019D1C8_slot;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_8019D1C8_depthKey;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4[2];
    /** 0x08 */ s32 unk8[3];
} func_8019D1C8_animKey;

typedef union {
    s32 *word;
    u16 *half;
    func_8019D1C8_depthKey *depth;
    func_8019D1C8_animKey *anim;
} func_8019D1C8_table;

static s32 *func_8019CFBC(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5);

#define FUNC_8019CF54_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_8019CF54_arg1;

static void func_8019CF54(s32 arg0, func_8019CF54_arg1 *arg1, s32 *arg2);

#define FUNC_8019CEEC_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_8019CEEC_arg1;

static void func_8019CEEC(s32 arg0, func_8019CEEC_arg1 *arg1, s16 *arg2);

s32 func_8019FC2C(void);

s32 func_8019EF38(void);

void func_801A5408(EffectEntity *entity);

void func_801A5290(EffectEntity *entity);

void func_801A5264(EffectEntity *entity);

void func_801A5208(EffectEntity *entity);

void func_801A4960(EffectEntity *entity);

static void func_801A4A14(EffectEntity *entity);
static void func_801A4D10(EffectEntity *entity);

void func_801A474C(EffectEntity *entity);

void func_801A4738(EffectEntity *entity);

void func_801A46F8(EffectEntity *entity);

void func_801A3C38(EffectEntity *entity);

void func_801A3B14(EffectEntity *entity);

static void func_801A3B00(EffectEntity *entity);

void func_801A3AC0(EffectEntity *entity);

void func_801A3A0C(EffectEntity *entity);

void func_801A3918(EffectEntity *entity);

static void func_801A3904(EffectEntity *entity);

void func_801A38B8(EffectEntity *entity);

void func_801A3644(EffectEntity *entity);

void func_801A35EC(EffectEntity *entity);

void func_801A3570(EffectEntity *entity);

void func_801A34BC(EffectEntity *entity);

void func_801A3384(EffectEntity *entity);

static void func_801A3370(EffectEntity *entity);

void func_801A3324(EffectEntity *entity);

void func_801A2EF0(EffectEntity *entity);

void func_801A2DC4(EffectEntity *entity);

static void func_801A2DB0(EffectEntity *entity);

void func_801A2D64(EffectEntity *entity);

void func_8019E40C(EffectEntity *entity);

void func_8019E398(EffectEntity *entity);

void func_8019E36C(EffectEntity *entity);

void func_8019E300(EffectEntity *entity);

void func_801A67A8(EffectEntity *arg0);

void func_801A66E0(EffectEntity *entity);

void func_801A664C(EffectEntity *entity);

void func_801A6504(EffectEntity *entity);

void func_801A649C(EffectEntity *entity);

void func_801A63CC(EffectEntity *entity);

void func_8019EAE0(EffectEntity *arg0);

void func_8019EA88(EffectEntity *entity);

void func_8019EA30(EffectEntity *entity);

void func_8019E9F0(EffectEntity *entity);

void func_8019E9C4(EffectEntity *entity);

void func_8019E968(EffectEntity *entity);

void func_8019E8B0(EffectEntity *entity);

void func_8019E83C(EffectEntity *entity);

void func_8019E79C(EffectEntity *entity);

void func_8019E770(EffectEntity *entity);

void func_8019E704(EffectEntity *entity);

void func_8019E64C(EffectEntity *entity);

void func_8019E5D8(EffectEntity *entity);

void func_8019E558(EffectEntity *entity);

void func_8019E52C(EffectEntity *entity);

void func_8019E4C0(EffectEntity *entity);

void func_8019E248(EffectEntity *entity);

void func_8019E200(EffectEntity *entity);

void func_8019E1A4(EffectEntity *entity);

void func_8019E178(EffectEntity *entity);

void func_8019E10C(EffectEntity *entity);

void func_801A0B84(EffectEntity *entity);

void func_801A08C8(EffectEntity *entity);

void func_801A0880(EffectEntity *entity);

void func_801A0534(D_801C3288_unk0 *arg0, s16 *arg1);

void func_801A0758(func_801A0758_arg0 *arg0);

void func_801A701C(EffectEntity *entity);

void func_801A6FC0(EffectEntity *entity);

void func_801A6F44(EffectEntity *entity);

void func_801A6E9C(EffectEntity *entity);

void func_801A6E24(EffectEntity *entity);

static void func_801A6DD4(EffectEntity *entity);

void func_801A4F28(EffectEntity *entity);

void func_801A4EAC(EffectEntity *entity);

void func_801A4E3C(EffectEntity *entity);

void func_801A4650(EffectEntity *entity);

s32 func_801A40D0(EffectEntity *entity);

s32 func_801A3DC0(EffectEntity *entity);

void func_801A43A4(EffectEntity *entity);

void func_801A4268(EffectEntity *entity);

void func_801A2764(EffectEntity *entity);

void func_801A25E4(EffectEntity *entity);

void func_801A232C(EffectEntity *entity);

void func_801A29E0(EffectEntity *entity);

static void func_801A25D0(EffectEntity *entity);

void func_801A13B8(EffectEntity *entity);

void func_801A134C(EffectEntity *entity);

void func_801A12E8(EffectEntity *entity);

void func_801A1240(EffectEntity *entity);

void func_801A11F8(EffectEntity *entity);

static void func_801A119C(EffectEntity *entity);

void func_801A10F4(EffectEntity *entity);

void func_801A10AC(EffectEntity *entity);

static void func_801A1050(EffectEntity *entity);

void func_8019F714(EffectEntity *entity);

void func_8019F670(EffectEntity *entity);

void func_8019F480(EffectEntity *entity);

void func_8019F3D8(EffectEntity *entity);

void func_8019F334(EffectEntity *entity);

void func_8019F0FC(EffectEntity *entity);

void func_8019EC84(EffectEntity *entity);

void func_8019EC3C(EffectEntity *entity);

void func_8019EBA0(EffectEntity *entity);

void func_801A0C50(EffectEntity *entity);

extern func_801A0178_arg0 D_801C3580;

typedef union {
    EffectEntity entity;
    struct {
        /** 0x000 */ u8 pad0[0x30];
        /** 0x030 */ BattleEffectSlot unk30;
        /** 0x0CC */ EffectMesh unkCC;
        /** 0x0DC */ D_800F05F0_Entry unkDC;
        /** 0x110 */ u8 pad110[0x114 - 0x110];
        /** 0x114 */ VECTOR unk114;
        /** 0x124 */ SVECTOR unk124;
        /** 0x12C */ u8 pad12C[0x13E - 0x12C];
        /** 0x13E */ s16 unk13E;
    } parts;
} func_801ADED8_arg0;

void func_8019C708(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

void func_8019C80C(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    func_801A66E0_arg2 *req = (func_801A66E0_arg2 *)arg2;
    func_801A4EC0_arg0 *prim;
    u32 *ot;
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
    prim = func_800B3698(sizeof(func_801A4EC0_arg0));
    model = (s32 *)arg0[0];
    anim = (EffectVertexAnim *)((u8 *)model + model[arg1->mesh + 2]);
    prim->unk0 = (s32 *)anim;
    if (arg1->frameA == arg1->frameB) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->unk4 = (u32 *)verts;
    } else if (arg1->weight == 0) {
        if (arg1->frameA == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameA * anim->count];
        }
        prim->unk4 = (u32 *)verts;
    } else if (arg1->weight == ONE) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->unk4 = (u32 *)verts;
    } else {
        func_8019C708((EffectVertexAnim *)prim->unk0, arg1->frameA, arg1->frameB, arg1->weight, req->unk48);
        prim->unk4 = (u32 *)req->unk48;
    }
    effectMatrixSetRotZXY((SVECTOR *)arg1->rot, &m);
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
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_4000) {
        prim->unk14 = BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    } else {
        prim->unk14 = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_2000) {
        prim->unk14 |= BATTLE_EFFECT_PRIM_FLAG_UNK04 | BATTLE_EFFECT_PRIM_FLAG_UNK08;
    }
    prim->unkC = arg1->depth;
    if (prim->unkC != 0) {
        prim->unk14 |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        *(u32 *)&prim->unk8 = *(u32 *)&arg1->colour;
    }
    if (prim->unkC == 0 && req->unk44 != 0) {
        prim->unkC = req->unk44;
        prim->unk14 |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        *(u32 *)&prim->unk8 = *(u32 *)&req->unk38;
    }
    prim->unk10 = req->unk58;
    switch (req->unk56) {
    case 0:
        if (arg1->index == 0) {
            prim->unk18 = req->unk4C;
            prim->unk1A = 0;
            prim->unk1C.x = prim->unk1C.y = 0;
            prim->unk1C.w = prim->unk1C.h = 256;
            prim->unk24.x = prim->unk24.y = 0;
            prim->unk24.w = 128;
            prim->unk24.h = 256;
        } else {
            prim->unk18 = req->unk50;
            prim->unk1A = 0;
            prim->unk1C.x = prim->unk1C.y = 0;
            prim->unk1C.w = prim->unk1C.h = 256;
            prim->unk24.x = prim->unk24.y = 0;
            prim->unk24.w = 128;
            prim->unk24.h = 256;
        }
        break;
    case 1:
        prim->unk18 = req->unk4C;
        prim->unk1A = 0;
        prim->unk1C.x = prim->unk1C.y = 0;
        prim->unk1C.w = prim->unk1C.h = 256;
        prim->unk24.x = prim->unk24.y = 0;
        prim->unk24.w = 128;
        prim->unk24.h = 256;
        break;
    case 2:
        if (arg1->index == 3) {
            prim->unk18 = req->unk4C;
            prim->unk1A = 0;
            prim->unk1C.x = prim->unk1C.y = 0;
            prim->unk1C.w = prim->unk1C.h = 256;
            prim->unk24.x = prim->unk24.y = 0;
            prim->unk24.w = 128;
            prim->unk24.h = 256;
        } else {
            prim->unk18 = 0;
            prim->unk1A = 0;
            prim->unk1C.x = prim->unk1C.y = 0;
            prim->unk1C.w = prim->unk1C.h = 256;
            prim->unk24.x = prim->unk24.y = 0;
            prim->unk24.w = prim->unk24.h = 256;
        }
        break;
    default:
        prim->unk18 = 0;
        prim->unk1A = 0;
        prim->unk1C.x = prim->unk1C.y = 0;
        prim->unk1C.w = prim->unk1C.h = 256;
        prim->unk24.x = prim->unk24.y = 0;
        prim->unk24.w = prim->unk24.h = 256;
        break;
    }
    ot = D_800FA5E8->ot;
    g_effectPrimCursor = func_801A4EC0(prim, ot, 2, g_effectPrimCursor);
    if (req->unk56 == 0 && arg1->index == 0) {
        D_801C4010.vx = arg1->pos[0];
        D_801C4010.vy = arg1->pos[1];
        D_801C4010.vz = arg1->pos[2];
        D_801C4020.vx = arg1->scale[0];
        D_801C4020.vy = arg1->scale[1];
        D_801C4020.vz = arg1->scale[2];
        func_80194C34((func_801948E4_arg0 *)prim);
    }
    if (req->unk56 == 1) {
        D_801C4010.vx = arg1->pos[0];
        D_801C4010.vy = arg1->pos[1];
        D_801C4010.vz = arg1->pos[2];
        D_801C4020.vx = arg1->scale[0];
        D_801C4020.vy = arg1->scale[1];
        D_801C4020.vz = arg1->scale[2];
        func_801948E4((func_801948E4_arg0 *)prim);
    }
    func_800B36B8(sizeof(func_801A4EC0_arg0));
}

static void func_8019CD6C(EffectPoseModel *arg0, s32 *arg1, s32 arg2) {
    EffectPoseParts *parts;
    EffectPosePart *part;
    s32 *offset;
    s32 *slot;
    s32 count;
    s32 flags;
    s32 i;

    effectFillWords(arg1, 0, arg2 >> 2);
    arg1[0] = (s32)arg0;
    slot = arg1 + 2;
    parts = (EffectPoseParts *)((u8 *)arg0 + arg0->partsOffset);
    count = parts->count;
    offset = parts->offsets;
    for (i = 0; i < count; i++) {
        part = (EffectPosePart *)((u8 *)parts + *offset++);
        flags = part->flags;
        if (flags & EFFECT_POSE_ACC0) {
            slot += 9;
        } else if (flags & EFFECT_POSE_VEL0) {
            slot += 6;
        } else if (flags & EFFECT_POSE_KEY0) {
            slot += 3;
        }
        if (flags & EFFECT_POSE_ACC1) {
            slot += 9;
        } else if (flags & EFFECT_POSE_VEL1) {
            slot += 6;
        } else if (flags & EFFECT_POSE_KEY1) {
            slot += 3;
        }
        if (flags & (EFFECT_POSE_SCALE_KEY | EFFECT_POSE_SCALE_VEL |
                     EFFECT_POSE_SCALE_ACC)) {
            slot[2] = ONE << 16;
            slot[1] = ONE << 16;
            slot[0] = ONE << 16;
        }
        if (flags & EFFECT_POSE_SCALE_ACC) {
            slot += 9;
        } else if (flags & EFFECT_POSE_SCALE_VEL) {
            slot += 6;
        } else if (flags & EFFECT_POSE_SCALE_KEY) {
            slot += 3;
        }
        if (flags & EFFECT_POSE_ACC3) {
            slot += 6;
        } else if (flags & EFFECT_POSE_VEL3) {
            slot += 4;
        } else if (flags & EFFECT_POSE_KEY3) {
            slot += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            slot += 3;
        }
        if (flags & EFFECT_POSE_ANIM) {
            slot += 4;
        }
    }
}

static void func_8019CEEC(s32 arg0, func_8019CEEC_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_8019CEEC_END) {
            return;
        }
        arg1++;
        recordId = arg1->unk0;
    }
    vec = &arg1->unk4;
    arg1++;
    if (recordId == arg0) {

        *arg2++ = vec->vx;
        *arg2++ = vec->vy;
        *arg2 = vec->vz;
    }
}

static void func_8019CF54(s32 arg0, func_8019CF54_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_8019CF54_END) {
            return;
        }
        arg1++;
        recordId = arg1->unk0;
    }
    words = arg1->unk4;
    arg1++;
    if (recordId == arg0) {

        *arg2++ = *words++;
        *arg2++ = *words++;
        *arg2 = *words;
    }
}

static s32 *func_8019CFBC(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5) {
    s32 *cursor = *arg2;
    s32 *vel;
    s32 *acc;
    s32 *pos;

    if (D_801C3724 != 0) {
        if (arg0 & (EFFECT_POSE_KEY0 | EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
            pos = arg3;
            goto emit;
        }
    } else {
        if (arg0 & EFFECT_POSE_ACC0) {
            vel = arg3 + 3;
            acc = arg3 + 6;
            vel[0] += acc[0];
            vel[1] += acc[1];
            vel[2] += acc[2];
            goto move;
        }
        if (arg0 & EFFECT_POSE_VEL0) {
            vel = arg3 + 3;
move:
            arg3[0] += vel[0];
            arg3[1] += vel[1];
            arg3[2] += vel[2];
            pos = arg3;
            goto emit;
        }
        if (arg0 & EFFECT_POSE_KEY0) {
            pos = arg3;
emit:
            arg5[0] = pos[0] >> 16;
            arg5[1] = pos[1] >> 16;
            arg5[2] = pos[2] >> 16;
        }
    }
    if (arg0 & EFFECT_POSE_KEY0) {
        func_8019CF54(arg4, (func_8019CF54_arg1 *)(arg1 + *cursor++), arg3);
        arg5[0] = *arg3++ >> 16;
        arg5[1] = *arg3++ >> 16;
        arg5[2] = *arg3++ >> 16;
    } else if (arg0 & (EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_VEL0) {
        func_8019CF54(arg4, (func_8019CF54_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    } else if (arg0 & EFFECT_POSE_ACC0) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_ACC0) {
        func_8019CF54(arg4, (func_8019CF54_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    }
    *arg2 = cursor;
    return arg3;
}

static s32 func_8019D1C8(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2) {
    EffectPartPose part;
    s32 *cursor;
    EffectPoseParts *parts;
    s32 *offset;
    func_8019D1C8_table depthTab;
    func_8019D1C8_table animTab;
    u8 *entry;
    func_8019D1C8_slot slot;
    s16 *vel;
    s16 *acc;
    u16 *rgb;
    u16 frame;
    s32 count;
    s32 frames;
    u32 flags;
    s32 depthKey;
    s32 animKey;
    s32 level;
    s32 value;
    s32 limit;
    s32 i;

    parts = (EffectPoseParts *)((u8 *)arg0[0] + ((EffectPoseModel *)arg0[0])->partsOffset);
    frames = parts->unk004;
    if (arg0[1] >= frames) {
        return 0;
    }
    offset = parts->offsets;
    slot.word = arg0 + 2;
    count = parts->count;
    for (i = 0; i < count; i++) {
        effectFillWords((s32 *)&part, 0, sizeof(part) / sizeof(s32));
        entry = (u8 *)parts + *offset++;
        part.index = i;
        part.scale[2] = ONE;
        part.scale[1] = ONE;
        part.scale[0] = ONE;
        cursor = (s32 *)entry;
        part.unk004 = *cursor++;
        part.mesh = (u8)part.unk004;
        flags = *cursor++;
        slot.word = func_8019CFBC(flags, entry, &cursor, slot.word, arg0[1], part.pos);
        slot.word = func_8019CFBC(flags >> 3, entry, &cursor, slot.word, arg0[1], part.rot);
        slot.word = func_8019CFBC(flags >> 6, entry, &cursor, slot.word, arg0[1], part.scale);

        if (D_801C3724 != 0) {
            if (flags & (EFFECT_POSE_KEY3 | EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
                rgb = slot.colour->unk0;
                goto emit;
            }
        } else {
            if (flags & EFFECT_POSE_ACC3) {
                vel = slot.colour->unk8;
                acc = slot.colour->unk10;
                vel[0] += acc[0];
                vel[1] += acc[1];
                vel[2] += acc[2];
                goto ramp;
            }
            if (flags & EFFECT_POSE_VEL3) {
                vel = slot.colour->unk8;
ramp:
                rgb = slot.colour->unk0;
                level = rgb[0] + vel[0];
                if (level < 0) {
                    level = 0;
                } else if (level > 0xFFFF) {
                    level = 0xFFFF;
                }
                rgb[0] = level;
                level = rgb[1] + vel[1];
                if (level < 0) {
                    level = 0;
                } else if (level > 0xFFFF) {
                    level = 0xFFFF;
                }
                rgb[1] = level;
                level = rgb[2] + vel[2];
                if (level < 0) {
                    level = 0;
                } else if (level > 0xFFFF) {
                    level = 0xFFFF;
                }
                rgb[2] = level;
                goto emit;
            }
            if (flags & EFFECT_POSE_KEY3) {
                rgb = slot.colour->unk0;
emit:
                part.colour.r = rgb[0] >> 8;
                part.colour.g = rgb[1] >> 8;
                part.colour.b = rgb[2] >> 8;
                part.colour.cd = 0;
            }
        }
        if (flags & EFFECT_POSE_KEY3) {
            func_8019CEEC(arg0[1], (func_8019CEEC_arg1 *)(entry + *cursor++), slot.shalf);

            part.colour.r = *slot.half++ >> 8;
            part.colour.g = *slot.half++ >> 8;
            part.colour.b = *slot.half >> 8;
            part.colour.cd = 0;
            slot.word++;
        } else if (flags & (EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_VEL3) {
            func_8019CEEC(arg0[1], (func_8019CEEC_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        } else if (flags & EFFECT_POSE_ACC3) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_ACC3) {
            func_8019CEEC(arg0[1], (func_8019CEEC_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            if (D_801C3724 == 0) {
                slot.depth->unk4 += slot.depth->unk8;
                slot.depth->unk0 += slot.depth->unk4;
                if (slot.depth->unk0 < 0) {
                    slot.depth->unk0 = 0;
                } else {

                    limit = ONE << 16;
                    if (slot.depth->unk0 > limit) {
                        slot.depth->unk0 = limit;
                    }
                }
            }
            depthTab.word = (s32 *)(entry + *cursor++);

            depthKey = *depthTab.word;
            while (depthKey < arg0[1]) {
                if (depthKey == FUNC_8019CEEC_END) {

                    goto noDepthKey;
                }
                depthTab.depth++;
                depthKey = depthTab.depth->unk0;
            }
            if (depthKey == arg0[1]) {
                depthTab.word = depthTab.depth->unk4;
                value = *depthTab.word++;
                *slot.word++ = value;
                part.depth = value >> 16;
                *slot.word++ = depthTab.word[0];
                *slot.word++ = depthTab.word[1];
            } else {
noDepthKey:
                part.depth = slot.depth->unk0 >> 16;
                slot.depth++;
            }
        }
        if (flags & EFFECT_POSE_ANIM) {
            if (D_801C3724 == 0) {
                slot.anim->unk8 += slot.anim->unkC;
                slot.anim->unk4 += slot.anim->unk8;
                if (slot.anim->unk4 < 0) {
                    slot.anim->unk4 = 0;
                } else {
                    limit = ONE << 16;
                    if (slot.anim->unk4 > limit) {
                        slot.anim->unk4 = limit;
                    }
                }
            }
            animTab.word = (s32 *)(entry + *cursor++);
            animKey = *animTab.word;
            while (animKey < arg0[1]) {
                if (animKey == FUNC_8019CEEC_END) {
                    goto noAnimKey;
                }
                animTab.anim++;
                animKey = animTab.anim->unk0;
            }
            if (animKey == arg0[1]) {
                animTab.half = animTab.anim->unk4;
                frame = *animTab.half++;
                *slot.half++ = frame;
                part.frameA = frame;
                frame = *animTab.half++;
                *slot.half++ = frame;
                part.frameB = frame;
                value = *animTab.word++;
                *slot.word++ = value;
                part.weight = value >> 16;
                *slot.word++ = animTab.word[0];
                *slot.word++ = animTab.word[1];
            } else {
noAnimKey:
                part.frameA = *slot.half++;
                part.frameB = *slot.half++;
                part.weight = *slot.word >> 16;
                slot.word += 3;
            }
        }
        arg1(arg0, &part, arg2);
    }
    if (D_801C3724 == 0) {
        arg0[1]++;
    }
    return frames - arg0[1];
}

EffectEntity *func_8019D7E8(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2,
                            s16 arg3, s16 arg4, s16 arg5) {
    func_8019DABC_arg0 *task = effectSpawnTask(&D_801D33B0, arg1, sizeof(func_8019DABC_arg0), arg0);

    task->unk74 = arg2;
    task->unk78 = arg3;
    task->unk80 = arg4;
    task->unk82 = arg5;
    return (EffectEntity *)task;
}

s32 func_8019D860(func_801A745C_arg0 *arg0) {
    func_801A66E0_arg2 req;

    effectMatrixIdentity(&req.unk0);
    if (arg0->unk60.vy != 0) {
        effectMatrixRotY(&req.unk0, arg0->unk60.vy);
    }
    if (arg0->unk60.vx != 0) {
        effectMatrixRotX(&req.unk0, arg0->unk60.vx);
    }
    if (arg0->unk60.vz != 0) {
        effectMatrixRotZ(&req.unk0, arg0->unk60.vz);
    }
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801C5D40;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    return func_8019D1C8(arg0->unk94, func_8019C80C, (EffectDrawRequest *)&req);
}

void func_8019D990(func_801A745C_arg0 *arg0) {
    func_801A66E0_arg2 req;

    req.unk0 = arg0->unk30;
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801C5D40;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    func_8019D1C8(arg0->unk94, func_8019C80C, (EffectDrawRequest *)&req);
}

void func_8019DABC(EffectEntity *entity) {
    func_8019DABC_arg0 *task = (func_8019DABC_arg0 *)entity;
    func_8019C80C_arg2 req;

    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = entity->pos.vx;
    req.unk0.t[1] = entity->pos.vy;
    req.unk0.t[2] = entity->pos.vz;
    req.unk48 = D_801C5D40;
    func_8019D1C8(task->unk94, func_8019C80C, (EffectDrawRequest *)&req);
}

void func_8019DB20(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    func_8019CD6C(task->unk74, task->unk94, task->unk78);
    task->unk1C = D_801A9128->unk8;
    task->unk1C.vy = 0;
    task->unk50.vx = task->unk50.vy = task->unk50.vz = ONE;
    task->unk1C.vz -= 0x2000;
    func_8019D860(task);
    task->unk29++;
}

static void func_8019DBB4(EffectEntity *entity) {
    if (func_80190350(2) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    } else {
        // This task holds a scale, a rotation and a pose buffer in bytes where EffectEntity has other fields. The cast is
        // here because func_8019D860 only matches when its parameter already has the task's type.
        func_8019D860((func_801A745C_arg0 *)entity);
    }
}

void func_8019DC0C(EffectEntity *entity) {
}

s32 func_8019DC14(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;
    EffectHandler handlers[3] = { func_8019DB20, func_8019DBB4, func_8019DC0C };

    handlers[entity->pc](entity);
    task->unk8C = (task->unk8C + 4) & 0x7F;
    task->unk90 = (task->unk90 - 6) & 0x7F;
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_8019DCD4(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    func_8019CD6C(task->unk74, task->unk94, task->unk78);
    task->unk1C = D_801A9128->unk8;
    task->unk1C.vy = 0;
    task->unk50.vx = task->unk50.vy = task->unk50.vz = ONE;
    task->unk1C.vz -= 0x1000;
    func_8019D860(task);
    task->unk29++;
}

static void func_8019DD68(EffectEntity *entity) {
    if (func_80190350(3) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    } else {
        // This task holds a scale, a rotation and a pose buffer in bytes where EffectEntity has other fields. The cast is
        // here because func_8019D860 only matches when its parameter already has the task's type.
        func_8019D860((func_801A745C_arg0 *)entity);
    }
}

void func_8019DDC0(EffectEntity *entity) {
}

s32 func_8019DDC8(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;
    EffectHandler handlers[3] = { func_8019DCD4, func_8019DD68, func_8019DDC0 };

    handlers[entity->pc](entity);
    task->unk8C = (task->unk8C - 4) & 0x7F;
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_8019DE78(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    func_8019CD6C(task->unk74, task->unk94, task->unk78);
    task->unk1C.vx = 0;
    task->unk1C.vy = 0;
    task->unk1C.vz = 0;
    task->unk50.vz = 0x1000;
    task->unk50.vy = 0x1000;
    task->unk50.vx = 0x1000;
    func_8019D860(task);
    task->unk29++;
}

void func_8019DEE0(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    if (func_8019D860(task) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    } else if (func_80190350(5) != 0) {
        entity->pc++;
    }
}

void func_8019DF4C(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    task->unk7C += 0x100;
    if (task->unk7C >= 0x800) {
        task->unk7C = 0x800;
    }
    if (func_8019D860(task) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    } else if (func_80190350(8) != 0) {
        entity->pc++;
    }
}

void func_8019DFDC(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    if (func_8019D860(task) != 0) {
        task->unk7C += 0x100;
        if (task->unk7C < ONE) {
            return;
        }
        task->unk7C = ONE;
    }
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_8019E044(EffectEntity *entity) {
}

s32 func_8019E04C(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;
    EffectHandler handlers[5] = { func_8019DE78, func_8019DEE0, func_8019DF4C,
                                  func_8019DFDC, func_8019E044 };

    handlers[entity->pc](entity);
    task->unk8C = (task->unk8C - 1) & 0x7F;
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_8019E10C(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    func_8019CD6C(task->unk74, task->unk94, task->unk78);
    task->unk1C.vy = -0x800;
    task->unk1C.vz = 0xCC0;
    task->unk50.vz = 0x3000;
    task->unk50.vy = 0x3000;
    task->unk50.vx = 0x3000;
    task->unk1C.vx = 0;
    task->unk88 = -0x80;
    task->unk29++;
}

void func_8019E178(EffectEntity *entity) {
    if (entity->unk024 >= 24) {
        entity->pc++;
    }
}

void func_8019E1A4(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    if (func_80190350(4) != 0) {
        task->unk1C.vy = -0x400;
        task->unk50.vx = task->unk50.vy = task->unk50.vz = 0x600;
        entity->pc++;
    }
    func_8019D860((func_801A745C_arg0 *)entity);
}

void func_8019E200(EffectEntity *entity) {
    if (func_8019D860((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_8019E248(EffectEntity *entity) {
}

s32 func_8019E250(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_8019E10C, func_8019E178, func_8019E1A4,
                                  func_8019E200, func_8019E248 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_8019E300(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    func_8019CD6C(task->unk74, task->unk94, task->unk78);
    task->unk1C.vy = -0x400;
    task->unk1C.vz = 0xCC0;
    task->unk50.vz = 0x600;
    task->unk50.vy = 0x600;
    task->unk50.vx = 0x600;
    task->unk1C.vx = 0;
    task->unk88 = -0x80;
    task->unk29++;
}

void func_8019E36C(EffectEntity *entity) {
    if (entity->unk024 >= 50) {
        entity->pc++;
    }
}

void func_8019E398(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    task->unk60.vy = (effectMatrixHeading(&D_800F02C8) + 0x800) & 0xFFF;
    if (func_80190350(5) != 0 || func_8019D860(task) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_8019E40C(EffectEntity *entity) {
}

s32 func_8019E414(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_8019E300, func_8019E36C, func_8019E398,
                                  func_8019E40C };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_8019E4C0(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    func_8019CD6C(task->unk74, task->unk94, task->unk78);
    task->unk1C.vy = -0x400;
    task->unk1C.vz = 0xCC0;
    task->unk50.vz = 0x600;
    task->unk50.vy = 0x600;
    task->unk50.vx = 0x600;
    task->unk1C.vx = 0;
    task->unk88 = -0x80;
    task->unk29++;
}

void func_8019E52C(EffectEntity *entity) {
    if (entity->unk024 >= 80) {
        entity->pc++;
    }
}

void func_8019E558(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    task->unk60.vy = (effectMatrixHeading(&D_800F02C8) + 0x800) & 0xFFF;
    if (func_80190350(5) != 0) {
        task->unk1C.vx = 0;
        task->unk1C.vy = -0x800;
        task->unk1C.vz = 0xCC0;
        task->unk50.vx = task->unk50.vy = task->unk50.vz = ONE;
        entity->pc++;
    }
    func_8019D860((func_801A745C_arg0 *)entity);
}

void func_8019E5D8(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    task->unk60.vy = (effectMatrixHeading(&D_800F02C8) + 0x800) & 0xFFF;
    if (func_80190350(6) != 0 || func_8019D860(task) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_8019E64C(EffectEntity *entity) {
}

s32 func_8019E654(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_8019E4C0, func_8019E52C, func_8019E558,
                                  func_8019E5D8, func_8019E64C };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_8019E704(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    func_8019CD6C(task->unk74, task->unk94, task->unk78);
    task->unk1C.vy = -0x800;
    task->unk1C.vz = 0xCC0;
    task->unk50.vz = 0x1000;
    task->unk50.vy = 0x1000;
    task->unk50.vx = 0x1000;
    task->unk1C.vx = 0;
    task->unk88 = -0x80;
    task->unk29++;
}

void func_8019E770(EffectEntity *entity) {
    if (entity->unk024 >= 130) {
        entity->pc++;
    }
}

void func_8019E79C(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    task->unk60.vy = (effectMatrixHeading(&D_800F02C8) + 0x800) & 0xFFF;
    if (func_80190350(6) != 0) {
        task->unk1C = D_801A9128->unk8;
        task->unk1C.vy = -0x600;
        task->unk50.vx = task->unk50.vy = task->unk50.vz = 0x2000;
        entity->pc++;
    }
    func_8019D860((func_801A745C_arg0 *)entity);
}

void func_8019E83C(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    task->unk60.vy = (effectMatrixHeading(&D_800F02C8) + 0x800) & 0xFFF;
    if (func_80190350(9) != 0 || func_8019D860(task) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_8019E8B0(EffectEntity *entity) {
}

s32 func_8019E8B8(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_8019E704, func_8019E770, func_8019E79C,
                                  func_8019E83C, func_8019E8B0 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_8019E968(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    func_8019CD6C(task->unk74, task->unk94, task->unk78);
    task->unk1C.vx = 0;
    task->unk1C.vy = 0;
    task->unk1C.vz = 0;
    task->unk50.vx = task->unk50.vy = task->unk50.vz = ONE;
    task->unk29++;
}

void func_8019E9C4(EffectEntity *entity) {
    if (entity->unk024 >= 30) {
        entity->pc++;
    }
}

void func_8019E9F0(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    if (func_8019D860(task) == 0) {
        task->unk29++;
    }
}

void func_8019EA30(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    if (task->unk24 >= 0x89) {
        func_8019CD6C(task->unk74, task->unk94, task->unk78);
        task->unk29++;
    }
}

void func_8019EA88(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    if (func_8019D860(task) == 0 || func_80190350(6) != 0) {
        task->flags |= EFFECT_FLAG_STOP;
        task->unk29++;
    }
}

void func_8019EAE0(EffectEntity *arg0) {
}

s32 func_8019EAE8(EffectEntity *arg0) {
    EffectHandler handlers[6] = {
        func_8019E968, func_8019E9C4, func_8019E9F0, func_8019EA30,
        func_8019EA88, func_8019EAE0
    };

    handlers[arg0->pc](arg0);
    arg0->unk024++;
    if (arg0->flags & EFFECT_FLAG_STOP) {
        if (arg0->wait != 0) {
            return 0;
        }
        effectReleaseWait(arg0);
        return 2;
    }
    return 0;
}

void func_8019EBA0(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;
    BattleEffectSlot *slot = &D_800EF2D0[task->unk2D];

    func_8019CD6C(task->unk74, task->unk94, task->unk78);
    func_800B3960(slot, 0xF1, 0, &task->unk1C);
    task->unk50.vx = task->unk50.vy = task->unk50.vz = ONE;
    func_8019D860(task);
    task->unk29++;
}

void func_8019EC3C(EffectEntity *entity) {
    if (func_8019D860((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_8019EC84(EffectEntity *entity) {
}

s32 func_8019EC8C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019EBA0, func_8019EC3C, func_8019EC84 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

static void func_8019ED2C(s32 arg0) {
    if (arg0 == 0) {
        if (D_801C3720 == 1) {
            D_801C3720 = 0;
            D_801C3724 = 0;
            func_800C5338(0);
        }
    } else if (D_801C3720 == 0) {
        D_801C3720 = 1;
        D_801C3724 = 1;
        func_800C5338(1);
    }
}

void func_8019ED98(s32 arg0) {
    if (arg0 == 0) {
        if (D_801C3720 == 1) {
            D_801C3720 = 0;
            D_801C3724 = 0;
        }
    } else if (D_801C3720 == 0) {
        D_801C3720 = 1;
        D_801C3724 = 1;
    }
}

void func_8019EDE0(s32 arg0) {
    func_800BB084(D_801C38B0->unkC);
    D_801C38AC->unk164 = 0;
}

void func_8019EE14(s32 arg0) {
    D_801C38AC->unk100 += D_801C38B0->unk8;
    D_801C38AC->unk164 = 0;
}

void func_8019EE3C(s32 arg0) {
    func_800C49A8(D_801C38B0->unkC, &D_801C38AC->unk16A);
    D_801C38AC->unk164 = 0;
}

void func_8019EE84(s32 arg0) {
    D_801C38AC->unk100 += D_801C38B0->unk8;
    D_801C38AC->unk16A = 1;
    D_801C38AC->unk164 = 0;
}

void func_8019EEB8(s32 arg0) {
    D_801C38AC->unk164 = 0;
}

void func_8019EEC8(s32 arg0) {
    D_801C38AC->unk164 = 0;
}

void func_8019EED8(s32 arg0) {
    D_801C38AC->unk164 = 0;
}

void func_8019EEE8(s32 arg0) {
    D_801C38AC->unk164 = 0;
}

void func_8019EEF8(s32 arg0) {
    D_801C38AC->unk164 = 0;
}

void func_8019EF08(s32 arg0) {
    D_801C38AC->unk164 = 0;
}

void func_8019EF18(s32 arg0) {
    D_801C38AC->unk164 = 0;
}

void func_8019EF28(s32 arg0) {
    D_801C38AC->unk164 = 0;
}

s32 func_8019EF38(void) {
    if (D_801C38AC->unk166 != 0) {
        return 0;
    }
    if (D_801C38B0->unk0 != 0) {
        return 0;
    }
    D_801C38AC->unk166 = 1;
    D_801C38B0++;
    return 1;
}

void func_8019EF8C(void) {
    D_801C38B0 = D_801C3108;
    D_801C38AC = &D_801C3740;
    effectZeroWords(D_801C38AC, sizeof(D_801C38AC_Struct));
    D_801C38AC->unk100 = D_801C3730;
    D_801C3730 += 0xA000;
    D_801C38AC->unk114.ptr[0] = PSX_RAM(u8, 0x801D6000);
    D_801C38AC->unk114.ptr[1] = PSX_RAM(u8, 0x801D6000);
    D_801C38AC->unk114.ptr[2] = PSX_RAM(u8, 0x801D6000);
    D_801C38AC->unk114.ptr[3] = PSX_RAM(u8, 0x801D6000);
    D_801C38AC->unk104.ptr[0] = PSX_RAM(u8, 0x801D6000);
    D_801C38AC->unk104.ptr[1] = PSX_RAM(u8, 0x801E4CAC);
    D_801C38AC->unk104.ptr[2] = PSX_RAM(u8, 0x801F6000);
    D_801C38AC->unk104.ptr[3] = PSX_RAM(u8, 0x801D6000);
    D_801C38AC->unk124.ptr[0] = PSX_RAM(u8, 0x801D6000);
    D_801C38AC->unk124.ptr[1] = PSX_RAM(u8, 0x801F6000);
    D_801C38AC->unk124.ptr[2] = PSX_RAM(u8, 0x801E60E0);
    D_801C38AC->unk124.ptr[3] = PSX_RAM(u8, 0x801F0F18);
    D_801C38AC->unk124.ptr[4] = PSX_RAM(u8, 0x801F21E8);
    D_801C38AC->unk124.ptr[5] = PSX_RAM(u8, 0x801F34B8);
    D_801C38AC->unk124.ptr[6] = PSX_RAM(u8, 0x801F69A4);
    D_801C38AC->unk124.ptr[7] = PSX_RAM(u8, 0x801D6000);
    D_801C38AC->unk144.ptr[0] = PSX_RAM(u8, 0x801E5F40);
    D_801C38AC->unk144.ptr[1] = PSX_RAM(u8, 0x801E6010);
    D_801C38AC->unk144.ptr[2] = PSX_RAM(u8, 0x801D6000);
    D_801C38AC->unk144.ptr[3] = PSX_RAM(u8, 0x801D6000);
    D_801C38AC->unk144.ptr[4] = PSX_RAM(u8, 0x801D6000);
    D_801C38AC->unk144.ptr[5] = PSX_RAM(u8, 0x801D6000);
    D_801C38AC->unk144.ptr[6] = PSX_RAM(u8, 0x801D6000);
    D_801C38AC->unk144.ptr[7] = PSX_RAM(u8, 0x801D6000);
    D_801C38AC->unk164 = 0;
    D_801C38AC->unk166 = 0;
}

static void func_8019F0A8(void) {
    D_801C38AC->unk0[D_801C38AC->unk168] = D_801C38B0->unkC;
    D_801C38AC->unk80[D_801C38AC->unk168] = D_801C38B0->unkC + D_801C38B0->unk8;
    D_801C38AC->unk168++;
}

void func_8019F0FC(EffectEntity *entity) {
    switch (D_801C38B0->unk0) {
    case 0:
        D_801C38AC->unk166 = 0;
        break;
    case 1:
        D_801C38AC->unk164 = 1;
        D_801C38B0->unkC = D_801C38AC->unk100;
        func_8009B5C4(D_801C38B0->unk2, D_801C38B0->unkC, 0, func_8019EDE0);
        entity->pc++;
        break;
    case 2:
        D_801C38AC->unk164 = 1;
        D_801C38B0->unkC = D_801C38AC->unk104.ptr[D_801C38B0->unk4];
        func_8009B5C4(D_801C38B0->unk2, D_801C38B0->unkC, 0, func_8019EEB8);
        func_8019F0A8();
        entity->pc++;
        break;
    case 3:
        D_801C38AC->unk164 = 1;
        D_801C38B0->unkC = D_801C38AC->unk124.ptr[D_801C38B0->unk4];
        func_8009B5C4(D_801C38B0->unk2, D_801C38B0->unkC, 0, func_8019EED8);
        func_8019F0A8();
        entity->pc++;
        break;
    case 4:
        D_801C38AC->unk164 = 1;
        D_801C38B0->unkC = D_801C38AC->unk144.ptr[D_801C38B0->unk4];
        func_8009B5C4(D_801C38B0->unk2, D_801C38B0->unkC, 0, func_8019EEF8);
        func_8019F0A8();
        entity->pc++;
        break;
    case 5:
        D_801C38AC->unk164 = 1;
        D_801C38B0->unkC = D_801C38AC->unk114.ptr[D_801C38B0->unk4];
        func_8009B5C4(D_801C38B0->unk2, D_801C38B0->unkC, 0, func_8019EF18);
        func_8019F0A8();
        entity->pc++;
        break;
    case 6:
        D_801C38AC->unk164 = 1;
        D_801C38B0->unkC = D_801C38AC->unk100;
        func_8009B5C4(D_801C38B0->unk2, D_801C38B0->unkC, 0, func_8019EE3C);
        entity->pc++;
        break;
    case 0xFF:
        D_801C38AC->unk166 = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        break;
    }
}

void func_8019F334(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801C38B0->unk0 == 6) {
        if (D_801C38AC->unk164 == 0 && D_801C38AC->unk16A != 0) {
            D_801C38AC->unk16A = 0;
            D_801C38B0++;
            entity->pc--;
        }
    } else if (D_801C38AC->unk164 == 0) {
        D_801C38B0++;
        entity->pc--;
    }
}

void func_8019F3D8(EffectEntity *entity) {
}

s32 func_8019F3E0(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019F0FC, func_8019F334, func_8019F3D8 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_8019F480(EffectEntity *entity) {
    switch (D_801C38B0->unk0) {
    case 0:
        D_801C38B0++;
        D_801C38AC->unk166 = 1;
        break;
    case 1:
        D_801C38AC->unk164 = 1;
        D_801C38B0->unkC = D_801C38AC->unk100;
        func_8009B5C4(D_801C38B0->unk2, D_801C38B0->unkC, 0, func_8019EE14);
        entity->pc++;
        break;
    case 2:
        D_801C38AC->unk164 = 1;
        D_801C38B0->unkC = D_801C38AC->unk104.ptr[D_801C38B0->unk4];
        func_8009B5C4(D_801C38B0->unk2, D_801C38B0->unkC, 0, func_8019EEC8);
        entity->pc++;
        break;
    case 3:
        D_801C38AC->unk164 = 1;
        D_801C38B0->unkC = D_801C38AC->unk124.ptr[D_801C38B0->unk4];
        func_8009B5C4(D_801C38B0->unk2, D_801C38B0->unkC, 0, func_8019EEE8);
        entity->pc++;
        break;
    case 4:
        D_801C38AC->unk164 = 1;
        D_801C38B0->unkC = D_801C38AC->unk144.ptr[D_801C38B0->unk4];
        func_8009B5C4(D_801C38B0->unk2, D_801C38B0->unkC, 0, func_8019EF08);
        entity->pc++;
        break;
    case 5:
        D_801C38AC->unk164 = 1;
        D_801C38B0->unkC = D_801C38AC->unk114.ptr[D_801C38B0->unk4];
        func_8009B5C4(D_801C38B0->unk2, D_801C38B0->unkC, 0, func_8019EF28);
        entity->pc++;
        break;
    case 6:
        D_801C38AC->unk164 = 1;
        D_801C38B0->unkC = D_801C38AC->unk100;
        func_8009B5C4(D_801C38B0->unk2, D_801C38B0->unkC, 0, func_8019EE84);
        entity->pc++;
        break;
    case 0xFF:
        D_801C38AC->unk166 = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        break;
    }
}

void func_8019F670(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801C38B0->unk0 == 6) {
        if (D_801C38AC->unk164 == 0 && D_801C38AC->unk16A != 0) {
            D_801C38AC->unk16A = 0;
            D_801C38B0++;
            entity->pc--;
        }
    } else if (D_801C38AC->unk164 == 0) {
        D_801C38B0++;
        entity->pc--;
    }
}

void func_8019F714(EffectEntity *entity) {
}

static s32 func_8019F71C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019F480, func_8019F670, func_8019F714 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_8019F7BC(void) {
    s32 count;
    s32 i;

    effectTextInit();
    count = D_801C38AC->unk168;
    if (count > 16) {
        count = 16;
    }
    for (i = 0; i < count; i++) {
        // The two pointer arrays are passed as 32-bit values.
        effectTextHex((u32)D_801C38AC->unk0[i]);
        effectTextHex((u32)D_801C38AC->unk80[i]);
        effectTextNewline();
    }
}

static void func_8019F86C(SVECTOR *arg0) {
    MATRIX unused;
    DVECTOR sxy;
    u32 *ot = D_800FA5E8->ot;
    LINE_F2 *line;

    gte_SetTransMatrix(&D_800F02C8);
    gte_SetRotMatrix(&D_800F02C8);
    gte_ldv0(arg0);
    gte_rtps();
    gte_stsxy(&sxy);
    line = g_effectPrimCursor;
    setLineF2(line);
    setRGB0(line, 0, 255, 0);
    setXY2(line, sxy.vx - 8, sxy.vy - 8, sxy.vx + 8, sxy.vy + 8);
    AddPrim(ot, line);
    line++;
    setLineF2(line);
    setRGB0(line, 0, 255, 0);
    setXY2(line, sxy.vx + 8, sxy.vy - 8, sxy.vx - 8, sxy.vy + 8);
    AddPrim(ot, line);
    line++;
    g_effectPrimCursor = line;
}

void func_8019F9FC(void) {
    MATRIX mtx;
    SVECTOR offset;
    SVECTOR moved;
    SVECTOR pos;

    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, D_801C3288->unkDA);
    effectMatrixRotX(&mtx, D_801C3288->unkD8);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = D_801C3288->unkDE;
    gte_SetRotMatrix(&mtx);
    gte_ldv0(&offset);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stsv(&moved);
    switch (D_801C3288->unkCE) {
    case 0:
        pos.vx = D_801C3288->unk5C.vx + moved.vx;
        pos.vy = D_801C3288->unk5C.vy + moved.vy;
        pos.vz = D_801C3288->unk5C.vz + moved.vz;
        D_801C3288->unk54 = pos;
        break;
    case 1:
        pos.vx = D_801C3288->unk54.vx + moved.vx;
        pos.vy = D_801C3288->unk54.vy + moved.vy;
        pos.vz = D_801C3288->unk54.vz + moved.vz;
        D_801C3288->unk5C.vx = pos.vx + moved.vx;
        D_801C3288->unk5C.vy = pos.vy + moved.vy;
        D_801C3288->unk5C.vz = pos.vz + moved.vz;
        break;
    }
    D_800E3D78 = D_801C3288->unk5C;
    D_800E3D70 = pos;
    D_800FA500 = D_801C3288->unkE0;
    D_800F02A0 = D_801C3288->unkDC;
}

s32 func_8019FC2C(void) {
    s32 result = 0;

    D_801C3288->unkE2 = D_801C3288->unkE2 + 1;
    if (D_801C3288->unk50 == NULL) {
        D_801C3288->unkD2 = D_801C3288->unkD2 + D_801C3288->unkD4;
        if (D_801C3288->unkD4 > 0) {
            if (D_801C3288->unkD6 < D_801C3288->unkD2) {
                D_801C3288->unkD2 = D_801C3288->unkD6;
            }
        } else if (D_801C3288->unkD4 < 0) {
            if (D_801C3288->unkD2 < D_801C3288->unkD6) {
                D_801C3288->unkD2 = D_801C3288->unkD6;
            }
        }
        D_801C3288->unkD0 = D_801C3288->unkD0 + D_801C3288->unkD2;
    } else {
        D_801C3288->unkD0 = *D_801C3288->unk50;
        if (D_801C3288->unkD0 != 0x1000) {
            D_801C3288->unk50++;
        }
    }
    if (D_801C3288->unkD0 >= 0x1000) {
        D_801C3288->unkD0 = 0x1000;
        result = 1;
    }
    if (D_801C3288->unkB4 == 0) {
        s16 a = D_801C3288->unkC2;
        s16 b = D_801C3288->unkC4;
        if (a > b) {
            b += 0x1000;
        }
        D_801C3288->unkD8 = (a + (b - a) * D_801C3288->unkD0 / 4096) & 0xFFF;
    } else {
        s16 a = D_801C3288->unkC2;
        s16 b = D_801C3288->unkC4;
        if (a < b) {
            a += 0x1000;
        }
        D_801C3288->unkD8 = (a + (b - a) * D_801C3288->unkD0 / 4096) & 0xFFF;
    }
    switch (D_801C3288->unkB6) {
    case 0:
        {
            s16 a = D_801C3288->unkC6;
            s16 b = D_801C3288->unkC8;
            if (a > b) {
                b += 0x1000;
            }
            D_801C3288->unkDA = (a + (b - a) * D_801C3288->unkD0 / 4096) & 0xFFF;
        }
        break;
    case 1:
        {
            s16 a = D_801C3288->unkC6;
            s16 b = D_801C3288->unkC8;
            if (a < b) {
                a += 0x1000;
            }
            D_801C3288->unkDA = (a + (b - a) * D_801C3288->unkD0 / 4096) & 0xFFF;
        }
        break;
    case 2:
        // the match needs this empty case
        break;
    }
    if (D_801C3288->unkB8 == 0) {
        s16 a = D_801C3288->unkCA;
        s16 b = D_801C3288->unkCC;
        if (a > b) {
            b += 0x1000;
        }
        D_801C3288->unkDC = (a + (b - a) * D_801C3288->unkD0 / 4096) & 0xFFF;
    } else {
        s16 a = D_801C3288->unkCA;
        s16 b = D_801C3288->unkCC;
        if (a < b) {
            a += 0x1000;
        }
        D_801C3288->unkDC = (a + (b - a) * D_801C3288->unkD0 / 4096) & 0xFFF;
    }
    D_801C3288->unkE0 = D_801C3288->unkBA + (D_801C3288->unkBC - D_801C3288->unkBA) * D_801C3288->unkD0 / 4096;
    D_801C3288->unkDE = D_801C3288->unkBE + (D_801C3288->unkC0 - D_801C3288->unkBE) * D_801C3288->unkD0 / 4096;
    switch (D_801C3288->unkCE) {
    case 0:
        D_801C3288->unk5C.vx = D_801C3288->unk64.vx + (D_801C3288->unk6C.vx - D_801C3288->unk64.vx) * D_801C3288->unkD0 / 4096;
        D_801C3288->unk5C.vy = D_801C3288->unk64.vy + (D_801C3288->unk6C.vy - D_801C3288->unk64.vy) * D_801C3288->unkD0 / 4096;
        D_801C3288->unk5C.vz = D_801C3288->unk64.vz + (D_801C3288->unk6C.vz - D_801C3288->unk64.vz) * D_801C3288->unkD0 / 4096;
        break;
    case 1:
        D_801C3288->unk54.vx = D_801C3288->unk74.vx + (D_801C3288->unk7C.vx - D_801C3288->unk74.vx) * D_801C3288->unkD0 / 4096;
        D_801C3288->unk54.vy = D_801C3288->unk74.vy + (D_801C3288->unk7C.vy - D_801C3288->unk74.vy) * D_801C3288->unkD0 / 4096;
        D_801C3288->unk54.vz = D_801C3288->unk74.vz + (D_801C3288->unk7C.vz - D_801C3288->unk74.vz) * D_801C3288->unkD0 / 4096;
        break;
    }
    func_8019F9FC();
    return result;
}

void func_801A0148(void) {
    effectZeroWords(D_801C3288, sizeof(D_801C3288_Struct));
}

void func_801A0170(void) {
}

void func_801A0178(func_801A0178_arg0 *arg0, SVECTOR *arg1, s16 arg2) {
    MATRIX mtx;
    SVECTOR out;

    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, D_801C3288->unkE8);
    D_801C3288->unkAC = arg0;
    D_801C3288->unkE2 = 0;
    D_801C3288->unkD0 = 0;
    D_801C3288->unk50 = arg0->unk0;
    D_801C3288->unkA4 = *arg1;
    switch (arg2) {
    case 0:
        D_801C3288->unkC2 = arg0->unk2A;
        D_801C3288->unkC6 = arg0->unk2E;
        D_801C3288->unkCA = arg0->unk32;
        D_801C3288->unkBA = arg0->unk36;
        D_801C3288->unkBE = arg0->unk26;
        break;
    case 1:
        D_801C3288->unkC2 = D_801C3288->unkD8;
        D_801C3288->unkC6 = D_801C3288->unkDA;
        D_801C3288->unkCA = D_801C3288->unkDC;
        D_801C3288->unkBA = D_801C3288->unkE0;
        D_801C3288->unkBE = D_801C3288->unkDE;
        break;
    }
    D_801C3288->unkD2 = arg0->unk3A;
    D_801C3288->unkD4 = arg0->unk3C;
    D_801C3288->unkD6 = arg0->unk3E;
    D_801C3288->unkCE = arg0->unk24;
    D_801C3288->unkC4 = arg0->unk2C;
    D_801C3288->unkC8 = arg0->unk30;
    D_801C3288->unkCC = arg0->unk34;
    D_801C3288->unkB4 = arg0->unk40;
    D_801C3288->unkB6 = arg0->unk42;
    D_801C3288->unkB8 = arg0->unk44;
    D_801C3288->unkBC = arg0->unk38;
    D_801C3288->unkC0 = arg0->unk28;
    D_801C3288->unkC6 = (D_801C3288->unkC6 + D_801C3288->unkE8) & 0xFFF;
    D_801C3288->unkC8 = (D_801C3288->unkC8 + D_801C3288->unkE8) & 0xFFF;
    switch (D_801C3288->unkCE) {
    case 0:
        D_801C3288->unk64 = D_801C3288->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk4, &out);
        D_801C3288->unk64.vx += out.vx;
        D_801C3288->unk64.vy += out.vy;
        D_801C3288->unk64.vz += out.vz;
        D_801C3288->unk6C = D_801C3288->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unkC, &out);
        D_801C3288->unk6C.vx += out.vx;
        D_801C3288->unk6C.vy += out.vy;
        D_801C3288->unk6C.vz += out.vz;
        break;
    case 1:
        D_801C3288->unk74 = D_801C3288->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk14, &out);
        D_801C3288->unk74.vx += out.vx;
        D_801C3288->unk74.vy += out.vy;
        D_801C3288->unk74.vz += out.vz;
        D_801C3288->unk7C = D_801C3288->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk1C, &out);
        D_801C3288->unk7C.vx += out.vx;
        D_801C3288->unk7C.vy += out.vy;
        D_801C3288->unk7C.vz += out.vz;
        break;
    }
    func_8019FC2C();
}

void func_801A0534(D_801C3288_unk0 *arg0, s16 *arg1) {
    s16 *data = *arg0->unk0;
    s16 value = *data++;
    arg0->unk8 = value;
    switch (value) {
    case 0:
        break;
    case 1:
        if (*data == FUNC_801A0534_VALUE_7FFE) {
            arg0->unkA = *arg1;
        } else {
            arg0->unkA = *data;
        }
        data++;
        arg0->unkC = *data++;
        break;
    case 2:
        arg0->unk10 = *data++;
        break;
    }
    arg0->unk4 = data;
}

static s32 func_801A05D0(D_801C3288_unk0 *arg0, s16 *arg1) {
    s16 value;
    s16 base;

    switch (arg0->unk8) {
    case 0:
        value = *arg0->unk4;
        if (value == FUNC_801A05D0_END) {
            return 1;
        }
        arg0->unkE = value;
        *arg1 = value;
        arg0->unk4++;
        break;
    case 1:
        value = *arg0->unk4;
        if (value == FUNC_801A05D0_END) {
            return 1;
        }
        arg0->unk4++;
        base = arg0->unkA;
        value = base + (arg0->unkC - base) * value / 4096;
        arg0->unkE = value;
        *arg1 = value;
        break;
    case 2:
        if (D_801C3288->unkE6 >= arg0->unk10) {
            return 1;
        }
        break;
    }
    return 0;
}

s32 func_801A06C8(D_801C3288_unk0 *arg0, s16 *arg1) {
    if (arg0->unk0[0] == NULL) {
        return 1;
    }
    if (func_801A05D0(arg0, arg1) != 1) {
        return 0;
    }
    arg0->unk0++;
    if (arg0->unk0[0] != NULL) {
        func_801A0534(arg0, arg1);
        return 0;
    }
    return 1;
}

void func_801A0758(func_801A0758_arg0 *arg0) {
    D_801C3288->unkE6 = 0;
    D_801C3288->unk0[0].unk0 = arg0->unk0;
    D_801C3288->unk0[1].unk0 = arg0->unk4;
    D_801C3288->unk0[2].unk0 = arg0->unk8;
    D_801C3288->unk0[3].unk0 = arg0->unkC;
    func_801A0534(&D_801C3288->unk0[0], &D_801C3288->unk5C.vy);
    func_801A0534(&D_801C3288->unk0[1], &D_801C3288->unkDE);
    func_801A0534(&D_801C3288->unk0[2], &D_801C3288->unkD8);
    func_801A0534(&D_801C3288->unk0[3], &D_801C3288->unkDA);
}

void func_801A07F8(void) {
    func_801A06C8(&D_801C3288->unk0[0], &D_801C3288->unk5C.vy);
    func_801A06C8(&D_801C3288->unk0[1], &D_801C3288->unkDE);
    func_801A06C8(&D_801C3288->unk0[2], &D_801C3288->unkD8);
    func_801A06C8(&D_801C3288->unk0[3], &D_801C3288->unkDA);
    D_801C3288->unkE6++;
    func_8019F9FC();
}

void func_801A0880(EffectEntity *entity) {
    if (D_801C3720 == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

void func_801A08C8(EffectEntity *entity) {
    func_801A08C8_arg0 *script = (func_801A08C8_arg0 *)entity;
    EffectTintStep *steps = script->unk34;
    EffectTintStep step = steps[script->unk3A];
    s32 draw = 1;

    if (step.op == 0xFF) {
        script->flags |= EFFECT_FLAG_STOP;
        draw = 0;
    } else if (step.op == 0xFE) {
        if (script->unk24 >= step.b && D_801C3720 == 0) {
            script->unk3A++;
            script->unk30.step = steps[script->unk3A];
        }
    } else {
        script->unk30.step = steps[script->unk3A];
        if (D_801C3720 == 0) {
            script->unk3A++;
        }
    }
    if (draw == 1) {
        u32 *ot = &D_800FA5E8->frontOT[2];
        func_801A08C8_prim *quad = g_effectPrimCursor;
        DR_MODE *mode;

        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A08C8_XY(0, 0);
        quad->xy1 = FUNC_801A08C8_XY(160, 0);
        quad->xy2 = FUNC_801A08C8_XY(0, 120);
        quad->xy3 = FUNC_801A08C8_XY(160, 120);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A08C8_XY(160, 0);
        quad->xy1 = FUNC_801A08C8_XY(320, 0);
        quad->xy2 = FUNC_801A08C8_XY(160, 120);
        quad->xy3 = FUNC_801A08C8_XY(320, 120);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A08C8_XY(0, 120);
        quad->xy1 = FUNC_801A08C8_XY(160, 120);
        quad->xy2 = FUNC_801A08C8_XY(0, 240);
        quad->xy3 = FUNC_801A08C8_XY(160, 240);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A08C8_XY(160, 120);
        quad->xy1 = FUNC_801A08C8_XY(320, 120);
        quad->xy2 = FUNC_801A08C8_XY(160, 240);
        quad->xy3 = FUNC_801A08C8_XY(320, 240);
        AddPrim(ot, quad);
        quad++;
        mode = (DR_MODE *)quad;
        SetDrawMode(mode, 0, 0, GetTPage(0, 1, 640, 0), NULL);
        AddPrim(ot, mode);
        g_effectPrimCursor = (mode + 1);
    }
}

void func_801A0B84(EffectEntity *entity) {
}

s32 func_801A0B8C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A0880, func_801A08C8, func_801A0B84 };

    handlers[entity->pc](entity);
    if (D_801C3720 == 0) {
        entity->unk038.vz++;
    }
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801A0C50(EffectEntity *entity) {
    func_801A0C50_arg0 *script = (func_801A0C50_arg0 *)entity;
    EffectTintStep *steps = script->unk34;
    EffectTintStep step = steps[script->unk3A];
    s32 draw = 1;

    if (step.op == 0xFF) {
        script->flags |= EFFECT_FLAG_STOP;
        draw = 0;
    } else if (step.op == 0xFE) {
        if (script->unk24 >= step.b && D_801C3720 == 0) {
            script->unk3A++;
            script->unk30.step = steps[script->unk3A];
        }
    } else {
        script->unk30.step = steps[script->unk3A];
        if (D_801C3720 == 0) {
            script->unk3A++;
        }
    }
    if (draw == 1) {
        u32 *ot = &D_800FA5E8->frontOT[2];
        func_801A0C50_prim *quad = g_effectPrimCursor;
        DR_MODE *mode;

        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A0C50_XY(0, 0);
        quad->xy1 = FUNC_801A0C50_XY(160, 0);
        quad->xy2 = FUNC_801A0C50_XY(0, 120);
        quad->xy3 = FUNC_801A0C50_XY(160, 120);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A0C50_XY(160, 0);
        quad->xy1 = FUNC_801A0C50_XY(320, 0);
        quad->xy2 = FUNC_801A0C50_XY(160, 120);
        quad->xy3 = FUNC_801A0C50_XY(320, 120);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A0C50_XY(0, 120);
        quad->xy1 = FUNC_801A0C50_XY(160, 120);
        quad->xy2 = FUNC_801A0C50_XY(0, 240);
        quad->xy3 = FUNC_801A0C50_XY(160, 240);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A0C50_XY(160, 120);
        quad->xy1 = FUNC_801A0C50_XY(320, 120);
        quad->xy2 = FUNC_801A0C50_XY(160, 240);
        quad->xy3 = FUNC_801A0C50_XY(320, 240);
        AddPrim(ot, quad);
        quad++;
        mode = (DR_MODE *)quad;
        SetDrawMode(mode, 0, 0, GetTPage(0, 1, 640, 0), NULL);
        AddPrim(ot, mode);
        g_effectPrimCursor = (mode + 1);
    }
}

void func_801A0F0C(EffectEntity *entity) {
    entity->unk038.vx--;
    if (entity->unk038.vx <= 0) {
        entity->unk038.vx = 0;
        func_801A0C50(entity);
        entity->pc++;
    }
}

static void func_801A0F64(EffectEntity *entity) {
    func_801A0C50(entity);
}

void func_801A0F84(EffectEntity *entity) {
}

s32 func_801A0F8C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A0F0C, func_801A0F64, func_801A0F84 };

    handlers[entity->pc](entity);
    if (D_801C3720 == 0) {
        entity->unk038.vz++;
    }
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

static void func_801A1050(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801A10AC(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A10F4(EffectEntity *entity) {
}

s32 func_801A10FC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A1050, func_801A10AC, func_801A10F4 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

static void func_801A119C(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801A11F8(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A1240(EffectEntity *entity) {
}

static s32 func_801A1248(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A119C, func_801A11F8, func_801A1240 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801A12E8(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {
        script->unk288 = 0;
        script->unk28A = 0;
        script->unk28C = 0xCC0;
        // The match needs the start called without its argument, which is still in the register.
        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801A134C(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        if (func_80190350(6) != 0) {
            entity->flags |= EFFECT_FLAG_STOP;
            entity->pc++;
        } else {
            entity->pc--;
        }
    }
}

void func_801A13B8(EffectEntity *entity) {
}

static s32 func_801A13C0(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A12E8, func_801A134C, func_801A13B8 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801A1460(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    CVECTOR colour = D_800E3D10;

    if (arg1 == 0) {
        arg0->unk028.cv = D_800E3D10;
        arg0->unk028.cv.cd = 0;
        arg0->unk7 = 0;
        return;
    }
    switch (arg2) {
    case 0:
        break;
    case 3:
        arg0->unk028.cv.cd = 2;
        arg0->unk7 = 255 - (arg1 * 255) / 4096;
        arg0->unk7 = arg0->unk7 / 4;
        break;
    case 1:
        arg0->unk028.cv.cd = 2;
        colour.r >>= 1;
        colour.g >>= 1;
        colour.b >>= 1;
        break;
    case 2:
        arg0->unk028.cv.cd = 2;
        break;
    }
    arg0->unk028.cv.r = colour.r - (colour.r * arg1) / 4096;
    arg0->unk028.cv.g = colour.g - (colour.g * arg1) / 4096;
    arg0->unk028.cv.b = colour.b - (colour.b * arg1) / 4096;
}

void func_801A15D4(s16 arg0, s16 arg1) {
    BattleEffectSlot *slot = D_800EF2D0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++, slot++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK800;
            func_801A1460(slot, arg0, arg1);
        }
    }
}

void func_801A1658(s16 arg0, s16 arg1) {
    BattleEffectSlot *base;
    BattleEffectSlot *slot;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        // Same as slot = &D_800EF2D0[i], but the match needs it split into these three steps.
        base = D_800EF2D0;
        slot = base;
        slot += i;
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK800;
            func_801A1460(slot, arg0, arg1);
        }
    }
}

void func_801A16F0(s16 arg0, s16 arg1) {
    BattleEffectSlot *base;
    BattleEffectSlot *slot;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        // Same as slot = &D_800EF2D0[i], but the match needs it split into these three steps.
        base = D_800EF2D0;
        slot = base;
        slot += i;
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK800;
            func_801A1460(slot, arg0, arg1);
        }
    }
}

void func_801A1788(func_801A1788_arg0 *arg0, func_801A1788_arg1 *arg1, u16 arg2) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    EffectMesh *mesh = &arg0->parts.unkCC;
    D_800F05F0_Entry *entry = &arg0->parts.unkDC;

    slot->unk07C = -1;
    slot->unk078 = NULL;
    slot->unk060.unk001 = 0;
    slot->unk060.unk000 = 0;
    slot->flags |= BATTLE_SLOT_FLAG_UNK02;
    slot->unk060.mesh = slot->unk060.unk008 = mesh;
    slot->unk028.word = 0x808080;
    slot->unk02C.cv = D_800E3E80;
    mesh->skeleton = (EffectSkeleton *)((u8 *)arg1 + arg1->unk04);
    mesh->parts = (u32 *)((u8 *)arg1 + arg1->unk08);
    mesh->unk008 = (u8 *)arg1 + arg1->unk0C;
    mesh->unk00C.u = (u16 *)((u8 *)arg1 + arg1->unk10);
    arg0->parts.unk13E = 0x1000;
    slot->unk084 = (u8 *)entry; // unk084 is a byte pointer in the shared slot struct
    entry->unk2 = arg2;
    entry->unk30 = (u8 *)arg1 + arg1->unk10;
}

void func_801A1848(EffectEntity *entity, s16 arg1) {
    entity->unk136 = 0;
    func_800BCF6C(&entity->unk090, &entity->unk090.unk00C, arg1);
}

s32 func_801A187C(EffectEntity *entity) {
    func_801A1788_arg0 *task = (func_801A1788_arg0 *)entity;
    BattleEffectSlot *slot = &task->parts.unk30;
    s32 result = 0;

    entity->unk136++;
    if (func_800BCA3C(&slot->unk060, &slot->unk060.unk00C) == 1) {
        entity->unk138++;
        func_800BCF6C(&slot->unk060, &slot->unk060.unk00C, slot->unk060.unk00C.unk0.b);
        result = 1;
    }
    return result;
}

s32 func_801A1918(EffectEntity *entity) {
    s32 result = 0;

    entity->unk136++;
    if (func_800BCA3C(&entity->unk090, &entity->unk090.unk00C) == 1) {
        entity->unk138 = 0;
        result = 1;
    }
    return result;
}

s32 func_801A1978(func_801A1788_arg0 *arg0, func_800BB368_out *arg1, s32 arg2) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    struct EffectAttachment *attachment;
    func_801A1978_scratch *scratch;
    SVECTOR centre;

    scratch = func_800B3698(sizeof(func_801A1978_scratch));
    attachment = &slot->unk060;
    RotMatrixYXZ((SVECTOR *)&slot->unkC, &slot->mtx);
    slot->mtx.t[0] = slot->pos.vx;
    slot->mtx.t[1] = slot->pos.vy;
    slot->mtx.t[2] = slot->pos.vz;
    ScaleMatrix(&slot->mtx, &arg0->parts.unk114);
    CompMatrix(&D_800F02C8, &slot->mtx, &scratch->unk0);
    func_800BD1B4(attachment, &scratch->unk0);
    scratch->unk20.unk04 = arg1;
    scratch->unk20.unk14 = 0;
    scratch->unk20.unk16 = 0;
    scratch->unk20.unk18 = 320;
    scratch->unk20.unk1A = 216;
    scratch->unk20.unk1C.word = slot->unk028.word;
    scratch->unk20.unk28 = scratch->unk20.unk29 = scratch->unk20.unk2A = slot->unk7;
    scratch->unk20.unk24 = 0;
    scratch->unk20.unk20 = slot->unk07C;
    scratch->unk20.unk10 = D_800FA4FC;
    arg2 = func_800BB1B4(attachment->mesh, &scratch->unk20, D_800FA5E8->ot, 4, arg2);
    func_800BC420(attachment);
    func_800BBE48(slot);
    if (arg0->parts.unk13E != ONE) {
        centre.vx = (slot->unk03A + slot->unk034) / 2;
        centre.vz = (slot->unk03E + slot->unk038) / 2;
        slot->unk034 = centre.vx + ((slot->unk034 - centre.vx) * arg0->parts.unk13E) / 4096;
        slot->unk03A = centre.vx + ((slot->unk03A - centre.vx) * arg0->parts.unk13E) / 4096;
        slot->unk038 = centre.vz + ((slot->unk038 - centre.vz) * arg0->parts.unk13E) / 4096;
        slot->unk03E = centre.vz + ((slot->unk03E - centre.vz) * arg0->parts.unk13E) / 4096;
    }
    if (!(slot->flags & BATTLE_SLOT_FLAG_UNK20)) {
        arg2 = func_800BC060(slot, D_800FA5E8->unk4064, 16, arg2);
    }
    func_800B36B8(sizeof(func_801A1978_scratch));
    return arg2;
}

static void func_801A1C1C(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

void func_801A1C34(BattleEffectSlot *arg0, u16 arg1, u16 arg2) {
    D_800F05F0_Entry *entry = (D_800F05F0_Entry *)arg0->unk084;
    func_801A1C34_record *record;
    u8 *uv;
    RECT rect;
    s32 n;
    s32 i;
    s32 x;
    s32 y;

    if (entry->unk30 == NULL || entry->unk30[arg1] == 0) {
        return;
    }
    record = (func_801A1C34_record *)(entry->unk30 + entry->unk30[arg1]);
    uv = record->unk5[arg2];
    n = record->unk0;
    for (i = 0; i < 12; i++) {
        if ((entry->unk2 >> i) & 1) {
            if (--n == -1) {
                n = i;
                break;
            }
        }
    }
    x = 832 - (n / 2) * 64;
    y = (n & 1) * 128;
    rect.x = uv[0] + x;
    rect.y = uv[1] + y + 256;
    rect.w = record->unk3;
    rect.h = record->unk4;
    func_800BB140(&rect, record->unk1 + x, record->unk2 + y + 256);
}

#ifdef NON_MATCHING
void func_801A1D44(EffectEntity *entity) {
    EffectEntityUnk110 *table = entity->unk110;

    if (table == NULL) {
        return;
    }
    if (entity->unk132 != 0) {
        if (--entity->unk132 > 0) {
            return;
        }
        entity->unk12C++;
    }
    entity->unk130 = table[entity->unk12C].unk0;
    entity->unk132 = table[entity->unk12C].unk2;
    if (entity->unk130 == 0xFF) {
        entity->unk110 = NULL;
        return;
    }
    if (entity->unk130 == 0xFE) {
        entity->unk12C = 0;
        entity->unk130 = table[0].unk0;
        entity->unk132 = table[entity->unk12C].unk2;
    }
    func_801A1C34(&((func_801ADED8_arg0 *)entity)->parts.unk30, entity->unk12E, entity->unk130);
}
#else
INCLUDE_ASM("asm/ovl/effect_095/nonmatchings/effect_095_C708", func_801A1D44);
#endif

static void func_801A1E24(EffectEntity *arg0, void *arg1, func_801A1788_arg1 *arg2, u16 arg3) {
    func_801A1788(effectSpawnTask(&D_801D0A00, arg1, sizeof(func_801A1788_arg0), arg0), arg2, arg3);
}

void func_801A1E7C(EffectEntity *entity) {
    effectZeroWords(D_801A9128, sizeof(D_801A9128_Struct));
    D_801A9128->unk0.vx = 0;
    D_801A9128->unk0.vy = 0;
    D_801A9128->unk0.vz = 0xCC0;
    func_80191DA4(&D_801A9128->unk8);
    D_801A9128->unk8.vx = 0;
}

void func_801A1ED4(EffectEntity *entity) {
    entity->unk056 = -0x10;
    entity->unk052 = 10;
    entity->pc++;
}

static void func_801A1EF4(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A1F3C(EffectEntity *entity) {
}

s32 func_801A1F44(EffectEntity *entity) {
    func_801A2438_arg0 *arg0 = (func_801A2438_arg0 *)entity;
    EffectHandler handlers[3] = { func_801A1ED4, func_801A1EF4, func_801A1F3C };
    s32 i;

    handlers[entity->pc](entity);
    for (i = 0; i < 4; i++) {
        arg0->unk8C[i].vx -= arg0->unk8C[i].vx / 4;
        arg0->unk8C[i].vy -= arg0->unk8C[i].vy / 4;
        arg0->unk8C[i].vz -= arg0->unk8C[i].vz / 4;
        arg0->unk6C[i].vx += arg0->unk8C[i].vx / 16;
        arg0->unk6C[i].vy += arg0->unk8C[i].vy / 16;
        arg0->unk6C[i].vz += arg0->unk8C[i].vz / 16;
        entity->pos = arg0->unk6C[i];
        if (i == 0) {
            entity->unk04C = &D_801A9D54;
        } else {
            entity->unk04C = &D_801A9B30;
        }
        func_801A5F7C(entity, 0x400);
    }
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

static void func_801A2114(EffectEntity *entity) {
    entity->unk04C = &D_801A9B30;
    entity->unk056 = -0x10;
    entity->unk052 = 10;
    entity->pc++;
}

static void func_801A2140(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A2188(EffectEntity *entity) {
}

s32 func_801A2190(EffectEntity *entity) {
    func_801A2438_arg0 *arg0 = (func_801A2438_arg0 *)entity;
    EffectHandler handlers[3] = { func_801A2114, func_801A2140, func_801A2188 };
    s32 i;

    handlers[entity->pc](entity);
    for (i = 0; i < 4; i++) {
        arg0->unk8C[i].vx -= arg0->unk8C[i].vx / 4;
        arg0->unk8C[i].vy -= arg0->unk8C[i].vy / 4;
        arg0->unk8C[i].vz -= arg0->unk8C[i].vz / 4;
        arg0->unk6C[i].vx += arg0->unk8C[i].vx / 16;
        arg0->unk6C[i].vy += arg0->unk8C[i].vy / 16;
        arg0->unk6C[i].vz += arg0->unk8C[i].vz / 16;
        entity->pos = arg0->unk6C[i];
        func_801A5F7C(entity, 0x800);
    }
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801A232C(EffectEntity *entity) {
    entity->unk056 = -0x10;
    switch (rand() % 3) {
    case 0:
        entity->unk04C = &D_801A9860;
        break;
    case 1:
        entity->unk04C = &D_801A99B8;
        break;
    case 2:
        entity->unk04C = &D_801A9B30;
        break;
    }
    entity->unk052 = 10;
    entity->pc++;
}

static void func_801A23E8(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A2430(EffectEntity *entity) {
}

s32 func_801A2438(EffectEntity *entity) {
    func_801A2438_arg0 *arg0 = (func_801A2438_arg0 *)entity;
    EffectHandler handlers[3] = { func_801A232C, func_801A23E8, func_801A2430 };
    s32 i;

    handlers[entity->pc](entity);
    for (i = 0; i < 4; i++) {
        arg0->unk8C[i].vx -= arg0->unk8C[i].vx / 4;
        arg0->unk8C[i].vy -= arg0->unk8C[i].vy / 4;
        arg0->unk8C[i].vz -= arg0->unk8C[i].vz / 4;
        arg0->unk6C[i].vx += arg0->unk8C[i].vx / 16;
        arg0->unk6C[i].vy += arg0->unk8C[i].vy / 16;
        arg0->unk6C[i].vz += arg0->unk8C[i].vz / 16;
        entity->pos = arg0->unk6C[i];
        func_801A5AD8(entity);
    }
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

static void func_801A25D0(EffectEntity *entity) {
    entity->pc++;
}

void func_801A25E4(EffectEntity *entity) {
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];
    func_801A2438_arg0 *task = effectSpawnTask(&D_801CF130, func_801A2438, 0xE0, entity);
    s32 i;
    s32 value;
    u16 pos; // The match keeps this sum narrow so the first corner loads unsigned.

    // The match needs the rand call ahead of the position sum.
    for (i = 0; i < 4; i++) {
        value = rand();
        pos = slot->pos.vx + slot->unk034;
        value = (slot->unk03A - (s16)slot->unk034) * (value & 0xFFF);
        if (value < 0) {
            value += 0xFFF;
        }
        task->unk6C[i].vx = pos + (value >> 12);
        value = rand();
        pos = slot->pos.vy + slot->unk036;
        value = (slot->unk03C - (s16)slot->unk036) * (value & 0xFFF);
        if (value < 0) {
            value += 0xFFF;
        }
        task->unk6C[i].vy = pos + (value >> 12);
        value = rand();
        pos = slot->pos.vz + slot->unk038;
        value = (slot->unk03E - (s16)slot->unk038) * (value & 0xFFF);
        if (value < 0) {
            value += 0xFFF;
        }
        task->unk6C[i].vz = pos + (value >> 12);
    }
    if (func_80190350(7) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A2764(EffectEntity *entity) {
}

s32 func_801A276C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A25D0, func_801A25E4, func_801A2764 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801A280C(EffectEntity *entity) {
    entity->unk052 = 10;
    entity->unk056 = -0x10;
    // The match needs this set twice.
    entity->unk052 = 10;
    entity->pc++;
}

static void func_801A282C(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A2874(EffectEntity *entity) {
}

s32 func_801A287C(EffectEntity *entity) {
    func_801A2438_arg0 *arg0 = (func_801A2438_arg0 *)entity;
    EffectHandler handlers[3] = { func_801A280C, func_801A282C, func_801A2874 };
    s32 i;

    handlers[entity->pc](entity);
    for (i = 0; i < 4; i++) {
        entity->pos = arg0->unk6C[i];
        switch (i) {
        case 0:
            entity->unk04C = &D_801A9B30;
            break;
        case 1:
            entity->unk04C = &D_801A99B8;
            break;
        default:
            entity->unk04C = &D_801A9860;
            break;
        }
        if (func_80190350(5) != 0) {
            func_801A5AD8(entity);
        } else {
            func_801A5F7C(entity, 0x400);
        }
    }
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801A29E0(EffectEntity *entity) {
    entity->unk04C = &D_801A96B4;
    entity->unk056 = -0x30;
    entity->unk050 = rand() & 7;
    entity->unk052 = 15;
    if (func_80190350(2) != 0) {
        entity->flags |= EFFECT_FLAG_DONE;
    }
    entity->pc++;
}

void func_801A2A5C(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0 || func_80190350(2) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A2AB4(EffectEntity *entity) {
}

s32 func_801A2ABC(func_801A3080_arg0 *arg0) {
    EffectHandler handlers[3] = { func_801A29E0, func_801A2A5C, func_801A2AB4 };
    MATRIX mtx;
    SVECTOR sv;
    SVECTOR *frame;
    SVECTOR *next;
    s32 i;

    handlers[arg0->entity.pc](&arg0->entity);
    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, 0x800);
    ScaleMatrix(&mtx, &D_801C4020);
    mtx.t[0] = D_801C4010.vx;
    mtx.t[1] = D_801C4010.vy - 0x80;
    mtx.t[2] = D_801C4010.vz + D_801A9128->unk8.vz - 0x2000;
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    for (i = 0; i < 4; i++) {
        frame = &D_801C3D10[arg0->parts.unkCC[i]];
        next = &D_801C3D10[arg0->parts.unkCC[i] + 1];
        sv.vx = frame->vx + ((next->vx - frame->vx) * arg0->parts.unkD4[i]) / 16;
        sv.vy = frame->vy + ((next->vy - frame->vy) * arg0->parts.unkD4[i]) / 16;
        sv.vz = frame->vz + ((next->vz - frame->vz) * arg0->parts.unkD4[i]) / 16;
        sv.vx += arg0->parts.unkAC[i].vx;
        sv.vy += arg0->parts.unkAC[i].vy;
        sv.vz += arg0->parts.unkAC[i].vz;
        gte_ldv0(&sv);
        gte_rt();
        gte_stsv(&arg0->parts.unk6C[i]);
    }
    for (i = 0; i < 4; i++) {
        arg0->entity.pos = arg0->parts.unk6C[i];
        func_801A5AD8(&arg0->entity);
    }
    arg0->entity.unk024++;
    if (arg0->entity.flags & EFFECT_FLAG_STOP) {
        if (arg0->entity.wait != 0) {
            return 0;
        }
        effectReleaseWait(&arg0->entity);
        return 2;
    }
    return 0;
}

void func_801A2D64(EffectEntity *entity) {
    entity->pos = D_801A9128->unk8;
    entity->pos.vy = 0;
    entity->pos.vz -= 0x2000;
    entity->pc++;
}

static void func_801A2DB0(EffectEntity *entity) {
    entity->pc++;
}

void func_801A2DC4(EffectEntity *entity) {
    func_801A3080_arg0 *task;
    s32 angle;
    s32 i;

    if (entity->unk024 & 1) {
        task = effectSpawnTask(&D_801CF130, func_801A2ABC, 0xE0, entity);
        for (i = 0; i < 4; i++) {
            task->parts.unkCC[i] = rand() % 16;
            task->parts.unkD4[i] = rand() & 0xF;
            angle = rand() & 0xFFF;
            task->parts.unkAC[i].vy = rsin(angle) / 32;
            task->parts.unkAC[i].vz = rcos(angle) / 32;
        }
    }
    if (func_80190350(2) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A2EF0(EffectEntity *entity) {
}

s32 func_801A2EF8(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A2D64, func_801A2DB0, func_801A2DC4,
                                  func_801A2EF0 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801A2FA4(EffectEntity *entity) {
    entity->unk04C = &D_801A96B4;
    entity->unk050 = rand() & 7;
    entity->unk056 = -0x40;
    entity->unk052 = 15;
    if (func_80190350(2) != 0) {
        entity->flags |= EFFECT_FLAG_DONE;
    }
    entity->pc++;
}

void func_801A3020(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0 || func_80190350(2) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A3078(EffectEntity *entity) {
}

s32 func_801A3080(func_801A3080_arg0 *arg0) {
    EffectHandler handlers[3] = { func_801A2FA4, func_801A3020, func_801A3078 };
    MATRIX mtx;
    SVECTOR sv;
    SVECTOR *frame;
    SVECTOR *next;
    s32 i;

    handlers[arg0->entity.pc](&arg0->entity);
    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, 0x800);
    ScaleMatrix(&mtx, &D_801C4020);
    mtx.t[0] = D_801C4010.vx;
    mtx.t[1] = D_801C4010.vy;
    mtx.t[2] = D_801C4010.vz + D_801A9128->unk8.vz - 0x2000;
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    for (i = 0; i < 4; i++) {
        frame = &D_801C3E10[arg0->parts.unkCC[i]];
        next = &D_801C3E10[arg0->parts.unkCC[i] + 1];
        sv.vx = frame->vx + ((next->vx - frame->vx) * arg0->parts.unkD4[i]) / 16;
        sv.vy = frame->vy + ((next->vy - frame->vy) * arg0->parts.unkD4[i]) / 16;
        sv.vz = frame->vz + ((next->vz - frame->vz) * arg0->parts.unkD4[i]) / 16;
        sv.vx += arg0->parts.unkAC[i].vx;
        sv.vy += arg0->parts.unkAC[i].vy;
        sv.vz += arg0->parts.unkAC[i].vz;
        gte_ldv0(&sv);
        gte_rt();
        gte_stsv(&arg0->parts.unk6C[i]);
    }
    for (i = 0; i < 4; i++) {
        arg0->entity.pos = arg0->parts.unk6C[i];
        func_801A5AD8(&arg0->entity);
    }
    arg0->entity.unk024++;
    if (arg0->entity.flags & EFFECT_FLAG_STOP) {
        if (arg0->entity.wait != 0) {
            return 0;
        }
        effectReleaseWait(&arg0->entity);
        return 2;
    }
    return 0;
}

void func_801A3324(EffectEntity *entity) {
    entity->pos = D_801A9128->unk8;
    entity->pos.vy = 0;
    entity->pos.vz -= 0x2000;
    entity->pc++;
}

static void func_801A3370(EffectEntity *entity) {
    entity->pc++;
}

void func_801A3384(EffectEntity *entity) {
    func_801A3080_arg0 *task;
    s32 angle;
    s32 i;
    s32 j;

    for (j = 0; j < 5; j++) {
        task = effectSpawnTask(&D_801CF130, func_801A3080, 0xE0, entity);
        for (i = 0; i < 4; i++) {
            task->parts.unkCC[i] = rand() % 16;
            task->parts.unkD4[i] = rand() & 0xF;
            angle = rand() & 0xFFF;
            task->parts.unkAC[i].vy = rsin(angle) / 32;
            task->parts.unkAC[i].vz = rcos(angle) / 32;
        }
    }
    if (func_80190350(2) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A34BC(EffectEntity *entity) {
}

s32 func_801A34C4(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A3324, func_801A3370, func_801A3384,
                                  func_801A34BC };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801A3570(EffectEntity *entity) {
    entity->unk04C = &D_801A96B4;
    entity->unk056 = -0x10;
    entity->unk050 = rand() & 7;
    entity->unk052 = 15;
    if (func_80190350(3) != 0) {
        entity->flags |= EFFECT_FLAG_DONE;
    }
    entity->pc++;
}

void func_801A35EC(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0 || func_80190350(3) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A3644(EffectEntity *entity) {
}

s32 func_801A364C(func_801A3080_arg0 *arg0) {
    EffectHandler handlers[3] = { func_801A3570, func_801A35EC, func_801A3644 };
    MATRIX mtx;
    SVECTOR sv;
    SVECTOR *frame;
    SVECTOR *next;
    s32 i;

    handlers[arg0->entity.pc](&arg0->entity);
    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, 0x800);
    ScaleMatrix(&mtx, &D_801C4020);
    mtx.t[0] = D_801C4010.vx;
    mtx.t[1] = D_801C4010.vy;
    mtx.t[2] = D_801C4010.vz + D_801A9128->unk8.vz - 0x1000;
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    for (i = 0; i < 4; i++) {
        frame = &D_801C3F10[arg0->parts.unkCC[i]];
        next = &D_801C3F10[arg0->parts.unkCC[i] + 1];
        sv.vx = frame->vx + ((next->vx - frame->vx) * arg0->parts.unkD4[i]) / 16;
        sv.vy = frame->vy + ((next->vy - frame->vy) * arg0->parts.unkD4[i]) / 16;
        sv.vz = frame->vz + ((next->vz - frame->vz) * arg0->parts.unkD4[i]) / 16;
        gte_ldv0(&sv);
        gte_mvmva(1, 0, 0, 0, 0);
        gte_stsv(&arg0->parts.unk6C[i]);
    }
    for (i = 0; i < 4; i++) {
        arg0->entity.pos = arg0->parts.unk6C[i];
        func_801A5AD8(&arg0->entity);
    }
    arg0->entity.unk024++;
    if (arg0->entity.flags & EFFECT_FLAG_STOP) {
        if (arg0->entity.wait != 0) {
            return 0;
        }
        effectReleaseWait(&arg0->entity);
        return 2;
    }
    return 0;
}

void func_801A38B8(EffectEntity *entity) {
    entity->pos = D_801A9128->unk8;
    entity->pos.vy = 0;
    entity->pos.vz -= 0x1000;
    entity->pc++;
}

static void func_801A3904(EffectEntity *entity) {
    entity->pc++;
}

void func_801A3918(EffectEntity *entity) {
    func_801A3080_arg0 *task;
    s32 i;
    s32 j;

    for (j = 0; j < 3; j++) {
        task = effectSpawnTask(&D_801CF130, func_801A364C, 0xE0, entity);
        for (i = 0; i < 4; i++) {
            task->parts.unkCC[i] = rand() % 24;
            task->parts.unkD4[i] = rand() & 0xF;
        }
    }
    if (func_80190350(3) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A3A0C(EffectEntity *entity) {
}

s32 func_801A3A14(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A38B8, func_801A3904, func_801A3918,
                                  func_801A3A0C };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801A3AC0(EffectEntity *entity) {
    entity->pos = D_801A9128->unk8;
    entity->pc++;
}

static void func_801A3B00(EffectEntity *entity) {
    entity->pc++;
}

void func_801A3B14(EffectEntity *entity) {
    EffectDrawScript *script;
    s32 angle;

    if (!(entity->unk024 & 7)) {
        script = effectStartChildScript(entity, func_801A1248, D_801C38AC->unk104.parts.unk104, 0, 10, 3);
        script->unk288 = 0;
        script->unk28A = 0;
        script->unk28C = 0xCC0;
        angle = (rand() & 0x7FF) + 0x400;
        script->unk288 -= rsin(angle) * 630 / ONE;
        script->unk28C += rcos(angle) * 630 / ONE;
    }
    if (func_80190350(9) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A3C38(EffectEntity *entity) {
}

static s32 func_801A3C40(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A3AC0, func_801A3B00, func_801A3B14,
                                  func_801A3C38 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801A3CEC(EffectEntity *entity) {
    entity->unk04C = &D_801A96B4;
    entity->unk056 = -0x20;
    entity->unk052 = 15;
    if (func_80190350(3) != 0) {
        entity->flags |= EFFECT_FLAG_DONE;
    }
    entity->pc++;
}

void func_801A3D5C(EffectEntity *entity) {
    if (func_80190350(3) != 0 || effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A3DB8(EffectEntity *entity) {
}

s32 func_801A3DC0(EffectEntity *entity) {
    func_801A2438_arg0 *arg0 = (func_801A2438_arg0 *)entity;
    EffectHandler handlers[3] = { func_801A3CEC, func_801A3D5C, func_801A3DB8 };
    s32 i;

    handlers[entity->pc](entity);
    for (i = 0; i < 4; i++) {
        arg0->unk8C[i].vx -= arg0->unk8C[i].vx / 4;
        arg0->unk8C[i].vy -= arg0->unk8C[i].vy / 4;
        arg0->unk8C[i].vz -= arg0->unk8C[i].vz / 4;
        arg0->unk6C[i].vx += arg0->unk8C[i].vx / 16;
        arg0->unk6C[i].vy += arg0->unk8C[i].vy / 16;
        arg0->unk6C[i].vz += arg0->unk8C[i].vz / 16;
        entity->pos = arg0->unk6C[i];
        func_801A5AD8(entity);
    }
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801A3F58(EffectEntity *entity) {
    entity->unk04C = &D_801A9C5C;
    entity->unk056 = -0x20;
    entity->unk052 = 8;
    if (func_80190350(3) != 0) {
        entity->flags |= EFFECT_FLAG_DONE;
    }
    entity->unk0DC = rand() & 7;
    entity->pc++;
}

void func_801A3FD4(EffectEntity *entity) {
    if (func_80190350(3) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    } else {
        effectStepCounter(entity);
        if (entity->unk050 >= 2) {
            entity->unk050 = 0;
            entity->unk0DC--;
            if (entity->unk0DC <= 0) {
                entity->pc++;
            }
        }
    }
}

void func_801A406C(EffectEntity *entity) {
    if (func_80190350(3) != 0 || effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A40C8(EffectEntity *entity) {
}

s32 func_801A40D0(EffectEntity *entity) {
    func_801A2438_arg0 *arg0 = (func_801A2438_arg0 *)entity;
    EffectHandler handlers[4] = { func_801A3F58, func_801A3FD4, func_801A406C, func_801A40C8 };
    s32 i;

    handlers[entity->pc](entity);
    for (i = 0; i < 4; i++) {
        arg0->unk8C[i].vy += 0xC0;
        arg0->unk8C[i].vx -= arg0->unk8C[i].vx / 16;
        arg0->unk8C[i].vz -= arg0->unk8C[i].vz / 16;
        arg0->unk6C[i].vx += arg0->unk8C[i].vx / 16;
        arg0->unk6C[i].vy += arg0->unk8C[i].vy / 16;
        arg0->unk6C[i].vz += arg0->unk8C[i].vz / 16;
        entity->pos = arg0->unk6C[i];
        if (i < 1) {
            func_801A5F7C(entity, 0x3000);
        }
    }
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801A4268(EffectEntity *entity) {
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];

    if (slot->unk03C <= -0x200) {
        entity->flags |= EFFECT_FLAG_STOP;
    } else if (slot->pos.vz <= D_801C4030.vz) {
        if (!(slot->unk8 & 2)) {
            switch (rand() % 3) {
            case 0:
                func_800C2BD0(slot, 4);
                break;
            case 1:
                func_800C2BD0(slot, 5);
                break;
            case 2:
                func_800C2BD0(slot, 6);
                break;
            }
        }
        entity->unk0DC = 8;
        entity->pc++;
    }
}

void func_801A43A4(EffectEntity *entity) {
    BattleEffectSlot *slot;
    func_801A2438_arg0 *task;
    s32 i;
    s32 value;
    u16 pos; // The match keeps this sum narrow so unk034 loads unsigned.

    if (entity->unk024 & 1) {
        slot = &D_800EF2D0[entity->unk02D];
        task = effectSpawnTask(&D_801CF130, func_801A3DC0, 0xE0, entity);
        // The match needs the rand call ahead of the position sum.
        for (i = 0; i < 4; i++) {
            value = rand();
            pos = slot->pos.vx + slot->unk034;
            value = (slot->unk03A - (s16)slot->unk034) * (value & 0xFFF);
            if (value < 0) {
                value += 0xFFF;
            }
            task->unk6C[i].vx = pos + (value >> 12);
            task->unk6C[i].vy = -(rand() & 0x1FF);
            value = rand();
            pos = slot->pos.vz + slot->unk038;
            value = (slot->unk03E - (s16)slot->unk038) * (value & 0xFFF);
            if (value < 0) {
                value += 0xFFF;
            }
            task->unk6C[i].vz = pos + (value >> 12);
            task->unk8C[i].vy = -(rand() & 0x3FF);
        }
    }
    slot = &D_800EF2D0[entity->unk02D];
    task = effectSpawnTask(&D_801CF130, func_801A40D0, 0xE0, entity);
    for (i = 0; i < 4; i++) {
        value = rand();
        pos = slot->pos.vx + slot->unk034;
        value = (slot->unk03A - (s16)slot->unk034) * (value & 0xFFF);
        if (value < 0) {
            value += 0xFFF;
        }
        task->unk6C[i].vx = pos + (value >> 12);
        task->unk6C[i].vy = -(rand() & 0x1FF);
        value = rand();
        pos = slot->pos.vz + slot->unk038;
        value = (slot->unk03E - (s16)slot->unk038) * (value & 0xFFF);
        if (value < 0) {
            value += 0xFFF;
        }
        task->unk6C[i].vz = pos + (value >> 12);
        task->unk8C[i].vx = (rand() & 0x7FF) - 0x400;
        task->unk8C[i].vz = (rand() & 0x7FF) - 0x400;
        task->unk8C[i].vy = -(rand() & 0x7FF) - 0x600;
    }
    entity->unk0DC--;
    if (func_80190350(3) != 0 || entity->unk0DC <= 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A4650(EffectEntity *entity) {
}

s32 func_801A4658(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A4268, func_801A43A4, func_801A4650 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801A46F8(EffectEntity *entity) {
    entity->pos = D_801A9128->unk8;
    entity->pc++;
}

void func_801A4738(EffectEntity *entity) {
    entity->unk0DC = 0;
    entity->pc++;
}

void func_801A474C(EffectEntity *entity) {
    D_801C328C_Struct *entry = &D_801C328C[entity->unk0DC];
    EffectDrawScript *script;
    s16 angle;

    if (func_80190350(6) != 0 || entry->unk0 == D_801C328C_END) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        return;
    }
    while (entry->unk0 <= entity->unk024) {
        angle = (rand() & 0x3F) + entry->unk2 - 0x20;
        angle &= 0xFFF;
        if (entry->unk8 == 0) {
            script = effectStartChildScript(entity, func_801A1248, D_801D3CD0, 0, 10, 3);
        } else {
            script = effectStartChildScript(entity, func_801A1248, D_801C38AC->unk104.parts.unk108, 0, 10, 3);
        }
        if (script != NULL) {
            script->unk28A = -0x180;
            script->unk288 = 0;
            script->unk28C = 0xCC0;
            script->unk288 -= rsin(angle) * entry->unk6 / ONE;
            script->unk28C -= rcos(angle) * entry->unk6 / ONE;
            script->unk28A += entry->unk4 - (rand() & 0x3F);
        }
        entity->unk0DC++;
        entry = &D_801C328C[entity->unk0DC];
    }
}

void func_801A4960(EffectEntity *entity) {
}

s32 func_801A4968(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A46F8, func_801A4738, func_801A474C,
                                  func_801A4960 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

static void func_801A4A14(EffectEntity *entity) {
    func_801A4A14_arg0 *arg0 = (func_801A4A14_arg0 *)entity;

    s32 temp; // the match needs the values negated through an s32
    s16 value;

    arg0->entity.unk04C = D_801C38AC->unk144.anims[0];
    arg0->entity.unk052 = -512;
    if (rand() & 1) {
        arg0->entity.pos.vx = rand() % 600 - 300;
        value = rand() % 30 + 120;
        arg0->entity.pos.vy = value;
        if (arg0->parts.unk60 & FUNC_801A4A14_FLAG_1) {
            temp = value;
            arg0->entity.pos.vy = -temp;
        }
    } else {
        value = rand() % 150 + 150;
        arg0->entity.pos.vx = value;
        if (arg0->parts.unk60 & FUNC_801A4A14_FLAG_1) {
            temp = value;
            arg0->entity.pos.vx = -temp;
        }
        arg0->entity.pos.vy = rand() % 240 - 120;
    }
    arg0->entity.pos.vz = D_801C3288->unkE0 * 2;
    arg0->entity.unk054 = rand() % 3 + 2;
    if (rand() & 1) {
        temp = arg0->entity.unk054;
        arg0->entity.unk054 = -temp;
    }
    arg0->parts.unk30 = arg0->parts.unk34 = arg0->parts.unk38 = rand() % 4095 + 1024;
    arg0->parts.unk48 = rand() & 0xFFF;
    arg0->entity.unk05E = (rand() & 0xF) + 16;
    arg0->entity.unk050 = 4096;
    arg0->entity.pc++;
}

void func_801A4C7C(EffectEntity *entity) {
    entity->unk050 -= 0x200;
    if (entity->unk050 <= 0) {
        entity->unk050 = 0;
        entity->unk05C = (rand() & 3) + 4;
        entity->pc++;
    }
}

void func_801A4CDC(EffectEntity *entity) {
    entity->unk05C--;
    if (entity->unk05C <= 0) {
        entity->pc++;
    }
}

static void func_801A4D10(EffectEntity *entity) {
    entity->unk050 += 0x200;
    if (entity->unk050 >= ONE) {
        entity->unk050 = ONE;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A4D58(EffectEntity *entity) {
}

s32 func_801A4D60(EffectEntity *entity) {
    func_801A4A14_arg0 *task = (func_801A4A14_arg0 *)entity;
    EffectHandler handlers[5] = { func_801A4A14, func_801A4C7C, func_801A4CDC, func_801A4D10, func_801A4D58 };

    handlers[entity->pc](entity);
    task->parts.unk48 = (task->parts.unk48 + entity->unk05E) & 0xFFF;
    entity->pos.vx += entity->unk054;
    func_80196340((func_80196220_arg0 *)entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801A4E3C(EffectEntity *entity) {
    func_801A4A14_arg0 *task = effectSpawnTask(&D_801D08B0, func_801A4D60, 100, entity);

    task->parts.unk60 = ((func_801A4A14_arg0 *)entity)->parts.unk60++;
    entity->unk05C = (rand() & 3) + 4;
    entity->pc++;
}

void func_801A4EAC(EffectEntity *entity) {
    entity->unk05C--;
    if (func_80190350(7) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    } else if (entity->unk05C <= 0) {
        entity->pc--;
    }
}

void func_801A4F28(EffectEntity *entity) {
}

s32 func_801A4F30(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A4E3C, func_801A4EAC, func_801A4F28 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801A4FD0(EffectEntity *entity) {
    func_801A4A14_arg0 *task = (func_801A4A14_arg0 *)entity;

    entity->unk04C = D_801C38AC->unk144.anims[1];
    task->parts.unk30 = task->parts.unk34 = task->parts.unk38 = 0x100;
    task->parts.unk48 = rand() & 0xFFF;
    entity->unk05E = (rand() & 0xF) + 0x10;
    entity->unk050 = ONE;
    entity->pc++;
}

void func_801A5044(EffectEntity *entity) {
    entity->unk050 -= 0x400;
    if (entity->unk050 <= 0) {
        entity->unk050 = 0;
        entity->unk05C = (rand() & 3) + 4;
        entity->pc++;
    }
}

void func_801A50A4(EffectEntity *entity) {
    entity->unk05C--;
    if (entity->unk05C <= 0) {
        entity->pc++;
    }
}

static void func_801A50D8(EffectEntity *entity) {
    entity->unk050 += 0x200;
    if (entity->unk050 >= ONE) {
        entity->unk050 = ONE;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A5120(EffectEntity *entity) {
}

s32 func_801A5128(EffectEntity *entity) {
    func_801A4A14_arg0 *task = (func_801A4A14_arg0 *)entity;
    EffectHandler handlers[5] = { func_801A4FD0, func_801A5044, func_801A50A4, func_801A50D8, func_801A5120 };

    handlers[entity->pc](entity);
    task->parts.unk48 = (task->parts.unk48 + entity->unk05E) & 0xFFF;
    task->parts.unk30 = task->parts.unk34 = task->parts.unk38 = task->parts.unk38 + 0x100;
    func_80196220((func_80196220_arg0 *)entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801A5208(EffectEntity *entity) {
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];

    entity->pos = slot->pos;
    entity->pc++;
}

void func_801A5264(EffectEntity *entity) {
    if (entity->unk024 >= 16) {
        entity->pc++;
    }
}

void func_801A5290(EffectEntity *entity) {
    BattleEffectSlot *slot;
    EffectEntity *task;
    s16 phase;
    s32 value;
    u16 pos; // The match keeps this sum narrow so the first corner loads unsigned.

    phase = entity->unk024 + entity->unk02D;
    if ((phase & 3) == 0) {
        slot = &D_800EF2D0[entity->unk02D];
        task = effectSpawnTask(&D_801D08B0, func_801A5128, 100, entity);
        // The match needs the rand call ahead of the position sum.
        value = rand();
        pos = slot->pos.vx + slot->unk034;
        value = (slot->unk03A - (s16)slot->unk034) * (value & 0xFFF);
        if (value < 0) {
            value += 0xFFF;
        }
        task->pos.vx = pos + (value >> 12);
        value = rand();
        pos = slot->pos.vy + slot->unk036;
        value = (slot->unk03C - (s16)slot->unk036) * (value & 0xFFF);
        if (value < 0) {
            value += 0xFFF;
        }
        task->pos.vy = pos + (value >> 12);
        value = rand();
        pos = slot->pos.vz + slot->unk038;
        value = (slot->unk03E - (s16)slot->unk038) * (value & 0xFFF);
        if (value < 0) {
            value += 0xFFF;
        }
        task->pos.vz = pos + (value >> 12);
    }
    if (func_80190350(7) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A5408(EffectEntity *entity) {
}

s32 func_801A5410(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A5208, func_801A5264, func_801A5290,
                                  func_801A5408 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801A54BC(EffectEntity *entity, D_801D34D0_Struct *arg1, s16 arg2) {
    SVECTOR *vert;
    s32 i;
    s32 j;
    s16 radius;
    s32 step;

    effectZeroWords(arg1, sizeof(D_801D34D0_Struct));
    vert = D_801D3820;
    arg1->unk50.x = arg1->unk50.y = 0;
    arg1->unk50.w = arg1->unk50.h = 0x100;
    arg1->unk58.x = 0;
    arg1->unk58.y = 0x80;
    arg1->unk58.w = 0x80;
    arg1->unk58.h = 0x80;
    setlen(&arg1->unk00, 12);
    setcode(&arg1->unk00, 0x3E);
    arg1->unk00.r0 = arg1->unk00.g0 = arg1->unk00.b0 = 0x80;
    arg1->unk00.r1 = arg1->unk00.g1 = arg1->unk00.b1 = 0x80;
    arg1->unk00.r2 = arg1->unk00.g2 = arg1->unk00.b2 = 0x80;
    arg1->unk00.r3 = arg1->unk00.g3 = arg1->unk00.b3 = 0x80;
    setTPage(&arg1->unk00, 1, 1, 768, 256);
    setClut(&arg1->unk00, 320, 249);
    arg1->unk00.v0 = arg1->unk00.v1 = 0x80;
    arg1->unk00.u0 = arg1->unk00.u2 = 0;
    arg1->unk00.v2 = arg1->unk00.v3 = 0xFF;
    arg1->unk00.u1 = arg1->unk00.u3 = 0x2B;
    arg1->unk60[0] = *(u32 *)&arg1->unk00.u0;
    arg1->unk78[0] = *(u32 *)&arg1->unk00.u1;
    arg1->unk90[0] = *(u32 *)&arg1->unk00.u2;
    arg1->unkA8[0] = *(u32 *)&arg1->unk00.u3;
    arg1->unk6C[0] = *(u32 *)&arg1->unk00.u0;
    arg1->unk84[0] = *(u32 *)&arg1->unk00.u1;
    arg1->unk9C[0] = *(u32 *)&arg1->unk00.u2;
    arg1->unkB4[0] = *(u32 *)&arg1->unk00.u3;
    arg1->unk00.u0 = arg1->unk00.u2 = 0x2B;
    arg1->unk00.u1 = arg1->unk00.u3 = 0x55;
    arg1->unk60[1] = *(u32 *)&arg1->unk00.u0;
    arg1->unk78[1] = *(u32 *)&arg1->unk00.u1;
    arg1->unk90[1] = *(u32 *)&arg1->unk00.u2;
    arg1->unkA8[1] = *(u32 *)&arg1->unk00.u3;
    arg1->unk6C[1] = *(u32 *)&arg1->unk00.u0;
    arg1->unk84[1] = *(u32 *)&arg1->unk00.u1;
    arg1->unk9C[1] = *(u32 *)&arg1->unk00.u2;
    arg1->unkB4[1] = *(u32 *)&arg1->unk00.u3;
    arg1->unk00.u0 = arg1->unk00.u2 = 0x55;
    arg1->unk00.u1 = arg1->unk00.u3 = 0x7F;
    arg1->unk60[2] = *(u32 *)&arg1->unk00.u0;
    arg1->unk78[2] = *(u32 *)&arg1->unk00.u1;
    arg1->unk90[2] = *(u32 *)&arg1->unk00.u2;
    arg1->unkA8[2] = *(u32 *)&arg1->unk00.u3;
    arg1->unk6C[2] = *(u32 *)&arg1->unk00.u0;
    arg1->unk84[2] = *(u32 *)&arg1->unk00.u1;
    arg1->unk9C[2] = *(u32 *)&arg1->unk00.u2;
    arg1->unkB4[2] = *(u32 *)&arg1->unk00.u3;
    arg1->unk4C.r = arg1->unk4C.g = arg1->unk4C.b = 0x80;
    arg1->unk48.r = arg1->unk48.g = arg1->unk48.b = 0x40;
    arg1->unk4C.cd = arg1->unk00.code;
    arg1->unk48.cd = arg1->unk00.code;
    arg1->unk44.cd = arg1->unk00.code;
    arg1->unk44.r = arg1->unk44.g = arg1->unk44.b = 0;
    radius = 0xC0;
    for (j = 0, step = -0x400; j < 11; j++) {
        for (i = 0; i < 4; i++) {
            vert->vx = radius * 3 / 2 + -radius * i;
            vert->vy = 0;
            vert->vz = j * step;
            vert++;
        }
        radius += 0x60;
    }
    arg1->unkCE = rand() & 0xFFF;
    arg1->unkD0 = rand() & 0xFFF;
    switch (arg2) {
    case 0:
        arg1->unk3C.vx = 0x40;
        arg1->unk3C.vy = 0x180;
        arg1->unk3C.vz = 0;
        break;
    case 1:
        arg1->unk3C.vx = 0x40;
        arg1->unk3C.vy = 0x80;
        arg1->unk3C.vz = 0;
        break;
    case 2:
        arg1->unk3C.vx = 0x40;
        arg1->unk3C.vy = 0xF80;
        arg1->unk3C.vz = 0;
        break;
    case 3:
        arg1->unk3C.vx = 0x40;
        arg1->unk3C.vy = 0xE80;
        arg1->unk3C.vz = 0;
        break;
    }
}

s32 func_801A580C(D_801D34D0_Struct *arg0) {
    if (arg0->unk4C.r == 0) {
        return 1;
    }
    if (func_80190350(7) != 0) {
        arg0->unk4C.r -= 8;
        arg0->unk4C.g -= 8;
        arg0->unk4C.b -= 8;
        arg0->unk48.r -= 4;
        arg0->unk48.g -= 4;
        arg0->unk48.b -= 4;
    } else {
        arg0->unk4C.r -= 4;
        arg0->unk4C.g -= 4;
        arg0->unk4C.b -= 4;
        arg0->unk48.r -= 2;
        arg0->unk48.g -= 2;
        arg0->unk48.b -= 2;
    }
    if (arg0->unk4C.r > 0xE0) {
        arg0->unk4C.r = arg0->unk4C.g = arg0->unk4C.b = arg0->unk48.r = arg0->unk48.g = arg0->unk48.b = 0;
    }
    return 0;
}

void func_801A5908(EffectEntity *entity, D_801D34D0_Struct *arg1) {
    SVECTOR unused; // never used, but the stack frame only matches the original with it
    MATRIX mtx;
    MATRIX *rot;
    VECTOR scale;
    s32 otz;
    POLY_GT4 *poly = g_effectPrimCursor;
    u32 *tag = (u32 *)arg1;
    u32 *ot = D_800FA5E8->unk0000;
    DR_TWIN *twin;
    SVECTOR *from;
    SVECTOR *vert;
    CVECTOR *colour;
    func_801A2438_arg0 *task;
    s16 swayX;
    s16 swayY;
    s16 stepX;
    s16 stepY;
    s16 angleX;
    s16 angleY;
    s32 row;
    s32 column;
    s32 i;
    s32 j;

    arg1->unkCC++;
    if (arg1->unkCC > 10) {
        arg1->unkCC = 10;
    }
    arg1->unkC0 = (arg1->unkC0 - 0x1000) & 0x7F00;
    arg1->unkC4 = arg1->unkC0 + 0x4000;
    arg1->unkC8 = arg1->unkC0 + 0x8000;
    for (i = 0; i < 3; i++) {
        arg1->unk60[i] &= ~0xFF00;
        arg1->unk78[i] &= ~0xFF00;
        arg1->unk90[i] &= ~0xFF00;
        arg1->unkA8[i] &= ~0xFF00;
        arg1->unk6C[i] &= ~0xFF00;
        arg1->unk84[i] &= ~0xFF00;
        arg1->unk9C[i] &= ~0xFF00;
        arg1->unkB4[i] &= ~0xFF00;
        arg1->unk60[i] |= arg1->unkC0;
        arg1->unk78[i] |= arg1->unkC0;
        arg1->unk90[i] |= arg1->unkC4;
        arg1->unkA8[i] |= arg1->unkC4;
        arg1->unk6C[i] |= arg1->unkC4;
        arg1->unk84[i] |= arg1->unkC4;
        arg1->unk9C[i] |= arg1->unkC8;
        arg1->unkB4[i] |= arg1->unkC8;
    }
    arg1->unkCE = (arg1->unkCE + 0x80) & 0xFFF;
    arg1->unkD0 = (arg1->unkD0 + 0x80) & 0xFFF;
    if (func_80190350(5) != 0) {
        stepX = 0xC0;
        stepY = 0x40;
        scale.vx = scale.vy = scale.vz = ONE;
    } else {
        stepX = 0x60;
        stepY = 0x40;
        scale.vx = scale.vy = scale.vz = 0x200;
    }
    from = D_801D3820;
    vert = D_801D3980;
    swayX = 0;
    swayY = 0;
    angleX = arg1->unkCE;
    angleY = arg1->unkD0;
    rot = &mtx;
    effectMatrixIdentity(rot);
    effectMatrixRotY(rot, arg1->unk3C.vy);
    effectMatrixRotX(rot, arg1->unk3C.vx);
    ScaleMatrix(rot, &scale);
    gte_SetRotMatrix(rot);
    for (j = 0; j < arg1->unkCC + 1; j++) {
        for (i = 0; i < 4; i++) {
            *vert = *from;
            vert->vx += rsin(angleX) * swayX / ONE;
            vert->vy += rsin(angleY) * swayY / ONE;
            vert->vz = vert->vz;
            gte_ldv0(vert);
            gte_mvmva(1, 0, 0, 3, 0);
            gte_stsv(vert);
            vert->vx += entity->pos.vx;
            vert->vy += entity->pos.vy;
            vert->vz += entity->pos.vz;
            from++;
            vert++;
        }
        angleX = (angleX + 0x100) & 0xFFF;
        angleY = (angleY + 0x200) & 0xFFF;
        swayX += stepX;
        swayY += stepY;
    }
    colour = D_801D3AE0;
    for (j = 0; j < arg1->unkCC + 1; j++) {
        for (i = 0; i < 4; i++) {
            switch (j) {
            case 0:
                *colour = arg1->unk44;
                break;
            case 1:
                if (i == 0 || i == 3) {
                    *colour = arg1->unk44;
                } else {
                    *colour = arg1->unk48;
                }
                break;
            default:
                if (j == arg1->unkCC) {
                    *colour = arg1->unk44;
                } else if (j == arg1->unkCC - 1) {
                    if (i == 0 || i == 3) {
                        *colour = arg1->unk44;
                    } else {
                        *colour = arg1->unk48;
                    }
                } else {
                    if (i == 0 || i == 3) {
                        *colour = arg1->unk44;
                    } else {
                        *colour = arg1->unk4C;
                    }
                }
                break;
            }
            colour++;
        }
    }
    vert = D_801D3980;
    colour = D_801D3AE0;
    gte_SetTransMatrix(&D_800F02C8);
    gte_SetRotMatrix(&D_800F02C8);
    for (j = 0; j < arg1->unkCC; j++) {
        for (i = 0; i < 3; i++) {
            poly->tag = *tag;
            *(u32 *)&poly->r0 = *(u32 *)&colour[0];
            *(u32 *)&poly->r1 = *(u32 *)&colour[1];
            *(u32 *)&poly->r2 = *(u32 *)&colour[4];
            *(u32 *)&poly->r3 = *(u32 *)&colour[5];
            if (j & 1) {
                *(u32 *)&poly->u0 = arg1->unk60[i];
                *(u32 *)&poly->u1 = arg1->unk78[i];
                *(u32 *)&poly->u2 = arg1->unk90[i];
                *(u32 *)&poly->u3 = arg1->unkA8[i];
            } else {
                *(u32 *)&poly->u0 = arg1->unk6C[i];
                *(u32 *)&poly->u1 = arg1->unk84[i];
                *(u32 *)&poly->u2 = arg1->unk9C[i];
                *(u32 *)&poly->u3 = arg1->unkB4[i];
            }
            gte_ldv3(&vert[0], &vert[1], &vert[4]);
            gte_rtpt();
            gte_stsxy3_gt3(poly);
            gte_ldv0(&vert[5]);
            gte_rtps();
            gte_stsxy(&poly->x3);
            gte_avsz4();
            gte_stotz(&otz);
            otz >>= 2;
            twin = (DR_TWIN *)(poly + 1);
            setTexWindow(twin, &arg1->unk50);
            addPrim(&ot[otz], twin);
            twin++;
            addPrim(&ot[otz], poly);
            setTexWindow(twin, &arg1->unk58);
            addPrim(&ot[otz], twin);
            poly = (POLY_GT4 *)(twin + 1);
            vert++;
            colour++;
        }
        vert++;
        colour++;
    }
    g_effectPrimCursor = poly;
    if (((entity->unk024 + entity->unk0DE) & 1) == 0 && arg1->unkCC >= 4 && arg1->unk4C.r >= 0x40) {
        task = effectSpawnTask(&D_801CF130, func_801A287C, 0xE0, entity);
        for (i = 0; i < 4; i++) {
            SVECTOR pos;

            column = rand() % 4;
            row = rand() % (arg1->unkCC + 1);
            if (func_80190350(5) != 0) {
                row = arg1->unkCC - row / 2;
            } else {
                row = row / 2;
            }
            vert = &D_801D3980[column + row * 4];
            pos = *vert;
            pos.vx += (vert[1].vx - vert[0].vx) * (rand() & 0xF) / 16;
            pos.vy += (vert[4].vy - vert[0].vy) * (rand() & 0xF) / 16;
            pos.vz += (vert[4].vz - vert[0].vz) * (rand() & 0xF) / 16;
            task->unk6C[i].vx = pos.vx;
            task->unk6C[i].vy = pos.vy;
            task->unk6C[i].vz = pos.vz;
            if (func_80190350(5) != 0) {
                task->unk6C[i].vy += (rand() & 0x3FF) - 0x200;
            }
        }
    }
}

void func_801A63CC(EffectEntity *entity) {
    entity->pos.vx = 0x80;
    entity->pos.vy = -0x500;
    entity->pos.vz = D_801A9128->unk0.vz;
    switch (entity->unk0DE) {
    case 0:
        if (entity->unk024 >= 45) {
            entity->pc++;
        }
        break;
    case 1:
        if (entity->unk024 >= 65) {
            entity->pc++;
        }
        break;
    case 2:
        if (entity->unk024 >= 85) {
            entity->pc++;
        }
        // fallthrough
    case 3:
        if (entity->unk024 >= 105) {
            entity->pc++;
        }
        break;
    }
}

void func_801A649C(EffectEntity *entity) {
    func_801A54BC(entity, &D_801D34D0[entity->unk0DE], entity->unk0DE);
    entity->pc++;
}

void func_801A6504(EffectEntity *entity) {
    func_801A5908(entity, &D_801D34D0[entity->unk0DE]);
    if (func_80190350(7) != 0) {
        entity->unk0DC = 0;
        entity->pc++;
    } else if (D_801D34D0[entity->unk0DE].unkCC == 10) {
        switch (entity->unk0DE) {
        case 0:
            entity->unk0DC = (rand() & 3) + 2;
            break;
        case 1:
            entity->unk0DC = 0;
            break;
        case 2:
            entity->unk0DC = (rand() & 3) + 4;
            break;
        case 3:
            entity->unk0DC = (rand() & 3) + 6;
            break;
        }
        entity->pc++;
    }
}

void func_801A664C(EffectEntity *entity) {
    func_801A5908(entity, &D_801D34D0[entity->unk0DE]);
    entity->unk0DC--;
    if (func_80190350(7) != 0 || entity->unk0DC <= 0) {
        entity->pc++;
    }
}

void func_801A66E0(EffectEntity *entity) {
    func_801A5908(entity, &D_801D34D0[entity->unk0DE]);
    if (func_801A580C(&D_801D34D0[entity->unk0DE]) == 1) {
        if (func_80190350(7) != 0) {
            entity->flags |= EFFECT_FLAG_STOP;
            entity->pc++;
        } else {
            entity->pc = 1;
        }
    }
}

void func_801A67A8(EffectEntity *arg0) {
}

s32 func_801A67B0(EffectEntity *arg0) {
    EffectHandler handlers[6] = {
        func_801A63CC, func_801A649C, func_801A6504, func_801A664C,
        func_801A66E0, func_801A67A8
    };

    handlers[arg0->pc](arg0);
    arg0->unk024++;
    if (arg0->flags & EFFECT_FLAG_STOP) {
        if (arg0->wait != 0) {
            return 0;
        }
        effectReleaseWait(arg0);
        return 2;
    }
    return 0;
}

void func_801A6868(EffectEntity *entity) {
    if (func_80190370(1) != 0) {
        func_801A0148();
        func_801A0178(&D_801C34F0, &D_801A9128->unk8, 0);
        entity->pc++;
    }
}

static void func_801A68D0(EffectEntity *entity) {
    if (func_8019FC2C() == 1) {
        entity->pc++;
    }
}

void func_801A6914(EffectEntity *entity) {
    if (func_80190370(2) != 0) {
        func_801A0178(&D_801C3538, &D_801A9128->unk8, 0);
        entity->pc++;
    }
}

void func_801A6970(EffectEntity *entity) {
    func_8019FC2C();
    if (func_80190370(3) != 0) {
        func_801A0178(&D_801C3580, &D_801A9128->unk0, 0);
        entity->pc++;
    }
}

void func_801A69CC(EffectEntity *entity) {
    func_8019FC2C();
    if (func_80190370(4) != 0) {
        func_801A0178(&D_801C35C8, &D_801A9128->unk0, 0);
        entity->pc++;
    }
}

void func_801A6A28(EffectEntity *entity) {
    if (func_8019FC2C() == 1) {
        func_801A0758(&D_801C34E0);
        entity->unk0DC = 104;
        entity->pc++;
    }
}

void func_801A6A78(EffectEntity *entity) {
    // func_801A07F8 takes no argument, but the match needs the table passed.
    ((void (*)(func_801A0758_arg0 *))func_801A07F8)(&D_801C34E0);
    entity->unk0DC--;
    if (entity->unk0DC <= 0) {
        entity->pc++;
    }
}

void func_801A6AD4(EffectEntity *entity) {
    if (func_80190288(5) != 0) {
        entity->pc++;
    }
}

void func_801A6B18(EffectEntity *entity) {
    if (func_80190370(5) != 0) {
        func_801A0178(&D_801C3610, &D_801A9128->unk0, 0);
        entity->unk0DC = 32;
        entity->pc++;
    }
}

void func_801A6B74(EffectEntity *entity) {
    func_8019FC2C();
    entity->unk0DC--;
    if (entity->unk0DC <= 0) {
        entity->pc++;
    }
}

void func_801A6BC8(EffectEntity *entity) {
    func_8019FC2C();
    if (func_80190288(6) != 0) {
        entity->pc++;
    }
}

void func_801A6C10(EffectEntity *entity) {
    func_8019FC2C();
    if (func_80190370(6) != 0) {
        func_801A0178(&D_801C3658, &D_801A9128->unk8, 0);
        entity->pc++;
    }
}

void func_801A6C70(EffectEntity *entity) {
    func_8019FC2C();
    if (func_80190370(8) != 0) {
        entity->pc++;
    }
}

void func_801A6CB8(EffectEntity *entity) {
    func_801A0170();
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A6CF8(EffectEntity *entity) {
}

s32 func_801A6D00(EffectEntity *entity) {
    EffectHandler handlers[15] = {
        func_801A6868, func_801A68D0, func_801A6914, func_801A6970, func_801A69CC, func_801A6A28,
        func_801A6A78, func_801A6AD4, func_801A6B18, func_801A6B74, func_801A6BC8, func_801A6C10,
        func_801A6C70, func_801A6CB8, func_801A6CF8
    };

    handlers[entity->pc](entity);

    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

static void func_801A6DD4(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx = 0x600;
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint->b = 0;
        tint->g = 0;
        tint->r = 0;
        tint++;
    }
    entity->pc++;
}

void func_801A6E24(EffectEntity *entity) {
    BattleTint *tint;
    s32 i;

    if (func_80190350(3) != 0) {
        tint = D_800EF738;
        entity->pos.vx = 0x1000;
        for (i = 0; i < 4; i++) {
            tint->level = entity->pos.vx;
            tint++;
        }
        func_80190390();
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A6E9C(EffectEntity *entity) {
}

s32 func_801A6EA4(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A6DD4, func_801A6E24, func_801A6E9C };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801A6F44(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    func_801903C4();
    entity->pos.vx = 0x800;
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint->r = tint->g = tint->b = 0;
        tint++;
    }
    entity->pc++;
}

void func_801A6FC0(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx -= 0x200;
    if (entity->pos.vx <= 0) {
        entity->pos.vx = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

void func_801A701C(EffectEntity *entity) {
}

s32 func_801A7024(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A6F44, func_801A6FC0, func_801A701C };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801A70C4(EffectEntity *entity) {
    BattleEffectSlot *slot = &((func_801A1788_arg0 *)entity)->parts.unk30;
    func_801A2438_arg0 *task;
    s16 index;
    s32 angle;
    s32 i;

    for (i = 0; i < 4; i++) {
        index = rand() % 12;
        angle = rand() & 0xFFF;
        task = effectSpawnTask(&D_801CF130, func_801A1F44, 0xE0, entity);
        func_800B3960(slot, D_801C36A0[index], angle, &task->unk6C[i]);
        task->unk8C[i].vy = (rand() & 0xFF) + 0x100;
    }
}

void func_801A71DC(EffectEntity *entity) {
    BattleEffectSlot *slot = &((func_801A1788_arg0 *)entity)->parts.unk30;
    func_801A2438_arg0 *task;
    s16 index;
    s32 angle;
    s32 i;

    for (i = 0; i < 2; i++) {
        index = rand() % 4;
        angle = rand() & 0xFFF;
        task = effectSpawnTask(&D_801CF130, func_801A2190, 0xE0, entity);
        func_800B3960(slot, D_801C36B8[index], angle, &task->unk6C[i]);
        task->unk8C[i].vx = (rand() & 0x3FF) - 0x200;
        task->unk8C[i].vy = (rand() & 0x3FF) - 0x200;
        task->unk8C[i].vz = (rand() & 0x3FF) - 0x200;
    }
}

void func_801A72F8(EffectEntity *entity) {
    func_801A1788_arg0 *arg0 = (func_801A1788_arg0 *)entity;

    arg0->parts.unk30.unk028.cv.r = arg0->parts.unk30.unk028.cv.g = arg0->parts.unk30.unk028.cv.b = 24;
    arg0->parts.unk30.pos.vx = 0;
    arg0->parts.unk30.pos.vy = -0x1E0;
    arg0->parts.unk30.pos.vz = 0xCC0;
    arg0->parts.unk30.unk030 = &arg0->parts.unk114;
    arg0->parts.unk114.vx = arg0->parts.unk114.vy = arg0->parts.unk114.vz = ONE;
    func_801A1848(entity, 0);
    entity->pc++;
}

void func_801A7370(EffectEntity *entity) {
    func_801A1788_arg0 *arg0 = (func_801A1788_arg0 *)entity;

    func_801A187C(entity);
    if (func_80190350(4) != 0) {
        arg0->parts.unk30.unk028.cv.r = arg0->parts.unk30.unk028.cv.g = arg0->parts.unk30.unk028.cv.b = 32;
        entity->pc++;
    }
}

void func_801A73C0(EffectEntity *entity) {
    if (D_801A9128->unk46 >= 18) {
        func_800C4764(D_801A93C4, 1, 0x80);
        func_800C4A00(0x80, 1, 0x7F);
        func_801A1848(entity, 1);
        entity->pc++;
    }
}

void func_801A743C(EffectEntity *entity) {
    if (entity->unk136 >= 10 && entity->unk136 < 56) {
        func_801A70C4(entity);
    }
    if (entity->unk136 >= 30) {
        func_801A71DC(entity);
    }
    func_801A187C(entity);
    ((func_801A1788_arg0 *)entity)->parts.unk30.unk028.cv.r += 4;
    if (((func_801A1788_arg0 *)entity)->parts.unk30.unk028.cv.r >= 0x80) {
        ((func_801A1788_arg0 *)entity)->parts.unk30.unk028.cv.r = 0x80;
        entity->pc++;
    }
    ((func_801A1788_arg0 *)entity)->parts.unk30.unk028.cv.g = ((func_801A1788_arg0 *)entity)->parts.unk30.unk028.cv.b = ((func_801A1788_arg0 *)entity)->parts.unk30.unk028.cv.r;
}

void func_801A74E4(EffectEntity *entity) {
    if (entity->unk136 >= 10 && entity->unk136 < 56) {
        func_801A70C4(entity);
    }
    if (entity->unk136 >= 30) {
        func_801A71DC(entity);
    }
    if (func_801A1918(entity) == 1) {
        func_801A1848(entity, 2);
        entity->pc++;
    }
}

void func_801A7570(EffectEntity *entity) {
    func_801A71DC(entity);
    func_801A187C(entity);
    if (func_80190350(5) != 0) {
        entity->pc++;
    }
}

void func_801A75C0(EffectEntity *entity) {
    func_801A187C(entity);
    if (func_80190350(6) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A7610(EffectEntity *entity) {
}

s32 func_801A7618(EffectEntity *entity) {
    EffectHandler handlers[8] = {
        func_801A72F8, func_801A7370, func_801A73C0, func_801A743C, func_801A74E4, func_801A7570,
        func_801A75C0, func_801A7610
    };

    handlers[entity->pc](entity);
    if (!(entity->flags & EFFECT_FLAG_DONE)) {
        g_effectPrimCursor =
            (void *)func_801A1978((func_801A1788_arg0 *)entity, &D_801C68F0, (s32)g_effectPrimCursor);
    }
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

static void func_801A7714(EffectEntity *entity) {
    if (func_8019EF38() == 1) {
        entity->pc++;
    }
}

void func_801A7758(EffectEntity *entity) {
    if (entity->unk024 >= 4) {
        D_801A9128->unk52 = startVibration(D_801D3B90, 1, 0x80);
        effectSpawnTask(&D_801CF130, func_801A6D00, 0xE0, entity);
        entity->pc++;
    }
}

void func_801A77D8(EffectEntity *entity) {
    if (func_80190288(1) != 0) {
        entity->pc++;
    }
}

void func_801A781C(EffectEntity *entity) {
    if (func_80190350(1) != 0) {
        func_800C4764(D_801A912C, 1, 0x80);
        entity->pc++;
    }
}

static void func_801A7870(EffectEntity *entity) {
    if (D_801C38AC->unk166 == 0) {
        func_8019ED98(0);
        entity->pc++;
    } else if (D_801A9128->unk46 >= 29) {
        func_8019ED98(1);
    }
}

static void func_801A78EC(EffectEntity *entity) {
    if (D_801A9128->unk46 >= 30) {
        entity->pc++;
    }
}

void func_801A7924(EffectEntity *entity) {
    if (func_80190288(2) != 0) {
        entity->pc++;
    }
}

void func_801A7968(EffectEntity *entity) {
    if (func_80190350(2) != 0) {
        entity->pc++;
    }
}

static void func_801A79AC(EffectEntity *entity) {
    if (func_8019EF38() == 1) {
        entity->pc++;
    }
}

void func_801A79F0(EffectEntity *entity) {
    func_801A0C50_arg0 *task;

    if (D_801A9128->unk46 >= 26) {
        entity->unk040.vz = 6;
        task = effectSpawnTask(&D_801C3D00, func_801A0B8C, 0x40, entity);
        task->unk34 = D_801C36C0;
        task->unk38 = 0;
        entity->pc++;
    }
}

void func_801A7A70(EffectEntity *entity) {
    entity->unk040.vz--;
    if (entity->unk040.vz <= 0) {
        if (D_801C38AC->unk166 == 0) {
            func_8019ED98(0);
            entity->pc++;
        } else {
            func_8019ED98(1);
        }
    }
}

void func_801A7AEC(EffectEntity *entity) {
    if (func_80190288(3) != 0) {
        func_800C4764(D_801A92E8, 1, 0x80);
        entity->pc++;
    }
}

void func_801A7B40(EffectEntity *entity) {
    if (func_80190350(3) != 0) {
        func_801904C0();
        entity->pc++;
    }
}

static void func_801A7B8C(EffectEntity *entity) {
    if (D_801A9128->unk46 >= 46) {
        entity->pc++;
    }
}

void func_801A7BC4(EffectEntity *entity) {
    if (func_80190288(4) != 0) {
        entity->pc++;
    }
}

void func_801A7C08(EffectEntity *entity) {
    if (func_80190350(5) != 0) {
        func_80190528();
        entity->pc++;
    }
}

void func_801A7C54(EffectEntity *entity) {
    if (func_80190350(6) != 0) {
        func_800C4764(D_801A95A0, 1, 0x80);
        entity->pc++;
    }
}

static void func_801A7CA8(EffectEntity *entity) {
    if (func_8019EF38() == 1) {
        entity->pc++;
    }
}

static void func_801A7CEC(EffectEntity *entity) {
    if (D_801C38AC->unk166 == 0) {
        func_8019ED2C(0);
        entity->pc++;
    } else if (D_801A9128->unk46 >= 29) {
        func_8019ED2C(1);
    }
}

static void func_801A7D68(EffectEntity *entity) {
    if (D_801A9128->unk46 >= 31) {
        entity->pc++;
    }
}

void func_801A7DA0(EffectEntity *entity) {
    if (func_80190288(7) != 0) {
        entity->pc++;
    }
}

void func_801A7DE4(EffectEntity *entity) {
    if (func_80190350(7) != 0) {
        entity->pc++;
    }
}

void func_801A7E28(EffectEntity *entity) {
    if (D_801A9128->unk46 >= 2) {
        D_801A9128->unk48 = 1;
        entity->unk040.vz = 8;
        entity->pc++;
    }
}

void func_801A7E68(EffectEntity *entity) {
    if (--entity->unk040.vz <= 0) {
        entity->pc++;
    }
}

void func_801A7E9C(EffectEntity *entity) {
    if (func_80190288(8) != 0) {
        stopVibration(D_801A9128->unk52);
        entity->pc++;
    }
}

void func_801A7EF4(EffectEntity *entity) {
    if (func_80190350(8) != 0) {
        entity->pc++;
    }
}

void func_801A7F38(EffectEntity *entity) {
    if (func_80190288(9) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A7F84(EffectEntity *entity) {
}

s32 func_801A7F8C(EffectEntity *entity) {
    EffectHandler handlers[28] = {
        func_801A7714, func_801A7758, func_801A77D8, func_801A781C, func_801A7870, func_801A78EC,
        func_801A7924, func_801A7968, func_801A79AC, func_801A79F0, func_801A7A70, func_801A7AEC,
        func_801A7B40, func_801A7B8C, func_801A7BC4, func_801A7C08, func_801A7C54, func_801A7CA8,
        func_801A7CEC, func_801A7D68, func_801A7DA0, func_801A7DE4, func_801A7E28, func_801A7E68,
        func_801A7E9C, func_801A7EF4, func_801A7F38, func_801A7F84
    };

    func_801902CC(entity);
    handlers[entity->pc](entity);

    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801A8050(EffectEntity *entity) {
}
