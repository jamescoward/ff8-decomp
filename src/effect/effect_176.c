/**
 * @file effect_176.c
 * @brief Sand Storm
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "effect/lib/emit_mode.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"


#define D_801C3038_COUNT 1
#define D_801C3058_COUNT 100
#define D_801C3EA8_COUNT 150
#define D_801C4CB8_COUNT 7
#define D_801C4D48_COUNT 17
#define D_801C5008_ROWS 16
#define D_801C5008_COLUMNS 16
#define D_801C5008_BUFFERS 2
#define FUNC_801A0104_COLUMNS 8

#define D_801A2634_HALF 0xC000

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801C3038_Node; /* 0x10 */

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
} D_801C3058_Node; /* 0x24 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801C3EA8_Entry; /* 0x18 */

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ u8 pad2[0x4 - 0x2];
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
} D_801C4CB8_Entry; /* 0x14 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ s32 unk10;
} D_801C4D48_Entry; /* 0x14 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
} D_801CF018_Struct; /* 0x10 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8[2][FUNC_801A0104_COLUMNS + 1];
    /** 0x98 */ s32 unk98;
    /** 0x9C */ s32 unk9C;
} func_801A03C4_scratch; /* 0xA0 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
} func_801A07E0_scratch; /* 0x28 */

/** func_801A1A24's view of a BattleEffectSlot, with the slot's three angles as one vector. */
typedef struct {
    /** 0x00 */ u8 pad00[0x0C - 0x00];
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ u8 pad14[0x9C - 0x14];
} func_801A1A24_slot; /* 0x9C */

extern u8 D_801A2544[];
extern u8 D_801A2634[];
extern BattleSpriteAnim D_801C2C54;
extern u8 D_801C2E00[];
extern u8 D_801C2F3C[];
extern MATRIX D_801C3008;
extern EffectAnimSet *D_801C3028;
extern s32 D_801C302C;
extern s32 D_801C3030;
extern D_801C3038_Node D_801C3038[D_801C3038_COUNT];
extern func_800B2A84_List D_801C3048;
extern D_801C3058_Node D_801C3058[D_801C3058_COUNT];
extern func_800B2A84_List D_801C3E68;
extern u8 *D_801C3E78;
extern void *D_801C3E7C;
extern s32 D_801C3E80;
extern SVECTOR D_801C3E88;
extern SVECTOR D_801C3E90;
extern SVECTOR D_801C3E98;
extern SVECTOR D_801C3EA0;
extern D_801C3EA8_Entry D_801C3EA8[D_801C3EA8_COUNT];
extern D_801C4CB8_Entry D_801C4CB8[D_801C4CB8_COUNT];
extern D_801C4D48_Entry D_801C4D48[D_801C4D48_COUNT];
extern D_801C4D48_Entry D_801C4EA8[D_801C4D48_COUNT];
extern D_801C4D48_Entry *D_801C4FFC;
extern POLY_FT4 D_801C5008[D_801C5008_ROWS * D_801C5008_COLUMNS][D_801C5008_BUFFERS];
extern POLY_FT4 D_801CA008[D_801C5008_ROWS * D_801C5008_COLUMNS][D_801C5008_BUFFERS];
extern POLY_FT4 (*D_801CF008)[D_801C5008_BUFFERS];
extern D_801CF018_Struct D_801CF018;
extern D_801CF018_Struct D_801CF028;
extern D_801CF018_Struct *D_801CF038;
static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0);
void func_801A0104(void);
static void func_801A03C4(s32 arg0, s32 arg1);
static void func_801A07E0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
static s32 func_801A0BE4(D_801C3058_Node *arg0);
static s32 func_801A1258(D_801C3058_Node *arg0);
static s32 func_801A16B8(D_801C3058_Node *arg0);
static s32 func_801A1A24(D_801C3058_Node *arg0);
static s32 func_801A1F48(D_801C3058_Node *arg0);
static s32 func_801A24D4(D_801C3038_Node *arg0);

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801C3038_Node *head;
    D_801C3058_Node *task;
    s32 i;

    D_801C3E78 = D_801A2634;
    D_801C3028 = arg0;
    D_801C302C = arg0->anims->parts->half[0].unk0;
    D_801C3030 = arg0->slot;
    func_800B2A00(&D_801C3048, D_801C3038, sizeof(D_801C3038_Node), D_801C3038_COUNT);
    head = func_800B2A84(&D_801C3048, func_801A24D4);
    head->unkC = 0;
    func_800B2A00(&D_801C3E68, D_801C3058, sizeof(D_801C3058_Node), D_801C3058_COUNT);
    task = func_800B2A84(&D_801C3E68, func_801A1F48);
    task->unkC = 0;
    for (i = 0; i < D_801C3EA8_COUNT; i++) {
        D_801C3EA8[i].unk0 = 0;
    }
    func_800C3BE0(D_801A2544);
    func_800BB084(D_801A2634);
    return &D_801C3048;
}

#ifdef NON_MATCHING
void func_801A0104(void) {
    POLY_FT4 *prim;
    s32 i;
    s32 j;
    s32 k;
    s32 rows;
    s32 offset;
    u8 left;
    u8 right;
    s32 top;
    s32 bottom;

    rows = D_801C5008_ROWS / 2;
    for (i = 0; i < rows; i++) {
        offset = 255 / rows * i;
        bottom = 255 / rows + offset;
        top = 255 - offset;
        if (i == rows - 1) {
            bottom = 255;
        }
        bottom = 255 - bottom;
        left = 63;
        right = 0;
        for (j = 0; j < FUNC_801A0104_COLUMNS; j++) {
            left ^= 63;
            right ^= 63;
            for (k = 0; k < D_801C5008_BUFFERS; k++) {
                prim = &D_801CF008[i * D_801C5008_COLUMNS + j][k];
                prim->tag = EFFECT_PRIM_TAG(POLY_FT4);
                *(u32 *)&prim->r0 = EFFECT_PRIM_CODE(0x2E) | 0x808080;
                prim->u0 = prim->u2 = left;
                prim->u1 = prim->u3 = right;
                prim->v0 = prim->v1 = bottom;
                prim->v2 = prim->v3 = top;
                prim->clut = getClut(320, 253);
                prim->tpage = getTPage(1, 1, 576, 256);
            }
        }
    }
    for (i = 0; i < rows; i++) {
        offset = 255 / rows * i;
        bottom = 255 / rows + offset;
        top = 255 - offset;
        if (i == rows - 1) {
            bottom = 255;
        }
        bottom = 255 - bottom;
        left = 63;
        right = 0;
        for (j = 0; j < FUNC_801A0104_COLUMNS; j++) {
            left ^= 63;
            right ^= 63;
            for (k = 0; k < D_801C5008_BUFFERS; k++) {
                prim = &D_801CF008[(i + rows) * D_801C5008_COLUMNS + j][k];
                prim->tag = EFFECT_PRIM_TAG(POLY_FT4);
                *(u32 *)&prim->r0 = EFFECT_PRIM_CODE(0x2E) | 0x808080;
                prim->u0 = prim->u2 = left;
                prim->u1 = prim->u3 = right;
                prim->v0 = prim->v1 = bottom;
                prim->v2 = prim->v3 = top;
                prim->clut = getClut(320, 254);
                prim->tpage = getTPage(1, 1, 512, 256);
            }
        }
    }
    for (i = 0; i < D_801C4D48_COUNT; i++) {
        D_801C4FFC[i].unk0.vx = 0;
        D_801C4FFC[i].unk0.vy = i * 100 / (D_801C4D48_COUNT - 1);
        D_801C4FFC[i].unk0.vz = 0;
        D_801C4FFC[i].unk10 = 300;
    }
    D_801CF038->unk0.vx = D_801CF038->unk0.vy = D_801CF038->unk0.vz = 0;
    D_801CF038->unk8.vx = D_801CF038->unk8.vy = D_801CF038->unk8.vz = 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_176/nonmatchings/effect_176", func_801A0104);
#endif

static void func_801A03C4(s32 arg0, s32 arg1) {
    func_801A03C4_scratch *scratch;
    POLY_FT4 *prim;
    s32 i;
    s32 j;
    s32 ring;
    s32 radius; // also holds the index of the previous ring, which the match needs
    u32 color;

    scratch = func_800B3698(sizeof(*scratch));
    color = arg1 | (arg1 << 8) | (arg1 << 16) | EFFECT_PRIM_CODE(0x2E);
    scratch->unk0 = D_801C4FFC[0].unk0;
    radius = D_801C4FFC[0].unk10;
    ring = 0;
    for (i = 0; i < FUNC_801A0104_COLUMNS; i++) {
        scratch->unk8[ring][i].vx = scratch->unk0.vx + (radius * rcos(arg0 + i * 512) >> 12);
        scratch->unk8[ring][i].vy = scratch->unk0.vy;
        scratch->unk8[ring][i].vz = scratch->unk0.vz + (radius * rsin(arg0 + i * 512) >> 12);
    }
    scratch->unk8[ring][i] = scratch->unk8[ring][0];
    for (i = 1; i < D_801C4D48_COUNT; i++) {
        scratch->unk0 = D_801C4FFC[i].unk0;
        ring ^= 1;
        radius = D_801C4FFC[i].unk10;
        arg0 += 64;
        for (j = 0; j < FUNC_801A0104_COLUMNS; j++) {
            scratch->unk8[ring][j].vx = scratch->unk0.vx + (radius * rcos(arg0 + j * 512) >> 12);
            scratch->unk8[ring][j].vy = scratch->unk0.vy;
            scratch->unk8[ring][j].vz = scratch->unk0.vz + (radius * rsin(arg0 + j * 512) >> 12);
        }
        scratch->unk8[ring][j] = scratch->unk8[ring][0];
        radius = ring ^ 1;
        for (j = 0; j < FUNC_801A0104_COLUMNS; j++) {
            prim = &D_801CF008[(i - 1) * D_801C5008_COLUMNS + j][D_801C3E80];
            gte_ldv3(&scratch->unk8[ring][j], &scratch->unk8[ring][j + 1], &scratch->unk8[radius][j]);
            gte_rtpt();
            *(u32 *)&prim->r0 = color;
            gte_stflg(&scratch->unk9C);
            if (!(scratch->unk9C & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_ldv0(&scratch->unk8[radius][j + 1]);
                gte_rtps();
                gte_stsxy(&prim->x3);
                gte_avsz4();
                gte_stotz(&scratch->unk98);
                addPrim(&D_800FA5E8->ot[scratch->unk98 >> 2], prim);
            }
        }
    }
    func_800B36B8(sizeof(*scratch));
}

static void func_801A07E0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    func_801A07E0_scratch *scratch;
    s32 i;
    s32 j;
    s32 t;
    s32 wave;

    scratch = func_800B3698(sizeof(*scratch));
    for (i = D_801C4D48_COUNT - 1; i >= 0; i--) {
        // written as i * ONE, the compiler folds it with the division and it doesn't match
        t = (i << 12) / (D_801C4D48_COUNT - 1);
        if (i > 0) {
            D_801C4FFC[i].unk8.vx = (s16)(D_801C4FFC[i - 1].unk8.vx - 64) + rand() % 128;
            D_801C4FFC[i].unk8.vy = (s16)(D_801C4FFC[i - 1].unk8.vy - 64) + rand() % 128;
            D_801C4FFC[i].unk8.vz = (s16)(D_801C4FFC[i - 1].unk8.vz - 64) + rand() % 128;
        } else {
            D_801C4FFC[i].unk8.vx = D_801CF038->unk0.vx;
            D_801C4FFC[i].unk8.vy = D_801CF038->unk0.vy;
            D_801C4FFC[i].unk8.vz = D_801CF038->unk0.vz;
            D_801CF038->unk8.vx = (s16)(D_801CF038->unk8.vx - 256) + rand() % 512;
            D_801CF038->unk8.vy = (s16)(D_801CF038->unk8.vy - 256) + rand() % 512;
            D_801CF038->unk8.vz = (s16)(D_801CF038->unk8.vz - 256) + rand() % 512;
            D_801CF038->unk0.vx += rsin(D_801CF038->unk8.vx) * 512 >> 12;
            D_801CF038->unk0.vy += rsin(D_801CF038->unk8.vy) * 512 >> 12;
            D_801CF038->unk0.vz += rsin(D_801CF038->unk8.vz) * 512 >> 12;
        }
        scratch->unk0.vx = rsin(D_801C4FFC[i].unk8.vx) * 288 >> 12;
        scratch->unk0.vy = rsin(D_801C4FFC[i].unk8.vy) * 288 >> 12;
        scratch->unk0.vz = rsin(D_801C4FFC[i].unk8.vz) * 288 >> 12;
        RotMatrixYXZ(&scratch->unk0, &scratch->unk8);
        scratch->unk0.vx = -arg2 * ((t * 3584 >> 12) + 512) >> 12;
        scratch->unk0.vy = 0;
        scratch->unk0.vz = 0;
        ApplyMatrixSV(&scratch->unk8, &scratch->unk0, &scratch->unk0);
        D_801C4FFC[i].unk0.vx = scratch->unk0.vx;
        wave = arg0 * t >> 12;
        D_801C4FFC[i].unk0.vy = (scratch->unk0.vy >> 4) - wave;
        D_801C4FFC[i].unk0.vz = scratch->unk0.vz;
        wave = rsin((arg4 * t >> 12) + arg5);
        for (j = 0; j < 1; j++) {
            wave = rsin(wave >> 2);
        }
        D_801C4FFC[i].unk10 = arg1 * (ONE - ((ONE - arg3) * wave >> 12)) >> 12;
    }
    func_800B36B8(sizeof(*scratch));
}

static s32 func_801A0BE4(D_801C3058_Node *arg0) {
    MATRIX m;
    SVECTOR pos;
    SVECTOR offset;
    s32 height;
    s32 radius;
    s32 sway;
    s32 width;
    s32 swing;
    s32 phase;
    s32 time;
    s32 t;

    time = arg0->unkC;
    if (time < 26) {
        t = (time << 12) / 26;
        height = (t * 200 >> 12) + 100;
        radius = (t * 500 >> 12) + 300;
        sway = t * 100 >> 12;
        width = ONE;
        swing = 0;
        phase = 0;
    } else {
        time -= 26;
        if (time < 20) {
            t = (time << 12) / 20;
            height = (t * 600 >> 12) + 300;
            radius = (t * 700 >> 12) + 800;
            sway = (t * 100 >> 12) + 100;
            width = (-(t * 2176) >> 12) + ONE;
            swing = t * 1024 >> 12;
            phase = 0;
        } else {
            time -= 20;
            if (time < 10) {
                t = -rsin(time * 102 + 1024) + ONE;
                height = (t * 5100 >> 12) + 900;
                t = (time << 12) / 10;
                radius = (t * 300 >> 12) + 1500;
                sway = (t * 800 >> 12) + 200;
                width = (-(t * 512) >> 12) + 1920;
                swing = (t * 1024 >> 12) + 1024;
                phase = 0;
            } else {
                time -= 10;
                if (time < 16) {
                    t = (time << 12) / 16;
                    height = 6000;
                    radius = 1800;
                    sway = 1000;
                    width = (-(t * 256) >> 12) + 1408;
                    swing = 2048;
                    phase = t * 256 >> 12;
                } else {
                    time -= 16;
                    if (time < 16) {
                        t = (time << 12) / 16;
                        height = (t * 4000 >> 12) + 6000;
                        radius = (t * 2600 >> 12) + 1800;
                        sway = (-(t * 300) >> 12) + 1000;
                        width = 1152;
                        swing = (-(t * 1024) >> 12) + 2048;
                        phase = 256;
                    }
                }
            }
        }
    }
    if (arg0->unkC >= 26) {
        time = arg0->unkC - 26;
        t = (time << 12) / 38;
        pos.vx = arg0->unk10.vx + ((D_801C3E90.vx - arg0->unk10.vx) * t >> 12);
        pos.vz = arg0->unk10.vz + ((D_801C3E90.vz - arg0->unk10.vz) * t >> 12);
        t = arg0->unk1C * rsin(arg0->unk20) >> 12;
        offset.vx = t;
        offset.vz = offset.vy = 0;
        ApplyMatrixSV(&D_800EF2D0[D_801C3030].mtx, &offset, &offset);
        pos.vx += offset.vx;
        pos.vz += offset.vz;
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            arg0->unk1C += arg0->unk1E;
            arg0->unk20 += arg0->unk22;
            arg0->unk22 -= arg0->unk22 >> 5;
        }
    } else {
        pos.vx = arg0->unk10.vx;
        pos.vz = arg0->unk10.vz;
    }
    if (arg0->unkE != 0) {
        D_801C4FFC = D_801C4EA8;
        D_801CF008 = D_801CA008;
        D_801CF038 = &D_801CF028;
        D_801C3EA0.pad = radius;
        D_801C3EA0.vx = pos.vx;
        D_801C3EA0.vz = pos.vz;
    } else {
        D_801C4FFC = D_801C4D48;
        D_801CF008 = D_801C5008;
        D_801CF038 = &D_801CF018;
        D_801C3E98.pad = radius;
        D_801C3E98.vx = pos.vx;
        D_801C3E98.vz = pos.vz;
    }
    func_801A07E0(height, radius, sway, width, swing, phase);
    D_801C3008.t[0] = pos.vx;
    D_801C3008.t[1] = 0;
    D_801C3008.t[2] = pos.vz;
    CompMatrix(&D_800F02C8, &D_801C3008, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    // The match needs these two values in variables from above.
    if (arg0->unkC < 16) {
        width = arg0->unkC * 8;
    } else if (arg0->unkC < 80) {
        width = 128;
    } else {
        width = 128 - (arg0->unkC - 80) * 16;
    }
    t = arg0->unkC * 100;
    if (arg0->unkE != 0) {
        t = -t;
        D_801C4FFC = D_801C4EA8;
        D_801CF008 = D_801CA008;
        D_801CF038 = &D_801CF028;
    } else {
        D_801C4FFC = D_801C4D48;
        D_801CF008 = D_801C5008;
        D_801CF038 = &D_801CF018;
    }
    func_801A03C4(t, width);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC > 87) * 2;
}

static s32 func_801A1258(D_801C3058_Node *arg0) {
    BattleSpritePrim *prim;
    SVECTOR *centre;
    s32 angle;
    s32 amount;
    s32 count;
    s32 active;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801C2C54;
    prim->flags = 0;
    for (i = 0; i < D_801C3EA8_COUNT; i++) {
        if (D_801C3EA8[i].unk0 & arg0->unkE) {
            prim->frame = D_801C3EA8[i].unk4;
            func_800C96E4(&D_801C3EA8[i].unk8, D_801C3EA8[i].unk6, -(D_801C3EA8[i].unk6 >> 4));
            D_801C3E7C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801C3E7C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801C3EA8[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801C3EA8[i].unk0 = 0;
                } else {
                    active++;
                    D_801C3EA8[i].unk8.vx += D_801C3EA8[i].unk10.vx;
                    D_801C3EA8[i].unk8.vy += D_801C3EA8[i].unk10.vy;
                    D_801C3EA8[i].unk8.vz += D_801C3EA8[i].unk10.vz;
                    D_801C3EA8[i].unk10.vx -= D_801C3EA8[i].unk10.vx >> 3;
                    D_801C3EA8[i].unk10.vy += D_801C3EA8[i].unk10.vy >> 4;
                    D_801C3EA8[i].unk10.vz -= D_801C3EA8[i].unk10.vz >> 3;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 81) {
        count = (arg0->unkC >> 5) + 1;
        if (arg0->unkE == 1) {
            centre = &D_801C3E98;
        } else {
            centre = &D_801C3EA0;
        }
        for (i = 0; i < count; i++) {
            for (j = 0; j < D_801C3EA8_COUNT; j++) {
                if (D_801C3EA8[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801C3EA8_COUNT) {
                break;
            }
            D_801C3EA8[j].unk0 = arg0->unkE;
            D_801C3EA8[j].unk4 = 0;
            D_801C3EA8[j].unk6 = rand() % 5120 + (s16)((arg0->unkC << 1) + 0x600);
            D_801C3EA8[j].unk8 = *centre;
            angle = rand() % 4096;
            amount = centre->pad + rand() % 300;
            D_801C3EA8[j].unk8.vx += amount * rcos(angle) >> 12;
            D_801C3EA8[j].unk8.vz += amount * rsin(angle) >> 12;
            amount = rand() % 50 + 20;
            D_801C3EA8[j].unk10.vx = amount * rcos(angle) >> 12;
            D_801C3EA8[j].unk10.vy = -(rand() % 10 + 10);
            D_801C3EA8[j].unk10.vz = amount * rsin(angle) >> 12;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A16B8(D_801C3058_Node *arg0) {
    BattleSpritePrim *prim;
    s32 angle;
    s32 amount;
    s32 active;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801C2C54;
    prim->flags = 0;
    for (i = 0; i < D_801C3EA8_COUNT; i++) {
        if (D_801C3EA8[i].unk0 & arg0->unkE) {
            prim->frame = D_801C3EA8[i].unk4;
            func_800C96E4(&D_801C3EA8[i].unk8, D_801C3EA8[i].unk6, -(D_801C3EA8[i].unk6 >> 4));
            D_801C3E7C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801C3E7C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801C3EA8[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801C3EA8[i].unk0 = 0;
                } else {
                    active++;
                    D_801C3EA8[i].unk8.vx += D_801C3EA8[i].unk10.vx;
                    D_801C3EA8[i].unk8.vz += D_801C3EA8[i].unk10.vz;
                    D_801C3EA8[i].unk10.vx -= D_801C3EA8[i].unk10.vx >> 3;
                    D_801C3EA8[i].unk10.vz -= D_801C3EA8[i].unk10.vz >> 3;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 3) {
        for (i = 0; i < 6; i++) {
            for (j = 0; j < D_801C3EA8_COUNT; j++) {
                if (D_801C3EA8[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801C3EA8_COUNT) {
                break;
            }
            D_801C3EA8[j].unk0 = arg0->unkE;
            D_801C3EA8[j].unk4 = 0;
            D_801C3EA8[j].unk6 = rand() % 1280 + 0x400;
            D_801C3EA8[j].unk8 = arg0->unk10;
            angle = rand() % 4096;
            amount = rand() % 50 + 20;
            D_801C3EA8[j].unk10.vx = amount * rcos(angle) >> 12;
            D_801C3EA8[j].unk10.vz = amount * rsin(angle) >> 12;
        }
    }
    if (arg0->unkC == 2) {
        func_800BFE1C(&D_801C3028->anims->parts[arg0->unk1A]);
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A1A24(D_801C3058_Node *arg0) {
    SVECTOR pos;
    MATRIX m;
    D_801C3058_Node *task;
    BattleEffectSlot *slot;
    D_801C4CB8_Entry *entry;
    s32 index;

    if (arg0->unk1E > 0) {
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            arg0->unk1E--;
        }
        return 0;
    }
    index = arg0->unkE;
    if (arg0->unkC == 0) {
        D_801C4CB8[index].unk0 = D_800EF2D0[index].flags & (BATTLE_SLOT_FLAG_UNK20 | BATTLE_SLOT_FLAG_UNK1000);
        D_801C4CB8[index].unkC = D_800EF2D0[index].pos;
        D_801C4CB8[index].unk4 = ((func_801A1A24_slot *)D_800EF2D0)[index].unkC;
    }
    if (arg0->unkC < 32) {
        D_800EF2D0[index].flags |= BATTLE_SLOT_FLAG_UNK20 | BATTLE_SLOT_FLAG_UNK1000;
        D_800EF2D0[index].unkC = arg0->unk18 * arg0->unkC / 44;
        D_800EF2D0[index].facing = arg0->unkC * ONE / 32;
        pos.vx = arg0->unk10.vx - D_801C4CB8[index].unkC.vx;
        pos.vy = arg0->unk10.vy - D_801C4CB8[index].unkC.vy;
        pos.vz = arg0->unk10.vz - D_801C4CB8[index].unkC.vz;
        RotMatrixYXZ((SVECTOR *)&D_800EF2D0[index].unkC, &m);
        ApplyMatrixSV(&m, &pos, &pos);
        D_800EF2D0[index].pos.vx = arg0->unk10.vx - pos.vx;
        D_800EF2D0[index].pos.vy = arg0->unk10.vy - pos.vy;
        D_800EF2D0[index].pos.vz = arg0->unk10.vz - pos.vz;
        if (arg0->unk1C != 0) {
            pos = D_801C3EA0;
        } else {
            pos = D_801C3E98;
        }
        D_800EF2D0[index].pos.vx += (pos.vx - arg0->unk10.vx) * D_800EF2D0[index].facing >> 12;
        D_800EF2D0[index].pos.vy += arg0->unk20;
        D_800EF2D0[index].pos.vz += (pos.vz - arg0->unk10.vz) * D_800EF2D0[index].facing >> 12;
    } else if (arg0->unkC < 44) {
        if (arg0->unkC == 32) {
            arg0->unk20 /= 8;
        }
    } else {
        D_800EF2D0[index].pos.vx = D_801C4CB8[index].unkC.vx;
        D_800EF2D0[index].pos.vy -= arg0->unk20;
        D_800EF2D0[index].pos.vz = D_801C4CB8[index].unkC.vz;
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 32) {
        arg0->unk20 += arg0->unk22;
        arg0->unk22 += arg0->unk22 / 12;
        if (arg0->unk20 < -10000) {
            arg0->unk20 = -10000;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 52) {
        return 0;
    }
    D_800EF2D0[index].flags &= ~(BATTLE_SLOT_FLAG_UNK20 | BATTLE_SLOT_FLAG_UNK1000);
    D_800EF2D0[index].flags |= D_801C4CB8[index].unk0;
    D_800EF2D0[index].pos = D_801C4CB8[index].unkC;
    ((func_801A1A24_slot *)D_800EF2D0)[index].unkC = D_801C4CB8[index].unk4;
    task = func_800B2A84(&D_801C3E68, func_801A16B8);
    task->unkC = 0;
    task->unkE = 0x100 << arg0->unk1A;
    task->unk10 = D_801C4CB8[index].unkC;
    task->unk1A = arg0->unk1A;
    func_800C4764(D_801C2F3C, 0, 0x80);
    return 2;
}

static s32 func_801A1F48(D_801C3058_Node *arg0) {
    D_801C3058_Node *task;
    D_801C3058_Node *second;
    VECTOR delta;
    s32 slot;
    s32 i;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_800C6DEC(&D_800EF2D0[D_801C3030], &D_801C3E88);
        D_801C3E88.vy ^= D_801C3E88.pad;
        D_801C3E88.pad ^= D_801C3E88.vy;
        D_801C3E88.vy ^= D_801C3E88.pad;
        func_800B37E0(D_801C3028->unk002, &D_801C3E90);
        D_801C4FFC = D_801C4D48;
        D_801CF008 = D_801C5008;
        D_801CF038 = &D_801CF018;
        func_801A0104();
        D_801C4FFC = D_801C4EA8;
        D_801CF008 = D_801CA008;
        D_801CF038 = &D_801CF028;
        func_801A0104();
    }
    if (arg0->unkC == 12) {
        task = func_800B2A84(&D_801C3E68, func_801A0BE4);
        task->unkC = 0;
        task->unkE = 0;
        task->unk1C = rand() % 100 - 50;
        task->unk1E = rand() % 40 + 20;
        if (task->unk1C < 0) {
            task->unk1E = -task->unk1E;
        }
        task->unk20 = 0;
        task->unk22 = rand() % 150 + 150;
        func_800B3960(&D_800EF2D0[D_801C3030], 21, ONE, &task->unk10);
        second = func_800B2A84(&D_801C3E68, func_801A0BE4);
        second->unkC = 0;
        second->unkE = 1;
        second->unk1C = -task->unk1C;
        second->unk1E = -task->unk1E;
        second->unk20 = 0;
        second->unk22 = task->unk22;
        func_800B3960(&D_800EF2D0[D_801C3030], 22, ONE, &second->unk10);
        D_801C3E98.vy = D_801C3EA0.vy = 0;
        D_801C3E98.pad = D_801C3EA0.pad = 300;
    }
    if (arg0->unkC == 12) {
        task = func_800B2A84(&D_801C3E68, func_801A1258);
        task->unkC = 0;
        task->unkE = 1;
        task = func_800B2A84(&D_801C3E68, func_801A1258);
        task->unkC = 0;
        task->unkE = 2;
    }
    if (arg0->unkC == 57) {
        for (i = 0; i < D_801C3028->anims->unk010; i++) {
            slot = D_801C3028->anims->parts[i].half[0].unk0;
            task = func_800B2A84(&D_801C3E68, func_801A1A24);
            task->unkC = 0;
            task->unkE = slot;
            task->unk18 = (rand() % 2 + 1) << 12;
            task->unk1A = i;
            task->unk20 = 0;
            task->unk22 = -(rand() % 65 + 45);
            func_800B3960(&D_800EF2D0[slot], 241, 0, &task->unk10);
            delta.vx = D_801C3E98.vx - task->unk10.vx;
            delta.vz = D_801C3E98.vz - task->unk10.vz;
            slot = SquareRoot0(delta.vx * delta.vx + delta.vz * delta.vz);
            delta.vx = D_801C3EA0.vx - task->unk10.vx;
            delta.vz = D_801C3EA0.vz - task->unk10.vz;
            task->unk1C = slot < SquareRoot0(delta.vx * delta.vx + delta.vz * delta.vz);
            task->unk1E = rand() % 6;
        }
    }
    if (arg0->unkC == 14) {
        func_800C4764(D_801C2E00, 0, 0x80);
    }
    arg0->unkC++;
    return (arg0->unkC > 120) * 2;
}

static s32 func_801A24D4(D_801C3038_Node *arg0) {
    s32 done;

    D_801C3E80 = arg0->unkC & 1;
    D_801C3E7C = D_801C3E80 ? D_801C3E78 + D_801A2634_HALF : D_801C3E78;
    done = (func_800B2B68(&D_801C3E68) == 0) * 2;
    arg0->unkC++;
    return done;
}
