#include "common.h"
#include "effect/effect_318_32F4.h"
#include "effect/lib/fill.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_318.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/lib/pose.h"
#include "effect/effect_318_247C.h"

extern BattleSpriteAnim D_801A4D24;
extern BattleSpriteAnim D_801A4E90;
extern s32 D_801A4FD4[];
extern u8 D_801A498C[];
extern EffectPoseModel D_801A60DC;
extern EffectPoseModel D_801A87F0;
extern EffectPoseModel D_801AACDC;

extern func_800B2A84_List D_801AB9BC;
extern func_800B2A84_List D_801AB9DC;
extern SVECTOR D_801ABA10;
extern SVECTOR D_801ABA18;
extern SVECTOR D_801ABA20;
extern SVECTOR D_801ABA28;

extern func_800B2A84_List D_801AB9CC;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ EffectJoint *unkC;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ u8 pad1A[0x2];
} func_801A35FC_arg0;

s32 func_801A35FC(func_801A35FC_arg0 *arg0);

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x2];
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ SVECTOR unk28;
} func_801A3410_arg0;

typedef struct {
    /** 0x0 */ SVECTOR unk0;
    /** 0x8 */ s16 unk8;
    /** 0xA */ u8 padA[0x2];
    /** 0xC */ s8 unkC;
    /** 0xD */ s8 unkD;
    /** 0xE */ s8 unkE;
    /** 0xF */ u8 padF;
} func_801A3EC0_arg0_unkB00;

#define FUNC_801A3EC0_ARG0_UNKB00_COUNT 128

typedef struct {
    /** 0x0000 */ func_800B2A84_Node node;
    /** 0x000C */ s16 unkC;
    /** 0x000E */ u8 padE[0x4A];
    /** 0x0058 */ BattleEffectSlot *unk58;
    /** 0x005C */ SVECTOR unk5C;
    /** 0x0064 */ SVECTOR unk64;
    /** 0x006C */ SVECTOR unk6C;
    /** 0x0074 */ SVECTOR unk74;
    /** 0x007C */ SVECTOR unk7C;
    /** 0x0084 */ MATRIX unk84;
    /** 0x00A4 */ MATRIX unkA4;
    /** 0x00C4 */ MATRIX unkC4;
    /** 0x00E4 */ s32 unkE4[59];
    /** 0x01D0 */ s32 unk1D0[378];
    /** 0x07B8 */ s32 unk7B8[210];
    /** 0x0B00 */ func_801A3EC0_arg0_unkB00 unkB00[FUNC_801A3EC0_ARG0_UNKB00_COUNT];
    /** 0x1300 */ func_801A3EC0_arg0_unkB00 *unk1300;
} func_801A3EC0_arg0;

typedef struct {
    /** 0x00000 */ func_801A3EC0_arg0 unk0;
    /** 0x01304 */ func_801A35FC_arg0 unk1304[5];
    /** 0x01390 */ func_801A3410_arg0 unk1390[32];
    /** 0x01990 */ D_801AB9B0_Struct unk1990;
    /** 0x019D8 */ SVECTOR unk19D8[129];
    /** 0x01DE0 */ u8 unk1DE0[2][0x10000];
    /** 0x21DE0 */ u8 unk21DE0[1];
} D_801ABA34_data;

extern D_801ABA34_data D_801ABA34;

extern D_801ABA34_data *D_801ABA30;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A467C_arg0;

extern func_801A467C_arg0 D_801AB9FC;

extern func_800B2A84_List D_801AB9EC;

extern BattleEffectSlot *D_801AB9B8;

extern EffectAnimSet *D_801AB9B4;

extern u8 D_801A4AD0[];

s32 func_801A467C(func_801A467C_arg0 *arg0);

static s32 func_801A3410(func_801A3410_arg0 *arg0);
static void *func_801A3780(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3);
static void func_801A3B90(BattleSpritePrim *arg0, func_801A3EC0_arg0_unkB00 *arg1);
static void func_801A3CF4(func_801A3EC0_arg0 *arg0);
static void func_801A3D90(func_801A3EC0_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2);
s32 func_801A3EC0(func_801A3EC0_arg0 *arg0);

void func_801A32F4(SVECTOR *arg0, SVECTOR *arg1) {
    s32 scale = rcos(arg0->vx);

    arg1->vy = -rsin(arg0->vx);
    arg1->vx = (rsin(arg0->vy) * scale) >> 12;
    arg1->vz = (-rcos(arg0->vy) * scale) >> 12;
}

void func_801A3384(SVECTOR *arg0, SVECTOR *arg1) {
    s32 scale;

    arg1->vz = rcos(arg0->vx);
    scale = -rsin(arg0->vx);
    arg1->vx = (rsin(arg0->vz) * scale) >> 12;
    arg1->vy = (-rcos(arg0->vz) * scale) >> 12;
}

static s32 func_801A3410(func_801A3410_arg0 *arg0) {
    SVECTOR pos;
    SVECTOR from;
    SVECTOR to;
    BattleSpritePrim *prim;
    void *head;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    pos.vx = arg0->unk10.vx - arg0->unk28.vx;
    pos.vy = arg0->unk10.vy - arg0->unk28.vy;
    pos.vz = arg0->unk10.vz - arg0->unk28.vz;
    func_800C96E4(&pos, 0x400, -0x100);
    gte_ldv0(&D_801ABA28);
    gte_rt();
    gte_stsv(&from);
    func_800C96E4(&arg0->unk10, 0x400, -0x100);
    gte_ldv0(&arg0->unk28);
    gte_rt();
    gte_stsv(&to);
    prim->angle = -ratan2(from.vy - to.vy, to.vx - from.vx);
    prim->anim = &D_801A4D24;
    prim->frame = arg0->unkC;
    head = D_801AB9AC;
    prim->flags = BATTLE_SPRITE_FLAG_ROTATE;
    D_801AB9AC = func_800C9E10(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC++;
    if (arg0->unkC >= 12) {
        return 2;
    } else {
        arg0->unk18.vx += arg0->unk20.vx;
        arg0->unk18.vy += arg0->unk20.vy;
        arg0->unk18.vz += arg0->unk20.vz;
        arg0->unk10.vx += arg0->unk18.vx;
        arg0->unk10.vy += arg0->unk18.vy;
        arg0->unk10.vz += arg0->unk18.vz;
        return 0;
    }
}

s32 func_801A35FC(func_801A35FC_arg0 *arg0) {
    VECTOR scale;

    arg0->unk10--;
    if (arg0->unk10 <= 0) {
        arg0->unk10 = 0;
        arg0->unk12 += arg0->unk14;
        if (arg0->unk12 > ONE) {
            arg0->unk12 = ONE;
        }
        arg0->unk16 += arg0->unk18;
        if (arg0->unk16 > ONE) {
            arg0->unk16 = ONE;
        }
        if (arg0->unk16 >= ONE && arg0->unk12 >= ONE) {
            return 2;
        }
    }
    scale.vx = scale.vy = arg0->unk16;
    scale.vz = arg0->unk12;
    ScaleMatrix(&arg0->unkC->mtx, &scale);
    return 0;
}

void func_801A36E0(s32 arg0, s16 arg1, s16 arg2, s16 arg3) {
    func_801A35FC_arg0 *task = func_800B2A84(&D_801AB9CC, func_801A35FC);
    EffectSkeleton *skeleton = D_801AB9B8->unk060.mesh->skeleton;

    task->unk10 = arg1;
    task->unk18 = arg2;
    task->unk14 = arg3;
    task->unk12 = 0;
    task->unk16 = 0;
    task->unkC = &skeleton->joints[arg0];
}

static void *func_801A3780(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
    BattleSprite *sprite = arg0->sprites;
    s32 count = arg0->spriteCount;
    POLY_FT4 *p = arg3;
    s32 i;
    s32 flags;
    s32 w;
    s32 h;
    s32 uv;

    for (i = 0; i < count; i++, sprite++) {
        arg0->m.m[2][1] = 0;
        arg0->m.m[2][0] = 0;
        arg0->m.m[1][2] = 0;
        arg0->m.m[1][0] = 0;
        arg0->m.m[0][2] = 0;
        arg0->m.m[0][1] = 0;
        arg0->m.m[2][2] = ONE;
        flags = sprite->flags;
        arg0->m.m[0][0] = sprite->scaleX;
        // The match needs these two cleared again.
        arg0->m.m[1][0] = 0;
        arg0->m.m[0][1] = 0;
        arg0->m.m[1][1] = sprite->scaleY;
        w = sprite->w;
        h = sprite->h;
        arg0->corners[2].vx = -(w << 3);
        arg0->corners[0].vx = -(w << 3);
        arg0->corners[3].vx = w << 3;
        arg0->corners[1].vx = w << 3;
        arg0->corners[1].vy = -(h << 3);
        arg0->corners[0].vy = -(h << 3);
        arg0->corners[3].vy = h << 3;
        arg0->corners[2].vy = h << 3;
        arg0->m.t[0] = (sprite->x << 4) + (w << 3);
        arg0->m.t[1] = (sprite->y << 4) + (h << 3);
        arg0->m.t[2] = 0;
        gte_SetRotMatrix(&arg0->mtx);
        gte_ldclmv(&arg0->m.m[0][0]);
        gte_rtir();
        setlen(p, 9);
        p->r0 = sprite->shade;
        p->g0 = sprite->shade;
        p->b0 = sprite->shade;
        p->code = sprite->code;
        gte_stclmv(&arg0->m.m[0][0]);
        gte_ldclmv(&arg0->m.m[0][1]);
        gte_rtir();
        // The texture position and the CLUT are copied as one word.
        *(u32 *)&p->u0 = *(u32 *)&sprite->u;
        gte_stclmv(&arg0->m.m[0][1]);
        gte_ldclmv(&arg0->m.m[0][2]);
        gte_rtir();
        p->u2 = sprite->u;
        gte_stclmv(&arg0->m.m[0][2]);
        gte_SetTransMatrix(&arg0->mtx);
        gte_ldlv0(arg0->m.t);
        gte_rt();
        p->v1 = sprite->v;
        gte_stlvnl(arg0->m.t);
        gte_SetRotMatrix(&arg0->m);
        gte_SetTransMatrix(&arg0->m);
        gte_ldv3(&arg0->corners[0], &arg0->corners[1], &arg0->corners[2]);
        gte_rtpt();
        uv = sprite->u + w;
        if (uv > 0xFF) {
            uv = 0xFF;
        }
        p->u3 = uv;
        p->u1 = uv;
        gte_stflg(&arg0->gteFlag);
        if (!(arg0->gteFlag & (0x20000 | 0x40000))) {
            p->tpage = flags & BATTLE_SPRITE_TPAGE_MASK;
            gte_stsxy3(&p->x0, &p->x1, &p->x2);
            gte_ldv0(&arg0->corners[3]);
            gte_rtps();
            uv = sprite->v + h;
            if (uv > 0xFF) {
                uv = 0xFF;
            }
            p->v3 = uv;
            p->v2 = uv;
            gte_stsxy(&p->x3);
            addPrim(&arg1[arg2], p);
            p++;
        }
    }
    return p;
}

static void func_801A3B90(BattleSpritePrim *arg0, func_801A3EC0_arg0_unkB00 *arg1) {
    BattleSpriteAnim *anim;
    s32 *sprites;
    s32 left;
    u16 *offsets;
    SVECTOR unused; // never used, but the match needs its stack space

    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    gte_ldv0(&arg1->unk0);
    gte_rt();
    gte_stlvnl(arg0->mtx.t);
    arg0->mtx.m[0][0] = arg0->mtx.m[1][1] = arg0->mtx.m[2][2] = arg1->unk8;
    anim = &D_801A4E90;
    arg0->anim = anim;
    left = arg1->unk0.pad + 1;
    offsets = anim->offsets;
    sprites = (s32 *)((u8 *)anim + offsets[anim->frameCount - left]);
    arg0->sprites = (BattleSprite *)sprites;
    arg0->spriteCount = *sprites;
    arg0->sprites = (BattleSprite *)(sprites + 1);
    D_801AB9AC = func_801A3780(arg0, D_800FA5E8->ot, 2, D_801AB9AC);
    arg1->unk0.pad--;
    arg1->unk0.vx += arg1->unkC << 2;
    arg1->unk0.vy += arg1->unkD << 2;
    arg1->unk0.vz += arg1->unkE << 2;
}

static void func_801A3CF4(func_801A3EC0_arg0 *arg0) {
    BattleSpritePrim *work = func_800B3698(sizeof(BattleSpritePrim));
    func_801A3EC0_arg0_unkB00 *spark;
    s32 i;

    work->mtx.m[0][1] = work->mtx.m[0][2] = work->mtx.m[1][0] = work->mtx.m[1][2] = work->mtx.m[2][0] =
        work->mtx.m[2][1] = 0;
    work->corners[0].vz = work->corners[1].vz = work->corners[2].vz = work->corners[3].vz = 0;
    // The match needs the count to go down.
    for (spark = arg0->unkB00, i = FUNC_801A3EC0_ARG0_UNKB00_COUNT; i != 0; i--, spark++) {
        if (spark->unk0.pad != 0) {
            func_801A3B90(work, spark);
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
}

static void func_801A3D90(func_801A3EC0_arg0 *arg0, SVECTOR *arg1, SVECTOR *arg2) {
    SVECTOR dir;
    func_801A3EC0_arg0_unkB00 *spark = arg0->unk1300;
    s32 i;

    if (spark->unk0.pad == 0) {
found:
        if (spark >= &arg0->unkB00[FUNC_801A3EC0_ARG0_UNKB00_COUNT - 1]) {
            arg0->unk1300 = arg0->unkB00;
        } else {
            arg0->unk1300 = spark + 1;
        }
        goto add;
    }
    // The match needs the count to go down.
    for (spark = arg0->unkB00, i = FUNC_801A3EC0_ARG0_UNKB00_COUNT; i != 0; i--, spark++) {
        if (spark->unk0.pad == 0) {
            goto found;
        }
    }
    return;

add:
    spark->unk0 = *arg1;
    spark->unk0.pad = 11;
    spark->unk8 = (rand() >> 4) + 0x800;
    func_801A3384(arg2, &dir);
    gte_ldv0(&dir);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stsv(&dir);
    spark->unkC = dir.vx >> 8;
    spark->unkD = dir.vy >> 8;
    spark->unkE = dir.vz >> 8;
}

#ifdef NON_MATCHING
s32 func_801A3EC0(func_801A3EC0_arg0 *arg0) {
    func_801A2580_arg2 req;
    VECTOR dir;
    SVECTOR pos;
    SVECTOR from;
    SVECTOR angles;
    SVECTOR at;
    BattleEffectPrim *prim;
    func_801A3410_arg0 *spark;
    u32 time;
    s32 weight;
    s32 left;
    s32 step;
    s32 count;
    s32 i;
    s32 j;

    if (arg0->unkC == 2) {
        func_800B3960(D_801AB9B8, 29, 0x800, &arg0->unk5C);
        dir.vx = arg0->unk64.vx - arg0->unk5C.vx;
        dir.vy = arg0->unk5C.vy - arg0->unk64.vy;
        dir.vz = arg0->unk5C.vz - arg0->unk64.vz;
        func_800B51F8(&dir, &arg0->unk84);
        ApplyMatrixSV(&arg0->unk84, &D_801ABA10, &arg0->unk6C);
        ApplyMatrixSV(&arg0->unk84, &D_801ABA18, &arg0->unk74);
        ApplyMatrixSV(&arg0->unk84, &D_801ABA20, &arg0->unk7C);
        func_800B51F8(&dir, &arg0->unkA4);
        dir.vx = -dir.vx;
        dir.vz = -dir.vz;
        func_800B51F8(&dir, &arg0->unkC4);
    }
    time = arg0->unkC - 2;
    if (time < 22) {
        arg0->unkA4.t[0] = arg0->unk5C.vx - arg0->unk6C.vx;
        arg0->unkA4.t[1] = arg0->unk5C.vy - arg0->unk6C.vy;
        arg0->unkA4.t[2] = arg0->unk5C.vz - arg0->unk6C.vz;
        CompMatrix(&D_800F02C8, &arg0->unkA4, &req.unk0);
        req.unk20 = 0;
        req.unk24 = D_801ABA30->unk19D8;
        effectPoseWalk(arg0->unkE4, func_801A2580, (EffectDrawRequest *)&req);
    }
    time = arg0->unkC - 4;
    if (time < 16) {
        weight = time << 8;
        if (time == 0) {
            D_801AB9B8->unk07C &= ~8;
        }
        weight = weight * weight >> 12;
        weight = weight * weight >> 12;
        LoadAverageShort12(&arg0->unk64, &arg0->unk5C, weight, ONE - weight, &pos);
        arg0->unk84.t[0] = pos.vx + arg0->unk6C.vx;
        arg0->unk84.t[1] = pos.vy + arg0->unk6C.vy;
        arg0->unk84.t[2] = pos.vz + arg0->unk6C.vz;
        CompMatrix(&D_800F02C8, &arg0->unk84, &req.unk0);
        req.unk20 = -0x80;
        req.unk24 = D_801ABA30->unk19D8;
        effectPoseWalk(arg0->unk1D0, func_801A2580, (EffectDrawRequest *)&req);
        arg0->unk84.t[0] = pos.vx;
        arg0->unk84.t[1] = pos.vy;
        arg0->unk84.t[2] = pos.vz;
        CompMatrix(&D_800F02C8, &arg0->unk84, &req.unk0);
        SetRotMatrix(&req.unk0);
        SetTransMatrix(&req.unk0);
        prim = func_800B3698(sizeof(BattleEffectPrim));
        prim->dispatch = D_801A4FD4;
        prim->flags = 0;
        D_801AB9AC = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801AB9AC);
        func_800B36B8(sizeof(BattleEffectPrim));
    }
    if (time < 17) {
        left = time;
        SetRotMatrix(&arg0->unk84);
        step = time << 8;
        for (i = 0; i < 4; i++) {
            // As in the original, j isn't set yet the first time round.
            if (left - j < 0) {
                break;
            }
            weight = step;
            weight = weight * weight >> 12;
            weight = weight * weight >> 12;
            LoadAverageShort12(&arg0->unk64, &arg0->unk5C, weight, ONE - weight, &from);
            angles.vx = 0x400;
            angles.vz = rand();
            at.vx = from.vx + arg0->unk74.vx;
            at.vy = from.vy + arg0->unk74.vy;
            at.vz = from.vz + arg0->unk74.vz;
            step -= 0x40;
            for (j = 2; j != 0; j--) {
                func_801A3D90(arg0, &at, &angles);
                angles.vz += 0x800;
            }
            if (time >= 4) {
                angles.vx = 0x400;
                angles.vz = rand();
                at.vx = from.vx + arg0->unk7C.vx;
                at.vy = from.vy + arg0->unk7C.vy;
                at.vz = from.vz + arg0->unk7C.vz;
                for (j = 2; j != 0; j--) {
                    func_801A3D90(arg0, &at, &angles);
                    angles.vz += 0x800;
                }
            }
        }
    }
    time = arg0->unkC - 19;
    if (time < 32) {
        arg0->unkC4.t[0] = arg0->unk64.vx;
        arg0->unkC4.t[1] = arg0->unk64.vy;
        arg0->unkC4.t[2] = arg0->unk64.vz;
        CompMatrix(&D_800F02C8, &arg0->unkC4, &req.unk0);
        req.unk20 = -0x80;
        req.unk24 = D_801ABA30->unk19D8;
        effectPoseWalk(arg0->unk7B8, func_801A2580, (EffectDrawRequest *)&req);
        if (time < 4) {
            angles.vy = rand();
            for (count = 8; count != 0; count--) { // the match needs the count to go down
                spark = func_800B2A84(&D_801AB9BC, func_801A3410);
                if (spark != NULL) {
                    spark->unkC = 0;
                    spark->unk10 = arg0->unk64;
                    angles.vx = (rand() * 1500 >> 15) - 750;
                    func_801A32F4(&angles, &spark->unk18);
                    gte_lddp((rand() & 0xFF) + 0x80);
                    gte_ldsv(&spark->unk18);
                    gte_gpf1();
                    gte_stsv(&spark->unk18);
                    spark->unk20.vx = -spark->unk18.vx / 12;
                    spark->unk20.vy = -spark->unk18.vy / 12;
                    spark->unk20.vz = -spark->unk18.vz / 12;
                    spark->unk28 = spark->unk18;
                }
                angles.vy += 0x200;
            }
        }
    }
    func_801A3CF4(arg0);
    if (arg0->unkC == 8) {
        func_800C4764(D_801A498C, 0, 0x80);
    }
    if (arg0->unkC == 41) {
        func_801A0128(0x168, D_801ABA30->unk21DE0, 0);
    }
    func_801A0160();
    if (arg0->unkC == 24) {
        func_800BFE1C(D_801AB9B4->anims->parts);
    }
    if (arg0->unkC == 39) {
        D_801AB9B8->unk07C |= 8;
        func_801A36E0(22, 0, 0x200, 0x400);
        func_801A36E0(29, 8, 0x200, 0x400);
        func_801A36E0(33, 16, 0x200, 0x400);
        func_801A36E0(34, 16, 0x200, 0x400);
        func_801A36E0(35, 16, 0x200, 0x400);
    }
    arg0->unkC++;
    if (arg0->unkC >= 51) {
        if (func_801A0294(0) != 0) {
            return 2;
        }
        arg0->unkC = 51;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_318/nonmatchings/effect_318_32F4", func_801A3EC0);
#endif

s32 func_801A467C(func_801A467C_arg0 *arg0) {
    func_801A3EC0_arg0 *task;
    s32 running;
    s32 scales;
    s32 sparks;
    s32 unused[4]; // the original reserves this stack space

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801AB9AC = D_801ABA30->unk1DE0[0];
    } else {
        arg0->unk10 = 1;
        D_801AB9AC = D_801ABA30->unk1DE0[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkE == 0) {
            arg0->unkE = 1;
            func_800B2A00(&D_801AB9DC, &D_801ABA30->unk0, sizeof(D_801ABA30->unk0), 1);
            func_800B2A00(&D_801AB9CC, D_801ABA30->unk1304, sizeof(D_801ABA30->unk1304[0]), 5);
            func_800B2A00(&D_801AB9BC, D_801ABA30->unk1390, sizeof(D_801ABA30->unk1390[0]), 32);
        }
        task = func_800B2A84(&D_801AB9DC, func_801A3EC0);
        effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A3EC0_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
        task->unk58 = &D_800EF2D0[D_801AB9B4->anims->parts[0].half[0].unk0];
        func_800C6DEC(task->unk58, &task->unk64);
        task->unk1300 = task->unkB00;
        effectPoseInit(&D_801AACDC, task->unkE4, sizeof(task->unkE4));
        effectPoseInit(&D_801A60DC, task->unk1D0, sizeof(task->unk1D0));
        effectPoseInit(&D_801A87F0, task->unk7B8, sizeof(task->unk7B8));
        func_801A0020(&D_801ABA30->unk1990);
    }
    if (arg0->unkE != 0) {
        running = func_800B2B68(&D_801AB9DC);
        scales = func_800B2B68(&D_801AB9CC);
        sparks = func_800B2B68(&D_801AB9BC);
    }
    if (arg0->unkE != 0) {
        if (running == 0 && scales == 0 && sparks == 0) {
            return 2;
        }
        arg0->unkC = 2;
        return 0;
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A48BC(EffectAnimSet *arg0) {
    func_801A467C_arg0 *task;

    func_800BB084(&D_801ABA34);
    D_801ABA30 = &D_801ABA34;
    D_801AB9B4 = arg0;
    D_801AB9B8 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801AB9EC, &D_801AB9FC, sizeof(D_801AB9FC), 1);
    task = func_800B2A84(&D_801AB9EC, func_801A467C);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801A4AD0);
    return &D_801AB9EC;
}
