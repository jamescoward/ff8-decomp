/**
 * @file effect_049_1D44.c
 * @brief Resonance
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_049_1D44.h"

void func_801A23A4(EffectEntity *entity);

void func_801A20E8(EffectEntity *entity);

void func_801A20A0(EffectEntity *entity);

s32 func_801A2470(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_1D44", func_801A1D44);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_1D44", func_801A1E74);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_1D44", func_801A1F74);

void func_801A20A0(EffectEntity *entity) {
    if (D_801D2CA4 == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_1D44", func_801A20E8);

void func_801A23A4(EffectEntity *entity) {
}

static s32 func_801A23AC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A20A0, func_801A20E8, func_801A23A4 };

    handlers[entity->pc](entity);
    if (D_801D2CA4 == 0) {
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

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_1D44", func_801A2470);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_1D44", func_801A272C);

static void func_801A2784(s32 arg0) {
    func_801A2470(arg0);
}

void func_801A27A4(void) {
}

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_1D44", func_801A27AC);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_1D44", func_801A2870);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_1D44", func_801A2B58);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_1D44", func_801A2E98);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_1D44", func_801A3418);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_1D44", func_801A3A38);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_1D44", func_801A3D5C);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_1D44", func_801A4100);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_1D44", func_801A46C0);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_1D44", func_801A4D48);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_1D44", func_801A4F74);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_1D44", func_801A5094);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_1D44", func_801A56F8);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_1D44", func_801A5960);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_1D44", func_801A5BAC);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_1D44", func_801A5E04);

INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_1D44", func_801A608C);
