#include "common.h"
#include "effect/effect_290_3408.h"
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

extern s32 D_801AA754;

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A3408);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A393C);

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

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A3CC8);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A40FC);

static s32 func_801A42C8(void) {

    D_801AA754 = (D_801AA754 * 128 - D_801AA754 - D_801AA754 - D_801AA754 + 14) & 0x7FFF;
    return D_801AA754;
}

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A42F4);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A43DC);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A4444);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A4800);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A4BCC);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A4DF0);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A4E78);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A5120);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A5240);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A52B4);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A5308);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A5454);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A57EC);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A5880);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A5B10);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A5BF8);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A60D4);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A614C);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A6238);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A6324);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A63F0);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A67DC);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A6938);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A69E0);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A6E2C);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A7204);
