#ifndef BATTLE_BC_OBJECT20_H
#define BATTLE_BC_OBJECT20_H

#include "common.h"
#include "battle.h"
#include "ui/sprite.h"
#include "psxsdk/libgte.h"

typedef struct {
    /** 0x00 */ u8 unk0[4];
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 unk5;
    /** 0x06 */ u8 unk6;
    /** 0x07 */ u8 unk7;
} D_801032A0_unkC;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
} func_800D85B4_arg2;

typedef struct {
    /** 0x00 */ union {
        /** 0x00 */ BattleCommandArgument *(*fn)(s32);
        /** 0x00 */ BattleCommandArgument *ptr;
    } unk00;
    /** 0x04 */ union {
        /** 0x00 */ s16 half;
        /** 0x00 */ struct {
            /** 0x00 */ u8 unk04;
            /** 0x01 */ u8 unk05;
            /** 0x02 */ u8 unk06;
            /** 0x03 */ u8 unk07;
        } byte;
        /** 0x00 */ struct {
            /** 0x00 */ s16 unk04;
            /** 0x02 */ s16 unk06;
        } sv;
        /** 0x00 */ u8 *(*fn)(s32);
    } unk04;
    /** 0x08 */ union {
        /** 0x00 */ u8 *(*fn)(s32);
        /** 0x00 */ struct {
            /** 0x00 */ s8 unk08;
            /** 0x01 */ u8 unk09;
            /** 0x02 */ u8 unk0A;
            /** 0x03 */ u8 unk0B;
        } bytes;
    } unk08;
    /** 0x0C */ D_801032A0_unkC unk0C;
    /** 0x14 */ u8 unk14;
    /** 0x15 */ u8 unk15;
    /** 0x16 */ u8 unk16;
    /** 0x17 */ u8 unk17;
    /** 0x18 */ union {
        /** 0x00 */ s16 sv;
        /** 0x00 */ u8 b;
    } unk18;
    /** 0x1A */ u8 unk1A;
    /** 0x1B */ s8 unk1B;
    /** 0x1C */ u8 unk1C[4];
    /** 0x20 */ union {
        /** 0x00 */ struct {
            /** 0x00 */ u8 unk20;
            /** 0x01 */ u8 unk21;
            /** 0x02 */ u8 unk22;
            /** 0x03 */ u8 unk23;
        } b;
        /** 0x00 */ struct {
            /** 0x00 */ s16 unk20;
            /** 0x02 */ s16 unk22;
        } sv;
    } unk20;
    /** 0x24 */ union {
        /** 0x00 */ struct {
            /** 0x00 */ u8 unk24;
            /** 0x01 */ u8 unk25;
            /** 0x02 */ u8 unk26;
            /** 0x03 */ u8 unk27;
        } b;
        /** 0x00 */ func_800D85B4_arg2 *ptr;
    } unk24;
    /** 0x28 */ union {
        /** 0x00 */ struct {
            /** 0x00 */ u16 unk28;
            /** 0x02 */ u16 unk2A;
        } uv;
        /** 0x00 */ func_800D85B4_arg2 *ptr;
    } unk28;
    /** 0x2C */ s16 unk2C;
    /** 0x2E */ u8 unk2E;
    /** 0x2F */ u8 unk2F;
    /** 0x30 */ s16 unk30;
    /** 0x32 */ u8 pad32[2];
    /** 0x34 */ s8 unk34[1]; // indexed up to the count at 0x24, so it runs past this size
} D_801032A0_Struct;

extern D_801032A0_Struct D_801032A0;
extern u16 D_80103160;

typedef struct {
    /** 0x00 */ s16 unk00;
    /** 0x02 */ s16 unk02;
    /** 0x04 */ u8 unk04;
    /** 0x05 */ u8 unk05;
    /** 0x06 */ u8 unk06;
    /** 0x07 */ u8 unk07;
    /** 0x08 */ u8 unk08;
    /** 0x09 */ u8 unk09;
    /** 0x0A */ u8 unk0A;
    /** 0x0B */ u8 unk0B;
    /** 0x0C */ s16 unk0C;
    /** 0x0E */ u16 unk0E;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
    /** 0x24 */ u8 unk24;
    /** 0x25 */ u8 unk25;
    /** 0x26 */ u8 unk26;
    /** 0x27 */ u8 unk27;
    /** 0x28 */ u8 unk28;
    /** 0x29 */ u8 pad29;
    /** 0x2A */ s16 unk2A;
} D_80103248_entry;

extern D_80103248_entry D_80103248[];

extern u8 D_80103238;

typedef union {
    /** 0x00 */ u8 unk00[4];
    /** 0x00 */ struct {
        s16 unk00;
        s16 unk02;
    } half;
} func_800DA984_buf_entry;

/**
 * @file
 * @brief Battle entity flag and status queries.
 */

void func_800D90B4(void);

void func_800DA3C0(D_801032A0_unkC *arg0);

s32 func_800DA574(void);

s32 func_800DA62C(s32 arg0);

s32 func_800DA744(s32 val);

/** @brief Initialize battle object 19 with its render and update callbacks. */
void func_800DA3F0(s32, s32, s32, s32, s32, BattleCommandArgument *(*)(s32));

TSPRT *func_800DC0CC(u32 *arg0, TSPRT *arg1);

TSPRT *func_800DBCBC(u32 *arg0, TSPRT *arg1);

s32 func_800DA574(void);

void func_800DA5AC(void);

void func_800DA5DC(void);

void func_800DC9E4(u16 arg0, SVECTOR *arg1, SVECTOR *arg2);

void func_800DCC08(void);

u16 func_800DCAA0(func_800DA984_buf_entry *arg0, s32 *arg1, u16 arg2);

s32 func_800DB140(u32 arg0, s32 arg1, s32 arg2, s32 arg3);

s32 func_800DB248(void);

s32 func_800DB280(void);

void func_800DBC88(s32 a0);

void func_800DC75C(s32 a0, u8 a1, u8 a2, s32 a3, s32 a4, s32 a5);

void func_800DC8B8(s32 a0, s32 a1, s32 a2, s32 a3, s32 arg5, s32 arg6);

s32 func_800DBF84(s32 a0, s32 a1);
s32 func_800DC030(s32 arg0, s32 arg1, s32 arg2);

void func_800DA984(func_800DA984_buf_entry *arg0, s32 *arg1, u16 arg2, u16 arg3);

void func_800DAA30(u16 arg0);

void func_800DC664(void);

void func_800DC798(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);

void func_800DC820(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);

extern u8 D_80103238;

void func_800DC3D0(void);

void func_800DC62C(void);

void func_800DD1A8(void);

#endif /* BATTLE_BC_OBJECT20_H */
