#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object16.h"
#include "psxsdk/libc.h"
#include "effect/effect_259_371C.h"
#include "effect/lib/emit_common.h"
#include "psxsdk/inline_c.h"
#include "battle/bc_object12b.h"

#define D_801D2A78_COUNT 12

extern s32 D_801D2A78[D_801D2A78_COUNT];

#define D_801D3A28_COUNT 32

#define D_801D39A8_COUNT 8

#define D_801D3918_COUNT 7

extern VECTOR D_801D44F8;

extern SVECTOR D_801D44E8;

extern SVECTOR D_801D3B28[D_801D3A28_COUNT];

extern SVECTOR D_801D3A28[D_801D3A28_COUNT];

extern SVECTOR D_801D39E8[D_801D39A8_COUNT];

extern SVECTOR D_801D39A8[D_801D39A8_COUNT];

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
} D_801D3918_entry;

extern D_801D3918_entry D_801D3918[D_801D3918_COUNT];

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
} func_801A4368_work;

static void func_801A417C(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

#define D_801D2AE8_COUNT 100

extern s32 D_801D3914;

#define D_801A62BC_UNK_SIZE 0xC000

extern u8 (*D_801D3908)[D_801A62BC_UNK_SIZE];

extern func_800B2A84_List D_801D38F8;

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
} func_801A2BB0_arg0;

extern func_801A2BB0_arg0 D_801D2AE8[D_801D2AE8_COUNT];

extern func_800B2A84_List D_801D2AD8;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x10 - 0xE];
} func_801A6240_arg0;

extern func_801A6240_arg0 D_801D2AC8;

extern s32 D_801D2ABC;

extern EffectAnimSet *D_801D2AB8;

extern u8 D_801A62BC[][D_801A62BC_UNK_SIZE];

extern u8 D_801A04C8[];

static s32 func_801A6240(func_801A6240_arg0 *arg0);

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} func_801A58D8_arg0;

extern u8 D_801A0008[];

extern EffectMesh D_801A0498;

extern func_800B3B54_arg2 D_801A1458;

s32 func_801A58D8(func_801A58D8_arg0 *arg0);

#define D_801D3E08_COUNT 40

#define D_801D3C28_COUNT 40

#define D_801D2A08_COUNT 24

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
} D_801D3E08_entry;

extern D_801D3E08_entry D_801D3E08[D_801D3E08_COUNT];

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ SVECTOR unk4;
} D_801D3C28_entry;

extern D_801D3C28_entry D_801D3C28[D_801D3C28_COUNT];

extern u32 D_801D2A08[D_801D2A08_COUNT];

extern BattleSpriteAnim D_801D05AC;

extern BattleSpriteAnim D_801D0488;

extern BattleSpriteAnim D_801D02DC;

#define D_801D4508_UNK1C_COUNT 16

#define D_801D4508_COUNT 12

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ VECTOR unk8;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s16 unk1C[D_801D4508_UNK1C_COUNT];
    /** 0x3C */ s16 unk3C[D_801D4508_UNK1C_COUNT];
    /** 0x5C */ s16 unk5C[D_801D4508_UNK1C_COUNT];
    /** 0x7C */ s16 unk7C[D_801D4508_UNK1C_COUNT];
} D_801D4508_entry;

extern D_801D4508_entry D_801D4508[D_801D4508_COUNT];

extern void *D_801D390C;

extern VECTOR D_801D2A68;

extern s32 D_801D124C[];

extern s32 D_801D0864[];

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ u8 pad10[0x1C - 0x10];
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
} func_801A4CB4_arg0;

static s32 func_801A4CB4(func_801A4CB4_arg0 *arg0);

#define FUNC_801A4A3C_COUNT 40

#define D_801D4128_COUNT 60

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x10 - 0xE];
} D_801D4128_entry;

extern D_801D4128_entry D_801D4128[D_801D4128_COUNT];

extern s32 D_801D3910;

extern s32 D_801D2AC0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} func_801A4A3C_arg0;

#define D_801A0488_COUNT 8

#define D_801A0478_COUNT 8

extern u16 D_801A0488[D_801A0488_COUNT];

extern u16 D_801A0478[D_801A0478_COUNT];

extern s32 D_801A0300[];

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
} func_801A371C_arg0;

static s32 func_801A371C(func_801A371C_arg0 *arg0);

extern VECTOR D_801D4C68;

extern SVECTOR D_801D4C58;

extern s32 D_801D14CC[];

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801A417C_unk078;

static void func_801A40C4(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

static s32 func_801A371C(func_801A371C_arg0 *arg0) {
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
    prim->dispatch = D_801A0300;
    prim->unk08.word = 0;
    prim->depth = D_801A0488[arg0->unkC];
    prim->unk18 = D_801A0478[arg0->unk1C];
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 |
                  BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80 | BATTLE_EFFECT_PRIM_FLAG_UNK1000;
    head = D_800FA5F0;
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C++;
    if (arg0->unk1C >= D_801A0478_COUNT) {
        arg0->unk1C = 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= D_801A0488_COUNT) * 2;
}

static s32 func_801A3AB0(func_801A371C_arg0 *arg0) {
    SVECTOR center;
    SVECTOR pos;
    VECTOR dir;
    func_801A371C_arg0 *task;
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
            task = func_800B2A84(D_800FB408, func_801A371C);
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
            task->unk1C = rand() % D_801A0478_COUNT;
            task->unk20 = rand() % 1664 + 128;
        }
    }
    if (arg0->unkC == 1) {
        func_800C744C(&D_800EF2D0[arg0->unk1A], 3);
    }
    arg0->unkC++;
    return (arg0->unkC >= 30) * 2;
}

func_800B2A84_List *func_801A3F44(EffectAnimSet *arg0) {
    func_801A6240_arg0 *root;
    func_801A58D8_arg0 *task;
    s32 i;

    D_801D3908 = D_801A62BC;
    D_801D2AB8 = arg0;
    D_801D2ABC = arg0->anims->parts->half[0].unk0;
    D_801D2AC0 = arg0->slot;
    func_800B2A00(&D_801D2AD8, &D_801D2AC8, sizeof(D_801D2AC8), 1);
    root = func_800B2A84(&D_801D2AD8, func_801A6240);
    root->unkC = 0;
    func_800B2A00(&D_801D38F8, D_801D2AE8, sizeof(D_801D2AE8[0]), D_801D2AE8_COUNT);
    task = func_800B2A84(&D_801D38F8, func_801A58D8);
    task->unkC = 0;
    D_801D3910 = 4;
    D_801D3914 = D_801D2AB8->anims->unk004 == EFFECT_ANIM_UNK004_FFFE;
    for (i = 0; i < D_801D3C28_COUNT; i++) {
        D_801D3C28[i].unk0 = -1;
    }
    for (i = 0; i < D_801D3E08_COUNT; i++) {
        D_801D3E08[i].unk0 = -1;
    }
    for (i = 0; i < D_801D4128_COUNT; i++) {
        D_801D4128[i].unk0 = -1;
    }
    func_800C3BE0(D_801A04C8);
    func_800BB084(D_801A62BC);
    return &D_801D2AD8;
}

static void func_801A40C4(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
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

static void func_801A417C(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    MATRIX mtx;

    if (arg0->unk078 != NULL) {
        func_801A40C4(arg0->unk078, arg1, arg2, arg3);
        CompMatrix(&arg0->mtx, &((func_801A417C_unk078 *)arg0->unk078)->unk24, &mtx);
        ApplyMatrixLV(&mtx, arg2, arg2);
        VectorNormal(arg2, arg2);
        ApplyMatrixSV(&mtx, arg3, arg3);
        arg3->vx += mtx.t[0];
        arg3->vy += mtx.t[1];
        arg3->vz += mtx.t[2];
    }
}

static void func_801A4248(SVECTOR *arg0, SVECTOR *arg1, u32 arg2) {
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

static s32 func_801A4368(func_801A2BB0_arg0 *arg0) {
    func_801A4368_work *work;
    func_800C71D8_arg1 *curve;
    POLY_G4 *front;
    POLY_G4 *back;
    s32 i;
    s32 j;
    s32 count;

    work = func_800B3698(sizeof(func_801A4368_work));
    func_801A417C(&D_800EF2D0[D_801D2AC0], 1, &work->unk30, &work->unk20);
    work->unk28.vx = work->unk20.vx + (work->unk30.vx * 666 >> 12);
    work->unk28.vy = work->unk20.vy + (work->unk30.vy * 666 >> 12);
    work->unk28.vz = work->unk20.vz + (work->unk30.vz * 666 >> 12);
    j = arg0->unkC % D_801D3918_COUNT;
    D_801D3918[j].unk0 = 1;
    D_801D3918[j].unk4 = work->unk20;
    D_801D3918[j].unkC = work->unk28;
    i = D_801D3910 - D_801D3918_COUNT;
    if (arg0->unkC < i) {
        count = D_801D3918_COUNT;
    } else {
        count = D_801D3918_COUNT - (arg0->unkC - i);
    }
    for (i = 0; i < count; i++) {
        if (D_801D3918[j].unk0 == 0) {
            break;
        }
        D_801D39A8[i] = D_801D3918[j].unk4;
        D_801D39E8[i] = D_801D3918[j].unkC;
        j--;
        if (j < 0) {
            j = D_801D3918_COUNT - 1;
        }
    }
    if (i >= 2) {
        curve = func_800B3698(sizeof(func_800C71D8_arg1));
        func_800C7134(i, D_801D39A8, curve->unk0);
        for (j = 0; j < D_801D3A28_COUNT; j++) {
            func_800C71D8(i, curve, &D_801D3A28[j], (j << 12) / (D_801D3A28_COUNT - 1));
        }
        func_800C7134(i, D_801D39E8, curve->unk0);
        for (j = 0; j < D_801D3A28_COUNT; j++) {
            func_800C71D8(i, curve, &D_801D3B28[j], (j << 12) / (D_801D3A28_COUNT - 1));
        }
        func_800B36B8(sizeof(func_800C71D8_arg1));
        D_801D44E8 = D_801D3B28[1];
        D_801D44F8.vx = D_801D3B28[0].vx - D_801D3B28[1].vx;
        D_801D44F8.vy = D_801D3B28[0].vy - D_801D3B28[1].vy;
        D_801D44F8.vz = D_801D3B28[0].vz - D_801D3B28[1].vz;
        VectorNormal(&D_801D44F8, &D_801D44F8);
        SetRotMatrix(&D_800F02C8);
        SetTransMatrix(&D_800F02C8);
        SetFarColor(0, 0, 0);
        front = D_801D390C;
        work->unk1C = work->unk14 = 0x3A903030;
        back = front + 1;
        for (j = 0; j < D_801D3A28_COUNT - 2; j++) {
            work->unk10 = work->unk14;
            front->tag = 8 << 24;
            gte_ldv3(&D_801D3A28[j], &D_801D3A28[j + 1], &D_801D3B28[j]);
            gte_rtpt();
            gte_stflg(&work->unkC);
            if (!(work->unkC & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
                gte_stsxy3(&front->x0, &front->x1, &front->x2);
                gte_ldv0(&D_801D3B28[j + 1]);
                gte_rtps();

                // Reusing count for the fade is needed for the match: it puts the value in the right register.
                count = (j << 12) / (D_801D3A28_COUNT - 2);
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
        D_801D390C = back;
    }
    func_800B36B8(sizeof(func_801A4368_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= D_801D3910 - 1) * 2;
}

static s32 func_801A4A3C(func_801A4A3C_arg0 *arg0) {
    s32 i;
    s32 j;
    s32 joint;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < D_801D3910 - 8) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < FUNC_801A4A3C_COUNT; j++) {
                if (D_801D4128[j].unk0 < 0) {
                    break;
                }
            }
            if (j >= FUNC_801A4A3C_COUNT) {
                break;
            }
            D_801D4128[j].unk0 = 0;
            D_801D4128[j].unk2 = rand() % 768 + 1024;
            joint = D_800EF2D0[D_801D2AC0].unk060.mesh->skeleton->count;
            if (joint != 0) {
                joint = rand() % joint;
            }
            func_800B3960(&D_800EF2D0[D_801D2AC0], joint, 0, &D_801D4128[j].unk4);
            D_801D4128[j].unk4.pad = rand() % 10 + 2;
            D_801D4128[j].unkC = arg0->unkE % 24;
        }
    }
    arg0->unkC++;
    arg0->unkE++;
    return (arg0->unkC >= D_801D3910 - 1) * 2;
}

static s32 func_801A4CB4(func_801A4CB4_arg0 *arg0) {
    SVECTOR rot;
    SVECTOR offset;
    MATRIX mtx;
    MATRIX base;
    VECTOR scale;
    VECTOR axis;
    D_801D4508_entry *entry = &D_801D4508[arg0->unkE];
    BattleEffectPrim *prim;
    s32 i;
    s32 size;
    s32 head;

    func_800C6F88(func_800C6EAC(&D_801D2A68, &entry->unk8, &axis), &base, &axis);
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
    prim->dispatch = D_801D0864;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 2) {
        prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
        prim->depth = (arg0->unkC - 2) * (ONE / 6);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = (s32)D_801D390C; // func_800CBC68 takes and returns the address as a word
    D_801D390C = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    prim->dispatch = D_801D124C;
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
        head = (s32)D_801D390C;
        D_801D390C = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, head);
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

static s32 func_801A5038(func_801A6240_arg0 *arg0) {
    func_801A4CB4_arg0 *task;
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
        if (arg0->unkC == time - D_801D2A78[i]) {
            task = func_800B2A84(&D_801D38F8, func_801A4CB4);
            task->unkC = 0;
            task->unkE = i;
            task->unk1C = task->unk1E = rand() % 640 + 1024;
            D_801D4508[i].unk0 = D_801D44E8;
            D_801D4508[i].unk8 = D_801D44F8;
            D_801D4508[i].unk18 = D_801D4508_UNK1C_COUNT;
            for (j = 0; j < D_801D4508[i].unk18; j++) {
                D_801D4508[i].unk1C[j] = rand() % 4096;
                size = rand();
                size = size % 2048 + 2048;
                D_801D4508[i].unk3C[j] = size;
                D_801D4508[i].unk5C[j] = (size * 1000 - 300) >> 12;
                D_801D4508[i].unk7C[j] = rand() % 200 + 120;
            }
            for (j = 0; j < 3; j++) {
                for (k = 0; k < D_801D3C28_COUNT; k++) {
                    if (D_801D3C28[k].unk0 < 0) {
                        break;
                    }
                }
                if (k >= D_801D3C28_COUNT) {
                    break;
                }
                D_801D3C28[k].unk0 = 0;
                D_801D3C28[k].unk2 = rand() % 1536 + 2560;
                D_801D3C28[k].unk4 = D_801D44E8;
                D_801D3C28[k].unk4.vx += rand() % 350 - 175;
                D_801D3C28[k].unk4.vy += rand() % 350 - 175;
                D_801D3C28[k].unk4.vz += rand() % 350 - 175;
            }
            for (j = 0; j < 12; j++) {
                for (k = 0; k < D_801D3E08_COUNT; k++) {
                    if (D_801D3E08[k].unk0 < 0) {
                        break;
                    }
                }
                if (k >= D_801D3E08_COUNT) {
                    break;
                }
                D_801D3E08[k].unk0 = 0;
                D_801D3E08[k].unk2 = rand() % 2048 + 3072;
                D_801D3E08[k].unk4 = D_801D44E8;
                speed = rand() % 200 + 140;
                D_801D3E08[k].unkC.vx = (speed * D_801D44F8.vx >> 12) + (rand() % 200 - 100);
                D_801D3E08[k].unkC.vy = (speed * D_801D44F8.vy >> 12) + (rand() % 200 - 100);
                D_801D3E08[k].unkC.vz = (speed * D_801D44F8.vz >> 12) + (rand() % 200 - 100);
                if (i == 3) {
                    D_801D3E08[k].unkC.vx = -D_801D3E08[k].unkC.vx;
                    D_801D3E08[k].unkC.vy = -D_801D3E08[k].unkC.vy;
                    D_801D3E08[k].unkC.vz = -D_801D3E08[k].unkC.vz;
                }
            }
        }
    }
    arg0->unkC++;
    return (arg0->unkC >= D_801D3910 - 1) * 2;
}

static s32 func_801A56C0(func_801A4CB4_arg0 *arg0) {
    SVECTOR offset;
    MATRIX mtx;
    MATRIX unused0; // never used, but the stack frame only matches the original with it
    VECTOR scale;
    MATRIX unused1; // never used, but the stack frame only matches the original with it
    BattleEffectPrim *prim;
    s32 head;

    mtx = D_800EF2D0[D_801D2AC0].mtx;
    offset.vx = 0;
    offset.vy = -800;
    offset.vz = 0;
    ApplyMatrixSV(&mtx, &offset, &offset);
    mtx.t[0] = D_801D4C58.vx + offset.vx;
    mtx.t[1] = D_801D4C58.vy + offset.vy;
    mtx.t[2] = D_801D4C58.vz + offset.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801D14CC;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 4) {
        prim->depth = (arg0->unkC - 4) * (ONE / 12);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = (s32)D_801D390C; // func_800CBC68 takes and returns the address as a word
    D_801D390C = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 4;
    arg0->unkC++;
    return (arg0->unkC >= 16) * 2;
}

s32 func_801A58D8(func_801A58D8_arg0 *arg0) {
    MATRIX unused; // never used, but the stack frame only matches the original with it
    u32 colour;
    func_801A6240_arg0 *root;
    func_801A4CB4_arg0 *spawned;
    func_801A2BB0_arg0 *hit;
    s32 i;
    s32 level;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        arg0->unkE = D_800EF2D0[D_801D2AC0].flags & BATTLE_SLOT_FLAG_UNK800;
        D_800EF2D0[D_801D2AC0].flags |= BATTLE_SLOT_FLAG_UNK800;
    }
    if (arg0->unkC == 1) {
        func_800B3B54(&D_800EF2D0[D_801D2AC0], &D_801A0498, &D_801A1458);
        i = 1;
        if (D_801D3914 != 0) {
            i = 2;
        }
        func_800C2AB0(&D_800EF2D0[D_801D2AC0], i);
    }
    if (arg0->unkC == 2) {
        D_801D3910 = 0;
        for (i = 1; i <= D_800E3F48[0] + 1; i++) {
            D_801D3910 += D_800E3F48[i];
        }
    }
    if (arg0->unkC == 2) {
        hit = func_800B2A84(&D_801D38F8, func_801A4368);
        hit->unkC = 0;
        for (i = 0; i < D_801D3918_COUNT; i++) {
            D_801D3918[i].unk0 = 0;
        }
        spawned = func_800B2A84(&D_801D38F8, func_801A4A3C);
        spawned->unkC = 0;
        spawned->unkE = rand() % 24;
        root = func_800B2A84(&D_801D38F8, func_801A5038);
        root->unkC = 0;
    }
    if (D_801D3914 != 0 && arg0->unkC == D_801D3910) {
        hit = func_800B2A84((func_800B2A84_List *)D_800FB408, func_801A3AB0);
        hit->unkC = 0;
        hit->unk1A = D_801D2AC0;
    }
    if (arg0->unkC == 58) {
        spawned = func_800B2A84(&D_801D38F8, func_801A56C0);
        spawned->unkC = 0;
        spawned->unk1C = spawned->unk1E = (rand() % 3072 + 7424) / 3;
        D_801D4C58 = D_801D44E8;
        D_801D4C68 = D_801D44F8;
    }
    level = arg0->unkC;
    if (level < 17) {
        func_800C6DB4(level << 7, 0);
    } else if (level >= D_801D3910 - 8 && level >= 5 && D_801D3914 == 0) {
        func_800C6DB4(0x800 - ((level - (D_801D3910 - 8)) << 8), 0);
    }
    level = arg0->unkC;
    if (level < 9) {
        gte_SetFarColor(240, 96, 64);
        level <<= 9;
        colour = *(u32 *)&D_800E3D10; // the four colour bytes are read as a word
        gte_ldrgb(&colour);
        gte_lddp(level);
        gte_dpcs();
        gte_strgb(&D_800EF2D0[D_801D2AC0].unk028.cv);
    } else if (level >= D_801D3910 - 8 && level >= 5) {
        gte_SetFarColor(240, 96, 64);
        level = ONE - ((level - (D_801D3910 - 8)) << 9);
        colour = *(u32 *)&D_800E3D10;
        gte_ldrgb(&colour);
        gte_lddp(level);
        gte_dpcs();
        gte_strgb(&D_800EF2D0[D_801D2AC0].unk028.cv);
    }
    if (arg0->unkC == 1) {
        func_800C4764(D_801A0008, 0x8000, 128);
    }
    arg0->unkC++;
    if (arg0->unkC <= D_801D3910) {
        return 0;
    }
    if (D_801D3914 == 0) {
        func_800C6DB4(0, 0);
    }
    D_800EF2D0[D_801D2AC0].unk028.cv = D_800E3D10;
    D_800EF2D0[D_801D2AC0].flags &= ~BATTLE_SLOT_FLAG_UNK800;
    D_800EF2D0[D_801D2AC0].flags |= arg0->unkE;
    return 2;
}

static void func_801A5EBC(void) {
    BattleSpritePrim *prim;
    s32 i;
    s16 scale;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801D02DC;
    prim->flags = 0;
    for (i = 0; i < D_801D3C28_COUNT; i++) {
        if (D_801D3C28[i].unk0 >= 0) {
            prim->frame = D_801D3C28[i].unk0;
            scale = D_801D3C28[i].unk2;
            func_800C96E4(&D_801D3C28[i].unk4, scale, -(scale >> 4));
            D_801D390C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D390C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D3C28[i].unk0++;
                if ((s16)prim->nextOffset < 0) {
                    D_801D3C28[i].unk0 = -1;
                }
            }
        }
    }
    prim->anim = &D_801D05AC;
    for (i = 0; i < D_801D3E08_COUNT; i++) {
        if (D_801D3E08[i].unk0 >= 0) {
            prim->frame = D_801D3E08[i].unk0;
            scale = D_801D3E08[i].unk2;
            func_800C96E4(&D_801D3E08[i].unk4, scale, -(scale >> 4));
            D_801D390C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D390C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D3E08[i].unk0++;
                if ((s16)prim->nextOffset < 0) {
                    D_801D3E08[i].unk0 = -1;
                } else {
                    D_801D3E08[i].unk2 -= D_801D3E08[i].unk2 >> 5;
                    D_801D3E08[i].unk4.vx += D_801D3E08[i].unkC.vx;
                    D_801D3E08[i].unk4.vy += D_801D3E08[i].unkC.vy;
                    D_801D3E08[i].unk4.vz += D_801D3E08[i].unkC.vz;
                    D_801D3E08[i].unkC.vx -= D_801D3E08[i].unkC.vx >> 3;
                    D_801D3E08[i].unkC.vy -= D_801D3E08[i].unkC.vy >> 3;
                    D_801D3E08[i].unkC.vz -= D_801D3E08[i].unkC.vz >> 3;
                }
            }
        }
    }
    prim->anim = &D_801D0488;
    prim->flags = BATTLE_SPRITE_FLAG_COLOUR;
    for (i = 0; i < D_801D4128_COUNT; i++) {
        if (D_801D4128[i].unk0 >= 0) {
            prim->frame = D_801D4128[i].unk0;

            *(u32 *)&prim->colour = D_801D2A08[D_801D4128[i].unkC];
            scale = D_801D4128[i].unk2;
            func_800C96E4(&D_801D4128[i].unk4, scale, -(scale >> 4));
            D_801D390C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D390C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D4128[i].unk0++;
                if ((s16)prim->nextOffset < 0) {
                    D_801D4128[i].unk0 = -1;
                } else {
                    D_801D4128[i].unk4.vy += D_801D4128[i].unk4.pad;
                    D_801D4128[i].unkC++;
                    if (D_801D4128[i].unkC >= D_801D2A08_COUNT) {
                        D_801D4128[i].unkC = 0;
                    }
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
}

static s32 func_801A6240(func_801A6240_arg0 *arg0) {
    s32 running;

    // Indexing with arg0->unkC & 1 directly doesn't match: the original branches here.
    D_801D390C = (arg0->unkC & 1) ? D_801D3908[1] : D_801D3908[0];
    running = func_800B2B68(&D_801D38F8);
    func_801A5EBC();
    arg0->unkC++;
    return running ? 0 : 2;
}
