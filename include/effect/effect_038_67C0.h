#ifndef EFFECT_EFFECT_038_67C0_H
#define EFFECT_EFFECT_038_67C0_H

#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "effect.h"
#include "effect/effect_038_335C.h"

/** A drawn part of the stage: how this file sees an entry of D_800EF738 (BattleTint). */
typedef struct {
    /** 0x00 */ union {
        /** 0x00 */ u32 word;
        struct {
            /** 0x00 */ u16 unk0;
            /** 0x02 */ u16 level;
        } half;
    } unk00;
    /** 0x04 */ EffectMesh mesh;
    /** 0x14 */ struct EffectAttachment unk14;
    /** 0x28 */ s32 unk28;
} func_801A81FC_entry;

#define FUNC_801A81FC_ENTRY_FLAG_100 0x100

typedef struct {
    /** 0x00 */ u8 pad00[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 unk26;
    /** 0x28 */ u8 unk28;
    /** 0x29 */ u8 unk29;
    /** 0x2A */ u8 pad2A[0x44 - 0x2A];
    /** 0x44 */ s16 unk44;
    /** 0x46 */ s16 unk46;
    /** 0x48 */ u8 pad48[0x56 - 0x48];
    /** 0x56 */ s16 unk56;
    /** 0x58 */ u8 pad58[0x5C - 0x58];
    /** 0x5C */ SVECTOR unk5C[6];
    /** 0x8C */ s16 unk8C;
    /** 0x8E */ s16 unk8E;
    /** 0x90 */ u8 pad90[0x94 - 0x90];
    /** 0x94 */ u8 unk94[6];
    /** 0x9A */ u8 unk9A[6];
    /** 0xA0 */ u16 unkA0;
    /** 0xA2 */ u16 unkA2;
    /** 0xA4 */ D_801B177C_colour unkA4;
    /** 0xA8 */ D_801B177C_colour unkA8;
    /** 0xAC */ D_801B177C_colour unkAC;
} func_801A6CFC_task;

typedef struct {
    /** 0x0 */ SVECTOR unk0;
    /** 0x8 */ s16 unk8;
    /** 0xA */ u8 padA[2];
} func_801A7644_task_unk58;

typedef struct {
    /** 0x00 */ u8 pad00[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 unk26;
    /** 0x28 */ u8 unk28;
    /** 0x29 */ u8 unk29;
    /** 0x2A */ u8 pad2A[0x4C - 0x2A];
    /** 0x4C */ BattleSpriteAnim *unk4C;
    /** 0x50 */ s16 unk50;
    /** 0x52 */ s16 unk52;
    /** 0x54 */ u8 pad54[0x58 - 0x54];
    /** 0x58 */ func_801A7644_task_unk58 unk58[6];
    /** 0xA0 */ SVECTOR unkA0;
    /** 0xA8 */ u8 *unkA8;
} func_801A7644_task;

typedef struct {
    /** 0x00 */ SVECTOR unk00;
    /** 0x08 */ SVECTOR unk08;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
} D_801B18B4_entry;

extern u8 D_801AA7B4[];
extern u8 D_801AA8F4[];
extern BattleSpriteAnim D_801AAF24;
extern BattleSpriteAnim D_801AB068;
extern BattleSpriteAnim D_801AB1AC;
extern s16 D_801AB358[];
extern s16 D_801AB384[];
extern s32 D_801B1874[D_800EF2D0_COUNT];
extern D_801B18B4_entry D_801B18B4[D_800EF2D0_COUNT];
extern func_800B2A84_List D_801AB614;

extern u8 *D_801AB3BC;

extern u8 *D_801AB3C0;

extern func_800B2A84_List D_801AB834;

extern func_800B2A84_List D_801AFB74;

extern func_800B2A84_List D_801B1704;

void func_801A729C(void);
void func_801A7C1C(s32 arg0);
void func_801A7D94(void);
void func_801A80E0(SVECTOR *arg0, SVECTOR *arg1, u8 *arg2);
s32 func_801A9D50(EffectEntity *entity);

#endif /* EFFECT_EFFECT_038_67C0_H */
