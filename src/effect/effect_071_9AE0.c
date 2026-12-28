/**
 * @file effect_071_9AE0.c
 * @brief Laser Eye (Quistis)
 */
#include "common.h"
#include "effect.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object12b.h"
#include "effect/lib/entity.h"
#include "effect/effect_071_9AE0.h"
#include "effect/effect_071_9500.h"
#include "effect/lib/aim.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/common.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/scatter.h"
#include "effect/lib/sprite.h"
#include "effect/lib/step.h"
#include "effect/lib/tables.h"

#define EFFECT_FRAME_ODD 0x1

#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))

void func_801AA768(EffectEntity *entity);

void func_801AA6C4(EffectEntity *entity);

void func_801AA66C(EffectEntity *entity);

static void func_801AA5D4(EffectEntity *entity);

void func_801A9C4C(EffectEntity *entity);

void func_801A9B54(EffectEntity *entity);

void func_801A9AE0(EffectEntity *entity);

s32 func_801AA954(EffectEntity *entity);

s32 func_801AA0A0(EffectEntity *entity);

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ s32 unk4;
} func_801A9CFC_work; /* 0x8 */

void func_801A9AE0(EffectEntity *entity) {
    entity->unk04C = &D_801D4CA8;
    entity->unk052 = 6;
    entity->unk058 = (rand() & 0x3FF) - 0x200;
    entity->unk05A = (rand() & 0x3FF) - 0x200;
    entity->unk05C = (rand() & 0x3FF) - 0x200;
    entity->pc++;
}

void func_801A9B54(EffectEntity *entity) {
    entity->unk058 -= entity->unk058 / 16;
    entity->unk05A -= entity->unk05A / 16;
    entity->unk05C -= entity->unk05C / 16;
    entity->pos.vx += entity->unk058 / 16;
    entity->pos.vy += entity->unk05A / 16;
    entity->pos.vz += entity->unk05C / 16;
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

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

static void func_801A9CFC(func_801A98C4_arg0 *arg0) {
    func_801A9CFC_work *work;
    D_801D68E0_entry *entry;
    EffectEntity *child;
    s32 count;
    s32 i;

    if (arg0->unk24 < 19) {
        g_effectStackTop -= sizeof(func_801A9CFC_work);
        work = (func_801A9CFC_work *)g_effectStackTop;
        entry = &D_801D68E0[arg0->unk24];
        count = entry->unk4;
        for (i = 0; i < count; i++) {
            work->unk4 = entry->unk0 + rand() % entry->unk2;
            work->unk0 = ONE - work->unk4;
            child = effectSpawnTask(&D_801D9318, func_801A9C54, 0x60, (EffectEntity *)arg0);
            gte_lddp(work->unk0);
            gte_ldsv(&arg0->unk74);
            gte_gpf1();
            gte_lddp(work->unk4);
            gte_ldsv(&arg0->unk7C);
            gte_gpl1();
            gte_stsv(&child->pos);
            effectScatter(child, 0x40);
        }
        g_effectStackTop += sizeof(func_801A9CFC_work);
    }
}

void func_801A9EAC(EffectEntity *entity) {
    func_801A98C4_arg0 *arg0 = (func_801A98C4_arg0 *)entity;

    arg0->flags |= EFFECT_FLAG_DONE;
    arg0->unk44.vy = 0x800;
    arg0->pos = arg0->unk74;
    arg0->unk4C = D_801D43D0;
    arg0->unk30.vx = 0x400;
    arg0->unk30.vy = 0x400;
    arg0->unk30.vz = 0x1000;
    arg0->pc++;
}

void func_801A9F10(EffectEntity *entity) {
    func_801A98C4_arg0 *arg0 = (func_801A98C4_arg0 *)entity;

    arg0->unk44.vy = 0x800;
    arg0->pos = arg0->unk74;
    if (arg0->unk24 >= 4) {
        arg0->flags &= ~EFFECT_FLAG_DONE;
        arg0->pc++;
    }
}

void func_801A9F70(EffectEntity *entity) {
    func_801A98C4_arg0 *arg0 = (func_801A98C4_arg0 *)entity;

    arg0->unk44.vy = 0x800;
    arg0->pos = arg0->unk74;
    arg0->unk8C += 0x400;
    if (arg0->unk8C >= ONE) {
        arg0->unk8C = ONE;
        arg0->pc++;
    }
}

void func_801A9FD8(EffectEntity *entity) {
    func_801A98C4_arg0 *arg0 = (func_801A98C4_arg0 *)entity;

    arg0->unk44.vy = 0x800;
    arg0->pos = arg0->unk74;
    if (arg0->unk24 >= 14) {
        arg0->pc++;
    }
}

void func_801AA030(EffectEntity *entity) {
    func_801A98C4_arg0 *arg0 = (func_801A98C4_arg0 *)entity;

    arg0->unk44.vy = 0;
    arg0->pos = arg0->unk7C;
    arg0->unk8C -= 0x800;
    if (arg0->unk8C <= 0) {
        arg0->unk8C = 0;
        arg0->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        arg0->pc++;
    }
}

void func_801AA098(EffectEntity *entity) {
}

s32 func_801AA0A0(EffectEntity *entity) {
    func_801A98C4_arg0 *arg0 = (func_801A98C4_arg0 *)entity;
    EffectHandler handlers[6] = { func_801A9EAC, func_801A9F10, func_801A9F70, func_801A9FD8,
                                  func_801AA030, func_801AA098 };
    SVECTOR up;
    SVECTOR dir;
    SVECTOR offset;
    SVECTOR turned;
    SVECTOR end;
    SVECTOR endTurned;
    SVECTOR groundUp;
    SVECTOR groundDir;
    VECTOR scale;
    MATRIX m;

    if (arg0->unk24 == 0) {
        func_800B3960(&D_800EF2D0[arg0->unk2D], FUNC_800B3960_UNK_F1, 0, &arg0->unk7C);
        offset.vx = arg0->unk90;
        offset.vy = 0;
        offset.vz = 0;
        ApplyMatrixSV(&D_800EF2D0[arg0->animSet->slot].mtx, &offset, &turned);
        arg0->unk7C.vx += turned.vx;
        arg0->unk7C.vy += turned.vy;
        arg0->unk7C.vz += turned.vz;
    }
    func_800B3960(&D_800EF2D0[arg0->animSet->slot], 0xF0, 0, &arg0->unk74);
    offset.vx = arg0->unk90;
    offset.vy = 0;
    offset.vz = 0;
    ApplyMatrixSV(&D_800EF2D0[arg0->animSet->slot].mtx, &offset, &turned);
    arg0->unk74.vx += turned.vx;
    arg0->unk74.vy += turned.vy;
    arg0->unk74.vz += turned.vz;
    up.vx = 0;
    up.vy = ONE;
    up.vz = 0;
    dir.vx = arg0->unk7C.vx - arg0->unk74.vx;
    dir.vy = arg0->unk7C.vy - arg0->unk74.vy;
    dir.vz = arg0->unk7C.vz - arg0->unk74.vz;
    effectMatrixAim(&arg0->unk54, &dir, &up);
    arg0->unk8E = SquareRoot0(dir.vx * dir.vx + dir.vy * dir.vy + dir.vz * dir.vz);
    handlers[arg0->pc](entity);
    effectMatrixRotY(&arg0->unk54, arg0->unk44.vy);
    arg0->unk4C = D_801D43D0;
    arg0->unk30.vz = arg0->unk8C * arg0->unk8E / 4864;
    end.vx = 0;
    end.vy = 0;
    end.vz = -arg0->unk8C * 4864 / ONE - 128;
    ApplyMatrixSV(&arg0->unk54, &end, &endTurned);
    arg0->unk84.vx = arg0->pos.vx + endTurned.vx;
    arg0->unk84.vy = arg0->pos.vy + endTurned.vy;
    arg0->unk84.vz = arg0->pos.vz + endTurned.vz;
    func_801A98C4(arg0, &arg0->unk54);
    groundUp.vx = 0;
    groundUp.vy = ONE;
    groundUp.vz = 0;
    groundDir.vx = arg0->unk7C.vx - arg0->unk74.vx;
    groundDir.vy = 0;
    groundDir.vz = arg0->unk7C.vz - arg0->unk74.vz;
    effectMatrixAim(&arg0->unk54, &groundDir, &groundUp);
    effectMatrixRotY(&arg0->unk54, arg0->unk44.vy);
    arg0->unk8E = SquareRoot0(groundDir.vx * groundDir.vx + groundDir.vy * groundDir.vy + groundDir.vz * groundDir.vz);
    arg0->pos.vy = 0;
    arg0->unk4C = D_801D4B90;
    arg0->unk30.vz = arg0->unk8C * arg0->unk8E / 4864;
    func_801A98C4(arg0, &arg0->unk54);
    if (arg0->unk8C != ONE) {
        scale = arg0->unk30;
        arg0->pos = arg0->unk84;
        arg0->unk4C = D_801D4AE8;
        arg0->unk30.vx = arg0->unk30.vy = arg0->unk30.vz = ONE;
        TransposeMatrix(&D_800F02C8, &m);
        func_801A98C4(arg0, &m);
        arg0->unk30 = scale;
    }
    func_801A9CFC(arg0);
    arg0->unk24++;
    if (arg0->flags & EFFECT_FLAG_STOP) {
        if (arg0->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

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
    func_801A98C4_arg0 *task;

    if (entity->unk024 >= 18) {
        task = effectSpawnTask(&D_801D7C88, func_801AA0A0, sizeof(func_801A98C4_arg0), entity);
        task->unk90 = 0x40;
        task = effectSpawnTask(&D_801D7C88, func_801AA0A0, sizeof(func_801A98C4_arg0), entity);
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

static void func_801AAA38(EffectEntity *entity) {
    if (entity->wait == 0) {
        // both record banks are carved out of the same byte buffer
        g_effectEmitterBank = (EffectEmitter *)D_801D6988;
        D_801D6988 += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801D6988;
        D_801D6988 += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        effectSpawnTask(&D_801D6C18, func_801A95BC, 0x40, entity);
        entity->pc++;
    }
}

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

void func_801AAC54(EffectEntity *entity) {
}

s32 func_801AAC5C(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801AAA10, func_801AAA24, func_801AAA38, func_801AAAC4, func_801AAB1C,
        func_801AAB80, func_801AABE8, func_801AAC10, func_801AAC24, func_801AAC38,
        func_801AAC54
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801D7450;
        D_801D744C = D_801D7458;
    } else {
        g_effectPrimCursor = D_801D7454;
        D_801D744C = D_801D745C;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801D76A8);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801D7C88);
    entity->unk05E += func_800B2B68(&D_801D9318);
    entity->unk05E += func_800B2B68(&D_801D6C18);
    entity->unk05C++;
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait == 0) {
            effectReleaseWait(entity);
            return 2;
        }
    }
    return 0;
}
