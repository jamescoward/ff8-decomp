/**
 * @file effect_178.c
 * @brief 10,000 Needles
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_178.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/libgte.h"

extern void *D_801C2308;

extern u8 D_801A1308[];
extern EffectAnimSet *D_801A14B8;
extern s32 D_801A14BC;
extern u8 D_801A2308[2][0x10000];

extern func_800B2A84_List D_801A22F8;
extern MATRIX D_801A1498;

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x10 - 0xE];
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ u8 pad18[0x24 - 0x18];
} func_801A0E84_arg0;

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x10 - 0xE];
} func_801A0FBC_arg0;

#define D_801A14C8_COUNT 1
#define D_801A14E8_COUNT 100
#define D_801C2318_COUNT 300
#define D_801C3F38_COUNT 300

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ u8 pad6[0x2];
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ u8 pad10[0x8];
} D_801C2318_Entry; /* 0x18 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ u8 pad6[0xA];
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ MATRIX unk18;
} D_801C3F38_Entry; /* 0x38 */

#define FUNC_801A0114_COUNT 4

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4; // counts in words, half a vertex
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u8 padA[0x2];
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
} func_801A0114_face;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u8 pad4[0x4];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ u8 pad10[0x1C];
    /** 0x2C */ MATRIX unk2C;
    /** 0x4C */ MATRIX unk4C;
    /** 0x6C */ s32 unk6C[8];
    /** 0x8C */ func_801A0114_face unk8C[FUNC_801A0114_COUNT];
} func_801A0114_work;

#define FUNC_801A0114_UNKC_FLAG_20000 0x20000
#define FUNC_801A0114_UNKC_FLAG_40000 0x40000

#define FUNC_801A0114_FLAG_2 0x2
#define FUNC_801A0114_FLAG_4 0x4
#define FUNC_801A0114_FLAG_10 0x10
#define FUNC_801A0114_FLAG_20 0x20
#define FUNC_801A0114_FLAG_40 0x40

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ VECTOR unk10;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ VECTOR unk40;
} func_801A03D4_work;

extern s32 D_801A12E0[];
extern s32 D_801A1408[];
extern s32 D_801A1428[];
extern s32 D_801A147C[];
extern s32 D_801A14C0;
extern func_801A0FBC_arg0 D_801A14C8[D_801A14C8_COUNT];
extern func_800B2A84_List D_801A14D8;
extern func_801A0E84_arg0 D_801A14E8[D_801A14E8_COUNT];
extern D_801C2318_Entry D_801C2318[D_801C2318_COUNT];
extern D_801C3F38_Entry D_801C3F38[D_801C3F38_COUNT];
extern u8 D_801A1028[];
extern u8 D_801A11F8[];

void *func_801A0114(func_801A0114_work *arg0, u32 *arg1, s32 arg2, POLY_G3 *arg3);
s32 func_801A03D4(func_801A0E84_arg0 *arg0);
static s32 func_801A0E84(func_801A0E84_arg0 *arg0);
static s32 func_801A0FBC(func_801A0FBC_arg0 *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    func_801A0FBC_arg0 *root;
    func_801A0E84_arg0 *task;
    s32 i;

    D_801A14B8 = arg0;
    D_801A14BC = arg0->anims->parts->half[0].unk0;
    D_801A14C0 = arg0->slot;
    func_800B2A00(&D_801A14D8, D_801A14C8, sizeof(func_801A0FBC_arg0), D_801A14C8_COUNT);
    root = func_800B2A84(&D_801A14D8, func_801A0FBC);
    root->unkC = 0;
    func_800B2A00(&D_801A22F8, D_801A14E8, sizeof(func_801A0E84_arg0), D_801A14E8_COUNT);
    task = func_800B2A84(&D_801A22F8, func_801A0E84);
    task->unkC = 0;
    for (i = 0; i < D_801C2318_COUNT; i++) {
        D_801C2318[i].unk0 = 0;
    }
    for (i = 0; i < D_801C3F38_COUNT; i++) {
        D_801C3F38[i].unk0 = 0;
    }
    func_800C3BE0(D_801A1028);
    func_800BB084(D_801A11F8);
    return &D_801A14D8;
}

#ifdef NON_MATCHING
void *func_801A0114(func_801A0114_work *arg0, u32 *arg1, s32 arg2, POLY_G3 *arg3) {
    func_801A0114_face *face = arg0->unk8C;
    s32 *verts = arg0->unk6C;
    s32 clip;
    s32 i;

    for (i = 0; i < FUNC_801A0114_COUNT; i++, face++) {
        gte_ldv3(&verts[face->unk4], &verts[face->unk6], &verts[face->unk8]);
        gte_rtpt();
        setlen(arg3, 6);
        *(u32 *)&arg3->r0 = face->unk0;
        gte_stflg(&arg0->unkC);
        if (arg0->unkC & (FUNC_801A0114_UNKC_FLAG_20000 | FUNC_801A0114_UNKC_FLAG_40000)) {
            continue;
        }
        gte_nclip();
        gte_stopz(&arg0->unk0);
        if (arg0->unk0 <= 0) {
            continue;
        }
        gte_stsxy3(&arg3->x0, &arg3->x1, &arg3->x2);
        gte_avsz3();
        // Read unsigned, a point left of the screen or above it is past the other edge too.
        clip = (u16)arg3->x0 > 320;
        if ((u16)arg3->x1 > 320) {
            clip |= FUNC_801A0114_FLAG_2;
        }
        if ((u16)arg3->x2 > 320) {
            clip |= FUNC_801A0114_FLAG_4;
        }
        if ((u16)arg3->y0 > 216) {
            clip |= FUNC_801A0114_FLAG_10;
        }
        if ((u16)arg3->y1 > 216) {
            clip |= FUNC_801A0114_FLAG_20;
        }
        if ((u16)arg3->y2 > 216) {
            clip |= FUNC_801A0114_FLAG_40;
        }
        if ((clip & 7) == 7 || (clip & 0x70) == 0x70) {
            continue;
        }
        gte_stotz(&arg0->unk8);
        *(u32 *)&arg3->r1 = face->unkC;
        *(u32 *)&arg3->r2 = face->unk10;
        addPrim(&arg1[arg0->unk8 >> arg2], arg3);
        arg3++;
    }
    return arg3;
}
#else
INCLUDE_ASM("asm/ovl/effect_178/nonmatchings/effect_178", func_801A0114);
#endif

static MATRIX *func_801A0318(SVECTOR *arg0, s16 arg1, s32 arg2) {
    DVECTOR sxy;

    D_801A1498.m[2][2] = arg1;
    D_801A1498.m[1][1] = arg1;
    D_801A1498.m[0][0] = arg1;
    SetRotMatrix(&D_800F02C8);
    SetTransMatrix(&D_800F02C8);
    gte_ldv0(arg0);
    gte_rtps();
    gte_stsxy(&sxy);
    D_801A1498.t[0] = sxy.vx - 160;
    D_801A1498.t[1] = sxy.vy - 108;
    D_801A1498.t[2] = D_800FA500 + arg2;
    SetRotMatrix(&D_801A1498);
    return &D_801A1498;
}

#ifdef NON_MATCHING
s32 func_801A03D4(func_801A0E84_arg0 *arg0) {
    func_801A03D4_work *work;
    func_801A0114_work *draw;
    BattleSpriteAnim *anim;
    BattleSpritePrim *prim;
    MATRIX *mtx;
    s32 needles;
    s32 sparks;
    s32 countA;
    s32 countB;
    s32 frames;
    void *head;
    s32 value;
    s32 i;
    s32 j;

    work = func_800B3698(sizeof(func_801A03D4_work));
    work->unk20.vx = 0;
    work->unk20.vy = 0;
    work->unk20.vz = -ONE;
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && (u16)arg0->unkC < 40) {
        countA = D_800EF2D0[D_801A14C0].unk060.mesh->skeleton->count;
        countB = D_800EF2D0[D_801A14BC].unk060.mesh->skeleton->count;
        for (i = 0; i < 25; i++) {
            for (j = 0; j < D_801C3F38_COUNT; j++) {
                if (D_801C3F38[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801C3F38_COUNT) {
                break;
            }
            D_801C3F38[j].unk0 = 1;
            frames = rand() % 4 + 4;
            D_801C3F38[j].unk4 = frames;
            value = rand();
            func_800B3960(&D_800EF2D0[D_801A14C0], value % countA, value % 4096, &work->unk0);
            work->unk0.vx += rand() % 200 - 100;
            work->unk0.vy += rand() % 200 - 100;
            work->unk0.vz += rand() % 200 - 100;
            value = rand();
            func_800B3960(&D_800EF2D0[D_801A14BC], value % countB, value % 4096, &work->unk8);
            work->unk8.vx += rand() % 200 - 100;
            work->unk8.vy += rand() % 200 - 100;
            work->unk8.vz += rand() % 200 - 100;
            work->unk30.vx = work->unk8.vx - work->unk0.vx;
            work->unk30.vy = work->unk8.vy - work->unk0.vy;
            work->unk30.vz = work->unk8.vz - work->unk0.vz;
            D_801C3F38[j].unk10.vx = work->unk30.vx / frames;
            D_801C3F38[j].unk10.vy = work->unk30.vy / frames;
            D_801C3F38[j].unk10.vz = work->unk30.vz / frames;
            VectorNormal(&work->unk30, &work->unk30);
            func_800C6F88(func_800C6EAC(&work->unk20, &work->unk30, &work->unk40), &D_801C3F38[j].unk18, &work->unk40);
            work->unk10.vx = work->unk10.vy = work->unk10.vz = rand() % 1536 + 1152;
            ScaleMatrix(&D_801C3F38[j].unk18, &work->unk10);
            D_801C3F38[j].unk18.t[0] = work->unk0.vx;
            D_801C3F38[j].unk18.t[1] = work->unk0.vy;
            D_801C3F38[j].unk18.t[2] = work->unk0.vz;
        }
    }
    func_800B36B8(sizeof(func_801A03D4_work));
    draw = func_800B3698(sizeof(func_801A0114_work));
    for (i = 0; i < 8; i++) {
        draw->unk6C[i] = D_801A1408[i];
    }
    for (i = 0; i < 20; i++) {
        ((s32 *)draw->unk8C)[i] = D_801A1428[i];
    }
    needles = 0;
    draw->unk2C = D_800F02C8;
    for (i = 0; i < D_801C3F38_COUNT; i++) {
        if (D_801C3F38[i].unk0 & 1) {
            gte_MulMatrix0(&draw->unk2C, &D_801C3F38[i].unk18, &draw->unk4C);
            gte_SetTransMatrix(&draw->unk2C);
            gte_ldlv0(D_801C3F38[i].unk18.t);
            gte_rt();
            gte_stlvnl(draw->unk4C.t);
            gte_SetRotMatrix(&draw->unk4C);
            gte_SetTransMatrix(&draw->unk4C);
            head = D_801C2308;
            D_801C2308 = func_801A0114(draw, D_800FA5E8->ot, 2, head);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if (--D_801C3F38[i].unk4 >= 0) {
                    needles++;
                    D_801C3F38[i].unk18.t[0] += D_801C3F38[i].unk10.vx;
                    D_801C3F38[i].unk18.t[1] += D_801C3F38[i].unk10.vy;
                    D_801C3F38[i].unk18.t[2] += D_801C3F38[i].unk10.vz;
                } else {
                    D_801C3F38[i].unk0 = 0;
                    for (j = 0; j < D_801C2318_COUNT; j++) {
                        if (D_801C2318[j].unk0 == 0) {
                            break;
                        }
                    }
                    if (j < D_801C2318_COUNT) {
                        D_801C2318[j].unk0 = 1;
                        D_801C2318[j].unk4 = 6;
                        D_801C2318[j].unk8.vx = D_801C3F38[i].unk18.t[0];
                        D_801C2318[j].unk8.vy = D_801C3F38[i].unk18.t[1];
                        D_801C2318[j].unk8.vz = D_801C3F38[i].unk18.t[2];
                    }
                }
            }
        }
    }
    func_800B36B8(sizeof(func_801A0114_work));
    anim = func_800B3698(10 * sizeof(s32));
    for (i = 0; i < 10; i++) {
        ((s32 *)anim)[i] = D_801A12E0[i];
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    sparks = 0;
    prim->anim = anim;
    prim->flags = 0;
    for (i = 0; i < D_801C2318_COUNT; i++) {
        if (D_801C2318[i].unk0 & 1) {
            j = D_801C2318[i].unk4;
            prim->frame = 0;
            mtx = func_801A0318(&D_801C2318[i].unk8, 0x100, 0);
            mtx->t[1] += D_801A147C[j];
            gte_SetTransMatrix(mtx);
            head = D_801C2308;
            D_801C2308 = func_800C9E10(prim, D_800FA5E8->ot, 2, head);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                j--;
                if (j > 0) {
                    D_801C2318[i].unk4 = j;
                    sparks++;
                } else {
                    D_801C2318[i].unk0 = 0;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(10 * sizeof(s32));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (needles | sparks) == 0 ? 2 : 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_178/nonmatchings/effect_178", func_801A03D4);
#endif

static s32 func_801A0E84(func_801A0E84_arg0 *arg0) {
    func_801A0E84_arg0 *task;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_800B3960(&D_800EF2D0[D_801A14BC], FUNC_800B3960_UNK_F0, FUNC_800B3960_ARG2_UNK1000, &arg0->unk10);
    }
    if (arg0->unkC == 36) {
        task = func_800B2A84(&D_801A22F8, func_801A03D4);
        task->unkC = 0;
        task->unk10 = arg0->unk10;
    }
    if (arg0->unkC == 85) {
        func_800BFE1C(D_801A14B8->anims->parts);
    }
    if (arg0->unkC == 36) {
        func_800C4764(D_801A1308, 0, 0x80);
    }
    arg0->unkC++;
    return arg0->unkC > 90 ? 2 : 0;
}

static s32 func_801A0FBC(func_801A0FBC_arg0 *arg0) {
    s32 done;

    D_801C2308 = (arg0->unkC & 1) ? D_801A2308[1] : D_801A2308[0];
    done = func_800B2B68(&D_801A22F8) == 0 ? 2 : 0;
    arg0->unkC++;
    return done;
}
