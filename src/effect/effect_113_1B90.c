/**
 * @file effect_113_1B90.c
 * @brief Bad Breath
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "effect/effect_113.h"
#include "effect/effect_113_0DA4.h"
#include "effect/effect_113_1B90.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "psxsdk/libc.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ BattleSpriteAnim *unk10;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ SVECTOR unk24;
} func_801A1B90_arg0; /* 0x2C */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s32 unk10[59];
} func_801A1CE4_arg0; /* 0xFC */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s32 unk18[59];
} func_801A202C_arg0; /* 0x104 */

typedef struct {
    /** 0x0000 */ func_801A1CE4_arg0 unk0[3];
    /** 0x02F4 */ func_801A1B90_arg0 unk2F4[80];
    /** 0x10B4 */ func_801A202C_arg0 unk10B4;
    /** 0x11B8 */ SVECTOR unk11B8[98];
    /** 0x14C8 */ u8 unk14C8[2][0x10000];
} D_801A5D00_data;

extern D_801A5D00_data *D_801CA950;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A25F0_arg0;

extern func_801A25F0_arg0 D_801CA938;

extern BattleEffectSlot *D_801CA92C;

extern EffectAnimSet *D_801CA928;

extern D_801A5D00_data D_801A5D00;

extern func_800B2A84_List D_801A3CE8;

extern func_800B2A84_List D_801A3CB8;

extern func_800B2A84_List D_801A3CC8;

extern func_800B2A84_List D_801A3CD8;

extern u32 D_801CA920[2];

extern EffectPoseModel D_801A284C;

extern BattleSpriteAnim D_801A361C;

extern BattleSpriteAnim D_801A3794;

extern BattleSpriteAnim D_801A3A20;

extern u8 D_801A3B98[];

extern u8 D_801A3C08[];

s32 func_801A25F0(func_801A25F0_arg0 *arg0);

static void func_801A1F30(SVECTOR *arg0, SVECTOR *arg1);
s32 func_801A1B90(func_801A1B90_arg0 *arg0);
s32 func_801A1CE4(func_801A1CE4_arg0 *arg0);
s32 func_801A202C(func_801A202C_arg0 *arg0);

s32 func_801A1B90(func_801A1B90_arg0 *arg0) {
    BattleSpritePrim *prim = func_800B3698(sizeof(BattleSpritePrim));

    if (arg0->unk10 == &D_801A3794 && arg0->unkC < 4) {
        func_800C96E4(&arg0->unk14, arg0->unk14.pad, 0);
    } else {
        func_800C96E4(&arg0->unk14, arg0->unk14.pad, -(arg0->unk1C.pad >> 2));
    }
    prim->anim = arg0->unk10;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    D_801CA94C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CA94C);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC++;
    if (arg0->unkC >= arg0->unkE) {
        return 2;
    }
    arg0->unk1C.vx += arg0->unk24.vx;
    arg0->unk1C.vy += arg0->unk24.vy;
    arg0->unk1C.vz += arg0->unk24.vz;
    arg0->unk14.vx += arg0->unk1C.vx;
    arg0->unk14.vy += arg0->unk1C.vy;
    arg0->unk14.vz += arg0->unk1C.vz;
    return 0;
}

s32 func_801A1CE4(func_801A1CE4_arg0 *arg0) {
    func_801A0EA8_arg2 req;
    BattleEffectSlot *slot = &D_800EF2D0[arg0->unkE];
    func_801A1B90_arg0 *task;
    u32 time = arg0->unkC;

    if (time < 11) {
        task = func_800B2A84(&D_801A3CC8, func_801A1B90);
        if (task != NULL) {
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            func_800C6DEC(slot, &task->unk14);
            task->unk1C.vx = (rand() & 0x40) - 0x20;
            task->unk1C.vz = (rand() & 0x40) - 0x20;
            task->unk1C.vy = -(rand() & 0x1F) - 0x20;
            task->unk14.vx += task->unk1C.vx << 2;
            task->unk14.vy = task->unk14.vy * rand() / 24000;
            task->unk14.vz += task->unk1C.vz << 2;
            task->unk24.vx = task->unk24.vy = task->unk24.vz = 0;
            task->unk10 = &D_801A361C;
            task->unkE = 14;
            task->unk1C.pad = task->unk14.pad = (rand() >> 4) + 0x800;
        }
    }
    time = arg0->unkC - 10;
    if (time < 28) {
        func_801A09B8(slot, rsin((time << 11) / 28), time << 8);
        slot->flags |= BATTLE_SLOT_FLAG_UNK04;
        func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &req.unk0);
        req.unk0.vy = slot->unk024;
        req.unk8 = D_801CA920;
        req.unkC = D_801CA950->unk11B8;
        effectPoseWalk(arg0->unk10, func_801A0EA8, (EffectDrawRequest *)&req);
    } else {
        slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
    }
    if (arg0->unkC == 27) {
        func_801A0020(slot);
    }
    arg0->unkC++;
    return arg0->unkC > 38 ? 2 : 0;
}

static void func_801A1F30(SVECTOR *arg0, SVECTOR *arg1) {
    s32 cosA;
    s32 sinA;
    s32 sinB;
    s32 cosB;
    s32 temp;

    cosA = rcos(arg0->vx);
    sinA = -rsin(arg0->vx);
    temp = (-rsin(arg0->vz) * sinA) >> 12;
    arg1->vy = (rcos(arg0->vz) * sinA) >> 12;
    sinB = -rsin(arg0->vy);
    cosB = -rcos(arg0->vy);
    arg1->vx = ((cosB * temp) + (sinB * cosA)) >> 12;
    arg1->vz = ((cosB * cosA) - (sinB * temp)) >> 12;
}

s32 func_801A202C(func_801A202C_arg0 *arg0) {
    SVECTOR pos;
    SVECTOR rot;
    SVECTOR part;
    BattleEffectSlot *slot;
    func_801A1CE4_arg0 *task;
    func_801A1B90_arg0 *puff;
    u32 time;
    s32 count;
    s32 mask;
    s32 i;
    s32 j;
    s32 k;

    func_800B3960(D_801CA92C, 9, 0, &pos);
    time = arg0->unkC;
    if (time < 45) {
        if (time == 0) {
            slot = D_800EF2D0;
            count = 0;
            mask = D_801CA928->unk002;
            arg0->unk10.vx = arg0->unk10.vy = arg0->unk10.vz = 0;
            // The match needs this loop and the two below to count down.
            for (i = 3; i != 0; i--) {
                if (mask & 1) {
                    func_800C6DEC(slot, &part);
                    arg0->unk10.vx += part.vx;
                    arg0->unk10.vy += part.vy;
                    arg0->unk10.vz += part.vz;
                    count++;
                }
                mask >>= 1;
                slot++;
            }
            arg0->unk10.vx /= count;
            arg0->unk10.vy /= count;
            arg0->unk10.vz = arg0->unk10.vz / count + 2000;
            arg0->unk10.pad = -0x1000;
        }
        if (time == 10 || time == 16 || time == 26) {
            if (arg0->unkE & 1) {
                task = func_800B2A84(&D_801A3CB8, func_801A1CE4);
                if (task != NULL) {
                    effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(func_800B2A84_Node)) / sizeof(s32));
                    effectPoseInit(&D_801A284C, task->unk10, sizeof(task->unk10));
                    task->unkE = arg0->unkF;
                }
            }
            arg0->unkE >>= 1;
            arg0->unkF++;
        }
        for (j = 1; j != 0; j--) {
            puff = func_800B2A84(&D_801A3CC8, func_801A1B90);
            if (puff != NULL) {
                effectFillWords((s32 *)&puff->unkC, 0, (sizeof(*puff) - sizeof(func_800B2A84_Node)) / sizeof(s32));
                puff->unk14 = pos;
                puff->unk1C.vx = (rsin(arg0->unk10.pad >> 2) * 2000) >> 12;
                arg0->unk10.pad += 0x174;
                puff->unk1C.vx = (puff->unk1C.vx - pos.vx) / 16 + (rand() & 0x3F) - 0x20;
                puff->unk1C.vy = (arg0->unk10.vy - pos.vy) / 16 + (rand() & 0x3F) - 0x20;
                puff->unk1C.vz = (arg0->unk10.vz - pos.vz) / 16 + (rand() & 0x3F) - 0x20;
                puff->unk10 = &D_801A3794;
                puff->unkE = 20;
                puff->unk1C.pad = 0x800;
                puff->unk24.vx = -puff->unk1C.vx >> 5;
                puff->unk24.vy = -puff->unk1C.vy >> 5;
                puff->unk24.vz = -puff->unk1C.vz >> 5;
                puff->unk14.pad = (rand() >> 4) + 0xC00;
            }
        }
        rot.vx = (rand() & 0x7F) + 600;
        rot.vy = D_801CA92C->facing;
        rot.vz = rand();
        for (k = 2; k != 0; k--) {
            puff = func_800B2A84(&D_801A3CC8, func_801A1B90);
            if (puff != NULL) {
                effectFillWords((s32 *)&puff->unkC, 0, (sizeof(*puff) - sizeof(func_800B2A84_Node)) / sizeof(s32));
                puff->unk14 = pos;
                func_801A1F30(&rot, &puff->unk1C);
                puff->unk10 = &D_801A3A20;
                puff->unkE = 14;
                puff->unk1C.vx >>= 6;
                puff->unk24.vx = -puff->unk1C.vx >> 4;
                puff->unk1C.vz >>= 6;
                puff->unk24.vz = -puff->unk1C.vz >> 4;
                puff->unk1C.vy >>= 6;
                puff->unk24.vy = -puff->unk1C.vy >> 4;
                puff->unk14.pad = (rand() >> 4) + 0x800;
                puff->unk1C.pad = 0;
                rot.vz += 0x800;
            }
        }
    }
    time = arg0->unkC - 44;
    if (time < 16) {
        puff = func_800B2A84(&D_801A3CC8, func_801A1B90);
        if (puff != NULL) {
            effectFillWords((s32 *)&puff->unkC, 0, (sizeof(*puff) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            puff->unk1C.vx = (rand() & 0x1F) - 0x10;
            puff->unk1C.vz = (rand() & 0x1F) - 0x10;
            puff->unk1C.vy = -(rand() & 0xF) - 0x10;
            puff->unk14.vx = pos.vx + (puff->unk1C.vx << 4);
            puff->unk14.vz = pos.vz + (puff->unk1C.vz << 4);
            puff->unk14.vy = pos.vy;
            puff->unk24.vx = puff->unk24.vy = puff->unk24.vz = 0;
            puff->unk10 = &D_801A3A20;
            puff->unkE = 14;
            puff->unk1C.pad = puff->unk14.pad = (rand() >> 4) + 0x800;
        }
    }
    if (arg0->unkC == 0) {
        func_800C6DEC(D_801CA92C, &rot);
        func_800C4784(D_801A3C08, 0x100, &rot);
    }
    if (arg0->unkC >= 59) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

s32 func_801A25F0(func_801A25F0_arg0 *arg0) {
    func_801A202C_arg0 *task;
    s32 running;
    s32 puffs;
    s32 breaths;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801CA94C = D_801CA950->unk14C8[0];
    } else {
        arg0->unk10 = 1;
        D_801CA94C = D_801CA950->unk14C8[1];
    }
    if (arg0->unkC == 1) {
        arg0->unkF = 1;
        func_800B2A00(&D_801A3CD8, &D_801CA950->unk10B4, sizeof(D_801CA950->unk10B4), 1);
        func_800B2A00(&D_801A3CC8, D_801CA950->unk2F4, sizeof(D_801CA950->unk2F4[0]), 80);
        func_800B2A00(&D_801A3CB8, D_801CA950->unk0, sizeof(D_801CA950->unk0[0]), 3);
        task = func_800B2A84(&D_801A3CD8, func_801A202C);
        if (task != NULL) {
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            task->unkE = D_801CA928->unk002;
        }
    }
    running = func_800B2B68(&D_801A3CD8);
    puffs = func_800B2B68(&D_801A3CC8);
    breaths = func_800B2B68(&D_801A3CB8);
    if (arg0->unkF != 0 && running == 0 && puffs == 0 && breaths == 0) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A277C(EffectAnimSet *arg0) {
    func_801A25F0_arg0 *task;

    func_800BB084(&D_801A5D00);
    D_801CA950 = &D_801A5D00;
    D_801CA928 = arg0;
    D_801CA92C = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A3CE8, &D_801CA938, sizeof(D_801CA938), 1);
    task = func_800B2A84(&D_801A3CE8, func_801A25F0);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801A3B98);
    return &D_801A3CE8;
}
