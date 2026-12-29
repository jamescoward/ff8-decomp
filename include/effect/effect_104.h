#ifndef EFFECT_EFFECT_104_H
#define EFFECT_EFFECT_104_H

#include "common.h"
#include "effect.h"
#include "psxsdk/libgpu.h"

#define FUNC_801A0160_FLAG_20 0x20
#define FUNC_801A0160_FLAG_40 0x40
#define FUNC_801A0160_FLAG_1000 0x1000
#define FUNC_801A0160_FLAG_2000 0x2000
#define FUNC_801A0160_FLAG_4000 0x4000
#define FUNC_801A0160_FLAG_20000 0x20000
#define FUNC_801A0160_FLAG_40000 0x40000

// A gouraud textured triangle whose last two colours have the brightness of two more layers in their fourth bytes.
typedef struct {
    /** 0x00 */ CVECTOR unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ CVECTOR unk14;
    /** 0x18 */ CVECTOR unk18;
} func_801A0160_rec;

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ s32 *unk4;
    /** 0x08 */ s32 *unk8;
    /** 0x0C */ s32 *unkC;
    /** 0x10 */ s32 *unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ u16 unk1C;
    /** 0x1E */ u16 unk1E;
    /** 0x20 */ RECT unk20;
    /** 0x28 */ RECT unk28;
    /** 0x30 */ s32 unk30;
    /** 0x34 */ u8 pad34[0x4];
    /** 0x38 */ s32 unk38;
    /** 0x3C */ s32 unk3C;
    /** 0x40 */ u8 pad40[0x64 - 0x40];
} func_801A0160_arg0;

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ CVECTOR unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ RECT unk10;
    /** 0x18 */ RECT unk18;
    /** 0x20 */ s32 *unk20;
    /** 0x24 */ s32 *unk24;
    /** 0x28 */ u8 pad28[0x8];
    /** 0x30 */ s32 unk30;
    /** 0x34 */ s32 unk34;
    /** 0x38 */ SVECTOR unk38;
    /** 0x40 */ SVECTOR unk40;
    /** 0x48 */ SVECTOR unk48;
    /** 0x50 */ SVECTOR unk50;
    /** 0x58 */ u8 pad58[0x4];
} func_801A2288_arg0;

void *func_801A07F4(func_801A0160_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

u8 *func_801A0D40(BattleEffectPrim *arg0, s32 *arg1, u8 *arg2);

void *func_801A0F04(s32 arg0, s32 *arg1, s32 *arg2);

void *func_801A2288(func_801A2288_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

void func_801A2E1C(BattleEffectSlot *arg0, s16 arg1, s16 arg2, s16 *arg3, s16 *arg4, RECT *arg5, s32 arg6, s32 arg7);

void func_801A2FF8(s32 *arg0, s32 *arg1, s32 arg2);

#endif /* EFFECT_EFFECT_104_H */
