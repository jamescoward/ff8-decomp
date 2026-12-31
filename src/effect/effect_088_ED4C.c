/**
 * @file effect_088_ED4C.c
 * @brief Invincible Moon
 */
#include "common.h"
#include "effect/effect_088_ED4C.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "battle/bc_object1.h"
#include "battle/bc_object11.h"
#include "effect/lib/func_801A0370.h"
#include "effect/lib/func_801A29E8.h"
#include "effect/effect_088_1E44.h"
#include "effect/effect_088_DBAC.h"
#include "effect/lib/func_801A520C.h"
#include "effect/effect_088_588C.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"
#include "battle/bc_object16.h"
#include "battle/bc_object14.h"
#include "effect/lib/common.h"
#include "effect/effect_088.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/rotz.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "battle/bc_object12.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "psxsdk/libc.h"
#include "effect/lib/step.h"

void func_801B559C(EffectEntity *entity);

void func_801B5550(EffectEntity *entity);

void func_801B550C(EffectEntity *entity);

static void func_801B54D4(EffectEntity *entity);

void func_801B5488(EffectEntity *entity);

void func_801B542C(EffectEntity *entity);

void func_801B53F0(EffectEntity *entity);

void func_801B539C(EffectEntity *entity);

void func_801B5340(EffectEntity *entity);

void func_801B52EC(EffectEntity *entity);

void func_801B52A8(EffectEntity *entity);

void func_801B5274(EffectEntity *entity);

static void func_801B5230(EffectEntity *entity);

void func_801B51E4(EffectEntity *entity);

void func_801B5164(EffectEntity *entity);

s32 func_801B55A4(EffectEntity *entity);

void func_801B2CEC(EffectEntity *entity);

static s32 func_801B0950(EffectEntity *entity);

void func_801B052C(void);

void func_801B3690(EffectEntity *entity);

void func_801B3338(EffectEntity *entity);

void func_801B32F8(EffectEntity *entity);

void func_801B32B4(EffectEntity *entity);

static void func_801B3270(EffectEntity *entity);

void func_801B3218(EffectEntity *entity);

void func_801B31C0(EffectEntity *entity);

void func_801B3164(EffectEntity *entity);

void func_801B3104(EffectEntity *entity);

void func_801B30A0(EffectEntity *entity);

void func_801B3044(EffectEntity *entity);

void func_801B2FEC(EffectEntity *entity);

void func_801B2F94(EffectEntity *entity);

void func_801B2F1C(EffectEntity *entity);

void func_801B2EC4(EffectEntity *entity);

void func_801B2E68(EffectEntity *entity);

void func_801B2E30(EffectEntity *arg0);

void func_801B16E0(void);

s32 func_801B1C38(D_801E05F0_unk0 *arg0, s16 *arg1);

void func_801B0F6C(void);

static s32 func_801B1B40(D_801E05F0_unk0 *arg0, s16 *arg1);

typedef struct {
    /** 0x00 */ s16 **unk0;
    /** 0x04 */ s16 **unk4;
    /** 0x08 */ s16 **unk8;
    /** 0x0C */ s16 **unkC;
} func_801B1CC8_arg0;

void func_801B1AA4(D_801E05F0_unk0 *arg0, s16 *arg1);

#define FUNC_801B1B40_END 0x7FFF

#define FUNC_801B1AA4_VALUE_7FFE 0x7FFE

s32 func_801B2410(EffectEntity *entity);

s32 func_801B24AC(EffectEntity *entity);

void func_801B23DC(EffectEntity *entity, s16 arg1);

typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 wait;
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad2A[0x78 - 0x2A];
    /** 0x78 */ SVECTOR unk78;
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x90 - 0x84];
} func_801B3DCC_task;

typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 wait;
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad2A[0x78 - 0x2A];
    /** 0x78 */ SVECTOR unk78;
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x90 - 0x84];
} func_801B37F4_task;

// The 0x9C-byte tasks of func_801B36E4 start like the record that func_801A588C draws, and have a battle slot at 0x8C, where
// EffectEntity has a halfword.
typedef struct {
    /** 0x00 */ func_801A588C_arg0 unk0;
    /** 0x54 */ u8 pad54[0x8C - 0x54];
    /** 0x8C */ BattleEffectSlot *unk8C;
    /** 0x90 */ u8 pad90[0x9C - 0x90];
} func_801B35E4_arg0;

void func_801B5C84(EffectEntity *entity);

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 unk5[1][2];
} func_801B27C8_record;

static void func_801B2BA0(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

/**
 * The 0x474-byte task that func_801AFC88 spawns keeps a model pointer, a word and an s16 at 0x74, 0x78 and 0x82, where
 * EffectEntity has two s16s and padding. From 0x94 to its end it is a pose buffer, where EffectEntity has an
 * attachment and other fields.
 */
typedef struct {
    /** 0x00 */ u8 pad00[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ u8 pad24[0x29 - 0x24];
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad2A[0x50 - 0x2A];
    /** 0x50 */ VECTOR unk50;
    /** 0x60 */ u8 pad60[0x74 - 0x60];
    /** 0x74 */ EffectPoseModel *unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ u8 pad7C[0x80 - 0x7C];
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x94 - 0x84];
    /** 0x94 */ s32 unk94[241];
    /** 0x458 */ BattleEffectSlot *unk458;
    /** 0x45C */ u8 pad45C[0x474 - 0x45C];
} func_801AFF5C_arg0;

static s32 func_801AF668(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2);

void func_801AEE50(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

s32 func_801AFD00(func_801A745C_arg0 *arg0);

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13C - 0xCC];
    /** 0x13C */ s16 unk13C;
} func_801B2294_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13A - 0xCC];
    /** 0x13A */ s16 unk13A;
} func_801B2264_arg0;

void func_801B1F3C(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

struct func_801B16E8_arg0 {
    /** 0x00 */ u16 *unk0;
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
};

extern func_801B16E8_arg0 D_801E6D54;

extern func_801B16E8_arg0 D_801E6D0C;

extern func_801B16E8_arg0 D_801E6BA4;

extern func_801B16E8_arg0 D_801E6B5C;

extern func_801B16E8_arg0 D_801E6A84;

extern func_801B16E8_arg0 D_801E6ACC;

extern func_801B16E8_arg0 D_801E6B14;

extern func_801B16E8_arg0 D_801E6BEC;

extern func_801B16E8_arg0 D_801E6A3C;

extern func_801B16E8_arg0 D_801E6C34;

extern func_801B16E8_arg0 D_801E6C7C;

extern func_801B16E8_arg0 D_801E6CC4;

void func_801B16E8(func_801B16E8_arg0 *arg0, SVECTOR *arg1, s16 arg2);

typedef struct {
    /** 0x00 */ u8 pad00[0x04];
    /** 0x04 */ s32 unk04;
    /** 0x08 */ s32 unk08;
    /** 0x0C */ s32 unk0C;
    /** 0x10 */ s32 unk10;
} func_801B231C_arg1;

// unk30 overlaps EffectEntity's fields from unk030 to unk0C4, which hold separate values in other scripts.
typedef union {
    EffectEntity entity;
    struct {
        /** 0x000 */ u8 pad0[0x30];
        /** 0x030 */ BattleEffectSlot unk30;
        /** 0x0CC */ EffectMesh unkCC;
        /** 0x0DC */ D_800F05F0_Entry unkDC;
        /** 0x110 */ u8 pad110[0x114 - 0x110];
        /** 0x114 */ VECTOR unk114;
        /** 0x124 */ u8 pad124[0x134 - 0x124];
        /** 0x134 */ s16 unk134;
        /** 0x136 */ u8 pad136[0x13E - 0x136];
        /** 0x13E */ s16 unk13E;
        /** 0x140 */ u8 pad140[0x160 - 0x140];
    } parts;
} func_801B231C_arg0;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801B250C_scratch;

s32 func_801B250C(func_801B231C_arg0 *arg0, func_800BB368_out *arg1, s32 arg2);

extern s32 D_801E9AA8;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
} func_801AF668_depth;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s16 unk8[4];
    /** 0x10 */ s16 unk10[4];
} func_801AF668_colour;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_801AF668_anim;

typedef union {
    s32 *word;
    u16 *half;
    s16 *shalf;
    func_801AF668_colour *colour;
    func_801AF668_depth *depth;
    func_801AF668_anim *anim;
} func_801AF668_slot;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801AF668_depthKey;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4[2];
    /** 0x08 */ s32 unk8[3];
} func_801AF668_animKey;

typedef union {
    s32 *word;
    u16 *half;
    func_801AF668_depthKey *depth;
    func_801AF668_animKey *anim;
} func_801AF668_table;

static s32 *func_801AF45C(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5);

#define FUNC_801AF3F4_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801AF3F4_arg1;

static void func_801AF3F4(s32 arg0, func_801AF3F4_arg1 *arg1, s32 *arg2);

#define FUNC_801AF38C_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_801AF38C_arg1;

static void func_801AF38C(s32 arg0, func_801AF38C_arg1 *arg1, s16 *arg2);

s32 func_801B119C(void);

s32 func_801B04D8(void);

void func_801B2A10(SVECTOR *arg0);

static s32 func_801B59B0(EffectEntity *entity);

void func_801B4258(EffectEntity *entity);

void func_801B41E0(EffectEntity *entity);

void func_801B40D4(EffectEntity *entity);

void func_801B3EB0(EffectEntity *entity);

void func_801B3DCC(EffectEntity *entity);

void func_801B3DA0(EffectEntity *entity);

void func_801B38D8(EffectEntity *entity);

void func_801B37F4(EffectEntity *entity);

void func_801B37C8(EffectEntity *entity);

void func_801B59A8(EffectEntity *entity);

void func_801B5980(EffectEntity *entity);

void func_801B5940(EffectEntity *entity);

void func_801B5864(EffectEntity *entity);

void func_801B57EC(EffectEntity *entity);

void func_801B352C(EffectEntity *entity);

static void func_801B34D0(EffectEntity *entity);

void func_801B34A4(EffectEntity *entity);

static void func_801B3448(EffectEntity *entity);

static void func_801B33FC(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

void func_801B1E94(EffectEntity *entity);

void func_801B1E4C(EffectEntity *entity);

static void func_801B1DF0(EffectEntity *entity);

void func_801B0C84(EffectEntity *entity);

void func_801B0BE0(EffectEntity *entity);

void func_801B09F0(EffectEntity *entity);

void func_801B0948(EffectEntity *entity);

void func_801B08A4(EffectEntity *entity);

void func_801B066C(EffectEntity *entity);

void func_801B0130(EffectEntity *entity);

void func_801B0088(EffectEntity *entity);

void func_801B0040(EffectEntity *entity);

void func_801AFFC0(EffectEntity *entity);

void func_801AED4C(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

void func_801AEE50(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    func_801AEE50_arg2 *req = (func_801AEE50_arg2 *)arg2;
    func_801A4EC0_arg0 *prim;
    s32 *model;
    EffectVertexAnim *anim;
    SVECTOR *verts;
    MATRIX m;
    SVECTOR pos;
    VECTOR scale;
    MATRIX scaleMtx;
    EffectTri *cursor;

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
        func_801AED4C((EffectVertexAnim *)prim->unk0, arg1->frameA, arg1->frameB, arg1->weight, req->unk48);
        prim->unk4 = (u32 *)req->unk48;
    }
    effectMatrixSetRotZXY((SVECTOR *)arg1->rot, &m);
    pos.vx = arg1->pos[0];
    pos.vy = arg1->pos[1];
    pos.vz = arg1->pos[2];
    // The match needs pos stored a second time.
    pos.vx = pos.vx;
    pos.vy = pos.vy;
    pos.vz = pos.vz;
    gte_SetRotMatrix(&req->unk0);
    gte_ldv0(&pos);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stlvnl(m.t);
    MulMatrix2(&req->unk0, &m);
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
        prim->unk14 = EFFECT_EMIT_VERTS_SET;
    } else {
        prim->unk14 = EFFECT_EMIT_VERTS_SET | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    }
    prim->unkC = arg1->depth;
    if (prim->unkC != 0) {
        prim->unk14 |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
        *(u32 *)&prim->unk8 = *(u32 *)&arg1->colour;
    }
    prim->unk10 = req->unk58;
    if (req->unk56 == 1 && arg1->mesh == 0) {
        prim->unk18 = 0;
        prim->unk1A = req->unk4E;
        prim->unk1C.x = prim->unk1C.y = 0;
        prim->unk1C.w = prim->unk1C.h = 256;
        prim->unk24.x = prim->unk24.y = 0;
        // The match needs the width stored before the height.
        prim->unk24.w = 128;
        prim->unk24.h = 128;
    } else {
        prim->unk18 = 0;
        prim->unk1A = 0;
        prim->unk1C.x = prim->unk1C.y = 0;
        prim->unk1C.w = prim->unk1C.h = 256;
        prim->unk24.x = prim->unk24.y = 0;
        prim->unk24.w = prim->unk24.h = 256;
    }
    // The match needs the cursor kept in a local before it is stored back.
    cursor = func_801A4EC0(prim, D_800FA5E8->ot, 2, (EffectTri *)D_800FA5F0);
    D_800FA5F0 = (s32)cursor;
    func_800B36B8(sizeof(func_801A4EC0_arg0));
}

static void func_801AF20C(EffectPoseModel *arg0, s32 *arg1, s32 arg2) {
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

static void func_801AF38C(s32 arg0, func_801AF38C_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_801AF38C_END) {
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

static void func_801AF3F4(s32 arg0, func_801AF3F4_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_801AF3F4_END) {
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

static s32 *func_801AF45C(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5) {
    s32 *cursor = *arg2;
    s32 *vel;
    s32 *acc;
    s32 *pos;

    if (D_801E89F8 != 0) {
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
        func_801AF3F4(arg4, (func_801AF3F4_arg1 *)(arg1 + *cursor++), arg3);
        arg5[0] = *arg3++ >> 16;
        arg5[1] = *arg3++ >> 16;
        arg5[2] = *arg3++ >> 16;
    } else if (arg0 & (EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_VEL0) {
        func_801AF3F4(arg4, (func_801AF3F4_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    } else if (arg0 & EFFECT_POSE_ACC0) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_ACC0) {
        func_801AF3F4(arg4, (func_801AF3F4_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    }
    *arg2 = cursor;
    return arg3;
}

static s32 func_801AF668(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2) {
    EffectPartPose part;
    s32 *cursor;
    EffectPoseParts *parts;
    s32 *offset;
    func_801AF668_table depthTab;
    func_801AF668_table animTab;
    u8 *entry;
    func_801AF668_slot slot;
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
        slot.word = func_801AF45C(flags, entry, &cursor, slot.word, arg0[1], part.pos);
        slot.word = func_801AF45C(flags >> 3, entry, &cursor, slot.word, arg0[1], part.rot);
        slot.word = func_801AF45C(flags >> 6, entry, &cursor, slot.word, arg0[1], part.scale);

        if (D_801E89F8 != 0) {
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
            func_801AF38C(arg0[1], (func_801AF38C_arg1 *)(entry + *cursor++), slot.shalf);

            part.colour.r = *slot.half++ >> 8;
            part.colour.g = *slot.half++ >> 8;
            part.colour.b = *slot.half >> 8;
            part.colour.cd = 0;
            slot.word++;
        } else if (flags & (EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_VEL3) {
            func_801AF38C(arg0[1], (func_801AF38C_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        } else if (flags & EFFECT_POSE_ACC3) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_ACC3) {
            func_801AF38C(arg0[1], (func_801AF38C_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            if (D_801E89F8 == 0) {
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
                if (depthKey == FUNC_801AF38C_END) {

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
            if (D_801E89F8 == 0) {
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
                if (animKey == FUNC_801AF38C_END) {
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
    if (D_801E89F8 == 0) {
        arg0[1]++;
    }
    return frames - arg0[1];
}

EffectEntity *func_801AFC88(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2, s16 arg3, s16 arg4, s16 arg5) {
    func_801AFF5C_arg0 *task;

    task = effectSpawnTask(&D_801EFFE4, arg1, sizeof(func_801AFF5C_arg0), arg0);
    task->unk74 = arg2;
    task->unk78 = arg3;
    task->unk80 = arg4;
    task->unk82 = arg5;
    return (EffectEntity *)task;
}

s32 func_801AFD00(func_801A745C_arg0 *arg0) {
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
    req.unk48 = D_801E9D14;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    return func_801AF668(arg0->unk94, func_801AEE50, (EffectDrawRequest *)&req);
}

void func_801AFE30(func_801A745C_arg0 *arg0) {
    func_801A66E0_arg2 req;

    req.unk0 = arg0->unk30;
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801E9D14;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    func_801AF668(arg0->unk94, func_801AEE50, (EffectDrawRequest *)&req);
}

void func_801AFF5C(EffectEntity *entity) {
    func_801AFF5C_arg0 *task = (func_801AFF5C_arg0 *)entity;
    func_801AEE50_arg2 req;

    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = entity->pos.vx;
    req.unk0.t[1] = entity->pos.vy;
    req.unk0.t[2] = entity->pos.vz;
    req.unk48 = D_801E9D14;
    func_801AF668(task->unk94, func_801AEE50, (EffectDrawRequest *)&req);
}

void func_801AFFC0(EffectEntity *entity) {
    func_801AFF5C_arg0 *task = (func_801AFF5C_arg0 *)entity;
    BattleEffectSlot *slot = task->unk458;

    func_801AF20C(task->unk74, task->unk94, task->unk78);
    func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &task->unk1C);
    task->unk1C.vy = 0;
    task->unk50.vx = task->unk50.vy = task->unk50.vz = ONE;
    func_801AFD00((func_801A745C_arg0 *)task);
    task->pc++;
}

void func_801B0040(EffectEntity *entity) {
    if (func_801AFD00((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B0088(EffectEntity *entity) {
}

static s32 func_801B0090(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AFFC0, func_801B0040, func_801B0088 };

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

void func_801B0130(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    if (task->unk24 >= 4) {
        func_801AF20C(task->unk74, task->unk94, task->unk78);
        func_801A2074(&task->unk1C);
        task->unk1C.vy = 0x100;
        // Descending store order needed for the match.
        task->unk50.vz = 0x1000;
        task->unk50.vy = 0x1000;
        task->unk50.vx = 0x1000;
        task->unk88 = -0x800;
        func_801AFD00(task);
        task->unk29++;
    }
}

void func_801B01B8(EffectEntity *entity) {

    if (func_801A0354(5) != 0 || func_801AFD00((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B0214(EffectEntity *entity) {
}

s32 func_801B021C(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;
    EffectHandler handlers[3] = { func_801B0130, func_801B01B8, func_801B0214 };

    handlers[entity->pc](entity);
    task->unk8E = (task->unk8E - 2) & 0x7F;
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

static void func_801B02CC(s32 arg0) {
    if (arg0 == 0) {
        if (D_801E89F4 == 1) {
            D_801E89F4 = 0;
            D_801E89F8 = 0;
            func_800C5338(0);
        }
    } else if (D_801E89F4 == 0) {
        D_801E89F4 = 1;
        D_801E89F8 = 1;
        func_800C5338(1);
    }
}

void func_801B0338(s32 arg0) {
    if (arg0 == 0) {
        if (D_801E89F4 == 1) {
            D_801E89F4 = 0;
            D_801E89F8 = 0;
        }
    } else if (D_801E89F4 == 0) {
        D_801E89F4 = 1;
        D_801E89F8 = 1;
    }
}

void func_801B0380(s32 arg0) {
    func_800BB084(D_801E8B84->unkC);
    D_801E8B80->unk164 = 0;
}

void func_801B03B4(s32 arg0) {
    D_801E8B80->unk100 += D_801E8B84->unk8;
    D_801E8B80->unk164 = 0;
}

void func_801B03DC(s32 arg0) {
    func_800C49A8(D_801E8B84->unkC, &D_801E8B80->unk16A);
    D_801E8B80->unk164 = 0;
}

void func_801B0424(s32 arg0) {
    D_801E8B80->unk100 += D_801E8B84->unk8;
    D_801E8B80->unk16A = 1;
    D_801E8B80->unk164 = 0;
}

void func_801B0458(s32 arg0) {
    D_801E8B80->unk164 = 0;
}

void func_801B0468(s32 arg0) {
    D_801E8B80->unk164 = 0;
}

void func_801B0478(s32 arg0) {
    D_801E8B80->unk164 = 0;
}

void func_801B0488(s32 arg0) {
    D_801E8B80->unk164 = 0;
}

void func_801B0498(s32 arg0) {
    D_801E8B80->unk164 = 0;
}

void func_801B04A8(s32 arg0) {
    D_801E8B80->unk164 = 0;
}

void func_801B04B8(s32 arg0) {
    D_801E8B80->unk164 = 0;
}

void func_801B04C8(s32 arg0) {
    D_801E8B80->unk164 = 0;
}

s32 func_801B04D8(void) {
    if (D_801E8B80->unk166 != 0) {
        return 0;
    }
    if (D_801E8B84->unk0 != 0) {
        return 0;
    }
    D_801E8B80->unk166 = 1;
    D_801E8B84++;
    return 1;
}

void func_801B052C(void) {
    D_801E8B84 = D_801E0570;
    D_801E8B80 = &D_801E8A14;
    effectZeroWords(D_801E8B80, sizeof(D_801E8B80_Struct));
    D_801E8B80->unk100 = D_801E8A04;
    D_801E8A04 += 0xA000;
    D_801E8B80->unk114[0] = PSX_RAM(u8, 0x801F2000);
    D_801E8B80->unk114[1] = PSX_RAM(u8, 0x801F2000);
    D_801E8B80->unk114[2] = PSX_RAM(u8, 0x801F2000);
    D_801E8B80->unk114[3] = PSX_RAM(u8, 0x801F2000);
    D_801E8B80->unk104[0] = PSX_RAM(u8, 0x801F2000);
    D_801E8B80->unk104[1] = PSX_RAM(u8, 0x801F2000);
    D_801E8B80->unk104[2] = PSX_RAM(u8, 0x801F2000);
    D_801E8B80->unk104[3] = PSX_RAM(u8, 0x801F2000);
    D_801E8B80->unk124[0] = PSX_RAM(u8, 0x801F2000);
    D_801E8B80->unk124[1] = PSX_RAM(u8, 0x801F8A74);
    D_801E8B80->unk124[2] = PSX_RAM(u8, 0x801F2000);
    D_801E8B80->unk124[3] = PSX_RAM(u8, 0x801F2000);
    D_801E8B80->unk124[4] = PSX_RAM(u8, 0x801F2000);
    D_801E8B80->unk124[5] = PSX_RAM(u8, 0x801F2000);
    D_801E8B80->unk124[6] = PSX_RAM(u8, 0x801F2000);
    D_801E8B80->unk124[7] = PSX_RAM(u8, 0x801F2000);
    D_801E8B80->unk144[0] = PSX_RAM(u8, 0x801F40A4);
    D_801E8B80->unk144[1] = PSX_RAM(u8, 0x801F6B44);
    D_801E8B80->unk144[2] = PSX_RAM(u8, 0x801F2000);
    D_801E8B80->unk144[3] = PSX_RAM(u8, 0x801F2000);
    D_801E8B80->unk144[4] = PSX_RAM(u8, 0x801F2000);
    D_801E8B80->unk144[5] = PSX_RAM(u8, 0x801F2000);
    D_801E8B80->unk144[6] = PSX_RAM(u8, 0x801F2000);
    D_801E8B80->unk144[7] = PSX_RAM(u8, 0x801F2000);
    D_801E8B80->unk164 = 0;
    D_801E8B80->unk166 = 0;
}

static void func_801B0618(void) {
    D_801E8B80->unk0[D_801E8B80->unk168] = D_801E8B84->unkC;
    D_801E8B80->unk80[D_801E8B80->unk168] = D_801E8B84->unkC + D_801E8B84->unk8;
    D_801E8B80->unk168++;
}

void func_801B066C(EffectEntity *entity) {
    switch (D_801E8B84->unk0) {
    case 0:
        D_801E8B80->unk166 = 0;
        break;
    case 1:
        D_801E8B80->unk164 = 1;
        D_801E8B84->unkC = D_801E8B80->unk100;
        func_8009B5C4(D_801E8B84->unk2, D_801E8B84->unkC, 0, func_801B0380);
        entity->pc++;
        break;
    case 2:
        D_801E8B80->unk164 = 1;
        D_801E8B84->unkC = D_801E8B80->unk104[D_801E8B84->unk4];
        func_8009B5C4(D_801E8B84->unk2, D_801E8B84->unkC, 0, func_801B0458);
        func_801B0618();
        entity->pc++;
        break;
    case 3:
        D_801E8B80->unk164 = 1;
        D_801E8B84->unkC = D_801E8B80->unk124[D_801E8B84->unk4];
        func_8009B5C4(D_801E8B84->unk2, D_801E8B84->unkC, 0, func_801B0478);
        func_801B0618();
        entity->pc++;
        break;
    case 4:
        D_801E8B80->unk164 = 1;
        D_801E8B84->unkC = D_801E8B80->unk144[D_801E8B84->unk4];
        func_8009B5C4(D_801E8B84->unk2, D_801E8B84->unkC, 0, func_801B0498);
        func_801B0618();
        entity->pc++;
        break;
    case 5:
        D_801E8B80->unk164 = 1;
        D_801E8B84->unkC = D_801E8B80->unk114[D_801E8B84->unk4];
        func_8009B5C4(D_801E8B84->unk2, D_801E8B84->unkC, 0, func_801B04B8);
        func_801B0618();
        entity->pc++;
        break;
    case 6:
        D_801E8B80->unk164 = 1;
        D_801E8B84->unkC = D_801E8B80->unk100;
        func_8009B5C4(D_801E8B84->unk2, D_801E8B84->unkC, 0, func_801B03DC);
        entity->pc++;
        break;
    case 0xFF:
        D_801E8B80->unk166 = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        break;
    }
}

void func_801B08A4(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801E8B84->unk0 == 6) {
        if (D_801E8B80->unk164 == 0 && D_801E8B80->unk16A != 0) {
            D_801E8B80->unk16A = 0;
            D_801E8B84++;
            entity->pc--;
        }
    } else if (D_801E8B80->unk164 == 0) {
        D_801E8B84++;
        entity->pc--;
    }
}

void func_801B0948(EffectEntity *entity) {
}

static s32 func_801B0950(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B066C, func_801B08A4, func_801B0948 };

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

void func_801B09F0(EffectEntity *entity) {
    switch (D_801E8B84->unk0) {
    case 0:
        D_801E8B80->unk166 = 1;
        D_801E8B84++;
        break;
    case 1:
        D_801E8B80->unk164 = 1;
        D_801E8B84->unkC = D_801E8B80->unk100;
        func_8009B5C4(D_801E8B84->unk2, D_801E8B84->unkC, 0, func_801B03B4);
        entity->pc++;
        break;
    case 2:
        D_801E8B80->unk164 = 1;
        D_801E8B84->unkC = D_801E8B80->unk104[D_801E8B84->unk4];
        func_8009B5C4(D_801E8B84->unk2, D_801E8B84->unkC, 0, func_801B0468);
        entity->pc++;
        break;
    case 3:
        D_801E8B80->unk164 = 1;
        D_801E8B84->unkC = D_801E8B80->unk124[D_801E8B84->unk4];
        func_8009B5C4(D_801E8B84->unk2, D_801E8B84->unkC, 0, func_801B0488);
        entity->pc++;
        break;
    case 4:
        D_801E8B80->unk164 = 1;
        D_801E8B84->unkC = D_801E8B80->unk144[D_801E8B84->unk4];
        func_8009B5C4(D_801E8B84->unk2, D_801E8B84->unkC, 0, func_801B04A8);
        entity->pc++;
        break;
    case 5:
        D_801E8B80->unk164 = 1;
        D_801E8B84->unkC = D_801E8B80->unk114[D_801E8B84->unk4];
        func_8009B5C4(D_801E8B84->unk2, D_801E8B84->unkC, 0, func_801B04C8);
        entity->pc++;
        break;
    case 6:
        D_801E8B80->unk164 = 1;
        D_801E8B84->unkC = D_801E8B80->unk100;
        func_8009B5C4(D_801E8B84->unk2, D_801E8B84->unkC, 0, func_801B0424);
        entity->pc++;
        break;
    case 0xFF:
        D_801E8B80->unk166 = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        break;
    }
}

void func_801B0BE0(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801E8B84->unk0 == 6) {
        if (D_801E8B80->unk164 == 0 && D_801E8B80->unk16A != 0) {
            D_801E8B80->unk16A = 0;
            D_801E8B84++;
            entity->pc--;
        }
    } else if (D_801E8B80->unk164 == 0) {
        D_801E8B84++;
        entity->pc--;
    }
}

void func_801B0C84(EffectEntity *entity) {
}

static s32 func_801B0C8C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B09F0, func_801B0BE0, func_801B0C84 };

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

void func_801B0D2C(void) {
    s32 count;
    s32 i;

    func_801A0804();
    count = D_801E8B80->unk168;
    if (count > 16) {
        count = 16;
    }
    for (i = 0; i < count; i++) {
        // The two pointer arrays are passed as 32-bit values.
        func_801A0954((u32)D_801E8B80->unk0[i]);
        func_801A0954((u32)D_801E8B80->unk80[i]);
        func_801A0A00();
    }
}

static void func_801B0DDC(SVECTOR *arg0) {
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

void func_801B0F6C(void) {
    MATRIX mtx;
    SVECTOR offset;
    SVECTOR moved;
    SVECTOR pos;

    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, D_801E05F0->unkDA);
    effectMatrixRotX(&mtx, D_801E05F0->unkD8);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = D_801E05F0->unkDE;
    gte_SetRotMatrix(&mtx);
    gte_ldv0(&offset);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stsv(&moved);
    switch (D_801E05F0->unkCE) {
    case 0:
        pos.vx = D_801E05F0->unk5C.vx + moved.vx;
        pos.vy = D_801E05F0->unk5C.vy + moved.vy;
        pos.vz = D_801E05F0->unk5C.vz + moved.vz;
        D_801E05F0->unk54 = pos;
        break;
    case 1:
        pos.vx = D_801E05F0->unk54.vx + moved.vx;
        pos.vy = D_801E05F0->unk54.vy + moved.vy;
        pos.vz = D_801E05F0->unk54.vz + moved.vz;
        D_801E05F0->unk5C.vx = pos.vx + moved.vx;
        D_801E05F0->unk5C.vy = pos.vy + moved.vy;
        D_801E05F0->unk5C.vz = pos.vz + moved.vz;
        break;
    }
    D_800E3D78 = D_801E05F0->unk5C;
    D_800E3D70 = pos;
    D_800FA500 = D_801E05F0->unkE0;
    D_800F02A0 = D_801E05F0->unkDC;
}

s32 func_801B119C(void) {
    s32 result = 0;

    D_801E05F0->unkE2 = D_801E05F0->unkE2 + 1;
    if (D_801E05F0->unk50 == NULL) {
        D_801E05F0->unkD2 = D_801E05F0->unkD2 + D_801E05F0->unkD4;
        if (D_801E05F0->unkD4 > 0) {
            if (D_801E05F0->unkD6 < D_801E05F0->unkD2) {
                D_801E05F0->unkD2 = D_801E05F0->unkD6;
            }
        } else if (D_801E05F0->unkD4 < 0) {
            if (D_801E05F0->unkD2 < D_801E05F0->unkD6) {
                D_801E05F0->unkD2 = D_801E05F0->unkD6;
            }
        }
        D_801E05F0->unkD0 = D_801E05F0->unkD0 + D_801E05F0->unkD2;
    } else {
        D_801E05F0->unkD0 = *D_801E05F0->unk50;
        if (D_801E05F0->unkD0 != 0x1000) {
            D_801E05F0->unk50++;
        }
    }
    if (D_801E05F0->unkD0 >= 0x1000) {
        D_801E05F0->unkD0 = 0x1000;
        result = 1;
    }
    if (D_801E05F0->unkB4 == 0) {
        s16 a = D_801E05F0->unkC2;
        s16 b = D_801E05F0->unkC4;
        if (a > b) {
            b += 0x1000;
        }
        D_801E05F0->unkD8 = (a + (b - a) * D_801E05F0->unkD0 / 4096) & 0xFFF;
    } else {
        s16 a = D_801E05F0->unkC2;
        s16 b = D_801E05F0->unkC4;
        if (a < b) {
            a += 0x1000;
        }
        D_801E05F0->unkD8 = (a + (b - a) * D_801E05F0->unkD0 / 4096) & 0xFFF;
    }
    switch (D_801E05F0->unkB6) {
    case 0:
        {
            s16 a = D_801E05F0->unkC6;
            s16 b = D_801E05F0->unkC8;
            if (a > b) {
                b += 0x1000;
            }
            D_801E05F0->unkDA = (a + (b - a) * D_801E05F0->unkD0 / 4096) & 0xFFF;
        }
        break;
    case 1:
        {
            s16 a = D_801E05F0->unkC6;
            s16 b = D_801E05F0->unkC8;
            if (a < b) {
                a += 0x1000;
            }
            D_801E05F0->unkDA = (a + (b - a) * D_801E05F0->unkD0 / 4096) & 0xFFF;
        }
        break;
    case 2:
        // the match needs this empty case
        break;
    }
    if (D_801E05F0->unkB8 == 0) {
        s16 a = D_801E05F0->unkCA;
        s16 b = D_801E05F0->unkCC;
        if (a > b) {
            b += 0x1000;
        }
        D_801E05F0->unkDC = (a + (b - a) * D_801E05F0->unkD0 / 4096) & 0xFFF;
    } else {
        s16 a = D_801E05F0->unkCA;
        s16 b = D_801E05F0->unkCC;
        if (a < b) {
            a += 0x1000;
        }
        D_801E05F0->unkDC = (a + (b - a) * D_801E05F0->unkD0 / 4096) & 0xFFF;
    }
    D_801E05F0->unkE0 = D_801E05F0->unkBA + (D_801E05F0->unkBC - D_801E05F0->unkBA) * D_801E05F0->unkD0 / 4096;
    D_801E05F0->unkDE = D_801E05F0->unkBE + (D_801E05F0->unkC0 - D_801E05F0->unkBE) * D_801E05F0->unkD0 / 4096;
    switch (D_801E05F0->unkCE) {
    case 0:
        D_801E05F0->unk5C.vx = D_801E05F0->unk64.vx + (D_801E05F0->unk6C.vx - D_801E05F0->unk64.vx) * D_801E05F0->unkD0 / 4096;
        D_801E05F0->unk5C.vy = D_801E05F0->unk64.vy + (D_801E05F0->unk6C.vy - D_801E05F0->unk64.vy) * D_801E05F0->unkD0 / 4096;
        D_801E05F0->unk5C.vz = D_801E05F0->unk64.vz + (D_801E05F0->unk6C.vz - D_801E05F0->unk64.vz) * D_801E05F0->unkD0 / 4096;
        break;
    case 1:
        D_801E05F0->unk54.vx = D_801E05F0->unk74.vx + (D_801E05F0->unk7C.vx - D_801E05F0->unk74.vx) * D_801E05F0->unkD0 / 4096;
        D_801E05F0->unk54.vy = D_801E05F0->unk74.vy + (D_801E05F0->unk7C.vy - D_801E05F0->unk74.vy) * D_801E05F0->unkD0 / 4096;
        D_801E05F0->unk54.vz = D_801E05F0->unk74.vz + (D_801E05F0->unk7C.vz - D_801E05F0->unk74.vz) * D_801E05F0->unkD0 / 4096;
        break;
    }
    func_801B0F6C();
    return result;
}

void func_801B16B8(void) {
    effectZeroWords(D_801E05F0, sizeof(D_801E05F0_Struct));
}

void func_801B16E0(void) {
}

void func_801B16E8(func_801B16E8_arg0 *arg0, SVECTOR *arg1, s16 arg2) {
    MATRIX mtx;
    SVECTOR out;

    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, D_801E05F0->unkE8);
    D_801E05F0->unkAC = arg0;
    D_801E05F0->unkE2 = 0;
    D_801E05F0->unkD0 = 0;
    D_801E05F0->unk50 = arg0->unk0;
    D_801E05F0->unkA4 = *arg1;
    switch (arg2) {
    case 0:
        D_801E05F0->unkC2 = arg0->unk2A;
        D_801E05F0->unkC6 = arg0->unk2E;
        D_801E05F0->unkCA = arg0->unk32;
        D_801E05F0->unkBA = arg0->unk36;
        D_801E05F0->unkBE = arg0->unk26;
        break;
    case 1:
        D_801E05F0->unkC2 = D_801E05F0->unkD8;
        D_801E05F0->unkC6 = D_801E05F0->unkDA;
        D_801E05F0->unkCA = D_801E05F0->unkDC;
        D_801E05F0->unkBA = D_801E05F0->unkE0;
        D_801E05F0->unkBE = D_801E05F0->unkDE;
        break;
    }
    D_801E05F0->unkD2 = arg0->unk3A;
    D_801E05F0->unkD4 = arg0->unk3C;
    D_801E05F0->unkD6 = arg0->unk3E;
    D_801E05F0->unkCE = arg0->unk24;
    D_801E05F0->unkC4 = arg0->unk2C;
    D_801E05F0->unkC8 = arg0->unk30;
    D_801E05F0->unkCC = arg0->unk34;
    D_801E05F0->unkB4 = arg0->unk40;
    D_801E05F0->unkB6 = arg0->unk42;
    D_801E05F0->unkB8 = arg0->unk44;
    D_801E05F0->unkBC = arg0->unk38;
    D_801E05F0->unkC0 = arg0->unk28;
    D_801E05F0->unkC6 = (D_801E05F0->unkC6 + D_801E05F0->unkE8) & 0xFFF;
    D_801E05F0->unkC8 = (D_801E05F0->unkC8 + D_801E05F0->unkE8) & 0xFFF;
    switch (D_801E05F0->unkCE) {
    case 0:
        D_801E05F0->unk64 = D_801E05F0->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk4, &out);
        D_801E05F0->unk64.vx += out.vx;
        D_801E05F0->unk64.vy += out.vy;
        D_801E05F0->unk64.vz += out.vz;
        D_801E05F0->unk6C = D_801E05F0->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unkC, &out);
        D_801E05F0->unk6C.vx += out.vx;
        D_801E05F0->unk6C.vy += out.vy;
        D_801E05F0->unk6C.vz += out.vz;
        break;
    case 1:
        D_801E05F0->unk74 = D_801E05F0->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk14, &out);
        D_801E05F0->unk74.vx += out.vx;
        D_801E05F0->unk74.vy += out.vy;
        D_801E05F0->unk74.vz += out.vz;
        D_801E05F0->unk7C = D_801E05F0->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk1C, &out);
        D_801E05F0->unk7C.vx += out.vx;
        D_801E05F0->unk7C.vy += out.vy;
        D_801E05F0->unk7C.vz += out.vz;
        break;
    }
    func_801B119C();
}

void func_801B1AA4(D_801E05F0_unk0 *arg0, s16 *arg1) {
    s16 *data = *arg0->unk0;
    s16 value = *data++;
    arg0->unk8 = value;
    switch (value) {
    case 0:
        break;
    case 1:
        if (*data == FUNC_801B1AA4_VALUE_7FFE) {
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

static s32 func_801B1B40(D_801E05F0_unk0 *arg0, s16 *arg1) {
    s16 value;
    s16 base;

    switch (arg0->unk8) {
    case 0:
        value = *arg0->unk4;
        if (value == FUNC_801B1B40_END) {
            return 1;
        }
        arg0->unkE = value;
        *arg1 = value;
        arg0->unk4++;
        break;
    case 1:
        value = *arg0->unk4;
        if (value == FUNC_801B1B40_END) {
            return 1;
        }
        arg0->unk4++;
        base = arg0->unkA;
        value = base + (arg0->unkC - base) * value / 4096;
        arg0->unkE = value;
        *arg1 = value;
        break;
    case 2:
        if (D_801E05F0->unkE6 >= arg0->unk10) {
            return 1;
        }
        break;
    }
    return 0;
}

s32 func_801B1C38(D_801E05F0_unk0 *arg0, s16 *arg1) {
    if (arg0->unk0[0] == NULL) {
        return 1;
    }
    if (func_801B1B40(arg0, arg1) != 1) {
        return 0;
    }
    arg0->unk0++;
    if (arg0->unk0[0] != NULL) {
        func_801B1AA4(arg0, arg1);
        return 0;
    }
    return 1;
}

void func_801B1CC8(func_801B1CC8_arg0 *arg0) {
    D_801E05F0->unkE6 = 0;
    D_801E05F0->unk0[0].unk0 = arg0->unk0;
    D_801E05F0->unk0[1].unk0 = arg0->unk4;
    D_801E05F0->unk0[2].unk0 = arg0->unk8;
    D_801E05F0->unk0[3].unk0 = arg0->unkC;
    func_801B1AA4(&D_801E05F0->unk0[0], &D_801E05F0->unk5C.vy);
    func_801B1AA4(&D_801E05F0->unk0[1], &D_801E05F0->unkDE);
    func_801B1AA4(&D_801E05F0->unk0[2], &D_801E05F0->unkD8);
    func_801B1AA4(&D_801E05F0->unk0[3], &D_801E05F0->unkDA);
}

void func_801B1D68(void) {
    func_801B1C38(&D_801E05F0->unk0[0], &D_801E05F0->unk5C.vy);
    func_801B1C38(&D_801E05F0->unk0[1], &D_801E05F0->unkDE);
    func_801B1C38(&D_801E05F0->unk0[2], &D_801E05F0->unkD8);
    func_801B1C38(&D_801E05F0->unk0[3], &D_801E05F0->unkDA);
    D_801E05F0->unkE6++;
    func_801B0F6C();
}

static void func_801B1DF0(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801B1E4C(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B1E94(EffectEntity *entity) {
}

static s32 func_801B1E9C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B1DF0, func_801B1E4C, func_801B1E94 };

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

void func_801B1F3C(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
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

void func_801B20B0(s16 arg0, s16 arg1) {
    BattleEffectSlot *slot = D_800EF2D0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++, slot++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK800;
            func_801B1F3C(slot, arg0, arg1);
        }
    }
}

void func_801B2134(s16 arg0, s16 arg1) {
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
            func_801B1F3C(slot, arg0, arg1);
        }
    }
}

void func_801B21CC(s16 arg0, s16 arg1) {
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
            func_801B1F3C(slot, arg0, arg1);
        }
    }
}

void func_801B2264(func_801B2264_arg0 *arg0, s16 arg1) {
    func_801B1F3C(&arg0->unk30, arg0->unk13A, arg1);
}

void func_801B2294(func_801B2294_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->unk30;
    s16 scale = arg0->unk13C;

    slot->unk02C.cv.r = D_800E3E80.r - (D_800E3E80.r * scale) / 0x1000;
    slot->unk02C.cv.g = D_800E3E80.g - (D_800E3E80.g * scale) / 0x1000;
    slot->unk02C.cv.b = D_800E3E80.b - (D_800E3E80.b * scale) / 0x1000;
}

static void func_801B231C(func_801B231C_arg0 *arg0, func_801B231C_arg1 *arg1, u16 arg2) {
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

void func_801B23DC(EffectEntity *entity, s16 arg1) {
    entity->unk136 = 0;
    func_800BCF6C(&entity->unk090, &entity->unk090.unk00C, arg1);
}

s32 func_801B2410(EffectEntity *entity) {
    func_801B231C_arg0 *task = (func_801B231C_arg0 *)entity;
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

s32 func_801B24AC(EffectEntity *entity) {
    s32 result = 0;

    entity->unk136++;
    if (func_800BCA3C(&entity->unk090, &entity->unk090.unk00C) == 1) {
        entity->unk138 = 0;
        result = 1;
    }
    return result;
}

s32 func_801B250C(func_801B231C_arg0 *arg0, func_800BB368_out *arg1, s32 arg2) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    struct EffectAttachment *attachment;
    func_801B250C_scratch *scratch;
    SVECTOR centre;

    scratch = func_800B3698(sizeof(func_801B250C_scratch));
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
    scratch->unk20.unk10 = D_801E9AA8;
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
    func_800B36B8(sizeof(func_801B250C_scratch));
    return arg2;
}


static void func_801B27B0(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

void func_801B27C8(BattleEffectSlot *arg0, u16 arg1, u16 arg2) {
    D_800F05F0_Entry *entry = (D_800F05F0_Entry *)arg0->unk084;
    func_801B27C8_record *record;
    u8 *uv;
    RECT rect;
    s32 n;
    s32 i;
    s32 x;
    s32 y;

    if (entry->unk30 == NULL || entry->unk30[arg1] == 0) {
        return;
    }
    record = (func_801B27C8_record *)(entry->unk30 + entry->unk30[arg1]);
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
void func_801B28D8(EffectEntity *entity) {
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
    func_801B27C8((BattleEffectSlot *)&entity->unk030, entity->unk12E, entity->unk130);
}
#else
INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B28D8);
#endif

static void func_801B29B8(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), func_801B231C_arg1 *arg2, u16 arg3) {
    func_801B231C(effectSpawnTask(&D_801EF274, arg1, sizeof(func_801B231C_arg0), arg0), arg2, arg3);
}

void func_801B2A10(SVECTOR *arg0) {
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

static void func_801B2BA0(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801B2A10(&pos);
}

void func_801B2BD8(BattleEffectSlot *arg0) {
    s32 buttons = GetPressedButtons(0, 0);

    if (buttons & PADLup) {
        if (++D_801E05F4 >= 63) {
            D_801E05F4 = 62;
        }
    }
    if (buttons & PADLdown) {
        if (--D_801E05F4 < 0) {
            D_801E05F4 = 0;
        }
    }
    if (buttons & PADLright) {
        D_801E05F6 += 0x100;
        if (D_801E05F6 > ONE) {
            D_801E05F6 = ONE;
        }
    }
    if (buttons & PADLleft) {
        D_801E05F6 -= 0x100;
        if (D_801E05F6 < 0) {
            D_801E05F6 = 0;
        }
    }
    func_801B2BA0(arg0, D_801E05F4, D_801E05F6);
}

void func_801B2CEC(EffectEntity *entity) {
    SVECTOR delta;

    effectZeroWords(D_801B614C, sizeof(D_801B614C_Struct));
    D_801B614C->unk8 = D_800EF2D0[entity->unk02D].pos;
    D_801B614C->unk0 = D_800EF2D0[entity->unk02C].pos;
    delta.vx = D_801B614C->unk8.vx - D_801B614C->unk0.vx;
    delta.vz = D_801B614C->unk8.vz - D_801B614C->unk0.vz;
    D_801B614C->unk4A = (ratan2(delta.vx, delta.vz) + 0x800) & 0xFFF;
    D_801B614C->unk4E = D_800EF2D0[entity->unk02D].unk026;
}

void func_801B2E30(EffectEntity *arg0) {
    func_801B16B8();
    arg0->pc++;
}

void func_801B2E68(EffectEntity *entity) {
    func_801B119C();
    if (func_801A0374(1) != 0) {
        func_801B16E8(&D_801E6A3C, &D_801B614C->unk0, 0);
        entity->pc++;
    }
}

void func_801B2EC4(EffectEntity *entity) {
    if (func_801B119C() == 1) {
        func_801B16E8(&D_801E6A84, &D_801B614C->unk0, 0);
        entity->pc++;
    }
}

void func_801B2F1C(EffectEntity *entity) {
    if (func_801B119C() == 1) {
        if (rand() & 1) {
            func_801B16E8(&D_801E6ACC, &D_801B614C->unk0, 0);
        } else {
            func_801B16E8(&D_801E6B14, &D_801B614C->unk0, 0);
        }
        entity->pc++;
    }
}

void func_801B2F94(EffectEntity *entity) {
    if (func_801B119C() == 1) {
        func_801B16E8(&D_801E6B5C, &D_801B614C->unk0, 0);
        entity->pc++;
    }
}

void func_801B2FEC(EffectEntity *entity) {
    if (func_801B119C() == 1) {
        func_801B16E8(&D_801E6BA4, &D_801B614C->unk0, 0);
        entity->pc++;
    }
}

void func_801B3044(EffectEntity *entity) {
    func_801B119C();
    if (func_801A0374(3) != 0) {
        func_801B16E8(&D_801E6BEC, &D_801B614C->unk0, 0);
        entity->pc++;
    }
}

void func_801B30A0(EffectEntity *entity) {
    SVECTOR sp10;

    func_801B119C();
    if (func_801A0374(4) != 0) {
        func_801A2074(&sp10);
        func_801B16E8(&D_801E6C34, &sp10, 0);
        entity->pc++;
    }
}

void func_801B3104(EffectEntity *entity) {
    SVECTOR sp10;

    if (func_801B119C() == 1) {
        func_801A2074(&sp10);
        func_801B16E8(&D_801E6C7C, &sp10, 0);
        entity->pc++;
    }
}

void func_801B3164(EffectEntity *entity) {
    func_801B119C();
    if (func_801A0374(5) != 0) {
        func_801B16E8(&D_801E6CC4, &D_801B614C->unk0, 0);
        entity->pc++;
    }
}

void func_801B31C0(EffectEntity *entity) {
    if (func_801B119C() == 1) {
        func_801B16E8(&D_801E6D0C, &D_801B614C->unk0, 0);
        entity->pc++;
    }
}

void func_801B3218(EffectEntity *entity) {
    if (func_801B119C() == 1) {
        func_801B16E8(&D_801E6D54, &D_801B614C->unk0, 0);
        entity->pc++;
    }
}

static void func_801B3270(EffectEntity *entity) {
    if (func_801B119C() == 1) {
        entity->pc++;
    }
}

void func_801B32B4(EffectEntity *entity) {
    if (func_801A0374(6) != 0) {
        entity->pc++;
    }
}

void func_801B32F8(EffectEntity *entity) {
    func_801B16E0();
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B3338(EffectEntity *entity) {
}

static s32 func_801B3340(EffectEntity *entity) {
    EffectHandler handlers[16] = {
        func_801B2E30, func_801B2E68, func_801B2EC4, func_801B2F1C,
        func_801B2F94, func_801B2FEC, func_801B3044, func_801B30A0,
        func_801B3104, func_801B3164, func_801B31C0, func_801B3218,
        func_801B3270, func_801B32B4, func_801B32F8, func_801B3338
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

static void func_801B33FC(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx = 0;
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint->b = 0;
        tint->g = 0;
        tint->r = 0;
        tint++;
    }
    entity->pc++;
}

static void func_801B3448(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx += 0x180;
    if (entity->pos.vx >= 0xA00) {
        entity->pos.vx = 0xA00;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

void func_801B34A4(EffectEntity *entity) {
    if (entity->unk024 >= 31) {
        entity->pc++;
    }
}

static void func_801B34D0(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx -= EFFECT_TINT_STEP;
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

void func_801B352C(EffectEntity *entity) {
}

static s32 func_801B3534(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801B33FC, func_801B3448, func_801B34A4,
                                  func_801B34D0, func_801B352C };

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

void func_801B35E4(EffectEntity *entity) {
    func_801B35E4_arg0 *task = (func_801B35E4_arg0 *)entity;
    // The locals are needed for the match: they load the slot and the table pointer before the field stores.
    BattleEffectSlot *slot = task->unk8C;
    s32 *ptr = (s32 *)D_801E8B80->unk144[0];

    task->unk0.unk30.vy = 4096;
    task->unk0.unk30.vx = 2048;
    task->unk0.unk30.vz = 2048;
    task->unk0.unk52 = -512;
    task->unk0.unk50 = ONE;
    task->unk0.unk4C = ptr;
    func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &task->unk0.unk1C);
    task->unk0.unk1C.vy = 0;
    entity->pc++;
}

void func_801B365C(EffectEntity *arg0) {
    arg0->unk050 -= 0x400;
    if (arg0->unk050 <= 0) {
        arg0->unk050 = 0;
        arg0->pc++;
    }
}

void func_801B3690(EffectEntity *entity) {
    if (func_801A0354(3) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801B36DC(EffectEntity *entity) {
}

s32 func_801B36E4(EffectEntity *entity) {
    func_801B35E4_arg0 *task = (func_801B35E4_arg0 *)entity;
    EffectHandler handlers[4] = { func_801B35E4, func_801B365C, func_801B3690, func_801B36DC };
    SVECTOR pos;

    handlers[entity->pc](entity);
    task->unk0.unk44.vy = (task->unk0.unk44.vy + 256) & 0xFFF;
    func_800B3960(task->unk8C, 29, 0, &pos);
    task->unk0.unk30.vy = -pos.vy;
    func_801A588C(&task->unk0);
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

void func_801B37C8(EffectEntity *entity) {
    entity->unk04C = &D_801B65A0;
    entity->unk056 = -0x40;
    entity->unk052 = 7;
    entity->pc++;
}

void func_801B37F4(EffectEntity *entity) {
    func_801B37F4_task *task = (func_801B37F4_task *)entity;

    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
    task->unk78.vy += task->unk82;
    task->unk78.vx -= task->unk78.vx / 8;
    task->unk78.vz -= task->unk78.vz / 8;
    entity->pos.vx += task->unk78.vx / 16;
    entity->pos.vy += task->unk78.vy / 16;
    entity->pos.vz += task->unk78.vz / 16;
}

void func_801B38D8(EffectEntity *entity) {
}

static s32 func_801B38E0(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B37C8, func_801B37F4, func_801B38D8 };

    handlers[entity->pc](entity);
    func_801A5AD8(entity);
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

#ifdef NON_MATCHING
void func_801B3988(func_801B231C_arg0 *arg0, s16 arg1) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    func_801B37F4_task *task;
    MATRIX m;
    SVECTOR unused; // never used, but the stack frame only matches the original with it
    s32 count;
    s32 i;

    count = 2;
    if (arg1 < 4) {
        count = 4;
    }
    for (i = 0; i < count; i++) {
        task = effectSpawnTask(&D_801EBED4, func_801B38E0, sizeof(func_801B37F4_task), &arg0->entity);
        switch (arg1) {
        case 0:
            func_800B3960(slot, 30, 0, &task->unk1C);
            break;
        case 1:
            func_800B3960(slot, 33, 0, &task->unk1C);
            break;
        case 2:
        case 4:
            func_800B3960(slot, 28, 0, &task->unk1C);
            break;
        case 3:
        case 5:
            func_800B3960(slot, 29, 0, &task->unk1C);
            break;
        }
        if (arg1 < 4) {
            task->unk1C.vx += (rand() & 0xFF) - 128;
            task->unk1C.vz += (rand() & 0xFF) - 128;
            task->unk1C.vy = 0;
            effectMatrixIdentity(&m);
            effectMatrixRotY(&m, ((rand() & 0x3FF) - 512) & 0xFFF);
            task->unk82 = -(rand() % 96);
            task->unk78.vx = 0;
            task->unk78.vy = 0;
            task->unk78.vz = (rand() & 0xFFF) + 512;
        } else {
            task->unk1C.vx += (rand() & 0x7F) - 64;
            task->unk1C.vz += (rand() & 0x7F) - 64;
            task->unk1C.vy = (task->unk1C.vy * ((rand() & 0x3F) | 0xC0)) / 256;
            effectMatrixIdentity(&m);
            effectMatrixRotY(&m, ((rand() & 0x3FF) - 512) & 0xFFF);
            task->unk82 = -(rand() % 96);
            task->unk78.vx = 0;
            task->unk78.vy = 0;
            task->unk78.vz = 0;
        }
        ApplyMatrixSV(&m, &task->unk78, &task->unk78);
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B3988);
#endif

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B3C2C);

void func_801B3DA0(EffectEntity *entity) {
    entity->unk04C = &D_801B66E4;
    entity->unk056 = -0x40;
    entity->unk052 = 7;
    entity->pc++;
}

void func_801B3DCC(EffectEntity *entity) {
    func_801B3DCC_task *task = (func_801B3DCC_task *)entity;

    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
    task->unk78.vy += task->unk82;
    task->unk78.vx -= task->unk78.vx / 8;
    task->unk78.vz -= task->unk78.vz / 8;
    entity->pos.vx += task->unk78.vx / 16;
    entity->pos.vy += task->unk78.vy / 16;
    entity->pos.vz += task->unk78.vz / 16;
}

void func_801B3EB0(EffectEntity *entity) {
}

static s32 func_801B3EB8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B3DA0, func_801B3DCC, func_801B3EB0 };

    handlers[entity->pc](entity);
    func_801A5AD8(entity);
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

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B3F60);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B40D4);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B41E0);

void func_801B4258(EffectEntity *entity) {
}

static s32 func_801B4260(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B40D4, func_801B41E0, func_801B4258 };

    handlers[entity->pc](entity);
    func_801A59E4(entity);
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

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4308);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4378);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B43D4);

void func_801B4424(func_801B231C_arg0 *arg0) {
    func_801B2410(&arg0->entity);
    if (arg0->entity.unk136 >= 20) {
        func_801B23DC(&arg0->entity, 2);
        arg0->entity.pc++;
    }
}

void func_801B4478(func_801B231C_arg0 *arg0) {
    if (func_801B24AC(&arg0->entity) == 1) {
        func_801B23DC(&arg0->entity, 5);
        arg0->entity.pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B44C4);

void func_801B4514(func_801B231C_arg0 *arg0) {
    func_801B2410(&arg0->entity);
    if (arg0->entity.unk136 >= 6) {
        func_801B23DC(&arg0->entity, 3);
        arg0->entity.pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4568);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B45B8);

void func_801B4610(EffectEntity *entity) {
    if (func_801B24AC(entity) == 1) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4654);

void func_801B46A0(void) {
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B46A8);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4798);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4880);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4904);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B49A4);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4A48);

void func_801B4AC8(func_801B231C_arg0 *arg0) {
    if (func_801B24AC(&arg0->entity) == 1) {
        func_801B23DC(&arg0->entity, 8);
        arg0->entity.pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4B14);

void func_801B4B90(func_801B231C_arg0 *arg0) {
    func_801B2410(&arg0->entity);
    if (--arg0->parts.unk134 <= 0) {
        arg0->entity.pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4BE4);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4C40);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4CB8);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4D20);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4D70);

void func_801B4E30(func_801B231C_arg0 *arg0) {
    if (func_801B24AC(&arg0->entity) == 1) {
        func_801B23DC(&arg0->entity, 6);
        arg0->entity.pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4E7C);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4ECC);

void func_801B4F28(void) {
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B4F30);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B5164);

void func_801B51E4(EffectEntity *entity) {
    if (func_801A0354(1) != 0) {
        func_801A04C4();
        entity->pc++;
    }
}

static void func_801B5230(EffectEntity *entity) {
    if (func_801B04D8() == 1) {
        entity->pc++;
    }
}

void func_801B5274(EffectEntity *entity) {
    if (D_801E8B80->unk166 == 0) {
        entity->pc++;
    }
}

void func_801B52A8(EffectEntity *entity) {
    if (func_801A028C(2) != 0) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B52EC);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B5340);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B539C);

void func_801B53F0(EffectEntity *entity) {
    if (D_801B614C->unk46 >= 35) {
        D_801B614C->unk48 = 1;
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B542C);

void func_801B5488(EffectEntity *entity) {
    if (func_801A0354(5) != 0) {
        func_801A052C();
        entity->pc++;
    }
}

static void func_801B54D4(EffectEntity *entity) {
    if (D_801B614C->unk46 >= 20) {
        entity->pc++;
    }
}

void func_801B550C(EffectEntity *entity) {
    if (func_801A028C(6) != 0) {
        entity->pc++;
    }
}

void func_801B5550(EffectEntity *entity) {
    if (func_801A0354(6) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B559C(EffectEntity *entity) {
}

s32 func_801B55A4(EffectEntity *entity) {
    EffectHandler handlers[15] = {
        func_801B5164, func_801B51E4, func_801B5230, func_801B5274, func_801B52A8,
        func_801B52EC, func_801B5340, func_801B539C, func_801B53F0, func_801B542C,
        func_801B5488, func_801B54D4, func_801B550C, func_801B5550, func_801B559C
    };

    func_801A02D0(entity);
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

void func_801B5680(EffectEntity *entity) {
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_ED4C", func_801B5688);

void func_801B57EC(EffectEntity *entity) {
    func_801B2CEC(entity);
    func_801B052C();
    effectSpawnTask(&D_801E8BF4, func_801B0950, 48, entity);
    effectSpawnTask(&D_801E8D44, func_801B55A4, 72, entity);
    entity->pc++;
}

void func_801B5864(EffectEntity *entity) {
    s32 i;

    if (D_801B614C->unk48 == 1) {
        for (i = 0; i < entity->animSet->anims[entity->unk02A].unk010; i++) {
            func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[i]);
        }
        entity->pc++;
    }
}

void func_801B5940(EffectEntity *entity) {
    if (entity->wait == 0 || D_801B614C->unk4C == 1) {
        entity->pc++;
    }
}

void func_801B5980(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B59A8(EffectEntity *entity) {
}

static s32 func_801B59B0(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801B57EC, func_801B5864, func_801B5940,
                                  func_801B5980, func_801B59A8 };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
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

static void func_801B5A70(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B5A84(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B5A98(EffectEntity *entity) {
    if (entity->wait == 0) {
        g_effectEmitterBank = (EffectEmitter *)D_801E8A04;
        D_801E8A04 += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801E8A04;
        D_801E8A04 += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

static void func_801B5B08(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801E9D04, func_801B59B0, 0x58, entity);
    entity->pc++;
}

static void func_801B5B60(EffectEntity *entity) {
    if (entity->unk063 != 0) {
        return;
    }
    if (entity->unk02A < entity->unk058) {
        entity->unk02A++;
        entity->unk02E++;
        entity->pc--;
    } else {
        entity->pc++;
    }
}

static void func_801B5BC0(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B5BD4(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801B5BFC(EffectEntity *entity) {
    func_800B2FF8(D_801B7148, &entity->unk060[2]);
    entity->pc++;
}

static void func_801B5C40(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801B5C68(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B5C84(EffectEntity *entity) {
}

s32 func_801B5C8C(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801B5A70, func_801B5A84, func_801B5A98, func_801B5B08, func_801B5B60,
        func_801B5BC0, func_801B5BD4, func_801B5BFC, func_801B5C40, func_801B5C68,
        func_801B5C84
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801E9AAC;
        D_801E9AA8 = (s32)D_801E9AB4;
    } else {
        g_effectPrimCursor = D_801E9AB0;
        D_801E9AA8 = (s32)D_801E9AB8;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801E9D04);
    entity->unk05E += func_800B2B68(&D_801E8D44);
    entity->unk05E += func_800B2B68(&D_801E8BF4);
    entity->unk05E += func_800B2B68(&D_801EF274);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801EBED4);
    entity->unk05E += func_800B2B68(&D_801EEFA4);
    entity->unk05E += func_800B2B68(&D_801EFFE4);
    entity->unk05E += func_800B2B68(&D_801E8FD4);
    entity->unk05C++;
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait == 0) {
            effectReleaseWait(entity);
            return 2;
        }
    }
    return 0;
}
