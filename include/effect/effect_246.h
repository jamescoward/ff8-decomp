#ifndef EFFECT_EFFECT_246_H
#define EFFECT_EFFECT_246_H

#include "common.h"
#include "battle.h"
#include "psxsdk/libgpu.h"

extern s16 *D_801CCF7C;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u8 pad4[0x8];
    /** 0x0C */ s16 unkC[3];
    /** 0x12 */ s16 unk12;
    /** 0x14 */ u8 pad14[7];
    /** 0x1B */ u8 unk1B;
    /** 0x1C */ u8 unk1C;
    /** 0x1D */ u8 pad1D;
    /** 0x1E */ u8 unk1E;
    /** 0x1F */ u8 pad1F[0x25];
    /** 0x44 */ u8 unk44[4];
    /** 0x48 */ s16 unk48;
    /** 0x4A */ u8 pad4A[8];
    /** 0x52 */ s16 unk52;
    /** 0x54 */ u8 pad54[2];
    /** 0x56 */ s16 unk56;
    /** 0x58 */ u8 pad58[2];
    /** 0x5A */ s16 unk5A;
    /** 0x5C */ u8 pad5C[2];
    /** 0x5E */ s16 unk5E;
    /** 0x60 */ u8 pad60[2];
    /** 0x62 */ s16 unk62;
    /** 0x64 */ u8 pad64[2];
    /** 0x66 */ s16 unk66;
    /** 0x68 */ u8 pad68[0x24];
    /** 0x8C */ s16 unk8C;
    /** 0x8E */ s16 unk8E;
    /** 0x90 */ s16 unk90;
    /** 0x92 */ s16 unk92;
    /** 0x94 */ s16 unk94;
    /** 0x96 */ s16 unk96;
    /** 0x98 */ s16 unk98;
    /** 0x9A */ s16 unk9A;
    /** 0x9C */ s16 unk9C;
    /** 0x9E */ u8 pad9E[0x18];
    /** 0xB6 */ s16 unkB6;
    /** 0xB8 */ s32 unkB8;
    /** 0xBC */ s16 *unkBC;
    /** 0xC0 */ u8 padC0[0xA];
    /** 0xCA */ s16 unkCA;
    /** 0xCC */ s32 unkCC;
    /** 0xD0 */ u8 padD0[0x8];
    /** 0xD8 */ s32 unkD8;
    /** 0xDC */ u8 padDC[0x24];
} D_801CCF78_Struct;

extern D_801CCF78_Struct *D_801CCF78;

typedef struct {
    /** 0x00 */ u8 pad0[0x3E];
    /** 0x3E */ s16 unk3E;
    /** 0x40 */ u8 pad40[0x2];
    /** 0x42 */ u8 unk42;
    /** 0x43 */ u8 pad43[0x2];
    /** 0x45 */ u8 unk45;
    /** 0x46 */ u8 pad46[0x4];
    /** 0x4A */ u16 unk4A;
} D_801CCF60_Struct;

extern D_801CCF60_Struct *D_801CCF60;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ u8 pad4[0x4];
} D_801CCF64_Struct_Unk9C;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u8 pad2[0x5F];
    /** 0x61 */ u8 unk61;
    /** 0x62 */ u8 pad62[0xE];
    /** 0x70 */ s32 unk70;
    /** 0x74 */ s32 unk74;
    /** 0x78 */ u8 pad78[0x18];
    /** 0x90 */ D_801CCF78_Struct *unk90;
    /** 0x94 */ s32 unk94;
    /** 0x98 */ u8 pad98[0x4];
    /** 0x9C */ D_801CCF64_Struct_Unk9C *unk9C;
    /** 0xA0 */ u8 padA0[0x2];
    /** 0xA2 */ u8 unkA2;
} D_801CCF64_Struct;

extern D_801CCF64_Struct *D_801CCF64;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ u8 pad2[0x6];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 padC[0x24];
    /** 0x30 */ s32 unk30;
    /** 0x34 */ s16 unk34;
    /** 0x36 */ u8 pad36[1];
    /** 0x37 */ u8 unk37;
} D_801CCF5C_Struct_Unk44;

typedef struct {
    /** 0x00 */ u8 pad0[0x24];
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u8 pad26[0x1E];
    /** 0x44 */ D_801CCF5C_Struct_Unk44 *unk44;
    /** 0x48 */ u8 pad48[0xA8];
    /** 0xF0 */ s32 unkF0;
} D_801CCF5C_Struct;

extern D_801CCF5C_Struct *D_801CCF5C;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 pad4[0x10];
    /** 0x14 */ union {
        /** 0x00 */ s32 word;
        /** 0x00 */ u8 bytes[4];
    } unk14;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ u8 pad1C[0x1C];
    /** 0x38 */ u16 unk38;
    /** 0x3A */ u8 unk3A;
    /** 0x3B */ u8 pad3B[0x5];
    /** 0x40 */ union {
        /** 0x00 */ s32 word;
        /** 0x00 */ u8 bytes[4];
    } unk40;
    /** 0x44 */ u8 pad44[0x1C];
    /** 0x60 */ BattleEffectSlot *unk60[D_800EF2D0_COUNT];
    /** 0x7C */ u8 pad7C[0x8];
    /** 0x84 */ s32 unk84[D_800EF2D0_COUNT][2];
    /** 0xBC */ u8 padBC[0x1C];
    /** 0xD8 */ s32 unkD8[D_800EF2D0_COUNT][2];
    /** 0x110 */ u8 pad110[0x10];
    /** 0x120 */ s32 unk120[D_800EF2D0_COUNT][2];
    /** 0x158 */ u8 pad158[0x10];
    /** 0x168 */ s32 unk168[3];
} D_801CCF6C_Struct;

extern D_801CCF6C_Struct *D_801CCF6C;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ u8 pad2[4];
    /** 0x06 */ u8 unk6;
    /** 0x07 */ u8 pad7;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} D_801CCF74_Struct;

extern D_801CCF74_Struct *D_801CCF74;

#define D_801AE294_COUNT 8
extern s32 D_801AE294[D_801AE294_COUNT];

#define D_801CD008_COUNT 128
extern u8 D_801CD008[D_801CD008_COUNT];

#define D_801CCF88_COUNT 128
extern u8 D_801CCF88[D_801CCF88_COUNT];

#define D_801CD908_COUNT 64
extern s16 D_801CD908[D_801CD908_COUNT];

extern u8 D_801CDE45;

extern s32 *D_801CC9F8[];

#define D_801CDBC8_COUNT 16
extern RECT D_801CDBC8[D_801CDBC8_COUNT];

#define D_801CCF78_STRUCT_UNKCA_FLAG_8000 0x8000

#endif /* EFFECT_EFFECT_246_H */
