/**
 * @file effect_103_10B4.c
 * @brief Blizzara
 */
#include "common.h"
#include "effect/effect_103.h"
#include "effect/effect_103_10B4.h"
#include "battle/bc_object16.h"
#include "effect/lib/fill.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"

#define FUNC_801A1B84_PIECE_COUNT 223

// One triangle of the mesh that flies off on its own.
typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ SVECTOR unk20[3];
    /** 0x38 */ CVECTOR unk38[3];
    /** 0x44 */ CVECTOR unk44;
} func_801A18E8_arg0; /* 0x48 */

typedef struct {
    /** 0x0000 */ func_800B2A84_Node node;
    /** 0x000C */ s16 unkC;
    /** 0x000E */ s16 unkE;
    /** 0x0010 */ BattleEffectSlot *unk10;
    /** 0x0014 */ s32 *unk14;
    /** 0x0018 */ s32 *unk18;
    /** 0x001C */ SVECTOR unk1C;
    /** 0x0024 */ u8 pad24[0x26 - 0x24];
    /** 0x0026 */ s16 unk26;
    /** 0x0028 */ u8 unk28[4];
    /** 0x002C */ func_801A18E8_arg0 unk2C[FUNC_801A1B84_PIECE_COUNT];
    /** 0x3EE4 */ SVECTOR unk3EE4[FUNC_801A1B84_PIECE_COUNT * 3];
} func_801A1B84_arg0; /* 0x53CC */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ func_801A1B84_arg0 *unk10;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u8 unk26;
    /** 0x27 */ u8 unk27;
} func_801A1180_arg0; /* 0x28 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
} func_801A13B0_arg0; /* 0x20 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ BattleEffectSlot *unk10;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
} func_801A158C_arg0; /* 0x24 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ SVECTOR unk20;
} func_801A1760_arg0; /* 0x28 */

#define D_801E15C4_UNK0_COUNT 3
#define D_801E15C4_UNKFB64_COUNT 12
#define D_801E15C4_UNKFD64_COUNT 32
#define D_801E15C4_UNK101E4_COUNT 64
#define D_801A4114_COUNT 0x72F
#define D_801A5DD0_COUNT 0x465

typedef struct {
    /** 0x0000 */ s32 unk0[D_801A4114_COUNT];
    /** 0x1CBC */ s32 unk1CBC[D_801A5DD0_COUNT];
} D_801E15C4_UnkEntry; /* 0x2E50 */

typedef struct {
    /** 0x00000 */ func_801A1B84_arg0 unk0[D_801E15C4_UNK0_COUNT];
    /** 0x0FB64 */ func_801A1180_arg0 unkFB64[D_801E15C4_UNKFB64_COUNT];
    /** 0x0FD44 */ func_801A13B0_arg0 unkFD44[1];
    /** 0x0FD64 */ func_801A158C_arg0 unkFD64[D_801E15C4_UNKFD64_COUNT];
    /** 0x101E4 */ func_801A1760_arg0 unk101E4[D_801E15C4_UNK101E4_COUNT];
    /** 0x10BE4 */ D_801E15C4_UnkEntry unk10BE4[D_801E15C4_UNK0_COUNT];
    /** 0x196D4 */ u8 unk196D4[2][0x10000];
} D_801E15C4_Struct; /* 0x396D4 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A280C_arg0;

extern BattleSpriteAnim D_801A2D48;
extern s32 D_801A2EF4[];
extern s32 D_801A3BDC[];
extern s32 D_801A4114[D_801A4114_COUNT];
extern s32 D_801A5DD0[D_801A5DD0_COUNT];
extern u8 D_801A6F64[];
extern u8 D_801A7CB4[];
extern func_800B2A84_List D_801A7E68;
extern func_800B2A84_List D_801A7E78;
extern func_800B2A84_List D_801A7E88;
extern func_800B2A84_List D_801A7E98;
extern func_800B2A84_List D_801A7EA8;
extern func_800B2A84_List D_801A7EB8;
extern D_801E15C4_Struct D_801A7EC8;
extern EffectAnimSet *D_801E159C;
extern func_801A280C_arg0 D_801E15AC;
extern void *D_801E15C0;
extern D_801E15C4_Struct *D_801E15C4;

s32 func_801A1B84(func_801A1B84_arg0 *arg0);

static void func_801A10B4(s32 *arg0, s32 *arg1, s32 arg2) {
    s32 i = arg2 - 1;

    if (arg2 != 0) {
        do {
            *arg0++ = *arg1++;
            i--;
        } while (i != -1);
    }
}

static void func_801A10E0(s16 arg0, MATRIX *arg1, s16 arg2) {
    s32 sine = rsin(arg0) * arg2 >> 12;
    s32 cosine = rcos(arg0) * arg2 >> 12;

    arg1->m[0][0] = cosine;
    arg1->m[0][1] = 0;
    arg1->m[0][2] = sine;
    arg1->m[1][0] = 0;
    arg1->m[1][1] = arg2;
    arg1->m[1][2] = 0;
    arg1->m[2][0] = -sine;
    arg1->m[2][1] = 0;
    arg1->m[2][2] = cosine;
}

static s32 func_801A1180(func_801A1180_arg0 *arg0) {
    MATRIX mtx;
    BattleEffectPrim *prim;

    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->depth = 0;
    if (arg0->unkC < 6) {
        prim->depth = ONE - rsin((arg0->unkC << 10) / 6);
    } else if (arg0->unkC >= 18) {
        prim->depth = rsin(((arg0->unkC - 18) << 10) / 12);
    }
    if (prim->depth < ONE) {
        func_801A10E0(arg0->unk1C, &mtx, arg0->unk22);
        mtx.t[0] = arg0->unk14.vx;
        mtx.t[1] = arg0->unk14.vy;
        mtx.t[2] = arg0->unk14.vz;
        CompMatrix(&D_800F02C8, &mtx, &mtx);
        SetRotMatrix(&mtx);
        SetTransMatrix(&mtx);
        prim->dispatch = D_801A2EF4;
        prim->flags = 0xF3;
        prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
        D_801E15C0 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801E15C0);
    }
    func_800B36B8(sizeof(BattleEffectPrim));
    arg0->unk1C += arg0->unk1E;
    arg0->unkC++;
    if (arg0->unkC >= 30) {
        return 2;
    }
    if (arg0->unk26 == 0 && arg0->unk10->unk26 <= arg0->unk14.vy) {
        arg0->unk14.pad = 240;
        arg0->unk24 = -128;
        arg0->unk26 = 1;
    }
    arg0->unk24 += 8;
    if (arg0->unk24 > 0) {
        arg0->unk24 = 0;
    }
    arg0->unk14.pad += arg0->unk24;
    if (arg0->unk14.pad < 5) {
        arg0->unk14.pad = 5;
    }
    arg0->unk22 += arg0->unk14.pad;
    return 0;
}

static s32 func_801A13B0(func_801A13B0_arg0 *arg0) {
    MATRIX mtx;
    BattleEffectPrim *prim;

    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->depth = 0;
    if (arg0->unkC < 6) {
        prim->depth = ONE - rsin((arg0->unkC << 10) / 6);
    } else if (arg0->unkC >= 14) {
        prim->depth = rsin(((arg0->unkC - 14) << 10) / 6);
    }
    if (prim->depth < ONE) {
        mtx.m[0][0] = arg0->unk1A;
        mtx.m[0][1] = 0;
        mtx.m[0][2] = 0;
        mtx.m[1][0] = 0;
        mtx.m[1][1] = arg0->unk1A;
        mtx.m[1][2] = 0;
        mtx.m[2][0] = 0;
        mtx.m[2][1] = 0;
        mtx.m[2][2] = arg0->unk1A;
        mtx.t[0] = arg0->unk10.vx;
        mtx.t[1] = arg0->unk10.vy;
        mtx.t[2] = arg0->unk10.vz;
        CompMatrix(&D_800F02C8, &mtx, &mtx);
        SetRotMatrix(&mtx);
        SetTransMatrix(&mtx);
        prim->dispatch = D_801A3BDC;
        prim->flags = 0xF3;
        prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
        D_801E15C0 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801E15C0);
    }
    func_800B36B8(sizeof(BattleEffectPrim));
    arg0->unkC++;
    if (arg0->unkC >= 20) {
        return 2;
    }
    arg0->unk1C += arg0->unk1E;
    if (arg0->unk1C < 30) {
        arg0->unk1C = 30;
    }
    arg0->unk1A += arg0->unk1C;
    return 0;
}

static s32 func_801A158C(func_801A158C_arg0 *arg0) {
    SVECTOR dir;
    BattleSpritePrim *prim;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unk14, arg0->unk14.pad, -(arg0->unk14.pad >> 2));
    prim->flags = 0;
    prim->anim = &D_801A2D48;
    prim->frame = arg0->unkC & 0xF;
    D_801E15C0 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801E15C0);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC++;
    if (arg0->unkC >= 16) {
        return 2;
    }
    if (arg0->unk14.vy < arg0->unk10->unk024 - arg0->unk1C.vy * 4) {
        arg0->unk1C.vy += 4;
    } else if (arg0->unk1C.vy != 0) {
        if (arg0->unk1C.pad == -1) {
            arg0->unk1C.pad = arg0->unk1C.vy / 6;
        }
        arg0->unk1C.vy = 0;
        dir.vx = arg0->unk1C.vx;
        dir.vz = arg0->unk1C.vz;
        dir.vy = 0;
        VectorNormalSS(&dir, &dir);
        arg0->unk1C.vx += (dir.vx * arg0->unk1C.pad) >> 10;
        arg0->unk1C.vz += (dir.vz * arg0->unk1C.pad) >> 10;
    }
    arg0->unk14.vx += arg0->unk1C.vx >> 2;
    arg0->unk14.vy += arg0->unk1C.vy;
    arg0->unk14.vz += arg0->unk1C.vz >> 2;
    return 0;
}

static s32 func_801A1760(func_801A1760_arg0 *arg0) {
    BattleSpritePrim *prim;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    prim->flags = 0;
    prim->anim = &D_801A2D48;
    prim->frame = arg0->unkC & 0xF;
    D_801E15C0 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801E15C0);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC++;
    if (arg0->unkC >= 16) {
        return 2;
    }
    arg0->unk18.vx += arg0->unk20.vx;
    arg0->unk18.vz += arg0->unk20.vz;
    arg0->unk10.vx += arg0->unk18.vx;
    arg0->unk10.vz += arg0->unk18.vz;
    return 0;
}

static s32 func_801A1868(CVECTOR *arg0, CVECTOR *arg1) {
    s32 done = 1;
    s32 left;

    left = arg0->r - arg1->r;
    if (left <= 0) {
        arg0->r = 0;
    } else {
        arg0->r = left;
        done = 0;
    }
    left = arg0->g - arg1->g;
    if (left <= 0) {
        arg0->g = 0;
    } else {
        arg0->g = left;
        done = 0;
    }
    left = arg0->b - arg1->b;
    if (left <= 0) {
        arg0->b = 0;
    } else {
        arg0->b = left;
        done = 0;
    }
    return done;
}

static void func_801A18E8(func_801A18E8_arg0 *arg0, SVECTOR *arg1, func_801A0160_rec *arg2, func_801A0160_rec2 *arg3) {
    MATRIX mtx;
    SVECTOR *vert;
    SVECTOR *out;
    s32 left;
    s32 i;

    // Counting up doesn't match.
    for (i = FUNC_801A1B84_PIECE_COUNT; i != 0; arg0++, arg2++, arg3++, i--) {
        if (arg0->unk0.pad == 0) {
            continue;
        }
        if (func_801A1868(&arg2->unk0.cv, &arg0->unk38[0]) != 0 && func_801A1868(&arg2->unk14.cv, &arg0->unk38[1]) != 0 &&
            func_801A1868(&arg2->unk18.cv, &arg0->unk38[2]) != 0) {
            arg0->unk0.pad = 0;
            continue;
        }
        func_801A1868(&arg3->unk0.cv, &arg0->unk44);
        left = arg2->unk14.cv.cd - 32;
        if (left <= 0) {
            arg2->unk14.cv.cd = 0;
        } else {
            arg2->unk14.cv.cd = left;
        }
        arg0->unk8.vy -= 5;
        arg0->unk0.vx += arg0->unk8.vx;
        arg0->unk0.vy += arg0->unk8.vy;
        arg0->unk0.vz += arg0->unk8.vz;
        arg0->unk10.vx += arg0->unk18.vx;
        arg0->unk10.vy += arg0->unk18.vy;
        arg0->unk10.vz += arg0->unk18.vz;
        RotMatrix(&arg0->unk10, &mtx);
        mtx.t[0] = arg0->unk0.vx;
        mtx.t[1] = arg0->unk0.vy;
        mtx.t[2] = arg0->unk0.vz;
        gte_SetRotMatrix(&mtx);
        gte_SetTransMatrix(&mtx);
        vert = &arg0->unk20[0];
        out = &arg1[arg2->unk4 >> 1];
        gte_ldv0(vert);
        gte_rt();
        gte_stsv(out);
        vert = &arg0->unk20[1];
        out = &arg1[arg2->unk6 >> 1];
        gte_ldv0(vert);
        gte_rt();
        gte_stsv(out);
        out = &arg1[arg2->unk8 >> 1];
        gte_ldv0(&arg0->unk20[2]);
        gte_rt();
        gte_stsv(out);
    }
}

#ifdef NON_MATCHING
s32 func_801A1B84(func_801A1B84_arg0 *arg0) {
    MATRIX mtx;
    SVECTOR unused; // never used, but the compiled code only matches the original with it
    s32 scale;
    func_801A18E8_arg0 *piece;
    s32 i;
    s32 count;
    func_801A0160_rec *tris;
    func_801A0160_rec *tri;
    func_801A0160_rec2 *tris2;
    func_801A0160_rec2 *tri2;
    s32 limit;
    func_801A1180_arg0 *task;
    func_801A13B0_arg0 *task2;
    func_801A158C_arg0 *task3;
    func_801A1760_arg0 *task4;
    SVECTOR *v0;
    SVECTOR *v1;
    SVECTOR *v2;
    s32 index;
    s32 angle;
    s32 turn;
    s32 height;
    s32 x;
    s32 y;
    s32 z;

    if (arg0->unkC == 0) {
        func_800B3960(arg0->unk10, 0xF1, 0, &arg0->unk1C);
        arg0->unk1C.vy = arg0->unk10->unk024;
    }
    if (arg0->unkC >= 0 && arg0->unkC <= 12) {
        s32 frame = arg0->unkC;
        if (frame == 6) {
            func_800C4784(D_801A7CB4, 0x101, &arg0->unk1C);
        }
        if ((frame & 3) == 0) {
            task = func_800B2A84(&D_801A7E88, func_801A1180);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A1180_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            task->unk10 = arg0;
            func_800B3960(arg0->unk10, 0xF1, 0, &task->unk14);
            while (1) {
                index = (rand() * 4) >> 15;
                if (arg0->unk28[index] == 0) {
                    arg0->unk28[index] = 1;
                    break;
                }
            }
            task->unk1E = (index & 1) ? 31 : -31;
            task->unk14.vy += ((index << 10) - 0x600) >> 1;
            if (index < 0) {
                index = -index;
            }
            index = (index << 11) / 4;
            task->unk22 = (rsin(index + 0x100) << 10) / 11000;
            task->unk24 = 0;
            task->unk14.pad = 6;
        }
    }
    if (arg0->unkC == 20) {
        task2 = func_800B2A84(&D_801A7E98, func_801A13B0);
        effectFillWords((s32 *)&task2->unkC, 0, (sizeof(func_801A13B0_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
        func_800B3960(arg0->unk10, 0xF1, 0, &task2->unk10);
        task2->unk10.vy = arg0->unk10->unk024;
        task2->unk1A = 100;
        task2->unk1C = 195;
        task2->unk1E = -16;
    }
    if (arg0->unkC >= 20 && arg0->unkC <= 30) {
        s32 frame = arg0->unkC - 20;
        func_801A0864_arg0 *work;

        work = func_800B3698(sizeof(func_801A0864_arg0));
        mtx.m[0][0] = -ONE;
        mtx.m[0][1] = 0;
        mtx.m[0][2] = 0;
        mtx.m[1][0] = 0;
        if (frame < 3) {
            scale = mtx.m[1][1] = (frame << 12) / 3;
        } else {
            scale = mtx.m[1][1] = ONE;
        }
        mtx.m[1][2] = 0;
        mtx.m[2][0] = 0;
        mtx.m[2][1] = 0;
        mtx.m[2][2] = -ONE;
        mtx.t[0] = arg0->unk1C.vx;
        mtx.t[1] = arg0->unk1C.vy;
        mtx.t[2] = arg0->unk1C.vz;
        CompMatrix(&D_800F02C8, &mtx, &mtx);
        SetRotMatrix(&mtx);
        SetTransMatrix(&mtx);
        work->unk0 = arg0->unk14;
        work->unk4 = arg0->unk18;
        work->unk8 = (s32 *)arg0->unk3EE4;
        work->unk1C = (arg0->unkC << 1) & 0x3F;
        work->unk1E = (arg0->unkC << 3) & 0x7F;
        work->unk20.w = work->unk20.h = 256;
        work->unk28.w = 64;
        work->unk28.h = 128;
        work->unk20.x = work->unk20.y = work->unk28.x = work->unk28.y = 0;
        work->unk18 = 0x600C;
        D_801E15C0 = func_801A0864(work, D_800FA5E8->ot, 2, D_801E15C0);
        func_800B36B8(sizeof(func_801A0864_arg0));
        arg0->unk26 = arg0->unk10->unk024 - scale * 340;
    } else {
        scale = ONE;
    }
    if (arg0->unkC >= 30 && arg0->unkC <= 70) {
        s32 frame = arg0->unkC - 30;
        func_801A0864_arg0 *work;

        tris = (func_801A0160_rec *)func_801A0F74(6, arg0->unk14, NULL);
        tris2 = (func_801A0160_rec2 *)func_801A0F74(2, arg0->unk18, NULL);
        if (frame <= 20) {
            limit = frame * 170 - 3400;
            tri = tris;
            tri2 = tris2;
            piece = arg0->unk2C;
            // Counting up doesn't match.
            for (i = FUNC_801A1B84_PIECE_COUNT; i != 0; piece++, tri++, tri2++, i--) {
                if (piece->unk0.pad != 0) {
                    continue;
                }
                v0 = &arg0->unk3EE4[tri->unk4 >> 1];
                v1 = &arg0->unk3EE4[tri->unk6 >> 1];
                v2 = &arg0->unk3EE4[tri->unk8 >> 1];
                if (v0->vy > limit || v1->vy > limit || v2->vy > limit) {
                    continue;
                }
                x = piece->unk0.vx = (v0->vx + v1->vx + v2->vx) / 3;
                y = piece->unk0.vy = (v0->vy + v1->vy + v2->vy) / 3;
                z = piece->unk0.vz = (v0->vz + v1->vz + v2->vz) / 3;
                piece->unk0.pad = 1;
                piece->unk8.vx = -(x * y) >> 15;
                piece->unk8.vy = 0;
                piece->unk8.vz = -(z * y) >> 15;
                piece->unk10.vx = piece->unk10.vy = piece->unk10.vz = 0;
                piece->unk18.vx = (rand() - 0x4000) >> 7;
                piece->unk18.vy = (rand() - 0x4000) >> 7;
                piece->unk18.vz = (rand() - 0x4000) >> 7;
                tri->unk14.cv.cd = 255;
                tri->unk18.cv.cd = 1;
                tri->unk0.word |= EFFECT_PRIM_CODE(2);
                piece->unk38[0].r = (tri->unk0.cv.r + 15) >> 3;
                piece->unk38[0].g = (tri->unk0.cv.g + 15) >> 3;
                piece->unk38[0].b = (tri->unk0.cv.b + 15) >> 3;
                piece->unk38[1].r = (tri->unk14.cv.r + 15) >> 3;
                piece->unk38[1].g = (tri->unk14.cv.g + 15) >> 3;
                piece->unk38[1].b = (tri->unk14.cv.b + 15) >> 3;
                piece->unk38[2].r = (tri->unk18.cv.r + 15) >> 3;
                piece->unk38[2].g = (tri->unk18.cv.g + 15) >> 3;
                piece->unk38[2].b = (tri->unk18.cv.b + 15) >> 3;
                piece->unk44.r = (tri2->unk0.cv.r + 15) >> 2;
                piece->unk44.g = (tri2->unk0.cv.g + 15) >> 2;
                piece->unk44.b = (tri2->unk0.cv.b + 15) >> 2;
                piece->unk20[0].vx = v0->vx - x;
                piece->unk20[0].vy = v0->vy - y;
                piece->unk20[0].vz = v0->vz - z;
                piece->unk20[1].vx = v1->vx - x;
                piece->unk20[1].vy = v1->vy - y;
                piece->unk20[1].vz = v1->vz - z;
                piece->unk20[2].vx = v2->vx - x;
                piece->unk20[2].vy = v2->vy - y;
                piece->unk20[2].vz = v2->vz - z;
            }
        }
        func_801A18E8(arg0->unk2C, arg0->unk3EE4, tris, tris2);
        work = func_800B3698(sizeof(func_801A0864_arg0));
        mtx.m[0][0] = -ONE;
        mtx.m[0][1] = 0;
        mtx.m[0][2] = 0;
        mtx.m[1][0] = 0;
        mtx.m[1][1] = ONE;
        mtx.m[1][2] = 0;
        mtx.m[2][0] = 0;
        mtx.m[2][1] = 0;
        mtx.m[2][2] = -ONE;
        mtx.t[0] = arg0->unk1C.vx;
        mtx.t[1] = arg0->unk1C.vy;
        mtx.t[2] = arg0->unk1C.vz;
        CompMatrix(&D_800F02C8, &mtx, &mtx);
        SetRotMatrix(&mtx);
        SetTransMatrix(&mtx);
        work->unk0 = arg0->unk14;
        work->unk4 = arg0->unk18;
        work->unk8 = (s32 *)arg0->unk3EE4;
        work->unk18 = 0x60C0;
        work->unk1C = (arg0->unkC << 1) & 0x3F;
        work->unk1E = (arg0->unkC << 3) & 0x7F;
        work->unk20.w = work->unk20.h = 256;
        work->unk28.w = 64;
        work->unk28.h = 128;
        work->unk20.x = work->unk20.y = work->unk28.x = work->unk28.y = 0;
        D_801E15C0 = func_801A0864(work, D_800FA5E8->ot, 2, D_801E15C0);
        func_800B36B8(sizeof(func_801A0864_arg0));
    }
    if (arg0->unkC >= 20 && arg0->unkC <= 30) {
        count = 2;
        turn = rand();
        height = -((scale >> 1) + 0x400);
        do {
            task3 = func_800B2A84(&D_801A7EA8, func_801A158C);
            if (task3 != NULL) {
                effectFillWords((s32 *)&task3->unkC, 0, (sizeof(func_801A158C_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
                task3->unk10 = arg0->unk10;
                angle = rand();
                angle += rand();
                angle -= 0x8000;
                angle = turn + (angle >> 8);
                task3->unk14.vx = rcos(angle) >> 3;
                task3->unk14.vz = rsin(angle) >> 3;
                task3->unk14.vy = 0;
                task3->unk14.pad = ONE - (rand() >> 4);
                VectorNormalSS(&task3->unk14, &task3->unk1C);
                task3->unk14.vx += arg0->unk1C.vx;
                task3->unk14.vz += arg0->unk1C.vz;
                turn += 0x800;
                task3->unk14.vy = height + (rand() >> 3);
                if (task3->unk14.vy >= -999) {
                    task3->unk14.vy = -1000;
                }
                task3->unk14.vy += arg0->unk10->unk024;
                task3->unk1C.vx >>= 6;
                task3->unk1C.vz >>= 6;
                task3->unk1C.vy = 32;
                task3->unk1C.pad = -1;
            }
            count--;
        } while (count != 0);
    }
    if (arg0->unkC >= 20 && arg0->unkC <= 40) {
        count = 4;
        turn = rand();
        do {
            task4 = func_800B2A84(&D_801A7EB8, func_801A1760);
            if (task4 != NULL) {
                effectFillWords((s32 *)&task4->unkC, 0, (sizeof(func_801A1760_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
                angle = rand();
                angle += rand();
                angle -= 0x8000;
                angle = turn + (angle >> 8);
                task4->unk10.vx = rcos(angle) >> 4;
                task4->unk10.vz = rsin(angle) >> 4;
                task4->unk10.vy = 0;
                task4->unk10.pad = ONE - (rand() >> 4);
                VectorNormalSS(&task4->unk10, &task4->unk18);
                task4->unk10.vx += arg0->unk1C.vx;
                task4->unk10.vz += arg0->unk1C.vz;
                task4->unk10.vy = arg0->unk1C.vy;
                task4->unk18.vx /= 24;
                task4->unk18.vz /= 24;
                task4->unk20.vx = -task4->unk18.vx / 14;
                task4->unk20.vz = -task4->unk18.vz / 14;
                turn += 0x400;
            }
            count--;
        } while (count != 0);
    }
    if (arg0->unkC == 60) {
        func_800BFE1C(D_801E159C->anims[arg0->unkE].parts);
    }
    if (arg0->unkC >= 70) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_103/nonmatchings/effect_103_10B4", func_801A1B84);
#endif

static s32 func_801A280C(func_801A280C_arg0 *arg0) {
    func_801A1B84_arg0 *task;
    BattleEffectSlot *slot;
    BattleEffectPrim *prim;
    func_801A18E8_arg0 *piece;
    func_801A0160_rec *tri;
    func_801A0160_rec2 *tri2;
    s32 left;
    s32 i;
    s32 count0;
    s32 count1;
    s32 count2;
    s32 count3;
    s32 count4;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801E15C0 = D_801E15C4->unk196D4[0];
    } else {
        arg0->unk10 = 1;
        D_801E15C0 = D_801E15C4->unk196D4[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A7E78, D_801E15C4->unk0, sizeof(func_801A1B84_arg0), D_801E15C4_UNK0_COUNT);
            func_800B2A00(&D_801A7E88, D_801E15C4->unkFB64, sizeof(func_801A1180_arg0), D_801E15C4_UNKFB64_COUNT);
            func_800B2A00(&D_801A7E98, D_801E15C4->unkFD44, sizeof(func_801A13B0_arg0), 1);
            func_800B2A00(&D_801A7EA8, D_801E15C4->unkFD64, sizeof(func_801A158C_arg0), D_801E15C4_UNKFD64_COUNT);
            func_800B2A00(&D_801A7EB8, D_801E15C4->unk101E4, sizeof(func_801A1760_arg0), D_801E15C4_UNK101E4_COUNT);
        }
        if (D_801E159C->anims->unk011 >= arg0->unkE) {
            left = FUNC_801A1B84_PIECE_COUNT;
            slot = &D_800EF2D0[D_801E159C->anims[arg0->unkE].parts->half[0].unk0];
            task = D_801E15C4->unk0;
            for (i = 0; i < D_801E15C4_UNK0_COUNT; i++, task++) {
                if ((task->node.unk0 & 1) && task->unk10 == slot && task->unkC <= 60) {
                    arg0->unkC = 0;
                    goto count; // no match was found without it
                }
            }
            {
                task = func_800B2A84(&D_801A7E78, func_801A1B84);
                effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A1B84_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
                task->unkE = arg0->unkE;
                task->unk10 = slot;
                task->unk26 = 0x7FFF;
                switch (task->unkE) {
                case 0:
                    func_801A10B4(D_801E15C4->unk10BE4[0].unk0, D_801A4114, D_801A4114_COUNT);
                    func_801A10B4(D_801E15C4->unk10BE4[0].unk1CBC, D_801A5DD0, D_801A5DD0_COUNT);
                    task->unk14 = D_801E15C4->unk10BE4[0].unk0;
                    task->unk18 = D_801E15C4->unk10BE4[0].unk1CBC;
                    break;
                case 1:
                    func_801A10B4(D_801E15C4->unk10BE4[1].unk0, D_801A4114, D_801A4114_COUNT);
                    func_801A10B4(D_801E15C4->unk10BE4[1].unk1CBC, D_801A5DD0, D_801A5DD0_COUNT);
                    task->unk14 = D_801E15C4->unk10BE4[1].unk0;
                    task->unk18 = D_801E15C4->unk10BE4[1].unk1CBC;
                    break;
                case 2:
                    func_801A10B4(D_801E15C4->unk10BE4[2].unk0, D_801A4114, D_801A4114_COUNT);
                    func_801A10B4(D_801E15C4->unk10BE4[2].unk1CBC, D_801A5DD0, D_801A5DD0_COUNT);
                    task->unk14 = D_801E15C4->unk10BE4[2].unk0;
                    task->unk18 = D_801E15C4->unk10BE4[2].unk1CBC;
                    break;
                }
                tri = (func_801A0160_rec *)func_801A0F74(6, task->unk14, NULL);
                tri2 = (func_801A0160_rec2 *)func_801A0F74(2, task->unk18, NULL);
                piece = task->unk2C;
                do {
                    piece->unk0.pad = 0;
                    tri->unk18.cv.cd = 0;
                    tri->unk14.cv.cd = 0;
                    tri2->unk0.cv.r = tri2->unk0.cv.g = tri2->unk0.cv.b = 255;
                    piece++;
                    tri2++;
                    left--;
                } while (left != 0);
                prim = func_800B3698(sizeof(BattleEffectPrim));
                prim->dispatch = task->unk14;
                prim->flags = 0xC;
                func_801A0DB0(prim, (u32 *)task->unk14, (u8 *)task->unk3EE4);
                func_800B36B8(sizeof(BattleEffectPrim));
                arg0->unkE++;
            }
        }
    }
count:
    count0 = func_800B2B68(&D_801A7E78);
    count1 = func_800B2B68(&D_801A7E88);
    count2 = func_800B2B68(&D_801A7E98);
    count3 = func_800B2B68(&D_801A7EA8);
    count4 = func_800B2B68(&D_801A7EB8);
    if (arg0->unkF != 0 && count0 == 0 && count1 == 0 && count2 == 0 && count3 == 0 && count4 == 0) {
        return 2;
    }
    arg0->unkC++;
    if (arg0->unkC >= 20) {
        arg0->unkC = 0;
    }
    return 0;
}

func_800B2A84_List *func_801A2C90(EffectAnimSet *arg0) {
    func_801A280C_arg0 *task;

    D_801E15C4 = &D_801A7EC8;
    D_801E159C = arg0;
    func_800B2A00(&D_801A7E68, &D_801E15AC, sizeof(func_801A280C_arg0), 1);
    task = func_800B2A84(&D_801A7E68, func_801A280C);
    effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A280C_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801A6F64);
        func_800BB084(&D_801A7EC8);
    }
    return &D_801A7E68;
}
