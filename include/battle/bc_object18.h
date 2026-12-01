#ifndef BATTLE_BC_OBJECT18_H
#define BATTLE_BC_OBJECT18_H

#include "common.h"
#include "ui/sprite.h"

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 pad1[2];
    /** 0x03 */ u8 unk3;
} func_800D5580_arg2;

extern u8 *D_80103338;

void func_800D4038(s32 arg0);
void func_800D475C(void);

TSPRT *func_800D5580(void *arg0, TSPRT *arg1, func_800D5580_arg2 *arg2, u8 *arg3);
TSPRT *func_800D60F4(u32 *arg0, TSPRT *arg1);

void func_800D5840(s32 a0, s32 a1);
void func_800D5B3C(void);
void func_800D5C28(s32 a0, void (*a1)(), void (*a2)(), void (*a3)());
void func_800D5C60(s16 *arg0);
void func_800D5D84(s32 a0);
void func_800D5DD8(s32 arg0);
void func_800D5E48(void);
s32 func_800D4110(void);

#endif /* BATTLE_BC_OBJECT18_H */
