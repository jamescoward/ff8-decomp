#include "common.h"
#include "effect.h"
#include "battle/bc_object14.h"
#include "battle/bc_object16.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object15.h"
#include "effect/effect_161.h"
#include "effect/lib/emit_common.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"

#define D_801D7548_UNK1C_COUNT 16

#define D_801D7548_COUNT 12

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ VECTOR unk8;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s16 unk1C[D_801D7548_UNK1C_COUNT];
    /** 0x3C */ s16 unk3C[D_801D7548_UNK1C_COUNT];
    /** 0x5C */ s16 unk5C[D_801D7548_UNK1C_COUNT];
    /** 0x7C */ s16 unk7C[D_801D7548_UNK1C_COUNT];
} D_801D7548_entry;

extern D_801D7548_entry D_801D7548[D_801D7548_COUNT];

extern void *D_801D63CC;

extern VECTOR D_801D5538;

extern s32 D_801D4CCC[];

extern s32 D_801D42E4[];

#define D_801A9B78_UNK_SIZE 0x8000

extern u8 (*D_801D63C8)[D_801A9B78_UNK_SIZE];

extern func_800B2A84_List D_801D63B8;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ u8 pad10[0x1C - 0x10];
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
} func_801A7D94_arg0;

#define FUNC_801A7B1C_COUNT 40

#define D_801D7168_COUNT 60

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x10 - 0xE];
} D_801D7168_entry;

extern D_801D7168_entry D_801D7168[D_801D7168_COUNT];

extern s32 D_801D63D0;

extern s32 D_801D5580;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} func_801A7B1C_arg0;

#define D_801A0664_COUNT 8

#define D_801A0654_COUNT 8

extern u16 D_801A0664[D_801A0664_COUNT];

extern u16 D_801A0654[D_801A0654_COUNT];

extern s32 D_801A04DC[];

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
} func_801A67B0_arg0;

static s32 func_801A67B0(func_801A67B0_arg0 *arg0);

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801A7258_unk078;

static void func_801A71A0(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4; // byte offset of a func_800B3B54_arg2, from the start of this struct
    /** 0x08 */ s32 unk8; // byte offset of another func_800B3B54_arg2, from the start of this struct
} func_801A8A68_arg3;

static void func_801A8A68(BattleEffectSlot *arg0, BattleEffectSlot *arg1, EffectMesh *arg2, func_801A8A68_arg3 *arg3, s32 arg4);

#define D_801D68C8_COUNT 40
#define D_801D66E8_COUNT 40
#define D_801D55A8_COUNT 100
#define D_801D6BE8_COUNT 40
#define D_801D6F08_COUNT 30
#define D_801D54D8_COUNT 24
#define D_801A9B78_COUNT 2
#define D_801D64E8_COUNT 32
#define D_801D63D8_COUNT 7
#define D_801D6468_COUNT 8
#define D_801D5548_COUNT 12

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x10 - 0xE];
} func_801A9AFC_arg0;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ SVECTOR unk4;
} D_801D66E8_entry;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
} D_801D68C8_entry;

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
} func_801A7444_work;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
} D_801D63D8_entry;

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
} D_801D63B8_Node;

extern u32 D_801D54D8[D_801D54D8_COUNT];
extern BattleSpriteAnim D_801D3B98;
extern BattleSpriteAnim D_801D3D44;
extern BattleSpriteAnim D_801D3EF0;
extern BattleSpriteAnim D_801D4014;
extern EffectMesh D_801A0674;
extern func_801A8A68_arg3 D_801A0AF8;
extern u8 D_801A0008[];
extern u8 D_801A06A4[];
extern u8 D_801A9B78[D_801A9B78_COUNT][D_801A9B78_UNK_SIZE];
extern s32 D_801D4F9C[];
extern s32 D_801D5548[D_801D5548_COUNT];
extern EffectAnimSet *D_801D5578;
extern s32 D_801D557C;
extern func_801A9AFC_arg0 D_801D5588;
extern func_800B2A84_List D_801D5598;
extern D_801D63B8_Node D_801D55A8[D_801D55A8_COUNT];
extern s32 D_801D63D4;
extern D_801D63D8_entry D_801D63D8[D_801D63D8_COUNT];
extern SVECTOR D_801D6468[D_801D6468_COUNT];
extern SVECTOR D_801D64A8[D_801D6468_COUNT];
extern SVECTOR D_801D64E8[D_801D64E8_COUNT];
extern SVECTOR D_801D65E8[D_801D64E8_COUNT];
extern D_801D66E8_entry D_801D66E8[D_801D66E8_COUNT];
extern D_801D68C8_entry D_801D68C8[D_801D68C8_COUNT];
extern D_801D68C8_entry D_801D6BE8[D_801D6BE8_COUNT];
extern D_801D68C8_entry D_801D6F08[D_801D6F08_COUNT];
extern SVECTOR D_801D7528;
extern VECTOR D_801D7538;

static s32 func_801A9AFC(func_801A9AFC_arg0 *arg0);

static s32 func_801A7444(D_801D63B8_Node *arg0);
static s32 func_801A8118(func_801A9AFC_arg0 *arg0);
static s32 func_801A8764(D_801D63B8_Node *arg0);
static void func_801A8920(BattleEffectSlot *arg0);
static s32 func_801A8AEC(D_801D63B8_Node *arg0);
static void func_801A94F4(void);

static s32 func_801A67B0(func_801A67B0_arg0 *arg0) {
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
    prim->dispatch = D_801A04DC;
    prim->unk08.word = 0;
    prim->depth = D_801A0664[arg0->unkC];
    prim->unk18 = D_801A0654[arg0->unk1C];
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 |
                  BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80 | BATTLE_EFFECT_PRIM_FLAG_UNK1000;
    head = D_800FA5F0;
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C++;
    if (arg0->unk1C >= D_801A0654_COUNT) {
        arg0->unk1C = 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= D_801A0664_COUNT) * 2;
}

static s32 func_801A6B44(func_801A67B0_arg0 *arg0) {
    SVECTOR center;
    SVECTOR pos;
    VECTOR dir;
    func_801A67B0_arg0 *task;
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
            task = func_800B2A84(D_800FB408, func_801A67B0);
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
            task->unk1C = rand() % D_801A0654_COUNT;
            task->unk20 = rand() % 1664 + 128;
        }
    }
    if (arg0->unkC == 1) {
        func_800C744C(&D_800EF2D0[arg0->unk1A], 3);
    }
    arg0->unkC++;
    return (arg0->unkC >= 30) * 2;
}

func_800B2A84_List *func_801A6FD8(EffectAnimSet *arg0) {
    func_801A9AFC_arg0 *root;
    D_801D63B8_Node *task;
    s32 i;

    D_801D63C8 = D_801A9B78;
    D_801D5578 = arg0;
    D_801D557C = arg0->anims->parts->half[0].unk0;
    D_801D5580 = arg0->slot;
    func_800B2A00(&D_801D5598, &D_801D5588, sizeof(D_801D5588), 1);
    root = func_800B2A84(&D_801D5598, func_801A9AFC);
    root->unkC = 0;
    func_800B2A00(&D_801D63B8, D_801D55A8, sizeof(D_801D55A8[0]), D_801D55A8_COUNT);
    task = func_800B2A84(&D_801D63B8, func_801A8AEC);
    task->unkC = 0;
    D_801D63D0 = 4;
    D_801D63D4 = D_801D5578->anims->unk004 == EFFECT_ANIM_UNK004_FFFE;
    for (i = 0; i < D_801D66E8_COUNT; i++) {
        D_801D66E8[i].unk0 = -1;
    }
    for (i = 0; i < D_801D68C8_COUNT; i++) {
        D_801D68C8[i].unk0 = -1;
    }
    for (i = 0; i < D_801D6BE8_COUNT; i++) {
        D_801D6BE8[i].unk0 = -1;
    }
    for (i = 0; i < D_801D6F08_COUNT; i++) {
        D_801D6F08[i].unk0 = -1;
    }
    for (i = 0; i < D_801D7168_COUNT; i++) {
        D_801D7168[i].unk0 = -1;
    }
    func_800C3BE0(D_801A06A4);
    func_800BB084(D_801A9B78);
    return &D_801D5598;
}

static void func_801A71A0(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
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

static void func_801A7258(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    MATRIX mtx;

    if (arg0->unk078 != NULL) {
        func_801A71A0(arg0->unk078, arg1, arg2, arg3);
        CompMatrix(&arg0->mtx, &((func_801A7258_unk078 *)arg0->unk078)->unk24, &mtx);
        ApplyMatrixLV(&mtx, arg2, arg2);
        VectorNormal(arg2, arg2);
        ApplyMatrixSV(&mtx, arg3, arg3);
        arg3->vx += mtx.t[0];
        arg3->vy += mtx.t[1];
        arg3->vz += mtx.t[2];
    }
}

static void func_801A7324(SVECTOR *arg0, SVECTOR *arg1, u32 arg2) {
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

static s32 func_801A7444(D_801D63B8_Node *arg0) {
    func_801A7444_work *work;
    func_800C71D8_arg1 *curve;
    POLY_G4 *front;
    POLY_G4 *back;
    s32 i;
    s32 j;
    s32 count;

    work = func_800B3698(sizeof(func_801A7444_work));
    func_801A7258(&D_800EF2D0[D_801D5580], 1, &work->unk30, &work->unk20);
    work->unk28.vx = work->unk20.vx + (work->unk30.vx * 666 >> 12);
    work->unk28.vy = work->unk20.vy + (work->unk30.vy * 666 >> 12);
    work->unk28.vz = work->unk20.vz + (work->unk30.vz * 666 >> 12);
    j = arg0->unkC % D_801D63D8_COUNT;
    D_801D63D8[j].unk0 = 1;
    D_801D63D8[j].unk4 = work->unk20;
    D_801D63D8[j].unkC = work->unk28;
    i = D_801D63D0 - D_801D63D8_COUNT;
    if (arg0->unkC < i) {
        count = D_801D63D8_COUNT;
    } else {
        count = D_801D63D8_COUNT - (arg0->unkC - i);
    }
    for (i = 0; i < count; i++) {
        if (D_801D63D8[j].unk0 == 0) {
            break;
        }
        D_801D6468[i] = D_801D63D8[j].unk4;
        D_801D64A8[i] = D_801D63D8[j].unkC;
        j--;
        if (j < 0) {
            j = D_801D63D8_COUNT - 1;
        }
    }
    if (i >= 2) {
        curve = func_800B3698(sizeof(func_800C71D8_arg1));
        func_800C7134(i, D_801D6468, curve->unk0);
        for (j = 0; j < D_801D64E8_COUNT; j++) {
            func_800C71D8(i, curve, &D_801D64E8[j], (j << 12) / (D_801D64E8_COUNT - 1));
        }
        func_800C7134(i, D_801D64A8, curve->unk0);
        for (j = 0; j < D_801D64E8_COUNT; j++) {
            func_800C71D8(i, curve, &D_801D65E8[j], (j << 12) / (D_801D64E8_COUNT - 1));
        }
        func_800B36B8(sizeof(func_800C71D8_arg1));
        D_801D7528 = D_801D65E8[0];
        D_801D7538.vx = D_801D65E8[0].vx - D_801D65E8[1].vx;
        D_801D7538.vy = D_801D65E8[0].vy - D_801D65E8[1].vy;
        D_801D7538.vz = D_801D65E8[0].vz - D_801D65E8[1].vz;
        VectorNormal(&D_801D7538, &D_801D7538);
        SetRotMatrix(&D_800F02C8);
        SetTransMatrix(&D_800F02C8);
        SetFarColor(0, 0, 0);
        front = D_801D63CC;
        work->unk1C = work->unk14 = 0x3A903030;
        back = front + 1;
        for (j = 0; j < D_801D64E8_COUNT - 2; j++) {
            work->unk10 = work->unk14;
            front->tag = 8 << 24;
            gte_ldv3(&D_801D64E8[j], &D_801D64E8[j + 1], &D_801D65E8[j]);
            gte_rtpt();
            gte_stflg(&work->unkC);
            if (!(work->unkC & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
                gte_stsxy3(&front->x0, &front->x1, &front->x2);
                gte_ldv0(&D_801D65E8[j + 1]);
                gte_rtps();

                // Reusing count for the fade is needed for the match: it puts the value in the right register.
                count = (j << 12) / (D_801D64E8_COUNT - 2);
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
        D_801D63CC = back;
    }
    func_800B36B8(sizeof(func_801A7444_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= D_801D63D0 - 1) * 2;
}

static s32 func_801A7B1C(func_801A7B1C_arg0 *arg0) {
    s32 i;
    s32 j;
    s32 joint;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < D_801D63D0 - 8) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < FUNC_801A7B1C_COUNT; j++) {
                if (D_801D7168[j].unk0 < 0) {
                    break;
                }
            }
            if (j >= FUNC_801A7B1C_COUNT) {
                break;
            }
            D_801D7168[j].unk0 = 0;
            D_801D7168[j].unk2 = rand() % 768 + 1024;
            joint = D_800EF2D0[D_801D5580].unk060.mesh->skeleton->count;
            if (joint != 0) {
                joint = rand() % joint;
            }
            func_800B3960(&D_800EF2D0[D_801D5580], joint, 0, &D_801D7168[j].unk4);
            D_801D7168[j].unk4.pad = rand() % 10 + 2;
            D_801D7168[j].unkC = arg0->unkE % 24;
        }
    }
    arg0->unkC++;
    arg0->unkE++;
    return (arg0->unkC >= D_801D63D0 - 1) * 2;
}

static s32 func_801A7D94(func_801A7D94_arg0 *arg0) {
    SVECTOR rot;
    SVECTOR offset;
    MATRIX mtx;
    MATRIX base;
    VECTOR scale;
    VECTOR axis;
    D_801D7548_entry *entry = &D_801D7548[arg0->unkE];
    BattleEffectPrim *prim;
    s32 i;
    s32 size;
    s32 head;

    func_800C6F88(func_800C6EAC(&D_801D5538, &entry->unk8, &axis), &base, &axis);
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
    prim->dispatch = D_801D42E4;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 2) {
        prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
        prim->depth = (arg0->unkC - 2) * (ONE / 6);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = (s32)D_801D63CC; // func_800CBC68 takes and returns the address as a word
    D_801D63CC = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    prim->dispatch = D_801D4CCC;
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
        head = (s32)D_801D63CC;
        D_801D63CC = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, head);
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

static s32 func_801A8118(func_801A9AFC_arg0 *arg0) {
    D_801D63B8_Node *task;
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
        if (arg0->unkC == time - D_801D5548[i]) {
            task = func_800B2A84(&D_801D63B8, func_801A7D94);
            task->unkC = 0;
            task->unkE = i;
            task->unk1C = task->unk1E = rand() % 768 + 0x500;
            D_801D7548[i].unk0 = D_801D7528;
            D_801D7548[i].unk8 = D_801D7538;
            D_801D7548[i].unk18 = D_801D7548_UNK1C_COUNT;
            for (j = 0; j < D_801D7548[i].unk18; j++) {
                D_801D7548[i].unk1C[j] = rand() % 4096;
                k = rand() % 3072 + 0xC00;
                D_801D7548[i].unk3C[j] = k;
                D_801D7548[i].unk5C[j] = k * 1000 >> 12;
                D_801D7548[i].unk7C[j] = rand() % 200 + 120;
            }
            for (j = 0; j < 3; j++) {
                for (k = 0; k < D_801D66E8_COUNT; k++) {
                    if (D_801D66E8[k].unk0 < 0) {
                        break;
                    }
                }
                if (k >= D_801D66E8_COUNT) {
                    break;
                }
                D_801D66E8[k].unk0 = 0;
                D_801D66E8[k].unk2 = rand() % 2048 + 0xE00;
                D_801D66E8[k].unk4 = D_801D7528;
                D_801D66E8[k].unk4.vx += rand() % 700 - 350;
                D_801D66E8[k].unk4.vy += rand() % 700 - 350;
                D_801D66E8[k].unk4.vz += rand() % 700 - 350;
            }
            for (j = 0; j < 12; j++) {
                for (k = 0; k < D_801D68C8_COUNT; k++) {
                    if (D_801D68C8[k].unk0 < 0) {
                        break;
                    }
                }
                if (k >= D_801D68C8_COUNT) {
                    break;
                }
                D_801D68C8[k].unk0 = 0;
                D_801D68C8[k].unk2 = rand() % 4096 + 0x1800;
                D_801D68C8[k].unk4 = D_801D7528;
                speed = rand() % 200 + 140;
                D_801D68C8[k].unkC.vx = (speed * D_801D7538.vx >> 12) + (rand() % 200 - 100);
                D_801D68C8[k].unkC.vy = (speed * D_801D7538.vy >> 12) + (rand() % 200 - 100);
                D_801D68C8[k].unkC.vz = (speed * D_801D7538.vz >> 12) + (rand() % 200 - 100);
            }
        }
    }
    arg0->unkC++;
    return (arg0->unkC >= D_801D63D0 - 1) * 2;
}

static s32 func_801A8764(D_801D63B8_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;
    s32 head;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vz = arg0->unk1C;
    scale.vy = ONE;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801D4F9C;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02;
    if (arg0->unkC >= 4) {
        prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
        prim->depth = (arg0->unkC - 4) * (ONE / 6);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = (s32)D_801D63CC;
    D_801D63CC = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 3;
    arg0->unkC++;
    return (arg0->unkC >= 10) * 2;
}

static void func_801A8920(BattleEffectSlot *arg0) {
    MATRIX mtx;
    VECTOR dir;
    SVECTOR unused[6]; // the original's stack frame has room for it
    EffectSkeleton *skeleton = arg0->unk060.mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    s32 dist;

    CompMatrix(&arg0->mtx, &joints[skeleton->unk004[0]].mtx, &mtx);
    dir.vx = ONE;
    dir.vy = 0;
    dir.vz = 0;
    ApplyMatrixLV(&mtx, &dir, &dir);
    VectorNormal(&dir, &dir);
    D_800E3D70.vx = mtx.t[0];
    D_800E3D70.vy = mtx.t[1];
    D_800E3D70.vz = mtx.t[2];
    dist = 600;
    D_800E3D70.vx += dir.vx * dist >> 12;
    D_800E3D70.vy += dir.vy * dist >> 12;
    D_800E3D70.vz += dir.vz * dist >> 12;
    dist = 500;
    D_800E3D78.vx = D_800E3D70.vx + (dir.vx * dist >> 12);
    D_800E3D78.vy = D_800E3D70.vy + (dir.vy * dist >> 12);
    D_800E3D78.vz = D_800E3D70.vz + (dir.vz * dist >> 12);
    SetGeomScreen(100);
}

static void func_801A8A68(BattleEffectSlot *arg0, BattleEffectSlot *arg1, EffectMesh *arg2, func_801A8A68_arg3 *arg3, s32 arg4) {
    func_800B3B54(arg1, func_800B3B54(arg0, arg2, (func_800B3B54_arg2 *)((u8 *)arg3 + arg3->unk4)),
                  (func_800B3B54_arg2 *)((u8 *)arg3 + arg3->unk8));
    func_800C2AB0(arg0, arg4);
    func_800C2AB0(arg1, 1);
}

static s32 func_801A8AEC(D_801D63B8_Node *arg0) {
    SVECTOR pos;
    SVECTOR end;
    VECTOR dir;
    u32 colour; // a CVECTOR
    D_801D63B8_Node *task;
    func_801A67B0_arg0 *other;
    s32 i;
    s32 j;
    s32 value;
    s32 time;
    s32 angle;
    s32 speed;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        arg0->unkE = D_800EF2D0[D_801D5580].flags & BATTLE_SLOT_FLAG_UNK800;
        D_800EF2D0[D_801D5580].flags |= BATTLE_SLOT_FLAG_UNK800;
    }
    if (arg0->unkC == 1) {
        i = 1;
        if (D_801D63D4 != 0) {
            i = 2;
        }
        func_801A8A68(&D_800EF2D0[D_801D5580], &D_800EF2D0[D_801D557C], &D_801A0674, &D_801A0AF8, i);
    }
    if (arg0->unkC == 2) {
        D_801D63D0 = 0;
        for (i = 1; i <= D_800E3F48[0] + 1; i++) {
            D_801D63D0 += D_800E3F48[i];
        }
    }
    if (arg0->unkC == 2) {
        task = func_800B2A84(&D_801D63B8, func_801A7444);
        task->unkC = 0;
        for (i = 0; i < D_801D63D8_COUNT; i++) {
            D_801D63D8[i].unk0 = 0;
        }
        task = func_800B2A84(&D_801D63B8, func_801A7B1C);
        task->unkC = 0;
        task->unkE = rand() % 24;
        task = func_800B2A84(&D_801D63B8, func_801A8118);
        task->unkC = 0;
    }
    if (D_801D63D4 != 0 && arg0->unkC == D_801D63D0) {
        other = func_800B2A84(D_800FB408, func_801A6B44);
        other->unkC = 0;
        other->unk1A = D_801D5580;
    }
    if (arg0->unkC >= 28 && arg0->unkC < 81) {
        func_800B3960(&D_800EF2D0[D_801D557C], 0xF0, 0, &pos);
        func_800B3960(&D_800EF2D0[D_801D557C], 0xF0, ONE, &end);
        dir.vx = end.vx - pos.vx;
        dir.vy = end.vy - pos.vy;
        dir.vz = end.vz - pos.vz;
        VectorNormal(&dir, &dir);
        for (i = 0; i < 3; i++) {
            for (j = 0; j < D_801D6BE8_COUNT; j++) {
                if (D_801D6BE8[j].unk0 < 0) {
                    break;
                }
            }
            if (j >= D_801D6BE8_COUNT) {
                break;
            }
            D_801D6BE8[j].unk0 = 0;
            D_801D6BE8[j].unk2 = rand() % 1792 + 0x600;
            D_801D6BE8[j].unk4 = end;
            angle = rand() % 120 + 100;
            D_801D6BE8[j].unkC.vx = (angle * dir.vx >> 12) + (rand() % 20 - 10);
            D_801D6BE8[j].unkC.vy = (angle * dir.vy >> 12) + (rand() % 20 - 10);
            D_801D6BE8[j].unkC.vz = (angle * dir.vz >> 12) + (rand() % 20 - 10);
            D_801D6BE8[j].unkC.pad = rand() % 18 + 10;
        }
    }
    if (arg0->unkC == 46) {
        task = func_800B2A84(&D_801D63B8, func_801A8764);
        task->unkC = 0;
        func_800C6DEC(&D_800EF2D0[D_801D557C], &task->unk10);
        task->unk1C = task->unk1E = 0x1800;
        task->unk10.vy ^= task->unk10.pad;
        task->unk10.pad ^= task->unk10.vy;
        task->unk10.vy ^= task->unk10.pad;
    }
    if (arg0->unkC == 46) {
        func_800C6DEC(&D_800EF2D0[D_801D557C], &pos);
        for (i = 0; i < 28; i++) {
            j = i;
            D_801D6F08[j].unk0 = 0;
            D_801D6F08[j].unk2 = rand() % 1536 + 0x1400;
            D_801D6F08[j].unk4.vx = pos.vx;
            D_801D6F08[j].unk4.vy = pos.pad;
            D_801D6F08[j].unk4.vz = pos.vz;
            angle = rand() % 4096;
            speed = rand() % 200 + 220;
            D_801D6F08[j].unkC.vx = rcos(angle) * speed >> 12;
            D_801D6F08[j].unkC.vz = rsin(angle) * speed >> 12;
        }
    }
    if (arg0->unkC >= 46 && arg0->unkC < 51) {
        D_800F02C0.unk2 += (arg0->unkC & 1) ? -32 : 32;
    }
    time = arg0->unkC;
    if (time < 17) {
        func_800C6DB4(time << 7, 0);
    } else if (time >= D_801D63D0 - 8 && time >= 5 && D_801D63D4 == 0) {
        time += 8;
        func_800C6DB4(0x800 - ((time - D_801D63D0) << 8), 0);
    }
    time = arg0->unkC;
    if (time < 9) {
        gte_SetFarColor(240, 96, 64);
        j = time << 9;
        colour = *(u32 *)&D_800E3D10;
        gte_ldrgb(&colour);
        gte_lddp(j);
        gte_dpcs();
        gte_strgb(&D_800EF2D0[D_801D5580].unk028);
    } else if (time >= D_801D63D0 - 8 && time >= 5) {
        gte_SetFarColor(240, 96, 64);
        value = time + 8;
        j = ONE - ((value - D_801D63D0) << 9);
        colour = *(u32 *)&D_800E3D10;
        gte_ldrgb(&colour);
        gte_lddp(j);
        gte_dpcs();
        gte_strgb(&D_800EF2D0[D_801D5580].unk028);
    }
    if (arg0->unkC == 1) {
        func_800C4764(D_801A0008, 0x8000, 0x80);
    }
    arg0->unkC++;
    if (arg0->unkC <= D_801D63D0) {
        return 0;
    }
    if (D_801D63D4 == 0) {
        func_800C6DB4(0, 0);
    }
    D_800EF2D0[D_801D5580].unk028.cv = D_800E3D10;
    D_800EF2D0[D_801D5580].flags &= ~BATTLE_SLOT_FLAG_UNK800;
    D_800EF2D0[D_801D5580].flags |= arg0->unkE;
    return 2;
}

static void func_801A94F4(void) {
    BattleSpritePrim *prim;
    s32 i;
    s16 scale;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801D3D44;
    prim->flags = 0;
    for (i = 0; i < D_801D66E8_COUNT; i++) {
        if (D_801D66E8[i].unk0 >= 0) {
            prim->frame = D_801D66E8[i].unk0;
            scale = D_801D66E8[i].unk2;
            func_800C96E4(&D_801D66E8[i].unk4, scale, -(scale >> 4));
            D_801D63CC = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D63CC);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D66E8[i].unk0++;
                if ((s16)prim->nextOffset < 0) {
                    D_801D66E8[i].unk0 = -1;
                }
            }
        }
    }
    prim->anim = &D_801D4014;
    for (i = 0; i < D_801D68C8_COUNT; i++) {
        if (D_801D68C8[i].unk0 >= 0) {
            prim->frame = D_801D68C8[i].unk0;
            scale = D_801D68C8[i].unk2;
            func_800C96E4(&D_801D68C8[i].unk4, scale, -(scale >> 4));
            D_801D63CC = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D63CC);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D68C8[i].unk0++;
                if ((s16)prim->nextOffset < 0) {
                    D_801D68C8[i].unk0 = -1;
                } else {
                    D_801D68C8[i].unk2 -= D_801D68C8[i].unk2 >> 5;
                    D_801D68C8[i].unk4.vx += D_801D68C8[i].unkC.vx;
                    D_801D68C8[i].unk4.vy += D_801D68C8[i].unkC.vy;
                    D_801D68C8[i].unk4.vz += D_801D68C8[i].unkC.vz;
                    D_801D68C8[i].unkC.vx -= D_801D68C8[i].unkC.vx >> 3;
                    D_801D68C8[i].unkC.vy -= D_801D68C8[i].unkC.vy >> 3;
                    D_801D68C8[i].unkC.vz -= D_801D68C8[i].unkC.vz >> 3;
                }
            }
        }
    }
    prim->anim = &D_801D3B98;
    for (i = 0; i < D_801D6BE8_COUNT; i++) {
        if (D_801D6BE8[i].unk0 >= 0) {
            prim->frame = D_801D6BE8[i].unk0;
            scale = D_801D6BE8[i].unk2;
            func_800C96E4(&D_801D6BE8[i].unk4, scale, -(scale >> 4));
            D_801D63CC = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D63CC);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D6BE8[i].unk0++;
                if ((s16)prim->nextOffset < 0) {
                    D_801D6BE8[i].unk0 = -1;
                } else {
                    // The original reads the scale of the other list here.
                    D_801D6BE8[i].unk2 += D_801D68C8[i].unk2 >> 5;
                    D_801D6BE8[i].unk4.vx += D_801D6BE8[i].unkC.vx;
                    D_801D6BE8[i].unk4.vy += D_801D6BE8[i].unkC.vy + D_801D6BE8[i].unkC.pad;
                    D_801D6BE8[i].unk4.vz += D_801D6BE8[i].unkC.vz;
                    D_801D6BE8[i].unkC.vx -= D_801D6BE8[i].unkC.vx >> 4;
                    D_801D6BE8[i].unkC.vy -= D_801D6BE8[i].unkC.vy >> 4;
                    D_801D6BE8[i].unkC.vz -= D_801D6BE8[i].unkC.vz >> 4;
                    if (D_801D6BE8[i].unk4.vy > 0) {
                        D_801D6BE8[i].unk0 = -1;
                    }
                }
            }
        }
    }
    prim->anim = func_800C94B8(3);
    for (i = 0; i < D_801D6F08_COUNT; i++) {
        if (D_801D6F08[i].unk0 >= 0) {
            prim->frame = D_801D6F08[i].unk0;
            scale = D_801D6F08[i].unk2;
            func_800C96E4(&D_801D6F08[i].unk4, scale, -(scale >> 4));
            D_801D63CC = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D63CC);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D6F08[i].unk0++;
                if ((s16)prim->nextOffset < 0) {
                    D_801D6F08[i].unk0 = -1;
                } else {
                    D_801D6F08[i].unk2 += D_801D6F08[i].unk2 >> 7;
                    D_801D6F08[i].unk4.vx += D_801D6F08[i].unkC.vx;
                    D_801D6F08[i].unk4.vz += D_801D6F08[i].unkC.vz;
                    D_801D6F08[i].unkC.vx -= D_801D6F08[i].unkC.vx >> 3;
                    D_801D6F08[i].unkC.vz -= D_801D6F08[i].unkC.vz >> 3;
                }
            }
        }
    }
    prim->anim = &D_801D3EF0;
    prim->flags = BATTLE_SPRITE_FLAG_COLOUR;
    for (i = 0; i < D_801D7168_COUNT; i++) {
        if (D_801D7168[i].unk0 >= 0) {
            prim->frame = D_801D7168[i].unk0;
            *(u32 *)&prim->colour = D_801D54D8[D_801D7168[i].unkC];
            scale = D_801D7168[i].unk2;
            func_800C96E4(&D_801D7168[i].unk4, scale, -(scale >> 4));
            D_801D63CC = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D63CC);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D7168[i].unk0++;
                if ((s16)prim->nextOffset < 0) {
                    D_801D7168[i].unk0 = -1;
                } else {
                    D_801D7168[i].unk4.vy += D_801D7168[i].unk4.pad;
                    D_801D7168[i].unkC++;
                    if (D_801D7168[i].unkC >= D_801D54D8_COUNT) {
                        D_801D7168[i].unkC = 0;
                    }
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
}

static s32 func_801A9AFC(func_801A9AFC_arg0 *arg0) {
    s32 count;

    D_801D63CC = (arg0->unkC & 1) ? D_801D63C8[1] : D_801D63C8[0];
    count = func_800B2B68(&D_801D63B8);
    func_801A94F4();
    arg0->unkC++;
    return count == 0 ? 2 : 0;
}
