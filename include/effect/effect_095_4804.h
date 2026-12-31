#ifndef EFFECT_EFFECT_095_4804_H
#define EFFECT_EFFECT_095_4804_H

#include "common.h"
#include "psxsdk/libgte.h"

extern SVECTOR D_801C3F10[];

typedef struct {
    /** 0x00 */ SVECTOR unk0[65];
} func_801948E4_unk4;

typedef struct {
    /** 0x00 */ u8 pad0[4];
    /** 0x04 */ func_801948E4_unk4 *unk4;
} func_801948E4_arg0;

extern SVECTOR D_801C3D10[];

extern SVECTOR D_801C3E10[];

void func_80194804(void);

void func_801948E4(func_801948E4_arg0 *arg0);

void func_80194C34(func_801948E4_arg0 *arg0);

#endif /* EFFECT_EFFECT_095_4804_H */
