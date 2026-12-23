#ifndef EFFECT_EFFECT_116_30F0_H
#define EFFECT_EFFECT_116_30F0_H

#include "common.h"
#include "effect.h"

#define D_801B3648_UNK40200_COUNT 512

typedef struct D_801B3648_Entry {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 pad4[0x10];
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ struct D_801B3648_Entry *unk18;
} D_801B3648_Entry;

typedef struct {
    /** 0x00000 */ u8 pad0[0x40200];
    /** 0x40200 */ D_801B3648_Entry unk40200[D_801B3648_UNK40200_COUNT];
    /** 0x43A00 */ D_801B3648_Entry *unk43A00;
} D_801B3648_Struct;

extern D_801B3648_Struct *D_801B3648;

func_800B2A84_List *func_8019B25C(EffectAnimSet *arg0);

#endif /* EFFECT_EFFECT_116_30F0_H */
