#ifndef BATTLE_BC_OBJECT10_H
#define BATTLE_BC_OBJECT10_H

#include "effect.h"

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
} func_800B4BAC_entry;

typedef struct {
    /** 0x00 */ u8 pad0[4];
    /** 0x04 */ s32 unk04[11];
} func_800B4BAC_buffer;

typedef struct func_800B9BF8_block {
    /** 0x00 */ u8 unk0[0x10000];
} func_800B9BF8_block;

typedef struct D_800F05F0_Entry {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ union {
        /** 0x08 */ s32 word;
        /** 0x08 */ u8 *ptr;
    } unk8;
    /** 0x0C */ union {
        struct {
            /** 0x0C */ u8 *unkC;
            /** 0x10 */ u8 *unk10;
            /** 0x14 */ u8 *unk14;
            /** 0x18 */ u8 *unk18;
        } ptr;
        /** 0x0C */ EffectMesh mesh;
    } unkC;
    /** 0x1C */ u8 *unk1C[2];
    /** 0x24 */ u8 unk24;
    /** 0x25 */ u8 pad25[0x3];
    /** 0x28 */ u8 *unk28;
    /** 0x2C */ u8 *unk2C;
    /** 0x30 */ u8 *unk30;
} D_800F05F0_Entry;

#define FUNC_800B4BAC_ENTRY_COUNT 6
#define FUNC_800B4BAC_SLOT_COUNT 3

extern func_800B4BAC_entry D_800E3D20[FUNC_800B4BAC_ENTRY_COUNT];
extern func_800B4BAC_buffer func_801A0000;
extern func_800B9BF8_block D_80170000[];
extern s16 *D_800E3E24[];
extern s16 *D_800E3E50[];

typedef struct {
    /** 0x0 */ s16 unk0 : 1;
    /** 0x0 */ s16 unk1 : 5;
    /** 0x0 */ s16 unk6 : 10;
} func_800B717C_arg1;

typedef struct func_800B8A98_Node {
    /** 0x00 */ struct func_800B8A98_Node *unk0;
    /** 0x04 */ s32 unk4; // a func_800B8754_entry pointer, kept as the integer the list functions pass around
} func_800B8A98_Node;

typedef struct func_800B88A0_arg0 {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ func_800B8A98_Node unk8[1];
} func_800B88A0_arg0;

typedef struct func_800B8754_entry {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ union {
        /** 0x04 */ BattleEntity *entity;
        /** 0x04 */ u8 *ptr;
        /** 0x04 */ void (*func)(s32);
    } unk4;
    /** 0x08 */ union {
        /** 0x08 */ SoundCmd cmd;
        /** 0x08 */ s32 word;
        /** 0x08 */ struct {
            /** 0x08 */ s16 unk8;
            /** 0x0A */ u8 unkA;
            /** 0x0B */ u8 unkB;
        } half;
    } unk8;
} func_800B8754_entry;

#define FUNC_800B8754_ENTRY_UNK1_UNKFF 0xFF

#define FUNC_800B4E54_RESULT_8 8
#define FUNC_800B4E54_RESULT_15 15

typedef struct func_800B4E54_arg0 {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ BattleEntity *unk4;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ union {
        /** 0x0A */ s16 unkA;
        /** 0x0A */ u8 byte[2];
    } unkA;
} func_800B4E54_arg0;

typedef struct func_800B8798_arg0 {
    /** 0x00 */ func_800B88A0_arg0 *unk0;
    /** 0x04 */ func_800B8A98_Node *unk4;
    /** 0x08 */ func_800B8754_entry *unk8;
    /** 0x0C */ s16 unkC;
} func_800B8798_arg0;

typedef struct func_800B921C_arg0 {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ s32 unk4[1];
} func_800B921C_arg0;

typedef union {
    /** 0x00 */ u16 hw;
    /** 0x00 */ u8 b[2];
} D_800F02F4_Type;

#define D_800F02F4_FLAG_8000 0x8000

extern s16 D_800F0290[];
extern s32 D_800EF7E8;
extern s32 D_800EF734;
#define D_800EF734_FLAG_1 0x1
#define D_800EF734_FLAG_2 0x2
#define D_800EF734_FLAG_4 0x4
#define D_800EF734_FLAG_8 0x8
extern u8 D_800F1A24;
extern u8 D_800F1A2D;
extern u8 D_800F1A2C;
extern SVECTOR D_800F02B0;
extern SVECTOR D_800F02A8;
extern D_800F02F4_Type D_800F02F4;
extern s32 D_800F1A20;
extern s32 D_800F1A28;
extern u16 D_800F1A1A;
extern u16 D_800F1A1C;
#define D_800F1A1C_FLAG_UNK1 0x1
#define D_800F1A1C_FLAG_UNK2 0x2
#define D_800F1A1C_FLAG_UNK4 0x4
extern s16 D_800F1A64;
extern s16 D_800F1A66;
extern u8 D_800F16BD;

typedef struct func_800B9BF8_data {
    /** 0x00 */ EffectMesh unk0;
    /** 0x10 */ EffectMesh unk10;
    /** 0x20 */ u8 unk20[0x2000];
    /** 0x2020 */ u8 unk2020[0x1000];
} func_800B9BF8_data;

extern func_800B9BF8_data *D_800F0860;

void func_800B650C(void);
void func_800B9114(s32 arg0);
void func_800B67D4(void);
void func_800BAEDC(void);
void func_800BAE28(s32 arg0);
void func_800BAE6C(void);
void func_800B7C48(void);
void func_800B7D20(s32 arg0);
void func_800B79B8(void);
void func_800B789C(u16 *arg0, s32 arg1);
s32 func_800B717C(s32 arg0, func_800B717C_arg1 arg1);
void func_800B56B8(struct BattleEffectSlot *a0);
void func_800B5C10(struct BattleEffectSlot *a0, s32 a1);
void func_800B5C70(struct BattleEffectSlot *a0, s32 a1, s32 a2);
u8 *func_800B84C8(void);
void *func_800B853C(void *task);

s32 func_800B51F8(VECTOR *arg0, MATRIX *arg1);

s32 func_800B5528(SVECTOR *arg0, SVECTOR *arg1);

/**
* @file
* @brief Battle audio list structures.
*/
SoundCmd* func_800B8564(s16 arg0, u8 arg1, BattleEntity *arg2);

void func_800B86C0(func_800B8798_arg0 *a0, func_800B88A0_arg0 *a1, func_800B8754_entry *a2, s32 a3);

void *func_800B8798(func_800B8798_arg0 *a0, s32 a1);

s32 func_800B872C(func_800B8798_arg0 *arg0);
func_800B8754_entry *func_800B87E4(func_800B8798_arg0 *arg0);
void func_800B8838(func_800B8798_arg0 *arg0);

void func_800B6334(struct BattleEffectSlot *arg0);

/** @brief Initialize a linked-list array of @p count entries at @p a0. */
void func_800B8870(func_800B88A0_arg0 *a0, s32 count);

/** @brief Allocate a handler for @c func_800B8BEC and store its parameters. */
void func_800B8F4C(s32 a0);

void func_800B8F98(s32 a0);

void func_800B8FE4(s32 arg0);

void func_800B6A9C(void);
void func_800B6954(void);

struct EffectMesh;

void func_800BAD28(struct EffectMesh *arg0);

s32 func_800BAAA4(void);

#define FUNC_800BAAC8_ARG0_FLAG_1000 0x1000

void func_800BAAC8(s32 arg0, s32 arg1, BattleEntity *arg2);

s32 func_800B5604(BattleEffectSlot *arg0);
void func_800B64E0(void);

void func_800B9174(u8 *a0);

void func_800B91B4(s32 size);

void func_800B9048(s32 a0);

#endif /* BATTLE_BC_OBJECT10_H */
