/**
 * @file effect_285_3B08.c
 * @brief Thunder Summon
 */
#include "common.h"
#include "effect/effect_285_3B08.h"
#include "battle.h"
#include "battle/bc_object1.h"
#include "effect/lib/fill.h"
#include "psxsdk/inline_c.h"
#include "battle/bc_object13.h"
#include "battle/bc_object11.h"

extern s32 D_801AFFA0[];

extern BattleSpriteAnim D_801A4D24;

extern void *D_801AFF60;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s32 unk14[232];
} func_801A3038_arg0;

typedef struct {
    /** 0x000 */ func_801A3038_arg0 unk0;
    /** 0x3B4 */ SVECTOR unk3B4[101];
    /** 0x6DC */ u8 unk6DC[2][0x10000];
} D_801AFFBC_Struct;

extern D_801AFFBC_Struct D_801AFFBC;

extern D_801AFFBC_Struct *D_801AFF78;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A49E8_arg0;

extern func_801A49E8_arg0 D_801AFF48;

extern func_800B2A84_List D_801AFF38;

extern BattleEffectSlot *D_801AFF14;

extern EffectAnimSet *D_801AFF10;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
} func_801A4264_arg0;

s32 func_801A49E8(func_801A49E8_arg0 *arg0);

s32 func_801A4264(func_801A4264_arg0 *arg0);

void func_801A3B40(s32 arg0);

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 *unk4;
} D_801AFF9C_Entry;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ D_801AFF9C_Entry unk8[0];
} D_801AFF9C_Struct;

extern D_801AFF9C_Struct *D_801AFF9C;

void func_801A3C48(void);

void func_801A3B08(D_801AFF9C_Struct *arg0) {
    D_801AFF9C = arg0;
    arg0->unk0 = 0;
    D_801AFF9C->unk1 = 0;
    D_801AFF9C->unk3 = D_801AFF9C->unk4 = 0;
    D_801AFF9C->unk2 = 1;
}

void func_801A3B40(s32 arg0) {
    D_801AFF9C_Entry *entry = &D_801AFF9C->unk8[D_801AFF9C->unk4];

    if (entry->unk0 < 3) {
        func_800BB084(entry->unk4);
        D_801AFF9C->unk1 = entry->unk0;
    } else if (entry->unk0 < 5) {
        D_801AFF9C->unk2 = 0;
        func_800C49A8(entry->unk4, &D_801AFF9C->unk2);
        D_801AFF9C->unk1 = entry->unk0 - 3;
    } else {
        D_801AFF9C->unk1 = 0;
    }
    D_801AFF9C->unk4++;
    D_801AFF9C->unk0 = 0;
}

void func_801A3C10(s16 arg0, u8 *arg1, s16 arg2) {
    D_801AFF9C_Struct *queue = D_801AFF9C;
    D_801AFF9C_Entry *entry = &queue->unk8[queue->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_801A3C48(void) {
    D_801AFF9C_Entry *entry;

    if (D_801AFF9C->unk0 == 0) {
        if (D_801AFF9C->unk4 < D_801AFF9C->unk3) {
            entry = &D_801AFF9C->unk8[D_801AFF9C->unk4];
            if (D_801AFF9C->unk1 != 0) {
                D_801AFF9C->unk1--;
            } else {
                func_8009B5C4(entry->unk2, entry->unk4, 0, func_801A3B40);
                D_801AFF9C->unk0 = 1;
            }
        } else if (D_801AFF9C->unk1 != 0) {
            D_801AFF9C->unk1--;
        }
    }
}

s32 func_801A3CF4(void) {
    if (D_801AFF9C->unk3 != D_801AFF9C->unk4 || D_801AFF9C->unk0 != 0 || D_801AFF9C->unk2 == 0 || D_801AFF9C->unk1 != 0) {
        func_801A3C48();
        return 1;
    }
    D_801AFF9C->unk3 = D_801AFF9C->unk4 = 0;
    D_801AFF9C->unk2 = 1;
    return 0;
}

s32 func_801A3D7C(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801AFF9C->unk4 && D_801AFF9C->unk2 != 0 && D_801AFF9C->unk1 == 0) || arg0 + 1 < D_801AFF9C->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A3C48();
    }
    return passed;
}

s32 func_801A3E10(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801AFF9C->unk4 && D_801AFF9C->unk2 != 0 && D_801AFF9C->unk1 == 0) || arg0 + 1 < D_801AFF9C->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A3C48();
    }
    return passed;
}

void func_801A3EA4(SVECTOR *arg0, SVECTOR *arg1) {
    MATRIX m;
    s32 index = arg0->pad;
    EffectJoint *joints = D_801AFF14->unk060.mesh->skeleton->joints;

    CompMatrix(&D_801AFF14->mtx, &joints[index].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stsv(arg1);
}

INCLUDE_ASM("asm/ovl/effect_285/nonmatchings/effect_285_3B08", func_801A3F78);

void func_801A40C8(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        D_801AFFA0[i] = D_800EF2D0[i].flags;
    }
}

void func_801A4100(s32 arg0) {
    s32 i;
    s32 j;

    // The match needs both loops to count down through the arrays.
    for (i = 3; i != -1; i--) {
        D_800EF738[i].unk001_1 = arg0 & 1;
    }
    for (j = D_800EF2D0_COUNT - 1; j != -1; j--) {
        if (arg0 != 0) {
            D_800EF2D0[j].flags = (D_800EF2D0[j].flags & ~BATTLE_SLOT_FLAG_UNK04) | (D_801AFFA0[j] & BATTLE_SLOT_FLAG_UNK04);
        } else {
            D_800EF2D0[j].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

POLY_F4 *func_801A41A8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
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

s32 func_801A4264(func_801A4264_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unkC, 2048, -512);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801AFF60;
    prim->anim = &D_801A4D24;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 7 ? 2 : 0;
}

INCLUDE_ASM("asm/ovl/effect_285/nonmatchings/effect_285_3B08", func_801A4308);

INCLUDE_ASM("asm/ovl/effect_285/nonmatchings/effect_285_3B08", func_801A49E8);

func_800B2A84_List *func_801A4C60(EffectAnimSet *arg0) {
    func_801A49E8_arg0 *task;

    func_800BB084(&D_801AFFBC);
    D_801AFF78 = &D_801AFFBC;
    D_801AFF10 = arg0;
    D_801AFF14 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801AFF38, &D_801AFF48, sizeof(D_801AFF48), 1);
    task = func_800B2A84(&D_801AFF38, func_801A49E8);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    return &D_801AFF38;
}
