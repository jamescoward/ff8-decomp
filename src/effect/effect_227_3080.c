/**
 * @file effect_227_3080.c
 * @brief Ultimecia First Death
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"
#include "psxsdk/libgte.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/inline_c.h"
#include "effect.h"
#include "effect/lib/fill.h"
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
    /** 0x000 */ u8 pad0[0x61C];
    /** 0x61C */ func_801A3708_ret unk61C[128];
} D_801A9478_Struct;

extern func_801A3708_ret *D_801A9410;
extern void *D_801A9414;
extern u8 D_801A46A0[];
extern EffectAnimSet *D_801A941C;
extern BattleEffectSlot *D_801A9420;
extern func_800B2A84_List D_801A9444;
extern func_801A4120_arg0 D_801A9454;
extern D_801A9478_Struct *D_801A9474;
extern D_801A9478_Struct D_801A9478;

s32 func_801A4120(func_801A4120_arg0 *arg0);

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

INCLUDE_ASM("asm/ovl/effect_227/nonmatchings/effect_227_3080", func_801A38FC);

INCLUDE_ASM("asm/ovl/effect_227/nonmatchings/effect_227_3080", func_801A39C0);

INCLUDE_ASM("asm/ovl/effect_227/nonmatchings/effect_227_3080", func_801A3BC4);

INCLUDE_ASM("asm/ovl/effect_227/nonmatchings/effect_227_3080", func_801A4120);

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
