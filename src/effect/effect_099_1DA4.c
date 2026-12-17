/**
 * @file effect_099_1DA4.c
 * @brief ChocoMeteor
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_099_1DA4.h"

void func_8019253C(EffectEntity *entity);

void func_80192280(EffectEntity *entity);

void func_80192238(EffectEntity *entity);

void func_80192190(EffectEntity *entity);

void func_80192134(EffectEntity *entity);

void func_80192100(EffectEntity *entity);

s32 func_80192608(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099_1DA4", func_80191DA4);

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099_1DA4", func_80191ED4);

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099_1DA4", func_80191FD4);

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099_1DA4", func_80192100);

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099_1DA4", func_80192134);

void func_80192190(EffectEntity *entity) {
}

s32 func_80192198(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_80192100, func_80192134, func_80192190 };

    handlers[entity->pc](entity);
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

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099_1DA4", func_80192238);

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099_1DA4", func_80192280);

void func_8019253C(EffectEntity *entity) {
}

s32 func_80192544(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_80192238, func_80192280, func_8019253C };

    handlers[entity->pc](entity);
    if (D_801CDBC8 == 0) {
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

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099_1DA4", func_80192608);

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099_1DA4", func_801928C4);

static void func_8019291C(s32 arg0) {
    func_80192608(arg0);
}

void func_8019293C(void) {
}

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099_1DA4", func_80192944);

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099_1DA4", func_80192A08);

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099_1DA4", func_80192B28);

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099_1DA4", func_8019311C);

INCLUDE_ASM("asm/ovl/effect_099/nonmatchings/effect_099_1DA4", func_801936DC);
