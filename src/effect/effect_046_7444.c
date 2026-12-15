/**
 * @file effect_046_7444.c
 * @brief Sigh
 */
#include "common.h"
#include "effect/effect_046_7444.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"

static void func_801A7444(EffectEntity *entity) {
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

INCLUDE_ASM("asm/ovl/effect_046/nonmatchings/effect_046_7444", func_801A7490);

void func_801A74F8(void) {
}

INCLUDE_ASM("asm/ovl/effect_046/nonmatchings/effect_046_7444", func_801A7500);

INCLUDE_ASM("asm/ovl/effect_046/nonmatchings/effect_046_7444", func_801A75A0);

INCLUDE_ASM("asm/ovl/effect_046/nonmatchings/effect_046_7444", func_801A75B8);

void func_801A7614(void) {
}

INCLUDE_ASM("asm/ovl/effect_046/nonmatchings/effect_046_7444", func_801A761C);

static void func_801A76BC(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_046/nonmatchings/effect_046_7444", func_801A7718);

void func_801A7760(void) {
}

INCLUDE_ASM("asm/ovl/effect_046/nonmatchings/effect_046_7444", func_801A7768);
