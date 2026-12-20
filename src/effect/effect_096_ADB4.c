/**
 * @file effect_096_ADB4.c
 * @brief Moogle Dance
 */
#include "common.h"
#include "effect/effect_096_ADB4.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"

#define EFFECT_TINT_STEP 0x100

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019ADB4);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019AE44);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019AF48);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019B2BC);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019B43C);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019B4A4);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019B50C);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019B718);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019BD38);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019BDB0);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019BED4);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019BFF4);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019C058);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019C0E0);

void func_8019C128(void) {
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019C130);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019C2C0);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019C32C);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019C374);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019C3A8);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019C3D0);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019C418);

void func_8019C44C(void) {
    D_801D1774->unk164 = 0;
}

void func_8019C45C(void) {
    D_801D1774->unk164 = 0;
}

void func_8019C46C(void) {
    D_801D1774->unk164 = 0;
}

void func_8019C47C(void) {
    D_801D1774->unk164 = 0;
}

void func_8019C48C(void) {
    D_801D1774->unk164 = 0;
}

void func_8019C49C(void) {
    D_801D1774->unk164 = 0;
}

void func_8019C4AC(void) {
    D_801D1774->unk164 = 0;
}

void func_8019C4BC(void) {
    D_801D1774->unk164 = 0;
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019C4CC);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019C520);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019C5F0);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019C644);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019C87C);

void func_8019C920(void) {
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019C928);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019C9C8);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019CBB8);

void func_8019CC5C(void) {
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019CC64);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019CD04);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019CDB4);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019CF44);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019D174);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019D690);

void func_8019D6B8(void) {
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019D6C0);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019DA7C);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019DB18);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019DC10);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019DCA0);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019DD40);

static void func_8019DDC8(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019DE24);

void func_8019DE6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019DE74);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019DF14);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019E088);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019E10C);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019E1A4);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019E23C);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019E2FC);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019E330);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019E3CC);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019E42C);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019E6D0);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019E6E8);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019E7F8);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019E8D8);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019E930);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019E97C);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019E9D0);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019EA2C);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019EA84);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019EADC);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019EB34);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019EB8C);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019EBE4);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019EC3C);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019EC94);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019ECEC);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019ED44);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019EDA0);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019EDE4);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019EE28);

void func_8019EE68(void) {
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019EE70);

static void func_8019EF2C(EffectEntity *entity) {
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

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019EF78);

void func_8019F008(void) {
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F010);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F0B0);

static void func_8019F0EC(EffectEntity *entity) {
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

void func_8019F148(void) {
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F150);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F1F0);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F204);

void func_8019F278(void) {
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F280);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F320);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F35C);

void func_8019F3B8(void) {
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F3C0);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F460);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F4A4);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F4F4);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F538);

void func_8019F59C(void) {
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F5A4);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F654);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F6F8);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F764);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F7B0);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F810);

void func_8019F864(void) {
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F86C);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F960);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019F9A4);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019FA78);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019FAE4);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019FB28);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019FB5C);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019FB90);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019FBD4);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019FC18);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019FC4C);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019FC90);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019FD14);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019FD48);

static void func_8019FDB4(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_8019FDD0(void) {
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019FDD8);

void func_8019FF00(void) {
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019FF08);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_8019FFF4);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_801A006C);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_801A0148);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_801A0188);

void func_801A01B0(void) {
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_801A01B8);

static void func_801A0278(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A028C(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_801A02A0);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_801A0314);

static void func_801A036C(EffectEntity *entity) {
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

static void func_801A03CC(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A03E0(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_801A0408);

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_801A044C);

static void func_801A0474(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A0490(void) {
}

INCLUDE_ASM("asm/ovl/effect_096/nonmatchings/effect_096_ADB4", func_801A0498);
