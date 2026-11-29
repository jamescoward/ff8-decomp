/**
 * @file effect_009_789C.c
 * @brief Doom Activation
 */
#include "common.h"
#include "effect/effect_009_789C.h"
#include "effect.h"

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A789C);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A7914);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A7A44);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A7B70);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A7BD4);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A7C6C);

void func_801A7CB4(void) {
}

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A7CBC);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A7D5C);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A7E08);

void func_801A7E7C(void) {
}

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A7E84);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A7F24);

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

void func_801A80B4(void) {
}

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A80BC);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A815C);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A8188);

void func_801A81E4(void) {
}

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A81EC);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A828C);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A82F4);

void func_801A833C(void) {
}

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A8344);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A848C);

void func_801A854C(void) {
}

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A8554);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A85EC);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A868C);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A8FE4);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A9240);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A92DC);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A93F4);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A9464);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A9534);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A95A4);

void func_801A95F0(void) {
}

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A95F8);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A96DC);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A9720);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A9758);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A979C);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A97F0);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A9828);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A986C);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A98B0);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A98F4);

static void func_801A9938(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A9954(void) {
}

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A995C);

void func_801A9A38(void) {
}

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A9A40);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A9B44);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A9B98);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A9C18);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A9C58);

void func_801A9C80(void) {
}

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A9C88);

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

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A9D98);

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

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A9E8C);

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A9ED0);

static void func_801A9EF8(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A9F14(void) {
}

INCLUDE_ASM("asm/ovl/effect_009/nonmatchings/effect_009_789C", func_801A9F1C);
