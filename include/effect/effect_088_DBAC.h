#ifndef EFFECT_EFFECT_088_DBAC_H
#define EFFECT_EFFECT_088_DBAC_H

#include "common.h"
#include "psxsdk/libgte.h"

typedef struct {
    /** 0x00 */ SVECTOR unk0;
} D_801B614C_Struct;

extern D_801B614C_Struct *D_801B614C;

void effectTrailAim(void);

#endif /* EFFECT_EFFECT_088_DBAC_H */
