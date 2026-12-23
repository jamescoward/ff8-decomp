#ifndef STAGE_STAGE_H
#define STAGE_STAGE_H

#include "common.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object11.h"

/**
 * The types the battle stages share. Each stage overlay has its own copy of the same few functions; the types
 * are named after stage 6's.
 */

#define STAGE_PART_COUNT 4

/** The stage's model: byte offsets from its start. A part with no data starts where the next does. */
typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u32 parts[STAGE_PART_COUNT];
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u32 tim;
    /** 0x1C */ u32 end;
} func_8013E0BC_arg0;

/** One part of the model, with byte offsets from the part's start. */
typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u32 skeleton;
    /** 0x08 */ u32 parts;
    /** 0x0C */ u32 unkC;
} func_8013E0BC_part;

/** An EffectAttachment without its unk00C, which has to be a field of its own in func_8013E0BC_entry for the match. */
typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 pad2[2];
    /** 0x04 */ struct EffectMesh *unk4;
    /** 0x08 */ struct EffectMesh *unk8;
} func_8013E0BC_attachment;

/** How this file sees an entry of D_800EF738 (BattleTint): the drawn model of a stage's part. */
typedef struct {
    /** 0x00 */ u32 unk0 : 8;
    /** 0x01 */ u32 unk1_0 : 1;
    /** 0x01 */ u32 unk1_1 : 1;
    /** 0x01 */ u32 unk1_2 : 1;
    /** 0x01 */ u32 unk1_3 : 5;
    /** 0x02 */ u32 level : 16;
    /** 0x04 */ struct EffectMesh mesh;
    /** 0x14 */ func_8013E0BC_attachment unk14;
    /** 0x20 */ struct EffectAttachment_unk00C unk20;
    /** 0x28 */ CVECTOR tint;
} func_8013E0BC_entry;

#define FUNC_8013E0BC_ENTRIES ((func_8013E0BC_entry *)D_800EF738)
#define FUNC_8013E0BC_ATTACHMENT(i) ((struct EffectAttachment *)&FUNC_8013E0BC_ENTRIES[i].unk14)

typedef struct {
    /** 0x00 */ SVECTOR rot;
    /** 0x08 */ MATRIX mtx;
    /** 0x28 */ func_800BB1B4_arg1 unk28;
} func_8013E2E0_work;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
} D_8013E594_entry;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
#ifdef STAGE_HAS_FUNC_8013E620
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
#endif
} func_8013E540_arg0;

#endif
