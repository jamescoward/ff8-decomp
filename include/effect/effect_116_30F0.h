#ifndef EFFECT_EFFECT_116_30F0_H
#define EFFECT_EFFECT_116_30F0_H

#include "common.h"
#include "effect.h"
#include "effect/effect_116.h"

#define D_801B3648_UNK2E50_SIZE 0x13000
#define D_801B3648_UNK3C25C_COUNT 16
#define D_801B3648_UNK3C9FC_COUNT 256
#define D_801B3648_UNK40200_COUNT 512

typedef struct D_801B3648_Unk3C9FC {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ DVECTOR unk10;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ u8 pad16[0x18 - 0x16];
    /** 0x18 */ DVECTOR unk18;
    /** 0x1C */ u8 pad1C[0x20 - 0x1C];
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
    /** 0x24 */ struct D_801B3648_Unk3C9FC *unk24;
} D_801B3648_Unk3C9FC;

typedef struct D_801B3648_Entry {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ DVECTOR unk4;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ u8 padA[0xC - 0xA];
    /** 0x0C */ DVECTOR unkC;
    /** 0x10 */ u8 pad10[0x14 - 0x10];
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ struct D_801B3648_Entry *unk18;
} D_801B3648_Entry;

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ u8 padE[0x10 - 0xE];
    /** 0x010 */ s32 unk10;
    /** 0x014 */ s32 unk14;
    /** 0x018 */ SVECTOR unk18;
    /** 0x020 */ SVECTOR unk20;
    /** 0x028 */ BattleEffectSlot unk28;
    /** 0x0C4 */ EffectMesh unkC4;
    /** 0x0D4 */ s32 unkD4[511];
} func_80199390_arg0; /* 0x8D0 */

typedef struct {
    /** 0x00000 */ func_80199390_arg0 unk0;
    /** 0x008D0 */ u8 unk8D0[0x2E50 - 0x8D0];
    /** 0x02E50 */ u8 unk2E50[2][D_801B3648_UNK2E50_SIZE];
    /** 0x28E50 */ s32 unk28E50;
    /** 0x28E54 */ D_801B364C_Struct unk28E54;
    /** 0x28E9C */ u8 unk28E9C[0x2C6A4 - 0x28E9C];
    /** 0x2C6A4 */ u8 unk2C6A4[0x3169C - 0x2C6A4];
    /** 0x3169C */ u8 unk3169C[0x348C4 - 0x3169C];
    /** 0x348C4 */ u8 unk348C4[0x4220];
    /** 0x38AE4 */ u8 unk38AE4[0x3BA5C - 0x38AE4];
    /** 0x3BA5C */ u8 unk3BA5C[0x3C25C - 0x3BA5C];
    /** 0x3C25C */ s16 unk3C25C[D_801B3648_UNK3C25C_COUNT];
    /** 0x3C27C */ u8 unk3C27C[0x3C9FC - 0x3C27C];
    /** 0x3C9FC */ D_801B3648_Unk3C9FC unk3C9FC[D_801B3648_UNK3C9FC_COUNT];
    /** 0x3F1FC */ D_801B3648_Unk3C9FC *unk3F1FC;
    /** 0x3F200 */ u8 unk3F200[0x1000];
    /** 0x40200 */ D_801B3648_Entry unk40200[D_801B3648_UNK40200_COUNT];
    /** 0x43A00 */ D_801B3648_Entry *unk43A00;
} D_801B3648_Struct;

extern EffectAnimSet *D_801B1770;

extern D_801B3648_Struct *D_801B3648;

func_800B2A84_List *func_8019B25C(EffectAnimSet *arg0);

#endif /* EFFECT_EFFECT_116_30F0_H */
