#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "snd_init.h"
#include "effect/effect_344.h"

#define D_801C27E8_COUNT 1

#define D_801C2808_COUNT 100

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x16];
} D_801C2808_Node;

extern EffectAnimSet *D_801C27D8;

extern s32 D_801C27DC;

extern s32 D_801C27E0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
} D_801C27E8_Node;

extern D_801C27E8_Node D_801C27E8[D_801C27E8_COUNT];

extern func_800B2A84_List D_801C27F8;

extern D_801C2808_Node D_801C2808[D_801C2808_COUNT];

extern func_800B2A84_List D_801C3618;

extern func_800B3270_arg0 D_801A027C;

extern u8 D_801C25CC[];

extern u8 D_801D362C;

static s32 func_801A00C0(D_801C2808_Node *arg0);

static s32 func_801A0210(D_801C27E8_Node *arg0);

#define D_801C3628_HALF 0x8000

extern u8 D_801C3628[];

extern void *D_801D3628;

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801C27E8_Node *root;
    D_801C2808_Node *task;

    D_801C27D8 = arg0;
    D_801C27DC = arg0->anims->parts->half[0].unk0;
    D_801C27E0 = arg0->slot;
    func_800B2A00(&D_801C27F8, D_801C27E8, sizeof(D_801C27E8_Node), D_801C27E8_COUNT);
    root = func_800B2A84(&D_801C27F8, func_801A0210);
    root->unkC = 0;
    func_800B2A00(&D_801C3618, D_801C2808, sizeof(D_801C2808_Node), D_801C2808_COUNT);
    task = func_800B2A84(&D_801C3618, func_801A00C0);
    task->unkC = 0;
    return &D_801C27F8;
}

static s32 func_801A00C0(D_801C2808_Node *arg0) {
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        sndCmdC1(0, 120, 0);
    }
    if (arg0->unkC == 30) {
        func_800B3270(&D_801A027C, &D_801D362C);
    }
    if (D_801D362C == 0 && arg0->unkC == 31) {
        return 0;
    }
    if (arg0->unkC == 32) {
        func_800C3BE0(D_801C25CC);
        func_800C2AB0(&D_800EF2D0[D_801C27E0], 20);
    }
    if (arg0->unkC == 34) {
        func_800B32E0(0, 127);
        if (arg0->unkC == 34) {
            func_800BFE1C(D_801C27D8->anims->parts);
        }
    }
    arg0->unkC++;
    return arg0->unkC > 35 ? 2 : 0;
}

static s32 func_801A0210(D_801C27E8_Node *arg0) {
    s32 active;

    D_801D3628 = (arg0->unkC & 1) ? D_801C3628 + D_801C3628_HALF : D_801C3628;
    active = func_800B2B68(&D_801C3618);
    arg0->unkC++;
    return (active == 0) * 2;
}
