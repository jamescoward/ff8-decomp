#ifndef EFFECT_EFFECT_006_H
#define EFFECT_EFFECT_006_H

#include "common.h"

extern s16 *D_801A75A4;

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
} D_801A75A0_Struct;

extern D_801A75A0_Struct *D_801A75A0;

typedef struct {
    /** 0x00 */ u8 pad0[0x42];
    /** 0x42 */ u8 unk42;
} D_801A7588_Struct;

extern D_801A7588_Struct *D_801A7588;

#endif /* EFFECT_EFFECT_006_H */
