#include "common.h"
#include "effect/effect_088_13988.h"
#include "effect/effect_088_ED4C.h"
#include "effect.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/entity.h"
#include "battle/bc_object11.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_088_DBAC.h"
#include "effect/lib/func_801A520C.h"
#include "effect/effect_088_588C.h"
#include "effect/lib/pose.h"
#include "effect/lib/common.h"
#include "effect/effect_088.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/tables.h"
#include "battle/bc_object12.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "psxsdk/libc.h"
#include "effect/lib/step.h"

void func_801B559C(EffectEntity *entity);

void func_801B5550(EffectEntity *entity);

void func_801B550C(EffectEntity *entity);

static void func_801B54D4(EffectEntity *entity);

void func_801B5488(EffectEntity *entity);

void func_801B542C(EffectEntity *entity);

void func_801B53F0(EffectEntity *entity);

void func_801B539C(EffectEntity *entity);

void func_801B5340(EffectEntity *entity);

void func_801B52EC(EffectEntity *entity);

void func_801B52A8(EffectEntity *entity);

void func_801B5274(EffectEntity *entity);

static void func_801B5230(EffectEntity *entity);

void func_801B51E4(EffectEntity *entity);

void func_801B5164(EffectEntity *entity);

s32 func_801B55A4(EffectEntity *entity);

typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 wait;
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad2A[0x78 - 0x2A];
    /** 0x78 */ SVECTOR unk78;
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x90 - 0x84];
} func_801B3DCC_task;

void func_801B5C84(EffectEntity *entity);

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1

static s32 func_801B59B0(EffectEntity *entity);

void func_801B4258(EffectEntity *entity);

void func_801B41E0(EffectEntity *entity);

void func_801B40D4(EffectEntity *entity);

void func_801B3EB0(EffectEntity *entity);

void func_801B3DCC(EffectEntity *entity);

void func_801B3DA0(EffectEntity *entity);

void func_801B59A8(EffectEntity *entity);

void func_801B5980(EffectEntity *entity);

void func_801B5940(EffectEntity *entity);

void func_801B5864(EffectEntity *entity);

void func_801B57EC(EffectEntity *entity);

void func_801B3988(func_801B231C_arg0 *arg0, s16 arg1) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    func_801B37F4_task *task;
    MATRIX m;
    SVECTOR unused; // never used, but the stack frame only matches the original with it
    s32 count;
    s32 i;

    count = 2;
    if (arg1 < 4) {
        count = 4;
    }
    for (i = 0; i < count; i++) {
        task = effectSpawnTask(&D_801EBED4, func_801B38E0, sizeof(func_801B37F4_task), &arg0->entity);
        switch (arg1) {
        case 0:
            func_800B3960(slot, 30, 0, &task->unk1C);
            break;
        case 1:
            func_800B3960(slot, 33, 0, &task->unk1C);
            break;
        case 2:
        case 4:
            func_800B3960(slot, 28, 0, &task->unk1C);
            break;
        case 3:
        case 5:
            func_800B3960(slot, 29, 0, &task->unk1C);
            break;
        }
        if (arg1 < 4) {
            task->unk1C.vx += (rand() & 0xFF) - 128;
            task->unk1C.vz += (rand() & 0xFF) - 128;
            task->unk1C.vy = 0;
            effectMatrixIdentity(&m);
            effectMatrixRotY(&m, ((rand() & 0x3FF) - 512) & 0xFFF);
            task->unk82 = -(rand() % 96);
            task->unk78.vx = 0;
            task->unk78.vy = 0;
            task->unk78.vz = (rand() & 0xFFF) + 512;
        } else {
            task->unk1C.vx += (rand() & 0x7F) - 64;
            task->unk1C.vz += (rand() & 0x7F) - 64;
            task->unk1C.vy = (task->unk1C.vy * ((rand() & 0x3F) | 0xC0)) / 256;
            effectMatrixIdentity(&m);
            effectMatrixRotY(&m, ((rand() & 0x3FF) - 512) & 0xFFF);
            task->unk82 = -(rand() % 96);
            task->unk78.vx = 0;
            task->unk78.vy = 0;
            task->unk78.vz = 0;
        }
        ApplyMatrixSV(&m, &task->unk78, &task->unk78);
    }
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_13988", func_801B3C2C);

void func_801B3DA0(EffectEntity *entity) {
    entity->unk04C = &D_801B66E4;
    entity->unk056 = -0x40;
    entity->unk052 = 7;
    entity->pc++;
}

void func_801B3DCC(EffectEntity *entity) {
    func_801B3DCC_task *task = (func_801B3DCC_task *)entity;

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

void func_801B3EB0(EffectEntity *entity) {
}

static s32 func_801B3EB8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B3DA0, func_801B3DCC, func_801B3EB0 };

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

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_13988", func_801B3F60);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_13988", func_801B40D4);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_13988", func_801B41E0);

void func_801B4258(EffectEntity *entity) {
}

static s32 func_801B4260(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B40D4, func_801B41E0, func_801B4258 };

    handlers[entity->pc](entity);
    func_801A59E4(entity);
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

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_13988", func_801B4308);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_13988", func_801B4378);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_13988", func_801B43D4);

void func_801B4424(func_801B231C_arg0 *arg0) {
    func_801B2410(&arg0->entity);
    if (arg0->entity.unk136 >= 20) {
        func_801B23DC(&arg0->entity, 2);
        arg0->entity.pc++;
    }
}

void func_801B4478(func_801B231C_arg0 *arg0) {
    if (func_801B24AC(&arg0->entity) == 1) {
        func_801B23DC(&arg0->entity, 5);
        arg0->entity.pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_13988", func_801B44C4);

void func_801B4514(func_801B231C_arg0 *arg0) {
    func_801B2410(&arg0->entity);
    if (arg0->entity.unk136 >= 6) {
        func_801B23DC(&arg0->entity, 3);
        arg0->entity.pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_13988", func_801B4568);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_13988", func_801B45B8);

void func_801B4610(EffectEntity *entity) {
    if (func_801B24AC(entity) == 1) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_13988", func_801B4654);

void func_801B46A0(void) {
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_13988", func_801B46A8);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_13988", func_801B4798);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_13988", func_801B4880);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_13988", func_801B4904);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_13988", func_801B49A4);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_13988", func_801B4A48);

void func_801B4AC8(func_801B231C_arg0 *arg0) {
    if (func_801B24AC(&arg0->entity) == 1) {
        func_801B23DC(&arg0->entity, 8);
        arg0->entity.pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_13988", func_801B4B14);

void func_801B4B90(func_801B231C_arg0 *arg0) {
    func_801B2410(&arg0->entity);
    if (--arg0->parts.unk134 <= 0) {
        arg0->entity.pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_13988", func_801B4BE4);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_13988", func_801B4C40);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_13988", func_801B4CB8);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_13988", func_801B4D20);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_13988", func_801B4D70);

void func_801B4E30(func_801B231C_arg0 *arg0) {
    if (func_801B24AC(&arg0->entity) == 1) {
        func_801B23DC(&arg0->entity, 6);
        arg0->entity.pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_13988", func_801B4E7C);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_13988", func_801B4ECC);

void func_801B4F28(void) {
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_13988", func_801B4F30);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_13988", func_801B5164);

void func_801B51E4(EffectEntity *entity) {
    if (func_801A0354(1) != 0) {
        func_801A04C4();
        entity->pc++;
    }
}

static void func_801B5230(EffectEntity *entity) {
    if (func_801B04D8() == 1) {
        entity->pc++;
    }
}

void func_801B5274(EffectEntity *entity) {
    if (D_801E8B80->unk166 == 0) {
        entity->pc++;
    }
}

void func_801B52A8(EffectEntity *entity) {
    if (func_801A028C(2) != 0) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_13988", func_801B52EC);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_13988", func_801B5340);

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_13988", func_801B539C);

void func_801B53F0(EffectEntity *entity) {
    if (D_801B614C->unk46 >= 35) {
        D_801B614C->unk48 = 1;
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_13988", func_801B542C);

void func_801B5488(EffectEntity *entity) {
    if (func_801A0354(5) != 0) {
        func_801A052C();
        entity->pc++;
    }
}

static void func_801B54D4(EffectEntity *entity) {
    if (D_801B614C->unk46 >= 20) {
        entity->pc++;
    }
}

void func_801B550C(EffectEntity *entity) {
    if (func_801A028C(6) != 0) {
        entity->pc++;
    }
}

void func_801B5550(EffectEntity *entity) {
    if (func_801A0354(6) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B559C(EffectEntity *entity) {
}

s32 func_801B55A4(EffectEntity *entity) {
    EffectHandler handlers[15] = {
        func_801B5164, func_801B51E4, func_801B5230, func_801B5274, func_801B52A8,
        func_801B52EC, func_801B5340, func_801B539C, func_801B53F0, func_801B542C,
        func_801B5488, func_801B54D4, func_801B550C, func_801B5550, func_801B559C
    };

    func_801A02D0(entity);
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

void func_801B5680(EffectEntity *entity) {
}

INCLUDE_ASM("asm/ovl/effect_088/nonmatchings/effect_088_13988", func_801B5688);

void func_801B57EC(EffectEntity *entity) {
    func_801B2CEC(entity);
    func_801B052C();
    effectSpawnTask(&D_801E8BF4, func_801B0950, 48, entity);
    effectSpawnTask(&D_801E8D44, func_801B55A4, 72, entity);
    entity->pc++;
}

void func_801B5864(EffectEntity *entity) {
    s32 i;

    if (D_801B614C->unk48 == 1) {
        for (i = 0; i < entity->animSet->anims[entity->unk02A].unk010; i++) {
            func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[i]);
        }
        entity->pc++;
    }
}

void func_801B5940(EffectEntity *entity) {
    if (entity->wait == 0 || D_801B614C->unk4C == 1) {
        entity->pc++;
    }
}

void func_801B5980(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B59A8(EffectEntity *entity) {
}

static s32 func_801B59B0(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801B57EC, func_801B5864, func_801B5940,
                                  func_801B5980, func_801B59A8 };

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

static void func_801B5A70(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B5A84(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B5A98(EffectEntity *entity) {
    if (entity->wait == 0) {
        g_effectEmitterBank = (EffectEmitter *)D_801E8A04;
        D_801E8A04 += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801E8A04;
        D_801E8A04 += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

static void func_801B5B08(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801E9D04, func_801B59B0, 0x58, entity);
    entity->pc++;
}

static void func_801B5B60(EffectEntity *entity) {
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

static void func_801B5BC0(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B5BD4(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801B5BFC(EffectEntity *entity) {
    func_800B2FF8(D_801B7148, &entity->unk060[2]);
    entity->pc++;
}

static void func_801B5C40(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801B5C68(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B5C84(EffectEntity *entity) {
}

s32 func_801B5C8C(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801B5A70, func_801B5A84, func_801B5A98, func_801B5B08, func_801B5B60,
        func_801B5BC0, func_801B5BD4, func_801B5BFC, func_801B5C40, func_801B5C68,
        func_801B5C84
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801E9AAC;
        D_801E9AA8 = (s32)D_801E9AB4;
    } else {
        g_effectPrimCursor = D_801E9AB0;
        D_801E9AA8 = (s32)D_801E9AB8;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801E9D04);
    entity->unk05E += func_800B2B68(&D_801E8D44);
    entity->unk05E += func_800B2B68(&D_801E8BF4);
    entity->unk05E += func_800B2B68(&D_801EF274);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801EBED4);
    entity->unk05E += func_800B2B68(&D_801EEFA4);
    entity->unk05E += func_800B2B68(&D_801EFFE4);
    entity->unk05E += func_800B2B68(&D_801E8FD4);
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
