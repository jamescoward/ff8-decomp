/**
 * @file effect_197.c
 * @brief Shot - Armor Shot
 */
#include "common.h"
#include "effect/effect_197.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object14.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object15.h"
#include "effect/gte_func_801ABBD8.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"

extern void *D_801E96D8;

extern func_800B2A84_List D_801E96C4;

extern func_800B2A84_List D_801E7A84;

extern EffectAnimSet *D_801E7A34;

extern u8 D_801A6770[];

void func_801A401C(void);

#define D_801EC914_COUNT 5

#define D_801EC914_JOINT_COUNT 4

extern s32 D_801ECC34;

extern MATRIX D_801ECBB4[D_801EC914_JOINT_COUNT];

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ MATRIX unk4[D_801EC914_JOINT_COUNT];
} D_801EC914_Struct; /* 0x84 */

extern D_801EC914_Struct D_801EC914[D_801EC914_COUNT];

extern s32 D_801E7A3C;

extern u32 D_801E7A20[D_801EC914_COUNT];

static void func_801A04A0(BattleEffectSlot *arg0);

static void func_801A0418(struct EffectAttachment *arg0, MATRIX *arg1);

static void func_801A0390(struct EffectAttachment *arg0, MATRIX *arg1);

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801A04A0_work;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ u8 pad20[0x4];
} D_801E88A4_Node; /* 0x24 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801E7A84_Node;

static s32 func_801A423C(D_801E7A84_Node *arg0);

extern u8 *D_801E96D4;

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801A0150_unk078;

static void func_801A0098(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801D6CE0_Node; /* 0x10 */

extern func_800B2A84_List D_801E88A4;

extern func_800B3B54_arg2 D_801A43A4;

extern struct EffectMesh D_801EACD4;

#define D_801E96DC_FLAG_1 0x1

#define D_801E96DC_FLAG_2 0x2

#define D_801E96DC_FLAG_4 0x4

extern s32 D_801E96DC;

extern s32 D_801ECC38;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801EACF4_Struct; /* 0x18 */

#define D_801EACF4_COUNT 150

extern D_801EACF4_Struct D_801EACF4[D_801EACF4_COUNT];

extern D_801EACF4_Struct D_801EBB04[D_801EACF4_COUNT];

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ VECTOR unk28;
    /** 0x38 */ VECTOR unk38;
} func_801A2444_work; /* 0x48 */

extern BattleSpriteAnim D_801DFD90;

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801E96D4 = D_801A6770;
    D_801E7A34 = arg0;
    D_801E7A3C = arg0->slot;
    func_801A401C();
    return &D_801E7A84;
}

static u32 func_801A0044(BattleEffectSlot *arg0) {
    s32 height;

    height = arg0->unk026;
    if (height > 0x1100) {
        height = 0x1100;
    }
    if (height < 0x600) {
        height = 0x600;
    }
    return height;
}

static void func_801A0074(MATRIX *arg0) {
    // The first eight elements are cleared as four packed words.
    *(s32 *)&arg0->m[0][0] = *(s32 *)&arg0->m[0][2] = *(s32 *)&arg0->m[1][1] = *(s32 *)&arg0->m[2][0] = 0;
    arg0->m[0][0] = arg0->m[1][1] = arg0->m[2][2] = ONE;
}

static void func_801A0098(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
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

static void func_801A0150(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    MATRIX mtx;

    if (arg0->unk078 != NULL) {
        func_801A0098(arg0->unk078, arg1, arg2, arg3);
        CompMatrix(&arg0->mtx, &((func_801A0150_unk078 *)arg0->unk078)->unk24, &mtx);
        ApplyMatrixLV(&mtx, arg2, arg2);
        VectorNormal(arg2, arg2);
        ApplyMatrixSV(&mtx, arg3, arg3);
        arg3->vx += mtx.t[0];
        arg3->vy += mtx.t[1];
        arg3->vz += mtx.t[2];
    }
}

static s32 func_801A021C(D_801E88A4_Node *arg0) {
    func_800C6DB4(arg0->unk18 / arg0->unkE * arg0->unkC, 0);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    return ++arg0->unkC >= arg0->unkE ? 2 : 0;
}

static s32 func_801A02CC(D_801E88A4_Node *arg0) {
    func_800C6DB4(arg0->unk18 - arg0->unk18 / arg0->unkE * arg0->unkC, 0);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC >= arg0->unkE) {
        func_800C6DB4(0, 0);
        return 2;
    }
    return 0;
}

static void func_801A0390(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        arg1[i] = joints[i].mtx;
    }
}

static void func_801A0418(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        joints[i].mtx = arg1[i];
    }
}

static void func_801A04A0(BattleEffectSlot *arg0) {
    func_801A04A0_work *work;
    struct EffectAttachment *attach;

    work = func_800B3698(sizeof(func_801A04A0_work));
    if (arg0->unk078 != NULL && !(arg0->flags & BATTLE_SLOT_FLAG_UNK200)) {
        CompMatrix(&D_800F02C8, &arg0->mtx, &work->unk0);
        work->unk20.unk18 = 320;
        work->unk20.unk1A = 216;
        work->unk20.unk14 = 0;
        work->unk20.unk16 = 0;
        attach = arg0->unk078;
        work->unk20.unk04 = (func_800BB368_out *)D_800F085C;
        work->unk20.unk10 = D_800FA4FC;
        work->unk20.unk1C.word = arg0->unk028.word;
        work->unk20.unk20 = -1;
        work->unk20.unk28 = work->unk20.unk29 = work->unk20.unk2A = arg0->unk7;
        CompMatrix(&work->unk0, &((func_801A0150_unk078 *)arg0->unk078)->unk24, &work->unk0);
        func_800BD1B4(attach, &work->unk0);
        D_800FA5F0 = func_800BB1B4(attach->mesh, &work->unk20, D_800FA5E8->ot, 4, D_800FA5F0);
    }
    func_800B36B8(sizeof(func_801A04A0_work));
}

static s32 func_801A05B8(D_801E88A4_Node *arg0) {
    u32 colour;
    s32 current;
    s32 count;
    s32 i;

    current = (s16)(arg0->unkC % D_801EC914_COUNT);
    D_801EC914[current].unk0 = 1;
    func_801A0390(D_800EF2D0[D_801E7A3C].unk078, D_801EC914[current].unk4);
    func_801A0390(D_800EF2D0[D_801E7A3C].unk078, D_801ECBB4);
    current = arg0->unkC - 1;
    colour = *(u32 *)&D_800EF2D0[D_801E7A3C].unk028;
    if (current < 0) {
        current = 0;
    } else {
        current %= D_801EC914_COUNT;
    }
    if (arg0->unkC < D_801ECC34) {
        count = D_801EC914_COUNT;
    } else {
        count = D_801EC914_COUNT - (arg0->unkC - D_801ECC34);
    }
    for (i = 0; i < count; i++) {
        if (D_801EC914[current].unk0 == 0) {
            break;
        }
        func_801A0418(D_800EF2D0[D_801E7A3C].unk078, D_801EC914[current].unk4);
        *(u32 *)&D_800EF2D0[D_801E7A3C].unk028 = D_801E7A20[i];
        current--;
        func_801A04A0(&D_800EF2D0[D_801E7A3C]);
        if (current < 0) {
            current = D_801EC914_COUNT - 1;
        }
    }
    func_801A0418(D_800EF2D0[D_801E7A3C].unk078, D_801ECBB4);
    *(u32 *)&D_800EF2D0[D_801E7A3C].unk028 = colour;
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    return ++arg0->unkC >= D_801ECC34 + D_801EC914_COUNT ? 2 : 0;
}

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A0904);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A0AC4);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A0C88);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A0DF4);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A13F8);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A16EC);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A194C);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A1B18);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A1D30);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A1EAC);

static s32 func_801A2444(D_801E88A4_Node *arg0) {
    D_801EACF4_Struct *pool;
    BattleSpritePrim *prim;
    func_801A2444_work *work;
    s32 alive;
    s32 count;
    s32 joint;
    s32 id;
    s32 i; // also holds the distance to move a sprite along its view direction, which the match needs
    s32 j;

    if (arg0->unkE & 1) {
        pool = D_801EACF4;
    } else {
        pool = D_801EBB04;
    }
    work = func_800B3698(sizeof(func_801A2444_work));
    id = arg0->unkE + 1;
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 3) {
        count = D_800EF2D0[arg0->unk1A].unk060.mesh->skeleton->count;
        for (i = 0; i < 3; i++) {
            for (j = 0; j < D_801EACF4_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801EACF4_COUNT) {
                break;
            }
            pool[j].unk0 = id;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 2560 + 0x580;
            if (count != 0) {
                joint = rand() % count;
            } else {
                joint = 0;
            }
            func_800B3960(&D_800EF2D0[arg0->unk1A], joint, rand() % 4096, &pool[j].unk8);
            pool[j].unk8.vx += rand() % 1000 - 500;
            pool[j].unk8.vy += rand() % 1000 - 500;
            pool[j].unk8.vz += rand() % 1000 - 500;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    alive = 0;
    prim->anim = &D_801DFD90;
    prim->flags = 0;
    work->unk8 = D_800F02C8;
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    i = -arg0->unk10.pad;
    for (j = 0; j < D_801EACF4_COUNT; j++) {
        if (pool[j].unk0 == id) {
            gte_ldv0(&pool[j].unk8);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(pool[j].unk6);
            prim->frame = pool[j].unk4;
            gte_stlvnl(&work->unk38);
            VectorNormal(&work->unk38, &work->unk28);
            work->unk38.vx += work->unk28.vx * i >> 12;
            work->unk38.vy += work->unk28.vy * i >> 12;
            work->unk38.vz += work->unk28.vz * i >> 12;
            gte_SetTransVector(&work->unk38);
            D_801E96D8 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801E96D8);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                pool[j].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    pool[j].unk0 = 0;
                } else {
                    alive++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_801A2444_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return alive == 0 ? 2 : 0;
}

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A2998);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A2C78);

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A3064);

static s32 func_801A3C84(D_801D6CE0_Node *arg0) {
    D_801E88A4_Node *task;

    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && !(D_801E96DC & D_801E96DC_FLAG_4)) {
        if (arg0->unkC == 0) {
            func_800C2AB0(&D_800EF2D0[D_801E7A3C], 2);
            task = func_800B2A84(&D_801E88A4, func_801A02CC);
            task->unkE = 8;
            task->unkC = 0;
            task->unk18 = 0x800;
            D_801ECC34 = D_801ECC38;
        }
        if (arg0->unkC == 6) {
            func_800C00D8(D_801E7A34->anims->parts, D_801E7A34->anims->unk010);
        }
        arg0->unkC++;
        if (arg0->unkC >= 14) {
            D_801E96DC |= D_801E96DC_FLAG_2;
            D_801E7A34->unk009 = 1;
            return 2;
        }
    }
    return 0;
}

static s32 func_801A3DC8(D_801E88A4_Node *arg0) {
    D_801E88A4_Node *task;
    s32 i;

    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        if (arg0->unkC == 0) {
            func_800B3B54(&D_800EF2D0[D_801E7A3C], &D_801EACD4, &D_801A43A4);
            func_800C2AB0(&D_800EF2D0[D_801E7A3C], 1);
            task = func_800B2A84(&D_801E88A4, func_801A021C);
            task->unkE = 8;
            task->unkC = 0;
            task->unk18 = 0x800;
            task = func_800B2A84(&D_801E88A4, func_801A05B8);
            task->unkC = 0;
            D_801ECC34 = 999999;
            for (i = 0; i < D_801EC914_COUNT; i++) {
                D_801EC914[i].unk0 = 0;
            }
        }
        arg0->unkC++;
        if (arg0->unkC >= 7) {
            D_801E96DC |= D_801E96DC_FLAG_1;
            D_801E7A34->unk009 = 1;
            return 2;
        }
    }
    return 0;
}

s32 func_801A3F38(D_801D6CE0_Node *arg0) {
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (!(D_801E96DC & D_801E96DC_FLAG_1)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        if (arg0->unkE < 9) {
            D_801E7A34->unk008 = 2;
            D_801E7A34->unk009 = 0;
            func_801A401C();
        } else {
            D_801E7A34->unk008 = 1;
            D_801E7A34->unk009 = 0;
            func_801A401C();
        }
    }
    if (D_801E7A34->unk009 == 1) {
        arg0->unkC = -1;
        arg0->unkE++;
    }
    arg0->unkC++;
    return arg0->unkE >= 10 ? 2 : 0;
}

INCLUDE_ASM("asm/ovl/effect_197/nonmatchings/effect_197", func_801A401C);

static s32 func_801A423C(D_801E7A84_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801E96D4, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

static s32 func_801A4294(D_801E7A84_Node *arg0) {
    D_801E7A84_Node *node;
    s32 shotsRunning;
    s32 running;

    D_801E96D8 = (arg0->unkC & 1) ? D_801E96D4 + 0xC000 : D_801E96D4;
    shotsRunning = func_800B2B68(&D_801E96C4);
    running = func_800B2B68(&D_801E88A4);
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        D_801ECC38++;
    }
    if (running == 0 && (D_801E96DC & D_801E96DC_FLAG_2)) {
        node = func_800B2A84(&D_801E7A84, func_801A423C);
        node->unkC = 0;
        node->unkE = 0;
    }
    arg0->unkC++;
    if (running != 0 || shotsRunning != 0 || !(D_801E96DC & D_801E96DC_FLAG_2)) {
        return 0;
    }
    return 2;
}
