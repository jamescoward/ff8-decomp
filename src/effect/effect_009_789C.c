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
#include "battle/bc_object10.h"
#include "character.h"
#include "effect/lib/particle.h"
#include "effect/lib/tables.h"
#include "battle/bc_object11.h"
#include "peripherals/gamepad.h"

#define EFFECT_FRAME_ODD 0x1

#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))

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
    /** 0x94 */ s32 unk94[212];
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

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A7BD4);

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

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A7D5C);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A7E08);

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

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A804C);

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

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A815C);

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

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A828C);

static void func_801A82F4(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A833C(void) {
}

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A8344);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A848C);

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

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A85EC);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A868C);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A8FE4);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A9240);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A92DC);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A93F4);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A9464);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A9534);

void func_801A95A4(EffectEntity *entity) {
    if (func_801A0260(4) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A95F0(void) {
}

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A95F8);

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

void func_801A9954(void) {
}

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A995C);

void func_801A9A38(EffectEntity *entity) {
}

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A9A40);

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
