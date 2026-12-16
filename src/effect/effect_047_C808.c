/**
 * @file effect_047_C808.c
 * @brief Curse
 */
#include "common.h"
#include "effect/effect_047_C808.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AC808);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AC90C);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801ACC48);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801ACDC8);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801ACE30);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801ACE98);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AD0A4);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AD6C4);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AD73C);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AD86C);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AD998);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AD9FC);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801ADA80);

void func_801ADAC8(void) {
}

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801ADAD0);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801ADB70);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801ADBF4);

void func_801ADC3C(void) {
}

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801ADC44);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801ADCE4);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801ADDFC);

void func_801ADE44(void) {
}

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801ADE4C);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801ADEEC);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801ADF58);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801ADFA0);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801ADFD4);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801ADFFC);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AE044);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AE078);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AE088);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AE098);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AE0A8);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AE0B8);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AE0C8);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AE0D8);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AE0E8);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AE0F8);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AE14C);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AE234);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AE288);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AE4C0);

void func_801AE564(void) {
}

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AE56C);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AE60C);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AE7FC);

void func_801AE8A0(void) {
}

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AE8A8);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AE948);

static void func_801AE9F8(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AEA54);

void func_801AEA9C(void) {
}

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AEAA4);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AEB44);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AECD4);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AED0C);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AEE20);

static void func_801AEEFC(EffectEntity *entity) {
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

static void func_801AEF48(EffectEntity *entity) {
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

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AEFA4);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AEFE8);

void func_801AF044(void) {
}

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF04C);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF0FC);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF140);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF194);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF1D8);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF254);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF28C);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF2D0);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF314);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF350);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF394);

static void func_801AF3D8(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AF3F4(void) {
}

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF3FC);

void func_801AF4C0(void) {
}

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF4C8);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF5D0);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF648);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF6C8);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF708);

void func_801AF730(void) {
}

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF738);

static void func_801AF7F8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF80C(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF820);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF890);

static void func_801AF8E8(EffectEntity *entity) {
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

static void func_801AF948(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF95C(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF984);

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AF9C8);

static void func_801AF9F0(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AFA0C(void) {
}

INCLUDE_ASM("asm/ovl/effect_047/nonmatchings/effect_047_C808", func_801AFA14);
