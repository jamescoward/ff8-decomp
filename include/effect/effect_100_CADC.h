#ifndef EFFECT_EFFECT_100_CADC_H
#define EFFECT_EFFECT_100_CADC_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"

void func_801A38B4(void);

typedef struct {
    /** 0x000 */ u8 pad0[0x164];
    /** 0x164 */ s16 unk164;
} D_801CE26C_Struct;

extern D_801CE26C_Struct *D_801CE26C;

extern func_800B2A84_List D_801CF3F0;

#endif /* EFFECT_EFFECT_100_CADC_H */
