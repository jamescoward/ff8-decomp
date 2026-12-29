#ifndef EFFECT_EFFECT_045_H
#define EFFECT_EFFECT_045_H

#include "effect.h"

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ u8 pad10[0x20 - 0x10];
    /** 0x20 */ s32 unk20[D_800EF2D0_COUNT];
    /** 0x3C */ u8 pad3C[0x40 - 0x3C];
    /** 0x40 */ s16 unk40;
    /** 0x42 */ s16 unk42;
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
    /** 0x48 */ s16 unk48;
    /** 0x4A */ s16 unk4A;
    /** 0x4C */ s16 unk4C;
    /** 0x4E */ u8 pad4E[0x54 - 0x4E];
} D_801A7B80_Struct;

extern D_801A7B80_Struct *D_801A7B80;
extern s32 D_801D0D60;

s32 func_801A0228(s16 arg0);
s32 func_801A02F0(s16 arg0);
s32 func_801A0310(s16 arg0);
void func_801A0330(void);
void func_801A0364(void);
void func_801A03A4(void);
void func_801A0404(void);
void func_801A0460(void);
void func_801A04C8(void);
void func_801A052C(void);
void func_801A058C(void);
void func_801A05E8(s16 arg0);
void func_801A0658(s16 arg0);
void func_801A06C4(s16 arg0);
void func_801A0734(s16 arg0);

extern func_800B2A84_List D_801D1250;

extern u8 D_801D1180[];

extern u8 D_801D1260[];

extern u8 D_801D0DE0[];

extern u8 D_801D1880[];

extern u8 D_801D16F0[];

extern u8 D_801D0ED0[];

extern u8 D_801A7C2C[];

extern u8 D_801A7D18[];

extern s32 D_801D0D64;

extern u8 *D_801D0D70;

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0);

void func_801A026C(EffectEntity *entity);

#endif /* EFFECT_EFFECT_045_H */
