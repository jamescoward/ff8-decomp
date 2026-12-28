/**
 * @file effect_071_9AE0.c
 * @brief Laser Eye (Quistis)
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object12b.h"
#include "effect/lib/entity.h"
#include "effect/effect_071_9AE0.h"
#include "effect/effect_071_9500.h"
#include "effect/lib/sprite.h"
#include "effect/lib/tables.h"

void func_801AA768(EffectEntity *entity);

void func_801AA6C4(EffectEntity *entity);

void func_801AA66C(EffectEntity *entity);

static void func_801AA5D4(EffectEntity *entity);

void func_801A9C4C(EffectEntity *entity);

void func_801A9B54(EffectEntity *entity);

void func_801A9AE0(EffectEntity *entity);

s32 func_801AA954(EffectEntity *entity);

s32 func_801AA0A0(EffectEntity *entity);

// EffectEntity's unk030 is an SVECTOR, but this function reads a VECTOR there,
// and its unk074 and pad076 are one SVECTOR.
typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR pos;
    /** 0x24 */ u8 pad24[0x26 - 0x24];
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 pad28[0x29 - 0x28];
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad2A[0x30 - 0x2A];
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ CVECTOR unk40;
    /** 0x44 */ SVECTOR unk44;
    /** 0x4C */ BattleSpriteAnim *unk4C;
    /** 0x50 */ u8 pad50[0x74 - 0x50];
    /** 0x74 */ SVECTOR unk74;
} func_801A9EAC_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0x90];
    /** 0x90 */ s16 unk90;
    /** 0x92 */ u8 pad92[2];
} func_801AA6C4_task;

INCLUDE_ASM("asm/ovl/effect_071/nonmatchings/effect_071_9AE0", func_801A9AE0);

INCLUDE_ASM("asm/ovl/effect_071/nonmatchings/effect_071_9AE0", func_801A9B54);

void func_801A9C4C(EffectEntity *entity) {
}

static s32 func_801A9C54(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A9AE0, func_801A9B54, func_801A9C4C };

    handlers[entity->pc](entity);
    effectDrawSprite(entity);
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

INCLUDE_ASM("asm/ovl/effect_071/nonmatchings/effect_071_9AE0", func_801A9CFC);

void func_801A9EAC(EffectEntity *entity) {
    func_801A9EAC_arg0 *arg0 = (func_801A9EAC_arg0 *)entity;

    arg0->flags |= EFFECT_FLAG_DONE;
    arg0->unk44.vy = 0x800;
    arg0->pos = arg0->unk74;
    arg0->unk4C = &D_801D43D0;
    arg0->unk30.vx = 0x400;
    arg0->unk30.vy = 0x400;
    arg0->unk30.vz = 0x1000;
    arg0->pc++;
}

INCLUDE_ASM("asm/ovl/effect_071/nonmatchings/effect_071_9AE0", func_801A9F10);

INCLUDE_ASM("asm/ovl/effect_071/nonmatchings/effect_071_9AE0", func_801A9F70);

INCLUDE_ASM("asm/ovl/effect_071/nonmatchings/effect_071_9AE0", func_801A9FD8);

INCLUDE_ASM("asm/ovl/effect_071/nonmatchings/effect_071_9AE0", func_801AA030);

void func_801AA098(void) {
}

INCLUDE_ASM("asm/ovl/effect_071/nonmatchings/effect_071_9AE0", func_801AA0A0);

static void func_801AA5D4(EffectEntity *entity) {
    func_800B3B54(&D_800EF2D0[entity->unk02C], &D_801D9348, &D_801D4D6C);
    func_800C2AB0(&D_800EF2D0[entity->unk02C], 3);
    entity->pc++;
}

void func_801AA66C(EffectEntity *entity) {
    if (entity->unk024 >= 0xE) {
        func_800C4764(D_801AAF54, 0, 0x80);
        entity->pc++;
    }
}

void func_801AA6C4(EffectEntity *entity) {
    func_801AA6C4_task *task;

    if (entity->unk024 >= 18) {
        task = effectSpawnTask(&D_801D7C88, func_801AA0A0, sizeof(func_801AA6C4_task), entity);
        task->unk90 = 0x40;
        task = effectSpawnTask(&D_801D7C88, func_801AA0A0, sizeof(func_801AA6C4_task), entity);
        task->unk90 = -0x40;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AA768(EffectEntity *entity) {
}

static s32 func_801AA770(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801AA5D4, func_801AA66C, func_801AA6C4,
                                  func_801AA768 };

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

void func_801AA81C(EffectEntity *entity) {
    effectStartChildScript(entity, func_801A9824, &D_801D9368, 18, 45, 0);
    effectSpawnTask(&D_801D7C88, func_801AA770, 148, entity);
    entity->pc++;
}

static void func_801AA890(EffectEntity *entity) {
    if (entity->unk024 == 10) {
        entity->unk010->unk063 = 0;
        entity->pc++;
    }
}

static void func_801AA8C4(EffectEntity *entity) {
    if (entity->unk024 >= 25) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AA94C(EffectEntity *entity) {
}

s32 func_801AA954(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801AA81C, func_801AA890, func_801AA8C4,
                                  func_801AA94C };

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

static void func_801AAA10(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AAA24(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_071/nonmatchings/effect_071_9AE0", func_801AAA38);

static void func_801AAAC4(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D76A8, func_801AA954, 0x58, entity);
    entity->pc++;
}

static void func_801AAB1C(EffectEntity *entity) {
    if (entity->unk063 == 0) {
        if (entity->unk02A < entity->unk058) {
            entity->unk02A++;
            entity->unk02E++;
            entity->pc--;
        } else {

            *(s16 *)entity->unk060 = 15;
            entity->pc++;
        }
    }
}

static void func_801AAB80(EffectEntity *entity) {

    if (--*(s16 *)entity->unk060 <= 0) {
        effectSpawnTask(&D_801D6C18, func_801A96D8, 0x40, entity);
        entity->pc++;
    }
}

static void func_801AABE8(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AAC10(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AAC24(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AAC38(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AAC54(void) {
}

INCLUDE_ASM("asm/ovl/effect_071/nonmatchings/effect_071_9AE0", func_801AAC5C);
