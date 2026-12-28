#ifndef EFFECT_EFFECT_071_9AE0_H
#define EFFECT_EFFECT_071_9AE0_H

#include "common.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"
#include "effect.h"
#include "effect/lib/particle.h"

extern func_800B2A84_List D_801D76A8;

extern func_800B2A84_List D_801D6C18;

extern u8 D_801AAF54[];

extern s32 D_801D43D0[];

extern s32 D_801D4AE8[];

extern s32 D_801D4B90[];

extern BattleSpriteAnim D_801D4CA8;

extern func_800B2A84_List D_801D7C88;

extern EffectPoseTables D_801D9368;

extern EffectMesh D_801D9348;

extern func_800B3B54_arg2 D_801D4D6C;

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
    /** 0x6 */ s16 unk6;
} D_801D68E0_entry;

extern D_801D68E0_entry D_801D68E0[];

extern u8 *D_801D6988;

extern void *D_801D744C;

extern void *D_801D7450;

extern void *D_801D7454;

extern void *D_801D7458;

extern void *D_801D745C;

extern func_800B2A84_List D_801D9318;

s32 func_801AAC5C(EffectEntity *entity);

void func_801AA81C(EffectEntity *entity);

#endif /* EFFECT_EFFECT_071_9AE0_H */
