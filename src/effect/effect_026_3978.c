/**
 * @file effect_026_3978.c
 * @brief Clash
 */
#include "common.h"
#include "psxsdk/libc.h"
#include "effect.h"
#include "battle/bc_object12b.h"
#include "effect/lib/step.h"
#include "effect/lib/scatter.h"
#include "effect/lib/entity.h"
#include "effect/lib/common.h"
#include "effect/effect_026_3978.h"
#include "effect/effect_026_3834.h"
#include "effect/effect_026_08C8.h"

void func_801A4A28(EffectEntity *entity);

static void func_801A49E0(EffectEntity *entity);

// EffectEntity has SVECTORs at 0x30 and 0x38, where this script keeps a VECTOR.
typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ u8 pad24[0x29 - 0x24];
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad2A[0x30 - 0x2A];
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ u8 pad40[0x4C - 0x40];
    /** 0x4C */ BattleSpriteAnim *unk4C;
} func_801A4424_arg0;

void func_801A4EC0(EffectEntity *entity);

static void func_801A4E78(EffectEntity *entity);

void func_801A4E3C(EffectEntity *entity);

void func_801A4DC4(EffectEntity *entity);

void func_801A4D04(EffectEntity *entity);

static void func_801A4C58(EffectEntity *arg0);

void func_801A4C1C(EffectEntity *entity);

void func_801A4ADC(EffectEntity *entity);

#define FUNC_801A53DC_COUNT 16

static void func_801A4844(EffectEntity *entity);

static s32 func_801A48E8(EffectEntity *entity);

void func_801A3A10(EffectEntity *entity);

void func_801A3B30(EffectEntity *entity);

void func_801A3C88(EffectEntity *entity);

void func_801A3DE0(EffectEntity *entity);

void func_801A4564(EffectEntity *entity);

void func_801A44B4(EffectEntity *entity);

void func_801A445C(EffectEntity *entity);

void func_801A4424(EffectEntity *entity);

void func_801A4374(EffectEntity *entity);

void func_801A4310(EffectEntity *entity);

void func_801A42D8(EffectEntity *entity);

void func_801A4228(EffectEntity *entity);

void func_801A4198(EffectEntity *entity);

void func_801A4144(EffectEntity *entity);

void func_801A4094(EffectEntity *entity);

void func_801A4004(EffectEntity *entity);

void func_801A3FD8(EffectEntity *entity);

void func_801A5C94(EffectEntity *arg0);

void func_801A59DC(EffectEntity *entity);

static void func_801A5C64(EffectEntity *entity);

static void func_801A5C50(EffectEntity *entity);

static void func_801A5BBC(EffectEntity *entity);

void func_801A5A18(EffectEntity *entity);

static void func_801A5BA8(EffectEntity *entity);

void func_801A5644(EffectEntity *entity);

void func_801A54C0(EffectEntity *entity);

void func_801A53DC(EffectEntity *arg0);

void func_801A50EC(EffectEntity *entity);

void func_801A4F80(EffectEntity *entity);

void func_801A4994(EffectEntity *entity);

// EffectEntity has SVECTORs at 0x30 and 0x38, where this script keeps a VECTOR.
typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ u8 pad24[0x29 - 0x24];
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad2A[0x30 - 0x2A];
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ u8 pad40[0x4C - 0x40];
    /** 0x4C */ BattleSpriteAnim *unk4C;
} func_801A42D8_arg0;

// EffectEntity has a byte array and a BattleSpriteAnim pointer at 0x48 and 0x4C, where this script keeps an SVECTOR.
typedef struct {
    /** 0x00 */ u8 pad0[0x48];
    /** 0x48 */ SVECTOR unk48;
} func_801A53DC_arg0;

// EffectEntity has an SVECTOR at 0x40 and a byte array at 0x48, where this script keeps an SVECTOR at 0x44.
typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ u8 pad24[0x29 - 0x24];
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad2A[0x44 - 0x2A];
    /** 0x44 */ SVECTOR unk44;
    /** 0x4C */ u8 pad4C[0x54 - 0x4C];
    /** 0x54 */ s16 unk54;
    /** 0x56 */ s16 unk56;
    /** 0x58 */ s16 unk58;
    /** 0x5A */ u8 pad5A[0x5C - 0x5A];
    /** 0x5C */ s16 unk5C;
    /** 0x5E */ s16 unk5E;
    /** 0x60 */ s16 unk60;
    /** 0x62 */ u8 pad62[0x68 - 0x62];
    /** 0x68 */ s16 unk68;
} func_801A3DE0_arg0;

void func_801A3978(EffectEntity *arg0, s16 arg1) {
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

INCLUDE_ASM("asm/ovl/effect_026/nonmatchings/effect_026_3978", func_801A3A10);

INCLUDE_ASM("asm/ovl/effect_026/nonmatchings/effect_026_3978", func_801A3B30);

INCLUDE_ASM("asm/ovl/effect_026/nonmatchings/effect_026_3978", func_801A3C88);

void func_801A3DE0(EffectEntity *entity) {
    func_801A3DE0_arg0 *view = (func_801A3DE0_arg0 *)entity;

    view->unk44.vx += view->unk5C;
    view->unk44.vy += view->unk5E;
    view->unk44.vz += view->unk60;
    view->unk56 += 0x20;
    view->unk1C.vx += view->unk54;
    view->unk1C.vz += view->unk58;
    view->unk44.vx &= 0xFFF;
    view->unk44.vy &= 0xFFF;
    view->unk1C.vy += view->unk56;
    view->unk44.vz &= 0xFFF;
    if (view->unk1C.vy >= 0) {
        view->unk1C.vy = 0;
        view->unk68 = 3;
        effectSpawnTask(&D_801D1A44, func_801A48E8, 0x70, entity);
        view->pc++;
    }
}

void func_801A3ED4(EffectEntity *entity) {
    entity->unk068--;
    if (entity->unk068 <= 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A3F10(EffectEntity *entity) {
}

static s32 func_801A3F18(EffectEntity *entity) {
    EffectHandler handlers[6] = {
        func_801A3A10, func_801A3B30, func_801A3C88,
        func_801A3DE0, func_801A3ED4, func_801A3F10
    };

    handlers[entity->pc](entity);
    func_801A3834(entity);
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

void func_801A3FD8(EffectEntity *entity) {
    func_801A42D8_arg0 *arg0 = (func_801A42D8_arg0 *)entity;

    arg0->unk4C = &D_801A6D8C;
    arg0->unk30.vx = arg0->unk30.vy = arg0->unk30.vz = 0x100;
    arg0->pc++;
}

void func_801A4004(EffectEntity *entity) {
    func_801A42D8_arg0 *arg0 = (func_801A42D8_arg0 *)entity;

    entity->unk050 = func_801A08C8(entity->unk024 - 3);
    arg0->unk30.vx += 0x300;
    arg0->unk30.vy += 0x300;
    arg0->unk30.vz += 0x300;
    if (entity->unk050 >= 0x1000) {
        entity->unk050 = 0x1000;
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A4094(EffectEntity *entity) {
}

static s32 func_801A409C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A3FD8, func_801A4004, func_801A4094 };

    handlers[entity->pc](entity);
    func_801A3834(entity);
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

void func_801A4144(EffectEntity *entity) {
    func_801A42D8_arg0 *arg0 = (func_801A42D8_arg0 *)entity;

    effectSlotAnchor0(entity, &entity->pos);
    arg0->unk4C = &D_801A6D8C;
    arg0->unk30.vx = arg0->unk30.vy = arg0->unk30.vz = 0x100;
    arg0->pc++;
}

void func_801A4198(EffectEntity *entity) {
    func_801A42D8_arg0 *arg0 = (func_801A42D8_arg0 *)entity;

    entity->unk050 = func_801A08C8(entity->unk024 - 3);
    arg0->unk30.vx += 0x200;
    arg0->unk30.vy += 0x200;
    arg0->unk30.vz += 0x200;
    if (entity->unk050 >= 0x1000) {
        entity->unk050 = 0x1000;
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A4228(EffectEntity *entity) {
}

static s32 func_801A4230(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A4144, func_801A4198, func_801A4228 };

    handlers[entity->pc](entity);
    func_801A3834(entity);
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

void func_801A42D8(EffectEntity *entity) {
    func_801A42D8_arg0 *arg0 = (func_801A42D8_arg0 *)entity;

    arg0->unk4C = &D_801A636C;
    arg0->unk30.vx = arg0->unk30.vy = arg0->unk30.vz = 0x1000;
    arg0->unk1C.vy -= 0x300;
    arg0->pc++;
}

void func_801A4310(EffectEntity *entity) {
    func_801A42D8_arg0 *arg0 = (func_801A42D8_arg0 *)entity;

    entity->unk050 += 0x200;
    arg0->unk30.vx += 0x400;
    arg0->unk30.vy += 0x400;
    arg0->unk30.vz += 0x400;
    if (entity->unk050 >= 0x1000) {
        entity->unk050 = 0x1000;
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801A4374(EffectEntity *entity) {
}

static s32 func_801A437C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A42D8, func_801A4310, func_801A4374 };

    handlers[entity->pc](entity);
    func_801A3834(entity);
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

void func_801A4424(EffectEntity *entity) {
    func_801A4424_arg0 *arg0 = (func_801A4424_arg0 *)entity;

    arg0->unk4C = &D_801A6814;
    arg0->unk30.vx = arg0->unk30.vy = arg0->unk30.vz = 0x1000;
    arg0->unk1C.vy -= 0x300;
    arg0->pc++;
}

void func_801A445C(EffectEntity *entity) {
    func_801A42D8_arg0 *arg0 = (func_801A42D8_arg0 *)entity;

    arg0->unk30.vx -= 0x200;
    arg0->unk30.vy -= 0x200;
    arg0->unk30.vz -= 0x200;
    if (arg0->unk30.vx <= 0) {
        // The match needs these stores in descending field order.
        arg0->unk30.vz = 0;
        arg0->unk30.vy = 0;
        arg0->unk30.vx = 0;
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        arg0->pc++;
    }
}

void func_801A44B4(EffectEntity *entity) {
}

static s32 func_801A44BC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A4424, func_801A445C, func_801A44B4 };

    handlers[entity->pc](entity);
    func_801A3834(entity);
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

INCLUDE_ASM("asm/ovl/effect_026/nonmatchings/effect_026_3978", func_801A4564);

void func_801A469C(EffectEntity *entity) {
    entity->unk068--;
    if (entity->unk068 <= 0) {
        entity->flags &= ~EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

static void func_801A46D8(EffectEntity *arg0) {

    arg0->unk058 += ((SVECTOR *)arg0->unk060)->vx;
    arg0->unk05A += ((SVECTOR *)arg0->unk060)->vy;
    arg0->unk05C += ((SVECTOR *)arg0->unk060)->vz;
    arg0->pos.vx += arg0->unk058;
    arg0->pos.vy += arg0->unk05A;
    arg0->pos.vz += arg0->unk05C;
    if (effectStepCounter(arg0)) {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A4784(EffectEntity *entity) {
}

static s32 func_801A478C(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A4564, func_801A469C, func_801A46D8, func_801A4784 };

    handlers[entity->pc](entity);
    func_801A3978(entity, entity->unk06E);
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

static void func_801A4844(EffectEntity *entity) {
    entity->unk06E = (rand() & 0x1FF) + 0x400;
    entity->unk04C = &D_801A6080;
    entity->unk052 = 15;
    entity->pc++;
}

static void func_801A4898(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A48E0(EffectEntity *entity) {
}

static s32 func_801A48E8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A4844, func_801A4898, func_801A48E0 };

    handlers[entity->pc](entity);
    func_801A3978(entity, entity->unk06E);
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

void func_801A4994(EffectEntity *entity) {
    effectSlotAnchor0(entity, &entity->pos);
    entity->unk04C = &D_801A6080;
    entity->unk052 = 0xF;
    entity->pc++;
}

static void func_801A49E0(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A4A28(EffectEntity *entity) {
}

static s32 func_801A4A30(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A4994, func_801A49E0, func_801A4A28 };

    handlers[entity->pc](entity);
    func_801A3978(entity, entity->unk06E);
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

INCLUDE_ASM("asm/ovl/effect_026/nonmatchings/effect_026_3978", func_801A4ADC);

void func_801A4C1C(EffectEntity *entity) {
    entity->unk068--;
    if (entity->unk068 <= 0) {
        entity->flags &= ~EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

static void func_801A4C58(EffectEntity *arg0) {

    arg0->unk058 += ((SVECTOR *)arg0->unk060)->vx;
    arg0->unk05A += ((SVECTOR *)arg0->unk060)->vy;
    arg0->unk05C += ((SVECTOR *)arg0->unk060)->vz;
    arg0->pos.vx += arg0->unk058;
    arg0->pos.vy += arg0->unk05A;
    arg0->pos.vz += arg0->unk05C;
    if (effectStepCounter(arg0)) {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A4D04(EffectEntity *entity) {
}

static s32 func_801A4D0C(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A4ADC, func_801A4C1C, func_801A4C58, func_801A4D04 };

    handlers[entity->pc](entity);
    func_801A3978(entity, entity->unk06E);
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

void func_801A4DC4(EffectEntity *entity) {
    effectSlotAnchor0(entity, &entity->pos);
    entity->pos.vy -= 0x300;
    effectScatter(entity, 0x180);
    entity->unk04C = &D_801A5FA4;
    entity->unk052 = 7;
    entity->unk054 = -0x200;
    entity->flags |= EFFECT_FLAG_DONE;
    entity->pc++;
}

void func_801A4E3C(EffectEntity *entity) {
    entity->unk068--;
    if (entity->unk068 <= 0) {
        entity->flags &= ~EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

static void func_801A4E78(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A4EC0(EffectEntity *entity) {
}

static s32 func_801A4EC8(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A4DC4, func_801A4E3C, func_801A4E78, func_801A4EC0 };

    handlers[entity->pc](entity);
    func_801A3978(entity, entity->unk06E);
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

INCLUDE_ASM("asm/ovl/effect_026/nonmatchings/effect_026_3978", func_801A4F80);

INCLUDE_ASM("asm/ovl/effect_026/nonmatchings/effect_026_3978", func_801A50EC);

void func_801A53DC(EffectEntity *arg0) {
    func_801A53DC_arg0 *view = (func_801A53DC_arg0 *)arg0;
    BattleEffectSlot *slot = &D_800EF2D0[arg0->unk02D];

    if (slot->unk074->unk0 != 6) {
        func_800C2AB0(slot, 0x1A);
        slot->facing = (slot->facing + 0x800) & 0xFFF;
        arg0->unk030.vx = (view->unk48.vx - slot->pos.vx) / FUNC_801A53DC_COUNT;
        arg0->unk030.vz = (view->unk48.vz - slot->pos.vz) / FUNC_801A53DC_COUNT;
        arg0->unk05C = FUNC_801A53DC_COUNT;
        arg0->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_026/nonmatchings/effect_026_3978", func_801A54C0);

void func_801A5644(EffectEntity *entity) {
}

static s32 func_801A564C(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A4F80, func_801A50EC, func_801A53DC,
                                  func_801A54C0, func_801A5644 };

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

INCLUDE_ASM("asm/ovl/effect_026/nonmatchings/effect_026_3978", func_801A56FC);

static void func_801A5868(EffectEntity *entity) {
    effectSlotAnchor0(entity, &entity->pos);
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_026/nonmatchings/effect_026_3978", func_801A58A4);

void func_801A59DC(EffectEntity *entity) {
    if (entity->unk024 >= 0x1F) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A5A10(void) {
}

INCLUDE_ASM("asm/ovl/effect_026/nonmatchings/effect_026_3978", func_801A5A18);

static void func_801A5BA8(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A5BBC(EffectEntity *entity) {
    s32 i;

    for (i = 0; i < entity->unk05A; i++) {
        effectSpawnTask(&D_801C7EE4, func_801A5A18, 0x58, entity);
        entity->unk02B++;
    }
    entity->pc++;
}

static void func_801A5C50(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A5C64(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A5C94(EffectEntity *arg0) {
}

s32 func_801A5C9C(EffectEntity *arg0) {
    EffectHandler handlers[5] = {
        func_801A5BA8, func_801A5BBC, func_801A5C50, func_801A5C64,
        func_801A5C94
    };

    if (arg0->unk05C & 0x1) {
        g_effectPrimCursor = D_801C7C9C;
    } else {
        g_effectPrimCursor = D_801C7CA0;
    }
    effectCacheAnimSlotAnchors(arg0);
    handlers[arg0->pc](arg0);
    arg0->unk05E = func_800B2B68(&D_801C7EE4);
    arg0->unk05E += func_800B2B68(&D_801C96F4);
    arg0->unk05E += func_800B2B68(&D_801D1A44);
    arg0->unk05E += func_800B2B68(&D_801D4484);
    arg0->unk05E += func_800B2B68(&D_801D4514);
    arg0->unk05C++;
    arg0->unk024++;
    if (arg0->flags & EFFECT_FLAG_STOP) {
        if (arg0->wait != 0) {
            return 0;
        }
        effectReleaseWait(arg0);
        return 2;
    }
    return 0;
}
