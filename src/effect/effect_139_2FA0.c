/**
 * @file effect_139_2FA0.c
 * @brief Sonic Wave
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgte.h"
#include "psxsdk/libgpu.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"
#include "effect/effect_139_20E0.h"
#include "effect/effect_139_2FA0.h"
#include "psxsdk/inline_c.h"
#include "effect/gte_func_801A459C.h"
#include "effect/gte_func_801A70DC.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A4B54_arg0;

// A projected vertex with a second point, which is where its texture is read from, and which screen edges it is
// outside of.
typedef struct {
    /** 0x00 */ DVECTOR unk0;
    /** 0x04 */ DVECTOR unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u8 padA[0x2];
} func_801A3314_vertex;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u8 padA[0x2];
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
} func_801A3314_tri;

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ s32 *unk4;
    /** 0x08 */ u8 pad8[0x4];
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 *unk14;
    /** 0x18 */ u32 *unk18;
    /** 0x1C */ func_801A3314_vertex unk1C[4];
} func_801A3314_arg0;

typedef struct {
    /** 0x00 */ s16 vx;
    /** 0x02 */ s16 vy;
    /** 0x04 */ union {
        s32 word;
        struct {
            s32 bit0 : 10;
            s32 bit10 : 10;
            s32 bit20 : 12;
        } parts;
    } unk4;
} func_801A4980_vertex;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ func_801A4980_vertex unk8[201];
} func_801A4980_arg0;

typedef struct {
    /** 0x00 */ DVECTOR unk0;
    /** 0x04 */ u16 unk4[2];
} func_801A4794_vertex;

typedef struct {
    /** 0x00 */ func_801A4980_arg0 *unk0;
    /** 0x04 */ s32 *unk4;
    /** 0x08 */ u8 pad8[0x18];
    /** 0x20 */ s32 *unk20;
    /** 0x24 */ u8 pad24[0x10];
    /** 0x34 */ func_801A4794_vertex unk34[4];
    /** 0x54 */ u8 pad54[0x4];
} func_801A4794_arg0;

typedef struct {
    /** 0x00 */ DVECTOR unk0;
    /** 0x04 */ DVECTOR unk4;
} func_801A3EE8_arg0;

// A matrix whose rotation is copied as words, the last one a halfword.
typedef struct {
    /** 0x00 */ s32 words[4];
    /** 0x10 */ s16 unk10;
} func_801A3CC0_rot;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 *unk4;
    /** 0x08 */ MATRIX *unk8;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} func_801A2FA0_arg0;

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ s16 unkE;
    /** 0x010 */ BattleEffectSlot *unk10;
    /** 0x014 */ CVECTOR unk14;
    /** 0x018 */ SVECTOR unk18;
    /** 0x020 */ s32 unk20[158];
} func_801A3CC0_arg0;

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ s16 unkE;
    /** 0x010 */ u8 unk10[3];
    /** 0x013 */ u8 unk13;
    /** 0x014 */ BattleEffectSlot *unk14[3];
    /** 0x020 */ SVECTOR unk20;
    /** 0x028 */ SVECTOR unk28;
    /** 0x030 */ s32 unk30[299];
} func_801A4180_arg0;

// The original uses the same stack space for a projected point and for the box around several.
typedef union {
    SVECTOR point;
    func_801A3EE8_arg0 box;
} func_801A4180_screen;

typedef struct {
    /** 0x0000 */ func_801A3CC0_arg0 unk0[4];
    /** 0x0A60 */ func_801A4180_arg0 unkA60;
    /** 0x0F3C */ union {
        SVECTOR vectors[201];
        func_801A4980_vertex verts[201];
    } unkF3C;
    /** 0x1584 */ func_801A3314_vertex unk1584[201];
    /** 0x1EF0 */ u8 unk1EF0[2][0x10000];
} D_801AF764_Struct;

extern func_801A4980_arg0 D_801A4EFC;
extern func_801A4980_arg0 D_801A731C[];
extern EffectPoseModel D_801A8C5C;
extern EffectPoseModel D_801AABDC;
extern CVECTOR D_801AF758[];
extern u8 D_801AD3A4[];
extern func_800B2A84_List D_801AD580;
extern func_800B2A84_List D_801AD590;
extern MATRIX D_801AD5B0;
extern SVECTOR D_801AD5D0;
extern u16 D_801AD558[];
extern s16 D_801AD758[];
extern u8 D_801AD288[];
extern func_800B2A84_List D_801AD5A0;
extern D_801AF764_Struct D_801AF764;
extern EffectAnimSet *D_801D1654;
extern BattleEffectSlot *D_801D1658;
extern func_801A4B54_arg0 D_801D1664;
extern D_801AF764_Struct *D_801D167C;

void func_801A2FA0(func_801A2FA0_arg0 *arg0, struct EffectAttachment *arg1);
void func_801A307C(BattleEffectSlot *arg0, s16 arg1, s16 arg2, SVECTOR *arg3);
void func_801A3314(func_801A3314_arg0 *arg0);
void func_801A3560(func_801A3314_arg0 *arg0);
void func_801A3744(func_801A4980_arg0 *arg0, func_801A4980_vertex *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
s32 func_801A3CC0(func_801A3CC0_arg0 *arg0);
s32 func_801A3EE8(func_801A3EE8_arg0 *arg0, SVECTOR *arg1, s32 *arg2);
s32 func_801A3F94(func_801A3EE8_arg0 *arg0, BattleEffectSlot *arg1, s32 *arg2);
void func_801A40F0(func_801A4980_arg0 *arg0, func_801A4980_arg0 *arg1, func_801A4980_vertex *arg2, s32 arg3);
s32 func_801A4180(func_801A4180_arg0 *arg0);
void func_801A4794(func_801A4794_arg0 *arg0);
void func_801A493C(func_801A4794_arg0 *arg0);
void func_801A4980(func_801A4980_arg0 *arg0);
void func_801A4B10(func_801A4980_arg0 *arg0);
s32 func_801A4B54(func_801A4B54_arg0 *arg0);

void func_801A2FA0(func_801A2FA0_arg0 *arg0, struct EffectAttachment *arg1) {
    EffectMesh *mesh = arg1->mesh;
    EffectJoint *joints = mesh->skeleton->joints;
    u32 *offset = mesh->parts;
    s32 groupCount;
    s32 vertexCount;

    // the match needs offset moved in its own statement, indexing mesh->parts gives other loads
    offset += arg0->unkC + 1;
    arg0->unk4 = (s16 *)((u8 *)mesh->parts + *offset);
    groupCount = *arg0->unk4++;
    // the match needs the loop to count down and to end on -1
    while (--groupCount != -1) {
        arg0->unk8 = &joints[*arg0->unk4++].mtx;
        vertexCount = *arg0->unk4++;
        // a vertex is three s16
        if (arg0->unkE < vertexCount) {
            arg0->unk4 += arg0->unkE * 3;
            return;
        }
        arg0->unkE -= vertexCount;
        arg0->unk4 += vertexCount * 3;
    }
}

void func_801A307C(BattleEffectSlot *arg0, s16 arg1, s16 arg2, SVECTOR *arg3) {
    struct EffectAttachment *attachment;
    func_801A2FA0_arg0 *work = func_800B3698(sizeof(func_801A2FA0_arg0));

    attachment = &arg0->unk060;
    work->unkC = arg1;
    work->unkE = arg2;
    func_800BD1B4(attachment, &arg0->mtx);
    func_801A2FA0(work, attachment);
    SetRotMatrix(work->unk8);
    SetTransMatrix(work->unk8);
    gte_func_801A459C(work->unk4);
    gte_rt();
    gte_stsv(arg3);
    func_800BC420(attachment);
    func_800B36B8(sizeof(func_801A2FA0_arg0));
}

void func_801A3170(SVECTOR *arg0, SVECTOR *arg1) {
    MATRIX m;
    s32 index = arg0->pad;
    EffectJoint *joints = D_801D1658->unk060.mesh->skeleton->joints;

    CompMatrix(&D_801D1658->mtx, &joints[index].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stsv(arg1);
}

void func_801A3244(BattleEffectSlot *arg0) {
    s32 slot = arg0 - D_800EF2D0;
    s32 i;

    for (i = 0; i < D_801D1654->anims->unk010; i++) {
        if (D_801D1654->anims->parts[i].half[0].unk0 == slot) {
            func_800BFE1C(&D_801D1654->anims->parts[i]);
        }
    }
}

void func_801A3314(func_801A3314_arg0 *arg0) {
    func_801A3314_tri *face;
    POLY_FT3 *prim = D_801D1678;
    s32 *data;
    s32 count;
    s32 left;
    u8 clip;

    data = arg0->unk14;
    count = *data;
    face = (func_801A3314_tri *)(arg0->unk14 = data + 1);
    while (--count != -1) {
        arg0->unk1C[0] = *(func_801A3314_vertex *)&arg0->unk4[face->unk4];
        arg0->unk1C[1] = *(func_801A3314_vertex *)&arg0->unk4[face->unk6];
        arg0->unk1C[2] = *(func_801A3314_vertex *)&arg0->unk4[face->unk8];
        clip = arg0->unk1C[0].unk8 & arg0->unk1C[1].unk8 & arg0->unk1C[2].unk8;
        if (clip == 0) {
            setTPage(prim, 2, 0, arg0->unk1C[0].unk4.vx + arg0->unkC, arg0->unk10);
            left = (s16)(arg0->unk1C[0].unk4.vx & ~0x3F);
            prim->u0 = arg0->unk1C[0].unk4.vx - left;
            prim->v0 = arg0->unk1C[0].unk4.vy;
            prim->u1 = arg0->unk1C[1].unk4.vx - left;
            prim->v1 = arg0->unk1C[1].unk4.vy;
            prim->u2 = arg0->unk1C[2].unk4.vx - left;
            prim->v2 = arg0->unk1C[2].unk4.vy;
            *(u32 *)&prim->x0 = *(u32 *)&arg0->unk1C[0].unk0;
            *(u32 *)&prim->x1 = *(u32 *)&arg0->unk1C[1].unk0;
            *(u32 *)&prim->x2 = *(u32 *)&arg0->unk1C[2].unk0;
            *(u32 *)&prim->r0 = 0x808080;
            setlen(prim, 7);
            setcode(prim, 0x26);
            addPrim(arg0->unk18, prim);
            prim++;
        }
        face++;
    }
    arg0->unk14 = (s32 *)face;
    D_801D1678 = prim;
}

void func_801A3560(func_801A3314_arg0 *arg0) {
    func_801A3314_tri *face;
    POLY_G3 *prim = D_801D1678;
    s32 *data;
    s32 count;

    data = arg0->unk14;
    count = *data;
    face = (func_801A3314_tri *)(arg0->unk14 = data + 1);
    while (--count != -1) {
        arg0->unk1C[0] = *(func_801A3314_vertex *)&arg0->unk4[face->unk4];
        arg0->unk1C[1] = *(func_801A3314_vertex *)&arg0->unk4[face->unk6];
        arg0->unk1C[2] = *(func_801A3314_vertex *)&arg0->unk4[face->unk8];
        *(u32 *)&prim->x0 = *(u32 *)&arg0->unk1C[0].unk4;
        *(u32 *)&prim->x1 = *(u32 *)&arg0->unk1C[1].unk4;
        *(u32 *)&prim->x2 = *(u32 *)&arg0->unk1C[2].unk4;
        gte_ldrgb(&face->unk0);
        gte_dpcs();
        gte_strgb(&prim->r0);
        gte_ldrgb(&face->unkC);
        gte_dpcs();
        gte_strgb(&prim->r1);
        gte_ldrgb(&face->unk10);
        gte_dpcs();
        gte_strgb(&prim->r2);
        setPolyG3(prim);
        setSemiTrans(prim, 1);
        addPrim(arg0->unk18, prim);
        prim++;
        face++;
    }
    arg0->unk14 = (s32 *)face;
    D_801D1678 = prim;
}

void func_801A3744(func_801A4980_arg0 *arg0, func_801A4980_vertex *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    DRAWENV env;
    DRAWENV other;
    RECT window;
    RECT rect;
    DVECTOR pos;
    u32 *ot = (u32 *)D_800FA5E8 + arg2;
    func_801A3314_arg0 *work;
    func_801A3314_vertex *out;
    func_801A4980_vertex *point;
    DR_MODE *mode;
    DR_TPAGE *page;
    DR_MOVE *move;
    DR_ENV *draw;
    s32 count;
    s32 scale;

    GetDrawEnv(&env);
    env.ofs[0] = env.ofs[0] == 0 ? 320 : 0;
    window.w = window.h = 0x100;
    window.x = window.y = 0;
    mode = D_801D1678;
    D_801D1678 = mode + 1;
    SetDrawMode(mode, env.dfe, env.dtd, env.tpage, &window);
    addPrim(ot, mode);
    out = D_801D167C->unk1584;
    point = arg1;
    count = arg0->unk4;
    // An ascending loop doesn't match.
    do {
        scale = D_801AD758[(point->unk4.parts.bit20 * 4 + arg5) & 0xFFF] * arg4 >> 12;
        pos.vx = point->vx + (scale * point->unk4.parts.bit0 >> 12);
        pos.vy = point->vy + (scale * point->unk4.parts.bit10 >> 12);
        // Only x and y are loaded, so both turns use the z that V0 held before.
        gte_func_801A70DC_ld(&pos);
        gte_rt();
        gte_func_801A70DC_st(&out->unk0);
        gte_func_801A70DC_ld(point);
        gte_rt();
        if (out->unk0.vx < 0) {
            out->unk8 |= 1;
        } else if (out->unk0.vx >= 320) {
            out->unk8 |= 2;
        } else {
            out->unk8 = 0;
        }
        if (out->unk0.vy < 0) {
            out->unk8 |= 4;
        } else if (out->unk0.vy >= 216) {
            out->unk8 |= 8;
        }
        gte_func_801A70DC_st(&out->unk4);
        if (out->unk4.vx < 0) {
            out->unk4.vx = 0;
        } else if (out->unk4.vx >= 320) {
            out->unk4.vx = 319;
        } else if (out->unk4.vy < 0) {
            out->unk4.vy = 0;
        } else if (out->unk4.vy >= 216) {
            out->unk4.vy = 215;
        }
        out++;
        point++;
    } while (--count != 0);
    work = func_800B3698(sizeof(func_801A3314_arg0));
    work->unk0 = (s32 *)arg0;
    work->unk4 = (s32 *)D_801D167C->unk1584;
    work->unkC = 0x240;
    work->unk10 = 0x100;
    work->unk18 = (u32 *)D_800FA5E8 + arg2;
    gte_lddp(arg3);
    gte_SetFarColor(0, 0, 0);
    work->unk14 = (s32 *)((u8 *)work->unk0 + *work->unk0 + 0x10);
    func_801A3560(work);
    page = D_801D1678;
    D_801D1678 = page + 1;
    setDrawTPage(page, 0, 1, 0x20);
    addPrim(work->unk18, page);
    work->unk14 = (s32 *)((u8 *)work->unk0 + *work->unk0 + 0x10);
    func_801A3314(work);
    func_800B36B8(sizeof(func_801A3314_arg0));
    rect.x = 0x240;
    rect.y = 0x100;
    rect.w = 320;
    rect.h = 216;
    move = D_801D1678;
    D_801D1678 = move + 1;
    SetDrawMove(move, &rect, env.ofs[0], env.ofs[1]);
    addPrim(ot, move);
    draw = D_801D1678;
    D_801D1678 = draw + 1;
    SetDefDrawEnv(&other, env.ofs[0], env.ofs[1], 320, 216);
    other.tpage = env.tpage;
    other.dtd = 0;
    other.dfe = env.dfe;
    other.isbg = 0;
    other.r0 = other.g0 = other.b0 = 0;
    SetDrawEnv(draw, &other);
    addPrim(ot, draw);
    draw = D_801D1678;
    D_801D1678 = draw + 1;
    SetDefDrawEnv(&other, 0x240, 0x100, 320, 216);
    other.tpage = env.tpage;
    other.dtd = env.dtd;
    other.dfe = env.dfe;
    other.isbg = 1;
    other.r0 = other.g0 = other.b0 = 0;
    SetDrawEnv(draw, &other);
    addPrim(&D_800FA5E8->unk4064[0x108], draw);
}

s32 func_801A3CC0(func_801A3CC0_arg0 *arg0) {
    func_801A2274_arg2 req;
    CVECTOR colour;
    s32 time;
    s32 index;
    s32 weight;

    ((func_801A3CC0_rot *)&req.unk0)->words[0] = ((func_801A3CC0_rot *)&D_800F02C8)->words[0];
    ((func_801A3CC0_rot *)&req.unk0)->words[1] = ((func_801A3CC0_rot *)&D_800F02C8)->words[1];
    ((func_801A3CC0_rot *)&req.unk0)->words[2] = ((func_801A3CC0_rot *)&D_800F02C8)->words[2];
    ((func_801A3CC0_rot *)&req.unk0)->words[3] = ((func_801A3CC0_rot *)&D_800F02C8)->words[3];
    req.unk0.m[2][2] = D_800F02C8.m[2][2];
    gte_SetRotMatrix(&D_800F02C8);
    gte_ldv0(&arg0->unk18);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stlvnl(req.unk0.t);
    req.unk0.t[0] += D_800F02C8.t[0];
    req.unk0.t[1] += D_800F02C8.t[1];
    req.unk0.t[2] += D_800F02C8.t[2];
    req.unk20 = 0;
    req.unk24 = D_801D167C->unkF3C.vectors;
    if (effectPoseWalk(arg0->unk20, func_801A2274, (EffectDrawRequest *)&req) == 0) {
        arg0->unk10->unk028.cv = arg0->unk14;
        arg0->unk10->flags &= ~BATTLE_SLOT_FLAG_UNK800;
        func_801A3244(arg0->unk10);
        return 2;
    }
    arg0->unk10->flags |= BATTLE_SLOT_FLAG_UNK800;
    time = arg0->unkC * 0x3000 / 26;
    weight = rsin(time / 6);
    index = time >> 12;
    time &= 0xFFF;
    LoadAverageCol((u8 *)&D_801AF758[index], (u8 *)&D_801AF758[index + 1], ONE - time, time, (u8 *)&colour);
    LoadAverageCol((u8 *)&arg0->unk14, (u8 *)&colour, ONE - weight, weight, (u8 *)&arg0->unk10->unk028);
    arg0->unkC++;
    return 0;
}

s32 func_801A3EE8(func_801A3EE8_arg0 *arg0, SVECTOR *arg1, s32 *arg2) {
    if (arg1->vz <= 0) {
        return 0;
    }
    if (arg1->vz < *arg2) {
        *arg2 = arg1->vz;
    }
    if (arg0->unk0.vx > arg1->vx) {
        arg0->unk0.vx = arg1->vx;
    }
    if (arg0->unk4.vx < arg1->vx) {
        arg0->unk4.vx = arg1->vx;
    }
    if (arg0->unk0.vy > arg1->vy) {
        arg0->unk0.vy = arg1->vy;
    }
    if (arg0->unk4.vy < arg1->vy) {
        arg0->unk4.vy = arg1->vy;
    }
    return 1;
}

s32 func_801A3F94(func_801A3EE8_arg0 *arg0, BattleEffectSlot *arg1, s32 *arg2) {
    SVECTOR screen;
    SVECTOR pos[2];
    s16 size;
    s32 found = 0;
    s32 i;

    size = arg1->unk026 + 0x100;
    pos[0].vx = pos[1].vx = arg1->pos.vx;
    pos[0].vz = pos[1].vz = arg1->pos.vz;
    pos[0].vy = arg1->pos.vy;
    pos[1].vy = arg1->pos.vy - size;
    // The match needs the count to go down.
    for (i = 1; i != -1; i--) {
        gte_ldv0(&pos[i]);
        gte_rtps();
        gte_stsxy(&screen.vx);
        gte_stszotz(&screen.vz);
        if (i == 1) {
            size = size * 54 / screen.vz;
        }
        screen.vx -= size;
        found |= func_801A3EE8(arg0, &screen, arg2);
        screen.vx += size << 1;
        found |= func_801A3EE8(arg0, &screen, arg2);
    }
    return found;
}

#ifdef NON_MATCHING
void func_801A40F0(func_801A4980_arg0 *arg0, func_801A4980_arg0 *arg1, func_801A4980_vertex *arg2, s32 arg3) {
    func_801A4980_vertex *from = arg0->unk8;
    func_801A4980_vertex *to = arg1->unk8;
    VECTOR ir;
    s32 count;

    gte_lddp(arg3);
    // The original only sets IR1 and IR2, so IR3 goes back as it was.
    gte_stlvl(&ir);
    for (count = arg0->unk4; count != 0; count--) {
        ir.vx = (u16)to->vx - (u16)from->vx;
        ir.vy = (u16)to->vy - (u16)from->vy;
        gte_ldlvl(&ir);
        gte_gpf1();
        gte_stlvl(&ir);
        arg2->vx = ir.vx + from->vx;
        arg2->vy = ir.vy + from->vy;
        from++;
        to++;
        arg2->unk4.word = from->unk4.word; // the next vertex's word, as in the original
        arg2++;
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_139/nonmatchings/effect_139_2FA0", func_801A40F0);
#endif

s32 func_801A4180(func_801A4180_arg0 *arg0) {
    func_801A2274_arg2 req;
    SVECTOR start;
    MATRIX unused; // the original reserves this stack space
    SVECTOR pos;
    func_801A4180_screen screen;
    SVECTOR point;
    s32 depth;
    s32 slot;
    s32 found;
    s32 wave;
    s32 angle;
    s32 half;
    s32 weight;
    s32 frame;
    s32 size;
    s32 turn;
    s32 quarter;
    s32 level;
    u32 time;
    func_801A3CC0_arg0 *part;

    time = arg0->unkC;
    if (time < 36) {
        func_801A3170(&D_801AD5D0, &start);
        if (time == 0) {
            arg0->unk20 = start;
        }
        effectMatrixSetRotY(-D_801D1658->facing, &req.unk0);
        req.unk0.t[0] = start.vx;
        req.unk0.t[1] = start.vy;
        req.unk0.t[2] = start.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk20 = -0x80;
        req.unk24 = D_801D167C->unkF3C.vectors;
        effectPoseWalk(arg0->unk30, func_801A2274, (EffectDrawRequest *)&req);
    }
    time = arg0->unkC;
    if (time < 30) {
        angle = (time << 12) / 30;
        LoadAverageShort12(&arg0->unk20, &arg0->unk28, ONE - angle, angle, &pos);
        SetRotMatrix(&D_800F02C8);
        SetTransMatrix(&D_800F02C8);
        gte_ldv0(&pos);
        gte_rtps();
        gte_stsxy(&screen.point.vx);
        gte_stszotz(&screen.point.vz);
        if (screen.point.vz > 0) {
            size = 0x18000 / screen.point.vz;
            D_801AD5B0.m[0][0] = D_801AD5B0.m[1][1] = size;
            D_801AD5B0.t[0] = screen.point.vx;
            D_801AD5B0.t[1] = screen.point.vy;
            SetRotMatrix(&D_801AD5B0);
            SetTransMatrix(&D_801AD5B0);
            half = angle >> 1;
            wave = rsin(half);
            frame = time << 9;
            screen.point.vz -= 0x200;
            weight = frame & 0xFFF;
            frame = (frame >> 12) & 3;
            func_801A40F0(&D_801A731C[frame], &D_801A731C[(frame + 1) & 3], D_801D167C->unkF3C.verts, weight);
            func_801A3744(&D_801A4EFC, D_801D167C->unkF3C.verts, (screen.point.vz >> 2) + 17, ONE - rsin(half), wave * 2, angle);
        }
    }
    time = arg0->unkC - 30;
    if (time < 40) {
        screen.box.unk0.vx = screen.box.unk0.vy = 0x7FFF;
        screen.box.unk4.vx = screen.box.unk4.vy = -0x7FFF;
        depth = 0x10000;
        SetRotMatrix(&D_800F02C8);
        SetTransMatrix(&D_800F02C8);
        for (slot = 0, found = 0; slot < arg0->unkE; slot++) {
            found |= func_801A3F94(&screen.box, arg0->unk14[slot], &depth);
        }
        depth -= 0x200;
        if (found && depth > 0) {
            screen.box.unk4.vx -= screen.box.unk0.vx;
            screen.box.unk4.vy -= screen.box.unk0.vy;
            screen.box.unk0.vx += screen.box.unk4.vx / 2;
            screen.box.unk0.vy += screen.box.unk4.vy / 2;
            gte_ldv0(&arg0->unk28);
            gte_rtps();
            gte_stsxy(&point.vx);
            gte_stszotz(&point.vz);
            point.vz = 0x18000 / point.vz;
            if (screen.box.unk4.vx < point.vz) {
                screen.box.unk4.vx = point.vz;
            }
            if (screen.box.unk4.vy < point.vz) {
                screen.box.unk4.vy = point.vz;
            }
            D_801AD5B0.m[0][0] = screen.box.unk4.vx;
            D_801AD5B0.m[1][1] = screen.box.unk4.vy;
            D_801AD5B0.t[0] = screen.box.unk0.vx;
            D_801AD5B0.t[1] = screen.box.unk0.vy;
            SetRotMatrix(&D_801AD5B0);
            SetTransMatrix(&D_801AD5B0);
            turn = (time << 12) / 40;
            quarter = turn >> 1;
            level = rsin(quarter);
            func_801A3744(&D_801A4EFC, D_801A4EFC.unk8, (depth >> 2) + 17, ONE - rsin(quarter), level, turn);
        }
    }
    if (arg0->unkC == 0) {
        func_800C4764(D_801AD3A4, 0, 0x80);
    }
    time = arg0->unkC - 30;
    if (time < 16 && !(time & 3)) {
        time >>= 2;
        if (time < (u32)arg0->unkE) {
            part = func_800B2A84(&D_801AD580, func_801A3CC0);
            if (part != NULL) {
                part->unkC = 0;
                part->unkE = arg0->unk10[time];
                part->unk10 = arg0->unk14[time];
                part->unk14 = part->unk10->unk028.cv;
                func_800C6DEC(part->unk10, &part->unk18);
                effectPoseInit(&D_801A8C5C, part->unk20, sizeof(part->unk20));
            }
        }
    }
    if (arg0->unkC >= 70) {
        if (D_801AD580.unk0 == NULL) {
            u8 *buffer = D_801D167C->unk1EF0[0];

            if (arg0->unkC == 70) {
                func_800B2FF8(buffer, &arg0->unk13);
                arg0->unkC++;
            }
            if (arg0->unk13 != 0) {
                return 2;
            }
        }
        return 0;
    }
    arg0->unkC++;
    return 0;
}

void func_801A4794(func_801A4794_arg0 *arg0) {
    func_801A3314_tri *face;
    s32 *data;
    s32 count;
    s32 left;
    s32 first; // the match needs this local for the swaps too
    u32 colour;

    data = arg0->unk20;
    count = *data;
    face = (func_801A3314_tri *)(arg0->unk20 = data + 1);
    while (--count != -1) {
        arg0->unk34[0] = *(func_801A4794_vertex *)&arg0->unk4[face->unk4];
        arg0->unk34[1] = *(func_801A4794_vertex *)&arg0->unk4[face->unk6];
        arg0->unk34[2] = *(func_801A4794_vertex *)&arg0->unk4[face->unk8];
        left = arg0->unk34[0].unk0.vx;
        first = 0;
        if (arg0->unk34[1].unk0.vx < left) {
            left = arg0->unk34[1].unk0.vx;
            first = 1;
        }
        if (arg0->unk34[2].unk0.vx < left) {
            first = face->unk4;
            face->unk4 = face->unk8;
            face->unk8 = face->unk6;
            face->unk6 = first;
            colour = face->unk0;
            face->unk0 = face->unk10;
            face->unk10 = face->unkC;
            face->unkC = colour;
        } else if (first == 1) {
            first = face->unk4;
            face->unk4 = face->unk6;
            face->unk6 = face->unk8;
            face->unk8 = first;
            colour = face->unk0;
            face->unk0 = face->unkC;
            face->unkC = face->unk10;
            face->unk10 = colour;
        }
        face->unk4 += face->unk4 >> 1;
        face->unk6 += face->unk6 >> 1;
        face->unk8 += face->unk8 >> 1;
        face++;
    }
    arg0->unk20 = (s32 *)face;
}

void func_801A493C(func_801A4794_arg0 *arg0) {
    arg0->unk4 = (s32 *)arg0->unk0->unk8;
    arg0->unk20 = (s32 *)((u8 *)arg0->unk0 + arg0->unk0->unk0 + 16);
    func_801A4794(arg0);
}

void func_801A4980(func_801A4980_arg0 *arg0) {
    func_801A4980_vertex *vert = arg0->unk8;
    s32 count = arg0->unk4;
    s32 zeros;
    s32 shift;
    s32 half;
    s32 dist;
    s32 value;

    do {
        dist = vert->vx * vert->vx + vert->vy * vert->vy;
        if (dist == 0) {
            vert->unk4.word = 0;
        } else {
            gte_ldlzc(dist);
            gte_nop();
            gte_nop();
            gte_stlzc(&zeros);
            zeros &= ~1;
            shift = zeros - 24;
            half = (31 - zeros) >> 1;
            if (shift <= 0) {
                value = dist >> (24 - zeros);
            } else {
                value = dist << shift;
            }
            dist = D_801AD558[value] << half;
            dist >>= 12;
            vert->unk4.parts.bit20 = dist >> 1;
            value = 0x400 - (dist >> 2);
            if (value < 0) {
                value = 0;
            }
            if (value >= 0x400) {
                value = 0x3FF;
            }
            value = D_801AD758[value] >> 2;
            vert->unk4.parts.bit0 = vert->vx * value / dist;
            vert->unk4.parts.bit10 = vert->vy * value / dist;
        }
        vert++;
    } while (--count != 0);
}

void func_801A4B10(func_801A4980_arg0 *arg0) {
    func_801A4794_arg0 *work;

    func_801A4980(arg0);
    work = func_800B3698(sizeof(func_801A4794_arg0));
    work->unk0 = arg0;
    func_801A493C(work);
    func_800B36B8(sizeof(func_801A4794_arg0));
}

s32 func_801A4B54(func_801A4B54_arg0 *arg0) {
    func_801A4180_arg0 *task;
    SVECTOR pos;
    s32 running;
    s32 model;
    s32 i;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801D1678 = D_801D167C->unk1EF0[0];
    } else {
        arg0->unk10 = 1;
        D_801D1678 = D_801D167C->unk1EF0[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF != 0) {
            goto run;
        }
        func_801A4B10(&D_801A4EFC);
        // The match needs the count to go down.
        for (model = 3; model != 0; model--) {
            func_801A4980(&D_801A731C[model]);
        }
        arg0->unkF = 1;
        func_800B2A00(&D_801AD590, &D_801D167C->unkA60, sizeof(D_801D167C->unkA60), 1);
        func_800B2A00(&D_801AD580, D_801D167C->unk0, sizeof(D_801D167C->unk0[0]), 4);
        task = func_800B2A84(&D_801AD590, func_801A4180);
        effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A4180_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
        effectPoseInit(&D_801AABDC, task->unk30, sizeof(task->unk30));
        task->unkE = D_801D1654->anims->unk010;
        task->unk28.vx = task->unk28.vy = task->unk28.vz = 0;
        for (i = 0; i < task->unkE; i++) {
            task->unk10[i] = i;
            task->unk14[i] = &D_800EF2D0[D_801D1654->anims->parts[i].half[0].unk0];
            func_800C6DEC(task->unk14[i], &pos);
            task->unk28.vx += pos.vx;
            task->unk28.vy += pos.vy;
            task->unk28.vz += pos.vz;
        }
        task->unk28.vx /= task->unkE;
        task->unk28.vy /= task->unkE;
        task->unk28.vz /= task->unkE;
    }
    if (arg0->unkF != 0) {
run:
        running = func_800B2B68(&D_801AD590);
        func_800B2B68(&D_801AD580);
    }
    if (arg0->unkF != 0 && running == 0) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A4E2C(EffectAnimSet *arg0) {
    func_801A4B54_arg0 *task;

    func_800BB084(&D_801AF764);
    D_801D167C = &D_801AF764;
    D_801D1654 = arg0;
    D_801D1658 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801AD5A0, &D_801D1664, sizeof(D_801D1664), 1);
    task = func_800B2A84(&D_801AD5A0, func_801A4B54);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801AD288);
    return &D_801AD5A0;
}
