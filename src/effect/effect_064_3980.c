/**
 * @file effect_064_3980.c
 * @brief Griever Tail Falling Off
 */
#include "common.h"
#include "psxsdk/libgte.h"
#include "psxsdk/inline_c.h"
#include "effect/effect_064_3980.h"
#include "effect/gte_func_801A459C.h"

extern BattleEffectSlot *D_801AAEF4;

#define FUNC_801A459C_POINT_UNK6_FLAG_1 0x1
#define FUNC_801A459C_POINT_UNK6_FLAG_2 0x2
#define FUNC_801A459C_POINT_UNK6_FLAG_4 0x4
#define FUNC_801A459C_POINT_UNK6_FLAG_8 0x8
#define FUNC_801A459C_POINT_UNK6_FLAG_10 0x10

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ u8 unk6;
    /** 0x07 */ u8 unk7;
} func_801A459C_point;

typedef struct {
    /** 0x00 */ u8 pad00[0x0C - 0x00];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ u8 pad14[0x1C - 0x14];
    /** 0x1C */ func_801A459C_point unk1C;
} func_801A459C_arg2;

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A3980);

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A3DB4);

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A4368);

void func_801A459C(s16 **arg0, func_801A459C_point **arg1, func_801A459C_arg2 *arg2, u8 arg3) {
    s16 *vertex = *arg0;
    func_801A459C_point *point = *arg1;
    s32 count = *vertex++;

    // An ascending loop doesn't match.
    while (--count != -1) {
        gte_func_801A459C(vertex);
        gte_rtps();
        vertex += 3;
        gte_stsxy(&arg2->unk1C.unk0);
        gte_stszotz(&arg2->unk1C.unk4);
        if (arg2->unk1C.unk4 <= 0) {
            point->unk6 = FUNC_801A459C_POINT_UNK6_FLAG_10;
        } else {
            arg2->unk1C.unk6 = 0;
            arg2->unk1C.unk7 = arg3;
            if (arg2->unk1C.unk0 < arg2->unkC) {
                arg2->unk1C.unk6 |= FUNC_801A459C_POINT_UNK6_FLAG_1;
            } else if (arg2->unk1C.unk0 >= arg2->unk10) {
                arg2->unk1C.unk6 |= FUNC_801A459C_POINT_UNK6_FLAG_2;
            }
            if (arg2->unk1C.unk2 < arg2->unkE) {
                arg2->unk1C.unk6 |= FUNC_801A459C_POINT_UNK6_FLAG_4;
            } else if (arg2->unk1C.unk2 >= arg2->unk12) {
                arg2->unk1C.unk6 |= FUNC_801A459C_POINT_UNK6_FLAG_8;
            }
            *point = arg2->unk1C;
        }
        point++;
    }
    *arg0 = vertex;
    *arg1 = point;
}

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A46F4);

void func_801A48C4(s32 arg0, s32 arg1, SVECTOR *arg2) {
    SVECTOR pos;
    EffectJoint *parent;
    EffectJoint *joints = D_801AAEF4->unk060.mesh->skeleton->joints;
    EffectJoint *joint = &joints[arg0];

    *(s32 *)&pos = 0; // vx and vy
    if (joint->unk000 >= 0) {
        parent = joints + joint->unk000;
        pos.vz = parent->unk002 * arg1 >> 12;
    } else {
        pos.vz = 0;
    }
    SetRotMatrix(&joint->mtx);
    SetTransMatrix(&joint->mtx);
    gte_ldv0(&pos);
    gte_rt();
    gte_stsv(arg2);
}

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A499C);

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A4A48);

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A4B34);

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A4B74);

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A4C70);

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A4DFC);

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A4F30);

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A5084);

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A50D8);

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A53B8);

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A542C);

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A5480);

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A55CC);

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A567C);

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A5BB8);

POLY_F4 *func_801A5C44(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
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

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A5D00);

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A5DB4);

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A6150);

INCLUDE_ASM("asm/ovl/effect_064/nonmatchings/effect_064_3980", func_801A6330);
