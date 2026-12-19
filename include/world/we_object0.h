#ifndef WORLD_WE_OBJECT0_H
#define WORLD_WE_OBJECT0_H

#include "common.h"

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
} D_800D2270_Struct;

extern D_800D2270_Struct *D_800D2270;

extern s32 WorldMain(void);

#endif /* WORLD_WE_OBJECT0_H */
