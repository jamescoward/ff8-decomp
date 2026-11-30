#ifndef BATTLE_BC_OBJECT11_H
#define BATTLE_BC_OBJECT11_H

#include "common.h"

typedef struct {
    /** 0x00 */ u8 unk0[8];
    /** 0x08 */ u8 *unk8;
    /** 0x0C */ u8 *unkC;
    /** 0x10 */ u8 unk10;
    /** 0x11 */ u8 unk11;
} D_800F16A4_Struct;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ D_800F16A4_Struct *unk4;
    /** 0x08 */ u8 unk8;
    /** 0x09 */ u8 unk9;
    /** 0x0A */ u8 unkA;
    /** 0x0B */ u8 unkB;
} D_800F1698_Struct;

extern D_800F16A4_Struct *D_800F16A4;
extern D_800F1698_Struct D_800F1698;

void func_800BB024(u8 *arg0, u16 *arg1);

void func_800BAEE8(void);

/**
 * @file
 * @brief Battle model animation: TIM uploads, posing and OT output.
 */

/** @brief Queue the TIM at @p tim for the renderer to upload. */
void func_800BB084(u8 *tim);

/**
 * @brief Link @p slot's posed model into an ordering table.
 *
 * @param slot One 0x9C-byte battle entity record.
 * @return The new head of the list @p head came from.
 */
s32 func_800BC060(void *slot, u8 *buf, s32 mode, s32 head);

/** @brief Step @p anim by one frame. */
void func_800BC420(u8 *anim);

void func_800BC7D4(struct BattleEffectSlot *slot);

s32 func_800BD06C(struct BattleEffectSlot *slot);

void func_800BD0B4(struct BattleEffectSlot *slot, u8 arg1);

s32 func_800BD304(void);

void func_800BD658(s32 arg0);

/** @brief Report whether @p anim can be posed at an explicit frame. */
s32 func_800BCA3C(u8 *anim, u8 *state);

/** @brief Pose @p anim at @p frame. */
void func_800BCF6C(u8 *anim, u8 *state, s16 frame);

#endif /* BATTLE_BC_OBJECT11_H */
