/**
 * @file effect_083_C1D4.c
 * @brief Absorbed into time...
 */
#include "common.h"
#include "effect/effect_083_C1D4.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "effect/effect_083_B25C.h"

static void func_801ACDF4(SVECTOR *arg0);

static s32 func_801AF19C(EffectEntity *entity);

void func_801AF194(EffectEntity *entity);

void func_801AF16C(EffectEntity *entity);

void func_801AF12C(EffectEntity *entity);

void func_801AF0AC(EffectEntity *entity);

void func_801AF058(EffectEntity *entity);

void func_801AD2F4(EffectEntity *entity);

static void func_801AD298(EffectEntity *entity);

void func_801AD26C(EffectEntity *entity);

static void func_801AD210(EffectEntity *entity);

static void func_801AD1C4(EffectEntity *entity);

#define EFFECT_TINT_STEP 0x100

void func_801AC278(EffectEntity *entity);

void func_801AC230(EffectEntity *entity);

static void func_801AC1D4(EffectEntity *entity);

static void func_801AC1D4(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;

    if (entity->unk024 >= script->stopFrame) {

        ((void (*)())effectDrawScriptStart)();
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801AC230(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AC278(EffectEntity *entity) {
}

static s32 func_801AC280(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AC1D4, func_801AC230, func_801AC278 };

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

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AC320);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AC494);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AC518);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AC5B0);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AC648);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AC678);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AC700);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AC7C0);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AC7F4);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AC890);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AC8F0);

static void func_801ACB94(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801ACBAC);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801ACCBC);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801ACD9C);

static void func_801ACDF4(SVECTOR *arg0) {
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

static void func_801ACF84(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801ACDF4(&pos);
}

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801ACFBC);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AD0D0);

static void func_801AD1C4(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx = 0;
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint->b = 0;
        tint->g = 0;
        tint->r = 0;
        tint++;
    }
    entity->pc++;
}

static void func_801AD210(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx += 0x200;
    if (entity->pos.vx >= 0x800) {
        entity->pos.vx = 0x800;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AD26C);

static void func_801AD298(EffectEntity *entity) {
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

void func_801AD2F4(EffectEntity *entity) {
}

static s32 func_801AD2FC(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AD1C4, func_801AD210, func_801AD26C,
                                  func_801AD298, func_801AD2F4 };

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

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AD3AC);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AD44C);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AD47C);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AE4BC);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AE6E4);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AE7B4);

void func_801AE878(void) {
}

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AE880);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AE93C);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AE9F4);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AEA80);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AEAD0);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AEB1C);

void func_801AEBA0(void) {
}

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AEBA8);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AED40);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AED80);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AEDC4);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AEE18);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AEE54);

static void func_801AEE98(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AEEB4(void) {
}

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AEEBC);

void func_801AEF88(void) {
}

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AEF90);

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AF058);

void func_801AF0AC(EffectEntity *entity) {
    if (D_801AF7C8->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

void func_801AF12C(EffectEntity *entity) {
    if (entity->wait == 0 || D_801AF7C8->unk4C == 1) {
        entity->pc++;
    }
}

void func_801AF16C(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AF194(EffectEntity *entity) {
}

static s32 func_801AF19C(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AF058, func_801AF0AC, func_801AF12C,
                                  func_801AF16C, func_801AF194 };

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

static void func_801AF25C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF270(EffectEntity *entity) {
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AF284);

static void func_801AF2F8(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801DB2A4, func_801AF19C, 0x58, entity);
    entity->pc++;
}

static void func_801AF350(EffectEntity *entity) {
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

static void func_801AF3B0(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AF3C4(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AF3EC(EffectEntity *entity) {
    func_800B2FF8(D_801AFD2C, &entity->unk060[2]);
    entity->pc++;
}

static void func_801AF430(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801AF458(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AF474(void) {
}

INCLUDE_ASM("asm/ovl/effect_083/nonmatchings/effect_083_C1D4", func_801AF47C);
