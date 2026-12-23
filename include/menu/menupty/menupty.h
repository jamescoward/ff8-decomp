// The menupty overlay draws the party-formation screen: the character
// roster, the three active-party slots and the swap cursor.
#ifndef MENU_MENUPTY_MENUPTY_H
#define MENU_MENUPTY_MENUPTY_H

#include "common.h"
#include "battle.h"
#include "ui/sprite.h"

#define FUNC_801E8BF4_COLUMNS 4
#define FUNC_801E8BF4_COLUMN_WIDTH 38
#define FUNC_801E8BF4_ROW_HEIGHT 55
#define FUNC_801E8BF4_MARGIN 10

extern u8 D_801E9540;
extern BattleCharData D_801E9548; // past the end of the overlay image, so a definition here would add it to the binary

u8 *func_801E5954(s32 a0);

u8 *func_801E5980(s32 a0);

s32 func_801E5CE8(s32 arg0, s32 arg1);

void func_801E5DE4(s32 a0, s32 a1);

void *func_801E71A0(P_TAG *arg0, TSPRT *arg1, s32 arg2, s32 arg3, s32 arg4);

#endif /* MENU_MENUPTY_MENUPTY_H */
