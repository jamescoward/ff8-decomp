/**
 * @file effect_287_3C54.c
 * @brief Mega Pulse Cannon
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/effect_287.h"
#include "effect/effect_287_2D2C.h"
#include "effect/effect_287_3C54.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"

extern func_800B2A84_List D_801B1794;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ u8 unkC;
    /** 0x0D */ u8 unkD;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR *unk18;
    /** 0x1C */ EffectMesh *unk1C;
    /** 0x20 */ DVECTOR unk20[8];
} func_801A492C_arg0;

s32 func_801A492C(func_801A492C_arg0 *arg0);

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A5780_arg0;

s32 func_801A5780(func_801A5780_arg0 *arg0);

extern u8 D_801B1930[][128];

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ DVECTOR unk8;
    /** 0x0C */ u8 padC[0x2];
    /** 0x0E */ s16 unkE;
} func_801A4100_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ BattleSpriteAnim *unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
} func_801A3E70_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s32 unk14[111];
} func_801A406C_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[2];
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
} func_801A3F50_arg0; /* 0x20 */

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ s16 unkE;
    /** 0x010 */ VECTOR unk10;
    /** 0x020 */ BattleEffectSlot *unk20[3];
    /** 0x02C */ s32 unk2C[(0x8F0 - 0x2C) / 4];
    /** 0x8F0 */ s32 unk8F0[(0x9A8 - 0x8F0) / 4];
} func_801A5094_arg0; /* 0x9A8 */

typedef struct {
    /** 0x00 */ u8 pad0[0x20];
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ s32 unk30;
    /** 0x34 */ SVECTOR unk34;
} func_801A3D6C_scratch; /* 0x3C */

#define D_801B1928_UNK0_COUNT 64
#define D_801B1928_UNK900_COUNT 16
#define D_801B1928_UNKB00_COUNT 3
#define D_801B1928_UNK1070_COUNT 1
#define D_801B1928_UNK21FF4_COUNT 64

typedef struct {
    /** 0x0000 */ func_801A3E70_arg0 unk0[D_801B1928_UNK0_COUNT];
    /** 0x0900 */ func_801A3F50_arg0 unk900[D_801B1928_UNK900_COUNT];
    /** 0x0B00 */ func_801A406C_arg0 unkB00[D_801B1928_UNKB00_COUNT];
    /** 0x1070 */ func_801A5094_arg0 unk1070[D_801B1928_UNK1070_COUNT];
    /** 0x1A18 */ SVECTOR unk1A18[176];
    /** 0x1F98 */ s16 unk1F98[8];
    /** 0x1FA8 */ D_801B192C_Struct unk1FA8;
    /** 0x1FB0 */ D_801B192C_Entry unk1FB0[8]; // the entries of unk1FA8
    /** 0x1FF0 */ u8 unk1FF0[2][0x10000];
    /** 0x21FF0 */ u8 unk21FF0[4]; // a file is loaded here once unk21FF4 isn't used any more
    /** 0x21FF4 */ func_801A492C_arg0 unk21FF4[D_801B1928_UNK21FF4_COUNT];
} D_801B1928_Struct;

extern func_800B2A84_List D_801B17B4;

extern func_801A5780_arg0 D_801B17C4;

extern u8 D_801B1368[];

extern u8 D_801DFCD4[];

extern D_801B1928_Struct D_801B6AB4;

extern EffectAnimSet *D_801B175C;

extern BattleEffectSlot *D_801B1760;

extern D_801B1928_Struct *D_801B1928;

extern s32 D_801B17E4;

extern s32 D_801B17E8;

extern u8 D_801B17EC[4];

extern SVECTOR D_801B17F0[13][3];

extern SVECTOR D_801B17DC;

extern func_800B2A84_List D_801B1764;

extern func_800B2A84_List D_801B1774;

extern func_800B2A84_List D_801B1784;

extern func_800B2A84_List D_801B17A4;

extern BattleSpriteAnim D_801A5BB4;

extern BattleSpriteAnim D_801A5D54;

extern s32 D_801A5E98[];

extern EffectPoseModel D_801A6090;

extern EffectPoseModel D_801AEF54;

extern EffectPoseModel D_801AF6C8;

extern u8 D_801B1604[];

extern u16 D_801B58B0[];

void func_801A4310(func_801A4100_arg0 *arg0);

void func_801A4558(EffectJoint *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3);

void func_801A3C54(SVECTOR *arg0, VECTOR *arg1) {
    s32 index = arg0->pad;
    EffectJoint *joints = D_801B1760->unk060.mesh->skeleton->joints;
    MATRIX *mtx = &joints[index].mtx;

    gte_SetRotMatrix(mtx);
    gte_SetTransMatrix(mtx);
    gte_ldv0(arg0);
    gte_rt();
    gte_stlvnl(arg1);
}

static void func_801A3CE4(s32 arg0, s32 arg1, SVECTOR *arg2) {
    s32 cosArg0;

    cosArg0 = rcos(arg0);
    arg2->vy = -rsin(arg0);
    arg2->vx = (rsin(arg1) * cosArg0) >> 12;
    arg2->vz = (-rcos(arg1) * cosArg0) >> 12;
}

static s32 func_801A3D6C(BattleEffectSlot *arg0, s32 arg1, SVECTOR *arg2) {
    EffectSkeleton *skeleton;
    EffectJoint *joints;
    EffectJoint *joint;
    func_801A3D6C_scratch *scratch;

    scratch = func_800B3698(sizeof(func_801A3D6C_scratch));
    *(s32 *)&scratch->unk34 = 0; // vx and vy
    skeleton = arg0->unk060.mesh->skeleton;
    joints = skeleton->joints;
    if (arg1 >= FUNC_800B3960_UNK_F0) {
        arg1 = skeleton->unk004[arg1 - FUNC_800B3960_UNK_F0];
    }
    joint = &joints[arg1];
    if (joint->unk000 >= 0) {
        EffectJoint *parent = &joints[joint->unk000];

        scratch->unk34.vz = parent->unk002;
    } else {
        scratch->unk34.vz = 0;
    }
    SetRotMatrix(&joint->mtx);
    SetTransMatrix(&joint->mtx);
    RotTrans(&scratch->unk34, &scratch->unk20, &scratch->unk30);
    arg2->vx = scratch->unk20.vx;
    arg2->vy = scratch->unk20.vy;
    arg2->vz = scratch->unk20.vz;
    func_800B36B8(sizeof(func_801A3D6C_scratch));
    return 0;
}

s32 func_801A3E70(func_801A3E70_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unk14, (s16)arg0->unk10, -(arg0->unk10 >> 2));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801B17D8;
    prim->anim = arg0->unkC;
    prim->frame = arg0->unk14.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk14.vx += arg0->unk1C.vx;
    arg0->unk14.vy += arg0->unk1C.vy;
    arg0->unk14.vz += arg0->unk1C.vz;
    arg0->unk14.pad++;
    return arg0->unk14.pad >= arg0->unk1C.pad ? 2 : 0;
}

static s32 func_801A3F50(func_801A3F50_arg0 *arg0) {
    MATRIX m;
    BattleEffectPrim *prim;

    prim = func_800B3698(sizeof(BattleEffectPrim));
    RotMatrix(&arg0->unk18, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->dispatch = D_801A5E98;
    prim->flags = 0;
    D_801B17D8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801B17D8);
    func_800B36B8(sizeof(BattleEffectPrim));
    arg0->unk18.vx += arg0->unk18.pad;
    arg0->unk10.vz += 400;
    arg0->unk10.pad += 10;
    arg0->unk10.vy += arg0->unk10.pad;
    if (arg0->unk10.vy > 0) {
        arg0->unk10.pad = -arg0->unk10.pad;
    }
    arg0->unkC++;
    return (arg0->unkC > 9) * 2;
}

s32 func_801A406C(func_801A406C_arg0 *arg0) {
    func_801A2E30_arg2 req;

    effectMatrixSetRotY(0, &req.unk0);
    req.unk0.t[0] = arg0->unkC.vx;
    req.unk0.t[1] = arg0->unkC.vy;
    req.unk0.t[2] = arg0->unkC.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk20 = -0x80;
    req.unk23 = 0;
    req.unk24 = D_801B1928->unk1A18;
    return effectPoseWalk(arg0->unk14, func_801A2E30, (EffectDrawRequest *)&req) == 0 ? 2 : 0;
}

void func_801A4100(func_801A4100_arg0 *arg0, func_801A4100_arg0 *arg1, DVECTOR *arg2, DVECTOR *arg3) {
    s32 dx;
    s32 dy;
    s32 absY;
    s32 absX;
    s32 stepX;
    s32 stepY;
    s32 length;
    s32 push;

    if (arg0->unk0.vz < 0) {
        return;
    }
    if (arg1 != NULL) {
        if (arg1->unk0.vz < 0) {
            return;
        }
        dy = arg1->unk0.vx - arg0->unk0.vx;
        absY = dy < 0 ? -dy : dy;
        if (absY >= 128) {
            absY = 127;
        }
        dx = arg0->unk0.vy - arg1->unk0.vy;
        absX = dx < 0 ? -dx : dx;
        if (absX >= 128) {
            absX = 127;
        }
        length = D_801B1930[absX][absY];
        if (arg2 != NULL) {
            if (length == 0) {
                dx = arg3->vx = arg2->vx;
                dy = arg3->vy = arg2->vy;
            } else {
                stepX = (dx << 12) / length;
                stepY = (dy << 12) / length;
                dx = stepX + arg2->vx;
                dy = stepY + arg2->vy;
                arg3->vx = stepX;
                arg3->vy = stepY;
                if (dx == 0 && dy == 0) {
                    dx = stepX * 2;
                    dy = stepY * 2;
                }
                length = (dx * dx + dy * dy) >> 13;
                length = 0x4000 - length;
                dx = (dx * length) >> 13;
                dy = (dy * length) >> 13;
            }
        } else {
            if (length == 0) {
                arg0->unk0.vz = -1;
                return;
            }
            dx = (dx << 12) / length;
            dy = (dy << 12) / length;
            arg3->vx = dx;
            arg3->vy = dy;
        }
        push = 0x2080 / (arg0->unk0.vz + 0x400);
        dx = (dx * push) >> 12;
        dy = (dy * push) >> 12;
    } else {
        dx = dy = 0;
    }
    arg0->unk8.vx = arg0->unk0.vx + dx;
    arg0->unk0.vx -= dx;
    arg0->unk8.vy = arg0->unk0.vy + dy;
    arg0->unk0.vy -= dy;
}

#ifdef NON_MATCHING
void func_801A4310(func_801A4100_arg0 *arg0) {
    DVECTOR step;
    func_801A4100_arg0 *point = arg0;
    func_801A4100_arg0 *next;
    POLY_GT4 *poly;
    u32 *ot;
    s32 depth;
    s32 shade;
    s32 i;

    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    for (i = 0; i < 8; i++, point++) {
        gte_ldv0(&point->unk0);
        gte_rtps();
        gte_stsxy(&point->unk0);
        gte_stszotz(&depth);
        point->unk0.vz = depth;
    }
    point = &arg0[1];
    func_801A4100(arg0, point, NULL, &step);
    for (i = 0; i < 6; i++, point++) {
        func_801A4100(point, point + 1, &step, &step);
    }
    func_801A4100(point, NULL, &step, NULL);
    point = arg0;
    for (i = 0; i < 7; i++, point = next) {
        next = point + 1;
        if (point->unk0.vz > 0 && next->unk0.vz > 0) {
            poly = (POLY_GT4 *)D_800FA5F0;
            D_800FA5F0 = (s32)(poly + 1);
            *(s32 *)&poly->x0 = *(s32 *)&point->unk0;
            *(s32 *)&poly->x1 = *(s32 *)&point->unk8;
            *(s32 *)&poly->u0 = 0x3E14C048;
            *(s32 *)&poly->u1 = 0xB9C078;
            *(s16 *)&poly->u2 = -0x3FB8;
            *(s16 *)&poly->u3 = -0x3F88;
            *(s32 *)&poly->x2 = *(s32 *)&next->unk0;
            *(s32 *)&poly->x3 = *(s32 *)&next->unk8;
            shade = point->unkE;
            *(s32 *)&poly->r0 = *(s32 *)&poly->r1 = (shade << 16) | (shade << 8) | shade;
            shade = next->unkE;
            setPolyGT4(poly);
            setSemiTrans(poly, 1);
            *(s32 *)&poly->r2 = *(s32 *)&poly->r3 = (shade << 16) | (shade << 8) | shade;
            ot = &D_800FA5E8->ot[(point->unk0.vz + next->unk0.vz) >> 3];
            addPrim(ot, poly);
        }
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287_3C54", func_801A4310);
#endif

#ifdef NON_MATCHING
void func_801A4558(EffectJoint *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
    SVECTOR corners[3];
    VECTOR edge0;
    VECTOR edge1;
    VECTOR normal;
    VECTOR squares;
    s32 zeros;
    MATRIX *mtx;
    s32 largest;
    s32 length;
    s32 shift;
    s32 half;
    s32 i;

    for (i = 0; i < 3; i++) {
        mtx = &arg0[arg1[i].pad].mtx;
        gte_SetRotMatrix(mtx);
        gte_SetTransMatrix(mtx);
        gte_ldv0(&arg1[i]);
        gte_rt();
        gte_stsv(&corners[i]);
    }
    edge0.vx = corners[0].vx - corners[1].vx;
    edge0.vy = corners[0].vy - corners[1].vy;
    edge0.vz = corners[0].vz - corners[1].vz;
    edge1.vx = corners[2].vx - corners[0].vx;
    edge1.vy = corners[2].vy - corners[0].vy;
    edge1.vz = corners[2].vz - corners[0].vz;
    gte_ldopv1(&edge0);
    gte_ldopv2(&edge1);
    gte_op0();
    gte_stlvnl(&normal);
    largest = ABS(normal.vx);
    if (largest < ABS(normal.vy)) {
        largest = ABS(normal.vy);
    }
    if (largest < ABS(normal.vz)) {
        largest = ABS(normal.vz);
    }
    gte_ldlzc(largest);
    // The middle of the three corners: 21845 is a third of 65536.
    arg2->vx = ((corners[0].vx + corners[1].vx + corners[2].vx) * 21845) >> 16;
    arg2->vy = ((corners[0].vy + corners[1].vy + corners[2].vy) * 21845) >> 16;
    arg2->vz = ((corners[0].vz + corners[1].vz + corners[2].vz) * 21845) >> 16;
    gte_stlzc(&zeros);
    if (zeros < 18) {
        zeros = 18 - zeros;
        normal.vx >>= zeros;
        normal.vy >>= zeros;
        normal.vz >>= zeros;
    }
    gte_ldlvl(&normal);
    gte_SQR(0);
    gte_stlvnl(&squares);
    length = squares.vx + squares.vy + squares.vz;
    gte_ldlzc(length);
    gte_nop();
    gte_nop();
    gte_stlzc(&zeros);
    zeros &= ~1;
    shift = zeros - 24;
    half = (31 - zeros) >> 1;
    if (shift <= 0) {
        shift = length >> (24 - zeros);
    } else {
        shift = length << shift;
    }
    length = (D_801B58B0[shift] << half) >> 12;
    arg3->vx = (normal.vx << 12) / length;
    arg3->vy = (normal.vy << 12) / length;
    arg3->vz = (normal.vz << 12) / length;
}
#else
INCLUDE_ASM("asm/ovl/effect_287/nonmatchings/effect_287_3C54", func_801A4558);
#endif

static s32 func_801A4900(void) {

    D_801B17E4 = (D_801B17E4 * 128 - D_801B17E4 - D_801B17E4 - D_801B17E4 + 14) & 0x7FFF;
    return D_801B17E4;
}

s32 func_801A492C(func_801A492C_arg0 *arg0) {
    SVECTOR from;
    SVECTOR mid;
    SVECTOR to;
    VECTOR diff;
    s32 zeros;
    EffectJoint *joints = arg0->unk1C->skeleton->joints;
    func_801A4100_arg0 *points;
    func_801A4100_arg0 *point;
    MATRIX *mtx;
    s32 length;
    s32 dist;
    s32 half;
    s32 value;
    DVECTOR *level;
    s32 weight;
    s32 bend;
    s32 done;
    s32 i;

    if (arg0->unkD == 0) {
        func_801A4558(joints, arg0->unk18, &from, &mid);
        mtx = &joints[arg0->unk10.pad].mtx;
        gte_SetRotMatrix(mtx);
        gte_SetTransMatrix(mtx);
        gte_ldv0(&arg0->unk10);
        gte_rt();
        gte_stsv(&to);
        diff.vx = to.vx - from.vx;
        diff.vy = to.vy - from.vy;
        diff.vz = to.vz - from.vz;
        gte_ldlvl(&diff);
        gte_SQR(0);
        gte_stlvnl(&diff);
        dist = diff.vx + diff.vy + diff.vz;
        gte_ldlzc(dist);
        gte_nop();
        gte_nop();
        gte_stlzc(&zeros);
        zeros &= ~1;
        value = zeros - 24;
        half = (31 - zeros) >> 1;
        if (value <= 0) {
            value = dist >> (24 - zeros);
        } else {
            value = dist << value;
        }
        dist = D_801B58B0[value] << half;
        length = dist >> 12;
        dist >>= arg0->unkE;
        gte_lddp(dist);
        gte_ldsv(&mid);
        gte_gpf1();
        gte_stsv(&mid);
        mid.vx += from.vx;
        mid.vy += from.vy;
        mid.vz += from.vz;
    } else {
        mtx = &joints[arg0->unk18->pad].mtx;
        gte_SetRotMatrix(mtx);
        gte_SetTransMatrix(mtx);
        gte_ldv0(arg0->unk18);
        gte_rt();
        gte_stsv(&from);
        mid = from;
        mtx = &joints[arg0->unk10.pad].mtx;
        gte_SetRotMatrix(mtx);
        gte_SetTransMatrix(mtx);
        gte_ldv0(&arg0->unk10);
        gte_rt();
        gte_stsv(&to);
        length = 0x800;
    }
    points = func_800B3698(8 * sizeof(func_801A4100_arg0));
    points[0].unk0 = from;
    points[0].unkE = arg0->unk20[0].vx;
    points[7].unk0 = to;
    points[7].unkE = arg0->unk20[7].vx;
    point = &points[1];
    level = &arg0->unk20[1];
    for (i = 1; i < 7; level++, i++, point++) {
        SVECTOR blend;

        weight = (i << 12) / 7;
        gte_lddp(0x1000 - weight);
        gte_ldsv(&from);
        gte_gpf1();
        gte_lddp(weight);
        gte_ldsv(&mid);
        gte_gpl1();
        gte_stsv(&blend);
        gte_lddp(0x1000 - weight);
        gte_ldsv(&blend);
        gte_gpf1();
        gte_lddp(weight);
        gte_ldsv(&to);
        gte_gpl1();
        gte_stsv(&point->unk0);
        point->unkE = level->vx;
    }
    point = &points[1];
    for (i = 1; i < 7; i++, point++) {
        bend = (D_801B1928->unk1F98[i] * length) >> 12;
        point->unk0.vx += ((func_801A4900() - 0x4000) * bend) >> 18;
        point->unk0.vy += ((func_801A4900() - 0x4000) * bend) >> 18;
        point->unk0.vz += ((func_801A4900() - 0x4000) * bend) >> 18;
    }
    func_801A4310(points);
    func_800B36B8(8 * sizeof(func_801A4100_arg0));
    if (arg0->unkC >= 10) {
        level = arg0->unk20;
        for (i = 0, done = 0; i < 8; i++, level++) {
            level->vx -= (0x1400 - D_801B1928->unk1F98[i]) >> arg0->unkF;
            if (level->vx < 0) {
                level->vx = 0;
            } else {
                done++;
            }
        }
        if (done < 2) {
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

s32 func_801A4FC0(EffectMesh *arg0, SVECTOR *arg1, SVECTOR *arg2, s32 arg3, s32 arg4, s32 arg5) {
    func_801A492C_arg0 *task;
    DVECTOR *point;
    s32 i;

    task = func_800B2A84(&D_801B1794, func_801A492C);
    if (task != NULL) {
        task->unkC = 0;
        task->unkE = arg4;
        task->unkF = arg5;
        task->unkD = arg3;
        task->unk10 = *arg2;
        task->unk18 = arg1;
        task->unk1C = arg0;
        for (point = task->unk20, i = 0; i < 8; i++, point++) {
            point->vx = 0x80;
            point->vy = 0;
        }
    }
    return 1;
}

static s32 func_801A5094(func_801A5094_arg0 *arg0) {
    func_801A2E30_arg2 req;
    VECTOR pos;
    SVECTOR unused[2]; // never used, but the stack frame only matches the original with it
    MATRIX m;
    func_801A3E70_arg0 *sprite;
    func_801A3E70_arg0 *spark;
    func_801A3F50_arg0 *stone;
    func_801A406C_arg0 *hit;
    u32 time;
    u32 step;
    s32 angle;
    s32 turn;
    s32 radius;
    s32 target;
    s32 i;
    s32 j;

    D_801B1760->flags &= ~BATTLE_SLOT_FLAG_UNK08;
    time = arg0->unkC;
    if (time < 75) {
        if (time < 36) {
            func_801A3C54(&D_801B17DC, &pos);
            arg0->unk10 = pos;
        } else {
            pos = arg0->unk10;
        }
        if (time < 30) {
            func_801A4FC0(D_801B1760->unk060.mesh, D_801B17F0[time % 13], &D_801B17DC, 0, 12, 7);
            D_801B1760->flags |= BATTLE_SLOT_FLAG_UNK08;
        } else if (time < 60) {
            if (time - 32 < 6) {
                // The match needs the loop to count down.
                for (i = 5; i != -1; i--) {
                    sprite = func_800B2A84(&D_801B1764, func_801A3E70);
                    if (sprite != NULL) {
                        sprite->unkC = &D_801A5D54;
                        func_801A3D6C(D_801B1760, i + 22, &sprite->unk14);
                        sprite->unk1C.vx = sprite->unk1C.vz = 0;
                        sprite->unk1C.vy = -20 - (rand() & 0xF);
                        sprite->unk1C.pad = 12;
                        sprite->unk14.pad = 0;
                        sprite->unk10 = (rand() & 0x3FF) + 0x1000;
                    }
                }
            }
            if (time == 30) {
                D_801B1794.unk0 = D_801B1794.unk4 = NULL;
            }
            if (!(time & 1)) {
                stone = func_800B2A84(&D_801B1774, func_801A3F50);
                if (stone != NULL) {
                    angle = rand() & 0x7FF;
                    stone->unk10.vx = D_801B1760->pos.vx + (rcos(angle) >> 1);
                    stone->unk10.vz = D_801B1760->pos.vz - (rsin(angle) >> 1) + 5000;
                    stone->unk10.vy = 0;
                    stone->unk10.pad = -(rand() & 0x1F) - 32;
                    stone->unk18.vx = rand();
                    stone->unk18.vy = rand();
                    stone->unk18.vz = rand();
                    stone->unk18.pad = (rand() & 0x1FF) + 0x200;
                }
            }
        }
        if (time > 32) {
            step = time - 33;
            if (step < 8) {
                D_801B17E8 = step << 8;
            } else {
                step = time - 59;
                if (step < 16) {
                    D_801B17E8 = (16 - step) << 7;
                } else {
                    D_801B17E8 = 0x800;
                }
            }
        }
        m.t[0] = pos.vx;
        m.t[1] = pos.vy;
        m.t[2] = pos.vz;
        effectMatrixSetRotY(D_801B1760->facing, &m);
        if (time < 8) {
            // The match needs j set ahead of the call, and the loop to count down.
            j = 4;
            SetRotMatrix(&m);
            for (; j != 0; j--) {
                spark = func_800B2A84(&D_801B1764, func_801A3E70);
                if (spark == NULL) {
                    break;
                }
                spark->unkC = &D_801A5BB4;
                turn = (j << 10) + (rand() & 0x3F) - 32 + (time << 7);
                radius = (rand() & 0x7FF) + 0x400;
                spark->unk14.vx = rsin(turn) * radius >> 12;
                spark->unk14.vy = rcos(turn) * radius >> 12;
                spark->unk14.vz = (rand() & 0xFF) - 128;
                gte_ldv0(&spark->unk14);
                gte_mvmva(1, 0, 0, 3, 0);
                gte_stsv(&spark->unk14);
                spark->unk1C.pad = 14;
                spark->unk1C.vx = -spark->unk14.vx / 14;
                spark->unk1C.vy = -spark->unk14.vy / 14;
                spark->unk1C.vz = -spark->unk14.vz / 14;
                spark->unk14.vx += m.t[0];
                spark->unk14.vy += m.t[1];
                spark->unk14.vz += m.t[2];
                spark->unk14.pad = 0;
                spark->unk10 = 2000;
            }
        }
        CompMatrix(&D_800F02C8, &m, &req.unk0);
        req.unk20 = -0x80;
        req.unk24 = D_801B1928->unk1A18;
        req.unk22 = 0;
        req.unk23 = (time << 5) & 0x7F;
        effectPoseWalk(arg0->unk2C, func_801A2E30, (EffectDrawRequest *)&req);
        m.t[1] = D_801B1760->unk024;
        CompMatrix(&D_800F02C8, &m, &req.unk0);
        req.unk22 = 1;
        req.unk23 = (-time << 5) & 0x7F;
        effectPoseWalk(arg0->unk8F0, func_801A2E30, (EffectDrawRequest *)&req);
    }
    time = arg0->unkC - 40;
    if (time < 12 && !(time & 3)) {
        target = D_801B17EC[time >> 2];
        if (target < arg0->unkE) {
            hit = func_800B2A84(&D_801B1784, func_801A406C);
            if (hit != NULL) {
                func_800C6DEC(arg0->unk20[target], &hit->unkC);
                hit->unkC.vz -= 500;
                effectPoseInit(&D_801AF6C8, hit->unk14, sizeof(hit->unk14));
            }
        }
    }
    if (arg0->unkC == 0) {
        func_800C4764(D_801B1604, 0, 0x80);
    }
    if (arg0->unkC == 55) {
        func_801A0128(360, D_801B1928->unk21FF0, 0);
    }
    func_801A0160();
    if (arg0->unkC == 65) {
        func_800C00D8(D_801B175C->anims->parts, D_801B175C->anims->unk010);
    }
    arg0->unkC++;
    if (arg0->unkC >= 75) {
        D_801B17E8 = 0;
        return 2;
    }
    return 0;
}

s32 func_801A5780(func_801A5780_arg0 *arg0) {
    func_801A5094_arg0 *task;
    s32 running;
    s32 i;
    s32 j;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801B17D8 = D_801B1928->unk1FF0[0];
    } else {
        arg0->unk10 = 1;
        D_801B17D8 = D_801B1928->unk1FF0[1];
    }
    D_801B17E8 = 0;
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801B17A4, D_801B1928->unk1070, sizeof(func_801A5094_arg0), D_801B1928_UNK1070_COUNT);
            func_800B2A00(&D_801B1794, D_801B1928->unk21FF4, sizeof(func_801A492C_arg0), D_801B1928_UNK21FF4_COUNT);
            func_800B2A00(&D_801B1784, D_801B1928->unkB00, sizeof(func_801A406C_arg0), D_801B1928_UNKB00_COUNT);
            func_800B2A00(&D_801B1774, D_801B1928->unk900, sizeof(func_801A3F50_arg0), D_801B1928_UNK900_COUNT);
            func_800B2A00(&D_801B1764, D_801B1928->unk0, sizeof(func_801A3E70_arg0), D_801B1928_UNK0_COUNT);
            task = func_800B2A84(&D_801B17A4, func_801A5094);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A5094_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            effectPoseInit(&D_801A6090, task->unk2C, sizeof(task->unk2C));
            effectPoseInit(&D_801AEF54, task->unk8F0, sizeof(task->unk8F0));
            for (i = 0; i < 8; i++) {
                D_801B1928->unk1F98[i] = rsin(i * 2048 / 7);
            }
            task->unkE = D_801B175C->anims->unk010;
            for (j = 0; j < task->unkE; j++) {
                task->unk20[j] = &D_800EF2D0[D_801B175C->anims->parts[j].half[0].unk0];
            }
            func_801A0020(&D_801B1928->unk1FA8);
        }
    }
    if (arg0->unkF != 0) {
        func_800BD1B4(&D_801B1760->unk060, &D_801B1760->mtx);
        running = func_800B2B68(&D_801B17A4);
        func_800B2B68(&D_801B1794);
        func_800BC420(&D_801B1760->unk060);
        func_800B2B68(&D_801B1784);
        func_800B2B68(&D_801B1774);
        func_800B2B68(&D_801B1764);
    }
    func_800C6DB4(D_801B17E8, 0);
    if (arg0->unkF != 0 && running == 0) {
        if (func_801A0294(0) != 0) {
            return 2;
        }
        arg0->unkC = 2;
        return 0;
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A5AD4(EffectAnimSet *arg0) {
    func_801A5780_arg0 *task;

    func_800BB084(&D_801B6AB4);
    func_800BB084(D_801DFCD4);
    D_801B1928 = &D_801B6AB4;
    D_801B17E4 = rand();
    D_801B175C = arg0;
    D_801B1760 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801B17B4, &D_801B17C4, sizeof(D_801B17C4), 1);
    task = func_800B2A84(&D_801B17B4, func_801A5780);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801B1368);
    return &D_801B17B4;
}
