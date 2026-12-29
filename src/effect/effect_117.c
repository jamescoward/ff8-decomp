/**
 * @file effect_117.c
 * @brief Break
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object11.h"
#include "effect.h"
#include "effect/effect_117.h"
#include "effect/gte_func_801A459C.h"
#include "effect/lib/emit_common.h"
#include "psxsdk/inline_c.h"
#include "effect/effect_117_314C.h"

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8[1]; // variable length
} func_801A11B4_block;

#define FUNC_801A0020_FLAG_1 0x1
#define FUNC_801A0020_FLAG_2 0x2
#define FUNC_801A0020_FLAG_4 0x4
#define FUNC_801A0020_FLAG_8 0x8
#define FUNC_801A0020_FLAG_10 0x10

#define FUNC_801A0020_SCREEN_WIDTH 320
#define FUNC_801A0020_SCREEN_HEIGHT 216

// The values of the projected vertices' unk7: on which side of the level the vertex is.
#define FUNC_801A0020_UNK7_1 0x1
#define FUNC_801A0020_UNK7_2 0x2

typedef struct {
    /** 0x00 */ void *unk0;
    /** 0x04 */ func_801A0020_arg1 *unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ CVECTOR unk1C;
    /** 0x20 */ s32 unk20;
    /** 0x24 */ func_801A0020_arg1 unk24[4];
    /** 0x44 */ s32 unk44;
    /** 0x48 */ u8 pad48[0x4];
    /** 0x4C */ s32 unk4C;
    /** 0x50 */ u8 pad50[0x8];
    /** 0x58 */ u16 unk58;
    /** 0x5A */ u8 unk5A;
    /** 0x5B */ u8 pad5B[0x1];
    /** 0x5C */ SVECTOR unk5C;
    /** 0x64 */ s16 unk64;
    /** 0x66 */ s16 unk66;
} func_801A17C4_arg1; /* 0x68 */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_801A17C4_arg1 unk20;
} func_801A1B20_work; /* 0x88 */

// A corner of a triangle that is cut in two: its position, its projection and what it is drawn with.
typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ func_801A0020_arg1 unk8;
    /** 0x10 */ u8 unk10[2];
    /** 0x12 */ u8 pad12[0x2];
    /** 0x14 */ CVECTOR unk14;
} func_801A013C_arg0; /* 0x18 */

// The start of a BattleEffectPrim, and the corners in the scratchpad behind it.
typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ s32 *unk4;
    /** 0x08 */ u8 pad8[0x18];
    /** 0x20 */ s32 *unk20;
    /** 0x24 */ s32 unk24;
    /** 0x28 */ u8 pad28[0x4];
    /** 0x2C */ s32 unk2C;
    /** 0x30 */ func_801A013C_arg0 unk30[4];
    /** 0x90 */ func_801A013C_arg0 unk90[2];
} func_801A0274_arg0;

static void func_801A19C8(s16 **arg0, func_801A0020_arg1 **arg1, func_801A17C4_arg1 *arg2);

void *func_801A0274(func_801A0274_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
void *func_801A0A88(func_801A0274_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

static void *func_801A0000(EffectAnimSet *arg0) {
    return func_801A3B20(arg0);
}

void func_801A0020(SVECTOR *arg0, func_801A0020_arg1 *arg1, s32 arg2, s32 arg3) {
    // The match needs the loop to count down.
    while (--arg2 != -1) {
        gte_func_801A459C(arg0);
        gte_rtps();
        gte_stsxy(&arg1->unk0);
        gte_stszotz(&arg1->unk4);
        if ((s16)arg1->unk4 <= 0) {
            arg1->unk6 = FUNC_801A0020_FLAG_10;
        } else {
            if (arg1->unk0.vx < 0) {
                arg1->unk6 = FUNC_801A0020_FLAG_1;
            } else if (arg1->unk0.vx >= FUNC_801A0020_SCREEN_WIDTH) {
                arg1->unk6 = FUNC_801A0020_FLAG_2;
            } else {
                arg1->unk6 = 0;
            }
            if (arg1->unk0.vy < 0) {
                arg1->unk6 |= FUNC_801A0020_FLAG_4;
            } else if (arg1->unk0.vy >= FUNC_801A0020_SCREEN_HEIGHT) {
                arg1->unk6 |= FUNC_801A0020_FLAG_8;
            }
            if (arg3 >= arg0->vy) {
                arg1->unk7 = FUNC_801A0020_UNK7_1;
            } else {
                arg1->unk7 = FUNC_801A0020_UNK7_2;
            }
        }
        arg0++;
        arg1++;
    }
}

static void func_801A013C(func_801A013C_arg0 *arg0, func_801A013C_arg0 *arg1, func_801A013C_arg0 *arg2, s32 arg3) {
    s32 height = arg1->unk0.vy - arg0->unk0.vy;

    if (height == 0) {
        arg2->unk8 = arg0->unk8;
        *(u16 *)arg2->unk10 = *(u16 *)arg0->unk10;
        return;
    }
    arg2->unk0.vy = arg3;
    arg3 -= arg0->unk0.vy;
    arg3 = (arg3 << 16) / height;
    arg2->unk0.vx = arg0->unk0.vx + (((arg1->unk0.vx - arg0->unk0.vx) * arg3) >> 16);
    arg2->unk0.vz = arg0->unk0.vz + (((arg1->unk0.vz - arg0->unk0.vz) * arg3) >> 16);
    gte_func_801A459C(&arg2->unk0);
    gte_rtps();
    arg2->unk10[0] = arg0->unk10[0] + (((arg1->unk10[0] - arg0->unk10[0]) * arg3) >> 16);
    arg2->unk10[1] = arg0->unk10[1] + (((arg1->unk10[1] - arg0->unk10[1]) * arg3) >> 16);
    gte_stsxy(&arg2->unk8.unk0);
}

#ifdef NON_MATCHING
void *func_801A0274(func_801A0274_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitTexTri *entry;
    s32 *cursor;
    s32 *next;
    s32 *points;
    func_801A0020_arg1 *point0;
    func_801A0020_arg1 *point1;
    func_801A0020_arg1 *point2;
    func_801A013C_arg0 *above;
    func_801A013C_arg0 *below;
    POLY_FT4 *prim;
    s32 count;
    s32 sides;

    cursor = arg0->unk20;
    points = (s32 *)D_801E47E8->unk4CF0;
    next = cursor + 1;
    count = *cursor;
    arg0->unk20 = next;
    entry = (EffectEmitTexTri *)next;
    prim = arg3;
    // The match needs the loop to count down.
    for (; --count != -1; entry++) {
        point0 = (func_801A0020_arg1 *)&points[entry->idx0];
        point1 = (func_801A0020_arg1 *)&points[entry->idx1];
        point2 = (func_801A0020_arg1 *)&points[(u16)entry->idx2uv2];
        if ((point0->unk6 | point1->unk6 | point2->unk6) < FUNC_801A0020_FLAG_10 && !(point0->unk6 & point1->unk6 & point2->unk6)) {
            sides = point0->unk7 | point1->unk7 | point2->unk7;
            if (sides != FUNC_801A0020_UNK7_2) {
                gte_ldsxy3(point0, point1, point2); // the original loads the pointers instead of the coordinates
                gte_nclip();
                gte_stopz(&arg0->unk24);
                if (arg0->unk24 >= 0) {
                    gte_ldsz3(point0->unk4, point1->unk4, point2->unk4);
                    gte_avsz3();
                    if (sides == (FUNC_801A0020_UNK7_1 | FUNC_801A0020_UNK7_2)) {
                        above = &arg0->unk30[0];
                        below = &arg0->unk90[0];
                        if (point0->unk7 == FUNC_801A0020_UNK7_1) {
                            above->unk0 = *(SVECTOR *)&arg0->unk4[entry->idx0];
                            above->unk8 = *point0;
                            *(u16 *)above->unk10 = entry->uv0;
                            above++;
                        } else {
                            below->unk0 = *(SVECTOR *)&arg0->unk4[entry->idx0];
                            *(u16 *)below->unk10 = entry->uv0;
                            below++;
                        }
                        if (point1->unk7 == FUNC_801A0020_UNK7_1) {
                            above->unk0 = *(SVECTOR *)&arg0->unk4[entry->idx1];
                            above->unk8 = *point1;
                            *(u16 *)above->unk10 = entry->uv1;
                            above++;
                        } else {
                            below->unk0 = *(SVECTOR *)&arg0->unk4[entry->idx1];
                            *(u16 *)below->unk10 = entry->uv1;
                            below++;
                        }
                        if (point2->unk7 == FUNC_801A0020_UNK7_1) {
                            above->unk0 = *(SVECTOR *)&arg0->unk4[(u16)entry->idx2uv2];
                            above->unk8 = *point2;
                            *(u16 *)above->unk10 = entry->idx2uv2 >> 16;
                            above++;
                        } else {
                            below->unk0 = *(SVECTOR *)&arg0->unk4[(u16)entry->idx2uv2];
                            *(u16 *)below->unk10 = entry->idx2uv2 >> 16;
                            below++;
                        }
                        gte_stotz(&arg0->unk24);
                        if (above == &arg0->unk30[1]) {
                            func_801A013C(&arg0->unk30[0], &arg0->unk90[0], &arg0->unk30[1], arg0->unk2C);
                            func_801A013C(&arg0->unk30[0], &arg0->unk90[1], &arg0->unk30[2], arg0->unk2C);
                            setlen(prim, 7);
                            *(u32 *)&prim->r0 = entry->colour;
                            prim->clut = entry->uv0 >> 16;
                            prim->tpage = entry->uv1 >> 16;
                            *(u16 *)&prim->u0 = *(u16 *)arg0->unk30[0].unk10;
                            *(u16 *)&prim->u1 = *(u16 *)arg0->unk30[1].unk10;
                            *(u16 *)&prim->u2 = *(u16 *)arg0->unk30[2].unk10;
                            *(u32 *)&prim->x0 = *(u32 *)&arg0->unk30[0].unk8.unk0;
                            *(u32 *)&prim->x1 = *(u32 *)&arg0->unk30[1].unk8.unk0;
                            *(u32 *)&prim->x2 = *(u32 *)&arg0->unk30[2].unk8.unk0;
                        } else {
                            func_801A013C(&arg0->unk30[0], &arg0->unk90[0], &arg0->unk30[2], arg0->unk2C);
                            func_801A013C(&arg0->unk30[1], &arg0->unk90[0], &arg0->unk30[3], arg0->unk2C);
                            setlen(prim, 7);
                            *(u32 *)&prim->r0 = entry->colour;
                            prim->clut = entry->uv0 >> 16;
                            prim->tpage = entry->uv1 >> 16;
                            *(u16 *)&prim->u0 = *(u16 *)arg0->unk30[0].unk10;
                            *(u16 *)&prim->u1 = *(u16 *)arg0->unk30[1].unk10;
                            *(u16 *)&prim->u2 = *(u16 *)arg0->unk30[2].unk10;
                            *(u16 *)&prim->u3 = *(u16 *)arg0->unk30[3].unk10;
                            *(u32 *)&prim->x0 = *(u32 *)&arg0->unk30[0].unk8.unk0;
                            *(u32 *)&prim->x1 = *(u32 *)&arg0->unk30[1].unk8.unk0;
                            *(u32 *)&prim->x2 = *(u32 *)&arg0->unk30[2].unk8.unk0;
                            *(u32 *)&prim->x3 = *(u32 *)&arg0->unk30[3].unk8.unk0;
                            addPrim(&arg1[arg0->unk24 >> arg2], prim);
                            prim++;
                            continue;
                        }
                    } else {
                        setlen(prim, 7);
                        *(u32 *)&prim->r0 = entry->colour;
                        *(u32 *)&prim->u0 = entry->uv0;
                        *(u32 *)&prim->u1 = entry->uv1;
                        *(u32 *)&prim->u2 = entry->idx2uv2 >> 16;
                        *(u32 *)&prim->x0 = *(u32 *)&point0->unk0;
                        *(u32 *)&prim->x1 = *(u32 *)&point1->unk0;
                        *(u32 *)&prim->x2 = *(u32 *)&point2->unk0;
                        gte_stotz(&arg0->unk24);
                    }
                    addPrim(&arg1[arg0->unk24 >> arg2], prim);
                    prim = (POLY_FT4 *)((POLY_FT3 *)prim + 1);
                }
            }
        }
    }
    arg0->unk20 = (s32 *)entry;
    return prim;
}
#else
INCLUDE_ASM("asm/ovl/effect_117/nonmatchings/effect_117", func_801A0274);
#endif

static void func_801A08C8(func_801A013C_arg0 *arg0, func_801A013C_arg0 *arg1, func_801A013C_arg0 *arg2, s32 arg3) {
    s32 height = arg1->unk0.vy - arg0->unk0.vy;

    if (height == 0) {
        arg2->unk8 = arg0->unk8;
        *(u16 *)arg2->unk10 = *(u16 *)arg0->unk10;
        arg2->unk14 = arg0->unk14;
        return;
    }
    arg2->unk0.vy = arg3;
    arg3 -= arg0->unk0.vy;
    arg3 = (arg3 << 16) / height;
    arg2->unk0.vx = arg0->unk0.vx + (((arg1->unk0.vx - arg0->unk0.vx) * arg3) >> 16);
    arg2->unk0.vz = arg0->unk0.vz + (((arg1->unk0.vz - arg0->unk0.vz) * arg3) >> 16);
    gte_func_801A459C(&arg2->unk0);
    gte_rtps();
    arg2->unk10[0] = arg0->unk10[0] + (((arg1->unk10[0] - arg0->unk10[0]) * arg3) >> 16);
    arg2->unk10[1] = arg0->unk10[1] + (((arg1->unk10[1] - arg0->unk10[1]) * arg3) >> 16);
    arg2->unk14.r = arg0->unk14.r + (((arg1->unk14.r - arg0->unk14.r) * arg3) >> 16);
    arg2->unk14.g = arg0->unk14.g + (((arg1->unk14.g - arg0->unk14.g) * arg3) >> 16);
    arg2->unk14.b = arg0->unk14.b + (((arg1->unk14.b - arg0->unk14.b) * arg3) >> 16);
    gte_stsxy(&arg2->unk8.unk0);
}

#ifdef NON_MATCHING
void *func_801A0A88(func_801A0274_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudTexTri *entry;
    s32 *cursor;
    s32 *next;
    s32 *points;
    func_801A0020_arg1 *point0;
    func_801A0020_arg1 *point1;
    func_801A0020_arg1 *point2;
    func_801A013C_arg0 *above;
    func_801A013C_arg0 *below;
    POLY_GT4 *prim;
    s32 count;
    s32 sides;

    cursor = arg0->unk20;
    points = (s32 *)D_801E47E8->unk4CF0;
    next = cursor + 1;
    count = *cursor;
    arg0->unk20 = next;
    entry = (EffectEmitGouraudTexTri *)next;
    prim = arg3;
    // The match needs the loop to count down.
    for (; --count != -1; entry++) {
        point0 = (func_801A0020_arg1 *)&points[entry->idx0];
        point1 = (func_801A0020_arg1 *)&points[entry->idx1];
        point2 = (func_801A0020_arg1 *)&points[(u16)entry->idx2uv2];
        if ((point0->unk6 | point1->unk6 | point2->unk6) < FUNC_801A0020_FLAG_10 && !(point0->unk6 & point1->unk6 & point2->unk6)) {
            sides = point0->unk7 | point1->unk7 | point2->unk7;
            if (sides != FUNC_801A0020_UNK7_2) {
                gte_ldsxy3(point0, point1, point2); // the original loads the pointers instead of the coordinates
                gte_nclip();
                gte_stopz(&arg0->unk24);
                if (arg0->unk24 >= 0) {
                    gte_ldsz3(point0->unk4, point1->unk4, point2->unk4);
                    gte_avsz3();
                    if (sides == (FUNC_801A0020_UNK7_1 | FUNC_801A0020_UNK7_2)) {
                        above = &arg0->unk30[0];
                        below = &arg0->unk90[0];
                        if (point0->unk7 == FUNC_801A0020_UNK7_1) {
                            above->unk0 = *(SVECTOR *)&arg0->unk4[entry->idx0];
                            above->unk8 = *point0;
                            *(u16 *)above->unk10 = entry->uv0;
                            above->unk14 = *(CVECTOR *)&entry->colour0;
                            above++;
                        } else {
                            below->unk0 = *(SVECTOR *)&arg0->unk4[entry->idx0];
                            *(u16 *)below->unk10 = entry->uv0;
                            below->unk14 = *(CVECTOR *)&entry->colour0;
                            below++;
                        }
                        if (point1->unk7 == FUNC_801A0020_UNK7_1) {
                            above->unk0 = *(SVECTOR *)&arg0->unk4[entry->idx1];
                            above->unk8 = *point1;
                            *(u16 *)above->unk10 = entry->uv1;
                            above->unk14 = *(CVECTOR *)&entry->colour1;
                            above++;
                        } else {
                            below->unk0 = *(SVECTOR *)&arg0->unk4[entry->idx1];
                            *(u16 *)below->unk10 = entry->uv1;
                            below->unk14 = *(CVECTOR *)&entry->colour1;
                            below++;
                        }
                        if (point2->unk7 == FUNC_801A0020_UNK7_1) {
                            above->unk0 = *(SVECTOR *)&arg0->unk4[(u16)entry->idx2uv2];
                            above->unk8 = *point2;
                            *(u16 *)above->unk10 = entry->idx2uv2 >> 16;
                            above->unk14 = *(CVECTOR *)&entry->colour2;
                            above++;
                        } else {
                            below->unk0 = *(SVECTOR *)&arg0->unk4[(u16)entry->idx2uv2];
                            *(u16 *)below->unk10 = entry->idx2uv2 >> 16;
                            below->unk14 = *(CVECTOR *)&entry->colour2;
                            below++;
                        }
                        gte_stotz(&arg0->unk24);
                        if (above == &arg0->unk30[1]) {
                            func_801A08C8(&arg0->unk30[0], &arg0->unk90[0], &arg0->unk30[1], arg0->unk2C);
                            func_801A08C8(&arg0->unk30[0], &arg0->unk90[1], &arg0->unk30[2], arg0->unk2C);
                            *(u32 *)&prim->r0 = *(u32 *)&arg0->unk30[0].unk14;
                            *(u32 *)&prim->r1 = *(u32 *)&arg0->unk30[1].unk14;
                            *(u32 *)&prim->r2 = *(u32 *)&arg0->unk30[2].unk14;
                            prim->clut = entry->uv0 >> 16;
                            prim->tpage = entry->uv1 >> 16;
                            *(u16 *)&prim->u0 = *(u16 *)arg0->unk30[0].unk10;
                            *(u16 *)&prim->u1 = *(u16 *)arg0->unk30[1].unk10;
                            *(u16 *)&prim->u2 = *(u16 *)arg0->unk30[2].unk10;
                            *(u32 *)&prim->x0 = *(u32 *)&arg0->unk30[0].unk8.unk0;
                            *(u32 *)&prim->x1 = *(u32 *)&arg0->unk30[1].unk8.unk0;
                            *(u32 *)&prim->x2 = *(u32 *)&arg0->unk30[2].unk8.unk0;
                            setlen(prim, 9);
                            setcode(prim, 0x34);
                        } else {
                            func_801A08C8(&arg0->unk30[0], &arg0->unk90[0], &arg0->unk30[2], arg0->unk2C);
                            func_801A08C8(&arg0->unk30[1], &arg0->unk90[0], &arg0->unk30[3], arg0->unk2C);
                            *(u32 *)&prim->r0 = *(u32 *)&arg0->unk30[0].unk14;
                            *(u32 *)&prim->r1 = *(u32 *)&arg0->unk30[1].unk14;
                            *(u32 *)&prim->r2 = *(u32 *)&arg0->unk30[2].unk14;
                            *(u32 *)&prim->r3 = *(u32 *)&arg0->unk30[3].unk14;
                            prim->clut = entry->uv0 >> 16;
                            prim->tpage = entry->uv1 >> 16;
                            *(u16 *)&prim->u0 = *(u16 *)arg0->unk30[0].unk10;
                            *(u16 *)&prim->u1 = *(u16 *)arg0->unk30[1].unk10;
                            *(u16 *)&prim->u2 = *(u16 *)arg0->unk30[2].unk10;
                            *(u16 *)&prim->u3 = *(u16 *)arg0->unk30[3].unk10;
                            *(u32 *)&prim->x0 = *(u32 *)&arg0->unk30[0].unk8.unk0;
                            *(u32 *)&prim->x1 = *(u32 *)&arg0->unk30[1].unk8.unk0;
                            *(u32 *)&prim->x2 = *(u32 *)&arg0->unk30[2].unk8.unk0;
                            *(u32 *)&prim->x3 = *(u32 *)&arg0->unk30[3].unk8.unk0;
                            setlen(prim, 12);
                            setcode(prim, 0x3C);
                            addPrim(&arg1[arg0->unk24 >> arg2], prim);
                            prim++;
                            continue;
                        }
                    } else {
                        setlen(prim, 9);
                        *(u32 *)&prim->r0 = entry->colour0;
                        *(u32 *)&prim->u0 = entry->uv0;
                        *(u32 *)&prim->u1 = entry->uv1;
                        *(u32 *)&prim->u2 = entry->idx2uv2 >> 16;
                        *(u32 *)&prim->x0 = *(u32 *)&point0->unk0;
                        *(u32 *)&prim->x1 = *(u32 *)&point1->unk0;
                        *(u32 *)&prim->x2 = *(u32 *)&point2->unk0;
                        *(u32 *)&prim->r1 = entry->colour1;
                        *(u32 *)&prim->r2 = entry->colour2;
                        gte_stotz(&arg0->unk24);
                    }
                    addPrim(&arg1[arg0->unk24 >> arg2], prim);
                    prim = (POLY_GT4 *)((POLY_GT3 *)prim + 1);
                }
            }
        }
    }
    arg0->unk20 = (s32 *)entry;
    return prim;
}
#else
INCLUDE_ASM("asm/ovl/effect_117/nonmatchings/effect_117", func_801A0A88);
#endif

void *func_801A11B4(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_801A11B4_block *block = (func_801A11B4_block *)((u8 *)arg0->dispatch + *arg0->dispatch);

    arg0->unk20 = block->unk8;
    arg3 = func_801A0274((func_801A0274_arg0 *)arg0, arg1, arg2, arg3);
    arg0->unk20 += 3;
    return func_801A0A88((func_801A0274_arg0 *)arg0, arg1, arg2, arg3);
}

static void *func_801A1230(func_801A17C4_arg1 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectMeshTri *tri = arg0->unk0;
    EffectMeshQuad *quad;
    POLY_FT3 *ft3 = arg3;
    POLY_FT4 *ft4;
    func_801A0020_arg1 *verts = arg0->unk4;
    s32 i;
    s32 z0;
    s32 z1;
    s32 z2;
    s32 z3;

    for (i = 0; i < arg0->unk8; i++, tri++) {
        arg0->unk24[0] = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk24[1] = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk24[2] = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
        if ((arg0->unk24[0].unk6 | arg0->unk24[1].unk6 | arg0->unk24[2].unk6) < FUNC_801A0020_FLAG_10 && !(arg0->unk24[0].unk6 & arg0->unk24[1].unk6 & arg0->unk24[2].unk6)) {
            gte_ldsxy3(*(s32 *)&arg0->unk24[0].unk0, *(s32 *)&arg0->unk24[1].unk0, *(s32 *)&arg0->unk24[2].unk0);
            gte_nclip();
            gte_stopz(&arg0->unk44);
            if (arg0->unk44 >= 0) {
                z0 = arg0->unk24[0].unk4;
                z1 = arg0->unk24[1].unk4;
                z2 = arg0->unk24[2].unk4;
                gte_ldsz3(z0, z1, z2);
                gte_avsz3();
                ft3->tag = EFFECT_PRIM_TAG(POLY_FT3);
                *(u32 *)&ft3->r0 = *(u32 *)&arg0->unk1C | EFFECT_PRIM_CODE(0x24);
                *(u32 *)&ft3->x0 = *(u32 *)&arg0->unk24[0].unk0;
                *(u32 *)&ft3->x1 = *(u32 *)&arg0->unk24[1].unk0;
                *(u32 *)&ft3->x2 = *(u32 *)&arg0->unk24[2].unk0;
                *(u32 *)&ft3->u0 = tri->uv0;
                *(u32 *)&ft3->u1 = *(u32 *)&tri->uv1;
                *(u16 *)&ft3->u2 = tri->uv2;
                if (D_801E47E8->unk5CF0[arg0->unk5A] <= arg0->unk58) {
                    ft3->clut = arg0->unk66;
                    ft3->tpage = arg0->unk64;
                } else {
                    ft3->tpage &= ~EFFECT_MESH_TPAGE_ABE;
                }
                gte_stotz(&arg0->unk4C);
                addPrim(&arg1[arg0->unk4C >> arg2], ft3);
                ft3++;
            }
        }
        arg0->unk5A++;
    }
    quad = (EffectMeshQuad *)tri;
    ft4 = (POLY_FT4 *)ft3;
    for (i = 0; i < arg0->unkA; i++, quad++) {
        arg0->unk24[0] = verts[quad->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk24[1] = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk24[2] = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
        arg0->unk24[3] = verts[quad->idx3 & EFFECT_MESH_INDEX_MASK];
        if ((arg0->unk24[0].unk6 | arg0->unk24[1].unk6 | arg0->unk24[2].unk6 | arg0->unk24[3].unk6) < FUNC_801A0020_FLAG_10 && !(arg0->unk24[0].unk6 & arg0->unk24[1].unk6 & arg0->unk24[2].unk6 & arg0->unk24[3].unk6)) {
            gte_ldsxy3(*(s32 *)&arg0->unk24[0].unk0, *(s32 *)&arg0->unk24[1].unk0, *(s32 *)&arg0->unk24[2].unk0);
            gte_nclip();
            gte_stopz(&arg0->unk44);
            if (arg0->unk44 >= 0) {
                z0 = arg0->unk24[0].unk4;
                z1 = arg0->unk24[1].unk4;
                z2 = arg0->unk24[2].unk4;
                z3 = arg0->unk24[3].unk4;
                gte_ldsz4(z0, z1, z2, z3);
                gte_avsz4();
                ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
                *(u32 *)&ft4->r0 = *(u32 *)&arg0->unk1C | EFFECT_PRIM_CODE(0x2C);
                *(u32 *)&ft4->x0 = *(u32 *)&arg0->unk24[0].unk0;
                *(u32 *)&ft4->x1 = *(u32 *)&arg0->unk24[1].unk0;
                *(u32 *)&ft4->x2 = *(u32 *)&arg0->unk24[2].unk0;
                *(u32 *)&ft4->x3 = *(u32 *)&arg0->unk24[3].unk0;
                *(u32 *)&ft4->u0 = quad->uv0;
                *(u32 *)&ft4->u1 = *(u32 *)&quad->uv1;
                *(u16 *)&ft4->u2 = quad->uv2;
                *(u16 *)&ft4->u3 = quad->uv3;
                if (D_801E47E8->unk5CF0[arg0->unk5A] <= arg0->unk58) {
                    ft4->clut = arg0->unk66;
                    ft4->tpage = arg0->unk64;
                } else {
                    ft4->tpage &= ~EFFECT_MESH_TPAGE_ABE;
                }
                gte_stotz(&arg0->unk4C);
                addPrim(&arg1[arg0->unk4C >> arg2], ft4);
                ft4++;
            }
        }
        arg0->unk5A++;
    }
    return ft4;
}

void *func_801A17C4(EffectMesh *arg0, func_801A17C4_arg1 *arg1, u32 *arg2, s32 arg3, void *arg4) {
    s16 *stream;
    func_801A0020_arg1 *verts;
    u32 *parts = arg0->parts;
    EffectJoint *joints = arg0->skeleton->joints;
    s32 count = *parts++;
    s32 groups;
    s32 mask;
    s32 i;
    s32 j;
    MATRIX *joint;

    for (i = 0; i < count; i++) {
        stream = (s16 *)((u8 *)arg0->parts + *parts);
        parts++;
        mask = 1 << i;
        if (arg1->unk20 & mask) {
            verts = arg1->unk4;
            groups = *stream++;
            for (j = 0; j < groups; j++) {
                joint = &joints[*stream++].mtx;
                gte_SetRotMatrix(joint);
                gte_SetTransMatrix(joint);
                func_801A19C8(&stream, &verts, arg1);
            }
            // The faces start at the next word.
            stream = (s16 *)(((u32)stream + 3) & ~3);
            arg1->unk8 = *stream++;
            arg1->unkA = *stream++;
            arg1->unkC = *stream++;
            arg1->unkE = *stream++;
            arg1->unk10 = *stream++;
            arg1->unk12 = *stream++;
            arg1->unk0 = stream;
            arg4 = func_801A1230(arg1, arg2, arg3, arg4);
        }
    }
    return arg4;
}

static void func_801A19C8(s16 **arg0, func_801A0020_arg1 **arg1, func_801A17C4_arg1 *arg2) {
    func_801A0020_arg1 *out = *arg1;
    s16 *stream = *arg0;
    s32 count;

    count = *stream++;
    // The match needs the loop to count down.
    while (--count != -1) {
        gte_func_801A459C(stream);
        gte_rtps();
        stream += 3;
        gte_stsxy(&arg2->unk24[0].unk0);
        gte_stszotz(&arg2->unk24[0].unk4);
        if (arg2->unk24[0].unk4 == 0) {
            // unk6 and unk7 are stored as one halfword.
            *(s16 *)&out->unk6 = FUNC_801A0020_FLAG_10;
        } else {
            if (arg2->unk24[0].unk0.vx < arg2->unk14) {
                *(u16 *)&arg2->unk24[0].unk6 |= FUNC_801A0020_FLAG_1;
            } else if (arg2->unk24[0].unk0.vx >= arg2->unk18) {
                *(u16 *)&arg2->unk24[0].unk6 |= FUNC_801A0020_FLAG_2;
            }
            if (arg2->unk24[0].unk0.vy < arg2->unk16) {
                *(u16 *)&arg2->unk24[0].unk6 |= FUNC_801A0020_FLAG_4;
            } else if (arg2->unk24[0].unk0.vy >= arg2->unk1A) {
                *(u16 *)&arg2->unk24[0].unk6 |= FUNC_801A0020_FLAG_8;
            }
            *out = arg2->unk24[0];
        }
        out++;
    }
    *arg0 = stream;
    *arg1 = out;
}

void func_801A1B20(BattleEffectSlot *arg0, s32 arg1, SVECTOR *arg2, s32 arg3, s32 arg4) {
    struct EffectAttachment *attach;
    struct EffectAttachment *second;
    func_801A1B20_work *work;

    work = func_800B3698(sizeof(func_801A1B20_work));
    work->unk20.unk5C = *arg2;
    attach = &arg0->unk060;
    work->unk20.unk64 = arg3;
    work->unk20.unk58 = arg1;
    work->unk20.unk5A = 0;
    work->unk20.unk66 = arg4;
    CompMatrix(&D_800F02C8, &arg0->mtx, &work->unk0);
    D_800FA5F0 = func_800BC060(arg0, D_800FA5E8->unk4040, 0x10, D_800FA5F0);
    func_800BD1B4(attach, &work->unk0);
    work->unk20.unk14 = 0;
    work->unk20.unk16 = 0;
    work->unk20.unk18 = 320;
    work->unk20.unk1A = 216;
    work->unk20.unk4 = (func_801A0020_arg1 *)D_800F085C;
    *(u32 *)&work->unk20.unk1C = arg0->unk028.word;
    work->unk20.unk20 = arg0->unk07C;
    D_800FA5F0 = (s32)func_801A17C4(attach->mesh, &work->unk20, D_800FA5E8->ot, 0, (void *)D_800FA5F0);
    func_800BC420(attach);
    second = arg0->unk078;
    if (second != NULL) {
        work->unk20.unk20 = -1;
        func_800BD1B4(second, &work->unk0);
        D_800FA5F0 = (s32)func_801A17C4(second->mesh, &work->unk20, D_800FA5E8->ot, 0, (void *)D_800FA5F0);
        func_800BC420(second);
    }
    func_800B36B8(sizeof(func_801A1B20_work));
}
