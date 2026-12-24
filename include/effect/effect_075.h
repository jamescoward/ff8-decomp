#ifndef EFFECT_EFFECT_075_H
#define EFFECT_EFFECT_075_H

#include "common.h"
#include "psxsdk/libgte.h"
#include "psxsdk/libgpu.h"
#include "effect.h"

#define D_800FA5F0_FLAG_80000000 0x80000000

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ s8 unk6;
    /** 0x07 */ u8 pad7;
} D_801D752C_Struct_UnkD0;

#define D_801D7510_STRUCT_UNK44_WORDS_COUNT 4

typedef union {
    s32 words[D_801D7510_STRUCT_UNK44_WORDS_COUNT];
    u8 bytes[D_801D7510_STRUCT_UNK44_WORDS_COUNT * sizeof(s32)];
} D_801D7510_Struct_Unk44_Words;

#define D_801D7510_STRUCT_UNK44_HALVES_COUNT 4

typedef union {
    s16 halves[D_801D7510_STRUCT_UNK44_HALVES_COUNT];
    u8 bytes[D_801D7510_STRUCT_UNK44_HALVES_COUNT * sizeof(s16)];
} D_801D7510_Struct_Unk44_Halves;

// The four words start at either 0x00 or 0x04, and in the second case the last one overlaps unk12.
typedef union {
    /** 0x00 */ D_801D7510_Struct_Unk44_Words unk0;
    struct {
        /** 0x00 */ u8 pad0[0x4];
        /** 0x04 */ D_801D7510_Struct_Unk44_Words unk4;
    } words;
    struct {
        /** 0x00 */ u8 pad0[0x12];
        /** 0x12 */ s16 unk12[3];
    } halves;
    struct {
        /** 0x00 */ u8 pad0[0x10];
        /** 0x10 */ D_801D7510_Struct_Unk44_Halves unk10;
        /** 0x18 */ D_801D7510_Struct_Unk44_Halves unk18;
    } halfArrays;
    struct {
        /** 0x00 */ u8 pad0[0x10];
        /** 0x10 */ D_801D7510_Struct_Unk44_Words unk10;
    } wordArrays;
} D_801D7510_Struct_Unk44_Unk10;

typedef union {
    s32 word;
    u8 bytes[4];
} D_801D7510_Struct_Unk44_Unk38;

typedef union {
    s32 word;
    s8 bytes[4];
} D_801D7510_Struct_Unk44_Unk3C;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s16 *unk4;
    /** 0x08 */ D_801D752C_Struct_UnkD0 *unk8;
    /** 0x0C */ D_801D752C_Struct_UnkD0 *unkC;
    /** 0x10 */ D_801D7510_Struct_Unk44_Unk10 unk10;
    /** 0x30 */ s32 *unk30;
    /** 0x34 */ s16 unk34;
    /** 0x36 */ u8 pad36[1];
    /** 0x37 */ s8 unk37;
    /** 0x38 */ D_801D7510_Struct_Unk44_Unk38 unk38;
    /** 0x3C */ D_801D7510_Struct_Unk44_Unk3C unk3C;
    /** 0x40 */ u16 unk40;
    /** 0x42 */ s16 unk42[3];
    /** 0x48 */ s16 unk48;
    /** 0x4A */ s8 unk4A;
    /** 0x4B */ u8 pad4B[0x1];
    /** 0x4C */ s32 *unk4C;
} D_801D7510_Struct_Unk44;

#define D_801D7514_STRUCT_UNK4A_FLAG_100 0x100
#define D_801D7514_STRUCT_UNK4A_FLAG_200 0x200
#define D_801D7514_STRUCT_UNK4A_FLAG_400 0x400
#define D_801D7514_STRUCT_UNK4A_FLAG_800 0x800
#define D_801D7514_STRUCT_UNK4A_FLAG_1000 0x1000
#define D_801D7514_STRUCT_UNK4A_FLAG_2000 0x2000
#define D_801D7514_STRUCT_UNK4A_FLAG_4000 0x4000
#define D_801D7514_STRUCT_UNK4A_FLAG_8000 0x8000
#define D_801D7514_STRUCT_UNK4A_MASK_FF 0xFF
#define D_801D7514_STRUCT_UNK4A_MASK_1FF 0x1FF
#define D_801D7514_STRUCT_UNK4A_MASK_7000 0x7000
#define D_801D7514_STRUCT_UNK4A_MASK_7F00 0x7F00

#define D_801D7518_STRUCT_UNK0_FLAG_400 0x400
#define D_801D7518_STRUCT_UNK0_FLAG_2000 0x2000
#define D_801D7518_STRUCT_UNK0_FLAG_8000 0x8000
#define D_801D7518_STRUCT_UNK40_FLAG_1 0x1
#define D_801D7518_STRUCT_UNK40_FLAG_2 0x2
#define D_801D7518_STRUCT_UNK40_FLAG_4 0x4
#define D_801D7518_STRUCT_UNK40_FLAG_8 0x8
#define D_801D7518_STRUCT_UNK40_FLAG_1000 0x1000
#define D_801D7518_STRUCT_UNK40_FLAG_2000 0x2000
#define D_801D7518_STRUCT_UNK40_FLAG_4000 0x4000
#define D_801D7518_STRUCT_UNK40_FLAG_8000 0x8000
#define D_801D7518_STRUCT_UNK4C_FLAG_10 0x10
#define D_801D7518_STRUCT_UNK4C_FLAG_40 0x40
#define D_801D7518_STRUCT_UNK61_FLAG_1 0x1
#define D_801D7518_STRUCT_UNK7C_FLAG_80000000 0x80000000
#define D_801D7518_STRUCT_UNKA4_FLAG_80 0x80
#define D_801D7518_STRUCT_UNKB0_VALUE_FF 0xFF

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
} D_801D7518_Struct_Unk9C;

#define D_801D7518_STRUCT_UNK9C_UNK2_FLAG_100 0x100

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s32 unk1C;
    /** 0x20 */ s32 unk20;
    /** 0x24 */ s32 unk24;
} D_801D6FAC_Struct;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ u8 padC[0x4];
} D_801D6F8C_Struct;

typedef union {
    /** 0x00 */ s32 words[2];
    /** 0x00 */ SVECTOR sv;
    /** 0x00 */ s8 bytes[sizeof(SVECTOR)];
} D_801D7520_Struct_Unk84;

#define D_801D7520_STRUCT_UNK168_COUNT 3

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 pad4[0x10];
    /** 0x14 */ union {
        /** 0x00 */ s32 word;
        /** 0x00 */ s8 bytes[4];
    } unk14;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ u8 pad1E[0x1A];
    /** 0x38 */ u16 unk38;
    /** 0x3A */ u8 unk3A;
    /** 0x3B */ u8 pad3B[0x5];
    /** 0x40 */ union {
        /** 0x00 */ s32 word;
        struct {
            /** 0x00 */ s8 unk0;
            /** 0x01 */ s8 unk1;
            /** 0x02 */ u8 unk2;
            /** 0x03 */ u8 unk3;
        } parts;
    } unk40;
    /** 0x44 */ u8 unk44;
    /** 0x45 */ u8 pad45[0x3];
    /** 0x48 */ s8 unk48[6];
    /** 0x4E */ s16 unk4E[D_800EF2D0_COUNT];
    /** 0x5C */ u8 pad5C[0x4];
    /** 0x60 */ BattleEffectSlot *unk60[D_800EF2D0_COUNT];
    /** 0x7C */ u8 pad7C[0x8];
    /** 0x84 */ D_801D7520_Struct_Unk84 unk84[D_800EF2D0_COUNT];
    /** 0xBC */ u8 padBC[0x10];
    /** 0xCC */ u8 unkCC[D_800EF2D0_COUNT];
    /** 0xD3 */ u8 padD3[0x5];
    /** 0xD8 */ s32 unkD8[D_800EF2D0_COUNT][2];
    /** 0x110 */ u8 pad110[0x10];
    /** 0x120 */ s32 unk120[D_800EF2D0_COUNT][2];
    /** 0x158 */ u8 pad158[0x10];
    /** 0x168 */ s32 unk168[D_801D7520_STRUCT_UNK168_COUNT];
} D_801D7520_Struct;

#define D_801D7520_STRUCT_UNK4E_FLAG_4 0x4

#define D_801D752C_STRUCT_UNK0_COUNT 3

typedef union {
    s32 word;
    u16 half[2];
} D_801D7528_Struct_Unk8;

typedef union {
    s32 word;
    s16 half[2];
} D_801D7528_Struct_UnkC;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ u8 pad2[4];
    /** 0x06 */ u8 unk6;
    /** 0x07 */ u8 pad7;
    /** 0x08 */ D_801D7528_Struct_Unk8 unk8;
    /** 0x0C */ D_801D7528_Struct_UnkC unkC;
} D_801D7528_Struct;

#define D_801D7528_STRUCT_UNK8_FLAG_2000 0x2000
#define D_801D7528_STRUCT_UNKA_FLAG_8000 0x8000

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u8 padA[0x6];
    /** 0x10 */ D_801D7510_Struct_Unk44 unk10[0];
} D_801D752C_Struct_UnkB8_Struct;

// An EffectAttachment without its unk00C, which would overlap what follows at 0x20 in D_801D752C_Struct_UnkBC_Struct.
typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 pad2[0x2];
    /** 0x04 */ EffectMesh *unk4;
    /** 0x08 */ EffectMesh *unk8;
} D_801D752C_Struct_UnkBC_Struct_Unk10;

typedef union {
    func_800BB1B4_arg1 arg;
    s32 words[sizeof(func_800BB1B4_arg1) / sizeof(s32)];
} D_801D752C_Struct_UnkBC_Struct_Unk40;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ u8 pad4[0x4];
    /** 0x08 */ union {
        s16 half;
        u8 bytes[2];
    } unk8;
    /** 0x0A */ u8 padA[0x2];
    /** 0x0C */ BattleEffectSlot *unkC;
    /** 0x10 */ D_801D752C_Struct_UnkBC_Struct_Unk10 unk10;
    /** 0x1C */ u8 pad1C[0x4];
    /** 0x20 */ struct EffectAttachment_unk00C unk20;
    /** 0x28 */ u8 pad28[0x8];
    /** 0x30 */ EffectMesh unk30;
    /** 0x40 */ D_801D752C_Struct_UnkBC_Struct_Unk40 unk40;
    /** 0x6C */ u8 pad6C[0xC];
    /** 0x78 */ s32 unk78;
    /** 0x7C */ s16 *unk7C;
} D_801D752C_Struct_UnkBC_Struct;

typedef struct {
    /** 0x00 */ u8 pad0[0x8];
    /** 0x08 */ s16 *unk8;
    /** 0x0C */ s16 *unkC;
    /** 0x10 */ s16 *unk10;
} D_801D752C_Struct_UnkC0_Struct;

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ CVECTOR *unk8;
    /** 0x0C */ s32 unkC;
} func_801A4014_block;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ u8 unk6;
    /** 0x07 */ u8 pad7;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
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
    /** 0x2C */ s16 unk2C;
    /** 0x2E */ s16 unk2E;
    /** 0x30 */ s16 unk30;
} func_801A7004_arg2;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
    /** 0x24 */ SVECTOR unk24;
    /** 0x2C */ s8 unk2C;
    /** 0x2D */ u8 pad2D[0x3];
} func_801A7004_arg0;

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ func_801A7004_arg0 *unk4;
    /** 0x08 */ D_801D6FAC_Struct *unk8;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u8 padE[0x2];
} func_801A68BC_block;

typedef union {
    s32 word;
    s16 half[2];
    s16 *ptr;
    func_801A4014_block *blockPtr;
    D_801D752C_Struct_UnkB8_Struct *structPtr;
    D_801D752C_Struct_UnkBC_Struct *unkBCPtr;
    D_801D752C_Struct_UnkC0_Struct *unkC0Ptr;
    func_801A7004_arg2 *unkB8Def;
    func_801A68BC_block *unkBCBlock;
} D_801D752C_Struct_UnkB8;

typedef union {
    s32 word;
    u8 bytes[4];
} D_801D752C_Struct_Unk18;

typedef union {
    /** 0x00 */ s32 word;
    struct {
        /** 0x00 */ u8 pad0[2];
        /** 0x02 */ s16 unk2;
    } half;
} D_801D752C_Struct_Unk50;

#define D_801D752C_STRUCT_UNK50_COUNT 6
#define D_801D752C_STRUCT_UNK68_COUNT 9
#define D_801D752C_STRUCT_UNKB0_COUNT 2

typedef union {
    /** 0x00 */ s32 words[D_801D752C_STRUCT_UNK68_COUNT];
    struct {
        /** 0x00 */ s32 unk0[6];
        /** 0x18 */ s16 unk18[6];
    } parts;
} D_801D752C_Struct_Unk68;

typedef union {
    /** 0x00 */ s32 words[D_801D752C_STRUCT_UNKB0_COUNT];
    struct {
        /** 0x00 */ s16 unk0;
        /** 0x02 */ u8 pad2[0x4];
        /** 0x06 */ s16 unk6;
    } parts;
} D_801D752C_Struct_UnkB0;

typedef struct {
    /** 0x00 */ s32 unk0[D_801D752C_STRUCT_UNK0_COUNT];
    /** 0x0C */ s16 unkC[D_801D752C_STRUCT_UNK0_COUNT];
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ D_801D752C_Struct_Unk18 unk18;
    /** 0x1C */ u8 unk1C;
    /** 0x1D */ u8 pad1D;
    /** 0x1E */ u8 unk1E;
    /** 0x1F */ u8 pad1F;
    /** 0x20 */ s8 unk20[4];
    /** 0x24 */ s16 *unk24[4][2];
    /** 0x44 */ s8 unk44[4];
    /** 0x48 */ s16 unk48;
    /** 0x4A */ u16 unk4A;
    /** 0x4C */ u16 unk4C;
    /** 0x4E */ u8 pad4E[2];
    /** 0x50 */ D_801D752C_Struct_Unk50 unk50[D_801D752C_STRUCT_UNK50_COUNT];
    /** 0x68 */ D_801D752C_Struct_Unk68 unk68;
    /** 0x8C */ SVECTOR unk8C;
    /** 0x94 */ SVECTOR unk94;
    /** 0x9C */ u16 unk9C;
    /** 0x9E */ s16 unk9E;
    /** 0xA0 */ s16 *unkA0;
    /** 0xA4 */ u8 padA4[0xC];
    /** 0xB0 */ D_801D752C_Struct_UnkB0 unkB0;
    /** 0xB8 */ D_801D752C_Struct_UnkB8 unkB8[4];
    /** 0xC8 */ s16 unkC8;
    /** 0xCA */ s16 unkCA;
    /** 0xCC */ s32 unkCC;
    /** 0xD0 */ D_801D752C_Struct_UnkD0 *unkD0;
    /** 0xD4 */ D_801D752C_Struct_UnkD0 *unkD4;
    /** 0xD8 */ s32 *unkD8;
    /** 0xDC */ s16 unkDC;
    /** 0xDE */ u8 unkDE;
    /** 0xDF */ u8 padDF[0x2];
    /** 0xE1 */ s8 unkE1;
    /** 0xE2 */ u8 padE2[0x2];
    /** 0xE4 */ s32 *unkE4;
    /** 0xE8 */ u8 padE8[0x18];
} D_801D752C_Struct;

#define D_801D752C_STRUCT_UNK0_FLAG_80000000 0x80000000
#define D_801D752C_STRUCT_UNK1A_FLAG_1 0x1
#define D_801D752C_STRUCT_UNK1A_FLAG_8 0x8
#define D_801D752C_STRUCT_UNK48_MASK_FFF 0xFFF
#define D_801D752C_STRUCT_UNK4C_FLAG_1 0x1
#define D_801D752C_STRUCT_UNK92_FLAG_20 0x20
#define D_801D752C_STRUCT_UNK92_FLAG_40 0x40
#define D_801D752C_STRUCT_UNK92_MASK_19F 0x19F
#define D_801D752C_STRUCT_UNK92_MASK_FF9F 0xFF9F
#define D_801D752C_STRUCT_UNKA0_FLAG_400 0x400
#define D_801D752C_STRUCT_UNKA0_FLAG_800 0x800
#define D_801D752C_STRUCT_UNKA0_FLAG_1000 0x1000
#define D_801D752C_STRUCT_UNKCA_FLAG_8000 0x8000
#define D_801D752C_STRUCT_UNKCC_FLAG_2000000 0x2000000
#define D_801D752C_STRUCT_UNKCC_FLAG_8000000 0x8000000
#define D_801D752C_STRUCT_UNKCC_FLAG_10000000 0x10000000
#define D_801D752C_STRUCT_UNKCC_FLAG_20000000 0x20000000
#define D_801D752C_STRUCT_UNKCC_MASK_FFFFFF 0xFFFFFF
#define D_801D752C_STRUCT_UNKCC_MASK_FF000000 0xFF000000
#define D_801D752C_STRUCT_UNKDE_MASK_3 0x3

#define D_801D763C_COUNT 4
#define D_801D763C_WORDS_COUNT 8

typedef union {
    s32 word;
    u8 *ptr;
    func_800BB368_out *structPtr;
    func_801A7004_arg0 *recordPtr;
} D_801D7518_Struct_Unk74;

typedef union {
    s32 word;
    u8 *ptr;
} D_801D7518_Struct_UnkD8;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 pad4[0x2C];
    /** 0x30 */ D_801D7520_Struct_Unk84 unk30;
    /** 0x38 */ u8 pad38[0x8];
    /** 0x40 */ s32 unk40;
    /** 0x44 */ u8 pad44[0x8];
    /** 0x4C */ s32 unk4C;
    /** 0x50 */ u8 pad50[0x11];
    /** 0x61 */ u8 unk61;
    /** 0x62 */ u8 pad62[0xE];
    /** 0x70 */ u8 *unk70;
    /** 0x74 */ D_801D7518_Struct_Unk74 unk74;
    /** 0x78 */ u8 *unk78;
    /** 0x7C */ s32 unk7C;
    /** 0x80 */ s32 unk80;
    /** 0x84 */ u8 *unk84;
    /** 0x88 */ u8 *unk88;
    /** 0x8C */ s32 unk8C;
    /** 0x90 */ D_801D752C_Struct *unk90;
    /** 0x94 */ s16 *unk94;
    /** 0x98 */ D_801D7518_Struct_Unk9C *unk98;
    /** 0x9C */ D_801D7518_Struct_Unk9C *unk9C;
    /** 0xA0 */ s16 unkA0;
    /** 0xA2 */ u8 unkA2;
    /** 0xA3 */ u8 unkA3;
    /** 0xA4 */ s8 *unkA4;
    /** 0xA8 */ u8 *unkA8;
    /** 0xAC */ u8 *unkAC;
    /** 0xB0 */ u8 *unkB0;
    /** 0xB4 */ u16 *unkB4;
    /** 0xB8 */ u8 *unkB8;
    /** 0xBC */ s32 unkBC;
    /** 0xC0 */ EffectAnimSet *unkC0;
    /** 0xC4 */ s32 *unkC4;
    /** 0xC8 */ s32 *unkC8;
    /** 0xCC */ EffectAnim *unkCC;
    /** 0xD0 */ u8 unkD0;
    /** 0xD1 */ u8 unkD1;
    /** 0xD2 */ u8 unkD2;
    /** 0xD3 */ u8 padD3[0x1];
    /** 0xD4 */ u8 *unkD4;
    /** 0xD8 */ D_801D7518_Struct_UnkD8 unkD8;
    /** 0xDC */ s32 unkDC;
} D_801D7518_Struct;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
} func_801A4B20_triangle;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ func_801A4B20_triangle unk4[0];
} func_801A4B20_arg0;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
} func_801A7720_quad;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ func_801A7720_quad unk4[0];
} func_801A7720_list;

typedef union {
    s32 word;
    D_801D7518_Struct_Unk9C *structPtr;
    RECT *rectPtr;
    func_801A4B20_arg0 *listPtr;
    func_801A7720_list *quadListPtr;
    s16 *halfPtr;
} D_801D7510_Struct_UnkF0_Unk0;

typedef union {
    s32 word;
    s32 *wordPtr;
    u16 *halfPtr;
    D_801D752C_Struct *structPtr;
} D_801D7510_Struct_UnkF0_UnkC;

typedef union {
    struct {
        /** 0x00 */ D_801D7510_Struct_UnkF0_Unk0 unk0;
        /** 0x04 */ s32 unk4;
        /** 0x08 */ s32 unk8;
        /** 0x0C */ D_801D7510_Struct_UnkF0_UnkC unkC;
    } fields;
    struct {
        /** 0x00 */ s16 *unk0;
        /** 0x04 */ s32 unk4;
        /** 0x08 */ u16 *unk8;
        /** 0x0C */ s32 unkC;
    } pointers;
    VECTOR vec;
    SVECTOR sv;
} D_801D7510_Struct_UnkF0;

typedef union {
    SVECTOR sv[D_801D763C_COUNT];
    s32 words[D_801D763C_WORDS_COUNT];
} D_801D763C_Struct;

typedef union {
    MATRIX mtx;
    u8 bytes[sizeof(MATRIX)];
    s32 words[sizeof(MATRIX) / sizeof(s32)];
    struct {
        /** 0x00 */ SVECTOR unk0;
        /** 0x08 */ SVECTOR unk8;
        /** 0x10 */ u8 pad10[0xC];
        /** 0x1C */ u8 *unk1C;
    } parts;
} D_801D807C_Struct;

typedef union {
    /** 0x00 */ MATRIX mtx;
    struct {
        /** 0x00 */ u8 pad0[0x12];
        /** 0x12 */ s16 unk12;
        /** 0x14 */ u8 pad14[0xC];
    } parts;
    /** 0x00 */ s32 words[5];
} D_801D76BC_Struct;

typedef union {
    /** 0x00 */ s16 half[4];
    struct {
        /** 0x00 */ SVECTOR unk0;
        /** 0x08 */ u8 pad8[0x8];
        /** 0x10 */ VECTOR unk10;
    } parts;
    struct {
        /** 0x00 */ s32 unk0;
        /** 0x04 */ s32 unk4;
        /** 0x08 */ s32 unk8;
        /** 0x0C */ u8 padC[0x4];
        /** 0x10 */ D_801D76BC_Struct *unk10;
        /** 0x14 */ s32 unk14;
        /** 0x18 */ s32 unk18;
        /** 0x1C */ s32 unk1C;
    } words;
    /** 0x00 */ VECTOR vec;
    /** 0x00 */ MATRIX mtx;
    /** 0x00 */ s32 wordArray[sizeof(MATRIX) / sizeof(s32)];
} D_801D7510_Struct_Unk20;

typedef union {
    /** 0x00 */ SVECTOR sv;
    struct {
        /** 0x00 */ s32 *unk0;
        /** 0x04 */ s32 unk4;
        /** 0x08 */ s32 unk8;
        /** 0x0C */ s32 unkC;
    } words;
} D_801D7510_Struct_Unk90;

typedef union {
    /** 0x00 */ SVECTOR sv;
    /** 0x00 */ SVECTOR svs[4];
    /** 0x00 */ MATRIX mtx;
    /** 0x00 */ s32 words[sizeof(MATRIX) / sizeof(s32)];
} D_801D7510_Struct_UnkA0;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ u8 pad8[0x8];
    /** 0x10 */ s32 unk10;
    /** 0x14 */ u8 pad14[0xC];
    /** 0x20 */ D_801D7510_Struct_Unk20 unk20;
    /** 0x40 */ s32 unk40;
    /** 0x44 */ union {
        D_801D7510_Struct_Unk44 *ptr;
        s32 word;
    } unk44;
    /** 0x48 */ s32 unk48;
    /** 0x4C */ s16 *unk4C;
    /** 0x50 */ u8 pad50[0x10];
    /** 0x60 */ union {
        MATRIX *mtxPtr;
        D_801D76BC_Struct *structPtr;
    } unk60;
    /** 0x64 */ union {
        s32 word;
        s32 *wordPtr;
        u16 *halfPtr;
    } unk64;
    /** 0x68 */ u8 pad68[0x4];
    /** 0x6C */ s32 unk6C;
    /** 0x70 */ s32 unk70;
    /** 0x74 */ u8 pad74[0x4];
    /** 0x78 */ s32 unk78;
    /** 0x7C */ s32 unk7C;
    /** 0x80 */ s32 *unk80;
    /** 0x84 */ func_800BB368_out *unk84;
    /** 0x88 */ u8 pad88[0x8];
    /** 0x90 */ D_801D7510_Struct_Unk90 unk90;
    /** 0xA0 */ D_801D7510_Struct_UnkA0 unkA0;
    /** 0xC0 */ D_801D7520_Struct_Unk84 unkC0;
    /** 0xC8 */ SVECTOR unkC8;
    /** 0xD0 */ D_801D807C_Struct unkD0;
    /** 0xF0 */ D_801D7510_Struct_UnkF0 unkF0;
} D_801D7510_Struct;

#define D_801D7510_STRUCT_UNKF8_FLAG_80 0x80

typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ s16 unk4;
    /** 0x06 */ u8 pad6[0xA];
    /** 0x10 */ u8 *unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ u8 pad18[0xC];
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u8 pad26[0x6];
    /** 0x2C */ u32 *unk2C;
} D_801D7524_Struct;

typedef struct {
    /** 0x00 */ D_801D7510_Struct *unk0;
    /** 0x04 */ struct D_801D7514_Struct *unk4;
    /** 0x08 */ D_801D7518_Struct *unk8;
    /** 0x0C */ void *unkC;
    /** 0x10 */ D_801D7520_Struct *unk10;
    /** 0x14 */ D_801D7524_Struct *unk14;
    /** 0x18 */ D_801D7528_Struct *unk18;
} D_801B0D88_Struct;

typedef struct D_801D7514_Struct {
    /** 0x00 */ D_801B0D88_Struct unk0;
    /** 0x1C */ u8 pad1C[0x1C];
    /** 0x38 */ u32 *unk38;
    /** 0x3C */ u8 pad3C[0x2];
    /** 0x3E */ s16 unk3E;
    /** 0x40 */ union {
        s16 half;
        s8 bytes[2];
    } unk40;
    /** 0x42 */ u8 unk42;
    /** 0x43 */ u8 unk43;
    /** 0x44 */ u8 unk44;
    /** 0x45 */ s8 unk45;
    /** 0x46 */ s16 unk46;
    /** 0x48 */ u8 pad48[0x2];
    /** 0x4A */ u16 unk4A;
    /** 0x4C */ u32 *unk4C;
} D_801D7514_Struct;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ s8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
} D_801B1128_Struct;

#define D_801B0D5C_COUNT 8
#define D_801B0DB8_COUNT 12
#define D_801B0F04_COUNT 11
#define D_801B0F30_COUNT 5
#define D_801B0F44_COUNT 23
#define D_801B0FA4_COUNT 73
#define D_801B1118_COUNT 14
#define D_801B1128_COUNT 4
#define D_801B1148_COUNT 327
#define D_801D753C_COUNT 128
#define D_801D75BC_COUNT 128
#define D_801D76BC_COUNT 64
#define D_801D7EBC_COUNT 64
#define D_801D807C_COUNT 4
#define D_801D80FC_COUNT 4
#define D_801D817C_COUNT 16
#define D_801D81FC_COUNT 2
#define D_801D82BC_COUNT 2
#define D_801D83FC_COUNT 16

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 pad1[0x3];
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[0x3];
    /** 0x08 */ u8 unk8;
    /** 0x09 */ u8 pad9[0x3];
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
} func_801A453C_triangle;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ func_801A453C_triangle unk4[0];
} func_801A453C_arg0;

extern s32 D_801B0D5C[D_801B0D5C_COUNT];
extern D_801B0D88_Struct D_801B0D88;
extern u8 D_801B1138[D_801D752C_STRUCT_UNK50_COUNT];
extern u8 D_801B1140[D_801D752C_STRUCT_UNK50_COUNT];
extern void (*D_801B1148[D_801B1148_COUNT])(void);
extern D_801D6FAC_Struct D_801B1668;
extern D_801D6FAC_Struct D_801BE13C;
extern D_801D6F8C_Struct D_801D6F8C;
extern func_800B2A84_List D_801D6F9C;

extern void (*D_801B0DB8[D_801B0DB8_COUNT])(void);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0);
extern void (*D_801B0F04[D_801B0F04_COUNT])(void);
extern void (*D_801B0F30[D_801B0F30_COUNT])(void);
extern void (*D_801B0F44[D_801B0F44_COUNT])(void);
extern void (*D_801B0FA4[D_801B0FA4_COUNT])(void);
extern u8 D_801B1118[D_801B1118_COUNT];
extern D_801B1128_Struct D_801B1128[D_801B1128_COUNT];

extern D_801D6FAC_Struct *D_801D6FAC[];
extern D_801D7510_Struct *D_801D7510;
extern D_801D7514_Struct *D_801D7514;
extern D_801D7518_Struct *D_801D7518;
extern void *D_801D751C;
extern D_801D7520_Struct *D_801D7520;
extern D_801D7524_Struct *D_801D7524;
extern D_801D7528_Struct *D_801D7528;
extern D_801D752C_Struct *D_801D752C;
extern s16 *D_801D7530;
extern s32 *D_801D7534;
extern u8 D_801D753C[D_801D753C_COUNT];
extern u8 D_801D75BC[D_801D75BC_COUNT];
extern D_801D763C_Struct D_801D763C;
extern VECTOR D_801D765C;
extern SVECTOR D_801D766C;
extern D_801D76BC_Struct D_801D767C;
extern D_801D76BC_Struct D_801D76BC[D_801D76BC_COUNT];
extern s16 D_801D7EBC[D_801D7EBC_COUNT];
extern D_801D807C_Struct D_801D807C[D_801D807C_COUNT];
extern D_801D76BC_Struct D_801D80FC[D_801D80FC_COUNT];
extern RECT D_801D817C[D_801D817C_COUNT];
extern DRAWENV D_801D81FC[D_801D81FC_COUNT];
extern DISPENV D_801D82BC[D_801D82BC_COUNT];
extern u8 D_801D83F8;
extern u8 D_801D83F9;
extern u8 D_801D83FA;
extern RECT D_801D83FC[D_801D83FC_COUNT];
extern s32 D_801D847C[];

extern D_801D6FAC_Struct D_801B0C9C;

void func_801A10EC(s32 arg0);
void func_801A1188(s32 arg0);
void func_801A3410(void);
func_801A4B20_triangle *func_801A4B20(func_801A4B20_arg0 *arg0, func_800BB368_out *arg1, s32 *arg2);
func_801A453C_triangle *func_801A453C(func_801A453C_arg0 *arg0, func_800BB368_out *arg1, s32 *arg2);

#endif
