/**
 * @file effect_325_542C.c
 * @brief Diablos Summon (Dark Messenger)
 */
#include "common.h"
#include "battle/bc_object14.h"
#include "effect/lib/rot.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_325_542C.h"
#include "battle/bc_object1.h"

#define FUNC_80195F70_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_80195F70_arg1;

#define FUNC_80195F08_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_80195F08_arg1;

typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
} func_80196C44_arg2;

void func_80196824(void);

static void func_80196804(void);

extern s32 D_801A3DA0;

void func_80196884(s32 arg0);

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 *unk4;
} D_801A3E38_Entry;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ D_801A3E38_Entry unk8[0];
} D_801A3E38_Struct;

extern D_801A3E38_Struct *D_801A3E38;

void func_8019698C(void);

void func_8019542C(MATRIX *arg0, MATRIX *arg1) {
    VECTOR side;
    VECTOR up;
    VECTOR forward;

    up.vx = arg0->m[0][1];
    up.vy = arg0->m[1][1];
    up.vz = arg0->m[2][1];
    VectorNormal(&up, &up);
    arg1->m[0][1] = up.vx;
    arg1->m[1][1] = up.vy;
    arg1->m[2][1] = up.vz;
    side.vx = up.vy;
    side.vy = -up.vx;
    side.vz = 0;
    VectorNormal(&side, &side);
    arg1->m[0][0] = side.vx;
    arg1->m[1][0] = side.vy;
    arg1->m[2][0] = side.vz;
    OuterProduct12(&side, &up, &forward);
    VectorNormal(&forward, &forward);
    arg1->m[0][2] = forward.vx;
    arg1->m[1][2] = forward.vy;
    arg1->m[2][2] = forward.vz;
    arg1->t[0] = arg0->t[0];
    arg1->t[1] = arg0->t[1];
    arg1->t[2] = arg0->t[2];
}

void func_80195550(SVECTOR *arg0, MATRIX *arg1) {
    MATRIX ry;
    MATRIX rx;
    MATRIX rz;
    MATRIX yx;

    effectMatrixSetRotY(arg0->vy, &ry);
    effectMatrixSetRotX(arg0->vx, &rx);
    MulMatrix0(&ry, &rx, &yx);
    effectMatrixSetRotZ(arg0->vz, &rz);
    MulMatrix0(&yx, &rz, arg1);
}

void func_801955E0(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_801956E4);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80195D88);

static void func_80195F08(s32 arg0, func_80195F08_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_80195F08_END) {
            return;
        }
        arg1++;
        recordId = arg1->unk0;
    }
    vec = &arg1->unk4;
    arg1++;
    if (recordId == arg0) {

        *arg2++ = vec->vx;
        *arg2++ = vec->vy;
        *arg2 = vec->vz;
    }
}

static void func_80195F70(s32 arg0, func_80195F70_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_80195F70_END) {
            return;
        }
        arg1++;
        recordId = arg1->unk0;
    }
    words = arg1->unk4;
    arg1++;
    if (recordId == arg0) {

        *arg2++ = *words++;
        *arg2++ = *words++;
        *arg2 = *words;
    }
}

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80195FD8);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_801961E4);

static void func_80196804(void) {
    func_800C5338(0x1);
}

void func_80196824(void) {
    func_800C5338(0);
}

void func_80196844(D_801A3E38_Struct *arg0) {
    D_801A3E38 = arg0;
    D_801A3E38->unk0 = 0;
    D_801A3E38->unk1 = 0;
    D_801A3E38->unk3 = D_801A3E38->unk4 = 0;
    D_801A3E38->unk2 = 1;
    D_8019DF38 = 0;
}

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80196884);

void func_80196954(s16 arg0, u8 *arg1, s16 arg2) {
    D_801A3E38_Struct *queue = D_801A3E38;
    D_801A3E38_Entry *entry = &queue->unk8[queue->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_8019698C(void) {
    D_801A3E38_Entry *entry;

    if (D_801A3E38->unk0 == 0) {
        if (D_801A3E38->unk4 < D_801A3E38->unk3) {
            entry = &D_801A3E38->unk8[D_801A3E38->unk4];
            if (D_801A3E38->unk1 != 0) {
                D_801A3E38->unk1--;
            } else {
                func_8009B5C4(entry->unk2, entry->unk4, 0, func_80196884);
                D_801A3E38->unk0 = 1;
            }
        } else if (D_801A3E38->unk1 != 0) {
            D_801A3E38->unk1--;
        }
    }
}

s32 func_80196A38(void) {
    if (D_801A3E38->unk3 != D_801A3E38->unk4 || D_801A3E38->unk0 != 0 || D_801A3E38->unk2 == 0 || D_801A3E38->unk1 != 0) {
        func_8019698C();
        func_80196804();
        D_8019DF38 = 1;
        return 1;
    }
    func_80196824();
    D_8019DF38 = 0;
    D_801A3E38->unk3 = D_801A3E38->unk4 = 0;
    D_801A3E38->unk2 = 1;
    return 0;
}

s32 func_80196AF0(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801A3E38->unk4 && D_801A3E38->unk2 != 0 && D_801A3E38->unk1 == 0) || arg0 + 1 < D_801A3E38->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_8019698C();
    }
    if (passed != 0) {
        func_80196824();
    } else {
        func_80196804();
    }
    D_8019DF38 = passed == 0;
    return passed;
}

s32 func_80196BB0(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801A3E38->unk4 && D_801A3E38->unk2 != 0 && D_801A3E38->unk1 == 0) || arg0 + 1 < D_801A3E38->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_8019698C();
    }
    return passed;
}

static void func_80196C44(BattleEffectSlot *arg0, EffectMesh *arg1, func_80196C44_arg2 *arg2) {
    arg0->flags = BATTLE_SLOT_FLAG_UNK02;
    arg0->unk07C = -1;
    arg0->unk08C = NULL;
    arg0->unk078 = NULL;
    arg0->unk060.unk001 = 0;
    arg0->unk060.unk000 = 0;
    arg0->unk060.mesh = arg0->unk060.unk008 = arg1;
    arg0->unk060.unk00C.unk0.bytes[1] = 0;
    arg0->unk028.word = 0x808080;
    arg1->skeleton = (EffectSkeleton *)((u8 *)arg2 + arg2->unk4);
    arg1->parts = (u32 *)((u8 *)arg2 + arg2->unk8);
    arg1->unk008 = (u8 *)arg2 + arg2->unkC;
    arg1->unk00C.u = (u16 *)((u8 *)arg2 + arg2->unk10);
}

static void func_80196CC0(BattleEffectSlot *arg0, s16 arg1) {
    func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg1);
}

static void func_80196CF0(BattleEffectSlot *arg0) {
    if (func_800BCA3C(&arg0->unk060, &arg0->unk060.unk00C) == 1) {
        func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg0->unk060.unk00C.unk0.b);
    }
}

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80196D50);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80196E48);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019769C);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019784C);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80197A68);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80197B60);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80197D30);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80197DFC);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80197EF4);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80197FA4);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80198028);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80198238);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80198544);

static s32 func_8019871C(void) {

    D_801A3DA0 = (D_801A3DA0 * 128 - D_801A3DA0 - D_801A3DA0 - D_801A3DA0 + 14) & 0x7FFF;
    return D_801A3DA0;
}

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80198748);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80198DE0);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80198F54);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80198F94);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019940C);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80199488);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80199684);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80199710);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80199880);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019990C);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019998C);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80199A24);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80199C9C);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80199D58);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80199E10);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80199F24);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019A038);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019A254);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019A4F4);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019A6E0);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019A880);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019A988);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019AB20);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019ABFC);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019ACBC);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019AD3C);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019AF60);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019B01C);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019B0A4);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019D9C4);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019DD28);
