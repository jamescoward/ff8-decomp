#include "common.h"
#include "effect.h"
#include "battle/bc_object14.h"
#include "battle/bc_object16.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object15.h"
#include "effect/effect_159.h"
#include "effect/lib/emit_common.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"
#include "battle/bc_object12b.h"

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4; // byte offset of a func_800B3B54_arg2, from the start of this struct
    /** 0x08 */ s32 unk8; // byte offset of another func_800B3B54_arg2, from the start of this struct
} func_801A7640_arg3;

#define D_801D7CDC_UNK1C_COUNT 16

#define D_801D7CDC_COUNT 12

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ VECTOR unk8;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s16 unk1C[D_801D7CDC_UNK1C_COUNT];
    /** 0x3C */ s16 unk3C[D_801D7CDC_UNK1C_COUNT];
    /** 0x5C */ s16 unk5C[D_801D7CDC_UNK1C_COUNT];
    /** 0x7C */ s16 unk7C[D_801D7CDC_UNK1C_COUNT];
} D_801D7CDC_entry;

extern D_801D7CDC_entry D_801D7CDC[D_801D7CDC_COUNT];

extern s32 D_801D6DC0;

extern VECTOR D_801D5EBC;

extern s32 D_801D35D8[];

extern s32 D_801D2BF0[];

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ u8 pad10[0x1C - 0x10];
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
} func_801A64D0_arg0;

#define FUNC_801A6258_COUNT 40

#define D_801D78FC_COUNT 60

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x10 - 0xE];
} D_801D78FC_entry;

extern D_801D78FC_entry D_801D78FC[D_801D78FC_COUNT];

extern s32 D_801D6DC4;

extern s32 D_801D5F74;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} func_801A6258_arg0;

#define D_801A04E8_COUNT 8

#define D_801A04D8_COUNT 8

extern u16 D_801A04E8[D_801A04E8_COUNT];

extern u16 D_801A04D8[D_801A04D8_COUNT];

extern s32 D_801A0360[];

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
} func_801A4F34_arg0;

static s32 func_801A4F34(func_801A4F34_arg0 *arg0);

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801A5994_unk078;

static void func_801A58DC(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

#define D_801D5E5C_COUNT 24
#define D_801D72BC_COUNT 80
#define D_801D70DC_COUNT 40
#define D_801D5F9C_COUNT 100
#define D_801A8648_SIZE 0x10000
#define D_801A8648_COUNT 2
#define D_801D6EDC_COUNT 32
#define D_801D6DCC_COUNT 7
#define D_801D6E5C_COUNT 8
#define D_801D5ECC_COUNT 12
#define D_801A62BC_UNK_SIZE 0xC000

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
} D_801D6DAC_Node;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ SVECTOR unk4;
} D_801D70DC_entry;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
} D_801D72BC_entry;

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
} func_801A5B80_work;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
} D_801D6DCC_entry;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x10 - 0xE];
} func_801A85CC_arg0;

extern u8 D_801A0528[];
extern u8 D_801A8648[D_801A8648_COUNT][D_801A8648_SIZE];
extern BattleSpriteAnim D_801D2668;
extern BattleSpriteAnim D_801D2814;
extern BattleSpriteAnim D_801D2938;
extern u32 D_801D5E5C[D_801D5E5C_COUNT];
extern s32 D_801D5ECC[D_801D5ECC_COUNT];
extern EffectAnimSet *D_801D5F6C;
extern s32 D_801D5F70;
extern func_801A85CC_arg0 D_801D5F7C;
extern func_800B2A84_List D_801D5F8C;
extern D_801D6DAC_Node D_801D5F9C[D_801D5F9C_COUNT];
extern func_800B2A84_List D_801D6DAC;
extern u8 (*D_801D6DBC)[D_801A8648_SIZE];
extern s32 D_801D6DC8;
extern D_801D6DCC_entry D_801D6DCC[D_801D6DCC_COUNT];
extern SVECTOR D_801D6E5C[D_801D6E5C_COUNT];
extern SVECTOR D_801D6E9C[D_801D6E5C_COUNT];
extern SVECTOR D_801D6EDC[D_801D6EDC_COUNT];
extern SVECTOR D_801D6FDC[D_801D6EDC_COUNT];
extern D_801D70DC_entry D_801D70DC[D_801D70DC_COUNT];
extern D_801D72BC_entry D_801D72BC[D_801D72BC_COUNT];
extern SVECTOR D_801D7CBC;
extern VECTOR D_801D7CCC;

extern u8 D_801A0008[];
extern s32 D_801D38A8[];
extern s32 D_801D3CC0[];
extern s32 D_801D3D60[];
extern s32 D_801D4D50[];
extern s32 D_801D5EFC[];
extern EffectMesh D_801A04F8;
extern func_801A7640_arg3 D_801A0AD8;
static s32 func_801A6258(func_801A6258_arg0 *arg0);
static s32 func_801A52C8(func_801A4F34_arg0 *arg0);
static s32 func_801A64D0(func_801A64D0_arg0 *arg0);
static void func_801A7640(BattleEffectSlot *arg0, BattleEffectSlot *arg1, EffectMesh *arg2, func_801A7640_arg3 *arg3, s32 arg4);

static s32 func_801A5B80(D_801D6DAC_Node *arg0);
static s32 func_801A6854(func_801A85CC_arg0 *arg0);
static s32 func_801A6F30(D_801D6DAC_Node *arg0);
static s32 func_801A70D8(D_801D6DAC_Node *arg0);
static s32 func_801A7270(D_801D6DAC_Node *arg0);
static s32 func_801A7410(D_801D6DAC_Node *arg0);
static s32 func_801A76C4(D_801D6DAC_Node *arg0);
static void func_801A8248(void);
static s32 func_801A85CC(func_801A85CC_arg0 *arg0);

static s32 func_801A4F34(func_801A4F34_arg0 *arg0) {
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
    prim->dispatch = D_801A0360;
    prim->unk08.word = 0;
    prim->depth = D_801A04E8[arg0->unkC];
    prim->unk18 = D_801A04D8[arg0->unk1C];
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 |
                  BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80 | BATTLE_EFFECT_PRIM_FLAG_UNK1000;
    head = D_800FA5F0;
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C++;
    if (arg0->unk1C >= D_801A04D8_COUNT) {
        arg0->unk1C = 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= D_801A04E8_COUNT) * 2;
}

static s32 func_801A52C8(func_801A4F34_arg0 *arg0) {
    SVECTOR center;
    SVECTOR pos;
    VECTOR dir;
    func_801A4F34_arg0 *task;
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
            task = func_800B2A84(D_800FB408, func_801A4F34);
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
            task->unk1C = rand() % D_801A04D8_COUNT;
            task->unk20 = rand() % 1664 + 128;
        }
    }
    if (arg0->unkC == 1) {
        func_800C744C(&D_800EF2D0[arg0->unk1A], 3);
    }
    arg0->unkC++;
    return (arg0->unkC >= 30) * 2;
}

func_800B2A84_List *func_801A575C(EffectAnimSet *arg0) {
    func_801A85CC_arg0 *root;
    D_801D6DAC_Node *task;
    s32 i;

    D_801D6DBC = D_801A8648;
    D_801D5F6C = arg0;
    D_801D5F70 = arg0->anims->parts->half[0].unk0;
    D_801D5F74 = arg0->slot;
    func_800B2A00(&D_801D5F8C, &D_801D5F7C, sizeof(D_801D5F7C), 1);
    root = func_800B2A84(&D_801D5F8C, func_801A85CC);
    root->unkC = 0;
    func_800B2A00(&D_801D6DAC, D_801D5F9C, sizeof(D_801D5F9C[0]), D_801D5F9C_COUNT);
    task = func_800B2A84(&D_801D6DAC, func_801A76C4);
    task->unkC = 0;
    D_801D6DC4 = 4;
    D_801D6DC8 = D_801D5F6C->anims->unk004 == EFFECT_ANIM_UNK004_FFFE;
    for (i = 0; i < D_801D70DC_COUNT; i++) {
        D_801D70DC[i].unk0 = -1;
    }
    for (i = 0; i < D_801D72BC_COUNT; i++) {
        D_801D72BC[i].unk0 = -1;
    }
    for (i = 0; i < D_801D78FC_COUNT; i++) {
        D_801D78FC[i].unk0 = -1;
    }
    func_800C3BE0(D_801A0528);
    func_800BB084(D_801A8648);
    return &D_801D5F8C;
}

static void func_801A58DC(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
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

static void func_801A5994(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    MATRIX mtx;

    if (arg0->unk078 != NULL) {
        func_801A58DC(arg0->unk078, arg1, arg2, arg3);
        CompMatrix(&arg0->mtx, &((func_801A5994_unk078 *)arg0->unk078)->unk24, &mtx);
        ApplyMatrixLV(&mtx, arg2, arg2);
        VectorNormal(arg2, arg2);
        ApplyMatrixSV(&mtx, arg3, arg3);
        arg3->vx += mtx.t[0];
        arg3->vy += mtx.t[1];
        arg3->vz += mtx.t[2];
    }
}

static void func_801A5A60(SVECTOR *arg0, SVECTOR *arg1, u32 arg2) {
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

static s32 func_801A5B80(D_801D6DAC_Node *arg0) {
    func_801A5B80_work *work;
    func_800C71D8_arg1 *curve;
    POLY_G4 *front;
    POLY_G4 *back;
    s32 i;
    s32 j;
    s32 count;

    work = func_800B3698(sizeof(func_801A5B80_work));
    func_801A5994(&D_800EF2D0[D_801D5F74], 1, &work->unk30, &work->unk20);
    work->unk28.vx = work->unk20.vx + (work->unk30.vx * 666 >> 12);
    work->unk28.vy = work->unk20.vy + (work->unk30.vy * 666 >> 12);
    work->unk28.vz = work->unk20.vz + (work->unk30.vz * 666 >> 12);
    j = arg0->unkC % D_801D6DCC_COUNT;
    D_801D6DCC[j].unk0 = 1;
    D_801D6DCC[j].unk4 = work->unk20;
    D_801D6DCC[j].unkC = work->unk28;
    i = D_801D6DC4 - D_801D6DCC_COUNT;
    if (arg0->unkC < i) {
        count = D_801D6DCC_COUNT;
    } else {
        count = D_801D6DCC_COUNT - (arg0->unkC - i);
    }
    for (i = 0; i < count; i++) {
        if (D_801D6DCC[j].unk0 == 0) {
            break;
        }
        D_801D6E5C[i] = D_801D6DCC[j].unk4;
        D_801D6E9C[i] = D_801D6DCC[j].unkC;
        j--;
        if (j < 0) {
            j = D_801D6DCC_COUNT - 1;
        }
    }
    if (i >= 2) {
        curve = func_800B3698(sizeof(func_800C71D8_arg1));
        func_800C7134(i, D_801D6E5C, curve->unk0);
        for (j = 0; j < D_801D6EDC_COUNT; j++) {
            func_800C71D8(i, curve, &D_801D6EDC[j], (j << 12) / (D_801D6EDC_COUNT - 1));
        }
        func_800C7134(i, D_801D6E9C, curve->unk0);
        for (j = 0; j < D_801D6EDC_COUNT; j++) {
            func_800C71D8(i, curve, &D_801D6FDC[j], (j << 12) / (D_801D6EDC_COUNT - 1));
        }
        func_800B36B8(sizeof(func_800C71D8_arg1));
        D_801D7CBC = D_801D6FDC[0];
        D_801D7CCC.vx = D_801D6FDC[0].vx - D_801D6FDC[1].vx;
        D_801D7CCC.vy = D_801D6FDC[0].vy - D_801D6FDC[1].vy;
        D_801D7CCC.vz = D_801D6FDC[0].vz - D_801D6FDC[1].vz;
        VectorNormal(&D_801D7CCC, &D_801D7CCC);
        SetRotMatrix(&D_800F02C8);
        SetTransMatrix(&D_800F02C8);
        SetFarColor(0, 0, 0);
        front = (POLY_G4 *)D_801D6DC0; // D_801D6DC0 holds the address as a word
        work->unk1C = work->unk14 = 0x3A903030;
        back = front + 1;
        for (j = 0; j < D_801D6EDC_COUNT - 2; j++) {
            work->unk10 = work->unk14;
            front->tag = 8 << 24;
            gte_ldv3(&D_801D6EDC[j], &D_801D6EDC[j + 1], &D_801D6FDC[j]);
            gte_rtpt();
            gte_stflg(&work->unkC);
            if (!(work->unkC & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
                gte_stsxy3(&front->x0, &front->x1, &front->x2);
                gte_ldv0(&D_801D6FDC[j + 1]);
                gte_rtps();

                // Reusing count for the fade is needed for the match: it puts the value in the right register.
                count = (j << 12) / (D_801D6EDC_COUNT - 2);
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
        D_801D6DC0 = (s32)back;
    }
    func_800B36B8(sizeof(func_801A5B80_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= D_801D6DC4 - 1) * 2;
}

static s32 func_801A6258(func_801A6258_arg0 *arg0) {
    s32 i;
    s32 j;
    s32 joint;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < D_801D6DC4 - 8) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < FUNC_801A6258_COUNT; j++) {
                if (D_801D78FC[j].unk0 < 0) {
                    break;
                }
            }
            if (j >= FUNC_801A6258_COUNT) {
                break;
            }
            D_801D78FC[j].unk0 = 0;
            D_801D78FC[j].unk2 = rand() % 768 + 1024;
            joint = D_800EF2D0[D_801D5F74].unk060.mesh->skeleton->count;
            if (joint != 0) {
                joint = rand() % joint;
            }
            func_800B3960(&D_800EF2D0[D_801D5F74], joint, 0, &D_801D78FC[j].unk4);
            D_801D78FC[j].unk4.pad = rand() % 10 + 2;
            D_801D78FC[j].unkC = arg0->unkE % 24;
        }
    }
    arg0->unkC++;
    arg0->unkE++;
    return (arg0->unkC >= D_801D6DC4 - 1) * 2;
}

static s32 func_801A64D0(func_801A64D0_arg0 *arg0) {
    SVECTOR rot;
    SVECTOR offset;
    MATRIX mtx;
    MATRIX base;
    VECTOR scale;
    VECTOR axis;
    D_801D7CDC_entry *entry = &D_801D7CDC[arg0->unkE];
    BattleEffectPrim *prim;
    s32 i;
    s32 size;
    s32 head;

    func_800C6F88(func_800C6EAC(&D_801D5EBC, &entry->unk8, &axis), &base, &axis);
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
    prim->dispatch = D_801D2BF0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 2) {
        prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
        prim->depth = (arg0->unkC - 2) * (ONE / 6);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = D_801D6DC0;
    D_801D6DC0 = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    prim->dispatch = D_801D35D8;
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
        head = D_801D6DC0;
        D_801D6DC0 = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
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

static s32 func_801A6854(func_801A85CC_arg0 *arg0) {
    D_801D6DAC_Node *task;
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
        if (arg0->unkC == time - D_801D5ECC[i]) {
            task = func_800B2A84(&D_801D6DAC, func_801A64D0);
            task->unkC = 0;
            task->unkE = i;
            task->unk1C = task->unk1E = rand() % 768 + 0x500;
            D_801D7CDC[i].unk0 = D_801D7CBC;
            D_801D7CDC[i].unk8 = D_801D7CCC;
            D_801D7CDC[i].unk18 = D_801D7CDC_UNK1C_COUNT;
            for (j = 0; j < D_801D7CDC[i].unk18; j++) {
                D_801D7CDC[i].unk1C[j] = rand() % 4096;
                k = rand() % 3072 + 0xC00;
                D_801D7CDC[i].unk3C[j] = k;
                D_801D7CDC[i].unk5C[j] = k * 1000 >> 12;
                D_801D7CDC[i].unk7C[j] = rand() % 200 + 120;
            }
            for (j = 0; j < 3; j++) {
                for (k = 0; k < D_801D70DC_COUNT; k++) {
                    if (D_801D70DC[k].unk0 < 0) {
                        break;
                    }
                }
                if (k >= D_801D70DC_COUNT) {
                    break;
                }
                D_801D70DC[k].unk0 = 0;
                D_801D70DC[k].unk2 = rand() % 1536 + 0xB00;
                D_801D70DC[k].unk4 = D_801D7CBC;
                D_801D70DC[k].unk4.vx += rand() % 550 - 275;
                D_801D70DC[k].unk4.vy += rand() % 550 - 275;
                D_801D70DC[k].unk4.vz += rand() % 550 - 275;
            }
            for (j = 0; j < 12; j++) {
                for (k = 0; k < D_801D72BC_COUNT; k++) {
                    if (D_801D72BC[k].unk0 < 0) {
                        break;
                    }
                }
                if (k >= D_801D72BC_COUNT) {
                    break;
                }
                D_801D72BC[k].unk0 = 0;
                D_801D72BC[k].unk2 = rand() % 3328 + 0x1200;
                D_801D72BC[k].unk4 = D_801D7CBC;
                speed = rand() % 200 + 140;
                D_801D72BC[k].unkC.vx = (speed * D_801D7CCC.vx >> 12) + (rand() % (D_801D5EFC[i] * 2) - D_801D5EFC[i]);
                D_801D72BC[k].unkC.vy = (speed * D_801D7CCC.vy >> 12) + (rand() % (D_801D5EFC[i] * 2) - D_801D5EFC[i]);
                D_801D72BC[k].unkC.vz = (speed * D_801D7CCC.vz >> 12) + (rand() % (D_801D5EFC[i] * 2) - D_801D5EFC[i]);
                if (i == 0) {
                    D_801D72BC[k].unkC.vx = -D_801D72BC[k].unkC.vx;
                    D_801D72BC[k].unkC.vy = -D_801D72BC[k].unkC.vy;
                    D_801D72BC[k].unkC.vz = -D_801D72BC[k].unkC.vz;
                }
            }
        }
    }
    arg0->unkC++;
    return (arg0->unkC >= D_801D6DC4 - 1) * 2;
}

static s32 func_801A6F30(D_801D6DAC_Node *arg0) {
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
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801D38A8;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 4) {
        prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
        prim->depth = (arg0->unkC - 4) * 682;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = D_801D6DC0;
    D_801D6DC0 = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 4;
    arg0->unkC++;
    return (arg0->unkC >= 10) * 2;
}

static s32 func_801A70D8(D_801D6DAC_Node *arg0) {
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
    scale.vx = scale.vy = arg0->unk1C;
    scale.vz = 0x800;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801D3CC0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 4) {
        prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
        prim->depth = (arg0->unkC - 4) << 10;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = D_801D6DC0;
    D_801D6DC0 = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 6;
    arg0->unkC++;
    return (arg0->unkC >= 8) * 2;
}

static s32 func_801A7270(D_801D6DAC_Node *arg0) {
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
    scale.vx = scale.vy = arg0->unk1C;
    scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801D3D60;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 4) {
        prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
        prim->depth = (arg0->unkC - 4) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = D_801D6DC0;
    D_801D6DC0 = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 3;
    arg0->unkC++;
    return (arg0->unkC >= 12) * 2;
}

static s32 func_801A7410(D_801D6DAC_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;
    s32 head;

    if (arg0->unkE > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unkE--;
        return 0;
    }
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vz = arg0->unk1C;
    scale.vy = arg0->unk20;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801D4D50;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 4) {
        prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
        prim->depth = (arg0->unkC - 4) * 682;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = D_801D6DC0;
    D_801D6DC0 = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unk1C += arg0->unk1E;
        arg0->unk1E -= arg0->unk1E / 3;
        arg0->unk20 += arg0->unk22;
        arg0->unk22 -= arg0->unk22 / 3;
        arg0->unkC++;
        return (arg0->unkC >= 10) * 2;
    }
    return 0;
}

static void func_801A7640(BattleEffectSlot *arg0, BattleEffectSlot *arg1, EffectMesh *arg2, func_801A7640_arg3 *arg3, s32 arg4) {
    func_800B3B54(arg1, func_800B3B54(arg0, arg2, (func_800B3B54_arg2 *)((u8 *)arg3 + arg3->unk4)),
                  (func_800B3B54_arg2 *)((u8 *)arg3 + arg3->unk8));
    func_800C2AB0(arg0, arg4);
    func_800C2AB0(arg1, 1);
}

static s32 func_801A76C4(D_801D6DAC_Node *arg0) {
    SVECTOR pos;
    SVECTOR unused; // the original's stack frame has room for it
    VECTOR dir;
    u32 colour; // a CVECTOR
    D_801D6DAC_Node *task;
    func_801A4F34_arg0 *other;
    s32 i;
    s32 j;
    s32 value;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        arg0->unkE = D_800EF2D0[D_801D5F74].flags & BATTLE_SLOT_FLAG_UNK800;
        D_800EF2D0[D_801D5F74].flags |= BATTLE_SLOT_FLAG_UNK800;
    }
    if (arg0->unkC == 1) {
        i = 1;
        if (D_801D6DC8 != 0) {
            i = 2;
        }
        func_801A7640(&D_800EF2D0[D_801D5F74], &D_800EF2D0[D_801D5F70], &D_801A04F8, &D_801A0AD8, i);
    }
    if (arg0->unkC == 2) {
        D_801D6DC4 = 0;
        for (i = 1; i <= D_800E3F48[0] + 1; i++) {
            D_801D6DC4 += D_800E3F48[i];
        }
    }
    if (arg0->unkC == 2) {
        task = func_800B2A84(&D_801D6DAC, func_801A5B80);
        task->unkC = 0;
        for (i = 0; i < D_801D6DCC_COUNT; i++) {
            D_801D6DCC[i].unk0 = 0;
        }
        task = func_800B2A84(&D_801D6DAC, func_801A6258);
        task->unkC = 0;
        task->unkE = rand() % 24;
        task = func_800B2A84(&D_801D6DAC, func_801A6854);
        task->unkC = 0;
    }
    if (D_801D6DC8 != 0 && arg0->unkC == D_801D6DC4) {
        other = func_800B2A84(D_800FB408, func_801A52C8);
        other->unkC = 0;
        other->unk1A = D_801D5F74;
    }
    if (arg0->unkC == 26) {
        task = func_800B2A84(&D_801D6DAC, func_801A6F30);
        task->unkC = 0;
        task->unk10 = D_801D7CBC;
        task->unk1C = task->unk1E = 0x580;
    }
    if (arg0->unkC >= 41 && arg0->unkC < 51) {
        task = func_800B2A84(&D_801D6DAC, func_801A70D8);
        task->unkC = 0;
        task->unk10 = D_801D7CBC;
        task->unk1C = task->unk1E = 0x600;
        for (i = 0; i < 4; i++) {
            D_801D72BC_entry *entry;

            for (j = 0; j < D_801D72BC_COUNT; j++) {
                if (D_801D72BC[j].unk0 < 0) {
                    break;
                }
            }
            if (j >= D_801D72BC_COUNT) {
                break;
            }
            entry = &D_801D72BC[j];
            entry->unk0 = 0;
            entry->unk2 = rand() % 3584 + 0x1000;
            entry->unk4 = D_801D7CBC;
            dir.vx = rand() % 4096 - 0x800;
            dir.vy = -(rand() % 4096);
            dir.vz = rand() % 4096;
            VectorNormal(&dir, &dir);
            j = rand() % 220 + 140;
            entry->unkC.vx = j * dir.vx >> 12;
            entry->unkC.vy = j * dir.vy >> 12;
            entry->unkC.vz = j * dir.vz >> 12;
        }
    }
    if (arg0->unkC == 51) {
        task = func_800B2A84(&D_801D6DAC, func_801A7270);
        task->unkC = 0;
        task->unk10 = D_801D7CBC;
        task->unk1C = task->unk1E = 0x1300;
        for (i = 0; i < 16; i++) {
            D_801D72BC_entry *entry;
            s32 height;

            for (j = 0; j < D_801D72BC_COUNT; j++) {
                if (D_801D72BC[j].unk0 < 0) {
                    break;
                }
            }
            if (j >= D_801D72BC_COUNT) {
                break;
            }
            entry = &D_801D72BC[j];
            entry->unk0 = 0;
            entry->unk2 = rand() % 4608 + 0x1900;
            entry->unk4 = D_801D7CBC;
            dir.vx = rand() % 4096 - 0x800;
            // Storing height inside the expression is needed for the match: it keeps the 0x800 with it.
            dir.vy = rand() % 4096 - (height = rand() % 2048 + 0x800);
            dir.vz = -(rand() % 4096);
            VectorNormal(&dir, &dir);
            j = rand() % 320 + 170;
            entry->unkC.vx = j * dir.vx >> 12;
            entry->unkC.vy = j * dir.vy >> 12;
            entry->unkC.vz = j * dir.vz >> 12;
        }
    }
    if (arg0->unkC == 84) {
        func_800C6DEC(&D_800EF2D0[D_801D5F70], &pos);
        for (i = 0; i < 8; i++) {
            task = func_800B2A84(&D_801D6DAC, func_801A7410);
            task->unkC = 0;
            task->unkE = i * 2;
            task->unk10.vx = pos.vx + (rand() % 1800 - 900);
            task->unk10.vy = 0;
            task->unk10.vz = pos.vz + (rand() % 1800 - 900);
            task->unk1C = task->unk1E = (rand() % 3328 + 0x700) / 4;
            task->unk20 = task->unk22 = (rand() % 2816 + 0x700) / 4;
        }
    }
    j = arg0->unkC;
    if (j < 17) {
        func_800C6DB4(j << 7, 0);
    } else if (j >= D_801D6DC4 - 8 && j >= 5 && D_801D6DC8 == 0) {
        j += 8;
        func_800C6DB4(0x800 - ((j - D_801D6DC4) << 8), 0);
    }
    j = arg0->unkC;
    if (j < 9) {
        gte_SetFarColor(240, 96, 64);
        j <<= 9;
        colour = *(u32 *)&D_800E3D10;
        gte_ldrgb(&colour);
        gte_lddp(j);
        gte_dpcs();
        gte_strgb(&D_800EF2D0[D_801D5F74].unk028);
    } else if (j >= D_801D6DC4 - 8 && j >= 5) {
        gte_SetFarColor(240, 96, 64);
        value = j + 8;
        j = ONE - ((value - D_801D6DC4) << 9);
        colour = *(u32 *)&D_800E3D10;
        gte_ldrgb(&colour);
        gte_lddp(j);
        gte_dpcs();
        gte_strgb(&D_800EF2D0[D_801D5F74].unk028);
    }
    if (arg0->unkC == 1) {
        func_800C4764(D_801A0008, 0x8000, 0x80);
    }
    arg0->unkC++;
    if (arg0->unkC <= D_801D6DC4) {
        return 0;
    }
    if (D_801D6DC8 == 0) {
        func_800C6DB4(0, 0);
    }
    D_800EF2D0[D_801D5F74].unk028.cv = D_800E3D10;
    D_800EF2D0[D_801D5F74].flags &= ~BATTLE_SLOT_FLAG_UNK800;
    D_800EF2D0[D_801D5F74].flags |= arg0->unkE;
    return 2;
}

static void func_801A8248(void) {
    BattleSpritePrim *prim;
    s32 i;
    s16 scale;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801D2668;
    prim->flags = 0;
    for (i = 0; i < D_801D70DC_COUNT; i++) {
        if (D_801D70DC[i].unk0 >= 0) {
            prim->frame = D_801D70DC[i].unk0;
            scale = D_801D70DC[i].unk2;
            func_800C96E4(&D_801D70DC[i].unk4, scale, -(scale >> 4));
            D_801D6DC0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801D6DC0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D70DC[i].unk0++;
                if ((s16)prim->nextOffset < 0) {
                    D_801D70DC[i].unk0 = -1;
                }
            }
        }
    }
    prim->anim = &D_801D2938;
    for (i = 0; i < D_801D72BC_COUNT; i++) {
        if (D_801D72BC[i].unk0 >= 0) {
            prim->frame = D_801D72BC[i].unk0;
            scale = D_801D72BC[i].unk2;
            func_800C96E4(&D_801D72BC[i].unk4, scale, -(scale >> 4));
            D_801D6DC0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801D6DC0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D72BC[i].unk0++;
                if ((s16)prim->nextOffset < 0) {
                    D_801D72BC[i].unk0 = -1;
                } else {
                    D_801D72BC[i].unk2 -= D_801D72BC[i].unk2 >> 5;
                    D_801D72BC[i].unk4.vx += D_801D72BC[i].unkC.vx;
                    D_801D72BC[i].unk4.vy += D_801D72BC[i].unkC.vy;
                    D_801D72BC[i].unk4.vz += D_801D72BC[i].unkC.vz;
                    D_801D72BC[i].unkC.vx -= D_801D72BC[i].unkC.vx >> 3;
                    D_801D72BC[i].unkC.vy -= D_801D72BC[i].unkC.vy >> 3;
                    D_801D72BC[i].unkC.vz -= D_801D72BC[i].unkC.vz >> 3;
                }
            }
        }
    }
    prim->anim = &D_801D2814;
    prim->flags = BATTLE_SPRITE_FLAG_COLOUR;
    for (i = 0; i < D_801D78FC_COUNT; i++) {
        if (D_801D78FC[i].unk0 >= 0) {
            prim->frame = D_801D78FC[i].unk0;

            *(u32 *)&prim->colour = D_801D5E5C[D_801D78FC[i].unkC];
            scale = D_801D78FC[i].unk2;
            func_800C96E4(&D_801D78FC[i].unk4, scale, -(scale >> 4));
            D_801D6DC0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801D6DC0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D78FC[i].unk0++;
                if ((s16)prim->nextOffset < 0) {
                    D_801D78FC[i].unk0 = -1;
                } else {
                    D_801D78FC[i].unk4.vy += D_801D78FC[i].unk4.pad;
                    D_801D78FC[i].unkC++;
                    if (D_801D78FC[i].unkC >= D_801D5E5C_COUNT) {
                        D_801D78FC[i].unkC = 0;
                    }
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
}

static s32 func_801A85CC(func_801A85CC_arg0 *arg0) {
    s32 running;

    // Indexing with arg0->unkC & 1 directly doesn't match: the original branches here.
    D_801D6DC0 = (s32)((arg0->unkC & 1) ? D_801D6DBC[1] : D_801D6DBC[0]);
    running = func_800B2B68(&D_801D6DAC);
    func_801A8248();
    arg0->unkC++;
    return running ? 0 : 2;
}
