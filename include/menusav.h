#ifndef MENUSAV_H
#define MENUSAV_H

#include "common.h"
#include "menugrp.h"

u8 *GetSaveMenuLabel(SaveMenuText id);

extern void func_801E7190(s32 arg0); /**< Save-point save menu. */
extern void func_801E7268(s32 arg0); /**< Title menu: NEW GAME / Continue (screen 0x10). */
extern void func_801EAD28(s32 arg0);

extern void func_801E7428(void);
extern s32 func_801EB0B8(void);
extern void func_801EB928(void);

#endif /* MENUSAV_H */
