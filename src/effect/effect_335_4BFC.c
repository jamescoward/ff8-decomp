#include "common.h"
#include "effect.h"
#include "battle/bc_object14.h"
#include "battle/bc_object16.h"
#include "psxsdk/libc.h"
#include "battle/bc_object12b.h"

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4; // byte offset of a func_800B3B54_arg2, from the start of this struct
    /** 0x08 */ s32 unk8; // byte offset of another func_800B3B54_arg2, from the start of this struct
} func_801A749C_arg3;

extern VECTOR D_801DA914;

extern SVECTOR D_801DA904;

extern func_800B2A84_List D_801D9D14;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u8 pad4[0x20 - 0x4];
} D_801DB084_entry;

#define D_801DB084_COUNT 100

extern D_801DB084_entry D_801DB084[D_801DB084_COUNT];

#define D_801DA934_COUNT 12

extern SVECTOR D_801D8E54[D_801DA934_COUNT];

extern s32 D_801D8E24[D_801DA934_COUNT];

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
} D_801DA224_entry;

#define D_801DA224_COUNT 40

extern D_801DA224_entry D_801DA224[D_801DA224_COUNT];

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ SVECTOR unk4;
} D_801DA044_entry;

#define D_801DA044_COUNT 40

extern D_801DA044_entry D_801DA044[D_801DA044_COUNT];

#define D_801D8DB4_COUNT 24

extern u32 D_801D8DB4[D_801D8DB4_COUNT];

extern BattleSpriteAnim D_801D24E0;

extern BattleSpriteAnim D_801D23BC;

extern BattleSpriteAnim D_801D2210;

#define D_801DA934_UNK1C_COUNT 16

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ VECTOR unk8;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s16 unk1C[D_801DA934_UNK1C_COUNT];
    /** 0x3C */ s16 unk3C[D_801DA934_UNK1C_COUNT];
    /** 0x5C */ s16 unk5C[D_801DA934_UNK1C_COUNT];
    /** 0x7C */ s16 unk7C[D_801DA934_UNK1C_COUNT];
} D_801DA934_entry;

extern D_801DA934_entry D_801DA934[D_801DA934_COUNT];

extern s32 D_801D9D28;

extern VECTOR D_801D8E14;

extern s32 D_801D3180[];

extern s32 D_801D2798[];

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ u8 pad10[0x1C - 0x10];
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
} func_801A620C_arg0;

static s32 func_801A620C(func_801A620C_arg0 *arg0);

#define FUNC_801A5F94_COUNT 40

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x10 - 0xE];
} D_801DA544_entry;

#define D_801DA544_COUNT 60

extern D_801DA544_entry D_801DA544[D_801DA544_COUNT];

extern s32 D_801D9D2C;

extern s32 D_801D8EDC;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} func_801A5F94_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ u8 pad10[0x1C - 0x10];
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
} func_801A7214_arg0;

static func_801A7214_arg0 *func_801A7414(s32 (*arg0)(func_801A7214_arg0 *));

#define D_801A048C_COUNT 8

extern u16 D_801A048C[D_801A048C_COUNT];

#define D_801A047C_COUNT 8

extern u16 D_801A047C[D_801A047C_COUNT];

extern s32 D_801A0304[];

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
} func_801A4BFC_arg0;

static s32 func_801A4BFC(func_801A4BFC_arg0 *arg0);

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801A567C_unk078;

static void func_801A55C4(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

static s32 func_801A4BFC(func_801A4BFC_arg0 *arg0) {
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
    prim->dispatch = D_801A0304;
    prim->unk08.word = 0;
    prim->depth = D_801A048C[arg0->unkC];
    prim->unk18 = D_801A047C[arg0->unk1C];
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 |
                  BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80 | BATTLE_EFFECT_PRIM_FLAG_UNK1000;
    head = D_800FA5F0;
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C++;
    if (arg0->unk1C >= D_801A047C_COUNT) {
        arg0->unk1C = 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= D_801A048C_COUNT) * 2;
}

static s32 func_801A4F90(func_801A4BFC_arg0 *arg0) {
    SVECTOR center;
    SVECTOR pos;
    VECTOR dir;
    func_801A4BFC_arg0 *task;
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
            task = func_800B2A84(D_800FB408, func_801A4BFC);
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
            task->unk1C = rand() % D_801A047C_COUNT;
            task->unk20 = rand() % 1664 + 128;
        }
    }
    if (arg0->unkC == 1) {
        func_800C744C(&D_800EF2D0[arg0->unk1A], 3);
    }
    arg0->unkC++;
    return (arg0->unkC >= 30) * 2;
}

INCLUDE_ASM("asm/ovl/effect_335/nonmatchings/effect_335_4BFC", func_801A5424);

static void func_801A55C4(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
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

static void func_801A567C(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    MATRIX mtx;

    if (arg0->unk078 != NULL) {
        func_801A55C4(arg0->unk078, arg1, arg2, arg3);
        CompMatrix(&arg0->mtx, &((func_801A567C_unk078 *)arg0->unk078)->unk24, &mtx);
        ApplyMatrixLV(&mtx, arg2, arg2);
        VectorNormal(arg2, arg2);
        ApplyMatrixSV(&mtx, arg3, arg3);
        arg3->vx += mtx.t[0];
        arg3->vy += mtx.t[1];
        arg3->vz += mtx.t[2];
    }
}

static void func_801A5748(SVECTOR *arg0, SVECTOR *arg1, u32 arg2) {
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

INCLUDE_ASM("asm/ovl/effect_335/nonmatchings/effect_335_4BFC", func_801A5868);

static s32 func_801A5F94(func_801A5F94_arg0 *arg0) {
    s32 i;
    s32 j;
    s32 joint;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < D_801D9D2C - 8) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < FUNC_801A5F94_COUNT; j++) {
                if (D_801DA544[j].unk0 < 0) {
                    break;
                }
            }
            if (j >= FUNC_801A5F94_COUNT) {
                break;
            }
            D_801DA544[j].unk0 = 0;
            D_801DA544[j].unk2 = rand() % 768 + 1024;
            joint = D_800EF2D0[D_801D8EDC].unk060.mesh->skeleton->count;
            if (joint != 0) {
                joint = rand() % joint;
            }
            func_800B3960(&D_800EF2D0[D_801D8EDC], joint, 0, &D_801DA544[j].unk4);
            D_801DA544[j].unk4.pad = rand() % 10 + 2;
            D_801DA544[j].unkC = arg0->unkE % 24;
        }
    }
    arg0->unkC++;
    arg0->unkE++;
    return (arg0->unkC >= D_801D9D2C - 1) * 2;
}

static s32 func_801A620C(func_801A620C_arg0 *arg0) {
    SVECTOR rot;
    SVECTOR offset;
    MATRIX mtx;
    MATRIX base;
    VECTOR scale;
    VECTOR axis;
    D_801DA934_entry *entry = &D_801DA934[arg0->unkE];
    BattleEffectPrim *prim;
    s32 i;
    s32 size;
    s32 head;

    func_800C6F88(func_800C6EAC(&D_801D8E14, &entry->unk8, &axis), &base, &axis);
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
    prim->dispatch = D_801D2798;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 2) {
        prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
        prim->depth = (arg0->unkC - 2) * (ONE / 6);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = D_801D9D28;
    D_801D9D28 = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    prim->dispatch = D_801D3180;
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
        head = D_801D9D28;
        D_801D9D28 = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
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

static s32 func_801A6590(func_801A5F94_arg0 *arg0) {
    SVECTOR pos;
    func_801A620C_arg0 *task;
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
        if (arg0->unkC == time - D_801D8E24[i]) {
            task = func_800B2A84(&D_801D9D14, func_801A620C);
            task->unkC = 0;
            task->unkE = i;
            task->unk1C = task->unk1E = rand() % 640 + 1024;
            ApplyMatrixSV(&D_800EF2D0[D_801D8EDC].mtx, &D_801D8E54[i], &pos);
            pos.vx += D_801DA904.vx;
            pos.vy += D_801DA904.vy;
            pos.vz += D_801DA904.vz;
            D_801DA934[i].unk0 = pos;
            D_801DA934[i].unk8 = D_801DA914;
            D_801DA934[i].unk18 = D_801DA934_UNK1C_COUNT;
            for (j = 0; j < D_801DA934[i].unk18; j++) {
                D_801DA934[i].unk1C[j] = rand() % 4096;
                size = rand();
                size = size % 2048 + 2048;
                D_801DA934[i].unk3C[j] = size;
                D_801DA934[i].unk5C[j] = (size * 1000 - 300) >> 12;
                D_801DA934[i].unk7C[j] = rand() % 200 + 120;
            }
            for (j = 0; j < 3; j++) {
                for (k = 0; k < D_801DA044_COUNT; k++) {
                    if (D_801DA044[k].unk0 < 0) {
                        break;
                    }
                }
                if (k >= D_801DA044_COUNT) {
                    break;
                }
                D_801DA044[k].unk0 = 0;
                D_801DA044[k].unk2 = rand() % 1536 + 2560;
                D_801DA044[k].unk4 = pos;
                D_801DA044[k].unk4.vx += rand() % 350 - 175;
                D_801DA044[k].unk4.vy += rand() % 350 - 175;
                D_801DA044[k].unk4.vz += rand() % 350 - 175;
            }
            for (j = 0; j < 12; j++) {
                for (k = 0; k < D_801DA224_COUNT; k++) {
                    if (D_801DA224[k].unk0 < 0) {
                        break;
                    }
                }
                if (k >= D_801DA224_COUNT) {
                    break;
                }
                D_801DA224[k].unk0 = 0;
                D_801DA224[k].unk2 = rand() % 2048 + 3072;
                D_801DA224[k].unk4 = pos;
                speed = rand() % 200 + 140;
                D_801DA224[k].unkC.vx = (speed * D_801DA914.vx >> 12) + (rand() % 200 - 100);
                D_801DA224[k].unkC.vy = (speed * D_801DA914.vy >> 12) + (rand() % 200 - 100);
                D_801DA224[k].unkC.vz = (speed * D_801DA914.vz >> 12) + (rand() % 200 - 100);
                if (i == 3) {
                    D_801DA224[k].unkC.vx = -D_801DA224[k].unkC.vx;
                    D_801DA224[k].unkC.vy = -D_801DA224[k].unkC.vy;
                    D_801DA224[k].unkC.vz = -D_801DA224[k].unkC.vz;
                }
            }
        }
    }
    arg0->unkC++;
    return (arg0->unkC >= D_801D9D2C - 1) * 2;
}

INCLUDE_ASM("asm/ovl/effect_335/nonmatchings/effect_335_4BFC", func_801A6C78);

INCLUDE_ASM("asm/ovl/effect_335/nonmatchings/effect_335_4BFC", func_801A7214);

static func_801A7214_arg0 *func_801A7414(s32 (*arg0)(func_801A7214_arg0 *)) {
    func_801A7214_arg0 *task;
    s32 i;

    for (i = 0; i < D_801DB084_COUNT; i++) {
        if (D_801DB084[i].unk0 == 0) {
            break;
        }
    }
    if (i < D_801DB084_COUNT) {
        D_801DB084[i].unk0 = -1;
        task = func_800B2A84(&D_801D9D14, arg0);
        task->unkC = 0;
        task->unkE = i;
        return task;
    }
    return NULL;
}

static void func_801A749C(BattleEffectSlot *arg0, BattleEffectSlot *arg1, EffectMesh *arg2, func_801A749C_arg3 *arg3, s32 arg4) {
    func_800B3B54(arg1, func_800B3B54(arg0, arg2, (func_800B3B54_arg2 *)((u8 *)arg3 + arg3->unk4)),
                  (func_800B3B54_arg2 *)((u8 *)arg3 + arg3->unk8));
    func_800C2AB0(arg0, arg4);
    func_800C2AB0(arg1, 1);
}

INCLUDE_ASM("asm/ovl/effect_335/nonmatchings/effect_335_4BFC", func_801A7520);

static void func_801A7C44(void) {
    BattleSpritePrim *prim;
    s32 i;
    s16 scale;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801D2210;
    prim->flags = 0;
    for (i = 0; i < D_801DA044_COUNT; i++) {
        if (D_801DA044[i].unk0 >= 0) {
            prim->frame = D_801DA044[i].unk0;
            scale = D_801DA044[i].unk2;
            func_800C96E4(&D_801DA044[i].unk4, scale, -(scale >> 4));
            D_801D9D28 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801D9D28);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801DA044[i].unk0++;
                if ((s16)prim->nextOffset < 0) {
                    D_801DA044[i].unk0 = -1;
                }
            }
        }
    }
    prim->anim = &D_801D24E0;
    for (i = 0; i < D_801DA224_COUNT; i++) {
        if (D_801DA224[i].unk0 >= 0) {
            prim->frame = D_801DA224[i].unk0;
            scale = D_801DA224[i].unk2;
            func_800C96E4(&D_801DA224[i].unk4, scale, -(scale >> 4));
            D_801D9D28 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801D9D28);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801DA224[i].unk0++;
                if ((s16)prim->nextOffset < 0) {
                    D_801DA224[i].unk0 = -1;
                } else {
                    D_801DA224[i].unk2 -= D_801DA224[i].unk2 >> 5;
                    D_801DA224[i].unk4.vx += D_801DA224[i].unkC.vx;
                    D_801DA224[i].unk4.vy += D_801DA224[i].unkC.vy;
                    D_801DA224[i].unk4.vz += D_801DA224[i].unkC.vz;
                    D_801DA224[i].unkC.vx -= D_801DA224[i].unkC.vx >> 3;
                    D_801DA224[i].unkC.vy -= D_801DA224[i].unkC.vy >> 3;
                    D_801DA224[i].unkC.vz -= D_801DA224[i].unkC.vz >> 3;
                }
            }
        }
    }
    prim->anim = &D_801D23BC;
    prim->flags = BATTLE_SPRITE_FLAG_COLOUR;
    for (i = 0; i < D_801DA544_COUNT; i++) {
        if (D_801DA544[i].unk0 >= 0) {
            prim->frame = D_801DA544[i].unk0;

            *(u32 *)&prim->colour = D_801D8DB4[D_801DA544[i].unkC];
            scale = D_801DA544[i].unk2;
            func_800C96E4(&D_801DA544[i].unk4, scale, -(scale >> 4));
            D_801D9D28 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801D9D28);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801DA544[i].unk0++;
                if ((s16)prim->nextOffset < 0) {
                    D_801DA544[i].unk0 = -1;
                } else {
                    D_801DA544[i].unk4.vy += D_801DA544[i].unk4.pad;
                    D_801DA544[i].unkC++;
                    if (D_801DA544[i].unkC >= D_801D8DB4_COUNT) {
                        D_801DA544[i].unkC = 0;
                    }
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
}

INCLUDE_ASM("asm/ovl/effect_335/nonmatchings/effect_335_4BFC", func_801A7FC8);
