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
#include "effect/effect_088_1E44.h"
#include "effect/lib/func_801A520C.h"
#include "effect/effect_088_588C.h"
#include "effect/lib/pose.h"
#include "effect/lib/common.h"
#include "effect/effect_088.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/tables.h"
#include "effect/lib/tint.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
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

// The 0x9C-byte tasks of func_801B4260 start like the record that func_801A588C draws, and keep three numbers after it.
typedef struct {
    /** 0x00 */ func_801A588C_arg0 unk0;
    /** 0x54 */ u8 pad54[0x7C - 0x54];
    /** 0x7C */ s16 unk7C;
    /** 0x7E */ u8 pad7E[0x98 - 0x7E];
    /** 0x98 */ s16 unk98;
    /** 0x9A */ s16 unk9A;
} func_801B40D4_task;

// The 0x40-byte task of func_801A2CC4 keeps a pointer at 0x34, inside a vector of EffectEntity.
typedef struct {
    /** 0x00 */ u8 pad00[0x34];
    /** 0x34 */ EffectTintStep *unk34;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ u8 pad3A[0x40 - 0x3A];
} func_801B4B14_task;

extern EffectTintStep D_801E8988[];

extern u8 D_801B6828[];

extern u8 D_801B6CB8[];

extern u8 D_801B6150[];

extern u8 D_801B633C[];

extern u8 D_801F1B98[];

extern u8 D_801F9FB8[];

extern EffectMesh D_801F0B04;

extern func_800B3B54_arg2 D_801E6D9C;

extern EffectPoseModel D_801F0B24;

extern func_800BB368_out D_801F0104;

extern func_801B231C_arg1 D_801E05F8;

extern func_801B231C_arg1 D_801E6318;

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

void func_801B3C2C(func_801B231C_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    func_801B3DCC_task *task;
    MATRIX m;
    SVECTOR unused; // never used, but the stack frame only matches the original with it
    SVECTOR offset;
    SVECTOR *p;
    s32 angle;
    s32 count;
    s32 i;

    // The match needs the address of the offset and the loop bound in locals, set in this order.
    i = 0;
    p = &offset;
    count = 4;
    for (; i < count; i++) {
        task = effectSpawnTask(&D_801EBED4, func_801B38E0, sizeof(func_801B3DCC_task), &arg0->entity);
        func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &task->unk1C);
        task->unk1C.vy = 0;
        angle = rand() & 0xFFF;
        effectMatrixIdentity(&m);
        effectMatrixRotY(&m, angle);
        offset.vx = 0;
        offset.vy = 0;
        offset.vz = (rand() & 0xFF) + 0x40;
        ApplyMatrixSV(&m, p, p);
        task->unk1C.vx += offset.vx;
        task->unk1C.vz += offset.vz;
        task->unk82 = -(rand() % 96);
        task->unk78.vx = 0;
        task->unk78.vy = 0;
        task->unk78.vz = (rand() & 0x3FF) + 0x200;
        ApplyMatrixSV(&m, &task->unk78, &task->unk78);
    }
}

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

void func_801B3F60(func_801B231C_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    func_801B3DCC_task *task;
    MATRIX m;
    SVECTOR unused; // never used, but the stack frame only matches the original with it
    SVECTOR offset;
    SVECTOR *p;
    s32 angle;
    s32 count;
    s32 i;

    // The match needs the address of the offset and the loop bound in locals, set in this order.
    i = 0;
    p = &offset;
    count = 3;
    for (; i < count; i++) {
        task = effectSpawnTask(&D_801EBED4, func_801B3EB8, sizeof(func_801B3DCC_task), &arg0->entity);
        func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &task->unk1C);
        task->unk1C.vy = 0;
        angle = rand() & 0xFFF;
        effectMatrixIdentity(&m);
        effectMatrixRotY(&m, angle);
        offset.vx = 0;
        offset.vy = 0;
        offset.vz = (rand() & 0xFF) + 0x40;
        ApplyMatrixSV(&m, p, p);
        task->unk1C.vx += offset.vx;
        task->unk1C.vz += offset.vz;
        task->unk82 = -(rand() % 96);
        task->unk78.vx = 0;
        task->unk78.vy = 0;
        task->unk78.vz = (rand() & 0x7FF) + 0x200;
        ApplyMatrixSV(&m, &task->unk78, &task->unk78);
    }
}

void func_801B40D4(EffectEntity *entity) {
    func_801B40D4_task *task = (func_801B40D4_task *)entity;

    switch (task->unk98) {
    case 0:
        task->unk0.unk4C = (s32 *)D_801E8B80->unk144[1];
        task->unk0.unk52 = 0x800;
        task->unk0.unk1C.vz = D_801E05F0->unkE0 * 2;
        break;
    case 1:
        task->unk0.unk4C = (s32 *)D_801B6828;
        task->unk0.unk52 = 0x700;
        task->unk0.unk1C.vx = 0x60;
        task->unk0.unk1C.vy = -0x60;
        task->unk0.unk1C.vz = D_801E05F0->unkE0 * 2;
        task->unk7C = 0x14;
        break;
    case 2:
        task->unk0.unk4C = (s32 *)D_801B6CB8;
        task->unk0.unk52 = 0x600;
        task->unk0.unk1C.vx = -0x60;
        task->unk0.unk1C.vy = 0x60;
        task->unk0.unk1C.vz = D_801E05F0->unkE0 * 2;
        task->unk7C = -0x20;
        break;
    }
    task->unk0.unk30.vy = 0x1000;
    task->unk0.unk30.vx = 0x1000;
    task->unk0.unk30.vz = 0x1000;
    task->unk9A = task->unk0.unk1C.vx * 16;
    task->unk0.pc++;
}

void func_801B41E0(EffectEntity *entity) {
    func_801B40D4_task *task = (func_801B40D4_task *)entity;

    task->unk9A += task->unk7C;
    task->unk0.unk1C.vx = task->unk9A / 16;
    if (func_801A0354(4) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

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

void func_801B4308(func_801B231C_arg0 *arg0) {
    BattleEffectSlot *slot = &D_800EF2D0[arg0->entity.unk02C];

    arg0->entity.flags |= EFFECT_FLAG_DONE;
    arg0->parts.unk30.pos = slot->pos;
    arg0->parts.unk114.vx = arg0->parts.unk114.vy = arg0->parts.unk114.vz = ONE;
    arg0->entity.pc++;
}

void func_801B4378(func_801B231C_arg0 *arg0) {
    if (arg0->entity.unk024 >= 12) {
        arg0->entity.flags &= ~EFFECT_FLAG_DONE;
        func_801B23DC(&arg0->entity, 0);
        arg0->entity.pc++;
    }
}

void func_801B43D4(func_801B231C_arg0 *arg0) {
    if (func_801B24AC(&arg0->entity) == 1) {
        arg0->entity.unk128 = 0;
        func_801B23DC(&arg0->entity, 1);
        arg0->entity.pc++;
    }
}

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

void func_801B44C4(func_801B231C_arg0 *arg0) {
    func_801B2410(&arg0->entity);
    if (func_801A0354(3) != 0) {
        func_801B23DC(&arg0->entity, 5);
        arg0->entity.pc++;
    }
}

void func_801B4514(func_801B231C_arg0 *arg0) {
    func_801B2410(&arg0->entity);
    if (arg0->entity.unk136 >= 6) {
        func_801B23DC(&arg0->entity, 3);
        arg0->entity.pc++;
    }
}

void func_801B4568(func_801B231C_arg0 *arg0) {
    func_801B24AC(&arg0->entity);
    if (func_801A0354(4) != 0) {
        arg0->entity.flags |= EFFECT_FLAG_DONE;
        arg0->entity.pc++;
    }
}

void func_801B45B8(func_801B231C_arg0 *arg0) {
    if (func_801A0354(5) != 0) {
        arg0->entity.flags &= ~EFFECT_FLAG_DONE;
        func_801B23DC(&arg0->entity, 4);
        arg0->entity.pc++;
    }
}

void func_801B4610(func_801B231C_arg0 *arg0) {
    if (func_801B24AC(&arg0->entity) == 1) {
        arg0->entity.pc++;
    }
}

void func_801B4654(func_801B231C_arg0 *arg0) {
    if (func_801B24AC(&arg0->entity) == 1) {
        arg0->entity.flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        arg0->entity.pc++;
    }
}

void func_801B46A0(func_801B231C_arg0 *arg0) {
}

s32 func_801B46A8(func_801B231C_arg0 *arg0) {
    void (*handlers[12])(func_801B231C_arg0 *) = {
        func_801B4308, func_801B4378, func_801B43D4, func_801B4424, func_801B4478, func_801B44C4,
        func_801B4514, func_801B4568, func_801B45B8, func_801B4610, func_801B4654, func_801B46A0
    };
    s32 result; // The match needs the result in a local to keep the address loads in order

    handlers[arg0->entity.pc](arg0);
    if (!(arg0->entity.flags & EFFECT_FLAG_DONE)) {
        result = func_801B250C(arg0, &D_801F0104, (s32)g_effectPrimCursor);
        g_effectPrimCursor = (void *)result;
    }
    arg0->entity.unk024++;
    if (arg0->entity.flags & EFFECT_FLAG_STOP) {
        if (arg0->entity.wait != 0) {
            return 0;
        }
        effectReleaseWait(&arg0->entity);
        return 2;
    }
    return 0;
}

void func_801B4798(func_801B231C_arg0 *arg0) {
    BattleEffectSlot *owner = &D_800EF2D0[arg0->entity.unk02C];
    BattleEffectSlot *slot = &arg0->parts.unk30;

    D_801B614C->unk18 = &arg0->entity;
    func_800B3B54(owner, &D_801F0B04, &D_801E6D9C);
    func_800C2AB0(owner, 1);
    slot->pos = owner->pos;
    slot->pos.vz += 0x1200;
    func_801B23DC(&arg0->entity, 0);
    arg0->entity.unk128 = -0x100;
    arg0->parts.unk114.vx = arg0->parts.unk114.vy = arg0->parts.unk114.vz = ONE;
    arg0->entity.pc++;
}

void func_801B4880(func_801B231C_arg0 *arg0) {
    BattleEffectSlot *slot = &D_800EF2D0[arg0->entity.unk02C];

    func_801B24AC(&arg0->entity);
    if (arg0->entity.unk024 >= 11) {
        func_800C2AB0(slot, 2);
        arg0->entity.pc++;
    }
}

void func_801B4904(func_801B231C_arg0 *arg0) {
    BattleEffectSlot *slot = &D_800EF2D0[arg0->entity.unk02C];

    if (func_801B24AC(&arg0->entity) == 1) {
        arg0->entity.unk128 = 0;
        func_801B23DC(&arg0->entity, 1);
        arg0->parts.unk30.pos = slot->pos;
        arg0->entity.pc++;
    }
}

void func_801B49A4(func_801B231C_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    func_801AFF5C_arg0 *task;

    if (arg0->entity.unk136 == 8) {
        func_800C4764(D_801B6150, 0, 0x80);
    }
    if (func_801B24AC(&arg0->entity) == 1) {
        func_801B23DC(&arg0->entity, 2);
        task = (func_801AFF5C_arg0 *)func_801AFC88(&arg0->entity, func_801B0090, &D_801F0B24, 0xB0, 0, 0);
        task->unk458 = slot;
        arg0->entity.pc++;
    }
}

void func_801B4A48(func_801B231C_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    func_801B35E4_arg0 *task;

    func_801B2410(&arg0->entity);
    if (arg0->entity.unk136 >= 20) {
        func_801B23DC(&arg0->entity, 3);
        task = effectSpawnTask(&D_801EEFA4, func_801B36E4, sizeof(func_801B35E4_arg0), &arg0->entity);
        task->unk8C = slot;
        arg0->entity.pc++;
    }
}

void func_801B4AC8(func_801B231C_arg0 *arg0) {
    if (func_801B24AC(&arg0->entity) == 1) {
        func_801B23DC(&arg0->entity, 8);
        arg0->entity.pc++;
    }
}

void func_801B4B14(func_801B231C_arg0 *arg0) {
    func_801B4B14_task *task;

    func_801B2410(&arg0->entity);
    if (arg0->entity.unk136 >= 6) {
        arg0->parts.unk134 = 9;
        task = effectSpawnTask(&D_801E8FD4, func_801A2CC4, sizeof(func_801B4B14_task), &arg0->entity);
        task->unk34 = D_801E8988;
        task->unk38 = 0;
        arg0->entity.pc++;
    }
}

void func_801B4B90(func_801B231C_arg0 *arg0) {
    func_801B2410(&arg0->entity);
    if (--arg0->parts.unk134 <= 0) {
        arg0->entity.pc++;
    }
}

void func_801B4BE4(func_801B231C_arg0 *arg0) {
    func_801B2410(&arg0->entity);
    if (func_801A028C(3) != 0) {
        func_801B02CC(0);
        arg0->entity.pc++;
        return;
    }
    func_801B02CC(1);
}

void func_801B4C40(func_801B231C_arg0 *arg0) {
    func_801B2410(&arg0->entity);
    if (func_801A0354(3) != 0) {
        func_800C4764(D_801B633C, 1, 0x80);
        func_801B23DC(&arg0->entity, 8);
        arg0->parts.unk13A = 0x800;
        func_801B2264(arg0, 0);
        arg0->entity.pc++;
    }
}

void func_801B4CB8(func_801B231C_arg0 *arg0) {
    func_801B2410(&arg0->entity);
    if (arg0->entity.unk136 >= 6) {
        func_801B23DC(&arg0->entity, 4);
        arg0->parts.unk13A = 0x800;
        func_801B2264(arg0, 0);
        arg0->entity.pc++;
    }
}

void func_801B4D20(func_801B231C_arg0 *arg0) {
    func_801B24AC(&arg0->entity);
    if (func_801A0354(4) != 0) {
        arg0->entity.flags |= EFFECT_FLAG_DONE;
        arg0->entity.pc++;
    }
}

void func_801B4D70(func_801B231C_arg0 *arg0) {
    BattleEffectSlot *slot = &D_800EF2D0[arg0->entity.unk02C];

    if (func_801A0354(5) != 0) {
        arg0->parts.unk13A = 0;
        arg0->entity.flags &= ~EFFECT_FLAG_DONE;
        func_801B2264(arg0, 0);
        func_801B23DC(&arg0->entity, 5);
        func_800C2AB0(slot, 4);
        arg0->parts.unk30.pos = slot->pos;
        arg0->entity.pc++;
    }
}

void func_801B4E30(func_801B231C_arg0 *arg0) {
    if (func_801B24AC(&arg0->entity) == 1) {
        func_801B23DC(&arg0->entity, 6);
        arg0->entity.pc++;
    }
}

void func_801B4E7C(func_801B231C_arg0 *arg0) {
    if (func_801B24AC(&arg0->entity) == 1) {
        func_801B23DC(&arg0->entity, 7);
        arg0->entity.unk128 = 0x100;
        arg0->entity.pc++;
    }
}

void func_801B4ECC(func_801B231C_arg0 *arg0) {
    func_801B2410(&arg0->entity);
    if (arg0->entity.unk136 >= 18) {
        func_801B23DC(&arg0->entity, 3);
        arg0->entity.flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        arg0->entity.pc++;
    }
}

void func_801B4F28(func_801B231C_arg0 *arg0) {
}

s32 func_801B4F30(func_801B231C_arg0 *arg0) {
    BattleEffectSlot *slot;
    BattleEffectSlot *slot2;
    func_800BB368_out *out;
    void (*handlers[17])(func_801B231C_arg0 *) = {
        func_801B4798, func_801B4880, func_801B4904, func_801B49A4, func_801B4A48,
        func_801B4AC8, func_801B4B14, func_801B4B90, func_801B4BE4, func_801B4C40,
        func_801B4CB8, func_801B4D20, func_801B4D70, func_801B4E30, func_801B4E7C,
        func_801B4ECC, func_801B4F28
    };

    handlers[arg0->entity.pc](arg0);
    slot = &arg0->parts.unk30;
    slot->pos.vx += arg0->entity.unk124;
    slot->pos.vy += arg0->entity.unk126;
    slot->pos.vz += arg0->entity.unk128;
    if (!(arg0->entity.flags & EFFECT_FLAG_DONE)) {
        // The match needs the table in a local of its own.
        out = &D_801F0104;
        g_effectPrimCursor = (void *)func_801B250C(arg0, out, (s32)g_effectPrimCursor);
        if (!(arg0->entity.flags & EFFECT_FLAG_DONE)) {
            if (slot->unk060.unk00C.unk0.b == 1) {
                if (slot->unk060.unk00C.unk6 >= 12 && slot->unk060.unk00C.unk6 < 18) {
                    func_801B3C2C(arg0);
                }
            } else if (slot->unk060.unk00C.unk0.b == 3) {
                if (slot->unk060.unk00C.unk6 >= 2 && slot->unk060.unk00C.unk6 < 6) {
                    func_801B3F60(arg0);
                }
            } else if (slot->unk060.unk00C.unk0.b == 5) {
                if (slot->unk060.unk00C.unk6 >= 2 && slot->unk060.unk00C.unk6 < 8) {
                    func_801B3C2C(arg0);
                }
            }
        }
    }
    D_800F1A30 = arg0->parts.unk30.mtx;
    slot2 = &arg0->parts.unk30;
    slot2->mtx.t[0] = slot2->pos.vx;
    slot2->mtx.t[1] = slot2->pos.vy;
    slot2->mtx.t[2] = slot2->pos.vz;
    arg0->entity.unk024++;
    if (arg0->entity.flags & EFFECT_FLAG_STOP) {
        if (arg0->entity.wait != 0) {
            return 0;
        }
        effectReleaseWait(&arg0->entity);
        return 2;
    }
    return 0;
}

void func_801B5164(EffectEntity *entity) {
    func_800BB084(D_801F1B98);
    func_800BB084(D_801F9FB8);
    func_800BD594();
    effectSpawnTask(&D_801EBED4, func_801B3340, 0x90, entity);
    if (func_801A028C(1) != 0) {
        entity->pc++;
    }
}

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

void func_801B52EC(EffectEntity *entity) {
    if (func_801A0354(3) != 0) {
        func_801A0394();
        func_801A0590();
        entity->pc++;
    }
}

void func_801B5340(EffectEntity *entity) {
    if (D_801B614C->unk46 >= 21 && func_801A028C(4) != 0) {
        entity->pc++;
    }
}

void func_801B539C(EffectEntity *entity) {
    if (func_801A0354(4) != 0) {
        func_801A03C8();
        func_801A05F0();
        entity->pc++;
    }
}

void func_801B53F0(EffectEntity *entity) {
    if (D_801B614C->unk46 >= 35) {
        D_801B614C->unk48 = 1;
        entity->pc++;
    }
}

void func_801B542C(EffectEntity *entity) {
    if (D_801B614C->unk46 >= 52 && func_801A028C(5) != 0) {
        entity->pc++;
    }
}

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

void func_801B5688(EffectEntity *entity) {
    func_801B40D4_task *task;
    s32 i;

    switch (D_801B614C->unk40) {
    case 1:
        func_801B29B8(entity, (s32 (*)(EffectEntity *))func_801B4F30, &D_801E05F8, 3);
        func_801B29B8(entity, (s32 (*)(EffectEntity *))func_801B46A8, &D_801E6318, 3);
        break;
    case 3:
        for (i = 0; i < 3; i++) {
            task = effectSpawnTask(&D_801EEFA4, func_801B4260, sizeof(func_801B40D4_task), entity);
            task->unk98 = i;
        }
        break;
    case 4:
        effectStartChildScript(entity, func_801B1E9C, D_801E8B80->unk104[0], 8, 0xF, 1);
        func_801AFC88(entity, func_801B021C, (EffectPoseModel *)D_801E8B80->unk124[1], 0x3C4, 1, 0);
        effectSpawnTask(&D_801EBED4, func_801B3534, 0x90, entity);
        break;
    }
}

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
