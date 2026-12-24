#ifndef EFFECT_EFFECT_096_ADB4_H
#define EFFECT_EFFECT_096_ADB4_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"

void func_8019FF00(void);

typedef struct {
    /** 0x000 */ u8 pad0[0x164];
    /** 0x164 */ s16 unk164;
    /** 0x166 */ u8 pad166[0x16A - 0x166];
    /** 0x16A */ u8 unk16A;
} D_801D1774_Struct;

extern D_801D1774_Struct *D_801D1774;

extern func_800B2A84_List D_801D23C8;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u8 pad2[0x10 - 0x2];
} D_801D1778_Struct;

extern D_801D1778_Struct *D_801D1778;

extern u8 D_801A0D64[];

extern s32 D_801D15EC;

#endif /* EFFECT_EFFECT_096_ADB4_H */
