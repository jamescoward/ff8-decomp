#include "common.h"
#include "effect/effect_060_D420.h"
#include "effect.h"

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AD420);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AD498);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AD5C8);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AD6F4);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AD758);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AD84C);

void func_801AD894(void) {
}

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AD89C);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AD93C);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801ADAA4);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801ADBC0);

void func_801ADE08(void) {
}

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801ADE10);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801ADEBC);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801ADF48);

void func_801ADF90(void) {
}

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801ADF98);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AE038);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AE0C4);

void func_801AE10C(void) {
}

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AE114);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AE1B4);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AE344);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AE37C);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AE490);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AE5A8);

static void func_801AE608(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx += 0x100;
    if (entity->pos.vx >= 0x600) {
        entity->pos.vx = 0x600;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AE664);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AE690);

void func_801AE6EC(void) {
}

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AE6F4);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AE7A4);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AE7D0);

void func_801AE818(void) {
}

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AE820);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AE980);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AEA0C);

void func_801AEBCC(void) {
}

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AEBD4);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AEC74);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AECB8);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AED0C);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AED44);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AED80);

static void func_801AEDC4(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AEDE0(void) {
}

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AEDE8);

void func_801AEEB4(void) {
}

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AEEBC);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AEFAC);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AF000);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AF080);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AF0C0);

void func_801AF0E8(void) {
}

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AF0F0);

static void func_801AF1B0(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF1C4(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AF1D8);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AF248);

static void func_801AF2A0(EffectEntity *entity) {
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

static void func_801AF300(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF314(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AF33C);

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AF380);

static void func_801AF3A8(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AF3C4(void) {
}

INCLUDE_ASM("asm/ovl/effect_060/nonmatchings/effect_060_D420", func_801AF3CC);
