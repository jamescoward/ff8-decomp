/**
 * @file effect_098_A928.c
 * @brief ChocoFlare
 */
#include "common.h"
#include "effect/effect_098_224C.h"
#include "effect/effect_098_A928.h"
#include "effect.h"
#include "effect/lib/step.h"
#include "effect/lib/func_801A199C.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/rot.h"
#include "effect/lib/entity.h"
#include "battle/bc_object11.h"
#include "battle/bc_object1.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_098_18FC.h"
#include "effect/effect_098_9784.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "battle/bc_object16.h"
#include "battle/bc_object14.h"
#include "effect/lib/common.h"
#include "battle/bc_object10.h"
#include "effect/effect_098.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/rotz.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "psxsdk/libetc.h"
#include "peripherals/vibration.h"
#include "battle/bc_object12.h"
#include "battle.h"

void func_8019A9B8(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out);

void func_8019A928(SVECTOR *arg0, MATRIX *arg1);

s32 func_8019FFC4(EffectEntity *entity);

void func_8019FB74(EffectEntity *entity);
void func_8019FD40(EffectEntity *entity);
void func_8019FDB8(EffectEntity *entity);
void func_8019FE70(EffectEntity *entity);
static s32 func_8019C660(EffectEntity *entity);
void func_8019FEB8(EffectEntity *entity);

void func_8019EB2C(EffectEntity *arg0);

static s32 func_8019CE4C(EffectEntity *entity);

void func_8019CA20(void);

static s32 func_8019F098(EffectEntity *entity);

static void func_8019C7C0(s32 arg0);

static void func_8019E8CC(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2);

void func_8019F090(EffectEntity *arg0);

static void func_8019F048(EffectEntity *entity);

static void func_8019EFDC(EffectEntity *arg0);

static void func_8019EF90(EffectEntity *entity);

void func_8019EF54(EffectEntity *arg0);

void func_8019EED0(EffectEntity *arg0);

extern func_8019DBE4_arg0 D_801CA364;

extern func_8019DBE4_arg0 D_801CA31C;

extern func_8019DBE4_arg0 D_801CA244;

extern func_8019DBE4_arg0 D_801CA28C;

void func_8019DBE4(func_8019DBE4_arg0 *arg0, SVECTOR *arg1, s16 arg2);

void func_8019DBDC(void);

extern u8 D_801A0A48[];
extern u8 D_801D12F8[];
extern u8 D_801DA534[];
extern EffectPoseModel D_801DD79C;
extern u8 D_801D6314[];

void func_8019C064(EffectEntity *entity);
static s32 func_8019C144(EffectEntity *entity);

s32 func_8019E134(D_801CA1F8_unk0 *arg0, s16 *arg1);

void func_8019D468(void);

static s32 func_8019E03C(D_801CA1F8_unk0 *arg0, s16 *arg1);

typedef struct {
    /** 0x00 */ s16 **unk0;
    /** 0x04 */ s16 **unk4;
    /** 0x08 */ s16 **unk8;
    /** 0x0C */ s16 **unkC;
} func_8019E1C4_arg0;

void func_8019DFA0(D_801CA1F8_unk0 *arg0, s16 *arg1);

#define FUNC_8019E03C_END 0x7FFF

void func_801A0634(EffectEntity *entity);

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1
#define FUNC_8019DFA0_VALUE_7FFE 0x7FFE

#define EFFECT_TINT_MAX 0x600

#define EFFECT_TINT_STEP 0x80

#define D_800EF738_COUNT 4

s32 func_8019E5C8(EffectEntity *entity);

void func_8019E4F8(EffectEntity *entity, s16 arg1);

s32 func_8019E52C(EffectEntity *entity);

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 unk5[1][2];
} func_8019E8E4_record;

void func_8019EE00(EffectEntity *entity);

void func_8019EDC0(EffectEntity *entity);

void func_8019ED78(EffectEntity *entity);

void func_8019ED1C(EffectEntity *entity);

void func_8019ECC0(EffectEntity *entity);

void func_8019EC64(EffectEntity *entity);

void func_8019EC0C(EffectEntity *entity);

static void func_8019EBC8(EffectEntity *entity);

void func_8019EB78(EffectEntity *entity);

// EffectPoseModel cannot hold these because effect_121 reads from 0x08 on as its variable-length
// mesh offset list and effect_116 embeds the model before fields at fixed offsets. unk08, unk0C,
// unk10, unk14 and unk1C are byte offsets from the start of the model.
typedef struct {
    /** 0x00 */ u8 pad00[0x08];
    /** 0x08 */ s32 unk08;
    /** 0x0C */ s32 unk0C;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ u8 pad18[0x1C - 0x18];
    /** 0x1C */ s32 unk1C;
} func_8019C144_unk74;

/**
 * The 0x864-byte task that func_8019B8CC spawns keeps a model pointer, a word and an s16 at 0x74, 0x78 and 0x82, where
 * EffectEntity has two s16s and padding. From 0x94 to its end it is a pose buffer, where EffectEntity has an
 * attachment and other fields.
 */
typedef struct {
    /** 0x00 */ u8 pad00[0x74];
    /** 0x74 */ union {
        EffectPoseModel *model;
        func_8019C144_unk74 *offsets;
        s32 *words;
    } unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ u8 pad7C[0x80 - 0x7C];
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x94 - 0x84];
    /** 0x94 */ s32 unk94[500];
} func_8019B8CC_task;

static s32 func_8019B2AC(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2);

void func_8019AABC(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

s32 func_8019B944(func_801A745C_arg0 *arg0);

typedef struct {
    /** 0x00 */ u8 pad00[0x04];
    /** 0x04 */ s32 unk04;
    /** 0x08 */ s32 unk08;
    /** 0x0C */ s32 unk0C;
    /** 0x10 */ s32 unk10;
} func_8019E438_arg1;

extern func_8019E438_arg1 D_801D142C;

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
        /** 0x124 */ u8 pad124[0x13E - 0x124];
        /** 0x13E */ s16 unk13E;
    } parts;
} func_8019E438_arg0;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_8019E628_scratch;

s32 func_8019E628(func_8019E438_arg0 *arg0, func_800BB368_out *arg1, s32 arg2);

static void func_8019E438(func_8019E438_arg0 *arg0, func_8019E438_arg1 *arg1, u16 arg2);

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
} func_8019B2AC_depth;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s16 unk8[4];
    /** 0x10 */ s16 unk10[4];
} func_8019B2AC_colour;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_8019B2AC_anim;

typedef union {
    s32 *word;
    u16 *half;
    s16 *shalf;
    func_8019B2AC_colour *colour;
    func_8019B2AC_depth *depth;
    func_8019B2AC_anim *anim;
} func_8019B2AC_slot;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_8019B2AC_depthKey;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4[2];
    /** 0x08 */ s32 unk8[3];
} func_8019B2AC_animKey;

typedef union {
    s32 *word;
    u16 *half;
    func_8019B2AC_depthKey *depth;
    func_8019B2AC_animKey *anim;
} func_8019B2AC_table;

static s32 *func_8019B0A0(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5);

#define FUNC_8019B038_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_8019B038_arg1;

static void func_8019B038(s32 arg0, func_8019B038_arg1 *arg1, s32 *arg2);

#define FUNC_8019AFD0_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_8019AFD0_arg1;

static void func_8019AFD0(s32 arg0, func_8019AFD0_arg1 *arg1, s16 *arg2);

s32 func_8019C9CC(void);

static s32 func_801A035C(EffectEntity *entity);

void func_8019BE3C(EffectEntity *entity);

static void func_8019BE20(EffectEntity *entity);

void func_8019BD80(EffectEntity *entity);

static void func_8019BD64(EffectEntity *entity);

void func_8019BCC4(EffectEntity *entity);

static void func_8019BCA8(EffectEntity *entity);

void func_8019BC08(EffectEntity *entity);

static void func_8019BBEC(EffectEntity *entity);

void func_801A0354(EffectEntity *entity);

void func_801A032C(EffectEntity *entity);

void func_801A02EC(EffectEntity *entity);

void func_801A0210(EffectEntity *entity);

void func_801A0198(EffectEntity *entity);

void func_8019F48C(EffectEntity *entity);

s32 func_8019F878(EffectEntity *arg0);

static void func_8019F430(EffectEntity *entity);

void func_8019F418(EffectEntity *entity);

void func_8019F370(EffectEntity *entity);

void func_8019F308(EffectEntity *entity);

void func_8019F2B8(EffectEntity *entity);

void func_8019F210(EffectEntity *entity);

static void func_8019F1A8(EffectEntity *entity);

static void func_8019F15C(EffectEntity *entity);

void func_8019E390(EffectEntity *entity);

void func_8019E348(EffectEntity *entity);

static void func_8019E2EC(EffectEntity *entity);

void func_8019D180(EffectEntity *entity);

void func_8019D0DC(EffectEntity *entity);

void func_8019CEEC(EffectEntity *entity);

void func_8019CE44(EffectEntity *entity);

void func_8019CDA0(EffectEntity *entity);

void func_8019CB68(EffectEntity *entity);

void func_8019C4E4(EffectEntity *entity);

void func_8019C49C(EffectEntity *entity);

void func_8019C58C(EffectEntity *entity);

void func_8019C3F8(EffectEntity *entity);

void func_8019BFBC(EffectEntity *entity);

void func_8019BF74(EffectEntity *entity);

void func_8019BEDC(EffectEntity *entity);

extern func_8019DBE4_arg0 D_801CA1FC;

typedef struct {
    /** 0x00 */ u8 pad00[0x10];
    /** 0x10 */ s32 unk10;
} func_8019C328_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0x74];
    /** 0x74 */ EffectPoseModel *unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ u8 pad7C[0x80 - 0x7C];
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x94 - 0x84];
    /** 0x94 */ s32 unk94[299];
} func_8019B8E8_task;

extern func_800BB368_out D_801CB32C;

void func_8019E9F4(EffectEntity *entity);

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

extern D_801CA55C_Struct D_801CA0D8[];

extern D_801CA558_Struct D_801CA3EC;

extern u8 D_801A0D68[];

void func_8019A928(SVECTOR *arg0, MATRIX *arg1) {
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

void func_8019A9B8(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

void func_8019AABC(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    func_8019AABC_arg2 *req = (func_8019AABC_arg2 *)arg2;
    BattleEffectPrim *prim;
    s32 *model;
    EffectVertexAnim *anim;
    SVECTOR *verts;
    MATRIX m;
    SVECTOR pos;
    VECTOR scale;
    MATRIX scaleMtx;
    s32 cursor;

    // The first two scale halves and the four colour bytes are read a word at a time.
    if ((*(s32 *)arg1->scale | arg1->scale[2]) == 0) {
        return;
    }
    if (arg1->depth >= ONE && *(u32 *)&arg1->colour == 0) {
        return;
    }
    prim = func_800B3698(sizeof(BattleEffectPrim));
    model = (s32 *)arg0[0];
    anim = (EffectVertexAnim *)((u8 *)model + model[arg1->mesh + 2]);
    prim->dispatch = (s32 *)anim;
    if (arg1->frameA == arg1->frameB) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->unk04 = (s32 *)verts;
    } else if (arg1->weight == 0) {
        if (arg1->frameA == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameA * anim->count];
        }
        prim->unk04 = (s32 *)verts;
    } else if (arg1->weight == ONE) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->unk04 = (s32 *)verts;
    } else {
        // The match needs anim read back from the primitive here.
        func_8019A9B8((EffectVertexAnim *)prim->dispatch, arg1->frameA, arg1->frameB, arg1->weight, req->unk48);
        prim->unk04 = (s32 *)req->unk48;
    }
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_40000) {
        func_8019A928((SVECTOR *)arg1->rot, &m);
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
    if (arg1->unk004 & EFFECT_PART_POSE_UNK004_FLAG_4000) {
        prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    } else {
        prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    }
    prim->depth = arg1->depth;
    if (prim->depth != 0) {
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        prim->unk08.word = *(u32 *)&arg1->colour;
    }
    // The match needs the result to go through a local.
    cursor = func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)g_effectPrimCursor);
    g_effectPrimCursor = (void *)cursor;
    func_800B36B8(sizeof(BattleEffectPrim));
}

static void func_8019AE50(EffectPoseModel *arg0, s32 *arg1, s32 arg2) {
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

static void func_8019AFD0(s32 arg0, func_8019AFD0_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_8019AFD0_END) {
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

static void func_8019B038(s32 arg0, func_8019B038_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_8019B038_END) {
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

static s32 *func_8019B0A0(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5) {
    s32 *cursor = *arg2;
    s32 *vel;
    s32 *acc;
    s32 *pos;

    if (D_801CA3D0 != 0) {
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
        func_8019B038(arg4, (func_8019B038_arg1 *)(arg1 + *cursor++), arg3);
        arg5[0] = *arg3++ >> 16;
        arg5[1] = *arg3++ >> 16;
        arg5[2] = *arg3++ >> 16;
    } else if (arg0 & (EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_VEL0) {
        func_8019B038(arg4, (func_8019B038_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    } else if (arg0 & EFFECT_POSE_ACC0) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_ACC0) {
        func_8019B038(arg4, (func_8019B038_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    }
    *arg2 = cursor;
    return arg3;
}

static s32 func_8019B2AC(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2) {
    EffectPartPose part;
    s32 *cursor;
    EffectPoseParts *parts;
    s32 *offset;
    func_8019B2AC_table depthTab;
    func_8019B2AC_table animTab;
    u8 *entry;
    func_8019B2AC_slot slot;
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
        slot.word = func_8019B0A0(flags, entry, &cursor, slot.word, arg0[1], part.pos);
        slot.word = func_8019B0A0(flags >> 3, entry, &cursor, slot.word, arg0[1], part.rot);
        slot.word = func_8019B0A0(flags >> 6, entry, &cursor, slot.word, arg0[1], part.scale);

        if (D_801CA3D0 != 0) {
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
            func_8019AFD0(arg0[1], (func_8019AFD0_arg1 *)(entry + *cursor++), slot.shalf);

            part.colour.r = *slot.half++ >> 8;
            part.colour.g = *slot.half++ >> 8;
            part.colour.b = *slot.half >> 8;
            part.colour.cd = 0;
            slot.word++;
        } else if (flags & (EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_VEL3) {
            func_8019AFD0(arg0[1], (func_8019AFD0_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        } else if (flags & EFFECT_POSE_ACC3) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_ACC3) {
            func_8019AFD0(arg0[1], (func_8019AFD0_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            if (D_801CA3D0 == 0) {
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
                if (depthKey == FUNC_8019AFD0_END) {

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
            if (D_801CA3D0 == 0) {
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
                if (animKey == FUNC_8019AFD0_END) {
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
    if (D_801CA3D0 == 0) {
        arg0[1]++;
    }
    return frames - arg0[1];
}

void func_8019B8CC(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2,
                   s16 arg3, s16 arg4, s16 arg5) {
    func_8019B8CC_task *task;

    task = effectSpawnTask(&D_801D11DC, arg1, sizeof(func_8019B8CC_task), arg0);
    task->unk74.model = arg2;
    task->unk78 = arg3;
    task->unk80 = arg4;
    task->unk82 = arg5;
}

s32 func_8019B944(func_801A745C_arg0 *arg0) {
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
    req.unk48 = D_801CB1BC;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    return func_8019B2AC(arg0->unk94, func_8019AABC, (EffectDrawRequest *)&req);
}

void func_8019BA68(func_801A745C_arg0 *arg0) {
    func_801A66E0_arg2 req;

    req.unk0 = arg0->unk30;
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801CB1BC;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    func_8019B2AC(arg0->unk94, func_8019AABC, (EffectDrawRequest *)&req);
}

void func_8019BB88(EffectEntity *entity) {
    func_8019B8CC_task *task = (func_8019B8CC_task *)entity;
    func_8019AABC_arg2 req;

    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = entity->pos.vx;
    req.unk0.t[1] = entity->pos.vy;
    req.unk0.t[2] = entity->pos.vz;
    req.unk48 = D_801CB1BC;
    func_8019B2AC(task->unk94, func_8019AABC, (EffectDrawRequest *)&req);
}

static void func_8019BBEC(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_8019BC08(EffectEntity *entity) {
}

static s32 func_8019BC10(EffectEntity *entity) {
    EffectHandler handlers[2] = { func_8019BBEC, func_8019BC08 };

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

static void func_8019BCA8(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_8019BCC4(EffectEntity *entity) {
}

static s32 func_8019BCCC(EffectEntity *entity) {
    EffectHandler handlers[2] = { func_8019BCA8, func_8019BCC4 };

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

static void func_8019BD64(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_8019BD80(EffectEntity *entity) {
}

static s32 func_8019BD88(EffectEntity *entity) {
    EffectHandler handlers[2] = { func_8019BD64, func_8019BD80 };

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

static void func_8019BE20(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_8019BE3C(EffectEntity *entity) {
}

static s32 func_8019BE44(EffectEntity *entity) {
    EffectHandler handlers[2] = { func_8019BE20, func_8019BE3C };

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

void func_8019BEDC(EffectEntity *entity) {
    func_801A745C_arg0 *model = (func_801A745C_arg0 *)entity;

    func_8019AE50(model->unk74, model->unk94, model->unk78);
    model->unk1C = D_801A0A44->unk0;
    model->unk50.vx = model->unk50.vy = model->unk50.vz = ONE;
    func_8019B944(model);
    func_800C4764(D_801A0A48, 0, 128);
    model->unk29++;
}

void func_8019BF74(EffectEntity *entity) {
    if (func_8019B944((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_8019BFBC(EffectEntity *entity) {
}

static s32 func_8019BFC4(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019BEDC, func_8019BF74, func_8019BFBC };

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

void func_8019C064(EffectEntity *entity) {
    func_801A745C_arg0 *arg0 = (func_801A745C_arg0 *)entity;

    func_8019AE50(arg0->unk74, arg0->unk94, arg0->unk78);
    arg0->unk1C = D_801A0A44->unk0;
    arg0->unk50.vz = 0x1000;
    arg0->unk50.vy = 0x1000;
    arg0->unk50.vx = 0x1000;
    arg0->unk1C.vy -= 0x180;
    func_8019B944(arg0);
    arg0->unk29++;
}

void func_8019C0F4(EffectEntity *entity) {
    if (func_8019B944((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_8019C13C(EffectEntity *entity) {
}

static s32 func_8019C144(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019C064, func_8019C0F4, func_8019C13C };
    func_8019B8CC_task *task = (func_8019B8CC_task *)entity;

    handlers[entity->pc](entity);
    func_801A199C(task->unk74.words + task->unk74.offsets->unk08 / 4, 0xC);
    func_801A199C(task->unk74.words + task->unk74.offsets->unk14 / 4, 0xC);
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

void func_8019C244(EffectEntity *entity) {
    func_801A745C_arg0 *task = (func_801A745C_arg0 *)entity;

    func_8019AE50(task->unk74, task->unk94, task->unk78);
    task->unk1C = D_801A0A44->unk0;
    task->unk50.vx = task->unk50.vy = task->unk50.vz = ONE;
    task->unk1C.vy -= 1024;
    task->unk1C.vz -= 384;
    entity->pc++;
}

void func_8019C2D8(EffectEntity *entity) {
    if (func_8019B944((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_8019C320(EffectEntity *entity) {
}

s32 func_8019C328(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019C244, func_8019C2D8, func_8019C320 };
    func_8019B8E8_task *task = (func_8019B8E8_task *)entity;
    func_8019C328_arg0 *model;

    handlers[entity->pc](entity);
    model = (func_8019C328_arg0 *)task->unk74;
    func_801A199C((s32 *)model + model->unk10 / 4, 18);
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

void func_8019C3F8(EffectEntity *entity) {
    func_801A745C_arg0 *model = (func_801A745C_arg0 *)entity;

    func_8019AE50(model->unk74, model->unk94, model->unk78);
    model->unk1C = D_801A0A44->unk8;
    model->unk50.vx = model->unk50.vy = model->unk50.vz = ONE;
    model->unk1C.vy -= 500;
    func_8019B944(model);
    func_800C4764(D_801A0D68, 0, 128);
    model->unk29++;
}

void func_8019C49C(EffectEntity *entity) {
    if (func_8019B944((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_8019C4E4(EffectEntity *entity) {
}

static s32 func_8019C4EC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019C3F8, func_8019C49C, func_8019C4E4 };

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

void func_8019C58C(EffectEntity *entity) {
    func_801A745C_arg0 *model = (func_801A745C_arg0 *)entity;

    func_8019AE50(model->unk74, model->unk94, model->unk78);
    model->unk1C = D_801A0A44->unk8;
    model->unk50.vx = model->unk50.vy = model->unk50.vz = ONE;
    func_8019B944(model);
    model->unk29++;
}

void func_8019C610(EffectEntity *entity) {
    if (func_8019B944((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_8019C658(EffectEntity *entity) {
}

static s32 func_8019C660(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019C58C, func_8019C610, func_8019C658 };
    func_8019B8CC_task *task = (func_8019B8CC_task *)entity;

    handlers[entity->pc](entity);
    func_801A199C(task->unk74.words + task->unk74.offsets->unk08 / 4, 6);
    func_801A199C(task->unk74.words + task->unk74.offsets->unk0C / 4, 4);
    func_801A199C(task->unk74.words + task->unk74.offsets->unk10 / 4, 6);
    func_801A199C(task->unk74.words + task->unk74.offsets->unk1C / 4, 8);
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

static void func_8019C7C0(s32 arg0) {
    if (arg0 == 0) {
        if (D_801CA3CC == 1) {
            D_801CA3CC = 0;
            D_801CA3D0 = 0;
            func_800C5338(0);
        }
    } else if (D_801CA3CC == 0) {
        D_801CA3CC = 1;
        D_801CA3D0 = 1;
        func_800C5338(1);
    }
}

void func_8019C82C(s32 arg0) {
    if (arg0 == 0) {
        if (D_801CA3CC == 1) {
            D_801CA3CC = 0;
            D_801CA3D0 = 0;
        }
    } else if (D_801CA3CC == 0) {
        D_801CA3CC = 1;
        D_801CA3D0 = 1;
    }
}

void func_8019C874(s32 arg0) {
    func_800BB084(D_801CA55C->unkC);
    D_801CA558->unk164 = 0;
}

void func_8019C8A8(s32 arg0) {
    D_801CA558->unk100 += D_801CA55C->unk8;
    D_801CA558->unk164 = 0;
}

void func_8019C8D0(s32 arg0) {
    func_800C49A8(D_801CA55C->unkC, &D_801CA558->unk16A);
    D_801CA558->unk164 = 0;
}

void func_8019C918(s32 arg0) {
    D_801CA558->unk100 += D_801CA55C->unk8;
    D_801CA558->unk16A = 1;
    D_801CA558->unk164 = 0;
}

void func_8019C94C(s32 arg0) {
    D_801CA558->unk164 = 0;
}

void func_8019C95C(s32 arg0) {
    D_801CA558->unk164 = 0;
}

void func_8019C96C(s32 arg0) {
    D_801CA558->unk164 = 0;
}

void func_8019C97C(s32 arg0) {
    D_801CA558->unk164 = 0;
}

void func_8019C98C(s32 arg0) {
    D_801CA558->unk164 = 0;
}

void func_8019C99C(s32 arg0) {
    D_801CA558->unk164 = 0;
}

void func_8019C9AC(s32 arg0) {
    D_801CA558->unk164 = 0;
}

void func_8019C9BC(s32 arg0) {
    D_801CA558->unk164 = 0;
}

s32 func_8019C9CC(void) {
    if (D_801CA558->unk166 != 0) {
        return 0;
    }
    if (D_801CA55C->unk0 != 0) {
        return 0;
    }
    D_801CA558->unk166 = 1;
    D_801CA55C++;
    return 1;
}

void func_8019CA20(void) {
    D_801CA55C = D_801CA0D8;
    D_801CA558 = &D_801CA3EC;
    effectZeroWords(D_801CA558, sizeof(D_801CA558_Struct));
    D_801CA558->unk100 = D_801CA3DC;
    D_801CA3DC += 0xA000;
    D_801CA558->unk114[0] = PSX_RAM(u8, 0x801E1000);
    D_801CA558->unk114[1] = PSX_RAM(u8, 0x801E1000);
    D_801CA558->unk114[2] = PSX_RAM(u8, 0x801E1000);
    D_801CA558->unk114[3] = PSX_RAM(u8, 0x801E1000);
    D_801CA558->unk104[0] = PSX_RAM(u8, 0x801E1000);
    D_801CA558->unk104[1] = PSX_RAM(u8, 0x801E5EE0);
    D_801CA558->unk104[2] = PSX_RAM(u8, 0x801E1000);
    D_801CA558->unk104[3] = PSX_RAM(u8, 0x801E1000);
    D_801CA558->unk124.ptr[0] = PSX_RAM(u8, 0x801E1000);
    D_801CA558->unk124.ptr[1] = PSX_RAM(u8, 0x801E1000);
    D_801CA558->unk124.ptr[2] = PSX_RAM(u8, 0x801E7864);
    D_801CA558->unk124.ptr[3] = PSX_RAM(u8, 0x801EB56C);
    D_801CA558->unk124.ptr[4] = PSX_RAM(u8, 0x801EEE58);
    D_801CA558->unk124.ptr[5] = PSX_RAM(u8, 0x801E1000);
    D_801CA558->unk124.ptr[6] = PSX_RAM(u8, 0x801E1000);
    D_801CA558->unk124.ptr[7] = PSX_RAM(u8, 0x801E1000);
    D_801CA558->unk144[0] = PSX_RAM(u8, 0x801E1000);
    D_801CA558->unk144[1] = PSX_RAM(u8, 0x801E1000);
    D_801CA558->unk144[2] = PSX_RAM(u8, 0x801E1000);
    D_801CA558->unk144[3] = PSX_RAM(u8, 0x801E1000);
    D_801CA558->unk144[4] = PSX_RAM(u8, 0x801E1000);
    D_801CA558->unk144[5] = PSX_RAM(u8, 0x801E1000);
    D_801CA558->unk144[6] = PSX_RAM(u8, 0x801E1000);
    D_801CA558->unk144[7] = PSX_RAM(u8, 0x801E1000);
    D_801CA558->unk164 = 0;
    D_801CA558->unk166 = 0;
}

static void func_8019CB14(void) {
    D_801CA558->unk0[D_801CA558->unk168] = D_801CA55C->unkC;
    D_801CA558->unk80[D_801CA558->unk168] = D_801CA55C->unkC + D_801CA55C->unk8;
    D_801CA558->unk168++;
}

void func_8019CB68(EffectEntity *entity) {
    switch (D_801CA55C->unk0) {
    case 0:
        D_801CA558->unk166 = 0;
        break;
    case 1:
        D_801CA558->unk164 = 1;
        D_801CA55C->unkC = D_801CA558->unk100;
        func_8009B5C4(D_801CA55C->unk2, D_801CA55C->unkC, 0, func_8019C874);
        entity->pc++;
        break;
    case 2:
        D_801CA558->unk164 = 1;
        D_801CA55C->unkC = D_801CA558->unk104[D_801CA55C->unk4];
        func_8009B5C4(D_801CA55C->unk2, D_801CA55C->unkC, 0, func_8019C94C);
        func_8019CB14();
        entity->pc++;
        break;
    case 3:
        D_801CA558->unk164 = 1;
        D_801CA55C->unkC = D_801CA558->unk124.ptr[D_801CA55C->unk4];
        func_8009B5C4(D_801CA55C->unk2, D_801CA55C->unkC, 0, func_8019C96C);
        func_8019CB14();
        entity->pc++;
        break;
    case 4:
        D_801CA558->unk164 = 1;
        D_801CA55C->unkC = D_801CA558->unk144[D_801CA55C->unk4];
        func_8009B5C4(D_801CA55C->unk2, D_801CA55C->unkC, 0, func_8019C98C);
        func_8019CB14();
        entity->pc++;
        break;
    case 5:
        D_801CA558->unk164 = 1;
        D_801CA55C->unkC = D_801CA558->unk114[D_801CA55C->unk4];
        func_8009B5C4(D_801CA55C->unk2, D_801CA55C->unkC, 0, func_8019C9AC);
        func_8019CB14();
        entity->pc++;
        break;
    case 6:
        D_801CA558->unk164 = 1;
        D_801CA55C->unkC = D_801CA558->unk100;
        func_8009B5C4(D_801CA55C->unk2, D_801CA55C->unkC, 0, func_8019C8D0);
        entity->pc++;
        break;
    case 0xFF:
        D_801CA558->unk166 = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        break;
    }
}

void func_8019CDA0(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801CA55C->unk0 == 6) {
        if (D_801CA558->unk164 == 0 && D_801CA558->unk16A != 0) {
            D_801CA558->unk16A = 0;
            D_801CA55C++;
            entity->pc--;
        }
    } else if (D_801CA558->unk164 == 0) {
        D_801CA55C++;
        entity->pc--;
    }
}

void func_8019CE44(EffectEntity *entity) {
}

static s32 func_8019CE4C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019CB68, func_8019CDA0, func_8019CE44 };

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

void func_8019CEEC(EffectEntity *entity) {
    switch (D_801CA55C->unk0) {
    case 0:
        D_801CA55C++;
        D_801CA558->unk166 = 1;
        break;
    case 1:
        D_801CA558->unk164 = 1;
        D_801CA55C->unkC = D_801CA558->unk100;
        func_8009B5C4(D_801CA55C->unk2, D_801CA55C->unkC, 0, func_8019C8A8);
        entity->pc++;
        break;
    case 2:
        D_801CA558->unk164 = 1;
        D_801CA55C->unkC = D_801CA558->unk104[D_801CA55C->unk4];
        func_8009B5C4(D_801CA55C->unk2, D_801CA55C->unkC, 0, func_8019C95C);
        entity->pc++;
        break;
    case 3:
        D_801CA558->unk164 = 1;
        D_801CA55C->unkC = D_801CA558->unk124.ptr[D_801CA55C->unk4];
        func_8009B5C4(D_801CA55C->unk2, D_801CA55C->unkC, 0, func_8019C97C);
        entity->pc++;
        break;
    case 4:
        D_801CA558->unk164 = 1;
        D_801CA55C->unkC = D_801CA558->unk144[D_801CA55C->unk4];
        func_8009B5C4(D_801CA55C->unk2, D_801CA55C->unkC, 0, func_8019C99C);
        entity->pc++;
        break;
    case 5:
        D_801CA558->unk164 = 1;
        D_801CA55C->unkC = D_801CA558->unk114[D_801CA55C->unk4];
        func_8009B5C4(D_801CA55C->unk2, D_801CA55C->unkC, 0, func_8019C9BC);
        entity->pc++;
        break;
    case 6:
        D_801CA558->unk164 = 1;
        D_801CA55C->unkC = D_801CA558->unk100;
        func_8009B5C4(D_801CA55C->unk2, D_801CA55C->unkC, 0, func_8019C918);
        entity->pc++;
        break;
    case 0xFF:
        D_801CA558->unk166 = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        break;
    }
}

void func_8019D0DC(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801CA55C->unk0 == 6) {
        if (D_801CA558->unk164 == 0 && D_801CA558->unk16A != 0) {
            D_801CA558->unk16A = 0;
            D_801CA55C++;
            entity->pc--;
        }
    } else if (D_801CA558->unk164 == 0) {
        D_801CA55C++;
        entity->pc--;
    }
}

void func_8019D180(EffectEntity *entity) {
}

static s32 func_8019D188(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019CEEC, func_8019D0DC, func_8019D180 };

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

void func_8019D228(void) {
    s32 count;
    s32 i;

    effectTextInit();
    count = D_801CA558->unk168;
    if (count > 16) {
        count = 16;
    }
    for (i = 0; i < count; i++) {
        // The two pointer arrays are passed as 32-bit values.
        effectTextHex((u32)D_801CA558->unk0[i]);
        effectTextHex((u32)D_801CA558->unk80[i]);
        effectTextNewline();
    }
}

static void func_8019D2D8(SVECTOR *arg0) {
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

void func_8019D468(void) {
    MATRIX mtx;
    SVECTOR offset;
    SVECTOR moved;
    SVECTOR pos;

    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, D_801CA1F8->unkDA);
    effectMatrixRotX(&mtx, D_801CA1F8->unkD8);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = D_801CA1F8->unkDE;
    gte_SetRotMatrix(&mtx);
    gte_ldv0(&offset);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stsv(&moved);
    switch (D_801CA1F8->unkCE) {
    case 0:
        pos.vx = D_801CA1F8->unk5C.vx + moved.vx;
        pos.vy = D_801CA1F8->unk5C.vy + moved.vy;
        pos.vz = D_801CA1F8->unk5C.vz + moved.vz;
        D_801CA1F8->unk54 = pos;
        break;
    case 1:
        pos.vx = D_801CA1F8->unk54.vx + moved.vx;
        pos.vy = D_801CA1F8->unk54.vy + moved.vy;
        pos.vz = D_801CA1F8->unk54.vz + moved.vz;
        D_801CA1F8->unk5C.vx = pos.vx + moved.vx;
        D_801CA1F8->unk5C.vy = pos.vy + moved.vy;
        D_801CA1F8->unk5C.vz = pos.vz + moved.vz;
        break;
    }
    D_800E3D78 = D_801CA1F8->unk5C;
    D_800E3D70 = pos;
    D_800FA500 = D_801CA1F8->unkE0;
    D_800F02A0 = D_801CA1F8->unkDC;
}

s32 func_8019D698(void) {
    s32 result = 0;

    D_801CA1F8->unkE2 = D_801CA1F8->unkE2 + 1;
    if (D_801CA1F8->unk50 == NULL) {
        D_801CA1F8->unkD2 = D_801CA1F8->unkD2 + D_801CA1F8->unkD4;
        if (D_801CA1F8->unkD4 > 0) {
            if (D_801CA1F8->unkD6 < D_801CA1F8->unkD2) {
                D_801CA1F8->unkD2 = D_801CA1F8->unkD6;
            }
        } else if (D_801CA1F8->unkD4 < 0) {
            if (D_801CA1F8->unkD2 < D_801CA1F8->unkD6) {
                D_801CA1F8->unkD2 = D_801CA1F8->unkD6;
            }
        }
        D_801CA1F8->unkD0 = D_801CA1F8->unkD0 + D_801CA1F8->unkD2;
    } else {
        D_801CA1F8->unkD0 = *D_801CA1F8->unk50;
        if (D_801CA1F8->unkD0 != 0x1000) {
            D_801CA1F8->unk50++;
        }
    }
    if (D_801CA1F8->unkD0 >= 0x1000) {
        D_801CA1F8->unkD0 = 0x1000;
        result = 1;
    }
    if (D_801CA1F8->unkB4 == 0) {
        s16 a = D_801CA1F8->unkC2;
        s16 b = D_801CA1F8->unkC4;
        if (a > b) {
            b += 0x1000;
        }
        D_801CA1F8->unkD8 = (a + (b - a) * D_801CA1F8->unkD0 / 4096) & 0xFFF;
    } else {
        s16 a = D_801CA1F8->unkC2;
        s16 b = D_801CA1F8->unkC4;
        if (a < b) {
            a += 0x1000;
        }
        D_801CA1F8->unkD8 = (a + (b - a) * D_801CA1F8->unkD0 / 4096) & 0xFFF;
    }
    switch (D_801CA1F8->unkB6) {
    case 0:
        {
            s16 a = D_801CA1F8->unkC6;
            s16 b = D_801CA1F8->unkC8;
            if (a > b) {
                b += 0x1000;
            }
            D_801CA1F8->unkDA = (a + (b - a) * D_801CA1F8->unkD0 / 4096) & 0xFFF;
        }
        break;
    case 1:
        {
            s16 a = D_801CA1F8->unkC6;
            s16 b = D_801CA1F8->unkC8;
            if (a < b) {
                a += 0x1000;
            }
            D_801CA1F8->unkDA = (a + (b - a) * D_801CA1F8->unkD0 / 4096) & 0xFFF;
        }
        break;
    case 2:
        // the match needs this empty case
        break;
    }
    if (D_801CA1F8->unkB8 == 0) {
        s16 a = D_801CA1F8->unkCA;
        s16 b = D_801CA1F8->unkCC;
        if (a > b) {
            b += 0x1000;
        }
        D_801CA1F8->unkDC = (a + (b - a) * D_801CA1F8->unkD0 / 4096) & 0xFFF;
    } else {
        s16 a = D_801CA1F8->unkCA;
        s16 b = D_801CA1F8->unkCC;
        if (a < b) {
            a += 0x1000;
        }
        D_801CA1F8->unkDC = (a + (b - a) * D_801CA1F8->unkD0 / 4096) & 0xFFF;
    }
    D_801CA1F8->unkE0 = D_801CA1F8->unkBA + (D_801CA1F8->unkBC - D_801CA1F8->unkBA) * D_801CA1F8->unkD0 / 4096;
    D_801CA1F8->unkDE = D_801CA1F8->unkBE + (D_801CA1F8->unkC0 - D_801CA1F8->unkBE) * D_801CA1F8->unkD0 / 4096;
    switch (D_801CA1F8->unkCE) {
    case 0:
        D_801CA1F8->unk5C.vx = D_801CA1F8->unk64.vx + (D_801CA1F8->unk6C.vx - D_801CA1F8->unk64.vx) * D_801CA1F8->unkD0 / 4096;
        D_801CA1F8->unk5C.vy = D_801CA1F8->unk64.vy + (D_801CA1F8->unk6C.vy - D_801CA1F8->unk64.vy) * D_801CA1F8->unkD0 / 4096;
        D_801CA1F8->unk5C.vz = D_801CA1F8->unk64.vz + (D_801CA1F8->unk6C.vz - D_801CA1F8->unk64.vz) * D_801CA1F8->unkD0 / 4096;
        break;
    case 1:
        D_801CA1F8->unk54.vx = D_801CA1F8->unk74.vx + (D_801CA1F8->unk7C.vx - D_801CA1F8->unk74.vx) * D_801CA1F8->unkD0 / 4096;
        D_801CA1F8->unk54.vy = D_801CA1F8->unk74.vy + (D_801CA1F8->unk7C.vy - D_801CA1F8->unk74.vy) * D_801CA1F8->unkD0 / 4096;
        D_801CA1F8->unk54.vz = D_801CA1F8->unk74.vz + (D_801CA1F8->unk7C.vz - D_801CA1F8->unk74.vz) * D_801CA1F8->unkD0 / 4096;
        break;
    }
    func_8019D468();
    return result;
}

void func_8019DBB4(void) {
    effectZeroWords(D_801CA1F8, sizeof(D_801CA1F8_Struct));
}

void func_8019DBDC(void) {
}

void func_8019DBE4(func_8019DBE4_arg0 *arg0, SVECTOR *arg1, s16 arg2) {
    MATRIX mtx;
    SVECTOR out;

    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, D_801CA1F8->unkE8);
    D_801CA1F8->unkAC = arg0;
    D_801CA1F8->unkE2 = 0;
    D_801CA1F8->unkD0 = 0;
    D_801CA1F8->unk50 = arg0->unk0;
    D_801CA1F8->unkA4 = *arg1;
    switch (arg2) {
    case 0:
        D_801CA1F8->unkC2 = arg0->unk2A;
        D_801CA1F8->unkC6 = arg0->unk2E;
        D_801CA1F8->unkCA = arg0->unk32;
        D_801CA1F8->unkBA = arg0->unk36;
        D_801CA1F8->unkBE = arg0->unk26;
        break;
    case 1:
        D_801CA1F8->unkC2 = D_801CA1F8->unkD8;
        D_801CA1F8->unkC6 = D_801CA1F8->unkDA;
        D_801CA1F8->unkCA = D_801CA1F8->unkDC;
        D_801CA1F8->unkBA = D_801CA1F8->unkE0;
        D_801CA1F8->unkBE = D_801CA1F8->unkDE;
        break;
    }
    D_801CA1F8->unkD2 = arg0->unk3A;
    D_801CA1F8->unkD4 = arg0->unk3C;
    D_801CA1F8->unkD6 = arg0->unk3E;
    D_801CA1F8->unkCE = arg0->unk24;
    D_801CA1F8->unkC4 = arg0->unk2C;
    D_801CA1F8->unkC8 = arg0->unk30;
    D_801CA1F8->unkCC = arg0->unk34;
    D_801CA1F8->unkB4 = arg0->unk40;
    D_801CA1F8->unkB6 = arg0->unk42;
    D_801CA1F8->unkB8 = arg0->unk44;
    D_801CA1F8->unkBC = arg0->unk38;
    D_801CA1F8->unkC0 = arg0->unk28;
    D_801CA1F8->unkC6 = (D_801CA1F8->unkC6 + D_801CA1F8->unkE8) & 0xFFF;
    D_801CA1F8->unkC8 = (D_801CA1F8->unkC8 + D_801CA1F8->unkE8) & 0xFFF;
    switch (D_801CA1F8->unkCE) {
    case 0:
        D_801CA1F8->unk64 = D_801CA1F8->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk4, &out);
        D_801CA1F8->unk64.vx += out.vx;
        D_801CA1F8->unk64.vy += out.vy;
        D_801CA1F8->unk64.vz += out.vz;
        D_801CA1F8->unk6C = D_801CA1F8->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unkC, &out);
        D_801CA1F8->unk6C.vx += out.vx;
        D_801CA1F8->unk6C.vy += out.vy;
        D_801CA1F8->unk6C.vz += out.vz;
        break;
    case 1:
        D_801CA1F8->unk74 = D_801CA1F8->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk14, &out);
        D_801CA1F8->unk74.vx += out.vx;
        D_801CA1F8->unk74.vy += out.vy;
        D_801CA1F8->unk74.vz += out.vz;
        D_801CA1F8->unk7C = D_801CA1F8->unkA4;
        ApplyMatrixSV(&mtx, &arg0->unk1C, &out);
        D_801CA1F8->unk7C.vx += out.vx;
        D_801CA1F8->unk7C.vy += out.vy;
        D_801CA1F8->unk7C.vz += out.vz;
        break;
    }
    func_8019D698();
}

void func_8019DFA0(D_801CA1F8_unk0 *arg0, s16 *arg1) {
    s16 *data = *arg0->unk0;
    s16 value = *data++;
    arg0->unk8 = value;
    switch (value) {
    case 0:
        break;
    case 1:
        if (*data == FUNC_8019DFA0_VALUE_7FFE) {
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

static s32 func_8019E03C(D_801CA1F8_unk0 *arg0, s16 *arg1) {
    s16 value;
    s16 base;

    switch (arg0->unk8) {
    case 0:
        value = *arg0->unk4;
        if (value == FUNC_8019E03C_END) {
            return 1;
        }
        arg0->unkE = value;
        *arg1 = value;
        arg0->unk4++;
        break;
    case 1:
        value = *arg0->unk4;
        if (value == FUNC_8019E03C_END) {
            return 1;
        }
        arg0->unk4++;
        base = arg0->unkA;
        value = base + (arg0->unkC - base) * value / 4096;
        arg0->unkE = value;
        *arg1 = value;
        break;
    case 2:
        if (D_801CA1F8->unkE6 >= arg0->unk10) {
            return 1;
        }
        break;
    }
    return 0;
}

s32 func_8019E134(D_801CA1F8_unk0 *arg0, s16 *arg1) {
    if (arg0->unk0[0] == NULL) {
        return 1;
    }
    if (func_8019E03C(arg0, arg1) != 1) {
        return 0;
    }
    arg0->unk0++;
    if (arg0->unk0[0] != NULL) {
        func_8019DFA0(arg0, arg1);
        return 0;
    }
    return 1;
}

void func_8019E1C4(func_8019E1C4_arg0 *arg0) {
    D_801CA1F8->unkE6 = 0;
    D_801CA1F8->unk0[0].unk0 = arg0->unk0;
    D_801CA1F8->unk0[1].unk0 = arg0->unk4;
    D_801CA1F8->unk0[2].unk0 = arg0->unk8;
    D_801CA1F8->unk0[3].unk0 = arg0->unkC;
    func_8019DFA0(&D_801CA1F8->unk0[0], &D_801CA1F8->unk5C.vy);
    func_8019DFA0(&D_801CA1F8->unk0[1], &D_801CA1F8->unkDE);
    func_8019DFA0(&D_801CA1F8->unk0[2], &D_801CA1F8->unkD8);
    func_8019DFA0(&D_801CA1F8->unk0[3], &D_801CA1F8->unkDA);
}

void func_8019E264(void) {
    func_8019E134(&D_801CA1F8->unk0[0], &D_801CA1F8->unk5C.vy);
    func_8019E134(&D_801CA1F8->unk0[1], &D_801CA1F8->unkDE);
    func_8019E134(&D_801CA1F8->unk0[2], &D_801CA1F8->unkD8);
    func_8019E134(&D_801CA1F8->unk0[3], &D_801CA1F8->unkDA);
    D_801CA1F8->unkE6++;
    func_8019D468();
}

static void func_8019E2EC(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_8019E348(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_8019E390(EffectEntity *entity) {
}

static s32 func_8019E398(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019E2EC, func_8019E348, func_8019E390 };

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

static void func_8019E438(func_8019E438_arg0 *arg0, func_8019E438_arg1 *arg1, u16 arg2) {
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

void func_8019E4F8(EffectEntity *entity, s16 arg1) {
    entity->unk136 = 0;
    func_800BCF6C(&entity->unk090, &entity->unk090.unk00C, arg1);
}

s32 func_8019E52C(EffectEntity *entity) {
    func_8019E438_arg0 *task = (func_8019E438_arg0 *)entity;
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

s32 func_8019E5C8(EffectEntity *entity) {
    s32 result = 0;

    entity->unk136++;
    if (func_800BCA3C(&entity->unk090, &entity->unk090.unk00C) == 1) {
        entity->unk138 = 0;
        result = 1;
    }
    return result;
}

s32 func_8019E628(func_8019E438_arg0 *arg0, func_800BB368_out *arg1, s32 arg2) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    struct EffectAttachment *attachment;
    func_8019E628_scratch *scratch;
    SVECTOR centre;

    scratch = func_800B3698(sizeof(func_8019E628_scratch));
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
    func_800B36B8(sizeof(func_8019E628_scratch));
    return arg2;
}


static void func_8019E8CC(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

void func_8019E8E4(BattleEffectSlot *arg0, u16 arg1, u16 arg2) {
    D_800F05F0_Entry *entry = (D_800F05F0_Entry *)arg0->unk084;
    func_8019E8E4_record *record;
    u8 *uv;
    RECT rect;
    s32 n;
    s32 i;
    s32 x;
    s32 y;

    if (entry->unk30 == NULL || entry->unk30[arg1] == 0) {
        return;
    }
    record = (func_8019E8E4_record *)(entry->unk30 + entry->unk30[arg1]);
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
void func_8019E9F4(EffectEntity *entity) {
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
    func_8019E8E4(&((func_801ADED8_arg0 *)entity)->parts.unk30, entity->unk12E, entity->unk130);
}
#else
INCLUDE_ASM("asm/ovl/effect_098/nonmatchings/effect_098_A928", func_8019E9F4);
#endif

static void func_8019EAD4(EffectEntity *arg0, void *arg1, func_8019E438_arg1 *arg2, u16 arg3) {
    func_8019E438(effectSpawnTask(&D_801CF03C, arg1, sizeof(func_8019E438_arg0), arg0), arg2, arg3);
}

void func_8019EB2C(EffectEntity *arg0) {
    effectZeroWords(D_801A0A44, sizeof(D_801A0A44_Struct));
    D_801A0A44->unk0.vx = 0;
    D_801A0A44->unk0.vy = 0;
    D_801A0A44->unk0.vz = 0x800;
    func_801918FC(&D_801A0A44->unk8);
}

void func_8019EB78(EffectEntity *entity) {
    func_8019DBB4();
    func_8019DBE4(&D_801CA1FC, &D_801A0A44->unk0, 0);
    entity->pc++;
}

static void func_8019EBC8(EffectEntity *entity) {
    if (func_8019D698() == 1) {
        entity->pc++;
    }
}

void func_8019EC0C(EffectEntity *entity) {
    if (func_80190338(2) != 0) {
        func_8019DBE4(&D_801CA244, &D_801A0A44->unk0, 0);
        entity->pc++;
    }
}

void func_8019EC64(EffectEntity *entity) {
    func_8019D698();
    if (func_80190338(4) != 0) {
        func_8019DBE4(&D_801CA28C, &D_801A0A44->unk0, 0);
        entity->pc++;
    }
}

void func_8019ECC0(EffectEntity *entity) {
    if (func_8019D698() == 1) {
        func_8019DBE4(&D_801CA31C, &D_801A0A44->unk8, 0);
        entity->pc++;
    }
}

void func_8019ED1C(EffectEntity *entity) {
    if (func_8019D698() == 1) {
        func_8019DBE4(&D_801CA364, &D_801A0A44->unk8, 0);
        entity->pc++;
    }
}

void func_8019ED78(EffectEntity *entity) {
    func_8019D698();
    if (func_80190338(6) != 0) {
        entity->pc++;
    }
}

void func_8019EDC0(EffectEntity *entity) {
    func_8019DBDC();
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_8019EE00(EffectEntity *entity) {
}

static s32 func_8019EE08(EffectEntity *entity) {
    EffectHandler handlers[9] = { func_8019EB78, func_8019EBC8, func_8019EC0C, func_8019EC64, func_8019ECC0, func_8019ED1C, func_8019ED78, func_8019EDC0, func_8019EE00 };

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

void func_8019EED0(EffectEntity *entity) {
    entity->unk04C = &D_801A0F48;
    entity->unk052 = 0x13;
    entity->flags |= EFFECT_FLAG_DONE;
    entity->pos = D_801A0A44->unk0;
    entity->pos.vx = entity->pos.vx; // The original loads this field here and never uses it.
    entity->pos.vy -= 0x300;
    entity->unk054 = -0x100;
    entity->unk06C = 4;
    entity->pos.vz -= 0x280;
    entity->pc++;
}

void func_8019EF54(EffectEntity *entity) {
    entity->unk06C--;
    if (entity->unk06C <= 0) {
        entity->flags &= ~EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

static void func_8019EF90(EffectEntity *entity) {
    effectStepCounter(entity);
    if (entity->unk050 >= 9) {
        entity->unk06C = 2;
        entity->pc++;
    }
}

static void func_8019EFDC(EffectEntity *arg0) {
    effectStepCounter(arg0);
    if (arg0->unk050 >= 10) {
        arg0->unk050 = 8;
    }
    arg0->unk06C--;
    if (arg0->unk06C <= 0) {
        arg0->pc++;
    }
}

static void func_8019F048(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_8019F090(EffectEntity *arg0) {
}

static s32 func_8019F098(EffectEntity *arg0) {
    EffectHandler handlers[6] = {
        func_8019EED0, func_8019EF54, func_8019EF90,
        func_8019EFDC, func_8019F048, func_8019F090
    };

    handlers[arg0->pc](arg0);
    func_8019280C(arg0, 0x800);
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

static void func_8019F15C(EffectEntity *entity) {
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

static void func_8019F1A8(EffectEntity *entity) {
    // The match needs a pointer walk here: neither D_800EF738[i] nor tint[i] compiles to the same code.
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx += EFFECT_TINT_STEP;
    if (entity->pos.vx >= EFFECT_TINT_MAX) {
        entity->pos.vx = EFFECT_TINT_MAX;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    for (i = 0; i < D_800EF738_COUNT; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

void func_8019F210(EffectEntity *entity) {
}

static s32 func_8019F218(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019F15C, func_8019F1A8, func_8019F210 };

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

void func_8019F2B8(EffectEntity *entity) {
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

void func_8019F308(EffectEntity *entity) {
    // The match needs a pointer walk here: neither D_800EF738[i] nor tint[i] compiles to the same code.
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx += 0x100;
    if (entity->pos.vx >= 0xC00) {
        entity->pos.vx = 0xC00;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

void func_8019F370(EffectEntity *entity) {
}

static s32 func_8019F378(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019F2B8, func_8019F308, func_8019F370 };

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

void func_8019F418(EffectEntity *entity) {
    entity->pos.vx = 0xC00;
    entity->pc++;
}

static void func_8019F430(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx -= 0xC0;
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

void func_8019F48C(EffectEntity *entity) {
}

static s32 func_8019F494(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019F418, func_8019F430, func_8019F48C };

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

void func_8019F534(EffectEntity *entity) {
    func_8019E438_arg0 *arg0 = (func_8019E438_arg0 *)entity;

    arg0->parts.unk30.pos = D_801A0A44->unk0;
    arg0->parts.unk30.unk030 = &arg0->parts.unk114;
    arg0->parts.unk114.vx = arg0->parts.unk114.vy = arg0->parts.unk114.vz = 0x1800;
    func_8019E4F8(entity, 0);
    func_8019E8CC(entity, D_801CA3AC, 0);
    entity->pc++;
}

void func_8019F5C4(EffectEntity *entity) {
    if (func_8019E5C8(entity) == 1) {
        func_8019E4F8(entity, 1);
        entity->pc++;
    }
}

void func_8019F610(EffectEntity *entity) {
    func_8019E52C(entity);
    if (entity->unk136 >= 0) {
        func_8019E4F8(entity, 2);
        effectSpawnTask(&D_801CEEEC, func_8019F098, 0x70, entity);
        entity->pc++;
    }
}

void func_8019F67C(EffectEntity *entity) {
    if (func_8019E5C8(entity) == 1 && func_80190318(1) != 0) {
        func_8019E4F8(entity, 3);
        func_800C4764(D_801A0C00, 0, 0x80);
        entity->pc++;
    }
}

void func_8019F6EC(EffectEntity *entity) {
    func_8019E52C(entity);
    if (func_80190250(2) != 0) {
        entity->pc++;
    }
}

void func_8019F734(EffectEntity *entity) {
    func_8019E52C(entity);
    if (entity->unk136 >= 50) {
        entity->pc++;
    }
}

void func_8019F780(EffectEntity *entity) {
    func_8019E52C(entity);
    if (func_80190250(4) != 0) {
        func_8019E4F8(entity, 4);
        entity->pc++;
    }
}

void func_8019F7D0(EffectEntity *entity) {
    func_8019E438_arg0 *arg0 = (func_8019E438_arg0 *)entity;

    if (func_8019E5C8(&arg0->entity) == 1) {
        func_8019E4F8(&arg0->entity, 5);
        arg0->entity.pc++;
    }
}

void func_8019F81C(EffectEntity *entity) {
    func_8019E438_arg0 *arg0 = (func_8019E438_arg0 *)entity;

    func_8019E52C(&arg0->entity);
    if (arg0->entity.unk136 >= 20) {
        arg0->entity.flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        arg0->entity.pc++;
    }
}

void func_8019F870(EffectEntity *entity) {
}

s32 func_8019F878(EffectEntity *arg0) {
    EffectHandler handlers[10] = {
        func_8019F534, func_8019F5C4, func_8019F610, func_8019F67C, func_8019F6EC,
        func_8019F734, func_8019F780, func_8019F7D0, func_8019F81C, func_8019F870
    };

    handlers[arg0->pc](arg0);
    if (!(arg0->flags & EFFECT_FLAG_DONE)) {
        g_effectPrimCursor = (void *)func_8019E628((func_8019E438_arg0 *)arg0, &D_801CB32C, (s32)g_effectPrimCursor);
        func_8019E9F4(arg0);
    }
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

void func_8019F980(EffectEntity *entity) {
    D_801A0A44->unk52 = startVibration(D_801D12F8, 1, 0x80);
    effectStartChildScript(entity, func_8019E398, D_801DA534, 18, 45, 2);
    func_8019B8CC(entity, func_8019BFC4, &D_801DD79C, 0x4AC, 0, 0);
    effectSpawnTask(&D_801CEEEC, func_8019EE08, 0x70, entity);
    func_800BB084(D_801D6314);
    entity->pc++;
}

static void func_8019FA4C(EffectEntity *entity) {
    if (func_8019C9CC() == 1) {
        entity->pc++;
    }
}

static void func_8019FA90(EffectEntity *entity) {
    if (D_801CA558->unk166 == 0) {
        func_8019C7C0(0);
        entity->pc++;
    } else if (entity->unk024 >= 27) {
        func_8019C7C0(1);
    }
}

void func_8019FB00(EffectEntity *arg0) {
    if (arg0->unk024 >= 0x1C) {
        func_8019E438(effectSpawnTask(&D_801CF03C, func_8019F878, 0x140, arg0), &D_801D142C, 1);
        arg0->pc++;
    }
}

void func_8019FB74(EffectEntity *entity) {
    if (func_8019C9CC() == 1 && func_80190250(1) != 0) {
        entity->pc++;
    }
}

void func_8019FBC8(EffectEntity *entity) {
    if (D_801CA558->unk166 == 0) {
        entity->pc++;
    }
}

void func_8019FBFC(EffectEntity *entity) {
    if (func_80190318(2) != 0) {
        entity->pc++;
    }
}

static void func_8019FC40(EffectEntity *entity) {
    if (func_8019C9CC() == 1) {
        entity->pc++;
    }
}

void func_8019FC84(EffectEntity *entity) {
    if (D_801CA558->unk166 == 0) {
        entity->pc++;
    }
}

void func_8019FCB8(EffectEntity *entity) {
    if (func_80190250(3) != 0) {
        entity->pc++;
    }
}

void func_8019FCFC(EffectEntity *entity) {
    if (func_80190318(4) != 0) {
        entity->unk040.vz = 0x10;
        entity->pc++;
    }
}

void func_8019FD40(EffectEntity *entity) {
    entity->unk040.vz--;
    if (entity->unk040.vz <= 0) {
        func_8019B8CC(entity, func_8019C4EC, D_801CA558->unk124.model[3], 0x494, 3, 0);
        entity->pc++;
        entity->unk040.vz = 24;
    }
}

void func_8019FDB8(EffectEntity *entity) {
    entity->unk040.vz--;
    if (entity->unk040.vz <= 0) {
        func_8019B8CC(entity, func_8019C660, D_801CA558->unk124.model[4], 2000, 4, 0);
        entity->pc++;
    }
}

void func_8019FE2C(EffectEntity *entity) {
    if (func_80190250(5) != 0) {
        entity->unk040.vz = 0x2C;
        entity->pc++;
    }
}

void func_8019FE70(EffectEntity *entity) {
    entity->unk040.vz--;
    if (entity->unk040.vz < 25) {
        D_801A0A44->unk48 = 1;
        entity->pc++;
    }
}

void func_8019FEB8(EffectEntity *entity) {
    entity->unk040.vz--;
    if (entity->unk040.vz < 9) {
        effectSpawnTask(&D_801CEEEC, func_8019F494, 0x70, entity);
        entity->pc++;
    }
}

void func_8019FF28(EffectEntity *entity) {
    entity->unk040.vz--;
    if (entity->unk040.vz <= 0) {
        entity->pc++;
    }
}

void func_8019FF5C(EffectEntity *entity) {
    if (func_80190250(6) != 0) {
        stopVibration(D_801A0A44->unk52);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_8019FFBC(EffectEntity *entity) {
}

s32 func_8019FFC4(EffectEntity *entity) {
    EffectHandler handlers[19] = {
        func_8019F980, func_8019FA4C, func_8019FA90, func_8019FB00,
        func_8019FB74, func_8019FBC8, func_8019FBFC, func_8019FC40,
        func_8019FC84, func_8019FCB8, func_8019FCFC, func_8019FD40,
        func_8019FDB8, func_8019FE2C, func_8019FE70, func_8019FEB8,
        func_8019FF28, func_8019FF5C, func_8019FFBC
    };

    func_80190294(entity);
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

void func_801A00A0(EffectEntity *entity) {
}

void func_801A00A8(EffectEntity *entity) {
    switch (D_801A0A44->unk40) {
    case 2:
        func_8019B8CC(entity, func_8019C144, D_801CA558->unk124.model[1], 1100, 1, 0);
        effectSpawnTask(&D_801CEEEC, func_8019F218, 0x70, entity);
        break;
    case 4:
        func_8019B8CC(entity, func_8019C328, D_801CA558->unk124.model[2], 368, 2, 0);
        break;
    case 5:
        effectSpawnTask(&D_801CEEEC, func_8019F378, 0x70, entity);
        break;
    }
}

void func_801A0198(EffectEntity *entity) {
    func_8019EB2C(entity);
    func_8019CA20();
    effectSpawnTask(&D_801CA5CC, func_8019CE4C, 48, entity);
    effectSpawnTask(&D_801CA71C, func_8019FFC4, 72, entity);
    entity->pc++;
}

void func_801A0210(EffectEntity *entity) {
    s32 i;

    if (D_801A0A44->unk48 == 1) {
        for (i = 0; i < entity->animSet->anims[entity->unk02A].unk010; i++) {
            func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[i]);
        }
        entity->pc++;
    }
}

void func_801A02EC(EffectEntity *entity) {
    if (entity->wait == 0 || D_801A0A44->unk4C == 1) {
        entity->pc++;
    }
}

void func_801A032C(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A0354(EffectEntity *entity) {
}

static s32 func_801A035C(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A0198, func_801A0210, func_801A02EC,
                                  func_801A032C, func_801A0354 };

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

static void func_801A041C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A0430(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A0444(EffectEntity *entity) {
    if (entity->wait == 0) {
        g_effectEmitterBank = (EffectEmitter *)D_801CA3DC;
        D_801CA3DC += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801CA3DC;
        D_801CA3DC += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

static void func_801A04B8(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801CB1AC, func_801A035C, 0x58, entity);
    entity->pc++;
}

static void func_801A0510(EffectEntity *entity) {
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

static void func_801A0570(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A0584(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801A05AC(EffectEntity *entity) {
    func_800B2FF8(D_801A12B0, &entity->unk060[2]);
    entity->pc++;
}

static void func_801A05F0(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801A0618(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A0634(EffectEntity *entity) {
}

s32 func_801A063C(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801A041C, func_801A0430, func_801A0444, func_801A04B8, func_801A0510,
        func_801A0570, func_801A0584, func_801A05AC, func_801A05F0, func_801A0618,
        func_801A0634
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        D_801D8F20 = D_801CAF54;
        D_801CAF50 = (s32)D_801CAF5C;
    } else {
        D_801D8F20 = D_801CAF58;
        D_801CAF50 = (s32)D_801CAF60;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801CB1AC);
    entity->unk05E += func_800B2B68(&D_801CA71C);
    entity->unk05E += func_800B2B68(&D_801CA5CC);
    entity->unk05E += func_800B2B68(&D_801CF03C);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801D11DC);
    entity->unk05E += func_800B2B68(&D_801CEEEC);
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
