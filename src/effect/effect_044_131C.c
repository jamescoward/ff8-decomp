/**
 * @file effect_044_131C.c
 * @brief Junk
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/effect_044.h"
#include "effect/effect_044_05E8.h"
#include "effect/effect_044_131C.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "psxsdk/libgte.h"
#include "psxsdk/libc.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s32 unk18[16];
} func_801A186C_arg0;

typedef struct {
    /** 0x00 */ s32 *unk0[4];
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
} D_801B0608_Entry;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ s16 unk26;
    /** 0x28 */ u8 pad28[0x4];
    /** 0x2C */ D_801B0608_Entry *unk2C;
    /** 0x30 */ BattleEffectSlot *unk30;
} func_801A1930_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ s16 unk1C;
} func_801A131C_arg0;

typedef struct {
    /** 0x00 */ BattleEffectSlot *unk0;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ s16 unkC;
} func_801A1D44_target;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ func_801A1D44_target unk14[3];
    /** 0x44 */ SVECTOR unk44;
} func_801A1D44_arg0;

typedef struct {
    /** 0x00 */ MATRIX m;
    /** 0x20 */ BattleEffectPrim prim;
} func_801A1930_work;

typedef struct {
    /** 0x00000 */ func_801A186C_arg0 unk0[32];
    /** 0x00B00 */ func_801A1930_arg0 unkB00[16];
    /** 0x00E40 */ func_801A131C_arg0 unkE40[32];
    /** 0x01240 */ func_801A1D44_arg0 unk1240;
    /** 0x0128C */ union {
        D_801B06B4_Struct queue;
        u8 bytes[0x48];
    } unk128C;
    /** 0x012D4 */ u8 unk12D4[2][0x10000];
    /** 0x212D4 */ SVECTOR unk212D4[0];
} D_801B06B8_data;

extern D_801B06B8_data D_801B06B8;

extern D_801B06B8_data *D_801B06B0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A2234_arg0;

extern func_801A2234_arg0 D_801B05E8;

extern func_800B2A84_List D_801B05D8;

extern BattleEffectSlot *D_801B0594;

extern EffectAnimSet *D_801B0590;

extern u8 D_801A26E4[];

extern u8 D_801A2830[];

extern BattleSpriteAnim D_801A29E4;

extern EffectPoseModel D_801A2B44;

extern func_800B2A84_List D_801B0598;

extern func_800B2A84_List D_801B05A8;

extern func_800B2A84_List D_801B05B8;

extern func_800B2A84_List D_801B05C8;

extern D_801B0608_Entry D_801B0608[7];

s32 func_801A131C(func_801A131C_arg0 *arg0);
s32 func_801A1930(func_801A1930_arg0 *arg0);
s32 func_801A1D44(func_801A1D44_arg0 *arg0);
s32 func_801A2234(func_801A2234_arg0 *arg0);

#ifdef NON_MATCHING
s32 func_801A131C(func_801A131C_arg0 *arg0) {
    BattleSpritePrim *prim = func_800B3698(sizeof(BattleSpritePrim));

    func_800C96E4(&arg0->unkC, arg0->unk1C, -(arg0->unk1C >> 2));
    prim->anim = &D_801A29E4;
    prim->frame = D_801A29E4.frameCount - arg0->unkC.pad;
    prim->flags = 0;
    D_801B05FC = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801B05FC);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (--arg0->unkC.pad == 0) {
        return 2;
    }
    arg0->unkC.vx += arg0->unk14.vx;
    arg0->unkC.vy += arg0->unk14.vy;
    arg0->unkC.vz += arg0->unk14.vz;
    return 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_044/nonmatchings/effect_044_131C", func_801A131C);
#endif

void func_801A1414(s32 count, s32 arg1, s32 radius, s32 range, s32 base) {
    SVECTOR pos;
    func_801A131C_arg0 *task;
    s32 angle;

    func_800B3960(D_801B0594, arg1, 0, &pos);
    while (--count != -1) {
        task = func_800B2A84(&D_801B05B8, func_801A131C);
        if (task == NULL) {
            break;
        }
        angle = rand();
        task->unk14.vx = rcos(angle) * radius / ONE;
        task->unk14.vz = rsin(angle) * radius / ONE;
        task->unkC.vx = pos.vx + task->unk14.vx;
        task->unkC.vz = pos.vz + task->unk14.vz;
        task->unk14.vx /= 8;
        task->unk14.vz /= 8;
        task->unk14.vy = -radius / 8;
        task->unkC.vy = 0;
        task->unkC.pad = 13;
        task->unk1C = rand() * range / 0x8000 + base;
    }
}

void func_801A159C(s32 count, SVECTOR *pos, s32 radius, s32 range, s32 base) {
    func_801A131C_arg0 *task;
    s32 angle;

    while (--count != -1) {
        task = func_800B2A84(&D_801B05B8, func_801A131C);
        if (task == NULL) {
            break;
        }
        angle = rand();
        task->unk14.vx = rcos(angle) * radius / ONE;
        task->unk14.vz = rsin(angle) * radius / ONE;
        task->unkC.vx = pos->vx + task->unk14.vx;
        task->unkC.vz = pos->vz + task->unk14.vz;
        task->unk14.vx /= 8;
        task->unk14.vz /= 8;
        task->unk14.vy = -radius / 8;
        task->unkC.vy = 0;
        task->unkC.pad = 13;
        task->unk1C = rand() * range / 0x8000 + base;
    }
}

void func_801A171C(BattleEffectSlot *arg0) {
    s32 slot = arg0 - D_800EF2D0;
    s32 i;

    for (i = 0; i < D_801B0590->anims->unk010; i++) {
        if (D_801B0590->anims->parts[i].half[0].unk0 == slot) {
            func_800BFE1C(&D_801B0590->anims->parts[i]);
        }
    }
}

void func_801A17EC(s16 angle, MATRIX *m) {
    s32 *p = (s32 *)m;
    s32 i;
    s16 sin;
    s16 cos;

    for (i = 5; i != 0; i--) {
        *p++ = 0;
    }
    sin = rsin(-angle);
    cos = rcos(-angle);
    m->m[2][0] = sin;
    m->m[0][0] = cos;
    m->m[1][1] = ONE;
    m->m[0][2] = -sin;
    m->m[2][2] = cos;
}

s32 func_801A186C(func_801A186C_arg0 *arg0) {
    func_801A06EC_arg2 req;

    if (arg0->unkC.pad <= 0) {
        func_801A17EC(arg0->unk14, &req.m);
        req.m.t[0] = arg0->unkC.vx;
        req.m.t[1] = arg0->unkC.vy;
        req.m.t[2] = arg0->unkC.vz;
        CompMatrix(&D_800F02C8, &req.m, &req.m);
        req.unk20 = D_801B06B0->unk212D4;
        if (effectPoseWalk(arg0->unk18, func_801A06EC, (EffectDrawRequest *)&req) == 0) {
            return 2;
        }
    }
    arg0->unk14 += arg0->unk16;
    arg0->unkC.pad--;
    return 0;
}

#ifdef NON_MATCHING
s32 func_801A1930(func_801A1930_arg0 *arg0) {
    D_801B0608_Entry *entry = arg0->unk2C;
    func_801A1930_work *work;
    SVECTOR pos;
    s32 ground;
    s32 angle;
    s32 i;
    func_801A186C_arg0 *task;

    work = func_800B3698(sizeof(func_801A1930_work));
    RotMatrixYXZ(&arg0->unk1C, &work->m);
    work->m.t[0] = arg0->unkC.vx;
    work->m.t[1] = arg0->unkC.vy;
    work->m.t[2] = arg0->unkC.vz;
    CompMatrix(&D_800F02C8, &work->m, &work->m);
    SetRotMatrix(&work->m);
    SetTransMatrix(&work->m);
    if (arg0->unkC.pad < 4) {
        work->prim.depth = ONE - arg0->unkC.pad * 0x400;
        work->prim.flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        work->prim.unk08.word = 0;
    } else {
        work->prim.flags = 0;
    }
    work->prim.dispatch = entry->unk0[arg0->unkC.pad % entry->unk10];
    D_801B05FC = (void *)func_800CBC68(&work->prim, D_800FA5E8->ot, 2, (s32)D_801B05FC);
    func_800B36B8(sizeof(func_801A1930_work));
    if (--arg0->unkC.pad == 0) {
        return 2;
    }
    arg0->unk14.vy += 50;
    arg0->unkC.vx += arg0->unk14.vx;
    arg0->unkC.vy += arg0->unk14.vy;
    ground = 0;
    if (arg0->unk30 != NULL) {
        ground = arg0->unk30->unk092;
    }
    if (arg0->unkC.vy >= ground) {
        arg0->unkC.vy -= arg0->unk14.vy;
        arg0->unk14.vy = -arg0->unk14.vy / 3;
        arg0->unk24 = (rand() & 0x1FF) - 0x100;
        if (arg0->unk30 != NULL) {
            arg0->unkC.vy = ground;
            func_800C6DEC(arg0->unk30, &pos);
            angle = rand();
            for (i = 8; i != 0; i--) {
                task = func_800B2A84(&D_801B0598, func_801A186C);
                if (task == NULL) {
                    break;
                }
                task->unkC.vx = pos.vx + rsin(angle) / 16;
                task->unkC.vz = pos.vz + rcos(angle) / 16;
                task->unkC.vy = arg0->unk30->pos.vy + arg0->unk30->unk092 - (rand() & 0xFF) - 0x80;
                task->unkC.pad = i + 10;
                task->unk14 = rand();
                task->unk16 = (rand() & 0xFF) + 0x100;
                if (rand() < 0x4000) {
                    task->unk16 = -task->unk16;
                }
                effectPoseInit(&D_801A2B44, task->unk18, sizeof(task->unk18));
                angle += 0x180 + (rand() & 0xFF);
            }
            func_801A171C(arg0->unk30);
            arg0->unk14.vz = 80;
            arg0->unk30 = NULL;
        } else {
            func_801A159C(arg0->unk2C->unk12, &arg0->unkC, arg0->unk2C->unk12 * 200, arg0->unk2C->unk14, arg0->unk2C->unk16);
        }
    }
    arg0->unkC.vz += arg0->unk14.vz;
    arg0->unk1C.vx += arg0->unk24;
    arg0->unk1C.vy += arg0->unk26;
    return 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_044/nonmatchings/effect_044_131C", func_801A1930);
#endif

func_801A1930_arg0 *func_801A1C94(s32 x, s32 z, BattleEffectSlot *arg2, s32 arg3) {
    func_801A1930_arg0 *task;

    task = func_800B2A84(&D_801B05A8, func_801A1930);
    if (task == NULL) {
        return NULL;
    }
    task->unk2C = &D_801B0608[arg3];
    task->unkC.vy = -0x1000;
    task->unkC.pad = 20;
    task->unk30 = arg2;
    task->unkC.vx = x;
    task->unkC.vz = z;
    task->unk14.vz = 0;
    task->unk14.vx = 0;
    task->unk14.vy = 800;
    return task;
}

#ifdef NON_MATCHING
s32 func_801A1D44(func_801A1D44_arg0 *arg0) {
    u32 frame;
    u32 phase;
    s32 i;
    s32 height;
    SVECTOR pos;
    BattleEffectSlot *slot;
    func_801A1930_arg0 *task;

    if (arg0->unkC == 0) {
        func_800C4764(D_801A2830, 0, 0x80);
    }
    switch (arg0->unkC) {
    case 1:
        func_801A1414(3, 23, 200, 2000, 2000);
        func_801A1414(3, 21, 200, 2000, 2000);
        D_800F02C2 = 150;
        break;
    case 8:
    case 22:
        func_801A1414(3, 21, 200, 2000, 2000);
        D_800F02C2 = 150;
        break;
    case 15:
    case 29:
        func_801A1414(3, 23, 200, 2000, 2000);
        D_800F02C2 = 150;
        break;
    }
    frame = arg0->unkC - 3;
    if (frame < 35) {
        phase = frame % 7;
        if (phase == 0) {
            for (i = 0; i < D_801B0590->anims->unk010; i++) {
                func_801A1D44_target *target = &arg0->unk14[i];

                target->unkC = (rand() & 0x1FF) + 0x100;
            }
        }
        height = rsin((s32)(phase << 11) / 7 + 0x124);
        for (i = 0; i < D_801B0590->anims->unk010; i++) {
            func_801A1D44_target *target = &arg0->unk14[i];

            slot = target->unk0;
            slot->pos.vy = target->unk4.vy - height * target->unkC / ONE;
            if (phase == 6) {
                func_801A159C(3, &slot->pos, 300, 2000, 2000);
                func_800C2AB0(slot, 4);
            }
        }
    }
    frame = arg0->unkC - 15;
    if (frame < 32 && frame % 3 == 0) {
        s32 x = arg0->unk44.vx + (rand() & 0xFFF) - 0x800;
        s32 z = arg0->unk44.vz + (rand() & 0x7FF) - 0x400;

        task = func_801A1C94(x, z, NULL, (frame / 4 + arg0->unk10) % 6);
        if (task != NULL) {
            task->unk1C.vx = ((rand() * 800) >> 15) - 400;
            task->unk1C.vy = rand();
            task->unk1C.vz = 0;
            task->unk24 = (rand() & 0xFF) - 0x80;
            task->unk26 = (rand() & 0xFF) - 0x80;
        }
    }
    if (arg0->unkC == 62) {
        for (i = 0; i < D_801B0590->anims->unk010; i++) {
            func_801A1D44_target *target = &arg0->unk14[i];

            slot = target->unk0;
            func_800C6DEC(slot, &pos);
            task = func_801A1C94(pos.vx, pos.vz, slot, 6);
            if (task != NULL) {
                task->unkC.pad = 24;
                task->unk1C.vx = (rand() & 0x1FF) - 0x500;
                task->unk1C.vy = rand();
                task->unk1C.vz = 0;
                task->unk24 = 0;
                task->unk26 = 0;
            }
        }
    }
    if (++arg0->unkC >= 100) {
        s32 j;

        for (j = 0; j < D_801B0590->anims->unk010; j++) {
            func_801A1D44_target *target = &arg0->unk14[j];

            target->unk0->pos = target->unk4;
        }
        return 2;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_044/nonmatchings/effect_044_131C", func_801A1D44);
#endif

s32 func_801A2234(func_801A2234_arg0 *arg0) {
    func_801A1D44_arg0 *task;
    func_801A1D44_target *target;
    SVECTOR pos;
    s32 count;
    s32 i;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801B05FC = D_801B06B0->unk12D4[0];
    } else {
        arg0->unk10 = 1;
        D_801B05FC = D_801B06B0->unk12D4[1];
    }
    // Two ifs: joined with &&, gcc tests both fields as one word.
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801B0598, D_801B06B0->unk0, sizeof(func_801A186C_arg0), 32);
            func_800B2A00(&D_801B05A8, D_801B06B0->unkB00, sizeof(func_801A1930_arg0), 16);
            func_800B2A00(&D_801B05B8, D_801B06B0->unkE40, sizeof(func_801A131C_arg0), 32);
            func_800B2A00(&D_801B05C8, &D_801B06B0->unk1240, sizeof(func_801A1D44_arg0), 1);
            task = func_800B2A84(&D_801B05C8, func_801A1D44);
            effectFillWords((s32 *)&task->unkC, 0, 16);
            task->unk44.vx = task->unk44.vy = task->unk44.vz = 0;
            count = D_801B0590->anims->unk010;
            for (i = 0; i < count; i++) {
                target = &task->unk14[i];
                target->unk0 = &D_800EF2D0[D_801B0590->anims->parts[i].half[0].unk0];
                target->unk4 = target->unk0->pos;
                func_800C6DEC(target->unk0, &pos);
                task->unk44.vx += pos.vx;
                task->unk44.vy += pos.vy;
                task->unk44.vz += pos.vz;
            }
            task->unk44.vx /= count;
            task->unk44.vy /= count;
            task->unk44.vz /= count;
            task->unk10 = rand();
            func_801A0020(&D_801B06B0->unk128C.queue);
        }
    }
    if (arg0->unkF != 0 && arg0->unkC < 114) {
        func_800B2B68(&D_801B05C8);
        func_800B2B68(&D_801B05B8);
        func_800B2B68(&D_801B05A8);
        func_800B2B68(&D_801B0598);
    }
    if (arg0->unkC == 115) {
        func_801A0128(0x168, D_801B06B0->unk12D4[0], 1);
        func_801A0128(0x169, D_801B06B0->unk12D4[0], 0);
    }
    if (arg0->unkF != 0) {
        func_801A0160();
    }
    if (arg0->unkC < 116) {
        arg0->unkC++;
        return 0;
    }
    return (func_801A0294(1) != 0) * 2;
}

func_800B2A84_List *func_801A25A0(EffectAnimSet *arg0) {
    func_801A2234_arg0 *task;

    func_800BB084(&D_801B06B8);
    D_801B06B0 = &D_801B06B8;
    D_801B0590 = arg0;
    D_801B0594 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801B05D8, &D_801B05E8, sizeof(D_801B05E8), 1);
    task = func_800B2A84(&D_801B05D8, func_801A2234);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801A26E4);
    return &D_801B05D8;
}
