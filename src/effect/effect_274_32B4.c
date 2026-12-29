/**
 * @file effect_274_32B4.c
 * @brief Duel
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object1.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "effect/effect_274_32B4.h"

extern BattleSpriteAnim D_801AD714;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
} func_801A5048_arg0;

extern s32 D_801D4A8C;
extern s32 D_801D3A54;
extern BattleEffectSlot *D_801D4A94;
extern func_800B2A84_List D_801D4AA8;

static void func_801A4370(s32 arg0);

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 *unk4;
} D_801D3A84_Entry;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ D_801D3A84_Entry unk8[0];
} D_801D3A84_Struct;

typedef struct {
    /** 0x0000 */ u8 unk0[0x4220];
    /** 0x4220 */ u8 unk4220[1];
} func_801A4370_data;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ s8 unk5[0x80];
    /** 0x85 */ u8 pad85[3];
    /** 0x88 */ MATRIX unk88[2][16];
} func_801A4260_arg1;

extern D_801D3A84_Struct *D_801D3A84;

void func_801A44A4(void);
void *func_801A69E4(func_801A6EF4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

static MATRIX *func_801A32B4(BattleEffectSlot *arg0, s32 arg1) {
    EffectJoint *joints = arg0->unk060.mesh->skeleton->joints;

    return &joints[arg1].mtx;
}

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A32D4);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A33C0);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A35C4);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A3B44);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A3D5C);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A3EA4);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A41D4);

void func_801A4260(BattleEffectSlot *arg0, func_801A4260_arg1 *arg1) {
    EffectSkeleton *skeleton;
    EffectJoint *joints;
    MATRIX *buf;
    s32 i;
    s32 j;
    u8 old = arg1->unk2;

    arg1->unk0 = 1;
    buf = arg1->unk88[arg1->unk2];
    arg1->unk2 = old + 1;
    arg1->unk3 = old;
    if (arg1->unk2 >= 2) {
        arg1->unk2 = 0;
    }
    arg1->unk1++;
    if (arg1->unk1 >= 3) {
        arg1->unk1 = 2;
    }
    skeleton = arg0->unk060.mesh->skeleton;
    joints = skeleton->joints;
    for (i = 0; i < skeleton->count; i++) {
        s8 index = arg1->unk5[i];
        if (index >= 0) {
            s32 *dst;
            s32 *src;
            // The countdown is needed for the match.
            j = 8;
            src = (s32 *)&joints[i].mtx;
            dst = (s32 *)&buf[index];
            do {
                *dst = *src;
                dst++;
                src++;
            } while (--j != 0);
        }
    }
}

void func_801A4338(D_801D3A84_Struct *arg0) {
    D_801D3A84 = arg0;
    arg0->unk0 = 0;
    D_801D3A84->unk1 = 0;
    D_801D3A84->unk3 = D_801D3A84->unk4 = 0;
    D_801D3A84->unk2 = 1;
}

static void func_801A4370(s32 arg0) {
    D_801D3A84_Entry *entry = &D_801D3A84->unk8[D_801D3A84->unk4];

    if (entry->unk0 < 3) {
        func_800BB084(entry->unk4);
        D_801D3A84->unk1 = entry->unk0;
    } else if (entry->unk0 < 5) {
        D_801D3A84->unk2 = 0;
        func_800C49A8(entry->unk4, &D_801D3A84->unk2);
        D_801D3A84->unk1 = entry->unk0 - 3;
    } else if (entry->unk0 == 0x10) {
        func_800BB084(entry->unk4);
        // Only entries with unk0 == 0x10 point to two images, one after the other.
        func_800BB084(((func_801A4370_data *)entry->unk4)->unk4220);
        D_801D3A84->unk1 = 0;
    } else {
        D_801D3A84->unk1 = 0;
    }
    D_801D3A84->unk4++;
    D_801D3A84->unk0 = 0;
}

void func_801A446C(s16 arg0, u8 *arg1, s16 arg2) {
    D_801D3A84_Struct *queue = D_801D3A84;
    D_801D3A84_Entry *entry = &queue->unk8[queue->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_801A44A4(void) {
    D_801D3A84_Entry *entry;

    if (D_801D3A84->unk0 == 0) {
        if (D_801D3A84->unk4 < D_801D3A84->unk3) {
            entry = &D_801D3A84->unk8[D_801D3A84->unk4];
            if (D_801D3A84->unk1 != 0) {
                D_801D3A84->unk1--;
            } else {
                func_8009B5C4(entry->unk2, entry->unk4, 0, func_801A4370);
                D_801D3A84->unk0 = 1;
            }
        } else if (D_801D3A84->unk1 != 0) {
            D_801D3A84->unk1--;
        }
    }
}

s32 func_801A4550(void) {
    if (D_801D3A84->unk3 != D_801D3A84->unk4 || D_801D3A84->unk0 != 0 || D_801D3A84->unk2 == 0 || D_801D3A84->unk1 != 0) {
        func_801A44A4();
        return 1;
    }
    D_801D3A84->unk3 = D_801D3A84->unk4 = 0;
    D_801D3A84->unk2 = 1;
    return 0;
}

s32 func_801A45D8(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801D3A84->unk4 && D_801D3A84->unk2 != 0 && D_801D3A84->unk1 == 0) || arg0 + 1 < D_801D3A84->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A44A4();
    }
    return passed;
}

s32 func_801A466C(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801D3A84->unk4 && D_801D3A84->unk2 != 0 && D_801D3A84->unk1 == 0) || arg0 + 1 < D_801D3A84->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A44A4();
    }
    return passed;
}

void func_801A4700(s32 *arg0, s32 *arg1, s32 arg2) {
    s32 i = arg2 - 1;

    if (arg2 != 0) {
        do {
            *arg0++ = *arg1++;
            i--;
        } while (i != -1);
    }
}

static s32 func_801A472C(void) {

    D_801D4A8C = (D_801D4A8C * 128 - D_801D4A8C - D_801D4A8C - D_801D4A8C + 14) & 0x7FFF;
    return D_801D4A8C;
}

s32 func_801A4758(s32 arg0) {
    s32 old = D_801D3A54;

    D_801D3A54 = old + arg0;
    return old;
}

static void func_801A4770(s32 arg0, s32 arg1, SVECTOR *arg2, SVECTOR *arg3) {
    arg3->vx = arg2->vx - ((rsin(arg0) * arg1) >> 12);
    arg3->vz = arg2->vz - ((rcos(arg0) * arg1) >> 12);
}

void func_801A47F4(MATRIX *arg0) {
    ApplyMatrixLV(&D_800F02C8, (VECTOR *)arg0->t, (VECTOR *)arg0->t);
    arg0->t[0] += D_800F02C8.t[0];
    arg0->t[1] += D_800F02C8.t[1];
    arg0->t[2] += D_800F02C8.t[2];

    *(s32 *)&arg0->m[0][0] = *(s32 *)&D_800F02C8.m[0][0];
    *(s32 *)&arg0->m[0][2] = *(s32 *)&D_800F02C8.m[0][2];
    *(s32 *)&arg0->m[1][1] = *(s32 *)&D_800F02C8.m[1][1];
    *(s32 *)&arg0->m[2][0] = *(s32 *)&D_800F02C8.m[2][0];
    arg0->m[2][2] = D_800F02C8.m[2][2];
}

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A48AC);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A4AD0);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A4C2C);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A4D68);

s32 func_801A5048(func_801A5048_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unkC, 2048, -512);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801D3A58;
    prim->anim = &D_801AD714;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 8 ? 2 : 0;
}

void func_801A50EC(s32 arg0, s32 arg1) {
    SVECTOR pos;
    func_801A5048_arg0 *task;

    func_800B3960(D_801D4A94, arg0, 0, &pos);
    pos.pad = 0;
    task = func_800B2A84(&D_801D4AA8, func_801A5048);
    if (task != NULL) {
        task->unkC = pos;
        if (arg1 == 0) {
            task->unkC.vz -= 128;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A5184);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A5630);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A576C);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A5AFC);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A5D9C);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A5E98);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A62A0);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A65B8);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A6934);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A69E4);

void *func_801A6EF4(func_801A6EF4_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    s32 *file = arg0->unk0;

    file = (s32 *)((u8 *)file + file[0]);
    arg0->unk24 = file + 2;
    return func_801A69E4(arg0, arg1, arg2, arg3);
}

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A6F2C);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A7264);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A7AC8);

void func_801A7CA8(void) {
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK08;
        }
    }
}

void func_801A7CE4(void) {
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags &= ~BATTLE_SLOT_FLAG_UNK08;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A7D20);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A8538);

INCLUDE_ASM("asm/ovl/effect_274/nonmatchings/effect_274_32B4", func_801A86F8);
