#ifndef BATTLE_BC_OBJECT10_H
#define BATTLE_BC_OBJECT10_H

func_800B650C();
func_800BAE6C();
func_800B7C48();
u8 *func_800B84C8(void);

s32 func_800B51F8(VECTOR *arg0, MATRIX *arg1);

/**
* @file
* @brief Battle audio list structures.
*/
SoundCmd* func_800B8564(s16, u8);

void func_800B86C0(u8 *a0, u8 *a1, u8 *a2, s32 a3);

struct func_800B8798_arg0;

void func_800B8798(struct func_800B8798_arg0 *a0, s32 a1);

/** @brief Initialize a linked-list array of @p count entries at @p a0. */
void func_800B8870(u8 *a0, s32 count);

/** @brief Allocate a handler for @c func_800B8BEC and store its parameters. */
void func_800B8F4C(s32 a0);

#endif /* BATTLE_BC_OBJECT10_H */
