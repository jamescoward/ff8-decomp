/**
 * @file effect_154.c
 * @brief Ultra Waves
 */
#include "common.h"
#include "effect.h"
#include "effect/effect_154.h"
#include "battle/bc_object14.h"

#define D_801A7FE4_SIZE 0xC000
#define D_801A71B4_COUNT 2
#define D_801A7FD4_COUNT 100
#define D_801DCAC4_COUNT 100
#define func_801A1F7C_COUNT 35

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801A71B4_Node;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
} D_801A7FD4_Node;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ u8 pad2[0x16];
} D_801DCAC4_Entry;

extern u8 D_801A7FE4[2][D_801A7FE4_SIZE];
extern u8 *D_801BFFE4;
extern EffectAnimSet *D_801A7188;
extern s32 D_801A718C;
extern s32 D_801A7190;
extern D_801A71B4_Node D_801A7194[D_801A71B4_COUNT];
extern func_800B2A84_List D_801A7FD4;
extern func_800B2A84_List D_801A71B4;
extern D_801A7FD4_Node D_801A71C4[D_801A7FD4_COUNT];
extern u8 D_801A28C4[];
extern u8 D_801A2A54[];
extern u32 D_801A6F98[];
extern D_801DCAC4_Entry D_801DCAC4[D_801DCAC4_COUNT];

static s32 func_801A1F7C(D_801A7FD4_Node *arg0);
static s32 func_801A27D0(D_801A71B4_Node *arg0);
static s32 func_801A2828(D_801A71B4_Node *arg0);

void func_801A1580(void);
void func_801A1BC0(s32 arg0, s32 arg1);
void func_801A1DE0(u8 arg0, u32 arg1);
s32 func_801A2514(D_801A7FD4_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801A71B4_Node *task;
    D_801A7FD4_Node *node;
    s32 i;

    D_801A7188 = arg0;
    D_801A718C = arg0->anims->parts->half[0].unk0;
    D_801A7190 = arg0->slot;
    func_800B2A00(&D_801A71B4, D_801A7194, sizeof(D_801A71B4_Node), D_801A71B4_COUNT);
    task = func_800B2A84(&D_801A71B4, func_801A2828);
    task->unkC = 0;
    func_800B2A00(&D_801A7FD4, D_801A71C4, sizeof(D_801A7FD4_Node), D_801A7FD4_COUNT);
    node = func_800B2A84(&D_801A7FD4, func_801A2514);
    node->unkC = 0;
    for (i = 0; i < D_801DCAC4_COUNT; i++) {
        D_801DCAC4[i].unk0 = 0;
    }
    func_800C3BE0(D_801A28C4);
    func_800BB084(D_801A2A54);
    return &D_801A71B4;
}

INCLUDE_ASM("asm/ovl/effect_154/nonmatchings/effect_154", func_801A00F4);

INCLUDE_ASM("asm/ovl/effect_154/nonmatchings/effect_154", func_801A0488);

INCLUDE_ASM("asm/ovl/effect_154/nonmatchings/effect_154", func_801A0878);

INCLUDE_ASM("asm/ovl/effect_154/nonmatchings/effect_154", func_801A0D88);

INCLUDE_ASM("asm/ovl/effect_154/nonmatchings/effect_154", func_801A1398);

void func_801A151C(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 1;
    }
}

void func_801A154C(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 0;
    }
}

INCLUDE_ASM("asm/ovl/effect_154/nonmatchings/effect_154", func_801A1580);

INCLUDE_ASM("asm/ovl/effect_154/nonmatchings/effect_154", func_801A1834);

INCLUDE_ASM("asm/ovl/effect_154/nonmatchings/effect_154", func_801A1998);

INCLUDE_ASM("asm/ovl/effect_154/nonmatchings/effect_154", func_801A1BC0);

static void func_801A1DBC(MATRIX *arg0) {
    // The first eight elements are cleared as four packed words.
    *(s32 *)&arg0->m[0][0] = *(s32 *)&arg0->m[0][2] = *(s32 *)&arg0->m[1][1] = *(s32 *)&arg0->m[2][0] = 0;
    arg0->m[0][0] = arg0->m[1][1] = arg0->m[2][2] = ONE;
}

INCLUDE_ASM("asm/ovl/effect_154/nonmatchings/effect_154", func_801A1DE0);

static s32 func_801A1F7C(D_801A7FD4_Node *arg0) {
    if (arg0->unkC < func_801A1F7C_COUNT) {
        func_801A1580();
        func_801A1BC0(arg0->unkC, func_801A1F7C_COUNT);
        func_801A1DE0(D_800E3F78, D_801A6F98[arg0->unkC]);
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_801A154C();
    }
    if (arg0->unkC == func_801A1F7C_COUNT) {
        func_801A151C();
    }
    arg0->unkC++;
    return arg0->unkC > func_801A1F7C_COUNT ? 2 : 0;
}

INCLUDE_ASM("asm/ovl/effect_154/nonmatchings/effect_154", func_801A2054);

INCLUDE_ASM("asm/ovl/effect_154/nonmatchings/effect_154", func_801A2514);

static s32 func_801A27D0(D_801A71B4_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801A7FE4[0], (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return arg0->unkE != 0 ? 2 : 0;
}

static s32 func_801A2828(D_801A71B4_Node *arg0) {
    D_801A71B4_Node *task;
    s32 count;

    D_801BFFE4 = (arg0->unkC & 1) ? D_801A7FE4[1] : D_801A7FE4[0];
    count = func_800B2B68(&D_801A7FD4);
    if (count == 0) {
        task = func_800B2A84(&D_801A71B4, func_801A27D0);
        task->unkC = 0;
        task->unkE = 0;
    }
    arg0->unkC++;
    return count == 0 ? 2 : 0;
}
