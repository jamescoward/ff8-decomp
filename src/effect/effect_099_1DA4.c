/**
 * @file effect_099_1DA4.c
 * @brief ChocoMeteor
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_099_1DA4.h"
#include "effect/lib/common.h"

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

void func_80192238(EffectEntity *entity) {
    if (D_801CDBC8 == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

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

void func_801936DC(EffectEntity *arg0, s16 arg1) {
    s16 count;
    BattleSpritePrim *prim;

    if (arg0->flags & EFFECT_FLAG_DONE) {
        return;
    }
    func_800C96E4(&arg0->pos, arg1, arg0->unk054);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = arg0->unk04C;
    count = arg0->unk050;
    prim->flags = 0;
    prim->frame = count;
    g_effectPrimCursor = func_800C9E10(prim, D_800FA5E8->ot, 2, g_effectPrimCursor);
    func_800B36B8(sizeof(BattleSpritePrim));
}
