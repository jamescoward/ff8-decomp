/**
 * @file effect_227_3080.c
 * @brief Ultimecia First Death
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgte.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/inline_c.h"
#include "effect/effect_227_20E0.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "battle/bc_object5.h"
#include "effect/lib/pose.h"
#include "battle/bc_object13.h"
#include "effect/lib/emit.h"
#include "effect/lib/func_801A0020.h"
#include "effect/lib/rot.h"
#include "peripherals/vibration.h"
#include "effect/effect_227_3080.h"

#define FUNC_801A30B8_GTE_FLAGS 0x60000

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
} func_801A4120_arg0;

// func_801A3530 reads the two counts of a BattleSpriteAnim as signed.
typedef struct {
    /** 0x00 */ u8 pad0[0x8];
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA[1];
} func_801A3530_anim;

typedef struct {
    /** 0x00 */ BattleSpriteAnim *unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s8 unkC;
    /** 0x0D */ s8 unkD;
    /** 0x0E */ s8 unkE;
    /** 0x0F */ s8 unkF;
} func_801A3708_ret;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ u8 pad16[0x2];
} D_801A9478_Struct_Unk0;

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ u8 padE[0x2];
    /** 0x010 */ s32 unk10;
    /** 0x014 */ SVECTOR unk14;
    /** 0x01C */ s32 unk1C[207];
    /** 0x358 */ s32 unk358[48];
    /** 0x418 */ s32 unk418[33];
} func_801A3BC4_arg0;

typedef struct {
    /** 0x000 */ D_801A9478_Struct_Unk0 unk0[16];
    /** 0x180 */ func_801A3BC4_arg0 unk180;
    /** 0x61C */ func_801A3708_ret unk61C[128];
    /** 0xE1C */ u8 unkE1C[2][0x10000];
} D_801A9478_Struct;

extern u8 D_801A43A8[];
extern BattleSpriteAnim D_801A44C0;
extern SVECTOR D_801A9408;
extern void *D_801A9418;
extern func_800B2A84_List D_801A9424;
extern func_800B2A84_List D_801A9434;
extern SVECTOR D_801A9464;
extern SVECTOR D_801A946C;
extern u8 D_801A4C80[];
extern u8 D_801A4DA0[];
extern EffectPoseModel D_801A50E8;
extern EffectPoseModel D_801A7270;
extern EffectPoseModel D_801A7758;
extern SVECTOR D_801A8A50[];
extern SVECTOR D_801A8D50[];
extern SVECTOR D_801A9050[];

extern func_801A3708_ret *D_801A9410;
extern u8 D_801A46A0[];
extern s32 D_801A4E98[];
extern EffectAnimSet *D_801A941C;
extern BattleEffectSlot *D_801A9420;
extern func_800B2A84_List D_801A9444;
extern func_801A4120_arg0 D_801A9454;
extern D_801A9478_Struct *D_801A9474;
extern D_801A9478_Struct D_801A9478;

void func_801A3808(SVECTOR *arg0, SVECTOR *arg1);
s32 func_801A3BC4(func_801A3BC4_arg0 *arg0);
s32 func_801A4120(func_801A4120_arg0 *arg0);
s32 func_801A39C0(D_801A9478_Struct_Unk0 *arg0);

void func_801A3080(void) {
    func_801A3708_ret *entry;
    s32 i;

    // The match needs the count to go down.
    for (i = 128, entry = D_801A9474->unk61C; i != 0; i--, entry++) {
        entry->unkF = 0;
    }
    D_801A9410 = D_801A9474->unk61C;
}

void *func_801A30B8(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
    POLY_FT4 *p = arg3;
    POLY_FT4 *next;
    BattleSprite *sprite = arg0->sprites;
    s32 count = arg0->spriteCount;
    DR_TPAGE *tpage;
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
        setcode(p, sprite->code);
        gte_stclmv(&arg0->m.m[0][0]);
        gte_ldclmv(&arg0->m.m[0][1]);
        gte_rtir();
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
        if (!(arg0->gteFlag & FUNC_801A30B8_GTE_FLAGS)) {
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
            if (arg0->flags & BATTLE_SPRITE_FLAG_ADDITIVE) {
                next = p + 1;
                setlen(next, 1);
                tpage = (DR_TPAGE *)next;
                next = (POLY_FT4 *)(tpage + 1);
                tpage->code[0] = _get_mode(0, 1, getTPage(0, 1, 0, 0));
                addPrim(&arg1[arg2], tpage);
                addPrim(&arg1[arg2], p);
                p = next;
            } else {
                addPrim(&arg1[arg2], p);
                p++;
            }
        }
    }
    return p;
}

void func_801A3530(void) {
    BattleSpritePrim *work;
    func_801A3708_ret *entry;
    func_801A3530_anim *anim;
    s32 *word;
    s32 offset;
    s32 frame;
    s32 i;
    s32 j;

    work = func_800B3698(sizeof(BattleSpritePrim));
    work->corners[0].vz = work->corners[1].vz = work->corners[2].vz = work->corners[3].vz = 0;
    entry = D_801A9474->unk61C;
    // The match needs both counts to go down.
    for (i = 128; i != 0; entry++, i--) {
        if (entry->unkF != 0) {
            gte_SetRotMatrix(&D_800F02C8);
            gte_SetTransMatrix(&D_800F02C8);
            gte_ldv0(&entry->unk4);
            gte_rt();
            gte_stlvnl(work->mtx.t);
            word = (s32 *)&work->mtx;
            for (j = 5; j != 0; j--) {
                *word++ = 0;
            }
            work->mtx.m[0][0] = work->mtx.m[1][1] = work->mtx.m[2][2] = entry->unkA;
            anim = (func_801A3530_anim *)entry->unk0;
            work->anim = (BattleSpriteAnim *)anim;
            frame = (entry->unkF - 1) % anim->unk8 + 1;
            // The match needs a byte offset added to the address as a number.
            offset = (anim->unk8 - frame) * sizeof(s16);
            work->sprites = (BattleSprite *)((u8 *)anim + ((func_801A3530_anim *)((intrptr_t)anim + offset))->unkA[0]);
            work->spriteCount = *(s32 *)work->sprites;
            if (work->spriteCount < 0) {
                work->spriteCount &= 0x7FFFFFFF;
                work->flags |= BATTLE_SPRITE_FLAG_ADDITIVE;
            }
            work->sprites = (BattleSprite *)((s32 *)work->sprites + 1);
            D_801A9414 = func_801A30B8(work, D_800FA5E8->ot, 2, D_801A9414);
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
}

func_801A3708_ret *func_801A3708(void) {
    func_801A3708_ret *entry = D_801A9410;
    s32 i;

    if (entry->unkF == 0) {
found:
        if (entry >= &D_801A9474->unk61C[127]) {
            D_801A9410 = D_801A9474->unk61C;
        } else {
            D_801A9410 = entry + 1;
        }
        return entry;
    }
    // The match needs the count to go down.
    for (i = 128, entry = D_801A9474->unk61C; i != 0; i--, entry++) {
        if (entry->unkF == 0) {
            goto found;
        }
    }
    return NULL;
}

void func_801A3788(void) {
    func_801A3708_ret *entry = D_801A9474->unk61C;
    s32 i;

    // The match needs the count to go down.
    for (i = 128; i != 0; i--, entry++) {
        if (entry->unkF != 0) {
            entry->unkF--;
            entry->unk4 += entry->unkC << 2;
            entry->unk6 += entry->unkD << 2;
            entry->unk8 += entry->unkE << 2;
        }
    }
}

void func_801A3808(SVECTOR *arg0, SVECTOR *arg1) {
    MATRIX m;
    EffectJoint *joints = D_801A9420->unk060.mesh->skeleton->joints;

    func_800BC420(&D_801A9420->unk060);
    CompMatrix(&D_801A9420->mtx, &joints[arg0->pad].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stsv(arg1);
}

void func_801A38FC(SVECTOR *arg0, s32 arg1) {
    func_801A3708_ret *entry = func_801A3708();

    if (entry != NULL) {
        func_801A3808(&arg0[rand() * arg1 / 0x8000], (SVECTOR *)&entry->unk4);
        entry->unk0 = &D_801A44C0;
        entry->unkC = (rand() & 3) - 2;
        entry->unkE = (rand() & 3) - 2;
        entry->unkD = (rand() & 3) + 3;
        entry->unkA = 0x200;
        entry->unkF = 18;
    }
}

s32 func_801A39C0(D_801A9478_Struct_Unk0 *arg0) {
    SVECTOR unused; // the original stack frame has room for it
    MATRIX scale;
    MATRIX m;
    MATRIX rot;
    EffectPrimBuild *prim = func_800B3698(sizeof(EffectPrimBuild));
    s16 width;
    s32 time;

    time = arg0->unkC << 8;
    m.t[0] = D_801A9464.vx;
    m.t[1] = D_801A9464.vy - 200;
    m.t[2] = D_801A9464.vz;
    prim->flags = EFFECT_EMIT_SEMITRANS | EFFECT_EMIT_G_SEMITRANS | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED | EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
    *(u32 *)&prim->color = 0;
    if (arg0->unkC > 10) {
        prim->depth = ((arg0->unkC - 10) << 12) / 6;
    } else if (arg0->unkC < 3) {
        prim->depth = 0xC00 - (arg0->unkC << 10);
    } else {
        prim->depth = 0;
    }
    time = rsin(time >> 2);
    width = time + ONE;
    scale.m[0][0] = width + (width >> 1);
    scale.m[1][1] = time * 2;
    scale.m[2][2] = ONE;
    scale.m[0][1] = scale.m[0][2] = scale.m[1][0] = scale.m[1][2] = scale.m[2][0] = scale.m[2][1] = 0;
    effectMatrixSetRotY(arg0->unk10, &rot);
    MulMatrix(&rot, &scale);
    effectMatrixSetRotZ(arg0->unkE, &m);
    MulMatrix2(&rot, &m);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->stream = D_801A4E98;
    prim->unk018 = -0x80;
    D_801A9414 = func_801A1C88(prim, D_800FA5E8->ot, 2, D_801A9414);
    func_800B36B8(sizeof(EffectPrimBuild));
    if (arg0->unkC >= 16) {
        return 2;
    }
    arg0->unk10 += arg0->unk12;
    arg0->unkE += arg0->unk14;
    arg0->unkC++;
    return 0;
}

s32 func_801A3BC4(func_801A3BC4_arg0 *arg0) {
    func_801A2274_arg2 req;
    D_801A9478_Struct_Unk0 *task;
    s32 offset;
    s32 weight;
    s32 i;
    u32 time;

    time = arg0->unkC - 212;
    if (time < 50) {
        if (time == 0) {
            effectPoseInit(&D_801A50E8, arg0->unk1C, sizeof(arg0->unk1C));
        }
        if (time >= 46) {
            offset = 50 - time;
            offset = offset * -200 / 5;
        } else {
            offset = -200;
        }
        req.unk0.vx = D_801A9464.vx;
        req.unk0.vy = D_801A9464.vy + offset;
        req.unk0.vz = D_801A9464.vz;
        req.unk8 = -0x80;
        req.unkC = (SVECTOR *)D_801A9474->unkE1C[0];
        effectPoseWalk(arg0->unk1C, func_801A2274, (EffectDrawRequest *)&req);
    }
    time = arg0->unkC - 262;
    if (time < 8) {
        weight = time * 512 + 256;
        if (time == 0) {
            arg0->unk14 = D_801A9464;
            D_801A946C.vx = D_801A9420->pos.vx;
            D_801A946C.vy = 0;
            D_801A946C.vz = D_801A9420->pos.vz + 1000;
        }
        LoadAverageShort12(&arg0->unk14, &D_801A946C, ONE - weight, weight, &req.unk0);
        req.unk8 = -0x80;
        req.unkC = (SVECTOR *)D_801A9474->unkE1C[0];
        effectPoseWalk(arg0->unk1C, func_801A2274, (EffectDrawRequest *)&req);
    }
    time = arg0->unkC - 260;
    if (time < 18) {
        if (time == 0) {
            effectPoseInit(&D_801A7270, arg0->unk358, sizeof(arg0->unk358));
        }
        req.unk0.vx = D_801A9420->pos.vx + 0x2C;
        req.unk0.vy = D_801A9420->pos.vy - 0x8EE;
        req.unk0.vz = D_801A9420->pos.vz + 0x19A;
        req.unk8 = -0x80;
        req.unkC = (SVECTOR *)D_801A9474->unkE1C[0];
        effectPoseWalk(arg0->unk358, func_801A2274, (EffectDrawRequest *)&req);
    }
    time = arg0->unkC - 268;
    if (time < 16) {
        if (time == 0) {
            effectPoseInit(&D_801A7758, arg0->unk418, sizeof(arg0->unk418));
        }
        req.unk0 = D_801A946C;
        req.unk8 = 0;
        req.unkC = (SVECTOR *)D_801A9474->unkE1C[0];
        effectPoseWalk(arg0->unk418, func_801A2274, (EffectDrawRequest *)&req);
    }
    func_801A3530();
    func_801A3788();
    if (arg0->unkC == 0) {
        func_800C4764(D_801A4C80, 0, 0x80);
    } else if (arg0->unkC == 212) {
        func_800C4764(D_801A4DA0, 0, 0x80);
    }
    if (arg0->unkC == 280) {
        stopVibration(arg0->unk10);
    }
    time = arg0->unkC;
    if (time < 95) {
        // The match needs the count to go down.
        for (i = 2; i != 0; i--) {
            func_801A38FC(D_801A8A50, 96);
            func_801A38FC(D_801A8D50, 96);
        }
    }
    time = arg0->unkC - 180;
    if (time < 22) {
        // The match needs the count to go down.
        for (i = 2; i != 0; i--) {
            func_801A38FC(D_801A9050, 119);
        }
    }
    time = arg0->unkC - 222;
    if (time < 23) {
        task = func_800B2A84(&D_801A9424, func_801A39C0);
        if (task != NULL) {
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
            task->unkE = rand();
            task->unk10 = rand();
            task->unk12 = 16;
            if (rand() & 1) {
                task->unk12 = -task->unk12;
            }
            task->unk14 = -37 - (rand() & 0x1F);
        }
    }
    if (arg0->unkC == 38) {
        func_800AB3FC(D_801A9420 - D_800EF2D0, 0, 42);
    } else if (arg0->unkC == 85) {
        func_800AB3FC(D_801A9420 - D_800EF2D0, 1, 30);
    } else if (arg0->unkC == 115) {
        func_800AB3FC(D_801A9420 - D_800EF2D0, 2, 30);
    } else if (arg0->unkC == 165) {
        func_800AB3FC(D_801A9420 - D_800EF2D0, 3, 15);
    }
    if (arg0->unkC >= 284) {
        D_801A9420->flags |= BATTLE_SLOT_FLAG_UNK04;
        return 2;
    }
    arg0->unkC++;
    return 0;
}

s32 func_801A4120(func_801A4120_arg0 *arg0) {
    func_801A3BC4_arg0 *task;
    s32 running;

    if (arg0->unkE != 0) {
        D_801A9414 = D_801A9474->unkE1C[0];
        D_801A9418 = D_801A9474->unkE1C[1];
        arg0->unkE = 0;
    } else {
        D_801A9414 = D_801A9474->unkE1C[1];
        D_801A9418 = D_801A9474->unkE1C[2];
        arg0->unkE = 1;
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF != 0) {
            goto run;
        }
        arg0->unkF = 1;
        func_801A3080();
        func_800B2A00(&D_801A9434, &D_801A9474->unk180, sizeof(D_801A9474->unk180), 1);
        func_800B2A00(&D_801A9424, D_801A9474->unk0, sizeof(D_801A9474->unk0[0]), 16);
        task = func_800B2A84(&D_801A9434, func_801A3BC4);
        effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A3BC4_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
        task->unk10 = startVibration(D_801A43A8, 1, 0x80);
    }
    if (arg0->unkF != 0) {
run:
        func_801A3808(&D_801A9408, &D_801A9464);
        running = func_800B2B68(&D_801A9434);
        func_800B2B68(&D_801A9424);
    }
    if (arg0->unkF != 0 && running == 0) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A42CC(EffectAnimSet *arg0) {
    func_801A4120_arg0 *task;

    func_800BB084(&D_801A9478);
    D_801A9474 = &D_801A9478;
    D_801A941C = arg0;
    D_801A9420 = &D_800EF2D0[arg0->slot];
    D_801A9420->flags &= ~BATTLE_SLOT_FLAG_UNK04;
    func_800B2A00(&D_801A9444, &D_801A9454, sizeof(D_801A9454), 1);
    task = func_800B2A84(&D_801A9444, func_801A4120);
    effectFillWords((s32 *)&task->unkC, 0, 1); // clears unkC to unkF as one word
    func_800C3BE0(D_801A46A0);
    return &D_801A9444;
}
