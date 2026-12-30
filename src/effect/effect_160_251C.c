#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object16.h"
#include "psxsdk/libc.h"
#include "effect/effect_160_251C.h"
#include "effect/lib/emit_common.h"
#include "psxsdk/inline_c.h"
#include "battle/bc_object12b.h"

#define D_801D0BE8_COUNT 12

extern s32 D_801D0BE8[D_801D0BE8_COUNT];

#define D_801D1B88_COUNT 32

#define D_801D1B08_COUNT 8

#define D_801D1A78_COUNT 7

extern VECTOR D_801D2658;

extern SVECTOR D_801D2648;

extern SVECTOR D_801D1C88[D_801D1B88_COUNT];

extern SVECTOR D_801D1B88[D_801D1B88_COUNT];

extern SVECTOR D_801D1B48[D_801D1B08_COUNT];

extern SVECTOR D_801D1B08[D_801D1B08_COUNT];

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
} D_801D1A78_entry;

extern D_801D1A78_entry D_801D1A78[D_801D1A78_COUNT];

typedef struct {
    /** 0x00 */ u8 pad0[0x8];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u8 pad18[0x1C - 0x18];
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ SVECTOR unk28;
    /** 0x30 */ VECTOR unk30;
} func_801A3168_work;

static void func_801A2F7C(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

#define D_801D0C48_COUNT 100

extern s32 D_801D1A74;

#define D_801A5064_COUNT 2
#define D_801A5064_SIZE 0x8000

extern u8 (*D_801D1A68)[D_801A5064_SIZE];

extern func_800B2A84_List D_801D1A58;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ u8 pad1E[0x20 - 0x1E];
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
} func_801A2BB0_arg0;

extern func_801A2BB0_arg0 D_801D0C48[D_801D0C48_COUNT];

extern func_800B2A84_List D_801D0C38;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x10 - 0xE];
} func_801A4FE8_arg0;

extern func_801A4FE8_arg0 D_801D0C28;

extern s32 D_801D0C1C;

extern EffectAnimSet *D_801D0C18;

extern u8 D_801A5064[D_801A5064_COUNT][D_801A5064_SIZE];

extern u8 D_801A03B8[];

static s32 func_801A4FE8(func_801A4FE8_arg0 *arg0);

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} func_801A46D8_arg0;

extern u8 D_801A0008[];

extern EffectMesh D_801A0388;

extern func_800B3B54_arg2 D_801A0DF0;

s32 func_801A46D8(func_801A46D8_arg0 *arg0);

#define D_801D1F68_COUNT 40

#define D_801D1D88_COUNT 40

#define D_801D0B78_COUNT 24

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
} D_801D1F68_entry;

extern D_801D1F68_entry D_801D1F68[D_801D1F68_COUNT];

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ SVECTOR unk4;
} D_801D1D88_entry;

extern D_801D1D88_entry D_801D1D88[D_801D1D88_COUNT];

extern u32 D_801D0B78[D_801D0B78_COUNT];

extern BattleSpriteAnim D_801CF354;

extern BattleSpriteAnim D_801CF230;

extern BattleSpriteAnim D_801CF084;

#define D_801D2668_UNK1C_COUNT 16

#define D_801D2668_COUNT 12

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ VECTOR unk8;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s16 unk1C[D_801D2668_UNK1C_COUNT];
    /** 0x3C */ s16 unk3C[D_801D2668_UNK1C_COUNT];
    /** 0x5C */ s16 unk5C[D_801D2668_UNK1C_COUNT];
    /** 0x7C */ s16 unk7C[D_801D2668_UNK1C_COUNT];
} D_801D2668_entry;

extern D_801D2668_entry D_801D2668[D_801D2668_COUNT];

extern s32 D_801D1A6C;

extern VECTOR D_801D0BD8;

extern s32 D_801D000C[];

extern s32 D_801D02DC[];

extern s32 D_801CF624[];

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ u8 pad10[0x1C - 0x10];
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
} func_801A3AB4_arg0;

static s32 func_801A3AB4(func_801A3AB4_arg0 *arg0);

#define FUNC_801A383C_COUNT 40

#define D_801D2288_COUNT 60

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x10 - 0xE];
} D_801D2288_entry;

extern D_801D2288_entry D_801D2288[D_801D2288_COUNT];

extern s32 D_801D1A70;

extern s32 D_801D0C20;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} func_801A383C_arg0;

#define D_801A0378_COUNT 8

#define D_801A0368_COUNT 8

extern u16 D_801A0378[D_801A0378_COUNT];

extern u16 D_801A0368[D_801A0368_COUNT];

extern s32 D_801A01F0[];

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ u8 pad1E[0x20 - 0x1E];
    /** 0x20 */ s16 unk20;
} func_801A251C_arg0;

static s32 func_801A251C(func_801A251C_arg0 *arg0);

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801A2F7C_unk078;

static void func_801A2EC4(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

static s32 func_801A251C(func_801A251C_arg0 *arg0) {
    SVECTOR rot;
    SVECTOR pos;
    MATRIX mtx;
    MATRIX turn;
    VECTOR scale;
    VECTOR from;
    VECTOR dir;
    VECTOR axis;
    BattleEffectPrim *prim;
    s32 angle;
    s32 value;
    s32 head;

    if (arg0->unkE > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unkE--;
        return 0;
    }
    func_800B3960(&D_800EF2D0[arg0->unk1A], arg0->unk18, arg0->unkC << 9, &pos);
    from.vx = 0;
    from.vy = 0;
    from.vz = -ONE;
    dir.vx = D_800E3D70.vx - pos.vx;
    dir.vy = 0;
    dir.vz = D_800E3D70.vz - pos.vz;
    VectorNormal(&dir, &dir);
    angle = func_800C6EAC(&from, &dir, &axis);
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix(&rot, &mtx);
    mtx.t[0] = 240;
    mtx.t[1] = 0;
    mtx.t[2] = 0;
    func_800C6F88(angle, &turn, &axis);
    MulMatrix2(&turn, &mtx);

    value = -(arg0->unkC << 6);
    if (axis.vy < 0) {
        value = arg0->unkC << 6;
    }
    func_800C6F88(value, &turn, &dir);
    MulMatrix2(&turn, &mtx);
    from.vx = 0;
    from.vy = -ONE;
    from.vz = 0;
    dir.vx = arg0->unk10.vx - pos.vx;
    dir.vy = arg0->unk10.vy - pos.vy;
    dir.vz = arg0->unk10.vz - pos.vz;
    value = SquareRoot0(VectorNormal(&dir, &dir));
    func_800C6F88(func_800C6EAC(&from, &dir, &axis), &turn, &axis);
    turn.t[0] = pos.vx;
    turn.t[1] = pos.vy;
    turn.t[2] = pos.vz;
    scale.vx = scale.vz = arg0->unk20;
    scale.vy = (value << 12) / 2000;
    ScaleMatrix(&turn, &scale);
    CompMatrix(&D_800F02C8, &turn, &turn);
    CompMatrix(&turn, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801A01F0;
    prim->unk08.word = 0;
    prim->depth = D_801A0378[arg0->unkC];
    prim->unk18 = D_801A0368[arg0->unk1C];
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 |
                  BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80 | BATTLE_EFFECT_PRIM_FLAG_UNK1000;
    head = D_800FA5F0;
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C++;
    if (arg0->unk1C >= D_801A0368_COUNT) {
        arg0->unk1C = 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= D_801A0378_COUNT) * 2;
}

static s32 func_801A28B0(func_801A251C_arg0 *arg0) {
    SVECTOR center;
    SVECTOR pos;
    VECTOR dir;
    func_801A251C_arg0 *task;
    s32 i;
    s32 joint;
    s32 dist;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 4 && arg0->unkC <= 8) {
        func_800C6DEC(&D_800EF2D0[arg0->unk1A], &center);

        center.vy ^= center.pad;
        center.pad ^= center.vy;
        center.vy ^= center.pad;
        for (i = 0; i < 6; i++) {
            task = func_800B2A84(D_800FB408, func_801A251C);
            task->unkC = 0;
            task->unkE = rand() % 6 + i;
            joint = D_800EF2D0[arg0->unk1A].unk060.mesh->skeleton->count;
            if (joint != 0) {
                joint = rand() % joint;
            }
            func_800B3960(&D_800EF2D0[arg0->unk1A], joint, 0, &pos);
            pos.vx += rand() % 175 - 87;
            pos.vy += rand() % 175 - 87;
            pos.vz += rand() % 175 - 87;
            if (pos.vy >= -599) {
                pos.vy -= 600;
            }
            dir.vx = pos.vx - center.vx;
            dir.vy = pos.vy - center.vy;
            dir.vz = pos.vz - center.vz;
            VectorNormal(&dir, &dir);
            dir.vx *= 4;
            dir.vz *= 4;
            VectorNormal(&dir, &dir);
            dist = rand() % 600 + 350;
            task->unk10.vx = pos.vx + (dist * dir.vx >> 12);
            task->unk10.vy = pos.vy + (dist * dir.vy >> 12);
            task->unk10.vz = pos.vz + (dist * dir.vz >> 12);
            task->unk18 = joint;
            task->unk1A = arg0->unk1A;
            task->unk1C = rand() % D_801A0368_COUNT;
            task->unk20 = rand() % 1664 + 128;
        }
    }
    if (arg0->unkC == 1) {
        func_800C744C(&D_800EF2D0[arg0->unk1A], 3);
    }
    arg0->unkC++;
    return (arg0->unkC >= 30) * 2;
}

func_800B2A84_List *func_801A2D44(EffectAnimSet *arg0) {
    func_801A4FE8_arg0 *root;
    func_801A46D8_arg0 *task;
    s32 i;

    D_801D1A68 = D_801A5064;
    D_801D0C18 = arg0;
    D_801D0C1C = arg0->anims->parts->half[0].unk0;
    D_801D0C20 = arg0->slot;
    func_800B2A00(&D_801D0C38, &D_801D0C28, sizeof(D_801D0C28), 1);
    root = func_800B2A84(&D_801D0C38, func_801A4FE8);
    root->unkC = 0;
    func_800B2A00(&D_801D1A58, D_801D0C48, sizeof(D_801D0C48[0]), D_801D0C48_COUNT);
    task = func_800B2A84(&D_801D1A58, func_801A46D8);
    task->unkC = 0;
    D_801D1A70 = 4;
    D_801D1A74 = D_801D0C18->anims->unk004 == EFFECT_ANIM_UNK004_FFFE;
    for (i = 0; i < D_801D1D88_COUNT; i++) {
        D_801D1D88[i].unk0 = -1;
    }
    for (i = 0; i < D_801D1F68_COUNT; i++) {
        D_801D1F68[i].unk0 = -1;
    }
    for (i = 0; i < D_801D2288_COUNT; i++) {
        D_801D2288[i].unk0 = -1;
    }
    func_800C3BE0(D_801A03B8);
    func_800BB084(D_801A5064);
    return &D_801D0C38;
}

static void func_801A2EC4(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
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

static void func_801A2F7C(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    MATRIX mtx;

    if (arg0->unk078 != NULL) {
        func_801A2EC4(arg0->unk078, arg1, arg2, arg3);
        CompMatrix(&arg0->mtx, &((func_801A2F7C_unk078 *)arg0->unk078)->unk24, &mtx);
        ApplyMatrixLV(&mtx, arg2, arg2);
        VectorNormal(arg2, arg2);
        ApplyMatrixSV(&mtx, arg3, arg3);
        arg3->vx += mtx.t[0];
        arg3->vy += mtx.t[1];
        arg3->vz += mtx.t[2];
    }
}

static void func_801A3048(SVECTOR *arg0, SVECTOR *arg1, u32 arg2) {
    LINE_G2 *prim;
    s32 otz;

    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    prim = (LINE_G2 *)D_800FA5F0;
    gte_ldv3(arg0, arg1, arg1);
    gte_rtpt();
    *(u32 *)&prim->r0 = arg2;
    *(u32 *)&prim->r1 = arg2;
    setlen(prim, 4);
    setcode(prim, 0x52);
    gte_stsxy3(&prim->x0, &prim->x1, &prim->x1);
    gte_avsz3();
    gte_stotz(&otz);
    addPrim(&D_800FA5E8->ot[otz >> 2], prim);
    prim++;
    D_800FA5F0 = (s32)prim;
}

static s32 func_801A3168(func_801A2BB0_arg0 *arg0) {
    func_801A3168_work *work;
    func_800C71D8_arg1 *curve;
    POLY_G4 *front;
    POLY_G4 *back;
    s32 i;
    s32 j;
    s32 count;

    work = func_800B3698(sizeof(func_801A3168_work));
    func_801A2F7C(&D_800EF2D0[D_801D0C20], 1, &work->unk30, &work->unk20);
    work->unk28.vx = work->unk20.vx + (work->unk30.vx * 666 >> 12);
    work->unk28.vy = work->unk20.vy + (work->unk30.vy * 666 >> 12);
    work->unk28.vz = work->unk20.vz + (work->unk30.vz * 666 >> 12);
    j = arg0->unkC % D_801D1A78_COUNT;
    D_801D1A78[j].unk0 = 1;
    D_801D1A78[j].unk4 = work->unk20;
    D_801D1A78[j].unkC = work->unk28;
    i = D_801D1A70 - D_801D1A78_COUNT;
    if (arg0->unkC < i) {
        count = D_801D1A78_COUNT;
    } else {
        count = D_801D1A78_COUNT - (arg0->unkC - i);
    }
    for (i = 0; i < count; i++) {
        if (D_801D1A78[j].unk0 == 0) {
            break;
        }
        D_801D1B08[i] = D_801D1A78[j].unk4;
        D_801D1B48[i] = D_801D1A78[j].unkC;
        j--;
        if (j < 0) {
            j = D_801D1A78_COUNT - 1;
        }
    }
    if (i >= 2) {
        curve = func_800B3698(sizeof(func_800C71D8_arg1));
        func_800C7134(i, D_801D1B08, curve->unk0);
        for (j = 0; j < D_801D1B88_COUNT; j++) {
            func_800C71D8(i, curve, &D_801D1B88[j], (j << 12) / (D_801D1B88_COUNT - 1));
        }
        func_800C7134(i, D_801D1B48, curve->unk0);
        for (j = 0; j < D_801D1B88_COUNT; j++) {
            func_800C71D8(i, curve, &D_801D1C88[j], (j << 12) / (D_801D1B88_COUNT - 1));
        }
        func_800B36B8(sizeof(func_800C71D8_arg1));
        D_801D2648 = D_801D1C88[1];
        D_801D2658.vx = D_801D1C88[0].vx - D_801D1C88[1].vx;
        D_801D2658.vy = D_801D1C88[0].vy - D_801D1C88[1].vy;
        D_801D2658.vz = D_801D1C88[0].vz - D_801D1C88[1].vz;
        VectorNormal(&D_801D2658, &D_801D2658);
        SetRotMatrix(&D_800F02C8);
        SetTransMatrix(&D_800F02C8);
        SetFarColor(0, 0, 0);
        front = (POLY_G4 *)D_801D1A6C; // D_801D1A6C holds the address as a word
        work->unk1C = work->unk14 = 0x3A903030;
        back = front + 1;
        for (j = 0; j < D_801D1B88_COUNT - 2; j++) {
            work->unk10 = work->unk14;
            front->tag = 8 << 24;
            gte_ldv3(&D_801D1B88[j], &D_801D1B88[j + 1], &D_801D1C88[j]);
            gte_rtpt();
            gte_stflg(&work->unkC);
            if (!(work->unkC & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
                gte_stsxy3(&front->x0, &front->x1, &front->x2);
                gte_ldv0(&D_801D1C88[j + 1]);
                gte_rtps();

                // Reusing count for the fade is needed for the match: it puts the value in the right register.
                count = (j << 12) / (D_801D1B88_COUNT - 2);
                gte_stsxy(&front->x3);
                gte_avsz4();
                gte_stotz(&work->unk8);
                gte_lddp(count);
                gte_ldrgb(&work->unk1C);
                gte_dpcs();
                gte_strgb(&work->unk14);

                // The colour words carry the primitive code, and the GTE packs each x and y into one word.
                *(u32 *)&front->r0 = *(u32 *)&front->r2 = work->unk10;
                *(u32 *)&front->r1 = *(u32 *)&front->r3 = work->unk14;
                addPrim(&D_800FA5E8->ot[work->unk8 >> 2], front);
                back->tag = 8 << 24;
                *(u32 *)&back->r0 = *(u32 *)&back->r1 = 0x3A000000;
                *(u32 *)&back->r2 = work->unk10;
                *(u32 *)&back->r3 = work->unk14;
                *(u32 *)&back->x0 = *(u32 *)&front->x0;
                *(u32 *)&back->x1 = *(u32 *)&front->x1;
                *(u32 *)&back->x2 = *(u32 *)&front->x2;
                *(u32 *)&back->x3 = *(u32 *)&front->x3;
                addPrim(&D_800FA5E8->ot[work->unk8 >> 2], back);
                front += 2;
                back += 2;
            }
        }
        D_801D1A6C = (s32)back;
    }
    func_800B36B8(sizeof(func_801A3168_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= D_801D1A70 - 1) * 2;
}

static s32 func_801A383C(func_801A383C_arg0 *arg0) {
    s32 i;
    s32 j;
    s32 joint;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < D_801D1A70 - 8) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < FUNC_801A383C_COUNT; j++) {
                if (D_801D2288[j].unk0 < 0) {
                    break;
                }
            }
            if (j >= FUNC_801A383C_COUNT) {
                break;
            }
            D_801D2288[j].unk0 = 0;
            D_801D2288[j].unk2 = rand() % 768 + 1024;
            joint = D_800EF2D0[D_801D0C20].unk060.mesh->skeleton->count;
            if (joint != 0) {
                joint = rand() % joint;
            }
            func_800B3960(&D_800EF2D0[D_801D0C20], joint, 0, &D_801D2288[j].unk4);
            D_801D2288[j].unk4.pad = rand() % 10 + 2;
            D_801D2288[j].unkC = arg0->unkE % 24;
        }
    }
    arg0->unkC++;
    arg0->unkE++;
    return (arg0->unkC >= D_801D1A70 - 1) * 2;
}

static s32 func_801A3AB4(func_801A3AB4_arg0 *arg0) {
    SVECTOR rot;
    SVECTOR offset;
    MATRIX mtx;
    MATRIX base;
    VECTOR scale;
    VECTOR axis;
    D_801D2668_entry *entry = &D_801D2668[arg0->unkE];
    BattleEffectPrim *prim;
    s32 i;
    s32 size;
    s32 head;

    func_800C6F88(func_800C6EAC(&D_801D0BD8, &entry->unk8, &axis), &base, &axis);
    base.t[0] = entry->unk0.vx;
    base.t[1] = entry->unk0.vy;
    base.t[2] = entry->unk0.vz;
    CompMatrix(&D_800F02C8, &base, &base);
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix(&rot, &mtx);
    mtx.t[0] = 0;
    mtx.t[1] = 0;
    mtx.t[2] = 0;
    scale.vx = scale.vy = arg0->unk1C;
    scale.vz = ONE;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&base, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801CF624;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 2) {
        prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
        prim->depth = (arg0->unkC - 2) * (ONE / 6);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = D_801D1A6C;
    D_801D1A6C = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    prim->dispatch = D_801D000C;
    prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02;
    for (i = 0; i < entry->unk18; i++) {
        rot.vz = entry->unk1C[i];
        RotMatrix(&rot, &mtx);
        offset.vx = offset.vz = 0;
        offset.vy = entry->unk5C[i];
        gte_ldv0(&offset);
        SetRotMatrix(&mtx);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stlvnl(mtx.t);
        size = entry->unk3C[i];
        scale.vy = size;
        scale.vx = size + (size >> 1);
        ScaleMatrix(&mtx, &scale);
        CompMatrix(&base, &mtx, &mtx);
        SetRotMatrix(&mtx);
        SetTransMatrix(&mtx);
        head = D_801D1A6C;
        D_801D1A6C = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            entry->unk5C[i] += entry->unk7C[i];
            entry->unk7C[i] -= entry->unk7C[i] >> 4;
        }
    }
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 6;
    arg0->unkC++;

    i = arg0->unkC;
    return (i >= 8) * 2;
}

static s32 func_801A3E38(func_801A4FE8_arg0 *arg0) {
    func_801A3AB4_arg0 *task;
    s32 i;
    s32 j;
    s32 k;
    s32 time;
    s32 size;
    s32 speed;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    time = 0;
    for (i = 0; i < D_800E3F48[0]; i++) {
        time += D_800E3F48[i + 1];
        if (arg0->unkC == time - D_801D0BE8[i]) {
            task = func_800B2A84(&D_801D1A58, func_801A3AB4);
            task->unkC = 0;
            task->unkE = i;
            task->unk1C = task->unk1E = rand() % 640 + 1024;
            D_801D2668[i].unk0 = D_801D2648;
            D_801D2668[i].unk8 = D_801D2658;
            D_801D2668[i].unk18 = D_801D2668_UNK1C_COUNT;
            for (j = 0; j < D_801D2668[i].unk18; j++) {
                D_801D2668[i].unk1C[j] = rand() % 4096;
                size = rand();
                size = size % 2048 + 2048;
                D_801D2668[i].unk3C[j] = size;
                D_801D2668[i].unk5C[j] = (size * 1000 - 300) >> 12;
                D_801D2668[i].unk7C[j] = rand() % 200 + 120;
            }
            for (j = 0; j < 3; j++) {
                for (k = 0; k < D_801D1D88_COUNT; k++) {
                    if (D_801D1D88[k].unk0 < 0) {
                        break;
                    }
                }
                if (k >= D_801D1D88_COUNT) {
                    break;
                }
                D_801D1D88[k].unk0 = 0;
                D_801D1D88[k].unk2 = rand() % 1536 + 2560;
                D_801D1D88[k].unk4 = D_801D2648;
                D_801D1D88[k].unk4.vx += rand() % 350 - 175;
                D_801D1D88[k].unk4.vy += rand() % 350 - 175;
                D_801D1D88[k].unk4.vz += rand() % 350 - 175;
            }
            for (j = 0; j < 12; j++) {
                for (k = 0; k < D_801D1F68_COUNT; k++) {
                    if (D_801D1F68[k].unk0 < 0) {
                        break;
                    }
                }
                if (k >= D_801D1F68_COUNT) {
                    break;
                }
                D_801D1F68[k].unk0 = 0;
                D_801D1F68[k].unk2 = rand() % 2048 + 3072;
                D_801D1F68[k].unk4 = D_801D2648;
                speed = rand() % 200 + 140;
                D_801D1F68[k].unkC.vx = (speed * D_801D2658.vx >> 12) + (rand() % 200 - 100);
                D_801D1F68[k].unkC.vy = (speed * D_801D2658.vy >> 12) + (rand() % 200 - 100);
                D_801D1F68[k].unkC.vz = (speed * D_801D2658.vz >> 12) + (rand() % 200 - 100);
                if (i == 3) {
                    D_801D1F68[k].unkC.vx = -D_801D1F68[k].unkC.vx;
                    D_801D1F68[k].unkC.vy = -D_801D1F68[k].unkC.vy;
                    D_801D1F68[k].unkC.vz = -D_801D1F68[k].unkC.vz;
                }
            }
        }
    }
    arg0->unkC++;
    return (arg0->unkC >= D_801D1A70 - 1) * 2;
}

static s32 func_801A44C0(func_801A2BB0_arg0 *arg0) {
    SVECTOR rot;
    MATRIX mtx;
    VECTOR scale;
    BattleEffectPrim *prim;
    s32 head;

    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrix(&rot, &mtx);
    mtx.t[0] = arg0->unk10.vx;
    mtx.t[1] = arg0->unk10.vy;
    mtx.t[2] = arg0->unk10.vz;
    scale.vx = scale.vz = 6144;
    scale.vy = arg0->unk20;
    ScaleMatrix(&mtx, &scale);
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = -850;
    ApplyMatrixSV(&D_800EF2D0[D_801D0C20].mtx, &rot, &rot);
    mtx.t[0] += rot.vx;
    mtx.t[1] += rot.vy;
    mtx.t[2] += rot.vz;
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801D02DC;
    prim->flags = 0;
    if (arg0->unkC >= 6) {
        prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
        prim->depth = (arg0->unkC - 6) * (ONE / 6);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = D_801D1A6C;
    D_801D1A6C = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk20 += arg0->unk22;
    arg0->unk22 -= arg0->unk22 >> 2;
    arg0->unkC++;
    return (arg0->unkC >= 12) * 2;
}

s32 func_801A46D8(func_801A46D8_arg0 *arg0) {
    MATRIX unused; // never used, but the stack frame only matches the original with it
    u32 colour;
    func_801A4FE8_arg0 *root;
    func_801A2BB0_arg0 *spawned;
    func_801A2BB0_arg0 *hit;
    s32 i;
    s32 level;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        arg0->unkE = D_800EF2D0[D_801D0C20].flags & BATTLE_SLOT_FLAG_UNK800;
        D_800EF2D0[D_801D0C20].flags |= BATTLE_SLOT_FLAG_UNK800;
    }
    if (arg0->unkC == 1) {
        func_800B3B54(&D_800EF2D0[D_801D0C20], &D_801A0388, &D_801A0DF0);
        i = 1;
        if (D_801D1A74 != 0) {
            i = 2;
        }
        func_800C2AB0(&D_800EF2D0[D_801D0C20], i);
    }
    if (arg0->unkC == 2) {
        D_801D1A70 = 0;
        for (i = 1; i <= D_800E3F48[0] + 1; i++) {
            D_801D1A70 += D_800E3F48[i];
        }
    }
    if (arg0->unkC == 2) {
        hit = func_800B2A84(&D_801D1A58, func_801A3168);
        hit->unkC = 0;
        for (i = 0; i < D_801D1A78_COUNT; i++) {
            D_801D1A78[i].unk0 = 0;
        }
        spawned = func_800B2A84(&D_801D1A58, func_801A383C);
        spawned->unkC = 0;
        spawned->unkE = rand() % 24;
        root = func_800B2A84(&D_801D1A58, func_801A3E38);
        root->unkC = 0;
    }
    if (D_801D1A74 != 0 && arg0->unkC == D_801D1A70) {
        hit = func_800B2A84((func_800B2A84_List *)D_800FB408, func_801A28B0);
        hit->unkC = 0;
        hit->unk1A = D_801D0C20;
    }
    if (arg0->unkC == 45) {
        spawned = func_800B2A84(&D_801D1A58, func_801A44C0);
        spawned->unkC = 0;
        spawned->unk10.vx = D_801D2648.vx;
        spawned->unk10.vy = 0;
        spawned->unk10.vz = D_801D2648.vz;
        spawned->unk18 = D_800EF2D0[D_801D0C20].facing;
        spawned->unk20 = ONE;
        spawned->unk22 = ONE / 5;
    }
    level = arg0->unkC;
    if (level < 17) {
        func_800C6DB4(level << 7, 0);
    } else if (level >= D_801D1A70 - 8 && level >= 5 && D_801D1A74 == 0) {
        func_800C6DB4(0x800 - ((level - (D_801D1A70 - 8)) << 8), 0);
    }
    level = arg0->unkC;
    if (level < 9) {
        gte_SetFarColor(240, 96, 64);
        level <<= 9;
        colour = *(u32 *)&D_800E3D10; // the four colour bytes are read as a word
        gte_ldrgb(&colour);
        gte_lddp(level);
        gte_dpcs();
        gte_strgb(&D_800EF2D0[D_801D0C20].unk028.cv);
    } else if (level >= D_801D1A70 - 8 && level >= 5) {
        gte_SetFarColor(240, 96, 64);
        level = ONE - ((level - (D_801D1A70 - 8)) << 9);
        colour = *(u32 *)&D_800E3D10;
        gte_ldrgb(&colour);
        gte_lddp(level);
        gte_dpcs();
        gte_strgb(&D_800EF2D0[D_801D0C20].unk028.cv);
    }
    if (arg0->unkC == 1) {
        func_800C4764(D_801A0008, 0x8000, 128);
    }
    arg0->unkC++;
    if (arg0->unkC <= D_801D1A70) {
        return 0;
    }
    if (D_801D1A74 == 0) {
        func_800C6DB4(0, 0);
    }
    D_800EF2D0[D_801D0C20].unk028.cv = D_800E3D10;
    D_800EF2D0[D_801D0C20].flags &= ~BATTLE_SLOT_FLAG_UNK800;
    D_800EF2D0[D_801D0C20].flags |= arg0->unkE;
    return 2;
}

static void func_801A4C64(void) {
    BattleSpritePrim *prim;
    s32 i;
    s16 scale;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801CF084;
    prim->flags = 0;
    for (i = 0; i < D_801D1D88_COUNT; i++) {
        if (D_801D1D88[i].unk0 >= 0) {
            prim->frame = D_801D1D88[i].unk0;
            scale = D_801D1D88[i].unk2;
            func_800C96E4(&D_801D1D88[i].unk4, scale, -(scale >> 4));
            D_801D1A6C = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801D1A6C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D1D88[i].unk0++;
                if ((s16)prim->nextOffset < 0) {
                    D_801D1D88[i].unk0 = -1;
                }
            }
        }
    }
    prim->anim = &D_801CF354;
    for (i = 0; i < D_801D1F68_COUNT; i++) {
        if (D_801D1F68[i].unk0 >= 0) {
            prim->frame = D_801D1F68[i].unk0;
            scale = D_801D1F68[i].unk2;
            func_800C96E4(&D_801D1F68[i].unk4, scale, -(scale >> 4));
            D_801D1A6C = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801D1A6C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D1F68[i].unk0++;
                if ((s16)prim->nextOffset < 0) {
                    D_801D1F68[i].unk0 = -1;
                } else {
                    D_801D1F68[i].unk2 -= D_801D1F68[i].unk2 >> 5;
                    D_801D1F68[i].unk4.vx += D_801D1F68[i].unkC.vx;
                    D_801D1F68[i].unk4.vy += D_801D1F68[i].unkC.vy;
                    D_801D1F68[i].unk4.vz += D_801D1F68[i].unkC.vz;
                    D_801D1F68[i].unkC.vx -= D_801D1F68[i].unkC.vx >> 3;
                    D_801D1F68[i].unkC.vy -= D_801D1F68[i].unkC.vy >> 3;
                    D_801D1F68[i].unkC.vz -= D_801D1F68[i].unkC.vz >> 3;
                }
            }
        }
    }
    prim->anim = &D_801CF230;
    prim->flags = BATTLE_SPRITE_FLAG_COLOUR;
    for (i = 0; i < D_801D2288_COUNT; i++) {
        if (D_801D2288[i].unk0 >= 0) {
            prim->frame = D_801D2288[i].unk0;

            *(u32 *)&prim->colour = D_801D0B78[D_801D2288[i].unkC];
            scale = D_801D2288[i].unk2;
            func_800C96E4(&D_801D2288[i].unk4, scale, -(scale >> 4));
            D_801D1A6C = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801D1A6C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D2288[i].unk0++;
                if ((s16)prim->nextOffset < 0) {
                    D_801D2288[i].unk0 = -1;
                } else {
                    D_801D2288[i].unk4.vy += D_801D2288[i].unk4.pad;
                    D_801D2288[i].unkC++;
                    if (D_801D2288[i].unkC >= D_801D0B78_COUNT) {
                        D_801D2288[i].unkC = 0;
                    }
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
}

static s32 func_801A4FE8(func_801A4FE8_arg0 *arg0) {
    s32 count;

    D_801D1A6C = (s32)((arg0->unkC & 1) ? D_801D1A68[1] : D_801D1A68[0]); // D_801D1A6C holds the address as a word
    count = func_800B2B68(&D_801D1A58);
    func_801A4C64();
    arg0->unkC++;
    return count == 0 ? 2 : 0;
}
