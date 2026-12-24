#include "common.h"
#include "effect/effect_298_3408.h"
#include "effect/lib/fill.h"
#include "effect/gte_func_801A459C.h"

#define FUNC_801A3B70_POINT_UNK6_FLAG_10 0x10

#define FUNC_801A3B70_POINT_UNK6_FLAG_8 0x8

#define FUNC_801A3B70_POINT_UNK6_FLAG_4 0x4

#define FUNC_801A3B70_POINT_UNK6_FLAG_2 0x2

#define FUNC_801A3B70_POINT_UNK6_FLAG_1 0x1

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ u8 unk6;
    /** 0x07 */ u8 unk7;
} func_801A3B70_point;

typedef struct {
    /** 0x00 */ u8 pad00[0x0C - 0x00];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ u8 pad14[0x1C - 0x14];
    /** 0x1C */ func_801A3B70_point unk1C;
} func_801A3B70_arg2;

extern s32 D_801AB820;

typedef struct {
    /** 0x0000 */ u8 unk0[64][0x20];
    /** 0x0800 */ u8 unk800[0x4E8];
    /** 0x0CE8 */ u8 unkCE8[0x1A2C - 0xCE8];
    /** 0x1A2C */ u8 unk1A2C[2][0x10000];
} D_801AFCCC_data;

extern D_801AFCCC_data D_801AFCCC;

extern D_801AFCCC_data *D_801AB828;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A7088_arg0;

extern func_801A7088_arg0 D_801AB808;

extern func_800B2A84_List D_801AB7F8;

extern BattleEffectSlot *D_801AB7B4;

extern EffectAnimSet *D_801AB7B0;

extern u8 D_801AB668[];

s32 func_801A7088(func_801A7088_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A3408);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A393C);

void func_801A3B70(s16 **arg0, func_801A3B70_point **arg1, func_801A3B70_arg2 *arg2, u8 arg3) {
    s16 *vertex = *arg0;
    func_801A3B70_point *point = *arg1;
    s32 count = *vertex++;

    // An ascending loop doesn't match.
    while (--count != -1) {
        gte_func_801A459C(vertex);
        gte_rtps();
        vertex += 3;
        gte_stsxy(&arg2->unk1C.unk0);
        gte_stszotz(&arg2->unk1C.unk4);
        if (arg2->unk1C.unk4 <= 0) {
            point->unk6 = FUNC_801A3B70_POINT_UNK6_FLAG_10;
        } else {
            arg2->unk1C.unk6 = 0;
            arg2->unk1C.unk7 = arg3;
            if (arg2->unk1C.unk0 < arg2->unkC) {
                arg2->unk1C.unk6 |= FUNC_801A3B70_POINT_UNK6_FLAG_1;
            } else if (arg2->unk1C.unk0 >= arg2->unk10) {
                arg2->unk1C.unk6 |= FUNC_801A3B70_POINT_UNK6_FLAG_2;
            }
            if (arg2->unk1C.unk2 < arg2->unkE) {
                arg2->unk1C.unk6 |= FUNC_801A3B70_POINT_UNK6_FLAG_4;
            } else if (arg2->unk1C.unk2 >= arg2->unk12) {
                arg2->unk1C.unk6 |= FUNC_801A3B70_POINT_UNK6_FLAG_8;
            }
            *point = arg2->unk1C;
        }
        point++;
    }
    *arg0 = vertex;
    *arg1 = point;
}

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A3CC8);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A40FC);

static s32 func_801A42C8(void) {

    D_801AB820 = (D_801AB820 * 128 - D_801AB820 - D_801AB820 - D_801AB820 + 14) & 0x7FFF;
    return D_801AB820;
}

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A42F4);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A43D0);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A4438);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A4838);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A4C04);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A4E28);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A4EB0);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A5144);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A51F4);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A5368);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A549C);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A55F0);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A5644);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A5924);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A5998);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A59EC);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A5B38);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A5ED0);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A5F64);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A61F4);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A62DC);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A6834);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A68AC);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A6C98);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A6E14);

POLY_F4 *func_801A6EB0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
    arg4->x1 = arg4->x3 = 320;
    arg4->y2 = arg4->y3 = 216;
    setPolyF4(arg4);
    setSemiTrans(arg4, 1);
    arg4->y0 = arg4->y1 = arg4->x2 = arg4->x0 = 0;
    arg4->r0 = arg0 * arg3 >> 12;
    arg4->g0 = arg1 * arg3 >> 12;
    arg4->b0 = arg2 * arg3 >> 12;
    addPrim(&D_800FA5E8->frontOT[3], arg4);
    return arg4 + 1;
}

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A6F6C);

INCLUDE_ASM("asm/ovl/effect_298/nonmatchings/effect_298_3408", func_801A7088);

func_800B2A84_List *func_801A7304(EffectAnimSet *arg0) {
    func_801A7088_arg0 *task;

    func_800BB084(&D_801AFCCC);
    D_801AB828 = &D_801AFCCC;
    D_801AB7B0 = arg0;
    D_801AB7B4 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801AB7F8, &D_801AB808, sizeof(D_801AB808), 1);
    task = func_800B2A84(&D_801AB7F8, func_801A7088);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801AB668);
    return &D_801AB7F8;
}
