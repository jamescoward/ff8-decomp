/**
 * @file effect_055_64D0.c
 * @brief Aqua Breath
 */
#include "common.h"
#include "effect/effect_055_64D0.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_055.h"
#include "effect/lib/step.h"
#include "effect/lib/common.h"
#include "psxsdk/libetc.h"

s32 func_801A8570(EffectEntity *entity);

void func_801A6A10(EffectEntity *entity);

static void func_801A67F4(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

#define EFFECT_ENTITY_UNK05C_FLAG_1 0x1

void func_801A8C0C(EffectEntity *entity);

static void func_801A8BF0(EffectEntity *entity);

static void func_801A8BDC(EffectEntity *entity);

static void func_801A8BC8(EffectEntity *entity);

static void func_801A8BA0(EffectEntity *entity);

static void func_801A8B8C(EffectEntity *entity);

static void func_801A8B2C(EffectEntity *entity);

static void func_801A8AD4(EffectEntity *entity);

static void func_801A8AAC(EffectEntity *entity);

static void func_801A8A98(EffectEntity *entity);

static void func_801A8A84(EffectEntity *entity);

extern SVECTOR D_801D54E4;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ s32 unk30;
} func_801A64D0_scratch;

void MatrixNormal(MATRIX *m, MATRIX *n); // psxsdk/libgte.h has no prototype for it

static void func_801A6664(SVECTOR *arg0);

static s32 func_801A89C4(EffectEntity *entity);

void func_801A89BC(EffectEntity *entity);

static void func_801A8994(EffectEntity *entity);

static void func_801A8954(EffectEntity *entity);

void func_801A8878(EffectEntity *entity);

void func_801A8824(EffectEntity *entity);

void func_801A6C54(EffectEntity *entity);

static void func_801A6BF8(EffectEntity *entity);

void func_801A6BCC(EffectEntity *entity);

static void func_801A6B70(EffectEntity *entity);

static void func_801A6B24(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

void func_801A831C(EffectEntity *entity);

void func_801A80F0(EffectEntity *entity);

void func_801A8060(EffectEntity *entity);

void func_801A7D88(EffectEntity *entity);

void func_801A7BA0(EffectEntity *entity);

void func_801A7A6C(EffectEntity *entity);

void func_801A77A8(EffectEntity *entity);

void func_801A75D8(EffectEntity *entity);

void func_801A7558(EffectEntity *entity);

s32 func_801A64D0(BattleEffectSlot *arg0, s32 arg1, s32 arg2, MATRIX *arg3) {
    SVECTOR pos;
    EffectSkeleton *skeleton;
    EffectJoint *joint;
    func_801A64D0_scratch *scratch;

    if (!(arg0->flags & BATTLE_SLOT_FLAG_UNK02)) {

        pos.vx = arg0->pos.vx;
        pos.vy = arg0->pos.vy;
        pos.vz = arg0->pos.vz;
        return -1;
    }
    scratch = func_800B3698(sizeof(func_801A64D0_scratch));
    skeleton = arg0->unk060.mesh->skeleton;
    joint = skeleton->joints;
    if (arg1 >= EFFECT_SKELETON_UNK_F0) {
        arg1 = skeleton->unk004[arg1 - EFFECT_SKELETON_UNK_F0];
        if (arg1 & EFFECT_SKELETON_FLAG_80) {
            arg2 = ONE;
            arg1 &= ~EFFECT_SKELETON_FLAG_80;
        }
    }
    joint += arg1;
    if (joint->unk000 >= 0) {
        D_801D54E4.vz = (joint->unk002 * arg2) >> 12;
    } else {
        D_801D54E4.vz = 0;
    }
    CompMatrix(&arg0->mtx, &joint->mtx, &scratch->unk0);
    SetRotMatrix(&scratch->unk0);
    SetTransMatrix(&scratch->unk0);
    RotTrans(&D_801D54E4, &scratch->unk20, &scratch->unk30);
    pos.vx = scratch->unk20.vx;
    pos.vy = scratch->unk20.vy;
    pos.vz = scratch->unk20.vz;
    MatrixNormal(&scratch->unk0, arg3);
    arg3->t[0] = pos.vx;
    arg3->t[1] = pos.vy;
    arg3->t[2] = pos.vz;
    func_800B36B8(sizeof(func_801A64D0_scratch));
    return 0;
}

static void func_801A6664(SVECTOR *arg0) {
    MATRIX unused;
    DVECTOR sxy;
    u32 *ot = D_800FA5E8->ot;
    LINE_F2 *line;

    gte_SetTransMatrix(&D_800F02C8);
    gte_SetRotMatrix(&D_800F02C8);
    gte_ldv0(arg0);
    gte_rtps();
    gte_stsxy(&sxy);
    line = (LINE_F2 *)D_800FA5F0;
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
    D_800FA5F0 = (s32)line;
}

static void func_801A67F4(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801A6664(&pos);
}

void func_801A682C(BattleEffectSlot *arg0) {
    s32 buttons = GetPressedButtons(0, 0);

    if (buttons & PADLup) {
        if (++D_801D54EC >= 63) {
            D_801D54EC = 62;
        }
    }
    if (buttons & PADLdown) {
        if (--D_801D54EC < 0) {
            D_801D54EC = 0;
        }
    }
    if (buttons & PADLright) {
        D_801D54EE += 0x100;
        if (D_801D54EE > ONE) {
            D_801D54EE = ONE;
        }
    }
    if (buttons & PADLleft) {
        D_801D54EE -= 0x100;
        if (D_801D54EE < 0) {
            D_801D54EE = 0;
        }
    }
    func_801A67F4(arg0, D_801D54EC, D_801D54EE);
}

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A6940);

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A6A10);

static void func_801A6B24(EffectEntity *entity) {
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

static void func_801A6B70(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx += 0x200;
    if (entity->pos.vx >= 0x600) {
        entity->pos.vx = 0x600;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

void func_801A6BCC(EffectEntity *entity) {
    if (entity->unk024 >= 41) {
        entity->pc++;
    }
}

static void func_801A6BF8(EffectEntity *entity) {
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

void func_801A6C54(EffectEntity *entity) {
}

static s32 func_801A6C5C(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A6B24, func_801A6B70, func_801A6BCC,
                                  func_801A6BF8, func_801A6C54 };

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

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A6D0C);

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A6EB4);

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A6FDC);

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A7070);

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A70D0);

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A712C);

void func_801A7174(void) {
}

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A717C);

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A7278);

static void func_801A72D8(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A7320(void) {
}

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A7328);

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A7558);

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A75D8);

void func_801A77A8(EffectEntity *entity) {
}

static s32 func_801A77B0(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A7558, func_801A75D8, func_801A77A8 };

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

static void func_801A7850(EffectEntity *entity) {
    entity->unk04C = &D_801A9554;
    entity->unk056 = -0x40;
    entity->unk052 = 15;
    entity->pc++;
}

static void func_801A787C(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A78C4(void) {
}

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A78CC);

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A7A6C);

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A7BA0);

void func_801A7D88(EffectEntity *entity) {
}

static s32 func_801A7D90(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A7A6C, func_801A7BA0, func_801A7D88 };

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

static void func_801A7E30(EffectEntity *entity) {
    entity->unk04C = &D_801A9294;
    entity->unk056 = -0x10;
    entity->unk052 = 12;
    entity->pc++;
}

static void func_801A7E5C(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A7EA4(void) {
}

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A7EAC);

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A8060);

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A80F0);

void func_801A831C(EffectEntity *entity) {
}

static s32 func_801A8324(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A8060, func_801A80F0, func_801A831C };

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

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A83C4);

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A8418);

void func_801A8478(EffectEntity *entity) {
    if (func_801A02F0(1) != 0) {
        func_800C4764(D_801A8F0C, 0, 128);
        entity->pc++;
    }
}

void func_801A84CC(EffectEntity *entity) {
    if (D_801A8F08->unk46 >= 51) {
        D_801A8F08->unk48 = 1;
        entity->pc++;
    }
}

void func_801A8508(EffectEntity *entity) {
    if (func_801A0228(2) != 0) {
        entity->pc++;
    }
}

static void func_801A854C(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A8568(void) {
}

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A8570);

void func_801A863C(EffectEntity *entity) {
}

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A8644);

void func_801A8824(EffectEntity *entity) {
    func_801A6A10(entity);
    effectSpawnTask(&D_801D5670, func_801A8570, 0x48, entity);
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A8878);

static void func_801A8954(EffectEntity *entity) {
    if (entity->wait == 0 || D_801A8F08->unk4C == 1) {
        entity->pc++;
    }
}

static void func_801A8994(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A89BC(EffectEntity *entity) {
}

static s32 func_801A89C4(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A8824, func_801A8878, func_801A8954,
                                  func_801A8994, func_801A89BC };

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

static void func_801A8A84(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A8A98(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A8AAC(EffectEntity *entity) {
    if (entity->wait == 0) {
        entity->pc++;
    }
}

static void func_801A8AD4(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D5B70, func_801A89C4, 0x58, entity);
    entity->pc++;
}

static void func_801A8B2C(EffectEntity *entity) {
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

static void func_801A8B8C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A8BA0(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801A8BC8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A8BDC(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A8BF0(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A8C0C(EffectEntity *entity) {
}

s32 func_801A8C14(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801A8A84, func_801A8A98, func_801A8AAC, func_801A8AD4, func_801A8B2C,
        func_801A8B8C, func_801A8BA0, func_801A8BC8, func_801A8BDC, func_801A8BF0,
        func_801A8C0C
    };
    MATRIX *view = (MATRIX *)getScratchAddr(0xB8);

    *view = D_800F02C8;
    D_801D551C = view;
    D_801D5518 = view;
    if (entity->unk05C & EFFECT_ENTITY_UNK05C_FLAG_1) {
        g_effectPrimCursor = D_801D5918;
        D_801D5914 = D_801D5920;
    } else {
        g_effectPrimCursor = D_801D591C;
        D_801D5914 = D_801D5924;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    entity->unk05E = 0;
    entity->unk05E += func_800B2B68(&D_801D5B70);
    entity->unk05E += func_800B2B68(&D_801D5670);
    entity->unk05E += func_800B2B68(&D_801DA7F0);
    entity->unk05E += func_800B2B68(&D_801DA980);
    entity->unk05E += func_800B2B68(&D_801D5900);
    entity->unk05C++;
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
