/**
 * @file effect_212_48E4.c
 * @brief Burning Rave (Zell's Finisher)
 */
#include "common.h"
#include "effect/effect_212_48E4.h"
#include "battle.h"
#include "battle/bc_object1.h"
#include "psxsdk/inline_c.h"
#include "battle/bc_object13.h"
#include "battle/bc_object11.h"
#include "battle/bc_object9.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "psxsdk/libc.h"
#include "effect/gte_func_801A459C.h"
#include "effect/lib/fill.h"
#include "effect/lib/func_801A2ABC.h"
#include "effect/lib/interpolate.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"
#include "effect/lib/func_801A3EA4.h"
#include "effect/effect_212_0C30.h"
#include "effect/effect_212_3704.h"

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
} func_801A62C4_vec;

typedef struct {
    /** 0x0 */ func_801A62C4_vec unk0;
    /** 0x6 */ func_801A62C4_vec unk6;
} func_801A62C4_arg0;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x2];
    /** 0x10 */ s16 unk10;
    /** 0x12 */ u8 pad12[0x2];
    /** 0x14 */ u32 unk14;
} func_801A63BC_work;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ func_800BB1B4_arg1 unk30;
} func_801A4D58_work; /* 0x5C */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s8 unk18;
    /** 0x19 */ s8 unk19;
    /** 0x1A */ s8 unk1A;
    /** 0x1B */ s8 unk1B;
    /** 0x1C */ s8 unk1C;
    /** 0x1D */ s8 unk1D;
    /** 0x1E */ s8 unk1E;
    /** 0x1F */ s8 unk1F;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ u8 pad22[0x2];
} func_801A5028_arg0; /* 0x24 */

typedef struct {
    /** 0x00 */ BattleEffectPrim unk0;
    /** 0x58 */ MATRIX unk58;
    /** 0x78 */ MATRIX unk78;
} func_801A5028_work; /* 0x98 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s8 unk14;
    /** 0x15 */ s8 unk15;
    /** 0x16 */ s8 unk16;
    /** 0x17 */ s8 unk17;
} func_801A58E4_arg0; /* 0x18 */

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
    /** 0x6 */ s16 unk6;
    /** 0x8 */ s16 unk8;
    /** 0xA */ s16 unkA;
} func_801A5D84_arg1;

typedef struct {
    /** 0x00 */ BattleEffectSlot *unk0;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s16 unk14[2];
} func_801A66D4_entry; /* 0x18 */

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ u8 padE[0x10 - 0xE];
    /** 0x010 */ EffectMesh unk10;
    /** 0x020 */ u8 pad20[0x30 - 0x20];
    /** 0x030 */ SVECTOR unk30;
    /** 0x038 */ SVECTOR unk38;
    /** 0x040 */ func_801A66D4_entry unk40[10];
    /** 0x130 */ SVECTOR unk130;
    /** 0x138 */ SVECTOR unk138;
    /** 0x140 */ SVECTOR unk140;
    /** 0x148 */ SVECTOR unk148;
    /** 0x150 */ func_801A3EA4_arg1 unk150;
    /** 0x5D8 */ s32 unk5D8[0x484 / 4];
    /** 0xA5C */ s32 unkA5C[0x44 / 4];
    /** 0xAA0 */ s32 unkAA0[0x230 / 4];
} func_801A66D4_arg0; /* 0xCD0 */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_801A2ABC_arg0 unk20;
} func_801A66D4_work; /* 0x8C */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
} func_801A7AF8_arg0; /* 0x10 */

typedef struct {
    /** 0x00000 */ func_801A66D4_arg0 unk0;
    /** 0x00CD0 */ func_801A5028_arg0 unkCD0[64];
    /** 0x015D0 */ func_801A58E4_arg0 unk15D0[64];
    /** 0x01BD0 */ u32 unk1BD0[0x48 / 4]; // a D_801D376C_Struct with eight entries
    /** 0x01C18 */ u8 unk1C18[0x8800];
    /** 0x0A418 */ SVECTOR unkA418[217];
    /** 0x0AAE0 */ u8 unkAAE0[0x10000];
    /** 0x1AAE0 */ u8 unk1AAE0[0x10000];
    /** 0x2AAE0 */ u8 unk2AAE0[1];
} D_801D3748_Struct;

// How func_801A5E7C sees an entry of D_800EF738 (BattleTint).
typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ int unk1_0 : 1; // int keeps the test the same as the original's, as in effect_146
    /** 0x02 */ u8 pad2[0x2];
    /** 0x04 */ EffectMesh unk4;
    /** 0x14 */ struct EffectAttachment unk14;
    /** 0x28 */ u8 pad28[0x4];
} func_801A5E7C_entry;

extern EffectAnimSet *D_801D36D0;
extern func_800B2A84_List D_801D36D8;
extern func_800B2A84_List D_801D36E8;
extern func_800B2A84_List D_801D36F8;
extern func_800B2A84_List D_801D3708;
extern func_801A7AF8_arg0 D_801D3718;
extern void *D_801D372C;
extern SVECTOR D_801D3730;
extern SVECTOR D_801D3738;
extern SVECTOR D_801D3740;
extern D_801D3748_Struct *D_801D3748;
extern u8 D_801D378C[];
extern u8 D_801D3680[][32];
extern SVECTOR D_801D36C0;
extern SVECTOR D_801D36C8;
extern u8 D_801A81B8[];
extern u8 D_801A81BC[];
extern u8 D_801A81C0[];
extern u8 D_801A81C8[];
extern u8 D_801A81D4[];
extern u8 D_801A81E0[];
extern u8 D_801A82B4[];
extern func_800B3B54_arg2 D_801A84F8;
// The frame counts of two BattleSpriteAnims, which the code reads through their own addresses.
extern u16 D_801A9850[];
extern u16 D_801A99BC[];
extern s32 D_801A9B60[];
extern s32 D_801AB424[];
extern s32 D_801AB5F4[];
extern s32 D_801AB85C[];
extern s32 D_801ABB14[];
extern EffectPoseModel D_801ABF4C;
extern EffectPoseModel D_801AF3AC;
extern EffectPoseModel D_801AF82C;
extern s32 D_801B2E90[];
extern s32 D_801B2E98[];

s32 func_801A66D4(func_801A66D4_arg0 *arg0);
s32 func_801A7AF8(func_801A7AF8_arg0 *arg0);

extern s32 D_801D3770[];

extern BattleEffectSlot *D_801D36D4;

void func_801A491C(s32 arg0);

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 *unk4;
} D_801D376C_Entry;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ D_801D376C_Entry unk8[0];
} D_801D376C_Struct;

extern D_801D376C_Struct *D_801D376C;

void func_801A4A24(void);

void func_801A48E4(D_801D376C_Struct *arg0) {
    D_801D376C = arg0;
    arg0->unk0 = 0;
    D_801D376C->unk1 = 0;
    D_801D376C->unk3 = D_801D376C->unk4 = 0;
    D_801D376C->unk2 = 1;
}

void func_801A491C(s32 arg0) {
    D_801D376C_Entry *entry = &D_801D376C->unk8[D_801D376C->unk4];

    if (entry->unk0 < 3) {
        func_800BB084(entry->unk4);
        D_801D376C->unk1 = entry->unk0;
    } else if (entry->unk0 < 5) {
        D_801D376C->unk2 = 0;
        func_800C49A8(entry->unk4, &D_801D376C->unk2);
        D_801D376C->unk1 = entry->unk0 - 3;
    } else {
        D_801D376C->unk1 = 0;
    }
    D_801D376C->unk4++;
    D_801D376C->unk0 = 0;
}

void func_801A49EC(s16 arg0, u8 *arg1, s16 arg2) {
    D_801D376C_Struct *queue = D_801D376C;
    D_801D376C_Entry *entry = &queue->unk8[queue->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_801A4A24(void) {
    D_801D376C_Entry *entry;

    if (D_801D376C->unk0 == 0) {
        if (D_801D376C->unk4 < D_801D376C->unk3) {
            entry = &D_801D376C->unk8[D_801D376C->unk4];
            if (D_801D376C->unk1 != 0) {
                D_801D376C->unk1--;
            } else {
                func_8009B5C4(entry->unk2, entry->unk4, 0, func_801A491C);
                D_801D376C->unk0 = 1;
            }
        } else if (D_801D376C->unk1 != 0) {
            D_801D376C->unk1--;
        }
    }
}

s32 func_801A4AD0(void) {
    if (D_801D376C->unk3 != D_801D376C->unk4 || D_801D376C->unk0 != 0 || D_801D376C->unk2 == 0 || D_801D376C->unk1 != 0) {
        func_801A4A24();
        return 1;
    }
    D_801D376C->unk3 = D_801D376C->unk4 = 0;
    D_801D376C->unk2 = 1;
    return 0;
}

s32 func_801A4B58(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801D376C->unk4 && D_801D376C->unk2 != 0 && D_801D376C->unk1 == 0) || arg0 + 1 < D_801D376C->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A4A24();
    }
    return passed;
}

s32 func_801A4BEC(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801D376C->unk4 && D_801D376C->unk2 != 0 && D_801D376C->unk1 == 0) || arg0 + 1 < D_801D376C->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A4A24();
    }
    return passed;
}

void func_801A4C80(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        D_801D3770[i] = D_800EF2D0[i].flags;
    }
}

void func_801A4CB8(void) {
    s32 i;

    for (i = 3; i < 7; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A4CF8(void) {
    s32 i;

    for (i = 3; i < 7; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags = (D_800EF2D0[i].flags & ~BATTLE_SLOT_FLAG_UNK04) | (D_801D3770[i] & BATTLE_SLOT_FLAG_UNK04);
        }
    }
}

#ifdef NON_MATCHING
void func_801A4D58(BattleEffectSlot *arg0, SVECTOR *arg1, SVECTOR *arg2) {
    func_801A4D58_work *work = func_800B3698(sizeof(func_801A4D58_work));
    struct EffectAttachment *attach = &arg0->unk060;
    struct EffectAttachment *other;

    D_800FA5F0 = func_800BC060(arg0, D_800FA5E8->ot - 64, 4, D_800FA5F0);
    RotMatrixYXZ(arg1, &work->unk0);
    work->unk0.t[0] = arg2->vx;
    work->unk0.t[1] = arg2->vy;
    work->unk0.t[2] = arg2->vz;
    CompMatrix(&arg0->mtx, &work->unk0, &work->unk0);
    CompMatrix(&D_800F02C8, &work->unk0, &work->unk0);
    ApplyMatrix(&work->unk0, arg2, &work->unk20);
    work->unk0.t[0] -= work->unk20.vx;
    work->unk0.t[1] -= work->unk20.vy;
    work->unk0.t[2] -= work->unk20.vz;
    func_800BD1B4(attach, &work->unk0);
    work->unk30.unk18 = 320;
    work->unk30.unk14 = 0;
    work->unk30.unk16 = 0;
    work->unk30.unk1A = 216;
    // D_800F085C is a byte cursor reused here as this pointer type.
    work->unk30.unk04 = (func_800BB368_out *)D_800F085C;
    work->unk30.unk1C.word = arg0->unk028.word;
    *(s32 *)&work->unk30.unk28 = 0;
    work->unk30.unk20 = arg0->unk07C;
    work->unk30.unk10 = D_800FA4FC;
    D_800FA5F0 = func_800BB1B4(attach->mesh, &work->unk30, D_800FA5E8->ot, 4, D_800FA5F0);
    func_800BC420(attach);
    other = arg0->unk078;
    if (other != NULL) {
        work->unk30.unk20 = -1;
        func_800BD1B4(other, &work->unk0);
        D_800FA5F0 = func_800BB1B4(other->mesh, &work->unk30, D_800FA5E8->ot, 4, D_800FA5F0);
        func_800BC420(other);
    }
    func_800B36B8(sizeof(func_801A4D58_work));
}
#else
INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A4D58);
#endif

void func_801A4F44(void) {
    func_801A4D58(D_801D36D4, &D_801D3740, &D_801D3740);
    D_801D36D4->flags |= BATTLE_SLOT_FLAG_UNK04;
}

void func_801A4F94(s32 arg0, s32 arg1, MATRIX *arg2) {
    s32 *words = (s32 *)arg2;
    s32 sine;
    s32 cosine;
    s32 i = 5;

    do {
        *words = 0;
        i--;
        words++;
    } while (i != 0);
    sine = (rsin(arg0) * arg1) >> 12;
    cosine = (rcos(arg0) * arg1) >> 12;
    arg2->m[1][1] = arg1;
    arg2->m[2][0] = sine;
    arg2->m[0][2] = -sine;
    arg2->m[0][0] = cosine;
    arg2->m[2][2] = cosine;
}

s32 func_801A5028(func_801A5028_arg0 *arg0) {
    func_801A5028_work *work;

    work = func_800B3698(sizeof(func_801A5028_work));
    func_801A4F94(arg0->unk1D << 4, arg0->unk20, &work->unk78);
    effectMatrixSetRotX(arg0->unk1C << 4, &work->unk58);
    MulMatrix(&work->unk58, &work->unk78);
    work->unk58.t[0] = arg0->unkC.vx;
    work->unk58.t[1] = arg0->unkC.vy;
    work->unk58.t[2] = arg0->unkC.vz;
    CompMatrix(&D_800F02C8, &work->unk58, &work->unk58);
    SetRotMatrix(&work->unk58);
    SetTransMatrix(&work->unk58);
    work->unk0.dispatch = D_801AB424;
    work->unk0.flags = 0;
    D_801D3728 = (void *)func_800CBC68(&work->unk0, D_800FA5E8->ot, 2, (s32)D_801D3728);
    func_800B36B8(sizeof(func_801A5028_work));
    if (--arg0->unk1B == 0) {
        return 2;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1D += arg0->unk1F;
    arg0->unkC.vx += arg0->unkC.pad;
    arg0->unkC.vy += arg0->unk14;
    arg0->unkC.vz += arg0->unk16;
    if (arg0->unkC.vy >= 0) {
        arg0->unk14 = -arg0->unk14 >> 1;
    }
    arg0->unkC.pad += arg0->unk18;
    arg0->unk14 += arg0->unk19;
    arg0->unk16 += arg0->unk1A;
    return 0;
}

s32 func_801A51F8(func_801A5028_arg0 *arg0) {
    func_801A5028_work *work;

    work = func_800B3698(sizeof(func_801A5028_work));
    func_801A4F94(arg0->unk1D << 4, arg0->unk20, &work->unk78);
    effectMatrixSetRotX(arg0->unk1C << 4, &work->unk58);
    MulMatrix(&work->unk58, &work->unk78);
    work->unk58.t[0] = arg0->unkC.vx;
    work->unk58.t[1] = arg0->unkC.vy;
    work->unk58.t[2] = arg0->unkC.vz;
    CompMatrix(&D_800F02C8, &work->unk58, &work->unk58);
    SetRotMatrix(&work->unk58);
    SetTransMatrix(&work->unk58);
    work->unk0.dispatch = D_801AB424;
    work->unk0.flags = 0;
    D_801D3728 = (void *)func_800CBC68(&work->unk0, D_800FA5E8->ot, 2, (s32)D_801D3728);
    func_800B36B8(sizeof(func_801A5028_work));
    if (--arg0->unk1B == 0) {
        return 2;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1D += arg0->unk1F;
    arg0->unkC.vx += arg0->unkC.pad;
    arg0->unkC.vy += arg0->unk14;
    arg0->unkC.vz += arg0->unk16;
    arg0->unkC.pad += arg0->unk18;
    arg0->unk14 += arg0->unk19;
    arg0->unk16 += arg0->unk1A;
    return 0;
}

s32 func_801A53B0(func_801A5028_arg0 *arg0, s32 *arg1) {
    func_801A5028_work *work;

    work = func_800B3698(sizeof(func_801A5028_work));
    func_801A4F94(arg0->unk1D << 4, arg0->unk20, &work->unk78);
    effectMatrixSetRotX(arg0->unk1C << 4, &work->unk58);
    MulMatrix(&work->unk58, &work->unk78);
    work->unk58.t[0] = arg0->unkC.vx;
    work->unk58.t[1] = arg0->unkC.vy;
    work->unk58.t[2] = arg0->unkC.vz;
    CompMatrix(&D_800F02C8, &work->unk58, &work->unk58);
    SetRotMatrix(&work->unk58);
    SetTransMatrix(&work->unk58);
    work->unk0.dispatch = arg1;
    work->unk0.flags = 0;
    D_801D3728 = (void *)func_800CBC68(&work->unk0, D_800FA5E8->ot, 2, (s32)D_801D3728);
    func_800B36B8(sizeof(func_801A5028_work));
    if (--arg0->unk1B == 0) {
        return 2;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1D += arg0->unk1F;
    arg0->unkC.vx += arg0->unkC.pad;
    arg0->unkC.vy += arg0->unk14;
    arg0->unkC.vz += arg0->unk16;
    arg0->unkC.pad += arg0->unk18;
    arg0->unk14 += arg0->unk19;
    arg0->unk16 += arg0->unk1A;
    return 0;
}

s32 func_801A556C(func_801A5028_arg0 *arg0) {
    return func_801A53B0(arg0, D_801AB5F4);
}

s32 func_801A5590(func_801A5028_arg0 *arg0) {
    return func_801A53B0(arg0, D_801AB85C);
}

s32 func_801A55B4(func_801A5028_arg0 *arg0) {
    return func_801A53B0(arg0, D_801ABB14);
}

void func_801A55D8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 (*arg10)(func_801A5028_arg0 *)) {
    func_801A5028_arg0 *task;
    s32 radius;
    s32 angle;
    s32 x;
    s32 z;

    do {
        task = func_800B2A84(&D_801D36E8, arg10);
        if (task == NULL) {
            return;
        }
        // The original clears all four bytes at once.
        *(s32 *)&task->unk18 = 0;
        task->unk19 = -20;
        task->unk20 = ((rand() * arg8) >> 15) + arg9;
        radius = ((rand() * arg6) >> 15) + arg7;
        angle = rand();
        x = (rsin(angle) * radius) >> 12;
        z = (rcos(angle) * radius) >> 12;
        task->unkC.vx = arg1 + x;
        task->unkC.vy = arg2;
        task->unkC.vz = arg3 + z;
        task->unk1B = ((rand() * arg4) >> 15) + arg5;
        task->unkC.pad = task->unk14 = task->unk16 = 0;
        task->unk1C = rand();
        task->unk1D = rand();
        task->unk1E = rand();
        task->unk1F = rand();
    } while (--arg0 != -1);
}

void func_801A576C(s32 *arg0, EffectPartPose *arg1, func_801A2ABC_arg0 *arg2) {
    func_801A5028_arg0 *task;
    SVECTOR *verts;
    u8 *points;

    if (arg0[1] < 32) {
        task = func_800B2A84(&D_801D36E8, func_801A51F8);
        if (task != NULL) {
            verts = (SVECTOR *)arg2->unk4;
            points = D_801D3680[arg1->mesh];
            LoadAverageShort12(&verts[points[arg1->frameA]], &verts[points[arg1->frameB]], ONE - arg1->weight, arg1->weight, &task->unkC);
            task->unkC.vx = D_801D3748->unk0.unk148.vx - task->unkC.vx;
            task->unkC.vy = 0;
            task->unkC.vz = D_801D3748->unk0.unk148.vz - task->unkC.vz;
            // The original clears all four bytes at once.
            *(s32 *)&task->unk18 = 0;
            task->unk19 = 30;
            task->unk14 = 0;
            task->unk16 = 0;
            if (arg1->mesh == 0) {
                task->unkC.pad = -90 - (rand() & 0x3F);
            } else {
                task->unkC.pad = (rand() & 0x3F) + 90;
            }
            task->unk1B = 10;
            task->unk20 = ((rand() << 12) >> 15) + 0x800;
            task->unk1C = rand();
            task->unk1D = rand();
            task->unk1E = rand();
            task->unk1F = rand();
        }
    }
}

s32 func_801A58E4(func_801A58E4_arg0 *arg0) {
    BattleSpritePrim *prim;
    u16 frame = D_801A99BC[0];

    func_800C96E4(&arg0->unkC, arg0->unkC.pad, -137);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = (BattleSpriteAnim *)(D_801A99BC - 4);
    prim->frame = frame - arg0->unk17;
    prim->flags = 0;
    D_801D3728 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D3728);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (--arg0->unk17 == 0) {
        return 2;
    }
    arg0->unkC.vx += arg0->unk14 << 2;
    arg0->unkC.vy += arg0->unk15 << 2;
    arg0->unkC.vz += arg0->unk16 << 2;
    return 0;
}

s32 func_801A59F4(func_801A58E4_arg0 *arg0) {
    BattleSpritePrim *prim;
    u16 frame = D_801A99BC[0];

    func_800C96E4(&arg0->unkC, arg0->unkC.pad, -(arg0->unkC.pad >> 2));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = (BattleSpriteAnim *)(D_801A99BC - 4);
    prim->frame = frame - arg0->unk17;
    prim->flags = 0;
    D_801D3728 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D3728);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (--arg0->unk17 == 0) {
        return 2;
    }
    arg0->unkC.vx += arg0->unk14 << 2;
    arg0->unkC.vy += arg0->unk15 << 2;
    arg0->unkC.vz += arg0->unk16 << 2;
    return 0;
}

s32 func_801A5B10(func_801A58E4_arg0 *arg0) {
    BattleSpritePrim *prim;
    u16 frame = D_801A9850[0];

    func_800C96E4(&arg0->unkC, arg0->unkC.pad, -(arg0->unkC.pad >> 2));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = (BattleSpriteAnim *)(D_801A9850 - 4);
    prim->frame = frame - arg0->unk17;
    prim->flags = 0;
    D_801D3728 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D3728);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (--arg0->unk17 == 0) {
        return 2;
    }
    arg0->unkC.vx += arg0->unk14 << 2;
    arg0->unkC.vy += arg0->unk15 << 2;
    arg0->unkC.vz += arg0->unk16 << 2;
    return 0;
}

void func_801A5C2C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 (*arg12)(func_801A58E4_arg0 *)) {
    func_801A58E4_arg0 *task;

    do {
        task = func_800B2A84(&D_801D36D8, arg12);
        if (task == NULL) {
            return;
        }
        task->unkC.vx = arg2 + ((rand() * arg5) >> 15) + arg6;
        task->unkC.vy = arg3 + ((rand() * arg5) >> 15) + arg6;
        task->unkC.vz = arg4 + ((rand() * arg5) >> 15) + arg6;
        task->unkC.pad = ((rand() * arg10) >> 15) + arg11;
        task->unk14 = arg7;
        task->unk15 = arg8;
        task->unk16 = arg9;
        task->unk17 = arg1;
    } while (--arg0 != -1);
}

void func_801A5D84(s32 *arg0, func_801A5D84_arg1 *arg1) {
    SVECTOR *vertex;
    s32 count;
    s16 x;
    s16 y;
    s16 z;
    s32 total;

    arg0++;
    total = *arg0;
    vertex = (SVECTOR *)(arg0 + 2);
    count = total - 1; // the match needs the count to go down
    arg1->unk0 = arg1->unk6 = vertex->vx;
    arg1->unk2 = arg1->unk8 = vertex->vy;
    arg1->unk4 = arg1->unkA = vertex->vz;
    do {
        vertex++;
        x = vertex->vx;
        if (arg1->unk0 > x) {
            arg1->unk0 = x;
        } else if (arg1->unk6 < x) {
            arg1->unk6 = x;
        }
        y = vertex->vy;
        if (arg1->unk2 > y) {
            arg1->unk2 = y;
        } else if (arg1->unk8 < y) {
            arg1->unk8 = y;
        }
        z = vertex->vz;
        if (arg1->unk4 > z) {
            arg1->unk4 = z;
        } else if (arg1->unkA < z) {
            arg1->unkA = z;
        }
        count--;
    } while (count != 0);
}

#ifdef NON_MATCHING
void func_801A5E7C(SVECTOR *arg0, func_801A5D84_arg1 *arg1) {
    u16 offset[2];
    MATRIX mtx;
    MATRIX turn;
    VECTOR scale;
    RECT rect;
    s32 offsetX;
    s32 offsetY;
    void *prim;
    POLY_F4 *poly;
    func_800BB1B4_arg1 *work;
    func_801A5E7C_entry *entry;
    s32 left = -arg1->unk0;
    s32 right = arg1->unk6;
    s32 top = -arg1->unk4;
    s32 bottom = arg1->unkA;
    s32 width;
    s32 height;
    s32 columns;
    s32 rows;
    s32 x;
    s32 z;

    func_800C6DB4(0, 0);
    width = left + right;
    height = top + bottom;
    rect.x = 0x2C0;
    rect.y = 0x100;
    rect.w = 0x80;
    rect.h = 0x100;
    columns = width / rect.w;
    rows = height / rect.h;
    if (columns % rect.w != 0) {
        columns++;
    }
    if (rows % rect.h != 0) {
        rows++;
    }
    x = (left - right) / 2 / columns;
    z = (top - bottom) / 2 / rows;
    turn.t[0] = -(arg0->vx / columns);
    turn.t[1] = 0;
    turn.t[2] = arg0->vz / rows;
    effectMatrixSetRotY(0x800, &turn);
    ApplyMatrixLV(&turn, (VECTOR *)turn.t, (VECTOR *)turn.t);
    effectMatrixSetRotX(-0x400, &mtx);
    MulMatrix(&mtx, &turn);
    mtx.t[0] = turn.t[0] + x;
    mtx.t[1] = turn.t[2] - z;
    mtx.t[2] = D_800FA500;
    scale.vx = 0x1000000 / ((width << 12) / rect.w);
    scale.vy = 0;
    scale.vz = 0x1000000 / ((height << 12) / rect.h);
    ScaleMatrix(&mtx, &scale);
    prim = D_801D3728;
    D_801D3728 = (DR_ENV *)prim + 1;
    SetDrawEnv(prim, &D_800FA508[D_800E3F78 ^ 1]);
    AddPrim(D_800FA5E8->ot, prim);
    ReadGeomOffset(&offsetX, &offsetY);
    SetGeomOffset(rect.w / 2, rect.h / 2);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    entry = (func_801A5E7C_entry *)D_800EF738;
    if (entry[1].unk1_0) {
        work = func_800B3698(sizeof(func_800BB1B4_arg1));
        work->unk18 = 320;
        work->unk14 = 0;
        work->unk16 = 0;
        work->unk1A = 216;
        work->unk24 = D_800EF738[1].level;
        // The colour is copied as one word; storing it through unk1C.word moves the instructions further from the original.
        *(s32 *)&work->unk1C = *(s32 *)&D_800EF738[1].r;
        work->unk20 = -1;
        work->unk04 = (func_800BB368_out *)D_800F085C;
        *(s32 *)&work->unk28 = 0; // the original clears all four bytes at once
        work->unk10 = (s32)D_801D372C;
        func_800BC420(&entry[1].unk14);
        func_800BD1B4(&entry[1].unk14, &mtx);
        D_801D3728 = (void *)func_800BB1B4(&entry[1].unk4, work, D_800FA5E8->ot, 16, (s32)D_801D3728);
        func_800B36B8(sizeof(func_800BB1B4_arg1));
    }
    poly = D_801D3728;
    D_801D3728 = poly + 1;
    setRGB0(poly, 0, 0, 0);
    setPolyF4(poly);
    setXY4(poly, 0, 0, 0x80, 0, 0, 0x100, 0x80, 0x100);
    AddPrim(D_800FA5E8->ot, poly);
    SetGeomOffset(offsetX, offsetY);
    prim = D_801D3728;
    D_801D3728 = (DR_AREA *)prim + 1;
    SetDrawArea(prim, &rect);
    AddPrim(D_800FA5E8->ot, prim);
    prim = D_801D3728;
    offset[0] = rect.x;
    offset[1] = rect.y;
    D_801D3728 = (DR_OFFSET *)prim + 1;
    SetDrawOffset(prim, offset);
    AddPrim(D_800FA5E8->ot, prim);
}
#else
INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A5E7C);
#endif

void func_801A62C4(func_801A62C4_arg0 *arg0, func_801A62C4_arg0 *arg1, s32 arg2) {
    gte_lddp(0x1000 - arg2);
    gte_ldsv(&arg0->unk0);
    gte_gpf1();
    gte_lddp(arg2);
    gte_ldsv(&arg1->unk0);
    gte_gpl1();
    gte_stsv(&D_800E3D78);
    gte_lddp(0x1000 - arg2);
    gte_ldsv(&arg0->unk6);
    gte_gpf1();
    gte_lddp(arg2);
    gte_ldsv(&arg1->unk6);
    gte_gpl1();
    gte_stsv(&D_800E3D70);
}

#ifdef NON_MATCHING
void func_801A63BC(BattleEffectSlot *arg0, s16 *arg1) {
    func_801A63BC_work *work;
    EffectJoint *joints;
    EffectMesh *mesh;
    u32 *part;
    s16 *stream;
    SVECTOR out;
    s32 parts;
    s32 groups;
    s32 count;
    s32 i;
    s32 j;

    func_800BD1B4(&arg0->unk060, &arg0->mtx);
    work = func_800B3698(sizeof(func_801A63BC_work));
    work->unk4 = -0x10000;
    work->unk0 = 0x10000;
    work->unk14 = arg0->unk07C;
    joints = arg0->unk060.mesh->skeleton->joints;
    work->unk8 = 0;
    work->unkC = ONE;
    mesh = arg0->unk060.mesh;
    part = mesh->parts;
    parts = *part++;
    for (i = 0; i < parts; i++) {
        stream = (s16 *)((u8 *)mesh->parts + *part++);
        if (work->unk14 & (1 << i)) {
            groups = *stream++;
            for (j = 0; j < groups; j++) {
                MATRIX *mtx = &joints[*stream++].mtx;

                gte_SetRotMatrix(mtx);
                gte_SetTransMatrix(mtx);
                count = *stream++;
                while (--count != -1) {
                    gte_func_801A459C(stream);
                    gte_rtps();
                    stream += 3;
                    // The original stores only the second half, for which the SDK has no macro.
                    gte_stsv(&out);
                    work->unk10 = out.vy;
                    if (work->unk10 < work->unk0) {
                        work->unk0 = work->unk10;
                    }
                    if (work->unk10 > work->unk4) {
                        work->unk4 = work->unk10;
                    }
                }
            }
        }
    }
    arg1[0] = work->unk4;
    arg1[1] = work->unk0;
    func_800B36B8(sizeof(func_801A63BC_work));
    func_800BC420(&arg0->unk060);
}
#else
INCLUDE_ASM("asm/ovl/effect_212/nonmatchings/effect_212_48E4", func_801A63BC);
#endif

void func_801A65E0(SVECTOR *arg0, SVECTOR *arg1) {
    MATRIX m;
    EffectJoint *joints = D_801D36D4->unk060.mesh->skeleton->joints;

    func_800BC420(&D_801D36D4->unk060);
    CompMatrix(&D_801D36D4->mtx, &joints[arg0->pad].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stsv(arg1);
}

s32 func_801A66D4(func_801A66D4_arg0 *arg0) {
    func_801A39BC_arg2 req;
    SVECTOR posA;
    SVECTOR posB;
    SVECTOR posC;
    SVECTOR posD;
    SVECTOR offset;
    func_801A5D84_arg1 boundsA;
    func_801A5D84_arg1 boundsB;
    func_801A62C4_arg0 cameraA;
    func_801A62C4_arg0 cameraB;
    func_801A62C4_arg0 cameraC;
    func_801A62C4_arg0 cameraD;
    func_801A62C4_arg0 cameraE;
    func_801A62C4_arg0 cameraF;
    func_801A62C4_arg0 cameraG;
    func_801A62C4_arg0 cameraH;
    s32 level;
    u32 time;

    arg0->unkC++;
    if (arg0->unkC == 182) {
        return 2;
    }
    if (arg0->unkC == 174) {
        s32 i;

        func_800C00D8(D_801D36D0->anims->parts, D_801D36D0->anims->unk010);
        for (i = 0; i < D_801D36D0->anims->unk010; i++) {
            func_801A66D4_entry *entry = &arg0->unk40[i];
            BattleEffectSlot *slot = entry->unk0;

            slot->pos = entry->unk4;
            slot->flags &= ~(BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08);
        }
        func_801A4CF8();
        D_801D36D4->pos = arg0->unk30;
        *(SVECTOR *)&D_801D36D4->unkC = arg0->unk38;
        func_801A49EC(0x168, D_801D3748->unk1C18, 1);
        func_801A49EC(0x169, D_801D3748->unk1C18, 0);
        func_800C6DB4(0, 0);
        return 0;
    }
    if (arg0->unkC > 174) {
        return 0;
    }
    if (arg0->unkC < 12) {
        level = arg0->unkC * 2300 / 12;
    } else if (arg0->unkC >= 170) {
        level = (182 - arg0->unkC) * 2300 / 12;
    } else {
        level = 2300;
    }
    func_800C6DB4(level, 0);
    time = arg0->unkC - 2;
    if (time < 56) {
        if (time == 0) {
            effectPoseInit(&D_801AF82C, arg0->unk5D8, 0x190);
            func_800C6DEC(D_801D36D4, &arg0->unk138);
        }
        effectMatrixSetRotY(0, &req.unk0);
        req.unk0.t[0] = arg0->unk138.vx;
        req.unk0.t[1] = 0;
        req.unk0.t[2] = arg0->unk138.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk2C = -128;
        req.unk20 = D_801A81B8;
        req.unk30 = time * 32;
        req.unk28 = NULL;
        req.unk24 = NULL;
        req.unk34 = D_801D3748->unkA418;
        effectPoseWalk(arg0->unk5D8, func_801A39BC, (EffectDrawRequest *)&req);
        if (time < 40) {
            func_801A55D8(1, arg0->unk138.vx, 0, arg0->unk138.vz, 5, 15, 500, 500, 1000, 1000, func_801A5028);
        }
    }
    time = arg0->unkC - 17;
    if (time < 28) {
        if (time & 1) {
            func_800B3960(D_801D36D4, 13, 0, &posA);
            func_800B3960(D_801D36D4, 8, 0, &posB);
            func_801A65E0(&D_801D36C0, &posC);
        } else {
            func_800B3960(D_801D36D4, 14, 0, &posA);
            func_800B3960(D_801D36D4, 10, 0, &posB);
            func_801A65E0(&D_801D36C8, &posC);
        }
        posA.vx += posA.vx - posB.vx;
        posA.vz += posA.vz - posB.vz;
        posC.vy -= 100;
        func_801A5C2C(1, 16, posC.vx, posC.vy, posC.vz, 100, -50, 0, -(rand() & 3) - 4, 0, 255, 800, func_801A58E4);
    }
    time = arg0->unkC - 81;
    if (time < 24) {
        if (time == 0) {
            effectPoseInit(&D_801AF3AC, arg0->unkA5C, 0x44);
        }
        func_800B3960(D_801D36D4, 22, 0, &posD);
        effectMatrixSetRotY(0, &req.unk0);
        req.unk0.t[0] = posD.vx;
        req.unk0.t[1] = posD.vy;
        req.unk0.t[2] = posD.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk2C = -128;
        req.unk20 = D_801A81BC;
        req.unk28 = NULL;
        req.unk24 = NULL;
        req.unk34 = D_801D3748->unkA418;
        effectPoseWalk(arg0->unkA5C, func_801A39BC, (EffectDrawRequest *)&req);
    }
    time = arg0->unkC - 81;
    if (time < 12) {
        s32 swell = (time << 12) / 12;

        func_801A66D4_work *work = func_800B3698(sizeof(func_801A66D4_work));

        effectMatrixSetRotZ((s16)(time << 8), &work->unk0);
        work->unk0.m[2][2] = (0x1800 - rcos(swell >> 2)) * 2;
        work->unk0.t[0] = 0;
        work->unk0.t[1] = 0;
        work->unk0.t[2] = -0x1000;
        CompMatrix(&D_801D36D4->unk060.mesh->skeleton->joints[18].mtx, &work->unk0, &work->unk0);
        CompMatrix(&D_801D36D4->mtx, &work->unk0, &work->unk0);
        CompMatrix(&D_800F02C8, &work->unk0, &work->unk0);
        SetRotMatrix(&work->unk0);
        SetTransMatrix(&work->unk0);
        work->unk20.unk0 = D_801A9B60;
        if (time < 4) {
            work->unk20.unkC = ONE - (time << 10);
            *(u32 *)&work->unk20.unk8 = 0;
            work->unk20.unk1C = 0xF0;
        } else if (time >= 5) {
            work->unk20.unkC = time << 9;
            *(u32 *)&work->unk20.unk8 = 0;
            work->unk20.unk1C = 0xF0;
        } else {
            work->unk20.unk1C = 0x30;
        }
        work->unk20.unk18 = -128;
        work->unk20.unk20 = 0;
        work->unk20.unk22 = (time * 32) & 0x7F;
        work->unk20.unk24.x = work->unk20.unk24.y = 0;
        work->unk20.unk24.w = work->unk20.unk24.h = 256;
        work->unk20.unk2C.x = 0;
        work->unk20.unk2C.y = 128;
        work->unk20.unk2C.h = 128;
        work->unk20.unk2C.w = 256;
        D_801D3728 = func_801A4FD4(&work->unk20, D_800FA5E8->ot, 2, D_801D3728);
        func_800B36B8(sizeof(func_801A66D4_work));
    }
    time = arg0->unkC - 84;
    if (time < 26) {
        if (time == 0) {
            effectPoseInit(&D_801ABF4C, arg0->unkAA0, 0x230);
        }
        effectMatrixSetRotY(0, &req.unk0);
        req.unk0.t[0] = D_801D36D4->pos.vx - 195;
        req.unk0.t[1] = 0;
        req.unk0.t[2] = D_801D36D4->pos.vz - 1167;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk2C = -256;
        req.unk20 = D_801A81C0;
        req.unk28 = NULL;
        req.unk24 = NULL;
        req.unk34 = D_801D3748->unkA418;
        effectPoseWalk(arg0->unkAA0, func_801A39BC, (EffectDrawRequest *)&req);
    }
    time = arg0->unkC - 94;
    if (time < 70) {
        if (time == 0) {
            effectPoseInit((EffectPoseModel *)D_801B2E90, arg0->unk5D8, 0x484);
        }
        effectMatrixSetRotY(0x800, &req.unk0);
        if (time < 15) {
            func_801A4F44();
            req.unk0.t[0] = arg0->unk140.vx;
            req.unk0.t[1] = 0;
            req.unk0.t[2] = arg0->unk140.vz;
            req.unk28 = D_801A81C8;
        } else {
            if (time == 15) {
                s32 first = D_801B2E98[0];
                s32 *model = D_801B2E98 - 2;

                func_801A5D84((s32 *)((u8 *)model + first), &boundsA);
                func_801A5D84((s32 *)((u8 *)model + model[3]), &boundsB);
                boundsA.unk6 = boundsB.unk6;
                func_801A5E7C(&arg0->unk148, &boundsA);
                D_801D36D4->flags |= BATTLE_SLOT_FLAG_UNK04;
                effectPoseInit((EffectPoseModel *)model, arg0->unk5D8, 0x484);
            }
            req.unk0.t[0] = arg0->unk148.vx;
            req.unk0.t[1] = 0;
            req.unk0.t[2] = arg0->unk148.vz;
            req.unk28 = D_801A81D4;
        }
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk2E = 384;
        req.unk20 = D_801A81C8;
        req.unk24 = D_801A81D4;
        req.unk2C = 0;
        req.unk34 = D_801D3748->unkA418;
        effectPoseWalk(arg0->unk5D8, func_801A39BC, (EffectDrawRequest *)&req);
    } else if (time == 70) {
        s32 i;

        for (i = 0; i < D_801D36D0->anims->unk010; i++) {
            func_801A66D4_entry *entry = &arg0->unk40[i];

            entry->unk0->flags &= ~BATTLE_SLOT_FLAG_UNK04;
        }
        func_801A4CF8();
    }
    time = arg0->unkC - 109;
    if (time < 25) {
        s32 i;

        for (i = 0; i < D_801D36D0->anims->unk010; i++) {
            func_801A66D4_entry *entry = &arg0->unk40[i];

            func_801A4D58(entry->unk0, &D_801D3740, &D_801D3740);
            entry->unk0->flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
    time = arg0->unkC - 134;
    if (time < 41) {
        s32 angle = (time << 12) / 40;
        s32 height;
        s32 i;

        offset.vx = offset.vz = 0;
        if (angle < 0x800) {
            height = -rsin(angle >> 1);
        } else {
            height = ONE - rsin(angle >> 1);
            height = (height * height) >> 12;
            height = (height * height) >> 12;
            height -= ONE;
        }
        if (time == 0) {
            for (i = 0; i < D_801D36D0->anims->unk010; i++) {
                func_801A66D4_entry *entry = &arg0->unk40[i];
                BattleEffectSlot *slot = entry->unk0;

                func_801A63BC(slot, entry->unk14);
                slot->flags |= BATTLE_SLOT_FLAG_UNK08;
            }
        }
        for (i = 0; i < D_801D36D0->anims->unk010; i++) {
            func_801A66D4_entry *entry = &arg0->unk40[i];

            entry->unkC.vx = D_801D36D4->unkC + angle;
            entry->unkC.vy = D_801D36D4->facing + angle * 2;
            entry->unk0->pos.vy = entry->unk4.vy + height;
            offset.vy = (entry->unk14[0] + entry->unk14[1]) >> 1;
            func_801A4D58(entry->unk0, &entry->unkC, &offset);
            entry->unk0->flags |= BATTLE_SLOT_FLAG_UNK04;
        }
        if (time >= 16) {
            for (i = 0; i < D_801D36D0->anims->unk010; i++) {
                func_801A66D4_entry *entry = &arg0->unk40[i];
                BattleEffectSlot *slot = entry->unk0;
                func_801A58E4_arg0 *sprite = func_800B2A84(&D_801D36D8, func_801A59F4);

                if (sprite == NULL) {
                    break;
                }
                func_800B3960(slot, (func_800CEC38() * slot->unk060.mesh->skeleton->count) >> 15, 0, &sprite->unkC);
                sprite->unkC.pad = ((rand() << 11) >> 15) + 0x1000;
                sprite->unk14 = 0;
                sprite->unk15 = -15;
                sprite->unk16 = 0;
                sprite->unk17 = 16;
            }
        }
    }
    if (arg0->unkC >= 65 && arg0->unkC < 81) {
        func_801A3EA4(D_801D36D4, &arg0->unk150);
    }
    if (arg0->unkC >= 64 && arg0->unkC < 75) {
        func_801A0CBC(D_801D36D4, &arg0->unk150);
    }
    if (arg0->unkC == 5) {
        func_800C4764(D_801A81E0, 0, 128);
    } else if (arg0->unkC == 67) {
        func_800C4764(D_801A82B4, 0, 128);
    }
    time = arg0->unkC - 134;
    if (time < 10) {
        s32 count;

        if (time == 0) {
            func_800B2A00(&D_801D36E8, D_801D3748->unkCD0, sizeof(func_801A5028_arg0), 64);
        }
        // The match needs the loop to count down.
        count = 2;
        do {
            func_801A5028_arg0 *task;
            s32 (*fn)(func_801A5028_arg0 *);

            switch ((rand() * 3) >> 15) {
            case 0:
                fn = func_801A556C;
                break;
            case 1:
                fn = func_801A5590;
                break;
            case 2:
                fn = func_801A55B4;
                break;
            }
            task = func_800B2A84(&D_801D36E8, fn);
            if (task == NULL) {
                break;
            }
            // The original clears all four bytes at once.
            *(s32 *)&task->unk18 = 0;
            task->unk19 = 50;
            task->unk1B = 15;
            task->unk20 = (rand() & 0x7FB) + 0x400;
            task->unkC.vx = arg0->unk148.vx + (rand() & 0xFFF) - 0x800;
            task->unkC.vy = 1024;
            task->unkC.vz = arg0->unk148.vz - 5160;
            task->unkC.pad = task->unk16 = 0;
            task->unk14 = -(rand() & 0x1FF) - 512;
            task->unk1C = rand();
            task->unk1D = rand();
            task->unk1E = rand();
            task->unk1F = rand();
        } while (--count != 0);
        // The match needs the loop to count down.
        count = 1;
        do {
            func_801A58E4_arg0 *sprite = func_800B2A84(&D_801D36D8, func_801A59F4);

            if (sprite == NULL) {
                break;
            }
            sprite->unkC.vx = arg0->unk148.vx + rand() * 4700 / 32768 - 2350;
            sprite->unkC.vy = 0;
            sprite->unkC.vz = arg0->unk148.vz - 4136;
            sprite->unkC.pad = ((rand() << 11) >> 15) + 0x1000;
            sprite->unk14 = 0;
            sprite->unk15 = -127;
            sprite->unk16 = 0;
            sprite->unk17 = 16;
        } while (--count != 0);
        // The match needs the loop to count down.
        count = 1;
        do {
            func_801A58E4_arg0 *sprite = func_800B2A84(&D_801D36D8, func_801A5B10);

            if (sprite == NULL) {
                break;
            }
            sprite->unkC.vx = arg0->unk148.vx + rand() * 4700 / 32768 - 2350;
            sprite->unkC.vy = 0;
            sprite->unkC.vz = arg0->unk148.vz - 4136;
            sprite->unkC.pad = ((rand() << 11) >> 15) + 0x1000;
            sprite->unk14 = 0;
            sprite->unk15 = -127;
            sprite->unk16 = 0;
            sprite->unk17 = 12;
        } while (--count != 0);
    }
    if (arg0->unkC == 1) {
        func_800BD594();
        D_800FA500 = 288;
        D_800F02A0 = 0;
        D_800E3D78.vx = D_801D3730.vx - 125;
        D_800E3D78.vy = -771;
        D_800E3D78.vz = D_801D3730.vz - 732;
        D_800E3D70.vx = D_801D3730.vx - 1089;
        D_800E3D70.vy = -229;
        D_800E3D70.vz = D_801D3730.vz - 1834;
    } else if (arg0->unkC == 2) {
        s32 i;

        for (i = 0; i < D_801D36D0->anims->unk010; i++) {
            func_801A66D4_entry *entry = &arg0->unk40[i];

            entry->unk0->flags |= BATTLE_SLOT_FLAG_UNK04;
        }
        func_801A4CB8();
        D_800EF2D0[0].flags |= BATTLE_SLOT_FLAG_UNK04;
        D_800EF2D0[1].flags |= BATTLE_SLOT_FLAG_UNK04;
        D_800EF2D0[2].flags |= BATTLE_SLOT_FLAG_UNK04;
        D_801D36D4->flags &= ~BATTLE_SLOT_FLAG_UNK04;
    }
    time = arg0->unkC - 18;
    if (time < 24) {
        cameraA.unk0.unk0 = D_801D3730.vx - 95;
        cameraA.unk0.unk2 = -738;
        cameraA.unk0.unk4 = D_801D3730.vz - 630;
        cameraA.unk6.unk0 = D_801D3730.vx - 200;
        cameraA.unk6.unk2 = -359;
        cameraA.unk6.unk4 = D_801D3730.vz - 1589;
        cameraB.unk0.unk0 = D_801D3730.vx - 101;
        cameraB.unk0.unk2 = -853;
        cameraB.unk0.unk4 = D_801D3730.vz - 678;
        cameraB.unk6.unk0 = D_801D3730.vx - 161;
        cameraB.unk6.unk2 = -649;
        cameraB.unk6.unk4 = D_801D3730.vz - 1173;
        func_801A62C4(&cameraA, &cameraB, (time << 12) / 25);
    }
    time = arg0->unkC - 43;
    if (time < 38) {
        cameraC.unk0.unk0 = D_801D3730.vx - 133;
        cameraC.unk0.unk2 = -850;
        cameraC.unk0.unk4 = D_801D3730.vz - 689;
        cameraC.unk6.unk0 = D_801D3730.vx + 543;
        cameraC.unk6.unk2 = -557;
        cameraC.unk6.unk4 = D_801D3730.vz - 1720;
        cameraD.unk0.unk0 = D_801D3730.vx - 7;
        cameraD.unk0.unk2 = -397;
        cameraD.unk0.unk4 = D_801D3730.vz - 1315;
        cameraD.unk6.unk0 = D_801D3730.vx + 31;
        cameraD.unk6.unk2 = -1197;
        cameraD.unk6.unk4 = D_801D3730.vz - 2362;
        func_801A62C4(&cameraC, &cameraD, (time << 12) / 38);
    }
    time = arg0->unkC - 81;
    if (time < 28) {
        if (time < 6) {
            D_800F02C0.unk2 = (rcos(time * 341 + 170) * 100) >> 12;
            if (time & 1) {
                D_800F02C0.unk2 = -D_800F02C0.unk2;
            }
        }
        cameraE.unk0.unk0 = D_801D3730.vx - 7;
        cameraE.unk0.unk2 = -397;
        cameraE.unk0.unk4 = D_801D3730.vz - 1315;
        cameraE.unk6.unk0 = D_801D3730.vx + 31;
        cameraE.unk6.unk2 = -1197;
        cameraE.unk6.unk4 = D_801D3730.vz - 2362;
        cameraF.unk0.unk0 = D_801D3730.vx - 32;
        cameraF.unk0.unk2 = -526;
        cameraF.unk0.unk4 = D_801D3730.vz - 1236;
        cameraF.unk6.unk0 = D_801D3730.vx - 721;
        cameraF.unk6.unk2 = -867;
        cameraF.unk6.unk4 = D_801D3730.vz - 4832;
        func_801A62C4(&cameraE, &cameraF, (time << 12) / 28);
    }
    time = arg0->unkC - 109;
    if (time < 25) {
        cameraG.unk0.unk0 = D_801D3738.vx;
        cameraG.unk0.unk2 = 0;
        cameraG.unk0.unk4 = D_801D3738.vz;
        cameraG.unk6.unk0 = D_801D3738.vx;
        cameraG.unk6.unk2 = -1342;
        cameraG.unk6.unk4 = D_801D3738.vz + 10936;
        cameraH.unk0.unk0 = D_801D3738.vx;
        cameraH.unk0.unk2 = 0;
        cameraH.unk0.unk4 = D_801D3738.vz;
        cameraH.unk6.unk0 = D_801D3738.vx;
        cameraH.unk6.unk2 = -536;
        cameraH.unk6.unk4 = D_801D3738.vz + 7164;
        func_801A62C4(&cameraG, &cameraH, (time << 12) / 25);
    } else if (time == 25) {
        D_800E3D78.vx = D_801D3730.vx - 675;
        D_800E3D78.vy = -2226;
        D_800E3D78.vz = D_801D3730.vz - 4654;
        D_800E3D70.vx = D_801D3730.vx + 885;
        D_800E3D70.vy = -167;
        D_800E3D70.vz = D_801D3730.vz + 1059;
    }
    return 0;
}

s32 func_801A7AF8(func_801A7AF8_arg0 *arg0) {
    func_801A5D84_arg1 boundsA;
    func_801A5D84_arg1 boundsB;
    func_801A5D84_arg1 bounds;
    SVECTOR unused[4]; // never used, but the stack frame only matches the original with it
    SVECTOR pos;
    func_801A66D4_arg0 *task;
    func_801A66D4_entry *entry;
    s32 *model;
    s32 first;
    s32 tasks;
    s32 sprites;
    s32 count;
    s32 i;

    if (arg0->unkF != 0) {
        D_801D3728 = D_801D3748->unkAAE0;
        D_801D372C = D_801D3748->unk1AAE0;
        arg0->unkF = 0;
    } else {
        D_801D3728 = D_801D3748->unk1AAE0;
        D_801D372C = D_801D3748->unk2AAE0;
        arg0->unkF = 1;
    }
    if (arg0->unkC == 1) {
        if (arg0->unkE == 0) {
            arg0->unkE = 1;
            func_800B2A00(&D_801D36F8, D_801D3748, sizeof(func_801A66D4_arg0), 1);
            func_800B2A00(&D_801D36E8, D_801D3748->unkCD0, sizeof(func_801A5028_arg0), 64);
            func_800B2A00(&D_801D36D8, D_801D3748->unk15D0, sizeof(func_801A58E4_arg0), 64);
            func_801A4C80();
        }
        task = func_800B2A84(&D_801D36F8, func_801A66D4);
        if (task != NULL) {
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A66D4_arg0) - sizeof(func_800B2A84_Node)) / 4);
            bounds.unk0 = bounds.unk2 = bounds.unk4 = 0x7FFF;
            bounds.unk6 = bounds.unk8 = bounds.unkA = -0x7FFF;
            count = D_801D36D0->anims->unk010;
            for (i = 0; i < count; i++) {
                entry = &task->unk40[i];
                entry->unk0 = &D_800EF2D0[D_801D36D0->anims->parts[i].half[0].unk0];
                entry->unk4 = entry->unk0->pos;
                entry->unkC = D_801D3740;
                func_800C6DEC(entry->unk0, &pos);
                if (pos.vx < bounds.unk0) {
                    bounds.unk0 = pos.vx;
                }
                if (pos.vx > bounds.unk6) {
                    bounds.unk6 = pos.vx;
                }
                if (pos.vy < bounds.unk2) {
                    bounds.unk2 = pos.vy;
                }
                if (pos.vy > bounds.unk8) {
                    bounds.unk8 = pos.vy;
                }
                if (pos.vz < bounds.unk4) {
                    bounds.unk4 = pos.vz;
                }
                if (pos.vz > bounds.unkA) {
                    bounds.unkA = pos.vz;
                }
            }
            task->unk130.vx = (bounds.unk0 + bounds.unk6) / 2;
            task->unk130.vy = (bounds.unk2 + bounds.unk8) / 2;
            task->unk130.vz = bounds.unkA;
            task->unk140.vx = task->unk130.vx;
            task->unk140.vy = 0;
            task->unk140.vz = D_801D36D4->pos.vz - 5160;
            task->unk148.vx = task->unk130.vx;
            task->unk148.vy = 0;
            task->unk148.vz = task->unk130.vz + 4300;
            first = D_801B2E98[0];
            model = D_801B2E98 - 2;
            func_801A5D84((s32 *)((u8 *)model + first), &boundsA);
            func_801A5D84((s32 *)((u8 *)model + model[3]), &boundsB);
            boundsA.unk6 = boundsB.unk6;
            func_801A5E7C(&task->unk140, &boundsA);
            task->unk30 = D_801D36D4->pos;
            task->unk38 = *(SVECTOR *)&D_801D36D4->unkC;
            D_801D36D4->pos.vx = task->unk130.vx;
            D_801D36D4->facing = 0;
            D_801D3730 = D_801D36D4->pos;
            D_801D3738.vx = task->unk130.vx;
            D_801D3738.vy = 0;
            D_801D3738.vz = task->unk130.vz;
            func_801A0C30(&task->unk150, 3, 14, 18, 22);
            func_800B3B54(D_801D36D4, &task->unk10, &D_801A84F8);
            func_800C2AB0(D_801D36D4, 1);
            func_801A48E4((D_801D376C_Struct *)D_801D3748->unk1BD0);
        }
    }
    tasks = func_800B2B68(&D_801D36F8);
    func_800B2B68(&D_801D36E8);
    sprites = func_800B2B68(&D_801D36D8);
    if (arg0->unkE != 0 && tasks == 0) {
        func_801A4A24();
        if (sprites == 0 && func_801A4B58(1) != 0) {
            switch (arg0->unkE) {
            case 1:
                D_800E3D78 = D_800E3D88;
                D_800E3D70 = D_800E3D80;
                D_800FA500 = D_800F02EA;
                arg0->unkE++;
                break;
            case 2:
                D_800EF2D0[0].flags &= ~BATTLE_SLOT_FLAG_UNK04;
                D_800EF2D0[1].flags &= ~BATTLE_SLOT_FLAG_UNK04;
                D_800EF2D0[2].flags &= ~BATTLE_SLOT_FLAG_UNK04;
                return 2;
            }
        }
        return 0;
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A80F4(EffectAnimSet *arg0) {
    func_801A7AF8_arg0 *task;

    func_800BB084(D_801D378C);
    D_801D3748 = (D_801D3748_Struct *)D_801D378C;
    D_801D36D0 = arg0;
    D_801D36D4 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801D3708, &D_801D3718, sizeof(D_801D3718), 1);
    task = func_800B2A84(&D_801D3708, func_801A7AF8);
    effectFillWords((s32 *)&task->unkC, 0, 1); // clears unkC to unkF as one word
    return &D_801D3708;
}
