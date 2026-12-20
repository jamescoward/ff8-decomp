/**
 * @file effect_087_1F20.c
 * @brief Angelo Strike
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_087_1F20.h"

void func_801A2580(EffectEntity *entity);

void func_801A22C4(EffectEntity *entity);

void func_801A227C(EffectEntity *entity);

s32 func_801A264C(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A1F20);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A2050);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A2150);

void func_801A227C(EffectEntity *entity) {
    if (D_801E979C == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A22C4);

void func_801A2580(EffectEntity *entity) {
}

static s32 func_801A2588(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A227C, func_801A22C4, func_801A2580 };

    handlers[entity->pc](entity);
    if (D_801E979C == 0) {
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

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A264C);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A2908);

static void func_801A2960(s32 arg0) {
    func_801A264C(arg0);
}

void func_801A2980(void) {
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A2988);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A2A4C);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A2D34);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A3074);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A35F4);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A3C14);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A3F38);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A42DC);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A489C);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A4F24);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A5150);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A52A8);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A53C8);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A5A2C);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A5C94);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A5EE0);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A6138);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_1F20", func_801A63C0);
