/**
 * @file effect_013_4AD4.c
 * @brief Dark Mist/Poison Mist
 */
#include "common.h"
#include "psxsdk/libc.h"
#include "effect/effect_013_4AD4.h"
#include "effect.h"
#include "effect/lib/step.h"
#include "effect/effect_013_0BBC.h"
#include "effect/lib/entity.h"
#include "effect/lib/sprite.h"
#include "effect/effect_013_49E0.h"
#include "effect/effect_013_4570.h"
#include "effect/lib/common.h"

void func_801A5CE0(EffectEntity *entity);

void func_801A5BCC(EffectEntity *entity);

void func_801A59AC(EffectEntity *entity);

void func_801A61F8(EffectEntity *arg0);

void func_801A6170(EffectEntity *arg0);

void func_801A6144(EffectEntity *entity);

void func_801A60FC(EffectEntity *arg0);

static void func_801A604C(EffectEntity *arg0);

void func_801A58FC(EffectEntity *entity);

void func_801A5838(EffectEntity *entity);

void func_801A5670(EffectEntity *entity);

void func_801A55C0(EffectEntity *entity);

static void func_801A5578(EffectEntity *entity);

void func_801A5494(EffectEntity *entity);

void func_801A53E4(EffectEntity *entity);

static void func_801A539C(EffectEntity *entity);

void func_801A5294(EffectEntity *entity);

void func_801A51E4(EffectEntity *entity);

void func_801A5158(EffectEntity *entity);

void func_801A4FFC(EffectEntity *entity);

void func_801A6848(EffectEntity *entity);

static void func_801A67D0(EffectEntity *entity);

static void func_801A6770(EffectEntity *entity);

static void func_801A6720(EffectEntity *entity);

void func_801A5FA4(EffectEntity *entity);

void func_801A5F70(EffectEntity *entity);

void func_801A5ED8(EffectEntity *entity);

void func_801A5E30(EffectEntity *entity);

void func_801A5DFC(EffectEntity *entity);

void func_801A5D90(EffectEntity *entity);

s32 func_801A6850(EffectEntity *entity);

s32 func_801A64E8(EffectEntity *entity);

s32 func_801A4C14(EffectEntity *entity);

s32 func_801A6200(EffectEntity *arg0);

// The spawned script uses 0x62 as a halfword where EffectEntity has a byte array.
typedef struct {
    /** 0x00 */ u8 pad0[0x62];
    /** 0x62 */ u16 unk62;
} func_801A5D90_arg0;

// This script uses 0x60 as a halfword where EffectEntity has a byte array.
typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR pos;
    /** 0x24 */ s16 unk024;
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 wait;
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad2A[0x58 - 0x2A];
    /** 0x58 */ s16 unk058;
    /** 0x5A */ s16 unk05A;
    /** 0x5C */ s16 unk05C;
    /** 0x5E */ u8 pad5E[2];
    /** 0x60 */ s16 unk060;
    /** 0x62 */ s16 unk062;
    /** 0x64 */ s16 unk064;
    /** 0x66 */ s16 unk066;
} func_801A5158_arg0;

static void func_801A4AD4(EffectEntity *entity) {
    entity->unk050++;
    if (entity->unk052 < entity->unk050) {
        entity->unk050 = 0;
    }
}

void func_801A4B04(EffectEntity *entity) {
    func_801A4570_arg0 *arg0 = (func_801A4570_arg0 *)entity;

    arg0->unk54 = 0x1000;
    arg0->unk56 = 0x1000;
    arg0->unk30.vx = 0x1000;
    arg0->unk30.vy = 0x1000;
    arg0->unk30.vz = 0x1000;
    arg0->unk40.r = 0;
    arg0->unk40.g = 0;
    arg0->unk40.b = 0;
    arg0->unk4C = D_801A8910;
    arg0->pc++;
}

void func_801A4B48(EffectEntity *entity) {
    func_801A4570_arg0 *arg0 = (func_801A4570_arg0 *)entity;

    arg0->unk54 -= 0x400;
    arg0->unk56 -= 0x200;
    if (arg0->unk54 <= 0) {
        arg0->unk54 = 0;
        arg0->unk56 = 0x800;
        arg0->pc++;
    }
}

void func_801A4B8C(EffectEntity *entity) {
    if (entity->unk024 >= 12) {
        entity->pc++;
    }
}

void func_801A4BB8(EffectEntity *entity) {
    func_801A4570_arg0 *arg0 = (func_801A4570_arg0 *)entity;

    arg0->unk54 += 0x200;
    arg0->unk56 += 0x100;
    if (arg0->unk54 >= 0x1000) {
        arg0->unk54 = 0x1000;
        arg0->unk56 = 0x1000;
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A4C0C(EffectEntity *entity) {
}

s32 func_801A4C14(EffectEntity *entity) {
    func_801A4570_arg0 *arg0 = (func_801A4570_arg0 *)entity;
    EffectHandler handlers[5] = { func_801A4B04, func_801A4B48, func_801A4B8C, func_801A4BB8, func_801A4C0C };
    BattleEffectSlot *slot = &D_800EF2D0[entity->animSet->slot];

    arg0->unk44.vy = slot->facing;
    arg0->unk44.vx = 0x100;
    func_800B3960(slot, 0xF0, 0x400, &entity->pos);
    handlers[entity->pc](entity);
    arg0->unk44.vz = (arg0->unk44.vz - 0x20) & 0xFFF;
    func_801A4690(arg0->unk4C);
    entity->unk058 = (entity->unk058 + 0x80) & 0xFFF;
    func_801A482C(D_801A7268, arg0->unk4C, entity->unk058);
    arg0->unk30.vx = 0x1000;
    arg0->unk30.vy = 0x1000;
    arg0->unk30.vz = 0x1000;
    arg0->unk50 = arg0->unk54;
    func_801A4570(arg0);
    arg0->unk30.vx = 0x2000;
    arg0->unk30.vy = 0x2000;
    arg0->unk30.vz = 0xC00;
    arg0->unk50 = arg0->unk56;
    func_801A4570(arg0);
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

void func_801A4D88(EffectEntity *entity) {
    func_801A4570_arg0 *arg0 = (func_801A4570_arg0 *)entity;
    BattleEffectSlot *slot = &D_800EF2D0[entity->animSet->slot];

    arg0->unk44.vy = slot->facing;
    arg0->unk44.vx = 0x100;
    entity->unk05A = 0x400;
    entity->unk05E = 0x2C0;
    entity->unk05C = 0x800;
    entity->unk050 = 0;
    arg0->unk40.r = 0;
    arg0->unk40.g = 0;
    arg0->unk40.b = 0;
    arg0->unk30.vx = 0;
    arg0->unk30.vy = 0;
    arg0->unk30.vz = 0;
    arg0->unk4C = D_801A9FB8;
    func_800B3960(slot, 0xF0, entity->unk05A, &entity->pos);
    entity->pc++;
}

void func_801A4E44(EffectEntity *entity) {
    entity->unk050 += entity->unk05E;
    if (entity->unk050 >= 0x1000) {
        entity->unk050 = 0x1000;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
    entity->unk05E -= 0x40;
    if (entity->unk05E < 0x40) {
        entity->unk05E = 0x40;
    }
}

void func_801A4EB8(EffectEntity *entity) {
}

static s32 func_801A4EC0(EffectEntity *entity) {
    func_801A4570_arg0 *arg0 = (func_801A4570_arg0 *)entity;
    EffectHandler handlers[3] = { func_801A4D88, func_801A4E44, func_801A4EB8 };
    BattleEffectSlot *slot = &D_800EF2D0[entity->animSet->slot];

    handlers[entity->pc](entity);
    arg0->unk30.vx += entity->unk05C;
    arg0->unk30.vy += entity->unk05C;
    arg0->unk30.vz += entity->unk05C;
    entity->unk05C -= 0x80;
    if (entity->unk05C < 0) {
        entity->unk05C = 0;
    }
    entity->unk05A += 0x400;
    func_800B3960(slot, 0xF0, entity->unk05A, &entity->pos);
    func_801A4570(arg0);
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

void func_801A4FFC(EffectEntity *entity) {
    func_801A5158_arg0 *arg0 = (func_801A5158_arg0 *)entity;
    s16 last;
    s16 steps;

    last = 23;
    steps = 20 - arg0->unk062;
    arg0->unk060 = steps;
    entity->unk04C = &D_801A6D90;
    entity->unk052 = last;
    entity->unk050 = last - steps;
    entity->unk054 = -0x200;
    effectSlotAnchor0(entity, &entity->pos);
    arg0->unk058 = D_801D36D0[arg0->unk062].vx / arg0->unk060;
    arg0->unk05A = D_801D36D0[arg0->unk062].vy / arg0->unk060;
    arg0->unk05C = D_801D36D0[arg0->unk062].vz / arg0->unk060;
    entity->pc++;
}

void func_801A5158(EffectEntity *entity) {
    func_801A5158_arg0 *arg0 = (func_801A5158_arg0 *)entity;

    arg0->pos.vx += arg0->unk058;
    arg0->pos.vy += arg0->unk05A;
    arg0->pos.vz += arg0->unk05C;
    effectStepCounter(entity);
    if (arg0->unk024 > arg0->unk060) {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A51E4(EffectEntity *entity) {
}

static s32 func_801A51EC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A4FFC, func_801A5158, func_801A51E4 };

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

void func_801A5294(EffectEntity *entity) {
    entity->unk04C = &D_801A700C;
    entity->unk052 = 8;
    entity->unk054 = 0;
    effectSlotAnchor0(entity, &entity->pos);
    entity->pos.vx += rand() % 768 - 0x180;
    entity->pos.vz += rand() % 768 - 0x180;
    entity->pos.vy += rand() % 768 - 0x380;
    entity->pc++;
}

static void func_801A539C(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A53E4(EffectEntity *entity) {
}

static s32 func_801A53EC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A5294, func_801A539C, func_801A53E4 };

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

void func_801A5494(EffectEntity *entity) {
    s32 roll;
    s16 base;

    entity->unk04C = &D_801A7118;
    entity->unk052 = 9;
    entity->unk054 = 0;
    effectSlotAnchor0(entity, &entity->pos);
    roll = rand();
    base = entity->pos.vx - 0x100;
    entity->pos.vx = base + roll % 512;
    roll = rand();
    base = entity->pos.vz - 0x100;
    entity->pos.vz = base + roll % 512;
    roll = rand();
    base = entity->pos.vy - 0x300;
    entity->pos.vy = base + roll % 512;
    entity->pc++;
}

static void func_801A5578(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A55C0(EffectEntity *entity) {
}

static s32 func_801A55C8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A5494, func_801A5578, func_801A55C0 };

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

void func_801A5670(EffectEntity *entity) {
    func_801A5158_arg0 *arg0 = (func_801A5158_arg0 *)entity;

    entity->unk04C = &D_801A6D90;
    entity->unk052 = 23;
    entity->unk054 = 0;
    effectSlotAnchor0(entity, (SVECTOR *)&arg0->unk058);
    arg0->unk05A += -0xC0 - (rand() & 0xFF);
    arg0->unk066 = 0;
    arg0->unk058 -= arg0->pos.vx;
    arg0->unk05C -= arg0->pos.vz;
    arg0->unk05A -= arg0->pos.vy;
    arg0->unk064 = arg0->pos.vy;
    arg0->unk058 /= 12;
    arg0->unk05A /= 12;
    arg0->unk05C /= 12;
    if (arg0->unk062 != 0) {
        arg0->pos.vx += arg0->unk058 / 2;
        arg0->unk064 += arg0->unk05A / 2;
        arg0->pos.vz += arg0->unk05C / 2;
        arg0->pos.vy = arg0->unk064 + rsin(arg0->unk066) / 16;
        arg0->unk066 = (arg0->unk066 + 0x155) & 0xFFF;
    }
    entity->pc++;
}

void func_801A5838(EffectEntity *entity) {
    func_801A5158_arg0 *arg0 = (func_801A5158_arg0 *)entity;

    entity->unk054 -= 0x20;
    arg0->pos.vx += arg0->unk058;
    arg0->unk064 += arg0->unk05A;
    arg0->pos.vz += arg0->unk05C;
    arg0->pos.vy = arg0->unk064 + rsin(arg0->unk066) / 16;
    arg0->unk066 = (arg0->unk066 + 0x155) & 0xFFF;
    effectStepCounter(entity);
    if (entity->unk024 >= 12) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A58FC(EffectEntity *entity) {
}

static s32 func_801A5904(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A5670, func_801A5838, func_801A58FC };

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

void func_801A59AC(EffectEntity *entity) {
    func_801A5158_arg0 *arg0 = (func_801A5158_arg0 *)entity;

    entity->unk04C = &D_801A7228;
    entity->unk048[0] = 0x80;
    entity->unk048[1] = 0x80;
    entity->unk048[2] = 0x80;
    entity->unk052 = 1;
    entity->unk054 = 0;
    effectSlotAnchor0(entity, (SVECTOR *)&arg0->unk058);
    arg0->unk05A += -0xC0 - (rand() & 0xFF);
    arg0->unk058 += 0x100 - (rand() & 0x1FF);
    arg0->unk05A += 0x100 - (rand() & 0x1FF);
    arg0->unk05C += 0x100 - (rand() & 0x1FF);
    arg0->unk066 = 0;
    arg0->unk058 -= arg0->pos.vx;
    arg0->unk05A -= arg0->pos.vy;
    arg0->unk05C -= arg0->pos.vz;
    arg0->unk064 = arg0->pos.vy;
    arg0->unk058 /= 12;
    arg0->unk05A /= 12;
    arg0->unk05C /= 12;
    if (arg0->unk062 != 0) {
        arg0->pos.vx += arg0->unk058 / 2;
        arg0->unk064 += arg0->unk05A / 2;
        arg0->pos.vz += arg0->unk05C / 2;
        arg0->pos.vy = arg0->unk064 + rsin(arg0->unk066) / 16;
        arg0->unk066 = (arg0->unk066 + 0x15) & 0xFFF;
    }
    entity->pc++;
}

void func_801A5BCC(EffectEntity *entity) {
    func_801A5158_arg0 *arg0 = (func_801A5158_arg0 *)entity;

    entity->unk054 -= 0x30;
    arg0->pos.vx += arg0->unk058;
    arg0->unk064 += arg0->unk05A;
    arg0->pos.vz += arg0->unk05C;
    arg0->pos.vy = arg0->unk064 + rsin(arg0->unk066) / 16;
    arg0->unk066 = (arg0->unk066 + 0x155) & 0xFFF;
    func_801A4AD4(entity);
    if (entity->unk024 >= 4) {
        entity->unk048[0] -= 0x10;
        entity->unk048[1] -= 0x10;
        entity->unk048[2] -= 0x10;
        if (entity->unk048[0] == 0) {
            entity->unk048[0] = 0x10;
            entity->unk048[1] = 0x10;
            entity->unk048[2] = 0x10;
        }
    }
    if (entity->unk024 >= 12) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A5CE0(EffectEntity *entity) {
}

static s32 func_801A5CE8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A59AC, func_801A5BCC, func_801A5CE0 };

    handlers[entity->pc](entity);
    func_801A49E0(entity);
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

void func_801A5D90(EffectEntity *entity) {
    func_801A5D90_arg0 *task;

    if (entity->unk024 < 17) {
        task = (func_801A5D90_arg0 *)effectSpawnTask(&D_801D8960, func_801A53EC, 0x68, entity);
        task->unk62 = entity->unk024;
    } else {
        entity->pc++;
    }
}

void func_801A5DFC(EffectEntity *entity) {
    if (entity->unk024 >= 0x11) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A5E30(EffectEntity *entity) {
}

static s32 func_801A5E38(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A5D90, func_801A5DFC, func_801A5E30 };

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

void func_801A5ED8(EffectEntity *entity) {
    func_801A5D90_arg0 *task;

    if (entity->unk024 < 9) {
        effectSpawnTask(&D_801D8960, func_801A55C8, 0x68, entity);
        task = (func_801A5D90_arg0 *)effectSpawnTask(&D_801D8960, func_801A55C8, 0x68, entity);
        task->unk62 = entity->unk024;
    } else {
        entity->pc++;
    }
}

void func_801A5F70(EffectEntity *entity) {
    if (entity->unk024 >= 0x11) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A5FA4(EffectEntity *entity) {
}

static s32 func_801A5FAC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A5ED8, func_801A5F70, func_801A5FA4 };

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

static void func_801A604C(EffectEntity *arg0) {
    BattleEffectSlot *slot = &D_800EF2D0[arg0->unk02D];

    func_801A10D8(&D_801DE760, &D_801DA8E0, &D_801D8970, D_801D89A0, slot, arg0->unk02D);
    arg0->flags |= EFFECT_FLAG_UNK08;
    slot->flags |= BATTLE_SLOT_FLAG_UNK04;
    arg0->pc++;
}

void func_801A60FC(EffectEntity *arg0) {
    EffectRender *render = &D_801DE760;

    render->unk0CE += 0x200;
    if (render->unk0CE >= 0x1000) {
        render->unk0CE = 0x1000;
        arg0->pc++;
    }
}

void func_801A6144(EffectEntity *entity) {
    if (entity->unk024 >= 28) {
        entity->pc++;
    }
}

void func_801A6170(EffectEntity *arg0) {
    EffectRender *render = &D_801DE760;
    BattleEffectSlot *slot;
    EffectModel *model;

    render->unk0CE -= 0x100;
    if (render->unk0CE > 0) {
        return;
    }
    arg0->flags &= ~EFFECT_FLAG_UNK08;
    slot = &D_800EF2D0[arg0->unk02D];
    model = arg0->unk010;
    slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
    model->unk063 = 0;
    arg0->flags |= EFFECT_FLAG_STOP;
    arg0->pc++;
}

void func_801A61F8(EffectEntity *arg0) {
}

s32 func_801A6200(EffectEntity *arg0) {
    EffectHandler handlers[5] = {
        func_801A604C, func_801A60FC, func_801A6144, func_801A6170,
        func_801A61F8
    };
    EffectRender *render = &D_801DE760;

    handlers[arg0->pc](arg0);
    render->unk0CC = (render->unk0CC + 160) & 0xFFF;
    if (arg0->flags & EFFECT_FLAG_UNK08) {
        func_801A19D0(render);
    }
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

void func_801A62EC(EffectEntity *arg0) {
    func_801A5D90_arg0 *task;

    if (arg0->unk024 < 10) {
        task = (func_801A5D90_arg0 *)effectSpawnTask(&D_801D8960, func_801A51EC, 0x68, arg0);
        task->unk62 = arg0->unk024;
    } else {
        arg0->pc++;
        arg0->flags |= EFFECT_FLAG_STOP;
    }
}

void func_801A6360(EffectEntity *entity) {
}

static s32 func_801A6368(EffectEntity *entity) {
    EffectHandler handlers[2] = { func_801A62EC, func_801A6360 };
    BattleEffectSlot *slot = &D_800EF2D0[entity->animSet->slot];

    func_800B3960(slot, 0xF0, 0x400, &entity->pos);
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

static void func_801A6438(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A644C(EffectEntity *entity) {
    if (entity->unk024 >= 0x10) {
        effectSpawnTask(&D_801D3D50, func_801A6200, 0x30, entity);
        entity->pc++;
    }
}

void func_801A64AC(EffectEntity *entity) {
    if (entity->unk024 >= 0x1F) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A64E0(EffectEntity *entity) {
}

s32 func_801A64E8(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A6438, func_801A644C, func_801A64AC, func_801A64E0 };
    func_801A5D90_arg0 *task;

    func_800B3960(&D_800EF2D0[entity->animSet->slot], 0xF0, 0x400, &entity->pos);
    handlers[entity->pc](entity);
    if (entity->unk024 == 0) {
        effectSpawnTask(&D_801D4C60, func_801A4EC0, 0x60, entity);
    }
    if (entity->unk024 < 13) {
        task = (func_801A5D90_arg0 *)effectSpawnTask(&D_801D8960, func_801A5904, 0x68, entity);
        task->unk62 = 0;
        task = (func_801A5D90_arg0 *)effectSpawnTask(&D_801D8960, func_801A5904, 0x68, entity);
        task->unk62 = 1;
        task = (func_801A5D90_arg0 *)effectSpawnTask(&D_801D8960, func_801A5CE8, 0x68, entity);
        task->unk62 = 0;
        task = (func_801A5D90_arg0 *)effectSpawnTask(&D_801D8960, func_801A5CE8, 0x68, entity);
        task->unk62 = 1;
    }
    if (entity->unk024 == 16 || entity->unk024 == 23) {
        effectSpawnTask(&D_801D3D50, func_801A6368, 0x30, entity);
    }
    if (entity->unk024 == 16) {
        effectSpawnTask(&D_801D3D50, func_801A5E38, 0x30, entity);
    }
    if (entity->unk024 == 30) {
        effectSpawnTask(&D_801D3D50, func_801A5FAC, 0x30, entity);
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

static void func_801A6720(EffectEntity *entity) {
    effectSpawnTask(&D_801D4C60, func_801A4C14, 0x60, entity);
    entity->pc++;
}

static void func_801A6770(EffectEntity *entity) {
    if (entity->unk024 >= 0x19) {
        effectSpawnTask(&D_801D3D50, func_801A64E8, 0x30, entity);
        entity->pc++;
    }
}

static void func_801A67D0(EffectEntity *entity) {
    if (entity->unk024 >= 0x46) {
        func_800BFE1C(entity->animSet->anims[entity->unk02A].parts);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A6848(EffectEntity *entity) {
}

s32 func_801A6850(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A6720, func_801A6770, func_801A67D0,
                                  func_801A6848 };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
    handlers[entity->pc](entity);
    if (entity->unk024 == 0) {
        func_800C4764(D_801A6C28, 0, 0x80);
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

static void func_801A692C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A6940(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D3980, func_801A6850, 0x58, entity);
    entity->pc++;
}

static void func_801A6998(EffectEntity *entity) {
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

static void func_801A69E8(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A6A18(EffectEntity *entity) {
}

s32 func_801A6A20(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A692C, func_801A6940, func_801A6998, func_801A69E8, func_801A6A18 };

    if (entity->unk05C & 1) {
        g_effectPrimCursor = D_801D3738;
    } else {
        g_effectPrimCursor = D_801D373C;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    entity->unk05E = func_800B2B68(&D_801D3980);
    entity->unk05E += func_800B2B68(&D_801D3D50);
    entity->unk05E += func_800B2B68(&D_801D8960);
    entity->unk05E += func_800B2B68(&D_801D4C60);
    entity->unk05C++;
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
