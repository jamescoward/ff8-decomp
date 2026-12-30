#ifndef EFFECT_EFFECT_087_ED38_H
#define EFFECT_EFFECT_087_ED38_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"
#include "psxsdk/libgte.h"
#include "effect/lib/entity.h"
#include "battle/bc_object11.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_087_1F20.h"
#include "effect/effect_087_DB98.h"
#include "effect/lib/func_801A520C.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "battle/bc_object16.h"
#include "battle/bc_object14.h"
#include "effect/lib/common.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/rotz.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "battle/bc_object12.h"
#include "effect/lib/step.h"
#include "effect/lib/rot.h"
#include "battle/bc_object1.h"
#include "battle/bc_object12b.h"
#include "effect/lib/particle.h"
#include "effect/effect_087_5150.h"
#include "effect/effect_087_6550.h"
#include "effect/lib/func_801A29E8.h"

typedef struct {
    /** 0x000 */ u8 *unk0[32];
    /** 0x080 */ u8 *unk80[32];
    /** 0x100 */ u8 *unk100;
    /** 0x104 */ u8 *unk104[4];
    /** 0x114 */ u8 *unk114[4];
    /** 0x124 */ u8 *unk124[8];
    /** 0x144 */ u8 *unk144[8];
    /** 0x164 */ s16 unk164;
    /** 0x166 */ s16 unk166;
    /** 0x168 */ s16 unk168;
    /** 0x16A */ u8 unk16A;
} D_801E9928_Struct;

extern D_801E9928_Struct *D_801E9928;

extern func_800B2A84_List D_801EAAAC;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u8 pad6[2];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 *unkC;
} D_801E992C_Struct;

extern D_801E992C_Struct *D_801E992C;

extern D_801E992C_Struct D_801E31C8[];

extern D_801E9928_Struct D_801E97BC;

extern u8 D_801BA1A0[];

extern s32 D_801E97A0;

extern BattleSpriteAnim D_801B6D48;

// func_801AEE3C reads its request as this record instead of an EffectDrawRequest: it
// starts with a whole matrix, not a pointer to one.
typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x28];
    /** 0x48 */ SVECTOR *unk48;
    /** 0x4C */ u8 pad4C[0x14];
} func_801AEE3C_arg2;

extern SVECTOR D_801EAABC[];

extern s16 D_801E321C;

extern s16 D_801E321E;

extern u8 *D_801E97AC;

extern func_800B2A84_List D_801E9AEC;

extern func_800B2A84_List D_801E999C;

extern func_800B2A84_List D_801EFC5C;

extern func_800B2A84_List D_801ECB3C;

extern func_800B2A84_List D_801EFACC;

extern func_800B2A84_List D_801F0A9C;

extern func_800B2A84_List D_801E9D7C;

extern u8 *D_801EA854;

extern u8 *D_801EA85C;

extern u8 *D_801EA858;

extern u8 *D_801EA860;

/**
 * The 0x25C-byte task that func_801AFC08 spawns keeps a model pointer, a word and an s16 at 0x74, 0x78 and 0x82, where
 * EffectEntity has two s16s and padding. From 0x94 to its end it is a pose buffer, where EffectEntity has an
 * attachment and other fields.
 */
typedef struct {
    /** 0x00 */ u8 pad00[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ u8 pad24[0x29 - 0x24];
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad2A[0x50 - 0x2A];
    /** 0x50 */ VECTOR unk50;
    /** 0x60 */ u8 pad60[0x74 - 0x60];
    /** 0x74 */ EffectPoseModel *unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ u8 pad7C[0x80 - 0x7C];
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x8A - 0x84];
    /** 0x8A */ s16 unk8A;
    /** 0x8C */ u8 pad8C[0x94 - 0x8C];
    /** 0x94 */ s32 unk94[107];
    /** 0x240 */ BattleEffectSlot *unk240;
    /** 0x244 */ u8 pad244[0x25C - 0x244];
} func_801AFEDC_arg0;

typedef struct {
    /** 0x00 */ s16 *unk0;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ s16 unk26;
    /** 0x28 */ s16 unk28;
    /** 0x2A */ s16 unk2A;
    /** 0x2C */ s16 unk2C;
    /** 0x2E */ s16 unk2E;
    /** 0x30 */ s16 unk30;
    /** 0x32 */ s16 unk32;
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ s16 unk3A;
    /** 0x3C */ s16 unk3C;
    /** 0x3E */ s16 unk3E;
    /** 0x40 */ s16 unk40;
    /** 0x42 */ s16 unk42;
    /** 0x44 */ s16 unk44;
    /** 0x46 */ u8 pad46[2];
} func_801B16DC_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0x04];
    /** 0x04 */ s32 unk04;
    /** 0x08 */ s32 unk08;
    /** 0x0C */ s32 unk0C;
    /** 0x10 */ s32 unk10;
} func_801B235C_arg1;

extern s32 D_801EA850;

typedef struct {
    /** 0x00 */ s16 **unk0;
    /** 0x04 */ s16 *unk4;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
} D_801E3218_track; /* 0x14 */

typedef struct {
    /** 0x00 */ D_801E3218_track unk0[4];
    /** 0x50 */ s16 *unk50;
    /** 0x54 */ SVECTOR unk54;
    /** 0x5C */ SVECTOR unk5C;
    /** 0x64 */ SVECTOR unk64;
    /** 0x6C */ SVECTOR unk6C;
    /** 0x74 */ SVECTOR unk74;
    /** 0x7C */ SVECTOR unk7C;
    /** 0x84 */ u8 pad84[0xA4 - 0x84];
    /** 0xA4 */ SVECTOR unkA4;
    /** 0xAC */ func_801B16DC_arg0 *unkAC;
    /** 0xB0 */ u8 padB0[0xB4 - 0xB0];
    /** 0xB4 */ s16 unkB4;
    /** 0xB6 */ s16 unkB6;
    /** 0xB8 */ s16 unkB8;
    /** 0xBA */ s16 unkBA;
    /** 0xBC */ s16 unkBC;
    /** 0xBE */ s16 unkBE;
    /** 0xC0 */ s16 unkC0;
    /** 0xC2 */ s16 unkC2;
    /** 0xC4 */ s16 unkC4;
    /** 0xC6 */ s16 unkC6;
    /** 0xC8 */ s16 unkC8;
    /** 0xCA */ s16 unkCA;
    /** 0xCC */ s16 unkCC;
    /** 0xCE */ s16 unkCE;
    /** 0xD0 */ s16 unkD0;
    /** 0xD2 */ s16 unkD2;
    /** 0xD4 */ s16 unkD4;
    /** 0xD6 */ s16 unkD6;
    /** 0xD8 */ s16 unkD8;
    /** 0xDA */ s16 unkDA;
    /** 0xDC */ s16 unkDC;
    /** 0xDE */ s16 unkDE;
    /** 0xE0 */ s16 unkE0;
    /** 0xE2 */ s16 unkE2;
    /** 0xE4 */ s16 unkE4;
    /** 0xE6 */ s16 unkE6;
    /** 0xE8 */ s16 unkE8;
    /** 0xEA */ u8 padEA[0xEC - 0xEA];
} D_801E3218_Struct;

extern D_801E3218_Struct *D_801E3218;

extern s32 D_801E979C;

EffectEntity *func_801AFC08(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2, s16 arg3, s16 arg4, s16 arg5);

s32 func_801B00B8(EffectEntity *entity);

s32 func_801B0234(EffectEntity *entity);

void func_801B02D4(s32 arg0);

s32 func_801B04E0(void);

void func_801B0534(void);

s32 func_801B0944(EffectEntity *entity);

s32 func_801B1190(void);

void func_801B16AC(void);

void func_801B16D4(void);

void func_801B16DC(func_801B16DC_arg0 *arg0, SVECTOR *arg1, s16 arg2);

s32 func_801B1EDC(EffectEntity *entity);

void func_801B235C(func_801B235C_arg0 *arg0, func_801B235C_arg1 *arg1, u16 arg2);

void func_801B241C(EffectEntity *entity, s16 arg1);

s32 func_801B2450(EffectEntity *entity);

s32 func_801B24EC(EffectEntity *entity);

s32 func_801B254C(func_801B235C_arg0 *arg0, func_800BB368_out *arg1, s32 arg2);

#endif /* EFFECT_EFFECT_087_ED38_H */
