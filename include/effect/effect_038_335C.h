#ifndef EFFECT_EFFECT_038_335C_H
#define EFFECT_EFFECT_038_335C_H

#include "common.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object11.h"

typedef union {
    /** 0x0 */ u32 word;
    /** 0x0 */ CVECTOR cv;
} D_801B177C_colour;

/** One triangle (unk6E 1) or quad (unk6E 2) of the drawn mesh. The corner arrays have one entry more, for the centre. */
typedef struct {
    /** 0x00 */ SVECTOR unk00[5];
    /** 0x28 */ D_801B177C_colour unk28;
    /** 0x2C */ D_801B177C_colour unk2C;
    /** 0x30 */ u16 unk30;
    /** 0x32 */ u16 unk32;
    /** 0x34 */ s16 unk34[5];
    /** 0x3E */ u8 pad3E[2];
    /** 0x40 */ u8 unk40[4][3];
    /** 0x4C */ u8 unk4C[4][3];
    /** 0x58 */ u8 unk58[4];
    /** 0x5C */ u8 unk5C[4];
    /** 0x60 */ u8 unk60[4];
    /** 0x64 */ u8 unk64[5];
    /** 0x69 */ u8 unk69[5];
    /** 0x6E */ u8 unk6E;
    /** 0x6F */ u8 pad6F;
} D_801B177C_entry;

#define D_801B177C_COUNT 416

typedef struct {
    /** 0x0 */ u16 unk0;
    /** 0x2 */ s16 unk2;
} D_801B1780_entry;

#define D_801B1780_COUNT 816

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
    /** 0x6 */ s16 unk6;
    /** 0x8 */ s16 unk8;
    /** 0xA */ s16 unkA;
    /** 0xC */ s16 unkC;
    /** 0xE */ u8 padE[2];
} D_801B1784_entry;

#define D_801B1784_COUNT 10

/** A quad of the mesh stream; the corner indices are 12 bits wide. */
typedef struct {
    /** 0x00 */ u16 unk00[4];
    /** 0x08 */ u8 unk08;
    /** 0x09 */ u8 unk09;
    /** 0x0A */ u16 unk0A;
    /** 0x0C */ u8 unk0C;
    /** 0x0D */ u8 unk0D;
    /** 0x0E */ u16 unk0E;
    /** 0x10 */ u8 unk10;
    /** 0x11 */ u8 unk11;
    /** 0x12 */ u8 unk12;
    /** 0x13 */ u8 unk13;
    /** 0x14 */ u8 unk14;
    /** 0x15 */ u8 unk15;
    /** 0x16 */ u8 unk16;
    /** 0x17 */ u8 pad17;
} func_801A3940_arg2;

/** A triangle of the mesh stream. */
typedef struct {
    /** 0x00 */ u16 unk00[3];
    /** 0x06 */ u8 unk06;
    /** 0x07 */ u8 unk07;
    /** 0x08 */ u8 unk08;
    /** 0x09 */ u8 unk09;
    /** 0x0A */ u16 unk0A;
    /** 0x0C */ u8 unk0C;
    /** 0x0D */ u8 unk0D;
    /** 0x0E */ u16 unk0E;
    /** 0x10 */ u8 unk10;
    /** 0x11 */ u8 unk11;
    /** 0x12 */ u8 unk12;
    /** 0x13 */ u8 pad13;
} func_801A3C44_arg2;

typedef struct {
    /** 0x00 */ SVECTOR unk00[4];
} func_801A4F8C_work;

typedef struct {
    /** 0x00 */ SVECTOR unk00[3];
} func_801A52F0_work;

typedef struct {
    /** 0x00 */ SVECTOR unk00;
    /** 0x08 */ u32 unk08;
} func_801A5CA8_work;

extern s16 D_801A9F88[];
extern u8 D_801A9FA4[];
extern u8 D_801A9FB4[][32];
extern u8 D_801AA3B4[][32];
extern EffectEntity *D_801B1714;
extern s16 D_801B1718;
extern s16 D_801B171A;
extern s16 D_801B171C;
extern s16 D_801B171E;
extern s16 D_801B1720;
extern POLY_FT4 D_801B1724;
extern POLY_FT4 D_801B1754;
extern D_801B177C_entry *D_801B177C;
extern D_801B1780_entry *D_801B1780;
extern D_801B1784_entry D_801B1784[D_801B1784_COUNT];
extern s16 D_801B1824;
extern s16 D_801B1826;
extern s16 D_801B1828;
extern s16 D_801B182A;
extern s16 D_801B182C;
extern s16 D_801B182E;
extern s16 D_801B1830;
extern s16 D_801B1832;
extern s16 D_801B1834;
extern s16 D_801B1836;
extern s16 D_801B1838;
extern s16 D_801B183A;
extern s16 D_801B183C;
extern s16 D_801B183E;
extern s16 D_801B1840;

LINE_F2 *func_801A335C(LINE_F2 *arg0);
s16 func_801A34F0(s16 arg0, s16 arg1);
LINE_F2 *func_801A37F8(LINE_F2 *arg0);
void *func_801A5CA8(EffectMesh *arg0, func_800BB1B4_arg1 *arg1, void *arg2);
void func_801A6538(EffectEntity *entity);

#endif /* EFFECT_EFFECT_038_335C_H */
