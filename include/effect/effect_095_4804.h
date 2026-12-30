#ifndef EFFECT_EFFECT_095_4804_H
#define EFFECT_EFFECT_095_4804_H

#include "common.h"
#include "psxsdk/libgte.h"

extern SVECTOR D_801C3F10[];

typedef struct {
    /** 0x00 */ u8 pad0[0x88];
    /** 0x88 */ SVECTOR unk88[48];
} func_801948E4_unk4;

typedef struct {
    /** 0x00 */ u8 pad0[4];
    /** 0x04 */ func_801948E4_unk4 *unk4;
} func_801948E4_arg0;

void func_80194804(void);

void func_801948E4(func_801948E4_arg0 *arg0);

#endif /* EFFECT_EFFECT_095_4804_H */
