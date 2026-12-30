#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/effect_141_2BB0.h"
#include "effect/lib/emit_common.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"

#define D_801A0384_COUNT 8
#define D_801A0394_COUNT 8
#define D_801A5700_COUNT 2
#define D_801A5700_SIZE 0x8000
#define D_801D1904_COUNT 24
#define D_801D19D4_COUNT 100
#define D_801D2804_COUNT 7
#define D_801D2894_COUNT 8
#define D_801D2914_COUNT 32
#define D_801D2B14_COUNT 40
#define D_801D2CF4_COUNT 40
#define D_801D3014_COUNT 60
#define FUNC_801A3ED0_COUNT 40
#define D_801D1974_COUNT 12
#define D_801D33F4_COUNT 12
#define D_801D33F4_UNK1C_COUNT 16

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
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ u8 pad1E[0x20 - 0x1E];
    /** 0x20 */ s16 unk20;
} func_801A2BB0_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} func_801A3ED0_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x10 - 0xE];
} func_801A5684_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} func_801A4D1C_arg0;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ SVECTOR unk4;
} D_801D2B14_entry;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
} D_801D2CF4_entry;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x10 - 0xE];
} D_801D3014_entry;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ u8 pad10[0x1C - 0x10];
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
} func_801A4148_arg0;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ VECTOR unk8;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s16 unk1C[D_801D33F4_UNK1C_COUNT];
    /** 0x3C */ s16 unk3C[D_801D33F4_UNK1C_COUNT];
    /** 0x5C */ s16 unk5C[D_801D33F4_UNK1C_COUNT];
    /** 0x7C */ s16 unk7C[D_801D33F4_UNK1C_COUNT];
} D_801D33F4_entry;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
} D_801D2804_entry;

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
} func_801A37FC_work;

extern u8 D_801A0008[];
extern s32 D_801A020C[];
extern u16 D_801A0384[D_801A0384_COUNT];
extern u16 D_801A0394[D_801A0394_COUNT];
extern EffectMesh D_801A03A4;
extern u8 D_801A03D4[];
extern func_800B3B54_arg2 D_801A0E78;
extern u8 D_801A5700[D_801A5700_COUNT][D_801A5700_SIZE];
extern BattleSpriteAnim D_801CF720;
extern BattleSpriteAnim D_801CF8CC;
extern BattleSpriteAnim D_801CF9F0;
extern s32 D_801CFCA8[];
extern s32 D_801D0690[];
extern s32 D_801D0910[];
extern u32 D_801D1904[D_801D1904_COUNT];
extern VECTOR D_801D1964;
extern s32 D_801D1974[D_801D1974_COUNT];
extern EffectAnimSet *D_801D19A4;
extern s32 D_801D19A8;
extern s32 D_801D19AC;
extern func_801A5684_arg0 D_801D19B4;
extern func_800B2A84_List D_801D19C4;
extern func_801A2BB0_arg0 D_801D19D4[D_801D19D4_COUNT];
extern func_800B2A84_List D_801D27E4;
extern u8 (*D_801D27F4)[D_801A5700_SIZE];
extern void *D_801D27F8;
extern s32 D_801D27FC;
extern s32 D_801D2800;
extern D_801D2804_entry D_801D2804[D_801D2804_COUNT];
extern SVECTOR D_801D2894[D_801D2894_COUNT];
extern SVECTOR D_801D28D4[D_801D2894_COUNT];
extern SVECTOR D_801D2914[D_801D2914_COUNT];
extern SVECTOR D_801D2A14[D_801D2914_COUNT];
extern D_801D2B14_entry D_801D2B14[D_801D2B14_COUNT];
extern D_801D2CF4_entry D_801D2CF4[D_801D2CF4_COUNT];
extern D_801D3014_entry D_801D3014[D_801D3014_COUNT];
extern SVECTOR D_801D33D4;
extern VECTOR D_801D33E4;
extern D_801D33F4_entry D_801D33F4[D_801D33F4_COUNT];
extern SVECTOR D_801D3B44;
extern VECTOR D_801D3B54;

s32 func_801A4D1C(func_801A4D1C_arg0 *arg0);

static s32 func_801A2BB0(func_801A2BB0_arg0 *arg0);
static s32 func_801A2F44(func_801A2BB0_arg0 *arg0);
static void func_801A3558(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);
static void func_801A3610(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);
static void func_801A36DC(SVECTOR *arg0, SVECTOR *arg1, u32 arg2);
static s32 func_801A37FC(func_801A2BB0_arg0 *arg0);
static s32 func_801A3ED0(func_801A3ED0_arg0 *arg0);
static s32 func_801A4148(func_801A4148_arg0 *arg0);
static s32 func_801A44CC(func_801A5684_arg0 *arg0);
static s32 func_801A4B54(func_801A4148_arg0 *arg0);
static void func_801A5300(void);
static s32 func_801A5684(func_801A5684_arg0 *arg0);

static s32 func_801A2BB0(func_801A2BB0_arg0 *arg0) {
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
    // Sharing value between this angle and the distance below is needed for the match.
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
    prim->dispatch = D_801A020C;
    prim->unk08.word = 0;
    prim->depth = D_801A0394[arg0->unkC];
    prim->unk18 = D_801A0384[arg0->unk1C];
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 |
                  BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80 | BATTLE_EFFECT_PRIM_FLAG_UNK1000;
    head = D_800FA5F0;
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C++;
    if (arg0->unk1C >= D_801A0384_COUNT) {
        arg0->unk1C = 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= D_801A0394_COUNT) * 2;
}

static s32 func_801A2F44(func_801A2BB0_arg0 *arg0) {
    SVECTOR center;
    SVECTOR pos;
    VECTOR dir;
    func_801A2BB0_arg0 *task;
    s32 i;
    s32 joint;
    s32 dist;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 4 && arg0->unkC <= 8) {
        func_800C6DEC(&D_800EF2D0[arg0->unk1A], &center);
        // func_800C6DEC leaves the slot's unk024 in center.pad. The swap puts it in vy.
        center.vy ^= center.pad;
        center.pad ^= center.vy;
        center.vy ^= center.pad;
        for (i = 0; i < 6; i++) {
            task = func_800B2A84(D_800FB408, func_801A2BB0);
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
            task->unk1C = rand() % D_801A0384_COUNT;
            task->unk20 = rand() % 1664 + 128;
        }
    }
    if (arg0->unkC == 1) {
        func_800C744C(&D_800EF2D0[arg0->unk1A], 3);
    }
    arg0->unkC++;
    return (arg0->unkC >= 30) * 2;
}

func_800B2A84_List *func_801A33D8(EffectAnimSet *arg0) {
    func_801A5684_arg0 *root;
    func_801A4D1C_arg0 *task;
    s32 i;

    D_801D27F4 = D_801A5700;
    D_801D19A4 = arg0;
    D_801D19A8 = arg0->anims->parts->half[0].unk0;
    D_801D19AC = arg0->slot;
    func_800B2A00(&D_801D19C4, &D_801D19B4, sizeof(D_801D19B4), 1);
    root = func_800B2A84(&D_801D19C4, func_801A5684);
    root->unkC = 0;
    func_800B2A00(&D_801D27E4, D_801D19D4, sizeof(D_801D19D4[0]), D_801D19D4_COUNT);
    task = func_800B2A84(&D_801D27E4, func_801A4D1C);
    task->unkC = 0;
    D_801D27FC = 4;
    D_801D2800 = D_801D19A4->anims->unk004 == EFFECT_ANIM_UNK004_FFFE;
    for (i = 0; i < D_801D2B14_COUNT; i++) {
        D_801D2B14[i].unk0 = -1;
    }
    for (i = 0; i < D_801D2CF4_COUNT; i++) {
        D_801D2CF4[i].unk0 = -1;
    }
    for (i = 0; i < D_801D3014_COUNT; i++) {
        D_801D3014[i].unk0 = -1;
    }
    func_800C3BE0(D_801A03D4);
    func_800BB084(D_801A5700);
    return &D_801D19C4;
}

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

static s32 func_801A37FC(func_801A2BB0_arg0 *arg0) {
    func_801A37FC_work *work;
    func_800C71D8_arg1 *curve;
    POLY_G4 *front;
    POLY_G4 *back;
    s32 i;
    s32 j;
    s32 count;

    work = func_800B3698(sizeof(func_801A37FC_work));
    func_801A3610(&D_800EF2D0[D_801D19AC], 1, &work->unk30, &work->unk20);
    work->unk28.vx = work->unk20.vx + (work->unk30.vx * 666 >> 12);
    work->unk28.vy = work->unk20.vy + (work->unk30.vy * 666 >> 12);
    work->unk28.vz = work->unk20.vz + (work->unk30.vz * 666 >> 12);
    j = arg0->unkC % D_801D2804_COUNT;
    D_801D2804[j].unk0 = 1;
    D_801D2804[j].unk4 = work->unk20;
    D_801D2804[j].unkC = work->unk28;
    i = D_801D27FC - D_801D2804_COUNT;
    if (arg0->unkC < i) {
        count = D_801D2804_COUNT;
    } else {
        count = D_801D2804_COUNT - (arg0->unkC - i);
    }
    for (i = 0; i < count; i++) {
        if (D_801D2804[j].unk0 == 0) {
            break;
        }
        D_801D2894[i] = D_801D2804[j].unk4;
        D_801D28D4[i] = D_801D2804[j].unkC;
        j--;
        if (j < 0) {
            j = D_801D2804_COUNT - 1;
        }
    }
    if (i >= 2) {
        curve = func_800B3698(sizeof(func_800C71D8_arg1));
        func_800C7134(i, D_801D2894, curve->unk0);
        for (j = 0; j < D_801D2914_COUNT; j++) {
            func_800C71D8(i, curve, &D_801D2914[j], (j << 12) / (D_801D2914_COUNT - 1));
        }
        func_800C7134(i, D_801D28D4, curve->unk0);
        for (j = 0; j < D_801D2914_COUNT; j++) {
            func_800C71D8(i, curve, &D_801D2A14[j], (j << 12) / (D_801D2914_COUNT - 1));
        }
        func_800B36B8(sizeof(func_800C71D8_arg1));
        D_801D33D4 = D_801D2A14[1];
        D_801D33E4.vx = D_801D2A14[0].vx - D_801D2A14[1].vx;
        D_801D33E4.vy = D_801D2A14[0].vy - D_801D2A14[1].vy;
        D_801D33E4.vz = D_801D2A14[0].vz - D_801D2A14[1].vz;
        VectorNormal(&D_801D33E4, &D_801D33E4);
        SetRotMatrix(&D_800F02C8);
        SetTransMatrix(&D_800F02C8);
        SetFarColor(0, 0, 0);
        front = D_801D27F8;
        work->unk1C = work->unk14 = 0x3A903030;
        back = front + 1;
        for (j = 0; j < D_801D2914_COUNT - 2; j++) {
            work->unk10 = work->unk14;
            front->tag = 8 << 24;
            gte_ldv3(&D_801D2914[j], &D_801D2914[j + 1], &D_801D2A14[j]);
            gte_rtpt();
            gte_stflg(&work->unkC);
            if (!(work->unkC & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
                gte_stsxy3(&front->x0, &front->x1, &front->x2);
                gte_ldv0(&D_801D2A14[j + 1]);
                gte_rtps();
                // Reusing count for the fade is needed for the match: it puts the value in the right register.
                count = (j << 12) / (D_801D2914_COUNT - 2);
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
        D_801D27F8 = back;
    }
    func_800B36B8(sizeof(func_801A37FC_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= D_801D27FC - 1) * 2;
}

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

static s32 func_801A4148(func_801A4148_arg0 *arg0) {
    SVECTOR rot;
    SVECTOR offset;
    MATRIX mtx;
    MATRIX base;
    VECTOR scale;
    VECTOR axis;
    D_801D33F4_entry *entry = &D_801D33F4[arg0->unkE];
    BattleEffectPrim *prim;
    s32 i;
    s32 size;
    s32 head;

    func_800C6F88(func_800C6EAC(&D_801D1964, &entry->unk8, &axis), &base, &axis);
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
    prim->dispatch = D_801CFCA8;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 2) {
        prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
        prim->depth = (arg0->unkC - 2) * (ONE / 6);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    // func_800CBC68 takes and returns the address as a word.
    head = (s32)D_801D27F8;
    D_801D27F8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    prim->dispatch = D_801D0690;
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
        head = (s32)D_801D27F8;
        D_801D27F8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, head);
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
    // Reusing i here is needed for the match: it puts the loop counter in the right register.
    i = arg0->unkC;
    return (i >= 8) * 2;
}

static s32 func_801A44CC(func_801A5684_arg0 *arg0) {
    func_801A4148_arg0 *task;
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
        if (arg0->unkC == time - D_801D1974[i]) {
            task = func_800B2A84(&D_801D27E4, func_801A4148);
            task->unkC = 0;
            task->unkE = i;
            task->unk1C = task->unk1E = rand() % 640 + 1024;
            D_801D33F4[i].unk0 = D_801D33D4;
            D_801D33F4[i].unk8 = D_801D33E4;
            D_801D33F4[i].unk18 = D_801D33F4_UNK1C_COUNT;
            for (j = 0; j < D_801D33F4[i].unk18; j++) {
                D_801D33F4[i].unk1C[j] = rand() % 4096;
                size = rand();
                size = size % 2048 + 2048;
                D_801D33F4[i].unk3C[j] = size;
                D_801D33F4[i].unk5C[j] = (size * 1000 - 300) >> 12;
                D_801D33F4[i].unk7C[j] = rand() % 200 + 120;
            }
            for (j = 0; j < 3; j++) {
                for (k = 0; k < D_801D2B14_COUNT; k++) {
                    if (D_801D2B14[k].unk0 < 0) {
                        break;
                    }
                }
                if (k >= D_801D2B14_COUNT) {
                    break;
                }
                D_801D2B14[k].unk0 = 0;
                D_801D2B14[k].unk2 = rand() % 1536 + 2560;
                D_801D2B14[k].unk4 = D_801D33D4;
                D_801D2B14[k].unk4.vx += rand() % 350 - 175;
                D_801D2B14[k].unk4.vy += rand() % 350 - 175;
                D_801D2B14[k].unk4.vz += rand() % 350 - 175;
            }
            for (j = 0; j < 12; j++) {
                for (k = 0; k < D_801D2CF4_COUNT; k++) {
                    if (D_801D2CF4[k].unk0 < 0) {
                        break;
                    }
                }
                if (k >= D_801D2CF4_COUNT) {
                    break;
                }
                D_801D2CF4[k].unk0 = 0;
                D_801D2CF4[k].unk2 = rand() % 2048 + 3072;
                D_801D2CF4[k].unk4 = D_801D33D4;
                speed = rand() % 200 + 140;
                D_801D2CF4[k].unkC.vx = (speed * D_801D33E4.vx >> 12) + (rand() % 200 - 100);
                D_801D2CF4[k].unkC.vy = (speed * D_801D33E4.vy >> 12) + (rand() % 200 - 100);
                D_801D2CF4[k].unkC.vz = (speed * D_801D33E4.vz >> 12) + (rand() % 200 - 100);
                if (i == 3) {
                    D_801D2CF4[k].unkC.vx = -D_801D2CF4[k].unkC.vx;
                    D_801D2CF4[k].unkC.vy = -D_801D2CF4[k].unkC.vy;
                    D_801D2CF4[k].unkC.vz = -D_801D2CF4[k].unkC.vz;
                }
            }
        }
    }
    arg0->unkC++;
    return (arg0->unkC >= D_801D27FC - 1) * 2;
}

static s32 func_801A4B54(func_801A4148_arg0 *arg0) {
    SVECTOR offset;
    MATRIX mtx;
    VECTOR scale;
    VECTOR unused; // never used, but the stack frame only matches the original with it
    VECTOR axis;
    BattleEffectPrim *prim;
    s32 head;

    func_800C6F88(func_800C6EAC(&D_801D1964, &D_801D3B54, &axis), &mtx, &axis);
    offset.vx = -700;
    offset.vy = 0;
    offset.vz = -400;
    ApplyMatrixSV(&mtx, &offset, &offset);
    mtx.t[0] = D_801D3B44.vx + offset.vx;
    mtx.t[1] = D_801D3B44.vy;
    mtx.t[2] = D_801D3B44.vz + offset.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801D0910;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 |
                  BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 6) {
        prim->depth = (arg0->unkC - 6) * (ONE / 8);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    // func_800CBC68 takes and returns the address as a word.
    head = (s32)D_801D27F8;
    D_801D27F8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 4;
    arg0->unkC++;
    return (arg0->unkC >= 14) * 2;
}

s32 func_801A4D1C(func_801A4D1C_arg0 *arg0) {
    MATRIX unused; // never used, but the stack frame only matches the original with it
    u32 colour;
    func_801A5684_arg0 *root;
    func_801A4148_arg0 *spawned;
    func_801A2BB0_arg0 *hit;
    s32 i;
    s32 level;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        arg0->unkE = D_800EF2D0[D_801D19AC].flags & BATTLE_SLOT_FLAG_UNK800;
        D_800EF2D0[D_801D19AC].flags |= BATTLE_SLOT_FLAG_UNK800;
    }
    if (arg0->unkC == 1) {
        func_800B3B54(&D_800EF2D0[D_801D19AC], &D_801A03A4, &D_801A0E78);
        i = 1;
        if (D_801D2800 != 0) {
            i = 2;
        }
        func_800C2AB0(&D_800EF2D0[D_801D19AC], i);
    }
    if (arg0->unkC == 2) {
        D_801D27FC = 0;
        for (i = 1; i <= D_800E3F48[0] + 1; i++) {
            D_801D27FC += D_800E3F48[i];
        }
    }
    if (arg0->unkC == 2) {
        hit = func_800B2A84(&D_801D27E4, func_801A37FC);
        hit->unkC = 0;
        for (i = 0; i < D_801D2804_COUNT; i++) {
            D_801D2804[i].unk0 = 0;
        }
        spawned = func_800B2A84(&D_801D27E4, func_801A3ED0);
        spawned->unkC = 0;
        spawned->unkE = rand() % 24;
        root = func_800B2A84(&D_801D27E4, func_801A44CC);
        root->unkC = 0;
    }
    if (D_801D2800 != 0 && arg0->unkC == D_801D27FC) {
        hit = func_800B2A84((func_800B2A84_List *)D_800FB408, func_801A2F44);
        hit->unkC = 0;
        hit->unk1A = D_801D19AC;
    }
    if (arg0->unkC == 51) {
        spawned = func_800B2A84(&D_801D27E4, func_801A4B54);
        spawned->unkC = 0;
        spawned->unk1C = spawned->unk1E = (rand() % 2560 + 7168) / 3;
        D_801D3B44 = D_801D33D4;
        D_801D3B54 = D_801D33E4;
    }
    level = arg0->unkC;
    if (level < 17) {
        func_800C6DB4(level << 7, 0);
    } else if (level >= D_801D27FC - 8 && level >= 5 && D_801D2800 == 0) {
        func_800C6DB4(0x800 - ((level - (D_801D27FC - 8)) << 8), 0);
    }
    level = arg0->unkC;
    if (level < 9) {
        gte_SetFarColor(240, 96, 64);
        level <<= 9;
        colour = *(u32 *)&D_800E3D10; // the four colour bytes are read as a word
        gte_ldrgb(&colour);
        gte_lddp(level);
        gte_dpcs();
        gte_strgb(&D_800EF2D0[D_801D19AC].unk028.cv);
    } else if (level >= D_801D27FC - 8 && level >= 5) {
        gte_SetFarColor(240, 96, 64);
        level = ONE - ((level - (D_801D27FC - 8)) << 9);
        colour = *(u32 *)&D_800E3D10;
        gte_ldrgb(&colour);
        gte_lddp(level);
        gte_dpcs();
        gte_strgb(&D_800EF2D0[D_801D19AC].unk028.cv);
    }
    if (arg0->unkC == 1) {
        func_800C4764(D_801A0008, 0x8000, 128);
    }
    arg0->unkC++;
    if (arg0->unkC <= D_801D27FC) {
        return 0;
    }
    if (D_801D2800 == 0) {
        func_800C6DB4(0, 0);
    }
    D_800EF2D0[D_801D19AC].unk028.cv = D_800E3D10;
    D_800EF2D0[D_801D19AC].flags &= ~BATTLE_SLOT_FLAG_UNK800;
    D_800EF2D0[D_801D19AC].flags |= arg0->unkE;
    return 2;
}

static void func_801A5300(void) {
    BattleSpritePrim *prim;
    s32 i;
    s16 scale;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801CF720;
    prim->flags = 0;
    for (i = 0; i < D_801D2B14_COUNT; i++) {
        if (D_801D2B14[i].unk0 >= 0) {
            prim->frame = D_801D2B14[i].unk0;
            scale = D_801D2B14[i].unk2;
            func_800C96E4(&D_801D2B14[i].unk4, scale, -(scale >> 4));
            D_801D27F8 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D27F8);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D2B14[i].unk0++;
                if ((s16)prim->nextOffset < 0) {
                    D_801D2B14[i].unk0 = -1;
                }
            }
        }
    }
    prim->anim = &D_801CF9F0;
    for (i = 0; i < D_801D2CF4_COUNT; i++) {
        if (D_801D2CF4[i].unk0 >= 0) {
            prim->frame = D_801D2CF4[i].unk0;
            scale = D_801D2CF4[i].unk2;
            func_800C96E4(&D_801D2CF4[i].unk4, scale, -(scale >> 4));
            D_801D27F8 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D27F8);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D2CF4[i].unk0++;
                if ((s16)prim->nextOffset < 0) {
                    D_801D2CF4[i].unk0 = -1;
                } else {
                    D_801D2CF4[i].unk2 -= D_801D2CF4[i].unk2 >> 5;
                    D_801D2CF4[i].unk4.vx += D_801D2CF4[i].unkC.vx;
                    D_801D2CF4[i].unk4.vy += D_801D2CF4[i].unkC.vy;
                    D_801D2CF4[i].unk4.vz += D_801D2CF4[i].unkC.vz;
                    D_801D2CF4[i].unkC.vx -= D_801D2CF4[i].unkC.vx >> 3;
                    D_801D2CF4[i].unkC.vy -= D_801D2CF4[i].unkC.vy >> 3;
                    D_801D2CF4[i].unkC.vz -= D_801D2CF4[i].unkC.vz >> 3;
                }
            }
        }
    }
    prim->anim = &D_801CF8CC;
    prim->flags = BATTLE_SPRITE_FLAG_COLOUR;
    for (i = 0; i < D_801D3014_COUNT; i++) {
        if (D_801D3014[i].unk0 >= 0) {
            prim->frame = D_801D3014[i].unk0;
            // The match needs the four colour bytes copied as one word.
            *(u32 *)&prim->colour = D_801D1904[D_801D3014[i].unkC];
            scale = D_801D3014[i].unk2;
            func_800C96E4(&D_801D3014[i].unk4, scale, -(scale >> 4));
            D_801D27F8 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D27F8);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D3014[i].unk0++;
                if ((s16)prim->nextOffset < 0) {
                    D_801D3014[i].unk0 = -1;
                } else {
                    D_801D3014[i].unk4.vy += D_801D3014[i].unk4.pad;
                    D_801D3014[i].unkC++;
                    if (D_801D3014[i].unkC >= D_801D1904_COUNT) {
                        D_801D3014[i].unkC = 0;
                    }
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
}

static s32 func_801A5684(func_801A5684_arg0 *arg0) {
    s32 count;

    D_801D27F8 = (arg0->unkC & 1) ? D_801D27F4[1] : D_801D27F4[0];
    count = func_800B2B68(&D_801D27E4);
    func_801A5300();
    arg0->unkC++;
    return count == 0 ? 2 : 0;
}
