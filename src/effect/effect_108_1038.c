/**
 * @file effect_108_1038.c
 * @brief Berserk
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/effect_108_024C.h"
#include "effect/effect_108_1038.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ CVECTOR unk8;
    /** 0x0C */ CVECTOR unkC;
    /** 0x10 */ CVECTOR unk10;
    /** 0x14 */ CVECTOR unk14;
    /** 0x18 */ CVECTOR unk18;
    /** 0x1C */ CVECTOR unk1C;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ s16 unk26;
    /** 0x28 */ s16 unk28;
    /** 0x2A */ s16 unk2A;
    /** 0x2C */ s16 unk2C;
    /** 0x2E */ u8 pad2E[0x2];
} func_801A1534_arg1; /* 0x30 */

#define FUNC_801A2468_ARG0_UNK28_COUNT 32

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ s16 unkE;
    /** 0x010 */ u8 pad10[0x4];
    /** 0x014 */ BattleEffectSlot *unk14;
    /** 0x018 */ SVECTOR unk18;
    /** 0x020 */ SVECTOR unk20;
    /** 0x028 */ func_801A1534_arg1 unk28[FUNC_801A2468_ARG0_UNK28_COUNT];
    /** 0x628 */ s32 unk628[(0x8C4 - 0x628) / 4];
} func_801A2468_arg0; /* 0x8C4 */

#define FUNC_801A2130_ARG0_UNK20_COUNT 32

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x2];
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ u8 pad14[0x2];
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ func_801A2468_arg0 *unk1C;
    /** 0x20 */ func_801A1A7C_arg2 unk20[FUNC_801A2130_ARG0_UNK20_COUNT];
} func_801A2130_arg0; /* 0x420 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s8 unkC;
    /** 0x0D */ s8 unkD;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ BattleSpriteAnim *unk18;
} func_801A2358_arg0; /* 0x1C */

#define D_801DDBC4_UNK0_COUNT 3

#define D_801DDBC4_UNK1A4C_COUNT 12

#define D_801DDBC4_UNK4BCC_COUNT 64

typedef struct {
    /** 0x0000 */ func_801A2468_arg0 unk0[D_801DDBC4_UNK0_COUNT];
    /** 0x1A4C */ func_801A2130_arg0 unk1A4C[D_801DDBC4_UNK1A4C_COUNT];
    /** 0x4BCC */ func_801A2358_arg0 unk4BCC[D_801DDBC4_UNK4BCC_COUNT];
    /** 0x52CC */ SVECTOR unk52CC[80];
    /** 0x554C */ u8 unk554C[2][0x18000];
} D_801DDBC4_Struct;

extern D_801DDBC4_Struct *D_801DDBC4;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A2A28_arg0;

extern func_801A2A28_arg0 D_801DDBB0;

extern EffectAnimSet *D_801DDBA4;

extern D_801DDBC4_Struct D_801A8610;

extern func_800B2A84_List D_801A85D0;

extern func_800B2A84_List D_801A85E0;

extern func_800B2A84_List D_801A85F0;

extern func_800B2A84_List D_801A8600;

extern u8 D_801A7B1C[];

extern u8 D_801A8454[];

extern BattleSpriteAnim D_801A2D90;

extern BattleSpriteAnim D_801A2F24;

extern BattleSpriteAnim D_801A2FE0;

extern s32 D_801A3158[];

extern EffectPoseModel D_801A3D08;

extern RECT D_801DDB5C[2];

extern CVECTOR D_801DDB6C;

extern CVECTOR D_801DDB70;

extern CVECTOR D_801DDB74;

extern CVECTOR D_801DDB78;

extern CVECTOR D_801DDB7C;

extern CVECTOR D_801DDB80;

extern u32 D_801DDB84[];

s32 func_801A2130(func_801A2130_arg0 *arg0);
static s32 func_801A2358(func_801A2358_arg0 *arg0);
s32 func_801A2468(func_801A2468_arg0 *arg0);
static s32 func_801A2A28(func_801A2A28_arg0 *arg0);

void *func_801A1168(SVECTOR *arg0, s32 arg1, s32 arg2, s32 arg3, CVECTOR *arg4, CVECTOR *arg5, CVECTOR *arg6, u32 *arg7, s32 arg8, void *arg9);

void *func_801A1BA4(s32 *arg0, func_801A1A7C_arg2 *arg1, s32 arg2, s32 arg3, u32 *arg4, s32 arg5, void *arg6);

void func_801A1038(s32 *arg0, s32 *arg1, s32 arg2) {
    s32 i = arg2 - 1;

    if (arg2 != 0) {
        do {
            *arg0++ = *arg1++;
            i--;
        } while (i != -1);
    }
}

static void func_801A1064(s16 arg0, MATRIX *arg1) {
    s16 sin;
    s16 cos;

    sin = rsin(arg0);
    cos = rcos(arg0);
    arg1->m[0][0] = cos;
    arg1->m[0][1] = -sin;
    arg1->m[0][2] = 0;
    arg1->m[1][0] = sin;
    arg1->m[1][1] = cos;
    arg1->m[1][2] = 0;
    arg1->m[2][0] = 0;
    arg1->m[2][1] = 0;
    arg1->m[2][2] = ONE;
}

static void func_801A10D8(SVECTOR *arg0, SVECTOR *arg1) {
    s32 scale = rsin(arg0->vy);

    arg1->vz = -rcos(arg0->vy);
    arg1->vy = (rsin(arg0->vz) * scale) >> 12;
    arg1->vx = (-rcos(arg0->vz) * scale) >> 12;
}

#ifdef NON_MATCHING
void *func_801A1168(SVECTOR *arg0, s32 arg1, s32 arg2, s32 arg3, CVECTOR *arg4, CVECTOR *arg5, CVECTOR *arg6, u32 *arg7, s32 arg8, void *arg9) {
    SVECTOR ends[3];
    SVECTOR dir;
    s32 z0;
    s32 z1;
    POLY_G3 *tri = arg9;
    POLY_G4 *quad;
    s32 dx;
    s32 dy;
    s32 length;

    func_801A10D8(arg0, &dir);
    ends[0].vx = (dir.vx * arg2) >> 12;
    ends[0].vy = (dir.vy * arg2) >> 12;
    ends[0].vz = (dir.vz * arg2) >> 12;
    gte_ldv0(&ends[0]);
    gte_rtps();
    gte_stsxy(&tri->x0);
    gte_stszotz(&z0);
    if (z0 <= 0) {
        return arg9;
    }
    ends[1].vx = (dir.vx * arg3) >> 12;
    ends[1].vy = (dir.vy * arg3) >> 12;
    ends[1].vz = (dir.vz * arg3) >> 12;
    gte_ldv0(&ends[1]);
    gte_rtps();
    gte_stsxy(&tri->x1);
    gte_stszotz(&z1);
    if (z1 <= 0) {
        return arg9;
    }
    dx = tri->y0 - tri->y1;
    dy = tri->x1 - tri->x0;
    length = SquareRoot0(dx * dx + dy * dy);
    if (length == 0) {
        return arg9;
    }
    dx = (dx << 12) / length;
    dy = (dy << 12) / length;
    dx = dx * arg1 / z1 >> 4;
    dy = dy * arg1 / z1 >> 4;
    arg9 = tri + 1;
    quad = arg9;
    quad->x2 = tri->x1 + dx;
    quad->x3 = tri->x1 - dx;
    quad->y2 = tri->y1 + dy;
    quad->y3 = tri->y1 - dy;
    tri->x1 = quad->x0 = (quad->x2 + tri->x0) >> 1;
    tri->x2 = quad->x1 = (quad->x3 + tri->x0) >> 1;
    tri->y1 = quad->y0 = (quad->y2 + tri->y0) >> 1;
    tri->y2 = quad->y1 = (quad->y3 + tri->y0) >> 1;
    *(s32 *)&tri->r0 = *(s32 *)arg4;
    *(s32 *)&tri->r1 = *(s32 *)&tri->r2 = *(s32 *)&quad->r0 = *(s32 *)&quad->r1 = *(s32 *)arg5;
    *(s32 *)&quad->r2 = *(s32 *)&quad->r3 = *(s32 *)arg6;
    setlen(tri, 6);
    setcode(tri, 0x32);
    setlen(quad, 8);
    setcode(quad, 0x3A);
    arg7 += ((z0 + z1) / 2) >> arg8;
    addPrim(arg7, tri);
    addPrim(arg7, quad);
    return quad + 1;
}
#else
INCLUDE_ASM("asm/ovl/effect_108/nonmatchings/effect_108_1038", func_801A1168);
#endif

static void *func_801A1534(s32 arg0, func_801A1534_arg1 *arg1, SVECTOR *arg2, s32 *arg3, u32 *arg4, s32 arg5, void *arg6) {
    MATRIX m;
    s32 value;
    s32 count = 0;
    s32 i = arg0;

    while (--i != -1) {
        if (arg1->unk0.pad != 0) {
            count++;
            if (count == 1) {
                func_801A1038((s32 *)&m, (s32 *)&D_800F02C8, 5);
                gte_SetRotMatrix(&m);
                gte_ldv0(arg2);
                gte_mvmva(1, 0, 0, 3, 0);
                gte_stlvnl(m.t);
                m.t[0] += D_800F02C8.t[0];
                m.t[1] += D_800F02C8.t[1];
                m.t[2] += D_800F02C8.t[2];
                SetRotMatrix(&m);
                SetTransMatrix(&m);
            }
            arg6 = func_801A1168(&arg1->unk0, arg1->unk28 >> 3, 0, arg1->unk22 >> 3, &arg1->unk8, &arg1->unk10, &arg1->unk18, arg4, arg5, arg6);
            arg1->unk0.vz += arg1->unk20;
            value = arg1->unk8.r - arg1->unkC.r;
            if (value < 0) {
                arg1->unk8.r = 0;
            } else {
                arg1->unk8.r = value;
            }
            value = arg1->unk8.g - arg1->unkC.g;
            if (value < 0) {
                arg1->unk8.g = 0;
            } else {
                arg1->unk8.g = value;
            }
            value = arg1->unk8.b - arg1->unkC.b;
            if (value < 0) {
                arg1->unk8.b = 0;
            } else {
                arg1->unk8.b = value;
            }
            value = arg1->unk10.r - arg1->unk14.r;
            if (value < 0) {
                arg1->unk10.r = 0;
            } else {
                arg1->unk10.r = value;
            }
            value = arg1->unk10.g - arg1->unk14.g;
            if (value < 0) {
                arg1->unk10.g = 0;
            } else {
                arg1->unk10.g = value;
            }
            value = arg1->unk10.b - arg1->unk14.b;
            if (value < 0) {
                arg1->unk10.b = 0;
            } else {
                arg1->unk10.b = value;
            }
            value = arg1->unk18.r - arg1->unk1C.r;
            if (value < 0) {
                arg1->unk18.r = 0;
            } else {
                arg1->unk18.r = value;
            }
            value = arg1->unk18.g - arg1->unk1C.g;
            if (value < 0) {
                arg1->unk18.g = 0;
            } else {
                arg1->unk18.g = value;
            }
            value = arg1->unk18.b - arg1->unk1C.b;
            if (value < 0) {
                arg1->unk18.b = 0;
            } else {
                arg1->unk18.b = value;
            }
            if (arg1->unk8.r == 0 && arg1->unk8.g == 0 && arg1->unk8.b == 0 && arg1->unk10.r == 0 && arg1->unk10.g == 0 && arg1->unk10.b == 0 && arg1->unk18.r == 0 && arg1->unk18.g == 0 && arg1->unk18.b == 0) {
                arg1->unk0.pad = 0;
            } else {
                arg1->unk24 += arg1->unk26;
                arg1->unk22 += arg1->unk24;
                if (arg1->unk22 <= 0) {
                    arg1->unk0.pad = 0;
                } else {
                    arg1->unk2A += arg1->unk2C;
                    arg1->unk28 += arg1->unk2A;
                    if (arg1->unk28 <= 0) {
                        arg1->unk0.pad = 0;
                    }
                }
            }
        }
        arg1++;
    }
    *arg3 = count;
    return arg6;
}

static void func_801A18E8(s32 arg0, func_801A1534_arg1 *arg1, s32 arg2, CVECTOR *arg3, CVECTOR *arg4, CVECTOR *arg5, CVECTOR *arg6, CVECTOR *arg7, CVECTOR *arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15) {
    func_801A1534_arg1 *entry;
    s32 left;
    s32 i;

    for (i = 0; i < arg2; i++) {
        entry = arg1;
        left = arg0;
        while (--left != -1) {
            if (entry->unk0.pad == 0) {
                goto found; // a break needs a test after the loop, which the original does not have
            }
            entry++;
        }
        return;
found:
        entry->unk0.pad = 1;
        entry->unk0.vy = rand();
        entry->unk0.vz = (rand() & 0x7FF) - 0x400;
        if (rand() & 1) {
            entry->unk20 = arg9;
        } else {
            entry->unk20 = -arg9;
        }
        entry->unk8 = *arg3;
        entry->unkC = *arg4;
        entry->unk10 = *arg5;
        entry->unk14 = *arg6;
        entry->unk22 = arg10;
        entry->unk24 = arg11;
        entry->unk26 = arg12;
        entry->unk28 = arg13;
        entry->unk2A = arg14;
        entry->unk2C = arg15;
    }
}

s32 func_801A1A7C(s32 arg0, s32 arg1, func_801A1A7C_arg2 *arg2, s16 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9) {
    s32 *src;
    s32 *dst;
    s32 i;

    if (arg1 < arg0) {
        // The entries move up by one slot and the ranges overlap, so the copy has to run from
        // the end. It goes word by word because assigning whole entries doesn't match.
        dst = (s32 *)&arg2[arg1 + 1];
        src = (s32 *)&arg2[arg1];
        i = arg1 * (sizeof(arg2[0]) / sizeof(s32));
        while (--i != -1) {
            *--dst = *--src;
        }
        arg1++;
    }
    arg2->unk0 = arg3;
    arg2->unk2 = arg4;
    arg2->unk4 = arg5;
    arg2->unk6 = arg6;
    arg2->unk18 = arg7;
    arg2->unk1A = arg8;
    arg2->unk1C = arg9;
    return arg1;
}

static void func_801A1B20(SVECTOR *arg0, s32 arg1, s32 arg2, s32 arg3) {
    arg0->vx = (rcos(arg1) * arg3) >> 14;
    arg0->vy = (rsin(arg1) * arg3) >> 14;
    arg0->vz = (arg2 >> 2) - arg2;
}

#ifdef NON_MATCHING
void *func_801A1BA4(s32 *arg0, func_801A1A7C_arg2 *arg1, s32 arg2, s32 arg3, u32 *arg4, s32 arg5, void *arg6) {
    SVECTOR unused; // never used, but the stack frame only matches the original with it
    SVECTOR v0;
    SVECTOR v1;
    s32 side0;
    s32 side1;
    func_801A1A7C_arg2 *entry;
    func_801A1A7C_arg2 *edge;
    func_801A1A7C_arg2 *next;
    POLY_GT4 *poly;
    DR_TWIN *window;
    u32 *ot;
    s32 u0;
    s32 u1;
    s32 count;
    s32 i;

    count = *arg0;
    entry = arg1;
    i = count;
    while (--i != -1) {
        if (entry->unk18 >= 16) {
            entry->unk1A += arg2;
            entry->unk18 += entry->unk1A >> 3;
            if (entry->unk18 < 16) {
                entry->unk18 = 16;
            } else if (entry->unk18 > 255) {
                entry->unk18 = 255;
            }
        }
        entry++;
    }
    if (count < 2) {
        goto done;
    }
    if (arg1[count - 1].unk18 <= 16 && (arg1 + (count - 2))->unk18 <= 16) {
        count--;
        if (count < 2) {
            goto done;
        }
    }
    edge = arg1;
    i = count;
    while (--i != -1) {
        func_801A1B20(&v0, edge->unk0 - 0x80, edge->unk2, edge->unk4);
        gte_ldv0(&v0);
        gte_rtps();
        gte_stsxy(&edge->unk8);
        gte_stszotz(&edge->unkC);
        func_801A1B20(&v1, edge->unk0 + 0x80, edge->unk2, edge->unk4);
        gte_ldv0(&v1);
        gte_rtps();
        gte_stsxy(&edge->unk10);
        gte_stszotz(&edge->unk14);
        edge->unk0 += rsin(edge->unk6) >> 6;
        edge->unk6 += 0x200;
        edge++;
    }
    next = arg1;
    arg5 += 2;
    i = count - 1;
    while (--i != -1) {
        if (next[0].unkC > 0 && next[0].unk14 > 0 && next[1].unkC > 0 && next[1].unk14 > 0) {
            poly = arg6;
            arg6 = poly + 1;
            u0 = next[0].unk1C + arg3;
            u1 = next[0].unk1C + (arg3 + 15);
            if ((u0 | u1) >= 256) {
                u0 -= 128;
                u1 -= 128;
            }
            *(s32 *)&poly->u0 = u0 | 0x3D94C000;
            *(s32 *)&poly->u1 = u0 | 0xB9FF00;
            *(s32 *)&poly->x0 = next[0].unk8;
            *(s32 *)&poly->x1 = next[0].unk10;
            gte_ldsxy3(next[0].unk8, next[0].unk10, next[1].unk8);
            gte_nclip();
            gte_stopz(&side0);
            gte_ldsxy3(next[0].unk10, next[1].unk10, next[1].unk8);
            gte_nclip();
            gte_stopz(&side1);
            side0 = side0 > 0;
            side1 = side1 > 0;
            if (side0 == side1) {
                *(s32 *)&poly->x2 = next[1].unk8;
                *(s32 *)&poly->x3 = next[1].unk10;
                *(s32 *)&poly->u2 = u1 | 0xC000;
                *(s32 *)&poly->u3 = u1 | 0xFF00;
            } else {
                *(s32 *)&poly->x2 = next[1].unk10;
                *(s32 *)&poly->x3 = next[1].unk8;
                *(s32 *)&poly->u2 = u1 | 0xFF00;
                *(s32 *)&poly->u3 = u1 | 0xC000;
            }
            *(s32 *)&poly->r0 = *(s32 *)&poly->r1 = (next[0].unk18 << 16) | (next[0].unk18 << 8) | next[0].unk18;
            *(s32 *)&poly->r2 = *(s32 *)&poly->r3 = (next[1].unk18 << 16) | (next[1].unk18 << 8) | next[1].unk18;
            setlen(poly, 12);
            setcode(poly, 0x3E);
            ot = &arg4[(next[0].unkC + next[0].unk14 + next[1].unkC + next[1].unk14) >> arg5];
            window = arg6;
            arg6 = window + 1;
            setTexWindow(window, &D_801DDB5C[0]);
            addPrim(ot, window);
            addPrim(ot, poly);
            window = arg6;
            arg6 = window + 1;
            setTexWindow(window, &D_801DDB5C[1]);
            addPrim(ot, window);
        }
        next++;
    }
done:
    *arg0 = count;
    return arg6;
}
#else
INCLUDE_ASM("asm/ovl/effect_108/nonmatchings/effect_108_1038", func_801A1BA4);
#endif

#ifdef NON_MATCHING
s32 func_801A2130(func_801A2130_arg0 *arg0) {
    SVECTOR unused; // never used, but the stack frame only matches the original with it
    VECTOR pos;
    MATRIX m;
    MATRIX roll;
    s32 step;
    s32 radius;
    s32 y;
    s32 result;
    s32 i;

    SetRotMatrix(&D_800F02C8);
    SetTransMatrix(&D_800F02C8);
    gte_ldv0(&arg0->unk1C->unk20);
    gte_rt();
    gte_stlvnl(m.t);
    for (i = 0; i < 4; i++) {
        step = arg0->unkC;
        if (step < 7) {
            step *= 4;
            step += i;
            radius = ONE - (step << 12) / 24;
            y = (radius * m.t[2]) >> 12;
            step = (~step & 7) * 16;
            arg0->unk18 = func_801A1A7C(FUNC_801A2130_ARG0_UNK20_COUNT, arg0->unk18, arg0->unk20, arg0->unk10, y, radius + ((rsin(radius >> 1) * arg0->unk16) >> 12), radius, 16, 256, step);
            arg0->unk10 += 0x20;
        }
    }
    pos.vx = -m.t[0];
    pos.vy = -m.t[1];
    pos.vz = m.t[2];
    func_800B51F8(&pos, &m);
    func_801A1064(0, &roll);
    MulMatrix(&m, &roll);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    D_801DDBA0 = func_801A1BA4(&arg0->unk18, arg0->unk20, -40, arg0->unkC * 32, D_800FA5E8->ot, 2, D_801DDBA0);
    arg0->unkC++;
    result = 0;
    if (arg0->unkC >= 9) {
        result = arg0->unk18 < 2 ? 2 : 0;
    }
    return result;
}
#else
INCLUDE_ASM("asm/ovl/effect_108/nonmatchings/effect_108_1038", func_801A2130);
#endif

static s32 func_801A2358(func_801A2358_arg0 *arg0) {
    BattleSpritePrim *prim = func_800B3698(sizeof(BattleSpritePrim));

    func_800C96E4(&arg0->unk10, arg0->unkE, -(arg0->unkE >> 2));
    prim->anim = arg0->unk18;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    D_801DDBA0 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801DDBA0);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (arg0->unk18 == &D_801A2FE0) {
        arg0->unk10.pad += arg0->unkD;
        arg0->unk10.vy += arg0->unk10.pad;
        return ++arg0->unkC > 13 ? 2 : 0;
    }
    return ++arg0->unkC > 14 ? 2 : 0;
}

#ifdef NON_MATCHING
s32 func_801A2468(func_801A2468_arg0 *arg0) {
    MATRIX m;
    func_801A0350_arg2 req;
    s32 alive;
    BattleSpritePrim *sprite;
    BattleEffectPrim *prim;
    func_801A2130_arg0 *ribbon;
    func_801A2358_arg0 *task;
    s32 angle;
    s32 radius;
    u32 time;

    time = arg0->unkC;
    if (time < 4) {
        ribbon = func_800B2A84(&D_801A85E0, func_801A2130);
        if (ribbon != NULL) {
            effectFillWords((s32 *)&ribbon->unkC, 0, (sizeof(func_801A2130_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            ribbon->unk1C = arg0;
            ribbon->unk10 = (time << 12) / 4 + 0x200;
            ribbon->unk12 = 0;
            ribbon->unk16 = 0x800;
        }
    }
    time = arg0->unkC - 17;
    if (time < 6) {
        sprite = func_800B3698(sizeof(BattleSpritePrim));
        func_800C96E4(&arg0->unk20, 0x2000, -0x800);
        sprite->anim = &D_801A2F24;
        sprite->frame = time;
        sprite->flags = 0;
        D_801DDBA0 = func_800C9E10(sprite, D_800FA5E8->ot, 2, D_801DDBA0);
        func_800B36B8(sizeof(BattleSpritePrim));
    }
    time = arg0->unkC - 17;
    if (time < 15) {
        prim = func_800B3698(sizeof(BattleEffectPrim));
        m.m[0][0] = m.m[1][1] = m.m[2][2] = rsin((time << 10) / 15) + 0x400;
        m.m[0][1] = m.m[0][2] = m.m[1][0] = m.m[1][2] = m.m[2][0] = m.m[2][1] = 0;
        SetRotMatrix(&D_800F02C8);
        SetTransMatrix(&D_800F02C8);
        gte_ldv0(&arg0->unk20);
        gte_rt();
        gte_stlvnl(m.t);
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        prim->dispatch = D_801A3158;
        prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
        prim->flags = 0xF0;
        prim->depth = (time << 11) / 15 + 0x800;
        D_801DDBA0 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801DDBA0);
        func_800B36B8(sizeof(BattleEffectPrim));
    }
    time = arg0->unkC - 17;
    if (time < 15) {
        angle = rand();
        for (time = 3; time != 0; time--) { // only matches counting down
            radius = (rand() & 0xFF) + 150;
            task = func_800B2A84(&D_801A85D0, func_801A2358);
            if (task != NULL) {
                effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A2358_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
                task->unk18 = &D_801A2FE0;
                task->unkE = 0x800;
                task->unk10.vx = arg0->unk18.vx + ((rsin(angle) * radius) >> 12);
                task->unk10.vz = arg0->unk18.vz + ((rcos(angle) * radius) >> 12);
                angle += 0x555;
                task->unk10.vy = arg0->unk18.vy - (rand() >> 5);
                task->unkD = -(rand() & 0xF) - 2;
            }
        }
    }
    time = arg0->unkC - 9;
    if (time < 8 && !(time & 1)) {
        task = func_800B2A84(&D_801A85D0, func_801A2358);
        if (task != NULL) {
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A2358_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            task->unk18 = &D_801A2D90;
            task->unkE = 0x1000;
            task->unk10.vx = arg0->unk20.vx + (rand() & 0x1FF) - 0x100;
            task->unk10.vy = arg0->unk20.vy + (rand() & 0x1FF) - 0x100;
            task->unk10.vz = arg0->unk20.vz + (rand() & 0x1FF) - 0x100;
        }
    }
    time = arg0->unkC - 10;
    if (time < 8) {
        func_801A18E8(FUNC_801A2468_ARG0_UNK28_COUNT, arg0->unk28, 8, &D_801DDB6C, &D_801DDB70, &D_801DDB74, &D_801DDB78, &D_801DDB7C, &D_801DDB80, 100, 160, 0xB40, -32, 160, 64, -20);
    }
    if (arg0->unkC == 17) {
        func_800C6D3C(0, 1, 1, 0x80);
    }
    time = arg0->unkC - 17;
    if (time < 36) {
        req.unk0 = arg0->unk18;
        req.unk8 = D_801DDB84;
        req.unkC = D_801DDBC4->unk52CC;
        effectPoseWalk(arg0->unk628, func_801A0350, (EffectDrawRequest *)&req);
    }
    D_801DDBA0 = func_801A1534(FUNC_801A2468_ARG0_UNK28_COUNT, arg0->unk28, &arg0->unk20, &alive, D_800FA5E8->ot, 2, D_801DDBA0);
    if (arg0->unkC == 0) {
        SVECTOR pos;

        func_800C6DEC(arg0->unk14, &pos);
        func_800C4784(D_801A8454, 0x101, &pos);
    }
    if (arg0->unkC == 43) {
        func_800BFE1C(D_801DDBA4->anims[arg0->unkE].parts);
    }
    if (arg0->unkC >= 53 && alive == 0) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_108/nonmatchings/effect_108_1038", func_801A2468);
#endif

static s32 func_801A2A28(func_801A2A28_arg0 *arg0) {
    s32 unused[4]; // never used, but the stack frame only matches the original with it
    BattleEffectSlot *slot;
    func_801A2468_arg0 *task;
    s32 running;
    s32 ribbonsRunning;
    s32 spritesRunning;
    s32 i;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801DDBA0 = D_801DDBC4->unk554C[0];
    } else {
        arg0->unk10 = 1;
        D_801DDBA0 = D_801DDBC4->unk554C[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A85F0, D_801DDBC4->unk0, sizeof(func_801A2468_arg0), D_801DDBC4_UNK0_COUNT);
            func_800B2A00(&D_801A85E0, D_801DDBC4->unk1A4C, sizeof(func_801A2130_arg0), D_801DDBC4_UNK1A4C_COUNT);
            func_800B2A00(&D_801A85D0, D_801DDBC4->unk4BCC, sizeof(func_801A2358_arg0), D_801DDBC4_UNK4BCC_COUNT);
        }
        if (arg0->unkE <= D_801DDBA4->anims->unk011) {
            slot = &D_800EF2D0[D_801DDBA4->anims[arg0->unkE].parts->half[0].unk0];
            task = D_801DDBC4->unk0;
            for (i = 0; i < D_801DDBC4_UNK0_COUNT; i++, task++) {
                if ((task->node.unk0 & FUNC_800B2A38_FLAG_1) && task->unk14 == slot && task->unkC < 44) {
                    arg0->unkC = 0;
                    goto updateTasks; // a break needs a test of i after the loop, which the original does not have
                }
            }
            task = func_800B2A84(&D_801A85F0, func_801A2468);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A2468_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            task->unkE = arg0->unkE;
            task->unk14 = slot;
            func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &task->unk18);
            task->unk18.vy = slot->unk024;
            func_800C6DEC(task->unk14, &task->unk20);
            effectPoseInit(&D_801A3D08, task->unk628, sizeof(task->unk628));
            arg0->unkE++;
        }
    }
updateTasks:
    running = func_800B2B68(&D_801A85F0);
    ribbonsRunning = func_800B2B68(&D_801A85E0);
    spritesRunning = func_800B2B68(&D_801A85D0);
    if (arg0->unkF != 0 && running == 0 && ribbonsRunning == 0 && spritesRunning == 0) {
        return 2;
    }
    arg0->unkC++;
    if (arg0->unkC >= 10) {
        arg0->unkC = 0;
    }
    return 0;
}

func_800B2A84_List *func_801A2CD8(EffectAnimSet *arg0) {
    func_801A2A28_arg0 *task;

    D_801DDBC4 = &D_801A8610;
    D_801DDBA4 = arg0;
    func_800B2A00(&D_801A8600, &D_801DDBB0, sizeof(func_801A2A28_arg0), 1);
    task = func_800B2A84(&D_801A8600, func_801A2A28);
    effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A2A28_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801A7B1C);
        func_800BB084(&D_801A8610);
    }
    return &D_801A8600;
}
