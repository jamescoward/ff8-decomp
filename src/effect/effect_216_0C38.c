/**
 * @file effect_216_0C38.c
 * @brief Different Beat (Zell's Finisher)
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/func_801A3EA4.h"
#include "effect/effect_216_0C38.h"

#ifdef NON_MATCHING
void func_801A0C38(func_801A3EA4_arg1 *arg0, s32 arg1, ...) {
    s32 *joint = __builtin_next_arg(arg1); // the original steps on from &arg1, which only finds the rest on the PS1
    s32 i;

    arg0->unk0 = arg0->unk1 = arg0->unk2 = arg0->unk3 = 0;
    arg0->unk4 = arg1;
    for (i = 0; i < 128; i++) {
        arg0->unk5[i] = -1;
    }
    for (i = 0; i < arg1; i++) {
        arg0->unk5[*joint++] = i;
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_0C38", func_801A0C38);
#endif

void func_801A0CC4(BattleEffectSlot *arg0, func_801A3EA4_arg1 *arg1) {
    EffectSkeleton *skeleton;
    EffectJoint *joints;
    MATRIX *out;
    s32 *src;
    s32 *dst;
    s32 i;
    s32 k;

    out = arg1->unk88[arg1->unk2].unk0;
    arg1->unk0 = 1;
    arg1->unk3 = arg1->unk2++;
    if (arg1->unk2 >= 2) {
        arg1->unk2 = 0;
    }
    if (++arg1->unk1 >= 3) {
        arg1->unk1 = 2;
    }
    skeleton = arg0->unk060.mesh->skeleton;
    joints = skeleton->joints;
    for (i = 0; i < skeleton->count; i++) {
        if (arg1->unk5[i] >= 0) {
            k = 8;
            src = (s32 *)&joints[i].mtx;
            dst = (s32 *)&out[arg1->unk5[i]];
            do {
                *dst++ = *src++;
            } while (--k != 0);
        }
    }
}
