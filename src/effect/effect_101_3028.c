#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_101_3028.h"
#include "psxsdk/inline_c.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3434_arg0;

extern u8 D_801A63D0[];
extern EffectAnimSet *D_801A66C4;
extern BattleEffectSlot *D_801A66C8;
extern BattleEffectSlot *D_801A66CC;
extern func_800B2A84_List D_801A66E0;
extern func_801A3434_arg0 D_801A66F0;
extern u8 *D_801A6708;
extern u8 D_801A670C[];

s32 func_801A3434(func_801A3434_arg0 *arg0);

void func_801A3028(SVECTOR *arg0, SVECTOR *arg1) {
    MATRIX m;
    EffectJoint *joints = D_801A66C8->unk060.mesh->skeleton->joints;

    func_800BC420(&D_801A66C8->unk060);
    CompMatrix(&D_801A66C8->mtx, &joints[arg0->pad].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stsv(arg1);
}

INCLUDE_ASM("asm/ovl/effect_101/nonmatchings/effect_101_3028", func_801A311C);

INCLUDE_ASM("asm/ovl/effect_101/nonmatchings/effect_101_3028", func_801A3434);

func_800B2A84_List *func_801A35F4(EffectAnimSet *arg0) {
    func_801A3434_arg0 *task;

    func_800BB084(D_801A670C);
    D_801A6708 = D_801A670C;
    D_801A66C4 = arg0;
    D_801A66C8 = &D_800EF2D0[arg0->slot];
    D_801A66CC = &D_800EF2D0[arg0->anims->parts->half[0].unk0];
    D_801A66CC->flags |= BATTLE_SLOT_FLAG_UNK04;
    func_800B2A00(&D_801A66E0, &D_801A66F0, sizeof(D_801A66F0), 1);
    task = func_800B2A84(&D_801A66E0, func_801A3434);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A63D0);
    return &D_801A66E0;
}
