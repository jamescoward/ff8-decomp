/**
 * @file effect_251.c
 * @brief Demon Slice
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_251_4158.h"
#include "effect.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "effect/effect_251.h"
#include "effect/effect_251_3BEC.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ s16 unk20;
} func_801A0088_arg0; /* 0x24 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ u8 pad18[0x4];
    /** 0x1C */ s16 unk1C;
} func_801A0208_arg0; /* 0x20 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ u8 pad18[0x4];
    /** 0x1C */ s16 unk1C;
} func_801A0338_arg0; /* 0x20 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ u8 pad10[0x10];
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
} func_801A096C_arg0; /* 0x24 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
} func_801A0DB4_entry; /* 0x14 */

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x010 */ func_801A0DB4_entry unk10[7];
    /** 0x09C */ SVECTOR unk9C[8];
    /** 0x0DC */ SVECTOR unkDC[8];
    /** 0x11C */ SVECTOR unk11C[32];
    /** 0x21C */ SVECTOR unk21C[32];
    /** 0x31C */ SVECTOR unk31C;
    /** 0x324 */ SVECTOR unk324;
    /** 0x32C */ VECTOR unk32C;
    /** 0x33C */ VECTOR unk33C;
} func_801A0DB4_arg0; /* 0x34C */

typedef struct {
    /** 0x00 */ u8 pad0[0x8];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u8 pad18[0x4];
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ SVECTOR unk28;
    /** 0x30 */ VECTOR unk30;
} func_801A0DB4_work; /* 0x40 */

typedef struct {
    /** 0x0 */ VECTOR unk0[25];
} func_801A0DB4_spline; /* 0x190 */

extern BattleSpriteAnim D_801B27E8;
extern BattleSpriteAnim D_801B2994;
extern BattleSpriteAnim D_801B2B40;
extern func_800B2A84_List D_801B2744;
extern func_800B2A84_List D_801B2CEC;

static s32 func_801A096C(func_801A096C_arg0 *arg0);

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    return func_801A716C(arg0);
}

void func_801A0020(BattleEffectSlot *arg0) {
    func_801A096C_arg0 *task = func_800B2A84(&D_801B2CEC, func_801A096C);

    task->unkC = 0;
    task->unkE = 0;
    task->unk22 = 0;
    task->unk20 = arg0 - D_800EF2D0;
}

static s32 func_801A0088(func_801A0088_arg0 *arg0) {
    BattleSpritePrim *prim;
    void *head;
    u32 frame;

    if (arg0->unkE > 0) {
        if (D_801A7274 != 0) {
            return 0;
        }
        arg0->unkE--;
    } else {
        func_800C96E4(&arg0->unk10, arg0->unk20, -(arg0->unk20 >> 3));
        prim = func_800B3698(sizeof(BattleSpritePrim));
        prim->anim = func_800C94B8(5);
        prim->frame = 9 - arg0->unkC;
        prim->clutRow[0] = 4;
        prim->flags = BATTLE_SPRITE_FLAG_KEEP_CLUT0;
        head = D_801B2724;
        D_801B2724 = func_800C9E10(prim, D_800FA5E8->ot, 2, head);
        func_800B36B8(sizeof(BattleSpritePrim));
        if (D_801A7274 != 0) {
            return 0;
        }
        frame = arg0->unkC - 1;
        arg0->unk10.vx += arg0->unk18.vx;
        arg0->unk18.vx -= arg0->unk18.vx >> 4;
        arg0->unkC = frame;
        arg0->unk10.vy += arg0->unk18.vy;
        arg0->unk18.vy += arg0->unk18.vy >> 4;
        arg0->unk10.vz += arg0->unk18.vz;
        arg0->unk18.vz -= arg0->unk18.vz >> 4;
        arg0->unk20 -= 0x40;
        return (frame >> 14) & 2;
    }
    return 0;
}

static s32 func_801A0208(func_801A0208_arg0 *arg0) {
    BattleSpritePrim *prim;
    s16 frame;
    void *head;

    if (arg0->unkE > 0) {
        if (D_801A7274 != 0) {
            return 0;
        }
        arg0->unkE--;
    } else {
        func_800C96E4(&arg0->unk10, arg0->unk1C, -(arg0->unk1C >> 3));
        prim = func_800B3698(sizeof(BattleSpritePrim));
        prim->anim = &D_801B2B40;
        prim->frame = arg0->unkC;
        prim->flags = 0;
        head = D_801B2724;
        D_801B2724 = func_800C9E10(prim, D_800FA5E8->ot, 2, head);
        func_800B36B8(sizeof(BattleSpritePrim));
        if (D_801A7274 != 0) {
            return 0;
        }
        frame = arg0->unkC + 1;
        arg0->unk10.vy += arg0->unk10.pad;
        arg0->unk10.pad += arg0->unk10.pad >> 5;
        arg0->unk1C -= arg0->unk1C >> 6;
        arg0->unkC = frame;
        return (frame > 15) * 2;
    }
    return 0;
}

static s32 func_801A0338(func_801A0338_arg0 *arg0) {
    BattleSpritePrim *prim;
    func_801A0208_arg0 *spark;
    func_801A0088_arg0 *ember;
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    s32 i;
    s32 shade;
    s16 frame;
    void *head;

    if (arg0->unkE > 0) {
        if (D_801A7274 != 0) {
            return 0;
        }
        arg0->unkE--;
        return 0;
    }
    func_800C96E4(&arg0->unk10, arg0->unk1C, -(arg0->unk1C >> 4));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801B27E8;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    head = D_801B2724;
    D_801B2724 = func_800C9E10(prim, D_800FA5E8->ot, 2, head);

    rot.vx = ONE / 4;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.pad;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = arg0->unk1C;
    scale.vz = ONE;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    shade = arg0->unk10.vy;
    if (shade < -2000) {
        shade = -2000;
    }
    shade = shade * ONE / -2000;
    shade = 160 - shade * 160 / ONE;
    prim->anim = &D_801B2994;
    prim->frame = arg0->unkC;
    prim->colour.b = shade;
    prim->colour.g = shade;
    prim->colour.r = shade;
    prim->flags = BATTLE_SPRITE_FLAG_COLOUR | BATTLE_SPRITE_FLAG_UV_INSET;
    head = D_801B2724;
    D_801B2724 = func_800C9E10(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_801A7274 != 0) {
        return 0;
    }
    if (arg0->unkC == 0) {
        for (i = 0; i < 4; i++) {
            spark = func_800B2A84(&D_801B2CEC, func_801A0208);
            spark->unkC = 0;
            spark->unkE = i + rand() % 6;
            spark->unk10 = arg0->unk10;
            spark->unk10.vx += -150 + rand() % 300;
            spark->unk10.vy -= rand() % 100;
            spark->unk10.vz += -150 + rand() % 300;
            spark->unk10.pad = -(rand() % 30 + 20);
            spark->unk1C = rand() % 1280 + 2560;
        }
        for (i = 0; i < 10; i++) {
            ember = func_800B2A84(&D_801B2CEC, func_801A0088);
            ember->unkC = rand() % 4 + 5;
            ember->unkE = i + rand() % 4;
            ember->unk10 = arg0->unk10;
            ember->unk10.vx += -200 + rand() % 400;
            ember->unk10.vy -= rand() % 200;
            ember->unk10.vz += -200 + rand() % 400;
            ember->unk18.vx = rand() % 80 - 40;
            ember->unk18.vy = -(rand() % 50 + 20);
            ember->unk18.vz = rand() % 80 - 40;
            ember->unk20 = rand() % 1536 + 2304;
        }
    }
    frame = arg0->unkC + 1;
    arg0->unkC = frame;
    return (frame > 15) * 2;
}

static s32 func_801A096C(func_801A096C_arg0 *arg0) {
    SVECTOR pos;
    func_801A0338_arg0 *burst;
    s32 range;
    s32 i;

    if (D_801A7274 != 0) {
        return 0;
    }
    if (arg0->unkC == 1) {
        range = D_800EF2D0[arg0->unk20].unk026 * 175 >> 8;
        if (range > 1000) {
            range = 1000;
        }
        func_800C6DEC(&D_800EF2D0[arg0->unk20], &pos);
        for (i = 0; i < 4; i++) {
            burst = func_800B2A84(&D_801B2CEC, func_801A0338);
            burst->unkC = 0;
            burst->unkE = i * 2 + rand() % 6;
            burst->unk10 = pos;
            burst->unk10.vx += rand() % range - (range >> 1);
            burst->unk10.vy += rand() % range - (range >> 1);
            burst->unk10.vz += rand() % range - (range >> 1);
            burst->unk10.pad = D_800EF2D0[arg0->unk20].unk024;
            if (burst->unk10.vy > burst->unk10.pad - 550) {
                burst->unk10.vy += -500 - rand() % 300;
            }
            burst->unk1C = rand() % 1536 + 3328;
        }
    }
    if (arg0->unkC == 6) {
        func_800C6DEC(&D_800EF2D0[arg0->unk20], &pos);
    }
    return (++arg0->unkC > 21) * 2;
}

static void func_801A0C44(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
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

static void func_801A0CFC(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    func_801A0C44(&arg0->unk060, arg1, arg2, arg3);
    ApplyMatrixLV(&arg0->mtx, arg2, arg2);
    VectorNormal(arg2, arg2);
    ApplyMatrixSV(&arg0->mtx, arg3, arg3);
    arg3->vx += arg0->mtx.t[0];
    arg3->vy += arg0->mtx.t[1];
    arg3->vz += arg0->mtx.t[2];
}

static s32 func_801A0DB4(func_801A0DB4_arg0 *arg0) {
    func_801A0DB4_work *work = func_800B3698(sizeof(func_801A0DB4_work));
    VECTOR *spline;
    POLY_G4 *quad;
    POLY_G4 *second;
    s32 points;
    s32 count;
    s32 shift;
    s32 i;

    func_801A0CFC(&D_800EF2D0[4], 1, &work->unk30, &work->unk20);
    work->unk28.vx = work->unk20.vx + ((work->unk30.vx * 777) >> 12);
    work->unk28.vy = work->unk20.vy + ((work->unk30.vy * 777) >> 12);
    work->unk28.vz = work->unk20.vz + ((work->unk30.vz * 777) >> 12);
    i = arg0->unkC % 7;
    arg0->unk10[i].unk0 = 1;
    arg0->unk10[i].unk4 = work->unk20;
    arg0->unk10[i].unkC = work->unk28;
    if (arg0->unkC > 12) {
        count = 20 - arg0->unkC;
    } else {
        count = 7;
    }
    for (points = 0; points < count; points++) {
        if (arg0->unk10[i].unk0 == 0) {
            break;
        }
        arg0->unk9C[points] = arg0->unk10[i].unk4;
        arg0->unkDC[points] = arg0->unk10[i].unkC;
        if (--i < 0) {
            i = 6;
        }
    }
    if (points >= 2) {
        spline = func_800B3698(sizeof(func_801A0DB4_spline));
        func_800C7134(points, arg0->unk9C, spline);
        for (i = 0; i < 32; i++) {
            func_800C71D8(points, (func_800C71D8_arg1 *)spline, &arg0->unk11C[i], (i << 12) / 31);
        }
        func_800C7134(points, arg0->unkDC, spline);
        for (i = 0; i < 32; i++) {
            func_800C71D8(points, (func_800C71D8_arg1 *)spline, &arg0->unk21C[i], (i << 12) / 31);
        }
        func_800B36B8(sizeof(func_801A0DB4_spline));
        arg0->unk31C = arg0->unk21C[0];
        arg0->unk32C.vx = arg0->unk21C[0].vx - arg0->unk21C[1].vx;
        arg0->unk32C.vy = arg0->unk21C[0].vy - arg0->unk21C[1].vy;
        arg0->unk32C.vz = arg0->unk21C[0].vz - arg0->unk21C[1].vz;
        VectorNormal(&arg0->unk32C, &arg0->unk32C);
        shift = 2;
        i = 0;
        arg0->unk324 = arg0->unk11C[0];
        arg0->unk33C.vx = arg0->unk31C.vx - arg0->unk324.vx;
        arg0->unk33C.vy = arg0->unk31C.vy - arg0->unk324.vy;
        arg0->unk33C.vz = arg0->unk31C.vz - arg0->unk324.vz;
        VectorNormal(&arg0->unk33C, &arg0->unk33C);
        SetRotMatrix(&D_800F02C8);
        SetTransMatrix(&D_800F02C8);
        SetFarColor(0, 0, 0);
        quad = D_801B2724;
        second = quad + 1;
        work->unk1C = work->unk14 = 0x3A185820;
        for (; i < 30; i++) {
            work->unk10 = work->unk14;
            quad->tag = 0x8000000;
            gte_ldv3(&arg0->unk11C[i], &arg0->unk11C[i + 1], &arg0->unk21C[i]);
            gte_rtpt();
            gte_stflg(&work->unkC);
            if (!(work->unkC & 0x60000)) {
                gte_stsxy3(&quad->x0, &quad->x1, &quad->x2);
                gte_ldv0(&arg0->unk21C[i + 1]);
                gte_rtps();
                count = (i << 12) / 30;
                gte_stsxy(&quad->x3);
                gte_avsz4();
                gte_stotz(&work->unk8);
                gte_lddp(count);
                gte_ldrgb(&work->unk1C);
                gte_dpcs();
                gte_strgb(&work->unk14);
                *(u32 *)&quad->r0 = *(u32 *)&quad->r2 = work->unk10;
                *(u32 *)&quad->r1 = *(u32 *)&quad->r3 = work->unk14;
                addPrim(&D_800FA5E8->ot[work->unk8 >> shift], quad);
                second->tag = 0x8000000;
                *(u32 *)&second->r0 = *(u32 *)&second->r1 = 0x3A000000;
                *(u32 *)&second->r2 = work->unk10;
                *(u32 *)&second->r3 = work->unk14;
                *(s32 *)&second->x0 = *(s32 *)&quad->x0;
                *(s32 *)&second->x1 = *(s32 *)&quad->x1;
                *(s32 *)&second->x2 = *(s32 *)&quad->x2;
                *(s32 *)&second->x3 = *(s32 *)&quad->x3;
                addPrim(&D_800FA5E8->ot[work->unk8 >> shift], second);
                quad += 2;
                second += 2;
            }
        }
        D_801B2724 = second;
    }
    func_800B36B8(sizeof(func_801A0DB4_work));
    if (D_801A7274 != 0) {
        return 0;
    }
    return (++arg0->unkC > 18) * 2;
}

void func_801A1460(void) {
    func_801A0DB4_arg0 *task = func_800B2A84(&D_801B2744, func_801A0DB4);
    s32 i;

    task->unkC = 0;
    for (i = 0; i < 7; i++) {
        task->unk10[i].unk0 = 0;
    }
}
