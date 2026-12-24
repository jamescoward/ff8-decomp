/**
 * @file effect_091_F4B4.c
 * @brief Angelo Rush
 */
#include "common.h"
#include "effect/effect_091_F4B4.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "effect/effect_091_D51C.h"
#include "effect/effect_091_1F10.h"
#include "effect/lib/func_801A520C.h"
#include "effect/effect_091_5140.h"

static void func_801B05C8(SVECTOR *arg0);

static s32 func_801B1DF4(EffectEntity *entity);

void func_801B0B10(EffectEntity *entity);

void func_801B09E8(EffectEntity *entity);

void func_801B0990(EffectEntity *entity);

void func_801B0CD0(EffectEntity *entity);

void func_801B0BEC(EffectEntity *entity);

void func_801B0BC0(EffectEntity *entity);

void func_801B1DEC(EffectEntity *entity);

void func_801B1DC4(EffectEntity *entity);

void func_801B1D84(EffectEntity *entity);

void func_801B1D04(EffectEntity *entity);

void func_801B1CB0(EffectEntity *entity);

void func_801B1948(EffectEntity *entity);

static void func_801B18EC(EffectEntity *entity);

void func_801B18C0(EffectEntity *entity);

static void func_801B1864(EffectEntity *entity);

void func_801B1804(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

void func_801AFA4C(EffectEntity *entity);

void func_801AFA04(EffectEntity *entity);

static void func_801AF9A8(EffectEntity *entity);

void func_801AF900(EffectEntity *entity);

void func_801AF8A0(EffectEntity *entity);

void func_801AF834(EffectEntity *entity);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801AF4B4);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801AF52C);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801AF65C);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801AF788);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801AF7EC);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801AF834);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801AF8A0);

void func_801AF900(EffectEntity *entity) {
}

static s32 func_801AF908(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AF834, func_801AF8A0, func_801AF900 };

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

static void func_801AF9A8(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801AFA04(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AFA4C(EffectEntity *entity) {
}

static s32 func_801AFA54(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AF9A8, func_801AFA04, func_801AFA4C };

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

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801AFAF4);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801AFC68);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801AFCEC);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801AFD84);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801AFE1C);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801AFE4C);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801AFED4);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801AFF94);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801AFFC8);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B0064);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B00C4);

static void func_801B0368(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B0380);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B0490);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B0570);

static void func_801B05C8(SVECTOR *arg0) {
    MATRIX unused;
    DVECTOR sxy;
    u32 *ot = D_800FA5E8->ot;
    LINE_F2 *line;

    gte_SetTransMatrix(&D_800F02C8);
    gte_SetRotMatrix(&D_800F02C8);
    gte_ldv0(arg0);
    gte_rtps();
    gte_stsxy(&sxy);
    line = (LINE_F2 *)D_800FA5F0;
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
    D_800FA5F0 = (s32)line;
}

static void func_801B0758(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801B05C8(&pos);
}

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B0790);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B08A4);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B0990);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B09E8);

void func_801B0B10(EffectEntity *entity) {
}

static s32 func_801B0B18(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B0990, func_801B09E8, func_801B0B10 };

    handlers[entity->pc](entity);
    func_801A5298(entity);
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

void func_801B0BC0(EffectEntity *entity) {
    entity->unk04C = &D_801B25BC;
    entity->unk056 = -0x40;
    entity->unk052 = 7;
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B0BEC);

void func_801B0CD0(EffectEntity *entity) {
}

static s32 func_801B0CD8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B0BC0, func_801B0BEC, func_801B0CD0 };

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

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B0D80);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B10A0);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B111C);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B1200);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B127C);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B12D0);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B131C);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B1388);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B13D8);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B1434);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B151C);

void func_801B1578(void) {
}

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B1580);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B1804);

static void func_801B1864(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx += 0x100;
    if (entity->pos.vx >= 0x600) {
        entity->pos.vx = 0x600;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B18C0);

static void func_801B18EC(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx -= EFFECT_TINT_STEP;
    if (entity->pos.vx <= 0) {
        entity->pos.vx = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

void func_801B1948(EffectEntity *entity) {
}

static s32 func_801B1950(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801B1804, func_801B1864, func_801B18C0,
                                  func_801B18EC, func_801B1948 };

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

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B1A00);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B1A40);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B1A84);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B1AC8);

void func_801B1B14(void) {
}

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B1B1C);

void func_801B1BD4(void) {
}

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B1BDC);

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B1CB0);

void func_801B1D04(EffectEntity *entity) {
    if (D_801B2454->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

void func_801B1D84(EffectEntity *entity) {
    if (entity->wait == 0 || D_801B2454->unk4C == 1) {
        entity->pc++;
    }
}

void func_801B1DC4(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B1DEC(EffectEntity *entity) {
}

static s32 func_801B1DF4(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801B1CB0, func_801B1D04, func_801B1D84,
                                  func_801B1DC4, func_801B1DEC };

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

static void func_801B1EB4(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B1EC8(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B1EDC);

static void func_801B1F4C(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801DFB98, func_801B1DF4, 0x58, entity);
    entity->pc++;
}

static void func_801B1FA4(EffectEntity *entity) {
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

static void func_801B2004(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B2018(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801B2040(EffectEntity *entity) {
    func_800B2FF8(D_801B2D54, &entity->unk060[2]);
    entity->pc++;
}

static void func_801B2084(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801B20AC(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B20C8(void) {
}

INCLUDE_ASM("asm/ovl/effect_091/nonmatchings/effect_091_F4B4", func_801B20D0);
