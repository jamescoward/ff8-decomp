#ifndef WORLD_WE_OBJECT11_H
#define WORLD_WE_OBJECT11_H

#include "common.h"
#include "psxsdk/libgte.h"
#include "world.h"
#include "world/we_object3.h"

extern s32 D_800E1D58[64];
extern MATRIX D_800C5DB8;
extern MATRIX D_800C5DD8;

extern void func_800BF80C(GlyphHeader *p, s32 *ot, WorldPrimBank *pools);
extern void func_800BFBFC(s32 kind);
extern void func_800BFFEC(void);
extern void func_800C3DB0(void (*callback)(void));

#endif /* WORLD_WE_OBJECT11_H */
