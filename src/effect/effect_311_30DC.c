#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_311_30DC.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A4F18_arg0;

extern u8 D_801AB088[];
extern func_800B2A84_List D_801AB54C;
extern u8 D_801AD700[];
extern EffectAnimSet *D_801CF070;
extern BattleEffectSlot *D_801CF074;
extern func_801A4F18_arg0 D_801CF080;
extern u8 *D_801CF098;

s32 func_801A4F18(func_801A4F18_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_311/nonmatchings/effect_311_30DC", func_801A30DC);

INCLUDE_ASM("asm/ovl/effect_311/nonmatchings/effect_311_30DC", func_801A3290);

INCLUDE_ASM("asm/ovl/effect_311/nonmatchings/effect_311_30DC", func_801A34DC);

INCLUDE_ASM("asm/ovl/effect_311/nonmatchings/effect_311_30DC", func_801A379C);

INCLUDE_ASM("asm/ovl/effect_311/nonmatchings/effect_311_30DC", func_801A3980);

INCLUDE_ASM("asm/ovl/effect_311/nonmatchings/effect_311_30DC", func_801A3BCC);

INCLUDE_ASM("asm/ovl/effect_311/nonmatchings/effect_311_30DC", func_801A41B0);

INCLUDE_ASM("asm/ovl/effect_311/nonmatchings/effect_311_30DC", func_801A425C);

INCLUDE_ASM("asm/ovl/effect_311/nonmatchings/effect_311_30DC", func_801A43B8);

INCLUDE_ASM("asm/ovl/effect_311/nonmatchings/effect_311_30DC", func_801A48D8);

INCLUDE_ASM("asm/ovl/effect_311/nonmatchings/effect_311_30DC", func_801A4A80);

INCLUDE_ASM("asm/ovl/effect_311/nonmatchings/effect_311_30DC", func_801A4CEC);

INCLUDE_ASM("asm/ovl/effect_311/nonmatchings/effect_311_30DC", func_801A4D44);

INCLUDE_ASM("asm/ovl/effect_311/nonmatchings/effect_311_30DC", func_801A4ED4);

INCLUDE_ASM("asm/ovl/effect_311/nonmatchings/effect_311_30DC", func_801A4F18);

func_800B2A84_List *func_801A51C0(EffectAnimSet *arg0) {
    func_801A4F18_arg0 *task;

    func_800BB084(D_801AD700);
    D_801CF098 = D_801AD700;
    D_801CF070 = arg0;
    D_801CF074 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801AB54C, &D_801CF080, sizeof(D_801CF080), 1);
    task = func_800B2A84(&D_801AB54C, func_801A4F18);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801AB088);
    return &D_801AB54C;
}
