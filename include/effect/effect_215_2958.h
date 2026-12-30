#ifndef EFFECT_EFFECT_215_2958_H
#define EFFECT_EFFECT_215_2958_H

#include "common.h"
#include "effect.h"
#include "effect/lib/pose.h"

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 *unk20;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ s16 unk26;
    /** 0x28 */ s16 unk28;
    /** 0x2C */ SVECTOR *unk2C;
} func_801A2CE0_arg2; /* 0x30 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ u8 *unk8;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x14 */ SVECTOR *unk14;
} func_801A3164_arg2; /* 0x18 */

void func_801A2CE0(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);
void func_801A3164(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

#endif /* EFFECT_EFFECT_215_2958_H */
