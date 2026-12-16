/**
 * @file effect_055_64D0.c
 * @brief Aqua Breath
 */
#include "common.h"
#include "effect/effect_055_64D0.h"
#include "effect.h"

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A64D0);

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A6664);

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A67F4);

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

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A6BF8);

void func_801A6C54(void) {
}

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A6C5C);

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

void func_801A77A8(void) {
}

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A77B0);

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A7850);

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A787C);

void func_801A78C4(void) {
}

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A78CC);

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A7A6C);

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A7BA0);

void func_801A7D88(void) {
}

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A7D90);

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A7E30);

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A7E5C);

void func_801A7EA4(void) {
}

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A7EAC);

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A8060);

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A80F0);

void func_801A831C(void) {
}

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A8324);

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

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A8954);

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A8994);

void func_801A89BC(void) {
}

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A89C4);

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

INCLUDE_ASM("asm/ovl/effect_055/nonmatchings/effect_055_64D0", func_801A8AD4);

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
