#ifndef EFFECT_EFFECT_266_H
#define EFFECT_EFFECT_266_H

#include "common.h"

extern s16 *D_801E773C;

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
} D_801E7738_Struct;

extern D_801E7738_Struct *D_801E7738;

typedef struct {
    /** 0x00 */ u8 pad0[0x42];
    /** 0x42 */ u8 unk42;
} D_801E7720_Struct;

extern D_801E7720_Struct *D_801E7720;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ u8 pad4[0x4];
} D_801E7724_Struct_Unk9C;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u8 pad2[0x5F];
    /** 0x61 */ u8 unk61;
    /** 0x62 */ u8 pad62[0xE];
    /** 0x70 */ s32 unk70;
    /** 0x74 */ s32 unk74;
    /** 0x78 */ u8 pad78[0x24];
    /** 0x9C */ D_801E7724_Struct_Unk9C *unk9C;
    /** 0xA0 */ u8 padA0[0x2];
    /** 0xA2 */ u8 unkA2;
} D_801E7724_Struct;

extern D_801E7724_Struct *D_801E7724;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ u8 pad2[0x6];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 padC[0x24];
    /** 0x30 */ s32 unk30;
    /** 0x34 */ s16 unk34;
    /** 0x36 */ u8 pad36[1];
    /** 0x37 */ u8 unk37;
} D_801E771C_Struct_Unk44;

typedef struct {
    /** 0x00 */ u8 pad0[0x24];
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u8 pad26[0x1E];
    /** 0x44 */ D_801E771C_Struct_Unk44 *unk44;
    /** 0x48 */ u8 pad48[0xA8];
    /** 0xF0 */ s32 unkF0;
} D_801E771C_Struct;

extern D_801E771C_Struct *D_801E771C;

typedef struct {
    /** 0x00 */ u8 pad0[0x14];
    /** 0x14 */ u8 unk14;
    /** 0x15 */ u8 pad15[0x5];
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ u8 pad1C[0x27];
    /** 0x43 */ u8 unk43;
} D_801E772C_Struct;

extern D_801E772C_Struct *D_801E772C;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ u8 pad2[4];
    /** 0x06 */ u8 unk6;
    /** 0x07 */ u8 pad7;
    /** 0x08 */ s32 unk8;
} D_801E7734_Struct;

extern D_801E7734_Struct *D_801E7734;

#endif /* EFFECT_EFFECT_266_H */
