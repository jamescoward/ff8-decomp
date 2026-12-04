#ifndef BATTLE_BC_OBJECT10_H
#define BATTLE_BC_OBJECT10_H

#define D_800EF724_FLAG_8000 0x8000

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
} func_800B7C48_vec;

typedef struct {
    /** 0x0 */ s16 unk0 : 1;
    /** 0x0 */ s16 unk1 : 5;
    /** 0x0 */ s16 unk6 : 10;
} func_800B717C_arg1;

extern u8 *D_800F085C;
extern u8 D_800F1A24;
extern SVECTOR D_800E3D70;
extern SVECTOR D_800E3D78;
extern func_800B7C48_vec D_800F02C0;

void func_800B650C(void);
void func_800B67D4(void);
void func_800BAEDC(void);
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

s32 func_800B51F8(VECTOR *arg0, MATRIX *arg1);

s32 func_800B5528(SVECTOR *arg0, SVECTOR *arg1);

/**
* @file
* @brief Battle audio list structures.
*/
SoundCmd* func_800B8564(s16, u8);

void func_800B86C0(u8 *a0, u8 *a1, u8 *a2, s32 a3);

struct func_800B8798_arg0;

void func_800B8798(struct func_800B8798_arg0 *a0, s32 a1);

struct func_800B6334_arg0;

void func_800B6334(struct func_800B6334_arg0 *arg0);

/** @brief Initialize a linked-list array of @p count entries at @p a0. */
void func_800B8870(u8 *a0, s32 count);

/** @brief Allocate a handler for @c func_800B8BEC and store its parameters. */
void func_800B8F4C(s32 a0);

void func_800B8FE4(s32 arg0);

void func_800B6A9C(void);
void func_800B6954(void);

struct EffectMesh;

void func_800BAD28(struct EffectMesh *arg0);

s32 func_800BAAA4(void);

void func_800BAAC8(s32 arg0, s32 arg1, BattleEntity *arg2);

#endif /* BATTLE_BC_OBJECT10_H */
