#ifndef BATTLE_BC_OBJECT14_H
#define BATTLE_BC_OBJECT14_H

#include "common.h"
#include "battle.h"
#include "battle/bc_object11.h"

#define BATTLE_SLOT_FLAG_UNK08 0x8
#define BATTLE_SLOT_UNK02_FLAG_UNK10 0x10

void func_800C65A8(void);

/**
 * @file
 * @brief Battle sound-effect callbacks.
 */

extern s32 D_800F1B90;
extern DR_STP D_800F1B98;
extern s32 D_800E3F7C;
extern s32 D_800E3F80;
extern s16 D_800FA504[];
extern DRAWENV D_800FA508[2];
extern s16 D_800FA504[];
extern u8 D_800E3F78;

void func_800C52D0(s32 arg0, void *arg1);

void func_800C5188(u8 *arg0);

/** @brief Clear @c D_800F1B90 and register the callback with mode 1. */
void func_800C5304(s32 a0, void *a1);

void func_800C5338(s32 arg0);

void func_800C550C(BattleEffectSlot *arg0, s32 arg1, s32 arg2);

void func_800C5758(BattleEffectSlot *arg0, s32 arg1);

void func_800C599C(u16 *arg0, s32 arg1);

s32 func_800C5A34(BattleEffectSlot *arg0, s32 arg1, s32 arg2);

s32 func_800C4A64(BattleEffectSlot *arg0, s32 arg1);

u8 func_800C4B78(D_800F16A4_Struct *arg0, s32 arg1);

void func_800C4D70(D_800F16A4_Struct *arg0, u8 arg1);

s32 func_800C5A94(s32 arg0, s32 arg1);

struct func_800B4E54_arg0;

s32 func_800C5B88(struct func_800B4E54_arg0 *a0);

void func_800C5BC8(BattleEffectSlot *arg0);

void func_800C5E68(BattleEffectSlot *arg0);

void func_800C66E4(void);

// func_800B8BEC passes a zero and func_800B28C8 passes nothing, so the match needs this without a parameter list.
void func_800C674C();

void func_800C599C(u16 *arg0, s32 arg1);

void func_800C675C(void);

void func_800C6D3C(s32 a0, s32 a1, s32 a2, s32 a3);

void func_800C6DEC(BattleEffectSlot *arg0, SVECTOR *arg1);

s32 func_800C6EAC(VECTOR *arg0, VECTOR *arg1, VECTOR *arg2);

void func_800C6F88(s32 arg0, MATRIX *arg1, VECTOR *arg2);

s32 func_800C63D4(BattleEffectSlot *arg0, s32 arg1);

s32 func_800C6480(BattleEffectSlot *arg0);

typedef struct {
    /** 0x00 */ DR_AREA unk0;
    /** 0x0C */ DR_OFFSET unkC;
} func_800C6AA4_arg2;

func_800C6AA4_arg2 *func_800C6AA4(P_TAG *arg0, RECT *arg1, func_800C6AA4_arg2 *arg2);

/** @brief Look up a word from the @c D_800E662C array. */
s32 *func_800C6B1C(s32 idx);

typedef struct {
    /** 0x00 */ DR_AREA unk0;
    /** 0x0C */ DR_OFFSET unkC;
} func_800C6AA4_arg2;

func_800C6AA4_arg2 *func_800C6AA4(P_TAG *arg0, RECT *arg1, func_800C6AA4_arg2 *arg2);

void func_800C6B38(s32 arg0, s32 arg1, s32 arg2);

void func_800C7134(s32 arg0, SVECTOR *arg1, VECTOR *arg2);

typedef struct {
    /** 0x000 */ VECTOR unk0[12];
    /** 0x0C0 */ VECTOR unkC0[12];
    /** 0x180 */ VECTOR unk180;
} func_800C71D8_arg1;

void func_800C71D8(s32 arg0, func_800C71D8_arg1 *arg1, SVECTOR *arg2, s32 arg3);

#endif /* BATTLE_BC_OBJECT14_H */
