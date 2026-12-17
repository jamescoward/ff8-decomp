#ifndef EFFECT_EFFECT_245_H
#define EFFECT_EFFECT_245_H

#include "common.h"
#include "psxsdk/libgpu.h"

typedef struct {
    /** 0x00 */ u8 pad0[0x52];
    /** 0x52 */ s16 unk52;
    /** 0x54 */ u8 pad54[2];
    /** 0x56 */ s16 unk56;
    /** 0x58 */ u8 pad58[2];
    /** 0x5A */ s16 unk5A;
    /** 0x5C */ u8 pad5C[0x30];
    /** 0x8C */ s16 unk8C;
    /** 0x8E */ s16 unk8E;
    /** 0x90 */ s16 unk90;
} D_801CCF78_Struct;

typedef struct {
    /** 0x00 */ u8 pad0[0x42];
    /** 0x42 */ u8 unk42;
} D_801CCF60_Struct;

extern D_801CCF60_Struct *D_801CCF60;
extern D_801CCF78_Struct *D_801CCF78;
extern s16 *D_801CCF7C;

void func_801A10EC(s32 arg0);
void func_801A3410(void);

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
    /** 0x78 */ u8 pad78[0x24];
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
    /** 0x00 */ u8 pad0[0x14];
    /** 0x14 */ u8 unk14;
    /** 0x15 */ u8 pad15[0x5];
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ u8 pad1C[0x27];
    /** 0x43 */ u8 unk43;
} D_801CCF6C_Struct;

extern D_801CCF6C_Struct *D_801CCF6C;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ u8 pad2[4];
    /** 0x06 */ u8 unk6;
    /** 0x07 */ u8 pad7;
    /** 0x08 */ s32 unk8;
} D_801CCF74_Struct;

extern D_801CCF74_Struct *D_801CCF74;

#define D_801AE294_COUNT 8
extern s32 D_801AE294[D_801AE294_COUNT];

#define D_801CD008_COUNT 128
extern u8 D_801CD008[D_801CD008_COUNT];

#define D_801CDBC8_COUNT 16
extern RECT D_801CDBC8[D_801CDBC8_COUNT];

#endif
