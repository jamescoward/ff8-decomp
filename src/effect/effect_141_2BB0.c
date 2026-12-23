#include "common.h"
#include "effect.h"
#include "psxsdk/libc.h"

#define D_801D3014_COUNT 60
#define FUNC_801A3ED0_COUNT 40

// A slot's unk078 points at an attachment that carries its own matrix after the EffectAttachment part.
typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801A3610_unk078;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} func_801A3ED0_arg0;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x10 - 0xE];
} D_801D3014_entry;

extern s32 D_801D19AC;
extern s32 D_801D27FC;
extern D_801D3014_entry D_801D3014[D_801D3014_COUNT];

static void func_801A3558(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);
static void func_801A3610(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);
static void func_801A36DC(SVECTOR *arg0, SVECTOR *arg1, u32 arg2);
static s32 func_801A3ED0(func_801A3ED0_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_141/nonmatchings/effect_141_2BB0", func_801A2BB0);

INCLUDE_ASM("asm/ovl/effect_141/nonmatchings/effect_141_2BB0", func_801A2F44);

INCLUDE_ASM("asm/ovl/effect_141/nonmatchings/effect_141_2BB0", func_801A33D8);

static void func_801A3558(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    EffectJoint *joint;

    if (arg1 >= EFFECT_SKELETON_UNK_F0) {
        arg1 = skeleton->unk004[arg1 - EFFECT_SKELETON_UNK_F0];
    }
    joint = &joints[arg1];
    arg2->vx = arg2->vy = 0;
    arg2->vz = -ONE;
    ApplyMatrixLV(&joint->mtx, arg2, arg2);
    VectorNormal(arg2, arg2);
    arg3->vx = joint->mtx.t[0];
    arg3->vy = joint->mtx.t[1];
    arg3->vz = joint->mtx.t[2];
}

static void func_801A3610(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    MATRIX mtx;

    if (arg0->unk078 != NULL) {
        func_801A3558(arg0->unk078, arg1, arg2, arg3);
        CompMatrix(&arg0->mtx, &((func_801A3610_unk078 *)arg0->unk078)->unk24, &mtx);
        ApplyMatrixLV(&mtx, arg2, arg2);
        VectorNormal(arg2, arg2);
        ApplyMatrixSV(&mtx, arg3, arg3);
        arg3->vx += mtx.t[0];
        arg3->vy += mtx.t[1];
        arg3->vz += mtx.t[2];
    }
}

static void func_801A36DC(SVECTOR *arg0, SVECTOR *arg1, u32 arg2) {
    LINE_G2 *prim;
    s32 otz;

    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    prim = (LINE_G2 *)D_800FA5F0; // D_800FA5F0 holds the address as a word
    gte_ldv3(arg0, arg1, arg1);
    gte_rtpt();
    *(u32 *)&prim->r0 = arg2;
    *(u32 *)&prim->r1 = arg2;
    setlen(prim, 4);
    setcode(prim, 0x52); // LINE_G2 (0x50) with the semi-transparency bit
    gte_stsxy3(&prim->x0, &prim->x1, &prim->x1);
    gte_avsz3();
    gte_stotz(&otz);
    addPrim(&D_800FA5E8->ot[otz >> 2], prim);
    prim++;
    D_800FA5F0 = (s32)prim;
}

INCLUDE_ASM("asm/ovl/effect_141/nonmatchings/effect_141_2BB0", func_801A37FC);

static s32 func_801A3ED0(func_801A3ED0_arg0 *arg0) {
    s32 i;
    s32 j;
    s32 joint;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < D_801D27FC - 8) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < FUNC_801A3ED0_COUNT; j++) {
                if (D_801D3014[j].unk0 < 0) {
                    break;
                }
            }
            if (j >= FUNC_801A3ED0_COUNT) {
                break;
            }
            D_801D3014[j].unk0 = 0;
            D_801D3014[j].unk2 = rand() % 768 + 1024;
            joint = D_800EF2D0[D_801D19AC].unk060.mesh->skeleton->count;
            if (joint != 0) {
                joint = rand() % joint;
            }
            func_800B3960(&D_800EF2D0[D_801D19AC], joint, 0, &D_801D3014[j].unk4);
            D_801D3014[j].unk4.pad = rand() % 10 + 2;
            D_801D3014[j].unkC = arg0->unkE % 24;
        }
    }
    arg0->unkC++;
    arg0->unkE++;
    return (arg0->unkC >= D_801D27FC - 1) * 2;
}

INCLUDE_ASM("asm/ovl/effect_141/nonmatchings/effect_141_2BB0", func_801A4148);

INCLUDE_ASM("asm/ovl/effect_141/nonmatchings/effect_141_2BB0", func_801A44CC);

INCLUDE_ASM("asm/ovl/effect_141/nonmatchings/effect_141_2BB0", func_801A4B54);

INCLUDE_ASM("asm/ovl/effect_141/nonmatchings/effect_141_2BB0", func_801A4D1C);

INCLUDE_ASM("asm/ovl/effect_141/nonmatchings/effect_141_2BB0", func_801A5300);

INCLUDE_ASM("asm/ovl/effect_141/nonmatchings/effect_141_2BB0", func_801A5684);
