#ifndef BATTLE_BC_OBJECT18_H
#define BATTLE_BC_OBJECT18_H

#include "common.h"
#include "battle.h"
#include "battle/bc_object17.h"
#include "ui/sprite.h"

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 pad1[2];
    /** 0x03 */ u8 unk3;
} func_800D5580_arg2;

typedef struct {
    /** 0x00 */ u32 unk00;
    /** 0x04 */ BattleCommand *unk04;
    /** 0x08 */ BattleCommand *unk08;
    /** 0x0C */ BattleCommand *unk0C;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ u8 unk12;
    /** 0x13 */ u8 unk13;
    /** 0x14 */ s8 unk14;
    /** 0x15 */ s8 unk15;
    /** 0x16 */ u8 unk16;
    /** 0x17 */ u8 unk17;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ u8 unk1A;
    /** 0x1B */ u8 unk1B;
    /** 0x1C */ u8 unk1C;
    /** 0x1D */ u8 unk1D;
    /** 0x1E */ u8 unk1E;
    /** 0x1F */ u8 unk1F;
    /** 0x20 */ u8 unk20;
    /** 0x21 */ u8 unk21;
    /** 0x22 */ u8 unk22;
    /** 0x23 */ u8 unk23;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ s16 unk26;
    /** 0x28 */ s16 unk28;
    /** 0x2A */ u8 unk2A;
    /** 0x2B */ u8 unk2B;
    /** 0x2C */ u8 unk2C;
} D_80103308_Struct;

#define D_80103308_UNK1A_UNK40 0x40

extern u8 *D_80103338;
extern D_80103308_Struct D_80103308;

TSPRT *func_800D365C(u32 *arg0, TSPRT *arg1);

s32 func_800D3C5C(s32 index);
u16 func_800D3C98(s32 index);
u16 func_800D3CD4(s32 index);
void func_800D3D10(void);
void func_800D3D1C(void);
s32 func_800D3D3C(void);
void func_800D3E18(s32 a0);
void func_800D3E58(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
void func_800D3EE8(void);
void func_800D3F70(void);
void func_800D3F78(void);
void func_800D4038(s32 arg0);
s32 func_800D40EC(void);
void func_800D475C(void);

TSPRT *func_800D5580(void *arg0, TSPRT *arg1, BattleCommand *arg2, u8 *arg3);
TSPRT *func_800D60F4(u32 *arg0, TSPRT *arg1);
TSPRT *func_800D6938(void *arg0, TSPRT *arg1);

void func_800D422C(D_80103420_Struct *a0);
TSPRT *func_800D5840(u32 *arg0, TSPRT *arg1);
void func_800D5B3C(void);
void func_800D5C28(s32 a0, void (*a1)(), TSPRT *(*a2)(), TSPRT *(*a3)(u32 *, TSPRT *));
void func_800D5C60(RECT *arg0);
void func_800D5D08(s32 arg0, s32 arg1);
void func_800D5D84(s32 a0);
void func_800D5DD8(s32 arg0);
void func_800D5E48(void);
s32 func_800D6090(void);
void func_800D60A0(s32 arg0);
s32 func_800D4110(void);
TSPRT *func_800D69BC(u32 *arg0, TSPRT *arg1);
s32 func_800D6AEC(s32 arg0);

void func_800D32E8(s32 a0, s32 a1);

void func_800D325C(void);

void func_800D3BB8(void);

void *func_800D6294(P_TAG *arg0, void *arg1);

void func_800D6310(void);

#endif /* BATTLE_BC_OBJECT18_H */
