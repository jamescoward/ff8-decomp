/**
 * @file effect_031_A3D8.c
 * @brief Heartbreak
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/effect_031_A3D8.h"

static void func_801AA3D8(EffectEntity *entity) {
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

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_A3D8", func_801AA424);

void func_801AA48C(void) {
}

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_A3D8", func_801AA494);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_A3D8", func_801AA534);

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_A3D8", func_801AA54C);

void func_801AA5A8(void) {
}

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_A3D8", func_801AA5B0);

static void func_801AA650(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_A3D8", func_801AA6AC);

void func_801AA6F4(void) {
}

INCLUDE_ASM("asm/ovl/effect_031/nonmatchings/effect_031_A3D8", func_801AA6FC);
