/**
 * @file effect_215.c
 * @brief My Final Heaven (Zell's Finisher)
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_215.h"

extern s32 D_801C1550[];

#include "effect/effect_215_40E4.h"

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    return func_801A72C0(arg0);
}

void func_801A0020(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        D_801C1550[i] = D_800EF2D0[i].flags;
    }
}

void func_801A0058(void) {
    s32 i;

    for (i = 3; i < 7; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A0098(void) {
    s32 i;

    for (i = 3; i < 7; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags = (D_800EF2D0[i].flags & ~BATTLE_SLOT_FLAG_UNK04) | (D_801C1550[i] & BATTLE_SLOT_FLAG_UNK04);
        }
    }
}

void func_801A00F8(EffectVertexAnim *arg0, SVECTOR *arg1, s32 arg2) {
    s32 count = arg0->count;
    SVECTOR *vertex = arg0->frames;
    SVECTOR *base;
    s32 level = (arg2 * count) >> 12;
    s32 weight;
    s32 ahead;
    u32 step;
    s32 i;

    for (i = 0; i < count; i++) {
        if (i > level) {
            *(s32 *)&arg1->vx = 0; // vx and vy
            arg1->vz = 0x4000;
            arg1++;
            vertex++;
        } else {
            ahead = i + 64;
            step = ahead - level;
            if (step < 64) {
                weight = ONE - (step << 6);
                base = vertex - (i & 7) + 2;
                arg1->vx = base->vx + (vertex->vx - base->vx) * weight / ONE;
                arg1->vy = base->vy + (vertex->vy - base->vy) * weight / ONE;
                arg1->vz = vertex->vz;
                vertex++;
                arg1++;
            } else {
                *arg1 = *vertex;
                vertex++;
                arg1++;
            }
        }
    }
}
