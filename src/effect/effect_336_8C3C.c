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
} func_801ABE0C_arg3;

extern VECTOR D_801DF2A8;

extern SVECTOR D_801DF298;

extern func_800B2A84_List D_801DE6A8;

#define D_801DF2C8_COUNT 12

extern SVECTOR D_801DD808[D_801DF2C8_COUNT];

extern s32 D_801DD7D8[D_801DF2C8_COUNT];

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
} D_801DEBB8_entry;

#define D_801DEBB8_COUNT 40

extern D_801DEBB8_entry D_801DEBB8[D_801DEBB8_COUNT];

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ SVECTOR unk4;
} D_801DE9D8_entry;

#define D_801DE9D8_COUNT 40

extern D_801DE9D8_entry D_801DE9D8[D_801DE9D8_COUNT];

#define D_801DD768_COUNT 24

extern u32 D_801DD768[D_801DD768_COUNT];

extern BattleSpriteAnim D_801D6E94;

extern BattleSpriteAnim D_801D6D70;

extern BattleSpriteAnim D_801D6BC4;

#define D_801DF2C8_UNK1C_COUNT 16

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ VECTOR unk8;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s16 unk1C[D_801DF2C8_UNK1C_COUNT];
    /** 0x3C */ s16 unk3C[D_801DF2C8_UNK1C_COUNT];
    /** 0x5C */ s16 unk5C[D_801DF2C8_UNK1C_COUNT];
    /** 0x7C */ s16 unk7C[D_801DF2C8_UNK1C_COUNT];
} D_801DF2C8_entry;

extern D_801DF2C8_entry D_801DF2C8[D_801DF2C8_COUNT];

extern s32 D_801DE6BC;

extern VECTOR D_801DD7C8;

extern s32 D_801D7B34[];

extern s32 D_801D714C[];

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ u8 pad10[0x1C - 0x10];
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
} func_801AA24C_arg0;

static s32 func_801AA24C(func_801AA24C_arg0 *arg0);

#define FUNC_801A9FD4_COUNT 40

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x10 - 0xE];
} D_801DEED8_entry;

#define D_801DEED8_COUNT 60

extern D_801DEED8_entry D_801DEED8[D_801DEED8_COUNT];

extern s32 D_801DE6C0;

extern s32 D_801DD870;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} func_801A9FD4_arg0;

#define D_801A0444_COUNT 8

extern u16 D_801A0444[D_801A0444_COUNT];

#define D_801A0434_COUNT 8

extern u16 D_801A0434[D_801A0434_COUNT];

extern s32 D_801A02BC[];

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
} func_801A8C3C_arg0;

static s32 func_801A8C3C(func_801A8C3C_arg0 *arg0);

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801A96BC_unk078;

static void func_801A9604(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

static s32 func_801A8C3C(func_801A8C3C_arg0 *arg0) {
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
    prim->dispatch = D_801A02BC;
    prim->unk08.word = 0;
    prim->depth = D_801A0444[arg0->unkC];
    prim->unk18 = D_801A0434[arg0->unk1C];
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 |
                  BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80 | BATTLE_EFFECT_PRIM_FLAG_UNK1000;
    head = D_800FA5F0;
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C++;
    if (arg0->unk1C >= D_801A0434_COUNT) {
        arg0->unk1C = 0;
    }
    arg0->unkC++;
    return (arg0->unkC >= D_801A0444_COUNT) * 2;
}

static s32 func_801A8FD0(func_801A8C3C_arg0 *arg0) {
    SVECTOR center;
    SVECTOR pos;
    VECTOR dir;
    func_801A8C3C_arg0 *task;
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
            task = func_800B2A84(D_800FB408, func_801A8C3C);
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
            task->unk1C = rand() % D_801A0434_COUNT;
            task->unk20 = rand() % 1664 + 128;
        }
    }
    if (arg0->unkC == 1) {
        func_800C744C(&D_800EF2D0[arg0->unk1A], 3);
    }
    arg0->unkC++;
    return (arg0->unkC >= 30) * 2;
}

INCLUDE_ASM("asm/ovl/effect_336/nonmatchings/effect_336_8C3C", func_801A9464);

static void func_801A9604(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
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

static void func_801A96BC(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    MATRIX mtx;

    if (arg0->unk078 != NULL) {
        func_801A9604(arg0->unk078, arg1, arg2, arg3);
        CompMatrix(&arg0->mtx, &((func_801A96BC_unk078 *)arg0->unk078)->unk24, &mtx);
        ApplyMatrixLV(&mtx, arg2, arg2);
        VectorNormal(arg2, arg2);
        ApplyMatrixSV(&mtx, arg3, arg3);
        arg3->vx += mtx.t[0];
        arg3->vy += mtx.t[1];
        arg3->vz += mtx.t[2];
    }
}

static void func_801A9788(SVECTOR *arg0, SVECTOR *arg1, u32 arg2) {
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

INCLUDE_ASM("asm/ovl/effect_336/nonmatchings/effect_336_8C3C", func_801A98A8);

static s32 func_801A9FD4(func_801A9FD4_arg0 *arg0) {
    s32 i;
    s32 j;
    s32 joint;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < D_801DE6C0 - 8) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < FUNC_801A9FD4_COUNT; j++) {
                if (D_801DEED8[j].unk0 < 0) {
                    break;
                }
            }
            if (j >= FUNC_801A9FD4_COUNT) {
                break;
            }
            D_801DEED8[j].unk0 = 0;
            D_801DEED8[j].unk2 = rand() % 768 + 1024;
            joint = D_800EF2D0[D_801DD870].unk060.mesh->skeleton->count;
            if (joint != 0) {
                joint = rand() % joint;
            }
            func_800B3960(&D_800EF2D0[D_801DD870], joint, 0, &D_801DEED8[j].unk4);
            D_801DEED8[j].unk4.pad = rand() % 10 + 2;
            D_801DEED8[j].unkC = arg0->unkE % 24;
        }
    }
    arg0->unkC++;
    arg0->unkE++;
    return (arg0->unkC >= D_801DE6C0 - 1) * 2;
}

static s32 func_801AA24C(func_801AA24C_arg0 *arg0) {
    SVECTOR rot;
    SVECTOR offset;
    MATRIX mtx;
    MATRIX base;
    VECTOR scale;
    VECTOR axis;
    D_801DF2C8_entry *entry = &D_801DF2C8[arg0->unkE];
    BattleEffectPrim *prim;
    s32 i;
    s32 size;
    s32 head;

    func_800C6F88(func_800C6EAC(&D_801DD7C8, &entry->unk8, &axis), &base, &axis);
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
    prim->dispatch = D_801D714C;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 2) {
        prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
        prim->depth = (arg0->unkC - 2) * (ONE / 6);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = D_801DE6BC;
    D_801DE6BC = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    prim->dispatch = D_801D7B34;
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
        head = D_801DE6BC;
        D_801DE6BC = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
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

static s32 func_801AA5D0(func_801A9FD4_arg0 *arg0) {
    SVECTOR pos;
    func_801AA24C_arg0 *task;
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
        if (arg0->unkC == time - D_801DD7D8[i]) {
            task = func_800B2A84(&D_801DE6A8, func_801AA24C);
            task->unkC = 0;
            task->unkE = i;
            task->unk1C = task->unk1E = rand() % 640 + 1024;
            ApplyMatrixSV(&D_800EF2D0[D_801DD870].mtx, &D_801DD808[i], &pos);
            pos.vx += D_801DF298.vx;
            pos.vy += D_801DF298.vy;
            pos.vz += D_801DF298.vz;
            D_801DF2C8[i].unk0 = pos;
            D_801DF2C8[i].unk8 = D_801DF2A8;
            D_801DF2C8[i].unk18 = D_801DF2C8_UNK1C_COUNT;
            for (j = 0; j < D_801DF2C8[i].unk18; j++) {
                D_801DF2C8[i].unk1C[j] = rand() % 4096;
                size = rand();
                size = size % 2048 + 2048;
                D_801DF2C8[i].unk3C[j] = size;
                D_801DF2C8[i].unk5C[j] = (size * 1000 - 300) >> 12;
                D_801DF2C8[i].unk7C[j] = rand() % 200 + 120;
            }
            for (j = 0; j < 3; j++) {
                for (k = 0; k < D_801DE9D8_COUNT; k++) {
                    if (D_801DE9D8[k].unk0 < 0) {
                        break;
                    }
                }
                if (k >= D_801DE9D8_COUNT) {
                    break;
                }
                D_801DE9D8[k].unk0 = 0;
                D_801DE9D8[k].unk2 = rand() % 1536 + 2560;
                D_801DE9D8[k].unk4 = pos;
                D_801DE9D8[k].unk4.vx += rand() % 350 - 175;
                D_801DE9D8[k].unk4.vy += rand() % 350 - 175;
                D_801DE9D8[k].unk4.vz += rand() % 350 - 175;
            }
            for (j = 0; j < 12; j++) {
                for (k = 0; k < D_801DEBB8_COUNT; k++) {
                    if (D_801DEBB8[k].unk0 < 0) {
                        break;
                    }
                }
                if (k >= D_801DEBB8_COUNT) {
                    break;
                }
                D_801DEBB8[k].unk0 = 0;
                D_801DEBB8[k].unk2 = rand() % 2048 + 3072;
                D_801DEBB8[k].unk4 = pos;
                speed = rand() % 200 + 140;
                D_801DEBB8[k].unkC.vx = (speed * D_801DF2A8.vx >> 12) + (rand() % 200 - 100);
                D_801DEBB8[k].unkC.vy = (speed * D_801DF2A8.vy >> 12) + (rand() % 200 - 100);
                D_801DEBB8[k].unkC.vz = (speed * D_801DF2A8.vz >> 12) + (rand() % 200 - 100);
                if (i == 3) {
                    D_801DEBB8[k].unkC.vx = -D_801DEBB8[k].unkC.vx;
                    D_801DEBB8[k].unkC.vy = -D_801DEBB8[k].unkC.vy;
                    D_801DEBB8[k].unkC.vz = -D_801DEBB8[k].unkC.vz;
                }
            }
        }
    }
    arg0->unkC++;
    return (arg0->unkC >= D_801DE6C0 - 1) * 2;
}

INCLUDE_ASM("asm/ovl/effect_336/nonmatchings/effect_336_8C3C", func_801AACB8);

INCLUDE_ASM("asm/ovl/effect_336/nonmatchings/effect_336_8C3C", func_801AAE94);

INCLUDE_ASM("asm/ovl/effect_336/nonmatchings/effect_336_8C3C", func_801AB4C0);

INCLUDE_ASM("asm/ovl/effect_336/nonmatchings/effect_336_8C3C", func_801AB69C);

INCLUDE_ASM("asm/ovl/effect_336/nonmatchings/effect_336_8C3C", func_801ABBC4);

INCLUDE_ASM("asm/ovl/effect_336/nonmatchings/effect_336_8C3C", func_801ABD60);

static void func_801ABE0C(BattleEffectSlot *arg0, BattleEffectSlot *arg1, EffectMesh *arg2, func_801ABE0C_arg3 *arg3, s32 arg4) {
    func_800B3B54(arg1, func_800B3B54(arg0, arg2, (func_800B3B54_arg2 *)((u8 *)arg3 + arg3->unk4)),
                  (func_800B3B54_arg2 *)((u8 *)arg3 + arg3->unk8));
    func_800C2AB0(arg0, arg4);
    func_800C2AB0(arg1, 1);
}

INCLUDE_ASM("asm/ovl/effect_336/nonmatchings/effect_336_8C3C", func_801ABE90);

static void func_801AC5F8(void) {
    BattleSpritePrim *prim;
    s32 i;
    s16 scale;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801D6BC4;
    prim->flags = 0;
    for (i = 0; i < D_801DE9D8_COUNT; i++) {
        if (D_801DE9D8[i].unk0 >= 0) {
            prim->frame = D_801DE9D8[i].unk0;
            scale = D_801DE9D8[i].unk2;
            func_800C96E4(&D_801DE9D8[i].unk4, scale, -(scale >> 4));
            D_801DE6BC = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801DE6BC);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801DE9D8[i].unk0++;
                if ((s16)prim->nextOffset < 0) {
                    D_801DE9D8[i].unk0 = -1;
                }
            }
        }
    }
    prim->anim = &D_801D6E94;
    for (i = 0; i < D_801DEBB8_COUNT; i++) {
        if (D_801DEBB8[i].unk0 >= 0) {
            prim->frame = D_801DEBB8[i].unk0;
            scale = D_801DEBB8[i].unk2;
            func_800C96E4(&D_801DEBB8[i].unk4, scale, -(scale >> 4));
            D_801DE6BC = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801DE6BC);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801DEBB8[i].unk0++;
                if ((s16)prim->nextOffset < 0) {
                    D_801DEBB8[i].unk0 = -1;
                } else {
                    D_801DEBB8[i].unk2 -= D_801DEBB8[i].unk2 >> 5;
                    D_801DEBB8[i].unk4.vx += D_801DEBB8[i].unkC.vx;
                    D_801DEBB8[i].unk4.vy += D_801DEBB8[i].unkC.vy;
                    D_801DEBB8[i].unk4.vz += D_801DEBB8[i].unkC.vz;
                    D_801DEBB8[i].unkC.vx -= D_801DEBB8[i].unkC.vx >> 3;
                    D_801DEBB8[i].unkC.vy -= D_801DEBB8[i].unkC.vy >> 3;
                    D_801DEBB8[i].unkC.vz -= D_801DEBB8[i].unkC.vz >> 3;
                }
            }
        }
    }
    prim->anim = &D_801D6D70;
    prim->flags = BATTLE_SPRITE_FLAG_COLOUR;
    for (i = 0; i < D_801DEED8_COUNT; i++) {
        if (D_801DEED8[i].unk0 >= 0) {
            prim->frame = D_801DEED8[i].unk0;

            *(u32 *)&prim->colour = D_801DD768[D_801DEED8[i].unkC];
            scale = D_801DEED8[i].unk2;
            func_800C96E4(&D_801DEED8[i].unk4, scale, -(scale >> 4));
            D_801DE6BC = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801DE6BC);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801DEED8[i].unk0++;
                if ((s16)prim->nextOffset < 0) {
                    D_801DEED8[i].unk0 = -1;
                } else {
                    D_801DEED8[i].unk4.vy += D_801DEED8[i].unk4.pad;
                    D_801DEED8[i].unkC++;
                    if (D_801DEED8[i].unkC >= D_801DD768_COUNT) {
                        D_801DEED8[i].unkC = 0;
                    }
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
}

INCLUDE_ASM("asm/ovl/effect_336/nonmatchings/effect_336_8C3C", func_801AC97C);
