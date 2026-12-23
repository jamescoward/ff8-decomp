#ifndef EFFECT_EFFECT_081_1EBC_H
#define EFFECT_EFFECT_081_1EBC_H

#include "common.h"
#include "effect/lib/emit.h"
#include "effect/lib/particle.h"
#include "effect.h"

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
} func_801A29E8_entry; /* 0xC */

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u8 padA[0xC - 0xA];
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
} func_801A3BB0_entry; /* 0x14 */

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
} func_801A3ED4_entry; /* 0x18 */

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ u32 *unk4;
    /** 0x08 */ EffectPrimColor unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ s16 unk26;
    /** 0x28 */ s16 unk28;
    /** 0x2A */ s16 unk2A;
    /** 0x2C */ union {
        s32 *word;
        func_801A29E8_entry *entry;
        func_801A3BB0_entry *entry14;
        func_801A3ED4_entry *entry18;
    } unk2C; // a count, then that many entries
    /** 0x30 */ s32 unk30;
    /** 0x34 */ u8 pad34[0x38 - 0x34];
    /** 0x38 */ s32 unk38;
    /** 0x3C */ u32 unk3C;
    /** 0x40 */ u8 pad40[0x68 - 0x40];
} func_801A4EC0_arg0; /* 0x68 */

EffectTri *func_801A4EC0(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);

extern s32 D_801D6390;

s32 func_801A2524(EffectEntity *entity);

#endif /* EFFECT_EFFECT_081_1EBC_H */
