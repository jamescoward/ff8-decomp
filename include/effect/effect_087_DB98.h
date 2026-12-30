#ifndef EFFECT_EFFECT_087_DB98_H
#define EFFECT_EFFECT_087_DB98_H

#include "common.h"
#include "effect.h"
#include "psxsdk/libgte.h"

// unk30 overlaps EffectEntity's fields from unk030 to unk0C4, which hold separate values in other scripts.
typedef union {
    EffectEntity entity;
    struct {
        /** 0x000 */ u8 pad0[0x30];
        /** 0x030 */ BattleEffectSlot unk30;
        /** 0x0CC */ EffectMesh unkCC;
        /** 0x0DC */ D_800F05F0_Entry unkDC;
        /** 0x110 */ u8 pad110[0x114 - 0x110];
        /** 0x114 */ VECTOR unk114;
        /** 0x124 */ SVECTOR unk124;
        /** 0x12C */ u8 pad12C[0x134 - 0x12C];
        /** 0x134 */ s16 unk134;
        /** 0x136 */ u8 pad136[0x13E - 0x136];
        /** 0x13E */ s16 unk13E;
        /** 0x140 */ SVECTOR unk140;
        /** 0x148 */ SVECTOR unk148;
        /** 0x150 */ SVECTOR unk150;
        /** 0x158 */ SVECTOR unk158;
        /** 0x160 */ SVECTOR unk160;
        /** 0x168 */ s16 unk168;
        /** 0x16A */ s16 unk16A;
        /** 0x16C */ s16 unk16C;
        /** 0x16E */ s16 unk16E;
        /** 0x170 */ s16 unk170;
        /** 0x172 */ s16 unk172;
        /** 0x174 */ s16 unk174;
        /** 0x176 */ s16 unk176;
    } parts;
} func_801B235C_arg0;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ u8 pad10[0x18 - 0x10];
    /** 0x18 */ func_801B235C_arg0 *unk18;
    /** 0x1C */ u8 pad1C[0x20 - 0x1C];
    /** 0x20 */ s32 unk20[D_800EF2D0_COUNT];
    /** 0x3C */ u8 pad3C[0x40 - 0x3C];
    /** 0x40 */ s16 unk40;
    /** 0x42 */ s16 unk42;
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
    /** 0x48 */ s16 unk48;
    /** 0x4A */ s16 unk4A;
    /** 0x4C */ s16 unk4C;
    /** 0x4E */ s16 unk4E;
    /** 0x50 */ u8 pad50[0x54 - 0x50];
} D_801B6958_Struct;

extern D_801B6958_Struct *D_801B6958;

void effectTrailAim(void);

#endif /* EFFECT_EFFECT_087_DB98_H */
