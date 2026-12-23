/**
 * @file effect_004_3A14.c
 * @brief Double
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/common.h"
#include "effect/lib/entity.h"
#include "effect/effect_004_3A14.h"

void func_801A5740(EffectEntity *arg0);

static void func_801A5710(EffectEntity *entity);

static void func_801A56C0(EffectEntity *entity);

static void func_801A5668(EffectEntity *entity);

static void func_801A5654(EffectEntity *entity);

void func_801A534C(EffectEntity *arg0);

void func_801A5300(EffectEntity *arg0);

void func_801A52BC(EffectEntity *arg0);

void func_801A5278(EffectEntity *arg0);

void func_801A5234(EffectEntity *entity);

void func_801A51F0(EffectEntity *entity);

s32 func_801A551C(EffectEntity *entity);

s32 func_801A5354(EffectEntity *entity);

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A3A14);

void func_801A3B20(EffectEntity *entity, BattleSpriteAnim *anim,
                   CVECTOR *colour) {
    MATRIX m;
    void **head;
    BattleSpritePrim *prim;

    if (entity->flags & EFFECT_FLAG_DONE) {
        return;
    }
    effectMatrixIdentity(&m);
    effectMatrixRotX(&m, 0x400);
    m.t[0] = entity->pos.vx;
    m.t[1] = 0;
    m.t[2] = entity->pos.vz;
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &g_effectPrimCursor;
    prim->anim = anim;
    prim->frame = 0;
    prim->flags = BATTLE_SPRITE_FLAG_COLOUR;
    prim->colour = *colour;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
}

static void func_801A3C10(EffectEntity *entity) {
    entity->unk050++;
    if (entity->unk052 < entity->unk050) {
        entity->unk050 = 0;
    }
}

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A3C40);

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A3CD4);

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A3DB0);

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A3E54);

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A3F40);

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A418C);

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A426C);

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A42B0);

void func_801A42FC(void) {
}

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A4304);

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A43D4);

void func_801A4424(void) {
}

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A442C);

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A44EC);

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A453C);

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A4570);

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A45A4);

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A461C);

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A464C);

void func_801A46A4(void) {
}

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A46AC);

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A4910);

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A4948);

void func_801A49C4(void) {
}

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A49CC);

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A4B24);

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A4B6C);

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A4B9C);

void func_801A4BF8(void) {
}

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A4C00);

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A4DB4);

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A4DD4);

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A4DF4);

static void func_801A4E14(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A4E28);

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A4E48);

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A4E68);

void func_801A4E84(void) {
}

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A4E8C);

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A4FB0);

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A50C4);

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A51F0);

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A5234);

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A5278);

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A52BC);

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A5300);

void func_801A534C(EffectEntity *arg0) {
}

s32 func_801A5354(EffectEntity *arg0) {
    EffectHandler handlers[6] = {
        func_801A51F0, func_801A5234, func_801A5278, func_801A52BC,
        func_801A5300, func_801A534C
    };

    handlers[arg0->pc](arg0);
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

static void func_801A540C(EffectEntity *entity) {
    effectSpawnTask(&D_801CA4D4, func_801A5354, 0x40, entity);
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A545C);

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A54B0);

void func_801A5514(void) {
}

INCLUDE_ASM("asm/ovl/effect_004/nonmatchings/effect_004_3A14", func_801A551C);

static void func_801A5654(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A5668(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801C9AC4, func_801A551C, 0x5C, entity);
    entity->pc++;
}

static void func_801A56C0(EffectEntity *entity) {
    if (entity->unk063 != 0) {
        return;
    }
    if (entity->unk02A < entity->unk058) {
        entity->unk02A++;
        entity->pc--;
    } else {
        entity->pc++;
    }
}

static void func_801A5710(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A5740(EffectEntity *arg0) {
}

s32 func_801A5748(EffectEntity *arg0) {
    EffectHandler handlers[5] = {
        func_801A5654, func_801A5668, func_801A56C0, func_801A5710,
        func_801A5740
    };

    if (arg0->unk05C & 0x1) {
        g_effectPrimCursor = D_801C9868;
    } else {
        g_effectPrimCursor = D_801C986C;
    }
    effectCacheAnimSlotAnchors(arg0);
    handlers[arg0->pc](arg0);
    arg0->unk05E = func_800B2B68(&D_801C9AC4);
    arg0->unk05E += func_800B2B68(&D_801CA4D4);
    arg0->unk05E += func_800B2B68(&D_801CF624);
    arg0->unk05E += func_800B2B68(&D_801D4A94);
    arg0->unk05E += func_800B2B68(&D_801C9854);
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
