#ifndef BATTLE_BC_OBJECT11_H
#define BATTLE_BC_OBJECT11_H

#include "common.h"
#include "battle.h"

typedef struct {
    /** 0x00 */ u8 unk0[4];
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ SubEntry *unk8;
    /** 0x0C */ u8 *unkC;
    /** 0x10 */ u8 unk10;
    /** 0x11 */ u8 unk11;
} D_800F16A4_Struct;

#define D_800F16A4_UNK3_FLAG_80 0x80

struct func_800B4E54_arg0;

typedef struct {
    /** 0x00 */ u8 pad0[0xD];
    /** 0x0D */ u8 unkD;
    /** 0x0E */ u8 padE[2];
    /** 0x10 */ struct func_800B4E54_arg0 *unk10;
} func_800BECB0_arg0;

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

#define D_800F1698_UNK1_FLAG_1 0x1
#define D_800F1698_UNK1_FLAG_2 0x2

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
} D_800F1678_Struct;

struct EffectMesh;

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ s32 unk4;
} func_800BB368_out;

typedef struct {
    /** 0x00 */ s16 *unk00;
    /** 0x04 */ func_800BB368_out *unk04;
    /** 0x08 */ u16 unk08;
    /** 0x0A */ u16 unk0A;
    /** 0x0C */ u16 unk0C;
    /** 0x0E */ u16 unk0E;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ union {
        /** 0x00 */ s32 word;
        /** 0x00 */ CVECTOR cv;
        /** 0x00 */ struct {
            /** 0x00 */ u8 unk1C;
            /** 0x01 */ u8 unk1D;
            /** 0x02 */ u8 unk1E;
            /** 0x03 */ u8 unk1F;
        } byte;
    } unk1C;
    /** 0x20 */ u32 unk20;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 unk26;
    /** 0x28 */ u8 unk28;
    /** 0x29 */ u8 unk29;
    /** 0x2A */ u8 unk2A;
    /** 0x2B */ u8 unk2B;
} func_800BB1B4_arg1;

extern D_800F16A4_Struct *D_800F16A4;
extern SubEntry *D_800F16A8;
extern BattleEffectSlot *D_800F16AC;
extern u16 D_800F16B0;
extern u16 D_800F16B2;
extern u8 *D_800F16B4;
extern u8 D_800F16B8;
#define D_800F16B8_FLAG_UNK2 0x2
extern u8 D_800F16B9;
extern u8 D_800F16BB;
extern u8 D_800F16BC[];
extern D_800F1698_Struct D_800F1698;
extern u8 D_800F16A0;
extern u8 D_800F16A1;

// The overlay loaded into bc_object10.h's load buffer starts with its entry point, so the
// buffer's address is also called as a function.
#define FUNC_801A0000_ENTRY ((func_800B2A84_List *(*)(D_800F1698_Struct *))&func_801A0000)
extern D_800F1678_Struct D_800F1678;

void func_800BB024(RECT *arg0, u16 *arg1);

void func_800BB0DC(RECT *arg0, u16 *arg1);

void func_800BB140(RECT *arg0, s16 arg1, s16 arg2);

s32 func_800BB1B4(struct EffectMesh *arg0, func_800BB1B4_arg1 *arg1, u32 *arg2, s32 arg3, s32 arg4);

void func_800BBE48(BattleEffectSlot *arg0);

void func_800BB368(s16 **arg0, func_800BB368_out **arg1);

s32 func_800BB3F8(func_800BB1B4_arg1 *arg0, u32 *arg1, s32 arg2, s32 arg3);

void func_800BAEE8(void);

/**
 * @file
 * @brief Battle model animation: TIM uploads, posing and OT output.
 */

Tim *func_800BB084(void *tim);

/**
 * @brief Link @p slot's posed model into an ordering table.
 *
 * @param slot One 0x9C-byte battle entity record.
 * @return The new head of the list @p head came from.
 */
s32 func_800BC060(BattleEffectSlot *slot, u32 *buf, s32 mode, s32 head);

MATRIX *func_800BC3B8(MATRIX *arg0, VECTOR *arg1, MATRIX *arg2);

void func_800BC420(struct EffectAttachment *arg0);

void func_800BC7D4(struct BattleEffectSlot *slot);

s32 func_800BD06C(struct BattleEffectSlot *slot);

void func_800BD0B4(struct BattleEffectSlot *slot, s16 arg1);

void func_800BD230(void);

void func_800BD260(void);

s32 func_800BD2EC(void);

s32 func_800BD2D4(void);

s32 func_800BD304(void);

void func_800BD594(void);

void func_800BD5FC(void);

void func_800BD658(void);

void func_800BD508(void);

void func_800BD1B4(struct EffectAttachment *arg0, MATRIX *arg1);

s32 func_800BD464(void);

s32 func_800BD804(func_800BECB0_arg0 *arg0);

s32 func_800BDE28(func_800BECB0_arg0 *arg0);

s32 func_800BDF94(func_800BECB0_arg0 *arg0);

s32 func_800BE104(func_800BECB0_arg0 *arg0);

s32 func_800BE89C(func_800BECB0_arg0 *arg0);

s32 func_800BECB0(func_800BECB0_arg0 *arg0);

s32 func_800BEE78(func_800BECB0_arg0 *arg0);

s32 func_800BEFD0(func_800BECB0_arg0 *arg0);

/** @brief Report whether @p anim can be posed at an explicit frame. */
s32 func_800BCA3C(struct EffectAttachment *anim, struct EffectAttachment_unk00C *state);

/** @brief Pose @p arg0 at @p arg2. */
void func_800BCF6C(struct EffectAttachment *arg0, struct EffectAttachment_unk00C *arg1, s16 arg2);

s32 func_800BD040(struct BattleEffectSlot *a0, s32 a1);

void func_800BD2AC(void);

s32 func_800BD31C(void);

s32 func_800BD334(void);

s32 func_800BD3A0(void);

#endif /* BATTLE_BC_OBJECT11_H */
