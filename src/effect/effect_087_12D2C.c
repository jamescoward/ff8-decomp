/**
 * @file effect_087_12D2C.c
 * @brief Angelo Strike
 */
#include "common.h"
#include "effect/effect_087_12D2C.h"
#include "effect/effect_087_ED38.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "battle/bc_object11.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_087_1F20.h"
#include "effect/effect_087_DB98.h"
#include "effect/lib/func_801A520C.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "battle/bc_object16.h"
#include "battle/bc_object14.h"
#include "battle/bc_object10.h"
#include "effect/effect_087.h"
#include "effect/lib/common.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/rotz.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "battle/bc_object12.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "effect/lib/step.h"
#include "psxsdk/libc.h"
#include "effect/lib/rot.h"
#include "battle/bc_object1.h"
#include "battle/bc_object12b.h"
#include "effect/lib/particle.h"
#include "effect/effect_087_5150.h"
#include "effect/effect_087_6550.h"
#include "effect/lib/func_801A29E8.h"

extern func_801B16DC_arg0 D_801E8528;

extern func_801B16DC_arg0 D_801E84A0;

void func_801B3F48(EffectEntity *entity);

void func_801B3E64(EffectEntity *entity);

void func_801B3E38(EffectEntity *entity);

void func_801B3D98(EffectEntity *entity);

void func_801B3A7C(EffectEntity *entity);

extern func_801B16DC_arg0 D_801E8130;

extern func_801B16DC_arg0 D_801E8178;

extern func_801B16DC_arg0 D_801E81C0;

extern func_801B16DC_arg0 D_801E8208;

extern func_801B16DC_arg0 D_801E8250;

extern func_801B16DC_arg0 D_801E8298;

extern func_801B16DC_arg0 D_801E8318;

extern func_801B16DC_arg0 D_801E83A8;

extern func_801B16DC_arg0 D_801E8360;

extern func_801B16DC_arg0 D_801E83F0;

extern func_801B16DC_arg0 D_801E8438;

extern s32 D_801B6FD0[];

extern s32 D_801B9E08[];

extern s32 D_801BA140[];

extern s16 D_801E8570[];

extern s16 D_801E857C[];

void func_801B2D2C(EffectEntity *entity) {
    SVECTOR delta;
    BattleEffectSlot *target = func_800B36E8(&D_800EF2D0[entity->unk02D]);

    effectZeroWords(D_801B6958, sizeof(D_801B6958_Struct));
    D_801B6958->unk8 = target->pos;
    D_801B6958->unk0 = D_800EF2D0[entity->unk02C].pos;
    delta.vx = D_801B6958->unk8.vx - D_801B6958->unk0.vx;
    delta.vz = D_801B6958->unk8.vz - D_801B6958->unk0.vz;
    D_801B6958->unk4A = (ratan2(delta.vx, delta.vz) + 2048) & 0xFFF;
    D_801B6958->unk4E = target->unk026;
}

void func_801B2E60(EffectEntity *entity) {
    func_801B16AC();
    D_801E3218->unkE8 = D_800EF2D0[entity->unk02C].facing;
    entity->pc++;
}

void func_801B2ED0(EffectEntity *entity) {
    func_801B1190();
    if (func_801A0374(1) != 0) {
        func_801B16DC(&D_801E8130, &D_801B6958->unk0, 0);
        entity->pc++;
    }
}

void func_801B2F2C(EffectEntity *entity) {
    if (D_801E979C == 0 && func_801B1190() == 1) {
        func_801B16DC(&D_801E8178, &D_801B6958->unk0, 0);
        entity->pc++;
    }
}

void func_801B2F94(EffectEntity *entity) {
    func_801B235C_arg0 *task;

    if (D_801E979C == 0 && func_801B1190() == 1) {
        task = D_801B6958->unk18;
        if (rand() & 1) {
            func_801B16DC(&D_801E81C0, &task->parts.unk148, 0);
        } else {
            func_801B16DC(&D_801E8208, &task->parts.unk148, 0);
        }
        entity->pc++;
    }
}

void func_801B302C(EffectEntity *entity) {
    func_801B235C_arg0 *task;

    if (func_801B1190() == 1) {
        task = D_801B6958->unk18;
        if (D_801B6958->unk4E < 4096) {
            func_801B16DC(&D_801E8250, &task->parts.unk148, 0);
        } else {
            func_801B16DC(&D_801E8298, &task->parts.unk148, 0);
        }
        entity->pc++;
    }
}

void func_801B30A8(EffectEntity *entity) {
    func_801B235C_arg0 *task;

    if (func_801B1190() == 1) {
        task = D_801B6958->unk18;
        if (D_801B6958->unk4E < 4096) {
            func_801B16DC(&D_801E8318, &task->parts.unk148, 0);
        } else {
            func_801B16DC(&D_801E83A8, &task->parts.unk148, 0);
        }
        entity->pc++;
    }
}

void func_801B3124(EffectEntity *entity) {
    func_801B235C_arg0 *task;

    if (func_801B1190() == 1) {
        task = D_801B6958->unk18;
        if (D_801B6958->unk4E < 4096) {
            func_801B16DC(&D_801E8360, &task->parts.unk148, 0);
        }
        entity->pc++;
    }
}

void func_801B3194(EffectEntity *entity) {
    SVECTOR pos;

    if (func_801B1190() == 1) {
        pos = D_801B6958->unk18->parts.unk148;
        pos.vy = 0;
        if (D_801B6958->unk4E < 4096) {
            func_801B16DC(&D_801E83F0, &pos, 0);
        } else {
            func_801B16DC(&D_801E8438, &pos, 0);
        }
        entity->pc++;
    }
}

void func_801B323C(EffectEntity *entity) {
    if (func_801B1190() == 1) {
        func_801B16DC(&D_801E84A0, &D_801B6958->unk0, 0);
        entity->pc++;
    }
}

void func_801B3294(EffectEntity *entity) {
    if (func_801B1190() == 1) {
        func_801B16DC(&D_801E8528, &D_801B6958->unk0, 0);
        entity->pc++;
    }
}

static void func_801B32EC(EffectEntity *entity) {
    if (func_801B1190() == 1) {
        entity->pc++;
    }
}

void func_801B3330(EffectEntity *entity) {
    if (func_801A0374(3) != 0) {
        entity->pc++;
    }
}

void func_801B3374(EffectEntity *entity) {
    func_801B16D4();
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B33B4(EffectEntity *entity) {
}

s32 func_801B33BC(EffectEntity *entity) {
    EffectHandler handlers[14] = {
        func_801B2E60, func_801B2ED0, func_801B2F2C, func_801B2F94, func_801B302C, func_801B30A8, func_801B3124,
        func_801B3194, func_801B323C, func_801B3294, func_801B32EC, func_801B3330, func_801B3374, func_801B33B4
    };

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

void func_801B3488(EffectEntity *entity) {
    func_801B35AC_task *task = (func_801B35AC_task *)entity;

    task->unk0.unk4C = D_801B6FD0;
    task->unk0.unk30.vy = 4096;
    task->unk0.unk30.vx = 2048;
    task->unk0.unk30.vz = 2048;
    task->unk0.unk52 = -512;
    task->unk0.unk50 = ONE;
    func_800B3960(task->unk8C, FUNC_800B3960_UNK_F1, 0, &task->unk0.unk1C);
    task->unk0.unk1C.vy = 0;
    task->unk0.pc++;
}

void func_801B34FC(EffectEntity *arg0) {
    arg0->unk050 -= 0x200;
    if (arg0->unk050 <= 0) {
        arg0->unk050 = 0;
        arg0->pc++;
    }
}

void func_801B3530(EffectEntity *entity) {
    if (entity->unk024 >= 10) {
        entity->pc++;
    }
}

void func_801B355C(EffectEntity *entity) {
    entity->unk050 += 512;
    if (entity->unk050 >= ONE) {
        entity->unk050 = ONE;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B35A4(EffectEntity *entity) {
}

s32 func_801B35AC(EffectEntity *entity) {
    func_801B35AC_task *task = (func_801B35AC_task *)entity;
    EffectHandler handlers[5] = { func_801B3488, func_801B34FC, func_801B3530, func_801B355C, func_801B35A4 };
    SVECTOR pos;

    handlers[entity->pc](entity);
    task->unk0.unk44.vy = (task->unk0.unk44.vy + 256) & 0xFFF;
    func_800B3960(task->unk8C, 29, 0, &pos);
    task->unk0.unk30.vy = -pos.vy;
    func_801A5150(&task->unk0);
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

void func_801B3694(EffectEntity *entity) {
    func_801B35AC_task *task = (func_801B35AC_task *)entity;

    task->unk0.unk4C = rand() & 1 ? D_801B9A70 : D_801B9E08;
    task->unk0.unk30.vy = task->unk0.unk30.vx = task->unk0.unk30.vz = rand() % 4095 + 256;
    task->unk96 = -(rand() & 0x3F) - 64;
    task->unk0.pc++;
}

void func_801B373C(EffectEntity *entity) {
    if (entity->unk024 >= 0x19) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B3770(EffectEntity *entity) {
}

s32 func_801B3778(EffectEntity *entity) {
    func_801B35AC_task *task = (func_801B35AC_task *)entity;
    EffectHandler handlers[3] = { func_801B3694, func_801B373C, func_801B3770 };

    handlers[entity->pc](entity);
    task->unk0.unk44.vx = (task->unk0.unk44.vx + task->unk96) & 0xFFF;
    task->unk7C.vy += 512;
    task->unk0.unk1C.vx += task->unk7C.vx / 16;
    task->unk0.unk1C.vy += task->unk7C.vy / 16;
    task->unk0.unk1C.vz += task->unk7C.vz / 16;
    func_801A5150(&task->unk0);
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

void func_801B3894(EffectEntity *entity) {
    func_801B35AC_task *task = (func_801B35AC_task *)entity;

    task->unk0.unk4C = D_801BA140;
    task->unk0.unk30.vy = task->unk0.unk30.vx = task->unk0.unk30.vz = rand() % 2047 + 2048;
    task->unk96 = -(rand() & 0x3F) - 64;
    task->unk0.pc++;
}

void func_801B3924(EffectEntity *entity) {
    if (entity->unk024 >= 0x10) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B3958(EffectEntity *entity) {
}

s32 func_801B3960(EffectEntity *entity) {
    func_801B35AC_task *task = (func_801B35AC_task *)entity;
    EffectHandler handlers[3] = { func_801B3894, func_801B3924, func_801B3958 };

    handlers[entity->pc](entity);
    task->unk0.unk44.vx = (task->unk0.unk44.vx + task->unk96) & 0xFFF;
    task->unk7C.vy += 1024;
    task->unk0.unk1C.vx += task->unk7C.vx / 16;
    task->unk0.unk1C.vy += task->unk7C.vy / 16;
    task->unk0.unk1C.vz += task->unk7C.vz / 16;
    func_801A5150(&task->unk0);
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

void func_801B3A7C(EffectEntity *entity) {
    func_801B35AC_task *task;
    s32 i;
    s16 count;
    s16 angle;
    s16 dist;

    if (entity->unk024 >= 6) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
        return;
    }
    count = D_801E8570[entity->unk024];
    for (i = 0; i < count; i++) {
        angle = rand() & 0xFFF;
        dist = rand() & 0x3FF;
        dist += 256;
        task = effectSpawnTask(&D_801EFACC, func_801B3778, sizeof(func_801B35AC_task), entity);
        task->unk0.unk1C = entity->pos;
        task->unk0.unk1C.vx += rsin(angle) * dist / 4096;
        task->unk0.unk1C.vz += rcos(angle) * dist / 4096;
        dist = rand() & 0x3FF;
        dist += 768;
        task->unk7C.vy = -3584 - (rand() & 0xFFF);
        task->unk7C.vx = rsin(angle) * dist / 4096;
        task->unk7C.vz = rcos(angle) * dist / 4096;
        task->unk0.unk44.vy = angle;
    }
    count = D_801E857C[entity->unk024];
    for (i = 0; i < count; i++) {
        angle = rand() & 0xFFF;
        dist = rand() & 0x3FF;
        dist += 256;
        task = effectSpawnTask(&D_801EFACC, func_801B3960, sizeof(func_801B35AC_task), entity);
        task->unk0.unk1C = entity->pos;
        task->unk0.unk1C.vx += rsin(angle) * dist / 4096;
        task->unk0.unk1C.vz += rcos(angle) * dist / 4096;
        dist = rand() & 0x3FF;
        dist += 768;
        task->unk7C.vy = -4096 - (rand() & 0xFFF);
        task->unk7C.vx = rsin(angle) * dist / 4096;
        task->unk7C.vz = rcos(angle) * dist / 4096;
        task->unk0.unk44.vy = angle;
    }
}

void func_801B3D98(EffectEntity *entity) {
}

s32 func_801B3DA0(EffectEntity *entity) {
    EffectHandler handlers[2] = { func_801B3A7C, func_801B3D98 };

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

void func_801B3E38(EffectEntity *entity) {
    entity->unk04C = &D_801B6D48;
    entity->unk056 = -0x40;
    entity->unk052 = 7;
    entity->pc++;
}

void func_801B3E64(EffectEntity *entity) {
    func_801B3E64_task *task = (func_801B3E64_task *)entity;

    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
    task->unk78.vy += task->unk82;
    task->unk78.vx -= task->unk78.vx / 8;
    task->unk78.vz -= task->unk78.vz / 8;
    entity->pos.vx += task->unk78.vx / 16;
    entity->pos.vy += task->unk78.vy / 16;
    entity->pos.vz += task->unk78.vz / 16;
}

void func_801B3F48(EffectEntity *entity) {
}

s32 func_801B3F50(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B3E38, func_801B3E64, func_801B3F48 };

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
