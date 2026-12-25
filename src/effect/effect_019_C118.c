/**
 * @file effect_019_C118.c
 * @brief Raldo Ball
 */
#include "common.h"
#include "effect/effect_019_C118.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/common.h"
#include "effect/lib/step.h"

void func_801AC2CC(SVECTOR *arg0);

static s32 func_801AEC84(EffectEntity *entity);

void func_801ACE7C(EffectEntity *entity);

void func_801ACB20(EffectEntity *entity);

void func_801AEC7C(EffectEntity *entity);

void func_801AEC54(EffectEntity *entity);

void func_801AEC14(EffectEntity *entity);

void func_801AEB94(EffectEntity *entity);

void func_801AEB40(EffectEntity *entity);

void func_801AC224(EffectEntity *entity);

void func_801AC1DC(EffectEntity *entity);

void func_801AC118(EffectEntity *entity);

void func_801ADE30(EffectEntity *entity, D_801E2340_Struct *arg1);

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_C118", func_801AC118);

void func_801AC1DC(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AC224(EffectEntity *entity) {
}

static s32 func_801AC22C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AC118, func_801AC1DC, func_801AC224 };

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

void func_801AC2CC(SVECTOR *arg0) {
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

static void func_801AC45C(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801AC2CC(&pos);
}

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_C118", func_801AC494);

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_C118", func_801AC5A8);

static void func_801AC6C0(EffectEntity *entity) {
    entity->unk04C = &D_801AF34C;
    entity->unk056 = -0x10;
    entity->unk052 = 9;
    entity->pc++;
}

static void func_801AC6EC(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801AC734(void) {
}

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_C118", func_801AC73C);

static void func_801AC8F0(EffectEntity *entity) {
    entity->unk04C = &D_801AF45C;
    entity->unk056 = -0x10;
    entity->unk052 = 11;
    entity->pc++;
}

static void func_801AC91C(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801AC964(void) {
}

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_C118", func_801AC96C);

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_C118", func_801ACB20);

void func_801ACE7C(EffectEntity *entity) {
}

static s32 func_801ACE84(EffectEntity *entity) {
    EffectHandler handlers[2] = { func_801ACB20, func_801ACE7C };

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

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_C118", func_801ACF1C);

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_C118", func_801ACFD8);

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_C118", func_801AD038);

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_C118", func_801ADB4C);

void func_801ADDB8(EffectEntity *entity, s16 arg1) {
    D_801E2340_Struct *state = &D_801E2340;
    EffectEntity *task = effectSpawnTask(&D_801DB580, func_801ACE84, 0xB8, entity);

    task->unk0B6 = arg1;
    task->pos = state->unk7C;
    task->pos.vy = 0;
}

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_C118", func_801ADE30);

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_C118", func_801ADFA4);

void func_801AE094(EffectEntity *entity) {
    if (entity->unk024 >= 0x1C) {
        func_800C4764(D_801AF240, 0, 0x80);
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_C118", func_801AE0EC);

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_C118", func_801AE260);

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_C118", func_801AE3E4);

void func_801AE544(EffectEntity *entity) {
    func_801ADE30(entity, &D_801E2340);
    D_801E2340.unkA4 -= 0x300;
    if (D_801E2340.unkA4 <= 0) {
        D_801E2340.unkA4 = 0;
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_C118", func_801AE5B0);

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_C118", func_801AE634);

static void func_801AE6B0(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AE6CC(void) {
}

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_C118", func_801AE6D4);

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_C118", func_801AE84C);

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_C118", func_801AE890);

static void func_801AE8D4(EffectEntity *entity) {
    if (D_801AF23C->unk46 >= 4) {
        entity->pc++;
    }
}

static void func_801AE90C(EffectEntity *entity) {
    if (D_801AF23C->unk46 >= 46) {
        entity->pc++;
    }
}

static void func_801AE944(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AE960(void) {
}

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_C118", func_801AE968);

void func_801AEA28(void) {
}

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_C118", func_801AEA30);

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_C118", func_801AEB40);

void func_801AEB94(EffectEntity *entity) {
    if (D_801AF23C->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

void func_801AEC14(EffectEntity *entity) {
    if (entity->wait == 0 || D_801AF23C->unk4C == 1) {
        entity->pc++;
    }
}

void func_801AEC54(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AEC7C(EffectEntity *entity) {
}

static s32 func_801AEC84(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AEB40, func_801AEB94, func_801AEC14,
                                  func_801AEC54, func_801AEC7C };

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

static void func_801AED44(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AED58(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AED6C(EffectEntity *entity) {
    if (entity->wait == 0) {
        g_effectEmitterBank = (EffectEmitter *)D_801D8850;
        D_801D8850 += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801D8850;
        D_801D8850 += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

static void func_801AEDDC(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D9180, func_801AEC84, 0x58, entity);
    entity->pc++;
}

static void func_801AEE34(EffectEntity *entity) {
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

static void func_801AEE94(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AEEA8(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AEED0(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AEEE4(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AEEF8(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AEF14(void) {
}

INCLUDE_ASM("asm/ovl/effect_019/nonmatchings/effect_019_C118", func_801AEF1C);
