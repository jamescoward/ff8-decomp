#ifndef EFFECT_EFFECT_099_B8C4_H
#define EFFECT_EFFECT_099_B8C4_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"

void func_801A2A80(void);

typedef struct {
    /** 0x000 */ u8 pad0[0x164];
    /** 0x164 */ s16 unk164;
    /** 0x166 */ u8 pad166[0x16A - 0x166];
    /** 0x16A */ u8 unk16A;
} D_801CDD54_Struct;

extern D_801CDD54_Struct *D_801CDD54;

extern func_800B2A84_List D_801CEC38;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u8 pad2[0x10 - 0x2];
} D_801CDD58_Struct;

extern D_801CDD58_Struct *D_801CDD58;

extern u8 D_801A4930[];

extern s32 D_801CDBCC;

#endif /* EFFECT_EFFECT_099_B8C4_H */
