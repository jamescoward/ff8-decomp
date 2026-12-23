/**
 * @file effect_090_6E64.c
 * @brief Tonberry Summon (Chef's Knife)
 */
#include "common.h"
#include "effect/effect_090_6E64.h"
#include "effect.h"
#include "effect/lib/step.h"
#include "effect/lib/entity.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_090.h"
#include "effect/lib/func_801A520C.h"

#define FUNC_8019753C_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_8019753C_arg1;

#define FUNC_801974D4_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_801974D4_arg1;

s32 func_80199534(void);

s32 func_8019888C(void);

void func_8019AC5C(SVECTOR *arg0);

static s32 func_8019D478(EffectEntity *entity);

void func_8019C228(EffectEntity *entity);

void func_8019C128(EffectEntity *entity);

void func_8019C038(EffectEntity *entity);

void func_8019BBAC(EffectEntity *entity);

void func_8019BB64(EffectEntity *entity);

void func_8019BB3C(EffectEntity *entity);

void func_8019D470(EffectEntity *entity);

void func_8019D448(EffectEntity *entity);

void func_8019D408(EffectEntity *entity);

void func_8019D388(EffectEntity *entity);

void func_8019D310(EffectEntity *entity);

void func_8019BF80(EffectEntity *entity);

void func_8019BEF0(EffectEntity *entity);

void func_8019BEC0(EffectEntity *entity);

void func_8019BE40(EffectEntity *entity);

void func_8019BDD4(EffectEntity *entity);

void func_8019CD7C(EffectEntity *entity);

void func_8019CD20(EffectEntity *entity);

void func_8019CCF4(EffectEntity *entity);

void func_8019CC4C(EffectEntity *entity);

void func_8019CBE4(EffectEntity *entity);

void func_8019CB98(EffectEntity *entity);

void func_8019901C(EffectEntity *entity);

void func_80198F78(EffectEntity *entity);

void func_80198D88(EffectEntity *entity);

void func_80198CE0(EffectEntity *entity);

void func_80198C3C(EffectEntity *entity);

void func_80198A04(EffectEntity *entity);

void func_801985D8(EffectEntity *entity);

void func_80198530(EffectEntity *entity);

void func_8019849C(EffectEntity *entity);

void func_80196E64(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_80196F68);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_80197354);

static void func_801974D4(s32 arg0, func_801974D4_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_801974D4_END) {
            return;
        }
        arg1++;
        recordId = arg1->unk0;
    }
    vec = &arg1->unk4;
    arg1++;
    if (recordId == arg0) {

        *arg2++ = vec->vx;
        *arg2++ = vec->vy;
        *arg2 = vec->vz;
    }
}

static void func_8019753C(s32 arg0, func_8019753C_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_8019753C_END) {
            return;
        }
        arg1++;
        recordId = arg1->unk0;
    }
    words = arg1->unk4;
    arg1++;
    if (recordId == arg0) {

        *arg2++ = *words++;
        *arg2++ = *words++;
        *arg2 = *words;
    }
}

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_801975A4);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_801977B0);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_80197DD0);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_80197E48);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_80197F78);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_801980A4);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_80198108);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_80198188);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_80198274);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_801982B8);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_80198304);

void func_80198360(void) {
}

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_80198368);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019849C);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_80198530);

void func_801985D8(EffectEntity *entity) {
}

static s32 func_801985E0(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019849C, func_80198530, func_801985D8 };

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

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_80198680);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_801986EC);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_80198734);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_80198768);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_80198790);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_801987D8);

void func_8019880C(void) {
    D_801A5E34->unk164 = 0;
}

void func_8019881C(void) {
    D_801A5E34->unk164 = 0;
}

void func_8019882C(void) {
    D_801A5E34->unk164 = 0;
}

void func_8019883C(void) {
    D_801A5E34->unk164 = 0;
}

void func_8019884C(void) {
    D_801A5E34->unk164 = 0;
}

void func_8019885C(void) {
    D_801A5E34->unk164 = 0;
}

void func_8019886C(void) {
    D_801A5E34->unk164 = 0;
}

void func_8019887C(void) {
    D_801A5E34->unk164 = 0;
}

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019888C);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_801988E0);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_801989B0);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_80198A04);

void func_80198C3C(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801A5E38->unk0 == 6) {
        if (D_801A5E34->unk164 == 0 && D_801A5E34->unk16A != 0) {
            D_801A5E34->unk16A = 0;
            D_801A5E38++;
            entity->pc--;
        }
    } else if (D_801A5E34->unk164 == 0) {
        D_801A5E38++;
        entity->pc--;
    }
}

void func_80198CE0(EffectEntity *entity) {
}

static s32 func_80198CE8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_80198A04, func_80198C3C, func_80198CE0 };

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

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_80198D88);

void func_80198F78(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801A5E38->unk0 == 6) {
        if (D_801A5E34->unk164 == 0 && D_801A5E34->unk16A != 0) {
            D_801A5E34->unk16A = 0;
            D_801A5E38++;
            entity->pc--;
        }
    } else if (D_801A5E34->unk164 == 0) {
        D_801A5E38++;
        entity->pc--;
    }
}

void func_8019901C(EffectEntity *entity) {
}

static s32 func_80199024(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_80198D88, func_80198F78, func_8019901C };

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

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_801990C4);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_80199174);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_80199304);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_80199534);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_80199A50);

void func_80199A78(void) {
}

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_80199A80);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_80199E3C);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_80199ED8);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_80199FD0);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019A060);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019A100);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019A188);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019A2FC);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019A380);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019A418);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019A4B0);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019A4E0);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019A568);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019A628);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019A65C);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019A6F8);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019A758);

static void func_8019A9FC(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019AA14);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019AB24);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019AC04);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019AC5C);

static void func_8019ADEC(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_8019AC5C(&pos);
}

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019AE24);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019AF38);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019B0AC);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019B1D0);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019B208);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019B260);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019B2B0);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019B30C);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019B350);

static void func_8019B3C0(EffectEntity *entity) {
    if (func_80199534() == 1) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019B404);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019B44C);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019B4A8);

static void func_8019B528(EffectEntity *entity) {
    if (func_80199534() == 1) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019B56C);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019B5B4);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019B634);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019B67C);

void func_8019B6BC(void) {
}

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019B6C4);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019B780);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019B7D8);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019B810);

static void func_8019B878(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_8019B8C0(void) {
}

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019B8C8);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019B984);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019B9D8);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019BA0C);

void func_8019BA7C(void) {
}

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019BA84);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019BB3C);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019BB64);

void func_8019BBAC(EffectEntity *entity) {
}

static s32 func_8019BBB4(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019BB3C, func_8019BB64, func_8019BBAC };

    handlers[entity->pc](entity);
    func_801A5AD8(entity);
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

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019BC5C);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019BDD4);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019BE40);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019BEC0);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019BEF0);

void func_8019BF80(EffectEntity *entity) {
}

static s32 func_8019BF88(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_8019BDD4, func_8019BE40, func_8019BEC0,
                                  func_8019BEF0, func_8019BF80 };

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

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019C038);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019C128);

void func_8019C228(EffectEntity *entity) {
}

static s32 func_8019C230(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019C038, func_8019C128, func_8019C228 };

    handlers[entity->pc](entity);
    func_801A5AD8(entity);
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

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019C2D8);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019C3A0);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019C3F8);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019C480);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019C5CC);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019C61C);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019C688);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019C714);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019C830);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019C890);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019C8F4);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019C938);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019C96C);

void func_8019CA04(void) {
}

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019CA0C);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019CB98);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019CBE4);

void func_8019CC4C(EffectEntity *entity) {
}

static s32 func_8019CC54(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019CB98, func_8019CBE4, func_8019CC4C };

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

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019CCF4);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019CD20);

void func_8019CD7C(EffectEntity *entity) {
}

static s32 func_8019CD84(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_8019CCF4, func_8019CD20, func_8019CD7C };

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

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019CE24);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019CE94);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019CED8);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019CF1C);

static void func_8019CF60(EffectEntity *entity) {
    if (func_8019888C() == 1) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019CFA4);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019CFD8);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019D01C);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019D060);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019D0A0);

static void func_8019D0F8(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_8019D114(void) {
}

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019D11C);

void func_8019D1E0(void) {
}

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019D1E8);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019D310);

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019D388);

void func_8019D408(EffectEntity *entity) {
    if (entity->wait == 0 || D_8019DADC->unk4C == 1) {
        entity->pc++;
    }
}

void func_8019D448(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_8019D470(EffectEntity *entity) {
}

static s32 func_8019D478(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_8019D310, func_8019D388, func_8019D408,
                                  func_8019D448, func_8019D470 };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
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

static void func_8019D538(EffectEntity *entity) {
    entity->pc++;
}

static void func_8019D54C(EffectEntity *entity) {
    entity->pc++;
}

static void func_8019D560(EffectEntity *entity) {
    if (entity->wait == 0) {
        entity->pc++;
    }
}

static void func_8019D588(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801A6278, func_8019D478, 0x58, entity);
    entity->pc++;
}

static void func_8019D5E0(EffectEntity *entity) {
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

static void func_8019D640(EffectEntity *entity) {
    entity->pc++;
}

static void func_8019D654(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_8019D67C(EffectEntity *entity) {
    func_800B2FF8(D_801CEDC0, &entity->unk060[2]);
    entity->pc++;
}

static void func_8019D6C0(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_8019D6E8(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_8019D704(void) {
}

INCLUDE_ASM("asm/ovl/effect_090/nonmatchings/effect_090_6E64", func_8019D70C);
