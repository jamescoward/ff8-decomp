/**
 * @file effect_009_789C.c
 * @brief Doom Activation
 */
#include "common.h"
#include "effect/effect_009_789C.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_009.h"
#include "effect/lib/step.h"
#include "effect/lib/pose.h"
#include "effect/lib/common.h"
#include "effect/effect_009_6944.h"
#include "effect/effect_009_1D7C.h"
#include "psxsdk/inline_c.h"
#include "battle.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/rotz.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"
#include "psxsdk/libgte.h"
#include "effect/lib/func_801A29E8.h"
#include "effect/lib/func_801A520C.h"
#include "effect/lib/tint.h"
#include "battle/bc_object5.h"
#include "battle/bc_object12b.h"
#include "peripherals/vibration.h"
#include "psxsdk/libc.h"
#include "psxsdk/libetc.h"
#include "character.h"
#include "effect/lib/particle.h"
#include "effect/lib/tables.h"
#include "battle/bc_object11.h"
#include "peripherals/gamepad.h"

#define EFFECT_FRAME_ODD 0x1

#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ u32 unk8;
} D_801D7024_Entry;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ MATRIX unk20;
    /** 0x40 */ D_801D7024_Entry *unk40;
    /** 0x44 */ EffectRenderPart *unk44;
    /** 0x48 */ BattleEffectSlot *unk48;
    /** 0x4C */ void **unk4C;
    /** 0x50 */ void **unk50;
    /** 0x54 */ s16 unk54;
    /** 0x56 */ s16 unk56;
    /** 0x58 */ s16 unk58;
    /** 0x5A */ s16 unk5A;
} D_801DCDE4_Struct;

typedef struct {
    /** 0x00 */ u8 pad0[0x28];
    /** 0x28 */ SVECTOR unk28;
    /** 0x30 */ u8 pad30[0x38 - 0x30];
    /** 0x38 */ s32 unk38[4];
    /** 0x48 */ u32 unk48;
    /** 0x4C */ SVECTOR unk4C[4];
    /** 0x6C */ s32 unk6C;
    /** 0x70 */ u32 unk70;
    /** 0x74 */ u32 unk74;
    /** 0x78 */ s16 unk78;
    /** 0x7A */ s16 unk7A;
    /** 0x7C */ s16 unk7C;
    /** 0x7E */ s16 unk7E;
    /** 0x80 */ u8 unk80;
    /** 0x81 */ u8 unk81;
} func_801A868C_work; /* 0x84 */

#define FUNC_801A868C_MASK_FFF 0xFFF

typedef struct {
    /** 0x0 */ u16 unk0[3];
    /** 0x6 */ u16 unk6;
    /** 0x8 */ s32 unk8;
    /** 0xC */ s32 unkC;
} func_801A868C_triangle; /* 0x10 */

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
} func_801A868C_quad; /* 0x14 */

// The 0x7C-byte task keeps a word at 0x74, where EffectEntity has an s16.
typedef struct {
    /** 0x00 */ u8 pad00[0x74];
    /** 0x74 */ s32 unk74;
    /** 0x78 */ u8 pad78[0x7C - 0x78];
} func_801A9240_arg0;

// The 0x40-byte task of func_801A23E4 keeps a pointer at 0x34, inside a vector of EffectEntity.
typedef struct {
    /** 0x00 */ u8 pad00[0x34];
    /** 0x34 */ EffectTintStep *unk34;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ u8 pad3A[0x40 - 0x3A];
} func_801A9A40_task;

extern BattleSpriteAnim D_801AA350;

extern u8 D_801D38E8[];

extern EffectTintStep D_801D38F4[];

extern SVECTOR D_801D3D04;

extern EffectRenderPart D_801D6FF4;

extern D_801D7024_Entry D_801D7024[];

extern D_801DCDE4_Struct D_801DCDE4;

extern EffectPoseModel D_801DCE40;

extern EffectPoseModel D_801DF738;

static void func_801A9954(EffectEntity *entity);

extern u8 *D_801D3910;

extern MATRIX *D_801D390C;

void func_801A9F14(EffectEntity *entity);

static void func_801A9EF8(EffectEntity *entity);

static void func_801A9ED0(EffectEntity *entity);

static void func_801A9E8C(EffectEntity *entity);

static void func_801A9E64(EffectEntity *entity);

static void func_801A9E50(EffectEntity *entity);

static void func_801A9DF0(EffectEntity *entity);

static void func_801A9D98(EffectEntity *entity);

static void func_801A9D70(EffectEntity *entity);

static void func_801A9D5C(EffectEntity *entity);

static void func_801A9D48(EffectEntity *entity);

s32 func_801A995C(EffectEntity *entity);

void func_801A7F24(EffectEntity *entity);

/**
 * The 0x3E4-byte task that func_801A789C spawns keeps a model pointer, a word and an s16 at 0x74, 0x78 and 0x82, where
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
    /** 0x94 */ s32 unk94[210];
    /** 0x3DC */ SVECTOR unk3DC;
} func_801A789C_task;

s32 func_801A7914(func_801A745C_arg0 *arg0);

static s32 func_801A9C88(EffectEntity *entity);

void func_801A854C(EffectEntity *entity);

void func_801A848C(EffectEntity *entity);

void func_801A9C80(EffectEntity *entity);

void func_801A9C58(EffectEntity *entity);

void func_801A9C18(EffectEntity *entity);

void func_801A9B98(EffectEntity *entity);

void func_801A9B44(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100
#define EFFECT_TINT_MAX 0x800

void func_801A81E4(EffectEntity *entity);

void func_801A8188(EffectEntity *entity);

void func_801A815C(EffectEntity *entity);

void func_801A80B4(EffectEntity *entity);

void func_801A804C(EffectEntity *entity);

static void func_801A8000(EffectEntity *entity);

void func_801A7E7C(EffectEntity *entity);

void func_801A7E08(EffectEntity *entity);

void func_801A7D5C(EffectEntity *entity);

void func_801A7CB4(EffectEntity *entity);

void func_801A7C6C(EffectEntity *entity);

void func_801A7BD4(EffectEntity *entity);

void func_801A789C(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2,
                   s16 arg3, s16 arg4, s16 arg5) {
    func_801A789C_task *task;

    task = effectSpawnTask(&D_801D6FC4, arg1, sizeof(func_801A789C_task), arg0);
    task->unk74 = arg2;
    task->unk78 = arg3;
    task->unk80 = arg4;
    task->unk82 = arg5;
}

s32 func_801A7914(func_801A745C_arg0 *arg0) {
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
    req.unk48 = D_801D3F74;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    return effectPoseWalk(arg0->unk94, func_801A6AD8, (EffectDrawRequest *)&req);
}

void func_801A7A44(func_801A745C_arg0 *arg0) {
    func_801A66E0_arg2 req;

    req.unk0 = arg0->unk30;
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801D3F74;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    effectPoseWalk(arg0->unk94, func_801A6AD8, (EffectDrawRequest *)&req);
}

void func_801A7B70(EffectEntity *entity) {
    func_801A789C_task *task = (func_801A789C_task *)entity;
    func_801A6AD8_arg2 req;

    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = entity->pos.vx;
    req.unk0.t[1] = entity->pos.vy;
    req.unk0.t[2] = entity->pos.vz;
    req.unk48 = D_801D3F74;
    effectPoseWalk(task->unk94, func_801A6AD8, (EffectDrawRequest *)&req);
}

void func_801A7BD4(EffectEntity *entity) {
    func_801A745C_arg0 *arg0 = (func_801A745C_arg0 *)entity;

    effectPoseInit(arg0->unk74, arg0->unk94, arg0->unk78);
    func_800B3960(&D_800EF2D0[entity->unk02D], 241, 0, &entity->pos);
    arg0->unk50.vx = arg0->unk50.vy = arg0->unk50.vz = ONE;
    arg0->unk88 = -0x200;
    func_801A7914(arg0);
    entity->pc++;
}

void func_801A7C6C(EffectEntity *entity) {
    if (func_801A7914((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A7CB4(EffectEntity *entity) {
}

static s32 func_801A7CBC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A7BD4, func_801A7C6C, func_801A7CB4 };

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

void func_801A7D5C(EffectEntity *entity) {
    func_801A745C_arg0 *arg0 = (func_801A745C_arg0 *)entity;

    effectPoseInit(arg0->unk74, arg0->unk94, arg0->unk78);
    entity->pos = D_801D3D04;
    entity->pos = ((func_801A789C_task *)entity)->unk3DC;
    arg0->unk50.vx = arg0->unk50.vy = arg0->unk50.vz = ONE;
    arg0->unk88 = -0x200;
    func_801A7914(arg0);
    entity->pc++;
}

void func_801A7E08(EffectEntity *entity) {
    entity->pos = D_801D3D04;
    if (func_801A7914((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A7E7C(EffectEntity *entity) {
}

static s32 func_801A7E84(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A7D5C, func_801A7E08, func_801A7E7C };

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

void func_801A7F24(EffectEntity *entity) {
    SVECTOR delta;

    effectZeroWords(D_801AA238, sizeof(D_801AA238_Struct));
    D_801AA238->unk8 = D_800EF2D0[entity->unk02D].pos;
    D_801AA238->unk0.vx = 0;
    D_801AA238->unk0.vy = 0;
    D_801AA238->unk0.vz = 0;
    delta.vx = D_801AA238->unk8.vx - D_801AA238->unk0.vx;
    delta.vz = D_801AA238->unk8.vz - D_801AA238->unk0.vz;
    D_801AA238->unk4A = (ratan2(delta.vx, delta.vz) + 0x800) & 0xFFF;
}

static void func_801A8000(EffectEntity *entity) {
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

void func_801A804C(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx += 0x180;
    if (entity->pos.vx >= EFFECT_TINT_MAX) {
        entity->pos.vx = EFFECT_TINT_MAX;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

void func_801A80B4(EffectEntity *entity) {
}

static s32 func_801A80BC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A8000, func_801A804C, func_801A80B4 };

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

void func_801A815C(EffectEntity *entity) {
    if (entity->unk024 >= 25) {
        entity->pos.vx = EFFECT_TINT_MAX;
        entity->pc++;
    }
}

void func_801A8188(EffectEntity *entity) {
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

void func_801A81E4(EffectEntity *entity) {
}

static s32 func_801A81EC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A815C, func_801A8188, func_801A81E4 };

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

static void func_801A828C(EffectEntity *entity) {
    entity->unk04C = &D_801AA350;
    entity->unk052 = 10;
    entity->unk040.vx = rand() & 0xFFF;
    entity->unk040.vy = rand() & 0xFFF;
    entity->unk040.vz = rand() & 0xFFF;
    entity->pc++;
}

static void func_801A82F4(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

static void func_801A833C(EffectEntity *entity) {
}

static s32 func_801A8344(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A828C, func_801A82F4, func_801A833C };
    MATRIX m;
    SVECTOR offset;
    SVECTOR pos;

    handlers[entity->pc](entity);
    entity->unk040.vy += 0x100;
    effectMatrixIdentity(&m);
    effectMatrixRotZ(&m, entity->unk040.vz);
    effectMatrixRotX(&m, entity->unk040.vx);
    effectMatrixRotY(&m, entity->unk040.vy);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = 192;
    ApplyMatrixSV(&m, &offset, &pos);
    entity->pos.vx = D_801D3D04.vx + pos.vx;
    entity->pos.vy = D_801D3D04.vy + pos.vy;
    entity->pos.vz = D_801D3D04.vz + pos.vz;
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

void func_801A848C(EffectEntity *entity) {
    s32 count = D_801D38E8[entity->unk024];
    s32 i;

    if (func_801A0328(4) != 0 || count == 0xFF) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        return;
    }
    for (i = 0; i < count; i++) {
        effectSpawnTask(&D_801D62B4, func_801A8344, 0x5C, entity);
    }
}

void func_801A854C(EffectEntity *entity) {
}

static s32 func_801A8554(EffectEntity *entity) {
    EffectHandler handlers[2] = { func_801A848C, func_801A854C };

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

static void func_801A85EC(D_801DCDE4_Struct *arg0, D_801D7024_Entry *arg1, EffectRenderPart *arg2, BattleEffectSlot *arg3) {
    effectZeroWords(arg0, sizeof(D_801DCDE4_Struct));
    arg0->unk4C = (void **)&g_effectPrimCursor;
    arg0->unk50 = (void **)&g_effectPrimCursor;
    arg0->unk40 = arg1;
    arg0->unk44 = arg2;
    arg0->unk48 = arg3;
    arg2->unk018 = 320;
    arg2->r = 128;
    arg2->g = 128;
    arg2->b = 128;
    arg2->unk004 = arg1;
    arg2->unk014 = 0;
    arg2->unk016 = 0;
    arg2->unk01A = 0;
    arg2->unk020 = -1;
    arg2->unk024 = 0;
}

static void func_801A868C(EffectMesh *arg0, u32 *arg1, s32 arg2, D_801DCDE4_Struct *arg3) {
    EffectJoint *joints;
    u32 *part;
    s32 parts;
    BattleEffectSlot *slot;
    D_801D7024_Entry *verts;
    D_801D7024_Entry *vertex;
    func_801A868C_work *work;
    func_801A868C_triangle *triangle;
    func_801A868C_quad *quad;
    s32 head;
    POLY_GT4 *poly;
    MATRIX *mtx;
    s16 *stream;
    s32 groups;
    s32 count;
    s32 triangles;
    s32 quads;
    s32 i;
    s32 j;
    s32 k;

    part = arg0->parts;
    head = (s32)*arg3->unk4C;
    joints = arg0->skeleton->joints;
    verts = arg3->unk44->unk004;
    parts = *part;
    slot = arg3->unk48;
    work = func_800B3698(sizeof(func_801A868C_work));
    work->unk48 = slot->unk07C;
    work->unk81 = 0x3E;
    work->unk80 = 0x36;
    work->unk7C = arg3->unk58;
    work->unk7E = arg3->unk5A - arg3->unk58;
    work->unk7A = arg3->unk56;
    part++;
    work->unk74 = (work->unk7A << 16) + (work->unk7A << 8) + work->unk7A;
    if (work->unk7E <= 0) {
        work->unk7E = 1;
    }
    gte_SetRotMatrix(&arg3->unk20);
    gte_SetTransMatrix(&arg3->unk20);
    for (i = 0; i < parts; i++) {
        vertex = verts;
        stream = (s16 *)((u8 *)arg0->parts + *part++);
        if ((work->unk48 >> i) & 1) {
            groups = *stream++;
            for (j = 0; j < groups; j++) {
                mtx = &joints[*stream++].mtx;
                gte_SetLightMatrix(mtx);
                gte_ldbkdir(mtx->t[0], mtx->t[1], mtx->t[2]);
                count = *stream++;
                for (k = 0; k < count; k++) {
                    work->unk28.vx = *stream++;
                    work->unk28.vy = *stream++;
                    work->unk28.vz = *stream++;
                    gte_ldv0(&work->unk28);
                    gte_mvmva(1, 1, 0, 1, 0);
                    gte_stsv(&work->unk28);
                    if (work->unk28.vy > work->unk7C) {
                        work->unk78 = (work->unk28.vy - work->unk7C) * work->unk7A / work->unk7E;
                        if (work->unk78 > work->unk7A) {
                            work->unk78 = work->unk7A;
                        } else if (work->unk78 < 0) {
                            work->unk78 = 0;
                        }
                        work->unk78 = work->unk7A - work->unk78;
                        vertex->unk8 = (work->unk78 << 16) + (work->unk78 << 8) + work->unk78;
                    } else {
                        vertex->unk8 = work->unk74;
                    }
                    vertex->unk0 = work->unk28;
                    vertex++;
                }
            }
            stream = (s16 *)(((intrptr_t)stream + 3) & ~3); // round the address up to a word
            triangles = *stream++;
            vertex = verts;
            quads = *stream++;
            stream += 4;
            triangle = (func_801A868C_triangle *)stream;
            poly = (POLY_GT4 *)head;
            for (j = 0; j < triangles; triangle++, j++) {
                work->unk38[0] = triangle->unk0[0] & FUNC_801A868C_MASK_FFF;
                work->unk38[1] = triangle->unk0[1] & FUNC_801A868C_MASK_FFF;
                work->unk38[2] = triangle->unk0[2] & FUNC_801A868C_MASK_FFF;
                work->unk4C[0] = vertex[work->unk38[0]].unk0;
                work->unk4C[1] = vertex[work->unk38[1]].unk0;
                work->unk4C[2] = vertex[work->unk38[2]].unk0;
                gte_ldv3c(work->unk4C);
                gte_rtpt();
                gte_nclip();
                gte_stopz(&work->unk6C);
                if (work->unk6C <= 0) {
                    continue;
                }
                gte_avsz3();
                gte_stotz((s32 *)&work->unk70);
                work->unk70 >>= 2;
                gte_stsxy3_gt3(poly);
                poly->tag = 9 << 24;
                *(s32 *)&poly->u0 = triangle->unk8;
                *(s32 *)&poly->u1 = triangle->unkC;
                *(u16 *)&poly->u2 = triangle->unk6;
                *(s32 *)&poly->r0 = vertex[work->unk38[0]].unk8;
                *(s32 *)&poly->r1 = vertex[work->unk38[1]].unk8;
                *(s32 *)&poly->r2 = vertex[work->unk38[2]].unk8;
                poly->code = work->unk80;
                addPrim(&arg1[work->unk70], poly);
                poly = (POLY_GT4 *)((POLY_GT3 *)poly + 1);
            }
            quad = (func_801A868C_quad *)triangle;
            for (j = 0; j < quads; quad++, j++) {
                work->unk38[0] = quad->unk0[0] & FUNC_801A868C_MASK_FFF;
                work->unk38[1] = quad->unk0[1] & FUNC_801A868C_MASK_FFF;
                work->unk38[2] = quad->unk0[2] & FUNC_801A868C_MASK_FFF;
                work->unk4C[0] = vertex[work->unk38[0]].unk0;
                work->unk4C[1] = vertex[work->unk38[1]].unk0;
                work->unk4C[2] = vertex[work->unk38[2]].unk0;
                work->unk4C[3] = vertex[work->unk38[3]].unk0;
                gte_ldv3c(work->unk4C);
                gte_rtpt();
                gte_nclip();
                gte_stopz(&work->unk6C);
                if (work->unk6C <= 0) {
                    continue;
                }
                gte_stsxy3_gt3(poly);
                work->unk38[3] = quad->unk0[3] & FUNC_801A868C_MASK_FFF;
                gte_ldv0(&vertex[work->unk38[3]].unk0);
                gte_rtps();
                gte_stsxy(&poly->x3);
                gte_avsz4();
                gte_stotz((s32 *)&work->unk70);
                work->unk70 >>= 2;
                poly->tag = 12 << 24;
                *(s32 *)&poly->u0 = quad->unk8;
                *(s32 *)&poly->u1 = quad->unkC;
                *(u16 *)&poly->u2 = quad->unk10;
                *(u16 *)&poly->u3 = quad->unk12;
                *(s32 *)&poly->r0 = vertex[work->unk38[0]].unk8;
                *(s32 *)&poly->r1 = vertex[work->unk38[1]].unk8;
                *(s32 *)&poly->r2 = vertex[work->unk38[2]].unk8;
                *(s32 *)&poly->r3 = vertex[work->unk38[3]].unk8;
                poly->code = work->unk81;
                addPrim(&arg1[work->unk70], poly);
                poly++;
            }
            head = (s32)poly;
        }
    }
    *arg3->unk4C = (void *)head;
    func_800B36B8(sizeof(func_801A868C_work));
}

static void func_801A8FE4(D_801DCDE4_Struct *arg0) {
    BattleEffectSlot *slot = arg0->unk48;
    struct EffectAttachment *attachment = &slot->unk060;
    struct EffectAttachment *other;

    arg0->unk0 = slot->mtx;
    arg0->unk0.t[1] += arg0->unk54;
    func_800BC420(attachment);
    gte_MulMatrix0(&D_800F02C8, &arg0->unk0, &arg0->unk20);
    gte_SetTransMatrix(&D_800F02C8);
    gte_ldlv0(arg0->unk0.t);
    gte_rt();
    gte_stlvnl(arg0->unk20.t);
    *arg0->unk4C = (void *)func_800BC060(slot, &D_800FA5E8->ot[4095], 16, (s32)*arg0->unk4C);
    func_801A868C(slot->unk060.mesh, D_800FA5E8->ot, 4, arg0);
    other = slot->unk078;
    if (other != NULL) {
        func_801A868C(other->mesh, D_800FA5E8->ot, 4, arg0);
    }
    func_800BC420(attachment);
}

static void func_801A9240(EffectEntity *entity) {
    func_801A9240_arg0 *arg0 = (func_801A9240_arg0 *)entity;
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];

    arg0->unk74 = slot->flags;
    slot->flags |= BATTLE_SLOT_FLAG_UNK08;
    func_800B3960(&D_800EF2D0[entity->unk02D], 241, 0, &D_801D3D04);
    entity->pc++;
}

static void func_801A92DC(EffectEntity *entity) {
    D_801DCDE4_Struct *state = &D_801DCDE4;
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];

    func_801A85EC(state, D_801D7024, &D_801D6FF4, slot);
    entity->flags |= EFFECT_FLAG_UNK08;
    state->unk5A = slot->unk03C - slot->pos.vy;
    state->unk58 = ((s16)slot->unk036 + slot->unk03C) / 2;
    state->unk56 = 64;
    entity->unk06E = -40;
    func_801A789C(entity, func_801A7E84, &D_801DF738, 0x80, 0, 0);
    effectSpawnTask(&D_801D62B4, func_801A8554, 0x5C, entity);
    entity->unk078 = 16;
    entity->pc++;
}

static void func_801A93F4(EffectEntity *entity) {
    D_801DCDE4.unk54 += entity->unk06E;
    D_801D3D04.vy += entity->unk06E;
    if (--entity->unk078 <= 0) {
        entity->pc++;
    }
}

static void func_801A9464(EffectEntity *entity) {
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];

    D_801DCDE4.unk54 += entity->unk06E;
    D_801D3D04.vy += entity->unk06E;
    D_801DCDE4.unk56 -= 16;
    if (D_801DCDE4.unk56 <= 0) {
        D_801DCDE4.unk56 = 0;
        entity->flags &= ~EFFECT_FLAG_UNK08;
        entity->unk078 = 10;
        slot->flags &= ~BATTLE_SLOT_FLAG_UNK08;
        slot->flags |= ((func_801A9240_arg0 *)entity)->unk74 & BATTLE_SLOT_FLAG_UNK08;
        D_801AA238->unk48 = 1;
        entity->pc++;
    }
}

static void func_801A9534(EffectEntity *entity) {
    D_801DCDE4.unk54 += entity->unk06E;
    D_801D3D04.vy += entity->unk06E;
    if (--entity->unk078 <= 0) {
        entity->pc++;
    }
}

void func_801A95A4(EffectEntity *entity) {
    if (func_801A0260(4) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

static void func_801A95F0(EffectEntity *entity) {
}

static s32 func_801A95F8(EffectEntity *entity) {
    EffectHandler handlers[7] = { func_801A9240, func_801A92DC, func_801A93F4, func_801A9464,
                                  func_801A9534, func_801A95A4, func_801A95F0 };

    handlers[entity->pc](entity);
    if (entity->flags & EFFECT_FLAG_UNK08) {
        func_801A8FE4(&D_801DCDE4);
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

void func_801A96DC(EffectEntity *entity) {
    if (func_801A0260(1) != 0) {
        entity->pc++;
    }
}

static void func_801A9720(EffectEntity *entity) {
    if (D_801AA238->unk46 >= 5) {
        entity->pc++;
    }
}

void func_801A9758(EffectEntity *entity) {
    if (func_801A0260(2) != 0) {
        entity->pc++;
    }
}

void func_801A979C(EffectEntity *entity) {
    if (func_801A0328(2) != 0) {
        func_800C4764(D_801AA23C, 0, 128);
        entity->pc++;
    }
}

static void func_801A97F0(EffectEntity *entity) {
    if (D_801AA238->unk46 >= 32) {
        entity->pc++;
    }
}

void func_801A9828(EffectEntity *entity) {
    if (func_801A0260(3) != 0) {
        entity->pc++;
    }
}

void func_801A986C(EffectEntity *entity) {
    if (func_801A0328(3) != 0) {
        entity->pc++;
    }
}

void func_801A98B0(EffectEntity *entity) {
    if (func_801A0328(4) != 0) {
        entity->pc++;
    }
}

void func_801A98F4(EffectEntity *entity) {
    if (func_801A0260(5) != 0) {
        entity->pc++;
    }
}

static void func_801A9938(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

static void func_801A9954(EffectEntity *entity) {
}

s32 func_801A995C(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801A96DC, func_801A9720, func_801A9758, func_801A979C, func_801A97F0, func_801A9828,
        func_801A986C, func_801A98B0, func_801A98F4, func_801A9938, func_801A9954
    };

    func_801A02A4(entity);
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

void func_801A9A38(EffectEntity *entity) {
}

void func_801A9A40(EffectEntity *entity) {
    func_801A9A40_task *task;

    switch (D_801AA238->unk40) {
    case 1:
        effectSpawnTask(&D_801D50A4, func_801A80BC, 0x7C, entity);
        break;
    case 2:
        func_801A789C(entity, func_801A7CBC, &D_801DCE40, 0x348, 0, 0);
        task = effectSpawnTask(&D_801D3CF4, func_801A23E4, 0x40, entity);
        task->unk34 = D_801D38F4;
        task->unk38 = 17;
        break;
    case 3:
        effectSpawnTask(&D_801D50A4, func_801A95F8, 0x7C, entity);
        break;
    case 4:
        effectSpawnTask(&D_801D50A4, func_801A81EC, 0x7C, entity);
        break;
    }
}

void func_801A9B44(EffectEntity *entity) {
    func_801A7F24(entity);
    effectSpawnTask(&D_801D3A64, func_801A995C, 0x48, entity);
    entity->pc++;
}

void func_801A9B98(EffectEntity *entity) {
    if (D_801AA238->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

void func_801A9C18(EffectEntity *entity) {
    if (entity->wait == 0 || D_801AA238->unk4C == 1) {
        entity->pc++;
    }
}

void func_801A9C58(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A9C80(EffectEntity *entity) {
}

static s32 func_801A9C88(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A9B44, func_801A9B98, func_801A9C18,
                                  func_801A9C58, func_801A9C80 };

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

static void func_801A9D48(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A9D5C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A9D70(EffectEntity *entity) {
    if (entity->wait == 0) {
        entity->pc++;
    }
}

static void func_801A9D98(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D3F64, func_801A9C88, 0x58, entity);
    entity->pc++;
}

static void func_801A9DF0(EffectEntity *entity) {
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

static void func_801A9E50(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A9E64(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801A9E8C(EffectEntity *entity) {
    func_800B2FF8(D_801AA6C0, &entity->unk060[2]);
    entity->pc++;
}

static void func_801A9ED0(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801A9EF8(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A9F14(EffectEntity *entity) {
}

s32 func_801A9F1C(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801A9D48, func_801A9D5C, func_801A9D70, func_801A9D98, func_801A9DF0,
        func_801A9E50, func_801A9E64, func_801A9E8C, func_801A9ED0, func_801A9EF8,
        func_801A9F14
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    D_801D3910 = (u8 *)view;
    D_801D390C = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801D3D14;
        D_801D3D10 = (s32)D_801D3D1C;
    } else {
        g_effectPrimCursor = D_801D3D18;
        D_801D3D10 = (s32)D_801D3D20;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    entity->unk05E = 0;
    entity->unk05E += func_800B2B68(&D_801D3F64);
    entity->unk05E += func_800B2B68(&D_801D3A64);
    entity->unk05E += func_800B2B68(&D_801D6404);
    entity->unk05E += func_800B2B68(&D_801D50A4);
    entity->unk05E += func_800B2B68(&D_801D62B4);
    entity->unk05E += func_800B2B68(&D_801D6FC4);
    entity->unk05E += func_800B2B68(&D_801D3CF4);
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
