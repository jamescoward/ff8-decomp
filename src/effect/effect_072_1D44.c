/**
 * @file effect_072_1D44.c
 * @brief Aqua Breath (Quistis)
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_072_1D44.h"

void func_801A2508(EffectEntity *entity);

void func_801A224C(EffectEntity *entity);

void func_801A2204(EffectEntity *entity);

s32 func_801A25D4(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A1D44);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A1E74);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A1F74);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A20A0);

void func_801A2204(EffectEntity *entity) {
    if (D_801D7154 == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A224C);

void func_801A2508(EffectEntity *entity) {
}

static s32 func_801A2510(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2204, func_801A224C, func_801A2508 };

    handlers[entity->pc](entity);
    if (D_801D7154 == 0) {
        entity->unk038.vz++;
    }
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

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A25D4);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A2890);

static void func_801A28E8(s32 arg0) {
    func_801A25D4(arg0);
}

void func_801A2908(void) {
}

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A2910);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A29D4);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A2CBC);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A2FFC);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A357C);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A3B9C);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A3EC0);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A4264);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A4824);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A4EAC);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A50D8);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A51EC);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A5348);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A59AC);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A5C14);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A5E60);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A60B8);

INCLUDE_ASM("asm/ovl/effect_072/nonmatchings/effect_072_1D44", func_801A6340);
