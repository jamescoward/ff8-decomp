#ifndef EFFECT_EFFECT_274_32B4_H
#define EFFECT_EFFECT_274_32B4_H

#include "common.h"
#include "effect.h"

extern void *D_801D3A58;

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ u8 pad4[0x20];
    /** 0x24 */ s32 *unk24;
} func_801A6EF4_arg0;

func_800B2A84_List *func_801A86F8(EffectAnimSet *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_801A4758(s32 arg0);
void *func_801A6EF4(func_801A6EF4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

#endif /* EFFECT_EFFECT_274_32B4_H */
