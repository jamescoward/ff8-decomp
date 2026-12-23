#ifndef BC_OBJECT17_H
#define BC_OBJECT17_H

#include "common.h"
#include "battle.h"
#include "psxsdk/libgpu.h"
#include "ui/sprite.h"

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ u32 unk4;
    /** 0x8 */ s16 unk8;
    /** 0xA */ s16 unkA;
    /** 0xC */ u8 unkC[4];
    /** 0x10 */ u8 unk10[4];
} func_800D1940_view;

typedef struct {
    /** 0x00 */ u8 *unk0;
    /** 0x04 */ u8 *unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ func_800D1940_view unk14[2];
    /** 0x3C */ u8 unk3C;
    /** 0x3D */ u8 unk3D;
    /** 0x3E */ u8 unk3E;
    /** 0x3F */ u8 unk3F;
    /** 0x40 */ s16 unk40;
    /** 0x42 */ s16 unk42;
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
    /** 0x48 */ s8 unk48;
    /** 0x49 */ u8 unk49;
    /** 0x4A */ u8 pad4A[2];
    /** 0x4C */ u16 unk4C;
    /** 0x4E */ u16 unk4E;
    /** 0x50 */ u8 unk50;
    /** 0x51 */ u8 unk51;
    /** 0x52 */ u8 unk52;
    /** 0x53 */ u8 unk53;
    /** 0x54 */ u8 unk54[16];
    /** 0x64 */ u8 unk64[4];
    /** 0x68 */ u8 unk68;
    /** 0x69 */ u8 pad69[3];
} D_80103420_Struct;

extern D_80103420_Struct D_80103420[];

// Bits of the halfword at 0x1C of the battle scratchpad view (getScratchAddr(0xE4)).
#define BATTLE_SCRATCH_UNK1C_FLAG_UNK4 0x4

// Bits of the halfword at 0x1E of the battle scratchpad view (getScratchAddr(0xE4)).
#define BATTLE_SCRATCH_UNK1E_FLAG_UNK1 0x1
#define BATTLE_SCRATCH_UNK1E_FLAG_UNK2 0x2
#define BATTLE_SCRATCH_UNK1E_FLAG_UNK4 0x4
#define BATTLE_SCRATCH_UNK1E_FLAG_UNK8 0x8
#define BATTLE_SCRATCH_UNK1E_FLAG_UNK40 0x40
#define BATTLE_SCRATCH_UNK1E_FLAG_UNK80 0x80
#define BATTLE_SCRATCH_UNK1E_FLAG_UNK100 0x100
#define BATTLE_SCRATCH_UNK1E_FLAG_UNK200 0x200
#define BATTLE_SCRATCH_UNK1E_FLAG_UNK400 0x400
#define BATTLE_SCRATCH_UNK1E_FLAG_UNK800 0x800
#define BATTLE_SCRATCH_UNK1E_FLAG_UNK1000 0x1000

// Bits of the byte at 0x26 of the battle scratchpad view (getScratchAddr(0xE4)).
#define BATTLE_SCRATCH_UNK26_FLAG_UNK1 0x1
#define BATTLE_SCRATCH_UNK26_FLAG_UNK2 0x2
#define BATTLE_SCRATCH_UNK26_FLAG_UNK4 0x4
#define BATTLE_SCRATCH_UNK26_FLAG_UNK8 0x8

extern RECT D_800FB420;
extern u8 D_800FB42C;

s32 func_800CFF2C(s32 a0);

s32 func_800CFF7C(s32 a0);

void func_800D056C(s32 a0);

void func_800D0608(void); /* overlay VSync handler (RENDER_BATTLE) */

extern void func_800D0F74(void);
extern void func_800D0814(s32 arg0, s32 arg1);

void func_800D0844(s32 arg0, s32 arg1);

void func_800D11D4(s32 a0);

s32 func_800D1344(void);

#define FUNC_800D0760_FLAG_1 0x1
#define FUNC_800D0760_FLAG_2 0x2
#define FUNC_800D0760_FLAG_4 0x4

void func_800D0760(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

#define FUNC_800D0D54_ARG3_FLAG_4000000 0x4000000

void func_800D0D54(u32 *arg0, s32 arg1, u8 *arg2, u32 arg3);

void func_800D0B24(void);

s32 func_800D0EF8(void);

s32 func_800D121C(s32 a0);

void func_800D13CC(void);

s32 func_800D135C(s32 a0);

void func_800D08E4(s32 arg0);

void func_800D0FB0(void);

void func_800D0904(P_TAG *arg0);

void func_800D0970(P_TAG *arg0, DRAWENV *arg1, s32 arg2);

void func_800D09F0(s32 arg0, DISPENV *arg1, DRAWENV *arg2, DRAWENV *arg3);

void *func_800D15B4(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

void func_800D1940(s32 arg0, D_80103420_Struct *arg1, s32 arg2, s32 arg3);

void func_800D18B0(void);

void func_800D1A20(void);

struct func_800D22C8_arg0;

TSPRT *func_800D22C8(struct func_800D22C8_arg0 *arg0, u32 *arg1, TSPRT *arg2);

void func_800D2ED4(RECT *arg0);
void func_800D2EF4(RECT *arg0);

TSPRT *func_800D2F14(u32 *arg0, TSPRT *arg1, void *arg2, s32 arg3);

struct func_800D1E74_arg2;

TSPRT *func_800D1E74(void *arg0, TSPRT *arg1, struct func_800D1E74_arg2 *arg2, s32 arg3, s32 arg4);

TSPRT *func_800D1F70(u32 *arg0, TSPRT *arg1, D_80103420_Struct *arg2, s32 arg3, s32 arg4);

TSPRT *func_800D2044(u32 *arg0, TSPRT *arg1, D_80103420_Struct *arg2, s32 arg3, s32 arg4);

TSPRT *func_800D2464(u32 *arg0, TSPRT *arg1, u32 arg2, u32 arg3);

u32 func_800D261C(u32 *arg0, u32 arg1, u32 arg2);

struct func_800D26C4_arg0;

TSPRT *func_800D26C4(struct func_800D26C4_arg0 *arg0, u32 *arg1, TSPRT *arg2);

void func_800D3044(D_80103420_Struct *arg0, s32 arg1);

void func_800D3090(s32 index, s32 val);

void func_800D3164(void);

void func_800D0530(void);

#endif /* BC_OBJECT17_H */