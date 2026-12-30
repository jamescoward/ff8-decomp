#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgte.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libgpu.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "effect/effect_311_20E0.h"
#include "effect/effect_311_30DC.h"
#include "effect/gte_func_801A70DC.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A4F18_arg0;

// A projected vertex with a second point, which is where its texture is read from, and which screen edges it is
// outside of.
typedef struct {
    /** 0x00 */ DVECTOR unk0;
    /** 0x04 */ DVECTOR unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u8 padA[0x2];
} func_801A3290_vertex;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u8 padA[0x2];
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
} func_801A3290_tri;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
} func_801A34DC_quad;

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ s32 *unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 *unk10;
    /** 0x14 */ u32 *unk14;
    /** 0x18 */ func_801A3290_vertex unk18[4];
} func_801A3290_arg0;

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
} func_801A4D44_vertex;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ func_801A4D44_vertex unk8[1];
} func_801A4D44_arg0;

typedef struct {
    /** 0x00 */ DVECTOR unk0;
    /** 0x04 */ u16 unk4[2];
} func_801A48D8_vertex;

typedef struct {
    /** 0x00 */ func_801A4D44_arg0 *unk0;
    /** 0x04 */ s32 *unk4;
    /** 0x08 */ u8 pad8[0x18];
    /** 0x20 */ s32 *unk20;
    /** 0x24 */ u8 pad24[0x10];
    /** 0x34 */ func_801A48D8_vertex unk34[4];
    /** 0x54 */ u8 pad54[0x4];
} func_801A48D8_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ SVECTOR unk14;
} func_801A30DC_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ u8 unk12;
    /** 0x13 */ u8 pad13[0x1];
    /** 0x14 */ BattleEffectSlot *unk14[5];
    /** 0x28 */ SVECTOR unk28;
    /** 0x30 */ s32 unk30[189];
} func_801A43B8_arg0;

typedef struct {
    /** 0x0000 */ func_801A30DC_arg0 unk0[64];
    /** 0x0700 */ func_801A43B8_arg0 unk700;
    /** 0x0A24 */ SVECTOR unkA24[128];
    /** 0x0E24 */ func_801A3290_vertex unkE24[241];
    /** 0x1970 */ u8 unk1970[2][0x10000];
} D_801AD700_Struct;

extern BattleSpriteAnim D_801A5290;
extern u8 D_801AB3AC[];
extern func_801A4D44_arg0 D_801A5450;
extern EffectPoseModel D_801A7220;
extern u16 D_801AB500[];
extern s16 D_801AB700[];
extern func_800B2A84_List D_801AB52C;
extern func_800B2A84_List D_801AB53C;
extern MATRIX D_801AB55C;

typedef struct {
    /** 0x00 */ DVECTOR unk0;
    /** 0x04 */ DVECTOR unk4;
} func_801A41B0_arg0;
extern u8 D_801AB088[];
extern func_800B2A84_List D_801AB54C;
extern D_801AD700_Struct D_801AD700;
extern EffectAnimSet *D_801CF070;
extern BattleEffectSlot *D_801CF074;
extern func_801A4F18_arg0 D_801CF080;
extern D_801AD700_Struct *D_801CF098;

s32 func_801A30DC(func_801A30DC_arg0 *arg0);
void func_801A3290(func_801A3290_arg0 *arg0);
void func_801A34DC(func_801A3290_arg0 *arg0);
void func_801A379C(func_801A3290_arg0 *arg0);
void func_801A3980(func_801A3290_arg0 *arg0);
void func_801A3BCC(func_801A4D44_arg0 *arg0, func_801A4D44_vertex *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
s32 func_801A41B0(func_801A41B0_arg0 *arg0, SVECTOR *arg1, s32 *arg2);
s32 func_801A425C(func_801A41B0_arg0 *arg0, BattleEffectSlot *arg1, s32 *arg2);
s32 func_801A43B8(func_801A43B8_arg0 *arg0);
void func_801A48D8(func_801A48D8_arg0 *arg0);
void func_801A4A80(func_801A48D8_arg0 *arg0);
void func_801A4CEC(func_801A48D8_arg0 *arg0);
void func_801A4D44(func_801A4D44_arg0 *arg0);
void func_801A4ED4(func_801A4D44_arg0 *arg0);
s32 func_801A4F18(func_801A4F18_arg0 *arg0);

s32 func_801A30DC(func_801A30DC_arg0 *arg0) {
    MATRIX m;
    SVECTOR pos;
    BattleSpritePrim *prim;
    func_801A43B8_arg0 *parent = &D_801CF098->unk700;
    void **head;
    s32 size;

    RotMatrixYXZ(&arg0->unk14, &m);
    size = parent->unkE * arg0->unk12 >> 12;
    pos.vx = rsin(arg0->unk10) * size >> 12;
    pos.vz = rcos(arg0->unk10) * size >> 12;
    pos.vy = 0;
    gte_SetRotMatrix(&m);
    gte_ldv0(&pos);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stsv(&pos);
    pos.vx += parent->unk28.vx;
    pos.vy += parent->unk28.vy;
    pos.vz += parent->unk28.vz;
    func_800C96E4(&pos, 0x800, -0x200);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801CF094;
    prim->anim = &D_801A5290;
    prim->frame = 1;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk10 += 8;
    arg0->unkC++;
    return arg0->unkC >= arg0->unkE ? 2 : 0;
}

void func_801A3290(func_801A3290_arg0 *arg0) {
    func_801A3290_tri *face;
    POLY_FT3 *prim = D_801CF094;
    s32 *data;
    s32 count;
    s32 left;
    u8 clip;

    data = arg0->unk10;
    count = *data;
    face = (func_801A3290_tri *)(arg0->unk10 = data + 1);
    while (--count != -1) {
        arg0->unk18[0] = *(func_801A3290_vertex *)&arg0->unk4[face->unk4];
        arg0->unk18[1] = *(func_801A3290_vertex *)&arg0->unk4[face->unk6];
        arg0->unk18[2] = *(func_801A3290_vertex *)&arg0->unk4[face->unk8];
        clip = arg0->unk18[0].unk8 & arg0->unk18[1].unk8 & arg0->unk18[2].unk8;
        if (clip == 0) {
            setTPage(prim, 2, 0, arg0->unk18[0].unk4.vx + arg0->unk8, arg0->unkC);
            left = (s16)(arg0->unk18[0].unk4.vx & ~0x3F);
            prim->u0 = arg0->unk18[0].unk4.vx - left;
            prim->v0 = arg0->unk18[0].unk4.vy;
            prim->u1 = arg0->unk18[1].unk4.vx - left;
            prim->v1 = arg0->unk18[1].unk4.vy;
            prim->u2 = arg0->unk18[2].unk4.vx - left;
            prim->v2 = arg0->unk18[2].unk4.vy;
            *(u32 *)&prim->x0 = *(u32 *)&arg0->unk18[0].unk0;
            *(u32 *)&prim->x1 = *(u32 *)&arg0->unk18[1].unk0;
            *(u32 *)&prim->x2 = *(u32 *)&arg0->unk18[2].unk0;
            *(u32 *)&prim->r0 = 0x808080;
            setlen(prim, 7);
            setcode(prim, 0x26);
            addPrim(arg0->unk14, prim);
            prim++;
        }
        face++;
    }
    arg0->unk10 = (s32 *)face;
    D_801CF094 = prim;
}

void func_801A34DC(func_801A3290_arg0 *arg0) {
    func_801A34DC_quad *face;
    POLY_FT4 *prim = D_801CF094;
    s32 *data;
    s32 count;
    s32 left;
    u8 clip;

    data = arg0->unk10;
    count = *data;
    face = (func_801A34DC_quad *)(arg0->unk10 = data + 1);
    while (--count != -1) {
        arg0->unk18[0] = *(func_801A3290_vertex *)&arg0->unk4[face->unk4];
        arg0->unk18[1] = *(func_801A3290_vertex *)&arg0->unk4[face->unk6];
        arg0->unk18[2] = *(func_801A3290_vertex *)&arg0->unk4[face->unk8];
        arg0->unk18[3] = *(func_801A3290_vertex *)&arg0->unk4[face->unkA];
        clip = arg0->unk18[0].unk8 & arg0->unk18[1].unk8 & arg0->unk18[2].unk8 & arg0->unk18[3].unk8;
        if (clip == 0) {
            setTPage(prim, 2, 0, arg0->unk18[0].unk4.vx + arg0->unk8, arg0->unkC);
            left = (s16)(arg0->unk18[0].unk4.vx & ~0x3F);
            prim->u0 = arg0->unk18[0].unk4.vx - left;
            prim->v0 = arg0->unk18[0].unk4.vy;
            prim->u1 = arg0->unk18[1].unk4.vx - left;
            prim->v1 = arg0->unk18[1].unk4.vy;
            prim->u2 = arg0->unk18[2].unk4.vx - left;
            prim->v2 = arg0->unk18[2].unk4.vy;
            prim->u3 = arg0->unk18[3].unk4.vx - left;
            prim->v3 = arg0->unk18[3].unk4.vy;
            *(u32 *)&prim->x0 = *(u32 *)&arg0->unk18[0].unk0;
            *(u32 *)&prim->x1 = *(u32 *)&arg0->unk18[1].unk0;
            *(u32 *)&prim->x2 = *(u32 *)&arg0->unk18[2].unk0;
            *(u32 *)&prim->x3 = *(u32 *)&arg0->unk18[3].unk0;
            *(u32 *)&prim->r0 = 0x808080;
            setlen(prim, 9);
            setcode(prim, 0x2E);
            addPrim(arg0->unk14, prim);
            prim++;
        }
        face++;
    }
    arg0->unk10 = (s32 *)face;
    D_801CF094 = prim;
}

void func_801A379C(func_801A3290_arg0 *arg0) {
    func_801A3290_tri *face;
    POLY_G3 *prim = D_801CF094;
    s32 *data;
    s32 count;

    data = arg0->unk10;
    count = *data;
    face = (func_801A3290_tri *)(arg0->unk10 = data + 1);
    while (--count != -1) {
        arg0->unk18[0] = *(func_801A3290_vertex *)&arg0->unk4[face->unk4];
        arg0->unk18[1] = *(func_801A3290_vertex *)&arg0->unk4[face->unk6];
        arg0->unk18[2] = *(func_801A3290_vertex *)&arg0->unk4[face->unk8];
        *(u32 *)&prim->x0 = *(u32 *)&arg0->unk18[0].unk4;
        *(u32 *)&prim->x1 = *(u32 *)&arg0->unk18[1].unk4;
        *(u32 *)&prim->x2 = *(u32 *)&arg0->unk18[2].unk4;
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
        addPrim(arg0->unk14, prim);
        prim++;
        face++;
    }
    arg0->unk10 = (s32 *)face;
    D_801CF094 = prim;
}

void func_801A3980(func_801A3290_arg0 *arg0) {
    func_801A34DC_quad *face;
    POLY_G4 *prim = D_801CF094;
    s32 *data;
    s32 count;

    data = arg0->unk10;
    count = *data;
    face = (func_801A34DC_quad *)(arg0->unk10 = data + 1);
    while (--count != -1) {
        arg0->unk18[0] = *(func_801A3290_vertex *)&arg0->unk4[face->unk4];
        arg0->unk18[1] = *(func_801A3290_vertex *)&arg0->unk4[face->unk6];
        arg0->unk18[2] = *(func_801A3290_vertex *)&arg0->unk4[face->unk8];
        arg0->unk18[3] = *(func_801A3290_vertex *)&arg0->unk4[face->unkA];
        *(u32 *)&prim->x0 = *(u32 *)&arg0->unk18[0].unk4;
        *(u32 *)&prim->x1 = *(u32 *)&arg0->unk18[1].unk4;
        *(u32 *)&prim->x2 = *(u32 *)&arg0->unk18[2].unk4;
        *(u32 *)&prim->x3 = *(u32 *)&arg0->unk18[3].unk4;
        gte_ldrgb(&face->unk0);
        gte_dpcs();
        gte_strgb(&prim->r0);
        gte_ldrgb(&face->unkC);
        gte_dpcs();
        gte_strgb(&prim->r1);
        gte_ldrgb(&face->unk10);
        gte_dpcs();
        gte_strgb(&prim->r2);
        gte_ldrgb(&face->unk14);
        gte_dpcs();
        gte_strgb(&prim->r3);
        setPolyG4(prim);
        setSemiTrans(prim, 1);
        addPrim(arg0->unk14, prim);
        prim++;
        face++;
    }
    arg0->unk10 = (s32 *)face;
    D_801CF094 = prim;
}

void func_801A3BCC(func_801A4D44_arg0 *arg0, func_801A4D44_vertex *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    DRAWENV env;
    DRAWENV other;
    RECT window;
    RECT rect;
    DVECTOR pos;
    u32 *ot = (u32 *)D_800FA5E8 + arg2;
    func_801A3290_arg0 *work;
    func_801A3290_vertex *out;
    func_801A4D44_vertex *point;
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
    mode = D_801CF094;
    D_801CF094 = mode + 1;
    SetDrawMode(mode, env.dfe, env.dtd, env.tpage, &window);
    addPrim(ot, mode);
    out = D_801CF098->unkE24;
    point = arg1;
    count = arg0->unk4;
    // An ascending loop doesn't match.
    do {
        scale = D_801AB700[(point->unk4.parts.bit20 * 4 + arg5) & 0xFFF] * arg4 >> 12;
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
    work = func_800B3698(sizeof(func_801A3290_arg0));
    work->unk0 = (s32 *)arg0;
    work->unk4 = (s32 *)D_801CF098->unkE24;
    work->unk8 = 0x240;
    work->unkC = 0x100;
    work->unk14 = (u32 *)D_800FA5E8 + arg2;
    page = D_801CF094;
    D_801CF094 = page + 1;
    setDrawTPage(page, 0, 1, 0x20);
    addPrim(work->unk14, page);
    gte_lddp(arg3);
    gte_SetFarColor(0, 0, 0);
    work->unk10 = (s32 *)((u8 *)work->unk0 + *work->unk0 + 0x10);
    func_801A379C(work);
    func_801A3980(work);
    page = D_801CF094;
    D_801CF094 = page + 1;
    setDrawTPage(page, 0, 1, 0x40);
    addPrim(work->unk14, page);
    work->unk10 = (s32 *)((u8 *)work->unk0 + *work->unk0 + 0x10);
    func_801A3290(work);
    func_801A34DC(work);
    func_800B36B8(sizeof(func_801A3290_arg0));
    rect.x = 0x240;
    rect.y = 0x100;
    rect.w = 320;
    rect.h = 216;
    move = D_801CF094;
    D_801CF094 = move + 1;
    SetDrawMove(move, &rect, env.ofs[0], env.ofs[1]);
    addPrim(ot, move);
    draw = D_801CF094;
    D_801CF094 = draw + 1;
    SetDefDrawEnv(&other, env.ofs[0], env.ofs[1], 320, 216);
    other.tpage = env.tpage;
    other.dtd = 0;
    other.dfe = env.dfe;
    other.isbg = 0;
    other.r0 = other.g0 = other.b0 = 0;
    SetDrawEnv(draw, &other);
    addPrim(ot, draw);
    draw = D_801CF094;
    D_801CF094 = draw + 1;
    SetDefDrawEnv(&other, 0x240, 0x100, 320, 216);
    other.tpage = env.tpage;
    other.dtd = env.dtd;
    other.dfe = env.dfe;
    other.isbg = 1;
    other.r0 = other.g0 = other.b0 = 0;
    SetDrawEnv(draw, &other);
    addPrim(&D_800FA5E8->unk4064[0x108], draw);
}

s32 func_801A41B0(func_801A41B0_arg0 *arg0, SVECTOR *arg1, s32 *arg2) {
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

s32 func_801A425C(func_801A41B0_arg0 *arg0, BattleEffectSlot *arg1, s32 *arg2) {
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
        found |= func_801A41B0(arg0, &screen, arg2);
        screen.vx += size << 1;
        found |= func_801A41B0(arg0, &screen, arg2);
    }
    return found;
}

s32 func_801A43B8(func_801A43B8_arg0 *arg0) {
    func_801A2304_arg2 req;
    func_801A41B0_arg0 box;
    MATRIX unused; // the original reserves this stack space
    SVECTOR screen;
    s32 depth;
    s32 slot;
    s32 found;
    s32 size;
    s32 wave;
    s32 angle;
    s32 i;
    u32 time;
    func_801A30DC_arg0 *part;
    s32 level;

    if (arg0->unkC < 8) {
        level = arg0->unkC * 375;
    } else if (arg0->unkC >= 67) {
        level = (74 - arg0->unkC) * 375;
    } else {
        level = 3000;
    }
    func_800C6DB4(level, 0x808080);
    time = arg0->unkC;
    if (time < 74) {
        req.unk0 = arg0->unk28;
        req.unk8 = -0x80;
        req.unkC = D_801CF098->unkA24;
        effectPoseWalk(arg0->unk30, func_801A2304, (EffectDrawRequest *)&req);
    }
    time = arg0->unkC - 18;
    if (time < 56) {
        box.unk0.vx = box.unk0.vy = 0x7FFF;
        box.unk4.vx = box.unk4.vy = -0x7FFF;
        depth = 0x10000;
        SetRotMatrix(&D_800F02C8);
        SetTransMatrix(&D_800F02C8);
        for (slot = 0, found = 0; slot < arg0->unk10; slot++) {
            found |= func_801A425C(&box, arg0->unk14[slot], &depth);
        }
        depth -= 0x80;
        if (found && depth > 0) {
            box.unk4.vx -= box.unk0.vx;
            box.unk4.vy -= box.unk0.vy;
            box.unk0.vx += box.unk4.vx / 2;
            box.unk0.vy += box.unk4.vy / 2;
            gte_ldv0(&arg0->unk28);
            gte_rtps();
            gte_stsxy(&screen.vx);
            gte_stszotz(&screen.vz);
            screen.vz = 0x18000 / screen.vz;
            if (box.unk4.vx < screen.vz) {
                box.unk4.vx = screen.vz;
            }
            if (box.unk4.vy < screen.vz) {
                box.unk4.vy = screen.vz;
            }
            D_801AB55C.m[0][0] = box.unk4.vx;
            D_801AB55C.m[1][1] = box.unk4.vy;
            D_801AB55C.t[0] = box.unk0.vx;
            D_801AB55C.t[1] = box.unk0.vy;
            angle = (time << 12) / 56;
            wave = rsin(angle >> 1);
            if (time < 25) {
                size = 0xC00;
                if (time < 8) {
                    D_801AB55C.m[0][0] = D_801AB55C.m[0][0] * time >> 3;
                    D_801AB55C.m[1][1] = D_801AB55C.m[1][1] * time >> 3;
                }
            } else if (time < 48) {
                size = 0xC00;
            } else if (time < 56) {
                size = (time << 7) - 0xBC0;
            }
            SetRotMatrix(&D_801AB55C);
            SetTransMatrix(&D_801AB55C);
            func_801A3BCC(&D_801A5450, D_801A5450.unk8, (depth >> 2) + 17, size, wave * 2, angle);
        }
    }
    if (arg0->unkC == 0) {
        func_800C4764(D_801AB3AC, 0, 0x80);
    }
    time = arg0->unkC - 18;
    if (time < 50) {
        if (time == 0) {
            // The match needs the count to go down.
            i = 64;
            do {
                part = func_800B2A84(&D_801AB52C, func_801A30DC);
                if (part != NULL) {
                    part->unkC = 0;
                    part->unkE = 50 - (rand() & 7);
                    part->unk10 = rand();
                    part->unk14.vx = rand();
                    part->unk14.vy = rand();
                    part->unk14.vz = rand();
                    part->unk12 = (rand() & 0x3FF) + 1500;
                }
            } while (--i != 0);
        }
        if (time < 16) {
            arg0->unkE = rsin(time << 6);
        } else if (time >= 35) {
            arg0->unkE = rcos((time - 34) << 6);
        } else {
            arg0->unkE = ONE;
        }
        if (time == 49) {
            func_800C00D8(D_801CF070->anims->parts, D_801CF070->anims->unk010);
        }
    }
    if (arg0->unkC >= 74) {
        u8 *buffer = D_801CF098->unk1970[0];

        if (arg0->unkC == 74) {
            func_800B2FF8(buffer, &arg0->unk12);
            arg0->unkC++;
        }
        func_800C6DB4(0, 0);
        return arg0->unk12 != 0 ? 2 : 0;
    }
    arg0->unkC++;
    return 0;
}

void func_801A48D8(func_801A48D8_arg0 *arg0) {
    func_801A3290_tri *face;
    s32 *data;
    s32 count;
    s32 left;
    s32 first; // the match needs this local for the swaps too
    u32 colour;

    data = arg0->unk20;
    count = *data;
    face = (func_801A3290_tri *)(arg0->unk20 = data + 1);
    while (--count != -1) {
        arg0->unk34[0] = *(func_801A48D8_vertex *)&arg0->unk4[face->unk4];
        arg0->unk34[1] = *(func_801A48D8_vertex *)&arg0->unk4[face->unk6];
        arg0->unk34[2] = *(func_801A48D8_vertex *)&arg0->unk4[face->unk8];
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

void func_801A4A80(func_801A48D8_arg0 *arg0) {
    func_801A34DC_quad *face;
    s32 *data;
    s32 count;
    s32 left;
    s32 first; // the match needs this local for the swaps too
    u32 colour;

    data = arg0->unk20;
    count = *data;
    face = (func_801A34DC_quad *)(arg0->unk20 = data + 1);
    while (--count != -1) {
        arg0->unk34[0] = *(func_801A48D8_vertex *)&arg0->unk4[face->unk4];
        arg0->unk34[1] = *(func_801A48D8_vertex *)&arg0->unk4[face->unk6];
        arg0->unk34[2] = *(func_801A48D8_vertex *)&arg0->unk4[face->unk8];
        arg0->unk34[3] = *(func_801A48D8_vertex *)&arg0->unk4[face->unkA];
        left = arg0->unk34[0].unk0.vx;
        first = 0;
        if (arg0->unk34[1].unk0.vx < left) {
            left = arg0->unk34[1].unk0.vx;
            first = 1;
        }
        if (arg0->unk34[2].unk0.vx < left) {
            left = arg0->unk34[2].unk0.vx;
            first = 2;
        }
        if (arg0->unk34[3].unk0.vx < left) {
            first = face->unk4;
            face->unk4 = face->unkA;
            face->unkA = first;
            first = face->unk6;
            face->unk6 = face->unk8;
            face->unk8 = first;
            colour = face->unk0;
            face->unk0 = face->unk14;
            face->unk14 = colour;
            colour = face->unkC;
            face->unkC = face->unk10;
            face->unk10 = colour;
        } else if (first == 1) {
            first = face->unk4;
            face->unk4 = face->unk6;
            face->unk6 = face->unkA;
            face->unkA = face->unk8;
            face->unk8 = first;
            colour = face->unk0;
            face->unk0 = face->unkC;
            face->unkC = face->unk14;
            face->unk14 = face->unk10;
            face->unk10 = colour;
        } else if (first == 2) {
            first = face->unk4;
            face->unk4 = face->unk8;
            face->unk8 = face->unkA;
            face->unkA = face->unk6;
            face->unk6 = first;
            colour = face->unk0;
            face->unk0 = face->unk10;
            face->unk10 = face->unk14;
            face->unk14 = face->unkC;
            face->unkC = colour;
        }
        face->unk4 += face->unk4 >> 1;
        face->unk6 += face->unk6 >> 1;
        face->unk8 += face->unk8 >> 1;
        face->unkA += face->unkA >> 1;
        face++;
    }
    arg0->unk20 = (s32 *)face;
}

void func_801A4CEC(func_801A48D8_arg0 *arg0) {
    arg0->unk4 = (s32 *)arg0->unk0->unk8;
    arg0->unk20 = (s32 *)((u8 *)arg0->unk0 + arg0->unk0->unk0 + 16);
    func_801A48D8(arg0);
    func_801A4A80(arg0);
}

void func_801A4D44(func_801A4D44_arg0 *arg0) {
    func_801A4D44_vertex *vert = arg0->unk8;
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
            dist = D_801AB500[value] << half;
            dist >>= 12;
            vert->unk4.parts.bit20 = dist >> 1;
            value = 0x400 - (dist >> 2);
            if (value < 0) {
                value = 0;
            }
            if (value >= 0x400) {
                value = 0x3FF;
            }
            value = D_801AB700[value] >> 2;
            vert->unk4.parts.bit0 = vert->vx * value / dist;
            vert->unk4.parts.bit10 = vert->vy * value / dist;
        }
        vert++;
    } while (--count != 0);
}

void func_801A4ED4(func_801A4D44_arg0 *arg0) {
    func_801A48D8_arg0 *work;

    func_801A4D44(arg0);
    work = func_800B3698(sizeof(func_801A48D8_arg0));
    work->unk0 = arg0;
    func_801A4CEC(work);
    func_800B36B8(sizeof(func_801A48D8_arg0));
}

s32 func_801A4F18(func_801A4F18_arg0 *arg0) {
    func_801A43B8_arg0 *task;
    SVECTOR pos;
    s32 running;
    s32 i;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801CF094 = D_801CF098->unk1970[0];
    } else {
        arg0->unk10 = 1;
        D_801CF094 = D_801CF098->unk1970[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF != 0) {
            goto run;
        }
        func_801A4ED4(&D_801A5450);
        arg0->unkF = 1;
        func_800B2A00(&D_801AB53C, &D_801CF098->unk700, sizeof(D_801CF098->unk700), 1);
        func_800B2A00(&D_801AB52C, D_801CF098->unk0, sizeof(D_801CF098->unk0[0]), 64);
        task = func_800B2A84(&D_801AB53C, func_801A43B8);
        effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A43B8_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
        effectPoseInit(&D_801A7220, task->unk30, sizeof(task->unk30));
        task->unk10 = D_801CF070->anims->unk010;
        task->unk28.vx = task->unk28.vy = task->unk28.vz = 0;
        for (i = 0; i < task->unk10; i++) {
            task->unk14[i] = &D_800EF2D0[D_801CF070->anims->parts[i].half[0].unk0];
            func_800C6DEC(task->unk14[i], &pos);
            task->unk28.vx += pos.vx;
            task->unk28.vy += pos.vy;
            task->unk28.vz += pos.vz;
        }
        task->unk28.vx /= task->unk10;
        task->unk28.vy /= task->unk10;
        task->unk28.vz /= task->unk10;
    }
    if (arg0->unkF != 0) {
run:
        running = func_800B2B68(&D_801AB53C);
        func_800B2B68(&D_801AB52C);
    }
    if (arg0->unkF != 0 && running == 0) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A51C0(EffectAnimSet *arg0) {
    func_801A4F18_arg0 *task;

    func_800BB084(&D_801AD700);
    D_801CF098 = &D_801AD700;
    D_801CF070 = arg0;
    D_801CF074 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801AB54C, &D_801CF080, sizeof(D_801CF080), 1);
    task = func_800B2A84(&D_801AB54C, func_801A4F18);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801AB088);
    return &D_801AB54C;
}
