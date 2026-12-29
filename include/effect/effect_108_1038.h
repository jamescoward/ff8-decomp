#ifndef EFFECT_EFFECT_108_1038_H
#define EFFECT_EFFECT_108_1038_H

#include "common.h"
#include "effect.h"

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x2];
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ u8 pad16[0x2];
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ u16 unk1C;
    /** 0x1E */ u8 pad1E[0x2];
} func_801A1A7C_arg2;

s32 func_801A1A7C(s32 arg0, s32 arg1, func_801A1A7C_arg2 *arg2, s16 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9);
func_800B2A84_List *func_801A2CD8(EffectAnimSet *arg0);

#endif /* EFFECT_EFFECT_108_1038_H */
