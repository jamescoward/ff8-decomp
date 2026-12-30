#ifndef EFFECT_EFFECT_086_1F10_H
#define EFFECT_EFFECT_086_1F10_H

#include "common.h"
#include "psxsdk/libgte.h"
#include "effect/lib/emit.h"
#include "effect.h"

extern s32 D_801E2694;

void func_801A1F10(SVECTOR *arg0);

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
} func_801A2A3C_entry; /* 0xC */

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u8 padA[0xC - 0xA];
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
} func_801A3C04_entry; /* 0x14 */

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
} func_801A3F28_entry; /* 0x18 */

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ u32 *unk4;
    /** 0x08 */ EffectPrimColor unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ RECT unk1C;
    /** 0x24 */ RECT unk24;
    /** 0x2C */ union {
        s32 *word;
        func_801A2A3C_entry *entry;
        func_801A3C04_entry *entry14;
        EffectEmitTexTri *texTri;
        EffectEmitTexQuad *texQuad;
        func_801A3F28_entry *entry18;
        EffectEmitGouraudTexTri *gouraudTexTri;
        EffectEmitGouraudTexQuad *gouraudTexQuad;
    } unk2C; // a count, then that many entries
    /** 0x30 */ s32 unk30;
    /** 0x34 */ u8 pad34[0x38 - 0x34];
    /** 0x38 */ s32 unk38;
    /** 0x3C */ u32 unk3C;
    /** 0x40 */ u8 pad40[0x64 - 0x40];
    /** 0x64 */ u16 unk64;
    /** 0x66 */ u8 pad66[2];
} func_801A569C_arg0; /* 0x68 */

EffectTri *func_801A569C(func_801A569C_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);

void func_801A5AC0(EffectEntity *entity);

typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ u8 pad24[0x26 - 0x24];
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 pad28[0x30 - 0x28];
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ EffectPrimColor unk40;
    /** 0x44 */ SVECTOR unk44;
    /** 0x4C */ s32 *unk4C;
    /** 0x50 */ s16 unk50;
    /** 0x52 */ s16 unk52;
} func_801A5968_arg0;

void func_801A5C04(func_801A5968_arg0 *arg0, RECT *arg1, u16 arg2, u16 arg3);

#endif /* EFFECT_EFFECT_086_1F10_H */
