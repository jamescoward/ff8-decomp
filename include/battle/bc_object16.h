#ifndef BATTLE_BC_OBJECT16_H
#define BATTLE_BC_OBJECT16_H

#include "common.h"
#include "battle.h"
#include "ui/sprite.h"

/**
 * @file
 * @brief Battle particle system: the 0x58-byte primitive packets.
 */

s32 func_800CBEAC(ParticleEntry *arg0);

/**
 * @brief Process one primitive packet and link its output into an ordering
 *        table.
 *
 * Dispatches on the packet's own offset list; see @ref BattleEffectPrim.
 *
 * @return The new head of the list @p a3 came from.
 */
extern s32 func_800CBC68(BattleEffectPrim *prim, u32 *ot, s32 mode, s32 head);

s32 func_800CA078(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3);
s32 func_800CA344(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3);
s32 func_800CA668(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3);
s32 func_800CA9F0(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3);
s32 func_800CADD4(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3);
s32 func_800CB0DC(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3);
s32 func_800CB464(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3);
s32 func_800CB820(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3);

/** @brief Per-frame step installed on the particle tasks. */
extern void func_800CE158(s32 arg0);

extern DR_AREA *func_800CEFA0(u32 *arg0, DR_AREA *arg1, RECT *arg2);

void func_800CF3F0(DISPENV *a0);

void func_800CF40C(DRAWENV *a0);

void func_800CF4D4(s32 arg0);

void func_800CF630(void);

extern s32 D_800FB434;
extern DRAWENV *D_800FB43C;
extern u32 D_800FB458[];
extern u32 *D_80102C58;
extern u32 *D_80102C5C;

void func_800CEC94(void);
void func_800CED5C(void);
void func_800CED84(void);
void func_800CEDD4(void);

// libgpu functions that include/psxsdk/libgpu.h doesn't declare yet.
void func_8004D3E4(DR_MODE *arg0);
void func_8004D440(DR_TWIN *arg0);
void func_8004D474(DR_AREA *arg0);
void func_8004D4BC(DR_OFFSET *arg0);

DR_MOVE *func_800CF4F4(u32 *arg0, DR_MOVE *arg1, s32 arg2, s32 arg3);

extern s32 func_800CEBF8(void);

s32 func_800CE82C(ParticleEntry *arg0);

void func_800CEC58(s32 arg0);

void func_800CEC64(s32 arg0);

void func_800CED0C(s32 arg0);

TSPRT *func_800CEDF8(void *arg0, TSPRT *arg1, s32 arg2, s32 arg3);

TSPRT *func_800CF2D0(u32 *arg0, TSPRT *arg1);

TSPRT *func_800CEE34(u32 *arg0, TSPRT *arg1, s32 arg2, s32 arg3, u8 *arg4, s32 arg5);

TSPRT *func_800CF1C0(u32 *arg0, TSPRT *arg1, s32 arg2, s32 arg3);

TSPRT *func_800CF164(u32 *arg0, TSPRT *arg1, RECT *arg2, s32 arg3);

s32 func_800CECC8(void);

void func_800CF33C(void);

void func_800CF38C(void);

s32 func_800CED3C(void);
s32 func_800CED4C(void);
s32 func_800CEDA4(void);
s32 func_800CF3E0(void);

DISPENV *func_800CF3FC(void);

#endif /* BATTLE_BC_OBJECT16_H */
