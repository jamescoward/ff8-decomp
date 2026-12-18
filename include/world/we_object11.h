#ifndef WORLD_WE_OBJECT11_H
#define WORLD_WE_OBJECT11_H

#include "common.h"
#include "psxsdk/libgte.h"
#include "world.h"
#include "world/we_object3.h"
#include "world/we_object9.h"

extern u16 D_800DD980[64][3];
#define D_800E1B90_COUNT 64
#define D_800E1B90_NONE 0xFF
extern u8 D_800E1B90[D_800E1B90_COUNT];
extern u16 D_800E1BD0[4];
extern u16 D_800E1BD8[64][3];
typedef struct {
    /** 0x00 */ u8 pad0[0x44];
    /** 0x44 */ u8 *unk44;
} D_800E1D58_Struct;

extern D_800E1D58_Struct *D_800E1D58[64];
extern MATRIX D_800C5DB8;
extern MATRIX D_800C5DD8;

extern void func_800BF80C(GlyphHeader *p, s32 *ot, WorldPrimBank *pools);
extern void func_800BFBFC(s32 kind);
extern void func_800BFFEC(void);
extern u8 *func_800C2C00(s8 *arg0, u8 *arg1, s32 *arg2, D_800D2130_Struct *arg3, D_800D2290_Struct *arg4, U64 *arg5, s32 arg6, U64 *arg7);
extern void func_800C3DB0(void (*callback)(void));

#endif /* WORLD_WE_OBJECT11_H */
