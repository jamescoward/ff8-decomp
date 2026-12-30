#ifndef EFFECT_EFFECT_087_12D2C_H
#define EFFECT_EFFECT_087_12D2C_H

#include "common.h"
#include "effect.h"
#include "effect/effect_087_ED38.h"
#include "battle/bc_object11.h"
#include "battle.h"
#include "effect/effect_087_5150.h"

typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 wait;
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad2A[0x78 - 0x2A];
    /** 0x78 */ SVECTOR unk78;
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x90 - 0x84];
} func_801B3E64_task;

// The 0x98-byte tasks: they start like the record that func_801A5150 draws, and have a battle slot at 0x8C, where
// EffectEntity has a halfword.
typedef struct {
    /** 0x00 */ func_801A5150_arg0 unk0;
    /** 0x54 */ u8 pad54[0x7C - 0x54];
    /** 0x7C */ SVECTOR unk7C;
    /** 0x84 */ u8 pad84[0x8C - 0x84];
    /** 0x8C */ BattleEffectSlot *unk8C;
    /** 0x90 */ u8 pad90[0x96 - 0x90];
    /** 0x96 */ s16 unk96;
} func_801B35AC_task;

extern s32 D_801B9A70[];

void func_801B2D2C(EffectEntity *entity);

s32 func_801B33BC(EffectEntity *entity);

s32 func_801B35AC(EffectEntity *entity);

s32 func_801B3DA0(EffectEntity *entity);

s32 func_801B3F50(EffectEntity *entity);

#endif /* EFFECT_EFFECT_087_12D2C_H */
