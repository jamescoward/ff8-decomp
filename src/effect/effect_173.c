/**
 * @file effect_173.c
 * @brief Ice Breath
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "effect/effect_173.h"
#include "effect/effect_173_0330.h"

#define D_801E817C_COUNT 2
#define D_801E81AC_COUNT 100

extern u8 D_801A3E48[];
extern u8 D_801A3F18[];
extern s32 D_801E8170;
extern D_801E819C_Node D_801E817C[D_801E817C_COUNT];
extern D_801E8FBC_Node D_801E81AC[D_801E81AC_COUNT];

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801E819C_Node *task;
    D_801E8FBC_Node *node;
    s32 i;

    D_801E8FCC = D_801A3F18;
    D_801E816C = arg0;
    D_801E8170 = arg0->anims->parts->half[0].unk0;
    D_801E8174 = arg0->slot;
    func_800B2A00(&D_801E819C, D_801E817C, sizeof(D_801E819C_Node), D_801E817C_COUNT);
    task = func_800B2A84(&D_801E819C, func_801A3DA0);
    task->unkC = 0;
    func_800B2A00(&D_801E8FBC, D_801E81AC, sizeof(D_801E8FBC_Node), D_801E81AC_COUNT);
    node = func_800B2A84(&D_801E8FBC, func_801A3790);
    node->unkC = 0;
    for (i = 0; i < D_801E904C_COUNT; i++) {
        D_801E904C[i].unk0 = 0;
    }
    func_800C3BE0(D_801A3E48);
    func_800BB084(D_801A3F18);
    return &D_801E819C;
}
