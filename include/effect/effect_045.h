#ifndef EFFECT_EFFECT_045_H
#define EFFECT_EFFECT_045_H

#include "effect.h"

typedef struct {
    /** 0x00 */ u8 pad0[0x40];
    /** 0x40 */ s16 unk40;
    /** 0x42 */ s16 unk42;
    /** 0x44 */ u8 pad44[0x4C - 0x44];
    /** 0x4C */ s16 unk4C;
} D_801A7B80_Struct;

extern D_801A7B80_Struct *D_801A7B80;
extern s32 D_801D0D60;

s32 func_801A02F0(s16 arg0);
s32 func_801A0310(s16 arg0);
void effectMatrixIdentity(MATRIX *m);
void effectMatrixRotX(MATRIX *m, s32 angle);
void effectMatrixRotY(MATRIX *m, s32 angle);

#endif /* EFFECT_EFFECT_045_H */
