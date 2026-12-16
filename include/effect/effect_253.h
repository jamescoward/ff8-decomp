#ifndef EFFECT_EFFECT_253_H
#define EFFECT_EFFECT_253_H

#include "common.h"

extern s16 *D_801D419C;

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
} D_801D4198_Struct;

extern D_801D4198_Struct *D_801D4198;

typedef struct {
    /** 0x00 */ u8 pad0[0x42];
    /** 0x42 */ u8 unk42;
} D_801D4180_Struct;

extern D_801D4180_Struct *D_801D4180;

#endif /* EFFECT_EFFECT_253_H */
