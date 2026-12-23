#ifndef WORLD_WE_OBJECT11_H
#define WORLD_WE_OBJECT11_H

#include "common.h"
#include "psxsdk/libgte.h"
#include "world.h"
#include "world/we_object3.h"
#include "world/we_object9.h"

extern LookupTarget *D_800DD8F8[];
extern u16 D_800DD980[64][3];
#define D_800E1B90_COUNT 64
#define D_800E1B90_NONE 0xFF
extern u8 D_800E1B90[D_800E1B90_COUNT];
extern u16 D_800E1BD0[4];
extern u16 D_800E1BD8[64][3];
typedef struct {
    /** 0x00 */ u8 pad0[0x0C];
    /** 0x0C */ CVECTOR unkC;
    /** 0x10 */ CVECTOR unk10;
    /** 0x14 */ CVECTOR unk14;
} D_800E1D58_Struct_unk4;

typedef struct {
    /** 0x00 */ u8 pad0[0x10];
    /** 0x10 */ CVECTOR unk10;
    /** 0x14 */ CVECTOR unk14;
    /** 0x18 */ CVECTOR unk18;
    /** 0x1C */ CVECTOR unk1C;
} D_800E1D58_Struct_unk8;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ CVECTOR unk10;
    /** 0x14 */ s32 unk14;
} D_800E1D58_Struct_unkC;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ CVECTOR unk14;
    /** 0x18 */ s32 unk18;
} D_800E1D58_Struct_unk10;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 pad4[0xE];
    /** 0x12 */ s16 unk12;
    /** 0x14 */ u8 pad14[2];
    /** 0x16 */ s16 unk16;
    /** 0x18 */ u8 pad18[8];
} D_800E1D58_Struct_unk1C;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ u8 pad6[2];
} D_800E1D58_Struct_unk20;

typedef struct D_800E1D58_Struct {
    /** 0x00 */ LookupTargetUnk4 *unk0;
    /** 0x04 */ D_800E1D58_Struct_unk4 *unk4;
    /** 0x08 */ D_800E1D58_Struct_unk8 *unk8;
    /** 0x0C */ D_800E1D58_Struct_unkC *unkC;
    /** 0x10 */ D_800E1D58_Struct_unk10 *unk10;
    /** 0x14 */ SVECTOR *unk14;
    /** 0x18 */ SVECTOR *unk18;
    /** 0x1C */ D_800E1D58_Struct_unk1C *unk1C;
    /** 0x20 */ D_800E1D58_Struct_unk20 *unk20;
    /** 0x24 */ s32 unk24;
    /** 0x28 */ s32 unk28;
    /** 0x2C */ s32 unk2C;
    /** 0x30 */ s32 unk30;
    /** 0x34 */ s32 unk34;
    /** 0x38 */ s32 unk38;
    /** 0x3C */ s32 unk3C;
    /** 0x40 */ u8 pad40[4];
    /** 0x44 */ u8 *unk44;
    /** 0x48 */ u8 pad48[0xA];
    /** 0x52 */ u16 unk52;
    /** 0x54 */ u16 *unk54;
    /** 0x58 */ u32 *unk58;
    /** 0x5C */ u8 unk5C;
    /** 0x5D */ u8 unk5D;
    /** 0x5E */ u8 unk5E;
    /** 0x5F */ u8 pad5F;
} D_800E1D58_Struct;

extern D_800E1D58_Struct *D_800E1D58[64];
extern s32 D_800DDB80[];
extern u16 D_800E1E58[];
extern u8 D_800E3E5E;
extern s32 D_800C5DB0;
extern s32 D_800C5DB4;
extern MATRIX D_800C5DB8;
extern MATRIX D_800C5DD8;
extern s16 D_800C5DF8[];
extern s16 D_800C65F8[];

typedef union {
    SVECTOR sv;
    struct {
        /** 0x00 */ u32 unk0;
        /** 0x04 */ s32 unk4;
    } word;
    struct {
        /** 0x00 */ u8 pad0[6];
        /** 0x06 */ u16 unk6;
    } half;
} func_800BFBFC_scratch;

#define FUNC_800BFBFC_SCRATCH_UNK6_FLAG_1 0x1
#define FUNC_800BFBFC_SCRATCH_UNK6_FLAG_100 0x100

extern void func_800BF80C(WorldBlock *p, s32 *ot, WorldPrimBank *pools);
extern void func_800BFBFC(s32 arg0);
extern void func_800BFCC0(s32 *arg0, MATRIX *arg1);
extern void func_800BFFEC(void);
extern void func_800C0084(s32 arg0, SVECTOR *arg1, s32 arg2);
extern void func_800C0154(s32 arg0, SVECTOR *arg1, s32 arg2);
extern void func_800C0224(s32 arg0, VECTOR *arg1, s32 arg2);
extern u8 *func_800C22B0(s32 arg0, u32 arg1);
extern void func_800C239C(s32 arg0, s32 arg1, void *arg2, s32 arg3);
#define FUNC_800C2B04_ARG1_D 13
extern void func_800C2B04(s32 arg0, s32 arg1, u32 arg2, s32 arg3);
extern u8 *func_800C2C00(s8 *arg0, u8 *arg1, s32 *arg2, D_800D2130_Struct *arg3, D_800D2290_Struct *arg4, U64 *arg5, s32 arg6, U64 *arg7);
extern void func_800C3DB0(void (*callback)(void));

#endif /* WORLD_WE_OBJECT11_H */
