/**
 * @file effect_207_6684.c
 * @brief Maelstrom
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object14.h"
#include "effect.h"
#include "effect/effect_207_542C.h"
#include "effect/effect_207_6684.h"
#include "effect/gte_func_801A70DC.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s8 unk1A;
    /** 0x1B */ s8 unk1B;
    /** 0x1C */ s8 unk1C;
} func_801A6684_arg0;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ SVECTOR unk8[1];
} D_801A8E20_Struct;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
} func_801A7E60_rec;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
} func_801A6E90_rec;

typedef struct {
    /** 0x00 */ D_801A8E20_Struct *unk0;
    /** 0x04 */ s32 *unk4;
    /** 0x08 */ u8 pad8[0x20 - 0x8];
    /** 0x20 */ s32 *unk20;
    /** 0x24 */ u8 pad24[0x34 - 0x24];
    /** 0x34 */ SVECTOR unk34[4];
    /** 0x54 */ u8 pad54[0x58 - 0x54];
} func_801A839C_scratch;

typedef struct {
    /** 0x00 */ DVECTOR unk0;
    /** 0x04 */ DVECTOR unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
} func_801A70DC_vertex;

typedef struct {
    /** 0x00 */ D_801A8E20_Struct *unk0;
    /** 0x04 */ s32 *unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 *unk10;
    /** 0x14 */ u32 *unk14;
    /** 0x18 */ func_801A70DC_vertex unk18[4];
} func_801A70DC_scratch;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A83E0_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ u8 unk10;
    /** 0x11 */ u8 pad11[0x14 - 0x11];
    /** 0x14 */ BattleEffectSlot *unk14[5];
    /** 0x28 */ SVECTOR unk28;
    /** 0x30 */ s32 unk30[302];
} func_801A7918_arg0;

#define D_801B1BD4_UNK0_COUNT 64

typedef struct {
    /** 0x0000 */ func_801A6684_arg0 unk0[D_801B1BD4_UNK0_COUNT];
    /** 0x0800 */ func_801A7918_arg0 unk800;
    /** 0x0CE8 */ SVECTOR unkCE8[63];
    /** 0x0EE0 */ u8 unkEE0[0x1A2C - 0xEE0];
    /** 0x1A2C */ u8 unk1A2C[2][0x10000];
} D_801B1BD4_data;

extern u8 D_801A8780[];
extern u8 D_801A878C[];
extern u8 D_801A8A74[];
extern BattleSpriteAnim D_801A8C10;
extern D_801A8E20_Struct D_801A8E20;
extern EffectPoseModel D_801AABF0;
extern func_800B2A84_List D_801AF9E0;
extern func_800B2A84_List D_801AF9F0;
extern func_800B2A84_List D_801AFA00;
extern MATRIX D_801AFA10;
extern s16 D_801AFBD4[][128];
extern u16 D_801AFA54[]; // square roots of 64 to 255
extern D_801B1BD4_data D_801B1BD4;
extern EffectAnimSet *D_801D3600;
extern BattleEffectSlot *D_801D3604;
extern func_801A83E0_arg0 D_801D3610;
extern D_801B1BD4_data *D_801D3628;

static s32 func_801A6684(func_801A6684_arg0 *arg0);
static void func_801A67A0(func_801A70DC_scratch *arg0);
static void func_801A69EC(func_801A70DC_scratch *arg0);
static void func_801A6CAC(func_801A70DC_scratch *arg0);
static void func_801A6E90(func_801A70DC_scratch *arg0);
void func_801A70DC(D_801A8E20_Struct *arg0, SVECTOR *arg1, s32 arg2, s32 arg3, s32 arg4);
static s32 func_801A768C(RECT *arg0, SVECTOR *arg1, s32 *arg2);
static s32 func_801A7738(RECT *arg0, BattleEffectSlot *arg1, s32 *arg2);
static void func_801A7890(s32 arg0, s32 arg1, SVECTOR *arg2);
static s32 func_801A7918(func_801A7918_arg0 *arg0);
static void func_801A7E60(func_801A839C_scratch *arg0);
static void func_801A8008(func_801A839C_scratch *arg0);
static void func_801A8274(func_801A839C_scratch *arg0);
static void func_801A82CC(D_801A8E20_Struct *arg0);
static void func_801A839C(D_801A8E20_Struct *arg0);
static s32 func_801A83E0(func_801A83E0_arg0 *arg0);

static s32 func_801A6684(func_801A6684_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unkC, ONE, -(ONE >> 2));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801D3624;
    prim->anim = &D_801A8C10;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk14 += arg0->unk1A;
    arg0->unk16 += arg0->unk1B;
    arg0->unk18 += arg0->unk1C;
    arg0->unkC.vx += arg0->unk14;
    arg0->unkC.vy += arg0->unk16;
    arg0->unkC.vz += arg0->unk18;
    arg0->unkC.pad++;
    return arg0->unkC.pad > 15 ? 2 : 0;
}

static void func_801A67A0(func_801A70DC_scratch *arg0) {
    func_801A7E60_rec *rec;
    POLY_FT3 *prim;
    s32 *data;
    s32 count;
    s32 pageU;
    u8 clip;

    prim = D_801D3624;
    data = arg0->unk10;
    count = *data;
    arg0->unk10 = data + 1;
    // after the count, the list at unk10 holds func_801A7E60_rec records
    rec = (func_801A7E60_rec *)arg0->unk10;
    // counts down because an ascending loop doesn't match
    while (--count != -1) {
        // each index counts words, and a func_801A70DC_vertex starts there
        arg0->unk18[0] = *(func_801A70DC_vertex *)&arg0->unk4[rec->unk4];
        arg0->unk18[1] = *(func_801A70DC_vertex *)&arg0->unk4[rec->unk6];
        arg0->unk18[2] = *(func_801A70DC_vertex *)&arg0->unk4[rec->unk8];
        clip = arg0->unk18[0].unk8 & arg0->unk18[1].unk8 & arg0->unk18[2].unk8;
        if (clip == 0) {
            setTPage(prim, 2, 0, arg0->unk18[0].unk4.vx + arg0->unk8, arg0->unkC);
            pageU = arg0->unk18[0].unk4.vx & ~0x3F;
            setUV3(prim, arg0->unk18[0].unk4.vx - pageU, arg0->unk18[0].unk4.vy,
                   arg0->unk18[1].unk4.vx - pageU, arg0->unk18[1].unk4.vy,
                   arg0->unk18[2].unk4.vx - pageU, arg0->unk18[2].unk4.vy);
            // x and y are copied together as one word
            *(s32 *)&prim->x0 = *(s32 *)&arg0->unk18[0].unk0;
            *(s32 *)&prim->x1 = *(s32 *)&arg0->unk18[1].unk0;
            *(s32 *)&prim->x2 = *(s32 *)&arg0->unk18[2].unk0;
            // the word also covers the code byte, which setcode fills in
            *(s32 *)&prim->r0 = 0x808080;
            setlen(prim, 7);
            setcode(prim, 0x26);
            addPrim(arg0->unk14, prim);
            prim++;
        }
        rec++;
    }
    arg0->unk10 = (s32 *)rec;
    D_801D3624 = prim;
}

static void func_801A69EC(func_801A70DC_scratch *arg0) {
    func_801A6E90_rec *rec;
    POLY_FT4 *prim;
    s32 *data;
    s32 count;
    s32 pageU;
    u8 clip;

    prim = D_801D3624;
    data = arg0->unk10;
    count = *data;
    arg0->unk10 = data + 1;
    // after the count, the list at unk10 holds func_801A6E90_rec records
    rec = (func_801A6E90_rec *)arg0->unk10;
    // counts down because an ascending loop doesn't match
    while (--count != -1) {
        // each index counts words, and a func_801A70DC_vertex starts there
        arg0->unk18[0] = *(func_801A70DC_vertex *)&arg0->unk4[rec->unk4];
        arg0->unk18[1] = *(func_801A70DC_vertex *)&arg0->unk4[rec->unk6];
        arg0->unk18[2] = *(func_801A70DC_vertex *)&arg0->unk4[rec->unk8];
        arg0->unk18[3] = *(func_801A70DC_vertex *)&arg0->unk4[rec->unkA];
        clip = arg0->unk18[0].unk8 & arg0->unk18[1].unk8 & arg0->unk18[2].unk8 & arg0->unk18[3].unk8;
        if (clip == 0) {
            setTPage(prim, 2, 0, arg0->unk18[0].unk4.vx + arg0->unk8, arg0->unkC);
            pageU = arg0->unk18[0].unk4.vx & ~0x3F;
            setUV4(prim, arg0->unk18[0].unk4.vx - pageU, arg0->unk18[0].unk4.vy,
                   arg0->unk18[1].unk4.vx - pageU, arg0->unk18[1].unk4.vy,
                   arg0->unk18[2].unk4.vx - pageU, arg0->unk18[2].unk4.vy,
                   arg0->unk18[3].unk4.vx - pageU, arg0->unk18[3].unk4.vy);
            // x and y are copied together as one word
            *(s32 *)&prim->x0 = *(s32 *)&arg0->unk18[0].unk0;
            *(s32 *)&prim->x1 = *(s32 *)&arg0->unk18[1].unk0;
            *(s32 *)&prim->x2 = *(s32 *)&arg0->unk18[2].unk0;
            *(s32 *)&prim->x3 = *(s32 *)&arg0->unk18[3].unk0;
            // the word also covers the code byte, which setPolyFT4 and setSemiTrans fill in
            *(s32 *)&prim->r0 = 0x808080;
            setPolyFT4(prim);
            setSemiTrans(prim, 1);
            addPrim(arg0->unk14, prim);
            prim++;
        }
        rec++;
    }
    arg0->unk10 = (s32 *)rec;
    D_801D3624 = prim;
}

static void func_801A6CAC(func_801A70DC_scratch *arg0) {
    func_801A7E60_rec *rec;
    POLY_G3 *prim;
    s32 *data;
    s32 count;

    prim = D_801D3624;
    data = arg0->unk10;
    count = *data;
    arg0->unk10 = data + 1;
    // after the count, the list at unk10 holds func_801A7E60_rec records
    rec = (func_801A7E60_rec *)arg0->unk10;
    // counts down because an ascending loop doesn't match
    while (--count != -1) {
        // each index counts words, and a func_801A70DC_vertex starts there
        arg0->unk18[0] = *(func_801A70DC_vertex *)&arg0->unk4[rec->unk4];
        arg0->unk18[1] = *(func_801A70DC_vertex *)&arg0->unk4[rec->unk6];
        arg0->unk18[2] = *(func_801A70DC_vertex *)&arg0->unk4[rec->unk8];
        // x and y are copied together as one word
        *(s32 *)&prim->x0 = *(s32 *)&arg0->unk18[0].unk4;
        *(s32 *)&prim->x1 = *(s32 *)&arg0->unk18[1].unk4;
        *(s32 *)&prim->x2 = *(s32 *)&arg0->unk18[2].unk4;
        gte_ldrgb(&rec->unk0);
        gte_dpcs();
        gte_strgb(&prim->r0);
        gte_ldrgb(&rec->unkC);
        gte_dpcs();
        gte_strgb(&prim->r1);
        gte_ldrgb(&rec->unk10);
        gte_dpcs();
        gte_strgb(&prim->r2);
        setlen(prim, 6);
        setcode(prim, 0x32);
        addPrim(arg0->unk14, prim);
        prim++;
        rec++;
    }
    arg0->unk10 = (s32 *)rec;
    D_801D3624 = prim;
}

static void func_801A6E90(func_801A70DC_scratch *arg0) {
    func_801A6E90_rec *rec;
    POLY_G4 *prim;
    s32 *data;
    s32 count;

    prim = D_801D3624;
    data = arg0->unk10;
    count = *data;
    arg0->unk10 = data + 1;
    // after the count, the list at unk10 holds func_801A6E90_rec records
    rec = (func_801A6E90_rec *)arg0->unk10;
    // counts down because an ascending loop doesn't match
    while (--count != -1) {
        // each index counts words, and a func_801A70DC_vertex starts there
        arg0->unk18[0] = *(func_801A70DC_vertex *)&arg0->unk4[rec->unk4];
        arg0->unk18[1] = *(func_801A70DC_vertex *)&arg0->unk4[rec->unk6];
        arg0->unk18[2] = *(func_801A70DC_vertex *)&arg0->unk4[rec->unk8];
        arg0->unk18[3] = *(func_801A70DC_vertex *)&arg0->unk4[rec->unkA];
        // x and y are copied together as one word
        *(s32 *)&prim->x0 = *(s32 *)&arg0->unk18[0].unk4;
        *(s32 *)&prim->x1 = *(s32 *)&arg0->unk18[1].unk4;
        *(s32 *)&prim->x2 = *(s32 *)&arg0->unk18[2].unk4;
        *(s32 *)&prim->x3 = *(s32 *)&arg0->unk18[3].unk4;
        gte_ldrgb(&rec->unk0);
        gte_dpcs();
        gte_strgb(&prim->r0);
        gte_ldrgb(&rec->unkC);
        gte_dpcs();
        gte_strgb(&prim->r1);
        gte_ldrgb(&rec->unk10);
        gte_dpcs();
        gte_strgb(&prim->r2);
        gte_ldrgb(&rec->unk14);
        gte_dpcs();
        gte_strgb(&prim->r3);
        setPolyG4(prim);
        setSemiTrans(prim, 1);
        addPrim(arg0->unk14, prim);
        prim++;
        rec++;
    }
    arg0->unk10 = (s32 *)rec;
    D_801D3624 = prim;
}

void func_801A70DC(D_801A8E20_Struct *arg0, SVECTOR *arg1, s32 arg2, s32 arg3, s32 arg4) {
    DRAWENV env;
    DRAWENV other;
    RECT window;
    RECT rect;
    DVECTOR pos;
    u32 *ot = (u32 *)D_800FA5E8 + arg2;
    s16 *scales = D_801AFBD4[arg4];
    func_801A70DC_scratch *work;
    func_801A70DC_vertex *out;
    SVECTOR *point;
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
    mode = D_801D3624;
    D_801D3624 = mode + 1;
    SetDrawMode(mode, env.dfe, env.dtd, env.tpage, &window);
    addPrim(ot, mode);
    out = (func_801A70DC_vertex *)D_801D3628->unkEE0;
    point = arg1;
    count = arg0->unk4;
    // An ascending loop doesn't match.
    do {
        scale = scales[point->pad];
        pos.vx = (scale * point->vx) >> 12;
        pos.vy = (scale * point->vy) >> 12;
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
    work = func_800B3698(sizeof(func_801A70DC_scratch));
    work->unk0 = arg0;
    work->unk4 = (s32 *)D_801D3628->unkEE0;
    work->unk8 = 0x240;
    work->unkC = 0x100;
    work->unk14 = (u32 *)D_800FA5E8 + arg2;
    page = D_801D3624;
    D_801D3624 = page + 1;
    setDrawTPage(page, 0, 1, 0x20);
    addPrim(work->unk14, page);
    gte_lddp(arg3);
    gte_SetFarColor(0, 0, 0);
    work->unk10 = (s32 *)((u8 *)work->unk0 + work->unk0->unk0 + 0x10);
    func_801A6CAC(work);
    func_801A6E90(work);
    page = D_801D3624;
    D_801D3624 = page + 1;
    setDrawTPage(page, 0, 1, 0x40);
    addPrim(work->unk14, page);
    work->unk10 = (s32 *)((u8 *)work->unk0 + work->unk0->unk0 + 0x10);
    func_801A67A0(work);
    func_801A69EC(work);
    func_800B36B8(sizeof(func_801A70DC_scratch));
    rect.x = 0x240;
    rect.y = 0x100;
    rect.w = 320;
    rect.h = 216;
    move = D_801D3624;
    D_801D3624 = move + 1;
    SetDrawMove(move, &rect, env.ofs[0], env.ofs[1]);
    addPrim(ot, move);
    draw = D_801D3624;
    D_801D3624 = draw + 1;
    SetDefDrawEnv(&other, env.ofs[0], env.ofs[1], 320, 216);
    other.tpage = env.tpage;
    other.dtd = 0;
    other.dfe = env.dfe;
    other.isbg = 0;
    other.r0 = other.g0 = other.b0 = 0;
    SetDrawEnv(draw, &other);
    addPrim(ot, draw);
    draw = D_801D3624;
    D_801D3624 = draw + 1;
    SetDefDrawEnv(&other, 0x240, 0x100, 320, 216);
    other.tpage = env.tpage;
    other.dtd = env.dtd;
    other.dfe = env.dfe;
    other.isbg = 1;
    other.r0 = other.g0 = other.b0 = 0;
    SetDrawEnv(draw, &other);
    addPrim(&D_800FA5E8->unk4064[0x108], draw);
}

static s32 func_801A768C(RECT *arg0, SVECTOR *arg1, s32 *arg2) {
    if (arg1->vz <= 0) {
        return 0;
    }
    if (arg1->vz < *arg2) {
        *arg2 = arg1->vz;
    }
    if (arg0->x > arg1->vx) {
        arg0->x = arg1->vx;
    }
    if (arg0->w < arg1->vx) {
        arg0->w = arg1->vx;
    }
    if (arg0->y > arg1->vy) {
        arg0->y = arg1->vy;
    }
    if (arg0->h < arg1->vy) {
        arg0->h = arg1->vy;
    }
    return 1;
}

static s32 func_801A7738(RECT *arg0, BattleEffectSlot *arg1, s32 *arg2) {
    SVECTOR screen;
    SVECTOR points[2];
    s16 halfWidth;
    s32 visible;
    s32 i;

    visible = 0;
    halfWidth = arg1->unk026 + 0x100;
    points[0].vx = points[1].vx = arg1->pos.vx;
    points[0].vz = points[1].vz = arg1->pos.vz;
    points[0].vy = arg1->pos.vy;
    points[1].vy = arg1->unk036 - 0x200;
    // Point 1 goes first: its depth scales halfWidth for both points.
    for (i = 1; i != -1; i--) {
        gte_ldv0(&points[i]);
        gte_rtps();
        gte_stsxy(&screen);
        gte_stszotz(&screen.vz);
        if (i == 1) {
            halfWidth = halfWidth * 54 / screen.vz;
        }
        screen.vx -= halfWidth;
        visible |= func_801A768C(arg0, &screen, arg2);
        screen.vx += halfWidth << 1;
        visible |= func_801A768C(arg0, &screen, arg2);
    }
    return visible;
}

static void func_801A7890(s32 arg0, s32 arg1, SVECTOR *arg2) {
    s32 cosArg0;

    cosArg0 = rcos(arg0);
    arg2->vy = -rsin(arg0);
    arg2->vx = (rsin(arg1) * cosArg0) >> 12;
    arg2->vz = (-rcos(arg1) * cosArg0) >> 12;
}

static s32 func_801A7918(func_801A7918_arg0 *arg0) {
    func_801A56E4_arg2 req;
    RECT bounds;
    MATRIX unused; // never used, but the stack frame only matches the original with it
    SVECTOR screen;
    s32 minDepth;
    func_801A6684_arg0 *task;
    u8 *buffer;
    u32 frame;
    s32 visible;
    s32 scale;
    s32 level;
    s32 pitch;
    s32 yaw;
    s32 speed;
    s32 count;
    s32 i;

    frame = arg0->unkC;
    if (frame < 80) {
        req.unk0 = arg0->unk28;
        req.unkC = -0x80;
        req.unk8 = D_801A8780;
        req.unkE = frame << 5;
        req.unk10 = D_801D3628->unkCE8;
        // effectPoseWalk only passes the request on, and func_801A56E4 reads it as its own struct
        effectPoseWalk(arg0->unk30, func_801A56E4, (EffectDrawRequest *)&req);
    }
    frame = arg0->unkC - 32;
    if (frame < 48) {
        bounds.x = bounds.y = 0x7FFF;
        bounds.w = bounds.h = -0x7FFF;
        minDepth = 0x10000;
        SetRotMatrix(&D_800F02C8);
        SetTransMatrix(&D_800F02C8);
        visible = 0;
        for (i = 0; i < arg0->unkE; i++) {
            visible |= func_801A7738(&bounds, arg0->unk14[i], &minDepth);
        }
        minDepth -= 0x80;
        if (visible != 0 && minDepth > 0) {
            bounds.w -= bounds.x;
            bounds.h -= bounds.y;
            bounds.x += bounds.w / 2;
            bounds.y += bounds.h / 2;
            gte_ldv0(&arg0->unk28);
            gte_rtps();
            gte_stsxy(&screen);
            gte_stszotz(&screen.vz);
            screen.vz = 0x18000 / screen.vz;
            if (bounds.w < screen.vz) {
                bounds.w = screen.vz;
            }
            if (bounds.h < screen.vz) {
                bounds.h = screen.vz;
            }
            D_801AFA10.m[0][0] = bounds.w;
            D_801AFA10.m[1][1] = bounds.h;
            D_801AFA10.t[0] = bounds.x;
            D_801AFA10.t[1] = bounds.y;
            // two steps because a single expression doesn't match
            scale = rsin(frame * 2048 / 48);
            scale = ONE - scale;
            if (frame < 8) {
                D_801AFA10.m[0][0] = D_801AFA10.m[0][0] * frame / 8;
                D_801AFA10.m[1][1] = D_801AFA10.m[1][1] * frame / 8;
            }
            SetRotMatrix(&D_801AFA10);
            SetTransMatrix(&D_801AFA10);
            if (frame < 12) {
                level = 16 - frame * 16 / 12;
            } else if (frame < 24) {
                level = (frame - 12) * 16 / 12;
            } else {
                level = (frame - 24) * 16 / 12 + 16;
                if (level >= 32) {
                    level = 64 - level;
                }
            }
            if (level >= 32) {
                level = 31;
            }
            func_801A70DC(&D_801A8E20, D_801A8E20.unk8, (minDepth >> 2) + 17, scale, level);
        }
    }
    if (arg0->unkC == 0) {
        func_800C4764(D_801A878C, 0, 0x80);
    }
    frame = arg0->unkC - 48;
    if (frame < 16) {
        // counts down because an ascending loop doesn't match
        for (count = 4; count != 0; count--) {
            task = func_800B2A84(&D_801AF9E0, func_801A6684);
            if (task == NULL) {
                break;
            }
            task->unkC.pad = 0;
            pitch = rand();
            yaw = rand();
            func_801A7890(pitch, yaw, &task->unkC);
            speed = (rand() & 0x7FF) + 0x800;
            task->unkC.vx = (task->unkC.vx * speed) >> 12;
            task->unkC.vy = (task->unkC.vy * speed) >> 12;
            task->unkC.vz = (task->unkC.vz * speed) >> 12;
            task->unk14 = task->unk16 = task->unk18 = 0;
            task->unk1A = -task->unkC.vx >> 7;
            task->unk1B = -task->unkC.vy >> 7;
            task->unk1C = -task->unkC.vz >> 7;
            task->unkC.vx += arg0->unk28.vx;
            task->unkC.vy += arg0->unk28.vy;
            task->unkC.vz += arg0->unk28.vz;
        }
    }
    if (arg0->unkC >= 80) {
        buffer = D_801D3628->unk1A2C[0];
        if (arg0->unkC == 80) {
            func_800C00D8(D_801D3600->anims->parts, D_801D3600->anims->unk010);
            func_800B2FF8(buffer, &arg0->unk10);
            arg0->unkC++;
        }
        return arg0->unk10 != 0 ? 2 : 0;
    }
    arg0->unkC++;
    return 0;
}

static void func_801A7E60(func_801A839C_scratch *arg0) {
    func_801A7E60_rec *rec;
    s32 *data;
    s32 count;
    s32 minX;
    s32 temp; // which vertex is leftmost, then the index being swapped: the match needs one variable for both
    s32 word;

    data = arg0->unk20;
    count = *data;
    arg0->unk20 = data + 1;
    // after the count, the list at unk20 holds func_801A7E60_rec records
    rec = (func_801A7E60_rec *)arg0->unk20;
    // counts down because an ascending loop doesn't match
    while (--count != -1) {
        // each index counts words, and an SVECTOR starts there
        arg0->unk34[0] = *(SVECTOR *)&arg0->unk4[rec->unk4];
        arg0->unk34[1] = *(SVECTOR *)&arg0->unk4[rec->unk6];
        arg0->unk34[2] = *(SVECTOR *)&arg0->unk4[rec->unk8];
        temp = 0;
        minX = arg0->unk34[0].vx;
        if (arg0->unk34[1].vx < minX) {
            minX = arg0->unk34[1].vx;
            temp = 1;
        }
        if (arg0->unk34[2].vx < minX) {
            temp = rec->unk4;
            rec->unk4 = rec->unk8;
            rec->unk8 = rec->unk6;
            rec->unk6 = temp;
            word = rec->unk0;
            rec->unk0 = rec->unk10;
            rec->unk10 = rec->unkC;
            rec->unkC = word;
        } else if (temp == 1) {
            temp = rec->unk4;
            rec->unk4 = rec->unk6;
            rec->unk6 = rec->unk8;
            rec->unk8 = temp;
            word = rec->unk0;
            rec->unk0 = rec->unkC;
            rec->unkC = rec->unk10;
            rec->unk10 = word;
        }
        rec->unk4 += rec->unk4 >> 1;
        rec->unk6 += rec->unk6 >> 1;
        rec->unk8 += rec->unk8 >> 1;
        rec++;
    }
    arg0->unk20 = (s32 *)rec;
}

static void func_801A8008(func_801A839C_scratch *arg0) {
    func_801A6E90_rec *rec;
    s32 *data;
    s32 count;
    s32 minX;
    s32 leftmost;
    s32 index;
    s32 word;

    data = arg0->unk20;
    count = *data;
    arg0->unk20 = data + 1;
    // after the count, the list at unk20 holds func_801A6E90_rec records
    rec = (func_801A6E90_rec *)arg0->unk20;
    // counts down because an ascending loop doesn't match
    while (--count != -1) {
        // each index counts words, and an SVECTOR starts there
        arg0->unk34[0] = *(SVECTOR *)&arg0->unk4[rec->unk4];
        arg0->unk34[1] = *(SVECTOR *)&arg0->unk4[rec->unk6];
        arg0->unk34[2] = *(SVECTOR *)&arg0->unk4[rec->unk8];
        arg0->unk34[3] = *(SVECTOR *)&arg0->unk4[rec->unkA];
        leftmost = 0;
        minX = arg0->unk34[0].vx;
        if (arg0->unk34[1].vx < minX) {
            minX = arg0->unk34[1].vx;
            leftmost = 1;
        }
        if (arg0->unk34[2].vx < minX) {
            minX = arg0->unk34[2].vx;
            leftmost = 2;
        }
        if (arg0->unk34[3].vx < minX) {
            index = rec->unk4;
            rec->unk4 = rec->unkA;
            rec->unkA = index;
            index = rec->unk6;
            rec->unk6 = rec->unk8;
            rec->unk8 = index;
            word = rec->unk0;
            rec->unk0 = rec->unk14;
            rec->unk14 = word;
            word = rec->unkC;
            rec->unkC = rec->unk10;
            rec->unk10 = word;
        } else if (leftmost == 1) {
            index = rec->unk4;
            rec->unk4 = rec->unk6;
            rec->unk6 = rec->unkA;
            rec->unkA = rec->unk8;
            rec->unk8 = index;
            word = rec->unk0;
            rec->unk0 = rec->unkC;
            rec->unkC = rec->unk14;
            rec->unk14 = rec->unk10;
            rec->unk10 = word;
        } else if (leftmost == 2) {
            index = rec->unk4;
            rec->unk4 = rec->unk8;
            rec->unk8 = rec->unkA;
            rec->unkA = rec->unk6;
            rec->unk6 = index;
            word = rec->unk0;
            rec->unk0 = rec->unk10;
            rec->unk10 = rec->unk14;
            rec->unk14 = rec->unkC;
            rec->unkC = word;
        }
        rec->unk4 += rec->unk4 >> 1;
        rec->unk6 += rec->unk6 >> 1;
        rec->unk8 += rec->unk8 >> 1;
        rec->unkA += rec->unkA >> 1;
        rec++;
    }
    arg0->unk20 = (s32 *)rec;
}

static void func_801A8274(func_801A839C_scratch *arg0) {
    arg0->unk4 = (s32 *)arg0->unk0->unk8; // the records index these vertices in words
    arg0->unk20 = (s32 *)((u8 *)arg0->unk0 + arg0->unk0->unk0) + 4; // unk0->unk0 is an offset in bytes
    func_801A7E60(arg0);
    func_801A8008(arg0);
}

static void func_801A82CC(D_801A8E20_Struct *arg0) {
    SVECTOR *vert = arg0->unk8;
    s32 count = arg0->unk4;
    s32 zeros;
    s32 dist; // the match needs dist declared before shift
    s32 shift;
    s32 half;

    do {
        dist = vert->vx * vert->vx + vert->vy * vert->vy;
        if (dist == 0) {
            *(s32 *)&vert->vz = 0; // clears vz and pad in one store
        } else {
            gte_ldlzc(dist);
            gte_nop();
            gte_nop();
            gte_stlzc(&zeros);
            zeros &= ~1;
            shift = zeros - 24;
            half = (31 - zeros) >> 1;
            // the match needs shift reused for the scaled value
            if (shift <= 0) {
                shift = dist >> (24 - zeros);
            } else {
                shift = dist << shift;
            }
            dist = D_801AFA54[shift - 64] << half; // the scaled value is always 64 to 255
            dist >>= 12;
            vert->pad = dist >> 5;
        }
        vert++;
    } while (--count != 0); // the match needs the countdown
}

static void func_801A839C(D_801A8E20_Struct *arg0) {
    func_801A839C_scratch *scratch;

    func_801A82CC(arg0);
    scratch = func_800B3698(sizeof(func_801A839C_scratch));
    scratch->unk0 = arg0;
    func_801A8274(scratch);
    func_800B36B8(sizeof(func_801A839C_scratch));
}

static s32 func_801A83E0(func_801A83E0_arg0 *arg0) {
    SVECTOR pos;
    func_801A7918_arg0 *task;
    s32 i;
    s32 liveTasks;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801D3624 = D_801D3628->unk1A2C[0];
    } else {
        arg0->unk10 = 1;
        D_801D3624 = D_801D3628->unk1A2C[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            func_801A839C(&D_801A8E20);
            arg0->unkF = 1;
            func_800B2A00(&D_801AF9F0, &D_801D3628->unk800, sizeof(D_801D3628->unk800), 1);
            func_800B2A00(&D_801AF9E0, D_801D3628->unk0, sizeof(D_801D3628->unk0[0]), D_801B1BD4_UNK0_COUNT);
            task = func_800B2A84(&D_801AF9F0, func_801A7918);
            // the fill clears everything after the node, as whole words
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
            effectPoseInit(&D_801AABF0, task->unk30, sizeof(task->unk30));
            task->unkE = D_801D3600->anims->unk010;
            task->unk28.vx = task->unk28.vy = task->unk28.vz = 0;
            for (i = 0; i < task->unkE; i++) {
                task->unk14[i] = &D_800EF2D0[D_801D3600->anims->parts[i].half[0].unk0];
                func_800C6DEC(task->unk14[i], &pos);
                pos.vy = task->unk14[i]->unk036 - 0x200;
                task->unk28.vx += pos.vx;
                task->unk28.vy += pos.vy;
                task->unk28.vz += pos.vz;
            }
            task->unk28.vx /= task->unkE;
            task->unk28.vy /= task->unkE;
            task->unk28.vz /= task->unkE;
        }
    }
    if (arg0->unkF != 0) {
        func_801A542C(&D_800F02C8, &D_801AFA34);
        liveTasks = func_800B2B68(&D_801AF9F0);
        func_800B2B68(&D_801AF9E0);
        if (arg0->unkF != 0 && liveTasks == 0) {
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A86B0(EffectAnimSet *arg0) {
    func_801A83E0_arg0 *task;

    func_800BB084(&D_801B1BD4);
    D_801D3628 = &D_801B1BD4;
    D_801D3600 = arg0;
    D_801D3604 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801AFA00, &D_801D3610, sizeof(D_801D3610), 1);
    task = func_800B2A84(&D_801AFA00, func_801A83E0);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A8A74);
    return &D_801AFA00;
}
