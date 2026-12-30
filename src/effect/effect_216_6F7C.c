/**
 * @file effect_216_6F7C.c
 * @brief Different Beat (Zell's Finisher)
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_216_6F7C.h"
#include "battle/bc_object1.h"
#include "effect/lib/rot.h"
#include "psxsdk/inline_c.h"
#include "battle/bc_object13.h"
#include "battle/bc_object11.h"

extern s32 D_801AF708[];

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
} func_801A5028_arg0;

s32 func_801A7D10(func_801A5028_arg0 *arg0, s32 *arg1);

extern s16 D_801C3C50;

extern SVECTOR D_801C3C4C;

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
    /** 0x6 */ s16 unk6;
    /** 0x8 */ s16 unk8;
    /** 0xA */ s16 unkA;
} func_801A9D8C_arg1;

POLY_F4 *func_801A7628(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4);

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
} func_801A8364_vec;

typedef struct {
    /** 0x0 */ func_801A8364_vec unk0;
    /** 0x6 */ func_801A8364_vec unk6;
} func_801A8364_arg0;

void func_801A6FB4(s32 arg0);

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 *unk4;
} D_801C3C48_Entry;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ D_801C3C48_Entry unk8[0];
} D_801C3C48_Struct;

extern D_801C3C48_Struct *D_801C3C48;

void func_801A70BC(void);

#include "battle/bc_object9.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect_params.h"
#include "effect/effect_216_0C38.h"
#include "effect/effect_216_5D24.h"
#include "effect/gte_func_801A459C.h"
#include "effect/lib/fill.h"
#include "effect/lib/func_801A2ABC.h"
#include "effect/lib/func_801A3EA4.h"
#include "effect/lib/pose.h"
#include "psxsdk/libc.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s8 unk14;
    /** 0x15 */ s8 unk15;
    /** 0x16 */ s8 unk16;
    /** 0x17 */ s8 unk17;
    /** 0x18 */ s8 unk18;
    /** 0x19 */ s8 unk19;
    /** 0x1A */ s8 unk1A;
    /** 0x1B */ u8 pad1B[0x1C - 0x1B];
} func_801A7798_arg0; /* 0x1C */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ s32 unk18[0xEC / 4];
} func_801A80F0_arg0; /* 0x104 */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ func_800BB1B4_arg1 unk30;
} func_801A7424_work; /* 0x5C */

typedef struct {
    /** 0x00 */ BattleEffectPrim unk0;
    /** 0x58 */ MATRIX unk58;
    /** 0x78 */ MATRIX unk78;
} func_801A7D10_work; /* 0x98 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x2];
    /** 0x10 */ s16 unk10;
    /** 0x12 */ u8 pad12[0x2];
    /** 0x14 */ u32 unk14;
} func_801A845C_work; /* 0x18 */

typedef struct {
    /** 0x00 */ func_801A2ABC_arg0 unk0;
    /** 0x6C */ MATRIX unk6C;
    /** 0x8C */ SVECTOR unk8C;
} func_801A8698_work; /* 0x94 */

// A mesh whose vertices follow two header words.
typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ s32 unk4;
    /** 0x8 */ SVECTOR unk8[1];
} func_801A8240_arg0;

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ u8 padE[0x10 - 0xE];
    /** 0x010 */ EffectMesh unk10;
    /** 0x020 */ u8 pad20[0x30 - 0x20];
    /** 0x030 */ SVECTOR unk30;
    /** 0x038 */ SVECTOR unk38;
    /** 0x040 */ SVECTOR unk40;
    /** 0x048 */ SVECTOR unk48;
    /** 0x050 */ s16 unk50;
    /** 0x052 */ s16 unk52;
    /** 0x054 */ s16 unk54;
    /** 0x058 */ s32 unk58[0x484 / 4];
    /** 0x4DC */ s32 unk4DC[0x160 / 4];
    /** 0x63C */ s32 unk63C[0xA8 / 4];
    /** 0x6E4 */ s32 unk6E4[0x684 / 4];
    /** 0xD68 */ s32 unkD68[0xEC / 4];
    /** 0xE54 */ func_801A3EA4_arg1 unkE54;
    /** 0x17DC */ s16 unk17DC[2];
    /** 0x17E0 */ SVECTOR unk17E0;
    /** 0x17E8 */ SVECTOR unk17E8;
} func_801A8698_arg0; /* 0x17F0 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
} func_801AA2E0_arg0; /* 0x10 */

typedef struct {
    /** 0x00000 */ func_801A8698_arg0 unk0;
    /** 0x017F0 */ func_801A80F0_arg0 unk17F0[8];
    /** 0x02010 */ func_801A5028_arg0 unk2010[64];
    /** 0x02910 */ func_801A7798_arg0 unk2910[32];
    /** 0x02C90 */ u32 unk2C90[0x48 / 4]; // a D_801C3C48_Struct with eight entries
    /** 0x02CD8 */ SVECTOR unk2CD8[0x98];
    /** 0x03198 */ u8 unk3198[0x1A000];
    /** 0x1D198 */ u8 unk1D198[0x1A000];
    /** 0x37198 */ u8 unk37198[1];
} D_801C3C24_Struct;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ int unk1_0 : 1; // int keeps the test the same as the original's, as in effect_146
    /** 0x02 */ u8 pad2[0x2];
    /** 0x04 */ EffectMesh unk4;
    /** 0x14 */ struct EffectAttachment unk14;
    /** 0x28 */ u8 pad28[0x4];
} func_801A9E84_entry; /* 0x2C */

extern D_801C3C24_Struct *D_801C3C24;
extern D_801C3C24_Struct D_801C3C54;
extern s32 D_801C3B90;
extern EffectAnimSet *D_801C3B94;
extern BattleEffectSlot *D_801C3B98;
extern BattleEffectSlot *D_801C3B9C;
extern func_800B2A84_List D_801C3BA0;
extern func_800B2A84_List D_801C3BB0;
extern func_800B2A84_List D_801C3BC0;
extern func_800B2A84_List D_801C3BD0;
extern func_800B2A84_List D_801C3BE0;
extern func_801AA2E0_arg0 D_801C3BF0;
extern s32 D_801C3C00;
extern s32 D_801C3C04;
extern SVECTOR D_801C3C08;
extern SVECTOR D_801C3C10;
extern SVECTOR D_801C3C18;
extern s32 D_801C3C20;
extern u8 D_801AAAD8[];
extern u8 D_801AAADC[];
extern u8 D_801AAAE0[];
extern u8 D_801AAAE4[];
extern u8 D_801AAAE8[];
extern char D_801AAAF0[];
extern BattleSpriteAnim D_801AAE10;
extern BattleSpriteAnim D_801AAF54;
extern func_801A8240_arg0 D_801AB030;
extern EffectPoseModel D_801AF8C0;
extern EffectPoseModel D_801B00A8;
extern EffectPoseModel D_801B1E38;
extern EffectPoseModel D_801B7134;
extern EffectPoseModel D_801B9340;
extern s32 D_801B934C[];
extern EffectPoseModel D_801BF100;
extern EffectPoseModel D_801BFF2C;
extern func_800B3B54_arg2 D_801C2794;

void func_801A6F7C(D_801C3C48_Struct *arg0) {
    D_801C3C48 = arg0;
    arg0->unk0 = 0;
    D_801C3C48->unk1 = 0;
    D_801C3C48->unk3 = D_801C3C48->unk4 = 0;
    D_801C3C48->unk2 = 1;
}

void func_801A6FB4(s32 arg0) {
    D_801C3C48_Entry *entry = &D_801C3C48->unk8[D_801C3C48->unk4];

    if (entry->unk0 < 3) {
        func_800BB084(entry->unk4);
        D_801C3C48->unk1 = entry->unk0;
    } else if (entry->unk0 < 5) {
        D_801C3C48->unk2 = 0;
        func_800C49A8(entry->unk4, &D_801C3C48->unk2);
        D_801C3C48->unk1 = entry->unk0 - 3;
    } else {
        D_801C3C48->unk1 = 0;
    }
    D_801C3C48->unk4++;
    D_801C3C48->unk0 = 0;
}

void func_801A7084(s16 arg0, u8 *arg1, s16 arg2) {
    D_801C3C48_Struct *queue = D_801C3C48;
    D_801C3C48_Entry *entry = &queue->unk8[queue->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_801A70BC(void) {
    D_801C3C48_Entry *entry;

    if (D_801C3C48->unk0 == 0) {
        if (D_801C3C48->unk4 < D_801C3C48->unk3) {
            entry = &D_801C3C48->unk8[D_801C3C48->unk4];
            if (D_801C3C48->unk1 != 0) {
                D_801C3C48->unk1--;
            } else {
                func_8009B5C4(entry->unk2, entry->unk4, 0, func_801A6FB4);
                D_801C3C48->unk0 = 1;
            }
        } else if (D_801C3C48->unk1 != 0) {
            D_801C3C48->unk1--;
        }
    }
}

s32 func_801A7168(void) {
    if (D_801C3C48->unk3 != D_801C3C48->unk4 || D_801C3C48->unk0 != 0 || D_801C3C48->unk2 == 0 || D_801C3C48->unk1 != 0) {
        func_801A70BC();
        return 1;
    }
    D_801C3C48->unk3 = D_801C3C48->unk4 = 0;
    D_801C3C48->unk2 = 1;
    return 0;
}

s32 func_801A71F0(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801C3C48->unk4 && D_801C3C48->unk2 != 0 && D_801C3C48->unk1 == 0) || arg0 + 1 < D_801C3C48->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A70BC();
    }
    return passed;
}

s32 func_801A7284(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801C3C48->unk4 && D_801C3C48->unk2 != 0 && D_801C3C48->unk1 == 0) || arg0 + 1 < D_801C3C48->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A70BC();
    }
    return passed;
}

static MATRIX *func_801A7318(BattleEffectSlot *arg0, s32 arg1) {
    EffectJoint *joints = arg0->unk060.mesh->skeleton->joints;

    return &joints[arg1].mtx;
}

s32 func_801A7338(BattleEffectSlot *arg0, s32 arg1, s32 arg2, SVECTOR *arg3) {
    EffectSkeleton *skeleton = arg0->unk060.mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    EffectJoint *joint;
    EffectJoint *parent;

    if (arg1 >= EFFECT_SKELETON_UNK_F0) {
        arg1 = skeleton->unk004[arg1 - EFFECT_SKELETON_UNK_F0];
    }
    joint = &joints[arg1];
    if (joint->unk000 >= 0) {
        parent = &joints[joint->unk000];
        D_801C3C50 = (parent->unk002 * arg2) >> 12;
    } else {
        D_801C3C50 = 0;
    }
    SetRotMatrix(&joint->mtx);
    SetTransMatrix(&joint->mtx);
    gte_ldv0(&D_801C3C4C);
    gte_rt();
    gte_stsv(arg3);
    return 0;
}

void func_801A7424(BattleEffectSlot *arg0, SVECTOR *arg1, SVECTOR *arg2, VECTOR *arg3) {
    func_801A7424_work *work = func_800B3698(sizeof(func_801A7424_work));
    struct EffectAttachment *attach = &arg0->unk060;
    struct EffectAttachment *other;

    D_800FA5F0 = func_800BC060(arg0, D_800FA5E8->unk4040, 0x10, D_800FA5F0);
    RotMatrixYXZ(arg1, &work->unk0);
    work->unk0.t[0] = arg2->vx;
    work->unk0.t[1] = arg2->vy;
    work->unk0.t[2] = arg2->vz;
    CompMatrix(&arg0->mtx, &work->unk0, &work->unk0);
    ScaleMatrix(&work->unk0, arg3);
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
    // Written through a cast, like unk28, because the match needs it.
    *(s32 *)&work->unk30.unk1C = arg0->unk028.word;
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
    func_800B36B8(sizeof(func_801A7424_work));
}

POLY_F4 *func_801A7628(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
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

static POLY_F4 *func_801A76E4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, POLY_F4 *arg7) {
    if (arg0 < arg4) {
        return func_801A7628(arg1, arg2, arg3, ((arg0 + 1) << 12) / arg4, arg7);
    }
    if (arg0 >= arg5 + arg4) {
        return func_801A7628(arg1, arg2, arg3, ONE - ((arg0 + 1 - (arg5 + arg4)) << 12) / arg6, arg7);
    }
    return func_801A7628(arg1, arg2, arg3, ONE, arg7);
}

s32 func_801A7798(func_801A7798_arg0 *arg0) {
    BattleSpritePrim *prim;

    func_800C96E4(&arg0->unkC, arg0->unkC.pad, -(arg0->unkC.pad >> 2));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801AAE10;
    prim->frame = arg0->unk17;
    prim->flags = 0;
    D_801C3B8C = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801C3B8C);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.vx += arg0->unk14 << 2;
    arg0->unkC.vy += arg0->unk15 << 2;
    arg0->unkC.vz += arg0->unk16 << 2;
    return ++arg0->unk17 >= 12 ? 2 : 0;
}

s32 func_801A7898(func_801A7798_arg0 *arg0) {
    BattleSpritePrim *prim;

    func_800C96E4(&arg0->unkC, arg0->unkC.pad, -(arg0->unkC.pad >> 2));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801AAF54;
    prim->frame = arg0->unk17;
    prim->flags = 0;
    D_801C3B8C = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801C3B8C);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.vx += arg0->unk14 << 2;
    arg0->unkC.vy += arg0->unk15 << 2;
    arg0->unkC.vz += arg0->unk16 << 2;
    arg0->unk14 += arg0->unk18;
    arg0->unk15 += arg0->unk19;
    arg0->unk16 += arg0->unk1A;
    return ++arg0->unk17 >= 8 ? 2 : 0;
}

void func_801A79C8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    func_801A7798_arg0 *task;
    s32 radius;
    s32 angle;
    s32 x;
    s32 z;

    do {
        task = func_800B2A84(&D_801C3BA0, func_801A7798);
        if (task == NULL) {
            return;
        }
        task->unkC.pad = ((rand() * arg6) >> 15) + arg7;
        radius = ((rand() * arg4) >> 15) + arg5;
        angle = rand();
        x = (rsin(angle) * radius) >> 12;
        z = (rcos(angle) * radius) >> 12;
        task->unkC.vx = arg1 + x;
        task->unkC.vy = arg2;
        task->unkC.vz = arg3 + z;
        task->unk14 = (x * arg5) >> 16;
        task->unk16 = (z * arg5) >> 16;
        task->unk17 = 0;
        task->unk15 = 0;
    } while (--arg0 != -1);
}

void func_801A7B28(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_801A7798_arg0 *task;
    s32 end = -1; // a local of its own for the match

    do {
        task = func_800B2A84(&D_801C3BA0, func_801A7898);
        if (task == NULL) {
            return;
        }
        task->unkC.pad = 0x800;
        task->unkC.vx = D_801C3B98->pos.vx + arg1;
        task->unkC.vy = D_801C3B98->pos.vy + arg2;
        task->unkC.vz = D_801C3B98->pos.vz + arg3;
        task->unk17 = 0;
        task->unk14 = rand() - 128;
        task->unk15 = -rand() - 128;
        task->unk16 = rand() - 128;
        task->unk18 = -task->unk14 / 8;
        task->unk19 = -task->unk15 / 8;
        task->unk1A = -task->unk16 / 8;
    } while (--arg0 != end);
}

void func_801A7C64(s16 arg0, s16 arg1, MATRIX *arg2) {
    s32 *words = (s32 *)arg2;
    s32 sine;
    s32 cosine;
    s32 angle;
    s32 i = 5;

    do {
        *words = 0;
        i--;
        words++;
    } while (i != 0);
    angle = -arg0;
    sine = (rsin(angle) * arg1) >> 12;
    cosine = (rcos(angle) * arg1) >> 12;
    arg2->m[1][1] = arg1;
    arg2->m[2][0] = sine;
    arg2->m[0][2] = -sine;
    arg2->m[0][0] = cosine;
    arg2->m[2][2] = cosine;
}

s32 func_801A7D10(func_801A5028_arg0 *arg0, s32 *arg1) {
    func_801A7D10_work *work;

    work = func_800B3698(sizeof(func_801A7D10_work));
    func_801A7C64(arg0->unk1D << 4, arg0->unk20, &work->unk78);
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
    // The match needs the cast, though the head is a word already.
    D_801C3B8C = (s32)func_800CBC68(&work->unk0, D_800FA5E8->ot, 2, D_801C3B8C);
    func_800B36B8(sizeof(func_801A7D10_work));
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

s32 func_801A7ED0(func_801A5028_arg0 *arg0) {
    return func_801A7D10(arg0, D_801AF708);
}

s32 func_801A7EF4(func_801A5028_arg0 *arg0) {
    return func_801A7D10(arg0, D_801AF708);
}

void func_801A7F18(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9) {
    func_801A5028_arg0 *task;
    s32 (*fn)(func_801A5028_arg0 *);
    s32 radius;
    s32 angle;
    s32 x;
    s32 z;

    do {
        if (rand() & 1) {
            fn = func_801A7ED0;
        } else {
            fn = func_801A7EF4;
        }
        task = func_800B2A84(&D_801C3BB0, fn);
        if (task == NULL) {
            return;
        }
        // The original clears all four bytes at once.
        *(s32 *)&task->unk18 = 0;
        task->unk19 = 20;
        task->unk20 = ((rand() * arg8) >> 15) + arg9;
        radius = ((rand() * arg6) >> 15) + arg7;
        angle = rand();
        x = (rsin(angle) * radius) >> 12;
        z = (rcos(angle) * radius) >> 12;
        task->unkC.vx = arg1 + x;
        task->unkC.vy = arg2;
        task->unkC.vz = arg3 + z;
        task->unk1B = ((rand() * arg4) >> 15) + arg5;
        task->unkC.pad = (x * arg7) >> 14;
        task->unk14 = -radius >> 2;
        task->unk16 = (z * arg7) >> 14;
        task->unk1C = rand();
        task->unk1D = rand();
        task->unk1E = rand();
        task->unk1F = rand();
    } while (--arg0 != -1);
}

s32 func_801A80F0(func_801A80F0_arg0 *arg0) {
    func_801A5FDC_arg2 req;

    func_801A7C64(arg0->unk14, arg0->unkC.pad, &req.unk0);
    req.unk0.t[0] = arg0->unkC.vx;
    req.unk0.t[1] = arg0->unkC.vy;
    req.unk0.t[2] = arg0->unkC.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk24 = -0x80;
    req.unk28 = 0;
    req.unk2C = D_801C3C24->unk2CD8;
    req.unk20 = D_801AAAD8;
    return effectPoseWalk(arg0->unk18, func_801A5FDC, (EffectDrawRequest *)&req) == 0 ? 2 : 0;
}

void func_801A8194(s32 arg0, s32 arg1, s32 arg2, s16 arg3) {
    func_801A80F0_arg0 *task = func_800B2A84(&D_801C3BC0, func_801A80F0);

    if (task != NULL) {
        task->unkC.pad = arg3;
        task->unkC.vx = D_801C3B98->pos.vx + arg0;
        task->unkC.vy = D_801C3B98->pos.vy + arg1;
        task->unkC.vz = D_801C3B98->pos.vz + arg2;
        task->unk14 = 0;
        effectPoseInit(&D_801BF100, task->unk18, 0xEC);
    }
}

void func_801A8240(func_801A8240_arg0 *arg0, SVECTOR *arg1, s32 arg2, s32 arg3) {
    SVECTOR *src = arg0->unk8;
    s32 count = arg0->unk4;
    s32 angle;
    s32 sine;
    s32 cosine;
    s32 y;

    // The match needs the loop to count down.
    do {
        angle = (src->vy >> 2) + arg3;
        sine = rsin(angle);
        cosine = rcos(angle);
        y = (src->vy * arg2) >> 12;
        arg1->vx = (src->vx * cosine - y * sine) >> 12;
        arg1->vy = (src->vx * sine + y * cosine) >> 12;
        arg1->vz = src->vz;
        src++;
        arg1++;
    } while (--count != 0);
}

void func_801A8364(func_801A8364_arg0 *arg0, func_801A8364_arg0 *arg1, s32 arg2) {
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
void func_801A845C(BattleEffectSlot *arg0, s16 *arg1) {
    func_801A845C_work *work;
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

    arg0->mtx.t[0] = arg0->pos.vx;
    arg0->mtx.t[1] = arg0->pos.vy;
    arg0->mtx.t[2] = arg0->pos.vz;
    func_800BD1B4(&arg0->unk060, &arg0->mtx);
    work = func_800B3698(sizeof(func_801A845C_work));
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
    func_800B36B8(sizeof(func_801A845C_work));
    func_800BC420(&arg0->unk060);
}
#else
INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A845C);
#endif

s32 func_801A8698(func_801A8698_arg0 *arg0) {
    func_801A5FDC_arg2 req;
    SVECTOR pos;
    SVECTOR hand;
    u32 time;

    if (arg0->unkC < 12) {
        D_801C3C00 = arg0->unkC * 225;
    } else if (arg0->unkC >= 127) {
        D_801C3C00 = (139 - arg0->unkC) * 225;
    } else {
        D_801C3C00 = 2700;
    }
    time = arg0->unkC - 9;
    if (time < 14) {
        s32 step;

        if (time == 0) {
            D_801C3B98->facing = 0;
            D_801C3B98->pos = arg0->unk30;
            effectPoseInit(&D_801AF8C0, arg0->unk58, 0x40);
            arg0->unk52 = 0xC40;
            arg0->unkE54.unk0 = arg0->unkE54.unk1 = arg0->unkE54.unk2 = arg0->unkE54.unk3 = 0;
        }
        effectMatrixSetRotY(0, &req.unk0);
        func_800C6DEC(D_801C3B98, &pos);
        req.unk0.t[0] = pos.vx;
        req.unk0.t[1] = 0;
        req.unk0.t[2] = pos.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk20 = D_801AAADC;
        req.unk24 = 0;
        req.unk28 = 0;
        req.unk26 = time * 32;
        req.unk2C = D_801C3C24->unk2CD8;
        effectPoseWalk(arg0->unk58, func_801A5FDC, (EffectDrawRequest *)&req);
        step = time - 8;
        if ((u32)step < 5) {
            s32 weight = (step << 12) / 5;
            func_801A8698_work *work = func_800B3698(sizeof(func_801A8698_work));

            func_801A7C64(0x400, 0x800, &work->unk6C);
            func_800B3960(D_801C3B98, 20, 0, &work->unk8C);
            work->unk6C.t[0] = work->unk8C.vx;
            work->unk6C.t[1] = work->unk8C.vy;
            work->unk6C.t[2] = work->unk8C.vz;
            CompMatrix(&D_800F02C8, &work->unk6C, &work->unk6C);
            SetRotMatrix(&work->unk6C);
            SetTransMatrix(&work->unk6C);
            work->unk0.unk0 = (s32 *)&D_801AB030;
            work->unk0.unk4 = (u32 *)D_801C3C24->unk2CD8;
            func_801A8240(&D_801AB030, D_801C3C24->unk2CD8, (weight >> 1) + 0x800, 0x400 - (step << 10));
            work->unk0.unk1C = EFFECT_EMIT_VERTS_SET | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
            if (time == 12) {
                work->unk0.unk1C = EFFECT_EMIT_VERTS_SET | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED |
                                   EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
                work->unk0.unkC = 0x800;
                *(u32 *)&work->unk0.unk8 = 0;
            }
            work->unk0.unk18 = -0x80;
            work->unk0.unk20 = work->unk0.unk22 = 0;
            D_801C3B8C = (s32)func_801A4FD4(&work->unk0, D_800FA5E8->ot, 2, (EffectTri *)D_801C3B8C);
            func_800B36B8(sizeof(func_801A8698_work));
        }
        if (time == 9) {
            func_801A8194(0, -500, -1000, ONE);
            func_801A7B28(16, 0, -500, -1000);
        }
        if (time >= 9) {
            D_801C3B9C->pos.vy -= 640;
        }
    }
    time = arg0->unkC - 23;
    if (time < 48) {
        BattleEffectSlot *slot;
        VECTOR scale;
        s32 step = time % 6;

        if (time == 0) {
            BattleEffectSlot *slot;

            D_801C3B98->pos.vy -= 0xA00;
            slot = D_801C3B9C;
            do {
                if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
                    slot->flags |= BATTLE_SLOT_FLAG_UNK08;
                }
                slot = slot->unk08C;
            } while (slot != D_801C3B9C && slot != NULL);
        }
        D_801C3B98->pos.vy -= 208;
        if (step >= 2 && step < 5) {
            D_801C3B9C->pos.vy -= 416;
        }
        if (step == 0) {
            BattleEffectSlot *slot;

            func_801A8194(0, -500, -1000, ONE);
            func_801A7B28(16, 0, -500, -1000);
            slot = D_801C3B9C;
            do {
                if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
                    slot->flags &= ~BATTLE_SLOT_FLAG_UNK08;
                }
                slot = slot->unk08C;
            } while (slot != D_801C3B9C && slot != NULL);
            func_800C2AB0(D_801C3B9C, 4);
        }
        if (step < 4) {
            s32 weight = (step << 12) / 3;
            func_801A8698_work *work = func_800B3698(sizeof(func_801A8698_work));

            func_801A7C64(0x400, 0x800, &work->unk6C);
            func_800B3960(D_801C3B98, 20, 0, &work->unk8C);
            work->unk6C.t[0] = work->unk8C.vx;
            work->unk6C.t[1] = work->unk8C.vy;
            work->unk6C.t[2] = work->unk8C.vz;
            CompMatrix(&D_800F02C8, &work->unk6C, &work->unk6C);
            SetRotMatrix(&work->unk6C);
            SetTransMatrix(&work->unk6C);
            work->unk0.unk0 = (s32 *)&D_801AB030;
            work->unk0.unk4 = (u32 *)D_801C3C24->unk2CD8;
            func_801A8240(&D_801AB030, D_801C3C24->unk2CD8, (weight >> 1) + 0x800, 0x400 - (step << 10));
            work->unk0.unk1C = EFFECT_EMIT_VERTS_SET | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
            if (step == 3) {
                work->unk0.unk1C = EFFECT_EMIT_VERTS_SET | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED |
                                   EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
                work->unk0.unkC = 0x800;
                *(u32 *)&work->unk0.unk8 = 0;
            }
            work->unk0.unk18 = -0x80;
            work->unk0.unk20 = work->unk0.unk22 = 0;
            D_801C3B8C = (s32)func_801A4FD4(&work->unk0, D_800FA5E8->ot, 2, (EffectTri *)D_801C3B8C);
            func_800B36B8(sizeof(func_801A8698_work));
        }
        if ((time / 6) & 1) {
            arg0->unk17E0.vx = -arg0->unk17E0.vx;
        }
        scale.vx = scale.vy = scale.vz = ONE;
        slot = D_801C3B9C;
        do {
            if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
                func_801A7424(slot, &D_801C3C08, &D_801C3C08, &scale);
                slot->flags |= BATTLE_SLOT_FLAG_UNK04;
            }
            slot = slot->unk08C;
        } while (slot != D_801C3B9C && slot != NULL);
    }
    time = arg0->unkC - 93;
    if (time < 10) {
        if (time == 0) {
            BattleEffectSlot *slot;

            effectPoseInit(&D_801B1E38, arg0->unk58, 0x484);
            slot = D_801C3B9C;
            do {
                if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
                    slot->flags = (slot->flags | BATTLE_SLOT_FLAG_UNK08) & ~BATTLE_SLOT_FLAG_UNK04;
                }
                slot = slot->unk08C;
            } while (slot != D_801C3B9C && slot != NULL);
            func_801A845C(D_801C3B9C, arg0->unk17DC);
            arg0->unk17DC[0] -= D_801C3B9C->pos.vy;
            arg0->unk17DC[1] -= D_801C3B9C->pos.vy;
        }
        effectMatrixSetRotX(-0x200, &req.unk0);
        func_800B3960(D_801C3B98, 20, 0, &hand);
        req.unk0.t[0] = hand.vx;
        req.unk0.t[1] = hand.vy;
        req.unk0.t[2] = hand.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk20 = D_801AAAE0;
        req.unk26 = time * 32;
        req.unk24 = -0x80;
        req.unk28 = 0;
        req.unk2C = D_801C3C24->unk2CD8;
        effectPoseWalk(arg0->unk58, func_801A5FDC, (EffectDrawRequest *)&req);
        if (time >= 8) {
            D_801C3B98->pos.vy += 0x200;
            D_801C3B98->pos.vz -= 0x200;
        }
    }
    time = arg0->unkC - 71;
    if (time < 22) {
        if (time == 0) {
            D_801C3B98->pos.vy += arg0->unk17DC[1] - arg0->unk17DC[0] - 0x600;
            D_801C3B98->pos.vz += 6024 - (D_801C3B98->unk026 >> 1);
            D_801C3B9C->pos.vz += 5000;
            arg0->unk52 = D_801C3C20 - 4181;
            arg0->unk17E0.vx = 0;
            arg0->unk54 = D_801C3B9C->pos.vy + 0x600;
            D_801C3BC0.unk4 = 0;
            D_801C3BC0.unk0 = NULL;
        }
    }
    if (time < 32) {
        BattleEffectSlot *slot;
        SVECTOR offset;
        VECTOR scale;

        arg0->unk52 += rcos(time * 32) / 12;
        D_801C3B9C->pos.vy = arg0->unk54 - (rsin(time * 32) >> 1);
        arg0->unk17E0.vx = rsin(time * 256) >> 4;
        offset.vx = offset.vz = 0;
        offset.vy = (arg0->unk17DC[0] + arg0->unk17DC[1]) >> 1;
        scale.vx = scale.vy = scale.vz = ONE;
        slot = D_801C3B9C;
        do {
            if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
                func_801A7424(slot, &arg0->unk17E0, &offset, &scale);
                slot->flags |= BATTLE_SLOT_FLAG_UNK04;
            }
            slot = slot->unk08C;
        } while (slot != D_801C3B9C && slot != NULL);
    } else if (time == 32) {
        BattleEffectSlot *slot;

        slot = D_801C3B9C;
        do {
            if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
                slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
            }
            slot = slot->unk08C;
        } while (slot != D_801C3B9C && slot != NULL);
    }
    time = arg0->unkC - 103;
    if (time < 18) {
        SVECTOR fist;

        if (time == 0) {
            effectPoseInit(&D_801B7134, arg0->unk4DC, 0x160);
        }
        if (time < 10) {
            effectMatrixSetRotX(-0x200, &req.unk0);
            req.unk28 = 0;
        } else {
            effectMatrixSetRotX(-0x400, &req.unk0);
            req.unk28 = (time - 10) << 9;
        }
        func_800B3960(D_801C3B98, 20, 0, &fist);
        req.unk0.t[0] = fist.vx;
        req.unk0.t[1] = fist.vy;
        req.unk0.t[2] = fist.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk20 = D_801AAAE0;
        req.unk26 = time * 32;
        req.unk24 = -0x80;
        req.unk2C = D_801C3C24->unk2CD8;
        effectPoseWalk(arg0->unk58, func_801A5FDC, (EffectDrawRequest *)&req);
        effectPoseWalk(arg0->unk4DC, func_801A5FDC, (EffectDrawRequest *)&req);
        if (time < 10) {
            D_801C3B98->pos.vy += 1254;
            D_801C3B9C->pos.vy += 1254;
            D_801C3B98->pos.vz -= 500;
            D_801C3B9C->pos.vz -= 500;
        }
        if (time == 9) {
            D_801C3C18.vz = arg0->unk38.vz;
        }
    }
    time = arg0->unkC - 113;
    if (time < 25) {
        BattleEffectSlot *slot;
        VECTOR scale;
        s32 angle = (time << 12) / 24;
        u32 flash;
        s32 level;
        s32 fade;
        s32 fade2;
        s32 fade3;

        if (time == 0) {
            effectPoseInit(&D_801B00A8, arg0->unk63C, 0xA8);
            effectPoseInit(&D_801B9340, arg0->unk6E4, 0x684);
            D_801C3B9C->pos.vy = arg0->unk17E8.vy - arg0->unk17DC[0];
            *(SVECTOR *)&D_801C3B98->unkC = arg0->unk48;
            D_801C3B98->pos.vy = arg0->unk17DC[1] - arg0->unk17DC[0];
            D_801C3B98->pos.vx = arg0->unk38.vx;
            D_801C3B98->pos.vz = arg0->unk38.vz;
        }
        flash = time - 1;
        if (flash < 2) {
            D_801C3B8C = (s32)func_801A76E4(flash, 128, 128, 128, 0, 1, 1, (POLY_F4 *)D_801C3B8C);
        }
        if (time < 4) {
            func_801A7F18(16, arg0->unk38.vx, 0, arg0->unk38.vz, 5, 15, arg0->unk50 >> 1, arg0->unk50 >> 1, 1000, 1000);
            func_801A79C8(8, arg0->unk38.vx, -(rand() & 0x3FF), arg0->unk38.vz, arg0->unk50 >> 1, arg0->unk50 >> 1, 2000, 2000);
        }
        scale.vx = scale.vz = ONE;
        level = ONE - rsin(angle >> 1);
        fade = (level * level) >> 12;
        fade2 = (fade * fade) >> 12;
        fade3 = fade2 * fade2;
        scale.vy = (fade3 >> 13) + (fade3 >> 14) + 0x400;
        D_801C3B9C->pos.vy = arg0->unk17E8.vy - arg0->unk17DC[0] * scale.vy / ONE;
        slot = D_801C3B9C;
        do {
            if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
                func_801A7424(slot, &D_801C3C08, &D_801C3C08, &scale);
                slot->flags |= BATTLE_SLOT_FLAG_UNK04;
            }
            slot = slot->unk08C;
        } while (slot != D_801C3B9C && slot != NULL);
        if (time < 12) {
            D_801C3B98->pos.vy = (arg0->unk17DC[1] - arg0->unk17DC[0]) * scale.vy / ONE;
            effectMatrixSetRotY(0, &req.unk0);
            req.unk0.t[0] = D_801C3B98->pos.vx;
            req.unk0.t[1] = D_801C3B98->pos.vy;
            req.unk0.t[2] = D_801C3B98->pos.vz + 500;
            CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
            req.unk24 = 0;
            req.unk28 = 0;
            req.unk2C = D_801C3C24->unk2CD8;
            req.unk20 = D_801AAAE4;
            effectPoseWalk(arg0->unk63C, func_801A5FDC, (EffectDrawRequest *)&req);
        }
        req.unk0.m[0][0] = req.unk0.m[1][1] = req.unk0.m[2][2] = arg0->unk50;
        req.unk0.m[0][1] = req.unk0.m[0][2] = req.unk0.m[1][0] = req.unk0.m[1][2] = req.unk0.m[2][0] = req.unk0.m[2][1] = 0;
        req.unk0.t[0] = arg0->unk38.vx;
        req.unk0.t[1] = 0;
        req.unk0.t[2] = arg0->unk38.vz;
        req.unk2C = D_801C3C24->unk2CD8;
        req.unk24 = 0;
        req.unk28 = 0;
        req.unk20 = D_801AAAE8;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        effectPoseWalk(arg0->unk6E4, func_801A5FDC, (EffectDrawRequest *)&req);
        if (time >= 13 && time < 18) {
            s32 step = 17 - time;

            if (time == 14) {
                D_801C3B98->facing = arg0->unk48.vy;
            }
            step <<= 8;
            D_801C3B98->pos.vy = arg0->unk40.vy - step;
            step += 3000;
            D_801C3B98->pos.vx = arg0->unk40.vx - step * rsin(arg0->unk48.vy) / ONE;
            D_801C3B98->pos.vz = arg0->unk40.vz - step * rcos(arg0->unk48.vy) / ONE;
        } else if (time == 18) {
            D_801C3B98->pos = arg0->unk40;
        }
    } else if (time == 25) {
        BattleEffectSlot *slot;

        slot = D_801C3B9C;
        do {
            if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
                slot->flags &= ~(BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08);
            }
            slot = slot->unk08C;
        } while (slot != D_801C3B9C && slot != NULL);
        func_800BFE1C(D_801C3B94->anims->parts);
    }
    time = arg0->unkC - 29;
    if (time < 96) {
        if (time < 12) {
            D_801C3C00 = (time << 12) / 12 + 170;
        } else if (time >= 84) {
            D_801C3C00 = ((95 - time) << 12) / 12 + 170;
        } else {
            D_801C3C00 = ONE;
        }
        D_801C3C00 = ((D_801C3C00 * 1396) >> 12) + 2700;
    }
    time = arg0->unkC - 41;
    if (time < 72) {
        if (time == 0) {
            effectPoseInit(&D_801BFF2C, arg0->unkD68, 0xEC);
        }
        effectMatrixSetRotY(0, &req.unk0);
        req.unk0.t[0] = arg0->unk30.vx;
        req.unk0.t[1] = arg0->unk52 - 14976;
        req.unk0.t[2] = arg0->unk30.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        effectMatrixSetRotY(0, &req.unk0);
        req.unk0.m[0][1] += req.unk0.m[0][1] / 8;
        req.unk0.m[1][1] += req.unk0.m[1][1] / 8;
        req.unk0.m[2][1] += req.unk0.m[2][1] / 8;
        req.unk20 = D_801AAAE4;
        req.unk24 = -0x200;
        req.unk2C = D_801C3C24->unk2CD8;
        if (time < 12) {
            req.unk28 = ((12 - time) << 12) / 12 + 170;
        } else if (time >= 60) {
            req.unk28 = ((time - 60) << 12) / 12 + 170;
        } else {
            req.unk28 = 0;
        }
        effectPoseWalk(arg0->unkD68, func_801A5FDC, (EffectDrawRequest *)&req);
    }
    if ((arg0->unkC >= 1 && arg0->unkC < 13) || (arg0->unkC >= 124 && arg0->unkC < 131) || (arg0->unkC >= 24 && arg0->unkC < 71)) {
        func_801A3EA4(D_801C3B98, &arg0->unkE54);
    }
    if ((arg0->unkC >= 0 && arg0->unkC < 11) || (arg0->unkC >= 123 && arg0->unkC < 129) || (arg0->unkC >= 23 && arg0->unkC < 36)) {
        func_801A0CC4(D_801C3B98, &arg0->unkE54);
    }
    if (arg0->unkC == 0) {
        func_800C4764(D_801AAAF0, 0, 128);
    }
    if (arg0->unkC == 0) {
        func_800BD594();
        D_800FA500 = 288;
        D_800F02A0 = 0;
        D_800E3D78.vx = D_801C3C10.vx - 136;
        D_800E3D78.vy = -542;
        D_800E3D78.vz = D_801C3C10.vz - 208;
        D_800E3D70.vx = D_801C3C10.vx - 624;
        D_800E3D70.vy = -688;
        D_800E3D70.vz = D_801C3C10.vz - 1872;
    }
    if (arg0->unkC == 8) {
        D_800E3D78.vx = D_801C3C18.vx - 45;
        D_800E3D78.vy = -483;
        D_800E3D78.vz = D_801C3C18.vz + 458;
        D_800E3D70.vx = D_801C3C18.vx + 1003;
        D_800E3D70.vy = -585;
        D_800E3D70.vz = D_801C3C18.vz + 2515;
    }
    if (arg0->unkC == 16) {
        D_800E3D78.vx = D_801C3C18.vx - 98;
        D_800E3D78.vy = -890;
        D_800E3D78.vz = D_801C3C18.vz - 153;
        D_800E3D70.vx = D_801C3C18.vx + 2508;
        D_800E3D70.vy = -1315;
        D_800E3D70.vz = D_801C3C18.vz + 433;
    }
    time = arg0->unkC - 22;
    if (time < 48) {
        func_801A8364_arg0 cameraA;
        func_801A8364_arg0 cameraB;
        s32 weight = (time << 12) / 47;

        cameraA.unk0.unk0 = D_801C3C18.vx + 193;
        cameraA.unk0.unk2 = D_801C3C18.vy - 3119;
        cameraA.unk0.unk4 = D_801C3C18.vz - 401;
        cameraA.unk6.unk0 = D_801C3C18.vx + 978;
        cameraA.unk6.unk2 = D_801C3C18.vy - 2440;
        cameraA.unk6.unk4 = D_801C3C18.vz - 249;
        cameraB.unk0.unk0 = D_801C3C18.vx + 29;
        cameraB.unk0.unk2 = D_801C3C18.vy - 9236;
        cameraB.unk0.unk4 = D_801C3C18.vz - 658;
        cameraB.unk6.unk0 = D_801C3C18.vx + 2995;
        cameraB.unk6.unk2 = D_801C3C18.vy - 4892;
        cameraB.unk6.unk4 = D_801C3C18.vz + 63;
        func_801A8364(&cameraA, &cameraB, weight);
    }
    time = arg0->unkC - 70;
    if (time < 32) {
        func_801A8364_arg0 cameraA;
        func_801A8364_arg0 cameraB;

        cameraA.unk0.unk0 = D_801C3C18.vx - 25;
        cameraA.unk0.unk2 = D_801C3C20 - 15242;
        cameraA.unk0.unk4 = D_801C3C18.vz + 5076;
        cameraA.unk6.unk0 = D_801C3C18.vx - 129;
        cameraA.unk6.unk2 = D_801C3C20 - 15046;
        cameraA.unk6.unk4 = D_801C3C18.vz + 7104;
        cameraB.unk0.unk0 = D_801C3C18.vx + 66;
        cameraB.unk0.unk2 = D_801C3C20 - 14621;
        cameraB.unk0.unk4 = D_801C3C18.vz + 4559;
        cameraB.unk6.unk0 = D_801C3C18.vx + 5394;
        cameraB.unk6.unk2 = D_801C3C20 - 14408;
        cameraB.unk6.unk4 = D_801C3C18.vz + 4780;
        func_801A8364(&cameraA, &cameraB, (time << 12) / 31);
    }
    time = arg0->unkC - 102;
    if (time < 10) {
        func_801A8364_arg0 cameraA;
        func_801A8364_arg0 cameraB;

        cameraA.unk0.unk0 = D_801C3C18.vx + 66;
        cameraA.unk0.unk2 = D_801C3C20 - 14621;
        cameraA.unk0.unk4 = D_801C3C18.vz + 4559;
        cameraA.unk6.unk0 = D_801C3C18.vx + 5394;
        cameraA.unk6.unk2 = D_801C3C20 - 14408;
        cameraA.unk6.unk4 = D_801C3C18.vz + 4780;
        cameraB.unk0.unk0 = D_801C3C18.vx + 18;
        cameraB.unk0.unk2 = D_801C3C20 - 2742;
        cameraB.unk0.unk4 = D_801C3C18.vz - 39;
        cameraB.unk6.unk0 = D_801C3C18.vx + 897;
        cameraB.unk6.unk2 = D_801C3C20 - 5827;
        cameraB.unk6.unk4 = D_801C3C18.vz + 4452;
        func_801A8364(&cameraA, &cameraB, (time << 12) / 9);
    }
    if (arg0->unkC == 112) {
        D_800E3D78.vx = D_801C3C18.vx + 529;
        D_800E3D78.vy = D_801C3C18.vy - 1292;
        D_800E3D78.vz = D_801C3C18.vz - 714;
        D_800E3D70.vx = D_801C3C18.vx + 2309;
        D_800E3D70.vy = D_801C3C18.vy - 1984;
        D_800E3D70.vz = D_801C3C18.vz - 2628;
    }
    arg0->unkC++;
    if (arg0->unkC >= 139) {
        func_801A7084(0x168, D_801C3C24->unk3198, 1);
        func_801A7084(0x169, D_801C3C24->unk3198, 1);
        func_801A7084(0x16A, D_801C3C24->unk3198, 0);
        func_800C6DB4(0, 0);
        return 2;
    }
    return; // the match needs the bare return: the original sets no return value here
}

void func_801A9D8C(s32 *arg0, func_801A9D8C_arg1 *arg1) {
    SVECTOR *vertex;
    s32 count;
    s16 x;
    s16 y;
    s16 z;
    s32 total;

    arg0++;
    total = *arg0;
    vertex = (SVECTOR *)(arg0 + 2);
    count = total - 1;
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
void func_801A9E84(SVECTOR *arg0, func_801A9D8C_arg1 *arg1) {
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
    func_801A9E84_entry *entry;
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
    rect.x = 0x280;
    rect.y = 0x180;
    rect.w = 0x80;
    rect.h = 0x80;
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
    effectMatrixSetRotY(0, &turn);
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
    prim = (void *)D_801C3B8C;
    D_801C3B8C += sizeof(DR_ENV);
    SetDrawEnv(prim, &D_800FA508[D_800E3F78 ^ 1]);
    AddPrim(D_800FA5E8->ot, prim);
    ReadGeomOffset(&offsetX, &offsetY);
    SetGeomOffset(rect.w / 2, rect.h / 2);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    entry = (func_801A9E84_entry *)D_800EF738;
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
        work->unk10 = D_801C3B90;
        func_800BC420(&entry[1].unk14);
        func_800BD1B4(&entry[1].unk14, &mtx);
        D_801C3B8C = func_800BB1B4(&entry[1].unk4, work, D_800FA5E8->ot, 16, D_801C3B8C);
        func_800B36B8(sizeof(func_800BB1B4_arg1));
    }
    poly = (POLY_F4 *)D_801C3B8C;
    D_801C3B8C += sizeof(POLY_F4);
    setRGB0(poly, 0, 0, 0);
    setPolyF4(poly);
    setXY4(poly, 0, 0, 0x80, 0, 0, 0x80, 0x80, 0x80);
    AddPrim(D_800FA5E8->ot, poly);
    prim = (void *)D_801C3B8C;
    D_801C3B8C += sizeof(DR_STP);
    SetDrawStp(prim, 1);
    AddPrim(D_800FA5E8->ot, prim);
    SetGeomOffset(offsetX, offsetY);
    prim = (void *)D_801C3B8C;
    D_801C3B8C += sizeof(DR_AREA);
    SetDrawArea(prim, &rect);
    AddPrim(D_800FA5E8->ot, prim);
    prim = (void *)D_801C3B8C;
    offset[1] = rect.y;
    offset[0] = rect.x;
    D_801C3B8C += sizeof(DR_OFFSET);
    SetDrawOffset(prim, offset);
    AddPrim(D_800FA5E8->ot, prim);
}
#else
INCLUDE_ASM("asm/ovl/effect_216/nonmatchings/effect_216_6F7C", func_801A9E84);
#endif

s32 func_801AA2E0(func_801AA2E0_arg0 *arg0) {
    func_801A9D8C_arg1 bounds;
    func_801A8698_arg0 *task;
    s32 *model;
    s32 first;
    s32 tasks;
    s32 i;

    if (arg0->unkF != 0) {
        D_801C3B8C = (s32)D_801C3C24->unk3198;
        D_801C3B90 = (s32)D_801C3C24->unk1D198;
        arg0->unkF = 0;
    } else {
        D_801C3B8C = (s32)D_801C3C24->unk1D198;
        D_801C3B90 = (s32)D_801C3C24->unk37198;
        arg0->unkF = 1;
    }
    D_801C3C00 = 0;
    if (arg0->unkC == 1) {
        if (arg0->unkE == 0) {
            arg0->unkE = 1;
            func_800B2A00(&D_801C3BD0, D_801C3C24, sizeof(func_801A8698_arg0), 1);
            func_800B2A00(&D_801C3BC0, D_801C3C24->unk17F0, sizeof(func_801A80F0_arg0), 8);
            func_800B2A00(&D_801C3BB0, D_801C3C24->unk2010, sizeof(func_801A5028_arg0), 64);
            func_800B2A00(&D_801C3BA0, D_801C3C24->unk2910, sizeof(func_801A7798_arg0), 32);
        }
        task = func_800B2A84(&D_801C3BD0, func_801A8698);
        if (task != NULL) {
            BattleEffectSlot *slot;

            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A8698_arg0) - sizeof(func_800B2A84_Node)) / 4);
            task->unk40 = D_801C3B98->pos;
            task->unk48 = *(SVECTOR *)&D_801C3B98->unkC;
            func_800C6DEC(D_801C3B9C, &task->unk30);
            task->unk38 = task->unk30;
            task->unk30.vy = 0;
            task->unk50 = (D_801C3B9C->unk026 >> 1) + 0x400;
            first = D_801B934C[0];
            model = D_801B934C - 3;
            func_801A9D8C((s32 *)((u8 *)model + first), &bounds);
            bounds.unk0 = (bounds.unk0 * task->unk50) >> 12;
            bounds.unk6 = (bounds.unk6 * task->unk50) >> 12;
            bounds.unk2 = (bounds.unk2 * task->unk50) >> 12;
            bounds.unk8 = (bounds.unk8 * task->unk50) >> 12;
            bounds.unk4 = (bounds.unk4 * task->unk50) >> 12;
            bounds.unkA = (bounds.unkA * task->unk50) >> 12;
            func_801A9E84(&task->unk30, &bounds);
            task->unk30.vz += (D_801C3B9C->unk026 >> 1) + (D_801C3B98->unk026 >> 1);
            D_801C3C10 = D_801C3B98->pos;
            D_801C3C18 = task->unk30;
            func_800B3B54(D_801C3B98, &task->unk10, &D_801C2794);
            func_800C2AB0(D_801C3B98, 1);
            func_801A6F7C((D_801C3C48_Struct *)D_801C3C24->unk2C90);
            D_801C3B98->flags &= ~BATTLE_SLOT_FLAG_UNK04;
            func_801A845C(D_801C3B9C, task->unk17DC);
            D_801C3C20 = task->unk17DC[1] - task->unk17DC[0] + 1249;
            task->unk17E8 = D_801C3B9C->pos;
            D_801C3B9C->pos.vy -= task->unk17DC[0];
            slot = D_801C3B9C;
            do {
                if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
                    slot->flags |= BATTLE_SLOT_FLAG_UNK08;
                }
                slot = slot->unk08C;
            } while (slot != D_801C3B9C && slot != NULL);
            func_801A0C38(&task->unkE54, 18, 1, 2, 4, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22);
        }
    }
    func_801A5D24(&D_800F02C8, &D_801C3C28);
    tasks = func_800B2B68(&D_801C3BD0);
    func_800B2B68(&D_801C3BC0);
    func_800B2B68(&D_801C3BB0);
    func_800B2B68(&D_801C3BA0);
    if (D_801C3C00 != D_801C3C04) {
        func_800C6DB4(D_801C3C00, 0);
        if (D_801C3C00 >= ONE) {
            for (i = 0; i < 4; i++) {
                D_800EF738[i].unk001_1 = 0;
            }
        } else if (D_801C3C04 >= ONE) {
            for (i = 0; i < 4; i++) {
                D_800EF738[i].unk001_1 = 1;
            }
        }
        D_801C3C04 = D_801C3C00;
    }
    if (arg0->unkE != 0 && tasks == 0) {
        func_801A70BC();
        if (func_801A71F0(1) != 0) {
            BattleEffectSlot *slot;

            D_801C3B9C->pos = D_801C3C24->unk0.unk17E8;
            slot = D_801C3B9C;
            do {
                if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
                    slot->flags &= ~BATTLE_SLOT_FLAG_UNK08;
                }
                slot = slot->unk08C;
            } while (slot != D_801C3B9C && slot != NULL);
            D_801C3B98->pos = D_801C3C24->unk0.unk40;
            *(SVECTOR *)&D_801C3B98->unkC = D_801C3C24->unk0.unk48;
            D_800FA500 = D_800F02EA;
            return 2;
        }
        return 0;
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801AA9C0(EffectAnimSet *arg0) {
    func_801AA2E0_arg0 *task;

    func_800BB084(&D_801C3C54);
    D_801C3C24 = &D_801C3C54;
    D_801C3B94 = arg0;
    D_801C3B98 = &D_800EF2D0[arg0->slot];
    D_801C3B9C = &D_800EF2D0[arg0->anims->parts->half[0].unk0];
    D_801C3B9C = func_800B36E8(D_801C3B9C);
    func_800B2A00(&D_801C3BE0, &D_801C3BF0, sizeof(D_801C3BF0), 1);
    task = func_800B2A84(&D_801C3BE0, func_801AA2E0);
    effectFillWords((s32 *)&task->unkC, 0, 1); // clears unkC to unkF as one word
    return &D_801C3BE0;
}
