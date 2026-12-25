/**
 * @file effect_307.c
 * @brief Ray-Bomb (Quistis)
 */
#include "common.h"
#include "effect.h"
#include "effect/effect_307.h"

s32 func_801A2644(void);

extern void *D_801D8E4C;

extern BattleSpriteAnim D_801D518C;

#define D_801D8E68_COUNT 80

#define D_801D8028_COUNT 100

#define D_801D7FF8_COUNT 2

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u8 pad04[0x14];
} D_801D8E68_Struct;

extern D_801D8E68_Struct D_801D8E68[];

typedef struct {
    /** 0x00000 */ u8 unk0[2][0x8000];
    /** 0x10000 */ u8 unk10000[1]; // the real length isn't known
} D_801D8E48_Struct;

extern D_801D8E48_Struct *D_801D8E48;

extern func_800B2A84_List D_801D8E38;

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
} D_801D8E38_Node;

extern D_801D8E38_Node D_801D8028[];

extern func_800B2A84_List D_801D8018;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801D6834_Node;

extern D_801D6834_Node D_801D7FF8[];

extern s32 D_801D7FF0;

extern EffectAnimSet *D_801D7FE8;

extern D_801D8E48_Struct D_801A4598;

extern u8 D_801A2890[];

static s32 func_801A2810(D_801D6834_Node *arg0);

s32 func_801A178C(D_801D8E38_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801D6834_Node *node0;
    D_801D8E38_Node *node1;
    s32 i;

    D_801D8E48 = &D_801A4598;
    D_801D7FE8 = arg0;
    D_801D7FF0 = arg0->slot;
    func_800B2A00(&D_801D8018, D_801D7FF8, sizeof(D_801D6834_Node), D_801D7FF8_COUNT);
    node0 = func_800B2A84(&D_801D8018, func_801A2810);
    node0->unkC = 0;
    func_800B2A00(&D_801D8E38, D_801D8028, sizeof(D_801D8E38_Node), D_801D8028_COUNT);
    node1 = func_800B2A84(&D_801D8E38, func_801A178C);
    node1->unkC = 0;
    func_800C3BE0(D_801A2890);
    func_800BB084(&D_801A4598);
    for (i = 0; i < D_801D8E68_COUNT; i++) {
        D_801D8E68[i].unk0 = 0;
    }
    return &D_801D8018;
}

INCLUDE_ASM("asm/ovl/effect_307/nonmatchings/effect_307", func_801A00F4);

INCLUDE_ASM("asm/ovl/effect_307/nonmatchings/effect_307", func_801A02D8);

INCLUDE_ASM("asm/ovl/effect_307/nonmatchings/effect_307", func_801A047C);

static s32 func_801A0644(D_801D8E38_Node *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unk10, arg0->unk1C, -(arg0->unk1C >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801D8E4C;
    prim->anim = &D_801D518C;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk10.vy += arg0->unk10.pad;
    arg0->unkC++;
    return arg0->unkC >= arg0->unkE ? 2 : 0;
}

INCLUDE_ASM("asm/ovl/effect_307/nonmatchings/effect_307", func_801A0724);

INCLUDE_ASM("asm/ovl/effect_307/nonmatchings/effect_307", func_801A0D3C);

INCLUDE_ASM("asm/ovl/effect_307/nonmatchings/effect_307", func_801A0EA8);

INCLUDE_ASM("asm/ovl/effect_307/nonmatchings/effect_307", func_801A1058);

static s32 func_801A16AC(D_801D6834_Node *arg0) {
    if (arg0->unkC == 0) {
        arg0->unkE = 0;
        func_800B2FF8(D_801D8E48->unk10000, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return arg0->unkE != 0 ? 2 : 0;
}

INCLUDE_ASM("asm/ovl/effect_307/nonmatchings/effect_307", func_801A1710);

INCLUDE_ASM("asm/ovl/effect_307/nonmatchings/effect_307", func_801A178C);

INCLUDE_ASM("asm/ovl/effect_307/nonmatchings/effect_307", func_801A2644);

static s32 func_801A2810(D_801D6834_Node *arg0) {
    s32 done;

    D_801D8E4C = (arg0->unkC & 1) ? D_801D8E48->unk0[1] : D_801D8E48->unk0[0];
    done = (func_800B2B68(&D_801D8E38) | func_801A2644()) == 0 ? 2 : 0;
    arg0->unkC++;
    return done;
}
