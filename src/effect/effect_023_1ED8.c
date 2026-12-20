/**
 * @file effect_023_1ED8.c
 * @brief Psycho Blast
 */
#include "common.h"
#include "effect/effect_023_1ED8.h"
#include "battle.h"
#include "effect/lib/entity.h"

void func_801A2538(EffectEntity *entity);

void func_801A227C(EffectEntity *entity);

void func_801A2234(EffectEntity *entity);

s32 func_801A2604(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_1ED8", func_801A1ED8);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_1ED8", func_801A2008);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_1ED8", func_801A2108);

void func_801A2234(EffectEntity *entity) {
    if (D_801D8774 == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_1ED8", func_801A227C);

void func_801A2538(EffectEntity *entity) {
}

s32 func_801A2540(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2234, func_801A227C, func_801A2538 };

    handlers[entity->pc](entity);
    if (D_801D8774 == 0) {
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

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_1ED8", func_801A2604);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_1ED8", func_801A28C0);

static void func_801A2918(s32 arg0) {
    func_801A2604(arg0);
}

void func_801A2938(void) {
}

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_1ED8", func_801A2940);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_1ED8", func_801A2A04);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_1ED8", func_801A2CEC);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_1ED8", func_801A302C);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_1ED8", func_801A35AC);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_1ED8", func_801A3BCC);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_1ED8", func_801A3EF0);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_1ED8", func_801A4294);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_1ED8", func_801A4854);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_1ED8", func_801A4EDC);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_1ED8", func_801A5108);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_1ED8", func_801A5228);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_1ED8", func_801A588C);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_1ED8", func_801A5AF4);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_1ED8", func_801A5D40);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_1ED8", func_801A5F98);

INCLUDE_ASM("asm/ovl/effect_023/nonmatchings/effect_023_1ED8", func_801A6220);
