#ifndef EFFECT_EFFECT_316_1FDC_H
#define EFFECT_EFFECT_316_1FDC_H

#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"

typedef struct {
    /** 0x0 */ SVECTOR unk0;
    /** 0x8 */ s16 unk8;
    /** 0xA */ u8 padA[0x2];
    /** 0xC */ s8 unkC;
    /** 0xD */ s8 unkD;
    /** 0xE */ s8 unkE;
    /** 0xF */ u8 padF;
} func_801A2694_spark; /* 0x10 */

#define FUNC_801A2694_SPARK_COUNT 128

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ u8 padE[0x2];
    /** 0x010 */ s32 unk10;
    /** 0x014 */ CVECTOR unk14;
    /** 0x018 */ func_801A2694_spark unk18[FUNC_801A2694_SPARK_COUNT];
    /** 0x818 */ func_801A2694_spark *unk818;
} func_801A2694_arg0; /* 0x81C */

typedef struct {
    /** 0x0 */ DVECTOR unk0;
    /** 0x4 */ s16 unk4;
    /** 0x6 */ u8 unk6;
    /** 0x7 */ u8 unk7;
    /** 0x8 */ SVECTOR unk8;
} func_801A0F94_vertex; /* 0x10 */

func_800B2A84_List *func_801A2D80(EffectAnimSet *arg0);

#endif /* EFFECT_EFFECT_316_1FDC_H */
