/**
 * @file effect_107_3EF8.c
 * @brief Demi
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "effect/effect_107.h"
#include "effect/effect_107_2B6C.h"
#include "effect/effect_107_3EF8.h"
#include "effect/lib/fill.h"
#include "effect/lib/func_801A0020.h"
#include "effect/lib/interpolate.h"
#include "effect/lib/pose.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ s16 unkE;
    /** 0x010 */ s16 unk10;
    /** 0x012 */ s16 unk12;
    /** 0x014 */ BattleEffectSlot *unk14;
    /** 0x018 */ SVECTOR unk18;
    /** 0x020 */ s32 unk20[158];
} func_801A4904_arg0; /* 0x298 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ func_801A4904_arg0 *unk10;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
} func_801A3FAC_arg0; /* 0x1C */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ func_801A4904_arg0 *unk10;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ SVECTOR unk18;
} func_801A4158_arg0; /* 0x20 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ BattleSpriteAnim *unk10;
    /** 0x14 */ SVECTOR unk14;
} func_801A3EF8_arg0; /* 0x1C */

// func_801A4328 reads its request as this record instead of an EffectDrawRequest.
typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ s32 *unk8;
    /** 0x0C */ func_801A4904_arg0 *unkC;
    /** 0x10 */ SVECTOR *unk10;
} func_801A4328_arg2;

#define D_801DB8F4_FLAG_10000000 0x10000000
#define D_801DB8F4_FLAG_20000000 0x20000000
#define D_801DB8F4_FLAG_40000000 0x40000000

#define D_801DB948_UNK0_COUNT 3
#define D_801DB948_UNK7C8_COUNT 64

typedef struct {
    /** 0x0000 */ func_801A4904_arg0 unk0[D_801DB948_UNK0_COUNT];
    /** 0x07C8 */ func_801A3FAC_arg0 unk7C8[D_801DB948_UNK7C8_COUNT];
    /** 0x0EC8 */ func_801A4158_arg0 unkEC8[D_801DB948_UNK7C8_COUNT];
    /** 0x16C8 */ func_801A3EF8_arg0 unk16C8[D_801DB948_UNK7C8_COUNT];
    /** 0x1DC8 */ SVECTOR unk1DC8[128];
    /** 0x21C8 */ u8 unk21C8[2][0x10000];
} D_801DB948_Struct;

extern D_801DB948_Struct *D_801DB948;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A4DE4_arg0;

extern func_801A4DE4_arg0 D_801DB934;

extern EffectAnimSet *D_801DB928;

extern D_801DB948_Struct D_801B2AB4;

extern func_800B2A84_List D_801B2AA4;

extern u8 D_801ABF0C[];
extern BattleSpriteAnim D_801A51FC;
extern BattleSpriteAnim D_801A52B8;
extern BattleSpriteAnim D_801A5418;
extern BattleSpriteAnim D_801A5578;
extern BattleSpriteAnim D_801A5670;
extern BattleSpriteAnim D_801A579C;
extern EffectPoseModel D_801A5878;
extern u8 D_801AC818[];
extern func_800B2A84_List D_801B2A64;
extern func_800B2A84_List D_801B2A74;
extern func_800B2A84_List D_801B2A84;
extern func_800B2A84_List D_801B2A94;
extern MATRIX D_801DB8D4;
extern s32 D_801DB8F4[];
extern void *D_801DB924;

s32 func_801A4DE4(func_801A4DE4_arg0 *arg0);

s32 func_801A4904(func_801A4904_arg0 *arg0);

static s32 func_801A3EF8(func_801A3EF8_arg0 *arg0) {
    BattleSpritePrim *prim;

    func_800C96E4(&arg0->unk14, arg0->unk14.pad, -(arg0->unk14.pad >> 2));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = arg0->unk10;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    D_801DB924 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801DB924);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC++;
    return arg0->unkC >= arg0->unkE ? 2 : 0;
}

static s32 func_801A3FAC(func_801A3FAC_arg0 *arg0) {
    VECTOR pos;
    BattleSpritePrim *prim;

    pos.vx = arg0->unk10->unk18.vx;
    pos.vy = arg0->unk10->unk18.vy;
    pos.vz = arg0->unk10->unk18.vz;
    ApplyMatrixLV(&D_800F02C8, &pos, (VECTOR *)D_801DB8D4.t);
    D_801DB8D4.t[0] += D_800F02C8.t[0] + (rcos(arg0->unk14) * arg0->unk16 >> 12);
    D_801DB8D4.t[1] += D_800F02C8.t[1] + (rsin(arg0->unk14) * arg0->unk16 >> 12);
    D_801DB8D4.t[2] += D_800F02C8.t[2];
    SetRotMatrix(&D_801DB8D4);
    SetTransMatrix(&D_801DB8D4);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801A5670;
    prim->frame = arg0->unkC;
    prim->angle = arg0->unk14;
    prim->flags = BATTLE_SPRITE_FLAG_ROTATE;
    D_801DB924 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801DB924);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk18 += arg0->unk1A;
    arg0->unk16 += arg0->unk18;
    if (arg0->unk16 <= 0) {
        return 2;
    }
    arg0->unkC++;
    if (arg0->unkC >= 11) {
        arg0->unkC = 0;
    }
    return 0;
}

static s32 func_801A4158(func_801A4158_arg0 *arg0) {
    MATRIX mtx;
    SVECTOR pos;
    BattleSpritePrim *prim;
    void *head;
    s32 radius;

    RotMatrixYXZ(&arg0->unk18, &mtx);
    radius = arg0->unk10->unk12 * arg0->unk16 >> 12;
    pos.vx = rsin(arg0->unk14) * radius >> 12;
    pos.vz = rcos(arg0->unk14) * radius >> 12;
    pos.vy = 0;
    gte_SetRotMatrix(&mtx);
    gte_ldv0(&pos);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stsv(&pos);
    pos.vx += arg0->unk10->unk18.vx;
    pos.vy += arg0->unk10->unk18.vy;
    pos.vz += arg0->unk10->unk18.vz;
    func_800C96E4(&pos, 0x1000, -0x400);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801A5578;
    prim->frame = 1;
    head = D_801DB924;
    prim->flags = 0;
    D_801DB924 = func_800C9E10(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk14 += 8;
    if (arg0->unk10->unk12 < 0x200) {
        return 2;
    }
    arg0->unkC++;
    if (arg0->unkC >= 9) {
        arg0->unkC = 0;
    }
    return 0;
}

static void func_801A4328(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    func_801A4328_arg2 *req = (func_801A4328_arg2 *)arg2;
    MATRIX mtx;
    func_801A4158_arg0 *orbit;
    func_801A3EF8_arg0 *spark;
    EffectPrimBuild *prim;
    EffectVertexAnim *anim;
    SVECTOR *verts;
    void **head;
    s32 *model;
    u32 frame;
    s32 chance;
    s32 radius;
    s32 size;
    s32 tries;
    s32 i;

    // The first two scale halves and the four colour bytes are read a word at a time.
    if ((*(s32 *)arg1->scale | arg1->scale[2]) == 0 || (arg1->depth >= ONE && *(u32 *)&arg1->colour == 0)) {
        goto hidden; // no match was found without it
    }
    if (arg1->index == 0) {
        req->unkC->unk12 = arg1->scale[0];
        if (arg0[1] == 14) {
            // Counting up doesn't match.
            for (i = 32; i != 0; i--) {
                orbit = func_800B2A84(&D_801B2A84, func_801A4158);
                if (orbit != NULL) {
                    effectFillWords((s32 *)&orbit->unkC, 0, 4);
                    orbit->unk10 = req->unkC;
                    orbit->unkC = rand() * 9 >> 15;
                    orbit->unk14 = rand();
                    orbit->unk18.vx = rand();
                    orbit->unk18.vy = rand();
                    orbit->unk18.vz = rand();
                    orbit->unk16 = (rand() & 0x3FF) + 1500;
                }
            }
        }
        frame = arg0[1] - 30;
        if (frame < 37) {
            // Counting up doesn't match.
            tries = 2;
            chance = 0x6000;
            if (frame > 18) {
                chance = 0x3000;
            }
            for (; tries != 0; tries--) {
                if (rand() < chance) {
                    spark = func_800B2A84(&D_801B2A64, func_801A3EF8);
                    if (spark != NULL) {
                        SVECTOR unused; // never used, but the stack frame only matches the original with it
                        SVECTOR angle;

                        effectFillWords((s32 *)&spark->unkC, 0, 4);
                        switch (rand() & 1) {
                        case 0:
                            spark->unk10 = &D_801A52B8;
                            spark->unkE = 13;
                            spark->unk14.pad = ONE;
                            break;
                        case 1:
                            spark->unk10 = &D_801A5418;
                            spark->unkE = 13;
                            spark->unk14.pad = ONE;
                            break;
                        }
                        angle.vx = rand();
                        angle.vy = rand();
                        func_801A0020_107(&angle, &spark->unk14);
                        size = arg1->scale[0] >> 2;
                        radius = (rand() * size >> 17) + size;
                        spark->unk14.vx = req->unk0.vx + (spark->unk14.vx * radius >> 12);
                        spark->unk14.vy = req->unk0.vy + (spark->unk14.vy * radius >> 12);
                        spark->unk14.vz = req->unk0.vz + (spark->unk14.vz * radius >> 12);
                    }
                }
            }
        }
    }
    prim = func_800B3698(sizeof(EffectPrimBuild));
    model = (s32 *)arg0[0];
    anim = (EffectVertexAnim *)((u8 *)model + model[arg1->mesh + 2]);
    prim->stream = (s32 *)anim;
    if (arg1->frameA == arg1->frameB) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->verts = (u32 *)verts;
    } else if (arg1->weight == 0) {
        if (arg1->frameA == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameA * anim->count];
        }
        prim->verts = (u32 *)verts;
    } else if (arg1->weight == ONE) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->verts = (u32 *)verts;
    } else {
        effectInterpolateFrames((EffectVertexAnim *)prim->stream, arg1->frameA, arg1->frameB, arg1->weight, req->unk10);
        prim->verts = (u32 *)req->unk10;
    }
    RotMatrixYXZ((SVECTOR *)arg1->rot, &mtx);
    mtx.t[0] = req->unk0.vx + arg1->pos[0];
    mtx.t[1] = req->unk0.vy + arg1->pos[1];
    mtx.t[2] = req->unk0.vz + arg1->pos[2];
    if (req->unk8[arg1->index] & D_801DB8F4_FLAG_10000000) {
        ApplyMatrixLV(&D_800F02C8, (VECTOR *)mtx.t, (VECTOR *)mtx.t);
        mtx.t[0] += D_800F02C8.t[0];
        mtx.t[1] += D_800F02C8.t[1];
        mtx.t[2] += D_800F02C8.t[2];
    } else {
        CompMatrix(&D_800F02C8, &mtx, &mtx);
    }
    if (*(s32 *)arg1->scale != ((ONE << 16) | ONE) || arg1->scale[2] != ONE) {
        VECTOR scale;

        scale.vx = arg1->scale[0];
        scale.vy = arg1->scale[1];
        scale.vz = arg1->scale[2];
        ScaleMatrix(&mtx, &scale);
    }
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim->flags = (u16)req->unk8[arg1->index] | EFFECT_EMIT_VERTS_SET; // only the low half goes along
    prim->depth = arg1->depth;
    if (prim->depth != 0) {
        prim->flags |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
        *(u32 *)&prim->color = *(u32 *)&arg1->colour;
    }
    if (req->unk8[arg1->index] & D_801DB8F4_FLAG_20000000) {
        if (arg1->index == 9) {
            prim->depth = -128;
        } else if (arg1->index == 5) {
            prim->depth = 128;
        } else {
            prim->depth = 0;
        }
        head = &D_801DB924;
        *head = func_801A3D58(prim, D_800FA5E8->ot, 2, *head);
    } else {
        if (req->unk8[arg1->index] & D_801DB8F4_FLAG_40000000) {
            prim->unk018 = -512;
        } else {
            prim->unk018 = 0;
        }
        D_801DB924 = func_801A1C88(prim, D_800FA5E8->ot, 2, D_801DB924);
    }
    func_800B36B8(sizeof(EffectPrimBuild));
    return;
hidden:
    if (arg1->index == 0) {
        req->unkC->unk12 = 0;
    }
}

#ifdef NON_MATCHING
s32 func_801A4904(func_801A4904_arg0 *arg0) {
    SVECTOR pos;
    func_801A4328_arg2 req;
    func_801A3FAC_arg0 *ring;
    BattleSpritePrim *prim;
    BattleEffectSlot *slot;
    s32 angle;
    u32 frame;
    s32 level;
    s32 i;

    frame = arg0->unkC;
    if (frame < 13) {
        // Counting up doesn't match.
        i = 4;
        for (angle = rand(); i != 0; i--) {
            ring = func_800B2A84(&D_801B2A74, func_801A3FAC);
            if (ring != NULL) {
                effectFillWords((s32 *)&ring->unkC, 0, 4);
                ring->unk10 = arg0;
                ring->unk14 = angle;
                angle += 0x400;
                ring->unk16 = rand() + 0x800;
                ring->unk18 = -ring->unk16 >> 4;
                ring->unk1A = ring->unk16 >> 10;
            }
        }
    }
    frame = arg0->unkC - 20;
    if (frame < 6) {
        func_800C96E4(&arg0->unk18, 0x2000, -0x800);
        prim = func_800B3698(sizeof(BattleSpritePrim));
        prim->anim = &D_801A51FC;
        prim->frame = frame;
        prim->flags = 0;
        D_801DB924 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801DB924);
        func_800B36B8(sizeof(BattleSpritePrim));
    }
    frame = arg0->unkC - 23;
    if (frame < 6) {
        func_800C96E4(&arg0->unk18, 0x2000, -0x800);
        prim = func_800B3698(sizeof(BattleSpritePrim));
        prim->anim = &D_801A579C;
        prim->frame = frame;
        prim->flags = 0;
        D_801DB924 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801DB924);
        func_800B36B8(sizeof(BattleSpritePrim));
    }
    if (arg0->unkC == 23) {
        func_800C6D3C(0, 1, 1, 128);
    }
    frame = arg0->unkC - 30;
    if (frame < 60) {
        if (frame < 15) {
            level = 16 - frame * 16 / 15;
        } else if (frame < 30) {
            level = (frame - 15) * 16 / 15;
        } else {
            level = (frame - 30) * 16 / 15 + 16;
            if (level >= 32) {
                level = 64 - level;
            }
        }
        if (level >= 32) {
            level = 31;
        }
        SetRotMatrix(&D_800F02C8);
        SetTransMatrix(&D_800F02C8);
        gte_ldv0(&arg0->unk18);
        gte_rtps();
        gte_stsxy(&pos.vx);
        gte_stszotz(&pos.vz);
        if ((u16)pos.vz != 0) {
            arg0->unk10 = func_801A3534(arg0->unk14, pos.vx, pos.vy, arg0->unk10, level);
            arg0->unk14->flags |= BATTLE_SLOT_FLAG_UNK04;
            slot = arg0->unk14;
            do {
                slot->flags |= BATTLE_SLOT_FLAG_UNK08;
                slot = slot->unk08C;
            } while (slot != NULL && slot != arg0->unk14);
        } else {
            arg0->unk14->flags &= ~BATTLE_SLOT_FLAG_UNK04;
            slot = arg0->unk14;
            do {
                slot->flags &= ~BATTLE_SLOT_FLAG_UNK08;
                slot = slot->unk08C;
            } while (slot != NULL && slot != arg0->unk14);
        }
    } else {
        arg0->unk14->flags &= ~BATTLE_SLOT_FLAG_UNK04;
        slot = arg0->unk14;
        do {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK08;
            slot = slot->unk08C;
        } while (slot != NULL && slot != arg0->unk14);
    }
    if (arg0->unkC >= 10) {
        req.unkC = arg0;
        req.unk0 = arg0->unk18;
        req.unk8 = D_801DB8F4;
        req.unk10 = D_801DB948->unk1DC8;
        effectPoseWalk(arg0->unk20, func_801A4328, (EffectDrawRequest *)&req);
    }
    if (arg0->unkC == 0) {
        func_800C6DEC(arg0->unk14, &pos);
        func_800C4784(D_801AC818, 0x101, &pos);
    }
    if (arg0->unkC == 86) {
        func_800BFE1C(D_801DB928->anims[arg0->unkE].parts);
    }
    if (arg0->unkC >= 91) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_107/nonmatchings/effect_107_3EF8", func_801A4904);
#endif

s32 func_801A4DE4(func_801A4DE4_arg0 *arg0) {
    SVECTOR top;
    SVECTOR bottom;
    func_801A4904_arg0 *task;
    BattleEffectSlot *slot;
    s32 done;
    s16 index;
    s32 count0;
    s32 count1;
    s32 count2;
    s32 count3;
    s32 i;

    done = 1;
    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801DB924 = D_801DB948->unk21C8[0];
    } else {
        arg0->unk10 = 1;
        D_801DB924 = D_801DB948->unk21C8[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801B2A94, D_801DB948->unk0, sizeof(func_801A4904_arg0), D_801DB948_UNK0_COUNT);
            func_800B2A00(&D_801B2A84, D_801DB948->unkEC8, sizeof(func_801A4158_arg0), D_801DB948_UNK7C8_COUNT);
            func_800B2A00(&D_801B2A74, D_801DB948->unk7C8, sizeof(func_801A3FAC_arg0), D_801DB948_UNK7C8_COUNT);
            func_800B2A00(&D_801B2A64, D_801DB948->unk16C8, sizeof(func_801A3EF8_arg0), D_801DB948_UNK7C8_COUNT);
        }
        if (D_801DB928->anims->unk011 >= arg0->unkE) {
            slot = &D_800EF2D0[D_801DB928->anims[arg0->unkE].parts->half[0].unk0];
            task = D_801DB948->unk0;
            for (i = 0; i < D_801DB948_UNK0_COUNT; i++, task++) {
                if ((task->node.unk0 & 1) && task->unk14 == slot) {
                    done = 0;
                    arg0->unkC = 0;
                    goto count; // no match was found without it
                }
            }
            task = func_800B2A84(&D_801B2A94, func_801A4904);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A4904_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            index = task->unkE = arg0->unkE;
            task->unk14 = &D_800EF2D0[D_801DB928->anims[index].parts->half[0].unk0];
            func_800B3960(task->unk14, 0xF1, 0, &top);
            func_800B3960(task->unk14, 0xF0, 0, &bottom);
            task->unk18.vx = (top.vx + bottom.vx) >> 1;
            task->unk18.vy = (top.vy + bottom.vy) >> 1;
            task->unk18.vz = (top.vz + bottom.vz) >> 1;
            effectPoseInit(&D_801A5878, task->unk20, sizeof(task->unk20));
            arg0->unkE++;
        }
    }
count:
    count0 = func_800B2B68(&D_801B2A94);
    count1 = func_800B2B68(&D_801B2A74);
    count2 = func_800B2B68(&D_801B2A84);
    count3 = func_800B2B68(&D_801B2A64);
    if (done != 0 && arg0->unkF != 0 && count0 == 0 && count1 == 0 && count3 == 0 && count2 == 0) {
        return 2;
    }
    arg0->unkC++;
    if (arg0->unkC >= 45) {
        arg0->unkC = 0;
    }
    return 0;
}

func_800B2A84_List *func_801A5144(EffectAnimSet *arg0) {
    func_801A4DE4_arg0 *task;

    D_801DB948 = &D_801B2AB4;
    D_801DB928 = arg0;
    func_800B2A00(&D_801B2AA4, &D_801DB934, sizeof(func_801A4DE4_arg0), 1);
    task = func_800B2A84(&D_801B2AA4, func_801A4DE4);
    effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A4DE4_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801ABF0C);
        func_800BB084(&D_801B2AB4);
    }
    return &D_801B2AA4;
}
