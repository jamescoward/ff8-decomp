#ifndef EFFECT_EFFECT_220_H
#define EFFECT_EFFECT_220_H

#include "common.h"

extern s16 *D_801B6FB0;

typedef struct {
    /** 0x00 */ u8 pad0[0x52];
    /** 0x52 */ s16 unk52;
    /** 0x54 */ u8 pad54[2];
    /** 0x56 */ s16 unk56;
    /** 0x58 */ u8 pad58[2];
    /** 0x5A */ s16 unk5A;
    /** 0x5C */ u8 pad5C[0x30];
    /** 0x8C */ s16 unk8C;
    /** 0x8E */ s16 unk8E;
    /** 0x90 */ s16 unk90;
} D_801B6FAC_Struct;

extern D_801B6FAC_Struct *D_801B6FAC;

typedef struct {
    /** 0x00 */ u8 pad0[0x42];
    /** 0x42 */ u8 unk42;
} D_801B6F94_Struct;

extern D_801B6F94_Struct *D_801B6F94;

#endif /* EFFECT_EFFECT_220_H */
