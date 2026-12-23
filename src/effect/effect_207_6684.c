/**
 * @file effect_207_6684.c
 * @brief Maelstrom
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_207_6684.h"
#include "psxsdk/inline_c.h"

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
    /** 0x0000 */ u8 unk0[64][0x20];
    /** 0x0800 */ u8 unk800[0x4E8];
    /** 0x0CE8 */ u8 unkCE8[0x1A2C - 0xCE8];
    /** 0x1A2C */ u8 unk1A2C[2][0x10000];
} D_801B1BD4_data;

extern u8 D_801A8A74[];
extern BattleSpriteAnim D_801A8C10;
extern func_800B2A84_List D_801AFA00;
extern D_801B1BD4_data D_801B1BD4;
extern EffectAnimSet *D_801D3600;
extern BattleEffectSlot *D_801D3604;
extern func_801A83E0_arg0 D_801D3610;
extern void *D_801D3624;
extern D_801B1BD4_data *D_801D3628;

static s32 func_801A6684(func_801A6684_arg0 *arg0);
static void func_801A67A0(func_801A70DC_scratch *arg0);
static void func_801A69EC(func_801A70DC_scratch *arg0);
static void func_801A6CAC(func_801A70DC_scratch *arg0);
static void func_801A6E90(func_801A70DC_scratch *arg0);
static s32 func_801A768C(RECT *arg0, SVECTOR *arg1, s32 *arg2);
static s32 func_801A7738(RECT *arg0, BattleEffectSlot *arg1, s32 *arg2);
static void func_801A7890(s32 arg0, s32 arg1, SVECTOR *arg2);
static void func_801A7E60(func_801A839C_scratch *arg0);
static void func_801A8008(func_801A839C_scratch *arg0);
static void func_801A8274(func_801A839C_scratch *arg0);
void func_801A82CC(D_801A8E20_Struct *arg0);
static void func_801A839C(D_801A8E20_Struct *arg0);
s32 func_801A83E0(func_801A83E0_arg0 *arg0);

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

INCLUDE_ASM("asm/ovl/effect_207/nonmatchings/effect_207_6684", func_801A70DC);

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

INCLUDE_ASM("asm/ovl/effect_207/nonmatchings/effect_207_6684", func_801A7918);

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

INCLUDE_ASM("asm/ovl/effect_207/nonmatchings/effect_207_6684", func_801A82CC);

static void func_801A839C(D_801A8E20_Struct *arg0) {
    func_801A839C_scratch *scratch;

    func_801A82CC(arg0);
    scratch = func_800B3698(sizeof(func_801A839C_scratch));
    scratch->unk0 = arg0;
    func_801A8274(scratch);
    func_800B36B8(sizeof(func_801A839C_scratch));
}

INCLUDE_ASM("asm/ovl/effect_207/nonmatchings/effect_207_6684", func_801A83E0);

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
