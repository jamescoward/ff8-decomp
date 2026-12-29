#ifndef EFFECT_EFFECT_012_H
#define EFFECT_EFFECT_012_H

#include "common.h"
#include "battle.h"

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ s32 unk4;
    /** 0x8 */ SVECTOR unk8[1]; // unk4 of them
} func_801A078C_mesh;

void *func_801A06D0(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, void *arg3);
void func_801A078C(func_801A078C_mesh **arg0, func_801A078C_mesh *arg1, func_801A078C_mesh *arg2, s32 arg3);

#endif /* EFFECT_EFFECT_012_H */
