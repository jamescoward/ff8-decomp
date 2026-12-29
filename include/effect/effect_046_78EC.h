#ifndef EFFECT_EFFECT_046_78EC_H
#define EFFECT_EFFECT_046_78EC_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "psxsdk/libgte.h"

void func_801A8750(EffectEntity *entity);

extern u8 D_801A8DBC[];

extern u8 D_801B5CF8[];

extern func_800B2A84_List D_801DF87C;

typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR pos;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 wait;
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad2A[0x2C - 0x2A];
    /** 0x2C */ u8 unk2C;
    /** 0x2D */ u8 pad2D[0x30 - 0x2D];
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ CVECTOR unk40;
    /** 0x44 */ SVECTOR unk44;
    /** 0x4C */ s32 *unk4C;
    /** 0x50 */ s16 unk50;
    /** 0x52 */ u8 pad52[0x54 - 0x52];
    /** 0x54 */ MATRIX unk54;
    /** 0x74 */ s32 *unk74;
    /** 0x78 */ s32 *unk78;
    /** 0x7C */ s16 unk7C[3];
    /** 0x82 */ s16 unk82;
    /** 0x84 */ s16 unk84;
    /** 0x86 */ s16 unk86;
    /** 0x88 */ s16 unk88;
    /** 0x8A */ u8 pad8A[0x8C - 0x8A];
} func_801A78EC_arg0;

extern func_800B2A84_List D_801DFABC;

extern func_800B2A84_List D_801E268C;

extern func_800B2A84_List D_801DEDEC;

extern u8 *D_801DF624;

extern u8 *D_801DF62C;

extern u8 *D_801DF628;

extern u8 *D_801DF630;

extern s32 D_801DF620;

extern u8 *D_801DEB5C;

s32 func_801A8AC8(EffectEntity *entity);

extern func_800B2A84_List D_801DF70C;

extern u8 D_801DF63C[];

extern u8 D_801DF71C[];

extern u8 D_801DEE1C[];

extern u8 D_801DF88C[];

extern u8 D_801DFACC[];

extern u8 D_801DEB6C[];

extern u8 D_801B5C58[];

extern s32 D_801DEB4C;

extern s32 D_801DEB50;

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0);

#endif /* EFFECT_EFFECT_046_78EC_H */
