/**
 * @file effect_325_542C.c
 * @brief Diablos Summon (Dark Messenger)
 */
#include "common.h"
#include "battle/bc_object14.h"
#include "effect/lib/rot.h"
#include "effect/lib/func_801A0370.h"

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019542C);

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

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80195F08);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80195F70);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80195FD8);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_801961E4);

static void func_80196804(void) {
    func_800C5338(0x1);
}

void func_80196824(void) {
    func_800C5338(0);
}

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80196844);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80196884);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80196954);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019698C);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80196A38);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80196AF0);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80196BB0);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80196C44);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80196CC0);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80196CF0);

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

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019871C);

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
