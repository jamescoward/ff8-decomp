#ifndef BC_OBJECT21_H
#define BC_OBJECT21_H

#include "common.h"
#include "battle.h"
#include "ui/sprite.h"
#include "battle/bc_object20.h"

extern s32 func_800DD238(void);
extern void func_800DD274(s32 a0);
extern void func_800DD280(s32 a0);
void func_800DDD70(s32 arg0);
extern void func_800DD28C(void);
extern void func_800DDEE0(void);
extern void func_800DDF6C(void);
extern void func_800DEA58(s32 a0);
extern void func_800DEAA4(s32 arg0, s32 arg1);
extern TSPRT *func_800DEB4C(void *arg0, TSPRT *arg1, s32 arg2);
extern void func_800DF6AC(void);
extern void func_800DF794(void);
extern void *func_800DF7C8(s32 a0, void *a1);
extern s32 func_800DF924(void);
extern void func_800DFEE0(s32 arg0, s32 arg1);

/*
 * Wrappers of dialog functions
*/

extern void func_800DF804(s32, s32, s32);
extern void func_800DF824(s32, u8*);
extern void func_800DF844(s32);
extern void func_800DF864(s32);
extern void func_800DF884(s32, RECT*);
extern void func_800DF8A4(s32, s32);
extern void func_800DF8C4(s32, s32);
extern void func_800DF8E4(s32, s32);
extern void func_800DF904(void);

extern TSPRT *func_800DEC6C(u32 *arg0, TSPRT *arg1, s32 arg2, s32 arg3);
extern void func_800DDCC8(u8 *arg0);
// arg4 is called with three arguments, but some of the callbacks passed take only the first two.
extern TSPRT *func_800DED4C(u32 *arg0, TSPRT *arg1, void *arg2, TSPRT *(*arg3)(u32 *, TSPRT *, void *, s32), TSPRT *(*arg4)());

s32 func_800E0370(D_801032A0_Struct *arg0, s32 arg1, s32 arg2);

void func_800E0478(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, BattleCommandArgument *(*arg5)(s32));

BattleCommandArgument *func_800E034C(s32 index);

void func_800DDD70(s32 arg0);

#endif /* BC_OBJECT21_H */
