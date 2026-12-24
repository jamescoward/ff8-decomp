/**
 * @file effect_084_F7AC.c
 * @brief Angel Wing
 */
#include "common.h"
#include "effect/effect_084_F7AC.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "effect/effect_084_D6C8.h"
#include "effect/lib/common.h"

void func_801B1C50(SVECTOR *arg0);

static s32 func_801B4794(EffectEntity *entity);

void func_801B3AB0(EffectEntity *entity);

void func_801B3A4C(EffectEntity *entity);

void func_801B3A00(EffectEntity *entity);

void func_801B3998(EffectEntity *entity);

void func_801B478C(EffectEntity *entity);

void func_801B4764(EffectEntity *entity);

void func_801B4724(EffectEntity *entity);

void func_801B46A4(EffectEntity *entity);

void func_801B4650(EffectEntity *entity);

void func_801B10D4(EffectEntity *entity);

void func_801B108C(EffectEntity *entity);

static void func_801B1030(EffectEntity *entity);

void func_801AFF74(EffectEntity *entity);

void func_801AFF14(EffectEntity *entity);

void func_801AFE5C(EffectEntity *entity);

void func_801AFDB4(EffectEntity *entity);

void func_801AFD6C(EffectEntity *entity);

void func_801AFCC0(EffectEntity *entity);

void func_801AFC18(EffectEntity *entity);

void func_801AFBBC(EffectEntity *entity);

void func_801AFAE4(EffectEntity *entity);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801AF7AC);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801AF824);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801AF954);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801AFA80);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801AFAE4);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801AFBBC);

void func_801AFC18(EffectEntity *entity) {
}

static s32 func_801AFC20(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AFAE4, func_801AFBBC, func_801AFC18 };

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

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801AFCC0);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801AFD6C);

void func_801AFDB4(EffectEntity *entity) {
}

static s32 func_801AFDBC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AFCC0, func_801AFD6C, func_801AFDB4 };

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

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801AFE5C);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801AFF14);

void func_801AFF74(EffectEntity *entity) {
}

static s32 func_801AFF7C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AFE5C, func_801AFF14, func_801AFF74 };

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

static void func_801B001C(SVECTOR *arg0) {
    MATRIX unused;
    DVECTOR sxy;
    u32 *ot = D_800FA5E8->ot;
    LINE_F2 *line;

    gte_SetTransMatrix(&D_800F02C8);
    gte_SetRotMatrix(&D_800F02C8);
    gte_ldv0(arg0);
    gte_rtps();
    gte_stsxy(&sxy);
    line = g_effectPrimCursor;
    setLineF2(line);
    setRGB0(line, 0, 255, 0);
    setXY2(line, sxy.vx - 8, sxy.vy - 8, sxy.vx + 8, sxy.vy + 8);
    AddPrim(ot, line);
    line++;
    setLineF2(line);
    setRGB0(line, 0, 255, 0);
    setXY2(line, sxy.vx + 8, sxy.vy - 8, sxy.vx - 8, sxy.vy + 8);
    AddPrim(ot, line);
    line++;
    g_effectPrimCursor = line;
}

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B01AC);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B03DC);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B08F8);

void func_801B0920(void) {
}

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B0928);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B0CE4);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B0D80);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B0E78);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B0F08);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B0FA8);

static void func_801B1030(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801B108C(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B10D4(EffectEntity *entity) {
}

static s32 func_801B10DC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B1030, func_801B108C, func_801B10D4 };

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

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B117C);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B12F0);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B1374);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B140C);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B14A4);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B14D4);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B155C);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B161C);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B1650);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B16EC);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B174C);

static void func_801B19F0(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B1A08);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B1B18);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B1BF8);

void func_801B1C50(SVECTOR *arg0) {
    MATRIX unused;
    DVECTOR sxy;
    u32 *ot = D_800FA5E8->ot;
    LINE_F2 *line;

    gte_SetTransMatrix(&D_800F02C8);
    gte_SetRotMatrix(&D_800F02C8);
    gte_ldv0(arg0);
    gte_rtps();
    gte_stsxy(&sxy);
    line = g_effectPrimCursor;
    setLineF2(line);
    setRGB0(line, 0, 255, 0);
    setXY2(line, sxy.vx - 8, sxy.vy - 8, sxy.vx + 8, sxy.vy + 8);
    AddPrim(ot, line);
    line++;
    setLineF2(line);
    setRGB0(line, 0, 255, 0);
    setXY2(line, sxy.vx + 8, sxy.vy - 8, sxy.vx - 8, sxy.vy + 8);
    AddPrim(ot, line);
    line++;
    g_effectPrimCursor = line;
}

static void func_801B1DE0(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801B1C50(&pos);
}

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B1E18);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B1F2C);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B2044);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B207C);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B20D4);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B212C);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B2188);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B21E4);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B223C);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B2298);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B22E0);

void func_801B2320(void) {
}

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B2328);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B23F4);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B2494);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B2CE0);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B2F2C);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B2F80);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B3068);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B3134);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B31F8);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B3244);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B3290);

void func_801B3314(void) {
}

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B331C);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B3430);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B36B4);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B3998);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B3A00);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B3A4C);

void func_801B3AB0(EffectEntity *entity) {
}

static s32 func_801B3AB8(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801B3998, func_801B3A00, func_801B3A4C,
                                  func_801B3AB0 };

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

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B3B64);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B3B80);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B3BD8);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B3C0C);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B3C50);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B3C84);

void func_801B3CCC(void) {
}

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B3CD4);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B3DD4);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B3DF0);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B3E64);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B3E98);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B3EE4);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B3F30);

void func_801B3F78(void) {
}

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B3F80);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B404C);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B40B0);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B40F4);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B4144);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B417C);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B41C0);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B4204);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B423C);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B4280);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B42C4);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B42FC);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B4340);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B4390);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B43C8);

static void func_801B4418(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B4434(void) {
}

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B443C);

void func_801B4500(void) {
}

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B4508);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B4650);

void func_801B46A4(EffectEntity *entity) {
    if (D_801B4E68->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

void func_801B4724(EffectEntity *entity) {
    if (entity->wait == 0 || D_801B4E68->unk4C == 1) {
        entity->pc++;
    }
}

void func_801B4764(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B478C(EffectEntity *entity) {
}

static s32 func_801B4794(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801B4650, func_801B46A4, func_801B4724,
                                  func_801B4764, func_801B478C };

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

static void func_801B4854(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B4868(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B487C);

static void func_801B48E8(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801E4B6C, func_801B4794, 0x58, entity);
    entity->pc++;
}

static void func_801B4940(EffectEntity *entity) {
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

static void func_801B49A0(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B49B4(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801B49DC(EffectEntity *entity) {
    func_800B2FF8(D_801B5B88, &entity->unk060[2]);
    entity->pc++;
}

static void func_801B4A20(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801B4A48(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B4A64(void) {
}

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_F7AC", func_801B4A6C);
