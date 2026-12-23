/**
 * @file effect_055_64D0.c
 * @brief Aqua Breath
 */
#include "common.h"
#include "effect/effect_055_64D0.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_055.h"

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

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A64D0);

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

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A682C);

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

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A6BCC);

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

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A72D8);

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

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A7850);

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A787C);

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

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A7E30);

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A7E5C);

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

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A8478);

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A84CC);

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A8508);

static void func_801A854C(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A8568(void) {
}

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A8570);

void func_801A863C(void) {
}

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A8644);

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A8824);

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

void func_801A8C0C(void) {
}

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A8C14);
