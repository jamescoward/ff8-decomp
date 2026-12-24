#include "common.h"
#include "effect/effect_308_3408.h"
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

extern s32 D_801ABCB0;

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308_3408", func_801A3408);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308_3408", func_801A393C);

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

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308_3408", func_801A3CC8);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308_3408", func_801A40FC);

static s32 func_801A42C8(void) {

    D_801ABCB0 = (D_801ABCB0 * 128 - D_801ABCB0 - D_801ABCB0 - D_801ABCB0 + 14) & 0x7FFF;
    return D_801ABCB0;
}

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308_3408", func_801A42F4);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308_3408", func_801A435C);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308_3408", func_801A46BC);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308_3408", func_801A49F0);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308_3408", func_801A4C14);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308_3408", func_801A4C9C);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308_3408", func_801A4F18);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308_3408", func_801A4FC8);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308_3408", func_801A513C);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308_3408", func_801A5270);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308_3408", func_801A53C4);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308_3408", func_801A5418);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308_3408", func_801A56B4);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308_3408", func_801A5728);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308_3408", func_801A577C);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308_3408", func_801A58C8);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308_3408", func_801A5978);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308_3408", func_801A5ED0);

POLY_F4 *func_801A5F5C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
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

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308_3408", func_801A6018);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308_3408", func_801A6404);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308_3408", func_801A6580);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308_3408", func_801A661C);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308_3408", func_801A69B8);

INCLUDE_ASM("asm/ovl/effect_308/nonmatchings/effect_308_3408", func_801A6C58);
